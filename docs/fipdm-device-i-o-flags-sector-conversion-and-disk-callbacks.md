# FIPDM device I/O: flags, sector conversion and disk callbacks

# FIPDM device I/O

The Revolution SDK's FIPDM (file I/O device manager) layer in `src/auto/text_800A52A0_` moves
sectors between a file/device object and a buffer. Everything below is matched C in that unit.

## The device object

A device object carries, at least: `flags` at +0x0 (bit 3 = open, bit 1 = error), the underlying
device record pointer at +0x4, a start sector at +0xC, a size in sectors at +0x10, and a semaphore
at +0x14. The device record has a callback vtable: +0x14 is the sector transfer callback used by
[VFipdm\_disk\_transferSectors](../src/auto/text_800A52A0.cpp "[[VFipdm_disk_transferSectors]]"), +0x18 the disk callback used by [vfipdmDiskTransfer](../src/auto/text_800A52A0.cpp "[[vfipdmDiskTransfer]]"), and +0x20
a 16-bit geometry word (low half of info word 2) read by [getDeviceGeometry](../src/auto/text_800A52A0.cpp "[[getDeviceGeometry]]").

## Read and write entry points

[VFipdm\_device\_read](../src/auto/text_800A52A0.cpp "[[VFipdm_device_read]]") and [writeSectorsToDevice](../src/auto/text_800A52A0.cpp "[[writeSectorsToDevice]]") share the same shape: require the open and
not-error flags (else `0xF`), bind the request to the device, reject an offset/sector past the end
(`size <= offset` → `0x12`), clamp the length to the remaining size, convert the offset with
[fipdmOffsetToDiskSector](../src/auto/text_800A52A0.cpp "[[fipdmOffsetToDiskSector]]"), and hand off to the transfer function.

[fipdmOffsetToDiskSector](../src/auto/text_800A52A0.cpp "[[fipdmOffsetToDiskSector]]") returns the file offset plus the object's start sector; when the
caller's sector size differs from the geometry word, it rescales the start sector by the ratio of
the two sizes' bit 9-15 encodings (encodings 2, 4, 8 mean ×2, ×4, ×8), matching sizes skip the
rescale.

## Sector/block translation

[VFipdm\_disk\_transferSectors](../src/auto/text_800A52A0.cpp "[[VFipdm_disk_transferSectors]]") and [vfipdmDiskTransfer](../src/auto/text_800A52A0.cpp "[[vfipdmDiskTransfer]]") are the two transfer paths (device
record vtable +0x14 vs +0x18, different semaphore helpers). Each converts the sector range to
device blocks with [VFipdm\_disk\_convert\_sector\_into\_block](../src/auto/text_800A52A0.cpp "[[VFipdm_disk_convert_sector_into_block]]"), runs the callback under the device
semaphore (semaphore failure → `0x14`), converts the transferred block count back with
[VFipdm\_disk\_convert\_block\_into\_sector](../src/auto/text_800A52A0.cpp "[[VFipdm_disk_convert_block_into_sector]]"), and reports a nonzero callback result through
`recordRequestResult` as `0x15`.

## Error codes

- `0xF` — device not open or in error state.
- `0x12` — offset/sector past the end of the object.
- `0x14` — semaphore wait/release failed.
- `0x15` — the device callback reported an I/O error.

Related request plumbing: [runDeviceOperation](../src/auto/text_800A52A0.cpp "[[runDeviceOperation]]") runs a device operation under the device
semaphore, and [stepDeviceRequest](../src/auto/text_800A52A0.cpp "[[stepDeviceRequest]]") steps a pending request's callback, decrementing its state
counter when the operation completes.
