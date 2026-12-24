// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <atomic>
#include <memory>

#include <falconfix/logger/engine_log.h>
#include <falconfix/logger/message_log.h>
#include <falconfix/session/session_settings.h>

namespace falconfix {

class LogFactory {
  public:
    // The engine logs where the first session that has a log does, in a file of its own (<session>.engine.log).
    static std::unique_ptr<EngineLog> createEngineLog(const SessionSettings &settings);
    static std::unique_ptr<MessageLog> createSessionLog(const SessionConfig &config);
    static void disableLogging() noexcept { m_disabled.store(true, std::memory_order_release); }
    static void setLoggingDisabled(bool disabled) noexcept { m_disabled.store(disabled, std::memory_order_release); }
    static bool isLoggingDisabled() noexcept { return m_disabled.load(std::memory_order_acquire); }
  private:
    inline static std::atomic_bool m_disabled{false};
};

} // namespace falconfix
