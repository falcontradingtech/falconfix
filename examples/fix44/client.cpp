// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

// A FIX 4.4 client: it connects to the server of client.ini, logs on, sends one NewOrderSingle, waits for its
// ExecutionReport and logs out. Guide: README.md, next to this file.
//
//   example_fix44_client [client.ini]

#include <falconfix/fix44/messages/ExecutionReport.h>
#include <falconfix/fix44/messages/NewOrderSingle.h>
#include <falconfix/fix44/utils/datetime.h>

#include <falconfix/app/fix_application.h>
#include <falconfix/runtime/fix_runtime.h>
#include <falconfix/session/session_settings.h>
#include <falconfix/socket/boost/boost_socket_context.h>

#include <atomic>
#include <chrono>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <thread>

using falconfix::FIXMessageRef;
using falconfix::SessionID;

inline constexpr std::chrono::seconds give_up{20}; // without an answer by then, the example failed

// The application: the engine calls it from its own threads, hence the atomics.
class ClientApp final : public falconfix::FIXApplication {
public:
    std::atomic<bool> loggedOn{false};
    std::atomic<bool> reported{false};

    void onCreate(const SessionID &) override {}

    void onLogon(const SessionID &) override { loggedOn = true; }

    void onLogout(const SessionID &) override { loggedOn = false; }

    // A session message (Logon, Heartbeat, Logout...) about to go out, and one received.
    FFStatus toAdmin(FIXMessageRef, const SessionID &) noexcept override { return FF_OK(); }

    FFStatus fromAdmin(FIXMessageRef, const SessionID &) noexcept override { return FF_OK(); }

    // An application message about to go out, and one received.
    FFStatus toApp(FIXMessageRef, const SessionID &) noexcept override { return FF_OK(); }

    FFStatus fromApp(FIXMessageRef message, const SessionID &) noexcept override {
        if (message.is<fix44::messages::ExecutionReport>()) {
            const auto &report = message.as<fix44::messages::ExecutionReport>();
            std::cout << "client: order " << report.getClOrdID().view() << " is "
                      << report.getOrderID().view() << " at the server\n";
            reported = true;
        }
        return FF_OK();
    }
};

static bool waitFor(const std::atomic<bool> &flag) {
    const auto deadline = std::chrono::steady_clock::now() + give_up;
    while (!flag && std::chrono::steady_clock::now() < deadline) {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    return flag;
}

int main(int argc, char **argv) {
    try {
        const auto settings = falconfix::SessionSettings::fromFile(argc > 1 ? argv[1] : "client.ini");
        const SessionID session = settings[0].sessionID;

        falconfix::socket::BoostSocketContext sockets;
        sockets.start(1); // the number of threads
        ClientApp app;
        // The engine creates the log and the store of each session, from the LogType (screen, file or none) and the
        // StoreType (memory, file or none) of the settings: there is no object of them to create here. client.ini has
        // all the options, the rotation of the files too.
        // Without a file, the same settings can come from the code (falconfix/config/fix_config.h):
        //   SessionSettings::fromConfig(FIXConfig::parse("[DEFAULT]\nLogType=file\nFileLogPath=logs\nFileLogRotateDaily=Y\n"
        //                                                "StoreType=file\nFileStorePath=store\n..."))
        falconfix::FIXRuntime engine(app, settings, sockets);
        bool ok = engine.start().ok() && waitFor(app.loggedOn);
        if (ok) {
            // Buy 100 PETR4 at the limit price of 38.15, for the day.
            fix44::messages::NewOrderSingle order;
            order.setClOrdID("order-1");
            order.getRefInstrument().setSymbol("PETR4");
            order.setSide('1');
            order.setTransactTime(fix44::datetime::now_UTCTimestamp());
            order.getRefOrderQtyData().setOrderQty(100);
            order.setOrdType('2');
            order.setPrice(38.15);
            order.setTimeInForce('0');
            ok = engine.sendToTarget(order, session).ok() && waitFor(app.reported);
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
