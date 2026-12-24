// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <falconfix/session/session_id.h>

#if defined(FALCONFIX_ENABLE_FIX44)
#include <falconfix/fix44/engine/session.h>
#include <falconfix/fix44/engine/protocol.h>
#include <falconfix/fix44/messages/MarketDataIncrementalRefresh.h>
namespace falconfix::bench {
using DefaultProtocol = fix44::Protocol;
struct DefaultProtocolTraits {
    static constexpr auto beginString = fix44::Protocol::BEGIN_STRING;
    using IncrementalRefresh = fix44::messages::MarketDataIncrementalRefresh;
    using String32 = fix44::types::STRING<32>;

    static FFStatus prepareOutbound(IncrementalRefresh &message, int64_t seqNum, const falconfix::SessionID &sid) noexcept {
        return falconfix::prepareOutbound<fix44::engine::Dialect>(message, seqNum, sid);
    }
};
} // namespace falconfix::bench
#elif defined(FALCONFIX_ENABLE_FIX43)
#include <falconfix/fix43/engine/session.h>
#include <falconfix/fix43/engine/protocol.h>
#include <falconfix/fix43/messages/MarketDataIncrementalRefresh.h>
namespace falconfix::bench {
using DefaultProtocol = fix43::Protocol;
struct DefaultProtocolTraits {
    static constexpr auto beginString = fix43::Protocol::BEGIN_STRING;
    using IncrementalRefresh = fix43::messages::MarketDataIncrementalRefresh;
    using String32 = fix43::types::STRING<32>;

    static FFStatus prepareOutbound(IncrementalRefresh &message, int64_t seqNum, const falconfix::SessionID &sid) noexcept {
        return falconfix::prepareOutbound<fix43::engine::Dialect>(message, seqNum, sid);
    }
};
} // namespace falconfix::bench
#elif defined(FALCONFIX_ENABLE_FIX42)
#include <falconfix/fix42/engine/session.h>
#include <falconfix/fix42/engine/protocol.h>
#include <falconfix/fix42/messages/MarketDataIncrementalRefresh.h>
namespace falconfix::bench {
using DefaultProtocol = fix42::Protocol;
struct DefaultProtocolTraits {
    static constexpr auto beginString = fix42::Protocol::BEGIN_STRING;
    using IncrementalRefresh = fix42::messages::MarketDataIncrementalRefresh;
    using String32 = fix42::types::STRING<32>;

    static FFStatus prepareOutbound(IncrementalRefresh &message, int64_t seqNum, const falconfix::SessionID &sid) noexcept {
        return falconfix::prepareOutbound<fix42::engine::Dialect>(message, seqNum, sid);
    }
};
} // namespace falconfix::bench
#elif defined(FALCONFIX_ENABLE_FIX41)
#include <falconfix/fix41/engine/session.h>
#include <falconfix/fix41/engine/protocol.h>
#include <falconfix/fix41/messages/MarketDataIncrementalRefresh.h>
namespace falconfix::bench {
using DefaultProtocol = fix41::Protocol;
struct DefaultProtocolTraits {
    static constexpr auto beginString = fix41::Protocol::BEGIN_STRING;
    using IncrementalRefresh = fix41::messages::MarketDataIncrementalRefresh;
    using String32 = fix41::types::STRING<32>;

    static FFStatus prepareOutbound(IncrementalRefresh &message, int64_t seqNum, const falconfix::SessionID &sid) noexcept {
        return falconfix::prepareOutbound<fix41::engine::Dialect>(message, seqNum, sid);
    }
};
} // namespace falconfix::bench
#elif defined(FALCONFIX_ENABLE_FIX40)
#include <falconfix/fix40/engine/session.h>
#include <falconfix/fix40/engine/protocol.h>
#include <falconfix/fix40/messages/MarketDataIncrementalRefresh.h>
namespace falconfix::bench {
using DefaultProtocol = fix40::Protocol;
struct DefaultProtocolTraits {
    static constexpr auto beginString = fix40::Protocol::BEGIN_STRING;
    using IncrementalRefresh = fix40::messages::MarketDataIncrementalRefresh;
    using String32 = fix40::types::STRING<32>;

    static FFStatus prepareOutbound(IncrementalRefresh &message, int64_t seqNum, const falconfix::SessionID &sid) noexcept {
        return falconfix::prepareOutbound<fix40::engine::Dialect>(message, seqNum, sid);
    }
};
} // namespace falconfix::bench
#elif defined(FALCONFIX_ENABLE_FIX50)
#include <falconfix/fix50/engine/session.h>
#include <falconfix/fix50/engine/protocol.h>
#include <falconfix/fix50/messages/MarketDataIncrementalRefresh.h>
namespace falconfix::bench {
using DefaultProtocol = fix50::Protocol;
struct DefaultProtocolTraits {
    static constexpr auto beginString = fix50::Protocol::BEGIN_STRING;
    using IncrementalRefresh = fix50::messages::MarketDataIncrementalRefresh;
    using String32 = fix50::types::STRING<32>;

    static FFStatus prepareOutbound(IncrementalRefresh &message, int64_t seqNum, const falconfix::SessionID &sid) noexcept {
        return falconfix::prepareOutbound<fix50::engine::Dialect>(message, seqNum, sid);
    }
};
} // namespace falconfix::bench
#elif defined(FALCONFIX_ENABLE_FIX50SP1)
#include <falconfix/fix50sp1/engine/session.h>
#include <falconfix/fix50sp1/engine/protocol.h>
#include <falconfix/fix50sp1/messages/MarketDataIncrementalRefresh.h>
namespace falconfix::bench {
using DefaultProtocol = fix50::Protocol;
struct DefaultProtocolTraits {
    static constexpr auto beginString = fix50::Protocol::BEGIN_STRING;
    using IncrementalRefresh = fix50::messages::MarketDataIncrementalRefresh;
    using String32 = fix50::types::STRING<32>;

    static FFStatus prepareOutbound(IncrementalRefresh &message, int64_t seqNum, const falconfix::SessionID &sid) noexcept {
        return falconfix::prepareOutbound<fix50::engine::Dialect>(message, seqNum, sid);
    }
};
} // namespace falconfix::bench
#elif defined(FALCONFIX_ENABLE_FIX50SP2)
#include <falconfix/fix50sp2/engine/session.h>
#include <falconfix/fix50sp2/engine/protocol.h>
#include <falconfix/fix50sp2/messages/MarketDataIncrementalRefresh.h>
namespace falconfix::bench {
using DefaultProtocol = fix50::Protocol;
struct DefaultProtocolTraits {
    static constexpr auto beginString = fix50::Protocol::BEGIN_STRING;
    using IncrementalRefresh = fix50::messages::MarketDataIncrementalRefresh;
    using String32 = fix50::types::STRING<32>;

    static FFStatus prepareOutbound(IncrementalRefresh &message, int64_t seqNum, const falconfix::SessionID &sid) noexcept {
        return falconfix::prepareOutbound<fix50::engine::Dialect>(message, seqNum, sid);
    }
};
} // namespace falconfix::bench
#else
#error "No supported FIX version enabled for benchmarks"
#endif
