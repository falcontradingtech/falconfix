# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
"""The generator refuses a dictionary without what the session needs, and says what is missing."""

import copy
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

engine = importlib.import_module("code.generator_engine")
xml_parser = importlib.import_module("code.xml_parser")


class SessionContract(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.fix44 = xml_parser.parse(FALCONGEN / "templates" / "FIX44.xml")

    def message(self, spec, name):
        return next(message for message in spec["messages"] if message["name"] == name)

    def test_the_templates_have_what_the_session_needs(self):
        for name in ("FIX42.xml", "FIX44.xml"):
            spec = xml_parser.parse(FALCONGEN / "templates" / name)
            self.assertEqual(engine.session_contract_errors(spec), [], name)

    def test_a_missing_message(self):
        spec = copy.deepcopy(self.fix44)
        spec["messages"] = [message for message in spec["messages"] if message["name"] != "Logon"]
        self.assertEqual(engine.session_contract_errors(spec), ["there is no Logon message (MsgType A)"])

    def test_a_missing_field(self):
        spec = copy.deepcopy(self.fix44)
        reject = self.message(spec, "Reject")
        reject["fields"] = [field for field in reject["fields"] if field["name"] != "RefTagID"]
        spec["header"]["fields"] = [f for f in spec["header"]["fields"] if f["name"] != "PossDupFlag"]
        self.assertEqual(
            engine.session_contract_errors(spec), ["the header has no PossDupFlag", "Reject has no RefTagID"]
        )

    def test_a_wrong_msgtype_stops_the_generation(self):
        spec = copy.deepcopy(self.fix44)
        self.message(spec, "Logout")["msgtype"] = "U5"
        with tempfile.TemporaryDirectory() as folder:
            with self.assertRaisesRegex(ValueError, "Logout has the MsgType U5, expected 5"):
                engine.generate(Path(folder) / "include" / "FIX4.4" / "engine", spec)


if __name__ == "__main__":
    unittest.main()
