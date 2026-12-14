#pragma once

#include "Dumping/AbstractAssetDumper.h"
#include "Game/IW5X64/IW5X64.h"

namespace attachment
{
    class JsonDumperIW5X64 final : public AbstractAssetDumper<IW5X64::AssetAttachment>
    {
    protected:
        void DumpAsset(AssetDumpingContext& context, const XAssetInfo<IW5X64::AssetAttachment::Type>& asset) override;
    };
} // namespace attachment
