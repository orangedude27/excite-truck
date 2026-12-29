# Input bindings and control values: the 0x18-byte table, control descriptors and getInputValue

# Input bindings and control values

The game's own input layer (behind the Revolution SDK's WPAD/KPAD) lives in the auto unit
`src/auto/text_801A75B4_`. It answers one question for the rest of the game: *how far has the
control described by this descriptor been pushed this frame?* Everything below is matched C in that
unit unless said otherwise.

## The binding table: 122 entries of 0x18 bytes

The table is built into `.data` at `lbl_803342D0` with `NUM_INPUT_BINDINGS` (122) `InputBinding`
records of 0x18 bytes each: `name` (display text, e.g. "Joy AX+") at +0x00, `id` (internal name,
e.g. "JoyAXPlus") at +0x04, `type` (1..6) at +0x08, `value` (key code / axis / bit) at +0x0C, a
per-key byte at +0x10 and an `enabled` byte at +0x14.

[initInputBindings](../src/auto/text_801A75B4_.c "[[initInputBindings]]") is the "make sure the table is ready" call, and every lookup starts with it.
The first time, it fills the per-key byte of the 38 keyboard bindings (entries 73..110) by asking
`getKeyHistorySlotStub` about each entry's HID usage ID; in this build that helper is a stub
returning 0, so all 38 flags stay clear. It then publishes the base pointer (`lbl_8055E5CC`) and the
count (`lbl_8055E5D0`). [getMaxControlBindingIndex](../src/auto/text_801A75B4_.c "[[getMaxControlBindingIndex]]") only performs that call and returns 0x15, the
highest valid index into the separate 22-entry name-mapping table `gControlBindingTable`
([findControlBindingByName](../src/auto/text_801A75B4_.c "[[findControlBindingByName]]") walks that one, 0x15 entries of 8 bytes: name + display text).

## Binding types

`type` is the kind of control, and `value` is interpreted per type ([getInputValue](../src/auto/text_801A75B4_.c "[[getInputValue]]"),
[controlExists](../src/auto/text_801A75B4_.c "[[controlExists]]"), [copyInputBinding](../src/auto/text_801A75B4_.c "[[copyInputBinding]]")):

- **1 — keyboard key.** `value` is a HID usage ID (`HID_KEY_A` = 0x04 ... `HID_KEY_BACKTICK` =
  0x35). `getInputValue` reads it through `isKeyPressed`, and returns 0 while
  `gKeyboardInputDisabledFlag` is set; [reenableKeyboardInput](../src/auto/text_801A75B4_.c "[[reenableKeyboardInput]]") clears that flag (session start
  and end).
- **2 — pad analog axis.** `value` 0..15 are the eight axis floats of the device record read as
  signed halves (`-axis` for even values, `+axis` for odd), 16..23 are the same axes remapped as
  `0.5 * (1 - axis)` and 24..31 as `0.5 * (1 + axis)` — the trigger/steering form.
- **3 — pad per-axis button bytes** at +0x20 of the device record, `value` < 0x20: non-zero means
  full travel.
- **4 — pad button bitmask word** at +0x40: `word & value` means pressed.
- **5 — pointer axes**: the same signed/remapped forms as type 2 but read from `sPointerState`
  (f32 x at +0x00, f32 y at +0x04).
- **6 — pointer buttons**: the three flag bytes `sPointerState[8..10]` (left, right, middle-ish;
  the switch in `getInputValue` tests slot 0, then 2, then 1).

`isSupportedBindingType` reports which types exist at all (mask `0x2D` = types 1, 3, 4, 6).

## Control descriptors

A "control" is a three-int descriptor `{ type, deviceIndex, axisOrButton }`. [controlExists](../src/auto/text_801A75B4_.c "[[controlExists]]")
answers whether that device actually has the control: types 3 and 4 test the presence masks at
+0x44 (axis mask) and +0x48 (button mask) of the device's 0x64-byte record — type 4 tests bit 15 of
the axis mask; type 2 maps each axis code to one bit of the axis mask and calls `Abend_Panic` on an
unknown axis; type 1 (keyboard) and anything else is "present" without a device check.
[getInputValue](../src/auto/text_801A75B4_.c "[[getInputValue]]") calls it first, so a control the device lacks reads 0.

Each of the four devices owns one 0x64-byte record in `gControllerConfig`: 8 floats of axis values
(+0x00), 0x20 button flag bytes (+0x20), 8 words (+0x40 — the +0x40 word is the button bitmask),
then the presence masks. The eight floats are *not* raw stick values: `updatePointerState` and
`resetInputState` reload the records from `copyPointerStateRecord` and `memset`, so the analog types
see whatever the device layer left there.

Digital answers are the `.sdata2` constants `lbl_8056246C` (1.0) and `lbl_80562458` (0.0), and
analog answers are clamped at 0 — `getInputValue` says so in its returns, and its case tables
return `lbl_80562468 * (lbl_8056246C -/+ axis)`, i.e. 0.5 * (1 -/+ axis).

## Pressed, and pressed once

[isControlValuePressed](../src/auto/text_801A75B4_.c "[[isControlValuePressed]]") is `getInputValue() > inputPressThreshold` (0.2 of travel). The control
descriptor is not passed as an argument in the source shape: the C is written as an argument-less
call, because the original passes the spec in r3 by convention — read it as
`isControlValuePressed(spec)`.

[inputPressedOnce](../src/auto/text_801A75B4_.c "[[inputPressedOnce]]") is the rising-edge latch used for "press" events: for types 1..6 it returns 1
the first time `isControlValuePressed` is true and sets the byte at +0xC of the descriptor; it
clears that byte and returns 0 once the control drops back.

## Current and previous input state

The unit keeps two 4-entry copies of the per-device rows (`sCurrControllerRows`,
`sPrevControllerRows`, 0x64 bytes per entry) plus two pointer copies (`sCurrPointerCopy`,
`sPrevPointerCopy`: x, y and the three button bytes). [resetInputState](../src/auto/text_801A75B4_.c "[[resetInputState]]") is the reset/sync used
before a dialog opens: zero the pointer copy, call [updatePointerState](../src/auto/text_801A75B4_.c "[[updatePointerState]]") (twice in the source — it
is what the original does), then copy the current rows and pointer copy over the previous ones so
the next poll cannot see a stale edge. `updatePointerState(reload)` re-reads the pointer every call
and, when asked, clears and reloads all four device records through `copyPointerStateRecord`, then
stores x/y normalized to -1..1 by half the screen size (640x480) plus three button bits in
`sPointerState`.

Two still-unmatched helpers in the same unit (0x801A85E8 and 0x801A8A10, both 0x428 bytes) use
these copies to evaluate a control *as of the previous frame*: they snapshot the device record,
write the previous row (or the previous pointer copy) into it, call `getInputValue` /
`isControlValuePressed`, and restore the snapshot. That is how "was it already held last frame"
is answered without a second input buffer.

## Where the options UI touches it

- [loadControlBinding](../src/auto/text_801A75B4_.c "[[loadControlBinding]]") turns a key spec into its display name with `getInputBindingName`, writes
  it into the options entry (`LoadStringOption`) and resolves the name back into the spec.
- [saveControlBindingByName](../src/auto/text_801A75B4_.c "[[saveControlBindingByName]]") / [saveControlBindingOption](../src/auto/text_801A75B4_.c "[[saveControlBindingOption]]") do the reverse: resolve the display
  name with [findInputBindingByName](../src/auto/text_801A75B4_.c "[[findInputBindingByName]]") into a local `{type, value}` record and store its text.
- [writeControlBindingText](../src/auto/text_801A75B4_.c "[[writeControlBindingText]]") produces the text a key-binding widget shows: the name-to-text
  mapping for the binding's display name if `gControlBindingTable` has it, else the binding's `id`
  string (or the inline name at +0x10 when the id pointer is null), else "Unknown"
  (`lbl_8055A850`).
- [findInputBinding](../src/auto/text_801A75B4_.c "[[findInputBinding]]") resolves a `{type, value}` spec back to its table entry (comparing `value`
  as a byte for type 1, as a word for 2..6) and [copyInputBinding](../src/auto/text_801A75B4_.c "[[copyInputBinding]]") snapshots an entry's
  type/value into such a spec.
