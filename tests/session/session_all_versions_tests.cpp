// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <algorithm>
#include <chrono>
#include <functional>
#include <initializer_list>
#include <memory>
#include <string>
#include <string_view>
#include <thread>
#include <tuple>
#include <utility>
#include <vector>

#include <falconfix/app/fix_application.h>
#include <falconfix/connection/i_connection.h>
#include <falconfix/logger/message_log.h>
#include <falconfix/runtime/protocol_factory.h>
#include <falconfix/session/session_id.h>
#include <falconfix/session/session_settings.h>
#include <falconfix/store/memory_message_store.h>
#include <falconfix/store/message_store_base.h>

#include <falconfix/fix42/engine/session.h>
#include <falconfix/fix43/engine/session.h>
#include <falconfix/fix44/engine/session.h>

#include <support/test_check_sum.h>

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
	bool failAdmin{false};
	FFStatus toAdmin(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override {
		if (failAdmin) {
			return FF_SYS_ERR(BAD_ALLOC);
		}
		return FF_OK();
	}
	FFStatus inboundResult{FF_OK()};
	FFStatus fromAdmin(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return inboundResult; }
	FFStatus toApp(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
	FFStatus fromApp(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
};

class CaptureConnection final : public falconfix::IConnection {
public:
	std::vector<std::string> writes;

	FFStatus start() noexcept override { return FF_OK(); }
	bool failWrite{false};
	FFStatus write(const char *data, std::size_t size) noexcept override {
		if (failWrite) {
			return FF_SYS_ERR(BAD_ALLOC);
		}
		writes.emplace_back(data, size);
		return FF_OK();
	}
	FFStatus writeAsync(const char *data, std::size_t size) noexcept override {
		writes.emplace_back(data, size);
		return FF_OK();
	}
	void disconnect() noexcept override {}
	void close() noexcept override {}
	void detach() noexcept override {}
	FFStatus onTimer() noexcept override { return FF_OK(); }
};

using Fields = std::initializer_list<std::pair<int, std::string_view>>;

bool hasSendingTime(Fields fields) {
	return std::any_of(fields.begin(), fields.end(), [](const auto &field) { return field.first == 52; });
}

// Writes a SendingTime when the fields have none: every message must carry it.
std::string rawMessage(std::string_view beginString, Fields fields) {
	constexpr char soh = '\x01';
	std::string body;
	for (const auto &[tag, value] : fields) {
		body += std::to_string(tag);
		body += '=';
		body.append(value.data(), value.size());
		body.push_back(soh);
	}
	if (!hasSendingTime(fields)) {
		body += "52=20260101-00:00:00\x01";
	}
	std::string raw = "8=" + std::string(beginString);
	raw.push_back(soh);
	raw += "9=" + std::to_string(body.size());
	raw.push_back(soh);
	raw += body;
	raw += falconfix::test::checkSumField(raw);
	return raw;
}

struct StoreFlags {
	bool failOutgoing{false};
	bool failIncoming{false};
	bool failGet{false};
	std::vector<std::tuple<int64_t, bool, std::string>> preload;
};

class FlagStore final : public falconfix::MessageStoreBase {
public:
	explicit FlagStore(const StoreFlags &flags) noexcept : MessageStoreBase(true), m_flags(flags) {
		for (const auto &[seq, admin, raw] : flags.preload) {
			m_outgoing.push_back({seq, admin ? "0" : "D", admin, raw});
		}
	}

	FFStatus getOutgoing(int64_t b, int64_t e,
						 std::vector<falconfix::StoredMessageView> &out) const noexcept override {
		if (m_flags.failGet) {
			return FF_SYS_ERR(BAD_ALLOC);
		}
		return MessageStoreBase::getOutgoing(b, e, out);
	}

	FFStatus storeOutgoing(int64_t seqNum,
						   std::string_view msgType,
						   bool admin,
						   std::string_view raw) noexcept override {
		if (m_flags.failOutgoing) {
			return FF_SYS_ERR(BAD_ALLOC);
		}
		try {
			m_outgoing.push_back({seqNum, std::string(msgType), admin, std::string(raw)});
			return FF_OK();
		}
		catch (...) {
			return FF_SYS_ERR(BAD_ALLOC);
		}
	}

	FFStatus storeIncoming(int64_t, std::string_view) noexcept override {
		if (m_flags.failIncoming) {
			return FF_SYS_ERR(BAD_ALLOC);
		}
		return FF_OK();
	}

private:
	const StoreFlags &m_flags;
};

std::string sohText(std::string s) {
	for (auto &c : s) {
		if (c == '|') {
			c = '\x01';
		}
	}
	return s;
}

std::string framed(std::string_view begin, std::string body, std::string tail = {}) {
	body = sohText(body);
	const std::string raw = sohText("8=" + std::string(begin) + "|9=" + std::to_string(body.size()) + "|") + body;
	return raw + (tail.empty() ? falconfix::test::checkSumField(raw) : sohText(tail));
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
			app, cfg, std::make_unique<falconfix::NullMessageLog>(),
			std::make_unique<FlagStore>(storeFlags));
		ASSERT_NE(session, nullptr);
		session->bindConnection(connection);
		const bool injected = app.failAdmin || connection.failWrite || storeFlags.failOutgoing;
		const auto rc = session->onConnected();
		if (!injected) {
			ASSERT_TRUE(rc.ok());
		}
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
		if (!hasSendingTime(extra)) {
			add(52, "20260101-00:00:00");
		}
		for (const auto &[tag, value] : extra) {
			add(tag, value);
		}
		std::string raw = "8=" + std::string(GetParam().beginString);
		raw.push_back(soh);
		raw += "9=" + std::to_string(body.size());
		raw.push_back(soh);
		raw += body;
		raw += falconfix::test::checkSumField(raw);
		return raw;
	}

	FFStatus feed(const std::string &raw) { return session->onReceive(raw.data(), raw.size()); }

	void logon() { EXPECT_TRUE(feed(msg("A", {{98, "0"}, {108, "30"}})).ok()); }

	std::function<void(falconfix::SessionConfig &)> tweak;
	StoreFlags storeFlags;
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
	tweak = [](falconfix::SessionConfig &cfg) { cfg.connection.validateRequiredFields = false; };
	for (const auto &t : types) {
		createSession();
		logon();
		(void)feed(msg(t));
	}
	SUCCEED();
}

TEST_P(SessionAllVersionsTests, LogonRejections) {
	logon();
	(void)feed(msg("A", {{98, "0"}, {108, "30"}}));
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
	(void)feed(framed(GetParam().beginString, "35=A|49=CLI_MV|56=SRV_MV|34=1|98=0|108=30|"));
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

TEST_P(SessionAllVersionsTests, ResendRequestReplaysStoredMessages) {
	const std::string bs = GetParam().beginString;
	auto full = [&](int seq) {
		return framed(bs, "35=D|49=SRV_MV|56=CLI_MV|34=" + std::to_string(seq) + "|52=20240101-00:00:00|");
	};
	auto noSending = [&](int seq) {
		return framed(bs, "35=D|49=SRV_MV|56=CLI_MV|34=" + std::to_string(seq) + "|");
	};
	storeFlags.preload = {{1, true, full(1)},
						  {3, false, full(3)},
						  {4, false, "garbage"},
						  {5, true, full(5)},
						  {7, false, noSending(7)},
						  {8, false, full(8)}};
	createSession();
	logon();
	connection.writes.clear();
	(void)feed(msg("2", {{7, "1"}, {16, "20"}}));
	EXPECT_FALSE(connection.writes.empty());

	(void)feed(msg("2", {{7, "1"}, {16, "0"}}));

	connection.failWrite = true;
	(void)feed(msg("2", {{7, "1"}, {16, "20"}}));
	connection.failWrite = false;

	storeFlags.failGet = true;
	createSession();
	logon();
	(void)feed(msg("2", {{7, "1"}, {16, "20"}}));
}

TEST_P(SessionAllVersionsTests, LogoutWhileAwaitingResendClosesWithoutSendingLogout) {
	tweak = [](falconfix::SessionConfig &cfg) { cfg.connection.enableResendRequest = true; };
	createSession();
	logon();

	const auto gapSeq = std::to_string(session->nextTargetSeqNumForTest() + 3);
	const std::string gap = rawMessage(
		GetParam().beginString, {{35, "0"}, {49, "CLI_MV"}, {56, "SRV_MV"}, {34, gapSeq}});
	(void)feed(gap);

	connection.writes.clear();
	EXPECT_TRUE(session->doLogout("while awaiting resend").ok());
	EXPECT_TRUE(connection.writes.empty());
}

TEST_P(SessionAllVersionsTests, LogonWithGapFromPendingBufferIsConsumed) {
	tweak = [](falconfix::SessionConfig &cfg) { cfg.connection.enableResendRequest = true; };
	createSession();

	const std::string raw = rawMessage(
		GetParam().beginString,
		{{35, "A"}, {49, "CLI_MV"}, {56, "SRV_MV"}, {34, "5"}, {98, "0"}, {108, "30"}});
	const auto half = raw.size() / 2;
	EXPECT_TRUE(session->onReceive(raw.data(), half).ok());
	(void)session->onReceive(raw.data() + half, raw.size() - half);
	EXPECT_FALSE(connection.writes.empty());
}

TEST_P(SessionAllVersionsTests, SendFailurePaths) {
	app.failAdmin = true;
	createSession();
	(void)feed(msg("A", {{98, "0"}, {108, "30"}}));

	app.failAdmin = false;
	connection.failWrite = true;
	createSession();
	(void)feed(msg("A", {{98, "0"}, {108, "30"}}));

	connection.failWrite = false;
	storeFlags.failOutgoing = true;
	createSession();
	(void)feed(msg("A", {{98, "0"}, {108, "30"}}));
	(void)session->onTimer();

	storeFlags.failOutgoing = false;
	storeFlags.failIncoming = true;
	createSession();
	(void)feed(msg("A", {{98, "0"}, {108, "30"}}));
	(void)feed(msg("0"));
}

// 373 carries the value the FIX specification gives to the reason, not its position in an enum.
TEST_P(SessionAllVersionsTests, RejectCarriesTheReasonOfTheSpecification) {
	logon();
	connection.writes.clear();
	(void)feed(msg("ZZ"));
	ASSERT_EQ(connection.writes.size(), 1U);
	EXPECT_NE(connection.writes[0].find("\x01" "373=11\x01"), std::string::npos);
}

// "Other" (99) is a reason only from FIX 4.4 on: before it, the Reject goes without 373.
TEST_P(SessionAllVersionsTests, RejectLeavesOutAReasonTheVersionDoesNotDefine) {
	logon();
	connection.writes.clear();
	app.inboundResult = FF_FIX_VALIDATION_ERR(ENCODE_FAILED, 0); // has no reason of its own
	(void)feed(msg("0"));
	ASSERT_EQ(connection.writes.size(), 1U);
	const std::string &reject = connection.writes[0];
	EXPECT_NE(reject.find("\x01" "35=3\x01"), std::string::npos);
	EXPECT_NE(reject.find("\x01" "58="), std::string::npos);
	if (GetParam().version == falconfix::ProtocolVersion::FIX44) {
		EXPECT_NE(reject.find("\x01" "373=99\x01"), std::string::npos);
	}
	else {
		EXPECT_EQ(reject.find("\x01" "373="), std::string::npos);
	}
}

TEST(SessionRules, EachVersionDefinesItsReasons) {
	using falconfix::ProtocolVersion;
	using falconfix::RejectReason;
	constexpr auto fix42 = falconfix::sessionRulesOf(ProtocolVersion::FIX42);
	constexpr auto fix44 = falconfix::sessionRulesOf(ProtocolVersion::FIX44);
	EXPECT_TRUE(falconfix::definesRejectReason(fix42, RejectReason::InvalidMsgType));
	EXPECT_FALSE(falconfix::definesRejectReason(fix42, RejectReason::TagAppearsMoreThanOnce));
	EXPECT_TRUE(falconfix::definesRejectReason(fix44, RejectReason::TagAppearsMoreThanOnce));
	EXPECT_TRUE(falconfix::definesRejectReason(fix44, RejectReason::Other));
}

#define FALCON_HELPER_TESTS(NS, NAME)                                                              \
	TEST(NAME, ClassifySeqNumAndRejectReasons) {                                                  \
		namespace code = falconfix::errors::code;                                                  \
		using falconfix::SeqNumState;                                                             \
		EXPECT_EQ(falconfix::classifySeqNum(5, 5, false), SeqNumState::Expected);                 \
		EXPECT_EQ(falconfix::classifySeqNum(6, 5, false), SeqNumState::Gap);                      \
		EXPECT_EQ(falconfix::classifySeqNum(4, 5, true), SeqNumState::PossDupOld);                \
		EXPECT_EQ(falconfix::classifySeqNum(4, 5, false), SeqNumState::InvalidOld);               \
		const FFStatus all[] = {                                                                   \
			FF_FIX_PARSE_ERR(UNKNOWN_FIELD_ID, 1),   FF_FIX_PARSE_ERR(INVALID_FIELD_VALUE, 1),     \
			FF_FIX_VALIDATION_ERR(INVALID_FIELD_VALUE, 1), FF_FIX_PARSE_ERR(UNEXPECTED_FIELD, 1),  \
			FF_FIX_PARSE_ERR(OUT_OF_RANGE, 1),       FF_FIX_PARSE_ERR(DUPLICATE_TAG, 1),           \
			FF_FIX_PARSE_ERR(MALFORMED_TAG, 1),      FF_FIX_PARSE_ERR(MISSING_EQUALS, 1),          \
			FF_FIX_PARSE_ERR(MISSING_SOH, 1),        FF_FIX_PARSE_ERR(DECODE_FAILED, 1),           \
			FF_FIX_PARSE_ERR(INVALID_LENGTH, 1),     FF_FIX_PARSE_ERR(INVALID_CHECKSUM, 1),        \
			FF_FIX_PARSE_ERR(INVALID_MESSAGE_TYPE, 1), FF_FIX_VALIDATION_ERR(MISSING_REQUIRED, 1), \
			FF_FIX_VALIDATION_ERR(REQUIRED_GROUP_EMPTY, 1), FF_FIX_VALIDATION_ERR(GROUP_COUNT_MISMATCH, 1), \
			FF_FIX_VALIDATION_ERR(COMPONENT_VALIDATION_FAILED, 1), FF_SOCKET_ERR(BUFFER_UNDERFLOW)}; \
		for (const auto &rc : all) {                                                               \
			(void)falconfix::toRejectReason(rc);                                           \
		}                                                                                          \
	}                                                                                              \
																								   \
	TEST(NAME, ParseTCPFrameBranches) {                                                            \
		using falconfix::TCPFrameView;                                                            \
		const std::string_view bs = #NS == std::string_view("fix42") ? "FIX.4.2" :                 \
			#NS == std::string_view("fix43") ? "FIX.4.3" : "FIX.4.4";                              \
		const std::string base = "35=0|49=A|56=B|34=1|52=20240101-00:00:00|";                      \
		TCPFrameView v;                                                                            \
		const std::string ok = framed(bs, base + "43=Y|97=Y|");                                    \
		EXPECT_TRUE(falconfix::parseTCPFrame<NS::engine::Dialect>(ok.data(), ok.size(), v).ok());                                  \
		EXPECT_TRUE(v.possDup);                                                                    \
		EXPECT_TRUE(v.possResend);                                                                 \
		const std::string unk = framed(bs, "35=ZZ|49=A|56=B|34=1|52=20240101-00:00:00|");          \
		(void)falconfix::parseTCPFrame<NS::engine::Dialect>(unk.data(), unk.size(), v);                                            \
		EXPECT_FALSE(falconfix::parseTCPFrame<NS::engine::Dialect>(nullptr, 30, v).ok());                                          \
		EXPECT_TRUE(falconfix::isIncompleteTCPFrame(falconfix::parseTCPFrame<NS::engine::Dialect>(ok.data(), 5, v)));             \
		for (std::size_t n = 20; n < ok.size(); ++n) {                                             \
			(void)falconfix::parseTCPFrame<NS::engine::Dialect>(ok.data(), n, v);                                                  \
		}                                                                                          \
		const std::string cases[] = {                                                              \
			sohText("X=FIX|9=5|35=0|10=000|"),                                                     \
			sohText("9=5|8=FIX.4.4|35=0|10=000|10=000|"),                                          \
			sohText("8=FIX.4.4|8=5|35=0|10=000|10=000|"),                                          \
			sohText("8=FIX.4.4|9=0|35=0|49=A|56=B|34=1|10=000|"),                                  \
			sohText("8=FIX.4.4|9=X|35=0|49=A|56=B|34=1|10=000|"),                                  \
			sohText("8=FIX.4.4|9=5000|35=0|49=A|56=B|34=1|10=000|"),                               \
			framed(bs, "49=A|56=B|34=1|52=20240101-00:00:00|"),                                    \
			framed(bs, "35=0|56=B|34=1|52=20240101-00:00:00|"),                                    \
			framed(bs, "35=0|49=A|34=1|52=20240101-00:00:00|"),                                    \
			framed(bs, "35=0|49=A|56=B|52=20240101-00:00:00|"),                                    \
			framed(bs, "35=0|49=A|56=B|34=1|52=bad|"),                                             \
			framed(bs, "35=0|49=A|56=B|34=1|5X=1|"),                                               \
			framed(bs, "35=0|49=A|56=B|34=1|52=20240101-00:00:00|", "11=000|"),                    \
			framed(bs, "35=0|49=A|56=B|34=1|52=20240101-00:00:00|", "10=00|"),                     \
			framed(bs, "35=0|49=A|56=B|34=1|52=20240101-00:00:00|", "10"),                         \
			framed(bs, "35=0|49=A|56=B|34=1|52=20240101-00:00:00|", "10=000"),                     \
			framed(bs, "35=0|49=A|56=B|34=1|52=20240101-00:00:00|43=N|97=N|"),                     \
			framed(bs, "35=0|49=A|56=B|34=1|52=20240101-00:00:00|"),                               \
			framed(bs, "35|49=A|56=B|34=1|"),                                                      \
			framed(bs, "35=0|49=A|56=B|34=1"),                                                     \
			framed(bs, "35=0"),                                                                    \
			framed(bs, "3X=0|49=A|"),                                                              \
			sohText("8=FIX.4.4|9=20|35=0|49=A|10"),                                                \
			sohText("8=FIX.4.4|9"),                                                                \
			sohText("8=FIX.4.4|9=20|"),                                                            \
			sohText("8=FIX.4.4|9=20|3"),                                                           \
			sohText("8=FIX.4.4|9=2|35=0|10"),                                                      \
			sohText("8=FIX.4.4|9=2|35=0|10=000|1234567890|"),                                      \
			sohText("8=FIX.4.4|9=2|3X=0|10=000|1234567890|"),                                      \
			sohText("8=FIX.4.4|9=3|35=0|10=000|1234567890|"),                                      \
			sohText("8=FIX.4.4|9=4|35=0|10=000|1234567890|"),                                      \
			sohText("8=FIX.4.4|9=5|35=0|10=000|1234567890|"),                                      \
			sohText("8FIX.4.4|9=5|35=0|10=000|1234567890|"),                                       \
			sohText("8=FIX.4.4999999999999999|9=5|1234567890"),                                    \
		};                                                                                         \
		for (const auto &c : cases) {                                                              \
			(void)falconfix::parseTCPFrame<NS::engine::Dialect>(c.data(), c.size(), v);                                            \
		}                                                                                          \
	}

TEST_P(SessionAllVersionsTests, NullLogAndStoreFallBackToNullImplementations) {
	falconfix::SessionConfig cfg;
	cfg.protocol.version = GetParam().version;
	cfg.connection.heartBtIntMs = 30000;
	cfg.connection.validateSendingTime = false;
	cfg.sessionID = falconfix::SessionID(GetParam().beginString, "SRV_MV", "CLI_MV");

	CaptureConnection conn;
	auto nullSession = falconfix::ProtocolFactory::createSession(app, cfg, nullptr, nullptr);
	ASSERT_NE(nullSession, nullptr);
	nullSession->bindConnection(conn);
	EXPECT_TRUE(nullSession->onConnected().ok());
	(void)nullSession->onDisconnected();
	EXPECT_TRUE(nullSession->isDisconnected());
}

FALCON_HELPER_TESTS(fix42, Fix42EngineHelpers)
FALCON_HELPER_TESTS(fix43, Fix43EngineHelpers)
FALCON_HELPER_TESTS(fix44, Fix44EngineHelpers)

INSTANTIATE_TEST_SUITE_P(
	Versions,
	SessionAllVersionsTests,
	::testing::Values(VersionParam{"FIX.4.2", falconfix::ProtocolVersion::FIX42},
					  VersionParam{"FIX.4.3", falconfix::ProtocolVersion::FIX43},
					  VersionParam{"FIX.4.4", falconfix::ProtocolVersion::FIX44}));

} // namespace
