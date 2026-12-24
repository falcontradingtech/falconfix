// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

// A value that the type of the field does not accept: never read as something else, never written.

#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <string>
#include <string_view>

#include <falconfix/utils/error_codes.h>
#include <falconfix/utils/fast_buffer.h>

#if defined(FALCONFIX_ENABLE_FIX42)
#include <falconfix/fix42/messages/NewOrderSingle.h>
#endif
#if defined(FALCONFIX_ENABLE_FIX44)
#include <falconfix/fix44/messages/MarketDataSnapshotFullRefresh.h>
#include <falconfix/fix44/messages/NewOrderSingle.h>
#endif

namespace {

namespace parse = falconfix::errors::code::fix::parse;

// '|' stands for the separator.
template<typename MessageT>
FFStatus read(MessageT &message, std::string text) {
	std::replace(text.begin(), text.end(), '|', '\x01');
	return message.setString(std::string_view(text));
}

template<typename MessageT>
void expectRefused(const std::string &text, int32_t tag, int32_t code = parse::INVALID_FIELD_VALUE) {
	MessageT message;
	const FFStatus rc = read(message, text);
	EXPECT_EQ(rc.code, code) << text;
	EXPECT_EQ(rc.tag, tag) << text;
}

template<typename MessageT>
void expectNotWritten(const MessageT &message, int32_t tag) {
	falconfix::FastBuffer out;
	const FFStatus rc = message.toString(out);
	EXPECT_EQ(rc.domain, falconfix::errors::Domain::fix_validation);
	EXPECT_EQ(rc.code, falconfix::errors::code::fix::validation::INVALID_FIELD_VALUE);
	EXPECT_EQ(rc.tag, tag);
}

} // namespace

#if defined(FALCONFIX_ENABLE_FIX42)

TEST(InvalidValue, OfAMessageWithoutComponents) {
	using Order = fix42::messages::NewOrderSingle;
	expectRefused<Order>("11=A|38=abc|54=1|", 38);
	expectRefused<Order>("11=A|44=10,5|54=1|", 44);
	expectRefused<Order>("11=A|54=|", 54);
}

#endif

#if defined(FALCONFIX_ENABLE_FIX44)

TEST(InvalidValue, OfEachType) {
	using Order = fix44::messages::NewOrderSingle;
	expectRefused<Order>("44=1e3|", 44);
	expectRefused<Order>("44=|", 44);
	expectRefused<Order>("54=12|", 54);
	expectRefused<Order>("114=X|", 114);
	expectRefused<Order>("581=1.5|", 581);
	expectRefused<Order>("75=20260230|", 75);
	expectRefused<Order>("60=20260101-25:00:00|", 60);
}

TEST(InvalidValue, NamesTheFieldInsideAComponentAndAGroup) {
	using Order = fix44::messages::NewOrderSingle;
	expectRefused<Order>("55=PETR4|460=x|", 460);
	expectRefused<Order>("453=1|448=A|452=x|", 452);
	expectRefused<Order>("453=1|448=A|802=1|523=B|803=x|", 803);
	expectRefused<Order>("453=x|448=A|", 453);
	expectRefused<Order>("8=FIX.4.4|34=x|", 34);
	expectRefused<fix44::messages::MarketDataSnapshotFullRefresh>("268=2|269=0|270=1.5|269=1|270=?|", 270);
}

TEST(InvalidValue, OtherErrorsInsideAComponentKeepTheirCode) {
	using Order = fix44::messages::NewOrderSingle;
	expectRefused<Order>("453=1|4x8=A|", 0, parse::MALFORMED_TAG);
	expectRefused<Order>("453=1|448", 0, parse::MISSING_EQUALS);
	expectRefused<Order>("453=2|448=A|", 453, parse::DECODE_FAILED);
}

TEST(InvalidValue, IsNotWritten) {
	for (const double value : {std::nan(""), HUGE_VAL, 1e19}) {
		fix44::messages::NewOrderSingle order;
		order.setPrice(value);
		expectNotWritten(order, 44);

		order.reset();
		order.getRefOrderQtyData().setOrderQty(value);
		expectNotWritten(order, 38);

		fix44::messages::MarketDataSnapshotFullRefresh book;
		book.getRefMDFullGrp().getRefNoMDEntriesGroup().emplace_back().setMDEntryPx(value);
		expectNotWritten(book, 270);
	}
}

TEST(PriceEncode, KeepsEveryDecimal) {
	for (const std::string_view price : {"19.99", "10.1235", "-0.00012345", "5.12345678", "123456789.123456", "100"}) {
		std::string text = "44=" + std::string(price) + '\x01';
		fix44::messages::NewOrderSingle order;
		ASSERT_TRUE(order.setString(std::string_view(text)).ok());
		falconfix::FastBuffer out;
		ASSERT_TRUE(order.toString(out).ok());
		EXPECT_NE(out.view().find('\x01' + text), std::string_view::npos) << price;
	}
}

#endif
