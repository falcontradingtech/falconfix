# FIX 4.2 and 4.4 in the same engine

One client and one server, each with a single engine (`FIXRuntime`) and a session of each version. Start from
[`../fix44`](../fix44/README.md), which explains the code; here is what changes with more than one version.

| File | |
|---|---|
| `client.cpp`, `client.ini` | The two sessions that connect; an order goes out in each |
| `server.cpp`, `server.ini` | The two sessions that listen, on ports 19152 (4.2) and 19154 (4.4) |

## The pieces

- **The dictionaries**: the program links with both, `falconfix::fix42` and `falconfix::fix44`. Each has its namespace, so
  `fix42::messages::NewOrderSingle` and `fix44::messages::NewOrderSingle` live side by side.
- **The sessions**: the `BeginString` of each `[SESSION]` picks its dictionary. Each session that listens has a port of its
  own.
- **A message received**: `message.is<fix42::messages::NewOrderSingle>()` is true only for the one of 4.2.
- **What the versions share** is written once, in a template (`fill`); what differs stays apart.

## Run

From the root of the repository, after the build, in two terminals:

```
build/linux-release/examples/example_multi_server examples/multi/server.ini
build/linux-release/examples/example_multi_client examples/multi/client.ini
```

Or both at once, as the test does: `ctest --preset linux-release -R example.multi`.
