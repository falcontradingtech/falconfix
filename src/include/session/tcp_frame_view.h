// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <system_error>

#include <session/session_tags.h>
#include <utils/error_codes.h>
#include <utils/string_utils.h>

namespace falconfix {

struct TCPFrameView {
    const char *begin{nullptr};
    const char *end{nullptr};

    std::string_view beginString{};
    std::string_view msgType{};

    std::string_view senderCompID{};
    std::string_view targetCompID{};

    int32_t bodyLength{0};
    int64_t msgSeqNum{0};

    int64_t sendingTimeMs{0};

    const char *bodyBegin{nullptr};
    const char *bodyEnd{nullptr};

    bool possDup{false};
    bool possResend{false};
};

[[nodiscard]] inline bool isIncompleteTCPFrame(const FFStatus &rc) noexcept {
    return rc.domain == errors::Domain::socket &&
           rc.code == errors::code::socket::BUFFER_UNDERFLOW;
}

inline FFStatus readFrameTag(const char *&p, const char *end, int32_t &tag) noexcept {
    tag = 0;

    if (p >= end) [[unlikely]] {
        return FF_FIX_PARSE_ERR(INVALID_LENGTH, 0);
    }

    while (p < end && *p != '=') {
        const unsigned d = static_cast<unsigned>(*p - '0');
        if (d > 9) [[unlikely]] {
            return FF_FIX_PARSE_ERR(MALFORMED_TAG, 0);
        }

        tag = tag * 10 + static_cast<int32_t>(d);
        ++p;
    }

    if (p >= end || *p != '=') [[unlikely]] {
        return FF_FIX_PARSE_ERR(MISSING_EQUALS, tag);
    }

    ++p;
    return FF_OK();
}

inline FFStatus readFrameValue(const char *&p, const char *end, const char *&begin, const char *&valueEnd, int32_t tag) noexcept {
    begin = p;

    while (p < end && *p != '\x01') ++p;

    if (p >= end) [[unlikely]] {
        return FF_FIX_PARSE_ERR(MISSING_SOH, tag);
    }

    valueEnd = p;
    ++p;

    return FF_OK();
}

[[nodiscard]] inline int64_t parseSendingTime(const char *begin, const char *end) noexcept {
    int64_t value = 0;
    return std::from_chars(begin, end, value).ec == std::errc() ? value : 0;
}

inline FFStatus parseTCPFrame(const char *data,
                              std::size_t size,
                              TCPFrameView &out) noexcept {
    out = {};

    if (!data) [[unlikely]] {
        return FF_FIX_PARSE_ERR(INVALID_LENGTH, 0);
    }

    if (size < 20) [[unlikely]] {
        return FF_SOCKET_ERR(BUFFER_UNDERFLOW);
    }

    const char *p = data;
    const char *end = data + size;

    out.begin = data;

    int32_t tag = 0;
    const char *valueBegin = nullptr;
    const char *valueEnd = nullptr;

    FFStatus rc = readFrameTag(p, end, tag);
    if (!rc.ok()) [[unlikely]] {
        return rc.code == errors::code::fix::parse::MALFORMED_TAG ? rc : FF_SOCKET_ERR(BUFFER_UNDERFLOW);
    }

    if (tag != session_tags::BeginString) [[unlikely]] {
        return FF_FIX_VALIDATION_ERR(MISSING_REQUIRED, session_tags::BeginString);
    }

    rc = readFrameValue(p, end, valueBegin, valueEnd, tag);
    if (!rc.ok()) [[unlikely]] return FF_SOCKET_ERR(BUFFER_UNDERFLOW);

    out.beginString = {valueBegin, static_cast<std::size_t>(valueEnd - valueBegin)};

    rc = readFrameTag(p, end, tag);
    if (!rc.ok()) [[unlikely]] {
        return rc.code == errors::code::fix::parse::MALFORMED_TAG ? rc : FF_SOCKET_ERR(BUFFER_UNDERFLOW);
    }

    if (tag != session_tags::BodyLength) [[unlikely]] {
        return FF_FIX_VALIDATION_ERR(MISSING_REQUIRED, session_tags::BodyLength);
    }

    rc = readFrameValue(p, end, valueBegin, valueEnd, tag);
    if (!rc.ok()) [[unlikely]] return FF_SOCKET_ERR(BUFFER_UNDERFLOW);

    out.bodyLength = atoi(valueBegin, valueEnd);
    if (out.bodyLength <= 0) [[unlikely]] {
        return FF_FIX_PARSE_ERR(INVALID_FIELD_VALUE, session_tags::BodyLength);
    }

    out.bodyBegin = p;
    out.bodyEnd = p + out.bodyLength;

    if (out.bodyEnd > end) [[unlikely]] {
        return FF_SOCKET_ERR(BUFFER_UNDERFLOW);
    }

    rc = readFrameTag(p, out.bodyEnd, tag);
    if (!rc.ok()) [[unlikely]] return rc;

    if (tag != session_tags::MsgType) [[unlikely]] {
        return FF_FIX_VALIDATION_ERR(MISSING_REQUIRED, session_tags::MsgType);
    }

    rc = readFrameValue(p, out.bodyEnd, valueBegin, valueEnd, tag);
    if (!rc.ok()) [[unlikely]] return rc;

    out.msgType = {valueBegin, static_cast<std::size_t>(valueEnd - valueBegin)};

    while (p < out.bodyEnd) {
        rc = readFrameTag(p, out.bodyEnd, tag);
        if (!rc.ok()) [[unlikely]] return rc;

        rc = readFrameValue(p, out.bodyEnd, valueBegin, valueEnd, tag);
        if (!rc.ok()) [[unlikely]] return rc;

        switch (tag) {
        case session_tags::SenderCompID:
            out.senderCompID = {valueBegin, static_cast<std::size_t>(valueEnd - valueBegin)};
            break;

        case session_tags::TargetCompID:
            out.targetCompID = {valueBegin, static_cast<std::size_t>(valueEnd - valueBegin)};
            break;

        case session_tags::MsgSeqNum:
            out.msgSeqNum = atoi(valueBegin, valueEnd);
            break;

        case session_tags::SendingTime:
            out.sendingTimeMs = parseSendingTime(valueBegin, valueEnd);
            if (out.sendingTimeMs <= 0) [[unlikely]] {
                return FF_FIX_PARSE_ERR(DECODE_FAILED, session_tags::SendingTime);
            }
            break;

        case session_tags::PossDupFlag:
            out.possDup = valueBegin < valueEnd && *valueBegin == 'Y';
            break;

        case session_tags::PossResend:
            out.possResend = valueBegin < valueEnd && *valueBegin == 'Y';
            break;

        default:
            break;
        }
    }

    if (out.senderCompID.empty()) [[unlikely]] {
        return FF_FIX_VALIDATION_ERR(MISSING_REQUIRED, session_tags::SenderCompID);
    }

    if (out.targetCompID.empty()) [[unlikely]] {
        return FF_FIX_VALIDATION_ERR(MISSING_REQUIRED, session_tags::TargetCompID);
    }

    if (out.msgSeqNum <= 0) [[unlikely]] {
        return FF_FIX_VALIDATION_ERR(MISSING_REQUIRED, session_tags::MsgSeqNum);
    }

    p = out.bodyEnd;

    rc = readFrameTag(p, end, tag);
    if (!rc.ok()) [[unlikely]] {
        return rc.code == errors::code::fix::parse::MALFORMED_TAG ? rc : FF_SOCKET_ERR(BUFFER_UNDERFLOW);
    }

    if (tag != session_tags::CheckSum) [[unlikely]] {
        return FF_FIX_PARSE_ERR(INVALID_CHECKSUM, session_tags::CheckSum);
    }

    rc = readFrameValue(p, end, valueBegin, valueEnd, tag);
    if (!rc.ok()) [[unlikely]] return FF_SOCKET_ERR(BUFFER_UNDERFLOW);

    if ((valueEnd - valueBegin) != 3) [[unlikely]] {
        return FF_FIX_PARSE_ERR(INVALID_CHECKSUM, session_tags::CheckSum);
    }

    out.end = p;
    return FF_OK();
}

} // namespace falconfix
