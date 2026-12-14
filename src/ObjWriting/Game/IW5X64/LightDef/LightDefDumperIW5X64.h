#pragma once

#include "Dumping/AbstractAssetDumper.h"
#include "Game/IW5X64/IW5X64.h"

namespace light_def
{
    class DumperIW5X64 final : public AbstractAssetDumper<IW5X64::AssetLightDef>
    {
    protected:
        void DumpAsset(AssetDumpingContext& context, const XAssetInfo<IW5X64::AssetLightDef::Type>& asset) override;
    };
} // namespace light_def
