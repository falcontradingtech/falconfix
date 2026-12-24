// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <atomic>
#include <falconfix/fix44/core/enums.h>
#include <falconfix/fix44/engine/session.h>
#include <falconfix/session/tcp_frame_view.h>
#include <falconfix/fix44/messages/Logon.h>
#include <falconfix/app/fix_application.h>
#include <falconfix/connection/i_connection.h>
#include <falconfix/logger/message_log.h>
#include <falconfix/runtime/protocol_factory.h>
#include <falconfix/store/memory_message_store.h>
#include <support/app_test_support.h>
#include <falconfix/utils/fast_buffer.h>

#include <string>

namespace {

constexpr char kSOH = '\x01';

std::string makeConcatenatedFrames() {
    std::string out;

    out += "8=FIX.4.4";
    out += kSOH;
    out += "9=000067";
    out += kSOH;
    out += "35=A";
    out += kSOH;
    out += "49=CLIENT";
    out += kSOH;
    out += "56=SERVER";
    out += kSOH;
    out += "34=1";
    out += kSOH;
    out += "52=20260511-18:19:04.346";
    out += kSOH;
    out += "98=0";
    out += kSOH;
    out += "108=60";
    out += kSOH;
    out += "10=097";
    out += kSOH;

    out += "8=FIX.4.4";
    out += kSOH;
    out += "9=000077";
    out += kSOH;
    out += "35=x";
    out += kSOH;
    out += "49=CLIENT";
    out += kSOH;
    out += "56=SERVER";
    out += kSOH;
    out += "34=2";
    out += kSOH;
    out += "52=20260511-18:19:04.346";
    out += kSOH;
    out += "320=SECLIST_REQ";
    out += kSOH;
    out += "559=4";
    out += kSOH;
    out += "10=196";
    out += kSOH;

    return out;
}

class TestApp final : public falconfix::FIXApplication {
public:
    std::atomic<int> onLogonCount{0};

    void onCreate(const falconfix::SessionID &) override {}
    void onLogon(const falconfix::SessionID &) override { ++onLogonCount; }
    void onLogout(const falconfix::SessionID &) override {}

    FFStatus toAdmin(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
    FFStatus fromAdmin(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
    FFStatus toApp(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
    FFStatus fromApp(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
};

class TestConnection final : public falconfix::IConnection {
public:
    FFStatus start() noexcept override { return FF_OK(); }
    FFStatus write(const char *, std::size_t) noexcept override { return FF_OK(); }
    FFStatus writeAsync(const char *, std::size_t) noexcept override { return FF_OK(); }
    void disconnect() noexcept override {}
    void close() noexcept override {}
    void detach() noexcept override {}
    FFStatus onTimer() noexcept override { return FF_OK(); }
};

std::string encodeInboundLogon(int64_t seqNum, const falconfix::SessionID &sid) {
    fix44::messages::Logon msg;
    msg.setEncryptMethod(0);
    msg.setHeartBtInt(30);

    FFStatus rc = falconfix::prepareOutbound<fix44::engine::Dialect>(msg, seqNum, sid);
    EXPECT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);

    falconfix::FastBuffer out;
    rc = msg.toString(out);
    EXPECT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);

    return std::string(out.data(), out.size());
}

} // namespace

TEST(FIXSessionTests, TCPFrameViewParsesConcatenatedFramesSequentially) {
    const std::string data = makeConcatenatedFrames();

    falconfix::TCPFrameView first;
    FFStatus rc = falconfix::parseTCPFrame<fix44::engine::Dialect>(data.data(), data.size(), first);

    ASSERT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);
    EXPECT_EQ(first.begin, data.data());
    EXPECT_LT(first.end, data.data() + data.size());
    EXPECT_EQ(first.msgType, "A");
    EXPECT_EQ(first.msgSeqNum, 1);
    EXPECT_EQ(first.sendingTime, 20260511181904346);
    EXPECT_EQ(*first.end, '8');

    falconfix::TCPFrameView second;
    const char *secondBegin = first.end;
    const std::size_t secondSize = static_cast<std::size_t>((data.data() + data.size()) - secondBegin);
    rc = falconfix::parseTCPFrame<fix44::engine::Dialect>(secondBegin, secondSize, second);

    ASSERT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);
    EXPECT_EQ(second.begin, first.end);
    EXPECT_EQ(second.end, data.data() + data.size());
    EXPECT_EQ(second.msgType, "x");
    EXPECT_EQ(second.msgSeqNum, 2);
}

TEST(FIXSessionTests, TCPFrameViewReportsIncompleteFrameWithoutParseError) {
    const std::string data = makeConcatenatedFrames();
    const std::size_t split = data.find("10=097");
    ASSERT_NE(split, std::string::npos);

    falconfix::TCPFrameView frame;
    FFStatus rc = falconfix::parseTCPFrame<fix44::engine::Dialect>(data.data(), split, frame);

    EXPECT_TRUE(falconfix::isIncompleteTCPFrame(rc));
    EXPECT_EQ(rc.domain, falconfix::errors::Domain::socket);
    EXPECT_EQ(rc.code, falconfix::errors::code::socket::BUFFER_UNDERFLOW);
}

TEST(FIXSessionTests, TCPFrameViewWaitsForTheRestOfTheHeader) {
    const std::string data = "8=FIX.4.4-WITH-A-LONG-NAME" + std::string(1, kSOH);
    for (const std::string_view tail : {"", "9", "9=", "9=67"}) {
        const std::string part = data + std::string(tail);
        falconfix::TCPFrameView frame;
        const FFStatus rc = falconfix::parseTCPFrame<fix44::engine::Dialect>(part.data(), part.size(), frame);
        EXPECT_TRUE(falconfix::isIncompleteTCPFrame(rc)) << tail;
    }
}

TEST(FIXSessionTests, TCPFrameViewRefusesATagThatIsNotANumber) {
    using falconfix::errors::code::fix::parse::MALFORMED_TAG;

    for (const std::string_view field : {"8=FIX.4.4", "9=000067", "10=097"}) {
        std::string data = makeConcatenatedFrames();
        data[data.find(field)] = 'x';

        falconfix::TCPFrameView frame;
        const FFStatus rc = falconfix::parseTCPFrame<fix44::engine::Dialect>(data.data(), data.size(), frame);
        EXPECT_EQ(rc.code, MALFORMED_TAG) << field;
    }
}

TEST(FIXSessionTests, TCPFrameViewRefusesACheckSumThatHasNotThreeDigits) {
    using falconfix::errors::code::fix::parse::INVALID_CHECKSUM;

    for (const std::string_view text : {"10=0097", "10=97"}) {
        std::string data = makeConcatenatedFrames();
        data.replace(data.find("10=097"), 6, text);

        falconfix::TCPFrameView frame;
        const FFStatus rc = falconfix::parseTCPFrame<fix44::engine::Dialect>(data.data(), data.size(), frame);
        EXPECT_EQ(rc.code, INVALID_CHECKSUM) << text;
    }
}

TEST(FIXSessionTests, TCPFrameViewRefusesASendingTimeOutOfTheStandard) {
    for (const std::string_view text : {"20260511181904346----", "20260511-18:19:04,346", "20260231-18:19:04.346"}) {
        std::string data = makeConcatenatedFrames();
        data.replace(data.find("52=") + 3, text.size(), text);

        falconfix::TCPFrameView frame;
        const FFStatus rc = falconfix::parseTCPFrame<fix44::engine::Dialect>(data.data(), data.size(), frame);
        EXPECT_FALSE(rc.ok()) << text;
        EXPECT_FALSE(falconfix::isIncompleteTCPFrame(rc)) << text;
    }
}

TEST(FIXSessionTests, SessionChecksTheSendingTimeItReceives) {
    const falconfix::SessionID clientSid(app_test_support::beginString(), "CLIENT_ST", "SERVER_ST");

    const auto receive = [&](const std::string &raw) {
        TestApp app;
        TestConnection connection;

        falconfix::SessionConfig cfg;
        cfg.protocol.version = falconfix::ProtocolVersion::FIX44;
        cfg.connection.heartBtIntMs = 30000;
        cfg.connection.validateSendingTime = true;
        cfg.connection.maxLatencyMs = 60000;
        cfg.sessionID = falconfix::SessionID(app_test_support::beginString(), "SERVER_ST", "CLIENT_ST");

        auto session = falconfix::ProtocolFactory::createSession(
            app,
            cfg,
            std::make_unique<falconfix::NullMessageLog>(),
            std::make_unique<falconfix::MemoryMessageStore>()
        );
        session->bindConnection(connection);
        EXPECT_TRUE(session->onConnected().ok());
        (void)session->onReceive(raw.data(), raw.size());
        return app.onLogonCount.load();
    };

    std::string raw = encodeInboundLogon(1, clientSid);
    EXPECT_EQ(receive(raw), 1);

    raw.replace(raw.find("52=") + 3, 4, "2020");
    EXPECT_EQ(receive(raw), 0);
}

TEST(FIXSessionTests, SessionAccumulatesFragmentedTCPFrame) {
    TestApp app;
    TestConnection connection;

    falconfix::SessionConfig cfg;
    cfg.protocol.version = falconfix::ProtocolVersion::FIX44;
    cfg.connection.heartBtIntMs = 30000;
    cfg.connection.validateSendingTime = false;
    cfg.sessionID = falconfix::SessionID(app_test_support::beginString(), "SERVER_FRAG", "CLIENT_FRAG");

    auto session = falconfix::ProtocolFactory::createSession(
        app,
        cfg,
        std::make_unique<falconfix::NullMessageLog>(),
        std::make_unique<falconfix::MemoryMessageStore>()
    );
    ASSERT_NE(session, nullptr);

    session->bindConnection(connection);
    FFStatus rc = session->onConnected();
    ASSERT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);

    const falconfix::SessionID clientSid(app_test_support::beginString(), "CLIENT_FRAG", "SERVER_FRAG");
    const int64_t expectedSeqNum = session->nextTargetSeqNumForTest();
    const std::string raw = encodeInboundLogon(expectedSeqNum, clientSid);
    const std::size_t split = raw.size() / 2;

    rc = session->onReceive(raw.data(), split);
    ASSERT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);
    EXPECT_EQ(app.onLogonCount.load(), 0);
    EXPECT_EQ(session->nextTargetSeqNumForTest(), expectedSeqNum);

    rc = session->onReceive(raw.data() + split, raw.size() - split);
    ASSERT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);
    EXPECT_EQ(app.onLogonCount.load(), 1);
    EXPECT_EQ(session->nextTargetSeqNumForTest(), expectedSeqNum + 1);
}
