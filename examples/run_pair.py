#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

"""Runs the server and the client of an example until both end: run_pair.py <server> <client> <folder of the INIs>"""

import subprocess
import sys
import tempfile
from pathlib import Path

TIMEOUT = 40  # seconds, more than the examples wait for each other


def main() -> int:
    server, client = (str(Path(argument).resolve()) for argument in sys.argv[1:3])
    folder = Path(sys.argv[3]).resolve()
    with tempfile.TemporaryDirectory() as work:  # what they write stays out of the folder of the example
        running = [
            subprocess.Popen([server, str(folder / "server.ini")], cwd=work),
            subprocess.Popen([client, str(folder / "client.ini")], cwd=work),
        ]
        try:
            codes = [process.wait(TIMEOUT) for process in running]
        finally:
            for process in running:
                process.kill()
                process.wait()
    print(f"server: {codes[0]}, client: {codes[1]}")
    return 0 if codes == [0, 0] else 1


if __name__ == "__main__":
    sys.exit(main())
