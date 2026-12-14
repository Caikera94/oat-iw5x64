#pragma once

#include "Dumping/AbstractAssetDumper.h"
#include "Game/IW5X64/IW5X64.h"

namespace phys_preset
{
    class InfoStringDumperIW5X64 final : public AbstractAssetDumper<IW5X64::AssetPhysPreset>
    {
    protected:
        void DumpAsset(AssetDumpingContext& context, const XAssetInfo<IW5X64::AssetPhysPreset::Type>& asset) override;
    };
} // namespace phys_preset
