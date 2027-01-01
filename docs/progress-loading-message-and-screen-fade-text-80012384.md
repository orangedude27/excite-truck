# Progress/loading message and screen fade (text_80012384_)

# Progress/loading message and screen fade (main/auto/text_80012384_)

This small unit holds the game's single progress/loading message record plus the screen-fade quad helper.

## The progress message record

The block (a global char array, named `sProgressMessage` in the unit's C) is 0x94 bytes:

| offset | field |
|---|---|
| +0x00 | `active` — a message is set |
| +0x01 | `message[0x80]` — text, `strncpy`'d 0x7f chars, last byte forced NUL at +0x80 |
| +0x84 | `progress` — accumulated float progress |
| +0x88 | `target` — value the message was started with |
| +0x8C | `startTime` — ms from `KERNEL_GetTimeMs` when started |
| +0x90 | `elapsed` — ms since start, refreshed on each update |

## Lifecycle

- `[[PostProgressMessage]]` starts a message: sets the pending flag, copies the text, stores `target`, zeroes `progress`, stamps `startTime` and sets `active`.
- `[[updateProgressMessage]]` re-copies the text, adds `delta` to `progress` and refreshes `elapsed`.
- `[[advanceProgressMessage]]` is the canned "still working" step: it calls `updateProgressMessage` with the string `"ProgressUpdate"` and +100.0.
- `[[dropProgressMessage]]` copies a final text in and clears `active`.
- `[[ResetProgressMessageBlock]]` clears the block to defaults and marks it dirty; `[[resetProgressStateBlock]]` is the same reset with the dirty flag cleared.

Callers: the menu startup posts a loading message from `[[AppMain]]` (game_menu_init), and the world-end flow posts one in text_801E78D8_ before the ending sequence.

Note: the extern declarations in `game_menu_init.c` and `text_80009D70_.c` still list a stale four-parameter signature `(void*, s32, s32, f32)`; the matched definition takes `(const char *text, float target)` and the extra call-site arguments are ignored.

## Screen fade

`[[drawScreenFade]]` draws a screen-filling fade quad: it begins the default ortho draw list, clamps `(int)(255.0 * opacity)` into an alpha byte, draws a solid screen quad covering the screen with a 0x14-pixel margin and colour `alpha << 24`, then ends the ortho list. `[[callDrawScreenFade]]` is a 4-byte tail-call thunk to it, used by the per-frame fade in text_80008390_ (fade fraction `var21 / 59.0f`).

## Art-set holder destructor

`[[deleteArtSetHolder]]` is the C++ deleting destructor for an art-set holder object: it releases the art set referenced at +0x50 (via `[[releaseArtSet]]`), clears the slot and, when `deleteFlag > 0`, frees the object with the game's C++ deallocator `fn_80128668`.
