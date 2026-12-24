# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
class_source.py - The functions of a class: the .cpp of a message, of the header, of the trailer and of a component.
"""

from code.common import (
    PRIMITIVE_FLOAT,
    TEMPORAL_DATE_TYPES,
    TEMPORAL_TIME_TYPES,
    TEMPORAL_TIMESTAMP_TYPES,
    classify_fix_type,
    is_string_like,
)
from code.class_header import presence_bit
from code.cpp_class import CppClass, CppField, Kind, indent

# What the message writes and reads itself, not the header or the trailer.
FRAME_FIELDS = ("BeginString", "BodyLength", "MsgType", "CheckSum")


def _part_fields(cls: CppClass) -> set[str]:
    """What the decode of a message sends to the header or to the trailer."""
    return {"BeginString", "BodyLength", *cls.trailer_tags}


def source_file(cls: CppClass, namespace: str, include_root: str, begin_string: str) -> str:
    folder = "components" if cls.in_components else "messages"
    includes = "".join(f"#include <{include_root}/utils/{name}.h>\n"
                       for name in ("macros", "serializer", "tag_constants", "datetime"))
    return (f"#include <{include_root}/{folder}/{cls.name}.h>\n\n#include <cstring>\n\n{includes}"
            f"#include <falconfix/utils/field_codec.h>\n#include <falconfix/utils/string_utils.h>\n\nnamespace {namespace}::{folder} {{\n\n"
            f"{_functions(cls, namespace, begin_string)}}} // namespace {namespace}::{folder}\n")


def _functions(cls: CppClass, ns: str, begin_string: str) -> str:
    out = "".join(_functions(group, ns, begin_string) for group in cls.groups)
    out += _reset(cls) + _missing_field(cls)
    if cls.kind in (Kind.MESSAGE, Kind.PART):
        out += _decode_message(cls, ns)
    elif cls.kind == Kind.GROUPS_COMPONENT:
        out += _decode_groups(cls, ns)
    else:
        out += _decode_nested(cls, ns)
    out += _to_string(cls, ns, begin_string) if cls.kind == Kind.MESSAGE else _encode(cls, ns)
    return out + _set_field(cls, ns)


def _function(signature: str, body: str) -> str:
    return f"{signature} {{\n{indent(body)}}}\n\n"


# ------------------------------------------------------------
# reset and missingField
# ------------------------------------------------------------

def _reset(cls: CppClass) -> str:
    body = "m_Header.reset();\nm_Trailer.reset();\n" if cls.kind == Kind.MESSAGE else ""
    for kind, name, *_ in cls.items:
        if kind == "field":
            fix_type = cls.fields[name].fix_type
            body += f"m_{name}.clear();\n" if is_string_like(fix_type) else f"m_{name} = fields::NULL_{fix_type};\n"
        elif kind == "component":
            body += f"m_{name}.reset();\n"
        else:
            body += f"m_{name}Group.clear();\n"
    body += "m_presence.fill(0);\n" if cls.nwords > 1 else "m_presence = 0;\n"
    return _function(f"void {cls.qualified_name}::reset() noexcept", body)


def _missing_field(cls: CppClass) -> str:
    """The first required field, group or component that is missing, or 0. The bits are compared at once, and only a
    failure looks for the tag. A group is there when its count came, even 0, or when it has entries; a component, when
    any of its fields is."""
    body = ""
    if cls.required_bits:
        found = ""
        for name in cls.required_bits:
            word, mask = presence_bit(cls, name)
            count = "" if name in cls.fields else f" && ({word} & {mask}) == 0"
            found += f"if (!has{name}(){count}) {{ return field_id::{name}; }}\n"
        if cls.nwords > 1:
            body += ("for (std::size_t i = 0; i < NWORDS; ++i) {\n"
                     "    if ((m_presence[i] & REQUIRED[i]) != REQUIRED[i]) [[unlikely]] {\n"
                     f"{indent(found, 2)}    }}\n}}\n")
        else:
            body += f"if ((m_presence & REQUIRED) != REQUIRED) [[unlikely]] {{\n{indent(found)}}}\n"

    for kind, name, target, required in cls.items:
        if kind == "group":
            body += (f"for (const auto &entry : m_{name}Group) {{\n"
                     "    if (const int32_t tag = entry.missingField(); tag != 0) [[unlikely]] { return tag; }\n}\n")
        elif kind == "component":
            body += (f"if (m_{name}.hasAnySet()) {{\n"
                     f"    if (const int32_t tag = m_{name}.missingField(); tag != 0) [[unlikely]] {{ return tag; }}\n}}\n")
            tag = target.required_tag() or target.first_tag()
            if required and tag:
                body += f"else {{ return field_id::{tag.name}; }}\n"
    return _function(f"int32_t {cls.qualified_name}::missingField() const noexcept", body + "return 0;\n")


# ------------------------------------------------------------
# decode
# ------------------------------------------------------------

READ_TAG = """const char *tag_start = p;
int32_t tag = 0;
while (p < end && *p != '=') {
    const unsigned d = static_cast<unsigned>(*p - '0');
    if (d > 9) { return FF_FIX_PARSE_ERR(MALFORMED_TAG, 0); }
    tag = tag * 10 + static_cast<int32_t>(d);
    ++p;
}
if (p >= end) { return FF_FIX_PARSE_ERR(MISSING_EQUALS, 0); }
"""
MISSING_SOH = "if (p >= end) { return FF_FIX_PARSE_ERR(MISSING_SOH, tag); }\n"


def _read_value(ns: str) -> str:
    return (f"++p;\nconst char *valueBegin = p;\nwhile (p < end && *p != {ns}::serialize::SOH) {{ ++p; }}\n"
            f"{MISSING_SOH}const char *valueEnd = p;\n++p;\n")


def _data_cases(cls: CppClass) -> str:
    """After the value was read up to a separator: the one of a data field goes on up to its length."""
    return "".join(
        f"case field_id::{data}:\n"
        f"    if (has{length}() && !falconfix::read_data(valueBegin, end, m_{length}, p, valueEnd)) [[unlikely]] {{\n"
        "        return FF_FIX_PARSE_ERR(INVALID_FIELD_VALUE, tag);\n    }\n    break;\n"
        for data, length in cls.scope.data_lengths().items()
    )


def _read_entries(cls: CppClass, name: str) -> str:
    """Reads the count of a group and its entries. A count that the bytes left cannot hold is refused before the
    memory is reserved: the shortest entry has four bytes."""
    word, mask = presence_bit(cls, name)
    return ("int64_t count = 0;\n"
            "if (!falconfix::parse_int64(valueBegin, valueEnd, count)) {\n"
            "    return FF_FIX_PARSE_ERR(INVALID_FIELD_VALUE, tag);\n}\n"
            "if (count < 0 || count > (end - p + 1) / 4) {\n    return FF_FIX_PARSE_ERR(DECODE_FAILED, tag);\n}\n"
            f"{word} |= {mask};\nm_{name}Group.clear();\nm_{name}Group.reserve(static_cast<std::size_t>(count));\n"
            "for (int64_t i = 0; i < count; ++i) {\n"
            f"    m_{name}Group.emplace_back();\n"
            f"    if (const FFStatus rc = m_{name}Group.back().decode(p, end); !rc.ok()) {{ return rc; }}\n"
            "}\n")


def _switch(cases: str, default: str = "\n    break;") -> str:
    return f"switch (tag) {{\n{cases}default:{default}\n}}\n" if cases else ""


def _group_cases(cls: CppClass, after: str = "", before: str = "") -> str:
    return "".join(
        f"case field_id::{group.name}: {{\n"
        f"{indent(before + _read_entries(cls, group.name) + after)}    continue;\n}}\n"
        for group in cls.groups
    )


def _component_routes(cls: CppClass) -> list[tuple[str, list[str]]]:
    """Each component with its tags: any of them leads to it, because the order of the fields is free."""
    taken = {item.name for item in cls.items if item.kind != "component"}
    if cls.kind == Kind.MESSAGE:
        taken |= _part_fields(cls)
    routes = []
    for item in cls.components:
        tags = [tag for tag in item.target.tag_names() if tag not in taken]
        taken.update(tags)
        if tags:
            routes.append((item.name, tags))
    return routes


def _case_labels(tags: list[str]) -> str:
    return "".join(f"case field_id::{tag}:\n" for tag in tags)


def _component_cases(cls: CppClass, arguments: str) -> str:
    return "".join(
        f"{_case_labels(tags)}    p = tag_start;\n"
        f"    if (const FFStatus rc = m_{name}.decode(p, end{arguments}); !rc.ok()) {{ return rc; }}\n"
        "    consumed = true;\n    continue;\n"
        for name, tags in _component_routes(cls)
    )


def _stop(condition: str) -> str:
    return f"if ({condition}) {{\n    p = tag_start;\n    break;\n}}\n"


def _decode_functions(cls: CppClass, loop: str, result: str) -> str:
    """The decode of a component or of the entry of a group. A component also takes the tag to stop at."""
    signature = f"FFStatus {cls.qualified_name}::decode(const char *&p, const char *end"
    out = ""
    if cls.kind in (Kind.COMPONENT, Kind.GROUPS_COMPONENT):
        out = _function(f"{signature}) noexcept", "return decode(p, end, 0, false);\n")
        signature += ", int32_t stop_tag, bool stop_on_repetition"
    return out + _function(f"{signature}) noexcept",
                           f"bool consumed = false;\nwhile (p < end) {{\n{indent(loop)}}}\n{result}")


def _set_or_leave(not_mine: str) -> str:
    """Sets the field, or leaves a tag that is not of this class to who called it."""
    return ("if (const FFStatus rc = setField(tag, valueBegin, valueEnd); !rc.ok()) {\n"
            "    if (rc.code != falconfix::errors::code::fix::parse::UNKNOWN_FIELD_ID) {\n        return rc;\n    }\n"
            f"{indent(not_mine)}}}\n")


def _decode_nested(cls: CppClass, ns: str) -> str:
    if cls.kind == Kind.COMPONENT:
        stop = _stop("stop_on_repetition && consumed && tag == stop_tag")
        cases = _component_cases(cls, ", stop_tag, stop_on_repetition")
    else:
        delimiter = f"field_id::{cls.scope.first_tag().name}"
        stop = _stop(f"consumed && tag == {delimiter}")
        cases = _component_cases(cls, f", {delimiter}, true")

    set_field = _set_or_leave("p = tag_start;\nbreak;\n") + "consumed = true;\n"
    groups = _group_cases(cls, "consumed = true;\n") + _data_cases(cls)
    entry_result = f"return consumed ? FF_OK() : FF_FIX_PARSE_ERR(DECODE_FAILED, field_id::{cls.name});\n"
    if cls.kind != Kind.MESSAGE_GROUP:
        loop = READ_TAG + stop + _switch(cases) + _read_value(ns) + _switch(groups) + set_field
        return _decode_functions(cls, loop, "return FF_OK();\n" if cls.kind == Kind.COMPONENT else entry_result)

    # The entry of a group of a message takes a last value without its separator.
    read_tag = READ_TAG.replace("tag = 0;\n", "tag = 0;\n\n")
    read_value = _read_value(ns).replace(MISSING_SOH, "").replace("\n++p;\n", "\nif (p < end) { ++p; }\n")
    loop = (f"{read_tag}\n{stop}{read_value}\n{_switch(groups, ' break;')}{_switch(cases, ' break;')}"
            f"{set_field}")
    return _decode_functions(cls, loop, f"\n{entry_result}")


def _decode_groups(cls: CppClass, ns: str) -> str:
    """A component with groups: it reads its groups and stops at any other tag."""
    result = f"return consumed ? FF_OK() : FF_FIX_PARSE_ERR(DECODE_FAILED, field_id::{cls.groups[0].name});"
    cases = _group_cases(cls, "consumed = true;\n", before=_read_value(ns))
    loop = (READ_TAG + _stop("stop_on_repetition && consumed && tag == stop_tag")
            + _switch(cases, f"\n    p = tag_start;\n    {result}"))
    return _decode_functions(cls, loop, f"{result}\n")


def _decode_message(cls: CppClass, ns: str) -> str:
    is_message = cls.kind == Kind.MESSAGE

    def error(code: str, tag: str) -> str:
        return f"return FF_FIX_PARSE_ERR({code}, {tag});"

    def member_case(name: str, tags: list[str]) -> str:
        return (f"{_case_labels(tags)}    p = tag_start;\n"
                f"    if (const FFStatus rc = m_{name}.decode(p, end); !rc.ok()) {{\n        return rc;\n    }}\n"
                "    continue;\n")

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
        cases = member_case("Header", ["BeginString"])
        cases += member_case("Trailer", cls.trailer_tags)
        cases += "".join(member_case(name, tags) for name, tags in _component_routes(cls))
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
    after_value = _group_cases(cls) + _data_cases(cls)
    if after_value:
        loop += _switch(after_value) + "\n"

    not_mine = "return FF_OK();\n"
    if is_message:
        mine = _part_fields(cls).union(cls.scope.tag_names())
        unexpected = "".join(f"case field_id::{name}: {error('UNEXPECTED_FIELD', 'tag')}\n"
                             for name in cls.numbers if name not in mine)
        not_mine = _switch(unexpected, f" {error('UNKNOWN_FIELD_ID', 'tag')}")
    loop += _set_or_leave(f"p = tag_start;\n{not_mine}")

    name, start = ("setString", "reset();\n\n") if is_message else ("decode", "")
    return _function(f"FFStatus {cls.name}::{name}(const char *&p, const char *end) noexcept",
                     f"{start}while (p < end) {{\n{indent(loop)}}}\n\nreturn FF_OK();\n")


# ------------------------------------------------------------
# encode
# ------------------------------------------------------------

def _encode_part(cls: CppClass, call: str) -> str:
    """Encodes a component or an entry of a group. A failure goes up with the tag of the field."""
    failure = ("return falconfix::errors::fix_validation(part.code, part.invalidTag);" if cls.kind == Kind.MESSAGE
               else "return part;")
    return f"if (const auto part = {call}; part.end != nullptr) {{ p = part.end; }}\nelse {{ {failure} }}\n"


def _encode_failure(cls: CppClass, code: str, entry: CppField) -> str:
    if cls.kind == Kind.MESSAGE:
        return f"return FF_FIX_VALIDATION_ERR({code}, field_id::{entry.name});"
    return f"return {{nullptr, field_id::{entry.name}, falconfix::errors::code::fix::validation::{code}}};"


def _encode_items(cls: CppClass, ns: str) -> str:
    data_of = {length: data for data, length in cls.scope.data_lengths().items()}
    out = ""
    for kind, name, *_ in cls.items:
        write_tag = (f"falconfix::write_tag<{len(str(cls.numbers[name])) + 1}>(p, {ns}::tag_const::{name});"
                     if kind != "component" else "")
        if name in data_of:
            # The length of a data field is always the one of the data, whether it was set or not.
            data = data_of[name]
            out += (f"if (has{data}()) {{ {write_tag} p += falconfix::itoa(static_cast<int64_t>(m_{data}.size()), p); "
                    f"*p++ = {ns}::serialize::SOH; }}\n"
                    f"else if (has{name}()) {{ {write_tag} {_encode_value(cls, cls.fields[name], ns)} "
                    f"*p++ = {ns}::serialize::SOH; }}\n")
        elif kind == "field":
            if cls.kind != Kind.PART or name not in FRAME_FIELDS:
                value = _encode_value(cls, cls.fields[name], ns)
                out += f"if (has{name}()) {{ {write_tag} {value} *p++ = {ns}::serialize::SOH; }}\n"
        elif kind == "component":
            out += _encode_part(cls, f"m_{name}.encode(p, includeMilliseconds)")
        else:
            entry = indent(_encode_part(cls, "entry.encode(p, includeMilliseconds)"), 2)
            out += (f"if (!m_{name}Group.empty()) {{\n    {write_tag}\n"
                    f"    p += falconfix::itoa(static_cast<int64_t>(m_{name}Group.size()), p);\n"
                    f"    *p++ = {ns}::serialize::SOH;\n"
                    f"    for (const auto &entry : m_{name}Group) {{\n{entry}    }}\n}}\n")
    return out


def _encode_value(cls: CppClass, entry: CppField, ns: str) -> str:
    member = f"m_{entry.name}"
    category = classify_fix_type(entry.fix_type)
    if category == "string":
        check = ("" if entry.text.truncate else
                 f"if ({member}.truncated()) [[unlikely]] {{ {_encode_failure(cls, 'VALUE_TOO_LONG', entry)} }} ")
        return f"{check}std::memcpy(p, {member}.data(), {member}.size()); p += {member}.size();"
    if entry.fix_type == "BOOLEAN":
        return f"*p++ = {member} ? 'Y' : 'N';"
    if entry.fix_type == "CHAR":
        return f"*p++ = {member};"
    if entry.fix_type in TEMPORAL_DATE_TYPES:
        return f"p += {ns}::datetime::format_UTCDateOnly({member}, p);"
    if entry.fix_type in TEMPORAL_TIME_TYPES:
        return f"{ns}::serialize::write_utctimeonly(p, {member}, includeMilliseconds);"
    if entry.fix_type in TEMPORAL_TIMESTAMP_TYPES:
        return f"p += {ns}::datetime::format_UTCTimestamp({member}, p, includeMilliseconds);"
    if entry.fix_type in PRIMITIVE_FLOAT:
        return (f"const std::size_t size = falconfix::write_double({member}, p); "
                f"if (size == 0) [[unlikely]] {{ {_encode_failure(cls, 'INVALID_FIELD_VALUE', entry)} }} p += size;")
    return f"p += falconfix::itoa({member}, p);"


def _encode(cls: CppClass, ns: str) -> str:
    gap = "\n" if cls.kind == Kind.MESSAGE_GROUP else ""
    return _function(f"falconfix::EncodeResult {cls.qualified_name}::encode(char *p, bool includeMilliseconds) const noexcept",
                     f"{_encode_items(cls, ns)}{gap}return {{p, 0}};\n")


def _to_string(cls: CppClass, ns: str, begin_string: str) -> str:
    body_length_at = len(f"8={begin_string}|9=")
    return _function(
        f"FFStatus {cls.name}::toString(falconfix::FastBuffer &out, bool includeMilliseconds) const noexcept",
        f"""static constexpr std::string_view HDR = "8={begin_string}\\x01""9=000000\\x01""35={cls.scope.msgtype}\\x01";
static constexpr std::size_t HDR_BL_POS = {body_length_at};
static constexpr std::size_t HDR_CALC_OFFSET = {body_length_at + 7};

out.clear();
if (!out.reserve_noexcept(compute_buffer_size())) [[unlikely]] {{
    return FF_SYS_ERR(BAD_ALLOC);
}}

char *p = out.data();
std::memcpy(p, HDR.data(), HDR.size());
p += HDR.size();
{_encode_part(cls, "m_Header.encode(p, includeMilliseconds)")}
{_encode_items(cls, ns)}
{_encode_part(cls, "m_Trailer.encode(p, includeMilliseconds)")}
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
    unknown = "return FF_FIX_PARSE_ERR(UNKNOWN_FIELD_ID, tag);"
    if cls.kind == Kind.GROUPS_COMPONENT:
        return _function(f"FFStatus {cls.qualified_name}::setField(int32_t tag, const char *, const char *) noexcept",
                         f"{unknown}\n")
    cases = "".join(_set_field_case(entry) for entry in cls.fields.values())
    return _function(f"FFStatus {cls.qualified_name}::setField(int32_t tag, const char *begin, const char *end) noexcept",
                     "const std::size_t len = static_cast<std::size_t>(end - begin);\n\n"
                     f"switch (tag) {{\n{cases}default: {unknown}\n}}\n"
                     "return FF_FIX_PARSE_ERR(INVALID_FIELD_VALUE, tag);\n")


def _set_field_case(entry: CppField) -> str:
    """Sets a field and returns, or leaves the switch when the text is not a value of its type."""
    case = f"case field_id::{entry.name}: "
    if classify_fix_type(entry.fix_type) == "string":
        check = ("" if entry.text.truncate else
                 f"if (len > {entry.text.characters}) [[unlikely]] {{ return FF_FIX_PARSE_ERR(VALUE_TOO_LONG, tag); }} ")
        return f"{case}{check}set{entry.name}({{begin, len}}); return FF_OK();\n"
    return (f"{case}if (types::{entry.cpp_type} v{{}}; falconfix::{_parse_function(entry)}(begin, end, v)) "
            f"{{ set{entry.name}(v); return FF_OK(); }} break;\n")


def _parse_function(entry: CppField) -> str:
    if entry.fix_type == "BOOLEAN":
        return "parse_bool"
    if entry.fix_type == "CHAR":
        return "parse_char"
    if entry.fix_type in TEMPORAL_DATE_TYPES:
        return "parse_date"
    if entry.fix_type in TEMPORAL_TIME_TYPES:
        return "parse_time"
    if entry.fix_type in TEMPORAL_TIMESTAMP_TYPES:
        return "parse_timestamp"
    return "parse_double" if entry.fix_type in PRIMITIVE_FLOAT else "parse_int64"
