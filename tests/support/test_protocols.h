// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#if defined(FALCONFIX_ENABLE_FIX44)
#include <falconfix/fix44/engine/protocol.h>
namespace falconfix::test {
using DefaultProtocol = fix44::Protocol;
}
#elif defined(FALCONFIX_ENABLE_FIX43)
#include <falconfix/fix43/engine/protocol.h>
namespace falconfix::test {
using DefaultProtocol = fix43::Protocol;
}
#elif defined(FALCONFIX_ENABLE_FIX42)
#include <falconfix/fix42/engine/protocol.h>
namespace falconfix::test {
using DefaultProtocol = fix42::Protocol;
}
#elif defined(FALCONFIX_ENABLE_FIX41)
#include <falconfix/fix41/engine/protocol.h>
namespace falconfix::test {
using DefaultProtocol = fix41::Protocol;
}
#elif defined(FALCONFIX_ENABLE_FIX40)
#include <falconfix/fix40/engine/protocol.h>
namespace falconfix::test {
using DefaultProtocol = fix40::Protocol;
}
#elif defined(FALCONFIX_ENABLE_FIX50)
#include <falconfix/fix50/engine/protocol.h>
namespace falconfix::test {
using DefaultProtocol = fix50::Protocol;
}
#elif defined(FALCONFIX_ENABLE_FIX50SP1)
#include <falconfix/fix50sp1/engine/protocol.h>
namespace falconfix::test {
using DefaultProtocol = fix50::Protocol;
}
#elif defined(FALCONFIX_ENABLE_FIX50SP2)
#include <falconfix/fix50sp2/engine/protocol.h>
namespace falconfix::test {
using DefaultProtocol = fix50::Protocol;
}
#else
#error "No supported FIX version enabled for tests"
#endif

namespace falconfix::test {

template<typename Protocol>
struct ProtocolTraits {
    static constexpr auto version = Protocol::VERSION;
    static constexpr auto beginString = Protocol::BEGIN_STRING;

    using SessionType = typename Protocol::SessionType;
};

} // namespace falconfix::test
