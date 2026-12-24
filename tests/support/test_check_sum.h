// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <cstdint>
#include <string>
#include <string_view>

#include <falconfix/session/session_id.h>

namespace falconfix::test {

// The CheckSum field, with its SOH, of a message written by hand up to there.
inline std::string checkSumField(std::string_view message) {
	uint32_t sum = 0;
	for (const char c : message) {
		sum += static_cast<unsigned char>(c);
	}
	const std::string digits = std::to_string(1000 + sum % 256);
	return "10=" + digits.substr(1) + '\x01';
}

// The Logon of the peer of `sid`, with the sequence number 1.
inline std::string peerLogon(const SessionID &sid) {
	const std::string body = "35=A\x01" "49=" + std::string(sid.targetCompID()) + "\x01" "56=" +
		std::string(sid.senderCompID()) + "\x01" "34=1\x01" "52=20270104-12:00:00\x01" "98=0\x01" "108=30\x01";
	const std::string raw = "8=" + std::string(sid.beginString()) + "\x01" "9=" + std::to_string(body.size()) + '\x01' + body;
	return raw + checkSumField(raw);
}

} // namespace falconfix::test
