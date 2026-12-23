// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

// The fields of raw data: any byte may be in them, the separator included, because the field before says their length.

#include <gtest/gtest.h>

#include <cstdint>
#include <string>
#include <string_view>

#include <falconfix/utils/error_codes.h>
#include <falconfix/utils/fast_buffer.h>
#include <falconfix/utils/field_codec.h>

TEST(WriteTag, TheTagAndItsEqualsAreWritten) {
	char buffer[16]{};
	char *p = buffer + 1; // no address has to be aligned
	falconfix::write_tag<3>(p, uint32_t{0x003d3535u}); // 55=
	*p++ = 'A';
	falconfix::write_tag<5>(p, uint64_t{0x0000003d31303035ull}); // 5001=
	*p++ = 'B';
	EXPECT_EQ(std::string_view(buffer + 1, static_cast<std::size_t>(p - buffer - 1)), "55=A5001=B");
}

#if defined(FALCONFIX_ENABLE_FIX44)
#include <falconfix/fix44/messages/News.h>
#include <falconfix/fix44/messages/NewOrderSingle.h>

namespace {

namespace code = falconfix::errors::code;
using Order = fix44::messages::NewOrderSingle;

constexpr std::string_view DATA = "a\x01" "58=other\x01=b"; // 13 bytes, as a field of its own in the middle

template<typename Message>
std::string written(const Message &message) {
	falconfix::FastBuffer out;
	EXPECT_TRUE(message.toString(out).ok());
	return std::string(out.view());
}

} // namespace

TEST(DataField, TheSeparatorMayBeInsideIt) {
	Order order;
	order.setClOrdID("A");
	order.setEncodedText(DATA);
	const std::string text = written(order);
	EXPECT_NE(text.find("\x01" "354=13\x01" "355=" + std::string(DATA) + '\x01'), std::string::npos);

	Order read;
	ASSERT_TRUE(read.setString(std::string_view(text)).ok());
	EXPECT_EQ(read.getEncodedText(), DATA);
	EXPECT_EQ(read.getEncodedTextLen(), 13);
	EXPECT_FALSE(read.hasText());
}

TEST(DataField, InTheHeaderInAComponentAndInAGroup) {
	fix44::messages::News news;
	news.getRefHeader().setXmlData(DATA);
	auto &lines = news.getRefLinesOfTextGrp().getRefNoLinesOfTextGroup();
	for (int32_t i = 0; i < 2; ++i) {
		lines.emplace_back();
		lines.back().setText("line");
		lines.back().setEncodedText(DATA);
	}
	fix44::messages::News readNews;
	ASSERT_TRUE(readNews.setString(std::string_view(written(news))).ok());
	EXPECT_EQ(readNews.getRefHeader().getXmlData(), DATA);
	ASSERT_EQ(readNews.getRefLinesOfTextGrp().getRefNoLinesOfTextGroup().size(), 2U);
	EXPECT_EQ(readNews.getRefLinesOfTextGrp().getRefNoLinesOfTextGroup()[0].getEncodedText(), DATA);
	EXPECT_EQ(readNews.getRefLinesOfTextGrp().getRefNoLinesOfTextGroup()[1].getEncodedText(), DATA);

	Order order;
	order.getRefInstrument().setEncodedIssuer(DATA);
	order.setClOrdID("A");
	Order readOrder;
	ASSERT_TRUE(readOrder.setString(std::string_view(written(order))).ok());
	EXPECT_EQ(readOrder.getRefInstrument().getEncodedIssuer(), DATA);
}

TEST(DataField, TheLengthWrittenIsTheOneOfTheData) {
	Order order;
	order.setEncodedTextLen(99);
	order.setEncodedText("abc");
	EXPECT_NE(written(order).find("\x01" "354=3\x01" "355=abc\x01"), std::string::npos);
}

TEST(DataField, AWrongLengthIsRefused) {
	for (const std::string_view length : {"2", "4", "99999", "-1", "9223372036854775807"}) {
		Order order;
		const FFStatus rc = order.setString(std::string_view("354=" + std::string(length) + "\x01" "355=abc\x01" "11=A\x01"));
		EXPECT_EQ(rc.code, code::fix::parse::INVALID_FIELD_VALUE) << length;
		EXPECT_EQ(rc.tag, 355) << length;
	}
}

TEST(DataField, WithoutALengthItEndsAtTheSeparator) {
	Order order;
	ASSERT_TRUE(order.setString(std::string_view("355=abc\x01" "11=A\x01")).ok());
	EXPECT_EQ(order.getEncodedText(), std::string_view("abc"));
	EXPECT_EQ(order.getClOrdID(), std::string_view("A"));
}
#endif
