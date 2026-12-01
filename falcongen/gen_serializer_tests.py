# -*- coding: utf-8 -*-
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
Standalone helper to (re)generate, directly into the real repo tree:
  - tests/engine/<FIX_VERSION>/utils/serializer_tests.cpp
  - tests/engine/<FIX_VERSION>/utils/parser_tests.cpp
  - tests/engine/<FIX_VERSION>/utils/datetime_tests.cpp
  - tests/engine/<FIX_VERSION>/CMakeLists.txt            (add_subdirectory only)
  - tests/engine/<FIX_VERSION>/components/CMakeLists.txt (add_test_custom)
  - tests/engine/<FIX_VERSION>/utils/CMakeLists.txt      (add_test_custom)

for FIX4.2, FIX4.3 and FIX4.4.
"""

from pathlib import Path
import sys

from code.generator_components_tests import (
	_generate_serializer_tests_content,
	_generate_parser_tests_content,
	_generate_datetime_tests_content,
	ensure_engine_version_cmakelists,
	generate_all_component_tests,
)
import gen_header_trailer_tests
import gen_message_tests

REPO_ROOT = Path(__file__).resolve().parent.parent
VERSIONS = ["FIX4.2", "FIX4.3", "FIX4.4"]

# Optional filter: python gen_serializer_tests.py FIX4.4 [FIX4.3 ...]
selected = [a for a in sys.argv[1:] if a in VERSIONS] or VERSIONS

for version in selected:
	engine_dir = REPO_ROOT / "tests" / "engine"

	out_dir = engine_dir / version / "utils"
	out_dir.mkdir(parents=True, exist_ok=True)

	serializer_file = out_dir / "serializer_tests.cpp"
	serializer_file.write_text(_generate_serializer_tests_content(version), encoding="utf-8")
	print(f"[ok] {serializer_file}")

	parser_file = out_dir / "parser_tests.cpp"
	parser_file.write_text(_generate_parser_tests_content(version), encoding="utf-8")
	print(f"[ok] {parser_file}")

	datetime_file = out_dir / "datetime_tests.cpp"
	datetime_file.write_text(_generate_datetime_tests_content(version), encoding="utf-8")
	print(f"[ok] {datetime_file}")

	ensure_engine_version_cmakelists(engine_dir / version, version)

	stats = generate_all_component_tests(
		REPO_ROOT / "src" / "engine" / "include" / version,
		engine_dir / version / "components",
		version,
	)
	print(f"[ok] component tests {version}: {stats['generated']} generated")

	gen_message_tests.generate_version(version)
	gen_header_trailer_tests.generate_version(version)