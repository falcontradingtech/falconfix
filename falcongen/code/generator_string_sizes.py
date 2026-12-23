# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
generator_string_sizes.py - Writes config/string_sizes.yaml, the size of each string field, when there is none.
"""

import yaml
from pathlib import Path

from code.common import classify_fix_type, open_generated_file, write_generated_line_header
from code.dictionary import Dictionary

# ---------------------------------------------------------------------
# Types that depend on size (STRING-like)
# ---------------------------------------------------------------------
STRING_TYPES = {
    "STRING",
    "MULTIPLEVALUESTRING",
    "MULTIPLESTRINGVALUE",
    "MULTIPLECHARVALUE",
    "EXCHANGE",
    "COUNTRY",
    "CURRENCY",
    "LANGUAGE",
    "XMLDATA",
    "DATA",
    "MONTHYEAR",
}

def _generate(dictionary: Dictionary, yaml_path: Path) -> None:
    out = {
        "default": 32,
        "categories": {
            "id": 32,
            "medium_id": 64,
            "large_id": 128,
        },
        "fields": {},
    }

    fields_map = out["fields"]

    for f in dictionary.fields:
        name = f.name
        ftype = f.type

        category = classify_fix_type(ftype)

        # we want only STRING-like
        if category != "string":
            continue

        if ftype in STRING_TYPES:
            # heuristic: decides size based on name
            lname = name.lower()

            if "id" in lname and "cl" not in lname:
                size = 32
            elif "symbol" in lname:
                size = 64
            elif "security" in lname:
                size = 64
            elif "xml" in lname or "data" in lname:
                size = 128
            else:
                size = 32

            fields_map[name] = size

    with open_generated_file(yaml_path, encoding="utf-8") as fh:
        write_generated_line_header(fh, "#")
        fh.write(yaml.dump(out, sort_keys=False))

    print(f"[ok] Generated string_sizes.yaml: {yaml_path}")


def generate_if_missing(dictionary: Dictionary, yaml_path: Path) -> None:
    if yaml_path.exists():
        print(f"[ok] Using existing {yaml_path}")
        return
    yaml_path.parent.mkdir(parents=True, exist_ok=True)
    _generate(dictionary, yaml_path)
