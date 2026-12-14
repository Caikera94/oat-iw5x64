#include "ZoneWordSizeDetection.h"

#include <cstdint>
#include <cstring>
#include <zlib.h>

namespace
{
    // magic (8) + version (4) + unknown byte (1) + timestamp (8)
    constexpr size_t HEADER_SIZE = 21u;
    // Signed zones ("IWff0100") put the auth header chunk and the first group's hash chunk (0x2000 bytes each)
    // between the header and the deflated data.
    constexpr size_t SIGNED_DATA_OFFSET = HEADER_SIZE + 2u * 0x2000u;
    constexpr size_t PEEK_SIZE = SIGNED_DATA_OFFSET + 0x2000u;
    constexpr auto MAGIC_UNSIGNED = "IWffu100";
    constexpr auto MAGIC_SIGNED = "IWff0100";

    struct PeekBuffer
    {
        uint8_t bytes[PEEK_SIZE];
    };
} // namespace

namespace zone_word_size
{
    bool IsZoneX64(ZoneDataPeeking& filePeek, const size_t assetListOffset)
    {
        const auto& peek = filePeek.PeekStruct<PeekBuffer>();
        size_t dataOffset;
        if (std::memcmp(peek.bytes, MAGIC_UNSIGNED, 8u) == 0)
            dataOffset = HEADER_SIZE;
        else if (std::memcmp(peek.bytes, MAGIC_SIGNED, 8u) == 0)
            dataOffset = SIGNED_DATA_OFFSET;
        else
            return false;

        const auto needed = assetListOffset + 12u;
        uint8_t inflated[0x80]{};
        if (needed > sizeof(inflated))
            return false;

        z_stream stream{};
        if (inflateInit(&stream) != Z_OK)
            return false;

        stream.next_in = const_cast<Bytef*>(&peek.bytes[dataOffset]);
        stream.avail_in = static_cast<uInt>(PEEK_SIZE - dataOffset);
        stream.next_out = inflated;
        stream.avail_out = static_cast<uInt>(needed);

        const auto result = inflate(&stream, Z_SYNC_FLUSH);
        const auto produced = needed - stream.avail_out;
        inflateEnd(&stream);

        if ((result != Z_OK && result != Z_STREAM_END && result != Z_BUF_ERROR) || produced < needed)
            return false;

        uint32_t value;
        std::memcpy(&value, &inflated[assetListOffset + 8u], sizeof(value));
        return value == 0u || value == UINT32_MAX;
    }
} // namespace zone_word_size
