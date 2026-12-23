// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <falconfix/connection/tcp_acceptor_connection.h>

namespace falconfix {

namespace {

socket::SocketOptions buildSocketOptions(const SessionConfig::Connection &config) noexcept {
    socket::SocketOptions options{};
    options.m_noDelay = config.tcpNoDelay;
    options.m_sendBufferSize = config.socketSendBufferSize;
    options.m_recvBufferSize = config.socketRecvBufferSize;
    options.m_connectTimeoutMs = config.socketConnectTimeoutMs;
    options.m_maxWriteChunkSize = config.socketMaxWriteChunkSize;
    options.m_tlsCertFile = config.sslCertFile;
    options.m_tlsKeyFile = config.sslKeyFile;
    options.m_tlsCaFile = config.sslCaFile;
    options.m_tlsServerName = config.sslServerName;
    options.m_tlsVerifyPeer = config.sslVerifyPeer;
    return options;
}

} // namespace

TCPAcceptorConnection::TCPAcceptorConnection(socket::ISocketContext &engine,
                                             SessionBase &session,
                                             const SessionConfig::Connection &config) noexcept
    : m_engine(engine),
      m_session(session),
      m_config(config) {
    m_guard->connection = this;
}

std::shared_ptr<socket::ITCPSocket> TCPAcceptorConnection::currentSocket() const noexcept {
    std::lock_guard<std::mutex> lock(m_socketMutex);
    return m_socket;
}

std::shared_ptr<socket::ITCPSocket>
TCPAcceptorConnection::exchangeSocket(std::shared_ptr<socket::ITCPSocket> socket) noexcept {
    std::lock_guard<std::mutex> lock(m_socketMutex);
    m_socket.swap(socket);
    return socket;
}

FFStatus TCPAcceptorConnection::start() noexcept {
    setTransportState(TransportState::Idle);

    const auto mode = (m_config.useSSL ? socket::TCPMode::SSL : socket::TCPMode::Plain);
    m_server = m_engine.createTCPServer(mode);
    if (!m_server) [[unlikely]] {
        return FF_SOCKET_ERR(NOT_OPEN);
    }

    socket::TCPAcceptCallbacks callbacks{};
    callbacks.m_ctx = this;
    callbacks.onAccept = &TCPAcceptorConnection::onAccept;

    m_server->setCallbacks(callbacks);
    m_server->setOptions(buildSocketOptions(m_config));

    const std::string host = m_config.socketAcceptHost.empty()
        ? "0.0.0.0"
        : m_config.socketAcceptHost;

    const bool ok = m_server->listen(
        host,
        static_cast<uint16_t>(m_config.socketAcceptPort),
        mode
    );

    return ok ? FF_OK() : FF_SOCKET_ERR(LISTEN_FAILED);
}


FFStatus TCPAcceptorConnection::write(const char *data, std::size_t size) noexcept {
    const auto sock = currentSocket();
    if (!sock) [[unlikely]] {
        return FF_SOCKET_ERR(NOT_CONNECTED);
    }

    const auto written = sock->write(data, size);
    return written == size ? FF_OK() : FF_SOCKET_ERR(WRITE_FAILED);
}

FFStatus TCPAcceptorConnection::writeAsync(const char *data, std::size_t size) noexcept {
    const auto sock = currentSocket();
    if (!sock) [[unlikely]] {
        return FF_SOCKET_ERR(NOT_CONNECTED);
    }

    const bool ok = sock->writeAsync(data, size);

    return ok ? FF_OK() : FF_SOCKET_ERR(WRITE_FAILED);
}

void TCPAcceptorConnection::disconnect() noexcept {
    if (!transitionTransportState(TransportState::Connected, TransportState::Closing)) {
        return;
    }
    if (const auto sock = currentSocket()) {
        sock->closeAsync();
    }
}

void TCPAcceptorConnection::stopAccepting() noexcept {
    std::lock_guard<std::recursive_mutex> lock(m_guard->mutex);
    m_guard->accepting = false;
}

void TCPAcceptorConnection::close() noexcept {
    setTransportState(TransportState::Closing);

    if (const auto sock = currentSocket()) {
        sock->close();
    }

    if (m_server) {
        m_server->close();
        m_server = nullptr;
    }

    if (!currentSocket()) {
        setTransportState(TransportState::Idle);
    }
}

void TCPAcceptorConnection::detach() noexcept {
    {
        std::lock_guard<std::recursive_mutex> lock(m_guard->mutex);
        m_guard->connection = nullptr;
    }
    if (const auto sock = currentSocket()) {
        sock->setCallbacks(socket::SocketCallbacks{});
    }
    if (m_server) {
        socket::TCPAcceptCallbacks cb{};
        m_server->setCallbacks(cb);
    }
}

// Runs in the thread that accepts, which must not wait for the handlers of the previous socket:
// they may be waiting for the mutex held here.
void TCPAcceptorConnection::onAccept(void *ctx, std::shared_ptr<socket::ITCPSocket> socket) noexcept {
    auto *self = static_cast<TCPAcceptorConnection *>(ctx);
    if (!self || !socket) {
        return;
    }
    const auto guard = self->m_guard;
    std::lock_guard<std::recursive_mutex> lock(guard->mutex);
    if (guard->connection == nullptr || !guard->accepting) {
        return;
    }

    // From here on whatever comes from the previous socket is ignored, its closing included, so the
    // session hears of it now: the peer may reconnect before the end of the old connection is read.
    if (const auto previous = self->exchangeSocket(nullptr)) {
        self->setTransportState(TransportState::Idle);
        (void)self->m_session.onDisconnected();
        previous->closeAsync();
    }

    auto accepted = std::make_shared<Accepted>(Accepted{guard, socket.get()});

    socket::SocketCallbacks callbacks{};
    callbacks.m_ctx = accepted.get();
    callbacks.m_owner = std::move(accepted);
    callbacks.onConnected = &TCPAcceptorConnection::onConnected;
    callbacks.onRead = &TCPAcceptorConnection::onRead;
    callbacks.onClosed = &TCPAcceptorConnection::onClosed;

    socket->setCallbacks(callbacks);
    socket->setOptions(buildSocketOptions(self->m_config));

    self->setTransportState(TransportState::Connecting);
    (void)self->exchangeSocket(std::move(socket));
}

// Calls the function with the connection, unless it was detached or this is not its socket any more.
template<typename Function>
void TCPAcceptorConnection::withCurrent(void *ctx, Function &&function) noexcept {
    const auto *accepted = static_cast<const Accepted *>(ctx);
    if (!accepted) {
        return;
    }
    // Copies: closing the socket inside the function destroys the context.
    const auto guard = accepted->guard;
    const auto *socket = accepted->socket;

    std::lock_guard<std::recursive_mutex> lock(guard->mutex);
    auto *self = guard->connection;
    if (self && self->currentSocket().get() == socket) {
        function(*self);
    }
}

void TCPAcceptorConnection::onConnected(void *ctx) noexcept {
    withCurrent(ctx, [](TCPAcceptorConnection &self) {
        if (self.transitionTransportState(TransportState::Connecting, TransportState::Connected)) {
            (void)self.m_session.onConnected();
        }
    });
}

void TCPAcceptorConnection::onRead(void *ctx, socket::SocketReadView view) noexcept {
    withCurrent(ctx, [&](TCPAcceptorConnection &self) {
        if (self.transportState() == TransportState::Connected) {
            (void)self.m_session.onReceive(view.m_data, view.m_size);
        }
    });
}

void TCPAcceptorConnection::onClosed(void *ctx) noexcept {
    withCurrent(ctx, [](TCPAcceptorConnection &self) {
        self.setTransportState(TransportState::Idle);
        (void)self.exchangeSocket(nullptr);
        (void)self.m_session.onDisconnected();
    });
}

} // namespace falconfix
