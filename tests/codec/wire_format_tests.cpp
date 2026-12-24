// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <string>

#include <falconfix/utils/fast_buffer.h>

#if defined(FALCONFIX_ENABLE_FIX42)
#include <falconfix/fix42/messages/Heartbeat.h>
#endif
#if defined(FALCONFIX_ENABLE_FIX43)
#include <falconfix/fix43/messages/Heartbeat.h>
#endif
#if defined(FALCONFIX_ENABLE_FIX44)
#include <falconfix/fix44/messages/Heartbeat.h>
#endif

namespace {

// The bytes of a Heartbeat, with '|' for the separator.
template<typename Heartbeat>
std::string heartbeat(bool includeMilliseconds) {
	Heartbeat message;
	auto &header = message.getRefHeader();
	header.setSenderCompID("A");
	header.setTargetCompID("B");
	header.setMsgSeqNum(7);
	header.setSendingTime(20261223164213584);

	falconfix::FastBuffer out;
	EXPECT_TRUE(message.toString(out, includeMilliseconds).ok());

	std::string text(out.view());
	const std::size_t body = text.find("35=");
	const std::size_t checksum = text.rfind("10=");
	EXPECT_EQ(std::stoul(text.substr(text.find("9=", 3) + 2, 6)), checksum - body);

	uint32_t sum = 0;
	for (const char c : text.substr(0, checksum)) {
		sum += static_cast<unsigned char>(c);
	}
	EXPECT_EQ(std::stoul(text.substr(checksum + 3, 3)), sum % 256);

	Heartbeat read;
	EXPECT_TRUE(read.setString(std::string_view(text)).ok());
	EXPECT_EQ(read.getRefHeader().getSendingTime(), includeMilliseconds ? 20261223164213584 : 20261223164213000);

	for (char &c : text) {
		c = c == '\x01' ? '|' : c;
	}
	return text.substr(0, 10) + text.substr(body, checksum - body);
}

} // namespace

#if defined(FALCONFIX_ENABLE_FIX42)
TEST(WireFormatTests, FIX42HasTheStandardBeginStringAndTimestamp) {
	EXPECT_EQ(heartbeat<fix42::messages::Heartbeat>(true), "8=FIX.4.2|35=0|49=A|56=B|34=7|52=20261223-16:42:13.584|");
}
#endif

#if defined(FALCONFIX_ENABLE_FIX43)
TEST(WireFormatTests, FIX43HasTheStandardBeginStringAndTimestamp) {
	EXPECT_EQ(heartbeat<fix43::messages::Heartbeat>(true), "8=FIX.4.3|35=0|49=A|56=B|34=7|52=20261223-16:42:13.584|");
}
#endif

#if defined(FALCONFIX_ENABLE_FIX44)
TEST(WireFormatTests, FIX44HasTheStandardBeginStringAndTimestamp) {
	EXPECT_EQ(heartbeat<fix44::messages::Heartbeat>(true), "8=FIX.4.4|35=0|49=A|56=B|34=7|52=20261223-16:42:13.584|");
	EXPECT_EQ(heartbeat<fix44::messages::Heartbeat>(false), "8=FIX.4.4|35=0|49=A|56=B|34=7|52=20261223-16:42:13|");
}
#endif
