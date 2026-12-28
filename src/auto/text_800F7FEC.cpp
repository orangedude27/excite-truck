#define Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListImpl8Iterator Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode
extern "C" const char linkListFileC[],nullPointerMsgP[],linkListFileB[],nullPointerMsgC[],linkListFileD[],failedAssertIsEmptyMsg[],linkListFileA[],nullPointerMsgB[],kNullPtrMsgPtr72[],kSoundInstanceManagerFile72[],kPriorityOutOfBounds5CMsg[],kSoundInstanceManagerFile5C[];
extern "C" const char lbl_80324868[];
extern "C" void* __ct__Q46nw4hbm3snd6detail13SeqFileReaderFPCv(void*, void*);
extern "C" void* GetBaseAddress__Q46nw4hbm3snd6detail13SeqFileReaderCFv(void*);
extern "C" void *initBankFileReader(void *);
extern "C" int deleteSoundCppObject(int, int);
extern "C" void *NoteOn__Q46nw4hbm3snd6detail4BankCFRCQ46nw4hbm3snd6detail10NoteOnInfo(void *, const void *);
extern "C" const char lbl_80325B88[];
extern "C" const char lbl_80325110[];
extern "C" int lbl_805598D8;
struct __StrmLoadCommandRef;
struct __StrmSoundArchiveRef;
struct __StrmMutexRef;
extern "C" void *__ct__Q46nw4hbm3snd18SoundArchivePlayer16StrmDataLoadTaskFPvUlliUllbRQ56nw4hbm3snd6detail10StrmPlayer11LoadCommandRCQ36nw4hbm3snd12SoundArchiveUlUlR7OSMutex(void *self, void *arg1, unsigned long arg2, long arg3, int arg4, unsigned long arg5, long arg6, bool arg7, __StrmLoadCommandRef &arg8, const __StrmSoundArchiveRef &arg9, unsigned long arg10, unsigned long arg11, __StrmMutexRef &arg12);
extern "C" void Pause__Q46nw4hbm3snd6detail7AxVoiceFb(void *, unsigned char);
extern "C" void Start__Q46nw4hbm3snd6detail7AxVoiceFv(void *);
extern "C" const char lbl_80326C28[];
extern "C" const char kStrmVoiceNullMsg[];
extern "C" const char lbl_80326C4C[];
extern "C" unsigned char gStrmPlayerList[];
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed long s32;
typedef unsigned long u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef int BOOL;
extern "C" int CheckPlayableSoundCount__Q36nw4hbm3snd11SoundPlayerFiPQ46nw4hbm3snd6detail19ExternalSoundPlayer(void *self, int priority, void *external);
extern "C" void* AllocImpl__Q44nw4r3snd6detail8PoolImplFv(void*);
extern "C" void* constructWaveSound(void*, void*);
extern "C" void fn_800EC1A4(void*);
extern "C" void setSoundAllocArgs(void*, void*, s32, void*, s32);
// nw4hbm::snd ids.  A label string the archive does not know, or a sound the archive
// does not hold, is reported as InvalidSoundId; a string-tree leaf that ends a string
// which is not itself a label carries InvalidLabelId.
enum {
    InvalidSoundId = -1,
    InvalidLabelId = 0xFFFEFFFF
};
// One node of nw4hbm::snd::detail::SoundArchiveFile's label string trie.  An inner node
// tests bit `bitIndex' of the string being looked up (bit 0 is the top bit of the first
// byte) and walks to zeroChild or oneChild; flag bit 0 marks a leaf, which holds the
// label id reached and the sound id belonging to it.
struct StringTreeNodeLayout {
    u16 flags;
    u16 bitIndex;
    u32 zeroChild;
    u32 oneChild;
    u32 labelId;
    u32 soundId;
};
enum { StringTreeNodeIsLeaf = 1 };
// The trie itself; a search enters it at nodes[nodeCount], which must be a valid node.
struct StringTreeLayout {
    u32 nodeCount;
    u32 maxNodeCount;
    StringTreeNodeLayout nodes[1];
};
// nw4hbm's string table: an offset per label over the archive's string block, so label
// id n's string is stringBase + labelOffsets[n] (a 0 offset meaning "no string").
struct SoundArchiveLabelTableLayout {
    u32 count;
    u32 labelOffsets[1];
};
// The two fields of nw4hbm::snd::detail::SoundArchiveFileReader a label lookup reads.
struct SoundArchiveFileReaderLayout {
    u8 pad[0x2C];
    const char *stringBase;
    SoundArchiveLabelTableLayout *labelTable;
    StringTreeLayout *stringTree;
};
// One nw4hbm::snd::detail::SoundArchiveFile block reference: a reference type, a data
// type that must be 0 (the readers panic at Util.h:111 otherwise) and the offset of
// the referenced block in the archive.  The archive header is an array of these
// 8-byte blocks (the file table hangs off +0x18, the group table off +0x20); a table
// is a u32 count followed by one reference per row, so row i's reference sits at
// table + 4 + i * 8 -- read a row as (ArchiveBlockRefLayout *)((u8 *)table + i * 8).
struct ArchiveBlockRefLayout {
    u8 pad[4];
    u8 refType;  /* +4: nw4hbm::snd::detail::Util::RefType of the reference */
    u8 dataType; /* +5: must be 0 */
    u8 pad2[2];
    u32 offset;  /* +8: offset of the referenced block in the archive */
};
namespace nw4hbm { namespace snd { namespace detail { struct WaveSoundInfo; struct WaveSoundNoteInfo; struct WaveData; struct SeqPlayer; struct NoteOnInfo; } class SoundArchivePlayer { public: u32 detail_ConvertLabelStringToSoundId(const char *); class SeqNoteOnCallback { public: void *NoteOn(detail::SeqPlayer *, int, const detail::NoteOnInfo &); }; class WsdCallback { public: s32 GetWaveSoundData(detail::WaveSoundInfo *, detail::WaveSoundNoteInfo *, detail::WaveData *, const void *, s32, s32, u32) const; s32 GetWaveSoundData(detail::WaveSoundInfo *, detail::WaveSoundNoteInfo *, detail::WaveData *, const void *, int, int, u32) const; }; }; namespace detail { class StrmPlayer { public: struct StrmHeader; s32 Start(); void Pause(bool); void Setup(const StrmHeader *); }; class SoundThread { public: s32 Shutdown(); }; } } }
extern "C" void ReleaseAllChannel__Q46nw4hbm3snd6detail8SeqTrackFi(void *, int);
extern "C" void clearChannelCallback(void *);
extern "C" void StopAtPoint__Q46nw4hbm3snd6detail7AxVoiceFiPCvUl(s32, s32, const void *, unsigned long);
extern "C" f32 lbl_805610C0;
extern "C" f32 lbl_805610C4;
extern "C" void setVoiceMainVolume(s32, f32);
extern "C" void setVoicePlaybackRate(s32, f32);
extern "C" void setVoicePan(s32, f32);
extern "C" void setVoicePanY(s32, f32);
extern "C" void setVoiceSurroundPan(s32, f32);
extern "C" void setVoiceSurroundPan2(s32, f32);
extern "C" void setVoiceVolume(s32, f32);
extern "C" void setVoiceMixParam(s32, s32);
extern "C" void setVoiceExpress(s32);
extern "C" void setVoiceMainSend(s32, f32);
extern "C" void SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif_800E5718(s32, s32, f32);
extern "C" void SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif(s32, s32);
extern "C" void SetRemoteSend__Q46nw4hbm3snd6detail7AxVoiceFif(s32, s32, f32);
extern "C" void SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif_800E58CC(s32, s32, f32);
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
extern "C" unsigned long strlen(const char *);
extern "C" char *strncpy(char *, const char *, unsigned long);
extern "C" void gameStrncat(char *, const char *, s32);
extern "C" const char lbl_80324828[];
#pragma cplusplus on
struct DummySoundArchiveLookup2 { virtual s32 f0(u32); virtual s32 f1(); };
struct SoundMemoryAllocatable { virtual s32 f0(); virtual void *Alloc(s32 size); };
struct DummySoundArchiveLookup { virtual void f0(); virtual s32 f1(u32); virtual s32 f2(); };
struct DummyCheckPlayable { virtual ~DummyCheckPlayable(); virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); };
struct DummyStrmUpdate { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24(); virtual void f25(); virtual void f26(); virtual void f27(); virtual void f28(); virtual void f29(); virtual void f30(); virtual void f31(); virtual void f32(); virtual void f33(s32); virtual void f34(); virtual void f35(s32); };
struct DummyStrmLoadStream {
    virtual void f0();
    virtual void f1();
    virtual void f4();
    virtual s32 f5(void *, u32);
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual s32 f11();
    virtual void f12();
    virtual void f13(f32);
    virtual void f14();
    virtual void f15(f32);
    virtual void f16();
    virtual void f17(s32, s32);
    virtual void f18();
    virtual void f19();
    virtual s32 f20();
};
struct DummyStrmLoadCallback {
    virtual void *f2();
    virtual void f0();
    virtual void f1();
};
struct DummyStrmLoadTaskCallback {
    virtual void f2(s32);
    virtual void f0();
    virtual void f1();
};
struct DummySeqPlayerIface { u8 pad[0x24]; f32 volume; u8 pad2[0x90 - 0x2C]; u8 b90; virtual void g0(); virtual void g1(); virtual void g2(); virtual void g3(); virtual void g4(); virtual void g5(); virtual void g6(); virtual void g7(); virtual void g8(); virtual void g9(); virtual void g10(); virtual void g11(); virtual void g12(); virtual void g13(); virtual void g14(); virtual f32 g15(); virtual f32 g16(); virtual f32 g17(); virtual f32 g18(); virtual f32 g19(); virtual f32 g20(); virtual f32 g21(); virtual void g22(); virtual void g23(); virtual void g24(); virtual void g25(); virtual void g26(); virtual void g27(); virtual void g28(); virtual s32 g29(); virtual f32 g30(); virtual f32 g31(); virtual f32 g32(s32); virtual f32 g33(s32); virtual f32 g34(s32); virtual f32 g35(s32); };
struct DummySeqPlayerV { virtual void g0(); virtual void g1(); virtual void g2(); virtual void g3(); virtual void g4(); virtual void g5(); virtual void g6(); virtual void g7(); virtual void g8(); virtual void g9(); virtual void g10(); virtual void g11(); virtual void g12(); virtual void g13(); virtual void g14(); virtual f32 g15(); virtual f32 g16(); virtual f32 g17(); virtual f32 g18(); virtual f32 g19(); virtual f32 g20(); virtual f32 g21(); virtual void g22(); virtual void g23(); virtual void g24(); virtual void g25(); virtual void g26(); virtual void g27(); virtual void g28(); virtual s32 g29(); virtual f32 g30(); virtual f32 g31(); virtual f32 g32(s32); virtual f32 g33(s32); virtual f32 g34(s32); virtual f32 g35(s32); };
static inline DummySeqPlayerV *SeqTrackPlayer(void *t) { return *(DummySeqPlayerV **)((s8 *)t + 0xB4); }
struct DummyWorkerLink { void *next; void *prev; };
struct DummyWorkerCallbackC : DummyWorkerLink { virtual void f0(); virtual void Call(); };
struct DummyWorkerCallback10 : DummyWorkerLink { virtual void f0(); virtual void f1(); virtual void Call(); };
#pragma cplusplus reset
#pragma push
#pragma always_inline on
#pragma dont_inline off
static inline bool StrmLoadTypeMatches(void **type, const void *wanted) {
    while (type != 0) {
        if (type == wanted) return true;
        type = (void **)*type;
    }
    return false;
}
static inline void *StrmLoadDynamicCast(void *object, const void *wanted) {
    register const void *marker = wanted;
    if (StrmLoadTypeMatches((void **)((DummyStrmLoadCallback *)object)->f2(), marker)) return object;
    return 0;
}
#pragma pop
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))



extern "C" s32 fn_80128668(void);
extern "C" const char lbl_80324E88[];
extern "C" const char lbl_80325520[];
extern "C" u8 lbl_80412AA0[];
extern "C" u8 lbl_80412CA0[];
extern "C" u8 lbl_8055DE58;
extern "C" void OSInitMutex(void*);
extern "C" void NWC24Data_Init(void*);
extern "C" s32 fn_800FAB98(void*, void*);
extern "C" s32 StrmFile_GetAdpcmParam(void*, void*, s32);
extern "C" s32 fn_800FAF10(void*, void*, unsigned long, s32);
struct ExecStream { virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual int v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual int v20(); };
extern "C" const char lbl_803251B0[];
extern "C" const char lbl_80325158[];
extern "C" const char lbl_803250C8[];
extern "C" const char lbl_80324EA4[];
extern "C" const char lbl_80325640[];
extern "C" void *GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv(void);
extern "C" void UnregisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(void *);
extern "C" void frameHeapInitLinkList(void*);
extern "C" f32 lbl_805610B8;
extern "C" void __dt__Q46nw4hbm2ut6detail12LinkListImplFv(void*, u32);
typedef void (*DisposeCallback)(void*, unsigned long, void*);
extern "C" void* Create__Q46nw4hbm3snd6detail9FrameHeapFPvUl(void*);
extern "C" void* Alloc__Q46nw4hbm3snd6detail9FrameHeapFUlPFPvUlPv_vPv(void*, unsigned long, DisposeCallback, void*);
extern "C" void OSLockMutex(void*);
extern "C" void OSUnlockMutex(void*);
// SoundHeap's frame heap (at +0x1C) and the callback it registers on every allocation.
extern "C" void DisposeCallbackFunc__Q36nw4hbm3snd9SoundHeapFPvUlPv(void* start,
                                                                    unsigned long size,
                                                                    void* user);
extern "C" void Destroy__Q46nw4hbm3snd6detail9FrameHeapFv(void*);
extern "C" void* __dt__Q46nw4hbm3snd6detail9FrameHeapFv(void*, int);
extern "C" u8 SoundHeapVTable[];
// nw4hbm::snd::detail::DisposeCallbackManager: walks the registered callbacks over the
// memory range [start, start + size).  Dispose notifies them as objects, DisposeWave as
// wave data; both are static (no manager pointer -- the singleton is taken inside).
extern "C" void Dispose__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPvUlPv(void* start,
                                                                             unsigned long size,
                                                                             void* user);
extern "C" void DisposeWave__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPvUlPv_800EB214(
    void* start, unsigned long size, void* user);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *, ...) __attribute__((noreturn));
extern "C" s32 hasGeneralSoundHandle(void *);
extern "C" s32 detachGeneralSoundHandle(void *);
extern "C" const char lbl_80325C00[];
extern "C" const char lbl_803263A8[];
extern "C" const char lbl_80326384[];
extern "C" const char lbl_80326378[];
extern "C" const char lbl_80326354[];
extern "C" const char lbl_80325C18[];
#define BasicSound_IsAttachedGeneralHandle hasGeneralSoundHandle
#define BasicSound_DetachGeneralHandle     detachGeneralSoundHandle
#define SND_SOUNDHANDLE_CPP                lbl_80325C00 /* "snd_SoundHandle.cpp" */
#define SND_HANDLE_PTR_SOUND_MSG           lbl_80325C18 /* "NW4HBM:Pointer must not be NULL (sound)" */
// Prefix of nw4hbm::snd::detail::BasicSound accessed by nw4hbm::snd::SoundHandle.
struct SoundHandleBasicSoundLayout {
    void *vtable;             /* 0x00 */
    void *playerHeap;         /* 0x04 */
    void **generalHandle;     /* 0x08 attached general SoundHandle (mGeneralHandle) */
    void **tempGeneralHandle; /* 0x0C attached temporary SoundHandle (mTempGeneralHandle) */
};
extern "C" const char lbl_80325C64[];
extern "C" const char lbl_80325C8C[];
extern "C" f32 lbl_805610BC;
extern "C" f32 lbl_8056107C;
extern "C" const char lbl_803244D4[];
  extern "C" u8 lbl_80325C50[];
  extern "C" s32 detail_ConvertLabelStringToSoundId__Q36nw4hbm3snd18SoundArchivePlayerFPCc(s32);
  extern "C" u8 lbl_80325D48[];
  extern "C" u8 lbl_80325D6C[];
  extern "C" u8 lbl_80323834[];
      extern "C" u8 lbl_80323810[];
    extern "C" u8 lbl_80325D98[];
  extern "C" u8 lbl_803263B8[];
  extern "C" u8 lbl_80326400[];
  extern "C" u8 lbl_8055DE60;
  extern "C" void Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(void *, void **, void *);
extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(void *, s32 *);
  extern "C" void *GetInstance__Q46nw4hbm3snd6detail11SoundThreadFv(void);
  extern "C" s32 Shutdown__Q46nw4hbm3snd6detail11SoundThreadFv(void);
  extern "C" void *GetInstance__Q46nw4hbm3snd6detail10TaskThreadFv(void);
  extern "C" s32 Destroy__Q46nw4hbm3snd6detail10TaskThreadFv(void);
  extern "C" void *GetInstance__Q46nw4hbm3snd6detail20RemoteSpeakerManagerFv(void);
  extern "C" void shutdownRemoteSpeakerManager(void *);
  extern "C" void *GetInstance__Q46nw4hbm3snd6detail9AxManagerFv(void);
    extern "C" void Shutdown__Q46nw4hbm3snd6detail9AxManagerFv(void *);
    #pragma push
    #pragma small_data off
    extern u8 titleSceneStorage[];
    extern u8 titleSceneVtoc[];
    extern "C" s32 OSJoinThread(void *, s32);
    extern "C" const char lbl_80326450[];
    extern "C" const char lbl_80326488[];
    #pragma pop
    extern u8 titleSceneRegisteredFlag;
    extern "C" void* __dt__10TitleSceneFv(void*, s32);
    extern "C" void __register_global_object(void*, void*, void*, void*);
    extern "C" s32 OSSendMessage(void*, void*, u32);
extern "C" const char kStrmPlayerCppFile[];
/* The snd_StrmPlayer.cpp string pool: the file string followed by its messages. */
struct StrmPlayerMsgPool {
    char file[0x238];
    char msg238[0x30];
    char msg268[0x30];
    char msg298[0x40];
};
extern "C" const char lbl_803269A0[];
extern "C" const char sBufferPoolNotNullMsg[];
extern "C" const char lbl_80326C1C[];
extern "C" const char lbl_80326BF8[];
extern "C" const char lbl_80326BBC[];
extern "C" const char lbl_80326B98[];
extern "C" const char lbl_80326BEC[];
extern "C" const char lbl_80326BC8[];
extern "C" const char lbl_80326838[];
extern "C" unsigned char lbl_80415080[];
extern "C" void InitParam__Q46nw4hbm3snd6detail10StrmPlayerFi(void *, s32);
extern "C" void NotifyStrmHeaderAsyncEndCallback__Q46nw4hbm3snd6detail10StrmPlayerFbPCQ56nw4hbm3snd6detail10StrmPlayer10StrmHeaderPv(bool, const void *, void *);
extern "C" const char lbl_80324B24[];
extern "C" const char lbl_80324B50[];
extern "C" char lbl_80559858;
extern "C" char lbl_80559860;
extern "C" const char lbl_80326348[];
extern "C" const char lbl_80326324[];
extern "C" void Free__Q46nw4hbm3snd6detail7AxVoiceFv(void *);
extern "C" void FreeChannels__Q46nw4hbm3snd6detail10StrmPlayerFv(void *);
extern "C" u64 impl_GetSoundInfoOffset__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUl(void *, u32);
extern "C" void *GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(s32, u32, void*);
extern "C" const char lbl_80324CB0[];
extern "C" char lbl_805598A0;
extern "C" void soundThreadAxCallback(void);
extern "C" void fn_800FA7E0(void*);
extern "C" void OSInitMessageQueue(void*, void*, s32);
extern "C" void RegisterCallback__Q46nw4hbm3snd6detail9AxManagerFPQ56nw4hbm3snd6detail9AxManager16CallbackListNodePFv_v(void*, void*, void (*)(void));
extern "C" void UnregisterCallback__Q46nw4hbm3snd6detail9AxManagerFPQ56nw4hbm3snd6detail9AxManager16CallbackListNode(void*, void*);
extern "C" void memset(void*, s32, u32);
    extern "C" void ForceStop__Q46nw4hbm3snd6detail10StrmPlayerFv(void *);
extern "C" void detail_UpdateBufferAllPlayers__Q36nw4hbm3snd10WavePlayerFv(void);
      extern "C" void UpdateBufferAllPlayers__Q46nw4hbm3snd6detail10StrmPlayerFv(void);
extern "C" s32 DVDGetDriveStatus(void);
extern "C" u32 GetCurrentPlayingSample__Q46nw4hbm3snd6detail7AxVoiceCFv(s32);
extern "C" void UpdatePlayingBlockIndex__Q46nw4hbm3snd6detail10StrmPlayerFv(void *);
extern "C" void UpdateLoadingBlockIndex__Q46nw4hbm3snd6detail10StrmPlayerFQ66nw4hbm3snd6detail10StrmPlayer11LoadCommand6Status(void *, s32);

  M2C_UNK GetPlayerCount__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFv(s32);

extern "C" s32 GetPlayerCount__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFv(s32);
extern "C" s32 ConvertLabelStringToId__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFPCQ56nw4hbm3snd6detail16SoundArchiveFile10StringTreePCc(void *, void *, s32);
extern "C" const char lbl_803247E0[];
extern "C" const char lbl_803247F8[];
extern "C" u32 OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(u32);
extern "C" const char kSndSeqTrackFile[];
extern "C" const char lbl_803244FC[];
extern "C" const char lbl_80324534[];
extern "C" const char lbl_803245B8[];
extern "C" const char lbl_80326A28[];
extern "C" const char lbl_80326C7C[];
extern "C" const char lbl_80326C58[];
extern "C" void constructStrmLoadCommand(void *);
extern "C" s32 deleteStrmElementIfDeleting(s32, s32);

/* Set envelope sustain level (valid range 0-16); panics on out-of-range value. */
extern "C" void SetSustain__Q46nw4hbm3snd6detail12EnvGeneratorFi_800F0E9C(void *self, int sustainLevel) {
    extern void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...);
    extern const char kSndSeqTrackFile[];
    extern const char kPlayerTrackNoOutOfBoundsMsg[];
    int isValid = sustainLevel >= 0 && sustainLevel <= 0x10;
    if (!isValid)
        Panic__Q26nw4hbm2dbFPCciPCce(kSndSeqTrackFile, 0x25, kPlayerTrackNoOutOfBoundsMsg, sustainLevel, 0, 0x10);
    *((unsigned char *)self + 4) = sustainLevel;
}

extern "C" f32 lbl_80561078;
extern "C" void initSoundParamBlock(void *, int, int, int, int, f32);
#pragma opt_propagation off

#pragma opt_propagation reset
/* Set two adjacent 32-bit fields of the object: field 0x50 = base, field 0x54 = base + span. */
extern "C" void fn_800F1080(void *self, int base, int span) {
    *(int *)((char *)self + 0x50) = base;
    *(int *)((char *)self + 0x54) = base + span;
}

extern "C" void UpdateChannelParam__Q46nw4hbm3snd6detail8SeqTrackFv(void*);
extern "C" void UnlockUpdateVoicePriority__Q46nw4hbm3snd6detail9AxManagerFv(void*);
extern "C" void LockUpdateVoicePriority__Q46nw4hbm3snd6detail9AxManagerFv(void*);
extern "C" void SetRelease__Q46nw4hbm3snd6detail12EnvGeneratorFi(void*, int);
extern "C" void Release__Q46nw4hbm3snd6detail7ChannelFv(void*);
extern "C" const char lbl_803243F0[];
#pragma push
#pragma use_lmw_stmw off
extern "C" void ReleaseAllChannel__Q46nw4hbm3snd6detail8SeqTrackFi(void* self, int release);

#pragma pop

extern "C" const char sChannelHCpp[];
extern "C" const char sRemoteIndexBoundsMsg[];
extern "C" const char sChannelHCpp2[];
extern "C" const char sRemoteIndexBoundsMsg2[];
extern "C" const char sChannelHCpp3[];
extern "C" const char sRemoteIndexBoundsMsg3[];
struct SeqChannelObj_800F0E64 {
    u8 pad00[0x20];
    f32 f20;
    f32 f24;
    s32 s28;
    u8 b2C;
    u8 b2D;
    u8 b2E;
    u8 b2F;
    u8 pad30[8];
    u8 b38;
    u8 pad39[7];
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    f32 f58;
    s32 s5C;
    f32 f60;
    f32 f64;
    f32 sa[3];
    f32 s74[4];
    f32 sb[4];
    f32 sc[4];
    f32 fA4;
    u8 padA8[0x3C];
    SeqChannelObj_800F0E64 *next;

    void set74(int j, f32 v) {
        int ok = 0;
        if (j >= 0 && j < 4) ok = 1;
        if (!ok) Panic__Q26nw4hbm2dbFPCciPCce(sChannelHCpp, 0xA5, sRemoteIndexBoundsMsg, j, 0, 4);
        s74[j] = v;
    }
    void set84(int j, f32 v) {
        int ok = 0;
        if (j >= 0 && j < 4) ok = 1;
        if (!ok) Panic__Q26nw4hbm2dbFPCciPCce(sChannelHCpp2, 0xAA, sRemoteIndexBoundsMsg2, j, 0, 4);
        sb[j] = v;
    }
    void set94(int j, f32 v) {
        int ok = 0;
        if (j >= 0 && j < 4) ok = 1;
        if (!ok) Panic__Q26nw4hbm2dbFPCciPCce(sChannelHCpp3, 0xAF, sRemoteIndexBoundsMsg3, j, 0, 4);
        sc[j] = v;
    }
};
extern "C" void UpdateChannelParam__Q46nw4hbm3snd6detail8SeqTrackFv(void *self);


extern "C" void Pause__Q46nw4hbm3snd6detail7AxVoiceFb(void *, u8);
extern "C" void clearChannelCallback(void *);

#pragma push
#pragma use_lmw_stmw off

#pragma pop

extern "C" void Stop__Q46nw4hbm3snd6detail7ChannelFv(void *);
extern "C" void ReleaseAllChannel__Q46nw4hbm3snd6detail8SeqTrackFi(void *, int);

extern "C" const char lbl_80324690[];
extern "C" const char lbl_803246D4[];
#pragma push
#pragma use_lmw_stmw off

#pragma pop

extern "C" void fn_800F1E50(void *object, f32 value) {
    /* Set the float field at offset 0x8 of object with interrupts disabled. */
    u32 level = OSDisableInterrupts();
    *(f32 *)((char *)object + 8) = value;
    OSRestoreInterrupts(level);
}

extern "C" void SetVolume__Q46nw4hbm3snd6detail9SeqPlayerFf_800F1E90(void *self, float volume) {
    /* Validate and store the sequence player volume at offset 0xC under interrupt disable. */
    if (!(volume >= 0.0f)) Panic__Q26nw4hbm2dbFPCciPCce((const char *)kSndSeqTrackFile, 0x25b, (const char *)lbl_803244D4);
    unsigned int interruptLevel = OSDisableInterrupts();
    *(float *)((unsigned char *)self + 0xC) = volume;
    OSRestoreInterrupts(interruptLevel);
}

extern "C" void fn_800F1F04(void* player, f32 value) {
    /* Set the SeqPlayer float field at offset 0x10 of player with interrupts disabled. */
    u32 level = OSDisableInterrupts();
    *(f32*)((char*)player + 0x10) = value;
    OSRestoreInterrupts(level);
}

extern "C" void fn_800F1F44(void* object, f32 value) {
    /* Set the float field at offset 0x14 of object with interrupts disabled. */
    OSDisableInterrupts();
    *(f32*)((char*)object + 0x14) = value;
    ((void (*)(void))OSRestoreInterrupts)();
}

extern "C" f32 lbl_8056107C;
extern "C" void fn_800F1F84(void* object, f32 value) {
    /* Set the float field at offset 0x18 of object with interrupts disabled. */
    OSDisableInterrupts();
    *(f32*)((char*)object + 0x18) = value;
    ((void (*)(void))OSRestoreInterrupts)();
}

extern "C" void fn_800F1FC4(void *object, f32 value) {
    /* Set the float field at offset 0x1C of object with interrupts disabled. */
    OSDisableInterrupts();
    *(f32 *)((char *)object + 0x1C) = value;
    ((void (*)(void))OSRestoreInterrupts)();
}

extern "C" void fn_800F2004(void* object, f32 value) {
    /* Set the float field at offset 0x68 of object with interrupts disabled. */
    OSDisableInterrupts();
    *(f32*)((u8*)object + 0x68) = value;
    ((void (*)(void))OSRestoreInterrupts)();
}

extern "C" void fn_800F2044(void *object, f32 value) {
    /* Set the sound-track float parameter at offset 0x6C with interrupts disabled. */
    OSDisableInterrupts();
    *(f32*)((u8*)object + 0x6C) = value;
    ((void (*)(void))OSRestoreInterrupts)();
}

extern "C" void fn_800F2084(void* track, f32 value) {
    /* nw4hbm::snd::detail::SeqTrack parameter setter: stores the track's base
     * value (+0x20) of the parameter UpdateChannelParam__Q46nw4hbm3snd6detail8SeqTrackFv
     * sums with the track's byte at +0x8F scaled to [-1,1) and the owning
     * player's own value, and hands the result to every channel of the track at
     * Channel+0x64.  Interrupts stay off over the store so the sound update
     * cannot read the parameter half-written. */
    u32 irq = OSDisableInterrupts();
    *(f32*)((u8*)track + 0x20) = value;
    OSRestoreInterrupts(irq);
}

extern "C" void SetFxSend__Q46nw4hbm3snd6detail9SeqPlayerFQ36nw4hbm3snd6AuxBusf_800F20C4(void *self, int bus, float value) {
    /* Set this sequence player's FX send level for the given aux bus (0-2) at +0x24, with range check, under interrupt-disabled section. */
    int isValidBus = bus >= 0 && bus < 3;
    if (!isValidBus) Panic__Q26nw4hbm2dbFPCciPCce(kSndSeqTrackFile, 0x295, lbl_803244FC, bus, 0, 3);
    int interruptLevel = OSDisableInterrupts();
    *(float *)((char *)self + bus * 4 + 0x24) = value;
    OSRestoreInterrupts(interruptLevel);
}

extern "C" void SetFxSend__Q46nw4hbm3snd6detail9SeqPlayerFQ36nw4hbm3snd6AuxBusf_800F2160(void *self, int bus, float value) {
    /* Set this sequence player's FX send level for an aux bus, with interrupt-safe update. */
    int valid = bus >= 0 && bus < 4;
    if (!valid) Panic__Q26nw4hbm2dbFPCciPCce(kSndSeqTrackFile, 0x2A3, lbl_80324534, bus, 0, 4);
    int level = OSDisableInterrupts();
    *(float *)((char *)self + bus * 4 + 0x30) = value;
    OSRestoreInterrupts(level);
}

extern "C" void SetFxSend__Q46nw4hbm3snd6detail9SeqPlayerFQ36nw4hbm3snd6AuxBusf_800F21FC(void *self, int bus, float value) {
    /* Set this sequence player's FX send level for the given remote index (0-3) at +0x40, with range check, under interrupt-disabled section. */
    int isValidBus = bus >= 0 && bus < 4;
    if (!isValidBus) Panic__Q26nw4hbm2dbFPCciPCce(kSndSeqTrackFile, 0x2B0, lbl_80324534, bus, 0, 4);
    int interruptLevel = OSDisableInterrupts();
    *(float *)((char *)self + bus * 4 + 0x40) = value;
    OSRestoreInterrupts(interruptLevel);
}

extern "C" void *seqPlayerNoteOn(void *, s32, void *);
extern "C" void setChannelNote(void *, s32, s32, f32);
extern "C" void SetAttack__Q46nw4hbm3snd6detail12EnvGeneratorFi(void *, int);
extern "C" void SetDecay__Q46nw4hbm3snd6detail12EnvGeneratorFi(void *, int);
extern "C" void SetSustain__Q46nw4hbm3snd6detail12EnvGeneratorFi(void *, int);
extern "C" void SetRelease__Q46nw4hbm3snd6detail12EnvGeneratorFi(void *, int);
extern "C" void Warning__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *, ...);
extern "C" f32 lbl_80561080;
extern "C" f64 lbl_805610A0;
extern "C" extern u32 OSDisableInterrupts(void);
struct Fn800F2330Args { s32 values[9]; };
extern "C" s32 lbl_802F4DB8[];
extern "C" void *fn_800F2330(void *a, s32 key, s32 vel, s32 arg3, s32 reuse) {
 const char *file=kSndSeqTrackFile;
 u8 *p=(u8*)a; void *c;
 s32 valid=0;
 if(key>=0 && key<=127) valid=1;
 if(!valid) Panic__Q26nw4hbm2dbFPCciPCce(file+0,0x30a,file+0x268,key,0,127);
 valid=0; if(vel>=0 && vel<=127) valid=1;
 if(!valid) Panic__Q26nw4hbm2dbFPCciPCce(file+0,0x30b,file+0x2a0,vel,0,127);
 void *owner = *(void**)(p+0xb4);
 c=0;
 if(reuse && (c=*(void**)(p+0xb8))) {
  f32 x=((f32)vel)/lbl_80561080; *(u32*)((u8*)c+0xcc)=(u8)key;
  *(f32*)((u8*)c+0xb4)=x*x;
 }
 if(!c) {
  Fn800F2330Args block = *(Fn800F2330Args*)lbl_802F4DB8;
  block.values[0]=*(s32*)(p+0x64); block.values[1]=key; block.values[2]=vel; block.values[3]=reuse?-1:arg3;
  block.values[4]=(s8)p[0x85]; block.values[5]=*(u8*)((u8*)owner+0x91)+p[0x88];
  block.values[6]=*(s32*)((u8*)*(void**)(p+0xb4)+0x8c); block.values[8]=(s32)p;
  c=seqPlayerNoteOn(*(void**)(p+0xb4),*(s32*)(p+0x60),block.values); if(!c)return 0;
  u32 t=OSDisableInterrupts(); *(void**)((u8*)c+0xe4)=*(void**)(p+0xb8); *(void**)(p+0xb8)=c; OSRestoreInterrupts(t);
 }
 if(p[0x8b]!=255) SetAttack__Q46nw4hbm3snd6detail12EnvGeneratorFi((u8*)c+8,p[0x8b]);
 if(p[0x8c]!=255) SetDecay__Q46nw4hbm3snd6detail12EnvGeneratorFi((u8*)c+8,p[0x8c]);
 if(p[0x8d]!=255) SetSustain__Q46nw4hbm3snd6detail12EnvGeneratorFi((u8*)c+8,p[0x8d]);
 if(p[0x8e]!=255) SetRelease__Q46nw4hbm3snd6detail12EnvGeneratorFi((u8*)c+8,p[0x8e]);
 f32 pitch=*(f32*)(p+0x7c); if(p[0x5f]) pitch+=(f32)((s32)p[0x89]-key);
 if(!p[0x8a]) { if(!arg3) Warning__Q26nw4hbm2dbFPCciPCce(file+0,0x358,file+0x2e4); setChannelNote(c,arg3,0,pitch); }
 else { s32 n=p[0x8a]*p[0x8a]; f32 scale=pitch>=lbl_8056107C?pitch:-pitch; setChannelNote(c,((s32)((f32)n*scale) >> 5)*5,1,pitch); }
 p[0x89]=(u8)key;
 u16 cur, total; total=*(u16*)((u8*)c+0xc6); cur=*(u16*)((u8*)c+0xc8); u32 enabled=p[0x5d]!=0; u8 val;
 if(cur>=total) val=*((u8*)c+0xc5); else {u8 st=*((u8*)c+0xc4); val=st+(cur*(*((u8*)c+0xc5)-st))/total;}
 u8 *q=(u8*)c;
 q[0xc4]=val; q[0xc5]=enabled?0:255; *(u16*)(q+0xc6)=0; *(u16*)(q+0xc8)=0;
 return c;
}

extern "C" s32 isFieldNonzero(void *obj) __attribute__((noinline)) {
    /* Return nonzero when the object's 32-bit field at offset 4 is set. */
    s32 field = *(s32 *)((u8 *)obj + 4);
    s32 negField = -field;
    return (negField | field) >> 31 & 1;
}

M2C_UNK GetGroupCount__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFv(s32);
#pragma dont_inline on
extern "C" s32 soundArchiveGetGroupCount(void *archive);

#pragma dont_inline off

extern "C" s32 getSoundIdFromLabelString(void *archive, s32 labelString);


M2C_UNK GetSoundType__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUl(s32);
extern "C" s32 soundArchiveGetSoundType(void *archive);


M2C_UNK ReadSoundInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive9SoundInfo(s32);
extern "C" s32 soundArchiveReadSoundInfo(void *archive);


M2C_UNK ReadSeqSoundInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive12SeqSoundInfo(s32);
extern "C" s32 soundArchiveReadSeqSoundInfo(void *archive);


extern "C" s32 ReadStrmSoundInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive13StrmSoundInfo(void *, u32, void *);
extern "C" s32 soundArchiveReadStrmSoundInfo(void *archive);


M2C_UNK ReadWaveSoundInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive13WaveSoundInfo(s32);
extern "C" s32 soundArchiveReadWaveSoundInfo(void *archive);


extern "C" s32 ReadPlayerInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive10PlayerInfo(void *, u32, void *);

M2C_UNK ReadSoundArchivePlayerInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFPQ46nw4hbm3snd12SoundArchive22SoundArchivePlayerInfo(s32);
extern "C" s32 soundArchiveGetPlayerInfo(void *archive);


extern "C" s32 ReadBankInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive8BankInfo(void *, u32, void *);
extern "C" s32 soundArchiveReadBankInfo(void *archive, u32 bankIndex, void *bankInfo);


extern "C" s32 ReadGroupInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive9GroupInfo(void *, u32, void *);
#pragma dont_inline on
extern "C" s32 soundArchiveReadGroupInfo(void *archive, u32 groupIndex, void *groupInfo);

#pragma dont_inline reset

M2C_UNK ReadGroupItemInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlUlPQ46nw4hbm3snd12SoundArchive13GroupItemInfo(s32);
extern "C" s32 soundArchiveReadGroupItemInfo(void *archive);


M2C_UNK ReadFileInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive8FileInfo(s32);
extern "C" s32 soundArchiveReadFileInfo(void *archive);


M2C_UNK ReadFilePos__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlUlPQ46nw4hbm3snd12SoundArchive7FilePos(s32);
extern "C" s32 soundArchiveReadFilePos(void *archive);


extern "C" s32 ReadFileInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive8FileInfo(void *, u32, void *);
extern "C" s32 ReadFilePos__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlUlPQ46nw4hbm3snd12SoundArchive7FilePos(void *, u32, u32, void *);
extern "C" s32 ReadGroupItemInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlUlPQ46nw4hbm3snd12SoundArchive13GroupItemInfo(void *, u32, u32, void *);

/* One file of a sound archive, as the archive's file reader describes it.  A
 * file is either a loose file the archive names a path for, or one packed into
 * the archive's own data block, which the group/item position says where. */
struct SndArchiveFileInfo {
    u32 unk0;
    u32 unk4;
    const char *path; /* +0x08 path to open it by, 0 when it is packed in the archive */
    u32 unkC;
};

/* Which group of the archive a file is in, and which item of that group. */
struct SndArchiveFilePos {
    u32 group;
    u32 item;
};

/* A group of sounds packed together: the block of the archive its data sits in
 * (+0x08, +0x0C), or the path to open when the group is a loose file; a group
 * may also carry wave data of its own at +0x10/+0x14. */
struct SndArchiveGroupInfo {
    u32 itemCount;      /* +0x00 how many items the group holds */
    const char *path;   /* +0x04 path to open the group by, 0 when it is packed */
    u32 offset;         /* +0x08 where the group starts in the archive's data */
    u32 size;           /* +0x0C how long the group is */
    u32 waveDataOffset; /* +0x10 where the group's wave data starts in the archive */
    u32 waveDataSize;   /* +0x14 how long the group's wave data is */
};

/* One sound of a group, at an offset inside the group's block. */
struct SndArchiveGroupItemInfo {
    u32 unk0;
    u32 offset; /* +0x04 where the sound starts inside the group */
    u32 size;   /* +0x08 how long the sound is */
    u32 unkC;
    u32 unk10;
    u32 unk14;
};

/* What a concrete archive (file-backed, memory-backed, ...) adds to a
 * SoundArchive: the two OpenStream overloads, one opening a stream at an offset
 * of the archive's data and one opening the file a path names. */
struct SndArchiveInterface {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void *openStreamAt(void *buffer, int size, u32 offset, u32 length);
    virtual void *openStreamPath(void *buffer, int size, const char *path, u32 offset, u32 length);
};

#pragma push
#pragma use_lmw_stmw off
#pragma opt_common_subs off
extern "C" void *detail_OpenFileStream__Q36nw4hbm3snd12SoundArchiveCFUlPvi(void *self, u32 file, void *buffer, int size);

#pragma pop

#pragma push
#pragma use_lmw_stmw off

#pragma pop

extern "C" s32 ReadGroupInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive9GroupInfo(void *, u32, void *);
extern "C" unsigned long strlen(const char *);
extern "C" char *strncpy(char *, const char *, unsigned long);
extern "C" void gameStrncat(char *, const char *, s32);
extern "C" const char lbl_80324828[];
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on

#pragma pop

#pragma push
#pragma use_lmw_stmw off

#pragma pop

extern "C" const char lbl_80324868[];
extern "C" void fn_800F2EAC(void *self, void *arg) {
    u8 *object = (u8 *)self;
    const char *base = lbl_80324868;
    u8 *bytes = (u8 *)arg;
    u8 *table;
    u32 baseAddress;
    u8 *offsetPtr;
    u32 value;
    if (arg == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80324868, 0x60, base + 0x104);
    if ((*(u32 *)bytes - 0x53590000U) != 0x4d42U)
        Panic__Q26nw4hbm2dbFPCciPCce(base, 0x63, base + 0x138);
    table = bytes + 8;
    *(u8 **)(object + 0x2c) = table;
    u32 offset = *(u32 *)(bytes + 8);
    if (offset == 0)
        value = 0;
    else
        value = offset + (u32)table;
    *(u32 *)(object + 0x30) = value;
    baseAddress = *(volatile u32 *)(object + 0x2c);
    offsetPtr = (u8 *)*(volatile u32 *)(table + 4);
    if (offsetPtr == 0)
        value = 0;
    else
        value = (u32)offsetPtr + baseAddress;
    *(u32 *)(object + 0x34) = value;
    baseAddress = *(volatile u32 *)(object + 0x2c);
    offsetPtr = (u8 *)*(volatile u32 *)(table + 8);
    if (offsetPtr == 0)
        value = 0;
    else
        value = (u32)offsetPtr + baseAddress;
    *(u32 *)(object + 0x38) = value;
    baseAddress = *(volatile u32 *)(object + 0x2c);
    offsetPtr = (u8 *)*(volatile u32 *)(table + 0xc);
    if (offsetPtr == 0)
        value = 0;
    else
        value = (u32)offsetPtr + baseAddress;
    *(u32 *)(object + 0x3c) = value;
    baseAddress = *(volatile u32 *)(object + 0x2c);
    offsetPtr = (u8 *)*(volatile u32 *)(table + 0x10);
    if (offsetPtr == 0)
        value = 0;
    else
        value = (u32)offsetPtr + baseAddress;
    *(u32 *)(object + 0x40) = value;
}

namespace nw4hbm { namespace snd { namespace detail { class SoundArchiveFile { public: class StringTree; }; } class SoundArchive { public: class SoundInfo; struct BankInfo { u32 offset; }; typedef detail::SoundArchiveFile::StringTree StringTree; }; namespace detail { class SoundArchiveFileReader { public: s32 GetSoundType(u32) const; BOOL ReadSoundInfo(u32, SoundArchive::SoundInfo *) const; BOOL ReadBankInfo(u32, SoundArchive::BankInfo *) const; s32 ConvertLabelStringToId(const SoundArchive::StringTree *, const char *) const; u64 impl_GetSoundInfoOffset(u32) const; }; } } }
extern "C" const char lbl_80324DE4[];
extern "C" const char lbl_80324E10[];
extern "C" char lbl_805598C8;
extern "C" char lbl_805598D0;
#pragma push
#pragma scheduling on
s32 nw4hbm::snd::detail::SoundArchiveFileReader::GetSoundType(u32 soundId) const {
    /* Returns the sound type for soundId from the sound archive info: 1, 2, or 3 on success, or 0 if the entry is missing/invalid. */
    register u8 *dataRef = *(u8 **)((u8 *)this + 0x28);
    u8 soundType;
    u8 *soundInfo;
    u32 entryOffset;
    if (dataRef[1] != 0)
        Panic__Q26nw4hbm2dbFPCciPCce(&lbl_805598C8, 0x6F, lbl_80324DE4);
    soundInfo = (u8 *)GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(dataRef[0], *(u32 *)(dataRef + 4), dataRef);
    if (!soundInfo)
        return 0;
    if (soundId >= *(u32 *)soundInfo)
        return 0;
    if (*(u16 *)((u8 *)this + 6) >= 0x101) {
        entryOffset = soundId * 8;
        dataRef = *(u8 **)((u8 *)this + 0x28);
        if (soundInfo[entryOffset + 5] != 0)
            Panic__Q26nw4hbm2dbFPCciPCce(&lbl_805598D0, 0x6F, lbl_80324E10);
        soundType = soundInfo[entryOffset + 5];
        soundInfo = (u8 *)GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(soundInfo[entryOffset + 4], *(u32 *)(soundInfo + entryOffset + 8), dataRef);
        if (!soundInfo)
            return 0;
        soundType = soundInfo[0x16];
    } else {
        entryOffset = soundId * 8;
        soundType = soundInfo[entryOffset + 5];
    }
    switch (soundType) {
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    default: return 0;
    }
}
#pragma use_lmw_stmw off
BOOL nw4hbm::snd::detail::SoundArchiveFileReader::ReadSoundInfo(u32 index, nw4hbm::snd::SoundArchive::SoundInfo *info) const {
    register void *archive = *(void **)((u8 *)this + 0x28);
    register u32 soundIndex = index;
    register void *outInfo = info;
    register u8 *soundTable;
    register void *soundEntry;
    /* Look up the sound-info entry for an index and copy its ids into outInfo, handling both the
       current and legacy archive formats; returns FALSE when the table is absent or the index is out of range. */
    if (*((u8 *)archive + 1) != 0)
        Panic__Q26nw4hbm2dbFPCciPCce(&lbl_805598C8, 0x6F, lbl_80324DE4);
    soundTable = (u8 *)GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(*((u8 *)archive), *(u32 *)((u8 *)archive + 4), archive);
    if (soundTable == 0) { soundEntry = 0; goto finish; }
    if (soundIndex >= *(u32 *)soundTable) { soundEntry = 0; goto finish; }
    if (*(u16 *)((u8 *)this + 6) >= 0x101) {
        soundIndex <<= 3;
        archive = *(void **)((u8 *)this + 0x28);
        if (soundTable[soundIndex + 5] != 0)
            Panic__Q26nw4hbm2dbFPCciPCce(&lbl_805598D0, 0x6F, lbl_80324E10);
        soundEntry = GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(soundTable[soundIndex + 4], *(u32 *)(soundTable + soundIndex + 8), archive);
        goto finish;
    }
    {
        soundEntry = soundTable + (soundIndex << 3);
        archive = *(void **)((u8 *)this + 0x28);
        soundEntry = (void *)(*(u32 *)((u8 *)soundEntry + 8) + (u32)archive);
    }
finish:
    if (soundEntry == 0) return 0;
    *(u32 *)outInfo = *(u32 *)((u8 *)soundEntry + 4);
    *(u32 *)((u8 *)outInfo + 4) = *(u32 *)((u8 *)soundEntry + 8);
    *(u32 *)((u8 *)outInfo + 8) = *((u8 *)soundEntry + 0x15);
    *(u32 *)((u8 *)outInfo + 0xC) = *((u8 *)soundEntry + 0x14);
    return 1;
}
extern "C" s32 ReadSeqSoundInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive12SeqSoundInfo(void *reader, u32 soundId, void *seqSoundInfo);


extern "C" const char lbl_80324BA8[];
extern "C" char lbl_80559870;
extern "C" s32 ReadStrmSoundInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive13StrmSoundInfo(void *self, u32 index, void *outInfo);

extern "C" s32 ReadWaveSoundInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive13WaveSoundInfo(void *reader, u32 soundId, void *waveSoundInfo);


#pragma push
#pragma use_lmw_stmw off
/* Reads bank table entry `index` out of the sound archive's INFO chunk: resolves the
   data reference the entry holds (asserting it is a plain one) and returns the bank
   block's offset in info->offset. Returns 0 when the archive has no bank table or
   `index` is past its end. */
BOOL nw4hbm::snd::detail::SoundArchiveFileReader::ReadBankInfo(u32 index, nw4hbm::snd::SoundArchive::BankInfo *info) const {
    register void *bankRef = *(void **)((u8 *)this + 0x28);
    register const void *reader = this;
    register u32 bankIndex = index;
    register nw4hbm::snd::SoundArchive::BankInfo *outInfo = info;
    register u8 *bankTable;
    void *bank;

    if (*((u8 *)bankRef + 9) != 0)
        Panic__Q26nw4hbm2dbFPCciPCce(&lbl_80559858, 0x6F, lbl_80324B24);
    bankTable = (u8 *)GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(
        *((u8 *)bankRef + 8), *(u32 *)((u8 *)bankRef + 0xC), bankRef);
    if (bankTable == 0)
        bank = 0;
    else if (bankIndex >= *(u32 *)bankTable)
        bank = 0;
    else {
        bankIndex <<= 3;
        bankRef = *(void **)((u8 *)reader + 0x28);
        if (bankTable[bankIndex + 5] != 0)
            Panic__Q26nw4hbm2dbFPCciPCce(&lbl_80559860, 0x6F, lbl_80324B50);
        bank = GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(
            bankTable[bankIndex + 4], *(u32 *)(bankTable + bankIndex + 8), bankRef);
    }
    if (bank == 0)
        return 0;
    outInfo->offset = *(u32 *)((u8 *)bank + 4);
    return 1;
}
extern "C" s32 ReadPlayerInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive10PlayerInfo(void *self, u32 index, void *out);


extern "C" s32 ReadGroupInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive9GroupInfo(void *self, u32 groupIndex, void *out);


#pragma pop
extern "C" const char lbl_80324ACC[];
extern "C" const char lbl_80324D34[];
extern "C" const char lbl_80324D60[];
extern "C" char lbl_80559848;
extern "C" char lbl_805598B8;
extern "C" char lbl_805598C0;
extern "C" char lbl_80559848, lbl_805598B8, lbl_805598C0;
#pragma use_lmw_stmw off
extern "C" s32 ReadGroupItemInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlUlPQ46nw4hbm3snd12SoundArchive13GroupItemInfo(void *self, u32 groupIndex, u32 itemIndex, void *out);

#pragma scheduling on
extern "C" s32 ReadSoundArchivePlayerInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFPQ46nw4hbm3snd12SoundArchive22SoundArchivePlayerInfo(const void *reader, void *playerInfo);

extern "C" const char lbl_80324CDC[];
extern "C" char lbl_805598A8;
extern "C" const char lbl_80324D08[];
extern "C" char lbl_805598B0;



extern "C" s32 GetGroupCount__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFv(void *reader);


extern "C" const char lbl_80559898;
extern "C" const char lbl_80559888;
extern "C" const char lbl_80559890;
extern "C" const char lbl_80559810;
extern "C" const char lbl_80324C84[];
extern "C" const char lbl_80324C2C[];
extern "C" const char lbl_80324C58[];
extern "C" const char lbl_80321F50[];
#pragma scheduling reset
extern "C" s32 ReadFileInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive8FileInfo(void *self, u32 fileIndex, void *out);

extern "C" s32 ReadFilePos__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlUlPQ46nw4hbm3snd12SoundArchive7FilePos(void *arg0, u32 fileIndex, u32 playerIndex, void *filePos);

extern "C" int strcmp(const char *, const char *);
extern "C" const char lbl_80324A8C[]; /* "NW4HBM:Failed assertion id < mStringTable->offsetTable.count" */
#pragma push
#pragma scheduling on
/* nw4hbm::snd::detail::SoundArchiveFileReader::ConvertLabelStringToId: looks a label
   string up in the archive's string trie and returns the sound id stored at the leaf it
   leads to, or InvalidSoundId when the archive holds no such sound -- the tree is
   missing, its root index is out of range, or the string the archive stores for the
   leaf's label id is not the one asked for.  The trie holds one node per bit of the
   labels it was built from: an inner node tests that bit of `labelString' and walks to
   the child for 0 or for 1. */
s32 nw4hbm::snd::detail::SoundArchiveFileReader::ConvertLabelStringToId(const nw4hbm::snd::SoundArchive::StringTree *stringTree, const char *labelString) const {
    const char *str = labelString;
    const StringTreeLayout *tree = (const StringTreeLayout *)stringTree;
    const SoundArchiveFileReaderLayout *reader = (const SoundArchiveFileReaderLayout *)this;
    const StringTreeNodeLayout *node;
    if (tree == 0) return InvalidSoundId;
    u32 rootIndex = tree->nodeCount;
    if (rootIndex >= tree->maxNodeCount) return InvalidSoundId;
    node = &tree->nodes[rootIndex];
    s32 length = strlen(str);
    while ((node->flags & StringTreeNodeIsLeaf) == 0) {
        s32 bitPos = node->bitIndex;
        s32 byteIndex = bitPos >> 3;
        s32 bitIndex = bitPos & 7;
        s32 child;
        if (byteIndex < length && (((s8)str[byteIndex] & (1 << (7 - bitIndex))) != 0))
            child = node->oneChild;
        else
            child = node->zeroChild;
        node = &tree->nodes[child];
    }
    /* The walk is over; `tree' now holds the leaf's label id, kept in the same variable.
       InvalidLabelId, and a label id past the string table's count (asserted below),
       mean the string is not a label of this archive. */
    tree = (const StringTreeLayout *)node->labelId;
    const char *label;
    u32 labelIdTest = (u32)tree + 0x10000; /* 0xFFFF for InvalidLabelId */
    if (labelIdTest == 0xFFFF) {
        label = 0;
    } else {
        SoundArchiveLabelTableLayout *table = reader->labelTable;
        if (table == 0) {
            label = 0;
        } else {
            /* NW4HBM_ASSERT(id < mStringTable->offsetTable.count) */
            if ((u32)tree >= table->count)
                Panic__Q26nw4hbm2dbFPCciPCce(lbl_80324868, 0x1BA, lbl_80324A8C);
            table = *(SoundArchiveLabelTableLayout * volatile *)((u8 *)reader + 0x30);
            const char *base = reader->stringBase;
            u32 offset = table->labelOffsets[(u32)tree];
            if (offset == 0) {
                label = 0; /* the label has no string */
            } else {
                label = (const char *)(offset + (u32)base);
            }
        }
    }
    if (strcmp(str, label) == 0)
        return node->soundId;
    return InvalidSoundId;
}
#pragma pop

extern "C" u64 lbl_8055DE50;
extern "C" u64 lbl_8055DE54;
#pragma push
#pragma scheduling on
/* Resolve the sound-info offset for a sound id.  Returns the 64-bit offset stored in the
   resolved sound data (archive format >= 0x101), or a packed {type, ext, offset+0x1C}
   reference for legacy entries.  Returns the invalid sentinel when the sound table is
   absent or the index is out of range. */
u64 nw4hbm::snd::detail::SoundArchiveFileReader::impl_GetSoundInfoOffset(u32 soundId) const {
    register u8 *archiveRef = *(u8 **)((u8 *)this + 0x28);
    register u32 index = soundId;
    register u8 *soundTable;
    u8 *soundEntry;
    u8 *soundData;
    if (archiveRef[1] != 0)
        Panic__Q26nw4hbm2dbFPCciPCce(&lbl_805598C8, 0x6F, lbl_80324DE4);
    soundTable = (u8 *)GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(archiveRef[0], *(u32 *)(archiveRef + 4), archiveRef);
    if (soundTable == 0)
        return lbl_8055DE50;
    if (index >= *(u32 *)soundTable)
        return lbl_8055DE50;
    if (*(u16 *)((u8 *)this + 6) >= 0x101) {
        index <<= 3;
        archiveRef = *(u8 **)((u8 *)this + 0x28);
        if (soundTable[index + 5] != 0)
            Panic__Q26nw4hbm2dbFPCciPCce(&lbl_805598D0, 0x6F, lbl_80324E10);
        soundEntry = soundTable + index;
        soundData = (u8 *)GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(soundEntry[4], *(u32 *)(soundEntry + 8), archiveRef);
        if (soundData == 0)
            return lbl_8055DE50;
        return *(u64 *)(soundData + 0x18);
    }
    soundEntry = soundTable + index * 8;
    struct Result { u8 type; u8 ext; u16 pad; u32 offset; } result;
    result.type = soundEntry[4];
    result.ext = soundEntry[5];
    result.offset = *(u32 *)(soundEntry + 8) + 0x1C;
    return *(u64 *)&result;
}
#pragma pop
// detail::SoundArchiveLoader::FileBuffer: a reusable 0x220-byte file-reading
// buffer with an embedded mutex, the id it was set up for and the stream it is
// currently reading (null while idle).
struct SoundFileBufferLayout {
    u8 mutexArea[0x18];    // 0x00 embedded OSMutex, initialised by OSInitMutex
    s32 setupId;           // 0x18 id this buffer is set up for
    u8 pad[0x21C - 0x1C];  // 0x1C
    s32 currentStream;     // 0x21C stream being read; null when idle
};

extern "C" void *setupSoundFileBuffer(void *buffer, s32 setupId);


extern "C" s32 deleteObjectIfDeleting14(s32 object, s32 shouldDelete);


extern "C" const char lbl_80324E40[];
extern "C" const char lbl_80324E5C[];
#define kLoaderSourceFile lbl_80324E40 /* "snd_SoundArchiveLoader.cpp" */
#define kMsgNullAllocator lbl_80324E5C  /* "NW4HBM:Pointer must not be NULL (allocater)" */
/* SoundArchive::ReadGroupInfo(u32 group, GroupInfo*): the archive-level wrapper
   around the file reader's method, currently unnamed as soundArchiveReadGroupInfo. */
#define ReadGroupInfo__Q36nw4hbm3snd12SoundArchiveCFUlPQ46nw4hbm3snd12SoundArchive9GroupInfo soundArchiveReadGroupInfo

// The stream a SoundArchive opens for the loader: detail::OpenFileStream,
// OpenGroupStream and OpenGroupWaveDataStream all return one.  The two leading
// destructor slots put the first declared method at 0x8, so the offsets in the
// comments are the vtable slots the loaders' calls use; only the slots they call
// are named.  A stream is usable once IsOpen() and IsReady() both say so, and
// the loader keeps the one it is reading in its own field 0x21C so Cancel() can
// stop it.
struct ArchiveStream {
    virtual void f0();                        // 0x08
    virtual void f1();                        // 0x0C
    virtual void Close();                     // 0x10
    virtual s32 Read(void *dst, u32 size);    // 0x14
    virtual void f4();                        // 0x18
    virtual void f5();                        // 0x1C
    virtual void f6();                        // 0x20
    virtual void f7();                        // 0x24
    virtual void f8();                        // 0x28
    virtual s32 IsOpen();                     // 0x2C
    virtual void f10();                       // 0x30
    virtual void f11();                       // 0x34
    virtual void f12();                       // 0x38
    virtual void f13();                       // 0x3C
    virtual u32 GetSize();                    // 0x40
    virtual void Seek(s32 offset, s32 origin);// 0x44
    virtual void f16();                       // 0x48
    virtual void f17();                       // 0x4C
    virtual s32 IsReady();                      // 0x50
};

#pragma push
#pragma use_lmw_stmw off
extern "C" void *LoadGroup__Q46nw4hbm3snd6detail18SoundArchiveLoaderFUlPQ36nw4hbm3snd22SoundMemoryAllocatablePPvUl(void *self, u32 groupId, void *allocator, void **outWave, u32 blockSize);

#pragma pop
extern "C" void OSLockMutex(void *);
extern "C" void OSUnlockMutex(void *);
extern "C" void *detail_OpenFileStream__Q36nw4hbm3snd12SoundArchiveCFUlPvi(void *, unsigned long, void *, int);
#pragma push
#pragma use_lmw_stmw off

#pragma pop
extern "C" void DCStoreRange(void *, u32);
extern "C" void *LoadFile__Q46nw4hbm3snd6detail18SoundArchiveLoaderFUlPQ36nw4hbm3snd22SoundMemoryAllocatable(void *self, unsigned int fileId, void *allocator);


extern "C" void Cancel__Q46nw4hbm3snd6detail18SoundArchiveLoaderFv(void *loader);


extern "C" const char lbl_803256E8[];
extern "C" const char lbl_803256D8[];
extern "C" const char lbl_803256B0[];
extern "C" const char lbl_803256C0[];
extern "C" const char lbl_80323750[];
extern "C" const char lbl_803237B8[];
extern "C" void RegisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(void *, void *);

void Cancel__Q46nw4hbm3snd6detail18SoundArchiveLoaderFv_old(void *self) {
    class Sound {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual s32 m8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void m16();
        virtual void m17(s32, s32);
        virtual void v18();
        virtual s32 Check();
    };

    Sound *sound = *(Sound **)((u8 *)self + 0x21C);
    if (sound && sound->Check()) {
        sound = *(Sound **)((u8 *)self + 0x21C);
        if (sound->m8()) {
            sound = *(Sound **)((u8 *)self + 0x21C);
            sound->m17(0, 0);
        } else {
            sound = *(Sound **)((u8 *)self + 0x21C);
            sound->m16();
        }
    }
}

extern "C" void *__dt__Q36nw4hbm3snd18SoundArchivePlayerFv(void *self, s32 flag);


extern "C" s32 SetupMram__Q36nw4hbm3snd18SoundArchivePlayerFPCQ36nw4hbm3snd12SoundArchivePvUl(void *self, const void *archive, void *buffer, u32 size);
extern "C" void Setup__Q46nw4hbm3snd6detail14StrmBufferPoolFPvUli(void *this_, void *buffer, u32 size, s32 count);
struct SetupStrings { char file; char _pad1[0x1B]; char m1C[0x28]; char m44[0x2C]; char m70[0x30]; char mA0[8]; };
#pragma push
#pragma use_lmw_stmw off

#pragma pop
extern "C" void* __dt__Q36nw4hbm3snd11SoundPlayerFv(void*, s32);
extern "C" void resetSoundSubobjectQueue(void*);
extern "C" void DestroyImpl__Q46nw4hbm3snd6detail8PoolImplFPvUl(void*, void*, u32);
extern "C" void destroyMmlSeqTrackAllocator(void*, void*, u32);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char*, s32, const char*, ...) __attribute__((noreturn));
extern "C" const char lbl_80325ABC[];
extern "C" const char lbl_80325AE8[];
extern "C" const char lbl_80325B00[];
extern "C" const char lbl_80325B2C[];
extern "C" const char lbl_80325B44[];
extern "C" const char lbl_80325B70[];

extern "C" u32 CreateImpl__Q46nw4hbm3snd6detail8PoolImplFPvUlUl(void*, void*, u32, u32);
extern "C" u32 initMmlSeqTrackAllocator(void*, void*, u32);
extern "C" s32 soundArchiveGetPlayerInfo(void*);
extern "C" s32 SetupSoundPlayer__Q36nw4hbm3snd18SoundArchivePlayerFPCQ36nw4hbm3snd12SoundArchivePPvPv(void*, void*, void**, void*);
extern "C" const char lbl_80325AA4[];
extern "C" const char lbl_80325A78[];
extern "C" const char lbl_80325A1C[];
extern "C" const char lbl_803259F0[];
extern "C" const char lbl_80325A60[];
extern "C" const char lbl_80325A34[];
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling on
extern "C" s32 SetupMram__Q36nw4hbm3snd18SoundArchivePlayerFPCQ36nw4hbm3snd12SoundArchivePvUl(void *self, const void *archive, void *buffer, u32 size);

#pragma pop
extern "C" void __ct__Q36nw4hbm3snd11SoundPlayerFv(void *);
extern "C" void SetPlayableSoundCount__Q36nw4hbm3snd11SoundPlayerFi(void *, s32);
extern "C" void detail_SetPlayableSoundLimit__Q36nw4hbm3snd11SoundPlayerFi(void *, s32);
extern "C" void *__ct__Q36nw4hbm3snd9SoundHeapFv(void *);
extern "C" void soundHeapCreate(void *);
extern "C" void detail_AppendPlayerHeap__Q36nw4hbm3snd11SoundPlayerFPQ46nw4hbm3snd6detail10PlayerHeap(void *, void *);
extern "C" unsigned char lbl_803257A0[];
#pragma opt_propagation reset
extern "C" s32 SetupSoundPlayer__Q36nw4hbm3snd18SoundArchivePlayerFPCQ36nw4hbm3snd12SoundArchivePPvPv(void *self, void *archive, void **pBuf, void *end);


#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" s32 detail_GetFileAddress__Q36nw4hbm3snd18SoundArchivePlayerCFUl(void *self, u32 fileId);

#pragma cplusplus reset
#pragma pop

#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" s32 detail_GetFileWaveDataAddress__Q36nw4hbm3snd18SoundArchivePlayerCFUl_800F6490(void *self, u32 fileId) {
    u32 filePos[2];
    u32 wavePos[4];
    u32 fileInfo[4];
    /* Resolve the wave-data address for a sound archive file id: try archive
       lookup (vtable f2) and optional alt source (f1) at +0x6C, read file info/
       positions, map group index through wave table at +0x14 (warn on missing
       table, lbl_80324E88/snd_SoundArchivePlayer.cpp:0x366 with
       lbl_803251B0 "Failed to SoundArchivePlayer::GetGroupWaveDataAddress..."),
       return group base (+8) + wave item offset (wavePos[3]). */
    u8 *obj = (u8 *)self;
    s32 result = ((DummySoundArchiveLookup *)*(void **)(obj + 0x10))->f2();
    if (result != 0)
        return result;

    void *source = *(void **)(obj + 0x6C);
    if (source != 0) {
        result = ((DummySoundArchiveLookup *)source)->f1(fileId);
        if (result != 0)
            return result;
    }

    typedef s32 (*ReadFileInfoFn)(void *, u32, void *);
    typedef s32 (*ReadFilePosFn)(void *, u32, u32, void *);
    typedef s32 (*ReadGroupItemInfoFn)(void *, u32, u32, void *);
    if (((ReadFileInfoFn)soundArchiveReadFileInfo)(*(void **)(obj + 0x10), fileId, fileInfo) == 0)
        return 0;

    u32 groupBase;
    u32 index = 0;
    while (index < fileInfo[3]) {
        if (((ReadFilePosFn)soundArchiveReadFilePos)(*(void **)(obj + 0x10), fileId, index, filePos) != 0) {
            u32 groupIndex = filePos[0];
            u32 *waveTable = *(u32 **)(obj + 0x14);
            if (waveTable == 0) {
                if (waveTable == 0)
                    Warning__Q26nw4hbm2dbFPCciPCce(lbl_80324E88, 0x366, lbl_803251B0);
                groupBase = 0;
            } else if (groupIndex >= waveTable[0]) {
                groupBase = 0;
            } else {
                groupBase = *(u32 *)((u8 *)waveTable + groupIndex * 8 + 8);
            }
            if (groupBase != 0 &&
                ((ReadGroupItemInfoFn)soundArchiveReadGroupItemInfo)(*(void **)(obj + 0x10), filePos[0], filePos[1], wavePos) != 0)
                return groupBase + wavePos[3];
        }
        index++;
    }
    return 0;
}
#pragma cplusplus reset
#pragma pop

extern "C" void DetachSound__Q34nw4hbm3snd11SoundHandleFv(void **);
extern "C" void detail_AttachSound__Q36nw4hbm3snd11SoundHandleFPQ46nw4hbm3snd6detail10BasicSound(void **, void *);
extern "C" void setSoundId(void *, s32);
extern "C" void *allocSeqSound(s32, s32, s32, s32, s32, s32, void *);
#define allocStreamSound allocStrmSoundInstance
extern "C" void *allocStreamSound(s32, s32, s32, s32, s32, s32, void *);
#define allocWaveSound allocWaveSoundInstance
extern "C" void *allocWaveSound(s32, s32, s32, s32, s32, s32, void *);
extern "C" const char sStrmNotNullPMsg[];
extern "C" const char sStrmLinkListFile[];
extern "C" const char sStrmNotNullPMsg2[];
extern "C" const char sStrmLinkListFile2[];
extern "C" const char lbl_803258D0[];
extern "C" const char lbl_803258F4[];
extern "C" const char lbl_80325900[];
extern "C" const char lbl_80325924[];
extern "C" const char lbl_80325DC0[];
extern "C" const char lbl_80325DE4[];
extern "C" const char lbl_80325DF0[];
extern "C" const char lbl_80325E14[];
extern "C" const char lbl_80325E20[];
extern "C" const char lbl_80325E44[];
extern "C" const char lbl_8032606C[];
extern "C" const char lbl_80326094[];
extern "C" const char lbl_803260AC[];
extern "C" const char lbl_803260F0[];
extern "C" u8 kNullPointerMsg_2[];
extern "C" u8 kLinkListHFile_2[];
extern "C" u8 kNullPointerMsg_3[];
extern "C" u8 kLinkListHFile_3[];
extern "C" void *AllocImpl__Q44nw4r3snd6detail8PoolImplFv(void *);
extern "C" void setSoundAllocArgs(void *, void *, s32, void *, s32);
extern "C" void fn_800EC1A4(void *);
extern "C" void *constructStrmSound(void *, void *);
extern "C" void InsertSoundList__Q46nw4hbm3snd6detail19ExternalSoundPlayerFPQ46nw4hbm3snd6detail10BasicSound(void *, void *);
extern "C" void Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListImpl8Iterator(void *, void **, void *);
extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(void *, s32 *);
extern "C" u32 OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(u32);
extern "C" void OSLockMutex(void *);
extern "C" void OSUnlockMutex(void *);
extern "C" s32 PrepareSeqImpl__Q36nw4hbm3snd18SoundArchivePlayerFPQ46nw4hbm3snd6detail8SeqSoundPCQ46nw4hbm3snd12SoundArchive9SoundInfoPCQ46nw4hbm3snd12SoundArchive12SeqSoundInfoi(void *, void *, void *, void *, s32);
extern "C" s32 Prepare__Q46nw4hbm3snd6detail9StrmSoundFPQ46nw4hbm3snd6detail14StrmBufferPoolQ56nw4hbm3snd6detail10StrmPlayer15StartOffsetTypeliPQ56nw4hbm3snd6detail10StrmPlayer12StrmCallbackUl(void *, void *, s32, s32, s32, void *, u32);
extern "C" s32 Prepare__Q46nw4hbm3snd6detail9WaveSoundFPCvliPCQ56nw4hbm3snd6detail8WsdTrack11WsdCallbackUl(void *, void *, s32, void *, u32);
extern "C" void SetChannelPriority__Q46nw4hbm3snd6detail9WaveSoundFi_800FFC9C(void *, s32);
extern "C" s32 detail_GetFileAddress__Q36nw4hbm3snd18SoundArchivePlayerCFUl(void *, u32);
extern "C" f32 lbl_805610A8;
extern "C" void DetachSound__Q34nw4r3snd11SoundHandleFv(void **);
#pragma dont_inline on
extern "C" s32 fn_800F65F0(void *arg0, void **arg1, u32 arg2, s32 arg3, s32 arg4, s32 arg5, void *arg6, s32 arg7) {
    register const char *fileName = lbl_80324E88;

    union {
        struct {
            u8 strmInfo[0x30];
            u8 fileBuffer[0x200];
        } main;
        struct {
            u8 pad0[8];
            u8 waveInfo[8];
            u32 seqInfo[2];
            u8 pad1[8];
            u32 soundInfo[3];
        } local;
    } stack;
    register s32 startOffset;
    void *stream;
    void *sound;
    register s32 soundCount;
    register s32 startPosition;
    register s32 playerIndex;
    register u32 soundIndex;
    register s32 loop;
    register s32 result;
    register s32 soundType;
    register s32 priority;

    if (!arg1) {
        Panic__Q26nw4hbm2dbFPCciPCce(fileName, 0x39F, fileName + 0x480);
    }
    if (*(void **)((u8 *)arg0 + 0x10) == 0) {
        result = 0;
    } else {
        result = isFieldNonzero(*(void **)((u8 *)arg0 + 0x10));
    }
    if (!result) {
        return 7;
    }
    if (*arg1 != 0) {
        DetachSound__Q34nw4r3snd11SoundHandleFv(arg1);
    }
    if (((s32 (*)(void *, u32, void *))soundArchiveReadSoundInfo)(*(void **)((u8 *)arg0 + 0x10), arg2, stack.local.soundInfo) == 0) {
        return 3;
    }
    soundIndex = stack.local.soundInfo[1];
    soundCount = stack.local.soundInfo[2];
    startPosition = 1;
    playerIndex = 0;
    startOffset = 1;
    if (arg6 != 0) {
        register u32 value = *(u32 *)((u8 *)arg6 + 8);
        if (value != -1U) {
            soundIndex = value;
        }
        result = *(s32 *)((u8 *)arg6 + 0xC);
        if (result >= 0) {
            soundCount = result;
        }
        startPosition = *(u32 *)((u8 *)arg6 + 0);
        playerIndex = *(s32 *)((u8 *)arg6 + 4);
        startOffset = *(s32 *)((u8 *)arg6 + 0x10);
    }
    loop = soundCount;
    if (arg5 != 0) {
        loop = soundCount - 1;
    }
    if (soundIndex >= *(u32 *)((u8 *)arg0 + 0x70)) {
        Panic__Q26nw4hbm2dbFPCciPCce(fileName, 0x2B2, fileName + 0x240, soundIndex, 0);
    }
    sound = (u8 *)*(void **)((u8 *)arg0 + 0x74) + soundIndex * 0x48;
    soundType = ((s32 (*)(void *, u32))soundArchiveGetSoundType)(*(void **)((u8 *)arg0 + 0x10), arg2);
    switch (soundType) {
    case 1:
        if (((s32 (*)(void *, u32, void *))soundArchiveReadSeqSoundInfo)(*(void **)((u8 *)arg0 + 0x10), arg2, stack.local.seqInfo) == 0) {
            return 3;
        }
        sound = allocSeqSound((s32)sound, soundCount, loop, arg3, arg4, arg2, (u8 *)arg0 + 0x78);
        if (sound == 0) {
            return 1;
        }
        setSoundId(sound, arg2);
        result = PrepareSeqImpl__Q36nw4hbm3snd18SoundArchivePlayerFPQ46nw4hbm3snd6detail8SeqSoundPCQ46nw4hbm3snd12SoundArchive9SoundInfoPCQ46nw4hbm3snd12SoundArchive12SeqSoundInfoi(arg0, sound, stack.local.soundInfo, stack.local.seqInfo, startOffset);
        if (result != 0) {
            ((DummyStrmLoadStream *)sound)->f10();
        } else {
            goto attach;
        }
        return result;
    case 2:
        if (((s32 (*)(void *, u32, void *))soundArchiveReadStrmSoundInfo)(*(void **)((u8 *)arg0 + 0x10), arg2, stack.main.strmInfo) == 0) {
            return 3;
        }
        stream = detail_OpenFileStream__Q36nw4hbm3snd12SoundArchiveCFUlPvi(*(void **)((u8 *)arg0 + 0x10), stack.local.soundInfo[0], stack.main.fileBuffer, 0x200);
        if (stream == 0) {
            return 6;
        }
        ((DummyStrmLoadStream *)stream)->f4();
        sound = allocStreamSound((s32)sound, soundCount, loop, arg3, arg4, arg2, (u8 *)arg0 + 0x88);
        if (sound == 0) {
            return 1;
        }
        setSoundId(sound, arg2);
        s32 startFlag = 0;
        if (startPosition == 1) {
            startFlag = 1;
        }
        if (Prepare__Q46nw4hbm3snd6detail9StrmSoundFPQ46nw4hbm3snd6detail14StrmBufferPoolQ56nw4hbm3snd6detail10StrmPlayer15StartOffsetTypeliPQ56nw4hbm3snd6detail10StrmPlayer12StrmCallbackUl(sound, (u8 *)arg0 + 0xA8, startFlag, playerIndex, startOffset, (u8 *)arg0 + 0x48, stack.local.soundInfo[0]) == 0) {
            result = 0xFF;
        } else {
            ((DummyStrmLoadStream *)sound)->f13((f32)*(s32 *)(stack.main.strmInfo + 0x2C) / lbl_805610A8);
            result = 0;
        }
        if (result == 0) {
            goto attach;
        }
        ((DummyStrmLoadStream *)sound)->f10();
        return result;
    case 3:
        if (((s32 (*)(void *, u32, void *))soundArchiveReadWaveSoundInfo)(*(void **)((u8 *)arg0 + 0x10), arg2, stack.local.waveInfo) == 0) {
            return 3;
        }
        sound = allocWaveSound((s32)sound, soundCount, loop, arg3, arg4, arg2, (u8 *)arg0 + 0x98);
        if (!sound) {
            return 1;
        }
        setSoundId(sound, arg2);
        if ((void *)stack.local.waveInfo == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(fileName, 0x4ED, fileName + 0x4AC);
        }
        void *fileAddress = (void *)detail_GetFileAddress__Q36nw4hbm3snd18SoundArchivePlayerCFUl(arg0, stack.local.soundInfo[0]);
        if (fileAddress == 0) {
            result = 4;
        } else if (((s32 (*)(void *, void *, void *, s32, void *, u32))Prepare__Q46nw4hbm3snd6detail9WaveSoundFPCvliPCQ56nw4hbm3snd6detail8WsdTrack11WsdCallbackUl)(sound, fileAddress, (void *)(u32)*(u32 *)stack.local.waveInfo, startOffset, (u8 *)arg0 + 0x40, stack.local.soundInfo[0]) == 0) {
            result = 0xFF;
        } else {
            ((DummyStrmLoadStream *)sound)->f13((f32)*(s32 *)(stack.main.strmInfo + 0x2C) / lbl_805610A8);
            priority = *(s32 *)(stack.local.waveInfo + 4);
            SetChannelPriority__Q46nw4hbm3snd6detail9WaveSoundFi_800FFC9C(sound, priority);
            result = 0;
        }
        if (result == 0) {
            goto attach;
        }
        ((DummyStrmLoadStream *)sound)->f10();
        return result;
    default:
        return 3;
    }

attach:
    detail_AttachSound__Q36nw4hbm3snd11SoundHandleFPQ46nw4hbm3snd6detail10BasicSound(arg1, sound);
    return 0;
}


extern "C" s32 Setup__Q46nw4hbm3snd6detail8SeqSoundFPQ46nw4hbm3snd6detail17SeqTrackAllocatorUliPQ46nw4hbm3snd6detail14NoteOnCallback(void *, void *, unsigned long, int, void *);
extern "C" void SetChannelPriority__Q46nw4hbm3snd6detail8SeqSoundFi(void *, int);
extern "C" void Prepare__Q46nw4hbm3snd6detail8SeqSoundFPCvl(void *, const void *, s32);
extern "C" void Prepare__Q46nw4hbm3snd6detail8SeqSoundFPCQ56nw4hbm3snd6detail8SeqSound15SeqLoadCallbackUl(void *, const void *, unsigned long);
extern "C" f64 lbl_805610B0;
extern "C" const char lbl_80325334[];
#pragma use_lmw_stmw off
extern "C" s32 PrepareSeqImpl__Q36nw4hbm3snd18SoundArchivePlayerFPQ46nw4hbm3snd6detail8SeqSoundPCQ46nw4hbm3snd12SoundArchive9SoundInfoPCQ46nw4hbm3snd12SoundArchive12SeqSoundInfoi(void *player, void *seqSound, void *soundInfo, void *seqSoundInfo, s32 offset);

extern "C" void *LoadGroup__Q46nw4hbm3snd6detail18SoundArchiveLoaderFUlPQ36nw4hbm3snd22SoundMemoryAllocatablePPvUl(void *, u32, void *, void **, u32);
#pragma push
#pragma use_lmw_stmw off
extern "C" BOOL fn_800F6C7C(void *arg0, u32 arg1, void *arg2, u32 arg3)
{
  const char *fileName = lbl_80324E88;
  void *waveDataAddress;
  u8 loader[0x220];
  u32 *table;
  void *temp;
  temp = *((void * volatile *) (((u8 *) arg0) + 0x10));
  if (temp == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(lbl_80324E88, 0x518, fileName + 0x2A0);
  }
  if (arg3 & 0x1F)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(lbl_80324E88, 0x519, fileName + 0x4D4, arg3);
  }
  {
    void *archive = *((void * volatile *) (((u8 *) arg0) + 0x10));
    if ((archive == 0 ? 0 : isFieldNonzero(archive)) == 0)
    {
      return 0;
    }
  }
  if (arg1 >= ((u32) soundArchiveGetGroupCount(*((void * volatile *) (((u8 *) arg0) + 0x10)))))
  {
    return 0;
  }
  table = *((u32 **) (((u8 *) arg0) + 0x14));
  u32 loaded;
  if (table == 0)
  {
    if (table == 0)
    {
      Warning__Q26nw4hbm2dbFPCciPCce(lbl_80324E88, 0x333, fileName + 0x2D0);
    }
    loaded = 0;
  }
  else
    if (arg1 >= table[0])
  {
    loaded = 0;
  }
  else
  {
    loaded = *((u32 *) ((((u8 *) table) + (arg1 * 8)) + 4));
  }
  if (loaded != 0)
  {
    return 1;
  }
  if (arg2 == 0)
  {
    return 0;
  }
  setupSoundFileBuffer(loader, (s32) (*((void * volatile *) (((u8 *) arg0) + 0x10))));
  arg3 = (u32) LoadGroup__Q46nw4hbm3snd6detail18SoundArchiveLoaderFUlPQ36nw4hbm3snd22SoundMemoryAllocatablePPvUl(loader, arg1, arg2, &waveDataAddress, arg3);
  if (arg3 == 0)
  {
    deleteObjectIfDeleting14((s32) loader, -1);
    return 0;
  }
  table = *((u32 * volatile *) (((u8 *) arg0) + 0x14));
  if (table == 0)
  {
    if (table == 0)
    {
      Warning__Q26nw4hbm2dbFPCciPCce(lbl_80324E88, 0x34D, fileName + 0x388);
    }
  }
  else
  {
    if (arg1 >= table[0])
    {
      Panic__Q26nw4hbm2dbFPCciPCce(lbl_80324E88, 0x351, fileName + 0x3E0, arg1, 0);
    }
    table = *((u32 * volatile *) (((u8 *) arg0) + 0x14));
    *((u32 *) ((((u8 *) table) + (arg1 * 8)) + 4)) = arg3;
  }
  arg3 = (u32) waveDataAddress;
  table = *((u32 * volatile *) (((u8 *) arg0) + 0x14));
  if (table == 0)
  {
    if (table == 0)
    {
      Warning__Q26nw4hbm2dbFPCciPCce(fileName, 0x380, fileName + 0x420);
    }
  }
  else
  {
    if (arg1 >= table[0])
    {
      Panic__Q26nw4hbm2dbFPCciPCce(fileName, 0x384, fileName + 0x3E0, arg1, 0);
    }
    table = *((u32 * volatile *) (((u8 *) arg0) + 0x14));
    *((u32 *) ((((u8 *) table) + (arg1 * 8)) + 8)) = arg3;
  }
  deleteObjectIfDeleting14((s32) loader, -1);
  return 1;
}
#pragma pop
/* nw4r::snd::SoundArchivePlayer::InvalidateData(const void *start,
   const void *end) -- clears the loaded FILE DATA address of every sound group
   whose group data sits inside the address range [start, end] (inclusive), so
   those groups are read back from the archive the next time they play; used
   when a sound memory pool is handed back.  The sibling clone at 0x800F6F18
   clears the group's wave-data address instead.  The table's count word sits
   one word before the first record, so walking it in 8-byte steps from its base
   reaches each record four bytes later. */
extern "C" void InvalidateData__Q34nw4r3snd18SoundArchivePlayerFPCvPCv(void* self, u32 start, u32 end) {
    struct GroupLoadStatus { void* file_data_address; void* wave_data_address; };
    struct LoadStatusTable { u32 count; struct GroupLoadStatus entries[1]; };
    if (*(struct LoadStatusTable**)((u8*)self + 0x14) == 0) return;
    u32 offset;
    struct LoadStatusTable* table;
    u32 index;
    void* null_address;
    index = 0;
    offset = 0;
    null_address = 0;
    goto loop_check;
    do {
        struct GroupLoadStatus* entry = &((struct LoadStatusTable*)((u8*)table + offset))->entries[0];
        u32 value = (u32)entry->file_data_address;
        if (!(start > value) && !(value > end)) entry->file_data_address = null_address;
        offset += 8;
        ++index;
    loop_check:
        /* the table is read again every pass: the store above may alias it */
        table = *(struct LoadStatusTable**)((u8*)self + 0x14);
    } while (index < table->count);
}
/* nw4r::snd::SoundArchivePlayer::InvalidateData(const void *start,
   const void *end) -- variant that clears the loaded WAVE DATA address of every
   sound group whose wave data lies inside the address range [start, end]
   (inclusive), so those groups are read back from the archive the next time
   they play; used when a sound memory pool is handed back.  The sibling clone
   at 0x800F6EC4 clears the group's file-data address instead.  The table's
   count word sits one word before the first record, so walking it in 8-byte
   steps from its base reaches each record four bytes later. */
extern "C" void InvalidateData__Q34nw4r3snd18SoundArchivePlayerFPCvPCv_800F6F18(void* self, u32 start, u32 end) {
    struct GroupLoadStatus { void* file_data_address; void* wave_data_address; };
    struct LoadStatusTable { u32 count; struct GroupLoadStatus entries[1]; };
    if (*(struct LoadStatusTable**)((u8*)self + 0x14) == 0) return;
    u32 offset;
    struct LoadStatusTable* table;
    u32 index;
    void* null_address;
    index = 0;
    offset = 0;
    null_address = 0;
    goto loop_check;
    do {
        struct GroupLoadStatus* entry = &((struct LoadStatusTable*)((u8*)table + offset))->entries[0];
        u32 value = (u32)entry->wave_data_address;
        if (!(start > value) && !(value > end)) entry->wave_data_address = null_address;
        offset += 8;
        ++index;
    loop_check:
        /* the table is read again every pass: the store above may alias it */
        table = *(struct LoadStatusTable**)((u8*)self + 0x14);
    } while (index < table->count);
}

#pragma push
#pragma use_lmw_stmw off
extern "C" const char lbl_80325698[];
extern "C" void *TaskManager_GetInstance(void);
extern "C" u32 getTaskHeapSizeWord(void *manager);
extern "C" void *Alloc__Q46nw4hbm3snd6detail11TaskManagerFv(void *manager);
extern "C" void AppendTask__Q46nw4hbm3snd6detail11TaskManagerFPQ46nw4hbm3snd6detail4TaskQ56nw4hbm3snd6detail11TaskManager12TaskPriority(void *manager, void *task, s32 priority);
extern "C" void *GetInstance__Q46nw4hbm3snd6detail10TaskThreadFv(void);
extern "C" void wakeSoundTaskThread(void *arg0);
extern "C" const char lbl_80324E88[];
extern "C" s32 fn_800F6F6C(void *arg0, s32 arg1, s32 arg2, void *arg3) {
    struct Scratch { s32 bankInfo[4]; s32 seqInfo[4]; } scratch;
    u32 panicBase = (u32)lbl_80324E88;
    void *soundArchive = *(void **)((u8 *)arg0 + 4);
    void *archive2;
    void *manager;
    void *task;
    s32 value;
    s32 has;
    if (*(void **)((u8 *)soundArchive + 0x10) == 0) {
        has = 0;
    } else {
        has = isFieldNonzero(*(void **)((u8 *)soundArchive + 0x10));
    }
    if (has == 0) return 1;
    archive2 = *(void * volatile *)((u8 *)arg0 + 4);
    if (*(s32 *)((u8 *)archive2 + 0x10) == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)panicBase, 0x2AC, (const char *)(panicBase + 0x288));
    }
    archive2 = *(void **)((u8 *)archive2 + 0x10);
    value = *(s32 *)((u8 *)arg3 + 0x78);
    if (((s32 (*)(void *, s32, s32 *))soundArchiveReadSoundInfo)(archive2, value, scratch.seqInfo) == 0) {
        return 1;
    }
    if (((s32 (*)(void *, s32, s32 *))soundArchiveReadSeqSoundInfo)(archive2, value, scratch.bankInfo) == 0) {
        return 1;
    }
    value = *(s32 *)((u8 *)arg3 + 4);
    if (value == 0) return 1;
    manager = TaskManager_GetInstance();
    if (getTaskHeapSizeWord(manager) >= 0x30) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)panicBase, 0x5A5, (const char *)(panicBase + 0x528));
    }
    task = Alloc__Q46nw4hbm3snd6detail11TaskManagerFv(TaskManager_GetInstance());
    if (task == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)panicBase, 0x5A7, (const char *)(panicBase + 0x590));
    }
    if (task != 0) {
        *(s32 *)((u8 *)task + 4) = 0;
        *(s32 *)((u8 *)task + 8) = 0;
        *(void **)((u8 *)task + 0xC) = arg3;
        *(void **)task = (void *)lbl_80325698;
        *(void **)((u8 *)task + 0x14) = archive2;
        *(s32 *)((u8 *)task + 0x18) = scratch.seqInfo[0];
        *(s32 *)((u8 *)task + 0x1C) = scratch.bankInfo[0];
        *(s32 *)((u8 *)task + 0x20) = value;
        *(s32 *)((u8 *)task + 0x24) = arg1;
        *(s32 *)((u8 *)task + 0x28) = arg2;
        *(void **)((u8 *)task + 0x2C) = (u8 *)arg0 + 8;
        AppendTask__Q46nw4hbm3snd6detail11TaskManagerFPQ46nw4hbm3snd6detail4TaskQ56nw4hbm3snd6detail11TaskManager12TaskPriority(TaskManager_GetInstance(), task, 1);
    }
    wakeSoundTaskThread(GetInstance__Q46nw4hbm3snd6detail10TaskThreadFv());
    return 3;
}
#pragma pop

extern "C" void *TaskManager_GetInstance(void);
extern "C" void *Alloc__Q46nw4hbm3snd6detail11TaskManagerFv(void *manager);
extern "C" void AppendTask__Q46nw4hbm3snd6detail11TaskManagerFPQ46nw4hbm3snd6detail4TaskQ56nw4hbm3snd6detail11TaskManager12TaskPriority(void *manager, void *task, s32 priority);
extern "C" u32 getTaskHeapSizeWord(void *manager);
extern "C" void *GetInstance__Q46nw4hbm3snd6detail10TaskThreadFv(void);
extern "C" void wakeSoundTaskThread(void *arg0);
extern "C" char lbl_80325684[];
extern "C" void CancelByTaskId__Q46nw4hbm3snd6detail11TaskManagerFUl(unsigned long);
extern "C" void *GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv(void);
extern "C" void UnregisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(void *);
extern "C" const char lbl_80325640[];
extern "C" const char lbl_80324E88[];
extern "C" const char lbl_80324EA4[];
extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(void *, void *);
extern "C" void detail_SortPriorityList__Q36nw4hbm3snd11SoundPlayerFv(void *);
extern "C" void Update__Q36nw4hbm3snd11SoundPlayerFv(void *);
extern "C" void StopAllSound__Q36nw4hbm3snd11SoundPlayerFi(void *, s32);
extern "C" void detail_RemoveSoundList__Q36nw4hbm3snd11SoundPlayerFPQ46nw4hbm3snd6detail10BasicSound_800F8880(void *, void *);
#pragma push
#pragma small_data off
  extern u8 kLinkListHFile23D[];
  extern u8 kNullPtrMsg23D[];
  extern u8 kLinkListHFile_3[];
  extern u8 kNullPointerMsg_3[];
  extern u8 kLinkListHFile_2[];
  extern u8 kNullPointerMsg_2[];
#pragma pop
extern "C" void Cancel__Q46nw4hbm3snd6detail18SoundArchiveLoaderFv(void *);
extern "C" void fn_800F7110(void *self, unsigned long taskId) {
    /* Cancel a pending sound task by id through the global sound TaskManager. */
    unsigned long id = taskId;
    void *taskManager = ((void * (*)(void))TaskManager_GetInstance)();
    ((void (*)(void *, unsigned long))CancelByTaskId__Q46nw4hbm3snd6detail11TaskManagerFUl)(taskManager, id);
}

/* Resolve bank and wave data for a sequence note-on and create the sound; returns the created sound or NULL. */
void *nw4hbm::snd::SoundArchivePlayer::SeqNoteOnCallback::NoteOn(
    nw4hbm::snd::detail::SeqPlayer *seqPlayer, int unused,
    const nw4hbm::snd::detail::NoteOnInfo &noteOnInfo) {
    struct Scratch {
        u8 bankInfo[8];
        u8 reader[16];
        u8 seqInfo[16];
    } scratch;

    void *fileReader =
        *(void **)(*(u8 **)((u8 *)this + 4) + 0x10);
    s32 hasReader;
    if (fileReader == 0) {
        hasReader = 0;
    } else {
        hasReader = isFieldNonzero(fileReader);
    }
    if (hasReader == 0) {
        return 0;
    }

    void *soundArchive = *(void **)((u8 *)this + 4);
    if (*(s32 *)((u8 *)soundArchive + 0x10) == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80324E88, 0x2AC, lbl_80325110);
    }

    void *bankFileReader = *(void **)((u8 *)soundArchive + 0x10);
    u32 seqBankIndex = *(u32 *)((u8 *)seqPlayer + 4);
    if (((s32 (*)(void *, u32, void *))soundArchiveReadSeqSoundInfo)(
            bankFileReader, seqBankIndex, scratch.seqInfo) == 0) {
        return 0;
    }

    if (((s32 (*)(void *, u32, void *))soundArchiveReadBankInfo)(
            bankFileReader, *(u32 *)(scratch.seqInfo + 4), scratch.bankInfo) == 0) {
        return 0;
    }

    s32 fileAddress =
        detail_GetFileAddress__Q36nw4hbm3snd18SoundArchivePlayerCFUl(
            *(void **)((u8 *)this + 4), *(u32 *)scratch.bankInfo);
    if (fileAddress == 0) {
        return 0;
    }

    ((void *(*)(void *, s32))initBankFileReader)(scratch.reader, fileAddress);
    s32 waveAddress =
        detail_GetFileWaveDataAddress__Q36nw4hbm3snd18SoundArchivePlayerCFUl_800F6490(
            *(void **)((u8 *)this + 4), *(u32 *)scratch.bankInfo);
    if (waveAddress == 0) {
        ((int (*)(int, int))deleteSoundCppObject)((int)scratch.reader, -1);
        return 0;
    }
    if (waveAddress == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(
            (const char *)&lbl_805598D8, 0x2F, lbl_80325B88);
    }

    *(s32 *)(scratch.reader + 0xC) = waveAddress;
    void *sound =
        NoteOn__Q46nw4hbm3snd6detail4BankCFRCQ46nw4hbm3snd6detail10NoteOnInfo(
            scratch.reader, (const void *)&noteOnInfo);
    ((int (*)(int, int))deleteSoundCppObject)((int)scratch.reader, -1);
    return sound;
}

extern "C" s32 detail_GetFileWaveDataAddress__Q36nw4hbm3snd18SoundArchivePlayerCFUl_800F6490(void *, u32);
extern "C" void *__ct__Q46nw4hbm3snd6detail14BankFileReaderFPCv_800FFECC(void *, const void *);
extern "C" s32 ReadWaveSoundInfo__Q46nw4hbm3snd6detail13WsdFileReaderCFPQ46nw4hbm3snd6detail13WaveSoundInfoi(void *, void *, s32);
extern "C" s32 ReadWaveSoundNoteInfo__Q46nw4hbm3snd6detail13WsdFileReaderCFPQ46nw4hbm3snd6detail17WaveSoundNoteInfoii(void *, void *, s32, s32);
extern "C" s32 ReadWaveParam__Q46nw4hbm3snd6detail13WsdFileReaderCFiPQ46nw4hbm3snd6detail8WaveDataPCv(void *, s32, void *, const void *);
extern "C" const char lbl_80325110[];
#pragma push
#pragma use_lmw_stmw off
/* WSD callback: for sound `index` and `noteIndex`, look up the wave's file address
 * and read its sound info, note info and wave parameters out of the bank file into
 * the caller's structs. Returns 0 if the archive/file reader or wave data is
 * missing, or if any of the three reads fails. */
s32 nw4hbm::snd::SoundArchivePlayer::WsdCallback::GetWaveSoundData(nw4hbm::snd::detail::WaveSoundInfo *info, nw4hbm::snd::detail::WaveSoundNoteInfo *noteInfo, nw4hbm::snd::detail::WaveData *waveData, const void *file, int index, int noteIndex, u32 waveIndex) const {
    struct BankReader { void *a; void *b; void *c; } bankReader;
    u32 waveAddress;
    void * volatile *soundArchiveSlot = (void * volatile *)((u8 *)this + 4);
    void *fileReader = *(void **)((u8 *)*soundArchiveSlot + 0x10);
    if ((fileReader == 0 ? 0 : isFieldNonzero(fileReader)) == 0)
        return 0;
    if (*(u32 *)((u8 *)*soundArchiveSlot + 0x10) == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80324E88, 0x2AC, lbl_80325110);
    waveAddress = detail_GetFileWaveDataAddress__Q36nw4hbm3snd18SoundArchivePlayerCFUl_800F6490(*soundArchiveSlot, waveIndex);
    if (waveAddress == 0)
        return 0;
    __ct__Q46nw4hbm3snd6detail14BankFileReaderFPCv_800FFECC(&bankReader, file);
    if (ReadWaveSoundInfo__Q46nw4hbm3snd6detail13WsdFileReaderCFPQ46nw4hbm3snd6detail13WaveSoundInfoi(&bankReader, info, index) == 0)
        return 0;
    if (ReadWaveSoundNoteInfo__Q46nw4hbm3snd6detail13WsdFileReaderCFPQ46nw4hbm3snd6detail17WaveSoundNoteInfoii(&bankReader, noteInfo, index, noteIndex) == 0)
        return 0;
    return ReadWaveParam__Q46nw4hbm3snd6detail13WsdFileReaderCFiPQ46nw4hbm3snd6detail8WaveDataPCv(&bankReader, *(s32 *)noteInfo, waveData, (const void *)waveAddress);
}

extern "C" s32 fn_800F73E4(void *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
  register const char *base = lbl_80324E88;
  const char **new_var;
  void *reader = *((void **) (((u8 *) self) + 4));
  void *fileInfo = *((void **) (((u8 *) reader) + 0x10));
  void *task;
  if (fileInfo == 0)
  {
    return 0;
  }
  if (isFieldNonzero(fileInfo) == 0)
  {
    return 1;
  }
  task = Alloc__Q46nw4hbm3snd6detail11TaskManagerFv(TaskManager_GetInstance());
  if (task == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(base, 0x64C, base + 0x590);
  }
  reader = *((void **) (((u8 *) self) + 4));
  new_var = &base;
  if ((*((volatile void **) (((u8 *) reader) + 0x10))) == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(*new_var, 0x2AC, (*new_var) + 0x288);
  }
  fileInfo = *((void **) (((u8 *) reader) + 0x10));
  if (getTaskHeapSizeWord(TaskManager_GetInstance()) < 0x28)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(base, 0x650, base + 0x5B8);
  }
  if (task != 0)
  {
    *((s32 *) (((u8 *) task) + 4)) = 0;
    *((s32 *) (((u8 *) task) + 8)) = 0;
    *((s32 *) (((u8 *) task) + 0xC)) = arg3;
    *((void **) (((u8 *) task) + 0)) = lbl_80325684;
    *((s32 *) (((u8 *) task) + 0x10)) = 0;
    *((void **) (((u8 *) task) + 0x14)) = fileInfo;
    *((s32 *) (((u8 *) task) + 0x18)) = arg4;
    *((s32 *) (((u8 *) task) + 0x1C)) = arg1;
    *((s32 *) (((u8 *) task) + 0x20)) = arg2;
    if ((!reader) && (!reader))
    {
    }
    *((void **) (((u8 *) task) + 0x24)) = ((u8 *) self) + 8;
  }
  AppendTask__Q46nw4hbm3snd6detail11TaskManagerFPQ46nw4hbm3snd6detail4TaskQ56nw4hbm3snd6detail11TaskManager12TaskPriority(TaskManager_GetInstance(), task, 1);
  wakeSoundTaskThread(GetInstance__Q46nw4hbm3snd6detail10TaskThreadFv());
  return 3;
}

extern "C" s32 fn_800F7528(void *self, void *arg1, unsigned long arg2, long arg3, int arg4, unsigned long arg5, long arg6, bool arg7, __StrmLoadCommandRef &arg8, unsigned long arg9, unsigned long arg10, unsigned long arg11) {
    register const char *base = lbl_80324E88;
    void *reader = *(void **)((u8 *)self + 4);
    void *fileInfo = *(void **)((u8 *)reader + 0x10);
    s32 result;
    if (fileInfo == 0)
        result = 0;
    else
        result = isFieldNonzero(fileInfo);
    if (result == 0)
        return 1;
    reader = *(void **)((u8 *)self + 4);
    if (*(void **)((u8 *)reader + 0x10) == 0)
        ((void (*)(const char *, s32, const char *, ...))Panic__Q26nw4hbm2dbFPCciPCce)(base + 0, 0x2AC, base + 0x288);
    fileInfo = *(void **)((u8 *)reader + 0x10);
    void *task = Alloc__Q46nw4hbm3snd6detail11TaskManagerFv(TaskManager_GetInstance());
    if (task == 0)
        ((void (*)(const char *, s32, const char *, ...))Panic__Q26nw4hbm2dbFPCciPCce)(base + 0, 0x67B, base + 0x590);
    if (getTaskHeapSizeWord(TaskManager_GetInstance()) < 0x40)
        ((void (*)(const char *, s32, const char *, ...))Panic__Q26nw4hbm2dbFPCciPCce)(base + 0, 0x67D, base + 0x628);
    if (task != 0) {
        task = __ct__Q46nw4hbm3snd18SoundArchivePlayer16StrmDataLoadTaskFPvUlliUllbRQ56nw4hbm3snd6detail10StrmPlayer11LoadCommandRCQ36nw4hbm3snd12SoundArchiveUlUlR7OSMutex(
            task, arg1, arg2, arg3, arg4, arg5, arg6, arg7,
            arg8, *(const __StrmSoundArchiveRef *)fileInfo,
            arg10, arg9, *(__StrmMutexRef *)((u8 *)self + 8));
    }
    AppendTask__Q46nw4hbm3snd6detail11TaskManagerFPQ46nw4hbm3snd6detail4TaskQ56nw4hbm3snd6detail11TaskManager12TaskPriority(TaskManager_GetInstance(), task, 2);
    wakeSoundTaskThread(GetInstance__Q46nw4hbm3snd6detail10TaskThreadFv());
    return 3;
}

#pragma pop

/* Cancel the nw4hbm sound task with the given id via the shared TaskManager. */
extern "C" void fn_800F768C(void *self, unsigned long taskId) {
    unsigned long savedTaskId = taskId;
    void *taskManager = ((void *(*)(void))TaskManager_GetInstance)();
    ((void (*)(void *, unsigned long))CancelByTaskId__Q46nw4hbm3snd6detail11TaskManagerFUl)(taskManager, savedTaskId);
}

extern "C" void* LoadFile__Q46nw4hbm3snd6detail18SoundArchiveLoaderFUlPQ36nw4hbm3snd22SoundMemoryAllocatable(void*, unsigned int, void*);
extern "C" void* __ct__Q46nw4hbm3snd6detail13SeqFileReaderFPCv(void*, void*);
extern "C" void* GetBaseAddress__Q46nw4hbm3snd6detail13SeqFileReaderCFv(void*);

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

extern "C" const char lbl_80325670[];
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling on
struct __StrmLoadCommandRef;
struct __StrmSoundArchiveRef;
struct __StrmMutexRef;
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling on
extern "C" void *__ct__Q46nw4hbm3snd18SoundArchivePlayer16StrmDataLoadTaskFPvUlliUllbRQ56nw4hbm3snd6detail10StrmPlayer11LoadCommandRCQ36nw4hbm3snd12SoundArchiveUlUlR7OSMutex(void *self, void *arg1, unsigned long arg2, long arg3, int arg4, unsigned long arg5, long arg6, bool arg7, __StrmLoadCommandRef &arg8, const __StrmSoundArchiveRef &arg9, unsigned long arg10, unsigned long arg11, __StrmMutexRef &arg12);

#pragma pop
extern "C" void DCInvalidateRange(s32, u32);
extern "C" void DCFlushRange(s32, s32);
extern "C" void *memcpy(void *, const void *, u32);
extern "C" int getStrmBlockAddress(void *, int);
extern "C" void SetAdpcmLoopContext__Q56nw4hbm3snd6detail10StrmPlayer11LoadCommandFiPUs(void *, int, u16 *);
extern "C" u8 lbl_8055DE98;
extern "C" const char lbl_80325624[];
#pragma push
#pragma dont_inline off
#pragma always_inline on

#pragma pop

extern "C" void Cancel__Q46nw4hbm3snd18SoundArchivePlayer18StrmHeaderLoadTaskFv_800F7FEC(void* task) {
    class BasicSound {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual s32 m8();
        virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
        virtual void v13(); virtual void v14(); virtual void v15(); virtual void m16();
        virtual void m17(s32, s32); virtual void v18(); virtual s32 Check();
    };

    /* Cancel this stream-header load task and stop its attached sound if still active. */
    void* mutex = *(void**)((u8*)task + 0x3c);
    OSLockMutex(mutex);
    *(u32*)((u8*)task + 0x10) = 0;
    BasicSound* sound = *(BasicSound**)((u8*)task + 0x14);
    if (sound && sound->Check()) {
        sound = *(BasicSound**)((u8*)task + 0x14);
        if (sound->m8()) {
            sound = *(BasicSound**)((u8*)task + 0x14);
            sound->m17(0, 0);
        } else {
            sound = *(BasicSound**)((u8*)task + 0x14);
            sound->m16();
        }
    }
    OSUnlockMutex(mutex);
}

#pragma push
#pragma small_data off
extern "C" u8 lbl_80325BE8[];
extern "C" u8 lbl_80325BB8[];
#pragma push
#pragma small_data off
#pragma push
#pragma dont_inline on
#pragma small_data off
u32 nw4hbm::snd::SoundArchivePlayer::detail_ConvertLabelStringToSoundId(const char *label) {
    /* Convert a sound label string to its sound ID via the attached sound archive loader. */
    if (*(u32 *)((u8 *)this + 0x10) == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80325BE8, 0x163, (const char *)lbl_80325BB8);
    }
    return (u32)getSoundIdFromLabelString(*(void **)((u8 *)this + 0x10), (s32)label);
}
#pragma pop
#pragma pop
extern "C" void *__dt__Q36nw4hbm3snd9SoundHeapFv(void*, int);
extern "C" void *__dt__Q36nw4hbm3snd9SoundHeapFv(void *, int);
/* Deleting destructor for nw4hbm::snd::MemorySoundArchive. */
extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_800F8114(void *self, int deleting) {
    if (self) {
        __dt__Q36nw4hbm3snd9SoundHeapFv(self, 0);
        if (deleting > 0) ((void (*)(void *))fn_80128668)(self);
    }
    return self;
}

/* CodeWarrior deleting-destructor helper: free the object via the C++ deallocator when the delete flag is positive, then return it. */ extern "C" s32 deleteObjectIfDeleting21(s32 self, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object when deleting, then return it. */
    if (self != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return self;
}

/* CodeWarrior deleting-destructor helper: free the object via the C++ deallocator when the delete flag is positive, then return it. */ extern "C" s32 deleteObjectIfDeleting22(s32 self, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (self != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return self;
}

/* CodeWarrior deleting-destructor helper: free the object via the C++ deallocator when the delete flag is positive, then return it. */ extern "C" s32 deleteObjectIfDeleting23(s32 self, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (self != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return self;
}

/* Thunk for a nw4r::snd::SoundArchivePlayer virtual: shift `this` back by the 0xC
   subobject offset, then tail-call detail_ConvertLabelStringToSoundId. */
extern "C" void soundArchivePlayerConvertLabelThunk(s32 thisAtOffsetC) {
    detail_ConvertLabelStringToSoundId__Q36nw4hbm3snd18SoundArchivePlayerFPCc(thisAtOffsetC - 0xC);
}

extern "C" s32 detail_SetupSound__Q36nw4hbm3snd18SoundArchivePlayerFPQ36nw4hbm3snd11SoundHandleUlPQ56nw4hbm3snd6detail10BasicSound14AmbientArgInfoPQ46nw4hbm3snd6detail19ExternalSoundPlayerbPCQ46nw4hbm3snd14SoundStartable9StartInfo(s32);
/* This-adjusting thunk for nw4r::snd::SoundArchivePlayer: recover `this` by subtracting the 0xC subobject offset, then tail-call detail_SetupSound. */
extern "C" void soundArchivePlayerSetupSoundThunk(s32 thisAtOffsetC) {
    detail_SetupSound__Q36nw4hbm3snd18SoundArchivePlayerFPQ36nw4hbm3snd11SoundHandleUlPQ56nw4hbm3snd6detail10BasicSound14AmbientArgInfoPQ46nw4hbm3snd6detail19ExternalSoundPlayerbPCQ46nw4hbm3snd14SoundStartable9StartInfo(thisAtOffsetC - 0xC);
}

extern "C" void *__dt__Q36nw4hbm3snd18SoundArchivePlayerFv(void *, s32);
/* Deleting-destructor this-adjusting thunk for nw4hbm::snd::SoundArchivePlayer: subtract the 0xC subobject offset to recover `this`, then forward the delete flag to its destructor. */
extern "C" void soundArchivePlayerDeletingDtorThunk(void *subobject, s32 deleteFlag) {
    __dt__Q36nw4hbm3snd18SoundArchivePlayerFv((void *)((u8 *)subobject - 0xC), deleteFlag);
}

/* nw4hbm::snd::SoundHandle::detail_AttachSound(detail::BasicSound*):
 * Attach a BasicSound to this SoundHandle, detaching any general handle
 * currently attached to the sound and linking this handle as its new general handle. */
extern "C" void detail_AttachSound__Q36nw4hbm3snd11SoundHandleFPQ46nw4hbm3snd6detail10BasicSound(void **handle, void *sound) {
    if (sound == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(SND_SOUNDHANDLE_CPP, 0x55, SND_HANDLE_PTR_SOUND_MSG);
    }
    *handle = sound;
    if (BasicSound_IsAttachedGeneralHandle(sound) != 0) {
        BasicSound_DetachGeneralHandle(*handle);
    }
    ((SoundHandleBasicSoundLayout *)*handle)->generalHandle = handle;
}

// Detaches this sound handle from the attached sound, clearing the sound's back-pointers to it.
void DetachSound__Q34nw4r3snd11SoundHandleFv(void **handle) {
    void *sound = *handle;
    if (sound) {
        if (*(u32 *)((u8 *)sound + 8) == (u32)handle)
            *(u32 *)((u8 *)sound + 8) = 0;
        sound = *handle;
        if (*(u32 *)((u8 *)sound + 0xc) == (u32)handle)
            *(u32 *)((u8 *)sound + 0xc) = 0;
    }
    if (*handle == 0)
        return;
    *handle = 0;
}

#pragma push
#pragma small_data off
/* Initializes a SoundHeap: sets its vtable, constructs the embedded frame heap, and initializes the mutex. */
/* Constructor of nw4hbm::snd::SoundHeap: sets its vtable, initializes the embedded frame-heap link list, and inits the mutex. */ extern "C" void *__ct__Q36nw4hbm3snd9SoundHeapFv(void *self) {
    *(void **)self = (void *)SoundHeapVTable;
    frameHeapInitLinkList((char *)self + 0x1C);
    OSInitMutex((char *)self + 4);
    return self;
}
#pragma push
#pragma small_data off
#pragma use_lmw_stmw off
/* nw4hbm::snd::SoundHeap destructor: restore the vtable pointer, destroy and
 * destruct the embedded detail::FrameHeap at +0x1C, then free the object when
 * shouldDelete > 0 (fn_80128668 is the memory-free helper). */
extern "C" void* __dt__Q36nw4hbm3snd9SoundHeapFv(void* self, int shouldDelete) {
    if (self) {
        *(u32*)self = (u32)SoundHeapVTable;
        Destroy__Q46nw4hbm3snd6detail9FrameHeapFv((u8*)self + 0x1C);
        __dt__Q46nw4hbm3snd6detail9FrameHeapFv((char*)((u32)self + 0x1C), -1);
        if (shouldDelete > 0)
            ((void (*)(void *))fn_80128668)(self);
    }
    return self;
}
#pragma pop
/* nw4hbm::snd::SoundHeap::Create(): initialize the frame heap embedded at
 * +0x1C of this SoundHeap (paired with soundHeapAlloc). */
extern "C" void soundHeapCreate(void* self) {
    Create__Q46nw4hbm3snd6detail9FrameHeapFPvUl((u8*)self + 0x1C);
}

/* Destroy the FrameHeap embedded at +0x1C of a SoundHeap (paired with soundHeapCreate). */
extern "C" void destroySoundHeapFrameHeap(void* soundHeap) {
    /* Destroy the FrameHeap embedded at +0x1C of a SoundHeap (paired with the create thunk at 0x800F83C8). */
    Destroy__Q46nw4hbm3snd6detail9FrameHeapFv((u8*)soundHeap + 0x1C);
}

/* Allocate `size` bytes from a SoundHeap's frame heap under its mutex, registering the SoundHeap dispose callback. */ extern "C" void* soundHeapAlloc(void* heap, unsigned long size) {
    /* Allocate `arg1` bytes from this SoundHeap's frame heap (at +0x1C) under
       the mutex (at +0x04), registering the SoundHeap dispose callback. */
    void* mutex = (u8*)heap + 4;
    OSLockMutex(mutex);
    void* result = Alloc__Q46nw4hbm3snd6detail9FrameHeapFUlPFPvUlPv_vPv(
        (u8*)heap + 0x1C, size, DisposeCallbackFunc__Q36nw4hbm3snd9SoundHeapFPvUlPv, 0);
    OSUnlockMutex(mutex);
    return result;
}

/* nw4hbm::snd::SoundHeap::DisposeCallbackFunc(void*, u32, void*): the disposal callback
   handed to FrameHeap::Alloc for every block taken from a SoundHeap (soundHeapAlloc).  The
   frame heap calls it with the block's data [start, start + size) as it drops the block;
   the two DisposeCallbackManager passes then tell every registered sound object that the
   range is going away -- once as a generic object, once as wave data. */
extern "C" void DisposeCallbackFunc__Q36nw4hbm3snd9SoundHeapFPvUlPv(void* start,
                                                                    unsigned long size,
                                                                    void* user) {
    Dispose__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPvUlPv(start, size, user);
    DisposeWave__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPvUlPv_800EB214(start, size,
                                                                              user);
}

/* nw4hbm::snd::SoundPlayer constructor: empties the sound list (+0x00), the priority list (+0x0C) and the player-heap list (+0x18), then sets the playable count/limit, volume, main out volume and the four FX sends to 1.0f and the state bytes to zero. */ extern "C" void __ct__Q36nw4hbm3snd11SoundPlayerFv(void *self)
{
  u8 *player = (u8 *)self;
  u32 zero32 = 0;
  f32 oneF = 1.0f;
  u32 one32 = 1;
  u8 *soundListSentinel = player + 4;
  u8 *priorityListSentinel = player + 0x10;
  u8 *heapListSentinel = player + 0x1c;
  *((volatile u32 *)(player + 4)) = zero32;
  *((volatile u32 *)(player + 8)) = zero32;
  *((volatile u32 *)(player + 0x10)) = zero32;
  *((volatile u32 *)(player + 0x14)) = zero32;
  *((volatile u32 *)(player + 0x1c)) = zero32;
  *((volatile u32 *)(player + 0x20)) = zero32;
  *((u32 *)player) = zero32;
  *((u32 *)(player + 4)) = (u32)soundListSentinel;
  *((u32 *)(player + 8)) = (u32)soundListSentinel;
  *((u32 *)(player + 0xc)) = zero32;
  *((u32 *)(player + 0x10)) = (u32)priorityListSentinel;
  *((u32 *)(player + 0x14)) = (u32)priorityListSentinel;
  *((u32 *)(player + 0x18)) = zero32;
  *((u32 *)(player + 0x1c)) = (u32)heapListSentinel;
  *((u32 *)(player + 0x20)) = (u32)heapListSentinel;
  *((u16 *)(player + 0x24)) = one32;
  *((u16 *)(player + 0x26)) = one32;
  *((u8 *)(player + 0x2d)) = zero32;
  *((f32 *)(player + 0x28)) = oneF;
  *((u32 *)(player + 0x30)) = one32;
  *((u8 *)(player + 0x2c)) = zero32;
  *((f32 *)(player + 0x34)) = oneF;
  *((f32 *)(player + 0x38)) = oneF;
  *((f32 *)(player + 0x3c)) = oneF;
  *((f32 *)(player + 0x40)) = oneF;
  *((f32 *)(player + 0x44)) = oneF;
}
/* Initialize an embedded link list as empty (clear count, sentinel points to itself). */ extern "C" void initEmptyLinkList(void *list) {
    // Initialize an empty nw4r ut::LinkList: clear the element count at +0x00,
    // then make the sentinel node's next (+0x04) and prev (+0x08) point at itself.
    s32 *sentinel = (s32 *)((u8 *)list + 4);
    *(s32 *)((u8 *)list + 4) = 0;
    *(s32 *)((u8 *)list + 8) = 0;
    *(s32 *)list = 0;
    *(s32 *)((u8 *)list + 4) = (s32)sentinel;
    *(s32 *)((u8 *)list + 8) = (s32)sentinel;
}

extern "C" void* __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_800F8540(void* self, int shouldDelete) {
    if (self != 0) {
        __dt__Q46nw4hbm2ut6detail12LinkListImplFv(self, 0);
        if (shouldDelete > 0) ((void (*)(void *))fn_80128668)(self);
    }
    return self;
}

#pragma opt_common_subs off
/* Scalar deleting destructor for nw4hbm::snd::SoundPlayer: stop and unlink every queued sound, destroy the embedded LinkListImpl bases, then free the object when deleteFlag is positive. */ extern "C" void *__dt__Q36nw4hbm3snd11SoundPlayerFv(void *player, s32 deleteFlag) {
    struct StoppableSound {
        virtual ~StoppableSound();
        virtual void unusedVirtual0();
        virtual void unusedVirtual1();
        virtual void unusedVirtual2();
        virtual void stopAllSound(s32);
    };
    if (player != 0) {
        struct { void *head; } cursor;
        cursor.head = *(void **)((u8 *)player + 4);
        void *&head = cursor.head;
        struct { void *end; } sentinel;
        sentinel.end = (u8 *)player + 4;
        void *&end = sentinel.end;
        void *node;
        while (head != end) {
            node = head;
            head = *(void **)node;
            if (node == 0) {
                Panic__Q26nw4hbm2dbFPCciPCce((const char *)kLinkListHFile23D, 0x23D, (const char *)kNullPtrMsg23D);
            }
            ((StoppableSound *)((u8 *)node - 0xC0))->stopAllSound(0);
        }
        if ((char *)player + 0x18)
            __dt__Q46nw4hbm2ut6detail12LinkListImplFv((char *)player + 0x18, 0);
        if ((char *)player + 0xC)
            __dt__Q46nw4hbm2ut6detail12LinkListImplFv((char *)player + 0xC, 0);
        if (player)
            __dt__Q46nw4hbm2ut6detail12LinkListImplFv(player, 0);
        if (deleteFlag > 0)
            ((void (*)(void *))fn_80128668)(player);
    }
    return player;
}
void Update__Q36nw4hbm3snd11SoundPlayerFv(void *player) {
    /* Advance every sound on this SoundPlayer's priority list once, then re-sort
     * the list by priority. The list is a nw4 LinkList with a sentinel at +4 of
     * the player; each node sits 0xC0 into its sound object, whose virtual
     * update() (vtable slot 4) does the per-frame work. */
    struct SoundNodeBase {
        virtual ~SoundNodeBase();
        virtual void unusedVirtual();
        virtual void update();
    };
    struct { void *head; } cursor;
    cursor.head = *(void **)((u8 *)player + 4);
    void *&head = cursor.head;
    struct { void *end; } sentinel;
    sentinel.end = (u8 *)player + 4;
    void *&end = sentinel.end;
    void *node;
    while (head != end) {
        node = head;
        head = *(void **)node;
        if (node == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce((const char *)kLinkListHFile23D, 0x23D, (const char *)kNullPtrMsg23D);
        }
        ((SoundNodeBase *)((u8 *)node - 0xC0))->update();
    }
    detail_SortPriorityList__Q36nw4hbm3snd11SoundPlayerFv(player);
}
#pragma use_lmw_stmw off
#pragma opt_common_subs off
void StopAllSound__Q36nw4hbm3snd11SoundPlayerFi(void *player, s32 fadeTime) {
    /* Stop every sound on this SoundPlayer's priority list: walk the nw4
     * LinkList (sentinel at +4 of the player, each node 0xC0 into its sound
     * object) and call each sound's virtual stopAllSound (vtable slot 6). */
    struct StoppableSound {
        virtual ~StoppableSound();
        virtual void unusedVirtual0();
        virtual void unusedVirtual1();
        virtual void unusedVirtual2();
        virtual void stopAllSound(s32);
    };
    struct { void *head; } cursor;
    cursor.head = *(void **)((u8 *)player + 4);
    void *&head = cursor.head;
    struct { void *end; } sentinel;
    sentinel.end = (u8 *)player + 4;
    void *&end = sentinel.end;
    void *soundNode;
    while (head != end) {
        soundNode = head;
        head = *(void **)soundNode;
        if (soundNode == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce((const char *)kLinkListHFile23D, 0x23D, (const char *)kNullPtrMsg23D);
        }
        ((StoppableSound *)((u8 *)soundNode - 0xC0))->stopAllSound(fadeTime);
    }
}
#pragma opt_common_subs reset
extern "C" void SetInitialVolume__Q46nw4hbm3snd6detail10BasicSoundFf_800F877C(void *sound, f32 volume) {
    /* Sets the sound's initial volume (offset 0x28), asserting it is non-negative. */
    if (!(volume >= 0.0f)) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80325C50, 0x99, lbl_80325C64);
    *(f32 *)((u8 *)sound + 0x28) = volume;
}
#pragma pop
/* Sound player getter: returns the s32 field (voice/player id) stored at byte offset 0x30. */
extern "C" s32 getSoundPlayerField30(void *player) { return *(s32 *)((u8 *)player + 0x30); }

/* nw4hbm::snd::SoundPlayer flag (+0x2C, cleared by the constructor): when set, BasicSound::Update passes this player's s32 at +0x30 (getSoundPlayerField30) as the sound's player value instead of the default 1. */
extern "C" u8 soundPlayerHasCustomPlayerId(void *soundPlayer) {
    return *(u8 *)((u8 *)soundPlayer + 0x2C);
}

/* Get the FX send level for an aux bus (0..3) on this sound player. */
extern "C" f32 GetFxSend__Q46nw4hbm3snd6detail9SeqPlayerCFQ36nw4hbm3snd6AuxBus_800F87F8(s32 self, s32 auxBus) {
    s32 isValidBus = 0;
    if (auxBus >= 0 && auxBus < 4) isValidBus = 1;
    if (isValidBus == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80325C50, 0x103, lbl_80325C8C, auxBus, 0, 4);
    return *(f32 *)((u8 *)(self + auxBus * 4) + 0x38);
}

/* Remove a BasicSound from the SoundPlayer's sound list and clear its owning player pointer. */
void detail_RemoveSoundList__Q36nw4hbm3snd11SoundPlayerFPQ46nw4hbm3snd6detail10BasicSound_800F8880(void *player, void *sound) {
    if (sound == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)kLinkListHFile_3, 0x233, (const char *)kNullPointerMsg_3);
    }
    Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(player, (u8 *)sound + 0xC0);
    *(u32 *)((u8 *)sound + 0x10) = 0;
}

#pragma push
#pragma opt_common_subs off

#pragma pop

#pragma use_lmw_stmw off
#pragma push
#pragma dont_inline off
/* Inline LinkList<BasicSound, 0xC8> helpers (asserting GetFront / PopFront / PushBack). */
static inline void *SndPrioListImplIter_Deref(void *node) {
    if (node == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80326348, 0x23D, lbl_80326324);
    }
    return node;
}
static inline u8 *SndPrioListIter_Deref(void *node) {
    u8 *obj = (u8 *)SndPrioListImplIter_Deref(node) - 0xC8;
    if (obj == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80326378, 0x193, lbl_80326354);
    }
    return obj;
}
static inline u8 *SndPrioList_GetFront(u8 *list) {
    if (*(s32 *)list == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_803263A8, 0x1F1, lbl_80326384);
    }
    return SndPrioListIter_Deref(*(void **)(list + 4));
}
struct SndPrioListIter {
    void *node;
};
static inline void SndPrioList_Erase(u8 *list, s32 it) {
    s32 pos = it;
    Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(list, &pos);
}
static inline void SndPrioList_PopFront(u8 *list) {
    SndPrioList_Erase(list, *(s32 *)(list + 4));
}
static inline void SndPrioList_Insert(u8 *list, SndPrioListIter it, u8 *obj) {
    if (obj == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)kLinkListHFile_2, 0x233, (const char *)kNullPointerMsg_2);
    }
    SndPrioListIter pos = it;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(list, &pos.node, obj + 0xC8);
}
static inline void SndPrioList_PushBack(u8 *list, u8 *obj) {
    SndPrioListIter end;
    end.node = list + 4;
    SndPrioList_Insert(list, end, obj);
}
extern "C" void detail_SortPriorityList__Q36nw4hbm3snd11SoundPlayerFv(void* arg0);

#pragma pop
/* StrmSound allocator helpers, kept before the seq allocator so readability rewrites of
   allocStrmSoundInstance cannot strip them.  Bodies match the shared versions below. */
#pragma push
#pragma always_inline on
struct AmbientParamUpdateCallback_Str {
    virtual void detail_Update(void *param, s32 soundId, s32 unk, s32 arg, s32 flags);
};
struct AmbientArgAllocaterCallback_Str {
    virtual void *detail_AllocAmbientArg(s32 size);
};
struct BasicSoundVirtuals_Str {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Stop(s32 fadeFrames);
};
static inline s32 AmbientInfo_GetPriority_Str(s32 ambientInfo, s32 soundId) {
    s32 priority = 0;
    if (ambientInfo != 0) {
        s32 info[7];
        (*(AmbientParamUpdateCallback_Str **)ambientInfo)->detail_Update((void *)info, soundId, 0, *(s32 *)(ambientInfo + 0xC), 8);
        priority = info[6];
    }
    return priority;
}
static inline s32 ClampS32_Str(s32 x, s32 low, s32 high) {
    return x > high ? high : (x < low ? low : x);
}
static inline void SoundPlayer_InsertPriorityList_Str(s32 player, void *sound) {
    void *it;
    struct { void *node; } iter;
    void *&pos = iter.node;
    pos = *(void **)(player + 0x10);
    while (pos != (void *)(player + 0x10)) {
        if (pos == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(lbl_80326348, 0x23D, lbl_80326324);
        }
        {
            s32 c = *(u8 *)((u8 *)pos - 0x54) + *(s32 *)((u8 *)pos - 0x88);
            s32 cc = c > 0x7F ? 0x7F : (c < 0 ? 0 : c);
            s32 d = *(u8 *)((u8 *)sound + 0x74) + *(s32 *)((u8 *)sound + 0x40);
            s32 dc = d > 0x7F ? 0x7F : (d < 0 ? 0 : d);
            if (dc < cc) {
                break;
            }
        }
        pos = *(void **)pos;
    }
    if (sound == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)kLinkListHFile_2, 0x233, (const char *)kNullPointerMsg_2);
    }
    it = pos;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListImpl8Iterator((u8 *)(player + 0xC), &it, (u8 *)sound + 0xC8);
}
#pragma pop
extern "C" void* constructSeqSound(void*, void*);
struct BasicSoundVirtualsEarly {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Stop(s32 fadeFrames);
};
struct AmbientArgAllocaterCallbackEarly {
    virtual void *detail_AllocAmbientArg(s32 size);
};
struct AmbientParamUpdateCallbackEarly {
    virtual void detail_Update(void *param, s32 soundId, s32 unk, s32 arg, s32 flags);
};
#pragma always_inline on
static inline s32 AmbientInfo_GetPriority_E(s32 ambientInfo, s32 soundId) {
    s32 priority = 0;
    if (ambientInfo != 0) {
        s32 info[7];
        (*(AmbientParamUpdateCallbackEarly **)ambientInfo)->detail_Update((void *)info, soundId, 0, *(s32 *)(ambientInfo + 0xC), 8);
        priority = info[6];
    }
    return priority;
}
static inline s32 ClampS32_E(s32 x, s32 low, s32 high) {
    return x > high ? high : (x < low ? low : x);
}
#pragma always_inline reset
#pragma push
#pragma dont_inline off
#pragma auto_inline off
extern "C" void* allocSeqSound(s32 player, s32 priority, s32 requestedPriority, s32 ambientInfo, s32 externalPlayer, s32 soundId, void *manager);


/* SoundInstanceManager::Alloc(priority): take a free sound from the pool, or evict the
   lowest-priority active one (the list is sorted, front = lowest); inlined into allocStrmSoundInstance. */
#pragma push
#pragma always_inline on
/* Ambient priority from the optional ambient-arg info (arg3 of allocStrmSoundInstance): 0 when absent. */
/* The ambient-arg callbacks and the sound itself are called through real vtables
   (first virtual at +8, after the RTTI/offset header). */
struct AmbientParamUpdateCallback {
    virtual void detail_Update(void *param, s32 soundId, s32 unk, s32 arg, s32 flags);
};
struct AmbientArgAllocaterCallback {
    virtual void *detail_AllocAmbientArg(s32 size);
};
struct BasicSoundVirtuals {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Stop(s32 fadeFrames);
};

static inline s32 AmbientInfo_GetPriority(s32 ambientInfo, s32 soundId) {
    s32 priority = 0;
    if (ambientInfo != 0) {
        s32 info[7];
        (*(AmbientParamUpdateCallback **)ambientInfo)->detail_Update((void *)info, soundId, 0, *(s32 *)(ambientInfo + 0xC), 8);
        priority = info[6];
    }
    return priority;
}

/* ut::Clamp(x, low, high) */
static inline s32 ClampS32(s32 x, s32 low, s32 high) {
    return x > high ? high : (x < low ? low : x);
}

/* SoundInstanceManager: insert the sound into the pool's priority-sorted list (+0x4, node at sound+0xB8). */
static inline void SoundInstanceManager_InsertPriorityList(void *pool, void *sound, s32 priority) {
    void *it;
    struct { void *node; } iter;
    void *&pos = iter.node;
    pos = *(void **)((u8 *)pool + 8);
    while (pos != (void *)((u8 *)pool + 8)) {
        if (pos == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(sStrmLinkListFile2, 0x23D, sStrmNotNullPMsg2);
        }
        {
            s32 c = *(u8 *)((u8 *)pos - 0x44) + *(s32 *)((u8 *)pos - 0x78);
            s32 cc = c > 0x7F ? 0x7F : (c < 0 ? 0 : c);
            if (priority < cc) {
                break;
            }
        }
        pos = *(void **)pos;
    }
    if (sound == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(sStrmLinkListFile, 0x233, sStrmNotNullPMsg);
    }
    it = pos;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListImpl8Iterator((u8 *)pool + 4, &it, (u8 *)sound + 0xB8);
}

/* ut::LinkList iterator (list = { size, node }): GetEndIter() is the list's own node. */
struct LinkListIter {
    void *node;
    bool operator!=(const LinkListIter &other) const { return node != other.node; }
    LinkListIter &operator++() { node = *(void **)node; return *this; }
};
/* End of the SoundInstanceManager's priority list (list at +0x4, its node at +0x8). */
static inline LinkListIter SoundInstanceManager_GetPriorityListEnd(void *pool) {
    LinkListIter iter;
    iter.node = (u8 *)pool + 8;
    return iter;
}

static inline void *SoundInstanceManager_Alloc(void *pool, s32 priority) {
    void *sound = 0;
    void *it;
    struct { u32 old; } lock;
    u32 &irq = lock.old;
    struct { void *node; } iter;
    void *&pos = iter.node;
    LinkListIter end_iter;
    {
        s32 ok = 0;
        if (priority >= 0 && priority <= 0x7F) {
            ok = 1;
        }
        if (ok == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(lbl_803260F0, 0x5C, lbl_803260AC, priority, 0, 0x7F);
        }
    }
    lock.old = OSDisableInterrupts();
    void *mem = AllocImpl__Q44nw4r3snd6detail8PoolImplFv(pool);
    if (mem != 0) {
        sound = mem;
        if (mem != 0) {
            sound = constructStrmSound(mem, pool);
        }
    } else {
        u8 *node;
        u8 *front;
        if (*(s32 *)((u8 *)pool + 4) == 0) {
            OSRestoreInterrupts(irq);
            return 0;
        }
        if (*(s32 *)((u8 *)pool + 4) == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(lbl_80325924, 0x1F1, lbl_80325900);
        }
        node = *(u8 **)((u8 *)pool + 8);
        if (node == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(sStrmLinkListFile2, 0x23D, sStrmNotNullPMsg2);
        }
        front = node - 0xB8;
        if (front == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(lbl_803258F4, 0x193, lbl_803258D0);
        }
        if (front == 0) {
            OSRestoreInterrupts(irq);
            return 0;
        }
        {
            s32 c = *(u8 *)(front + 0x74) + *(s32 *)(front + 0x40);
            s32 cc = c > 0x7F ? 0x7F : (c < 0 ? 0 : c);
            if (priority < cc) {
                OSRestoreInterrupts(irq);
                return 0;
            }
        }
        ((BasicSoundVirtuals *)front)->Stop(0);
        mem = AllocImpl__Q44nw4r3snd6detail8PoolImplFv(pool);
        sound = mem;
        if (mem == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(lbl_80326094, 0x72, lbl_8032606C);
        }
        if (sound != 0) {
            sound = constructStrmSound(sound, pool);
        }
    }
    pos = *(void **)((u8 *)pool + 8);
    end_iter = SoundInstanceManager_GetPriorityListEnd(pool);
    while (pos != end_iter.node) {
        if (pos == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(sStrmLinkListFile2, 0x23D, sStrmNotNullPMsg2);
        }
        if (priority < ClampS32(*(u8 *)((u8 *)pos - 0x44) + *(s32 *)((u8 *)pos - 0x78), 0, 0x7F)) {
            break;
        }
        pos = *(void **)pos;
    }
    if (sound == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(sStrmLinkListFile, 0x233, sStrmNotNullPMsg);
    }
    it = pos;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListImpl8Iterator((u8 *)pool + 4, &it, (u8 *)sound + 0xB8);
    OSRestoreInterrupts(irq);
    return sound;
}

/* SoundPlayer: hand the sound the first free player heap (list at +0x18, node at heap+0x2C). */
static inline void SoundPlayer_AttachPlayerHeap(s32 player, void *sound) {
    if (*(s32 *)(player + 0x18) != 0) {
        u8 *heap;
        s32 node;
        s32 it;
        if (*(s32 *)(player + 0x18) == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(lbl_80325E44, 0x1F1, lbl_80325E20);
        }
        node = *(s32 *)(player + 0x1C);
        if (node == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(lbl_80325DE4, 0x23D, lbl_80325DC0);
        }
        heap = (u8 *)(node - 0x2C);
        if (heap == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(lbl_80325E14, 0x193, lbl_80325DF0);
        }
        it = *(s32 *)((u8 *)(player + 0x18) + 4);
        Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator((u8 *)(player + 0x18), &it);
        *(void **)(heap + 0x34) = sound;
        {
            u8 *mutex = heap + 4;
            *(void **)((u8 *)sound + 4) = (void *)heap;
            OSLockMutex((void *)mutex);
            fn_800EC1A4((void *)(heap + 0x1C));
            OSUnlockMutex((void *)mutex);
        }
    }
}

/* SoundPlayer: append the sound to the player's sound list (+0x0, node at sound+0xC0). */
static inline void SoundPlayer_PushSoundList(s32 player, void *sound) {
    void *it;
    void *end = (void *)(player + 4);
    if (sound == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)kLinkListHFile_3, 0x233, (const char *)kNullPointerMsg_3);
    }
    it = end;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListImpl8Iterator((void *)player, &it, (u8 *)sound + 0xC0);
}

/* SoundPlayer: insert the sound into the priority-sorted list (+0xC, node at sound+0xC8). */
static inline void SoundPlayer_InsertPriorityList(s32 player, void *sound) {
    void *it;
    struct { void *node; } iter;
    void *&pos = iter.node;
    pos = *(void **)(player + 0x10);
    while (pos != (void *)(player + 0x10)) {
        if (pos == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(lbl_80326348, 0x23D, lbl_80326324);
        }
        {
            s32 c = *(u8 *)((u8 *)pos - 0x54) + *(s32 *)((u8 *)pos - 0x88);
            s32 cc = c > 0x7F ? 0x7F : (c < 0 ? 0 : c);
            s32 d = *(u8 *)((u8 *)sound + 0x74) + *(s32 *)((u8 *)sound + 0x40);
            s32 dc = d > 0x7F ? 0x7F : (d < 0 ? 0 : d);
            if (dc < cc) {
                break;
            }
        }
        pos = *(void **)pos;
    }
    if (sound == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)kLinkListHFile_2, 0x233, (const char *)kNullPointerMsg_2);
    }
    it = pos;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListImpl8Iterator((u8 *)(player + 0xC), &it, (u8 *)sound + 0xC8);
}
#pragma pop

#pragma push
#pragma dont_inline off
#pragma auto_inline off
extern "C" void *allocStrmSoundInstance(s32 player, s32 priority, s32 requestedPriority, s32 ambientInfo, s32 externalPlayer, s32 soundId, void *manager);

#pragma push
#pragma dont_inline off
#pragma auto_inline off
extern "C" const char kNullPtrMsgPtr72[];
extern "C" const char kSoundInstanceManagerFile72[];
extern "C" const char kPriorityOutOfBounds5CMsg[];
extern "C" const char kSoundInstanceManagerFile5C[];
extern "C" void *allocWaveSoundInstance(s32 player, s32 priority, s32 requestedPriority, s32 ambientInfo, s32 externalPlayer, s32 soundId, void *manager);

#pragma pop
extern "C" void SetPlayableSoundCount__Q36nw4hbm3snd11SoundPlayerFi(void *self, s32 count);

#pragma pop
extern "C" void detail_SetPlayableSoundLimit__Q36nw4hbm3snd11SoundPlayerFi(
    void* soundPlayer, s32 playableSoundLimit);


extern "C" void *GetLowestPrioritySound__Q46nw4hbm3snd6detail19ExternalSoundPlayerFv(void *);
static inline u8 *getPlayableNode(void *player) {
    return *(u8 **)((u8 *)player + 0x10) - 0xC8;
}
extern "C" const char lbl_803263A8[];
extern "C" const char lbl_80326384[];
extern "C" const char lbl_80326378[];
extern "C" const char lbl_80326354[];
#pragma opt_propagation off
extern "C" int CheckPlayableSoundCount__Q36nw4hbm3snd11SoundPlayerFiPQ46nw4hbm3snd6detail19ExternalSoundPlayer(void *self, int priority, void *external);

#pragma opt_propagation reset
extern "C" void detail_AppendPlayerHeap__Q36nw4hbm3snd11SoundPlayerFPQ46nw4hbm3snd6detail10PlayerHeap(void *player, void *heap);


// nw4hbm::ut::LinkListNode: one node of the library's intrusive doubly linked
// list.  A LinkList's own head is the sentinel the real nodes hang on, so the
// first node is sentinel.next and the last sentinel.prev.
struct UtLinkListNode {
    UtLinkListNode *next; /* 0x00 towards the back of the list */
    UtLinkListNode *prev; /* 0x04 towards the front */
};
// nw4hbm::ut::LinkList: how many nodes are on the list, and that sentinel.
struct UtLinkList {
    u32 size;             /* 0x00 */
    UtLinkListNode sentinel; /* 0x04 */
};
// nw4hbm::snd::SoundPlayer, as far as the player-heap handling sees it.
struct SoundPlayerLayout {
    u8 pad_00[0x18];
    UtLinkList heapList; /* 0x18 the PlayerHeaps detail_AppendPlayerHeap added */
};
// nw4hbm::snd::detail::PlayerHeap: the block of memory a SoundPlayer hands out
// to the sounds it plays.  Only the fields the player-heap handling touches.
struct PlayerHeapLayout {
    u8 pad_00[0x2C];
    UtLinkListNode link; /* 0x2C its place in the player's heap list */
    void *holder;        /* 0x34 cleared when the heap goes back to that list */
    void *ownerPlayer;   /* 0x38 the player that appended the heap */
};
// nw4hbm::snd::detail::BasicSound, as far as the player-heap handling sees it.
struct BasicSoundLayout {
    void *vtable;                  /* 0x00 */
    PlayerHeapLayout *playerHeap;  /* 0x04 the heap its memory came from, if any */
};
// The file names and messages the NW4HBM_ASSERTs here and in the inlined
// nw4hbm::ut::LinkList::insert hand to nw4hbm::db::Panic.
#define SND_SOUNDPLAYER_CPP ((const char *)lbl_80325C50) /* "snd_SoundPlayer.cpp" */
#define SND_PTR_SOUND_MSG   ((const char *)lbl_80325D98) /* "NW4HBM:Pointer must not be NULL (sound)" */
#define UT_LINKLIST_H       ((const char *)lbl_80323834) /* "LinkList.h" */
#define UT_PTR_P_MSG        ((const char *)lbl_80323810) /* "NW4HBM:Pointer must not be NULL (p)" */

extern "C" void Init__Q46nw4hbm3snd6detail9AxManagerFv(void);
extern "C" s32 SCInit(void);
extern "C" u32 SCCheckStatus(void);
extern "C" u8 SCGetSoundMode(void);
extern "C" void SetOutputMode__Q46nw4hbm3snd6detail9AxManagerFQ36nw4hbm3snd10OutputMode(s32);
extern "C" void Setup__Q46nw4hbm3snd6detail20RemoteSpeakerManagerFv(void);
extern "C" s32 Create__Q46nw4hbm3snd6detail10TaskThreadFl(s32);
extern "C" s32 Create__Q46nw4hbm3snd6detail11SoundThreadFl(void *, s32);
extern "C" s32 OSCreateThread(void *, void *, void *, void *, u32, s32, u32);
extern "C" void OSInitThreadQueue(void *);
extern "C" void OSResumeThread(void *);
extern "C" s32 soundThreadRun(s32);
extern "C" const char lbl_80326450[];
extern "C" const char lbl_80326464[];
#pragma push
#pragma optimization_level 3

#pragma pop

#pragma push
#pragma scheduling on
extern "C" void* GetInstance__Q46nw4hbm3snd6detail11SoundThreadFv(void);

#pragma pop
extern "C" void* __dt__10TitleSceneFv(void* this_, s32 flag);


#pragma optimization_level 2
extern "C" s32 Create__Q46nw4hbm3snd6detail11SoundThreadFl(void *threadObj, s32 priority);

/* Stop the singleton sound thread: lazily finish constructing it and queue its
 * destructor on first use, post the stop message, join the thread, and clear
 * its running flag. */
s32 nw4hbm::snd::detail::SoundThread::Shutdown() {
    u8 *threadObj = (u8 *)this;
    void *listNode;

    if (*(u8 *)(threadObj + 0x2394) == 0)
        return 0;

    if ((s8)titleSceneRegisteredFlag == 0) {
        listNode = (void *)&titleSceneStorage[0x2388];
        *(volatile u32 *)&titleSceneStorage[0x2388] = 0;
        *(volatile u32 *)&titleSceneStorage[0x238c] = 0;
        *(u32 *)&titleSceneStorage[0x2378] = 0;
        *(u32 *)&titleSceneStorage[0x237c] = 0;
        *(u32 *)&titleSceneStorage[0x2384] = 0;
        *(void **)&titleSceneStorage[0x2388] = listNode;
        *(void **)&titleSceneStorage[0x238c] = listNode;
        *(u8 *)&titleSceneStorage[0x2394] = 0;
        __register_global_object((void *)titleSceneStorage, (void *)&__dt__10TitleSceneFv,
                                 (void *)&titleSceneVtoc, listNode);
        titleSceneRegisteredFlag = 1;
    }

    if (OSSendMessage((u8 *)titleSceneStorage + 0x2338, (void *)2, 0) == 0)
        return 0;
    if (OSJoinThread((void *)threadObj, 0) == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80326450, 0x70, lbl_80326488);
    *(u8 *)(threadObj + 0x2394) = 0;
    return 1;
}

#pragma pop
extern "C" s32 OSJoinThread(void *, s32);
extern "C" const char lbl_80326450[];
extern "C" const char lbl_80326488[];

extern "C" void soundThreadAxCallback(void);


extern "C" s32 soundThreadRun(s32 arg0);


#pragma push
#pragma use_lmw_stmw off
extern "C" s32 OSReceiveMessage(void *, void *, s32);
extern "C" u32 OSGetTick(void);
extern "C" void Update__Q46nw4hbm3snd6detail9AxManagerFv(void);
extern "C" void UpdateAllPlayers__Q46nw4hbm3snd6detail9SeqPlayerFv(void);
extern "C" void fn_80101130(void);
extern "C" void UpdateAllPlayers__Q46nw4hbm3snd6detail9SeqPlayerFv_800FC490(void);
extern "C" void UpdateAllPlayers__Q46nw4hbm3snd6detail9SeqPlayerFv_800FF824(void);
extern "C" void UpdateAllChannel__Q46nw4hbm3snd6detail7ChannelFv(void);
extern "C" u32 nextSndRandom(void);
extern "C" void UpdateAllVoices__Q46nw4hbm3snd6detail9AxManagerFv(void);
extern "C" void StopAllPlayers__Q46nw4hbm3snd6detail9SeqPlayerFv(void);
extern "C" void StopAllPlayers__Q46nw4hbm3snd6detail9SeqPlayerFv_80101300(void);
extern "C" void StopAllPlayers__Q46nw4hbm3snd6detail9SeqPlayerFv_800FC508(void);
extern "C" void detail_StopAllPlayers__Q36nw4hbm3snd10WavePlayerFv(void);
extern "C" const char lbl_803264AC[];
extern "C" const char lbl_803264D0[];
extern "C" void fn_800FA7E0(void *self);

#pragma pop

#pragma use_lmw_stmw off
extern "C" void Setup__Q46nw4hbm3snd6detail14StrmBufferPoolFPvUli(void *this_, void *buffer, u32 size, s32 count);

#pragma use_lmw_stmw reset
extern "C" void resetSoundSubobjectQueue(void* arg0);


extern "C" void Free__Q44nw4r3snd6detail14StrmBufferPoolFPv(void *self, void *ptr) __attribute__((noinline)) {
    /* Return one stream buffer block to the pool's allocation bitmap. */
    u32 savedInterruptState = OSDisableInterrupts();
    u32 blockIndex = ((u8 *)ptr - (u8 *)*(void **)self) / *(u32 *)((u8 *)self + 8);
    u8 *bitmapByte = (u8 *)self + (blockIndex >> 3);
    *(u8 *)(bitmapByte + 0x14) &= ~(1 << (blockIndex & 7));
    *(s32 *)((u8 *)self + 0x10) -= 1;
    OSRestoreInterrupts(savedInterruptState);
}

extern "C" void NWC24Data_Init(void* data) {
    /* Clear a two-word header (valid flag and ref pointer) to zero. */
    *(int*)data = 0;
    *((int*)data + 1) = 0;
}

extern "C" const char lbl_80326518[];
extern "C" const char lbl_80326688[];
extern "C" const char lbl_80326738[];
extern "C" char lbl_805598F8;
#pragma scheduling 750
extern "C" s32 fn_800FAB98(void *arg0, void *arg1) {
    void *base = arg0;
    void *ref;
    void *data;
    if (*(u32 *)base == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80326518, 0x89, lbl_80326688);
    ref = *(void **)((u8 *)base + 4);
    ref = (u8 *)ref + 8;
    if (*((u8 *)ref + 1) != 0)
        Panic__Q26nw4hbm2dbFPCciPCce(&lbl_805598F8, 0x6F, lbl_80326738);
    data = GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(*(u8 *)ref, *(u32 *)((u8 *)ref + 4), ref);
    *(u8 *)((u8 *)arg1 + 0) = *((u8 *)data + 0);
    *(u8 *)((u8 *)arg1 + 1) = *((u8 *)data + 1);
    *(u8 *)((u8 *)arg1 + 2) = *((u8 *)data + 2);
    *(u32 *)((u8 *)arg1 + 4) = ((u32)*((u8 *)data + 3) << 16) + *(u16 *)((u8 *)data + 4);
    *(u16 *)((u8 *)arg1 + 8) = *(u16 *)((u8 *)data + 6);
    *(u32 *)((u8 *)arg1 + 0xC) = *(u32 *)((u8 *)data + 8);
    *(u32 *)((u8 *)arg1 + 0x10) = *(u32 *)((u8 *)data + 0xC);
    *(u32 *)((u8 *)arg1 + 0x14) = *(u32 *)((u8 *)data + 0x10);
    *(u32 *)((u8 *)arg1 + 0x18) = *(u32 *)((u8 *)data + 0x14);
    *(u32 *)((u8 *)arg1 + 0x1C) = *(u32 *)((u8 *)data + 0x18);
    *(u32 *)((u8 *)arg1 + 0x20) = *(u32 *)((u8 *)data + 0x1C);
    *(u32 *)((u8 *)arg1 + 0x24) = *(u32 *)((u8 *)data + 0x20);
    *(u32 *)((u8 *)arg1 + 0x28) = *(u32 *)((u8 *)data + 0x24);
    *(u32 *)((u8 *)arg1 + 0x2C) = *(u32 *)((u8 *)data + 0x28);
    *(u32 *)((u8 *)arg1 + 0x30) = *(u32 *)((u8 *)data + 0x2C);
    *(u32 *)((u8 *)arg1 + 0x34) = *(u32 *)((u8 *)data + 0x30);
    return 1;
}
extern "C" const char lbl_803266B4[];
extern "C" const char lbl_803266E0[];
extern "C" const char lbl_8032670C[];
extern "C" char lbl_805598E0;
extern "C" char lbl_805598E8;
extern "C" char lbl_805598F0;
/* nw4hbm::snd::detail::Util::DataRef: how a sound file's blocks point at their
 * data.  The RefType byte says how the id is to be read; the library only ever
 * accepts dataType 0, a plain address (DBAssert(ref.dataType == 0)). */
struct DataRef {
    u8 type;
    u8 dataType;
    u8 pad[2];
    u32 refID;
};

/* nw4hbm::snd::detail::StrmFile, as this unit uses it: the header the file was
 * opened with (asserted to be there) and the HEAD block, whose DataRefs at
 * +0x08 (stream info) and +0x18 (ADPCM parameter table) reach its data. */
struct StrmFile {
    void *mHeader;
    void *mHeadBlock;
};

/* One stream's ADPCM parameters, the block copied out per stream. */
struct AdpcmParam {
    u16 data[24];
};

/* the stream-info block's codec byte: 2 is the ADPCM codec */
enum { STRM_CODEC_ADPCM = 2 };

#pragma use_lmw_stmw off

/* nw4hbm::snd::detail::StrmFile (snd_StrmFile.cpp): copy the 0x30-byte ADPCM
 * parameter block of stream `index` of an opened .strm file into `arg1`.  The
 * HEAD block reaches the stream-info byte and the table of per-stream
 * parameter refs through Util::DataRefs, which the library requires to be
 * plain addresses (the DBAssert(ref.dataType == 0) checks below).  Nothing is
 * copied, and 0 is returned, when the file's codec is not the ADPCM one or the
 * index is past the end of the table. */
/* Copy the 0x30-byte ADPCM parameter block for one stream of an opened .strm file into the output, resolving the nested data refs and returning 0 for a non-ADPCM codec or out-of-range stream index. */ extern "C" s32 StrmFile_GetAdpcmParam(void *arg0, void *arg1, s32 index) {
    if (*(void **)arg0 == 0) /* DBAssert(mHeader != NULL) */
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80326518, 0xAD, lbl_80326688);
    u8 *block = (u8 *)*((void **)arg0 + 1);
    u8 *refBase = block + 8;
    if (block[9] != 0) /* the stream-info ref has to be a plain address */
        Panic__Q26nw4hbm2dbFPCciPCce(&lbl_805598F8, 0x6F, lbl_80326738);
    u8 *codec = (u8 *)GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(refBase[0], *(u32 *)(refBase + 4), refBase);
    if (*codec != STRM_CODEC_ADPCM)
        return 0;
    u8 *block2 = (u8 *)*((void **)arg0 + 1);
    u8 *refBase2 = block2 + 8;
    if (block2[0x19] != 0) /* the parameter-table ref, likewise */
        Panic__Q26nw4hbm2dbFPCciPCce(&lbl_805598E0, 0x6F, lbl_803266B4);
    u8 *table = (u8 *)GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(block2[0x18], *(u32 *)(block2 + 0x1C), refBase2);
    if (index >= *table) /* the table's first byte counts the streams */
        return 0;
    index *= 8; /* eight bytes per entry, holding a DataRef at +4 */
    block = (u8 *)*((void **)arg0 + 1);
    refBase = block + 8;
    if ((table + index)[5] != 0) /* the entry's ref, likewise */
        Panic__Q26nw4hbm2dbFPCciPCce(&lbl_805598E8, 0x6F, lbl_803266E0);
    u8 *entry = table + index;
    u8 *paramRef = (u8 *)GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(entry[4], *(u32 *)(entry + 8), refBase);
    block2 = (u8 *)*((void **)arg0 + 1);
    refBase2 = block2 + 8;
    if (paramRef[1] != 0) /* the parameter ref the entry refers to, likewise */
        Panic__Q26nw4hbm2dbFPCciPCce(&lbl_805598F0, 0x6F, lbl_8032670C);
    void *param = GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(paramRef[0], *(u32 *)(paramRef + 4), refBase2);
    AdpcmParam *dst = (AdpcmParam *)arg1;
    const AdpcmParam *src = (const AdpcmParam *)param;
    u16 w0, w1;
    w0 = src->data[0]; w1 = src->data[1]; dst->data[0] = w0; dst->data[1] = w1;
    w0 = src->data[2]; w1 = src->data[3]; dst->data[2] = w0; dst->data[3] = w1;
    w0 = src->data[4]; w1 = src->data[5]; dst->data[4] = w0; dst->data[5] = w1;
    w0 = src->data[6]; w1 = src->data[7]; dst->data[6] = w0; dst->data[7] = w1;
    w0 = src->data[8]; w1 = src->data[9]; dst->data[8] = w0; dst->data[9] = w1;
    w0 = src->data[10]; w1 = src->data[11]; dst->data[10] = w0; dst->data[11] = w1;
    w0 = src->data[12]; w1 = src->data[13]; dst->data[12] = w0; dst->data[13] = w1;
    w0 = src->data[14]; w1 = src->data[15]; dst->data[14] = w0; dst->data[15] = w1;
    w0 = src->data[16]; w1 = src->data[17]; dst->data[16] = w0; dst->data[17] = w1;
    w0 = src->data[18]; w1 = src->data[19]; dst->data[18] = w0; dst->data[19] = w1;
    w0 = src->data[20]; dst->data[20] = w0;
    w1 = src->data[21]; dst->data[21] = w1;
    w0 = src->data[22]; dst->data[22] = w0;
    w1 = src->data[23]; dst->data[23] = w1;
    return 1;
}
#pragma use_lmw_stmw reset
extern "C" s32 fn_800FAF10(void *arg0, void *arg1, u32 arg2, s32 arg3) {
    void Panic__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *, ...);
    struct DummyStream {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual u32 f3(void *, u32);
        virtual void f4();
        virtual void f6();
        virtual void f5();
        virtual void f7();
        virtual void f8();
        virtual void f9();
        virtual void f10();
        virtual void f11();
        virtual void f12();
        virtual void f13();
        virtual void f14();
        virtual void f15(s32, s32, s32);
    };
    const char *file = lbl_80326518;
    u8 buf[0x5F];
    u32 temp_r4;
    s32 *temp_r3_6;
    s32 temp_r30;
    s32 temp_r6;
    u16 temp_r0;
    u16 temp_r0_2;
    s32 *temp_r3_5;
    u32 temp_r4_2;
    u32 temp_r29;
    u32 var_r0;
    u32 var_r0_2;
    u8 *temp_r27;
    (*(DummyStream **)arg0)->f15(0, 0, arg3);
    temp_r30 = (s32)(buf + 31) & 0xFFFFFFE0;
    if (0x40U != (*(DummyStream **)arg0)->f3((void *)temp_r30, 0x40)) {
        return 0;
    }
    if (temp_r30 == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0x2B, file + 0x14);
    }
    if (*(volatile u32 *)temp_r30 != 0x5253544DU) {
        Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0x31, file + 0x40);
    }
    if (*(volatile u32 *)temp_r30 != 0x5253544DU) {
        var_r0 = 0;
    } else {
        if (*(volatile u16 *)(temp_r30 + 6) < 0x100U) {
            Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0x39, file + 0x8C);
        }
        temp_r0 = *(volatile u16 *)(temp_r30 + 6);
        if (temp_r0 < 0x100U) {
            var_r0 = 0;
        } else {
            if (temp_r0 > 0x100U) {
                Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0x3F, file + 0x8C);
            }
            var_r0 = (*(volatile u16 *)(temp_r30 + 6) <= 0x100);
        }
    }
    if ((s32)var_r0 == 0) {
        return 0;
    }
    if (*(volatile u32 *)(temp_r30 + 0x18) > arg2) {
        return 0;
    }
    temp_r6 = *(s32 *)(temp_r30 + 0x10);
    temp_r29 = temp_r6 + *(s32 *)(temp_r30 + 0x14);
    (*(DummyStream **)arg0)->f15(0, 0, temp_r6);
    {
        u32 readBytes = (*(DummyStream **)arg0)->f3(arg1, temp_r29);
        if (readBytes != temp_r29) {
            return 0;
        }
    }
    if (arg1 == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0x5F, file + 0x14);
    }
    if (arg1 == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0x2B, file + 0x14);
    }
    if (*(volatile u32 *)arg1 != 0x5253544DU) {
        Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0x31, file + 0x40);
    }
    if (*(volatile u32 *)arg1 != 0x5253544DU) {
        var_r0_2 = 0;
    } else {
        if (*(volatile u16 *)((char *)arg1 + 6) < 0x100U) {
            Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0x39, file + 0x8C);
        }
        temp_r0_2 = *(volatile u16 *)((char *)arg1 + 6);
        if (temp_r0_2 < 0x100U) {
            var_r0_2 = 0;
        } else {
            if (temp_r0_2 > 0x100U) {
                Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0x3F, file + 0x8C);
            }
            var_r0_2 = (*(volatile u16 *)((char *)arg1 + 6) <= 0x100);
        }
    }
    if ((s32)var_r0_2 != 0)
    {
    *(void **)((char *)arg0 + 4) = arg1;
    temp_r3_5 = (s32 *)(*(u32 *)((char *)arg1 + 0x10) + (u32)arg1);
    *(s32 **)((char *)arg0 + 8) = temp_r3_5;
    if (*(volatile u32 *)temp_r3_5 != 0x48454144U) {
        Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0x68, file + 0xE4);
    }
    temp_r3_6 = *(s32 **)((char *)arg0 + 8);
    temp_r27 = (u8 *)temp_r3_6 + 8;
    if (*(volatile u8 *)((char *)temp_r3_6 + 9) != 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(&lbl_805598F8, 0x6F, lbl_80326738);
    }
    if ((*(u32 *)((char *)GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(*temp_r27, *(u32 *)(temp_r27 + 4), temp_r27) + 0x18) & 0x1F) != 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0x6C, file + 0x13C);
    }
    }
    return 1;
}

extern "C" void fn_8002F53C(void *, void *, void *, int, int);
#pragma push
#pragma use_lmw_stmw off

#pragma pop
extern "C" void constructStrmLoadCommand(void *arg0);


extern "C" s32 deleteStrmElementIfDeleting(s32 object, s32 shouldDelete);


#pragma push
#pragma use_lmw_stmw off

#pragma pop
s32 nw4hbm::snd::detail::StrmPlayer::Start() {
    /* nw4hbm::snd::StrmPlayer::Start: when prepared (0x4A), start the AxVoice
     * at 0x438; on the first start apply the pending pause request under a
     * second interrupt lock and link this player (node at +8) into the global
     * StrmPlayer list.  Returns 1 if started, 0 if not prepared.
     * (lbl_/fn_ names kept: rename_symbol unavailable for game symbols.) */
    #define STRM_READY       0x4A
    #define STRM_ACTIVE      0x49
    #define STRM_PAUSE_REQ   0x4B
    #define STRM_PAUSED      0x4D
    #define STRM_FORCE_PAUSE 0x4E
    #define STRM_VOICE       0x438
    #define STRM_NODE        0x08
    #define STRM_PLAYER_LIST gStrmPlayerList
    #define SND_STRM_CPP     kStrmPlayerCppFile
    #define STRM_ASSERT_MSG  kStrmVoiceNullMsg
    #define LINKLIST_CPP     lbl_80326C4C
    #define NULL_POINTER_MSG lbl_80326C28
    u8 *player = (u8 *)this;
    struct { u32 value; } outerIrqState;
    outerIrqState.value = OSDisableInterrupts();
    u32 &savedOuterIrq = outerIrqState.value;
    if (player[STRM_READY] == 0) {
        OSRestoreInterrupts(savedOuterIrq);
        return 0;
    }
    if (player[STRM_ACTIVE] == 0) {
        if (*(s32 *)(player + STRM_VOICE) == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(SND_STRM_CPP, 0x97, STRM_ASSERT_MSG);
        }
        Start__Q46nw4hbm3snd6detail7AxVoiceFv(*(void **)(player + STRM_VOICE));
        u32 savedInnerIrq = OSDisableInterrupts();
        u8 shouldPause = 0;
        if (player[STRM_PAUSE_REQ] != 0) shouldPause = 1;
        if (player[STRM_FORCE_PAUSE] != 0) shouldPause = 1;
        if (shouldPause != player[STRM_PAUSED]) {
            if (*(s32 *)(player + STRM_VOICE) == 0) {
                Panic__Q26nw4hbm2dbFPCciPCce(SND_STRM_CPP, 0xD1, STRM_ASSERT_MSG);
            }
            Pause__Q46nw4hbm3snd6detail7AxVoiceFb(*(void **)(player + STRM_VOICE), shouldPause);
            player[STRM_PAUSED] = shouldPause;
        }
        OSRestoreInterrupts(savedInnerIrq);
        struct { void *node; } listCursor;
        listCursor.node = &STRM_PLAYER_LIST[4];
        void *&insertPosRef = listCursor.node;
        if (this == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(LINKLIST_CPP, 0x233, NULL_POINTER_MSG);
        }
        void *insertPos = insertPosRef;
        Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(
            STRM_PLAYER_LIST, &insertPos, player + STRM_NODE);
        player[STRM_ACTIVE] = 1;
    }
    OSRestoreInterrupts(savedOuterIrq);
    return 1;

    #undef STRM_READY
    #undef STRM_ACTIVE
    #undef STRM_PAUSE_REQ
    #undef STRM_PAUSED
    #undef STRM_FORCE_PAUSE
    #undef STRM_VOICE
    #undef STRM_NODE
    #undef STRM_PLAYER_LIST
    #undef SND_STRM_CPP
    #undef STRM_ASSERT_MSG
    #undef LINKLIST_CPP
    #undef NULL_POINTER_MSG
}
#pragma pop
extern "C" void ForceStop__Q46nw4hbm3snd6detail10StrmPlayerFv(void *);

extern "C" const char kStrmVoiceNullMsg[];
void nw4hbm::snd::detail::StrmPlayer::Pause(bool arg1) {
    /* Pauses or resumes stream playback, propagating the paused state to the underlying AxVoice when active. */
    u8* self = (u8*)this;
    self[0x4B] = arg1;
    if (arg1) {
        self[0x4E] = 1;
    }
    if (self[0x49] != 0) {
        u32 irq = OSDisableInterrupts();
        bool paused = false;
        if (self[0x4B] != 0) {
            paused = true;
        }
        if (self[0x4E] != 0) {
            paused = true;
        }
        if (paused != self[0x4D]) {
            if (*(s32*)(self + 0x438) == 0) {
                Panic__Q26nw4hbm2dbFPCciPCce(kStrmPlayerCppFile, 0xD1,
                                             kStrmVoiceNullMsg);
            }
            Pause__Q46nw4hbm3snd6detail7AxVoiceFb(
                *(void**)(self + 0x438), paused);
            self[0x4D] = paused;
        }
        OSRestoreInterrupts(irq);
    }
}

extern "C" void UpdateBuffer__Q46nw4hbm3snd6detail10StrmPlayerFv(void *arg0);


extern "C" void SetLoopStart__Q46nw4hbm3snd6detail7AxVoiceFiPCvUl(void *, s32, const void *, u32);
extern "C" void SetLoopEnd__Q46nw4hbm3snd6detail7AxVoiceFiPCvUl(void *, s32, const void *, u32);
extern "C" void SetLoopFlag__Q46nw4hbm3snd6detail7AxVoiceFb(void *, BOOL);
extern "C" void SetVoiceType__Q46nw4hbm3snd6detail7AxVoiceFQ56nw4hbm3snd6detail7AxVoice9VoiceType(void *, s32);
extern "C" void setVoiceAdpcmLoopMix(void *, s32, u32, const void *);
#pragma push
#pragma use_lmw_stmw off
extern "C" void UpdatePlayingBlockIndex__Q46nw4hbm3snd6detail10StrmPlayerFv(void *arg0);

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
extern "C" void UpdateLoadingBlockIndex__Q46nw4hbm3snd6detail10StrmPlayerFQ66nw4hbm3snd6detail10StrmPlayer11LoadCommand6Status(void* arg0, s32 arg1);

#pragma pop
extern "C" void UpdateBuffer__Q46nw4hbm3snd6detail10StrmPlayerFv(void *);
extern "C" const char lbl_80326B68[];
extern "C" const char lbl_80326B8C[];
extern "C" const char kStrmPlayerCppFile[];
extern "C" const char lbl_8032687C[];
#pragma push
#pragma small_data off
extern "C" u8 gStrmPlayerList[];
#pragma push
#pragma use_lmw_stmw off
extern "C" void UpdateBufferAllPlayers__Q46nw4hbm3snd6detail10StrmPlayerFv(void);

extern "C" void UpdateAllPlayers__Q46nw4hbm3snd6detail9SeqPlayerFv_800FC490(void);

#pragma push
#pragma small_data off
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void StopAllPlayers__Q46nw4hbm3snd6detail9SeqPlayerFv_800FC508(void);

#pragma cplusplus reset
#pragma pop

/* snd_StrmPlayer.cpp's assertion strings.  Each player there keeps one FX send
 * level per aux bus (nw4hbm::snd::AuxBus); the setters update the array with
 * interrupts off.  The library's own message still calls the bus "remoteIndex". */
#define SND_STRMPLAYER_CPP ((const char *)kStrmPlayerCppFile) /* "snd_StrmPlayer.cpp" */
#define STR_REMOTE_OOB     ((const char *)kRemoteIndexOutOfRangeMsg) /* "remoteIndex is out of bounds(%d)\n%d <= remoteIndex < %d not satisfied" */
#define AUX_BUS_COUNT      4                            /* aux buses a player sends to */
#define STRM_FX_SEND(p, bus) (*(f32 *)((u8 *)(p) + 0x480 + (bus) * 4)) /* 0x480 FX send level of one aux bus */

extern "C" const char kBusOutOfRangeMsg[];

extern "C" const char kRemoteIndexOutOfRangeMsg[];

extern "C" void InitParam__Q46nw4hbm3snd6detail10StrmPlayerFi(void* player, s32 priority);


/* nw4hbm::snd::detail::StrmPlayer fields Setup() uses.  The player holds one
 * STRM_CHANNEL_SIZE-byte record per channel, starting just past its channel count. */
#define STRM_BLOCK_COUNT(p)       (*(u32 *)((u8 *)(p) + 0x28))         /* 0x28 blocks in the stream */
#define STRM_LOOPING(p)           (*(u8 *)((u8 *)(p) + 0x11))          /* 0x11 stream restarts at its end */
#define STRM_SAMPLES_PER_BLOCK(p) (*(u32 *)((u8 *)(p) + 0x30))         /* 0x30 samples in one block */
#define STRM_START_SAMPLE(p)      (*(u32 *)((u8 *)(p) + 0x38))         /* 0x38 sample the stream starts from */
#define STRM_STOP_SCHEDULED(p)    (*(u8 *)((u8 *)(p) + 0x52))          /* 0x52 voice has an end point set */
#define STRM_AT_END(p)            (*(u8 *)((u8 *)(p) + 0x53))          /* 0x53 loading reached the last block */
#define STRM_LOAD_REQUESTS(p)     (*(s32 *)((u8 *)(p) + 0x58))         /* 0x58 block loads still in flight */
#define STRM_QUEUE_LIMIT(p)       (*(s32 *)((u8 *)(p) + 0x68))         /* 0x68 blocks to keep queued, less one */
#define STRM_AX_VOICE(p)          (*(s32 *)((u8 *)(p) + 0x438))        /* 0x438 AxVoice playing the stream */
#define STRM_CHANNEL_COUNT(p)     (*(s32 *)((u8 *)(p) + 0x4A0))        /* 0x4A0 channels of that voice */
#define STRM_CHANNEL_BUFFER(c)    (*(const void **)((u8 *)(c) + 0x4A8)) /* 0x4A8 one channel's stream buffer */
#define STRM_CHANNEL_SIZE         0x38                                 /* bytes of one channel's record */

extern "C" s32 SetupPlayer__Q46nw4hbm3snd6detail10StrmPlayerFPCQ56nw4hbm3snd6detail10StrmPlayer10StrmHeader(void *, const void *);
extern "C" void UpdateLoadingBlockIndex__Q46nw4hbm3snd6detail10StrmPlayerFQ66nw4hbm3snd6detail10StrmPlayer11LoadCommand6Status(void *, s32);
extern "C" void StopAtPoint__Q46nw4hbm3snd6detail7AxVoiceFiPCvUl(s32, s32, const void *, unsigned long);
#pragma use_lmw_stmw off
extern "C" void Setup__Q46nw4hbm3snd6detail10StrmPlayerFPCQ56nw4hbm3snd6detail10StrmPlayer10StrmHeader(void *player, const void *header);

#pragma use_lmw_stmw reset
extern "C" s32 AllocChannels__Q46nw4hbm3snd6detail10StrmPlayerFii(void *, s32, s32);
extern "C" u32 GetSampleByByte__Q46nw4hbm3snd6detail7AxVoiceFUlQ56nw4hbm3snd6detail7AxVoice6Format(u32, u32);
extern "C" void Setup__Q46nw4hbm3snd6detail7AxVoiceFRCQ46nw4hbm3snd6detail8WaveData(void *, const void *);
extern "C" s32 SetupPlayer__Q46nw4hbm3snd6detail10StrmPlayerFPCQ56nw4hbm3snd6detail10StrmPlayer10StrmHeader(void *arg0, const void *arg1);


extern "C" const char lbl_8032692C[];
extern "C" void *AllocVoice__Q46nw4hbm3snd6detail9AxManagerFiiiPFPQ46nw4hbm3snd6detail7AxVoiceQ56nw4hbm3snd6detail7AxVoice14CallbackStatusPv_vPv(void *, s32, s32, s32, void (*)(void *, s32, void *), void *);
extern "C" void VoiceCallbackFunc__Q46nw4hbm3snd6detail10StrmPlayerFPQ46nw4hbm3snd6detail7AxVoiceQ56nw4hbm3snd6detail7AxVoice14CallbackStatusPv(void *, s32, void *);
extern "C" s32 AllocChannels__Q46nw4hbm3snd6detail10StrmPlayerFii(void *player, s32 channelCount, s32 channelParam);


#pragma use_lmw_stmw off
#pragma dont_inline on
extern void FreeChannels__Q46nw4hbm3snd6detail10StrmPlayerFv(void *self);

extern "C" void Stop__Q46nw4hbm3snd6detail7AxVoiceFv(void*);
extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(void*, void*);
extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(void*, s32*);
extern "C" const char lbl_80326C1C[];
extern "C" const char lbl_80326BF8[];
extern "C" const char lbl_80326BBC[];
extern "C" const char lbl_80326B98[];
extern "C" const char lbl_80326BEC[];
extern "C" const char lbl_80326BC8[];
extern "C" const char lbl_80326838[];
extern "C" u8 lbl_80415080[];
#pragma use_lmw_stmw reset
#pragma opt_common_subs off
extern "C" void ForceStop__Q46nw4hbm3snd6detail10StrmPlayerFv(void* self);

#pragma opt_common_subs reset
extern "C" void NotifyStrmHeaderAsyncEndCallback__Q46nw4hbm3snd6detail10StrmPlayerFbPCQ56nw4hbm3snd6detail10StrmPlayer10StrmHeaderPv(bool success, const void* header, void* player);


extern "C" void VoiceCallbackFunc__Q46nw4hbm3snd6detail10StrmPlayerFPQ46nw4hbm3snd6detail7AxVoiceQ56nw4hbm3snd6detail7AxVoice14CallbackStatusPv(void *voice, s32 status, void *player);


extern "C" const char lbl_80326C7C[];
extern "C" const char lbl_80326C58[];
#pragma push
#pragma use_lmw_stmw off

#pragma pop

extern "C" void SetAdpcmLoopContext__Q56nw4hbm3snd6detail10StrmPlayer11LoadCommandFiPUs(void* self, int count, u16* values);


extern "C" int getStrmBlockAddress(void* player, int channel);


extern "C" void* __array_delete(void*, void*, int, int);

extern "C" void Setup__Q46nw4hbm3snd6detail10StrmPlayerFPCQ56nw4hbm3snd6detail10StrmPlayer10StrmHeader(void *, const void *);
extern "C" void Free__Q44nw4r3snd6detail14StrmBufferPoolFPv(void *, void *);
extern "C" void Free__Q46nw4hbm3snd6detail7AxVoiceFv(void *);
extern "C" f32 lbl_805610C0;
extern "C" f32 lbl_805610C4;
extern "C" const char kStrmPlayerCppFile[];
extern "C" const char lbl_803269A0[];
