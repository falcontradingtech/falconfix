// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <cstdint>
#include <ctime>
#include <stdexcept>

#include <falconfix/session/session_time.h>

TEST(SessionTimeZoneTests, UtcAliasMapsToUtc) {
    constexpr int64_t epochSeconds = 1768489800; // 2026-01-15 15:10:00 UTC
    EXPECT_EQ(falconfix::session_time::secondsSinceMidnight("", epochSeconds), 15 * 3600 + 10 * 60);
    EXPECT_EQ(falconfix::session_time::secondsSinceMidnight("UTC", epochSeconds), 15 * 3600 + 10 * 60);
    EXPECT_EQ(falconfix::session_time::secondsSinceMidnight("Z", epochSeconds), 15 * 3600 + 10 * 60);
    EXPECT_EQ(falconfix::session_time::secondsSinceMidnight("GMT", epochSeconds), 15 * 3600 + 10 * 60);
}

TEST(SessionTimeZoneTests, ConvertsUtcToNamedTimeZoneWithDstAwareness) {
    constexpr int64_t winterEpochSeconds = 1768489800; // 2026-01-15 15:10:00 UTC
    constexpr int64_t summerEpochSeconds = 1784128200; // 2026-07-15 15:10:00 UTC

    EXPECT_EQ(
        falconfix::session_time::secondsSinceMidnight("America/New_York", winterEpochSeconds),
        10 * 3600 + 10 * 60
    );
    EXPECT_EQ(
        falconfix::session_time::secondsSinceMidnight("America/New_York", summerEpochSeconds),
        11 * 3600 + 10 * 60
    );
}

TEST(SessionTimeZoneTests, RejectsInvalidTimeZone) {
    EXPECT_THROW(
        (void)falconfix::session_time::validateTimeZone("FalconFIX/InvalidZone"),
        std::runtime_error
    );
}

TEST(SessionTimeZoneTests, UseLocalTimeUsesCurrentSystemZone) {
    constexpr int64_t epochSeconds = 1768489800; // 2026-01-15 15:10:00 UTC
    const auto point = falconfix::session_time::localTimePoint("", epochSeconds, true);

    const std::time_t time = epochSeconds;
    std::tm local{};
#if defined(_WIN32)
    ASSERT_EQ(::localtime_s(&local, &time), 0);
#else
    ASSERT_NE(::localtime_r(&time, &local), nullptr);
#endif

    EXPECT_EQ(point.secondsSinceMidnight, local.tm_hour * 3600 + local.tm_min * 60 + local.tm_sec);
    EXPECT_EQ(point.weekday, local.tm_wday);
}
