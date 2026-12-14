#pragma once

#include "Asset/IAssetCreator.h"
#include "Game/IW5X64/IW5X64.h"
#include "SearchPath/ISearchPath.h"
#include "Utils/MemoryManager.h"

#include <memory>

namespace leaderboard
{
    std::unique_ptr<AssetCreator<IW5X64::AssetLeaderboard>> CreateLoaderIW5X64(MemoryManager& memory, ISearchPath& searchPath);
} // namespace leaderboard
