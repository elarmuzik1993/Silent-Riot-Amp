// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Boris Miscenco
#pragma once
// FactoryIRs — the cabinet IRs built into the plugin (Jester's Emerald Pack, CC0:
// resources/ir/emerald/LICENCE.md), and which IR an IR_INDEX number means.

#include "UserIRState.h"

namespace sr {

inline constexpr int NUM_FACTORY_IRS = IR_INDEX_MAX - MAX_USER_IRS;
inline constexpr int FIRST_FACTORY_IR_INDEX = MAX_USER_IRS + 1;

// The pack in its own order: entry i plays on IR_INDEX FIRST_FACTORY_IR_INDEX + i.
// Decoded from the binary on the first call, which allocates: never from the
// audio thread. Any other thread may call it; the list never changes after.
const std::vector<UserIREntry>& factoryIRs();

// The IR that IR_INDEX `irIndex` plays, or nullptr for none (0 = the built-in
// cab, or a number with no IR on it). User IRs come first: a project saved when
// there were 32 user slots can hold one on a factory number, and must keep
// playing it. The pointer is into `userIRs` or the factory list.
const UserIREntry* irForIndex(const std::vector<UserIREntry>& userIRs, int irIndex);

} // namespace sr
