# Water reflection: the mirrored world matrix and the six-face env map

The water reflection in this game is built every frame by [WaterEnvMap\_Render](../src/auto/text_802BECE4_.c "[[WaterEnvMap_Render]]"), which renders the world into a small shared cube environment map (six 0x100 faces) that the water surface samples.

**Water settings.** The water system initializes from a value file: default water surface height 0.7 and default shallow/deep/fog/surface colors, overridden by the style entries (`setScale`, `setProperty`, `parseColorOrDefault`) in the settings loader; the surface height is copied to `s_waterSurfaceY` for gameplay code and kept in `sWaterSurfaceHeight` for rendering.

**Mirroring the view.** The camera is not reflected by transforming geometry; instead the world/view matrix is mirrored in the water plane by [mirrorMatrixInWaterPlane](../src/auto/text_802BECE4_.c "[[mirrorMatrixInWaterPlane]]") (vtable slot 5 of the view-builder object). It copies the 12-float matrix, negates its second column (elements 1, 4, 7, 10 — the y-axis basis column) and adds `2 * sWaterSurfaceHeight` to element 10, i.e. reflects the y coordinate about the water plane. The result is used as the view matrix while the sun billboard, world model and water-environment model are drawn into the reflection target.

**Frame flow** ([WaterEnvMap\_Render](../src/auto/text_802BECE4_.c "[[WaterEnvMap_Render]]")):
1. On the first frame the six shared faces are cleared once (`facesCleared`): each target texture is bound and a 256x256 mode-2 quad is drawn with a fixed projection (`kFaceFar` 2000, fov pi/2).
2. The view builder builds the mirrored view from the passed world matrix and an up vector of (0,1,0); the field of view is widened by 1.5x in two-player split screen (`GetRacerCount() == 2`).
3. For each of the six faces the camera translation from the mirrored view is copied into the face matrix and a unit quad is submitted into that face's target.
4. A sun splash quad is drawn into the faces (`fn_802BFE48` builds a 0.3-scaled 4-vertex quad), then the world model, a splash-radius light volume (single player only) and the water-environment model are drawn into the shared target.

The env faces are reference-counted (`sEnvFacesRef`); releasing the last owner cleans the shared table up.
