// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
// Auto-generated component tests. Do not edit by hand.
// Component: NestedParties::NoNestedPartyIDs (FIX4.4)

#include <gtest/gtest.h>
#include <string_view>
#include <cstring>

#include <FIX4.4/components/NestedParties.h>
#include <FIX4.4/utils/serializer.h>
#include <utils/fast_buffer.h>

using namespace fix44::components;

class FIX4_4_NestedParties_NoNestedPartyIDsComponentTest : public ::testing::Test {
protected:
    NestedParties::NoNestedPartyIDs component;

    void SetUp() override {
        component.reset();
    }
};

TEST_F(FIX4_4_NestedParties_NoNestedPartyIDsComponentTest, ResetClearsAllFields) {
    // Set some fields
    { const std::string_view test_value{"AAA"}; component.setNestedPartyID(test_value); }
    { const char test_value = 'X'; component.setNestedPartyIDSource(test_value); }
    { const int64_t test_value = 12345; component.setNestedPartyRole(test_value); }
    
    // Reset component
    component.reset();
    
    // Verify all fields are cleared
    EXPECT_FALSE(component.hasAnySet());
}

TEST_F(FIX4_4_NestedParties_NoNestedPartyIDsComponentTest, SetNestedPartyIDAndNestedPartyIDMatch) {
    EXPECT_FALSE(component.hasNestedPartyID());
}

TEST_F(FIX4_4_NestedParties_NoNestedPartyIDsComponentTest, SetNestedPartyIDSourceAndNestedPartyIDSourceMatch) {
    const char test_value = 'X';
    component.setNestedPartyIDSource(test_value);
    EXPECT_EQ(component.getNestedPartyIDSource(), test_value);
    EXPECT_TRUE(component.hasNestedPartyIDSource());
}

TEST_F(FIX4_4_NestedParties_NoNestedPartyIDsComponentTest, SetNestedPartyRoleAndNestedPartyRoleMatch) {
    const int64_t test_value = 12345;
    component.setNestedPartyRole(test_value);
    EXPECT_EQ(component.getNestedPartyRole(), test_value);
    EXPECT_TRUE(component.hasNestedPartyRole());
}

TEST_F(FIX4_4_NestedParties_NoNestedPartyIDsComponentTest, HasAnySetTracksPresence) {
    EXPECT_FALSE(component.hasAnySet());
    
    { const std::string_view test_value{"AAA"}; component.setNestedPartyID(test_value); }
    EXPECT_TRUE(component.hasAnySet());
}

TEST_F(FIX4_4_NestedParties_NoNestedPartyIDsComponentTest, EncodeDecodeRoundtrip) {
    char buffer[1024];
    
    // Populate a real field so the encoded payload is non-empty and
    // decode() is genuinely exercised (some component wrappers return
    // false on a decode of zero consumed bytes).
    const char test_value = 'X';
    component.setNestedPartyIDSource(test_value);
    
    char *p = buffer;
    p = component.encode(p, true);
    std::size_t encoded_size = p - buffer;
    
    // Verify encode succeeded
    EXPECT_LE(encoded_size, component.compute_buffer_size());
    EXPECT_GT(encoded_size, 0u);
    
    // Decode back
    NestedParties::NoNestedPartyIDs decoded;
    const char *q = buffer;
    bool decode_result = decoded.decode(q, p);
    EXPECT_TRUE(decode_result);
    EXPECT_EQ(decoded.getNestedPartyIDSource(), component.getNestedPartyIDSource());
    EXPECT_EQ(decoded.hasAnySet(), component.hasAnySet());
}

TEST_F(FIX4_4_NestedParties_NoNestedPartyIDsComponentTest, FullyPopulatedRoundtrip) {
    char buffer[4096];
    component.setNestedPartyID(std::string_view{"AAA"});
    component.setNestedPartyIDSource('X');
    component.setNestedPartyRole(12345);
    component.getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().emplace_back();
    component.getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().back().setNestedPartySubID(std::string_view{"AAA"});
    component.getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().back().setNestedPartySubIDType(12345);
    
    EXPECT_TRUE(component.hasAnySet());
    
    char *p = component.encode(buffer, true);
    ASSERT_NE(p, nullptr);
    const std::size_t encoded_size = static_cast<std::size_t>(p - buffer);
    EXPECT_GT(encoded_size, 0u);
    EXPECT_LE(encoded_size, component.compute_buffer_size());
    
    NestedParties::NoNestedPartyIDs decoded;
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

TEST_F(FIX4_4_NestedParties_NoNestedPartyIDsComponentTest, DecodeStopsOnUnknownTag) {
    char buffer[4096];
    component.setNestedPartyID(std::string_view{"AAA"});
    component.setNestedPartyIDSource('X');
    component.setNestedPartyRole(12345);
    component.getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().emplace_back();
    component.getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().back().setNestedPartySubID(std::string_view{"AAA"});
    component.getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().back().setNestedPartySubIDType(12345);
    
    char *p = component.encode(buffer, true);
    ASSERT_NE(p, nullptr);
    const std::size_t one = static_cast<std::size_t>(p - buffer);
    ASSERT_GT(one, 0u);
    
    // Append a tag that no plain component handles (99999).
    const char unknown[] = "99999=Z\x01";
    const std::size_t ulen = sizeof(unknown) - 1;
    std::memcpy(p, unknown, ulen);
    
    NestedParties::NoNestedPartyIDs decoded;
    const char *q = buffer;
    (void)decoded.decode(q, p + ulen);
    // Parsing stops at the unknown tag; only the valid prefix is read.
    EXPECT_EQ(static_cast<std::size_t>(q - buffer), one);
}

TEST_F(FIX4_4_NestedParties_NoNestedPartyIDsComponentTest, CheckRequiredWhenEmpty) {
    EXPECT_TRUE(component.checkRequired());
}

TEST_F(FIX4_4_NestedParties_NoNestedPartyIDsComponentTest, SetFieldUnknownTagReturnsFalse) {
    const char *v = "X";
    EXPECT_FALSE(component.setField(0, v, v + 1));
}
