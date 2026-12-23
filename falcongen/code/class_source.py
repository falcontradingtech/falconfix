# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
class_source.py - The functions of a class: the .cpp of a message, of the header, of the trailer and of a component.
"""

from code.class_header import null_value
from code.common import (
    TEMPORAL_DATE_TYPES,
    TEMPORAL_TIME_TYPES,
    TEMPORAL_TIMESTAMP_TYPES,
    classify_fix_type,
)
from code.cpp_class import CppClass, CppField, Kind, indent
from code.dictionary import Item, Scope

# What the message writes and reads itself, not the header or the trailer.
FRAME_FIELDS = ("BeginString", "BodyLength", "MsgType", "CheckSum")

# What the decode of a message sends to the header or to the trailer.
PART_FIELDS = {"BeginString", "BodyLength", "CheckSum", "Signature", "SignatureLength"}


def source_file(cls: CppClass, namespace: str, version: str) -> str:
    folder = "components" if cls.in_components else "messages"
    includes = "".join(f"#include <{version}/utils/{name}.h>\n"
                       for name in ("macros", "parser", "serializer", "tag_constants", "datetime"))
    return (f"#include <{version}/{folder}/{cls.name}.h>\n\n#include <cstring>\n\n{includes}"
            f"#include <utils/string_utils.h>\n\nnamespace {namespace}::{folder} {{\n\n"
            f"{_functions(cls, namespace, version)}}} // namespace {namespace}::{folder}\n")


def _functions(cls: CppClass, ns: str, version: str) -> str:
    out = "".join(_functions(group, ns, version) for group in cls.groups)
    out += _reset(cls) + _check_required(cls)
    if cls.kind in (Kind.MESSAGE, Kind.PART):
        out += _decode_message(cls, ns)
    elif cls.kind == Kind.GROUPS_COMPONENT:
        out += _decode_groups(cls, ns)
    else:
        out += _decode_nested(cls, ns)
    out += _to_string(cls, ns, version) if cls.kind == Kind.MESSAGE else _encode(cls, ns)
    return out + _set_field(cls, ns)


def _function(signature: str, body: str) -> str:
    return f"{signature} {{\n{indent(body)}}}\n\n"


def _wire_items(cls: CppClass) -> list[Item]:
    """The items in the order they are written: in a group of a message, the fields come first and the groups last."""
    if cls.kind != Kind.MESSAGE_GROUP:
        return cls.items
    return sorted(cls.items, key=lambda item: ("field", "component", "group").index(item.kind))


# ------------------------------------------------------------
# reset and checkRequired
# ------------------------------------------------------------

def _reset(cls: CppClass) -> str:
    body = "m_Header.reset();\nm_Trailer.reset();\n" if cls.kind == Kind.MESSAGE else ""
    for kind, name, _target in _wire_items(cls):
        if kind == "field":
            body += f"m_{name} = {null_value(cls.fields[name])};\n"
        elif kind == "component":
            body += f"m_{name}.reset();\n"
        else:
            body += f"m_{name}Group.clear();\n"
    body += "m_presence.fill(0);\n" if cls.nwords > 1 else "m_presence = 0;\n"
    return _function(f"void {cls.qualified_name}::reset() noexcept", body)


def _check_required(cls: CppClass) -> str:
    body = ""
    if not cls.in_components or any(entry.required for entry in cls.fields.values()):
        if cls.nwords > 1:
            body += ("for (std::size_t i = 0; i < NWORDS; ++i) {\n"
                     "    if ((m_presence[i] & REQUIRED[i]) != REQUIRED[i]) {\n        return false;\n    }\n}\n")
        else:
            body += "if ((m_presence & REQUIRED) != REQUIRED) {\n    return false;\n}\n"

    for kind, name, _target in _wire_items(cls):
        if kind == "group":
            body += (f"for (const auto &entry : m_{name}Group) {{\n"
                     "    if (!entry.checkRequired()) {\n        return false;\n    }\n}\n")
        elif kind == "component" and not cls.in_components:
            body += f"if (m_{name}.hasAnySet() && !m_{name}.checkRequired()) {{\n    return false;\n}}\n"

    if cls.in_components and cls.components:
        checks = [f"(!m_{item.name}.hasAnySet() || m_{item.name}.checkRequired())" for item in cls.components]
        body += "\nreturn " + " &&\n        ".join(checks) + ";\n"
    else:
        body += "return true;\n"
    return _function(f"bool {cls.qualified_name}::checkRequired() const noexcept", body)


# ------------------------------------------------------------
# decode
# ------------------------------------------------------------

READ_TAG = """const char *tag_start = p;
int32_t tag = 0;
while (p < end && *p != '=') {
    const unsigned d = static_cast<unsigned>(*p - '0');
    if (d > 9) { return false; }
    tag = tag * 10 + static_cast<int32_t>(d);
    ++p;
}
if (p >= end) { return false; }
"""


def _read_value(ns: str) -> str:
    return (f"++p;\nconst char *valueBegin = p;\nwhile (p < end && *p != {ns}::serialize::SOH) {{ ++p; }}\n"
            "if (p >= end) { return false; }\nconst char *valueEnd = p;\n++p;\n")


def _read_entries(name: str, on_error: str) -> str:
    """Reads the entries of a group, after its count."""
    return (f"m_{name}Group.clear();\nm_{name}Group.reserve(count);\n"
            "for (std::size_t i = 0; i < count; ++i) {\n"
            f"    m_{name}Group.emplace_back();\n"
            f"    if (!m_{name}Group.back().decode(p, end)) {{ {on_error} }}\n"
            "}\n")


def _switch(cases: str, default: str = "\n    break;") -> str:
    return f"switch (tag) {{\n{cases}default:{default}\n}}\n" if cases else ""


def _group_cases(cls: CppClass, on_error, after: str = "") -> str:
    count = "const std::size_t count = static_cast<std::size_t>(falconfix::atoi(valueBegin, valueEnd));\n"
    return "".join(
        f"case field_id::{group.name}: {{\n"
        f"{indent(count + _read_entries(group.name, on_error(group.name)) + after)}    continue;\n}}\n"
        for group in cls.groups
    )


def _component_cases(routes: list[tuple[str, str]], arguments: str) -> str:
    return "".join(
        f"case field_id::{tag}:\n    p = tag_start;\n"
        f"    if (!{member}.decode(p, end{arguments})) {{ return false; }}\n"
        "    consumed = true;\n    continue;\n"
        for member, tag in routes
    )


def _component_routes(cls: CppClass) -> list[tuple[str, str]]:
    """The tag that starts each component, with the member that reads it."""
    routes = []
    for item in cls.components:
        first = item.target.first_tag()
        if first is None:
            continue
        if cls.kind == Kind.COMPONENT and first.kind == "group":
            routes += [(f"m_{item.name}{path}", tag) for tag, path in _group_paths(item.target).items()]
        else:
            routes.append((f"m_{item.name}", first.name))
    return routes


def _group_paths(scope: Scope) -> dict[str, str]:
    """The groups of a component and of the ones inside it, each with the calls that lead to it."""
    paths = {}
    for kind, name, target in scope.items:
        if kind == "group":
            paths.setdefault(name, "")
        elif kind == "component":
            for tag, path in _group_paths(target).items():
                paths.setdefault(tag, f".getRef{name}(){path}")
    return paths


def _stop(condition: str) -> str:
    return f"if ({condition}) {{\n    p = tag_start;\n    break;\n}}\n"


def _decode_functions(cls: CppClass, loop: str, result: str) -> str:
    """The decode of a component or of the entry of a group. A component also takes the tag to stop at."""
    signature = f"bool {cls.qualified_name}::decode(const char *&p, const char *end"
    out = ""
    if cls.kind in (Kind.COMPONENT, Kind.GROUPS_COMPONENT):
        out = _function(f"{signature}) noexcept", "return decode(p, end, 0, false);\n")
        signature += ", int32_t stop_tag, bool stop_on_repetition"
    return out + _function(f"{signature}) noexcept",
                           f"bool consumed = false;\nwhile (p < end) {{\n{indent(loop)}}}\n{result}")


def _decode_nested(cls: CppClass, ns: str) -> str:
    routes = _component_routes(cls)
    if cls.kind == Kind.COMPONENT:
        stop = _stop("stop_on_repetition && consumed && tag == stop_tag")
        cases = _component_cases(routes, ", stop_tag, stop_on_repetition")
    else:
        delimiter = f"field_id::{cls.scope.first_tag().name}"
        stop = _stop(f"consumed && tag == {delimiter}")
        cases = _component_cases(routes, f", {delimiter}, true")

    set_field = "if (!setField(tag, valueBegin, valueEnd)) {{\n    p = tag_start;\n    {};\n}}\nconsumed = true;\n"
    if cls.kind != Kind.MESSAGE_GROUP:
        loop = READ_TAG + stop + _switch(cases) + _read_value(ns) + set_field.format("break")
        return _decode_functions(cls, loop, "return true;\n" if cls.kind == Kind.COMPONENT else "return consumed;\n")

    # The entry of a group of a message takes a last value without its separator.
    read_tag = READ_TAG.replace("tag = 0;\n", "tag = 0;\n\n")
    read_value = _read_value(ns).replace("if (p >= end) { return false; }\n", "").replace("\n++p;\n", "\nif (p < end) { ++p; }\n")
    groups = _group_cases(cls, lambda name: "return false;", "consumed = true;\n")
    loop = (f"{read_tag}\n{stop}{read_value}\n{_switch(groups, ' break;')}{_switch(cases, ' break;')}"
            f"{set_field.format('return consumed')}")
    return _decode_functions(cls, loop, "\nreturn consumed;\n")


def _decode_groups(cls: CppClass, ns: str) -> str:
    """A component with groups: it reads its groups and stops at any other tag."""
    count = ("const int64_t count_i64 = falconfix::atoi(valueBegin, valueEnd);\nif (count_i64 < 0) { return false; }\n"
             "const std::size_t count = static_cast<std::size_t>(count_i64);\n")
    cases = "".join(
        f"case field_id::{group.name}: {{\n"
        f"{indent(_read_value(ns) + count + _read_entries(group.name, 'return false;'))}"
        "    consumed = true;\n    continue;\n}\n"
        for group in cls.groups
    )
    loop = (READ_TAG + _stop("stop_on_repetition && consumed && tag == stop_tag")
            + _switch(cases, "\n    p = tag_start;\n    return consumed;"))
    return _decode_functions(cls, loop, "return consumed;\n")


def _decode_message(cls: CppClass, ns: str) -> str:
    is_message = cls.kind == Kind.MESSAGE

    def error(code: str, tag: str) -> str:
        return f"return FF_FIX_PARSE_ERR({code}, {tag});" if is_message else "return false;"

    def part_case(tags: list[str], member: str) -> str:
        labels = "".join(f"case field_id::{tag}:\n" for tag in tags)
        return (f"{labels}    p = tag_start;\n    if (!m_{member}.decode(p, end)) {{\n"
                f"        {error('DECODE_FAILED', f'field_id::{tags[0]}')}\n    }}\n    continue;\n")

    loop = f"""const char *tag_start = p;
int32_t tag = 0;

while (p < end && *p != '=') {{
    const unsigned d = static_cast<unsigned>(*p - '0');
    if (d > 9) {{
        {error("MALFORMED_TAG", "0")}
    }}
    tag = tag * 10 + static_cast<int32_t>(d);
    ++p;
}}
if (p >= end) {{
    {error("MISSING_EQUALS", "0")}
}}

"""
    if is_message:
        cases = part_case(["BeginString"], "Header")
        cases += part_case(["SignatureLength", "Signature", "CheckSum"], "Trailer")
        cases += "".join(part_case([tag], member.removeprefix("m_")) for member, tag in _component_routes(cls))
        loop += _switch(cases) + "\n"
    loop += f"""++p;
const char *valueBegin = p;
while (p < end && *p != {ns}::serialize::SOH) {{
    ++p;
}}
const char *valueEnd = p;
if (p < end) {{
    ++p;
}}
"""
    if is_message:
        loop += f"else {{\n    {error('MISSING_SOH', 'tag')}\n}}\n\n"
    if cls.groups:
        loop += _switch(_group_cases(cls, lambda name: error("DECODE_FAILED", f"field_id::{name}"))) + "\n"

    not_mine = "return true;\n"
    if is_message:
        mine = cls.scope.tag_names() | PART_FIELDS
        unexpected = "".join(f"case field_id::{name}: {error('UNEXPECTED_FIELD', 'tag')}\n"
                             for name in cls.numbers if name not in mine)
        not_mine = _switch(unexpected, f" {error('UNKNOWN_FIELD_ID', 'tag')}")
    loop += f"if (!setField(tag, valueBegin, valueEnd)) {{\n    p = tag_start;\n{indent(not_mine)}}}\n"

    signature, start, result = (
        ("FFStatus {}::setString", "reset();\n\n", "return FF_OK();\n") if is_message
        else ("bool {}::decode", "", "return true;\n"))
    return _function(f"{signature.format(cls.name)}(const char *&p, const char *end) noexcept",
                     f"{start}while (p < end) {{\n{indent(loop)}}}\n\n{result}")


# ------------------------------------------------------------
# encode
# ------------------------------------------------------------

def _encode_items(cls: CppClass, ns: str) -> str:
    out = ""
    for kind, name, _target in _wire_items(cls):
        write_tag = f"WRITE_TAG{len(str(cls.numbers[name])) + 1}({ns}::tag_const::{name});" if kind != "component" else ""
        if kind == "field":
            if cls.kind != Kind.PART or name not in FRAME_FIELDS:
                value = _encode_value(cls.fields[name], ns)
                out += f"if (has{name}()) {{ {write_tag} {value} *p++ = {ns}::serialize::SOH; }}\n"
        elif kind == "component":
            encode = f"m_{name}.encode(p, includeMilliseconds)"
            if cls.kind == Kind.MESSAGE:
                out += (f"if ((p = {encode}) == nullptr) {{\n"
                        "    return FF_FIX_VALIDATION_ERR(COMPONENT_VALIDATION_FAILED, 0);\n}\n")
            else:
                out += f"if ((p = {encode}) == nullptr) {{ return nullptr; }}\n" if cls.in_components else f"p = {encode};\n"
        else:
            encode = "p = entry.encode(p, includeMilliseconds)"
            encode = f"if (({encode}) == nullptr) {{ return nullptr; }}" if cls.in_components else f"{encode};"
            out += (f"if (!m_{name}Group.empty()) {{\n    {write_tag}\n"
                    f"    p += falconfix::itoa(static_cast<int64_t>(m_{name}Group.size()), p);\n"
                    f"    *p++ = {ns}::serialize::SOH;\n"
                    f"    for (const auto &entry : m_{name}Group) {{\n        {encode}\n    }}\n}}\n")
    return out


def _encode_value(entry: CppField, ns: str) -> str:
    member = f"m_{entry.name}"
    category = classify_fix_type(entry.fix_type)
    if category == "string":
        return f"std::memcpy(p, {member}.data(), {member}.size()); p += {member}.size();"
    if entry.fix_type == "BOOLEAN":
        return f"*p++ = {member} ? 'Y' : 'N';"
    if entry.fix_type == "CHAR":
        return f"*p++ = {member};"
    if entry.fix_type in TEMPORAL_DATE_TYPES:
        return f"p += {ns}::datetime::format_UTCDateOnly({member}, p);"
    if entry.fix_type in TEMPORAL_TIME_TYPES:
        return f"{ns}::serialize::write_utctimeonly(p, {member}, includeMilliseconds);"
    if entry.fix_type in TEMPORAL_TIMESTAMP_TYPES:
        return f"p += {ns}::datetime::format_UTCTimestamp_compact({member}, p, includeMilliseconds);"
    return f"p += falconfix::{'dtoa' if category == 'float' else 'itoa'}({member}, p);"


def _encode(cls: CppClass, ns: str) -> str:
    gap = "\n" if cls.kind == Kind.MESSAGE_GROUP else ""
    return _function(f"char *{cls.qualified_name}::encode(char *p, bool includeMilliseconds) const noexcept",
                     f"{_encode_items(cls, ns)}{gap}return p;\n")


def _to_string(cls: CppClass, ns: str, version: str) -> str:
    return _function(
        f"FFStatus {cls.name}::toString(falconfix::FastBuffer &out, bool includeMilliseconds) const noexcept",
        f"""static constexpr std::string_view HDR = "8={version}\\x01""9=000000\\x01""35={cls.scope.msgtype}\\x01";
static constexpr std::size_t HDR_BL_POS = 11;
static constexpr std::size_t HDR_CALC_OFFSET = 18;

out.clear();
if (!out.reserve_noexcept(compute_buffer_size())) [[unlikely]] {{
    return FF_SYS_ERR(BAD_ALLOC);
}}

char *p = out.data();
std::memcpy(p, HDR.data(), HDR.size());
p += HDR.size();
if ((p = m_Header.encode(p, includeMilliseconds)) == nullptr) {{
    return FF_FIX_VALIDATION_ERR(COMPONENT_VALIDATION_FAILED, field_id::BeginString);
}}

{_encode_items(cls, ns)}
if ((p = m_Trailer.encode(p, includeMilliseconds)) == nullptr) {{
    return FF_FIX_VALIDATION_ERR(COMPONENT_VALIDATION_FAILED, field_id::SignatureLength);
}}

const std::size_t msg_len_no_checksum = static_cast<std::size_t>(p - out.data());
const std::size_t body_len = msg_len_no_checksum - HDR_CALC_OFFSET;

char *digits = out.data() + HDR_BL_POS;
digits[0] = '0' + ((body_len / 100000) % 10);
digits[1] = '0' + ((body_len / 10000 ) % 10);
digits[2] = '0' + ((body_len / 1000  ) % 10);
digits[3] = '0' + ((body_len / 100   ) % 10);
digits[4] = '0' + ((body_len / 10    ) % 10);
digits[5] = '0' +  (body_len           % 10);

std::uint32_t cksum = 0;
for (const char *it = out.data(); it != out.data() + msg_len_no_checksum; ++it) {{
    cksum += static_cast<unsigned char>(*it);
}}
cksum &= 0xFF;

*p++ = '1'; *p++ = '0'; *p++ = '=';
*p++ = char('0' + (cksum / 100));
*p++ = char('0' + ((cksum / 10) % 10));
*p++ = char('0' + (cksum % 10));
*p++ = {ns}::serialize::SOH;
out.commit(static_cast<std::size_t>(p - out.data()));
return FF_OK();
""")


# ------------------------------------------------------------
# setField
# ------------------------------------------------------------

def _set_field(cls: CppClass, ns: str) -> str:
    if cls.kind == Kind.GROUPS_COMPONENT:
        return _function(f"bool {cls.qualified_name}::setField(int32_t, const char *, const char *) noexcept",
                         "return false;\n")
    cases = "".join(f"case field_id::{entry.name}: set{entry.name}({_decode_value(entry, ns)}); return true;\n"
                    for entry in cls.fields.values())
    return _function(f"bool {cls.qualified_name}::setField(int32_t tag, const char *begin, const char *end) noexcept",
                     "const std::size_t len = static_cast<std::size_t>(end - begin);\n\n"
                     f"switch (tag) {{\n{cases}default: return false;\n}}\n")


def _decode_value(entry: CppField, ns: str) -> str:
    category = classify_fix_type(entry.fix_type)
    if category == "string":
        return "{begin, len}"
    if entry.fix_type == "BOOLEAN":
        return f"{ns}::parser::parse_bool(begin, end)"
    if entry.fix_type == "CHAR":
        return f"{ns}::parser::parse_char(begin, end)"
    if entry.fix_type in TEMPORAL_DATE_TYPES:
        return f"{ns}::parser::parse_date32(begin, end)"
    if entry.fix_type in TEMPORAL_TIME_TYPES:
        return f"{ns}::parser::parse_timeonly32(begin, end)"
    if category == "float":
        return f"{ns}::parser::parse_double(begin, end)"
    return "falconfix::atoi(begin, end)"
