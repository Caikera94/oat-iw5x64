#pragma once

#include "Dumping/AbstractAssetDumper.h"
#include "Game/IW5X64/IW5X64.h"

namespace script
{
    class DumperIW5X64 final : public AbstractAssetDumper<IW5X64::AssetScript>
    {
    protected:
        void DumpAsset(AssetDumpingContext& context, const XAssetInfo<IW5X64::AssetScript::Type>& asset) override;
    };
} // namespace script
