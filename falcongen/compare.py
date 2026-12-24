#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
compare.py - What a change in the generator, or in the dictionaries, does to the generated code, which is not in git:

  python3 falcongen/compare.py [commit, by default HEAD] [--stat]

It generates the code and the tests of every XML of templates/ twice, with the files of the commit and with the ones of
the working folder, and shows the difference (--stat: only the files and the number of lines).
"""

import argparse
import io
import subprocess
import sys
import tarfile
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FOLDERS = ["falcongen", "tests/generators"]


def generate(root: Path, output: Path) -> None:
    for xml in sorted((root / "falcongen" / "templates").glob("*.xml")):
        for script in ("falcongen/falcon-gen.py", "tests/generators/generate_tests.py"):
            command = [sys.executable, "-B", str(root / script), "--xml-file", str(xml), "--output-dir", str(output)]
            result = subprocess.run(command, capture_output=True, text=True)
            if result.returncode != 0:  # one without what the session needs, for example
                print(f"[skip] {output.name}: {xml.name}: {result.stderr.strip().splitlines()[-1]}", file=sys.stderr)
                break


def main() -> int:
    parser = argparse.ArgumentParser(description="Compares the generated code of a commit with the one of now")
    parser.add_argument("commit", nargs="?", default="HEAD")
    parser.add_argument("--stat", action="store_true", help="only the files and the number of lines")
    args = parser.parse_args()

    archive = subprocess.run(["git", "archive", args.commit, *FOLDERS], cwd=ROOT, capture_output=True)
    if archive.returncode != 0:
        sys.exit(f"[error] {archive.stderr.decode().strip()}")
    with tempfile.TemporaryDirectory() as folder:
        base = Path(folder)
        with tarfile.open(fileobj=io.BytesIO(archive.stdout)) as tar:
            tar.extractall(base / "commit", filter="data")
        generate(base / "commit", base / "before")
        generate(ROOT, base / "after")
        command = ["git", "diff", "--no-index", *(["--stat"] if args.stat else []), "before", "after"]
        result = subprocess.run(command, cwd=base).returncode
    if result == 0:
        print("[ok] the generated code is the same")
    return result


if __name__ == "__main__":
    sys.exit(main())
