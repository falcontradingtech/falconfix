// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <cstdint>
#include <string_view>

#include <falconfix/utils/utc_timestamp.h>

namespace {

int64_t parse(std::string_view text) {
	return falconfix::parseUtcTimestamp(text.data(), text.data() + text.size());
}

} // namespace

TEST(UtcTimestampTests, ReadsTheFractionOfTheSecond) {
	EXPECT_EQ(parse("20261223-16:42:13"), 20261223164213000);
	EXPECT_EQ(parse("20261223-16:42:13.584"), 20261223164213584);
	EXPECT_EQ(parse("20261223-16:42:13.5"), 20261223164213500);
	EXPECT_EQ(parse("20261223-16:42:13.584999"), 20261223164213584);
	EXPECT_EQ(parse("20261223-16:42:13.584999999"), 20261223164213584);
}

TEST(UtcTimestampTests, AcceptsTheLimitsOfEachField) {
	EXPECT_EQ(parse("20240229-00:00:00.000"), 20240229000000000);
	EXPECT_EQ(parse("20261231-23:59:60.999"), 20261231235960999);
}

TEST(UtcTimestampTests, RefusesWhatIsNotATimestamp) {
	for (const std::string_view text :
		 {"", "0", "20261223", "20261223164213584", "20261223-16:42", "20261223 16:42:13", "20261223-16-42-13",
		  "20261223-16:42:13.", "20261223-16:42:13Z", "20261223-16:42:13.58x", "2026x223-16:42:13",
		  "20261323-16:42:13", "20260023-16:42:13", "20260231-16:42:13", "20230229-16:42:13", "20261200-16:42:13",
		  "20261223-24:00:00", "20261223-16:60:13", "20261223-16:42:61", "00001223-16:42:13", "-0261223-16:42:13"}) {
		EXPECT_EQ(parse(text), 0) << text;
	}
}

TEST(UtcTimestampTests, ConvertsToMillisecondsSinceTheEpoch) {
	EXPECT_EQ(falconfix::utcTimestampToEpochMs(parse("19700101-00:00:00.001")), 1);
	EXPECT_EQ(falconfix::utcTimestampToEpochMs(parse("20000229-12:34:56.789")), 951827696789);
	EXPECT_EQ(falconfix::utcTimestampToEpochMs(parse("20261223-16:42:13.584")), 1798044133584);
}

TEST(UtcTimestampTests, WritesMillisecondsSinceTheEpoch) {
	EXPECT_EQ(falconfix::formatUtcTimestamp(1798044133584, true).view(), "20261223-16:42:13.584");
	EXPECT_EQ(falconfix::formatUtcTimestamp(1798044133584, false).view(), "20261223-16:42:13");
	EXPECT_EQ(falconfix::formatUtcTimestamp(951782400007, true).view(), "20000229-00:00:00.007");
}
