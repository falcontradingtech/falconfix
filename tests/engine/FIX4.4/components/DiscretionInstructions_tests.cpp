// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
// Auto-generated component tests. Do not edit by hand.
// Component: DiscretionInstructions (FIX4.4)

#include <gtest/gtest.h>
#include <string_view>
#include <cstring>

#include <FIX4.4/components/DiscretionInstructions.h>
#include <FIX4.4/utils/serializer.h>
#include <utils/fast_buffer.h>

using namespace fix44::components;

class FIX4_4_DiscretionInstructionsComponentTest : public ::testing::Test {
protected:
    DiscretionInstructions component;

    void SetUp() override {
        component.reset();
    }
};

TEST_F(FIX4_4_DiscretionInstructionsComponentTest, ResetClearsAllFields) {
    // Set some fields
    { const char test_value = 'X'; component.setDiscretionInst(test_value); }
    { const double test_value = 123.456; component.setDiscretionOffsetValue(test_value); }
    { const int64_t test_value = 12345; component.setDiscretionMoveType(test_value); }
    
    // Reset component
    component.reset();
    
    // Verify all fields are cleared
    EXPECT_FALSE(component.hasAnySet());
}

TEST_F(FIX4_4_DiscretionInstructionsComponentTest, SetDiscretionInstAndDiscretionInstMatch) {
    const char test_value = 'X';
    component.setDiscretionInst(test_value);
    EXPECT_EQ(component.getDiscretionInst(), test_value);
    EXPECT_TRUE(component.hasDiscretionInst());
}

TEST_F(FIX4_4_DiscretionInstructionsComponentTest, SetDiscretionOffsetValueAndDiscretionOffsetValueMatch) {
    const double test_value = 123.456;
    component.setDiscretionOffsetValue(test_value);
    EXPECT_EQ(component.getDiscretionOffsetValue(), test_value);
    EXPECT_TRUE(component.hasDiscretionOffsetValue());
}

TEST_F(FIX4_4_DiscretionInstructionsComponentTest, SetDiscretionMoveTypeAndDiscretionMoveTypeMatch) {
    const int64_t test_value = 12345;
    component.setDiscretionMoveType(test_value);
    EXPECT_EQ(component.getDiscretionMoveType(), test_value);
    EXPECT_TRUE(component.hasDiscretionMoveType());
}

TEST_F(FIX4_4_DiscretionInstructionsComponentTest, SetDiscretionOffsetTypeAndDiscretionOffsetTypeMatch) {
    const int64_t test_value = 12345;
    component.setDiscretionOffsetType(test_value);
    EXPECT_EQ(component.getDiscretionOffsetType(), test_value);
    EXPECT_TRUE(component.hasDiscretionOffsetType());
}

TEST_F(FIX4_4_DiscretionInstructionsComponentTest, SetDiscretionLimitTypeAndDiscretionLimitTypeMatch) {
    const int64_t test_value = 12345;
    component.setDiscretionLimitType(test_value);
    EXPECT_EQ(component.getDiscretionLimitType(), test_value);
    EXPECT_TRUE(component.hasDiscretionLimitType());
}

TEST_F(FIX4_4_DiscretionInstructionsComponentTest, SetDiscretionRoundDirectionAndDiscretionRoundDirectionMatch) {
    const int64_t test_value = 12345;
    component.setDiscretionRoundDirection(test_value);
    EXPECT_EQ(component.getDiscretionRoundDirection(), test_value);
    EXPECT_TRUE(component.hasDiscretionRoundDirection());
}

TEST_F(FIX4_4_DiscretionInstructionsComponentTest, SetDiscretionScopeAndDiscretionScopeMatch) {
    const int64_t test_value = 12345;
    component.setDiscretionScope(test_value);
    EXPECT_EQ(component.getDiscretionScope(), test_value);
    EXPECT_TRUE(component.hasDiscretionScope());
}

TEST_F(FIX4_4_DiscretionInstructionsComponentTest, HasAnySetTracksPresence) {
    EXPECT_FALSE(component.hasAnySet());
    
    { const char test_value = 'X'; component.setDiscretionInst(test_value); }
    EXPECT_TRUE(component.hasAnySet());
}

TEST_F(FIX4_4_DiscretionInstructionsComponentTest, EncodeDecodeRoundtrip) {
    char buffer[1024];
    
    // Populate a real field so the encoded payload is non-empty and
    // decode() is genuinely exercised (some component wrappers return
    // false on a decode of zero consumed bytes).
    const char test_value = 'X';
    component.setDiscretionInst(test_value);
    
    char *p = buffer;
    p = component.encode(p, true);
    std::size_t encoded_size = p - buffer;
    
    // Verify encode succeeded
    EXPECT_LE(encoded_size, component.compute_buffer_size());
    EXPECT_GT(encoded_size, 0u);
    
    // Decode back
    DiscretionInstructions decoded;
    const char *q = buffer;
    bool decode_result = decoded.decode(q, p);
    EXPECT_TRUE(decode_result);
    EXPECT_EQ(decoded.getDiscretionInst(), component.getDiscretionInst());
    EXPECT_EQ(decoded.hasAnySet(), component.hasAnySet());
}

TEST_F(FIX4_4_DiscretionInstructionsComponentTest, FullyPopulatedRoundtrip) {
    char buffer[4096];
    component.setDiscretionInst('X');
    component.setDiscretionOffsetValue(123.456);
    component.setDiscretionMoveType(12345);
    component.setDiscretionOffsetType(12345);
    component.setDiscretionLimitType(12345);
    component.setDiscretionRoundDirection(12345);
    component.setDiscretionScope(12345);
    
    EXPECT_TRUE(component.hasAnySet());
    
    char *p = component.encode(buffer, true);
    ASSERT_NE(p, nullptr);
    const std::size_t encoded_size = static_cast<std::size_t>(p - buffer);
    EXPECT_GT(encoded_size, 0u);
    EXPECT_LE(encoded_size, component.compute_buffer_size());
    
    DiscretionInstructions decoded;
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

TEST_F(FIX4_4_DiscretionInstructionsComponentTest, DecodeStopsOnRepeatedAnchor) {
    char buffer[4096];
    component.setDiscretionInst('X');
    component.setDiscretionOffsetValue(123.456);
    component.setDiscretionMoveType(12345);
    component.setDiscretionOffsetType(12345);
    component.setDiscretionLimitType(12345);
    component.setDiscretionRoundDirection(12345);
    component.setDiscretionScope(12345);
    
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
    
    DiscretionInstructions decoded;
    const char *q = twice;
    EXPECT_TRUE(decoded.decode(q, twice + one * 2, anchor, true));
    // stop_on_repetition must halt parsing at the second copy's anchor.
    EXPECT_EQ(static_cast<std::size_t>(q - twice), one);
}

TEST_F(FIX4_4_DiscretionInstructionsComponentTest, DecodeStopsOnUnknownTag) {
    char buffer[4096];
    component.setDiscretionInst('X');
    component.setDiscretionOffsetValue(123.456);
    component.setDiscretionMoveType(12345);
    component.setDiscretionOffsetType(12345);
    component.setDiscretionLimitType(12345);
    component.setDiscretionRoundDirection(12345);
    component.setDiscretionScope(12345);
    
    char *p = component.encode(buffer, true);
    ASSERT_NE(p, nullptr);
    const std::size_t one = static_cast<std::size_t>(p - buffer);
    ASSERT_GT(one, 0u);
    
    // Append a tag that no plain component handles (99999).
    const char unknown[] = "99999=Z\x01";
    const std::size_t ulen = sizeof(unknown) - 1;
    std::memcpy(p, unknown, ulen);
    
    DiscretionInstructions decoded;
    const char *q = buffer;
    (void)decoded.decode(q, p + ulen);
    // Parsing stops at the unknown tag; only the valid prefix is read.
    EXPECT_EQ(static_cast<std::size_t>(q - buffer), one);
}

TEST_F(FIX4_4_DiscretionInstructionsComponentTest, CheckRequiredWhenEmpty) {
    EXPECT_TRUE(component.checkRequired());
}

TEST_F(FIX4_4_DiscretionInstructionsComponentTest, SetFieldUnknownTagReturnsFalse) {
    const char *v = "X";
    EXPECT_FALSE(component.setField(0, v, v + 1));
}
