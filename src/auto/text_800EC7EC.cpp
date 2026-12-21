#include <types.h>
extern "C" void OSSetPeriodicAlarm(void*, u32, u32, u32, u32, u32, void*);
extern "C" void fn_800EEBA8(void*, u64, u64);
extern "C" void Close__Q46nw4hbm3snd6detail8SeqTrackFv(void *);
extern "C" void* __dt__Q46nw4hbm3snd6detail9FrameHeapFv(void*, s32);
extern u8 lbl_80323058[], lbl_80323070[];
extern "C" bool ParseNextTick__Q46nw4hbm3snd6detail9SeqPlayerFb(void *, bool);
extern "C" void SeqPlayer_InitParam(void *, s32, void *);
extern "C" void SetSustain__Q46nw4hbm3snd6detail12EnvGeneratorFi_800F0E9C(void *, s32);
extern "C" void UpdateChannelParam__Q46nw4hbm3snd6detail8SeqTrackFv(void *);
extern "C" void MEMFreeToFrmHeap(void *, u32);
extern "C" void MEMDestroyFrmHeap(void *);
extern "C" void *MEMAllocFromFrmHeapEx(void *, u32, s32);
extern "C" void *MEMCreateFrmHeapEx(void *, u32, u16);
#pragma push
#pragma small_data off
extern u8 lbl_80322D74[];
extern u8 sndAssertFileStrings[];
#pragma pop
extern u8 lbl_80322F38[], lbl_80322F5C[], lbl_80322F68[], lbl_80322F8C[];
extern u8 lbl_80322F98[], lbl_80322FBC[], lbl_80322FC8[], lbl_80322FEC[];
extern u8 lbl_80322FF8[], lbl_8032301C[];
extern "C" void DVDClose(void *);
extern "C" void resetSoundArchiveState(void *);
namespace nw4hbm { namespace snd { namespace detail {
class FrameHeap {
public:
    bool Create(void *, unsigned long);
    void *Alloc(unsigned long, void (*)(void *, unsigned long, void *), void *);
    void Destroy();
};
/* Envelope generator of a sequence note (snd_EnvGenerator.cpp).  Update() runs
 * the state machine: attack multiplies the volume up to full, decay drops it by
 * decayStep per step down to the sustain level, release drops it by releaseStep
 * per step.  The Set* functions turn a 0-0x7F index into those steps. */
class EnvGenerator {
public:
    s32 state;             /* +0x00 0=attack 1=decay 2=sustain 3=release */
    f32 volume;            /* +0x04 current envelope value */
    f32 decayStep;         /* +0x08 volume off per step while decaying, from SetDecay(0-0x7F) */
    f32 releaseStep;       /* +0x0C volume off per step while releasing, from SetRelease(0-0x7F) */
    f32 attackFactor;      /* +0x10 volume times this per step while attacking, from SetAttack(0-0x7F) */
    u8 sustain;            /* +0x14 sustain level (0-0x7F) the decay stops at */

    void SetRelease(int);
    void SetDecay(int);
    void SetSustain(int);
};
class PoolImpl { public: void DestroyImpl(void *, unsigned long); };
class RemoteSpeakerManager { public: void Setup(); };
   }}}
struct FrameHeapDestroyListView {
    u32 unknown;
    void *tail;
};
struct FrameHeapDestroyView {
    void *heap;
    u32 count;
    FrameHeapDestroyListView list;
};
namespace nw4r { namespace snd { namespace detail {
class PoolImpl { public: void *AllocImpl(); };
}}}
extern f32 lbl_80560FE8, lbl_80561008, lbl_8056100C, lbl_80561010, lbl_80561014;
#pragma push
#pragma small_data off
extern f64 lbl_80561000;
#pragma pop
extern u8 lbl_80322B80[], lbl_80322C50[], lbl_80322C90[];
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char*, int, const char*, ...);
extern "C" s32 fn_800F1080(void*, const void*, s32);
#pragma push
#pragma small_data off
extern u8 lbl_80322D24[];
extern u8 lbl_80322D00[];
#pragma pop
#define sLinkListHeaderFile lbl_80322D24
#define sLinkListNullPtrMsg lbl_80322D00

enum {
    LINK_LIST_SENTINEL_OFFSET = 0x04,
    LINK_LIST_PUSH_BACK_LINE = 0x233,
    BASIC_SOUND_EXT_PLAYER_OFFSET = 0x14,
    BASIC_SOUND_EXT_PLAYER_LINK_OFFSET = 0xD0
};

#pragma push
#pragma small_data off
extern f32 lbl_80561018;
extern f32 lbl_8056101C;
extern f32 lbl_80561020;
extern f64 lbl_80561028;
#pragma pop

extern f32 lbl_8056106C;
extern u8 lbl_80323268[];
struct MmlParserStrPool { u8 file[0x18]; u8 trackNull[0x28]; u8 playerNull[0x2c]; u8 more[0x80]; };
extern u8 lbl_80323B28[];
extern u8 lbl_80323B94[];
extern "C" u32 nextSndRandom(void);
extern u8 lbl_80323BEC[];
extern u8 lbl_80323C14[];
extern u8 lbl_80323C3C[];
extern u8 sLinkListFileName[];
extern u8 sPointerNullMsg[];
#pragma push
#pragma small_data off
extern u8 lbl_80412A6C[];
#pragma pop

extern "C" void PauseAllChannel__Q46nw4hbm3snd6detail8SeqTrackFb(void*, bool);
extern "C" void* Instance__15EmissionManagerFv(void);

#pragma push
#pragma small_data off
extern u8 sRemoteSpeakerFile[];
extern u8 sRemoteSpeakerTimeLimitMsg[];
#pragma pop
extern "C" u64 OSGetTime(void);
extern "C" void OSCancelAlarm(void *);
extern "C" void* OSGetAlarmUserData(void*);
extern "C" void* initRemoteSpeaker(void*);
extern u8 lbl_804127A8[];
extern u8 lbl_8055DE40;
extern "C" void Warning__Q26nw4hbm2dbFPCciPCce(const char*, int, const char*, ...);
extern "C" void* OSGetAlarmUserData(void*);
extern "C" void* initRemoteSpeaker(void*);
extern u8 lbl_804127A8[];
extern u8 lbl_8055DE40;
extern "C" void Warning__Q26nw4hbm2dbFPCciPCce(const char*, int, const char*, ...);

namespace nw4hbm { namespace snd {
class MemorySoundArchive {
public:
    s32 detail_GetFileAddress(u32) const;
};
namespace detail {
class SeqFileReader {
public:
    void *GetBaseAddress() const;
};
class SeqPlayer {
public:
    void SetVolume(float);
};
class SeqTrack {
public:
    s16 field_0x94;
};
class SeqTrack2;
class MmlSeqTrack {
public:
    u8 pad0[0x54];
    const u8 *cur;
    s32 field_0x58;
    u8 field_0x5c;
    u8 pad5d;
    u8 field_0x5e;
    u8 pad5f[0x87 - 0x5f];
    s8 transpose;
    u8 pad88[0xb4 - 0x88];
    SeqPlayer *player;
    u8 padb8[0xc0 - 0xb8];
    u8 field_0xc0;
    u8 field_0xc1;
    u8 field_0xc2;
};
class MmlParser {
public:
    enum SeqArgType { ARG_BYTE = 0, ARG_WORD = 1, ARG_VLQ = 2, ARG_EXPR = 3, ARG_VAR = 4 };
    virtual void CommandProc(MmlSeqTrack *, u32, s32, s32) const;
    virtual void NoteOnCommandProc(MmlSeqTrack *, int, int, s32, u8) const;
    s32 ReadArg(const u8 **, SeqPlayer *, SeqTrack *, SeqArgType) const;
    int Parse(MmlSeqTrack *, bool) const;
};
}}}

extern u8 lbl_80323E98[]; /* nw4hbm::snd::detail::SeqPlayer vtable (secondary at +0x98) */
#define sSeqPlayerVtable lbl_80323E98
extern u8 lbl_803239C0[];
extern u8 lbl_80323AF8[];

extern u8 lbl_803231D8[];
extern "C" s32 soundArchiveReadFilePos(void *, u32, s32, s32 *);
extern "C" s32 soundArchiveReadGroupInfo(void *, s32, void *);
extern "C" s32 soundArchiveReadGroupItemInfo(void *, s32, s32, void *);
extern "C" void *memcpy(void *, const void *, u32);

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Forward declarations for DisposeCallbackManager cluster */
extern "C" void __array_delete(void* a, void* b, s32 c, s32 d);
extern "C" void* __dt__Q46nw4hbm3snd6detail7ChannelFv(void*, s32);
extern "C" u32 OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(u32 level);
extern "C" void __register_global_object(void* p, void* dtor, void* allocator);
extern "C" void* __dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_800EAF54(
    void* this_, s32 flag);
extern "C" void __dt__Q46nw4hbm2ut6detail12LinkListImplFv(void*, u32);
extern "C" s32 fn_80128668(void*);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char* file, int line,
                                              const char* fmt, ...);
extern "C" void Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(
    void*, void*, void*);
extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(void*, void*);

#pragma push
#pragma small_data off
extern u8 lbl_8040EC90[];
extern u8 lbl_80412790[];
extern u8 lbl_8041279C[];
extern u8 lbl_80322B74[];
extern u8 lbl_80322B50[];
#pragma pop

extern u8 lbl_8055DE30;
extern u32 lbl_8055DEA0;

extern s32 fn_80128668(void);
#define fn_80128668_noarg() ((s32 (*)(void))fn_80128668)()

extern "C" void destroySndChannelPool(void) {
    /* Register the global sound Channel's destructor with the dispose callback
     * manager so it is torn down at shutdown (0xE8-byte object, priority 0x41). */
    __array_delete(&lbl_8040EC90, &__dt__Q46nw4hbm3snd6detail7ChannelFv, 0xE8, 0x41);
}

extern "C" void* GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv(void) {
    /* Return the singleton DisposeCallbackManager instance, initializing it once
     * under interrupt-disable and registering its destructor for global cleanup. */
    u32 interruptLevel;
    void* sentinel;
    s8 isInitialized;

    interruptLevel = OSDisableInterrupts();
    isInitialized = (s8)lbl_8055DE30;
    if (isInitialized != 0) {
        goto skip_init;
    }

    sentinel = &lbl_8041279C[4];
    *(u32*)&lbl_8041279C[4] = 0;
    *(u32*)&lbl_8041279C[8] = 0;
    *(u32*)&lbl_8041279C[0] = 0;
    *(void**)&lbl_8041279C[4] = sentinel;
    *(void**)&lbl_8041279C[8] = sentinel;
    __register_global_object(&lbl_8041279C, (void*)&__dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_800EAF54, &lbl_80412790);
    lbl_8055DE30 = 1;

skip_init:
    OSRestoreInterrupts(interruptLevel);
    return &lbl_8041279C;
}

/* Destroys a DisposeCallbackManager's base LinkListImpl and, if requested, frees the object storage. */
extern "C" void* __dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_800EAF54(
    void* this_, s32 deleteFlag) {
    if (this_) {
        if (this_ != NULL) {
            __dt__Q46nw4hbm2ut6detail12LinkListImplFv(this_, 0);
        }

        if (deleteFlag > 0) {
            fn_80128668(this_);
        }
    }
    return this_;
}

extern "C" void RegisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(
    void* this_, void* pCallback) {
    /* Register a dispose callback in the manager's callback list (interrupt-safe). */
    u32 savedInterruptState;
    void* callbackListNode;
    void* iterator;

    savedInterruptState = OSDisableInterrupts();
    callbackListNode = (void*)((u8*)this_ + 4);

    if (pCallback == NULL) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80322B74, 0x233,
                                     (const char*)lbl_80322B50);
    }

    iterator = callbackListNode;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(
        this_, &iterator, pCallback);

    OSRestoreInterrupts(savedInterruptState);
}

/* nw4hbm::snd::detail::DisposeCallbackManager::UnregisterDisposeCallback: remove a dispose callback node from mCallbackList (+0x0) with interrupts disabled. */
extern "C" void UnregisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(
    void* this_, void* pCallback) {
    u32 savedInterruptState;
    void* manager;
    void* callbackNode;

    manager = this_;
    callbackNode = pCallback;
    savedInterruptState = OSDisableInterrupts();

    if (callbackNode == NULL) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80322B74, 0x233,
                                     (const char*)lbl_80322B50);
    }

    Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(manager, callbackNode);

    OSRestoreInterrupts(savedInterruptState);
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void Dispose__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPvUlPv(void* object, u32 size, void* user) {
    extern u8 lbl_80322B44[];
    extern u8 lbl_80322B20[];
    struct ListNode { ListNode* next; ListNode* previous; };
    struct Callback : ListNode {
        virtual void unused();
        virtual void dispose(void*, void*);
    };
    struct Iterator {
        ListNode* mPointer;
        Iterator(ListNode* p) : mPointer(p) {}
        Iterator operator++(int) {
            Iterator it = *this;
            mPointer = mPointer->next;
            return it;
        }
        Callback* operator->() const {
            if (mPointer == 0)
                Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80322B44, 0x23D, (const char*)lbl_80322B20);
            return (Callback*)mPointer;
        }
        bool operator!=(const Iterator& o) const { return mPointer != o.mPointer; }
    };
    struct List {
        u32 count;
        ListNode node;
        Iterator GetBeginIter() { return Iterator(node.next); }
        Iterator GetEndIter() { return Iterator(&node); }
    };
    void* start = object;
    void* end = (u8*)start + size;
    unsigned long outerLevel = OSDisableInterrupts();
    for (Iterator it = ((List*)GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv())->GetBeginIter();
         it != ((List*)GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv())->GetEndIter();) {
        Iterator cur = it++;
        cur->dispose(start, end);
    }
    OSRestoreInterrupts(outerLevel);
}
#pragma pop
#pragma push
#pragma use_lmw_stmw off
extern "C" void DisposeWave__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPvUlPv_800EB214(void* object, u32 size, void* user) {
    extern u8 lbl_80322B44[];
    extern u8 lbl_80322B20[];
    struct ListNode { ListNode* next; ListNode* previous; };
    struct Callback : ListNode {
        virtual void unused0();
        virtual void unused1();
        virtual void dispose(void*, void*);
    };
    struct Iterator {
        ListNode* mPointer;
        Iterator(ListNode* p) : mPointer(p) {}
        Iterator operator++(int) {
            Iterator it = *this;
            mPointer = mPointer->next;
            return it;
        }
        Callback* operator->() const {
            if (!mPointer)
                Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80322B44, 0x23D, (const char*)lbl_80322B20);
            return (Callback*)mPointer;
        }
        bool operator!=(const Iterator& o) const { return mPointer != o.mPointer; }
    };
    struct List {
        u32 count;
        ListNode node;
        Iterator GetBeginIter() { return Iterator(node.next); }
        Iterator GetEndIter() { return Iterator(&node); }
    };
    struct KeepAlive { void* start; void* end; unsigned long outer; } keep;
    keep.start = object;
    keep.end = (u8*)object + size;
    keep.outer = OSDisableInterrupts();
    for (Iterator it = ((List*)GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv())->GetBeginIter();
         it != ((List*)GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv())->GetEndIter();) {
        Iterator cur = it++;
        cur->dispose(keep.start, keep.end);
    }
    OSRestoreInterrupts(keep.outer);
}
#pragma pop

extern "C" void CloseDVDSoundArchive(void *archive) {
    /* DVD sound archive: close the embedded DVD file at +0x14C, clear the open flag at +0x188, then reset the archive's load state. */
    DVDClose((u8 *)archive + 0x14C);
    *(volatile u8 *)((u8 *)archive + 0x188) = 0;
    resetSoundArchiveState(archive);
}

extern f32 lbl_80560FE8;
extern f32 lbl_80560FEC;
extern f32 lbl_80560FF0;
extern f32 lbl_80560FF4;
extern u8 lbl_802F4B90[];
extern "C" void DVDClose(void*);
extern "C" f32 CalcVolumeRatio__Q46nw4hbm3snd6detail4UtilFf(f32);
extern "C" void resetChannelEnv(void* arg0) {
    /* Reset a sequence Channel's EnvGenerator (+8) to its default note envelope:
     * state=attack, initial volume, no decay/release (mute step), slowest attack
     * (factor table[127] = 0) and full sustain. */
    #define fMuteStep        lbl_80560FE8  /* 65535.0f: step that drops the envelope to silence in one update */
    #define fInitialVolume   lbl_80560FEC  /* -904.0f: reset volume for a freshly retriggered note */
    #define sAttackStepTable lbl_802F4B90  /* attack-factor table indexed 0..127; [127] = 0.0f */
    volatile u8* env = (volatile u8*)arg0;
    f32 initialVolume;
    f32 attackFactor;
    f32 muteStep;
    muteStep = fMuteStep;
    initialVolume = fInitialVolume;
    attackFactor = *(f32*)(sAttackStepTable + 0x1FC);
    *(volatile f32*)(env + 8) = muteStep;
    *(volatile f32*)(env + 0x10) = attackFactor;
    env[0x14] = 0x7F;
    *(volatile f32*)(env + 0xC) = muteStep;
    *(volatile f32*)(env + 4) = initialVolume;
    *(volatile s32*)env = 0;
    #undef fMuteStep
    #undef fInitialVolume
    #undef sAttackStepTable
}

extern "C" void initChannelEnv(void* arg0) {
    /* Reset a sequence Channel's EnvGenerator (+8) to its default note envelope:
     * state=attack, initial volume, no decay/release (mute step), slowest attack
     * (factor table[127] = 0) and full sustain. */
    #define fMuteStep        lbl_80560FE8  /* 65535.0f: step that drops the envelope to silence in one update */
    #define fInitialVolume   lbl_80560FEC  /* -904.0f: reset volume for a freshly retriggered note */
    #define sAttackStepTable lbl_802F4B90  /* attack-factor table indexed 0..127; [127] = 0.0f */
    volatile u8* env = (volatile u8*)arg0;
    f32 initialVolume;
    f32 attackFactor;
    f32 muteStep;
    muteStep = fMuteStep;
    initialVolume = fInitialVolume;
    attackFactor = *(f32*)(sAttackStepTable + 0x1FC);
    *(volatile f32*)(env + 8) = muteStep;
    *(volatile f32*)(env + 0x10) = attackFactor;
    env[0x14] = 0x7F;
    *(volatile f32*)(env + 0xC) = muteStep;
    *(volatile f32*)(env + 4) = initialVolume;
    *(volatile s32*)env = 0;
    #undef fMuteStep
    #undef fInitialVolume
    #undef sAttackStepTable
}

extern "C" void resetEnvGenerator(void* env) {
    /* Reset a sequence note's EnvGenerator (+8) to the attack state with the default retrigger volume. */
    f32 initialVolume = lbl_80560FEC;
    *(s32*)env = 0;
    *(f32*)((u8*)env + 4) = initialVolume;
}

extern "C" f32 envGeneratorGetVolume(void* env) {
    /* Get an envelope's volume ratio: a silent attack (state 0 with a zero
     * attack factor) maps to the zero-volume ratio, otherwise scale the
     * current envelope volume by 1/10 before converting to a ratio. */
    if (*(s32*)env == 0 && lbl_80560FF0 == *(f32*)((u8*)env + 0x10))
        return CalcVolumeRatio__Q46nw4hbm3snd6detail4UtilFf(lbl_80560FF0);
    return CalcVolumeRatio__Q46nw4hbm3snd6detail4UtilFf(*(f32*)((u8*)env + 4) / lbl_80560FF4);
}

extern const f32 lbl_80560FF8;
extern const s16 lbl_802F4A90[];
extern u8 lbl_80322B98[];
extern "C" void Update__Q46nw4hbm3snd6detail12EnvGeneratorFi(void *env, s32 steps) {
    /* Advance a note's envelope by `steps` ticks.  Attack (0) multiplies the
     * volume by attackFactor each tick until it reaches full, then falls through
     * to decay (1), which subtracts decayStep until the sustain level is hit;
     * release (3) subtracts releaseStep and sustain (2) holds. */
    s32 sustainIdx, remaining = steps, state = ((nw4hbm::snd::detail::EnvGenerator *)env)->state, valid;
    f32 volume, target;
    switch(state) {
    case 0:
        while(remaining > 0) {
            remaining--;
            volume = ((nw4hbm::snd::detail::EnvGenerator *)env)->volume * ((nw4hbm::snd::detail::EnvGenerator *)env)->attackFactor;
            ((nw4hbm::snd::detail::EnvGenerator *)env)->volume = volume;
            if(volume > -0.03125f) { ((nw4hbm::snd::detail::EnvGenerator *)env)->volume = 0.0f; ((nw4hbm::snd::detail::EnvGenerator *)env)->state = 1; }
        }
        if(((nw4hbm::snd::detail::EnvGenerator *)env)->state != 1) return;
    case 1:
        sustainIdx = (s32)((nw4hbm::snd::detail::EnvGenerator *)env)->sustain; valid=0;
        if(sustainIdx>=0 && sustainIdx<=0x7f) valid=1;
        if(valid==0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322B80,0x141,(const char *)lbl_80322B98,sustainIdx,0,0x7f);
        target=(f32)lbl_802F4A90[sustainIdx];
        volume=((nw4hbm::snd::detail::EnvGenerator *)env)->volume - (((nw4hbm::snd::detail::EnvGenerator *)env)->decayStep*(f32)remaining);
        ((nw4hbm::snd::detail::EnvGenerator *)env)->volume = volume;
        if(!(volume>target)) { ((nw4hbm::snd::detail::EnvGenerator *)env)->volume = target; ((nw4hbm::snd::detail::EnvGenerator *)env)->state = 2; return; }
        break;
    case 3:
        volume=((nw4hbm::snd::detail::EnvGenerator *)env)->volume - (((nw4hbm::snd::detail::EnvGenerator *)env)->releaseStep*(f32)steps);
        ((nw4hbm::snd::detail::EnvGenerator *)env)->volume = volume; break;
    case 2: return;
    }
}

extern u8 lbl_80322BD4[];
/* Set the envelope generator's attack time index (0-127), panicking if out of range. */
extern "C" void SetAttack__Q46nw4hbm3snd6detail12EnvGeneratorFi(void *env, int attack) {
    int valid = 0;
    if (attack >= 0 && attack <= 0x7F) {
        valid = 1;
    }
    if (valid == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322B80,
                                     0xF5,
                                     (const char *)lbl_80322BD4,
                                     attack, 0, 0x7F);
    }
    *(f32 *)((u8 *)env + 0x10) =
        *(f32 *)(lbl_802F4B90 + (attack << 2));
}

#pragma push
#pragma scheduling on
void nw4hbm::snd::detail::EnvGenerator::SetDecay(int decay)
{
  const char *const file = (const char *) lbl_80322B80;
  f32 value;
  int valid = 0;
  register f32 factor;
  if ((decay >= 0) && (decay <= 0x7F))
  {
    valid = 1;
  }
  if (valid == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0x105, file + 0x94, decay, 0, 0x7F);
  }
  valid = 0;
  if ((decay >= 0) && (decay <= 0x7F))
  {
    valid = 1;
  }
  if (valid == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0x132, file + 0xD0, decay, 0, 0x7F);
  }
  if (decay == 0x7F)
  {
    value = lbl_80560FE8;
  }
  else if (decay == 0x7E)
  {
    value = lbl_80561008;
  }
  else if (decay < 0x32)
  {
    factor = (f32) ((decay * 2) + 1);
    value = factor * lbl_8056100C;
    value = value / lbl_80561010;
  }
  else
  {
    value = (lbl_80561014 / ((f32) (0x7E - decay))) / lbl_80561010;
    value = (lbl_80561014 / ((f32) (0x7E - decay))) / lbl_80561010;
  }
  decayStep = value;
}

#pragma push
#pragma scheduling on
/* EnvGenerator::SetSustain: hold the envelope at this sustain level (0-0x7F);
 * anything else panics in snd_EnvGenerator.cpp:0x116 before being stored. */
extern "C" void SetSustain__Q46nw4hbm3snd6detail12EnvGeneratorFi(void *env, int sustain) {
    int valid = 0;
    if (sustain >= 0 && sustain <= 0x7F) {
        valid = 1;
    }
    if (valid == 0) {
        /* "sustain is out of bounds(%d)\n%d <= sustain <= %d not satisfied." */
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322B80, 0x116, (const char *)lbl_80322C90, sustain, 0, 0x7F);
    }
    ((nw4hbm::snd::detail::EnvGenerator *)env)->sustain = (u8)sustain;
}
#pragma pop

#pragma pop
/* EnvGenerator::SetRelease: turn a release index (0-0x7F, bigger releases
 * faster) into the volume step Update() subtracts from the envelope on every
 * step while it is releasing, and store it.  0x7F mutes at once and 0x7E is the
 * fastest stepped release; below 0x32 the step grows linearly with the index,
 * from there on as 1 / (0x7E - index).  An index outside 0-0x7F panics in
 * snd_EnvGenerator.cpp at 0x127 and 0x132 before anything is stored. */
void nw4hbm::snd::detail::EnvGenerator::SetRelease(int release)
{
  #define sSourceFile     lbl_80322B80  /* "snd_EnvGenerator.cpp" */
  #define sReleaseMsg     lbl_80322C50  /* "release is out of bounds(%d)\n%d <= release <= %d not satisfied." */
  #define fMuteStep       lbl_80560FE8  /* 65535.0f - index 0x7F */
  #define fTopStep        lbl_80561008  /* 24.0f - index 0x7E */
  #define fIndexScale     lbl_8056100C  /* 0.0078125 = 1/128 */
  #define fStepDivisor    lbl_80561010  /* 5.0f */
  #define fCurveNumerator lbl_80561014  /* 60.0f */
  enum {
      RELEASE_MAX_INDEX = 0x7F,    /* silence in one step */
      RELEASE_TOP_INDEX = 0x7E,    /* last index of the 1/x curve */
      RELEASE_LINEAR_LIMIT = 0x32  /* below this the step is linear in the index */
  };
  f32 value;
  int valid = 0;
  register f32 factor;
  if ((release >= 0) && (release <= RELEASE_MAX_INDEX))
  {
    valid = 1;
  }
  if (valid == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce((const char *) sSourceFile, 0x127, (const char *) sReleaseMsg, release, 0, RELEASE_MAX_INDEX);
  }
  valid = 0;
  if ((release >= 0) && (release <= RELEASE_MAX_INDEX))
  {
    valid = 1;
  }
  if (valid == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce((const char *) sSourceFile, 0x132, (const char *) sReleaseMsg, release, 0, RELEASE_MAX_INDEX);
  }
  if (release == RELEASE_MAX_INDEX)
  {
    value = fMuteStep;
  }
  else if (release == RELEASE_TOP_INDEX)
  {
    value = fTopStep;
  }
  else if (release < RELEASE_LINEAR_LIMIT)
  {
    factor = (f32) ((release * 2) + 1);
    value = factor * fIndexScale;
    value = value / fStepDivisor;
  }
  else
  {
    value = (fCurveNumerator / ((f32) (RELEASE_TOP_INDEX - release))) / fStepDivisor;
    value = (fCurveNumerator / ((f32) (RELEASE_TOP_INDEX - release))) / fStepDivisor;
  }
  releaseStep = value;
  #undef sSourceFile
  #undef sReleaseMsg
  #undef fMuteStep
  #undef fTopStep
  #undef fIndexScale
  #undef fStepDivisor
  #undef fCurveNumerator
}
/* Append a BasicSound to this ExternalSoundPlayer's sound list and bind its external player pointer. */
extern "C" void InsertSoundList__Q46nw4hbm3snd6detail19ExternalSoundPlayerFPQ46nw4hbm3snd6detail10BasicSound(void *player, void *sound) {
    void *endNode = (u8 *)player + LINK_LIST_SENTINEL_OFFSET;
    if (sound == NULL) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)sLinkListHeaderFile, LINK_LIST_PUSH_BACK_LINE,
                                     (const char *)sLinkListNullPtrMsg);
    }
    void *endIter = endNode;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(
        player, &endIter, (u8 *)sound + BASIC_SOUND_EXT_PLAYER_LINK_OFFSET);
    *(void **)((u8 *)sound + BASIC_SOUND_EXT_PLAYER_OFFSET) = player;
}

extern "C" void RemoveSoundList__Q46nw4hbm3snd6detail19ExternalSoundPlayerFPQ46nw4hbm3snd6detail10BasicSound(
    void* player, void* sound) {
    /* Remove a sound from an external sound player's sound list and clear its external-player link. */
    if (sound == NULL) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80322D24, 0x233,
                                     (const char*)lbl_80322D00);
    }

    Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(
        player, &((u8*)sound)[0xD0]);

    ((s32*)sound)[0x14 / 4] = 0;
}

extern const char lbl_80322CD0[];
extern const char lbl_80322CF4[];
extern const char lbl_80322D30[];
extern const char lbl_80322D54[];
extern void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...);
#pragma push
#pragma use_lmw_stmw off
extern "C" void *GetLowestPrioritySound__Q46nw4hbm3snd6detail19ExternalSoundPlayerFv(void *self)
{
  register unsigned char *node = *((unsigned char **) (((unsigned char *) self) + 4));
  register unsigned char *end = ((unsigned char *) self) + 4;
  int candidate;
  int priority = 0x80;
  void *result = 0;
  extern const char lbl_80322CD0[];
  extern const char lbl_80322CF4[];
  extern const char lbl_80322D30[];
  extern const char lbl_80322D54[];
  while (node != end)
  {
    if (node == 0)
    {
      Panic__Q26nw4hbm2dbFPCciPCce(lbl_80322D54, 0x23d, lbl_80322D30);
    }
    int value = (*((unsigned char *) (node - 0x5c))) + (*((int *) (node - 0x90)));
    if (value > 0x7f)
    {
      candidate = 0x7f;
    }
    else
    {
      candidate = (value < 0) ? 0 : value;
    }
    if (priority > candidate)
    {
      if (node == 0)
      {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80322D54, 0x23d, lbl_80322D30);
      }
      result = node - (0xd0 & 0xFFFFu);
      if (result == 0)
      {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80322CF4, 0x193, lbl_80322CD0);
      }
      priority = candidate;
    }
    node = *((unsigned char **) node);
  }

  return result;
}
#pragma pop
extern "C" void frameHeapInitLinkList(void *arg0) {
    /* Initialize a nw4r sound FrameHeap's intrusive link list: clear the head/tail
       slots at +0/+4 and make the sentinel node at +8 link to itself (empty list). */
    volatile s32 *links = (volatile s32 *)arg0;
    s32 *sentinel = (s32 *)((u8 *)arg0 + 8);
    links[2] = 0;
    links[3] = 0;
    links[0] = 0;
    links[1] = 0;
    links[2] = (s32)sentinel;
    links[3] = (s32)sentinel;
}

static inline void *FrameHeapDestroy_GetBack(FrameHeapDestroyView *state, FrameHeapDestroyListView *head) {
    if (state->count == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_8032301C, 0x1FB, (const char *)lbl_80322FF8);
    }
    return head->tail;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void *__dt__Q46nw4hbm3snd6detail9FrameHeapFv(void *self, s32 flag) {
    /* FrameHeap destructor: call every registered destroy callback, drop the
     * destroy-list entries, free and destroy the frame heap, then destroy the
     * base LinkListImpl and free the object when flag is positive. */
    if (self != 0) {
        FrameHeapDestroyView *state = (FrameHeapDestroyView *)self;
        void *heap = state->heap;
        if (heap == 0) goto done;
        if (heap == 0) goto done;
        if (state->count != 0) {
            struct { FrameHeapDestroyListView *p; } headBox;
            FrameHeapDestroyListView *&listHead = headBox.p;
            listHead = &state->list;
            goto loop_test;
loop_body:
            {
                void *list = FrameHeapDestroy_GetBack(state, listHead);
                if (list == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322FBC, 0x23D, (const char *)lbl_80322F98);
                if (list == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322FEC, 0x193, (const char *)lbl_80322FC8);
                if (list != 0) {
                    struct { void *p; } nodeBox;
                    void *&destroyNode = nodeBox.p;
                    struct { void *p; } listBox;
                    void *&destroyList = listBox.p;
                    destroyList = list;
                    destroyNode = (u8 *)destroyList + 0xC;
                    while (destroyNode != *(void **)((u8 *)destroyList + 12)) {
                        void (*callback)(void *, void *, void *);
                        destroyNode = *(void **)((u8 *)destroyNode + 4);
                        if (destroyNode == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322F5C, 0x23D, (const char *)lbl_80322F38);
                        if (destroyNode != 0) {
                            callback = *(void (**)(void *, void *, void *))((u8 *)destroyNode + 0xC);
                            if (callback != 0) callback((u8 *)destroyNode + 0x20, *(void **)((u8 *)destroyNode + 8), *(void **)((u8 *)destroyNode + 0x10));
                        }
                    }
                    if ((u8 *)destroyList + 8 != 0) __dt__Q46nw4hbm2ut6detail12LinkListImplFv((u8 *)destroyList + 8, 0);
                }
                if (list == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322F8C, 0x233, (const char *)lbl_80322F68);
                Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(&state->count, list);
            }
loop_test:
            if (state->count != 0) goto loop_body;
        }
        MEMFreeToFrmHeap(state->heap, 3);
        MEMDestroyFrmHeap(state->heap);
        state->heap = 0;
done:
        if ((u8 *)self + 4 != 0) __dt__Q46nw4hbm2ut6detail12LinkListImplFv((u8 *)self + 4, 0);
        if (flag > 0) fn_80128668(self);
    }
    return self;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
bool nw4hbm::snd::detail::FrameHeap::Create(void *buffer, unsigned long size) {
    FrameHeapDestroyView *state = (FrameHeapDestroyView *)this;
    struct { FrameHeapDestroyListView *p; } headBox;
    FrameHeapDestroyListView *&head = headBox.p;
    if (buffer == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)sndAssertFileStrings, 0x4B, (const char *)lbl_80322D74);
    }
    if (state->heap != 0) {
        if (state->heap != 0) {
            if (state->count == 0) goto free_heap;
            head = &state->list;
            goto loop_test;
        loop_body:
            {
                struct { void *p; } listBox;
                if (state->count == 0) {
                    Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_8032301C, 0x1FB, (const char *)lbl_80322FF8);
                }
                void *&list = listBox.p;
                list = head->tail;
                if (list == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322FBC, 0x23D, (const char *)lbl_80322F98);
                if (list == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322FEC, 0x193, (const char *)lbl_80322FC8);
                if (list != 0) {
                    struct { void *p; } nodeBox;
                    void *&node = nodeBox.p;
                    node = (u8 *)list + 0xC;
                    while (node != *(void **)((u8 *)list + 12)) {
                        void (*callback)(void *, void *, void *);
                        node = *(void **)((u8 *)node + 4);
                        if (node == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322F5C, 0x23D, (const char *)lbl_80322F38);
                        if (node != 0) {
                            callback = *(void (**)(void *, void *, void *))((u8 *)node + 0xC);
                            if (callback != 0) callback((u8 *)node + 0x20, *(void **)((u8 *)node + 8), *(void **)((u8 *)node + 0x10));
                        }
                    }
                    if ((u8 *)list + 8 != 0) __dt__Q46nw4hbm2ut6detail12LinkListImplFv((u8 *)list + 8, 0);
                }
                if (list == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322F8C, 0x233, (const char *)lbl_80322F68);
                Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(&state->count, list);
            }
        loop_test:
            if (state->count != 0) goto loop_body;
        free_heap:
            MEMFreeToFrmHeap(state->heap, 3);
            MEMDestroyFrmHeap(state->heap);
            state->heap = 0;
        }
    }
    {
        u32 start = ((u32)buffer + 3) & ~3UL;
        u32 end = (u32)buffer + size;
        if (start > end) return false;
        state->heap = MEMCreateFrmHeapEx((void *)start, end - start, 0);
        if (state->heap == 0) return false;
    }
    int ok;
    void *node = MEMAllocFromFrmHeapEx(state->heap, 0x14, 4);
    if (node == 0) {
        ok = 0;
    } else {
        if (node != 0) {
            void *t = (u8 *)node + 0xC;
            *(u32 *)node = 0;
            *((u32 *)node + 1) = 0;
            *((void **)node + 3) = 0;
            *((void **)node + 4) = 0;
            *((u32 *)node + 2) = 0;
            *((void **)node + 3) = t;
            *((void **)node + 4) = t;
        }
        head = &state->list;
        if (node == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322F8C, 0x233, (const char *)lbl_80322F68);
        }
        void *sp8 = head;
        Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode((u8 *)state + 4, &sp8, node);
        ok = 1;
    }
    if (ok == 0) return false;
    return true;
}
#pragma pop

extern "C" void MEMFreeToFrmHeap(void *, u32);
extern "C" void MEMDestroyFrmHeap(void *);
extern "C" void *MEMAllocFromFrmHeapEx(void *, u32, s32);
struct AssertFile { char name[1]; };
struct CallbackList { u32 unk[3]; void *head; };
#pragma push
#pragma small_data off
extern u8 sndAssertFileStrings[];
#pragma pop
extern u8 lbl_80322F38[], lbl_80322F5C[], lbl_80322F68[], lbl_80322F8C[];
extern u8 lbl_80322F98[], lbl_80322FBC[], lbl_80322FC8[], lbl_80322FEC[];
extern u8 lbl_80322FF8[], lbl_8032301C[];
#pragma push
#pragma use_lmw_stmw off
void nw4hbm::snd::detail::FrameHeap::Destroy() {
    FrameHeapDestroyView *state = (FrameHeapDestroyView *)this;
    struct { FrameHeapDestroyListView *p; } headBox;
    FrameHeapDestroyListView *&head = headBox.p;
    if (state->heap == 0) return;
    if (state->count == 0) goto free_heap;
    head = &state->list;
    goto loop_test;
loop_body:
    if (state->count == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_8032301C, 0x1FB, (const char *)lbl_80322FF8);
    }
    {
        struct { void *p; } listBox;
        void *&list = listBox.p;
        list = head->tail;
        if (list == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322FBC, 0x23D, (const char *)lbl_80322F98);
        if (list == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322FEC, 0x193, (const char *)lbl_80322FC8);
        if (list != 0) {
            struct { void *p; } nodeBox;
            void *&node = nodeBox.p;
            node = (u8 *)list + 0xC;
            while (node != *(void **)((u8 *)list + 12)) {
                void (*callback)(void *, void *, void *);
                node = *(void **)((u8 *)node + 4);
                if (node == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322F5C, 0x23D, (const char *)lbl_80322F38);
                if (node != 0) {
                    callback = *(void (**)(void *, void *, void *))((u8 *)node + 0xC);
                    if (callback != 0) callback((u8 *)node + 0x20, *(void **)((u8 *)node + 8), *(void **)((u8 *)node + 0x10));
                }
            }
            if ((u8 *)list + 8 != 0) __dt__Q46nw4hbm2ut6detail12LinkListImplFv((u8 *)list + 8, 0);
        }
        if (list == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322F8C, 0x233, (const char *)lbl_80322F68);
        Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(&state->count, list);
    }
loop_test:
    if (state->count != 0) goto loop_body;
free_heap:
    MEMFreeToFrmHeap(state->heap, 3);
    MEMDestroyFrmHeap(state->heap);
    state->heap = 0;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800EC1A4(void *arg0) {
    struct AssertFileStrings {
        char file[0x44];
        char funcClear[0x24];
        char funcAlloc[0x40];
    };
    register const struct AssertFileStrings *file = (const struct AssertFileStrings *)sndAssertFileStrings;
    FrameHeapDestroyView *state = (FrameHeapDestroyView *)arg0;
    if (state->heap == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(&file->file[0], 0x87, &file->funcClear[0]);
    }
    struct { FrameHeapDestroyListView *p; } headBox;
    FrameHeapDestroyListView *&head = headBox.p;
    if (state->count == 0) goto skip_loop;
    head = &state->list;
    goto loop_test;
loop_body:
    if (state->count == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_8032301C, 0x1FB, (const char *)lbl_80322FF8);
    }
    {
        struct { void *p; } listBox;
        void *&list = listBox.p;
        list = head->tail;
        if (list == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322FBC, 0x23D, (const char *)lbl_80322F98);
        if (list == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322FEC, 0x193, (const char *)lbl_80322FC8);
        if (list != 0) {
            struct { void *p; } nodeBox;
            void *&node = nodeBox.p;
            node = (u8 *)list + 0xC;
            while (node != *(void **)((u8 *)list + 12)) {
                void (*callback)(void *, void *, void *);
                node = *(void **)((u8 *)node + 4);
                if (node == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322F5C, 0x23D, (const char *)lbl_80322F38);
                if (node != 0) {
                    callback = *(void (**)(void *, void *, void *))((u8 *)node + 0xC);
                    if (callback != 0) callback((u8 *)node + 0x20, *(void **)((u8 *)node + 8), *(void **)((u8 *)node + 0x10));
                }
            }
            if ((u8 *)list + 8 != 0) __dt__Q46nw4hbm2ut6detail12LinkListImplFv((u8 *)list + 8, 0);
        }
        if (list == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322F8C, 0x233, (const char *)lbl_80322F68);
        Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(&state->count, list);
    }
loop_test:
    if (state->count != 0) goto loop_body;
skip_loop:
    MEMFreeToFrmHeap(state->heap, 3);
    int var_r0;
    void *temp_r3_2 = MEMAllocFromFrmHeapEx(state->heap, 0x14, 4);
    if (temp_r3_2 == 0) {
        var_r0 = 0;
    } else {
        if (temp_r3_2 != 0) {
            void *temp_r4 = (u8 *)temp_r3_2 + 0xC;
            *(u32 *)temp_r3_2 = 0;
            *((u32 *)temp_r3_2 + 1) = 0;
            *((void **)temp_r3_2 + 3) = 0;
            *((void **)temp_r3_2 + 4) = 0;
            *((u32 *)temp_r3_2 + 2) = 0;
            *((void **)temp_r3_2 + 3) = temp_r4;
            *((void **)temp_r3_2 + 4) = temp_r4;
        }
        head = &state->list;
        if (temp_r3_2 == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322F8C, 0x233, (const char *)lbl_80322F68);
        }
        void *sp8 = head;
        Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(&state->count, &sp8, temp_r3_2);
        var_r0 = 1;
    }
    if (var_r0 == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(&file->file[0], 0x91, &file->funcAlloc[0]);
    }
}
#pragma pop

#pragma pop

#pragma push
#pragma small_data off
extern u8 sndAssertFileStrings[], sndHeapPanicMsg[], lbl_8032301C[], lbl_80322FF8[], lbl_80322FBC[], lbl_80322F98[], lbl_80322FEC[], lbl_80322FC8[], lbl_8032304C[], lbl_80323028[];
#pragma pop
extern "C" void *MEMAllocFromFrmHeapEx(void *, u32, s32);
extern "C" u32 MEMGetAllocatableSizeForFrmHeapEx(void *, s32);
#pragma push
#pragma use_lmw_stmw off
void *nw4hbm::snd::detail::FrameHeap::Alloc(unsigned long size, void (*callback)(void *, unsigned long, void *), void *user) {
    register void *cb = callback;
    register u32 block;
    register void *list;
    register void *link;
    register const char *file = (const char *)sndAssertFileStrings;
    if (*(void **)this == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(file, 0xA2, file + 0x44);
    block = (u32)MEMAllocFromFrmHeapEx(*(void **)this, ((size + 0x1f) & ~31UL) + 0x20, 0x20);
    if (block == 0)
        return 0;
    if (block != 0) {
        *(u32 *)block = 0;
        *((u32 *)block + 1) = 0;
        *((u32 *)block + 2) = size;
        *((u32 *)block + 3) = (u32)cb;
        *((u32 *)block + 4) = (u32)user;
    }
    if (*(void **)((u8 *)this + 4) == 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_8032301C, 0x1fb, (const char *)lbl_80322FF8);
    list = *(void **)((u8 *)this + 0xC);
    if (list == 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322FBC, 0x23d, (const char *)lbl_80322F98);
    if (list == 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80322FEC, 0x193, (const char *)lbl_80322FC8);
    link = (u8 *)list + 0xC;
    if (block == 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_8032304C, 0x233, (const char *)lbl_80323028);
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode((u8 *)list + 8, &link, (void *)block);
    if ((((u32)block + 0x20) & 0x1f) != 0)
        Panic__Q26nw4hbm2dbFPCciPCce(file, 0xae, file + 0x94);
    return (void *)(block + 0x20);
}
#pragma pop
extern "C" u32 getFrameHeapFreeSize(void *__restrict soundHeapRef) {
    void **frameHeap = (void **)soundHeapRef;
    u32 allocSize;
    /* Return the largest 32-byte-aligned block the sound archive's frame heap can
     * still allocate (0 if under 0x20 bytes remain); panic on a null heap handle. */
    if (*frameHeap == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)sndAssertFileStrings, 0x127, (const char *)sndHeapPanicMsg);
    }
    allocSize = MEMGetAllocatableSizeForFrmHeapEx(*frameHeap, 0x20);
    if (allocSize < 0x20) {
        return 0;
    }
    return (allocSize - 0x20) & ~31;
}

extern "C" u32 CreateImpl__Q46nw4hbm3snd6detail8PoolImplFPvUlUl(void *headArg, void *buffer, u32 size, u32 blockSize)
{
  extern u8 lbl_80323058[];
  extern u8 lbl_80323070[];
  void **head = (void **) headArg;
  u32 start;
  u32 stride;
  u32 i;
  u32 irq;
  u32 previous;
  u32 addr = (u32) buffer;
  if (buffer == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce((const char *) lbl_80323058, 0x26, (const char *) lbl_80323070);
  }
  irq = OSDisableInterrupts();
  start = (addr + 3) & (~3);
  i = 0;
  stride = (0, (blockSize + 3) & (~3));
  blockSize = (size - (start - addr)) / stride;
  {
    u32 node = start;
    previous = (u32) (*head);
    for (; i < blockSize; i++)
    {
      *((u32 *) node) = previous;
      *head = (void *) node;
      previous = node;
      node += stride;
    }

  }
  OSRestoreInterrupts(irq);
  return blockSize;
}
#pragma opt_common_subs reset
void nw4hbm::snd::detail::PoolImpl::DestroyImpl(void* buffer, unsigned long size) {
    /* Remove any free-list nodes whose addresses fall within [buffer, buffer + size). */
    if (buffer == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char*)::lbl_80323058, 0x44,
                                     (const char*)::lbl_80323070);
    }
    u32 savedInterruptLevel = OSDisableInterrupts();
    void** link = (void**)this;
    void* node = *link;
    while (node != 0) {
        if ((u32)buffer <= (u32)node &&
            (u32)node < (u32)buffer + (u32)size) {
            *link = *(void**)node;
        } else {
            link = (void**)node;
        }
        node = *(void**)node;
    }
    OSRestoreInterrupts(savedInterruptLevel);
}

void *nw4r::snd::detail::PoolImpl::AllocImpl() {
    /* Pop one block from the free list (interrupt-safe) and return it, or 0 if empty. */
    void **freeList = (void **)this;
    void *block;
    u32 savedIrq = OSDisableInterrupts();
    block = *freeList;
    if (block == 0) {
        OSRestoreInterrupts(savedIrq);
        return 0;
    }
    *freeList = *(void **)block;
    OSRestoreInterrupts(savedIrq);
    return block;
}

/* Push a node onto the head of a singly linked intrusive list, with interrupts disabled. */
/* Push a node onto the head of a singly linked intrusive list, with interrupts disabled. */ extern "C" void pushNodeOntoListAtomic(void **head, void *node) {
    u32 interruptLevel = OSDisableInterrupts();
    *(void **)node = *head;
    *head = node;
    OSRestoreInterrupts(interruptLevel);
}

#pragma dont_inline on
#pragma push
#pragma small_data on
/* Initialize a sound note/parameter block: two floats at +0/+4 (0.0 and 6.25), a cleared counter at +8 and the ready flag at +0xC. */ extern "C" void initSoundParamBlock(void *paramBlock) {
    /* Init a SeqTrack parameter block: two floats at +0/+4, a cleared counter at +8 and the ready flag at +0xC. */
    f32 second;
    f32 first;
    first = lbl_80561018;
    second = lbl_8056101C;
    *(f32 *)paramBlock = first;
    *(u8 *)((u8 *)paramBlock + 0xC) = 1;
    *(f32 *)((u8 *)paramBlock + 4) = second;
    *(s32 *)((u8 *)paramBlock + 8) = 0;
}
#pragma pop
#pragma dont_inline reset

/* Reset a sound LFO's delay counter (+0x10) and phase (+0x14, 0.0f) to zero; called from Channel::Start. */ extern "C" void resetSoundLfo(void* lfo) {
    /* Reset a sound LFO's delay counter and phase to zero (called from Channel::Start). */
    f32 initialPhase = lbl_80561018;
    *(s32*)((u8*)lfo + 0x10) = 0;
    *(f32*)((u8*)lfo + 0x14) = initialPhase;
}

extern "C" void Update__Q44nw4r3snd6detail3LfoFi(void* lfo, s32 msec) {
    f32 newPhase; s32 remainingMsec; u32 nextDelayCount; u32 delayCount; u32 delayThreshold;
    /* Advance the LFO delay counter, then advance and wrap the phase by the
     * remaining milliseconds at the configured rate (per 1000 ms). */
    remainingMsec = msec; delayThreshold = *(u32*)((u8*)lfo + 8); delayCount = *(u32*)((u8*)lfo + 0x10);
    if (delayCount < delayThreshold) {
        nextDelayCount = delayCount + remainingMsec;
        if (nextDelayCount <= delayThreshold) { *(u32*)((u8*)lfo + 0x10) = nextDelayCount; return; }
        *(u32*)((u8*)lfo + 0x10) = delayThreshold; remainingMsec -= delayThreshold - delayCount;
    }
    newPhase = *(f32*)((u8*)lfo + 0x14) + ((*(f32*)((u8*)lfo + 4) * (f32)remainingMsec) / lbl_80561020);
    *(f32*)((u8*)lfo + 0x14) = newPhase;
    *(f32*)((u8*)lfo + 0x14) = (f32)(newPhase - (f32)(s32)newPhase);
}

extern const s8 lbl_802F4D90[];
extern const char lbl_803230A0[], lbl_803230AC[];
extern const f32 lbl_80561030, lbl_80561034, lbl_80561038;
extern void Panic__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *, ...);
extern "C" f32 GetValue__Q46nw4hbm3snd6detail3LfoCFv(void *__restrict lfo) {
    /* Sample the sound LFO: if the current level is zero or the delay counter is
     * still counting, yield 0; otherwise turn the fractional phase into a 0-127
     * quarter-wave index, fold it through the 32-entry sine table (mirroring the
     * sign in the upper half-waves) and scale by the current level. */
    f32 zero = 0.0f;
    f32 currentLevel = *(f32 *)lfo;
    s32 tableIndex;
    s32 valid;
    s8 tableValue;
    f32 angle;
    f32 value;
    u8 level;

    if (zero == currentLevel) return zero;
    if (*(u32 *)((u8 *)lfo + 0x10) < *(u32 *)((u8 *)lfo + 8)) return zero;

    valid = 0;
    angle = lbl_80561030 * (lbl_80561034 * *(f32 *)((u8 *)lfo + 0x14));
    tableIndex = (s32)angle;
    if (tableIndex >= 0 && tableIndex < 0x80) valid = 1;
    if (valid == 0) Panic__Q26nw4hbm2dbFPCciPCce(lbl_803230A0, 0x7b, lbl_803230AC, tableIndex, 0, 0x80);

    if (tableIndex < 0x20) tableValue = lbl_802F4D90[tableIndex];
    else if (tableIndex < 0x40) {
        s32 off = (s32)((u32)tableIndex - 0x20u);
        tableValue = lbl_802F4D90[(s32)(0x20u - (u32)off)];
    } else if (tableIndex < 0x60) tableValue = -lbl_802F4D90[(u32)tableIndex - 0x40u];
    else {
        register s32 off = tableIndex - 0x60;
        tableValue = -lbl_802F4D90[0x20 - off];
    }

    value = (f32)tableValue / lbl_80561038;
    level = *(u8 *)((u8 *)lfo + 0xC);
    currentLevel = *(f32 *)lfo;
    value *= currentLevel;
    value *= (f32)level;
    return value;
}

/* Construct a MemorySoundArchive: run base init, clear the +0x108 field, install its vtable, and init the embedded object at +0x10C. */ extern "C" void *memorySoundArchiveCtor(void *self) {
    /* Initialize this sound-archive object: run base init, clear +0x108,
     * install vtable lbl_80323238, and init the embedded object at +0x10C. */
    extern void memorySoundArchiveBaseCtor(void *);
    extern void soundPlayerCtor(void *, void *);
    extern u8 lbl_80323238[];

    memorySoundArchiveBaseCtor(self);
    *(s32 *)((u8 *)self + 0x108) = 0;
    *(u8 **)self = lbl_80323238;
    soundPlayerCtor((u8 *)self + 0x10C, lbl_80323238);
    return self;
}

extern "C" void *deleteMemorySoundArchiveElement(void *, unsigned int);
extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_800ECB38(void *self, int shouldDelete) {
    /* nw4hbm::snd::MemorySoundArchive destructor variant: run base teardown, then
     * free the object when requested (shouldDelete > 0). */
    if (self != 0) {
        deleteMemorySoundArchiveElement(self, 0);
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}

#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
#pragma opt_common_subs off
/* MemorySoundArchive::Setup: bind the in-memory archive image (asserting it is non-null and 4-byte aligned), initialise the embedded SoundArchiveFileReader at +0x10C and point it at the image's INFO and string chunks, then cache the image pointer at +0x108. Returns 1. */ extern "C" s32 Setup__Q36nw4hbm3snd18MemorySoundArchiveFPCv(void *self, s32 soundArchiveData) {
    extern void Init__Q46nw4hbm3snd6detail22SoundArchiveFileReaderFPCv(void *, const void *);
    extern void detail_SetPlayableSoundLimit__Q36nw4hbm3snd11SoundPlayerFi_800F2750(void *, s32);
    extern void SetInfoChunk__Q46nw4hbm3snd6detail22SoundArchiveFileReaderFPCvUl(void *, const void *, u32);
    extern void SetStringChunk__Q46nw4hbm3snd6detail22SoundArchiveFileReaderFPCvUl(void *, const void *, u32);
    if (soundArchiveData == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce("snd_MemorySoundArchive.cpp", 0x43, "NW4HBM:Pointer must not be NULL (soundArchiveData)");
    }
    if (((u32)soundArchiveData & 3) != 0) {
        Panic__Q26nw4hbm2dbFPCciPCce("snd_MemorySoundArchive.cpp", 0x44, "NW4HBM:Alignment Error(0x%x)\nsoundArchiveData must be aligned to 4 bytes boundary.", soundArchiveData);
    }
    Init__Q46nw4hbm3snd6detail22SoundArchiveFileReaderFPCv((u8 *)self + 0x10C, (const void *)soundArchiveData);
    detail_SetPlayableSoundLimit__Q36nw4hbm3snd11SoundPlayerFi_800F2750(self, (s32)((u8 *)self + 0x10C));
    SetInfoChunk__Q46nw4hbm3snd6detail22SoundArchiveFileReaderFPCvUl((u8 *)self + 0x10C, (const void *)(*(u32 *)((u8 *)self + 0x124) + (u32)soundArchiveData), *(u32 *)((u8 *)self + 0x128));
    SetStringChunk__Q46nw4hbm3snd6detail22SoundArchiveFileReaderFPCvUl((u8 *)self + 0x10C, (const void *)(*(u32 *)((u8 *)self + 0x11C) + (u32)soundArchiveData), *(u32 *)((u8 *)self + 0x120));
    *(s32 *)((u8 *)self + 0x108) = soundArchiveData;
    return 1;
}
#pragma pop
extern "C" void resetSoundArchiveState(void *);
/* Reset a sound player: clear its loaded-archive base pointer at +0x108, then reset the archive state (r3 still carries the player). */ extern "C" void ResetSoundPlayer(void *soundPlayer) {
    /* Detach the loaded sound archive (clear its base pointer at +0x108) and reset player state. */
    *(s32 *)((u8 *)soundPlayer + 0x108) = 0;
    ((void (*)(void))resetSoundArchiveState)();
}

/* Resolve the absolute file address for a sound archive item id, or 0 if unavailable. */
s32 nw4hbm::snd::MemorySoundArchive::detail_GetFileAddress(u32 soundId) const {
    struct { s32 v[13]; } fileInfo;
    if (!soundArchiveReadFilePos((void *)this, soundId, 0, &fileInfo.v[0])) return 0;
    if (!soundArchiveReadGroupInfo((void *)this, fileInfo.v[0], &fileInfo.v[8])) return 0;
    if (!soundArchiveReadGroupItemInfo((void *)this, fileInfo.v[0], fileInfo.v[1], &fileInfo.v[2])) return 0;
    if (fileInfo.v[9] != 0) return 0;
    return (fileInfo.v[3] + *(u32 *)((u8 *)this + 0x108)) + fileInfo.v[10];
}

extern u8 lbl_803231D8[]; /* nw4r::snd::MemorySoundArchive::MemoryFileStream vtable */
#define sMemoryFileStreamVtable lbl_803231D8
extern "C" s32 soundArchiveReadFilePos(void *, u32, s32, s32 *);
extern "C" s32 soundArchiveReadGroupInfo(void *, s32, void *);
extern "C" s32 soundArchiveReadGroupItemInfo(void *, s32, s32, void *);
extern "C" s32 detail_GetWaveDataFileAddress__Q36nw4hbm3snd18MemorySoundArchiveCFUl_800ECD14(void *archive, u32 id) {
    /* Resolves the absolute wave data file address for a sound archive item id.
       Returns 0 if lookup fails or the group/item is unavailable. */
    struct { s32 v[13]; } info;

    if (!soundArchiveReadFilePos(archive, id, 0, &info.v[0])) return 0;
    if (!soundArchiveReadGroupInfo(archive, info.v[0], &info.v[8])) return 0;
    if (!soundArchiveReadGroupItemInfo(archive, info.v[0], info.v[1], &info.v[2])) return 0;
    if (info.v[9] != 0) return 0;
    return (info.v[5] + *(u32 *)((u8 *)archive + 0x108)) + info.v[12];
}

extern "C" void *OpenStream__Q34nw4r3snd18MemorySoundArchiveCFPviUlUl(void *archive, void *stream, u32 bufferSize, s32 fileOffset, u32 fileLength) {
    /* Initialize a caller-supplied memory-backed sound stream: install the MemoryFileStream vtable
     * and point it at the archive data beginning at fileOffset, or fail on an unloaded/too-small buffer. */
    u32 dataBase = *(u32 *)((u8 *)archive + 0x108);
    if (dataBase == 0) return 0;
    if (bufferSize < 0x20) return 0;
    u32 streamAddr = (u32)stream;
    if (streamAddr == 0) return (void *)streamAddr;
    *(u8 *)((u8 *)stream + 4) = 0;
    *(u32 *)((u8 *)stream + 0xC) = 0;
    *(u32 *)((u8 *)stream + 0x10) = 0;
    *(u8 **)stream = sMemoryFileStreamVtable;
    *(u32 *)((u8 *)stream + 0x14) = fileOffset + dataBase;
    *(u32 *)((u8 *)stream + 0x18) = fileLength;
    *(u32 *)((u8 *)stream + 0x1C) = 0;
    return (void *)streamAddr;
}

extern u8 sSndMemorySoundArchiveCpp[];
extern u8 sCannotOpenExtStreamMsg[];
extern "C" void Warning__Q26nw4hbm2dbFPCciPCce(const char* file, int line, const char* fmt, ...);
/* nw4hbm::snd::MemorySoundArchive::OpenExtStream: a memory-backed archive has
   no external stream, so report the warning (line 0xBD of snd_MemorySoundArchive.cpp) and return null. */
extern "C" s32 memorySoundArchiveOpenExtStream(void) {
    Warning__Q26nw4hbm2dbFPCciPCce((const char*)sSndMemorySoundArchiveCpp, 0xBD, (const char*)sCannotOpenExtStreamMsg);
    return 0;
}

/* Minimum sound stream buffer size (32 bytes) used by nw4hbm::snd::MemorySoundArchive::OpenStream. */
extern "C" s32 getSoundStreamMinBufferSize(void) {
    return 0x20;
}

/* CodeWarrior deleting-destructor helper: free the object with MemFree when
 * deleting (flag > 0), then return the object pointer. */
/* CodeWarrior deleting-destructor helper: when deleting (deleteFlag > 0) free the object through the C++ deallocator, then return the object pointer. */ extern "C" s32 deleteObjectIfDeleting13(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668_noarg();
    }
    return object;
}

/* CodeWarrior deleting-destructor helper: free the object through the heap free when deleting, then return it. */ extern "C" s32 deleteObjectIfDeleting9(void *self, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (self != NULL && deleteFlag > 0) {
        fn_80128668_noarg();
    }
    return (s32)self;
}

/* Reset a nw4r::snd MemoryFileStream by clearing its data pointer (+0x14),
 * buffer size (+0x18) and current offset (+0x1C). */
/* Resets a MemoryFileStream: clears its data pointer, buffer size and current offset. */ extern "C" void resetMemoryFileStream(void *pStream) {
    *(s32 *)((u8 *)pStream + 0x14) = 0;
    *(s32 *)((u8 *)pStream + 0x18) = 0;
    *(s32 *)((u8 *)pStream + 0x1C) = 0;
}

extern "C" u32 Read__Q44nw4r3snd18MemorySoundArchive16MemoryFileStreamFPvUl(void *stream, void *dst, u32 size) {
    /* Read up to `size` bytes from this memory-backed sound archive stream
     * into `dst`, clamped to the remaining bytes. Returns bytes copied. */
    u32 pos = *(u32 *)((u8 *)stream + 0x1C);
    u32 remaining = *(u32 *)((u8 *)stream + 0x18) - pos;
    u32 count = size;
    if (size > remaining)
        count = remaining;
    memcpy(dst, (void *)(pos + *(u32 *)((u8 *)stream + 0x14)), count);
    return count;
}

extern u8 lbl_803231C0[];
/* Adjust the stream/file offset (+0x1C) from a base (+0x18) by origin: 0=set, 1=add, 2=end-relative. */
/* MemoryFileStream::Seek: origin 0 sets the offset (+0x1C), 1 adds to it, 2 sets it end-relative from the base (+0x18); any other origin panics with "Unsupported Seek origin". */ extern "C" void memoryFileStreamSeek(void *stream, s32 offset, s32 origin) {
    switch (origin) {
    case 0:
        *(s32 *)((u8 *)stream + 0x1C) = offset;
        break;
    case 1:
        *(s32 *)((u8 *)stream + 0x1C) += offset;
        break;
    case 2:
        *(s32 *)((u8 *)stream + 0x1C) =
            *(s32 *)((u8 *)stream + 0x18) - offset;
        break;
    default:
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)sSndMemorySoundArchiveCpp, 0xEC,
                                     (const char *)lbl_803231C0);
    }
}

// Trivial predicate stub in the nw4r::snd memory sound archive interface group; always reports true (1).
/* nw4r::snd MemoryFileStream vtable slot 0x3C state predicate; memory-backed streams always report true. */ extern "C" u32 archiveStreamStatePredicate(void) { return 1; }

/* Slot 0x38 of the nw4r::snd::MemorySoundArchive::MemoryFileStream vtable
 * (lbl_803231D8, installed by OpenStream): one of the archive-stream state
 * predicates the loaders poll alongside IsOpen (0x2C) and IsReady (0x50);
 * a stream backed by memory is always in this state, so it reports true. */
/* nw4r::snd MemoryFileStream vtable slot 0x38 state predicate; memory-backed streams always report true. */ extern "C" u32 archiveStreamStatePredicate38(void) { return 1; }

/* nw4r::snd MemoryFileStream vtable slot 0x34 state predicate; memory-backed streams always report true. */
extern "C" u32 archiveStreamStatePredicate34(void) { return 1; }

/* Returns the address of the nw4hbm registered-object chain node lbl_8055DEA0 so callers can unlink this object from the chain. */ extern "C" u32* getObjectChainNodeAddress(void) {
    /* nw4r::snd memory archive: return a pointer to the global object-chain sentinel node. */
    return &lbl_8055DEA0;
}

/* nw4hbm::snd::MemorySoundArchive::MemoryFileStream::GetSize (vtable slot
 * +0x40): return the size of the memory block the stream reads from (offset 0x18). */
extern "C" s32 memoryFileStreamGetSize(void *stream) {
    return ((s32 *)stream)[0x18 / 4];
}

extern u32 lbl_8055DEA0;
/* Returns the MemoryFileStream read position (+0x1C); buffer size lives at +0x18. */
extern "C" s32 getStreamReadPos(void *stream) {
    return ((s32 *)stream)[0x1C / 4];
}

/* nw4r::snd MemoryFileStream vtable slot 0x30 state predicate; always reports false. */ extern "C" s32 archiveStreamStatePredicate30(void) {
    // Trivial predicate stub in the nw4r::snd memory sound archive interface group; always reports false (0).
    return 0;
}

/* MemoryFileStream::IsOpen -- slot 0x2C of the
 * nw4r::snd::MemorySoundArchive::MemoryFileStream vtable (lbl_803231D8,
 * installed by OpenStream). The archive loaders poll IsOpen (here) together
 * with IsReady (slot 0x50, memoryFileStreamIsReady) before reading a stream; a stream
 * backed by memory is open as soon as OpenStream has filled it in, so this
 * always reports true. */
/* nw4r::snd MemoryFileStream IsOpen (vtable slot 0x2C); memory-backed streams are always open. */ extern "C" u32 memoryFileStreamIsOpen(void) { return 1; }

// Trivial predicate stub in the nw4r::snd interface group; always reports false (0).
/* nw4r::snd MemoryFileStream vtable slot 0x30 state predicate; always reports false. */ extern "C" s32 archiveStreamStatePredicate28(void) { return 0; }

// Trivial predicate stub in the nw4r::snd interface group; always reports true (1).
/* nw4r::snd MemoryFileStream vtable slot 0x54 state predicate; always reports true. */ extern "C" u32 archiveStreamStatePredicate54(void) { return 1; }

/* MemoryFileStream::IsReady -- slot 0x50 of the nw4r::snd::MemorySoundArchive::
 * MemoryFileStream vtable. A memory-backed stream is ready as soon as OpenStream
 * fills it in, so this always reports true. */
/* nw4r::snd MemoryFileStream IsReady (vtable slot 0x50); memory-backed streams are always ready. */ extern "C" u32 memoryFileStreamIsReady(void) { return 1; }

/* CodeWarrior deleting-dtor helper for nw4hbm snd: frees the element through MemFreeRing (id 3) when the delete flag is set, then returns it. */ extern "C" s32 deleteSoundElement(s32 element, s32 flag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (element != 0 && flag > 0) {
        fn_80128668_noarg();
    }
    return element;
}

#pragma dont_inline on
/* Empty base-class no-op virtual for the seq player; derived this-adjusting thunks subtract the multiple-inheritance offset (-8) and tail-call it. */ extern "C" void seqPlayerBaseNoopVirtual(s32 baseThis = 0) {
    /* Empty base virtual: a no-op implementation. Derived this-adjusting thunks
       (e.g. seqPlayerNoopVirtualThunk) subtract the multiple-inheritance offset and tail-call it. */
    return;
}
#pragma dont_inline off

// Return the f32 field at offset 0x38 of a sequence player object.
/* Return the f32 field at offset 0x38 of a sequence player object. */ extern "C" f32 getSeqPlayerField38(void *seqPlayer) { return *(f32 *)((u8 *)seqPlayer + 0x38); }

/* SeqPlayer vtable slot 0x58 getter: return the f32 parameter stored at byte +0x30 of the sequence player. */
extern "C" f32 getSeqPlayerField30(void *seqPlayer) {
    return ((f32 *)seqPlayer)[0x30 / 4];
}

/* SeqPlayer getter: returns the f32 field stored at byte offset 0x2C. */
extern "C" f32 getSeqPlayerField2C(void *seqPlayer) {
    return ((f32 *)seqPlayer)[0x2C / 4];
}

/* Return the f32 field at offset 0x24 of a sequence player object. */
/* SeqPlayer getter: returns the f32 field stored at byte offset 0x24. */ extern "C" f32 getSeqPlayerField24(void *seqPlayer) {
    return ((f32 *)seqPlayer)[0x24 / 4];
}

/* SeqPlayer getter: returns the f32 field stored at byte offset 0x20. */
extern "C" f32 getSeqPlayerField20(void *seqPlayer) {
    return *(f32 *)((u8 *)seqPlayer + 0x20);
}

/* SeqPlayer vtable slot 0x48 getter: return the f32 parameter stored at byte +0x34 of the sequence player. */
extern "C" f32 getSeqPlayerField34(void *seqPlayer) {
    return *(f32 *)((u8 *)seqPlayer + 0x34);
}

/* Return the f32 field at offset 0x1C of a sequence player object. */
/* nw4hbm::snd::detail::SeqPlayer vtable slot 0x44 GetVolume: returns mExtVolume (+0x1C). */ extern "C" f32 getSeqPlayerVolume(void *seqPlayer) {
    return ((f32 *)seqPlayer)[0x1C / 4];
}

/* Returns 1 when the boolean byte flag at offset 0x18 of the object is set, 0 otherwise. */
/* Return whether this SeqPlayer is paused (mPauseFlag at byte +0x18). */ extern "C" s32 isSeqPlayerPaused(void *player) {
    return ((u8 *)player)[0x18] != 0;
}

#pragma push
#pragma small_data off
#pragma pop
/* Return 1 if this sound seq player's started flag (byte +0x17) is set, else 0. */ extern "C" s32 isSoundSeqPlayerStarted(s32 player) {
    /* Return 1 if this sound seq player's started flag (byte +0x17) is set, else 0. */
    u8 started = ((u8 *)player)[0x17];
    s32 neg = -(s32)started;
    return (s32)((u32)(neg | (s32)started) >> 31);
}
/* Returns 1 when the boolean byte flag at offset 0x16 of the object is set, 0 otherwise. */
/* Return 1 if this sound seq player's prepared flag (byte +0x16, SeqPlayer::mPreparedFlag) is set, else 0. */ extern "C" s32 isSoundSeqPlayerPrepared(void *seqPlayer) {
    return ((u8 *)seqPlayer)[0x16] != 0;
}
/* Return 1 if this SeqPlayer's registration flag (byte +0x15, cleared by its constructor) is set, else 0. */ extern "C" s32 isSeqPlayerRegistered(void *object) {
    /* Returns 1 when the boolean byte flag at offset 0x15 of the object is set, 0 otherwise. */
    return ((u8 *)object)[0x15] != 0;
}
#pragma push
#pragma small_data off
#pragma pop
extern "C" void seqPlayerNoopVirtualThunk(s32 subobjectThis) {
    /* Thunk for a no-op virtual in the SeqPlayer secondary vtable: subtract the 8-byte
       multiple-inheritance offset to recover the base subobject's `this`, then
       tail-call the empty base method. */
    seqPlayerBaseNoopVirtual(subobjectThis - 8);
}

extern "C" void InvalidateData__Q46nw4hbm3snd6detail9SeqPlayerFPCvPCv(void* this_, const void* arg1, const void* arg2);
/* Thunk: recover the base SeqPlayer subobject by subtracting the 8-byte multiple-inheritance offset, then tail-call SeqPlayer::InvalidateData with the same data range. */
extern "C" void seqPlayerInvalidateDataThunk(void* subobjectThis, const void* rangeStart, const void* rangeEnd) {
    InvalidateData__Q46nw4hbm3snd6detail9SeqPlayerFPCvPCv((u8*)subobjectThis - 8, rangeStart, rangeEnd);
}

/* CodeWarrior deleting-destructor helper: free the object through the heap free when deleting, then return it. */ extern "C" s32 deleteObjectIfDeleting10(s32 self, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (self != 0 && deleteFlag > 0) fn_80128668_noarg();
    return self;
}

using namespace nw4hbm::snd::detail;
#pragma use_lmw_stmw off
int MmlParser::Parse(MmlSeqTrack *track, bool doNoteOn) const
{
  const char *str = (const char *) lbl_80323268;
  SeqPlayer * player;
  SeqArgType argType;
  bool enabled;
  bool useArg;
  unsigned long cmd;
  s32 a;
  s32 b;
  s32 v;
  if (track == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(str, 0x31, str + 0x18);
  }
  player = track->player;
  if (player == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(str, 0x33, str + 0x40);
  }
  useArg = false;
  enabled = true;
  cmd = *(track->cur++);
  if (cmd == 0xa2)
  {
    cmd = *(track->cur++);
    enabled = track->field_0xc0 != 0;
  }
  if (cmd == 0xa0)
  {
    argType = ARG_EXPR;
    useArg = true;
    cmd = *(track->cur++);
  }
  if (cmd == 0xa1)
  {
    argType = ARG_VAR;
    useArg = true;
    cmd = *(track->cur++);
  }
  if (!(cmd & 0x80))
  {
    u8 vel = *(track->cur++);
    s32 key;
    a = ReadArg(&track->cur, player, (SeqTrack *) track, (useArg) ? (argType) : (ARG_VLQ));
    key = cmd + track->transpose;
    if (!enabled)
    {
      return 0;
    }
    key = (key > 127) ? (127) : ((key < 0) ? (0) : (key));
    if ((track->field_0x5c == 0) && doNoteOn)
    {
      NoteOnCommandProc(track, key, vel, (a > 0) ? (a) : (-1), track->field_0xc2);
    }
    if (track->field_0xc1 != 0)
    {
      track->field_0x58 = a;
      if (a == 0)
      {
        track->field_0x5e = 1;
      }
    }
  }
  else
  {
    a = 0;
    b = 0;
    switch (cmd & 0xf0)
    {
      case 0x80:
        switch (cmd)
        {
        case 0x80:
          v = ReadArg(&track->cur, player, (SeqTrack *) track, (useArg) ? (argType) : (ARG_VLQ));
          if (enabled)
        {
          track->field_0x58 = v;
        }
          break;

        case 0x81:
          v = ReadArg(&track->cur, player, (SeqTrack *) track, (useArg) ? (argType) : (ARG_VLQ));
          if (enabled)
        {
          CommandProc(track, cmd, v, 0);
        }
          break;

        case 0x88:
        {
          u32 b0 = *(track->cur++);
          u32 w = (*(track->cur++)) << 8;
          w |= *(track->cur++);
          u32 b3 = *(track->cur++);
          u32 val = (w << 8) | b3;
          if (enabled)
          {
            CommandProc(track, cmd, b0, val);
          }
          break;
        }

        case 0x89:
        {
          u32 w = (*(track->cur++)) << 8;
          w |= *(track->cur++);
          u32 b2 = *(track->cur++);
          u32 val = (w << 8) | b2;
          if (enabled)
          {
            CommandProc(track, cmd, val, 0);
          }
          break;
        }

        case 0x8a:
        {
          u32 w = (*(track->cur++)) << 8;
          w |= *(track->cur++);
          char b2 = *(track->cur++);
          u32 val = (w << 8) | b2;
          if (enabled)
          {
            CommandProc(track, cmd, val, 0);
          }
          break;
        }

        }

        break;

      case 0xc0:

      case 0xd0:
      {
        v = ReadArg(&track->cur, player, (SeqTrack *) track, (useArg) ? (argType) : (ARG_BYTE));
        if (enabled)
        {
          s32 w;
          if ((((s32) cmd) < 0xc5) && (((s32) cmd) >= 0xc3))
          {
            w = (s8) ((u8) v);
          }
          else
          {
            w = (u8) v;
          }
          CommandProc(track, cmd, w, 0);
        }
        break;
      }

      case 0x90:

      case 0xb0:
        if (enabled)
      {
        CommandProc(track, cmd, 0, 0);
      }
        break;

      case 0xe0:
        v = (s16) ReadArg(&track->cur, player, (SeqTrack *) track, (useArg) ? (argType) : (ARG_WORD));
        if (enabled)
      {
        CommandProc(track, cmd, v, 0);
      }
        break;

      case 0xf0:
        switch (cmd)
        {
        case 0xfe:
          Panic__Q26nw4hbm2dbFPCciPCce(str, 0x105, str + 0x6c);
          break;

        case 0xff:
          return 1;

        case 0xf0:
        {
          u8 sub = *(track->cur++);
          switch (sub & 0xf0)
          {
            case 0xe0:
              a = (s16) ReadArg(&track->cur, player, (SeqTrack *) track, (useArg) ? (argType) : (ARG_WORD));
              if (enabled)
            {
              CommandProc(track, (cmd << 8) + sub, a, 0);
            }
              break;

            case 0x80:

            case 0x90:
              a = *(track->cur++);
              b = (s16) ReadArg(&track->cur, player, (SeqTrack *) track, (useArg) ? (argType) : (ARG_WORD));
              if (enabled)
            {
              CommandProc(track, (cmd << 8) + sub, a, b);
            }
              break;

          }

        }

        default:
          if (enabled)
        {
          CommandProc(track, cmd, a, b);
        }
          break;

        }

        break;

    }

  }
  return 0;
}

extern "C" s16* GetVariablePtr__Q46nw4hbm3snd6detail9SeqPlayerFi(void*, s32);
extern "C" s16* GetVariablePtr__Q46nw4hbm3snd6detail8SeqTrackFi(void*, s32);
extern "C" void SetMute__Q46nw4hbm3snd6detail8SeqTrackFQ36nw4hbm3snd7SeqMute(void *, s32);
extern "C" void ReleaseAllChannel__Q46nw4hbm3snd6detail8SeqTrackFi(void *, s32);
extern "C" void FreeAllChannel__Q46nw4hbm3snd6detail8SeqTrackFv(void *);
extern "C" s32 getSeqPlayerTrack(s32 array, s32 index);
extern "C" void OSReport(const char *, ...);
extern u8 lbl_8055DE38;      /* MmlParser: printvar enabled flag */
extern char lbl_80559838[2]; /* "T" */
extern char lbl_8055983C[2]; /* "G" */
extern char lbl_80559840[2]; /* "" */

/* MmlSeqTrack parser state at +0xC0 */
struct MmlParserTrackParam {
    bool cmpFlag;          /* +0x00 result of the last expression compare */
    bool noteWait;         /* +0x01 */
    bool tie;              /* +0x02 */
    u8 loopCount[3];       /* +0x03 */
    u8 callStackDepth;     /* +0x06 */
    u8 pad7;
    const u8 *callStack[3]; /* +0x08 */
};

/* start of the snd_MmlParser.cpp string pool (lbl_80323268) */
struct MmlParserStrings {
    char fileName[0x18]; /* "snd_MmlParser.cpp" */
};

/* MmlParser::GetVariablePtr: variables 0-0x1F are the player's, 0x20-0x2F the track's.
 * str is the snd_MmlParser.cpp string pool. */
static inline s16 *MmlGetVariablePtr(const char *str, SeqPlayer *player, MmlSeqTrack *track, int varNo) {
    int valid = 0;
    if (varNo >= 0 && varNo <= 0x30) valid = 1;
    if (valid == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(str + 0, 0x370, str + 0xC8, varNo, 0, 0x30);
    }
    if (varNo < 0x20) return GetVariablePtr__Q46nw4hbm3snd6detail9SeqPlayerFi(player, varNo);
    if (varNo < 0x30) return GetVariablePtr__Q46nw4hbm3snd6detail8SeqTrackFi(track, varNo - 0x20);
    return 0;
}
static inline s16 *MmlGetVariablePtr(SeqPlayer *player, MmlSeqTrack *track, int varNo) {
    int valid = 0;
    if (varNo >= 0 && varNo <= 0x30) valid = 1;
    if (valid == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80323268, 0x370, (const char *)lbl_80323268 + 0xC8, varNo, 0, 0x30);
    }
    if (varNo < 0x20) return GetVariablePtr__Q46nw4hbm3snd6detail9SeqPlayerFi(player, varNo);
    if (varNo < 0x30) return GetVariablePtr__Q46nw4hbm3snd6detail8SeqTrackFi(track, varNo - 0x20);
    return 0;
}

void MmlParser::CommandProc(MmlSeqTrack *track, u32 command, s32 arg1, s32 arg2) const
{
  register const char *str = (const char *) lbl_80323268;
  SeqPlayer *player;
  u8 *param;
  if (track == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(str, 0x162, str + 0x18);
  }
  player = track->player;
  if (player == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(str, 0x164, str + 0x40);
  }
  param = ((u8 *) track) + 0xC0;
  if (command <= 0xFF)
  {
    switch (command)
    {
      case 0xE1:
        *((u16 *) (((u8 *) player) + 0x92)) = arg1;
        break;

      case 0x81:
        if (arg1 < 0x10000)
      {
        *((u32 *) (((u8 *) track) + 0x64)) = (u16) arg1;
      }
      else
      {
        Warning__Q26nw4hbm2dbFPCciPCce(str, 0x179, str + 0x98, arg1);
      }
        break;

      case 0xDD:
        SetMute__Q46nw4hbm3snd6detail8SeqTrackFQ36nw4hbm3snd7SeqMute(track, arg1);
        break;

      case 0xC1:
        *(((u8 *) track) + 0x80) = arg1;
        break;

      case 0xD5:
        *(((u8 *) track) + 0x81) = arg1;
        break;

      case 0xC2:
        *(((u8 *) player) + 0x90) = arg1;
        break;

      case 0xC3:
        *(((s8 *) track) + 0x87) = arg1;
        break;

      case 0xC4:
        *(((s8 *) track) + 0x82) = arg1;
        break;

      case 0xC5:
        *(((u8 *) track) + 0x83) = arg1;
        break;

      case 0xC0:
        if (arg1 <= 1)
      {
        arg1++;
      }
        *(((s8 *) track) + 0x84) = arg1 - 0x40;
        break;

      case 0xD7:
        if (arg1 <= 1)
      {
        arg1++;
      }
        *(((s8 *) track) + 0x85) = arg1 - 0x40;
        break;

      case 0xDC:
        if (arg1 <= 1)
      {
        arg1++;
      }
        *(((u8 *) track) + 0x86) = arg1;
        break;

      case 0xC6:
        *(((u8 *) track) + 0x88) = arg1;
        break;

      case 0xC7:
        param[1] = arg1 != 0;
        break;

      case 0xCF:
        *(((u8 *) track) + 0x8A) = arg1;
        break;

      case 0xCA:
        *((f32 *) (((u8 *) track) + 0x68)) = ((u8) arg1) / 128.0f;
        break;

      case 0xCB:
        *((f32 *) (((u8 *) track) + 0x6C)) = 0.390625f * ((u8) arg1);
        break;

      case 0xCC:
        *(((u8 *) track) + 0x78) = arg1;
        break;

      case 0xCD:
        *(((u8 *) track) + 0x74) = arg1;
        break;

      case 0xE0:
        *((u32 *) (((u8 *) track) + 0x70)) = arg1 * 5;
        break;

      case 0xE3:
        *((f32 *) (((u8 *) track) + 0x7C)) = arg1 / 32.0f;
        break;

      case 0xD0:
        *(((u8 *) track) + 0x8B) = arg1;
        break;

      case 0xD1:
        *(((u8 *) track) + 0x8C) = arg1;
        break;

      case 0xD2:
        *(((u8 *) track) + 0x8D) = arg1;
        break;

      case 0xD3:
        *(((u8 *) track) + 0x8E) = arg1;
        break;

      case 0xC8:
        param[2] = arg1 != 0;
        ReleaseAllChannel__Q46nw4hbm3snd6detail8SeqTrackFi(track, -1);
        FreeAllChannel__Q46nw4hbm3snd6detail8SeqTrackFv(track);
        break;

      case 0xC9:
        *(((u8 *) track) + 0x89) = arg1 + (*(((s8 *) track) + 0x87));
        *(((u8 *) track) + 0x5F) = 1;
        break;

      case 0xCE:
        *(((u8 *) track) + 0x5F) = arg1 != 0;
        break;

      case 0xD8:
        *(((u8 *) track) + 0x93) = arg1;
        break;

      case 0xD9:
        *(((u8 *) track) + 0x90) = arg1;
        break;

      case 0xDA:
        *(((u8 *) track) + 0x91) = arg1;
        break;

      case 0xDE:
        *(((u8 *) track) + 0x92) = arg1;
        break;

      case 0xDB:
        *(((u8 *) track) + 0x8F) = arg1;
        break;

      case 0xD6:
        if (lbl_8055DE38)
      {
        s16 *var = MmlGetVariablePtr(player, track, arg1);
        OSReport(str + 0x104, player, *(((u8 *) track) + 4), (arg1 >= 0x20) ? (lbl_80559838) : ((arg1 >= 0x10) ? (lbl_8055983C) : (lbl_80559840)), (arg1 >= 0x20) ? (arg1 - 0x20) : ((arg1 >= 0x10) ? (arg1 - 0x10) : (arg1)), arg1, ((0, (*var) & 0xFFFFFFFFFFFFFFFF)) & 0xFFFFu);
      }
        break;

      case 0x88:
      {
        void *dest = (void *) getSeqPlayerTrack((s32) player, arg1);
        if (dest == 0)
        {
          Warning__Q26nw4hbm2dbFPCciPCce(str, 0x219, str + 0x12C);
          break;
        }
        if (dest == track)
        {
          Warning__Q26nw4hbm2dbFPCciPCce(str, 0x21E, str + 0x168);
          break;
        }
        Close__Q46nw4hbm3snd6detail8SeqTrackFv(dest);
        fn_800F1080(dest, *((const void **) (((u8 *) track) + 0x50)), arg2);
        break;
      }

      case 0x89:
        track->cur = (*((const u8 **) (((u8 *) track) + 0x50))) + arg1;
        break;

      case 0x8A:
        if (param[6] >= 3)
        {
          Warning__Q26nw4hbm2dbFPCciPCce(str, 0x22C, str + 0x19C);
          break;
        }
        ((const u8 **) (param + 8))[param[6]] = track->cur;
        param[6]++;
        track->cur = (*((const u8 **) (((u8 *) track) + 0x50))) + arg1;
        break;

      case 0xFD:
        if (param[6] == 0)
        {
          Warning__Q26nw4hbm2dbFPCciPCce(str, 0x237, str + 0x1DC);
          break;
        }
        param[6]--;
        track->cur = ((const u8 **) (param + 8))[param[6]];
        break;

      case 0xD4:
        if (param[6] >= 3)
        {
          Warning__Q26nw4hbm2dbFPCciPCce(str, 0x241, str + 0x218);
          break;
        }
        ((const u8 **) (param + 8))[param[6]] = track->cur;
        param[3 + param[6]] = arg1;
        param[6]++;
        break;

      case 0xFC:
      {
        u8 count;
        if (param[6] == 0)
        {
          Warning__Q26nw4hbm2dbFPCciPCce(str, 0x24D, str + 0x260);
          break;
        }
        count = param[2 + param[6]];
        if (count != 0)
        {
          count--;
          if (count == 0)
          {
            param[6]--;
            break;
          }
        }
        param[2 + param[6]] = count;
        track->cur = ((const u8 **) (param + 8))[param[6] - 1];
        break;
      }

    }

  }
  else
    if (command <= 0xFFFF)
  {
    u32 cmd = command >> 8;
    s16 *var;
    command &= 0xFF;
    if (cmd != 0xF0)
    {
      Panic__Q26nw4hbm2dbFPCciPCce(str, 0x264, str + 0x2A0);
    }
    var = 0;
    if (((command & 0xF0) == 0x80) || ((command & 0xF0) == 0x90))
    {
      var = MmlGetVariablePtr(player, track, arg1);
      if (var == 0)
      {
        return;
      }
    }
    switch (command)
    {
      case 0x80:
        *var = arg2;
        break;

      case 0x81:
        *var += arg2;
        break;

      case 0x82:
        *var -= arg2;
        break;

      case 0x83:
        *var *= arg2;
        break;

      case 0x84:
        if (arg2 != 0)
        {
          *var /= ((u32) arg2) & 0xFFFFFFFFu;
        }
        break;

      case 0x85:
        if (arg2 >= 0)
        {
          *var <<= arg2;
        }
        else
        {
          *var >>= -arg2;
        }
        break;

      case 0x86:
      {
        bool neg = false;
        s32 r;
        if (arg2 < 0)
        {
          neg = true;
          arg2 = (s16) (-arg2);
        }
        r = (((u16) nextSndRandom()) * (arg2 + 1)) >> 16;
        if (neg)
        {
          r = -r;
        }
        *var = r;
        break;
      }

      case 0x87:
        *var &= arg2;
        break;

      case 0x88:
        *var |= arg2;
        break;

      case 0x89:
        *var ^= arg2;
        break;

      case 0x8A:
        *var = ~((u16) arg2);
        break;

      case 0x8B:
        if (arg2 != 0)
        {
          *var %= arg2;
        }
        break;

      case 0x90:
        param[0] = (*var) == arg2;
        break;

      case 0x91:
        param[0] = (*var) >= arg2;
        break;

      case 0x92:
        param[0] = (*var) > arg2;
        break;

      case 0x93:
        param[0] = (*var) <= arg2;
        break;

      case 0x94:
        param[0] = (*var) < arg2;
        break;

      case 0x95:
        param[0] = (*var) != arg2;
        break;

      case 0xE0:
        break;

    }

  }
}

#pragma use_lmw_stmw reset

#pragma push
#pragma small_data off
extern f32 lbl_80561018;
extern f32 lbl_8056101C;
extern f32 lbl_80561020;
extern f64 lbl_80561028;
#pragma pop
extern "C" void fn_800F2330(s32, s32, s32, s32, s32);
#pragma push
#pragma small_data off
extern "C" void noteOnThunk(void* this_, s32 player, s32 key, s32 velocity, s32 duration, s32 reuse) {
    /* Note-on callback thunk: forward to the note-on helper, discarding the
     * unused this pointer. */
    fn_800F2330(player, key, velocity, duration, reuse);
}

#pragma push
#pragma use_lmw_stmw off
extern "C" s16* GetVariablePtr__Q46nw4hbm3snd6detail9SeqPlayerFi(void*, s32);
extern "C" s16* GetVariablePtr__Q46nw4hbm3snd6detail8SeqTrackFi(void*, s32);
#pragma push
#pragma use_lmw_stmw off
s32 nw4hbm::snd::detail::MmlParser::ReadArg(const u8 **pp, SeqPlayer *player, SeqTrack *track, SeqArgType type) const {
    const u8 **rpp = pp;
    SeqPlayer *rplayer = player;
    SeqTrack *rtrack = track;
    const char *rbase = (const char*)::lbl_80323268;
    s32 rcount;
    s32 res;
    switch (type) {
    case (SeqArgType)0: {
        const u8 *p = *rpp;
        *rpp = p + 1;
        res = *p;
        break;
    }
    case (SeqArgType)1: {
        const u8 *p = *rpp;
        const u8 *q = p + 1;
        *rpp = q;
        u8 b0 = *p;
        *rpp = q + 1;
        u8 b1 = *q;
        res = (b0 << 8) | b1;
        break;
    }
    case (SeqArgType)2: {
        res = 0;
        rcount = 0;
        for (;;) {
            const u8 *p;
            u8 b;
            if (rcount >= 4) {
                Panic__Q26nw4hbm2dbFPCciPCce(rbase, 0x326, rbase + 0x4C4);
            }
            p = *rpp;
            res <<= 7;
            *rpp = p + 1;
            b = *p;
            res |= (b & 0x7F);
            if ((b & 0x80) == 0) goto done;
            rcount++;
        }
    }
    case (SeqArgType)4: {
        const u8 *p = *rpp;
        *rpp = p + 1;
        s32 v = *p;
        s16 *ptr;
        s32 ok = 0;
        if (v >= 0 && v <= 0x30) {
            ok = 1;
        }
        if (ok == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(rbase, 0x370, rbase + 0xC8, v, 0, 0x30);
        }
        if (v < 0x20) {
            ptr = (s16*)GetVariablePtr__Q46nw4hbm3snd6detail9SeqPlayerFi((void*)rplayer, v);
        } else if (v < 0x30) {
            ptr = (s16*)GetVariablePtr__Q46nw4hbm3snd6detail8SeqTrackFi((void*)rtrack, v - 0x20);
        } else {
            ptr = 0;
        }
        if (ptr != 0) res = *ptr;
        break;
    }
    case (SeqArgType)3: {
        const u8 *p0 = *rpp;
        *rpp = p0 + 1;
        u8 b0 = *p0;
        const u8 *p1 = *rpp;
        *rpp = p1 + 1;
        u8 b1 = *p1;
        s16 first = (s16)((b0 << 8) | b1);
        const u8 *p2 = *rpp;
        *rpp = p2 + 1;
        u8 b2 = *p2;
        const u8 *p3 = *rpp;
        *rpp = p3 + 1;
        u8 b3 = *p3;
        u32 secondRaw = (b2 << 8) | b3;
        u32 rnd = nextSndRandom();
        s16 second = (s16)secondRaw;
        u32 low = rnd & 0xFFFF;
        s32 diff = (s32)second - (s32)first;
        s32 range = diff + 1;
        s32 scaled = (s32)(low * (u32)range) >> 16;
        res = (s32)first + scaled;
        break;
    }
    }
done:
    return res;
}
#pragma pop

#pragma push
#pragma dont_inline on
/* nw4hbm::snd::detail::MmlSeqTrack::MmlSeqTrack(): builds one MML sequence
 * track.  The SeqTrack base part comes first (base vtable, the parameter block
 * at +0x68, no owning player), SeqTrack::InitParam() resets every track
 * parameter, and the MmlSeqTrack vtable goes in last together with the flags a
 * freshly allocated track starts with. */
extern "C" void * __ct__Q46nw4hbm3snd6detail11MmlSeqTrackFv(void *this_) {
    /* parameter block a SeqTrack keeps at +0x68 */
    struct SeqParam {
        f32 unknown_0x00; /* +0x00, from lbl_80561018 */
        f32 unknown_0x04; /* +0x04, from lbl_8056101C */
        s32 unknown_0x08; /* +0x08, cleared */
        u8 ready;         /* +0x0C, set to 1 */
    };
    /* nw4hbm::snd::detail::MmlSeqTrack, derived from SeqTrack; 0xC8 bytes */
    struct MmlSeqTrack {
        void *vTable;       /* +0x00 SeqTrack's while the base part is built */
        u8 seqTrack[0x64];  /* +0x04 SeqTrack state, see its InitParam() */
        SeqParam param;     /* +0x68 note/parameter block */
        u8 seqTrack2[0x3C]; /* +0x78 more SeqTrack state */
        void *seqPlayer;    /* +0xB4 owning SeqPlayer, set by AllocTrack() */
        u8 pad_0xB8[0x04];  /* +0xB8 */
        void *mmlParser;    /* +0xBC MmlParser that parses this track */
        u8 flag_0xC0;       /* +0xC0 */
        u8 flag_0xC1;       /* +0xC1 */
        u8 flag_0xC2;       /* +0xC2 */
        u8 pad_0xC3[0x03];  /* +0xC3 */
        u8 flag_0xC6;       /* +0xC6 */
    };
    extern u8 lbl_80323258[]; /* nw4hbm::snd::detail::SeqTrack vtable */
    extern u8 lbl_80323760[]; /* nw4hbm::snd::detail::MmlSeqTrack vtable */
    extern void initSoundParamBlock(void *);
    extern void InitParam__Q46nw4hbm3snd6detail8SeqTrackFv(void *);
    #define seqTrackVTable lbl_80323258
    #define mmlSeqTrackVTable lbl_80323760
    #define InitParamBlock initSoundParamBlock
    MmlSeqTrack *track = (MmlSeqTrack *)this_;

    track->vTable = seqTrackVTable;
    InitParamBlock(&track->param);
    track->seqPlayer = 0;
    InitParam__Q46nw4hbm3snd6detail8SeqTrackFv(this_);
    track->flag_0xC1 = 1;
    track->vTable = mmlSeqTrackVTable;
    track->flag_0xC2 = 0;
    track->flag_0xC0 = 1;
    track->flag_0xC6 = 0;

    #undef seqTrackVTable
    #undef mmlSeqTrackVTable
    #undef InitParamBlock
    return this_;
}
#pragma pop

extern "C" void parseMmlSeqTrack(void *track, s32 doNoteOn) {
    extern s32 Parse__Q46nw4hbm3snd6detail9MmlParserCFPQ46nw4hbm3snd6detail11MmlSeqTrackb(void *, void *, s32);
    /* Ask the MmlParser held at +0xBC of this MmlSeqTrack to parse it. */
    Parse__Q46nw4hbm3snd6detail9MmlParserCFPQ46nw4hbm3snd6detail11MmlSeqTrackb(*(void **)((u8 *)track + 0xBC), track, doNoteOn);
}

extern "C" s32 deleteMmlSeqTrackIfDeleting(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668_noarg();
    }
    return object;
}

extern "C" void * __ct__Q46nw4hbm3snd6detail11MmlSeqTrackFv(void *);
extern "C" void *__ct__Q46nw4hbm3snd6detail11MmlSeqTrackFv(void *);
/* Allocates a track from this allocator's pool, constructs it as an MmlSeqTrack,
 * and links it to the given sequence player and this allocator's MML parser. */
extern "C" void *AllocTrack__Q46nw4hbm3snd6detail20MmlSeqTrackAllocatorFPQ46nw4hbm3snd6detail9SeqPlayer(void *allocator, void *player) {
    extern void *AllocImpl__Q44nw4r3snd6detail8PoolImplFv(void *);
    void *track = AllocImpl__Q44nw4r3snd6detail8PoolImplFv((u8 *)allocator + 8);
    if (track == 0) {
        track = 0;
    } else if (track != 0) {
        track = __ct__Q46nw4hbm3snd6detail11MmlSeqTrackFv(track);
    }
    if (track != 0) {
        *(void **)((u8 *)track + 0xB4) = player;
        *(void **)((u8 *)track + 0xBC) = *(void **)((u8 *)allocator + 4);
    }
    return track;
}

extern "C" void OSCreateAlarm(void*);
extern "C" void OSSetAlarmUserData(void*, void*);
extern "C" void* memset(void*, int, u32);
extern u8 lbl_80323770[];
extern u8 lbl_80323790[];
#pragma push
#pragma dont_inline on
extern "C" void FreeTrack__Q46nw4hbm3snd6detail20MmlSeqTrackAllocatorFPQ46nw4hbm3snd6detail8SeqTrack(void* allocator, void* track) {
    /* Free a sequence track: clear its owner/player field, run its destructor-like vfunc, and return it to the allocator pool. */
    struct SeqTrackVTable {
        virtual void destroy(s32);
    };
    if (track == 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80323770, 0x3B, (const char*)lbl_80323790);
    *(u32*)((u8*)track + 0xB4) = 0;
    if (track != 0) {
        ((SeqTrackVTable*)track)->destroy(-1);
        pushNodeOntoListAtomic((void**)((u8*)allocator + 8), track);
    }
}
#pragma pop
extern "C" void initMmlSeqTrackAllocator(void* allocator, void* buffer, u32 bufferSize) {
    /* Initialise an MmlSeqTrackAllocator: set up the PoolImpl embedded at +8 as a
     * free list of 0xD4-byte MmlSeqTrack slots carved out of the given buffer. */
    CreateImpl__Q46nw4hbm3snd6detail8PoolImplFPvUlUl((u8*)allocator + 8, buffer, bufferSize, 0xD4);
}

extern "C" void DestroyImpl__Q46nw4hbm3snd6detail8PoolImplFPvUl(void*);
extern "C" s32 NANDClose(void*);
extern "C" void Warning__Q26nw4hbm2dbFPCciPCce(const char*, int, const char*, ...);
extern "C" void resetSoundArchiveState(void*);
#pragma push
#pragma small_data off
extern u8 lbl_803237D0[];
extern u8 lbl_803237EC[];
#pragma pop
extern "C" void destroyMmlSeqTrackAllocator(void* allocator) {
    /* Tear down an MmlSeqTrackAllocator (SDK MmlSeqTrackAllocator::~...): destroy
     * the PoolImpl embedded at +8 that initMmlSeqTrackAllocator set up. */
    DestroyImpl__Q46nw4hbm3snd6detail8PoolImplFPvUl((u8*)allocator + 8);
}

#pragma push
#pragma small_data off
#pragma pop
extern "C" s32 deleteObjectIfDeleting11(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668_noarg();
    }
    return object;
}

#pragma push
#pragma small_data off
#pragma pop
extern "C" void CloseNANDSoundArchive(void* arg0) {
    /* Close the NAND file handle (at +0x14C) if open (+0x1D8), warn on NANDClose failure, then reset object state. */
    #define nandFileOpenFlag byteAt(arg0, 0x1D8)
    #define nandFileInfoPtr ((u8*)arg0 + 0x14C)
    #define kNandSoundArchiveCpp lbl_803237D0
    #define kFailedCloseMcsMsg lbl_803237EC
    s32 result;
    if (((u8*)arg0)[0x1D8] != 0) {
        result = NANDClose((u8*)arg0 + 0x14C);
        if (result != 0) {
            Warning__Q26nw4hbm2dbFPCciPCce((const char*)lbl_803237D0, 0x8D,
                                          (const char*)lbl_803237EC, result);
        }
        ((u8*)arg0)[0x1D8] = 0;
    }
    resetSoundArchiveState(arg0);
    #undef nandFileOpenFlag
    #undef nandFileInfoPtr
    #undef kNandSoundArchiveCpp
    #undef kFailedCloseMcsMsg
}

/* The OSAlarms of a speaker slot, field for field as
 * include/revolution/OS/OSAlarm.h declares it. That header is not included
 * here: this unit declares OSCreateAlarm/OSSetAlarmUserData/... on void *,
 * and C++ would not take the same extern "C" name with two signatures.
 * The guard is the header's, so including it here later still works. */
#ifndef RVL_SDK_OS_ALARM_H
#define RVL_SDK_OS_ALARM_H
typedef struct OSAlarm OSAlarm;
typedef struct OSContext OSContext;
typedef void (*OSAlarmHandler)(OSAlarm* alarm, OSContext* ctx);
typedef struct OSAlarm {
    OSAlarmHandler handler; /* +0x00 NULL while the alarm is not queued */
    u32 tag;                /* +0x04 */
    s64 end;                /* +0x08 system time the alarm fires */
    OSAlarm* prev;          /* +0x10 */
    OSAlarm* next;          /* +0x14 */
    s64 period;             /* +0x18 0 for a one-shot alarm */
    s64 start;              /* +0x20 */
    void* userData;         /* +0x28 the speaker slot, set by Init below */
} OSAlarm;
#endif

/* One Wii remote speaker slot (nw4r::snd::RemoteSpeaker; the unit's strings
 * name it snd_RemoteSpeaker.cpp). The RemoteSpeakerManager singleton owns
 * four of these 0xA0-byte slots, one per WPAD channel, from its +0x38. */
struct RemoteSpeaker {
    u8 byte_00;             /* +0x00 cleared by Init */
    u8 available;           /* +0x01 IsAvailable(): the slot is streaming */
    u8 sentLastFrame;       /* +0x02 Send() sent data on the previous frame */
    u8 stopOnSilence;       /* +0x03 stop once the samples are all zero */
    u8 byte_04;             /* +0x04 */
    u8 restartEncoder;      /* +0x05 the next Send() starts the stream over */
    u8 timeLimitReached;    /* +0x06 the remote played over 8 minutes */
    u8 startAlarmQueued;    /* +0x07 the play-time alarm is queued */
    u8 intervalAlarmQueued; /* +0x08 the interval alarm is queued */
    u8 encoder[0x20];       /* +0x09 WENCInfo ADPCM encoder state */
    u8 pad_29[3];           /* +0x29 */
    s32 wpadChannel;        /* +0x2C WPAD channel this slot streams to */
    u32 word_30;            /* +0x30 */
    u8 pad_34[4];           /* +0x34 */
    OSAlarm startAlarm;     /* +0x38 fires when the play time runs out */
    OSAlarm intervalAlarm;  /* +0x68 fires while the remote stops answering */
    s64 startTime;          /* +0x98 system time the stream started */
};

extern "C" void OSCreateAlarm(void*);
extern "C" void OSSetAlarmUserData(void*, void*);
extern "C" void* memset(void*, int, u32);
extern u8 lbl_80323770[];
extern u8 lbl_80323790[];
#pragma dont_inline on
/* nw4r::snd::RemoteSpeaker::Init(): clear one speaker slot's state and create
 * the two OSAlarms it streams with, each tagged with the slot itself as user
 * data so their handlers (remoteSpeakerPlayTimeAlarmHandler, IntervalAlarmHandler) find it back. */
extern "C" void* initRemoteSpeaker(void* self) {
    RemoteSpeaker* speaker = (RemoteSpeaker*)self;

    speaker->byte_00 = 0;
    speaker->available = 0;
    speaker->sentLastFrame = 0;
    speaker->stopOnSilence = 0;
    speaker->byte_04 = 0;
    speaker->restartEncoder = 0;
    speaker->timeLimitReached = 0;
    speaker->word_30 = 0;
    OSCreateAlarm(&speaker->startAlarm);
    OSSetAlarmUserData(&speaker->startAlarm, self);
    OSCreateAlarm(&speaker->intervalAlarm);
    OSSetAlarmUserData(&speaker->intervalAlarm, self);
    return self;
}
/* Reset a RemoteSpeakerManager speaker slot: cancel its alarms and clear its
   state/flags and the 0x20-byte buffer at offset 9. */
extern "C" void resetRemoteSpeaker(void *slot) {
    u8 *p = (u8 *)slot;
    p[2] = 0; p[3] = 0;
    OSCancelAlarm(p + 0x38);
    p[7] = 0;
    OSCancelAlarm(p + 0x68);
    p[8] = 0; p[2] = 0; p[3] = 1;
    memset(p + 9, 0, 0x20);
    p[6] = 0; p[7] = 0; p[8] = 0; p[5] = 0;
}

extern "C" s32 WPADCanSendStreamData(s32);
extern "C" s32 WENCGetEncodeData(void*, u32, const s16*, s32, void*);
extern "C" s32 WPADiSendSpeakerStreamData(s32, void*, s32);
extern "C" void OSSetAlarm(void*, u32, u32, u32, void (*)(void));
extern "C" void remoteSpeakerPlayTimeAlarmHandler(void*);
extern "C" void IntervalAlarmHandler__Q34nw4r3snd13RemoteSpeakerFP7OSAlarmP9OSContext(void*, void*);
#pragma push
#pragma use_lmw_stmw off
extern "C" void* fn_800EE5E8(void* arg0, void* arg1) {
    s32 startAlarm;
    u8* file = sRemoteSpeakerFile;
    u32 outerLevel;
    u8* state = (u8*)arg0;
    const s16* pcm = (const s16*)arg1;
    s32 repeatAlarm;
    s32 active;
    u8 first = ((volatile u8*)arg0)[1];
    s32 encoded;
    u32 mode;
    u32 i;
    u8 encodedBuffer[0x18];

    if (first == 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char*)file, 0x101,
                                     (const char*)file + 0x38);
    if (state[1] != 0) {
        outerLevel = OSDisableInterrupts();
        if (WPADCanSendStreamData(*(s32*)(state + 0x2C)) == 0) {
            OSRestoreInterrupts(outerLevel);
        } else {
            active = 1;
            {
                s32 allZero;
                if (state[3] != 0) {
                    u32* words = (u32*)pcm;
                    allZero = 1;
                    for (i = 0; i < 10; i += 9) {
                        if (words[0] != 0) { allZero = 0; goto scanDone; }
                        if (words[1] != 0) { allZero = 0; goto scanDone; }
                        if (words[2] != 0) { allZero = 0; goto scanDone; }
                        if (words[3] != 0) { allZero = 0; goto scanDone; }
                        if (words[4] != 0) { allZero = 0; goto scanDone; }
                        if (words[5] != 0) { allZero = 0; goto scanDone; }
                        if (words[6] != 0) { allZero = 0; goto scanDone; }
                        if (words[7] != 0) { allZero = 0; goto scanDone; }
                        if (words[8] != 0) { allZero = 0; goto scanDone; }
                        if (words[9] != 0) { allZero = 0; goto scanDone; }
                        words += 10;
                    }
                } else {
                    allZero = 1;
                }
scanDone:
                if (allZero != 0 || state[6] != 0) active = 0;
            }
            startAlarm = 0;
            repeatAlarm = 0;
            if (state[2] != 0) {
                if (active != 0) {
                    mode = 1;
                } else {
                    mode = 1;
                    repeatAlarm = 1;
                }
            } else if (active != 0) {
                startAlarm = 1;
                mode = state[5] == 0 ? 1 : 0;
                state[5] = 0;
            } else mode = -1;
            if ((mode + 0x10000U) != 0xFFFFU) {
                WENCGetEncodeData(state + 9, (u32)mode, pcm,
                                  mode == 2 ? 0x20 : 0x28, encodedBuffer);
                if ((encoded = WPADiSendSpeakerStreamData(
                         *(s32*)(state + 0x2C), encodedBuffer, 0x14)) != 0)
                    Warning__Q26nw4hbm2dbFPCciPCce(
                        (const char*)file, 0x154,
                        (const char*)file + 0x60, encoded);
            }
            if (startAlarm != 0) {
                u32 level = OSDisableInterrupts();
                if (state[7] == 0) {
                    u64 ticks = *(volatile u32*)0x800000F8 >> 2;
                    u64 scaled = ticks * 0x1E0;
                    ((void (*)(void*, u32, u64, void (*)(void)))OSSetAlarm)(
                        state + 0x38, (u32)0, scaled,
                        (void (*)(void))remoteSpeakerPlayTimeAlarmHandler);
                    {
                        u64 time = OSGetTime();
                        *(u32*)(state + 0x9C) = (u32)time;
                        *(u32*)(state + 0x98) = (u32)(time >> 32);
                    }
                    state[7] = 1;
                }
                OSCancelAlarm(state + 0x68);
                state[8] = 0;
                OSRestoreInterrupts(level);
            }
            if (repeatAlarm != 0) {
                u32 level = OSDisableInterrupts();
                state[8] = 1;
                OSCancelAlarm(state + 0x68);
                ((void (*)(void*, u32, u64, void (*)(void)))OSSetAlarm)(
                    state + 0x68, (u32)0,
                    (u64)(*(volatile u32*)0x800000F8 >> 2),
                    (void (*)(void))IntervalAlarmHandler__Q34nw4r3snd13RemoteSpeakerFP7OSAlarmP9OSContext);
                OSRestoreInterrupts(level);
            }
            state[2] = (u8)active;
            OSRestoreInterrupts(outerLevel);
        }
    }
}
#pragma pop
/* Play-time alarm handler: warn that a remote speaker passed 8 minutes, then flag the limit reached and clear the queued alarm. */
extern "C" void remoteSpeakerPlayTimeAlarmHandler(void* alarm) {
    u32 level = OSDisableInterrupts();
    alarm = OSGetAlarmUserData(alarm);
    RemoteSpeaker* speaker = (RemoteSpeaker*)alarm;
    Warning__Q26nw4hbm2dbFPCciPCce((const char*)sRemoteSpeakerFile, 0x224, (const char*)sRemoteSpeakerTimeLimitMsg, speaker->wpadChannel);
    speaker->timeLimitReached = 1;
    speaker->startAlarmQueued = 0;
    OSRestoreInterrupts(level);
}

#pragma push
#pragma use_lmw_stmw off
/* Interval alarm callback: cancel the RemoteSpeaker's repeating alarm and clear its active flags. */
extern "C" void IntervalAlarmHandler__Q34nw4r3snd13RemoteSpeakerFP7OSAlarmP9OSContext(void* alarm, void* context) {
    u32 level = OSDisableInterrupts();
    alarm = OSGetAlarmUserData(alarm);
    u8* speaker = (u8*)alarm;
    if (speaker[8] != 0) {
        OSCancelAlarm(speaker + 0x38);
        speaker[6] = 0;
        speaker[7] = 0;
    }
    speaker[8] = 0;
    OSRestoreInterrupts(level);
}
#pragma pop
extern "C" void* OSGetAlarmUserData(void*);
extern "C" void OSCancelAlarm(void*);
extern "C" void* initRemoteSpeaker(void*);
#pragma push
#pragma small_data off
extern u8 lbl_804127A8[];
#pragma pop
extern u8 lbl_8055DE40;
#pragma dont_inline initRemoteSpeaker
extern "C" void* GetInstance__Q46nw4hbm3snd6detail20RemoteSpeakerManagerFv(void) {
    if ((s8)lbl_8055DE40 == 0) {
        /* Lazily initialize singleton RemoteSpeakerManager and its speaker slots. */
        u8* end;
        u8* instance;
        u8* speaker;

        instance = lbl_804127A8;
        instance[0] = 0;
        speaker = instance + 0x38;
        end = instance + 0x2B8;
        do {
            initRemoteSpeaker(speaker);
            speaker += 0xA0;
        } while (speaker < end);

        *(s32*)(instance + 0x64) = 0;
        *(s32*)(instance + 0x104) = 1;
        *(s32*)(instance + 0x1A4) = 2;
        *(s32*)(instance + 0x244) = 3;
        lbl_8055DE40 = 1;
    }
    return lbl_804127A8;
}

void nw4hbm::snd::detail::RemoteSpeakerManager::Setup() {
    u8* p;
    s32 i;
    if (((u8*)this)[0] == 0) {
        p = (u8*)this + 0x38;
        i = 0;
        do {
            resetRemoteSpeaker(p);
            i++;
            p += 0xA0;
        } while (i < 4);
        OSCreateAlarm((u8*)this + 8);
        u64 time = OSGetTime();
        u32 ticks = *(volatile u32*)0x800000F8;
        u32 q = (ticks >> 2) / 125000;
        u32 period = q * 0x0065B9AB;
        u32 interval = period / 8000;
        OSSetPeriodicAlarm((u8*)this + 8, q, (u32)(time >> 32), (u32)time,
                           0, interval, (void*)fn_800EEBA8);
        ((u8*)this)[0] = 1;
    }
}

#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv
extern "C" int Setup__Q46nw4hbm3snd6detail9SeqPlayerFPQ46nw4hbm3snd6detail17SeqTrackAllocatorUliPQ46nw4hbm3snd6detail14NoteOnCallback(void *self, void *allocator, u32 mask, s32 param, void *callback) {
    struct Allocator {
        virtual void unused0();
        virtual void *AllocTrack(void *);
        virtual void FreeTrack(void *);
    };
    void *player = self;
    const char *file = (const char *)lbl_80323B28;
    u32 level = OSDisableInterrupts();
    if (*(u8 *)((u8 *)player + 0x15) != 0) {
        u32 temp = OSDisableInterrupts();
        s32 state;
        if (*(u8 *)((u8 *)player + 0x17) != 0) {
            if (player == 0)
                Panic__Q26nw4hbm2dbFPCciPCce((const char *)sLinkListFileName, 0x233, (const char *)sPointerNullMsg);
            Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode((void *)lbl_80412A6C, (u8 *)player + 0x100);
        }
        if (*(u8 *)((u8 *)player + 0x15) != 0) {
            state = (s32)player;
            if (player != 0) state += 8;
            void *manager = GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv();
            UnregisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(manager, (void *)state);
        }
        OSRestoreInterrupts(temp);
        u8 *entry = (u8 *)player;
        state = 0;
        temp = 0;
        s32 valid;
        void *seq;
        do {
            valid = 0;
            if (state >= 0 && state < 16) valid = 1;
            if (valid == 0)
                Panic__Q26nw4hbm2dbFPCciPCce(file, 0x2FD, file + 0x14, state, 0, 16);
            seq = state > 15 ? (void *)temp : *(void **)(entry + 0x9C);
            if (seq != 0) {
                Close__Q46nw4hbm3snd6detail8SeqTrackFv(seq);
                void *manager = *(void **)((u8 *)player + 0x98);
                ((Allocator *)manager)->FreeTrack(*(void **)(entry + 0x9C));
                *(void **)(entry + 0x9C) = (void *)temp;
            }
            ++state;
            entry += 4;
        } while (state < 16);
        *(u8 *)((u8 *)player + 0x15) = 0;
    }
    SeqPlayer_InitParam(player, param, callback);
    {
        u32 bits = mask;
        s32 ok = 1;
        u8 *entry = (u8 *)player;
        s32 idx = 0;
        while (bits != 0) {
            if (bits & 1) {
                void *track = ((Allocator *)allocator)->AllocTrack(player);
                if (track == 0) {
                    ok = 0;
                    break;
                }
                if (idx <= 15) {
                    *(void **)(entry + 0x9C) = track;
                    SetSustain__Q46nw4hbm3snd6detail12EnvGeneratorFi_800F0E9C(track, idx);
                }
            }
            bits >>= 1;
            entry += 4;
            idx++;
        }
        if (ok == 0) {
            idx = 0;
            while (mask != 0) {
                if (mask & 1) {
                    void *track = idx > 15 ? (void *)0 : *(void **)((u8 *)player + 0x9C);
                    if (track != 0) ((Allocator *)allocator)->FreeTrack(track);
                }
                mask >>= 1;
                player = (u8 *)player + 4;
                idx++;
            }
            Warning__Q26nw4hbm2dbFPCciPCce(file, 0xC6, file + 0x54);
            OSRestoreInterrupts(level);
            return 1;
        }
    }
    {
        s32 reg = (s32)player;
        if (player != 0) reg += 8;
        void *manager = GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv();
        RegisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(manager, (void *)reg);
    }
    *(void **)((u8 *)player + 0x98) = allocator;
    *(u8 *)((u8 *)player + 0x15) = 1;
    OSRestoreInterrupts(level);
    return 0;
}
#pragma pop

extern "C" u64 OSGetTime(void);
extern "C" void OSSetPeriodicAlarm(void*, u32, u32, u32, u32, u32, void*);
extern "C" void resetRemoteSpeaker(void*);
extern "C" void fn_800EEBA8(void*, u64, u64);
/* Cancel the OS alarm at offset 8 if active, then clear the active flag. */
extern "C" void shutdownRemoteSpeakerManager(u8 *alarmOwner) {
    if (alarmOwner[0] != 0) {
        OSCancelAlarm(alarmOwner + 8);
        alarmOwner[0] = 0;
    }
}

extern "C" s32 AXRmtGetSamplesLeft(void);
extern "C" s32 AXRmtGetSamples(s32, void*, s32);
extern "C" void AXRmtAdvancePtr(s32);
extern "C" void* fn_800EE5E8(void*, void*);
#pragma push
#pragma scheduling on
#pragma use_lmw_stmw off
extern "C" void fn_800EEBA8(void* arg0, u64 unused1, u64 unused2) {
    extern u8 lbl_803238F8[];
    const char* message = (const char*)lbl_803238F8;
    u8 sampleBuffer[0x48];
    u8* state;
    u8* end;
    u8* channel;
    s32 i;

    if ((s8)lbl_8055DE40 == 0) {
        state = lbl_804127A8;
        state[0] = 0;
        channel = state + 0x38;
        end = state + 0x2B8;
        do { initRemoteSpeaker(channel); channel += 0xA0; } while (channel < end);
        *(s32*)(state + 0x64) = 0;
        *(s32*)(state + 0x104) = 1;
        *(s32*)(state + 0x1A4) = 2;
        *(s32*)(state + 0x244) = 3;
        lbl_8055DE40 = 1;
    }
    state = lbl_804127A8;
    if (state + 8 != (u8*)arg0)
        Panic__Q26nw4hbm2dbFPCciPCce(message, 0x8D, message + 0x6C);
    if (AXRmtGetSamplesLeft() >= 0x28) {
        channel = state + 0x38;
        i = 0;
        do {
            if (state[0x39] != 0) {
                if (AXRmtGetSamples(i, sampleBuffer, 0x28) != 0x28)
                    Warning__Q26nw4hbm2dbFPCciPCce(message, 0x9D, message + 0xAC);
                fn_800EE5E8(channel, sampleBuffer);
            }
            ++i;
            channel += 0xA0;
            state += 0xA0;
        } while (i < 4);
        AXRmtAdvancePtr(0x28);
    }
}
#pragma pop
extern "C" void* __ct__Q46nw4hbm3snd6detail13SeqFileReaderFPCv(void* self, const void* data) {
    const u8* bytes = (const u8*)data;
    const u8* file = (const u8*)lbl_803239C0;
    volatile const u16* sizeField;
    u32 magic;
    u32 size;
    u32 valid;
    *(void**)self = 0;
    *(void**)((u8*)self + 4) = 0;
    if (data == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char*)file, 0x47, (const char*)(file + 0xB4));
    magic = *(const u32*)bytes;
    if (magic != 0x52534551) Panic__Q26nw4hbm2dbFPCciPCce((const char*)file, 0x26, (const char*)(file + 0x10));
    magic = *(const u32*)bytes;
    if (magic != 0x52534551) {
        valid = 0;
        goto check_valid;
    }
    sizeField = (volatile const u16*)(bytes + 6);
    size = *sizeField;
    if (size < 0x100) Panic__Q26nw4hbm2dbFPCciPCce((const char*)file, 0x2E, (const char*)(file + 0x5C));
    size = *sizeField;
    if (size < 0x100) {
        valid = 0;
        goto check_valid;
    }
    if (size > 0x100) Panic__Q26nw4hbm2dbFPCciPCce((const char*)file, 0x34, (const char*)(file + 0x5C));
    size = *sizeField;
    valid = (~(size & ~0x100u) - ((0x100u - size) >> 1)) >> 31;
check_valid:
    if (valid == 0) return self;
    *(void**)self = (void*)data;
    *(void**)((u8*)self + 4) = (void*)(*(const u32*)(bytes + 0x10) + (u32)bytes);
    if (*(const u32*)*(void**)((u8*)self + 4) != 0x44415441) Panic__Q26nw4hbm2dbFPCciPCce((const char*)file, 0x50, (const char*)(file + 0xE0));
    return self;
}

/* Return the base address of the sequence data in the referenced sequence file. */
void *nw4hbm::snd::detail::SeqFileReader::GetBaseAddress() const {
    const u8 *reader = (const u8 *)this;
    if (*(u32 *)reader == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_803239C0, 0x5E,
                                     (const char *)lbl_80323AF8);
    }
    u8 *header = *(u8 **)(reader + 4);
    return (void *)(*(u32 *)(header + 8) + (u32)header);
}

extern "C" void OSCancelAlarm(void *);
/* Construct a nw4hbm::snd::detail::SeqPlayer: install its primary and secondary
 * vtables and clear its state, registration flag and link-list node. */
extern "C" void constructSeqPlayer(void *arg0) {
    u8 *player = (u8 *)arg0;
    *(s32 *)(player + 4) = -1;
    *(s32 *)(player + 8) = 0;
    *(s32 *)(player + 0xC) = 0;
    *(u8 **)player = sSeqPlayerVtable;
    *(u8 **)(player + 0x10) = sSeqPlayerVtable + 0x98;
    player[0x15] = 0;
    *(s32 *)(player + 0x100) = 0;
    *(s32 *)(player + 0x104) = 0;
}

extern "C" s32 deleteObjectIfDeleting12(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668((void *)object);
    }
    return object;
}

#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv
extern "C" void *__dt__Q46nw4hbm3snd6detail9SeqPlayerFv(void *self, s32 freeFlag) {
    extern u8 lbl_80323B28[];
    extern u8 lbl_80323B3C[];
    struct Manager {
        virtual void method0();
        virtual void method1();
        virtual void RemoveTrack(void *);
    };
    /* Destroys a SeqPlayer: installs its vtables, unlinks it from the player list
       and dispose callbacks, closes its 16 tracks, then frees it if freeFlag>0. */
    register void *seqPlayer = self;
    register int index;
    register u32 zero;
    struct { u32 value; } interrupt;
    u32 &irqLevel = interrupt.value;

    if (seqPlayer != 0) {
        register void *mainVtable = lbl_80323E98;
        register void *subVtable = (u8 *)mainVtable + 0x98;
        *(void **)seqPlayer = mainVtable;
        *(void **)((u8 *)seqPlayer + 0x10) = subVtable;

        if (*((u8 *)seqPlayer + 0x15) != 0) {
            irqLevel = OSDisableInterrupts();
            if (*((u8 *)seqPlayer + 0x17) != 0) {
                if (seqPlayer == 0)
                    Panic__Q26nw4hbm2dbFPCciPCce((const char *)sLinkListFileName, 0x233,
                                                  (const char *)sPointerNullMsg);
                Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(
                    (void *)lbl_80412A6C, (u8 *)seqPlayer + 0x100);
            }
            if (*((u8 *)seqPlayer + 0x15) != 0) {
                index = (s32)seqPlayer;
                if (index != 0)
                    index += 8;
                void *callbackManager = GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv();
                UnregisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(
                    callbackManager, (void *)index);
            }
            OSRestoreInterrupts(irqLevel);

            register void *slotCursor = seqPlayer;
            index = 0;
            zero = 0;
            do {
                int inRange = 0;
                if (index >= 0 && index < 16)
                    inRange = 1;
                if (inRange == 0)
                    Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80323B28, 0x2FD,
                                                  (const char *)lbl_80323B3C, index, 0, 16);
                void *track;
                if (index > 15)
                    track = (void *)zero;
                else
                    track = *(void **)((u8 *)slotCursor + 0x9C);
                if (track != 0) {
                    Close__Q46nw4hbm3snd6detail8SeqTrackFv(track);
                    void *trackManager = *(void **)((u8 *)seqPlayer + 0x98);
                    ((Manager *)trackManager)->RemoveTrack(*(void **)((u8 *)slotCursor + 0x9C));
                    *(void **)((u8 *)slotCursor + 0x9C) = (void *)zero;
                }
                ++index;
                slotCursor = (u8 *)slotCursor + 4;
            } while (index < 16);
            *((u8 *)seqPlayer + 0x15) = 0;
        }

        if (freeFlag > 0)
            fn_80128668(seqPlayer);
    }
    return seqPlayer;
}
#pragma dont_inline reset
#pragma pop

extern f32 lbl_80561068;
extern "C" void SeqPlayer_InitParam(void *self, s32 arg, void *callback) {
    register f32 zeroValue = lbl_8056106C;
    register f32 baseValue = lbl_80561068;
    u8 *p = (u8 *)self;
    s32 i;

    p[0x16] = 0; p[0x17] = 0;
    p[0x18] = 0; p[0x19] = 0;
    p[0x14] = 0;
    *(f32 *)(p + 0x84) = baseValue;
    *(u16 *)(p + 0x88) = 0x1A0;
    *(f32 *)(p + 0x1C) = baseValue; *(f32 *)(p + 0x34) = baseValue;
    *(f32 *)(p + 0x20) = zeroValue; *(f32 *)(p + 0x24) = zeroValue;
    *(f32 *)(p + 0x2C) = zeroValue; *(f32 *)(p + 0x30) = zeroValue;
    *(f32 *)(p + 0x28) = baseValue;
    *(f32 *)(p + 0x38) = zeroValue; *(u32 *)(p + 0x3C) = 1;
    *(f32 *)(p + 0x44) = zeroValue; *(f32 *)(p + 0x40) = baseValue;
    *(f32 *)(p + 0x48) = zeroValue; *(f32 *)(p + 0x4C) = zeroValue;
    *(f32 *)(p + 0x50) = zeroValue; *(f32 *)(p + 0x64) = zeroValue;
    *(f32 *)(p + 0x74) = zeroValue; *(f32 *)(p + 0x68) = zeroValue;
    *(f32 *)(p + 0x78) = zeroValue; *(f32 *)(p + 0x6C) = zeroValue;
    *(f32 *)(p + 0x7C) = zeroValue; *(f32 *)(p + 0x70) = zeroValue;
    *(f32 *)(p + 0x80) = zeroValue;
    *(u32 *)(p + 0xFC) = 0;
    *(s32 *)(p + 0x8C) = arg;
    *(u16 *)(p + 0x92) = 0x78;
    p[0x90] = 0x7F; p[0x91] = 0x40;
    *(void **)(p + 0x94) = callback;
    for (i = 0; i < 16; ++i)
        *(s16 *)(p + 0xDC + i * 2) = -1;
    for (i = 0; i < 16; ++i)
        *(u32 *)(p + 0x9C + i * 4) = 0;
}

extern "C" void SetSeqData__Q46nw4hbm3snd6detail9SeqPlayerFPCvl(void *player, const void *seqData, s32 seqDataSize) {
    /* Set the sequence data buffer for this player's first track. Panics if the track is missing. */
    void *track = *(void **)((u8 *)player + 0x9C);

    if (track == NULL) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80323B28, 0xE0, (const char *)lbl_80323B94);
    }

    if (seqData != NULL) {
        fn_800F1080(track, seqData, seqDataSize);
    }

    *(u8 *)((u8 *)player + 0x16) = 1;
}

extern "C" int Start__Q46nw4hbm3snd6detail9SeqPlayerFv(void* player) {
    /* Start this seq player if prepared (+0x16): insert its list node (+0x100)
     * at the front of the seq player list (lbl_80412A6C), snapshot the
     * EmissionManager tick (+0x6C32) to +0x14, and mark the player started
     * (+0x17). Returns 1 on success, 0 if not prepared. */
    if (*((unsigned char*)player + 0x16) == 0)
        return 0;
    register char* iterator = (char*)lbl_80412A6C + 4;
    if (player == 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char*)sLinkListFileName, 0x233, (const char*)sPointerNullMsg);
    char* slot = iterator;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(lbl_80412A6C, (void**)&slot, (char*)player + 0x100);
    *((unsigned char*)player + 0x14) = *((unsigned char*)Instance__15EmissionManagerFv() + 0x6C32);
    *((unsigned char*)player + 0x17) = 1;
    return 1;
}

extern "C" void Close__Q46nw4hbm3snd6detail8SeqTrackFv(void*);
#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv
extern "C" void Stop__Q46nw4hbm3snd6detail9SeqPlayerFv(void* self) {
    extern u8 lbl_80323B28[], lbl_80323B3C[];
    struct Manager {
        virtual void method0();
        virtual void method1();
        virtual void RemoveTrack(void*);
    };
    /* Stops an active sequence player: unlinks it from the player list and
       dispose callbacks, closes all 16 of its tracks, then marks it inactive. */
    register void* seqPlayer = self;
    register s32 index;
    struct { u32 value; } interrupt;
    u32& irqLevel = interrupt.value;
    if (*(u8*)((u8*)seqPlayer + 0x15) == 0) return;
    irqLevel = OSDisableInterrupts();
    if (*(u8*)((u8*)seqPlayer + 0x17) != 0) {
        if (seqPlayer == 0)
            Panic__Q26nw4hbm2dbFPCciPCce((const char*)sLinkListFileName, 0x233, (const char*)sPointerNullMsg);
        Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode((void*)lbl_80412A6C, (u8*)seqPlayer + 0x100);
    }
    if (*(u8*)((u8*)seqPlayer + 0x15) != 0) {
        index = (s32)seqPlayer;
        if (index != 0) index += 8;
        void* callbackManager = GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv();
        UnregisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(callbackManager, (void*)index);
    }
    OSRestoreInterrupts(irqLevel);
    index = 0;
    register u8* slotCursor = (u8*)seqPlayer;
    register s32 zero = 0;
    s32 inRange;
    void* track;
    do {
        inRange = 0;
        if (index >= 0 && index < 16) inRange = 1;
        if (inRange == 0)
            Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80323B28, 0x2FD, (const char*)lbl_80323B3C, index, 0, 16);
        track = index > 15 ? (void*)zero : *(void**)(slotCursor + 0x9C);
        if (track != 0) {
            Close__Q46nw4hbm3snd6detail8SeqTrackFv(track);
            void* trackManager = *(void**)((u8*)seqPlayer + 0x98);
            ((Manager*)trackManager)->RemoveTrack(*(void**)(slotCursor + 0x9C));
            *(void**)(slotCursor + 0x9C) = (void*)zero;
        }
        ++index;
        slotCursor += 4;
    } while (index < 16);
    *(u8*)((u8*)seqPlayer + 0x15) = 0;
}
#pragma pop
extern u8 lbl_80323B28[], lbl_80323C14[], lbl_80323BEC[];
extern u8 sLinkListFileName[], sPointerNullMsg[];
#pragma push
#pragma small_data off
extern u8 lbl_80412A6C[];
#pragma pop
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char*, int, const char*, ...);
extern "C" void OSRestoreInterrupts(u32);
extern "C" void PauseAllChannel__Q46nw4hbm3snd6detail8SeqTrackFb(void*, bool);
extern "C" void Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(void*, void*, void*);
extern "C" void* Instance__15EmissionManagerFv(void);
extern "C" void Pause__Q46nw4hbm3snd6detail9SeqPlayerFb(void* self, bool pause) {
    /* Pause or unpause the sequence player: store the pause flag and pause all 16 track slots. */
    u32 level;
    int i;
    level = OSDisableInterrupts();
    *(u8*)((u8*)self + 0x18) = pause;
    for (i = 0; i < 16; i++, self = (char*)self + 4) {
        void* track;
        if (i > 15) {
            track = 0;
        } else {
            track = *(void**)((char*)self + 0x9c);
        }
        if (track != 0) {
            PauseAllChannel__Q46nw4hbm3snd6detail8SeqTrackFb(track, pause);
        }
    }
    OSRestoreInterrupts(level);
}

void nw4hbm::snd::detail::SeqPlayer::SetVolume(float volume) {
    /* Set the sequence player's volume (offset 0x1C), asserting it is non-negative. */
    if (!(volume >= 0.0f)) Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80323B28, 0x15d, (const char*)lbl_80323BEC);
    u32 interruptLevel = OSDisableInterrupts();
    *(float*)((unsigned char*)this + 0x1c) = volume;
    OSRestoreInterrupts(interruptLevel);
}

extern "C" void SetVolume__Q46nw4hbm3snd6detail9SeqPlayerFf_800EF804(void* self, float volume) {
    /* Sets the sequence player's pitch (offset 0x34), asserting it is non-negative. */
    if (!(volume >= 0.0f)) Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80323B28, 0x164, (const char*)lbl_80323C14);
    unsigned int interruptLevel = OSDisableInterrupts();
    *(float*)((unsigned char*)self + 0x34) = volume;
    OSRestoreInterrupts(interruptLevel);
}

extern "C" void setVolumeAtomic(void* object, f32 value) {
    /* Set the float field at offset 0x20 of object with interrupts disabled. */
    u32 level = OSDisableInterrupts();
    *(f32*)((u8*)object + 0x20) = value;
    OSRestoreInterrupts(level);
}

extern "C" void setSeqPlayerParam0x24Atomic(void* object, f32 value) {
    /* Set the SeqPlayer float parameter at offset 0x24 with interrupts disabled. */
    u32 level = OSDisableInterrupts();
    *(f32*)((u8*)object + 0x24) = value;
    OSRestoreInterrupts(level);
}

extern "C" void setSurroundPan2Atomic(void* object, f32 value) {
    /* Set the float field at offset 0x2C of object with interrupts disabled. */
    u32 level = OSDisableInterrupts();
    *(f32*)((u8*)object + 0x2C) = value;
    OSRestoreInterrupts(level);
}

extern "C" void setSurroundPan2(void* object, f32 value) {
    /* Set the float field at offset 0x30 of object with interrupts disabled. */
    OSDisableInterrupts();
    *(f32*)((u8*)object + 0x30) = value;
    ((void (*)(void))OSRestoreInterrupts)();
}

extern "C" void setField38Atomic(void* object, f32 value) {
    /* Set the float field at offset 0x38 of object with interrupts disabled. */
    OSDisableInterrupts();
    *(f32*)((u8*)object + 0x38) = value;
    ((void (*)(void))OSRestoreInterrupts)();
}

extern "C" void setSeqPlayerParam0x40Atomic(void* object, f32 value) {
    /* Set the float field at offset 0x40 of object with interrupts disabled. */
    u32 level;
    level = OSDisableInterrupts();
    *(f32*)((u8*)object + 0x40) = value;
    OSRestoreInterrupts(level);
}

/* Returns the f32 field at offset 0x40 of a sequence player (the value set by setSeqPlayerParam0x40Atomic). */
extern "C" f32 getSeqPlayerField40(void* seqPlayer) {
    return *(f32*)((u8*)seqPlayer + 0x40);
}

extern "C" void setSeqPlayerParam0x44Atomic(void* object, f32 value) {
    /* Set the float field at offset 0x44 of object with interrupts disabled. */
    u32 level;
    level = OSDisableInterrupts();
    *(f32*)((u8*)object + 0x44) = value;
    OSRestoreInterrupts(level);
}

/* Returns the f32 field at offset 0x44 of a sequence player (the value set by setSeqPlayerParam0x44Atomic). */
extern "C" f32 getSeqPlayerField44(void* seqPlayer) {
    return *(f32*)((u8*)seqPlayer + 0x44);
}

extern "C" void SetFxSend__Q46nw4hbm3snd6detail9SeqPlayerFQ36nw4hbm3snd6AuxBusf(void* self, s32 bus, f32 send) {
    /* Set this sequence player's FX send level for the given aux bus (0-2), with range check, under interrupt-disabled section. */
    s32 isValidBus = 0;
    if (bus >= 0 && bus < 3) isValidBus = 1;
    if (isValidBus == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80323B28, 0x1ad, (const char*)lbl_80323C3C, bus, 0, 3);
    u32 interruptLevel = OSDisableInterrupts();
    *(f32*)((u8*)self + 0x48 + bus * 4) = send;
    OSRestoreInterrupts(interruptLevel);
}

extern "C" f32 GetFxSend__Q46nw4hbm3snd6detail9SeqPlayerCFQ36nw4hbm3snd6AuxBus(void* self, s32 bus) {
    s32 isValid = 0;
    /* Return the FX send amount for the given auxiliary bus, asserting the bus index is in range. */
    if (bus >= 0 && bus < 3) {
        isValid = 1;
    }
    if (isValid == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80323B28, 0x1B4, (const char*)lbl_80323C3C, bus, 0, 3);
    }
    return *(f32*)((u8*)self + (bus * 4) + 0x48);
}

#pragma push
#pragma small_data off
#pragma pop
extern "C" void setSeqPlayerParam0x3CAtomic(void* obj, s32 value) {
    /* Set the s32 field at offset 0x3C under interrupt disable. */
    u32 interruptLevel = OSDisableInterrupts();
    *(s32*)&((u8*)obj)[0x3C] = value;
    OSRestoreInterrupts(interruptLevel);
}

#pragma push
#pragma small_data off
extern u8 lbl_80323B28[];
extern u8 lbl_80323C74[];
extern u8 lbl_80323C3C[];
                         
#pragma pop
extern "C" s32 getSeqPlayerField3C(void* seqPlayer) {
    /* Return the sequence player's interrupt-protected s32 field at +0x3C (the value written by setSeqPlayerParam0x3CAtomic). */
    return *(s32*)&((u8*)seqPlayer)[0x3C];
}

#pragma push
#pragma small_data off
#pragma pop
/* Set an FX send value for an aux bus on the sequence player (index 0-3). */
extern "C" void SetFxSend__Q46nw4hbm3snd6detail9SeqPlayerFQ36nw4hbm3snd6AuxBusf_800EFBB4(
    void* seqPlayer, s32 auxBus, f32 send) {
    s32 bus = auxBus;
    f32 value = send;
    BOOL isValidBus = 0;

    if (bus >= 0 && bus < 4) {
        isValidBus = 1;
    }

    if (isValidBus == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80323B28, 0x1C6,
                                     (const char*)lbl_80323C74, bus, 0, 4);
    }

    {
        u32 interruptLevel = OSDisableInterrupts();
        ((f32*)((u8*)seqPlayer + 0x54))[bus] = value;
        OSRestoreInterrupts(interruptLevel);
    }
}
#pragma push
#pragma small_data off
#pragma pop
extern "C" f32 GetFxSend__Q46nw4hbm3snd6detail9SeqPlayerCFQ36nw4hbm3snd6AuxBus_800EFC50(
    void* self, s32 bus) {
    /* nw4hbm::snd::detail::SeqPlayer::GetFxSend(AuxBus) const: return FX send level for bus 0..3
       (stored at self+0x54), panicking if out of range. Strings: lbl_80323B28="snd_SeqPlayer.cpp",
       lbl_80323C74="remoteIndex is out of bounds...". */
    s32 auxBusIndex = bus;
    BOOL isValidBus = 0;

    if (auxBusIndex >= 0 && auxBusIndex < 4) {
        isValidBus = 1;
    }

    if (isValidBus == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80323B28, 0x1CD,
                                     (const char*)lbl_80323C74, auxBusIndex, 0, 4);
    }

    return ((f32*)((u8*)self + 0x54))[auxBusIndex];
}

extern "C" s32 fn_800F1080(void*, const void*, s32);
extern u8 lbl_80323B94[];
extern "C" void SetFxSend__Q46nw4hbm3snd6detail9SeqPlayerFQ36nw4hbm3snd6AuxBusf_800EFCD8(void* self, s32 bus, f32 send) {
    /* Set this sequence player's FX send level for an aux bus, with interrupt-safe update. */
    s32 valid = 0;
    if (bus >= 0 && bus < 4) valid = 1;
    if (valid == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80323B28, 0x1d3, (const char*)lbl_80323C74, bus, 0, 4);
    u32 level = OSDisableInterrupts();
    *(f32*)((u8*)self + 0x64 + bus * 4) = send;
    OSRestoreInterrupts(level);
}

extern "C" f32 GetFxSend__Q46nw4hbm3snd6detail9SeqPlayerCFQ36nw4hbm3snd6AuxBus_800EFD74(const void *seqPlayer, s32 auxBus) {
    /* Get this sequence player's FX send level for an aux bus (0-3), panicking if out of range. */
    s32 isValidBus = 0;
    if (auxBus >= 0 && auxBus < 4) isValidBus = 1;
    if (isValidBus == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80323B28, 0x1da, (const char *)lbl_80323C74, auxBus, 0, 4);
    return *(f32*)((const u8 *)seqPlayer + 0x64 + auxBus * 4);
}

/* Set the third FX send value for an aux bus on the sequence player (index 0-3). */
extern "C" void SetFxSend__Q46nw4hbm3snd6detail9SeqPlayerFQ36nw4hbm3snd6AuxBusf_800EFDFC(void* seqPlayer, s32 auxBus, f32 send) {
    s32 isValidBus = 0;
    if (auxBus >= 0 && auxBus < 4) isValidBus = 1;
    if (isValidBus == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80323B28, 0x1e0, (const char*)lbl_80323C74, auxBus, 0, 4);
    u32 interruptLevel = OSDisableInterrupts();
    *(f32*)((u8*)seqPlayer + 0x74 + auxBus * 4) = send;
    OSRestoreInterrupts(interruptLevel);
}

extern "C" f32 GetFxSend__Q46nw4hbm3snd6detail9SeqPlayerCFQ36nw4hbm3snd6AuxBus_800EFE98(void* self, s32 bus) {
    /* nw4hbm::snd::detail::SeqPlayer::GetFxSend(AuxBus) const: return FX send level for bus 0..3
       (stored at self+0x74), panicking if out of range. Strings: lbl_80323B28="snd_SeqPlayer.cpp",
       lbl_80323C74="remoteIndex is out of bounds...". */
    s32 isValidBus = 0;
    if (bus >= 0 && bus < 4) {
        isValidBus = 1;
    }
    if (isValidBus == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80323B28, 0x1E7, (const char*)lbl_80323C74, bus, 0, 4);
    }
    return *(f32*)((u8*)self + (bus * 4) + 0x74);
}

extern u8 lbl_80323CBC[];
extern "C" void SetChannelPriority__Q46nw4hbm3snd6detail9SeqPlayerFi(void *player, int priority) {
    /* Set the sequence player's channel priority (0-127), panicking if out of range. */
    int isValid = 0;
    if (priority >= 0 && priority <= 0x7F) {
        isValid = 1;
    }
    if (isValid == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80323B28,
                                     0x1EE,
                                     (const char *)lbl_80323CBC,
                                     priority, 0, 0x7F);
    }
    u32 interruptLevel = OSDisableInterrupts();
    *((u8 *)player + 0x91) = priority;
    OSRestoreInterrupts(interruptLevel);
}

extern "C" void InvalidateData__Q46nw4hbm3snd6detail9SeqPlayerFPCvPCv(void *player, const void *dataStart, const void *dataEnd) {
    extern u8 lbl_80323B28[], lbl_80323B3C[];
    extern u8 sLinkListFileName[], sPointerNullMsg[];
    extern u8 lbl_80412A6C[];
    struct Manager {
        virtual void m0();
        virtual void m1();
        virtual void RemoveTrack(void*);
    };
    register void* seqPlayer = player;
    register s32 index;
    struct { u32 value; } interrupt;
    u32& irqLevel = interrupt.value;
    struct { u32 value; } interrupt2;
    u32& level2 = interrupt2.value;
    void* track;
    s32 inRange;
    void* disposeCallbackManager;
    void** pTrackData;
    void* seqTrackManager;
    register u8* slotCursor;

    /* Stop this sequence player and close all of its tracks when any track's
       sequence data lies inside the memory range [dataStart, dataEnd]. */
    irqLevel = OSDisableInterrupts();
    if (*(u8*)((u8*)seqPlayer + 0x15) == 0) goto restore;
    for (index = 0; index < 16; index++) {
        u8* slot = (u8*)seqPlayer + index * 4;
        track = index > 15 ? 0 : *(void**)(slot + 0x9C);
        if (track != 0) {
            pTrackData = (void**)((u8*)track + 0x50);
            if ((const u8*)dataStart <= (u8*)pTrackData[0] && (u8*)pTrackData[0] <= (const u8*)dataEnd) {
                level2 = OSDisableInterrupts();
                if (*(u8*)((u8*)seqPlayer + 0x17) != 0) {
                    if (seqPlayer == 0)
                        Panic__Q26nw4hbm2dbFPCciPCce((const char*)sLinkListFileName, 0x233, (const char*)sPointerNullMsg);
                    Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode((void*)lbl_80412A6C, (u8*)seqPlayer + 0x100);
                }
                if (*(u8*)((u8*)seqPlayer + 0x15) != 0) {
                    index = (s32)seqPlayer;
                    if (index != 0) index += 8;
                    disposeCallbackManager = GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv();
                    UnregisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(disposeCallbackManager, (void*)index);
                }
                OSRestoreInterrupts(level2);
                index = 0;
                slotCursor = (u8*)seqPlayer;
                for (; index < 16; index++) {
                    inRange = 0;
                    if (index >= 0 && index < 16) inRange = 1;
                    if (inRange == 0)
                        Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80323B28, 0x2FD, (const char*)lbl_80323B3C, index, 0, 16);
                    track = index > 15 ? 0 : *(void**)(slotCursor + 0x9C);
                    if (track != 0) {
                        Close__Q46nw4hbm3snd6detail8SeqTrackFv(track);
                        seqTrackManager = *(void**)((u8*)seqPlayer + 0x98);
                        ((Manager*)seqTrackManager)->RemoveTrack(*(void**)(slotCursor + 0x9C));
                        *(void**)(slotCursor + 0x9C) = 0;
                    }
                    slotCursor += 4;
                }
                *(u8*)((u8*)seqPlayer + 0x15) = 0;
                goto restore;
            }
        }
    }
restore:
    OSRestoreInterrupts(irqLevel);
}

// Returns the SeqTrack pointer at trackNo from the player's 16-entry track array at +0x9C, or 0 if out of range.
extern "C" s32 getSeqPlayerTrack(s32 player, s32 trackNo) {
    if (trackNo > 0xF) {
        return 0;
    }
    return *(s32 *)(player + trackNo * 4 + 0x9C);
}

extern "C" void UpdateChannelLength__Q46nw4hbm3snd6detail8SeqTrackFv(void *);
extern "C" bool ParseNextTick__Q46nw4hbm3snd6detail8SeqTrackFb(void *, bool);
extern "C" void Close__Q46nw4hbm3snd6detail8SeqTrackFv(void *);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...);
#pragma use_lmw_stmw off
extern "C" bool ParseNextTick__Q46nw4hbm3snd6detail9SeqPlayerFb(void *self, bool arg) {
    // Advance each of the player's 16 sequencer tracks by one tick. If a track
    // reports it is finished, close it and ask the manager to remove it from the
    // slot. Returns false if any track parse fails.
    extern u8 lbl_80323B28[], lbl_80323B3C[]; // "snd_SeqPlayer.cpp", trackNo bounds message
    struct Manager {
        virtual void method0();
        virtual void method1();
        virtual void RemoveTrack(void *);
    };
    register void *player = self;
    register void *track;
    register char *slotPtr = (char *)player;
    register int parseFailed = 0;
    register int trackIndex = 0;
    register int zero = 0;
    int trackIndexValid;

    do {
        if (trackIndex > 15)
            track = (void *)zero;
        else
            track = *(void **)(slotPtr + 0x9C);
        if (track != 0) {
            UpdateChannelLength__Q46nw4hbm3snd6detail8SeqTrackFv(track);
            if (!ParseNextTick__Q46nw4hbm3snd6detail8SeqTrackFb(track, arg)) {
                parseFailed = 1;
            } else {
                trackIndexValid = 0;
                if (trackIndex >= 0 && trackIndex < 16)
                    trackIndexValid = 1;
                if (trackIndexValid == 0)
                    Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80323B28, 0x2FD, (const char *)lbl_80323B3C, trackIndex, 0, 16);
                if (trackIndex > 15)
                    track = (void *)zero;
                else
                    track = *(void **)(slotPtr + 0x9C);
                if (track != 0) {
                    Close__Q46nw4hbm3snd6detail8SeqTrackFv(track);
                    void *manager = *(void **)((char *)player + 0x98);
                    ((Manager *)manager)->RemoveTrack(*(void **)(slotPtr + 0x9C));
                    *(void **)(slotPtr + 0x9C) = (void *)zero;
                }
            }
        }
        ++trackIndex;
        slotPtr += 4;
    } while (trackIndex < 16);
    return parseFailed == 0;
}
#pragma use_lmw_stmw reset

extern "C" u8 lbl_80323DDC[];
extern "C" u8 lbl_80324024[];
extern "C" u8 lbl_80324000[];
extern "C" u8 lbl_80323E64[];
extern "C" s16 lbl_80412A78[];
extern "C" void fn_800F0360(void*);
extern "C" void Stop__Q46nw4hbm3snd6detail9SeqPlayerFv(void*);
/* Return pointer to a sequence player variable: local vars 0-15, global vars 16-31, else NULL. */
extern "C" s16* GetVariablePtr__Q46nw4hbm3snd6detail9SeqPlayerFi(void* this_, s32 varNo) {
    s32 index = varNo;
    s32 valid = 0;

    if (index >= 0 && index <= 0x20) {
        valid = 1;
    }

    if (!valid) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char*)lbl_80323B28, 0x380,
                                     (const char*)lbl_80323DDC, index, 0, 0x20);
    }

    if (index < 0x10) {
        return (s16*)((u8*)this_ + 0xDC + index * 2);
    }
    if (index < 0x20) {
        return &lbl_80412A78[index - 0x10];
    }
    return NULL;
}

#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv
extern "C" void fn_800F0360(void *self) {
    struct Manager {
        virtual void unused0();
        virtual void unused1();
        virtual void RemoveTrack(void *);
    };
    register void *player = self;
    register const char *file = (const char *)lbl_80323B28;
    register s32 i;
    if (*(u8 *)((u8 *)player + 0x15) == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(file, 0x398, file + 0x2F0);
    if (*(u8 *)((u8 *)player + 0x17) == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(file, 0x399, file + 0x314);
    if (*(u8 *)((u8 *)player + 0x15) != 0 && *(u8 *)((u8 *)player + 0x17) != 0) {
        if (*(u8 *)((u8 *)player + 0x18) == 0 && *(u8 *)((u8 *)player + 0x19) == 0 &&
            (*(u8 *)((u8 *)player + 0x14) != 0 || *((u8 *)Instance__15EmissionManagerFv() + 0x6C32) == 0)) {
            register s32 ticks = 0;
            while (*(u16 *)((u8 *)player + 0x88) >= 0x1A0) {
                ticks++;
                *(u16 *)((u8 *)player + 0x88) -= 0x1A0;
            }
            f32 tickDelta = *(u16 *)((u8 *)player + 0x92);
            tickDelta *= *(f32 *)((u8 *)player + 0x84);
            *(u16 *)((u8 *)player + 0x88) += (s32)tickDelta;
            while (ticks > 0) {
                if (ParseNextTick__Q46nw4hbm3snd6detail9SeqPlayerFb(player, true)) {
                    register s32 state;
                    register u32 temp = OSDisableInterrupts();
                    if (*(u8 *)((u8 *)player + 0x17) != 0) {
                        if (player == 0)
                            Panic__Q26nw4hbm2dbFPCciPCce((const char *)sLinkListFileName, 0x233, (const char *)sPointerNullMsg);
                        Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode((void *)lbl_80412A6C, (u8 *)player + 0x100);
                    }
                    if (*(u8 *)((u8 *)player + 0x15) != 0) {
                        state = (s32)player;
                        if (player != 0) state += 8;
                        void *manager = GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv();
                        UnregisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(manager, (void *)state);
                    }
                    OSRestoreInterrupts(temp);
                    register u8 *entry = (u8 *)player;
                    state = 0;
                    temp = 0;
                    s32 valid;
                    void *seq;
                    do {
                        valid = 0;
                        if (state >= 0 && state < 16) valid = 1;
                        if (valid == 0)
                            Panic__Q26nw4hbm2dbFPCciPCce(file, 0x2FD, file + 0x14, state, 0, 16);
                        seq = state > 15 ? (void *)temp : *(void **)(entry + 0x9C);
                        if (seq != 0) {
                            Close__Q46nw4hbm3snd6detail8SeqTrackFv(seq);
                            void *manager = *(void **)((u8 *)player + 0x98);
                            ((Manager *)manager)->RemoveTrack(*(void **)(entry + 0x9C));
                            *(void **)(entry + 0x9C) = (void *)temp;
                        }
                        ++state;
                        entry += 4;
                    } while (state < 16);
                    *(u8 *)((u8 *)player + 0x15) = 0;
                    break;
                }
                ticks--;
                *(s32 *)((u8 *)player + 0xFC) += 1;
            }
        }
        i = 0;
        do {
            void *seq = i > 15 ? (void *)0 : *(void **)((u8 *)player + 0x9C);
            if (seq != 0) UpdateChannelParam__Q46nw4hbm3snd6detail8SeqTrackFv(seq);
            i++;
            player = (u8 *)player + 4;
        } while (i < 16);
    }
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
extern "C" void UpdateAllPlayers__Q46nw4hbm3snd6detail9SeqPlayerFv(void) {
#define seqPlayerList lbl_80412A6C   /* nw4hbm::ut::LinkList of SeqPlayers */
#define linkListH lbl_80324024        /* "LinkList.h" */
#define nullPointerMsg lbl_80324000   /* "NW4HBM:Pointer must not be NULL (p)" */
    struct LinkListIter { void *node; };
    LinkListIter begin;                         /* LinkList::GetBeginIter() */
    begin.node = *(void**)&seqPlayerList[0x04]; /* the list's first node */
    LinkListIter it = begin;
    /* Walk the global SeqPlayer list and update each player; the list's own node ends the walk. */
    while (it.node != (void*)&seqPlayerList[0x04]) {
        void* node = it.node;
        it.node = *(void**)it.node;             /* ++it */
        if (node == 0) {                        /* *it */
            Panic__Q26nw4hbm2dbFPCciPCce((const char*)linkListH, 0x23D,
                                         (const char*)nullPointerMsg);
        }
        fn_800F0360(&((u8*)node)[-0x100]);      /* that player (node at +0x100) */
    }
#undef seqPlayerList
#undef linkListH
#undef nullPointerMsg
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
#pragma opt_lifetimes off
/* Stop every SeqPlayer in the global sPlayerList, then assert the list is empty.
 * Each list node sits at +0x100 inside its player object. */
extern "C" void StopAllPlayers__Q46nw4hbm3snd6detail9SeqPlayerFv(void) {
    class PlayerVTable {
    public:
        virtual void Dummy0();
        virtual void Dummy1();
        virtual void Stop();
    };
    #define seqPlayerList lbl_80412A6C      /* nw4hbm::ut::LinkList sPlayerList */
    #define linkListH lbl_80324024          /* "LinkList.h" */
    #define nullPointerMsg lbl_80324000     /* "NW4HBM:Pointer must not be NULL (p)" */
    #define seqPlayerCpp lbl_80323B28       /* "snd_SeqPlayer.cpp" */
    #define listNotEmptyMsg lbl_80323E64    /* "NW4HBM:Failed assertion sPlayerList.IsEmpty()" */
    struct LinkListIter { void *node; };
    LinkListIter begin;                          /* LinkList::GetBeginIter() */
    begin.node = *(void**)&seqPlayerList[0x04];  /* the list's first node */
    LinkListIter it = begin;
    /* The list's own node at +0x04 ends the walk. Keeping it through a reference
     * avoids tying the list base to a callee-saved register across the loop. */
    struct EndWrap { void* e; } sentinel;
    sentinel.e = (void*)&seqPlayerList[0x04];
    void*& end = sentinel.e;
    while (it.node != end) {
        void* node = it.node;
        it.node = *(void**)it.node;              /* ++it */
        if (node == 0)                           /* *it */
            Panic__Q26nw4hbm2dbFPCciPCce((const char*)linkListH, 0x23D, (const char*)nullPointerMsg);
        ((PlayerVTable*)((u8*)node - 0x100))->Stop(); /* player at +0x100 */
    }
    if (*(s32*)&seqPlayerList[0] != 0)           /* !sPlayerList.IsEmpty() */
        Panic__Q26nw4hbm2dbFPCciPCce((const char*)seqPlayerCpp, 0x3D7, (const char*)listNotEmptyMsg);
    #undef seqPlayerList
    #undef linkListH
    #undef nullPointerMsg
    #undef seqPlayerCpp
    #undef listNotEmptyMsg
}
#pragma pop
/* Forward an event to the virtual callback stored at +0x94 on this player,
 * passing the player and the two event arguments. */
extern "C" void seqPlayerNoteOn(void *player, s32 arg1, s32 arg2) {
    class Callback {
    public:
        virtual void f0();
        virtual void invoke(void *, s32, s32);
    };
    Callback *callback = *(Callback **)((u8 *)player + 0x94);
    callback->invoke(player, arg1, arg2);
}

/* Intentional no-op (compiles to a bare return): a do-nothing default/virtual hook in the sound library. */
extern "C" void seqPlayerEmptyHook(void) {
    return;
}

  extern "C" s16* GetVariablePtr__Q46nw4hbm3snd6detail8SeqTrackFi(void* this_, s32 index);

  extern u8 lbl_803231D8[];
extern "C" s32 soundArchiveReadFilePos(void *, u32, s32, s32 *);
extern "C" s32 soundArchiveReadGroupInfo(void *, s32, void *);
extern "C" s32 soundArchiveReadGroupItemInfo(void *, s32, s32, void *);
extern "C" void *memcpy(void *, const void *, u32);
