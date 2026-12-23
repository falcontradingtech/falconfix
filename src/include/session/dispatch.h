// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <app/fix_application.h>
#include <session/tcp_frame_view.h>
#include <utils/error_codes.h>

// What the generated switch over the message types (engine/inbound_dispatch.h) calls for each one.
namespace falconfix {

template<typename Msg>
inline FFStatus parseAndNotify(Msg &msg,
                               FIXApplication &app,
                               const SessionID &sid,
                               const TCPFrameView &frame) noexcept {
    const char *p = frame.begin;
    FFStatus rc = msg.setString(p, frame.end);
    if (!rc.ok()) [[unlikely]] return rc;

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

template<typename Msg>
inline FFStatus dispatchTyped(FIXApplication &app, const SessionID &sid, const TCPFrameView &frame) noexcept {
    Msg msg;
    return parseAndNotify(msg, app, sid, frame);
}

// A message of the session: the application sees it first, then the session handles it.
template<typename SessionT, typename Msg>
inline FFStatus dispatchTypedSession(SessionT &session,
                                     FFStatus (SessionT::*handler)(const Msg &) noexcept,
                                     FIXApplication &app,
                                     const SessionID &sid,
                                     const TCPFrameView &frame) noexcept {
    Msg msg;
    FFStatus rc = parseAndNotify(msg, app, sid, frame);
    if (!rc.ok()) [[unlikely]] return rc;

    return (session.*handler)(msg);
}

} // namespace falconfix
