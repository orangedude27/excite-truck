# Action sequences: actseq.val and the *_ASE elements

# Action sequences: actseq.val and the *_ASE elements

Excite Truck scripts in-race showpiece moments (world morphs, camera shakes, track/surface
changes, subtitles, sound cues, triggers) as **action sequences**, loaded from the
`action_sequence_file` value file (`actseq.val`) and updated every frame. The unit lives in
`src/auto/text_801D4734_.c` (main/auto/text_801D4734_).

## Loading

[ActionSequence\_load](../src/auto/text_801D4734_.c "[[ActionSequence_load]]") fills one `ActionSequence` from a value-file node: it copies the
`name` attribute (0x14 bytes), walks the node's children and builds each one named `element`
through `createASEElement` (appended to the sequence's element list), then reads
`auto_reset`, `reset_time` (default 10 s), `trigger_resets`, `has_rumble`,
`first_active_lap` / `last_active_lap` (default -1 = unbounded). It returns 0 (with an
Abend_Log message) when the node has no `name`.

## Per-frame update

[updateActionSequence](../src/auto/text_801D4734_.c "[[updateActionSequence]]") is one frame of one sequence. While it is PLAYING it ticks every
element whose `state()` reports 2 (running) through the element's `update()` hook; when no
element is running any more it either resets all elements and goes READY again (`auto_reset`)
or ends as FINISHED. In every other state it follows the race leader's lap — the maximum
`laps` over the racer slots whose competitor id is 0x50 — and keeps the sequence READY only
while that lap lies inside `first_active_lap`..`last_active_lap`, otherwise LAP_GAP (and back
to READY when the lap window covers it again). [resetActionSequence](../src/auto/text_801D4734_.c "[[resetActionSequence]]") runs every element's
`run` hook (vtable +0x34) and marks the sequence ready.

## The element vtable

Every `*_ASE` element shares a header (type/vtable table at +0, state at +4) and a vtable
whose leading two slots are the deleting-destructor pair. Known slots: `state()` +0x18, a
test hook +0x20, `resolveLink` +0x28, `apply(mode)` +0x1C, `update()` +0x2C, `reset()` +0x30
and `run` +0x34. Element states follow the timed-cue enum (0 unset, 1 ready, 2 running,
3 finished); timed cues wait a `delay` in seconds from their start time, run for `length`
seconds and dispatch onStart/onWaiting/onRunning/onFinished hooks from the frame step.

At race start [raceStartResolveAseLinks](../src/auto/text_801D4734_.c "[[raceStartResolveAseLinks]]") → [resolveAllAseElementLinks](../src/auto/text_801D4734_.c "[[resolveAllAseElementLinks]]") →
[resolveAseElementLinks](../src/auto/text_801D4734_.c "[[resolveAseElementLinks]]") calls each element's `resolveLink` hook for every sequence in the
global list; most element types do nothing there, PhysPath_ASE caches its resolved path
pointer.

## Element classes

The class-name strings registered for `createASEElement` include: `Obstacle_ASE`,
`WorldMorph_ASE`, `PhysPath_ASE`, `CameraShake_ASE`, `TrackEffect_ASE`,
`EmbeddedTrackEffect_ASE`, `SoundEffect_ASE`, `Text_ASE`, `SurfChange_ASE`,
`EmbeddedEffect_ASE`, `RingMaster_ASE`, `Trigger_ASE` and `Lightning_ASE`. Each has a
constructor, a read-parameters method (value-file keys like `length`, `delay`, `start_t`,
`end_t`), a name accessor and state/start/update/reset methods, e.g. [initTrackEffectASE](../src/auto/text_801D4734_.c "[[initTrackEffectASE]]") /
[startTrackEffectASE](../src/auto/text_801D4734_.c "[[startTrackEffectASE]]") / [updateTrackEffectASE](../src/auto/text_801D4734_.c "[[updateTrackEffectASE]]"), [initCameraShakeASE](../src/auto/text_801D4734_.c "[[initCameraShakeASE]]"),
[initSoundEffectASE](../src/auto/text_801D4734_.c "[[initSoundEffectASE]]"); the Text_ASE subtitle cue copies its `title`/`text` into the
on-screen display buffer when triggered.

## WorldMorph_ASE

[initWorldMorphAse](../src/auto/text_801D4734_.c "[[initWorldMorphAse]]") resolves the target by the `mgroup_name` morph-group name or the
`morph_index` source-table index, reads `length`/`delay` (seconds, scaled by the 59.94 fps
constant) and the `start_t`/`end_t` blend values. [startWorldMorphAse](../src/auto/text_801D4734_.c "[[startWorldMorphAse]]") stamps the start
tick and picks the direction, [stepWorldMorphAse](../src/auto/text_801D4734_.c "[[stepWorldMorphAse]]") lerps the value over `duration` ticks
after `delay` and applies it to the morph group's weight ([applyMorphGroupWeight](../src/auto/text_801D9090_.c "[[applyMorphGroupWeight]]")) or an
audio parameter ([setMorphAudioWeight](../src/auto/text_80177814_.c "[[setMorphAudioWeight]]")), [getWorldMorphAseState](../src/auto/text_801D4734_.c "[[getWorldMorphAseState]]") reports its state, and
[restoreWorldMorphAse](../src/auto/text_801D4734_.c "[[restoreWorldMorphAse]]") / [resetWorldMorphAse](../src/auto/text_801D4734_.c "[[resetWorldMorphAse]]") put it back to ready.

## RingMaster_ASE

The ring-master showpiece. [initRingMasterASE](../src/auto/text_801D4734_.c "[[initRingMasterASE]]") installs the class vtable and clears the
state; [readRingMasterASEParams](../src/auto/text_801D4734_.c "[[readRingMasterASEParams]]") (vtable +0xC) copies the required `name` string into the
element's 0x20-byte name field (logging an error and returning 0 when it is missing), reads
the `delay` (default 0) and `length` (default -1) floats and creates the element's
`ringon.sfx` Sound via [createSoundObject](../src/auto/text_802062E8.cpp "[[createSoundObject]]"), stored at +0x38 and freed by
[releaseRingSound](../src/auto/text_801D4734_.c "[[releaseRingSound]]") on delete. [startRingMasterASE](../src/auto/text_801D4734_.c "[[startRingMasterASE]]") stamps the start time and marks the
element running; [updateRingMasterASE](../src/auto/text_801D4734_.c "[[updateRingMasterASE]]") finishes it when its remaining time goes negative or
the accumulated running time reaches the `length` limit, and fires [triggerRingMasterASE](../src/auto/text_801D4734_.c "[[triggerRingMasterASE]]")
(activate the named model entry, flag the linked target, latch the +0x34 trigger byte) once
the running time passes the limit. [resetRingMasterASE](../src/auto/text_801D4734_.c "[[resetRingMasterASE]]") deactivates the model entry,
returns the element to ready and unlatches the trigger; [getRingMasterASEState](../src/auto/text_801D4734_.c "[[getRingMasterASEState]]") reports the
state word and [isRingMasterLengthNegative](../src/auto/text_801D4734_.c "[[isRingMasterLengthNegative]]") (vtable +0x1C) reports whether `length` is
negative (an unbounded/looping cue).
