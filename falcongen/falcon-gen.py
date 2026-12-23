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

from code import generator_classes
from code import generator_codec
from code import generator_engine
from code import generator_enums
from code import generator_fields
from code import generator_types
from code.common import (
    emit_common_macros,
    emit_datetime_header,
    generated_tree,
)
from code.dictionary import load
from code import text_sizes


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
                        help="Where the folder of the dictionary goes, such as fix44")

    parser.add_argument("--name",
                        dest="name",
                        type=str,
                        help="The name expected for the dictionary, such as fix44: another one is an error")

    parser.add_argument("--fix-version",
                        dest="fix_version",
                        type=str,
                        help="Override FIX version")

    parser.add_argument("--message-filter",
                        dest="message_filter",
                        type=str,
                        help="Generate only the named FIX message(s) and their dependencies (comma-separated)")


    parser.add_argument("--config",
                        dest="config",
                        type=str,
                        help="INI with the size of the text fields that differ from the defaults")

    parser.add_argument("--write-config",
                        dest="write_config",
                        type=str,
                        help="Write an example of that INI, with every text field of the XML, and generate nothing")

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
    if args.name and args.name != dictionary.namespace:
        raise ValueError(f"{xml_path} is of {dictionary.version}, whose name is {dictionary.namespace}, not {args.name}")
    sizes = text_sizes.load(Path(args.config), dictionary) if args.config else text_sizes.TextSizes()
    if args.message_filter:
        names = [part.strip() for part in args.message_filter.split(",") if part.strip()]
        if not names:
            sys.exit("[error] --message-filter was provided but no message names were parsed")
        dictionary = generator_engine.select_messages(dictionary, names)
        print(f"[run] message filter active: {', '.join(names)}")

    if args.write_config:
        try:
            with open(args.write_config, "x", encoding="utf-8", newline="\n") as file:
                file.write(text_sizes.example(dictionary))
        except FileExistsError:
            sys.exit(f"[error] {args.write_config} already exists, and it may have been edited")
        print(f"[ok] example written: {args.write_config}")
        return

    # Each dictionary has its own folder: output/fix44/include/falconfix/fix44 and output/fix44/src.
    base = Path(args.output_dir) / dictionary.namespace
    with generated_tree(base / "include") as include, generated_tree(base / "src") as cpp_dir:
        include_dir = include / dictionary.include_root
        core_dir = include_dir / "core"
        utils_dir = include_dir / "utils"

        emit_common_macros(utils_dir, dictionary.namespace)
        emit_datetime_header(utils_dir, dictionary.namespace, dictionary.include_root)

        generator_types.generate(core_dir, dictionary)
        generator_enums.generate(core_dir, dictionary)
        generator_fields.generate(core_dir, dictionary, sizes)
        generator_codec.generate(core_dir, utils_dir, dictionary)
        generator_classes.generate(include_dir, cpp_dir, dictionary, sizes)
        generator_engine.generate(include_dir / "engine", cpp_dir, dictionary)

    print(f"[ok] FalconFIX generated at: {base}")


# ============================================================
# ENTRY POINT
# ============================================================

if __name__ == "__main__":
    try:
        args = parse_args()
        run_code(args)
    except ValueError as e:  # a mistake in the dictionary or in the INI
        sys.exit(f"[error] {e}")
    except Exception as e:
        print(f"[error] {e}")
        raise
