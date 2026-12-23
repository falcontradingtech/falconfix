# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
xml_filter.py - A dictionary cut down to some messages and what they depend on.
"""

import copy
import tempfile
import xml.etree.ElementTree as ET
from pathlib import Path

from code.generator_engine import SESSION_MESSAGES


def _xml_local_name(tag: str) -> str:
    if "}" in tag:
        return tag.split("}", 1)[1]
    return tag


def filter_fix_xml(xml_path: Path, message_filters: list[str]) -> Path:
    tree = ET.parse(xml_path)
    root = tree.getroot()

    fields_section = None
    header_section = None
    trailer_section = None
    messages_section = None
    components_section = None

    for child in root:
        lname = _xml_local_name(child.tag)
        if lname == "fields":
            fields_section = child
        elif lname == "header":
            header_section = child
        elif lname == "trailer":
            trailer_section = child
        elif lname == "messages":
            messages_section = child
        elif lname == "components":
            components_section = child

    if fields_section is None or messages_section is None:
        raise ValueError("Invalid FIX XML: <fields> and/or <messages> sections not found")

    component_map = {}
    if components_section is not None:
        for comp in components_section:
            if _xml_local_name(comp.tag) == "component":
                name = comp.attrib.get("name")
                if name:
                    component_map[name] = comp

    message_map = {}
    for msg in messages_section:
        if _xml_local_name(msg.tag) == "message":
            name = msg.attrib.get("name")
            if name:
                message_map[name] = msg

    missing = [name for name in message_filters if name not in message_map]
    if missing:
        raise ValueError(f"messages not found in XML: {', '.join(missing)}")

    # The session needs its own messages: they come in whatever the filter.
    message_filters = message_filters + [
        name for name in SESSION_MESSAGES if name in message_map and name not in message_filters
    ]

    selected_fields: set[str] = set()
    selected_components: set[str] = set()

    def walk_entry(parent: ET.Element) -> None:
        for child in parent:
            lname = _xml_local_name(child.tag)
            if lname == "field":
                fname = child.attrib.get("name")
                if fname:
                    selected_fields.add(fname)
            elif lname == "component":
                cname = child.attrib.get("name")
                if cname and cname not in selected_components:
                    selected_components.add(cname)
                    comp_elem = component_map.get(cname)
                    if comp_elem is not None:
                        walk_entry(comp_elem)
            elif lname == "group":
                gname = child.attrib.get("name")
                if gname:
                    selected_fields.add(gname)
                walk_entry(child)

    if header_section is not None:
        walk_entry(header_section)
    if trailer_section is not None:
        walk_entry(trailer_section)
    for message_name in message_filters:
        walk_entry(message_map[message_name])

    new_root = ET.Element(root.tag, root.attrib)

    for child in root:
        lname = _xml_local_name(child.tag)
        if lname == "fields":
            new_fields = ET.SubElement(new_root, child.tag, child.attrib)
            for field in child:
                if _xml_local_name(field.tag) != "field":
                    continue
                if field.attrib.get("name") in selected_fields:
                    new_fields.append(copy.deepcopy(field))
        elif lname == "header":
            new_root.append(copy.deepcopy(child))
        elif lname == "trailer":
            new_root.append(copy.deepcopy(child))
        elif lname == "messages":
            new_messages = ET.SubElement(new_root, child.tag, child.attrib)
            for message_name in message_filters:
                new_messages.append(copy.deepcopy(message_map[message_name]))
        elif lname == "components":
            new_components = ET.SubElement(new_root, child.tag, child.attrib)
            for comp in child:
                if _xml_local_name(comp.tag) != "component":
                    continue
                if comp.attrib.get("name") in selected_components:
                    new_components.append(copy.deepcopy(comp))
        else:
            new_root.append(copy.deepcopy(child))

    tmp = tempfile.NamedTemporaryFile(prefix="falconfix_filtered_", suffix=".xml", delete=False)
    tmp_path = Path(tmp.name)
    tmp.close()
    ET.ElementTree(new_root).write(tmp_path, encoding="utf-8", xml_declaration=True)
    return tmp_path
