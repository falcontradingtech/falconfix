---
applyTo: "src/include/falconfix/store/**,src/include/falconfix/config/**,src/cpp/config/**,src/include/falconfix/logger/**,src/cpp/logger/**"
---
# Store / config / logger rules
- `MessageStore` interface: `storeOutgoing/storeIncoming/getOutgoing`, `next|set|incr{Sender,Target}SeqNum`, `reset`. New backends derive from `MessageStoreBase`, register in `MessageStoreFactory`, add `StoreType` enum value. All `noexcept`, return `FFStatus`. The session stores a message and takes its number before writing it to the socket; when the write fails it gives the number back with `setNextSenderSeqNum`, which forgets what was stored from that number on.
- `FIXConfig` is INI-like: `[DEFAULT]` then `[SESSION]` blocks; keys resolved session→default via `getResolved/tryGetResolved`. Parsing is the only place exceptions are allowed (`FIXConfig::ParseError`). `SessionSettings` converts it into `SessionConfig` structs. An unknown name, a value that cannot be read or a missing required setting throws there: a new setting goes in `setting_names`, in `docs/CONFIGURATION.md` and in the tests.
- Logging via `EngineLog` / `MessageLog` obtained from `LogFactory`; never call spdlog directly outside `SpdlogEngineLog`. `Null*` variants exist for tests — prefer them.
- Tests: `tests/store/`, `tests/config/`, `tests/logger/`; use `MemoryMessageStore` and in-memory config text, not files.
