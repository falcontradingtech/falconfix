// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>

#include <falconfix/connection/i_connection.h>
#include <falconfix/session/session_base.h>
#include <falconfix/session/session_settings.h>
#include <falconfix/socket/i_tcp_socket.h>
#include <falconfix/socket/i_socket_context.h>

namespace falconfix {

class TCPInitiatorConnection final : public IConnection {
    socket::ISocketContext &m_engine;
    SessionBase &m_session;
    SessionConfig::Connection m_config;
    std::shared_ptr<socket::ITCPSocket> m_socket;
    mutable std::mutex m_socketMutex;
    // Held for the whole duration of every socket callback; detach() takes it so the
    // owner (and its Session) cannot be destroyed while a callback is still running.
    std::recursive_mutex m_callbackMutex;
    bool m_detached{false};
    std::size_t m_nextConnectIndex{0};
    std::atomic<uint64_t> m_nextAttemptMs{0}; // the timer does not connect before it

public:
    TCPInitiatorConnection(socket::ISocketContext &engine,
                           SessionBase &session,
                           const SessionConfig::Connection &config) noexcept;

    FFStatus start() noexcept override;
    FFStatus write(const char *data, std::size_t size) noexcept override;
    FFStatus writeAsync(const char *data, std::size_t size) noexcept override;
    void disconnect() noexcept override;
    void close() noexcept override;
    void detach() noexcept override;

private:
    SessionConfig::Connection::Endpoint currentEndpoint() const noexcept;
    void advanceToNextEndpoint() noexcept;
    void resetToPrimaryEndpoint() noexcept;
    std::shared_ptr<socket::ITCPSocket> currentSocket() const noexcept;
    void releaseSocket() noexcept;
    void waitToReconnect() noexcept;
    static void onConnected(void *ctx) noexcept;
    static void onRead(void *ctx, socket::SocketReadView view) noexcept;
    static void onClosed(void *ctx) noexcept;
    static void onError(void *ctx, falconfix::errors::ErrorCode, std::string_view) noexcept;
    FFStatus onTimer() noexcept override;
};

} // namespace falconfix
