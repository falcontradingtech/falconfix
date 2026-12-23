# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
generator_codec.py
-------------------------------------------------------
Generate utility headers required by generated messages:
- utils/serializer.h
- utils/tag_constants.h
- utils/all_messages.h
"""

from pathlib import Path

from code.common import (
    open_generated_file,
    write_autogen_header,
    write_generated_line_header,
)
from code.dictionary import Dictionary


def _tag_constant(number: int) -> tuple[str, str]:
    """The type and the value of the integer whose bytes, from the lowest one, are the text "number="."""
    raw = f"{number}=".encode("ascii")
    size = 4 if len(raw) <= 4 else 8
    if len(raw) > size:
        raise ValueError(f"the tag {number} is too large, the largest one is 9999999")
    return f"uint{size * 8}_t", f"0x{int.from_bytes(raw, 'little'):0{size * 2}x}u{'ll' if size == 8 else ''}"


def _write_serializer_header(path: Path, ns: str, include_root: str):
    with open_generated_file(path, encoding="utf-8") as fh:
        write_generated_line_header(fh)
        fh.write("#pragma once\n\n")
        fh.write("#include <array>\n")
        fh.write("#include <cstdint>\n")
        fh.write(f"#include <{include_root}/core/types.h>\n")
        fh.write(f"using namespace {ns}::types;\n\n")
        fh.write(f"namespace {ns}::serialize {{\n\n")
        fh.write("constexpr char SOH = '\\x01';\n\n")
        fh.write("inline void write_utctimeonly(char *&p, UTCTIMEONLY value, bool includeMilliseconds = true) noexcept {\n")
        fh.write("    const int32_t h = static_cast<int32_t>(value / 10000000);\n")
        fh.write("    const int32_t m = static_cast<int32_t>((value / 100000) % 100);\n")
        fh.write("    const int32_t s = static_cast<int32_t>((value / 1000) % 100);\n")
        fh.write("    const int32_t ms = static_cast<int32_t>(value % 1000);\n")
        fh.write("    p[0] = static_cast<char>('0' + ((h / 10) % 10));\n")
        fh.write("    p[1] = static_cast<char>('0' + (h % 10));\n")
        fh.write("    p[2] = ':';\n")
        fh.write("    p[3] = static_cast<char>('0' + ((m / 10) % 10));\n")
        fh.write("    p[4] = static_cast<char>('0' + (m % 10));\n")
        fh.write("    p[5] = ':';\n")
        fh.write("    p[6] = static_cast<char>('0' + ((s / 10) % 10));\n")
        fh.write("    p[7] = static_cast<char>('0' + (s % 10));\n")
        fh.write("    if (includeMilliseconds) {\n")
        fh.write("        p[8] = '.';\n")
        fh.write("        p[9] = static_cast<char>('0' + ((ms / 100) % 10));\n")
        fh.write("        p[10] = static_cast<char>('0' + ((ms / 10) % 10));\n")
        fh.write("        p[11] = static_cast<char>('0' + (ms % 10));\n")
        fh.write("        p += 12;\n")
        fh.write("        return;\n")
        fh.write("    }\n")
        fh.write("    p += 8;\n")
        fh.write("}\n\n")
        fh.write("template<std::size_t N>\n")
        fh.write("inline void set_presence(std::array<uint64_t, N>& bitmap, std::size_t index) noexcept {\n")
        fh.write("    const std::size_t word = index / 64;\n")
        fh.write("    const std::size_t bit = index % 64;\n")
        fh.write("    bitmap[word] |= (uint64_t(1) << bit);\n")
        fh.write("}\n\n")
        fh.write("template<std::size_t N>\n")
        fh.write("inline void clear_presence(std::array<uint64_t, N>& bitmap, std::size_t index) noexcept {\n")
        fh.write("    const std::size_t word = index / 64;\n")
        fh.write("    const std::size_t bit = index % 64;\n")
        fh.write("    bitmap[word] &= ~(uint64_t(1) << bit);\n")
        fh.write("}\n\n")
        fh.write("template<std::size_t N>\n")
        fh.write("inline bool is_present(const std::array<uint64_t, N>& bitmap, std::size_t index) noexcept {\n")
        fh.write("    const std::size_t word = index / 64;\n")
        fh.write("    const std::size_t bit = index % 64;\n")
        fh.write("    return (bitmap[word] >> bit) & 1;\n")
        fh.write("}\n\n")
        fh.write(f"}} // namespace {ns}::serialize\n")


def _write_tag_constants(path: Path, ns: str, dictionary: Dictionary):
    with open_generated_file(path, encoding="utf-8") as fh:
        write_autogen_header(fh)
        fh.write("#pragma once\n\n")
        fh.write("#include <cstdint>\n\n")
        fh.write(f"namespace {ns}::tag_const {{\n\n")
        for f in dictionary.fields:
            cpp_type, value = _tag_constant(f.number)
            fh.write(f"inline constexpr {cpp_type} {f.name:<36} = {value}; // {f.number}=\n")
        fh.write(f"\n}} // namespace {ns}::tag_const\n")


def _write_all_messages(path: Path, include_root: str, dictionary: Dictionary):
    with open_generated_file(path, encoding="utf-8") as fh:
        write_generated_line_header(fh)
        fh.write("#pragma once\n\n")
        for msg in dictionary.messages:
            fh.write(f"#include <{include_root}/messages/{msg.name}.h>\n")


def generate(codec_dir: Path, utils_dir: Path, dictionary: Dictionary):
    """
    Keep signature compatibility with previous pipeline.
    codec_dir is currently unused; required outputs are under utils_dir.
    """
    _ = codec_dir
    ns = dictionary.namespace
    include_root = dictionary.include_root

    utils_dir.mkdir(parents=True, exist_ok=True)
    _write_serializer_header(utils_dir / "serializer.h", ns, include_root)
    _write_tag_constants(utils_dir / "tag_constants.h", ns, dictionary)
    _write_all_messages(utils_dir / "all_messages.h", include_root, dictionary)
