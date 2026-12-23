// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <cstdint>
#include <string_view>

namespace falconfix {

enum class ProtocolVersion : uint8_t {
    Unknown = 0,
    FIX40,
    FIX41,
    FIX42,
    FIX43,
    FIX44,
    FIX50,
    FIX50SP1,
    FIX50SP2,
    FIXT11,
};

struct FIXMessageRef {
    void *ptr{nullptr};
    std::string_view msgType{};
    ProtocolVersion protocol{ProtocolVersion::Unknown};
    bool possDup{false};
    bool possResend{false};

    template<typename T>
    T &as() noexcept { return *static_cast<T *>(ptr); }

    template<typename T>
    const T &as() const noexcept { return *static_cast<const T *>(ptr); }

    template<typename Msg>
    [[nodiscard]] bool is() const noexcept {
        return ptr != nullptr &&
               protocol == Msg::Protocol::VERSION &&
               msgType == Msg::MSGTYPE;
    }

    [[nodiscard]] explicit operator bool() const noexcept { return ptr != nullptr; }
};

} // namespace falconfix
