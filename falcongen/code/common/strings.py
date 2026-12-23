# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
strings.py - String Manipulation and Naming Utilities

Functions for name normalization, FIX version names, etc.
"""


def normalize_name(name: str) -> str:
    """Converts FIX names to C++ identifiers."""
    if not isinstance(name, str):
        return str(name)
    return name.replace("-", "_").replace(" ", "_")


# ===== FIX VERSION HELPERS =====

def normalize_version_string(version: str) -> str:
    """Normalizes FIX version string to standard format."""
    # If is an object with version attribute, extract from it
    if hasattr(version, 'version'):
        version = version.version
    
    if not isinstance(version, str):
        raise ValueError(f"Invalid FIX version: {version}")

    v = version.strip().upper()

    # FIX44 → FIX4.4
    if v.startswith("FIX") and len(v) >= 5 and "." not in v:
        return f"FIX{v[3]}.{v[4]}"

    # 4.4 → FIX4.4
    if "." in v:
        parts = v.split(".")
        if len(parts) == 2 and parts[0].isdigit() and parts[1].isdigit():
            return f"FIX{parts[0]}.{parts[1]}"

    # 44 → FIX4.4
    if v.isdigit() and len(v) == 2:
        return f"FIX{v[0]}.{v[1]}"

    # FIX4.4 → OK
    if v.startswith("FIX") and "." in v:
        return v

    raise ValueError(f"Unrecognized FIX version format: {version}")


def namespace_from_version(version: str) -> str:
    """Converts FIX versions to canonical namespace."""
    v = normalize_version_string(version)
    lower = v.lower()

    if lower.startswith("fixt"):
        suffix = "".join(ch for ch in lower[4:] if ch.isalnum())
        return f"fixt{suffix}"

    if lower.startswith("fix"):
        suffix = "".join(ch for ch in lower[3:] if ch.isalnum())
        return f"fix{suffix}"

    suffix = "".join(ch for ch in lower if ch.isalnum())
    return f"fix{suffix}"


def include_root_from_version(version: str) -> str:
    """The folder of the generated headers, as the #include directives write it: falconfix/fix44."""
    return f"falconfix/{namespace_from_version(version)}"
