#pragma once

#include "Asset/IAssetCreator.h"
#include "Game/IW5X64/IW5X64.h"
#include "Gdt/IGdtQueryable.h"
#include "SearchPath/ISearchPath.h"
#include "Utils/MemoryManager.h"

#include <memory>

namespace phys_preset
{
    std::unique_ptr<AssetCreator<IW5X64::AssetPhysPreset>> CreateGdtLoaderIW5X64(MemoryManager& memory, IGdtQueryable& gdt, Zone& zone);
} // namespace phys_preset
