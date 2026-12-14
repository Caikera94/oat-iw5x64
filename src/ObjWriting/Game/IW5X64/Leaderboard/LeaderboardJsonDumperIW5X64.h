#pragma once

#include "Dumping/AbstractAssetDumper.h"
#include "Game/IW5X64/IW5X64.h"

namespace leaderboard
{
    class JsonDumperIW5X64 final : public AbstractAssetDumper<IW5X64::AssetLeaderboard>
    {
    protected:
        void DumpAsset(AssetDumpingContext& context, const XAssetInfo<IW5X64::AssetLeaderboard::Type>& asset) override;
    };
} // namespace leaderboard
