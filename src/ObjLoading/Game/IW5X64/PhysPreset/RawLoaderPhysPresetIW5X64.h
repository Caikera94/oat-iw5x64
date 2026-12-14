#pragma once

#include "Asset/IAssetCreator.h"
#include "Game/IW5X64/IW5X64.h"
#include "SearchPath/ISearchPath.h"
#include "Utils/MemoryManager.h"

#include <memory>

namespace phys_preset
{
    std::unique_ptr<AssetCreator<IW5X64::AssetPhysPreset>> CreateRawLoaderIW5X64(MemoryManager& memory, ISearchPath& searchPath, Zone& zone);
} // namespace phys_preset
