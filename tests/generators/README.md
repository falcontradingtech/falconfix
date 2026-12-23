# tests/generators

Generate the tests of the sources `falcongen` writes. `falcongen/run.sh` runs both, for one dictionary.

| File | Role |
|---|---|
| `generate_tests.py` | Entry point: `--xml-file`, and optionally `--engine-dir`, `--tests-dir`, `--fix-version`, `--message-filter` |
| `samples.py`, `samples.yaml` | One sample of every message (`samples/fix_messages.h`) and its values |
| `roundtrip_tests.py` | `roundtrip.cpp`: decode and encode every sample, expect the same bytes |
| `component_tests.py` | `components/`, the serializer, parser and datetime tests of `utils/`, and the `CMakeLists.txt` |
| `message_tests.py`, `header_trailer_tests.py` | `messages/` |
| `enum_tests.py` | `utils/enums_tests.cpp` |
