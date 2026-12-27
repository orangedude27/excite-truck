# Vehicle wave/tint draw: per-pass colored and pulsing vehicle draws

# Vehicle wave/tint draw

Vehicles drawn for the *other* render pass (the per-player effect pass) get a special
"wave" look instead of their normal colors: a freshly randomized tint color and a
pulsing global scale. The effect is applied around each draw call by a
save/modify/restore pair.

## The pair

- [beginCarWaveDraw](../src/auto/text_802A9F30_.c "[[beginCarWaveDraw]]") (`carIndex`) — begin one car's wave draw:
  1. If the frame delta is meaningful (|dt| > `s_floatEpsilon`), randomize the
     car's effect-entry tint color (`entry+0xE8`, packed 0xFFBBGGRR, each channel
     from `randomIntInRange`) — so the tint flickers per frame.
  2. Advance the wave phase stored at `entry+0xE4`: if it exceeds `sEffectHalf`
     reseed it randomly in [`sWaveScaleMin`, `sWaveScaleMax`], otherwise add
     `sWavePhaseStep * dt`.
  3. Compute the wave scale from the car's angle (`car+0x4C`, or `sFixedWaveAngle`
     when `gUseFixedWaveAngle`): the wave is active only while the wrapped angle
     (`fmod(angle, sWaveAnglePeriod)`) is past `sWavePhaseStep` and the angle is
     under `sWaveAngleMax`; `waveScale = sWaveScaleFactor * phase - waveOffset`
     (waveOffset adds a random jitter when the frame delta is meaningful).
  4. Save the current draw state into the single shared slot
     `gSavedTintDrawState[0..3]` (model color, then view scale start/end/rate) and
     `gSavedScaleOnFlag`, turn the global scale on (`setViewRangeEnabled(1)`) and
     set the range (`waveScale` … `waveScale + sTintScaleRange` (1000.0f), rate 1.0)
     via `setViewScaleRange`.
- [endWaveDraw](../src/auto/text_802A9F30_.c "[[endWaveDraw]]") — restore model color, the saved scale range and the
  scale-enabled flag. Identical to [endCarTintDraw](../src/auto/text_802A9F30_.c "[[endCarTintDraw]]"); both undo
  [beginCarTintDraw](../src/auto/text_802A9F30_.c "[[beginCarTintDraw]]") / `beginCarWaveDraw`. The slot is shared, so only one
  tinted draw may be open at a time.

## Who calls it

[drawVehiclesForPass](../src/auto/text_801EC1D4_.c "[[drawVehiclesForPass]]") walks the `gCarEffectIdTable` vehicle list for one pass.
For each vehicle whose pass group ([getVehicleEffectPassGroup](../src/auto/text_801EC1D4_.c "[[getVehicleEffectPassGroup]]")) is neither the
current pass nor 0, it wraps the draw in
`if (vehicleGroup != 0) beginCarWaveDraw(*((int *)(vehicle + 0x40))); ... endWaveDraw();`
— around the model update, the parts draw, the wheels draw, and finally the
player's vehicle. `vehicle+0x40` is the car index into the effect-entry array
(`gCarEffectEntries`, stride 0x108), whose per-car entries also drive the
stunt-car particle system ([updateStuntCarEffects](../src/auto/text_802A9F30_.c "[[updateStuntCarEffects]]"), [drawCarEffects](../src/auto/text_802A9F30_.c "[[drawCarEffects]]")).

## Constants (`.sdata2`)

`sTintScaleRange` = 1000.0f (how far above the scale the ramp goes), `sUnity` =
1.0f, `sEffectHalf` = 0.5f, plus the wave tuning floats `sWaveAngleMax`,
`sWavePhaseStep`, `sWaveScaleMax`, `sWaveScaleMin`, `sFixedWaveAngle`,
`sWaveAmplitude`, `sWaveScaleFactor` and the double `sWaveAnglePeriod`.
