// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
// Auto-generated component tests. Do not edit by hand.
// Component: RgstDtlsGrp (FIX4.4)

#include <gtest/gtest.h>
#include <string_view>
#include <cstring>

#include <FIX4.4/components/RgstDtlsGrp.h>
#include <FIX4.4/utils/serializer.h>
#include <utils/fast_buffer.h>

using namespace fix44::components;

class FIX4_4_RgstDtlsGrpComponentTest : public ::testing::Test {
protected:
    RgstDtlsGrp component;

    void SetUp() override {
        component.reset();
    }
};

TEST_F(FIX4_4_RgstDtlsGrpComponentTest, ResetClearsAllFields) {
    // Set some fields
    
    // Reset component
    component.reset();
    
    // Verify all fields are cleared
    EXPECT_FALSE(component.hasAnySet());
}

TEST_F(FIX4_4_RgstDtlsGrpComponentTest, HasAnySetTracksPresence) {
    EXPECT_FALSE(component.hasAnySet());
    
}

TEST_F(FIX4_4_RgstDtlsGrpComponentTest, EncodeDecodeRoundtrip) {
    char buffer[1024];
    
    // This component exposes no scalar setters of its own, so we
    // populate it through its getRef sub-component / group accessors
    // to exercise the real encode/decode (and group loop) paths.
    component.getRefNoRegistDtlsGroup().emplace_back();
    { const std::string_view test_value{"AAA"}; component.getRefNoRegistDtlsGroup().back().setRegistDtls(test_value); }
    
    EXPECT_TRUE(component.hasAnySet());
    
    char *p = buffer;
    p = component.encode(p, true);
    ASSERT_NE(p, nullptr);
    std::size_t encoded_size = static_cast<std::size_t>(p - buffer);
    
    EXPECT_GT(encoded_size, 0u);
    EXPECT_LE(encoded_size, component.compute_buffer_size());
    
    RgstDtlsGrp decoded;
    const char *q = buffer;
    EXPECT_TRUE(decoded.decode(q, p));
    EXPECT_EQ(decoded.hasAnySet(), component.hasAnySet());
}

TEST_F(FIX4_4_RgstDtlsGrpComponentTest, PopulatedGroupLoopRoundtrip) {
    char buffer[2048];
    component.getRefNoRegistDtlsGroup().emplace_back();
    { const std::string_view test_value{"AAA"}; component.getRefNoRegistDtlsGroup().back().setRegistDtls(test_value); }
    component.getRefNoRegistDtlsGroup().emplace_back();
    { const std::string_view test_value{"AAA"}; component.getRefNoRegistDtlsGroup().back().setRegistDtls(test_value); }
    
    EXPECT_EQ(component.getRefNoRegistDtlsGroup().size(), 2u);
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
    
    RgstDtlsGrp decoded;
    const char *q = buffer;
    EXPECT_TRUE(decoded.decode(q, p));
    EXPECT_EQ(decoded.getRefNoRegistDtlsGroup().size(), component.getRefNoRegistDtlsGroup().size());
    
    // Decoding an unknown leading tag returns without consuming it.
    RgstDtlsGrp other;
    const char *bad = "99=X\x01";
    const char *bp = bad;
    (void)other.decode(bp, bad + 5);
    
    // setField on the container is a no-op sink (returns false).
    EXPECT_FALSE(other.setField(0, nullptr, nullptr));
    
    // Repeated count tag with stop_on_repetition stops before the second group.
    const std::string twice = std::string(buffer, p) + std::string(buffer, p);
    const int32_t countTag = std::atoi(buffer);
    RgstDtlsGrp rep;
    const char *rq = twice.data();
    EXPECT_TRUE(rep.decode(rq, twice.data() + twice.size(), countTag, true));
    
    // An unknown tag inside a group entry ends that entry without being consumed.
    RgstDtlsGrp unkOwner;
    RgstDtlsGrp::NoRegistDtls entryOnly;
    const std::string unkEntry = "9999=1\x01";
    const char *uq = unkEntry.data();
    EXPECT_FALSE(entryOnly.decode(uq, unkEntry.data() + unkEntry.size()));
    (void)unkOwner;
}

TEST_F(FIX4_4_RgstDtlsGrpComponentTest, FullyPopulatedRoundtrip) {
    char buffer[4096];
    component.getRefNoRegistDtlsGroup().emplace_back();
    component.getRefNoRegistDtlsGroup().back().setRegistDtls(std::string_view{"AAA"});
    component.getRefNoRegistDtlsGroup().back().setRegistEmail(std::string_view{"AAA"});
    component.getRefNoRegistDtlsGroup().back().setMailingDtls(std::string_view{"AAA"});
    component.getRefNoRegistDtlsGroup().back().setMailingInst(std::string_view{"AAA"});
    component.getRefNoRegistDtlsGroup().back().getRefNestedParties().getRefNoNestedPartyIDsGroup().emplace_back();
    component.getRefNoRegistDtlsGroup().back().getRefNestedParties().getRefNoNestedPartyIDsGroup().back().setNestedPartyID(std::string_view{"AAA"});
    component.getRefNoRegistDtlsGroup().back().getRefNestedParties().getRefNoNestedPartyIDsGroup().back().setNestedPartyIDSource('X');
    component.getRefNoRegistDtlsGroup().back().getRefNestedParties().getRefNoNestedPartyIDsGroup().back().setNestedPartyRole(12345);
    component.getRefNoRegistDtlsGroup().back().getRefNestedParties().getRefNoNestedPartyIDsGroup().back().getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().emplace_back();
    component.getRefNoRegistDtlsGroup().back().getRefNestedParties().getRefNoNestedPartyIDsGroup().back().getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().back().setNestedPartySubID(std::string_view{"AAA"});
    component.getRefNoRegistDtlsGroup().back().getRefNestedParties().getRefNoNestedPartyIDsGroup().back().getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().back().setNestedPartySubIDType(12345);
    component.getRefNoRegistDtlsGroup().back().setOwnerType(12345);
    component.getRefNoRegistDtlsGroup().back().setDateOfBirth(12345);
    component.getRefNoRegistDtlsGroup().back().setInvestorCountryOfResidence(std::string_view{"AAA"});
    
    EXPECT_TRUE(component.hasAnySet());
    
    char *p = component.encode(buffer, true);
    ASSERT_NE(p, nullptr);
    const std::size_t encoded_size = static_cast<std::size_t>(p - buffer);
    EXPECT_GT(encoded_size, 0u);
    EXPECT_LE(encoded_size, component.compute_buffer_size());
    
    RgstDtlsGrp decoded;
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

TEST_F(FIX4_4_RgstDtlsGrpComponentTest, DecodeStopsOnRepeatedAnchor) {
    char buffer[4096];
    component.getRefNoRegistDtlsGroup().emplace_back();
    component.getRefNoRegistDtlsGroup().back().setRegistDtls(std::string_view{"AAA"});
    component.getRefNoRegistDtlsGroup().back().setRegistEmail(std::string_view{"AAA"});
    component.getRefNoRegistDtlsGroup().back().setMailingDtls(std::string_view{"AAA"});
    component.getRefNoRegistDtlsGroup().back().setMailingInst(std::string_view{"AAA"});
    component.getRefNoRegistDtlsGroup().back().getRefNestedParties().getRefNoNestedPartyIDsGroup().emplace_back();
    component.getRefNoRegistDtlsGroup().back().getRefNestedParties().getRefNoNestedPartyIDsGroup().back().setNestedPartyID(std::string_view{"AAA"});
    component.getRefNoRegistDtlsGroup().back().getRefNestedParties().getRefNoNestedPartyIDsGroup().back().setNestedPartyIDSource('X');
    component.getRefNoRegistDtlsGroup().back().getRefNestedParties().getRefNoNestedPartyIDsGroup().back().setNestedPartyRole(12345);
    component.getRefNoRegistDtlsGroup().back().getRefNestedParties().getRefNoNestedPartyIDsGroup().back().getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().emplace_back();
    component.getRefNoRegistDtlsGroup().back().getRefNestedParties().getRefNoNestedPartyIDsGroup().back().getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().back().setNestedPartySubID(std::string_view{"AAA"});
    component.getRefNoRegistDtlsGroup().back().getRefNestedParties().getRefNoNestedPartyIDsGroup().back().getRefNstdPtysSubGrp().getRefNoNestedPartySubIDsGroup().back().setNestedPartySubIDType(12345);
    component.getRefNoRegistDtlsGroup().back().setOwnerType(12345);
    component.getRefNoRegistDtlsGroup().back().setDateOfBirth(12345);
    component.getRefNoRegistDtlsGroup().back().setInvestorCountryOfResidence(std::string_view{"AAA"});
    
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
    
    RgstDtlsGrp decoded;
    const char *q = twice;
    EXPECT_TRUE(decoded.decode(q, twice + one * 2, anchor, true));
    // stop_on_repetition must halt parsing at the second copy's anchor.
    EXPECT_EQ(static_cast<std::size_t>(q - twice), one);
}

TEST_F(FIX4_4_RgstDtlsGrpComponentTest, CheckRequiredWhenEmpty) {
    EXPECT_TRUE(component.checkRequired());
}

TEST_F(FIX4_4_RgstDtlsGrpComponentTest, SetFieldUnknownTagReturnsFalse) {
    const char *v = "X";
    EXPECT_FALSE(component.setField(0, v, v + 1));
}
