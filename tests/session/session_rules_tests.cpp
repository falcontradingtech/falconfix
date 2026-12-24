// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <vector>

#include <falconfix/session/session_rules.h>

namespace {

using falconfix::RejectReason;
namespace parse = falconfix::errors::code::fix::parse;
namespace validation = falconfix::errors::code::fix::validation;

struct ReasonOfCode {
    falconfix::errors::Code code;
    RejectReason reason;
};

// SessionRejectReason (373) of the FIX standard for each failure the session answers with a Reject.
const std::vector<ReasonOfCode> REASONS = {
    {parse::UNKNOWN_FIELD_ID, RejectReason::InvalidTagNumber},
    {validation::MISSING_REQUIRED, RejectReason::RequiredTagMissing},
    {parse::UNEXPECTED_FIELD, RejectReason::TagNotDefinedForMessage},
    {validation::INVALID_FIELD_VALUE, RejectReason::ValueIncorrect},
    {validation::VALUE_TOO_LONG, RejectReason::ValueIncorrect},
    {parse::OUT_OF_RANGE, RejectReason::ValueIncorrect},
    {parse::VALUE_TOO_LONG, RejectReason::ValueIncorrect},
    {parse::INVALID_FIELD_VALUE, RejectReason::IncorrectDataFormat},
    {parse::MALFORMED_TAG, RejectReason::IncorrectDataFormat},
    {parse::MISSING_EQUALS, RejectReason::IncorrectDataFormat},
    {parse::MISSING_SOH, RejectReason::IncorrectDataFormat},
    {parse::DECODE_FAILED, RejectReason::IncorrectDataFormat},
    {parse::INVALID_LENGTH, RejectReason::IncorrectDataFormat},
    {parse::INVALID_MESSAGE_TYPE, RejectReason::InvalidMsgType},
    {parse::DUPLICATE_TAG, RejectReason::TagAppearsMoreThanOnce},
    {validation::REQUIRED_GROUP_EMPTY, RejectReason::IncorrectGroupCount},
    {validation::GROUP_COUNT_MISMATCH, RejectReason::IncorrectGroupCount},
    {validation::COMPONENT_VALIDATION_FAILED, RejectReason::IncorrectGroupCount},
    {falconfix::errors::code::system::UNKNOWN, RejectReason::Other},
};

} // namespace

TEST(SessionRulesTests, EachFailureHasItsRejectReason) {
    for (const ReasonOfCode &expected : REASONS) {
        const FFStatus status{.code = expected.code};
        EXPECT_EQ(falconfix::toRejectReason(status), expected.reason) << falconfix::errors::code_name(expected.code);
    }
}

TEST(SessionRulesTests, AVersionDefinesTheReasonsUpToItsLastOne) {
    using falconfix::definesRejectReason;
    constexpr auto fix42 = falconfix::sessionRulesOf(falconfix::ProtocolVersion::FIX42);
    constexpr auto fix43 = falconfix::sessionRulesOf(falconfix::ProtocolVersion::FIX43);
    constexpr auto fix44 = falconfix::sessionRulesOf(falconfix::ProtocolVersion::FIX44);

    EXPECT_TRUE(definesRejectReason(fix42, RejectReason::InvalidMsgType));
    EXPECT_FALSE(definesRejectReason(fix42, RejectReason::TagAppearsMoreThanOnce));
    EXPECT_TRUE(definesRejectReason(fix43, RejectReason::DelimiterInValue));
    EXPECT_FALSE(definesRejectReason(fix43, RejectReason::Other));
    EXPECT_TRUE(definesRejectReason(fix44, RejectReason::Other));
}
