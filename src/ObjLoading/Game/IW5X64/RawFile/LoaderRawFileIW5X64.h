#pragma once

#include "Asset/IAssetCreator.h"
#include "Game/IW5X64/IW5X64.h"
#include "SearchPath/ISearchPath.h"
#include "Utils/MemoryManager.h"

#include <memory>

namespace raw_file
{
    std::unique_ptr<AssetCreator<IW5X64::AssetRawFile>> CreateLoaderIW5X64(MemoryManager& memory, ISearchPath& searchPath);
} // namespace raw_file
