# FIX 4.2: a client and a server

The same conversation of [`../fix44`](../fix44/README.md), which explains the code, in FIX 4.2: Logon, one order, its
`ExecutionReport`, Logout.

| File | |
|---|---|
| `client.cpp`, `client.ini` | The side that connects (`ConnectionType=initiator`) |
| `server.cpp`, `server.ini` | The side that listens (`ConnectionType=acceptor`), on port 19142 |

## What differs from 4.4

- 4.2 has no components: the `Symbol` and the `OrderQty` are fields of the message (`order.setSymbol(...)`), and not of
  `Instrument` and `OrderQtyData`.
- `HandlInst` is required in the `NewOrderSingle`, and `ExecTransType` in the `ExecutionReport`.
- The code is in the namespace `fix42`, of the library `falconfix::fix42`.

## Run

From the root of the repository, after the build, in two terminals:

```
build/linux-release/examples/example_fix42_server examples/fix42/server.ini
build/linux-release/examples/example_fix42_client examples/fix42/client.ini
```

Or both at once, as the test does: `ctest --preset linux-release -R example.fix42`.
