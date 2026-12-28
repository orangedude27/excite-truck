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

extern float lbl_80560FC0;
extern float lbl_80560FC4;
extern "C" void initChannelEnv(void *);
extern void initSoundParamBlock(void *);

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

#pragma pop

extern "C" char sndChannelCppFile[];
extern "C" char lbl_80322924[];
extern "C" char sndNullObjAssertMsg[];
extern "C" char utInstanceManagerHeader[];
extern "C" void Stop__Q46nw4hbm3snd6detail7AxVoiceFv(void *);
extern "C" void Free__Q46nw4hbm3snd6detail7AxVoiceFv(void *);
extern "C" int OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(int);
extern "C" void Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(void *, void **, void *);

/* Advance a snd channel's frame counter (+0xAC) by delta, clamping it to its limit (+0xB0). */ extern "C" void clampChannelFrameCounter(void *channel, int delta) {
    /* Advance a channel's frame counter (+0xAC) by delta, clamping it to its limit (+0xB0). */
    int frameCounter = *(int *)((char *)channel + 0xAC) + delta;
    int maxFrame = *(int *)((char *)channel + 0xB0);
    *(int *)((char *)channel + 0xAC) = frameCounter;
    if (frameCounter > maxFrame) {
        *(int *)((char *)channel + 0xAC) = maxFrame;
    }
}

/* Set up a channel for a note: store pitch (+0xA8) and frame limit (+0xB0), write the slide-enable byte (+0x3C), reset the frame counter (+0xAC). */ extern "C" void setChannelNote(void *channel, int frameLimit, signed char slideFlag, float pitch) {
    /* Set up a channel's note: store its pitch (+0xA8) and frame limit (+0xB0),
     * write the slide-enable byte (+0x3C), and reset the frame counter at +0xAC. */
    *(float *)((char *)channel + 0xA8) = pitch;
    *(int *)((char *)channel + 0xB0) = frameLimit;
    *(signed char *)((char *)channel + 0x3C) = slideFlag;
    *(int *)((char *)channel + 0xAC) = 0;
}

#pragma opt_lifetimes off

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

extern "C" char sndChannelNullPtrAssertMsg[];
extern "C" char utLinkListHeader[];
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...) __attribute__((noreturn));
extern "C" void Update__Q46nw4hbm3snd6detail7ChannelFb(void *, int);


#pragma use_lmw_stmw off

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
