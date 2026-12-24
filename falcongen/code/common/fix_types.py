# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
types.py - FIX Protocol Type Classification and Constants

Centralizes FIX type categorization and their properties.
"""

from typing import Set

# ===== CHARACTER TYPES =====
PRIMITIVE_CHAR: Set[str] = {
    "CHAR"
}

# ===== BOOLEAN TYPES =====
PRIMITIVE_BOOLEAN: Set[str] = {
    "BOOLEAN"
}

# ===== INTEGER TYPES =====
PRIMITIVE_INT: Set[str] = {
    "INT",
    "SEQNUM",
    "NUMINGROUP",
    "LENGTH",
    "DAYOFMONTH"
}

# ===== FLOAT TYPES =====
PRIMITIVE_FLOAT: Set[str] = {
    "PRICE",
    "QTY",
    "AMT",
    "FLOAT",
    "PRICEOFFSET",
    "PERCENTAGE"
}

# ===== STRING TYPES =====
STRING_LIKE_TYPES: Set[str] = {
    "STRING",
    "MULTIPLEVALUESTRING",
    "MULTIPLESTRINGVALUE",
    "MULTIPLECHARVALUE",
    "EXCHANGE",
    "COUNTRY",
    "CURRENCY",
    "LANGUAGE",
    "XMLDATA",
    "DATA",
    "MONTHYEAR",
    "UTCDATE",
}

# ===== INTEGER-LIKE TYPES =====
INT_LIKE_TYPES: Set[str] = {
    "INT",
    "DAYOFMONTH",
    "LENGTH",
    "SEQNUM",
    "NUMINGROUP",
}

# ===== FLOAT-LIKE TYPES =====
FLOAT_LIKE_TYPES: Set[str] = {
    "AMT",
    "QTY",
    "PRICE",
    "PRICEOFFSET",
    "FLOAT",
    "PERCENTAGE",
}

# ===== TEMPORAL TYPES =====
TEMPORAL_TYPES: Set[str] = {
    "UTCTIMESTAMP",
    "UTCDATEONLY",
    "UTCTIMEONLY",
    "LOCALMKTDATE",
    "TZTIMEONLY",
}

TEMPORAL_DATE_TYPES: Set[str] = {
    "UTCDATEONLY",
    "LOCALMKTDATE",
}

TEMPORAL_TIME_TYPES: Set[str] = {
    "UTCTIMEONLY",
    "TZTIMEONLY",
}

TEMPORAL_TIMESTAMP_TYPES: Set[str] = {
    "UTCTIMESTAMP",
}


# ===== TYPE CLASSIFICATION =====

def is_string_like(fix_type: str) -> bool:
    """Check if FIX type is string-like."""
    return (fix_type or "").upper() in STRING_LIKE_TYPES


def classify_fix_type(ftype: str) -> str:
    """
    Classifica tipo FIX em uma categoria.

    Retorna: "string", "int", "float", "bool", "char", "timestamp", "date", "timeonly"
    """
    t = ftype.upper()

    if t in STRING_LIKE_TYPES:
        return "string"

    if t in PRIMITIVE_INT:
        return "int"

    if t in PRIMITIVE_FLOAT:
        return "float"

    if t == "BOOLEAN":
        return "bool"

    if t == "CHAR":
        return "char"

    if t in TEMPORAL_TYPES:
        if t == "UTCTIMESTAMP":
            return "timestamp"
        if t == "UTCDATEONLY" or t == "LOCALMKTDATE":
            return "date"
        if t == "UTCTIMEONLY":
            return "timeonly"

    return "string"


def resolve_cpp_type(fix_type: str, text_size: int) -> str:
    """The C++ type of a field, as types.h names it: "STRING<32>", "INT", "FLOAT". Only a text uses the size."""
    category = classify_fix_type(fix_type)
    if category == "string":
        return f"{fix_type}<{text_size}>"
    names = {"float": "FLOAT", "bool": "BOOLEAN", "char": "CHAR", "timestamp": "UTCTIMESTAMP", "date": "UTCDATEONLY",
             "timeonly": "UTCTIMEONLY"}
    return names.get(category, fix_type)


def max_value_encode_bytes(fix_type: str, text_size: int) -> int:
    """
    Returns the maximum number of bytes for the encoded VALUE of a FIX field
    (excluding the tag number, '=', and SOH delimiter).

    Type mapping:
      INT/SEQNUM/LENGTH/NUMINGROUP/DAYOFMONTH (int64_t): 20 bytes
      FLOAT/PRICE/QTY/AMT/PRICEOFFSET/PERCENTAGE (double): 24 bytes
      BOOLEAN: 1 byte
      CHAR: 1 byte
      UTCDATEONLY/LOCALMKTDATE (YYYYMMDD as int32): 8 bytes
      UTCTIMEONLY (HH:MM:SS.sss): 12 bytes
      UTCTIMESTAMP (YYYYMMDD-HH:MM:SS.sss): 21 bytes
      STRING-like: the size of the text
    """
    t = (fix_type or "STRING").upper()
    if t in INT_LIKE_TYPES:
        return 20
    if t in FLOAT_LIKE_TYPES:
        return 24
    if t == "BOOLEAN":
        return 1
    if t == "CHAR":
        return 1
    if t in TEMPORAL_DATE_TYPES:
        return 8
    if t in TEMPORAL_TIME_TYPES:
        return 12
    if t in TEMPORAL_TIMESTAMP_TYPES:
        return 21
    return text_size
