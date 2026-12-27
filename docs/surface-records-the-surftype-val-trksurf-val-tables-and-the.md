# Surface records: the surftype.val / trksurf.val tables and the 8-entry physics table

# Surface records: the surftype.val / trksurf.val tables and the 8-entry physics table

The track surface (grip, slip, drag, sounds) is data-driven from two
value files. [initSurfaceRecTable](../src/auto/text_801D02B0_.c "[[initSurfaceRecTable]]") builds a static 8-entry table
`s_surfaceRecs` of `SurfRec` records — one per `surface_0`..`surface_7`
name — with compiled-in defaults (mostly grip 1.0, slip 1.0, drag 0.0;
entry 5 is 0.5/0.5, entries 6–7 add drag 1.0; the meaning of each of the
8 slots is a guess from the defaults). Each `SurfRec` holds `grip`,
`slip`, `drag` floats, `sound`/`effect` bytes, padding, and the
`soundSurftype` int (read at +0x10 by roadsnd.c).

## Loading

It runs right after the ground is loaded during track load (the ground
loader in `text_801DB340_.c` calls it once `gGroundActive` is set) and:

1. opens `surftype.val` with [getValueFile](../src/auto/text_80131588_.c "[[getValueFile]]") (reports missing files),
2. opens `trksurf.val` with [getQuietValueFile](../src/auto/text_80131588_.c "[[getQuietValueFile]]") (silent — a track may
   not ship one),
3. for each of the 8 names, prefers the track override from `trksurf.val`
   and falls back to `surftype.val`,
4. for the entry found, reads the keys `grip`, `slip`, `drag` (floats),
   `sound`, `effect` (bytes read through `getInt`) and `sound_surftype`
   (int) into the record,
5. releases both files with [releaseValueFile](../src/auto/text_80131588_.c "[[releaseValueFile]]").

Each record's `sound`/`effect`/`soundSurftype` fields are read as ints
via the value-file object's `getInt` even though `sound`/`effect` are
stored as bytes.

## Re-init and lookup

[clearSurfaceRecInitFlag](../src/auto/text_801D02B0_.c "[[clearSurfaceRecInitFlag]]") clears `sSurfaceRecInitFlag` in
`shutdownGround`, so the next track load rebuilds the table from the new
track's value files. [surfaceRecAt](../src/auto/text_801D02B0_.c "[[surfaceRecAt]]") returns record *i* with
out-of-range indices clamped to 0. Users found so far:

- `roadsnd.c` reads the `soundSurftype` int (offset 0x10) of the
  loudest-contact record to pick the road-sound variant.
- the car physics unit (`text_8018185C_.c`) declares it as
  `extern int surfaceRecAt(int)` for per-surface grip/slip.

## Surface type names

Separately, [surfaceTypeFromName](../src/auto/text_801D02B0_.c "[[surfaceTypeFromName]]") maps a surface-type *name* to an int
through a 13-entry `{name,value}` table at `lbl_802F9940`:
default→100, concrete→101, metal→105, plastic→106, rubber→107,
wood→108, wall→110, hay→111, powerup→1000, magic_concrete→114,
tree→115, tree_fragile→116, spring→1002 (all names verified from the
string table), matching case-insensitively with `stricmp` and panicking
with `"surftype: invalid surface type '%s'"` otherwise. It
is used when parsing the `excite_beta_race` config (`surf_type`), when
loading surface elements from track data (`text_801D4734_.c`,
`text_802BC334_.c`) and by the object placer (`text_801F7A0C.cpp`).
