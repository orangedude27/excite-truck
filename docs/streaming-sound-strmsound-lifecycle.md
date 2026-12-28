# Streaming sound (StrmSound) lifecycle

# Streaming sound (StrmSound) lifecycle

The unit `src/auto/text_800FDC28.cpp` (main/auto/text_800FDC28, 0x800FDC28-0x800FDE1C) implements the nw4hbm::snd::detail **StrmSound** object: a sound whose audio data streams from disc through an embedded `StrmPlayer` at offset +0xD8.

## Object layout (as used by the unit)

- +0x00: vtable, installed from `sStrmSoundVTable` (0x80326D00) by [constructStrmSound](../src/auto/text_800FD9C8.cpp "[[constructStrmSound]]"); slot layout includes GetPlayer (returns +0xD8), DetachTempSpecialHandle, GetBasicPlayer.
- +0x40/+0x74: priority bias bytes summed into the effective priority (clamped to 0..0x7F) in [SetPlayerPriority\_\_Q46nw4hbm3snd6detail9StrmSoundFi\_800FDCB8](../src/auto/text_800FDC28.cpp "[[SetPlayerPriority__Q46nw4hbm3snd6detail9StrmSoundFi_800FDCB8]]").
- +0xB8: `LinkListNode` on the player's active list; +0x184: array of per-stream elements (0x1C stride, 0x20 count) freed by the destructor.
- +0xD8: embedded `StrmPlayer` (constructed with the vtable).
- +0x5F4: temp-special-handle slot; +0x5F8: owning `StrmBufferPool`/sound-instance pointer (defaults to the shared dummy via `gpStrmSoundObject`, getter [getStrmSoundObjectPointerPtr](../src/auto/text_800FDC28.cpp "[[getStrmSoundObjectPointerPtr]]")).

## Lifecycle

1. [constructStrmSound](../src/auto/text_800FD9C8.cpp "[[constructStrmSound]]") builds the base (BasicSound ctor), installs the vtable, constructs the embedded StrmPlayer, stores the owning pool and clears the handle slot.
2. [Prepare\_\_Q46nw4hbm3snd6detail9StrmSoundFPQ46nw4hbm3snd6detail14StrmBufferPoolQ56nw4hbm3snd6detail10StrmPlayer15StartOffsetTypeliPQ56nw4hbm3snd6detail10StrmPlayer12StrmCallbackUl](../src/revolution/HBM/nw4hbm/snd/snd_StrmSound.cpp "[[Prepare__Q46nw4hbm3snd6detail9StrmSoundFPQ46nw4hbm3snd6detail14StrmBufferPoolQ56nw4hbm3snd6detail10StrmPlayer15StartOffsetTypeliPQ56nw4hbm3snd6detail10StrmPlayer12StrmCallbackUl]]") asserts non-null (Panic strings `sStrmSoundSrcFile` = "snd_StrmSound.cpp", `sNotNullSoundMsg`), stops the sound via vtable slot, then forwards to `prepareStrmPlayer`.
3. [SetPlayerPriority\_\_Q46nw4hbm3snd6detail9StrmSoundFi\_800FDCB8](../src/auto/text_800FDC28.cpp "[[SetPlayerPriority__Q46nw4hbm3snd6detail9StrmSoundFi_800FDCB8]]") updates the BasicSound priority, erases the sound's node from the player's priority-sorted list (`sStrmLinkListFile` asserts) and reinserts it before the first node whose clamped priority is higher.
4. [Shutdown\_\_Q46nw4hbm3snd6detail9StrmSoundFv](../src/revolution/HBM/nw4hbm/snd/snd_StrmSound.cpp "[[Shutdown__Q46nw4hbm3snd6detail9StrmSoundFv]]") shuts down the base, then with interrupts disabled removes the node from the player's active list and calls DetachFromPlayer(-1).
5. [\_\_dt\_\_Q46nw4hbm3snd6detail9StrmSoundFv](../src/auto/text_800FDC28.cpp "[[__dt__Q46nw4hbm3snd6detail9StrmSoundFv]]") frees the stream-element array and two embedded link lists, then optionally deletes the object; the MemorySoundArchive variant lives in [\_\_dt\_\_Q36nw4hbm3snd18MemorySoundArchiveFv\_800FD9C8](../src/auto/text_800FD9C8.cpp "[[__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_800FD9C8]]").

Temp special handles: [isStrmSoundTempSpecialHandleAttached](../src/auto/text_800FDC28.cpp "[[isStrmSoundTempSpecialHandleAttached]]") tests the +0x5F4 slot and [detachStrmSoundTempSpecialHandle](../src/auto/text_800FDC28.cpp "[[detachStrmSoundTempSpecialHandle]]") detaches it. [getStrmSoundPlayer](../src/auto/text_800FDC28.cpp "[[getStrmSoundPlayer]]") / [getStrmSoundBasicPlayer](../src/auto/text_800FDC28.cpp "[[getStrmSoundBasicPlayer]]") hand out the embedded player address (+0xD8).
