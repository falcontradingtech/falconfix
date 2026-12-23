---
description: Change generated FIX code via falcongen and regenerate
agent: agent
---
Goal: ${input:change:what must change in generated engine code}.

Never edit `build/<preset>/generated/**`.
1. Find the template in `falcongen/code/` (or `tests/generators/` for tests) that emits the affected code.
2. Apply the minimal change; keep output deterministic.
3. Run `python falcongen/compare.py`, then build preset `windows-debug` (it generates by itself) and `ctest`.
4. Summarize: generator file(s) changed, count of regenerated files, test result.
