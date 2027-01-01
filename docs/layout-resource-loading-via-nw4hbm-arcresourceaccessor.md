# Layout resource loading via nw4hbm ArcResourceAccessor

# Layout resource loading via nw4hbm ArcResourceAccessor

The LayOut UI system loads its resources (fonts, textures, pane/animation data) from
ARC archives on disc through the `nw4hbm::lyt::ArcResourceAccessor` class (implemented in
`src/auto/text_800D4F98.cpp`).

## Attach

[arcResourceAccessorAttach](../src/auto/text_800D4F98.cpp "[[arcResourceAccessorAttach]]") (`ArcResourceAccessor::Attach`) asserts the accessor is not
already attached and that both pointers are non-NULL, then `ARCInitHandle`s the archive into
the accessor's handle field (+0x04), records the archive start in mArcBuf (+0x20) and copies
the resource root directory into mResRootDir (+0x30, max 127 chars). It returns false only if
`ARCInitHandle` failed. [\_\_ct\_\_Q36nw4hbm3lyt19ArcResourceAccessorFv](../src/auto/text_800D4F98.cpp "[[__ct__Q36nw4hbm3lyt19ArcResourceAccessorFv]]") installs the vtable and
initializes the empty FontRefLink list whose sentinel node sits at +0x28.

## File resolution

[getArcFileAddress](../src/auto/text_800D4F98.cpp "[[getArcFileAddress]]") resolves one file: it changes to the root directory, optionally descends
into a subdirectory named by a four-character code packed into a `u32`, and looks the file up.
With no subdirectory it calls [findArcFileByName](../src/auto/text_800D4F98.cpp "[[findArcFileByName]]"), which recursively searches the whole
archive tree case-insensitively (`ARCOpenDir`/`ARCReadDir`/`ARCChangeDir` with `sArcCurrentDir`
`"."` and `sArcParentDir` `".."`) and returns the first matching entry number or -1. With a
subdirectory it uses `ARCConvertPathToEntrynum`. Once an entry number is found, the file is
`ARCFastOpen`ed and its in-memory address returned via `ARCGetStartAddrInMem` (length written
through `outSize`). Every ARC call failure panics through `Panic__Q26nw4hbm2dbFPCciPCce` with
`sArcResourceAccessorFile` (`"lyt_arcResourceAccessor.cpp"`) and `sArcResourceAssertMsg`.

[getArcFileAddressViaArchive](../src/auto/text_800D4F98.cpp "[[getArcFileAddressViaArchive]]") is the vtable-side helper: it passes the accessor's stored
handle (+4) and root directory (+0x30) to `getArcFileAddress`.
[searchArchivesForFile](../src/auto/text_800D4F98.cpp "[[searchArchivesForFile]]") does the same over a `MultiArcResourceAccessor`, walking its list of
archives (handle at +8, root path at +0x24 per entry) and returning the first non-zero result.

## Fonts and links

[GetFont\_\_Q36nw4hbm3lyt19ArcResourceAccessorFPc](../src/auto/text_800D4F98.cpp "[[GetFont__Q36nw4hbm3lyt19ArcResourceAccessorFPc]]") walks the FontRefLinkList (sentinel at +0x28)
and returns the `mpFont` (+0x88) of the link whose `mFontName` (+0x08) matches, or 0.
[searchAnimationLinkList](../src/auto/text_800D4F98.cpp "[[searchAnimationLinkList]]") searches a circular animation-link list for a link whose
AnimTransform (+8) equals a given transform.

## ARC library stubs

The game's own ARC library (not the SDK's) is used here; e.g. the `arcCloseDir` stub always
returns TRUE, so callers still assert it. `sArcCurrentDir`/`sArcParentDir` are the `.`/`..`
directory strings in `.sdata`.
