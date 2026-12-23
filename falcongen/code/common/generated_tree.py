# -*- coding: utf-8 -*-

# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""
generated_tree.py - A folder of generated files, touched only where something changed: what is the same is not compiled
again.
"""

import tempfile
from contextlib import contextmanager
from pathlib import Path
from typing import Iterator

from .indentation import normalize_generated_indentation


@contextmanager
def generated_tree(folder: Path) -> Iterator[Path]:
    """Gives an empty folder to write in. At the end only what differs is written to the real one, and the generated
    files it has and the new ones do not are removed. A failure leaves the real one as it was."""
    folder.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix=f".{folder.name}-", dir=folder.parent) as temporary:
        new = Path(temporary)
        yield new
        normalize_generated_indentation(new)
        _update(folder, new)


def _update(folder: Path, new: Path) -> None:
    files = {path.relative_to(new) for path in new.rglob("*") if path.is_file()}
    for name in sorted(files):
        target, content = folder / name, (new / name).read_bytes()
        if not target.is_file() or target.read_bytes() != content:
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(content)
    for path in folder.rglob("*"):
        if path.is_file() and path.relative_to(folder) not in files and b"generated" in path.read_bytes()[:1000].lower():
            path.unlink()
