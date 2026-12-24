#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
Generates the tests of the sources falcongen wrote for one dictionary:
  - <output>/fix44/tests/                             roundtrip, components, messages and utils tests
  - <output>/fix44/tests/include/falconfix/fix44/     one sample of every message, in samples/fix_messages.h

It runs after falcongen/falcon-gen.py, with the same dictionary, filter and output folder. The build runs both
(cmake/FalconfixDictionaryTests.cmake); by hand:
  python3 tests/generators/generate_tests.py --xml-file falcongen/templates/FIX44.xml --output-dir output
"""

import argparse
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
SAMPLES_CONFIG = Path(__file__).resolve().parent / "samples.yaml"

# The generator's package is named "code", as a module of the standard library: ours comes first.
sys.path.insert(0, str(REPO_ROOT / "falcongen"))

from code.common import generated_tree  # noqa: E402
from code.dictionary import Dictionary, load  # noqa: E402
from code.generator_engine import select_messages  # noqa: E402

import component_tests  # noqa: E402
import enum_tests  # noqa: E402
import header_trailer_tests  # noqa: E402
import message_tests  # noqa: E402
import roundtrip_tests  # noqa: E402
import samples  # noqa: E402


def generate(dictionary: Dictionary, output_dir: Path) -> None:
    base = output_dir / dictionary.namespace
    include_dir = base / "include" / dictionary.include_root
    with generated_tree(base / "tests") as tests_dir:
        samples_dir = tests_dir / "include" / dictionary.include_root / "samples"
        samples.generate(samples_dir, SAMPLES_CONFIG, dictionary)
        component_tests.generate(include_dir, base / "src", tests_dir, dictionary.version)
        enum_tests.generate(include_dir, tests_dir, dictionary.version)
        message_tests.generate(base / "src", tests_dir, dictionary.version)
        header_trailer_tests.generate(base / "src", tests_dir, dictionary.version)
        roundtrip_tests.generate(samples_dir, tests_dir, dictionary.version)


def main() -> None:
    parser = argparse.ArgumentParser(description="Generates the tests of the sources falcongen wrote")
    parser.add_argument("--xml-file", type=Path, required=True, help="the dictionary the sources came from")
    parser.add_argument("--output-dir", type=Path, required=True, help="the one given to falcon-gen.py")
    parser.add_argument("--fix-version", help="the version given to falcon-gen.py, if any")
    parser.add_argument("--message-filter", help="the messages given to falcon-gen.py, if any (comma-separated)")
    args = parser.parse_args()

    dictionary = load(args.xml_file, version=args.fix_version)
    messages = [name.strip() for name in (args.message_filter or "").split(",") if name.strip()]
    if messages:
        dictionary = select_messages(dictionary, messages)
    generate(dictionary, args.output_dir)


if __name__ == "__main__":
    main()
