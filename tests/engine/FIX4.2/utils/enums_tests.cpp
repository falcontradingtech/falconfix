// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
// Auto-generated enum helper tests. Do not edit by hand.
// Header: FIX4.2/core/enums.h

#include <gtest/gtest.h>

#include <cstring>

#include <FIX4.2/core/enums.h>
#include <FIX4.2/samples/fix_messages.h>

using namespace fix42::enums;

TEST(FIX4_2_EnumsTest, RoundTrips_AdvTransType) {
    const AdvTransType values[] = {
        AdvTransType::CANCEL,
        AdvTransType::NEW,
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

TEST(FIX4_2_EnumsTest, RoundTrips_IDSource) {
    const IDSource values[] = {
        IDSource::CUSIP,
        IDSource::SEDOL,
        IDSource::QUIK,
        IDSource::ISIN_NUMBER,
        IDSource::RIC_CODE,
        IDSource::ISO_CURRENCY_CODE,
        IDSource::ISO_COUNTRY_CODE,
        IDSource::EXCHANGE_SYMBOL,
        IDSource::CONSOLIDATED_TAPE_ASSOCIATION,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        IDSource out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_IDSource(s, out));
            EXPECT_EQ(out, v);
        }
    }
    IDSource out{};
    EXPECT_FALSE(parse_IDSource(nullptr, out));
    EXPECT_FALSE(parse_IDSource("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<IDSource>(0xFF)), "");
}

TEST(FIX4_2_EnumsTest, RoundTrips_IOIShares) {
    const IOIShares values[] = {
        IOIShares::LARGE,
        IOIShares::MEDIUM,
        IOIShares::SMALL,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        IOIShares out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_IOIShares(s, out));
            EXPECT_EQ(out, v);
        }
    }
    IOIShares out{};
    EXPECT_FALSE(parse_IOIShares(nullptr, out));
    EXPECT_FALSE(parse_IOIShares("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<IOIShares>(0xFF)), "");
}

TEST(FIX4_2_EnumsTest, RoundTrips_MsgType) {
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
        MsgType::LOGON,
        MsgType::NEWS,
        MsgType::EMAIL,
        MsgType::NEW_ORDER_SINGLE,
        MsgType::NEW_ORDER_LIST,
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

TEST(FIX4_2_EnumsTest, RoundTrips_AllocStatus) {
    const AllocStatus values[] = {
        AllocStatus::ACCEPTED,
        AllocStatus::BLOCK_LEVEL_REJECT,
        AllocStatus::ACCOUNT_LEVEL_REJECT,
        AllocStatus::RECEIVED,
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

TEST(FIX4_2_EnumsTest, RoundTrips_AllocRejCode) {
    const AllocRejCode values[] = {
        AllocRejCode::UNKNOWN_ACCOUNT,
        AllocRejCode::INCORRECT_QUANTITY,
        AllocRejCode::INCORRECT_AVERAGEG_PRICE,
        AllocRejCode::UNKNOWN_EXECUTING_BROKER_MNEMONIC,
        AllocRejCode::COMMISSION_DIFFERENCE,
        AllocRejCode::UNKNOWN_ORDER_ID,
        AllocRejCode::UNKNOWN_LIST_ID,
        AllocRejCode::OTHER_SEE_TEXT,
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

TEST(FIX4_2_EnumsTest, RoundTrips_EncryptMethod) {
    const EncryptMethod values[] = {
        EncryptMethod::NONE,
        EncryptMethod::PKCS,
        EncryptMethod::DES,
        EncryptMethod::PKCSDES,
        EncryptMethod::PGPDES,
        EncryptMethod::PGPDESMD5,
        EncryptMethod::PEM,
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

TEST(FIX4_2_EnumsTest, RoundTrips_CxlRejReason) {
    const CxlRejReason values[] = {
        CxlRejReason::TOO_LATE_TO_CANCEL,
        CxlRejReason::UNKNOWN_ORDER,
        CxlRejReason::BROKER_CREDIT,
        CxlRejReason::ORDER_ALREADY_IN_PENDING_STATUS,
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

TEST(FIX4_2_EnumsTest, RoundTrips_OrdRejReason) {
    const OrdRejReason values[] = {
        OrdRejReason::BROKER_CREDIT,
        OrdRejReason::UNKNOWN_SYMBOL,
        OrdRejReason::EXCHANGE_CLOSED,
        OrdRejReason::ORDER_EXCEEDS_LIMIT,
        OrdRejReason::TOO_LATE_TO_ENTER,
        OrdRejReason::UNKNOWN_ORDER,
        OrdRejReason::DUPLICATE_ORDER,
        OrdRejReason::DUPLICATE_OF_A_VERBALLY_COMMUNICATED_ORDER,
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

TEST(FIX4_2_EnumsTest, RoundTrips_SettlLocation) {
    const SettlLocation values[] = {
        SettlLocation::CEDEL,
        SettlLocation::DEPOSITORY_TRUST_COMPANY,
        SettlLocation::EURO_CLEAR,
        SettlLocation::FEDERAL_BOOK_ENTRY,
        SettlLocation::LOCAL_MARKET_SETTLE_LOCATION,
        SettlLocation::PHYSICAL,
        SettlLocation::PARTICIPANT_TRUST_COMPANY,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        SettlLocation out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_SettlLocation(s, out));
            EXPECT_EQ(out, v);
        }
    }
    SettlLocation out{};
    EXPECT_FALSE(parse_SettlLocation(nullptr, out));
    EXPECT_FALSE(parse_SettlLocation("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<SettlLocation>(0xFF)), "");
}

TEST(FIX4_2_EnumsTest, RoundTrips_SecurityType) {
    const SecurityType values[] = {
        SecurityType::WILDCARD,
        SecurityType::BANKERS_ACCEPTANCE,
        SecurityType::CONVERTIBLE_BOND,
        SecurityType::CERTIFICATE_OF_DEPOSIT,
        SecurityType::COLLATERALIZED_MORTGAGE_OBLIGATION,
        SecurityType::CORPORATE_BOND,
        SecurityType::COMMERCIAL_PAPER,
        SecurityType::CORPORATE_PRIVATE_PLACEMENT,
        SecurityType::COMMON_STOCK,
        SecurityType::FEDERAL_HOUSING_AUTHORITY,
        SecurityType::FEDERAL_HOME_LOAN,
        SecurityType::FEDERAL_NATIONAL_MORTGAGE_ASSOCIATION,
        SecurityType::FOREIGN_EXCHANGE_CONTRACT,
        SecurityType::FUTURE,
        SecurityType::GOVERNMENT_NATIONAL_MORTGAGE_ASSOCIATION,
        SecurityType::TREASURIES_AGENCY_DEBENTURE,
        SecurityType::IOETTE_MORTGAGE,
        SecurityType::MUTUAL_FUND,
        SecurityType::MORTGAGE_INTEREST_ONLY,
        SecurityType::MORTGAGE_PRINCIPAL_ONLY,
        SecurityType::MORTGAGE_PRIVATE_PLACEMENT,
        SecurityType::MISCELLANEOUS_PASS_THROUGH,
        SecurityType::MUNICIPAL_BOND,
        SecurityType::NO_SECURITY_TYPE,
        SecurityType::OPTION,
        SecurityType::PREFERRED_STOCK,
        SecurityType::REPURCHASE_AGREEMENT,
        SecurityType::REVERSE_REPURCHASE_AGREEMENT,
        SecurityType::STUDENT_LOAN_MARKETING_ASSOCIATION,
        SecurityType::TIME_DEPOSIT,
        SecurityType::US_TREASURY_BILL_OLD,
        SecurityType::WARRANT,
        SecurityType::CATS_TIGERS_AND_LIONS,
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

TEST(FIX4_2_EnumsTest, RoundTrips_StandInstDbType) {
    const StandInstDbType values[] = {
        StandInstDbType::OTHER,
        StandInstDbType::DTCSID,
        StandInstDbType::THOMSON_ALERT,
        StandInstDbType::A_GLOBAL_CUSTODIAN,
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

TEST(FIX4_2_EnumsTest, RoundTrips_AllocLinkType) {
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

TEST(FIX4_2_EnumsTest, RoundTrips_PutOrCall) {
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

TEST(FIX4_2_EnumsTest, RoundTrips_CoveredOrUncovered) {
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

TEST(FIX4_2_EnumsTest, RoundTrips_CustomerOrFirm) {
    const CustomerOrFirm values[] = {
        CustomerOrFirm::CUSTOMER,
        CustomerOrFirm::FIRM,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        CustomerOrFirm out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_CustomerOrFirm(s, out));
            EXPECT_EQ(out, v);
        }
    }
    CustomerOrFirm out{};
    EXPECT_FALSE(parse_CustomerOrFirm(nullptr, out));
    EXPECT_FALSE(parse_CustomerOrFirm("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<CustomerOrFirm>(0xFF)), "");
}

TEST(FIX4_2_EnumsTest, RoundTrips_AllocHandlInst) {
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

TEST(FIX4_2_EnumsTest, RoundTrips_RoutingType) {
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

TEST(FIX4_2_EnumsTest, RoundTrips_MDUpdateType) {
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

TEST(FIX4_2_EnumsTest, RoundTrips_QuoteStatus) {
    const QuoteStatus values[] = {
        QuoteStatus::ACCEPTED,
        QuoteStatus::CANCEL_FOR_SYMBOL,
        QuoteStatus::CANCELED_FOR_SECURITY_TYPE,
        QuoteStatus::CANCELED_FOR_UNDERLYING,
        QuoteStatus::CANCELED_ALL,
        QuoteStatus::REJECTED,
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

TEST(FIX4_2_EnumsTest, RoundTrips_QuoteCancelType) {
    const QuoteCancelType values[] = {
        QuoteCancelType::CANCEL_FOR_ONE_OR_MORE_SECURITIES,
        QuoteCancelType::CANCEL_FOR_SECURITY_TYPE,
        QuoteCancelType::CANCEL_FOR_UNDERLYING_SECURITY,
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

TEST(FIX4_2_EnumsTest, RoundTrips_QuoteRejectReason) {
    const QuoteRejectReason values[] = {
        QuoteRejectReason::UNKNOWN_SYMBOL,
        QuoteRejectReason::EXCHANGE,
        QuoteRejectReason::QUOTE_REQUEST_EXCEEDS_LIMIT,
        QuoteRejectReason::TOO_LATE_TO_ENTER,
        QuoteRejectReason::UNKNOWN_QUOTE,
        QuoteRejectReason::DUPLICATE_QUOTE,
        QuoteRejectReason::INVALID_BID,
        QuoteRejectReason::INVALID_PRICE,
        QuoteRejectReason::NOT_AUTHORIZED_TO_QUOTE_SECURITY,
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

TEST(FIX4_2_EnumsTest, RoundTrips_QuoteResponseLevel) {
    const QuoteResponseLevel values[] = {
        QuoteResponseLevel::NO_ACKNOWLEDGEMENT,
        QuoteResponseLevel::ACKNOWLEDGE_ONLY_NEGATIVE_OR_ERRONEOUS_QUOTES,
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

TEST(FIX4_2_EnumsTest, RoundTrips_QuoteRequestType) {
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

TEST(FIX4_2_EnumsTest, RoundTrips_SecurityRequestType) {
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

TEST(FIX4_2_EnumsTest, RoundTrips_SecurityResponseType) {
    const SecurityResponseType values[] = {
        SecurityResponseType::ACCEPT_AS_IS,
        SecurityResponseType::ACCEPT_WITH_REVISIONS,
        SecurityResponseType::LIST_OF_SECURITY_TYPES_RETURNED_PER_REQUEST,
        SecurityResponseType::LIST_OF_SECURITIES_RETURNED_PER_REQUEST,
        SecurityResponseType::REJECT_SECURITY_PROPOSAL,
        SecurityResponseType::CANNOT_MATCH_SELECTION_CRITERIA,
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

TEST(FIX4_2_EnumsTest, RoundTrips_SecurityTradingStatus) {
    const SecurityTradingStatus values[] = {
        SecurityTradingStatus::OPENING_DELAY,
        SecurityTradingStatus::MARKET_ON_CLOSE_IMBALANCE_SELL,
        SecurityTradingStatus::NO_MARKET_IMBALANCE,
        SecurityTradingStatus::NO_MARKET_ON_CLOSE_IMBALANCE,
        SecurityTradingStatus::ITS_PRE_OPENING,
        SecurityTradingStatus::NEW_PRICE_INDICATION,
        SecurityTradingStatus::TRADE_DISSEMINATION_TIME,
        SecurityTradingStatus::READY_TO_TRADE,
        SecurityTradingStatus::NOT_AVAILABLE_FOR_TRADING,
        SecurityTradingStatus::NOT_TRADED_ON_THIS_MARKET,
        SecurityTradingStatus::TRADING_HALT,
        SecurityTradingStatus::UNKNOWN_OR_INVALID,
        SecurityTradingStatus::RESUME,
        SecurityTradingStatus::NO_OPEN,
        SecurityTradingStatus::PRICE_INDICATION,
        SecurityTradingStatus::TRADING_RANGE_INDICATION,
        SecurityTradingStatus::MARKET_IMBALANCE_BUY,
        SecurityTradingStatus::MARKET_IMBALANCE_SELL,
        SecurityTradingStatus::MARKET_ON_CLOSE_IMBALANCE_BUY,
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

TEST(FIX4_2_EnumsTest, RoundTrips_Adjustment) {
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

TEST(FIX4_2_EnumsTest, RoundTrips_TradSesMethod) {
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

TEST(FIX4_2_EnumsTest, RoundTrips_TradSesMode) {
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

TEST(FIX4_2_EnumsTest, RoundTrips_TradSesStatus) {
    const TradSesStatus values[] = {
        TradSesStatus::HALTED,
        TradSesStatus::OPEN,
        TradSesStatus::CLOSED,
        TradSesStatus::PRE_OPEN,
        TradSesStatus::PRE_CLOSE,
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

TEST(FIX4_2_EnumsTest, RoundTrips_MessageEncoding) {
    const MessageEncoding values[] = {
        MessageEncoding::EUCJP,
        MessageEncoding::ISO2022_JP,
        MessageEncoding::SHIFT_JIS,
        MessageEncoding::UTF8,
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

TEST(FIX4_2_EnumsTest, RoundTrips_QuoteEntryRejectReason) {
    const QuoteEntryRejectReason values[] = {
        QuoteEntryRejectReason::UNKNOWN_SYMBOL,
        QuoteEntryRejectReason::EXCHANGE,
        QuoteEntryRejectReason::QUOTE_EXCEEDS_LIMIT,
        QuoteEntryRejectReason::TOO_LATE_TO_ENTER,
        QuoteEntryRejectReason::UNKNOWN_QUOTE,
        QuoteEntryRejectReason::DUPLICATE_QUOTE,
        QuoteEntryRejectReason::INVALID_BID_ASK_SPREAD,
        QuoteEntryRejectReason::INVALID_PRICE,
        QuoteEntryRejectReason::NOT_AUTHORIZED_TO_QUOTE_SECURITY,
    };
    for (const auto v : values) {
        const char *s = to_cstr(v);
        ASSERT_NE(s, nullptr);
        QuoteEntryRejectReason out{};
        if (*s != '\0') {
            EXPECT_TRUE(parse_QuoteEntryRejectReason(s, out));
            EXPECT_EQ(out, v);
        }
    }
    QuoteEntryRejectReason out{};
    EXPECT_FALSE(parse_QuoteEntryRejectReason(nullptr, out));
    EXPECT_FALSE(parse_QuoteEntryRejectReason("~~~", out));
    EXPECT_STREQ(to_cstr(static_cast<QuoteEntryRejectReason>(0xFF)), "");
}

TEST(FIX4_2_EnumsTest, RoundTrips_SessionRejectReason) {
    const SessionRejectReason values[] = {
        SessionRejectReason::INVALID_TAG_NUMBER,
        SessionRejectReason::REQUIRED_TAG_MISSING,
        SessionRejectReason::SENDING_TIME_ACCURACY_PROBLEM,
        SessionRejectReason::INVALID_MSG_TYPE,
        SessionRejectReason::TAG_NOT_DEFINED_FOR_THIS_MESSAGE_TYPE,
        SessionRejectReason::UNDEFINED_TAG,
        SessionRejectReason::TAG_SPECIFIED_WITHOUT_A_VALUE,
        SessionRejectReason::VALUE_IS_INCORRECT,
        SessionRejectReason::INCORRECT_DATA_FORMAT_FOR_VALUE,
        SessionRejectReason::DECRYPTION_PROBLEM,
        SessionRejectReason::SIGNATURE_PROBLEM,
        SessionRejectReason::COMP_ID_PROBLEM,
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

TEST(FIX4_2_EnumsTest, RoundTrips_ExecRestatementReason) {
    const ExecRestatementReason values[] = {
        ExecRestatementReason::GT_CORPORATE_ACTION,
        ExecRestatementReason::GT_RENEWAL,
        ExecRestatementReason::VERBAL_CHANGE,
        ExecRestatementReason::REPRICING_OF_ORDER,
        ExecRestatementReason::BROKER_OPTION,
        ExecRestatementReason::PARTIAL_DECLINE_OF_ORDER_QTY,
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

TEST(FIX4_2_EnumsTest, RoundTrips_BusinessRejectReason) {
    const BusinessRejectReason values[] = {
        BusinessRejectReason::OTHER,
        BusinessRejectReason::UNKNOWN_ID,
        BusinessRejectReason::UNKNOWN_SECURITY,
        BusinessRejectReason::UNSUPPORTED_MESSAGE_TYPE,
        BusinessRejectReason::APPLICATION_NOT_AVAILABLE,
        BusinessRejectReason::CONDITIONALLY_REQUIRED_FIELD_MISSING,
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

TEST(FIX4_2_EnumsTest, RoundTrips_LiquidityIndType) {
    const LiquidityIndType values[] = {
        LiquidityIndType::FIVE_DAY_MOVING_AVERAGE,
        LiquidityIndType::TWENTY_DAY_MOVING_AVERAGE,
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

TEST(FIX4_2_EnumsTest, RoundTrips_ProgRptReqs) {
    const ProgRptReqs values[] = {
        ProgRptReqs::BUY_SIDE_REQUESTS,
        ProgRptReqs::SELL_SIDE_SENDS,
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

TEST(FIX4_2_EnumsTest, RoundTrips_IncTaxInd) {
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

TEST(FIX4_2_EnumsTest, RoundTrips_PriceType) {
    const PriceType values[] = {
        PriceType::PERCENTAGE,
        PriceType::PER_UNIT,
        PriceType::FIXED_AMOUNT,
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

TEST(FIX4_2_EnumsTest, RoundTrips_GTBookingInst) {
    const GTBookingInst values[] = {
        GTBookingInst::BOOK_OUT_ALL_TRADES_ON_DAY_OF_EXECUTION,
        GTBookingInst::ACCUMULATE_UNTIL_FILLED_OR_EXPIRED,
        GTBookingInst::ACCUMULATE_UNTIL_VERBALLLY_NOTIFIED_OTHERWISE,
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

TEST(FIX4_2_EnumsTest, RoundTrips_NetGrossInd) {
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

TEST(FIX4_2_EnumsTest, MaskHelpers_ExecInst) {
    ExecInstMask m = 0;
    EXPECT_FALSE(parse_ExecInst(nullptr, m));
    ASSERT_TRUE(parse_ExecInst(" 0123456789ABCDEFGILMNOPRSTUVW~", m));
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

TEST(FIX4_2_EnumsTest, MaskHelpers_QuoteCondition) {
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

TEST(FIX4_2_EnumsTest, MaskHelpers_TradeCondition) {
    TradeConditionMask m = 0;
    EXPECT_FALSE(parse_TradeCondition(nullptr, m));
    ASSERT_TRUE(parse_TradeCondition(" ABCDEFGHIJKLMN~", m));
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

TEST(FIX4_2_EnumsTest, SampleMapMissingKeyReturnsEmpty) {
    EXPECT_TRUE(fix42::samples::map_samples["__missing_sample__"].empty());
}
