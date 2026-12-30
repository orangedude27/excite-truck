# Home-button sound bring-up: memory sound archive, SoundArchivePlayer and the 384 KB heap

# Home-button sound bring-up: memory sound archive, SoundArchivePlayer and the 384 KB heap

When the player presses HOME and the menu is not yet up, [HomeMenu\_processRequest](../src/game/homebutton2.c "[[HomeMenu_processRequest]]")
(`src/game/homebutton2.c`) silences the four Wiimote rumbles and calls
`HBMBase_setupMemorySoundArchive(gHomeBtn2UiRes, gHomeBtn2UiBuffer, 0x19000)` before
opening the menu. All of the home-button manager's sound lives in six pointer slots of
the `nw4hbm::homebutton::HomeButton` singleton (`gHomeButton`), as named by
[HomeButton\_shutdownSound](../src/auto/text_800CEB30.cpp "[[HomeButton_shutdownSound]]"):

| offset | slot | what setup puts there |
|--------|------|-----------------------|
| +0x5C0 | `mpSoundArchivePlayer` | `nw4hbm::snd::SoundArchivePlayer` (0xD8 bytes) |
| +0x5C4 | DVD sound archive | untouched by this path |
| +0x5C8 | `mpMemorySoundArchive` | `nw4hbm::snd::MemorySoundArchive` (0x150 bytes) |
| +0x5CC | NAND sound archive | untouched by this path |
| +0x5D0 | `mpSoundHeap` | `nw4hbm::snd::SoundHeap` (0x2C bytes) + 0x60000-byte heap |
| +0x5D4 | `mpSoundHandle` | zero-initialized 4-byte `nw4r::snd::SoundHandle` |

## Bring-up

[HBMBase\_setupMemorySoundArchive](../src/auto/text_800B72EC.cpp "[[HBMBase_setupMemorySoundArchive]]") (one copy per overlay unit that can open the menu,
e.g. `main/auto/text_800B72EC`) does, in order:

1. Creates a MEM frame heap over `gHomeBtn2UiBuffer` with size `0x19000` and points the
   shared `gHbmAllocator` at it — every later home-button sound allocation comes off this
   heap.
2. If the AI/DMA audio path is idle (`AIGetDMAStatus() == 0`), posts a tracker event and
   sends a tracker message so the audio thread is running.
3. Starts the sound system with `InitSoundSystem__Q36nw4hbm3snd11SoundSystemFll(4, 3)`.
4. Allocates 0x150 bytes from `gHbmAllocator`, constructs a `MemorySoundArchive`, stores it
   at +0x5C8, and `Setup`s it over the loaded UI resource block `gHomeBtn2UiRes`
   (panics with "Cannot setup MemorySoundArchive" if that fails).
5. Calls [HBMBase\_setupSoundArchivePlayer](../src/auto/text_800CEB30.cpp "[[HBMBase_setupSoundArchivePlayer]]") with `enable = 0`.

[HBMBase\_setupSoundArchivePlayer](../src/auto/text_800CEB30.cpp "[[HBMBase_setupSoundArchivePlayer]]") then allocates and constructs the
`SoundArchivePlayer` at +0x5C0, asks it for the archive and stream-buffer sizes
(`GetRequiredMemSize...` / `GetRequiredStrmBufferSize...`), allocates both buffers from
`gHbmAllocator`, and `Setup`s the player over the memory archive. It allocates the 4-byte
sound handle at +0x5D4 (zeroed). With `enable` true it would additionally construct a
`SoundHeap` at +0x5D0, create a 0x60000-byte heap in it, assert `IsValid()`, and
`LoadGroup(0, heap, 0)` archive group 0 into it; with `enable` false (the bring-up path)
+0x5D0 is just cleared to NULL. Every failed step panics through
`Panic__Q26nw4hbm2dbFPCciPCce` with an "NW4HBM:Failed assertion ..." message.

## Teardown

`homeButtonShutdownAndFreeHeap` calls [HomeButton\_shutdownSound](../src/auto/text_800CEB30.cpp "[[HomeButton_shutdownSound]]") (which closes/deletes
any DVD, NAND and player sound objects, shuts the `SoundArchivePlayer` down, detaches the
sound handle and calls `ShutdownSoundSystemImpl`), then destroys the frame heap backing
`gHbmAllocator`. Per-frame updates for menu sounds run through the manager's
`HomeButton_updateSound` slot alongside the nw4hbm StrmPlayer/voice machinery.
