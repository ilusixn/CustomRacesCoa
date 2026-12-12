# Housing retail prefetch (2026-12-12)

## Why

Retail housing models are fetched lazily by `CascSource`. A fresh player has none of the 2,727 housing `.m2`
roots or 955 `.wmo` roots in `Data\Retail\Cache`; the stock CoA package cache contains zero of them. Entering a
house or opening the decor catalogue therefore races the CDN, and a missing LOD skin used to turn a whole model
into an error cube.

## What starts it

`CoA64.exe` (shipped as `AFK64.exe`) reads `RetailPrefetch.txt` beside the exe. It contains one
`retail/<FileDataID>.m2` or `retail/<FileDataID>.wmo` per line; `RetailPrefetch.txt` in the repository is generated
from `mod-hearth-and-home/data/sql/db-world/2026_12_09_01_hh_housing_world.sql` (catalogue, room kits, exterior
pieces and fixtures).

On the first start after the list changes (hash in `Data\Retail\RetailPrefetch.done`), `RetailPrefetchRegister`
starts a background thread (`/retailPrefetch` starts it again). For every entry it:

- reads the model or WMO through `CascSource` (decoding it into `Data\Retail\Cache`);
- reads the model's skeleton and every advertised skin, all textures found in the prepared model, and the wanted
  animations (stand/walk/run/jump/fall/swim/fly/rider mount);
- reads every WMO group (`<root>_NNN.wmo`, named by GFID) and the textures/doodads in the prepared root.

Progress goes to `Logs\RetailPrefetch.log`. A run with failures retries after six hours; a clean run waits for a
new list. Delete `Data\Retail\RetailPrefetch.done` to force a run.

## Manual run / dev cache

`CdnAssetDownload` accepts the same list:

```
CdnAssetDownload retail Data\Retail\RetailCasc.ini --list RetailPrefetch.txt
```

The race-ID mode is unchanged. Build the target with
`cmake --build out\build\x64-Release --target CdnAssetDownload`.

## Cache behaviour changes

- `.miss`/`.miss2` markers now expire after ten minutes (was twelve hours) and are only written for definitive
  `ERROR_FILE_NOT_FOUND`/`ERROR_FILE_ENCRYPTED` answers; network failures retry on the next read.
- The newest-build fallback also tries files the pinned build cannot open because of encryption.
- A missing LOD skin no longer discards a model whose main skin loaded.
- A failed decoded-cache write keeps the downloaded bytes usable for this session.
- A missing community listfile or key ring no longer disables the whole retail source; FileDataID paths still work.
