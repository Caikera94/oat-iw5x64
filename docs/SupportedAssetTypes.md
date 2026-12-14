# Supported Asset Types

All asset types are supported to be loaded from other fastfiles in memory.
The following section specify which assets are supported to be dumped to disk (using `Unlinker`) and loaded from disk (
using `Linker`):

- ❌ = Currently unsupported
- ✅ = Supported
- ⁉️ = Partial support

## IW3 (Call of Duty 4: Modern Warfare)

| Asset Type           | Dumping Support | Loading Support | Notes                                                                        |
|----------------------|-----------------|-----------------|------------------------------------------------------------------------------|
| PhysPreset           | ✅               | ✅               |                                                                              |
| XAnimParts           | ✅               | ✅               |                                                                              |
| XModel               | ✅               | ✅               | Model data can be exported to `XMODEL_EXPORT/XMODEL_BIN`, `OBJ`, `GLB/GLTF`. |
| Material             | ✅               | ✅               |                                                                              |
| MaterialTechniqueSet | ✅               | ✅               | For shaders: only dumps/loads shader bytecode.                               |
| GfxImage             | ✅               | ✅               |                                                                              |
| snd_alias_list_t     | ❌               | ❌               |                                                                              |
| SndCurve             | ✅               | ✅               |                                                                              |
| LoadedSound          | ✅               | ❌               |                                                                              |
| clipMap_t            | ❌               | ❌               |                                                                              |
| ComWorld             | ❌               | ❌               |                                                                              |
| GameWorldSp          | ❌               | ❌               |                                                                              |
| GameWorldMp          | ❌               | ❌               |                                                                              |
| MapEnts              | ✅               | ❌               |                                                                              |
| GfxWorld             | ❌               | ❌               |                                                                              |
| GfxLightDef          | ✅               | ✅               |                                                                              |
| Font_s               | ✅               | ✅               |                                                                              |
| MenuList             | ❌               | ❌               |                                                                              |
| menuDef_t            | ❌               | ❌               |                                                                              |
| LocalizeEntry        | ✅               | ✅               |                                                                              |
| WeaponDef            | ✅               | ✅               |                                                                              |
| FxEffectDef          | ❌               | ❌               |                                                                              |
| FxImpactTable        | ❌               | ❌               |                                                                              |
| RawFile              | ✅               | ✅               |                                                                              |
| StringTable          | ✅               | ✅               |                                                                              |

## IW4 (Call of Duty: Modern Warfare 2)

| Asset Type                | Dumping Support | Loading Support | Notes                                                                        |
|---------------------------|-----------------|-----------------|------------------------------------------------------------------------------|
| PhysPreset                | ✅               | ✅               |                                                                              |
| PhysCollmap               | ✅               | ❌               |                                                                              |
| XAnimParts                | ✅               | ✅               |                                                                              |
| XModel                    | ✅               | ✅               | Model data can be exported to `XMODEL_EXPORT/XMODEL_BIN`, `OBJ`, `GLB/GLTF`. |
| Material                  | ✅               | ✅               |                                                                              |
| MaterialPixelShader       | ✅               | ✅               | Only dumps/loads shader bytecode.                                            |
| MaterialVertexShader      | ✅               | ✅               | Only dumps/loads shader bytecode.                                            |
| MaterialVertexDeclaration | ✅               | ✅               | Dumped as JSON. No source format exists for it.                              |
| MaterialTechniqueSet      | ✅               | ✅               |                                                                              |
| GfxImage                  | ✅               | ✅               | Includes the wavelet formats.                                                |
| snd_alias_list_t          | ✅               | ❌               | Dumped as CSV. Some `flags` bits are still unidentified.                     |
| SndCurve                  | ✅               | ✅               |                                                                              |
| LoadedSound               | ✅               | ❌               |                                                                              |
| clipMap_t                 | ✅               | ❌               | JSON. Compiled map output: a `.map` compiles into it and cannot be recovered.|
| ComWorld                  | ✅               | ❌               | JSON, as above.                                                              |
| GameWorldSp               | ✅               | ❌               | JSON, as above.                                                              |
| GameWorldMp               | ✅               | ❌               | JSON, as above.                                                              |
| MapEnts                   | ⁉️              | ❌               | Entity string can be exported. Binary data currently not.                    |
| FxWorld                   | ✅               | ❌               | JSON, as above.                                                              |
| GfxWorld                  | ✅               | ❌               | JSON, as above.                                                              |
| GfxLightDef               | ✅               | ✅               |                                                                              |
| Font_s                    | ✅               | ✅               |                                                                              |
| MenuList                  | ✅               | ✅               | The output is decompiled. The result will not be the same as the input.      |
| menuDef_t                 | ✅               | ✅               | See menulist.                                                                |
| LocalizeEntry             | ✅               | ✅               |                                                                              |
| WeaponCompleteDef         | ✅               | ✅               |                                                                              |
| FxEffectDef               | ✅               | ❌               | Dumped as `.efx`.                                                            |
| FxImpactTable             | ✅               | ❌               | JSON. No source format exists for it.                                        |
| RawFile                   | ✅               | ✅               |                                                                              |
| StringTable               | ✅               | ✅               |                                                                              |
| LeaderboardDef            | ✅               | ✅               |                                                                              |
| StructuredDataDefSet      | ✅               | ✅               | The format is custom due to lacking information about original format.       |
| TracerDef                 | ✅               | ✅               |                                                                              |
| VehicleDef                | ✅               | ✅               |                                                                              |
| AddonMapEnts              | ⁉️              | ❌               | MapEnts String can be exported. Binary data currently not.                   |

## IW4MS (Call of Duty: Modern Warfare 2 - Microsoft x64 release)

The retail Microsoft Store / GDK x64 release. Same content as IW4,
different fastfile format. Needs an x64 build. Its header is byte for byte
identical to IW4's; unsigned zones (the Steam x64 update ships them) are told
apart from the first inflated bytes (see `Loading/ZoneWordSizeDetection.h`),
signed ones still have to be named explicitly with `--game IW4MS`. All 96 zones
of the Steam x64 release load with every block size matching.

Because it is the same game as IW4, a zone can be written back out as the
other one instead of being dumped: `--convert-to IW4MS` on an IW4 zone and
`--convert-to IW4` on an IW4MS zone. Both need an x64 build.

Every type retail data actually contains is dumped. The nine that never occur are omitted
from this table.

| Asset Type                | Dumping Support | Loading Support | Notes                                                                          |
|---------------------------|-----------------|-----------------|--------------------------------------------------------------------------------|
| PhysPreset                | ✅               | ✅               |                                                                                |
| PhysCollmap               | ✅               | ✅               | Shape as a `.map`, collision brushes as json beside it.                        |
| XAnimParts                | ✅               | ✅               |                                                                                |
| XModel                    | ✅               | ✅               | Model data can be exported to `XMODEL_EXPORT/XMODEL_BIN`, `OBJ`, `GLB/GLTF`.   |
| Material                  | ✅               | ✅               |                                                                                |
| MaterialPixelShader       | ✅               | ✅               | Only dumps/loads shader bytecode.                                              |
| MaterialVertexShader      | ✅               | ✅               | Only dumps/loads shader bytecode.                                              |
| MaterialVertexDeclaration | ✅               | ✅               | Dumped as JSON. No source format exists for it.                                |
| MaterialTechniqueSet      | ✅               | ✅               |                                                                                |
| GfxImage                  | ✅               | ✅               | Includes the wavelet formats, which no other target decodes yet.               |
| snd_alias_list_t          | ✅               | ✅               | CSV. Columns were added for what the game columns have no room for.            |
| SndCurve                  | ✅               | ✅               |                                                                                |
| LoadedSound               | ✅               | ✅               |                                                                                |
| clipMap_t                 | ✅               | ✅               | JSON. Compiled map output: a `.map` compiles into it and cannot be recovered. |
| ComWorld                  | ✅               | ✅               | JSON, as above.                                                                |
| GameWorldSp               | ✅               | ✅               | JSON, as above.                                                                |
| GameWorldMp               | ✅               | ✅               | JSON, as above.                                                                |
| MapEnts                   | ✅               | ✅               | Entity string as `.ents`, trigger volumes and stages as json beside it.        |
| FxWorld                   | ✅               | ✅               | JSON, as above.                                                                |
| GfxWorld                  | ✅               | ✅               | JSON, as above.                                                                |
| GfxLightDef               | ✅               | ✅               |                                                                                |
| Font_s                    | ✅               | ✅               |                                                                                |
| MenuList                  | ✅               | ✅               | The output is decompiled. The result will not be the same as the input.        |
| menuDef_t                 | ✅               | ✅               | See menulist.                                                                  |
| LocalizeEntry             | ✅               | ✅               |                                                                                |
| WeaponCompleteDef         | ✅               | ✅               |                                                                                |
| FxEffectDef               | ✅               | ✅               | `.efx`. Derived fields are recomputed on load, as the format does not hold them.|
| FxImpactTable             | ✅               | ✅               | JSON. No source format exists for it.                                          |
| RawFile                   | ✅               | ✅               |                                                                                |
| StringTable               | ✅               | ✅               |                                                                                |
| LeaderboardDef            | ✅               | ✅               |                                                                                |
| StructuredDataDefSet      | ✅               | ✅               | The format is custom due to lacking information about original format.         |
| TracerDef                 | ✅               | ✅               |                                                                                |
| VehicleDef                | ✅               | ✅               |                                                                                |
| AddonMapEnts              | ✅               | ✅               | Entity string, trigger volumes as json beside it.                              |

## IW5 (Call of Duty: Modern Warfare 3)

| Asset Type                | Dumping Support | Loading Support | Notes                                                                                                         |
|---------------------------|-----------------|-----------------|---------------------------------------------------------------------------------------------------------------|
| PhysPreset                | ✅               | ✅               |                                                                                                               |
| PhysCollmap               | ❌               | ❌               |                                                                                                               |
| XAnimParts                | ✅               | ✅               |                                                                                                               |
| XModelSurfs               | ❌               | ❌               |                                                                                                               |
| XModel                    | ✅               | ✅               | Model data can be exported to `XMODEL_EXPORT/XMODEL_BIN`, `OBJ`, `GLB/GLTF`.                                  |
| Material                  | ✅               | ✅               |                                                                                                               |
| MaterialPixelShader       | ❌               | ❌               |                                                                                                               |
| MaterialVertexShader      | ❌               | ❌               |                                                                                                               |
| MaterialVertexDeclaration | ❌               | ❌               |                                                                                                               |
| MaterialTechniqueSet      | ❌               | ❌               |                                                                                                               |
| GfxImage                  | ✅               | ✅               | A few special image encodings are not yet supported.                                                          |
| snd_alias_list_t          | ❌               | ❌               |                                                                                                               |
| SndCurve                  | ✅               | ✅               |                                                                                                               |
| LoadedSound               | ✅               | ❌               |                                                                                                               |
| clipMap_t                 | ❌               | ❌               |                                                                                                               |
| ComWorld                  | ❌               | ❌               |                                                                                                               |
| GlassWorld                | ❌               | ❌               |                                                                                                               |
| PathData                  | ❌               | ❌               |                                                                                                               |
| VehicleTrack              | ❌               | ❌               |                                                                                                               |
| MapEnts                   | ⁉️              | ❌               | Entity string can be exported. Binary data currently not.                                                     |
| FxWorld                   | ❌               | ❌               |                                                                                                               |
| GfxWorld                  | ❌               | ❌               |                                                                                                               |
| GfxLightDef               | ✅               | ✅               |                                                                                                               |
| Font_s                    | ✅               | ✅               |                                                                                                               |
| MenuList                  | ✅               | ✅               | The output is decompiled. The result will not be the same as the input.                                       |
| menuDef_t                 | ✅               | ✅               | See menulist.                                                                                                 |
| LocalizeEntry             | ✅               | ✅               |                                                                                                               |
| WeaponAttachment          | ✅               | ✅               |                                                                                                               |
| WeaponCompleteDef         | ✅               | ✅               |                                                                                                               |
| FxEffectDef               | ❌               | ❌               |                                                                                                               |
| FxImpactTable             | ❌               | ❌               |                                                                                                               |
| SurfaceFxTable            | ❌               | ❌               |                                                                                                               |
| RawFile                   | ✅               | ✅               |                                                                                                               |
| ScriptFile                | ⁉️              | ⁉️              | Can only be dumped/loaded as binary. Editing is possible with [GSC-Tool](https://github.com/xensik/gsc-tool). |
| StringTable               | ✅               | ✅               |                                                                                                               |
| LeaderboardDef            | ✅               | ✅               |                                                                                                               |
| StructuredDataDefSet      | ❌               | ❌               |                                                                                                               |
| TracerDef                 | ✅               | ✅               |                                                                                                               |
| VehicleDef                | ✅               | ✅               |                                                                                                               |
| AddonMapEnts              | ⁉️              | ❌               | MapEnts String can be exported. Binary data currently not.                                                    |

## IW5X64 (Call of Duty: Modern Warfare 3 - Steam x64 release)

The x64 build of MW3 shipped by the Steam update (`iw5sp.exe`/`iw5mp.exe` are x64). Same content as IW5,
different fastfile layout: serialized pointers are 8 bytes and structures follow the x64 ABI. Needs an x64 build.

The header is byte for byte identical to IW5's, so the game is told apart from the first inflated bytes of the
XAssetList (see `ZoneWordSizeDetectionIW5X64.h`) and needs no `--game` option. Asset support is the same as IW5.

Layout differences from a plain x64 recompile of the IW5 structures, all verified against retail
`code_post_gfx.ff` and `common.ff` (both load with every block size matching exactly):

- `Material` has no `subMaterials` member (0x80 byte body).
- `XModel::invHighMipRadius` is 4 bytes inline, not a pointer (0x1A0 byte body).
- `MssSound` is the XAudio2 `WAVEFORMATEX` shape also used by IW4MS.
- `MSSSpeakerLevels` holds a byte count and a pointer to level triples like IW4MS, but packed to 4 (12 bytes).
- `clipMap_t` ends with 44 bytes of padding instead of 20 (0x200 byte body).
- `FxGlassPieceDynamics` is 48 bytes (runtime block), as in IW4MS.
- `water_t` is the IW4MS shape: three float arrays of M * N (H0Part0, H0Part1, wTerm), 0x60 byte body.

Signed zones (the multiplayer ones) are detected too. All 282 retail zones load with every block size matching.

## T4 (Call of Duty: World at War)

| Asset Type           | Dumping Support | Loading Support | Notes                                                                        |
|----------------------|-----------------|-----------------|------------------------------------------------------------------------------|
| PhysPreset           | ✅               | ✅               |                                                                              |
| PhysConstraints      | ✅               | ❌               |                                                                              |
| DestructibleDef      | ❌               | ❌               |                                                                              |
| XAnimParts           | ✅               | ✅               |                                                                              |
| XModel               | ✅               | ❌               | Model data can be exported to `XMODEL_EXPORT/XMODEL_BIN`, `OBJ`, `GLB/GLTF`. |
| Material             | ✅               | ✅               |                                                                              |
| MaterialTechniqueSet | ❌               | ❌               |                                                                              |
| GfxImage             | ✅               | ✅               | A few special image encodings are not yet supported.                         |
| snd_alias_list_t     | ❌               | ❌               |                                                                              |
| SndDriverGlobals     | ❌               | ❌               |                                                                              |
| LoadedSound          | ✅               | ❌               |                                                                              |
| clipMap_t            | ❌               | ❌               |                                                                              |
| ComWorld             | ❌               | ❌               |                                                                              |
| GameWorldSp          | ❌               | ❌               |                                                                              |
| GameWorldMp          | ❌               | ❌               |                                                                              |
| MapEnts              | ✅               | ✅               |                                                                              |
| GfxWorld             | ❌               | ❌               |                                                                              |
| GfxLightDef          | ❌               | ❌               |                                                                              |
| Font_s               | ✅               | ✅               |                                                                              |
| MenuList             | ❌               | ❌               |                                                                              |
| menuDef_t            | ❌               | ❌               |                                                                              |
| LocalizeEntry        | ✅               | ✅               |                                                                              |
| WeaponDef            | ✅               | ✅               |                                                                              |
| FxEffectDef          | ❌               | ❌               |                                                                              |
| FxImpactTable        | ❌               | ❌               |                                                                              |
| RawFile              | ✅               | ✅               |                                                                              |
| StringTable          | ✅               | ✅               |                                                                              |
| PackIndex            | ❌               | ❌               |                                                                              |

## T5 (Call of Duty: Black Ops)

| Asset Type           | Dumping Support | Loading Support | Notes                                                                        |
|----------------------|-----------------|-----------------|------------------------------------------------------------------------------|
| PhysPreset           | ✅               | ✅               |                                                                              |
| PhysConstraints      | ✅               | ❌               |                                                                              |
| DestructibleDef      | ❌               | ❌               |                                                                              |
| XAnimParts           | ✅               | ✅               |                                                                              |
| XModel               | ✅               | ✅               | Model data can be exported to `XMODEL_EXPORT/XMODEL_BIN`, `OBJ`, `GLB/GLTF`. |
| Material             | ✅               | ✅               |                                                                              |
| MaterialTechniqueSet | ✅               | ❌               | For shaders: only dumps/loads shader bytecode.                               |
| GfxImage             | ✅               | ❌               | A few special image encodings are not yet supported.                         |
| SndBank              | ❌               | ❌               |                                                                              |
| SndPatch             | ❌               | ❌               |                                                                              |
| clipMap_t            | ❌               | ❌               |                                                                              |
| ComWorld             | ❌               | ❌               |                                                                              |
| GameWorldSp          | ❌               | ❌               |                                                                              |
| GameWorldMp          | ❌               | ❌               |                                                                              |
| MapEnts              | ✅               | ❌               |                                                                              |
| GfxWorld             | ❌               | ❌               |                                                                              |
| GfxLightDef          | ✅               | ✅               |                                                                              |
| Font_s               | ✅               | ✅               |                                                                              |
| MenuList             | ❌               | ❌               |                                                                              |
| menuDef_t            | ❌               | ❌               |                                                                              |
| LocalizeEntry        | ✅               | ✅               |                                                                              |
| WeaponVariantDef     | ✅               | ✅               |                                                                              |
| SndDriverGlobals     | ❌               | ❌               |                                                                              |
| FxEffectDef          | ❌               | ❌               |                                                                              |
| FxImpactTable        | ❌               | ❌               |                                                                              |
| RawFile              | ✅               | ✅               |                                                                              |
| StringTable          | ✅               | ✅               |                                                                              |
| PackIndex            | ❌               | ❌               |                                                                              |
| XGlobals             | ❌               | ❌               |                                                                              |
| ddlRoot_t            | ❌               | ❌               |                                                                              |
| Glasses              | ❌               | ❌               |                                                                              |
| EmblemSet            | ❌               | ❌               |                                                                              |

## T6 (Call of Duty: Black Ops II)

| Asset Type             | Dumping Support | Loading Support | Notes                                                                                                                                                          |
|------------------------|-----------------|-----------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------|
| PhysPreset             | ✅               | ✅               |                                                                                                                                                                |
| PhysConstraints        | ✅               | ✅               |                                                                                                                                                                |
| DestructibleDef        | ❌               | ❌               |                                                                                                                                                                |
| XAnimParts             | ✅               | ✅               |                                                                                                                                                                |
| XModel                 | ✅               | ✅               | Model data can be exported to `XMODEL_EXPORT/XMODEL_BIN`, `OBJ`, `GLB/GLTF`.                                                                                   |
| Material               | ✅               | ✅               | Dumping/Loading is currently possible for materials in their compiled form. There is currently no material pipeline.                                           |
| MaterialTechniqueSet   | ✅               | ✅               | For shaders: only dumps/loads shader bytecode.                                                                                                                 |
| GfxImage               | ✅               | ✅               | A few special image encodings are not yet supported.                                                                                                           |
| SndBank                | ✅               | ✅               | The current implementation is subject to change.                                                                                                               |
| SndPatch               | ❌               | ❌               |                                                                                                                                                                |
| clipMap_t              | ❌               | ❌               |                                                                                                                                                                |
| ComWorld               | ❌               | ❌               |                                                                                                                                                                |
| GameWorldSp            | ❌               | ❌               |                                                                                                                                                                |
| GameWorldMp            | ❌               | ❌               |                                                                                                                                                                |
| MapEnts                | ⁉️              | ❌               | Entity string can be exported. Binary data currently not.                                                                                                      |
| GfxWorld               | ❌               | ❌               |                                                                                                                                                                |
| GfxLightDef            | ✅               | ✅               |                                                                                                                                                                |
| Font_s                 | ✅               | ✅               |                                                                                                                                                                |
| FontIcon               | ✅               | ✅               |                                                                                                                                                                |
| MenuList               | ❌               | ❌               |                                                                                                                                                                |
| menuDef_t              | ❌               | ❌               |                                                                                                                                                                |
| LocalizeEntry          | ✅               | ✅               |                                                                                                                                                                |
| WeaponVariantDef       | ✅               | ✅               |                                                                                                                                                                |
| WeaponAttachment       | ✅               | ✅               |                                                                                                                                                                |
| WeaponAttachmentUnique | ✅               | ✅               |                                                                                                                                                                |
| WeaponCamo             | ✅               | ✅               |                                                                                                                                                                |
| SndDriverGlobals       | ✅               | ❌               |                                                                                                                                                                |
| FxEffectDef            | ❌               | ❌               |                                                                                                                                                                |
| FxImpactTable          | ❌               | ❌               |                                                                                                                                                                |
| RawFile                | ✅               | ✅               |                                                                                                                                                                |
| StringTable            | ✅               | ✅               |                                                                                                                                                                |
| LeaderboardDef         | ✅               | ✅               |                                                                                                                                                                |
| XGlobals               | ❌               | ❌               |                                                                                                                                                                |
| ddlRoot_t              | ❌               | ❌               |                                                                                                                                                                |
| Glasses                | ❌               | ❌               |                                                                                                                                                                |
| EmblemSet              | ❌               | ❌               |                                                                                                                                                                |
| ScriptParseTree        | ⁉️              | ⁉️              | Can only be dumped/loaded as binary. Editing is possible with [GSC-Tool](https://github.com/xensik/gsc-tool). Plutonium supports loading source files however. |
| KeyValuePairs          | ✅               | ✅               | Is dumped/loaded as part of the `.zone` file.                                                                                                                  |
| VehicleDef             | ✅               | ✅               |                                                                                                                                                                |
| MemoryBlock            | ❌               | ❌               |                                                                                                                                                                |
| AddonMapEnts           | ⁉️              | ❌               | MapEnts String can be exported. Binary data currently not.                                                                                                     |
| TracerDef              | ✅               | ✅               |                                                                                                                                                                |
| SkinnedVertsDef        | ❌               | ❌               |                                                                                                                                                                |
| Qdb                    | ⁉️              | ⁉️              | Dumping/Loading is implemented as rawfiles. Their use is currently unknown.                                                                                    |
| Slug                   | ⁉️              | ⁉️              | Dumping/Loading is implemented as rawfiles. Their use is currently unknown.                                                                                    |
| FootstepTableDef       | ❌               | ❌               |                                                                                                                                                                |
| FootstepFXTableDef     | ❌               | ❌               |                                                                                                                                                                |
| ZBarrierDef            | ✅               | ✅               |                                                                                                                                                                |
