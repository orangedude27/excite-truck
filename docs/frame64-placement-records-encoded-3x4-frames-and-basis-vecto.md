# frame64 placement records: encoded 3x4 frames and basis vector attributes

Level/placement objects carry their 3x4 placement matrix (three basis rows `basis_x`, `basis_y`, `basis_z`, then `origin`, 48 bytes total) in one of two forms, both read by [loadFrameFromRecord](../src/auto/text_801F7A0C.cpp "[[loadFrameFromRecord]]") (0x801F7B10):

1. **Encoded record** — the key `"frame64"` (or `"unfloat_frame64"` in the float-frame variant) selects a base64-encoded blob through the object's vtable (`vC()` presence check, `v14(key)` fetch, modeled as class `EncodedRecordSource`); [decodeEncodedRecord](../src/auto/text_801F7A0C.cpp "[[decodeEncodedRecord]]") decodes it into the output. The decoded bytes are stored big-endian: [loadFrameFromRecord](../src/auto/text_801F7A0C.cpp "[[loadFrameFromRecord]]") byte-swaps every 32-bit word of the 48-byte record in place.
2. **Vector attributes** — with no encoded record, the frame is assembled from four named vector attributes queried through `AttrObject::getVec`: `"basis_x"`, `"basis_y"`, `"basis_z"`, `"origin"` (the `.sdata` keys `gBasisXKey`..`gOriginKey`), each a 3-float `AttrVec` copied into the matching 12-byte slot.

Either way the result is passed to [fixBasisHandedness](../src/auto/text_801F7A0C.cpp "[[fixBasisHandedness]]"), which computes `cross(row0, row1) · row2` and negates row0 when it is negative, so the basis is always right-handed.

Consumers: [buildPlacementMatrix](../src/auto/text_801F7A0C.cpp "[[buildPlacementMatrix]]") fills a node's placement from its `"local_frame"` child's `"frame64"` record (identity matrix when the node has no local frame), then composes with an optional parent transform (translation via `transformPoint`, basis via `mat33Mul`); [buildFloatFrame](../src/auto/text_801F7A0C.cpp "[[buildFloatFrame]]") loads the `"unfloat_frame64"` record and adds the config-scaled offsets from `frame+0x0C/0x10/0x14` into `frame+0x24/0x28/0x2C` before recording difficulty and the source object.
