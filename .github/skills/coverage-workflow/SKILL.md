---
name: coverage-workflow
description: Measure and raise code coverage in FalconFIX (OpenCppCoverage on Windows), list uncovered lines, and decide whether the fix belongs in a hand-written test or a falcongen generator. Use for any coverage-improvement task.
---
# Coverage workflow

The user builds and runs everything personally; give commands as ONE PowerShell line chained with `;` and wait for the output.

## Generate the report
```
cmake --build --preset windows-debug --target all_tests; powershell -ExecutionPolicy Bypass -File scripts\coverage.ps1 -IncludeEngine -NoOpen; Start-Process coverage\html\index.html
```
Output: `coverage\html\index.html` and `coverage\coverage.xml` (Cobertura). The agent tools cannot read `coverage.xml`, so ask the user to run a PowerShell query and paste the result.

## List uncovered lines per file
Group `//class` nodes by `filename` (one file can appear in several classes), take the max hits per line number, and compress zero-hit lines into ranges (`57-65,119-120`). Filter with a threshold close to 100% (for example `< 0.995`) when the team threshold is high; a low cut-off hides almost everything. Write the result to `coverage\uncovered.txt` and have the user paste it in batches (hand-written modules first, then session/frame files, then a sample of generated files).

## Decide where the fix goes
- Generated code (`build/<preset>/generated/**`): fix the test generator, never the generated file. Repeating uncovered line patterns across many files (for example group `decode` with `stop_on_repetition` and unknown-tag branches) come from one template, so one generator change improves all of them.
- Component tests: `tests/generators/component_tests.py` (`_generate_encode_decode_tests`).
- Message tests: `tests/generators/message_tests.py`. Header/Trailer: `tests/generators/header_trailer_tests.py`.
- Session, frame parser and inline helpers (`session_impl.h`, `session.h`, `tcp_frame_view.h`, `inbound_dispatch.h`): hand-written in `tests/session/session_all_versions_tests.cpp` (parameterized over FIX4.2/4.3/4.4, macro-based helper tests per namespace).
- Do not claim coverage improved until the user reports the new numbers.

## Session test techniques
- Inject failures with test doubles: `failAdmin` (toAdmin), `failWrite` (connection), `StoreFlags` (`failOutgoing`, `failIncoming`, `failGet`, `preload`) wrapped by a `MessageStoreBase` subclass.
- `onConnected()` sends the Logon of an initiator (the default `connectionType`); an acceptor answers the peer's. Feed `test::peerLogon(sid)` before any other message. So do not assert OK when a failure is injected.
- ResendRequest paths need preloaded stored messages: admin, application, gaps, malformed raw, missing SendingTime.
- Do not call the success-asserting `logon()` helper for intentionally failing logons; feed a raw message instead.
- Prefer deterministic tests over timer sleeps.
- `tests/main.cpp` disables logging globally; use `NullMessageLog` in sessions.
