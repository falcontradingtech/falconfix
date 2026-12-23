# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
indentation.py - The indentation of the generated C++: tabs.
"""

from pathlib import Path


def normalize_generated_indentation(base: Path) -> None:
    for path in base.rglob("*"):
        if path.suffix not in {".h", ".cpp"}:
            continue
        try:
            text = path.read_text(encoding="utf-8")
        except UnicodeDecodeError:
            # Fall back to latin-1 which accepts all byte values
            text = path.read_text(encoding="latin-1")
        lines = text.splitlines(keepends=True)
        changed = False
        normalized = []

        for line in lines:
            stripped = line.lstrip(" ")
            leading_spaces = len(line) - len(stripped)
            tabs = leading_spaces // 4
            remainder = leading_spaces % 4
            new_line = ("\t" * tabs) + (" " * remainder) + stripped
            if new_line != line:
                changed = True
            normalized.append(new_line)

        if changed:
            try:
                path.write_text("".join(normalized), encoding="utf-8")
            except UnicodeEncodeError:
                # Fall back to latin-1 if UTF-8 encoding fails
                path.write_text("".join(normalized), encoding="latin-1")
