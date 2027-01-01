# Wii Home-button menu handover

# Wii Home-button menu handover

The Wii Home button pauses the game and hands the console to the kernel's Home Menu
(and back). All of this logic lives in one unit, `main/game/homebutton2`
([[src/game/homebutton2.c]], strings in `homeButton2/homeBtn_*.arc` plus
`homeButton2/%s` files loaded by [loadHomeBtn2File](../src/game/homebutton2.c "[[loadHomeBtn2File]]")).

## Lifecycle

1. **Start-up** — [initHomeButtonChannel2](../src/game/homebutton2.c "[[initHomeButtonChannel2]]") zeroes the menu flags, builds a fake
   WPAD info block, loads the per-language `homeBtn_*.arc` (name picked by
   [getHomeBtnArchiveName](../src/game/homebutton2.c "[[getHomeBtnArchiveName]]"), out-of-range language falls back to Japanese), the
   four extra files, and a 0x19000-byte UI buffer, then calls `initHomeButton` and
   sets `gHomeBtn2Ready`. [shutdownHomeButtonChannel2](../src/game/homebutton2.c "[[shutdownHomeButtonChannel2]]") is the mirror: it panics
   on any game-registered callback left in `gHomeBtn2Callbacks`, then frees the
   heap and files.
2. **Request** — the game calls [HomeMenu\_request](../src/game/homebutton2.c "[[HomeMenu_request]]"), which only raises
   `HomeMenu_requestPending` when `HomeMenu_active` is clear.
3. **Process** — [HomeMenu\_processRequest](../src/game/homebutton2.c "[[HomeMenu_processRequest]]") (run each frame while ready) consumes
   the pending request: it silences all four controllers' rumble
   (`WPADControlMotor(ch, 0)`), logs the handover reason (`gHomeMenuMode`, set by
   [HomeMenu\_setMode](../src/game/homebutton2.c "[[HomeMenu_setMode]]"), picks the status string), sets `HomeMenu_active = 1`,
   loads the sound archive, starts the home-button manager, and applies the
   overlay's layout scale ([HomeMenu\_setupGXForOverlay](../src/game/homebutton2.c "[[HomeMenu_setupGXForOverlay]]") draws the 2D overlay with
   an aspect-ratio-dependent orthographic projection via [HomeMenu\_isWidescreen](../src/game/homebutton2.c "[[HomeMenu_isWidescreen]]")).
   Each frame it snapshots the four KPAD statuses into `gWpadInfo` and calls
   `updateHomeButtonManager`; when that returns >= 0 the menu is done: it logs the
   result, and result 1/2 triggers `KERNEL_Reset(1)` / `KERNEL_Reset(0)` (cold vs.
   warm reboot into the menu), then frees the manager's heap.
4. **Handover drain** — [HomeMenu\_drainHandover](../src/game/homebutton2.c "[[HomeMenu_drainHandover]]") runs while the menu is being
   handed over: guarded by `gHandoverRunning`, it paints black frames
   ([HomeMenu\_drawBlackFrame](../src/game/homebutton2.c "[[HomeMenu_drawBlackFrame]]") — open frame, fade to opaque black, no triangles,
   draw the home-button UI, flush FIFO, close frame) while servicing periodic
   callbacks (`PumpSystemTasks`), then one final frame, and clears
   `gHandoverRequested`. Callers suppress gameplay/input while
   [HomeMenu\_isActive](../src/game/homebutton2.c "[[HomeMenu_isActive]]") is true.

## Notes

- The WPAD info block (`gWpadInfo`) is faked at start-up (mostly zeroed floats)
  because the home-button manager expects a controller block that gameplay never
  fills while the menu owns the console.
- Language selection reads `gHomeBtn2Resources + 0x1C`; any value outside 0..6 is
  reset to Japanese.
