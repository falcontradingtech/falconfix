// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
// Auto-generated enum helper tests. Do not edit by hand.
// Header: FIX4.3/core/enums.h

#include <gtest/gtest.h>

#include <cstring>

#include <FIX4.3/core/enums.h>
#include <FIX4.3/samples/fix_messages.h>

using namespace fix43::enums;

TEST(FIX4_3_EnumsTest, RoundTrips_AdvTransType) {
    const AdvTransType values[] = {
        AdvTransType::NEW,
        AdvTransType::CANCEL,
        AdvTransType::REPLACE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        AdvTransType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_AdvTransType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    AdvTransType out{};
    EXPECT_FALSE(parse_AdvTransType(nullptr, out));
    EXPECT_FALSE(parse_AdvTransType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<AdvTransType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_SecurityIDSource) {
    const SecurityIDSource values[] = {
        SecurityIDSource::SICOVAM,
        SecurityIDSource::SEDOL,
        SecurityIDSource::CUSIP,
        SecurityIDSource::QUIK,
        SecurityIDSource::BELGIAN,
        SecurityIDSource::VALOREN,
        SecurityIDSource::DUTCH,
        SecurityIDSource::WERTPAPIER,
        SecurityIDSource::BLOOMBERG_SYMBOL,
        SecurityIDSource::CONSOLIDATED_TAPE_ASSOCIATION,
        SecurityIDSource::EXCHANGE_SYMBOL,
        SecurityIDSource::ISO_COUNTRY_CODE,
        SecurityIDSource::ISO_CURRENCY_CODE,
        SecurityIDSource::RIC_CODE,
        SecurityIDSource::ISIN_NUMBER,
        SecurityIDSource::COMMON,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        SecurityIDSource out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_SecurityIDSource(s, out));
            EXPECT_EQ(out, v);
        }
    }
    SecurityIDSource out{};
    EXPECT_FALSE(parse_SecurityIDSource(nullptr, out));
    EXPECT_FALSE(parse_SecurityIDSource("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<SecurityIDSource>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_IOIQty) {
    const IOIQty values[] = {
        IOIQty::LARGE,
        IOIQty::MEDIUM,
        IOIQty::SMALL,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        IOIQty out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_IOIQty(s, out));
            EXPECT_EQ(out, v);
        }
    }
    IOIQty out{};
    EXPECT_FALSE(parse_IOIQty(nullptr, out));
    EXPECT_FALSE(parse_IOIQty("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<IOIQty>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_MsgType) {
    const MsgType values[] = {
        MsgType::HEARTBEAT,
        MsgType::TEST_REQUEST,
        MsgType::RESEND_REQUEST,
        MsgType::REJECT,
        MsgType::SEQUENCE_RESET,
        MsgType::LOGOUT,
        MsgType::IOI,
        MsgType::ADVERTISEMENT,
        MsgType::EXECUTION_REPORT,
        MsgType::ORDER_CANCEL_REJECT,
        MsgType::QUOTE_STATUS_REQUEST,
        MsgType::LOGON,
        MsgType::DERIVATIVE_SECURITY_LIST,
        MsgType::NEW_ORDER_MULTILEG,
        MsgType::MULTILEG_ORDER_CANCEL_REPLACE,
        MsgType::TRADE_CAPTURE_REPORT_REQUEST,
        MsgType::TRADE_CAPTURE_REPORT,
        MsgType::ORDER_MASS_STATUS_REQUEST,
        MsgType::QUOTE_REQUEST_REJECT,
        MsgType::RFQ_REQUEST,
        MsgType::QUOTE_STATUS_REPORT,
        MsgType::MASS_QUOTE_ACKNOWLEDGEMENT,
        MsgType::NEWS,
        MsgType::SECURITY_DEFINITION_REQUEST,
        MsgType::EMAIL,
        MsgType::SECURITY_DEFINITION,
        MsgType::NEW_ORDER_SINGLE,
        MsgType::SECURITY_STATUS_REQUEST,
        MsgType::NEW_ORDER_LIST,
        MsgType::SECURITY_STATUS,
        MsgType::ORDER_CANCEL_REQUEST,
        MsgType::ORDER_CANCEL_REPLACE_REQUEST,
        MsgType::TRADING_SESSION_STATUS_REQUEST,
        MsgType::TRADING_SESSION_STATUS,
        MsgType::ORDER_STATUS_REQUEST,
        MsgType::MASS_QUOTE,
        MsgType::BUSINESS_MESSAGE_REJECT,
        MsgType::ALLOCATION_INSTRUCTION,
        MsgType::LIST_CANCEL_REQUEST,
        MsgType::BID_REQUEST,
        MsgType::BID_RESPONSE,
        MsgType::LIST_EXECUTE,
        MsgType::LIST_STRIKE_PRICE,
        MsgType::LIST_STATUS_REQUEST,
        MsgType::LIST_STATUS,
        MsgType::XML_NON_FIX,
        MsgType::REGISTRATION_INSTRUCTIONS,
        MsgType::ALLOCATION_INSTRUCTION_ACK,
        MsgType::REGISTRATION_INSTRUCTIONS_RESPONSE,
        MsgType::ORDER_MASS_CANCEL_REQUEST,
        MsgType::DONT_KNOW_TRADE,
        MsgType::ORDER_MASS_CANCEL_REPORT,
        MsgType::QUOTE_REQUEST,
        MsgType::NEW_ORDER_CROSS,
        MsgType::QUOTE,
        MsgType::CROSS_ORDER_CANCEL_REPLACE_REQUEST,
        MsgType::SETTLEMENT_INSTRUCTIONS,
        MsgType::CROSS_ORDER_CANCEL_REQUEST,
        MsgType::SECURITY_TYPE_REQUEST,
        MsgType::MARKET_DATA_REQUEST,
        MsgType::SECURITY_TYPES,
        MsgType::MARKET_DATA_SNAPSHOT_FULL_REFRESH,
        MsgType::SECURITY_LIST_REQUEST,
        MsgType::MARKET_DATA_INCREMENTAL_REFRESH,
        MsgType::SECURITY_LIST,
        MsgType::MARKET_DATA_REQUEST_REJECT,
        MsgType::DERIVATIVE_SECURITY_LIST_REQUEST,
        MsgType::QUOTE_CANCEL,
        MsgType::UNKNOWN,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        MsgType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_MsgType(s, s + std::strlen(s), out));
            EXPECT_EQ(out, v);
        }
    }
    MsgType out{};
    EXPECT_FALSE(parse_MsgType(nullptr, nullptr, out));
    const char bad[] = "~~~~~~~~~";
    for (std::size_t n = 1; n < sizeof(bad); ++n) {
        EXPECT_FALSE(parse_MsgType(bad, bad + n, out));
    }
    EXPECT_STREQ(to_cstr(static_cast<MsgType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_AllocStatus) {
    const AllocStatus values[] = {
        AllocStatus::BLOCK_LEVEL_REJECT,
        AllocStatus::ACCOUNT_LEVEL_REJECT,
        AllocStatus::RECEIVED,
        AllocStatus::ACCEPTED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        AllocStatus out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_AllocStatus(s, out));
            EXPECT_EQ(out, v);
        }
    }
    AllocStatus out{};
    EXPECT_FALSE(parse_AllocStatus(nullptr, out));
    EXPECT_FALSE(parse_AllocStatus("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<AllocStatus>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_AllocRejCode) {
    const AllocRejCode values[] = {
        AllocRejCode::UNKNOWN_ACCOUNT,
        AllocRejCode::UNKNOWN_LIST_ID,
        AllocRejCode::UNKNOWN_EXECUTING_BROKER_MNEMONIC,
        AllocRejCode::UNKNOWN_ORDER_ID,
        AllocRejCode::OTHER_SEE_TEXT,
        AllocRejCode::COMMISSION_DIFFERENCE,
        AllocRejCode::INCORRECT_QUANTITY,
        AllocRejCode::INCORRECT_AVERAGEG_PRICE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        AllocRejCode out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_AllocRejCode(s, out));
            EXPECT_EQ(out, v);
        }
    }
    AllocRejCode out{};
    EXPECT_FALSE(parse_AllocRejCode(nullptr, out));
    EXPECT_FALSE(parse_AllocRejCode("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<AllocRejCode>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_EncryptMethod) {
    const EncryptMethod values[] = {
        EncryptMethod::DES,
        EncryptMethod::PEM,
        EncryptMethod::PGPDESMD5,
        EncryptMethod::PKCSDES,
        EncryptMethod::NONE,
        EncryptMethod::PKCS,
        EncryptMethod::PGPDES,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        EncryptMethod out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_EncryptMethod(s, out));
            EXPECT_EQ(out, v);
        }
    }
    EncryptMethod out{};
    EXPECT_FALSE(parse_EncryptMethod(nullptr, out));
    EXPECT_FALSE(parse_EncryptMethod("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<EncryptMethod>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_CxlRejReason) {
    const CxlRejReason values[] = {
        CxlRejReason::UNKNOWN_ORDER,
        CxlRejReason::TOO_LATE_TO_CANCEL,
        CxlRejReason::DUPLICATE_CL_ORD_ID,
        CxlRejReason::ORIG_ORD_MOD_TIME,
        CxlRejReason::UNABLE_TO_PROCESS_ORDER_MASS_CANCEL_REQUEST,
        CxlRejReason::ORDER_ALREADY_IN_PENDING_STATUS,
        CxlRejReason::BROKER_CREDIT,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        CxlRejReason out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_CxlRejReason(s, out));
            EXPECT_EQ(out, v);
        }
    }
    CxlRejReason out{};
    EXPECT_FALSE(parse_CxlRejReason(nullptr, out));
    EXPECT_FALSE(parse_CxlRejReason("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<CxlRejReason>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_OrdRejReason) {
    const OrdRejReason values[] = {
        OrdRejReason::EXCHANGE_CLOSED,
        OrdRejReason::UNKNOWN_SYMBOL,
        OrdRejReason::ORDER_EXCEEDS_LIMIT,
        OrdRejReason::TOO_LATE_TO_ENTER,
        OrdRejReason::UNKNOWN_ORDER,
        OrdRejReason::DUPLICATE_OF_A_VERBALLY_COMMUNICATED_ORDER,
        OrdRejReason::TRADE_ALONG_REQUIRED,
        OrdRejReason::INVALID_INVESTOR_ID,
        OrdRejReason::DUPLICATE_ORDER,
        OrdRejReason::UNSUPPORTED_ORDER_CHARACTERISTIC,
        OrdRejReason::SURVEILLENCE_OPTION,
        OrdRejReason::BROKER_CREDIT,
        OrdRejReason::STALE_ORDER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        OrdRejReason out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_OrdRejReason(s, out));
            EXPECT_EQ(out, v);
        }
    }
    OrdRejReason out{};
    EXPECT_FALSE(parse_OrdRejReason(nullptr, out));
    EXPECT_FALSE(parse_OrdRejReason("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<OrdRejReason>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_SecurityType) {
    const SecurityType values[] = {
        SecurityType::COMMERCIAL_PAPER,
        SecurityType::VARIABLE_RATE_DEMAND_NOTE,
        SecurityType::PLAZOS_FIJOS,
        SecurityType::PROMISSORY_NOTE,
        SecurityType::OVERNIGHT,
        SecurityType::MEDIUM_TERM_NOTES,
        SecurityType::TAX_EXEMPT_COMMERCIAL_PAPER,
        SecurityType::AMENDED,
        SecurityType::BRIDGE_LOAN,
        SecurityType::LETTER_OF_CREDIT,
        SecurityType::SWING_LINE_FACILITY,
        SecurityType::DEBTOR_IN_POSSESSION,
        SecurityType::DEFAULTED,
        SecurityType::WITHDRAWN,
        SecurityType::LIQUIDITY_NOTE,
        SecurityType::MATURED,
        SecurityType::DEPOSIT_NOTES,
        SecurityType::RETIRED,
        SecurityType::BANKERS_ACCEPTANCE,
        SecurityType::BANK_NOTES,
        SecurityType::BILL_OF_EXCHANGES,
        SecurityType::CERTIFICATE_OF_DEPOSIT,
        SecurityType::CALL_LOANS,
        SecurityType::REPLACED,
        SecurityType::MANDATORY_TENDER,
        SecurityType::REVOLVER,
        SecurityType::MORTGAGE_PRIVATE_PLACEMENT,
        SecurityType::SHORT_TERM_LOAN_NOTE,
        SecurityType::MISCELLANEOUS_PASS_THROUGH,
        SecurityType::TO_BE_ANNOUNCED,
        SecurityType::OTHER_ANTICIPATION_NOTES,
        SecurityType::MORTGAGE_INTEREST_ONLY,
        SecurityType::CERTIFICATE_OF_PARTICIPATION,
        SecurityType::MORTGAGE_BACKED_SECURITIES,
        SecurityType::REVENUE_BONDS,
        SecurityType::SPECIAL_ASSESSMENT,
        SecurityType::SPECIAL_OBLIGATION,
        SecurityType::SPECIAL_TAX,
        SecurityType::TAX_ANTICIPATION_NOTE,
        SecurityType::TAX_ALLOCATION,
        SecurityType::CERTIFICATE_OF_OBLIGATION,
        SecurityType::TIME_DEPOSIT,
        SecurityType::GENERAL_OBLIGATION_BONDS,
        SecurityType::WILDCARD,
        SecurityType::WARRANT,
        SecurityType::MUTUAL_FUND,
        SecurityType::MULTILEG_INSTRUMENT,
        SecurityType::TAX_REVENUE_ANTICIPATION_NOTE,
        SecurityType::MORTGAGE_PRINCIPAL_ONLY,
        SecurityType::REPURCHASE_AGREEMENT,
        SecurityType::NO_SECURITY_TYPE,
        SecurityType::EXTENDED_COMM_NOTE,
        SecurityType::AGENCY_POOLS,
        SecurityType::ASSET_BACKED_SECURITIES,
        SecurityType::CORP,
        SecurityType::COLLATERALIZED_MORTGAGE_OBLIGATION,
        SecurityType::IOETTE_MORTGAGE,
        SecurityType::REVERSE_REPURCHASE_AGREEMENT,
        SecurityType::FOREIGN_EXCHANGE_CONTRACT,
        SecurityType::REVENUE_ANTICIPATION_NOTE,
        SecurityType::REVOLVER_LOAN,
        SecurityType::FEDERAL_AGENCY_COUPON,
        SecurityType::FEDERAL_AGENCY_DISCOUNT_NOTE,
        SecurityType::PRIVATE_EXPORT_FUNDING,
        SecurityType::CORPORATE_BOND,
        SecurityType::CORPORATE_PRIVATE_PLACEMENT,
        SecurityType::CONVERTIBLE_BOND,
        SecurityType::DUAL_CURRENCY,
        SecurityType::INDEXED_LINKED,
        SecurityType::YANKEE_CORPORATE_BOND,
        SecurityType::COMMON_STOCK,
        SecurityType::PREFERRED_STOCK,
        SecurityType::BRADY_BOND,
        SecurityType::US_TREASURY_BOND,
        SecurityType::INTEREST_STRIP_FROM_ANY_BOND_OR_NOTE,
        SecurityType::TREASURY_INFLATION_PROTECTED_SECURITIES,
        SecurityType::PRINCIPAL_STRIP_OF_A_CALLABLE_BOND_OR_NOTE,
        SecurityType::PRINCIPAL_STRIP_FROM_A_NON_CALLABLE_BOND_OR_NOTE,
        SecurityType::US_TREASURY_NOTE_OLD,
        SecurityType::US_TREASURY_BILL_OLD,
        SecurityType::TERM_LOAN,
        SecurityType::STRUCTURED_NOTES,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        SecurityType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_SecurityType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    SecurityType out{};
    EXPECT_FALSE(parse_SecurityType(nullptr, out));
    EXPECT_FALSE(parse_SecurityType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<SecurityType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_StandInstDbType) {
    const StandInstDbType values[] = {
        StandInstDbType::OTHER,
        StandInstDbType::DTCSID,
        StandInstDbType::A_GLOBAL_CUSTODIAN,
        StandInstDbType::THOMSON_ALERT,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        StandInstDbType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_StandInstDbType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    StandInstDbType out{};
    EXPECT_FALSE(parse_StandInstDbType(nullptr, out));
    EXPECT_FALSE(parse_StandInstDbType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<StandInstDbType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_SettlDeliveryType) {
    const SettlDeliveryType values[] = {
        SettlDeliveryType::FREE,
        SettlDeliveryType::VERSUS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        SettlDeliveryType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_SettlDeliveryType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    SettlDeliveryType out{};
    EXPECT_FALSE(parse_SettlDeliveryType(nullptr, out));
    EXPECT_FALSE(parse_SettlDeliveryType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<SettlDeliveryType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_AllocLinkType) {
    const AllocLinkType values[] = {
        AllocLinkType::FX_NETTING,
        AllocLinkType::FX_SWAP,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        AllocLinkType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_AllocLinkType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    AllocLinkType out{};
    EXPECT_FALSE(parse_AllocLinkType(nullptr, out));
    EXPECT_FALSE(parse_AllocLinkType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<AllocLinkType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_CoveredOrUncovered) {
    const CoveredOrUncovered values[] = {
        CoveredOrUncovered::UNCOVERED,
        CoveredOrUncovered::COVERED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        CoveredOrUncovered out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_CoveredOrUncovered(s, out));
            EXPECT_EQ(out, v);
        }
    }
    CoveredOrUncovered out{};
    EXPECT_FALSE(parse_CoveredOrUncovered(nullptr, out));
    EXPECT_FALSE(parse_CoveredOrUncovered("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<CoveredOrUncovered>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_AllocHandlInst) {
    const AllocHandlInst values[] = {
        AllocHandlInst::FORWARD_AND_MATCH,
        AllocHandlInst::FORWARD,
        AllocHandlInst::MATCH,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        AllocHandlInst out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_AllocHandlInst(s, out));
            EXPECT_EQ(out, v);
        }
    }
    AllocHandlInst out{};
    EXPECT_FALSE(parse_AllocHandlInst(nullptr, out));
    EXPECT_FALSE(parse_AllocHandlInst("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<AllocHandlInst>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_RoutingType) {
    const RoutingType values[] = {
        RoutingType::TARGET_FIRM,
        RoutingType::TARGET_LIST,
        RoutingType::BLOCK_FIRM,
        RoutingType::BLOCK_LIST,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        RoutingType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_RoutingType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    RoutingType out{};
    EXPECT_FALSE(parse_RoutingType(nullptr, out));
    EXPECT_FALSE(parse_RoutingType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<RoutingType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_BenchmarkCurveName) {
    const BenchmarkCurveName values[] = {
        BenchmarkCurveName::SWAP,
        BenchmarkCurveName::LIBID,
        BenchmarkCurveName::OTHER,
        BenchmarkCurveName::TREASURY,
        BenchmarkCurveName::EURIBOR,
        BenchmarkCurveName::PFANDBRIEFE,
        BenchmarkCurveName::FUTURE_SWAP,
        BenchmarkCurveName::MUNI_AAA,
        BenchmarkCurveName::LIBOR,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        BenchmarkCurveName out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_BenchmarkCurveName(s, out));
            EXPECT_EQ(out, v);
        }
    }
    BenchmarkCurveName out{};
    EXPECT_FALSE(parse_BenchmarkCurveName(nullptr, out));
    EXPECT_FALSE(parse_BenchmarkCurveName("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<BenchmarkCurveName>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_StipulationType) {
    const StipulationType values[] = {
        StipulationType::ABSOLUTE_PREPAYMENT_SPEED,
        StipulationType::WEIGHTED_AVERAGE_LOAN_AGE,
        StipulationType::WEIGHTED_AVERAGE_MATURITY,
        StipulationType::CONSTANT_PREPAYMENT_RATE,
        StipulationType::FINAL_CPR_OF_HOME_EQUITY_PREPAYMENT_CURVE,
        StipulationType::WEIGHTED_AVERAGE_LIFE_COUPON,
        StipulationType::PERCENT_OF_MANUFACTURED_HOUSING_PREPAYMENT_CURVE,
        StipulationType::SINGLE_MONTHLY_MORTALITY,
        StipulationType::MONTHLY_PREPAYMENT_RATE,
        StipulationType::PERCENT_OF_BMA_PREPAYMENT_CURVE,
        StipulationType::PERCENT_OF_PROSPECTUS_PREPAYMENT_CURVE,
        StipulationType::CONSTANT_PREPAYMENT_PENALTY,
        StipulationType::LOT_VARIANCE,
        StipulationType::CONSTANT_PREPAYMENT_YIELD,
        StipulationType::WEIGHTED_AVERAGE_COUPON,
        StipulationType::ISSUE_DATE,
        StipulationType::MATURITY_YEAR_AND_MONTH,
        StipulationType::NUMBER_OF_PIECES,
        StipulationType::POOLS_MAXIMUM,
        StipulationType::POOLS_PER_MILLION,
        StipulationType::POOLS_PER_LOT,
        StipulationType::POOLS_PER_TRADE,
        StipulationType::PRODUCTION_YEAR,
        StipulationType::TRADE_VARIANCE,
        StipulationType::GEOGRAPHICS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        StipulationType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_StipulationType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    StipulationType out{};
    EXPECT_FALSE(parse_StipulationType(nullptr, out));
    EXPECT_FALSE(parse_StipulationType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<StipulationType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_YieldType) {
    const YieldType values[] = {
        YieldType::TRUE_YIELD,
        YieldType::PREVIOUS_CLOSE_YIELD,
        YieldType::YIELD_TO_LONGEST_AVERAGE,
        YieldType::YIELD_TO_LONGEST_AVERAGE_LIFE,
        YieldType::YIELD_TO_MATURITY,
        YieldType::MARK_TO_MARKET_YIELD,
        YieldType::OPEN_AVERAGE_YIELD,
        YieldType::YIELD_TO_NEXT_PUT,
        YieldType::PROCEEDS_YIELD,
        YieldType::SEMI_ANNUAL_YIELD,
        YieldType::YIELD_TO_SHORTEST_AVERAGE_LIFE,
        YieldType::YIELD_TO_SHORTEST_AVERAGE,
        YieldType::SIMPLE_YIELD,
        YieldType::YIELD_TO_TENDER_DATE,
        YieldType::YIELD_VALUE_OF32NDS,
        YieldType::YIELD_TO_WORST,
        YieldType::TAX_EQUIVALENT_YIELD,
        YieldType::ANNUAL_YIELD,
        YieldType::CLOSING_YIELD_MOST_RECENT_YEAR,
        YieldType::YIELD_TO_NEXT_REFUND,
        YieldType::AFTER_TAX_YIELD,
        YieldType::YIELD_AT_ISSUE,
        YieldType::YIELD_TO_AVERAGE_LIFE,
        YieldType::YIELD_TO_AVERAGE_MATURITY,
        YieldType::BOOK_YIELD,
        YieldType::YIELD_TO_NEXT_CALL,
        YieldType::YIELD_CHANGE_SINCE_CLOSE,
        YieldType::COMPOUND_YIELD,
        YieldType::CURRENT_YIELD,
        YieldType::TRUE_GROSS_YIELD,
        YieldType::GVNT_EQUIVALENT_YIELD,
        YieldType::YIELD_WITH_INFLATION_ASSUMPTION,
        YieldType::INVERSE_FLOATER_BOND_YIELD,
        YieldType::CLOSING_YIELD_MOST_RECENT_QUARTER,
        YieldType::MOST_RECENT_CLOSING_YIELD,
        YieldType::CLOSING_YIELD_MOST_RECENT_MONTH,
        YieldType::CLOSING_YIELD,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        YieldType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_YieldType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    YieldType out{};
    EXPECT_FALSE(parse_YieldType(nullptr, out));
    EXPECT_FALSE(parse_YieldType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<YieldType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_MDUpdateType) {
    const MDUpdateType values[] = {
        MDUpdateType::FULL_REFRESH,
        MDUpdateType::INCREMENTAL_REFRESH,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        MDUpdateType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_MDUpdateType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    MDUpdateType out{};
    EXPECT_FALSE(parse_MDUpdateType(nullptr, out));
    EXPECT_FALSE(parse_MDUpdateType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<MDUpdateType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_QuoteStatus) {
    const QuoteStatus values[] = {
        QuoteStatus::REMOVED_FROM_MARKET,
        QuoteStatus::CANCEL_FOR_SYMBOL,
        QuoteStatus::PENDING,
        QuoteStatus::QUOTE_NOT_FOUND,
        QuoteStatus::QUERY,
        QuoteStatus::EXPIRED,
        QuoteStatus::REJECTED,
        QuoteStatus::CANCELED_ALL,
        QuoteStatus::CANCELED_FOR_UNDERLYING,
        QuoteStatus::CANCELED_FOR_SECURITY_TYPE,
        QuoteStatus::ACCEPTED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        QuoteStatus out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_QuoteStatus(s, out));
            EXPECT_EQ(out, v);
        }
    }
    QuoteStatus out{};
    EXPECT_FALSE(parse_QuoteStatus(nullptr, out));
    EXPECT_FALSE(parse_QuoteStatus("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<QuoteStatus>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_QuoteCancelType) {
    const QuoteCancelType values[] = {
        QuoteCancelType::CANCEL_ALL_QUOTES,
        QuoteCancelType::CANCEL_FOR_SECURITY_TYPE,
        QuoteCancelType::CANCEL_FOR_ONE_OR_MORE_SECURITIES,
        QuoteCancelType::CANCEL_FOR_UNDERLYING_SECURITY,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        QuoteCancelType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_QuoteCancelType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    QuoteCancelType out{};
    EXPECT_FALSE(parse_QuoteCancelType(nullptr, out));
    EXPECT_FALSE(parse_QuoteCancelType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<QuoteCancelType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_QuoteRejectReason) {
    const QuoteRejectReason values[] = {
        QuoteRejectReason::NOT_AUTHORIZED_TO_QUOTE_SECURITY,
        QuoteRejectReason::UNKNOWN_SYMBOL,
        QuoteRejectReason::EXCHANGE,
        QuoteRejectReason::QUOTE_REQUEST_EXCEEDS_LIMIT,
        QuoteRejectReason::TOO_LATE_TO_ENTER,
        QuoteRejectReason::UNKNOWN_QUOTE,
        QuoteRejectReason::DUPLICATE_QUOTE,
        QuoteRejectReason::INVALID_BID,
        QuoteRejectReason::INVALID_PRICE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        QuoteRejectReason out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_QuoteRejectReason(s, out));
            EXPECT_EQ(out, v);
        }
    }
    QuoteRejectReason out{};
    EXPECT_FALSE(parse_QuoteRejectReason(nullptr, out));
    EXPECT_FALSE(parse_QuoteRejectReason("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<QuoteRejectReason>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_QuoteResponseLevel) {
    const QuoteResponseLevel values[] = {
        QuoteResponseLevel::ACKNOWLEDGE_ONLY_NEGATIVE_OR_ERRONEOUS_QUOTES,
        QuoteResponseLevel::NO_ACKNOWLEDGEMENT,
        QuoteResponseLevel::ACKNOWLEDGE_EACH_QUOTE_MESSAGE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        QuoteResponseLevel out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_QuoteResponseLevel(s, out));
            EXPECT_EQ(out, v);
        }
    }
    QuoteResponseLevel out{};
    EXPECT_FALSE(parse_QuoteResponseLevel(nullptr, out));
    EXPECT_FALSE(parse_QuoteResponseLevel("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<QuoteResponseLevel>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_QuoteRequestType) {
    const QuoteRequestType values[] = {
        QuoteRequestType::AUTOMATIC,
        QuoteRequestType::MANUAL,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        QuoteRequestType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_QuoteRequestType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    QuoteRequestType out{};
    EXPECT_FALSE(parse_QuoteRequestType(nullptr, out));
    EXPECT_FALSE(parse_QuoteRequestType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<QuoteRequestType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_SecurityRequestType) {
    const SecurityRequestType values[] = {
        SecurityRequestType::REQUEST_SECURITY_IDENTITY_AND_SPECIFICATIONS,
        SecurityRequestType::REQUEST_SECURITY_IDENTITY_FOR_SPECIFICATIONS,
        SecurityRequestType::REQUEST_LIST_SECURITY_TYPES,
        SecurityRequestType::REQUEST_LIST_SECURITIES,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        SecurityRequestType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_SecurityRequestType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    SecurityRequestType out{};
    EXPECT_FALSE(parse_SecurityRequestType(nullptr, out));
    EXPECT_FALSE(parse_SecurityRequestType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<SecurityRequestType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_SecurityResponseType) {
    const SecurityResponseType values[] = {
        SecurityResponseType::REJECT_SECURITY_PROPOSAL,
        SecurityResponseType::ACCEPT_AS_IS,
        SecurityResponseType::CANNOT_MATCH_SELECTION_CRITERIA,
        SecurityResponseType::ACCEPT_WITH_REVISIONS,
        SecurityResponseType::LIST_OF_SECURITIES_RETURNED_PER_REQUEST,
        SecurityResponseType::LIST_OF_SECURITY_TYPES_RETURNED_PER_REQUEST,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        SecurityResponseType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_SecurityResponseType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    SecurityResponseType out{};
    EXPECT_FALSE(parse_SecurityResponseType(nullptr, out));
    EXPECT_FALSE(parse_SecurityResponseType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<SecurityResponseType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_SecurityTradingStatus) {
    const SecurityTradingStatus values[] = {
        SecurityTradingStatus::UNKNOWN_OR_INVALID,
        SecurityTradingStatus::NO_MARKET_ON_CLOSE_IMBALANCE,
        SecurityTradingStatus::ITS_PRE_OPENING,
        SecurityTradingStatus::NEW_PRICE_INDICATION,
        SecurityTradingStatus::TRADE_DISSEMINATION_TIME,
        SecurityTradingStatus::READY_TO_TRADE,
        SecurityTradingStatus::NOT_TRADED_ON_THIS_MARKET,
        SecurityTradingStatus::OPENING_ROTATION,
        SecurityTradingStatus::PRE_OPEN,
        SecurityTradingStatus::NO_MARKET_IMBALANCE,
        SecurityTradingStatus::NOT_AVAILABLE_FOR_TRADING,
        SecurityTradingStatus::MARKET_ON_CLOSE_IMBALANCE_SELL,
        SecurityTradingStatus::MARKET_ON_CLOSE_IMBALANCE_BUY,
        SecurityTradingStatus::MARKET_IMBALANCE_SELL,
        SecurityTradingStatus::MARKET_IMBALANCE_BUY,
        SecurityTradingStatus::TRADING_RANGE_INDICATION,
        SecurityTradingStatus::PRICE_INDICATION,
        SecurityTradingStatus::NO_OPEN,
        SecurityTradingStatus::RESUME,
        SecurityTradingStatus::OPENING_DELAY,
        SecurityTradingStatus::TRADING_HALT,
        SecurityTradingStatus::FAST_MARKET,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        SecurityTradingStatus out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_SecurityTradingStatus(s, out));
            EXPECT_EQ(out, v);
        }
    }
    SecurityTradingStatus out{};
    EXPECT_FALSE(parse_SecurityTradingStatus(nullptr, out));
    EXPECT_FALSE(parse_SecurityTradingStatus("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<SecurityTradingStatus>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_Adjustment) {
    const Adjustment values[] = {
        Adjustment::CANCEL,
        Adjustment::ERROR,
        Adjustment::CORRECTION,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        Adjustment out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_Adjustment(s, out));
            EXPECT_EQ(out, v);
        }
    }
    Adjustment out{};
    EXPECT_FALSE(parse_Adjustment(nullptr, out));
    EXPECT_FALSE(parse_Adjustment("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<Adjustment>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_TradSesMethod) {
    const TradSesMethod values[] = {
        TradSesMethod::TWO_PARTY,
        TradSesMethod::ELECTRONIC,
        TradSesMethod::OPEN_OUTCRY,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        TradSesMethod out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_TradSesMethod(s, out));
            EXPECT_EQ(out, v);
        }
    }
    TradSesMethod out{};
    EXPECT_FALSE(parse_TradSesMethod(nullptr, out));
    EXPECT_FALSE(parse_TradSesMethod("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<TradSesMethod>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_TradSesMode) {
    const TradSesMode values[] = {
        TradSesMode::PRODUCTION,
        TradSesMode::TESTING,
        TradSesMode::SIMULATED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        TradSesMode out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_TradSesMode(s, out));
            EXPECT_EQ(out, v);
        }
    }
    TradSesMode out{};
    EXPECT_FALSE(parse_TradSesMode(nullptr, out));
    EXPECT_FALSE(parse_TradSesMode("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<TradSesMode>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_TradSesStatus) {
    const TradSesStatus values[] = {
        TradSesStatus::PRE_CLOSE,
        TradSesStatus::REQUEST_REJECTED,
        TradSesStatus::PRE_OPEN,
        TradSesStatus::CLOSED,
        TradSesStatus::OPEN,
        TradSesStatus::HALTED,
        TradSesStatus::UNKNOWN,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        TradSesStatus out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_TradSesStatus(s, out));
            EXPECT_EQ(out, v);
        }
    }
    TradSesStatus out{};
    EXPECT_FALSE(parse_TradSesStatus(nullptr, out));
    EXPECT_FALSE(parse_TradSesStatus("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<TradSesStatus>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_MessageEncoding) {
    const MessageEncoding values[] = {
        MessageEncoding::UTF8,
        MessageEncoding::ISO2022_JP,
        MessageEncoding::EUCJP,
        MessageEncoding::SHIFT_JIS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        MessageEncoding out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_MessageEncoding(s, out));
            EXPECT_EQ(out, v);
        }
    }
    MessageEncoding out{};
    EXPECT_FALSE(parse_MessageEncoding(nullptr, out));
    EXPECT_FALSE(parse_MessageEncoding("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<MessageEncoding>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_SessionRejectReason) {
    const SessionRejectReason values[] = {
        SessionRejectReason::XML_VALIDATION_ERROR,
        SessionRejectReason::NON,
        SessionRejectReason::INCORRECT_NUM_IN_GROUP_COUNT_FOR_REPEATING_GROUP,
        SessionRejectReason::REPEATING_GROUP_FIELDS_OUT_OF_ORDER,
        SessionRejectReason::TAG_SPECIFIED_OUT_OF_REQUIRED_ORDER,
        SessionRejectReason::INVALID_MSG_TYPE,
        SessionRejectReason::INVALID_TAG_NUMBER,
        SessionRejectReason::COMP_ID_PROBLEM,
        SessionRejectReason::SIGNATURE_PROBLEM,
        SessionRejectReason::DECRYPTION_PROBLEM,
        SessionRejectReason::INCORRECT_DATA_FORMAT_FOR_VALUE,
        SessionRejectReason::VALUE_IS_INCORRECT,
        SessionRejectReason::TAG_SPECIFIED_WITHOUT_A_VALUE,
        SessionRejectReason::UNDEFINED_TAG,
        SessionRejectReason::SENDING_TIME_ACCURACY_PROBLEM,
        SessionRejectReason::TAG_APPEARS_MORE_THAN_ONCE,
        SessionRejectReason::TAG_NOT_DEFINED_FOR_THIS_MESSAGE_TYPE,
        SessionRejectReason::REQUIRED_TAG_MISSING,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        SessionRejectReason out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_SessionRejectReason(s, out));
            EXPECT_EQ(out, v);
        }
    }
    SessionRejectReason out{};
    EXPECT_FALSE(parse_SessionRejectReason(nullptr, out));
    EXPECT_FALSE(parse_SessionRejectReason("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<SessionRejectReason>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_ExecRestatementReason) {
    const ExecRestatementReason values[] = {
        ExecRestatementReason::CANCEL_ON_SYSTEM_FAILURE,
        ExecRestatementReason::GT_CORPORATE_ACTION,
        ExecRestatementReason::MARKET,
        ExecRestatementReason::CANCEL_ON_TRADING_HALT,
        ExecRestatementReason::PARTIAL_DECLINE_OF_ORDER_QTY,
        ExecRestatementReason::BROKER_OPTION,
        ExecRestatementReason::REPRICING_OF_ORDER,
        ExecRestatementReason::GT_RENEWAL,
        ExecRestatementReason::VERBAL_CHANGE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        ExecRestatementReason out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_ExecRestatementReason(s, out));
            EXPECT_EQ(out, v);
        }
    }
    ExecRestatementReason out{};
    EXPECT_FALSE(parse_ExecRestatementReason(nullptr, out));
    EXPECT_FALSE(parse_ExecRestatementReason("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<ExecRestatementReason>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_BusinessRejectReason) {
    const BusinessRejectReason values[] = {
        BusinessRejectReason::UNSUPPORTED_MESSAGE_TYPE,
        BusinessRejectReason::DELIVER_TO_FIRM_NOT_AVAILABLE_AT_THIS_TIME,
        BusinessRejectReason::APPLICATION_NOT_AVAILABLE,
        BusinessRejectReason::NOT_AUTHORIZED,
        BusinessRejectReason::OTHER,
        BusinessRejectReason::CONDITIONALLY_REQUIRED_FIELD_MISSING,
        BusinessRejectReason::UNKNOWN_ID,
        BusinessRejectReason::UNKNOWN_SECURITY,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        BusinessRejectReason out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_BusinessRejectReason(s, out));
            EXPECT_EQ(out, v);
        }
    }
    BusinessRejectReason out{};
    EXPECT_FALSE(parse_BusinessRejectReason(nullptr, out));
    EXPECT_FALSE(parse_BusinessRejectReason("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<BusinessRejectReason>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_BidType) {
    const BidType values[] = {
        BidType::NON_DISCLOSED,
        BidType::DISCLOSED,
        BidType::NO_BIDDING_PROCESS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        BidType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_BidType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    BidType out{};
    EXPECT_FALSE(parse_BidType(nullptr, out));
    EXPECT_FALSE(parse_BidType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<BidType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_BidDescriptorType) {
    const BidDescriptorType values[] = {
        BidDescriptorType::INDEX,
        BidDescriptorType::COUNTRY,
        BidDescriptorType::SECTOR,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        BidDescriptorType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_BidDescriptorType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    BidDescriptorType out{};
    EXPECT_FALSE(parse_BidDescriptorType(nullptr, out));
    EXPECT_FALSE(parse_BidDescriptorType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<BidDescriptorType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_SideValueInd) {
    const SideValueInd values[] = {
        SideValueInd::SIDE_VALUE1,
        SideValueInd::SIDE_VALUE2,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        SideValueInd out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_SideValueInd(s, out));
            EXPECT_EQ(out, v);
        }
    }
    SideValueInd out{};
    EXPECT_FALSE(parse_SideValueInd(nullptr, out));
    EXPECT_FALSE(parse_SideValueInd("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<SideValueInd>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_LiquidityIndType) {
    const LiquidityIndType values[] = {
        LiquidityIndType::NORMAL_MARKET_SIZE,
        LiquidityIndType::OTHER,
        LiquidityIndType::TWENTY_DAY_MOVING_AVERAGE,
        LiquidityIndType::FIVE_DAY_MOVING_AVERAGE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        LiquidityIndType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_LiquidityIndType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    LiquidityIndType out{};
    EXPECT_FALSE(parse_LiquidityIndType(nullptr, out));
    EXPECT_FALSE(parse_LiquidityIndType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<LiquidityIndType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_ProgRptReqs) {
    const ProgRptReqs values[] = {
        ProgRptReqs::REAL_TIME_EXECUTION_REPORTS,
        ProgRptReqs::SELL_SIDE_SENDS,
        ProgRptReqs::BUY_SIDE_REQUESTS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        ProgRptReqs out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_ProgRptReqs(s, out));
            EXPECT_EQ(out, v);
        }
    }
    ProgRptReqs out{};
    EXPECT_FALSE(parse_ProgRptReqs(nullptr, out));
    EXPECT_FALSE(parse_ProgRptReqs("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<ProgRptReqs>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_IncTaxInd) {
    const IncTaxInd values[] = {
        IncTaxInd::GROSS,
        IncTaxInd::NET,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        IncTaxInd out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_IncTaxInd(s, out));
            EXPECT_EQ(out, v);
        }
    }
    IncTaxInd out{};
    EXPECT_FALSE(parse_IncTaxInd(nullptr, out));
    EXPECT_FALSE(parse_IncTaxInd("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<IncTaxInd>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_PriceType) {
    const PriceType values[] = {
        PriceType::FIXED_AMOUNT,
        PriceType::PERCENTAGE,
        PriceType::DISCOUNT,
        PriceType::SPREAD,
        PriceType::TED_PRICE,
        PriceType::TED_YIELD,
        PriceType::PREMIUM,
        PriceType::PER_UNIT,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PriceType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PriceType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PriceType out{};
    EXPECT_FALSE(parse_PriceType(nullptr, out));
    EXPECT_FALSE(parse_PriceType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PriceType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_GTBookingInst) {
    const GTBookingInst values[] = {
        GTBookingInst::BOOK_OUT_ALL_TRADES_ON_DAY_OF_EXECUTION,
        GTBookingInst::ACCUMULATE_UNTIL_VERBALLLY_NOTIFIED_OTHERWISE,
        GTBookingInst::ACCUMULATE_UNTIL_FILLED_OR_EXPIRED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        GTBookingInst out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_GTBookingInst(s, out));
            EXPECT_EQ(out, v);
        }
    }
    GTBookingInst out{};
    EXPECT_FALSE(parse_GTBookingInst(nullptr, out));
    EXPECT_FALSE(parse_GTBookingInst("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<GTBookingInst>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_ListStatusType) {
    const ListStatusType values[] = {
        ListStatusType::ALERT,
        ListStatusType::EXEC_STARTED,
        ListStatusType::TIMED,
        ListStatusType::RESPONSE,
        ListStatusType::ACK,
        ListStatusType::ALL_DONE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        ListStatusType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_ListStatusType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    ListStatusType out{};
    EXPECT_FALSE(parse_ListStatusType(nullptr, out));
    EXPECT_FALSE(parse_ListStatusType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<ListStatusType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_NetGrossInd) {
    const NetGrossInd values[] = {
        NetGrossInd::NET,
        NetGrossInd::GROSS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        NetGrossInd out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_NetGrossInd(s, out));
            EXPECT_EQ(out, v);
        }
    }
    NetGrossInd out{};
    EXPECT_FALSE(parse_NetGrossInd(nullptr, out));
    EXPECT_FALSE(parse_NetGrossInd("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<NetGrossInd>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_ListOrderStatus) {
    const ListOrderStatus values[] = {
        ListOrderStatus::CANCELLING,
        ListOrderStatus::EXECUTING,
        ListOrderStatus::REJECT,
        ListOrderStatus::ALL_DONE,
        ListOrderStatus::ALERT,
        ListOrderStatus::RECEIVED_FOR_EXECUTION,
        ListOrderStatus::IN_BIDDING_PROCESS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        ListOrderStatus out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_ListOrderStatus(s, out));
            EXPECT_EQ(out, v);
        }
    }
    ListOrderStatus out{};
    EXPECT_FALSE(parse_ListOrderStatus(nullptr, out));
    EXPECT_FALSE(parse_ListOrderStatus("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<ListOrderStatus>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_PartyRole) {
    const PartyRole values[] = {
        PartyRole::CORRESPONDANT_CLEARING_FIRM,
        PartyRole::CLIENT_ID,
        PartyRole::UNDERLYING_CONTRA_FIRM,
        PartyRole::SPONSORING_FIRM,
        PartyRole::CONTRA_CLEARING_FIRM,
        PartyRole::CONTRA_FIRM,
        PartyRole::EXECUTING_SYSTEM,
        PartyRole::ENTERING_FIRM,
        PartyRole::EXECUTING_FIRM,
        PartyRole::BROKER_OF_CREDIT,
        PartyRole::INVESTOR_ID,
        PartyRole::INTRODUCING_FIRM,
        PartyRole::GIVEUP_CLEARING_FIRM,
        PartyRole::LOCATE,
        PartyRole::FUND_MANAGER_CLIENT_ID,
        PartyRole::SETTLEMENT_LOCATION,
        PartyRole::ORDER_ORIGINATION_TRADER,
        PartyRole::EXECUTING_TRADER,
        PartyRole::ORDER_ORIGINATION_FIRM,
        PartyRole::CLEARING_FIRM,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PartyRole out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PartyRole(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PartyRole out{};
    EXPECT_FALSE(parse_PartyRole(nullptr, out));
    EXPECT_FALSE(parse_PartyRole("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PartyRole>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_Product) {
    const Product values[] = {
        Product::LOAN,
        Product::OTHER,
        Product::MUNICIPAL,
        Product::AGENCY,
        Product::CORPORATE,
        Product::CURRENCY,
        Product::COMMODITY,
        Product::GOVERNMENT,
        Product::MORTGAGE,
        Product::INDEX,
        Product::MONEYMARKET,
        Product::EQUITY,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        Product out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_Product(s, out));
            EXPECT_EQ(out, v);
        }
    }
    Product out{};
    EXPECT_FALSE(parse_Product(nullptr, out));
    EXPECT_FALSE(parse_Product("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<Product>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_QuantityType) {
    const QuantityType values[] = {
        QuantityType::CONTRACTS,
        QuantityType::OTHER,
        QuantityType::CURRENCY,
        QuantityType::ORIGINALFACE,
        QuantityType::CURRENTFACE,
        QuantityType::BONDS,
        QuantityType::SHARES,
        QuantityType::PAR,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        QuantityType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_QuantityType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    QuantityType out{};
    EXPECT_FALSE(parse_QuantityType(nullptr, out));
    EXPECT_FALSE(parse_QuantityType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<QuantityType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_PaymentMethod) {
    const PaymentMethod values[] = {
        PaymentMethod::BPAY,
        PaymentMethod::ACH_CREDIT,
        PaymentMethod::ACH_DEBIT,
        PaymentMethod::CREDIT_CARD,
        PaymentMethod::DIRECT_CREDIT,
        PaymentMethod::DIRECT_DEBIT,
        PaymentMethod::DEBIT_CARD,
        PaymentMethod::FED_WIRE,
        PaymentMethod::HIGH_VALUE_CLEARING_SYSTEM,
        PaymentMethod::EUROCLEAR,
        PaymentMethod::TELEGRAPHIC_TRANSFER,
        PaymentMethod::CLEARSTREAM,
        PaymentMethod::CREST,
        PaymentMethod::NSCC,
        PaymentMethod::CHEQUE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PaymentMethod out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PaymentMethod(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PaymentMethod out{};
    EXPECT_FALSE(parse_PaymentMethod(nullptr, out));
    EXPECT_FALSE(parse_PaymentMethod("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PaymentMethod>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_TaxAdvantageType) {
    const TaxAdvantageType values[] = {
        TaxAdvantageType::PROFIT_SHARING_PLAN,
        TaxAdvantageType::EMPLOYER_PRIOR_YEAR,
        TaxAdvantageType::EMPLOYER_CURRENT_YEAR,
        TaxAdvantageType::NON_FUND_PROTOTYPE_IRA,
        TaxAdvantageType::NON_FUND_QUALIFIED_PLAN,
        TaxAdvantageType::DEFINED_CONTRIBUTION_PLAN,
        TaxAdvantageType::EMPLOYEE_CURRENT_YEAR,
        TaxAdvantageType::IRA_ROLLOVER,
        TaxAdvantageType::MINI_INSURANCE_ISA,
        TaxAdvantageType::IRA,
        TaxAdvantageType::EMPLOYEE_PRIOR_YEAR,
        TaxAdvantageType::ASSET_TRANSFER,
        TaxAdvantageType::SELF_DIRECTED_IRA,
        TaxAdvantageType::CURRENT_YEAR_PAYMENT,
        TaxAdvantageType::US401_K,
        TaxAdvantageType::MINI_STOCKS_AND_SHARES_ISA,
        TaxAdvantageType::MINI_CASH_ISA,
        TaxAdvantageType::TESSA,
        TaxAdvantageType::MAXI_ISA,
        TaxAdvantageType::NONE,
        TaxAdvantageType::PRIOR_YEAR_PAYMENT,
        TaxAdvantageType::US457,
        TaxAdvantageType::ROTH_IRA_PROTOTYPE,
        TaxAdvantageType::ROTH_IRA_NON_PROTOTYPE,
        TaxAdvantageType::ROTH_CONVERSION_IRA_PROTOTYPE,
        TaxAdvantageType::ROTH_CONVERSION_IRA_NON_PROTOTYPE,
        TaxAdvantageType::EDUCATION_IRA_PROTOTYPE,
        TaxAdvantageType::EDUCATION_IRA_NON_PROTOTYPE,
        TaxAdvantageType::KEOGH,
        TaxAdvantageType::US403B,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        TaxAdvantageType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_TaxAdvantageType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    TaxAdvantageType out{};
    EXPECT_FALSE(parse_TaxAdvantageType(nullptr, out));
    EXPECT_FALSE(parse_TaxAdvantageType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<TaxAdvantageType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_RegistRejReasonCode) {
    const RegistRejReasonCode values[] = {
        RegistRejReasonCode::INVALID_DISTRIB_INSTNS,
        RegistRejReasonCode::INVALID_AGENT_CODE,
        RegistRejReasonCode::INVALID_ACCOUNT_NAME,
        RegistRejReasonCode::NO_REG_DETAILS,
        RegistRejReasonCode::INVALID_PAYMENT_METHOD,
        RegistRejReasonCode::INVALID_PERCENTAGE,
        RegistRejReasonCode::INVALID_OWNERSHIP_TYPE,
        RegistRejReasonCode::INVALID_TAX_EXEMPT_TYPE,
        RegistRejReasonCode::INVALID_COUNTRY,
        RegistRejReasonCode::INVALID_DATE_OF_BIRTH,
        RegistRejReasonCode::INVALID_INVESTOR_ID_SOURCE,
        RegistRejReasonCode::INVALID_INVESTOR_ID,
        RegistRejReasonCode::INVALID_MAILING_INSTRUCTIONS,
        RegistRejReasonCode::INVALID_MAILING_DETAILS,
        RegistRejReasonCode::INVALID_REG_SEQ_NO,
        RegistRejReasonCode::INVALID_ACCOUNT_TYPE,
        RegistRejReasonCode::INVALID_ACCOUNT_NUM,
        RegistRejReasonCode::INVALID_REG_DETAILS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        RegistRejReasonCode out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_RegistRejReasonCode(s, out));
            EXPECT_EQ(out, v);
        }
    }
    RegistRejReasonCode out{};
    EXPECT_FALSE(parse_RegistRejReasonCode(nullptr, out));
    EXPECT_FALSE(parse_RegistRejReasonCode("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<RegistRejReasonCode>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_ContAmtType) {
    const ContAmtType values[] = {
        ContAmtType::NET_SETTLEMENT_AMOUNT,
        ContAmtType::COMMISSION_AMOUNT,
        ContAmtType::COMMISSION_PERCENT,
        ContAmtType::INITIAL_CHARGE_AMOUNT,
        ContAmtType::INITIAL_CHARGE_PERCENT,
        ContAmtType::DISCOUNT_AMOUNT,
        ContAmtType::DISCOUNT_PERCENT,
        ContAmtType::DILUTION_LEVY_AMOUNT,
        ContAmtType::DILUTION_LEVY_PERCENT,
        ContAmtType::EXIT_CHARGE_AMOUNT,
        ContAmtType::EXIT_CHARGE_PERCENT,
        ContAmtType::FUND_BASED_RENEWAL_COMMISSION_PERCENT,
        ContAmtType::PROJECTED_FUND_VALUE,
        ContAmtType::FUND_BASED_RENEWAL_COMMISSION_ON_FUND,
        ContAmtType::FUND_BASED_RENEWAL_COMMISSION_ON_ORDER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        ContAmtType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_ContAmtType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    ContAmtType out{};
    EXPECT_FALSE(parse_ContAmtType(nullptr, out));
    EXPECT_FALSE(parse_ContAmtType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<ContAmtType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_OwnerType) {
    const OwnerType values[] = {
        OwnerType::COMPANY_TRUSTEE,
        OwnerType::NOMINEE,
        OwnerType::CORPORATE_BODY,
        OwnerType::NON_PROFIT_ORGANIZATION,
        OwnerType::NETWORKING_SUB_ACCOUNT,
        OwnerType::FIDUCIARIES,
        OwnerType::TRUSTS,
        OwnerType::PENSION_PLAN,
        OwnerType::INDIVIDUAL_TRUSTEE,
        OwnerType::PUBLIC_COMPANY,
        OwnerType::PRIVATE_COMPANY,
        OwnerType::INDIVIDUAL_INVESTOR,
        OwnerType::CUSTODIAN_UNDER_GIFTS_TO_MINORS_ACT,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        OwnerType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_OwnerType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    OwnerType out{};
    EXPECT_FALSE(parse_OwnerType(nullptr, out));
    EXPECT_FALSE(parse_OwnerType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<OwnerType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_QuoteType) {
    const QuoteType values[] = {
        QuoteType::INDICATIVE,
        QuoteType::TRADEABLE,
        QuoteType::RESTRICTED_TRADEABLE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        QuoteType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_QuoteType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    QuoteType out{};
    EXPECT_FALSE(parse_QuoteType(nullptr, out));
    EXPECT_FALSE(parse_QuoteType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<QuoteType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_CrossType) {
    const CrossType values[] = {
        CrossType::CROSS_AON,
        CrossType::CROSS_IOC,
        CrossType::CROSS_ONE_SIDE,
        CrossType::CROSS_SAME_PRICE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        CrossType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_CrossType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    CrossType out{};
    EXPECT_FALSE(parse_CrossType(nullptr, out));
    EXPECT_FALSE(parse_CrossType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<CrossType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_CrossPrioritization) {
    const CrossPrioritization values[] = {
        CrossPrioritization::SELL_SIDE_IS_PRIORITIZED,
        CrossPrioritization::NONE,
        CrossPrioritization::BUY_SIDE_IS_PRIORITIZED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        CrossPrioritization out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_CrossPrioritization(s, out));
            EXPECT_EQ(out, v);
        }
    }
    CrossPrioritization out{};
    EXPECT_FALSE(parse_CrossPrioritization(nullptr, out));
    EXPECT_FALSE(parse_CrossPrioritization("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<CrossPrioritization>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_NoSides) {
    const NoSides values[] = {
        NoSides::ONE_SIDE,
        NoSides::BOTH_SIDES,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        NoSides out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_NoSides(s, out));
            EXPECT_EQ(out, v);
        }
    }
    NoSides out{};
    EXPECT_FALSE(parse_NoSides(nullptr, out));
    EXPECT_FALSE(parse_NoSides("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<NoSides>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_SecurityListRequestType) {
    const SecurityListRequestType values[] = {
        SecurityListRequestType::SECURITY_TYPE_AND,
        SecurityListRequestType::PRODUCT,
        SecurityListRequestType::TRADING_SESSION_ID,
        SecurityListRequestType::ALL_SECURITIES,
        SecurityListRequestType::SYMBOL,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        SecurityListRequestType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_SecurityListRequestType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    SecurityListRequestType out{};
    EXPECT_FALSE(parse_SecurityListRequestType(nullptr, out));
    EXPECT_FALSE(parse_SecurityListRequestType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<SecurityListRequestType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_SecurityRequestResult) {
    const SecurityRequestResult values[] = {
        SecurityRequestResult::INSTRUMENT_DATA_TEMPORARILY_UNAVAILABLE,
        SecurityRequestResult::VALID_REQUEST,
        SecurityRequestResult::INVALID_OR_UNSUPPORTED_REQUEST,
        SecurityRequestResult::REQUEST_FOR_INSTRUMENT_DATA_NOT_SUPPORTED,
        SecurityRequestResult::NOT_AUTHORIZED_TO_RETRIEVE_INSTRUMENT_DATA,
        SecurityRequestResult::NO_INSTRUMENTS_FOUND,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        SecurityRequestResult out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_SecurityRequestResult(s, out));
            EXPECT_EQ(out, v);
        }
    }
    SecurityRequestResult out{};
    EXPECT_FALSE(parse_SecurityRequestResult(nullptr, out));
    EXPECT_FALSE(parse_SecurityRequestResult("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<SecurityRequestResult>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_TradSesStatusRejReason) {
    const TradSesStatusRejReason values[] = {
        TradSesStatusRejReason::UNKNOWN_OR_INVALID_TRADING_SESSION_ID,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        TradSesStatusRejReason out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_TradSesStatusRejReason(s, out));
            EXPECT_EQ(out, v);
        }
    }
    TradSesStatusRejReason out{};
    EXPECT_FALSE(parse_TradSesStatusRejReason(nullptr, out));
    EXPECT_FALSE(parse_TradSesStatusRejReason("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<TradSesStatusRejReason>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_TradeRequestType) {
    const TradeRequestType values[] = {
        TradeRequestType::ADVISORIES_THAT_MATCH_CRITERIA,
        TradeRequestType::UNREPORTED_TRADES_THAT_MATCH_CRITERIA,
        TradeRequestType::UNMATCHED_TRADES_THAT_MATCH_CRITERIA,
        TradeRequestType::MATCHED_TRADES_MATCHING_CRITERIA,
        TradeRequestType::ALL_TRADES,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        TradeRequestType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_TradeRequestType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    TradeRequestType out{};
    EXPECT_FALSE(parse_TradeRequestType(nullptr, out));
    EXPECT_FALSE(parse_TradeRequestType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<TradeRequestType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_MatchType) {
    const MatchType values[] = {
        MatchType::A5_EXACT_MATCH_SUMMARIZED_QUANTITY,
        MatchType::EXACT_MATCH_MINUS_BADGES_TIMES,
        MatchType::ACTM6_MATCH,
        MatchType::ACT_DEFAULT_AFTER_M2,
        MatchType::ACT_ACCEPTED_TRADE,
        MatchType::A2_EXACT_MATCH_SUMMARIZED_QUANTITY,
        MatchType::A3_EXACT_MATCH_SUMMARIZED_QUANTITY,
        MatchType::A4_EXACT_MATCH_SUMMARIZED_QUANTITY,
        MatchType::SUMMARIZED_MATCH_MINUS_BADGES_TIMES,
        MatchType::EXACT_MATCH_PLUS4_BADGES,
        MatchType::EXACT_MATCH_PLUS2_BADGES_EXEC_TIME,
        MatchType::EXACT_MATCH_PLUS2_BADGES,
        MatchType::STAMPED_ADVISORIES_OR_SPECIALIST_ACCEPTS,
        MatchType::OCS_LOCKED_IN,
        MatchType::ACT_DEFAULT_TRADE,
        MatchType::EXACT_MATCH_PLUS4_BADGES_EXEC_TIME,
        MatchType::A1_EXACT_MATCH_SUMMARIZED_QUANTITY,
        MatchType::EXACT_MATCH_PLUS_EXEC_TIME,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        MatchType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_MatchType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    MatchType out{};
    EXPECT_FALSE(parse_MatchType(nullptr, out));
    EXPECT_FALSE(parse_MatchType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<MatchType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_ClearingInstruction) {
    const ClearingInstruction values[] = {
        ClearingInstruction::MANUAL_MODE,
        ClearingInstruction::MULTILATERAL_NETTING,
        ClearingInstruction::AUTOMATIC_POSTING_MODE,
        ClearingInstruction::BILATERAL_NETTING_ONLY,
        ClearingInstruction::CLEAR_AGAINST_CENTRAL_COUNTERPARTY,
        ClearingInstruction::AUTOMATIC_GIVE_UP_MODE,
        ClearingInstruction::SPECIAL_TRADE,
        ClearingInstruction::EX_CLEARING,
        ClearingInstruction::PROCESS_NORMALLY,
        ClearingInstruction::EXCLUDE_FROM_CENTRAL_COUNTERPARTY,
        ClearingInstruction::EXCLUDE_FROM_ALL_NETTING,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        ClearingInstruction out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_ClearingInstruction(s, out));
            EXPECT_EQ(out, v);
        }
    }
    ClearingInstruction out{};
    EXPECT_FALSE(parse_ClearingInstruction(nullptr, out));
    EXPECT_FALSE(parse_ClearingInstruction("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<ClearingInstruction>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_AccountType) {
    const AccountType values[] = {
        AccountType::HOUSE_TRADER,
        AccountType::HOUSE_TRADER_CROSS_MARGINED,
        AccountType::CARRIED_NON_CUSTOMER_SIDE_CROSS_MARGINED,
        AccountType::FLOOR_TRADER,
        AccountType::CARRIED_NON_CUSTOMER_SIDE,
        AccountType::CARRIED_CUSTOMER_SIDE,
        AccountType::JOINT_BACK_OFFICE_ACCOUNT,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        AccountType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_AccountType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    AccountType out{};
    EXPECT_FALSE(parse_AccountType(nullptr, out));
    EXPECT_FALSE(parse_AccountType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<AccountType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_MassStatusReqType) {
    const MassStatusReqType values[] = {
        MassStatusReqType::STATUS_FOR_ORDERS_FOR_A_SECURITY,
        MassStatusReqType::STATUS_FOR_ORDERS_FOR_AN_UNDERLYING_SECURITY,
        MassStatusReqType::STATUS_FOR_ORDERS_FOR_A_PRODUCT,
        MassStatusReqType::STATUS_FOR_ORDERS_FOR_ACFI_CODE,
        MassStatusReqType::STATUS_FOR_ORDERS_FOR_A_SECURITY_TYPE,
        MassStatusReqType::STATUS_FOR_ORDERS_FOR_A_TRADING_SESSION,
        MassStatusReqType::STATUS_FOR_ORDERS_FOR_A_PARTY_ID,
        MassStatusReqType::STATUS_FOR_ALL_ORDERS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        MassStatusReqType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_MassStatusReqType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    MassStatusReqType out{};
    EXPECT_FALSE(parse_MassStatusReqType(nullptr, out));
    EXPECT_FALSE(parse_MassStatusReqType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<MassStatusReqType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_AllocType) {
    const AllocType values[] = {
        AllocType::BUYSIDE_READY_TO_BOOK,
        AllocType::PRELIMINARY,
        AllocType::SELLSIDE_CALCULATED_USING_PRELIMINARY,
        AllocType::READY_TO_BOOK,
        AllocType::CALCULATED,
        AllocType::SELLSIDE_CALCULATED_WITHOUT_PRELIMINARY,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        AllocType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_AllocType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    AllocType out{};
    EXPECT_FALSE(parse_AllocType(nullptr, out));
    EXPECT_FALSE(parse_AllocType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<AllocType>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_ClearingFeeIndicator) {
    const ClearingFeeIndicator values[] = {
        ClearingFeeIndicator::FIRMS106_H_AND106_J,
        ClearingFeeIndicator::FIFTH_YEAR_DELEGATE,
        ClearingFeeIndicator::FOURTH_YEAR_DELEGATE,
        ClearingFeeIndicator::THIRD_YEAR_DELEGATE,
        ClearingFeeIndicator::SECOND_YEAR_DELEGATE,
        ClearingFeeIndicator::FIRST_YEAR_DELEGATE,
        ClearingFeeIndicator::ALL_OTHER_OWNERSHIP_TYPES,
        ClearingFeeIndicator::GIM,
        ClearingFeeIndicator::SIXTH_YEAR_DELEGATE,
        ClearingFeeIndicator::FULL_AND_ASSOCIATE_MEMBER,
        ClearingFeeIndicator::EQUITY_MEMBER_AND_CLEARING_MEMBER,
        ClearingFeeIndicator::NON_MEMBER_AND_CUSTOMER,
        ClearingFeeIndicator::CBOE_MEMBER,
        ClearingFeeIndicator::LESSEE106_F_EMPLOYEES,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        ClearingFeeIndicator out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_ClearingFeeIndicator(s, out));
            EXPECT_EQ(out, v);
        }
    }
    ClearingFeeIndicator out{};
    EXPECT_FALSE(parse_ClearingFeeIndicator(nullptr, out));
    EXPECT_FALSE(parse_ClearingFeeIndicator("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<ClearingFeeIndicator>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_PriorityIndicator) {
    const PriorityIndicator values[] = {
        PriorityIndicator::PRIORITY_UNCHANGED,
        PriorityIndicator::LOST_PRIORITY_AS_RESULT_OF_ORDER_CHANGE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PriorityIndicator out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PriorityIndicator(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PriorityIndicator out{};
    EXPECT_FALSE(parse_PriorityIndicator(nullptr, out));
    EXPECT_FALSE(parse_PriorityIndicator("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PriorityIndicator>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, RoundTrips_QuoteRequestRejectReason) {
    const QuoteRequestRejectReason values[] = {
        QuoteRequestRejectReason::UNKNOWN_SYMBOL,
        QuoteRequestRejectReason::EXCHANGE,
        QuoteRequestRejectReason::QUOTE_REQUEST_EXCEEDS_LIMIT,
        QuoteRequestRejectReason::TOO_LATE_TO_ENTER,
        QuoteRequestRejectReason::INVALID_PRICE,
        QuoteRequestRejectReason::NOT_AUTHORIZED_TO_REQUEST_QUOTE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        QuoteRequestRejectReason out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_QuoteRequestRejectReason(s, out));
            EXPECT_EQ(out, v);
        }
    }
    QuoteRequestRejectReason out{};
    EXPECT_FALSE(parse_QuoteRequestRejectReason(nullptr, out));
    EXPECT_FALSE(parse_QuoteRequestRejectReason("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<QuoteRequestRejectReason>(0xFF)), "");
}

TEST(FIX4_3_EnumsTest, MaskHelpers_ExecInst) {
    ExecInstMask m = 0;
    EXPECT_FALSE(parse_ExecInst(nullptr, m));
    ASSERT_TRUE(parse_ExecInst(" YMPQRSUVWXD02456789AOCNEFGHIJKL3B1~", m));
    EXPECT_NE(m, 0u);
    char buf[512];
    ASSERT_NE(to_string_ExecInst(m, buf, sizeof(buf)), nullptr);
    ExecInstMask back = 0;
    ASSERT_TRUE(parse_ExecInst(buf, back));
    EXPECT_EQ(back, m);
    (void)to_string_ExecInst(0, buf, sizeof(buf));
    EXPECT_STREQ(buf, "");
    (void)to_string_ExecInst(m, buf, 2);
}

TEST(FIX4_3_EnumsTest, MaskHelpers_QuoteCondition) {
    QuoteConditionMask m = 0;
    EXPECT_FALSE(parse_QuoteCondition(nullptr, m));
    ASSERT_TRUE(parse_QuoteCondition(" EIHFDCBAG~", m));
    EXPECT_NE(m, 0u);
    char buf[512];
    ASSERT_NE(to_string_QuoteCondition(m, buf, sizeof(buf)), nullptr);
    QuoteConditionMask back = 0;
    ASSERT_TRUE(parse_QuoteCondition(buf, back));
    EXPECT_EQ(back, m);
    (void)to_string_QuoteCondition(0, buf, sizeof(buf));
    EXPECT_STREQ(buf, "");
    (void)to_string_QuoteCondition(m, buf, 2);
}

TEST(FIX4_3_EnumsTest, MaskHelpers_TradeCondition) {
    TradeConditionMask m = 0;
    EXPECT_FALSE(parse_TradeCondition(nullptr, m));
    ASSERT_TRUE(parse_TradeCondition(" JKLBMHNPQRIACEFGD~", m));
    EXPECT_NE(m, 0u);
    char buf[512];
    ASSERT_NE(to_string_TradeCondition(m, buf, sizeof(buf)), nullptr);
    TradeConditionMask back = 0;
    ASSERT_TRUE(parse_TradeCondition(buf, back));
    EXPECT_EQ(back, m);
    (void)to_string_TradeCondition(0, buf, sizeof(buf));
    EXPECT_STREQ(buf, "");
    (void)to_string_TradeCondition(m, buf, 2);
}

TEST(FIX4_3_EnumsTest, MaskHelpers_OpenCloseSettleFlag) {
    OpenCloseSettleFlagMask m = 0;
    EXPECT_FALSE(parse_OpenCloseSettleFlag(nullptr, m));
    ASSERT_TRUE(parse_OpenCloseSettleFlag(" 12340~", m));
    EXPECT_NE(m, 0u);
    char buf[512];
    ASSERT_NE(to_string_OpenCloseSettleFlag(m, buf, sizeof(buf)), nullptr);
    OpenCloseSettleFlagMask back = 0;
    ASSERT_TRUE(parse_OpenCloseSettleFlag(buf, back));
    EXPECT_EQ(back, m);
    (void)to_string_OpenCloseSettleFlag(0, buf, sizeof(buf));
    EXPECT_STREQ(buf, "");
    (void)to_string_OpenCloseSettleFlag(m, buf, 2);
}

TEST(FIX4_3_EnumsTest, MaskHelpers_FinancialStatus) {
    FinancialStatusMask m = 0;
    EXPECT_FALSE(parse_FinancialStatus(nullptr, m));
    ASSERT_TRUE(parse_FinancialStatus(" 12~", m));
    EXPECT_NE(m, 0u);
    char buf[512];
    ASSERT_NE(to_string_FinancialStatus(m, buf, sizeof(buf)), nullptr);
    FinancialStatusMask back = 0;
    ASSERT_TRUE(parse_FinancialStatus(buf, back));
    EXPECT_EQ(back, m);
    (void)to_string_FinancialStatus(0, buf, sizeof(buf));
    EXPECT_STREQ(buf, "");
    (void)to_string_FinancialStatus(m, buf, 2);
}

TEST(FIX4_3_EnumsTest, MaskHelpers_CorporateAction) {
    CorporateActionMask m = 0;
    EXPECT_FALSE(parse_CorporateAction(nullptr, m));
    ASSERT_TRUE(parse_CorporateAction(" BECAD~", m));
    EXPECT_NE(m, 0u);
    char buf[512];
    ASSERT_NE(to_string_CorporateAction(m, buf, sizeof(buf)), nullptr);
    CorporateActionMask back = 0;
    ASSERT_TRUE(parse_CorporateAction(buf, back));
    EXPECT_EQ(back, m);
    (void)to_string_CorporateAction(0, buf, sizeof(buf));
    EXPECT_STREQ(buf, "");
    (void)to_string_CorporateAction(m, buf, 2);
}

TEST(FIX4_3_EnumsTest, MaskHelpers_OrderRestrictions) {
    OrderRestrictionsMask m = 0;
    EXPECT_FALSE(parse_OrderRestrictions(nullptr, m));
    ASSERT_TRUE(parse_OrderRestrictions(" 7A18653249~", m));
    EXPECT_NE(m, 0u);
    char buf[512];
    ASSERT_NE(to_string_OrderRestrictions(m, buf, sizeof(buf)), nullptr);
    OrderRestrictionsMask back = 0;
    ASSERT_TRUE(parse_OrderRestrictions(buf, back));
    EXPECT_EQ(back, m);
    (void)to_string_OrderRestrictions(0, buf, sizeof(buf));
    EXPECT_STREQ(buf, "");
    (void)to_string_OrderRestrictions(m, buf, 2);
}

TEST(FIX4_3_EnumsTest, MaskHelpers_Scope) {
    ScopeMask m = 0;
    EXPECT_FALSE(parse_Scope(nullptr, m));
    ASSERT_TRUE(parse_Scope(" 123~", m));
    EXPECT_NE(m, 0u);
    char buf[512];
    ASSERT_NE(to_string_Scope(m, buf, sizeof(buf)), nullptr);
    ScopeMask back = 0;
    ASSERT_TRUE(parse_Scope(buf, back));
    EXPECT_EQ(back, m);
    (void)to_string_Scope(0, buf, sizeof(buf));
    EXPECT_STREQ(buf, "");
    (void)to_string_Scope(m, buf, 2);
}

TEST(FIX4_3_EnumsTest, SampleMapMissingKeyReturnsEmpty) {
    EXPECT_TRUE(fix43::samples::map_samples["__missing_sample__"].empty());
}
