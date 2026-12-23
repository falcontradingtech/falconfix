// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <falconfix/app/fix_application.h>
#include <falconfix/session/tcp_frame_view.h>
#include <falconfix/utils/error_codes.h>

// What the generated switch over the message types (engine/inbound_dispatch.h) calls for each one.
namespace falconfix {

template<typename SessionT, typename Msg>
inline FFStatus parseAndNotify(const SessionT &session,
                               Msg &msg,
                               FIXApplication &app,
                               const SessionID &sid,
                               const TCPFrameView &frame) noexcept {
    const char *p = frame.begin;
    FFStatus rc = msg.setString(p, frame.end);
    if (!rc.ok()) [[unlikely]] return rc;

    if (session.validatesRequiredFields()) {
        // The frame has the other required fields of the header.
        if (!msg.getRefHeader().checkRequired()) [[unlikely]] {
            return FF_FIX_VALIDATION_ERR(MISSING_REQUIRED, session_tags::SendingTime);
        }
        if (!msg.checkRequired()) [[unlikely]] {
            return FF_FIX_VALIDATION_ERR(MISSING_REQUIRED, 0);
        }
    }

    FIXMessageRef ref{
        .ptr = &msg,
        .msgType = Msg::MSGTYPE,
        .protocol = Msg::PROTOCOL,
        .possDup = frame.possDup,
        .possResend = frame.possResend
    };

    if constexpr (Msg::IS_ADMIN) {
        return app.fromAdmin(ref, sid);
    }
    else {
        return app.fromApp(ref, sid);
    }
}

template<typename Msg, typename SessionT>
inline FFStatus dispatchTyped(const SessionT &session,
                              FIXApplication &app,
                              const SessionID &sid,
                              const TCPFrameView &frame) noexcept {
    Msg msg;
    return parseAndNotify(session, msg, app, sid, frame);
}

// A message of the session: the application sees it first, then the session handles it.
template<typename SessionT, typename Msg>
inline FFStatus dispatchTypedSession(SessionT &session,
                                     FFStatus (SessionT::*handler)(const Msg &) noexcept,
                                     FIXApplication &app,
                                     const SessionID &sid,
                                     const TCPFrameView &frame) noexcept {
    Msg msg;
    FFStatus rc = parseAndNotify(session, msg, app, sid, frame);
    if (!rc.ok()) [[unlikely]] return rc;

    return (session.*handler)(msg);
}

} // namespace falconfix
