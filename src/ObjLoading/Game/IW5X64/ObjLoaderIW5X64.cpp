#include "ObjLoaderIW5X64.h"

#include "Utils/Logging/Log.h"

#ifdef ARCH_x64
#include "Asset/GlobalAssetPoolsLoader.h"
#include "Game/IW5X64/AssetMarkerIW5X64.h"
#include "Game/IW5X64/Font/FontLoaderIW5X64.h"
#include "Game/IW5X64/GameIW5X64.h"
#include "Game/IW5X64/IW5X64.h"
#include "Game/IW5X64/Image/ImageLoaderEmbeddedIW5X64.h"
#include "Game/IW5X64/Image/ImageLoaderExternalIW5X64.h"
#include "Game/IW5X64/Techset/PixelShaderLoaderIW5X64.h"
#include "Game/IW5X64/Techset/VertexShaderLoaderIW5X64.h"
#include "Game/IW5X64/Tracer/GdtLoaderTracerIW5X64.h"
#include "Game/IW5X64/Tracer/RawLoaderTracerIW5X64.h"
#include "Game/IW5X64/Vehicle/GdtLoaderVehicleIW5X64.h"
#include "Game/IW5X64/Vehicle/RawLoaderVehicleIW5X64.h"
#include "Game/IW5X64/Weapon/AccuracyGraphLoaderIW5X64.h"
#include "Game/IW5X64/XAnim/XAnimLoaderIW5X64.h"
#include "Game/IW5X64/XModel/LoaderXModelIW5X64.h"
#include "Leaderboard/LoaderLeaderboardIW5X64.h"
#include "LightDef/LightDefLoaderIW5X64.h"
#include "Localize/LoaderLocalizeIW5X64.h"
#include "Material/LoaderMaterialIW5X64.h"
#include "Menu/LoaderMenuListIW5X64.h"
#include "ObjLoading.h"
#include "PhysPreset/GdtLoaderPhysPresetIW5X64.h"
#include "PhysPreset/RawLoaderPhysPresetIW5X64.h"
#include "RawFile/LoaderRawFileIW5X64.h"
#include "Script/LoaderScriptFileIW5X64.h"
#include "Sound/LoaderSoundCurveIW5X64.h"
#include "StringTable/LoaderStringTableIW5X64.h"
#include "Weapon/GdtLoaderWeaponIW5X64.h"
#include "Weapon/LoaderAttachmentIW5X64.h"
#include "Weapon/RawLoaderWeaponIW5X64.h"

#include <memory>
#endif // ARCH_x64

using namespace IW5X64;

void ObjLoader::LoadReferencedContainersForZone([[maybe_unused]] ISearchPath& searchPath, [[maybe_unused]] Zone& zone) const {}

void ObjLoader::UnloadContainersOfZone([[maybe_unused]] Zone& zone) const {}

#ifdef ARCH_x64

namespace
{
    void ConfigureDefaultCreators(AssetCreatorCollection& collection, Zone& zone)
    {
        auto& memory = zone.Memory();

        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetPhysPreset>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetPhysCollMap>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetXAnim>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetXModelSurfs>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetXModel>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetMaterial>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetPixelShader>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetVertexShader>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetVertexDecl>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetTechniqueSet>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetImage>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetSound>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetSoundCurve>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetLoadedSound>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetClipMap>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetComWorld>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetGlassWorld>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetPathData>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetVehicleTrack>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetMapEnts>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetFxWorld>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetGfxWorld>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetLightDef>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetFont>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetMenuList>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetMenu>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetLocalize>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetAttachment>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetWeapon>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetFx>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetImpactFx>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetSurfaceFx>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetRawFile>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetScript>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetStringTable>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetLeaderboard>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetStructuredDataDef>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetTracer>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetVehicle>>(memory));
        collection.AddDefaultAssetCreator(std::make_unique<DefaultAssetCreator<AssetAddonMapEnts>>(memory));
    }

    void ConfigureGlobalAssetPoolsLoaders(AssetCreatorCollection& collection, Zone& zone)
    {
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetPhysPreset>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetPhysCollMap>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetXAnim>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetXModelSurfs>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetXModel>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetMaterial>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetPixelShader>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetVertexShader>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetVertexDecl>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetTechniqueSet>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetImage>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetSound>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetSoundCurve>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetLoadedSound>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetClipMap>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetComWorld>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetGlassWorld>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetPathData>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetVehicleTrack>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetMapEnts>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetFxWorld>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetGfxWorld>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetLightDef>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetFont>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetMenuList>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetMenu>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetLocalize>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetAttachment>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetWeapon>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetFx>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetImpactFx>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetSurfaceFx>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetRawFile>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetScript>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetStringTable>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetLeaderboard>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetStructuredDataDef>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetTracer>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetVehicle>>(zone));
        collection.AddAssetCreator(std::make_unique<GlobalAssetPoolsLoader<AssetAddonMapEnts>>(zone));
    }

    void ConfigureLoaders(AssetCreatorCollection& collection, Zone& zone, ISearchPath& searchPath, IGdtQueryable& gdt)
    {
        auto& memory = zone.Memory();

        collection.AddAssetCreator(phys_preset::CreateRawLoaderIW5X64(memory, searchPath, zone));
        collection.AddAssetCreator(phys_preset::CreateGdtLoaderIW5X64(memory, gdt, zone));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderPhysCollMap>(memory));
        collection.AddAssetCreator(xanim::CreateLoaderIW5X64(memory, searchPath, zone));
        collection.AddAssetCreator(xmodel::CreateLoaderIW5X64(memory, searchPath, zone));
        collection.AddAssetCreator(material::CreateLoaderIW5X64(memory, searchPath));
        collection.AddAssetCreator(techset::CreateVertexShaderLoaderIW5X64(memory, searchPath));
        collection.AddAssetCreator(techset::CreatePixelShaderLoaderIW5X64(memory, searchPath));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderTechniqueSet>(memory));
        collection.AddAssetCreator(image::CreateLoaderEmbeddedIW5X64(memory, searchPath));
        collection.AddAssetCreator(image::CreateLoaderExternalIW5X64(memory, searchPath));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderSound>(memory));
        collection.AddAssetCreator(sound_curve::CreateLoaderIW5X64(memory, searchPath));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderLoadedSound>(memory));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderClipMap>(memory));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderComWorld>(memory));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderGlassWorld>(memory));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderPathData>(memory));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderVehicleTrack>(memory));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderMapEnts>(memory));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderFxWorld>(memory));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderGfxWorld>(memory));
        collection.AddAssetCreator(light_def::CreateLoaderIW5X64(memory, searchPath));
        collection.AddAssetCreator(font::CreateLoaderIW5X64(memory, searchPath));
        collection.AddAssetCreator(menu::CreateMenuListLoaderIW5X64(memory, searchPath));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderMenu>(memory));
        collection.AddAssetCreator(localize::CreateLoaderIW5X64(memory, searchPath, zone));
        collection.AddAssetCreator(attachment::CreateLoaderIW5X64(memory, searchPath));
        collection.AddAssetCreator(weapon::CreateRawLoaderIW5X64(memory, searchPath, zone));
        collection.AddAssetCreator(weapon::CreateGdtLoaderIW5X64(memory, searchPath, gdt, zone));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderFx>(memory));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderImpactFx>(memory));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderSurfaceFx>(memory));
        collection.AddAssetCreator(raw_file::CreateLoaderIW5X64(memory, searchPath));
        collection.AddAssetCreator(script::CreateLoaderIW5X64(memory, searchPath));
        collection.AddAssetCreator(string_table::CreateLoaderIW5X64(memory, searchPath));
        collection.AddAssetCreator(leaderboard::CreateLoaderIW5X64(memory, searchPath));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderStructuredDataDef>(memory));
        collection.AddAssetCreator(tracer::CreateRawLoaderIW5X64(memory, searchPath, zone));
        collection.AddAssetCreator(tracer::CreateGdtLoaderIW5X64(memory, gdt, zone));
        collection.AddAssetCreator(vehicle::CreateRawLoaderIW5X64(memory, searchPath, zone));
        collection.AddAssetCreator(vehicle::CreateGdtLoaderIW5X64(memory, gdt, zone));
        // collection.AddAssetCreator(std::make_unique<AssetLoaderAddonMapEnts>(memory));

        collection.AddSubAssetCreator(weapon::CreateAccuracyGraphLoaderIW5X64(memory, searchPath));
    }
} // namespace

void ObjLoader::ConfigureCreatorCollection(AssetCreatorCollection& collection, Zone& zone, ISearchPath& searchPath, IGdtQueryable& gdt) const
{
    ConfigureDefaultCreators(collection, zone);
    ConfigureLoaders(collection, zone, searchPath, gdt);
    ConfigureGlobalAssetPoolsLoaders(collection, zone);
}
#else
void ObjLoader::ConfigureCreatorCollection([[maybe_unused]] AssetCreatorCollection& collection,
                                           [[maybe_unused]] Zone& zone,
                                           [[maybe_unused]] ISearchPath& searchPath,
                                           [[maybe_unused]] IGdtQueryable& gdt) const
{
    con::error("Loading IW5X64 assets from source needs a 64 bit build: its pointers are 8 bytes wide.");
}
#endif // ARCH_x64
