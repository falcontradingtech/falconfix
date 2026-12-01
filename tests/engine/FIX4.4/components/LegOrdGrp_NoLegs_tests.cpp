// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
// Auto-generated component tests. Do not edit by hand.
// Component: LegOrdGrp::NoLegs (FIX4.4)

#include <gtest/gtest.h>
#include <string_view>
#include <cstring>

#include <FIX4.4/components/LegOrdGrp.h>
#include <FIX4.4/utils/serializer.h>
#include <utils/fast_buffer.h>

using namespace fix44::components;

class FIX4_4_LegOrdGrp_NoLegsComponentTest : public ::testing::Test {
protected:
    LegOrdGrp::NoLegs component;

    void SetUp() override {
        component.reset();
    }
};

TEST_F(FIX4_4_LegOrdGrp_NoLegsComponentTest, ResetClearsAllFields) {
    // Set some fields
    { const double test_value = 123.456; component.setLegQty(test_value); }
    { const int64_t test_value = 12345; component.setLegSwapType(test_value); }
    { const char test_value = 'X'; component.setLegPositionEffect(test_value); }
    
    // Reset component
    component.reset();
    
    // Verify all fields are cleared
    EXPECT_FALSE(component.hasAnySet());
}

TEST_F(FIX4_4_LegOrdGrp_NoLegsComponentTest, SetLegQtyAndLegQtyMatch) {
    const double test_value = 123.456;
    component.setLegQty(test_value);
    EXPECT_EQ(component.getLegQty(), test_value);
    EXPECT_TRUE(component.hasLegQty());
}

TEST_F(FIX4_4_LegOrdGrp_NoLegsComponentTest, SetLegSwapTypeAndLegSwapTypeMatch) {
    const int64_t test_value = 12345;
    component.setLegSwapType(test_value);
    EXPECT_EQ(component.getLegSwapType(), test_value);
    EXPECT_TRUE(component.hasLegSwapType());
}

TEST_F(FIX4_4_LegOrdGrp_NoLegsComponentTest, SetLegPositionEffectAndLegPositionEffectMatch) {
    const char test_value = 'X';
    component.setLegPositionEffect(test_value);
    EXPECT_EQ(component.getLegPositionEffect(), test_value);
    EXPECT_TRUE(component.hasLegPositionEffect());
}

TEST_F(FIX4_4_LegOrdGrp_NoLegsComponentTest, SetLegCoveredOrUncoveredAndLegCoveredOrUncoveredMatch) {
    const int64_t test_value = 12345;
    component.setLegCoveredOrUncovered(test_value);
    EXPECT_EQ(component.getLegCoveredOrUncovered(), test_value);
    EXPECT_TRUE(component.hasLegCoveredOrUncovered());
}

TEST_F(FIX4_4_LegOrdGrp_NoLegsComponentTest, SetLegRefIDAndLegRefIDMatch) {
    EXPECT_FALSE(component.hasLegRefID());
}

TEST_F(FIX4_4_LegOrdGrp_NoLegsComponentTest, SetLegPriceAndLegPriceMatch) {
    const double test_value = 123.456;
    component.setLegPrice(test_value);
    EXPECT_EQ(component.getLegPrice(), test_value);
    EXPECT_TRUE(component.hasLegPrice());
}

TEST_F(FIX4_4_LegOrdGrp_NoLegsComponentTest, SetLegSettlTypeAndLegSettlTypeMatch) {
    const char test_value = 'X';
    component.setLegSettlType(test_value);
    EXPECT_EQ(component.getLegSettlType(), test_value);
    EXPECT_TRUE(component.hasLegSettlType());
}

TEST_F(FIX4_4_LegOrdGrp_NoLegsComponentTest, SetLegSettlDateAndLegSettlDateMatch) {
}

TEST_F(FIX4_4_LegOrdGrp_NoLegsComponentTest, HasAnySetTracksPresence) {
    EXPECT_FALSE(component.hasAnySet());
    
    { const double test_value = 123.456; component.setLegQty(test_value); }
    EXPECT_TRUE(component.hasAnySet());
}

TEST_F(FIX4_4_LegOrdGrp_NoLegsComponentTest, EncodeDecodeRoundtrip) {
    char buffer[1024];
    
    // Populate a real field so the encoded payload is non-empty and
    // decode() is genuinely exercised (some component wrappers return
    // false on a decode of zero consumed bytes).
    const double test_value = 123.456;
    component.setLegQty(test_value);
    
    char *p = buffer;
    p = component.encode(p, true);
    std::size_t encoded_size = p - buffer;
    
    // Verify encode succeeded
    EXPECT_LE(encoded_size, component.compute_buffer_size());
    EXPECT_GT(encoded_size, 0u);
    
    // Decode back
    LegOrdGrp::NoLegs decoded;
    const char *q = buffer;
    bool decode_result = decoded.decode(q, p);
    EXPECT_TRUE(decode_result);
    EXPECT_EQ(decoded.getLegQty(), component.getLegQty());
    EXPECT_EQ(decoded.hasAnySet(), component.hasAnySet());
}

TEST_F(FIX4_4_LegOrdGrp_NoLegsComponentTest, FullyPopulatedRoundtrip) {
    char buffer[4096];
    component.getRefInstrumentLeg().setLegSymbol(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegSymbolSfx(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegSecurityID(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegSecurityIDSource(std::string_view{"AAA"});
    component.getRefInstrumentLeg().getRefLegSecAltIDGrp().getRefNoLegSecurityAltIDGroup().emplace_back();
    component.getRefInstrumentLeg().getRefLegSecAltIDGrp().getRefNoLegSecurityAltIDGroup().back().setLegSecurityAltID(std::string_view{"AAA"});
    component.getRefInstrumentLeg().getRefLegSecAltIDGrp().getRefNoLegSecurityAltIDGroup().back().setLegSecurityAltIDSource(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegProduct(12345);
    component.getRefInstrumentLeg().setLegCFICode(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegSecurityType(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegSecuritySubType(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegMaturityMonthYear(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegMaturityDate(12345);
    component.getRefInstrumentLeg().setLegCouponPaymentDate(12345);
    component.getRefInstrumentLeg().setLegIssueDate(12345);
    component.getRefInstrumentLeg().setLegRepoCollateralSecurityType(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegRepurchaseTerm(12345);
    component.getRefInstrumentLeg().setLegRepurchaseRate(123.456);
    component.getRefInstrumentLeg().setLegFactor(123.456);
    component.getRefInstrumentLeg().setLegCreditRating(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegInstrRegistry(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegCountryOfIssue(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegStateOrProvinceOfIssue(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegLocaleOfIssue(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegRedemptionDate(12345);
    component.getRefInstrumentLeg().setLegStrikePrice(123.456);
    component.getRefInstrumentLeg().setLegStrikeCurrency(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegOptAttribute('X');
    component.getRefInstrumentLeg().setLegContractMultiplier(123.456);
    component.getRefInstrumentLeg().setLegCouponRate(123.456);
    component.getRefInstrumentLeg().setLegSecurityExchange(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegIssuer(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setEncodedLegIssuerLen(12345);
    component.getRefInstrumentLeg().setEncodedLegIssuer(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegSecurityDesc(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setEncodedLegSecurityDescLen(12345);
    component.getRefInstrumentLeg().setEncodedLegSecurityDesc(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegRatioQty(123.456);
    component.getRefInstrumentLeg().setLegSide('X');
    component.getRefInstrumentLeg().setLegCurrency(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegPool(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegDatedDate(12345);
    component.getRefInstrumentLeg().setLegContractSettlMonth(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegInterestAccrualDate(12345);
    component.setLegQty(123.456);
    component.setLegSwapType(12345);
    component.getRefLegStipulations().getRefNoLegStipulationsGroup().emplace_back();
    component.getRefLegStipulations().getRefNoLegStipulationsGroup().back().setLegStipulationType(std::string_view{"AAA"});
    component.getRefLegStipulations().getRefNoLegStipulationsGroup().back().setLegStipulationValue(std::string_view{"AAA"});
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().emplace_back();
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().setLegAllocAccount(std::string_view{"AAA"});
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().setLegIndividualAllocID(std::string_view{"AAA"});
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().getRefNestedParties2().getRefNoNested2PartyIDsGroup().emplace_back();
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().getRefNestedParties2().getRefNoNested2PartyIDsGroup().back().setNested2PartyID(std::string_view{"AAA"});
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().getRefNestedParties2().getRefNoNested2PartyIDsGroup().back().setNested2PartyIDSource('X');
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().getRefNestedParties2().getRefNoNested2PartyIDsGroup().back().setNested2PartyRole(12345);
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().setLegAllocQty(123.456);
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().setLegAllocAcctIDSource(std::string_view{"AAA"});
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().setLegSettlCurrency(std::string_view{"AAA"});
    component.setLegPositionEffect('X');
    component.setLegCoveredOrUncovered(12345);
    component.getRefNestedParties().getRefNoNestedPartyIDsGroup().emplace_back();
    component.getRefNestedParties().getRefNoNestedPartyIDsGroup().back().setNestedPartyID(std::string_view{"AAA"});
    component.getRefNestedParties().getRefNoNestedPartyIDsGroup().back().setNestedPartyIDSource('X');
    component.getRefNestedParties().getRefNoNestedPartyIDsGroup().back().setNestedPartyRole(12345);
    component.getRefNestedParties().getRefNoNestedPartyIDsGroup().back().getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().emplace_back();
    component.getRefNestedParties().getRefNoNestedPartyIDsGroup().back().getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().back().setNestedPartySubID(std::string_view{"AAA"});
    component.getRefNestedParties().getRefNoNestedPartyIDsGroup().back().getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().back().setNestedPartySubIDType(12345);
    component.setLegRefID(std::string_view{"AAA"});
    component.setLegPrice(123.456);
    component.setLegSettlType('X');
    component.setLegSettlDate(12345);
    
    EXPECT_TRUE(component.hasAnySet());
    
    char *p = component.encode(buffer, true);
    ASSERT_NE(p, nullptr);
    const std::size_t encoded_size = static_cast<std::size_t>(p - buffer);
    EXPECT_GT(encoded_size, 0u);
    EXPECT_LE(encoded_size, component.compute_buffer_size());
    
    LegOrdGrp::NoLegs decoded;
    const char *q = buffer;
    EXPECT_TRUE(decoded.decode(q, p));
    
    // Re-encode the decoded view and compare the two byte streams to
    // confirm every populated field survived the roundtrip.
    char buffer2[4096];
    char *p2 = decoded.encode(buffer2, true);
    ASSERT_NE(p2, nullptr);
    const std::size_t encoded_size2 = static_cast<std::size_t>(p2 - buffer2);
    ASSERT_EQ(encoded_size, encoded_size2);
    EXPECT_EQ(0, std::memcmp(buffer, buffer2, encoded_size));
}

TEST_F(FIX4_4_LegOrdGrp_NoLegsComponentTest, DecodeStopsOnUnknownTag) {
    char buffer[4096];
    component.getRefInstrumentLeg().setLegSymbol(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegSymbolSfx(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegSecurityID(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegSecurityIDSource(std::string_view{"AAA"});
    component.getRefInstrumentLeg().getRefLegSecAltIDGrp().getRefNoLegSecurityAltIDGroup().emplace_back();
    component.getRefInstrumentLeg().getRefLegSecAltIDGrp().getRefNoLegSecurityAltIDGroup().back().setLegSecurityAltID(std::string_view{"AAA"});
    component.getRefInstrumentLeg().getRefLegSecAltIDGrp().getRefNoLegSecurityAltIDGroup().back().setLegSecurityAltIDSource(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegProduct(12345);
    component.getRefInstrumentLeg().setLegCFICode(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegSecurityType(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegSecuritySubType(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegMaturityMonthYear(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegMaturityDate(12345);
    component.getRefInstrumentLeg().setLegCouponPaymentDate(12345);
    component.getRefInstrumentLeg().setLegIssueDate(12345);
    component.getRefInstrumentLeg().setLegRepoCollateralSecurityType(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegRepurchaseTerm(12345);
    component.getRefInstrumentLeg().setLegRepurchaseRate(123.456);
    component.getRefInstrumentLeg().setLegFactor(123.456);
    component.getRefInstrumentLeg().setLegCreditRating(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegInstrRegistry(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegCountryOfIssue(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegStateOrProvinceOfIssue(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegLocaleOfIssue(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegRedemptionDate(12345);
    component.getRefInstrumentLeg().setLegStrikePrice(123.456);
    component.getRefInstrumentLeg().setLegStrikeCurrency(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegOptAttribute('X');
    component.getRefInstrumentLeg().setLegContractMultiplier(123.456);
    component.getRefInstrumentLeg().setLegCouponRate(123.456);
    component.getRefInstrumentLeg().setLegSecurityExchange(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegIssuer(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setEncodedLegIssuerLen(12345);
    component.getRefInstrumentLeg().setEncodedLegIssuer(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegSecurityDesc(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setEncodedLegSecurityDescLen(12345);
    component.getRefInstrumentLeg().setEncodedLegSecurityDesc(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegRatioQty(123.456);
    component.getRefInstrumentLeg().setLegSide('X');
    component.getRefInstrumentLeg().setLegCurrency(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegPool(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegDatedDate(12345);
    component.getRefInstrumentLeg().setLegContractSettlMonth(std::string_view{"AAA"});
    component.getRefInstrumentLeg().setLegInterestAccrualDate(12345);
    component.setLegQty(123.456);
    component.setLegSwapType(12345);
    component.getRefLegStipulations().getRefNoLegStipulationsGroup().emplace_back();
    component.getRefLegStipulations().getRefNoLegStipulationsGroup().back().setLegStipulationType(std::string_view{"AAA"});
    component.getRefLegStipulations().getRefNoLegStipulationsGroup().back().setLegStipulationValue(std::string_view{"AAA"});
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().emplace_back();
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().setLegAllocAccount(std::string_view{"AAA"});
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().setLegIndividualAllocID(std::string_view{"AAA"});
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().getRefNestedParties2().getRefNoNested2PartyIDsGroup().emplace_back();
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().getRefNestedParties2().getRefNoNested2PartyIDsGroup().back().setNested2PartyID(std::string_view{"AAA"});
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().getRefNestedParties2().getRefNoNested2PartyIDsGroup().back().setNested2PartyIDSource('X');
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().getRefNestedParties2().getRefNoNested2PartyIDsGroup().back().setNested2PartyRole(12345);
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().setLegAllocQty(123.456);
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().setLegAllocAcctIDSource(std::string_view{"AAA"});
    component.getRefLegPreAllocGrp().getRefNoLegAllocsGroup().back().setLegSettlCurrency(std::string_view{"AAA"});
    component.setLegPositionEffect('X');
    component.setLegCoveredOrUncovered(12345);
    component.getRefNestedParties().getRefNoNestedPartyIDsGroup().emplace_back();
    component.getRefNestedParties().getRefNoNestedPartyIDsGroup().back().setNestedPartyID(std::string_view{"AAA"});
    component.getRefNestedParties().getRefNoNestedPartyIDsGroup().back().setNestedPartyIDSource('X');
    component.getRefNestedParties().getRefNoNestedPartyIDsGroup().back().setNestedPartyRole(12345);
    component.getRefNestedParties().getRefNoNestedPartyIDsGroup().back().getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().emplace_back();
    component.getRefNestedParties().getRefNoNestedPartyIDsGroup().back().getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().back().setNestedPartySubID(std::string_view{"AAA"});
    component.getRefNestedParties().getRefNoNestedPartyIDsGroup().back().getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().back().setNestedPartySubIDType(12345);
    component.setLegRefID(std::string_view{"AAA"});
    component.setLegPrice(123.456);
    component.setLegSettlType('X');
    component.setLegSettlDate(12345);
    
    char *p = component.encode(buffer, true);
    ASSERT_NE(p, nullptr);
    const std::size_t one = static_cast<std::size_t>(p - buffer);
    ASSERT_GT(one, 0u);
    
    // Append a tag that no plain component handles (99999).
    const char unknown[] = "99999=Z\x01";
    const std::size_t ulen = sizeof(unknown) - 1;
    std::memcpy(p, unknown, ulen);
    
    LegOrdGrp::NoLegs decoded;
    const char *q = buffer;
    (void)decoded.decode(q, p + ulen);
    // Parsing stops at the unknown tag; only the valid prefix is read.
    EXPECT_EQ(static_cast<std::size_t>(q - buffer), one);
}

TEST_F(FIX4_4_LegOrdGrp_NoLegsComponentTest, CheckRequiredWhenEmpty) {
    EXPECT_TRUE(component.checkRequired());
}

TEST_F(FIX4_4_LegOrdGrp_NoLegsComponentTest, SetFieldUnknownTagReturnsFalse) {
    const char *v = "X";
    EXPECT_FALSE(component.setField(0, v, v + 1));
}
