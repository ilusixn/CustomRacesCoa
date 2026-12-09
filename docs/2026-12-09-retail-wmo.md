# Retail WMOs through the Retail source (2026-12-09)

First step of retail housing for Hearth & Home: the client loads retail buildings and room pieces as
`retail\<FileDataID>.wmo`, the same way it already loads retail models (`retail\<id>.m2`).

## What came over

From Esteria's wowdecomp (`STRHercules/wowdecomp`, branch `Esteria`, 601e06ae), unchanged except for comment length:

- `Engine/Source/Retail/RetailWmo.{h,cpp}`: rewrites a retail root and its groups in memory into the 3.3.5 layout
  `CMapObj::Load` and `CMapObjGroup::CreateDataPointers` read by position (port of wotlkconv's `wmo/convert.py` and
  `wmo/group.py`, no group splitting). Includes Esteria's 55ff161 fix: groups whose MOCV is white or near-white on every
  vertex (shader-23 layer weights, e.g. `12hu_human_house02`, the Founder's Point brewery with 1,021 F7F7F7 among
  52,638 FFFFFF vertices) lose it, since 3.3.5 adds MOCV to the lit colour as baked light and the walls turned white.
- `Engine/Source/Retail/IffChunks.h`: the IFF chunk helpers RetailWmo uses.
- `CascSource::Read`: `.wmo` roots and groups. A root's GFID names each group's FileDataID, so `<root>_NNN.wmo` resolves
  through the source's dependencies, as skins and animations do for models.
- `PadBlpToPowerOfTwo` for every retail BLP: 3.3.5 draws only power-of-two textures, and some WMO textures and decor
  thumbnails (400 x 400 DXT) are not. Mip 0 is copied into the top-left of the next power-of-two canvas.

## Not yet

- Retail WDT/ADT terrain (`RetailTerrain.cpp`, Esteria ef7cf39), packed CDN originals (`PackedArchives`), the WMO
  GameObject sizing (d4540a7). Only needed for retail housing maps or for selection boxes.
- Using it: a GameObjectDisplayInfo row whose model is `retail\<id>.wmo`, client and server side. Hearth & Home brings
  those with the retail house catalogue.

## Test

Any retail WMO by FileDataID, for example Esteria's room pieces 6431804 (floor), 6431855, 6431794, 6431786, or the
human house exterior. `Logs\RetailAssets.log` names every file that failed to prepare.
