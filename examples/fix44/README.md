# FIX 4.4: a client and a server

The client logs on, sends one order (`NewOrderSingle`), waits for its `ExecutionReport` and logs out. The server accepts
the session, answers the order and ends when the client leaves. Every message shows on the screen.

| File | |
|---|---|
| `client.cpp`, `client.ini` | The side that connects (`ConnectionType=initiator`) |
| `server.cpp`, `server.ini` | The side that listens (`ConnectionType=acceptor`), on port 19144 |
| `../CMakeLists.txt` | The build of the examples |

## Run

From the root of the repository, after the build, in two terminals:

```
build/linux-release/examples/example_fix44_server examples/fix44/server.ini
build/linux-release/examples/example_fix44_client examples/fix44/client.ini
```

Or both at once, as the test does: `ctest --preset linux-release -R example.fix44`.

## Start your project from it

Copy `client.cpp` and `client.ini` and write a `CMakeLists.txt` as in the
[Quick Start](https://github.com/falcontradingtech/falconfix#quick-start). Then:

1. Change the INI: the `SenderCompID`, the `TargetCompID`, the host and the port the counterparty gave you.
2. If it gave you an XML, pass it to `falconfix_add_dictionary` in place of the one of the version.
3. Fill in what your orders need, and handle in `fromApp` the messages you expect.

## The pieces

- **The application** (`ClientApp`) derives from `FIXApplication`. The engine calls it from its own threads: `onLogon` and
  `onLogout` when the session goes up and down, `toAdmin` and `toApp` before a message goes out, `fromAdmin` and `fromApp`
  for each one received.
- **A message received** comes as a `FIXMessageRef`: `message.is<T>()` tells whether it is a `T`, and `message.as<T>()`
  gives it.
- **The settings** come from the INI (`SessionSettings::fromFile`). A mistake in it throws, with the reason.
- **The engine** (`FIXRuntime`) opens the sessions with `start()`, sends with `sendToTarget(message, session)` and logs
  out with `stop()`.
