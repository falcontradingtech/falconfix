// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
// Auto-generated Trailer tests. Do not edit by hand.
// Class: Trailer (FIX4.4)

#include <gtest/gtest.h>

#include <array>
#include <string>

#include <FIX4.4/messages/Trailer.h>

namespace {

std::string soh(std::string s) {
	for (auto &c : s) {
		if (c == '|') { c = '\x01'; }
	}
	return s;
}

bool decodeText(auto &obj, const std::string &text) {
	const std::string s = soh(text);
	const char *p = s.data();
	return obj.decode(p, s.data() + s.size());
}

} // namespace

using fix44::messages::Trailer;

TEST(fix44_TrailerGenTest, DecodeEncodeAndReset) {
    Trailer t;
    EXPECT_TRUE(decodeText(t, "93=1|89=A|10=123|"));
    EXPECT_TRUE(t.hasSignatureLength());
    EXPECT_TRUE(t.hasSignature());
    EXPECT_TRUE(t.hasCheckSum());
    (void)t.checkRequired();
    std::array<char, 256> buf{};
    EXPECT_GT(t.encode(buf.data()) - buf.data(), 0);
    t.reset();
    EXPECT_FALSE(t.hasSignature());
    EXPECT_FALSE(t.hasCheckSum());
    EXPECT_EQ(t.encode(buf.data()), buf.data());
}

TEST(fix44_TrailerGenTest, EmptyAndUnknownAndMalformed) {
    Trailer t;
    EXPECT_TRUE(decodeText(t, ""));
    (void)t.checkRequired();
    EXPECT_TRUE(decodeText(t, "99999=1|"));
    EXPECT_FALSE(decodeText(t, "1a=1|"));
    EXPECT_FALSE(decodeText(t, "123"));
    const char v[] = "1";
    EXPECT_FALSE(t.setField(99999, v, v + 1));
}
