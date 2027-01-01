# PathMan: path groups and path followers

# PathMan: path groups and path followers

PathMan is a global singleton manager (heap tag "pathman", 0x580C bytes) that owns a
table of **path groups**. Each group binds an object to a loaded path-table resource so
the object can be driven along the resource's path curves.

## Instance layout

`gPathManInstance` is allocated by [pathmanCreate](../src/auto/text_801DA6EC_.c "[[pathmanCreate]]") (nw4r effect vtable plus a PathMan
vtable, registered via `registerManager`). At `+0x5808` it keeps the group count; the
group slots start at `+8`, stride **0x2C** bytes:

| offset | meaning |
|---|---|
| +0x00 | group name (16 bytes, NUL-padded copy of the requested name) |
| +0x10 | ground-snap flag (always cleared at creation; the +0x14 offset is then 0) |
| +0x14 | extra Y offset added when ground-snapping |
| +0x18 | active flag |
| +0x19 | pending/loop flag |
| +0x1C | playback time/speed float (1.0 for loop groups) |
| +0x20 | attached object pointer |
| +0x24 | loaded path-table resource pointer |
| +0x28 | path-follower cursor (0x10 bytes, heap tag "node") |

## Creation

[pathmanCreateGroup](../src/auto/text_801DA6EC_.c "[[pathmanCreateGroup]]") takes the next slot, copies the group name, stores the object,
allocates and initializes the cursor ([initPathCursor](../src/auto/text_801D9CC4_.c "[[initPathCursor]]")), loads the table resource with
[loadPathTableResource](../src/auto/text_801D9CC4_.c "[[loadPathTableResource]]") (byte-swaps the big-endian "path table" data in place) and
catalogs it ([initTableCatalog](../src/auto/text_801D9CC4_.c "[[initTableCatalog]]")). The parsed table is a count word at +0 followed by
0x18-byte entries whose names sit at +4; it is queried by [catalogEntryName](../src/auto/text_801D9CC4_.c "[[catalogEntryName]]"),
[catalogContainsName](../src/auto/text_801D9CC4_.c "[[catalogContainsName]]") and [catalogSelectEntry](../src/auto/text_801D9CC4_.c "[[catalogSelectEntry]]"). If any entry name contains `"loop"`
(the `sLoopMarker` string), the group's +0x19 flag is set, mirrored to +0x18, and
+0x1C becomes 1.0. Finally the object is attached to every emitter sharing the group
name ([attachObjectToNamedEmitters](../src/auto/text_8029F03C_.c "[[attachObjectToNamedEmitters]]")).

## Querying

[pathmanFindPaths](../src/auto/text_801DA6EC_.c "[[pathmanFindPaths]]") searches groups by group name (the `sPathWildcard` `"*"` matches
every group) and requires `itemName` to appear in the group's catalog; it returns a
0x20-byte `PathManClientData` (vtable `sPathManClientVTable`, name = itemName,
items[] = matching group slots).

## Per-frame driving

[updatePathmanSlots](../src/auto/text_801DA6EC_.c "[[updatePathmanSlots]]") walks all slots: for active ones it advances the cursor by
`step * slot[+0x1C]` ([advancePathCursor](../src/auto/text_801D9CC4_.c "[[advancePathCursor]]") steps the cursor time and re-resolves the
segment index against the curve keyframes), samples the curve transform with
[samplePathNodeTransform](../src/auto/text_801D9CC4_.c "[[samplePathNodeTransform]]"), scales it, optionally adds ground height ([queryGroundHeight](../src/auto/text_801E9C80_.c "[[queryGroundHeight]]"))
when the ground-snap flag is set, and writes the node transform. Slots whose cursor
reaches the path end retire: loop groups seek back to 0, others just clear the active
flag.

## Activation and teardown

[pathmanActivateClient](../src/auto/text_801DA6EC_.c "[[pathmanActivateClient]]") activates every group of a client at a given time (warning if
already active) and seeks each cursor; [pathmanSyncPendingFlags](../src/auto/text_801DA6EC_.c "[[pathmanSyncPendingFlags]]") copies each entry's
pending flag (+0x19) onto the active flag (+0x18) and resets its cursor;
[pathmanResetCursors](../src/auto/text_801DA6EC_.c "[[pathmanResetCursors]]") rewinds all cursors to 0. [pathmanGetMaxPathEndTime](../src/auto/text_801DA6EC_.c "[[pathmanGetMaxPathEndTime]]") /
[pathmanGetMaxCursorTime](../src/auto/text_801DA6EC_.c "[[pathmanGetMaxCursorTime]]") report how far a client's paths have run. [pathmanDestroy](../src/auto/text_801DA6EC_.c "[[pathmanDestroy]]")
releases every slot's cursor and resource, unregisters the manager and optionally frees
the instance. The debug console handler [runPathConsoleCommand](../src/auto/text_801DA6EC_.c "[[runPathConsoleCommand]]") (via
[pathCommandCallback](../src/auto/text_801DB340_.c "[[pathCommandCallback]]")) `sscanf`s `"key text"` and selects/activates groups by name,
printing found/not-found messages.
