---
description: Scaffold a new src module (lib + headers + tests + CMake)
agent: agent
---
Create module `${input:name:module name, snake_case}`.

1. `src/include/falconfix/${input:name}/` — public headers (`#pragma once`, SPDX, namespace `falconfix`). Expose interfaces as `I<Name>` if it needs mocking.
2. `src/cpp/${input:name}/` — the implementation; it goes into the library `falconfix` by itself.
3. Tests: use skill `add-module-test` → `tests/${input:name}/` with `add_test_custom(${input:name}_tests falconfix::client)`.
4. Respect layer direction (skill `architecture-map`); return `FFStatus` (skill `error-codes`).
5. Configure once, build `falconfix` and `${input:name}_tests`.
