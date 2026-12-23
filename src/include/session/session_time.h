// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <chrono>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

#if defined(__APPLE__)
#    include <CoreFoundation/CoreFoundation.h>
#endif

namespace falconfix::session_time {

struct LocalTimePoint {
    int64_t secondsSinceMidnight{0};
    int weekday{0}; // std::chrono::weekday c_encoding: Sunday=0
};

inline std::string_view normalizeTimeZone(std::string_view timeZone) noexcept {
    if (timeZone.empty() || timeZone == "UTC" || timeZone == "Z" || timeZone == "GMT") {
        return "UTC";
    }

    return timeZone;
}

#if defined(__APPLE__)

// The standard library of macOS has no time zone database, so the zones come
// from the system.
inline CFTimeZoneRef copyTimeZone(std::string_view timeZone, bool useLocalTime) {
    if (useLocalTime) {
        return CFTimeZoneCopySystem();
    }

    const auto name = normalizeTimeZone(timeZone);
    CFTimeZoneRef zone = nullptr;
    const CFStringRef text = CFStringCreateWithBytes(kCFAllocatorDefault,
                                                     reinterpret_cast<const UInt8 *>(name.data()),
                                                     static_cast<CFIndex>(name.size()),
                                                     kCFStringEncodingUTF8,
                                                     false);
    if (text != nullptr) {
        zone = CFTimeZoneCreateWithName(kCFAllocatorDefault, text, false);
        CFRelease(text);
    }
    if (zone == nullptr) {
        throw std::runtime_error("Unknown time zone: " + std::string(name));
    }
    return zone;
}

inline void requireTimeZone(std::string_view timeZone, bool useLocalTime) {
    CFRelease(copyTimeZone(timeZone, useLocalTime));
}

inline std::chrono::local_seconds toLocalTime(std::string_view timeZone,
                                              std::chrono::sys_seconds time,
                                              bool useLocalTime) {
    const CFTimeZoneRef zone = copyTimeZone(timeZone, useLocalTime);
    const auto absoluteTime = static_cast<CFAbsoluteTime>(time.time_since_epoch().count())
                            - kCFAbsoluteTimeIntervalSince1970;
    const auto offset = static_cast<int64_t>(CFTimeZoneGetSecondsFromGMT(zone, absoluteTime));
    CFRelease(zone);
    return std::chrono::local_seconds{time.time_since_epoch() + std::chrono::seconds{offset}};
}

#else

inline const std::chrono::time_zone *resolveTimeZone(std::string_view timeZone,
                                                     bool useLocalTime = false) {
    if (useLocalTime) {
        return std::chrono::current_zone();
    }

    return std::chrono::locate_zone(normalizeTimeZone(timeZone));
}

inline void requireTimeZone(std::string_view timeZone, bool useLocalTime) {
    (void)resolveTimeZone(timeZone, useLocalTime);
}

inline std::chrono::local_seconds toLocalTime(std::string_view timeZone,
                                              std::chrono::sys_seconds time,
                                              bool useLocalTime) {
    return resolveTimeZone(timeZone, useLocalTime)->to_local(time);
}

#endif

inline void validateTimeZone(std::string_view timeZone,
                             bool useLocalTime = false) {
    if (useLocalTime && !timeZone.empty()) {
        throw std::runtime_error("TimeZone cannot be used together with UseLocalTime");
    }

    requireTimeZone(timeZone, useLocalTime);
}

inline LocalTimePoint localTimePoint(std::string_view timeZone,
                                     int64_t epochSeconds = -1,
                                     bool useLocalTime = false) {
    const auto sysNow = (epochSeconds >= 0)
        ? std::chrono::sys_seconds{std::chrono::seconds{epochSeconds}}
        : std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());

    const auto localNow = toLocalTime(timeZone, sysNow, useLocalTime);
    const auto localDay = std::chrono::floor<std::chrono::days>(localNow);
    const auto localTod = std::chrono::duration_cast<std::chrono::seconds>(localNow - localDay).count();

    return LocalTimePoint{
        .secondsSinceMidnight = static_cast<int64_t>(localTod),
        .weekday = static_cast<int>(std::chrono::weekday{localDay}.c_encoding()),
    };
}

inline int64_t secondsSinceMidnight(std::string_view timeZone,
                                    int64_t epochSeconds = -1,
                                    bool useLocalTime = false) {
    return localTimePoint(timeZone, epochSeconds, useLocalTime).secondsSinceMidnight;
}

} // namespace falconfix::session_time
