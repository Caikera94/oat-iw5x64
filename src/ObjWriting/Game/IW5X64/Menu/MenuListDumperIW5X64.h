#pragma once

#include "Dumping/AbstractAssetDumper.h"
#include "Game/IW5X64/IW5X64.h"
#include "Menu/MenuDumpingZoneState.h"

namespace menu
{
    void CreateDumpingStateForMenuListIW5X64(MenuDumpingZoneState* zoneState, const IW5X64::MenuList* menuList);

    class MenuListDumperIW5X64 final : public AbstractAssetDumper<IW5X64::AssetMenuList>
    {
    public:
        void Dump(AssetDumpingContext& context) override;

    protected:
        void DumpAsset(AssetDumpingContext& context, const XAssetInfo<IW5X64::AssetMenuList::Type>& asset) override;
    };
} // namespace menu
