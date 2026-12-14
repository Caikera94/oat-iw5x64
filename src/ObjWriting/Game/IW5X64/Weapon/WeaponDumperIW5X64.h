#pragma once

#include "Dumping/AbstractAssetDumper.h"
#include "Game/IW5X64/IW5X64.h"

namespace weapon
{
    class DumperIW5X64 final : public AbstractAssetDumper<IW5X64::AssetWeapon>
    {
    protected:
        void DumpAsset(AssetDumpingContext& context, const XAssetInfo<IW5X64::AssetWeapon::Type>& asset) override;
    };
} // namespace weapon
