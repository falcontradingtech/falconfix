// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace falconfix {

// Reads a UTCTimestamp, YYYYMMDD-HH:MM:SS with an optional fraction of a second, as the number YYYYMMDDHHMMSSmmm.
// Digits after the milliseconds are dropped. Returns 0 when the text is not a valid timestamp.
[[nodiscard]] inline int64_t parseUtcTimestamp(const char *begin, const char *end) noexcept {
    constexpr std::ptrdiff_t SECONDS_SIZE = 17;

    const std::ptrdiff_t size = end - begin;
    if (size < SECONDS_SIZE || begin[8] != '-' || begin[11] != ':' || begin[14] != ':') [[unlikely]] {
        return 0;
    }

    bool valid = true;
    const auto digit = [&](std::ptrdiff_t position) noexcept {
        const uint32_t value = static_cast<uint32_t>(static_cast<unsigned char>(begin[position])) - '0';
        valid &= value <= 9;
        return value;
    };
    const auto twoDigits = [&](std::ptrdiff_t position) noexcept {
        return digit(position) * 10 + digit(position + 1);
    };

    const uint32_t year = twoDigits(0) * 100 + twoDigits(2);
    const uint32_t month = twoDigits(4);
    const uint32_t day = twoDigits(6);
    const uint32_t hour = twoDigits(9);
    const uint32_t minute = twoDigits(12);
    const uint32_t second = twoDigits(15);

    uint32_t milliseconds = 0;
    if (size > SECONDS_SIZE) {
        if (begin[SECONDS_SIZE] != '.' || size == SECONDS_SIZE + 1) [[unlikely]] {
            return 0;
        }

        uint32_t weight = 100;
        for (std::ptrdiff_t i = SECONDS_SIZE + 1; i < size; ++i) {
            milliseconds += digit(i) * weight;
            weight /= 10;
        }
    }

    // A leap second is written as 60.
    if (!valid || hour > 23 || minute > 59 || second > 60) [[unlikely]] {
        return 0;
    }

    const std::chrono::year_month_day date{std::chrono::year{static_cast<int32_t>(year)},
                                           std::chrono::month{month}, std::chrono::day{day}};
    if (year == 0 || !date.ok()) [[unlikely]] {
        return 0;
    }

    const int64_t yyyymmdd = (year * 100 + month) * 100 + day;
    const int64_t hhmmss = (hour * 100 + minute) * 100 + second;
    return (yyyymmdd * 1'000'000 + hhmmss) * 1000 + milliseconds;
}

// The milliseconds since the epoch of a timestamp read by parseUtcTimestamp.
[[nodiscard]] inline int64_t utcTimestampToEpochMs(int64_t timestamp) noexcept {
    const auto pair = [&](int64_t divisor) noexcept {
        return static_cast<uint32_t>((timestamp / divisor) % 100);
    };

    const std::chrono::sys_days date = std::chrono::year_month_day{
        std::chrono::year{static_cast<int32_t>(timestamp / 10'000'000'000'000)},
        std::chrono::month{pair(100'000'000'000)}, std::chrono::day{pair(1'000'000'000)}};

    const int64_t seconds = static_cast<int64_t>(date.time_since_epoch().count()) * 86400
                          + pair(10'000'000) * 3600 + pair(100'000) * 60 + pair(1000);
    return seconds * 1000 + timestamp % 1000;
}

struct UtcTimestampText {
    char text[21];
    std::size_t size;

    [[nodiscard]] std::string_view view() const noexcept { return {text, size}; }
};

// Writes milliseconds since the epoch as a UTCTimestamp, YYYYMMDD-HH:MM:SS or YYYYMMDD-HH:MM:SS.mmm.
[[nodiscard]] inline UtcTimestampText formatUtcTimestamp(int64_t epochMs, bool withMilliseconds) noexcept {
    const std::chrono::sys_time<std::chrono::milliseconds> time{std::chrono::milliseconds{epochMs}};
    const auto day = std::chrono::floor<std::chrono::days>(time);
    const std::chrono::year_month_day date{day};
    const std::chrono::hh_mm_ss clock{time - day};

    UtcTimestampText out{};
    const auto append = [&](int64_t value, std::size_t digits) noexcept {
        for (std::size_t i = digits; i-- > 0; value /= 10) {
            out.text[out.size + i] = static_cast<char>('0' + value % 10);
        }
        out.size += digits;
    };

    append(static_cast<int32_t>(date.year()), 4);
    append(static_cast<uint32_t>(date.month()), 2);
    append(static_cast<uint32_t>(date.day()), 2);
    out.text[out.size++] = '-';
    append(clock.hours().count(), 2);
    out.text[out.size++] = ':';
    append(clock.minutes().count(), 2);
    out.text[out.size++] = ':';
    append(clock.seconds().count(), 2);
    if (withMilliseconds) {
        out.text[out.size++] = '.';
        append(clock.subseconds().count(), 3);
    }
    return out;
}

} // namespace falconfix
