// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <memory>
#include <mutex>

#include <falconfix/connection/i_connection.h>
#include <falconfix/session/session_base.h>
#include <falconfix/session/session_settings.h>
#include <falconfix/socket/i_socket_context.h>
#include <falconfix/socket/i_tcp_server.h>
#include <falconfix/socket/i_tcp_socket.h>

namespace falconfix {

class TCPAcceptorConnection final : public IConnection {
    socket::ISocketContext &m_engine;
    SessionBase &m_session;
    SessionConfig::Connection m_config;

    std::shared_ptr<socket::ITCPServer> m_server;
    mutable std::mutex m_socketMutex;
    std::shared_ptr<socket::ITCPSocket> m_socket;

    // The mutex is held for the whole duration of every socket/accept callback; detach() takes it so
    // the owner (and its Session) cannot be destroyed while a callback is still running.
    struct Guard {
        std::recursive_mutex mutex;
        TCPAcceptorConnection *connection{nullptr}; // null once detached
        bool accepting{true};
    };
    std::shared_ptr<Guard> m_guard{std::make_shared<Guard>()};

    // The context of the callbacks of one accepted socket. A socket that was replaced may still have
    // handlers to run, even after this connection is gone, so its callbacks own the context.
    struct Accepted {
        std::shared_ptr<Guard> guard;
        socket::ITCPSocket *socket{nullptr};
    };

public:
    TCPAcceptorConnection(socket::ISocketContext &engine,
                          SessionBase &session,
                          const SessionConfig::Connection &config) noexcept;

    FFStatus start() noexcept override;
    FFStatus write(const char *data, std::size_t size) noexcept override;
    FFStatus writeAsync(const char *data, std::size_t size) noexcept override;
    void disconnect() noexcept override;
    void stopAccepting() noexcept override;
    void close() noexcept override;
    void detach() noexcept override;

private:
    std::shared_ptr<socket::ITCPSocket> currentSocket() const noexcept;
    std::shared_ptr<socket::ITCPSocket> exchangeSocket(std::shared_ptr<socket::ITCPSocket> socket) noexcept;

    template<typename Function>
    static void withCurrent(void *ctx, Function &&function) noexcept;

    static void onAccept(void *ctx, std::shared_ptr<socket::ITCPSocket> socket) noexcept;
    static void onConnected(void *ctx) noexcept;
    static void onRead(void *ctx, socket::SocketReadView view) noexcept;
    static void onClosed(void *ctx) noexcept;
    FFStatus onTimer() noexcept override {  return FF_OK(); }
};

} // namespace falconfix
