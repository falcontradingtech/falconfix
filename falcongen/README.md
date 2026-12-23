# FalconGen Usage Guide

This guide explains how to use the FalconGen tools to generate code, set the size of the text fields, and build/run benchmarks and roundtrip tests.

## 1. Generating the Code

The build runs the generator by itself, for each dictionary of `cmake/Dictionaries.cmake`, and writes to
`build/<preset>/generated/`: there is nothing to run by hand, and the generated code is not in git. A change in an XML, in
an INI or in the generator is applied by the next build.

To look at the code of a dictionary without building, from this folder:

```
python3 falcon-gen.py --xml-file=templates/FIX44.xml
python3 ../tests/generators/generate_tests.py --xml-file=templates/FIX44.xml --output-dir=output
```

They write:
- `output/fix44/include/falconfix/fix44/` (C++ headers)
- `output/fix44/src/` (C++ sources)
- `output/fix44/tests/` (the tests, by the second one)

To see what a change in the generator does to the code of every template, against the last commit or another one:

```
python3 compare.py [commit] [--stat]
```

## 2. The Size of the Text Fields

A text field holds up to 36 characters, so that a UUID fits. The fields written for a person to read hold 256: the ones
of the types `DATA` and `XMLDATA`, and the ones whose name ends in `Text`, `Desc`, `Issuer`, `Headline`, `Subject`, `URLLink`, `Dtls` or
`Parameters`.

A longer text is an error, never cut in silence: `toString` fails with `fix::validation::value_too_long` and the tag of
the field, and a message received with it is answered with a Reject.

To change the sizes, copy the example of your version, [`config/text_sizes_FIX42.ini`](config/text_sizes_FIX42.ini) or
[`config/text_sizes_FIX44.ini`](config/text_sizes_FIX44.ini). It lists every text field, commented, with its default size
and the messages that use it. Remove the `#` of the lines you need, change their sizes and pass the file with
`--config`, to `falcon-gen.py` or `create_project.py`, or with `CONFIG` in `falconfix_add_dictionary`:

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

## 3. Benchmarks and Roundtrip Tests

Both are built by CMake with the rest of the project, on every system. From the root of the repository:

```
cmake --build build/linux-release --target codec_bench
build/linux-release/benchmark/codec/codec_bench

ctest --test-dir build/linux-release -R RoundTrip_FIX4_4
```

## Notes
- Make sure you have all prerequisites installed (Python 3, CMake, Ninja, C++ compiler, etc).
- For advanced usage or troubleshooting, check the comments in each script or the main project README.
