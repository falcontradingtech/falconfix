# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#!/usr/bin/env python3

from __future__ import annotations

import argparse
import json
import shutil
import subprocess
import sys
import tempfile
from datetime import datetime, timezone
from pathlib import Path


ROOT_DIR = Path(__file__).resolve().parent
DEFAULT_XML_TEMPLATE = ROOT_DIR / "falcongen" / "templates" / "FIX44.xml"
DEFAULT_OUTPUT_DIR = ROOT_DIR / "falconfix-lib"
BUILD_DIR = ROOT_DIR / "build" / "deploy"

# In the order of the link. The one of the dictionary, falconfix_<name>, comes before them.
FRAMEWORK_LIBRARIES = {
    "falconfix_config": "src/cpp/config",
    "falconfix_session": "src/cpp/session",
    "falconfix_logger": "src/cpp/logger",
    "falconfix_connection": "src/cpp/connection",
    "socket": "src/cpp/socket",
}


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Generate FalconFix protocol code, build release artifacts, and stage a deploy folder.",
    )
    parser.add_argument(
        "xml_template",
        nargs="?",
        default=str(DEFAULT_XML_TEMPLATE),
        help=f"Path to the FIX XML template. Default: {DEFAULT_XML_TEMPLATE}",
    )
    parser.add_argument(
        "output_dir",
        nargs="?",
        default=str(DEFAULT_OUTPUT_DIR),
        help=f"Deploy output directory. Default: {DEFAULT_OUTPUT_DIR}",
    )
    return parser.parse_args()


def run_command(command: list[str], cwd: Path) -> None:
    printable = " ".join(str(part) for part in command)
    print(f"[run] ({cwd}) {printable}", flush=True)
    subprocess.run(command, cwd=cwd, check=True)


def reset_directory(path: Path) -> None:
    if path.exists():
        shutil.rmtree(path)
    path.mkdir(parents=True, exist_ok=True)


def copy_tree_contents(source_dir: Path, destination_dir: Path) -> None:
    if not source_dir.exists():
        raise FileNotFoundError(f"Missing source directory: {source_dir}")

    destination_dir.mkdir(parents=True, exist_ok=True)
    for child in source_dir.iterdir():
        destination = destination_dir / child.name
        if child.is_dir():
            shutil.copytree(child, destination, dirs_exist_ok=True)
        else:
            shutil.copy2(child, destination)


def write_deploy_cmake(output_dir: Path, name: str) -> None:
    cmake_dir = output_dir / "cmake"
    cmake_dir.mkdir(parents=True, exist_ok=True)
    libraries = [f"falconfix_{name}", *FRAMEWORK_LIBRARIES]
    imports = "\n".join(f"_falconfix_import_static(FalconFix::{library} lib{library}.a)" for library in libraries)
    linked = ";".join(f"FalconFix::{library}" for library in libraries)

    content = f"""include_guard(GLOBAL)

set(_falconfix_root "${{CMAKE_CURRENT_LIST_DIR}}/..")

find_package(fmt REQUIRED)
find_package(spdlog REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(Boost REQUIRED)
find_package(Threads REQUIRED)

function(_falconfix_import_static target_name file_name)
    if(TARGET ${{target_name}})
        return()
    endif()

    add_library(${{target_name}} STATIC IMPORTED GLOBAL)
    set_target_properties(${{target_name}} PROPERTIES
        IMPORTED_LOCATION "${{_falconfix_root}}/libs/${{file_name}}"
    )
endfunction()

{imports}

if(NOT TARGET FalconFix::falconfix)
    add_library(FalconFix::falconfix INTERFACE IMPORTED GLOBAL)
    set_target_properties(FalconFix::falconfix PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${{_falconfix_root}}/include"
        INTERFACE_COMPILE_DEFINITIONS "FALCONFIX_ENABLE_{name.upper()}"
        INTERFACE_LINK_LIBRARIES "{linked};fmt::fmt;spdlog::spdlog;OpenSSL::SSL;OpenSSL::Crypto;Boost::boost;Threads::Threads"
    )
endif()
"""

    (cmake_dir / "FalconFixDeploy.cmake").write_text(content, encoding="utf-8")


def write_manifest(output_dir: Path, xml_template: Path, name: str) -> None:
    manifest = {
        "generated_at_utc": datetime.now(timezone.utc).isoformat(),
        "xml_template": str(xml_template),
        "dictionary": name,
        "libraries": [f"lib{library}.a" for library in (f"falconfix_{name}", *FRAMEWORK_LIBRARIES)],
        "compile_definitions": [f"FALCONFIX_ENABLE_{name.upper()}"],
        "include_roots": ["include"],
        "cmake_helper": "cmake/FalconFixDeploy.cmake",
    }
    (output_dir / "manifest.json").write_text(json.dumps(manifest, indent=2), encoding="utf-8")


def build(xml_template: Path, name: str) -> None:
    """Builds in a folder of its own, with this dictionary only and without the tests, the benchmarks and the coverage."""
    BUILD_DIR.mkdir(parents=True, exist_ok=True)
    dictionaries = BUILD_DIR / "Dictionaries.cmake"
    dictionaries.write_text(f'falconfix_add_dictionary({name} "{xml_template.as_posix()}")\n', encoding="utf-8")
    options = ["BUILD_TESTS=OFF", "BUILD_BENCHMARKS=OFF", "CODE_COVERAGE=OFF", f"DICTIONARIES_FILE={dictionaries}"]
    run_command(
        ["cmake", "-S", str(ROOT_DIR), "-B", str(BUILD_DIR), "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release"]
        + [f"-DFALCONFIX_{option}" for option in options],
        cwd=ROOT_DIR,
    )
    run_command(
        ["cmake", "--build", str(BUILD_DIR), "--target", f"falconfix_{name}", *FRAMEWORK_LIBRARIES], cwd=ROOT_DIR
    )


def dictionary_name(xml_template: Path) -> str:
    """The name of the generated folder, such as fix44, is the one of the dictionary."""
    with tempfile.TemporaryDirectory() as folder:
        generator = ROOT_DIR / "falcongen" / "falcon-gen.py"
        run_command(
            [sys.executable, "-B", str(generator), "--xml-file", str(xml_template), "--output-dir", folder], cwd=ROOT_DIR
        )
        return next(Path(folder).iterdir()).name


def main() -> int:
    args = parse_args()
    xml_template = Path(args.xml_template).expanduser().resolve()
    output_dir = Path(args.output_dir).expanduser().resolve()

    if not xml_template.is_file():
        print(f"[error] XML template not found: {xml_template}", file=sys.stderr)
        return 1

    if output_dir == ROOT_DIR:
        print("[error] output directory cannot be the project root.", file=sys.stderr)
        return 1

    name = dictionary_name(xml_template)
    include_dir = output_dir / "include"
    libs_dir = output_dir / "libs"

    print(f"[info] xml template : {xml_template}", flush=True)
    print(f"[info] dictionary   : {name}", flush=True)
    print(f"[info] deploy dir   : {output_dir}", flush=True)

    build(xml_template, name)

    reset_directory(output_dir)
    copy_tree_contents(ROOT_DIR / "src" / "include", include_dir)
    copy_tree_contents(BUILD_DIR / "generated" / name / "include", include_dir)

    libs_dir.mkdir(parents=True, exist_ok=True)
    shutil.copy2(BUILD_DIR / f"libfalconfix_{name}.a", libs_dir)
    for library, folder in FRAMEWORK_LIBRARIES.items():
        shutil.copy2(BUILD_DIR / folder / f"lib{library}.a", libs_dir)

    write_deploy_cmake(output_dir, name)
    write_manifest(output_dir, xml_template, name)

    print("[ok] deploy package created successfully", flush=True)
    print(f"[ok] include dir: {include_dir}", flush=True)
    print(f"[ok] libs dir   : {libs_dir}", flush=True)
    print(f"[ok] cmake file : {output_dir / 'cmake' / 'FalconFixDeploy.cmake'}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
