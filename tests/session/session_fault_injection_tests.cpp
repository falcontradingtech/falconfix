// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <chrono>
#include <cstddef>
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
#include <falconfix/fix42/engine/session.h>
#include <falconfix/fix43/engine/session.h>
#include <falconfix/fix44/engine/session.h>
#include <falconfix/runtime/protocol_factory.h>
#include <falconfix/session/session_id.h>
#include <falconfix/session/session_settings.h>
#include <falconfix/session/tcp_frame_view.h>
#include <falconfix/store/memory_message_store.h>
#include <falconfix/store/message_store_base.h>
#include <falconfix/utils/utc_timestamp.h>

#include <support/app_test_support.h>
#include <support/test_check_sum.h>

namespace {

struct VersionParam {
	const char *beginString;
	falconfix::ProtocolVersion version;
};

class FaultApp final : public falconfix::FIXApplication {
public:
	bool failAdmin{false};
	int32_t logons{0};
	FFStatus inboundResult{FF_OK()};
	int32_t inbound{0};

	void onCreate(const falconfix::SessionID &) override {}
	void onLogon(const falconfix::SessionID &) override { ++logons; }
	void onLogout(const falconfix::SessionID &) override {}
	FFStatus toAdmin(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override {
		return failAdmin ? FF_SYS_ERR(BAD_ALLOC) : FF_OK();
	}
	FFStatus fromAdmin(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override {
		++inbound;
		return inboundResult;
	}
	FFStatus toApp(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
	FFStatus fromApp(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override {
		++inbound;
		return inboundResult;
	}
};

class FaultConnection final : public falconfix::IConnection {
public:
	std::vector<std::string> writes;
	bool failWrite{false};
	bool disconnected{false};
	bool closed{false};
	std::function<void()> onWrite;

	FFStatus start() noexcept override { return FF_OK(); }
	FFStatus write(const char *data, std::size_t size) noexcept override {
		if (onWrite) {
			onWrite();
		}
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
	void disconnect() noexcept override { disconnected = true; }
	void close() noexcept override { closed = true; }
	void detach() noexcept override {}
	FFStatus onTimer() noexcept override { return FF_OK(); }
};

struct Preloaded {
	int64_t seqNum;
	bool admin;
	std::string raw;
};

class PreloadedStore final : public falconfix::MessageStoreBase {
public:
	bool failOutgoing{false};

	explicit PreloadedStore(const std::vector<Preloaded> &preload) noexcept : MessageStoreBase(true) {
		for (const auto &p : preload) {
			m_outgoing.push_back({p.seqNum, p.admin ? "0" : "D", p.admin, p.raw});
			m_nextSenderSeqNum = p.seqNum + 1;
		}
	}

	FFStatus storeOutgoing(int64_t seqNum, std::string_view msgType, bool admin,
						   std::string_view raw) noexcept override {
		if (failOutgoing) {
			return FF_SYS_ERR(UNKNOWN);
		}
		keepOutgoing(seqNum, msgType, admin, raw);
		return FF_OK();
	}

	FFStatus storeIncoming(int64_t, std::string_view) noexcept override { return FF_OK(); }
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
	raw += falconfix::test::checkSumField(raw);
	return raw;
}

bool anyWriteContains(const std::vector<std::string> &writes, std::string_view needle) {
	for (const auto &w : writes) {
		if (w.find(needle) != std::string::npos) {
			return true;
		}
	}
	return false;
}

class SessionFaultTests : public ::testing::TestWithParam<VersionParam> {
protected:
	void SetUp() override { createSession(); }

	void createSession() {
		connection.writes.clear();
		connection.failWrite = false;
		connection.disconnected = false;
		connection.closed = false;
		connection.onWrite = nullptr;
		app.failAdmin = false;
		app.logons = 0;
		app.inbound = 0;
		app.inboundResult = FF_OK();
		falconfix::SessionConfig cfg;
		cfg.protocol.version = GetParam().version;
		cfg.connection.heartBtIntMs = heartBtIntMs;
		cfg.connection.validateSendingTime = validateSendingTime;
		cfg.connection.connectionType = connectionType;
		cfg.connection.resetOnLogon = resetOnLogon;
		cfg.connection.disableHeartbeat = disableHeartbeat;
		cfg.schedule = schedule;
		cfg.connection.validateRequiredFields = validateRequiredFields;
		cfg.sessionID = falconfix::SessionID(GetParam().beginString, "SRV_MV", "CLI_MV");

		auto newStore = std::make_unique<PreloadedStore>(preload);
		store = newStore.get();
		session = falconfix::ProtocolFactory::createSession(
			app, cfg, std::make_unique<falconfix::NullMessageLog>(),
			std::move(newStore));
		ASSERT_NE(session, nullptr);
		session->bindConnection(connection);
		ASSERT_TRUE(session->onConnected().ok());
	}

	std::string inbound(std::string_view type, int64_t seq, Fields extra = {}) const {
		std::vector<std::pair<int, std::string_view>> fields;
		const std::string seqText = std::to_string(seq);
		fields.emplace_back(35, type);
		fields.emplace_back(49, "CLI_MV");
		fields.emplace_back(56, "SRV_MV");
		fields.emplace_back(34, seqText);
		for (const auto &e : extra) {
			fields.push_back(e);
		}
		std::string body;
		for (const auto &[tag, value] : fields) {
			body += std::to_string(tag);
			body += '=';
			body.append(value.data(), value.size());
			body.push_back('\x01');
		}
		std::string raw = "8=" + std::string(GetParam().beginString) + '\x01';
		raw += "9=" + std::to_string(body.size()) + '\x01';
		raw += body;
		raw += falconfix::test::checkSumField(raw);
		return raw;
	}

	std::string next(std::string_view type, Fields extra = {}) const {
		return inbound(type, session->nextTargetSeqNumForTest(), extra);
	}

	FFStatus feed(const std::string &raw) { return session->onReceive(raw.data(), raw.size()); }

	FFStatus sendReject(int64_t seq, std::string_view type, int32_t reason, std::string_view text)
	{
		auto *raw = session.get();
		if (auto *s = dynamic_cast<fix42::engine::Session *>(raw))
		{
			return s->sendBusinessRejectForTest(seq, type, reason, text);
		}
		if (auto *s = dynamic_cast<fix43::engine::Session *>(raw))
		{
			return s->sendBusinessRejectForTest(seq, type, reason, text);
		}
		return dynamic_cast<fix44::engine::Session *>(raw)->sendBusinessRejectForTest(seq, type,
																					  reason, text);
	}

	void logon() { ASSERT_TRUE(feed(next("A", {{98, "0"}, {108, "30"}})).ok()); }

	std::vector<Preloaded> preload;
	uint64_t heartBtIntMs{30000};
	bool validateSendingTime{false};
	bool validateRequiredFields{false};
	bool resetOnLogon{false};
	bool disableHeartbeat{false};
	falconfix::SessionConfig::SessionSchedule schedule;
	falconfix::ConnectionType connectionType{falconfix::ConnectionType::Acceptor};
	FaultApp app;
	FaultConnection connection;
	PreloadedStore *store{nullptr}; // of the session
	std::unique_ptr<falconfix::SessionBase> session;
};

TEST_P(SessionFaultTests, OnConnectedWhileConnectedIsNoOp) {
	const auto writesBefore = connection.writes.size();
	EXPECT_TRUE(session->onConnected().ok());
	EXPECT_EQ(connection.writes.size(), writesBefore);
}

TEST_P(SessionFaultTests, ALogoutWithALongReasonIsSentWithTheTextCut) {
	logon();
	EXPECT_TRUE(session->doLogout(std::string(300, 'r')).ok());
	const std::string sent(connection.writes.back());
	EXPECT_NE(sent.find("\x01""35=5\x01"), std::string::npos);
	EXPECT_NE(sent.find("\x01""58=" + std::string(256, 'r') + '\x01'), std::string::npos);
}

TEST_P(SessionFaultTests, LogoutSendFailureIsReported) {
	logon();
	connection.failWrite = true;
	EXPECT_FALSE(session->doLogout("bye").ok());
}

TEST_P(SessionFaultTests, ReceivedLogoutReplyFailureIsReported) {
	logon();
	connection.failWrite = true;
	EXPECT_FALSE(feed(next("5")).ok());
}

TEST_P(SessionFaultTests, DuplicateLogonLogoutFailureIsReported) {
	logon();
	connection.failWrite = true;
	EXPECT_FALSE(feed(next("A", {{98, "0"}, {108, "30"}})).ok());
}

TEST_P(SessionFaultTests, InvalidEncryptMethodLogoutFailureIsReported) {
	connection.failWrite = true;
	EXPECT_FALSE(feed(next("A", {{98, "1"}, {108, "30"}})).ok());
}

TEST_P(SessionFaultTests, InvalidHeartBtIntLogoutFailureIsReported) {
	connection.failWrite = true;
	EXPECT_FALSE(feed(next("A", {{98, "0"}, {108, "0"}})).ok());
}

TEST_P(SessionFaultTests, TestRequestSendFailureIsReported) {
	heartBtIntMs = 40;
	connectionType = falconfix::ConnectionType::Initiator; // the interval is its own
	createSession();
	logon();
	std::this_thread::sleep_for(std::chrono::milliseconds(120));
	connection.failWrite = true;
	EXPECT_FALSE(session->onTimer().ok());
}

TEST_P(SessionFaultTests, ResendRequestFailureOnGapIsReported) {
	logon();
	connection.failWrite = true;
	EXPECT_FALSE(feed(inbound("0", 50)).ok());
}

TEST_P(SessionFaultTests, ResendRequestFailureOnLogonGapIsReported) {
	connection.failWrite = true;
	EXPECT_FALSE(feed(inbound("A", 5, {{98, "0"}, {108, "30"}})).ok());
}

TEST_P(SessionFaultTests, GapRecoveryWhileClosingSendsOneLogout) {
	logon();
	ASSERT_FALSE(feed(inbound("0", 5)).ok());
	ASSERT_TRUE(session->doLogout("bye").ok());
	const auto writesBefore = connection.writes.size();
	for (int64_t seq = 2; seq <= 4; ++seq) {
		EXPECT_TRUE(feed(inbound("0", seq)).ok());
	}
	EXPECT_EQ(connection.writes.size(), writesBefore) << "the Logout waits for the last missing message";
	EXPECT_TRUE(feed(inbound("0", 5)).ok());
	ASSERT_EQ(connection.writes.size(), writesBefore + 1);
	EXPECT_NE(connection.writes.back().find("58=bye"), std::string::npos);
	EXPECT_TRUE(feed(next("0")).ok());
	EXPECT_EQ(connection.writes.size(), writesBefore + 1);
}

TEST_P(SessionFaultTests, OneResendRequestUntilTheLastMissingMessage) {
	logon();
	ASSERT_FALSE(feed(inbound("0", 5)).ok());
	const auto writesBefore = connection.writes.size();
	EXPECT_TRUE(feed(inbound("0", 2)).ok());
	EXPECT_FALSE(feed(inbound("0", 6)).ok());
	EXPECT_EQ(connection.writes.size(), writesBefore);

	for (int64_t seq = 3; seq <= 5; ++seq) {
		EXPECT_TRUE(feed(inbound("0", seq)).ok());
	}
	EXPECT_FALSE(feed(inbound("0", 8)).ok());
	ASSERT_EQ(connection.writes.size(), writesBefore + 1);
	EXPECT_NE(connection.writes.back().find("\x01" "7=6\x01"), std::string::npos);
}

TEST_P(SessionFaultTests, MessagesAfterAGapInTheSameReadAreHandled) {
	logon();
	EXPECT_FALSE(feed(inbound("0", 4) + inbound("0", 2) + inbound("0", 3) + inbound("0", 4)).ok());
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 5);
}

TEST_P(SessionFaultTests, AGapInAMessageReadInTwoPartsDoesNotStopTheSession) {
	logon();
	const std::string gap = inbound("0", 4);
	EXPECT_TRUE(feed(gap.substr(0, 20)).ok());
	EXPECT_FALSE(feed(gap.substr(20)).ok());
	for (int64_t seq = 2; seq <= 4; ++seq) {
		EXPECT_TRUE(feed(inbound("0", seq)).ok());
	}
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 5);
}

TEST_P(SessionFaultTests, AnOldPossDupIsIgnored) {
	logon();
	EXPECT_TRUE(feed(inbound("0", 2)).ok());
	const auto writesBefore = connection.writes.size();
	EXPECT_TRUE(feed(inbound("1", 2, {{43, "Y"}, {112, "again"}})).ok());
	EXPECT_EQ(connection.writes.size(), writesBefore);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 3);
}

TEST_P(SessionFaultTests, ANumberAlreadyUsedEndsTheSession) {
	logon();
	EXPECT_TRUE(feed(inbound("0", 2)).ok());
	const auto writesBefore = connection.writes.size();
	const int32_t inboundBefore = app.inbound;
	// The next one of the same read has the right number, and is not read all the same.
	const FFStatus rc = feed(inbound("1", 2, {{112, "again"}}) + inbound("1", 3, {{112, "next"}}));
	EXPECT_EQ(rc.code, falconfix::errors::code::fix::session::SEQ_NUM_TOO_LOW);
	ASSERT_EQ(connection.writes.size(), writesBefore + 1);
	EXPECT_NE(connection.writes.back().find("\x01" "35=5\x01"), std::string::npos);
	EXPECT_NE(connection.writes.back().find("58=MsgSeqNum too low, expecting 3 but received 2\x01"), std::string::npos);
	EXPECT_TRUE(connection.disconnected);
	EXPECT_EQ(app.inbound, inboundBefore);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 3);

	EXPECT_TRUE(feed(inbound("0", 3)).ok());
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 3);

	(void)session->onDisconnected(); // a new connection is read as usual
	ASSERT_TRUE(session->onConnected().ok());
	EXPECT_TRUE(feed(inbound("A", 3, {{98, "0"}, {108, "30"}})).ok());
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 4);
}

TEST_P(SessionFaultTests, AMalformedMessageWithANumberAlreadyUsedEndsTheSession) {
	logon();
	EXPECT_FALSE(feed(inbound("0", 1, {{52, "bad"}})).ok());
	EXPECT_NE(connection.writes.back().find("58=MsgSeqNum too low, expecting 2 but received 1\x01"), std::string::npos);
	EXPECT_TRUE(connection.disconnected);
}

TEST_P(SessionFaultTests, AMalformedPossDupWithANumberAlreadyUsedIsIgnored) {
	logon();
	const auto writesBefore = connection.writes.size();
	EXPECT_FALSE(feed(inbound("0", 1, {{43, "Y"}, {52, "bad"}})).ok());
	EXPECT_EQ(connection.writes.size(), writesBefore);
	EXPECT_FALSE(connection.disconnected);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 2);
}

// One side goes on from a file and the other starts again from 1.
TEST_P(SessionFaultTests, ALogonWithANumberAlreadyUsedIsRefused) {
	session->setNextTargetSeqNumForTest(8);
	EXPECT_FALSE(feed(inbound("A", 1, {{98, "0"}, {108, "30"}})).ok());
	EXPECT_NE(connection.writes.back().find("58=MsgSeqNum too low, expecting 8 but received 1\x01"), std::string::npos);
	EXPECT_TRUE(connection.disconnected);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 8);
}

// The answer starts again from 1 too.
TEST_P(SessionFaultTests, ALogonThatResetsTheSequenceIsAccepted) {
	session->setNextTargetSeqNumForTest(8);
	session->setNextSenderSeqNumForTest(5);
	EXPECT_TRUE(feed(inbound("A", 1, {{98, "0"}, {108, "30"}, {141, "Y"}})).ok());
	EXPECT_FALSE(connection.disconnected);
	ASSERT_EQ(connection.writes.size(), 1U);
	EXPECT_NE(connection.writes.back().find("\x01" "34=1\x01"), std::string::npos);
	EXPECT_NE(connection.writes.back().find("\x01" "141=Y\x01"), std::string::npos);
	EXPECT_EQ(session->nextSenderSeqNumForTest(), 2);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 2);
	EXPECT_TRUE(feed(inbound("0", 2)).ok());
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 3);
}

TEST_P(SessionFaultTests, AnAnswerThatResetsTheSequenceKeepsTheNumberOfOurLogon) {
	connectionType = falconfix::ConnectionType::Initiator;
	createSession();
	session->setNextTargetSeqNumForTest(8);
	EXPECT_TRUE(feed(inbound("A", 1, {{98, "0"}, {108, "30"}, {141, "Y"}})).ok());
	EXPECT_EQ(connection.writes.size(), 1U);
	EXPECT_EQ(session->nextSenderSeqNumForTest(), 2);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 2);
}

TEST_P(SessionFaultTests, AnAcceptorThatResetsAtEveryLogonAcceptsOneFrom1) {
	resetOnLogon = true;
	createSession();
	session->setNextTargetSeqNumForTest(8);
	session->setNextSenderSeqNumForTest(5);
	EXPECT_TRUE(feed(inbound("A", 1, {{98, "0"}, {108, "30"}})).ok());
	ASSERT_EQ(connection.writes.size(), 1U);
	EXPECT_NE(connection.writes.back().find("\x01" "34=1\x01"), std::string::npos);
	EXPECT_NE(connection.writes.back().find("\x01" "141=Y\x01"), std::string::npos);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 2);
}

TEST_P(SessionFaultTests, OnlyTheInitiatorSendsItsLogonOnConnecting) {
	EXPECT_TRUE(connection.writes.empty());
	logon();
	ASSERT_EQ(connection.writes.size(), 1U);
	EXPECT_NE(connection.writes.back().find("\x01" "35=A\x01"), std::string::npos);
	EXPECT_EQ(app.logons, 1);

	connectionType = falconfix::ConnectionType::Initiator;
	createSession();
	ASSERT_EQ(connection.writes.size(), 1U);
	EXPECT_NE(connection.writes.back().find("\x01" "35=A\x01"), std::string::npos);
	EXPECT_EQ(app.logons, 0);
	logon();
	EXPECT_EQ(connection.writes.size(), 1U);
	EXPECT_EQ(app.logons, 1);
}

TEST_P(SessionFaultTests, AnAcceptorTakesTheIntervalTheInitiatorAsksFor) {
	EXPECT_TRUE(feed(inbound("A", 1, {{98, "0"}, {108, "1"}})).ok());
	EXPECT_NE(connection.writes.back().find("\x01" "108=1\x01"), std::string::npos);
	EXPECT_TRUE(session->onTimer().ok());
	EXPECT_EQ(connection.writes.size(), 1U);
	std::this_thread::sleep_for(std::chrono::milliseconds(1100));
	EXPECT_TRUE(session->onTimer().ok());
	ASSERT_EQ(connection.writes.size(), 2U);
	EXPECT_NE(connection.writes.back().find("\x01" "35=0\x01"), std::string::npos);

	// The next connection may ask for another one.
	(void)session->onDisconnected();
	ASSERT_TRUE(session->onConnected().ok());
	EXPECT_TRUE(feed(next("A", {{98, "0"}, {108, "60"}})).ok());
	EXPECT_NE(connection.writes.back().find("\x01" "108=60\x01"), std::string::npos);
}

TEST_P(SessionFaultTests, AnInitiatorKeepsTheIntervalItAskedFor) {
	heartBtIntMs = 1000;
	connectionType = falconfix::ConnectionType::Initiator;
	createSession();
	EXPECT_NE(connection.writes.back().find("\x01" "108=1\x01"), std::string::npos);
	EXPECT_TRUE(feed(inbound("A", 1, {{98, "0"}, {108, "60"}})).ok());
	std::this_thread::sleep_for(std::chrono::milliseconds(1100));
	EXPECT_TRUE(session->onTimer().ok());
	ASSERT_EQ(connection.writes.size(), 2U);
	EXPECT_NE(connection.writes.back().find("\x01" "35=0\x01"), std::string::npos);
}

TEST_P(SessionFaultTests, TheScheduleEndsTheSessionWithTheHeartbeatDisabledToo) {
	for (const bool disabled : {false, true}) {
		disableHeartbeat = disabled;
		heartBtIntMs = 0; // with it enabled, every call of the timer has something to send
		connectionType = falconfix::ConnectionType::Initiator;
		schedule = {};
		createSession();
		logon();
		if (disabled) {
			EXPECT_TRUE(session->onTimer().ok());
			EXPECT_EQ(connection.writes.size(), 1U) << "no heartbeat";
		}
		// Open on no day of the week.
		schedule.enabled = true;
		schedule.useWeekdays = true;
		schedule.weekdaysMask = 0;
		schedule.startSeconds = 0;
		schedule.endSeconds = 86400;
		createSession();
		logon();
		EXPECT_TRUE(session->onTimer().ok());
		ASSERT_EQ(connection.writes.size(), 2U) << disabled;
		EXPECT_NE(connection.writes.back().find("\x01" "35=5\x01"), std::string::npos) << disabled;
		EXPECT_NE(connection.writes.back().find("58=session closed\x01"), std::string::npos) << disabled;
	}
}

TEST_P(SessionFaultTests, AnAcceptorRefusesALogonOutsideTheSchedule) {
	schedule.enabled = true;
	schedule.useWeekdays = true;
	schedule.weekdaysMask = 0; // open on no day of the week
	schedule.startSeconds = 0;
	schedule.endSeconds = 86400;
	createSession();
	EXPECT_FALSE(feed(inbound("A", 1, {{98, "0"}, {108, "30"}, {141, "Y"}}) + inbound("0", 2)).ok());
	EXPECT_TRUE(connection.disconnected);
	EXPECT_TRUE(connection.writes.empty()) << "nothing is answered";
	EXPECT_EQ(app.logons, 0);
	EXPECT_EQ(app.inbound, 0);
	EXPECT_EQ(session->nextSenderSeqNumForTest(), 1);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 1);
}

TEST_P(SessionFaultTests, AnIntervalThatIsTooLongIsRefused) {
	EXPECT_FALSE(feed(inbound("A", 1, {{98, "0"}, {108, "2147483648"}})).ok());
	EXPECT_NE(connection.writes.back().find("58=invalid HeartBtInt"), std::string::npos);
	EXPECT_EQ(app.logons, 0);
}

TEST_P(SessionFaultTests, AnAcceptorAnswersNothingButALogon) {
	const std::string logonOfAnother = [&] {
		std::string raw = inbound("A", 1, {{98, "0"}, {108, "30"}});
		raw.replace(raw.find("CLI_MV"), 6, "OTHER_");
		raw.resize(raw.rfind("10="));
		return raw + falconfix::test::checkSumField(raw);
	}();
	const std::string messages[] = {
		inbound("0", 1),
		inbound("1", 1, {{112, "x"}}),
		inbound("5", 1),
		inbound("3", 1, {{45, "1"}}),
		inbound("4", 1, {{36, "9"}}),
		inbound("D", 5),
		inbound("0", 1, {{52, "not a time"}}),
		logonOfAnother,
	};
	for (const std::string &message : messages) {
		createSession();
		// What comes next in the same read is not read either.
		EXPECT_FALSE(feed(message + inbound("A", 1, {{98, "0"}, {108, "30"}})).ok()) << message;
		EXPECT_TRUE(connection.disconnected) << message;
		EXPECT_TRUE(connection.writes.empty()) << message;
		EXPECT_EQ(app.inbound, 0) << message;
		EXPECT_EQ(session->nextTargetSeqNumForTest(), 1) << message;
	}
}

TEST_P(SessionFaultTests, AnInitiatorReadsTheRefusalOfItsLogon) {
	connectionType = falconfix::ConnectionType::Initiator;
	createSession();
	EXPECT_TRUE(feed(inbound("3", 1, {{45, "1"}})).ok());
	EXPECT_FALSE(connection.disconnected);
	EXPECT_TRUE(feed(inbound("5", 2, {{58, "no"}})).ok());
	EXPECT_TRUE(connection.closed);
	EXPECT_EQ(app.inbound, 2);
	EXPECT_EQ(app.logons, 0);

	createSession();
	EXPECT_FALSE(feed(inbound("0", 1)).ok());
	EXPECT_TRUE(connection.disconnected);
	EXPECT_EQ(app.inbound, 0);
}

TEST_P(SessionFaultTests, ALogoutBeforeAnyLogonOnlyEndsTheConnection) {
	EXPECT_TRUE(session->doLogout("bye").ok());
	EXPECT_TRUE(connection.disconnected);
	EXPECT_TRUE(connection.writes.empty());
}

TEST_P(SessionFaultTests, ASessionWhoseAnswerDoesNotLeaveIsNotOpen) {
	connection.failWrite = true;
	EXPECT_FALSE(feed(inbound("A", 1, {{98, "0"}, {108, "30"}})).ok());
	EXPECT_EQ(app.logons, 0);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 1);
	EXPECT_EQ(session->nextSenderSeqNumForTest(), 1);
	EXPECT_TRUE(connection.disconnected);
}

TEST_P(SessionFaultTests, ALogonTheApplicationRefusesIsNotAnswered) {
	app.inboundResult = FF_FIX_SESSION_ERR(REJECTED_BY_APPLICATION, 0);
	EXPECT_FALSE(feed(inbound("A", 1, {{98, "0"}, {108, "30"}})).ok());
	EXPECT_TRUE(connection.disconnected);
	EXPECT_TRUE(connection.writes.empty());
	EXPECT_EQ(app.logons, 0);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 1);
}

TEST(SessionBeforeLogonTests, AnApplicationMessageDoesNotLeaveBeforeTheLogon) {
	FaultApp app;
	FaultConnection connection;
	falconfix::SessionConfig cfg;
	cfg.protocol.version = falconfix::ProtocolVersion::FIX44;
	cfg.connection.connectionType = falconfix::ConnectionType::Acceptor;
	cfg.connection.validateSendingTime = false;
	cfg.sessionID = falconfix::SessionID("FIX.4.4", "SRV_MV", "CLI_MV");
	auto base = falconfix::ProtocolFactory::createSession(
		app, cfg, std::make_unique<falconfix::NullMessageLog>(), std::make_unique<falconfix::MemoryMessageStore>());
	auto *session = dynamic_cast<fix44::engine::Session *>(base.get());
	ASSERT_NE(session, nullptr);
	session->bindConnection(connection);
	ASSERT_TRUE(base->onConnected().ok());

	app_test_support::TestMessage msg = app_test_support::testMessage();
	EXPECT_EQ(session->send(msg).code, falconfix::errors::code::fix::session::NOT_LOGGED_ON);
	EXPECT_TRUE(connection.writes.empty());
	EXPECT_EQ(session->nextSenderSeqNumForTest(), 1);

	const std::string logon = falconfix::test::peerLogon(cfg.sessionID);
	ASSERT_TRUE(base->onReceive(logon.data(), logon.size()).ok());
	EXPECT_TRUE(session->send(msg).ok());
	EXPECT_EQ(connection.writes.size(), 2U);
}

TEST_P(SessionFaultTests, ANumberAlreadyUsedAfterOurLogoutWaitsForItsAnswer) {
	logon();
	EXPECT_TRUE(session->doLogout("bye").ok());
	const auto writesBefore = connection.writes.size();
	EXPECT_FALSE(feed(inbound("0", 1)).ok());
	EXPECT_FALSE(connection.disconnected);
	EXPECT_FALSE(feed(inbound("5", 1)).ok());
	EXPECT_TRUE(connection.disconnected);
	EXPECT_EQ(connection.writes.size(), writesBefore);
}

// A refused message counts as received: the next one opens no gap, so the refused one is not asked for again.
TEST_P(SessionFaultTests, ARefusedMessageAdvancesTheSequence) {
	struct Refused {
		std::string_view type;
		int32_t tag;
		std::string_view value;
	};
	constexpr Refused messages[] = {
		{"0", 99999, "x"},       // a tag the version does not have
		{"0", 52, "not a time"}, // refused before the message is decoded
		{"4", 123, "Y"},         // a SequenceReset without NewSeqNo
		{"4", 36, "1"},          // a SequenceReset to a past number
	};
	for (const auto &[type, tag, value] : messages) {
		createSession();
		logon();
		const auto writesBefore = connection.writes.size();
		EXPECT_FALSE(feed(inbound(type, 2, {{tag, value}})).ok());
		ASSERT_EQ(connection.writes.size(), writesBefore + 1) << type;
		EXPECT_NE(connection.writes.back().find("\x01" "35=3\x01"), std::string::npos) << type;
		EXPECT_NE(connection.writes.back().find("\x01" "45=2\x01"), std::string::npos) << type;
		EXPECT_EQ(session->nextTargetSeqNumForTest(), 3) << type;

		EXPECT_TRUE(feed(inbound("0", 3)).ok()) << type;
		EXPECT_EQ(connection.writes.size(), writesBefore + 1) << type;
	}
}

TEST_P(SessionFaultTests, AMessageRefusedByItsSendingTimeAdvancesTheSequence) {
	const std::string now(falconfix::formatUtcTimestamp(
		std::chrono::duration_cast<std::chrono::milliseconds>(
			std::chrono::system_clock::now().time_since_epoch()).count(), true).view());
	validateSendingTime = true;
	createSession();
	ASSERT_TRUE(feed(inbound("A", 1, {{52, now}, {98, "0"}, {108, "30"}})).ok());
	EXPECT_FALSE(feed(inbound("0", 2, {{52, "20200101-00:00:00"}})).ok());
	EXPECT_NE(connection.writes.back().find("\x01" "35=3\x01"), std::string::npos);
	EXPECT_TRUE(feed(inbound("0", 3, {{52, now}})).ok());
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 4);
}

TEST_P(SessionFaultTests, ARefusedMessageIsNotReceivedWhenTheRejectDoesNotLeave) {
	logon();
	connection.failWrite = true;
	EXPECT_FALSE(feed(inbound("0", 2, {{99999, "x"}})).ok());
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 2);
}

TEST_P(SessionFaultTests, AMalformedMessageDoesNotTakeTheNextOnesWithIt) {
	logon();
	EXPECT_FALSE(feed(inbound("0", 2, {{52, "not a time"}}) + inbound("0", 3) + inbound("0", 4)).ok());
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 5);

	// Read in two parts, the cut in the CheckSum.
	const std::string bad = inbound("0", 5, {{52, "not a time"}});
	EXPECT_TRUE(feed(bad.substr(0, bad.size() - 3)).ok());
	EXPECT_FALSE(feed(bad.substr(bad.size() - 3) + inbound("0", 6)).ok());
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 7);
}

TEST_P(SessionFaultTests, AMalformedMessageAfterAGapIsAskedForAgain) {
	logon();
	EXPECT_FALSE(feed(inbound("0", 4, {{52, "not a time"}})).ok());
	EXPECT_NE(connection.writes.back().find("\x01" "35=2\x01"), std::string::npos);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 2);
}

TEST_P(SessionFaultTests, ALogoutAfterAGapIsAnsweredOnceTheMissingMessagesArrive) {
	for (const auto type : {falconfix::ConnectionType::Acceptor, falconfix::ConnectionType::Initiator}) {
		connectionType = type;
		createSession();
		logon();
		const auto writesBefore = connection.writes.size();
		EXPECT_TRUE(feed(inbound("5", 4)).ok());
		ASSERT_EQ(connection.writes.size(), writesBefore + 1);
		EXPECT_NE(connection.writes.back().find("\x01" "35=2\x01"), std::string::npos);
		EXPECT_FALSE(connection.closed);

		EXPECT_TRUE(feed(inbound("0", 2)).ok());
		EXPECT_EQ(connection.writes.size(), writesBefore + 1);
		EXPECT_TRUE(feed(inbound("4", 3, {{123, "Y"}, {36, "5"}})).ok());
		ASSERT_EQ(connection.writes.size(), writesBefore + 2);
		EXPECT_NE(connection.writes.back().find("\x01" "35=5\x01"), std::string::npos);
		EXPECT_EQ(session->nextTargetSeqNumForTest(), 5);
		EXPECT_EQ(connection.closed, type == falconfix::ConnectionType::Initiator);
	}
}

TEST_P(SessionFaultTests, ALogoutDuringAResendAsksForTheRest) {
	logon();
	EXPECT_FALSE(feed(inbound("0", 3)).ok());
	EXPECT_FALSE(feed(inbound("0", 4)).ok());
	EXPECT_TRUE(feed(inbound("5", 5)).ok());
	const auto writesBefore = connection.writes.size();

	EXPECT_TRUE(feed(inbound("0", 2) + inbound("0", 3)).ok());
	ASSERT_EQ(connection.writes.size(), writesBefore + 1);
	EXPECT_NE(connection.writes.back().find("\x01" "7=4\x01"), std::string::npos);
	EXPECT_NE(connection.writes.back().find("\x01" "16=5\x01"), std::string::npos);

	EXPECT_TRUE(feed(inbound("0", 4) + inbound("4", 5, {{123, "Y"}, {36, "6"}})).ok());
	ASSERT_EQ(connection.writes.size(), writesBefore + 2);
	EXPECT_NE(connection.writes.back().find("\x01" "35=5\x01"), std::string::npos);
}

TEST_P(SessionFaultTests, TheAnswerToOurLogoutEndsTheConnectionEvenAfterAGap) {
	logon();
	ASSERT_TRUE(session->doLogout("bye").ok());
	const auto writesBefore = connection.writes.size();
	EXPECT_TRUE(feed(inbound("5", 4)).ok());
	EXPECT_TRUE(connection.disconnected);
	EXPECT_EQ(connection.writes.size(), writesBefore);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 2) << "what is missing is asked for in the next Logon";
}

// Both sides miss messages: each one waits for the other's resend, so a ResendRequest cannot wait for its turn.
TEST_P(SessionFaultTests, AResendRequestAfterAGapIsAnswered) {
	logon();
	EXPECT_FALSE(feed(inbound("0", 3)).ok());
	const auto writesBefore = connection.writes.size();
	EXPECT_TRUE(feed(inbound("2", 4, {{7, "1"}, {16, "1"}})).ok());
	ASSERT_EQ(connection.writes.size(), writesBefore + 1);
	EXPECT_NE(connection.writes.back().find("\x01" "35=4\x01"), std::string::npos);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 2);
}

// The peer may check the SendingTime: the one of a message sent again is the time it leaves.
TEST_P(SessionFaultTests, AResentMessageHasANewSendingTime) {
	preload = {{1, false, rawMessage(GetParam().beginString,
									 {{35, "D"}, {49, "SRV_MV"}, {56, "CLI_MV"}, {34, "1"},
									  {52, "20240101-00:00:00"}, {11, "X"}})}};
	createSession();
	logon();
	const auto writesBefore = connection.writes.size();
	ASSERT_TRUE(feed(next("2", {{7, "1"}, {16, "1"}})).ok());
	ASSERT_GT(connection.writes.size(), writesBefore);
	const std::string &sent = connection.writes[writesBefore];
	EXPECT_NE(sent.find("\x01" "43=Y\x01"), std::string::npos);
	EXPECT_NE(sent.find("\x01" "122=20240101-00:00:00\x01"), std::string::npos);
	EXPECT_EQ(sent.find("\x01" "52=20240101"), std::string::npos);

	falconfix::TCPFrameView frame;
	ASSERT_TRUE(falconfix::parseTCPFrame<fix44::engine::Dialect>(sent.data(), sent.size(), frame).ok());
	EXPECT_EQ(frame.end, sent.data() + sent.size());
	EXPECT_GT(frame.sendingTime, 20260101000000000);
	uint32_t sum = 0;
	for (const char c : std::string_view(sent).substr(0, sent.size() - 7)) {
		sum += static_cast<unsigned char>(c);
	}
	EXPECT_EQ(std::stoul(sent.substr(sent.size() - 4, 3)), sum % 256);
}

// What is inside a field of raw data is not read as fields of the message.
TEST_P(SessionFaultTests, RawDataMayHaveSeparators) {
	const std::string_view data = "x\x01" "34=77\x01" "56=OTHER\x01"; // 17 bytes
	ASSERT_EQ(data.size(), 17U);
	ASSERT_TRUE(feed(inbound("A", 1, {{98, "0"}, {108, "30"}, {95, "17"}, {96, data}})).ok());
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 2);

	createSession();
	EXPECT_FALSE(feed(inbound("A", 1, {{98, "0"}, {108, "30"}, {95, "15"}, {96, data}})).ok());
	EXPECT_NE(connection.writes.back().find("\x01" "371=96\x01"), std::string::npos);
}

TEST_P(SessionFaultTests, AResentMessageKeepsItsRawData) {
	const std::string_view data = "x\x01" "52=y\x01" "10=000\x01"; // 14 bytes
	ASSERT_EQ(data.size(), 14U);
	preload = {{1, false, rawMessage(GetParam().beginString,
									 {{35, "D"}, {49, "SRV_MV"}, {56, "CLI_MV"}, {34, "1"},
									  {52, "20240101-00:00:00"}, {354, "14"}, {355, data}, {11, "X"}})}};
	createSession();
	logon();
	const auto writesBefore = connection.writes.size();
	ASSERT_TRUE(feed(next("2", {{7, "1"}, {16, "1"}})).ok());
	ASSERT_EQ(connection.writes.size(), writesBefore + 1);
	const std::string &sent = connection.writes.back();
	EXPECT_NE(sent.find("\x01" "354=14\x01" "355=" + std::string(data) + "\x01" "11=X\x01"), std::string::npos);
	falconfix::TCPFrameView frame;
	EXPECT_TRUE(falconfix::parseTCPFrame<fix44::engine::Dialect>(sent.data(), sent.size(), frame).ok());
}

TEST_P(SessionFaultTests, AMessageIsStoredBeforeItLeaves) {
	logon();
	const int64_t seqNum = session->nextSenderSeqNumForTest();
	int32_t writes = 0;
	connection.onWrite = [&] {
		++writes;
		std::vector<falconfix::StoredMessageView> stored;
		ASSERT_TRUE(store->getOutgoing(seqNum, seqNum, stored).ok());
		EXPECT_EQ(stored.size(), 1U);
		EXPECT_EQ(store->nextSenderSeqNum(), seqNum + 1);
	};
	EXPECT_TRUE(sendReject(1, "D", 3, "x").ok());
	EXPECT_EQ(writes, 1);
}

TEST_P(SessionFaultTests, AMessageThatIsNotStoredDoesNotLeave) {
	logon();
	const int64_t seqNum = session->nextSenderSeqNumForTest();
	const auto writesBefore = connection.writes.size();
	store->failOutgoing = true;
	EXPECT_FALSE(sendReject(1, "D", 3, "x").ok());
	EXPECT_EQ(connection.writes.size(), writesBefore);
	EXPECT_EQ(session->nextSenderSeqNumForTest(), seqNum);
}

// Who called heard that it failed: it does not leave later, and its number is the one of the next message.
TEST_P(SessionFaultTests, AMessageThatFailedToLeaveIsForgotten) {
	logon();
	const int64_t seqNum = session->nextSenderSeqNumForTest();
	connection.failWrite = true;
	EXPECT_FALSE(sendReject(1, "D", 3, "failed").ok());
	EXPECT_EQ(session->nextSenderSeqNumForTest(), seqNum);

	connection.failWrite = false;
	EXPECT_TRUE(sendReject(1, "D", 3, "sent").ok());
	std::vector<falconfix::StoredMessageView> stored;
	ASSERT_TRUE(store->getOutgoing(seqNum, seqNum + 10, stored).ok());
	ASSERT_EQ(stored.size(), 1U);
	EXPECT_NE(stored[0].raw.find("58=sent"), std::string_view::npos);
}

TEST_P(SessionFaultTests, AResetWhileAWriteFailsHolds) {
	logon();
	ASSERT_TRUE(sendReject(1, "D", 3, "x").ok());
	connection.failWrite = true;
	connection.onWrite = [&] { store->reset(); };
	EXPECT_FALSE(sendReject(1, "D", 3, "x").ok());
	EXPECT_EQ(session->nextSenderSeqNumForTest(), 1);
}

TEST_P(SessionFaultTests, NothingIsResentAfterTheLastNumber) {
	logon();
	const int64_t nextSender = session->nextSenderSeqNumForTest();
	ASSERT_TRUE(feed(next("2", {{7, "1"}, {16, "999999"}})).ok());
	EXPECT_NE(connection.writes.back().find("\x01" "36=" + std::to_string(nextSender) + '\x01'), std::string::npos);
}

// A garbled message is ignored, whatever it says: no Reject, and the next one asks for it again.
TEST_P(SessionFaultTests, AMessageWithAWrongCheckSumIsIgnored) {
	logon();
	const auto writesBefore = connection.writes.size();
	std::string garbled = inbound("0", 2, {{112, "A"}});
	garbled[garbled.find("112=A") + 4] = 'B';
	EXPECT_FALSE(feed(garbled).ok());
	EXPECT_EQ(connection.writes.size(), writesBefore);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 2);

	EXPECT_FALSE(feed(garbled + inbound("0", 3)).ok());
	ASSERT_EQ(connection.writes.size(), writesBefore + 1);
	EXPECT_NE(connection.writes.back().find("\x01" "7=2\x01"), std::string::npos);
	EXPECT_TRUE(feed(inbound("0", 2, {{112, "A"}}) + inbound("0", 3)).ok());
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 4);
}

TEST_P(SessionFaultTests, RequiredFieldsAreCheckedWhenAsked) {
	const std::string_view now = "20260101-00:00:00";
	for (const bool validate : {false, true}) {
		validateRequiredFields = validate;
		createSession();
		ASSERT_TRUE(feed(inbound("A", 1, {{52, now}, {98, "0"}, {108, "30"}})).ok());
		EXPECT_TRUE(feed(inbound("1", 2, {{52, now}, {112, "T"}})).ok());

		EXPECT_EQ(feed(inbound("1", 3, {{52, now}})).ok(), !validate); // no TestReqID
		EXPECT_EQ(connection.writes.back().find("\x01" "35=3\x01") != std::string::npos, validate);
		EXPECT_EQ(connection.writes.back().find("\x01" "371=112\x01") != std::string::npos, validate);
		EXPECT_EQ(feed(inbound("0", 4)).ok(), !validate); // no SendingTime
		EXPECT_EQ(connection.writes.back().find("\x01" "371=52\x01") != std::string::npos, validate);
		EXPECT_EQ(session->nextTargetSeqNumForTest(), 5);
	}
}

// The Reject names the field that is missing, also inside a component and an entry of a group.
TEST_P(SessionFaultTests, TheRejectNamesTheMissingField) {
	const std::string_view now = "20260101-00:00:00";
	const auto expectMissing = [this](const std::string &raw, std::string_view tag) {
		app.inbound = 0;
		EXPECT_FALSE(feed(raw).ok());
		EXPECT_EQ(app.inbound, 0);
		const std::string &reject = connection.writes.back();
		EXPECT_NE(reject.find("\x01" "35=3\x01"), std::string::npos) << reject;
		EXPECT_NE(reject.find("\x01" "371=" + std::string(tag) + "\x01"), std::string::npos) << reject;
		EXPECT_NE(reject.find("\x01" "373=1\x01"), std::string::npos) << reject;
	};
	validateRequiredFields = true;
	createSession();
	ASSERT_TRUE(feed(inbound("A", 1, {{52, now}, {98, "0"}, {108, "30"}})).ok());

	const std::string_view one = "1";
	int64_t seq = 2;
	expectMissing(inbound("D", seq++, {{52, now}, {55, "A"}, {54, one}, {60, now}, {38, one}, {40, one}}), "11");
	expectMissing(inbound("X", seq++, {{52, now}}), "268"); // the whole group

	if (GetParam().version == falconfix::ProtocolVersion::FIX43) {
		// The Instrument has a SecurityID, and no Symbol.
		expectMissing(inbound("D", seq++, {{52, now}, {11, one}, {48, "X"}, {54, one}, {60, now}, {38, one}, {40, one}}), "55");
	}
	else {
		// The second order of the list has no Side.
		expectMissing(inbound("E", seq++, {{52, now}, {66, one}, {394, one}, {68, "2"}, {73, "2"},
										   {11, "A"}, {67, one}, {55, "A"}, {54, one}, {38, one},
										   {11, "B"}, {67, "2"}, {55, "A"}, {38, one}}), "54");
	}
	if (GetParam().version != falconfix::ProtocolVersion::FIX42) {
		// The whole Instrument.
		expectMissing(inbound("D", seq++, {{52, now}, {11, one}, {54, one}, {60, now}, {38, one}, {40, one}}), "55");
	}
	if (GetParam().version == falconfix::ProtocolVersion::FIX44) {
		// Any field of the Instrument is enough, but the whole OrderQtyData is missing.
		expectMissing(inbound("D", seq++, {{52, now}, {11, one}, {48, "X"}, {54, one}, {60, now}, {40, one}}), "38");
	}

	// The count of the group came: a book with nothing in it.
	app.inbound = 0;
	EXPECT_TRUE(feed(inbound("X", seq++, {{52, now}, {268, "0"}})).ok());
	EXPECT_EQ(app.inbound, 1);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), seq);
}

// The application never gets a value that was not sent: it is refused, with the field.
TEST_P(SessionFaultTests, AnInvalidValueIsRefused) {
	logon();
	app.inbound = 0;
	EXPECT_FALSE(feed(inbound("D", 2, {{11, "A"}, {38, "1O0"}})).ok());
	EXPECT_EQ(app.inbound, 0);
	EXPECT_NE(connection.writes.back().find("\x01" "371=38\x01"), std::string::npos);
	EXPECT_NE(connection.writes.back().find("\x01" "373=6\x01"), std::string::npos);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 3);

	// Without a valid sequence number there is nothing to answer to: the next message brings it back.
	const auto writesBefore = connection.writes.size();
	EXPECT_FALSE(feed(inbound("0", 3, {{34, "3x"}})).ok());
	EXPECT_EQ(connection.writes.size(), writesBefore);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 3);
}

// The application has seen the message: its failure does not bring it back.
TEST_P(SessionFaultTests, AFailureOfTheApplicationDoesNotRepeatTheMessage) {
	logon();
	const auto writesBefore = connection.writes.size();
	app.inbound = 0;
	app.inboundResult = FF_SYS_ERR(UNKNOWN);
	EXPECT_FALSE(feed(inbound("0", 2)).ok());
	app.inboundResult = FF_OK();
	EXPECT_TRUE(feed(inbound("0", 3)).ok());
	EXPECT_EQ(app.inbound, 2);
	EXPECT_EQ(connection.writes.size(), writesBefore);
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 4);
}

TEST_P(SessionFaultTests, ASequenceResetWithoutGapFillHoldsWhateverItsNumber) {
	for (const int64_t seq : {int64_t{1}, int64_t{2}, int64_t{50}}) {
		for (const std::string_view flag : {"", "N"}) {
			createSession();
			logon();
			EXPECT_FALSE(feed(inbound("0", 5)).ok());
			const auto writesBefore = connection.writes.size();
			EXPECT_TRUE(feed(flag.empty() ? inbound("4", seq, {{36, "20"}})
										  : inbound("4", seq, {{123, flag}, {36, "20"}})).ok());
			EXPECT_EQ(session->nextTargetSeqNumForTest(), 20);
			EXPECT_EQ(connection.writes.size(), writesBefore);

			// The resend it was waiting for is over: a new gap is asked for.
			EXPECT_FALSE(feed(inbound("0", 22)).ok());
			EXPECT_EQ(connection.writes.size(), writesBefore + 1);
		}
	}
}

TEST_P(SessionFaultTests, ASequenceResetDoesNotGoBack) {
	logon();
	ASSERT_TRUE(feed(inbound("0", 2) + inbound("0", 3)).ok());
	EXPECT_TRUE(feed(inbound("4", 9, {{36, "4"}})).ok());
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 4);
	EXPECT_FALSE(feed(inbound("4", 9, {{36, "2"}})).ok());
	EXPECT_EQ(session->nextTargetSeqNumForTest(), 4);
	EXPECT_NE(connection.writes.back().find("\x01" "35=3\x01"), std::string::npos);
	EXPECT_NE(connection.writes.back().find("\x01" "371=36\x01"), std::string::npos);
}

TEST_P(SessionFaultTests, MalformedStoredMessagesAreReplacedByGapFills) {
	preload = {{1, false, std::string("A\x01")},
			   {2, false, std::string("A=1\x01")},
			   {3, false, std::string("35=D\x01")},
			   {5, false, std::string("B\x01")},
			   {6, false, std::string("35=D")},					  // without the last separator
			   {7, false, std::string("35=D\x01" "95=99\x01" "96=x\x01")}}; // less data than its length says
	createSession();
	logon();
	EXPECT_TRUE(feed(next("2", {{7, "1"}, {16, "7"}})).ok());
	EXPECT_FALSE(anyWriteContains(connection.writes, "\x01" "35=D\x01"));
	EXPECT_TRUE(anyWriteContains(connection.writes, "123=Y"));
}

TEST_P(SessionFaultTests, ResendOfStoredMessageWriteFailureIsReported) {
	preload = {{1, false, rawMessage(GetParam().beginString,
									 {{35, "D"}, {49, "SRV_MV"}, {56, "CLI_MV"}, {34, "1"},
									  {52, "20240101-00:00:00"}})}};
	createSession();
	logon();
	connection.failWrite = true;
	EXPECT_FALSE(feed(next("2", {{7, "1"}, {16, "1"}})).ok());
}

TEST_P(SessionFaultTests, GapFillWriteFailureDuringResendIsReported) {
	preload = {{1, false, std::string("A\x01")}};
	createSession();
	logon();
	connection.failWrite = true;
	EXPECT_FALSE(feed(next("2", {{7, "1"}, {16, "1"}})).ok());
}

TEST_P(SessionFaultTests, BusinessRejectIsSentWithAndWithoutText) {
	logon();
	EXPECT_TRUE(sendReject(1, "D", 3, "no such").ok());
	EXPECT_TRUE(sendReject(2, "D", 0, {}).ok());
	EXPECT_TRUE(anyWriteContains(connection.writes, "35=j"));
	connection.failWrite = true;
	EXPECT_FALSE(sendReject(3, "D", 0, "x").ok());
}

TEST_P(SessionFaultTests, PendingBufferConsumesProcessedFramesBeforeIncompleteTail) {
	logon();
	const int64_t n = session->nextTargetSeqNumForTest();
	const std::string first = inbound("0", n);
	const std::string second = inbound("0", n + 1);
	const std::size_t firstCut = first.size() / 2;
	const std::size_t secondCut = second.size() / 2;

	EXPECT_TRUE(feed(first.substr(0, firstCut)).ok());
	EXPECT_TRUE(feed(first.substr(firstCut) + second.substr(0, secondCut)).ok());
	EXPECT_EQ(session->nextTargetSeqNumForTest(), n + 1);
	EXPECT_TRUE(feed(second.substr(secondCut)).ok());
	EXPECT_EQ(session->nextTargetSeqNumForTest(), n + 2);
}

TEST_P(SessionFaultTests, PendingBufferIsClearedOnParseError) {
	logon();
	const int64_t n = session->nextTargetSeqNumForTest();
	EXPECT_TRUE(feed(std::string("8=") + GetParam().beginString + "\x01" + "9=5\x01").ok());
	EXPECT_FALSE(feed(std::string("35=0\x01") + "XX").ok());

	EXPECT_TRUE(feed(inbound("0", n)).ok());
	EXPECT_EQ(session->nextTargetSeqNumForTest(), n + 1);
}

TEST_P(SessionFaultTests, PendingBufferReserveFailureIsReported) {
	logon();
	const int64_t n = session->nextTargetSeqNumForTest();
	const std::string first = inbound("0", n);
	ASSERT_TRUE(feed(first.substr(0, first.size() / 2)).ok());

	const char byte = 'x';
	const auto rc = session->onReceive(&byte, static_cast<std::size_t>(1) << 62);
	EXPECT_FALSE(rc.ok());
	EXPECT_EQ(rc.code, falconfix::errors::code::system::OUT_OF_MEMORY);
}

INSTANTIATE_TEST_SUITE_P(
	Versions,
	SessionFaultTests,
	::testing::Values(VersionParam{"FIX.4.2", falconfix::ProtocolVersion::FIX42},
					  VersionParam{"FIX.4.3", falconfix::ProtocolVersion::FIX43},
					  VersionParam{"FIX.4.4", falconfix::ProtocolVersion::FIX44}));

} // namespace
