# Retail CDN reads by HTTP range (2026-12-09)

## Problem

With `mode=online`, CascLib (38a3466) serves a file that is not on disk by downloading the
whole CDN archive that contains it (about 256 MB) into memory, then reading the file out of it.
Retail housing needs hundreds of small models, textures and WMO groups spread over many archives,
so the client sat on "Retail: acquiring missing data" for minutes, and archive downloads that broke
midway left the files missing (CascLib error 2, checkered error cubes, white retail races).

Measured on Chris's PC with a standalone CascLib probe: 8 to 32 s per housing model, one 256 MB
archive written per miss, some misses failing outright after 12 to 17 s.

## Change

`cmake/casclib-range.patch` is applied to the fetched CascLib source at configure time
(`cmake/RetailAssets.cmake`, idempotent):

- `FileStream`: an HTTP stream can carry a byte range; the request then sends `Range: bytes=a-b`.
- `Mime`: HTTP 206 is accepted next to 200.
- `FetchCascFile`: when the archive holding a file is not on disk yet, the file's own bytes are
  fetched by range into `data/xx/yy/<EKey>.range` and handed to the caller as a loose file.
  Archives already on disk are still used as before; a failed range request falls back to the
  old whole-archive download.

With the patch the same probe fetched a 16 KB housing model in one request (2.6 s including
connecting) instead of a 256 MB archive.

`CascSource::Fetch` also retries a failed read once after dropping CascLib's cached CDN
connections, and `CMapObj::ReadGroup` leaves a WMO group that could not be opened empty for 15 s
instead of dereferencing a null file (crash at `SFileGetFileSize` from `ReadGroup`).
