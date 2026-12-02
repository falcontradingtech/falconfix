// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
// Auto-generated Header tests. Do not edit by hand.
// Class: Header (FIX4.3)

#include <gtest/gtest.h>

#include <array>
#include <string>

#include <FIX4.3/messages/Header.h>

namespace {

std::string soh(std::string s) {
	for (auto &c : s) {
		if (c == '|') { c = '\x01'; }
	}
	return s;
}

bool decodeText(auto &obj, const std::string &text) {
	const std::string s = soh(text);
	const char *p = s.data();
	return obj.decode(p, s.data() + s.size());
}

} // namespace

using fix43::messages::Header;

TEST(fix43_HeaderGenTest, DecodeAllFieldsEncodeAndReset) {
    Header h;
    EXPECT_TRUE(decodeText(h, "8=A|9=1|35=A|49=A|56=A|115=A|128=A|90=1|91=A|34=1|50=A|142=A|57=A|143=A|116=A|144=A|129=A|145=A|43=Y|97=Y|52=20240101-12:00:00.000|122=20240101-12:00:00.000|212=1|213=A|347=A|369=1|"));
    EXPECT_TRUE(h.checkRequired());
    EXPECT_GT(h.compute_buffer_size(), 0u);
    std::array<char, 8192> buf{};
    EXPECT_GT(h.encode(buf.data(), true) - buf.data(), 0);
    EXPECT_GT(h.encode(buf.data(), false) - buf.data(), 0);
    EXPECT_TRUE(h.hasSenderCompID());
    EXPECT_TRUE(h.hasTargetCompID());
    EXPECT_TRUE(h.hasOnBehalfOfCompID());
    EXPECT_TRUE(h.hasDeliverToCompID());
    EXPECT_TRUE(h.hasSecureDataLen());
    EXPECT_TRUE(h.hasSecureData());
    EXPECT_TRUE(h.hasMsgSeqNum());
    EXPECT_TRUE(h.hasSenderSubID());
    EXPECT_TRUE(h.hasSenderLocationID());
    EXPECT_TRUE(h.hasTargetSubID());
    EXPECT_TRUE(h.hasTargetLocationID());
    EXPECT_TRUE(h.hasOnBehalfOfSubID());
    EXPECT_TRUE(h.hasOnBehalfOfLocationID());
    EXPECT_TRUE(h.hasDeliverToSubID());
    EXPECT_TRUE(h.hasDeliverToLocationID());
    EXPECT_TRUE(h.hasPossDupFlag());
    EXPECT_TRUE(h.hasPossResend());
    EXPECT_TRUE(h.hasSendingTime());
    EXPECT_TRUE(h.hasOrigSendingTime());
    EXPECT_TRUE(h.hasXmlDataLen());
    EXPECT_TRUE(h.hasXmlData());
    EXPECT_TRUE(h.hasMessageEncoding());
    EXPECT_TRUE(h.hasLastMsgSeqNumProcessed());
    h.reset();
    EXPECT_FALSE(h.checkRequired());
    EXPECT_FALSE(h.hasSenderCompID());
    EXPECT_FALSE(h.hasTargetCompID());
    EXPECT_FALSE(h.hasOnBehalfOfCompID());
    EXPECT_FALSE(h.hasDeliverToCompID());
    EXPECT_FALSE(h.hasSecureDataLen());
    EXPECT_FALSE(h.hasSecureData());
    EXPECT_FALSE(h.hasMsgSeqNum());
    EXPECT_FALSE(h.hasSenderSubID());
    EXPECT_FALSE(h.hasSenderLocationID());
    EXPECT_FALSE(h.hasTargetSubID());
    EXPECT_FALSE(h.hasTargetLocationID());
    EXPECT_FALSE(h.hasOnBehalfOfSubID());
    EXPECT_FALSE(h.hasOnBehalfOfLocationID());
    EXPECT_FALSE(h.hasDeliverToSubID());
    EXPECT_FALSE(h.hasDeliverToLocationID());
    EXPECT_FALSE(h.hasPossDupFlag());
    EXPECT_FALSE(h.hasPossResend());
    EXPECT_FALSE(h.hasSendingTime());
    EXPECT_FALSE(h.hasOrigSendingTime());
    EXPECT_FALSE(h.hasXmlDataLen());
    EXPECT_FALSE(h.hasXmlData());
    EXPECT_FALSE(h.hasMessageEncoding());
    EXPECT_FALSE(h.hasLastMsgSeqNumProcessed());
}

TEST(fix43_HeaderGenTest, EmptyInputIsOkButNotComplete) {
    Header h;
    EXPECT_TRUE(decodeText(h, ""));
    EXPECT_FALSE(h.checkRequired());
    std::array<char, 8192> buf{};
    EXPECT_GE(h.encode(buf.data()), buf.data());
}

TEST(fix43_HeaderGenTest, RejectsMalformedTag) {
    Header h;
    EXPECT_FALSE(decodeText(h, "1a=1|"));
}

TEST(fix43_HeaderGenTest, RejectsMissingEquals) {
    Header h;
    EXPECT_FALSE(decodeText(h, "123"));
}

TEST(fix43_HeaderGenTest, StopsAtUnknownTag) {
    Header h;
    const std::string s = soh("49=A|99999=1|56=B|");
    const char *p = s.data();
    EXPECT_TRUE(h.decode(p, s.data() + s.size()));
    EXPECT_EQ(p, s.data() + 5);
    EXPECT_TRUE(h.hasSenderCompID());
    EXPECT_FALSE(h.hasTargetCompID());
}

TEST(fix43_HeaderGenTest, SetFieldUnknownTagReturnsFalse) {
    Header h;
    const char v[] = "1";
    EXPECT_FALSE(h.setField(99999, v, v + 1));
    EXPECT_TRUE(h.setField(49, v, v + 1));
}

TEST(fix43_HeaderGenTest, HopsGroupDecodeEncodeAndReset) {
    Header h;
    EXPECT_TRUE(decodeText(h, "49=A|56=B|627=2|628=H1|629=20240101-12:00:00.000|630=7|628=H2|"));
    (void)h.checkRequired();
    std::array<char, 8192> buf{};
    EXPECT_GT(h.encode(buf.data(), true) - buf.data(), 0);
    EXPECT_GT(h.encode(buf.data(), false) - buf.data(), 0);
    const std::size_t withHops = h.compute_buffer_size();
    h.reset();
    EXPECT_LT(h.compute_buffer_size(), withHops);
}

TEST(fix43_HeaderGenTest, HopsGroupRejectsBadEntry) {
    Header h;
    EXPECT_FALSE(decodeText(h, "627=1|6x=1|"));
}

TEST(fix43_HeaderGenTest, HopsCheckRequiredLoop) {
    Header h;
    EXPECT_TRUE(decodeText(h, "8=A|9=1|35=A|49=A|56=A|115=A|128=A|90=1|91=A|34=1|50=A|142=A|57=A|143=A|116=A|144=A|129=A|145=A|43=Y|97=Y|52=20240101-12:00:00.000|122=20240101-12:00:00.000|212=1|213=A|347=A|369=1|627=1|628=H1|"));
    (void)h.checkRequired();
    EXPECT_TRUE(decodeText(h, "8=A|9=1|35=A|49=A|56=A|115=A|128=A|90=1|91=A|34=1|50=A|142=A|57=A|143=A|116=A|144=A|129=A|145=A|43=Y|97=Y|52=20240101-12:00:00.000|122=20240101-12:00:00.000|212=1|213=A|347=A|369=1|627=2|628=H1|629=20240101-12:00:00.000|630=7|628=H2|"));
    (void)h.checkRequired();
    Header empty;
    EXPECT_TRUE(decodeText(empty, "627=1|628=H1|"));
    EXPECT_FALSE(empty.checkRequired());
}

TEST(fix43_HeaderGenTest, HopsEntryVariants) {
    std::array<char, 8192> buf{};
    {
        Header h;
        EXPECT_TRUE(decodeText(h, "627=2|628=A|628=B|"));
        EXPECT_GT(h.encode(buf.data()) - buf.data(), 0);
    }
    {
        Header h;
        EXPECT_FALSE(decodeText(h, "627=1|99999=1|"));
    }
    {
        Header h;
        EXPECT_FALSE(decodeText(h, "627=1|628"));
    }
    {
        Header h;
        EXPECT_TRUE(decodeText(h, "627=0|"));
        EXPECT_GT(h.compute_buffer_size(), 0u);
    }
}

TEST(fix43_HeaderGenTest, HopsEntryResetClearsFields) {
    Header h;
    ASSERT_TRUE(decodeText(h, "627=1|628=H1|"));
    ASSERT_EQ(h.getRefNoHopsGroup().size(), 1u);
    auto &entry = h.getRefNoHopsGroup().front();
    EXPECT_TRUE(entry.hasHopCompID());
    entry.reset();
    EXPECT_FALSE(entry.hasHopCompID());
    EXPECT_FALSE(entry.hasHopSendingTime());
    EXPECT_FALSE(entry.hasHopRefID());
}
