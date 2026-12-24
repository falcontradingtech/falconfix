// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <cstdint>
#include <initializer_list>
#include <string_view>
#include <utility>

#include <falconfix/utils/field_codec.h>

namespace {

// Reads each valid text as its value, and refuses each invalid one without touching the output.
template<typename Value>
void check(bool (*parse)(const char *, const char *, Value &) noexcept,
		   std::initializer_list<std::pair<std::string_view, Value>> valid,
		   std::initializer_list<std::string_view> invalid) {
	for (const auto &[text, expected] : valid) {
		Value value{};
		EXPECT_TRUE(parse(text.data(), text.data() + text.size(), value)) << text;
		EXPECT_EQ(value, expected) << text;
	}
	for (const std::string_view text : invalid) {
		Value value{1};
		EXPECT_FALSE(parse(text.data(), text.data() + text.size(), value)) << text;
		EXPECT_EQ(value, Value{1}) << text;
	}
}

} // namespace

TEST(FieldCodecTests, Boolean) {
	check<bool>(falconfix::parse_bool, {{"Y", true}, {"N", false}}, {"", "y", "1", "0", "X", "YES", "NN"});
}

TEST(FieldCodecTests, Char) {
	check<char>(falconfix::parse_char, {{"1", '1'}, {"Z", 'Z'}, {" ", ' '}}, {"", "12", "AB"});
}

TEST(FieldCodecTests, Date) {
	check<int32_t>(falconfix::parse_date, {{"20260101", 20260101}, {"20280229", 20280229}, {"00010101", 10101}},
				   {"", "2026", "2026X101", "20260230", "20270229", "20261301", "20260100", "00000101", "202601011",
					"-2026010", "2026-1-1"});
}

TEST(FieldCodecTests, Time) {
	check<int32_t>(falconfix::parse_time,
				   {{"12:34:56", 123456000}, {"12:34:56.789", 123456789}, {"00:00:00.5", 500}, {"00:00:00", 0},
					{"23:59:60", 235960000}, {"01:02:03.123456789", 10203123}},
				   {"", "12:34", "12-34-56", "a2:34:56", "24:00:00", "12:60:00", "12:34:61", "12:34:56.", "12:34:56.5x",
					"12:34:56 ", "12:34:567"});
}

TEST(FieldCodecTests, Timestamp) {
	check<int64_t>(falconfix::parse_timestamp,
				   {{"20260101-12:34:56.789", 20260101123456789}, {"20260101-00:00:00", 20260101000000000}},
				   {"", "bad", "20260101", "20260101-", "20260101 12:34:56", "20261301-12:34:56", "20260101-25:00:00"});
}
