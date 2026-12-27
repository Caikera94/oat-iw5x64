#pragma once

#include "Game/IW5X64/IW5X64.h"
#include "Loading/AssetLoadingActions.h"

namespace IW5X64
{
    class Actions_clipMap_t final : public AssetLoadingActions
    {
    public:
        explicit Actions_clipMap_t(Zone& zone);

        void OnClipMapLoaded(clipMap_t* clipMap) const;
        void ReallocClipInfo(const ClipInfo* clipInfo, clipMap_t* clipMap) const;
    };
} // namespace IW5X64
