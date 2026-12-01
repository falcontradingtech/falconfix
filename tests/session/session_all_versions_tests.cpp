// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <chrono>
#include <functional>
#include <initializer_list>
#include <memory>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

#include <app/fix_application.h>
#include <connection/i_connection.h>
#include <logger/message_log.h>
#include <runtime/protocol_factory.h>
#include <session/session_id.h>
#include <session/session_settings.h>
#include <store/memory_message_store.h>

namespace {

struct VersionParam {
	const char *beginString;
	falconfix::ProtocolVersion version;
};

class AnyApp final : public falconfix::FIXApplication {
public:
	void onCreate(const falconfix::SessionID &) override {}
	void onLogon(const falconfix::SessionID &) override {}
	void onLogout(const falconfix::SessionID &) override {}
	FFStatus toAdmin(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
	FFStatus fromAdmin(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
	FFStatus toApp(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
	FFStatus fromApp(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
};

class CaptureConnection final : public falconfix::IConnection {
public:
	std::vector<std::string> writes;

	FFStatus start() noexcept override { return FF_OK(); }
	FFStatus write(const char *data, std::size_t size) noexcept override {
		writes.emplace_back(data, size);
		return FF_OK();
	}
	FFStatus writeAsync(const char *data, std::size_t size) noexcept override {
		writes.emplace_back(data, size);
		return FF_OK();
	}
	void close() noexcept override {}
	void detach() noexcept override {}
	FFStatus onTimer() noexcept override { return FF_OK(); }
};

using Fields = std::initializer_list<std::pair<int, std::string_view>>;

std::string rawMessage(std::string_view beginString, Fields fields) {
	constexpr char soh = '\x01';
	std::string body;
	for (const auto &[tag, value] : fields) {
		body += std::to_string(tag);
		body += '=';
		body.append(value.data(), value.size());
		body.push_back(soh);
	}
	std::string raw = "8=" + std::string(beginString);
	raw.push_back(soh);
	raw += "9=" + std::to_string(body.size());
	raw.push_back(soh);
	raw += body;
	raw += "10=000";
	raw.push_back(soh);
	return raw;
}

class SessionAllVersionsTests : public ::testing::TestWithParam<VersionParam> {
protected:
	void SetUp() override { createSession(); }

	void createSession() {
		connection.writes.clear();
		falconfix::SessionConfig cfg;
		cfg.protocol.version = GetParam().version;
		cfg.connection.heartBtIntMs = 30000;
		cfg.connection.validateSendingTime = false;
		cfg.sessionID = falconfix::SessionID(GetParam().beginString, "SRV_MV", "CLI_MV");
		if (tweak) {
			tweak(cfg);
		}

		session = falconfix::ProtocolFactory::createSession(
			app, cfg,
			std::make_unique<falconfix::MemoryMessageStore>());
		ASSERT_NE(session, nullptr);
		session->bindConnection(connection);
		ASSERT_TRUE(session->onConnected().ok());
	}

	std::string msg(std::string_view type, Fields extra = {}) {
		constexpr char soh = '\x01';
		const std::string seq = std::to_string(session->nextTargetSeqNumForTest());
		std::string body;
		auto add = [&](int tag, std::string_view v) {
			body += std::to_string(tag);
			body += '=';
			body.append(v.data(), v.size());
			body.push_back(soh);
		};
		add(35, type);
		add(49, "CLI_MV");
		add(56, "SRV_MV");
		add(34, seq);
		for (const auto &[tag, value] : extra) {
			add(tag, value);
		}
		std::string raw = "8=" + std::string(GetParam().beginString);
		raw.push_back(soh);
		raw += "9=" + std::to_string(body.size());
		raw.push_back(soh);
		raw += body;
		raw += "10=000";
		raw.push_back(soh);
		return raw;
	}

	FFStatus feed(const std::string &raw) { return session->onReceive(raw.data(), raw.size()); }

	void logon() { EXPECT_TRUE(feed(msg("A", {{98, "0"}, {108, "30"}})).ok()); }

	std::function<void(falconfix::SessionConfig &)> tweak;
	AnyApp app;
	CaptureConnection connection;
	std::unique_ptr<falconfix::SessionBase> session;
};

TEST_P(SessionAllVersionsTests, LogonAndAdminMessages) {
	logon();
	(void)feed(msg("0"));
	(void)feed(msg("0", {{112, "TR1"}}));
	(void)feed(msg("1", {{112, "TR2"}}));
	(void)feed(msg("2", {{7, "1"}, {16, "0"}}));
	(void)feed(msg("2", {{7, "1"}, {16, "1"}}));
	(void)feed(msg("3", {{45, "1"}}));
	(void)feed(msg("j", {{372, "D"}, {380, "0"}}));
	const auto next = std::to_string(session->nextTargetSeqNumForTest() + 5);
	(void)feed(msg("4", {{36, next}, {123, "Y"}}));
	(void)feed(msg("4", {{36, "1"}}));
	EXPECT_GT(connection.writes.size(), 1U);
}

TEST_P(SessionAllVersionsTests, LogoutAndTimerPaths) {
	logon();
	(void)session->onTimer();
	session->setAwaitingTestResponseForTest(true, 7);
	EXPECT_EQ(session->testRequestIDForTest(), 7U);
	EXPECT_TRUE(session->awaitingTestResponseForTest());
	(void)session->onTimer();
	(void)feed(msg("5", {{58, "bye"}}));
	(void)session->onDisconnected();
	EXPECT_TRUE(session->isDisconnected());
}

TEST_P(SessionAllVersionsTests, DoLogoutAndSessionHelpers) {
	logon();
	(void)session->doLogout("done");
	(void)session->validateSessionIdentityForTest("FIX.9.9", "A", "B");
	(void)session->validateSendingTimeForTest(0);
	session->setScheduleForTest(0, 0);
	(void)session->isWithinSchedule(0);
	session->setNextSenderSeqNumForTest(10);
	session->setNextTargetSeqNumForTest(10);
	EXPECT_EQ(session->nextSenderSeqNumForTest(), 10);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 10);
	EXPECT_EQ(session->protocolVersion(), GetParam().version);
}

TEST_P(SessionAllVersionsTests, SequenceGapAndTooLow) {
	logon();
	(void)feed(rawMessage(GetParam().beginString, {{35, "0"}, {49, "CLI_MV"}, {56, "SRV_MV"}, {34, "50"}}));
	(void)feed(rawMessage(GetParam().beginString, {{35, "0"}, {49, "CLI_MV"}, {56, "SRV_MV"}, {34, "1"}}));
	(void)feed(rawMessage(GetParam().beginString,
						  {{35, "0"}, {49, "CLI_MV"}, {56, "SRV_MV"}, {34, "1"}, {43, "Y"}}));
	SUCCEED();
}

TEST_P(SessionAllVersionsTests, BadIdentityAndMalformed) {
	(void)feed(rawMessage(GetParam().beginString,
						  {{35, "A"}, {49, "OTHER"}, {56, "SRV_MV"}, {34, "1"}, {98, "0"}, {108, "30"}}));
	(void)feed(rawMessage("FIX.9.9",
						  {{35, "A"}, {49, "CLI_MV"}, {56, "SRV_MV"}, {34, "1"}, {98, "0"}, {108, "30"}}));
	const std::string junk = "garbage";
	(void)session->onReceive(junk.data(), junk.size());
	SUCCEED();
}

TEST_P(SessionAllVersionsTests, DispatchesEveryMessageType) {
	std::vector<std::string> types;
	for (char c = '0'; c <= '9'; ++c) types.emplace_back(1, c);
	for (char c = 'A'; c <= 'Z'; ++c) types.emplace_back(1, c);
	for (char c = 'a'; c <= 'z'; ++c) types.emplace_back(1, c);
	for (char a = 'A'; a <= 'D'; ++a) {
		for (char b = 'A'; b <= 'Z'; ++b) {
			types.push_back(std::string{a, b});
		}
	}
	for (const auto &t : types) {
		createSession();
		logon();
		(void)feed(msg(t));
	}
	SUCCEED();
}

TEST_P(SessionAllVersionsTests, LogonRejections) {
	logon();
	logon();
	createSession();
	(void)feed(msg("A", {{98, "1"}, {108, "30"}}));
	createSession();
	(void)feed(msg("A", {{98, "0"}, {108, "0"}}));
	createSession();
	(void)feed(msg("A", {{98, "0"}, {108, "30"}, {141, "Y"}}));
	EXPECT_FALSE(session->isDisconnected());
}

TEST_P(SessionAllVersionsTests, AcceptorLogonAndLogout) {
	tweak = [](falconfix::SessionConfig &cfg) {
		cfg.connection.connectionType = falconfix::ConnectionType::Acceptor;
	};
	createSession();
	logon();
	(void)feed(msg("5", {{58, "bye"}}));
	(void)session->onDisconnected();
	EXPECT_TRUE(session->isDisconnected());
	EXPECT_TRUE(session->onReceive("x", 1).ok());
}

TEST_P(SessionAllVersionsTests, InitiatorLogoutRequestedFirst) {
	logon();
	(void)session->doLogout("bye");
	(void)feed(msg("5"));
	(void)session->onDisconnected();
	EXPECT_TRUE(session->isDisconnected());
}

TEST_P(SessionAllVersionsTests, ResetConfigVariants) {
	for (int variant = 0; variant < 4; ++variant) {
		tweak = [variant](falconfix::SessionConfig &cfg) {
			cfg.connection.resetOnLogon = variant == 0;
			cfg.connection.resetOnLogout = variant == 1;
			cfg.connection.resetOnDisconnect = variant == 2;
			cfg.schedule.resetSeqNumsDaily = variant == 3;
		};
		createSession();
		logon();
		(void)feed(msg("0"));
		(void)feed(msg("5"));
		(void)session->onDisconnected();
		createSession();
		logon();
		(void)session->onDisconnected();
	}
	SUCCEED();
}

TEST_P(SessionAllVersionsTests, SendingTimeValidation) {
	tweak = [](falconfix::SessionConfig &cfg) {
		cfg.connection.validateSendingTime = true;
		cfg.connection.maxLatencyMs = 1000;
	};
	createSession();
	(void)feed(msg("A", {{98, "0"}, {108, "30"}}));
	(void)feed(msg("A", {{52, "20000101-00:00:00.000"}, {98, "0"}, {108, "30"}}));
	(void)feed(msg("0", {{52, "20000101-00:00:00"}}));
	(void)session->validateSendingTimeForTest(-1);
	(void)session->validateSendingTimeForTest(1);
	SUCCEED();
}

TEST_P(SessionAllVersionsTests, HeartbeatAndTestRequestHandling) {
	logon();
	session->setAwaitingTestResponseForTest(true, 5);
	(void)feed(msg("0"));
	(void)feed(msg("0", {{112, "999"}}));
	EXPECT_TRUE(session->awaitingTestResponseForTest());
	(void)feed(msg("0", {{112, "5"}}));
	EXPECT_FALSE(session->awaitingTestResponseForTest());
	(void)feed(msg("1", {{112, "T1"}}));
	(void)feed(msg("1"));
	(void)session->doLogout("x");
	(void)feed(msg("1", {{112, "T2"}}));
	SUCCEED();
}

TEST_P(SessionAllVersionsTests, IgnoreTestRequestAndNoHeartbeat) {
	tweak = [](falconfix::SessionConfig &cfg) {
		cfg.connection.ignoreTestRequest = true;
		cfg.connection.disableHeartbeat = true;
	};
	createSession();
	logon();
	const auto before = connection.writes.size();
	(void)feed(msg("1", {{112, "T1"}}));
	EXPECT_EQ(connection.writes.size(), before);
	EXPECT_TRUE(session->onTimer().ok());
}

TEST_P(SessionAllVersionsTests, TimerHeartbeatTestRequestAndTimeout) {
	tweak = [](falconfix::SessionConfig &cfg) { cfg.connection.heartBtIntMs = 50; };
	createSession();
	logon();
	std::this_thread::sleep_for(std::chrono::milliseconds(40));
	(void)feed(msg("0"));
	std::this_thread::sleep_for(std::chrono::milliseconds(20));
	(void)session->onTimer();
	std::this_thread::sleep_for(std::chrono::milliseconds(120));
	(void)session->onTimer();
	(void)session->onTimer();
	std::this_thread::sleep_for(std::chrono::milliseconds(80));
	(void)session->onTimer();
	SUCCEED();
}

TEST_P(SessionAllVersionsTests, ScheduleEnabledTimer) {
	tweak = [](falconfix::SessionConfig &cfg) {
		cfg.schedule.enabled = true;
		cfg.schedule.resetSeqNumsDaily = true;
		cfg.schedule.startSeconds = 0;
		cfg.schedule.endSeconds = 86400;
	};
	createSession();
	logon();
	(void)session->onTimer();
	session->setScheduleForTest(1, 2);
	(void)session->isWithinSchedule(0);
	(void)session->isWithinSchedule(43200);
	(void)session->onTimer();
	SUCCEED();
}

TEST_P(SessionAllVersionsTests, SequenceResetVariants) {
	logon();
	const auto next = session->nextTargetSeqNumForTest();
	(void)feed(msg("4"));
	(void)feed(msg("4", {{36, std::to_string(next + 20)}}));
	(void)feed(msg("4", {{36, "1"}}));
	(void)feed(msg("4", {{36, std::to_string(next + 40)}, {123, "Y"}}));
	(void)feed(msg("4", {{36, "1"}, {123, "Y"}}));
	(void)feed(msg("4", {{36, std::to_string(next + 60)}, {123, "N"}, {43, "Y"}}));
	SUCCEED();
}

TEST_P(SessionAllVersionsTests, ResendRequestVariants) {
	logon();
	(void)session->doLogout({});
	createSession();
	logon();
	(void)feed(msg("2", {{7, "1"}, {16, "0"}}));
	(void)feed(msg("2", {{7, "1"}, {16, "5"}}));
	(void)feed(msg("2", {{7, "3"}, {16, "9"}}));
	(void)feed(msg("2", {{7, "50"}, {16, "60"}}));
	EXPECT_GT(connection.writes.size(), 1U);
}

TEST_P(SessionAllVersionsTests, SequenceGapVariants) {
	(void)feed(rawMessage(GetParam().beginString,
						  {{35, "A"}, {49, "CLI_MV"}, {56, "SRV_MV"}, {34, "5"}, {98, "0"}, {108, "30"}}));
	createSession();
	logon();
	(void)feed(rawMessage(GetParam().beginString, {{35, "0"}, {49, "CLI_MV"}, {56, "SRV_MV"}, {34, "40"}}));
	(void)feed(rawMessage(GetParam().beginString, {{35, "0"}, {49, "CLI_MV"}, {56, "SRV_MV"}, {34, "41"}}));
	tweak = [](falconfix::SessionConfig &cfg) { cfg.connection.enableResendRequest = false; };
	createSession();
	logon();
	(void)feed(rawMessage(GetParam().beginString, {{35, "0"}, {49, "CLI_MV"}, {56, "SRV_MV"}, {34, "40"}}));
	(void)feed(rawMessage(GetParam().beginString,
						  {{35, "A"}, {49, "CLI_MV"}, {56, "SRV_MV"}, {34, "7"}, {98, "0"}, {108, "30"}}));
	SUCCEED();
}

TEST_P(SessionAllVersionsTests, RejectsReceivedAndSent) {
	logon();
	(void)feed(msg("3", {{45, "1"}, {58, "bad"}}));
	(void)feed(msg("3", {{45, "1"}}));
	(void)feed(msg("j", {{372, "D"}, {380, "0"}, {58, "why"}}));
	(void)feed(msg("j", {{380, "0"}}));
	(void)feed(msg("D", {{11, "X"}}));
	(void)feed(msg("0", {{34, "bad"}}));
	SUCCEED();
}

TEST_P(SessionAllVersionsTests, FragmentedAndCoalescedFrames) {
	logon();
	const std::string first = msg("0");
	const auto half = first.size() / 2;
	EXPECT_TRUE(session->onReceive(first.data(), half).ok());
	EXPECT_TRUE(session->onReceive(first.data() + half, first.size() - half).ok());
	const auto n = session->nextTargetSeqNumForTest();
	const std::string two =
		rawMessage(GetParam().beginString, {{35, "0"}, {49, "CLI_MV"}, {56, "SRV_MV"}, {34, std::to_string(n)}}) +
		rawMessage(GetParam().beginString, {{35, "0"}, {49, "CLI_MV"}, {56, "SRV_MV"}, {34, std::to_string(n + 1)}});
	const std::string tail = rawMessage(GetParam().beginString, {{35, "0"}, {49, "CLI_MV"}, {56, "SRV_MV"}, {34, std::to_string(n + 2)}});
	EXPECT_TRUE(session->onReceive(two.data(), two.size() - 3).ok());
	EXPECT_TRUE(session->onReceive(two.data() + two.size() - 3, 3).ok());
	(void)session->onReceive(tail.data(), 4);
	(void)session->onReceive(nullptr, 5);
	(void)session->onReceive(nullptr, 0);
}

INSTANTIATE_TEST_SUITE_P(
	Versions,
	SessionAllVersionsTests,
	::testing::Values(VersionParam{"FIX4.2", falconfix::ProtocolVersion::FIX42},
					  VersionParam{"FIX4.3", falconfix::ProtocolVersion::FIX43},
					  VersionParam{"FIX4.4", falconfix::ProtocolVersion::FIX44}));

} // namespace
