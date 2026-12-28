# JumpCam feedback SFX system

# JumpCam feedback SFX system

A per-player "jump cam" feedback effect (unit at 0x8026B118–0x8026B7C8, `src/auto/text_8026B118_.c` and `src/auto/text_8026B7C8_.c`).

## Data

- `jumpCamCircles`: table of trigger circles, each 12 bytes — a 2-float centre point (x, z) then a float radius. Loaded at init by [loadJumpCamCircles](../src/auto/text_8026B118_.c "[[loadJumpCamCircles]]") from the contest slot's "jump_file" value file; each entry whose name matches the jump entry key is appended by [addJumpCamCircle](../src/auto/text_8026B118_.c "[[addJumpCamCircle]]") ("pt"/"rad" keys, default radius `sOneF`). The count is `jumpCamCircleCount`.
- `jumpCamSlotStates`: eight 16-byte per-player slot records (`on` byte, timer, float value, circle index), cleared by [resetAllJumpCamSlots](../src/auto/text_8026B118_.c "[[resetAllJumpCamSlots]]").
- `heartSfx` / `whoshSfx`: two sound objects created by [loadFeedbackSfx](../src/auto/text_8026B118_.c "[[loadFeedbackSfx]]") via `createFeedbackSound` (volume from the "effects_volume" option); torn down by [shutdownFeedbackSfx](../src/auto/text_8026B118_.c "[[shutdownFeedbackSfx]]").

## Per-frame logic

[updateAllJumpCamSlots](../src/auto/text_8026B118_.c "[[updateAllJumpCamSlots]]") runs [updateJumpCamSlot](../src/auto/text_8026B118_.c "[[updateJumpCamSlot]]") for every slot when `jumpCamCircleCount > 0`. A slot is active only when exactly one racer is active and the truck is in JumpCam state (`+0x1F0 == 0x50`). When a slot is off, it looks up the player's position (`+0x60/+0x68`) in `jumpCamCircles`; if the player is inside a circle and has just left the ground (height `+0x64` above ground > 1), the slot turns on and the whosh sound is triggered (`+0x49 = 1`). Active slots refresh their sound flags or turn off after ~1 s / ~3 s timers, pausing the sound manager and setting game-flow state 2 while on.

## Queries

- [getJumpCamSlotValue](../src/auto/text_8026B118_.c "[[getJumpCamSlotValue]]"): copies an active slot's float value (+8) out, returns 1 if active.
- [requestJumpCamCameraMode](../src/auto/text_8026B118_.c "[[requestJumpCamCameraMode]]"): requests camera mode 0xB for an object when the slot is active.
- [isJumpCamSlotActive](../src/auto/text_8026B118_.c "[[isJumpCamSlotActive]]"): the slot's `on` flag.

## Init

The static constructor [initJumpCamCircles](../src/auto/text_8026B7C8_.c "[[initJumpCamCircles]]") (in `.ctors`) registers the `jumpCamCircles` pool (12 × 0x10 entries, no per-element ctor/dtor) with the runtime array registry (fn_8002F53C), links the unit's static-destructor record `jumpCamStaticDtorRecord` on the global dtor chain (fn_8000D838), and initializes a few unit globals: `jumpCamUnitState+4` gets 0x7B (123) and the rest of the state block is cleared, while the adjacent sentinel words `lbl_8055F4C0`/`lbl_8055F4C4` take the project-wide 0xFFFF0000 / 0x7F000000 defaults; their readers were not identified. The constructor/sentinel pattern is described in [Scene object constructors, alloc tags and scalar deleting destructors (main/auto/text\_801F1C24\_)](scene-object-constructors-alloc-tags-and-scalar-deleting-des.md "[[page:scene-object-constructors-alloc-tags-and-scalar-deleting-des]]").
