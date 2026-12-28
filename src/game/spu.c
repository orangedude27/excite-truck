// spu — SPU voice channels ("Spu: channel %d/%s is still playing").
// Recovered TU window 0x802E4D84..0x802E6B48 (see docs/attribution_analysis.md).
// Static-init thunk registerStaticDtorRecord8055FF70 (+ .ctors slot 0x802ED604) remains in
// auto/text_802E6B48_.c pending a promotion pass.
extern char gSpuResetPending;   /* set by the reset callback, forces a re-init */
extern void *lbl_8055FF8C;
extern float lbl_80565128;
extern float lbl_8056512C;
extern float lbl_80565130;
extern float lbl_80565134;
extern void spuSpeakerConnectCallback(int, int);
extern float gRemoteSpeakerVolumes[];
extern int gDefaultSoundResourceName;
extern int gSpuResetCallbackTag;
extern void spuIdleNoop(void);
extern int callCallbackIfSet(void (*callback)(void));
extern void KERNEL_AddResetCallback(void *arg0, void *arg1);
extern int TRKReadBuffer_ui32(void);
extern float ConfigGetWpadSpeakerVolume(void);
extern void fn_80060CC0(int, int, void (*)());
extern void Abend_Log(char *, int, char *, ...);
extern void *memset(void *, int, unsigned int);
extern void SpuSpeaker_SpeakerOnCallback(int, int);
extern void SpuSpeaker_MarkStreamReady();
__declspec(section ".sdata") extern char lbl_8055D1D8[];
extern char lbl_8034D39C[];
extern char lbl_8034D384[];
extern char lbl_8034D3C0[];
extern unsigned char lbl_804FC800[];
extern unsigned char gSpuSoundNameQueue[];
extern int gSpuSoundNameCount;
extern int gSpuSoundSlotCount;
extern int *gSpuSoundSlotTable;
extern unsigned char *lbl_8055FF94;
extern void *lbl_8055FF90;
extern void *fn_802E5AE8();
extern void queueAndWaitForResourceSet(unsigned char *);
extern void forEachResourceEntry(void (*)(void), int, unsigned char *);
extern void SpuVoiceAllocateCallback(void);
extern int Spu_CacheVoiceObject(void);
#pragma dont_inline Spu_CacheVoiceObject
__declspec(section ".sdata") extern char lbl_8055D1E4[];
extern char lbl_8034D490[];
extern char lbl_8034D4A0[];
extern char sChannelStillPlayingFmt[];
extern void Abend_Panic(char *, ...);
extern int lbl_8055FF98;
extern char lbl_8034D584[];
extern char lbl_8034D528[];
extern void freeNewArrayBlock(int);
extern void releaseResource(void);
extern void releaseResourceSetStub(void *);
#define sSampleStillInUseFmt lbl_8034D528
#define Abend_panic Abend_Panic
#define Resource_release(res) ((void (*)(void *))releaseResource)(res)

enum {
    SPU_SAMPLE_REF_COUNT_OFFSET       = 0x94,
    SPU_SAMPLE_ACTIVE_CHANNELS_OFFSET = 0x98,
    SPU_SAMPLE_RESOURCE_OFFSET        = 0xAC
};
#define VU8(o) (*(unsigned char *)(v + (o)))
#define VF(o) (*(float *)(v + (o)))
#define VI(o) (*(int *)(v + (o)))
#define SI(o) (*(int *)(s + (o)))
#define SU(o) (*(unsigned int *)(s + (o)))
/* Copy size bytes from src into dst with memcpy, then flush dst's cache lines so hardware (ARAM/DSP DMA) that bypasses the CPU data cache sees the writes. */
/* Copy size bytes from src into dst, then flush dst's cache lines so cache-bypassing hardware (ARAM/DSP DMA) sees the writes. */ void spuCopyAndFlush(void *dst, void *src, int size) {
    register unsigned long destination = (unsigned long)dst;
    register unsigned long length = (unsigned long)size;
    memcpy((void *)destination, src, length);
    DCFlushRange((void *)destination, length);
}

extern unsigned char *getResourceData(int, unsigned int *, int, unsigned char *, unsigned char *);
extern char lbl_8034D280[];
#pragma scheduling invalid_target
/* Load an SFX0 sample blob by name: endian-swap its header when the loader says so,
 * relocate its data offset into a pointer, byte-swap 16-bit sample data for
 * non-raw formats, then flush it for the ARAM/DSP reader. */
void *SFXLoad(char *path) {
    unsigned int version;
    unsigned char attr;
    unsigned char needsSwap;
    unsigned char *sfxData;
    unsigned char *sampleData;
    unsigned char tmp;
    int sampleIndex;
    register int byteCount;
    register int dataBytes;

    sfxData = ((unsigned char *(*)(char *, unsigned int, unsigned int *, int, unsigned char *, unsigned char *))getResourceData)(
        path, 0x53465830 /* 'SFX0' */, &version, 0, &attr, &needsSwap);
    if (sfxData == 0) goto return_null;
    if (version != 3) Abend_Panic(lbl_8034D280, path, version, 3);
    if (needsSwap != 0) {
        tmp=sfxData[0]; sfxData[0]=sfxData[3]; sfxData[3]=tmp;
        tmp=sfxData[1]; sfxData[1]=sfxData[2]; sfxData[2]=tmp;
        tmp=sfxData[4]; sfxData[4]=sfxData[7]; sfxData[7]=tmp;
        tmp=sfxData[5]; sfxData[5]=sfxData[6]; sfxData[6]=tmp;
        tmp=sfxData[12]; sfxData[12]=sfxData[13]; sfxData[13]=tmp;
        tmp=sfxData[14]; sfxData[14]=sfxData[15]; sfxData[15]=tmp;
        tmp=sfxData[16]; sfxData[16]=sfxData[19]; sfxData[19]=tmp;
        tmp=sfxData[17]; sfxData[17]=sfxData[18]; sfxData[18]=tmp;
        tmp=sfxData[20]; sfxData[20]=sfxData[23]; sfxData[23]=tmp;
        tmp=sfxData[21]; sfxData[21]=sfxData[22]; sfxData[22]=tmp;
        tmp=sfxData[24]; sfxData[24]=sfxData[25]; sfxData[25]=tmp;
        tmp=sfxData[26]; sfxData[26]=sfxData[27]; sfxData[27]=tmp;
        tmp=sfxData[28]; sfxData[28]=sfxData[29]; sfxData[29]=tmp;
        *(unsigned int *)(sfxData+4) = (unsigned int)(sfxData + *(unsigned int *)(sfxData+4));
        if (*(unsigned short *)(sfxData+26) == 16 && sfxData[9] != 1) {
            sampleData = *(unsigned char **)(sfxData+4);
            for (sampleIndex=0; (dataBytes=*(int *)sfxData, byteCount=((unsigned int)dataBytes >> 31),
                       byteCount+=dataBytes, sampleIndex<(byteCount >> 1)); sampleIndex++) {
                tmp=sampleData[0];
                sampleData[0]=sampleData[1];
                sampleData[1]=tmp;
                sampleData+=2;
            }
        }
        DCFlushRange(*(void **)(sfxData+4), *(unsigned int *)sfxData);
    }
    return sfxData;
return_null:
    return 0;
}
#pragma scheduling on

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* AI DMA callback: refill the 0x20 SPU voice stream buffers. For each active
 * voice, stream the next half of its sample buffer (or wrap to the start at the
 * loop point), flushing the cache; write silence instead while the disc drive
 * is active, and flag completion when done. */
/* AI DMA callback: refill the 0x20 SPU voice stream buffers; stream the next half of each active voice's sample (wrapping at the loop point), flush the cache, and write silence while the disc drive is active. */ void SpuVoiceRefillCallback(void) {
    extern char lbl_8055FFA4;
    extern char lbl_8055FFA5;
    extern char lbl_8055FFA6;
    extern char sSpuRefillBusy;
    extern int OSEnableInterrupts(int);
    extern int isDvdDriveActive(void);
    extern void axSetVoiceAdpcmLoop(void *, void *);
    register int channelOffset;
    register int interruptState;
    register int channelIndex;
    int silence;
    unsigned char *channel;
    unsigned char *sample;
    unsigned int playPosition;
    unsigned int halfBufferSize;
    unsigned int wrapPosition;
    short initialSamples[3];

    if ((unsigned char)lbl_8055FFA5 != 0 &&
        (unsigned char)lbl_8055FFA6 == 0) {
        interruptState = ((int (*)(void))OSEnableInterrupts)();
        silence = isDvdDriveActive();
        sSpuRefillBusy = 1;
        channelIndex = 0;
        channelOffset = 0;
        do {
            channel = lbl_8055FF94 + channelOffset;
            sample = *(unsigned char **)(channel + 0x1C);
            if (channel[0x20] != 0 && sample != 0 &&
                *(int *)(sample + 0x20) == 1 && channel[0x21] == 0) {
                playPosition = *(unsigned int *)(*(unsigned char **)(channel + 4) + 0x1BC);
                if (sample[0x24] != 0) {
                    playPosition >>= 1;
                } else {
                    playPosition <<= 1;
                }
                halfBufferSize = *(unsigned int *)(sample + 0xA0) >> 1;
                wrapPosition = *(unsigned int *)(sample + 0x9C) + halfBufferSize;
                if (playPosition < *(unsigned int *)(channel + 0x28)) {
                    if (silence == 0) {
                        ((void (*)(void *, unsigned int, void *))*(void **)(sample + 0x88))(
                            (unsigned char *)*(void **)(sample + 0x90) + halfBufferSize,
                            halfBufferSize, *(void **)(sample + 0x8C));
                    } else {
                        memset((unsigned char *)*(void **)(sample + 0x90) + halfBufferSize, 0, halfBufferSize);
                    }
                    DCFlushRange((unsigned char *)*(void **)(sample + 0x90) + halfBufferSize, halfBufferSize);
                }
                if (playPosition >= wrapPosition && *(unsigned int *)(channel + 0x28) < wrapPosition) {
                    if (silence == 0) {
                        ((void (*)(void *, unsigned int, void *))*(void **)(sample + 0x88))(
                            *(void **)(sample + 0x90),
                            halfBufferSize, *(void **)(sample + 0x8C));
                    } else {
                        memset(*(void **)(sample + 0x90), 0, halfBufferSize);
                    }
                    if (sample[0x24] != 0) {
                        initialSamples[0] = (short)*((unsigned char *)*(void **)(sample + 0x90));
                        initialSamples[1] = 0;
                        initialSamples[2] = 0;
                        axSetVoiceAdpcmLoop(*(void **)(channel + 4), initialSamples);
                    }
                    DCFlushRange(*(void **)(sample + 0x90), halfBufferSize);
                }
                *(unsigned int *)(channel + 0x28) = playPosition;
            }
            ++channelIndex;
            channelOffset += 0x2C;
        } while (channelIndex < 0x20);
        *(volatile unsigned char *)&lbl_8055FFA4 = 1;
        *(volatile unsigned char *)&sSpuRefillBusy = 0;
        OSRestoreInterrupts(interruptState);
    }
}
#pragma scheduling on
#pragma pop

extern float lbl_80565130;
extern float lbl_80565134;
#pragma dont_inline volumeToSample
/* Convert a normalized value to an unsigned 16-bit sample value by scaling to 32768, rounding to nearest, and clamping to [0, 0x8000]. */
/* Convert a normalized volume/amplitude to a 16-bit sample value by scaling to 32768, rounding to nearest, and clamping to [0, 0x8000]. */ unsigned short volumeToSample(float value) {
    float scaledValue = 32768.0f * value;
    float roundedValue;
    int truncatedValue;
    int lowerClamped;
    int result;
    if (scaledValue < 0.0f) {
        roundedValue = scaledValue - 0.5f;
    } else {
        roundedValue = 0.5f + scaledValue;
    }
    truncatedValue = (int)roundedValue;
    lowerClamped = truncatedValue & ((-truncatedValue & ~truncatedValue) >> 31);
    if (lowerClamped < 0x8000) {
        result = lowerClamped;
    } else {
        result = 0x8000;
    }
    return (unsigned short)result;
}

/* One Wii remote speaker stream per Wii remote channel, 0x2C bytes each in the
 * table at lbl_804FC800; SpuSpeaker_MarkStreamReady opens one, spuSpeakerConnectCallback closes it again. */
struct SpkStream {
    unsigned char enabled;   /* +0x00: the channel's speaker stream is open */
    unsigned char enc[0x20]; /* +0x01: the WENCInfo ADPCM encoder state (wenc.h) */
    int restart;             /* +0x24: encode the next frame from scratch */
    int unk_28;              /* +0x28: cleared when the stream is opened */
};

/* WPAD's speaker commands (WPADSpeakerCommand in WPAD.h, which this unit can't
 * include) and the words spuSpeakerConnectCallback prints with its connect message. */
#define WPAD_SPEAKER_ON       1
#define WPAD_SPEAKER_PLAY     4
#define spuConnectMsg         lbl_8034D39C /* "spu: WPAD connect callback(%d) : %s" */
#define spuNameDisconnect     lbl_8034D3C0 /* "disconnect" */
#define spuNameConnect        lbl_8055D1D8 /* "connect" */
#define spuStreams            ((struct SpkStream *)lbl_804FC800)

#pragma scheduling invalid_target
/* On a successful WPAD_SPEAKER_PLAY reply, mark the channel's SpkStream enabled, clear its WENC encoder state, and log that the speaker stream is ready. */ void SpuSpeaker_MarkStreamReady(int channel, int result) {
    /* On success, mark the SPU stream channel ready and log its availability. */
    unsigned char *stream;

    if (result != 0) {
        return;
    }

    lbl_804FC800[channel * 0x2C] = 1;
    stream = lbl_804FC800 + channel * 0x2C;
    *(int *)(stream + 0x24) = 1;
    *(int *)(stream + 0x28) = 0;
    memset(stream + 1, 0, 0x20);
    ((void (*)(char *, int, ...))Abend_Log)(lbl_8034D384, channel);
}
#pragma scheduling on
/* Completion callback for the WPAD_SPEAKER_ON command: if the remote accepted
 * it, send WPAD_SPEAKER_PLAY; the reply SpuSpeaker_MarkStreamReady marks the stream ready. */
/* On a successful WPAD_SPEAKER_ON reply, request WPAD_SPEAKER_PLAY with SpuSpeaker_MarkStreamReady as its completion callback. */ void SpuSpeaker_SpeakerOnCallback(int channel, int result) {
    if (result == 0) fn_80060CC0(channel, WPAD_SPEAKER_PLAY, (void (*)())SpuSpeaker_MarkStreamReady);
}

/* WPAD connect callback for the Wii remote speaker, reached through
 * SpuSpeakerConnectThunk from the remote-joy connect handler: it logs which way channel
 * `chan` went (status < 0 is a disconnect), closes that channel's speaker
 * stream, and on a connect turns the remote's speaker on.  SpuSpeaker_SpeakerOnCallback is
 * answered when the speaker is on and queues the play command, whose answer
 * SpuSpeaker_MarkStreamReady uses to mark the stream ready. */
/* WPAD speaker connect callback: log connect/disconnect, close the channel's speaker stream, and on connect request WPAD_SPEAKER_ON. */ /* WPAD connect callback for the Wii remote speaker: log connect/disconnect, close the channel's speaker stream, and on connect request WPAD_SPEAKER_ON (queued via SpuSpeaker_SpeakerOnCallback). */ void spuSpeakerConnectCallback(int channel, int result) {
    Abend_Log(spuConnectMsg, channel,
                 result < 0 ? spuNameDisconnect : spuNameConnect);
    spuStreams[channel].enabled = 0;
    if (result >= 0) fn_80060CC0(channel, WPAD_SPEAKER_ON, (void (*)())SpuSpeaker_SpeakerOnCallback);
}


extern int OSRestoreInterrupts(int);
extern int WPADCanSendStreamData(int);
extern unsigned char RjoyGetWpadDeviceHandle(int); /* the remote's radio quality, 0-100 */
extern int AXRmtGetSamples(int, short *, int);
extern void WENCGetEncodeData(void *, int, short *, int, void *);
extern void WPADiSendSpeakerStreamData(int, void *, int); /* WPADSendStreamData(chan, data, len) */
extern void AXRmtAdvancePtr(int);
extern unsigned char gRmtSpeakerMix[]; /* the AX remote-speaker mix, 0x28 samples per channel */
extern int gSpeakerActiveMask;             /* channels whose voices used a speaker lately */
#pragma push
#pragma use_lmw_stmw off
/* Remote-speaker pump, the callback of the periodic OS alarm Spu_Init arms:
 * for each of the 4 Wii remote channels that can take stream data, whose radio
 * quality is still good and whose speaker mix has a full frame, it reads 0x28
 * samples out of the AX remote mix, ADPCM-encodes them with the channel's WENC
 * state and queues them to the remote as stream data.  A channel whose stream
 * is open but that was skipped marks its encoder to restart on the next frame;
 * the mix pointer is advanced once, after all channels, if any of them read. */
void SpuSpeakerPumpCallback(void) {
    struct SpkStream *stream = spuStreams;
    short *samples = (short *)gRmtSpeakerMix;
    int chan;
    int sent;
    int zero = 0;
    int one = 1;

    sent = 0;
    chan = 0;
    do {
        int intr = OSDisableInterrupts();
        if (WPADCanSendStreamData(chan) && RjoyGetWpadDeviceHandle(chan) > 0x55 &&
            AXRmtGetSamples(chan, samples, 0x28) == 0x28) {
            sent = 1;
            if (stream->enabled && (gSpeakerActiveMask & (one << chan))) {
                unsigned char adpcm[0x14];
                int restart = stream->restart;
                int continuing = restart == 0;
                if (restart) stream->restart = zero;
                WENCGetEncodeData(stream->enc, continuing, samples, 0x28, adpcm);
                WPADiSendSpeakerStreamData(chan, adpcm, 0x14);
            } else {
                stream->restart = one;
            }
        }
        OSRestoreInterrupts(intr);
        chan++;
        stream++;
        samples += 0x28;
    } while (chan < 4);
    if (sent) AXRmtAdvancePtr(0x28);
}
#pragma pop
int SpuResetCallback(int request) {
#define KERNEL_RESET_NOTIFY 1
    /* Reset callback registered as "Spu" in Spu_Init: on a confirmed reset,
     * run the TRK/AX debugger and audio teardown; never cancels a reset. */
    if (request == KERNEL_RESET_NOTIFY) {
        TRKReadBuffer_ui32();
    }
    return 0;
#undef KERNEL_RESET_NOTIFY
}

extern void SpuSpeaker_SetVolume(int, float);
#pragma dont_inline spuSpeakerApplyConfiguredVolumes
/* Copy the configured WPAD speaker volume into all four remote-speaker channels. */ /* Copy the configured Wii Remote speaker volume into all four remote-speaker channels. */ void spuSpeakerApplyConfiguredVolumes(void) {
#define spuSetRemoteSpeakerVolume SpuSpeaker_SetVolume
#define getWpadSpeakerVolume ConfigGetWpadSpeakerVolume
    /* Copy the configured Wii Remote speaker volume into all four remote-speaker channels. */
    int channel;
    channel = 0;
    do {
        spuSetRemoteSpeakerVolume(channel, getWpadSpeakerVolume());
        channel++;
    } while (channel < 4);
#undef spuSetRemoteSpeakerVolume
#undef getWpadSpeakerVolume
}

/* The strings of this file's block at lbl_8034D210 that the SPU start-up logs
 * with and registers its allocations under (`msg` is that block). */
#define sBeginLogName   (msg + 0x1BC)  /* "SpuBegin" */
#define sAramBufName    (msg + 0x1C8)  /* "aram_buf" */
#define sAramBaseFmt    (msg + 0x1D4)  /* "spu: aram_base: %x -- %x (%dK)" */
#define sSpuSampleName  (msg + 0x1F4)  /* "SpuSample" */
#define sSpuChannelName (msg + 0x200)  /* "SpuChannel" */
#define sSpuCacheName   (msg + 0x20C)  /* "Spucache" */
#define sNoVoiceFmt     (msg + 0x218)  /* "Spu: can't acquire voice %d" */
#define sZeroBufName    (msg + 0x234)  /* "zero_buf" */

/* The state the start-up below sets up. */
#define gAramBase       lbl_8055FF7C   /* ARAM block taken for the mix */
#define gAramPos        lbl_8055FF80   /* where the mix reads ARAM from */
#define gAramSize       lbl_8055FF84   /* its size: the whole 128K */
#define gAramLastEnd    lbl_8055FF88   /* end of the last block written to ARAM */
#define gMixBuffer      lbl_8055FFB0   /* CPU side of that ARAM block */
#define gSpuSamples     lbl_8055FF90   /* "SpuSample": 256 slots of 0xB0 */
#define gSpuChannels    lbl_8055FF94   /* "SpuChannel": the 32 voice channels */
#define gSpuActiveVoices lbl_8055FF98  /* how many channels are handed out */
#define gSoundSlotTable gSpuSoundSlotTable   /* "Spucache" */
#define gSoundSlotCount gSpuSoundSlotCount   /* entries of it in use */
#define gSpuRunning     lbl_8055FFA5   /* the voice refill (SpuVoiceRefillCallback) may run */

enum {
    SPU_ARAM_SIZE     = 0x20000,  /* all of ARAM, held as "aram_buf" */
    SPU_SAMPLE_POOL   = 0xB000,   /* "SpuSample" */
    SPU_CHANNEL_POOL  = 0x580,    /* "SpuChannel": 32 * 0x2C */
    SPU_CACHE_POOL    = 0x400,    /* "Spucache" */
    SPU_CHANNEL_SIZE  = 0x2C,     /* sizeof(struct SpuChannel) */
    SPU_CHANNEL_COUNT = 32
};

/* Start the SPU voice layer (logs "SpuBegin"): reserve all of ARAM as the mix
 * buffer and invalidate its cache mirror, allocate the SpuSample slots, the 32
 * SpuChannel entries and the Spucache, clear ARAM by copying in a zeroed buffer,
 * register SpuVoiceRefillCallback as the AI DMA refill callback, and arm the periodic alarm
 * whose callback SpuSpeakerPumpCallback feeds the Wii Remote speakers. */
void Spu_Init(void) {
    extern char lbl_8034D210[];
    extern int lbl_8055FF7C, lbl_8055FF80, lbl_8055FF84, lbl_8055FF88;
    extern void *lbl_8055FFB0;
    extern unsigned char lbl_804FC690[];
    extern char lbl_8055D1E0;
    extern char lbl_8055FFA5;
    extern void selectHeapRing(void);
    extern void setHeapPendingSize(int);
    extern int taggedMemAlloc(char *, int);
    extern void *operatorNewArray(void *, char *);
    extern void DCInvalidateRange(void *, unsigned int);
    extern void TRKPostEvent(int);
    extern void TRKMessageSend(void);
    extern void TRKSetCCMode(int);
    extern int TRKInitializeMessageBuffers(int, int, int);
    extern void AXSetVoiceState(int, int);
    extern void spuSetVoiceType(int, int);
    extern void AIRegisterDMACallback(void *);
    extern void spuRegisterResetCallback(void);
    extern void OSCreateAlarm(void *);
    extern long long OSGetTime(void);
    extern void OSSetPeriodicAlarm(void *, long long, long long, void *);
    extern void spuSpeakerApplyConfiguredVolumes(void);
    register float *vec;
    float one;
    char *msg = lbl_8034D210;
    int off, chan;
    int voice, aram;
    char *buf;
    long long now;

    ((void (*)(char *, ...))Abend_Log)(sBeginLogName);
    lbl_8055FF8C = (void *)1;
    gAramSize = SPU_ARAM_SIZE;
    selectHeapRing();
    /* the whole of ARAM, held under the name "aram_buf" */
    aram = taggedMemAlloc(sAramBufName, gAramSize);
    gMixBuffer = (void *)aram;
    gAramBase = aram;
    gAramPos = aram;
    DCInvalidateRange((void *)gAramPos, gAramSize);
    ((void (*)(char *, ...))Abend_Log)(sAramBaseFmt, gAramPos, gAramSize, (unsigned int)gAramSize >> 10);
    TRKPostEvent(0);
    TRKMessageSend();
    TRKSetCCMode(0);
    gSpuSamples = operatorNewArray((void *)SPU_SAMPLE_POOL, sSpuSampleName);
    gSpuChannels = (unsigned char *)operatorNewArray((void *)SPU_CHANNEL_POOL, sSpuChannelName);
    gSoundSlotTable = (int *)operatorNewArray((void *)SPU_CACHE_POOL, sSpuCacheName);
    gSoundSlotCount = 0;
    memset(gSpuSamples, 0, SPU_SAMPLE_POOL);
    memset(gSpuChannels, 0, SPU_CHANNEL_POOL);
    /* one voice of the pool per channel: its number and its voice object */
    chan = 0;
    off = 0;
    do {
        voice = TRKInitializeMessageBuffers(0x1F, 0, 0);
        if (voice == 0) Abend_Panic(sNoVoiceFmt, chan);
        AXSetVoiceState(voice, 0);
        spuSetVoiceType(voice, 0);
        *(int *)(gSpuChannels + off) = chan;
        chan++;
        *(int *)(gSpuChannels + off + 4) = voice;
        off += SPU_CHANNEL_SIZE;
    } while (chan < SPU_CHANNEL_COUNT);
    gAramLastEnd = gAramBase + (gAramSize - SPU_ARAM_SIZE);
    setHeapPendingSize(0x20);
    buf = (char *)operatorNewArray((void *)SPU_ARAM_SIZE, sZeroBufName);
    memset(buf, 0, SPU_ARAM_SIZE);
    ((void (*)(void *, void *, int, int))spuCopyAndFlush)((void *)gAramLastEnd, buf, SPU_ARAM_SIZE, 1);
    freeNewArrayBlock((int)buf);
    AIRegisterDMACallback((void *)SpuVoiceRefillCallback);
    spuRegisterResetCallback();
    OSCreateAlarm(lbl_804FC690);
    now = OSGetTime();
    /* the alarm that pumps stream data to the Wii remote speakers */
    OSSetPeriodicAlarm(lbl_804FC690, now, (unsigned int)(((*(unsigned int *)0x800000F8 >> 2) / 125000 * 0x65B9AB) / 8000), (void *)SpuSpeakerPumpCallback);
    one = lbl_80565128;
    vec = (float *)gRemoteSpeakerVolumes;
    vec[0] = one;
    vec[1] = one;
    vec[2] = one;
    vec[3] = one;
    KERNEL_AddResetCallback((void *)SpuResetCallback, &lbl_8055D1E0);
    gSpuRunning = 1;
    ((void (*)(void))spuSpeakerApplyConfiguredVolumes)();
}

/* One of the 32 voice channels of the pool at lbl_8055FF94 (0x580 bytes),
 * built by Spu_Init and walked by the per-frame mixer fn_802E5C2C. */
struct SpuChannel {
    int index;                  /* +0x00: channel number */
    void *voice;                /* +0x04: voice object from the pool allocator */
    float volume;               /* +0x08: volume, SND_SetVolume writes it */
    float pan;                  /* +0x0C: left/right pan, SND_SetPan */
    float rate;                 /* +0x10: playback rate, SND_SetRate */
    float surroundPan;          /* +0x14: surround pan, SND_SetSurroundPan */
    int auxFlags;               /* +0x18: auxiliary send flags, SND_SetAuxFlags */
    struct SpuSample *sample;   /* +0x1C: sample this channel plays, 0 when free */
    unsigned char active;       /* +0x20: channel is handed out */
    unsigned char playing;      /* +0x21: asked to play */
    unsigned char started;      /* +0x22: voice was started for it */
    unsigned char wantPlay;     /* +0x23: still wants to play */
    unsigned char wasPlaying;   /* +0x24: playing last frame */
    unsigned char adpcm;        /* +0x25: ADPCM (vs 16-bit) stream */
    unsigned char pad26[2];
    unsigned int playPos;       /* +0x28: DSP play position of the last frame */
};

/* One of the 256 sample slots of the pool at lbl_8055FF90 (0xB000 bytes),
 * filled by fn_802E5AE8 and released by SpuSampleReleaseRef. */
struct SpuSample {
    char name[0x20];            /* +0x00: file name, without its directory */
    int streamState;            /* +0x20: 1 while the sample is streamed */
    unsigned char unk24;        /* +0x24: ADPCM loop data present */
    unsigned char unk25;        /* +0x25 */
    unsigned char pad26[2];
    unsigned char loop[0x60];   /* +0x28: loop/ADPCM info copied from the blob */
    void *decode;               /* +0x88: decode(streamBuffer, len, decodeArg) */
    void *decodeArg;            /* +0x8C */
    void *streamBuffer;         /* +0x90: ring buffer fed to the DSP */
    int refCount;               /* +0x94: channels holding this sample */
    int activeChannels;         /* +0x98: instances still playing */
    unsigned int unk9C;         /* +0x9C: format/rate code of the blob */
    unsigned int size;          /* +0xA0: byte size, 0x40-aligned */
    float fA4;                  /* +0xA4 */
    float rate;                 /* +0xA8: playback rate copied into a channel */
    void *res;                  /* +0xAC: the loaded SFX0 blob */
};

/* Shuts the SPU layer down (the counterpart of Spu_Init): stops the
 * speaker-stream alarm and the mixer hook, then checks the pools for leaks --
 * any channel still handed out or sample still referenced panics with
 * "Spu: channel %s still in use" / "Spu: sample %s still in use" -- hands each
 * channel's voice object back to the allocator, frees the channel, sample and
 * slot pools, resets the debugger event state and the mix buffer size, and
 * frees the mix buffer itself. */
void Spu_Shutdown(void) {
    extern void OSCancelAlarm(void *);
    extern void voiceSndTeardownHook(void);
    extern void TRKGetFreeBuffer(void *);
    extern void TRKConstructEvent(void);
    extern void freeRingAllocBlock(void *);
    extern char lbl_8034D450[]; /* "Spu: channel %s still in use" */
    extern char lbl_8034D470[]; /* "Spu: sample %s still in use" */
    extern unsigned char lbl_804FC690[]; /* alarm for the speaker stream */
    extern char lbl_8055FFA5;   /* SPU layer running */
    extern int lbl_8055FF84;    /* mix buffer size */
    extern void *lbl_8055FFB0;  /* mix buffer */
    int channelByteOffset;
    int idx;
    int sampleCount;
    OSCancelAlarm(lbl_804FC690);
    lbl_8055FFA5 = 0;
    voiceSndTeardownHook();
    idx = 0;
    channelByteOffset = 0;
    do {
        struct SpuChannel *channel = (struct SpuChannel *)(lbl_8055FF94 + channelByteOffset);
        if (channel->active != 0) {
            Abend_Panic(lbl_8034D450, channel->sample);
        }
        /* the voice object is reached through the pool base each time */
        TRKGetFreeBuffer(((struct SpuChannel *)(lbl_8055FF94 + channelByteOffset))->voice);
        idx++;
        ((struct SpuChannel *)(lbl_8055FF94 + channelByteOffset))->voice = 0;
        channelByteOffset += 0x2C;
    } while (idx < 0x20);
    sampleCount = 0;
    idx = 0;
    do {
        struct SpuSample *sample = (struct SpuSample *)((unsigned char *)lbl_8055FF90 + idx);
        if (sample->refCount > 0) {
            Abend_Panic(lbl_8034D470, sample->name);
        }
        sampleCount++;
        idx += 0xB0;
    } while (sampleCount < 0x100);
    freeNewArrayBlock((int)lbl_8055FF94);
    lbl_8055FF94 = 0;
    freeNewArrayBlock((int)lbl_8055FF90);
    lbl_8055FF90 = 0;
    freeNewArrayBlock((int)gSpuSoundSlotTable);
    gSpuSoundSlotTable = 0;
    TRKReadBuffer_ui32();
    TRKConstructEvent();
    lbl_8055FF84 = 0;
    if (lbl_8055FFB0 != 0) {
        freeRingAllocBlock(lbl_8055FFB0);
        lbl_8055FFB0 = 0;
    }
}

/* Empty SPU voice-layer routine at slot +0x40 of the voice device backend's
 * vtable. The "Voice Mixer" device forwards to it from voiceMixerDeviceNoopSlot40, but this
 * build does nothing here (the "Null Mixer" device's slot is empty too). */
/* Empty SPU voice-layer method at voice-backend vtable slot +0x40; the Voice Mixer forwards here, and the Null Mixer answers the same slot with its own empty stub. */ void spuVoiceDeviceNoopSlot40(void) {
}

/* Empty SPU voice-layer routine at slot +0x44 of the voice device backend's
 * vtable. The "Voice Mixer" device forwards to it from voiceMixerDeviceNoopSlot44, but this
 * build does nothing here (the "Null Mixer" device's slot is empty too). */
/* Empty SPU voice backend vtable slot +0x44 stub; voiceMixerDeviceNoopSlot44 forwards here, and this build does nothing. */ void voiceBackendNoopSlot44(void) {
}

#pragma dont_inline on
#pragma scheduling invalid_target
/* Allocates the next voice/sample object and stores it in the sound-name slot
 * table; returns 1 on success, 0 if the table is full or allocation failed. */
int Spu_CacheVoiceObject(void) {
    /* Allocate a voice object (fn_802E5AE8 reads the sound name still in r3) and
     * cache it in the next slot; fail when the 256-entry table is full or the
     * allocation returned 0. */
    if (gSpuSoundSlotCount < 0x100) {
        gSpuSoundSlotTable[gSpuSoundSlotCount] = (int)fn_802E5AE8();
        if (gSpuSoundSlotTable[gSpuSoundSlotCount] == 0)
            return 0;
        gSpuSoundSlotCount = gSpuSoundSlotCount + 1;
        return 1;
    }
    return 0;
}
#pragma scheduling on
#pragma dont_inline reset

#pragma dont_inline Spu_CacheVoiceObject
/* One slot of the sound-name queue gSpuSoundNameQueue (8 slots, count gSpuSoundNameCount),
 * which holds the resource-directory names currently being played. */
#define SFX_NAME_SLOT_SIZE 0x20

/* forEachResourceEntry resource-directory callback used by queueSndResourceDirectory: allocate a voice
 * object for every loaded entry of the directory, whatever its type. It is a
 * plain tail call to Spu_CacheVoiceObject, so the entry pointer still in r3 reaches
 * fn_802E5AE8 and the allocate/continue result flows back to forEachResourceEntry, which
 * stops the walk at the first entry that cannot be allocated. */
/* forEachResourceEntry callback used by queueSndResourceDirectory: tail-call Spu_CacheVoiceObject so the directory entry still in r3 gets a voice object. */ void SpuVoiceAllocateCallback(void) {
    Spu_CacheVoiceObject();
}

/* FourCC of the sample blobs SFXLoad loads, found at a resource entry's data. */
#define TAG_SFX0 0x53465830
extern unsigned char gSpuSoundNameQueue[]; /* sound-name queue: 0x20-byte NUL-terminated names */
extern int gSpuSoundNameCount;             /* sound-name queue: names in use */
extern int gSpuSoundSlotCount;             /* voice table gSpuSoundSlotTable: entries in use */
extern int *gSpuSoundSlotTable;            /* voice objects allocated by fn_802E5AE8 */
extern void queueAndWaitForResourceSet(unsigned char *);
extern void forEachResourceEntry(void (*)(void), int, unsigned char *);
extern int Spu_CacheVoiceObject(void);
#pragma dont_inline Spu_CacheVoiceObject
/* forEachResourceEntry resource-directory walk callback: cache a voice object for each
 * loaded entry tagged 'SFX0'; other entry types are skipped by returning 1. */
int Spu_CacheSfx0Voices(void *entry, int dataTag) {
    if (dataTag == TAG_SFX0) return Spu_CacheVoiceObject();
    return 1;
}

/* Queue a resource directory to play: copy its name into the next slot of the
 * sound-name queue (gSpuSoundNameQueue, count gSpuSoundNameCount), hand the name to the
 * resource system, then walk the directory's loaded entries and allocate a
 * voice object for every one of them (SpuVoiceAllocateCallback), stopping at the first
 * failure. Spu_QueueSfxDirectory is the same thing restricted to 'SFX0' entries. */
  void queueSndResourceDirectory(unsigned char *dirName) {
    const unsigned char *copySrc = dirName;
    int bytesLeft;
    unsigned char *slot;
    unsigned char ch;
    slot = gSpuSoundNameQueue + (gSpuSoundNameCount++ << 5);
    bytesLeft = SFX_NAME_SLOT_SIZE;
    goto copy;
slot_check:
    if (--bytesLeft > 0)
        goto copy;
    slot[-1] = 0;
    goto done;
copy:
    ch = *copySrc++;
    *slot++ = ch;
    if ((signed char)ch != 0)
        goto slot_check;
done:
    queueAndWaitForResourceSet(dirName);
    forEachResourceEntry((void (*)())SpuVoiceAllocateCallback, 0, dirName);
}

extern int sprintf(char *, const char *, ...);
#pragma scheduling invalid_target
/* Builds a SPU resource path from a directory and name, logs it, and warns if it cannot be cached. */
void Spu_CacheVoiceByPath(int dirName, int fileName) {
#define sResourcePathFmt lbl_8055D1E4      /* "*%s/%s" */
#define sCachingFmt      lbl_8034D490      /* "Spu: caching %s" */
#define sCacheFailedFmt  lbl_8034D4A0      /* "Spu: couldn't cache %s" */
#define Abend_warn ((void (*)(char *, char *, ...))Abend_Log)
    /* Build a SPU resource path from a directory and name, log it, and warn if caching fails. */
    char voicePath[0x108];

    sprintf(voicePath, sResourcePathFmt, dirName, fileName);
    Abend_warn(sCachingFmt, voicePath);
    if (((int (*)(char *))Spu_CacheVoiceObject)(voicePath) == 0) {
        Abend_warn(sCacheFailedFmt, voicePath);
    }
#undef Abend_warn
#undef sCacheFailedFmt
#undef sCachingFmt
#undef sResourcePathFmt
}
#pragma scheduling on
/* Queue an SFX0 sound directory for playback: copy its name (up to 0x20 bytes,
 * NUL-terminated) into the next slot of the sound-name queue gSpuSoundNameQueue
 * (count gSpuSoundNameCount), request the directory from the resource loader
 * queueAndWaitForResourceSet, then walk its loaded entries and allocate a voice
 * object for each one tagged 'SFX0' via Spu_CacheSfx0Voices, stopping at the
 * first failure. */
void Spu_QueueSfxDirectory(unsigned char *sfxDirName) {
    const unsigned char *src = sfxDirName;
    int remaining;
    unsigned char *slot;
    unsigned char c;
    slot = gSpuSoundNameQueue + (gSpuSoundNameCount++ << 5);
    remaining = SFX_NAME_SLOT_SIZE;
    goto copy;
slot_check:
    if (--remaining > 0)
        goto copy;
    slot[-1] = 0;
    goto done;
copy:
    c = *src++;
    *slot++ = c;
    if ((signed char)c != 0)
        goto slot_check;
done:
    queueAndWaitForResourceSet(sfxDirName);
    forEachResourceEntry((void (*)())Spu_CacheSfx0Voices, 0, sfxDirName);
}

extern void SpuSampleReleaseRef(void *);
void Spu_shutdown(void) {
    /* Shut down SPU state: release every allocated sound slot, finalize every
     * queued sound name, and reset both counts to zero. */
    int slotIndex;
    int nameIndex;
    unsigned char *name;

    for (slotIndex = 0; slotIndex < gSpuSoundSlotCount; slotIndex++) {
        SpuSampleReleaseRef((void *)gSpuSoundSlotTable[slotIndex]);
    }
    gSpuSoundSlotCount = 0;
    for (nameIndex = 0, name = gSpuSoundNameQueue; nameIndex < gSpuSoundNameCount; name += 0x20, nameIndex++) {
        releaseResourceSetStub(name);
    }
    gSpuSoundNameCount = 0;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma opt_strength_reduction off
void *fn_802E5AE8(char *arg0)
{
int __repair_literal;

  extern char lbl_8034D210[];
  extern float lbl_80565138;
  extern float lbl_8056513C;
  extern char *gameStrrchr(char *, int);
  extern int stricmp(const char *, const char *);
  extern char *strcpy(char *, const char *);
  struct Res
  {
    unsigned int size;
    unsigned int unk4;
    unsigned char unk8;
    unsigned char unk9;
    short unkA;
    unsigned short unkC;
    short unkE;
    unsigned int unk10;
    unsigned char pad14[0xC];
    unsigned char data[0x60];
  };
  char *msg = lbl_8034D210;
  char *name;
  char *found;
  int off;
  int i;
  int freeIdx;
  unsigned int unk4;
  unsigned int aligned;
  float f31;
  float f30;
  struct Res *res;
  char *slot;
  int flag;
  found = gameStrrchr(arg0, 0x2F);
  if (found != 0)
  {
    name = found + 1;
  }
  else
  {
    name = arg0;
  }
  freeIdx = -1;
  i = 0;
  off = 0;
  for (; i < 0x100; i++, off += 0xB0)
  {
    slot = ((char *) lbl_8055FF90) + off;
    if ((*((int *) (slot + 0x94))) != 0)
    {
      if ((stricmp(name, slot) == 0) && ((*((int *) ((((char *) lbl_8055FF90) + off) + 0x20))) == 0))
      {
        slot = ((char *) lbl_8055FF90) + (i * 0xB0);
        *((int *) (slot + 0x94)) = (*((int *) (slot + 0x94))) + 1;
        return ((char *) lbl_8055FF90) + (i * 0xB0);
      }
    }
    else
      if (freeIdx < 0)
    {
      freeIdx = i;
    }
  }
__repair_literal = 0;


  if (freeIdx < __repair_literal)
  {
    Abend_Panic(msg + 0x2A8, arg0);
  }
  res = (struct Res *) SFXLoad(arg0);
  if (res == 0)
  {
    return 0;
  }
  res->unkC = 0xCFFE;
  if (res->unkC != 0xCFFE)
  {
    Abend_Panic(msg + 0x2C4, arg0);
  }
  f31 = ((float) (res->size >> 1)) / lbl_80565138;
  aligned = (res->size + 0x3F) & (~0x3F);
  if (res->unk9 == 1)
  {
    f31 *= lbl_8056513C;
  }
  f30 = ((float) res->unk10) / lbl_80565138;
  slot = ((char *) lbl_8055FF90) + (freeIdx * 0xB0);
  memset(slot, 0, 0xB0);
  unk4 = res->unk4;
  if (unk4 & 0x1F)
  {
    Abend_Panic(msg + 0x2FC, name, unk4);
  }
  *((unsigned int *) (slot + 0xA0)) = aligned;
  *((int *) (slot + 0x94)) = 1;
  *((int *) (slot + 0x20)) = 0;
  flag = res->unk9 == 1;
  slot[0x24] = flag;
  slot[0x25] = res->unk8 != 0;
  if (flag)
  {
    memcpy(slot + 0x28, res->data, 0x60);
  }
  else
  {
    memset(slot + 0x28, 0, 0x60);
  }
  *((int *) (slot + 0x98)) = 0;
  *((float *) (slot + 0xA8)) = f30;
  *((float *) (slot + 0xA4)) = f31 / f30;
  strcpy(slot, name);
  *((unsigned int *) (slot + 0x9C)) = unk4;
  *((void **) (slot + 0xAC)) = res;
  return slot;
}
#pragma pop
/* SpuSample_release: decrement a sample's reference count, panicking if the last reference is dropped while channels still use it, and free its loaded SFX0 resource when the count reaches zero. */
/* Decrement a sample's reference count; panic if the last reference is dropped while channels still use it, and free its loaded SFX0 resource when the count reaches zero. */ void SpuSampleReleaseRef(void *sample) {
    if (*(int *)((char *)sample + SPU_SAMPLE_REF_COUNT_OFFSET) == 1 &&
        *(int *)((char *)sample + SPU_SAMPLE_ACTIVE_CHANNELS_OFFSET) > 0) {
        Abend_panic(sSampleStillInUseFmt, sample,
                    *(int *)((char *)sample + SPU_SAMPLE_ACTIVE_CHANNELS_OFFSET));
    }
    if ((*(int *)((char *)sample + SPU_SAMPLE_REF_COUNT_OFFSET) -= 1) == 0 &&
        *(int *)((char *)sample + SPU_SAMPLE_RESOURCE_OFFSET) != 0) {
        Resource_release(*(void **)((char *)sample + SPU_SAMPLE_RESOURCE_OFFSET));
        *(int *)((char *)sample + SPU_SAMPLE_RESOURCE_OFFSET) = 0;
    }
}
#pragma ppc_psq_save reset
extern void *lbl_8055FF90;
extern float lbl_80565128, lbl_80565148;
extern char lbl_8034D554[], lbl_8034D578[];
extern void setHeapPendingSize(int);
extern void selectHeapRing(void);
extern void *operatorNewArray(void *, char *);

/* Creates a streaming SpuSample in a free pool slot: allocates a zeroed stream
 * buffer of bufSize bytes under the "stream_buf" name, initializes the sample's
 * fields and decode callback, copies name into the slot, and returns the slot. */
void *Spu_createStreamSample(const char *name, unsigned int bufSize, int hasAdpcmData, int decodeFn, int decodeArg) {
    #define sNoStreamSamplesFmt lbl_8034D554 /* "spu: out of samples for stream %s" */
    #define sStreamBufName      lbl_8034D578 /* "stream_buf" */
    int i, freeSlot = -1;
    unsigned char *walker = (unsigned char *)lbl_8055FF90;
    char *sample, *nameDst;
    const char *nameSrc = name;
    unsigned char ch;
    float lengthValue, rateValue;
    for (i = 0; i < 0x100; walker += 0xB0, i++) if (*(int *)(walker + 0x94) == 0) { freeSlot = i; break; }
    if (freeSlot < 0) Abend_Panic(sNoStreamSamplesFmt, (int)name);
    sample = (char *)lbl_8055FF90 + freeSlot * 0xB0;
    memset(sample, 0, 0xB0);
    setHeapPendingSize(0x80); selectHeapRing();
    *(void **)(sample + 0x90) = operatorNewArray((void *)bufSize, sStreamBufName);
    memset(*(void **)(sample + 0x90), 0, bufSize);
    rateValue = 1.0f;
    sample[0x25] = 1;
    *(void **)(sample + 0x9C) = (void *)((unsigned int)*(void **)(sample + 0x90) + 0x80000000);
    lengthValue = 1000.0f;
    *(unsigned int *)(sample + 0xA0) = bufSize;
    *(int *)(sample + 0x94) = 1; *(int *)(sample + 0x20) = 1;
    sample[0x24] = (hasAdpcmData == 1);
    *(int *)(sample + 0x88) = decodeFn; *(int *)(sample + 0x8C) = decodeArg; *(int *)(sample + 0x98) = 0;
    *(float *)(sample + 0xA8) = rateValue;
    *(float *)(sample + 0xA4) = lengthValue;
    nameDst = sample; i = 0x20;
    goto copy;
chk:
    if (--i > 0) goto copy;
    nameDst[-1] = 0;
    goto end;
copy:
    ch = *nameSrc++;
    *nameDst++ = ch;
    if ((signed char)ch != 0) goto chk;
end:
    return sample;
    #undef sStreamBufName
    #undef sNoStreamSamplesFmt
}

// Free the audio buffer/region owned by this object and clear its state fields.
void Spu_freeStreamBuffer(void *sample) {
    #define sStreamStillInUseFmt lbl_8034D584 /* "Spu: stream %s still in use by %d channels" */
    /* Free a stream sample's audio buffer, panicking first if channels still use it,
       then clear the buffer pointer and state field. */
    if (*(int *)((char *)sample + 0x98) > 0) {
        Abend_panic(sStreamStillInUseFmt, sample, *(int *)((char *)sample + 0x98));
    }
    freeNewArrayBlock(*(int *)((char *)sample + 0x90));
    *(int *)((char *)sample + 0x90) = 0;
    *(int *)((char *)sample + 0x94) = 0;
    #undef sStreamStillInUseFmt
}

float SpuSampleGetLength(void *sample) {
    /* Return an SPU sample's stored length in seconds (+0xA4), or 0.0f when no sample is loaded. */
    if (sample != 0) return *(float *)((char *)sample + 0xA4);
    return lbl_8056512C;
}

extern unsigned char *lbl_8055FF94;
extern int OSDisableInterrupts(void);
extern int OSEnableInterrupts(int);
__declspec(section ".sdata") extern unsigned char *lbl_8055FF94;
#pragma scheduling invalid_target
/* Allocate a free SPU voice channel for the given sample and initialize it for playback. */
/* Allocate a free SPU voice channel for the given sample and initialize it for playback. */ void *spuChannelAllocate(void *sample) {
    struct SpuChannel *channel;
    int slot;

    for (slot = 0; slot < SPU_CHANNEL_COUNT; slot++) {
        channel = (struct SpuChannel *)(gSpuChannels + (slot % SPU_CHANNEL_COUNT) * SPU_CHANNEL_SIZE);
        if (channel->active == 0) {
            OSDisableInterrupts();
            channel->active = 1;
            channel->sample = (struct SpuSample *)sample;
            channel->volume = 1.0f;
            channel->pan = 0.0f;
            channel->surroundPan = 1.0f;
            channel->auxFlags = 0;
            channel->rate = ((struct SpuSample *)sample)->rate;
            channel->wantPlay = 0;
            channel->adpcm = 0;
            ((struct SpuSample *)sample)->activeChannels += 1;
            channel->playing = 1;
            channel->started = 0;
            channel->playPos = 0;
            ((void (*)(void))OSEnableInterrupts)();
            ++gSpuActiveVoices;
            return channel;
        }
    }
    return 0;
}
#pragma scheduling on
/* Release an SPU voice channel: panic if it was still marked playing, drop the sample's active-channel count, clear the in-use flag, and decrement the global active voice count. */ /* Release an SPU voice channel: warn if still playing, drop the sample's active-channel count, clear the in-use flag, decrement the global active voice count. */ void spuChannelRelease(void *channel) {
    /* Release an SPU voice channel: if it was still marked playing, log the
       channel and sample; drop the sample's active-channel count, clear the
       channel's in-use flag, and decrement the global active voice count. */
    if (((unsigned char *)channel)[0x23] != 0) {
        Abend_Panic(sChannelStillPlayingFmt, *(int *)channel, *(void **)((char *)channel + 0x1C));
    }
    {
        void *sample = *(void **)((char *)channel + 0x1C);
        *(int *)((char *)sample + SPU_SAMPLE_ACTIVE_CHANNELS_OFFSET) -= 1;
    }
    ((unsigned char *)channel)[0x20] = 0;
    gSpuActiveVoices -= 1;
}

/* SND_Start: start this SPU voice from the beginning by clearing its ADPCM flag
 * (+0x25) and marking it as wanting to play (+0x23). */
/* SND_Start: begin playback from the start by clearing the channel's ADPCM flag (+0x25) and setting wantPlay (+0x23). */ void spuChannelStart(void *channel) {
    ((struct SpuChannel *)channel)->adpcm = 0;
    ((struct SpuChannel *)channel)->wantPlay = 1;
}

/* SND_StartLoop: if the channel is not already wanting to play, set its ADPCM/loop flag and mark it wanting to play. */
void spuChannelStartLoop(void *channel) {
    if (((struct SpuChannel *)channel)->wantPlay == 0) {
        ((struct SpuChannel *)channel)->adpcm = 1;
        ((struct SpuChannel *)channel)->wantPlay = 1;
    }
}

/* SND_Stop: clear the channel's want-play flag so the mixer stops it after the current frame. */
void spuChannelStop(void *channel) {
    ((struct SpuChannel *)channel)->wantPlay = 0;
}

#define SoundOutputMode lbl_8055FF8C /* 0 = mono, 2 = surround */
#define PanCenter lbl_8056512C
#define SurroundPanDefault lbl_80565128
/* SND_SetVolume: set a voice channel's volume (+0x08); the voice mixer in
 * src/game/voicesnd.c rewrites it every frame with the speaker's volume scaled
 * by the voice's own level and distance falloff. */
/* Set a voice channel's volume field (SND_SetVolume, SpuChannel.volume at +0x08). */ void spuSetVoiceVolume(void *voice, float volume) {
    ((struct SpuChannel *)voice)->volume = volume;
}

void spuSetVoicePan(void *voice, float pan) {
    /* Set a voice's pan, forcing it to center (0.0) when the sound output mode is mono. */
    if (SoundOutputMode != 0) {
        *(float *)((char *)voice + 0xC) = pan;
        return;
    }
    *(float *)((char *)voice + 0xC) = PanCenter;
}

void spuSetVoiceSurroundPan(void *voice, float surroundPan) {
    /* Set a voice channel's surround pan, forcing it to the default (1.0) unless sound output is in surround mode (2). */
    if ((int)SoundOutputMode == 2) {
        ((struct SpuChannel *)voice)->surroundPan = surroundPan;
        return;
    }
    ((struct SpuChannel *)voice)->surroundPan = SurroundPanDefault;
}

/* Set a voice handle's playback rate (offset 0x10), the field SND_SetRate writes. */
/* Set a voice handle's playback rate (SND_SetRate, offset 0x10). */ void spuSetVoiceRate(void *voice, float rate) { *(float *)((char *)voice + 0x10) = rate; }

/* No-op voice-parameter setter: the sound mixer passes a voice handle and the
 * float from the sound's unused +0x2C field here, but this build discards it. */
/* No-op voice-parameter setter: the mixer passes a voice handle and the sound's unused +0x2C float, and this build discards both. */ void spuSetVoiceUnused2C(void) {}

/* No-op voice-parameter setter: the sound mixer passes a voice handle and the
 * float from the sound's unused +0x30 field here, but this build discards it. */
/* No-op voice-parameter setter: mixer callers pass a voice handle and a float; this build discards both. */ void setVoiceUnusedParam(void) {}

/* No-op voice-parameter setter: the sound mixer passes a voice handle and the
 * float from the sound's unused +0x34 field here, but this build discards it. */
/* No-op voice-parameter setter: the mixer passes a voice handle and the sound's unused +0x34 float, and this build discards them. */ void voiceSetParamDiscardNoop(void) {}

/* Set a voice handle's auxiliary send flags (SND_SetAuxFlags, offset 0x18). */ void spuSetVoiceAuxFlags(void* voice, int flags) {
    // Set a voice handle's auxiliary send flags (SND_SetAuxFlags), stored at +0x18.
    *(int*)((char*)voice + 0x18) = flags;
}

/* Set the volume of one Wii Remote speaker channel. */
void SpuSpeaker_SetVolume(int channel, float volume) {
    gRemoteSpeakerVolumes[channel] = volume;
}

/* Set the sound output mode (0 = mono, 2 = surround). */
void spuSetSoundMode(int mode) {
    SoundOutputMode = (void *)mode;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void voiceMixerUpdate(void) {
    extern char lbl_8055FFA4;
    extern char lbl_8055FFA6;
    extern int lbl_8055D1D0;
    extern int lbl_8055FF88;
    extern int gSpeakerActiveMask;
    extern int lbl_8055FFAC;
    extern char lbl_8034D210[];
    extern int lbl_804FC658[];
    extern void AXSetVoiceState(int, int);
    extern int OSRestoreInterrupts(int);
    extern void TRKSetCCMode(int);
    extern void SetVoiceMixMode(void *, int);
    extern void spuSetVoiceType(int, int);
    extern void AXUpdateVoiceParams(void *, void *);
    extern void AXSetVoiceVolumeDelta(void *, void *);
    extern void AXSetVoiceSampleAddress(void *, void *);
    extern void AXSetVoiceAdpcmParams(void *, void *);
    extern void AXSetVoiceSrcParams(void *, void *);
    extern void AXSetVoiceTempo(void *, float);
    extern void AXSetVoiceRemoteMixEnable(void *, int);
    extern void AXSetVoiceRemoteMix(void *, void *);
    extern int isDvdDriveActive(void);
    extern int HomeMenu_isActive(void);
    int off;
    int flags;
    int irq;
    int i;
    unsigned char *v;
    int wasPlaying;
    unsigned char *s;
    unsigned int r16;
    unsigned int sp100[24];
    unsigned short spD8[20];
    unsigned short spB0[20];
    unsigned short sp80[24];
    unsigned short sp60[16];
    unsigned short sp50[8];
    unsigned short sp40[8];
    unsigned short sp30[8];
    unsigned short sp20[8];
    unsigned short sp10[8];
    unsigned short spC[2];
    unsigned short sp8[2];
    char *msg = lbl_8034D210;
    float f0, f1, f2, f4;
    int mixed;
    if ((unsigned char)lbl_8055FFA4 != 0) {
        lbl_8055FFA4 = 0;
        lbl_8055FFA6 = 1;
        flags = 0;
        if ((int)lbl_8055FF8C != lbl_8055D1D0) {
            lbl_8055D1D0 = (int)lbl_8055FF8C;
            ((void (*)(char *, ...))Abend_Log)(msg + 0x3C4);
            switch ((int)lbl_8055FF8C) {
            case 0:
            case 1:
                TRKSetCCMode(0);
                break;
            case 2:
                TRKSetCCMode(2);
                break;
            default:
                ((void (*)(char *, ...))Abend_Panic)(msg + 0x3E0);
                break;
            }
        }
        mixed = (HomeMenu_isActive() != 0 || isDvdDriveActive() != 0);
        irq = OSDisableInterrupts();
        i = 0;
        off = 0;
        do {
            v = lbl_8055FF94 + off;
            wasPlaying = VU8(0x24);
            VU8(0x24) = VU8(0x23);
            if ((wasPlaying != 0 && VU8(0x23) == 0) || (VU8(0x21) != 0 && VU8(0x22) == 0)) {
                AXSetVoiceState(VI(4), 0);
                wasPlaying = 0;
                memset(&spC[0], 0, 4);
                AXSetVoiceVolumeDelta(*(void **)(v + 4), &spC[0]);
            }
            if (VU8(0x20) != 0) {
                if (VU8(0x21) != 0 && VU8(0x22) == 0) {
                    VU8(0x22) = 1;
                } else {
                    if (VU8(0x21) != 0 && VU8(0x23) != 0) {
                        VU8(0x21) = 0;
                        wasPlaying = 0;
                        s = *(unsigned char **)(v + 0x1C);
                        if (SI(0x20) == 0 && s[0x24] == 0) {
                            unsigned int u;
                            spuSetVoiceType(VI(4), 0);
                            r16 = (int)SU(0x9C) / 2;
                            memset(&sp50[0], 0, 0x10);
                            sp50[0] = VU8(0x25);
                            sp50[1] = 10;
                            if (VU8(0x25) != 0) {
                                sp50[2] = r16 >> 16;
                                sp50[3] = r16;
                            } else {
                                int h = lbl_8055FF88 / 2;
                                sp50[2] = (unsigned int)h >> 16;
                                sp50[3] = h;
                            }
                            u = r16 + (int)SU(0xA0) / 2 - 1;
                            sp50[6] = r16 >> 16;
                            sp50[7] = r16;
                            sp50[4] = u >> 16;
                            sp50[5] = u;
                            AXSetVoiceSampleAddress(*(void **)(v + 4), &sp50[0]);
                        } else if (SI(0x20) == 0 && s[0x24] != 0) {
                            unsigned int u;
                            spuSetVoiceType(VI(4), 0);
                            r16 = SU(0x9C) * 2 + 2;
                            memset(&sp40[0], 0, 0x10);
                            sp40[0] = VU8(0x25);
                            sp40[1] = 0;
                            if (VU8(0x25) != 0) {
                                u = r16 + SU(0x38);
                                sp40[2] = u >> 16;
                                sp40[3] = u;
                            } else {
                                u = lbl_8055FF88 * 2 + 2;
                                sp40[2] = u >> 16;
                                sp40[3] = u;
                            }
                            u = r16 + SU(0x3C) - 2;
                            sp40[6] = r16 >> 16;
                            sp40[4] = u >> 16;
                            sp40[5] = u;
                            sp40[7] = r16;
                            memset(&spD8[0], 0, 0x28);
                            memcpy(&spD8[0], s + 0x44, 0x20);
                            spD8[16] = *(unsigned short *)(s + 0x64);
                            spD8[17] = *(unsigned short *)(s + 0x66);
                            spD8[18] = *(unsigned short *)(s + 0x68);
                            spD8[19] = *(unsigned short *)(s + 0x6A);
                            AXSetVoiceSampleAddress(*(void **)(v + 4), &sp40[0]);
                            AXSetVoiceAdpcmParams(*(void **)(v + 4), &spD8[0]);
                        } else if (SI(0x20) == 1 && s[0x24] == 0) {
                            unsigned int u;
                            spuSetVoiceType(VI(4), 0);
                            r16 = (int)SU(0x9C) / 2;
                            memset(&sp30[0], 0, 0x10);
                            sp30[0] = 1;
                            sp30[1] = 10;
                            sp30[2] = r16 >> 16;
                            u = r16 + (SU(0xA0) >> 1) - 1;
                            sp30[3] = r16;
                            sp30[4] = u >> 16;
                            sp30[5] = u;
                            sp30[6] = r16 >> 16;
                            sp30[7] = r16;
                            AXSetVoiceSampleAddress(*(void **)(v + 4), &sp30[0]);
                            *(float *)(s + 0xA8) = 2.0f;
                        } else if (SI(0x20) == 1) {
                            unsigned int u;
                            spuSetVoiceType(VI(4), 1);
                            r16 = SU(0x9C) * 2 + 2;
                            memset(&sp20[0], 0, 0x10);
                            sp20[0] = 1;
                            sp20[1] = 0;
                            sp20[2] = r16 >> 16;
                            sp20[3] = r16;
                            sp20[6] = r16 >> 16;
                            u = r16 + SU(0xA0) * 2 - 3;
                            sp20[7] = r16;
                            sp20[4] = u >> 16;
                            sp20[5] = u;
                            memset(&sp100[0], 0, 0x60);
                            (*(void (**)(void *, unsigned int, int))(s + 0x88))(&sp100[0], 0x60, SI(0x8C));
                            *(float *)(s + 0xA8) = (float)sp100[2] / 22050.0f;
                            (*(void (**)(void *, unsigned int, int))(s + 0x88))(*(void **)(s + 0x90), SU(0xA0), SI(0x8C));
                            DCFlushRange(*(void **)(s + 0x90), SU(0xA0));
                            AXSetVoiceSampleAddress(*(void **)(v + 4), &sp20[0]);
                            memset(&spB0[0], 0, 0x28);
                            memcpy(&spB0[0], &sp100[7], 0x20);
                            spB0[16] = *(unsigned short *)((char *)sp100 + 0x3C);
                            spB0[17] = *(unsigned short *)((char *)sp100 + 0x3E);
                            spB0[18] = *(unsigned short *)((char *)sp100 + 0x40);
                            spB0[19] = *(unsigned short *)((char *)sp100 + 0x42);
                            AXSetVoiceAdpcmParams(*(void **)(v + 4), &spB0[0]);
                        } else {
                            ((void (*)(char *, ...))Abend_Panic)(msg + 0x3F8);
                        }
                        memset(&sp10[0], 0, 0xE);
                        sp10[0] = 1;
                        sp10[1] = 0;
                        sp10[2] = 0;
                        SetVoiceMixMode(*(void **)(v + 4), 1);
                        AXSetVoiceSrcParams(*(void **)(v + 4), &sp10[0]);
                    }
                    if (VU8(0x23) != 0) {
                        if (mixed != 0) f1 = 0.0f;
                        else f1 = *(float *)(*(unsigned char **)(v + 0x1C) + 0xA8) * (0.6890625f * VF(0x10));
                        AXSetVoiceTempo(*(void **)(v + 4), f1);
                        memset(&sp8[0], 0, 4);
                        f0 = VF(8);
                        if (1.0f < f0) f0 = 1.0f;
                        sp8[1] = 0;
                        sp8[0] = 0.75f * (32767.0f * f0);
                        if (mixed != 0) sp8[0] = 0;
                        AXSetVoiceVolumeDelta(*(void **)(v + 4), &sp8[0]);
                        memset(&sp80[0], 0, 0x30);
                        f1 = 1.0f - VF(0xC);
                        f1 = f1 < 1.0f ? f1 : 1.0f;
                        f4 = 1.0f + VF(0xC);
                        f4 = f4 < 1.0f ? f4 : 1.0f;
                        f2 = 1.0f + VF(0x14);
                        f2 = f2 < 1.0f ? f2 : 1.0f;
                        f0 = 1.0f - VF(0x14);
                        f0 = f0 < 1.0f ? f0 : 1.0f;
                        sp80[0] = 32767.0f * (f1 * f2);
                        sp80[2] = 32767.0f * (f4 * f2);
                        sp80[16] = 32767.0f * (f1 * f0);
                        sp80[12] = 32767.0f * (f4 * f0);
                        AXUpdateVoiceParams(*(void **)(v + 4), &sp80[0]);
                        r16 = VI(0x18);
                        flags |= r16;
                        if (r16 != 0) AXSetVoiceRemoteMixEnable(*(void **)(v + 4), 1);
                        else AXSetVoiceRemoteMixEnable(*(void **)(v + 4), 0);
                        memset(&sp60[0], 0, 0x20);
                        if (r16 & 1) {
                            short t = ((unsigned short (*)(float))volumeToSample)(gRemoteSpeakerVolumes[0] * VF(8));
                            sp60[0] = t;
                            sp60[2] = t;
                        }
                        if (r16 & 2) {
                            short t = ((unsigned short (*)(float))volumeToSample)(gRemoteSpeakerVolumes[1] * VF(8));
                            sp60[4] = t;
                            sp60[6] = t;
                        }
                        AXSetVoiceRemoteMix(*(void **)(v + 4), &sp60[0]);
                    }
                    if (VU8(0x23) != 0 && wasPlaying == 0) AXSetVoiceState(VI(4), 1);
                }
            }
            i++;
            off += 0x2C;
        } while (i < 0x20);
        OSRestoreInterrupts(irq);
        r16 = lbl_8055FFAC;
        lbl_8055FFAC = r16 + 1;
        lbl_804FC658[r16] = flags;
        if ((int)(r16 + 1) >= 10) lbl_8055FFAC = 0;
        for (i = 0; i < 10; i++) {
            flags |= lbl_804FC658[i];
        }
        gSpeakerActiveMask = flags;
        lbl_8055FFA6 = 0;
    }
}
#pragma pop
/* SND_Name: return the default sound-resource name, the shared "!!" string shown
 * for resources that have no name. The resource argument callers pass is ignored. */
/* Return the shared "!!" default name (gDefaultSoundResourceName) for sound resources that have no name; the resource argument callers pass is ignored. */ int* getDefaultSoundResourceName(void) {
    return &gDefaultSoundResourceName;
}

/* SPU reset callback: raise gSpuResetPending so the SPU driver knows the hardware
   was reset and re-initializes itself on its next pass. */
void flagSpuReset(void) {
    gSpuResetPending = 1;
}

/* Kernel reset notification meaning "a real reset happened". */
#define KERNEL_RESET_NOTIFY 1

/* SPU reset callback registered with KERNEL_AddResetCallback: on a real reset
 * notification, invoke the routine that flags the SPU to reset itself. Always
 * returns 0. */
/* SPU reset callback (registered with KERNEL_AddResetCallback): on a KERNEL_RESET_NOTIFY it invokes flagSpuReset to flag the SPU for re-init; always returns 0. */ int spuResetCallback(int resetRequest) {
    if (resetRequest == KERNEL_RESET_NOTIFY) {
        callCallbackIfSet(flagSpuReset);
    }
    return 0;
}

#pragma scheduling invalid_target
/* Run the SPU idle hook, then register spuResetCallback under the "DTK" tag in the kernel reset list. */ /* Register the SPU reset handler under the "DTK" tag in the kernel reset list. */ void spuRegisterResetCallback(void) {
    /* Call the SPU idle hook, then register the SPU reset callback under the "DTK" tag in the kernel reset list. */
    spuIdleNoop();
    KERNEL_AddResetCallback(spuResetCallback, &gSpuResetCallbackTag);
}
#pragma scheduling on
/* No-op sound-system teardown hook: called from the SPU shutdown (Spu_Shutdown)
 * and VoiceSoundMixer::End (endVoiceMixer); this build leaves it empty. */
/* No-op sound-system teardown hook: called from Spu_Shutdown and VoiceSoundMixer::End (endVoiceMixer); empty in this build. */ void voiceSndTeardownHook(void) {
}

/* Clear a scratch text buffer to an empty string before a sound name is formatted into it
 * (the sound-index argument is unused). */
void clearSoundNameText(void* soundIndex, signed char* textBuffer) {
    *textBuffer = 0;
}

#pragma dont_inline on
/* Tail-call the WPAD speaker connect/disconnect callback, forwarding the channel and connect status. */
/* Tail-call thunk from the remote-joy connect handler into spuSpeakerConnectCallback(chan, status). */ void SpuSpeakerConnectThunk(int chan, int status) {
    spuSpeakerConnectCallback(chan, status);
}
#pragma dont_inline reset
