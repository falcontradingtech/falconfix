# FalconGen Usage Guide

This guide explains how to use the FalconGen tools to generate code, set the size of the text fields, and build/run benchmarks and roundtrip tests.

## 1. Generating Output and Code

FalconGen generates the C++ code from the XML; `tests/generators/` generates its tests. The main entry point is the Python script:

```
falcongen/falcon-gen.py
```

### Typical Usage

From the project root or the `falcongen/` directory, run:

```
python3 falcon-gen.py
```

This will process the protocol XML and generate output in:
- `falcongen/output/cpp/` (C++ source code)
- `falcongen/output/include/` (C++ headers)
- `falcongen/output/tests/` (test files, when run through `run.sh`)

## 2. The Size of the Text Fields

A text field holds up to 36 characters, so that a UUID fits. The fields written for a person to read hold 256: the ones
of the types `DATA` and `XMLDATA`, and the ones whose name ends in `Text`, `Desc`, `Issuer`, `Headline`, `Subject`, `URLLink`, `Dtls` or
`Parameters`.

A longer text is an error, never cut in silence: `toString` fails with `fix::validation::value_too_long` and the tag of
the field, and a message received with it is answered with a Reject.

To change the sizes, copy the example of your version, [`config/text_sizes_FIX42.ini`](config/text_sizes_FIX42.ini) or
[`config/text_sizes_FIX44.ini`](config/text_sizes_FIX44.ini). It lists every text field, commented, with its default size
and the messages that use it. Remove the `#` of the lines you need, change their sizes and pass the file with
`--config`, to `falcon-gen.py`, `run.sh` or `create_project.py`:

```ini
[defaults]
text = 36
free_text = 256

[fields]
ClOrdID = 64
SecurityDesc = 128 truncate   ; cut a longer text instead of refusing it
```

```
python3 falcon-gen.py --xml-file=templates/FIX44.xml --config=my_sizes.ini
```

For another dictionary, as the one of a broker, write its example with:

```
python3 falcon-gen.py --xml-file=broker.xml --write-config=my_sizes.ini
```

The names are the ones of the dictionary, and a size is the same in every message. A section, a name or a size that is not valid stops the generation and shows
the line. Every message carries the memory of its text fields, so large sizes make large messages.

### Editing samples.yaml
`tests/generators/samples.yaml` sets the values of the sample messages used by the tests: defaults, required fields and
overrides of a message. If missing, it is created when the tests are generated.

## 3. Building and Running Benchmarks

To build and run the FalconGen benchmarks, use the provided script:

```
./falcongen/build_and_run_bench.sh
```

This script will:
- Build the benchmark targets (using CMake and Ninja)
- Run the generated benchmarks
- Output results to the console and relevant log files

## 4. Building and Running Roundtrip Tests

To build and run the roundtrip protocol tests, use:

```
./falcongen/build_and_run_roundtrip_tests.sh
```

This script will:
- Build the roundtrip test targets
- Execute the tests
- Print a summary of the results

## Notes
- Make sure you have all prerequisites installed (Python 3, CMake, Ninja, C++ compiler, etc).
- If you modify a protocol XML or your INI, always re-run `falcon-gen.py` before building.
- For advanced usage or troubleshooting, check the comments in each script or the main project README.
