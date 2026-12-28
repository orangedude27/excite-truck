// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed char s8;
typedef signed int s32;
typedef float f32;


extern "C" char sndChannelCppFile[];
extern "C" char sndSweepLengthAssertMsg[];
extern float sSilenceVolumeMax;
extern float sVolumeMaxDb;
extern float sMicrotoneMax;

// nw4hbm::ut::LinkListNode: a link's next/prev, the first two words of anything put
// into a LinkListImpl (a Channel is its own node).
struct LinkListNode {
    void *next;    // +0x00
    void *prev;    // +0x04
};

// nw4hbm::ut::detail::LinkListImpl: doubly-linked list with the count in front of the
// sentinel node the links circle around when empty (head.next == head.prev == &head).
struct LinkListImpl {
    s32 size;          // +0x00
    LinkListNode head; // +0x04
};

// The global nw4hbm::snd::detail::ChannelManager singleton at lbl_80412778. Every
// Channel sits in one of its two lists: a new or stopped one in `idle`, a started one
// in `active`, which the per-frame update walks. The first Channel built it
// (lbl_8055DE28 says so) and queued its own destruction with __register_global_object.
struct ChannelManagerLayout {
    LinkListImpl idle;    // +0x00: channels not playing
    LinkListImpl active;  // +0x0C: channels being updated
};

namespace nw4hbm {
namespace snd {
namespace detail {
class Channel {
public:
    Channel();
    void Stop();
};
}
}
}

extern "C" void resetChannelEnv(void *);
extern "C" void initSoundParamBlock(void *);
extern float lbl_80560FC0;
extern "C" unsigned char lbl_8055DE28;
extern "C" char lbl_80412778[];
extern "C" char lbl_8040EC78[];
extern "C" char utInstanceManagerHeader3[];
extern "C" char sndNullObjAssertMsg3[];
extern "C" char utLinkListHeader4[];
extern "C" char sndChannelNullPtrAssertMsg3[];
extern "C" void __register_global_object(void *, void *, void *, void *, void *, void *);
extern "C" void Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(void *, void **, void *);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...) __attribute__((noreturn));
extern "C" int __dt__Q46nw4hbm3snd6detail14ChannelManagerFv(int, int);
extern "C" int SetPriority__Q46nw4hbm3snd6detail7AxVoiceFi(void *, int);
extern "C" int resetSoundLfo(void *);
extern "C" int resetEnvGenerator(void *);
extern "C" int Setup__Q46nw4hbm3snd6detail7AxVoiceFRCQ46nw4hbm3snd6detail8WaveData(void *, const void *);
extern "C" int Start__Q46nw4hbm3snd6detail7AxVoiceFv(void *);
extern "C" void *__dt__Q46nw4hbm2ut6detail12LinkListImplFv(void *, int);
extern "C" void *fn_80128668(void *);

/* Meaningful names for the globals the Channel constructor touches. */
#define sDefaultChannelVolume lbl_80560FC0
#define sChannelManagerInitialized lbl_8055DE28
#define sChannelManager lbl_80412778
#define sChannelManagerDtorRecord lbl_8040EC78
#define sInstanceManagerFile utInstanceManagerHeader3
#define sNullObjMsg sndNullObjAssertMsg3
#define sLinkListFile utLinkListHeader4
#define sNullPtrMsg sndChannelNullPtrAssertMsg3

/* nw4hbm::snd::detail::Channel::Channel(): construct a new sound channel.
 * Zero its fields and subobjects and set the default volume, lazily build the
 * global ChannelManager singleton (queueing its destruction) on first use,
 * then insert this channel into the manager's idle list. */
extern "C" void *__ct__Q46nw4hbm3snd6detail7ChannelFv(void *arg0) {
    register void *channel asm("r29") = arg0;
    int zero = 0;
    ((int*)channel)[0] = zero;
    ((int*)channel)[1] = zero;
    resetChannelEnv((char *)channel + 0x8);
    initSoundParamBlock((char *)channel + 0x20);
    float initialVolume = sDefaultChannelVolume;
    ((int*)channel)[12] = zero;
    ((float*)channel)[13] = initialVolume;
    ((unsigned char*)channel)[0x39] = zero;
    ((unsigned char*)channel)[0x3A] = zero;
    ((unsigned char*)channel)[0x3B] = zero;
    ((unsigned char*)channel)[0xC4] = zero;
    ((unsigned char*)channel)[0xC5] = zero;
    ((unsigned short*)channel)[0x63] = zero;
    ((unsigned short*)channel)[0x64] = zero;
    ((int*)channel)[56] = zero;
    if ((signed char)sChannelManagerInitialized == 0) {
        ChannelManagerLayout *globalManager = (ChannelManagerLayout *)sChannelManager;
        *(volatile int *)sChannelManager = zero;
        *(void * volatile *)((char *)globalManager + 0x4) = 0;
        void *idleSentinel = &globalManager->idle.head;
        void *activeSentinel = &globalManager->active.head;
        *(void * volatile *)((char *)globalManager + 0x8) = 0;
        *(void * volatile *)((char *)globalManager + 0x10) = 0;
        *(void * volatile *)((char *)globalManager + 0x14) = 0;
        *(void **)((char *)globalManager + 0x4) = idleSentinel;
        *(void **)((char *)globalManager + 0x8) = idleSentinel;
        *(int *)((char *)globalManager + 0xC) = zero;
        *(void **)((char *)globalManager + 0x10) = activeSentinel;
        *(void **)((char *)globalManager + 0x14) = activeSentinel;
        ((void (*)(void *, void *, void *, void *, void *))__register_global_object)(
            globalManager, &__dt__Q46nw4hbm3snd6detail14ChannelManagerFv,
            sChannelManagerDtorRecord, activeSentinel, idleSentinel);
        sChannelManagerInitialized = 1;
    }
    void *idleSentinel;
    char *manager = sChannelManager;
    if (channel == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(sInstanceManagerFile, 0x43, sNullObjMsg);
    idleSentinel = manager + 4;
    if (channel == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(sLinkListFile, 0x233, sNullPtrMsg);
    void *insertPos = idleSentinel;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(
        manager, &insertPos, channel);
    return channel;
}

// nw4hbm::snd::detail::ChannelManager::~ChannelManager(): destroy the `active`
// and `idle` LinkListImpl members (at +0xC and +0x0), then free the manager
// itself with the sound allocator when deleteFlag > 0.
extern "C" int __dt__Q46nw4hbm3snd6detail14ChannelManagerFv(int manager, int deleteFlag) {
    if (manager != 0) {
        if (manager != 0) {
            if (manager + 0xC != 0) {
                __dt__Q46nw4hbm2ut6detail12LinkListImplFv((void *)(manager + 12), 0);
            }
            if (manager != 0) {
                __dt__Q46nw4hbm2ut6detail12LinkListImplFv((void *)manager, 0);
            }
        }
        if (deleteFlag > 0) {
            fn_80128668((void *)manager);
        }
    }
    return manager;
}

extern "C" void __register_global_object(void*, void*, void*, void*, void*, void*);
extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(void*, void*);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char*, int, const char*, ...) __attribute__((noreturn));
extern "C" unsigned char lbl_8055DE28;
extern "C" char lbl_80412778[];
extern "C" char lbl_8040EC78[];
extern "C" char sndNullObjAssertMsg2[];
extern "C" char utInstanceManagerHeader2[];
extern "C" char sndChannelNullPtrAssertMsg3[];
extern "C" char utLinkListHeader4[];
extern "C" int __dt__Q46nw4hbm3snd6detail7ChannelFv(void *channel, int deleteFlag) {
    // nw4hbm::snd::detail::Channel::~Channel() (the deleting destructor): take the
    // channel out of the global ChannelManager's idle list - building that singleton
    // and queueing its own destruction with __register_global_object the first time
    // one is used - and free the channel itself when the flag says "deleting".
    if (channel != 0) {
        if ((signed char)lbl_8055DE28 == 0) {  // ChannelManager not built yet
            ChannelManagerLayout *manager = (ChannelManagerLayout *)lbl_80412778;
            *(volatile void **)&manager->idle.head.next = 0;
            char *activeSentinel = (char *)manager + 0x10;
            char *idleSentinel = (char *)manager + 4;
            *(volatile void **)&manager->idle.head.prev = 0;
            *(volatile void **)&manager->active.head.next = 0;
            *(volatile void **)&manager->active.head.prev = 0;
            *(volatile int *)lbl_80412778 = 0;  // manager->idle.size
            manager->idle.head.next = idleSentinel;  // an empty list circles itself
            manager->idle.head.prev = idleSentinel;
            manager->active.size = 0;
            manager->active.head.next = activeSentinel;
            manager->active.head.prev = activeSentinel;
            ((void (*)(void *, void *, void *))__register_global_object)(manager, &__dt__Q46nw4hbm3snd6detail14ChannelManagerFv, lbl_8040EC78);
            lbl_8055DE28 = 1;
        }
        ChannelManagerLayout *list = (ChannelManagerLayout *)lbl_80412778;
        if (channel == 0)  // NW4HBM_DB_ASSERT(obj, "InstanceManager.h", 0x54)
            Panic__Q26nw4hbm2dbFPCciPCce(utInstanceManagerHeader2, 0x54, sndNullObjAssertMsg2);
        if (channel == 0)  // NW4HBM_DB_ASSERT(p, "LinkList.h", 0x233)
            Panic__Q26nw4hbm2dbFPCciPCce(utLinkListHeader4, 0x233, sndChannelNullPtrAssertMsg3);
        Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(list, channel);
        if (deleteFlag > 0)
            fn_80128668(channel);
    }
    return (int)channel;
}

extern float lbl_80560FC0;
extern float lbl_80560FC4;
extern "C" void initChannelEnv(void *);
extern void initSoundParamBlock(void *);
/* Initialize a nw4hbm sound Channel's parameters: install the completion callback and its user argument, clear counters/flags, and set the pitch, volume and mix floats to their neutral defaults. */
extern "C" void InitParam__Q46nw4hbm3snd6detail7ChannelFPFPQ46nw4hbm3snd6detail7ChannelQ56nw4hbm3snd6detail7Channel21ChannelCallbackStatusUl_vUl(void *channel, void (*callback)(void *, int, unsigned long), unsigned long callbackArg) {
    int zero = 0, one = 1, sixty = 0x3C;
    unsigned char ff = 0xFF;
    float zeroF = 0.0f, oneF = 1.0f;
    *(int *)((char *)channel + 0xE4) = zero;
    *(void (**)(void *, int, unsigned long))((char *)channel + 0xD8) = callback;
    *(unsigned long *)((char *)channel + 0xDC) = callbackArg;
    *((unsigned char *)channel + 0x39) = 0;
    *((unsigned char *)channel + 0x3C) = one;
    *(int *)((char *)channel + 0xD4) = zero;
    *(int *)((char *)channel + 0xCC) = sixty;
    *(int *)((char *)channel + 0xD0) = sixty;
    *(float *)((char *)channel + 0xB4) = oneF;
    *(float *)((char *)channel + 0xB8) = zeroF;
    *(float *)((char *)channel + 0xBC) = zeroF;
    *(float *)((char *)channel + 0xC0) = oneF;
    *(float *)((char *)channel + 0x40) = oneF;
    *(float *)((char *)channel + 0xA4) = zeroF;
    *(float *)((char *)channel + 0x44) = oneF;
    *(float *)((char *)channel + 0x48) = zeroF;
    *(float *)((char *)channel + 0x4C) = zeroF;
    *(float *)((char *)channel + 0x50) = zeroF;
    *(float *)((char *)channel + 0x54) = zeroF;
    *(float *)((char *)channel + 0x58) = zeroF;
    *(int *)((char *)channel + 0x5C) = one;
    *(float *)((char *)channel + 0x60) = oneF;
    *(float *)((char *)channel + 0x64) = zeroF;
    *(float *)((char *)channel + 0x68) = zeroF;
    *(float *)((char *)channel + 0x6C) = zeroF;
    *(float *)((char *)channel + 0x70) = zeroF;
    *(float *)((char *)channel + 0x74) = oneF;
    *(float *)((char *)channel + 0x84) = zeroF;
    *(float *)((char *)channel + 0x94) = zeroF;
    *(float *)((char *)channel + 0x78) = oneF;
    *(float *)((char *)channel + 0x88) = zeroF;
    *(float *)((char *)channel + 0x98) = zeroF;
    *(float *)((char *)channel + 0x7C) = oneF;
    *(float *)((char *)channel + 0x8C) = zeroF;
    *(float *)((char *)channel + 0x9C) = zeroF;
    *(float *)((char *)channel + 0x80) = oneF;
    *(float *)((char *)channel + 0x90) = zeroF;
    *(float *)((char *)channel + 0xA0) = zeroF;
    *((unsigned char *)channel + 0xC4) = ff;
    *((unsigned char *)channel + 0xC5) = ff;
    *(unsigned short *)((char *)channel + 0xC6) = zero;
    *(unsigned short *)((char *)channel + 0xC8) = zero;
    *(float *)((char *)channel + 0xA8) = zeroF;
    *(int *)((char *)channel + 0xB0) = zero;
    *(int *)((char *)channel + 0xAC) = zero;
    initChannelEnv((char *)channel + 8);
    initSoundParamBlock((char *)channel + 0x20);
    *((unsigned char *)channel + 0x38) = 0;
}

extern "C" f32 CalcPitchRatio__Q46nw4hbm3snd6detail4UtilFi(s32);
extern "C" f32 CalcVolumeRatio__Q46nw4hbm3snd6detail4UtilFf(f32);
extern "C" f32 GetValue__Q46nw4hbm3snd6detail3LfoCFv(void *);
extern "C" s32 OSDisableInterrupts();
extern "C" void OSRestoreInterrupts(s32);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...);
extern "C" void SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif(s32, s32, f32);
extern "C" void SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif_800E5718(s32, s32, f32);
extern "C" void SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif_800E58CC(s32, s32, f32);
extern "C" void SetRemoteSend__Q46nw4hbm3snd6detail7AxVoiceFif(s32, s32, f32);
extern "C" void SetVeVolume__Q46nw4hbm3snd6detail7AxVoiceFff(s32, f32, f32);
extern "C" void Stop__Q46nw4hbm3snd6detail7ChannelFv(void *);
extern "C" void Update__Q44nw4r3snd6detail3LfoFi(void *, int);
extern "C" void Update__Q46nw4hbm3snd6detail12EnvGeneratorFi(void *, int);
extern "C" void setVoiceMainVolume(s32, f32);
extern "C" void setVoicePlaybackRate(s32, f32);
extern "C" void setVoicePan(s32, f32);
extern "C" void setVoicePanY(s32, f32);
extern "C" void setVoiceSurroundPan(s32, f32);
extern "C" void setVoiceSurroundPan2(s32, f32);
extern "C" void setVoiceVolume(s32, f32);
extern "C" void setVoiceMixParam(s32, s32);
extern "C" void setVoiceExpress(s32, f32);
extern "C" void setVoiceMainSend(s32, f32);
extern "C" f32 envGeneratorGetVolume(void *);
extern f32 lbl_80560FC0;
extern f32 lbl_80560FC4;
extern f32 sSilenceVolumeMax;
extern f32 sVolumeMaxDb;
extern f32 sMicrotoneMax;
#pragma use_lmw_stmw on
#pragma push
#pragma opt_propagation off
#pragma opt_deadstores off
#pragma opt_common_subs off
#pragma opt_lifetimes off
extern "C" void Update__Q46nw4hbm3snd6detail7ChannelFb(void *arg0, s32 arg1) {
    f32 temp_f31, var_f30, temp_f29, var_f28, temp_f27, temp_f26, temp_f25;
    f32 temp_f24, temp_f23, temp_f22, temp_f21, temp_f20, var_f19;
    volatile f32 remoteOut[3], remoteVolume[4], remoteSend[4], remoteFx[4];
    volatile f32 *var_r28, *var_r28_2, *var_r29_2;
    s32 temp_r0, temp_r0_2, temp_r0_3, temp_r31, temp_r3_3, temp_r4_2;
    s32 var_r27, var_r29, var_r31;
    unsigned short temp_r3, temp_r3_2, temp_r4;
    unsigned char temp_r5, var_r0;

    var_r31 = arg1;
    if ((s32) *(unsigned char *)((char *)arg0 + 0x3A) != 0) {
        if ((s32) *(unsigned char *)((char *)arg0 + 0x39) != 0) var_r31 = 0;
        temp_f22 = GetValue__Q46nw4hbm3snd6detail3LfoCFv(((char *)arg0 + 0x20));
        temp_r3 = *(unsigned short *)((char *)arg0 + 0xC8);
        if (temp_r3 < (unsigned short) *(unsigned short *)((char *)arg0 + 0xC6))
            *(unsigned short *)((char *)arg0 + 0xC8) = (unsigned short)(temp_r3 + 1);
        temp_f31 = lbl_80560FC4;
        temp_f31 *= *(f32 *)((char *)arg0 + 0xB4);
        temp_f31 *= *(f32 *)((char *)arg0 + 0x40);
        temp_r4 = *(unsigned short *)((char *)arg0 + 0xC6);
        temp_r3_2 = *(unsigned short *)((char *)arg0 + 0xC8);
        if (temp_r3_2 >= temp_r4) {
            var_r0 = *(unsigned char *)((char *)arg0 + 0xC5);
        } else {
            temp_r5 = *(unsigned char *)((char *)arg0 + 0xC4);
            var_r0 = temp_r5 + ((s32)(temp_r3_2 * (*(unsigned char *)((char *)arg0 + 0xC5) - temp_r5)) / (s32)temp_r4);
        }
        temp_f31 *= (f32)var_r0 / sSilenceVolumeMax;
        var_f30 = lbl_80560FC4;
        var_f30 *= envGeneratorGetVolume(((char *)arg0 + 8));
        if ((unsigned char) *(unsigned char *)((char *)arg0 + 0x38) == 1)
            var_f30 *= CalcVolumeRatio__Q46nw4hbm3snd6detail4UtilFf(sVolumeMaxDb * temp_f22);
        if (((s32) *(s32 *)((char *)((char *)arg0 + 8)) == 3) && (lbl_80560FC0 == (temp_f31 * var_f30))) {
            Stop__Q46nw4hbm3snd6detail7ChannelFv(arg0);
            return;
        }
        var_f19 = lbl_80560FC0;
        temp_f20 = lbl_80560FC0;
        temp_f20 += (f32)(*(s32 *)((char *)arg0 + 0xCC) - *(s32 *)((char *)arg0 + 0xD0));
        if (var_f19 == *(f32 *)((char *)arg0 + 0xA8)) {
        } else {
            temp_r0 = *(s32 *)((char *)arg0 + 0xAC);
            temp_r3_3 = *(s32 *)((char *)arg0 + 0xB0);
            if (temp_r0 >= temp_r3_3) {
            } else {
                var_f19 = *(f32 *)((char *)arg0 + 0xA8) * (f32)(temp_r3_3 - temp_r0);
                if (temp_r3_3 == 0) Panic__Q26nw4hbm2dbFPCciPCce(sndChannelCppFile, 0x1B3, sndSweepLengthAssertMsg);
                var_f19 /= (f32) *(s32 *)((char *)arg0 + 0xB0);
            }
        }
        temp_f20 += var_f19;
        temp_f20 += *(f32 *)((char *)arg0 + 0xA4);
        if ((s32) *(unsigned char *)((char *)arg0 + 0x38) == 0) temp_f20 += temp_f22;
        var_f19 = lbl_80560FC4 * *(f32 *)((char *)arg0 + 0xC0);
        var_f19 *= *(f32 *)((char *)arg0 + 0x44);
        temp_f29 = CalcPitchRatio__Q46nw4hbm3snd6detail4UtilFi((s32)(sMicrotoneMax * temp_f20)) * var_f19;
        var_f28 = lbl_80560FC0;
        var_f28 += *(f32 *)((char *)arg0 + 0xB8);
        var_f28 += *(f32 *)((char *)arg0 + 0x48);
        if ((unsigned char) *(unsigned char *)((char *)arg0 + 0x38) == 2) var_f28 += temp_f22;
        remoteVolume[0] = lbl_80560FC4;
        temp_f27 = lbl_80560FC0;
        temp_f27 += *(f32 *)((char *)arg0 + 0xBC);
        temp_f27 += *(f32 *)((char *)arg0 + 0x4C);
        remoteOut[0] = lbl_80560FC0;
        remoteOut[1] = lbl_80560FC0;
        temp_f26 = lbl_80560FC0 + *(f32 *)((char *)arg0 + 0x50);
        remoteOut[2] = lbl_80560FC0;
        temp_f25 = lbl_80560FC0 + *(f32 *)((char *)arg0 + 0x54);
        temp_f24 = lbl_80560FC4 + *(f32 *)((char *)arg0 + 0x58);
        remoteSend[0] = lbl_80560FC0;
        temp_f23 = lbl_80560FC4 * *(f32 *)((char *)arg0 + 0x60);
        remoteFx[0] = lbl_80560FC0;
        temp_f22 = lbl_80560FC0 + *(f32 *)((char *)arg0 + 0x64);
        remoteOut[0] = lbl_80560FC0 + *(f32 *)((char *)arg0 + 0x68);
        remoteOut[1] = lbl_80560FC0 + *(f32 *)((char *)arg0 + 0x6C);
        remoteOut[2] = lbl_80560FC0 + *(f32 *)((char *)arg0 + 0x70);
        remoteVolume[0] = lbl_80560FC4 * *(f32 *)((char *)arg0 + 0x74);
        remoteSend[0] = lbl_80560FC0 + *(f32 *)((char *)arg0 + 0x84);
        remoteFx[0] = lbl_80560FC0 + *(f32 *)((char *)arg0 + 0x94);
        remoteVolume[1] = lbl_80560FC4 * *(f32 *)((char *)arg0 + 0x78);
        remoteSend[1] = lbl_80560FC0 + *(f32 *)((char *)arg0 + 0x88);
        remoteFx[1] = lbl_80560FC0 + *(f32 *)((char *)arg0 + 0x98);
        remoteVolume[2] = lbl_80560FC4 * *(f32 *)((char *)arg0 + 0x7C);
        remoteSend[2] = lbl_80560FC0 + *(f32 *)((char *)arg0 + 0x8C);
        remoteFx[2] = lbl_80560FC0 + *(f32 *)((char *)arg0 + 0x9C);
        remoteVolume[3] = lbl_80560FC4 * *(f32 *)((char *)arg0 + 0x80);
        remoteSend[3] = lbl_80560FC0 + *(f32 *)((char *)arg0 + 0x90);
        remoteFx[3] = lbl_80560FC0 + *(f32 *)((char *)arg0 + 0xA0);
        if (var_r31 != 0) {
            if ((s32) *(unsigned char *)((char *)arg0 + 0x3C) != 0) {
                temp_r4_2 = *(s32 *)((char *)arg0 + 0xB0);
                temp_r0_2 = *(s32 *)((char *)arg0 + 0xAC) + 3;
                *(s32 *)((char *)arg0 + 0xAC) = temp_r0_2;
                if (temp_r0_2 > temp_r4_2) *(s32 *)((char *)arg0 + 0xAC) = temp_r4_2;
            }
            Update__Q44nw4r3snd6detail3LfoFi(((char *)arg0 + 0x20), 3);
            Update__Q46nw4hbm3snd6detail12EnvGeneratorFi(((char *)arg0 + 8), 3);
        }
        temp_f21 = GetValue__Q46nw4hbm3snd6detail3LfoCFv(((char *)arg0 + 0x20));
        var_f19 = lbl_80560FC4;
        var_f19 = var_f19 * envGeneratorGetVolume(((char *)arg0 + 8));
        if ((unsigned char) *(unsigned char *)((char *)arg0 + 0x38) == 1)
            var_f19 *= CalcVolumeRatio__Q46nw4hbm3snd6detail4UtilFf(sVolumeMaxDb * temp_f21);
        temp_r31 = OSDisableInterrupts();
        temp_r0_3 = *(s32 *)((char *)arg0 + 0xE0);
        if (temp_r0_3 != 0) {
            setVoiceMainVolume(temp_r0_3, temp_f31);
            SetVeVolume__Q46nw4hbm3snd6detail7AxVoiceFff(*(s32 *)((char *)arg0 + 0xE0), var_f19, var_f30);
            setVoicePlaybackRate(*(s32 *)((char *)arg0 + 0xE0), temp_f29);
            setVoicePan(*(s32 *)((char *)arg0 + 0xE0), var_f28);
            setVoicePanY(*(s32 *)((char *)arg0 + 0xE0), temp_f27);
            setVoiceSurroundPan(*(s32 *)((char *)arg0 + 0xE0), temp_f26);
            setVoiceSurroundPan2(*(s32 *)((char *)arg0 + 0xE0), temp_f25);
            setVoiceVolume(*(s32 *)((char *)arg0 + 0xE0), temp_f24);
            setVoiceMixParam(*(s32 *)((char *)arg0 + 0xE0), *(s32 *)((char *)arg0 + 0x5C));
            setVoiceExpress(*(s32 *)((char *)arg0 + 0xE0), temp_f23);
            setVoiceMainSend(*(s32 *)((char *)arg0 + 0xE0), temp_f22);
            var_r28 = &remoteOut[0];
            var_r29 = 0;
            do {
                SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif_800E5718(*(s32 *)((char *)arg0 + 0xE0), var_r29, *var_r28);
                var_r29 += 1; var_r28 += 1;
            } while (var_r29 < 3);
            var_r29_2 = &remoteVolume[0];
            var_r28_2 = &remoteSend[0];
            var_r27 = 0;
            do {
                SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif(*(s32 *)((char *)arg0 + 0xE0), var_r27, *var_r29_2);
                SetRemoteSend__Q46nw4hbm3snd6detail7AxVoiceFif(*(s32 *)((char *)arg0 + 0xE0), var_r27, *var_r28_2);
                SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif_800E58CC(*(s32 *)((char *)arg0 + 0xE0), var_r27, *var_r28_2);
                var_r27 += 1; var_r28_2 += 1; var_r29_2 += 1;
            } while (var_r27 < 4);
        }
        OSRestoreInterrupts(temp_r31);
    }
}
#pragma pop
extern "C" void Start__Q46nw4hbm3snd6detail7ChannelFRCQ46nw4hbm3snd6detail8WaveDatal(void *channel, const void *waveData, long length) {
    /* Start playback of the given wave data on this channel. */
    *(long *)((char *)channel + 0xD4) = length;
    resetSoundLfo((char *)channel + 0x20);
    resetEnvGenerator((char *)channel + 8);
    *(int *)((char *)channel + 0xAC) = 0;
    Setup__Q46nw4hbm3snd6detail7AxVoiceFRCQ46nw4hbm3snd6detail8WaveData(*(void **)((char *)channel + 0xE0), waveData);
    Start__Q46nw4hbm3snd6detail7AxVoiceFv(*(void **)((char *)channel + 0xE0));
    *(signed char *)((char *)channel + 0x3A) = 1;
}

extern "C" void Release__Q46nw4hbm3snd6detail7ChannelFv(void *channel) {
    /* Move a non-released channel to the released state (lowering its voice
     * priority) and clear its active flag. */
    struct ChannelState {
        unsigned char pad[8];
        int state;            /* +0x08 */
        unsigned char pad0C[0x39 - 0x0C];
        unsigned char active; /* +0x39 */
        unsigned char pad3A[0xE0 - 0x3A];
        void *voice;          /* +0xE0 */
    };
    ChannelState *ch = (ChannelState *)channel;

    if (ch->state != 3) {
        if (ch->voice != (void *)0)
            SetPriority__Q46nw4hbm3snd6detail7AxVoiceFi(ch->voice, 1);
        ch->state = 3;
    }
    ch->active = 0;
}

extern "C" char sndChannelCppFile[];
extern "C" char lbl_80322924[];
extern "C" char sndNullObjAssertMsg[];
extern "C" char utInstanceManagerHeader[];
extern "C" void Stop__Q46nw4hbm3snd6detail7AxVoiceFv(void *);
extern "C" void Free__Q46nw4hbm3snd6detail7AxVoiceFv(void *);
extern "C" int OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(int);
extern "C" void Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(void *, void **, void *);
/* nw4hbm::snd::detail::Channel::Stop(): stop the AX voice this channel is
 * playing and give it back, clear the channel's pause/start/active flags, hand
 * the channel from the global ChannelManager's `active` list back into its
 * `idle` list, and report the stop (status 0) to the client's completion
 * callback.  Interrupts stay disabled throughout so the list move and the
 * callback can never be seen half done by the per-frame update. */
extern "C" void Stop__Q46nw4hbm3snd6detail7ChannelFv(void *arg0)
{
  /* The parts of a Channel this path touches. */
  struct ChannelState {
    unsigned char pad0[0x39];
    unsigned char paused;        /* +0x39: Update() runs the channel at zero speed */
    unsigned char started;       /* +0x3A: Start() has been called on it */
    unsigned char inActiveList;  /* +0x3B: AllocChannel() put it on the active list */
    unsigned char pad3C[0xD8 - 0x3C];
    void (*callback)(void *, int, unsigned long); /* +0xD8: client's ChannelCallback hook */
    unsigned long callbackArg;                    /* +0xDC: its user argument */
    void *voice;                                  /* +0xE0: the AxVoice it is playing */
  };

  int enabled;
  void *insertPos;
  void *idleBeginNode;
  char *manager;
  char *activeBegin;
  char *idleBegin;
  void *voice;
  void (*callback)(void *, int, unsigned long);
  void *idleSentinel;
  char *dtorRecord;
  void *activeSentinel;
  ChannelState *channel = (ChannelState *)arg0;

  enabled = OSDisableInterrupts();
  voice = channel->voice;
  if (!voice)
  {
    /* Nothing was playing; the channel is already in the idle list. */
    OSRestoreInterrupts(enabled);
    return;
  }
  Stop__Q46nw4hbm3snd6detail7AxVoiceFv(voice);
  Free__Q46nw4hbm3snd6detail7AxVoiceFv(channel->voice);
  int active = channel->inActiveList;
  channel->voice = 0;
  channel->paused = 0;
  channel->started = 0;
  if (active)
  {
    channel->inActiveList = 0;
    if (((signed char) sChannelManagerInitialized) == 0)
    {
      /* First use from this path: build the ChannelManager singleton, both of
       * its lists empty with each sentinel circling itself, and queue its
       * destruction with the runtime. */
      manager = sChannelManager;
      idleBegin = manager + 4;   // &manager->idle.head
      dtorRecord = sChannelManagerDtorRecord;
      *(volatile int *)manager = 0;                   // idle.size
      idleSentinel = idleBegin;
      activeBegin = manager + 0x10;   // &manager->active.head
      activeSentinel = activeBegin;
      *(void * volatile *)idleBegin = 0;              // idle.head.next
      *(void * volatile *)(manager + 8) = 0;          // idle.head.prev
      *(void * volatile *)activeBegin = 0;            // active.head.next
      *(void * volatile *)(manager + 0x14) = 0;       // active.head.prev
      *(void * volatile *)idleBegin = idleSentinel;   // an empty list circles itself
      *(void * volatile *)(manager + 8) = idleSentinel;
      *(volatile int *)(manager + 0xC) = 0;           // active.size
      *(void * volatile *)activeBegin = activeSentinel;
      *(void * volatile *)(manager + 0x14) = activeSentinel;
      ((void (*)(void *, void *, void *)) __register_global_object)(manager, &__dt__Q46nw4hbm3snd6detail14ChannelManagerFv, dtorRecord);
      sChannelManagerInitialized = 1;
    }
    manager = sChannelManager;
    if (!channel)
    {
      Panic__Q26nw4hbm2dbFPCciPCce(utInstanceManagerHeader /* "InstanceManager.h" */, 0x77, sndNullObjAssertMsg /* "NW4HBM:Pointer must not be NULL (obj)" */);
    }
    if (*(int *)(manager + 0xC))   // the manager's active list is not empty
    {
      /* Take the channel out of the active list (+0xC) and put it back at the
       * head of the idle one (iterator at +4, its sentinel). */
      if (!channel)
      {
        Panic__Q26nw4hbm2dbFPCciPCce(sLinkListFile, 0x233, sNullPtrMsg);
      }
      Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(manager + 0xC, channel);
      idleBeginNode = manager + 4;
      if (!channel)
      {
        Panic__Q26nw4hbm2dbFPCciPCce(sLinkListFile, 0x233, sNullPtrMsg);
      }
      insertPos = idleBeginNode;
      Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(manager, &insertPos, channel);
    }
  }
  callback = channel->callback;
  if (callback)
  {
    /* Channel::ChannelCallbackStatus 0 = stopped. */
    callback(channel, 0, channel->callbackArg);
  }
  OSRestoreInterrupts(enabled);
}

extern "C" void clampChannelFrameCounter(void *channel, int delta) {
    /* Advance a channel's frame counter (+0xAC) by delta, clamping it to its limit (+0xB0). */
    int counter = *(int *)((char *)channel + 0xAC) + delta;
    int limit = *(int *)((char *)channel + 0xB0);
    *(int *)((char *)channel + 0xAC) = counter;
    if (counter > limit) {
        *(int *)((char *)channel + 0xAC) = limit;
    }
}

extern "C" void setChannelNote(void *channel, int frameLimit, signed char slideFlag, float pitch) {
    /* Set up a channel's note: store its pitch (+0xA8) and frame limit (+0xB0),
     * write the slide-enable byte (+0x3C), and reset the frame counter at +0xAC. */
    *(float *)((char *)channel + 0xA8) = pitch;
    *(int *)((char *)channel + 0xB0) = frameLimit;
    *(signed char *)((char *)channel + 0x3C) = slideFlag;
    *(int *)((char *)channel + 0xAC) = 0;
}

#pragma opt_lifetimes off
extern "C" void VoiceCallback__Q46nw4hbm3snd6detail7ChannelFPQ46nw4hbm3snd6detail7AxVoiceQ56nw4hbm3snd6detail7AxVoice14CallbackStatusPv(void *arg0, int arg1, void *arg2)
{
  int zero = 0;
  char *channel = (char *) arg2;
  char *manager;
  void *head;
  void *tail;
  void (*callback)(void *, int, unsigned long);
  if (channel == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(sndChannelCppFile, 0x1C4, lbl_80322924);
  }
  switch (arg1)
  {
    case 0:
      arg1 = 2;
      Free__Q46nw4hbm3snd6detail7AxVoiceFv(arg0);
      break;

    case 1:
      arg1 = 3;
      Free__Q46nw4hbm3snd6detail7AxVoiceFv(arg0);
      break;

    case 2:

    case 3:
      arg1 = 1;
      break;

    default:
      break;

  }

  callback = *((void (**)(void *, int, unsigned long)) (channel + 0xD8));
  if (callback)
  {
    callback(channel, arg1, *((unsigned long *) (channel + 0xDC)));
  }
  *((int *) (channel + 0xE0)) = zero;
  channel[0x39] = zero;
  channel[0x3A] = zero;
  channel[0x3B] = zero;
  if (((signed char) lbl_8055DE28) == 0)
  {
    ChannelManagerLayout *globalManager = (ChannelManagerLayout *) lbl_80412778;
    *((volatile int *) lbl_80412778) = zero;
    *((void * volatile *) (((char *) globalManager) + 0x4)) = 0;
    void *idleSentinel = &globalManager->idle.head;
    void *activeSentinel = &globalManager->active.head;
    *((void * volatile *) (((char *) globalManager) + 0x8)) = 0;
    *(((char *) globalManager) + (((0x10 & 0xFFu) & 0xFFu) & 0xFFu)) = 0;
    *((int *) (((char *) globalManager) + 0xC)) = zero;
    *((void * volatile *) (((char *) globalManager) + 0x14)) = 0;
    *((void **) (((char *) globalManager) + 0x8)) = idleSentinel;
    *((void **) (((char *) globalManager) + 0x4)) = idleSentinel;
    *((void **) (((char *) globalManager) + 0x10)) = activeSentinel;
    *((void **) (((char *) globalManager) + 0x14)) = activeSentinel;
    ((void (*)(void *, void *, void *, void *, void *)) __register_global_object)(globalManager, &__dt__Q46nw4hbm3snd6detail14ChannelManagerFv, lbl_8040EC78, activeSentinel, idleSentinel);
    lbl_8055DE28 = 1;
  }
  manager = lbl_80412778;
  if (channel == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(utInstanceManagerHeader, 0x77, sndNullObjAssertMsg);
  }
  if (*((int *) (manager + 0xC)))
  {
    if (channel == 0)
    {
      Panic__Q26nw4hbm2dbFPCciPCce(utLinkListHeader4, 0x233, sndChannelNullPtrAssertMsg3);
    }
    Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(manager + 0xC, channel);
    if (channel == 0)
    {
      Panic__Q26nw4hbm2dbFPCciPCce(utLinkListHeader4, 0x233, sndChannelNullPtrAssertMsg3);
    }
    head = manager + 4;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(manager, &head, channel);
  }
}
#pragma opt_lifetimes reset
extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(void *, void **);
extern "C" void Warning__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...);
extern "C" void *GetInstance__Q46nw4hbm3snd6detail9AxManagerFv(void);
extern "C" int AllocVoice__Q46nw4hbm3snd6detail9AxManagerFiiiPFPQ46nw4hbm3snd6detail7AxVoiceQ56nw4hbm3snd6detail7AxVoice14CallbackStatusPv_vPv(int, int, int, void *, void *);
extern "C" char utLinkListHeader3[];
extern "C" char utIsEmptyAssertMsg2[];
extern "C" char utLinkListHeader2[];
extern "C" char sndChannelNullPtrAssertMsg2[];
extern "C" char sndChannelNullPtrAssertMsg[];
extern "C" char utLinkListHeader[];
extern "C" void *AllocChannel__Q46nw4hbm3snd6detail7ChannelFiiiPFPQ46nw4hbm3snd6detail7ChannelQ56nw4hbm3snd6detail7Channel21ChannelCallbackStatusUl_vUl(int arg0, int arg1, int arg2, void (*arg3)(void *, int, unsigned long), unsigned long arg4)
{
#pragma use_lmw_stmw off
  char *const file = sndChannelCppFile;
  int valid = 0;
  if ((arg2 >= 0) && (arg2 <= 0xFF))
  {
    valid = 1;
  }
  if (valid == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(file, 0x1F9, file + 0x64, arg2, 0, 0xFF);
  }
  int irq = OSDisableInterrupts();
  if (((signed char) lbl_8055DE28) == 0)
  {
    int zero = 0;
    *((void * volatile *) (lbl_80412778 + 0x4)) = 0;
    void *activeSentinel = lbl_80412778 + 0x10;
    void *idleSentinel = lbl_80412778 + 0x4;
    *((void * volatile *) (lbl_80412778 + 0x8)) = 0;
    *((void * volatile *) (lbl_80412778 + 0x10)) = 0;
    *((void * volatile *) (lbl_80412778 + 0x14)) = 0;
    *((volatile int *) lbl_80412778) = zero;
    *((void **) (lbl_80412778 + 0x4)) = idleSentinel;
    *((void **) (lbl_80412778 + 0x8)) = idleSentinel;
    *((int *) (lbl_80412778 + 0xC)) = zero;
    *((void **) (lbl_80412778 + 0x10)) = activeSentinel;
    *((void **) (lbl_80412778 + 0x14)) = activeSentinel;
    ((void (*)(void *, void *, void *)) __register_global_object)(lbl_80412778, &__dt__Q46nw4hbm3snd6detail14ChannelManagerFv, lbl_8040EC78);
    lbl_8055DE28 = 1;
  }
  char *manager = lbl_80412778;
  void *channel;
  char *insertPosVal;
  void *iter;
  if ((*((int *) manager)) == 0)
  {
    channel = 0;
  }
  else
  {
    if ((*((int *) manager)) == 0)
    {
      Panic__Q26nw4hbm2dbFPCciPCce(utLinkListHeader3, 0x1F1, utIsEmptyAssertMsg2);
    }
    channel = *((void **) (manager + 4));
    if (channel == 0)
    {
      Panic__Q26nw4hbm2dbFPCciPCce(utLinkListHeader, 0x23D, sndChannelNullPtrAssertMsg);
    }
    if (channel == 0)
    {
      Panic__Q26nw4hbm2dbFPCciPCce(utLinkListHeader2, 0x193, sndChannelNullPtrAssertMsg2);
    }
    iter = *((void * volatile *) (manager + 4));
    Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(manager, &iter);
    insertPosVal = manager + 0x10;
    if (channel == 0)
    {
      Panic__Q26nw4hbm2dbFPCciPCce(utLinkListHeader4, 0x233, sndChannelNullPtrAssertMsg3);
    }
    void *insertPos[1];
    insertPos[0] = insertPosVal;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(manager + 0xC, insertPos, channel);
  }
  if (channel == 0)
  {
    if (channel == 0)
    {
      Warning__Q26nw4hbm2dbFPCciPCce(file, 0x200, file + 0xA8);
    }
    OSRestoreInterrupts(irq);
    return 0;
  }
  *((signed char *) (((char *) channel) + 0x3B)) = 1;
  int voice = ((int (*)(void *, int, int, int, void *, void *)) AllocVoice__Q46nw4hbm3snd6detail9AxManagerFiiiPFPQ46nw4hbm3snd6detail7AxVoiceQ56nw4hbm3snd6detail7AxVoice14CallbackStatusPv_vPv)(GetInstance__Q46nw4hbm3snd6detail9AxManagerFv(), arg0, arg1, arg2, &VoiceCallback__Q46nw4hbm3snd6detail7ChannelFPQ46nw4hbm3snd6detail7AxVoiceQ56nw4hbm3snd6detail7AxVoice14CallbackStatusPv, channel);
  if (voice == 0)
  {
    OSRestoreInterrupts(irq);
    return 0;
  }
  *((int *) (((char *) channel) + 0xE0)) = voice;
  InitParam__Q46nw4hbm3snd6detail7ChannelFPFPQ46nw4hbm3snd6detail7ChannelQ56nw4hbm3snd6detail7Channel21ChannelCallbackStatusUl_vUl(channel, arg3, arg4);
  OSRestoreInterrupts(irq);
  return channel;
}

extern "C" void clearChannelCallback(void *channel) {
    if (channel != 0) {
        *(int *)((char *)channel + 0xD8) = 0;
        *(int *)((char *)channel + 0xDC) = 0;
    }
}

extern "C" char sndChannelNullPtrAssertMsg[];
extern "C" char utLinkListHeader[];
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...) __attribute__((noreturn));
extern "C" void Update__Q46nw4hbm3snd6detail7ChannelFb(void *, int);


#pragma use_lmw_stmw off
extern "C" void UpdateAllChannel__Q46nw4hbm3snd6detail7ChannelFv(void) {
    register LinkListNode *node;
    register LinkListNode *end;
    register void *zero = 0;
    register ChannelManagerLayout *manager;
    register LinkListNode *current;
    register int one = 1;

    if ((signed char)lbl_8055DE28 == 0) {
        manager = (ChannelManagerLayout *)lbl_80412778;
        *(volatile void **)&manager->idle.head.next = zero;
        char *activeSentinel = (char *)manager + 0x10;
        char *idleSentinel = (char *)manager + 4;
        *(volatile void **)&manager->idle.head.prev = zero;
        *(volatile void **)&manager->active.head.next = zero;
        *(volatile void **)&manager->active.head.prev = zero;
        *(volatile int *)lbl_80412778 = 0;
        manager->idle.head.next = idleSentinel;
        manager->idle.head.prev = idleSentinel;
        manager->active.size = 0;
        manager->active.head.next = activeSentinel;
        manager->active.head.prev = activeSentinel;
        ((void (*)(void *, void *, void *))__register_global_object)(manager, &__dt__Q46nw4hbm3snd6detail14ChannelManagerFv, lbl_8040EC78);
        lbl_8055DE28 = one;
    }
    node = (LinkListNode *)((ChannelManagerLayout *)lbl_80412778)->active.head.next;
    end = &((ChannelManagerLayout *)lbl_80412778)->active.head;
    goto loop_cond;
loop_top:
    current = node;
    node = (LinkListNode *)*((void **)node);
    if (current == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(utLinkListHeader, 0x23D, sndChannelNullPtrAssertMsg);
    Update__Q46nw4hbm3snd6detail7ChannelFb(current, 1);
loop_cond:
    if ((signed char)lbl_8055DE28 == 0) {
        manager = (ChannelManagerLayout *)lbl_80412778;
        *(volatile void **)&manager->idle.head.next = zero;
        char *activeSentinel = (char *)manager + 0x10;
        char *idleSentinel = (char *)manager + 4;
        *(volatile void **)&manager->idle.head.prev = zero;
        *(volatile void **)&manager->active.head.next = zero;
        *(volatile void **)&manager->active.head.prev = zero;
        *(volatile int *)lbl_80412778 = 0;
        manager->idle.head.next = idleSentinel;
        manager->idle.head.prev = idleSentinel;
        manager->active.size = 0;
        manager->active.head.next = activeSentinel;
        manager->active.head.prev = activeSentinel;
        ((void (*)(void *, void *, void *))__register_global_object)(manager, &__dt__Q46nw4hbm3snd6detail14ChannelManagerFv, lbl_8040EC78);
        lbl_8055DE28 = one;
    }
    if (node != end) goto loop_top;
}
extern void *__dt__Q46nw4hbm2ut6detail12LinkListImplFv(void *, int);
extern void *fn_80128668(void *);
extern "C" {
extern char sndChannelCppFile[];
extern char sndChannelNullPtrAssertMsg[];
extern char utLinkListHeader[];
extern char sndChannelNullPtrAssertMsg2[];
extern char utLinkListHeader2[];
extern char utIsEmptyAssertMsg2[];
extern char utLinkListHeader3[];
extern char sndChannelNullPtrAssertMsg3[];
extern char utLinkListHeader4[];
extern char lbl_8040EC78[];
extern char lbl_80412778[];
extern unsigned char lbl_8055DE28;
extern void __register_global_object(void*,void*,void*,void*,void*,void*);
extern int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(int);
extern void Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(void*,void**);
extern void Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(void*,void**,void*);
extern void InitParam__Q46nw4hbm3snd6detail7ChannelFPFPQ46nw4hbm3snd6detail7ChannelQ56nw4hbm3snd6detail7Channel21ChannelCallbackStatusUl_vUl(void*,void(*)(void*,int,unsigned long),unsigned long);
extern int __dt__Q46nw4hbm3snd6detail14ChannelManagerFv(int,int);
extern char sndChannelNullPtrAssertMsg[];
extern char utLinkListHeader[];
extern char sndChannelNullPtrAssertMsg2[];
extern char utLinkListHeader2[];
extern char utIsEmptyAssertMsg2[];
extern char utLinkListHeader3[];
extern char sndChannelNullPtrAssertMsg3[];
extern char utLinkListHeader4[];
extern char lbl_8040EC78[];
extern void Warning__Q26nw4hbm2dbFPCciPCce(const char*, int, const char*, ...);
extern void *GetInstance__Q46nw4hbm3snd6detail9AxManagerFv(void);
extern int AllocVoice__Q46nw4hbm3snd6detail9AxManagerFiiiPFPQ46nw4hbm3snd6detail7AxVoiceQ56nw4hbm3snd6detail7AxVoice14CallbackStatusPv_vPv(int,int,int,void*,void*);
extern void VoiceCallback__Q46nw4hbm3snd6detail7ChannelFPQ46nw4hbm3snd6detail7AxVoiceQ56nw4hbm3snd6detail7AxVoice14CallbackStatusPv(void*,int,void*);
}
