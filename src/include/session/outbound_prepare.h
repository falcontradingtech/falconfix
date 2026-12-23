// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <cstdint>

#include <session/session_id.h>
#include <utils/error_codes.h>

namespace falconfix {

// Fills the session's part of the header, keeping the MsgSeqNum already set in the message.
template<typename Dialect, typename Msg>
inline FFStatus prepareOutboundWithoutSeqOverride(Msg &msg, const SessionID &sid) noexcept {
    auto &header = msg.getRefHeader();

    header.setBeginString(sid.beginString());
    header.setSenderCompID(sid.senderCompID());
    header.setTargetCompID(sid.targetCompID());
    header.setSendingTime(Dialect::now());

    return FF_OK();
}

template<typename Dialect, typename Msg>
inline FFStatus prepareOutbound(Msg &msg, int64_t seqNum, const SessionID &sid) noexcept {
    msg.getRefHeader().setMsgSeqNum(seqNum);
    return prepareOutboundWithoutSeqOverride<Dialect>(msg, sid);
}

} // namespace falconfix
