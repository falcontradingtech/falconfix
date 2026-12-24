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

## The log and the store

The engine (`FIXRuntime`) creates both, from the INI: the code has no log and no store to create. They are chosen for all
the sessions in `[DEFAULT]`, or for one in its `[SESSION]`.
`client.ini` and `server.ini` have every option of the two, commented; the other settings of a session are in
[`docs/CONFIGURATION.md`](../../docs/CONFIGURATION.md).

| `LogType` | |
|---|---|
| `screen` | The messages and the events on the console, with the separator of the fields shown as `\|` |
| `file` | In `FileLogPath` (by default `logs`): `<session>.messages.log`, `<session>.event.log` and, for the engine, `<session>.engine.log` of the first session that has a log |
| `none` | No log, the default |

A log in files goes on in the same file when the program starts again. To split it:

```ini
LogType=file
FileLogPath=logs
FileLogRotateDaily=Y                     # a file for each day: <session>.messages_2027-01-15.log
FileLogKeepFiles=30                      # and the last 30 stay; without it, all of them
```

```ini
LogType=file
FileLogPath=logs
FileLogRotationMaxSizeBytes=104857600    # a new file at each 100 MB: <session>.messages.1.log is the newest old one
FileLogKeepFiles=10                      # required here
```

| `StoreType` | The messages sent, to send them again when the other side asks | The sequence numbers |
|---|---|---|
| `file` | In `FileStorePath` (by default `.falconfix_store`), and in memory | Go on when the program starts again |
| `memory` | In memory | Start from 1 |
| `none` | Not kept, the default: the other side gets a gap fill in their place | Start from 1 |

`PersistMessages=N` keeps the numbers and not the messages. With `StoreType=file` on one side, use it on the other too:
the one that goes on answers the Logon of the one that starts again from 1 with a Logout, `MsgSeqNum too low, expecting 8
but received 1`, and ends the connection. With `ResetOnLogon=Y` on the client, its Logon asks to start
again from 1, and the server answers from 1 too.

The client sends its Logon as soon as it connects; the server waits for it before it sends anything. `fromAdmin` of the
server gets that Logon first: return an error there to refuse the client, and the connection ends without an answer.
The interval of the heartbeats, `HeartBtInt`, is the one of the client: the server takes it from the Logon and answers
with the same.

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
- **The settings** come from the INI (`SessionSettings::fromFile`). A line that is not valid throws, with the reason;
  [a wrong name or value](../../docs/CONFIGURATION.md) does not.
- **The engine** (`FIXRuntime`) opens the sessions with `start()`, sends with `sendToTarget(message, session)` and logs
  out with `stop()`.
