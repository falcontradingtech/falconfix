#!/usr/bin/env python3
# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo


"""
FalconFIX: offline C++ code generator for FIX protocol XML dictionaries.
"""

import argparse
import sys
from pathlib import Path

from code import generator_codec
from code import generator_components
from code import generator_components_cpp
from code import generator_engine
from code import generator_enums
from code import generator_fields
from code import generator_messages
from code import generator_messages_cpp
from code import generator_string_sizes
from code import generator_types
from code.common import (
    emit_common_macros,
    emit_datetime_header,
    ensure_base_include_structure,
    get_components_path,
    get_core_path,
    get_engine_path,
    get_messages_path,
    get_utils_path,
    load_string_size_map,
    normalize_generated_indentation,
)
from code.dictionary import load


# ============================================================
# CLI
# ============================================================
class SingleLineHelp(argparse.HelpFormatter):
    """Compact formatter: does not break lines, keeps everything aligned."""

    def _split_lines(self, text, width):
        return [text]

    def _format_action(self, action):
        parts = []

        # ex:   --flag, -f
        opts = ", ".join(action.option_strings)

        if action.metavar:
            opts = f"{opts} {action.metavar}"

        # nice standard fixed alignment
        parts.append(f"  {opts:<30}")

        # help text
        if action.help:
            parts.append(action.help)

        return "".join(parts) + "\n"

    def _format_action_invocation(self, action):
        if not action.option_strings:
            return super()._format_action_invocation(action)

        parts = ", ".join(action.option_strings)

        if action.metavar:
            parts += f" {action.metavar}"

        return parts

def parse_args():
    parser = argparse.ArgumentParser(
        prog="falcon-gen.py",
        description="FalconFIX-gen — offline C++ code generator for FIX XML",
        add_help=True,
        formatter_class=SingleLineHelp
    )

    # Required
    parser.add_argument("--xml-file",
                        dest="xml_file",
                        type=str,
                        help="FIX XML file")

    # Optional
    parser.add_argument("--output-dir",
                        dest="output_dir",
                        type=str,
                        default="output",
                        help="Base folder")

    parser.add_argument("--fix-version",
                        dest="fix_version",
                        type=str,
                        help="Override FIX version")

    parser.add_argument("--message-filter",
                        dest="message_filter",
                        type=str,
                        help="Generate only the named FIX message(s) and their dependencies (comma-separated)")


    # Templates (store_true → without metavar!)
    parser.add_argument("--string-size-template",
                        dest="generate_string_size_template",
                        action="store_true",
                        help="Generate string_sizes.yaml template")

    return parser.parse_args()


# ============================================================
# MAIN
# ============================================================

def run_code(args):
    if not args.xml_file:
        sys.exit("[error] missing --xml-file")

    xml_path = Path(args.xml_file)
    if not xml_path.exists():
        sys.exit(f"[error] XML not found: {xml_path}")

    dictionary = load(xml_path, version=args.fix_version)
    if args.message_filter:
        names = [part.strip() for part in args.message_filter.split(",") if part.strip()]
        if not names:
            sys.exit("[error] --message-filter was provided but no message names were parsed")
        dictionary = generator_engine.select_messages(dictionary, names)
        print(f"[run] message filter active: {', '.join(names)}")

    string_sizes = Path("config") / "string_sizes.yaml"
    generator_string_sizes.generate_if_missing(dictionary, string_sizes)
    if args.generate_string_size_template:
        return
    load_string_size_map(string_sizes)

    base = Path(args.output_dir)
    ensure_base_include_structure(base, dictionary.version)
    core_dir = get_core_path()
    utils_dir = get_utils_path()
    cpp_dir = base / "cpp" / dictionary.version

    emit_common_macros(utils_dir, dictionary.namespace)
    emit_datetime_header(utils_dir, dictionary.namespace, dictionary.version)

    generator_types.generate(core_dir, dictionary)
    generator_enums.generate(core_dir, dictionary)
    generator_fields.generate(core_dir, dictionary)
    generator_codec.generate(core_dir, utils_dir, dictionary)
    generator_components.generate(get_components_path(), dictionary)
    generator_components_cpp.generate(cpp_dir / "components", dictionary)
    generator_messages.generate(get_messages_path(), dictionary)
    generator_messages_cpp.generate(cpp_dir / "messages", dictionary)
    generator_engine.generate(get_engine_path(), dictionary)

    normalize_generated_indentation(base)

    print(f"[ok] FalconFIX generated at: {base}")


# ============================================================
# ENTRY POINT
# ============================================================

if __name__ == "__main__":
    try:
        args = parse_args()
        run_code(args)
    except Exception as e:
        print(f"[error] {e}")
        raise
