#pragma once

#include "Dumping/AbstractAssetDumper.h"
#include "Game/IW5X64/IW5X64.h"

namespace sound_curve
{
    class DumperIW5X64 final : public AbstractAssetDumper<IW5X64::AssetSoundCurve>
    {
    protected:
        void DumpAsset(AssetDumpingContext& context, const XAssetInfo<IW5X64::AssetSoundCurve::Type>& asset) override;
    };
} // namespace sound_curve
