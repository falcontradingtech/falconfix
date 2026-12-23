// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

// The components and the groups of a message, as they come from a counterparty.

#include <gtest/gtest.h>

#include <algorithm>
#include <string>
#include <string_view>

#include <falconfix/utils/error_codes.h>
#include <falconfix/utils/fast_buffer.h>

#if defined(FALCONFIX_ENABLE_FIX42)
#include <falconfix/fix42/messages/NewOrderList.h>
#endif
#if defined(FALCONFIX_ENABLE_FIX43)
#include <falconfix/fix43/messages/NewOrderSingle.h>
#endif
#if defined(FALCONFIX_ENABLE_FIX44)
#include <falconfix/fix44/messages/NewOrderMultileg.h>
#include <falconfix/fix44/messages/NewOrderSingle.h>
#endif

namespace {

// '|' stands for the separator.
std::string fix(std::string text) {
	std::replace(text.begin(), text.end(), '|', '\x01');
	return text;
}

template<typename MessageT>
std::string body(const MessageT &message) {
	falconfix::FastBuffer out;
	EXPECT_TRUE(message.toString(out).ok());
	std::string text(out.view());
	std::replace(text.begin(), text.end(), '\x01', '|');
	const std::size_t start = text.find("|35=");
	const std::size_t fields = text.find('|', start + 1) + 1;
	return text.substr(fields, text.rfind("10=") - fields);
}

} // namespace

#if defined(FALCONFIX_ENABLE_FIX44)

TEST(ComponentDecode, StartsAtAnyField) {
	fix44::messages::NewOrderSingle order;
	ASSERT_TRUE(order.setString(std::string_view(fix("11=A|48=123|22=8|54=1|"))).ok());
	EXPECT_EQ(order.getRefInstrument().getSecurityID().view(), "123");
	EXPECT_FALSE(order.getRefInstrument().hasSymbol());
	EXPECT_EQ(order.getSide(), '1');
}

TEST(ComponentDecode, FieldsInAnyOrder) {
	fix44::messages::NewOrderSingle order;
	ASSERT_TRUE(order.setString(std::string_view(fix("48=123|11=A|55=PETR4|54=1|22=8|"))).ok());
	EXPECT_EQ(order.getRefInstrument().getSymbol().view(), "PETR4");
	EXPECT_EQ(order.getRefInstrument().getSecurityID().view(), "123");
	EXPECT_EQ(order.getRefInstrument().getSecurityIDSource().view(), "8");
	EXPECT_EQ(order.getClOrdID().view(), "A");
}

TEST(ComponentDecode, InsideTheEntriesOfAGroup) {
	fix44::messages::NewOrderMultileg order;
	ASSERT_TRUE(order.setString(std::string_view(
		fix("11=A|555=2|600=L1|687=10|602=ID1|600=L2|602=ID2|687=20|54=1|"))).ok());
	const auto &legs = order.getRefLegOrdGrp().getRefNoLegsGroup();
	ASSERT_EQ(legs.size(), 2u);
	EXPECT_EQ(legs[0].getRefInstrumentLeg().getLegSymbol().view(), "L1");
	EXPECT_EQ(legs[0].getRefInstrumentLeg().getLegSecurityID().view(), "ID1");
	EXPECT_EQ(legs[1].getRefInstrumentLeg().getLegSymbol().view(), "L2");
	EXPECT_EQ(legs[1].getRefInstrumentLeg().getLegSecurityID().view(), "ID2");
	EXPECT_EQ(order.getSide(), '1');
}

// The count comes from the other side: a short message must not reserve gigabytes and bring the process down.
TEST(GroupCount, LargerThanTheMessageIsRefused) {
	for (const char *text : {"78=2000000000|79=X|", "453=2000000000|448=X|", "78=2|79=X|", "78=-5|79=X|",
							 "78=1|", "555=1|600=L|539=2000000000|524=X|"}) {
		fix44::messages::NewOrderSingle single;
		fix44::messages::NewOrderMultileg multileg;
		const std::string raw = fix(text);
		EXPECT_FALSE(single.setString(std::string_view(raw)).ok()) << text;
		EXPECT_FALSE(multileg.setString(std::string_view(raw)).ok()) << text;
	}
}

TEST(GroupCount, TheShortestEntriesAreAccepted) {
	fix44::messages::NewOrderSingle order;
	ASSERT_TRUE(order.setString(std::string_view(fix("78=3|79=A|79=B|79=C|"))).ok());
	EXPECT_EQ(order.getRefPreAllocGrp().getRefNoAllocsGroup().size(), 3u);
	ASSERT_TRUE(order.setString(std::string_view(fix("78=0|54=1|"))).ok());
	EXPECT_TRUE(order.getRefPreAllocGrp().getRefNoAllocsGroup().empty());
}

#endif

#if defined(FALCONFIX_ENABLE_FIX43)

// In 4.3 the group of the Instrument sits between its fields.
TEST(ComponentWithFieldsAndGroup, KeepsBoth) {
	const std::string text = "11=A|55=PETR4|48=123|22=8|454=2|455=X|456=4|455=Y|460=5|167=CS|54=1|";
	fix43::messages::NewOrderSingle order;
	ASSERT_TRUE(order.setString(std::string_view(fix(text))).ok());
	const auto &instrument = order.getRefInstrument();
	EXPECT_EQ(instrument.getSymbol().view(), "PETR4");
	ASSERT_EQ(instrument.getNoSecurityAltID(), 2u);
	EXPECT_EQ(instrument.getRefNoSecurityAltIDGroup()[1].getSecurityAltID().view(), "Y");
	EXPECT_EQ(instrument.getProduct(), 5);
	EXPECT_EQ(instrument.getSecurityType().view(), "CS");
	EXPECT_EQ(body(order), text);
}

TEST(ComponentWithFieldsAndGroup, SetAndReset) {
	fix43::messages::NewOrderSingle order;
	auto &instrument = order.getRefInstrument();
	EXPECT_FALSE(instrument.hasAnySet());
	instrument.setSymbol({"PETR4", 5});
	fix43::components::Instrument::NoSecurityAltID entry;
	entry.setSecurityAltID({"X", 1});
	instrument.addNoSecurityAltIDGroup(entry);
	EXPECT_EQ(body(order), "55=PETR4|454=1|455=X|");
	instrument.reset();
	EXPECT_FALSE(instrument.hasAnySet());
}

#endif

#if defined(FALCONFIX_ENABLE_FIX42)

// The entries of a group are written in the order of the dictionary, with the nested groups in their place.
TEST(GroupEncode, OrderOfTheDictionary) {
	const std::string text = "66=L|394=1|68=1|73=1|11=A|67=1|78=1|79=ACC|63=0|55=PETR4|54=1|";
	fix42::messages::NewOrderList list;
	ASSERT_TRUE(list.setString(std::string_view(fix(text))).ok());
	EXPECT_EQ(body(list), text);
}

#endif
