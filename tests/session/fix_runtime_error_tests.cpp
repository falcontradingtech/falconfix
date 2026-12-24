// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <iterator>
#include <sstream>
#include <string>

#include <spdlog/spdlog.h>

#include <falconfix/app/fix_application.h>
#include <falconfix/config/fix_config.h>
#include <falconfix/runtime/fix_runtime.h>
#include <falconfix/socket/boost/boost_socket_context.h>

#include <support/app_test_support.h>
#include <support/test_runtime_support.h>

#if defined(FALCONFIX_ENABLE_FIX42) && defined(FALCONFIX_ENABLE_FIX44)
#include <falconfix/fix42/messages/Heartbeat.h>
#endif

namespace {

class NoopApp final : public falconfix::FIXApplication {
public:
	void onCreate(const falconfix::SessionID &) override {}
	void onLogon(const falconfix::SessionID &) override {}
	void onLogout(const falconfix::SessionID &) override {}
	FFStatus toAdmin(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
	FFStatus fromAdmin(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
	FFStatus toApp(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
	FFStatus fromApp(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
};

std::string acceptorConfig(int port) {
	std::ostringstream out;
	out << "[DEFAULT]\n";
	out << "ConnectionType=acceptor\n";
	out << "SocketAcceptHost=127.0.0.1\n";
	out << "SocketAcceptPort=" << port << "\n";
	out << "HeartBtInt=5\n";
	out << "StoreType=memory\n";
	out << "LogType=none\n\n";
	out << "[SESSION]\n";
	out << "BeginString=FIX.4.4\n";
	out << "SenderCompID=SERVER\n";
	out << "TargetCompID=CLIENT\n";
	return out.str();
}

} // namespace

TEST(FIXRuntimeTests, SecondStartReturnsEngineAlreadyRunning) {
	spdlog::drop_all();

	const int port = falconfix::test::nextTestPort();
	ASSERT_GT(port, 0);

	falconfix::socket::BoostSocketContext socketEngine;
	ASSERT_TRUE(socketEngine.start(2));

	NoopApp app;
	auto settings = falconfix::SessionSettings::fromConfig(
		falconfix::FIXConfig::parse(acceptorConfig(port)));

	falconfix::FIXRuntime engine(app, std::move(settings), socketEngine);

	FFStatus rc = engine.start();
	ASSERT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);

	const FFStatus second = engine.start();
	EXPECT_FALSE(second.ok());

	engine.stop();
	socketEngine.stop();
	spdlog::drop_all();
}

TEST(FIXRuntimeTests, SendAndLogoutToUnknownSessionFails) {
	spdlog::drop_all();

	const int port = falconfix::test::nextTestPort();
	ASSERT_GT(port, 0);

	falconfix::socket::BoostSocketContext socketEngine;
	ASSERT_TRUE(socketEngine.start(2));

	NoopApp app;
	auto settings = falconfix::SessionSettings::fromConfig(
		falconfix::FIXConfig::parse(acceptorConfig(port)));

	falconfix::FIXRuntime engine(app, std::move(settings), socketEngine);

	FFStatus rc = engine.start();
	ASSERT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);

	const falconfix::SessionID unknownSid(app_test_support::beginString(), "NOPE", "NADA");

	app_test_support::TestMessage msg = app_test_support::testMessage();
	EXPECT_FALSE(engine.sendToTarget(msg, unknownSid).ok());
	EXPECT_FALSE(engine.sendLogout(unknownSid, "no such session").ok());

	EXPECT_EQ(engine.findSession(unknownSid), nullptr);

	engine.stop();
	socketEngine.stop();
	spdlog::drop_all();
}

#if defined(FALCONFIX_ENABLE_FIX42) && defined(FALCONFIX_ENABLE_FIX44)
TEST(FIXRuntimeTests, SendToTargetRejectsMessageFromDifferentProtocol) {
	spdlog::drop_all();

	const int port = falconfix::test::nextTestPort();
	ASSERT_GT(port, 0);

	falconfix::socket::BoostSocketContext socketEngine;
	ASSERT_TRUE(socketEngine.start(2));

	NoopApp app;
	auto settings = falconfix::SessionSettings::fromConfig(
		falconfix::FIXConfig::parse(acceptorConfig(port)));

	falconfix::FIXRuntime engine(app, std::move(settings), socketEngine);

	FFStatus rc = engine.start();
	ASSERT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);

	// The session is FIX.4.4; a FIX.4.2 message must be rejected by the version check.
	const falconfix::SessionID sid(app_test_support::beginString(), "SERVER", "CLIENT");
	ASSERT_NE(engine.findSession(sid), nullptr);

	fix42::messages::Heartbeat msg;
	EXPECT_FALSE(engine.sendToTarget(msg, sid).ok());

	engine.stop();
	socketEngine.stop();
	spdlog::drop_all();
}
#endif

TEST(FIXRuntimeTests, DisconnectForTestClosesKnownSessionAndRejectsUnknown) {
	spdlog::drop_all();

	const int port = falconfix::test::nextTestPort();
	ASSERT_GT(port, 0);

	falconfix::socket::BoostSocketContext socketEngine;
	ASSERT_TRUE(socketEngine.start(2));

	NoopApp app;
	auto settings = falconfix::SessionSettings::fromConfig(
		falconfix::FIXConfig::parse(acceptorConfig(port)));

	falconfix::FIXRuntime engine(app, std::move(settings), socketEngine);

	FFStatus rc = engine.start();
	ASSERT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);

	const falconfix::SessionID knownSid(app_test_support::beginString(), "SERVER", "CLIENT");
	const falconfix::SessionID unknownSid(app_test_support::beginString(), "NOPE", "NADA");

	EXPECT_TRUE(engine.disconnectForTest(knownSid).ok());
	EXPECT_FALSE(engine.disconnectForTest(unknownSid).ok());

	engine.stop();
	socketEngine.stop();
	spdlog::drop_all();
}

TEST(FIXRuntimeTests, UnknownProtocolFailsSessionCreation) {
	spdlog::drop_all();

	const auto dir = falconfix::test::uniqueTempPath("unknown_begin_string");
	const bool loggingDisabled = falconfix::LogFactory::isLoggingDisabled();
	falconfix::LogFactory::setLoggingDisabled(false);

	const int port = falconfix::test::nextTestPort();
	ASSERT_GT(port, 0);

	falconfix::socket::BoostSocketContext socketEngine;
	ASSERT_TRUE(socketEngine.start(2));

	NoopApp app;

	// The program has no dictionary of this version, so ProtocolFactory::createSession returns nullptr and start()
	// reports SESSION_CREATE_FAILED.
	std::ostringstream cfg;
	cfg << "[DEFAULT]\n";
	cfg << "ConnectionType=acceptor\n";
	cfg << "SocketAcceptHost=127.0.0.1\n";
	cfg << "SocketAcceptPort=" << port << "\n";
	cfg << "HeartBtInt=5\n";
	cfg << "StoreType=memory\n";
	cfg << "LogType=file\n";
	cfg << "FileLogPath=" << dir.string() << "\n\n";
	cfg << "[SESSION]\n";
	cfg << "BeginString=FIX.4.0\n";
	cfg << "SenderCompID=SERVER\n";
	cfg << "TargetCompID=CLIENT\n";

	auto settings = falconfix::SessionSettings::fromConfig(
		falconfix::FIXConfig::parse(cfg.str()));

	FFStatus rc;
	{
		// It holds the log files open while it lives, and Windows does not delete an open file.
		falconfix::FIXRuntime engine(app, std::move(settings), socketEngine);
		rc = engine.start();
		engine.stop();
	}
	EXPECT_FALSE(rc.ok());
	socketEngine.stop();
	spdlog::drop_all();
	falconfix::LogFactory::setLoggingDisabled(loggingDisabled);

	std::string events;
	for (const auto &file : std::filesystem::directory_iterator(dir)) {
		std::ifstream in(file.path());
		events.append(std::istreambuf_iterator<char>(in), {});
	}
	EXPECT_NE(events.find("no FIX version for BeginString=FIX.4.0"), std::string::npos) << events;
	std::filesystem::remove_all(dir);
}

TEST(FIXRuntimeTests, AcceptorBindFailureIsReported) {
	spdlog::drop_all();

	const auto dir = falconfix::test::uniqueTempPath("bind_failure");
	const bool loggingDisabled = falconfix::LogFactory::isLoggingDisabled();
	falconfix::LogFactory::setLoggingDisabled(false);

	falconfix::socket::BoostSocketContext socketEngine;
	ASSERT_TRUE(socketEngine.start(2));

	NoopApp app;

	// A bind address that cannot belong to this host makes the acceptor's
	// connection->start() fail, exercising the connection-start error branch in
	// FIXRuntime::start() (the rc.ok() == false path after start()).
	std::ostringstream cfg;
	cfg << "[DEFAULT]\n";
	cfg << "ConnectionType=acceptor\n";
	cfg << "SocketAcceptHost=203.0.113.1\n"; // TEST-NET-3, not assignable locally
	cfg << "SocketAcceptPort=35010\n";
	cfg << "HeartBtInt=5\n";
	cfg << "StoreType=memory\n";
	cfg << "LogType=file\n";
	cfg << "FileLogPath=" << dir.string() << "\n\n";
	cfg << "[SESSION]\n";
	cfg << "BeginString=FIX.4.4\n";
	cfg << "SenderCompID=SERVER\n";
	cfg << "TargetCompID=CLIENT\n";

	auto settings = falconfix::SessionSettings::fromConfig(
		falconfix::FIXConfig::parse(cfg.str()));

	FFStatus rc;
	{
		// It holds the log files open while it lives, and Windows does not delete an open file.
		falconfix::FIXRuntime engine(app, std::move(settings), socketEngine);
		rc = engine.start();
		engine.stop();
	}
	EXPECT_FALSE(rc.ok());
	socketEngine.stop();
	spdlog::drop_all();
	falconfix::LogFactory::setLoggingDisabled(loggingDisabled);

	std::ifstream in(dir / "FIX-4-4-SERVER-CLIENT.engine.log");
	const std::string log(std::istreambuf_iterator<char>(in), {});
	EXPECT_NE(log.find("did not start: " + falconfix::errors::format_error(rc)), std::string::npos) << log;
	in.close();
	std::filesystem::remove_all(dir);
}

