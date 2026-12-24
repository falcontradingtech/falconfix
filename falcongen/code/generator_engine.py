# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
generator_engine.py
-------------------------------------------------------
Generate what ties a FIX version to the session.

The session itself is not generated: it is one, written by hand in src/include/falconfix/session/session.h, with what changes
from one version to another in session_rules.h. This module checks that the dictionary has what that session needs,
and emits:

- engine/protocol.h: the version and its BeginString;
- engine/session.h and engine/session.cpp: the Dialect (the session messages, the dispatch and the clock) and the
  instantiation of the session with it;
- engine/inbound_dispatch.h: the switch from the message type to its class.
"""

from pathlib import Path

from code.common import (
    open_generated_file,
    write_autogen_header,
)
from code.dictionary import Dictionary
from code.generator_enums import safe_enum_name

# What the session reads and writes in each of its messages: the MsgType, the handler and the fields.
SESSION_MESSAGES = {
    "Heartbeat": ("0", "handleHeartbeatReceived", ("TestReqID",)),
    "TestRequest": ("1", "handleTestRequestReceived", ("TestReqID",)),
    "ResendRequest": ("2", "handleResendRequestReceived", ("BeginSeqNo", "EndSeqNo")),
    "Reject": ("3", "handleRejectReceived", ("RefSeqNum", "RefTagID", "SessionRejectReason", "Text")),
    "SequenceReset": ("4", "handleSequenceResetReceived", ("GapFillFlag", "NewSeqNo")),
    "Logout": ("5", "handleLogoutReceived", ("Text",)),
    "Logon": ("A", "handleLogonReceived", ("EncryptMethod", "HeartBtInt", "ResetSeqNumFlag")),
    "BusinessMessageReject": (
        "j",
        "handleBusinessMessageRejectReceived",
        ("RefSeqNum", "RefMsgType", "BusinessRejectReason", "Text"),
    ),
}

SESSION_HEADER_FIELDS = (
    "BeginString",
    "BodyLength",
    "MsgType",
    "SenderCompID",
    "TargetCompID",
    "MsgSeqNum",
    "PossDupFlag",
    "PossResend",
    "SendingTime",
    "OrigSendingTime",
)

PROTOCOL_VERSIONS = {
    "FIX4.0": "FIX40",
    "FIX4.1": "FIX41",
    "FIX4.2": "FIX42",
    "FIX4.3": "FIX43",
    "FIX4.4": "FIX44",
    "FIX5.0": "FIX50",
    "FIX5.0SP1": "FIX50SP1",
    "FIX5.0SP2": "FIX50SP2",
    "FIXT1.1": "FIXT11",
}


def select_messages(dictionary: Dictionary, names: list[str]) -> Dictionary:
    """The dictionary cut down to these messages and the ones the session needs, which come in whatever the names."""
    present = {message.name for message in dictionary.messages}
    names = list(dict.fromkeys(names))
    return dictionary.only(names + [name for name in SESSION_MESSAGES if name in present and name not in names])


def session_contract_errors(dictionary: Dictionary) -> list[str]:
    """What the session needs and the dictionary does not have, one text per problem."""
    errors = []
    header = dictionary.header.field_names() if dictionary.header else set()
    for name in SESSION_HEADER_FIELDS:
        if name not in header:
            errors.append(f"the header has no {name}")
    if not dictionary.trailer or "CheckSum" not in dictionary.trailer.field_names():
        errors.append("the trailer has no CheckSum")

    messages = {message.name: message for message in dictionary.messages}
    for name, (msgtype, _, fields) in SESSION_MESSAGES.items():
        message = messages.get(name)
        if message is None:
            errors.append(f"there is no {name} message (MsgType {msgtype})")
            continue
        if message.msgtype != msgtype:
            errors.append(f"{name} has the MsgType {message.msgtype}, expected {msgtype}")
        present = message.field_names()
        errors.extend(f"{name} has no {field}" for field in fields if field not in present)
    return errors


def _protocol_version(version: str) -> str:
    try:
        return PROTOCOL_VERSIONS[version]
    except KeyError as exc:
        raise ValueError(f"unsupported FIX version format: {version}") from exc


def _msgtype_members(dictionary: Dictionary) -> dict[str, str]:
    for field in dictionary.fields:
        if field.name == "MsgType":
            return {
                value.enum: safe_enum_name(value.description, idx)
                for idx, value in enumerate(field.values)
                if value.enum
            }
    return {}


def _write_protocol_header(out_path: Path, ns: str, version: str, begin_string: str):
    with open_generated_file(out_path, encoding="utf-8") as fh:
        write_autogen_header(fh)
        fh.write(f"""#pragma once

#include <string_view>

#include <falconfix/app/fix_message_ref.h>

namespace falconfix {{
template<typename Dialect>
class Session;
}}

namespace {ns}::engine {{
struct Dialect;
}}

namespace {ns} {{

struct Protocol {{
    static constexpr falconfix::ProtocolVersion VERSION = falconfix::ProtocolVersion::{_protocol_version(version)};
    static constexpr std::string_view BEGIN_STRING = "{begin_string}";

    using SessionType = falconfix::Session<{ns}::engine::Dialect>;
}};

}} // namespace {ns}
""")


def _write_session_header(out_path: Path, ns: str, include_root: str, dictionary: Dictionary):
    numbers = dictionary.field_numbers()
    pairs = sorted((numbers[length], numbers[data]) for data, length in dictionary.data_lengths().items())
    data_cases = "".join(f"        case {length}: return {data};\n" for length, data in pairs)
    includes = "".join(f"#include <{include_root}/messages/{name}.h>\n" for name in SESSION_MESSAGES)
    usings = "".join(f"    using {name} = {ns}::messages::{name};\n" for name in SESSION_MESSAGES)
    with open_generated_file(out_path, encoding="utf-8") as fh:
        write_autogen_header(fh)
        fh.write(f"""#pragma once

#include <memory>

#include <falconfix/session/session.h>

#include <{include_root}/engine/protocol.h>
{includes}#include <{include_root}/utils/datetime.h>

namespace {ns}::engine {{

// What the session (session/session.h) takes from this version.
struct Dialect {{
    static constexpr falconfix::ProtocolVersion VERSION = {ns}::Protocol::VERSION;

{usings}
    static auto now() noexcept {{ return {ns}::datetime::now_UTCTimestamp(); }}
    static int64_t nowEpochMs() noexcept {{ return {ns}::datetime::detail::now_epoch_ms(); }}

    // The field of raw data that a length field announces, or 0 when the tag is not the one of a length.
    static constexpr int32_t dataTagOf(int32_t lengthTag) noexcept {{
        switch (lengthTag) {{
{data_cases}        default: return 0;
        }}
    }}

    static FFStatus dispatchInbound(falconfix::Session<Dialect> &session,
                                    falconfix::FIXApplication &app,
                                    const falconfix::SessionID &sid,
                                    const falconfix::TCPFrameView &frame) noexcept;
}};

using Session = falconfix::Session<Dialect>;

std::unique_ptr<falconfix::SessionBase>
makeSession(falconfix::FIXApplication &app,
            const falconfix::SessionConfig &cfg,
            std::unique_ptr<falconfix::MessageLog> log,
            std::unique_ptr<falconfix::MessageStore> store);

}} // namespace {ns}::engine

extern template class falconfix::Session<{ns}::engine::Dialect>;
""")


def _write_session_cpp(out_path: Path, ns: str, include_root: str):
    with open_generated_file(out_path, encoding="utf-8") as fh:
        write_autogen_header(fh)
        fh.write(f"""#include <{include_root}/engine/session.h>

#include <utility>

#include <falconfix/session/session_impl.h>

#include <{include_root}/engine/inbound_dispatch.h>

template class falconfix::Session<{ns}::engine::Dialect>;

namespace {ns}::engine {{

FFStatus Dialect::dispatchInbound(falconfix::Session<Dialect> &session,
                                  falconfix::FIXApplication &app,
                                  const falconfix::SessionID &sid,
                                  const falconfix::TCPFrameView &frame) noexcept {{
    return {ns}::engine::dispatchInbound(session, app, sid, frame);
}}

std::unique_ptr<falconfix::SessionBase>
makeSession(falconfix::FIXApplication &app,
            const falconfix::SessionConfig &cfg,
            std::unique_ptr<falconfix::MessageLog> log,
            std::unique_ptr<falconfix::MessageStore> store) {{
    return std::make_unique<Session>(app, cfg, std::move(log), std::move(store));
}}

}} // namespace {ns}::engine
""")


def _write_inbound_dispatch_header(out_path: Path, ns: str, include_root: str, dictionary: Dictionary):
    members = _msgtype_members(dictionary)
    cases = []
    for message in dictionary.messages:
        name = message.name
        member = members.get(message.msgtype)
        if not member:
            continue
        if name in SESSION_MESSAGES:
            handler = SESSION_MESSAGES[name][1]
            call = f"falconfix::dispatchTypedSession(session, &SessionT::{handler}, app, sid, frame)"
        else:
            call = f"falconfix::dispatchTyped<messages::{name}>(session, app, sid, frame)"
        cases.append(f"    case MsgType::{member}: return {call};\n")

    with open_generated_file(out_path, encoding="utf-8") as fh:
        write_autogen_header(fh)
        fh.write(f"""#pragma once

#include <falconfix/session/dispatch.h>
#include <falconfix/session/session_rules.h>
#include <falconfix/session/session_tags.h>

#include <{include_root}/core/enums.h>
#include <{include_root}/utils/all_messages.h>

namespace {ns}::engine {{

template<typename SessionT>
inline FFStatus dispatchInbound(SessionT &session,
                                falconfix::FIXApplication &app,
                                const falconfix::SessionID &sid,
                                const falconfix::TCPFrameView &frame) noexcept {{
    using {ns}::enums::MsgType;

    MsgType msgType{{MsgType::UNKNOWN}};
    (void){ns}::enums::parse_MsgType(frame.msgType.data(), frame.msgType.data() + frame.msgType.size(), msgType);

    switch (msgType) {{
{"".join(cases)}    default:
        return session.sendReject(
            frame.msgSeqNum,
            falconfix::session_tags::MsgType,
            "unsupported message type",
            falconfix::RejectReason::InvalidMsgType
        );
    }}
}}

}} // namespace {ns}::engine
""")


def generate(engine_dir: Path, cpp_dir: Path, dictionary: Dictionary):
    errors = session_contract_errors(dictionary)
    if errors:
        raise ValueError("the dictionary does not have what the FIX session needs:\n  " + "\n  ".join(errors))

    ns = dictionary.namespace
    include_root = dictionary.include_root
    cpp_engine_dir = cpp_dir / "engine"
    engine_dir.mkdir(parents=True, exist_ok=True)
    cpp_engine_dir.mkdir(parents=True, exist_ok=True)

    _write_protocol_header(engine_dir / "protocol.h", ns, dictionary.version, dictionary.begin_string)
    _write_session_header(engine_dir / "session.h", ns, include_root, dictionary)
    _write_session_cpp(cpp_engine_dir / "session.cpp", ns, include_root)
    _write_inbound_dispatch_header(engine_dir / "inbound_dispatch.h", ns, include_root, dictionary)
    print(f"[ok] Generated engine files in {engine_dir} and {cpp_engine_dir}")
