#include "ObjWriterIW5X64.h"

#include "Game/IW4/XAnim/XAnimDumperIW4.h"
#include "Game/IW5X64/Font/FontDumperIW5X64.h"
#include "Game/IW5X64/Image/ImageDumperIW5X64.h"
#include "Game/IW5X64/Maps/MapEntsDumperIW5X64.h"
#include "Game/IW5X64/Material/MaterialJsonDumperIW5X64.h"
#include "Game/IW5X64/Techset/PixelShaderDumperIW5X64.h"
#include "Game/IW5X64/Techset/TechsetDumperIW5X64.h"
#include "Game/IW5X64/Techset/VertexShaderDumperIW5X64.h"
#include "Game/IW5X64/Tracer/TracerDumperIW5X64.h"
#include "Game/IW5X64/Vehicle/VehicleDumperIW5X64.h"
#include "Game/IW5X64/XModel/XModelDumperIW5X64.h"
#include "Leaderboard/LeaderboardJsonDumperIW5X64.h"
#include "LightDef/LightDefDumperIW5X64.h"
#include "Localize/LocalizeDumperIW5X64.h"
#include "Maps/AddonMapEntsDumperIW5X64.h"
#include "Menu/MenuDumperIW5X64.h"
#include "Menu/MenuListDumperIW5X64.h"
#include "PhysPreset/PhysPresetInfoStringDumperIW5X64.h"
#include "RawFile/RawFileDumperIW5X64.h"
#include "Script/ScriptDumperIW5X64.h"
#include "Sound/LoadedSoundDumperIW5X64.h"
#include "Sound/SndCurveDumperIW5X64.h"
#include "StringTable/StringTableDumperIW5X64.h"
#include "Weapon/AttachmentJsonDumperIW5X64.h"
#include "Weapon/WeaponDumperIW5X64.h"

using namespace IW5X64;

void ObjWriter::RegisterAssetDumpers(AssetDumpingContext& context)
{
    RegisterAssetDumper(std::make_unique<phys_preset::InfoStringDumperIW5X64>());
    // REGISTER_DUMPER(AssetDumperPhysCollmap)
    RegisterAssetDumper(std::make_unique<xanim::DumperIW4>());
    RegisterAssetDumper(std::make_unique<xmodel::DumperIW5X64>());
    RegisterAssetDumper(std::make_unique<material::JsonDumperIW5X64>());
    RegisterAssetDumper(std::make_unique<techset::PixelShaderDumperIW5X64>());
    RegisterAssetDumper(std::make_unique<techset::VertexShaderDumperIW5X64>());
    RegisterAssetDumper(std::make_unique<techset::DumperIW5X64>(
#ifdef TECHSET_DEBUG
        true
#else
        false
#endif
        ));
    RegisterAssetDumper(std::make_unique<image::DumperIW5X64>());
    // REGISTER_DUMPER(AssetDumpersnd_alias_list_t)
    RegisterAssetDumper(std::make_unique<sound_curve::DumperIW5X64>());
    RegisterAssetDumper(std::make_unique<sound::LoadedSoundDumperIW5X64>());
    // REGISTER_DUMPER(AssetDumperclipMap_t)
    // REGISTER_DUMPER(AssetDumperComWorld)
    // REGISTER_DUMPER(AssetDumperGlassWorld)
    // REGISTER_DUMPER(AssetDumperPathData)
    // REGISTER_DUMPER(AssetDumperVehicleTrack)
    RegisterAssetDumper(std::make_unique<map_ents::DumperIW5X64>());
    // REGISTER_DUMPER(AssetDumperFxWorld)
    // REGISTER_DUMPER(AssetDumperGfxWorld)
    RegisterAssetDumper(std::make_unique<light_def::DumperIW5X64>());
    RegisterAssetDumper(std::make_unique<font::JsonDumperIW5X64>());
    RegisterAssetDumper(std::make_unique<menu::MenuListDumperIW5X64>());
    RegisterAssetDumper(std::make_unique<menu::MenuDumperIW5X64>());
    RegisterAssetDumper(std::make_unique<localize::DumperIW5X64>());
    RegisterAssetDumper(std::make_unique<attachment::JsonDumperIW5X64>());
    RegisterAssetDumper(std::make_unique<weapon::DumperIW5X64>());
    // REGISTER_DUMPER(AssetDumperFxEffectDef)
    // REGISTER_DUMPER(AssetDumperFxImpactTable)
    // REGISTER_DUMPER(AssetDumperSurfaceFxTable)
    RegisterAssetDumper(std::make_unique<raw_file::DumperIW5X64>());
    RegisterAssetDumper(std::make_unique<script::DumperIW5X64>());
    RegisterAssetDumper(std::make_unique<string_table::DumperIW5X64>());
    RegisterAssetDumper(std::make_unique<leaderboard::JsonDumperIW5X64>());
    // REGISTER_DUMPER(AssetDumperStructuredDataDefSet)
    RegisterAssetDumper(std::make_unique<tracer::DumperIW5X64>());
    RegisterAssetDumper(std::make_unique<vehicle::DumperIW5X64>());
    RegisterAssetDumper(std::make_unique<addon_map_ents::DumperIW5X64>());
}
