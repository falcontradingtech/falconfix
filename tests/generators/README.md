# tests/generators

Generate the tests of the sources `falcongen` writes. The build runs both, for each dictionary
(`cmake/FalconfixDictionaryTests.cmake`), and writes the tests to `build/<preset>/generated/<name>/tests/`.

| File | Role |
|---|---|
| `generate_tests.py` | Entry point: `--xml-file` and `--output-dir`, and optionally `--fix-version`, `--message-filter` |
| `samples.py`, `samples.yaml` | One sample of every message (`samples/fix_messages.h`) and its values |
| `roundtrip_tests.py` | `roundtrip.cpp`: decode and encode every sample, expect the same bytes |
| `component_tests.py` | `components/`, and the serializer and datetime tests of `utils/` |
| `message_tests.py`, `header_trailer_tests.py` | `messages/` |
| `enum_tests.py` | `utils/enums_tests.cpp` |
