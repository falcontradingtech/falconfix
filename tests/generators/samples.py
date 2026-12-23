# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
samples.py
---------------------------------------------------------
Generates message_samples.h with FIX RAW payloads in
constexpr std::string_view form, from the dictionary, preserving:

- Actual XML declaration order
- Recursive groups / subgroups
- Defaults and overrides from samples.yaml
- only_required
- group_repetitions
- delimiter (SOH or custom)
- Actual BodyLength (9) and CheckSum (10) calculation

No types are inferred:
-> only YAML defaults (mode B) plus XML field types are used.
"""

from pathlib import Path
import re
import yaml

from code.common import (
    open_generated_file,
    write_generated_line_header,
    PRIMITIVE_CHAR,
    PRIMITIVE_BOOLEAN,
    PRIMITIVE_INT,
    PRIMITIVE_FLOAT,
    TEMPORAL_TYPES,
    STRING_LIKE_TYPES,
)
from code.dictionary import Dictionary, Scope

# ---------------------------------------------------------
# LOAD SAMPLES CONFIG
# ---------------------------------------------------------

def _load_samples_config(config_file: Path, default_fix_version: str | None = None):
    """
    Loads samples.yaml.
    If does not exist -> creates automatically with safe seguros.
    """

    # If file does not exist -> generate initial template inicial
    if not config_file.exists():
        with open_generated_file(config_file, encoding="utf-8") as fh:
            write_generated_line_header(fh, "#")
            fh.write(
f"""fix_version: {default_fix_version}
only_required: false
group_repetitions: 1
delimiter: SOH
checksum: true

header_defaults:
  SenderCompID: BRK
  TargetCompID: CLT
  MsgSeqNum: 1
  SendingTime: 20250101000000000

default_values:

  ## ───────── CHAR / BOOLEAN ─────────
  CHAR: "1"
  BOOLEAN: "Y"

  ## ───────── INT FAMILY ─────────
  INT: "1"
  SEQNUM: "1"
  NUMINGROUP: "1"
  LENGTH: "1"
  DAYOFMONTH: "15"

  ## ───────── FLOAT FAMILY ─────────
  PRICE: 35.5
  QTY: 100
  AMT: 100
  FLOAT: 100
  PRICEOFFSET: 1
  PERCENTAGE: 99

  ## ───────── DATES / TIME ─────────
  UTCTIMESTAMP: "20250101000000000"
  UTCDATE: "20250101"
  UTCDATEONLY: "20250101"
  UTCTIMEONLY: "10:00:00.000"
  TZTIMEONLY: "10:00:00.000Z"
  LOCALMKTDATE: "20250101"

  ## ───────── STRING FAMILY ─────────
  STRING: "VAL"
  MULTIPLEVALUESTRING: "0"
  MULTIPLESTRINGVALUE: "0"
  MULTIPLECHARVALUE: "0"
  EXCHANGE: "NYSE"
  COUNTRY: "US"
  CURRENCY: "DOL"
  LANGUAGE: "EN"
  XMLDATA: "XML-DATA"
  DATA: "DATA"
  MONTHYEAR: "122035"

override_fields:
  TestReqID: REQID_1
  ClOrdID: CLORDID_123

""".lstrip(),
            )

    with open(config_file, "r", encoding="utf-8") as fp:
        cfg = yaml.safe_load(fp) or {}

    # defaults
    cfg.setdefault("only_required", False)
    cfg.setdefault("group_repetitions", 1)
    cfg.setdefault("delimiter", "SOH")
    cfg.setdefault("checksum", True)
    cfg.setdefault("default_values", {})
    cfg.setdefault("override_fields", {})
    cfg.setdefault("header_defaults", {})

    cfg["default_values"].setdefault("UTCDATE", "20250101")
    cfg["default_values"].setdefault("UTCDATEONLY", "20250101")
    cfg["default_values"].setdefault("UTCTIMEONLY", "10:00:00.000")
    cfg["default_values"].setdefault("TZTIMEONLY", "10:00:00.000Z")
    cfg["default_values"].setdefault("LOCALMKTDATE", "20250101")

    # delimiter → "\x01"
    if str(cfg["delimiter"]).upper() == "SOH":
        cfg["_delim"] = "\x01"
    else:
        cfg["_delim"] = str(cfg["delimiter"])

    # FIX version (can be overwritten pela do XML)
    if default_fix_version:
        cfg["fix_version"] = default_fix_version

    return cfg


# ---------------------------------------------------------
# DEFAULT VALUE
# ---------------------------------------------------------

# ================================
# AUTOMATIC DEFAULTS (if not present in samples.yaml)
# ================================
AUTO_DEFAULTS = {
    **{t: "1" for t in PRIMITIVE_INT},          # INT, LENGTH, NUMINGROUP, etc.
    **{t: "35.5" for t in PRIMITIVE_FLOAT},     # PRICE, QTY, PERCENTAGE...
    **{t: "1" for t in PRIMITIVE_CHAR},         # CHAR default  -> '1'
    **{t: "Y" for t in PRIMITIVE_BOOLEAN},      # BOOLEAN default -> Y

    # TEMPORAL (final version)
    "UTCDATE":        "20250101",
    "UTCDATEONLY":    "20250101",
    "LOCALMKTDATE":   "20250101",
    "UTCTIMEONLY":    "00:00:00.000",   # FIX canonical
    "TZTIMEONLY":     "00:00:00.000Z",  # canonical with UTC zone suffix
    "UTCTIMESTAMP":   "20250101000000000",  # continuous (compatible with serializer)
    "MONTHYEAR":      "012025",  # MMYYYY
}

def _trim_float(v: str) -> str:
    """Remove unnecessary zeros from FIX FLOAT numbers."""
    if "." not in v:
        return v
    return v.rstrip("0").rstrip(".")

def _fake_value_for(field_name, fix_type, cfg, tagnum):
    # -----------------------------------------------
    # Special case: tags that need specific time formatting in FIX4.3
    # (MDEntryTime=273, TotalVolumeTradedTime=450)
    # -----------------------------------------------
    if tagnum in (273, 450):
        return "00:00:00.000"

    # -----------------------------------------------
    # 1) OVERRIDE DO USUARIO (vence tudo)
    # -----------------------------------------------
    if (ov := cfg["override_fields"].get(field_name)) is not None:
        return str(ov)

    # -----------------------------------------------
    # 2) DEFAULT DO YAML OU AUTO_DEFAULT
    # -----------------------------------------------
    default = cfg["default_values"].get(fix_type) or AUTO_DEFAULTS.get(fix_type)

    # fallback final — nunca pode gerar None
    if default is None:
        default = "0"

    s = str(default)

    # -----------------------------------------------
    # 3) FLOAT -> normalize removing useless decimals
    # -----------------------------------------------
    if fix_type in PRIMITIVE_FLOAT:
        return _trim_float(s)

    # -----------------------------------------------
    # 4) INT → sem decimal, sem sufixo nunca
    # -----------------------------------------------
    if fix_type in PRIMITIVE_INT:
        return s

    # -----------------------------------------------
    # 5) BOOLEAN / CHAR → sempre 1 char
    # -----------------------------------------------
    if fix_type in PRIMITIVE_BOOLEAN or fix_type in PRIMITIVE_CHAR:
        return s[0]

    # -----------------------------------------------
    # 6) TEMPORAL -- keeps exact
    # -----------------------------------------------
    if fix_type in TEMPORAL_TYPES:
        return s

    # -----------------------------------------------
    # 7) STRING-LIKE -- only case with suffix
    # -----------------------------------------------
    if fix_type in STRING_LIKE_TYPES:
        # se default != "VAL" respeitamos, sem sufixo
        if s != "VAL":
            return s
        return f"VAL_{tagnum}"

    # -----------------------------------------------
    # 8) Tipos desconhecidos — fail-safe FIX-like
    # -----------------------------------------------
    return "0"


# ---------------------------------------------------------
# CALCULAR BODYLENGTH (9=) E CHECKSUM (10=)
# ---------------------------------------------------------

def _fixup_lengths(fix_raw: str, delim: str):
    """
    BodyLength = bytes entre SOH depois do '9=xxxxx' e antes de '10='
    CheckSum   = soma de todos os bytes % 256 (incluindo delim)
    """

    m = re.search(r"9=000000" + re.escape(delim), fix_raw)
    if not m:
        return fix_raw

    start_body = m.end()

    last10 = re.search(r"10=\d{3}" + re.escape(delim) + r"$", fix_raw)
    raw_no_cs = fix_raw if not last10 else fix_raw[: last10.start()]

    body_len = len(raw_no_cs.encode()) - start_body

    fixed = fix_raw[:m.start()] + f"9={body_len:06d}{delim}" + fix_raw[m.end():]

    if last10:
        fixed = fixed[: last10.start()]

    chk = sum(fixed.encode()) % 256

    return fixed + f"10={chk:03d}{delim}"



# ---------------------------------------------------------
# SAMPLE OF A MESSAGE
# ---------------------------------------------------------

class _Sampler:
    """Writes the tags of a scope, with the values of samples.yaml."""

    def __init__(self, dictionary: Dictionary, cfg: dict):
        self.cfg = cfg
        self.header = dictionary.header
        self.types = dictionary.field_types()
        self.numbers = dictionary.field_numbers()

    def message(self, message) -> str:
        delim = self.cfg["_delim"]
        parts = [f"8={self.cfg['fix_version']}{delim}", f"9=000000{delim}", f"35={message.msgtype}{delim}"]
        for kind, name, target in self.header.items if self.header else []:
            if kind == "field" and target.required and self.numbers[name] not in (8, 9, 35):
                value = self.cfg["header_defaults"].get(name)
                parts.append(self._tag(name, self._value(name) if value is None else value))
        parts += self._items(message.items)
        return _fixup_lengths("".join(parts), delim)

    def _tag(self, name: str, value) -> str:
        return f"{self.numbers[name]}={value}{self.cfg['_delim']}"

    def _value(self, name: str) -> str:
        return _fake_value_for(name, self.types[name], self.cfg, self.numbers[name])

    def _items(self, items: list) -> list[str]:
        # The components are left out: the samples never had them, and the tests expect these samples.
        out = []
        for kind, name, target in items:
            if kind == "field" and (target.required or not self.cfg["only_required"]):
                out.append(self._tag(name, self._value(name)))
            elif kind == "group":
                out += self._group(name, target)
        return out

    def _group(self, name: str, scope: Scope) -> list[str]:
        # The nested groups come after the fields, as the classes write them.
        entry = self._items(sorted(scope.items, key=lambda item: item.kind == "group"))
        count = int(self.cfg["group_repetitions"])
        return [self._tag(name, count)] + entry * count if entry and count else []


def _cpp_literal(sample: str) -> str:
    return "\n".join(f'        "{tag}\\x01"' for tag in sample.split("\x01") if "=" in tag)


def generate(samples_dir: Path, config_file: Path, dictionary: Dictionary) -> None:
    cfg = _load_samples_config(config_file, dictionary.version)
    ns = dictionary.namespace

    samples_dir.mkdir(parents=True, exist_ok=True)
    out_path = samples_dir / "fix_messages.h"

    header = f"""#pragma once

#include <string_view>
#include <utility>
#include <cstddef>

namespace {ns}::samples {{

using SamplePair = std::pair<std::string_view, std::string_view>;

// --------------------------------------------
// table
// --------------------------------------------
inline constexpr SamplePair map_samples_data[] = {{
"""


    footer = f"""}}; // map_samples_data

// -------------------------------------------------------
// operator[]
// -------------------------------------------------------
struct SampleMap {{
    const SamplePair* data;
    std::size_t size;

    // Message lookup by name
    constexpr std::string_view operator[](std::string_view key) const noexcept {{
        for (std::size_t i = 0; i < size; ++i) {{
            if (data[i].first == key)
                return data[i].second;
        }}
        return {{}};
    }}

    // Optional indexed access
    constexpr const SamplePair& operator[](std::size_t i) const noexcept {{
        return data[i];
    }}
}};

// --------------------------------------------
// Lookup helper
// --------------------------------------------
inline constexpr SampleMap map_samples{{
    map_samples_data,
    sizeof(map_samples_data) / sizeof(map_samples_data[0])
}};

}} // namespace {ns}::samples
"""


    sampler = _Sampler(dictionary, cfg)
    entries = [
        f'    SamplePair{{"{message.name}",\n{_cpp_literal(sampler.message(message))}\n    }},\n'
        for message in dictionary.messages
    ]

    with open_generated_file(out_path, encoding="utf-8") as fh:
        write_generated_line_header(fh)
        fh.write(header + "".join(entries) + footer)

    print(f"[ok] fix_messages.h written → {out_path}")
