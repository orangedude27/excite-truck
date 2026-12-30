# nw4hbm lyt ARC resource accessors: resolving files inside ARC archives

<!-- topic: Assets and file formats -->
# nw4hbm lyt ARC resource accessors: resolving files inside ARC archives

The game's `nw4hbm::lyt` layout system loads its resources (fonts, textures, models) out of Revolution SDK **ARC archives**. A small accessor layer around the ARC library turns an archive plus a file name into an in-memory address. The whole layer lives in `src/auto/text_800D4F98.cpp` (unit `main/auto/text_800D4F98`) and is duplicated per overlay unit.

## The resolver: getArcFileAddress

[getArcFileAddress](../src/auto/text_800D4F98.cpp "[[getArcFileAddress]]") is the core entry point. It takes an open `ARCHandle`, a root directory path, an optional 4-character sub-directory fourcc, the file name and an optional out-size pointer:

1. `ARCConvertPathToEntrynum` + `ARCChangeDir` move the archive to `dirPath`; if that path doesn't exist everything below is skipped.
2. With no sub-dir fourcc, [findArcFileByName](../src/auto/text_800D4F98.cpp "[[findArcFileByName]]") recursively searches the whole directory tree for the file (see below). With a fourcc, it builds a 5-byte name (`subDirName[0..4] = fourcc bytes + NUL`), converts/changes into it and resolves the file with `ARCConvertPathToEntrynum` alone (no recursion inside the sub-dir).
3. It always returns to the parent with `ARCChangeDir(sArcParentDir)` and panics (via `Panic__Q26nw4hbm2dbFPCciPCce` with `sArcResourceAccessorFile` / `sArcResourceAssertMsg`) if that fails.
4. For a found entry number: `ARCFastOpen` → `ARCGetStartAddrInMem` gives the mapped address, `ARCGetFileLength` optionally writes the size, `ARCCloseFile` releases the info block. It returns 0 when the file wasn't found.

## The recursive search: findArcFileByName

[findArcFileByName](../src/auto/text_800D4F98.cpp "[[findArcFileByName]]") opens the current directory with `ARCOpenDir(handle, sArcCurrentDir, &dir)` and loops `ARCReadDir`. For each entry: a directory is descended into (`ARCChangeDir`), the search recurses, then `ARCChangeDir(sArcParentDir)` returns; a file whose name matches `stricmp` yields its `entryNum`. It returns -1 if nothing matched. `arcCloseDir` (a game stub of SDK `ARCCloseDir` that always reports success) is asserted after the loop. Every failed directory operation panics.

## ArcResourceAccessor: one archive, one accessor object

[\_\_ct\_\_Q36nw4hbm3lyt19ArcResourceAccessorFv](../src/auto/text_800D4F98.cpp "[[__ct__Q36nw4hbm3lyt19ArcResourceAccessorFv]]") constructs the accessor: it installs the derived vtable (`sArcResourceAccessorVtable`), zeroes +0x20/+0x24 and makes the font-reference link list (sentinel at +0x28) point to itself. The attach step ([arcResourceAccessorAttach](../src/auto/text_800D4F98.cpp "[[arcResourceAccessorAttach]]"), `ArcResourceAccessor::Attach`) asserts it is not already attached, requires non-NULL `archiveStart` and `resourceRootDirectory`, calls `ARCInitHandle(archiveStart, &self->handle)` (the inline ARC handle is at accessor +4), stores `archiveStart` at +0x20 and copies up to 0x7F chars of the root directory to +0x30 (NUL at +0xAF).

[getArcFileAddressViaArchive](../src/auto/text_800D4F98.cpp "[[getArcFileAddressViaArchive]]") is the accessor's load thunk: it calls `getArcFileAddress(archive + 4, archive + 0x30, subDirFourCC, fileName, outSize, subDirFourCC)` — stored handle, stored root directory. `GetFont__Q36nw4hbm3lyt19ArcResourceAccessorFPc` then walks the +0x28 font-ref link list, comparing `mFontName` (+0x08) with `strcmp` and returning the `mpFont` (+0x88) of the first match.

## MultiArcResourceAccessor: a chain of archives

[destroyMultiArcResourceAccessor](../src/auto/text_800D4F98.cpp "[[destroyMultiArcResourceAccessor]]") is the scalar deleting destructor: republish the vtable, clear the link list at +4, destroy the embedded link lists at +0x10/+4, run the base delete chain and free via the game heap (`fn_80128668`) when `shouldDelete > 0`.

[searchArchivesForFile](../src/auto/text_800D4F98.cpp "[[searchArchivesForFile]]") walks that list (sentinel at accessor +8; each `ArcResourceAccessor` entry: ARC handle at +8, root path at +0x24) and returns the first non-zero `getArcFileAddress` result, so a file is taken from the first archive in the chain that has it. Its `GetFont__Q36nw4hbm3lyt24MultiArcResourceAccessorFPc` mirrors the single-accessor version with the font list sentinel at +0x14.

## How it fits the game

This is the file-resolution path behind layout (.lyt) resource loading: callers pass a directory path (often a fourcc-encoded sub-directory), a file name and an out-size, and get back a directly-mapped pointer into the ARC archive's memory. The panic strings all come from `lyt_arcResourceAccessor.cpp` in the NW4R/HBM library. For the packed-archive *resource set* library (.res/.toc files, a separate system) see [Resource sets and external TOCs: the resource library of text\_8012A388](resource-sets-and-external-tocs-the-resource-library-of-text.md "[[page:resource-sets-and-external-tocs-the-resource-library-of-text]]").
