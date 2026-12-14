#pragma once

#include "Game/IW5X64/IW5X64.h"
#include "Loading/AssetLoadingActions.h"

namespace IW5X64
{
    class Actions_XModel final : public AssetLoadingActions
    {
    public:
        explicit Actions_XModel(Zone& zone);

        void SetModelSurfs(XModelLodInfo* lodInfo, XModelSurfs* modelSurfs) const;
    };
} // namespace IW5X64
