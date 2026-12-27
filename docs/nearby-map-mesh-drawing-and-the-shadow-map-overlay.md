# Nearby map-mesh drawing and the shadow-map overlay

# Nearby map-mesh drawing and the shadow-map overlay

The stage's low-detail "map" overlay (the shadow / SWL map view) is drawn from
`main/auto/text_80202BE4_` and `main/auto/text_802BC334_`. It is a small pipeline: pick the
meshes near the camera, project four corners of each, and submit them as quads in a
draw-list pass of their own.

## The view matrix it projects through

The overlay projects through a global 12-float (3x4) **view matrix** (the unit declares it as
`sCurrentViewMatrix`):

* `w[0..8]` — the camera's 3x3 view rotation, row-major (each `w[i]` holds a float);
* `w[9..11]` — the camera's world position.

[initDefaultViewMatrix](../src/auto/text_80230090_.c "[[initDefaultViewMatrix]]") fills in the identity plus `-365.0` in `w[11]`, the default view
depth. This is the same packed 3x4 form the scene nodes keep their local matrix in — see
[Scene node transforms and rotation interpolation](scene-node-transforms-and-rotation-interpolation.md "[[page:scene-node-transforms-and-rotation-interpolation]]") for that layout.

## The pass

[drawNearbyMapMeshQuads](../src/auto/text_80202BE4_.c "[[drawNearbyMapMeshQuads]]") takes the camera object and a view matrix and opens the pass:

1. force the default material (`sDrawListMaterial = -1`) and reset the draw list to mode 2;
2. copy the given matrix into the unit's view matrix;
3. call [queryNearbyMapMeshes](../src/auto/text_802BC334_.c "[[queryNearbyMapMeshes]]") with the camera's world position (the float triple at
   `+0x24` of the camera object) and a mesh callback, so every map mesh in the surrounding
   cells is emitted through the matrix just installed;
4. restore the normal draw mode.

## Which meshes, and what the callback gets

[queryNearbyMapMeshes](../src/auto/text_802BC334_.c "[[queryNearbyMapMeshes]]") walks the **3x3 grid of map cells** around a world position: the
position is scaled to cell units, rounded to the 0x80 grid, and the 0x40-sized cells at
offsets `-0x80, 0, +0x80` in x and z are visited. For each map-mesh object found it skips
objects without map data (and whose `+0x24` counter is above 10) and calls
`meshCallback(objectId, meshInstances, 0x44, instanceCount, halfExtent, depth, meshWidth)`,
where `halfExtent` is the mesh width times `halfExtentScale`, `depth` the mesh depth, and
`0x44` the stride of one instance record.

## The shadow-map texture itself

[drawShadowMapPasses](../src/auto/text_80202BE4_.c "[[drawShadowMapPasses]]") renders the shadow/SWL map's own texture in two passes over one
256x256 quad at (50, 50) spanning the full S/T range: first black with no texture slot
selected, then white into the map's texture slot. Each pass sets up an orthographic draw list
and restores the normal draw mode afterwards.

## Loading the shadow-map textures

[loadShadowMapTextures](../src/auto/text_80202BE4_.c "[[loadShadowMapTextures]]") is the one-time setup for the whole overlay, and runs before any of
the frame passes can do anything:

* the mode is stored in `sShadowMapModeState` and `sTexturesLoaded` is set;
* the environment map is `cenvmap.tex` in mode 0 and `shwenv.tex` in mode 1; `ambmap.tex`
  and `imap.tex` are always registered. Their slots are kept in `sEnvMapSlot`,
  `sEnvMapTexture` and `sImapSlot`;
* every `imap%d.tex` that exists for `i` in `0..0x59` is registered too and appended to
  `gNumberedTextureList` as a `(texture id, i)` pair — the list of extra numbered textures the
  map's material can ask for by index;
* a `0x100 x 0x100` render target is created for the map itself and its slot stored in
  `sShadowMapTexture`; the environment slot gets the placeholder name `bad*name.tex` and the
  map slot texture modes `(6, 0x50)`;
* finally `sShadowMapReady` is set, which is the flag the frame passes check.

## The overlay's frame work

`fn_80203B20` is the shadow-map frame. It binds `sShadowMapTexture` as the render target and
returns immediately while `sShadowMapReady` is clear; otherwise it selects the map as the view
texture, builds the 12-float projection on the stack (`DrawList_loadMatrix`,
`DrawList_setViewport(0, 0, 0x100, 0x100)`, `setCameraProjection`), sets the fade colour,
draws the map scenery with `fn_80202F58` and then, when its third argument asks for it and the
scene is in the shadow-map mode, the nearby-mesh overlay `fn_80203A88` on top. It drops the
view texture at the end and toggles `sShadowMapReady`.

`fn_80203A88` is the piece that feeds [drawNearbyMapMeshQuads](../src/auto/text_80202BE4_.c "[[drawNearbyMapMeshQuads]]"): it turns on destination
alpha (`gxEnableDstAlpha(0x5A)`), copies the effect position out of the source triple into the
12-float matrix's position words, lifting y by the constant in `lbl_80563130`, draws the
nearby meshes through that matrix, runs `fn_80203380` on it and clears the alpha setting.

`drawMapMeshQuads` (the mesh callback the pass installs) projects the four corners of every
instance — offset by the half-extent perpendicular to the camera-to-mesh ground direction,
raised by the depth — into the view rotation, **skips meshes whose ground distance from the
camera is 0.1 or less**, and submits each quad dark grey (`0xFF404040`) inside
`beginDrawListPass(count * 8)` / `DrawList_endMeshPass`. Treat the last two paragraphs as a
reading of the current C rather than as verified matches.
