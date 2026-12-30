# Career menu: the entry-list widget and its star ring

# Career menu: the entry-list widget and its star ring

The career screen is built from UI element records addressed by byte offset (the
generic animation/group fields are described in
[UI menu group screens: the fade-in / loop / fade-out driver](ui-menu-group-screens-the-fade-in-loop-fade-out-driver.md "[[page:ui-menu-group-screens-the-fade-in-loop-fade-out-driver]]")). Two of the
fields turn such a record into an *entry list*:

* `+0x60` — pointer to the child widget object that owns the entries. Its
  virtuals used here are `count()`, `get(i)`, `ready(sel)`, `isActive()`,
  `getId()`, and on an entry `active()`.
* `+0xB4 + 4*i` — one float per entry, its **fill amount**. It animates towards
  1 while the entry is active and towards 0 while it is not, so the menu can
  fade a star in or out instead of popping it.
* `+0xCD` — "list is on screen" flag, set every frame by the update function.
* `+0xCC` — previous `isActive()` of the child widget, so the activation edge
  can start a trail (`activateTrailByName` / `addAnimToWaitFor`).
* `+0x74` (`10` bytes) — the `"active/n"` counter text, `+0x7E` (`0x32` bytes)
  the selected entry's name, `+0xB0` its value.
* `+4`, `+8`, `+0xC`, `+0x10` — screen position and size of the ring's box.

## Updating the list ([updateCareerEntryList](../src/auto/text_8027E908_.c "[[updateCareerEntryList]]"))

Once the entry widget is ready (`ready(sel)` with `sel = -(record == gSelectedEntry)`)
and its trail is idle, the record's flag `+0xCD` is raised and the update
refreshes, every frame:

* the `active/n` counter (`boundedSprintf` with a 10-byte buffer),
* the selected entry's name and value, fetched through
  [getCareerManager](../src/auto/text_8027E908_.c "[[getCareerManager]]")'s lookup object (`getName(getId())`, `getValue(getId())`),
* the per-entry fill amounts: `delta = getFrameDeltaTime() / 0.5`
  (`sCareerEntryFadeSeconds`), added for active entries and subtracted for
  inactive ones, clamped to `[0, 1]` — a full fade therefore takes half a
  second. The clamp is emitted as an `fsel`, so the matched C reads as a pair of
  comparisons rather than `min`/`max`.

When `gPendingUnlockEntry` equals this record and its unlock trail has finished
(status 2), the update clears the pending entry, deactivates its trail and moves
`gSelectedEntry` to the entry whose id matches, copying the new name into the
record.

## Drawing the ring ([drawCareerIconRing](../src/auto/text_8027E908_.c "[[drawCareerIconRing]]"))

While the list is visible the draw callback places the icons on a circle
around the record's box:

* `screenToCentered` maps `+4`/`+8` to screen-centred coordinates, then the
  centre is `x + width/2`, `y - height/2` and the radius is `0.3 * width`
  (`sCareerRingRadiusScale`),
* the step between icons is 40° (`sCareerRingStepAngleFour`) when the list has
  exactly four entries and 35° (`sCareerRingStepAngleDefault`) otherwise, and
  the whole fan starts at 3π/2 (`sCareerRingBaseAngle`), i.e. at the bottom, so
  the icons are centred on that base angle,
* each icon is a 20×20 sprite drawn through the career manager's blitter
  ([getCareerManager](../src/auto/text_8027E908_.c "[[getCareerManager]]")): an inactive entry gets `star_small_empty`
  (`sEmptyStarArt`), an active one `star_small_full` (`sFullStarArt`). An active
  entry whose fill amount is not yet 1 (|fill − 1| > `s_floatEpsilon[0]`) draws
  the empty star and then blends the full star on top with alpha
  `2.0 - fill` (`sCareerRingBlendBase`), which is how the star appears to fill
  in.

Porting note: everything the ring needs is in the record, so the drawing has no
state of its own; the only inputs from outside are the manager singleton and the
two art-name blocks.
