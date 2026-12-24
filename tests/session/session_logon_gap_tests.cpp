// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <atomic>
#include <string>
#include <vector>

#include <falconfix/app/fix_application.h>
#include <falconfix/runtime/protocol_factory.h>

#include <falconfix/fix44/engine/session.h>
#include <falconfix/fix44/messages/Logon.h>
#include <falconfix/connection/i_connection.h>
#include <falconfix/logger/message_log.h>
#include <falconfix/store/memory_message_store.h>
#include <falconfix/utils/fast_buffer.h>

#include <support/app_test_support.h>

namespace {

class TestApp final : public falconfix::FIXApplication {
public:
	std::atomic<int> onLogonCount{0};
	std::atomic<int> onLogoutCount{0};

	void onCreate(const falconfix::SessionID &) override {}
	void onLogon(const falconfix::SessionID &) override { ++onLogonCount; }
	void onLogout(const falconfix::SessionID &) override { ++onLogoutCount; }

	FFStatus toAdmin(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
	FFStatus fromAdmin(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
	FFStatus toApp(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
	FFStatus fromApp(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
};

class CapturingConnection final : public falconfix::IConnection {
public:
	std::vector<std::string> writes;
	bool disconnectCalled{false};

	FFStatus start() noexcept override { return FF_OK(); }

	FFStatus write(const char *data, std::size_t size) noexcept override {
		writes.emplace_back(data, size);
		return FF_OK();
	}

	FFStatus writeAsync(const char *data, std::size_t size) noexcept override {
		writes.emplace_back(data, size);
		return FF_OK();
	}

	void disconnect() noexcept override { disconnectCalled = true; }
	void close() noexcept override {}
	void detach() noexcept override {}
	FFStatus onTimer() noexcept override { return FF_OK(); }
};

std::string encodeLogon(int64_t seqNum, int heartBtInt, const falconfix::SessionID &sid) {
	fix44::messages::Logon logon;
	logon.setEncryptMethod(0);
	logon.setHeartBtInt(static_cast<fix44::types::INT>(heartBtInt));

	FFStatus rc = falconfix::prepareOutbound<fix44::engine::Dialect>(logon, seqNum, sid);
	EXPECT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);

	falconfix::FastBuffer out;
	rc = logon.toString(out);
	EXPECT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);

	return std::string(out.data(), out.size());
}

std::unique_ptr<falconfix::SessionBase> makeSession(TestApp &app,
													CapturingConnection &connection,
													std::string_view senderCompID,
													std::string_view targetCompID,
													bool enableResendRequest = true) {
	falconfix::SessionConfig cfg;
	cfg.protocol.version = falconfix::ProtocolVersion::FIX44;
	cfg.connection.heartBtIntMs = 30000;
	cfg.connection.validateSendingTime = false;
	cfg.connection.enableResendRequest = enableResendRequest;
	cfg.sessionID = falconfix::SessionID(app_test_support::beginString(), senderCompID, targetCompID);

	auto session = falconfix::ProtocolFactory::createSession(
		app,
		cfg,
		std::make_unique<falconfix::NullMessageLog>(),
		std::make_unique<falconfix::MemoryMessageStore>()
	);
	EXPECT_NE(session, nullptr);
	if (!session) {
		return nullptr;
	}

	session->bindConnection(connection);

	FFStatus rc = session->onConnected();
	EXPECT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);
	EXPECT_EQ(connection.writes.size(), 1U);

	return session;
}

} // namespace

TEST(FIXSessionTests, LogonWithSequenceGapIsProcessedAndRequestsResend) {
	TestApp app;
	CapturingConnection connection;

	auto session = makeSession(app, connection, "SERVER_GAP", "CLIENT_GAP");
	ASSERT_NE(session, nullptr);

	const falconfix::SessionID peerSid(app_test_support::beginString(), "CLIENT_GAP", "SERVER_GAP");
	ASSERT_EQ(session->nextTargetSeqNumForTest(), 1);

	const auto raw = encodeLogon(3, 30, peerSid);
	FFStatus rc = session->onReceive(raw.data(), raw.size());

	EXPECT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);
	EXPECT_EQ(app.onLogonCount.load(), 1);
	EXPECT_FALSE(connection.disconnectCalled);
	// Logon gap must not be consumed: target seq stays until the gap fill arrives.
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 1);

	ASSERT_EQ(connection.writes.size(), 2U);
	EXPECT_NE(connection.writes[1].find("35=2"), std::string::npos);
	EXPECT_NE(connection.writes[1].find("7=1"), std::string::npos);
	EXPECT_NE(connection.writes[1].find("16=3"), std::string::npos);
}

TEST(FIXSessionTests, InvalidLogonWithSequenceGapDoesNotRequestResend) {
	TestApp app;
	CapturingConnection connection;

	auto session = makeSession(app, connection, "SERVER_GAP_BAD", "CLIENT_GAP_BAD");
	ASSERT_NE(session, nullptr);

	const falconfix::SessionID peerSid(app_test_support::beginString(), "CLIENT_GAP_BAD", "SERVER_GAP_BAD");

	const auto raw = encodeLogon(5, 0, peerSid);
	FFStatus rc = session->onReceive(raw.data(), raw.size());

	EXPECT_FALSE(rc.ok());
	EXPECT_EQ(rc.code, falconfix::errors::code::fix::session::LOGON_FAILED);
	EXPECT_EQ(app.onLogonCount.load(), 0);

	ASSERT_EQ(connection.writes.size(), 2U);
	EXPECT_NE(connection.writes[1].find("35=5"), std::string::npos);
	for (const auto &w : connection.writes) {
		EXPECT_EQ(w.find("35=2"), std::string::npos);
	}
}

TEST(FIXSessionTests, LogonWithSequenceGapAndResendDisabledLogsOnWithoutResend) {
	TestApp app;
	CapturingConnection connection;

	auto session = makeSession(app, connection, "SERVER_GAP_NR", "CLIENT_GAP_NR", false);
	ASSERT_NE(session, nullptr);

	const falconfix::SessionID peerSid(app_test_support::beginString(), "CLIENT_GAP_NR", "SERVER_GAP_NR");

	const auto raw = encodeLogon(4, 30, peerSid);
	FFStatus rc = session->onReceive(raw.data(), raw.size());

	EXPECT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);
	EXPECT_EQ(app.onLogonCount.load(), 1);
	EXPECT_EQ(connection.writes.size(), 1U);
}
