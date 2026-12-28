# Credits sequence: credits.val pages, items and the firetext typewriter

The credits are one `credits.bik` movie with a `.val`-driven page of animated entries drawn
over it.  All of it sits in `src/auto/text_80263F30_.c`.

## Entry point

[startCredits](../src/auto/text_80263F30_.c "[[startCredits]]") is the whole sequence in one function.  It stores its `skip` argument in the
global skip byte `creditsSkipFlag` (declared in this file; set while the credits may be
skipped), remembers the current song and switches to song 1, fades the screen out when asked
([requestCreditsFadeOut](../src/auto/text_80263F30_.c "[[requestCreditsFadeOut]]")), opens `"credits.val"` with `getQuietValueFile`, pushes the movie
with `queueSingleMovieByName(creditsMovieName)` (any failure is fatal: `"credits: failed to
push my movie (%s) onto the stack!"`), builds the page object ([buildCreditsPage](../src/auto/text_80263F30_.c "[[buildCreditsPage]]")) and the
timer object ([initCreditsObject](../src/auto/text_80263F30_.c "[[initCreditsObject]]")), then walks the `.val` list: every entry whose `getName()`
is `"credits_page"` is handed to [showCreditsPage](../src/auto/text_80263F30_.c "[[showCreditsPage]]"), and the walk goes on for as long as that
returns true.  Afterwards it stops the music, fades out again, pops the movie, releases the
value file and destroys the page and timer objects, then restores the song and (optionally)
fades back in.

The strings this file uses are a flat table in `.data` at the symbol `creditsStringTable`
(`"credits.bik"`, `"cred_fire.art"`, …), followed at `+0x2C` by the 15-word float descriptor
`creditsBlockDesc1`.

## A page item is 0x14 bytes

Every entry of a page is a 0x14-byte descriptor, the same layout `CreditsItem` declares:

| offset | meaning |
| --- | --- |
| `+0x00` | interface/vtable pointer, `0` for reference items.  For type 3 items this word is the `name` string. |
| `+0x04` | item type word (see below) |
| `+0x08` | referenced object (or the `text` string of a type 3 item) |
| `+0x0C`, `+0x10` | spare words, cleared |

Item types seen in this file: `0x7B` = placeholder ("nothing yet"), `3` = plain string (words are
`name`/`text`), `5` = reference to a constructed credits object (`CREDITS_ITEM_REF`), `8` =
callback item whose `+0x08` slot holds a callback and whose `+0x0C` slot holds its update phase
([initCreditsCallbackItem](../src/auto/text_80263F30_.c "[[initCreditsCallbackItem]]")).

Every slot of the item array starts life as a `0x7B` placeholder: the array's element
constructor [initCreditsPageItem](../src/auto/text_80263F30_.c "[[initCreditsPageItem]]") fills each descriptor with the `"empty name"` pointer
(`creditsEmptyName`) at `+0x00`, type `0x7B` at `+0x04` and zeroed `+0x08`/`+0x0C`/`+0x10`
words, so a slot that no `.val` entry fills in still has a valid item type.  The real
constructors ([Credits\_BuildItem](../src/auto/text_80263F30_.c "[[Credits_BuildItem]]") and the four fixed items below) overwrite it.

## Building the page

[showCreditsPage](../src/auto/text_80263F30_.c "[[showCreditsPage]]") receives one `"credits_page"` entry.  It counts the entries named
`"item"` (`creditsItemEntryName`), allocates an array of `count + 5` descriptors (array tag
`creditsPageItemsTag` = `"credits_page_items"`, stride 0x14, element constructor
[initCreditsPageItem](../src/auto/text_80263F30_.c "[[initCreditsPageItem]]")), fills the first `count` of them with [Credits\_BuildItem](../src/auto/text_80263F30_.c "[[Credits_BuildItem]]"), then
appends four fixed items: the callback item, an item referencing the particle effect
([initCreditsEffectItem](../src/auto/text_80263F30_.c "[[initCreditsEffectItem]]")), an item referencing the current credits object ([initCreditsRefItem](../src/auto/text_80263F30_.c "[[initCreditsRefItem]]"))
and the `"QuitHotkey"` handler ([initQuitHotkeyCreditsItem](../src/auto/text_80263F30_.c "[[initQuitHotkeyCreditsItem]]")).  It then runs the page dialog
with `runDescriptorUiFlow`, passing the `"layout"` index (`creditsLayoutEntryName`) of the value
list and the item array, and with `aCreditsValName` (`"a_credits.val"`) as the dialog's own file.
When the dialog returns it frees the array and walks the global registry `creditsItemList`
(`{ void **items; int count; }`) destroying every object registered there, then clears the
count.  The return value is 1 for every dialog result except -1 (cancelled).

### Item constructors and .val properties

[Credits\_BuildItem](../src/auto/text_80263F30_.c "[[Credits_BuildItem]]") reads the entry's `"type"` property (`propKey_type`) and dispatches:

* `"string"` (`propKey_string`) → type 3 item: `+0x00` = `"name"` (`propKey_name`), `+0x08` =
  `"text"` (`propKey_text`), `+0x0C` = 0.
* `"firetext"` → allocates a 0xbc-byte line object ([initCreditsFiretextItem](../src/auto/text_80263F30_.c "[[initCreditsFiretextItem]]")), registers it,
  then fills it from `"text"`, `"style"` (font id, `propKey_style`) and `"timer"` (start time,
  `propKey_timer`) with [fillFiretextCreditsItem](../src/auto/text_80263F30_.c "[[fillFiretextCreditsItem]]").
* `"extra_delay"` → allocates a 0x20-byte delay object ([initCreditsExtraDelayItem](../src/auto/text_80263F30_.c "[[initCreditsExtraDelayItem]]")) and
  stores `"timer"` as its delay ([setCreditsExtraDelay](../src/auto/text_80263F30_.c "[[setCreditsExtraDelay]]")).
* `"allow_keys"` → allocates a 0x24-byte key object (`"KeyEnabler"`), registered the same way.

Any other type is fatal: `"ValTable_UIDialogMapping: can't handle item type '%s'"`.  The
`"firetext"`, `"extra_delay"` and `"allow_keys"` items are registered in `creditsItemList`
before they are stored in the page item, which is what the cleanup walk above frees.

## Firetext: the typewriter lines

A firetext item is the `FireText` struct: font/style id at `+0x18`, the line copied into a
0x96-character NUL-terminated buffer at `+0x1C`, `strlen` of it at `+0xB4`, and the credits
clock value the line starts at `+0xB8`.  [FireTextDraw](../src/auto/text_80263F30_.c "[[FireTextDraw]]") is the line's draw method: it types the
line out at 30 characters a second from its start time, temporarily NUL-terminating the string at
the character reached so that `UIStyle_getTextBounds` measures only the visible part, shifts the
anchor back by the width still hidden (the whole width for a right-aligned text object, half for
a centred one) so the line keeps its place while it grows, and draws it with `fn_8022BD40`.
Until the whole line is up it also calls [emitCreditsSparks](../src/auto/text_80263F30_.c "[[emitCreditsSparks]]") at the character being typed.

The characters-per-second and spark-step constants are the `.sdata2` floats
`firetextCharsPerSecond` (30) and `firetextSparkStep` (10).

## The credits clock

[initCreditsObject](../src/auto/text_80263F30_.c "[[initCreditsObject]]") builds the timer object (vtable `creditsTimerVtable`, state word cleared
at `+0x14`) and publishes it as `sCreditsObject`.  On that object `+0x18` is a gate, `+0x1C` a
countdown and `+0x20` the credits clock:

* [updateCreditsTimer](../src/auto/text_80263F30_.c "[[updateCreditsTimer]]") decays gate and countdown by the frame delta (clamped at 0); when the
  countdown reaches zero it requests fade result 0 and skips the next speaker refresh, and while
  the gate is open it accumulates the frame delta into the clock.
* [creditsGateIsOpen](../src/auto/text_80263F30_.c "[[creditsGateIsOpen]]") is `|gate| <= epsilon`, and [getCreditsClock](../src/auto/text_80263F30_.c "[[getCreditsClock]]") returns the clock while
  the gate is open and -1 (`creditsClosedSentinel`) while it is not — the firetext lines
  therefore only type out while the page is actually shown.
* [syncCreditsObjectTimer](../src/auto/text_80263F30_.c "[[syncCreditsObjectTimer]]") copies the shared float `sCreditsTimer` into the countdown.

Two timer-like items use that shared float: the extra-delay item saves it at `+0x1C` and loads
its own delay into it ([armExtraDelayTimer](../src/auto/text_80263F30_.c "[[armExtraDelayTimer]]"), undone by [restoreExtraDelayTimer](../src/auto/text_80263F30_.c "[[restoreExtraDelayTimer]]")), and the
countdown item keeps a start value at `+0x1C` and the running countdown at `+0x18`, with a done
byte at `+0x20` ([setCreditsCountdownStartValue](../src/auto/text_80263F30_.c "[[setCreditsCountdownStartValue]]"), [resetCreditsCountdownItem](../src/auto/text_80263F30_.c "[[resetCreditsCountdownItem]]"),
[updateCreditsCountdownItem](../src/auto/text_80263F30_.c "[[updateCreditsCountdownItem]]")).

## The page object and its particles

[buildCreditsPage](../src/auto/text_80263F30_.c "[[buildCreditsPage]]") builds the page object from two 15-word descriptors: it installs the vtable
`creditsPageVtable`, copies the descriptor `creditsBlockDesc0` into `+0x18`, looks its art set
up with `ArtSetGet`, allocates a particle pool (`operatorNewArray`, 0x20 bytes per particle, tag
`dsaBufTag` = `"dsa_buf"`), and repeats that for the second descriptor `creditsBlockDesc1` at
`+0x78`.  Each block also gets reciprocal rate/alpha scales.  The object is published as
`gCurrentCreditsPage`, which is what [getActiveCreditsEffect](../src/auto/text_80263F30_.c "[[getActiveCreditsEffect]]") returns and what the spark
emitters read.

[updateCreditsParticles](../src/auto/text_80263F30_.c "[[updateCreditsParticles]]") advances both emitters: particles lose life, dead ones are replaced
by the last live one, and the rest integrate velocity with the block's gravity.
[emitCreditsSparks](../src/auto/text_80263F30_.c "[[emitCreditsSparks]]") spawns them: it converts a screen position to centred coordinates and,
whenever a block's rate accumulator passes 1.0 (`sCreditsOne`), pushes a particle with random
angle, speed, scale and art-set texture (all from RNG slot 6) about 10 pixels into the character
being typed; the second block is offset by `creditsSparkYOffset`.  [drawCreditsParticles](../src/auto/text_80263F30_.c "[[drawCreditsParticles]]") draws
both pools with `drawArtPictureRotated`, fading alpha with each particle's remaining life.

## Fades and skipping

Both fades are ordinary two-entry descriptor UI flows built on the stack and run modally with
`runDescriptorUiFlow` over the 5-word `uiFlowFooter` footer:

* [requestCreditsFadeOut](../src/auto/text_80263F30_.c "[[requestCreditsFadeOut]]") activates the `"fade_out"` trail ([registerFadeOutTrail](../src/auto/text_80263F30_.c "[[registerFadeOutTrail]]")) over the
  `credits_fade` descriptor `sCreditsFadeOutDescriptor`, and its second entry
  [checkFadeOutTrailDone](../src/auto/text_80263F30_.c "[[checkFadeOutTrailDone]]") reports the fade as finished once the trail manager says the trail
  has status 2.
* [startFadeIn](../src/auto/text_80263F30_.c "[[startFadeIn]]") does the same with the `"fade_in"` trail over the descriptor `fadeInDescriptor`
  ([startFadeInTrail](../src/auto/text_80263F30_.c "[[startFadeInTrail]]"), [updateFadeInTrail](../src/auto/text_80263F30_.c "[[updateFadeInTrail]]")).

Skipping is two predicates: [creditsAdvanceRequested](../src/auto/text_80263F30_.c "[[creditsAdvanceRequested]]") is true when the current credits object's
`+0x20` byte is set or `creditsSkipFlag` is non-zero, and [handleCreditsSkip](../src/auto/text_80263F30_.c "[[handleCreditsSkip]]") turns that into
`requestFade(-1)` plus "handled" or, if the credits may not be skipped, suppresses the UI key
sound and reports 0.
