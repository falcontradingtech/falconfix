#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
Generates the tests of the sources falcongen wrote for one dictionary:
  - <engine>/include/<FIX_VERSION>/samples/   one sample of every message
  - <tests>/<FIX_VERSION>/                    roundtrip, components, messages and utils tests

It runs after falcongen/falcon-gen.py, with the same dictionary and filter (falcongen/run.sh runs both):
  python3 tests/generators/generate_tests.py --xml-file falcongen/templates/FIX44.xml
"""

import argparse
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
SAMPLES_CONFIG = Path(__file__).resolve().parent / "samples.yaml"

# The generator's package is named "code", as a module of the standard library: ours comes first.
sys.path.insert(0, str(REPO_ROOT / "falcongen"))

from code.common import normalize_generated_indentation  # noqa: E402
from code.dictionary import Dictionary, load  # noqa: E402
from code.generator_engine import select_messages  # noqa: E402

import component_tests  # noqa: E402
import enum_tests  # noqa: E402
import header_trailer_tests  # noqa: E402
import message_tests  # noqa: E402
import roundtrip_tests  # noqa: E402
import samples  # noqa: E402


def generate(dictionary: Dictionary, engine_dir: Path, tests_dir: Path) -> None:
    version = dictionary.version
    samples_dir = engine_dir / "include" / version / "samples"
    samples.generate(samples_dir, SAMPLES_CONFIG, dictionary)
    normalize_generated_indentation(samples_dir)

    version_dir = tests_dir / version
    for tests in (component_tests, enum_tests, message_tests, header_trailer_tests, roundtrip_tests):
        tests.generate(engine_dir, version_dir, version)


def main() -> None:
    parser = argparse.ArgumentParser(description="Generates the tests of the sources falcongen wrote")
    parser.add_argument("--xml-file", type=Path, required=True, help="the dictionary the sources came from")
    parser.add_argument("--engine-dir", type=Path, default=REPO_ROOT / "src" / "engine",
                        help="where falcon-gen.py wrote include/ and cpp/ (default: src/engine)")
    parser.add_argument("--tests-dir", type=Path, default=REPO_ROOT / "tests" / "engine",
                        help="where the tests go (default: tests/engine)")
    parser.add_argument("--fix-version", help="the version given to falcon-gen.py, if any")
    parser.add_argument("--message-filter", help="the messages given to falcon-gen.py, if any (comma-separated)")
    args = parser.parse_args()

    dictionary = load(args.xml_file, version=args.fix_version)
    messages = [name.strip() for name in (args.message_filter or "").split(",") if name.strip()]
    if messages:
        dictionary = select_messages(dictionary, messages)
    generate(dictionary, args.engine_dir, args.tests_dir)


if __name__ == "__main__":
    main()
