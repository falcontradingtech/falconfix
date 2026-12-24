# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
dictionary.py - The FIX dictionary: the XML is read here, once, into the model every generator uses.

The header, the trailer, a message, a component and a repeating group are all a Scope: a name and its items, in the
order of the XML. An item is a field, a group or a component, and a component item leads to the scope of that
component. Names are already C++ identifiers and types are upper case.
"""

# The XML is a file of who builds, like the source code: defusedxml would be one more package for everyone to install.
import xml.etree.ElementTree as ET  # nosec B405  # nosemgrep
from dataclasses import dataclass, field, replace
from pathlib import Path
from typing import Iterator, NamedTuple, Optional, Union

from code.common import (
    include_root_from_version,
    namespace_from_version,
    normalize_name,
    normalize_version_string,
)


# The types whose value may have any byte, the separator included: another field before it has its length.
DATA_TYPES = ("DATA", "XMLDATA")


@dataclass
class FieldValue:
    """One of the values the dictionary lists for a field."""
    enum: str
    description: str


@dataclass
class Field:
    """A field of the <fields> section."""
    number: int
    name: str
    type: str
    values: list[FieldValue]


@dataclass
class FieldUse:
    """A field inside a scope."""
    is_length: bool = False
    is_data: bool = False


class Item(NamedTuple):
    """An entry of a scope. The target is a FieldUse, or the Scope of the group or component."""
    kind: str  # "field", "group" or "component"
    name: str
    target: Union[FieldUse, "Scope"]
    required: bool = False


@dataclass
class Scope:
    name: str
    items: list[Item] = field(default_factory=list)

    def has_groups(self) -> bool:
        return any(item.kind == "group" for item in self.items)

    def field_names(self) -> set[str]:
        """The fields directly in this scope."""
        return {item.name for item in self.items if item.kind == "field"}

    def first_tag(self) -> Optional[Item]:
        """The field or group that starts this scope on the wire, looking into the components."""
        for item in self.items:
            if item.kind != "component":
                return item
            nested = item.target.first_tag()
            if nested:
                return nested
        return None

    def required_tag(self) -> Optional[Item]:
        """The first required field or group, looking into the required components."""
        for item in self.items:
            found = item if item.kind != "component" else item.target.required_tag()
            if item.required and found:
                return found
        return None

    def tag_names(self) -> list[str]:
        """The fields and group counters of this scope and its components, without what is inside the groups."""
        names = {}
        for item in self.items:
            names |= dict.fromkeys(item.target.tag_names() if item.kind == "component" else [item.name])
        return list(names)

    def walk(self) -> Iterator[Item]:
        """Every item, into the groups and the components."""
        for item in self.items:
            yield item
            if item.kind != "field":
                yield from item.target.walk()

    def data_lengths(self) -> dict[str, str]:
        """The fields of raw data directly in this scope, each one with the field before it, which has its length."""
        return {data.name: length.name for length, data in zip(self.items, self.items[1:])
                if length.kind == data.kind == "field" and length.target.is_length and data.target.is_data}


@dataclass
class Message(Scope):
    msgtype: str = ""
    msgcat: str = "app"


@dataclass
class Dictionary:
    version: str  # "FIX4.4"
    fields: list[Field]
    header: Optional[Scope]
    trailer: Optional[Scope]
    messages: list[Message]
    components: list[Scope]

    @property
    def namespace(self) -> str:
        return namespace_from_version(self.version)

    @property
    def include_root(self) -> str:
        return include_root_from_version(self.version)

    @property
    def begin_string(self) -> str:
        """What goes in tag 8. From FIX 5.0 on it is the version of the session, not the one of the messages."""
        number = self.version.removeprefix("FIX")
        return f"FIX.{number}" if number.startswith("4.") else "FIXT.1.1"

    def field_types(self) -> dict[str, str]:
        return {entry.name: entry.type for entry in self.fields}

    def field_numbers(self) -> dict[str, int]:
        return {entry.name: entry.number for entry in self.fields}

    def data_lengths(self) -> dict[str, str]:
        """Every field of raw data with the field that has its length."""
        scopes = [scope for scope in (self.header, self.trailer, *self.messages, *self.components) if scope]
        pairs = {}
        for scope in scopes:
            scopes.extend(item.target for item in scope.items if item.kind == "group")
            for data, length in scope.data_lengths().items():
                if pairs.setdefault(data, length) != length:
                    raise ValueError(f"the dictionary has two lengths for {data}: {pairs[data]} and {length}")
        lengths = list(pairs.values())
        _check_unique(lengths, "the length of more than one data field")
        return pairs

    def only(self, names: list[str]) -> "Dictionary":
        """The dictionary cut down to some messages, in this order, and what they depend on."""
        messages = {message.name: message for message in self.messages}
        missing = [name for name in names if name not in messages]
        if missing:
            raise ValueError(f"messages not found in the dictionary: {', '.join(missing)}")

        selected = [messages[name] for name in names]
        used = [item for scope in (self.header, self.trailer, *selected) if scope for item in scope.walk()]
        component_names = {item.name for item in used if item.kind == "component"}
        tag_names = {item.name for item in used if item.kind != "component"}
        return replace(
            self,
            fields=[entry for entry in self.fields if entry.name in tag_names],
            messages=selected,
            components=[scope for scope in self.components if scope.name in component_names],
        )


def load(xml_path: Path, version: Optional[str] = None) -> Dictionary:
    """Reads the XML. The version comes from its root element, unless given."""
    root = ET.parse(xml_path).getroot()  # nosec B314  # nosemgrep
    if not version:
        major, minor = root.get("major"), root.get("minor")
        if not major or not minor:
            raise ValueError(f"{xml_path} has no FIX major and minor versions")
        version = f"{major}.{minor}"

    fields = {}
    for elem in root.iterfind("./fields/field"):
        number = int(elem.attrib["number"])
        values = [FieldValue(v.get("enum", ""), v.get("description", "")) for v in elem.iterfind("value")]
        fields[number] = Field(number, _name(elem), elem.get("type", "STRING").upper(), values)
    _check_unique([entry.name for entry in fields.values()], "fields")
    types = {entry.name: entry.type for entry in fields.values()}

    # The components exist before their items are read, because one may refer to another that comes later.
    component_elems = root.findall("./components/component")
    components = {_name(elem): Scope(_name(elem)) for elem in component_elems}
    _check_unique([_name(elem) for elem in component_elems], "components")

    def read(scope: Scope, elem: ET.Element) -> Scope:
        seen = set()
        for child in elem:
            name = _name(child)
            if (child.tag, name) in seen:
                continue
            seen.add((child.tag, name))
            known = components if child.tag == "component" else types
            if name not in known:
                raise ValueError(f"{scope.name} has the {child.tag} {name}, which the dictionary does not define")
            if child.tag == "field":
                target = FieldUse(is_length=types[name] == "LENGTH" or name.endswith(("Len", "Length")),
                                  is_data=types[name] in DATA_TYPES)
            elif child.tag == "group":
                target = read(Scope(name), child)
            else:
                target = components[name]
            scope.items.append(Item(child.tag, name, target, child.get("required") == "Y"))
        return scope

    def read_part(name: str) -> Optional[Scope]:
        elem = root.find(name.lower())
        return None if elem is None else read(Scope(name), elem)

    for elem in component_elems:
        read(components[_name(elem)], elem)

    messages = [
        read(Message(_name(elem), msgtype=elem.get("msgtype", ""), msgcat=elem.get("msgcat", "app")), elem)
        for elem in root.iterfind("./messages/message")
    ]
    _check_unique([message.name for message in messages], "messages")

    return Dictionary(
        version=normalize_version_string(version),
        fields=list(fields.values()),
        header=read_part("Header"),
        trailer=read_part("Trailer"),
        messages=messages,
        components=list(components.values()),
    )


def _name(elem: ET.Element) -> str:
    name = normalize_name(elem.get("name", ""))
    if not name:
        raise ValueError(f"the dictionary has a <{elem.tag}> without a name")
    return name


def _check_unique(names: list[str], label: str) -> None:
    repeated = sorted({name for name in names if names.count(name) > 1})
    if repeated:
        raise ValueError(f"the dictionary repeats {label}: {', '.join(repeated)}")
