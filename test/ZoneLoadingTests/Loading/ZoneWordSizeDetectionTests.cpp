#include "Loading/ZoneWordSizeDetection.h"

#include "Loading/ZoneDataPeeking.h"
#include "ZoneLoading.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <zlib.h>

namespace
{
    constexpr size_t IW4_ASSET_LIST_OFFSET = 0x28u;
    constexpr size_t IW5_ASSET_LIST_OFFSET = 0x2Cu;
    constexpr auto FOLLOWING = UINT32_MAX;

    std::string CreateFastFile(const bool isSigned, const size_t assetListOffset, const std::vector<uint32_t>& assetList)
    {
        std::vector<uint32_t> content(assetListOffset / sizeof(uint32_t), 0x10u);
        content.insert(content.end(), assetList.begin(), assetList.end());
        content.resize(0x100u, 0x20u);

        const auto contentSize = static_cast<uLong>(content.size() * sizeof(uint32_t));
        auto compressedSize = compressBound(contentSize);
        std::string compressed(compressedSize, '\0');
        REQUIRE(compress(reinterpret_cast<Bytef*>(compressed.data()), &compressedSize, reinterpret_cast<const Bytef*>(content.data()), contentSize) == Z_OK);
        compressed.resize(compressedSize);

        // magic (8), version (4), unknown byte (1), timestamp (8)
        std::string result = isSigned ? "IWff0100" : "IWffu100";
        result += std::string("\x01\0\0\0", 4u);
        result += std::string(9u, '\0');
        if (isSigned)
            result += std::string(2u * 0x2000u, '\0');

        return result + compressed;
    }

    TEST_CASE("ZoneWordSizeDetection: Tells x86 and x64 zones apart", "[zoneloading][wordsize]")
    {
        const auto isSigned = GENERATE(false, true);
        const auto assetListOffset = GENERATE(IW4_ASSET_LIST_OFFSET, IW5_ASSET_LIST_OFFSET);
        CAPTURE(isSigned, assetListOffset);

        SECTION("x86")
        {
            // stringCount, strings, assetCount, assets
            std::istringstream ss(CreateFastFile(isSigned, assetListOffset, {5u, FOLLOWING, 12u, FOLLOWING}));
            ZoneDataPeeking peeking(ss);
            REQUIRE_FALSE(zone_word_size::IsZoneX64(peeking, assetListOffset));
        }

        SECTION("x86 without script strings")
        {
            std::istringstream ss(CreateFastFile(isSigned, assetListOffset, {0u, 0u, 12u, FOLLOWING}));
            ZoneDataPeeking peeking(ss);
            REQUIRE_FALSE(zone_word_size::IsZoneX64(peeking, assetListOffset));
        }

        SECTION("x64")
        {
            // stringCount, padding, strings (8 bytes), assetCount, padding, assets (8 bytes)
            std::istringstream ss(CreateFastFile(isSigned, assetListOffset, {5u, 0u, FOLLOWING, FOLLOWING, 12u, 0u, FOLLOWING, FOLLOWING}));
            ZoneDataPeeking peeking(ss);
            REQUIRE(zone_word_size::IsZoneX64(peeking, assetListOffset));
        }

        SECTION("x64 without script strings")
        {
            std::istringstream ss(CreateFastFile(isSigned, assetListOffset, {0u, 0u, 0u, 0u, 12u, 0u, FOLLOWING, FOLLOWING}));
            ZoneDataPeeking peeking(ss);
            REQUIRE(zone_word_size::IsZoneX64(peeking, assetListOffset));
        }
    }

    TEST_CASE("ZoneWordSizeDetection: Truncated zones are not claimed as x64 and fail to load", "[zoneloading][wordsize]")
    {
        const auto length = GENERATE(as<size_t>{}, 12u, 21u, 25u);
        CAPTURE(length);

        const auto data = CreateFastFile(false, IW5_ASSET_LIST_OFFSET, {5u, 0u, FOLLOWING, FOLLOWING, 12u, 0u, FOLLOWING, FOLLOWING}).substr(0u, length);

        std::istringstream ss(data);
        ZoneDataPeeking peeking(ss);
        REQUIRE_FALSE(zone_word_size::IsZoneX64(peeking, IW5_ASSET_LIST_OFFSET));

        const auto path = std::filesystem::temp_directory_path() / "oat_truncated_zone_test.ff";
        {
            std::ofstream file(path, std::ios::binary);
            file.write(data.data(), static_cast<std::streamsize>(data.size()));
        }

        const auto zone = ZoneLoading::LoadZone(path.string(), std::nullopt);
        std::filesystem::remove(path);
        REQUIRE_FALSE(zone);
    }
} // namespace
