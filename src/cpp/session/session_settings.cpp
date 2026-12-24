// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <falconfix/session/session_settings.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <charconv>
#include <iterator>
#include <stdexcept>

namespace falconfix {

namespace {

// Every setting there is. A name that is not here is an error, and so a new one has to be added.
constexpr std::string_view setting_names[] = {
    "BeginString", "SenderCompID", "TargetCompID", "ConnectionType",
    "SocketConnectHost", "SocketConnectPort", "SocketAcceptHost", "SocketAcceptPort",
    "HeartBtInt", "ReconnectInterval", "ReconnectIntervalMs", "LogonTimeout", "LogonTimeoutMs", "LogoutTimeout",
    "LogoutTimeoutMs", "DisableHeartbeat", "IgnoreTestRequest", "EnableResendRequest",
    "ResetOnLogon", "ResetOnLogout", "ResetOnDisconnect", "ResetSeqNumsDaily",
    "SocketTcpNoDelay", "SocketSendBufferSize", "SocketRecvBufferSize", "SocketConnectTimeoutMs",
    "SocketMaxWriteChunkSize",
    "UseSSL", "SocketUseSSL", "SSLCertFile", "SSLKeyFile", "SSLCAFile", "SSLCaFile", "SSLServerName", "SSLVerifyPeer",
    "ValidateRequiredFields", "ValidateSendingTime", "MaxLatencyMs", "MillisecondsInTimeStamp",
    "StoreType", "FileStorePath", "PersistMessages",
    "LogType", "LogLevel", "LogFlushLevel", "ScreenLogPattern", "ScreenLogHumanReadableFIX", "FileLogPattern",
    "FileLogPath", "FileLogRotateDaily", "FileLogRotationMaxSizeBytes", "FileLogKeepFiles",
    "NonStopSession", "UseLocalTime", "TimeZone", "StartDay", "EndDay", "Weekdays", "StartTime", "EndTime"};

[[noreturn]] void refuse(std::string_view key, std::string_view value, const std::string &expected) {
    throw std::runtime_error(std::string(key) + "=" + std::string(value) + " is not " + expected);
}

const std::string *find(const SessionConfig::Params &p, std::string_view key) noexcept {
    const auto it = p.find(key);
    return it == p.end() ? nullptr : &it->second;
}

std::string getOr(const SessionConfig::Params &p, std::string_view key, const std::string &fallback = {}) {
    const std::string *text = find(p, key);
    return text ? *text : fallback;
}

int64_t getNumberOr(const SessionConfig::Params &p, std::string_view key, int64_t min, int64_t max, int64_t fallback) {
    const std::string *text = find(p, key);
    if (!text) {
        return fallback;
    }

    int64_t number = 0;
    const char *end = text->data() + text->size();
    const auto rc = std::from_chars(text->data(), end, number);
    if (rc.ec != std::errc{} || rc.ptr != end || number < min || number > max) {
        refuse(key, *text, "a number from " + std::to_string(min) + " to " + std::to_string(max));
    }
    return number;
}

int32_t getIntOr(const SessionConfig::Params &p, std::string_view key, int32_t min, int32_t fallback) {
    return static_cast<int32_t>(getNumberOr(p, key, min, INT32_MAX, fallback));
}

int32_t getPort(const SessionConfig::Params &p, std::string_view key) {
    return static_cast<int32_t>(getNumberOr(p, key, 1, UINT16_MAX, 0));
}

// A time in seconds, in the setting <key>, or in milliseconds, in <key>Ms.
uint64_t getMillisecondsOr(const SessionConfig::Params &p, std::string_view key, int32_t min, int32_t fallbackMs) {
    const int64_t milliseconds = getIntOr(p, std::string(key) + "Ms", min, fallbackMs);
    const int64_t seconds = getNumberOr(p, key, min, INT32_MAX / 1000, 0);
    return static_cast<uint64_t>(find(p, key) ? seconds * 1000 : milliseconds);
}

bool iequals(std::string_view a, std::string_view b) noexcept {
    return std::equal(a.begin(), a.end(), b.begin(), b.end(), [](unsigned char x, unsigned char y) {
        return std::toupper(x) == std::toupper(y);
    });
}

bool getBoolOr(const SessionConfig::Params &p, std::string_view key, bool fallback) {
    const std::string *text = find(p, key);
    if (!text) {
        return fallback;
    }

    if (iequals(*text, "Y") || iequals(*text, "YES") || iequals(*text, "TRUE") || *text == "1") {
        return true;
    }
    if (iequals(*text, "N") || iequals(*text, "NO") || iequals(*text, "FALSE") || *text == "0") {
        return false;
    }
    refuse(key, *text, "Y or N");
}

template<typename T>
struct Word {
    std::string_view text;
    T value;
};

// One of a few words, in any case.
template<typename T, std::size_t N>
T getWordOr(const SessionConfig::Params &p, std::string_view key, const Word<T> (&words)[N], T fallback) {
    const std::string *text = find(p, key);
    if (!text) {
        return fallback;
    }

    std::string expected = "one of:";
    for (const auto &word : words) {
        if (iequals(*text, word.text)) {
            return word.value;
        }
        expected.append(" ").append(word.text);
    }
    refuse(key, *text, expected);
}

constexpr Word<ConnectionType> connection_types[] = {
    {"initiator", ConnectionType::Initiator}, {"acceptor", ConnectionType::Acceptor}};

constexpr Word<StoreType> store_types[] = {
    {"memory", StoreType::Memory}, {"file", StoreType::File}, {"none", StoreType::None}};

constexpr Word<LogType> log_types[] = {{"screen", LogType::Screen}, {"file", LogType::File}, {"none", LogType::None}};

constexpr Word<LogLevel> log_levels[] = {
    {"trace", LogLevel::Trace}, {"debug", LogLevel::Debug}, {"info", LogLevel::Info}, {"warn", LogLevel::Warn},
    {"warning", LogLevel::Warn}, {"error", LogLevel::Error}, {"critical", LogLevel::Critical}, {"off", LogLevel::Off}};

// HH:MM:SS, in seconds since midnight.
int64_t getTimeOr(const SessionConfig::Params &p, std::string_view key, int64_t fallback) {
    const std::string *text = find(p, key);
    if (!text) {
        return fallback;
    }

    bool valid = text->size() == 8;
    for (std::size_t i = 0; valid && i < text->size(); ++i) {
        const char c = (*text)[i];
        valid = i % 3 == 2 ? c == ':' : c >= '0' && c <= '9';
    }
    if (valid) {
        const auto part = [text](std::size_t at) { return ((*text)[at] - '0') * 10 + ((*text)[at + 1] - '0'); };
        const int64_t seconds = part(0) * 3600 + part(3) * 60 + part(6);
        if (part(3) < 60 && part(6) < 60 && seconds <= 86400) {
            return seconds;
        }
    }
    refuse(key, *text, "a time, HH:MM:SS, up to 24:00:00");
}

int parseWeekdayToken(std::string_view token) {
    std::string lowered;
    lowered.reserve(token.size());
    for (const unsigned char ch : token) {
        if (!std::isspace(ch)) {
            lowered.push_back(static_cast<char>(std::tolower(ch)));
        }
    }

    if (lowered == "su" || lowered == "sun" || lowered == "sunday") return 0;
    if (lowered == "mo" || lowered == "mon" || lowered == "monday") return 1;
    if (lowered == "tu" || lowered == "tue" || lowered == "tues" || lowered == "tuesday") return 2;
    if (lowered == "we" || lowered == "wed" || lowered == "wednesday") return 3;
    if (lowered == "th" || lowered == "thu" || lowered == "thur" || lowered == "thurs" || lowered == "thursday") return 4;
    if (lowered == "fr" || lowered == "fri" || lowered == "friday") return 5;
    if (lowered == "sa" || lowered == "sat" || lowered == "saturday") return 6;

    throw std::runtime_error("\"" + std::string(token) + "\" is not a day of the week");
}

std::string trimAscii(std::string_view text) {
    std::size_t begin = 0;
    while (begin < text.size() && std::isspace(static_cast<unsigned char>(text[begin]))) {
        ++begin;
    }

    std::size_t end = text.size();
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }

    return std::string(text.substr(begin, end - begin));
}

uint8_t parseWeekdaysMask(std::string_view weekdays) {
    uint8_t mask = 0;
    std::size_t start = 0;

    while (start <= weekdays.size()) {
        const std::size_t comma = weekdays.find(',', start);
        const auto token = weekdays.substr(
            start,
            comma == std::string_view::npos ? std::string_view::npos : comma - start
        );

        const int weekday = parseWeekdayToken(token);
        mask = static_cast<uint8_t>(mask | (1u << weekday));

        if (comma == std::string_view::npos) {
            break;
        }
        start = comma + 1;
    }

    return mask;
}

std::vector<SessionConfig::Connection::Endpoint>
parseSocketConnectEndpoints(const SessionConfig::Params &parameters) {
    using Endpoint = SessionConfig::Connection::Endpoint;

    std::vector<int32_t> alternateIndices;
    for (const auto &[key, _] : parameters) {
        constexpr std::array<std::string_view, 2> prefixes{
            "SocketConnectHost",
            "SocketConnectPort"
        };

        for (const auto prefix : prefixes) {
            if (key.size() <= prefix.size() || key.compare(0, prefix.size(), prefix) != 0) {
                continue;
            }

            const std::string_view suffix(key.data() + prefix.size(), key.size() - prefix.size());
            int32_t index = 0;
            const auto *begin = suffix.data();
            const auto *end = begin + suffix.size();
            const auto rc = std::from_chars(begin, end, index);
            if (rc.ec == std::errc{} && rc.ptr == end && index > 0) {
                alternateIndices.push_back(index);
            }
        }
    }

    std::sort(alternateIndices.begin(), alternateIndices.end());
    alternateIndices.erase(std::unique(alternateIndices.begin(), alternateIndices.end()), alternateIndices.end());

    for (std::size_t i = 0; i < alternateIndices.size(); ++i) {
        const int32_t expected = static_cast<int32_t>(i + 1);
        if (alternateIndices[i] != expected) {
            throw std::runtime_error("SocketConnectHost<n>/SocketConnectPort<n> must be consecutive starting at 1");
        }
    }

    std::vector<Endpoint> endpoints;

    const auto primaryHost = getOr(parameters, "SocketConnectHost");
    const auto primaryPort = getPort(parameters, "SocketConnectPort");
    if (!primaryHost.empty() || primaryPort > 0) {
        endpoints.push_back({primaryHost, primaryPort});
    }

    for (const int32_t index : alternateIndices) {
        const auto hostKey = "SocketConnectHost" + std::to_string(index);
        const auto portKey = "SocketConnectPort" + std::to_string(index);

        const auto host = getOr(parameters, hostKey);
        const auto port = getPort(parameters, portKey);

        if (host.empty() || port <= 0) {
            throw std::runtime_error("SocketConnectHost<n> and SocketConnectPort<n> must be provided together");
        }

        endpoints.push_back({host, port});
    }

    return endpoints;
}

} // namespace




bool SessionConfig::Connection::valid() const noexcept {
    if (connectionType == ConnectionType::Initiator) {
        if (!socketConnectEndpoints.empty()) {
            for (const auto &endpoint : socketConnectEndpoints) {
                if (!endpoint.valid()) {
                    return false;
                }
            }
            return true;
        }

        return !socketConnectHost.empty() && socketConnectPort > 0;
    }

    return socketAcceptPort > 0;
}

SessionConfig::Connection
SessionConfig::Connection::fromParams(const Params &parameters) {
    Connection c;

    c.connectionType = getWordOr(parameters, "ConnectionType", connection_types, ConnectionType::Initiator);

    c.socketConnectHost = getOr(parameters, "SocketConnectHost");
    c.socketConnectPort = getPort(parameters, "SocketConnectPort");
    c.socketConnectEndpoints = parseSocketConnectEndpoints(parameters);
    if (!c.socketConnectEndpoints.empty()) {
        c.socketConnectHost = c.socketConnectEndpoints.front().host;
        c.socketConnectPort = c.socketConnectEndpoints.front().port;
    }

    c.socketAcceptHost = getOr(parameters, "SocketAcceptHost");
    c.socketAcceptPort = getPort(parameters, "SocketAcceptPort");

    c.heartBtIntMs = static_cast<uint64_t>(getIntOr(parameters, "HeartBtInt", 1, 30)) * 1000ULL;
    c.reconnectIntervalMs = getMillisecondsOr(parameters, "ReconnectInterval", 0, 30000);
    c.logonTimeoutMs = getMillisecondsOr(parameters, "LogonTimeout", 1, 10000);
    c.logoutTimeoutMs = getMillisecondsOr(parameters, "LogoutTimeout", 1, 5000);

    c.disableHeartbeat = getBoolOr(parameters, "DisableHeartbeat", false);
    c.ignoreTestRequest = getBoolOr(parameters, "IgnoreTestRequest", false);
    c.enableResendRequest = getBoolOr(parameters, "EnableResendRequest", true);

    c.resetOnLogon = getBoolOr(parameters, "ResetOnLogon", false);
    c.resetOnLogout = getBoolOr(parameters, "ResetOnLogout", false);
    c.resetOnDisconnect = getBoolOr(parameters, "ResetOnDisconnect", false);
    c.tcpNoDelay = getBoolOr(parameters, "SocketTcpNoDelay", true);
    c.socketSendBufferSize = getIntOr(parameters, "SocketSendBufferSize", 0, 0);
    c.socketRecvBufferSize = getIntOr(parameters, "SocketRecvBufferSize", 0, 0);
    c.socketConnectTimeoutMs = getIntOr(parameters, "SocketConnectTimeoutMs", 0, 0);
    c.socketMaxWriteChunkSize = static_cast<std::size_t>(getIntOr(parameters, "SocketMaxWriteChunkSize", 1, 64 * 1024));

    c.useSSL = getBoolOr(parameters, "UseSSL", getBoolOr(parameters, "SocketUseSSL", false));
    c.sslCertFile = getOr(parameters, "SSLCertFile");
    c.sslKeyFile = getOr(parameters, "SSLKeyFile");
    c.sslCaFile = getOr(parameters, "SSLCAFile", getOr(parameters, "SSLCaFile"));
    c.sslServerName = getOr(parameters, "SSLServerName");
    c.sslVerifyPeer = getBoolOr(parameters, "SSLVerifyPeer", true);

    c.validateRequiredFields = getBoolOr(parameters, "ValidateRequiredFields", true);
    c.validateSendingTime = getBoolOr(parameters, "ValidateSendingTime", false);
    c.maxLatencyMs = static_cast<uint64_t>(getIntOr(parameters, "MaxLatencyMs", 0, 120000));
    c.millisecondsInTimeStamp = getBoolOr(parameters, "MillisecondsInTimeStamp", true);

    return c;
}

SessionConfig::Storage
SessionConfig::Storage::fromParams(const Params &parameters) {
    Storage s;
    s.storeType = getWordOr(parameters, "StoreType", store_types, StoreType::None);
    s.path = getOr(parameters, "FileStorePath");
    s.persistMessages = getBoolOr(parameters, "PersistMessages", true);

    return s;
}

SessionConfig::Logging
SessionConfig::Logging::fromParams(const Params &parameters) {
    Logging l;

    l.logType = getWordOr(parameters, "LogType", log_types, LogType::None);

    l.level = getWordOr(parameters, "LogLevel", log_levels, LogLevel::Info);
    l.flushLevel = getWordOr(parameters, "LogFlushLevel", log_levels, LogLevel::Info);

    l.screen.pattern = getOr(
        parameters,
        "ScreenLogPattern",
        "[%Y-%m-%d %H:%M:%S.%e] [%l] %v"
    );

    l.screen.humanReadableFIX = getBoolOr(
        parameters,
        "ScreenLogHumanReadableFIX",
        true
    );

    l.file.pattern = getOr(
        parameters,
        "FileLogPattern",
        "[%Y-%m-%d %H:%M:%S.%e] %v"
    );

    l.file.path = getOr(parameters, "FileLogPath");

    l.file.rotateDaily = getBoolOr(parameters, "FileLogRotateDaily", false);
    l.file.rotationMaxSizeBytes = getNumberOr(parameters, "FileLogRotationMaxSizeBytes", 0, INT64_MAX, 0);
    l.file.keepFiles = static_cast<int32_t>(getNumberOr(parameters, "FileLogKeepFiles", 0, 10000, 0));
    if (l.file.rotateDaily && l.file.rotationMaxSizeBytes > 0) {
        throw std::runtime_error("FileLogRotateDaily is not compatible with FileLogRotationMaxSizeBytes");
    }
    if (l.file.rotationMaxSizeBytes > 0 && l.file.keepFiles == 0) {
        throw std::runtime_error("FileLogRotationMaxSizeBytes needs FileLogKeepFiles, the number of old files to keep");
    }

    return l;
}

SessionConfig::Protocol
SessionConfig::Protocol::fromParams(const Params &parameters) {
    Protocol p;
    p.version = SessionSettings::parseProtocolVersion(getOr(parameters, "BeginString"));
    return p;
}

SessionConfig::SessionSchedule
SessionConfig::SessionSchedule::fromParams(const Params &parameters) {
    SessionSchedule s;

    s.nonStopSession = getBoolOr(parameters, "NonStopSession", false);
    s.useLocalTime = getBoolOr(parameters, "UseLocalTime", false);
    s.timeZone = trimAscii(getOr(parameters, "TimeZone"));
    falconfix::session_time::validateTimeZone(s.timeZone, s.useLocalTime);

    const bool hasStartDay = parameters.find("StartDay") != parameters.end();
    const bool hasEndDay = parameters.find("EndDay") != parameters.end();
    if (hasStartDay != hasEndDay) {
        throw std::runtime_error("StartDay and EndDay must be provided together");
    }

    if (const std::string *weekdays = find(parameters, "Weekdays")) {
        if (hasStartDay || hasEndDay) {
            throw std::runtime_error("Weekdays is not compatible with StartDay/EndDay");
        }
        s.useWeekdays = true;
        s.weekdaysMask = parseWeekdaysMask(*weekdays);
    }

    if (hasStartDay && hasEndDay) {
        s.useWeeklyWindow = true;
        s.startDay = static_cast<uint8_t>(parseWeekdayToken(getOr(parameters, "StartDay")));
        s.endDay = static_cast<uint8_t>(parseWeekdayToken(getOr(parameters, "EndDay")));
    }

    s.startSeconds = getTimeOr(parameters, "StartTime", 0);
    s.endSeconds = getTimeOr(parameters, "EndTime", 86400);
    s.resetSeqNumsDaily = getBoolOr(parameters, "ResetSeqNumsDaily", false);

    const bool everyDay = !s.useWeekdays && !s.useWeeklyWindow;
    const bool wholeDay = s.startSeconds == 0 && s.endSeconds == 86400;
    s.enabled = !s.nonStopSession && !(everyDay && wholeDay);
    return s;
}

SessionID SessionSettings::buildSessionID(const SessionConfig::Params &parameters) {
    const SessionID sid(
        getOr(parameters, "BeginString"),
        getOr(parameters, "SenderCompID"),
        getOr(parameters, "TargetCompID")
    );
    if (sid.beginString().truncated() || sid.senderCompID().truncated() || sid.targetCompID().truncated()) {
        throw std::runtime_error("BeginString, SenderCompID and TargetCompID have at most "
                                 + std::to_string(sid.senderCompID().capacity()) + " characters: "
                                 + getOr(parameters, "BeginString") + ":" + getOr(parameters, "SenderCompID")
                                 + "->" + getOr(parameters, "TargetCompID"));
    }
    return sid;
}

ProtocolVersion SessionSettings::parseProtocolVersion(std::string_view beginString) noexcept {
    if (beginString == "FIX.4.0") return ProtocolVersion::FIX40;
    if (beginString == "FIX.4.1") return ProtocolVersion::FIX41;
    if (beginString == "FIX.4.2") return ProtocolVersion::FIX42;
    if (beginString == "FIX.4.3") return ProtocolVersion::FIX43;
    if (beginString == "FIX.4.4") return ProtocolVersion::FIX44;
    if (beginString == "FIXT.1.1") return ProtocolVersion::FIXT11;
    return ProtocolVersion::Unknown;
}

std::string_view SessionSettings::protocolVersionName(ProtocolVersion version) noexcept {
    switch (version) {
    case ProtocolVersion::FIX40: return "FIX.4.0";
    case ProtocolVersion::FIX41: return "FIX.4.1";
    case ProtocolVersion::FIX42: return "FIX.4.2";
    case ProtocolVersion::FIX43: return "FIX.4.3";
    case ProtocolVersion::FIX44: return "FIX.4.4";
    case ProtocolVersion::FIX50: return "FIX.5.0";
    case ProtocolVersion::FIX50SP1: return "FIX.5.0SP1";
    case ProtocolVersion::FIX50SP2: return "FIX.5.0SP2";
    case ProtocolVersion::FIXT11: return "FIXT.1.1";
    default: return "UNKNOWN";
    }
}

namespace {

// SocketConnectHost1, SocketConnectPort1 and so on: parseSocketConnectEndpoints checks them.
bool isAlternateEndpoint(std::string_view key) noexcept {
    if (!key.starts_with("SocketConnectHost") && !key.starts_with("SocketConnectPort")) {
        return false;
    }
    key.remove_prefix(std::string_view("SocketConnectHost").size());
    return !key.empty() && key.size() < 4 && key.front() != '0' &&
        std::all_of(key.begin(), key.end(), [](char c) { return c >= '0' && c <= '9'; });
}

void checkNames(const SessionConfig::Params &parameters) {
    for (const auto &[key, _] : parameters) {
        if (std::find(std::begin(setting_names), std::end(setting_names), key) != std::end(setting_names) ||
            isAlternateEndpoint(key)) {
            continue;
        }
        const auto close = std::find_if(std::begin(setting_names), std::end(setting_names),
            [&key](std::string_view name) { return iequals(name, key); });
        throw std::runtime_error("there is no setting " + key +
            (close == std::end(setting_names) ? "" : ": it is " + std::string(*close)));
    }
}

// What the session cannot do without.
void checkRequired(const SessionConfig &session) {
    for (const char *key : {"BeginString", "SenderCompID", "TargetCompID"}) {
        if (getOr(session.parameters, key).empty()) {
            throw std::runtime_error(std::string(key) + " is required");
        }
    }
    if (!session.protocol.valid()) {
        refuse("BeginString", session.sessionID.beginString().view(), "a version of FIX, such as FIX.4.4");
    }

    const auto &connection = session.connection;
    const bool initiator = connection.connectionType == ConnectionType::Initiator;
    if (!connection.valid()) {
        throw std::runtime_error(initiator ? "an initiator needs SocketConnectHost and SocketConnectPort"
                                           : "an acceptor needs SocketAcceptPort");
    }
    if (connection.useSSL && !initiator && (connection.sslCertFile.empty() || connection.sslKeyFile.empty())) {
        throw std::runtime_error("an acceptor with UseSSL=Y needs SSLCertFile and SSLKeyFile");
    }
    if (connection.useSSL && initiator && connection.sslVerifyPeer && connection.sslCaFile.empty()) {
        throw std::runtime_error("UseSSL=Y needs SSLCAFile, the certificates to trust, or SSLVerifyPeer=N");
    }
}

} // namespace

SessionSettings SessionSettings::fromConfig(const FIXConfig &cfg) {
    SessionSettings settings;

    if (cfg.sectionCount() == 0) {
        throw std::runtime_error("there is no [SESSION]");
    }
    settings.m_sessions.reserve(cfg.sectionCount());

    for (std::size_t i = 0; i < cfg.sectionCount(); ++i) {
        SessionConfig sc;

        for (const auto &[k, v] : cfg.defaults()) {
            sc.parameters.emplace(k, v);
        }

        for (const auto &[k, v] : cfg.section(i)) {
            sc.parameters[k] = v;
        }

        try {
            checkNames(sc.parameters);
            sc.sessionID = buildSessionID(sc.parameters);
            sc.connection = SessionConfig::Connection::fromParams(sc.parameters);
            sc.storage = SessionConfig::Storage::fromParams(sc.parameters);
            sc.logging = SessionConfig::Logging::fromParams(sc.parameters);
            sc.protocol = SessionConfig::Protocol::fromParams(sc.parameters);
            sc.schedule = SessionConfig::SessionSchedule::fromParams(sc.parameters);
            checkRequired(sc);
        }
        catch (const std::exception &error) {
            throw std::runtime_error("[SESSION] number " + std::to_string(i + 1) + ", " +
                getOr(sc.parameters, "SenderCompID", "?") + " to " + getOr(sc.parameters, "TargetCompID", "?") + ": " +
                error.what());
        }

        settings.m_sessions.emplace_back(std::move(sc));
    }

    return settings;
}

SessionSettings SessionSettings::fromFile(std::string_view filePath) {
    return fromConfig(FIXConfig::parseFile(filePath));
}

} // namespace falconfix
