#pragma once

#include "Dumping/AbstractAssetDumper.h"
#include "Game/IW5X64/IW5X64.h"

namespace string_table
{
    class DumperIW5X64 final : public AbstractAssetDumper<IW5X64::AssetStringTable>
    {
    protected:
        void DumpAsset(AssetDumpingContext& context, const XAssetInfo<IW5X64::AssetStringTable::Type>& asset) override;
    };
} // namespace string_table
