# Popup queue, queued popups and the tutorial results banner

# Popup queue, queued popups and the tutorial results banner

The game shows tutorial/challenge messages as **popups**: fixed table rows of
`0x1C`-byte `PopupEntry`s (message id `+0x04`, argument `+0x08`, draw object
`+0x10`, draw callback `+0x18`, a seen/state byte at `+0x00`) in a global popup
table, plus a run-time **queue** for popups that must be shown one after another.

## Queuing and raising

[pushPopup](../src/auto/text_801DE7E8_.c "[[pushPopup]]") (in `text_801DE7E8_.c`) appends an entry `(argValue, message,
callback, object)` to the queue object `gPopupQueue` (entries pointer at `+0x00`,
count at `+0x04`) and bumps the count. The tutorial/challenge unit
(`text_80160C8C_.c`) uses it to queue every title of a challenge
([resetChallengeTitlePopups](../src/auto/text_80160C8C_.c "[[resetChallengeTitlePopups]]")) and the intro messages of the level-select menu.

[showPopup](../src/auto/text_801DE7E8_.c "[[showPopup]]") raises a popup by id. Id **8** (`POPUP_QUEUED`) is special: it
first copies the next entry of the run-time queue (`gPopupQueueIndex`) into row 8
of the popup table, so each confirmation reveals the next queued message. Every
raise sets the popup's bit in the saved `gPopupsSeen` mask, records the id in
`gPopupId` and the raise time (64-bit `KERNEL_GetTimeUs` pair) for the sound
logic, and optionally plays one of the four popup sounds with the
`effects_volume` option applied.

[tryShowPopup](../src/auto/text_801DE7E8_.c "[[tryShowPopup]]") only raises popups 7 and 8, and only for single-player racing
with no popup currently up, when the row is marked always-shown or its
`gPopupsSeen` bit is still clear. The tutorial code calls `tryShowPopup(8, 0)`
as the "debug mode disabled" notice.

## Dismissing

The screen-event handler in `text_801DE7E8_.c` swallows event `0x0D` (confirm)
and `0x58` while `gPopupId != 0`: it re-raises popup 8 (pulling the next queued
entry) when the queue still has entries, otherwise closes the popup, then plays
the next of the four popup sounds once, non-looping, and rotates the sound index.

## Drawing

Queue entries are drawn through a callback registered at push time.
[drawPopupFrameAndMessage](../src/auto/text_80160C8C_.c "[[drawPopupFrameAndMessage]]") is that callback for the tutorial/challenge popups:
it draws the popup's translucent back panel and opaque front panel from the
popup art set (`drawUiFrameArtSet`), converts the message element's position
with `gameToScreenPosition`, draws the body message word-wrapped inside the back
panel's width (`drawWordWrappedText` with `strFormatS`), sets the title text via
`setUiText`, and draws the "continue" prompt element. The tutorial results
banner ([drawTutorialResultsBanner](../src/auto/text_80160C8C_.c "[[drawTutorialResultsBanner]]")) follows the same element-lookup pattern
but is a HUD object instead of a queued popup: it picks pass artwork
(`Tutorial:PASSED_HEAD/BODY`) or fail artwork, and the fail body depends on the
HUD word at `+0x08` — `4` stunt, `2` crash, anything else ran out of time.

Element and message names live in the UI name pool `sUiNamePool`; the popup
frames are at pool offsets `0xC8` (back), `0xD4` (art set) and `0xE4` (front),
the message/title text elements at `0xF0`/`0xFC`, and the tutorial messages under
the `Tutorial:` key group starting at `0x4E0`.
