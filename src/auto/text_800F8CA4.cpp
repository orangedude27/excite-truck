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
extern "C" void OSInitMutex(void*);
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
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *, ...) __attribute__((noreturn));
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

extern "C" f32 lbl_80561078;
extern "C" void initSoundParamBlock(void *, int, int, int, int, f32);
#pragma opt_propagation off

#pragma opt_propagation reset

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

extern "C" f32 lbl_8056107C;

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

extern "C" s32 isFieldNonzero(void *obj) __attribute__((noinline)) {
    /* Return nonzero when the object's 32-bit field at offset 4 is set. */
    s32 field = *(s32 *)((u8 *)obj + 4);
    s32 negField = -field;
    return (negField | field) >> 31 & 1;
}

M2C_UNK GetGroupCount__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFv(s32);
#pragma dont_inline on

#pragma dont_inline off

extern "C" s32 getSoundIdFromLabelString(void *archive, s32 labelString);


M2C_UNK GetSoundType__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUl(s32);

M2C_UNK ReadSoundInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive9SoundInfo(s32);

M2C_UNK ReadSeqSoundInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive12SeqSoundInfo(s32);
extern "C" s32 soundArchiveReadSeqSoundInfo(void *archive);


extern "C" s32 ReadStrmSoundInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive13StrmSoundInfo(void *, u32, void *);

M2C_UNK ReadWaveSoundInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive13WaveSoundInfo(s32);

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

M2C_UNK ReadFileInfo__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlPQ46nw4hbm3snd12SoundArchive8FileInfo(s32);

M2C_UNK ReadFilePos__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFUlUlPQ46nw4hbm3snd12SoundArchive7FilePos(s32);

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
extern "C" s32 GetPlayerCount__Q46nw4hbm3snd6detail22SoundArchiveFileReaderCFv(void *reader);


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

extern "C" void *GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(s32, u32, void *);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *, ...);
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
extern "C" s32 detail_GetFileWaveDataAddress__Q36nw4hbm3snd18SoundArchivePlayerCFUl_800F6490(void *self, u32 fileId);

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
extern "C" s32 fn_800F65F0(void *arg0, void **arg1, u32 arg2, s32 arg3, s32 arg4, s32 arg5, void *arg6, s32 arg7);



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

#pragma pop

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

#pragma pop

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

extern "C" s32 fn_800F65F0(void *, void **, u32, s32, s32, s32, void *, s32);

extern "C" void *__dt__Q36nw4hbm3snd18SoundArchivePlayerFv(void *, s32);

extern "C" void detail_AttachSound__Q36nw4hbm3snd11SoundHandleFPQ46nw4hbm3snd6detail10BasicSound(void **handle, void *sound);


extern void DetachSound__Q34nw4r3snd11SoundHandleFv(void **handle);


#pragma push
#pragma small_data off
extern "C" void *__ct__Q36nw4hbm3snd9SoundHeapFv(void *self);

#pragma push
#pragma small_data off
#pragma use_lmw_stmw off
extern "C" void* __dt__Q36nw4hbm3snd9SoundHeapFv(void* self, int shouldDelete);

#pragma pop
extern "C" void soundHeapCreate(void* self);


extern "C" void DisposeCallbackFunc__Q36nw4hbm3snd9SoundHeapFPvUlPv(void* start,
                                                                    unsigned long size,
                                                                    void* user);


#pragma push
#pragma scheduling off
extern "C" void __ct__Q36nw4hbm3snd11SoundPlayerFv(void* self);

#pragma pop

#pragma use_lmw_stmw off
extern "C" void *__dt__Q36nw4hbm3snd11SoundPlayerFv(void *arg0, s32 arg1);

#pragma use_lmw_stmw reset
#pragma opt_common_subs off
extern void Update__Q36nw4hbm3snd11SoundPlayerFv(void *player);

#pragma use_lmw_stmw off
#pragma opt_common_subs off
extern void StopAllSound__Q36nw4hbm3snd11SoundPlayerFi(void *player, s32 fadeTime);

#pragma opt_common_subs reset

#pragma pop

extern void detail_RemoveSoundList__Q36nw4hbm3snd11SoundPlayerFPQ46nw4hbm3snd6detail10BasicSound_800F8880(void *player, void *sound);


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
extern "C" void* allocSeqSound(s32 player, s32 priority, s32 requestedPriority, s32 ambientInfo, s32 externalPlayer, s32 soundId, void *manager) {
    /* detail::SoundInstanceManager::Alloc for sequence sounds (SeqSound).
     * Takes a free SeqSound out of the instance pool; when the pool
     * is full it takes the sound with the lowest priority away from that list
     * (stopping it first) if the new sound outranks it, and gives up otherwise.
     * The new sound is then built up: the player's first free frame heap, a copy
     * of the ambient arg with its update callback, its priority (+0x74) and
     * ambient priority offset (+0x40), and links into the manager's priority
     * list (+0x4, node +0xB8), the player's sound list (+0x00, node +0xC0), the
     * player's priority list (+0x0C, node +0xC8) and the external player's sound
     * list.  Returns the sound, or 0 when it could not be started. */
    extern const char roSoundInstanceManagerFile5C[];
    extern const char roPriorityOutOfBounds5CMsg[];
    extern const char roSoundInstanceManagerFile72[];
    extern const char roNullPtrMsg72[];
    extern const char roLinkListFile1F1[];
    extern const char roFailedAssertIsEmpty1F1[];
    extern const char roLinkListFile23D[];
    extern const char roNullPtrMsg23D[];
    extern const char roLinkListFile193[];
    extern const char roNullPtrMsg193[];
    extern const char roLinkListFile[];
    extern const char roNullPtrMsg[];
#define PANIC Panic__Q26nw4hbm2dbFPCciPCce
#define LIST_INSERT Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode
#define LIST_ERASE Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator
#define POOL_ALLOC AllocImpl__Q44nw4r3snd6detail8PoolImplFv
#define NEW_STRM_SOUND constructSeqSound            /* SeqSound::SeqSound() */
#define CHECK_PLAYABLE CheckPlayableSoundCount__Q36nw4hbm3snd11SoundPlayerFiPQ46nw4hbm3snd6detail19ExternalSoundPlayer
#define EXTERNAL_INSERT_SOUND InsertSoundList__Q46nw4hbm3snd6detail19ExternalSoundPlayerFPQ46nw4hbm3snd6detail10BasicSound
#define FRAME_HEAP_CLEAR fn_800EC1A4          /* FrameHeap::Clear() */
#define ATTACH_AMBIENT_ARG setSoundAllocArgs
    union { s32 request; u32 end; } scratch; /* one register the original reused
                                                for the requested priority and for
                                                the list ends and node pointers */
    s32 ambientPriority;
    s32 listPriority;
    void *sound;

    if (manager == 0) {
        return 0;
    }
    scratch.request = requestedPriority;
    /* The ambient arg's callback hands out this sound's ambient priority, which
     * the sound itself carries as its priority offset. */
    ambientPriority = AmbientInfo_GetPriority_E(ambientInfo, soundId);
    listPriority = ClampS32_E(scratch.request - ambientPriority, 0, 127);
    if (CHECK_PLAYABLE((void *)player, listPriority, (void *)externalPlayer) == 0) {
        return 0;
    }
    { /* SoundInstanceManager::Alloc(listPriority), inlined. */

    sound = 0;
    void *it;
    struct { u32 old; } lock;
    u32 &irq = lock.old;
    struct { void *node; } iter;
    void *&pos = iter.node;
    {
        s32 ok = 0;
        if (listPriority >= 0 && listPriority <= 0x7F) {
            ok = 1;
        }
        if (ok == 0) {
            PANIC(roSoundInstanceManagerFile5C, 0x5C, roPriorityOutOfBounds5CMsg, listPriority, 0, 0x7F);
        }
    }
    lock.old = OSDisableInterrupts();
    void *freeSound = POOL_ALLOC(manager);
    if (freeSound != 0) {
        sound = freeSound;
        if (freeSound != 0) {
            sound = NEW_STRM_SOUND(freeSound, manager);
        }
    } else {
        /* Pool empty: the priority list is sorted with the lowest priority in
         * front, so that is the only sound this one may take over. */
        u8 *node;
        u8 *lowest;
        if (*(s32 *)((u8 *)manager + 4) == 0) {
            OSRestoreInterrupts(irq);
            sound = 0;
            goto allocation_done;
        }
        if (*(s32 *)((u8 *)manager + 4) == 0) {
            PANIC(roLinkListFile1F1, 0x1F1, roFailedAssertIsEmpty1F1);
        }
        node = *(u8 **)((u8 *)manager + 8);
        if (node == 0) {
            PANIC(roLinkListFile23D, 0x23D, roNullPtrMsg23D);
        }
        lowest = node - 0xB8; /* the sound its manager node (+0xB8) belongs to */
        if (lowest == 0) {
            PANIC(roLinkListFile193, 0x193, roNullPtrMsg193);
        }
        if (lowest == 0) {
            OSRestoreInterrupts(irq);
            sound = 0;
            goto allocation_done;
        }
        {
            /* BasicSound::CalcPriority_(): own priority (+0x74) plus offset (+0x40). */
            s32 lowestPrio = *(u8 *)(lowest + 0x74) + *(s32 *)(lowest + 0x40);
            s32 lowestListPriority = ClampS32_E(lowestPrio, 0, 0x7F);
            if (listPriority < lowestListPriority) {
                OSRestoreInterrupts(irq);
                sound = 0;
                goto allocation_done;
            }
        }
        ((BasicSoundVirtualsEarly *)lowest)->Stop(0);
        freeSound = POOL_ALLOC(manager);
        sound = freeSound;
        if (freeSound == 0) {
            PANIC(roSoundInstanceManagerFile72, 0x72, roNullPtrMsg72);
        }
        if (sound != 0) {
            sound = NEW_STRM_SOUND(sound, manager);
        }
    }
    /* Insert into the manager's priority-sorted list, in front of the first
     * sound that outranks this one. */
    pos = *(void **)((u8 *)manager + 8);
    scratch.end = (u32)manager + 8;
    while ((u32)pos != scratch.end) {
        if (pos == 0) {
            PANIC(roLinkListFile23D, 0x23D, roNullPtrMsg23D);
        }
        if (listPriority < ClampS32_E(*(u8 *)((u8 *)pos - 0x44) + *(s32 *)((u8 *)pos - 0x78), 0, 0x7F)) {
            break;
        }
        pos = *(void **)pos;
    }
    if (sound == 0) {
        PANIC(roLinkListFile, 0x233, roNullPtrMsg);
    }
    it = pos;
    LIST_INSERT((u8 *)manager + 4, &it, (u8 *)sound + 0xB8);
    OSRestoreInterrupts(irq);

    }
allocation_done:
    if (sound == 0) {
        return 0;
    }
    { /* Give the sound the first frame heap still on the player's heap list. */

    if (*(s32 *)(player + 0x18) != 0) {
        u8 *frameHeap;
        s32 it;
        if (*(s32 *)(player + 0x18) == 0) {
            PANIC(lbl_80325E44, 0x1F1, lbl_80325E20);
        }
        scratch.end = *(s32 *)(player + 0x1C);
        if (scratch.end == 0) {
            PANIC(lbl_80325DE4, 0x23D, lbl_80325DC0);
        }
        frameHeap = (u8 *)(scratch.end - 0x2C); /* node of the heap's list entry */
        if (frameHeap == 0) {
            PANIC(lbl_80325E14, 0x193, lbl_80325DF0);
        }
        it = *(s32 *)((u8 *)(player + 0x18) + 4);
        LIST_ERASE((u8 *)(player + 0x18), &it);
        *(void **)(frameHeap + 0x34) = sound;
        {
            scratch.end = (u32)(frameHeap + 4); /* the heap's mutex */
            *(void **)((u8 *)sound + 4) = (void *)frameHeap;
            OSLockMutex((void *)scratch.end);
            FRAME_HEAP_CLEAR((void *)(frameHeap + 0x1C));
            OSUnlockMutex((void *)scratch.end);
        }
    }

}
    if (ambientInfo != 0) {
        if (ambientInfo != 0) {
            /* Copy the ambient arg out of the caller's block and let the sound
             * update it through the ambient callbacks. */
            void *arg = (*(AmbientArgAllocaterCallbackEarly **)(ambientInfo + 8))->detail_AllocAmbientArg(*(s32 *)(ambientInfo + 0x10));
            if (arg != 0) {
                memcpy(arg, (const void *)*(s32 *)(ambientInfo + 0xC), (u32)*(s32 *)(ambientInfo + 0x10));
                ATTACH_AMBIENT_ARG(sound, *(void ***)ambientInfo, *(s32 *)(ambientInfo + 4), *(void ***)(ambientInfo + 8), (s32)arg);
            }
        }
    }
    *(u8 *)((u8 *)sound + 0x74) = (u8)priority;
    *(s32 *)((u8 *)sound + 0x40) = ambientPriority;
    { /* Link the sound into the player's sound list (+0x00, node +0xC0). */
        void *it;
        scratch.end = player + 4;
        if (sound == 0) {
            PANIC((const char *)kLinkListHFile_3, 0x233, (const char *)kNullPointerMsg_3);
        }
        it = (void *)scratch.end;
        LIST_INSERT((void *)player, &it, (u8 *)sound + 0xC0);
    }
    *(s32 *)((u8 *)sound + 0x10) = player;
    if (externalPlayer != 0) {
        EXTERNAL_INSERT_SOUND((void *)externalPlayer, sound);
    }
    { /* Link the sound into the player's priority-sorted list (+0x0C, node +0xC8),
         * in front of the first sound that outranks this one. */
        void *insertIt;
        struct { void *node; } insertIter;
        void *&insertPos = insertIter.node;
        insertPos = *(void **)(player + 0x10);
        while (insertPos != (void *)(player + 0x10)) {
            if (insertPos == 0) {
                PANIC(lbl_80326348, 0x23D, lbl_80326324);
            }
            s32 entryPriority = *(u8 *)((u8 *)insertPos - 0x54) + *(s32 *)((u8 *)insertPos - 0x88);
            s32 entryListPriority = ClampS32_E(entryPriority, 0, 0x7F);
            s32 newPriority = *(u8 *)((u8 *)sound + 0x74) + *(s32 *)((u8 *)sound + 0x40);
            s32 newListPriority = ClampS32_E(newPriority, 0, 0x7F);
            if (newListPriority < entryListPriority) {
                break;
            }
            insertPos = *(void **)insertPos;
        }
        if (sound == 0) {
            PANIC((const char *)kLinkListHFile_2, 0x233, (const char *)kNullPointerMsg_2);
        }
        insertIt = insertPos;
        Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListImpl8Iterator((u8 *)(player + 0xC), &insertIt, (u8 *)sound + 0xC8);
    }
#undef PANIC
#undef LIST_INSERT
#undef LIST_ERASE
#undef POOL_ALLOC
#undef NEW_STRM_SOUND
#undef CHECK_PLAYABLE
#undef EXTERNAL_INSERT_SOUND
#undef FRAME_HEAP_CLEAR
#undef ATTACH_AMBIENT_ARG
    return sound;
}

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
/* Allocate a streaming sound for one player, evicting the lowest-priority active
   sound if the pool is full, and wire it into the manager/player sound lists. */
extern "C" void *allocStrmSoundInstance(s32 player, s32 priority, s32 requestedPriority, s32 ambientInfo, s32 externalPlayer, s32 soundId, void *manager) {
    /* Allocate a streaming sound for one player, evicting the lowest-priority
     * active sound when the pool is full.  detail::SoundInstanceManager::Alloc
     * takes a free StrmSound out of the instance pool; when the pool is full it
     * takes the sound with the lowest priority away from that list (stopping it
     * first) if the new sound outranks it, and gives up otherwise.  The new sound
     * is then built up: the player's first free frame heap, a copy of the ambient
     * arg with its update callback, its priority (+0x74) and ambient priority
     * offset (+0x40), and links into the manager's priority list (+0x4, node
     * +0xB8), the player's sound list (+0x00, node +0xC0), the player's priority
     * list (+0x0C, node +0xC8) and the external player's sound list.  Returns the
     * sound, or 0 when it could not be started. */
#define PANIC Panic__Q26nw4hbm2dbFPCciPCce
#define LIST_INSERT Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode
#define LIST_ERASE Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator
#define POOL_ALLOC AllocImpl__Q44nw4r3snd6detail8PoolImplFv
#define NEW_STRM_SOUND constructStrmSound            /* StrmSound::StrmSound() */
#define CHECK_PLAYABLE CheckPlayableSoundCount__Q36nw4hbm3snd11SoundPlayerFiPQ46nw4hbm3snd6detail19ExternalSoundPlayer
#define EXTERNAL_INSERT_SOUND InsertSoundList__Q46nw4hbm3snd6detail19ExternalSoundPlayerFPQ46nw4hbm3snd6detail10BasicSound
#define FRAME_HEAP_CLEAR fn_800EC1A4          /* FrameHeap::Clear() */
#define ATTACH_AMBIENT_ARG setSoundAllocArgs
    union { s32 request; u32 end; } scratch; /* one register the original reused
                                                for the requested priority and for
                                                the list ends and node pointers */
    s32 ambientPriority;
    s32 listPriority;
    void *sound;

    if (manager == 0) {
        return 0;
    }
    scratch.request = requestedPriority;
    /* The ambient arg's callback hands out this sound's ambient priority, which
     * the sound itself carries as its priority offset. */
    ambientPriority = AmbientInfo_GetPriority_Str(ambientInfo, soundId);
    listPriority = ClampS32_Str(scratch.request - ambientPriority, 0, 127);
    if (CHECK_PLAYABLE((void *)player, listPriority, (void *)externalPlayer) == 0) {
        return 0;
    }
    { /* SoundInstanceManager::Alloc(listPriority), inlined. */

    sound = 0;
    void *it;
    struct { u32 old; } lock;
    u32 &irq = lock.old;
    struct { void *node; } iter;
    void *&pos = iter.node;
    
    {
        s32 ok = 0;
        if (listPriority >= 0 && listPriority <= 0x7F) {
            ok = 1;
        }
        if (ok == 0) {
            PANIC(lbl_803260F0, 0x5C, lbl_803260AC, listPriority, 0, 0x7F);
        }
    }
    lock.old = OSDisableInterrupts();
    void *freeSound = POOL_ALLOC(manager);
    if (freeSound != 0) {
        sound = freeSound;
        if (freeSound != 0) {
            sound = NEW_STRM_SOUND(freeSound, manager);
        }
    } else {
        /* Pool empty: the priority list is sorted with the lowest priority in
         * front, so that is the only sound this one may take over. */
        u8 *node;
        u8 *lowest;
        if (*(s32 *)((u8 *)manager + 4) == 0) {
            OSRestoreInterrupts(irq);
            sound = 0;
            goto allocation_done;
        }
        if (*(s32 *)((u8 *)manager + 4) == 0) {
            PANIC(lbl_80325924, 0x1F1, lbl_80325900);
        }
        node = *(u8 **)((u8 *)manager + 8);
        if (node == 0) {
            PANIC(sStrmLinkListFile2, 0x23D, sStrmNotNullPMsg2);
        }
        lowest = node - 0xB8; /* the sound its manager node (+0xB8) belongs to */
        if (lowest == 0) {
            PANIC(lbl_803258F4, 0x193, lbl_803258D0);
        }
        if (lowest == 0) {
            OSRestoreInterrupts(irq);
            sound = 0;
            goto allocation_done;
        }
        {
            /* BasicSound::CalcPriority_(): own priority (+0x74) plus offset (+0x40). */
            s32 lowestPrio = *(u8 *)(lowest + 0x74) + *(s32 *)(lowest + 0x40);
            s32 clamped = lowestPrio > 0x7F ? 0x7F : (lowestPrio < 0 ? 0 : lowestPrio);
            if (listPriority < clamped) {
                OSRestoreInterrupts(irq);
                sound = 0;
                goto allocation_done;
            }
        }
        ((BasicSoundVirtuals_Str *)lowest)->Stop(0);
        freeSound = POOL_ALLOC(manager);
        sound = freeSound;
        if (freeSound == 0) {
            PANIC(lbl_80326094, 0x72, lbl_8032606C);
        }
        if (sound != 0) {
            sound = NEW_STRM_SOUND(sound, manager);
        }
    }
    /* Insert into the manager's priority-sorted list, in front of the first
     * sound that outranks this one. */
    pos = *(void **)((u8 *)manager + 8);
    scratch.end = (u32)manager + 8;
    while ((u32)pos != scratch.end) {
        if (pos == 0) {
            PANIC(sStrmLinkListFile2, 0x23D, sStrmNotNullPMsg2);
        }
        if (listPriority < ClampS32_Str(*(u8 *)((u8 *)pos - 0x44) + *(s32 *)((u8 *)pos - 0x78), 0, 0x7F)) {
            break;
        }
        pos = *(void **)pos;
    }
    if (sound == 0) {
        PANIC(sStrmLinkListFile, 0x233, sStrmNotNullPMsg);
    }
    it = pos;
    LIST_INSERT((u8 *)manager + 4, &it, (u8 *)sound + 0xB8);
    OSRestoreInterrupts(irq);

    }
allocation_done:
    if (sound == 0) {
        return 0;
    }
    { /* Give the sound the first frame heap still on the player's heap list. */

    if (*(s32 *)(player + 0x18) != 0) {
        u8 *frameHeap;

        s32 it;
        if (*(s32 *)(player + 0x18) == 0) {
            PANIC(lbl_80325E44, 0x1F1, lbl_80325E20);
        }
        scratch.end = *(s32 *)(player + 0x1C);
        if (scratch.end == 0) {
            PANIC(lbl_80325DE4, 0x23D, lbl_80325DC0);
        }
        frameHeap = (u8 *)(scratch.end - 0x2C); /* node of the heap's list entry */
        if (frameHeap == 0) {
            PANIC(lbl_80325E14, 0x193, lbl_80325DF0);
        }
        it = *(s32 *)((u8 *)(player + 0x18) + 4);
        LIST_ERASE((u8 *)(player + 0x18), &it);
        *(void **)(frameHeap + 0x34) = sound;
        {
            scratch.end = (u32)(frameHeap + 4); /* the heap's mutex */
            *(void **)((u8 *)sound + 4) = (void *)frameHeap;
            OSLockMutex((void *)scratch.end);
            FRAME_HEAP_CLEAR((void *)(frameHeap + 0x1C));
            OSUnlockMutex((void *)scratch.end);
        }
    }

}
    if (ambientInfo != 0) {
        if (ambientInfo != 0) {
            /* Copy the ambient arg out of the caller's block and let the sound
             * update it through the ambient callbacks. */
            void *arg = (*(AmbientArgAllocaterCallback_Str **)(ambientInfo + 8))->detail_AllocAmbientArg(*(s32 *)(ambientInfo + 0x10));
            if (arg != 0) {
                memcpy(arg, (const void *)*(s32 *)(ambientInfo + 0xC), (u32)*(s32 *)(ambientInfo + 0x10));
                ATTACH_AMBIENT_ARG(sound, *(void ***)ambientInfo, *(s32 *)(ambientInfo + 4), *(void ***)(ambientInfo + 8), (s32)arg);
            }
        }
    }
    *(u8 *)((u8 *)sound + 0x74) = (u8)priority;
    *(s32 *)((u8 *)sound + 0x40) = ambientPriority;
    {
        /* Link the sound into the player's sound list (+0x00, node +0xC0). */
        void *it;
        scratch.end = player + 4;
        if (sound == 0) {
            PANIC((const char *)kLinkListHFile_3, 0x233, (const char *)kNullPointerMsg_3);
        }
        it = (void *)scratch.end;
        LIST_INSERT((void *)player, &it, (u8 *)sound + 0xC0);
    }
    *(s32 *)((u8 *)sound + 0x10) = player;
    if (externalPlayer != 0) {
        EXTERNAL_INSERT_SOUND((void *)externalPlayer, sound);
    }
    SoundPlayer_InsertPriorityList_Str(player, sound);
#undef PANIC
#undef LIST_INSERT
#undef LIST_ERASE
#undef POOL_ALLOC
#undef NEW_STRM_SOUND
#undef CHECK_PLAYABLE
#undef EXTERNAL_INSERT_SOUND
#undef FRAME_HEAP_CLEAR
#undef ATTACH_AMBIENT_ARG
    return sound;
}
#pragma push
#pragma dont_inline off
#pragma auto_inline off
extern "C" const char kNullPtrMsgPtr72[];
extern "C" const char kSoundInstanceManagerFile72[];
extern "C" const char kPriorityOutOfBounds5CMsg[];
extern "C" const char kSoundInstanceManagerFile5C[];
extern "C" void *allocWaveSoundInstance(s32 player, s32 priority, s32 requestedPriority, s32 ambientInfo, s32 externalPlayer, s32 soundId, void *manager) {
    /* Allocate a wave sound: take a free WaveSound from the instance pool (or
     * evict the lowest-priority one when the pool is full and the new sound
     * outranks it), give it the player's first free frame heap and a copy of the
     * ambient arg, set its priorities, and link it into the manager, player and
     * external-player lists.  Returns 0 when it cannot be started.
     * allocStrmSoundInstance is the streaming counterpart. */
#define PANIC Panic__Q26nw4hbm2dbFPCciPCce
#define LIST_INSERT Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListImpl8Iterator
#define LIST_ERASE Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator
#define POOL_ALLOC AllocImpl__Q44nw4r3snd6detail8PoolImplFv
#define NEW_WAVE_SOUND constructWaveSound            /* WaveSound::WaveSound() */
#define CHECK_PLAYABLE CheckPlayableSoundCount__Q36nw4hbm3snd11SoundPlayerFiPQ46nw4hbm3snd6detail19ExternalSoundPlayer
#define EXTERNAL_INSERT_SOUND InsertSoundList__Q46nw4hbm3snd6detail19ExternalSoundPlayerFPQ46nw4hbm3snd6detail10BasicSound
#define FRAME_HEAP_CLEAR fn_800EC1A4          /* FrameHeap::Clear() */
#define ATTACH_AMBIENT_ARG setSoundAllocArgs
    union { s32 request; u32 end; } scratch; /* one register the original reused
                                                for the requested priority and for
                                                the list ends and node pointers */
    s32 ambientPriority;
    s32 listPriority;
    void *sound;

    if (manager == 0) {
        return 0;
    }
    scratch.request = requestedPriority;
    /* The ambient arg's callback hands out this sound's ambient priority, which
     * the sound itself carries as its priority offset. */
    ambientPriority = AmbientInfo_GetPriority(ambientInfo, soundId);
    listPriority = ClampS32(scratch.request - ambientPriority, 0, 127);
    if (CHECK_PLAYABLE((void *)player, listPriority, (void *)externalPlayer) == 0) {
        return 0;
    }
    { /* SoundInstanceManager::Alloc(listPriority), inlined. */

    sound = 0;
    void *insertPos;
    struct { u32 old; } lock;
    u32 &irqState = lock.old;
    struct { void *node; } iter;
    void *&scanNode = iter.node;

    {
        s32 priorityOk = 0;
        if (listPriority >= 0 && listPriority <= 0x7F) {
            priorityOk = 1;
        }
        if (priorityOk == 0) {
            PANIC(kSoundInstanceManagerFile5C, 0x5C, kPriorityOutOfBounds5CMsg, listPriority, 0, 0x7F);
        }
    }
    lock.old = OSDisableInterrupts();
    void *reclaimed = POOL_ALLOC(manager);
    if (reclaimed != 0) {
        sound = reclaimed;
        if (reclaimed != 0) {
            sound = NEW_WAVE_SOUND(reclaimed, manager);
        }
    } else {
        /* Pool empty: the priority list is sorted with the lowest priority in
         * front, so that is the only sound this one may take over. */
        u8 *firstNode;
        u8 *lowestSound;
        if (*(s32 *)((u8 *)manager + 4) == 0) {
            OSRestoreInterrupts(irqState);
            sound = 0;
            goto allocation_done;
        }
        if (*(s32 *)((u8 *)manager + 4) == 0) {
            PANIC(linkListFileD, 0x1F1, failedAssertIsEmptyMsg);
        }
        firstNode = *(u8 **)((u8 *)manager + 8);
        if (firstNode == 0) {
            PANIC(linkListFileB, 0x23D, nullPointerMsgC);
        }
        lowestSound = firstNode - 0xB8; /* the sound its manager node (+0xB8) belongs to */
        if (lowestSound == 0) {
            PANIC(linkListFileC, 0x193, nullPointerMsgP);
        }
        if (lowestSound == 0) {
            OSRestoreInterrupts(irqState);
            sound = 0;
            goto allocation_done;
        }
        {
            /* BasicSound::CalcPriority_(): own priority (+0x74) plus offset (+0x40). */
            s32 lowestPrio = *(u8 *)(lowestSound + 0x74) + *(s32 *)(lowestSound + 0x40);
            s32 clamped = lowestPrio > 0x7F ? 0x7F : (lowestPrio < 0 ? 0 : lowestPrio);
            if (listPriority < clamped) {
                OSRestoreInterrupts(irqState);
                sound = 0;
                goto allocation_done;
            }
        }
        ((BasicSoundVirtuals *)lowestSound)->Stop(0);
        reclaimed = POOL_ALLOC(manager);
        sound = reclaimed;
        if (reclaimed == 0) {
            PANIC(kSoundInstanceManagerFile72, 0x72, kNullPtrMsgPtr72);
        }
        if (sound != 0) {
            sound = NEW_WAVE_SOUND(sound, manager);
        }
    }
    /* Insert into the manager's priority-sorted list, in front of the first
     * sound that outranks this one. */
    scanNode = *(void **)((u8 *)manager + 8);
    scratch.end = (u32)manager + 8;
    while ((u32)scanNode != scratch.end) {
        if (scanNode == 0) {
            PANIC(linkListFileB, 0x23D, nullPointerMsgC);
        }
        if (listPriority < ClampS32(*(u8 *)((u8 *)scanNode - 0x44) + *(s32 *)((u8 *)scanNode - 0x78), 0, 0x7F)) {
            break;
        }
        scanNode = *(void **)scanNode;
    }
    if (sound == 0) {
        PANIC(linkListFileA, 0x233, nullPointerMsgB);
    }
    insertPos = scanNode;
    LIST_INSERT((u8 *)manager + 4, &insertPos, (u8 *)sound + 0xB8);
    OSRestoreInterrupts(irqState);

    }
allocation_done:
    if (sound == 0) {
        return 0;
    }
    { /* Give the sound the first frame heap still on the player's heap list. */

    if (*(s32 *)(player + 0x18) != 0) {
        u8 *frameHeap;

        s32 insertPos;
        if (*(s32 *)(player + 0x18) == 0) {
            PANIC(lbl_80325E44, 0x1F1, lbl_80325E20);
        }
        scratch.end = *(s32 *)(player + 0x1C);
        if (scratch.end == 0) {
            PANIC(lbl_80325DE4, 0x23D, lbl_80325DC0);
        }
        frameHeap = (u8 *)(scratch.end - 0x2C); /* node of the heap's list entry */
        if (frameHeap == 0) {
            PANIC(lbl_80325E14, 0x193, lbl_80325DF0);
        }
        insertPos = *(s32 *)((u8 *)(player + 0x18) + 4);
        LIST_ERASE((u8 *)(player + 0x18), &insertPos);
        *(void **)(frameHeap + 0x34) = sound;
        {
            scratch.end = (u32)(frameHeap + 4); /* the heap's mutex */
            *(void **)((u8 *)sound + 4) = (void *)frameHeap;
            OSLockMutex((void *)scratch.end);
            FRAME_HEAP_CLEAR((void *)(frameHeap + 0x1C));
            OSUnlockMutex((void *)scratch.end);
        }
    }

}
    if (ambientInfo != 0) {
        if (ambientInfo != 0) {
            /* Copy the ambient arg out of the caller's block and let the sound
             * update it through the ambient callbacks. */
            void *ambientArg = (*(AmbientArgAllocaterCallback **)(ambientInfo + 8))->detail_AllocAmbientArg(*(s32 *)(ambientInfo + 0x10));
            if (ambientArg != 0) {
                memcpy(ambientArg, (const void *)*(s32 *)(ambientInfo + 0xC), (u32)*(s32 *)(ambientInfo + 0x10));
                ATTACH_AMBIENT_ARG(sound, *(void ***)ambientInfo, *(s32 *)(ambientInfo + 4), *(void ***)(ambientInfo + 8), (s32)ambientArg);
            }
        }
    }
    *(u8 *)((u8 *)sound + 0x74) = (u8)priority;
    *(s32 *)((u8 *)sound + 0x40) = ambientPriority;
    {
        /* Link the sound into the player's sound list (+0x00, node +0xC0). */
        void *insertPos;
        scratch.end = player + 4;
        if (sound == 0) {
            PANIC((const char *)kLinkListHFile_3, 0x233, (const char *)kNullPointerMsg_3);
        }
        insertPos = (void *)scratch.end;
        LIST_INSERT((void *)player, &insertPos, (u8 *)sound + 0xC0);
    }
    *(s32 *)((u8 *)sound + 0x10) = player;
    if (externalPlayer != 0) {
        EXTERNAL_INSERT_SOUND((void *)externalPlayer, sound);
    }
    SoundPlayer_InsertPriorityList(player, sound);
#undef PANIC
#undef LIST_INSERT
#undef LIST_ERASE
#undef POOL_ALLOC
#undef NEW_WAVE_SOUND
#undef CHECK_PLAYABLE
#undef EXTERNAL_INSERT_SOUND
#undef FRAME_HEAP_CLEAR
#undef ATTACH_AMBIENT_ARG
    return sound;
}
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

extern "C" void NWC24Data_Init(void* data);


extern "C" const char lbl_80326518[];
extern "C" const char lbl_80326688[];
extern "C" const char lbl_80326738[];
extern "C" char lbl_805598F8;
#pragma scheduling 750
extern "C" s32 fn_800FAB98(void *arg0, void *arg1);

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

extern "C" s32 StrmFile_GetAdpcmParam(void *arg0, void *arg1, s32 index);

#pragma use_lmw_stmw reset
extern "C" s32 fn_800FAF10(void *arg0, void *arg1, u32 arg2, s32 arg3);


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
