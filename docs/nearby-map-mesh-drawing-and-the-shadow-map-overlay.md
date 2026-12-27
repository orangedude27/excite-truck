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

## Not yet matched

The consumers in this unit are still reconstructed rather than verified: `drawMapMeshQuads`
projects the four corners of every instance (offset by the half-extent perpendicular to the
camera-to-mesh ground direction, raised by the depth) into the view rotation, **skips meshes
whose ground distance from the camera is 0.1 or less**, and submits each quad dark grey
(`0xFF404040`) inside `beginDrawListPass(count * 8)` / `DrawList_endMeshPass`.
`fn_80203B20` is the shadow-map frame: it builds the 12-float projection on the stack
(`DrawList_loadMatrix`, `setCameraProjection`), sets the fade colour, then calls
`fn_80202F58` (builds the env-map view matrix and draws the direction-arrow quads) and
`fn_80203A88`, which — when not in shadow-map mode — enables destination alpha (0x5A) and
calls [drawNearbyMapMeshQuads](../src/auto/text_80202BE4_.c "[[drawNearbyMapMeshQuads]]") with that matrix. Treat that last paragraph as a reading of
the current C, not as a verified match.
