// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <falconfix/connection/tcp_initiator_connection.h>

#include <falconfix/utils/tick_clock.h>

namespace falconfix {

namespace {

socket::SocketOptions buildSocketOptions(const SessionConfig::Connection &config) noexcept {
    socket::SocketOptions options{};
    options.m_noDelay = config.tcpNoDelay;
    options.m_sendBufferSize = config.socketSendBufferSize;
    options.m_recvBufferSize = config.socketRecvBufferSize;
    options.m_connectTimeoutMs = config.socketConnectTimeoutMs > 0
        ? config.socketConnectTimeoutMs
        : static_cast<int32_t>(config.logonTimeoutMs);
    options.m_maxWriteChunkSize = config.socketMaxWriteChunkSize;
    options.m_tlsCertFile = config.sslCertFile;
    options.m_tlsKeyFile = config.sslKeyFile;
    options.m_tlsCaFile = config.sslCaFile;
    options.m_tlsServerName = config.sslServerName;
    options.m_tlsVerifyPeer = config.sslVerifyPeer;
    return options;
}

} // namespace

TCPInitiatorConnection::TCPInitiatorConnection(
    socket::ISocketContext &engine,
    SessionBase &session,
    const SessionConfig::Connection &config) noexcept
    : m_engine(engine),
      m_session(session),
      m_config(config) {
}

SessionConfig::Connection::Endpoint
TCPInitiatorConnection::currentEndpoint() const noexcept {
    if (!m_config.socketConnectEndpoints.empty()) {
        return m_config.socketConnectEndpoints[m_nextConnectIndex % m_config.socketConnectEndpoints.size()];
    }

    return {m_config.socketConnectHost, m_config.socketConnectPort};
}

void TCPInitiatorConnection::advanceToNextEndpoint() noexcept {
    if (m_config.socketConnectEndpoints.size() > 1) {
        m_nextConnectIndex = (m_nextConnectIndex + 1) % m_config.socketConnectEndpoints.size();
    }
}

void TCPInitiatorConnection::resetToPrimaryEndpoint() noexcept {
    m_nextConnectIndex = 0;
}

std::shared_ptr<socket::ITCPSocket> TCPInitiatorConnection::currentSocket() const noexcept {
    std::lock_guard<std::mutex> lock(m_socketMutex);
    return m_socket;
}

void TCPInitiatorConnection::releaseSocket() noexcept {
    std::shared_ptr<socket::ITCPSocket> old;
    {
        std::lock_guard<std::mutex> lock(m_socketMutex);
        old.swap(m_socket);
    }
    if (old) {
        socket::SocketCallbacks callbacks{};
        old->setCallbacks(callbacks);
    }
}

// The next attempt comes ReconnectInterval after this one failed or the connection ended. Called before the transport
// goes Idle: from then on the timer may start again.
void TCPInitiatorConnection::waitToReconnect() noexcept {
    m_nextAttemptMs = TickClock::getTickCount() + m_config.reconnectIntervalMs;
}

FFStatus TCPInitiatorConnection::start() noexcept {
    // Connected covers the window between the transport connecting and the session
    // leaving Disconnected; reconnecting there would orphan a live connection.
    const auto state = transportState();
    if (state == TransportState::Connecting || state == TransportState::Connected) {
        return FF_OK();
    }

    releaseSocket();

    setTransportState(TransportState::Connecting);

    const auto mode = (m_config.useSSL ? socket::TCPMode::SSL : socket::TCPMode::Plain);
    auto sock = m_engine.createTCPSocket(mode);
    if (!sock) [[unlikely]] {
        waitToReconnect();
        setTransportState(TransportState::Idle);
        return FF_SOCKET_ERR(NOT_OPEN);
    }

    socket::SocketCallbacks callbacks{};
    callbacks.m_ctx = this;
    callbacks.onConnected = &TCPInitiatorConnection::onConnected;
    callbacks.onRead = &TCPInitiatorConnection::onRead;
    callbacks.onClosed = &TCPInitiatorConnection::onClosed;
    callbacks.onError = &TCPInitiatorConnection::onError;

    sock->setCallbacks(callbacks);
    sock->setOptions(buildSocketOptions(m_config));
    {
        std::lock_guard<std::mutex> lock(m_socketMutex);
        m_socket = sock;
    }

    const auto endpoint = currentEndpoint();
    const bool ok = sock->connect(
        endpoint.host,
        static_cast<uint16_t>(endpoint.port)
    );

    if (!ok) {
        advanceToNextEndpoint();
        waitToReconnect();
        setTransportState(TransportState::Idle);
        return FF_SOCKET_ERR(CONNECT_FAILED);
    }

    return FF_OK();
}

FFStatus TCPInitiatorConnection::write(const char *data, std::size_t size) noexcept {
    const auto sock = currentSocket();
    if (!sock) [[unlikely]] {
        return FF_SOCKET_ERR(NOT_OPEN);
    }

    const auto written = sock->write(data, size);

    return written == size
        ? FF_OK()
        : FF_SOCKET_ERR(WRITE_FAILED);
}

FFStatus TCPInitiatorConnection::writeAsync(const char *data, std::size_t size) noexcept {
    const auto sock = currentSocket();
    if (!sock) [[unlikely]] {
        return FF_SOCKET_ERR(NOT_OPEN);
    }

    const bool ok = sock->writeAsync(data, size);

    return ok ? FF_OK() : FF_SOCKET_ERR(WRITE_FAILED);
}

void TCPInitiatorConnection::disconnect() noexcept {
    if (!transitionTransportState(TransportState::Connected, TransportState::Closing)) {
        return;
    }
    if (const auto sock = currentSocket()) {
        sock->closeAsync();
    }
}

void TCPInitiatorConnection::close() noexcept {
    setTransportState(TransportState::Closing);
    if (const auto sock = currentSocket()) {
        sock->close();
        return;
    }

    setTransportState(TransportState::Idle);
}

void TCPInitiatorConnection::detach() noexcept {
    {
        std::lock_guard<std::recursive_mutex> lock(m_callbackMutex);
        m_detached = true;
    }
    if (const auto sock = currentSocket()) {
        socket::SocketCallbacks cb{};
        sock->setCallbacks(cb);
    }
}

void TCPInitiatorConnection::onConnected(void *ctx) noexcept {
    auto *self = static_cast<TCPInitiatorConnection *>(ctx);
    if (!self) {
        return;
    }
    std::lock_guard<std::recursive_mutex> lock(self->m_callbackMutex);
    if (self->m_detached) {
        return;
    }
    if (self->transitionTransportState(TransportState::Connecting, TransportState::Connected)) {
        self->resetToPrimaryEndpoint();
        (void)self->m_session.onConnected();
    }
}

void TCPInitiatorConnection::onRead(void *ctx, socket::SocketReadView view) noexcept {
    auto *self = static_cast<TCPInitiatorConnection *>(ctx);
    if (self) {
        std::lock_guard<std::recursive_mutex> lock(self->m_callbackMutex);
        if (self->m_detached) {
            return;
        }
        if (self->transitionTransportState(TransportState::Connecting, TransportState::Connected)) {
            self->resetToPrimaryEndpoint();
            (void)self->m_session.onConnected();
        }

        if (self->transportState() != TransportState::Connected) {
            return;
        }

        (void)self->m_session.onReceive(view.m_data, view.m_size);
    }
}

void TCPInitiatorConnection::onClosed(void *ctx) noexcept {
    auto *self = static_cast<TCPInitiatorConnection *>(ctx);
    if (self) {
        std::lock_guard<std::recursive_mutex> lock(self->m_callbackMutex);
        if (self->m_detached) {
            return;
        }
        const auto state = self->transportState();
        // Release the socket before going Idle/Disconnected: otherwise the timer thread
        // may start a new socket that this handler would then orphan with live callbacks.
        self->releaseSocket();
        if (state == TransportState::Connecting) {
            self->advanceToNextEndpoint();
        }
        else {
            self->resetToPrimaryEndpoint();
        }
        self->waitToReconnect();
        self->setTransportState(TransportState::Idle);
        (void)self->m_session.onDisconnected();
    }
}

void TCPInitiatorConnection::onError(void *ctx,
                                     falconfix::errors::ErrorCode,
                                     std::string_view) noexcept {
    auto *self = static_cast<TCPInitiatorConnection *>(ctx);
    if (!self) {
        return;
    }
    std::lock_guard<std::recursive_mutex> lock(self->m_callbackMutex);
    if (self->m_detached) {
        return;
    }

    if (self->transportState() == TransportState::Connecting) {
        self->releaseSocket();
        self->advanceToNextEndpoint();
        self->waitToReconnect();
        self->setTransportState(TransportState::Idle);
    }
}

FFStatus TCPInitiatorConnection::onTimer() noexcept {
    if (!m_session.isDisconnected()) {
        return FF_OK();
    }

    if (!m_session.isWithinSchedule() || TickClock::getTickCount() < m_nextAttemptMs) {
        return FF_OK();
    }

    return start();
}

} // namespace falconfix
