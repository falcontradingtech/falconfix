// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <array>
#include <atomic>
#include <chrono>
#include <future>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include <boost/asio.hpp>

#include <falconfix/app/fix_application.h>
#include <falconfix/config/fix_config.h>
#include <falconfix/runtime/fix_runtime.h>
#include <falconfix/runtime/protocol_factory.h>
#include <falconfix/socket/boost/boost_socket_context.h>
#include <falconfix/store/memory_message_store.h>
#include <falconfix/utils/fast_buffer.h>

#include <falconfix/fix44/engine/session.h>
#include <falconfix/fix44/messages/Logon.h>
#include <falconfix/fix44/messages/Logout.h>
#include <falconfix/fix44/messages/SequenceReset.h>

#include <support/test_runtime_support.h>

namespace {

using boost::asio::ip::tcp;
using namespace std::chrono_literals;

class CountingApp final : public falconfix::FIXApplication {
public:
	std::atomic<int32_t> logons{0};
	std::atomic<int32_t> logouts{0};

	void onCreate(const falconfix::SessionID &) override {}
	void onLogon(const falconfix::SessionID &) override { ++logons; }
	void onLogout(const falconfix::SessionID &) override { ++logouts; }
	FFStatus toAdmin(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
	FFStatus fromAdmin(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
	FFStatus toApp(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
	FFStatus fromApp(falconfix::FIXMessageRef, const falconfix::SessionID &) noexcept override { return FF_OK(); }
};

const falconfix::SessionID kEngineSid("FIX.4.4", "ENGINE", "PEER");
const falconfix::SessionID kPeerSid("FIX.4.4", "PEER", "ENGINE");

template<typename Msg>
std::string encode(Msg &msg, int64_t seqNum) {
	FFStatus rc = falconfix::prepareOutbound<fix44::engine::Dialect>(msg, seqNum, kPeerSid);
	EXPECT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);
	falconfix::FastBuffer out;
	rc = msg.toString(out);
	EXPECT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);
	return std::string(out.data(), out.size());
}

std::string logon(int64_t seqNum) {
	fix44::messages::Logon msg;
	msg.setEncryptMethod(0);
	msg.setHeartBtInt(1);
	msg.setResetSeqNumFlag(true);
	return encode(msg, seqNum);
}

std::string logout(int64_t seqNum) {
	fix44::messages::Logout msg;
	return encode(msg, seqNum);
}

// A peer that says only what the test tells it to: it never answers a Logout nor a TestRequest.
class SilentPeer {
	boost::asio::io_context m_io;
	tcp::acceptor m_acceptor{m_io};
	tcp::socket m_socket{m_io};
	std::array<char, 4096> m_chunk{};
	std::string m_received;
	bool m_closed{false};

	void read() {
		m_socket.async_read_some(boost::asio::buffer(m_chunk), [this](boost::system::error_code ec, std::size_t size) {
			if (ec) {
				m_closed = true;
				return;
			}
			m_received.append(m_chunk.data(), size);
			read();
		});
	}

	template<typename Predicate>
	bool runUntil(Predicate done, std::chrono::milliseconds timeout) {
		const auto deadline = std::chrono::steady_clock::now() + timeout;
		m_io.restart();
		while (!done() && std::chrono::steady_clock::now() < deadline) {
			(void)m_io.run_one_until(deadline);
			if (m_io.stopped() && !done()) {
				m_io.restart();
				std::this_thread::sleep_for(1ms);
			}
		}
		return done();
	}

public:
	bool connect(int32_t port) {
		boost::system::error_code ec;
		m_socket.connect({boost::asio::ip::address_v4::loopback(), static_cast<uint16_t>(port)}, ec);
		if (ec) {
			return false;
		}
		read();
		return true;
	}

	int32_t listen() {
		m_acceptor = tcp::acceptor(m_io, {boost::asio::ip::address_v4::loopback(), 0});
		return m_acceptor.local_endpoint().port();
	}

	bool accept(std::chrono::milliseconds timeout) {
		bool accepted = false;
		boost::system::error_code ignored;
		m_socket.close(ignored);
		m_socket = tcp::socket(m_io);
		m_received.clear();
		m_closed = false;
		m_acceptor.async_accept(m_socket, [&](boost::system::error_code ec) { accepted = !ec; });
		if (!runUntil([&] { return accepted; }, timeout)) {
			m_acceptor.cancel(ignored);
			m_io.restart();
			(void)m_io.poll();
			return false;
		}
		read();
		return true;
	}

	void send(const std::string &raw) { boost::asio::write(m_socket, boost::asio::buffer(raw)); }

	bool receives(std::string_view text, std::chrono::milliseconds timeout) {
		return runUntil([&] { return m_received.find(text) != std::string::npos; }, timeout);
	}

	bool isDisconnected(std::chrono::milliseconds timeout) {
		return runUntil([&] { return m_closed; }, timeout);
	}
};

std::string config(std::string_view type, int32_t port, std::string_view extra) {
	const bool acceptor = type == "acceptor";
	std::ostringstream out;
	out << "[DEFAULT]\nConnectionType=" << type << "\n"
		<< (acceptor ? "SocketAcceptHost" : "SocketConnectHost") << "=127.0.0.1\n"
		<< (acceptor ? "SocketAcceptPort" : "SocketConnectPort") << "=" << port << "\n"
		<< "StoreType=memory\nLogType=none\nResetOnLogon=Y\n" << extra
		<< "[SESSION]\nBeginString=FIX.4.4\nSenderCompID=ENGINE\nTargetCompID=PEER\n";
	return out.str();
}

struct Engine {
	falconfix::socket::BoostSocketContext sockets;
	CountingApp app;
	std::unique_ptr<falconfix::FIXRuntime> runtime;

	explicit Engine(const std::string &text) {
		EXPECT_TRUE(sockets.start(2));
		runtime = std::make_unique<falconfix::FIXRuntime>(
			app, falconfix::SessionSettings::fromConfig(falconfix::FIXConfig::parse(text)), sockets);
		const FFStatus rc = runtime->start();
		EXPECT_TRUE(rc.ok()) << falconfix::errors::format_error(rc);
	}

	~Engine() {
		runtime->stop();
		sockets.stop();
	}

	bool logsOn(int32_t times) {
		return falconfix::test::waitUntil([&] { return app.logons.load() == times; }, 3s);
	}

	bool logsOut(int32_t times) {
		return falconfix::test::waitUntil([&] { return app.logouts.load() == times; }, 3s);
	}
};

class CapturingConnection final : public falconfix::IConnection {
public:
	std::vector<std::string> writes;
	int32_t disconnects{0};

	FFStatus start() noexcept override { return FF_OK(); }
	FFStatus write(const char *data, std::size_t size) noexcept override {
		writes.emplace_back(data, size);
		return FF_OK();
	}
	FFStatus writeAsync(const char *data, std::size_t size) noexcept override { return write(data, size); }
	void disconnect() noexcept override { ++disconnects; }
	void close() noexcept override {}
	void detach() noexcept override {}
	FFStatus onTimer() noexcept override { return FF_OK(); }
};

// A session waiting for a resend, where a Logout has to wait too.
struct WaitingForResend {
	CountingApp app;
	CapturingConnection connection;
	std::unique_ptr<falconfix::SessionBase> session;

	WaitingForResend() {
		falconfix::SessionConfig cfg;
		cfg.protocol.version = falconfix::ProtocolVersion::FIX44;
		cfg.sessionID = kEngineSid;
		session = falconfix::ProtocolFactory::createSession(app, cfg, std::make_unique<falconfix::NullMessageLog>(),
															std::make_unique<falconfix::MemoryMessageStore>());
		session->bindConnection(connection);
		EXPECT_TRUE(session->onConnected().ok());

		fix44::messages::Logon msg;
		msg.setEncryptMethod(0);
		msg.setHeartBtInt(30);
		receive(encode(msg, 3));
		EXPECT_EQ(connection.writes.size(), 2U); // the Logon and the ResendRequest
	}

	void receive(const std::string &raw) { (void)session->onReceive(raw.data(), raw.size()); }
};

} // namespace

TEST(FIXSessionTests, AcceptorDropsAnUnansweredLogoutAndKeepsListening) {
	const int32_t port = falconfix::test::findFreeLoopbackPort();
	Engine engine(config("acceptor", port, "HeartBtInt=30\nLogoutTimeout=1\n"));

	for (int32_t round = 1; round <= 2; ++round) {
		SilentPeer peer;
		ASSERT_TRUE(peer.connect(port)) << "round " << round;
		peer.send(logon(1));
		ASSERT_TRUE(engine.logsOn(round));

		ASSERT_TRUE(engine.runtime->sendLogout(kEngineSid, "bye").ok());
		ASSERT_TRUE(peer.receives("58=bye", 1s));
		EXPECT_FALSE(peer.isDisconnected(500ms));
		EXPECT_TRUE(peer.isDisconnected(4s));
		EXPECT_TRUE(engine.logsOut(round));
	}
}

TEST(FIXSessionTests, AcceptorDropsAPeerThatStaysConnectedAfterTheLogout) {
	const int32_t port = falconfix::test::findFreeLoopbackPort();
	Engine engine(config("acceptor", port, "HeartBtInt=30\nLogoutTimeout=1\n"));

	SilentPeer peer;
	ASSERT_TRUE(peer.connect(port));
	peer.send(logon(1));
	ASSERT_TRUE(engine.logsOn(1));
	peer.send(logout(2));
	ASSERT_TRUE(peer.receives("\x01" "35=5\x01", 1s));
	EXPECT_TRUE(peer.isDisconnected(4s));
	EXPECT_TRUE(engine.logsOut(1));
}

TEST(FIXSessionTests, LogoutTimeoutAppliesWithTheHeartbeatDisabled) {
	const int32_t port = falconfix::test::findFreeLoopbackPort();
	Engine engine(config("acceptor", port, "HeartBtInt=30\nDisableHeartbeat=Y\nLogoutTimeout=1\n"));

	SilentPeer peer;
	ASSERT_TRUE(peer.connect(port));
	peer.send(logon(1));
	ASSERT_TRUE(engine.logsOn(1));
	ASSERT_TRUE(engine.runtime->sendLogout(kEngineSid).ok());
	EXPECT_TRUE(peer.isDisconnected(4s));
	EXPECT_TRUE(engine.logsOut(1));
}

TEST(FIXSessionTests, InitiatorReconnectsAfterAnUnansweredLogout) {
	SilentPeer peer;
	Engine engine(config("initiator", peer.listen(), "HeartBtInt=30\nReconnectInterval=1\nLogoutTimeout=1\n"));

	for (int32_t round = 1; round <= 2; ++round) {
		ASSERT_TRUE(peer.accept(4s)) << "round " << round;
		peer.send(logon(1));
		ASSERT_TRUE(engine.logsOn(round));
		ASSERT_TRUE(engine.runtime->sendLogout(kEngineSid).ok());
		EXPECT_TRUE(peer.isDisconnected(4s));
		EXPECT_TRUE(engine.logsOut(round));
	}
}

TEST(FIXSessionTests, AcceptorKeepsListeningAfterATestRequestTimeout) {
	const int32_t port = falconfix::test::findFreeLoopbackPort();
	Engine engine(config("acceptor", port, "HeartBtInt=1\n"));

	for (int32_t round = 1; round <= 2; ++round) {
		SilentPeer peer;
		ASSERT_TRUE(peer.connect(port)) << "round " << round;
		peer.send(logon(1));
		ASSERT_TRUE(engine.logsOn(round));
		EXPECT_TRUE(peer.receives("\x01" "35=1\x01", 4s));
		EXPECT_TRUE(peer.isDisconnected(4s));
		EXPECT_TRUE(engine.logsOut(round));
	}
}

TEST(FIXSessionTests, AcceptorKeepsListeningAfterADuplicateLogon) {
	const int32_t port = falconfix::test::findFreeLoopbackPort();
	Engine engine(config("acceptor", port, "HeartBtInt=30\n"));

	for (int32_t round = 1; round <= 2; ++round) {
		SilentPeer peer;
		ASSERT_TRUE(peer.connect(port)) << "round " << round;
		peer.send(logon(1));
		ASSERT_TRUE(engine.logsOn(round));
		peer.send(logon(2));
		EXPECT_TRUE(peer.receives("58=duplicate logon", 1s));
		EXPECT_TRUE(peer.isDisconnected(2s));
		EXPECT_TRUE(engine.logsOut(round));
	}
}

TEST(FIXSessionTests, LogoutAskedDuringAResendLeavesAfterIt) {
	WaitingForResend waiting;
	ASSERT_TRUE(waiting.session->doLogout("end of day").ok());
	EXPECT_EQ(waiting.connection.writes.size(), 2U);

	fix44::messages::SequenceReset fill;
	fill.setGapFillFlag(true);
	fill.setNewSeqNo(4);
	waiting.receive(encode(fill, 1));

	ASSERT_EQ(waiting.connection.writes.size(), 3U);
	EXPECT_NE(waiting.connection.writes[2].find("\x01" "35=5\x01"), std::string::npos);
	EXPECT_NE(waiting.connection.writes[2].find("\x01" "58=end of day\x01"), std::string::npos);
}

TEST(FIXSessionTests, LogoutAskedDuringAResendIsReportedWhenTheConnectionEnds) {
	WaitingForResend waiting;
	ASSERT_TRUE(waiting.session->doLogout("end of day").ok());
	ASSERT_TRUE(waiting.session->onDisconnected().ok());
	EXPECT_EQ(waiting.app.logouts.load(), 1);
}

TEST(FIXSessionTests, AcceptorDropsAPeerThatDoesNotLogOn) {
	const int32_t port = falconfix::test::findFreeLoopbackPort();
	Engine engine(config("acceptor", port, "HeartBtInt=30\nLogonTimeout=1\n"));

	for (int32_t round = 1; round <= 2; ++round) {
		SilentPeer peer;
		ASSERT_TRUE(peer.connect(port)) << "round " << round;
		EXPECT_FALSE(peer.isDisconnected(500ms));
		EXPECT_TRUE(peer.isDisconnected(4s));
	}
	EXPECT_EQ(engine.app.logouts.load(), 0);
}

TEST(FIXSessionTests, InitiatorReconnectsAfterAnUnansweredLogon) {
	SilentPeer peer;
	Engine engine(config("initiator", peer.listen(), "HeartBtInt=30\nReconnectInterval=1\nLogonTimeout=1\n"));

	ASSERT_TRUE(peer.accept(4s));
	EXPECT_TRUE(peer.receives("\x01" "35=A\x01", 1s));
	EXPECT_TRUE(peer.isDisconnected(4s));
	ASSERT_TRUE(peer.accept(4s));
	peer.send(logon(1));
	EXPECT_TRUE(engine.logsOn(1));
	EXPECT_FALSE(peer.isDisconnected(2500ms));
}

TEST(FIXSessionTests, InitiatorReconnectsAfterAnUnansweredHandshake) {
	SilentPeer peer;
	Engine engine(config("initiator", peer.listen(), "HeartBtInt=30\nReconnectInterval=1\nLogonTimeout=1\nUseSSL=Y\nSSLVerifyPeer=N\n"));

	for (int32_t round = 1; round <= 2; ++round) {
		ASSERT_TRUE(peer.accept(4s)) << "round " << round;
		EXPECT_TRUE(peer.isDisconnected(4s));
	}
}

TEST(FIXSessionTests, StopWaitsForTheLogoutAnswerAndTakesNoNewConnection) {
	const int32_t port = falconfix::test::findFreeLoopbackPort();
	Engine engine(config("acceptor", port, "HeartBtInt=30\nLogoutTimeout=5\n"));

	SilentPeer peer;
	ASSERT_TRUE(peer.connect(port));
	peer.send(logon(1));
	ASSERT_TRUE(engine.logsOn(1));

	auto stopped = std::async(std::launch::async, [&] { engine.runtime->stop(); });
	ASSERT_TRUE(peer.receives("58=engine shutdown", 2s));
	SilentPeer late;
	if (late.connect(port)) {
		late.send(logon(1));
	}
	EXPECT_FALSE(peer.isDisconnected(500ms));
	EXPECT_EQ(stopped.wait_for(0s), std::future_status::timeout);

	peer.send(logout(2));
	EXPECT_EQ(stopped.wait_for(2s), std::future_status::ready);
	EXPECT_TRUE(peer.isDisconnected(1s));
	EXPECT_EQ(engine.app.logons.load(), 1);
	EXPECT_EQ(engine.app.logouts.load(), 1);
}

TEST(FIXSessionTests, StopGivesUpOnAnUnansweredLogout) {
	SilentPeer peer;
	Engine engine(config("initiator", peer.listen(), "HeartBtInt=30\nReconnectInterval=1\nLogoutTimeout=1\n"));
	ASSERT_TRUE(peer.accept(4s));
	peer.send(logon(1));
	ASSERT_TRUE(engine.logsOn(1));

	auto stopped = std::async(std::launch::async, [&] { engine.runtime->stop(); });
	EXPECT_TRUE(peer.isDisconnected(4s));
	EXPECT_EQ(stopped.wait_for(1s), std::future_status::ready);
	EXPECT_EQ(engine.app.logouts.load(), 1);
}
