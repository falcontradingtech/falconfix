# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
cpp_class.py - The C++ class of a scope of the dictionary, as class_header.py and class_source.py write it.

A message, the header, the trailer, a component and the entry of a repeating group are all the same class: fields with
a presence bit each, components as members and groups as vectors of a nested struct, with a presence bit for the
count that was received. The Kind says what changes.
"""

import textwrap
from dataclasses import dataclass, field
from enum import Enum, auto

from code.common import max_value_encode_bytes, resolve_cpp_type
from code.dictionary import Dictionary, Item, Scope
from code.text_sizes import TextSize, TextSizes


class Kind(Enum):
    MESSAGE = auto()
    PART = auto()  # the header and the trailer
    MESSAGE_GROUP = auto()  # an entry of a group of a message, or of another of these groups
    COMPONENT = auto()
    GROUPS_COMPONENT = auto()  # a component with nothing but groups
    COMPONENT_GROUP = auto()  # an entry of a group of a component, or of another of these groups


COMPONENT_KINDS = (Kind.COMPONENT, Kind.GROUPS_COMPONENT, Kind.COMPONENT_GROUP)


@dataclass
class CppField:
    name: str
    number: int
    fix_type: str
    cpp_type: str
    text: TextSize  # of a text field


@dataclass
class CppClass:
    kind: Kind
    name: str
    scope: Scope
    qualified_name: str  # with the classes it is nested in
    numbers: dict[str, int]
    trailer_tags: list[str]  # of the dictionary: a broker may have more, or not have the Signature
    fields: dict[str, CppField] = field(default_factory=dict)
    groups: list["CppClass"] = field(default_factory=list)

    @property
    def items(self) -> list[Item]:
        return self.scope.items

    @property
    def components(self) -> list[Item]:
        return [item for item in self.items if item.kind == "component"]

    @property
    def bits(self) -> dict[str, int]:
        """The presence bits: the fields, then the groups."""
        return {name: bit for bit, name in enumerate([*self.fields, *(group.name for group in self.groups)])}

    @property
    def required_bits(self) -> dict[str, int]:
        """The bits of the required fields and groups, in the order of the dictionary."""
        bits = self.bits
        return {item.name: bits[item.name] for item in self.items if item.required and item.kind != "component"}

    @property
    def in_components(self) -> bool:
        return self.kind in COMPONENT_KINDS

    @property
    def nwords(self) -> int:
        """The words of the presence bitmap."""
        return max(1, (len(self.bits) + 63) // 64)

    @property
    def max_encode_size(self) -> int:
        """The bytes of the tags of this class, without its components and the entries of its groups."""
        if self.kind == Kind.GROUPS_COMPONENT:
            return max(10, sum(_encoded_size(self.numbers[g.name], "INT") for g in self.groups))
        return sum(_encoded_size(f.number, f.fix_type, f.text.characters) for f in self.fields.values()) or 32


def build(dictionary: Dictionary, sizes: TextSizes, kind: Kind, scope: Scope) -> CppClass:
    types = dictionary.field_types()
    numbers = dictionary.field_numbers()
    trailer_tags = dictionary.trailer.tag_names() if dictionary.trailer else []

    def make(kind: Kind, scope: Scope, owner: str) -> CppClass:
        cls = CppClass(kind, scope.name, scope, owner + scope.name, numbers, trailer_tags)
        group_kind = Kind.COMPONENT_GROUP if cls.in_components else Kind.MESSAGE_GROUP
        for item in scope.items:
            if item.kind == "field":
                fix_type = types[item.name]
                text = sizes.of(item.name, fix_type)
                cls.fields[item.name] = CppField(item.name, numbers[item.name], fix_type,
                                                 resolve_cpp_type(fix_type, text.characters), text)
            elif item.kind == "group":
                cls.groups.append(make(group_kind, item.target, f"{cls.qualified_name}::"))
        return cls

    return make(kind, scope, "")


def indent(text: str, levels: int = 1) -> str:
    return textwrap.indent(text, "    " * levels)


def _encoded_size(number: int, fix_type: str, text_size: int = 0) -> int:
    return len(f"{number}=") + max_value_encode_bytes(fix_type, text_size) + 1
