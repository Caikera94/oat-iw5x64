#pragma once

#include "Dumping/AbstractAssetDumper.h"
#include "Game/IW5X64/IW5X64.h"

namespace raw_file
{
    class DumperIW5X64 final : public AbstractAssetDumper<IW5X64::AssetRawFile>
    {
    protected:
        void DumpAsset(AssetDumpingContext& context, const XAssetInfo<IW5X64::AssetRawFile::Type>& asset) override;
    };
} // namespace raw_file
