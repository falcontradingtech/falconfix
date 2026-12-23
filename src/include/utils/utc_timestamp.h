// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace falconfix {

// Reads HH:MM:SS with an optional fraction of a second, as the number HHMMSSmmm. Digits after the milliseconds are
// dropped. Returns whether the text is a valid time.
[[nodiscard]] inline bool parseUtcTime(const char *begin, const char *end, int64_t &out) noexcept {
    constexpr std::ptrdiff_t SECONDS_SIZE = 8;

    const std::ptrdiff_t size = end - begin;
    if (size < SECONDS_SIZE || begin[2] != ':' || begin[5] != ':') [[unlikely]] {
        return false;
    }

    bool valid = true;
    const auto digit = [&](std::ptrdiff_t position) noexcept {
        const uint32_t value = static_cast<uint32_t>(static_cast<unsigned char>(begin[position])) - '0';
        valid &= value <= 9;
        return value;
    };

    const uint32_t hour = digit(0) * 10 + digit(1);
    const uint32_t minute = digit(3) * 10 + digit(4);
    const uint32_t second = digit(6) * 10 + digit(7);

    uint32_t milliseconds = 0;
    if (size > SECONDS_SIZE) {
        if (begin[SECONDS_SIZE] != '.' || size == SECONDS_SIZE + 1) [[unlikely]] {
            return false;
        }

        uint32_t weight = 100;
        for (std::ptrdiff_t i = SECONDS_SIZE + 1; i < size; ++i) {
            milliseconds += digit(i) * weight;
            weight /= 10;
        }
    }

    // A leap second is written as 60.
    if (!valid || hour > 23 || minute > 59 || second > 60) [[unlikely]] {
        return false;
    }
    out = static_cast<int64_t>((hour * 100 + minute) * 100 + second) * 1000 + milliseconds;
    return true;
}

// Reads YYYYMMDD, as the number with the same digits. Returns 0 when the eight characters are not a valid date.
[[nodiscard]] inline int32_t parseUtcDate(const char *begin) noexcept {
    uint32_t value = 0;
    bool valid = true;
    for (std::ptrdiff_t i = 0; i < 8; ++i) {
        const uint32_t digit = static_cast<uint32_t>(static_cast<unsigned char>(begin[i])) - '0';
        valid &= digit <= 9;
        value = value * 10 + digit;
    }

    const std::chrono::year_month_day date{std::chrono::year{static_cast<int32_t>(value / 10000 % 10000)},
                                           std::chrono::month{value / 100 % 100}, std::chrono::day{value % 100}};
    return valid && value >= 10000 && date.ok() ? static_cast<int32_t>(value) : 0;
}

// Reads a UTCTimestamp, YYYYMMDD-HH:MM:SS with an optional fraction of a second, as the number YYYYMMDDHHMMSSmmm.
// Digits after the milliseconds are dropped. Returns 0 when the text is not a valid timestamp.
[[nodiscard]] inline int64_t parseUtcTimestamp(const char *begin, const char *end) noexcept {
    constexpr std::ptrdiff_t TIME_START = 9;

    if (end - begin < TIME_START || begin[TIME_START - 1] != '-') [[unlikely]] {
        return 0;
    }

    int64_t time = 0;
    const int32_t date = parseUtcDate(begin);
    if (date == 0 || !parseUtcTime(begin + TIME_START, end, time)) [[unlikely]] {
        return 0;
    }
    return date * int64_t{1'000'000'000} + time;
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
