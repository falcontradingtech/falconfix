# Tests

GoogleTest, one folder and one program (`<folder>_tests`) for each part of the engine. Run them with
`ctest --preset linux-release`, or the preset of your system.

| Folder | What it tests |
|---|---|
| `app/` | `FIXApplication` and the messages it receives |
| `codec/` | The bytes of the messages: text sizes, data fields, invalid values, components |
| `config/` | The INI and the settings of the session |
| `connection/` | The connections, with sockets that are not real |
| `falcongen/` | The generator, in Python: the dictionary, the sizes of the texts, what the session needs of an XML |
| `logger/` | The log, on the screen and in files |
| `multiversion/` | Two versions of FIX in the same engine |
| `session/` | The session: Logon, sequence numbers, resend, heartbeats, schedule, TLS, failures |
| `socket/` | The TCP and TLS sockets, on this machine; `certs/` has the certificate of the tests |
| `store/` | The stores |
| `utils/` | Buffers, texts, numbers and dates |
| `generators/` | What writes the tests of the generated code ([README](generators/README.md)) |
| `dictionaries/` | A small FIX 4.3 dictionary, only for the tests |
| `support/` | What the tests share: configurations, messages, free ports, temporary folders |

`CMakeLists.txt` also runs each example without its INI (`example.<name>.without_ini`): it must say what is wrong and end.

`main.cpp` is the `main` of every program, and turns the logs off. `all_tests` has all of them in one program, so `ctest`
runs each twice.

They run at the same time (`ctest -j`): a test takes its port from `nextTestPort()` and its files from
`uniqueTempPath()`, both in `support/test_runtime_support.h`, and never uses a fixed one.
