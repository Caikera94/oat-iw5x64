#include "ObjCompilerIW5X64.h"

#include "Game/IW5X64/Font/FontCompilerIW5X64.h"
#include "Game/IW5X64/IW5X64.h"
#include "Game/IW5X64/Techset/TechniqueCompilerIW5X64.h"
#include "Game/IW5X64/Techset/TechsetCompilerIW5X64.h"
#include "Game/IW5X64/Techset/VertexDeclCompilerIW5X64.h"
#include "Image/ImageIwdPostProcessor.h"

#include <memory>

using namespace IW5X64;

namespace
{
    void ConfigureCompilers(AssetCreatorCollection& collection, Zone& zone, ISearchPath& searchPath)
    {
        auto& memory = zone.Memory();

        collection.AddAssetCreator(techset::CreateVertexDeclCompilerIW5X64(memory));
        collection.AddAssetCreator(techset::CreateTechsetCompilerIW5X64(memory, searchPath));
        collection.AddAssetCreator(font::CreateCompilerIW5X64(memory, searchPath));

        collection.AddSubAssetCreator(techset::CreateTechniqueCompilerIW5X64(memory, zone, searchPath));
    }

    void ConfigurePostProcessors(AssetCreatorCollection& collection,
                                 Zone& zone,
                                 const ZoneDefinitionContext& zoneDefinition,
                                 ISearchPath& searchPath,
                                 ZoneAssetCreationStateContainer& zoneStates,
                                 IOutputPath& outDir)
    {
        auto& memory = zone.Memory();

        if (image::IwdPostProcessor<AssetImage>::AppliesToZoneDefinition(zoneDefinition))
            collection.AddAssetPostProcessor(std::make_unique<image::IwdPostProcessor<AssetImage>>(zoneDefinition, searchPath, zoneStates, outDir));
    }
} // namespace

void ObjCompiler::ConfigureCreatorCollection(AssetCreatorCollection& collection,
                                             Zone& zone,
                                             const ZoneDefinitionContext& zoneDefinition,
                                             ISearchPath& searchPath,
                                             IGdtQueryable& gdt,
                                             ZoneAssetCreationStateContainer& zoneStates,
                                             IOutputPath& outDir,
                                             IOutputPath& cacheDir) const
{
    ConfigureCompilers(collection, zone, searchPath);
    ConfigurePostProcessors(collection, zone, zoneDefinition, searchPath, zoneStates, outDir);
}
