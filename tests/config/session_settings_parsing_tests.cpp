// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>

#include <falconfix/config/fix_config.h>
#include <falconfix/session/session_settings.h>
#include <falconfix/session/session_types.h>
#include <support/test_runtime_support.h>

namespace {

falconfix::SessionConfig parseSingle(const std::string &ini) {
	const auto settings = falconfix::SessionSettings::fromConfig(falconfix::FIXConfig::parse(ini));
	EXPECT_EQ(settings.size(), 1U);
	return settings.sessions()[0];
}

std::string wrap(const std::string &defaultsBody, const std::string &sessionExtra = {}) {
	std::string ini =
		"[DEFAULT]\n"
		"ConnectionType=initiator\n"
		"SocketConnectHost=127.0.0.1\n"
		"SocketConnectPort=35001\n"
		"HeartBtInt=5\n";
	ini += defaultsBody;
	ini +=
		"\n[SESSION]\n"
		"BeginString=FIX.4.4\n"
		"SenderCompID=CLIENT\n"
		"TargetCompID=SERVER\n";
	ini += sessionExtra;
	return ini;
}

// The reason it is refused; empty when it is accepted.
std::string refusal(const std::string &ini) {
	try {
		(void)falconfix::SessionSettings::fromConfig(falconfix::FIXConfig::parse(ini));
		return {};
	}
	catch (const std::exception &error) {
		return error.what();
	}
}

} // namespace

TEST(SessionSettingsParsingTests, ParsesScreenLogTypeAndAllLogLevels) {
	const auto cfg = parseSingle(wrap(
		"LogType=screen\n"
		"LogLevel=trace\n"
		"LogFlushLevel=critical\n"
		"ScreenLogPattern=%v\n"
		"ScreenLogHumanReadableFIX=N\n"
		"StoreType=none\n"));

	EXPECT_EQ(cfg.logging.logType, falconfix::LogType::Screen);
	EXPECT_EQ(cfg.logging.level, falconfix::LogLevel::Trace);
	EXPECT_EQ(cfg.logging.flushLevel, falconfix::LogLevel::Critical);
	EXPECT_EQ(cfg.logging.screen.pattern, "%v");
	EXPECT_FALSE(cfg.logging.screen.humanReadableFIX);
}

TEST(SessionSettingsParsingTests, ParsesFileLogTypeWithRotation) {
	const auto cfg = parseSingle(wrap(
		"LogType=file\n"
		"LogLevel=debug\n"
		"FileLogPattern=%v\n"
		"FileLogPath=/tmp/logs\n"
		"FileLogRotationMaxSizeBytes=1024\n"
		"FileLogKeepFiles=7\n"
		"StoreType=none\n"));

	EXPECT_EQ(cfg.logging.logType, falconfix::LogType::File);
	EXPECT_EQ(cfg.logging.level, falconfix::LogLevel::Debug);
	EXPECT_EQ(cfg.logging.file.pattern, "%v");
	EXPECT_EQ(cfg.logging.file.path, "/tmp/logs");
	EXPECT_FALSE(cfg.logging.file.rotateDaily);
	EXPECT_EQ(cfg.logging.file.rotationMaxSizeBytes, 1024);
	EXPECT_EQ(cfg.logging.file.keepFiles, 7);
}

TEST(SessionSettingsParsingTests, ParsesTheDailyRotation) {
	const auto cfg = parseSingle(wrap("LogType=file\nFileLogRotateDaily=Y\nFileLogKeepFiles=7\n"));
	EXPECT_TRUE(cfg.logging.file.rotateDaily);
	EXPECT_EQ(cfg.logging.file.keepFiles, 7);
	EXPECT_TRUE(parseSingle(wrap("FileLogRotateDaily=Y\n")).logging.file.rotateDaily);
}

TEST(SessionSettingsParsingTests, RefusesARotationThatWouldNotWork) {
	for (const char *text : {"FileLogRotationMaxSizeBytes=1024\n", "FileLogRotationMaxSizeBytes=10MB\nFileLogKeepFiles=3\n",
							 "FileLogRotationMaxSizeBytes=1024\nFileLogKeepFiles=-1\n", "FileLogKeepFiles=10001\n",
							 "FileLogRotateDaily=Y\nFileLogRotationMaxSizeBytes=1024\nFileLogKeepFiles=3\n"}) {
		EXPECT_THROW((void)parseSingle(wrap(text)), std::runtime_error) << text;
	}
}

TEST(SessionSettingsParsingTests, ParsesWarnWarningAndErrorOffLevels) {
	EXPECT_EQ(parseSingle(wrap("LogLevel=warn\nStoreType=none\n")).logging.level,
			  falconfix::LogLevel::Warn);
	EXPECT_EQ(parseSingle(wrap("LogLevel=warning\nStoreType=none\n")).logging.level,
			  falconfix::LogLevel::Warn);
	EXPECT_EQ(parseSingle(wrap("LogLevel=error\nStoreType=none\n")).logging.level,
			  falconfix::LogLevel::Error);
	EXPECT_EQ(parseSingle(wrap("LogLevel=off\nStoreType=none\n")).logging.level,
			  falconfix::LogLevel::Off);
	EXPECT_EQ(parseSingle(wrap("LogLevel=info\nStoreType=none\n")).logging.level,
			  falconfix::LogLevel::Info);
}

TEST(SessionSettingsParsingTests, ParsesFileStoreTypeWithPath) {
	const auto cfg = parseSingle(wrap(
		"StoreType=file\n"
		"FileStorePath=/tmp/store\n"
		"LogType=none\n"));

	EXPECT_EQ(cfg.storage.storeType, falconfix::StoreType::File);
	EXPECT_EQ(cfg.storage.path, "/tmp/store");
}

TEST(SessionSettingsParsingTests, RefusesACompIDThatDoesNotFit) {
	const auto ini = [](std::size_t size) {
		return "[DEFAULT]\nConnectionType=initiator\nSocketConnectHost=127.0.0.1\nSocketConnectPort=35001\n\n"
			   "[SESSION]\nBeginString=FIX.4.4\nTargetCompID=SERVER\nSenderCompID=" + std::string(size, 'C') + "\n";
	};
	EXPECT_EQ(parseSingle(ini(36)).sessionID.senderCompID().size(), 36U);
	EXPECT_THROW((void)parseSingle(ini(37)), std::runtime_error);
}

TEST(SessionSettingsParsingTests, ParsesAcceptorConnection) {
	const auto ini = std::string{
		"[DEFAULT]\n"
		"ConnectionType=acceptor\n"
		"SocketAcceptHost=0.0.0.0\n"
		"SocketAcceptPort=5001\n"
		"HeartBtInt=5\n"
		"StoreType=memory\n"
		"LogType=none\n\n"
		"[SESSION]\n"
		"BeginString=FIX.4.4\n"
		"SenderCompID=SERVER\n"
		"TargetCompID=CLIENT\n"};

	const auto cfg = parseSingle(ini);
	EXPECT_EQ(cfg.connection.connectionType, falconfix::ConnectionType::Acceptor);
	EXPECT_EQ(cfg.connection.socketAcceptHost, "0.0.0.0");
	EXPECT_EQ(cfg.connection.socketAcceptPort, 5001);
	EXPECT_TRUE(cfg.connection.valid());
}

TEST(SessionSettingsParsingTests, ParsesSslCertAndKeyFilesAndTuningOptions) {
	const auto cfg = parseSingle(wrap(
		"UseSSL=Y\n"
		"SSLCertFile=/tmp/cert.pem\n"
		"SSLKeyFile=/tmp/key.pem\n"
		"SSLVerifyPeer=N\n"
		"SocketTcpNoDelay=N\n"
		"SocketSendBufferSize=4096\n"
		"SocketRecvBufferSize=8192\n"
		"SocketConnectTimeoutMs=2500\n"
		"SocketMaxWriteChunkSize=1234\n"
		"DisableHeartbeat=Y\n"
		"IgnoreTestRequest=Y\n"
		"ResetOnLogon=Y\n"
		"ResetOnLogout=Y\n"
		"ResetOnDisconnect=Y\n"
		"ValidateRequiredFields=N\n"
		"ValidateSendingTime=Y\n"
		"MaxLatencyMs=5000\n"
		"StoreType=none\n"));

	EXPECT_TRUE(cfg.connection.useSSL);
	EXPECT_EQ(cfg.connection.sslCertFile, "/tmp/cert.pem");
	EXPECT_EQ(cfg.connection.sslKeyFile, "/tmp/key.pem");
	EXPECT_FALSE(cfg.connection.sslVerifyPeer);
	EXPECT_FALSE(cfg.connection.tcpNoDelay);
	EXPECT_EQ(cfg.connection.socketSendBufferSize, 4096);
	EXPECT_EQ(cfg.connection.socketRecvBufferSize, 8192);
	EXPECT_EQ(cfg.connection.socketConnectTimeoutMs, 2500);
	EXPECT_EQ(cfg.connection.socketMaxWriteChunkSize, 1234U);
	EXPECT_TRUE(cfg.connection.disableHeartbeat);
	EXPECT_TRUE(cfg.connection.ignoreTestRequest);
	EXPECT_TRUE(cfg.connection.resetOnLogon);
	EXPECT_TRUE(cfg.connection.resetOnLogout);
	EXPECT_TRUE(cfg.connection.resetOnDisconnect);
	EXPECT_FALSE(cfg.connection.validateRequiredFields);
	EXPECT_TRUE(cfg.connection.validateSendingTime);
	EXPECT_EQ(cfg.connection.maxLatencyMs, 5000);
}

TEST(SessionSettingsParsingTests, ParsesWeekdaysMask) {
	const auto cfg = parseSingle(wrap(
		"Weekdays=Mon,Wed,Fri\n"
		"StoreType=none\n"));

	EXPECT_TRUE(cfg.schedule.useWeekdays);
	EXPECT_TRUE(cfg.schedule.enabled); // the days alone are a schedule, of the whole day
	const uint8_t expected = static_cast<uint8_t>((1u << 1) | (1u << 3) | (1u << 5));
	EXPECT_EQ(cfg.schedule.weekdaysMask, expected);
}

TEST(SessionSettingsParsingTests, ParsesWeeklyWindowFromStartDayEndDay) {
	const auto cfg = parseSingle(wrap(
		"StartDay=Monday\n"
		"EndDay=Friday\n"
		"StoreType=none\n"));

	EXPECT_TRUE(cfg.schedule.useWeeklyWindow);
	EXPECT_TRUE(cfg.schedule.enabled);
	EXPECT_EQ(cfg.schedule.startDay, 1);
	EXPECT_EQ(cfg.schedule.endDay, 5);
}

TEST(SessionSettingsParsingTests, RejectsStartDayWithoutEndDay) {
	EXPECT_THROW(
		(void)parseSingle(wrap("StartDay=Monday\nStoreType=none\n")),
		std::runtime_error);
}

TEST(SessionSettingsParsingTests, RejectsWeekdaysCombinedWithWeeklyWindow) {
	EXPECT_THROW(
		(void)parseSingle(wrap(
			"Weekdays=Mon,Fri\n"
			"StartDay=Monday\n"
			"EndDay=Friday\n"
			"StoreType=none\n")),
		std::runtime_error);
}

TEST(SessionSettingsParsingTests, RejectsInvalidWeekdayToken) {
	EXPECT_THROW(
		(void)parseSingle(wrap("Weekdays=Funday\nStoreType=none\n")),
		std::runtime_error);
}

TEST(SessionSettingsParsingTests, ParseProtocolVersionCoversAllVersions) {
	using PV = falconfix::ProtocolVersion;
	using SS = falconfix::SessionSettings;
	EXPECT_EQ(SS::parseProtocolVersion("FIX.4.0"), PV::FIX40);
	EXPECT_EQ(SS::parseProtocolVersion("FIX.4.1"), PV::FIX41);
	EXPECT_EQ(SS::parseProtocolVersion("FIX.4.2"), PV::FIX42);
	EXPECT_EQ(SS::parseProtocolVersion("FIX.4.3"), PV::FIX43);
	EXPECT_EQ(SS::parseProtocolVersion("FIX.4.4"), PV::FIX44);
	EXPECT_EQ(SS::parseProtocolVersion("FIXT.1.1"), PV::FIXT11);
	EXPECT_EQ(SS::parseProtocolVersion("BOGUS"), PV::Unknown);
	EXPECT_EQ(SS::parseProtocolVersion("FIX4.4"), PV::Unknown);
	EXPECT_EQ(SS::parseProtocolVersion("FIX.5.0SP2"), PV::Unknown);
}

TEST(SessionSettingsParsingTests, ProtocolVersionNameCoversAllVersions) {
	using PV = falconfix::ProtocolVersion;
	using SS = falconfix::SessionSettings;
	EXPECT_EQ(SS::protocolVersionName(PV::FIX40), "FIX.4.0");
	EXPECT_EQ(SS::protocolVersionName(PV::FIX41), "FIX.4.1");
	EXPECT_EQ(SS::protocolVersionName(PV::FIX42), "FIX.4.2");
	EXPECT_EQ(SS::protocolVersionName(PV::FIX43), "FIX.4.3");
	EXPECT_EQ(SS::protocolVersionName(PV::FIX44), "FIX.4.4");
	EXPECT_EQ(SS::protocolVersionName(PV::FIX50), "FIX.5.0");
	EXPECT_EQ(SS::protocolVersionName(PV::FIX50SP1), "FIX.5.0SP1");
	EXPECT_EQ(SS::protocolVersionName(PV::FIX50SP2), "FIX.5.0SP2");
	EXPECT_EQ(SS::protocolVersionName(PV::FIXT11), "FIXT.1.1");
	EXPECT_EQ(SS::protocolVersionName(PV::Unknown), "UNKNOWN");
}

TEST(SessionSettingsParsingTests, TrimsTimeZoneWhitespace) {
    const auto cfg = parseSingle(wrap(
        "TimeZone=  UTC  \n"
        "StoreType=none\n"));

    EXPECT_EQ(cfg.schedule.timeZone, "UTC");
}

TEST(SessionSettingsParsingTests, InitiatorConnectionWithEndpointsIsValid) {
    const auto cfg = parseSingle(wrap("StoreType=none\n"));
    EXPECT_EQ(cfg.connection.connectionType, falconfix::ConnectionType::Initiator);
    EXPECT_TRUE(cfg.connection.valid());
}

TEST(SessionSettingsConnectionTests, InitiatorWithInvalidEndpointIsNotValid) {
    falconfix::SessionConfig::Connection c;
    c.connectionType = falconfix::ConnectionType::Initiator;
    // A present-but-invalid endpoint (empty host) makes valid() short-circuit to
    // false inside the endpoint loop.
    c.socketConnectEndpoints.push_back({"", 35001});
    EXPECT_FALSE(c.valid());
}

TEST(SessionSettingsConnectionTests, InitiatorWithoutEndpointsFallsBackToHostPort) {
    falconfix::SessionConfig::Connection c;
    c.connectionType = falconfix::ConnectionType::Initiator;
    c.socketConnectEndpoints.clear();

    c.socketConnectHost = "127.0.0.1";
    c.socketConnectPort = 35001;
    EXPECT_TRUE(c.valid());

    c.socketConnectPort = 0;
    EXPECT_FALSE(c.valid());
}

TEST(SessionSettingsParsingTests, ReconnectIntervalMsAliasIsParsed) {
    const auto cfg = parseSingle(wrap(
        "ReconnectIntervalMs=1500\n"
        "LogoutTimeoutMs=2500\n"
        "StoreType=none\n"));

    EXPECT_EQ(cfg.connection.reconnectIntervalMs, 1500U);
    EXPECT_EQ(cfg.connection.logoutTimeoutMs, 2500U);
}

TEST(SessionSettingsParsingTests, LogonTimeoutIsReadInSecondsOrMilliseconds) {
    EXPECT_EQ(parseSingle(wrap("StoreType=none\n")).connection.logonTimeoutMs, 10000U);
    EXPECT_EQ(parseSingle(wrap("LogonTimeout=3\n")).connection.logonTimeoutMs, 3000U);
    EXPECT_EQ(parseSingle(wrap("LogonTimeoutMs=2500\n")).connection.logonTimeoutMs, 2500U);
}

TEST(SessionSettingsParsingTests, FromFileLoadsSettingsFromDisk) {
	const auto path = falconfix::test::uniqueTempPath("settings");

	{
		std::ofstream out(path);
		ASSERT_TRUE(out.is_open());
		out << "[DEFAULT]\n"
			   "ConnectionType=initiator\n"
			   "SocketConnectHost=127.0.0.1\n"
			   "SocketConnectPort=35001\n"
			   "HeartBtInt=5\n"
			   "StoreType=memory\n"
			   "LogType=none\n\n"
			   "[SESSION]\n"
			   "BeginString=FIX.4.4\n"
			   "SenderCompID=CLIENT\n"
			   "TargetCompID=SERVER\n";
	}

	const auto settings = falconfix::SessionSettings::fromFile(path.string());
	ASSERT_EQ(settings.size(), 1U);
	EXPECT_EQ(settings.sessions()[0].sessionID.senderCompID(), "CLIENT");
	EXPECT_EQ(settings.sessions()[0].storage.storeType, falconfix::StoreType::Memory);

	std::filesystem::remove(path);
}

TEST(SessionSettingsParsingTests, RefusesANameThatDoesNotExist) {
	EXPECT_EQ(refusal(wrap("HeartbeatInterval=5\n")),
			  "[SESSION] number 1, CLIENT to SERVER: there is no setting HeartbeatInterval");
	EXPECT_NE(refusal(wrap("resetonlogon=Y\n")).find("no setting resetonlogon: it is ResetOnLogon"), std::string::npos);
	for (const char *text : {"SocketConnectHostA=h\n", "SocketConnectHost0=h\n", "SocketAcceptPort1=5001\n",
							 "SocketConnectPort99999999999=1\n"}) {
		EXPECT_NE(refusal(wrap(text)).find("there is no setting"), std::string::npos) << text;
	}
}

TEST(SessionSettingsParsingTests, RefusesAValueThatCannotBeRead) {
	for (const char *text : {
			 "HeartBtInt=abc\n", "HeartBtInt=0\n", "HeartBtInt=30s\n", "HeartBtInt=\n", "ReconnectInterval=-1\n",
			 "LogonTimeout=0\n", "LogonTimeout=2147484\n", "LogoutTimeoutMs=1.5\n", "SocketConnectPort=65536\n",
			 "SocketConnectPort=0\n", "SocketMaxWriteChunkSize=0\n", "MaxLatencyMs=-1\n", "SocketSendBufferSize=1MB\n",
			 "DisableHeartbeat=maybe\n", "UseSSL=\n", "ConnectionType=client\n", "StoreType=disk\n", "LogType=console\n",
			 "LogLevel=verbose\n", "StartTime=9:00\n", "StartTime=09:60:00\n", "EndTime=24:00:01\n", "EndTime=09-00-00\n",
			 "EndTime=99:99:99\n", "Weekdays=\n", "Weekdays=Mon,\n", "TimeZone=Mars/Base\n"}) {
		EXPECT_FALSE(refusal(wrap(text)).empty()) << text;
		EXPECT_EQ(refusal(wrap(text)).find("there is no setting"), std::string::npos) << text;
	}
	EXPECT_EQ(refusal(wrap("StartTime=9:00\n")),
			  "[SESSION] number 1, CLIENT to SERVER: StartTime=9:00 is not a time, HH:MM:SS, up to 24:00:00");
	EXPECT_EQ(refusal(wrap("StoreType=disk\n")),
			  "[SESSION] number 1, CLIENT to SERVER: StoreType=disk is not one of: memory file none");
}

TEST(SessionSettingsParsingTests, AcceptsTheLimitsOfAValue) {
	for (const char *text : {"HeartBtInt=1\n", "ReconnectInterval=0\n", "LogonTimeout=2147483\n", "SocketConnectPort=65535\n",
							 "StartTime=00:00:00\nEndTime=24:00:00\n", "StoreType=FILE\n", "UseLocalTime=no\n",
							 "SocketConnectHost1=h\nSocketConnectPort1=1\n"}) {
		EXPECT_EQ(refusal(wrap(text)), "") << text;
	}
}

TEST(SessionSettingsParsingTests, RefusesASessionWithoutWhatItNeeds) {
	const std::string ids = "SenderCompID=A\nTargetCompID=B\n";
	const std::string session = "[SESSION]\nBeginString=FIX.4.4\n" + ids;
	const std::string client = "SocketConnectHost=h\nSocketConnectPort=1\n";
	const std::string server = "ConnectionType=acceptor\nSocketAcceptPort=1\n";

	EXPECT_EQ(refusal(session + client), "");
	EXPECT_EQ(refusal(session + server), "");
	EXPECT_EQ(refusal(session + client + "UseSSL=Y\nSSLCAFile=ca.pem\n"), "");
	EXPECT_EQ(refusal(session + client + "UseSSL=Y\nSSLVerifyPeer=N\n"), "");

	EXPECT_EQ(refusal(""), "there is no [SESSION]");
	for (const std::string &text : {
			 "[SESSION]\n" + ids + client, "[SESSION]\nBeginString=FIX4.4\n" + ids + client,
			 "[SESSION]\nBeginString=FIX.4.4\nSenderCompID=A\n" + client,
			 "[SESSION]\nBeginString=FIX.4.4\nSenderCompID=\nTargetCompID=B\n" + client,
			 session, session + "SocketConnectHost=h\n", session + "SocketConnectPort=1\n",
			 session + "ConnectionType=acceptor\n", session + server + "UseSSL=Y\n",
			 session + server + "UseSSL=Y\nSSLCertFile=c.pem\n", session + client + "UseSSL=Y\n"}) {
		EXPECT_NE(refusal(text), "") << text;
	}
	EXPECT_EQ(refusal(session + "\n[SESSION]\n" + client).substr(0, 36), "[SESSION] number 1, A to B: an initi");
}
