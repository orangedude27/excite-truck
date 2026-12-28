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
extern u8 lbl_80322B80[], lbl_80322C50[], sSustainOutOfBoundsMsg[];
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
extern u8 sMmlParserFile[];
struct MmlParserStrPool { u8 file[0x18]; u8 trackNull[0x28]; u8 playerNull[0x2c]; u8 more[0x80]; };
extern u8 sSeqPlayerFile[];
extern u8 lbl_80323B94[];
extern "C" u32 nextSndRandom(void);
extern u8 sVolumeAssertMsg[];
extern u8 sPitchAssertMsg[];
extern u8 sBusOutOfBoundsMsg[];
extern u8 sLinkListFileName[];
extern u8 sPointerNullMsg[];
#pragma push
#pragma small_data off
extern u8 lbl_80412A6C[];
#pragma pop

extern "C" void PauseAllChannel__Q46nw4hbm3snd6detail8SeqTrackFb(void*, bool);
extern "C" void* GetInstance__Q46nw4hbm3snd6detail9AxManagerFv(void);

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
extern u8 sSeqFileFile[];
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

extern "C" void* GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv(void);


extern "C" void* __dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_800EAF54(
    void* this_, s32 deleteFlag);


#pragma push
#pragma use_lmw_stmw off

#pragma pop
#pragma push
#pragma use_lmw_stmw off

#pragma pop

extern f32 lbl_80560FE8;
extern f32 lbl_80560FEC;
extern f32 lbl_80560FF0;
extern f32 lbl_80560FF4;
extern u8 lbl_802F4B90[];
extern "C" void DVDClose(void*);
extern "C" f32 CalcVolumeRatio__Q46nw4hbm3snd6detail4UtilFf(f32);

extern const f32 lbl_80560FF8;
extern const s16 lbl_802F4A90[];
extern u8 lbl_80322B98[];

extern u8 lbl_80322BD4[];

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

extern const char lbl_80322CD0[];
extern const char lbl_80322CF4[];
extern const char lbl_80322D30[];
extern const char lbl_80322D54[];
extern void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...);
#pragma push
#pragma use_lmw_stmw off

#pragma pop

static inline void *FrameHeapDestroy_GetBack(FrameHeapDestroyView *state, FrameHeapDestroyListView *head) {
    if (state->count == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_8032301C, 0x1FB, (const char *)lbl_80322FF8);
    }
    return head->tail;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void *__dt__Q46nw4hbm3snd6detail9FrameHeapFv(void *self, s32 flag);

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

#pragma dont_inline on
#pragma push
#pragma small_data on

#pragma pop
#pragma dont_inline reset

extern const s8 lbl_802F4D90[];
extern const char lbl_803230A0[], lbl_803230AC[];
extern const f32 lbl_80561030, lbl_80561034, lbl_80561038;
extern void Panic__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *, ...);

extern "C" void *deleteMemorySoundArchiveElement(void *, unsigned int);

#pragma push
#pragma opt_common_subs off

#pragma pop
extern "C" void resetSoundArchiveState(void *);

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

extern u8 sSndMemorySoundArchiveCpp[];
extern u8 sCannotOpenExtStreamMsg[];
extern "C" void Warning__Q26nw4hbm2dbFPCciPCce(const char* file, int line, const char* fmt, ...);

extern u8 lbl_803231C0[];

extern u32 lbl_8055DEA0;

#pragma dont_inline on

#pragma dont_inline off

#pragma push
#pragma small_data off
#pragma pop

#pragma push
#pragma small_data off
#pragma pop

extern "C" void InvalidateData__Q46nw4hbm3snd6detail9SeqPlayerFPCvPCv(void* this_, const void* arg1, const void* arg2);

using namespace nw4hbm::snd::detail;
#pragma use_lmw_stmw off
int MmlParser::Parse(MmlSeqTrack *track, bool doNoteOn) const
{
  const char *str = (const char *) sMmlParserFile;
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
extern u8 sMmlPrintVarEnabled;      /* MmlParser: printvar enabled flag */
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

/* start of the snd_MmlParser.cpp string pool (sMmlParserFile) */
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
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)sMmlParserFile, 0x370, (const char *)sMmlParserFile + 0xC8, varNo, 0, 0x30);
    }
    if (varNo < 0x20) return GetVariablePtr__Q46nw4hbm3snd6detail9SeqPlayerFi(player, varNo);
    if (varNo < 0x30) return GetVariablePtr__Q46nw4hbm3snd6detail8SeqTrackFi(track, varNo - 0x20);
    return 0;
}

void MmlParser::CommandProc(MmlSeqTrack *track, u32 command, s32 arg1, s32 arg2) const
{
  register const char *str = (const char *) sMmlParserFile;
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
        if (sMmlPrintVarEnabled)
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
    const char *rbase = (const char*)::sMmlParserFile;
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
extern "C" void * __ct__Q46nw4hbm3snd6detail11MmlSeqTrackFv(void *this_);

#pragma pop

extern "C" void * __ct__Q46nw4hbm3snd6detail11MmlSeqTrackFv(void *);
extern "C" void *__ct__Q46nw4hbm3snd6detail11MmlSeqTrackFv(void *);

extern "C" void OSCreateAlarm(void*);
extern "C" void OSSetAlarmUserData(void*, void*);
extern "C" void* memset(void*, int, u32);
extern u8 lbl_80323770[];
extern u8 lbl_80323790[];
#pragma push
#pragma dont_inline on

#pragma pop

extern "C" void DestroyImpl__Q46nw4hbm3snd6detail8PoolImplFPvUl(void*);
extern "C" s32 NANDClose(void*);
extern "C" void Warning__Q26nw4hbm2dbFPCciPCce(const char*, int, const char*, ...);
extern "C" void resetSoundArchiveState(void*);
#pragma push
#pragma small_data off
extern u8 lbl_803237D0[];
extern u8 lbl_803237EC[];
#pragma pop

#pragma push
#pragma small_data off
#pragma pop

#pragma push
#pragma small_data off
#pragma pop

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
extern "C" void* initRemoteSpeaker(void* self);

extern "C" void resetRemoteSpeaker(void *slot);


extern "C" s32 WPADCanSendStreamData(s32);
extern "C" s32 WENCGetEncodeData(void*, u32, const s16*, s32, void*);
extern "C" s32 WPADiSendSpeakerStreamData(s32, void*, s32);
extern "C" void OSSetAlarm(void*, u32, u32, u32, void (*)(void));
extern "C" void remoteSpeakerPlayTimeAlarmHandler(void*);
extern "C" void IntervalAlarmHandler__Q34nw4r3snd13RemoteSpeakerFP7OSAlarmP9OSContext(void*, void*);
#pragma push
#pragma use_lmw_stmw off
extern "C" void* fn_800EE5E8(void* arg0, void* arg1);

#pragma pop
extern "C" void remoteSpeakerPlayTimeAlarmHandler(void* alarm);


#pragma push
#pragma use_lmw_stmw off
extern "C" void IntervalAlarmHandler__Q34nw4r3snd13RemoteSpeakerFP7OSAlarmP9OSContext(void* alarm, void* context);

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

#pragma pop

extern "C" u64 OSGetTime(void);
extern "C" void OSSetPeriodicAlarm(void*, u32, u32, u32, u32, u32, void*);
extern "C" void resetRemoteSpeaker(void*);
extern "C" void fn_800EEBA8(void*, u64, u64);

extern "C" s32 AXRmtGetSamplesLeft(void);
extern "C" s32 AXRmtGetSamples(s32, void*, s32);
extern "C" void AXRmtAdvancePtr(s32);
extern "C" void* fn_800EE5E8(void*, void*);
#pragma push
#pragma scheduling on
#pragma use_lmw_stmw off
extern "C" void fn_800EEBA8(void* arg0, u64 unused1, u64 unused2);

#pragma pop

/* Return the base address of the sequence data in the referenced sequence file. */
void *nw4hbm::snd::detail::SeqFileReader::GetBaseAddress() const {
    const u8 *reader = (const u8 *)this;
    if (*(u32 *)reader == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)sSeqFileFile, 0x5E,
                                     (const char *)lbl_80323AF8);
    }
    u8 *header = *(u8 **)(reader + 4);
    return (void *)(*(u32 *)(header + 8) + (u32)header);
}

extern "C" void OSCancelAlarm(void *);
/* nw4hbm::snd::detail::SeqPlayer constructor: install the primary vtable at +0 and
 * the BasicPlayer/DisposeCallback vtable at +0x10, reset the "no active sequence"
 * field at +4 to -1, clear the sequence/status words at +8 and +0xC, the flag at
 * +0x15 and the dispose link-list node at +0x100. */
extern "C" void constructSeqPlayer(u8 *player) {
    *(s32 *)(player + 4) = -1;
    *(s32 *)(player + 8) = 0;
    *(s32 *)(player + 0xC) = 0;
    *(u8 **)player = sSeqPlayerVtable;
    *(u8 **)(player + 0x10) = sSeqPlayerVtable + 0x98;
    player[0x15] = 0;
    *(s32 *)(player + 0x100) = 0;
    *(s32 *)(player + 0x104) = 0;
}

/* CodeWarrior deleting-destructor helper: free the object via the C++ deallocator when the delete flag is positive, then return it. */ extern "C" s32 deleteObjectIfDeleting12(s32 self, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (self != 0 && deleteFlag > 0) {
        fn_80128668((void *)self);
    }
    return self;
}

#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv

#pragma dont_inline reset
#pragma pop

extern f32 lbl_80561068;
extern "C" void SeqPlayer_InitParam(void *self, s32 arg, void *callback);


extern "C" void Close__Q46nw4hbm3snd6detail8SeqTrackFv(void*);
#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv
extern "C" void Stop__Q46nw4hbm3snd6detail9SeqPlayerFv(void* self);

#pragma pop
extern u8 sSeqPlayerFile[], sPitchAssertMsg[], sVolumeAssertMsg[];
extern u8 sLinkListFileName[], sPointerNullMsg[];
#pragma push
#pragma small_data off
extern u8 lbl_80412A6C[];
#pragma pop
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char*, int, const char*, ...);
extern "C" void OSRestoreInterrupts(u32);
extern "C" void PauseAllChannel__Q46nw4hbm3snd6detail8SeqTrackFb(void*, bool);
extern "C" void Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(void*, void*, void*);
extern "C" void* GetInstance__Q46nw4hbm3snd6detail9AxManagerFv(void);

void nw4hbm::snd::detail::SeqPlayer::SetVolume(float volume) {
    /* Set the sequence player's volume (offset 0x1C), asserting it is non-negative. */
    if (!(volume >= 0.0f)) Panic__Q26nw4hbm2dbFPCciPCce((const char*)sSeqPlayerFile, 0x15d, (const char*)sVolumeAssertMsg);
    u32 interruptLevel = OSDisableInterrupts();
    *(float*)((unsigned char*)this + 0x1c) = volume;
    OSRestoreInterrupts(interruptLevel);
}

#pragma push
#pragma small_data off
#pragma pop

#pragma push
#pragma small_data off
extern u8 sSeqPlayerFile[];
extern u8 lbl_80323C74[];
extern u8 sBusOutOfBoundsMsg[];
extern u8 sSeqPlayerFile[];
#pragma pop

#pragma push
#pragma small_data off
#pragma pop

#pragma push
#pragma small_data off
#pragma pop

extern "C" s32 fn_800F1080(void*, const void*, s32);
extern u8 lbl_80323B94[];

extern u8 lbl_80323CBC[];

extern "C" void InvalidateData__Q46nw4hbm3snd6detail9SeqPlayerFPCvPCv(void *player, const void *dataStart, const void *dataEnd);


extern "C" s32 getSeqPlayerTrack(s32 player, s32 trackNo);


extern "C" void UpdateChannelLength__Q46nw4hbm3snd6detail8SeqTrackFv(void *);
extern "C" bool ParseNextTick__Q46nw4hbm3snd6detail8SeqTrackFb(void *, bool);
extern "C" void Close__Q46nw4hbm3snd6detail8SeqTrackFv(void *);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...);
#pragma use_lmw_stmw off
extern "C" bool ParseNextTick__Q46nw4hbm3snd6detail9SeqPlayerFb(void *self, bool arg);

#pragma use_lmw_stmw reset

extern "C" u8 lbl_80323DDC[];
extern "C" u8 lbl_80324024[];
extern "C" u8 lbl_80324000[];
extern "C" u8 lbl_80323E64[];
extern "C" s16 lbl_80412A78[];
extern "C" void fn_800F0360(void*);
extern "C" void Stop__Q46nw4hbm3snd6detail9SeqPlayerFv(void*);
extern "C" s16* GetVariablePtr__Q46nw4hbm3snd6detail9SeqPlayerFi(void* this_, s32 varNo);


#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv
extern "C" void fn_800F0360(void *self);

#pragma pop

#pragma push
#pragma use_lmw_stmw off

#pragma pop

#pragma push
#pragma use_lmw_stmw off
#pragma opt_lifetimes off

#pragma pop

  extern "C" s16* GetVariablePtr__Q46nw4hbm3snd6detail8SeqTrackFi(void* this_, s32 index);

  extern u8 lbl_803231D8[];
extern "C" s32 soundArchiveReadFilePos(void *, u32, s32, s32 *);
extern "C" s32 soundArchiveReadGroupInfo(void *, s32, void *);
extern "C" s32 soundArchiveReadGroupItemInfo(void *, s32, s32, void *);
extern "C" void *memcpy(void *, const void *, u32);
