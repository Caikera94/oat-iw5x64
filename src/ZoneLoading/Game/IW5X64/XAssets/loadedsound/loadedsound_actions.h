#pragma once

#include "Game/IW5X64/IW5X64.h"
#include "Loading/AssetLoadingActions.h"

namespace IW5X64
{
    class Actions_LoadedSound final : public AssetLoadingActions
    {
    public:
        explicit Actions_LoadedSound(Zone& zone);

        void SetSoundData(MssSound* sound) const;
    };
} // namespace IW5X64
