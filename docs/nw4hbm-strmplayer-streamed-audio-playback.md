# nw4hbm StrmPlayer: streamed audio playback

# nw4hbm StrmPlayer

`StrmPlayer` (nw4hbm::snd::detail) plays streamed audio (ADPCM/PCM streams from a sound archive) through an `AxVoice`. A player is a flat object whose fields the decompiled code addresses by offset:

| offset | field (from code) |
|---|---|
| +0x08 | `LinkListNode` — links the player into the global player list `gStrmPlayerList` (renamed from `memorySoundArchive`; it is `StrmPlayer::sPlayerList`, a `nw4hbm::ut::LinkList` whose sentinel is at +4, so the list cursor is `gStrmPlayerList[4]`) |
| +0x48 | prepared/active flag |
| +0x49 | active (started) flag |
| +0x4B | pause request |
| +0x4D | actually-paused state (mirrors the AxVoice) |
| +0x4E | forced pause |
| +0x8C | start offset type |
| +0x90 | start offset (`mStartOffset`) |
| +0x42C | `StrmBufferPool*` |
| +0x430 / +0x434 | stream callback object / callback data |
| +0x438 | `AxVoice*` |

## Lifecycle

1. [prepareStrmPlayer](../src/auto/text_800FB250.cpp "[[prepareStrmPlayer]]") (`StrmPlayer::Prepare`) asserts the buffer pool is non-NULL (panic message "NW4HBM:Pointer must not be NULL (bufferPool)", line 0x5A), force-stops anything already playing, re-initialises parameters ([InitParam\_\_Q46nw4hbm3snd6detail10StrmPlayerFi](../src/revolution/HBM/nw4hbm/snd/snd_StrmPlayer_2.cpp "[[InitParam__Q46nw4hbm3snd6detail10StrmPlayerFi]]")), stores offset type/start offset/voices/callback object/callback data/pool, then calls the callback object's virtual `LoadHeader` (vtable slot 1, per `nw4hbm::snd::StrmCallback`) with [NotifyStrmHeaderAsyncEndCallback\_\_Q46nw4hbm3snd6detail10StrmPlayerFbPCQ56nw4hbm3snd6detail10StrmPlayer10StrmHeaderPv](../src/revolution/HBM/nw4hbm/snd/snd_StrmPlayer_2.cpp "[[NotifyStrmHeaderAsyncEndCallback__Q46nw4hbm3snd6detail10StrmPlayerFbPCQ56nw4hbm3snd6detail10StrmPlayer10StrmHeaderPv]]") as the end-of-header callback. On a FAILED result it force-stops; the player is marked prepared and 1 is returned.
2. `nw4hbm::snd::detail::StrmPlayer::Start` runs under an interrupt lock: if not prepared it returns 0; on first start it starts the `AxVoice` at +0x438, re-applies a pending pause/forced-pause under a second interrupt lock, and links the player into the global `StrmPlayer` list (`nw4hbm::ut::LinkListImpl` insert). Returns 1 when started.
3. `Pause(bool)` sets the pause-request flag (and forced-pause when pausing), and while active pushes the effective paused state (request OR forced) to the `AxVoice` under an interrupt lock, updating +0x4D only when it changes.
4. The sound thread drives `UpdateBuffer`/`UpdateBufferAllPlayers`, which refill the player's stream buffers from the pool (see [UpdateLoadingBlockIndex\_\_Q46nw4hbm3snd6detail10StrmPlayerFQ66nw4hbm3snd6detail10StrmPlayer11LoadCommand6Status](../src/revolution/HBM/nw4hbm/snd/snd_StrmPlayer.cpp "[[UpdateLoadingBlockIndex__Q46nw4hbm3snd6detail10StrmPlayerFQ66nw4hbm3snd6detail10StrmPlayer11LoadCommand6Status]]"), [UpdatePlayingBlockIndex\_\_Q46nw4hbm3snd6detail10StrmPlayerFv](../src/revolution/HBM/nw4hbm/snd/snd_StrmPlayer.cpp "[[UpdatePlayingBlockIndex__Q46nw4hbm3snd6detail10StrmPlayerFv]]") in the same unit).

[ForceStop\_\_Q46nw4hbm3snd6detail10StrmPlayerFv](../src/revolution/HBM/nw4hbm/snd/snd_StrmPlayer_2.cpp "[[ForceStop__Q46nw4hbm3snd6detail10StrmPlayerFv]]") is the reset path used by both Prepare and failed starts. All asserts panic through `nw4hbm::db::Panic` with `kStrmPlayerCppFile` as the file name.

(The plain C names `forceStopStrmPlayer` / `initStrmPlayerParams` are archived; the entries are recorded under the canonical C++ member symbols linked above.)
