# Replay overlay and debug replay: the replay clock, Replay:* HUD and the cscript movie loop

# Replay overlay and debug replay

Excite Truck records races as *cscript movies* and can play them back. The race scene
loop [RunSceneLoop](../src/auto/text_80008390_.c "[[RunSceneLoop]]") (entered via the thunk [enterSceneLoop](../src/auto/text_80008390_.c "[[enterSceneLoop]]")) owns the replay
state; two pieces of it are the on-screen replay HUD and a separate debug loop.

## Replay clock

[RunSceneLoop](../src/auto/text_80008390_.c "[[RunSceneLoop]]") initializes the `gReplayClock` pair on entry: word 0 gets the current
`KERNEL_GetTimeMs()` and word 1 starts at 0. Each frame it adds the wall-clock delta
to word 1 **only while the Home Menu is not active**, so word 1 is accumulated replay
time in milliseconds that excludes menu pauses. Word 0 is updated to the frame's
`KERNEL_GetTimeMs()` right after. The same loop also maintains a fade-timer struct at
`lbl_8034F44C` with the same two-timestamp layout (offsets +4 fadeInStartMs,
+8 fadeOutStartMs) using the constants 0x258 (600 ms) and 0xBB8 (3000 ms); the overlay
fade logic mirrors it.

## Replay HUD overlay

On entry the loop creates the overlay object `gReplayOverlay` with
`createSaveObject(gReplayStrings + 0x258)` and disables replay mode
(`setReplayModeEnabled(0)`); teardown calls `stopReplayPlayback()`, invokes the
overlay object's vtable slot 2 with argument 1, clears `gReplayOverlay` and
re-enables replay mode.

`updateReplayOverlay(inputAction)` (called each frame from [RunSceneLoop](../src/auto/text_80008390_.c "[[RunSceneLoop]]") when no
cscript movie is playing back and the selection overlay is off) draws the replay HUD:

- It lazily registers nine localized message keys — `Replay:CAMERAS`,
  `Replay:CHANGE_CAR`, `Replay:PAUSE`, `Replay:RESTART`, `Replay:EXIT`,
  `Replay:BASIC_OVERLAY`, `Replay:ADVANCED_OVERLAY`, `Replay:PAUSE_TITLE`,
  `Replay:PLAY_TITLE` — one flag byte each, and refreshes their resolved texts when
  the message table generation changes.
- It walks a 7-entry prompt table against a list of currently available replay action
  ids, formatting `prompt%d` / label keys and setting the button-prompt and label
  `setUiText` fields on the overlay, with the whole HUD slid by a screen offset.
- Fade: full opacity during the first 600 ms after fadeInStartMs, then inverted
  (fading out) for 3 s after fadeOutStartMs.
- The title text blinks on a 1 s period (first 500 ms) while physics is paused
  (`isPhysicsReady() == 0` shows the blinking PAUSE_TITLE), otherwise PLAY_TITLE.
- The camera label (`camera_type`) shows CAMERA_RIGHT/LEFT/UP/DOWN/DEFAULT for the
  current pad action; action 12/13 are swapped when [getSceneMirrorFlag](../src/auto/text_80008390_.c "[[getSceneMirrorFlag]]") reports the
  scene is mirrored (bit 1 of the scene context flags word at +0x10).

## Debug replay loop

`updateDebugReplay()` is a standalone frame loop entered from the dev keyboard when
key 'T' (0x54) arrives in [RunSceneLoop](../src/auto/text_80008390_.c "[[RunSceneLoop]]")'s input dispatch. It starts cscript movie
recording (`beginCscriptMovieRecording`), sets game flow state 1 and demo active, and
each frame draws the game time plus a red "recording" indicator or the playback A/B
ticks (strings from `gReplayStrings`) when not playing back inside the range. Keyboard:
'1' sets the playback start tick, '2' the end tick, '+' resets playback state, '-' ends
recording and queues playback, '0' ends recording and queues the next movie by name
(`sMoviePlayCount`, `movie%d`), F1–F5 (0x170–0x175) request camera modes 4 / 0x11+0..4,
'f'/'F' toggle the movie play flag, 't'/'T' toggle demo active, and ESC quits. Sound
manager is paused/resumed with the physics-ready state.
