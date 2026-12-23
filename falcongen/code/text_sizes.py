# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
text_sizes.py - How many characters each text field holds: the defaults and the INI of the user, with the exceptions.

    [defaults]
    text = 36
    free_text = 256

    [fields]
    ClOrdID = 64
    SecurityDesc = 128 truncate

A longer text is an error, unless the field says truncate: then it is cut to the size.

example() writes this INI for a dictionary, with every text field in it and every line commented.
"""

import re
from dataclasses import dataclass, field
from pathlib import Path

from code.common import is_string_like
from code.dictionary import Dictionary

MAX_SIZE = 65535

# The fields written for a person to read, by the end of their name. The ones of the DATA types are free text too.
FREE_TEXT_NAMES = ("Text", "Desc", "Issuer", "Headline", "Subject", "URLLink", "Dtls", "Parameters")
FREE_TEXT_TYPES = ("DATA", "XMLDATA")

_VALUE = re.compile(r"(\d+)(\s+truncate)?")


@dataclass(frozen=True)
class TextSize:
    characters: int
    truncate: bool = False


@dataclass
class TextSizes:
    text: TextSize = TextSize(36)  # a UUID fits
    free_text: TextSize = TextSize(256)
    fields: dict[str, TextSize] = field(default_factory=dict)

    def of(self, name: str, fix_type: str) -> TextSize:
        if name in self.fields:
            return self.fields[name]
        is_free = fix_type in FREE_TEXT_TYPES or name.endswith(FREE_TEXT_NAMES)
        return self.free_text if is_free else self.text


def load(path: Path, dictionary: Dictionary) -> TextSizes:
    """Reads the INI. Anything it does not understand is an error with the line, never ignored."""
    types = dictionary.field_types()
    sizes = TextSizes()
    section = ""
    seen = set()
    for number, raw in enumerate(path.read_text(encoding="utf-8-sig").splitlines(), start=1):
        line = re.split(r"[#;]", raw, maxsplit=1)[0].strip()
        if not line:
            continue

        def fail(problem: str) -> ValueError:
            return ValueError(f"{path}:{number}: {problem}")

        if line.startswith("["):
            section = line[1:-1].strip() if line.endswith("]") else ""
            if section not in ("defaults", "fields"):
                raise fail(f"unknown section {line}, expected [defaults] or [fields]")
            continue
        name, equals, value = (part.strip() for part in line.partition("="))
        if not equals:
            raise fail(f"expected name = size, found {line}")
        if not section:
            raise fail(f"{name} is outside a section, expected [defaults] or [fields] before it")
        if (section, name) in seen:
            raise fail(f"{name} is repeated")
        seen.add((section, name))

        match = _VALUE.fullmatch(value)
        if not match or not 1 <= int(match[1]) <= MAX_SIZE:
            raise fail(f"invalid size for {name}: {value or 'nothing'}, expected 1 to {MAX_SIZE}, and truncate after it "
                       "to cut a longer text")
        size = TextSize(int(match[1]), truncate=bool(match[2]))
        if section == "defaults":
            if name not in ("text", "free_text"):
                raise fail(f"unknown default {name}, expected text or free_text")
            setattr(sizes, name, size)
        elif name not in types:
            raise fail(f"the dictionary has no field {name}")
        elif not is_string_like(types[name]):
            raise fail(f"{name} is not a text field, its type is {types[name]}")
        else:
            sizes.fields[name] = size
    return sizes


_EXAMPLE_HEADER = f"""\
# How many characters each text field of {{version}} holds.
#
# Copy this file, remove the # of the lines you need, change their sizes, from 1 to {MAX_SIZE}, and pass the copy to the
# generator with --config. With every line commented, the sizes are the defaults shown here.
#
# A longer text is an error. With truncate after the size, as in "Text = 128 truncate", it is cut instead.

[defaults]
# Every text field, except the free text ones. A UUID fits.
#text = {{text}}

# The fields written for a person to read: the ones of the types DATA and XMLDATA, and the ones whose name ends in
# Text, Desc, Issuer, Headline, Subject, URLLink, Dtls or Parameters.
#free_text = {{free_text}}

[fields]
# The size of a field is the same in every message. Above each one, where it is used.
"""


def example(dictionary: Dictionary) -> str:
    """The INI of the dictionary with the defaults: all its text fields, by name, and the messages that use them."""
    used_by = {}
    for scope in (dictionary.header, dictionary.trailer, *dictionary.messages):
        if scope:
            for name in {item.name for item in scope.walk()}:
                used_by.setdefault(name, []).append(scope.name)

    sizes = TextSizes()
    lines = [_EXAMPLE_HEADER.format(version=dictionary.version, text=sizes.text.characters,
                                    free_text=sizes.free_text.characters)]
    for entry in sorted(dictionary.fields, key=lambda entry: entry.name):
        if is_string_like(entry.type):
            size = sizes.of(entry.name, entry.type).characters
            lines.append(f"# {_summary(used_by.get(entry.name, []))}\n#{entry.name} = {size}\n")
    return "\n".join(lines)


def _summary(messages: list[str]) -> str:
    if not messages:
        return "Not used by any message"
    shown = ", ".join(messages[:3])
    return f"{shown} and {len(messages) - 3} more" if len(messages) > 3 else shown
