#include "clipmap_t_actions.h"

#include <cassert>
#include <cstring>

using namespace IW5X64;

Actions_clipMap_t::Actions_clipMap_t(Zone& zone)
    : AssetLoadingActions(zone)
{
}

void Actions_clipMap_t::OnClipMapLoaded(clipMap_t* clipMap) const
{
    if (!clipMap->partitions)
        return;

    // Partitions without borders can point past the end of the border array.
    // Writing such a pointer would read out of bounds and add a border made of unrelated memory to the zone.
    const auto* bordersEnd = clipMap->borders + clipMap->borderCount;
    for (auto i = 0; i < clipMap->partitionCount; i++)
    {
        auto& partition = clipMap->partitions[i];
        if (partition.borderCount == 0 && partition.borders >= bordersEnd)
            partition.borders = nullptr;
    }
}

void Actions_clipMap_t::ReallocClipInfo(const ClipInfo* clipInfo, clipMap_t* clipMap) const
{
    clipMap->pInfo = m_zone.Memory().Alloc<ClipInfo>();
    memcpy(clipMap->pInfo, clipInfo, sizeof(ClipInfo));
}
