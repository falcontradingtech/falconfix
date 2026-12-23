# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
common - What the generators share: the FIX types, the names, the generated files and their indentation.
"""

from .fix_types import (
    PRIMITIVE_BOOLEAN,
    PRIMITIVE_CHAR,
    PRIMITIVE_FLOAT,
    PRIMITIVE_INT,
    STRING_LIKE_TYPES,
    TEMPORAL_DATE_TYPES,
    TEMPORAL_TIME_TYPES,
    TEMPORAL_TIMESTAMP_TYPES,
    TEMPORAL_TYPES,
    classify_fix_type,
    is_string_like,
    max_value_encode_bytes,
    resolve_cpp_type,
)
from .indentation import normalize_generated_indentation
from .strings import (
    load_string_size_map,
    namespace_from_version,
    normalize_name,
    normalize_version_string,
)
from .writers import (
    emit_common_macros,
    emit_datetime_header,
    open_generated_file,
    write_autogen_header,
    write_generated_line_header,
)
