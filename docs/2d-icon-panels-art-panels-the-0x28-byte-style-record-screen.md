# 2D icon panels (art panels): the 0x28-byte style record, screen mapping, mode-2 draw list

# 2D icon panels (art panels)

The HUD's icons, gauges and small artwork are drawn as *art panels*: one
`0x28`-byte style record plus a texture slot. [drawArtPanel](../src/auto/text_80144F40.cpp "[[drawArtPanel]]") paints one,
[interpolateDrawStyle](../src/auto/text_80144F40.cpp "[[interpolateDrawStyle]]") interpolates one toward another, and
[drawLerpedIcon](../src/auto/text_80144F40.cpp "[[drawLerpedIcon]]") chains the two (interpolate, then draw with a colour lerped
by [lerpPackedColor](../src/auto/text_80144F40.cpp "[[lerpPackedColor]]")).

## The style record

| off | type | meaning |
|-----|------|---------|
| 0x00 | u32 | `kind`, copied as-is and never interpolated |
| 0x04 | f32 | x, left edge in game space |
| 0x08 | f32 | y, anchor edge in game space |
| 0x0C | s32 | placement mode / art flags, read by [gameXToScreenX](../src/auto/text_80144F40.cpp "[[gameXToScreenX]]") and [aspectCorrectWidth](../src/auto/text_80144F40.cpp "[[aspectCorrectWidth]]") |
| 0x10 | f32 | width, aspect-corrected when mode has bit 0x20 |
| 0x14 | f32 | height, added to y for the far edge |
| 0x18 | f32 | u of the x/y corner |
| 0x1C | f32 | v of the x/y corner |
| 0x20 | f32 | u of the x+width corner |
| 0x24 | f32 | v of the y+height corner |

## What one panel draw does

[drawArtPanel](../src/auto/text_80144F40.cpp "[[drawArtPanel]]") runs a fixed five-step sequence:

1. [DrawList\_ResetAndBeginMode2](../src/game/drawlist.c "[[DrawList_ResetAndBeginMode2]]") - reset GX material/vertex state to the
   default and select the texture slot in draw mode 2.
2. [beginDrawListPass](../src/game/drawlist.c "[[beginDrawListPass]]") with a budget of 4 vertices - succeeds only when the
   mesh pass can start; it marks the draw lists active and switches the render
   mode. The budget argument is the vertex count the caller is about to submit
   (other callers pass `count * 4`, `rows * cols * 2`, ...).
3. Four vertices, corner by corner: the two corners on the panel's `y` edge
   (side 0) with the `0x18`/`0x1C` texture coordinates, then the two corners on
   the `y + height` edge (side 1) with the `0x18`/`0x24` ones; the right-hand
   corner of each pair is pushed out by the aspect-corrected width. Every vertex
   carries the packed colour and depth `sZeroDepth`.
4. [DrawList\_endMeshPass](../src/game/drawlist.c "[[DrawList_endMeshPass]]") - flush the mesh buffers, drop mesh mode to idle,
   record render mode 2.
5. [DrawList\_RestoreNormalMode](../src/game/drawlist.c "[[DrawList_RestoreNormalMode]]") - reload the matrix saved before the overlay
   pass (if any) and clear the saved flag.

The vertices go through [updateDrawListActiveFlag](../src/game/drawlist.c "[[updateDrawListActiveFlag]]"), a 7-argument wrapper whose
body forwards to `addMeshVertex(color, side, x, y, depth, u, v)` and clears the
drawlist-active flag when that vertex cannot be queued.

## Screen mapping

- [gameXToScreenX](../src/auto/text_80144F40.cpp "[[gameXToScreenX]]")(mode, x): centre the game-space x about the 320-unit
  screen width, then in widescreen/letterbox mode classify an auto-justified
  (`mode == 0`) panel by position (beyond the justification limits => left/right,
  else centre) and slide left/right-justified panels by `sTextJustifySlide`;
  finally add `sScreenOriginX`.
- [gameYToScreenY](../src/auto/text_80144F40.cpp "[[gameYToScreenY]]")(y): mirror about `sScreenMirrorY` (240) and add
  `sScreenOriginY`.
- [aspectCorrectWidth](../src/auto/text_80144F40.cpp "[[aspectCorrectWidth]]")(mode, width): divide by `sDisplayAspectScale`
  (1.0 fullscreen, 0.75 widescreen) when `mode & 0x20` is set, so artwork keeps
  its aspect.

`drawArtPanel` reaches [gameXToScreenX](../src/auto/text_80144F40.cpp "[[gameXToScreenX]]") and [aspectCorrectWidth](../src/auto/text_80144F40.cpp "[[aspectCorrectWidth]]") through
mismatched function-pointer casts (the callee's real signature is
`(s32 mode, f32 value)`); each call therefore evaluates as `(f32, s32)` so the
int argument lands in `r3` and the float in `f1`, and neither call is inlined.
