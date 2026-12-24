// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

// A FIX 4.4 server: it accepts the session of server.ini, answers each NewOrderSingle with an ExecutionReport that
// accepts it, and ends when its client logs out. Guide: README.md, next to this file.
//
//   example_fix44_server [server.ini]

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
    std::atomic<bool> loggedOut{false};

    void onCreate(const SessionID &) override {}

    void onLogon(const SessionID &) override {}

    void onLogout(const SessionID &) override { loggedOut = true; }

    FFStatus toAdmin(FIXMessageRef, const SessionID &) noexcept override { return FF_OK(); }

    FFStatus fromAdmin(FIXMessageRef, const SessionID &) noexcept override { return FF_OK(); }

    FFStatus toApp(FIXMessageRef, const SessionID &) noexcept override { return FF_OK(); }

    FFStatus fromApp(FIXMessageRef message, const SessionID &session) noexcept override {
        if (message.is<fix44::messages::NewOrderSingle>()) {
            return accept(message.as<fix44::messages::NewOrderSingle>(), session);
        }
        return FF_OK();
    }

private:
    FFStatus accept(const fix44::messages::NewOrderSingle &order, const SessionID &session) noexcept {
        const std::string id = "server-" + std::to_string(++m_orders);
        const auto &quantity = order.getRefOrderQtyData().getOrderQty();

        fix44::messages::ExecutionReport report;
        report.setOrderID(id);
        report.setExecID(id);
        report.setClOrdID(order.getClOrdID().view());
        report.setExecType('0'); // New
        report.setOrdStatus('0');
        report.getRefInstrument().setSymbol(order.getRefInstrument().getSymbol().view());
        report.setSide(order.getSide());
        report.setLeavesQty(quantity);
        report.setCumQty(0);
        report.setAvgPx(0);
        report.setTransactTime(fix44::datetime::now_UTCTimestamp());
        return engine->sendToTarget(report, session);
    }
};

int main(int argc, char **argv) {
    try {
        const auto settings = falconfix::SessionSettings::fromFile(argc > 1 ? argv[1] : "server.ini");

        falconfix::socket::BoostSocketContext sockets;
        sockets.start(1); // the number of threads
        ServerApp app;
        // The engine creates the log and the store of each session, from the LogType (screen, file or none) and the
        // StoreType (memory, file or none) of the settings: there is no object of them to create here. server.ini has
        // all the options, the rotation of the files too.
        // Without a file, the same settings can come from the code (falconfix/config/fix_config.h):
        //   SessionSettings::fromConfig(FIXConfig::parse("[DEFAULT]\nLogType=file\nFileLogPath=logs\nFileLogRotateDaily=Y\n"
        //                                                "StoreType=file\nFileStorePath=store\n..."))
        falconfix::FIXRuntime engine(app, settings, sockets);
        app.engine = &engine;
        const bool started = engine.start().ok();
        const auto deadline = std::chrono::steady_clock::now() + give_up;
        while (started && !app.loggedOut && std::chrono::steady_clock::now() < deadline) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        engine.stop();
        sockets.stop();
        return started && app.loggedOut ? EXIT_SUCCESS : EXIT_FAILURE;
    }
    catch (const std::exception &error) { // a mistake in the INI
        std::cerr << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
