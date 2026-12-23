// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>

#include <falconfix/utils/error_codes.h>
#include <falconfix/utils/string_utils.h>
#include <falconfix/utils/utc_timestamp.h>

// How the generated messages read the values of the fields that are not text. Each function takes the whole value,
// says whether it is valid, and only writes to out when it is. parse_int64 and parse_double are in string_utils.h.
namespace falconfix {

// What the encode of a part of a message returns: where it stopped writing, or a null end, the tag of the field that
// cannot be written and why.
struct EncodeResult {
    char *end{nullptr};
    int32_t invalidTag{0};
    errors::Code code{errors::code::SUCCESS};
};

// Writes the SIZE characters of a tag and its '=', held in an integer. The bytes left of the integer are written too, and
// the value of the field goes over them.
template<std::size_t SIZE, typename Tag>
inline void write_tag(char *&p, Tag tag) noexcept {
    static_assert(SIZE <= sizeof(Tag));
    std::memcpy(p, &tag, sizeof(tag));
    p += SIZE;
}

// Reads a field of raw data, which may have the separator inside: it ends where its length says, and a separator must be
// there. Moves p to after it. False when the length is not the one of the data.
[[nodiscard]] inline bool read_data(const char *begin, const char *end, int64_t length, const char *&p, const char *&valueEnd) noexcept {
    if (length < 0 || length >= end - begin || begin[length] != '\x01') [[unlikely]] {
        return false;
    }
    valueEnd = begin + length;
    p = valueEnd + 1;
    return true;
}

[[nodiscard]] inline bool parse_bool(const char *begin, const char *end, bool &out) noexcept {
    if (end - begin != 1 || (*begin != 'Y' && *begin != 'N')) [[unlikely]] {
        return false;
    }
    out = *begin == 'Y';
    return true;
}

[[nodiscard]] inline bool parse_char(const char *begin, const char *end, char &out) noexcept {
    if (end - begin != 1) [[unlikely]] {
        return false;
    }
    out = *begin;
    return true;
}

// YYYYMMDD, as the number with the same digits.
[[nodiscard]] inline bool parse_date(const char *begin, const char *end, int32_t &out) noexcept {
    const int32_t value = end - begin == 8 ? parseUtcDate(begin) : 0;
    if (value == 0) [[unlikely]] {
        return false;
    }
    out = value;
    return true;
}

// HH:MM:SS with an optional fraction of a second, as the number HHMMSSmmm. Digits after the milliseconds are dropped.
[[nodiscard]] inline bool parse_time(const char *begin, const char *end, int32_t &out) noexcept {
    int64_t value = 0;
    if (!parseUtcTime(begin, end, value)) [[unlikely]] {
        return false;
    }
    out = static_cast<int32_t>(value);
    return true;
}

[[nodiscard]] inline bool parse_timestamp(const char *begin, const char *end, int64_t &out) noexcept {
    const int64_t value = parseUtcTimestamp(begin, end);
    if (value == 0) [[unlikely]] {
        return false;
    }
    out = value;
    return true;
}

} // namespace falconfix
