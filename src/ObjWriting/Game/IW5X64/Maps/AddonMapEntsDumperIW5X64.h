#pragma once

#include "Dumping/AbstractAssetDumper.h"
#include "Game/IW5X64/IW5X64.h"

namespace addon_map_ents
{
    class DumperIW5X64 final : public AbstractAssetDumper<IW5X64::AssetAddonMapEnts>
    {
    protected:
        void DumpAsset(AssetDumpingContext& context, const XAssetInfo<IW5X64::AssetAddonMapEnts::Type>& asset) override;
    };
} // namespace addon_map_ents
