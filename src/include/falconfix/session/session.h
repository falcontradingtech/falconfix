// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <cassert>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>

#include <falconfix/app/fix_application.h>
#include <falconfix/connection/i_connection.h>
#include <falconfix/logger/message_log.h>
#include <falconfix/session/outbound_prepare.h>
#include <falconfix/session/session_base.h>
#include <falconfix/session/session_rules.h>
#include <falconfix/session/session_schedule.h>
#include <falconfix/session/session_settings.h>
#include <falconfix/session/session_state.h>
#include <falconfix/session/tcp_frame_view.h>
#include <falconfix/store/message_store.h>
#include <falconfix/store/null_message_store.h>
#include <falconfix/utils/fast_buffer.h>
#include <falconfix/utils/tick_clock.h>
#include <falconfix/utils/error_codes.h>

namespace falconfix {

enum class SeqNumState : uint8_t {
    Expected,
    Gap,
    PossDupOld,
    InvalidOld
};

[[nodiscard]] inline SeqNumState classifySeqNum(int64_t msgSeqNum,
                                                int64_t expectedSeqNum,
                                                bool possDup) noexcept {
    if (msgSeqNum == expectedSeqNum) { return SeqNumState::Expected; }
    if (msgSeqNum > expectedSeqNum) {  return SeqNumState::Gap; }
    return possDup ? SeqNumState::PossDupOld : SeqNumState::InvalidOld;
}

// The session of every FIX version. What is specific to one comes from Dialect, which the generator emits in
// engine/session.h (the messages of the session, the dispatch and the clock), and from its row of kSessionRules.
template<typename Dialect>
class Session final : public SessionBase {
    static constexpr SessionRules RULES = sessionRulesOf(Dialect::VERSION);

    SessionID m_sid;
    FIXApplication &m_app;
    SessionConfig m_cfg;
    IConnection *m_connection{nullptr};
    std::unique_ptr<MessageLog> m_log;
    std::unique_ptr<MessageStore> m_store;
    SessionState m_state;
    FastBuffer m_out;
    FastBuffer m_in;
    mutable std::recursive_mutex m_mutex;

    std::string m_sidText;
    std::string m_logoutReason; // of a Logout that waits for a resend

public:
    Session(FIXApplication &app,
            const SessionConfig &cfg,
            std::unique_ptr<MessageLog> log,
            std::unique_ptr<MessageStore> store);

    const SessionID &sessionID() const noexcept override { return m_sid; }
    ProtocolVersion protocolVersion() const noexcept override { return Dialect::VERSION; }
    void bindConnection(IConnection &connection) noexcept override { m_connection = &connection; }
    [[nodiscard]] IConnection &connection() noexcept {
        assert(m_connection != nullptr);
        return *m_connection;
    }

    template<typename Msg>
    FFStatus send(Msg &msg) noexcept {
        std::lock_guard<std::recursive_mutex> lock(m_mutex);

        // Connected, and no Logon has left yet: it is always the first message.
        if (!Msg::IS_ADMIN && m_state.status == SessionStatus::Connected) [[unlikely]] {
            return FF_FIX_SESSION_ERR(NOT_LOGGED_ON, 0);
        }

        const int64_t seqNum = m_store->nextSenderSeqNum();

        FFStatus rc = prepareOutbound<Dialect>(msg, seqNum, m_sid);
        if (!rc.ok()) [[unlikely]] {
            return rc;
        }

        FIXMessageRef ref{
            .ptr = &msg,
            .msgType = Msg::MSGTYPE,
            .protocol = Msg::PROTOCOL
        };

        rc = Msg::IS_ADMIN ? m_app.toAdmin(ref, m_sid) : m_app.toApp(ref, m_sid);
        if (!rc.ok()) [[unlikely]] {
            return rc;
        }

        rc = msg.toString(m_out, m_cfg.connection.millisecondsInTimeStamp);
        if (!rc.ok()) [[unlikely]] {
            return rc;
        }

        // Stored before it leaves: whatever the peer may have received can be sent again, even after a crash.
        rc = m_store->storeOutgoing(seqNum, Msg::MSGTYPE, Msg::IS_ADMIN, {m_out.data(), m_out.size()});
        if (!rc.ok()) [[unlikely]] {
            return rc;
        }
        m_store->incrNextSenderSeqNum();

        rc = connection().write(m_out.data(), m_out.size());
        if (!rc.ok()) [[unlikely]] {
            // The peer did not get the whole message, and who called hears that it failed: it must not leave later, in
            // a resend. The end of the connection may have reset the sequence meanwhile.
            if (m_store->nextSenderSeqNum() == seqNum + 1) {
                m_store->setNextSenderSeqNum(seqNum);
            }
            return rc;
        }

        m_state.lastSentMs = TickClock::getTickCount();

        m_log->outgoing(m_sidText, {m_out.data(), m_out.size()});
        return FF_OK();
    }

    FFStatus doLogout(std::string_view reason = {}) noexcept override;
    FFStatus sendReject(int64_t refSeqNum, int32_t refTagID, std::string_view text, RejectReason reason) noexcept;

private:
    FFStatus onReceive(const char *data, std::size_t size) noexcept override;
    FFStatus onConnected() noexcept override;
    FFStatus onDisconnected() noexcept override;
    FFStatus onTimer() noexcept override;

    void beginClosing(SessionStatus status) noexcept;
    FFStatus handleFrame(const TCPFrameView &frame) noexcept;
    FFStatus handleMalformedFrame(const TCPFrameView &frame, const FFStatus &error) noexcept;
    FFStatus refuseMessage(const TCPFrameView &frame, const FFStatus &error) noexcept;
    FFStatus refuseLowSeqNum(const TCPFrameView &frame) noexcept;
    FFStatus checkBeforeLogon(const TCPFrameView &frame) noexcept;
    void giveUp() noexcept;
    FFStatus consumeMessage(const TCPFrameView &frame, bool advance) noexcept;
    FFStatus requestResend(int64_t untilSeqNum) noexcept;
    FFStatus answerLogout() noexcept;

    FFStatus sendLogon(bool resetSeqNums) noexcept;
    FFStatus sendLogout(std::string_view reason) noexcept;
    template<typename MessageT>
    void setFittingText(MessageT &msg, std::string_view text) noexcept;
    FFStatus sendHeartbeat() noexcept;
    FFStatus sendTestRequest() noexcept;

    FFStatus sendResendRequest(int64_t beginSeqNo, int64_t endSeqNo) noexcept;
    FFStatus sendSequenceResetGapFill(int64_t msgSeqNum, int64_t newSeqNo) noexcept;
    FFStatus sendBusinessReject(int64_t refSeqNum, std::string_view refMsgType, int32_t reason, std::string_view text) noexcept;
    FFStatus resendApplicationMessage(const StoredMessageView &stored) noexcept;
    static bool buildPossDupReplay(std::string_view raw, std::string_view sendingTime, std::string &out);

    FFStatus validateSessionIdentity(std::string_view beginString,
                                     std::string_view senderCompID,
                                     std::string_view targetCompID) noexcept;
    FFStatus validateSendingTime(int64_t sendingTimeMs) noexcept;
    [[nodiscard]] bool isDisconnected() const noexcept override {
        std::lock_guard<std::recursive_mutex> lock(m_mutex);
        return m_state.status == SessionStatus::Disconnected;
    }
    [[nodiscard]] bool isWithinSchedule(int64_t nowsecs = 0) const noexcept override;
public:
    [[nodiscard]] bool validatesRequiredFields() const noexcept { return m_cfg.connection.validateRequiredFields; }

    FFStatus handleLogonReceived(const typename Dialect::Logon &msg) noexcept;
    FFStatus handleLogoutReceived(const typename Dialect::Logout &msg) noexcept;
    FFStatus handleHeartbeatReceived(const typename Dialect::Heartbeat &msg) noexcept;
    FFStatus handleTestRequestReceived(const typename Dialect::TestRequest &msg) noexcept;
    FFStatus handleResendRequestReceived(const typename Dialect::ResendRequest &msg) noexcept;
    FFStatus handleRejectReceived(const typename Dialect::Reject &msg) noexcept;
    FFStatus handleBusinessMessageRejectReceived(const typename Dialect::BusinessMessageReject &msg) noexcept;
    FFStatus handleSequenceResetReceived(const typename Dialect::SequenceReset &msg) noexcept;

#ifdef FALCONFIX_ENABLE_TEST_API
    FFStatus validateSessionIdentityForTest(std::string_view beginString,
                                            std::string_view senderCompID,
                                            std::string_view targetCompID) noexcept override;
    FFStatus validateSendingTimeForTest(int64_t sendingTimeMs) noexcept override;
    FFStatus sendBusinessRejectForTest(int64_t refSeqNum, std::string_view refMsgType, int32_t reason, std::string_view text) noexcept;
    void setScheduleForTest(int64_t start, int64_t end) noexcept;

    void setNextSenderSeqNumForTest(int64_t seqNum) noexcept override;
    void setNextTargetSeqNumForTest(int64_t seqNum) noexcept override;
    int64_t nextSenderSeqNumForTest() const noexcept override;
    int64_t nextTargetSeqNumForTest() const noexcept override;
    void setAwaitingTestResponseForTest(bool awaiting, uint64_t testRequestID) noexcept override;
    bool awaitingTestResponseForTest() const noexcept override;
    uint64_t testRequestIDForTest() const noexcept override;
#endif
};

} // namespace falconfix
