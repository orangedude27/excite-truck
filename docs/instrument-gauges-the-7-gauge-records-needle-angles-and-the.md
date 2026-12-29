# Instrument gauges: the 7 gauge records, needle angles and the slope record from the Chassis property

# Instrument gauges and the slope record

The car dashboard's needles come from the chassis' value file. Once the world
is up, one init step (`setupAllVehicleDashboards`, called from the
`WorldBeginCommon` sequence in `src/auto/text_801E78D8_.c`) walks the live
vehicle render objects and builds each one's instrument block:
[setupAllVehicleDashboards](../src/auto/text_801EC1D4_.c "[[setupAllVehicleDashboards]]") reads the per-racer state block once
([getRacerStateBlock](../src/auto/text_80177814_.c "[[getRacerStateBlock]]")) and then, for each non-zero slot of the car-effect-id
table `gCarEffectIdTable` (at most 8 render slots, walking stops at the first
empty slot), calls [setupVehicleDashboard](../src/auto/text_801EC1D4_.c "[[setupVehicleDashboard]]") with
`(renderObject, racerStateBlock)`. The walk returns the table entry that ended
it, i.e. always 0.

## Per-object layout

[setupVehicleDashboard](../src/auto/text_801EC1D4_.c "[[setupVehicleDashboard]]") first derives the car's value: `carValue =
racerStateBlock + renderObject->[0x34]`, stored at `renderObject->[0x3C]` and
registered with the car manager (`setCarMgrEntryValue(renderObject->[0x40],
carValue)`). It then reaches the chassis config section through
`((Property *)*(void **)(*(void **)(renderObject + 0x188) + 0x2134))->get("Chassis")`
(the label is `sChassisPropertyLabel`) — the value-file section of the chassis
(see [Value files (.val) and value tables](value-files-val-and-value-tables.md "[[page:value-files-val-and-value-tables]]")).

Into that object it writes:

- **7 gauge records**, contiguous from `+0x18C`, stride 0x54 (the last one,
  `+0x384`, is written by the *first* call in the source; the slope record
  starts exactly where the last gauge ends).
- **1 slope record** of 0x14 bytes at `+0x3D8`.

The entry names are not per-car: they are slices of the pooled string blob at
`gVehicleUiStringPool` (offsets `+0x1E4`, `+0x1F0`, `+0x20C`, `+0x218`,
`+0x22C`, `+0x23C`, `+0x250` for the gauges, `+0x1FC` for the slope; the same
blob holds the `"Chassis"`/`"boneset"` labels and this unit's format strings).
The model pool id passed with each gauge is `renderObject->[0x178]`, and each
gauge id is a small offset from `carValue` (`+0x4C`, `+0x34`, `+0x2B0`,
`+0x2AC`, `+0x2A0`, `+0x2B8`); the first call's id is instead the address of
`&sTwelvePointThree` (the `.sdata2` float 12.3). Gauge ranges come in pairs
from `.sdata2`: `sUnitFloatOne`/`sZeroPointZero` (1.0/0.0),
`sGaugeRangeFraction`/`sZeroPointZero` (0.444444/0.0), and
`sTempGaugeRangeHigh`/`sTempGaugeRangeLow` (254.778/254.222) for the two
temperature-like gauges.

## The gauge record (0x54 bytes)

`struct Gauge { int handle; float first; float last; GaugePoint points[8];
int count; int id; }`, with `struct GaugePoint { float pos; float angle; }`
([setupGaugeFromConfig](../src/auto/text_801EC1D4_.c "[[setupGaugeFromConfig]]")).

- `id` is stored first; the model handle is 0 and the function returns when
  the section has no entry with the gauge's name.
- The gauge's own entry holds two reference floats (`"%f, %f"`); a parse
  failure aborts with `"%s: bad format"`.
- `handle = createModelHandle(pool, name, -1)`.
- For `i = 0..7` it formats `name<i+1>`, stops when that entry is missing, and
  parses `"%f %f,%f"` into the point's `pos` and two raw values `v1`, `v2`
  (a bad parse aborts with `"gauge %s: bad format"`). The needle angle is
  `atan2(v1 - ref1, -(v2 - ref2))`, and the position is scaled into the range:
  `pos = pos * (rangeHigh - rangeLow) + rangeLow`.
- Fewer than 2 parsed points aborts with `"gauge %s: pair_count < 2"`;
  `first`/`last` cache the first and last point positions.

## The slope record (0x14 bytes)

[setupSlopeFromPoints](../src/auto/text_801EC1D4_.c "[[setupSlopeFromPoints]]") reads two vectors of a `Property` (labels
`sPropertyVal1Label` = `"val1"` and `sPropertyVal2Label` = `"val2"`), scales
their x by the passed `scale` and shifts it by `bias`, multiplies the y/z
components by `sInchToMeter` (0.0254, inch -> metre), then fits two straight
lines through the pair:

`{ int value; float a0; float b0; float a1; float b1; }` where
`a0 = (y2-y1)/(x2-x1)`, `b0 = y1 - a0*x1`, `a1 = (z2-z1)/(x2-x1)`,
`b1 = z1 - a1*x1`. A missing property object zeroes both ramps and the value.
