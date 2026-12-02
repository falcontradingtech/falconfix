# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
"""Generates tests/engine/FIX4.x/messages/{Header,Trailer}_tests.cpp.

Usage: python falcongen/gen_header_trailer_tests.py [FIX4.2 FIX4.3 FIX4.4]
"""
import re
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
NS = {"FIX4.2": "fix42", "FIX4.3": "fix43", "FIX4.4": "fix44"}
TAGS = {
	"BeginString": 8, "BodyLength": 9, "MsgType": 35, "SenderCompID": 49, "TargetCompID": 56,
	"OnBehalfOfCompID": 115, "DeliverToCompID": 128, "SecureDataLen": 90, "SecureData": 91,
	"MsgSeqNum": 34, "SenderSubID": 50, "SenderLocationID": 142, "TargetSubID": 57,
	"TargetLocationID": 143, "OnBehalfOfSubID": 116, "OnBehalfOfLocationID": 144,
	"DeliverToSubID": 129, "DeliverToLocationID": 145, "PossDupFlag": 43, "PossResend": 97,
	"SendingTime": 52, "OrigSendingTime": 122, "XmlDataLen": 212, "XmlData": 213,
	"MessageEncoding": 347, "LastMsgSeqNumProcessed": 369,
	"SignatureLength": 93, "Signature": 89, "CheckSum": 10,
}
TS = "20240101-12:00:00.000"
BOOLS = {"PossDupFlag", "PossResend"}
TIMES = {"SendingTime", "OrigSendingTime"}

PRELUDE = """// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
// Auto-generated {kind} tests. Do not edit by hand.
// Class: {kind} ({version})

#include <gtest/gtest.h>

#include <array>
#include <string>

#include <{version}/messages/{kind}.h>

namespace {{

std::string soh(std::string s) {{
	for (auto &c : s) {{
		if (c == '|') {{ c = '\\x01'; }}
	}}
	return s;
}}

bool decodeText(auto &obj, const std::string &text) {{
	const std::string s = soh(text);
	const char *p = s.data();
	return obj.decode(p, s.data() + s.size());
}}

}} // namespace
"""


def _names(cpp: str):
	seen = []
	for n in re.findall(r"case field_id::(\w+):", cpp):
		if n in TAGS and n not in seen:
			seen.append(n)
	return seen


def _value(name):
	if name in BOOLS:
		return "Y"
	if name in TIMES:
		return TS
	return "1" if name in ("BodyLength", "SecureDataLen", "MsgSeqNum", "XmlDataLen", "LastMsgSeqNumProcessed", "SignatureLength") else "A"


def _header(version, cpp):
	ns = NS[version]
	names = _names(cpp)
	full = "".join(f"{TAGS[n]}={_value(n)}|" for n in names)
	has_hops = "NoHops" in cpp
	suite = f"{ns}_HeaderGenTest"
	L = [PRELUDE.format(kind="Header", version=version), f"using {ns}::messages::Header;", ""]
	L += [
		f"TEST({suite}, DecodeAllFieldsEncodeAndReset) {{",
		"    Header h;",
		f'    EXPECT_TRUE(decodeText(h, "{full}"));',
		"    EXPECT_TRUE(h.checkRequired());",
		"    EXPECT_GT(h.compute_buffer_size(), 0u);",
		"    std::array<char, 8192> buf{};",
		"    EXPECT_GT(h.encode(buf.data(), true) - buf.data(), 0);",
		"    EXPECT_GT(h.encode(buf.data(), false) - buf.data(), 0);",
	]
	for n in names:
		if n in ("BeginString", "BodyLength", "MsgType"):
			continue
		L.append(f"    EXPECT_TRUE(h.has{n}());")
	L += ["    h.reset();", "    EXPECT_FALSE(h.checkRequired());"]
	for n in names:
		if n in ("BeginString", "BodyLength", "MsgType"):
			continue
		L.append(f"    EXPECT_FALSE(h.has{n}());")
	L += ["}", ""]
	L += [
		f"TEST({suite}, EmptyInputIsOkButNotComplete) {{",
		"    Header h;",
		'    EXPECT_TRUE(decodeText(h, ""));',
		"    EXPECT_FALSE(h.checkRequired());",
		"    std::array<char, 8192> buf{};",
		"    EXPECT_GE(h.encode(buf.data()), buf.data());",
		"}", "",
		f"TEST({suite}, RejectsMalformedTag) {{",
		"    Header h;",
		'    EXPECT_FALSE(decodeText(h, "1a=1|"));',
		"}", "",
		f"TEST({suite}, RejectsMissingEquals) {{",
		"    Header h;",
		'    EXPECT_FALSE(decodeText(h, "123"));',
		"}", "",
		f"TEST({suite}, StopsAtUnknownTag) {{",
		"    Header h;",
		'    const std::string s = soh("49=A|99999=1|56=B|");',
		"    const char *p = s.data();",
		"    EXPECT_TRUE(h.decode(p, s.data() + s.size()));",
		"    EXPECT_EQ(p, s.data() + 5);",
		"    EXPECT_TRUE(h.hasSenderCompID());",
		"    EXPECT_FALSE(h.hasTargetCompID());",
		"}", "",
		f"TEST({suite}, SetFieldUnknownTagReturnsFalse) {{",
		"    Header h;",
		'    const char v[] = "1";',
		"    EXPECT_FALSE(h.setField(99999, v, v + 1));",
		"    EXPECT_TRUE(h.setField(49, v, v + 1));",
		"}", "",
	]
	if has_hops:
		L += [
			f"TEST({suite}, HopsGroupDecodeEncodeAndReset) {{",
			"    Header h;",
			f'    EXPECT_TRUE(decodeText(h, "49=A|56=B|627=2|628=H1|629={TS}|630=7|628=H2|"));',
			"    (void)h.checkRequired();",
			"    std::array<char, 8192> buf{};",
			"    EXPECT_GT(h.encode(buf.data(), true) - buf.data(), 0);",
			"    EXPECT_GT(h.encode(buf.data(), false) - buf.data(), 0);",
			"    const std::size_t withHops = h.compute_buffer_size();",
			"    h.reset();",
			"    EXPECT_LT(h.compute_buffer_size(), withHops);",
			"}", "",
			f"TEST({suite}, HopsGroupRejectsBadEntry) {{",
			"    Header h;",
			'    EXPECT_FALSE(decodeText(h, "627=1|6x=1|"));',
			"}", "",
			f"TEST({suite}, HopsCheckRequiredLoop) {{",
			"    Header h;",
			f'    EXPECT_TRUE(decodeText(h, "{full}627=1|628=H1|"));',
			"    (void)h.checkRequired();",
			f'    EXPECT_TRUE(decodeText(h, "{full}627=2|628=H1|629={TS}|630=7|628=H2|"));',
			"    (void)h.checkRequired();",
			"    Header empty;",
			f'    EXPECT_TRUE(decodeText(empty, "627=1|628=H1|"));',
			"    EXPECT_FALSE(empty.checkRequired());",
			"}", "",
			f"TEST({suite}, HopsEntryVariants) {{",
			"    std::array<char, 8192> buf{};",
			"    {",
			"        Header h;",
			'        EXPECT_TRUE(decodeText(h, "627=2|628=A|628=B|"));',
			"        EXPECT_GT(h.encode(buf.data()) - buf.data(), 0);",
			"    }",
			"    {",
			"        Header h;",
			'        EXPECT_FALSE(decodeText(h, "627=1|99999=1|"));',
			"    }",
			"    {",
			"        Header h;",
			'        EXPECT_FALSE(decodeText(h, "627=1|628"));',
			"    }",
			"    {",
			"        Header h;",
			'        EXPECT_TRUE(decodeText(h, "627=0|"));',
			"        EXPECT_GT(h.compute_buffer_size(), 0u);",
			"    }",
			"}", "",
			f"TEST({suite}, HopsEntryResetClearsFields) {{",
			"    Header h;",
			'    ASSERT_TRUE(decodeText(h, "627=1|628=H1|"));',
			"    ASSERT_EQ(h.getRefNoHopsGroup().size(), 1u);",
			"    auto &entry = h.getRefNoHopsGroup().front();",
			"    EXPECT_TRUE(entry.hasHopCompID());",
			"    entry.reset();",
			"    EXPECT_FALSE(entry.hasHopCompID());",
			"    EXPECT_FALSE(entry.hasHopSendingTime());",
			"    EXPECT_FALSE(entry.hasHopRefID());",
			"}", "",
		]
	return "\n".join(L)


def _trailer(version):
	ns = NS[version]
	suite = f"{ns}_TrailerGenTest"
	L = [PRELUDE.format(kind="Trailer", version=version), f"using {ns}::messages::Trailer;", ""]
	L += [
		f"TEST({suite}, DecodeEncodeAndReset) {{",
		"    Trailer t;",
		'    EXPECT_TRUE(decodeText(t, "93=1|89=A|10=123|"));',
		"    EXPECT_TRUE(t.hasSignatureLength());",
		"    EXPECT_TRUE(t.hasSignature());",
		"    EXPECT_TRUE(t.hasCheckSum());",
		"    (void)t.checkRequired();",
		"    std::array<char, 256> buf{};",
		"    EXPECT_GT(t.encode(buf.data()) - buf.data(), 0);",
		"    t.reset();",
		"    EXPECT_FALSE(t.hasSignature());",
		"    EXPECT_FALSE(t.hasCheckSum());",
		"    EXPECT_EQ(t.encode(buf.data()), buf.data());",
		"}", "",
		f"TEST({suite}, EmptyAndUnknownAndMalformed) {{",
		"    Trailer t;",
		'    EXPECT_TRUE(decodeText(t, ""));',
		"    (void)t.checkRequired();",
		'    EXPECT_TRUE(decodeText(t, "99999=1|"));',
		'    EXPECT_FALSE(decodeText(t, "1a=1|"));',
		'    EXPECT_FALSE(decodeText(t, "123"));',
		"    const char v[] = \"1\";",
		"    EXPECT_FALSE(t.setField(99999, v, v + 1));",
		"}", "",
	]
	return "\n".join(L)


def generate_version(v):
	cpp = (REPO_ROOT / "src/engine/cpp" / v / "messages/Header.cpp").read_text(encoding="utf-8")
	out = REPO_ROOT / "tests/engine" / v / "messages"
	out.mkdir(parents=True, exist_ok=True)
	(out / "Header_tests.cpp").write_text(_header(v, cpp), encoding="utf-8")
	(out / "Trailer_tests.cpp").write_text(_trailer(v), encoding="utf-8")
	print(f"[ok] {out}")


def main(argv):
	for v in (argv or list(NS)):
		generate_version(v)


if __name__ == "__main__":
	main(sys.argv[1:])
