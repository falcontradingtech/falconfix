---
applyTo: "**/CMakeLists.txt,cmake/**,CMakePresets.json"
---
# CMake rules

- Use macros only: `add_test_custom(<name> [libs])`, `add_benchmark_custom(<name> [deps])`. Sources are globbed from the current dir.
- The engine is one library, `falconfix::client`, with every source of `src/cpp/`; each FIX dictionary is `falconfix::fix44` and so on, from `falconfix_add_dictionary` in `cmake/Dictionaries.cmake`; tests `<module>_tests`; benchmarks `<module>_bench` (`socket_boost_bench` for the sockets).
- Do not edit root `CMakeLists.txt` or `cmake/*.cmake` without approval.
- Presets: `windows-debug|windows-release|linux-debug|linux-release|macos-debug|macos-release`, and `*-package` to install (configure, build, test). Never create ad-hoc build dirs. If `build/<preset>` already exists, reuse it and build incrementally — don't reconfigure or wipe it.
- Min CMake 3.21; no `file(GLOB)` outside the macros; no absolute paths.
