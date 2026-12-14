#pragma once

#include "Dumping/AbstractAssetDumper.h"
#include "Game/IW5X64/IW5X64.h"

namespace localize
{
    class DumperIW5X64 final : public AbstractSingleProgressAssetDumper<IW5X64::AssetLocalize>
    {
    public:
        void Dump(AssetDumpingContext& context) override;
    };
} // namespace localize
