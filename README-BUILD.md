# Build Guide

The build is the same on Linux, macOS and Windows: CMake, with the presets of `CMakePresets.json`.

| System | Presets |
|---|---|
| Linux | `linux-debug`, `linux-release` |
| macOS | `macos-debug`, `macos-release` |
| Windows | `windows-debug`, `windows-release` |

The examples below use `linux-release`; use the preset of your system.

## Prerequisites

- CMake 3.21 or newer and Ninja
- a C++20 compiler: `g++`, `clang++`, or MSVC 2022 (on Windows, run CMake in a developer prompt, where `cl.exe` is found)
- Python 3.9 or newer, which generates the code of the FIX dictionaries
- vcpkg, with its folder in the environment variable `VCPKG_ROOT`. Without it, CMake looks for the dependencies in the system

```bash
export VCPKG_ROOT="$HOME/path/to/vcpkg"        # Linux and macOS
```

```powershell
$env:VCPKG_ROOT = "C:\path\to\vcpkg"            # Windows
```

## Build and Test

```
cmake --preset linux-release
cmake --build --preset linux-release
ctest --preset linux-release -j 8
```

Configuring is needed only once: the build runs CMake again when something changes. To build one target, or run some of
the tests:

```
cmake --build --preset linux-release --target session_tests
ctest --preset linux-release -R FIXSessionTests.ClientServerLogonHandshake
```

The test programs can run on their own too, with the filters of GoogleTest:

```
build/linux-release/tests/session/session_tests --gtest_filter=FIXSessionTests.ClientServerLogonHandshake
```

Options of your machine, such as another compiler, go in a `CMakeUserPresets.json`, which git ignores.

## Options

| Option | Default | |
|---|---|---|
| `FALCONFIX_BUILD_TESTS` | on | the unit tests |
| `FALCONFIX_BUILD_BENCHMARKS` | on | the benchmarks |
| `FALCONFIX_BUILD_EXAMPLES` | on | the examples |
| `FALCONFIX_CODE_COVERAGE` | off | measures the code coverage |
| `FALCONFIX_NATIVE_ARCH` | off | `-march=native` in Release: the result may not run on another CPU |

The first three are off when another project takes this one with `FetchContent`. To change one:
`cmake --preset linux-release -DFALCONFIX_NATIVE_ARCH=ON`.

## The Package

The presets `linux-package`, `macos-package` and `windows-package` build only the library, to install or to pack:

```
cmake --preset linux-package
cmake --build --preset linux-package
cmake --install build/linux-package --prefix <folder>
python packaging/check_package.py <folder>
cpack --config build/linux-package/CPackConfig.cmake
```

`check_package.py` builds the examples against the installed package and runs them. `cpack` packs the same files into a
`.tar.gz`, or a `.zip` on Windows. A project finds the package with `find_package(falconfix)` and
`-DCMAKE_PREFIX_PATH=<folder>`: it has the library, the headers, the generator, the XMLs and the examples.

It is built with the compiler of your system, for programs built with the same one. On Windows it is the Release library:
to build your program in Debug too, install the Debug one in the same folder, built with
`cmake --preset windows-package -B build/windows-package-debug -DCMAKE_BUILD_TYPE=Debug`.

## Benchmarks

```
cmake --build --preset linux-release --target codec_bench socket_boost_bench store_bench utils_bench
```

- `build/linux-release/benchmark/codec/codec_bench`
- `build/linux-release/benchmark/socket/socket_boost_bench`
- `build/linux-release/benchmark/store/store_bench`
- `build/linux-release/benchmark/utils/utils_bench`

`codec_bench` uses the samples of the generated tests, so it needs `FALCONFIX_BUILD_TESTS`, which is on by default.
Measure with the machine idle and, where the system allows it, with the CPU frequency fixed.

## Coverage

The coverage of each push and pull request is on [Codecov](https://app.codecov.io/gh/falcontradingtech/falconfix/). To
measure it on your machine, on Linux, with `lcov` and without optimization, which removes lines that the tests do run:

```bash
cmake --preset linux-debug -DFALCONFIX_CODE_COVERAGE=ON
cmake --build --preset linux-debug
ctest --preset linux-debug -j 8
lcov --directory build/linux-debug --capture --output-file coverage.info --ignore-errors negative,mismatch,inconsistent
lcov --remove coverage.info '*/vcpkg/*' '*/build/*' '*/usr/include/*' --output-file coverage.info --ignore-errors unused,inconsistent
lcov --list coverage.info
```

`--ignore-errors` as above needs `lcov` 2. On Windows, run `all_tests.exe`, the program with all the tests, under
[OpenCppCoverage](https://github.com/OpenCppCoverage/OpenCppCoverage), as `.github/workflows/ci-windows.yml` does. Go back
with `-DFALCONFIX_CODE_COVERAGE=OFF`: a build with coverage is slower and cannot be installed.

## When something fails

- **vcpkg does not find the commit of the baseline**: your clone is old. Update it with
  `git -C "$VCPKG_ROOT" fetch --all --tags --prune`.
- **An editor that needs `compile_commands.json`**: it is in `build/<preset>/`.
- **To start from zero**: `cmake --preset linux-release --fresh` (CMake 3.24), or delete the folder of the preset.
