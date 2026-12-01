// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
// Auto-generated component tests. Do not edit by hand.
// Component: SpreadOrBenchmarkCurveData (FIX4.4)

#include <gtest/gtest.h>
#include <string_view>
#include <cstring>

#include <FIX4.4/components/SpreadOrBenchmarkCurveData.h>
#include <FIX4.4/utils/serializer.h>
#include <utils/fast_buffer.h>

using namespace fix44::components;

class FIX4_4_SpreadOrBenchmarkCurveDataComponentTest : public ::testing::Test {
protected:
    SpreadOrBenchmarkCurveData component;

    void SetUp() override {
        component.reset();
    }
};

TEST_F(FIX4_4_SpreadOrBenchmarkCurveDataComponentTest, ResetClearsAllFields) {
    // Set some fields
    { const double test_value = 123.456; component.setSpread(test_value); }
    { const std::string_view test_value{"AAA"}; component.setBenchmarkCurveCurrency(test_value); }
    { const std::string_view test_value{"AAA"}; component.setBenchmarkCurveName(test_value); }
    
    // Reset component
    component.reset();
    
    // Verify all fields are cleared
    EXPECT_FALSE(component.hasAnySet());
}

TEST_F(FIX4_4_SpreadOrBenchmarkCurveDataComponentTest, SetSpreadAndSpreadMatch) {
    const double test_value = 123.456;
    component.setSpread(test_value);
    EXPECT_EQ(component.getSpread(), test_value);
    EXPECT_TRUE(component.hasSpread());
}

TEST_F(FIX4_4_SpreadOrBenchmarkCurveDataComponentTest, SetBenchmarkCurveCurrencyAndBenchmarkCurveCurrencyMatch) {
    EXPECT_FALSE(component.hasBenchmarkCurveCurrency());
}

TEST_F(FIX4_4_SpreadOrBenchmarkCurveDataComponentTest, SetBenchmarkCurveNameAndBenchmarkCurveNameMatch) {
    EXPECT_FALSE(component.hasBenchmarkCurveName());
}

TEST_F(FIX4_4_SpreadOrBenchmarkCurveDataComponentTest, SetBenchmarkCurvePointAndBenchmarkCurvePointMatch) {
    EXPECT_FALSE(component.hasBenchmarkCurvePoint());
}

TEST_F(FIX4_4_SpreadOrBenchmarkCurveDataComponentTest, SetBenchmarkPriceAndBenchmarkPriceMatch) {
    const double test_value = 123.456;
    component.setBenchmarkPrice(test_value);
    EXPECT_EQ(component.getBenchmarkPrice(), test_value);
    EXPECT_TRUE(component.hasBenchmarkPrice());
}

TEST_F(FIX4_4_SpreadOrBenchmarkCurveDataComponentTest, SetBenchmarkPriceTypeAndBenchmarkPriceTypeMatch) {
    const int64_t test_value = 12345;
    component.setBenchmarkPriceType(test_value);
    EXPECT_EQ(component.getBenchmarkPriceType(), test_value);
    EXPECT_TRUE(component.hasBenchmarkPriceType());
}

TEST_F(FIX4_4_SpreadOrBenchmarkCurveDataComponentTest, SetBenchmarkSecurityIDAndBenchmarkSecurityIDMatch) {
    EXPECT_FALSE(component.hasBenchmarkSecurityID());
}

TEST_F(FIX4_4_SpreadOrBenchmarkCurveDataComponentTest, SetBenchmarkSecurityIDSourceAndBenchmarkSecurityIDSourceMatch) {
    EXPECT_FALSE(component.hasBenchmarkSecurityIDSource());
}

TEST_F(FIX4_4_SpreadOrBenchmarkCurveDataComponentTest, HasAnySetTracksPresence) {
    EXPECT_FALSE(component.hasAnySet());
    
    { const double test_value = 123.456; component.setSpread(test_value); }
    EXPECT_TRUE(component.hasAnySet());
}

TEST_F(FIX4_4_SpreadOrBenchmarkCurveDataComponentTest, EncodeDecodeRoundtrip) {
    char buffer[1024];
    
    // Populate a real field so the encoded payload is non-empty and
    // decode() is genuinely exercised (some component wrappers return
    // false on a decode of zero consumed bytes).
    const double test_value = 123.456;
    component.setSpread(test_value);
    
    char *p = buffer;
    p = component.encode(p, true);
    std::size_t encoded_size = p - buffer;
    
    // Verify encode succeeded
    EXPECT_LE(encoded_size, component.compute_buffer_size());
    EXPECT_GT(encoded_size, 0u);
    
    // Decode back
    SpreadOrBenchmarkCurveData decoded;
    const char *q = buffer;
    bool decode_result = decoded.decode(q, p);
    EXPECT_TRUE(decode_result);
    EXPECT_EQ(decoded.getSpread(), component.getSpread());
    EXPECT_EQ(decoded.hasAnySet(), component.hasAnySet());
}

TEST_F(FIX4_4_SpreadOrBenchmarkCurveDataComponentTest, FullyPopulatedRoundtrip) {
    char buffer[4096];
    component.setSpread(123.456);
    component.setBenchmarkCurveCurrency(std::string_view{"AAA"});
    component.setBenchmarkCurveName(std::string_view{"AAA"});
    component.setBenchmarkCurvePoint(std::string_view{"AAA"});
    component.setBenchmarkPrice(123.456);
    component.setBenchmarkPriceType(12345);
    component.setBenchmarkSecurityID(std::string_view{"AAA"});
    component.setBenchmarkSecurityIDSource(std::string_view{"AAA"});
    
    EXPECT_TRUE(component.hasAnySet());
    
    char *p = component.encode(buffer, true);
    ASSERT_NE(p, nullptr);
    const std::size_t encoded_size = static_cast<std::size_t>(p - buffer);
    EXPECT_GT(encoded_size, 0u);
    EXPECT_LE(encoded_size, component.compute_buffer_size());
    
    SpreadOrBenchmarkCurveData decoded;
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

TEST_F(FIX4_4_SpreadOrBenchmarkCurveDataComponentTest, DecodeStopsOnRepeatedAnchor) {
    char buffer[4096];
    component.setSpread(123.456);
    component.setBenchmarkCurveCurrency(std::string_view{"AAA"});
    component.setBenchmarkCurveName(std::string_view{"AAA"});
    component.setBenchmarkCurvePoint(std::string_view{"AAA"});
    component.setBenchmarkPrice(123.456);
    component.setBenchmarkPriceType(12345);
    component.setBenchmarkSecurityID(std::string_view{"AAA"});
    component.setBenchmarkSecurityIDSource(std::string_view{"AAA"});
    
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
    
    SpreadOrBenchmarkCurveData decoded;
    const char *q = twice;
    EXPECT_TRUE(decoded.decode(q, twice + one * 2, anchor, true));
    // stop_on_repetition must halt parsing at the second copy's anchor.
    EXPECT_EQ(static_cast<std::size_t>(q - twice), one);
}

TEST_F(FIX4_4_SpreadOrBenchmarkCurveDataComponentTest, DecodeStopsOnUnknownTag) {
    char buffer[4096];
    component.setSpread(123.456);
    component.setBenchmarkCurveCurrency(std::string_view{"AAA"});
    component.setBenchmarkCurveName(std::string_view{"AAA"});
    component.setBenchmarkCurvePoint(std::string_view{"AAA"});
    component.setBenchmarkPrice(123.456);
    component.setBenchmarkPriceType(12345);
    component.setBenchmarkSecurityID(std::string_view{"AAA"});
    component.setBenchmarkSecurityIDSource(std::string_view{"AAA"});
    
    char *p = component.encode(buffer, true);
    ASSERT_NE(p, nullptr);
    const std::size_t one = static_cast<std::size_t>(p - buffer);
    ASSERT_GT(one, 0u);
    
    // Append a tag that no plain component handles (99999).
    const char unknown[] = "99999=Z\x01";
    const std::size_t ulen = sizeof(unknown) - 1;
    std::memcpy(p, unknown, ulen);
    
    SpreadOrBenchmarkCurveData decoded;
    const char *q = buffer;
    (void)decoded.decode(q, p + ulen);
    // Parsing stops at the unknown tag; only the valid prefix is read.
    EXPECT_EQ(static_cast<std::size_t>(q - buffer), one);
}

TEST_F(FIX4_4_SpreadOrBenchmarkCurveDataComponentTest, CheckRequiredWhenEmpty) {
    EXPECT_TRUE(component.checkRequired());
}

TEST_F(FIX4_4_SpreadOrBenchmarkCurveDataComponentTest, SetFieldUnknownTagReturnsFalse) {
    const char *v = "X";
    EXPECT_FALSE(component.setField(0, v, v + 1));
}
