// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <falconfix/app/fix_application.h>
#include <falconfix/runtime/fix_runtime.h>
#include <falconfix/socket/boost/boost_socket_context.h>

#include <support/test_runtime_support.h>

#include <spdlog/spdlog.h>

#include <atomic>
#include <chrono>
#include <thread>

namespace {

class TestApp final : public falconfix::FIXApplication {
public:
    std::atomic<int32_t> onCreateCount{0};
    std::atomic<int32_t> onLogonCount{0};
    std::atomic<int32_t> onLogoutCount{0};

    void onCreate(const falconfix::SessionID &) override {
        ++onCreateCount;
    }

    void onLogon(const falconfix::SessionID &) override {
        ++onLogonCount;
    }

    void onLogout(const falconfix::SessionID &) override {
        ++onLogoutCount;
    }

    FFStatus toAdmin(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override {
        return FF_OK();
    }

    FFStatus fromAdmin(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override {
        return FF_OK();
    }

    FFStatus toApp(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override {
        return FF_OK();
    }

    FFStatus fromApp(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override {
        return FF_OK();
    }
};

static constexpr std::string_view serverCfg = R"ini(
[DEFAULT]
ConnectionType=acceptor
SocketAcceptHost=127.0.0.1
SocketAcceptPort={port}
HeartBtInt=5
StoreType=memory
LogType=screen

[SESSION]
BeginString=FIX.4.4
SenderCompID=SERVER
TargetCompID=CLIENT
)ini";

static constexpr std::string_view clientCfg = R"ini(
[DEFAULT]
ConnectionType=initiator
SocketConnectHost=127.0.0.1
SocketConnectPort={port}
HeartBtInt=5
StoreType=memory
LogType=screen

[SESSION]
BeginString=FIX.4.4
SenderCompID=CLIENT
TargetCompID=SERVER
)ini";

} // namespace

TEST(FIXSessionTests, ClientServerLogonHandshakeTwoThreads) {
    spdlog::drop_all();
    falconfix::socket::BoostSocketContext socketEngine;
    ASSERT_TRUE(socketEngine.start(2));
    TestApp serverApp;
    TestApp clientApp;
    const int32_t port = falconfix::test::findFreeLoopbackPort();
    auto serverSettings = falconfix::SessionSettings::fromConfig(falconfix::FIXConfig::parse(falconfix::test::withPort(serverCfg, port)));
    auto clientSettings = falconfix::SessionSettings::fromConfig(falconfix::FIXConfig::parse(falconfix::test::withPort(clientCfg, port)));
    falconfix::FIXRuntime serverEngine(serverApp, std::move(serverSettings), socketEngine);
    falconfix::FIXRuntime clientEngine(clientApp, std::move(clientSettings), socketEngine);
    FFStatus serverStartRc = FF_OK();
    FFStatus clientStartRc = FF_OK();
    std::thread serverThread([&]() {
        serverStartRc = serverEngine.start();
    });
    serverThread.join();
    ASSERT_TRUE(serverStartRc.ok()) << falconfix::errors::format_error(serverStartRc);
    std::thread clientThread([&]() {
        clientStartRc = clientEngine.start();
    });
    clientThread.join();
    ASSERT_TRUE(clientStartRc.ok()) << falconfix::errors::format_error(clientStartRc);
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
    while (std::chrono::steady_clock::now() < deadline) {
        if (serverApp.onLogonCount.load() > 0 && clientApp.onLogonCount.load() > 0) {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    EXPECT_EQ(serverApp.onCreateCount.load(), 1);
    EXPECT_EQ(clientApp.onCreateCount.load(), 1);
    EXPECT_GT(serverApp.onLogonCount.load(), 0);
    EXPECT_GT(clientApp.onLogonCount.load(), 0);
    std::thread clientStopThread([&]() {
        clientEngine.stop();
    });
    clientStopThread.join();
    const auto logoutDeadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
    while (std::chrono::steady_clock::now() < logoutDeadline) {
        if (serverApp.onLogoutCount.load() > 0) {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    EXPECT_GT(serverApp.onLogoutCount.load(), 0);
    std::thread serverStopThread([&]() {
        serverEngine.stop();
    });
    serverStopThread.join();
    socketEngine.stop();
    spdlog::drop_all();
}

