# Zone-Lite track-line display: zonelite.tex and the start/lap/finish model slots

# Zone-Lite track-line display

Zone-Lite is the track-crossing line display used by the 0x1803xx scene family (except free-style 0x180303 and crush 0x180304). It lives in `src/auto/text_802A8F94_.c` and is set up/torn down beside the start-finish decal display in `src/auto/text_802A0D60_.c`.

## When it is active

[isZoneLiteModeActive](../src/auto/text_802A8F94_.c "[[isZoneLiteModeActive]]") reads the scene-id word (scene state + 4): it is active when the word has the 0x100 family bit set and, after subtracting 0x180000, the id is neither 0x303 (free-style) nor 0x304 (crush).

## Setup and teardown

[initZoneLiteDisplay](../src/auto/text_802A8F94_.c "[[initZoneLiteDisplay]]") (called first thing in the decal-display setup `fn_802A1290`):
- records the active flag in `gZoneLiteActive`;
- gets the track crossing point and plane normal from `findDecalTrackCrossing`, and derives the side normal by rotating the plane normal 90 degrees ((x,y) -> (y,-x));
- creates up to four MR models from a fixed name table at `sZoneLiteTextureName` (.data 0x8031B168): the texture name is **"zonelite.tex"** and the four model slots are **start.mod, lap2.mod, lap3.mod, finish.mod** (each slot is a {name, model} pair in `gZoneLiteModelSlots`);
- builds the display orientation via `fn_802A9090` (see below), clears the force-slot flag and registers the texture;
- finishes by calling [resetZoneLiteDisplay](../src/auto/text_802A8F94_.c "[[resetZoneLiteDisplay]]").

The constructor `fn_802A95B4` (`src/auto/text_802A95B4_.c`) points `gZoneLiteDisplay`'s slot table (+0x48) at the name table (+0x10) and registers a `destroyModelRefObject` finalizer for each of the four slots.

[destroyZoneLiteDisplay](../src/auto/text_802A8F94_.c "[[destroyZoneLiteDisplay]]") (called from `releaseDecalDisplay`) releases the four model slots (setting them to -1) and releases the texture, marking its id as unloaded (-2).

## Display object

`gZoneLiteDisplay` (.data 0x804BD6F8) holds the projected endpoints at +0x00 (start) and +0x0C (end), the model-slot table at +0x48, and the orientation matrix at +0x68.

## Orientation

[updateZoneLiteOrientation](../src/auto/text_802A8F94_.c "[[updateZoneLiteOrientation]]") (aliased as a tail-call thunk [zoneLiteOrientationUpdateThunk](../src/auto/text_802A8F94_.c "[[zoneLiteOrientationUpdateThunk]]"), also called directly by gate/decal objects in `src/auto/text_80160C8C_.c` with the object's crossing point and normal):
- rotates the incoming direction 90 degrees ((dx,dy) -> (dy,-dx));
- takes the model bounding-box half-extent (`MRModel_GetBoundingBoxArray`, slot 0x4C of `gZoneLiteDisplay`), falling back to 20.0 (`sZoneLiteDefaultExtent`) when no box;
- projects the two span endpoints (pos +/- extent along the rotated direction) onto the terrain with `projectPointToGround` ([queryGroundHeight](../src/auto/text_801E9C80_.c "[[queryGroundHeight]]"));
- stores the endpoints and their midpoint in the display object at `gZoneLiteDisplay` (midpoint scaled by 0.5, `sZoneLiteHalfScale`), builds an orthonormal frame from the segment direction and the up vector, and flips the frame's scale by -1.0 (`sZoneLiteNegOne`) when the scene state word at +0x10 has bit 2 set.

## Per-frame slot selection

[updateZoneLiteSelectionState](../src/auto/text_802A8F94_.c "[[updateZoneLiteSelectionState]]") (run per frame through [updateZoneLiteThunk](../src/auto/text_802A0D60_.c "[[updateZoneLiteThunk]]") in the decal unit) keeps a per-player state record (`s_zoneLiteState`, two 16-byte `ZoneLitePlayerState` entries {carKind, displayKind, lastValue, timeLeft}):
- on car-kind change or a new minimum car value (`value < lastValue`), `timeLeft` resets to 0.0 and the record is updated;
- when the value changes without being a new minimum, `lastValue` records it and the hold timer `timeLeft` is set to 3.0 s (`sZoneLiteTimeReset`) and counts down by `readFrameTime()` until it reaches 0.001 (`sZoneLiteTimeEpsilon`); below the epsilon `displayKind` stays pinned to `lastValue`;
- the chosen slot is the current "kind" index (`displayKind`, from `getGameStateSub` state), forced to slot 3 (finish) when `gZoneLiteForceSlot` is set (by gate objects via [setZoneLiteForceSlot](../src/auto/text_802A8F94_.c "[[setZoneLiteForceSlot]]")) or kind >= limit;
- the chosen slot's model gets `MRModel_SetInstanceTransform` from the static transform `s_zoneLiteTransform`.

## Reset

[resetZoneLiteDisplay](../src/auto/text_802A8F94_.c "[[resetZoneLiteDisplay]]") clears the separate `.data` array `gZoneLitePlayerState[2]` (0x804BD790): both players' {carKind, displayKind, lastValue} to -1 and `timeLeft` to 0.0. No other C code references that array; the per-frame logic above uses `s_zoneLiteState` instead.
