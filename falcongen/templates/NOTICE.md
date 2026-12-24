# Notice

The FIX dictionaries in this folder (`FIX42.xml`, `FIX44.xml`) are derived from the Orchestra files of the FIX Trading
Community orchestrations project:

- Source: https://github.com/FIXTradingCommunity/orchestrations, folder `FIX Standard`, commit `76ea2b3`
  (2026-12-18): `OrchestraFIX42.xml`, `OrchestraFIX44.xml`.
- Copyright: © Copyright 2017-2026 FIX Protocol Limited.
- License: Apache License, Version 2.0 (`LICENSE-APACHE-2.0.txt` in this folder,
  http://www.apache.org/licenses/LICENSE-2.0).

Changes made by FalconTradingTech: the files were converted by a tool from the Orchestra format into the dictionary
format read by `falcon-gen.py`, keeping the message structures, fields, types and codes. The annotations and
documentation of the source files were left out.

The rest of FalconFIX is under the MIT license (`LICENSE`, in the root of the repository).

FIX is a trademark of FIX Protocol Limited.
