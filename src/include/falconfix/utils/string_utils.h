// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#if defined(__APPLE__)
#    include <xlocale.h>
#endif

namespace falconfix {

static constexpr char VZERO='0';
static constexpr char END='\0';
static constexpr char SIGNAL='-';
static constexpr char POINT='.';
static constexpr uint64_t BASE=10;

// The value of a digit; above 9 for any other character.
constexpr uint8_t to_digit(char c) noexcept { return static_cast<uint8_t>(c - VZERO); }

constexpr int32_t count_digits(int64_t n) {
    /*
        2'147'483'647                   // 32 => max 10 digits
        9'223'372'036'854'775'807       // 64 => max 20 digits
    */
    if (n<0) n=(n==INT64_MIN)?INT64_MAX:-n;
    if (n<10) return 1;
    if (n<100) return 2;
    if (n<1'000) return 3;
    if (n<10'000) return 4;
    if (n<100'000) return 5;
    if (n<1'000'000) return 6;
    if (n<10'000'000) return 7;
    if (n<100'000'000) return 8;
    if (n<1'000'000'000) return 9;
    if (n<10'000'000'000) return 10;
    if (n<100'000'000'000) return 11;
    if (n<1'000'000'000'000) return 12;
    if (n<10'000'000'000'000) return 13;
    if (n<100'000'000'000'000) return 14;
    if (n<1'000'000'000'000'000) return 15;
    if (n<10'000'000'000'000'000) return 16;
    if (n<100'000'000'000'000'000) return 17;
    if (n<1'000'000'000'000'000'000) return 18;
    return 19;
}

inline std::size_t itoa(const int64_t value, char *out) {
    if (value<0) {
        uint64_t tmp=0-static_cast<uint64_t>(value); // the lowest int64_t has no positive int64_t
        char *reverse=out;
        reverse+=count_digits(value)+1;
        char *end=reverse;
        do {
            *(--reverse)=static_cast<char>(VZERO+tmp%BASE);
            tmp/=BASE;
        } while (tmp!=0);
        *(--reverse)=SIGNAL;
        *(++end)=END;
        return static_cast<std::size_t>(end - out - 1);
    }
    else {
        int64_t tmp=value;
        char *reverse=out;
        reverse+=count_digits(tmp);
        char *end=reverse;
        do {
            *(--reverse)=static_cast<char>(VZERO+tmp%BASE);
            tmp/=BASE;
        } while (tmp!=0);
        *(++end)=END;
        return static_cast<std::size_t>(end - out - 1);
    }
}

inline std::size_t utoa(const std::size_t value, char *out) {
    size_t tmp=value;
    char *reverse=out;
    reverse+=count_digits(tmp);
    char *end=reverse;
    do {
        *(--reverse)=static_cast<char>(VZERO+tmp%BASE);
        tmp/=BASE;
    } while (tmp!=0);
    *(++end)=END;
    return static_cast<std::size_t>(end - out - 1);

}

inline bool is_digit(char c) noexcept {
    return to_digit(c) <= 9;
}

inline bool parse_uint32(const char *begin, const char *end, uint32_t &out) noexcept {
    if (begin == nullptr || end == nullptr || begin >= end) {
        return false;
    }

    const auto result = std::from_chars(begin, end, out);
    return result.ec == std::errc{} && result.ptr == end;
}

// Reads an integer that takes the whole of [begin, end): digits, with an optional minus sign.
[[nodiscard]] inline bool parse_int64(const char *begin, const char *end, int64_t &out) noexcept {
    constexpr std::ptrdiff_t SAFE_DIGITS = 18; // that many never overflow

    const char *p = begin;
    const bool negative = p != end && *p == SIGNAL;
    p += negative;

    const std::ptrdiff_t size = end - p;
    if (size <= 0) [[unlikely]] {
        return false;
    }
    if (size > SAFE_DIGITS) [[unlikely]] {
        int64_t value = 0;
        const auto result = std::from_chars(begin, end, value);
        if (result.ec != std::errc{} || result.ptr != end) {
            return false;
        }
        out = value;
        return true;
    }

    int64_t value = 0;
    for (; p != end; ++p) {
        const uint8_t digit = to_digit(*p);
        if (digit > 9) [[unlikely]] {
            return false;
        }
        value = value * 10 + digit;
    }
    out = negative ? -value : value;
    return true;
}

inline constexpr double POWERS_OF_10[] = {1e0,  1e1,  1e2,  1e3,  1e4,  1e5,  1e6,  1e7,
                                          1e8,  1e9,  1e10, 1e11, 1e12, 1e13, 1e14, 1e15,
                                          1e16, 1e17, 1e18, 1e19, 1e20, 1e21, 1e22};
inline constexpr uint64_t MAX_EXACT_INTEGER = uint64_t{1} << 53; // a double holds every integer up to it

// The nearest double to a text already checked to be digits with a point, never using the locale. libc++, the standard
// library of macOS, only has std::from_chars for floating point in recent versions, and defines __cpp_lib_to_chars
// once it is complete.
[[nodiscard]] inline bool parse_long_decimal(const char *begin, const char *end, double &out) noexcept {
#if defined(__cpp_lib_to_chars)
    double value = 0; // a number too large to hold leaves out as it was, and the library of MSVC writes infinity
    if (std::from_chars(begin, end, value, std::chars_format::fixed).ec != std::errc{}) {
        return false;
    }
    out = value;
    return true;
#else
    char buffer[128];
    const std::size_t size = static_cast<std::size_t>(end - begin);
    if (size >= sizeof(buffer)) {
        return false;
    }
    std::memcpy(buffer, begin, size);
    buffer[size] = END;

#    if defined(__APPLE__)
    const double value = ::strtod_l(buffer, nullptr, nullptr); // the last nullptr: the C locale
#    else
    const double value = std::strtod(buffer, nullptr);
#    endif
    if (!std::isfinite(value)) {
        return false;
    }
    out = value;
    return true;
#endif
}

// Reads a decimal number that takes the whole of [begin, end), as FIX writes it: digits, with an optional minus sign
// and an optional point. There is no exponent, plus sign, infinity or NaN.
[[nodiscard]] inline bool parse_double(const char *begin, const char *end, double &out) noexcept {
    constexpr std::ptrdiff_t SAFE_DIGITS = 19; // that many never overflow

    const char *p = begin;
    const bool negative = p != end && *p == SIGNAL;
    p += negative;

    const char *first = p;
    const char *point = nullptr;
    uint64_t digits = 0; // wraps around in a long number, which does not use it
    for (; p != end; ++p) {
        const uint8_t digit = to_digit(*p);
        if (digit <= 9) [[likely]] {
            digits = digits * 10 + digit;
        }
        else if (*p == POINT && point == nullptr) {
            point = p;
        }
        else {
            return false;
        }
    }

    const std::ptrdiff_t count = end - first - (point != nullptr);
    if (count <= 0) [[unlikely]] {
        return false;
    }
    if (count > SAFE_DIGITS || digits > MAX_EXACT_INTEGER) [[unlikely]] {
        return parse_long_decimal(begin, end, out);
    }

    // Both are exact, so the division gives the double nearest to the text.
    const double value = static_cast<double>(digits) / POWERS_OF_10[point != nullptr ? end - point - 1 : 0];
    out = negative ? -value : value;
    return true;
}

// The digits of a positive number, rounded to that many, without the point. Returns the exponent of the first one.
inline int32_t decimal_digits(double value, int32_t count, char *digits) noexcept {
    char text[32];
#if defined(__cpp_lib_to_chars)
    *std::to_chars(text, text + sizeof(text) - 1, value, std::chars_format::scientific, count - 1).ptr = END;
#else
    std::snprintf(text, sizeof(text), "%.*e", static_cast<int>(count - 1), value);
#endif
    const char *p = text;
    for (; *p != 'e'; ++p) {
        if (to_digit(*p) <= 9) { // the point may be another character in the locale
            *digits++ = *p;
        }
    }
    return static_cast<int32_t>(std::strtol(p + 1, nullptr, 10));
}

// The usual price: the nearest double to a decimal of up to 15 digits with that many places. Writes it without the
// zeros at the end. Returns the size, or 0 when the positive number, which is not an integer, is not such a decimal.
template<std::size_t PLACES>
[[nodiscard]] inline std::size_t write_decimal(double number, char *out) noexcept {
    constexpr double FIFTEEN_DIGITS = 1e15;
    constexpr uint64_t SCALE = static_cast<uint64_t>(POWERS_OF_10[PLACES]);

    const double scaled = number * POWERS_OF_10[PLACES] + 0.5;
    if (scaled >= FIFTEEN_DIGITS) {
        return 0;
    }
    const uint64_t digits = static_cast<uint64_t>(scaled);
    if (static_cast<double>(digits) / POWERS_OF_10[PLACES] != number) {
        return 0;
    }

    char *point = out + itoa(static_cast<int64_t>(digits / SCALE), out);
    *point = POINT;
    uint64_t fraction = digits % SCALE; // never 0
    std::size_t places = PLACES;
    for (; fraction % 10 == 0; fraction /= 10) {
        --places;
    }
    for (std::size_t i = places; i > 0; --i, fraction /= 10) {
        point[i] = static_cast<char>(VZERO + fraction % 10);
    }
    return static_cast<std::size_t>(point - out) + places + 1;
}

inline constexpr std::size_t MAX_DOUBLE_SIZE = 24;

// Writes a number as FIX does, without exponent, in at most MAX_DOUBLE_SIZE bytes. A decimal of up to 15 significant
// digits is written as it is; what is beyond them is the noise of the arithmetic, and 0.1 + 0.2 is written 0.3. A
// larger number is written exactly. There are at most 20 decimals, and what is below 1e-20 is written 0. Returns the
// size, or 0 when there is no such text: NaN, infinity and what does not fit an int64_t.
[[nodiscard]] inline std::size_t write_double(double value, char *out) noexcept {
    constexpr double LIMIT = 9223372036854775808.0; // 2^63
    constexpr double FIFTEEN_DIGITS = 1e15;
    constexpr int32_t MAX_DECIMALS = 20;

    const double number = std::fabs(value);
    if (!(number < LIMIT)) [[unlikely]] {
        return 0;
    }

    char *p = out;
    if (value < 0) {
        *p++ = SIGNAL;
    }

    const int64_t integer = static_cast<int64_t>(number);
    if (static_cast<double>(integer) == number) {
        return static_cast<std::size_t>(p - out) + itoa(integer, p);
    }

    std::size_t size = write_decimal<4>(number, p);
    if (size == 0) {
        size = write_decimal<8>(number, p);
    }
    if (size != 0) [[likely]] {
        return static_cast<std::size_t>(p - out) + size;
    }

    char digits[24];
    int32_t count = number < FIFTEEN_DIGITS ? 15 : 17;
    int32_t exponent = decimal_digits(number, count, digits);
    if (count - 1 - exponent > MAX_DECIMALS) [[unlikely]] {
        count = MAX_DECIMALS + 1 + exponent;
        if (count <= 0) {
            *out = VZERO;
            return 1;
        }
        exponent = decimal_digits(number, count, digits);
    }
    while (count > 1 && digits[count - 1] == VZERO) {
        --count;
    }

    if (exponent < 0) {
        *p++ = VZERO;
        *p++ = POINT;
        p = std::fill_n(p, -exponent - 1, VZERO);
        p = std::copy_n(digits, count, p);
        return static_cast<std::size_t>(p - out);
    }

    const int32_t whole = exponent + 1;
    p = std::copy_n(digits, std::min(whole, count), p);
    if (count > whole) {
        *p++ = POINT;
        p = std::copy_n(digits + whole, count - whole, p);
    }
    else { // rounded to an integer that ends in zeros
        p = std::fill_n(p, whole - count, VZERO);
    }
    return static_cast<std::size_t>(p - out);
}

} // namespace falconfix
