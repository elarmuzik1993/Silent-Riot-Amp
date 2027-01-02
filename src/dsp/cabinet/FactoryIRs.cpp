// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Boris Miscenco
#include "FactoryIRs.h"
#include "BinaryData.h"

namespace sr {

const std::vector<UserIREntry>& factoryIRs()
{
    static const std::vector<UserIREntry> irs = []
    {
        struct Source { const char* name; const char* data; int size; };
        const Source sources[] = {
            { "Emerald 01 Nacho Guacamole", BinaryData::_01_nacho_guacamole_48k_wav, BinaryData::_01_nacho_guacamole_48k_wavSize },
            { "Emerald 02 Pickle Punisher", BinaryData::_02_pickle_punisher_48k_wav, BinaryData::_02_pickle_punisher_48k_wavSize },
            { "Emerald 03 Wasabi Warrior",  BinaryData::_03_wasabi_warrior_48k_wav,  BinaryData::_03_wasabi_warrior_48k_wavSize },
            { "Emerald 04 Pesto Paladin",   BinaryData::_04_pesto_paladin_48k_wav,   BinaryData::_04_pesto_paladin_48k_wavSize },
            { "Emerald 05 Don Spinacio",    BinaryData::_05_don_spinacio_48k_wav,    BinaryData::_05_don_spinacio_48k_wavSize },
            { "Emerald 06 Kill Dill",       BinaryData::_06_kill_dill_48k_wav,       BinaryData::_06_kill_dill_48k_wavSize },
        };
        static_assert(std::size(sources) == static_cast<size_t>(NUM_FACTORY_IRS));

        std::vector<UserIREntry> list(std::size(sources));
        for (size_t i = 0; i < list.size(); ++i)
        {
            const auto& s = sources[i];
            const bool ok = readUserIRFromMemory(s.data, static_cast<size_t>(s.size), s.name, list[i]);
            jassert(ok);   // the embedded files are fixed: factory_ir_tests.cpp reads all six
            juce::ignoreUnused(ok);
        }
        return list;
    }();
    return irs;
}

const UserIREntry* irForIndex(const std::vector<UserIREntry>& userIRs, int irIndex)
{
    if (irIndex < 1)
        return nullptr;
    if (irIndex <= static_cast<int>(userIRs.size()))
        return &userIRs[static_cast<size_t>(irIndex - 1)];
    if (irIndex < FIRST_FACTORY_IR_INDEX || irIndex > IR_INDEX_MAX)
        return nullptr;
    return &factoryIRs()[static_cast<size_t>(irIndex - FIRST_FACTORY_IR_INDEX)];
}

} // namespace sr
