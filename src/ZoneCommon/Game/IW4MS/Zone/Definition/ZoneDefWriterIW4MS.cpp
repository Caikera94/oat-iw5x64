#include "ZoneDefWriterIW4MS.h"

#include "Game/IW4MS/IW4MS.h"

using namespace IW4MS;

void ZoneDefWriter::WriteMetaData(ZoneDefinitionOutputStream& stream, const Zone& zone) const {}

void ZoneDefWriter::WriteContent(ZoneDefinitionOutputStream& stream, const Zone& zone, const ZoneDefFilter& filter) const
{
    const auto* game = IGame::GetGameById(zone.m_game_id);

    // Localized strings are all collected in one string file. So only add this to the zone file.
    auto localizePoolAssets = zone.m_pools.PoolAssets<AssetLocalize>();
    if (localizePoolAssets.begin() != localizePoolAssets.end() && filter.ShouldWriteAssetType(ASSET_TYPE_LOCALIZE_ENTRY))
        stream.WriteEntry(*game->GetAssetTypeName(ASSET_TYPE_LOCALIZE_ENTRY), zone.m_name);

    // Every other asset keeps the order it has in the fastfile, menu lists included (as OAT 0.34.1 does).
    // Listing the menu lists first made the Linker write the menus, and the references they create, before the
    // rest of the zone: the game then resolved a missing menu material against a "$default" material that was
    // not loaded yet and stopped with 'Could not load default asset $default for asset type material'.
    for (const auto& asset : zone.m_pools)
    {
        if (!filter.ShouldWriteAsset(*asset))
            continue;

        switch (asset->m_type)
        {
        case ASSET_TYPE_LOCALIZE_ENTRY:
            break;

        default:
            stream.WriteEntry(*game->GetAssetTypeName(asset->m_type), filter.EntryName(*asset));
            break;
        }
    }
}
