# nw4hbm StrmPlayer: streamed audio playback

# nw4hbm StrmPlayer

`StrmPlayer` (`nw4hbm::snd::detail`, declaration in `include/rvl_sdk/RVL_SDK/revolution/hbm/nw4hbm/snd/StrmPlayer.h`) plays streamed audio (ADPCM/PCM streams from a sound archive) through an `AxVoice` and a `StrmBufferPool` of stream buffers. The unit `main/revolution/HBM/nw4hbm/snd/snd_StrmPlayer_2` holds the setup, update and teardown paths; a second file with the same content (`snd_StrmPlayer`) exists for the earlier split.

## Fields

| offset | field |
|---|---|
| +0x08 | `ut::LinkListNode` — links the player into the static player list `StrmPlayer::sPlayerList` |
| +0x48 | `mPreparedFlag` |
| +0x49 | `mStartedFlag` |
| +0x4B | `mPauseFlag` (pause request) |
| +0x4D | `mPauseStatus` (mirrors the AxVoice) |
| +0x4E | forced pause |
| +0x58 | `mPrepareCounter` — stream blocks still expected by `Setup` |
| +0x8C | start offset type |
| +0x90 | `mStartOffset` |
| +0x094 | `mFreeLoadCommandList` — idle `LoadCommand`s |
| +0x0A0 | `mFillBufferCommandList` — commands whose async load is in flight |
| +0x42C | `StrmBufferPool*` |
| +0x430 / +0x434 | `StrmCallback*` / callback data (`mCallback` describes itself to the callback as `u32(this)`) |
| +0x438 | `AxVoice*` (`mVoice`) |

## Lifecycle

1. [prepareStrmPlayer](../src/auto/text_800FB250.cpp "[[prepareStrmPlayer]]") (`StrmPlayer::Prepare`) asserts the buffer pool is non-NULL (panic "NW4HBM:Pointer must not be NULL (bufferPool)", line 0x5A), force-stops anything already playing, re-initialises parameters ([InitParam\_\_Q46nw4hbm3snd6detail10StrmPlayerFi](../src/revolution/HBM/nw4hbm/snd/snd_StrmPlayer_2.cpp "[[InitParam__Q46nw4hbm3snd6detail10StrmPlayerFi]]")), stores offset type/start offset/voices/callback object/callback data/pool, then calls the callback's virtual `LoadHeader` with [NotifyStrmHeaderAsyncEndCallback\_\_Q46nw4hbm3snd6detail10StrmPlayerFbPCQ56nw4hbm3snd6detail10StrmPlayer10StrmHeaderPv](../src/revolution/HBM/nw4hbm/snd/snd_StrmPlayer_2.cpp "[[NotifyStrmHeaderAsyncEndCallback__Q46nw4hbm3snd6detail10StrmPlayerFbPCQ56nw4hbm3snd6detail10StrmPlayer10StrmHeaderPv]]") as the end-of-header callback. On a FAILED result it force-stops; otherwise the player is marked prepared and 1 is returned.
2. The header callback either calls `StrmPlayer::Setup(header)` (success) or `ForceStop()` (failure). `Setup` delegates the geometry to `SetupPlayer`: it copies `StrmHeader::strmInfo` and the per-channel `AdpcmInfo`, derives the loop-start/last block indices from `loopStart / blockSamples` and `numBlocks - 1`, derives `mBufferBlockCount = poolBlockSize / mDataBlockSize` and clamps it to `DATA_BLOCK_COUNT_MIN`(4)..`DATA_BLOCK_COUNT_MAX`(32), warning "Too large stream data block size." / "Too small stream buffer size." when out of range, then allocates channels and the voice. `Setup` then issues up to `mBufferBlockCountBase` initial loads (`UpdateLoadingBlockIndex(LoadCommand::STATE_SETUP)`), counting them in `mPrepareCounter`; the player is prepared once the counter reaches 0.
3. `Start` runs under an interrupt lock: if not prepared it returns 0; on first start it starts the `AxVoice`, re-applies a pending pause/forced-pause, and links the player into `sPlayerList`. Returns 1 when started.
4. `Pause(bool)` sets `mPauseFlag` (plus forced pause when pausing) and, while active, pushes the effective paused state to the `AxVoice` under an interrupt lock, updating `mPauseStatus` only when it changes.
5. The sound thread drives `UpdateBuffer`/`UpdateBufferAllPlayers`, which refill the stream buffers from the pool ([UpdateLoadingBlockIndex\_\_Q46nw4hbm3snd6detail10StrmPlayerFQ66nw4hbm3snd6detail10StrmPlayer11LoadCommand6Status](../src/revolution/HBM/nw4hbm/snd/snd_StrmPlayer.cpp "[[UpdateLoadingBlockIndex__Q46nw4hbm3snd6detail10StrmPlayerFQ66nw4hbm3snd6detail10StrmPlayer11LoadCommand6Status]]"), [UpdatePlayingBlockIndex\_\_Q46nw4hbm3snd6detail10StrmPlayerFv](../src/revolution/HBM/nw4hbm/snd/snd_StrmPlayer.cpp "[[UpdatePlayingBlockIndex__Q46nw4hbm3snd6detail10StrmPlayerFv]]")).

## Load commands

Each async stream block load is described by a `StrmPlayer::LoadCommand` (virtual `NotifyAsyncEnd`, fields `mPlayer`, `mStatus` = `STATE_SETUP` / `STATE_INTERVAL`, `mStreamBlockIndex`, `mBufferBlockIndex`, plus a link node). Commands are taken from `mFreeLoadCommandList`, queued on `mFillBufferCommandList` while the load is running, and returned to the free list when it completes; the load buffer is the shared static `LoadCommand::mMramBuf` of `LOAD_BUFFER_SIZE` = 0x4000 + 32 bytes.

`LoadCommand::NotifyAsyncEnd(result)` runs under an interrupt lock: it erases the command from the fill list, and on success decrements `mPrepareCounter` for `STATE_SETUP` commands, setting `mPreparedFlag` when the counter hits 0; on failure it calls `player->ForceStop()`. In both cases the command is pushed back onto `mFreeLoadCommandList`.

`LoadCommand::GetBuffer(channelNum)` returns `mChannels[channelNum].mBuffer + mDataBlockSize * mBufferBlockIndex` (NULL when the channel index is out of range), and `SetAdpcmLoopContext` records the ADPCM predictor/scale words for up to `CHANNEL_MAX` channels when the stream format is `WaveFile::FORMAT_ADPCM`.

## Teardown

[ForceStop\_\_Q46nw4hbm3snd6detail10StrmPlayerFv](../src/revolution/HBM/nw4hbm/snd/snd_StrmPlayer_2.cpp "[[ForceStop__Q46nw4hbm3snd6detail10StrmPlayerFv]]") is the reset path used by `Prepare`, by `Setup`'s failure branch and by a failed load command. It runs in three steps:

1. under `ut::AutoInterruptLock`: `mVoice->Stop()` if a voice exists, and if `mStartedFlag` the player is erased from `sPlayerList` and both `mStartedFlag` and `mPreparedFlag` are cleared;
2. `mCallback->CancelLoading(u32(this), mCallbackData)` cancels whatever header/stream load the callback object still has queued for this player (the task id is the player pointer);
3. under a second interrupt lock, every command still on `mFillBufferCommandList` is popped and pushed back to `mFreeLoadCommandList`.

It then calls `FreeChannels`, which under its own interrupt lock hands each channel buffer back to `mBufferPool`, clears the buffer/size and finally `mChannelCount`, and `Free()`s and clears `mVoice`; `mActiveFlag` is cleared last.

## AxVoice callback

`StrmPlayer::VoiceCallbackFunc(voice, status, arg)` is registered with the voice and dispatches on `AxVoice::CallbackStatus`:

* `CALLBACK_STATUS_FINISH_WAVE` / `CALLBACK_STATUS_INVALIDATE_WAVE`: `voice->Free()` then `player->FreeChannels()`;
* `CALLBACK_STATUS_DROP_VOICE` / `CALLBACK_STATUS_DROP_DSP`: clear `mVoice` then `FreeChannels()`;
* anything else panics "Unknown AxVoice callback status %d".

All asserts panic through `nw4hbm::db::Panic` with `kStrmPlayerCppFile` as the file name.

(The plain C names `forceStopStrmPlayer` / `initStrmPlayerParams` are archived; the entries are recorded under the canonical C++ member symbols linked above.)
