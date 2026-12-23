# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
"""The sizes of the text fields: the defaults, the INI of the user, its errors, and what they change in the code."""

import importlib
import importlib.util
import re
import sys
import tempfile
import unittest
from pathlib import Path

FALCONGEN = Path(__file__).resolve().parents[2] / "falcongen"

# The generator's package is named "code", as the module of the standard library: load ours by its path.
_spec = importlib.util.spec_from_file_location(
    "code", FALCONGEN / "code" / "__init__.py", submodule_search_locations=[str(FALCONGEN / "code")]
)
_package = importlib.util.module_from_spec(_spec)
sys.modules["code"] = _package
_spec.loader.exec_module(_package)

text_sizes = importlib.import_module("code.text_sizes")
dictionary = importlib.import_module("code.dictionary")
cpp_class = importlib.import_module("code.cpp_class")
class_header = importlib.import_module("code.class_header")
class_source = importlib.import_module("code.class_source")
TextSize = text_sizes.TextSize

FIX44 = dictionary.load(FALCONGEN / "templates" / "FIX44.xml")


class TextSizes(unittest.TestCase):
    def load(self, text):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "sizes.ini"
            path.write_text(text, encoding="utf-8")
            return text_sizes.load(path, FIX44)

    def test_defaults(self):
        sizes = text_sizes.TextSizes()
        for name, fix_type, size in (("ClOrdID", "STRING", 36), ("Currency", "CURRENCY", 36), ("Text", "STRING", 256),
                                     ("SecurityDesc", "STRING", 256), ("EncodedText", "DATA", 256)):
            self.assertEqual(sizes.of(name, fix_type), TextSize(size), name)

    def test_the_examples_match_the_dictionaries(self):
        for version in ("FIX42", "FIX44"):
            with self.subTest(version):
                parsed = dictionary.load(FALCONGEN / "templates" / f"{version}.xml")
                path = FALCONGEN / "config" / f"text_sizes_{version}.ini"
                example = path.read_text(encoding="utf-8")
                self.assertEqual(example, text_sizes.example(parsed), "write it again with --write-config")
                self.assertEqual(text_sizes.load(path, parsed), text_sizes.TextSizes())

    def test_the_lines_of_an_example_are_valid(self):
        example = text_sizes.example(FIX44)
        self.assertIn("\n# News\n#Headline = 256\n", example)

        sizes = self.load(re.sub(r"(?m)^#(?=\w)", "", example))
        defaults = text_sizes.TextSizes()
        self.assertEqual((sizes.text, sizes.free_text), (defaults.text, defaults.free_text))
        self.assertEqual(sizes.fields, {field.name: defaults.of(field.name, field.type) for field in FIX44.fields
                                        if text_sizes.is_string_like(field.type)})

    def test_the_ini(self):
        sizes = self.load("# mine\n[defaults]\ntext = 40\nfree_text=100 truncate\n\n[fields]\n"
                          "ClOrdID = 64 ; long ids\nText = 512   truncate\n")
        self.assertEqual(sizes.of("ClOrdID", "STRING"), TextSize(64))
        self.assertEqual(sizes.of("Text", "STRING"), TextSize(512, truncate=True))
        self.assertEqual(sizes.of("Account", "STRING"), TextSize(40))
        self.assertEqual(sizes.of("Headline", "STRING"), TextSize(100, truncate=True))

    def test_an_error_names_the_line(self):
        for text, line, problem in (
            ("[field]\n", 1, "unknown section"),
            ("ClOrdID = 64\n", 1, "outside a section"),
            ("[fields]\n\nClOrdId = 64\n", 3, "no field ClOrdId"),
            ("[fields]\nPrice = 64\n", 2, "Price is not a text field"),
            ("[fields]\nText\n", 2, "expected name = size"),
            ("[fields]\nText = 64\nText = 65\n", 3, "Text is repeated"),
            ("[defaults]\nTEXT = 64\n", 2, "unknown default TEXT"),
            *((f"[fields]\nText = {value}\n", 2, "invalid size for Text")
              for value in ("", "0", "65536", "-1", "abc", "64 cut", "64truncate")),
        ):
            with self.subTest(text), self.assertRaisesRegex(ValueError, rf"sizes\.ini:{line}: .*{problem}"):
                self.load(text)

    def test_the_generated_code(self):
        sizes = self.load("[fields]\nClOrdID = 64\nText = 128 truncate\n")
        order = next(message for message in FIX44.messages if message.name == "NewOrderSingle")
        cls = cpp_class.build(FIX44, sizes, cpp_class.Kind.MESSAGE, order)
        header = class_header.header_file(cls, "fix44", "FIX4.4")
        source = class_source.source_file(cls, "fix44", "FIX4.4", "FIX.4.4")
        self.assertIn("types::STRING<64> m_ClOrdID{};", header)
        self.assertIn("types::STRING<128> m_Text{};", header)
        self.assertIn("case field_id::ClOrdID: if (len > 64) [[unlikely]] { return FF_FIX_PARSE_ERR(VALUE_TOO_LONG, tag); }", source)
        self.assertIn("m_ClOrdID.truncated()", source)
        self.assertIn("case field_id::Text: setText({begin, len});", source)
        self.assertNotIn("m_Text.truncated()", source)


if __name__ == "__main__":
    unittest.main()
