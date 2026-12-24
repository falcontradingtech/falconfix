# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
"""The model of the dictionary: what it reads, what it refuses, and the cut down to some messages."""

import importlib
import importlib.util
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

dictionary = importlib.import_module("code.dictionary")
generator_codec = importlib.import_module("code.generator_codec")

FIELDS = "<field number='1' name='Account' type='string'/><field number='11' name='ClOrdID' type='STRING'/>" \
         "<field number='78' name='NoAllocs' type='NUMINGROUP'/><field number='79' name='AllocAccount' type='STRING'/>" \
         "<field number='58' name='Text' type='STRING'/>"
COMPONENTS = "<component name='Outer'><component name='Inner'/><field name='Text'/></component>" \
             "<component name='Inner'><group name='NoAllocs'><field name='AllocAccount' required='Y'/></group></component>"
MESSAGES = "<message name='Order' msgtype='D'><component name='Outer'/><field name='ClOrdID' required='Y'/></message>" \
           "<message name='Other' msgtype='U1' msgcat='admin'><field name='Account'/><field name='Account'/></message>"


class DictionaryModel(unittest.TestCase):
    def load(self, fields=FIELDS, components=COMPONENTS, messages=MESSAGES, version=None):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "FIX.xml"
            path.write_text(
                f"<fix major='4' minor='4'><header/><trailer/><messages>{messages}</messages>"
                f"<components>{components}</components><fields>{fields}</fields></fix>",
                encoding="utf-8",
            )
            return dictionary.load(path, version=version)

    def test_the_model(self):
        loaded = self.load()
        order, other = loaded.messages
        self.assertEqual((loaded.version, loaded.namespace), ("FIX4.4", "fix44"))
        self.assertEqual(loaded.field_types()["Account"], "STRING")
        self.assertEqual([(item.kind, item.name) for item in order.items], [("component", "Outer"), ("field", "ClOrdID")])
        self.assertEqual(order.first_tag().name, "NoAllocs")
        self.assertEqual(order.tag_names(), ["NoAllocs", "Text", "ClOrdID"])
        self.assertEqual([item.name for item in order.walk()],
                         ["Outer", "Inner", "NoAllocs", "AllocAccount", "Text", "ClOrdID"])
        self.assertTrue(order.items[1].required)
        self.assertEqual((other.msgcat, len(other.items)), ("admin", 1))

    def test_what_names_a_missing_component(self):
        loaded = self.load(components="<component name='Outer'><field name='Text'/><component name='Inner' required='Y'/></component>"
                                      "<component name='Inner'><group name='NoAllocs' required='Y'><field name='AllocAccount'/></group></component>")
        outer = loaded.messages[0].items[0]
        self.assertFalse(outer.required)
        self.assertEqual(outer.target.required_tag().name, "NoAllocs")
        self.assertIsNone(self.load().messages[0].items[0].target.required_tag())

    def test_the_given_version_wins(self):
        self.assertEqual(self.load(version="4.2").version, "FIX4.2")

    def test_begin_string_is_the_version_of_the_session(self):
        self.assertEqual(self.load().begin_string, "FIX.4.4")
        self.assertEqual(self.load(version="4.2").begin_string, "FIX.4.2")
        for version in ("FIX5.0", "FIX5.0SP2"):
            loaded = self.load(version=version)
            self.assertEqual((loaded.version, loaded.begin_string), (version, "FIXT.1.1"))

    def test_only_some_messages(self):
        cut = self.load().only(["Other"])
        self.assertEqual([message.name for message in cut.messages], ["Other"])
        self.assertEqual([field.name for field in cut.fields], ["Account"])
        self.assertEqual(cut.components, [])
        cut = self.load().only(["Order"])
        self.assertEqual([scope.name for scope in cut.components], ["Outer", "Inner"])
        self.assertNotIn("Account", cut.field_types())
        with self.assertRaisesRegex(ValueError, "messages not found in the dictionary: Missing"):
            self.load().only(["Missing"])

    def test_what_is_not_defined(self):
        with self.assertRaisesRegex(ValueError, "Outer has the component Inner, which the dictionary does not define"):
            self.load(components="<component name='Outer'><component name='Inner'/></component>")
        with self.assertRaisesRegex(ValueError, "Order has the field Price, which the dictionary does not define"):
            self.load(messages="<message name='Order' msgtype='D'><field name='Price'/></message>")

    def test_repeated_names(self):
        with self.assertRaisesRegex(ValueError, "the dictionary repeats fields: Text"):
            self.load(fields=FIELDS + "<field number='99' name='Text' type='STRING'/>")

    def test_the_length_of_a_data_field_is_the_field_before_it(self):
        fields = ("<field number='95' name='RawDataLength' type='LENGTH'/><field number='96' name='RawData' type='DATA'/>"
                  "<field number='348' name='IssuerLen' type='INT'/><field number='349' name='Issuer' type='data'/>"
                  "<field number='58' name='Text' type='STRING'/><field number='78' name='NoAllocs' type='NUMINGROUP'/>")

        def message(name, *names):
            return f"<message name='{name}' msgtype='{name}'>" + "".join(f"<field name='{n}'/>" for n in names) + "</message>"

        inner = "<group name='NoAllocs'><field name='IssuerLen'/><field name='Issuer'/></group></message>"
        loaded = self.load(fields=fields, components="",
                           messages=message("A", "RawDataLength", "RawData", "Text").replace("</message>", inner))
        self.assertEqual(loaded.messages[0].data_lengths(), {"RawData": "RawDataLength"})
        self.assertEqual(loaded.data_lengths(), {"RawData": "RawDataLength", "Issuer": "IssuerLen"})

        loaded = self.load(fields=fields, components="", messages=message("A", "RawDataLength", "Text", "RawData"))
        self.assertEqual(loaded.data_lengths(), {})
        for messages in (message("A", "RawDataLength", "RawData") + message("B", "IssuerLen", "RawData"),
                         message("A", "RawDataLength", "RawData") + message("B", "RawDataLength", "Issuer")):
            with self.assertRaises(ValueError):
                self.load(fields=fields, components="", messages=messages).data_lengths()

    def test_the_constant_of_a_tag(self):
        self.assertEqual(generator_codec._tag_constant(8), ("uint32_t", "0x00003d38u"))
        self.assertEqual(generator_codec._tag_constant(5001), ("uint64_t", "0x0000003d31303035ull"))
        with self.assertRaisesRegex(ValueError, "too large"):
            generator_codec._tag_constant(10000000)

    def test_every_template_loads(self):
        for path in sorted((FALCONGEN / "templates").glob("*.xml")):
            with self.subTest(path.name):
                self.assertTrue(dictionary.load(path).messages)


if __name__ == "__main__":
    unittest.main()
