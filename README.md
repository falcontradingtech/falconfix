# FalconFIX

[![CI Linux](https://github.com/falcontradingtech/falconfix/actions/workflows/ci-linux.yml/badge.svg)](https://github.com/falcontradingtech/falconfix/actions/workflows/ci-linux.yml)
[![CI Windows](https://github.com/falcontradingtech/falconfix/actions/workflows/ci-windows.yml/badge.svg)](https://github.com/falcontradingtech/falconfix/actions/workflows/ci-windows.yml)
[![CI macOS](https://github.com/falcontradingtech/falconfix/actions/workflows/ci-macos.yml/badge.svg)](https://github.com/falcontradingtech/falconfix/actions/workflows/ci-macos.yml)
[![Coverage Linux](https://codecov.io/github/falcontradingtech/falconfix/branch/main/graph/badge.svg?flag=linux)](https://app.codecov.io/github/falcontradingtech/falconfix)
[![Codacy Badge](https://app.codacy.com/project/badge/Grade/eeb6f887bd6b448ba074b84ad06eb765)](https://app.codacy.com/gh/falcontradingtech/falconfix/dashboard?utm_source=gh&utm_medium=referral&utm_content=&utm_campaign=Badge_grade)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-blue)](https://en.wikipedia.org/wiki/C%2B%2B20)
[![CMake 3.21+](https://img.shields.io/badge/CMake-3.21%2B-blue)](https://cmake.org/)
[![FIX 4.2/4.4](https://img.shields.io/badge/FIX-4.2%2C4.4-green)](https://www.fixtrading.org/)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

A FIX engine in C++20, for clients and servers, on Linux, Windows and macOS. You write the orders and what to do with
the answers; FalconFIX keeps the session: Logon, heartbeats, sequence numbers, resend and reconnection.

- **FIX 4.2 and 4.4**, each message with its own C++ class, generated from the XML of the version or of your broker.
- **Many sessions in one engine**, that connect or listen, of the same version or not.
- **TCP or TLS** 1.2 and 1.3.
- **Everything about the session is in an INI**: hosts, schedule, log, store, TLS, validation
  ([all the settings](docs/CONFIGURATION.md)).

## A client

```cpp
#include <falconfix/app/fix_application.h>
#include <falconfix/fix44/messages/ExecutionReport.h>
#include <falconfix/fix44/messages/NewOrderSingle.h>
#include <falconfix/fix44/utils/datetime.h>
#include <falconfix/runtime/fix_runtime.h>
#include <falconfix/socket/boost/boost_socket_context.h>

#include <cstdlib>
#include <iostream>

using falconfix::FIXMessageRef;
using falconfix::SessionID;

class MyApp final : public falconfix::FIXApplication {
public:
    falconfix::FIXRuntime *engine{nullptr};

    void onCreate(const SessionID &) override {}
    void onLogout(const SessionID &) override {}

    // The session is up: buy 100 PETR4 at 38.15.
    void onLogon(const SessionID &session) override {
        fix44::messages::NewOrderSingle order;
        order.setClOrdID("order-1");
        order.getRefInstrument().setSymbol("PETR4");
        order.setSide('1');
        order.setTransactTime(fix44::datetime::now_UTCTimestamp());
        order.getRefOrderQtyData().setOrderQty(100);
        order.setOrdType('2');
        order.setPrice(38.15);
        (void)engine->sendToTarget(order, session);
    }

    // A message of the application arrived.
    FFStatus fromApp(FIXMessageRef message, const SessionID &) noexcept override {
        if (message.is<fix44::messages::ExecutionReport>()) {
            const auto &report = message.as<fix44::messages::ExecutionReport>();
            std::cout << report.getClOrdID().view() << ": " << report.getOrdStatus() << '\n';
        }
        return FF_OK();
    }

    FFStatus toApp(FIXMessageRef, const SessionID &) noexcept override { return FF_OK(); }
    FFStatus toAdmin(FIXMessageRef, const SessionID &) noexcept override { return FF_OK(); }
    FFStatus fromAdmin(FIXMessageRef, const SessionID &) noexcept override { return FF_OK(); }
};

int main() {
    const auto settings = falconfix::SessionSettings::fromFile("client.ini");
    falconfix::socket::BoostSocketContext sockets;
    sockets.start(1); // the number of threads
    MyApp app;
    falconfix::FIXRuntime engine(app, settings, sockets);
    app.engine = &engine;
    if (!engine.start().ok()) {
        return EXIT_FAILURE;
    }
    std::cin.get(); // until Enter
    engine.stop();  // logs out
    sockets.stop();
    return EXIT_SUCCESS;
}
```

```ini
[DEFAULT]
BeginString=FIX.4.4
LogType=screen
StoreType=memory

[SESSION]
ConnectionType=initiator
SenderCompID=CLIENT
TargetCompID=SERVER
SocketConnectHost=127.0.0.1
SocketConnectPort=19144
HeartBtInt=30
ReconnectInterval=1
```

To start a project, copy one of the [examples](examples/README.md): each has a client and a server that run, with their
INIs. [FIX 4.4](examples/fix44/README.md) explains the code; there are also [FIX 4.2](examples/fix42/README.md) and
[both versions in the same engine](examples/multi/README.md).

## In your project

```cmake
include(FetchContent)
FetchContent_Declare(falconfix GIT_REPOSITORY https://github.com/falcontradingtech/falconfix GIT_TAG v0.9.0)
FetchContent_MakeAvailable(falconfix)        # or find_package(falconfix), with the installed package

falconfix_add_dictionary(fix44 "${FALCONFIX_TEMPLATES_DIR}/FIX44.xml")       # or the XML of your broker

add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE falconfix::client falconfix::fix44)
```

It takes CMake 3.21, Python 3.9 (your build generates the C++ of the messages) and a C++20 compiler. Boost (Asio), fmt,
OpenSSL and spdlog come from your project, for example with vcpkg.

To install it, or to pack it into a `.tar.gz` or a `.zip`, see [the package](README-BUILD.md#the-package).

## The dictionaries

```cmake
falconfix_add_dictionary(<name> <xml> [CONFIG <ini>] [MESSAGES <message>...])
```

| Argument | |
|---|---|
| `<name>` | The version of the XML: `fix42`, `fix43`, `fix44`. The library is `falconfix::<name>`, the headers `<falconfix/<name>/...>` |
| `<xml>` | The XML of the dictionary. The ones of FalconFIX are in `FALCONFIX_TEMPLATES_DIR` |
| `CONFIG` | An INI with the size of the text fields that differ from the defaults ([how to](falcongen/README.md#2-the-size-of-the-text-fields)) |
| `MESSAGES` | Only these messages, and the ones of the session: a smaller library, built faster |

- **FIX 4.2 and 4.4** come with FalconFIX, from the official files of the FIX Trading Community
  ([notice](falcongen/templates/NOTICE.md)), and are tested in full: every message, and the session.
- **The XML of a broker**, in the same format, takes the place of the one of its version.
- **FIX 4.3** works with an XML of yours. Our tests run its session with a small dictionary, not with every message.
- **FIX 4.0 and 4.1** do not work: they lack messages and fields the session needs, and the generator says which.

The code goes to `generated/<name>/` in the build folder and is never edited nor committed. When the XML, the INI or the
generator changes, the next build generates it again and compiles only what is different.

## What it does not do

- FIX 5.0 and FIXT 1.1.
- `SessionQualifier`: two sessions with the same `BeginString`, `SenderCompID` and `TargetCompID`.
- A dictionary read when the program runs: the messages are the ones of the build.
- Client certificates in TLS. Only the certificate of the server is checked, by the client.
- One port for many sessions: each session that listens has its own.

## More

- [`docs/CONFIGURATION.md`](docs/CONFIGURATION.md): the settings of the INI.
- [`README-BUILD.md`](README-BUILD.md): how to build, test, measure and pack FalconFIX.
- [`falcongen/README.md`](falcongen/README.md): the code generator.
- [`CONTRIBUTING.md`](CONTRIBUTING.md): how to send a change.
- [`CHANGELOG.md`](CHANGELOG.md): what changed in each version.
- [Issues](https://github.com/falcontradingtech/falconfix/issues): questions and problems.

## Authors and license

Michel Tonetti, Herik Lima and Fabio Galuppo. MIT license ([LICENSE](LICENSE)); the dictionaries of `falcongen/templates`
are under the Apache License 2.0 ([notice](falcongen/templates/NOTICE.md)).
