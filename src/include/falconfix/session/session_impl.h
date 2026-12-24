// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

// The definitions of session.h. Only the generated engine/session.cpp of each version includes this file, to
// instantiate its session once.

#include <array>
#include <cinttypes>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <utility>
#include <vector>

#include <falconfix/session/session.h>
#include <falconfix/session/session_tags.h>
#include <falconfix/utils/string_utils.h>

namespace falconfix {

template<typename Dialect>
Session<Dialect>::Session(FIXApplication &app,
                 const SessionConfig &cfg,
                 std::unique_ptr<MessageLog> log,
                 std::unique_ptr<MessageStore> store)
    : m_sid(cfg.sessionID),
      m_app(app),
      m_cfg(cfg),
      m_log(std::move(log)),
      m_store(std::move(store)) {
    m_sidText = m_sid.toString();

    if (!m_log) {
        m_log = std::make_unique<NullMessageLog>();
    }
    if (!m_store) {
        m_store = std::make_unique<NullMessageStore>();
    }
}

template<typename Dialect>
FFStatus Session<Dialect>::doLogout(std::string_view reason) noexcept {
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    if (m_state.closing() ||
        m_state.status == SessionStatus::Disconnected) {
        return FF_OK();
    }

    if (m_state.status == SessionStatus::Connected) { // no Logon has left, so there is no session to end
        giveUp();
        return FF_OK();
    }

    if (m_state.awaitingResend) {
        m_logoutReason = reason;
        beginClosing(SessionStatus::Closing);
        return FF_OK();
    }

    return sendLogout(reason);
}

// From here on the session waits for the peer, for LogoutTimeout at most.
template<typename Dialect>
void Session<Dialect>::beginClosing(SessionStatus status) noexcept {
    m_state.status = status;
    m_state.closingSinceMs = TickClock::getTickCount();
}

template<typename Dialect>
FFStatus Session<Dialect>::onReceive(const char *data, std::size_t size) noexcept {
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    if (m_state.status == SessionStatus::Disconnected || m_state.gaveUp) {
        return FF_OK();
    }

    if (!data && size > 0) [[unlikely]] {
        return FF_FIX_PARSE_ERR(INVALID_LENGTH, 0);
    }

    const bool hasPending = !m_in.empty();
    if (hasPending || size == 0) {
        if (size > 0) {
            if (!m_in.reserve_noexcept(m_in.size() + size)) [[unlikely]] {
                return FF_SYS_ERR(OUT_OF_MEMORY);
            }
            m_in.append(data, size);
        }
        data = m_in.data();
        size = m_in.size();
    }

    const bool usingPending = !m_in.empty();
    const char *cursor = data;
    const char *end = data + size;
    FFStatus result = FF_OK(); // the first failure: a message that fails does not take the next ones with it

    while (cursor < end) {
        TCPFrameView frame;

        FFStatus rc = parseTCPFrame<Dialect>(cursor, static_cast<std::size_t>(end - cursor), frame);
        if (isIncompleteTCPFrame(rc)) [[unlikely]] {
            if (usingPending) {
                m_in.consume(static_cast<std::size_t>(cursor - data));
            }
            else {
                const std::size_t remaining = static_cast<std::size_t>(end - cursor);
                if (!m_in.reserve_noexcept(remaining)) [[unlikely]] {
                    return FF_SYS_ERR(OUT_OF_MEMORY);
                }
                m_in.append(cursor, remaining);
            }

            return result;
        }
        if (!rc.ok() && frame.end) [[unlikely]] {
            // The message is wrong but whole: the next ones are read as usual.
            rc = handleMalformedFrame(frame, rc);
            if (!rc.ok() && result.ok()) {
                result = rc;
            }
            if (m_state.gaveUp) {
                break;
            }
            cursor = frame.end;
            continue;
        }
        if (!rc.ok()) [[unlikely]] {
            if (usingPending) {
                m_in.clear();
            }
            // Where the next message starts is unknown. What is lost is asked for when the next one opens a gap.
            m_log->event(m_sidText, errors::format_error(rc));
            return rc;
        }

        rc = handleFrame(frame);
        if (!rc.ok() && result.ok()) [[unlikely]] {
            result = rc;
        }
        if (m_state.status == SessionStatus::Disconnected || m_state.gaveUp) {
            break;
        }

        cursor = frame.end;
    }

    if (usingPending) {
        m_in.clear();
    }

    return result;
}

template<typename Dialect>
FFStatus Session<Dialect>::handleFrame(const TCPFrameView &frame) noexcept {
    FFStatus rc = validateSessionIdentity(
        frame.beginString,
        frame.senderCompID,
        frame.targetCompID
    );
    if (!rc.ok()) [[unlikely]] {
        m_log->event(m_sidText, errors::format_error(rc));
        if (!m_state.receivedLogon) {
            giveUp(); // not the peer of this session: nothing is answered
        }
        return rc;
    }

    m_log->incoming(m_sidText, {frame.begin, static_cast<std::size_t>(frame.end - frame.begin)});
    m_state.lastReceivedMs = TickClock::getTickCount();

    rc = checkBeforeLogon(frame);
    if (!rc.ok()) [[unlikely]] {
        return rc;
    }

    // An acceptor that starts again at every Logon does so before it looks at the number of this one.
    if (frame.msgType == Dialect::Logon::MSGTYPE && !m_state.receivedLogon && !m_state.sentLogon &&
        m_cfg.connection.resetOnLogon) {
        m_store->reset();
    }

    // These get a sequence out of trouble, so they hold whatever their own number: a SequenceReset without GapFillFlag,
    // and a Logon that starts again from 1.
    const bool resetsSequence = (frame.msgType == Dialect::SequenceReset::MSGTYPE && !frame.gapFill) ||
        (frame.msgType == Dialect::Logon::MSGTYPE && frame.resetSeqNum);
    const SeqNumState seqNumState = resetsSequence
        ? SeqNumState::Expected
        : classifySeqNum(frame.msgSeqNum, m_store->nextTargetSeqNum(), frame.possDup);

    switch (seqNumState) {
    case SeqNumState::Expected:
        break;

    case SeqNumState::Gap:
        // These are handled at once, whatever is missing before them: the peer's gap fill covers them, so they are
        // not seen again. Two sides that miss messages at the same time depend on each other's ResendRequest.
        if (frame.msgType == Dialect::Logon::MSGTYPE ||
            frame.msgType == Dialect::Logout::MSGTYPE ||
            frame.msgType == Dialect::ResendRequest::MSGTYPE) {
            break;
        }

        rc = requestResend(frame.msgSeqNum);
        return rc.ok() ? FF_FIX_SESSION_ERR(RESEND_REQUIRED, static_cast<int32_t>(frame.msgSeqNum)) : rc;

    case SeqNumState::PossDupOld:
        m_log->event(m_sidText, "old possdup message ignored");
        return FF_OK();

    case SeqNumState::InvalidOld:
        return refuseLowSeqNum(frame);
    }

    if (m_cfg.connection.validateSendingTime) {
        rc = validateSendingTime(frame.sendingTime > 0 ? utcTimestampToEpochMs(frame.sendingTime) : 0);
        if (!rc.ok()) [[unlikely]] {
            return refuseMessage(frame, rc);
        }
    }

    rc = Dialect::dispatchInbound(*this, m_app, m_sid, frame);
    if (!rc.ok()) [[unlikely]] {
        if (rc.domain == errors::Domain::fix_parse || rc.domain == errors::Domain::fix_validation) {
            return refuseMessage(frame, rc);
        }
        m_log->event(m_sidText, errors::format_error(rc));

        // Received all the same: asking for it again would only repeat the failure. A Logon that failed does not
        // count, as it may not come from the peer.
        if (frame.msgSeqNum == m_store->nextTargetSeqNum() && frame.msgType != Dialect::Logon::MSGTYPE) {
            (void)consumeMessage(frame, true);
        }
        if (!m_state.sentLogon && !m_state.sentLogout) {
            giveUp(); // the Logon was refused, by the application for one, and nothing will answer it
        }
        return rc;
    }

    if (seqNumState == SeqNumState::Gap) {
        // A Logout asks for what is missing by itself, and a Logon may have reset the sequence.
        return frame.msgType != Dialect::Logout::MSGTYPE && m_store->nextTargetSeqNum() < frame.msgSeqNum
            ? requestResend(frame.msgSeqNum)
            : FF_OK();
    }

    if (m_state.status == SessionStatus::Disconnected &&
        (m_cfg.connection.resetOnLogout ||
         m_cfg.connection.resetOnDisconnect ||
         m_cfg.schedule.resetSeqNumsDaily)) {
        return FF_OK();
    }

    return consumeMessage(frame, frame.msgType != Dialect::SequenceReset::MSGTYPE);
}

// A whole message with a field that cannot be read. Without a sequence number there is nothing to answer.
template<typename Dialect>
FFStatus Session<Dialect>::handleMalformedFrame(const TCPFrameView &frame, const FFStatus &error) noexcept {
    m_log->incoming(m_sidText, {frame.begin, static_cast<std::size_t>(frame.end - frame.begin)});
    m_state.lastReceivedMs = TickClock::getTickCount();

    if (!m_state.receivedLogon) {
        FFStatus rc = validateSessionIdentity(frame.beginString, frame.senderCompID, frame.targetCompID);
        if (!rc.ok()) {
            m_log->event(m_sidText, errors::format_error(error));
            giveUp();
            return error;
        }
        rc = checkBeforeLogon(frame);
        if (!rc.ok()) {
            return rc;
        }
    }

    if (frame.msgSeqNum > 0) {
        switch (classifySeqNum(frame.msgSeqNum, m_store->nextTargetSeqNum(), frame.possDup)) {
        case SeqNumState::Expected:
            return refuseMessage(frame, error);

        case SeqNumState::Gap:
            (void)requestResend(frame.msgSeqNum);
            break;

        case SeqNumState::PossDupOld:
            break;

        case SeqNumState::InvalidOld:
            m_log->event(m_sidText, errors::format_error(error));
            return refuseLowSeqNum(frame);
        }
    }

    m_log->event(m_sidText, errors::format_error(error));
    return error;
}

// A number already used, without PossDupFlag: the two sides do not agree on the sequence, and no message can put it
// right. The peer is told why and the connection ends; whoever runs the session decides which side is to be reset.
template<typename Dialect>
FFStatus Session<Dialect>::refuseLowSeqNum(const TCPFrameView &frame) noexcept {
    std::array<char, 96> text{};
    (void)std::snprintf(text.data(), text.size(), "MsgSeqNum too low, expecting %" PRId64 " but received %" PRId64,
                        m_store->nextTargetSeqNum(), frame.msgSeqNum);
    m_log->event(m_sidText, text.data());

    const FFStatus error = FF_FIX_SESSION_ERR(SEQ_NUM_TOO_LOW, session_tags::MsgSeqNum);
    if (m_state.sentLogout && frame.msgType != Dialect::Logout::MSGTYPE) {
        return error; // already leaving: only the answer to our Logout is missing
    }

    const FFStatus rc = sendLogout(text.data());
    giveUp();
    return rc.ok() ? error : rc;
}

// Until the peer's Logon arrives, only it is read, or the answer to what was already sent: a Logout or a Reject.
// An acceptor takes it only within its schedule.
template<typename Dialect>
FFStatus Session<Dialect>::checkBeforeLogon(const TCPFrameView &frame) noexcept {
    if (m_state.receivedLogon) {
        return FF_OK();
    }
    if (frame.msgType == Dialect::Logon::MSGTYPE) {
        if (m_state.sentLogon || isWithinSchedule()) {
            return FF_OK();
        }
        m_log->event(m_sidText, "logon refused: outside the session schedule");
        giveUp();
        return FF_FIX_SESSION_ERR(LOGON_FAILED, 0);
    }
    if ((m_state.sentLogon || m_state.sentLogout) &&
        (frame.msgType == Dialect::Logout::MSGTYPE || frame.msgType == Dialect::Reject::MSGTYPE)) {
        return FF_OK();
    }

    m_log->event(m_sidText, "the first message is not a Logon");
    giveUp();
    return FF_FIX_SESSION_ERR(NOT_LOGGED_ON, session_tags::MsgType);
}

// Ends the connection, and nothing more is read from it.
template<typename Dialect>
void Session<Dialect>::giveUp() noexcept {
    m_state.gaveUp = true;
    connection().disconnect();
}

// Answers with a Reject. The message counts as received: otherwise the next one would open a gap, and the refused
// one would be asked for and refused again without end. Always returns a failure.
template<typename Dialect>
FFStatus Session<Dialect>::refuseMessage(const TCPFrameView &frame, const FFStatus &error) noexcept {
    m_log->event(m_sidText, errors::format_error(error));

    const FFStatus rc = sendReject(frame.msgSeqNum, error.tag, errors::format_error(error), toRejectReason(error));
    if (rc.ok() && frame.msgSeqNum == m_store->nextTargetSeqNum()) {
        (void)consumeMessage(frame, true);
    }

    return error;
}

template<typename Dialect>
FFStatus Session<Dialect>::consumeMessage(const TCPFrameView &frame, bool advance) noexcept {
    FFStatus rc = m_store->storeIncoming(
        frame.msgSeqNum,
        {frame.begin, static_cast<std::size_t>(frame.end - frame.begin)}
    );
    if (!rc.ok()) [[unlikely]] {
        return rc;
    }

    if (advance) {
        m_store->incrNextTargetSeqNum();
    }

    if (m_state.awaitingResend && m_store->nextTargetSeqNum() > m_state.resendUntilSeqNum) {
        m_state.awaitingResend = false;

        if (m_state.receivedLogout && !m_state.sentLogout) {
            // More may be missing between the last message asked for and the Logout.
            return m_store->nextTargetSeqNum() <= m_state.receivedLogoutSeqNum
                ? requestResend(m_state.receivedLogoutSeqNum)
                : answerLogout();
        }
        if (m_state.status == SessionStatus::Closing) {
            return sendLogout(m_logoutReason);
        }
    }

    return FF_OK();
}

// Asks for the messages from the next expected one, unless a resend is already on its way.
template<typename Dialect>
FFStatus Session<Dialect>::requestResend(int64_t untilSeqNum) noexcept {
    if (!m_cfg.connection.enableResendRequest || m_state.awaitingResend) {
        return FF_OK();
    }

    m_state.awaitingResend = true;
    m_state.resendUntilSeqNum = untilSeqNum;
    m_log->event(m_sidText, "sequence gap detected");

    return sendResendRequest(m_store->nextTargetSeqNum(), untilSeqNum);
}

template<typename Dialect>
FFStatus Session<Dialect>::onConnected() noexcept {
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    if (m_state.status != SessionStatus::Disconnected) {
        return FF_OK();
    }

    m_state.status = SessionStatus::Connected;
    m_state.connectedSinceMs = TickClock::getTickCount();
    m_state.gaveUp = false;
    m_state.heartBtIntMs = m_cfg.connection.heartBtIntMs;
    m_in.clear();
    m_log->event(m_sidText, "connected");

    // The side that connects speaks first. The other one answers its Logon, once it knows who is there.
    return m_cfg.connection.connectionType == ConnectionType::Initiator
        ? sendLogon(m_cfg.connection.resetOnLogon)
        : FF_OK();
}

template<typename Dialect>
FFStatus Session<Dialect>::onDisconnected() noexcept {
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    const bool wasSessionActive =
        m_state.status != SessionStatus::Disconnected &&
        (m_state.receivedLogon || m_state.sentLogout || m_state.receivedLogout);
    const bool shouldResetSeqNums =
        m_state.resetSeqNumsOnDisconnect ||
        (wasSessionActive && (
            ((m_state.sentLogout || m_state.receivedLogout) && m_cfg.connection.resetOnLogout) ||
            (!(m_state.sentLogout || m_state.receivedLogout) && m_cfg.connection.resetOnDisconnect)
        ));
    m_state.status = SessionStatus::Disconnected;
    m_log->event(m_sidText, "disconnected");

    m_state.sentLogon = false;
    m_state.receivedLogon = false;
    m_state.sentLogout = false;
    m_state.receivedLogout = false;
    m_state.awaitingResend = false;
    m_state.awaitingTestResponse = false;
    m_state.testRequestSentMs = 0;
    m_state.testRequestID = 0;

    m_logoutReason.clear();
    m_in.clear();

    if (wasSessionActive) {
        m_app.onLogout(m_sid);
    }

    if (shouldResetSeqNums) {
        m_store->reset();
        m_state.resetSeqNumsOnDisconnect = false;

        m_log->event(m_sidText, "sequence numbers reset");
    }

    return FF_OK();
}

template<typename Dialect>
FFStatus Session<Dialect>::onTimer() noexcept {
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    if (m_state.closing()) {
        if (TickClock::getTickCount() - m_state.closingSinceMs < m_cfg.connection.logoutTimeoutMs) {
            return FF_OK();
        }
        m_log->event(m_sidText, "logout timeout");
        connection().disconnect();
        return FF_FIX_SESSION_ERR(LOGOUT_FAILED, 0);
    }

    if (m_state.status != SessionStatus::Disconnected && !m_state.receivedLogon) {
        if (TickClock::getTickCount() - m_state.connectedSinceMs < m_cfg.connection.logonTimeoutMs) {
            return FF_OK();
        }
        m_log->event(m_sidText, "logon timeout");
        connection().disconnect();
        return FF_FIX_SESSION_ERR(LOGON_FAILED, 0);
    }

    if (!m_state.loggedOn()) {
        return FF_OK();
    }

    if (!isWithinSchedule()) {
        m_log->event(m_sidText, "session schedule ended");
        m_state.resetSeqNumsOnDisconnect = m_cfg.schedule.resetSeqNumsDaily;
        (void)doLogout("session closed");

        return FF_OK();
    }

    if (m_cfg.connection.disableHeartbeat) {
        return FF_OK();
    }

    const uint64_t now = TickClock::getTickCount();
    const uint64_t hb = m_state.heartBtIntMs;
    const uint64_t hbWithMargin = hb + static_cast<uint64_t>(hb / 2);

    if (m_state.awaitingTestResponse) {
        if (now - m_state.testRequestSentMs >= hb) {
            m_log->event(m_sidText, "test request timeout");

            m_state.awaitingTestResponse = false;
            beginClosing(SessionStatus::Closing);
            connection().disconnect();

            return FF_FIX_SESSION_ERR(TEST_REQUEST_TIMEOUT, 0);
        }
        return FF_OK();
    }

    if (now - m_state.lastReceivedMs >= hbWithMargin) {
        return sendTestRequest();
    }

    if (now - m_state.lastSentMs >= hb) {
        return sendHeartbeat();
    }

    return FF_OK();
}

template<typename Dialect>
FFStatus Session<Dialect>::sendLogon(bool resetSeqNums) noexcept {
    typename Dialect::Logon msg;

    if (resetSeqNums) {
        m_store->reset();
        msg.setResetSeqNumFlag(true);
    }

    msg.setEncryptMethod(0);
    msg.setHeartBtInt(static_cast<int64_t>(m_state.heartBtIntMs / 1000ULL));

    FFStatus rc = send(msg);
    if (!rc.ok()) [[unlikely]] {
        return rc;
    }

    m_state.sentLogon = true;
    m_state.status = SessionStatus::LogonSent;
    m_log->event(m_sidText, "logon sent");

    return FF_OK();
}

// The Text of a message of the session only explains it: one that is too long is cut, and the log says so, because the
// message matters more than its explanation.
template<typename Dialect>
template<typename MessageT>
void Session<Dialect>::setFittingText(MessageT &msg, std::string_view text) noexcept {
    const std::size_t capacity = msg.getText().capacity();
    if (text.size() > capacity) [[unlikely]] {
        text = text.substr(0, capacity);
        m_log->event(m_sidText, "text cut to the size of the field");
    }
    if (!text.empty()) {
        msg.setText(text);
    }
}

template<typename Dialect>
FFStatus Session<Dialect>::sendLogout(std::string_view reason) noexcept {
    if (m_state.sentLogout || m_state.status == SessionStatus::Disconnected) {
        return FF_OK();
    }

    typename Dialect::Logout msg;

    setFittingText(msg, reason);

    FFStatus rc = send(msg);
    if (!rc.ok()) [[unlikely]] {
        return rc;
    }

    m_state.sentLogout = true;
    beginClosing(SessionStatus::LogoutSent);
    m_log->event(m_sidText, "logout sent");

    return FF_OK();
}

template<typename Dialect>
FFStatus Session<Dialect>::sendHeartbeat() noexcept {
    typename Dialect::Heartbeat msg;
    return send(msg);
}

template<typename Dialect>
FFStatus Session<Dialect>::sendTestRequest() noexcept {
    typename Dialect::TestRequest msg;

    ++m_state.testRequestID;

    char buf[16];
    const std::size_t n = itoa(m_state.testRequestID, buf);

    msg.setTestReqID(std::string_view(buf, n));

    FFStatus rc = send(msg);
    if (!rc.ok()) [[unlikely]] {
        return rc;
    }

    m_state.awaitingTestResponse = true;
    m_state.testRequestSentMs = TickClock::getTickCount();

    m_log->event(m_sidText, "test request sent");

    return FF_OK();
}

template<typename Dialect>
FFStatus Session<Dialect>::sendResendRequest(int64_t beginSeqNo, int64_t endSeqNo) noexcept {
    typename Dialect::ResendRequest msg;

    msg.setBeginSeqNo(beginSeqNo);
    msg.setEndSeqNo(endSeqNo);

    FFStatus rc = send(msg);
    if (!rc.ok()) [[unlikely]] {
        return rc;
    }

    m_log->event(m_sidText, "resend request sent");
    return FF_OK();
}

template<typename Dialect>
FFStatus Session<Dialect>::sendSequenceResetGapFill(int64_t msgSeqNum, int64_t newSeqNo) noexcept {
    typename Dialect::SequenceReset msg;

    msg.getRefHeader().setMsgSeqNum(msgSeqNum);

    msg.setGapFillFlag(true);
    msg.setNewSeqNo(newSeqNo);

    FFStatus rc = prepareOutboundWithoutSeqOverride<Dialect>(msg, m_sid);
    if (!rc.ok()) [[unlikely]] {
        return rc;
    }

    rc = msg.toString(m_out, m_cfg.connection.millisecondsInTimeStamp);
    if (!rc.ok()) [[unlikely]] {
        return rc;
    }

    rc = connection().write(m_out.data(), m_out.size());
    if (!rc.ok()) [[unlikely]] {
        return rc;
    }

    m_state.lastSentMs = TickClock::getTickCount();

    m_log->outgoing(m_sidText, {m_out.data(), m_out.size()});
    m_log->event(m_sidText, "sequence reset gap-fill sent");

    return FF_OK();
}

template<typename Dialect>
FFStatus Session<Dialect>::sendReject(int64_t refSeqNum,
                             int32_t refTagID,
                             std::string_view text,
                             RejectReason reason) noexcept {
    typename Dialect::Reject msg;

    msg.setRefSeqNum(static_cast<int64_t>(refSeqNum));

    if (definesRejectReason(RULES, reason)) {
        msg.setSessionRejectReason(static_cast<int32_t>(reason));
    }

    if (refTagID > 0) {
        msg.setRefTagID(static_cast<int64_t>(refTagID));
    }

    setFittingText(msg, text);

    return send(msg);
}

template<typename Dialect>
FFStatus Session<Dialect>::sendBusinessReject(int64_t refSeqNum,
                                     std::string_view refMsgType,
                                     int32_t reason,
                                     std::string_view text) noexcept {
    typename Dialect::BusinessMessageReject msg;

    msg.setRefSeqNum(static_cast<int64_t>(refSeqNum));

    msg.setRefMsgType(refMsgType);
    msg.setBusinessRejectReason(static_cast<int64_t>(reason));
    setFittingText(msg, text);

    return send(msg);
}

template<typename Dialect>
FFStatus Session<Dialect>::resendApplicationMessage(const StoredMessageView &stored) noexcept {
    std::string replay;

    const UtcTimestampText now = formatUtcTimestamp(
        static_cast<int64_t>(Dialect::nowEpochMs()), m_cfg.connection.millisecondsInTimeStamp);
    if (!buildPossDupReplay(stored.raw, now.view(), replay)) [[unlikely]] {
        return sendSequenceResetGapFill(stored.seqNum, stored.seqNum + 1);
    }

    FFStatus rc = connection().write(replay.data(), replay.size());
    if (!rc.ok()) [[unlikely]] {
        return rc;
    }

    m_log->outgoing(m_sidText, replay);
    return FF_OK();
}

// The stored message as it goes out again: PossDupFlag, the SendingTime of now and the first one in OrigSendingTime.
template<typename Dialect>
/*static */
bool Session<Dialect>::buildPossDupReplay(std::string_view raw, std::string_view sendingTime, std::string &out) {
    constexpr char SOH = '\x01';

    out.clear();
    out.reserve(raw.size() + 96);

    uint32_t checksum = 0;

    auto appendChar = [&](char c) {
        out.push_back(c);
        checksum += static_cast<unsigned char>(c);
    };

    auto appendView = [&](std::string_view v) {
        out.append(v.data(), v.size());

        for (unsigned char c : v) {
            checksum += c;
        }
    };

    auto appendRaw = [&](const char *data, std::size_t size) {
        out.append(data, size);

        for (std::size_t i = 0; i < size; ++i) {
            checksum += static_cast<unsigned char>(data[i]);
        }
    };

    std::size_t bodyLengthValuePos = std::string::npos;
    std::size_t bodyStartPos = std::string::npos;
    bool hasMsgType = false;

    std::size_t pos = 0;

    while (pos < raw.size()) {
        std::size_t fieldEnd = raw.find(SOH, pos);
        if (fieldEnd == std::string_view::npos) [[unlikely]] {
            return false;
        }

        const std::size_t eq = raw.find('=', pos);
        if (eq == std::string_view::npos || eq > fieldEnd) [[unlikely]] {
            return false;
        }

        int32_t tag = 0;

        for (std::size_t i = pos; i < eq; ++i) {
            const unsigned d = static_cast<unsigned>(raw[i] - '0');

            if (d > 9) [[unlikely]] {
                return false;
            }

            tag = (tag * 10) + static_cast<int32_t>(d);
        }

        switch (tag) {

            case session_tags::CheckSum:
                pos = raw.size();
                continue;

            case session_tags::BodyLength: {
                appendView(raw.substr(pos, eq - pos + 1));

                bodyLengthValuePos = out.size();

                appendView("000000");
                appendChar(SOH);

                bodyStartPos = out.size();

                pos = fieldEnd + 1;
                continue;
            }

            case session_tags::SendingTime:
                appendView("52=");
                appendView(sendingTime);
                appendChar(SOH);
                appendView("122=");
                appendView(raw.substr(eq + 1, fieldEnd - eq));
                pos = fieldEnd + 1;
                continue;

            default:
                if (const int32_t dataTag = Dialect::dataTagOf(tag); dataTag != 0) {
                    // The length and its data go together, whatever the data has inside.
                    const char *next = raw.data() + fieldEnd + 1;
                    if (!skipDataField(next, raw.data() + raw.size(), dataTag, raw.data() + eq + 1, raw.data() + fieldEnd).ok()) [[unlikely]] {
                        return false;
                    }
                    fieldEnd = static_cast<std::size_t>(next - raw.data()) - 1;
                }
                break;
        }

        appendRaw(raw.data() + pos, fieldEnd - pos + 1);

        switch (tag) {

            case session_tags::MsgType: {
                hasMsgType = true;

                char tmp[16];
                char *p = tmp;

                *p++ = '4';
                *p++ = '3';
                *p++ = '=';
                *p++ = 'Y';
                *p++ = SOH;

                appendRaw(tmp, static_cast<std::size_t>(p - tmp));
                break;
            }

            default:
                break;
        }

        pos = fieldEnd + 1;
    }

    if (bodyLengthValuePos == std::string::npos ||
        bodyStartPos == std::string::npos ||
        !hasMsgType) [[unlikely]] {
        return false;
    }

    const std::size_t bodyLength = out.size() - bodyStartPos;

    char *digits = out.data() + bodyLengthValuePos;

    for (int i = 0; i < 6; ++i) {
        checksum -= static_cast<unsigned char>(digits[i]);
    }

    digits[0] = char('0' + ((bodyLength / 100000) % 10));
    digits[1] = char('0' + ((bodyLength / 10000) % 10));
    digits[2] = char('0' + ((bodyLength / 1000) % 10));
    digits[3] = char('0' + ((bodyLength / 100) % 10));
    digits[4] = char('0' + ((bodyLength / 10) % 10));
    digits[5] = char('0' + (bodyLength % 10));

    for (int i = 0; i < 6; ++i) {
        checksum += static_cast<unsigned char>(digits[i]);
    }

    checksum %= 256;

    // Out of the sum: the CheckSum field does not count itself.
    const char trailer[] = {'1', '0', '=', char('0' + checksum / 100), char('0' + (checksum / 10) % 10),
                            char('0' + checksum % 10), SOH};
    out.append(trailer, sizeof(trailer));

    return true;
}

template<typename Dialect>
FFStatus Session<Dialect>::validateSessionIdentity(std::string_view beginString,
                                          std::string_view senderCompID,
                                          std::string_view targetCompID) noexcept {
    if (beginString != m_sid.beginString()) [[unlikely]] {
        return FF_FIX_SESSION_ERR(SESSION_REJECT, session_tags::BeginString);
    }

    if (senderCompID != m_sid.targetCompID()) [[unlikely]] {
        return FF_FIX_SESSION_ERR(SESSION_REJECT, session_tags::SenderCompID);
    }

    if (targetCompID != m_sid.senderCompID()) [[unlikely]] {
        return FF_FIX_SESSION_ERR(SESSION_REJECT, session_tags::TargetCompID);
    }

    return FF_OK();
}

template<typename Dialect>
FFStatus Session<Dialect>::validateSendingTime(int64_t sendingTimeMs) noexcept {
    if (sendingTimeMs <= 0) [[unlikely]] {
        return FF_FIX_SESSION_ERR(SESSION_REJECT, session_tags::SendingTime);
    }

    const uint64_t nowMs = Dialect::nowEpochMs();
    const auto diff = nowMs > static_cast<uint64_t>(sendingTimeMs)
        ? nowMs - static_cast<uint64_t>(sendingTimeMs)
        : static_cast<uint64_t>(sendingTimeMs) - nowMs;

    if (diff > m_cfg.connection.maxLatencyMs) [[unlikely]] {
        return FF_FIX_SESSION_ERR(SESSION_REJECT, session_tags::SendingTime);
    }

    return FF_OK();
}

template<typename Dialect>
bool Session<Dialect>::isWithinSchedule(int64_t nowsecs /*=0*/) const noexcept {
    const auto &schedule = m_cfg.schedule;
    if (!schedule.enabled) {
        return true;
    }

    if (nowsecs == 0) {
        return session_schedule::isWithinScheduleNow(schedule);
    }

    return session_schedule::isWithinScheduleAtSeconds(schedule, nowsecs);
}

template<typename Dialect>
FFStatus Session<Dialect>::handleLogonReceived(const typename Dialect::Logon &msg) noexcept {
    if (m_state.receivedLogon || m_state.loggedOn()) {
        m_log->event(m_sidText, "duplicate logon received");

        FFStatus rc = sendLogout("duplicate logon");
        if (!rc.ok()) [[unlikely]] {
            return rc;
        }

        connection().disconnect();
        return FF_FIX_SESSION_ERR(LOGON_FAILED, 0);
    }

    if (msg.getEncryptMethod() != 0) {
        m_log->event(m_sidText, "invalid EncryptMethod received");

        FFStatus rc = sendLogout("invalid EncryptMethod");
        if (!rc.ok()) [[unlikely]] {
            return rc;
        }

        return FF_FIX_SESSION_ERR(LOGON_FAILED, session_tags::EncryptMethod);
    }

    if (msg.getHeartBtInt() <= 0 || msg.getHeartBtInt() > INT32_MAX) {
        m_log->event(m_sidText, "invalid HeartBtInt received");

        FFStatus rc = sendLogout("invalid HeartBtInt");
        if (!rc.ok()) [[unlikely]] {
            return rc;
        }

        return FF_FIX_SESSION_ERR(LOGON_FAILED, session_tags::HeartBtInt);
    }

    m_log->event(m_sidText, "logon received");

    const bool resetsSeqNums = msg.hasResetSeqNumFlag() && msg.getResetSeqNumFlag();
    if (!m_state.sentLogon) {
        // The interval is the one the initiator asks for, and the answer confirms it.
        m_state.heartBtIntMs = static_cast<uint64_t>(msg.getHeartBtInt()) * 1000ULL;

        // The answer to a Logon that starts again from 1 starts again from 1 too.
        FFStatus rc = sendLogon(resetsSeqNums || m_cfg.connection.resetOnLogon);
        if (!rc.ok()) [[unlikely]] {
            return rc;
        }
    }
    else if (resetsSeqNums) {
        // Our Logon has already left: only what is received starts again.
        const int64_t senderSeq = m_store->nextSenderSeqNum();
        m_store->reset();
        m_store->setNextSenderSeqNum(senderSeq);
    }

    m_state.receivedLogon = true;
    m_state.status = SessionStatus::LoggedOn;
    m_app.onLogon(m_sid);

    return FF_OK();
}

template<typename Dialect>
FFStatus Session<Dialect>::handleLogoutReceived(const typename Dialect::Logout &msg) noexcept {
    const int64_t seqNum = msg.getRefHeader().getMsgSeqNum();
    m_state.receivedLogout = true;
    m_state.receivedLogoutSeqNum = seqNum;

    // The peer ends the connection on our answer, so what is missing comes first.
    if (!m_state.sentLogout && seqNum > m_store->nextTargetSeqNum() && m_cfg.connection.enableResendRequest) {
        beginClosing(SessionStatus::Closing);
        return requestResend(seqNum);
    }

    return answerLogout();
}

// Answers the Logout received, if it was not itself the answer to ours.
template<typename Dialect>
FFStatus Session<Dialect>::answerLogout() noexcept {
    const bool answersOurs = m_state.sentLogout;
    if (!answersOurs) {
        FFStatus rc = sendLogout(m_logoutReason);
        if (!rc.ok()) [[unlikely]] {
            return rc;
        }
    }

    beginClosing(SessionStatus::Closing);

    if (m_cfg.connection.connectionType == ConnectionType::Initiator) {
        connection().close();
        return onDisconnected();
    }

    // The side that asked for the Logout is the one that ends the connection.
    if (answersOurs) {
        connection().disconnect();
    }

    return FF_OK();
}

template<typename Dialect>
FFStatus Session<Dialect>::handleHeartbeatReceived(const typename Dialect::Heartbeat &msg) noexcept {
    if (m_state.awaitingTestResponse) {
        if (!msg.hasTestReqID()) {
            m_log->event(m_sidText, "heartbeat missing TestReqID while awaiting test response");
            return FF_OK();
        }

        char buf[16];
        const std::size_t n = itoa(m_state.testRequestID, buf);
        std::string_view expectedId(buf, n);
        if (msg.getTestReqID().view() != expectedId) {
            m_log->event(m_sidText, "heartbeat TestReqID mismatch");
            return FF_OK();
        }

        m_state.awaitingTestResponse = false;
        m_log->event(m_sidText, "test request answered");
    }

    return FF_OK();
}

template<typename Dialect>
FFStatus Session<Dialect>::handleTestRequestReceived(const typename Dialect::TestRequest &msg) noexcept {
    m_log->event(m_sidText, "test request received");

    if (m_state.sentLogout || m_state.receivedLogout || m_cfg.connection.ignoreTestRequest) {
        return FF_OK();
    }

    typename Dialect::Heartbeat hb;
    if (msg.hasTestReqID()) {
        hb.setTestReqID(msg.getTestReqID());
    }

    return send(hb);
}

template<typename Dialect>
FFStatus Session<Dialect>::handleResendRequestReceived(const typename Dialect::ResendRequest &msg) noexcept {
    m_log->event(m_sidText, "resend request received");

    const int64_t beginSeqNum = msg.getBeginSeqNo();

    int64_t endSeqNum = msg.getEndSeqNo();
    if (endSeqNum == 0 || endSeqNum >= m_store->nextSenderSeqNum()) { // nothing was sent after the last number
        endSeqNum = m_store->nextSenderSeqNum() - 1;
    }

    std::vector<StoredMessageView> messages;

    FFStatus rc = m_store->getOutgoing(beginSeqNum, endSeqNum, messages);
    if (!rc.ok()) [[unlikely]] {
        return sendSequenceResetGapFill(beginSeqNum, endSeqNum + 1);
    }

    int64_t expectedSeqNum = beginSeqNum;
    int64_t gapFillBegin = 0;

    auto flushGapFill = [&]() noexcept -> FFStatus {
        if (gapFillBegin == 0) {
            return FF_OK();
        }

        FFStatus gapRc = sendSequenceResetGapFill(gapFillBegin, expectedSeqNum);
        gapFillBegin = 0;
        return gapRc;
    };

    for (const auto &stored : messages) {
        while (expectedSeqNum < stored.seqNum) {
            if (gapFillBegin == 0) {
                gapFillBegin = expectedSeqNum;
            }

            ++expectedSeqNum;
        }

        if (stored.admin) {
            if (gapFillBegin == 0) {
                gapFillBegin = stored.seqNum;
            }

            expectedSeqNum = stored.seqNum + 1;
            continue;
        }

        rc = flushGapFill();
        if (!rc.ok()) [[unlikely]] {
            return rc;
        }

        rc = resendApplicationMessage(stored);
        if (!rc.ok()) [[unlikely]] {
            return rc;
        }

        expectedSeqNum = stored.seqNum + 1;
    }

    while (expectedSeqNum <= endSeqNum) {
        if (gapFillBegin == 0) {
            gapFillBegin = expectedSeqNum;
        }

        ++expectedSeqNum;
    }

    return flushGapFill();
}

template<typename Dialect>
FFStatus Session<Dialect>::handleRejectReceived(const typename Dialect::Reject &msg) noexcept {
    m_log->event(m_sidText, "reject received");

    if (msg.hasText()) {
        m_log->event(m_sidText, msg.getText().view());
    }

    return FF_OK();
}

template<typename Dialect>
FFStatus Session<Dialect>::handleBusinessMessageRejectReceived(const typename Dialect::BusinessMessageReject &msg) noexcept {
    m_log->event(m_sidText, "business reject received");

    if (msg.hasRefMsgType()) {
        m_log->event(m_sidText, msg.getRefMsgType().view());
    }

    if (msg.hasText()) {
        m_log->event(m_sidText, msg.getText().view());
    }

    return FF_OK();
}

template<typename Dialect>
FFStatus Session<Dialect>::handleSequenceResetReceived(const typename Dialect::SequenceReset &msg) noexcept {
    m_log->event(m_sidText, "sequence reset received");

    if (!msg.hasNewSeqNo()) [[unlikely]] {
        return FF_FIX_VALIDATION_ERR(MISSING_REQUIRED, session_tags::NewSeqNo);
    }

    const int64_t newSeqNo = msg.getNewSeqNo();
    const int64_t expectedSeqNum = m_store->nextTargetSeqNum();

    const bool gapFill = msg.hasGapFillFlag() && msg.getGapFillFlag();

    if (newSeqNo < expectedSeqNum || (gapFill && newSeqNo == expectedSeqNum)) [[unlikely]] {
        return FF_FIX_VALIDATION_ERR(INVALID_FIELD_VALUE, session_tags::NewSeqNo);
    }

    m_store->setNextTargetSeqNum(newSeqNo);

    m_log->event(m_sidText, "sequence numbers advanced");

    return FF_OK();
}

#ifdef FALCONFIX_ENABLE_TEST_API
template<typename Dialect>
FFStatus Session<Dialect>::validateSessionIdentityForTest(std::string_view beginString,
                                                 std::string_view senderCompID,
                                                 std::string_view targetCompID) noexcept {
    return validateSessionIdentity(beginString, senderCompID, targetCompID);
}

template<typename Dialect>
FFStatus Session<Dialect>::validateSendingTimeForTest(int64_t sendingTimeMs) noexcept {
    return validateSendingTime(sendingTimeMs);
}

template<typename Dialect>
FFStatus Session<Dialect>::sendBusinessRejectForTest(int64_t refSeqNum, std::string_view refMsgType, int32_t reason, std::string_view text) noexcept {
    return sendBusinessReject(refSeqNum, refMsgType, reason, text);
}

template<typename Dialect>
void Session<Dialect>::setScheduleForTest(int64_t start, int64_t end) noexcept {
    m_cfg.schedule.startSeconds = start;
    m_cfg.schedule.endSeconds = end;
    m_cfg.schedule.enabled = true;
}

template<typename Dialect>
void Session<Dialect>::setNextSenderSeqNumForTest(int64_t seqNum) noexcept {
    std::lock_guard<std::recursive_mutex> lock(m_mutex);
    m_store->setNextSenderSeqNum(seqNum);
}

template<typename Dialect>
void Session<Dialect>::setNextTargetSeqNumForTest(int64_t seqNum) noexcept {
    std::lock_guard<std::recursive_mutex> lock(m_mutex);
    m_store->setNextTargetSeqNum(seqNum);
}

template<typename Dialect>
int64_t Session<Dialect>::nextSenderSeqNumForTest() const noexcept { return m_store->nextSenderSeqNum(); }

template<typename Dialect>
int64_t Session<Dialect>::nextTargetSeqNumForTest() const noexcept { return m_store->nextTargetSeqNum(); }

template<typename Dialect>
void Session<Dialect>::setAwaitingTestResponseForTest(bool awaiting, uint64_t testRequestID) noexcept {
    std::lock_guard<std::recursive_mutex> lock(m_mutex);
    m_state.awaitingTestResponse = awaiting;
    m_state.testRequestID = testRequestID;
}

template<typename Dialect>
bool Session<Dialect>::awaitingTestResponseForTest() const noexcept { return m_state.awaitingTestResponse; }

template<typename Dialect>
uint64_t Session<Dialect>::testRequestIDForTest() const noexcept { return m_state.testRequestID; }
#endif

} // namespace falconfix
