// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <cstdint>
#include <string>
#include <string_view>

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

} // namespace falconfix::test
