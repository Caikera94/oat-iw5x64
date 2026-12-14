#pragma once

#include "Asset/IAssetCreator.h"
#include "Game/IW5X64/IW5X64.h"
#include "SearchPath/ISearchPath.h"
#include "Utils/MemoryManager.h"
#include "Zone/Zone.h"

#include <memory>

namespace localize
{
    std::unique_ptr<AssetCreator<IW5X64::AssetLocalize>> CreateLoaderIW5X64(MemoryManager& memory, ISearchPath& searchPath, Zone& zone);
} // namespace localize
