# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
class_header.py - The declaration of a class: the .h of a message, of the header, of the trailer and of a component.
"""

from code.common import is_string_like
from code.cpp_class import CppClass, Kind, indent


def header_file(cls: CppClass, namespace: str, include_root: str) -> str:
    folder = "components" if cls.in_components else "messages"
    if cls.in_components and cls.groups:
        body = (f"public:\n{indent(_nested_structs(cls))}private:\n{indent(_private(cls))}"
                f"public:\n{indent(_public(cls, namespace))}")
    else:
        body = f"{indent(_private(cls))}public:\n{indent(_public(cls, namespace))}"
    return (f"#pragma once\n\n{_includes(cls, include_root)}\nnamespace {namespace}::{folder} {{\n\n"
            f"class {cls.name} {{\n{body}}};\n\n}} // namespace {namespace}::{folder}\n")


def _includes(cls: CppClass, include_root: str) -> str:
    core = f"#include <{include_root}/core/"
    if cls.in_components:
        out = "#include <array>\n"
        out += "#include <cstddef>\n" if cls.groups else ""
        out += "#include <cstdint>\n#include <string_view>\n"
        out += "#include <utility>\n#include <vector>\n" if cls.groups else ""
        out += "\n#include <falconfix/utils/error_codes.h>\n#include <falconfix/utils/field_codec.h>\n"
        out += f"{core}field_id.h>\n{core}null_fields.h>\n{core}types.h>\n"
        used = _member_components(cls)
    else:
        out = "#include <array>\n#include <cstdint>\n"
        if cls.kind == Kind.MESSAGE:
            out += "#include <string_view>\n#include <falconfix/utils/fast_buffer.h>\n"
        out += "#include <falconfix/utils/error_codes.h>\n#include <falconfix/utils/field_codec.h>\n"
        out += "#include <utility>\n#include <vector>\n" if cls.groups else ""
        out += f"{core}types.h>\n{core}null_fields.h>\n{core}field_id.h>\n"
        if cls.kind == Kind.MESSAGE:
            out += (f"#include <{include_root}/engine/protocol.h>\n#include <{include_root}/messages/Header.h>\n"
                    f"#include <{include_root}/messages/Trailer.h>\n")
        used = {item.name for item in cls.scope.walk() if item.kind == "component"}
    if used:
        out += "\n" + "".join(f"#include <{include_root}/components/{name}.h>\n" for name in sorted(used))
    return out


def _member_components(cls: CppClass) -> set[str]:
    return {item.name for item in cls.components}.union(*(_member_components(group) for group in cls.groups))


def _nested_structs(cls: CppClass) -> str:
    return "".join(
        f"struct {group.name} {{\n{indent(_private(group))}public:\n{indent(_public(group, ''))}}};\n\n"
        for group in cls.groups
    )


# ------------------------------------------------------------
# Constants and members
# ------------------------------------------------------------

def _private(cls: CppClass) -> str:
    structs = _nested_structs(cls)
    if cls.kind == Kind.GROUPS_COMPONENT:
        out = "".join(_bit(group.name, bit) for bit, group in enumerate(cls.groups))
        out += "static constexpr uint64_t REQUIRED = 0ULL;\n"
    else:
        out = "".join(_bit(entry.name, entry.bit) for entry in cls.fields.values())
        if structs and cls.kind in (Kind.MESSAGE, Kind.PART):
            out += "\n" + structs
        out += "\n" + _required(cls)
    out += f"static constexpr std::size_t MAX_ENCODE_SIZE = {cls.max_encode_size};\n\n"
    if cls.kind in (Kind.MESSAGE_GROUP, Kind.COMPONENT_GROUP):
        out += structs
    if cls.kind == Kind.MESSAGE:
        out += "Header m_Header{};\nTrailer m_Trailer{};\n\n"

    for kind, name, _target in cls.items:
        if kind == "field":
            entry = cls.fields[name]
            initial = "" if is_string_like(entry.fix_type) else f"fields::NULL_{entry.fix_type}"
            out += f"types::{entry.cpp_type} m_{name}{{{initial}}};\n"
        elif kind == "component":
            out += f"{_component_type(cls, name)} m_{name}{{}};\n"
        else:
            out += f"std::vector<{name}> m_{name}Group{{}};\n"
    if cls.kind != Kind.GROUPS_COMPONENT:
        out += "\n"
    return out + ("uint64_t m_presence{0};\n\n" if cls.nwords == 1 else
                  "std::array<uint64_t, NWORDS> m_presence{};\n\n")


def _component_type(cls: CppClass, name: str) -> str:
    return name if cls.in_components else f"components::{name}"


def _bit(name: str, bit: int) -> str:
    return f"static constexpr std::size_t P_{name:<28} = {bit};\n"


def _required(cls: CppClass) -> str:
    bits = [entry.bit for entry in cls.fields.values() if entry.required]
    if cls.nwords == 1:
        masks = [f"(1ULL << {bit})" for bit in bits]
        value = "=\n    " + " |\n    ".join(masks) if len(masks) > 1 else "= " + (masks[0] if masks else "0ULL")
        return f"static constexpr uint64_t REQUIRED {value};\n"

    words = [" | ".join(f"(1ULL << {bit % 64})" for bit in bits if bit // 64 == word) or "0ULL"
             for word in range(cls.nwords)]
    return (f"static constexpr std::size_t NWORDS = {cls.nwords};\n"
            "static constexpr std::array<uint64_t, NWORDS> REQUIRED{{\n    " + ",\n    ".join(words) + "\n}};\n"
            "static constexpr std::size_t _presence_word(std::size_t bit) noexcept { return bit / 64; }\n"
            "static constexpr uint64_t _presence_mask(std::size_t bit) noexcept { return 1ULL << (bit % 64); }\n")


# ------------------------------------------------------------
# Interface
# ------------------------------------------------------------

def _public(cls: CppClass, namespace: str) -> str:
    out = ""
    if cls.kind == Kind.MESSAGE:
        is_admin = cls.scope.msgcat == "admin" or cls.name == "BusinessMessageReject"
        out += (f"using Protocol = {namespace}::Protocol;\n"
                "static constexpr falconfix::ProtocolVersion PROTOCOL = Protocol::VERSION;\n"
                f"static constexpr std::string_view MSGTYPE = \"{cls.scope.msgtype}\";\n"
                f"static constexpr bool IS_ADMIN = {'true' if is_admin else 'false'};\n\n")
    out += ("// lifecycle\nvoid reset() noexcept;\n\n"
            "// validation: the tag of the first required field without a value, or 0\n"
            "int32_t missingField() const noexcept;\n"
            "bool checkRequired() const noexcept { return missingField() == 0; }\n\n")
    out += _decode_and_encode(cls) + _compute_buffer_size(cls)
    return out + _accessors(cls) + _mutators(cls) + _presence(cls)


def _decode_and_encode(cls: CppClass) -> str:
    if cls.kind == Kind.MESSAGE:
        out = """// decode
FFStatus setString(const char *&p, const char *end) noexcept;
FFStatus setString(std::string_view sv) noexcept {
    const char *p = sv.data();
    const char *end = p + sv.size();
    return setString(p, end);
}

// encode
FFStatus toString(falconfix::FastBuffer &out, bool includeMilliseconds = true) const noexcept;
"""
    else:
        out = "// decode\nFFStatus decode(const char *&p, const char *end) noexcept;\n"
        if cls.in_components:
            out += "FFStatus decode(const char *&p, const char *end, int32_t stop_tag, bool stop_on_repetition) noexcept;\n"
        out += "\n// encode\nfalconfix::EncodeResult encode(char *p, bool includeMilliseconds = true) const noexcept;\n"
    out += "FFStatus setField(int32_t tag, const char *begin, const char *end) noexcept;\n"
    if cls.kind == Kind.MESSAGE or cls.in_components:
        out += ("inline " if cls.in_components else "") + (
            "FFStatus setField(int32_t tag, std::string_view value) noexcept "
            "{ return setField(tag, value.data(), value.data() + value.size()); }\n")
    return out


def _compute_buffer_size(cls: CppClass) -> str:
    components = [f"m_{item.name}.compute_buffer_size()" for item in cls.components]
    if cls.kind in (Kind.MESSAGE, Kind.PART, Kind.GROUPS_COMPONENT):
        parts = "\n    + m_Header.compute_buffer_size()\n    + m_Trailer.compute_buffer_size()"
        body = f"std::size_t total = MAX_ENCODE_SIZE{parts if cls.kind == Kind.MESSAGE else ''};\n"
        body += "".join(f"for (const auto &entry : m_{group.name}Group) {{ total += entry.compute_buffer_size(); }}\n"
                        for group in cls.groups)
        body += "".join(f"total += {size};\n" for size in components)
        body += "return total;\n"
    elif components or cls.groups:
        groups = [f"([&]() noexcept {{ std::size_t total = 0; for (const auto &item : m_{group.name}Group) "
                  "{ total += item.compute_buffer_size(); } return total; }())" for group in cls.groups]
        body = "return MAX_ENCODE_SIZE" + "".join(f"\n    + {size}" for size in components + groups) + ";\n"
    else:
        return "static constexpr std::size_t compute_buffer_size() noexcept { return MAX_ENCODE_SIZE; }\n\n"
    return f"std::size_t compute_buffer_size() const noexcept {{\n{indent(body)}}}\n\n"


def _reference_accessors(type_name: str, name: str, member: str) -> str:
    return (f"{type_name} &getRef{name}() noexcept {{ return {member}; }}\n"
            f"const {type_name} &getRef{name}() const noexcept {{ return {member}; }}\n")


def _accessors(cls: CppClass) -> str:
    out = "// accessors\n"
    if cls.kind == Kind.MESSAGE:
        out += _reference_accessors("Header", "Header", "m_Header")
        out += _reference_accessors("Trailer", "Trailer", "m_Trailer") + "\n"
    for kind, name, _target in cls.items:
        if kind == "field":
            out += f"const types::{cls.fields[name].cpp_type} &get{name}() const noexcept {{ return m_{name}; }}\n"
        elif kind == "component":
            out += _reference_accessors(_component_type(cls, name), name, f"m_{name}")
        else:
            out += _reference_accessors(f"std::vector<{name}>", f"{name}Group", f"m_{name}Group")
            if cls.in_components:
                out += f"std::size_t get{name}() const noexcept {{ return m_{name}Group.size(); }}\n"
    return out


def _mutators(cls: CppClass) -> str:
    out = "\n// mutators\n"
    for kind, name, _target in cls.items:
        if kind == "field":
            entry = cls.fields[name]
            is_text = is_string_like(entry.fix_type)
            value = "falconfix::TextRef" if is_text else f"types::{entry.cpp_type}"
            store = f"m_{name}.assign(v);" if is_text else f"m_{name} = v;"
            word, mask = _presence_bit(cls, name)
            out += f"void set{name}({value} v) noexcept {{ {store} {word} |= {mask}; }}\n"
        elif kind == "group":
            out += (f"void add{name}Group(const {name} &item) {{ m_{name}Group.push_back(item); }}\n"
                    f"void add{name}Group({name} &&item) noexcept {{ m_{name}Group.push_back(std::move(item)); }}\n")
    return out


def _presence_bit(cls: CppClass, name: str) -> tuple[str, str]:
    if cls.nwords == 1:
        return "m_presence", f"(1ULL << P_{name})"
    return f"m_presence[_presence_word(P_{name})]", f"_presence_mask(P_{name})"


def _presence(cls: CppClass) -> str:
    if cls.nwords == 1:
        body = "if (m_presence != 0) { return true; }\n"
    else:
        body = "for (std::size_t i = 0; i < NWORDS; ++i) {\n    if (m_presence[i] != 0) { return true; }\n}\n"
    body += "".join(f"if (m_{item.name}.hasAnySet()) {{ return true; }}\n" for item in cls.components)
    body += "".join(f"if (!m_{group.name}Group.empty()) {{ return true; }}\n" for group in cls.groups)
    out = f"\n// presence\nbool hasAnySet() const noexcept {{\n{indent(body)}    return false;\n}}\n"
    for kind, name, _target in cls.items:
        if kind == "field":
            word, mask = _presence_bit(cls, name)
            out += f"bool has{name}() const noexcept {{ return ({word} & {mask}) != 0; }}\n"
        elif kind == "group":
            out += f"bool has{name}() const noexcept {{ return !m_{name}Group.empty(); }}\n"
    return out
