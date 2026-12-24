// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

// A client of two FIX versions in one engine: the sessions of client.ini, 4.2 and 4.4. Each one logs on, sends one
// NewOrderSingle, waits for its ExecutionReport and logs out. Guide: README.md, next to this file.
//
//   example_multi_client [client.ini]

#include <falconfix/fix42/messages/ExecutionReport.h>
#include <falconfix/fix42/messages/NewOrderSingle.h>
#include <falconfix/fix42/utils/datetime.h>
#include <falconfix/fix44/messages/ExecutionReport.h>
#include <falconfix/fix44/messages/NewOrderSingle.h>
#include <falconfix/fix44/utils/datetime.h>

#include <falconfix/app/fix_application.h>
#include <falconfix/runtime/fix_runtime.h>
#include <falconfix/session/session_settings.h>
#include <falconfix/socket/boost/boost_socket_context.h>

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <string_view>
#include <thread>

using falconfix::FIXMessageRef;
using falconfix::SessionID;

inline constexpr std::chrono::seconds give_up{20}; // without an answer by then, the example failed

// The application: the engine calls it from its own threads, hence the atomics.
class ClientApp final : public falconfix::FIXApplication {
public:
    std::atomic<uint32_t> loggedOn{0};
    std::atomic<uint32_t> reported{0};

    void onCreate(const SessionID &) override {}

    void onLogon(const SessionID &) override { ++loggedOn; }

    void onLogout(const SessionID &) override { --loggedOn; }

    // A session message (Logon, Heartbeat, Logout...) about to go out, and one received.
    FFStatus toAdmin(FIXMessageRef, const SessionID &) noexcept override { return FF_OK(); }

    FFStatus fromAdmin(FIXMessageRef, const SessionID &) noexcept override { return FF_OK(); }

    // An application message about to go out, and one received.
    FFStatus toApp(FIXMessageRef, const SessionID &) noexcept override { return FF_OK(); }

    FFStatus fromApp(FIXMessageRef message, const SessionID &session) noexcept override {
        if (message.is<fix42::messages::ExecutionReport>()) {
            show(message.as<fix42::messages::ExecutionReport>(), session);
        }
        else if (message.is<fix44::messages::ExecutionReport>()) {
            show(message.as<fix44::messages::ExecutionReport>(), session);
        }
        return FF_OK();
    }

private:
    // What the versions have in common is written once, for the type of the message.
    template <typename Report>
    void show(const Report &report, const SessionID &session) {
        std::cout << "client: " << session.beginString().view() << " order " << report.getClOrdID().view() << " is "
                  << report.getOrderID().view() << " at the server\n";
        ++reported;
    }
};

// Buy 100 PETR4 at the limit price of 38.15, for the day: the fields that are the same in both versions.
template <typename Order>
static void fill(Order &order, std::string_view id) {
    order.setClOrdID(id);
    order.setSide('1');
    order.setOrdType('2');
    order.setPrice(38.15);
    order.setTimeInForce('0');
}

static FFStatus sendOrder42(falconfix::FIXRuntime &engine, const SessionID &session) {
    fix42::messages::NewOrderSingle order;
    fill(order, "order-42");
    order.setHandlInst('1'); // required in 4.2: automated execution, no intervention
    order.setSymbol("PETR4");
    order.setTransactTime(fix42::datetime::now_UTCTimestamp());
    order.setOrderQty(100);
    return engine.sendToTarget(order, session);
}

static FFStatus sendOrder44(falconfix::FIXRuntime &engine, const SessionID &session) {
    fix44::messages::NewOrderSingle order;
    fill(order, "order-44");
    order.getRefInstrument().setSymbol("PETR4");
    order.setTransactTime(fix44::datetime::now_UTCTimestamp());
    order.getRefOrderQtyData().setOrderQty(100);
    return engine.sendToTarget(order, session);
}

static bool waitForBoth(const std::atomic<uint32_t> &sessions) {
    const auto deadline = std::chrono::steady_clock::now() + give_up;
    while (sessions != 2 && std::chrono::steady_clock::now() < deadline) {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    return sessions == 2;
}

int main(int argc, char **argv) {
    try {
        const auto settings = falconfix::SessionSettings::fromFile(argc > 1 ? argv[1] : "client.ini");
        const SessionID session42 = settings[0].sessionID; // in the order of the INI
        const SessionID session44 = settings[1].sessionID;

        falconfix::socket::BoostSocketContext sockets;
        sockets.start(1); // the number of threads
        ClientApp app;
        // The engine creates the log and the store of each session, from the LogType (screen, file or none) and the
        // StoreType (memory, file or none) of the settings: there is no object of them to create here. All the
        // options, the rotation of the files too, are in ../fix44/client.ini.
        falconfix::FIXRuntime engine(app, settings, sockets);
        bool ok = engine.start().ok() && waitForBoth(app.loggedOn);
        if (ok) {
            ok = sendOrder42(engine, session42).ok() && sendOrder44(engine, session44).ok() && waitForBoth(app.reported);
        }
        engine.stop(); // logs out
        sockets.stop();
        return ok ? EXIT_SUCCESS : EXIT_FAILURE;
    }
    catch (const std::exception &error) { // a mistake in the INI
        std::cerr << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
