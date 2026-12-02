// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
// Auto-generated enum helper tests. Do not edit by hand.
// Header: FIX4.4/core/enums.h

#include <gtest/gtest.h>

#include <cstring>

#include <FIX4.4/core/enums.h>
#include <FIX4.4/samples/fix_messages.h>

using namespace fix44::enums;

TEST(FIX4_4_EnumsTest, RoundTrips_AdvTransType) {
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

TEST(FIX4_4_EnumsTest, RoundTrips_SecurityIDSource) {
    const SecurityIDSource values[] = {
        SecurityIDSource::CUSIP,
        SecurityIDSource::SEDOL,
        SecurityIDSource::QUIK,
        SecurityIDSource::ISIN_NUMBER,
        SecurityIDSource::RIC_CODE,
        SecurityIDSource::ISO_CURRENCY_CODE,
        SecurityIDSource::ISO_COUNTRY_CODE,
        SecurityIDSource::EXCHANGE_SYMBOL,
        SecurityIDSource::CONSOLIDATED_TAPE_ASSOCIATION,
        SecurityIDSource::BLOOMBERG_SYMBOL,
        SecurityIDSource::WERTPAPIER,
        SecurityIDSource::DUTCH,
        SecurityIDSource::VALOREN,
        SecurityIDSource::SICOVAM,
        SecurityIDSource::BELGIAN,
        SecurityIDSource::COMMON,
        SecurityIDSource::CLEARING_HOUSE,
        SecurityIDSource::ISDA_FPML_PRODUCT_SPECIFICATION,
        SecurityIDSource::OPTIONS_PRICE_REPORTING_AUTHORITY,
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

TEST(FIX4_4_EnumsTest, RoundTrips_IOIQty) {
    const IOIQty values[] = {
        IOIQty::SMALL,
        IOIQty::MEDIUM,
        IOIQty::LARGE,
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

TEST(FIX4_4_EnumsTest, RoundTrips_MsgType) {
    const MsgType values[] = {
        MsgType::HEARTBEAT,
        MsgType::TEST_REQUEST,
        MsgType::RESEND_REQUEST,
        MsgType::REJECT,
        MsgType::SEQUENCE_RESET,
        MsgType::LOGOUT,
        MsgType::INDICATION_OF_INTEREST,
        MsgType::ADVERTISEMENT,
        MsgType::EXECUTION_REPORT,
        MsgType::ORDER_CANCEL_REJECT,
        MsgType::LOGON,
        MsgType::NEWS,
        MsgType::EMAIL,
        MsgType::ORDER_SINGLE,
        MsgType::ORDER_LIST,
        MsgType::ORDER_CANCEL_REQUEST,
        MsgType::ORDER_CANCEL_REPLACE_REQUEST,
        MsgType::ORDER_STATUS_REQUEST,
        MsgType::ALLOCATION_INSTRUCTION,
        MsgType::LIST_CANCEL_REQUEST,
        MsgType::LIST_EXECUTE,
        MsgType::LIST_STATUS_REQUEST,
        MsgType::LIST_STATUS,
        MsgType::ALLOCATION_INSTRUCTION_ACK,
        MsgType::DONT_KNOW_TRADE,
        MsgType::QUOTE_REQUEST,
        MsgType::QUOTE,
        MsgType::SETTLEMENT_INSTRUCTIONS,
        MsgType::MARKET_DATA_REQUEST,
        MsgType::MARKET_DATA_SNAPSHOT_FULL_REFRESH,
        MsgType::MARKET_DATA_INCREMENTAL_REFRESH,
        MsgType::MARKET_DATA_REQUEST_REJECT,
        MsgType::QUOTE_CANCEL,
        MsgType::QUOTE_STATUS_REQUEST,
        MsgType::MASS_QUOTE_ACKNOWLEDGEMENT,
        MsgType::SECURITY_DEFINITION_REQUEST,
        MsgType::SECURITY_DEFINITION,
        MsgType::SECURITY_STATUS_REQUEST,
        MsgType::SECURITY_STATUS,
        MsgType::TRADING_SESSION_STATUS_REQUEST,
        MsgType::TRADING_SESSION_STATUS,
        MsgType::MASS_QUOTE,
        MsgType::BUSINESS_MESSAGE_REJECT,
        MsgType::BID_REQUEST,
        MsgType::BID_RESPONSE,
        MsgType::LIST_STRIKE_PRICE,
        MsgType::XML_MESSAGE,
        MsgType::REGISTRATION_INSTRUCTIONS,
        MsgType::REGISTRATION_INSTRUCTIONS_RESPONSE,
        MsgType::ORDER_MASS_CANCEL_REQUEST,
        MsgType::ORDER_MASS_CANCEL_REPORT,
        MsgType::NEW_ORDER_s,
        MsgType::CROSS_ORDER_CANCEL_REPLACE_REQUEST,
        MsgType::CROSS_ORDER_CANCEL_REQUEST,
        MsgType::SECURITY_TYPE_REQUEST,
        MsgType::SECURITY_TYPES,
        MsgType::SECURITY_LIST_REQUEST,
        MsgType::SECURITY_LIST,
        MsgType::DERIVATIVE_SECURITY_LIST_REQUEST,
        MsgType::DERIVATIVE_SECURITY_LIST,
        MsgType::NEW_ORDER_AB,
        MsgType::MULTILEG_ORDER_CANCEL_REPLACE,
        MsgType::TRADE_CAPTURE_REPORT_REQUEST,
        MsgType::TRADE_CAPTURE_REPORT,
        MsgType::ORDER_MASS_STATUS_REQUEST,
        MsgType::QUOTE_REQUEST_REJECT,
        MsgType::RFQ_REQUEST,
        MsgType::QUOTE_STATUS_REPORT,
        MsgType::QUOTE_RESPONSE,
        MsgType::CONFIRMATION,
        MsgType::POSITION_MAINTENANCE_REQUEST,
        MsgType::POSITION_MAINTENANCE_REPORT,
        MsgType::REQUEST_FOR_POSITIONS,
        MsgType::REQUEST_FOR_POSITIONS_ACK,
        MsgType::POSITION_REPORT,
        MsgType::TRADE_CAPTURE_REPORT_REQUEST_ACK,
        MsgType::TRADE_CAPTURE_REPORT_ACK,
        MsgType::ALLOCATION_REPORT,
        MsgType::ALLOCATION_REPORT_ACK,
        MsgType::CONFIRMATION_ACK,
        MsgType::SETTLEMENT_INSTRUCTION_REQUEST,
        MsgType::ASSIGNMENT_REPORT,
        MsgType::COLLATERAL_REQUEST,
        MsgType::COLLATERAL_ASSIGNMENT,
        MsgType::COLLATERAL_RESPONSE,
        MsgType::COLLATERAL_REPORT,
        MsgType::COLLATERAL_INQUIRY,
        MsgType::NETWORK_BC,
        MsgType::NETWORK_BD,
        MsgType::USER_REQUEST,
        MsgType::USER_RESPONSE,
        MsgType::COLLATERAL_INQUIRY_ACK,
        MsgType::CONFIRMATION_REQUEST,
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

TEST(FIX4_4_EnumsTest, RoundTrips_AllocStatus) {
    const AllocStatus values[] = {
        AllocStatus::ACCEPTED,
        AllocStatus::BLOCK_LEVEL_REJECT,
        AllocStatus::ACCOUNT_LEVEL_REJECT,
        AllocStatus::RECEIVED,
        AllocStatus::INCOMPLETE,
        AllocStatus::REJECTED_BY_INTERMEDIARY,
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

TEST(FIX4_4_EnumsTest, RoundTrips_AllocRejCode) {
    const AllocRejCode values[] = {
        AllocRejCode::UNKNOWN_ACCOUNT,
        AllocRejCode::INCORRECT_QUANTITY,
        AllocRejCode::INCORRECT_AVERAGE_PRICE,
        AllocRejCode::UNKNOWN_EXECUTING_BROKER_MNEMONIC,
        AllocRejCode::COMMISSION_DIFFERENCE,
        AllocRejCode::UNKNOWN_ORDERID,
        AllocRejCode::UNKNOWN_LISTID,
        AllocRejCode::OTHER,
        AllocRejCode::INCORRECT_ALLOCATED_QUANTITY,
        AllocRejCode::CALCULATION_DIFFERENCE,
        AllocRejCode::UNKNOWN_OR_STALE_EXECID,
        AllocRejCode::MISMATCHED_DATA_VALUE,
        AllocRejCode::UNKNOWN_CLORDID,
        AllocRejCode::WAREHOUSE_REQUEST_REJECTED,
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

TEST(FIX4_4_EnumsTest, RoundTrips_EncryptMethod) {
    const EncryptMethod values[] = {
        EncryptMethod::NONE,
        EncryptMethod::PKCS,
        EncryptMethod::DES,
        EncryptMethod::PKCS_DES,
        EncryptMethod::PGP_DES,
        EncryptMethod::PGP_DES_MD5,
        EncryptMethod::PEM_DES_MD5,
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

TEST(FIX4_4_EnumsTest, RoundTrips_CxlRejReason) {
    const CxlRejReason values[] = {
        CxlRejReason::TOO_LATE_TO_CANCEL,
        CxlRejReason::UNKNOWN_ORDER,
        CxlRejReason::BROKER,
        CxlRejReason::ORDER_ALREADY_IN_PENDING_CANCEL_OR_PENDING_REPLACE_STATUS,
        CxlRejReason::UNABLE_TO_PROCESS_ORDER_MASS_CANCEL_REQUEST,
        CxlRejReason::ORIGORDMODTIME,
        CxlRejReason::DUPLICATE_CLORDID,
        CxlRejReason::OTHER,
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

TEST(FIX4_4_EnumsTest, RoundTrips_OrdRejReason) {
    const OrdRejReason values[] = {
        OrdRejReason::BROKER,
        OrdRejReason::UNKNOWN_SYMBOL,
        OrdRejReason::EXCHANGE_CLOSED,
        OrdRejReason::ORDER_EXCEEDS_LIMIT,
        OrdRejReason::TOO_LATE_TO_ENTER,
        OrdRejReason::UNKNOWN_ORDER,
        OrdRejReason::DUPLICATE_ORDER,
        OrdRejReason::DUPLICATE_OF_A_VERBALLY_COMMUNICATED_ORDER,
        OrdRejReason::STALE_ORDER,
        OrdRejReason::TRADE_ALONG_REQUIRED,
        OrdRejReason::INVALID_INVESTOR_ID,
        OrdRejReason::UNSUPPORTED_ORDER_CHARACTERISTIC12_SURVEILLENCE_OPTION,
        OrdRejReason::INCORRECT_QUANTITY,
        OrdRejReason::INCORRECT_ALLOCATED_QUANTITY,
        OrdRejReason::UNKNOWN_ACCOUNT,
        OrdRejReason::OTHER,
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

TEST(FIX4_4_EnumsTest, RoundTrips_MiscFeeType) {
    const MiscFeeType values[] = {
        MiscFeeType::REGULATORY,
        MiscFeeType::TAX,
        MiscFeeType::LOCAL_COMMISSION,
        MiscFeeType::EXCHANGE_FEES,
        MiscFeeType::STAMP,
        MiscFeeType::LEVY,
        MiscFeeType::OTHER,
        MiscFeeType::MARKUP,
        MiscFeeType::CONSUMPTION_TAX,
        MiscFeeType::PER_TRANSACTION,
        MiscFeeType::CONVERSION,
        MiscFeeType::AGENT,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        MiscFeeType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_MiscFeeType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    MiscFeeType out{};
    EXPECT_FALSE(parse_MiscFeeType(nullptr, out));
    EXPECT_FALSE(parse_MiscFeeType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<MiscFeeType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_SecurityType) {
    const SecurityType values[] = {
        SecurityType::FUTURE,
        SecurityType::OPTION,
        SecurityType::EURO_SUPRANATIONAL_COUPONS,
        SecurityType::FEDERAL_AGENCY_COUPON,
        SecurityType::FEDERAL_AGENCY_DISCOUNT_NOTE,
        SecurityType::PRIVATE_EXPORT_FUNDING,
        SecurityType::USD_SUPRANATIONAL_COUPONS,
        SecurityType::CORPORATE_BOND,
        SecurityType::CORPORATE_PRIVATE_PLACEMENT,
        SecurityType::CONVERTIBLE_BOND,
        SecurityType::DUAL_CURRENCY,
        SecurityType::EURO_CORPORATE_BOND,
        SecurityType::INDEXED_LINKED,
        SecurityType::STRUCTURED_NOTES,
        SecurityType::YANKEE_CORPORATE_BOND,
        SecurityType::FOREIGN_EXCHANGE_CONTRACT,
        SecurityType::COMMON_STOCK,
        SecurityType::PREFERRED_STOCK,
        SecurityType::BRADY_BOND,
        SecurityType::EURO_SOVEREIGNS,
        SecurityType::US_TREASURY_BOND,
        SecurityType::INTEREST_STRIP_FROM_ANY_BOND_OR_NOTE,
        SecurityType::TREASURY_INFLATION_PROTECTED_SECURITIES,
        SecurityType::PRINCIPAL_STRIP_OF_A_CALLABLE_BOND_OR_NOTE,
        SecurityType::PRINCIPAL_STRIP_FROM_A_NON_CALLABLE_BOND_OR_NOTE,
        SecurityType::US_TREASURY_NOTE_UST,
        SecurityType::US_TREASURY_BILL_USTB,
        SecurityType::US_TREASURY_NOTE_TNOTE,
        SecurityType::US_TREASURY_BILL_TBILL,
        SecurityType::REPURCHASE,
        SecurityType::FORWARD,
        SecurityType::BUY_SELLBACK,
        SecurityType::SECURITIES_LOAN,
        SecurityType::SECURITIES_PLEDGE,
        SecurityType::TERM_LOAN,
        SecurityType::REVOLVER_LOAN,
        SecurityType::REVOLVER_TERM_LOAN,
        SecurityType::BRIDGE_LOAN,
        SecurityType::LETTER_OF_CREDIT,
        SecurityType::SWING_LINE_FACILITY,
        SecurityType::DEBTOR_IN_POSSESSION,
        SecurityType::DEFAULTED,
        SecurityType::WITHDRAWN,
        SecurityType::REPLACED,
        SecurityType::MATURED,
        SecurityType::AMENDED_RESTATED,
        SecurityType::RETIRED,
        SecurityType::BANKERS_ACCEPTANCE,
        SecurityType::BANK_NOTES,
        SecurityType::BILL_OF_EXCHANGES,
        SecurityType::CERTIFICATE_OF_DEPOSIT,
        SecurityType::CALL_LOANS,
        SecurityType::COMMERCIAL_PAPER,
        SecurityType::DEPOSIT_NOTES,
        SecurityType::EURO_CERTIFICATE_OF_DEPOSIT,
        SecurityType::EURO_COMMERCIAL_PAPER,
        SecurityType::LIQUIDITY_NOTE,
        SecurityType::MEDIUM_TERM_NOTES,
        SecurityType::OVERNIGHT,
        SecurityType::PROMISSORY_NOTE,
        SecurityType::PLAZOS_FIJOS,
        SecurityType::SHORT_TERM_LOAN_NOTE,
        SecurityType::TIME_DEPOSIT,
        SecurityType::EXTENDED_COMM_NOTE,
        SecurityType::YANKEE_CERTIFICATE_OF_DEPOSIT,
        SecurityType::ASSET_BACKED_SECURITIES,
        SecurityType::CORP_MORTGAGE_BACKED_SECURITIES,
        SecurityType::COLLATERALIZED_MORTGAGE_OBLIGATION,
        SecurityType::IOETTE_MORTGAGE,
        SecurityType::MORTGAGE_BACKED_SECURITIES,
        SecurityType::MORTGAGE_INTEREST_ONLY,
        SecurityType::MORTGAGE_PRINCIPAL_ONLY,
        SecurityType::MORTGAGE_PRIVATE_PLACEMENT,
        SecurityType::MISCELLANEOUS_PASS_THROUGH,
        SecurityType::PFANDBRIEFE,
        SecurityType::TO_BE_ANNOUNCED,
        SecurityType::OTHER_ANTICIPATION_NOTES_BAN_GAN_ETC,
        SecurityType::CERTIFICATE_OF_OBLIGATION,
        SecurityType::CERTIFICATE_OF_PARTICIPATION,
        SecurityType::GENERAL_OBLIGATION_BONDS,
        SecurityType::MANDATORY_TENDER,
        SecurityType::REVENUE_ANTICIPATION_NOTE,
        SecurityType::REVENUE_BONDS,
        SecurityType::SPECIAL_ASSESSMENT,
        SecurityType::SPECIAL_OBLIGATION,
        SecurityType::SPECIAL_TAX,
        SecurityType::TAX_ANTICIPATION_NOTE,
        SecurityType::TAX_ALLOCATION,
        SecurityType::TAX_EXEMPT_COMMERCIAL_PAPER,
        SecurityType::TAX_REVENUE_ANTICIPATION_NOTE,
        SecurityType::VARIABLE_RATE_DEMAND_NOTE,
        SecurityType::WARRANT,
        SecurityType::MUTUAL_FUND,
        SecurityType::MULTI_LEG_INSTRUMENT,
        SecurityType::NO_SECURITY_TYPE,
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

TEST(FIX4_4_EnumsTest, RoundTrips_StandInstDbType) {
    const StandInstDbType values[] = {
        StandInstDbType::OTHER,
        StandInstDbType::DTC_SID,
        StandInstDbType::THOMSON_ALERT,
        StandInstDbType::A_GLOBAL_CUSTODIAN,
        StandInstDbType::ACCOUNTNET,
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

TEST(FIX4_4_EnumsTest, RoundTrips_SettlDeliveryType) {
    const SettlDeliveryType values[] = {
        SettlDeliveryType::VERSUS_PAYMENT_DELIVER,
        SettlDeliveryType::FREE_DELIVER,
        SettlDeliveryType::TRI_PARTY,
        SettlDeliveryType::HOLD_IN_CUSTODY,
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

TEST(FIX4_4_EnumsTest, RoundTrips_AllocLinkType) {
    const AllocLinkType values[] = {
        AllocLinkType::F_X_NETTING,
        AllocLinkType::F_X_SWAP,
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

TEST(FIX4_4_EnumsTest, RoundTrips_PutOrCall) {
    const PutOrCall values[] = {
        PutOrCall::PUT,
        PutOrCall::CALL,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PutOrCall out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PutOrCall(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PutOrCall out{};
    EXPECT_FALSE(parse_PutOrCall(nullptr, out));
    EXPECT_FALSE(parse_PutOrCall("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PutOrCall>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_CoveredOrUncovered) {
    const CoveredOrUncovered values[] = {
        CoveredOrUncovered::COVERED,
        CoveredOrUncovered::UNCOVERED,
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

TEST(FIX4_4_EnumsTest, RoundTrips_AllocHandlInst) {
    const AllocHandlInst values[] = {
        AllocHandlInst::MATCH,
        AllocHandlInst::FORWARD,
        AllocHandlInst::FORWARD_AND_MATCH,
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

TEST(FIX4_4_EnumsTest, RoundTrips_RoutingType) {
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

TEST(FIX4_4_EnumsTest, RoundTrips_StipulationType) {
    const StipulationType values[] = {
        StipulationType::AMT,
        StipulationType::AUTO_REINVESTMENT_AT_RATE_OR_BETTER,
        StipulationType::BANK_QUALIFIED,
        StipulationType::BARGAIN_CONDITIONS_SEE,
        StipulationType::COUPON_RANGE,
        StipulationType::ISO_CURRENCY_CODE,
        StipulationType::CUSTOM_START_END_DATE,
        StipulationType::GEOGRAPHICS_AND_RANGE,
        StipulationType::VALUATION_DISCOUNT,
        StipulationType::INSURED,
        StipulationType::YEAR_OR_YEAR_MONTH_OF_ISSUE,
        StipulationType::ISSUERS_TICKER,
        StipulationType::ISSUE_SIZE_RANGE,
        StipulationType::LOOKBACK_DAYS,
        StipulationType::EXPLICIT_LOT_IDENTIFIER,
        StipulationType::LOT_VARIANCE,
        StipulationType::MATURITY_YEAR_AND_MONTH,
        StipulationType::MATURITY_RANGE,
        StipulationType::MAXIMUM_SUBSTITUTIONS,
        StipulationType::MINIMUM_QUANTITY,
        StipulationType::MINIMUM_INCREMENT,
        StipulationType::MINIMUM_DENOMINATION,
        StipulationType::PAYMENT_FREQUENCY_CALENDAR,
        StipulationType::NUMBER_OF_PIECES,
        StipulationType::POOLS_MAXIMUM,
        StipulationType::POOLS_PER_MILLION,
        StipulationType::POOLS_PER_LOT,
        StipulationType::POOLS_PER_TRADE,
        StipulationType::PRICE_RANGE,
        StipulationType::PRICING_FREQUENCY,
        StipulationType::PRODUCTION_YEAR,
        StipulationType::CALL_PROTECTION,
        StipulationType::PURPOSE,
        StipulationType::BENCHMARK_PRICE_SOURCE,
        StipulationType::RATING_SOURCE_AND_RANGE,
        StipulationType::TYPE_OF_REDEMPTION_VALUES_ARE_NONCALLABLE_CALLABLE_PREFUNDED_ESCROWEDTOMATURITY_PUTABLE_CONVERTIBLE,
        StipulationType::RESTRICTED,
        StipulationType::MARKET_SECTOR,
        StipulationType::SECURITYTYPE_INCLUDED_OR_EXCLUDED,
        StipulationType::STRUCTURE,
        StipulationType::SUBSTITUTIONS_FREQUENCY,
        StipulationType::SUBSTITUTIONS_LEFT,
        StipulationType::FREEFORM_TEXT,
        StipulationType::TRADE_VARIANCE,
        StipulationType::WEIGHTED_AVERAGE_COUPONVALUE_IN_PERCENT,
        StipulationType::WEIGHTED_AVERAGE_LIFE_COUPON_VALUE_IN_PERCENT,
        StipulationType::WEIGHTED_AVERAGE_LOAN_AGE_VALUE_IN_MONTHS,
        StipulationType::WEIGHTED_AVERAGE_MATURITY_VALUE_IN_MONTHS,
        StipulationType::WHOLE_POOL,
        StipulationType::YIELD_RANGE,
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

TEST(FIX4_4_EnumsTest, RoundTrips_YieldType) {
    const YieldType values[] = {
        YieldType::AFTER_TAX_YIELD,
        YieldType::ANNUAL_YIELD,
        YieldType::YIELD_AT_ISSUE,
        YieldType::YIELD_TO_AVERAGE_MATURITY,
        YieldType::BOOK_YIELD,
        YieldType::YIELD_TO_NEXT_CALL,
        YieldType::YIELD_CHANGE_SINCE_CLOSE,
        YieldType::CLOSING_YIELD,
        YieldType::COMPOUND_YIELD,
        YieldType::CURRENT_YIELD,
        YieldType::TRUE_GROSS_YIELD,
        YieldType::GOVERNMENT_EQUIVALENT_YIELD,
        YieldType::YIELD_WITH_INFLATION_ASSUMPTION,
        YieldType::INVERSE_FLOATER_BOND_YIELD,
        YieldType::MOST_RECENT_CLOSING_YIELD,
        YieldType::CLOSING_YIELD_MOST_RECENT_MONTH,
        YieldType::CLOSING_YIELD_MOST_RECENT_QUARTER,
        YieldType::CLOSING_YIELD_MOST_RECENT_YEAR,
        YieldType::YIELD_TO_LONGEST_AVERAGE_LIFE,
        YieldType::MARK_TO_MARKET_YIELD,
        YieldType::YIELD_TO_MATURITY,
        YieldType::YIELD_TO_NEXT_REFUND,
        YieldType::OPEN_AVERAGE_YIELD,
        YieldType::YIELD_TO_NEXT_PUT,
        YieldType::PREVIOUS_CLOSE_YIELD,
        YieldType::PROCEEDS_YIELD,
        YieldType::SEMI_ANNUAL_YIELD,
        YieldType::YIELD_TO_SHORTEST_AVERAGE_LIFE,
        YieldType::SIMPLE_YIELD,
        YieldType::TAX_EQUIVALENT_YIELD,
        YieldType::YIELD_TO_TENDER_DATE,
        YieldType::TRUE_YIELD,
        YieldType::YIELD_VALUE_OF_1_32,
        YieldType::YIELD_TO_WORST,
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

TEST(FIX4_4_EnumsTest, RoundTrips_MDUpdateType) {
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

TEST(FIX4_4_EnumsTest, RoundTrips_QuoteStatus) {
    const QuoteStatus values[] = {
        QuoteStatus::ACCEPTED,
        QuoteStatus::CANCELED_FOR_SYMBOL,
        QuoteStatus::CANCELED_FOR_SECURITY_TYPE,
        QuoteStatus::CANCELED_FOR_UNDERLYING,
        QuoteStatus::CANCELED_ALL,
        QuoteStatus::REJECTED,
        QuoteStatus::REMOVED_FROM_MARKET,
        QuoteStatus::EXPIRED,
        QuoteStatus::QUERY,
        QuoteStatus::QUOTE_NOT_FOUND,
        QuoteStatus::PENDING,
        QuoteStatus::PASS,
        QuoteStatus::LOCKED_MARKET_WARNING,
        QuoteStatus::CROSS_MARKET_WARNING,
        QuoteStatus::CANCELED_DUE_TO_LOCK_MARKET,
        QuoteStatus::CANCELED_DUE_TO_CROSS_MARKET,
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

TEST(FIX4_4_EnumsTest, RoundTrips_QuoteCancelType) {
    const QuoteCancelType values[] = {
        QuoteCancelType::CANCEL_FOR_SYMBOL,
        QuoteCancelType::CANCEL_FOR_SECURITY_TYPE,
        QuoteCancelType::CANCEL_FOR_UNDERLYING_SYMBOL,
        QuoteCancelType::CANCEL_ALL_QUOTES,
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

TEST(FIX4_4_EnumsTest, RoundTrips_QuoteRejectReason) {
    const QuoteRejectReason values[] = {
        QuoteRejectReason::UNKNOWN_SYMBOL,
        QuoteRejectReason::EXCHANGE,
        QuoteRejectReason::QUOTE_REQUEST_EXCEEDS_LIMIT,
        QuoteRejectReason::TOO_LATE_TO_ENTER,
        QuoteRejectReason::UNKNOWN_QUOTE,
        QuoteRejectReason::DUPLICATE_QUOTE,
        QuoteRejectReason::INVALID_BID_ASK_SPREAD,
        QuoteRejectReason::INVALID_PRICE,
        QuoteRejectReason::NOT_AUTHORIZED_TO_QUOTE_SECURITY,
        QuoteRejectReason::OTHER,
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

TEST(FIX4_4_EnumsTest, RoundTrips_QuoteResponseLevel) {
    const QuoteResponseLevel values[] = {
        QuoteResponseLevel::NO_ACKNOWLEDGEMENT,
        QuoteResponseLevel::ACKNOWLEDGE_ONLY_NEGATIVE_OR_ERRONEOUS_QUOTES,
        QuoteResponseLevel::ACKNOWLEDGE_EACH_QUOTE_MESSAGES,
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

TEST(FIX4_4_EnumsTest, RoundTrips_QuoteRequestType) {
    const QuoteRequestType values[] = {
        QuoteRequestType::MANUAL,
        QuoteRequestType::AUTOMATIC,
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

TEST(FIX4_4_EnumsTest, RoundTrips_SecurityRequestType) {
    const SecurityRequestType values[] = {
        SecurityRequestType::REQUEST_SECURITY_IDENTITY_AND_SPECIFICATIONS,
        SecurityRequestType::REQUEST_SECURITY_IDENTITY_FOR_THE_SPECIFICATIONS_PROVIDED,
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

TEST(FIX4_4_EnumsTest, RoundTrips_SecurityResponseType) {
    const SecurityResponseType values[] = {
        SecurityResponseType::ACCEPT_SECURITY_PROPOSAL_AS_IS,
        SecurityResponseType::ACCEPT_SECURITY_PROPOSAL_WITH_REVISIONS_AS_INDICATED_IN_THE_MESSAGE,
        SecurityResponseType::REJECT_SECURITY_PROPOSAL,
        SecurityResponseType::CAN_NOT_MATCH_SELECTION_CRITERIA,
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

TEST(FIX4_4_EnumsTest, RoundTrips_SecurityTradingStatus) {
    const SecurityTradingStatus values[] = {
        SecurityTradingStatus::OPENING_DELAY,
        SecurityTradingStatus::TRADING_HALT,
        SecurityTradingStatus::RESUME,
        SecurityTradingStatus::NO_OPEN_NO_RESUME,
        SecurityTradingStatus::PRICE_INDICATION,
        SecurityTradingStatus::TRADING_RANGE_INDICATION,
        SecurityTradingStatus::MARKET_IMBALANCE_BUY,
        SecurityTradingStatus::MARKET_IMBALANCE_SELL,
        SecurityTradingStatus::MARKET_ON_CLOSE_IMBALANCE_BUY,
        SecurityTradingStatus::MARKET_ON_CLOSE_IMBALANCE_SELL,
        SecurityTradingStatus::NO_MARKET_IMBALANCE,
        SecurityTradingStatus::NO_MARKET_ON_CLOSE_IMBALANCE,
        SecurityTradingStatus::ITS_PRE_OPENING,
        SecurityTradingStatus::NEW_PRICE_INDICATION,
        SecurityTradingStatus::TRADE_DISSEMINATION_TIME,
        SecurityTradingStatus::READY_TO_TRADE,
        SecurityTradingStatus::NOT_AVAILABLE_FOR_TRADING,
        SecurityTradingStatus::NOT_TRADED_ON_THIS_MARKET,
        SecurityTradingStatus::UNKNOWN_OR_INVALID,
        SecurityTradingStatus::PRE_OPEN,
        SecurityTradingStatus::OPENING_ROTATION,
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

TEST(FIX4_4_EnumsTest, RoundTrips_Adjustment) {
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

TEST(FIX4_4_EnumsTest, RoundTrips_TradSesMethod) {
    const TradSesMethod values[] = {
        TradSesMethod::ELECTRONIC,
        TradSesMethod::OPEN_OUTCRY,
        TradSesMethod::TWO_PARTY,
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

TEST(FIX4_4_EnumsTest, RoundTrips_TradSesMode) {
    const TradSesMode values[] = {
        TradSesMode::TESTING,
        TradSesMode::SIMULATED,
        TradSesMode::PRODUCTION,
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

TEST(FIX4_4_EnumsTest, RoundTrips_TradSesStatus) {
    const TradSesStatus values[] = {
        TradSesStatus::UNKNOWN,
        TradSesStatus::HALTED,
        TradSesStatus::OPEN,
        TradSesStatus::CLOSED,
        TradSesStatus::PRE_OPEN,
        TradSesStatus::PRE_CLOSE,
        TradSesStatus::REQUEST_REJECTED,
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

TEST(FIX4_4_EnumsTest, RoundTrips_MessageEncoding) {
    const MessageEncoding values[] = {
        MessageEncoding::JIS,
        MessageEncoding::EUC,
        MessageEncoding::FOR_USING_SJIS,
        MessageEncoding::UNICODE,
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

TEST(FIX4_4_EnumsTest, RoundTrips_SessionRejectReason) {
    const SessionRejectReason values[] = {
        SessionRejectReason::INVALID_TAG_NUMBER,
        SessionRejectReason::REQUIRED_TAG_MISSING,
        SessionRejectReason::TAG_NOT_DEFINED_FOR_THIS_MESSAGE_TYPE,
        SessionRejectReason::UNDEFINED_TAG,
        SessionRejectReason::TAG_SPECIFIED_WITHOUT_A_VALUE,
        SessionRejectReason::VALUE_IS_INCORRECT,
        SessionRejectReason::INCORRECT_DATA_FORMAT_FOR_VALUE,
        SessionRejectReason::DECRYPTION_PROBLEM,
        SessionRejectReason::SIGNATURE_PROBLEM,
        SessionRejectReason::COMPID_PROBLEM,
        SessionRejectReason::SENDINGTIME_ACCURACY_PROBLEM,
        SessionRejectReason::INVALID_MSGTYPE,
        SessionRejectReason::XML_VALIDATION_ERROR,
        SessionRejectReason::TAG_APPEARS_MORE_THAN_ONCE,
        SessionRejectReason::TAG_SPECIFIED_OUT_OF_REQUIRED_ORDER,
        SessionRejectReason::REPEATING_GROUP_FIELDS_OUT_OF_ORDER,
        SessionRejectReason::INCORRECT_NUMINGROUP_COUNT_FOR_REPEATING_GROUP,
        SessionRejectReason::NON_DATA_VALUE_INCLUDES_FIELD_DELIMITER,
        SessionRejectReason::OTHER,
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

TEST(FIX4_4_EnumsTest, RoundTrips_ExecRestatementReason) {
    const ExecRestatementReason values[] = {
        ExecRestatementReason::GT_CORPORATE_ACTION,
        ExecRestatementReason::GT_RENEWAL,
        ExecRestatementReason::VERBAL_CHANGE,
        ExecRestatementReason::REPRICING_OF_ORDER,
        ExecRestatementReason::BROKER_OPTION,
        ExecRestatementReason::PARTIAL_DECLINE_OF_ORDERQTY,
        ExecRestatementReason::CANCEL_ON_TRADING_HALT,
        ExecRestatementReason::CANCEL_ON_SYSTEM_FAILURE,
        ExecRestatementReason::MARKET,
        ExecRestatementReason::CANCELED_NOT_BEST,
        ExecRestatementReason::WAREHOUSE_RECAP,
        ExecRestatementReason::OTHER,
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

TEST(FIX4_4_EnumsTest, RoundTrips_BusinessRejectReason) {
    const BusinessRejectReason values[] = {
        BusinessRejectReason::OTHER,
        BusinessRejectReason::UNKOWN_ID,
        BusinessRejectReason::UNKNOWN_SECURITY,
        BusinessRejectReason::UNSUPPORTED_MESSAGE_TYPE,
        BusinessRejectReason::APPLICATION_NOT_AVAILABLE,
        BusinessRejectReason::CONDITIONALLY_REQUIRED_FIELD_MISSING,
        BusinessRejectReason::NOT_AUTHORIZED,
        BusinessRejectReason::DELIVERTO_FIRM_NOT_AVAILABLE_AT_THIS_TIME,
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

TEST(FIX4_4_EnumsTest, RoundTrips_BidType) {
    const BidType values[] = {
        BidType::NON_DISCLOSED_STYLE,
        BidType::DISCLOSED_STYLE,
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

TEST(FIX4_4_EnumsTest, RoundTrips_BidDescriptorType) {
    const BidDescriptorType values[] = {
        BidDescriptorType::SECTOR,
        BidDescriptorType::COUNTRY,
        BidDescriptorType::INDEX,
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

TEST(FIX4_4_EnumsTest, RoundTrips_SideValueInd) {
    const SideValueInd values[] = {
        SideValueInd::SIDEVALUE1,
        SideValueInd::SIDEVALUE_2,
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

TEST(FIX4_4_EnumsTest, RoundTrips_LiquidityIndType) {
    const LiquidityIndType values[] = {
        LiquidityIndType::V_5DAY_MOVING_AVERAGE,
        LiquidityIndType::V_20_DAY_MOVING_AVERAGE,
        LiquidityIndType::NORMAL_MARKET_SIZE,
        LiquidityIndType::OTHER,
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

TEST(FIX4_4_EnumsTest, RoundTrips_ProgRptReqs) {
    const ProgRptReqs values[] = {
        ProgRptReqs::BUYSIDE_EXPLICITLY_REQUESTS_STATUS_USING_STATUSREQUEST,
        ProgRptReqs::SELLSIDE_PERIODICALLY_SENDS_STATUS_USING_LISTSTATUS_PERIOD_OPTIONALLY_SPECIFIED_IN_PROGRESSPERIOD,
        ProgRptReqs::REAL_TIME_EXECUTION_REPORTS,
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

TEST(FIX4_4_EnumsTest, RoundTrips_IncTaxInd) {
    const IncTaxInd values[] = {
        IncTaxInd::NET,
        IncTaxInd::GROSS,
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

TEST(FIX4_4_EnumsTest, RoundTrips_PriceType) {
    const PriceType values[] = {
        PriceType::PERCENTAGE,
        PriceType::PER_UNIT,
        PriceType::FIXED_AMOUNT,
        PriceType::DISCOUNT_PERCENTAGE_POINTS_BELOW_PAR,
        PriceType::PREMIUM_PERCENTAGE_POINTS_OVER_PAR,
        PriceType::SPREAD,
        PriceType::TED_PRICE,
        PriceType::TED_YIELD,
        PriceType::YIELD,
        PriceType::FIXED_CABINET_TRADE_PRICE,
        PriceType::VARIABLE_CABINET_TRADE_PRICE,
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

TEST(FIX4_4_EnumsTest, RoundTrips_GTBookingInst) {
    const GTBookingInst values[] = {
        GTBookingInst::BOOK_OUT_ALL_TRADES_ON_DAY_OF_EXECUTION,
        GTBookingInst::ACCUMULATE_EXECUTIONS_UNTIL_ORDER_IS_FILLED_OR_EXPIRES,
        GTBookingInst::ACCUMULATE_UNTIL_VERBALLY_NOTIFIED_OTHERWISE,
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

TEST(FIX4_4_EnumsTest, RoundTrips_ListStatusType) {
    const ListStatusType values[] = {
        ListStatusType::ACK,
        ListStatusType::RESPONSE,
        ListStatusType::TIMED,
        ListStatusType::EXECSTARTED,
        ListStatusType::ALLDONE,
        ListStatusType::ALERT,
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

TEST(FIX4_4_EnumsTest, RoundTrips_NetGrossInd) {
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

TEST(FIX4_4_EnumsTest, RoundTrips_ListOrderStatus) {
    const ListOrderStatus values[] = {
        ListOrderStatus::INBIDDINGPROCESS,
        ListOrderStatus::RECEIVEDFOREXECUTION,
        ListOrderStatus::EXECUTING,
        ListOrderStatus::CANCELING,
        ListOrderStatus::ALERT,
        ListOrderStatus::ALL_DONE,
        ListOrderStatus::REJECT,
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

TEST(FIX4_4_EnumsTest, RoundTrips_PartyRole) {
    const PartyRole values[] = {
        PartyRole::EXECUTING_FIRM,
        PartyRole::BROKER_OF_CREDIT,
        PartyRole::CLIENT_ID,
        PartyRole::CLEARING_FIRM,
        PartyRole::INVESTOR_ID,
        PartyRole::INTRODUCING_FIRM,
        PartyRole::ENTERING_FIRM,
        PartyRole::LOCATE_LENDING_FIRM,
        PartyRole::FUND_MANAGER_CLIENT_ID,
        PartyRole::SETTLEMENT_LOCATION,
        PartyRole::ORDER_ORIGINATION_TRADER,
        PartyRole::EXECUTING_TRADER,
        PartyRole::ORDER_ORIGINATION_FIRM,
        PartyRole::GIVEUP_CLEARING_FIRM,
        PartyRole::CORRESPONDANT_CLEARING_FIRM,
        PartyRole::EXECUTING_SYSTEM,
        PartyRole::CONTRA_FIRM,
        PartyRole::CONTRA_CLEARING_FIRM,
        PartyRole::SPONSORING_FIRM,
        PartyRole::UNDERLYING_CONTRA_FIRM,
        PartyRole::CLEARING_ORGANIZATION,
        PartyRole::EXCHANGE,
        PartyRole::CUSTOMER_ACCOUNT,
        PartyRole::CORRESPONDENT_CLEARING_ORGANIZATION,
        PartyRole::CORRESPONDENT_BROKER,
        PartyRole::BUYER_SELLER,
        PartyRole::CUSTODIAN,
        PartyRole::INTERMEDIARY,
        PartyRole::AGENT,
        PartyRole::SUB_CUSTODIAN,
        PartyRole::BENEFICIARY,
        PartyRole::INTERESTED_PARTY,
        PartyRole::REGULATORY_BODY,
        PartyRole::LIQUIDITY_PROVIDER,
        PartyRole::ENTERING_TRADER,
        PartyRole::CONTRA_TRADER,
        PartyRole::POSITION_ACCOUNT,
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

TEST(FIX4_4_EnumsTest, RoundTrips_Product) {
    const Product values[] = {
        Product::AGENCY,
        Product::COMMODITY,
        Product::CORPORATE,
        Product::CURRENCY,
        Product::EQUITY,
        Product::GOVERNMENT,
        Product::INDEX,
        Product::LOAN,
        Product::MONEYMARKET,
        Product::MORTGAGE,
        Product::MUNICIPAL,
        Product::OTHER,
        Product::FINANCING,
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

TEST(FIX4_4_EnumsTest, RoundTrips_DistribPaymentMethod) {
    const DistribPaymentMethod values[] = {
        DistribPaymentMethod::CREST,
        DistribPaymentMethod::NSCC,
        DistribPaymentMethod::EUROCLEAR,
        DistribPaymentMethod::CLEARSTREAM,
        DistribPaymentMethod::CHEQUE,
        DistribPaymentMethod::TELEGRAPHIC_TRANSFER,
        DistribPaymentMethod::FEDWIRE,
        DistribPaymentMethod::DIRECT_CREDIT,
        DistribPaymentMethod::ACH_CREDIT,
        DistribPaymentMethod::BPAY,
        DistribPaymentMethod::HIGH_VALUE_CLEARING_SYSTEM,
        DistribPaymentMethod::REINVEST_IN_FUND,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        DistribPaymentMethod out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_DistribPaymentMethod(s, out));
            EXPECT_EQ(out, v);
        }
    }
    DistribPaymentMethod out{};
    EXPECT_FALSE(parse_DistribPaymentMethod(nullptr, out));
    EXPECT_FALSE(parse_DistribPaymentMethod("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<DistribPaymentMethod>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_PaymentMethod) {
    const PaymentMethod values[] = {
        PaymentMethod::CREST,
        PaymentMethod::NSCC,
        PaymentMethod::EUROCLEAR,
        PaymentMethod::CLEARSTREAM,
        PaymentMethod::CHEQUE,
        PaymentMethod::TELEGRAPHIC_TRANSFER,
        PaymentMethod::FEDWIRE,
        PaymentMethod::DEBIT_CARD,
        PaymentMethod::DIRECT_DEBIT,
        PaymentMethod::DIRECT_CREDIT,
        PaymentMethod::CREDIT_CARD,
        PaymentMethod::ACH_DEBIT,
        PaymentMethod::ACH_CREDIT,
        PaymentMethod::BPAY,
        PaymentMethod::HIGH_VALUE_CLEARING_SYSTEM,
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

TEST(FIX4_4_EnumsTest, RoundTrips_TaxAdvantageType) {
    const TaxAdvantageType values[] = {
        TaxAdvantageType::NONE_NOT_APPLICABLE,
        TaxAdvantageType::MAXI_ISA,
        TaxAdvantageType::TESSA,
        TaxAdvantageType::MINI_CASH_ISA,
        TaxAdvantageType::MINI_STOCKS_AND_SHARES_ISA,
        TaxAdvantageType::MINI_INSURANCE_ISA,
        TaxAdvantageType::CURRENT_YEAR_PAYMENT,
        TaxAdvantageType::PRIOR_YEAR_PAYMENT,
        TaxAdvantageType::ASSET_TRANSFER,
        TaxAdvantageType::EMPLOYEE,
        TaxAdvantageType::EMPLOYEE_CURRENT_YEAR,
        TaxAdvantageType::EMPLOYER,
        TaxAdvantageType::EMPLOYER_CURRENT_YEAR,
        TaxAdvantageType::NON_FUND_PROTOTYPE_IRA,
        TaxAdvantageType::NON_FUND_QUALIFIED_PLAN,
        TaxAdvantageType::DEFINED_CONTRIBUTION_PLAN,
        TaxAdvantageType::INDIVIDUAL_RETIREMENT_ACCOUNT,
        TaxAdvantageType::INDIVIDUAL_RETIREMENT_ACCOUNT_ROLLOVER,
        TaxAdvantageType::KEOGH,
        TaxAdvantageType::PROFIT_SHARING_PLAN,
        TaxAdvantageType::V_401K,
        TaxAdvantageType::SELF_DIRECTED_IRA,
        TaxAdvantageType::V_403,
        TaxAdvantageType::V_457,
        TaxAdvantageType::ROTH_IRA_24,
        TaxAdvantageType::ROTH_IRA_25,
        TaxAdvantageType::ROTH_CONVERSION_IRA_26,
        TaxAdvantageType::ROTH_CONVERSION_IRA_27,
        TaxAdvantageType::EDUCATION_IRA_28,
        TaxAdvantageType::EDUCATION_IRA_29,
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

TEST(FIX4_4_EnumsTest, RoundTrips_RegistRejReasonCode) {
    const RegistRejReasonCode values[] = {
        RegistRejReasonCode::INVALID_UNACCEPTABLE_ACCOUNT_TYPE,
        RegistRejReasonCode::INVALID_UNACCEPTABLE_TAX_EXEMPT_TYPE,
        RegistRejReasonCode::INVALID_UNACCEPTABLE_OWNERSHIP_TYPE,
        RegistRejReasonCode::INVALID_UNACCEPTABLE_NO_REG_DETLS,
        RegistRejReasonCode::INVALID_UNACCEPTABLE_REG_SEQ_NO,
        RegistRejReasonCode::INVALID_UNACCEPTABLE_REG_DTLS,
        RegistRejReasonCode::INVALID_UNACCEPTABLE_MAILING_DTLS,
        RegistRejReasonCode::INVALID_UNACCEPTABLE_MAILING_INST,
        RegistRejReasonCode::INVALID_UNACCEPTABLE_INVESTOR_ID,
        RegistRejReasonCode::INVALID_UNACCEPTABLE_INVESTOR_ID_SOURCE,
        RegistRejReasonCode::INVALID_UNACCEPTABLE_DATE_OF_BIRTH,
        RegistRejReasonCode::INVALID_UNACCEPTABLE_INVESTOR_COUNTRY_OF_RESIDENCE,
        RegistRejReasonCode::INVALID_UNACCEPTABLE_NODISTRIBINSTNS,
        RegistRejReasonCode::INVALID_UNACCEPTABLE_DISTRIB_PERCENTAGE,
        RegistRejReasonCode::INVALID_UNACCEPTABLE_DISTRIB_PAYMENT_METHOD,
        RegistRejReasonCode::INVALID_UNACCEPTABLE_CASH_DISTRIB_AGENT_ACCT_NAME,
        RegistRejReasonCode::INVALID_UNACCEPTABLE_CASH_DISTRIB_AGENT_CODE,
        RegistRejReasonCode::INVALID_UNACCEPTABLE_CASH_DISTRIB_AGENT_ACCT_NUM,
        RegistRejReasonCode::OTHER,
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

TEST(FIX4_4_EnumsTest, RoundTrips_ContAmtType) {
    const ContAmtType values[] = {
        ContAmtType::COMMISSION_AMOUNT,
        ContAmtType::COMMISSION,
        ContAmtType::INITIAL_CHARGE_AMOUNT,
        ContAmtType::INITIAL_CHARGE,
        ContAmtType::DISCOUNT_AMOUNT,
        ContAmtType::DISCOUNT,
        ContAmtType::DILUTION_LEVY_AMOUNT,
        ContAmtType::DILUTION_LEVY,
        ContAmtType::EXIT_CHARGE_AMOUNT,
        ContAmtType::EXIT_CHARGE,
        ContAmtType::FUND_BASED_RENEWAL_COMMISSION,
        ContAmtType::PROJECTED_FUND_VALUE,
        ContAmtType::FUND_BASED_RENEWAL_COMMISSION_AMOUNT_13,
        ContAmtType::FUND_BASED_RENEWAL_COMMISSION_AMOUNT_14,
        ContAmtType::NET_SETTLEMENT_AMOUNT,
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

TEST(FIX4_4_EnumsTest, RoundTrips_OwnerType) {
    const OwnerType values[] = {
        OwnerType::INDIVIDUAL_INVESTOR,
        OwnerType::PUBLIC_COMPANY,
        OwnerType::PRIVATE_COMPANY,
        OwnerType::INDIVIDUAL_TRUSTEE,
        OwnerType::COMPANY_TRUSTEE,
        OwnerType::PENSION_PLAN,
        OwnerType::CUSTODIAN_UNDER_GIFTS_TO_MINORS_ACT,
        OwnerType::TRUSTS,
        OwnerType::FIDUCIARIES,
        OwnerType::NETWORKING_SUB_ACCOUNT,
        OwnerType::NON_PROFIT_ORGANIZATION,
        OwnerType::CORPORATE_BODY,
        OwnerType::NOMINEE,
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

TEST(FIX4_4_EnumsTest, RoundTrips_MassCancelRejectReason) {
    const MassCancelRejectReason values[] = {
        MassCancelRejectReason::MASS_CANCEL_NOT_SUPPORTED,
        MassCancelRejectReason::INVALID_OR_UNKNOWN_SECURITY,
        MassCancelRejectReason::INVALID_OR_UNKNOWN_UNDERLYING,
        MassCancelRejectReason::INVALID_OR_UNKNOWN_PRODUCT,
        MassCancelRejectReason::INVALID_OR_UNKNOWN_CFICODE,
        MassCancelRejectReason::INVALID_OR_UNKNOWN_SECURITY_TYPE,
        MassCancelRejectReason::INVALID_OR_UNKNOWN_TRADING_SESSION,
        MassCancelRejectReason::OTHER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        MassCancelRejectReason out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_MassCancelRejectReason(s, out));
            EXPECT_EQ(out, v);
        }
    }
    MassCancelRejectReason out{};
    EXPECT_FALSE(parse_MassCancelRejectReason(nullptr, out));
    EXPECT_FALSE(parse_MassCancelRejectReason("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<MassCancelRejectReason>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_QuoteType) {
    const QuoteType values[] = {
        QuoteType::INDICATIVE,
        QuoteType::TRADEABLE,
        QuoteType::RESTRICTED_TRADEABLE,
        QuoteType::COUNTER,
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

TEST(FIX4_4_EnumsTest, RoundTrips_CrossType) {
    const CrossType values[] = {
        CrossType::CROSS_TRADE_WHICH_IS_EXECUTED_COMPLETELY_OR_NOT_BOTH_SIDES_ARE_TREATED_IN_THE_SAME_MANNER_THIS_IS_EQUIVALENT_TO_AN_ALL_OR_NONE,
        CrossType::CROSS_TRADE_WHICH_IS_EXECUTED_PARTIALLY_AND_THE_REST_IS_CANCELLED_ONE_SIDE_IS_FULLY_EXECUTED_THE_OTHER_SIDE_IS_PARTIALLY_EXECUTED_WITH_THE_REMAINDER_BEING_CANCELLED_THIS_IS_EQUIVALENT_TO_AN_IMMEDIATE_OR_CANCEL_ON_THE_OTHER_SIDE_NOTE_THE_CROSSPRIORITZATION,
        CrossType::CROSS_TRADE_WHICH_IS_PARTIALLY_EXECUTED_WITH_THE_UNFILLED_PORTIONS_REMAINING_ACTIVE_ONE_SIDE_OF_THE_CROSS_IS_FULLY_EXECUTED,
        CrossType::CROSS_TRADE_IS_EXECUTED_WITH_EXISTING_ORDERS_WITH_THE_SAME_PRICE_IN_THE_CASE_OTHER_ORDERS_EXIST_WITH_THE_SAME_PRICE_THE_QUANTITY_OF_THE_CROSS_IS_EXECUTED_AGAINST_THE_EXISTING_ORDERS_AND_QUOTES_THE_REMAINDER_OF_THE_CROSS_IS_EXECUTED_AGAINST_THE_OTHER_SIDE_OF_THE_CROSS_THE_TWO_SIDES_POTENTIALLY_HAVE_DIFFERENT_QUANTITIES,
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

TEST(FIX4_4_EnumsTest, RoundTrips_CrossPrioritization) {
    const CrossPrioritization values[] = {
        CrossPrioritization::NONE,
        CrossPrioritization::BUY_SIDE_IS_PRIORITIZED,
        CrossPrioritization::SELL_SIDE_IS_PRIORITIZED,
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

TEST(FIX4_4_EnumsTest, RoundTrips_NoSides) {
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

TEST(FIX4_4_EnumsTest, RoundTrips_SecurityListRequestType) {
    const SecurityListRequestType values[] = {
        SecurityListRequestType::SYMBOL,
        SecurityListRequestType::SECURITYTYPE_AND_OR_CFICODE,
        SecurityListRequestType::PRODUCT,
        SecurityListRequestType::TRADINGSESSIONID,
        SecurityListRequestType::ALL_SECURITIES,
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

TEST(FIX4_4_EnumsTest, RoundTrips_SecurityRequestResult) {
    const SecurityRequestResult values[] = {
        SecurityRequestResult::VALID_REQUEST,
        SecurityRequestResult::INVALID_OR_UNSUPPORTED_REQUEST,
        SecurityRequestResult::NO_INSTRUMENTS_FOUND_THAT_MATCH_SELECTION_CRITERIA,
        SecurityRequestResult::NOT_AUTHORIZED_TO_RETRIEVE_INSTRUMENT_DATA,
        SecurityRequestResult::INSTRUMENT_DATA_TEMPORARILY_UNAVAILABLE,
        SecurityRequestResult::REQUEST_FOR_INSTRUMENT_DATA_NOT_SUPPORTED,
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

TEST(FIX4_4_EnumsTest, RoundTrips_MultiLegRptTypeReq) {
    const MultiLegRptTypeReq values[] = {
        MultiLegRptTypeReq::REPORT_BY_MULITLEG_SECURITY_ONLY,
        MultiLegRptTypeReq::REPORT_BY_MULTILEG_SECURITY_AND_BY_INSTRUMENT_LEGS_BELONGING_TO_THE_MULTILEG_SECURITY,
        MultiLegRptTypeReq::REPORT_BY_INSTRUMENT_LEGS_BELONGING_TO_THE_MULTILEG_SECURITY_ONLY,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        MultiLegRptTypeReq out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_MultiLegRptTypeReq(s, out));
            EXPECT_EQ(out, v);
        }
    }
    MultiLegRptTypeReq out{};
    EXPECT_FALSE(parse_MultiLegRptTypeReq(nullptr, out));
    EXPECT_FALSE(parse_MultiLegRptTypeReq("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<MultiLegRptTypeReq>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_TradSesStatusRejReason) {
    const TradSesStatusRejReason values[] = {
        TradSesStatusRejReason::UNKNOWN_OR_INVALID_TRADINGSESSIONID,
        TradSesStatusRejReason::OTHER,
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

TEST(FIX4_4_EnumsTest, RoundTrips_TradeRequestType) {
    const TradeRequestType values[] = {
        TradeRequestType::ALL_TRADES,
        TradeRequestType::MATCHED_TRADES_MATCHING_CRITERIA_PROVIDED_ON_REQUEST,
        TradeRequestType::UNMATCHED_TRADES_THAT_MATCH_CRITERIA,
        TradeRequestType::UNREPORTED_TRADES_THAT_MATCH_CRITERIA,
        TradeRequestType::ADVISORIES_THAT_MATCH_CRITERIA,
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

TEST(FIX4_4_EnumsTest, RoundTrips_MatchType) {
    const MatchType values[] = {
        MatchType::EXACT_MATCH_ON_TRADE_DATE_STOCK_SYMBOL_QUANTITY_PRICE_TRADE_TYPE_AND_SPECIAL_TRADE_INDICATOR_PLUS_FOUR_BADGES_AND_EXECUTION_TIME,
        MatchType::EXACT_MATCH_ON_TRADE_DATE_STOCK_SYMBOL_QUANTITY_PRICE_TRADE_TYPE_AND_SPECIAL_TRADE_INDICATOR_PLUS_FOUR_BADGES,
        MatchType::EXACT_MATCH_ON_TRADE_DATE_STOCK_SYMBOL_QUANTITY_PRICE_TRADE_TYPE_AND_SPECIAL_TRADE_INDICATOR_PLUS_TWO_BADGES_AND_EXECUTION_TIME,
        MatchType::EXACT_MATCH_ON_TRADE_DATE_STOCK_SYMBOL_QUANTITY_PRICE_TRADE_TYPE_AND_SPECIAL_TRADE_INDICATOR_PLUS_TWO_BADGES,
        MatchType::EXACT_MATCH_ON_TRADE_DATE_STOCK_SYMBOL_QUANTITY_PRICE_TRADE_TYPE_AND_SPECIAL_TRADE_INDICATOR_PLUS_EXECUTION_TIME,
        MatchType::COMPARED_RECORDS_RESULTING_FROM_STAMPED_ADVISORIES_OR_SPECIALIST_ACCEPTS_PAIR_OFFS,
        MatchType::SUMMARIZED_MATCH_USING_A1_EXACT_MATCH_CRITERIA_EXCEPT_QUANTITY_IS_SUMMARIZED,
        MatchType::SUMMARIZED_MATCH_USING_A2_EXACT_MATCH_CRITERIA_EXCEPT_QUANTITY_IS_SUMMARIZED,
        MatchType::SUMMARIZED_MATCH_USING_A3_EXACT_MATCH_CRITERIA_EXCEPT_QUANTITY_IS_SUMMARIZED,
        MatchType::SUMMARIZED_MATCH_USING_A4_EXACT_MATCH_CRITERIA_EXCEPT_QUANTITY_IS_SUMMARIZED,
        MatchType::SUMMARIZED_MATCH_USING_A5_EXACT_MATCH_CRITERIA_EXCEPT_QUANTITY_IS_SUMMARIZED,
        MatchType::EXACT_MATCH_ON_TRADE_DATE_STOCK_SYMBOL_QUANTITY_PRICE_TRADE_TYPE_AND_SPECIAL_TRADE_INDICATOR_MINUS_BADGES_AND_TIMES_ACT_M1_MATCH,
        MatchType::SUMMARIZED_MATCH_MINUS_BADGES_AND_TIMES_ACT_M2_MATCH,
        MatchType::OCS_LOCKED_IN_NON_ACT,
        MatchType::ACT_ACCEPTED_TRADE,
        MatchType::ACT_DEFAULT_TRADE,
        MatchType::ACT_DEFAULT_AFTER_M2,
        MatchType::ACT_M6_MATCH,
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

TEST(FIX4_4_EnumsTest, RoundTrips_ClearingInstruction) {
    const ClearingInstruction values[] = {
        ClearingInstruction::PROCESS_NORMALLY,
        ClearingInstruction::EXCLUDE_FROM_ALL_NETTING,
        ClearingInstruction::BILATERAL_NETTING_ONLY,
        ClearingInstruction::EX_CLEARING,
        ClearingInstruction::SPECIAL_TRADE,
        ClearingInstruction::MULTILATERAL_NETTING,
        ClearingInstruction::CLEAR_AGAINST_CENTRAL_COUNTERPARTY,
        ClearingInstruction::EXCLUDE_FROM_CENTRAL_COUNTERPARTY,
        ClearingInstruction::MANUAL_MODE,
        ClearingInstruction::AUTOMATIC_POSTING_MODE,
        ClearingInstruction::AUTOMATIC_GIVE_UP_MODE,
        ClearingInstruction::QUALIFIED_SERVICE_REPRESENTATIVE,
        ClearingInstruction::CUSTOMER_TRADE,
        ClearingInstruction::SELF_CLEARING,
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

TEST(FIX4_4_EnumsTest, RoundTrips_AccountType) {
    const AccountType values[] = {
        AccountType::ACCOUNT_IS_CARRIED_ON_CUSTOMER_SIDE_OF_BOOKS,
        AccountType::ACCOUNT_IS_CARRIED_ON_NON_CUSTOMER_SIDE_OF_BOOKS,
        AccountType::HOUSE_TRADER,
        AccountType::FLOOR_TRADER,
        AccountType::ACCOUNT_IS_CARRIED_ON_NON_CUSTOMER_SIDE_OF_BOOKS_AND_IS_CROSS_MARGINED,
        AccountType::ACCOUNT_IS_HOUSE_TRADER_AND_IS_CROSS_MARGINED,
        AccountType::JOINT_BACKOFFICE_ACCOUNT,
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

TEST(FIX4_4_EnumsTest, RoundTrips_CustOrderCapacity) {
    const CustOrderCapacity values[] = {
        CustOrderCapacity::MEMBER_TRADING_FOR_THEIR_OWN_ACCOUNT,
        CustOrderCapacity::CLEARING_FIRM_TRADING_FOR_ITS_PROPRIETARY_ACCOUNT,
        CustOrderCapacity::MEMBER_TRADING_FOR_ANOTHER_MEMBER,
        CustOrderCapacity::ALL_OTHER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        CustOrderCapacity out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_CustOrderCapacity(s, out));
            EXPECT_EQ(out, v);
        }
    }
    CustOrderCapacity out{};
    EXPECT_FALSE(parse_CustOrderCapacity(nullptr, out));
    EXPECT_FALSE(parse_CustOrderCapacity("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<CustOrderCapacity>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_MassStatusReqType) {
    const MassStatusReqType values[] = {
        MassStatusReqType::STATUS_FOR_ORDERS_FOR_A_SECURITY,
        MassStatusReqType::STATUS_FOR_ORDERS_FOR_AN_UNDERLYING_SECURITY,
        MassStatusReqType::STATUS_FOR_ORDERS_FOR_A_PRODUCT,
        MassStatusReqType::STATUS_FOR_ORDERS_FOR_A_CFICODE,
        MassStatusReqType::STATUS_FOR_ORDERS_FOR_A_SECURITYTYPE,
        MassStatusReqType::STATUS_FOR_ORDERS_FOR_A_TRADING_SESSION,
        MassStatusReqType::STATUS_FOR_ALL_ORDERS,
        MassStatusReqType::STATUS_FOR_ORDERS_FOR_A_PARTYID,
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

TEST(FIX4_4_EnumsTest, RoundTrips_AllocType) {
    const AllocType values[] = {
        AllocType::CALCULATED,
        AllocType::PRELIMINARY,
        AllocType::READY_TO_BOOK,
        AllocType::WAREHOUSE_INSTRUCTION,
        AllocType::REQUEST_TO_INTERMEDIARY,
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

TEST(FIX4_4_EnumsTest, RoundTrips_ClearingFeeIndicator) {
    const ClearingFeeIndicator values[] = {
        ClearingFeeIndicator::CBOE_MEMBER,
        ClearingFeeIndicator::NON_MEMBER_AND_CUSTOMER,
        ClearingFeeIndicator::EQUITY_MEMBER_AND_CLEARING_MEMBER,
        ClearingFeeIndicator::FULL_AND_ASSOCIATE_MEMBER_TRADING_FOR_OWN_ACCOUNT_AND_AS_FLOOR_BROKERS,
        ClearingFeeIndicator::V_106H_AND_106J_FIRMS,
        ClearingFeeIndicator::GIM_IDEM_AND_COM_MEMBERSHIP_INTEREST_HOLDERS,
        ClearingFeeIndicator::LESSEE_AND_106F_EMPLOYEES,
        ClearingFeeIndicator::ALL_OTHER_OWNERSHIP_TYPES,
        ClearingFeeIndicator::V_1ST_YEAR_DELEGATE_TRADING_FOR_HIS_OWN_ACCOUNT,
        ClearingFeeIndicator::V_2ND_YEAR_DELEGATE_TRADING_FOR_HIS_OWN_ACCOUNT,
        ClearingFeeIndicator::V_3RD_YEAR_DELEGATE_TRADING_FOR_HIS_OWN_ACCOUNT,
        ClearingFeeIndicator::V_4TH_YEAR_DELEGATE_TRADING_FOR_HIS_OWN_ACCOUNT,
        ClearingFeeIndicator::V_5TH_YEAR_DELEGATE_TRADING_FOR_HIS_OWN_ACCOUNT,
        ClearingFeeIndicator::V_6TH_YEAR_AND_BEYOND_DELEGATE_TRADING_FOR_HIS_OWN_ACCOUNT,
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

TEST(FIX4_4_EnumsTest, RoundTrips_PriorityIndicator) {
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

TEST(FIX4_4_EnumsTest, RoundTrips_QuoteRequestRejectReason) {
    const QuoteRequestRejectReason values[] = {
        QuoteRequestRejectReason::UNKNOWN_SYMBOL,
        QuoteRequestRejectReason::EXCHANGE,
        QuoteRequestRejectReason::QUOTE_REQUEST_EXCEEDS_LIMIT,
        QuoteRequestRejectReason::TOO_LATE_TO_ENTER,
        QuoteRequestRejectReason::INVALID_PRICE,
        QuoteRequestRejectReason::NOT_AUTHORIZED_TO_REQUEST_QUOTE,
        QuoteRequestRejectReason::NO_MATCH_FOR_INQUIRY,
        QuoteRequestRejectReason::NO_MARKET_FOR_INSTRUMENT,
        QuoteRequestRejectReason::NO_INVENTORY,
        QuoteRequestRejectReason::PASS,
        QuoteRequestRejectReason::OTHER,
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

TEST(FIX4_4_EnumsTest, RoundTrips_AcctIDSource) {
    const AcctIDSource values[] = {
        AcctIDSource::BIC,
        AcctIDSource::SID_CODE,
        AcctIDSource::TFM,
        AcctIDSource::OMGEO,
        AcctIDSource::DTCC_CODE,
        AcctIDSource::OTHER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        AcctIDSource out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_AcctIDSource(s, out));
            EXPECT_EQ(out, v);
        }
    }
    AcctIDSource out{};
    EXPECT_FALSE(parse_AcctIDSource(nullptr, out));
    EXPECT_FALSE(parse_AcctIDSource("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<AcctIDSource>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_ConfirmStatus) {
    const ConfirmStatus values[] = {
        ConfirmStatus::RECEIVED,
        ConfirmStatus::MISMATCHED_ACCOUNT,
        ConfirmStatus::MISSING_SETTLEMENT_INSTRUCTIONS,
        ConfirmStatus::CONFIRMED,
        ConfirmStatus::REQUEST_REJECTED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        ConfirmStatus out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_ConfirmStatus(s, out));
            EXPECT_EQ(out, v);
        }
    }
    ConfirmStatus out{};
    EXPECT_FALSE(parse_ConfirmStatus(nullptr, out));
    EXPECT_FALSE(parse_ConfirmStatus("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<ConfirmStatus>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_ConfirmTransType) {
    const ConfirmTransType values[] = {
        ConfirmTransType::NEW,
        ConfirmTransType::REPLACE,
        ConfirmTransType::CANCEL,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        ConfirmTransType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_ConfirmTransType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    ConfirmTransType out{};
    EXPECT_FALSE(parse_ConfirmTransType(nullptr, out));
    EXPECT_FALSE(parse_ConfirmTransType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<ConfirmTransType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_DeliveryForm) {
    const DeliveryForm values[] = {
        DeliveryForm::BOOKENTRY,
        DeliveryForm::BEARER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        DeliveryForm out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_DeliveryForm(s, out));
            EXPECT_EQ(out, v);
        }
    }
    DeliveryForm out{};
    EXPECT_FALSE(parse_DeliveryForm(nullptr, out));
    EXPECT_FALSE(parse_DeliveryForm("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<DeliveryForm>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_LegSwapType) {
    const LegSwapType values[] = {
        LegSwapType::PAR_FOR_PAR,
        LegSwapType::MODIFIED_DURATION,
        LegSwapType::RISK,
        LegSwapType::PROCEEDS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        LegSwapType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_LegSwapType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    LegSwapType out{};
    EXPECT_FALSE(parse_LegSwapType(nullptr, out));
    EXPECT_FALSE(parse_LegSwapType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<LegSwapType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_QuotePriceType) {
    const QuotePriceType values[] = {
        QuotePriceType::PERCENT,
        QuotePriceType::PER_SHARE,
        QuotePriceType::FIXED_AMOUNT,
        QuotePriceType::DISCOUNT_PERCENTAGE_POINTS_BELOW_PAR,
        QuotePriceType::PREMIUM_PERCENTAGE_POINTS_OVER_PAR,
        QuotePriceType::BASIS_POINTS_RELATIVE_TO_BENCHMARK,
        QuotePriceType::TED_PRICE,
        QuotePriceType::TED_YIELD,
        QuotePriceType::YIELD_SPREAD,
        QuotePriceType::YIELD,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        QuotePriceType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_QuotePriceType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    QuotePriceType out{};
    EXPECT_FALSE(parse_QuotePriceType(nullptr, out));
    EXPECT_FALSE(parse_QuotePriceType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<QuotePriceType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_QuoteRespType) {
    const QuoteRespType values[] = {
        QuoteRespType::HIT_LIFT,
        QuoteRespType::COUNTER,
        QuoteRespType::EXPIRED,
        QuoteRespType::COVER,
        QuoteRespType::DONE_AWAY,
        QuoteRespType::PASS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        QuoteRespType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_QuoteRespType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    QuoteRespType out{};
    EXPECT_FALSE(parse_QuoteRespType(nullptr, out));
    EXPECT_FALSE(parse_QuoteRespType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<QuoteRespType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_PosType) {
    const PosType values[] = {
        PosType::TRANSACTION_QUANTITY,
        PosType::INTRA_SPREAD_QTY,
        PosType::INTER_SPREAD_QTY,
        PosType::END_OF_DAY_QTY,
        PosType::START_OF_DAY_QTY,
        PosType::OPTION_EXERCISE_QTY,
        PosType::OPTION_ASSIGNMENT,
        PosType::TRANSACTION_FROM_EXERCISE,
        PosType::TRANSACTION_FROM_ASSIGNMENT,
        PosType::PIT_TRADE_QTY,
        PosType::TRANSFER_TRADE_QTY,
        PosType::ELECTRONIC_TRADE_QTY,
        PosType::ALLOCATION_TRADE_QTY,
        PosType::ADJUSTMENT_QTY,
        PosType::AS_OF_TRADE_QTY,
        PosType::DELIVERY_QTY,
        PosType::TOTAL_TRANSACTION_QTY,
        PosType::CROSS_MARGIN_QTY,
        PosType::INTEGRAL_SPLIT,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PosType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PosType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PosType out{};
    EXPECT_FALSE(parse_PosType(nullptr, out));
    EXPECT_FALSE(parse_PosType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PosType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_PosQtyStatus) {
    const PosQtyStatus values[] = {
        PosQtyStatus::SUBMITTED,
        PosQtyStatus::ACCEPTED,
        PosQtyStatus::REJECTED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PosQtyStatus out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PosQtyStatus(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PosQtyStatus out{};
    EXPECT_FALSE(parse_PosQtyStatus(nullptr, out));
    EXPECT_FALSE(parse_PosQtyStatus("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PosQtyStatus>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_PosAmtType) {
    const PosAmtType values[] = {
        PosAmtType::FINAL_MARK_TO_MARKET_AMOUNT,
        PosAmtType::INCREMENTAL_MARK_TO_MARKET_AMOUNT,
        PosAmtType::TRADE_VARIATION_AMOUNT,
        PosAmtType::START_OF_DAY_MARK_TO_MARKET_AMOUNT,
        PosAmtType::PREMIUM_AMOUNT,
        PosAmtType::CASH_RESIDUAL_AMOUNT,
        PosAmtType::CASH_AMOUNT,
        PosAmtType::VALUE_ADJUSTED_AMOUNT,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PosAmtType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PosAmtType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PosAmtType out{};
    EXPECT_FALSE(parse_PosAmtType(nullptr, out));
    EXPECT_FALSE(parse_PosAmtType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PosAmtType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_PosTransType) {
    const PosTransType values[] = {
        PosTransType::EXERCISE,
        PosTransType::DO_NOT_EXERCISE,
        PosTransType::POSITION_ADJUSTMENT,
        PosTransType::POSITION_CHANGE_SUBMISSION_MARGIN_DISPOSITION,
        PosTransType::PLEDGE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PosTransType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PosTransType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PosTransType out{};
    EXPECT_FALSE(parse_PosTransType(nullptr, out));
    EXPECT_FALSE(parse_PosTransType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PosTransType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_PosMaintAction) {
    const PosMaintAction values[] = {
        PosMaintAction::NEW_USED_TO_INCREMENT_THE_OVERALL_TRANSACTION_QUANTITY,
        PosMaintAction::REPLACE_USED_TO_OVERRIDE_THE_OVERALL_TRANSACTION_QUANTITY_OR_SPECIFIC_ADD_MESSAGES_BASED_ON_THE_REFERENCE_ID,
        PosMaintAction::CANCEL_USED_TO_REMOVE_THE_OVERALL_TRANSACTION_OR_SPECIFIC_ADD_MESSAGES_BASED_ON_REFERENCE_ID,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PosMaintAction out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PosMaintAction(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PosMaintAction out{};
    EXPECT_FALSE(parse_PosMaintAction(nullptr, out));
    EXPECT_FALSE(parse_PosMaintAction("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PosMaintAction>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_SettlSessID) {
    const SettlSessID values[] = {
        SettlSessID::INTRADAY,
        SettlSessID::REGULAR_TRADING_HOURS,
        SettlSessID::ELECTRONIC_TRADING_HOURS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        SettlSessID out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_SettlSessID(s, out));
            EXPECT_EQ(out, v);
        }
    }
    SettlSessID out{};
    EXPECT_FALSE(parse_SettlSessID(nullptr, out));
    EXPECT_FALSE(parse_SettlSessID("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<SettlSessID>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_AdjustmentType) {
    const AdjustmentType values[] = {
        AdjustmentType::PROCESS_REQUEST_AS_MARGIN_DISPOSITION,
        AdjustmentType::DELTA_PLUS,
        AdjustmentType::DELTA_MINUS,
        AdjustmentType::FINAL,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        AdjustmentType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_AdjustmentType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    AdjustmentType out{};
    EXPECT_FALSE(parse_AdjustmentType(nullptr, out));
    EXPECT_FALSE(parse_AdjustmentType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<AdjustmentType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_PosMaintStatus) {
    const PosMaintStatus values[] = {
        PosMaintStatus::ACCEPTED,
        PosMaintStatus::ACCEPTED_WITH_WARNINGS,
        PosMaintStatus::REJECTED,
        PosMaintStatus::COMPLETED,
        PosMaintStatus::COMPLETED_WITH_WARNINGS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PosMaintStatus out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PosMaintStatus(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PosMaintStatus out{};
    EXPECT_FALSE(parse_PosMaintStatus(nullptr, out));
    EXPECT_FALSE(parse_PosMaintStatus("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PosMaintStatus>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_PosMaintResult) {
    const PosMaintResult values[] = {
        PosMaintResult::SUCCESSFUL_COMPLETION,
        PosMaintResult::REJECTED,
        PosMaintResult::OTHER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PosMaintResult out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PosMaintResult(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PosMaintResult out{};
    EXPECT_FALSE(parse_PosMaintResult(nullptr, out));
    EXPECT_FALSE(parse_PosMaintResult("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PosMaintResult>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_PosReqType) {
    const PosReqType values[] = {
        PosReqType::POSITIONS,
        PosReqType::TRADES,
        PosReqType::EXERCISES,
        PosReqType::ASSIGNMENTS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PosReqType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PosReqType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PosReqType out{};
    EXPECT_FALSE(parse_PosReqType(nullptr, out));
    EXPECT_FALSE(parse_PosReqType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PosReqType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_ResponseTransportType) {
    const ResponseTransportType values[] = {
        ResponseTransportType::INBAND_TRANSPORT_THE_REQUEST_WAS_SENT_OVER,
        ResponseTransportType::OUT_OF_BAND_PRE_ARRANGED_OUT_OF_BAND_DELIVERY_MECHANISM,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        ResponseTransportType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_ResponseTransportType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    ResponseTransportType out{};
    EXPECT_FALSE(parse_ResponseTransportType(nullptr, out));
    EXPECT_FALSE(parse_ResponseTransportType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<ResponseTransportType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_PosReqResult) {
    const PosReqResult values[] = {
        PosReqResult::VALID_REQUEST,
        PosReqResult::INVALID_OR_UNSUPPORTED_REQUEST,
        PosReqResult::NO_POSITIONS_FOUND_THAT_MATCH_CRITERIA,
        PosReqResult::NOT_AUTHORIZED_TO_REQUEST_POSITIONS,
        PosReqResult::REQUEST_FOR_POSITION_NOT_SUPPORTED,
        PosReqResult::OTHER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PosReqResult out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PosReqResult(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PosReqResult out{};
    EXPECT_FALSE(parse_PosReqResult(nullptr, out));
    EXPECT_FALSE(parse_PosReqResult("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PosReqResult>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_PosReqStatus) {
    const PosReqStatus values[] = {
        PosReqStatus::COMPLETED,
        PosReqStatus::COMPLETED_WITH_WARNINGS,
        PosReqStatus::REJECTED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PosReqStatus out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PosReqStatus(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PosReqStatus out{};
    EXPECT_FALSE(parse_PosReqStatus(nullptr, out));
    EXPECT_FALSE(parse_PosReqStatus("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PosReqStatus>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_SettlPriceType) {
    const SettlPriceType values[] = {
        SettlPriceType::FINAL,
        SettlPriceType::THEORETICAL,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        SettlPriceType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_SettlPriceType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    SettlPriceType out{};
    EXPECT_FALSE(parse_SettlPriceType(nullptr, out));
    EXPECT_FALSE(parse_SettlPriceType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<SettlPriceType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_TradeRequestResult) {
    const TradeRequestResult values[] = {
        TradeRequestResult::SUCCESSFUL,
        TradeRequestResult::INVALID_OR_UNKNOWN_INSTRUMENT,
        TradeRequestResult::INVALID_TYPE_OF_TRADE_REQUESTED,
        TradeRequestResult::INVALID_PARTIES,
        TradeRequestResult::INVALID_TRANSPORT_TYPE_REQUESTED,
        TradeRequestResult::INVALID_DESTINATION_REQUESTED,
        TradeRequestResult::TRADEREQUESTTYPE_NOT_SUPPORTED,
        TradeRequestResult::UNAUTHORIZED_FOR_TRADE_CAPTURE_REPORT_REQUEST,
        TradeRequestResult::OTHER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        TradeRequestResult out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_TradeRequestResult(s, out));
            EXPECT_EQ(out, v);
        }
    }
    TradeRequestResult out{};
    EXPECT_FALSE(parse_TradeRequestResult(nullptr, out));
    EXPECT_FALSE(parse_TradeRequestResult("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<TradeRequestResult>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_TradeRequestStatus) {
    const TradeRequestStatus values[] = {
        TradeRequestStatus::ACCEPTED,
        TradeRequestStatus::COMPLETED,
        TradeRequestStatus::REJECTED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        TradeRequestStatus out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_TradeRequestStatus(s, out));
            EXPECT_EQ(out, v);
        }
    }
    TradeRequestStatus out{};
    EXPECT_FALSE(parse_TradeRequestStatus(nullptr, out));
    EXPECT_FALSE(parse_TradeRequestStatus("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<TradeRequestStatus>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_TradeReportRejectReason) {
    const TradeReportRejectReason values[] = {
        TradeReportRejectReason::SUCCESSFUL,
        TradeReportRejectReason::INVALID_PARTY_INFORMATION,
        TradeReportRejectReason::UNKNOWN_INSTRUMENT,
        TradeReportRejectReason::UNAUTHORIZED_TO_REPORT_TRADES,
        TradeReportRejectReason::INVALID_TRADE_TYPE,
        TradeReportRejectReason::OTHER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        TradeReportRejectReason out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_TradeReportRejectReason(s, out));
            EXPECT_EQ(out, v);
        }
    }
    TradeReportRejectReason out{};
    EXPECT_FALSE(parse_TradeReportRejectReason(nullptr, out));
    EXPECT_FALSE(parse_TradeReportRejectReason("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<TradeReportRejectReason>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_SideMultiLegReportingType) {
    const SideMultiLegReportingType values[] = {
        SideMultiLegReportingType::SINGLE_SECURITY,
        SideMultiLegReportingType::INDIVIDUAL_LEG_OF_A_MULTI_LEG_SECURITY,
        SideMultiLegReportingType::MULTI_LEG_SECURITY,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        SideMultiLegReportingType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_SideMultiLegReportingType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    SideMultiLegReportingType out{};
    EXPECT_FALSE(parse_SideMultiLegReportingType(nullptr, out));
    EXPECT_FALSE(parse_SideMultiLegReportingType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<SideMultiLegReportingType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_TrdRegTimestampType) {
    const TrdRegTimestampType values[] = {
        TrdRegTimestampType::EXECUTION_TIME,
        TrdRegTimestampType::TIME_IN,
        TrdRegTimestampType::TIME_OUT,
        TrdRegTimestampType::BROKER_RECEIPT,
        TrdRegTimestampType::BROKER_EXECUTION,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        TrdRegTimestampType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_TrdRegTimestampType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    TrdRegTimestampType out{};
    EXPECT_FALSE(parse_TrdRegTimestampType(nullptr, out));
    EXPECT_FALSE(parse_TrdRegTimestampType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<TrdRegTimestampType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_ConfirmType) {
    const ConfirmType values[] = {
        ConfirmType::STATUS,
        ConfirmType::CONFIRMATION,
        ConfirmType::CONFIRMATION_REQUEST_REJECTED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        ConfirmType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_ConfirmType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    ConfirmType out{};
    EXPECT_FALSE(parse_ConfirmType(nullptr, out));
    EXPECT_FALSE(parse_ConfirmType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<ConfirmType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_ConfirmRejReason) {
    const ConfirmRejReason values[] = {
        ConfirmRejReason::MISMATCHED_ACCOUNT,
        ConfirmRejReason::MISSING_SETTLEMENT_INSTRUCTIONS,
        ConfirmRejReason::OTHER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        ConfirmRejReason out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_ConfirmRejReason(s, out));
            EXPECT_EQ(out, v);
        }
    }
    ConfirmRejReason out{};
    EXPECT_FALSE(parse_ConfirmRejReason(nullptr, out));
    EXPECT_FALSE(parse_ConfirmRejReason("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<ConfirmRejReason>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_BookingType) {
    const BookingType values[] = {
        BookingType::REGULAR_BOOKING,
        BookingType::CFD,
        BookingType::TOTAL_RETURN_SWAP,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        BookingType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_BookingType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    BookingType out{};
    EXPECT_FALSE(parse_BookingType(nullptr, out));
    EXPECT_FALSE(parse_BookingType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<BookingType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_AllocSettlInstType) {
    const AllocSettlInstType values[] = {
        AllocSettlInstType::USE_DEFAULT_INSTRUCTIONS,
        AllocSettlInstType::DERIVE_FROM_PARAMETERS_PROVIDED,
        AllocSettlInstType::FULL_DETAILS_PROVIDED,
        AllocSettlInstType::SSI_DB_IDS_PROVIDED,
        AllocSettlInstType::PHONE_FOR_INSTRUCTIONS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        AllocSettlInstType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_AllocSettlInstType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    AllocSettlInstType out{};
    EXPECT_FALSE(parse_AllocSettlInstType(nullptr, out));
    EXPECT_FALSE(parse_AllocSettlInstType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<AllocSettlInstType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_TerminationType) {
    const TerminationType values[] = {
        TerminationType::OVERNIGHT,
        TerminationType::TERM,
        TerminationType::FLEXIBLE,
        TerminationType::OPEN,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        TerminationType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_TerminationType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    TerminationType out{};
    EXPECT_FALSE(parse_TerminationType(nullptr, out));
    EXPECT_FALSE(parse_TerminationType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<TerminationType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_SettlInstReqRejCode) {
    const SettlInstReqRejCode values[] = {
        SettlInstReqRejCode::UNABLE_TO_PROCESS_REQUEST,
        SettlInstReqRejCode::UNKNOWN_ACCOUNT,
        SettlInstReqRejCode::NO_MATCHING_SETTLEMENT_INSTRUCTIONS_FOUND,
        SettlInstReqRejCode::OTHER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        SettlInstReqRejCode out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_SettlInstReqRejCode(s, out));
            EXPECT_EQ(out, v);
        }
    }
    SettlInstReqRejCode out{};
    EXPECT_FALSE(parse_SettlInstReqRejCode(nullptr, out));
    EXPECT_FALSE(parse_SettlInstReqRejCode("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<SettlInstReqRejCode>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_AllocReportType) {
    const AllocReportType values[] = {
        AllocReportType::SELLSIDE_CALCULATED_USING_PRELIMINARY,
        AllocReportType::SELLSIDE_CALCULATED_WITHOUT_PRELIMINARY,
        AllocReportType::WAREHOUSE_RECAP,
        AllocReportType::REQUEST_TO_INTERMEDIARY,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        AllocReportType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_AllocReportType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    AllocReportType out{};
    EXPECT_FALSE(parse_AllocReportType(nullptr, out));
    EXPECT_FALSE(parse_AllocReportType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<AllocReportType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_AllocCancReplaceReason) {
    const AllocCancReplaceReason values[] = {
        AllocCancReplaceReason::ORIGINAL_DETAILS_INCOMPLETE_INCORRECT,
        AllocCancReplaceReason::CHANGE_IN_UNDERLYING_ORDER_DETAILS,
        AllocCancReplaceReason::OTHER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        AllocCancReplaceReason out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_AllocCancReplaceReason(s, out));
            EXPECT_EQ(out, v);
        }
    }
    AllocCancReplaceReason out{};
    EXPECT_FALSE(parse_AllocCancReplaceReason(nullptr, out));
    EXPECT_FALSE(parse_AllocCancReplaceReason("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<AllocCancReplaceReason>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_AllocAccountType) {
    const AllocAccountType values[] = {
        AllocAccountType::ACCOUNT_IS_CARRIED_ON_CUSTOMER_SIDE_OF_BOOKS,
        AllocAccountType::ACCOUNT_IS_CARRIED_ON_NON_CUSTOMER_SIDE_OF_BOOKS,
        AllocAccountType::HOUSE_TRADER,
        AllocAccountType::FLOOR_TRADER,
        AllocAccountType::ACCOUNT_IS_CARRIED_ON_NON_CUSTOMER_SIDE_OF_BOOKS_AND_IS_CROSS_MARGINED,
        AllocAccountType::ACCOUNT_IS_HOUSE_TRADER_AND_IS_CROSS_MARGINED,
        AllocAccountType::JOINT_BACKOFFICE_ACCOUNT,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        AllocAccountType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_AllocAccountType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    AllocAccountType out{};
    EXPECT_FALSE(parse_AllocAccountType(nullptr, out));
    EXPECT_FALSE(parse_AllocAccountType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<AllocAccountType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_PartySubIDType) {
    const PartySubIDType values[] = {
        PartySubIDType::FIRM,
        PartySubIDType::PERSON,
        PartySubIDType::SYSTEM,
        PartySubIDType::APPLICATION,
        PartySubIDType::FULL_LEGAL_NAME_OF_FIRM,
        PartySubIDType::POSTAL_ADDRESS,
        PartySubIDType::PHONE_NUMBER,
        PartySubIDType::EMAIL_ADDRESS,
        PartySubIDType::CONTACT_NAME,
        PartySubIDType::SECURITIES_ACCOUNT_NUMBER,
        PartySubIDType::REGISTRATION_NUMBER,
        PartySubIDType::REGISTERED_ADDRESS_12,
        PartySubIDType::REGULATORY_STATUS,
        PartySubIDType::REGISTRATION_NAME,
        PartySubIDType::CASH_ACCOUNT_NUMBER,
        PartySubIDType::BIC,
        PartySubIDType::CSD_PARTICIPANT_MEMBER_CODE,
        PartySubIDType::REGISTERED_ADDRESS_18,
        PartySubIDType::FUND_ACCOUNT_NAME,
        PartySubIDType::TELEX_NUMBER,
        PartySubIDType::FAX_NUMBER,
        PartySubIDType::SECURITIES_ACCOUNT_NAME,
        PartySubIDType::CASH_ACCOUNT_NAME,
        PartySubIDType::DEPARTMENT,
        PartySubIDType::LOCATION,
        PartySubIDType::POSITION_ACCOUNT_TYPE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PartySubIDType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PartySubIDType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PartySubIDType out{};
    EXPECT_FALSE(parse_PartySubIDType(nullptr, out));
    EXPECT_FALSE(parse_PartySubIDType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PartySubIDType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_AllocIntermedReqType) {
    const AllocIntermedReqType values[] = {
        AllocIntermedReqType::PENDING_ACCEPT,
        AllocIntermedReqType::PENDING_RELEASE,
        AllocIntermedReqType::PENDING_REVERSAL,
        AllocIntermedReqType::ACCEPT,
        AllocIntermedReqType::BLOCK_LEVEL_REJECT,
        AllocIntermedReqType::ACCOUNT_LEVEL_REJECT,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        AllocIntermedReqType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_AllocIntermedReqType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    AllocIntermedReqType out{};
    EXPECT_FALSE(parse_AllocIntermedReqType(nullptr, out));
    EXPECT_FALSE(parse_AllocIntermedReqType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<AllocIntermedReqType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_ApplQueueResolution) {
    const ApplQueueResolution values[] = {
        ApplQueueResolution::NO_ACTION_TAKEN,
        ApplQueueResolution::QUEUE_FLUSHED,
        ApplQueueResolution::OVERLAY_LAST,
        ApplQueueResolution::END_SESSION,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        ApplQueueResolution out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_ApplQueueResolution(s, out));
            EXPECT_EQ(out, v);
        }
    }
    ApplQueueResolution out{};
    EXPECT_FALSE(parse_ApplQueueResolution(nullptr, out));
    EXPECT_FALSE(parse_ApplQueueResolution("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<ApplQueueResolution>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_ApplQueueAction) {
    const ApplQueueAction values[] = {
        ApplQueueAction::NO_ACTION_TAKEN,
        ApplQueueAction::QUEUE_FLUSHED,
        ApplQueueAction::OVERLAY_LAST,
        ApplQueueAction::END_SESSION,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        ApplQueueAction out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_ApplQueueAction(s, out));
            EXPECT_EQ(out, v);
        }
    }
    ApplQueueAction out{};
    EXPECT_FALSE(parse_ApplQueueAction(nullptr, out));
    EXPECT_FALSE(parse_ApplQueueAction("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<ApplQueueAction>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_AvgPxIndicator) {
    const AvgPxIndicator values[] = {
        AvgPxIndicator::NO_AVERAGE_PRICING,
        AvgPxIndicator::TRADE_IS_PART_OF_AN_AVERAGE_PRICE_GROUP_IDENTIFIED_BY_THE_TRADELINKID,
        AvgPxIndicator::LAST_TRADE_IN_THE_AVERAGE_PRICE_GROUP_IDENTIFIED_BY_THE_TRADELINKID,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        AvgPxIndicator out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_AvgPxIndicator(s, out));
            EXPECT_EQ(out, v);
        }
    }
    AvgPxIndicator out{};
    EXPECT_FALSE(parse_AvgPxIndicator(nullptr, out));
    EXPECT_FALSE(parse_AvgPxIndicator("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<AvgPxIndicator>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_TradeAllocIndicator) {
    const TradeAllocIndicator values[] = {
        TradeAllocIndicator::ALLOCATION_NOT_REQUIRED,
        TradeAllocIndicator::ALLOCATION_REQUIRED,
        TradeAllocIndicator::USE_ALLOCATION_PROVIDED_WITH_THE_TRADE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        TradeAllocIndicator out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_TradeAllocIndicator(s, out));
            EXPECT_EQ(out, v);
        }
    }
    TradeAllocIndicator out{};
    EXPECT_FALSE(parse_TradeAllocIndicator(nullptr, out));
    EXPECT_FALSE(parse_TradeAllocIndicator("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<TradeAllocIndicator>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_ExpirationCycle) {
    const ExpirationCycle values[] = {
        ExpirationCycle::EXPIRE_ON_TRADING_SESSION_CLOSE,
        ExpirationCycle::EXPIRE_ON_TRADING_SESSION_OPEN,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        ExpirationCycle out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_ExpirationCycle(s, out));
            EXPECT_EQ(out, v);
        }
    }
    ExpirationCycle out{};
    EXPECT_FALSE(parse_ExpirationCycle(nullptr, out));
    EXPECT_FALSE(parse_ExpirationCycle("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<ExpirationCycle>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_TrdType) {
    const TrdType values[] = {
        TrdType::REGULAR_TRADE,
        TrdType::BLOCK_TRADE,
        TrdType::EFP,
        TrdType::TRANSFER,
        TrdType::LATE_TRADE,
        TrdType::T_TRADE,
        TrdType::WEIGHTED_AVERAGE_PRICE_TRADE,
        TrdType::BUNCHED_TRADE,
        TrdType::LATE_BUNCHED_TRADE,
        TrdType::PRIOR_REFERENCE_PRICE_TRADE,
        TrdType::AFTER_HOURS_TRADE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        TrdType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_TrdType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    TrdType out{};
    EXPECT_FALSE(parse_TrdType(nullptr, out));
    EXPECT_FALSE(parse_TrdType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<TrdType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_PegMoveType) {
    const PegMoveType values[] = {
        PegMoveType::FLOATING,
        PegMoveType::FIXED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PegMoveType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PegMoveType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PegMoveType out{};
    EXPECT_FALSE(parse_PegMoveType(nullptr, out));
    EXPECT_FALSE(parse_PegMoveType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PegMoveType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_PegOffsetType) {
    const PegOffsetType values[] = {
        PegOffsetType::PRICE,
        PegOffsetType::BASIS_POINTS,
        PegOffsetType::TICKS,
        PegOffsetType::PRICE_TIER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PegOffsetType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PegOffsetType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PegOffsetType out{};
    EXPECT_FALSE(parse_PegOffsetType(nullptr, out));
    EXPECT_FALSE(parse_PegOffsetType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PegOffsetType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_PegLimitType) {
    const PegLimitType values[] = {
        PegLimitType::OR_BETTER,
        PegLimitType::STRICT_LIMIT_IS_A_STRICT_LIMIT,
        PegLimitType::OR_WORSE_FOR_A_BUY_THE_PEG_LIMIT_IS_A_MINIMUM_AND_FOR_A_SELL_THE_PEG_LIMIT_IS_A_MAXIMUM,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PegLimitType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PegLimitType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PegLimitType out{};
    EXPECT_FALSE(parse_PegLimitType(nullptr, out));
    EXPECT_FALSE(parse_PegLimitType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PegLimitType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_PegRoundDirection) {
    const PegRoundDirection values[] = {
        PegRoundDirection::MORE_AGGRESSIVE_ON_A_BUY_ORDER_ROUND_THE_PRICE_UP_ROUND_UP_TO_THE_NEAREST_TICK_ON_A_SELL_ROUND_DOWN_TO_THE_NEAREST_TICK,
        PegRoundDirection::MORE_PASSIVE_ON_A_BUY_ORDER_ROUND_DOWN_TO_NEAREST_TICK_ON_A_SELL_ORDER_ROUND_UP_TO_NEAREST_TICK,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PegRoundDirection out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PegRoundDirection(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PegRoundDirection out{};
    EXPECT_FALSE(parse_PegRoundDirection(nullptr, out));
    EXPECT_FALSE(parse_PegRoundDirection("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PegRoundDirection>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_PegScope) {
    const PegScope values[] = {
        PegScope::LOCAL,
        PegScope::NATIONAL,
        PegScope::GLOBAL,
        PegScope::NATIONAL_EXCLUDING_LOCAL,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        PegScope out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_PegScope(s, out));
            EXPECT_EQ(out, v);
        }
    }
    PegScope out{};
    EXPECT_FALSE(parse_PegScope(nullptr, out));
    EXPECT_FALSE(parse_PegScope("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<PegScope>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_DiscretionMoveType) {
    const DiscretionMoveType values[] = {
        DiscretionMoveType::FLOATING,
        DiscretionMoveType::FIXED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        DiscretionMoveType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_DiscretionMoveType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    DiscretionMoveType out{};
    EXPECT_FALSE(parse_DiscretionMoveType(nullptr, out));
    EXPECT_FALSE(parse_DiscretionMoveType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<DiscretionMoveType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_DiscretionOffsetType) {
    const DiscretionOffsetType values[] = {
        DiscretionOffsetType::PRICE,
        DiscretionOffsetType::BASIS_POINTS,
        DiscretionOffsetType::TICKS,
        DiscretionOffsetType::PRICE_TIER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        DiscretionOffsetType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_DiscretionOffsetType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    DiscretionOffsetType out{};
    EXPECT_FALSE(parse_DiscretionOffsetType(nullptr, out));
    EXPECT_FALSE(parse_DiscretionOffsetType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<DiscretionOffsetType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_DiscretionLimitType) {
    const DiscretionLimitType values[] = {
        DiscretionLimitType::OR_BETTER,
        DiscretionLimitType::STRICT_LIMIT_IS_A_STRICT_LIMIT,
        DiscretionLimitType::OR_WORSE_FOR_A_BUY_THE_DISCRETION_PRICE_IS_A_MINIMUM_AND_FOR_A_SELL_THE_DISCRETION_PRICE_IS_A_MAXIMUM,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        DiscretionLimitType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_DiscretionLimitType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    DiscretionLimitType out{};
    EXPECT_FALSE(parse_DiscretionLimitType(nullptr, out));
    EXPECT_FALSE(parse_DiscretionLimitType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<DiscretionLimitType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_DiscretionRoundDirection) {
    const DiscretionRoundDirection values[] = {
        DiscretionRoundDirection::MORE_AGGRESSIVE_ON_A_BUY_ORDER_ROUND_THE_PRICE_UP_ROUND_UP_TO_THE_NEAREST_TICK_ON_A_SELL_ROUND_DOWN_TO_THE_NEAREST_TICK,
        DiscretionRoundDirection::MORE_PASSIVE_ON_A_BUY_ORDER_ROUND_DOWN_TO_NEAREST_TICK_ON_A_SELL_ORDER_ROUND_UP_TO_NEAREST_TICK,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        DiscretionRoundDirection out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_DiscretionRoundDirection(s, out));
            EXPECT_EQ(out, v);
        }
    }
    DiscretionRoundDirection out{};
    EXPECT_FALSE(parse_DiscretionRoundDirection(nullptr, out));
    EXPECT_FALSE(parse_DiscretionRoundDirection("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<DiscretionRoundDirection>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_DiscretionScope) {
    const DiscretionScope values[] = {
        DiscretionScope::LOCAL,
        DiscretionScope::NATIONAL,
        DiscretionScope::GLOBAL,
        DiscretionScope::NATIONAL_EXCLUDING_LOCAL,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        DiscretionScope out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_DiscretionScope(s, out));
            EXPECT_EQ(out, v);
        }
    }
    DiscretionScope out{};
    EXPECT_FALSE(parse_DiscretionScope(nullptr, out));
    EXPECT_FALSE(parse_DiscretionScope("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<DiscretionScope>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_TargetStrategy) {
    const TargetStrategy values[] = {
        TargetStrategy::VWAP,
        TargetStrategy::PARTICIPATE,
        TargetStrategy::MININIZE_MARKET_IMPACT,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        TargetStrategy out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_TargetStrategy(s, out));
            EXPECT_EQ(out, v);
        }
    }
    TargetStrategy out{};
    EXPECT_FALSE(parse_TargetStrategy(nullptr, out));
    EXPECT_FALSE(parse_TargetStrategy("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<TargetStrategy>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_LastLiquidityInd) {
    const LastLiquidityInd values[] = {
        LastLiquidityInd::ADDED_LIQUIDITY,
        LastLiquidityInd::REMOVED_LIQUIDITY,
        LastLiquidityInd::LIQUIDITY_ROUTED_OUT,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        LastLiquidityInd out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_LastLiquidityInd(s, out));
            EXPECT_EQ(out, v);
        }
    }
    LastLiquidityInd out{};
    EXPECT_FALSE(parse_LastLiquidityInd(nullptr, out));
    EXPECT_FALSE(parse_LastLiquidityInd("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<LastLiquidityInd>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_ShortSaleReason) {
    const ShortSaleReason values[] = {
        ShortSaleReason::DEALER_SOLD_SHORT,
        ShortSaleReason::DEALER_SOLD_SHORT_EXEMPT,
        ShortSaleReason::SELLING_CUSTOMER_SOLD_SHORT,
        ShortSaleReason::SELLING_CUSTOMER_SOLD_SHORT_EXEMPT,
        ShortSaleReason::QUALIFED_SERVICE_REPRESENTATIVE,
        ShortSaleReason::QSR_OR_AGU_CONTRA_SIDE_SOLD_SHORT_EXEMPT,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        ShortSaleReason out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_ShortSaleReason(s, out));
            EXPECT_EQ(out, v);
        }
    }
    ShortSaleReason out{};
    EXPECT_FALSE(parse_ShortSaleReason(nullptr, out));
    EXPECT_FALSE(parse_ShortSaleReason("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<ShortSaleReason>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_QtyType) {
    const QtyType values[] = {
        QtyType::UNITS,
        QtyType::CONTRACTS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        QtyType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_QtyType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    QtyType out{};
    EXPECT_FALSE(parse_QtyType(nullptr, out));
    EXPECT_FALSE(parse_QtyType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<QtyType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_TradeReportType) {
    const TradeReportType values[] = {
        TradeReportType::SUBMIT,
        TradeReportType::ALLEGED,
        TradeReportType::ACCEPT,
        TradeReportType::DECLINE,
        TradeReportType::ADDENDUM,
        TradeReportType::NO_WAS,
        TradeReportType::TRADE_REPORT_CANCEL,
        TradeReportType::LOCKED_IN_TRADE_BREAK,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        TradeReportType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_TradeReportType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    TradeReportType out{};
    EXPECT_FALSE(parse_TradeReportType(nullptr, out));
    EXPECT_FALSE(parse_TradeReportType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<TradeReportType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_AllocNoOrdersType) {
    const AllocNoOrdersType values[] = {
        AllocNoOrdersType::NOT_SPECIFIED,
        AllocNoOrdersType::EXPLICIT_LIST_PROVIDED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        AllocNoOrdersType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_AllocNoOrdersType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    AllocNoOrdersType out{};
    EXPECT_FALSE(parse_AllocNoOrdersType(nullptr, out));
    EXPECT_FALSE(parse_AllocNoOrdersType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<AllocNoOrdersType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_EventType) {
    const EventType values[] = {
        EventType::PUT,
        EventType::CALL,
        EventType::TENDER,
        EventType::SINKING_FUND_CALL,
        EventType::OTHER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        EventType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_EventType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    EventType out{};
    EXPECT_FALSE(parse_EventType(nullptr, out));
    EXPECT_FALSE(parse_EventType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<EventType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_InstrAttribType) {
    const InstrAttribType values[] = {
        InstrAttribType::FLAT,
        InstrAttribType::ZERO_COUPON,
        InstrAttribType::INTEREST_BEARING,
        InstrAttribType::NO_PERIODIC_PAYMENTS,
        InstrAttribType::VARIABLE_RATE,
        InstrAttribType::LESS_FEE_FOR_PUT,
        InstrAttribType::STEPPED_COUPON,
        InstrAttribType::COUPON_PERIOD,
        InstrAttribType::WHEN_AND_IF_ISSUED,
        InstrAttribType::ORIGINAL_ISSUE_DISCOUNT,
        InstrAttribType::CALLABLE_PUTTABLE,
        InstrAttribType::ESCROWED_TO_MATURITY,
        InstrAttribType::ESCROWED_TO_REDEMPTION_DATE_CALLABLE_SUPPLY_REDEMPTION_DATE_IN_THE_INSTRATTRIBVALUE,
        InstrAttribType::PREREFUNDED,
        InstrAttribType::IN_DEFAULT,
        InstrAttribType::UNRATED,
        InstrAttribType::TAXABLE,
        InstrAttribType::INDEXED,
        InstrAttribType::SUBJECT_TO_ALTERNATIVE_MINIMUM_TAX,
        InstrAttribType::ORIGINAL_ISSUE_DISCOUNT_PRICE_SUPPLY_PRICE_IN_THE_INSTRATTRIBVALUE,
        InstrAttribType::CALLABLE_BELOW_MATURITY_VALUE,
        InstrAttribType::CALLABLE_WITHOUT_NOTICE_BY_MAIL_TO_HOLDER_UNLESS_REGISTERED,
        InstrAttribType::TEXT_SUPPLY_THE_TEXT_OF_THE_ATTRIBUTE_OR_DISCLAIMER_IN_THE_INSTRATTRIBVALUE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        InstrAttribType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_InstrAttribType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    InstrAttribType out{};
    EXPECT_FALSE(parse_InstrAttribType(nullptr, out));
    EXPECT_FALSE(parse_InstrAttribType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<InstrAttribType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_CPProgram) {
    const CPProgram values[] = {
        CPProgram::V_3,
        CPProgram::V_4,
        CPProgram::OTHER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        CPProgram out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_CPProgram(s, out));
            EXPECT_EQ(out, v);
        }
    }
    CPProgram out{};
    EXPECT_FALSE(parse_CPProgram(nullptr, out));
    EXPECT_FALSE(parse_CPProgram("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<CPProgram>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_MiscFeeBasis) {
    const MiscFeeBasis values[] = {
        MiscFeeBasis::ABSOLUTE,
        MiscFeeBasis::PER_UNIT,
        MiscFeeBasis::PERCENTAGE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        MiscFeeBasis out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_MiscFeeBasis(s, out));
            EXPECT_EQ(out, v);
        }
    }
    MiscFeeBasis out{};
    EXPECT_FALSE(parse_MiscFeeBasis(nullptr, out));
    EXPECT_FALSE(parse_MiscFeeBasis("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<MiscFeeBasis>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_CollAsgnReason) {
    const CollAsgnReason values[] = {
        CollAsgnReason::INITIAL,
        CollAsgnReason::SCHEDULED,
        CollAsgnReason::TIME_WARNING,
        CollAsgnReason::MARGIN_DEFICIENCY,
        CollAsgnReason::MARGIN_EXCESS,
        CollAsgnReason::FORWARD_COLLATERAL_DEMAND,
        CollAsgnReason::EVENT_OF_DEFAULT,
        CollAsgnReason::ADVERSE_TAX_EVENT,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        CollAsgnReason out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_CollAsgnReason(s, out));
            EXPECT_EQ(out, v);
        }
    }
    CollAsgnReason out{};
    EXPECT_FALSE(parse_CollAsgnReason(nullptr, out));
    EXPECT_FALSE(parse_CollAsgnReason("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<CollAsgnReason>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_CollInquiryQualifier) {
    const CollInquiryQualifier values[] = {
        CollInquiryQualifier::TRADEDATE,
        CollInquiryQualifier::GC_INSTRUMENT,
        CollInquiryQualifier::COLLATERALINSTRUMENT,
        CollInquiryQualifier::SUBSTITUTION_ELIGIBLE,
        CollInquiryQualifier::NOT_ASSIGNED,
        CollInquiryQualifier::PARTIALLY_ASSIGNED,
        CollInquiryQualifier::FULLY_ASSIGNED,
        CollInquiryQualifier::OUTSTANDING_TRADES,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        CollInquiryQualifier out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_CollInquiryQualifier(s, out));
            EXPECT_EQ(out, v);
        }
    }
    CollInquiryQualifier out{};
    EXPECT_FALSE(parse_CollInquiryQualifier(nullptr, out));
    EXPECT_FALSE(parse_CollInquiryQualifier("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<CollInquiryQualifier>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_CollAsgnTransType) {
    const CollAsgnTransType values[] = {
        CollAsgnTransType::NEW,
        CollAsgnTransType::REPLACE,
        CollAsgnTransType::CANCEL,
        CollAsgnTransType::RELEASE,
        CollAsgnTransType::REVERSE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        CollAsgnTransType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_CollAsgnTransType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    CollAsgnTransType out{};
    EXPECT_FALSE(parse_CollAsgnTransType(nullptr, out));
    EXPECT_FALSE(parse_CollAsgnTransType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<CollAsgnTransType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_CollAsgnRespType) {
    const CollAsgnRespType values[] = {
        CollAsgnRespType::RECEIVED,
        CollAsgnRespType::ACCEPTED,
        CollAsgnRespType::DECLINED,
        CollAsgnRespType::REJECTED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        CollAsgnRespType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_CollAsgnRespType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    CollAsgnRespType out{};
    EXPECT_FALSE(parse_CollAsgnRespType(nullptr, out));
    EXPECT_FALSE(parse_CollAsgnRespType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<CollAsgnRespType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_CollAsgnRejectReason) {
    const CollAsgnRejectReason values[] = {
        CollAsgnRejectReason::UNKNOWN_DEAL,
        CollAsgnRejectReason::UNKNOWN_OR_INVALID_INSTRUMENT,
        CollAsgnRejectReason::UNAUTHORIZED_TRANSACTION,
        CollAsgnRejectReason::INSUFFICIENT_COLLATERAL,
        CollAsgnRejectReason::INVALID_TYPE_OF_COLLATERAL,
        CollAsgnRejectReason::EXCESSIVE_SUBSTITUTION,
        CollAsgnRejectReason::OTHER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        CollAsgnRejectReason out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_CollAsgnRejectReason(s, out));
            EXPECT_EQ(out, v);
        }
    }
    CollAsgnRejectReason out{};
    EXPECT_FALSE(parse_CollAsgnRejectReason(nullptr, out));
    EXPECT_FALSE(parse_CollAsgnRejectReason("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<CollAsgnRejectReason>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_CollStatus) {
    const CollStatus values[] = {
        CollStatus::UNASSIGNED,
        CollStatus::PARTIALLY_ASSIGNED,
        CollStatus::ASSIGNMENT_PROPOSED,
        CollStatus::ASSIGNED,
        CollStatus::CHALLENGED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        CollStatus out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_CollStatus(s, out));
            EXPECT_EQ(out, v);
        }
    }
    CollStatus out{};
    EXPECT_FALSE(parse_CollStatus(nullptr, out));
    EXPECT_FALSE(parse_CollStatus("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<CollStatus>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_DeliveryType) {
    const DeliveryType values[] = {
        DeliveryType::VERSUS_PAYMENT_DELIVER,
        DeliveryType::FREE_DELIVER,
        DeliveryType::TRI_PARTY,
        DeliveryType::HOLD_IN_CUSTODY,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        DeliveryType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_DeliveryType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    DeliveryType out{};
    EXPECT_FALSE(parse_DeliveryType(nullptr, out));
    EXPECT_FALSE(parse_DeliveryType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<DeliveryType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_UserRequestType) {
    const UserRequestType values[] = {
        UserRequestType::LOGONUSER,
        UserRequestType::LOGOFFUSER,
        UserRequestType::CHANGEPASSWORDFORUSER,
        UserRequestType::REQUEST_INDIVIDUAL_USER_STATUS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        UserRequestType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_UserRequestType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    UserRequestType out{};
    EXPECT_FALSE(parse_UserRequestType(nullptr, out));
    EXPECT_FALSE(parse_UserRequestType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<UserRequestType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_UserStatus) {
    const UserStatus values[] = {
        UserStatus::LOGGED_IN,
        UserStatus::NOT_LOGGED_IN,
        UserStatus::USER_NOT_RECOGNISED,
        UserStatus::PASSWORD_INCORRECT,
        UserStatus::PASSWORD_CHANGED,
        UserStatus::OTHER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        UserStatus out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_UserStatus(s, out));
            EXPECT_EQ(out, v);
        }
    }
    UserStatus out{};
    EXPECT_FALSE(parse_UserStatus(nullptr, out));
    EXPECT_FALSE(parse_UserStatus("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<UserStatus>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_StatusValue) {
    const StatusValue values[] = {
        StatusValue::CONNECTED,
        StatusValue::NOT_CONNECTED_DOWN_EXPECTED_UP,
        StatusValue::NOT_CONNECTED_DOWN_EXPECTED_DOWN,
        StatusValue::IN_PROCESS,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        StatusValue out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_StatusValue(s, out));
            EXPECT_EQ(out, v);
        }
    }
    StatusValue out{};
    EXPECT_FALSE(parse_StatusValue(nullptr, out));
    EXPECT_FALSE(parse_StatusValue("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<StatusValue>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_NetworkRequestType) {
    const NetworkRequestType values[] = {
        NetworkRequestType::SNAPSHOT,
        NetworkRequestType::SUBSCRIBE,
        NetworkRequestType::STOP_SUBSCRIBING,
        NetworkRequestType::LEVEL_OF_DETAIL_THEN_NOCOMPIDS_BECOMES_REQUIRED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        NetworkRequestType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_NetworkRequestType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    NetworkRequestType out{};
    EXPECT_FALSE(parse_NetworkRequestType(nullptr, out));
    EXPECT_FALSE(parse_NetworkRequestType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<NetworkRequestType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_NetworkStatusResponseType) {
    const NetworkStatusResponseType values[] = {
        NetworkStatusResponseType::FULL,
        NetworkStatusResponseType::INCREMENTAL_UPDATE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        NetworkStatusResponseType out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_NetworkStatusResponseType(s, out));
            EXPECT_EQ(out, v);
        }
    }
    NetworkStatusResponseType out{};
    EXPECT_FALSE(parse_NetworkStatusResponseType(nullptr, out));
    EXPECT_FALSE(parse_NetworkStatusResponseType("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<NetworkStatusResponseType>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_TrdRptStatus) {
    const TrdRptStatus values[] = {
        TrdRptStatus::ACCEPTED,
        TrdRptStatus::REJECTED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        TrdRptStatus out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_TrdRptStatus(s, out));
            EXPECT_EQ(out, v);
        }
    }
    TrdRptStatus out{};
    EXPECT_FALSE(parse_TrdRptStatus(nullptr, out));
    EXPECT_FALSE(parse_TrdRptStatus("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<TrdRptStatus>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_AffirmStatus) {
    const AffirmStatus values[] = {
        AffirmStatus::RECEIVED,
        AffirmStatus::CONFIRM_REJECTED_IE_NOT_AFFIRMED,
        AffirmStatus::AFFIRMED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        AffirmStatus out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_AffirmStatus(s, out));
            EXPECT_EQ(out, v);
        }
    }
    AffirmStatus out{};
    EXPECT_FALSE(parse_AffirmStatus(nullptr, out));
    EXPECT_FALSE(parse_AffirmStatus("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<AffirmStatus>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_CollAction) {
    const CollAction values[] = {
        CollAction::RETAIN,
        CollAction::ADD,
        CollAction::REMOVE,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        CollAction out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_CollAction(s, out));
            EXPECT_EQ(out, v);
        }
    }
    CollAction out{};
    EXPECT_FALSE(parse_CollAction(nullptr, out));
    EXPECT_FALSE(parse_CollAction("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<CollAction>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_CollInquiryStatus) {
    const CollInquiryStatus values[] = {
        CollInquiryStatus::ACCEPTED,
        CollInquiryStatus::ACCEPTED_WITH_WARNINGS,
        CollInquiryStatus::COMPLETED,
        CollInquiryStatus::COMPLETED_WITH_WARNINGS,
        CollInquiryStatus::REJECTED,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        CollInquiryStatus out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_CollInquiryStatus(s, out));
            EXPECT_EQ(out, v);
        }
    }
    CollInquiryStatus out{};
    EXPECT_FALSE(parse_CollInquiryStatus(nullptr, out));
    EXPECT_FALSE(parse_CollInquiryStatus("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<CollInquiryStatus>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, RoundTrips_CollInquiryResult) {
    const CollInquiryResult values[] = {
        CollInquiryResult::SUCCESSFUL,
        CollInquiryResult::INVALID_OR_UNKNOWN_INSTRUMENT,
        CollInquiryResult::INVALID_OR_UNKNOWN_COLLATERAL_TYPE,
        CollInquiryResult::INVALID_PARTIES,
        CollInquiryResult::INVALID_TRANSPORT_TYPE_REQUESTED,
        CollInquiryResult::INVALID_DESTINATION_REQUESTED,
        CollInquiryResult::NO_COLLATERAL_FOUND_FOR_THE_TRADE_SPECIFIED,
        CollInquiryResult::NO_COLLATERAL_FOUND_FOR_THE_ORDER_SPECIFIED,
        CollInquiryResult::COLLATERAL_INQUIRY_TYPE_NOT_SUPPORTED,
        CollInquiryResult::UNAUTHORIZED_FOR_COLLATERAL_INQUIRY,
        CollInquiryResult::OTHER,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        CollInquiryResult out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_CollInquiryResult(s, out));
            EXPECT_EQ(out, v);
        }
    }
    CollInquiryResult out{};
    EXPECT_FALSE(parse_CollInquiryResult(nullptr, out));
    EXPECT_FALSE(parse_CollInquiryResult("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<CollInquiryResult>(0xFF)), "");
}

TEST(FIX4_4_EnumsTest, MaskHelpers_ExecInst) {
    ExecInstMask m = 0;
    EXPECT_FALSE(parse_ExecInst(nullptr, m));
    ASSERT_TRUE(parse_ExecInst(" 1234567890ABCDEFGHIJKLMNOPQRSUVWXYZabcde~", m));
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

TEST(FIX4_4_EnumsTest, MaskHelpers_QuoteCondition) {
    QuoteConditionMask m = 0;
    EXPECT_FALSE(parse_QuoteCondition(nullptr, m));
    ASSERT_TRUE(parse_QuoteCondition(" ABCDEFGHI~", m));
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

TEST(FIX4_4_EnumsTest, MaskHelpers_TradeCondition) {
    TradeConditionMask m = 0;
    EXPECT_FALSE(parse_TradeCondition(nullptr, m));
    ASSERT_TRUE(parse_TradeCondition(" ABCDEFGHIJKLMNPQR~", m));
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

TEST(FIX4_4_EnumsTest, MaskHelpers_OpenCloseSettlFlag) {
    OpenCloseSettlFlagMask m = 0;
    EXPECT_FALSE(parse_OpenCloseSettlFlag(nullptr, m));
    ASSERT_TRUE(parse_OpenCloseSettlFlag(" 012345~", m));
    EXPECT_NE(m, 0u);
    char buf[512];
    ASSERT_NE(to_string_OpenCloseSettlFlag(m, buf, sizeof(buf)), nullptr);
    OpenCloseSettlFlagMask back = 0;
    ASSERT_TRUE(parse_OpenCloseSettlFlag(buf, back));
    EXPECT_EQ(back, m);
    (void)to_string_OpenCloseSettlFlag(0, buf, sizeof(buf));
    EXPECT_STREQ(buf, "");
    (void)to_string_OpenCloseSettlFlag(m, buf, 2);
}

TEST(FIX4_4_EnumsTest, MaskHelpers_FinancialStatus) {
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

TEST(FIX4_4_EnumsTest, MaskHelpers_CorporateAction) {
    CorporateActionMask m = 0;
    EXPECT_FALSE(parse_CorporateAction(nullptr, m));
    ASSERT_TRUE(parse_CorporateAction(" ABCDE~", m));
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

TEST(FIX4_4_EnumsTest, MaskHelpers_OrderRestrictions) {
    OrderRestrictionsMask m = 0;
    EXPECT_FALSE(parse_OrderRestrictions(nullptr, m));
    ASSERT_TRUE(parse_OrderRestrictions(" 123456789A~", m));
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

TEST(FIX4_4_EnumsTest, MaskHelpers_Scope) {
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

TEST(FIX4_4_EnumsTest, SampleMapMissingKeyReturnsEmpty) {
    EXPECT_TRUE(fix44::samples::map_samples["__missing_sample__"].empty());
}
