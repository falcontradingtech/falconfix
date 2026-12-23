// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

// A text longer than its field: an error when it is written and when it is read, never a cut.

#include <gtest/gtest.h>

#include <string>
#include <string_view>

#include <falconfix/utils/error_codes.h>
#include <falconfix/utils/fast_buffer.h>

#if defined(FALCONFIX_ENABLE_FIX44)
#include <falconfix/fix44/messages/ExecutionReport.h>
#include <falconfix/fix44/messages/NewOrderSingle.h>

namespace {

namespace code = falconfix::errors::code;
using Order = fix44::messages::NewOrderSingle;

constexpr std::size_t IDENTIFIER = 36;
constexpr std::size_t FREE_TEXT = 256;

void expectNotWritten(const Order &order, int32_t tag) {
	falconfix::FastBuffer out;
	const FFStatus rc = order.toString(out);
	EXPECT_EQ(rc.code, code::fix::validation::VALUE_TOO_LONG);
	EXPECT_EQ(rc.tag, tag);
}

void expectRead(const std::string &before, std::size_t size, int32_t tag) {
	Order order;
	const std::string fits = before + std::string(size, 'x') + '\x01';
	EXPECT_TRUE(order.setString(std::string_view(fits)).ok()) << before;

	const std::string tooLong = before + std::string(size + 1, 'x') + '\x01';
	const FFStatus rc = order.setString(std::string_view(tooLong));
	EXPECT_EQ(rc.code, code::fix::parse::VALUE_TOO_LONG) << before;
	EXPECT_EQ(rc.tag, tag) << before;
}

} // namespace

TEST(TextSize, TheWholeSizeIsKept) {
	Order order;
	const std::string id(IDENTIFIER, 'i');
	const std::string text(FREE_TEXT, 't');
	order.setClOrdID(id);
	order.setText(text);
	falconfix::FastBuffer out;
	ASSERT_TRUE(order.toString(out).ok());

	Order read;
	ASSERT_TRUE(read.setString(out.view()).ok());
	EXPECT_EQ(read.getClOrdID(), std::string_view(id));
	EXPECT_EQ(read.getText(), std::string_view(text));
}

TEST(TextSize, ALongerTextIsNotWritten) {
	const std::string tooLong(IDENTIFIER + 1, 'x');
	Order order;
	order.setClOrdID(tooLong);
	expectNotWritten(order, 11);

	order.setClOrdID("A");
	falconfix::FastBuffer out;
	EXPECT_TRUE(order.toString(out).ok());

	order.getRefHeader().setTargetSubID(tooLong);
	expectNotWritten(order, 57);

	order.reset();
	order.getRefInstrument().setSymbol(tooLong);
	expectNotWritten(order, 55);

	order.reset();
	order.getRefParties().getRefNoPartyIDsGroup().emplace_back().setPartyID(tooLong);
	expectNotWritten(order, 448);

	// Already cut by the type of the field, on the way to the message.
	order.reset();
	const fix44::types::STRING<IDENTIFIER> id(tooLong);
	order.setClOrdID(id);
	expectNotWritten(order, 11);
}

TEST(TextSize, ALongerTextIsNotRead) {
	expectRead("11=", IDENTIFIER, 11);
	expectRead("58=", FREE_TEXT, 58);
	expectRead("8=FIX.4.4\x01""49=", IDENTIFIER, 49);
	expectRead("55=", IDENTIFIER, 55);
	expectRead("453=1\x01""448=", IDENTIFIER, 448);
	expectRead("453=1\x01""448=A\x01""802=1\x01""523=", IDENTIFIER, 523);
}

TEST(TextSize, TheTextOfAnExecutionReportFits) {
	fix44::messages::ExecutionReport report;
	const std::string message = "17=E1\x01""58=Order partially filled, the rest stays in the book until the close\x01";
	ASSERT_TRUE(report.setString(std::string_view(message)).ok());
	EXPECT_EQ(report.getText(), "Order partially filled, the rest stays in the book until the close");
}

#endif
