// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <random>
#include <string>
#include <string_view>
#include <utility>

#include <falconfix/utils/string_utils.h>

namespace falconfix {

namespace {

std::string toStr(int64_t v) {
	char buf[32];
	std::size_t n = itoa(v, buf);
	return std::string(buf, n);
}

std::string utoStr(std::size_t v) {
	char buf[32];
	std::size_t n = utoa(v, buf);
	return std::string(buf, n);
}

} // namespace

TEST(StringUtilsCountDigitsTests, HandlesFullRangeOfMagnitudes) {
	EXPECT_EQ(count_digits(0), 1);
	EXPECT_EQ(count_digits(9), 1);
	EXPECT_EQ(count_digits(10), 2);
	EXPECT_EQ(count_digits(12345), 5);
	EXPECT_EQ(count_digits(1'000'000'000LL), 10);
	EXPECT_EQ(count_digits(10'000'000'000LL), 11);
	EXPECT_EQ(count_digits(1'000'000'000'000LL), 13);
	EXPECT_EQ(count_digits(1'000'000'000'000'000LL), 16);
	EXPECT_EQ(count_digits(1'000'000'000'000'000'000LL), 19);
}

TEST(StringUtilsCountDigitsTests, HandlesNegativeAndInt64Min) {
	EXPECT_EQ(count_digits(-5), 1);
	EXPECT_EQ(count_digits(-12345), 5);
	EXPECT_EQ(count_digits(INT64_MIN), 19);
}

TEST(StringUtilsItoaTests, ConvertsPositiveValues) {
	EXPECT_EQ(toStr(0), "0");
	EXPECT_EQ(toStr(7), "7");
	EXPECT_EQ(toStr(12345), "12345");
	EXPECT_EQ(toStr(9'223'372'036'854'775'807LL), "9223372036854775807");
}

TEST(StringUtilsItoaTests, ConvertsNegativeValues) {
	EXPECT_EQ(toStr(INT64_MIN), "-9223372036854775808");
	EXPECT_EQ(toStr(-1), "-1");
	EXPECT_EQ(toStr(-42), "-42");
	EXPECT_EQ(toStr(-9999999), "-9999999");
}

TEST(StringUtilsUtoaTests, ConvertsUnsignedValues) {
	EXPECT_EQ(utoStr(0U), "0");
	EXPECT_EQ(utoStr(1U), "1");
	EXPECT_EQ(utoStr(4096U), "4096");
	EXPECT_EQ(utoStr(1000000000ULL), "1000000000");
}

TEST(StringUtilsParseInt64Tests, ReadsTheWholeText) {
	const auto parse = [](std::string_view text, int64_t &out) {
		return parse_int64(text.data(), text.data() + text.size(), out);
	};

	int64_t value = 0;
	for (const auto &[text, expected] : std::initializer_list<std::pair<std::string_view, int64_t>>{
			 {"0", 0}, {"7", 7}, {"12345", 12345}, {"-42", -42}, {"00023", 23},
			 {"999999999999999999", 999999999999999999}, {"-999999999999999999", -999999999999999999},
			 {"9223372036854775807", INT64_MAX}, {"-9223372036854775808", INT64_MIN},
			 {"0000000000000000000000012", 12}}) {
		EXPECT_TRUE(parse(text, value)) << text;
		EXPECT_EQ(value, expected) << text;
	}

	value = 7;
	for (const std::string_view text : {"", "-", "abc", "1a", "a1", "1.0", "+1", " 1", "1 ", "--1", "1-",
										"9223372036854775808", "123456789012345678901", "12345678901234567x9"}) {
		EXPECT_FALSE(parse(text, value)) << text;
	}
	EXPECT_EQ(value, 7);
}

TEST(StringUtilsIsDigitTests, DetectsDigits) {
	EXPECT_TRUE(is_digit('0'));
	EXPECT_TRUE(is_digit('5'));
	EXPECT_TRUE(is_digit('9'));
	EXPECT_FALSE(is_digit('a'));
	EXPECT_FALSE(is_digit('.'));
	EXPECT_FALSE(is_digit(' '));
	EXPECT_FALSE(is_digit(':')); // ':' == '9' + 1, just above the digit range
}

TEST(StringUtilsParseUint32Tests, ValidAndInvalidInputs) {
	uint32_t out = 0;

	const char *good = "4096";
	EXPECT_TRUE(parse_uint32(good, good + 4, out));
	EXPECT_EQ(out, 4096U);

	EXPECT_FALSE(parse_uint32(nullptr, nullptr, out));

	const char *empty = "x";
	EXPECT_FALSE(parse_uint32(empty, empty, out)); // begin == end

	const char *mixed = "12ab";
	EXPECT_FALSE(parse_uint32(mixed, mixed + 4, out)); // trailing non-digits
}

namespace {

// The text of a number, or "none" when it has none.
std::string text(double value) {
	char buf[MAX_DOUBLE_SIZE + 1];
	std::memset(buf, '#', sizeof(buf));
	const std::size_t size = write_double(value, buf);
	EXPECT_LE(size, MAX_DOUBLE_SIZE);
	return size == 0 ? "none" : std::string(buf, size);
}

bool parseDouble(std::string_view number, double &out) {
	return parse_double(number.data(), number.data() + number.size(), out);
}

} // namespace

TEST(StringUtilsWriteDoubleTests, KeepsEveryDecimal) {
	EXPECT_EQ(text(19.99), "19.99"); // the nearest double is 19.989999...
	EXPECT_EQ(text(10.1235), "10.1235");
	EXPECT_EQ(text(1.23456), "1.23456");
	EXPECT_EQ(text(-0.00012345), "-0.00012345");
	EXPECT_EQ(text(0.123456789012), "0.123456789012");
	EXPECT_EQ(text(38.42), "38.42");
	EXPECT_EQ(text(0.1), "0.1");
	EXPECT_EQ(text(0.05), "0.05");
	EXPECT_EQ(text(100.5), "100.5");
	EXPECT_EQ(text(123456789.25), "123456789.25");
	EXPECT_EQ(text(99999999999.9999), "99999999999.9999");
	EXPECT_EQ(text(0.00000001), "0.00000001");
	EXPECT_EQ(text(0.00000000012), "0.00000000012");
}

TEST(StringUtilsWriteDoubleTests, WritesWholeNumbers) {
	EXPECT_EQ(text(0.0), "0");
	EXPECT_EQ(text(-0.0), "0");
	EXPECT_EQ(text(100.0), "100");
	EXPECT_EQ(text(-7.0), "-7");
	EXPECT_EQ(text(9007199254740991.0), "9007199254740991");
	EXPECT_EQ(text(9007199254740992.0), "9007199254740992");
	EXPECT_EQ(text(1e18), "1000000000000000000");
	EXPECT_EQ(text(-9223372036854774784.0), "-9223372036854774784");
	EXPECT_EQ(text(4503599627370495.5), "4503599627370495.5");
}

TEST(StringUtilsWriteDoubleTests, LeavesOutTheNoiseOfTheArithmetic) {
	EXPECT_EQ(text(0.1 + 0.2), "0.3");
	EXPECT_EQ(text(1.1 * 1.1), "1.21");
	EXPECT_EQ(text(0.1 * 3 * 10), "3");
	EXPECT_EQ(text(99.99999999999999999 + 1e-13), "100");
	EXPECT_EQ(text(1e-30), "0");
	EXPECT_EQ(text(-1e-30), "0");
	EXPECT_EQ(text(-0.000001234567890123456), "-0.00000123456789012346");
	EXPECT_EQ(text(9.9999999999999999e-6), "0.00001");
}

TEST(StringUtilsWriteDoubleTests, RefusesWhatHasNoText) {
	EXPECT_EQ(text(std::nan("")), "none");
	EXPECT_EQ(text(HUGE_VAL), "none");
	EXPECT_EQ(text(-HUGE_VAL), "none");
	EXPECT_EQ(text(9223372036854775808.0), "none");
}

// Every decimal of up to 15 digits comes back as the same text and as the same double.
TEST(StringUtilsWriteDoubleTests, DecimalsComeBackTheSame) {
	std::mt19937_64 random(20270101);
	for (int32_t i = 0; i < 300000; ++i) {
		const int32_t digits = static_cast<int32_t>(random() % 15) + 1;
		const int32_t decimals = static_cast<int32_t>(random() % 16);
		uint64_t number = random() % static_cast<uint64_t>(POWERS_OF_10[digits]);
		std::string expected = std::to_string(number);
		if (decimals > 0) {
			if (expected.size() <= static_cast<std::size_t>(decimals)) {
				expected.insert(0, static_cast<std::size_t>(decimals) + 1 - expected.size(), '0');
			}
			expected.insert(expected.size() - static_cast<std::size_t>(decimals), 1, '.');
			expected.erase(expected.find_last_not_of('0') + 1);
			if (expected.back() == '.') {
				expected.pop_back();
			}
		}

		double value = 0.0;
		ASSERT_TRUE(parseDouble(expected, value)) << expected;
		ASSERT_EQ(value, std::strtod(expected.c_str(), nullptr)) << expected;
		ASSERT_EQ(text(value), expected);
	}
}

TEST(StringUtilsParseDoubleTests, ReadsTheNearestDouble) {
	double value = 0.0;
	for (const char *number : {"10.29", "-0.00012345", ".5", "5.", "0", "-0", "0.0", "007.50", "123456789012345678",
							   "1234567890123456789012", "0.1234567890123456789012345", "9007199254740993",
							   "1.50000000000000000000000", "0.0000000000000000000000001", "-99999999999999999999.99"}) {
		EXPECT_TRUE(parseDouble(number, value)) << number;
		EXPECT_EQ(value, std::strtod(number, nullptr)) << number;
	}
}

TEST(StringUtilsParseDoubleTests, RefusesWhatIsNotADecimal) {
	double value = 7.0;
	for (const std::string_view number : {"", "-", ".", "-.", "abc", "1,5", "+1.5", " 1.5", "1.5 ", "1.2.3", "1e3",
										  "1.5x", "x1.5", "--1", "inf", "nan", "0x10", "1.25\x01" "38=7"}) {
		EXPECT_FALSE(parseDouble(number, value)) << number;
	}
	EXPECT_FALSE(parseDouble(std::string(400, '9'), value));
	EXPECT_EQ(value, 7.0);
}

} // namespace falconfix
