# Unit .ctors initializers and the static-destructor chain

# Unit .ctors initializers and the static-destructor chain

Many `auto` units are CodeWarrior `.ctors` modules: each has one small
initializer that runs at boot (linked through a `__declspec(section ".ctors")`
function-pointer table, as in [initGlobalBufferStatic](../src/auto/text_80009CEC_.c "[[initGlobalBufferStatic]]")).

## The registrar: fn_8000D838

[fn\_8000D838](../src/auto/text_8000D838.c "[[fn_8000D838]]") is the shared registrar used by almost every unit: it writes a
`0x31` tag byte into the record, points the record's `+4` word at the global
chain head (`lbl_8055D450`) and pushes the record onto that chain. At exit the
chained records are run (e.g. `destroyRegisteredGlobalObject` via
`__register_global_object`). A global rename of `fn_8000D838` is blocked by
the rebuild cap (it would touch 354 units, limit 50); files instead alias it
locally with `#define`s — the names seen in the tree include
`registerStaticDtorRecord`, `pushStaticDtorRecord` and
`chainStaticDtorRecord`, all expanding to `fn_8000D838`.

## The repeating initializer shape

Most unit inits follow one template (examples: [initRaceStateDefaults](../src/auto/text_80007D54_.c "[[initRaceStateDefaults]]"),
[initTrackEffectState](../src/auto/text_8000AC40_.c "[[initTrackEffectState]]"), the inits in `src/auto/text_8000C774_.c` and
`src/auto/text_8000D780_.c`):

1. `fn_8000D838(&unitDtorRecord)` — chain this unit's `.sbss` destructor record.
2. Clear a 5-word state/message table (words 0, 2, 3, 4 = 0; word 1 = `0x7B`,
   an "empty entry" type/count header also seen in `sRaceMsgTable`).
3. Write a default pair into two adjacent `.sdata` words: `0xFFFF0000` and
   `0x7F000000` (colour-like defaults; no other C code references them).

Some units extend the template: [initRaceEventMessages](../src/auto/text_8000829C_.c "[[initRaceEventMessages]]") seeds a localized
message cache from the `excite_beta_race` string blob (`sExciteBetaRaceStrings`)
with `initLocalizedMessage`, [initGlobalBufferStatic](../src/auto/text_80009CEC_.c "[[initGlobalBufferStatic]]") points a global
inline-buffer object at its own 28-byte storage and registers it for deletion,
and [initPiQuarterDefault55F7A0](../src/auto/text_80297D30_.c "[[initPiQuarterDefault55F7A0]]") registers its record and then seeds the
shared `s_piQuarter` global with the `.sdata2` constant pi/4.

The race-event unit around these inits parses the `excite_beta_race` config
into `gRaceEvents` (see [loadRaceEventTable](../src/auto/text_80007D94_.c "[[loadRaceEventTable]]") and the race-event subsystem
functions in `src/auto/text_80007D94_.c`).
