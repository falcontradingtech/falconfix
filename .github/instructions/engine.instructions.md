---
applyTo: "src/engine/**,tests/engine/**"
---
# GENERATED CODE
Output of `falcongen/`. The final fix must live in the generator; a hand edit here is never the deliverable.

`src/engine/**`: do not edit. Change `falcongen/code/*.py` / `falcongen/config/*.yaml`, regenerate. Layout (messages/components/core/engine/utils) and the `FIXMessageRef` usage pattern: skill `engine-layout`.

`tests/engine/**` (FIX4.2/4.3/4.4) workflow:
1. Identify which module of `tests/generators/` emits the file.
2. Prototype the change in the `_tests.cpp`; build + run that suite to validate.
3. Port the validated change to the generator.
4. Regenerate: `python tests/generators/generate_tests.py --xml-file falcongen/templates/FIX44.xml`.
5. Rebuild, re-run `ctest -R engine`; confirm regenerated output matches the prototype.
