#pragma once

#include "Dumping/AbstractAssetDumper.h"
#include "Game/IW5X64/IW5X64.h"

namespace sound
{
    class LoadedSoundDumperIW5X64 final : public AbstractAssetDumper<IW5X64::AssetLoadedSound>
    {
    protected:
        void DumpAsset(AssetDumpingContext& context, const XAssetInfo<IW5X64::AssetLoadedSound::Type>& asset) override;
    };
} // namespace sound
