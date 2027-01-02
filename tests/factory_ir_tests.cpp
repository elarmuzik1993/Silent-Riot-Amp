// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Boris Miscenco
// Factory IR Tests — the embedded Emerald pack, and which IR an IR_INDEX means
// Requires JUCE (separate test target: SilentRiotJuceTests)

#include <catch2/catch_test_macros.hpp>
#include <vector>

#include "dsp/cabinet/FactoryIRs.h"

using namespace sr;

namespace {

std::vector<UserIREntry> userList(int count)
{
    std::vector<UserIREntry> irs(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i)
    {
        auto& e = irs[static_cast<size_t>(i)];
        e.name = "user " + juce::String(i + 1);
        e.sampleRate = 48000.0;
        e.numChannels = 1;
        e.numSamples = 16;
        e.audioData.setSize(1, 16);
        e.audioData.clear();
        e.audioData.setSample(0, 0, 1.0f);
    }
    return irs;
}

} // namespace

TEST_CASE("Factory IRs: the six Emerald IRs decode, in the pack's order", "[cabinet][ir][factory]")
{
    const char* names[] = { "Emerald 01 Nacho Guacamole", "Emerald 02 Pickle Punisher",
                            "Emerald 03 Wasabi Warrior",  "Emerald 04 Pesto Paladin",
                            "Emerald 05 Don Spinacio",    "Emerald 06 Kill Dill" };
    const auto& irs = factoryIRs();
    REQUIRE(irs.size() == 6);
    for (size_t i = 0; i < irs.size(); ++i)
    {
        INFO(names[i]);
        CHECK(irs[i].name == names[i]);
        CHECK(irs[i].sampleRate == 48000.0);
        CHECK(irs[i].numChannels == 1);
        // Every file is a little longer than the cap, so it is cut and faded
        // to zero like a user's file.
        REQUIRE(irs[i].numSamples == MAX_USER_IR_SAMPLES);
        CHECK(irs[i].audioData.getSample(0, MAX_USER_IR_SAMPLES - 1) == 0.0f);
        CHECK(isLoadableIR(irs[i].audioData));
        // The pack is peak-normalised: a wrong or swapped decode would show here.
        CHECK(irs[i].audioData.getMagnitude(0, MAX_USER_IR_SAMPLES) > 0.9f);
    }
}

TEST_CASE("Factory IRs: numbers 27-32 in a range that stays 0-32", "[cabinet][ir][factory]")
{
    // Hosts store automation as 0..1 of this range, and projects store the
    // number: neither may move.
    REQUIRE(IR_INDEX_MAX == 32);
    REQUIRE(FIRST_FACTORY_IR_INDEX == 27);

    const auto users = userList(2);
    CHECK(irForIndex(users, -1) == nullptr);
    CHECK(irForIndex(users, 0) == nullptr);
    CHECK(irForIndex(users, 1) == &users[0]);
    CHECK(irForIndex(users, 2) == &users[1]);
    CHECK(irForIndex(users, 3) == nullptr);
    CHECK(irForIndex(users, 26) == nullptr);
    for (int i = 0; i < NUM_FACTORY_IRS; ++i)
        CHECK(irForIndex(users, 27 + i) == &factoryIRs()[static_cast<size_t>(i)]);
    CHECK(irForIndex(users, 33) == nullptr);
}

TEST_CASE("Factory IRs: an old project's user IR keeps its number", "[cabinet][ir][factory]")
{
    const auto full = userList(32);
    for (int i = 1; i <= 32; ++i)
        CHECK(irForIndex(full, i) == &full[static_cast<size_t>(i - 1)]);

    const auto some = userList(28);
    CHECK(irForIndex(some, 28) == &some[27]);
    CHECK(irForIndex(some, 29) == &factoryIRs()[2]);
}

TEST_CASE("Factory IRs: applyUserIRIndex plays them with no user IRs", "[cabinet][ir][factory]")
{
    CabinetSim cab;
    cab.prepare(48000.0, 512, 2);
    for (const auto load : { IRLoad::Async, IRLoad::Now })
    {
        REQUIRE(applyUserIRIndex(cab, {}, 27, load));
        CHECK(cab.useIR.load());
        CHECK(cab.getIRTailSeconds() > 0.1);
        REQUIRE_FALSE(applyUserIRIndex(cab, {}, 0, load));
        CHECK_FALSE(cab.useIR.load());
    }
}
