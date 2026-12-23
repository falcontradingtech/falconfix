# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
cpp_class.py - The C++ class of a scope of the dictionary, as class_header.py and class_source.py write it.

A message, the header, the trailer, a component and the entry of a repeating group are all the same class: fields with
a presence bit each, components as members and groups as vectors of a nested struct. The Kind says what changes.
"""

import textwrap
from dataclasses import dataclass, field
from enum import Enum, auto

from code.common import max_value_encode_bytes, resolve_cpp_type
from code.dictionary import Dictionary, Item, Scope


class Kind(Enum):
    MESSAGE = auto()
    PART = auto()  # the header and the trailer
    MESSAGE_GROUP = auto()  # an entry of a group of a message, or of another of these groups
    COMPONENT = auto()  # a component without groups
    GROUPS_COMPONENT = auto()  # a component with groups: it holds only the groups
    COMPONENT_GROUP = auto()  # an entry of a group of a component: its own groups are left out


COMPONENT_KINDS = (Kind.COMPONENT, Kind.GROUPS_COMPONENT, Kind.COMPONENT_GROUP)


@dataclass
class CppField:
    name: str
    number: int
    fix_type: str
    cpp_type: str
    required: bool
    bit: int


@dataclass
class CppClass:
    kind: Kind
    name: str
    scope: Scope
    qualified_name: str  # with the classes it is nested in
    items: list[Item]
    numbers: dict[str, int]
    fields: dict[str, CppField] = field(default_factory=dict)
    groups: list["CppClass"] = field(default_factory=list)

    @property
    def components(self) -> list[Item]:
        return [item for item in self.items if item.kind == "component"]

    @property
    def in_components(self) -> bool:
        return self.kind in COMPONENT_KINDS

    @property
    def nwords(self) -> int:
        """The words of the presence bitmap."""
        return max(1, (len(self.fields) + 63) // 64)

    @property
    def max_encode_size(self) -> int:
        """The bytes of the tags of this class, without its components and the entries of its groups."""
        if self.kind == Kind.GROUPS_COMPONENT:
            return max(10, sum(_encoded_size(g.name, self.numbers[g.name], "INT") for g in self.groups))
        return sum(_encoded_size(f.name, f.number, f.fix_type) for f in self.fields.values()) or 32


def build(dictionary: Dictionary, kind: Kind, scope: Scope) -> CppClass:
    types = dictionary.field_types()
    numbers = dictionary.field_numbers()

    def make(kind: Kind, scope: Scope, owner: str) -> CppClass:
        left_out = {Kind.GROUPS_COMPONENT: ("field", "component"), Kind.COMPONENT_GROUP: ("group",)}.get(kind, ())
        items = [item for item in scope.items if item.kind not in left_out]
        cls = CppClass(kind, scope.name, scope, owner + scope.name, items, numbers)
        group_kind = Kind.COMPONENT_GROUP if cls.in_components else Kind.MESSAGE_GROUP
        for item in items:
            if item.kind == "field":
                fix_type = types[item.name]
                cls.fields[item.name] = CppField(item.name, numbers[item.name], fix_type,
                                                 resolve_cpp_type(item.name, fix_type), item.target.required,
                                                 bit=len(cls.fields))
            elif item.kind == "group":
                cls.groups.append(make(group_kind, item.target, f"{cls.qualified_name}::"))
        return cls

    return make(kind, scope, "")


def indent(text: str, levels: int = 1) -> str:
    return textwrap.indent(text, "    " * levels)


def _encoded_size(name: str, number: int, fix_type: str) -> int:
    return len(f"{number}=") + max_value_encode_bytes(fix_type, name) + 1
