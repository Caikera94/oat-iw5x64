#pragma once

#include "Loading/ZoneDataPeeking.h"

#include <cstddef>

namespace zone_word_size
{
    /**
     * \brief Tells x86 and x64 builds of the same IW game apart when their fastfile headers are identical
     *        (MW2 Microsoft/Steam x64 vs MW2, MW3 Steam x64 vs MW3).
     *
     * Unsigned ("IWffu100") and signed ("IWff0100", the multiplayer zones) zones are inspected. The XFile is followed
     * by XAssetList, which starts with ScriptStringList { int count; const char** strings; }:
     *
     *   x86: +0 count, +4 strings (4 bytes), +8 assetCount
     *   x64: +0 count, +4 padding,           +8 strings (8 bytes)
     *
     * \param assetListOffset Offset of XAssetList in the inflated data (size of XFile).
     * \return true when the dword at assetListOffset + 8 is 0 or -1. That is the low half of a serialized
     *         pointer for x64, while for x86 it is assetCount, which is never 0 or -1 in a real zone.
     */
    bool IsZoneX64(ZoneDataPeeking& filePeek, size_t assetListOffset);
} // namespace zone_word_size
