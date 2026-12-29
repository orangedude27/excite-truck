# Volume sector cache (VFiPFCACHE)

# Volume sector cache (VFiPFCACHE)

Every mounted volume (one `VFiPFVolume` per drive letter) caches disk sectors in
**pages**. A page covers a run of whole sectors starting at a first sector: its
`buffer` points at the run's first byte, `data` at the byte the caller is working
on (so one page can serve several sectors of its run without re-reading), and
`first`/`sectors` describe the run. Dropping a page clears its run
(`first = 0xFFFFFFFF`).

## Layout

Each volume keeps two LRU lists of pages, anchored in the volume object:

- `volume+0x1630` — the FAT sector pages (`fatPages`)
- `volume+0x1634` — the file-data sector pages (`dataPages`)

Page memory comes from one buffer at `volume+0x1638` (`cacheBuffer`), split
between the two lists by the page counts at `+0x1628`/`+0x162A`;
`VFiPFCACHE_InitCaches` zeroes it and builds both list heads. A page carries
flags (`in use`, `changed`), a dirty byte range (`changedFrom`/`changedTo`),
and an owner id for pages claimed by a file (`pageOwner` at `volume+0x1644`).

## Core operations

- [VFiPFCACHE\_SearchForPage](../src/auto/text_800A52A0.cpp "[[VFiPFCACHE_SearchForPage]]") only looks a sector up in a list and returns the
  covering page (or NULL).
- [VFiPFCACHE\_AcquirePage](../src/auto/text_800A52A0.cpp "[[VFiPFCACHE_AcquirePage]]") finds or reserves the page covering a sector: an
  existing page is moved to the list front; otherwise a page is taken (the one
  named for eviction is written back first via [flushDirtyBlock](../src/auto/text_800A52A0.cpp "[[flushDirtyBlock]]")), configured
  with the run its sector falls in, and handed back, reporting whether it was
  already cached. A list with no page at all gives `VF_ERR_NO_FREE_PAGE` (0x1E).
- [VFiPFCACHE\_DoReadPage](../src/auto/text_800A52A0.cpp "[[VFiPFCACHE_DoReadPage]]") / [VFiPFCACHE\_DoReadPageWithWriteBack](../src/auto/text_800A52A0.cpp "[[VFiPFCACHE_DoReadPageWithWriteBack]]") acquire the
  page for a sector on one of the two lists and read the sector in when it is
  not cached yet.
- [VFiPFCACHE\_DoReadNumSector](../src/auto/text_800A52A0.cpp "[[VFiPFCACHE_DoReadNumSector]]") reads a run of whole sectors: the underlying
  `volReadSectors` does the disk read, then every cached page overlapping the
  range is copied over the result.
- [VFiPFCACHE\_WriteSector](../src/auto/text_800A52A0.cpp "[[VFiPFCACHE_WriteSector]]") writes one sector through the cache: if cached, the
  bytes go into the page, the page is marked dirty and its changed range widened.
- [flushDirtyBlock](../src/auto/text_800A52A0.cpp "[[flushDirtyBlock]]") writes a dirty page back to disk (only the changed range,
  or the whole run when nothing is marked) and clears the dirty flags; a short
  transfer is error 0x11.
- [VFiPFCACHE\_FreeFATPage](../src/auto/text_800A52A0.cpp "[[VFiPFCACHE_FreeFATPage]]") (0x800A8D80) clears a page and unlinks or relinks it
  in the FAT list at `+0x1630`; the SDK's `VFiPFCACHE_FreeDataPage` (0x800A8E10,
  kept under the dtk name `VFiPFCACHE_FreeFATPage_800A8E10` because the SDK name
  was free only for the FAT one) is the same body working on the data list at
  `+0x1634` — the two differ only in that list offset.
- [VFiPFCACHE\_FlushAllCaches](../src/auto/text_800A52A0.cpp "[[VFiPFCACHE_FlushAllCaches]]") / [VFiPFCACHE\_FreeAllCaches](../src/auto/text_800A52A0.cpp "[[VFiPFCACHE_FreeAllCaches]]") flush and release
  a volume's whole cache.

## File-level readers/writers

`readVolumeData` and `VFiPFCACHE_WriteData` (in `src/auto/text_800A485C.cpp`)
are the byte-range entry points used by the file system: they pick the data-page
list, acquire/claim the covering page and copy bytes through it.

## Cluster lifecycle

Before a FAT cluster freed by the file system is handed to a new file,
[zeroFatClusterData](../src/auto/text_800AC4AC.cpp "[[zeroFatClusterData]]") claims a data cache page and, for each sector of the
cluster, reads it through the page, memsets the page to zero and writes it back
— wiping stale file data off disk. Cluster sectors are addressed as
`VF_VOL_DATA_START(volume) + ((cluster - 2) << VF_VOL_CLUSTER_SHIFT(volume))`.

## Task entry cache

[getTaskCachedEntry](../src/auto/text_800B4BD8.cpp "[[getTaskCachedEntry]]") is a small side cache of 0x240-byte per-task directory
entries: under the manager lock it matches the calling task's key against the
volume's four cache slots (`volume+0x1654`), labels a free slot with the task's
key when the manager's per-task key table knows the task, and otherwise copies
slot 0's block. It returns `VF_ERR_NOT_MOUNTED` (9) when the volume is not
mounted.
