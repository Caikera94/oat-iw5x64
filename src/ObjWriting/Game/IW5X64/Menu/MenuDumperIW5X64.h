#pragma once

#include "Dumping/AbstractAssetDumper.h"
#include "Game/IW5X64/IW5X64.h"

namespace menu
{
    class MenuDumperIW5X64 final : public AbstractAssetDumper<IW5X64::AssetMenu>
    {
    protected:
        void DumpAsset(AssetDumpingContext& context, const XAssetInfo<IW5X64::AssetMenu::Type>& asset) override;
    };
} // namespace menu
