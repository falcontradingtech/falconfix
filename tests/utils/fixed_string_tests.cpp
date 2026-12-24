// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include <falconfix/utils/fixed_string.h>

namespace falconfix {

TEST(FixedStringTests, EmptyReportsStateCorrectly) {
	FixedString<32> fs;
	EXPECT_TRUE(fs.empty());
	EXPECT_EQ(fs.size(), 0U);

	fs = FixedString<32>("data", 4);
	EXPECT_FALSE(fs.empty());
	EXPECT_EQ(fs.size(), 4U);

	fs.clear();
	EXPECT_TRUE(fs.empty());
}

TEST(FixedStringTests, OstreamInsertionWritesContent) {
	FixedString<32> fs("FIX.4.2", 7);

	std::ostringstream os;
	os << fs;

	EXPECT_EQ(os.str(), "FIX.4.2");
}

TEST(FixedStringTests, OstreamInsertionWritesEmpty) {
	FixedString<16> fs;

	std::ostringstream os;
	os << "[" << fs << "]";

	EXPECT_EQ(os.str(), "[]");
}

TEST(FixedStringTests, HoldsAsManyCharactersAsItsSize) {
	const std::string text(32, 'a');
	const FixedString<32> exact(text);
	EXPECT_EQ(exact, std::string_view(text));
	EXPECT_EQ(exact.capacity(), 32U);
	EXPECT_EQ(exact.c_str()[32], '\0');
	EXPECT_FALSE(exact.truncated());
	EXPECT_FALSE(FixedString<3>("abc").truncated());
}

TEST(FixedStringTests, AppendsOneCharacterAtATime) {
	FixedString<4> fs;
	for (const char c : std::string("abcd")) {
		fs.append(c);
	}
	EXPECT_EQ(fs, "abcd");
	EXPECT_EQ(std::string(fs.c_str()), "abcd");
	EXPECT_FALSE(fs.truncated());
}

TEST(FixedStringTests, RemembersThatTheTextDidNotFit) {
	FixedString<4> fs(std::string_view("abcde"));
	EXPECT_EQ(fs, "abcd");
	EXPECT_TRUE(fs.truncated());

	fs = std::string_view("abcd");
	EXPECT_FALSE(fs.truncated());
	fs.append('e');
	EXPECT_TRUE(fs.truncated());

	fs.clear();
	EXPECT_FALSE(fs.truncated());
	fs.append("abc").append("de");
	EXPECT_EQ(fs, "abcd");
	EXPECT_TRUE(fs.truncated());

	fs.clear();
	fs.append(int64_t{12345});
	EXPECT_TRUE(fs.truncated());
}

TEST(FixedStringTests, TheCutIsNotLostFromOneToAnother) {
	const FixedString<4> cut(std::string_view("abcde"));
	FixedString<32> other;
	other.assign(cut);
	EXPECT_EQ(other, "abcd");
	EXPECT_TRUE(other.truncated());
	other.assign(TextRef(std::string("abcde")));
	EXPECT_EQ(other, "abcde");
	EXPECT_FALSE(other.truncated());
	other.assign(TextRef(nullptr));
	EXPECT_TRUE(other.empty());
}

TEST(FixedStringTests, TakesItsOwnText) {
	FixedString<8> fs("abcdefgh");
	fs.assign(TextRef(fs));
	EXPECT_EQ(fs, "abcdefgh");
	fs.assign(fs.view().substr(2));
	EXPECT_EQ(fs, "cdefgh");
}

} // namespace falconfix
