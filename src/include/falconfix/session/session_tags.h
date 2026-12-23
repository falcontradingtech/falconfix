// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <cstdint>

// The tags the session itself reads or writes. They are the same in every FIX version.
namespace falconfix::session_tags {

inline constexpr int32_t BeginString = 8;
inline constexpr int32_t BodyLength = 9;
inline constexpr int32_t CheckSum = 10;
inline constexpr int32_t MsgSeqNum = 34;
inline constexpr int32_t MsgType = 35;
inline constexpr int32_t NewSeqNo = 36;
inline constexpr int32_t PossDupFlag = 43;
inline constexpr int32_t SenderCompID = 49;
inline constexpr int32_t SendingTime = 52;
inline constexpr int32_t TargetCompID = 56;
inline constexpr int32_t PossResend = 97;
inline constexpr int32_t EncryptMethod = 98;
inline constexpr int32_t HeartBtInt = 108;
inline constexpr int32_t GapFillFlag = 123;
inline constexpr int32_t ResetSeqNumFlag = 141;

} // namespace falconfix::session_tags
