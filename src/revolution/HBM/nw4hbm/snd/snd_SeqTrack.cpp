#include "decomp.h"
#include "revolution/hbm/nw4hbm/snd.h"
#include "revolution/hbm/nw4hbm/ut.h"

namespace nw4hbm {
namespace snd {
namespace detail {

void SeqTrack::SetPlayerTrackNo(int playerTrackNo) {
    // Records the track's player track number, asserting it fits the per-player track table.
    NW4HBMAssertHeaderClampedLRValue_Line(playerTrackNo, 0, 16, 37);
    mPlayerTrackNo = playerTrackNo;
}

// Resets all of the track's external mix, parser and channel parameters to
// their defaults, ready for a new sequence to be parsed on this track.
void SeqTrack::InitParam() {
    mExtVolume = 1.0f;
    mExtPitch = 1.0f;
    mExtPan = 0.0f;
    mExtSurroundPan = 0.0f;
    mPanRange = 1.0f;
    mExtLpfFreq = 0.0f;

    mExtMainSend = 0.0f;
    for (int i = 0; i < AUX_BUS_NUM; i++) {
        mExtFxSend[i] = 0.0f;
    }
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        mExtRemoteSend[i] = 0.0f;
        mExtRemoteFxSend[i] = 0.0f;
    }

    mParserTrackParam.baseAddr = NULL;
    mParserTrackParam.currentAddr = NULL;

    mParserTrackParam.bankNo = 0;
    mParserTrackParam.prgNo = 0;

    mParserTrackParam.priority = DEFAULT_PRIORITY;
    mParserTrackParam.wait = 0;

    mParserTrackParam.muteFlag = false;
    mParserTrackParam.silenceFlag = false;
    mParserTrackParam.noteFinishWait = false;
    mParserTrackParam.portaFlag = false;

    mParserTrackParam.volume = 127;
    mParserTrackParam.volume2 = 127;

    mParserTrackParam.pan = 0;
    mParserTrackParam.initPan = 0;
    mParserTrackParam.surroundPan = 0;

    mParserTrackParam.pitchBend = 0;

    mParserTrackParam.attack = 0xFF;
    mParserTrackParam.decay = 0xFF;
    mParserTrackParam.sustain = 0xFF;
    mParserTrackParam.release = 0xFF;

    mParserTrackParam.mainSend = 127;
    for (int i = 0; i < AUX_BUS_NUM; i++) {
        mParserTrackParam.fxSend[i] = 0;
    }

    mParserTrackParam.lpfFreq = 64;
    mParserTrackParam.bendRange = DEFAULT_BENDRANGE;

    mParserTrackParam.portaKey = DEFAULT_PORTA_KEY;
    mParserTrackParam.portaTime = 0;

    mParserTrackParam.sweepPitch = 0.0f;
    mParserTrackParam.transpose = 0;

    mParserTrackParam.lfoParam.Init();
    mParserTrackParam.lfoTarget = Channel::LFO_TARGET_PITCH;

    mChannelList = NULL;

    for (int i = 0; i < VARIABLE_NUM; i++) {
        mTrackVariable[i] = DEFAULT_VARIABLE_VALUE;
    }
}

// Point this track's parser at the sequence data: baseAddr = base, currentAddr = base + offset.
void SeqTrack::SetSeqData(const void* base, s32 offset) {
    mParserTrackParam.baseAddr = static_cast<const u8*>(base);
    mParserTrackParam.currentAddr = mParserTrackParam.baseAddr + offset;
}

void SeqTrack::Close() {
    // Ends every voice on the track and returns its channels to the pool.
    ReleaseAllChannel(-1);
    FreeAllChannel();
}

// Ticks down each channel's remaining length; release channels that hit zero,
// and advance the sweep on channels that don't auto-update it.
void SeqTrack::UpdateChannelLength() {
    for (Channel* it = mChannelList; it != NULL; it = it->GetNextTrackChannel()) {

        if (it->GetLength() > 0) {
            it->SetLength(it->GetLength() - 1);
            if (it->GetLength() == 0) {
                it->Release();
            }
        }

        if (!it->IsAutoUpdateSweep()) {
            it->UpdateSweep(1);
        }
    }
}

// Advance the track's parser through one tick: honor the wait/note-finish
// pause, then parse until the tick's wait is exhausted; returns -1 when the
// sequence finished, 0 otherwise.
int SeqTrack::ParseNextTick(bool doNoteOn) {
    if (mParserTrackParam.noteFinishWait) {
        if (mChannelList != NULL) {
            return 0;
        }

        mParserTrackParam.noteFinishWait = false;
    }

    if (mParserTrackParam.wait > 0 && --mParserTrackParam.wait > 0) {
        return 0;
    }

    if (mParserTrackParam.currentAddr != NULL) {
        while (mParserTrackParam.wait == 0 && !mParserTrackParam.noteFinishWait) {

            if (Parse(doNoteOn) == PARSE_RESULT_FINISH) {
                return -1;
            }
        }
    }

    return 0;
}

// Stop every channel on the track immediately and clear the channel list.
void SeqTrack::StopAllChannel() {
    ut::AutoInterruptLock lock;
    for (Channel* it = mChannelList; it != NULL; it = it->GetNextTrackChannel()) {

        Channel::FreeChannel(it);
        it->Stop();
    }

    mChannelList = NULL;
}

// Release every active channel on the track (optionally giving them a release
// time); the sequence player is notified through each channel's callback.
void SeqTrack::ReleaseAllChannel(int release) {
    UpdateChannelParam();

    ut::AutoInterruptLock lock;
    AxManager::GetInstance().LockUpdateVoicePriority();

    for (Channel* it = mChannelList; it != NULL; it = it->GetNextTrackChannel()) {

        if (it->IsActive()) {
            if (release >= 0) {
                NW4HBMAssertHeaderClampedLRValue_Line(release, 0, 127, 270);
                it->SetRelease(static_cast<u8>(release));
            }

            it->Release();
        }
    }

    AxManager::GetInstance().UnlockUpdateVoicePriority();
}

// Pause (or unpause) every active channel on the track that is not already in
// that state.
void SeqTrack::PauseAllChannel(bool flag) {
    ut::AutoInterruptLock lock;

    for (Channel* it = mChannelList; it != NULL; it = it->GetNextTrackChannel()) {

        if (it->IsActive() && flag != it->IsPause()) {
            it->Pause(flag);
        }
    }
}

// Prepend a channel to the track's channel list.
void SeqTrack::AddChannel(Channel* channel) {
    ut::AutoInterruptLock lock;
    channel->SetNextTrackChannel(mChannelList);
    mChannelList = channel;
}

// Combine the track, player and external volume, pitch, pan, filter and send
// parameters and push the resulting mix values to every channel on the track.
void SeqTrack::UpdateChannelParam() {
    f32 volume = 1.0f;
    f32 parserVolume = mParserTrackParam.volume / 127.0f;
    f32 parserVolume2 = mParserTrackParam.volume2 / 127.0f;
    f32 parserMainVolume = mSeqPlayer->GetParserPlayerParam().volume / 127.0f;

    volume *= (parserVolume * parserVolume);
    volume *= (parserVolume2 * parserVolume2);
    volume *= (parserMainVolume * parserMainVolume);
    volume *= mExtVolume;
    volume *= mSeqPlayer->GetVolume();

    f32 pitch = (mParserTrackParam.pitchBend / 128.0f) * mParserTrackParam.bendRange;

    f32 pitchRatio = 1.0f;
    pitchRatio *= mSeqPlayer->GetPitch();
    pitchRatio *= mExtPitch;

    f32 pan = 0.0f;
    pan += ut::Clamp(mParserTrackParam.pan / 63.0f, -1.0f, 1.0f);
    pan *= mPanRange;
    pan *= mSeqPlayer->GetPanRange();
    pan += mExtPan;
    pan += mSeqPlayer->GetPan();

    f32 surroundPan = 0.0f;
    surroundPan += ut::Clamp(mParserTrackParam.surroundPan / 63.0f, 0.0f, 2.0f);
    surroundPan += mExtSurroundPan;
    surroundPan += mSeqPlayer->GetSurroundPan();

    f32 pan2 = 0.0f;
    pan2 += mSeqPlayer->GetPan2();

    f32 surroundPan2 = 0.0f;
    surroundPan2 += mSeqPlayer->GetSurroundPan2();

    f32 lpfFreq = 0.0f;
    lpfFreq += (mParserTrackParam.lpfFreq - 64) / 64.0f;
    lpfFreq += mExtLpfFreq;
    lpfFreq += mSeqPlayer->GetLpfFreq();

    f32 mainSend = 0.0f;
    mainSend += (mParserTrackParam.mainSend / 127.0f) - 1.0f;
    mainSend += mExtMainSend;
    mainSend += mSeqPlayer->GetMainSend();

    f32 fxSend[AUX_BUS_NUM];
    for (int i = 0; i < AUX_BUS_NUM; i++) {
        fxSend[i] = 0.0f;
        fxSend[i] += mParserTrackParam.fxSend[i] / 127.0f;
        fxSend[i] += mExtFxSend[i];
        fxSend[i] += mSeqPlayer->GetFxSend(static_cast<AuxBus>(i));
    }

    f32 remoteSend[WPAD_MAX_CONTROLLERS];
    f32 remoteFxSend[WPAD_MAX_CONTROLLERS];
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        remoteSend[i] = 0.0f;
        remoteSend[i] += mSeqPlayer->GetRemoteSend(i);

        remoteFxSend[i] = 0.0f;
        remoteFxSend[i] += mSeqPlayer->GetRemoteFxSend(i);
    }

    ut::AutoInterruptLock lock;
    for (Channel* it = mChannelList; it != NULL; it = it->GetNextTrackChannel()) {

        it->SetUserVolume(volume);
        it->SetUserPitch(pitch);
        it->SetUserPitchRatio(pitchRatio);
        it->SetUserPan(pan);
        it->SetUserSurroundPan(surroundPan);
        it->SetUserPan2(pan2);
        it->SetUserSurroundPan2(surroundPan2);
        it->SetUserLpfFreq(lpfFreq);
        it->SetOutputLine(mSeqPlayer->GetOutputLine());
        it->SetMainOutVolume(mSeqPlayer->GetMainOutVolume());
        it->SetMainSend(mainSend);

        for (int i = 0; i < AUX_BUS_NUM; i++) {
            it->SetFxSend(static_cast<AuxBus>(i), fxSend[i]);
        }

        for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
            it->SetRemoteOutVolume(i, mSeqPlayer->GetRemoteOutVolume(i));
            it->SetRemoteSend(i, remoteSend[i]);
            it->SetRemoteFxSend(i, remoteFxSend[i]);
        }

        it->SetLfoParam(mParserTrackParam.lfoParam);
        it->SetLfoTarget(static_cast<Channel::LfoTarget>(mParserTrackParam.lfoTarget));
    }
}

// Return every channel on the track to the pool and clear the channel list.
// Free every channel on the track and clear the channel list.
void SeqTrack::FreeAllChannel() {
    ut::AutoInterruptLock lock;
    for (Channel* it = mChannelList; it != NULL; it = it->GetNextTrackChannel()) {

        Channel::FreeChannel(it);
    }

    mChannelList = NULL;
}

/* Channel callback registered per channel: frees the channel once it stopped or finished,
   notifies the sequence player, then unlinks the channel from the track's channel list. */
void SeqTrack::ChannelCallbackFunc(Channel* dropChannel, Channel::ChannelCallbackStatus status, u32 arg) {
    SeqTrack* track = reinterpret_cast<SeqTrack*>(arg);
    NW4HBMAssertPointerNonnull_Line(dropChannel, 521);
    NW4HBMAssertPointerNonnull_Line(track, 522);

    switch (status) {
        case Channel::CALLBACK_STATUS_STOPPED:
        case Channel::CALLBACK_STATUS_FINISH: {
            Channel::FreeChannel(dropChannel);
            break;
        }
    }

    if (track->mSeqPlayer != NULL) {
        track->mSeqPlayer->ChannelCallback(dropChannel);
    }

    ut::AutoInterruptLock lock;
    if (track->mChannelList == dropChannel) {
        track->mChannelList = dropChannel->GetNextTrackChannel();
        return;
    }

    Channel* channel = track->mChannelList;
    NW4HBMAssertPointerNonnull_Line(channel, 544);
    while (channel->GetNextTrackChannel() != NULL) {
        if (channel->GetNextTrackChannel() == dropChannel) {
            channel->SetNextTrackChannel(dropChannel->GetNextTrackChannel());
            return;
        }

        channel = channel->GetNextTrackChannel();
    }

    NW4HBMPanic_Line(553);
}

// Apply a mute mode: OFF unmutes; STOP stops all channels; RELEASE releases and
// frees all channels; NO_STOP only raises the parser's mute flag.
// Mute the track: stop or release its channels depending on the mute mode, and
// set/clear the parser's mute flag.
void SeqTrack::SetMute(SeqMute mute) {
    ut::AutoInterruptLock lock;
    switch (mute) {
        case MUTE_OFF: {
            mParserTrackParam.muteFlag = false;
            break;
        }
        case MUTE_STOP: {
            StopAllChannel();
            mParserTrackParam.muteFlag = true;
            break;
        }
        case MUTE_RELEASE: {
            ReleaseAllChannel(-1);
            FreeAllChannel();
            mParserTrackParam.muteFlag = true;
            break;
        }
        case MUTE_NO_STOP: {
            mParserTrackParam.muteFlag = true;
            break;
        }
    }
}

// Set the track's silence flag and apply it to every channel, with the fade
// time scaled to a third of a tick.
// Set/clear the parser's silence flag and apply it to every channel with a
// fade of (fadeTime + 2) / 3.
void SeqTrack::SetSilence(bool silence, int fadeTime) {
    mParserTrackParam.silenceFlag = silence;

    ut::AutoInterruptLock lock;
    for (Channel* it = mChannelList; it != NULL; it = it->GetNextTrackChannel()) {
        it->SetSilence(silence, (fadeTime + 2) / 3);
    }
}

// Sets the track's external volume under an interrupt lock.
void SeqTrack::SetVolume(f32 volume) {
    ut::AutoInterruptLock lock;
    mExtVolume = volume;
}

// Sets the sequence track's playback pitch (asserts pitch >= 0) under an interrupt lock.
void SeqTrack::SetPitch(f32 pitch) {
    NW4HBMAssert_Line(pitch >= 0.0f, 603);
    ut::AutoInterruptLock lock;
    mExtPitch = pitch;
}

// Sets the track's extra pan under an interrupt lock, so the sound thread sees a consistent value.
void SeqTrack::SetPan(f32 pan) {
    ut::AutoInterruptLock lock;
    mExtPan = pan;
}

// Sets the track's extra surround pan under an interrupt lock, so the sound thread sees a consistent value.
void SeqTrack::SetSurroundPan(f32 pan) {
    ut::AutoInterruptLock lock;
    mExtSurroundPan = pan;
}

// Sets how far the pan may deviate from its target (in 1/128 units), under an interrupt lock.
void SeqTrack::SetPanRange(f32 range) {
    ut::AutoInterruptLock lock;
    mPanRange = range;
}

// Sets the track's extra low-pass filter frequency (in 1/128 units), under an interrupt lock.
void SeqTrack::SetLpfFreq(f32 freq) {
    ut::AutoInterruptLock lock;
    mExtLpfFreq = freq;
}

// Sets the depth of the track's LFO pitch modulation, under an interrupt lock.
void SeqTrack::SetModDepth(f32 depth) {
    ut::AutoInterruptLock lock;
    mParserTrackParam.lfoParam.depth = depth;
}

// Sets the speed of the track's LFO pitch modulation, under an interrupt lock.
void SeqTrack::SetModSpeed(f32 speed) {
    ut::AutoInterruptLock lock;
    mParserTrackParam.lfoParam.speed = speed;
}

// Sets how much of the track's output is sent to the main output bus, under an interrupt lock.
void SeqTrack::SetMainSend(f32 send) {
    ut::AutoInterruptLock lock;
    mExtMainSend = send;
}

void SeqTrack::SetFxSend(AuxBus bus, f32 send) {
    // Validate the aux bus index, then set its external-FX send level with interrupts locked.
    NW4HBMAssertHeaderClampedLValue_Line(bus, AUX_A, AUX_BUS_NUM, 661);
    ut::AutoInterruptLock lock;
    mExtFxSend[bus] = send;
}

void SeqTrack::SetRemoteSend(WPADChannel remoteIndex, f32 send) {
    // Validate the remote channel index, then set its external send level with interrupts locked.
    NW4HBMAssertHeaderClampedLValue_Line(remoteIndex, 0, 4, 675);
    ut::AutoInterruptLock lock;
    mExtRemoteSend[remoteIndex] = send;
}

void SeqTrack::SetRemoteFxSend(WPADChannel remoteIndex, f32 send) {
    // Validate the remote channel index, then set its external-FX send level with interrupts locked.
    NW4HBMAssertHeaderClampedLValue_Line(remoteIndex, 0, 4, 688);
    ut::AutoInterruptLock lock;
    mExtRemoteFxSend[remoteIndex] = send;
}

// Set track variable `varNo` to `value` (asserts the index is in range).
// Set one of the sequence's track variables (validated index, no lock).
void SeqTrack::SetTrackVariable(int varNo, s16 value) {
    NW4HBMAssertHeaderClampedLValue_Line(varNo, 0, VARIABLE_NUM, 740);
    mTrackVariable[varNo] = value;
}

// Return a pointer to track variable `varNo`, or NULL when the index is out of
// range.
// Pointer to track variable varNo, or NULL when the index is past the table.
vs16* SeqTrack::GetVariablePtr(int varNo) {
    NW4HBMAssertHeaderClampedLRValue_Line(varNo, 0, 16, 747);

    if (varNo < VARIABLE_NUM) {
        return &mTrackVariable[varNo];
    }

    return NULL;
}

// Starts a note on this track. A tie reuses the last channel (retuning it and rescaling
// its initial volume); otherwise a voice is allocated with the track's parser params and
// registered on the track. Then the envelope is applied and the pitch sweep (portamento)
// is set up, either from the tie's own time or from the track's porta time and key delta.
Channel* SeqTrack::NoteOn(int key, int velocity, s32 portatime, bool tie) {
    NW4HBMAssertHeaderClampedLRValue_Line(key, 0, 127, 778);
    NW4HBMAssertHeaderClampedLRValue_Line(velocity, 0, 127, 779);

    SeqPlayer* seqPlayer = GetSeqPlayer();
    Channel* channel = NULL;

    if (tie) {
        channel = GetLastChannel();
        if (channel != NULL) {
            channel->SetKey(static_cast<u8>(key));

            f32 initVolume = velocity / 127.0f;
            channel->SetInitVolume(initVolume * initVolume);
        }
    }

    if (channel == NULL) {
        NoteOnInfo info = {
            mParserTrackParam.prgNo, // prgNo
            key, // key
            velocity, // velocity
            tie ? -1 : portatime, // length
            mParserTrackParam.initPan, // initPan
            seqPlayer->GetParserPlayerParam().priority + // priority
                GetParserTrackParam().priority,
            mSeqPlayer->GetVoiceOutCount(), // voiceOuCount
            ChannelCallbackFunc, // channelCallback
            reinterpret_cast<u32>(this) // channelCallbackData
        };

        channel = mSeqPlayer->NoteOn(mParserTrackParam.bankNo, info);
        if (channel == NULL) {
            return NULL;
        }

        AddChannel(channel);
    }

    if (mParserTrackParam.attack != 0xFF) {
        channel->SetAttack(mParserTrackParam.attack);
    }
    if (mParserTrackParam.decay != 0xFF) {
        channel->SetDecay(mParserTrackParam.decay);
    }
    if (mParserTrackParam.sustain != 0xFF) {
        channel->SetSustain(mParserTrackParam.sustain);
    }
    if (mParserTrackParam.release != 0xFF) {
        channel->SetRelease(mParserTrackParam.release);
    }

    f32 sweepPitch = mParserTrackParam.sweepPitch;
    if (mParserTrackParam.portaFlag) {
        sweepPitch += mParserTrackParam.portaKey - key;
    }

    if (mParserTrackParam.portaTime == 0) {
        NW4HBMCheckMessage_Line(portatime != 0, 856, "portatime zero is invalid.");
        channel->SetSweepParam(sweepPitch, portatime, false);
    } else {
        int time = mParserTrackParam.portaTime;
        time *= time;
        time *= sweepPitch >= 0.0f ? sweepPitch : -sweepPitch;
        time = static_cast<u32>(time >> 5);
        time = static_cast<u32>(time << 2) + time;
        channel->SetSweepParam(sweepPitch, time, true);
    }

    mParserTrackParam.portaKey = key;
    channel->SetSilence(mParserTrackParam.silenceFlag != 0, 0);

    return channel;
}

} // namespace detail
} // namespace snd
} // namespace nw4hbm
