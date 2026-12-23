#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
Checks an installed package the way a program uses it: builds the examples of the package, against the package, and runs
them.

  python packaging/check_package.py <folder of the package> [<option of CMake>...]
"""

import os
import subprocess
import sys
import tempfile
from pathlib import Path


def main() -> int:
    package = Path(sys.argv[1]).resolve()
    options = sys.argv[2:]
    if "VCPKG_ROOT" in os.environ:  # the dependencies of the package, as the package itself was built
        toolchain = Path(os.environ["VCPKG_ROOT"], "scripts", "buildsystems", "vcpkg.cmake")
        manifest = Path(__file__).resolve().parent.parent
        options += [f"-DCMAKE_TOOLCHAIN_FILE={toolchain.as_posix()}", f"-DVCPKG_MANIFEST_DIR={manifest.as_posix()}"]
    examples = package / "share" / "falconfix" / "examples"
    with tempfile.TemporaryDirectory() as build:
        for command in (
            ["cmake", "-S", str(examples), "-B", build, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release",
             f"-DCMAKE_PREFIX_PATH={package.as_posix()}", *options],
            ["cmake", "--build", build],
            ["ctest", "--test-dir", build, "--output-on-failure", "--no-tests=error"],
        ):
            print("[run]", " ".join(command), flush=True)
            if subprocess.run(command).returncode != 0:
                return 1
    print("[ok] the package works")
    return 0


if __name__ == "__main__":
    sys.exit(main())
