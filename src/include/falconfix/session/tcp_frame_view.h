// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

#include <falconfix/session/session_tags.h>
#include <falconfix/utils/error_codes.h>
#include <falconfix/utils/field_codec.h>
#include <falconfix/utils/string_utils.h>
#include <falconfix/utils/utc_timestamp.h>

namespace falconfix {

struct TCPFrameView {
    const char *begin{nullptr};
    const char *end{nullptr}; // set also when a field is wrong, if the message is whole

    std::string_view beginString{};
    std::string_view msgType{};

    std::string_view senderCompID{};
    std::string_view targetCompID{};

    int64_t bodyLength{0};
    int64_t msgSeqNum{0};

    int64_t sendingTime{0}; // YYYYMMDDHHMMSSmmm

    const char *bodyBegin{nullptr};
    const char *bodyEnd{nullptr};

    bool possDup{false};
    bool possResend{false};
    bool gapFill{false};
    bool resetSeqNum{false};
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

// After a length field: goes over the field of raw data it announces, when it is the next one, without looking for the
// separator or for other fields inside it.
[[nodiscard]] inline FFStatus skipDataField(const char *&p, const char *end, int32_t dataTag, const char *lengthBegin, const char *lengthEnd) noexcept {
    const char *begin = p;
    int32_t tag = 0;
    if (!readFrameTag(begin, end, tag).ok() || tag != dataTag) {
        return FF_OK();
    }

    int64_t length = 0;
    const char *dataEnd = nullptr;
    if (!parse_int64(lengthBegin, lengthEnd, length) || !read_data(begin, end, length, p, dataEnd)) [[unlikely]] {
        return FF_FIX_PARSE_ERR(INVALID_FIELD_VALUE, dataTag);
    }
    return FF_OK();
}

// The CheckSum of a message: the sum of its bytes up to the CheckSum field, modulo 256.
[[nodiscard]] inline uint8_t checkSumOf(const char *begin, const char *end) noexcept {
    uint8_t sum = 0;
    for (; begin < end; ++begin) {
        sum = static_cast<uint8_t>(sum + static_cast<uint8_t>(*begin));
    }
    return sum;
}

// Finds the end of a message and reads what the session needs of it. The Dialect says which fields have raw data.
template<typename Dialect>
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

    if (!parse_int64(valueBegin, valueEnd, out.bodyLength) || out.bodyLength <= 0) [[unlikely]] {
        return FF_FIX_PARSE_ERR(INVALID_FIELD_VALUE, session_tags::BodyLength);
    }

    out.bodyBegin = p;
    if (out.bodyLength > end - p) [[unlikely]] {
        return FF_SOCKET_ERR(BUFFER_UNDERFLOW);
    }
    out.bodyEnd = p + out.bodyLength;

    constexpr std::string_view TRAILER_TAG = "10=";
    constexpr std::size_t TRAILER_SIZE = 7; // 10=ddd<SOH>

    const std::string_view rest{out.bodyEnd, static_cast<std::size_t>(end - out.bodyEnd)};
    if (rest.size() < TRAILER_SIZE) [[unlikely]] {
        if (rest.substr(0, TRAILER_TAG.size()) == TRAILER_TAG.substr(0, rest.size())) {
            return FF_SOCKET_ERR(BUFFER_UNDERFLOW);
        }
    }
    else if (rest.starts_with(TRAILER_TAG) && rest[TRAILER_SIZE - 1] == '\x01') [[likely]] {
        out.end = out.bodyEnd + TRAILER_SIZE;

        // A garbled message: nothing in it can be trusted, not even its sequence number.
        const uint32_t sum = checkSumOf(out.begin, out.bodyEnd);
        if (rest[3] != static_cast<char>('0' + sum / 100) ||
            rest[4] != static_cast<char>('0' + sum / 10 % 10) ||
            rest[5] != static_cast<char>('0' + sum % 10)) [[unlikely]] {
            return FF_FIX_PARSE_ERR(INVALID_CHECKSUM, session_tags::CheckSum);
        }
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
            if (!parse_int64(valueBegin, valueEnd, out.msgSeqNum) || out.msgSeqNum <= 0) [[unlikely]] {
                out.msgSeqNum = 0;
                return FF_FIX_PARSE_ERR(INVALID_FIELD_VALUE, session_tags::MsgSeqNum);
            }
            break;

        case session_tags::SendingTime:
            out.sendingTime = parseUtcTimestamp(valueBegin, valueEnd);
            if (out.sendingTime == 0) [[unlikely]] {
                return FF_FIX_PARSE_ERR(INVALID_FIELD_VALUE, session_tags::SendingTime);
            }
            break;

        case session_tags::PossDupFlag:
            out.possDup = valueBegin < valueEnd && *valueBegin == 'Y';
            break;

        case session_tags::PossResend:
            out.possResend = valueBegin < valueEnd && *valueBegin == 'Y';
            break;

        case session_tags::GapFillFlag:
            out.gapFill = valueBegin < valueEnd && *valueBegin == 'Y';
            break;

        case session_tags::ResetSeqNumFlag:
            out.resetSeqNum = valueBegin < valueEnd && *valueBegin == 'Y';
            break;

        default:
            if (const int32_t dataTag = Dialect::dataTagOf(tag); dataTag != 0) [[unlikely]] {
                rc = skipDataField(p, out.bodyEnd, dataTag, valueBegin, valueEnd);
                if (!rc.ok()) [[unlikely]] return rc;
            }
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
