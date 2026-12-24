// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <cstdint>

#include <falconfix/app/fix_message_ref.h>
#include <falconfix/utils/error_codes.h>

namespace falconfix {

// SessionRejectReason (373), with the values that go on the wire.
enum class RejectReason : int32_t {
    InvalidTagNumber = 0,
    RequiredTagMissing = 1,
    TagNotDefinedForMessage = 2,
    UndefinedTag = 3,
    TagWithoutValue = 4,
    ValueIncorrect = 5,
    IncorrectDataFormat = 6,
    DecryptionProblem = 7,
    SignatureProblem = 8,
    CompIDProblem = 9,
    SendingTimeAccuracy = 10,
    InvalidMsgType = 11,
    XmlValidationError = 12,
    TagAppearsMoreThanOnce = 13,
    TagOutOfOrder = 14,
    GroupFieldsOutOfOrder = 15,
    IncorrectGroupCount = 16,
    DelimiterInValue = 17,
    Other = 99
};

// What changes in the session from one FIX version to another. The session is one, written by hand; a version that
// behaves differently gets a column here, never a copy of the session.
struct SessionRules {
    ProtocolVersion version{ProtocolVersion::Unknown};
    RejectReason lastRejectReason{RejectReason::InvalidMsgType}; // the last value of 373 the version defines
};

inline constexpr SessionRules kSessionRules[] = {
    {ProtocolVersion::FIX42, RejectReason::InvalidMsgType},
    {ProtocolVersion::FIX43, RejectReason::DelimiterInValue},
    {ProtocolVersion::FIX44, RejectReason::Other},
};

// The rules of a version; a version without a row does not compile.
[[nodiscard]] consteval SessionRules sessionRulesOf(ProtocolVersion version) {
    for (const SessionRules &rules : kSessionRules) {
        if (rules.version == version) {
            return rules;
        }
    }
    throw "no session rules for this FIX version: add its row to kSessionRules";
}

// Whether the version defines the reason. One it does not is left out of the Reject: 373 is optional, and the text
// carries the error.
[[nodiscard]] constexpr bool definesRejectReason(const SessionRules &rules, RejectReason reason) noexcept {
    return static_cast<int32_t>(reason) <= static_cast<int32_t>(rules.lastRejectReason);
}

[[nodiscard]] inline RejectReason toRejectReason(const FFStatus &rc) noexcept {
    namespace code = falconfix::errors::code;

    switch (rc.code) {
    case code::fix::parse::UNKNOWN_FIELD_ID:
        return RejectReason::InvalidTagNumber;

    case code::fix::validation::INVALID_FIELD_VALUE:
    case code::fix::validation::VALUE_TOO_LONG:
    case code::fix::parse::OUT_OF_RANGE:
    case code::fix::parse::VALUE_TOO_LONG:
        return RejectReason::ValueIncorrect;

    case code::fix::parse::UNEXPECTED_FIELD:
        return RejectReason::TagNotDefinedForMessage;

    case code::fix::parse::DUPLICATE_TAG:
        return RejectReason::TagAppearsMoreThanOnce;

    case code::fix::parse::INVALID_FIELD_VALUE: // a text that the type of the field does not accept
    case code::fix::parse::MALFORMED_TAG:
    case code::fix::parse::MISSING_EQUALS:
    case code::fix::parse::MISSING_SOH:
    case code::fix::parse::DECODE_FAILED:
    case code::fix::parse::INVALID_LENGTH:
        return RejectReason::IncorrectDataFormat;

    case code::fix::parse::INVALID_MESSAGE_TYPE:
        return RejectReason::InvalidMsgType;

    case code::fix::validation::MISSING_REQUIRED:
        return RejectReason::RequiredTagMissing;

    case code::fix::validation::REQUIRED_GROUP_EMPTY:
    case code::fix::validation::GROUP_COUNT_MISMATCH:
    case code::fix::validation::COMPONENT_VALIDATION_FAILED:
        return RejectReason::IncorrectGroupCount;

    default:
        return RejectReason::Other;
    }
}

} // namespace falconfix
