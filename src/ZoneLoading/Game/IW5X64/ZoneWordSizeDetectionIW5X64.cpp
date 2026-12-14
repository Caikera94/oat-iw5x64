#include "ZoneWordSizeDetectionIW5X64.h"

#include "Loading/ZoneWordSizeDetection.h"

namespace IW5X64
{
    bool IsZoneX64(ZoneDataPeeking& filePeek)
    {
        // IW5 XFile: size, externalSize, blockSize[9]
        return zone_word_size::IsZoneX64(filePeek, 0x2Cu);
    }
} // namespace IW5X64
