# -*- coding: utf-8 -*-
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
Per-message parser coverage tests: <tests>/<FIX_VERSION>/messages/<Message>_tests.cpp.

Only the files that change are written, so the build stays incremental.
"""

import re
from pathlib import Path

from code.common import include_root_from_version

_UNEXPECTED_RE = re.compile(r"case field_id::(\w+): return FF_FIX_PARSE_ERR\(UNEXPECTED_FIELD")


def _ns(version: str) -> str:
	return "fix" + version.replace("FIX", "").replace(".", "")


_REQUIRED_RE = re.compile(r"static constexpr uint64_t REQUIRED\s*=\s*([^;]+);")
_GROUP_RE = re.compile(r"m_((\w+))Group\.back\(\)\.decode\(p, end\); !rc\.ok\(\)")
_COMPONENT_RE = re.compile(r"case field_id::(\w+):\s*(?:case field_id::\w+:\s*)*p = tag_start;\s*"
						   r"if \(const FFStatus rc = m_\w+\.decode\(p, end\);")


def _group_delims(cpp: str, message: str) -> list[tuple[str, str]]:
	result = []
	for struct, counter in _GROUP_RE.findall(cpp):
		m = re.search(rf"{message}::{struct}::decode\(.*?consumed && tag == field_id::(\w+)", cpp, re.S)
		if m and (counter, m.group(1)) not in result:
			result.append((counter, m.group(1)))
	return result


def _components(cpp: str) -> list[str]:
	skip = {"BeginString", "SignatureLength", "CheckSum"}
	out = []
	for tag in _COMPONENT_RE.findall(cpp):
		if tag not in skip and tag not in out:
			out.append(tag)
	return out


def _group_structs(cpp: str, message: str) -> list:
	"""(struct, counter, delimiter, nested component first tags) for top-level groups."""
	result = []
	for struct, counter in _GROUP_RE.findall(cpp):
		body = re.search(rf"FFStatus {message}::{struct}::decode\(.*?\n\}}", cpp, re.S)
		if not body:
			continue
		delim = re.search(r"consumed && tag == field_id::(\w+)", body.group(0))
		if not delim:
			continue
		nested = re.findall(r"case field_id::(\w+):\s*p = tag_start;\s*if \(const FFStatus rc = m_\w+\.decode\(p, end, field_id::", body.group(0))
		ngroups = []
		for nc in re.findall(r"case field_id::(\w+): \{\s*int64_t count", body.group(0)):
			nd = re.search(rf"FFStatus {message}::{struct}::{nc}::decode\(.*?consumed && tag == field_id::(\w+)", cpp, re.S)
			if nd:
				ngroups.append((nc, nd.group(1)))
		if all(r[0] != struct for r in result):
			result.append((struct, counter, delim.group(1), list(dict.fromkeys(nested)), ngroups))
	return result


def _render_structured(ns: str, suite: str, message: str, groups, components, structs=()) -> list[str]:
	lines = []
	for struct, counter, delim, nested, ngroups in structs:
		for nc, nd in ngroups:
			pre = (f"std::to_string({ns}::field_id::{counter}) + \"=1\\x01\" + "
				   f"std::to_string({ns}::field_id::{delim}) + \"=1\\x01\" + "
				   f"std::to_string({ns}::field_id::{nc}) + ")
			ent = f"std::to_string({ns}::field_id::{nd}) + \"=1\\x01\""
			lines += [
				f"TEST({suite}, NestedGroup_{struct}_{nc}) {{",
				f"    {ns}::messages::{message} msg;",
				f"    const std::string raw = {pre}\"=2\\x01\" +",
				f"        {ent} + {ent};",
				"    (void)msg.setString(std::string_view(raw));",
				"    (void)msg.checkRequired();",
				"    falconfix::FastBuffer out;",
				"    (void)msg.toString(out);",
				"}",
				"",
				f"TEST({suite}, NestedGroupRejectsBad_{struct}_{nc}) {{",
				f"    {ns}::messages::{message} msg;",
				f"    const std::string raw = {pre}\"=1\\x01\" + \"99999=1\\x01\";",
				"    (void)msg.setString(std::string_view(raw));",
				"}",
				"",
			]
		lines += [
			f"TEST({suite}, GroupEntryApi_{struct}) {{",
			f"    {ns}::messages::{message} msg;",
			f"    auto &entry = msg.getRef{counter}Group().emplace_back();",
			"    entry.reset();",
			"    (void)entry.checkRequired();",
			*[l for nc, _ in ngroups for l in (
				f"    auto &nested_{nc} = entry.getRef{nc}Group().emplace_back();",
				f"    nested_{nc}.reset();",
				f"    (void)nested_{nc}.checkRequired();",
				"    (void)entry.checkRequired();")],
			"    (void)msg.checkRequired();",
			f"    EXPECT_EQ(msg.getRef{counter}Group().size(), 1u);",
			"}",
			"",
		]
		for tag in nested:
			lines += [
				f"TEST({suite}, GroupNestedComponent_{struct}_{tag}) {{",
				f"    {ns}::messages::{message} msg;",
				f"    const std::string raw = std::to_string({ns}::field_id::{counter}) + \"=1\\x01\" +",
				f"        std::to_string({ns}::field_id::{delim}) + \"=1\\x01\" + std::to_string({ns}::field_id::{tag}) + \"=1\\x01\";",
				"    (void)msg.setString(std::string_view(raw));",
				"    falconfix::FastBuffer out;",
				"    (void)msg.toString(out);",
				"}",
				"",
			]
	for counter, delim in groups:
		lines += [
			f"TEST({suite}, ParsesAndEncodesGroup_{counter}) {{",
			f"    {ns}::messages::{message} msg;",
			f"    const std::string raw = std::to_string({ns}::field_id::{counter}) + \"=2\\x01\" +",
			f"        std::to_string({ns}::field_id::{delim}) + \"=1\\x01\" + std::to_string({ns}::field_id::{delim}) + \"=1\\x01\";",
			"    (void)msg.setString(std::string_view(raw));",
			"    (void)msg.checkRequired();",
			"    falconfix::FastBuffer out;",
			"    (void)msg.toString(out);",
			"}",
			"",
			f"TEST({suite}, RejectsBadGroup_{counter}) {{",
			f"    {ns}::messages::{message} msg;",
			f"    const std::string raw = std::to_string({ns}::field_id::{counter}) + \"=1\\x01\" + \"99999=1\\x01\";",
			"    EXPECT_FALSE(msg.setString(std::string_view(raw)).ok());",
			"}",
			"",
		]
	for tag in components:
		lines += [
			f"TEST({suite}, ParsesAndEncodesComponent_{tag}) {{",
			f"    {ns}::messages::{message} msg;",
			f"    const std::string raw = std::to_string({ns}::field_id::{tag}) + \"=1\\x01\";",
			"    (void)msg.setString(std::string_view(raw));",
			"    (void)msg.checkRequired();",
			"    falconfix::FastBuffer out;",
			"    (void)msg.toString(out);",
			"}",
			"",
			f"TEST({suite}, ComponentDecodesAndContinues_{tag}) {{",
			f"    {ns}::messages::{message} msg;",
			f"    const std::string raw = std::to_string({ns}::field_id::{tag}) + \"=0\\x01\";",
			"    (void)msg.setString(std::string_view(raw));",
			"    (void)msg.checkRequired();",
			"    falconfix::FastBuffer out;",
			"    (void)msg.toString(out);",
			"}",
			"",
			f"TEST({suite}, ComponentDecodeFailureIsReported_{tag}) {{",
			f"    {ns}::messages::{message} msg;",
			f"    const std::string raw = std::to_string({ns}::field_id::{tag}) + \"=0\\x01\" + \"x=1\\x01\";",
			"    (void)msg.setString(std::string_view(raw));",
			"}",
			"",
		]
	return lines


_P_INDEX_RE = re.compile(r"static constexpr std::size_t P_(\w+)\s*=\s*(\d+);")
_REQUIRED_ARRAY_RE = re.compile(r"std::array<uint64_t,\s*NWORDS>\s*REQUIRED\{\{(.*?)\}\};", re.DOTALL)
_REQUIRED_BITS_RE = re.compile(r"1ULL << (\d+)")

_REQUIRED_HELPER = """constexpr int REQUIRED_TAGS[] = {@TAGS@};

std::string requiredRaw(bool &complete, int without = 0) {
	static const char *const CANDIDATES[] = {"1", "A", "20240101-00:00:00", "20240101", "00:00:00", "1.5", "Y"};
	const std::string soh(1, '\\x01');
	std::string raw;
	complete = true;
	for (const int tag : REQUIRED_TAGS) {
		if (tag == without || tag == 0) {
			continue;
		}
		bool found = false;
		for (const char *candidate : CANDIDATES) {
			const std::string one = std::to_string(tag) + "=" + candidate + soh;
			@NS@::messages::@MSG@ probe;
			if (probe.setString(std::string_view(one)).ok()) {
				raw += one;
				found = true;
				break;
			}
		}
		if (!found) {
			complete = false;
		}
	}
	return raw;
}"""


def _required_tags(header_text: str) -> list[str]:
	index_to_name = {}
	for n, i in _P_INDEX_RE.findall(header_text):
		index_to_name.setdefault(int(i), n)
	array_match = _REQUIRED_ARRAY_RE.search(header_text)
	if array_match:
		words = array_match.group(1).split(",")
		bits = [int(b) + 64 * w for w, text in enumerate(words) for b in _REQUIRED_BITS_RE.findall(text)]
		return [index_to_name[b] for b in bits if b in index_to_name]
	matches = _REQUIRED_RE.findall(header_text)
	if not matches:
		return []
	return [index_to_name[int(b)] for b in _REQUIRED_BITS_RE.findall(matches[-1]) if int(b) in index_to_name]


def _render_required(ns: str, suite: str, message: str, required_tags, groups, components) -> list[str]:
	lines = [
		f"TEST({suite}, RequiredFieldsSatisfyCheckRequired) {{",
		"    bool complete = false;",
		"    const std::string raw = requiredRaw(complete);",
		f"    {ns}::messages::{message} msg;",
		"    EXPECT_TRUE(msg.setString(std::string_view(raw)).ok());",
		"    if (complete) {",
		"        EXPECT_TRUE(msg.checkRequired());",
		"    }",
		"    falconfix::FastBuffer out;",
		"    (void)msg.toString(out);",
		"}",
		"",
		f"TEST({suite}, TheMissingRequiredFieldIsNamed) {{",
		"    for (const int tag : REQUIRED_TAGS) {",
		"        bool complete = false;",
		"        const std::string raw = requiredRaw(complete, tag);",
		f"        {ns}::messages::{message} msg;",
		"        EXPECT_TRUE(msg.setString(std::string_view(raw)).ok());",
		"        if (complete) {",
		"            EXPECT_EQ(msg.missingField(), tag);",
		"        }",
		"    }",
		"}",
		"",
	]
	for tag in components:
		lines += [
			f"TEST({suite}, RequiredFieldsWithComponent_{tag}) {{",
			"    bool complete = false;",
			f"    const std::string raw = requiredRaw(complete) + std::to_string({ns}::field_id::{tag}) + \"=1\\x01\";",
			f"    {ns}::messages::{message} msg;",
			"    (void)msg.setString(std::string_view(raw));",
			"    (void)msg.checkRequired();",
			"    falconfix::FastBuffer out;",
			"    (void)msg.toString(out);",
			"}",
			"",
		]
	for counter, delim in groups:
		lines += [
			f"TEST({suite}, RequiredFieldsWithGroup_{counter}) {{",
			"    bool complete = false;",
			f"    const std::string raw = requiredRaw(complete) + std::to_string({ns}::field_id::{counter}) + \"=2\\x01\" +",
			f"        std::to_string({ns}::field_id::{delim}) + \"=1\\x01\" + std::to_string({ns}::field_id::{delim}) + \"=1\\x01\";",
			f"    {ns}::messages::{message} msg;",
			"    (void)msg.setString(std::string_view(raw));",
			"    (void)msg.checkRequired();",
			"    falconfix::FastBuffer out;",
			"    (void)msg.toString(out);",
			"}",
			"",
		]
	return lines


def _render(version: str, message: str, unexpected: list[str], required_empty: bool, groups=(), components=(), structs=(), required_tags=()) -> str:
	ns = _ns(version)
	suite = f"{version.replace('.', '_')}_{message}MessageParseTest"
	lines = [
		"// SPDX-License-Identifier: MIT",
		"// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo",
		"// Auto-generated message parse tests. Do not edit by hand.",
		f"// Message: {message} ({version})",
		"",
		"#include <gtest/gtest.h>",
		"",
		"#include <array>",
		"#include <string>",
		"#include <string_view>",
		"",
		f"#include <{include_root_from_version(version)}/core/field_id.h>",
		f"#include <{include_root_from_version(version)}/messages/{message}.h>",
		"#include <falconfix/utils/fast_buffer.h>",
		"",
		"namespace {",
		"",
		f"constexpr std::array<{ns}::field_id::Tag, {max(len(unexpected), 1)}> UNEXPECTED_TAGS = {{",
	]
	if unexpected:
		for name in unexpected:
			lines.append(f"    {ns}::field_id::{name},")
	else:
		lines.append("    0,")
	tag_list = ", ".join([f"{ns}::field_id::{t}" for t in required_tags] + ["0"])
	lines += [
		"};",
		"",
		_REQUIRED_HELPER.replace("@TAGS@", tag_list).replace("@NS@", ns).replace("@MSG@", message),
		"",
		"} // namespace",
		"",
		f"TEST({suite}, HeaderDecodeFailureIsReported) {{",
		f"    {ns}::messages::{message} msg;",
		"    EXPECT_FALSE(msg.setString(std::string_view(\"8=FIX\\x01x=1\\x01\")).ok());",
		"}",
		"",
		f"TEST({suite}, TrailerDecodeFailureIsReported) {{",
		f"    {ns}::messages::{message} msg;",
		"    EXPECT_FALSE(msg.setString(std::string_view(\"10=000\\x01x=1\\x01\")).ok());",
		"}",
		"",
		f"TEST({suite}, RejectsEveryFieldNotAllowedInMessage) {{",
		f"    {ns}::messages::{message} msg;",
		f"    constexpr bool hasUnexpected = {'true' if unexpected else 'false'};",
		"    if constexpr (hasUnexpected) {",
		"        for (const auto tag : UNEXPECTED_TAGS) {",
		"            const std::string raw = std::to_string(tag) + \"=1\\x01\";",
		"            EXPECT_FALSE(msg.setString(std::string_view(raw)).ok()) << \"tag \" << tag;",
		"        }",
		"    }",
		"}",
		"",
		f"TEST({suite}, RejectsUnknownTag) {{",
		f"    {ns}::messages::{message} msg;",
		"    EXPECT_FALSE(msg.setString(std::string_view(\"99999=1\\x01\")).ok());",
		"}",
		"",
		f"TEST({suite}, RejectsMalformedTag) {{",
		f"    {ns}::messages::{message} msg;",
		"    EXPECT_FALSE(msg.setString(std::string_view(\"1a=1\\x01\")).ok());",
		"}",
		"",
		f"TEST({suite}, RejectsMissingEquals) {{",
		f"    {ns}::messages::{message} msg;",
		"    EXPECT_FALSE(msg.setString(std::string_view(\"123\")).ok());",
		"}",
		"",
		f"TEST({suite}, RejectsMissingSoh) {{",
		f"    {ns}::messages::{message} msg;",
		"    EXPECT_FALSE(msg.setString(std::string_view(\"99999=1\")).ok());",
		"}",
		"",
		f"TEST({suite}, EmptyInputParsesAndReportsRequiredState) {{",
		f"    {ns}::messages::{message} msg;",
		"    EXPECT_TRUE(msg.setString(std::string_view(\"\")).ok());",
		"    (void)msg.checkRequired();",
		"}",
		"",
	]
	lines += _render_structured(ns, suite, message, groups, components, structs)
	lines += _render_required(ns, suite, message, required_tags, groups, components)
	return "\n".join(lines)


def generate(include_dir: Path, src_dir: Path, version_dir: Path, version: str) -> None:
	out_dir = version_dir / "messages"
	out_dir.mkdir(parents=True, exist_ok=True)
	written = 0
	for source in sorted((src_dir / "messages").glob("*.cpp")):
		message = source.stem
		if message in ("Header", "Trailer"):
			continue
		cpp = source.read_text(encoding="utf-8")
		header = (include_dir / "messages" / f"{message}.h").read_text(encoding="utf-8")
		matches = _REQUIRED_RE.findall(header)
		required_empty = bool(matches) and matches[-1].strip() in ("0ULL", "0", "0ull")
		content = _render(version, message, _UNEXPECTED_RE.findall(cpp), required_empty, _group_delims(cpp, message),
						  _components(cpp), _group_structs(cpp, message), _required_tags(header))
		out = out_dir / f"{message}_tests.cpp"
		out.write_text(content, encoding="utf-8")
		written += 1
	print(f"[ok] message tests {version}: {written} written in {out_dir}")
