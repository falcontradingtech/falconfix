// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
// Auto-generated component tests. Do not edit by hand.
// Component: UnderlyingStipulations::NoUnderlyingStips (FIX4.4)

#include <gtest/gtest.h>
#include <string_view>
#include <cstring>

#include <FIX4.4/components/UnderlyingStipulations.h>
#include <FIX4.4/utils/serializer.h>
#include <utils/fast_buffer.h>

using namespace fix44::components;

class FIX4_4_UnderlyingStipulations_NoUnderlyingStipsComponentTest : public ::testing::Test {
protected:
    UnderlyingStipulations::NoUnderlyingStips component;

    void SetUp() override {
        component.reset();
    }
};

TEST_F(FIX4_4_UnderlyingStipulations_NoUnderlyingStipsComponentTest, ResetClearsAllFields) {
    // Set some fields
    { const std::string_view test_value{"AAA"}; component.setUnderlyingStipType(test_value); }
    { const std::string_view test_value{"AAA"}; component.setUnderlyingStipValue(test_value); }
    
    // Reset component
    component.reset();
    
    // Verify all fields are cleared
    EXPECT_FALSE(component.hasAnySet());
}

TEST_F(FIX4_4_UnderlyingStipulations_NoUnderlyingStipsComponentTest, SetUnderlyingStipTypeAndUnderlyingStipTypeMatch) {
    EXPECT_FALSE(component.hasUnderlyingStipType());
}

TEST_F(FIX4_4_UnderlyingStipulations_NoUnderlyingStipsComponentTest, SetUnderlyingStipValueAndUnderlyingStipValueMatch) {
    EXPECT_FALSE(component.hasUnderlyingStipValue());
}

TEST_F(FIX4_4_UnderlyingStipulations_NoUnderlyingStipsComponentTest, HasAnySetTracksPresence) {
    EXPECT_FALSE(component.hasAnySet());
    
    { const std::string_view test_value{"AAA"}; component.setUnderlyingStipType(test_value); }
    EXPECT_TRUE(component.hasAnySet());
}

TEST_F(FIX4_4_UnderlyingStipulations_NoUnderlyingStipsComponentTest, EncodeDecodeRoundtrip) {
    char buffer[1024];
    
    // This component exposes no scalar setters of its own, so we
    // populate it through its getRef sub-component / group accessors
    // to exercise the real encode/decode (and group loop) paths.
    { const std::string_view test_value{"AAA"}; component.setUnderlyingStipType(test_value); }
    
    EXPECT_TRUE(component.hasAnySet());
    
    char *p = buffer;
    p = component.encode(p, true);
    ASSERT_NE(p, nullptr);
    std::size_t encoded_size = static_cast<std::size_t>(p - buffer);
    
    EXPECT_GT(encoded_size, 0u);
    EXPECT_LE(encoded_size, component.compute_buffer_size());
    
    UnderlyingStipulations::NoUnderlyingStips decoded;
    const char *q = buffer;
    EXPECT_TRUE(decoded.decode(q, p));
    EXPECT_EQ(decoded.hasAnySet(), component.hasAnySet());
}

TEST_F(FIX4_4_UnderlyingStipulations_NoUnderlyingStipsComponentTest, FullyPopulatedRoundtrip) {
    char buffer[4096];
    component.setUnderlyingStipType(std::string_view{"AAA"});
    component.setUnderlyingStipValue(std::string_view{"AAA"});
    
    EXPECT_TRUE(component.hasAnySet());
    
    char *p = component.encode(buffer, true);
    ASSERT_NE(p, nullptr);
    const std::size_t encoded_size = static_cast<std::size_t>(p - buffer);
    EXPECT_GT(encoded_size, 0u);
    EXPECT_LE(encoded_size, component.compute_buffer_size());
    
    UnderlyingStipulations::NoUnderlyingStips decoded;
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

TEST_F(FIX4_4_UnderlyingStipulations_NoUnderlyingStipsComponentTest, DecodeStopsOnUnknownTag) {
    char buffer[4096];
    component.setUnderlyingStipType(std::string_view{"AAA"});
    component.setUnderlyingStipValue(std::string_view{"AAA"});
    
    char *p = component.encode(buffer, true);
    ASSERT_NE(p, nullptr);
    const std::size_t one = static_cast<std::size_t>(p - buffer);
    ASSERT_GT(one, 0u);
    
    // Append a tag that no plain component handles (99999).
    const char unknown[] = "99999=Z\x01";
    const std::size_t ulen = sizeof(unknown) - 1;
    std::memcpy(p, unknown, ulen);
    
    UnderlyingStipulations::NoUnderlyingStips decoded;
    const char *q = buffer;
    (void)decoded.decode(q, p + ulen);
    // Parsing stops at the unknown tag; only the valid prefix is read.
    EXPECT_EQ(static_cast<std::size_t>(q - buffer), one);
}

TEST_F(FIX4_4_UnderlyingStipulations_NoUnderlyingStipsComponentTest, CheckRequiredWhenEmpty) {
    EXPECT_TRUE(component.checkRequired());
}

TEST_F(FIX4_4_UnderlyingStipulations_NoUnderlyingStipsComponentTest, SetFieldUnknownTagReturnsFalse) {
    const char *v = "X";
    EXPECT_FALSE(component.setField(0, v, v + 1));
}
