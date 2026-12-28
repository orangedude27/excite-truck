# Hi-score targets: the hi_score_target object unit, entries and their draw modes

# Hi-score targets: the `hi_score_target` object unit, entries and their draw modes

The unit `text_801491B8` (source `src/auto/text_801491B8_.c`) is the game's **hi-score target**
object system, named after its string table `hiScoreTargetStrings` (the literal `"hi_score_target"`
plus the model paths, message ids and HUD strings it uses).

## Entries and the manager

The system keeps a manager object whose +0x14/+0x18 fields are a pointer array and count of
**entry** objects. Each entry holds:

- +0x00: position (three floats),
- +0x14: colour-record region addressed by `getEntryColorRecord` (an entry's stored packed RGBA colours),
- +0x34: a blend float (near zero while the entry's colour may be animated),
- +0x38: the draw **mode** word (see below),
- +0xB8: a 3x4 orientation matrix pointer (used by mode 3),
- +0xCC: an enable byte.

The entry constructor (a C++-style virtual class in the same file, fed by `hiScoreTargetStrings`)
loads the shared MR models — the third model path becomes `sTargetSpinModel`, created with
`mrModelCreateFromPath` and released back to -1 at teardown — and registers the target texture
by name.

## Per-frame colour animation

[updatePlayerLightColors](../src/auto/text_801491B8_.c "[[updatePlayerLightColors]]") runs each frame for the current player's slot
(`GetPlayerCarIndex`, manager + carIndex*0xC0 + 0x9E4 state entry): when the state's mode word
allows animation (0 = never, 1 = always, otherwise the float at +0x1C must be within epsilon of
1.0), every entry whose blend float (+0x34) is still near zero and whose enable byte (+0xCC) is
set gets its packed colour replaced by a blend of its two stored colour records
(`fn_801537CC` lerp), driven by the shared one-second sine oscillation `getOneSecondSineBlend`
and handed to [drawHiScoreTargetEntry](../src/auto/text_801491B8_.c "[[drawHiScoreTargetEntry]]").

## Drawing

[drawHiScoreTargetEntry](../src/auto/text_801491B8_.c "[[drawHiScoreTargetEntry]]") draws one entry's visual by the mode at +0x38:

- **mode 3**: sets light attenuation at the entry position (`setLightAttenuation`) and re-orients
  the two shared target model instances (`lbl_80559ED8`/`lbl_80559ED4`) with the entry's +0xB8
  matrix ([orientTargetModelInstances](../src/auto/text_801491B8_.c "[[orientTargetModelInstances]]"): bounding-box-centre offset, scale, optional mirror from
  the scene state).
- **mode 4**: draws the shared spinning model `sTargetSpinModel` at the position raised by 1.25
  (constant `sOnePointTwoFive`), rotated about Y once every two game seconds
  (`sHalf * getGameTimeSeconds()` wrapped by `sOneDouble`, scaled by `sTwoPi`), with the entry
  colour as draw-list colour and ambient light off (`setDrawListColor`/`setLightAmbientColor`
  save/restore pair).
- **any other mode**: draws untextured target model instances at the position via
  [drawTargetModelInstances](../src/auto/text_801491B8_.c "[[drawTargetModelInstances]]") (several layers, each with its own spin angle and a progressively
  smaller uniform scale; real-time clock optional).

The HUD side of the same system is `updateTargetScorePanel`, which formats the "hi score target"
panel (name/score strings from `hiScoreTargetStrings`, staged reveal driven by
`sCurrentGameTime`).

*Guessed details: the exact gameplay meaning of the entries (what a hi-score target represents)
is inferred from the string table names; the mode-3 light's role is inferred from the GX light
setup alone.*
