# Game-loop pause menu: entry, navigation, audio sub-panel and mixer mute

# Game-loop pause menu

While a run is going, the player can pause into a small four-entry menu that
restarts the race, opens the audio/volume settings, or stops the loop. The whole
system lives in `src/auto/text_8000C7CC_.c` (menu state, input, drawing) with its
confirm callback in `src/auto/text_8000AC98_.c`.

## Opening the menu

The game loop is a state machine driven by `gGameModeTable`/`gGameStateIndex`
(`callGameStateHandler`). When the back/escape key (message `0x1B`) arrives during
gameplay with the sound system idle (`Sound_isActive() == 0`), no overlay fade in
progress and the gameplay overlay active for the player, `dispatchGameLoopKey`
installs the menu state and switches to game state 1:

- [applyGameLoopMenuState](../src/auto/text_8000C7CC_.c "[[applyGameLoopMenuState]]") stores the confirm callback
  ([handleGameLoopMenuConfirm](../src/auto/text_8000AC98_.c "[[handleGameLoopMenuConfirm]]")), the frame handler (`callGameStateHandler`) and
  the initial selection into the menu globals (`menuConfirmCallback`,
  `menuFrameCallback`, `menuSelectedIndex`), sets `audioActiveFlag`, clears the
  sub-mode flags (`audioFlagB`, `audioFlagD`, `lbl_8055D406`), and caches a free
  audio player slot via [findOpenPlayerIndex](../src/auto/text_8000C7CC_.c "[[findOpenPlayerIndex]]").

## The four entries

[handleGameLoopMenuConfirm](../src/auto/text_8000AC98_.c "[[handleGameLoopMenuConfirm]]") maps the highlighted entry:

| Entry | Action |
|---|---|
| 0 | cancel (nothing) |
| 1 | restart the run (physics fade, participant flags, achievements) |
| 2 | turn on the AXFX volume-menu hooks (`setAudioHooksEnabled(1)`), no state re-entry |
| 3 | stop the game loop (`sGameLoopRunning = 0`, frame marked final) |

Entry 3 is special-cased in [handleMenuInput](../src/auto/text_8000C7CC_.c "[[handleMenuInput]]"): with a challenge task active
(`isChallengeTaskActive() != 0`) confirming slot 3 does not stop the loop; it sets
`audioFlagB = 1` and switches to the alternate menu instead.

## Input and navigation

[handleMenuInput](../src/auto/text_8000C7CC_.c "[[handleMenuInput]]") consumes homebutton message ids: `0x126`/`0x128` move the
selection up/down (mod 4, skipping slots rejected by [isMenuSlotSelectable](../src/auto/text_8000C7CC_.c "[[isMenuSlotSelectable]]") —
with the E3 demo boot option set, slot 2 is hidden) and tick the UI animation
clock; `0x53` resets to slot 0; `0xD`/`0x58` confirm via `menuConfirmCallback`;
`0x1B` cancels. Handled messages end with `activateDashSoundSlot()` and return 1.
When `audioFlagB` is set, input is routed to [handleMenuInputAlternate](../src/auto/text_8000C7CC_.c "[[handleMenuInputAlternate]]"), a
two-entry variant that toggles the sub-selection flag `lbl_8055D406` with
`0x126`/`0x128` and confirms through the same callback.

## Drawing

- [drawPauseMenuMain](../src/auto/text_8000C7CC_.c "[[drawPauseMenuMain]]") — frame draw for the main menu: sets up the default view matrix
  and a dark full-screen quad (`0x7F000000`), then for each of the four slots
  draws the widget art from the menu's layout/save object, with a
  [computeHighlightPulse](../src/auto/text_80230090_.c "[[computeHighlightPulse]]")-driven scale/alpha pulse on the selected slot. With
  `audioFlagB` set it calls [drawPauseMenuAlternate](../src/auto/text_8000C7CC_.c "[[drawPauseMenuAlternate]]"), the two-entry alternate renderer
  (labels from `lbl_80560210`/`lbl_80560214`, selection from `lbl_8055D406`).
- With `audioFlagD` set (audio sub-panel opened via [enableAudioGameLoopMenu](../src/auto/text_8000C7CC_.c "[[enableAudioGameLoopMenu]]")),
  the frame instead draws [drawPauseMenuAudioPanel](../src/auto/text_8000C7CC_.c "[[drawPauseMenuAudioPanel]]"): it opens the panel's layout
  node, draws its art set, and prints the localized name of the currently cached
  audio player slot ([refreshMenuAudioSlot](../src/auto/text_8000C7CC_.c "[[refreshMenuAudioSlot]]") keeps `menuAudioSlot` up to date and
  drops the flag when no slot is free).

## Audio resources and muting

[initPauseMenuUiResources](../src/auto/text_8000C7CC_.c "[[initPauseMenuUiResources]]") (called during game-loop init) resets the menu state
and creates the menu's resources from the layout block at `lbl_802FC058`: a mixer
volume handle (`menuVolumeHandle`), a save object (`menuSaveObject`, the UI's
layout/entry store) and two sound objects A/B. [releasePauseMenuUiResources](../src/auto/text_8000C7CC_.c "[[releasePauseMenuUiResources]]")
releases them in reverse and clears the flags.

While the menu is up the mixer group is ducked: [pauseMenuAudio](../src/auto/text_8000C7CC_.c "[[pauseMenuAudio]]") refreshes sound
object A to the current effective master volume, pauses the sound manager and sets
the group volume to the mute value (`lbl_80560234`); [resumeMenuAudio](../src/auto/text_8000C7CC_.c "[[resumeMenuAudio]]") restores
sound object B, sets the group back to full (`lbl_80560218`, also the menu UI's
base scale — a plain `1.0`), unpauses the manager, and either logs the escape
(`Abend_Log`, clearing `audioActiveFlag`) or restarts sound. Both objects keep
their volume at +8 and state bytes at +0x49/0x4A/0x4B/0x4D in sync with
`getEffectiveMasterVolume()`.

## Audio settings entry path

Entry 2 (volume) hands over to the AXFX hook chain: [handleVolumeMenuEvent](../src/auto/text_8000AC98_.c "[[handleVolumeMenuEvent]]")
switches game state and, on back from selection 2, installs
[applyAudioHookState](../src/auto/text_8000AC98_.c "[[applyAudioHookState]]"); with `gAudioHooksEnabled` the menu is re-armed with
`applyGameLoopMenuState(handleGameLoopMenuConfirm, callGameStateHandler, 2)`.
