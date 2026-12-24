// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <falconfix/socket/boost/boost_socket_context.h>
#include <falconfix/socket/boost/boost_tcp_socket_ssl.h>

#include <falconfix/utils/error_codes.h>
#include <support/test_runtime_support.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <filesystem>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace {

namespace sock = falconfix::socket;
namespace codes = falconfix::errors::code;
using falconfix::errors::ErrorCode;
using namespace std::chrono_literals;

// Unroutable address used to keep a connect attempt pending.
constexpr const char *BLACKHOLE_HOST = "10.255.255.1";

uint16_t freePort() { return static_cast<uint16_t>(falconfix::test::nextTestPort()); }

template <typename Pred>
bool waitUntil(Pred pred, std::chrono::milliseconds timeout = 5000ms) {
	const auto deadline = std::chrono::steady_clock::now() + timeout;
	while (std::chrono::steady_clock::now() < deadline) {
		if (pred())
			return true;
		std::this_thread::sleep_for(5ms);
	}
	return pred();
}

struct Events {
	mutable std::mutex mutex;
	bool connected{false};
	bool closed{false};
	std::string data;
	std::vector<ErrorCode> errors;
	sock::ITCPSocket *echoTarget{nullptr};

	bool isConnected() const {
		std::lock_guard<std::mutex> lock(mutex);
		return connected;
	}

	bool isClosed() const {
		std::lock_guard<std::mutex> lock(mutex);
		return closed;
	}

	std::size_t dataSize() const {
		std::lock_guard<std::mutex> lock(mutex);
		return data.size();
	}

	std::string dataCopy() const {
		std::lock_guard<std::mutex> lock(mutex);
		return data;
	}

	bool hasError(ErrorCode code) const {
		std::lock_guard<std::mutex> lock(mutex);
		return std::find(errors.begin(), errors.end(), code) != errors.end();
	}

	bool hasAnyError() const {
		std::lock_guard<std::mutex> lock(mutex);
		return !errors.empty();
	}
};

sock::SocketCallbacks makeCallbacks(Events &events) {
	sock::SocketCallbacks callbacks{};
	callbacks.m_ctx = &events;
	callbacks.onConnected = [](void *ctx) noexcept {
		auto &e = *static_cast<Events *>(ctx);
		std::lock_guard<std::mutex> lock(e.mutex);
		e.connected = true;
	};
	callbacks.onClosed = [](void *ctx) noexcept {
		auto &e = *static_cast<Events *>(ctx);
		std::lock_guard<std::mutex> lock(e.mutex);
		e.closed = true;
	};
	callbacks.onRead = [](void *ctx, sock::SocketReadView view) noexcept {
		auto &e = *static_cast<Events *>(ctx);
		sock::ITCPSocket *echo = nullptr;
		{
			std::lock_guard<std::mutex> lock(e.mutex);
			e.data.append(view.m_data, view.m_size);
			echo = e.echoTarget;
		}
		if (echo)
			(void)echo->write(view.m_data, view.m_size);
	};
	callbacks.onError = [](void *ctx, ErrorCode code, std::string_view) noexcept {
		auto &e = *static_cast<Events *>(ctx);
		std::lock_guard<std::mutex> lock(e.mutex);
		e.errors.push_back(code);
	};
	return callbacks;
}

struct AcceptState {
	mutable std::mutex mutex;
	std::vector<std::shared_ptr<sock::ITCPSocket>> accepted;
	std::vector<ErrorCode> errors;
	Events peer;
	bool echo{false};

	std::shared_ptr<sock::ITCPSocket> first() const {
		std::lock_guard<std::mutex> lock(mutex);
		return accepted.empty() ? nullptr : accepted.front();
	}

	bool hasError(ErrorCode code) const {
		std::lock_guard<std::mutex> lock(mutex);
		return std::find(errors.begin(), errors.end(), code) != errors.end();
	}
};

sock::TCPAcceptCallbacks makeAcceptCallbacks(AcceptState &state) {
	sock::TCPAcceptCallbacks callbacks{};
	callbacks.m_ctx = &state;
	callbacks.onAccept = [](void *ctx, std::shared_ptr<sock::ITCPSocket> socket) noexcept {
		auto &s = *static_cast<AcceptState *>(ctx);
		{
			std::lock_guard<std::mutex> lock(s.peer.mutex);
			s.peer.echoTarget = s.echo ? socket.get() : nullptr;
		}
		socket->setCallbacks(makeCallbacks(s.peer));
		std::lock_guard<std::mutex> lock(s.mutex);
		s.accepted.push_back(std::move(socket));
	};
	callbacks.onError = [](void *ctx, ErrorCode code, std::string_view) noexcept {
		auto &s = *static_cast<AcceptState *>(ctx);
		std::lock_guard<std::mutex> lock(s.mutex);
		s.errors.push_back(code);
	};
	return callbacks;
}

std::filesystem::path findRepoFile(std::string_view relativePath) {
	constexpr std::string_view ROOTS[] = {".", "..", "../..", "../../..", "../../../..", "../../../../.."};

	for (const auto root : ROOTS) {
		const auto path = std::filesystem::path(root) / std::string(relativePath);
		if (std::filesystem::exists(path))
			return std::filesystem::absolute(path);
	}

	return {};
}

std::string certFile() {
	auto path = findRepoFile("server.crt");
	if (path.empty())
		path = findRepoFile("tests/socket/certs/server.crt");
	return path.string();
}

std::string keyFile() {
	auto path = findRepoFile("server.key");
	if (path.empty())
		path = findRepoFile("tests/socket/certs/server.key");
	return path.string();
}

sock::SocketOptions serverSSLOptions() {
	sock::SocketOptions options{};
	options.m_tlsCertFile = certFile();
	options.m_tlsKeyFile = keyFile();
	options.m_sendBufferSize = 128 * 1024;
	options.m_recvBufferSize = 128 * 1024;
	return options;
}

sock::SocketOptions clientSSLOptions(bool verifyPeer, std::string serverName = {}) {
	sock::SocketOptions options{};
	options.m_connectTimeoutMs = 3000;
	options.m_tlsVerifyPeer = verifyPeer;
	options.m_tlsCaFile = verifyPeer ? certFile() : std::string{};
	options.m_tlsServerName = std::move(serverName);
	options.m_sendBufferSize = 128 * 1024;
	options.m_recvBufferSize = 128 * 1024;
	return options;
}

} // namespace

// ---------------------------------------------------------------------------
// BoostSocketContext
// ---------------------------------------------------------------------------

TEST(BoostSocketContextTests, FactoriesReturnNullBeforeStart) {
	sock::BoostSocketContext engine;
	EXPECT_EQ(engine.createTCPSocket(sock::TCPMode::Plain), nullptr);
	EXPECT_EQ(engine.createTCPSocket(sock::TCPMode::SSL), nullptr);
	EXPECT_EQ(engine.createTCPServer(sock::TCPMode::Plain), nullptr);
	EXPECT_EQ(engine.createTCPServer(sock::TCPMode::SSL), nullptr);
}

TEST(BoostSocketContextTests, StartIsIdempotentAndZeroThreadsIsAccepted) {
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(0));
	EXPECT_TRUE(engine.start(4));
	EXPECT_NE(engine.createTCPSocket(sock::TCPMode::Plain), nullptr);
	EXPECT_NE(engine.createTCPSocket(sock::TCPMode::SSL), nullptr);
	EXPECT_NE(engine.createTCPServer(sock::TCPMode::Plain), nullptr);
	EXPECT_NE(engine.createTCPServer(sock::TCPMode::SSL), nullptr);
	engine.stop();
	engine.stop();
	EXPECT_EQ(engine.createTCPSocket(sock::TCPMode::Plain), nullptr);
}

TEST(BoostSocketContextTests, UdpSocketIsNotSupported) {
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));
	EXPECT_EQ(engine.createUDPSocket(), nullptr);
}

TEST(BoostSocketContextTests, CanRestartAfterStop) {
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));
	engine.stop();
	ASSERT_TRUE(engine.start(1));
	EXPECT_NE(engine.createTCPSocket(sock::TCPMode::Plain), nullptr);
}

// ---------------------------------------------------------------------------
// Plain TCP socket / server
// ---------------------------------------------------------------------------

class BoostPlainSocketTests : public ::testing::TestWithParam<sock::TCPMode> {};

TEST_P(BoostPlainSocketTests, UnopenedSocketRejectsWritesAndHasNoPeer) {
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));

	auto socket = engine.createTCPSocket(GetParam());
	ASSERT_NE(socket, nullptr);

	static constexpr char DATA[] = "X";
	EXPECT_FALSE(socket->isOpen());
	EXPECT_EQ(socket->write(DATA, 1), 0u);
	EXPECT_EQ(socket->write(nullptr, 1), 0u);
	EXPECT_FALSE(socket->writeAsync(DATA, 1));
	EXPECT_FALSE(socket->writeAsync(nullptr, 0));
	EXPECT_EQ(socket->pendingWrites(), 0u);
	EXPECT_TRUE(socket->peerIP().empty());
	EXPECT_EQ(socket->peerPort(), 0);

	socket->close();
	EXPECT_FALSE(socket->isOpen());
}

TEST_P(BoostPlainSocketTests, ConnectFailsSynchronouslyOnInvalidInterface) {
	Events events;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));

	auto socket = engine.createTCPSocket(GetParam());
	ASSERT_NE(socket, nullptr);
	socket->setCallbacks(makeCallbacks(events));

	EXPECT_FALSE(socket->connect("127.0.0.1", freePort(), "not-an-ip"));
	EXPECT_TRUE(events.hasError(codes::socket::INVALID_INTERFACE));
	EXPECT_FALSE(socket->isOpen());
}

TEST_P(BoostPlainSocketTests, ConnectFailsSynchronouslyWhenInterfaceCannotBeBound) {
	Events events;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));

	auto socket = engine.createTCPSocket(GetParam());
	ASSERT_NE(socket, nullptr);
	socket->setCallbacks(makeCallbacks(events));

	// TEST-NET-3 address, never assigned to a local interface.
	EXPECT_FALSE(socket->connect("127.0.0.1", freePort(), "203.0.113.1"));
	EXPECT_TRUE(events.hasError(codes::socket::INTERFACE_BIND));
}

TEST_P(BoostPlainSocketTests, ResolvedHostWithInvalidInterfaceReportsError) {
	Events events;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));

	auto socket = engine.createTCPSocket(GetParam());
	ASSERT_NE(socket, nullptr);
	socket->setCallbacks(makeCallbacks(events));

	ASSERT_TRUE(socket->connect("localhost", freePort(), "not-an-ip"));
	EXPECT_TRUE(waitUntil([&] { return events.hasError(codes::socket::INVALID_INTERFACE); }));
	EXPECT_FALSE(socket->isOpen());
}

TEST_P(BoostPlainSocketTests, ResolvedHostWithUnbindableInterfaceReportsError) {
    Events events;
    sock::BoostSocketContext engine;
    ASSERT_TRUE(engine.start(1));

    auto socket = engine.createTCPSocket(GetParam());
    ASSERT_NE(socket, nullptr);
    socket->setCallbacks(makeCallbacks(events));

    ASSERT_TRUE(socket->connect("localhost", freePort(), "203.0.113.1"));
    EXPECT_TRUE(waitUntil([&] { return events.hasError(codes::socket::INTERFACE_BIND); }));
    EXPECT_FALSE(socket->isOpen());
}

TEST_P(BoostPlainSocketTests, HostnameConnectLargeAsyncWriteAndCloseWithQueuedWrites) {
    const bool ssl = GetParam() == sock::TCPMode::SSL;
    const uint16_t port = freePort();
    constexpr std::size_t PAYLOAD_SIZE = 1024 * 1024;

    AcceptState state;
    Events client;
    sock::BoostSocketContext engine;
    ASSERT_TRUE(engine.start(2));

    auto server = engine.createTCPServer(GetParam());
    ASSERT_NE(server, nullptr);
    if (ssl)
        server->setOptions(serverSSLOptions());
    server->setCallbacks(makeAcceptCallbacks(state));
    ASSERT_TRUE(server->listen("127.0.0.1", port, GetParam()));

    auto socket = engine.createTCPSocket(GetParam());
    ASSERT_NE(socket, nullptr);
    sock::SocketOptions options = ssl ? clientSSLOptions(false) : sock::SocketOptions{};
    options.m_connectTimeoutMs = 3000;
    options.m_sendBufferSize = 8 * 1024;
    socket->setOptions(options);
    socket->setCallbacks(makeCallbacks(client));
    ASSERT_TRUE(socket->connect("localhost", port));
    ASSERT_TRUE(waitUntil([&] { return client.isConnected(); }));

    static constexpr char DATA[] = "X";
    EXPECT_EQ(socket->write(nullptr, 1), 0u);
    EXPECT_EQ(socket->write(DATA, 0), 0u);
    EXPECT_FALSE(socket->writeAsync(nullptr, 1));
    EXPECT_FALSE(socket->writeAsync(DATA, 0));

    std::string payload(PAYLOAD_SIZE, '\0');
    for (std::size_t i = 0; i < payload.size(); ++i)
        payload[i] = static_cast<char>('a' + (i % 26));

    ASSERT_TRUE(socket->writeAsync(payload.data(), payload.size()));
    ASSERT_TRUE(waitUntil([&] { return state.peer.dataSize() >= PAYLOAD_SIZE; }, 10000ms));
    EXPECT_EQ(state.peer.dataCopy(), payload);

    // Queue several writes and close before they can drain.
    for (int i = 0; i < 8; ++i)
        (void)socket->writeAsync(payload.data(), payload.size());
    socket->close();
    EXPECT_FALSE(socket->isOpen());
    EXPECT_TRUE(client.isClosed());
    EXPECT_FALSE(socket->writeAsync(DATA, 1));

    server->close();
}

TEST_P(BoostPlainSocketTests, SecondServerOnTheSamePortIsRefusedUntilTheFirstCloses) {
	AcceptState firstState;
	AcceptState secondState;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));
	const uint16_t port = freePort();

	auto first = engine.createTCPServer(GetParam());
	auto second = engine.createTCPServer(GetParam());
	auto third = engine.createTCPServer(GetParam());
	for (auto *server : {first.get(), second.get(), third.get()}) {
		ASSERT_NE(server, nullptr);
		server->setOptions(serverSSLOptions());
	}
	first->setCallbacks(makeAcceptCallbacks(firstState));
	second->setCallbacks(makeAcceptCallbacks(secondState));
	third->setCallbacks(makeAcceptCallbacks(firstState));

	ASSERT_TRUE(first->listen("127.0.0.1", port, GetParam()));
	EXPECT_FALSE(second->listen("127.0.0.1", port, GetParam()));
	EXPECT_FALSE(second->isListening());
	EXPECT_TRUE(secondState.hasError(codes::socket::BIND_FAILED));
	EXPECT_TRUE(first->isListening());

	first->close();
	EXPECT_TRUE(third->listen("127.0.0.1", port, GetParam()));
	third->close();
}

TEST_P(BoostPlainSocketTests, UnresolvableHostReportsResolveFailed) {
	Events events;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));

	auto socket = engine.createTCPSocket(GetParam());
	ASSERT_NE(socket, nullptr);
	socket->setCallbacks(makeCallbacks(events));

	ASSERT_TRUE(socket->connect("falconfix-host-does-not-exist.invalid", freePort()));
	EXPECT_TRUE(waitUntil([&] { return events.hasError(codes::socket::RESOLVE_FAILED); }, 15000ms));
	EXPECT_FALSE(socket->isOpen());
}

TEST_P(BoostPlainSocketTests, ConnectToClosedPortReportsConnectFailed) {
	Events events;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));

	auto socket = engine.createTCPSocket(GetParam());
	ASSERT_NE(socket, nullptr);
	socket->setCallbacks(makeCallbacks(events));

	ASSERT_TRUE(socket->connect("127.0.0.1", freePort()));
	EXPECT_TRUE(waitUntil([&] { return events.hasError(codes::socket::CONNECT_FAILED); }, 10000ms));
	EXPECT_FALSE(socket->isOpen());
	EXPECT_FALSE(events.isConnected());
}

TEST_P(BoostPlainSocketTests, ConnectTimeoutFiresAndSecondConnectIsRejectedWhilePending) {
	Events events;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));

	auto socket = engine.createTCPSocket(GetParam());
	ASSERT_NE(socket, nullptr);
	sock::SocketOptions options{};
	options.m_connectTimeoutMs = 200;
	socket->setOptions(options);
	socket->setCallbacks(makeCallbacks(events));

	ASSERT_TRUE(socket->connect(BLACKHOLE_HOST, 9));
	EXPECT_FALSE(socket->connect(BLACKHOLE_HOST, 9));

	// Depending on the host routing table this is either a timeout or an immediate failure.
	EXPECT_TRUE(waitUntil([&] {
		return events.hasError(codes::socket::OPERATION_TIMEOUT) ||
			   events.hasError(codes::socket::CONNECT_FAILED);
	}));
	EXPECT_FALSE(socket->isOpen());
}

TEST_P(BoostPlainSocketTests, CloseWhileConnectingStopsTheAttempt) {
	Events events;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));

	auto socket = engine.createTCPSocket(GetParam());
	ASSERT_NE(socket, nullptr);
	socket->setCallbacks(makeCallbacks(events));

	ASSERT_TRUE(socket->connect(BLACKHOLE_HOST, 9));
	socket->close();
	EXPECT_FALSE(socket->isOpen());
	EXPECT_FALSE(events.isConnected());
	socket->close();
}

INSTANTIATE_TEST_SUITE_P(Modes,
						 BoostPlainSocketTests,
						 ::testing::Values(sock::TCPMode::Plain, sock::TCPMode::SSL),
						 [](const auto &info) {
							 return info.param == sock::TCPMode::SSL ? std::string("SSL")
																	 : std::string("Plain");
						 });

TEST(BoostTCPServerTests, ListenRejectsSSLMode) {
	AcceptState state;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));

	auto server = engine.createTCPServer(sock::TCPMode::Plain);
	ASSERT_NE(server, nullptr);
	server->setCallbacks(makeAcceptCallbacks(state));

	EXPECT_FALSE(server->listen("127.0.0.1", freePort(), sock::TCPMode::SSL));
	EXPECT_TRUE(state.hasError(codes::system::NOT_IMPLEMENTED));
	EXPECT_FALSE(server->isListening());
}

TEST(BoostTCPServerTests, ListenRejectsInvalidHost) {
	AcceptState state;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));

	auto server = engine.createTCPServer(sock::TCPMode::Plain);
	ASSERT_NE(server, nullptr);
	server->setCallbacks(makeAcceptCallbacks(state));

	EXPECT_FALSE(server->listen("not-an-ip", freePort(), sock::TCPMode::Plain));
	EXPECT_TRUE(state.hasError(codes::socket::BIND_FAILED));
	EXPECT_FALSE(server->isListening());
}

TEST(BoostTCPServerTests, EchoRoundTripReportsPeerAndClosesClientsOnServerClose) {
	const uint16_t PORT = freePort();

	AcceptState state;
	state.echo = true;
	Events client;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(2));

	sock::SocketOptions options{};
	options.m_sendBufferSize = 64 * 1024;
	options.m_recvBufferSize = 64 * 1024;
	options.m_connectTimeoutMs = 3000;

	auto server = engine.createTCPServer(sock::TCPMode::Plain);
	ASSERT_NE(server, nullptr);
	server->setOptions(options);
	server->setCallbacks(makeAcceptCallbacks(state));
	ASSERT_TRUE(server->listen("", PORT, sock::TCPMode::Plain));
	EXPECT_TRUE(server->isListening());

	auto socket = engine.createTCPSocket(sock::TCPMode::Plain);
	ASSERT_NE(socket, nullptr);
	socket->setOptions(options);
	socket->setCallbacks(makeCallbacks(client));
	ASSERT_TRUE(socket->connect("127.0.0.1", PORT));
	ASSERT_TRUE(waitUntil([&] { return client.isConnected(); }));

	EXPECT_TRUE(socket->isOpen());

	static constexpr char PING[] = "PING";
	EXPECT_TRUE(socket->writeAsync(PING, sizeof(PING) - 1));
	ASSERT_TRUE(waitUntil([&] { return client.dataSize() >= 4; }));
	EXPECT_EQ(client.dataCopy(), "PING");

	ASSERT_NE(state.first(), nullptr);
	EXPECT_EQ(state.first()->peerIP(), "127.0.0.1");
	EXPECT_NE(state.first()->peerPort(), 0);

	server->close();
	EXPECT_FALSE(server->isListening());
	EXPECT_TRUE(waitUntil([&] { return client.isClosed(); }));
	EXPECT_FALSE(socket->isOpen());

	server->close();
	socket->close();
}

// ---------------------------------------------------------------------------
// SSL server
// ---------------------------------------------------------------------------

TEST(BoostTCPServerSSLTests, ListenRejectsPlainMode) {
	AcceptState state;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));

	auto server = engine.createTCPServer(sock::TCPMode::SSL);
	ASSERT_NE(server, nullptr);
	server->setOptions(serverSSLOptions());
	server->setCallbacks(makeAcceptCallbacks(state));

	EXPECT_FALSE(server->listen("127.0.0.1", freePort(), sock::TCPMode::Plain));
	EXPECT_TRUE(state.hasError(codes::tls::OPERATION_NOT_SUPPORTED));
	EXPECT_FALSE(server->isListening());
}

TEST(BoostTCPServerSSLTests, ListenFailsWhenCertificateFileIsMissing) {
	AcceptState state;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));

	auto options = serverSSLOptions();
	options.m_tlsCertFile = "falconfix-missing-cert.crt";

	auto server = engine.createTCPServer(sock::TCPMode::SSL);
	ASSERT_NE(server, nullptr);
	server->setOptions(options);
	server->setCallbacks(makeAcceptCallbacks(state));

	EXPECT_FALSE(server->listen("127.0.0.1", freePort(), sock::TCPMode::SSL));
	EXPECT_TRUE(state.hasError(codes::tls::CERTIFICATE_ERROR));
}

TEST(BoostTCPServerSSLTests, ListenFailsWhenKeyFileIsMissing) {
	AcceptState state;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));

	auto options = serverSSLOptions();
	ASSERT_FALSE(options.m_tlsCertFile.empty());
	options.m_tlsKeyFile = "falconfix-missing-key.key";

	auto server = engine.createTCPServer(sock::TCPMode::SSL);
	ASSERT_NE(server, nullptr);
	server->setOptions(options);
	server->setCallbacks(makeAcceptCallbacks(state));

	EXPECT_FALSE(server->listen("127.0.0.1", freePort(), sock::TCPMode::SSL));
	EXPECT_TRUE(state.hasError(codes::tls::CERTIFICATE_ERROR));
}

TEST(BoostTCPServerSSLTests, ListenRejectsInvalidHost) {
	AcceptState state;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));

	auto server = engine.createTCPServer(sock::TCPMode::SSL);
	ASSERT_NE(server, nullptr);
	server->setOptions(serverSSLOptions());
	server->setCallbacks(makeAcceptCallbacks(state));

	EXPECT_FALSE(server->listen("not-an-ip", freePort(), sock::TCPMode::SSL));
	EXPECT_TRUE(state.hasError(codes::socket::BIND_FAILED));
}

TEST(BoostTCPServerSSLTests, ServerReportsHandshakeFailureForPlainClient) {
	const uint16_t PORT = freePort();

	AcceptState state;
	Events client;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(2));

	auto server = engine.createTCPServer(sock::TCPMode::SSL);
	ASSERT_NE(server, nullptr);
	server->setOptions(serverSSLOptions());
	server->setCallbacks(makeAcceptCallbacks(state));
	ASSERT_TRUE(server->listen("127.0.0.1", PORT, sock::TCPMode::SSL));

	auto socket = engine.createTCPSocket(sock::TCPMode::Plain);
	ASSERT_NE(socket, nullptr);
	socket->setCallbacks(makeCallbacks(client));
	ASSERT_TRUE(socket->connect("127.0.0.1", PORT));
	ASSERT_TRUE(waitUntil([&] { return client.isConnected(); }));

	static constexpr char GARBAGE[] = "GET / HTTP/1.1\r\nHost: localhost\r\n\r\n";
	EXPECT_EQ(socket->write(GARBAGE, sizeof(GARBAGE) - 1), sizeof(GARBAGE) - 1);

	EXPECT_TRUE(waitUntil([&] { return state.peer.hasError(codes::tls::HANDSHAKE_FAILED); }));
	ASSERT_NE(state.first(), nullptr);
	EXPECT_FALSE(state.first()->isOpen());

	socket->close();
	server->close();
}

// ---------------------------------------------------------------------------
// SSL client socket
// ---------------------------------------------------------------------------

TEST(BoostTCPSocketSSLTests, ConnectFailsWhenServerNameExceedsSNILimit) {
    Events events;
    sock::BoostSocketContext engine;
    ASSERT_TRUE(engine.start(1));

    auto socket = engine.createTCPSocket(sock::TCPMode::SSL);
    ASSERT_NE(socket, nullptr);
    socket->setOptions(clientSSLOptions(false, std::string(300, 'a')));
    socket->setCallbacks(makeCallbacks(events));

    EXPECT_FALSE(socket->connect("127.0.0.1", freePort()));
    EXPECT_TRUE(events.hasError(codes::tls::FAILURE));
    EXPECT_FALSE(socket->isOpen());
}

class BoostTCPSocketSSLAttachTests : public ::testing::Test {
protected:
    std::shared_ptr<boost::asio::io_context> m_io = std::make_shared<boost::asio::io_context>();

    void expectAttachFails(const sock::SocketOptions &options) {
        Events events;
        auto socket = std::make_shared<sock::BoostTCPSocketSSL>(
            m_io, boost::asio::ssl::stream_base::server);
        socket->setOptions(options);
        socket->setCallbacks(makeCallbacks(events));

        socket->attach(boost::asio::ip::tcp::socket(*m_io));
        EXPECT_TRUE(events.hasError(codes::tls::CERTIFICATE_ERROR));
        EXPECT_FALSE(socket->isOpen());
        EXPECT_FALSE(events.isConnected());
    }
};

TEST_F(BoostTCPSocketSSLAttachTests, FailsWithoutServerCredentials) {
    expectAttachFails(sock::SocketOptions{});
}

TEST_F(BoostTCPSocketSSLAttachTests, FailsWhenCertificateCannotBeLoaded) {
    auto options = serverSSLOptions();
    options.m_tlsCertFile = "falconfix-missing-cert.crt";
    expectAttachFails(options);
}

TEST_F(BoostTCPSocketSSLAttachTests, FailsWhenPrivateKeyCannotBeLoaded) {
    auto options = serverSSLOptions();
    ASSERT_FALSE(options.m_tlsCertFile.empty());
    options.m_tlsKeyFile = "falconfix-missing-key.key";
    expectAttachFails(options);
}

TEST(BoostTCPSocketSSLTests, ClientFailsHandshakeAgainstPlainServer) {
	const uint16_t PORT = freePort();

	AcceptState state;
	Events client;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(2));

	auto server = engine.createTCPServer(sock::TCPMode::Plain);
	ASSERT_NE(server, nullptr);
	server->setCallbacks(makeAcceptCallbacks(state));
	ASSERT_TRUE(server->listen("127.0.0.1", PORT, sock::TCPMode::Plain));

	auto socket = engine.createTCPSocket(sock::TCPMode::SSL);
	ASSERT_NE(socket, nullptr);
	socket->setOptions(clientSSLOptions(false));
	socket->setCallbacks(makeCallbacks(client));
	ASSERT_TRUE(socket->connect("127.0.0.1", PORT));

	// Wait for the ClientHello, then answer with non-TLS bytes.
	ASSERT_TRUE(waitUntil([&] { return state.peer.dataSize() > 0; }));
	auto peer = state.first();
	ASSERT_NE(peer, nullptr);
	static constexpr char GARBAGE[] = "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n";
	(void)peer->write(GARBAGE, sizeof(GARBAGE) - 1);

	EXPECT_TRUE(waitUntil([&] { return client.hasError(codes::tls::HANDSHAKE_FAILED); }));
	EXPECT_FALSE(socket->isOpen());
	EXPECT_FALSE(client.isConnected());

	socket->close();
	server->close();
}

TEST(BoostTCPSocketSSLTests, ClientRejectsCertificateWithMismatchedServerName) {
	const uint16_t PORT = freePort();

	AcceptState state;
	Events client;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(2));

	auto server = engine.createTCPServer(sock::TCPMode::SSL);
	ASSERT_NE(server, nullptr);
	server->setOptions(serverSSLOptions());
	server->setCallbacks(makeAcceptCallbacks(state));
	ASSERT_TRUE(server->listen("127.0.0.1", PORT, sock::TCPMode::SSL));

	auto socket = engine.createTCPSocket(sock::TCPMode::SSL);
	ASSERT_NE(socket, nullptr);
	socket->setOptions(clientSSLOptions(true, "wrong.falconfix.invalid"));
	socket->setCallbacks(makeCallbacks(client));
	ASSERT_TRUE(socket->connect("127.0.0.1", PORT));

	EXPECT_TRUE(waitUntil([&] { return client.hasError(codes::tls::HANDSHAKE_FAILED); }));
	EXPECT_FALSE(client.isConnected());
	EXPECT_FALSE(socket->isOpen());

	socket->close();
	server->close();
}

TEST(BoostTCPSocketSSLTests, ServerNameIsDerivedFromHostnameButNotFromIP) {
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(1));

	auto byIp = std::dynamic_pointer_cast<sock::BoostTCPSocketSSL>(
		engine.createTCPSocket(sock::TCPMode::SSL));
	ASSERT_NE(byIp, nullptr);
	byIp->setOptions(clientSSLOptions(false));
	ASSERT_TRUE(byIp->connect(BLACKHOLE_HOST, 9));
	EXPECT_TRUE(byIp->tlsServerName().empty());
	byIp->close();

	auto byName = std::dynamic_pointer_cast<sock::BoostTCPSocketSSL>(
		engine.createTCPSocket(sock::TCPMode::SSL));
	ASSERT_NE(byName, nullptr);
	byName->setOptions(clientSSLOptions(false));
	ASSERT_TRUE(byName->connect("localhost", freePort()));
	EXPECT_EQ(byName->tlsServerName(), "localhost");
	byName->close();
}

TEST(BoostTCPSocketSSLTests, VerifiedHandshakeViaResolvedHostnameAndEcho) {
	const uint16_t PORT = freePort();

	AcceptState state;
	state.echo = true;
	Events client;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(2));

	auto server = engine.createTCPServer(sock::TCPMode::SSL);
	ASSERT_NE(server, nullptr);
	server->setOptions(serverSSLOptions());
	server->setCallbacks(makeAcceptCallbacks(state));
	ASSERT_TRUE(server->listen("127.0.0.1", PORT, sock::TCPMode::SSL));

	auto socket = std::dynamic_pointer_cast<sock::BoostTCPSocketSSL>(
		engine.createTCPSocket(sock::TCPMode::SSL));
	ASSERT_NE(socket, nullptr);
	socket->setOptions(clientSSLOptions(true));
	socket->setCallbacks(makeCallbacks(client));
	ASSERT_TRUE(socket->connect("localhost", PORT));
	ASSERT_TRUE(waitUntil([&] { return client.isConnected(); }));

	EXPECT_TRUE(socket->isOpen());
	EXPECT_EQ(socket->tlsServerName(), "localhost");
	EXPECT_EQ(socket->peerPort(), PORT);
	EXPECT_FALSE(socket->peerIP().empty());

	auto peer = std::dynamic_pointer_cast<sock::BoostTCPSocketSSL>(state.first());
	ASSERT_NE(peer, nullptr);
	ASSERT_TRUE(waitUntil([&] { return state.peer.isConnected(); }));
	EXPECT_EQ(peer->tlsServerName(), "localhost");

	static constexpr char FIRST[] = "HELLO";
	static constexpr char SECOND[] = "WORLD";
	EXPECT_TRUE(socket->writeAsync(FIRST, sizeof(FIRST) - 1));
	EXPECT_TRUE(socket->writeAsync(SECOND, sizeof(SECOND) - 1));

	ASSERT_TRUE(waitUntil([&] { return client.dataSize() >= 10; }));
	EXPECT_EQ(client.dataCopy(), "HELLOWORLD");

	socket->close();
	EXPECT_FALSE(socket->isOpen());
	EXPECT_TRUE(client.isClosed());
	EXPECT_TRUE(waitUntil([&] { return state.peer.isClosed(); }));

	server->close();
}

TEST(BoostTCPSocketSSLTests, LargeWriteIsDeliveredIntact) {
	const uint16_t PORT = freePort();
	constexpr std::size_t PAYLOAD_SIZE = 512 * 1024;

	AcceptState state;
	Events client;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(2));

	auto server = engine.createTCPServer(sock::TCPMode::SSL);
	ASSERT_NE(server, nullptr);
	server->setOptions(serverSSLOptions());
	server->setCallbacks(makeAcceptCallbacks(state));
	ASSERT_TRUE(server->listen("127.0.0.1", PORT, sock::TCPMode::SSL));

	auto socket = engine.createTCPSocket(sock::TCPMode::SSL);
	ASSERT_NE(socket, nullptr);
	socket->setOptions(clientSSLOptions(false));
	socket->setCallbacks(makeCallbacks(client));
	ASSERT_TRUE(socket->connect("127.0.0.1", PORT));
	ASSERT_TRUE(waitUntil([&] { return client.isConnected(); }));

	std::string payload(PAYLOAD_SIZE, '\0');
	for (std::size_t i = 0; i < payload.size(); ++i)
		payload[i] = static_cast<char>('A' + (i % 26));

	const std::size_t half = PAYLOAD_SIZE / 2;
	EXPECT_EQ(socket->write(payload.data(), half), half);
	EXPECT_TRUE(socket->writeAsync(payload.data() + half, PAYLOAD_SIZE - half));

	ASSERT_TRUE(waitUntil([&] { return state.peer.dataSize() >= PAYLOAD_SIZE; }, 10000ms));
	EXPECT_EQ(state.peer.dataCopy(), payload);
	EXPECT_TRUE(waitUntil([&] { return socket->pendingWrites() == 0; }));

	socket->close();
	server->close();
}

TEST(BoostTCPSocketSSLTests, ClientDetectsServerSideClose) {
	const uint16_t PORT = freePort();

	AcceptState state;
	Events client;
	sock::BoostSocketContext engine;
	ASSERT_TRUE(engine.start(2));

	auto server = engine.createTCPServer(sock::TCPMode::SSL);
	ASSERT_NE(server, nullptr);
	server->setOptions(serverSSLOptions());
	server->setCallbacks(makeAcceptCallbacks(state));
	ASSERT_TRUE(server->listen("127.0.0.1", PORT, sock::TCPMode::SSL));

	auto socket = engine.createTCPSocket(sock::TCPMode::SSL);
	ASSERT_NE(socket, nullptr);
	socket->setOptions(clientSSLOptions(false));
	socket->setCallbacks(makeCallbacks(client));
	ASSERT_TRUE(socket->connect("127.0.0.1", PORT));
	ASSERT_TRUE(waitUntil([&] { return client.isConnected(); }));
	ASSERT_TRUE(waitUntil([&] { return state.peer.isConnected(); }));

	server->close();
	EXPECT_TRUE(waitUntil([&] { return client.isClosed(); }));
	EXPECT_FALSE(socket->isOpen());

	static constexpr char DATA[] = "X";
	EXPECT_EQ(socket->write(DATA, 1), 0u);
	EXPECT_FALSE(socket->writeAsync(DATA, 1));

	socket->close();
}

// ---------------------------------------------------------------------------
// Write failures when the peer goes away mid-transfer
// ---------------------------------------------------------------------------

class BoostPeerGoneWriteTests : public ::testing::TestWithParam<sock::TCPMode> {
protected:
	static constexpr std::size_t BIG_PAYLOAD = 64u * 1024u * 1024u;

	AcceptState state;
	Events client;
	sock::BoostSocketContext engine;
	std::shared_ptr<sock::ITCPServer> server;
	std::shared_ptr<sock::ITCPSocket> socket;

	void connectPair() {
		const uint16_t port = freePort();
		const bool ssl = GetParam() == sock::TCPMode::SSL;
		ASSERT_TRUE(engine.start(2));

		server = engine.createTCPServer(GetParam());
		ASSERT_NE(server, nullptr);
		if (ssl)
			server->setOptions(serverSSLOptions());
		server->setCallbacks(makeAcceptCallbacks(state));
		ASSERT_TRUE(server->listen("127.0.0.1", port, GetParam()));

		socket = engine.createTCPSocket(GetParam());
		ASSERT_NE(socket, nullptr);
		socket->setOptions(ssl ? clientSSLOptions(false) : sock::SocketOptions{});
		socket->setCallbacks(makeCallbacks(client));
		ASSERT_TRUE(socket->connect("127.0.0.1", port));
		ASSERT_TRUE(waitUntil([&] { return client.isConnected(); }));
		ASSERT_TRUE(waitUntil([&] { return state.first() != nullptr; }));
	}
};

TEST_P(BoostPeerGoneWriteTests, AsyncWriteToVanishedPeerClosesSocket) {
	ASSERT_NO_FATAL_FAILURE(connectPair());

	auto peer = state.first();
	std::string big(BIG_PAYLOAD, 'x');
	ASSERT_TRUE(socket->writeAsync(big.data(), big.size()));

	ASSERT_TRUE(waitUntil([&] { return state.peer.dataSize() > 0; }));
	peer->close();

	EXPECT_TRUE(waitUntil([&] { return client.isClosed(); }, 20000ms));
	EXPECT_FALSE(socket->isOpen());

	socket->close();
	server->close();
}

// The write runs inside the read callback: nothing else can close the socket before it fails.
TEST_P(BoostPeerGoneWriteTests, WriteToVanishedPeerReportsTheFailure) {
	ASSERT_NO_FATAL_FAILURE(connectPair());

	struct Writer {
		sock::ITCPSocket *socket;
		std::string big;
		std::atomic<bool> failed{false};
		std::atomic<std::size_t> sent{0};
		std::atomic<bool> returned{false};
	} writer{socket.get(), std::string(BIG_PAYLOAD, 'x')};

	sock::SocketCallbacks callbacks = makeCallbacks(client);
	callbacks.m_ctx = &writer;
	callbacks.onConnected = [](void *) noexcept {};
	callbacks.onClosed = [](void *) noexcept {};
	callbacks.onRead = [](void *ctx, sock::SocketReadView) noexcept {
		auto &w = *static_cast<Writer *>(ctx);
		std::size_t sent = w.big.size();
		while (sent == w.big.size()) { // until the peer is gone
			sent = w.socket->write(w.big.data(), w.big.size());
		}
		w.sent = sent;
		w.returned = true;
	};
	callbacks.onError = [](void *ctx, ErrorCode code, std::string_view) noexcept {
		if (code == codes::socket::WRITE_FAILED)
			static_cast<Writer *>(ctx)->failed = true;
	};
	socket->setCallbacks(callbacks);

	auto peer = state.first();
	ASSERT_EQ(peer->write("PING", 4), 4u);
	ASSERT_TRUE(waitUntil([&] { return state.peer.dataSize() > 0; }));
	peer->close();

	EXPECT_TRUE(waitUntil([&] { return writer.returned.load(); }, 20000ms));
	EXPECT_TRUE(writer.failed);
	EXPECT_LT(writer.sent, BIG_PAYLOAD);

	socket->close();
	server->close();
}

TEST_P(BoostPeerGoneWriteTests, CloseAsyncClosesWithoutWaiting) {
	ASSERT_NO_FATAL_FAILURE(connectPair());

	socket->closeAsync();
	EXPECT_FALSE(socket->isOpen());
	socket->closeAsync(); // already closing
	EXPECT_TRUE(waitUntil([&] { return client.isClosed(); }));
	EXPECT_TRUE(waitUntil([&] { return state.peer.isClosed(); }));

	server->close();
}

TEST_P(BoostPeerGoneWriteTests, CallbacksChangedWhileOpenTakeTheNextEvents) {
	ASSERT_NO_FATAL_FAILURE(connectPair());

	Events second;
	socket->setCallbacks(makeCallbacks(second));

	static constexpr char PING[] = "PING";
	ASSERT_EQ(state.first()->write(PING, 4), 4u);
	EXPECT_TRUE(waitUntil([&] { return second.dataSize() == 4; }));
	EXPECT_EQ(client.dataSize(), 0u);

	socket->close();
	EXPECT_TRUE(second.isClosed());
	EXPECT_FALSE(client.isClosed());
	server->close();
}

INSTANTIATE_TEST_SUITE_P(Modes,
	BoostPeerGoneWriteTests,
	::testing::Values(sock::TCPMode::Plain, sock::TCPMode::SSL));
