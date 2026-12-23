# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
Decodes and encodes every sample message and expects the same bytes: <tests>/<FIX_VERSION>/roundtrip.cpp.
"""

from __future__ import annotations

from pathlib import Path
import re

from code.common import normalize_version_string


def _namespace_from_fix_version(fix_version: str) -> str:
    compact = fix_version.upper().replace("FIX", "").replace(".", "")
    return f"fix{compact.lower()}"


def _suite_name_from_fix_version(fix_version: str) -> str:
    safe = re.sub(r"[^A-Za-z0-9]+", "_", fix_version)
    return f"RoundTrip_{safe}"


def _parse_sample_names(samples_header: Path) -> list[str]:
    content = samples_header.read_text(encoding="utf-8")
    names = re.findall(r'SamplePair\{"([A-Za-z0-9_]+)"\s*,', content)

    seen = set()
    out = []
    for name in names:
        if name in seen:
            continue
        seen.add(name)
        out.append(name)

    return out


def _render_roundtrip_cpp(fix_version: str, namespace: str, suite_name: str, message_names: list[str]) -> str:
    include_root = normalize_version_string(fix_version)
    lines: list[str] = []
    lines.append("// SPDX-License-Identifier: MIT")
    lines.append("// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo")
    lines.append("// Auto-generated roundtrip tests. Do not edit by hand.")
    lines.append(f"// FIX version: {fix_version}")
    lines.append("")
    lines.append("#include <gtest/gtest.h>")
    lines.append("")
    lines.append("#include <string_view>")
    lines.append("#include <type_traits>")
    lines.append("#include <utility>")
    lines.append("")
    lines.append(f"#include <{include_root}/utils/all_messages.h>")
    lines.append(f"#include <{include_root}/samples/fix_messages.h>")
    lines.append("")
    lines.append("#include <utils/error_codes.h>")
    lines.append("#include <utils/fast_buffer.h>")
    lines.append("")
    lines.append("template <typename MsgT>")
    lines.append("inline void runRoundTripFor() {}")
    lines.append("")
    lines.append("namespace {")
    lines.append("")
    lines.append("template<typename T, typename = void>")
    lines.append("struct has_set_string : std::false_type {};")
    lines.append("")
    lines.append("template<typename T>")
    lines.append("struct has_set_string<T, std::void_t<decltype(std::declval<T&>().setString(std::declval<std::string_view>()))>> : std::true_type {};")
    lines.append("")
    lines.append("template<typename T, typename = void>")
    lines.append("struct has_to_string : std::false_type {};")
    lines.append("")
    lines.append("template<typename T>")
    lines.append("struct has_to_string<T, std::void_t<decltype(std::declval<const T&>().toString(std::declval<falconfix::FastBuffer&>()))>> : std::true_type {};")
    lines.append("")
    lines.append("template<typename MsgT>")
    lines.append("void runRoundTripFor(std::string_view sample_name) {")
    lines.append("    if constexpr (!has_set_string<MsgT>::value || !has_to_string<MsgT>::value) {")
    lines.append("        GTEST_SKIP() << \"roundtrip unsupported for this message API\";")
    lines.append("    }")
    lines.append("    else {")
    lines.append(f"    const std::string_view fixraw = {namespace}::samples::map_samples[sample_name];")
    lines.append("    ASSERT_FALSE(fixraw.empty()) << \"missing sample for \" << sample_name;")
    lines.append("")
    lines.append("    MsgT msg;")
    lines.append("    const auto decode_rc = msg.setString(fixraw);")
    lines.append("    ASSERT_TRUE(decode_rc.ok())")
    lines.append("        << \"decode failed err=\" << decode_rc.code")
    lines.append("        << \" (\" << falconfix::errors::error_message(decode_rc) << \")\";")
    lines.append("")
    lines.append("    falconfix::FastBuffer outbuf;")
    lines.append("    const auto encode_rc = msg.toString(outbuf);")
    lines.append("    ASSERT_TRUE(encode_rc.ok())")
    lines.append("        << \"encode failed err=\" << encode_rc.code")
    lines.append("        << \" (\" << falconfix::errors::error_message(encode_rc) << \")\";")
    lines.append("    ASSERT_EQ(outbuf.view(), fixraw) << \"Roundtrip mismatch\";")
    lines.append("    }")
    lines.append("}")
    lines.append("")
    lines.append("")
    lines.append("} // namespace")
    lines.append("")
    for message in message_names:
        lines.append(f"TEST({suite_name}, {message}_MatchesGeneratedSample) {{")
        lines.append(f"    runRoundTripFor<{namespace}::messages::{message}>(\"{message}\");")
        lines.append("}")
        lines.append("")
    return "\n".join(lines)


def generate(engine_dir: Path, version_dir: Path, fix_version: str) -> None:
    samples_header = engine_dir / "include" / fix_version / "samples" / "fix_messages.h"
    message_names = _parse_sample_names(samples_header)
    if not message_names:
        raise RuntimeError(f"No sample entries found in: {samples_header}")

    content = _render_roundtrip_cpp(
        fix_version, _namespace_from_fix_version(fix_version), _suite_name_from_fix_version(fix_version), message_names
    )
    version_dir.mkdir(parents=True, exist_ok=True)
    content = re.sub(r"^(?: {4})+", lambda spaces: "\t" * (len(spaces[0]) // 4), content, flags=re.MULTILINE)
    (version_dir / "roundtrip.cpp").write_text(content + "\n", encoding="utf-8")
    print(f"[ok] roundtrip tests {fix_version}: {len(message_names)} cases")
