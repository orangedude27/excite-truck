# Track map and truck-draw records: trackmap.val, the marker bake and the ring-challenge marker table

# Track map and truck-draw records: trackmap.val, the marker bake and the ring-challenge marker table

The race HUD's track map (the little top-down map with the truck icon and the ring-challenge
markers) is built and drawn from `main/auto/text_80019BBC_`.

## The 0x48-byte truck-draw record

[TruckDraw\_createRecord](../src/auto/text_80019BBC_.c "[[TruckDraw_createRecord]]") builds one record (the records live in `sTruckDrawRecords`, 0x48 bytes
each, indexed by `recordIndex`):

1. [initDirectionRing](../src/auto/text_80019BBC_.c "[[initDirectionRing]]") fills `lbl_803582C0` with 20 unit-circle samples (cos, sin, 0) spaced
   pi/10 apart plus a zeroed 21st slot — the compass ring the map's direction sweep reuses.
2. The first record to ask for it creates the shared **TrackMarker** (0x18 bytes, heap tag
   `"sfmarker"`): its art id comes from the `sfmarker` art set, its direction from
   `findDecalTrackCrossing` (rotated a quarter turn) and its angle from `atan2Thunk`; a refcount
   (`sTrackMarkerRefs`) tracks how many records use it.
3. `trackmap.val` is read (only when registered): the `TrackMap` node supplies `tex_size`,
   `width`, `origin` (pulled in half a texel per axis), `min_speed`/`max_speed`, `min_wid`/`max_wid`
   (defaulted to width divided by a constant) and `line_wid`/`icon_scale`.
4. A square render-target texture is created at `tex_size`, and `mapline.tex`, `mapline2.tex`,
   `mapback.tex` and `mapfront.tex` are registered by name.
5. [bakeTrackMarkerTexture](../src/auto/text_80019BBC_.c "[[bakeTrackMarkerTexture]]") bakes the marker: it binds the render target, sets a square viewport
   and projection from the record's fov/size fields, then draws [drawTrackMarkers](../src/auto/text_80019BBC_.c "[[drawTrackMarkers]]") twice — once
   with alpha update off (mapfront) and once with it on (mapback) — and restores the saved GX state.
6. Finally a 0x4C-byte **TruckDraw** (heap tag `"mapgems"`, art from the `mapgems` set, data zeroed)
   is allocated and stored at record +0x10; the record's last word (+0x44) holds `recordIndex`.

[TruckDraw\_destroyRecord](../src/auto/text_80019BBC_.c "[[TruckDraw_destroyRecord]]") is the teardown: it drops the last TrackMarker reference (releasing the
art set and the object when it hits zero), resets all 16 ring-challenge marker slots, releases every
texture id that is not -2 (`kNoTexture`) and frees the record's TruckDraw.

## Drawing the marker paths

[drawTrackMarkers](../src/auto/text_80019BBC_.c "[[drawTrackMarkers]]") walks the scene-callback singleton's marker list with `invoke(i)` until it
returns 0 and calls [drawTrackMarkerPath](../src/auto/text_80019BBC_.c "[[drawTrackMarkerPath]]")(id, markerWidth) per marker. `drawTrackMarkerPath`
builds a path follower over the resource (see [Path followers and center lines](path-followers-and-center-lines.md "[[page:path-followers-and-center-lines]]")), counts the
control-point ring rounded up to a multiple of 4, and walks it emitting a ribbon of width
`markerWidth`: every 4th node pair is interpolated along the segment, offset perpendicular by
+/- `markerWidth * 0.5`, and pushed as two `updateDrawListActiveFlag` vertices with a wrapping
texture ratio (`texscale2 = n / step`).

## The ring-challenge marker table

`lbl_803583C8` holds 16 marker records of 0x14 bytes each: art id (+0), type (+4, -1 when free),
map position (+8, +0xC) and an active flag (+0x10). [reserveMapMarkerSlot](../src/auto/text_80019BBC_.c "[[reserveMapMarkerSlot]]") takes the first free
slot and returns its index (-1 when full); [releaseMapMarkerSlot](../src/auto/text_80019BBC_.c "[[releaseMapMarkerSlot]]") clears a slot back to the free
state.

## The map frame pass

fn_8001A1F4 (still unmatched, so treat this as a reading) is the map-frame renderer: it builds a
per-car angle table from the car records, samples the racing-line path, derives a camera basis
(normalized cross product of view and actor axes), sweeps the 21-sample direction ring through that
basis to fill a 0x29-vertex fan, submits the triangle strip in a mode-2 draw-list pass, then draws
each car's picture (with a distance-based fade) and every active ring-challenge marker clamped to
the map edge, and finally the player's own marker.
