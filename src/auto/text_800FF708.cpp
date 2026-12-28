// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <revolution/OS/OSMessage.h>

extern "C" u32 GetSampleByByte__Q46nw4hbm3snd6detail7AxVoiceFUlQ56nw4hbm3snd6detail7AxVoice6Format(u32, u32);
extern "C" void Setup__Q46nw4hbm3snd6detail7AxVoiceFRCQ46nw4hbm3snd6detail8WaveData(void *, const void *);
extern "C" void Start__Q46nw4hbm3snd6detail7AxVoiceFv(void *);
extern "C" void Pause__Q46nw4hbm3snd6detail7AxVoiceFb(void *, u8);

/* forward decls for helpers defined further down in this file */
extern "C" s32 fn_80128668(void *);
extern "C" void *TaskManager_GetInstance(void);
extern "C" void TaskManager_Execute(void *taskManager);
extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_800FDFA0(void *, s32);
extern u8 sTaskThreadCreated;
#pragma push
#pragma small_data off
extern u8 sTaskThread[];
#pragma pop

extern u32 sndRandomSeed;
#pragma push
#pragma small_data off
extern u8 sndWavePacketListEmptyAssertMsg[];
extern u8 sndWavePlayerCppFile[];
extern u8 lbl_8032733C[];
extern u8 utLinkListHeaderIsEmpty[];
extern u8 utIsEmptyAssertMsg[];
extern u8 utNodeNullAssertMsg[];
extern u8 utLinkListHeaderGetNode[];
extern u8 lbl_803274C0[];
extern u8 lbl_8032749C[];
extern u8 utLinkListHeaderNode[];
extern u8 utPointerNullAssertMsg[];
extern u8 sWavePlayerList[];
#pragma pop
extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(void *, void *);

extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *, ...);
extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(void *, void *);
extern "C" void OSLockMutex(void *);
extern "C" void OSUnlockMutex(void *);
extern "C" void *MEMAdjustFrmHeap(void *, void *);
#pragma push
#pragma small_data off
extern u8 lbl_80326F98[], lbl_80326F74[], lbl_80326F38[], lbl_80326F14[], lbl_80326F68[], lbl_80326F44[], sndTaskManagerCppFile[], utHeapHandleAssertMsg[];
#pragma pop
extern double __ieee754_pow(double, double);
extern "C" double powThunk(double, double);

#pragma push
#pragma small_data off
extern u8 sndUtilCppFile[];
extern u8 utInvalidDataRefRefTypeMsg[];
extern f32 lbl_805610C8; // 1.0
extern f32 lbl_805610CC; // 2.0
extern f32 lbl_805610D0; // 0.5
extern f32 lbl_805610E4; // 256.0
extern f32 lbl_805610E8; // 0.0
extern double lbl_805610F0; // 32000.0
extern double lbl_805610F8; // 2.0
extern double lbl_80561100; // 10.0
extern double lbl_80561108; // 1.0
extern f32 lbl_802F6124[]; // pan table
#pragma pop

extern "C" void __array_delete(void*, void*, s32, s32);
extern "C" s32 ExecuteSingle__Q46nw4hbm3snd6detail11TaskManagerFv(void*);
extern "C" u32 OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(u32 level);
extern "C" void Stop__Q36nw4hbm3snd10WavePlayerFv(void *);
extern "C" void Free__Q46nw4hbm3snd6detail7AxVoiceFv(void *);
extern "C" void Stop__Q46nw4hbm3snd6detail7AxVoiceFv(void *);
extern "C" void __dt__Q46nw4hbm2ut6detail12LinkListImplFv(void *, u32);

#pragma push
#pragma small_data off
extern u8 lbl_80327334[];
extern u8 lbl_802F5210[];
#pragma pop

extern f32 lbl_805610D4; // 1.0
extern f32 lbl_805610D8; // 0.0
extern f32 lbl_805610DC; // 128.0
extern f32 lbl_805610E0; // 0.0

extern "C" u32 nextSndRandom(void);

extern "C" void initTaskManagerTaskList(void *);
extern "C" void *fn_8002F53C(void *, void *, void *, s32, s32);
extern "C" void OSInitMutex(void *);
extern "C" void *MEMRecordStateForFrmHeap(void *, s32, s32, s32, s32);
extern "C" u32 MEMResizeForMBlockFrmHeap(void);
extern "C" void __register_global_object(void *, void *, void *);
extern "C" void *__dt__Q46nw4hbm3snd6detail11TaskManagerFv(void *, s32);
#pragma push
#pragma small_data off
extern u8 sTaskManagerStorage[];
#pragma pop
extern u8 sTaskManagerCreated;
#pragma dont_inline on

#pragma dont_inline reset

#pragma push
#pragma small_data off
extern u8 sndTaskManagerCppFile[];
#pragma pop
extern "C" s32 MEMFreeByStateToFrmHeap(s32);
#pragma push
#pragma small_data off
#pragma pop

extern "C" void Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(void *, void *, void *);
#pragma push
#pragma small_data off
extern u8 sndTaskPriorityOutOfBoundsMsg[];
extern u8 sndPointerNullAssertMsg[];
extern u8 utLinkListHeaderAppend[];
#pragma push
#pragma small_data off
#pragma pop
namespace nw4hbm {
namespace ut {
namespace detail {
/* LinkList.h: a doubly-linked list with an embedded sentinel node.  A queued
   object holds its node inside itself (here at object+4). */
struct LinkListImpl {
    s32 size;    /* +0x00 number of nodes; the list is empty when zero */
    void *next;  /* +0x04 sentinel's next: the first node */
    void *prev;  /* +0x08 sentinel's prev: the last node */
};
}  // namespace detail
}  // namespace ut

namespace snd {
namespace detail {
/* A unit of work the sound thread runs (snd_TaskManager.cpp).  Its list node
   is at +0x04 and its task ID at +0x0C; the vtable starts with the destructor
   slots, the scalar deleting destructor being at +0x08. */
struct Task {
    virtual void Destroy(); /* +0x08 scalar deleting destructor */
    virtual void Execute(); /* +0x0C run the task */
    virtual void Cancel();  /* +0x10 cancel it (TaskManager::CancelByTaskId) */
};

/* snd_TaskManager.cpp: three priority queues of tasks and the frame heap a
   running task allocates from, drained one task at a time by the sound
   thread.  TaskManager_GetInstance() builds the one instance of it. */
struct TaskManager {
    enum TaskPriority {
        TaskPriorityLow = 0,  /* drained last */
        TaskPriorityMid = 1,
        TaskPriorityHigh = 2  /* drained first */
    };
    u8 lock[0x18];                    /* +0x00 ut::Lock, held while a task runs */
    void *heap;                       /* +0x18 MEM frame heap tasks allocate from */
    Task *task;                       /* +0x1C task currently being executed */
    ut::detail::LinkListImpl list[3]; /* +0x20 queued tasks, one list per priority */
    inline void *GetTaskListBase(TaskPriority priority) {
        return (u8 *)this + priority * 0xC;
    }
    void AppendTask(Task *, TaskPriority);
};
}
}
}

void nw4hbm::snd::detail::TaskManager::AppendTask(
    nw4hbm::snd::detail::Task *task,
    nw4hbm::snd::detail::TaskManager::TaskPriority priority) {
    /* Append a task to the end of the queue for the given priority. */
    struct TaskList {
        u32 count;
        u8 end[8];
    };
    u32 savedInterrupts;
    void *endIterator;
    TaskList *taskQueue;
    s32 isValidPriority;

    isValidPriority = 0;
    if (priority >= 0 && priority < 3) isValidPriority = 1;
    if (isValidPriority == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)sndTaskManagerCppFile, 0x7D, (const char *)sndTaskPriorityOutOfBoundsMsg, priority, 0, 3);
    }
    savedInterrupts = OSDisableInterrupts();
    taskQueue = &((TaskList *)((u8 *)this + 0x20))[priority];
    endIterator = taskQueue->end;
    if (task == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderAppend, 0x233, (const char *)sndPointerNullAssertMsg);
    }
    void *iterator = endIterator;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(taskQueue, &iterator, (u8 *)task + 4);
    OSRestoreInterrupts(savedInterrupts);
}

#pragma dont_inline on

#pragma dont_inline reset

extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(void *, void *);
extern "C" void *MEMAdjustFrmHeap(void *, void *);
extern "C" void OSRestoreInterrupts(u32);
extern u8 lbl_80326F38[], lbl_80326F14[], lbl_80326F68[], lbl_80326F44[], sndTaskManagerCppFile[], utHeapHandleAssertMsg[];
#pragma opt_common_subs off
#pragma use_lmw_stmw off

extern "C" s32 fn_800FE814(s32);

#pragma push
#pragma small_data off
extern u8 sndTaskThreadCppFile[];
extern u8 utResultNotNullAssertMsg[];
#pragma pop

extern f32 lbl_802F4DE0[];
extern f32 lbl_802F4E10[];
#pragma ctrloop on
#pragma unroll off

#pragma push
#pragma scheduling invalid_target

#pragma pop

extern "C" u32 GetSampleByDspAddress__Q46nw4hbm3snd6detail7AxVoiceFPCvUlQ56nw4hbm3snd6detail7AxVoice6Format(const void *, u32, u32);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target

#pragma pop

#pragma push
#pragma scheduling on
#pragma use_lmw_stmw off

extern "C" void fn_800FF090(void *arg0) {
    struct WaveData {
        u8 format;
        u8 loop;
        u8 channels;
        u8 pad0;
        u32 sampleRate;
        u32 loopStart;
        u32 sampleBytes;
        const void *sampleData;
        u8 pad[0x34];
    };
    struct AutoInterruptLock {
        u32 mLevel;
        AutoInterruptLock() : mLevel(OSDisableInterrupts()) {}
        ~AutoInterruptLock() { OSRestoreInterrupts(mLevel); }
    };
    const char *base = (const char *)sndWavePlayerCppFile;
    if (*(u32 *)((u8 *)arg0 + 4) == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(base, 0x1F7, base + 0x240);
    }
    if (*(void **)((u8 *)arg0 + 0x18) == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(base, 0x1F8, base + 0x274);
    }
    AutoInterruptLock lock;
    if (*(u32 *)((u8 *)arg0 + 4) == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderIsEmpty, 0x1F1,
                                    (const char *)utIsEmptyAssertMsg);
    }
    u8 *wave = (u8 *)*(void **)((u8 *)arg0 + 8);
    if (wave == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderGetNode, 0x23D,
                                    (const char *)utNodeNullAssertMsg);
    }
    wave -= 0x18;
    if (wave == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderNode, 0x193,
                                    (const char *)utPointerNullAssertMsg);
    }
    struct WaveData waveData[2];
    u32 format;
    switch (*(u32 *)((u8 *)arg0 + 0x20)) {
    case 1:
        waveData[0].format = 1;
        format = 0xA;
        break;
    case 2:
        waveData[0].format = 0;
        format = 0x19;
        break;
    default:
        Panic__Q26nw4hbm2dbFPCciPCce(base, 0x20B, base + 0xD4);
        return;
    }
    waveData[0].loop = 0;
    waveData[0].channels = *(u32 *)((u8 *)arg0 + 0x10);
    waveData[0].sampleRate = (u16)*(u32 *)((u8 *)arg0 + 0x24);
    waveData[0].loopStart = 0;
    waveData[0].sampleBytes =
        GetSampleByByte__Q46nw4hbm3snd6detail7AxVoiceFUlQ56nw4hbm3snd6detail7AxVoice6Format(
            *(u32 *)(wave + 0x10), format);
    u8 *waveOut = (u8 *)&waveData[0];
    for (int i = 0; i < *(int *)((u8 *)arg0 + 0x10); i++) {
        *(const void **)(waveOut + 0x10) = *(const void **)(wave + 8);
        wave += 4;
        waveOut += 0x44;
    }
    Setup__Q46nw4hbm3snd6detail7AxVoiceFRCQ46nw4hbm3snd6detail8WaveData(
        *(void **)((u8 *)arg0 + 0x18), &waveData[0]);
    Start__Q46nw4hbm3snd6detail7AxVoiceFv(*(void **)((u8 *)arg0 + 0x18));
    Pause__Q46nw4hbm3snd6detail7AxVoiceFb(*(void **)((u8 *)arg0 + 0x18),
                                         *(u8 *)((u8 *)arg0 + 0x1F));
    *(u8 *)((u8 *)arg0 + 0x1D) = 1;
    *(u8 *)((u8 *)arg0 + 0x1E) = 0;
}

#pragma pop

extern "C" u32 GetCurrentPlayingDspAddress__Q46nw4hbm3snd6detail7AxVoiceCFv(void *);
extern "C" u32 GetDspAddressBySample__Q46nw4hbm3snd6detail7AxVoiceFPCvUlQ56nw4hbm3snd6detail7AxVoice6Format(const void *, u32, u32);
extern "C" u32 GetSampleByByte__Q46nw4hbm3snd6detail7AxVoiceFUlQ56nw4hbm3snd6detail7AxVoice6Format(u32, u32);
extern "C" s32 IsPlayFinished__Q46nw4hbm3snd6detail7AxVoiceCFv(void *);
extern u8 lbl_8032737C[], lbl_803273A0[], lbl_803273AC[], lbl_803273D0[], lbl_803273DC[], lbl_80327400[];
#pragma use_lmw_stmw off

extern "C" void SetBaseAddress__Q46nw4hbm3snd6detail7AxVoiceFiPCv(void *, s32, const void *);
extern "C" void StopAtPoint__Q46nw4hbm3snd6detail7AxVoiceFiPCvUl(void *, s32, const void *, u32);

namespace nw4hbm {
namespace snd {
/* One block of wave samples queued on a WavePlayer.  The per-channel sample
 * pointers follow one another in the packet, so the code that feeds the voice
 * reads them four bytes at a time. */
struct WavePacket {
    u32 unk0;                    /* 0x00 */
    u32 unk4;                    /* 0x04 */
    const void *channelData[2];  /* 0x08 sample data, one pointer per channel */
    u32 sampleBytes;             /* 0x10 bytes of sample data in the packet */
    u8 valid;                    /* 0x14 cleared once the packet leaves the queue */
    u8 pad15[3];                 /* 0x15 */
    void *listLink[2];           /* 0x18 ut::detail::LinkListNode in WavePlayer::packets */
};

/* Why a WavePlayer hands a packet to its callback. */
enum WavePlayerCallbackStage {
    WAVE_CALLBACK_PACKET_PLAYED = 0,  /* the voice has played it to its end */
    WAVE_CALLBACK_PACKET_DROPPED = 1  /* Stop gave up a packet still queued */
};

/* nw4hbm::snd::WavePlayer: plays the wave packets queued for it through one
 * nw4hbm::snd::detail::AxVoice, one of its channels per packet channel.  Only
 * the fields the sound code here touches are named. */
class WavePlayer {
public:
    struct PacketList {  /* ut::detail::LinkListImpl of WavePacket */
        u32 count;       /* 0x04 packets waiting */
        void *head;      /* 0x08 first packet's list node */
        void *tail;      /* 0x0C */
    };

    void *vtable;        /* 0x00 */
    PacketList packets;  /* 0x04 wave packets waiting to be played */
    u32 voiceCount;      /* 0x10 channels to feed */
    u32 unk14;           /* 0x14 */
    void *voice;         /* 0x18 detail::AxVoice playing the packets */
    u8 inPlayerList;     /* 0x1C queued in the detail::WavePlayer list */
    u8 playing;          /* 0x1D the voice has been set up on these packets */
    u8 loopSet;          /* 0x1E loop points set for the queued packets */
    u8 paused;           /* 0x1F pause state to hand the voice */
    s32 format;          /* 0x20 1: 4-bit ADPCM, 2: 8-bit PCM */
    u32 sampleRate;      /* 0x24 */
    s64 samplesPlayed;   /* 0x28 samples handed to the voice so far */
    u8 pad30[0x5C];      /* 0x30 */
    void (*callback)(s32 stage, WavePlayer *player, WavePacket *packet,
                     u32 arg);  /* 0x8C told about every packet */
    u32 callbackArg;     /* 0x90 handed to that callback */
    void *playerLink[2]; /* 0x94 ut::detail::LinkListNode in the player list */

    void UpdateWavePacket();
};
}  // namespace snd
}  // namespace nw4hbm
/* Hands the voice the packet queued behind the one it is playing.  The voice
 * has played its way past the front packet, so that packet leaves the queue
 * and is reported to the callback, and every channel of the voice is moved on
 * to the packet behind it, stopping at that packet's end. */
void nw4hbm::snd::WavePlayer::UpdateWavePacket() {
    register WavePacket *packet;
    u32 byteCount;
    void *iterator;
    if (packets.count == 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderIsEmpty, 0x1f1,
                                     (const char *)utIsEmptyAssertMsg);
    packet = (WavePacket *)packets.head;
    if (packet == 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderGetNode, 0x23d,
                                     (const char *)utNodeNullAssertMsg);
    packet = (WavePacket *)((u8 *)packet - 0x18);
    if (packet == 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderNode, 0x193,
                                     (const char *)utPointerNullAssertMsg);
    packet->valid = 0;
    iterator = packets.head;
    Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator((u8 *)this + 4, &iterator);
    byteCount = packet->sampleBytes;
    if (format == 1) byteCount >>= 1;  /* 4-bit ADPCM: two samples to a byte */
    samplesPlayed += byteCount;
    if (callback != 0)
        callback(WAVE_CALLBACK_PACKET_PLAYED, this, packet, callbackArg);
    if (packets.count != 0) {
        u32 stopSample;
        s32 channel;
        if (packets.count == 0)
            Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderIsEmpty, 0x1f1,
                                         (const char *)utIsEmptyAssertMsg);
        packet = (WavePacket *)packets.head;
        if (packet == 0)
            Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderGetNode, 0x23d,
                                         (const char *)utNodeNullAssertMsg);
        packet = (WavePacket *)((u8 *)packet - 0x18);
        if (packet == 0)
            Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderNode, 0x193,
                                         (const char *)utPointerNullAssertMsg);
        stopSample = GetSampleByByte__Q46nw4hbm3snd6detail7AxVoiceFUlQ56nw4hbm3snd6detail7AxVoice6Format(
            packet->sampleBytes, *(u32 *)((u8 *)voice + 0x118));
        /* the queued packets' channel data pointers follow one another */
        for (channel = 0; channel < (s32)voiceCount;
             packet = (WavePacket *)((u8 *)packet + 4), ++channel) {
            SetBaseAddress__Q46nw4hbm3snd6detail7AxVoiceFiPCv(voice, channel,
                                                              packet->channelData[0]);
            StopAtPoint__Q46nw4hbm3snd6detail7AxVoiceFiPCvUl(
                voice, channel, packet->channelData[0], stopSample);
        }
    }
    loopSet = 0;
}

#pragma use_lmw_stmw reset
extern "C" s32 IsNextWavePacket__Q36nw4hbm3snd10WavePlayerCFv(void *);
extern "C" void UpdateWavePacket__Q36nw4hbm3snd10WavePlayerFv(void *);
extern "C" void SetLoopFlag__Q46nw4hbm3snd6detail7AxVoiceFb(void *, BOOL);
extern "C" void SetLoopStart__Q46nw4hbm3snd6detail7AxVoiceFiPCvUl(void *, s32, const void *, u32);
extern "C" void fn_800FF090(void *);
extern u8 utNullPointerMsgP[], utLinkListHeaderIterator[], utNodeNullAssertMsg[], utLinkListHeaderGetNode[];
#pragma use_lmw_stmw off

#pragma use_lmw_stmw reset
extern "C" void setVoiceMainVolume(s32, f32);
extern "C" void setVoicePlaybackRate(s32, f32);
extern "C" void setVoicePan(s32, f32);
extern "C" void setVoicePanY(s32, f32);
extern "C" void setVoiceVolume(s32, f32);
extern "C" void setVoiceMixParam(s32, s32);
extern "C" void setVoiceExpress(s32, f32);
extern "C" void setVoiceMainSend(s32, f32);
extern "C" void SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif_800E5718(s32, s32, f32);
extern "C" void SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif(s32, s32, f32);
extern "C" void SetRemoteSend__Q46nw4hbm3snd6detail7AxVoiceFif(s32, s32, f32);
extern "C" void SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif_800E58CC(s32, s32, f32);
extern f32 sndVolumeBias;
/* Apply a SeqPlayer's cached voice parameters to its active AxVoice: core params, then remote out volumes (3 buses) and remote/send volumes (4). */ extern "C" void applyVoiceParams(void *player) {
    // Apply cached voice parameters to the active AxVoice handle (at +0x18):
    // core params, then remote out volumes (3 buses) and remote/send volumes (4).
    s32 remoteIndex;
    u8 *param;
    if (*(s32 *)((u8 *)player + 0x18) == 0) return;
    setVoiceMainVolume(*(s32 *)((u8 *)player + 0x18), *(f32 *)((u8 *)player + 0x30));
    setVoicePlaybackRate(*(s32 *)((u8 *)player + 0x18), *(f32 *)((u8 *)player + 0x3C));
    setVoicePan(*(s32 *)((u8 *)player + 0x18), *(f32 *)((u8 *)player + 0x34));
    setVoicePanY(*(s32 *)((u8 *)player + 0x18), *(f32 *)((u8 *)player + 0x38));
    setVoiceVolume(*(s32 *)((u8 *)player + 0x18), sndVolumeBias + *(f32 *)((u8 *)player + 0x40));
    setVoiceMixParam(*(s32 *)((u8 *)player + 0x18), *(s32 *)((u8 *)player + 0x44));
    setVoiceExpress(*(s32 *)((u8 *)player + 0x18), *(f32 *)((u8 *)player + 0x48));
    setVoiceMainSend(*(s32 *)((u8 *)player + 0x18), *(f32 *)((u8 *)player + 0x5C));
    param = (u8 *)player;
    for (remoteIndex = 0; remoteIndex < 3; remoteIndex++, param += 4) {
        SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif_800E5718(*(s32 *)((u8 *)player + 0x18), remoteIndex, *(f32 *)(param + 0x60));
    }
    param = (u8 *)player;
    for (remoteIndex = 0; remoteIndex < 4; remoteIndex++, param += 4) {
        SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif(*(s32 *)((u8 *)player + 0x18), remoteIndex, *(f32 *)(param + 0x4C));
        SetRemoteSend__Q46nw4hbm3snd6detail7AxVoiceFif(*(s32 *)((u8 *)player + 0x18), remoteIndex, *(f32 *)(param + 0x6C));
        SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif_800E58CC(*(s32 *)((u8 *)player + 0x18), remoteIndex, *(f32 *)(param + 0x6C));
    }
}

#pragma push
#pragma small_data off
extern u8 utNullPointerMsgP[];
extern u8 utLinkListHeaderIterator[];
extern u8 sndWavePlayerCppFile[];
extern u8 sndPlayerListNotEmptyAssertMsg[];
extern u8 sWavePlayerList[];
#pragma pop
extern "C" void applyVoiceParams(void *);
#pragma push
#pragma small_data off
#pragma pop
#pragma use_lmw_stmw off
extern "C" void UpdateAllPlayers__Q46nw4hbm3snd6detail9SeqPlayerFv_800FF824(void) {
#define seqPlayerList sWavePlayerList   /* nw4hbm::snd::detail::SeqPlayer list */
#define linkListH utLinkListHeaderIterator       /* "LinkList.h" */
#define nullPointerMsg utNullPointerMsgP  /* "NW4HBM:Pointer must not be NULL (p)" */

    /* Apply cached voice parameters to every sequence player in the global list. */
    struct LinkListIter { void *node; };
    LinkListIter begin;
    begin.node = *(void **)&seqPlayerList[0x04];
    LinkListIter it = begin;

    while (it.node != (void *)&seqPlayerList[0x04]) {
        void *node = it.node;
        it.node = *(void **)it.node;
        if (node == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce((const char *)linkListH, 0x23D,
                                         (const char *)nullPointerMsg);
        }
        applyVoiceParams(&((u8 *)node)[-0x94]);
    }
#undef seqPlayerList
#undef linkListH
#undef nullPointerMsg
}
#pragma use_lmw_stmw off
/* Stop every WavePlayer in the global player list, then assert the list is empty.
 * Each list node sits at +0x94 inside its player, so the player is 0x94 bytes
 * before the node; the list's own node ends the walk. */
extern "C" void detail_StopAllPlayers__Q36nw4hbm3snd10WavePlayerFv(void) {
    #define wavePlayerList sWavePlayerList   /* nw4hbm::snd::detail::WavePlayer list */
    #define linkListH utLinkListHeaderIterator        /* "LinkList.h" */
    #define nullPointerMsg utNullPointerMsgP   /* "NW4HBM:Pointer must not be NULL (p)" */
    #define wavePlayerCpp sndWavePlayerCppFile    /* "snd_WavePlayer.cpp" */
    #define listNotEmptyMsg sndPlayerListNotEmptyAssertMsg  /* "NW4HBM:Failed assertion sPlayerList.IsEmpty()" */
    struct Iter { void* node; };
    Iter begin;
    begin.node = *(void**)&wavePlayerList[0x04];
    Iter it = begin;
    struct EndWrap { void* e; } sentinel;
    sentinel.e = (void*)&wavePlayerList[0x04];
    void*& end = sentinel.e;
    while (it.node != end) {
        void* node = it.node;
        it.node = *(void**)it.node;
        if (node == 0)
            Panic__Q26nw4hbm2dbFPCciPCce((const char*)linkListH, 0x23D, (const char*)nullPointerMsg);
        Stop__Q36nw4hbm3snd10WavePlayerFv((u8*)node - 0x94);
    }
    if (*(int*)&wavePlayerList[0] != 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char*)wavePlayerCpp, 0x319, (const char*)listNotEmptyMsg);
    #undef wavePlayerList
    #undef linkListH
    #undef nullPointerMsg
    #undef wavePlayerCpp
    #undef listNotEmptyMsg
}
#pragma use_lmw_stmw reset
extern "C" s32 fn_80128668(void *);

#pragma push
#pragma small_data off
extern u8 sTaskThread[];
#pragma pop
extern u8 sTaskThreadCreated;
/* Deleting-destructor helper: free the object with operator delete when `deleteFlag` is positive, then return it. */
extern "C" s32 freeObjectWhenDeleteFlagSet(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        ((s32 (*)(void))fn_80128668)(); /* fn_80128668 = operator delete: MemFreeRing(object, 3) */
    }
    return object;
}

