# Contributing to FalconFIX

Thank you for contributing to FalconFIX! This document covers the main requirements and workflow for submitting changes.

## Getting Started

1. **Fork the repository** on GitHub.
2. **Clone your fork:**

   ```bash
   git clone https://github.com/YOUR_USERNAME/falconfix.git
   cd falconfix
   git remote add upstream https://github.com/falcontradingtech/falconfix.git
   ```

## Development Setup

### Prerequisites

* C++20 compiler (GCC 11+, MSVC 2022, Clang 14+)
* CMake 3.21+ (for the presets)
* Python 3.9+
* Ninja
* Git
* vcpkg

### Linux

```bash
sudo apt-get update
sudo apt-get install -y cmake ninja-build pkg-config build-essential

git clone https://github.com/Microsoft/vcpkg.git
./vcpkg/bootstrap-vcpkg.sh

export VCPKG_ROOT=$(pwd)/vcpkg
cmake --preset linux-release
cmake --build --preset linux-release
```

### macOS

```bash
brew install cmake ninja pkg-config

git clone https://github.com/Microsoft/vcpkg.git
./vcpkg/bootstrap-vcpkg.sh

export VCPKG_ROOT=$(pwd)/vcpkg
cmake --preset macos-release
cmake --build --preset macos-release
```

### Windows

In a developer prompt of Visual Studio, where `cl.exe` is found:

```powershell
choco install cmake ninja -y

git clone https://github.com/Microsoft/vcpkg.git
.\vcpkg\bootstrap-vcpkg.bat

$env:VCPKG_ROOT = "$(Get-Location)\vcpkg"
cmake --preset windows-release
cmake --build --preset windows-release
```

## Making Changes

### Branches

Use descriptive names:

* `feature/description`
* `fix/description`
* `docs/description`
* `refactor/description`
* `perf/description`

Example:

```bash
git checkout -b fix/session-timeout-handling
```

### Commits

* Use imperative mood (`Add feature`, not `Added feature`)
* Keep the first line under 50 characters
* Reference issues when applicable (`Fix #123`)
* Add context in the commit body when needed

## Testing

All contributions must:

* Pass all existing tests on **Linux, macOS and Windows**
* Include appropriate tests for new functionality
* Maintain or improve coverage
* Achieve at least **80% coverage for new code** and **90%+ for critical paths**

Run tests with:

```
cmake --build --preset linux-release      # or macos-release, windows-release
ctest --preset linux-release
```

## Code Quality

* **Codacy:** No quality regressions or new critical issues.
* **Duplication:** Avoid duplication in manually written code. The generated FIX code is not in git: it is written to the build folder.
* **Formatting:** Follow `.clang-format` and run `clang-format` before committing.
* **Documentation:** Document public APIs and non-obvious implementation decisions.
* **Dependencies:** Avoid unnecessary dependencies.

### C++ Guidelines

* Use C++20 features appropriately
* Prefer const correctness
* Avoid exceptions in performance-critical paths
* Document thread-safety assumptions
* Use `FFStatus` for error propagation
* Profile performance-sensitive changes

## Pull Requests

Before submitting:

```bash
git fetch upstream
git rebase upstream/main
```

Then run the full test suite and verify coverage and Codacy results.

Create the PR from your fork with:

* A clear title and description
* Related issues (`Closes #123`)
* Explanation of **what and why**
* Any breaking changes
* Testing performed

### PR Checklist

* [ ] Builds without warnings on Linux, macOS and Windows
* [ ] All tests pass
* [ ] Coverage maintained or improved
* [ ] clang-format applied
* [ ] Documentation updated
* [ ] No unnecessary dependencies
* [ ] Performance impact evaluated where applicable

Maintainers will review the PR and may request changes before merging.

## Building

The presets of `CMakePresets.json` are `linux-*`, `macos-*` and `windows-*`, each with `-debug` and `-release`. The
output goes to `build/<preset>/`.

```
cmake --preset linux-debug                              # configure, once
cmake --build --preset linux-debug                      # everything
cmake --build --preset linux-debug --target my_target   # one target
cmake --preset linux-debug --fresh                      # configure again from zero (CMake 3.24+)
```

## Performance

FalconFIX is a **high-performance** library. Performance regressions must be justified and documented. Include benchmark results for performance-critical changes.

## Questions

* See `README-BUILD.md` for build details
* Open an issue for questions
* Contact the maintainers through GitHub

Thank you for helping make FalconFIX better! 🚀