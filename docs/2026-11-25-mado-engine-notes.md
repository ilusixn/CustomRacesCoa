# Mado engine: long comments (2026-11-25)

Mado's comments in merged CoA files, kept here at full length; the code keeps a two-line form.

## Engine/Source/ConsoleBase/ConsoleVar.cpp

```
// HD (OPT2, 2026-11-04): a value too long for the 260-byte line lost its closing quote and newline,
// so the next setting of Config.wtf was glued to it and lost at the next load (seen with long HD
// status texts such as hdCataRenderPerfInfo / hdSunInfo). The value is clipped instead; short values
// are written exactly as before.
```

## Engine/Source/Gx/CGxDevice/CGxDevice.cpp

```
// HD: with a file named hd_dump_shaders next to the exe, every shader the client loads is appended to
// hd_shader_dump.bin ("HDSH", name length, file name, permutation, code size, D3D bytecode) so the HD passes can
// be written against the original shaders. Local study only, never shared.
```

## Engine/Source/Model2/CM2SceneRender.cpp

```
// VERIFY: aeedaf63 manual
// OFFSET: 0x008203B0
// Claude PERF2: the model's own extent for the Vulkan device's shadow culling (wxl draw/Reader.cpp reads it into the
// draw's Cmd, vulkan/pipelines/Record.cpp ModelBound turns it into the draw's exact bounding sphere). -1 / 0: unknown.
```

## Engine/Source/Model2/M2Model.cpp

```
// Claude INST1: a run of several models of one section, drawn by the GPU's instancing (one draw, `now` copies)
// instead of the CPU's copies (CM2Shared::SetVertices: vertex copy i is copy 0 with its bone indices + i *
// boneCount, index copy i points at vertex copy i). Copy i of the module's .inst twin reads the palette
// 3 * boneCount * i rows further: the same registers and the same math as CPU copy i, bit for bit. Only the
// 256-row register file bounds a draw (c31 .. c255), not the 16-bit index pool, so a run takes
// 75 / boneCount models per draw instead of m_maxInstances.
```

## Engine/Source/Model2/M2Model.h

```
// Claude CACHE1d (17 nov 2026): sun shadow draw of the fixed models, independent of the camera.
// The original draw puts a model in light space as world * (-camera) * camera rotation (bone 0), then
// camera rotation inverse * light matrix (c14..c16): the float rounding of that chain follows every camera
// turn, so the same scenery drawn twice with the camera turned in between differs by tiny depth steps and a
// few edge texels. With this state active, a one-bone section (bone 0) of a model that isWorld() accepts is
// drawn with world * (-origin) and the light matrix built around origin (the band centre): the result then
// depends on the scenery, the band centre and the sun only, the same in every pass that draws it.
```

## Engine/Source/ShaderEffect/ShadowCache.cpp

```
// Claude 2026-11-04 lot S3 (hdShadowFarEvery): cascaded mode only. The 640 yd cascade (band 2) is gathered, queried and
// drawn every N frames; between them it keeps its texture, its centre (m_lastPos) and the sun it was drawn with, so
// the matrices PostUpdate builds still match the texture. 1 = every frame, the original path.
```

## Engine/Source/Tempest/CMath.h

```
// INLINED
// HD C1 (Claude 2026-11-04): on x64, lrintf is a CRT call (rint + fegetenv inside), 14 % of the engine
// thread in the 4 Nov profile (CWorldOcclusion). cvtss2si rounds in the current mode exactly as lrintf
// does (checked on every in-range float); NaN and out-of-range values keep the CRT call.
```

## WoW/Source/DB/DBClient/Lights.cpp

```
// VERIFY: ba90e0db manual
// OFFSET: 0x007EB070
// CoA64: the D3D9 packs' path; the time is a float since Mado's smooth day/night (HdDayNightMath).
```

## WoW/Source/Ui/GameUI.cpp

```
// Claude 2026-11-12 lot CF1 : vol en Azeroth selon Cataclysm 15595.
// 15595 (Unit_C.cpp FlyingMountAllowed) : bit 0x2 des mountFlags de la sous-zone puis de la zone, puis licence 90267
// sur les cartes 0 et 1. AreaTable 15595 (SHA256 292F75A7...) : les 926 aires WotLK des cartes 0 et 1 y ont mountFlags 0xF. Une aire est volable sauf si elle
// porte le drapeau WotLK 0x20000000 ou si elle-meme ou un de ses parents est dans hdCataFlightNoFly.
// Le module serveur mod-cata-flight applique exactement la meme regle (meme liste, meme licence).
// hdCataFlight 0 (defaut) = comportement WotLK inchange.
```

## WoW/Source/WorldClient/DayNight.cpp

```
// HD lot LV8 (Claude 2026-11-13): hdFogEndMin = shortest distance (yards) at which the outdoor fog of Eastern Kingdoms
// and Kalimdor (maps 0 and 1) may close. Light.dbc gives each zone its own fog end (Arathi 278-444, Elwynn 444-500,
// Mulgore 1333): a short one is a white wall that follows the camera. Only the end is raised (never past the far clip);
// the zone's fog colour, its start ratio and the bands Lumenveil reads (m_bands) are unchanged. 0 = original 3.3.5.
```

## WoW/Source/WorldClient/DetailDoodad.cpp

```
// HD: hdGrassBuffers. Acquire and fill the persistent buffers of every grass batch about to be drawn BEFORE
// the first grass draw of the frame. The Vulkan device copies a whole dynamic pool (copy on write) when a lock
// overlaps bytes a draw of this frame already bound, and with hundreds of batches it counts the pool as wholly
// drawn: a fill between two draws (a chunk coming into view) then copied the large pool -- the camera stutter.
// Stream buffers are left to Draw, as before.
```

## WoW/Source/WorldClient/LiquidGeomFactories.cpp

```
// HD: the group's liquid buffers are built for one vertex format; hdCataWater draws a map object's water as
// GxVBF_PNCT2, the 3.3.5 procedural water as GxVBF_PT2: on a change, give the blocks back so they are made and
// filled again in the new layout (the same as CChunkGeomFactory::GetBuffers below)
```

## WoW/Source/WorldClient/Map.cpp

```
// Claude 2026-11-04 lot C2: the ages are no longer counted one by one (the whole list, hdGrassKeep frames of grass,
// walked every frame). m_age holds the grass clock of the last draw and the list is in draw order (World.cpp puts a
// drawn instance at its tail), so the walk stops at the first instance not yet due: same frees, same order.
```

## WoW/Source/WorldClient/MapChunkLiquid.cpp

```
// Claude B3: the chunks' water buffers share their pools, up to 64 buffers a page (native/Pools.cpp follows 64 drawn
// ranges of a dynamic pool), so that draws with the same state go out as one (HdCataWater.cpp). A freed place is taken
// again by a buffer of the same sizes; a page goes when its last buffer does.
```

## WoW/Source/WorldClient/MapRenderChunk.cpp

```
// VERIFY: 2d552482 manual
// OFFSET: 0x007BA600
// Claude 2026-11-04 lot C3: hdTerrainPool, terrain pool size x N (1 = native). The native pool holds 2r^2+1 chunks
// (r = far clip in chunks) and keeps a chunk's buffer 2 s after it leaves the view: turning the camera fills it, the
// remaining chunks get stream buffers and rebuild their vertices every frame (measured 4 nov: ~800 a frame, the
// terrain stage doubles in the turning hitches). Same vertices either way: same image.
```

## WoW/Source/WorldClient/ShadowQuery.cpp

```
// ---------------------------------------------------------------------------------------------------------------
// Claude PARQ2 (17 nov 2026): the sun gathers on several cores, same lists to the bit.
// The query writes its gathers down (s_hdReqs) instead of doing them (same arguments, same order). At its end:
//   1. workers: the models are split into 8 groups by their address, so a model always goes to the same worker,
//      which does its requests in the original order. For a "simple" model (no attach parent, no attached child,
//      no billboard bone, loaded) everything its gather writes is in itself (AnimateSM: bone 0, alpha, its own
//      tracks; the CACHE1e decision in its spare words): the worker does the whole original gather of each request
//      (HdPrepareShadowGather then HdCollectShadowBatches, the cache decision with the original statements) into
//      its group's lists. A model's state when its batches are chosen is what it is in the original at that moment:
//      only its own earlier requests wrote it.
//   2. main thread, in the original order: the same for the other models (attachments, billboards, models still
//      loading), whose gathers write into other models or allocate.
//   3. main thread: every request's batches appended to its band list in the original order (same Add, same 0x2000
//      cap), then the original classification (flags and counters) over its range.
// hdShadowGatherThreads 0 = the original gathers inside the query. hdShadowGatherCheck 1 = every 121 queries (all
// the queries of a frame in turn), the whole query is done again the original way and every list and flag is
// compared (Logs\preuve-soleil.txt).
```

## WoW/Source/WorldClient/World.cpp

```
// Claude LV11 2026-11-14 ("Objets lumineux : distance", hdLitObjDist in HdCataViewDistance). A map doodad whose model has
// M2 lights (the lights hdExtraLamps adds included) keeps its light out to LitFadeEnd(): its size level no longer hides
// it, and out of the frame or behind an obstacle it stays animated (its lights live) without being drawn.
// LitFadeEnd() 0 (Normal) = Blizzard: none of this runs.
```

## WoW/Source/WorldClient/WorldScene.cpp

```
// Claude LV11 2026-11-14 ("Objets : distance", hdObjDist): tiny, small and medium objects kept at least this far; the
// fade range stays Blizzard's. Level 3 never ends before level 2 (GetFadeLevelForDistance stays increasing); level 4
// unchanged. Normal (0) changes nothing.
```

## Engine/Source/Gx/CGxDevice/CGxDevice.cpp, before `static int64_t s_nextFrameQpc = 0;`

```
// HD P1 (Claude 2026-11-04): the cap kept to the performance counter. The original sleeps whole milliseconds
// (Sleep, ~1-16 ms granularity) and restarts from the late wake-up, so a capped frame rate wobbles. Here each
// frame waits for its exact slot and the cadence is kept; a frame later than its slot starts the cadence again.
```

## Engine/Source/Model2/CM2SceneRender.cpp, before `g_hdM2DrawReach = !g_hdM2ExactBounds ? -1.0f : HdSectionReach(this->m_curShared ? this->m_curShared-`

```
// Claude INST1-CUBES: the batch's exact extent for the lamp cubes' culling (Record.cpp ExactModelBound), as
// DrawBatch gives it: copy n's vertices use bones n * boneCount .. (n + 1) * boneCount - 1, all at the
// section's reach from their bone. Without it the bound read the stale c31 rows (none at all, every cube).
```

## Engine/Source/Model2/CM2SceneRender.cpp, before `float HdSectionReach(M2Data* data, M2SkinProfile* skin, const M2SkinSection* sec) {`

```
// The farthest of a skin section's vertices from the model's origin, bind pose: |v| over
// data->m_vertices[skin->m_vertices[j]], j in the section's range (what M2Shared::SetVertices uploads). Cached by
// section, checked against the model data, the range and the first vertex (a freed section's address reused by
// another model is measured again). -1 when the range does not fit the arrays.
```

## Engine/Source/Model2/M2Model.cpp, before `auto moving = [this](const M2TrackBase& t) {`

```
// AnimateSM animates the colour alphas and texture weights under these tests. Claude voie B (23 nov 2026): a moving
// track is accepted when the batch choice it feeds (alpha >= 0.55) can never change: the range of every value it can
// take (its keys in every sequence, linear in between, 1 where a sequence has none, the blend of two sequences staying
// in that range) lies wholly on one side of the threshold, with a margin for the float rounding.
```

## Engine/Source/Model2/M2Model.cpp, before `int g_hdGpuFixedReason = 0;   // Claude voie B (diagnostic): which test refused the last model`

```
// Claude voie B (23 nov 2026): see M2Model.h. The same batch choice as HdCollectShadowBatches with the alpha AnimateSM
// would give (m_baseAlpha * m_fadeAlpha = 1, then the colour and texture weight values, which AnimateSM does not change
// when their tracks are not animated), and the same section tests as INST1 (HdShadowInstancing) for every batch taken.
```

## Engine/Source/Model2/M2Model.cpp, before `void CM2Model::HdPrepareShadowGather() {`

```
// Claude PARQ2 (17 nov 2026): GatherModelBatchesShadowMap in two halves, for the parallel sun gathers.
// HdPrepareShadowGather = only what it writes into the models (InitializeLoaded, AnimateSM), behind the same tests, for the
// model and its attached children, in the same order. HdCollectShadowBatches = the same tests and the batch choice, which
// only read, and the same Adds in the same order. Prepare then Collect does what GatherModelBatchesShadowMap does: Collect
// reads what Prepare wrote, and a second Prepare in the same frame writes the same values again (the shadow passes animate
// nothing in between). Prepare runs on the main thread in the original order; Collect may run on a worker.
```

## Engine/Source/Model2/M2Model.cpp, before `int g_hdShadowSortMemo = 1; // hd/lumen/LvClient.cpp`

```
// Claude TRI1 (22 nov 2026): the sun band lists are the same from one frame to the next 95 to 99.7 % of the time
// (MESB1). Optimize's result depends only on its keys (each batch and the four fields read for it: CanCombineBatches
// compares exactly those fields), so when every key is the same as the last time this list was optimized, the
// result is the same too and is copied back instead of sorted again. hdShadowSortMemo 0 = always sorted (original);
// 2 = proof: sorted anyway and compared with the kept result (Logs\preuve-soleil.txt).
```

## Engine/Source/Model2/M2Model.cpp, before `namespace {`

```
// HD (Claude) S5, 5 nov 2026: same order, less memory chasing. SModelBatchLessThan reads model -> optGeo/shared ->
// batches -> skin section for both sides of EVERY comparison (about 2 n log n chases). Here each batch's four sort
// fields are read once, the same std::sort runs over (fields, batch) records with the same comparison on the
// fields, and the batches are written back: std::sort's moves depend only on the comparison results, so the
// batches come out in exactly the same order as before, ties included.
```

## Engine/Source/Model2/M2Model.cpp, before `if (HD::ShadowWorld::g_state.active) {`

```
// Claude CACHE1d: the camera-independent draw (see HD::ShadowWorld in M2Model.h). The models of this run are
// drawn in two groups, each with its own c14..c16: first those drawn origin-relative, then the others exactly
// as below (same bone constants, same light matrix as the original draw).
```

## Engine/Source/Model2/M2Model.h, before `bool HdGpuAnimRecord(const uint16_t* batches, uint32_t count, std::vector<uint32_t>& rec, std::vecto`

```
// Claude B4: this model's bones for the GPU (GpuFixedCull.comp, ANIM): those the batches use and their parents, with
// their keys. `relocs`: the places of `rec` holding an offset into `rec`. `slots`: bone -> its place in the record.
// false: the CPU keeps it (a bone or a track of a kind the GPU does not do exactly).
```

## Engine/Source/Model2/M2Model.h, before `bool HdGpuFixedCpuOk() const;`

```
// Claude voie B: the batches HdCollectShadowBatches takes for this model, when every one of them can be drawn by the
// GPU (one bone, combo 0, shared vertices, nothing AnimateSM would animate, bone 0 = world * view in both Animate
// and AnimateSM). Per batch: its index, textured (blend mode != 0), its texture (textured), its bone influences.
// false: the model stays on the CPU path.
// Claude voie B: every shadow batch this model can ever take is drawable from bone rows the CPU writes (the INST1
// conditions: shared vertices, no optimized geometry, no attachment, 1..75 bones a section). Animated models,
// several bones and billboards included: the CPU still animates them (AnimateSM) and writes their rows.
```

## Engine/Source/ShaderEffect/ShadowCache.cpp, before `bool freshCompared = false;`

```
// Claude CACHE1c: on a failure, draw the static layer again now and compare it with the kept one.
// Same: the kept layer is still right and the error is in the dynamic pass or the composition.
// Different: what the layer holds changed without the key seeing it (the camera, or a caster).
```

## Engine/Source/ShaderEffect/ShadowCache.cpp, before `s_drawingSplitReference = true;`

```
// Claude CACHE1d: the reference draws everything fresh in one pass, in the order of the composition
// (buildings, fixed models, then the mobile casters): two casters at the same depth to the 24-bit depth
// test keep the same winner, so what is compared is the reuse of the layer alone.
```

## WoW/Source/Ui/GameUI.cpp, before `namespace {`

```
// Claude METEO1 (16 nov 2026) : hdWeatherFixe 1 = la meteo affichee est GELEE telle qu'elle est (aucun saut a l'ecran : For Ever
// melange son ciel et sa lumiere selon l'intensite de la meteo, forcer un temps clair faisait sauter tout l'eclairage) ; les
// changements envoyes par le serveur sont gardes de cote. 0 = s'il en est arrive un, il est applique avec sa propre transition.
```

## WoW/Source/WorldClient/DetailDoodad.cpp, before `bool hdPrepared = s_hdGrassBuffers && s_hdGrassBuffers->m_intValue != 0;`

```
// HD: hdGrassBuffers. DetailDoodadPrepareBuffers already handed out and filled the persistent pairs; a
// batch still without one draws from stream buffers, and a persistent pair is never filled here, after
// a draw of this frame (the Vulkan device would copy the whole dynamic pool). Native path otherwise.
```

## WoW/Source/WorldClient/DetailDoodad.cpp, before `if (count && s_hdPacked) {`

```
// HD: hdGrassPack, the pair is placed on ranges of its own size. Pools full: the grass longest off screen gives
// its buffers back first (the update list holds only off-screen grass while the visible grass is being drawn,
// oldest first); nothing left to give -> stream buffers as when no pair is left.
```

## WoW/Source/WorldClient/DetailDoodad.cpp, before `static CVar* s_hdGrassPack;`

```
// HD: hdGrassPack. The pools keep hdGrassBuffers pairs' worth of bytes, but a batch takes only the vertices and
// indices it uses (in units of kHdPackUnit) instead of a whole 4096-item pair, and there are kHdPackObjects
// times more buffer objects; so the same memory keeps several times more grass ready. 0 = native fixed pairs.
```

## WoW/Source/WorldClient/DetailDoodad.cpp, before `static CVar* s_hdGrassBuffers;`

```
// HD: hdGrassBuffers -- number of persistent vertex/index buffer pairs for the grass batches. The 3.3.5 client
// keeps 128; past that each batch gets a stream buffer and refills its vertices every frame (long view distance:
// hundreds of refills a frame). 0 = native 128.
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `CVar* s_hdSkipAhead = nullptr;`

```
// Claude CPU-D (hdShadowSkipAhead): 1 = the skip test's answer (HdSkipBigRock) read on the workers in phase A when its
// caches have it; 0 = asked on the main thread in phase B (before); 2 = 1 with the proof (each answer read ahead
// compared with HdSkipBigRock's at its use; Logs\preuve-soleil.txt); 3 = the proof's control (read ahead with the
// burial limit and the slope rule forgotten: it must count differences).
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `namespace {`

```
// Claude PARQ1 (16 nov 2026): the sun terrain query of a band on several threads, same result. QueryTerrainBand walks
// the band's chunk rectangle row by row; for each chunk that passes the box and frustum tests, each linked doodad not yet
// stamped in this band is stamped, counted, and goes through a series of tests; those that pass them all reach
// HdCasterKind, HdSkipBigRock and the gather. Every test only reads (boxes, band frustums, fade distance, the model's
// billboard count), so they give the same answer at every visit of a doodad.
// Phase A (workers, one row each): every link is tested. A doodad stamped before this query step (s_stamp) is left as the
// original leaves it. A doodad that fails the tests gets its stamp (s_stamp) and is counted once (an atomic exchange
// tells which visit stamped it). A doodad that passes gets the mark W (s_stamp ^ 0x80, never s_stamp) and goes into
// its row's list, at every visit.
// Phase B (this thread): the lists in row order, then column, then link order (the original order); the first time a
// doodad shows (still W) it gets its stamp and goes through HdCasterKind, HdSkipBigRock and the gather, with the
// original statements; a later time (stamp already s_stamp) is skipped, as the original skips it. So the same doodads
// reach the skip tests and the gathers, in the same order, and every visited doodad ends with stamp s_stamp.
// hdShadowQueryThreads = worker threads (0 = the original loop); hdShadowQueryCheck 1 = before phase A, the original
// walk again without any write (its own seen set), and afterwards its ordered list of doodads that reach the skip tests,
// its counters and the final stamps compared to phase B's (Logs\preuve-soleil.txt).
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `if (HD::ShadowCasterFade()) {`

```
// HD: hdShadowCasterFade. The fade distance (25 yd for small doodads, 90 for trees) measured from the band's
// centre, which follows the player in 2..16 yd steps: a bush or a tree near that distance left the shadow map
// and came back at each step, so its shadow blinked at precise places as the player moved (where it fell
// depended on the sun). Band 0 now keeps every caster in its box; band 1 keeps them 40 yd past the fade
// distance, beyond band 0 where its own shadows show.
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `static bool ShadowBeyondFade(const CShadowCacheQueryData& data, int32_t band, const C3Vector& positi`

```
// HD: which doodads a shadow band takes must not depend on the camera. The engine measured the fade distance from
// the camera (s_activeWorldView): a camera a few yards away (collision, zoom, a turn) dropped a third of the trees
// from the shadow maps, and every shadow on screen changed at once (flicker with a still view). With the Vulkan
// shadows (full casters) the distance is taken from the band's own centre, which only moves with the player.
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `const int32_t savedLightEnabled = CShaderEffect::s_lightEnabled;`

```
// Claude CACHE1d: the shadow vertex shader is chosen by SetDefaultShaders from the lighting state the last
// lit draw of the main render left (lit or not, local light count): it changes with what the camera looks at
// and moves the cut of alpha-tested leaves by a texel. While the cache is on the shadow pass picks it from a
// fixed state (unlit, no local light), restored after the pass.
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `const bool groupsInLayer = !s_shadowStaticGroups || s_shadowStaticGroups->m_intValue;`

```
// The generic Clear helper rebinds depth. Keep the dedicated attachment for a static layer,
// including the empty case, so its clear is what gets copied into the composition.
// GPT CACHE1b: WMO groups are drawn in pass 1 only, so the dynamic passes (2, 3) ignore them here.
// hdShadowStaticGroups 0: the groups are drawn in the dynamic pass instead (the layer then holds only M2 batches).
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `namespace {`

```
// HD: hdShadowBillboard. Billboarded M2 parts (the leaf cards of big trees) get their bones turned toward the
// camera in CM2Model::Animate, and the shadow pass reused those bones, so their shadow turned with the camera.
// During the shadow pass only, turn them toward the sun instead (1), or hide them (2, test), then put the
// camera bones back for the normal render. 0 = original.
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `namespace {`

```
// Claude MESB1 (22 nov 2026, mesure seulement, avec hdCataRenderPerf 1): for each sun band, how often its caster
// lists are byte for byte those of the previous band query, and how often its centre and the sun are the same.
// Decides whether keeping a band's lists from one frame to the next can pay. Logs\mesure-bandes.txt every 1000 queries.
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `buffers.m_untextured.m_grows = true;`

```
// Claude BANDE1: the lists grow instead of stopping at 0x2000 batches / 0x800 groups (Darkshire square at
// Extreme: ~10 400 model batches in the far band, the rest dropped, which ones depending on the camera: the
// ground's sun shadow flickered). A grown capacity is kept from frame to frame.
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `uint64_t StaticShadowTextureState(const CGxTex* texture) {`

```
// GPT CACHE1b: the texture a textured shadow batch is drawn with, exactly as RenderBatchShadowMap picks it
// (nullptr = the draw is skipped, for example while the texture is still streaming).
// Claude CACHE1d: what a texture gives the alpha test of a shadow draw besides its pointer: its content
// generation (a streamed texture keeps its pointer) and its sampler flags. The main render sets the wrap mode
// of a texture from the material of each model it draws (CM2SceneRender, MapObj), so a texture the camera
// starts to see can change from clamp to repeat and move the cut of an alpha-tested edge by a texel.
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `cacheable = section.m_boneCount == 1 && section.m_boneComboIndex < combos.m_count`

```
// Claude CACHE1d: bone 0 alone, the sections drawn camera-independent
// (HD::ShadowWorld::WorldSection). A section without bone draws with whatever
// world-view matrix the previous draw left, so it stays with the mobile casters.
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `bool IsStaticShadowCandidate(const CM2Model& model, bool mainAnimated) {`

```
// GPT CACHE1: only consider map doodads and exclude ambiguous animation tracks.
// mainAnimated: the main render already ran the full Animate on this model this frame, so bone 0 may carry a
// bone transform. Otherwise AnimateSM has just written bone 0 = world * view exactly and no check is needed.
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `uint64_t s_worldStamp = 0;`

```
// Claude CACHE1e: a 64-bit frame stamp in two spare words of the model (zeroed by its constructor) instead of a
// hash set: same answer, without the 8k inserts and lookups per frame. It never wraps.
// unused_0016 holds what was decided for the model in the frame of the stamp: bit 0 decided, bit 1 fixed
// (IsStaticShadowCandidate), bit 2 drawn camera-independent. The answer cannot change inside one frame: the
// shadow passes do not animate or move anything.
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `int HdSkipBigRockPeek(const CMapDoodadDef* doodad, CM2Model* model, bool control) {`

```
// Claude CPU-D: HdSkipBigRock's answer read without writing anything, for the query's worker threads (phase A, while
// the main thread only reads too): the same statements on the same values, the caches only looked up. -1 = it is
// not known so (a cache would have to be filled, or the list file is open): the main thread asks HdSkipBigRock.
// HdBigRockRegister has run on the main thread before. `control` (the proof's control): the burial limit and the slope
// rule forgotten (every model that is no plant and has a burial known is removed), which the proof must count.
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `struct HdBuriedEntry { float bottom; float top; float fraction; float slope; };`

```
// Claude 2026-11-12 lot OB1: + slope, the relief under the doodad (height range / footprint width, 5 x 5 points
// over the whole footprint). A part sunk in FLAT ground can never cast a false shadow: a ray from a lit ground point
// toward the sun only goes up and never meets it. Only a doodad set into a slope (rocks in the Tanaris hills) can.
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `CVar* s_hdSunTreeNames = nullptr;`

```
// Claude 2026-11-13 lot LV5-SH1: hdSunTreeNames 1 (default) = a model counts as a tree/vegetation, and is never
// removed by hdSunBigRock/hdSunBuriedRock, if it has billboard bones OR its file name / folder names vegetation
// (tree, pine, palm, bush...) OR it has an alpha-key material (leaf cards) and its name is not a rock/cliff.
// 0 = before LV5-SH1 (billboard bones only: many trees without billboard bones lost their sun shadow).
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `CVar* s_hdSunCasters = nullptr;`

```
// Claude 2026-11-08 lot RM4: hdSunCasters, which kinds of objects go into the sun shadow maps (Vulkan sun shadows only).
//   1 = models on the ground (rocks, props), 2 = buildings/WMO pieces, 4 = models inside a WMO, 8 = units and game
//   objects. Default 15 = all, as before. Any change of hdSunCasters/hdSunBigRock/hdSunBuriedRock redraws every band
//   at once (no need to walk). hdSunBigRockList now lists every band and the WMO pieces and objects too.
```

## WoW/Source/WorldClient/ShadowQuery.cpp, before `namespace {`

```
// Claude 2026-11-08 lot RM1: the terrain itself is never drawn in the sun shadow maps (RenderCallback only draws WMO
// groups and M2 batches). The dark zigzags at the foot of the hills (Tanaris) come from big rock / cliff M2 models set
// into the hills: their parts under the ground still cast in the map, since the ground does not hide them there.
//   hdSunBigRock N     : with the Vulkan sun shadows, an M2 doodad without leaf cards (no billboard bone: not a tree) whose
//                        radius is above N yards casts no sun shadow. 0 = off (exactly as before RM1). Default 15.
//   hdSunBigRockList 1 : once, writes Logs\soleil-gros-modeles.txt (every caster of 4 yd or more: band, radius, leaves,
//                        removed or kept, file name), then goes back to 0.
// Small rocks, trees, buildings (WMO), characters and the grass (detail doodads, not in these maps) are not touched.
// Claude 2026-11-08 lot RM2: the Tanaris hills are terrain with the SAME small rocks (tanarisrock02/03, 5 to 8 yd) sunk into
// them (hdSunBigRockList, 8 nov). Their sunk parts cast the zigzags; their size alone cannot tell them from a rock lying on
// the sand. So, anywhere in the world:
//   hdSunBuriedRock F  : an M2 doodad without leaf cards whose box is buried in the terrain by at least F of its height
//                        (highest ground under 9 points of its footprint) casts no sun shadow. 0 = off. Default .5.
//                        A rock lying on the ground (sunk 10 to 30 %) keeps its shadow. Computed once per doodad.
```

## WoW/Source/WorldClient/World.cpp, before `static bool HdTri2() {`

```
// Claude TRI2 (25 nov 2026): CullChunks' statements, one kind at a time over the whole sort entry instead of one chunk at a
// time (the horizon only moves after the entry, UpdateOcclusion): what each kind reads is asked from memory for all of
// them first, and the frustums are tested 4 planes at once. Same float operations, same chunks, same doodads, same order.
```

## WoW/Source/WorldClient/World.cpp, before `struct HdCullEntry {`

```
// Claude B4 (24 nov 2026): CullDoodadsExterior, same doodads, same order, same statements, from an array kept per chunk
// (void as soon as one is linked or unlinked, m_hdLinkGen, or changes size level, HD::GpuFixed::ListGeneration) instead of the
// linked list: the next doodads are fetched from memory ahead, and the small far ones without a lamp are not in it.
```

## WoW/Source/WorldClient/World.cpp, before `HD::CataMirrorWidenCulling();`

```
// HD: Cata water (Vulkan): the map chunks, their doodads, the map objects and the liquids are added to the sort
// table with this frustum (CMapArea::Update -> AddMapChunk), before Render widens its own: widen it here too, or a
// tree just off the screen is never drawn and its reflection pops out (the plane is last frame's, HdCataMirror.h)
```

## WoW/Source/WorldClient/World.cpp, before `static bool HdKeepLitDoodad(CMapDoodadDef* doodadDef) {`

```
// A lit doodad out of the frame or hidden by an obstacle, whose sphere grown by 15 yd still meets the frame (tested by
// the caller): near enough, it stays animated with the fade Add would give it (its lights reach the screen), not drawn.
// Same path as Blizzard's 10 yd rule. false = too far, left to Blizzard's rule.
```

## WoW/Source/WorldClient/World.cpp, before `glare *= HD::SunGlareDim();`

```
// HD: hdSunGlareDim (default 0): looking at the sun no longer darkens the world. The glare follows an
// occlusion query of the sun; with hdSunPath 1 the sun is low, often behind swaying leaves, and the
// up to 35% darkening of all the light flickered over the whole screen.
```

## Engine/Source/Model2/M2Model.cpp, before `if (ancestor != 0xffff) {`

```
// Collection skeletons prune intermediate body joints and carry their own unused pivots.
// Vertices remain in the body's bind space: copying the body's final skin matrices must
// use its pivots and include the omitted joints, rather than re-evaluate the child rig.
```

## Engine/Source/Model2/M2Model.cpp, before `for (uint32_t i = 0; i < data->m_bones.m_count; i++) {`

```
// CoA: stock 3.3.5 skeletons carry no key bones above the shoulders / spine / head, so the body sliders that rely on
// them fall back to the bone in the same place: root (54), chest (48 = waist or spine), neck (50 = the head's parent),
// hips (51 = the spine's parent).
// The key-bone lookup of a 3.3.5 skeleton stops around id 26, but the bones themselves carry their key id: look there first.
```

## Engine/Source/Model2/M2Model.cpp, before `*variation = 0;`

```
// CoA: AscItemCollections.cpp:sub_102ccf50 (orig hook 0x826E60) -- after it the DLL remembers the sequence index the
// human male model picks (DAT_10be35e4); the override flag that would replay it (DAT_10be35e3) is never set, so
// nothing observable happens and nothing is done here.
```

## Engine/Source/Model2/M2Model.h, before `extern void (*g_m2CrashRecordHook)(uint32_t origHook, const char* name);`

```
// CoA: AscCrashContext.cpp (installer FUN_1019dc80) -- the crash report's M2 recorders: called with the hooked
// function's address (0x821C77 for CM2Scene::Animate's IsDrawable call, 0x81F8F0 for CM2Scene::CreateModel) and the
// model's file name ("" without shared data).
```

## WoW/Source/Client_CVar.cpp, before `SStrToInt(value);`

```
// WoWFix335 windowed-mode-gamma-fix: desktopGamma ignored, original applies the desktop ramp when set
// CoA: AscAttachLate.cpp (Extensions.dll patch 0x401A94) -- the DLL's je became jmp: the desktop ramp is never applied; nothing to change.
// CoA: AscAttachLate.cpp (Extensions.dll patch 0x401A94) -- the DLL's je became jmp: the desktop ramp is never applied; nothing to change.
// CoA: AscInitHooks.cpp:Detour401A80 (orig hook 0x401A80) -- the DLL passes "0" as the value; the value only feeds
// the SStrToInt below, whose result nothing uses: nothing to change (Ruling).
```

## WoW/Source/DB/DBClient/DBClient.h, before `};`

```
// Unused 0.5.3 definitions; current assignments are unverified.
// SLOOKUP_UNUSED = 0,
// SLOOKUP_DEFAULTCURSOR = 1,
// SLOOKUP_INVENTORYICONBUTTONGEOMETRY = 2,
// SLOOKUP_QUESTGIVERINDICATORTEXTURE = 4,
// SLOOKUP_QUESTGIVERINDICATORMODEL = 5,
// SLOOKUP_QUESTGIVERINDICATORMODELFUTURE = 6,
// SLOOKUP_TAXINODEINDICATORMODEL = 7,
// SLOOKUP_BINDERINDICATORMODEL = 8,
// SLOOKUP_QUESTGIVERINDICATORMODELCOMPLETION = 9,
// NUM_STRINGLOOKUPS = 10,
```

## WoW/Source/WorldClient/DayNight.cpp, before `const bool densityStores = CoA::Graphics::FogDensityStores();`

```
// CoA: AscGraphics.cpp:FUN_1025ebf0 (Extensions.dll patch 0x7F1777 / 0x7F19F4 / 0x7F1A13 / 0x7F1A1B / 0x7F1A49) -- with
// fogOverride on and a fogDensity other than 1.0 the five density stores below are NOPed, so m_fog.m_density keeps
// the DLL's value (the x87 stack the NOPed fstp leave behind has no x64 counterpart).
```
