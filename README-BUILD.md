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
- the environment variable `VCPKG_ROOT` with the folder of your vcpkg installation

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
ctest --preset linux-release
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

## `compile_commands.json`

The presets write it to `build/<preset>/compile_commands.json`.

## Notes

- If `VCPKG_ROOT` is missing, configuration stops immediately.
- If `vcpkg.json` changes and vcpkg reports that the manifest has no baseline, refresh it with `"$VCPKG_ROOT/vcpkg" x-update-baseline --add-initial-baseline` before configuring again.
- Benchmark comparison code expects the release preset output under `build/linux-release`, so keep that preset available.
- If vcpkg reports that the baseline commit is missing locally, update your local clone with `git -C "$VCPKG_ROOT" fetch --all --tags --prune`.

## About Ignored Files and Directories

Build artifacts, temporary files, editor settings, local dependencies, and generated `compile_commands.json` files are intentionally ignored. Each developer should generate these locally after cloning the repository so the repo stays portable and free from machine-specific paths.

## Code Coverage

Code coverage reports are generated in CI/CD pipelines and uploaded to [Codecov](https://app.codecov.io/gh/falcontradingtech/falconfix/).

### Local Coverage Report (Linux)

To generate a local coverage report on Linux:

```bash
export VCPKG_ROOT="$HOME/path/to/vcpkg"
export CXXFLAGS="--coverage"
export LDFLAGS="--coverage"

cmake --preset linux-release
cmake --build --preset linux-release
ctest --preset linux-release

# Generate coverage report
lcov --directory build/linux-release --capture --output-file coverage.info
lcov --remove coverage.info '*/vcpkg/*' '*/build/*' '*/usr/include/*' --output-file coverage.info
lcov --list coverage.info
```

### Coverage on Windows

On Windows, use [OpenCppCoverage](https://opencppcoverage.codeplex.com/) on the tests of the `windows-release` preset. The CI/CD workflow handles coverage automatically.

### Viewing Coverage Reports

Coverage reports are automatically uploaded to [Codecov](https://app.codecov.io/gh/falcontradingtech/falconfix/) on every push to `main` and pull request.

