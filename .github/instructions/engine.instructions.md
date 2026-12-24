---
applyTo: "build/*/generated/**"
---
# GENERATED CODE
Written by the build, from `falcongen/` (the code) and `tests/generators/` (its tests), for each dictionary of
`cmake/Dictionaries.cmake`. It is not in git, and the next generation overwrites a hand edit.

Layout and the `FIXMessageRef` usage pattern: skill `engine-layout`.

To change it:
1. Find the module of `falcongen/code/` or of `tests/generators/` that emits the file.
2. Optionally prototype in the generated file; build and run that suite.
3. Port the change to the generator and build again: CMake generates by itself, and only what changed is compiled.
4. Look at the effect with `python falcongen/compare.py`; run `ctest`.
