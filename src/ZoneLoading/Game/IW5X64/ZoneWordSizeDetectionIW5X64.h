#pragma once

#include "Loading/ZoneDataPeeking.h"

namespace IW5X64
{
    /**
     * \brief Tells MW3 x86 fastfiles apart from MW3 Steam x64 fastfiles.
     *
     * Both builds write the same header ("IWffu100", version 1), so the header alone is ambiguous.
     * The first bytes of the inflated XFile are not: after XFile (11 dwords) comes the
     * XAssetList, which starts with ScriptStringList { int count; const char** strings; }.
     *
     *   x86: +0x2C count, +0x30 strings (4 bytes), +0x34 assetCount, +0x38 assets
     *   x64: +0x2C count, +0x30 padding,           +0x34 strings (8 bytes), +0x3C assetCount
     *
     * At +0x34 an x86 zone holds assetCount, which is never 0 nor -1 in a real zone, while an x64
     * zone holds the low half of a serialized pointer, which is always 0 or -1 (FOLLOWING).
     *
     * \return true for x64 zones, false for x86 zones. Works for signed and unsigned zones. Anything that
     *         cannot be inflated is reported as x86 so it keeps loading as plain IW5.
     */
    bool IsZoneX64(ZoneDataPeeking& filePeek);
} // namespace IW5X64
