# Popups: the nine-row popup table, the queued popup and the pushPopup queue

The game's on-screen notices (level-up, challenge titles, tutorial messages,
debug notices) are all one popup system built around a nine-row table
`gPopupTable`. Each row is a `struct PopupEntry` of 0x1C bytes:

- +0x00 `always`: show again even when already seen
- +0x04 `message`: text drawn when there is no callback
- +0x08 `arg`: value handed to the callback
- +0x0C `text`: message object loaded from "betalyt.val" ([loadPopupResources](../src/auto/text_801DE7E8_.c "[[loadPopupResources]]"))
- +0x10 `object`: object drawn with the popup
- +0x14 `state`: sound state / texture handle (popup 2 registers "zonetex.tex")
- +0x18 `callback`: replaces the default message drawing

Rows 1..3 also get extras from [drawPopupExtras](../src/auto/text_801DE7E8_.c "[[drawPopupExtras]]") (row 2 blinks a yellow
screen-space line frame). Row 8 is special: `POPUP_QUEUED`.

## The run-time queue

[pushPopup](../src/auto/text_801DE7E8_.c "[[pushPopup]]") appends a PopupEntry (arg, message, callback, object) to a
separate run-time queue `gPopupQueue` and bumps its count. Challenge and
tutorial code fills this queue: e.g. [resetChallengeTitlePopups](../src/auto/text_80160C8C_.c "[[resetChallengeTitlePopups]]") pushes one
popup per title-table entry with [drawPopupFrameAndMessage](../src/auto/text_80160C8C_.c "[[drawPopupFrameAndMessage]]") as the callback,
and the level-select menu calls the same callback directly to show a contest
head/body pair.

## Showing and closing

[showPopup](../src/auto/text_801DE7E8_.c "[[showPopup]]") raises a popup id: for `POPUP_QUEUED` it first memcpies the next
queue entry into row 8 (so the popup repeats while the queue holds entries) and
stops once the queue is empty. It then records the popup as seen in the
saved `gPopupsSeen` bitmask, stores the id in `gPopupId` and the raise time in
the `gSoundStartTimeLo/Hi` pair, and when `playSound` is set applies the
"effects_volume" option and starts the level-up sound `gPopupSound` once,
without looping. [closePopup](../src/auto/text_801DE7E8_.c "[[closePopup]]") dismisses the popup, resets the queue index
and count for row 8, and records the close time in the same pair.

## Drawing

The queued popup's callback draws the box: [drawPopupFrameAndMessage](../src/auto/text_80160C8C_.c "[[drawPopupFrameAndMessage]]") looks
up the popup's frame panels in the UI name pool (`sUiNamePool`), draws them
with [drawUiFrameArtSet](../src/auto/text_80144F40.cpp "[[drawUiFrameArtSet]]") (translucent back panel, opaque front panel),
converts the message element's anchor with [gameToScreenPosition](../src/auto/text_80144F40.cpp "[[gameToScreenPosition]]"), draws the
body message word-wrapped inside the panel width via
[drawWordWrappedText](../src/auto/text_8000DFA8_.c "[[drawWordWrappedText]]"), sets the formatted title text with [setUiText](../src/auto/text_80144F40.cpp "[[setUiText]]") and
finally draws the "continue" prompt ([drawEntryText](../src/auto/text_80144F40.cpp "[[drawEntryText]]")).

## Sounds and persistence

`gPopupSound` is the level-up chime; `gPopupSounds[4]` are rotating dash
sounds played by the popup event handler (which also re-raises popup 8 while
the queue still has entries). The seen mask persists in the ident's option
file: it is loaded at startup and [shutdownPopups](../src/auto/text_801DE7E8_.c "[[shutdownPopups]]") saves it back while
destroying the per-row objects, the sounds and the popup value file.
