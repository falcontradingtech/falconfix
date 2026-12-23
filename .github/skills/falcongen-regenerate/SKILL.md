---
name: falcongen-regenerate
description: Change the generated FIX code through falcongen, and verify. Use whenever the generator, a dictionary XML or its INI changes.
---
# Regenerate

The build generates the code of every dictionary of `cmake/Dictionaries.cmake` into `build/<preset>/generated/<name>/`
(`include`, `src`, `tests`). It is not in git and is never edited by hand.

1. Edit only `falcongen/code/*.py` (or `tests/generators/*.py`, for the tests).
2. `python falcongen/compare.py [commit] [--stat]` shows what changes in the generated code.
3. Build `windows-debug`: CMake runs again by itself, and only the files that changed are compiled. Then `ctest --preset windows-debug`.

Determinism: stable ordering, no timestamps in output.

## Generated tests
`tests/generators/generate_tests.py` produces, for each dictionary:
- utils tests (serializer/parser/datetime) and component tests (`component_tests.py`);
- message tests (`message_tests.py`);
- Header/Trailer tests (`header_trailer_tests.py`); enum tests (`enum_tests.py`) and the roundtrip (`roundtrip_tests.py`);
- the samples, `<falconfix/fix4x/samples/fix_messages.h>` (`samples.py`, `samples.yaml`).

Never fix coverage by editing a generated test: change the Python generator, or the change is lost. Generated Header tests must not touch private members (`NoHops`, `MAX_ENCODE_SIZE`); cover them through public decode/encode.

Hand-written tests (not generated, not reproduced in a fresh project): `tests/session/**`, `tests/logger/**`, and the other `tests/<module>/**` suites.

If a hand-edit to the generated code is requested, refuse and point to step 1.
