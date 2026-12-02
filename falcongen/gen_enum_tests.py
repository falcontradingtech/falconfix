# -*- coding: utf-8 -*-
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
Generate tests/engine/<FIX_VERSION>/utils/enums_tests.cpp covering every
to_cstr / parse_* / to_string_* helper in src/engine/include/<FIX_VERSION>/core/enums.h.

Usage:
	python gen_enum_tests.py FIX4.4 [FIX4.3 ...]
"""

import re
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent

_TO_CSTR_RE = re.compile(r"to_cstr\((\w+) v\) noexcept \{(.*?)\n\}", re.S)
_CASE_RE = re.compile(r"case \w+::(\w+)\s*:")
_PARSE_RE = re.compile(r"inline bool parse_(\w+)\(const char \*s, (\w+) &out\)")
_MASK_RE = re.compile(r"inline bool parse_(\w+)\(const char \*s, (\w+Mask) &out\) noexcept \{(.*?)\n\}", re.S)
_MASK_CHAR_RE = re.compile(r"case '(.)':")
_TO_STRING_RE = re.compile(r"inline const char \*to_string_(\w+)\((\w+Mask) m, char \*buf, std::size_t cap\)")


def _render(version: str, header: str) -> str:
	ns = "fix" + version.replace("FIX", "").replace(".", "")
	suite = f"{version.replace('.', '_')}_EnumsTest"
	scalar_parse = {name: typ for name, typ in _PARSE_RE.findall(header) if not typ.endswith("Mask")}
	lines = [
		"// SPDX-License-Identifier: MIT",
		"// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo",
		"// Auto-generated enum helper tests. Do not edit by hand.",
		f"// Header: {version}/core/enums.h",
		"",
		"#include <gtest/gtest.h>",
		"",
		"#include <cstring>",
		"",
		f"#include <{version}/core/enums.h>",
		f"#include <{version}/samples/fix_messages.h>",
		"",
		f"using namespace {ns}::enums;",
		"",
	]
	for typ, body in _TO_CSTR_RE.findall(header):
		values = [v for v in _CASE_RE.findall(body)]
		if not values:
			continue
		lines.append(f"TEST({suite}, RoundTrips_{typ}) {{")
		lines.append(f"    const {typ} values[] = {{")
		for v in values:
			lines.append(f"        {typ}::{v},")
		lines.append("    };")
		lines.append("    for (const auto v : values) {")
		lines.append("        const char *s = to_cstr(v);")
		lines.append("        ASSERT_NE(s, nullptr);")
		if typ == "MsgType":
			lines.append("        MsgType out{};")
			lines.append("        if (*s != '\\0') {")
			lines.append("            EXPECT_TRUE(parse_MsgType(s, s + std::strlen(s), out));")
			lines.append("            EXPECT_EQ(out, v);")
			lines.append("        }")
			lines.append("    }")
			lines.append("    MsgType out{};")
			lines.append("    EXPECT_FALSE(parse_MsgType(nullptr, nullptr, out));")
			lines.append("    const char bad[] = \"~~~~~~~~~\";")
			lines.append("    for (std::size_t n = 1; n < sizeof(bad); ++n) {")
			lines.append("        EXPECT_FALSE(parse_MsgType(bad, bad + n, out));")
			lines.append("    }")
		elif typ in scalar_parse:
			lines.append(f"        {typ} out{{}};")
			lines.append("        if (*s != '\\0') {")
			lines.append(f"            EXPECT_TRUE(parse_{typ}(s, out));")
			lines.append("            EXPECT_EQ(out, v);")
			lines.append("        }")
			lines.append("    }")
			lines.append(f"    {typ} out{{}};")
			lines.append(f"    EXPECT_FALSE(parse_{typ}(nullptr, out));")
			lines.append(f"    EXPECT_FALSE(parse_{typ}(\"~~~\", out));")
		else:
			lines.append("    }")
		lines.append(f"    EXPECT_STREQ(to_cstr(static_cast<{typ}>(0xFF)), \"\");")
		lines.append("}")
		lines.append("")
	to_string = {name: mask for name, mask in _TO_STRING_RE.findall(header)}
	for name, mask, body in _MASK_RE.findall(header):
		chars = "".join(dict.fromkeys(_MASK_CHAR_RE.findall(body)))
		lines.append(f"TEST({suite}, MaskHelpers_{name}) {{")
		lines.append(f"    {mask} m = 0;")
		lines.append(f"    EXPECT_FALSE(parse_{name}(nullptr, m));")
		lines.append(f"    ASSERT_TRUE(parse_{name}(\" {chars}~\", m));")
		lines.append("    EXPECT_NE(m, 0u);")
		if name in to_string:
			lines.append("    char buf[512];")
			lines.append(f"    ASSERT_NE(to_string_{name}(m, buf, sizeof(buf)), nullptr);")
			lines.append(f"    {mask} back = 0;")
			lines.append(f"    ASSERT_TRUE(parse_{name}(buf, back));")
			lines.append("    EXPECT_EQ(back, m);")
			lines.append(f"    (void)to_string_{name}(0, buf, sizeof(buf));")
			lines.append("    EXPECT_STREQ(buf, \"\");")
			lines.append(f"    (void)to_string_{name}(m, buf, 2);")
		lines.append("}")
		lines.append("")
	lines.append(f"TEST({suite}, SampleMapMissingKeyReturnsEmpty) {{")
	lines.append(f"    EXPECT_TRUE({ns}::samples::map_samples[\"__missing_sample__\"].empty());")
	lines.append("}")
	lines.append("")
	return "\n".join(lines)


def generate(version: str) -> Path:
	header = (REPO_ROOT / "src" / "engine" / "include" / version / "core" / "enums.h").read_text(encoding="utf-8")
	out = REPO_ROOT / 'tests' / 'engine' / version / 'utils' / 'enums_tests.cpp'
	content = _render(version, header)
	if not out.exists() or out.read_text(encoding="utf-8") != content:
		out.write_text(content, encoding="utf-8")
		print(f"[ok] {out}")
	else:
		print(f"[unchanged] {out}")
	return out


if __name__ == "__main__":
	for v in sys.argv[1:]:
		generate(v)
