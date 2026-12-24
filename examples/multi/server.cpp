// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

// A server of two FIX versions in one engine: the sessions of server.ini, 4.2 and 4.4, each on its port. It answers each
// NewOrderSingle with an ExecutionReport of the same version that accepts it, and ends when both sessions have logged
// out. Guide: README.md, next to this file.
//
//   example_multi_server [server.ini]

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
#include <string>
#include <thread>

using falconfix::FIXMessageRef;
using falconfix::SessionID;

inline constexpr std::chrono::seconds give_up{30}; // without a client by then, the example failed

// The application: the engine calls it from its own threads, hence the atomics.
class ServerApp final : public falconfix::FIXApplication {
    uint32_t m_orders{0};

public:
    falconfix::FIXRuntime *engine{nullptr};
    std::atomic<uint32_t> loggedOut{0};

    void onCreate(const SessionID &) override {}

    void onLogon(const SessionID &) override {}

    void onLogout(const SessionID &) override { ++loggedOut; }

    FFStatus toAdmin(FIXMessageRef, const SessionID &) noexcept override { return FF_OK(); }

    FFStatus fromAdmin(FIXMessageRef, const SessionID &) noexcept override { return FF_OK(); }

    FFStatus toApp(FIXMessageRef, const SessionID &) noexcept override { return FF_OK(); }

    FFStatus fromApp(FIXMessageRef message, const SessionID &session) noexcept override {
        if (message.is<fix42::messages::NewOrderSingle>()) {
            return accept(message.as<fix42::messages::NewOrderSingle>(), session);
        }
        if (message.is<fix44::messages::NewOrderSingle>()) {
            return accept(message.as<fix44::messages::NewOrderSingle>(), session);
        }
        return FF_OK();
    }

private:
    // One accept for each version: the compiler picks it by the type of the order.
    FFStatus accept(const fix42::messages::NewOrderSingle &order, const SessionID &session) noexcept {
        fix42::messages::ExecutionReport report;
        fill(report, order);
        report.setExecTransType('0'); // New; only in 4.2
        report.setSymbol(order.getSymbol().view());
        report.setLeavesQty(order.getOrderQty());
        report.setTransactTime(fix42::datetime::now_UTCTimestamp());
        return engine->sendToTarget(report, session);
    }

    FFStatus accept(const fix44::messages::NewOrderSingle &order, const SessionID &session) noexcept {
        fix44::messages::ExecutionReport report;
        fill(report, order);
        report.getRefInstrument().setSymbol(order.getRefInstrument().getSymbol().view());
        report.setLeavesQty(order.getRefOrderQtyData().getOrderQty());
        report.setTransactTime(fix44::datetime::now_UTCTimestamp());
        return engine->sendToTarget(report, session);
    }

    // The fields that are the same in both versions.
    template <typename Report, typename Order>
    void fill(Report &report, const Order &order) {
        const std::string id = "server-" + std::to_string(++m_orders);
        report.setOrderID(id);
        report.setExecID(id);
        report.setClOrdID(order.getClOrdID().view());
        report.setExecType('0'); // New
        report.setOrdStatus('0');
        report.setSide(order.getSide());
        report.setCumQty(0);
        report.setAvgPx(0);
    }
};

int main(int argc, char **argv) {
    try {
        const auto settings = falconfix::SessionSettings::fromFile(argc > 1 ? argv[1] : "server.ini");

        falconfix::socket::BoostSocketContext sockets;
        sockets.start(1); // the number of threads
        ServerApp app;
        // The engine creates the log and the store of each session, from the LogType (screen, file or none) and the
        // StoreType (memory, file or none) of the settings: there is no object of them to create here. All the
        // options, the rotation of the files too, are in ../fix44/server.ini.
        falconfix::FIXRuntime engine(app, settings, sockets);
        app.engine = &engine;
        const bool started = engine.start().ok();
        const auto deadline = std::chrono::steady_clock::now() + give_up;
        while (started && app.loggedOut < 2 && std::chrono::steady_clock::now() < deadline) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        engine.stop();
        sockets.stop();
        return started && app.loggedOut == 2 ? EXIT_SUCCESS : EXIT_FAILURE;
    }
    catch (const std::exception &error) { // a mistake in the INI
        std::cerr << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
