# KPAD: Wii Remote pointer and accelerometer input

# KPAD: Wii Remote pointer and accelerometer input

KPAD is the Revolution SDK layer between WPAD (raw Wii Remote sampling) and the game: it turns raw
button/IR/accelerometer samples into the per-frame `KPADStatus` that game code reads. This is SDK
code, not game code, but excite-truck's copy is the 2006 release linked into the same image, so its
tuning constants and struct layouts are part of the ROM.

## Where the code is

- `main/revolution/KPAD/KPAD` ([KPADSetSensorHeight](../src/revolution/KPAD/KPAD.c "[[KPADSetSensorHeight]]")), `KPADReset` ([reset\_kpad](../src/revolution/KPAD/KPADReset.c "[[reset_kpad]]")),
  `KPADAcc` ([read\_kpad\_acc](../src/revolution/KPAD/KPADAcc.c "[[read_kpad_acc]]") and its filters) and `KPADSampling` ([KPADiSamplingCallback](../src/revolution/KPAD/KPADSampling.c "[[KPADiSamplingCallback]]")) are
  rebuilt as readable units; every function in them matches.
- The rest of the library is still in the auto unit `src/auto/text_800466B4.c`: [KPADInit](../src/auto/text_800466B4.c "[[KPADInit]]"),
  [KPADRead](../src/auto/text_800466B4.c "[[KPADRead]]"), [read\_kpad\_dpd](../src/auto/text_800466B4.c "[[read_kpad_dpd]]"), [read\_kpad\_stick](../src/auto/text_800466B4.c "[[read_kpad_stick]]"), [calc\_dpd\_variable](../src/auto/text_800466B4.c "[[calc_dpd_variable]]"),
  [select\_1obj\_continue\_head](../src/auto/text_800466B4.c "[[select_1obj_continue_head]]"), [select\_2obj\_first](../src/auto/text_800466B4.c "[[select_2obj_first]]"), [select\_2obj\_continue](../src/auto/text_800466B4.c "[[select_2obj_continue]]") and
  [clamp\_stick\_cross](../src/auto/text_800466B4.c "[[clamp_stick_cross]]"). It is annotated but still written in offset form.
- `src/review_KPAD.c` plus `src/review_kpad.h` / `src/review___kpad.h` are a full, named
  reconstruction of the SDK's KPAD source kept for reference; they are **not** a build unit.

## State: one 0x400-byte record per channel

All channels live in the four `KPADInsideStatus` records at `lbl_8037C808` (stride 0x400; the
layout is named in `include/revolution/KPAD/__KPAD.h`):

- 0x000 `KPADStatus status` — what the game reads back (buttons, pointer `pos`/`vec`, `horizon`,
  `acc`, `dist`, extension state).
- 0x088..0x0A4 play radii and sensitivities. Every filtered quantity is pulled toward its new value
  by a factor that grows as `deviation / play_radius` (cubed: `t*t*t*t` with the sensitivity) — one
  filter shape reused for position, distance, acceleration and the horizons.
- 0x0A8 `dist_org`, 0x0AC/0x0B4/0x0BC the reference vectors (`accXY_nrm_hori`, `sec_nrm_hori`,
  `center_org`) and 0x0C4 `dpd2pos_scale`.
- 0x0C8 `kobj_sample[4]` (IR objects WPAD reported this sample) and 0x0F8 `kobj_regular[2]` (the
  pair KPAD actually uses), each a centre plus one word of flags.
- 0x110 `valid_objs`, 0x112 `repeat_count`, 0x114 `active_chan` (holds `chan - 4` while no device is
  attached, so it stays negative but still names the channel it watches).
- 0x3A0/0x3A4/0x3AC/0x3B0 the IR pair geometry (`sec_length`, `sec_nrm`, `sec_dist`,
  `trust_sec_length`), 0x3C8 `acc_horizon`, and at 0x3EC the sampling bookkeeping
  (`is_dpd_enabled`, `sampling_pending`, `sampling_restart`, `dpd_ctrl_callback`,
  `data_format_failed`).

## Initialisation and device changes

[KPADInit](../src/auto/text_800466B4.c "[[KPADInit]]") returns immediately unless `wudGetStatusThunk() == 3` (WPAD not ready). Otherwise, for
each of the four channels it sets `dev_type = 0xFD` (not found), `active_chan = i - 4`, the
reference vectors, the button-repeat registers (0x9C40 = 40000 us delay, pulse 0) and
`kp_err_dist_max = 1.0f + WPADGetDpdSensitivity()`; then it derives the shared tuning values from
the pooled literals (the two `1 / (1 -+ speed)` reciprocals, the squared horizon-circle radius, and
`kp_dist_vv1 = kp_err_dist_min = IR dot interval / tan 21 deg`, the value KPAD divides by a pair's
distance to get its normalised length), calls [reset\_kpad](../src/revolution/KPAD/KPADReset.c "[[reset_kpad]]") on each channel and registers the
library version.

[reset\_kpad](../src/revolution/KPAD/KPADReset.c "[[reset_kpad]]") writes the neutral state: zero pointer/stick vectors, `horizon = (1, 0)`,
`acc = (0, -1, 0)`, `acc_value = 1`, `sec_length = trust_sec_length = kp_dist_vv1 / sec_dist`, the
horizon-circle counter back to 100 frames, every IR object flagged unusable and
`last_read_index = -1`; it probes the remote (stopping its motor) and clears the extension fields of
whichever device type is attached. It runs at init and whenever a device appears, disappears or
changes.

When WPAD reports a new device, [KPADiSamplingCallback](../src/revolution/KPAD/KPADSampling.c "[[KPADiSamplingCallback]]") chooses the WPAD data format
(`WPAD_FMT_CORE_BTN_ACC`, `WPAD_FMT_FS_BTN_ACC`, `WPAD_FMT_CLASSIC_BTN_ACC`; device types 251, 252
and 255 are treated as a core remote, 253 is ignored), records `data_format_failed` when
`WPADSetDataFormat` returns -2, notifies `dpd_ctrl_callback` once with interrupts disabled, sets
`sampling_restart`, and finally points WPAD's auto-sampling buffer at this channel's 12-entry ring
with `WPADSetAutoSamplingBuf(chan, kp + 0x118, 12)`.

## Reading a frame: KPADRead

[KPADRead](../src/auto/text_800466B4.c "[[KPADRead]]") first makes every output sample start from the current `dev_type`, then calls
[read\_kpad\_stick](../src/auto/text_800466B4.c "[[read_kpad_stick]]") (which also probes the device and can reset the channel). It takes the 12-entry
ring's newest index from WPAD, walks the entries that arrived since `last_index`, and for each one
calls [read\_kpad\_acc](../src/revolution/KPAD/KPADAcc.c "[[read_kpad_acc]]") and [read\_kpad\_dpd](../src/auto/text_800466B4.c "[[read_kpad_dpd]]") (plus [clamp\_stick\_cross](../src/auto/text_800466B4.c "[[clamp_stick_cross]]") for FreeStyle and
Classic) — one iteration per arrived sample, so a slow frame replays every sample instead of
dropping input. It then runs the horizon check for the device type and finally fills the remaining
requested samples' `hold` / `trig` / `release` from the last state.

## Pointer (DPD) processing

- [select\_1obj\_continue\_head](../src/auto/text_800466B4.c "[[select_1obj_continue_head]]") converts the four raw IR objects into normalised centres: each
  coordinate is `raw * 1/512` minus the object's reference offset, and an object whose status word
  is zero is flagged unusable (`error_fg = -1`).
- Objects outside the tracked window (`kobj_frame_min` / `kobj_frame_max`) are flagged; the ones
  with `error_fg == 0` form candidate pairs.
- [select\_2obj\_first](../src/auto/text_800466B4.c "[[select_2obj_first]]") and [select\_2obj\_continue](../src/auto/text_800466B4.c "[[select_2obj_continue]]") score the candidates: a pair is rejected when
  its distance is below `kp_err_dist_min` or above `kp_err_dist_max`, and the score must reach
  `kp_err_first_inpr` / `kp_err_next_inpr` (0.9) to be accepted, with a continuing pair preferred
  for being the same two dots as the previous sample. The winner is stored in `kobj_regular`.
- The pair's normal is rotated by the current accelerometer horizon and its length taken as
  `kp_dist_vv1 / sec_dist`; the other regular object is synthesised from the first one plus that
  vector, so a single visible dot still yields a stable pair.
- [calc\_dpd\_variable](../src/auto/text_800466B4.c "[[calc_dpd_variable]]") derives the published pointer values from the pair: `pos` is the pair centre
  projected on the sensor axes and scaled by `dpd2pos_scale`, after which `vec`, `speed`,
  `horizon`/`hori_vec` and `dist`/`dist_vec`/`dist_speed` come out of the shared filter shape with
  the position and distance play radii and sensitivities.

## Accelerometer processing

[read\_kpad\_acc](../src/revolution/KPAD/KPADAcc.c "[[read_kpad_acc]]") asks WPAD for each device's 1G gravity units (`WPADGetAccGravityUnit`, core
default 256 per axis) and turns them into per-axis g-scales (`1.0 / units`, defaulting to 0.01 for
the core remote and 0.005 for the FreeStyle accelerometer). Raw axes are negated/axis-swapped into
`hard_acc` (X = -accX, Y = -accZ, Z = accY) and clamped to 3.4 g (core) or 2.1 g (FreeStyle). It then
filters `status.acc` per axis with the same radius/sensitivity shape, computes `acc_value` and
`acc_speed`, runs the vertical and horizon filters, and repeats it all for the FreeStyle's extension
accelerometer.

The vertical filter keeps the reported "head" vector: it normalises `hard_acc` in the horizontal
plane, projects it on the reference `accXY_nrm_hori`, blends with power 0.05 and renormalises; a
`mag >= 2 g` reading is discarded and one above 1 g is folded back as `2 g - mag`. The horizon circle
is smoothed with factor 0.06, and while the horizon stays within its radius (squared radius
`kp_ah_circle_radius^2`) the frame counter counts down from 100 — any excursion restores it to 100.
That counter is how KPAD decides a pointer/accelerometer horizon has settled.

## Tuning values and where they live

The SDK keeps its tuning in `.sdata`/`.sbss`, so the rebuilt units alias those addresses to
meaningful names (the symbols themselves cannot be renamed while they are declared in the shared
private header of `revolution/KPAD`, whose edits would rebuild 60 units):

- `kp_zero_vec2` (`lbl_8055D988`, a `.sbss` Vec2 of zeros) — "no pointer motion".
- `kp_dist_vv1` (`lbl_8055D990`) — IR dot interval / tan 21 deg, computed by [KPADInit](../src/auto/text_800466B4.c "[[KPADInit]]").
- `kp_ah_circle_ct_init` (`lbl_80558EB0`, u16 100) — frames the accelerometer horizon may stay
  inside the circle before it counts as settled.
- `kp_err_dist_max` (`lbl_80558EB8`) — also recomputed per read by [KPADRead](../src/auto/text_800466B4.c "[[KPADRead]]") as
  `1.0 + WPADGetDpdSensitivity()`.
- `kp_rm_acc_max` (3.4) and `kp_fs_acc_max` (2.1) — the two accelerometer clamps.

The literal pool is shared with the rest of the game, so a value such as `1.0f` may come from
`lbl_80560BE4` rather than from this unit's own `.sdata2`, which is why the same aliases appear in
both `KPADAcc.c` and `text_800466B4.c`.
