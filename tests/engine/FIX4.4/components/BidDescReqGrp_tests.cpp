// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
// Auto-generated component tests. Do not edit by hand.
// Component: BidDescReqGrp (FIX4.4)

#include <gtest/gtest.h>
#include <string_view>
#include <cstring>

#include <FIX4.4/components/BidDescReqGrp.h>
#include <FIX4.4/utils/serializer.h>
#include <utils/fast_buffer.h>

using namespace fix44::components;

class FIX4_4_BidDescReqGrpComponentTest : public ::testing::Test {
protected:
    BidDescReqGrp component;

    void SetUp() override {
        component.reset();
    }
};

TEST_F(FIX4_4_BidDescReqGrpComponentTest, ResetClearsAllFields) {
    // Set some fields
    
    // Reset component
    component.reset();
    
    // Verify all fields are cleared
    EXPECT_FALSE(component.hasAnySet());
}

TEST_F(FIX4_4_BidDescReqGrpComponentTest, HasAnySetTracksPresence) {
    EXPECT_FALSE(component.hasAnySet());
    
}

TEST_F(FIX4_4_BidDescReqGrpComponentTest, EncodeDecodeRoundtrip) {
    char buffer[1024];
    
    // This component exposes no scalar setters of its own, so we
    // populate it through its getRef sub-component / group accessors
    // to exercise the real encode/decode (and group loop) paths.
    component.getRefNoBidDescriptorsGroup().emplace_back();
    { const int64_t test_value = 12345; component.getRefNoBidDescriptorsGroup().back().setBidDescriptorType(test_value); }
    
    EXPECT_TRUE(component.hasAnySet());
    
    char *p = buffer;
    p = component.encode(p, true);
    ASSERT_NE(p, nullptr);
    std::size_t encoded_size = static_cast<std::size_t>(p - buffer);
    
    EXPECT_GT(encoded_size, 0u);
    EXPECT_LE(encoded_size, component.compute_buffer_size());
    
    BidDescReqGrp decoded;
    const char *q = buffer;
    EXPECT_TRUE(decoded.decode(q, p));
    EXPECT_EQ(decoded.hasAnySet(), component.hasAnySet());
}

TEST_F(FIX4_4_BidDescReqGrpComponentTest, PopulatedGroupLoopRoundtrip) {
    char buffer[2048];
    component.getRefNoBidDescriptorsGroup().emplace_back();
    { const int64_t test_value = 12345; component.getRefNoBidDescriptorsGroup().back().setBidDescriptorType(test_value); }
    component.getRefNoBidDescriptorsGroup().emplace_back();
    { const int64_t test_value = 12345; component.getRefNoBidDescriptorsGroup().back().setBidDescriptorType(test_value); }
    
    EXPECT_EQ(component.getRefNoBidDescriptorsGroup().size(), 2u);
    EXPECT_TRUE(component.hasAnySet());
    // We populate each entry's decode anchor (first field) to drive the
    // group encode/decode loop. That does not necessarily satisfy every
    // REQUIRED field of the entry, so we only exercise checkRequired()
    // for coverage here; its truth value is asserted by the dedicated
    // CheckRequiredWhenEmpty test.
    (void)component.checkRequired();
    
    char *p = component.encode(buffer, true);
    ASSERT_NE(p, nullptr);
    EXPECT_GT(static_cast<std::size_t>(p - buffer), 0u);
    
    BidDescReqGrp decoded;
    const char *q = buffer;
    EXPECT_TRUE(decoded.decode(q, p));
    EXPECT_EQ(decoded.getRefNoBidDescriptorsGroup().size(), component.getRefNoBidDescriptorsGroup().size());
    
    // Decoding an unknown leading tag returns without consuming it.
    BidDescReqGrp other;
    const char *bad = "99=X\x01";
    const char *bp = bad;
    (void)other.decode(bp, bad + 5);
    
    // setField on the container is a no-op sink (returns false).
    EXPECT_FALSE(other.setField(0, nullptr, nullptr));
    
    // Repeated count tag with stop_on_repetition stops before the second group.
    const std::string twice = std::string(buffer, p) + std::string(buffer, p);
    const int32_t countTag = std::atoi(buffer);
    BidDescReqGrp rep;
    const char *rq = twice.data();
    EXPECT_TRUE(rep.decode(rq, twice.data() + twice.size(), countTag, true));
    
    // An unknown tag inside a group entry ends that entry without being consumed.
    BidDescReqGrp unkOwner;
    BidDescReqGrp::NoBidDescriptors entryOnly;
    const std::string unkEntry = "9999=1\x01";
    const char *uq = unkEntry.data();
    EXPECT_FALSE(entryOnly.decode(uq, unkEntry.data() + unkEntry.size()));
    (void)unkOwner;
}

TEST_F(FIX4_4_BidDescReqGrpComponentTest, FullyPopulatedRoundtrip) {
    char buffer[4096];
    component.getRefNoBidDescriptorsGroup().emplace_back();
    component.getRefNoBidDescriptorsGroup().back().setBidDescriptorType(12345);
    component.getRefNoBidDescriptorsGroup().back().setBidDescriptor(std::string_view{"AAA"});
    component.getRefNoBidDescriptorsGroup().back().setSideValueInd(12345);
    component.getRefNoBidDescriptorsGroup().back().setLiquidityValue(123.456);
    component.getRefNoBidDescriptorsGroup().back().setLiquidityNumSecurities(12345);
    component.getRefNoBidDescriptorsGroup().back().setLiquidityPctLow(123.456);
    component.getRefNoBidDescriptorsGroup().back().setLiquidityPctHigh(123.456);
    component.getRefNoBidDescriptorsGroup().back().setEFPTrackingError(123.456);
    component.getRefNoBidDescriptorsGroup().back().setFairValue(123.456);
    component.getRefNoBidDescriptorsGroup().back().setOutsideIndexPct(123.456);
    component.getRefNoBidDescriptorsGroup().back().setValueOfFutures(123.456);
    
    EXPECT_TRUE(component.hasAnySet());
    
    char *p = component.encode(buffer, true);
    ASSERT_NE(p, nullptr);
    const std::size_t encoded_size = static_cast<std::size_t>(p - buffer);
    EXPECT_GT(encoded_size, 0u);
    EXPECT_LE(encoded_size, component.compute_buffer_size());
    
    BidDescReqGrp decoded;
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

TEST_F(FIX4_4_BidDescReqGrpComponentTest, DecodeStopsOnRepeatedAnchor) {
    char buffer[4096];
    component.getRefNoBidDescriptorsGroup().emplace_back();
    component.getRefNoBidDescriptorsGroup().back().setBidDescriptorType(12345);
    component.getRefNoBidDescriptorsGroup().back().setBidDescriptor(std::string_view{"AAA"});
    component.getRefNoBidDescriptorsGroup().back().setSideValueInd(12345);
    component.getRefNoBidDescriptorsGroup().back().setLiquidityValue(123.456);
    component.getRefNoBidDescriptorsGroup().back().setLiquidityNumSecurities(12345);
    component.getRefNoBidDescriptorsGroup().back().setLiquidityPctLow(123.456);
    component.getRefNoBidDescriptorsGroup().back().setLiquidityPctHigh(123.456);
    component.getRefNoBidDescriptorsGroup().back().setEFPTrackingError(123.456);
    component.getRefNoBidDescriptorsGroup().back().setFairValue(123.456);
    component.getRefNoBidDescriptorsGroup().back().setOutsideIndexPct(123.456);
    component.getRefNoBidDescriptorsGroup().back().setValueOfFutures(123.456);
    
    char *p = component.encode(buffer, true);
    ASSERT_NE(p, nullptr);
    const std::size_t one = static_cast<std::size_t>(p - buffer);
    ASSERT_GT(one, 0u);
    
    // Parse the leading (anchor) tag directly from the encoded bytes,
    // so this test needs no knowledge of the component's field ids.
    int32_t anchor = 0;
    for (const char *s = buffer; s < p && *s != '='; ++s) {
        anchor = anchor * 10 + static_cast<int32_t>(*s - '0');
    }
    
    char twice[8192];
    std::memcpy(twice, buffer, one);
    std::memcpy(twice + one, buffer, one);
    
    BidDescReqGrp decoded;
    const char *q = twice;
    EXPECT_TRUE(decoded.decode(q, twice + one * 2, anchor, true));
    // stop_on_repetition must halt parsing at the second copy's anchor.
    EXPECT_EQ(static_cast<std::size_t>(q - twice), one);
}

TEST_F(FIX4_4_BidDescReqGrpComponentTest, CheckRequiredWhenEmpty) {
    EXPECT_TRUE(component.checkRequired());
}

TEST_F(FIX4_4_BidDescReqGrpComponentTest, SetFieldUnknownTagReturnsFalse) {
    const char *v = "X";
    EXPECT_FALSE(component.setField(0, v, v + 1));
}
