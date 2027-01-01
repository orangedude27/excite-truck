# Achievement banner display

# Achievement banner display

The unit at `0x80259148` (`src/auto/text_80259148_.c`) shows unlocked achievements as a
3D banner model plus a level-detail dialog.

## Construction

[buildAchievementBannerRows](../src/auto/text_80259148_.c "[[buildAchievementBannerRows]]") builds the banner singleton's row state: it registers the sounds
([registerAchievementSounds](../src/auto/text_80259148_.c "[[registerAchievementSounds]]")), resets the shared stick/light direction
`sBannerStickDir` (0x80498EAC) to (0, -1, 0) and the spin angle `sBannerSpinAngle`
(0x8055F398) to PI/10, then walks `sAchievementCounterIds`. Each row gets a fade value —
`sRowFadeLocked` (500) when the counter id is 0 (locked), otherwise `sRowFadeUnlocked`
(12) — and its texts are filled from `getAchievementLevel` / `getAchievementLevelValue`
in the unlock manager (unit `0x8001EF38`).

## Per-frame orientation

[updateAchievementBannerOrientation](../src/auto/text_80259148_.c "[[updateAchievementBannerOrientation]]") runs while the model handle at +0x50 is set and the
visible flag at +0x4A is clear. The pad's buttons spin the angle at
`frameDt * (sSpinToRadians * spinRate)` where `sSpinToRadians` is PI; the stick (or its
analog position) is smoothed into `sBannerStickDir` by [approachVector3](../src/auto/text_80259148_.c "[[approachVector3]]") (rate-limited
lerp, 4.1 per second). An orthonormal basis is built in the banner's matrix at +0x84 from
that direction, falling back toward the X axis when the direction lies within
`sAxisBlendCos` (cos 45 degrees) of it, blending up to `sAxisBlendMax` (0.996); the basis
is rotated about Y by the spin angle and multiplied into the view matrix.

## Model draw

[drawAchievementBannerModel](../src/auto/text_80259148_.c "[[drawAchievementBannerModel]]") draws the banner model: the row's value times `sRowValueScale` (4.3) sets
its size, with a perspective ratio from `sin(sHalfScale * sProjFovAngle)` — the
projection angle (0x8055F39C), 15 degrees, initialized in `text_8025BFD0_.c`. The model is
drawn with projection near `sProjNear` (0.1) / far `sProjFar` (100) and global draw
direction (`sDrawDirX`, `sDrawDirY`, `sDrawDirZ`) = (0.2, -0.7, 0.7), under the
reflection Tev pipeline with an env-map texture.

## Level dialog

[runAchievementLevelDialog](../src/auto/text_80259148_.c "[[runAchievementLevelDialog]]") builds the `LevelDialog` (threshold name, "Level %d", level number,
sound to release); the previous/next buttons are `LevelButton` records whose message
handler is [handleLevelButtonMessage](../src/auto/text_80259148_.c "[[handleLevelButtonMessage]]") — stepping the level within the achievement's
thresholds, refreshing the texts, or playing the "cannot go further" cue at the ends.
