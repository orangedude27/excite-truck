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
- builds the display orientation via `fn_802A9090` (see below), clears the force-slot flag and registers the texture.

[destroyZoneLiteDisplay](../src/auto/text_802A8F94_.c "[[destroyZoneLiteDisplay]]") (called from `releaseDecalDisplay`) releases the four model slots (setting them to -1) and releases the texture, marking its id as unloaded (-2).

## Orientation

[fn\_802A9090](../src/auto/text_802A8F94_.c "[[fn_802A9090]]") (aliased as a tail-call thunk [zoneLiteOrientationUpdateThunk](../src/auto/text_802A8F94_.c "[[zoneLiteOrientationUpdateThunk]]"), also called directly by gate/decal objects in `src/auto/text_80160C8C_.c` with the object's crossing point and normal):
- rotates the incoming direction 90 degrees ((dx,dy) -> (dy,-dx));
- takes the model bounding-box half-extent (`MRModel_GetBoundingBoxArray`, slot 0x4C of `lbl_804BD6F8`), falling back to 20.0 (`lbl_80564970`) when no box;
- projects the two span endpoints (pos +/- extent along the rotated direction) onto the terrain with `projectPointToGround` ([queryGroundHeight](../src/auto/text_801E9C80_.c "[[queryGroundHeight]]"));
- stores the endpoints and their midpoint in the display object at `lbl_804BD6F8` (midpoint scaled by 0.5, `lbl_80564974`), builds an orthonormal frame from the segment direction and the up vector, and flips the frame's scale by -1.0 (`lbl_80564980`) when the scene state word at +0x10 has bit 2 set.

## Per-frame slot selection

[fn\_802A9428](../src/auto/text_802A8F94_.c "[[fn_802A9428]]") (run per frame through [updateZoneLiteThunk](../src/auto/text_802A0D60_.c "[[updateZoneLiteThunk]]") in the decal unit) keeps a per-player state record (`lbl_804BD790`, two 16-byte entries {carKind, prevValue, minValue, holdTimer}):
- on car-kind change or a new minimum car value, the hold timer resets to 0.0; when the value stops changing the timer is set to 3.0 s (`lbl_80564984`) and counts down by `readFrameTime()` until it reaches 0.001 (`lbl_80564988`);
- the chosen slot is the current "kind" index (from `getGameStateSub` state), forced to slot 3 (finish) when `gZoneLiteForceSlot` is set (by gate objects via [setZoneLiteForceSlot](../src/auto/text_802A8F94_.c "[[setZoneLiteForceSlot]]")) or kind >= limit;
- the chosen slot's model gets `MRModel_SetInstanceTransform` from the static transform `s_zoneLiteTransform`.

[resetZoneLiteDisplay](../src/auto/text_802A8F94_.c "[[resetZoneLiteDisplay]]") clears both per-player state records to {-1,-1,-1,0.0} twice.
