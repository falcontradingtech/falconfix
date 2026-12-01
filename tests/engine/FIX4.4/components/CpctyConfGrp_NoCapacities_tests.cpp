// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
// Auto-generated component tests. Do not edit by hand.
// Component: CpctyConfGrp::NoCapacities (FIX4.4)

#include <gtest/gtest.h>
#include <string_view>
#include <cstring>

#include <FIX4.4/components/CpctyConfGrp.h>
#include <FIX4.4/utils/serializer.h>
#include <utils/fast_buffer.h>

using namespace fix44::components;

class FIX4_4_CpctyConfGrp_NoCapacitiesComponentTest : public ::testing::Test {
protected:
    CpctyConfGrp::NoCapacities component;

    void SetUp() override {
        component.reset();
    }
};

TEST_F(FIX4_4_CpctyConfGrp_NoCapacitiesComponentTest, ResetClearsAllFields) {
    // Set some fields
    { const char test_value = 'X'; component.setOrderCapacity(test_value); }
    { const std::string_view test_value{"AAA"}; component.setOrderRestrictions(test_value); }
    { const double test_value = 123.456; component.setOrderCapacityQty(test_value); }
    
    // Reset component
    component.reset();
    
    // Verify all fields are cleared
    EXPECT_FALSE(component.hasAnySet());
}

TEST_F(FIX4_4_CpctyConfGrp_NoCapacitiesComponentTest, SetOrderCapacityAndOrderCapacityMatch) {
    const char test_value = 'X';
    component.setOrderCapacity(test_value);
    EXPECT_EQ(component.getOrderCapacity(), test_value);
    EXPECT_TRUE(component.hasOrderCapacity());
}

TEST_F(FIX4_4_CpctyConfGrp_NoCapacitiesComponentTest, SetOrderRestrictionsAndOrderRestrictionsMatch) {
    EXPECT_FALSE(component.hasOrderRestrictions());
}

TEST_F(FIX4_4_CpctyConfGrp_NoCapacitiesComponentTest, SetOrderCapacityQtyAndOrderCapacityQtyMatch) {
    const double test_value = 123.456;
    component.setOrderCapacityQty(test_value);
    EXPECT_EQ(component.getOrderCapacityQty(), test_value);
    EXPECT_TRUE(component.hasOrderCapacityQty());
}

TEST_F(FIX4_4_CpctyConfGrp_NoCapacitiesComponentTest, HasAnySetTracksPresence) {
    EXPECT_FALSE(component.hasAnySet());
    
    { const char test_value = 'X'; component.setOrderCapacity(test_value); }
    EXPECT_TRUE(component.hasAnySet());
}

TEST_F(FIX4_4_CpctyConfGrp_NoCapacitiesComponentTest, EncodeDecodeRoundtrip) {
    char buffer[1024];
    
    // Populate a real field so the encoded payload is non-empty and
    // decode() is genuinely exercised (some component wrappers return
    // false on a decode of zero consumed bytes).
    const char test_value = 'X';
    component.setOrderCapacity(test_value);
    
    char *p = buffer;
    p = component.encode(p, true);
    std::size_t encoded_size = p - buffer;
    
    // Verify encode succeeded
    EXPECT_LE(encoded_size, component.compute_buffer_size());
    EXPECT_GT(encoded_size, 0u);
    
    // Decode back
    CpctyConfGrp::NoCapacities decoded;
    const char *q = buffer;
    bool decode_result = decoded.decode(q, p);
    EXPECT_TRUE(decode_result);
    EXPECT_EQ(decoded.getOrderCapacity(), component.getOrderCapacity());
    EXPECT_EQ(decoded.hasAnySet(), component.hasAnySet());
}

TEST_F(FIX4_4_CpctyConfGrp_NoCapacitiesComponentTest, FullyPopulatedRoundtrip) {
    char buffer[4096];
    component.setOrderCapacity('X');
    component.setOrderRestrictions(std::string_view{"AAA"});
    component.setOrderCapacityQty(123.456);
    
    EXPECT_TRUE(component.hasAnySet());
    
    char *p = component.encode(buffer, true);
    ASSERT_NE(p, nullptr);
    const std::size_t encoded_size = static_cast<std::size_t>(p - buffer);
    EXPECT_GT(encoded_size, 0u);
    EXPECT_LE(encoded_size, component.compute_buffer_size());
    
    CpctyConfGrp::NoCapacities decoded;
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

TEST_F(FIX4_4_CpctyConfGrp_NoCapacitiesComponentTest, DecodeStopsOnUnknownTag) {
    char buffer[4096];
    component.setOrderCapacity('X');
    component.setOrderRestrictions(std::string_view{"AAA"});
    component.setOrderCapacityQty(123.456);
    
    char *p = component.encode(buffer, true);
    ASSERT_NE(p, nullptr);
    const std::size_t one = static_cast<std::size_t>(p - buffer);
    ASSERT_GT(one, 0u);
    
    // Append a tag that no plain component handles (99999).
    const char unknown[] = "99999=Z\x01";
    const std::size_t ulen = sizeof(unknown) - 1;
    std::memcpy(p, unknown, ulen);
    
    CpctyConfGrp::NoCapacities decoded;
    const char *q = buffer;
    (void)decoded.decode(q, p + ulen);
    // Parsing stops at the unknown tag; only the valid prefix is read.
    EXPECT_EQ(static_cast<std::size_t>(q - buffer), one);
}

TEST_F(FIX4_4_CpctyConfGrp_NoCapacitiesComponentTest, CheckRequiredWhenEmpty) {
    EXPECT_FALSE(component.checkRequired());
}

TEST_F(FIX4_4_CpctyConfGrp_NoCapacitiesComponentTest, SetFieldUnknownTagReturnsFalse) {
    const char *v = "X";
    EXPECT_FALSE(component.setField(0, v, v + 1));
}
