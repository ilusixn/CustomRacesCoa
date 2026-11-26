# Mado's Azeroth Remastered engine as CoA64's Vulkan backend (2026-11-25)

Branch `mado-engine`. Madominator gave Chris permission to use his Azeroth Remastered (source and exe) for CoA64.

## Sources

- Mado: `https://github.com/Shotboom12/Mados-Azeroth-Remastered` main (source drop 2026-11-03; the 2026-11-24 BRUME1
  release is binary only). Copied: `Engine/Source/Gx/CGxDeviceVulkan` (wxl port + `hd/`: FSR 3.1 with frame generation,
  DLSS, Cata water and mirror, Vulkan shadows, lamps, native Lumenveil `hd/lumen`, optim), `WoW/Source/WorldClient/HD`,
  `ThirdParty/FidelityFX` (AMD, signed runtime DLLs), `Engine/Source/Gx/GxSeam.*`, `Engine/Source/Model2/HdExtraLamps.*`,
  `Engine/Source/Event/EvtPerf.h`.
- Merge base for the engine and game files Mado touched: Saty's wowdecomp `2962796` (2026-10-15), found in
  `STRHercules/wowdecomp` main. Three-way merge: ours (CoA64) / base / Mado.
- Replaced: Esteria's Vulkan backend (`Vulkan/` tier, GxEffects) and its HD layer, ported 2026-11-15 to 11-21.

## Steps

1. Copy Mado's backend, HD layer and third-party files. Done.
2. Merge the 48 files Mado marked (`// HD`, `GxSeam`, `WOWDECOMP_*`): 19 merged cleanly, 29 with conflicts.
3. CMake: `WOWDECOMP_VULKAN`, `WOWDECOMP_LUMEN`, `WOWDECOMP_FSR` on; `WOWDECOMP_DLSS` off (NVIDIA SDK not in the repo).
4. Port CoA64's own parts onto Mado's engine: Retail model support (vertex rows 512/1024, VulkanShadersRetail,
   retail shader set), the unit outline's edge shader, Living Azeroth's snow cover (old `HdSurfaceCover` over
   GxEffects), the Visuals switch, the shader translator and its manifest folder (Mado: `Vulkan/shaders/translated`).
5. AFK and Living Voices: shader folder, data files, FSR runtime DLLs.

## Open points

- Mado's backend reads `Vulkan/shaders/translated/manifest.txt`; ours was `VulkanShaders/manifest.txt`.
- DLSS needs NVIDIA's SDK (v310.9.16) in `ThirdParty/DLSS`; NVIDIA's license forbids committing it.

## Blocker found 2026-11-25

- Mado's backend draws DX9 shaders only through his own translated set (`Vulkan/shaders/translated`, manifest
  records with `vconst=64|256 pconst=16`, `bones` variants, HD-LAMP-DELTA markers). His translator
  (`tools/bls_tools`, `hd_blobs.py`) is not in the published repository, and our translator writes Esteria's format
  (`vconst=64|512|1024 pconst=20`, `pext`, companions) for Esteria's pipeline layout.
- Retail models (CoA Custom races) need vertex rows beyond 256 (Esteria: 512/1024); Mado's backend knows 64 and 256.
- Without his translator the CoA client's own shaders (CoA Custom, HD pack, retail races) cannot be translated for
  this backend. Asked Chris to ask Mado for it.

## 2026-11-25 evening: Nov 24 (BRUME1) source

Mado sent the BRUME1 source (no translator in it). `mado-engine` now carries it: backend, HD layer, FidelityFX, lamp
table and the 51 game files he changed since Nov 3 (three-way merge ours / Nov 3 / Nov 24). Kept CoA64: ambientShade and
skybox override (DayNight, Lights), overrideDayProgress, LuxVelum water hooks, entity culling, the snow cover. On D3D9
(stock, Lumenveil, LuxVelum) the AR light tables, the real-height sun shadows and the HD materials stay off.

Still to do:
1. Retail rows: Mado's backend knows vconst 64/256; CoA Custom's retail races need 512/1024 (Esteria backend did).
2. Translator: teach Tools/VulkanShaders Mado's manifest and module interface (`wxl/src/vulkan/Manifest.hpp`,
   pipelines layout), so AFK and the launcher translate the CoA client's shaders into `Vulkan/shaders/translated`
   on top of Mado's shipped set (his HD blobs come only with his release ZIP).
3. Unit outline edge pass, Visuals pack 3 = Vulkan, WaystoneHD settings add-on, FSR/DLSS runtime DLLs in the voices ZIP.

## Player ZIP (2026-11-25)

- `Azeroth.Remastered-2026-11-24-BRUME1-English-v1.0.4.zip` is public at Shotboom12/Mados-Azeroth-Remastered, release v1.0.4 (457 MB).
- Translated set: 2219 records in `manifest.txt` (1034 vconst=64, 1187 vconst=256); vertex 442 MB, pixel 588 MB, cata 4 MB.

## Gaps found 2026-11-25

- Grass wind: Mado's `HdGrassWind` has one wind plus parting around 8 units. Esteria's (Living Azeroth) also had per-plant
  wind classes (`GrassWindClassOf`, `DetailDoodadBatchConstants`), `hdGrassWindFollowWorld` (grass follows `LivingWind`)
  and `hdGrassReactUnits`/`UnitScale`/`MountedScale`. Port them into Mado's grass shader; needs our translator (new HLSL md5).
- Register file: wxl reads 256 vertex rows (`gx::kVsConstRegisters`), CGxDevice keeps 1024 for retail races.
- DLSS: Mado ships `DLSS/nvngx_dlss.dll` (upscaling); our build has `WOWDECOMP_DLSS` off for want of the SDK. DLSS frame
  generation would need Streamline; FSR 3.1 frame generation already runs on NVIDIA cards.

## Done 2026-11-25 (evening)

- Retail class: `vconst=1000` in the manifest, a 16272-byte slice (under the guaranteed 16 KiB uniform range), the
  register file at CGxDevice's 1024 rows. The record thread mirrors rows below 256 only; draws of the retail class
  record directly. 64/256-row draws cap their high rows at their class, so a retail palette elsewhere does not push
  them off the record thread.
- `manifest-coa.txt` beside Mado's manifest: the device adds its records (Mado's md5s win).
- Translator: Mado layout on `--merge-into` of his set (see Tools/VulkanShaders/README.md). Checked against his
  modules: same decorations apart from `p[16]`. AFK translates into every set (AFK-Realm, not yet released).
- Open: CoA-only records miss Mado's HD lamp/sun terms (his translator injects them; records keep stock lighting).

## Status 2026-11-25 (night): first test build

Done since the evening:

- Living Azeroth grass on Mado's grass shader, his shader and its FSR/G-buffer variants untouched: plant classes
  (GroundEffectDoodadWind.cdbc) as per-batch c54..c58, the world wind (LivingWind) as per-chunk wave strength, the
  units near the player as the chunk's parting centre. `hdGrassWindFollowWorld`, `hdGrassReactUnits`, `...UnitScale`
  and `...MountedScale` are back for the Living Azeroth options page.
- Missed Mado header changes merged (float day time in `DayNight*.h`, shadow callbacks in `ShadowQuery.h`, horizon index
  in `MapLowDetail.cpp`, D3D device); D3D9 packs keep the 3.3.5 light bands (`g_light*DB`, `InterpolateIntBand`).
- Syntax check of every changed file and the Vulkan HD layer with mingw (MSVC-only noise aside): clean.
- The exe sets `WXL_VK_MIP_BIAS` from `hdFSR`/`hdDLSS`/`hdFSRQuality` as Mado's launcher script did.
- DLSS SDK fetched at configure time; FSR runtime DLLs copied only when present (players get them with Mado's data).
- AFK (not released): Mado's data package from Shotboom's v1.0.4 release when Visuals is 3; translation into
  `manifest-coa.txt`. Voices branch `mado-engine`: GraphicsData.zip with Mado's `forever_data`.

Open:

- Living Azeroth snow under Azeroth Remastered reads the terrain's HD constants; on Mado's terrain its light may differ.
- NVIDIA frame generation (DLSS-G, in the SDK as `nvngx_dlssg`): FSR 3.1 frame generation runs on NVIDIA cards meanwhile.
- CoA-only shaders (retail races) have stock lighting, not Mado's lamp terms.
- The unit outline edge pass of the old backend: no CoA64 code uses it (only the Esteria reference tree), nothing to port.

## CoA HD M2 rows c224..c246 (2026-11-25)

The CoA HD vertex shaders (patch-ZXE-HD, e.g. Diffuse_T1) read shadow matrices at c224..c235 and four extra
lamps at c236..c246 (colours 236..239, positions 240..243, attenuation 244..246). Only LuxVelum's D3D9 proxy
fills the lamp rows; on Mado's wxl backend those rows hold bone palettes (75-bone models reach c255) or other
draws' rows, which tinted models and trees in one camera-dependent colour. In Mado mode the translator now reads
these rows as neutral literals (no extra lamp, no shadow term from them).

2026-11-26: c224..c235 are ShadowCache's shadow matrices, written every frame, so they are read again; only the four
lamps (c236..c246) stay neutral. Neutral texcoord rows had turned elf eye glow into flat squares.
