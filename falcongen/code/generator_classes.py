# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
generator_classes.py - Writes the .h and the .cpp of every message, of the header, of the trailer and of the components.
"""

from pathlib import Path

from code.class_header import header_file
from code.class_source import source_file
from code.common import open_generated_file, write_autogen_header
from code.cpp_class import Kind, build
from code.dictionary import Dictionary
from code.text_sizes import TextSizes


def generate(include_dir: Path, cpp_dir: Path, dictionary: Dictionary, sizes: TextSizes) -> None:
    """The folders have one for the messages and one for the components."""
    classes = [("messages", Kind.PART, part) for part in (dictionary.header, dictionary.trailer) if part]
    classes += [("messages", Kind.MESSAGE, message) for message in dictionary.messages]
    for component in dictionary.components:
        only_groups = all(item.kind == "group" for item in component.items)
        classes.append(("components", Kind.GROUPS_COMPONENT if only_groups else Kind.COMPONENT, component))

    for folder, kind, scope in classes:
        cls = build(dictionary, sizes, kind, scope)
        header = header_file(cls, dictionary.namespace, dictionary.include_root)
        source = source_file(cls, dictionary.namespace, dictionary.include_root, dictionary.begin_string)
        for path, text in ((include_dir / folder / f"{scope.name}.h", header),
                           (cpp_dir / folder / f"{scope.name}.cpp", source)):
            with open_generated_file(path, encoding="utf-8") as fh:
                write_autogen_header(fh)
                fh.write(text)
    print(f"[ok] Generated {len(classes)} classes in {include_dir} and {cpp_dir}")
