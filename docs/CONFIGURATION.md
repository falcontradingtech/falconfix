# The settings

A session is configured in an INI, read with `SessionSettings::fromFile`, or with `fromConfig` when the text comes from
elsewhere:

```ini
[DEFAULT]                  # what every session shares
BeginString=FIX.4.4
SenderCompID=ME

[SESSION]                  # one for each counterparty; what is here wins over [DEFAULT]
TargetCompID=BROKER
SocketConnectHost=fix.broker.com
SocketConnectPort=5001
```

- `#` and `;` start a comment, anywhere in the line: no value can have one of them.
- The names of the settings are case-sensitive. Yes and no are `Y` and `N` (also `true`, `false`, `1`, `0`).
- **A name with a typo is ignored, and a number, a time or a word that cannot be read becomes the default** (a time becomes
  midnight), without a warning. A required one that is missing gives no error either, but for the `BeginString`, which
  makes `start()` fail: the session just does not connect. When it does not, look at the names first.
- These do stop, with an exception that has the reason: a line that is not `name=value`, a section that is not one of the
  two, a day of the week or a time zone that does not exist, a `CompID` that is too long, and a wrong rotation of the log.

## The session

| Setting | Default | |
|---|---|---|
| `BeginString` | required | `FIX.4.2`, `FIX.4.3` or `FIX.4.4`: picks the dictionary, which your program links with |
| `SenderCompID`, `TargetCompID` | required | You and the counterparty, up to 36 characters |
| `ConnectionType` | `initiator` | `initiator` connects, `acceptor` listens |
| `HeartBtInt` | 30 | Seconds between heartbeats. The one of the initiator holds: the acceptor takes it from the Logon |
| `LogonTimeout` | 10 | Seconds to wait for the Logon of the other side |
| `LogoutTimeout` | 5 | Seconds to wait for the answer to our Logout |
| `DisableHeartbeat` | `N` | `Y`: sends no Heartbeat nor TestRequest, and does not notice a silent counterparty |
| `IgnoreTestRequest` | `N` | `Y`: does not answer a TestRequest |

## The connection

| Setting | Default | |
|---|---|---|
| `SocketConnectHost`, `SocketConnectPort` | required to connect | Where the initiator connects |
| `SocketConnectHost1`, `SocketConnectPort1`, ... | | Where it tries next when that fails, in order: 1, 2, 3 |
| `ReconnectInterval` | 30 | Seconds from the end of a connection, or from an attempt that failed, to the next attempt |
| `SocketConnectTimeoutMs` | the `LogonTimeout` | Milliseconds an attempt may take |
| `SocketAcceptPort` | required to listen | Where the acceptor listens: a port for each session |
| `SocketAcceptHost` | all the addresses | The local address it listens on |
| `SocketTcpNoDelay` | `Y` | Sends each message at once, without waiting to fill a packet |
| `SocketSendBufferSize`, `SocketRecvBufferSize` | the system's | Bytes |
| `SocketMaxWriteChunkSize` | 65536 | Bytes of the largest write of a long send |

`ReconnectIntervalMs`, `LogonTimeoutMs` and `LogoutTimeoutMs` are the same in milliseconds. The engine looks at the time
every 100 ms. Without the `Ms`, they win when both are there.

## TLS

| Setting | Default | |
|---|---|---|
| `UseSSL` | `N` | `Y`: the connection is TLS |
| `SSLCertFile`, `SSLKeyFile` | required to listen | The certificate and the private key of the acceptor, in PEM |
| `SSLVerifyPeer` | `Y` | The initiator checks the certificate of the server, and that it is of the host it asked for |
| `SSLCAFile` | | The certificates the initiator trusts, in PEM. Without it, with `SSLVerifyPeer=Y`, no server is accepted: the ones of the system are not read |
| `SSLServerName` | `SocketConnectHost` | The name the certificate must have, when it is not the one of the host |

`SSLVerifyPeer=N` encrypts, but talks to anyone who answers: use it only in tests.

## The schedule

Out of the schedule, the initiator does not connect, the acceptor refuses the Logon, and a session that is up logs out.
Without these settings it is always open.

| Setting | Default | |
|---|---|---|
| `StartTime`, `EndTime` | the whole day | `HH:MM:SS`. When the end comes before the start, the session goes through midnight |
| `Weekdays` | every day | The days it opens: `Mon,Tue,Wed,Thu,Fri` |
| `StartDay`, `EndDay` | | One session for the week, from `StartTime` of the first day to `EndTime` of the last. Not together with `Weekdays` |
| `TimeZone` | `UTC` | The zone of these times, such as `America/Sao_Paulo` |
| `UseLocalTime` | `N` | `Y`: the zone of the machine |
| `NonStopSession` | `N` | `Y`: always open, whatever the rest says |

## The sequence numbers

| Setting | Default | |
|---|---|---|
| `ResetOnLogon` | `N` | Start again from 1 at each Logon. On the initiator, its Logon asks the other side to do the same |
| `ResetOnLogout` | `N` | Start again from 1 after a Logout |
| `ResetOnDisconnect` | `N` | Start again from 1 when the connection drops without a Logout |
| `ResetSeqNumsDaily` | `N` | Start again from 1 when the schedule ends |
| `EnableResendRequest` | `Y` | `N`: does not ask for the messages that are missing. The ones after them are not delivered until the other side fills the gap |

Agree on them with the counterparty: when one side starts again and the other does not, the Logon is refused.

## What is received

| Setting | Default | |
|---|---|---|
| `ValidateRequiredFields` | `Y` | A message without a required field is answered with a Reject. `N`: it goes to the application |
| `ValidateSendingTime` | `N` | `Y`: refuses a message whose `SendingTime` is too far from now |
| `MaxLatencyMs` | 120000 | How far, in milliseconds |

`MillisecondsInTimeStamp` (default `Y`) is about what is sent: `N` writes the times of the header without milliseconds.

## The store

| Setting | Default | |
|---|---|---|
| `StoreType` | `none` | `file`: the sequence numbers and the messages go on when the program starts again; `memory`: until it ends; `none`: only the numbers, until it ends |
| `FileStorePath` | `.falconfix_store` | The folder of `file`, with one inside it for each session |
| `PersistMessages` | `Y` | `N`: only the numbers. A message asked for again gets a gap fill in its place |

## The log

| Setting | Default | |
|---|---|---|
| `LogType` | `none` | `screen`, `file` or `none` |
| `LogLevel` | `info` | The least important to log. The messages and the events are `info`, so above it only the errors of the engine stay: `trace`, `debug`, `info`, `warn`, `error`, `critical` or `off` |
| `LogFlushLevel` | `info` | From which level a line goes to the disk at once |
| `ScreenLogPattern`, `FileLogPattern` | the time and the text | How a line looks, in the pattern of spdlog |
| `ScreenLogHumanReadableFIX` | `Y` | On the screen, `\|` in place of the separator of the fields |
| `FileLogPath` | `logs` | The folder of `file` |
| `FileLogRotateDaily` | `N` | `Y`: a file for each day |
| `FileLogRotationMaxSizeBytes` | 0 | A new file at each so many bytes; 0: never. Not together with the daily one |
| `FileLogKeepFiles` | 0 | How many old files stay. Required to rotate by size; by day, 0 is all |

The names of the files, and what a store does when only one side has it, are in the
[FIX 4.4 example](../examples/fix44/README.md#the-log-and-the-store).
