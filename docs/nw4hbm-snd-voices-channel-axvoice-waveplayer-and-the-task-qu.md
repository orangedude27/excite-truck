# nw4hbm snd voices: Channel, AxVoice, WavePlayer and the task queue

How the game's libnw4hbm sound layer turns a note into a playing voice, as read from
`src/revolution/HBM/nw4hbm/snd` (readable units) and the auto dumps that duplicate parts of it.

## Channels are a fixed pool, not allocations
`Channel::mChannel[AX_VOICE_MAX + 1]` is a static array in `snd_Channel.cpp`. A Channel appends itself to
`ChannelManager::GetInstance()` in its constructor and erases itself in its destructor, so the pool is fixed
at boot. `Channel::InitParam` resets everything a note needs: keys, lengths, init/user volume and pan, tune,
aux and per-remote sends, silence volume, sweep, envelope, LFO.

`ChannelManager` is `InstanceManager<Channel, 0>`: `include/rvl_sdk/RVL_SDK/revolution/hbm/nw4hbm/snd/InstanceManager.h`
shows two `ut::LinkList`s, `mFreeList` at +0x00 and `mActiveList` at +0x0C. `Append` pushes into the free
list, `Alloc` pops from the free list and pushes into the active list, `Free` does the reverse, and
iteration walks the active list. The dumped copies (`main/auto/text_800EA880`, `text_800E9C38`,
`text_800EAD00`) show the same layout against raw offsets: the singleton at 0x80412778, its "initialized"
byte at 0x8055DE28, and the destructor record at 0x8040EC78 that the first Channel queues with
`__register_global_object`.

## Allocating a channel and its hardware voice
`Channel::AllocChannel` takes a Channel from the manager under a `ut::AutoInterruptLock`, then asks
`AxManager::GetInstance().AllocVoice(channels, voices, priority, VoiceCallback, channel)` for DSP voices.
The priority must be 0..255 (asserted). If the Channel pool or the voice pool is empty it warns
"Channel Allocation failed!" and returns NULL.

## What one frame of a channel computes
`Channel::Update` ([Update\_\_Q46nw4hbm3snd6detail7ChannelFb](../src/revolution/HBM/nw4hbm/snd/snd_Channel.cpp "[[Update__Q46nw4hbm3snd6detail7ChannelFb]]")) merges every modulation source into the
parameters the voice needs:

- volume = `mInitVolume * mUserVolume * mSilenceVolume / SILENCE_VOLUME_MAX` (255)
- envelope volume = EnvGenerator value, multiplied by `Util::CalcVolumeRatio(VOLUME_MAX_DB * lfo)` (6 dB)
  when the LFO targets volume
- cent = key - originalKey + sweep + user pitch + LFO, then
  `pitch = Util::CalcPitchRatio(MICROTONE_MAX * cent) * mTune * mUserPitchRatio` (256 microtones per octave)
- pan, surround pan, pan2 and surround pan2 sums, LPF frequency, main out volume, main send, aux sends and
  the per-Wii-Remote out/send/fx-send buses

It then hands them to the AxVoice (`SetVolume`, `SetVeVolume`, `SetPitch`, `SetPan`, `SetSurroundPan`,
`SetPan2`, `SetSurroundPan2`, `SetLpfFreq`, `SetOutputLine`, `SetMainOutVolume`, `SetMainSend`, ...) under a
`ut::AutoInterruptLock`. With `periodic` set it also advances the sweep by 3 frames and the LFO and envelope
by 3 frames. `Channel::UpdateSweep` adds `count` to the sweep counter and clamps it at the sweep length;
`Channel::GetSweepValue` returns the part of `mSweepPitch` still unspent (zero once the sweep is over) and
asserts `mSweepLength != 0` — in the dump that assertion is the string now named `sSweepLengthAssertMsg`.
`Channel::UpdateAllChannel` walks the manager's active list and calls `Update(true)` on every channel once
per frame. The dump's [clampChannelFrameCounter](../src/auto/text_800EA880.cpp "[[clampChannelFrameCounter]]") and [setChannelNote](../src/auto/text_800EA880.cpp "[[setChannelNote]]") are the sweep advance and
`SetSweepParam` written against offsets +0xAC/+0xB0 and +0xA8/+0x3C.

## When the voice finishes
`Channel::VoiceCallback` maps AxVoice statuses (FINISH_WAVE, INVALIDATE_WAVE, DROP_VOICE, DROP_DSP) onto
ChannelCallbackStatus FINISH/CANCEL/DROP, frees the voice, calls the Channel's own callback, clears
`mVoice`/`mPauseFlag`/`mActiveFlag`/`mAllocFlag` and returns the Channel to the free list.

## Wavetable playback: WavePlayer packets
A WavePlayer drives one AxVoice from a queue of wave packets, each holding the sample pointers for every
channel plus a byte count, a validity byte and its list node. `WavePlayer::StartVoice` builds a
`detail::WaveData` from the front packet (sample format, one buffer address per channel, sample rate, loop
end from `AxVoice::GetSampleByByte`), sets the voice up, starts it and applies the pause flag.
`WavePlayer::UpdateWavePacket` retires the packet the voice has played out, reports it to the player's
callback, adds its sample count to the played total (halving it for 4-bit ADPCM, where two samples share a
byte) and points each voice channel at the *next* packet's data, stopping it at that packet's end.

The dumped copies use the same structure with raw offsets: [applyVoiceParams](../src/auto/text_800FF708.cpp "[[applyVoiceParams]]") copies a SeqPlayer's cached
voice parameters (+0x30..+0x5C, plus the remote buses) onto its AxVoice at +0x18, and
[detail\_StopAllPlayers\_\_Q36nw4hbm3snd10WavePlayerFv](../src/auto/text_800FF708.cpp "[[detail_StopAllPlayers__Q36nw4hbm3snd10WavePlayerFv]]") walks the global player list (each player's node sits
at +0x94, so the player is 0x94 bytes before it) and stops every WavePlayer.

## The task queue in front of all of this
`snd_TaskManager`'s TaskManager owns a `ut::Lock`, a MEM frame heap and three `LinkListImpl` task queues
(Low, Mid, High). `TaskManager::AppendTask` asserts the priority is within 0..3 (the dump's message is
"priority is out of bounds(%d)\n%d <= priority <= %d not satisfied."), disables interrupts and inserts the
task's link node (at +0x04 of the task) at the end of the queue for that priority. Tasks are polymorphic
(`Execute`/`Cancel` vtable slots) and run out of the frame heap.

The sound thread drains those queues in
[ExecuteSingle\_\_Q46nw4hbm3snd6detail11TaskManagerFv](../src/auto/text_800FDE28.cpp "[[ExecuteSingle__Q46nw4hbm3snd6detail11TaskManagerFv]]") (main/auto/text_800FDE28, linked): under the
manager's mutex and with interrupts off it takes the first task of the highest-priority non-empty queue
(High, then Mid, then Low; the queue node sits at Task+4, so the task is 4 bytes before it), runs it
through the vtable's `Execute` slot, then rewinds the task frame heap to the task's own address with
`MEMAdjustFrmHeap` — freeing everything the task allocated above that mark — clears the current task and
returns 1; it returns 0 when all three queues were empty.

`TaskManager::Alloc` ([Alloc\_\_Q46nw4hbm3snd6detail11TaskManagerFv](../src/auto/text_800FDE28.cpp "[[Alloc__Q46nw4hbm3snd6detail11TaskManagerFv]]"), 0x800FE018) asserts the heap handle
(manager+0x18) is non-zero ("Failed assertion mHeapHandle != MEM_HEAP_INVALID_HANDLE", snd_TaskManager.cpp
line 69), then with interrupts off pops the task heap back to its saved state
(`MEMFreeByStateToFrmHeap` returns the freed region, or 0 when nothing was saved). While nothing came
back it runs one queued sound task — panicking with "Failed assertion result" (line 76) if no task is
queued — and retries, returning the region; callers (e.g. the SeqPlayer's queue-a-sound path) write the
task's fields into it and hand it to `AppendTask`.
