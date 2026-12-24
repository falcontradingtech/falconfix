// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <atomic>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <string>
#include <string_view>
#include <thread>

#ifdef _WIN32

#include <winsock2.h>
#include <ws2tcpip.h>
#include <process.h>
#pragma comment(lib, "Ws2_32.lib")

#else

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#endif

namespace falconfix::test {

#ifdef _WIN32

namespace {
    struct WSAInitializerRAII {
        WSAInitializerRAII() noexcept {
            WSADATA wsa_data;
            WSAStartup(MAKEWORD(2, 2), &wsa_data);
        }

        ~WSAInitializerRAII() noexcept {
            WSACleanup();
        }
    };

    inline const WSAInitializerRAII g_wsa_initializer;
}

#endif

inline int32_t processId() noexcept {
#ifdef _WIN32
    return static_cast<int32_t>(::_getpid());
#else
    return static_cast<int32_t>(::getpid());
#endif
}

inline bool isLoopbackPortFree(int32_t port) noexcept {
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons(static_cast<uint16_t>(port));

#ifdef _WIN32
    const SOCKET sock = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) {
        return false;
    }
    const bool free = ::bind(sock, reinterpret_cast<const sockaddr *>(&addr), sizeof(addr)) == 0;
    ::closesocket(sock);
#else
    const int32_t sock = ::socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        return false;
    }
    const bool free = ::bind(sock, reinterpret_cast<const sockaddr *>(&addr), sizeof(addr)) == 0;
    ::close(sock);
#endif
    return free;
}

// A free port, which stays free while the test closes it and listens again. The tests run at the same time in several
// processes: each one starts at a place of its own, below the ports the systems give to who asks for any (from 32768 on
// Linux, from 49152 on Windows and macOS), which the connections of the other tests take.
inline int32_t nextTestPort() noexcept {
    constexpr int32_t firstPort = 20000;
    constexpr int32_t portCount = 12000;
    constexpr int32_t portsPerProcess = 4;
    static std::atomic<int32_t> counter{0};

    const int32_t start = processId() % (portCount / portsPerProcess) * portsPerProcess;
    for (int32_t attempt = 0; attempt < portCount; ++attempt) {
        const int32_t port = firstPort + (start + counter++ % portCount) % portCount;
        if (isLoopbackPortFree(port)) {
            return port;
        }
    }
    return 0;
}

// An INI text with the port of this run in the place of each {port}.
inline std::string withPort(std::string_view ini, int32_t port) {
    constexpr std::string_view mark = "{port}";
    std::string text(ini);
    for (auto at = text.find(mark); at != std::string::npos; at = text.find(mark, at)) {
        text.replace(at, mark.size(), std::to_string(port));
    }
    return text;
}

// A temporary path of this process only, still free: the tests run at the same time in several processes.
inline std::filesystem::path uniqueTempPath(const std::string &name) {
    static std::atomic<uint32_t> counter{0};
    const auto path = std::filesystem::temp_directory_path() /
        ("falconfix_" + name + "_" + std::to_string(processId()) + "_" + std::to_string(++counter));
    std::filesystem::remove_all(path);
    return path;
}

inline int64_t hms(int64_t hour, int64_t minute, int64_t second = 0) noexcept {
    return hour * 3600 + minute * 60 + second;
}

inline bool waitUntil(const std::function<bool()> &predicate,
                      std::chrono::milliseconds timeout,
                      std::chrono::milliseconds step = std::chrono::milliseconds(10)) {
    const auto deadline = std::chrono::steady_clock::now() + timeout;
    while (std::chrono::steady_clock::now() < deadline) {
        if (predicate()) {
            return true;
        }
        std::this_thread::sleep_for(step);
    }
    return predicate();
}

inline bool waitUntilWithRetries(const std::function<bool()> &predicate,
                                 int32_t maxRetries = 30,
                                 std::chrono::milliseconds stepDelay = std::chrono::milliseconds(1000)) {
    for (int32_t attempt = 1; attempt <= maxRetries; ++attempt) {
        if (predicate()) {
            return true;
        }
        if (attempt < maxRetries) {
            std::this_thread::sleep_for(stepDelay);
        }
    }
    return false;
}

} // namespace falconfix::test
