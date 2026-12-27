# PSSystem scene callback and racing-line loading

# PSSystem scene callback and racing-line loading

The title/track screen's PSSystem code region builds one global **scene-callback
singleton** that drives per-frame callbacks for the racing-line display, and loads
the racing-line ("ideal line") resources it needs.

## Configuring the singleton

[installSceneCallbackSingleton](../src/auto/text_80156188.cpp "[[installSceneCallbackSingleton]]") (in `src/auto/text_80156188.cpp`) does the whole
setup:

1. Allocates a line **helper** object (8 bytes, vtable `lbl_8032E46C` — the same
   vtable as the `PSSystem::SeqHeap` family) and fills it with the racing-line id
   of the track's centerline path; panics (`Abend_Panic`) if the load fails.
2. Gets the contest **param table** manager via [getContestParamTable](../src/auto/text_80156188.cpp "[[getContestParamTable]]") (slot index
   from `*getSceneState()`, record via `getContestSlotEntry`, object at +0x20) and
   opens a config reader on it.
3. Allocates a **config object** (0x124 bytes, vtable `lbl_8032E424`) holding an
   inline entry array (8-byte `{id, kind}` records) and object array. It reads
   numbered config lines (`reader->read`), and for each line calls
   [loadRacingLineRes](../src/auto/text_80156188.cpp "[[loadRacingLineRes]]") with the line name; the entry's `kind` comes from the
   first character of the line: `'r'` → 1, `'l'` → 0, anything else → 2. Then it
   loads numbered int-pair objects (`readNumberedIntPairs`) and two float params
   (`value0`, `value1`), logs the counts, and disposes the reader.
4. Wraps helper + config into a 0xC-byte wrapper (vtable `lbl_8032E3F8`, helper at
   +8, config at +4) and stores it in `sSceneCallbackSingleton`.

If the reader is null (no config), it falls back to a minimal 8-byte config
(vtable `lbl_8032E448`) whose single line name comes from the text manager
(`getParamString` twice) and loads that one racing line.

[deleteSceneCallbackSingleton](../src/auto/text_80156188.cpp "[[deleteSceneCallbackSingleton]]") destroys it through the wrapper's deleting
destructor slot (vtable slot f8, called with 1) and clears the pointer;
[getSceneCallbackSingleton](../src/auto/text_80156188.cpp "[[getSceneCallbackSingleton]]") returns the raw pointer.

## Loading one racing line

[loadRacingLineRes](../src/auto/text_80156188.cpp "[[loadRacingLineRes]]") tries three paths in order, each formatted by
[formatGhostcarResPath](../src/auto/text_80156188.cpp "[[formatGhostcarResPath]]") or [formatTrackDataPath](../src/auto/text_80156188.cpp "[[formatTrackDataPath]]") into a 0x40 buffer, and each
loaded with `loadIdealLineResource`:

1. **`.ili` ideal-line path** (`formatGhostcarResPath(path, 0x40, trackName, 0)` —
   copies the ghost/racing-line name, strips its extension, appends `.ili`).
2. On failure, logs a fallback message and tries the **`.il0` ghostcar path**
   (`useIl0Path = 1`; appends `.il0`, with a `_` infix when a name is provided).
3. On further failure, logs another fallback and loads the track's **centerline**
   `.ild` file (`formatTrackDataPath` formats `"%strack.ild"` from the param
   table's line-basename key).

On success it calls `recomputeLineLayoutIfChanged(resId, helper->getLineId(0))` so
the display layout refreshes when the loaded line's id differs from the helper's.

## Related stubs

The same file holds the empty `PSSystem::SeqHeap` vtable filler stubs
(`seqHeapNoopSlot0x14`/`0x18`/`0x1C`/`0x20`, `getSeqHeapCachedRef*`) that keep the
`lbl_8032E46C`/`lbl_8032E448` vtables whole, and the `ebi::title::TBlackPlane`
destructor/thunk family for the title's background planes.
