---
applyTo: "**/CMakeLists.txt,cmake/**,CMakePresets.json"
---
# CMake rules

- Use macros only: `add_lib_custom(<target> STATIC|SHARED|INTERFACE [deps])`, `add_test_custom(<name> [libs])`, `add_app_custom(<name> [deps])`, `add_benchmark_custom(<name> [deps])`. Sources are globbed from the current dir.
- Targets are `falconfix_<module>`; each FIX dictionary is `falconfix::fix44` and so on, from `falconfix_add_dictionary` in `cmake/Dictionaries.cmake`; `falconfix_core` has only the common headers; tests `<module>_tests`; benchmarks `<module>_benchmark`.
- Do not edit root `CMakeLists.txt` or `cmake/*.cmake` without approval.
- Presets: `windows-debug|windows-release|linux-debug|linux-release|macos-debug|macos-release` (configure, build, test). Never create ad-hoc build dirs. If `build/<preset>` already exists, reuse it and build incrementally — don't reconfigure or wipe it.
- Min CMake 3.16; no `file(GLOB)` outside the macros; no absolute paths.
