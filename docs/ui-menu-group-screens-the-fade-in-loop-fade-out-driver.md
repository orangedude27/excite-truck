# UI menu group screens: the fade-in / loop / fade-out driver

# UI menu group screens

Full-screen UI menus (title screens, option screens, garage panels) are driven as
*menu groups* — heap objects whose vtable-ish slots hold callbacks. One function,
[runUiGroupScreen](../src/auto/text_80215E68_.c "[[runUiGroupScreen]]"), runs a group's whole screen; the rest of the system is a small
set of globals the group loop reads and writes.

## The globals

| Global | Role |
|---|---|
| `sPrimaryUiGroup` | the group whose screen is currently up; set to the new group before the loop, restored to the previous one at the end |
| `sUiFadeActive` | loop-break flag for the update loop; cleared just before entering each phase |
| `sUiFadeResult` | what [runUiGroupScreen](../src/auto/text_80215E68_.c "[[runUiGroupScreen]]") returns: `0` normally, `-1` if a mode exit interrupted the screen |
| `sScreenFadeFactor` | the screen's current fade alpha, written every frame of both fade phases (also `1.0` while the screen is fully up) |
| `gUiModeFlag` | set to `1` while a UI group screen runs |
| `sUiFrameState` | UI frame counter, incremented once per screen |
| `sPointerScreenX` / `sPointerScreenY` | pointer position, sampled via `getPointerPosition` at entry and re-sent to whichever group is active |
| `sUiZeroAlpha` | the fade start alpha (`0`), stored into both `fadeDurations` slots |
| `sSkipSpeakerRefreshFlag` | decides whether the fade-out plays UI sound 4 or just clears the flag |

Byte `0xDE4` of the group object is a "no-timer" marker: when set, the screen plays
UI sound 5 instead of resuming the timer and skips the timer resume/pause and the
[emptyUiGroupPostCloseHook](../src/auto/text_80216D14_.c "[[emptyUiGroupPostCloseHook]]") on the way out.

## The flow in [runUiGroupScreen](../src/auto/text_80215E68_.c "[[runUiGroupScreen]]")

1. **Entry** — bail with `-1` if `getModeExitRequest()` is already set; reset the
   GX frame-copy state; append a fresh anime node ([appendUiAnimeNode](../src/auto/text_80236728_.c "[[appendUiAnimeNode]]")); snapshot
   the previous primary group; notify the group (phase `0`) and update its widgets.
2. **Fade-in loop** (`while sUiFadeActive == 0`) — `updateTimerState`, the group's
   `+0x434` per-frame callback, then [UiGroup\_Notify](../src/auto/text_80216D14_.c "[[UiGroup_Notify]]") with phase `1` while
   `fadeIn < 1` (or phase `2` once fully faded in, ticking `updateUiAnimationClock(0)`
   on the first full-alpha frame); drain pending keys while `fadeIn < 0.65`;
   [runUiFrame](../src/auto/text_80215E68_.c "[[runUiFrame]]") for the update/draw pass; `fadeIn += dt / max(dur, 0.01)`.
   A mode exit sets `sUiFadeResult = -1` and breaks.
3. **Fade-out loop** — `fadeOut` steps down by `dt / max(dur, 0.01)` from `1.0`;
   each iteration notifies phase `3`, runs [updateAllUiGroups](../src/auto/text_80215E68_.c "[[updateAllUiGroups]]")(1) (every group
   except the primary, since its screen is being torn down) and [renderUiFrame](../src/auto/text_80215E68_.c "[[renderUiFrame]]");
   ends when `fadeOut` reaches `0` or a mode exit interrupts.
4. **Teardown** — [renderThreeUiFrames](../src/auto/text_80215E68_.c "[[renderThreeUiFrames]]") flushes the last frames,
   [exitUiGroup](../src/auto/text_80216D14_.c "[[exitUiGroup]]") runs the group's close handlers, the previous primary group is
   restored (pointer moved to it), the anime tail node is removed
   ([removeUiAnimeTailNode](../src/auto/text_80236728_.c "[[removeUiAnimeTailNode]]")) and the timer resumed unless the group is a no-timer one.

## UiGroup_Notify phases

[UiGroup\_Notify](../src/auto/text_80216D14_.c "[[UiGroup_Notify]]") invokes the group's `+0x440` callback with `(group, phase,
fadeDurations, factor)`. The phases used by the screen driver are `0` (enter/exit
book-keep with factor `0`), `1` (fading in), `2` (fully up) and `3` (fading out) —
the group decides what each phase means (typically opening/closing layout nodes and
setting widget alphas).

## Where the pieces live

- `sPrimaryGroup`/`updateGroup` are `#define` aliases of `sPrimaryUiGroup` /
  `updateUiGroup` used by [updateAllUiGroups](../src/auto/text_80215E68_.c "[[updateAllUiGroups]]").
- [drawUiPointerPicture](../src/auto/text_80215E68_.c "[[drawUiPointerPicture]]") draws the pointer art at `sPointerScreenX/Y` whenever a
  widget is pressed/hovered — it reads `sPrimaryUiGroup` too, so it works during
  any screen.
- The game-loop pause menu (a different, lighter system) is covered in
  [Game-loop pause menu: entry, navigation, audio sub-panel and mixer mute](game-loop-pause-menu-entry-navigation-audio-sub-panel-and-mi.md "[[page:game-loop-pause-menu-entry-navigation-audio-sub-panel-and-mi]]").

*Phase-number meanings above are inferred from call sites in the matched code; the
group-side handling of each phase was not read directly.*
