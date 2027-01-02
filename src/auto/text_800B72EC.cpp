  #include <types.h>
#include "revolution/OS/OSFastCast.h"
extern "C" {
__declspec(section ".sdata") extern u8 sPathColon[];
/* 12.20 fixed-point multiply. */
 static inline s32 fxmul(s32 a, s32 b) {
    return (s32)(((s64)a * b) >> 20);
}

/* Scale `v` by a 12.20 ramp factor `tbl[idx]`, as the mixer ramp steps do. */
static inline s32 rampMul(s32 v, s32 *tbl, s32 idx) {
    return fxmul(v, tbl[idx]);
}


__declspec(section ".sdata") extern u8 sPathBackslash[];
__declspec(section ".sdata") extern u8 sPathSlash[];
__declspec(section ".sdata") extern u8 sPathEmptyName[];
}
extern "C" s32 getTaskCachedEntry(void *, void *);
extern "C" void VFiPFPATH_InitStrPos(void *, s32, s32);
extern "C" s32 fn_800AC708(void *, u8 *, u32, s32 *);
extern "C" s32 VFiPFENT_ITER_Reset(void *, s32);
extern "C" s32 readVolumeData(void *, u8 *, u32, u32, u32, u32 *, s32);
extern "C" s32 VFiPFPATH_GetLengthFromShortname(s8 *);
extern "C" s32 VFiPFPATH_GetLengthFromUnicode(const u16 *);
extern "C" s32 OSWaitSemaphore(void *);
extern "C" s32 OSInitSemaphore(void *, s32);
extern "C" const char sPrfile2CreateSemaphoreErr[];
struct KeySlot63FC { u32 flags; s32 key; };
static inline s32 KeySlot63FCMatch(KeySlot63FC *e, s32 k) {
    e->flags &= 1;
    return e->flags && e->key == k;
}
struct D0E68Entry {
    u8 bytes[0x30];
};
struct D0E68Objs {
    struct D0E68Entry a[4];
    struct D0E68Entry b[4];
    void *slots[4];
};
struct D0E68Tail {
    u8 pad[0x180];
    void *slots[4];
};
struct CacheHdr1624 {
    u32 flags;
    u16 count;
    u16 extra;
};
typedef u16 *Fn800A4B78Ret;
static inline s32 Fn800B25CCWide(u16 *w) {
    if (*w >= 0xFF41U && *w <= 0xFF5AU) {
        *w -= 0x20;
        return 1;
    }
    return 0;
}
struct Fn800D3C44Str {
    char file[0x134];
    char msg134[0x80];
    char msg1b4[0x2c];
    char msg1e0[0x20];
};
struct Fn800C6774Msgs {
    char file[0x4C];
    char msg4C[0x34];
    char msg80[1];
};
struct Fn800D3B40Str {
    char file[0x134];
    char msg134[0x30];
    char msg164[0x28];
    char msg18C[0x20];
};
#pragma push
#pragma dont_inline on
#pragma scheduling on
extern s32 sAudioRampTables[];
/* Layout of the shared constant table sAudioRampTables: two 8-entry 12.20 crossfade ramps
 * (a at +0, b at +0x20 s32 words), then a 33-value ramp with its trailing byte-pattern
 * words (c at +0x40) and the half-step 33-value ramp (d at +0xE8). */
struct RampTables {
    s32 a[8];
    s32 b[8];
    s32 c[42];
    s32 d[34];
};
struct Fn800BC538Tbl {
    s16 thr[12];
    u8 val[12];
    u8 pad[4];
};
struct Fn800BC538Obj {
    u8 pad0[4];
    s32 mode;
    u8 pad8[0x1C - 8];
    s16 sub;
    u8 pad1E[0x9BC - 0x1E];
    s32 longCount;
    s32 shortCount;
    u8 pad9C4[0x9DC - 0x9C4];
    s32 mixedInit;
    s32 longInit;
    s32 shortInit;
    u8 pad9E8[0x9EC - 0x9E8];
    u8 shortVal[12];
    u8 mixVal[8];
    u8 mixThr[8];
    u8 padA08[0xA2A - 0xA08];
    s16 longThr[22];
    s16 shortThr[12];
};
/* The slice of the audio-effect object (see Fn800BC538Obj for the whole layout) that
 * applyRampScalePair touches.  `mode` (+4) is the effect's variant word; `inited`
 * (+0x9E8, in the hole Fn800BC538Obj leaves between shortInit and shortVal) records
 * that the per-instance ramp table has been built; `tab` (+0xA6E) holds its 33 12.20
 * factors, one per ramp step of the effect. */
struct RampScaleState {
    u8 pad0[4];
    s32 mode;
    u8 pad8[0x9E8 - 8];
    s32 inited;
    u8 pad9EC[0xA6E - 0x9EC];
    s16 tab[33];
};
extern "C" s32 VFiPFDIR_CheckEntry(u8 *, u8 *, s32, s32, u32, s32, s32 *, s32);
extern "C" s32 VFiPFENT_LoadLFNEntryFieldsFromBuf(void *, void *);
extern "C" s32 VFiPFFAT_FormatShortNameField(void *, void *, s32);
extern "C" void VFiPFENT_loadEntryNumericFieldsFromBuf(u8 *, u8 *);
extern "C" s32 VFiPFPATH_transformInUnicode(s16 *, s32, s32);
extern "C" void VFiPFPATH_getLongNameformShortName(void *, void *, s32);
extern "C" s32 VFiPFCACHE_AcquirePage(void *, void **, u32, void **, s32 *);
extern "C" s32 volReadSectors(void *, s32, s32, s32, s32);
extern "C" s32 flushDirtyBlock(void *, void *);
extern "C" s32 fn_800A9DC0(void *object, void *iterator, s32 arg2, s32 arg3, s32 arg4, s32 *arg5);

#pragma pop
extern "C" { typedef s32 Fn800A8D08C4(void *, s32, void **, s32 *); typedef s32 Fn800B05C8C(void *, s32, u32 *); }
#include <revolution/MEM/mem_allocator.h>
extern "C" void *List_GetNext__Q26nw4hbm2utFPCQ36nw4hbm2ut4ListPCv(const void *, const void *);
extern "C" void List_Remove__Q26nw4hbm2utFPQ36nw4hbm2ut4ListPv(void *, void *);
extern "C" void DCInvalidateRange(void *, u32);
extern "C" const char lbl_8031E7E8[];
extern "C" const char lbl_8031E83C[];

static inline s32 fn_800C2DBC_mul20(s32 a, s32 b) { return (s32)(((s64)a * b) >> 20); }
/* The audio-stream context initAudioStream allocates (0xED78 bytes); these are the
 * fields the stream-header reader (parseAudioStreamHeader) fills and getCardAudioInfo reports. */
struct VFiPFCard {
    s8 unk0;      /* channels: 1 mono, 2 stereo */
    u8 pad1[3];
    s32 unk4;     /* stream runs at half the table rate */
    u8 pad8[0x14];
    s16 unk1c;    /* sampling frequency: 0 = 44.1 kHz, 1 = 48 kHz, 2 = 32 kHz */
    u8 pad1e[0x278 - 0x1e];
    s32 unk278;   /* handed to every bit read as its (unused) first argument */
    u8 pad27c[0xed70 - 0x27c];
    s32 unkED70;  /* stream size, from the bitrate tables, in 8-unit words */
    s32 unkED74;  /* channels * (unk4 ? 0x480 : 0x900) */
};
extern "C" s32 OSEnableInterrupts(void);
extern "C" void *OSGetArenaHi(void);
extern "C" void OSRestoreInterrupts(s32);
extern "C" void VIConfigure(void *);
extern "C" void VIFlush(void);
extern "C" s32 VIGetTvFormat(void);
extern "C" void VISetBlack(s32);
extern "C" void VISetNextFrameBuffer(void *);
extern "C" void *getCurrentFrameBuffer(void);
extern "C" u32 getVIRetraceCount(void);
extern "C" u8 sRenderModeNtscInterlaced[];
extern "C" u8 lbl_80303950[];
extern "C" u8 lbl_8030398C[];
extern "C" u8 lbl_803039C8[];
/* The volume a file is read through, as the file-cursor code uses it: the sector
 * size (a power of two) and its log2, which split a byte position into the file
 * sector pos >> shift and the byte offset pos & (sectorSize - 1). */
struct VFiPFVol { u16 sectorSize; u8 pad[0x1e]; u8 shift; };
/* The file a cursor reads: the FAT block fatSectorToPhysicalAddress looks sectors up in, the
 * file's size and the volume its data is read through. */
struct VFiPFFile { u8 pad0[4]; u8 fat[0x260]; u32 size; VFiPFVol *vol; };
/* A file cursor.  `sector` is the file sector `pos` is in and `off` the byte
 * offset in it; `cluster` is the disk sector the FAT maps that file sector to,
 * which fatSectorToPhysicalAddress fills in and is set to 0xFFFFFFFF whenever the mapping has
 * to be looked up again (a fresh cursor, or one advanced across a boundary).
 * VFiPFFILE_Cursor_AdvanceToRead keeps the three in step with pos. */
struct VFiPFCursor { u8 pad0[8]; VFiPFFile *file; u8 pad1[0x10]; u32 pos; u32 cluster; u32 sector; u16 off; };

/* The directory-entry iterator the VFiPFENT code builds on its own stack, with
 * the fields as its readers use them (the VF_ITER_* macros in front of
 * VFiPFENT_findFreeEntries name the same offsets).  The directory being walked is copied
 * into `dir`; it keeps the volume its entries are read through at 0x34, which
 * lands at +0x3C and is what VFiPFENT_ITER_Initialize reads.  VFiPFENT_ITER_Initialize puts an iterator
 * on an entry and VFiPFENT_ITER_Advance moves it on; both read the entry
 * through readVolumeData(volume, entry, sector, sectorOff, 0x20, ...). */
struct VFiPFEntIter {
    volatile u32 position;       /* 0x00 byte position in the directory */
    void *volume;                /* 0x04 volume the entries are read through */
    u8 dir[0x38];                /* 0x08 the directory being walked */
    volatile u32 index;          /* 0x40 entry number */
    u32 sector;                  /* 0x44 sector the entry was read from */
    u16 sectorOff;               /* 0x48 offset of the entry in that sector */
    u16 entriesPerSectorMask;    /* 0x4A entries in a sector, less one */
    u8 entry[0x20];              /* 0x4C the entry last read */
    u8 shift;                    /* 0x6C log2 of the entries in a sector */
};

extern "C" u8 lbl_80407C00[];
extern "C" u8 lbl_80407E00[];
extern "C" { DECL_SECTION(".sdata") extern s32 lbl_805597E8; }
extern "C" { DECL_SECTION(".sdata") extern volatile u32 lbl_8055DDD0; }
extern "C" void AddAnimationLink__Q36nw4hbm3lyt4PaneFPQ36nw4hbm3lyt13AnimationLink(void *, void *);
extern "C" void AddAnimationLink__Q36nw4hbm3lyt8MaterialFPQ36nw4hbm3lyt13AnimationLink(void *a, void *b);
class PaneAnimTransformDispatch {
public:
    virtual void d0(void *, bool);
    virtual void d1(void *, bool);
    virtual void d2(void *, bool);
    virtual void d3(void *, bool);
    virtual void d4(void *, bool);
    virtual void d5(void *, bool);
    virtual void d6(void *, bool);
    virtual void d7(void *, bool);
    virtual void d8(void *, bool);
    virtual void d9(void *, bool);
    virtual void d10(void *, bool);
    virtual void d11(void *, bool);
    virtual void d12(void *, bool);
    virtual void *bindPane(void *, bool);
    virtual void *bindMaterial(void *, bool);
};
extern "C" u8 sdCardMutex[0x18];
extern "C" u8 sdCardPaths[];
extern "C" const char sRemoteSpkAssertMsg[];
extern "C" s32 sdCardBusy;
extern "C" s32 sdLibHeap;
extern "C" s32 *sdIoctlBuffer;
extern "C" void *sdHostRegIoctlBuf;
extern "C" const char sdCardMessages[];
extern "C" const char lbl_8031B878[];
extern "C" s32 IOS_Open(const char *, s32);
extern "C" s32 IOS_Ioctl(s32, s32, void *, s32, void *, s32);
extern u32 gRootParentListHead;
extern "C" s32 volWriteSectors(void *, s32, s32, s32, s32);
extern "C" void playRemoteSpeakerSound(void *, void *, s32);
extern "C" u8 lowBitMasks[];
extern "C" void getCalendarDateTime(void *, void *);
extern "C" s32 WPADSetSamplingCallback(s32, void *);
extern "C" s32 strNCmpWide(u16 *, u16 *, s32);
extern "C" void recordRequestResult(void *, s32);
namespace homebutton { namespace gui { class PaneManager { public: ~PaneManager(); static void operator delete(void *); void setAllBoundingBoxComponentTriggerTarget(bool); }; } }
namespace homebutton {
class GroupAnmController {
public:
    virtual void d0();
    virtual void calc();
    u8 pad4[8];
    f32 m_value;
    u8 pad10[4];
    s32 m_state;
    u8 pad18[8];
    void *m_list;
    void *m_pane;
    void do_calc();
};
}
static inline s32 fixedMul20(s32 lhs, s32 rhs) {
    return (s32)(((s64)lhs * rhs) >> 20);
}
static inline s32 fixedMulAdd20(s32 lhs, s32 rhs, s32 lhs2, s32 rhs2) {
    return fixedMul20(lhs, rhs) + fixedMul20(lhs2, rhs2);
}
struct Fn800C0440Context { u8 pad[0xC]; volatile u32 bitIndex; volatile s32 limit; };
extern "C" { DECL_SECTION(".sdata") extern s32 lbl_80559270[]; }
extern "C" s32 vfiToupper(s32);
extern "C" s32 VFiPFCACHE_DoReadPage(void *, s32, s32, s32, s32);
extern "C" { DECL_SECTION(".sdata") extern const u8 sPathEmptyName2[]; }
extern "C" { DECL_SECTION(".sdata") extern const u8 sDirSepBackslash[]; }
extern "C" { DECL_SECTION(".sdata") extern const u8 sDirSepSlash[]; }
extern "C" { DECL_SECTION(".sdata") extern const u8 sDirStarWildcard[]; }
extern "C" { DECL_SECTION(".sdata") extern const u8 sDirQuestionWildcard[]; }
extern "C" u32 readLe16(u8 *);
extern "C" s32 getStrPosCode(void *);
extern "C" s32 strCmpBytes(u8 *, u8 *);
extern "C" s32 getStrPosForm(void *, u32);
extern "C" s16 parseNumericPathToken(void *, u32, u32);
extern "C" u8 sDotName, sDotDotName, sReservedChar01, sReservedChar02;
extern "C" u16 VFiPFPATH_readNextChar(void *, s32);
extern "C" u32 VFiPFPATH_DoMatchFileNameWithPattern(u16, s32 *, u16, s32 *, s32);
extern "C" s32 initPathStringRange(void *, s32, u32);
extern "C" void setPathLocalStr(void *, void *);
extern "C" s32 VFiPFENT_InitIterator(void *, void *, s32, s32);
extern "C" char *strCopyBytes(char *, char *);
extern "C" s32 strLenBytes(s32);
extern "C" s32 pfkCreateSemaphore(void *);
extern "C" Fn800A4B78Ret strCopyWide(u16 *, u16 *);
extern "C" s32 fn_800AA924(void *, void *, s32, s32, s32, s32, s32 *, s32 *);
extern "C" s32 VFiPFPATH_transformInUnicode(s16 *, s32, s32);
#define VFT_RET int
extern "C" VFT_RET VFiPFPATH_transformFromUnicodeToNormal(u16 *, u16 *);
namespace nw4hbm { namespace lyt { class Pane; class Material; namespace res { class AnimationBlock; } class ResourceAccessor { public: virtual ~ResourceAccessor(); virtual void *GetResource(u32, const char *, u32); }; class AnimTransformBasic { public: void Animate(unsigned long, Pane *); void Animate(unsigned long, Material *); void Bind(Material *); void Bind(Pane *, bool); void SetResource(const res::AnimationBlock *, ResourceAccessor *); }; } }

extern "C" const char lbl_8031EE58[];
extern "C" { DECL_SECTION(".sdata") extern const char lbl_805597F0[]; }
extern "C" const char sAnimTargetPaneMaxAssertMsg[];
extern "C" f32 lbl_80560E64;
class Freeable800C6A1C { public: virtual void free(s32); };
class Pad1F0_800C6A1C { public: u8 pad[0x1F0]; };
class Freeable1F0_800C6A1C : public Pad1F0_800C6A1C { public: virtual void free(s32); };
class Freeable28_800C6A1C { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void free(s32); };
extern "C" s32 vfClaimCachePage(s32, void **, s32 *, s32, s32 *);
extern "C" s32 VFiPFCACHE_ReadPageBytes(void *, void *, u32, u32, s32);
extern "C" s32 readFatClusterSector(void *, void *, u32);
extern "C" s32 readFat12EntryViaCache(void *, u16, u32 *, void *);
extern "C" s32 VFiPFFAT_WriteSectorToCache(void *, void *, u32, u16, s32);
extern "C" s32 VFiPFFAT_GetEntry32Page(void *, s32, u32 *, void *);
extern "C" s32 readFatClusterEntryPage(void *, s32, u32 *, void *);
class Fn800C6610Dispatch { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(void *); };
class PaneDrawDispatch { public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14();
    virtual s32 isVisible();
};
extern "C" f32 lbl_80560E28, lbl_80560E30;
extern "C" u8 lbl_80560E2C, lbl_80560E2D, lbl_80560E2E, lbl_80560E2F;
extern "C" void updateTrigPane__Q210homebutton10HomeButtonFv(void *);
extern "C" void GXSetCullMode(s32);
extern "C" void GetLayoutRect__Q34nw4lyt6LayoutCFv(f32 *, void *);
extern "C" void *GetSoundPlayer__Q36nw4hbm3snd18SoundArchivePlayerFUl(void *, u32);
extern "C" void SetInitialVolume__Q46nw4hbm3snd6detail10BasicSoundFf_800F877C(void *, f32);
extern "C" void Start__Q210homebutton9RemoteSpkFv(void *);
extern "C" void fn_800C81F0(void *, s32);
extern "C" void homeButtonSetupRemote(void *);
extern "C" void clearControllerFlags(void *);
extern "C" void clearRemoteSpeakerFloatFields(void *);
extern "C" void homeButtonControllerNoopReset(void);
extern "C" void clearRemoteSpkToneFlags(void *);
extern "C" void clearControllerActive(s32 *);
extern "C" f32 lbl_80560DC8, lbl_80560DCC, lbl_80560DD8;
extern "C" u8 lbl_8031D840[];
extern "C" void drawColoredLine(s32, u8 *, f32, f32, f32, f32, f32);
struct B240 { u32 w[144]; };
extern "C" void NANDSetUserData(void *, s32);
extern "C" u16 pathTokenStrLen(void *);
extern "C" void VFiPFSTR_MoveStrPos(void *, s16, s32);
extern "C" s32 VFiPFPATH_GetNextTokenOfPath(void *, s32);
extern "C" void GXClearVtxDesc(void);
extern "C" void GXSetVtxDesc(u32, u32);
extern "C" void GXSetVtxAttrFmt(u32, u32, u32, u32, u32);
extern "C" void GXSetNumChans(u32);
extern "C" void GXSetChanCtrl(u32, u32, u32, u32, u32, u32, u32);
extern "C" void GXSetNumTexGens(u32);
extern "C" void GXSetNumTevStages(u32);
extern "C" void GXSetTevOrder(u32, u32, u32, u32);
extern "C" void GXSetBlendMode(u32, u32, u32, u32);
extern "C" void GXLoadPosMtxImm(const f32*, u32);
extern "C" void GXSetTevOp(u32, u32);
extern "C" void GXSetLineWidth(u32, u32);
extern "C" void PSMTXRotRad(f32 (*)[4], f32, f32, f32);
extern "C" void GXBegin(u8, u8, u16);
extern "C" s32 lbl_8031D700[];
extern "C" const char lbl_8031E764[];
extern "C" const char lbl_8031E740[];
#include <revolution/OS/OSAlarm.h>
#include <stdarg.h>
namespace nw4hbm { namespace db { namespace detail {
/* nw4hbm::db::detail::ConsoleHead (db_console.cpp): the state of one on-screen
   debug console. Its text is a ring buffer of lineCount strings, each of
   lineWidth+1 bytes; lines are numbered absolutely from 0, of which the
   oldest droppedLines are no longer in the ring. */
struct ConsoleHead {
    char *lines;       /* 0x00 ring buffer of NUL-terminated lines */
    u16 lineWidth;     /* 0x04 characters per line */
    u16 lineCount;     /* 0x06 lines the ring buffer holds */
    u16 pad8;          /* 0x08 */
    u16 flags;         /* 0x0A bit 1: drop the tail of a line too long for it; bit 2: stop at the last line instead of wrapping the ring back to 0 */
    u16 writeLine;     /* 0x0C ring index of the line being written */
    u16 column;        /* 0x0E characters already written on that line */
        u16 partial;        /* 0x10 the line being written holds text not yet terminated */
    u16 readLine;      /* 0x12 ring index of the oldest line kept */
    s32 droppedLines;  /* 0x14 lines overwritten and no longer in the ring */
    s32 topLine;       /* 0x18 absolute index of the first line to display (scroll position) */
    s16 drawX;         /* 0x1C screen position of the console's first character */
    s16 drawY;         /* 0x1E */
    u16 viewLines;     /* 0x20 lines the console shows at once */
    u8 visible;        /* 0x22 shown by Console_DrawDirect */
};
} s32 Console_GetTotalLines(detail::ConsoleHead *); } }
extern "C" void OSLockMutex(void*);
extern "C" void OSUnlockMutex(void*);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *, ...) __attribute__((noreturn));
extern "C" const char sConsoleSourceFile[];
extern "C" const char sConsoleNotNullMsg[];
extern "C" char gConsoleMutex[];
extern "C" s32 VFiPFVOL_IsMediaPresent(void *);
extern "C" const char sArcResourceAccessorFile[];
extern "C" const char sArcResourceAssertMsg[];
extern "C" { DECL_SECTION(".sdata") extern const char sArcCurrentDir[]; }
extern "C" { DECL_SECTION(".sdata") extern const char sArcParentDir[]; }
extern "C" u32 arcCloseDir(void *);
extern "C" s32 initializeVfFileSystem(u32, void *);
extern "C" s32 VFiPFCODE_CP932_OEM2Unicode(s32, u16 *);
extern "C" s32 VFiPFCODE_CP932_Unicode2OEM(s32, u32 *);
extern "C" s32 VFiPFCODE_CP932_isOEMMBchar(s32, s32);
extern "C" s16 cp932OemCharWidth(s32);
extern "C" s16 cp932UnicodeCharWidth(s32);
extern "C" s32 cp932IsUnicodeMBchar(void);
extern "C" void initVolumeLock(void *);
extern "C" void __AXDSPInitCallback_800B7860(void);
extern "C" void initVfFileSystemThunk(void);
extern "C" void vfInitSuccessHook(void);
extern "C" void getCurrentTaskIdThunk(void);
extern "C" s32 getCurrentTaskId(s32 *);
extern "C" void homeButtonEmptyMethod(void);
extern "C" void homeButtonEventHandlerEmptySlot38(void);
extern "C" void DetachSound__Q34nw4r3snd11SoundHandleFv(void);
extern "C" void detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(void*, void*, u32, void*, void*, void*);
extern "C" s32 lbl_802F4588[];
  #define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(expr) + (offset)))
typedef struct BDF4CState {
    u8 pad0[4];
    s32 field4;
    s32 field8;
    u8 padC[8];
    s32 field14;
    s32 field18;
    u8 pad1C[0x25C];
    s32 field278;
} BDF4CState;
struct VFiPFEntryCopy240 { u32 word[0x90]; };
struct VFiPFEntryLocalFrame { u8 prefix[0x78]; VFiPFEntryCopy240 copied; };
struct VFiPFEntryFlag234 { u8 pad[0x234]; u32 flag; };
extern "C" void VFipf_memcpy(void *, const void *, u32);
extern "C" s32 NANDGetLengthAsync(void *, u32 *);
extern "C" s32 NANDSeek(void *, s32, s32);
extern "C" s32 NANDClose(void *);
extern "C" s32 NANDOpen(void *, void *, s32);
extern "C" u8 sDeviceSlotTable[];
extern "C" s32 NANDWrite(void *, const void *, u32);
extern "C" u32 lbl_8055DDB0;
extern "C" const char sHbmRemoteSpkFile[];
extern "C" const char sGetInstanceAssertMsg[];
extern "C" s32 OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(s32);
extern "C" s32 WPADCanSendStreamData(s32);
/* The ADPCM encoder state of WENCGetEncodeData below, field for field as
 * include/revolution/WENC/wenc.h declares it.  That header is not included:
 * its prototype types this function's first and last arguments, and this
 * unit's copy keeps them void *.  The guard is the header's, so including it
 * here later still works. */
#ifndef RVL_SDK_WENC_H
#define RVL_SDK_WENC_H
typedef enum {
    WENC_FLAG_USER_INFO = (1 << 0), /* keep the caller's state instead of starting over */
} WENCFlag;
typedef struct WENCInfo {
    s32 xn;        /* 0x00 predicted sample value */
    s32 dl;        /* 0x04 step size */
    s32 qn;        /* 0x08 last quantized difference */
    s32 dn;        /* 0x0C difference still to quantize */
    s32 dlh;       /* 0x10 half step */
    s32 dlq;       /* 0x14 quarter step */
    u8 padding[8]; /* 0x18 */
} WENCInfo;
#endif
extern "C" s32 WENCGetEncodeData(void *, u32, const s16 *, s32, void *);
extern "C" void WPADiSendSpeakerStreamData(s32, void *, s32);
extern "C" void *iosAlloc(s32, s32);
extern "C" s32 iosFree(s32, void *);
extern "C" s32 IOS_Ioctlv(s32, s32, s32, s32, void *);
extern "C" s32 IOS_IoctlvAsync(s32, s32, s32, s32, void *, void *, void *);
extern "C" void *lbl_8055DD74;
extern "C" void *lbl_8055DD80;
extern "C" s32 sdCommandAsyncComplete(s32, void *);

  namespace homebutton {
  namespace gui {
  struct PaneComponent {
      u8 pad0[0x28];
      void *vtable;
      u8 pad8[0x4];
      void *pane;
      u8 pad4[0x84];
  };
  }
  }
extern "C" void getVolumeByPath(s32 arg0);
extern "C" s32 vfUpdateMountState(void *);
extern "C" void vfLockRelease(void *arg0);
extern "C" s32 vfLockAcquire(void *arg0);
extern "C" s32 VFiPFVOL_UpdateMountState(void *arg0);
extern "C" s32 VFiPFVOL_IsMountPending(void *);
extern "C" s32 vfIsUnmountPending(void *);
extern "C" void vfClearUnmountPending(void *);
extern "C" void vfClearMountPending(void *);
extern "C" s32 vfPollVolumeStatus(void *, s32);
#pragma push
#pragma dont_inline off
static inline s32 VFiPFVOL_do_unmount(void *arg0, s32 arg1) {
    s32 res = vfPollVolumeStatus(arg0, arg1);
    if (res != 0) {
        return res;
    }
    if (*(u16 *)((u8 *)arg0 + 0x1F8C) & 8) {
        *(s32 *)((u8 *)arg0 + 0x1654) = 0;
        *(s32 *)((u8 *)arg0 + 0x189C) = 0;
        *(s32 *)((u8 *)arg0 + 0x1AE4) = 0;
        *(s32 *)((u8 *)arg0 + 0x1D2C) = 0;
    }
    *(u16 *)((u8 *)arg0 + 0x1F8C) &= ~8;
    return 0;
}
#pragma pop
extern "C" s32 vfMountVolume(void *);
extern "C" void VFiPFDIR_FinalizeAllDirs(u8 *);
extern "C" void VFiPFFILE_FinalizeAllFiles(u8 *);
extern "C" s32 vfClearRootDirectory(void *);
extern "C" s32 VFiPFCACHE_WriteData(s32, void *, s32, u16, u32, u32 *, u32);
extern "C" void vfSetVolumeName(void *, const void *);
extern "C" s32 getEntryInfoFromPath(void *arg0, s32 arg1, s32 arg2, void *arg3);
extern "C" s32 getEntryInfo(void *arg0);
extern "C" s32 vfFinalizeFile(void *arg0);
extern "C" s32 VFiPFENT_findFreeEntries(void *arg0, u32 arg1, void *arg2, void *arg3, s32 arg4, s32 *arg5);
extern "C" s32 findVFiPDirectoryEntry(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 *arg6, s32 *arg7);
extern "C" s32 acquireDeviceRequestSlot(void *arg0, s32 arg1, s32 *arg2);
extern "C" s32 closeDeviceOperation(void *);
extern "C" s32 clearDeviceCallbacks(void *);
extern "C" void *lbl_8055DD94;
extern "C" u32 lbl_8055DD90;
#define gArenaEnd lbl_8055DD90    /* start + size - 4: high-water mark for bump allocations */
#define gArenaCursor lbl_8055DD94 /* next free address, rounded up to a 4-byte boundary */
extern "C" void fillMemory(s32 *, s32, u32);
extern "C" void initDecodeArena(s32, s32);
extern "C" void *allocFromArena(s32);
extern "C" u32 lbl_802EEF40[];
extern "C" s32 readFat12ClusterEntry(void *, s32, s32 *);
extern "C" s32 readFat16ClusterEntry(void *, s32, s32 *);
extern "C" s32 readFat32ClusterEntry(void *, s32, s32 *);
extern "C" s32 parseAudioStreamHeader(void *, s32, s32);
extern "C" void synthSamplePair(s32 *, s32 *, u32, s16 *, u32, s32);
extern "C" void synthSampleBlock(void *, void *, s32, s32, s32);
extern "C" u32 synthCoefsPrimary[];
extern "C" u32 synthCoefsBlock[];
extern "C" { DECL_SECTION(".sdata") extern s32 lbl_8055DD28; }
extern "C" s32 sNandSlotLock;
extern "C" s32 pfkGetSemaphore(s32);
extern "C" s32 pfkReleaseSemaphore(s32);
extern "C" s32 prfile2ReadBlocks(s32, s32, s32, s32, s32 *, s32);
struct FatCopyA { s32 w[4]; };
struct FatCopyB { s32 w[3]; };
extern "C" s32 vfManagerBlock[];
struct CacheEnt { u32 flag; s32 key; };
static inline s32 CacheEntMatch(CacheEnt *e, s32 key) {
    e->flag &= 1;
    return e->flag != 0 && key == e->key;
}
static inline s32 CacheEntFind(s32 key) {
    CacheEnt *e = (CacheEnt *)((u8 *)vfManagerBlock + 0x88);
    if (CacheEntMatch(e, key)) return 1;
    if (CacheEntMatch(e + 1, key)) return 1;
    if (CacheEntMatch(e + 2, key)) return 1;
    return 0;
}
extern "C" s32 sFft32Twiddles[];
extern "C" void fftButterflyStride16(s32 *, s32 *, s32 *);
extern "C" void fftButterflyStride8(s32 *, s32 *, s32 *);
extern "C" void fftButterflyStride4(s32 *, s32 *, s32 *);
extern "C" void fftButterflyStride2(void *, void *, void *);
extern "C" void fftButterflyStride1(void *, void *, s32 *);
extern "C" void permuteFftInput(void *, void *, s32);
extern "C" u32 fn_80060CC0(void*, u32, u32);
extern "C" void *lbl_80407780[];
extern "C" f32 lbl_80560E20;
extern "C" f32 lbl_80560E38;
extern "C" u8 lbl_80407600[];
extern "C" u8 wpadChannelInfoReceived[];
extern "C" f32 lbl_80560E40;
extern "C" f32 lbl_80560E3C;
extern "C" s32 WPADiIsSpeakerEnabled(void*);
class D0BA4Dispatch { public: virtual ~D0BA4Dispatch(); virtual void vf1(); virtual void vf2(); virtual void vf3(D0BA4Dispatch *); };
typedef void (*Unk800B7E18Callback)(u8);
extern "C" Unk800B7E18Callback sStatusCallbacks[];
extern "C" s32 gDriveResourceHandles[];
extern "C" s32 gDriveCacheHandles[];
extern "C" s32 closeVolumeDevice(void *);
extern "C" void finalizeVolumeLock(void *);
extern "C" s32 detachDriveMasked(s8);
extern "C" s32 releaseResourceSlotThunk(s32);
extern "C" s32 releaseCacheHandle(s32);
extern "C" s32 freeResourceSlot(s32 *);
extern "C" void dispatchFirstStatusCallback(u32);
  extern "C" Unk800B7E18Callback sdCardStatusCallback1;
  extern "C" Unk800B7E18Callback sdCardStatusCallback2;
  extern "C" s32 setSdCardStatusCallbacks(Unk800B7E18Callback, Unk800B7E18Callback);
extern "C" s32 openSdCardDevice(s32, void**);
extern "C" s32 readSdCardStatus(void*, u32*);
extern "C" s32 setupSdCard(void*);
extern "C" s32 IOS_Close(s32);
extern "C" u8 querySdStatusByte(s32,u8*,s32);
extern "C" void markEntryBusyAndNotify(s32);
extern "C" s32 sdLibHeap;
extern "C" u32 sdCardStatus;
extern "C" u8 VFiPFSD_state[];
extern "C" s32 s_nandInitialized;
struct IosDevice;
extern "C" s32 fn_800BBEA4(IosDevice *, s32, s32 *, s32);
extern "C" s32 NANDInit(void);
extern "C" s32 NANDGetCurrentDir(char *);
struct Fn800B94ECInitArgs { s32 initialized; s32 mode; void *callback; };
extern "C" char s_nandCurrentDir[];
extern "C" s32 VFiPFSD_lread(s32, s32, s32, s32, s32 *);
extern "C" const char sPrfile2GetTaskIdErr[];
extern "C" const char sFailedOSGetCurrentThread[];
extern "C" s32 unmountDriveChecked(s8);
extern "C" s32 strNCmpWide(u16 *, u16 *, s32);
extern "C" s32 divideWidth(s32, u16 *, s16 *);

struct NandEntry {
    u32 key;
    u8 pad0[0x50];
    u32 length;
    u8 nand[0x94];
    s32 error;
};
extern "C" s32 NANDGetLengthAsync(void *, u32 *);
extern "C" s32 NANDSeek(void *, s32, s32);
extern "C" s32 NANDRead(void *, void *, u32);
extern "C" void VFipf_memcpy(void *, const void *, u32);
  #include <revolution/OS/OSAlarm.h>
#include <revolution/OS/OSTime.h>
#include <revolution/ARC/arc.h>
  #include <string.h>
  #include <printf.h>
  #pragma opt_tail_call on

namespace homebutton {
/* One WPAD remote's home-button state: the channel it drives, the two WPAD
 * callbacks homebutton replaced (kept so they can be chained to and put back),
 * and the remote-speaker tone it watches through m_soundPlayer. */
class Controller {
public:
    s32 m_channel;          // 0x00 WPAD remote this controller drives
    u8 pad4[0x20];
    void *m_soundPlayer;    // 0x24 archive player that plays the tone
    void *m_prevConnectCb;   // 0x28 WPAD callback to chain/restore (WPADSetSamplingCallback)
    void *m_prevExtensionCb; // 0x2C WPAD callback to chain/restore (WPADSetSamplingCallback_800603D0)
    u32 m_playStartHi;      // 0x30 OSGetTime() when the tone started playing
    u32 m_playStartLo;      // 0x34
    u32 m_stopStartHi;      // 0x38 OSGetTime() when it was first seen stopped
    u32 m_stopStartLo;      // 0x3C
    u8 pad40;               // 0x40 remote-connected flag (1 while a remote is attached)
    u8 m_alarmPending;      // 0x41 soundOn callback alarm is scheduled
    u8 m_soundActive;       // 0x42 a tone is active
    u8 m_stopTiming;        // 0x43 timing the "stopped playing" grace period
    void updateSound();
    void clearCallback();
    s32 isPlayingSoundId(s32) const;
    int isPlayingSoundId(int) const;
    static void wpadConnectCallback(long, long);
};
class FrameController {
public:
    u8 pad0[4];
    f32 m_min;      // 0x4
    f32 m_max;      // 0x8
    f32 m_value;    // 0xC
    f32 m_speed;    // 0x10
    s32 m_state;    // 0x14
    s32 m_dir;      // 0x18
    u8 m_flag;      // 0x1C
    u8 pad1d[3];

    void calc();
};
class EventDispatchA { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual EventDispatchA *first(); };
class EventDispatchB { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void *second(); };
class HomeButtonEventHandler { public: char pad[4]; EventDispatchA *dispatch; const char *text; void onEvent(unsigned long, unsigned long, void *); };
  class TriggerLookup {
  public:
      virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
      virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
      virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
      virtual void d12();
      virtual void *findPane(const char *, s32);
  };
  class TriggerPane;
  class PaneSearch {
  public:
      virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
      virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
      virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
      virtual void d12(); virtual void d13();
      virtual TriggerPane *getPane(void *);
  };
  class TriggerPane {
  public:
      virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
      virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
      virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
      virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
      virtual void d16(); virtual void d17();
      virtual void setTrigger(s32);
  };
  struct HomeButtonPaneAccessor {
      u8 pad[0x10];
      TriggerLookup *lookup;
  };
  class HomeButton {
  public:
      /* Which view of the overlay is shown; updateTrigPane switches the
       * trigger panes on it. */
      s32 state;                            /* 0x000 */
      u8 pad4[0x1E0 - 0x4];
      HomeButtonPaneAccessor *paneAccessor; /* 0x1E0 looks panes up by name */
      u8 pad1E4[0x1F8 - 0x1E4];
      PaneSearch *paneSearch;               /* 0x1F8 the pane set to switch */

      s32 getPaneNo(const char *name);
              void startLeftEvent(const char *name);
              void updateTrigPane();
        void calc_battery(int);
    };
}
class BatteryLayoutDispatch {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12();
    virtual void *findPane(u32, s32);
};
extern "C" s32 homeButtonPaneNames[];
extern "C" s32 lbl_802F4588[];
struct BatteryRec { u8 b[0x18]; };
struct NandFileSlot { u32 id; u8 pad[0xE8]; s32 err; };
extern "C" u8 sDeviceSlotTable[];
static inline s32 findNandSlot(u32 handle, NandFileSlot **out) {
    u16 i;
    for (i = 0; i < 0x17; i++) {
        if (((NandFileSlot *)sDeviceSlotTable)[i].id == handle) {
            *out = &((NandFileSlot *)sDeviceSlotTable)[i];
            return 0;
        }
    }
    return -0x16;
}
static inline s32 findEventSlot(s32 key, s32 val) {
    s32 *entry = lbl_802F4588;
    s32 i;
    for (i = 0; i < 0x4A; entry += 2, ++i) {
        if (key == entry[0] && entry[1] == val)
            return i;
    }
    return -1;
}
extern "C" const char *lbl_8031D990[];
/* The ten trigger panes of the home button overlay, in the order
 * HomeButton::updateTrigPane walks them: "B_btn_00" and "B_bar_10", the five
 * option-button hints "B_optnBtn_00/01/10/11/20", the "B_BtnA"/"B_BtnB"
 * prompts and "cntrl_00".  HomeButton::getPaneNo answers an index past the
 * panes of lbl_8031D990 for one of these names. */
extern "C" const char *lbl_8031E218[];
#define HB_PANE_NAMES lbl_8031E218
extern "C" const char homeButtonFrameControllerVtable[];
extern "C" const char lbl_8031E83C[];
extern "C" void *List_GetNth__Q26nw4hbm2utFPCQ36nw4hbm2ut4ListUs(void *, u16);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *, ...) __attribute__((noreturn));
extern "C" const char lbl_8031E938[];
#pragma push
#pragma small_data on
extern "C" char lbl_805597D0[4];
#pragma pop
extern "C" u32 sHomeButtonGuiObjectIndex;

extern "C" void* __ct__Q36nw4hbm3lyt4PaneFPCQ46nw4hbm3lyt3res4Pane(void*, const void*);
extern "C" void* __dt__Q36nw4hbm3lyt4PaneFv(void*, unsigned int);
extern "C" const char lbl_8031F540[];
extern "C" const char lbl_8031F510[];
extern "C" const char lbl_8031F534[];
extern "C" int strcmp(const char*, const char*);
struct Vec2 { float x, y; };
struct Size { float x, y; };
struct DrawInfo { unsigned char pad[0x50]; unsigned char flag; };
class BoundingPane { public:
 virtual ~BoundingPane();
 virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
 virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
 virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
 virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
 virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
 virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
};
extern "C" Vec2 GetVtxPos__Q34nw4r3lyt4PaneCFv(BoundingPane*, unsigned int);
extern "C" void DrawLine__Q36nw4hbm3lyt6detailFRCQ36nw4hbm4math4VEC2RCQ36nw4hbm3lyt4SizeQ36nw4hbm2ut5Color(const Vec2*, const Size*, unsigned int);

extern "C" void *defaultOperatorNew(s32);
extern "C" void List_Append__Q26nw4hbm2utFPQ36nw4hbm2ut4ListPv(void *, void *);
namespace homebutton { namespace gui { class Manager; class Component { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void *first(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void second(Manager *); }; class Manager { public: s32 update(s32, f32, f32, unsigned long, unsigned long, unsigned long, void *); s32 update(int, f32, f32, unsigned long, unsigned long, unsigned long, void *); void init(); void addComponent(Component *); }; } }

class PaneFindDispatch {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void *find(s32, s32);
};
/* homebutton::gui::Component, as the pointer-update dispatchers use it; the
 * comments are the vtable slot offsets the calls go through. */
class ComponentUpdateDispatch {
public:
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5();
    virtual s32 id();                                  /* +0x20: the component's id, what the manager is notified with */
    virtual s32 active(int);                           /* +0x24: held by this pointer index */
    virtual void setActive(int, int);                  /* +0x28 */
    virtual void enter();                              /* +0x2c: the pointer moved onto it */
    virtual void leave();                              /* +0x30: the pointer moved off it */
    virtual void p11();                                /* +0x34 */
    virtual void motion(f32, f32);                     /* +0x38 */
    virtual void prepare(unsigned long, u32 *);        /* +0x3c: fills three values for the property mask it is given */
    virtual void p14();                                /* +0x40 */
    virtual void p15();                                /* +0x44 */
    virtual s32 update(s32, f32, f32, unsigned long, unsigned long, unsigned long, void *); /* +0x48: a pointer was updated; handled? */
    virtual s32 check();                               /* +0x4c */
    virtual void p18(); virtual void p19();
    virtual s32 enabled(); virtual s32 hit(f32, f32);
};
/* The interface a GUI component reports back on: the manager that owns it. */
class ComponentUpdateManager {
public:
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4();
    virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9();
    virtual void notify(s32, s32, void *);             /* +0x30: (component id, 1 enter / 2 leave / 3 motion, user data) */
};
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern "C" int resourceManagerInit();
extern "C" s32 releaseResourceSlot(void *);
s32 vfFread(void);
void setArenaCursor(void) __attribute__((noreturn));
extern "C" void fn_80128668(void);
inline void homebutton::gui::PaneManager::operator delete(void *p) {
    ((void (*)(void *))fn_80128668)(p);
}
extern "C" void __dt__Q46nw4hbm2ut6detail12LinkListImplFv(void*, s32);
extern "C" void deleteObjectIfDeleting7(void*, s32);
extern "C" u32 fn_80060CC0(void*, u32, u32);
extern "C" void remoteSpkSpeakerCommandCallback(s32, s32);
extern "C" void fn_800D16C4();

extern u32 lbl_8055DDB0;
extern "C" const char lbl_8031E9C0[];
DECL_SECTION(".sdata") extern u8 wpadChannelInfoReceived[];
extern "C" s32 isChannelSoundActive(void *arg0, s32 arg1);
extern "C" void markWpadInfoReceived(s32 arg0, s32 arg1);
extern "C" s32 WPADiRequestStatusAsync(s32, s32, void *);
extern u32 gSharedStorageWord;
extern "C" void RemoteSpk_handleAction(s32, s32);

#include <revolution/MEM/mem_allocator.h>
#include <revolution/MEM/mem_expHeap.h>
#include <revolution/MEM/mem_frameHeap.h>
#include "revolution/OS/OSError.h"
extern "C" s32 isRemoteSpkChannelEnabled(void *arg0, s32 arg1);

  extern "C" void findFirstFileByPath(void *arg0, s32 arg1, s32 arg2);
  typedef __va_list_struct VaList1;


extern "C" MEMAllocator gHomeButtonAllocator;
extern "C" MEMAllocator* gHomeButtonAllocatorPtr;
extern "C" void* gHomeButton;
extern "C" void* sHbmTextAllocator;
extern "C" const char lbl_8031F4A4[];
extern "C" const char lbl_8031F480[];
extern "C" u32 sMultiArcResourceAccessorVTable[];
extern "C" void Clear__Q46nw4hbm2ut6detail12LinkListImplFv(void*);
extern "C" void Update__Q36nw4hbm3snd18SoundArchivePlayerFv(void*);
extern "C" void updateSound__Q210homebutton10ControllerFv(void*);
extern "C" void* constructHomeButton(void*, void* = 0);
extern "C" void *deleteHomeButtonController(void*, s32);
extern "C" void fn_800C6CE8(void*);
extern "C" void fn_800C7998(void*);
extern "C" void init__Q210homebutton10HomeButtonFv(void*);
extern "C" s32 VFiPFPATH_SplitDriveAndName(s32, s32, s32, s32);
extern "C" u16 VFiPFSTR_StrNumChar(s32, s32);
extern "C" s32 VFiPFSTR_StrNCmp(s32, const void*, s32, s32, s32);
extern "C" void VFiPFSTR_ToUpperNStr(s32, u16, u8*);
extern "C" s32 getDefaultVolume(void);
extern "C" void *getVolumeByLetter(s8);
extern "C" s32 sColonChar;

extern "C" void initResourceManager(void);


extern "C" s32 getDeviceValue(void *);
extern "C" s32 VFipdm_device_read(void *, s32, u32, s32, s32, s32);
extern "C" s32 sendDeviceRequest(void *, s32 = 0);
extern "C" s32 processDeviceRequest(void *, s32);
extern "C" s32 acquireResourceSlot(void *, s32 *);
#pragma dont_inline on
extern "C" s32 vfLoadResource(void *loader, s32 *outRecord);


extern "C" s32 releaseResourceSlotThunk(s32 handle);

extern "C" s32 vfAcquireDeviceRequest(void *loader, s32 param, s32 *outHandle);


#pragma dont_inline on
extern "C" s32 releaseCacheHandle(s32 handle);

#pragma dont_inline reset

#pragma dont_inline reset

#pragma opt_common_subs off
extern "C" s32 vfComputeFatGeometry(void *arg0);

#pragma opt_common_subs reset
extern "C" s32 vfComputeFatGeometry(void *);
extern "C" s32 isValidBootSector(void *);
#pragma use_lmw_stmw off
extern "C" s32 vfParseBootSector(register void *arg0, void *arg1);

/* ---------------------------------------------------------------------
 * The FSInfo sector of a FAT32 volume - the sector right after the boot
 * sector - keeps how much of its heap is still free.  Like the rest of the FAT
 * structures it is little-endian, so every word is byte-swapped before use:
 *
 *   0x000  0x41615252  "RRaA"  leading signature
 *   0x1E4  0x61417272  "rrAa"  structure signature
 *   0x1E8  free cluster count, 0xFFFFFFFF when unknown
 *   0x1EC  next free cluster,   0xFFFFFFFF when unknown
 *   0x1FE  0x55AA              trailing signature
 *
 * writeFSInfoSector stamps that sector out when a volume is formatted.
 * ------------------------------------------------------------------- */
#define VF_FSINFO_SIG1    0x41615252 /* "RRaA" at 0x000 */
#define VF_FSINFO_SIG2    0x61417272 /* "rrAa" at 0x1E4 */
#define VF_FSINFO_TRAILER 0xAA550000 /* the 0x55AA at 0x1FE, swapped with the rest */

/* One little-endian word of a FAT sector, in the console's own byte order. */
#define VF_SWAP32(w) \
    (((w) >> 24) | (((w) >> 8) & 0xFF00) | (((w) << 8) & 0xFF0000) | ((w) << 24))

/* The volume field the FSInfo counts are checked against (VFiPFVolume is
 * described further down this file); as elsewhere here, by offset. */
#define VF_VOL_CLUSTER_COUNT(v) (*(u32 *)((u8 *)(v) + 0x34)) /* clusters the volume holds */
#define VF_FAT_FIRST_CLUSTER    2                            /* first cluster a file may hold */

extern "C" s32 VFiPFFSInfo_ReadFreeClusters(void *volume, void *fsInfo, u32 *outFreeClusters, u32 *outNextFree);


extern "C" s32 installDeviceCallbacks(void *, void **, void **);
extern "C" s32 prepareDevice(void *);
extern "C" void mediaPresentCallback(u32);
extern "C" void mediaGoneCallback(u32);

extern "C" int vfMemset(const char *, int, int);

static inline s32 fn_800ACDF8LookupPage(void *arg0, s32 arg1, void **arg2, s32 *arg3) {
    typedef s32 (*LookupCall)(void *, s32, void **, s32 *);
    typedef s32 (*LookupSymbol)(s32, void **, s32 *, s32, s32 *);
    return ((LookupCall)(LookupSymbol)vfClaimCachePage)(arg0, arg1, arg2, arg3);
}

static inline s32 fn_800ACDF8ClearPage(void *arg0, s32 arg1) {
    typedef s32 (*ClearCall)(void *, s32);
    typedef s32 (*ClearSymbol)(const char *, int, int);
    return ((ClearCall)(ClearSymbol)vfMemset)(arg0, arg1);
}
extern "C" u8 resourceManagerState[];
extern "C" u8 resourceLoadBuffer[];
extern "C" int resourceManagerInit(void);


extern "C" s32 acquireResourceSlot(void *loader, s32 *outRecord);


extern "C" s32 pfkDeleteSemaphore(s32);
extern "C" s32 releaseResourceSlot(void *arg0);


#pragma dont_inline on
extern "C" s32 bindRequestToDevice(void *device, s32 request);

#pragma dont_inline reset

#pragma dont_inline on
extern "C" s32 copyDriverInfoRecord(s32 device, void *info);

#pragma dont_inline reset

#pragma dont_inline on
extern "C" s32 stepOperation(void *operation);

#pragma dont_inline reset

extern "C" s32 advanceDeviceOperation(void *arg0);


extern "C" void recordRequestResult(void *, s32);

/* --- the async device-operation layer -------------------------------------------
 * Each of these objects drives the one below it (the +0x04 target, whose first word
 * is a vtable of the operations) and works for the request last bound to it by
 * bindRequestToDevice.  Every operation answers the same way: 0 while there is nothing to
 * report, VF_OP_ERROR once the operation is over and has left its error in that
 * request (getDeviceValue reads the error back), and VF_OP_NO_SEMAPHORE when the object
 * has no semaphore to run under at all. */
#define VF_DEV_TARGET(o)    (*(void **)((u8 *)(o) + 0x04)) /* the device being driven */
#define VF_DEV_SEMAPHORE(o) (*(s32 *)((u8 *)(o) + 0x14))   /* operations run under this */
#define VF_DEV_REQUEST(o)   (*(void **)((u8 *)(o) + 0x2C)) /* request being served */
#define VF_OP_NO_SEMAPHORE  0x14 /* the object has no semaphore to lock */
#define VF_OP_ERROR         0x15 /* the operation failed; the request holds the error */
/* pfkGetSemaphore/pfkReleaseSemaphore are OSWaitSemaphore/OSSignalSemaphore with a check that the
 * handle was set up, and answer -2 when it was not. */
#define VFSemaphoreWait(h)   pfkGetSemaphore(h)
#define VFSemaphoreSignal(h) pfkReleaseSemaphore(h)

#pragma dont_inline on

#pragma dont_inline reset

extern "C" s32 VFipdm_disk_transferSectors(void *device, s32 arg1, s32 sector, s32 offset, s32 count, s32 *ioCount);


extern "C" s32 stepDeviceRequest(void *arg0, s32 arg1);


extern "C" void sdNotifyRegisteredDevice(void *, s32);
extern "C" void clearEntryBusyAndNotify(void *object);


#pragma dont_inline on
extern "C" void markEntryBusyAndNotify(s32 object);


extern "C" s32 fn_800A68F0(void *arg0, u32 arg1, s32 *arg2);


extern "C" s32 isValidBootSector(void *arg0);


extern "C" s32 VFipdm_disk_transferSectors(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 *arg5);
extern "C" s32 fn_800A68F0(void *arg0, u32 arg1, s32 *arg2);
extern "C" s32 fn_800A6B74(void *arg0);


#pragma push
#pragma opt_propagation off
extern "C" s32 acquireDeviceRequestSlot(void *device, s32 param, s32 *outHandle);

#pragma pop

extern "C" s32 freeResourceSlot(s32 *handle);


#pragma dont_inline reset

extern "C" s32 isRecordFlag2Set(u32 *record);


extern "C" void recordRequestResult(void *request, s32 result);


extern "C" s32 copyDriverInfoRecord(s32, void *);
extern "C" s32 getDeviceValue(void *device);


extern "C" s32 getDeviceInfo(s32 device, void *info);


extern "C" s32 bindRequestToDevice(void *, s32);
extern "C" s32 stepOperation(void *);
extern "C" s32 prepareDevice(void *device);


extern "C" s32 advanceDeviceOperation(void *);
extern "C" s32 stepDeviceRequest(void *, s32);
extern "C" s32 fn_800A6B74(void *);
extern "C" s32 openDeviceForMount(void *device);


extern "C" s32 sendDeviceRequest(void *object, s32 param);


#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline on
extern "C" s32 VFipdm_device_read(void *arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4, s32 arg5);

extern "C" s32 writeSectorsToDevice(void *arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4, s32 arg5);


#pragma pop

#pragma dont_inline on
extern "C" s32 processDeviceRequest(void *arg0, s32 arg1);


extern "C" s32 closeDeviceOperation(void *operation);


extern "C" s32 installDeviceCallbacks(void *object, void **callbacks, void **unused);


extern "C" s32 clearDeviceCallbacks(void *object);


#pragma push
#pragma optimization_level 3
extern "C" void sdNotifyRegisteredDevice(void *arg0, s32 arg1);

#pragma pop
extern "C" s32 fn_800A7774(void *a, void *out, void *base, void *data, u16 count, void *sizearg, s32 flag);


extern "C" s32 VFiPFCACHE_SearchForPage(s32 arg0, s32 arg1, s32 arg2);


extern "C" s32 flushDirtyBlock(void *volume, void *block);


/* ---------------------------------------------------------------------
 * One page of a volume's sector cache.  A volume keeps two LRU lists of them,
 * one for the FAT and one for the file data; VFiPFCACHEPage, described with
 * the volume further down, is the same page.  A page covers the run of
 * `sectors` sectors that starts at `first`: `buffer` is that run's first byte
 * and `data` the byte of it the caller is working on, so a page taken for one
 * sector of its run is moved along the run without another read.  Dropping a
 * page clears its run (first = 0xFFFFFFFF).
 * ------------------------------------------------------------------- */
#define VF_PAGE_FLAGS(p)        (*(u16 *)((u8 *)(p)))          /* 0x00 VF_PAGE_* */
#define VF_PAGE_BUFFER(p)       (*(u8 **)((u8 *)(p) + 0x04))   /* 0x04 first byte of the run */
#define VF_PAGE_DATA(p)         (*(u8 **)((u8 *)(p) + 0x08))   /* 0x08 the byte the caller is on */
#define VF_PAGE_CHANGED_FROM(p) (*(u32 *)((u8 *)(p) + 0x0C))   /* 0x0C first byte written to */
#define VF_PAGE_CHANGED_TO(p)   (*(u32 *)((u8 *)(p) + 0x10))   /* 0x10 last byte written to */
#define VF_PAGE_SECTORS(p)      (*(u32 *)((u8 *)(p) + 0x14))   /* 0x14 sectors in the run */
#define VF_PAGE_FIRST(p)        (*(u32 *)((u8 *)(p) + 0x18))   /* 0x18 first sector of the run */
#define VF_PAGE_NEXT(p)         (*(void **)((u8 *)(p) + 0x20)) /* 0x20 next page of the list */
#define VF_PAGE_PREV(p)         (*(void **)((u8 *)(p) + 0x24)) /* 0x24 page used before it */
#define VF_PAGE_IN_USE          1U /* the page holds a run of sectors */
#define VF_PAGE_CHANGED         2U /* and was written to */
#define VF_PAGE_FAT             4U /* and belongs to the FAT list */
/* 0x02 of a FAT page: 1 while its bytes are changed, so the entry readers write
 * the sector back to every FAT copy of the volume before moving the page on. */
#define VF_PAGE_WRITE_BACK(p)   (*(s16 *)((u8 *)(p) + 0x02))
#define VF_PAGE_OWNER(p)          (*(u32 *)((u8 *)(p) + 0x1C))
#define VF_VOL_PAGE_OWNER(v)      (*(void **)((u8 *)(v) + 0x1644))
#define VF_VOL_CACHE_FLAGS(v)     (*(u32 *)((u8 *)(v) + 0x1624))
#define VF_CACHE_ACTIVE           2U
#define VF_ERR_SHORT_TRANSFER     0x11

/* Volume fields the page cache reads (VFiPFVolume is described further down;
 * VF_VOL_FAT_TYPE, VF_VOL_SECTOR_SHIFT, VF_FAT_TYPE_32 and VF_SECTOR_IS_END
 * are named again below, with the same text). */
#define VF_VOL_TOTAL_SECTORS(v) (*(u32 *)((u8 *)(v) + 0x08))  /* sectors on the volume */
#define VF_VOL_FSINFO_SECTOR(v) (*(u16 *)((v) + 0x14))        /* FAT32's FSInfo sector */
#define VF_VOL_FAT_TYPE(v)      (*(s32 *)((v) + 0x1C))        /* which FAT it was mounted with */
#define VF_VOL_SECTOR_SHIFT(v)  (*(u8 *)((u8 *)(v) + 0x20))   /* log2 of the bytes in a sector */
#define VF_VOL_DATA_START(v)    (*(u32 *)((u8 *)(v) + 0x30))  /* first sector of the cluster heap */
#define VF_VOL_OPEN_FILES(v)    (*(s32 *)((u8 *)(v) + 0x161C)) /* files open on the volume */
#define VF_FAT_TYPE_32          2                             /* VF_VOL_FAT_TYPE: FAT32 */
#define VF_SECTOR_IS_END(s)     ((u32)((s) + 0x10000) == 0xFFFFU) /* no sector at all */
#define VF_ERR_NO_FREE_PAGE     0x1E /* the page cache has no page left to hand out */

/* How big a cluster is on the volume (from its boot sector): a cluster holds
 * VF_VOL_SECTORS_PER_CLUSTER sectors and VF_VOL_CLUSTER_SHIFT is log2 of it, so
 * a sector of the cluster heap is that many shifts away from a cluster number -
 * which starts at VF_FAT_FIRST_CLUSTER once the heap's first sector is subtraced. */
#define VF_VOL_SECTORS_PER_CLUSTER(v) (*(u8 *)((u8 *)(v) + 0x06))  /* 0x0006 sectors in a cluster */
#define VF_VOL_CLUSTER_SHIFT(v)       (*(u8 *)((u8 *)(v) + 0x21))  /* 0x0021 log2 of it */

#pragma push
#pragma use_lmw_stmw off
extern "C" s32 VFiPFCACHE_AcquirePage(void *volume, void **list, u32 sector, void **outPage, s32 *outCached);


extern "C" s32 VFiPFCACHE_DoReadPage(void *volume, s32 listAddr, s32 sector, s32 outPageAddr, s32 claim);


/* The file a page was read for, and the file the volume is reading for now:
 * before a page goes to another file its old owner's changes are written back.
 * VF_VOL_PAGE_OWNER, VF_VOL_CACHE_FLAGS, VF_CACHE_ACTIVE and
 * VF_ERR_SHORT_TRANSFER are named again further down, with the same text. */
#define VF_PAGE_OWNER(p)          (*(u32 *)((u8 *)(p) + 0x1C))     /* 0x1C file the page is claimed for */
#define VF_VOL_PAGE_OWNER(v)      (*(void **)((u8 *)(v) + 0x1644)) /* pages read now belong to this file */
#define VF_VOL_CACHE_FLAGS(v)     (*(u32 *)((u8 *)(v) + 0x1624))   /* state of the page cache */
#define VF_CACHE_ACTIVE           2U                               /* the page cache has been set up */
#define VF_ERR_SHORT_TRANSFER     0x11                             /* a read stopped short of its run */

extern "C" s32 VFiPFCACHE_DoReadPageWithWriteBack(void *volume, s32 listAddr, s32 sector, s32 outPageAddr, s32 claim);


extern "C" s32 volReadSectors(void *, s32, s32, s32, s32);
#pragma opt_propagation off
extern "C" s32 VFiPFCACHE_DoReadNumSector(void *object, s32 list, s32 dest, u32 start, s32 amount, s32 output);


#pragma pop
extern "C" s32 flushDirtyBlock(void *, void *);
extern "C" s32 touchCachePage(void *manager, void *listHeadPtr, s32 nodePtr, s32 setTimestamp);


extern "C" s32 VFiPFCACHE_WriteSector(void *volume, void *cache, s32 buffer, u32 sector);


extern "C" s32 volWriteSectors(void *, s32, s32, s32, s32);
extern "C" s32 fn_800A8730(void *arg0, u32 *arg1, void *arg2, u32 arg3, s32 arg4, s32 *arg5);


extern "C" s32 vfFlushCachePageList(void *arg0, void *arg1);


#pragma dont_inline reset

extern "C" s32 fn_800A7774(void *, void *, void *, void *, u16, void *, s32);

extern "C" s32 VFiPFCACHE_AcquirePage(void *arg0, void **arg1, u32 arg2, void **arg3, s32 *arg4);
#pragma scheduling on
extern "C" s32 vfGetFatPage(void *volume, s32 sector, void **outPage, s32 *cached);

extern "C" s32 VFiPFCACHE_AcquirePage(void *, void **, u32, void **, s32 *);
extern "C" s32 vfClaimCachePage(s32 volume, void **sector, s32 *outPage, s32 cached, s32 *unused);


#pragma dont_inline on
extern "C" s32 VFiPFCACHE_ReadFatListPage(void *volume, u32 sector, void **pageOut);

#pragma dont_inline reset

extern "C" s32 VFiPFCACHE_DoReadPage(void *, s32, s32, s32, s32);
extern "C" s32 VFiPFCACHE_DoReadNumSector(void *, s32, s32, u32, s32, s32);

extern "C" s32 VFiPFCACHE_DoReadPageWithWriteBack(void *, s32, s32, s32, s32);

extern "C" s32 touchCachePage(void *, void *, s32, s32);

extern "C" s32 VFiPFCACHE_WriteSector(void *, void *, s32, u32);
extern "C" s32 VFiPFCACHE_SearchForPage(s32, s32, s32);
extern "C" s32 vfFlushCachePageList(void *, void *);

extern "C" s32 fn_800A8730(void *, u32 *, void *, u32, s32, s32 *);

struct CachePage {
    s32 next;
    s32 prev;
    u32 pad[5];
};

/* The file handle and the stream it reads through, the two objects that hold
 * where a file is being read from (they are described with the file code
 * further down this file, where these names are given again with the same
 * text). */
#define VF_HANDLE_STREAM(f)   (*(u8 **)((u8 *)(f) + 8))     /* 0x08 the stream it is on */
#define VF_HANDLE_POS(f)      (*(u32 *)((u8 *)(f) + 0x1C))  /* 0x1C byte position in the file */
#define VF_HANDLE_SECTOR(f)   (*(u32 *)((u8 *)(f) + 0x24))  /* 0x24 which sector of the file that is */
#define VF_STREAM_VOLUME(s)   (*(u8 **)((u8 *)(s) + 0x268)) /* 0x268 the volume the file is on */
#define VF_VOL_SECTOR_SIZE(v) (*(u16 *)((u8 *)(v)))         /* 0x0000 bytes in one sector */

/* Where the read position was last, kept on the stream just in front of its
 * cluster-chain cache (the VF_CHAIN_* fields further down are these same two
 * words at +0x14 and +0x18): which cluster of the file the position is at, and
 * the number that cluster has on the volume.  Following the chain starts from
 * them instead of from the file's first cluster (followFileClusterChain).  They are
 * reached through the handle; the stream pointer is re-read for every write,
 * which is what the original does. */
#define VF_HANDLE_STREAM_OF(f)          (*(void **)((u8 *)(f) + 8))   /* the stream, plain */
#define VF_STREAM_LAST_CLUSTER_INDEX(f) (*(u32 *)((u8 *)VF_HANDLE_STREAM_OF(f) + 0x18)) /* which cluster of the file */
#define VF_STREAM_LAST_CLUSTER(f)       (*(s32 *)((u8 *)VF_HANDLE_STREAM_OF(f) + 0x1C)) /* its number on the volume */

extern "C" s32 VFiPFFAT_TraceClustersChain(void *, s32, s32 *);
extern "C" s32 vfFatGetEndOfChainMarker(void *);
extern "C" s32 VFiPFFAT_SeekCluster(void *, u32, s32, s32 *, u32 *, s32);
#pragma push
#pragma use_lmw_stmw off
extern "C" s32 VFiPFFAT_GetChainTailBytes(void *handle, void *out);

#pragma pop

#pragma push
#pragma opt_common_subs off
extern "C" s32 getEntryInfo(void *arg0);


extern "C" void vfPathSplitDriveAndNameAllowWildcards(s32, s32, s32, s32);
extern "C" void resolvePathToFatEntry(s32, s32, s32, s32);
extern "C" void getNamesFromPathToken(char *, u16 *, void *);
extern "C" s32 getEntryInfoFromPath(void *volumeContext, s32 pathId, s32 outputIndexByte, void *outputInfo);


#pragma pop
extern "C" void VFiPFDIR_FinalizeAllDirs(u8 *volumeState);


#pragma use_lmw_stmw off
#pragma dont_inline on
extern "C" s32 openFileByPath(void *arg0, s32 arg1, s32 arg2);

#pragma dont_inline reset
#pragma use_lmw_stmw on

#pragma dont_inline on
#pragma push
#pragma opt_common_subs off
extern "C" void *openFileByInfo(void *fileArg);

#pragma pop
#pragma dont_inline reset
extern "C" s32 VFiPFFAT_FormatShortNameField(void *, void *, s32);
#define RET_fn_800B3BEC s32
extern "C" RET_fn_800B3BEC getFatShortName(u8 *, u8 *, u8);
extern "C" s32 vfPathCmpNameUni(s32, s32);
extern "C" s32 VFiPFPATH_cmpName(void *, s32, s32);
#pragma push
#pragma use_lmw_stmw off
extern "C" s32 VFiPFDIR_CheckEntry(u8 *candidate, u8 *fatEntry, s32 searchKey, s32 attrMask, u32 requiredAttr, s32 excludedAttr, s32 *rejectCount, s32 arg_sp0);

#pragma pop
extern "C" s32 VFiPFENT_InitIterator(void *, void *, s32, s32);
extern "C" s32 VFiPFENT_searchEmptyTailSFN(void *, u32, void *, s32 *);
#pragma push
#pragma use_lmw_stmw off
extern "C" s32 VFiPFENT_findEmptyTailSFN(void *handle, void *name, u32 *tail);

#pragma pop

extern "C" s32 VFiPFFAT_FormatShortNameField(void *buf, void *short_name, s32 flags);
extern "C" RET_fn_800B3BEC getFatShortName(u8 *buf, u8 *src, u8 flags);

#pragma push
#pragma scheduling on

#pragma push
#pragma scheduling on
extern "C" void VFiPFENT_loadEntryNumericFieldsFromBuf(u8 *p_ent, u8 *p_buf);

#pragma pop
extern "C" s32 VFiPFENT_LoadLFNEntryFieldsFromBuf(void *arg0, void *arg1);

#pragma pop
extern "C" void byteSwapPairs(void *, s32);

extern "C" s32 VFiPFENT_ITER_Initialize(void *, s32);
extern "C" s32 VFiPFENT_ITER_IsAtLogicalEnd(void *);
extern "C" s32 VFiPFENT_ITER_Advance(void *, s32);
extern "C" s32 fn_800A9DC0(void *, void *, s32, s32, s32, s32 *);
extern "C" s32 VFiPFFSTR_ParsePathNumber(s32, s32 *);
#pragma push
#pragma use_lmw_stmw off
#pragma opt_common_subs off
extern "C" s32 findVFiPDirectoryEntry(void *dir, void *entryInfo, s32 entryName, s32 readArg0, s32 readArg1, s32 readArg2, s32 *outValue, s32 *outIndex);

#pragma pop

extern "C" s32 fatSectorToPhysicalAddress(s32, s32, s32, s32);
extern "C" s32 isReservedName(s32);

/* ---------------------------------------------------------------------
 * VFiPFENT: the directory entries of a FAT volume.
 *
 * The entry iterator is a 0x70-byte block the entry code builds on its own
 * stack: the directory it walks is copied into it at 0x08 (the directory keeps
 * the volume it is read through at 0x34, so that lands at 0x3C and is what the
 * entries are read from), the entry last read is at 0x4C and 0x40..0x4B say
 * where it came from.  VFiPFENT_ITER_Initialize puts the iterator on an entry,
 * VFiPFENT_ITER_Advance moves it on and fn_800A9DC0 turns the entry it points
 * at into a file entry object (0x240 bytes, VFiPFEntryCopy240 copies one).
 * ------------------------------------------------------------------- */
#define VF_ITER_POSITION(i)    (*(s32 *)((u8 *)(i)))         /* 0x00 byte position in the directory */
#define VF_ITER_INDEX(i)       (*(s32 *)((u8 *)(i) + 0x40))  /* 0x40 entry number */
#define VF_ITER_SECTOR(i)      (*(u32 *)((u8 *)(i) + 0x44))  /* 0x44 sector the entry was read from */
#define VF_ITER_SECTOR_OFF(i)  (*(u16 *)((u8 *)(i) + 0x48))  /* 0x48 offset of the entry in that sector */
#define VF_ITER_FIRST_BYTE(i)  (*(u8 *)((u8 *)(i) + 0x4C))   /* 0x4C first byte of the entry */

/* The volume a directory is read through; its first field is the sector size. */
#define VF_DIR_VOLUME(d)       (*(void **)((u8 *)(d) + 0x34))

/* First byte of a directory entry: 0 was never used, 0xE5 was deleted. */
#define VF_ENT_FREE            0x00
#define VF_ENT_DELETED         0xE5

/* The end of a directory: a sector of 0xFFFF0000 says there is no cluster
 * after the last one read.  Spelled as the game does, which keeps the
 * constant out of a register (addi/cmplwi). */
#define VF_SECTOR_IS_END(s)    ((u32)((s) + 0x10000) == 0xFFFFU)

/* Where an entry sits, in the file entry object fn_800A9DC0 fills. */
#define VF_ENTRY_VOLUME(e)     (*(void **)((u8 *)(e) + 0x22C)) /* 0x22C volume it was read from */
#define VF_ENTRY_SECTOR(e)     (*(u32 *)((u8 *)(e) + 0x238))   /* 0x238 sector of the entry */
#define VF_ENTRY_SECTOR_OFF(e) (*(u16 *)((u8 *)(e) + 0x23C))   /* 0x23C its offset in that sector */

/* Name-encoding flags of the VF instance at 0x60; bit 1 means names are held
 * in Unicode, and the path code switches its conversions on it. */
#define VF_NAME_FLAGS          ((u32)vfManagerBlock[0x60 / 4])
#define VF_NAME_UNICODE        2U

/* What looking for room to create an entry can give up with: the name is one
 * the volume will not create (isReservedName), the directory holds no run of free
 * entries long enough, or an entry of that name is already there. */
#define VF_ERR_NAME_NOT_ALLOWED 1
#define VF_ERR_NO_FREE_ENTRIES  5
#define VF_ERR_NAME_EXISTS      8

#pragma push
#pragma use_lmw_stmw off
extern "C" s32 VFiPFENT_findFreeEntries(void *outEntry, u32 neededEntries, void *dir, void *freeSectors, s32 name, s32 *outPosition);

#pragma pop

extern "C" const char lbl_8031B168[];
#define VF_DEFAULT_VOLUME_NAME lbl_8031B168 /* "NO NAME    ": default name given a fresh volume */
/* The FAT type names and the root directory's first sector are given again with
 * the same text further down this file. */
#ifndef VF_FAT_TYPE_12
#define VF_FAT_TYPE_12             0 /* VF_VOL_FAT_TYPE: 12-bit entries */
#define VF_FAT_TYPE_16             1 /* VF_VOL_FAT_TYPE: 16-bit entries */
#endif
/* First sector of the root-directory region (volume + 0x2C): past the last FAT
 * copy on FAT12/16; the boot-sector parse replaces it with the FAT32 root
 * cluster's first sector (vfComputeFatGeometry / the mount-time boot parser). */
#define VF_VOL_ROOT_DIR_FIRST_SECTOR(v) (*(u32 *)((u8 *)(v) + 0x2C))

extern "C" s32 VFiPFCACHE_WriteData(s32, void *, s32, u16, u32, u32 *, u32);

extern "C" s32 VFiPFENT_findEmptyTailSFN(void *, void *, u32 *);
extern "C" s32 VFiPFPATH_parseShortNameNumeric(char *, u32);

/* A sector transfer that came back with fewer bytes than was asked for; the
 * entry code answers with it when a directory sector did not go to disk whole. */
#define VF_ERR_SHORT_TRANSFER 0x11

extern "C" s32 VFiPFENT_ITER_seek(void *iter, s32 grow);


__declspec(section ".sdata") extern const char sPathParentDir[], sPathDot[];
#pragma push
#pragma use_lmw_stmw off

extern "C" s32 resolvePathToEntry(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);


extern "C" s32 VFiPFENT_ITER_seek(void *, s32);
extern s32 readVolumeData(void *, void *, u32, u32, u32 *, u32);
extern "C" s32 readVolumeData(void *, u8 *, u32, u32, u32, u32 *, s32);
#pragma push
#pragma processor 750
extern "C" s32 VFiPFENT_ITER_Initialize(void *arg0, s32 arg1);

#pragma pop
extern "C" s32 VFiPFENT_ITER_IsAtLogicalEnd(void *arg0);


extern "C" s32 VFiPFENT_ITER_Advance(void *arg0, s32 arg1);


s32 vfFindClusterByFatValue(void *, u32, u32 *);
s32 readVolumeData(void *, void *, u16, s32, u32 *, s32);
#pragma push
#pragma opt_propagation off

#pragma pop
extern "C" void VFiPFPATH_getLongNameformShortName(void *, void *, s32);
extern "C" s32 readVolumeData(void *, u8 *, u32, u32, u32, u32 *, s32);
/* Step a directory-entry iterator to the next entry and read it into its buffer. */
static inline s32 VFiPFENT_ITER_ReadEntry(u8 *iter) {
    s32 code;
    s32 result;
    u32 sp8;
    if (*(u32 *)(iter + 0x44) + 0x10000 == 0xFFFF) {
        code = 0x10;
    } else {
        result = readVolumeData(*(void **)(iter + 4), iter + 0x4C, *(u32 *)(iter + 0x44),
                             *(u16 *)(iter + 0x48), 0x20, &sp8, 0);
        if (sp8 != 0x20) code = 0x11;
        else code = result;
    }
    return code & (s32)(-(u32)code | (u32)code) >> 31;
}
static inline s32 VFiPFENT_ITER_MoveNextAndRead(u8 *iter) {
    u32 old = *(u32 *)iter;
    s32 result;
    s32 code;
    u32 sp8;
    *(u32 *)iter = old + 1;
    result = VFiPFENT_ITER_seek((void *)iter, 0);
    if (result != 0) {
        *(u32 *)iter = old;
        VFiPFENT_ITER_seek((void *)iter, 0);
    } else {
        if (*(u32 *)(iter + 0x44) + 0x10000 == 0xFFFF) {
            code = 0x10;
        } else {
            result = readVolumeData(*(void **)(iter + 4), iter + 0x4C, *(u32 *)(iter + 0x44),
                                 *(u16 *)(iter + 0x48), 0x20, &sp8, 0);
            if (sp8 != 0x20) code = 0x11;
            else code = result;
        }
        result = code & (s32)(-(u32)code | (u32)code) >> 31;
    }
    return result;
}
static inline s32 VFiPFENT_ITER_MoveNextAndReadOld(u8 *iter, u32 old) {
    s32 result;
    s32 code;
    u32 sp8;
    result = VFiPFENT_ITER_seek((void *)iter, 0);
    if (result != 0) {
        *(u32 *)iter = old;
        VFiPFENT_ITER_seek((void *)iter, 0);
    } else {
        if (*(u32 *)(iter + 0x44) + 0x10000 == 0xFFFF) {
            code = 0x10;
        } else {
            result = readVolumeData(*(void **)(iter + 4), iter + 0x4C, *(u32 *)(iter + 0x44),
                                 *(u16 *)(iter + 0x48), 0x20, &sp8, 0);
            if (sp8 != 0x20) code = 0x11;
            else code = result;
        }
        result = code & (s32)(-(u32)code | (u32)code) >> 31;
    }
    return result;
}
static inline s32 VFiPFENT_ITER_MaskNonZero(s32 value) {
    return value & ((s32)(-(u32)value | (u32)value) >> 31);
}
#pragma push
#pragma use_lmw_stmw off
extern "C" s32 fn_800AC708(register void *arg0, register u8 *arg1, register u32 arg2, register s32 *arg3);

#pragma pop
extern "C" s32 resolvePathToEntry(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern "C" void getCalendarDateTime(void *arg0, void *arg1);
extern "C" s32 resolvePathToEntry(s32, s32, s32, s32, s32, s32);

typedef s32 (*PathResolveCall)(s32, s32, s32, s32, s32, s32);
extern "C" void resolvePathToFatEntry(s32 parserOut, s32 stateOut, s32 volume, s32 path);


extern "C" s32 readFatClusterSector(void *volume, void *page, u32 cluster);


/* ---------------------------------------------------------------------
 * The FAT of a volume: one entry per cluster, holding the next cluster of
 * the file's chain, or 0 when the cluster is free.  Entries 0 and 1 are
 * reserved, so a volume's clusters run from 2 to its cluster count + 1.
 * The FAT is read a page at a time: VFiPFCACHE_ClaimPage takes a page from
    * the volume's cache, readFatClusterSector reads into it the FAT
 * sector that holds a cluster, and VFiPFCACHE_FreeFATPage gives the page
 * back.  While a page is held the entry readers move it from sector to
 * sector themselves, so a walk over consecutive clusters reads every
 * sector once.
 * ------------------------------------------------------------------- */
#define VFiPFCACHE_ClaimPage       vfClaimCachePage   /* a page of the volume's cache; -1: claimed for nobody */
#define VFiPFCACHE_ReadPage        VFiPFCACHE_ReadPageBytes   /* bytes of a volume's cached sector into memory */
#define VFiPFCACHE_WritePage       VFiPFFAT_WriteSectorToCache   /* memory into bytes of a volume's cached sector */

#define VFiPFFAT_GetEntry12        readFat12EntryViaCache   /* FAT12: the 12-bit entry of a cluster */
#define VFiPFFAT_GetEntry16        readFatClusterEntryPage   /* FAT16: the 16-bit entry of a cluster */
#define VFiPFFAT_GetEntry32        VFiPFFAT_GetEntry32Page   /* FAT32: the 28-bit entry of a cluster */
#define VFiPFFAT_SetEntry12        VFiPFFAT_SetEntry12Page   /* FAT12: write a 12-bit entry through a page */
#define VFiPFFAT_SetEntry16        setFatEntry16   /* FAT16: write a 16-bit entry through a page */
#define VFiPFFAT_SetEntry32        VFiPFFAT_SetEntry32Page   /* FAT32: write a 28-bit entry through a page */
/* The entry of a position of a file's cluster chain, followed from the start of
 * the cached page that holds it; *found says whether the chain reaches it. */
#define VFiPFFAT_GetChainEntryPage VFiPFFAT_GetClusterAtOffset
/* The same entry of a position of a chain with no page held for it: the walk
 * reads every FAT sector through the volume's own sector I/O. */
#define VFiPFFAT_GetChainEntry     VFiPFFAT_GetChainEntryNoPage
/* Writing an entry with no page held: the FAT sector is read, the entry
 * changed in it and the sector written back to every FAT copy of the volume
 * (the volume's VFiPFVolume fields, further down, say how many there are). */
#define VFiPFFAT_SetEntry12NoPage  VFiPF_setFatEntry12  /* FAT12: write a 12-bit entry to the FAT */
#define VFiPFFAT_SetEntry16NoPage  fn_800AFF28  /* FAT16: write a 16-bit entry to the FAT */
#define VFiPFFAT_SetEntry32NoPage  setFatEntry32NoPage  /* FAT32: write a 28-bit entry to the FAT */

/* Volume fields the FAT code reads (VFiPFVolume is described further down). */
#define VF_VOL_CLUSTER_COUNT(v)    (*(u32 *)((u8 *)(v) + 0x34)) /* clusters the volume holds */
#define VF_VOL_FAT_TYPE(v)         (*(s32 *)((v) + 0x1C)) /* which FAT it was mounted with */
#define VF_FAT_FIRST_CLUSTER       2             /* first cluster a file may hold */
#define VF_FAT_TYPE_12             0             /* VF_VOL_FAT_TYPE: 12-bit entries */
#define VF_FAT_TYPE_16             1             /* VF_VOL_FAT_TYPE: 16-bit entries */
#define VF_FAT_TYPE_32             2             /* VF_VOL_FAT_TYPE: 28-bit entries */

/* More volume fields the FAT writers use: the FAT is kept VF_VOL_FAT_COUNT
 * times over, each copy VF_VOL_FAT_SECTOR_STEP sectors past the previous one,
 * the first starting at VF_VOL_FAT_FIRST_SECTOR.  A cluster's entry sits at
 * byte (cluster * entry size) of the FAT: sector VF_VOL_FAT_FIRST_SECTOR +
 * (byte >> VF_VOL_SECTOR_SHIFT), VF_VOL_SECTOR_SIZE bytes into which it starts
 * at (byte & (VF_VOL_SECTOR_SIZE - 1)). */
#define VF_VOL_FAT_SECTOR_STEP(v)  (*(u32 *)((u8 *)(v) + 0x0C)) /* sectors one FAT copy spans */
#define VF_VOL_FAT_COUNT(v)        (*(u8 *)((u8 *)(v) + 0x22))  /* FAT copies the volume keeps */
#define VF_VOL_FAT_FIRST_SECTOR(v) (*(u32 *)((u8 *)(v) + 0x28)) /* first sector of the first FAT */

/* What a volume keeps of its free clusters: the count the FSInfo sector holds,
 * and the state word that says whether it is being kept at all and whether the
 * volume has an FSInfo sector for VFiPFUpdateFSInfo to write it back to. */
#define VF_VOL_FREE_CLUSTERS(v) (*(s32 *)((v) + 0x38)) /* free clusters; -1 unknown */
#define VF_VOL_STATE(v)           (*(u16 *)((v) + 0x1FAC)) /* 0x1FAC VF_VOL_STATE_* */
#define VF_VOL_STATE_FSINFO       2 /* the volume has an FSInfo sector to update */
#define VF_VOL_STATE_FREE_COUNT   4 /* its free cluster count is being kept */

/* A FAT32 entry: 28 bits of cluster number under four bits left alone. */
#define VF_FAT32_CLUSTER_MASK      0x0FFFFFFF
#define VF_FAT32_RESERVED_MASK     0xF0000000

#pragma push
#pragma use_lmw_stmw off
extern "C" s32 findFreeFatRun(void *volume, s32 cluster, s32 lastCluster, s32 neededCount, u32 *outRunStart, u32 *outRunEnd);

#pragma pop
extern s32 vfClaimCachePage(void *, s32, void **, s32 *);
extern s32 readVolumeData(void *, s32, s32, s32, u16, u32 *, s32);
extern s32 VFiPFCACHE_WriteData(void *, s32, s32, s32, u16, u32 *, s32);
extern s32 vfMemset(s32, s32);
#pragma push
#pragma opt_strength_reduction off
extern "C" s32 zeroFatClusterData(void *arg0, s32 arg1);

#pragma pop
extern "C" s32 VFiPFFAT_GetChainEntryNoPage(void *fileInfo, u32 clusterIndex, u32 *outCluster, u32 *foundInCache);


#pragma push
#pragma use_lmw_stmw off
extern "C" s32 VFiPFFAT_GetClusterAtOffset(void *file, u32 offset, u32 *outCluster, u32 *outFound, void *userData);


extern "C" s32 VFiPFFAT_ReadClusterNoPage(void *file, s32 cluster, s32 chainPos, s32 *outCluster, s32 *fromCache);


extern "C" s32 VFiPFFAT_ReadClusterPage(void *arg0, u32 arg1, s32 arg2, s32 *arg3, s32 *arg4, void *arg5);


/* ---------------------------------------------------------------------
 * A file's cluster chain, cached a page of FAT entries at a time.
 *
 * Following a chain entry by entry would read the FAT over and over, so a file
 * keeps a table with the cluster every page of the chain starts at: a page
 * holds VF_CHAIN_PAGE_SIZE + 1 entries, as many as fit a FAT sector.  To reach
 * position N of the chain the walk starts at VF_CHAIN_TABLE()[N / pageSize] and
 * follows that many entries, reading them through a cache page the caller holds
 * for it.  The table only covers what has been written in order, and is 0 for a
 * file that has none.
 * ------------------------------------------------------------------- */
#define VF_CHAIN_TABLE(p)    (*(u32 **)((p) + 0x1C)) /* the cluster each page of the chain starts at; 0: no cache */
#define VF_CHAIN_PAGE_SIZE(p) (*(u16 *)((p) + 0x20)) /* entries a page holds, less one */
#define VF_CHAIN_PAGE_POS(p)  (*(u16 *)((p) + 0x22)) /* how far into that page the cache is built */
#define VF_CHAIN_PAGE(p)      (*(u32 *)((p) + 0x24)) /* the page of the chain the last write is at */
#define VF_CHAIN_PAGES(p)     (*(u32 *)((p) + 0x28)) /* pages the table has room for */
#define VF_CHAIN_LAST(p)      (*(u32 *)((p) + 0x2C)) /* position of the file's last cluster */
#define VF_CHAIN_VOLUME(p)    (*(u8 **)((p) + 0x34)) /* the volume the file is on */

/* lbl_802EEF40: five words per FAT type (FAT12, FAT16, FAT32) for the values an
 * entry cannot hold as a cluster number.  [2] is the end-of-chain value a write
 * puts in a file's last cluster; [1] is the first value that means "the chain
 * ends at or after here". */
#define VF_FAT_END_OF_CHAIN(t) lbl_802EEF40[(t) * 5 + 2]

/* [1] of the same table: below it an entry is a cluster of the heap, at or
 * above it the chain ends (a bad-cluster, end-of-chain or reserved value). */
#define VF_FAT_FIRST_END(t) ((u32 *)lbl_802EEF40)[(t) * 5 + 1]

#ifndef VF_CHAIN_BLOCK_DEFINED
#define VF_CHAIN_BLOCK_DEFINED
/* [0] of the same table: the first value a data cluster cannot take; at and
 * above it an entry is a bad-cluster, end-of-chain or reserved value. */
#define VF_FAT_FIRST_RESERVED(t) (((volatile u32 *)lbl_802EEF40)[(t) * 5])

/* What a stream keeps of its file's chain in front of the cache the VF_CHAIN_*
 * fields above reach into (the walk block starts four bytes into the stream, so
 * these are stream+0xC to stream+0x18; the read code calls the last two of them
 * VF_STREAM_LAST_CLUSTER_INDEX and VF_STREAM_LAST_CLUSTER). */
#define VF_CHAIN_FIRST_CLUSTER(w) (*(s32 **)((w) + 0x08)) /* where the file's first cluster is kept */
#define VF_CHAIN_RUN_CLUSTER(w)   (*(s32 *)((w) + 0x0C))  /* last cluster of the run the volume handed out last */
#define VF_CHAIN_RUN_POS(w)       (*(s32 *)((w) + 0x10))  /* where in the chain that run starts */
#define VF_CHAIN_CACHE_POS(w)     (*(s32 *)((w) + 0x14))  /* how far into the chain the cluster below is */
#define VF_CHAIN_CACHE_CLUSTER(w) (*(s32 *)((w) + 0x18))  /* the cluster the last walk stopped at */

/* What following a chain can give up with: a FAT entry that is neither a cluster
 * of the heap nor an end-of-chain value, and a chain that ends before the
 * position asked for even after the file has been given more clusters. */
#define VF_ERR_BROKEN_FAT  0xE
#define VF_ERR_CHAIN_SHORT 6
#endif

extern "C" s32 VFiPF_setFatEntry12(void *, s32, s32);
extern "C" s32 fn_800AFF28(void *, s32, u16);
extern "C" s32 setFatEntry32NoPage(void *, s32, s32);
extern "C" s32 VFiPFFAT_WriteCluster(void *object, s32 clusterNum, s32 chainPos, s32 newValue, s32 keepCache);


extern "C" s32 VFiPFFAT_SetEntry12Page(void *, s32, u32, void *);
extern "C" s32 setFatEntry16(void *, s32, u16, void *, s32);
extern "C" s32 VFiPFFAT_SetEntry32Page(void *, u32, u32, void *, s32);
#pragma push
#pragma use_lmw_stmw off
extern "C" s32 VFiPFFAT_WriteClusterPage(void *object, u32 clusterNum, u32 chainPos, u32 newValue, s32 keepCache, void *page);

#pragma pop

#pragma pop

#pragma pop
extern s32 vfClaimCachePage(void *, s32, void **, s32 *);
extern "C" s32 findFreeFatRun(void *, s32, s32, s32, u32 *, u32 *);
extern "C" s32 VFiPFFAT_WriteClusterPage(void *, u32, u32, u32, s32, void *);
extern "C" s32 VFiPFUpdateFSInfo(void *);
extern s32 VFiPFFAT_WriteSectorToCache(void *, s32, s32, s32, u16);
#pragma push
#pragma use_lmw_stmw off
extern "C" s32 zeroFatClusterData(void *, s32);
extern s32 vfClaimCachePage(void *, s32, void **, s32 *);
#pragma push
#pragma use_lmw_stmw off
extern "C" s32 zeroFatClusterData(void *, s32);
extern "C" s32 findFreeFatRun(void *, s32, s32, s32, u32 *, u32 *);
extern "C" s32 VFiPFFAT_WriteClusterPage(void *, u32, u32, u32, s32, void *);
extern "C" s32 VFiPFUpdateFSInfo(void *);
extern s32 VFiPFFAT_WriteSectorToCache(void *, s32, s32, s32, u16);
#pragma push
#pragma use_lmw_stmw off
#pragma pop
#pragma dont_inline VFiPFUpdateFSInfo
extern "C" s32 VFiPFUpdateFSInfo(void *volume);

#pragma optimize_for_size on

#pragma optimize_for_size reset
extern "C" s32 VFiPFFAT_ReadClusterPage(void *, u32, s32, s32 *, s32 *, void *);
extern "C" s32 VFiPFFAT_WriteCluster(void *, s32, s32, s32, s32);
extern "C" s32 VFiPFFreeClusters(void *, s32, s32, s32);
extern "C" s32 followFileClusterChain(void *walk, s32 clusterIndex, s32 mode, s32 clustersNeeded, u32 *outNewCluster, s32 *outCluster);


extern "C" s32 VFiPFFAT_ReadClusterNoPage(void *, s32, s32, s32 *, s32 *);

extern "C" s32 VFiPFFAT_GetChainEntryNoPage(void *, u32, u32 *, u32 *);
static inline s32 VFiPFFAT_FindCluster(void *arg0, u32 arg1, u32 arg2, u32 *arg3) {
    u32 sp8;
    s32 spC;
    s32 res;
    *arg3 = (u32)-1;
    res = followFileClusterChain(arg0, arg1, arg2 != 0, 0, &sp8, (s32 *)&spC);
    if (res != 0) return res;
    if ((u32)spC >= 2 && (u32)spC < *(u32 *)(*(u8 **)((u8 *)arg0 + 0x34) + 0x34) + 2)
        *arg3 = spC;
    return 0;
}
extern "C" s32 VFiPFFAT_GetClusterSpecified(void *fileInfo, u32 startCluster, u32 clusterIndex, u32 *outCluster);


extern "C" s32 followFileClusterChain(void *, s32, s32, s32, u32 *, s32 *);
/* Looks up the file's cluster at a chain index via followFileClusterChain and
 * range-checks it; out-of-range results report no cluster (-1). */
static inline s32 findFileClusterAtIndex(void *fileInfo, s32 startCluster, s32 clusterIndex, u32 *outCluster) {
    u32 foundCluster;
    s32 foundCount;
    s32 result;
    *outCluster = (u32)-1;
    result = followFileClusterChain(fileInfo, startCluster, VF_FAT_FIRST_CLUSTER, clusterIndex, &foundCluster, &foundCount);
    if (result != 0) return result;
    if (foundCluster >= VF_FAT_FIRST_CLUSTER && foundCluster < VF_VOL_CLUSTER_COUNT(*(u8 **)((u8 *)fileInfo + 0x34)) + VF_FAT_FIRST_CLUSTER)
        *outCluster = foundCluster;
    return 0;
}

extern "C" s32 VFiPFFAT_GetClusterSpecified(void *, u32, u32, u32 *);

extern "C" s32 VFiPFFAT_GetPhysicalAddress(void *fileInfo, u32 fileOffset, u32 mode, u32 byteCount, s32 *outAddress);


extern "C" s32 readFat12ClusterEntry(void *, s32, s32 *);
extern "C" s32 readFat16ClusterEntry(void *arg0, s32 arg1, s32 *arg2);
extern "C" s32 VFiPFCACHE_ReadPageBytes(void *, void *, u32, u32, s32);
extern "C" s32 fatSectorToPhysicalAddress(s32 fileInfo, s32 sector, s32 modeFlag, s32 outSector);


extern "C" s32 VFiPFFreeClusters(void *walk, s32 firstCluster, s32 chainPos, s32 bytes);


extern "C" s32 vfClaimCachePage(s32, void **, s32 *, s32, s32 *);
extern "C" s32 readFat12EntryViaCache(void *, u16, u32 *, void *);
extern "C" s32 readFatClusterEntryPage(void *, s32, u32 *, void *);
extern "C" s32 VFiPFFAT_GetEntry32Page(void *, s32, u32 *, void *);
extern "C" s32 vfFindClusterByFatValue(void *arg0, u32 arg1, u32 arg2, u32 *arg3, s32 arg_sp0);


extern "C" s32 vfGetFatPage(void *, s32, void **, s32 *);
static inline s32 FatSetEndMark(void *ctx, s32 idx, u32 value) {
    switch (*(s32 *)((u8 *)ctx + 0x1C)) {
    case 0:
        if (value > 0xFFF) return 0x10;
        return VFiPF_setFatEntry12(ctx, idx, (u16)value);
    case 1:
        if (value > 0xFFFF) return 0x10;
        return ((s32 (*)(void *, s32))fn_800AFF28)(ctx, idx);
    case 2:
        if (value > 0xFFFFFFF) return 0x10;
        return ((s32 (*)(void *, s32))setFatEntry32NoPage)(ctx, idx);
    }
    return 0xF;
}
extern "C" s32 vfFormatFat(void *volume);


s32 vfClearRootDirectory(void *);
extern "C" s32 VFiPF_setFatEntry12(void *arg0, s32 arg1, s32 arg2);
extern "C" s32 fn_800AFF28(void *arg0, s32 arg1, u16 arg2);
extern "C" s32 setFatEntry32NoPage(void *arg0, s32 arg1, s32 arg2);
extern "C" s32 vfClearRootDirectory(void *volume);


extern "C" void clearFileHandlePosition(void *);
extern "C" void clearFileHandlePosition(void *field);


extern "C" s32 VFiPFFAT_SeekCluster(void *fatFile, u32 startCluster, s32 length, s32 *clusterOut, u32 *nextClusterOut, s32 flags);


extern "C" s32 VFiPFFAT_TraceClustersChain(void *volume, s32 cluster, s32 *outEntry);


extern "C" s32 VFiPFENT_ITER_Reset(void *iter, s32 dirState);


extern "C" s32 VFiPFENT_InitIterator(void *iter, void *scratch, s32 volume, s32 dirState);


#pragma dont_inline on
extern "C" s32 vfFinalizeFile(void *object);

#pragma dont_inline reset

extern "C" s32 vfFatGetEndOfChainMarker(void *volume);


extern "C" s32 readFat12ClusterEntry(void *stream, s32 sampleIndex, s32 *outSample);


extern "C" s32 VFiPF_setFatEntry12(void *volume, s32 clusterIndex, s32 entryValue);


#pragma use_lmw_stmw off
extern "C" s32 VFiPFFAT_SetEntry12Page(void *fatCtx, s32 clusterNum, u32 newValue, void *fatPage);

#pragma push
#pragma opt_propagation on
extern "C" s32 readFat12EntryViaCache(void *arg0, u16 arg1, u32 *result, void *page);

#pragma pop
extern "C" s32 readFat16ClusterEntry(void *stream, s32 sampleIndex, s32 *outSample);


#pragma push
#pragma scheduling invalid_target
extern "C" s32 fn_800AFF28(void *arg0, s32 arg1, u16 arg2);

#pragma scheduling on
#pragma pop
extern "C" s32 VFiPFCACHE_ReadPageBytes(void *, void *, u32, u32, s32);
extern "C" s32 VFiPFFAT_WriteSectorToCache(void *, void *, u32, u16, s32);
extern "C" s32 setFatEntry16(void *cache, s32 cluster, u16 value, void *state, s32 arg4);


extern "C" s32 readFatClusterEntryPage(void *arg0, s32 arg1, u32 *arg2, void *arg3);

#pragma pop

extern "C" s32 readFat32ClusterEntry(void *context, s32 clusterIndex, s32 *outEntry);


extern "C" s32 setFatEntry32NoPage(void *volume, s32 cluster, s32 value);


extern "C" s32 VFiPFFAT_SetEntry32Page(void *volume, u32 cluster, u32 entryValue, void *page, s32 unused);


extern "C" s32 VFiPFFAT_GetEntry32Page(void *volume, s32 cluster, u32 *outEntry, void *page);


extern "C" void initVfFileSystemThunk(void);
extern void initVfFileSystemThunk(void);


extern "C" s32 VFiPFFILE_ReadWholeSectors(void *cursor, s32 dest, u32 length, u32 *bytesReadOut);


extern "C" s32 VFiPFFILE_ReadWholeSectors(void *, s32, u32, u32 *);
extern "C" s32 VFiPFFILE_Read(void *arg0, s32 arg1, u32 arg2, s32 *arg3, s32 arg4);


/* The stream a file is opened on (volume + 0x40 + index * 0x29C) and the volume
 * fields that hand it its cluster-chain table; the same names are given again
 * with the file code further down this file.  A stream is a plain byte pointer
 * here, as everywhere in this file: a typed access makes CodeWarrior keep
 * &stream->field in a register and the whole function's allocation shifts. */
#define VF_STREAM_FLAGS(s)          (*(u32 *)((u8 *)(s)))            /* 0x00 VF_STREAM_* */
#define VF_STREAM_ENTRY(s)          ((u8 *)(s) + 0x3C)               /* 0x3C the loaded directory entry */
#define VF_STREAM_WRITE_STATE(s)    (*(u16 *)((u8 *)(s) + 0x27C))    /* 0x27C VF_WRITE_* */
#define VF_STREAM_WRITE_BYTES(s)    (*(u16 *)((u8 *)(s) + 0x27E))    /* 0x27E bytes queued for writing */
#define VF_STREAM_WRITE_FILE(s)     (*(void **)((u8 *)(s) + 0x284))  /* 0x284 the handle that queued them */
#define VF_STREAM_OPEN_COUNT(s)     (*(u16 *)((u8 *)(s) + 0x298))    /* 0x298 handles open on it */
#define VF_STREAM_IN_USE            1U  /* the slot holds a stream */
#define VF_STREAM_OPEN              2U  /* and is still open */

/* The volume's pool of cluster-chain tables: with bit 0 set every stream gets
 * its own VF_VOL_CHAIN_WORDS words of it, cleared, starting at
 * pool + index * words * 4 (the stream's VF_CHAIN_TABLE). */
#define VF_VOL_CHAIN_FLAGS(v)       (*(u16 *)((u8 *)(v) + 0x1FB0))   /* 0x1FB0 bit 0: streams get a table */
#define VF_VOL_CHAIN_PAGE_SIZE(v)   (*(u16 *)((u8 *)(v) + 0x1FB2))   /* 0x1FB2 entries a page holds, less one */
#define VF_VOL_CHAIN_POOL(v)        (*(u32 *)((u8 *)(v) + 0x1FB4))   /* 0x1FB4 the pool */
#define VF_VOL_CHAIN_WORDS(v)       (*(u32 *)((u8 *)(v) + 0x1FB8))   /* 0x1FB8 words one stream's table takes */

/* Two more fields of the file entry object (see VF_ENTRY_* above). */
#define VF_ENTRY_SIZE(e)            (*(u32 *)((u8 *)(e) + 0x228))    /* 0x228 the file's size */
#define VF_ENTRY_FIRST_CLUSTER(e)   (*(u32 *)((u8 *)(e) + 0x234))    /* 0x234 the cluster its chain starts at */

extern "C" s32 VFiPFPATH_parseShortName(void *, void *);

typedef s8 fn_800B51FC_arg_t;
extern "C" s32 encodeNumberInShortName(fn_800B51FC_arg_t *, s32);

/* A file's entry as the file code holds it (0x240 bytes, VFiPFEntryCopy240
 * copies one).  The FAT directory entry it stands for starts at +0x20E:
 * fn_800AB0C0 lays these fields out in the 32 bytes that go to the directory,
 * which is how they are named here. */
struct VFiPFDirEntry {
    u16 first;          /* 0x000 the name the entry was read with; 0: none */
    u8 pad2[0x20A - 2];
    u8 lfnCount;        /* 0x20A long-name entries the name needs */
    u8 pad20B[3];
    s8 shortName[13];   /* 0x20E entry bytes 0x00-0x0A, the 8.3 name */
    u8 reserved21B;     /* 0x21B entry byte 0x0C; 0x18: the name is not all upper case */
    u8 attrs;           /* 0x21C entry byte 0x0B, the VF_ATTR_* flags */
    u8 createTenths;    /* 0x21D entry byte 0x0D, tenths of the create time */
    u16 createTime;     /* 0x21E entry bytes 0x0E-0x0F */
    u16 createDate;     /* 0x220 entry bytes 0x10-0x11 */
    u16 accessDate;     /* 0x222 entry bytes 0x12-0x13 */
    u16 writeTime;      /* 0x224 entry bytes 0x16-0x17 */
    u16 writeDate;      /* 0x226 entry bytes 0x18-0x19 */
    u32 size;           /* 0x228 entry bytes 0x1C-0x1F */
    void *volume;       /* 0x22C the volume the entry is read and written through */
    u32 pathLen;        /* 0x230 characters the path in front of the name takes */
    u32 firstCluster;   /* 0x234 entry bytes 0x14-0x15 and 0x1A-0x1B; 1: no cluster yet */
    u32 entrySector;    /* 0x238 sector of the directory the entry sits in */
    u16 entrySectorOff; /* 0x23C where in that sector it sits */
};

#pragma push
#pragma use_lmw_stmw off

extern "C" void vfPathSplitDriveAndName(s32, s32, s32);

#pragma pop

extern "C" s32 VFiPFFILE_Read(void *, s32, u32, s32 *, s32);
extern "C" s32 VFiPFFILE_p_fread(void *, void *buffer, u32 count, u32 size, void *stream, u32 *itemsRead);


extern "C" s32 VFiPFFAT_GetChainTailBytes(void *,void *);
/* File info filled in by VFiPFFILE_p_finfo. */
typedef struct PFFileInfo {
    u32 size;        /* 0x00 */
    u32 position;    /* 0x04 */
    u32 allocated;   /* 0x08 */
    u32 chainBytes;  /* 0x0C */
    u32 attr;        /* 0x10 */
    u32 unk14;       /* 0x14 */
    u32 unk18;       /* 0x18 */
    u32 unk1C;       /* 0x1C */
} PFFileInfo;

extern "C" void VFiPFFILE_FinalizeAllFiles(u8 *volume);


#ifndef VF_FILE_HANDLES_DEFINED
#define VF_FILE_HANDLES_DEFINED
/* ---------------------------------------------------------------------
 * A volume's file handles and its open streams.
 *
 * Inside every VFiPFVolume (the struct is described further down this file)
 * sit two small tables: five open streams at 0x40, 0x29C bytes apiece, and
 * the five file handles the application is handed at 0xD4C, 0x30 bytes
 * apiece.  A handle says how the file was opened and points at the stream it
 * was opened on; several handles may share one stream, which counts the
 * handles open on it.  A stream carries the file's loaded directory entry at
 * 0x3C (0x240 bytes: short name at +0x20E, FAT attributes at +0x21C, size at
 * +0x228 and, at +0x22C, the volume its sectors are read and written
 * through), the bytes a write has queued for the write thread at 0x27E and
 * the handle that queued them at 0x284.
 *
 * A volume, stream or handle is a plain byte pointer through most of this
 * file, so their fields are named with macros rather than structs: a typed
 * access makes CodeWarrior hoist &stream->field into a register and the
 * whole function's allocation shifts.
 * ------------------------------------------------------------------- */

/* A file handle (volume + 0xD4C + index * 0x30). */
#define VF_HANDLE_FLAGS(f)     (*(u32 *)((u8 *)(f)))        /* 0x00 VF_HANDLE_* */
#define VF_HANDLE_MODE(f)      (*(s32 *)((u8 *)(f) + 4))    /* 0x04 how it was opened */
#define VF_HANDLE_STREAM(f)    (*(u8 **)((u8 *)(f) + 8))   /* 0x08 the stream it is on */
#define VF_HANDLE_ERROR(f)     (*(s32 *)((u8 *)(f) + 0x18)) /* 0x18 last error on it */
#define VF_HANDLE_PENDING(f)   (*(u16 *)((u8 *)(f) + 0x2C)) /* 0x2C of its bytes queued for writing */
#define VF_HANDLE_OPEN         1U    /* the handle is open */

/* Where the handle reads next, kept in step with VF_HANDLE_POS: the sector of
 * the volume's data that holds the position and the byte inside that sector.
 * A seek drops the cluster the position is in (-1); it is looked up in the FAT
 * again the next time the file is read (VFiPFFILE_Read). */
#define VF_HANDLE_POS(f)        (*(u32 *)((u8 *)(f) + 0x1C)) /* 0x1C byte position in the file */
#define VF_HANDLE_CLUSTER(f)    (*(s32 *)((u8 *)(f) + 0x20)) /* 0x20 cluster of it, -1 when not known */
#define VF_HANDLE_SECTOR(f)     (*(u32 *)((u8 *)(f) + 0x24)) /* 0x24 sector of it */
#define VF_HANDLE_SECTOR_OFF(f) (*(u16 *)((u8 *)(f) + 0x28)) /* 0x28 byte inside that sector */

/* Where a seek counts its offset from (third argument of vfSeekFile). */
#define VF_SEEK_SET  0 /* from the start of the file */
#define VF_SEEK_CUR  1 /* from where the handle reads now */
#define VF_SEEK_END  2 /* from the end of the file */

/* How a handle was opened (VF_HANDLE_MODE); bit 1 is what close() compares
 * against a write-protected volume, and bit 0 makes the stream read-only. */
#define VF_MODE_READ_ONLY      1
#define VF_MODE_WRITE          2
#define VF_MODE_APPEND         4

/* A stream (volume + 0x40 + index * 0x29C). */
#define VF_STREAM_FLAGS(s)          (*(u32 *)((u8 *)(s)))            /* 0x00 VF_STREAM_* */
#define VF_STREAM_BUFFER(s)         (*(s32 *)((u8 *)(s) + 0x20))     /* 0x20 its read buffer */
#define VF_STREAM_ENTRY_VOLUME(s)   (*(u8 **)((u8 *)(s) + 0x38))     /* 0x38 volume the entry is read through */
#define VF_STREAM_ENTRY(s)          ((u8 *)(s) + 0x3C)               /* 0x3C the loaded directory entry */
#define VF_STREAM_ATTRS(s)          (*(u8 *)((u8 *)(s) + 0x258))     /* 0x258 entry+0x21C, FAT attributes */
#define VF_STREAM_SIZE(s)           (*(u32 *)((u8 *)(s) + 0x264))    /* 0x264 entry+0x228, file size */
#define VF_STREAM_VOLUME(s)         (*(u8 **)((u8 *)(s) + 0x268))    /* 0x268 entry+0x22C, the volume */
#define VF_STREAM_WRITE_STATE(s)    (*(u16 *)((u8 *)(s) + 0x27C))    /* 0x27C VF_WRITE_* */
#define VF_STREAM_WRITE_BYTES(s)    (*(u16 *)((u8 *)(s) + 0x27E))    /* 0x27E bytes queued for writing */
#define VF_STREAM_WRITE_FILE(s)     (*(void **)((u8 *)(s) + 0x284))  /* 0x284 the handle that queued them */
#define VF_STREAM_OPEN_COUNT(s)     (*(u16 *)((u8 *)(s) + 0x298))    /* 0x298 handles open on it */
#define VF_STREAM_IN_USE            1U  /* the slot holds a stream */
#define VF_STREAM_OPEN              2U  /* and is still open */
#define VF_STREAM_READ_ONLY         4U  /* opened read-only */

/* VF_STREAM_WRITE_STATE: a write goes to a thread of its own, which the
 * handle wakes up once its bytes are queued (vfWriteComplete). */
#define VF_WRITE_RUNNING            0x0001 /* the thread is writing now */
#define VF_WRITE_QUEUED             0x0002 /* a write is waiting for it */
#define VF_WRITE_STATE_CLEAR        0xFFFC /* both write bits of a u16 cleared */

/* VF_STREAM_ATTRS, the FAT attribute byte of the file. */
#define VF_ATTR_READ_ONLY           0x01
#define VF_ATTR_VOLUME_ID           0x08
#define VF_ATTR_DIRECTORY           0x10

/* The volume fields a file operation needs (see VFiPFVolume below). */
#define VF_VOL_OPEN_FILES(v)        (*(s32 *)((u8 *)(v) + 0x161C))  /* files open on the volume */
#define VF_VOL_CACHE_FLAGS(v)       (*(u32 *)((u8 *)(v) + 0x1624))  /* state of the page cache */
#define VF_VOL_PAGE_OWNER(v)        (*(void **)((u8 *)(v) + 0x1644)) /* pages read now belong to this file */
#define VF_VOL_ERROR(v)             (*(s32 *)((u8 *)(v) + 0x1F80))  /* last error of the volume */
#define VF_VOL_LOCK(v)              (v) + 0x1F90 /* the volume's recursive lock; no cast on purpose, one lets CodeWarrior keep the address in a register over the calls */
#define VF_VOL_SECTOR_SIZE(v)       (*(u16 *)((u8 *)(v)))           /* 0x0000 bytes in one sector */
#define VF_VOL_SECTOR_SHIFT(v)      (*(u8 *)((u8 *)(v) + 0x20))     /* 0x0020 log2 of it */
#define VF_CACHE_ACTIVE             2U    /* the page cache has been set up */

/* The volume lock's two halves: vfLockAcquire takes it (counting recursions and
 * remembering which thread holds it) and vfLockRelease drops it, waking the next
 * waiter when the count reaches zero. */
#define VFiPFLOCK_Acquire           vfLockAcquire
#define VFiPFLOCK_Release           vfLockRelease
#define VFiPFTHREAD_GetCurrentThread(outThread) ((s32 (*)(u32 *))getCurrentTaskId)(outThread)

enum {
    PF_LOCK_COUNT_OFFSET = 0x04,
    PF_LOCK_SEM_OFFSET   = 0x08,
    PF_LOCK_OWNER_OFFSET = 0x0C
};

#ifndef VF_LAST_ERROR
#define VF_LAST_ERROR               (*(s32 *)((u8 *)vfManagerBlock + 0x40))
#endif
#ifndef VF_LAST_DEVICE_ERROR
#define VF_LAST_DEVICE_ERROR        (*(s32 *)((u8 *)vfManagerBlock + 0x44))
#endif

/* What the device layer answers when the device itself failed, and what the
 * volume code hands up in that case: 0x15 says there is a device code to read
 * back with getDeviceValue, and 0x1000 says the caller may pass that code to the
 * volume's retry handler (volume + 0x1FC0) and try the run again. */
#define VF_DEV_FAILED               0x15
#define VF_ERR_DEVICE_RETRY         0x1000

/* What vfUpdateMountState reports for a volume, and what a file operation answers
 * with.  The mount code calls the same 0xA VF_ERR_NO_DEVICE. */
#define VF_ERR_NOT_MOUNTED          9  /* no media, or nothing mounted */
#define VF_ERR_BAD_REQUEST          10 /* the request does not fit the file */
#define VF_ERR_WRITE_PROTECTED      11 /* the media cannot be written to */
#define VF_ERR_WRITE_BUSY           25 /* another handle owns the queued write */
#define VF_ERR_SEEK_RANGE           0x25 /* a seek to a position that would not fit in 32 bits */
#define VF_ERR_NOT_OPEN             0x26 /* the stream the handle is on is no longer open */

/* A failed operation on a handle is recorded three times over: as the VF
 * instance's last error, as the error of the volume the stream reads through
 * and as the error of the handle itself. */
#define VF_SET_FILE_ERROR(f, e)                                                        \
    VF_LAST_ERROR = (e);                                                               \
    VF_VOL_ERROR(VF_STREAM_ENTRY_VOLUME(VF_HANDLE_STREAM(f))) = (e);                   \
    VF_HANDLE_ERROR(f) = (e)
#endif /* VF_FILE_HANDLES_DEFINED */

extern "C" s32 VFiPFOpen(s32 path, s32 mode, s32 *handleOut, s32 arg3 /* unused */);


extern "C" s32 vfUpdateMountState(void *);
#define FN786C_RET s32
extern "C" FN786C_RET vfWriteComplete(void *);
extern "C" void *VFiPFFILE_p_fclose(void *file);


extern "C" s32 fn_800B1EB8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 *arg4) {
    /* Read data from an open file handle under volume lock, storing bytes read in *arg4 and propagating errors. */
    u32 bytesRead;
    s32 result;
    s32 temp;
    void *file;
    void *fs;
    s32 flags;

    *arg4 = 0;
    file = arg3 == 0 ? 0 : *(void **)((u8 *)*(void **)((u8 *)arg3 + 8) + 0x268);
    vfLockAcquire((u8 *)file + 0x1F90);
    result = VFiPFVOL_UpdateMountState(file);
    if (result != 0) {
        vfLockRelease((void *)((volatile u8 *)file + 0x1F90));
        vfManagerBlock[16] = result;
        *(s32 *)((u8 *)file + 0x1F80) = result;
        return result;
    }
    fs = *(void **)((u8 *)arg3 + 8);
    flags = *(s32 *)fs;
    if ((flags & 1) == 0 || (flags & 2) == 0) {
        vfLockRelease((void *)((volatile u8 *)file + 0x1F90));
        vfManagerBlock[16] = 0x26;
        *(s32 *)((u8 *)file + 0x1F80) = 0x26;
        return 0x26;
    }
    *(void **)((u8 *)file + 0x1644) = (void *)arg3;
    result = VFiPFFILE_p_fread(file, (void *)arg0, (u32)arg1, (u32)arg2, (void *)arg3, &bytesRead);
    temp = result;
    *arg4 = bytesRead;
    *(s32 *)((u8 *)file + 0x1644) = 0;
    if (result != 0) {
        vfManagerBlock[16] = result;
        fs = *(void **)((u8 *)arg3 + 8);
        fs = *(void **)((u8 *)fs + 0x38);
        *(s32 *)((u8 *)fs + 0x1F80) = result;
        *(s32 *)((u8 *)arg3 + 0x18) = result;
    }
    vfLockRelease((void *)((volatile u8 *)file + 0x1F90));
    return temp;
}

extern "C" s32 vfSeekFile(void *file, u32 offset, s32 whence);


extern "C" void *VFiPFFILE_GetFileInfo(void *fileObj, void *info);


/* ":" at the front of a path introduces its drive/volume prefix. */
#define PF_COLON sColonChar
#pragma optimization_level 3
extern "C" s32 VFiPFPATH_SplitDriveAndName(s32 path, s32 outDir, s32 outName, s32 allowWildcards);

#pragma optimization_level 4
extern "C" u8 lbl_802EEEE0[];
static inline u32 Fn800B25CCWide2(u16 *w) {
    u32 r;
    if (*w >= 0xFF41U && *w <= 0xFF5AU) {
        r = 1;
        *w -= 0x20;
    } else {
        r = 0;
    }
    if (r == 1) {
        M2C_FIELD(&vfManagerBlock, void (**)(u16 *, u16 *), 0x4C)(w, w);
        r = 1;
    } else {
        r = 0;
    }
    return r;
}
static inline u32 Fn800B25CCUpperWide(u16 c, u16 *out) {
    if (c >= 0xFF41U && c <= 0xFF5AU) {
        *out = c - 0x20;
        return 1;
    }
    return 0;
}
static inline u32 Fn800B25CCToSjis(u16 *c) {
    M2C_FIELD(&vfManagerBlock, s32 (**)(u16 *, u16 *), 0x4C)(c, c);
    return 1;
}
static inline u16 Fn800B25CCUpperSjis(u16 *c, u16 *out) {
    M2C_FIELD(&vfManagerBlock, s32 (**)(u8 *, u16 *, s32 *), 0x48)((u8 *)c, out, (s32 *)vfManagerBlock);
    if (Fn800B25CCUpperWide(*out, out) == 1) {
        return Fn800B25CCToSjis(out);
    }
    return 0;
}
#pragma opt_lifetimes off
extern "C" u16 VFiPFPATH_readNextChar(void *path, s32 wantUnicode);

#pragma opt_lifetimes reset
extern "C" u32 VFiPFPATH_DoMatchFileNameWithPattern(register u16 arg0, register s32 *arg1, register u16 arg2, register s32 *arg3, register s32 arg4);

#pragma opt_propagation reset
extern "C" s32 VFiPFPATH_cmpNameImpl(u8 *arg0, u8 *arg1, s32 *arg2);

#pragma opt_propagation reset
extern "C" s32 detachDriveByLetter(s8);
s32 VFiPFFAT_GetPhysicalAddress(s32, s32, s32);
extern "C" s32 vfPathMatchFileNameWithPattern(s32, s32 *, s32);
extern "C" s32 vfFinalizeFile(void *);
extern "C" s32 VFiPFFAT_WriteSectorToCache(void *, void *, u32, u16, s32);
extern "C" s32 vfPathCmpNameUni(s32 name, s32 pattern);


extern "C" s32 VFiPFPATH_cmpNameImpl(u8 *, u8 *, s32 *);
extern "C" u8 sStarDotPattern;
extern "C" s32 VFiPFPATH_cmpName(void *name, s32 pathEntry, s32 exactMatch);


extern "C" s32 vfPathCmpTailSFN(void *left, void *right);


extern "C" void VFiPFPATH_InitStrPos(void *cursor, s32 firstChar, s32 code);


extern "C" s32 VFiPFSTR_StrNCmp(s32, const void *, s32, s32, s32);
extern "C" void VFiPFSTR_MoveStrPos(void *, s16, s32);
extern "C" const u8 sPathEmptyName2[];
extern "C" const u8 sDirSepBackslash[];
extern "C" const u8 sDirSepSlash[];
extern "C" const u8 sDirStarWildcard[];
extern "C" const u8 sDirQuestionWildcard[];

/*
 * A NAND path read one token at a time.  VFiPFSTR_StrNCmp() is told which of
 * the three positions to compare from: 1 = pos, 2 = read, 3 = end.
 */
struct VFiPFStrPos {
    u8 *pos;        /* 0x00 first character of the token; MoveStrPos() walks it */
    u8 *read;       /* 0x04 the character GetNextTokenOfPath() is reading */
    u8 *end;        /* 0x08 the third position */
    u32 code;       /* 0x0C character code: 1 = one byte per character, 2 = Unicode */
};

/* the strings a path is compared against */
#define PF_PATH_END         sPathEmptyName2  /* ""  nothing left of the path */
#define PF_SEP              sDirSepBackslash  /* "\\" separates two tokens */
#define PF_ALT_SEP          sDirSepSlash  /* "/"  the same separator */
#define PF_WILDCARD_ANY     sDirStarWildcard  /* "*"  stands for any name */
#define PF_WILDCARD_ONE     sDirQuestionWildcard  /* "?"  stands for any character */
#define PF_WILDCARD_ALL     sDirAnyFilePattern  /* "*.*"  stands for any name and any extension */

/*
 * The VFiPF file system manager at vfManagerBlock.
 *   0x38  bit 0x10000: take any character at all in a name
 *   0x54  s32 isJisByte(s8 ch, s32 which): is ch a lead (1) or trail (2) byte
 *         of a two byte JIS character
 *   0x60  bit 2: Unicode names are enabled
 */
#define PF_CHECK_NAME_CHARS   ((vfManagerBlock[0x38 / 4] & 0x10000) == 0)
#define PF_UNICODE_NAMES      ((u32)(vfManagerBlock[0x60 / 4] & 2) == 2U)
#define PF_IS_JIS_BYTE(ch, which) \
    (((s32 (**)(s8, s32))((u8 *)vfManagerBlock + 0x54))[0]((s8) (ch), (which)))

/* lbl_802EEEE0[c - 0x20] is the class of the ASCII character c; bit 0 marks
   the characters allowed in a name. */
#define PF_NAME_CHAR_TABLE    lbl_802EEEE0

#pragma push
#pragma scheduling on
extern "C" s32 VFiPFPATH_GetNextTokenOfPath(void *pPath, s32 allowWildcards);

#pragma pop
extern "C" void vfPathSplitDriveAndName(s32 path, s32 outDrive, s32 outDir);


extern "C" void vfPathSplitDriveAndNameAllowWildcards(s32 path, s32 outDrive, s32 outDir, s32 reserved);


extern "C" void getVolumeByPath(s32 strContext);


extern "C" u8 sReservedChar01, sReservedChar02;
extern "C" u8 sDotName, sDotDotName;
extern "C" u16 fn_800B25CC(s32 *, s32);
extern "C" s32 fn_800B4D5C(s32 *, u32, u32);

extern "C" s32 vfPathMatchFileNameWithPattern(s32 arg0, s32 *arg1, s32 arg2);


extern "C" s32 VFiPFFAT_FormatShortNameField(void *nameField, void *name, s32 flags);


static inline s32 CopyBaseName(u8 *out, const u8 *in) {
    s32 last = -1;
    s32 i;
    for (i = 0; i < 8; i++) {
        u8 c = in[i];
        out[i] = c;
        if (c != ' ') last = i;
    }
    return last;
}
extern "C" RET_fn_800B3BEC getFatShortName(u8 *__restrict out, u8 *__restrict in, u8 flags);


extern "C" void VFiPFPATH_getLongNameformShortName(void *shortName, void *longName, s32 flags);


extern "C" s32 VFiPFPATH_GetLengthFromShortname(s8 *shortName);


typedef s32 (*UnicodeLengthCallback)(const u16 *, void *);
extern "C" s32 VFiPFPATH_GetLengthFromUnicode(const u16 *text);


#define fn_800A4B9C_CALL strNCmpWide
extern "C" int VFiPFPATH_transformFromUnicodeToNormal(u16 *normalName, u16 *unicodeName);


extern "C" s32 divideWidth(s32, u16 *, s16 *);
extern "C" s32 VFiPFPATH_transformInUnicode(s16 *dst, s32 src, s32 unused);


extern "C" s32 VFiPFPATH_parseShortName(void *arg0, void *arg1);


extern "C" s32 VFiPFPATH_parseShortNameNumeric(char *name, u32 num);


extern "C" s32 getStrPosCode(void *);
extern "C" s32 strCmpBytes(u8 *, u8 *);
extern "C" char *strCopyBytes(char *, char *);
extern "C" Fn800A4B78Ret strCopyWide(u16 *, u16 *);
extern "C" s32 VFiPFSTR_StrCmp(void *, s32);
extern "C" VFT_RET VFiPFPATH_transformFromUnicodeToNormal(u16 *, u16 *);
extern "C" s32 vfLockAcquire(void *);
extern "C" void vfLockRelease(void *);
extern "C" { DECL_SECTION(".sdata") extern const u8 sDirStarWildcard[]; }
extern "C" { DECL_SECTION(".sdata") extern const u8 sDirAnyFilePattern[]; }
#pragma opt_lifetimes off
extern "C" void getNamesFromPathToken(char *shortName, u16 *longName, void *token);

#pragma opt_lifetimes reset
extern "C" u8 sReservedChar01;
extern "C" u8 sReservedChar02;
extern "C" s32 isReservedName(s32 name);


extern "C" s32 getStrPosForm(void *, u32);
extern "C" { DECL_SECTION(".sdata") extern const u8 sPathEmptyName2[]; }
extern "C" { DECL_SECTION(".sdata") extern const u8 sDirSepBackslash[]; }
extern "C" { DECL_SECTION(".sdata") extern const u8 sDirSepSlash[]; }
extern "C" { DECL_SECTION(".sdata") extern const u8 sDirQuestionWildcard[]; }
extern "C" { DECL_SECTION(".sdata") extern const u8 sDirSpaceName[]; }
extern "C" const u8 lbl_80560D98;
extern "C" const u8 lbl_80560D99;
#pragma scheduling 750
extern "C" s16 parseNumericPathToken(void *path, u32 selector, u32 allowWildcards);

extern "C" const u8 lbl_80560D9C;
extern "C" const u8 lbl_80560D9D;
#pragma push
#pragma scheduling on
extern "C" s32 VFiPFFSTR_ParsePathNumber(s32 path, s32 *outValue);

#pragma pop
extern "C" s32 encodeNumberInShortName(fn_800B51FC_arg_t *shortName, s32 number);


extern "C" s32 VFiPFCACHE_ReadFatListPage(void *, u32, void **);
extern "C" s32 VFiPFCACHE_ReadPageBytes(void *volume, void *dst, u32 sector, u32 offset, s32 size);


#define VF_VOLUME_TYPES_DEFINED
/* ---------------------------------------------------------------------
 * VFiPFCACHE: a volume's cache of disk sectors.
 *
 * A volume (VFiPFVolume, one per drive letter) keeps sectors in pages of
 * 0x200 bytes held on two LRU lists: the FAT list at 0x1630 and the file data
 * list at 0x1634.  VFiPFCACHE_ReadFatListPage and cacheReadDataPage hand out one page of either
 * list, reading it in when it is not cached yet, VFiPFCACHE_SearchForCachedPage only looks a
 * sector up, and VFiPFCACHE_DoReadNumSector copies a run of whole sectors out
 * of a list into a buffer.
 * ------------------------------------------------------------------- */

struct CacheSlotData { u8 b[0x240]; };
struct CacheSlot { u32 flag; s32 key; CacheSlotData data; };
typedef struct { u64 b[0x48]; } U64Copy;

/* One cached page: the run of `sectors` sectors starting at `first`, read
 * through `data` (buffer is the same run from its first byte).  Dropping a
 * page clears its run (first = 0xFFFFFFFF) and moves it to the tail of the
 * list it sits on; a page claimed for a file records it in owner. */
struct VFiPFCACHEPage {
    u16 flags;                        /* 0x00 bit 0 run valid, bit 1 changed */
    u16 pad02;
    u8 *buffer;                       /* 0x04 first byte of the page's buffer */
    u8 *data;                         /* 0x08 the cached bytes themselves */
    u32 pad0C;                        /* 0x0C cleared with the run */
    u32 pad10;                        /* 0x10 likewise */
    u32 sectors;                      /* 0x14 how many sectors the run holds */
    u32 first;                        /* 0x18 first sector, 0xFFFFFFFF when free */
    u32 owner;                        /* 0x1C file the page is claimed for */
    VFiPFCACHEPage *next;             /* 0x20 */
    VFiPFCACHEPage *prev;             /* 0x24 */
};

/* One of the 26 volume slots of the VF instance (vfManagerBlock): a slot is
 * 0x1FC8 bytes and its volume object starts 0xA0 into it. */
struct VFiPFVolume {
    u16 bytesPerSector;               /* 0x0000 size of a sector */
    u8 pad02[2];
    u8 pad04[4];
    u32 totalSectors;                 /* 0x0008 sectors on the volume */
    u8 pad0C[0x20 - 0x0C];
    u8 sectorShift;                   /* 0x0020 log2 of bytesPerSector */
    u8 pad21[0x38 - 0x21];
    s32 unk38;                        /* 0x0038 -1 on a slot being taken */
    s32 unk3C;                        /* 0x003C likewise */
    u8 pad40[0x161C - 0x40];
    s32 openFiles;                    /* 0x161C files open on the volume */
    s32 openDirs;                     /* 0x1620 directories open on it */
    u32 cacheFlags;                   /* 0x1624 state of the page cache */
    u16 cachePages;                   /* 0x1628 pages the cache may hold */
    u16 cacheExtra;                   /* 0x162A extra pages held back */
    void *cacheObject;                /* 0x162C the page cache itself */
    VFiPFCACHEPage *fatPages;         /* 0x1630 LRU list of FAT sector pages */
    VFiPFCACHEPage *dataPages;        /* 0x1634 LRU list of data sector pages */
    void *cacheBuffer;                /* 0x1638 its pages, 0x200 bytes each */
    s32 cacheSectors;                 /* 0x163C sectors read at a time */
    u32 sectorsPerCluster;            /* 0x1640 read/write granularity */
    s32 pageOwner;                    /* 0x1644 id a page claimed for a file gets */
    char name[0x1654 - 0x1648];              /* 0x1648 NUL-terminated volume name (max 11 chars) */
    CacheSlot cache[4];               /* 0x1654 the four per-task cache slots (0x240-byte entries) */
    u32 fatBlocks;                    /* 0x1F74 words of the FAT bitmap per block */
    void *fatList;                    /* 0x1F78 the FAT bitmap blocks */
    void **fatLink;                   /* 0x1F7C end of that list, &fatList when empty */
    s32 error;                        /* 0x1F80 last error of this volume */
    u8 pad1F84[8];
    u16 flags;                        /* 0x1F8C VF_VOL_* */
    s8 letter;                        /* 0x1F8E drive letter, 'A' + slot */
    u8 pad1F8F;
    u8 lock[0x10];                    /* 0x1F90 recursive lock of the volume */
    u8 pad1FA0[0x1FAC - 0x1FA0];
    u16 state;                        /* 0x1FAC reset by a mount */
    u8 pad1FAE[0x1FBC - 0x1FAE];
    void *device;                     /* 0x1FBC the device the volume is read through */
    u8 pad1FC0[0x1FC8 - 0x1FC0];
};

/* A volume slot is reached as a byte pointer in most of this file; cast it
 * with VF_VOLUME() to name its fields. */
#define VF_VOLUME(v) ((VFiPFVolume *)(v))

/* VFiPFVolume.flags; the last four are driven by the media-change callbacks
 * mediaPresentCallback (media present: sets 0x4|0x10) and mediaGoneCallback (media gone:
 * sets 0x20 when mounted, clears 0x4|0x8).  0x2, 0x40 and 0x80 are taken over
 * from the device's own info flags by the mount, VFiPFMountVolume. */
#define VF_VOL_IN_USE          0x0001 /* the slot holds an attached device */
#define VF_VOL_WRITE_PROTECTED 0x0002 /* the device refuses writes */
#define VF_VOL_MEDIA_PRESENT   0x0004 /* media is in the drive */
#define VF_VOL_MOUNTED         0x0008 /* the file system is mounted */
#define VF_VOL_MOUNT_PENDING   0x0010 /* a mount is waiting to be done */
#define VF_VOL_UNMOUNT_PENDING 0x0020 /* an unmount is waiting to be done */
#define VF_VOL_GIVE_VALUE      0x0040 /* mount: hand the value at 0x1FC4 to the device */
#define VF_VOL_KEEP_FAT        0x0080 /* mount: leave the FAT as it is */

/* The VF instance (vfManagerBlock) counts the volumes it holds mounted; every
 * mount and every unmount of VFiPFVOL_UpdateMountState/vfUpdateMountState moves it. */
#define VF_MOUNT_COUNT         vfManagerBlock[13]

/* One drive slot, and the drive letters 'A'..'Z' they are named by. */
#define VF_VOLUME_SIZE 0x1FC8
#define VF_MAX_VOLUMES 26
#define VF_FIRST_LETTER 'A'

#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline on
extern "C" s32 readVolumeData(void *vol, u8 *dest, u32 sector, u32 offset, u32 length, u32 *readOut, s32 claimPage);


extern "C" s32 VFiPFFAT_WriteSectorToCache(void *volume, void *src, u32 sector, u16 offset, s32 length);


extern "C" s32 VFiPFCACHE_WriteData(s32 vol, void *src, s32 sector, u16 offset, u32 length, u32 *writeOut, u32 claimPage);


extern "C" s32 VFiPFMountVolume(void *);
extern "C" s32 vfFormatFat(void *);
extern "C" s32 sendDeviceCommand(void *, s32);
#pragma opt_strength_reduction off
extern "C" s32 vfMountVolume(void *arg0);

extern "C" s32 unmountVolume(void *volume, s32 force);


#pragma opt_strength_reduction reset

extern "C" s32 initializeVfFileSystem(u32 flags, void *callback);


extern "C" s32 VFiPFVOL_UpdateMountState(void *volume);


#pragma pop
extern "C" s32 VFiPFVOL_IsMediaPresent(void *);
extern "C" s32 VFiPFVOL_IsMountPending(void *);
extern "C" s32 vfIsUnmountPending(void *);
extern "C" void vfClearUnmountPending(void *);
extern "C" void vfClearMountPending(void *);
extern "C" s32 vfPollVolumeStatus(void *, s32);
extern "C" s32 vfMountVolume(void *);
extern "C" void VFiPFDIR_FinalizeAllDirs(u8 *);
#pragma dont_inline on
extern "C" s32 vfUpdateMountState(void *arg0);


struct CacheKey { u32 flag; s32 key; };
struct Tail63FC { char pad[0x80]; s32 flag1; s32 key1; s32 flag2; s32 key2; };
static inline s32 CacheKeyMatch(CacheKey *e, s32 key) {
    e->flag &= 1;
    return e->flag != 0 && key == e->key;
}
static inline s32 CacheKeyFind(s32 key) {
    CacheKey *e = (CacheKey *)((u8 *)vfManagerBlock + 0x88);
    if (CacheKeyMatch(e, key)) return 1;
    if (CacheKeyMatch(e + 1, key)) return 1;
    if (CacheKeyMatch(e + 2, key)) return 1;
    return 0;
}
#pragma dont_inline reset
#pragma unroll 1
extern "C" s32 getTaskCachedEntry(void *arg0, void *arg1);

#pragma unroll reset
#pragma dont_inline on
#pragma opt_propagation off
extern "C" s32 getDefaultVolume(void);

#pragma opt_propagation reset
extern "C" s32 vfiToupper(s32);
extern "C" void *getVolumeByLetter(s8 driveLetter);



/* The device description a drive is attached with (VFiPFDRV_Attach); the mount
 * copies its params into the volume and writes back the drive letter. */
struct VFiPFDriver {
    void *device;                     /* 0x00 device the volume is read through */
    struct VFiPFDriverParams *params; /* 0x04 page cache of the volume */
    s8 letter;                        /* 0x08 drive letter, set by the mount */
    u8 flags;                         /* 0x09 1 device attached, 2 file system
                                       * mounted, 0x10 media in the drive */
};

/* Page cache the volume gets, from the driver; the last two default to 1. */
struct VFiPFDriverParams {
    void *cacheObject;                /* 0x00 -> volume cacheObject */
    void *cacheBuffer;                /* 0x04 -> volume cacheBuffer */
    u16 cachePages;                   /* 0x08 -> volume cachePages */
    u16 cacheExtra;                   /* 0x0A -> volume cacheExtra */
    s32 cacheSectors;                 /* 0x0C -> volume cacheSectors */
    s32 sectorsPerCluster;            /* 0x10 -> volume sectorsPerCluster */
};

/* The VF instance (vfManagerBlock). */
#define VF_ATTACHED_DEVICES (*(s32 *)((u8 *)vfManagerBlock + 0x30))
#define VF_MOUNTED_VOLUMES (*(s32 *)((u8 *)vfManagerBlock + 0x34))
#define VF_LAST_ERROR      (*(s32 *)((u8 *)vfManagerBlock + 0x40))
#define VF_LOCK            ((u8 *)vfManagerBlock + 0x64)
#define VF_ERR_NO_SLOT     0x4  /* no volume slot, or too many drives attached */
#define VF_ERR_NO_DEVICE   0xA /* nothing mounted at that drive letter */
#define VF_ERR_NAME        0x11 /* the drive name could not be registered */
#define VF_ERR_IN_USE      0x13 /* files or directories are still open */

extern "C" s32 fn_800B94EC(s32, s32);
extern "C" void initVolumeLock(void *);
extern "C" s32 openVolumeDevice(void *);
#pragma push
#pragma use_lmw_stmw off
extern "C" s32 VFiPFDRV_Attach(VFiPFDriver *driver, const char *name, s32 index);

#pragma pop
extern s32 detachDriveByLetter(s8 driveLetter);




extern "C" s32 unmountVolume(void *, s32);
extern "C" s32 unmountDriveByLetter(s8 driveLetter, s32 force);


extern "C" s32 combineWidth(s32, s32);
extern "C" u16 lbl_802EEF80[];
extern "C" s32 VFiPFCODE_CP932_OEM2Unicode(s32 oem, u16 *unicode);


extern "C" s32 VFiPFCODE_CP932_Unicode2OEM(s32 arg0, u32 *arg1);


#pragma dont_inline reset
extern "C" s32 VFiPFCODE_CP932_OEM2Unicode(s32, u16 *);
extern "C" s16 cp932OemCharWidth(s32 oemText);


extern "C" s32 VFiPFCODE_CP932_isOEMMBchar(s32 arg0, s32 arg1);


extern "C" s16 cp932UnicodeCharWidth(s32 unicode);


extern "C" s32 VFiPFCODE_CP932_Unicode2OEM(s32, u32*);
extern "C" s32 divideWidth(s32, u16*, s16*);
extern "C" s32 cp932IsUnicodeMBchar(void);


extern "C" s32 VFiPFAPI_ParseOpenModeString(char *modeString) {
    s32 flags;
    s32 index;
    signed char firstChar;
    signed char nextChar;
    signed char tailChar;
    /* Maps a C-style open-mode string ("r"/"w"/"a", optional "b" and "+") to the
     * file API's access flags: 1 write, 2 read, 4 append, 8 read/write; 0 for a
     * malformed string and 10 for a null one. */
    if (modeString == 0) return 10;
    firstChar = modeString[0];
    index = 1;
    switch (firstChar) {
    case 'r': flags = 2; break;
    case 'w': flags = 1; break;
    case 'a': flags = 4; break;
    default: return 0;
    }
    if (modeString[1] == 'b') index = 2;
    nextChar = modeString[index++];
    switch (nextChar) {
    case 0: return flags;
    case 't': goto zero;
    default: goto zero;
    zero: return 0;
    case '+':
        tailChar = modeString[index];
        switch (tailChar) {
        case 0: return flags | 8;
        default: return 0;
        }
    }
}

#pragma dont_inline on
/* Branchless status mask: 0 when status is zero, -1 (all bits set) for any
 * nonzero value.  Callers fold VF driver/status results into this 0/-1 mask. */
/* Branchless status mask: -1 (all bits) for a nonzero status, 0 when status is zero. */ extern "C" s32 vfStatusToMask(s32 status) {
    return (-status | status) >> 31;
}
#pragma dont_inline reset

/* Return value when status == 0 (success); any other status yields 0. */ extern "C" s32 selectOnSuccess(s32 status, s32 value) {
    /* Return value only when cond is zero; any other condition yields 0. */
    switch (status) {
    default:
        return 0;
    case 0:
        return value;
    }
}

/* Normalize a status/FRESULT code: 0 and 1 pass through, any other value becomes -1. */
/* Normalize a vf status/FRESULT: 0 and 1 pass through, anything else becomes -1. */ extern "C" s32 vfStatusToTriState(s32 status) {
    if (status == 0) return 0;
    if (status == 1) return 1;
    return -1;
}

extern "C" s32 vfStatusToMask(s32);

#pragma dont_inline on
/* Attach and mount a NULL-terminated list of VF drivers (VFiPFDRV_Attach). The optional
   context at +0x50 supplies the driver index when given. On an empty list, records last
   error 10 in vfManagerBlock+0x40; the final/per-driver status is folded into a 0/-1 mask
   by vfStatusToMask. On the first failed attach it reports and returns early. */
extern "C" void attachVfDrivers(s32* drivers, void* context) {
    extern s32 VFiPFDRV_Attach(void*, void*, s32);
    extern s32 vfStatusToMask(s32);
    extern s32 vfManagerBlock[];
    s32 result;
    if ((drivers == 0) || (*drivers == 0)) {
        result = 10;
        *(s32*)((u8*)vfManagerBlock + 0x40) = 10;
    } else {
        while (*drivers != 0) {
            if (context != 0)
                result = VFiPFDRV_Attach((void*)*drivers, context, *(s32*)((u8*)context + 0x50));
            else
                result = VFiPFDRV_Attach((void*)*drivers, 0, 0);
            if (result != 0) {
                vfStatusToMask(result);
                return;
            }
            drivers++;
        }
    }
    vfStatusToMask(result);
}
#pragma dont_inline reset

#pragma dont_inline on
extern "C" s32 detachDriveMasked(s8 driveLetter) {
    /* Detach the drive named by `driveLetter` (detachDriveByLetter), then map its status
       to a 0/-1 success mask (vfStatusToMask). The no-arg cast is a trampoline that
       leaves r3, holding the detach result, live for the mapping call. */
    detachDriveByLetter(driveLetter);
    return ((s32 (*)(void))vfStatusToMask)();
}
#pragma dont_inline reset

extern "C" void* VFiPFFILE_p_fclose(void*);
extern "C" void vfFileAlarmCloseHandler(OSAlarm *alarm, OSContext *ctx) {
#pragma unused(ctx)
    /* Alarm callback for a queued file close: the alarm pointer doubles as the
       file handle to close; fold the close result into vfStatusToMask's 0/-1 mask. */
    vfStatusToMask((s32)VFiPFFILE_p_fclose(alarm));
}

extern "C" void* VFiPFFILE_GetFileInfo(void*, void*);
/* Alarm callback: fetch file info for the file object in the alarm into the context's info buffer, and fold the driver status into vfStatusToMask's 0/-1 mask. */ extern "C" void vfGetFileInfoAlarm(OSAlarm *alarm, OSContext *ctx) {
    /* File-thread alarm callback: retrieve info for the file object carried in
       `alarm` into `ctx` (the info buffer), then fold the result into
       vfStatusToMask's 0/-1 status mask. */
    vfStatusToMask((s32)VFiPFFILE_GetFileInfo(alarm, ctx));
}

extern "C" s32 VFipf2_fopen(s32 path, s32 modeStr) {
    s32 handle;
    char pathRange[0x18];
    s32 result;
    /* pf2_fopen: parse the C-style open mode, describe `path` as a byte-string
     * range and open it through the VFiPF volume layer, returning the file
     * handle on success or 0 on failure (with VF_LAST_ERROR set). */
    s32 mode = VFiPFAPI_ParseOpenModeString((char *)modeStr);
    if (mode == 0) {
        VF_LAST_ERROR = VF_ERR_BAD_REQUEST;
        return 0;
    }
    result = initPathStringRange(pathRange, path, 1);
    if (result == 0) {
        result = ((s32 (*)(void *, s32, s32 *))VFiPFOpen)(pathRange, mode, &handle);
    } else {
        VF_LAST_ERROR = result;
    }
    return ((s32 (*)(s32, s32))selectOnSuccess)(result, handle);
}

extern "C" s32 vfReadFile(s32 buffer, s32 size, s32 count, s32 file, s32 *bytesRead);
extern "C" s32 vfFread(s32 buffer, s32 size, s32 count, s32 file) {
    /* fread-style convenience wrapper: forwards to the locked file-read helper
       (vfReadFile) and returns the number of bytes actually read; its error
       code is ignored. */
    s32 bytesRead;
    vfReadFile(buffer, size, count, file, &bytesRead);
    return bytesRead;
}

extern "C" s32 vfSeekFile(void *, u32, s32);
extern "C" void vfFileAlarmSeekHandler(OSAlarm *alarm, OSContext *ctx) {
#pragma unused(ctx)
    /* Alarm callback: run vfSeekFile on the file handle carried in the alarm and
     * normalize its status via vfStatusToMask (ctx is unused). */
    vfStatusToMask((s32)((void *(*)(void *))vfSeekFile)(alarm));
}

extern "C" s32 initPathStringRange(void *, s32, u32);
extern "C" s32 openFileByPath(void *, s32, s32);
/* VFipf2 find-first worker: parse the wildcard path `pattern` into a string
 * range (mode 1: an ANSI path) and open its first matching entry into the
 * caller's find-data buffer, filtered by `attrMask`; a pattern that cannot be
 * parsed is stored as VF_LAST_ERROR.  The status is folded into vfStatusToMask's
 * 0/-1 mask, which the trampoline call returns through r3. */
extern "C" void findFirstFileByPath(void *pattern, s32 attrMask, s32 findData) {
    s32 pathRange;
    s32 status = initPathStringRange(&pathRange, (s32)pattern, 1);
    if (status == 0) {
        openFileByPath(&pathRange, attrMask, findData);
    } else {
        M2C_FIELD(vfManagerBlock, s32 *, 0x40) = status;
    }
    ((void (*)(void))vfStatusToMask)();
}

extern "C" void* openFileByInfo(void*);
extern "C" void vfFindNextFileHandler(OSAlarm *alarm, OSContext *ctx) {
#pragma unused(ctx)
    /* Find-next handler: resolve the file state through openFileByInfo, then fold the result into vfStatusToMask's 0/-1 mask. */
    vfStatusToMask((s32)openFileByInfo(alarm));
}

#pragma dont_inline on
/* VF init step from initVfSystem: runs the VFiP DSP-table setup, invokes the completion hook on success, and folds the status into a 0/-1 mask. */ extern "C" s32 initVfiP(s32 flags, s32 callback) {
    /* VFiP init wrapper: flags/callback reach the DSP-table setup through the initVfFileSystemThunk tail call;
       on success run the completion hook, then normalize the status to a mask. */
    s32 status = ((s32 (*)(void))initVfFileSystemThunk)();
    if (status == 0) {
        vfInitSuccessHook();
    }
    return vfStatusToMask(status);
}
#pragma dont_inline reset

extern "C" s32 unmountDriveByLetter(s8, s32);
#pragma dont_inline unmountDriveChecked
/* Unmount the VF volume for drive letter `drive` (unmountDriveByLetter) and return the unmount status mapped to -1/1/0 (vfStatusToTriState). The no-arg cast is a trampoline that leaves the status in r3 for the mapping call. */ extern "C" s32 unmountDriveChecked(s8 driveLetter) {
    typedef s32 (*UnmountFn)(s8);
    typedef s32 (*StatusFn)(void);
    /* Unmount drive letter `drive` (unmountDriveByLetter), then map its FRESULT to -1/0/1 (vfStatusToTriState).
       The no-arg casts are trampolines that leave r3, holding the result, live for the next call. */
    extern void vfStatusToTriState(void*);
    ((UnmountFn)unmountDriveByLetter)(driveLetter);
    return ((StatusFn)vfStatusToTriState)();
}

/* Lazily initializes a volume lock block on first use: creates a 1-permit semaphore at +0x10, stores it at +8, zeroes count fields, sets the +0 flag. */ extern "C" void initVolumeLock(void *state) {
    /* Lazily initialize a counter/semaphore state block on first use. */
    extern s32 pfkCreateSemaphore(void *);
    struct Args { s32 a; s32 b; void *c; } args;

    if (*(s32 *)state == 0) {
        args.a = 1;
        args.b = 1;
        args.c = (u8 *)state + 0x10;
        *(s32 *)((u8 *)state + 8) = pfkCreateSemaphore(&args);
        *(s32 *)((u8 *)state + 4) = 0;
        *(s32 *)((u8 *)state + 0xC) = 0;
        *(s32 *)state = 1;
    }
}

/* Destroy a volume lock block: when it is initialized, delete the semaphore handle created at +8 by initVolumeLock and clear the block's flag word. */ extern "C" void finalizeVolumeLock(void *volumeLock) {
    /* If the low flag is set, release the semaphore handle at offset 8 and clear the flags. */
    if ((*(u32 *)volumeLock & 1) != 0) {
        pfkDeleteSemaphore(*(s32 *)((u8 *)volumeLock + 8));
        *(u32 *)volumeLock = 0;
    }
}

/* Acquire a recursive PF lock, waiting on its semaphore if unheld or held by another thread; returns the previous recursion count. */
extern "C" s32 vfLockAcquire(void *lock) {
    u32 curThread;
    s32 prevCount;

    if (*(s32 *)((u8 *)lock + PF_LOCK_COUNT_OFFSET) == 0) {
        VFSemaphoreWait(*(s32 *)((u8 *)lock + PF_LOCK_SEM_OFFSET));
        VFiPFTHREAD_GetCurrentThread((u32 *)((u8 *)lock + PF_LOCK_OWNER_OFFSET));
    } else {
        VFiPFTHREAD_GetCurrentThread(&curThread);
        if (*(u32 *)((u8 *)lock + PF_LOCK_OWNER_OFFSET) != curThread) {
            VFSemaphoreWait(*(s32 *)((u8 *)lock + PF_LOCK_SEM_OFFSET));
            *(u32 *)((u8 *)lock + PF_LOCK_OWNER_OFFSET) = curThread;
        }
    }
    prevCount = *(s32 *)((u8 *)lock + PF_LOCK_COUNT_OFFSET);
    *(s32 *)((u8 *)lock + PF_LOCK_COUNT_OFFSET) = prevCount + 1;
    return prevCount;
}

/* Release a recursive volume lock: drop the recursion count and, on the last
 * release, clear the owner thread and signal the lock's semaphore. */
/* Release a recursive volume lock: drop the recursion count and on the last release clear the owner thread and signal the lock's semaphore. */ extern "C" void vfLockRelease(void *lock) {
    extern s32 pfkReleaseSemaphore(s32);
    if (--*(s32 *)((u8 *)lock + PF_LOCK_COUNT_OFFSET) == 0) {
        *(s32 *)((u8 *)lock + PF_LOCK_OWNER_OFFSET) = 0;
        VFSemaphoreSignal(*(s32 *)((u8 *)lock + PF_LOCK_SEM_OFFSET));
    }
}

extern void *lbl_8055DD10;
/* DSP-init callback: reset the global count of active file-write semaphores (decremented by vfWriteComplete as writes complete) to zero. */
extern "C" void __AXDSPInitCallback_800B7860(void) {
    lbl_8055DD10 = 0;
}

/* Write-completion callback: release the stream's prfile2 write semaphore; when the stream has no queued write bytes and no pending work left, delete the semaphore, clear its handle and decrement the global active-semaphore count. */ extern "C" FN786C_RET vfWriteComplete(void *file) {
    /* On write completion, release the stream's prfile2 semaphore; when the stream
       has no queued write bytes or pending work left, delete the semaphore, clear
       its handle and decrement the global semaphore count. */
    pfkReleaseSemaphore(*(int *)(VF_HANDLE_STREAM(file) + 0x288));
    if (VF_STREAM_WRITE_BYTES(VF_HANDLE_STREAM(file)) == 0 &&
        *(int *)(VF_HANDLE_STREAM(file) + 0x280) == 0 && (int)lbl_8055DD10 != 0) {
        pfkDeleteSemaphore(*(int *)(VF_HANDLE_STREAM(file) + 0x288));
        *(int *)(VF_HANDLE_STREAM(file) + 0x288) = 0;
        lbl_8055DD10 = (void *)((int)lbl_8055DD10 - 1);
    }
    return 0;
}

/* No-op success hook: called by the VFiP init wrapper (initVfiP) after
 * DSP-table setup succeeds, but nothing needs doing here. */
/* No-op success hook: initVfiP calls it after DSP-table setup succeeds. */ void vfInitSuccessHook(void) {

}

/* Tail-call thunk to pfk_get_task_id / VFiPFTHREAD_GetCurrentThread (getCurrentTaskId),
 * which stores the current OSThread handle through its pointer argument: the
 * caller's out-parameter passes straight through the branch. */
/* Tail-call thunk: pass the caller's arguments and return value straight to getCurrentTaskId (pfk_get_task_id). */ void getCurrentTaskIdThunk(void) {
    ((void (*)(void))getCurrentTaskId)();
}

/* Get the current calendar date (year, 1-based month, day) and time (hour, minute, second) from the system clock. */ extern "C" void getCalendarDateTime(void *dateOut, void *timeOut) {
    /* Get current calendar date (year, month 1-based, day) and time (hour, minute, second). */
    OSCalendarTime time;
    OSTicksToCalendarTime(OSGetTime(), &time);
    ((s32 *)dateOut)[0] = time.year;
    ((s32 *)dateOut)[1] = time.month + 1;
    ((s32 *)dateOut)[2] = time.mday;
    ((s32 *)timeOut)[0] = time.hour;
    ((s32 *)timeOut)[1] = time.min;
    ((s32 *)timeOut)[2] = time.sec;
}

extern "C" s32 sSdDeviceOps;
extern "C" s32 pollSdCardStatus(void);
/* Dispatch a VF/NAND drive request: validate the operation and drive context, resolve a handle for ops 0-2, submit the request (copying extra info for op 2), then update the per-drive handle/id tables. */ extern "C" s32 dispatchVfDriveRequest(u32 operation, s32 infoData, s32 extraInfo, void* drive) {
    struct Req {
        void *list[2];
        u8 info[0x50];
        s32 extra;
    } __attribute__((aligned(8)));
    s32 handle;
    Req req;
    s32 status;
    /* Dispatches a VF/NAND drive request (arg0 selects the operation) for the drive
     * context in arg3: validates inputs, resolves a handle for ops 0-2, submits it
     * via attachVfDrivers (copying extra info when arg0==2), and updates the per-drive
     * handle/id tables indexed by the drive letter at arg3+8. */
    if (operation >= 4) return -2;
    if (drive == 0) return -2;
    if (operation == 2 && infoData == 0) return -2;
    if (operation == 3 && *(s32*)drive == 0) return -2;
    if (operation <= 2) {
        if (vfLoadResource((u8*)sSdDeviceOps + ((operation & 0xFF) << 3), &handle)) return -1;
        if (vfAcquireDeviceRequest((void*)handle, 0, (s32*)drive)) return -1;
    }
    req.list[0] = drive;
    req.list[1] = 0;
    if (operation == 2) {
        memcpy(req.info, (void*)infoData, 0x4e);
        req.extra = extraInfo;
    }
    if (operation == 2) {
        status = ((s32 (*)(void*, void*))attachVfDrivers)(req.list, req.info);
    } else {
        status = ((s32 (*)(void*, void*))attachVfDrivers)(req.list, 0);
    }
    if (status) return -1;
    s32 driveIndex = *(s8*)((u8*)drive + 8) - 0x41;
    if (operation <= 2) {
        gDriveResourceHandles[driveIndex] = handle;
        gDriveCacheHandles[driveIndex] = *(s32*)drive;
        if (operation == 0 && pollSdCardStatus()) *((u8*)req.list[0] + 9) |= 0x10;
    } else {
        gDriveResourceHandles[driveIndex] = 0;
        gDriveCacheHandles[driveIndex] = 0;
    }
    return 0;
}

/* Detaches the VF drive slot identified by slotChar ('A' + index): runs the
   detach step (detachDriveMasked), then, when both per-slot handles recorded by
   dispatchVfDriveRequest are set, releases the drive's cache handle and its
   resource slot; returns -1 if any step fails, 0 otherwise. */
extern "C" s32 detachDriveSlot(s8 slotChar) {
    s32 resourceHandle = gDriveResourceHandles[slotChar - 0x41];
    s32 cacheHandle = gDriveCacheHandles[slotChar - 0x41];
    if (detachDriveMasked(slotChar)) return -1;
    if (resourceHandle && cacheHandle) {
        if (releaseCacheHandle(cacheHandle)) return -1;
        if (releaseResourceSlotThunk(resourceHandle)) return -1;
    }
    return 0;
}

extern "C" s32 vfCloseFile(void) {
    /* Close the VF file whose handle arrives in r3: run the file-thread close worker
       on it and fold its status into vfStatusToMask's 0/-1 mask (0 on success). */
    s32 status = ((s32 (*)(void))vfFileAlarmCloseHandler)();
    return (-status | status) >> 31;
}

extern "C" s32 vfGetFileInfo(void) {
    /* Fill the file-info buffer whose pointer arrives in r4 for the VF file handle in
       r3: run the file-thread GetFileInfo worker and fold its status into
       vfStatusToMask's 0/-1 mask (0 on success). */
    s32 status = ((s32 (*)(void))vfGetFileInfoAlarm)();
    return (-status | status) >> 31;
}

/* Forwards VFipf2_fopen()'s result to callers, keeping the zero case explicit. */
extern "C" s32 vfOpenFile(void) {
    /* Open a VF file: the path (r3) and C-style mode string (r4) reach VFipf2_fopen
       through a no-arg trampoline; its handle comes back in r3 and a failed open is
       normalized to 0. */
    s32 handle = ((s32 (*)(void))VFipf2_fopen)();
    if (handle == 0) {
        handle = 0;
    }
    return handle;
}

/* Tail-call thunk: forwards to vfFread with no arguments. */
/* Tail-call thunk: forward the caller's arguments and return value to vfFread. */ extern "C" void vfFreadThunk(void) {
    vfFread();
}

/* Seek the VF file in r3 to (offset r4, whence r5) by running the file-thread seek worker (which calls vfSeekFile) and fold its status into vfStatusToMask's 0/-1 mask (0 on success). */ extern "C" s32 vfSeekFileMasked(void) {
    // Returns an all-ones mask when the handler's result is nonzero, zero otherwise.
    s32 status = ((s32 (*)(void))vfFileAlarmSeekHandler)();
    return (-status | status) >> 31;
}

/* Find the first directory entry matching the wildcard path in r3 (attr mask r4, find-data buffer r5) by running findFirstFileByPath, and fold its status into vfStatusToMask's 0/-1 mask (0 on success). */ extern "C" s32 vfFindFirstFile(void) {
    // Returns an all-ones mask when the handler's result is nonzero, zero otherwise.
    s32 status = ((s32 (*)(void))findFirstFileByPath)();
    return (-status | status) >> 31;
}

/* Advance the directory search whose find-data buffer arrives in r3 by running the find-next worker (openFileByInfo on that buffer), and fold its status into vfStatusToMask's 0/-1 mask (0 while entries remain). */ extern "C" s32 vfFindNextFile(void) {
    // Returns an all-ones mask when the handler's result is nonzero, zero otherwise.
    s32 status = ((s32 (*)(void))vfFindNextFileHandler)();
    return (-status | status) >> 31;
}

extern "C" s32 initVfiP(s32, s32);
extern "C" s32 gVfInitialized;
extern "C" s32 gVfInitBusy;
extern "C" s32 gResMgrInitialized;
/* One-time init of the VF subsystem: clear the resource-manager state and run the VF file-system init unless already done; return 0 on success, -1 if busy or a step failed. */ extern "C" s32 initVfSystem(s32 flags) {
    /* Try to initialize required subsystems once, returning 0 on success or -1 on failure/busy. */
    s32 resStatus;
    s32 vfStatus;

    if (gVfInitBusy == 1) {
        return -1;
    }
    gVfInitBusy = 1;
    if (gResMgrInitialized == 0) {
        resStatus = ((s32 (*)(s32, s32))initResourceManager)(0, 0);
        gResMgrInitialized = resStatus == 0;
        if (resStatus != 0) {
            gVfInitBusy = 0;
            return -1;
        }
    }
    if (gVfInitialized == 0) {
        vfStatus = initVfiP(flags, 0);
        gVfInitialized = vfStatus == 0;
        if (vfStatus == -1) {
            gVfInitBusy = 0;
            return -1;
        }
    }
    gVfInitBusy = 0;
    return 0;
}

extern "C" void dispatchSecondStatusCallback(u32);
/* Install status callback handlers for the requested subsystem and return 0 on
 * success or -1 on failure; returns -2 for an unknown subsystem id. */
/* Registers the two callbacks that receive a subsystem's status notifications and points the SD-card driver at the dispatchers that forward them; returns 0 on success, -1 if the driver rejected the callbacks, and -2 for an unknown subsystem id. */ extern "C" s32 registerStatusCallbacks(s32 subsystemId, Unk800B7E18Callback callback0, Unk800B7E18Callback callback1) {
    s32 result;
    switch (subsystemId) {
    case 0:
        sStatusCallbacks[0] = callback0;
        sStatusCallbacks[1] = callback1;
        result = setSdCardStatusCallbacks((Unk800B7E18Callback)dispatchFirstStatusCallback, (Unk800B7E18Callback)dispatchSecondStatusCallback);
        break;
    default:
        return -2;
    }
    return -((u32)(-result | result) >> 31);
}

/* Dispatch a status byte to the first installed status callback (slot 0 of
 * the sStatusCallbacks table) when one has been registered. */
/* Dispatch a subsystem status byte to the first registered status callback (slot 0), if any. */ extern "C" void dispatchFirstStatusCallback(u32 status) {
    if (sStatusCallbacks[0]) sStatusCallbacks[0]((u8)status);
}

/* Dispatch a status byte to the second installed status callback (slot 1 of
 * the sStatusCallbacks table) when one has been registered. */
/* Dispatch a status byte to the second installed status callback (slot 1 of sStatusCallbacks) when one is registered. */ extern "C" void dispatchSecondStatusCallback(u32 status) {
    if (sStatusCallbacks[1] != 0)
        sStatusCallbacks[1]((u8)status);
}

#pragma dont_inline on
/* Unmount drive slot, then normalize the result status to -1, 0 or 1. */ extern "C" s32 checkCardUnmountFail(s8 slot) {
    /* Normalize the slot status to -1, 0, or 1. */
    s32 status = unmountDriveChecked(slot);
    s32 result;
    if (status == -1) {
        result = -1;
    } else if (status == 1) {
        result = 1;
    } else {
        s32 normalized = -status;
        normalized |= status;
        result = normalized >> 31;
    }
    return result;
}

/* pfk_get_task_id: store the current OSThread handle in *outTaskId, or return an error code (-2 if null, -3 if no current thread). */
/* Store the current OSThread handle in *outTaskId; -2 if null, -3 if no current thread. */ extern "C" s32 getCurrentTaskId(s32 *outTaskId) {
#define sErrInvalidParam sPrfile2GetTaskIdErr
#define sInfoFailedGetCurrentThread sFailedOSGetCurrentThread
    s32 currentThread;

    if (outTaskId == 0) {
        OSReport(sErrInvalidParam);
        return -2;
    }
    currentThread = (s32)OSGetCurrentThread();
    if (currentThread == 0) {
        OSReport(sInfoFailedGetCurrentThread);
        *outTaskId = 0;
        return -3;
    }
    *outTaskId = currentThread;
    return 0;
#undef sInfoFailedGetCurrentThread
#undef sErrInvalidParam
}

/* pfk_create_semaphore: validates {initial, total, &semOut} (reports "pfk_create_semaphore() Invalid Param" and returns 0 if bad), creates the OS semaphore with total permits, drains it to initial permits, and returns the handle. */ extern "C" s32 pfkCreateSemaphore(void *pParam) {
    /* Initialize the semaphore for a counter object and wait until its pending count is drained, returning the semaphore handle. */
    s32 drainCount;
    if (pParam == 0 || *(void **)((u8 *)pParam + 8) == 0 || *(u32 *)pParam > *(u32 *)((u8 *)pParam + 4)) {
        OSReport(sPrfile2CreateSemaphoreErr);
        return 0;
    }
    OSInitSemaphore(*(void **)((u8 *)pParam + 8), *(u32 *)((u8 *)pParam + 4));
    drainCount = (s32)(*(u32 *)((u8 *)pParam + 4) - *(u32 *)pParam);
    while (drainCount != 0) {
        OSWaitSemaphore(*(void **)((u8 *)pParam + 8));
        drainCount -= 1;
    }
    return *(s32 *)((u8 *)pParam + 8);
}

#pragma dont_inline reset
extern "C" const char sInvalidDeleteSemaphoreMsg[];
/* Validates and "deletes" a semaphore handle: a null handle is reported as an invalid parameter (returns -2), otherwise nothing needs releasing and it returns 0. */ extern "C" s32 pfkDeleteSemaphore(s32 semaphoreHandle) {
#define s_invalidDeleteSemaphoreMsg sInvalidDeleteSemaphoreMsg /* "prfile2:ERR pfk_delete_semaphore() Invalid Param\n" */
    /* Validate a semaphore handle before deleting it: report and fail with -2 when null. */
    if (semaphoreHandle == 0) {
        OSReport(s_invalidDeleteSemaphoreMsg);
        return -2;
    }
    return 0;
#undef s_invalidDeleteSemaphoreMsg
}

extern "C" void OSReport(const char *, ...);
extern "C" s32 OSWaitSemaphore(void *);
extern "C" s32 unmountDriveChecked(s8);
extern "C" const char sPrfile2GetTaskIdErr[];
extern "C" const char sFailedOSGetCurrentThread[];
extern "C" const char lbl_8031B24C[];
#pragma dont_inline
extern "C" s32 pfkGetSemaphore(s32 semaphore) {
#define s_invalidGetSemaphoreMsg lbl_8031B24C /* "prfile2:ERR pfk_get_semaphore() Invalid Param\n" */
    /* Acquire a semaphore handle, reporting and failing if it is null. */
    if (semaphore == 0) {
        OSReport(s_invalidGetSemaphoreMsg);
        return -2;
    }
    OSWaitSemaphore((void *)semaphore);
    return 0;
#undef s_invalidGetSemaphoreMsg
}

extern "C" s32 OSSignalSemaphore(void);
extern "C" const char lbl_8031B27C[];
#pragma dont_inline
/* RealName: unknown (rename_symbol unavailable). Signals a semaphore handle,
 * reporting an invalid-parameter error and returning -2 if the handle is null. */
extern "C" s32 pfkReleaseSemaphore(s32 semaphore) {
#define s_invalidReleaseSemaphoreMsg lbl_8031B27C /* "prfile2:ERR pfk_release_semaphore() Invalid Param\n" */
    if (semaphore == 0) {
        OSReport(s_invalidReleaseSemaphoreMsg);
        return -2;
    }
    OSSignalSemaphore();
    return 0;
#undef s_invalidReleaseSemaphoreMsg
}

#pragma push
#pragma small_data off
extern "C" s32 NANDGetType(char *);
extern "C" s32 NANDOpen(void *, void *, s32);
extern "C" s32 formatNandFatImage(void *);
extern "C" s32 fiPrepare(s32 fileId, void *fileState, s32 retryMode) {
    /* Open or prepare a NAND-backed file state: check NAND path/type, open if needed, optionally force retry, and store arg0 on success. */
    s32 result = NANDGetType((char *)&s_nandCurrentDir);
    if (result != 0)
        return result;

    if (*(s32 *)((u8 *)fileState + 0xE4) & 4)
        result = 0;
    else
        result = NANDOpen((u8 *)fileState + 4, (u8 *)fileState + 0x58, 3);

    if (retryMode != 0)
        result = -0xC;

    if (result == 0)
        goto success;
    if (result >= 0)
        goto done;

    switch (result) {
    case -0xC:
        goto retry;
    default:
        goto done;
    }

retry:
    result = formatNandFatImage(fileState);
    if (result != 0)
        goto done;
    *(s32 *)fileState = fileId;
    goto done;

success:
    *(s32 *)fileState = fileId;
    result = 0;
done:
    return result;
}

/* Formats a NAND-backed FAT image: writes the boot sector (plus the FS-info sector for FAT32), zeroes all remaining sectors, and closes/deletes the file on any write error. */ extern "C" s32 formatNandFatImage(void *fileState) {
    extern s32 NANDClose(void *); extern s32 NANDDelete(void *);
    extern s32 createOrOpenNandFile(void); extern s32 buildFATBootSector(void *,u8*,s32*,s32);
    extern s32 getFATTypeFromBootSector(void *,u32 *); extern void writeFSInfoSector(void *);
    u8 zeroSector[0x200] __attribute__((aligned(32))), bootSector[0x200] __attribute__((aligned(32))), fsInfoSector[0x200] __attribute__((aligned(32)));
    s32 fatType,result; u32 clusterCount,bytesRemaining;
    /* Initializes a NAND-backed FAT image for fileState: writes the boot sector (and
     * FS info sector for FAT32), then clears the rest of the file, closing and
     * deleting it on any write error. */
    if((result=createOrOpenNandFile())!=0)return result;
    vfMemset((const char*)bootSector,0,0x200); clusterCount=0;
    buildFATBootSector(fileState,bootSector,&fatType,0);
    if(fatType!=getFATTypeFromBootSector(bootSector,&clusterCount))buildFATBootSector(fileState,bootSector,&fatType,clusterCount);
    result=NANDWrite((u8*)fileState+0x58,bootSector,0x200);
    if(result<0){NANDClose((u8*)fileState+0x58);NANDDelete((u8*)fileState+4);return result;}
    bytesRemaining=*(u32*)((u8*)fileState+0x54)-0x200;
    if(fatType==2){
        writeFSInfoSector(fsInfoSector); result=NANDWrite((u8*)fileState+0x58,fsInfoSector,0x200);
        if(result<0){NANDClose((u8*)fileState+0x58);NANDDelete((u8*)fileState+4);return result;}
        bytesRemaining-=0x200;
    }
    vfMemset((const char*)zeroSector,0,0x200);
    while(bytesRemaining>=0x200){
        result=NANDWrite((u8*)fileState+0x58,zeroSector,0x200);
        if(result<0){NANDClose((u8*)fileState+0x58);NANDDelete((u8*)fileState+4);return result;}
        bytesRemaining-=0x200;
    }
    if(bytesRemaining!=0){
        result=NANDWrite((u8*)fileState+0x58,zeroSector,bytesRemaining);
        if(result<0){NANDClose((u8*)fileState+0x58);NANDDelete((u8*)fileState+4);return result;}
    }
    return 0;
}

#pragma push
#pragma global_optimizer off
// Creates/opens the NAND file for the path in arg0+0x4 and stores handle in arg0+0x58.
/* Creates/opens the NAND file for the path in arg0+0x4 and stores the handle in arg0+0x58. Walks the path component by component, creating each private directory along the way (NANDPrivateCreateDir), refusing paths over 0xC components, and updates arg0+0x58 with the opened file's type. */ extern "C" s32 createOrOpenNandFile(void *ctx, s32 arg1) {
    extern s32 NANDCreate(void*,s32,s32);
    extern s32 NANDGetType(void*);
    extern s32 NANDOpen(void*,void*,s32);
    extern s32 NANDPrivateCreateDir(void*,s32,s32);
    extern s32 vfMemset(void*,s32,s32);
    extern s32 strCmpBytes(void*,void*);
    extern s32 lbl_80559244;
    extern s32 lbl_80559240;
    u8 filePath[0x10];
    u16 part = 0;
    u8 *srcByte;
    u16 total = 0;
    s32 result;
    u8 *dstByte;

    if (*(u32*)((u8*)ctx + 0xE4) & 4) return 0;
    srcByte = (u8*)ctx + 4;
    vfMemset(filePath, 0, 0x10);
    dstByte = filePath;

loop:
    switch ((s8)*srcByte) {
    case '/':
        if (part == 0) {
            if (total == 0) {
                result = NANDGetType(&lbl_80559240);
                if (result) return result;
            }
            srcByte++;
            goto copy;
        }
        if ((s8)srcByte[1] == 0) {
            if (part > 0xC) return -20;
            result = NANDCreate(filePath, 0x30, 0);
            if (result == 0 || result == -6) {
                NANDOpen(filePath, (u8*)ctx + 0x58, 3);
                result = NANDGetType(&s_nandCurrentDir);
            }
            goto done;
        }
        if (part > 0xB) return -20;
        result = strCmpBytes(filePath, &lbl_80559244);
        if (result) result = NANDPrivateCreateDir(filePath, 0x30, 0);
        else result = 0;
        if (result == 0 || result == -6 || result == -1) {
            result = NANDGetType(filePath);
            if (result == 0) goto valid;
            return result;
        }
        return result;
valid:
        srcByte++;
        vfMemset(filePath, 0, 0x10);
        dstByte = filePath;
        part = 0;
        goto copy;
    case 0:
        if (part > 0xC) return -20;
        result = NANDCreate(filePath, 0x30, 0);
        if (result == 0 || result == -6) {
            NANDOpen(filePath, (u8*)ctx + 0x58, 3);
            result = NANDGetType(&s_nandCurrentDir);
        }
        goto done;
    default:
        break;
    }
copy:
    *dstByte++ = *srcByte++;
    part++;
    total++;
    goto loop;
done:
    return result;
}
#pragma pop
/* Parse a FAT boot sector (BPB): report the data-cluster count and return the FAT type (0 = FAT12, 1 = FAT16, 2 = FAT32). */ s32 getFATTypeFromBootSector(void *bootSector, u32 *clusterCountOut) {
    /* VFiPFAT_GetTypeFromBootSector: parse a FAT BPB, output its data-cluster count and
     * return the FAT type (0 = FAT12, 1 = FAT16, 2 = FAT32). */
    u8 *bpb = (u8 *)bootSector;
    u8 byteToSectorShift = 0;
    u8 clusterShift;
    u32 scan = 0x200;
    u32 field32;
    s32 rootDirValue;
    u16 rootDirSectors;
    u16 raw16;
    u16 swapped16;
    u16 fatSize16;
    u32 dataStartSector;
    s32 totalSectors16;
    u32 totalSectors;
    u32 dataSectors;
    u32 clusterCount;
    s32 fatType;
    while ((scan = (scan >> 1) & 0x7FFF) != 0) byteToSectorShift++;
    clusterShift = 0;
    scan = 1;
    while ((scan = (scan >> 1) & 0x7FFF) != 0) clusterShift++;
    if (((u32)(bpb + 0x11) & 1) != 0) {
        rootDirValue = bpb[0x11] | (bpb[0x12] << 8);
    } else {
        raw16 = *(u16 *)(bpb + 0x12);
        swapped16 = ((raw16 & 0xFF00) >> 8) | ((raw16 & 0xFF) << 8);
        rootDirValue = (s32)swapped16 << 5;
    }
    rootDirSectors = (u16)((rootDirValue + 0x1FF) >> byteToSectorShift);
    if (((u32)(bpb + 0x16) & 1) != 0) {
        fatSize16 = bpb[0x16] | (bpb[0x17] << 8);
    } else {
        raw16 = *(u16 *)(bpb + 0x16);
        swapped16 = ((raw16 & 0xFF00) >> 8) | ((raw16 & 0xFF) << 8);
        fatSize16 = swapped16;
    }
    if (fatSize16 == 0) {
        field32 = *(u32 *)(bpb + 0x24);
        {
            u32 low = __rlwinm(field32, 8, 8, 15);
            low = __rlwimi(low, field32, 24, 0, 7);
            u32 high = __rlwinm(field32, 24, 16, 23);
            high = __rlwimi(high, field32, 8, 24, 31);
            dataStartSector = low | high;
        }
    } else {
        dataStartSector = fatSize16;
    }
    dataStartSector = (dataStartSector << 1) + rootDirSectors + 1;
    if (((u32)(bpb + 0x13) & 1) != 0) {
        totalSectors16 = bpb[0x13] | (bpb[0x14] << 8);
    } else {
        raw16 = *(u16 *)(bpb + 0x14);
        swapped16 = ((raw16 & 0xFF00) >> 8) | ((raw16 & 0xFF) << 8);
        totalSectors16 = swapped16;
    }
    if (totalSectors16 == 0) {
        field32 = *(u32 *)(bpb + 0x20);
        {
            u32 low = __rlwinm(field32, 8, 8, 15);
            low = __rlwimi(low, field32, 24, 0, 7);
            u32 high = __rlwinm(field32, 24, 16, 23);
            high = __rlwimi(high, field32, 8, 24, 31);
            totalSectors = low | high;
        }
    } else {
        totalSectors = totalSectors16;
    }
    dataSectors = totalSectors - dataStartSector;
    *clusterCountOut = dataSectors;
    clusterCount = dataSectors >> clusterShift;
    if (clusterCount < 0xFF5) return 0;
    fatType = 2;
    do {
        if (clusterCount < 0xFFF5) {
            fatType = 1;
            break;
        }
    } while (0);
    return fatType;
}

extern "C" s32 writeFSInfoSector(u8 *fsInfo) {
    /* Lay out a fresh FAT32 FSInfo sector: zero the whole 0x200 bytes, then stamp
     * the "RRaA" lead signature at 0x000, the "rrAa" structure signature at 0x1E4,
     * the unknown (-1) free-cluster and next-free-cluster counts at 0x1E8/0x1EC and
     * the 0x55AA trailer at 0x1FE.  Each stamp falls back to byte stores when the
     * sector is not 4-byte aligned.  Always answers 0. */
    vfMemset((const char *)fsInfo, 0, 0x200);
    if ((u32)fsInfo & 3) {
        fsInfo[0] = 0x52; fsInfo[1] = 0x52; fsInfo[2] = 0x61; fsInfo[3] = 0x41;
    } else *(u32 *)fsInfo = 0x52526141;
    if (((u32)fsInfo + 0x1E4) & 3) {
        fsInfo[0x1E4] = 0x72; fsInfo[0x1E5] = 0x72; fsInfo[0x1E6] = 0x41; fsInfo[0x1E7] = 0x61;
    } else *(u32 *)(fsInfo + 0x1E4) = 0x72724161;
    if (((u32)fsInfo + 0x1E8) & 3) {
        fsInfo[0x1E8] = 0xFF; fsInfo[0x1E9] = 0xFF; fsInfo[0x1EA] = 0xFF; fsInfo[0x1EB] = 0xFF;
    } else *(u32 *)(fsInfo + 0x1E8) = 0xFFFFFFFF;
    if (((u32)fsInfo + 0x1EC) & 3) {
        fsInfo[0x1EC] = 0xFF; fsInfo[0x1ED] = 0xFF; fsInfo[0x1EE] = 0xFF; fsInfo[0x1EF] = 0xFF;
    } else *(u32 *)(fsInfo + 0x1EC) = 0xFFFFFFFF;
    if (((u32)fsInfo + 0x1FC) & 3) {
        fsInfo[0x1FC] = 0; fsInfo[0x1FD] = 0; fsInfo[0x1FE] = 0x55; fsInfo[0x1FF] = 0xAA;
    } else *(u32 *)(fsInfo + 0x1FC) = 0x55AA;
    return 0;
}

/* Builds a FAT12/16/32 boot sector in a 0x200-byte buffer.
 * Determines the FAT type from the data cluster count, computes the FAT size
 * in sectors, and fills in all standard boot sector fields. Returns 0. */
extern "C" s32 buildFATBootSector(void *fileState, u8 *bootSector, s32 *fatType, s32 clusterCount) {
    u32 dataSectors = clusterCount ? (u32)clusterCount : *(u32 *)((u8 *)fileState + 0x54) >> 9;
    u32 fatSize;
    s32 type, isAligned;

    if (dataSectors < 0xFF5) {
        type = 0;
        fatSize = (((dataSectors << 2) - dataSectors) >> 1);
        fatSize = (fatSize + 0x1FF) >> 9;
    } else if (dataSectors < 0xFFF5) {
        type = 1;
        fatSize = ((dataSectors << 1) + 0x1FF) >> 9;
    } else {
        type = 2;
        fatSize = ((dataSectors << 2) + 0x1FF) >> 9;
    }

    vfMemset((const char *)bootSector, 0, 0x200);

    bootSector[0] = 0xEB;
    bootSector[2] = 0x90;
    bootSector[0x1FE] = 0x55;
    bootSector[0x1FF] = 0xAA;
    if ((u32)(bootSector + 0x18) & 1) {
        bootSector[0x18] = 0x3F;
        bootSector[0x19] = 0;
    } else *(u16 *)(bootSector + 0x18) = 0x3F00;
    if ((u32)(bootSector + 0x1A) & 1) {
        bootSector[0x1A] = 0xFF;
        bootSector[0x1B] = 0;
    } else *(u16 *)(bootSector + 0x1A) = 0xFF00;
    if ((u32)(bootSector + 0xB) & 1) {
        bootSector[0xB] = 0;
        bootSector[0xC] = 2;
    } else *(u16 *)(bootSector + 0xC) = 2;
    bootSector[0xD] = 1;
    if ((u32)(bootSector + 0xE) & 1) {
        bootSector[0xE] = 1;
        bootSector[0xF] = 0;
    } else *(u16 *)(bootSector + 0xE) = 0x100;
    isAligned = (u32)(bootSector + 0x11) & 1;
    bootSector[0x10] = 2;
    if (isAligned) {
        bootSector[0x11] = 0x80;
        bootSector[0x12] = 0;
    } else *(u16 *)(bootSector + 0x12) = 0x8000;
    bootSector[0x15] = 0xF0;

    if (dataSectors < 0x10000) {
        if ((u32)(bootSector + 0x13) & 1) {
            bootSector[0x13] = dataSectors;
            bootSector[0x14] = dataSectors >> 8;
        } else *(u16 *)(bootSector + 0x14) = (u16)(((dataSectors & 0xFF) << 8) | ((dataSectors >> 8) & 0xFF));
        if ((u32)(bootSector + 0x20) & 3) {
            bootSector[0x20] = 0;
            bootSector[0x21] = 0;
            bootSector[0x22] = 0;
            bootSector[0x23] = 0;
        } else *(u32 *)(bootSector + 0x20) = 0;
    } else {
        if ((u32)(bootSector + 0x13) & 1) {
            bootSector[0x13] = 0;
            bootSector[0x14] = 0;
        } else *(u16 *)(bootSector + 0x14) = 0;
        if ((u32)(bootSector + 0x20) & 3) {
            bootSector[0x20] = dataSectors;
            bootSector[0x21] = dataSectors >> 8;
            bootSector[0x22] = dataSectors >> 16;
            bootSector[0x23] = dataSectors >> 24;
        } else {
            u32 low = __rlwinm(dataSectors, 8, 8, 15);
            low = __rlwimi(low, dataSectors, 24, 0, 7);
            u32 high = __rlwinm(dataSectors, 24, 16, 23);
            high = __rlwimi(high, dataSectors, 8, 24, 31);
            *(u32 *)(bootSector + 0x20) = low | high;
        }
    }

    if (type == 2) {
        if (isAligned) {
            bootSector[0x11] = 0;
            bootSector[0x12] = 0;
        } else *(u16 *)(bootSector + 0x12) = 0;
        if ((u32)(bootSector + 0x24) & 3) {
            bootSector[0x24] = fatSize;
            bootSector[0x25] = fatSize >> 8;
            bootSector[0x26] = fatSize >> 16;
            bootSector[0x27] = fatSize >> 24;
        } else {
            u32 low = __rlwinm(fatSize, 8, 8, 15);
            low = __rlwimi(low, fatSize, 24, 0, 7);
            u32 high = __rlwinm(fatSize, 24, 16, 23);
            high = __rlwimi(high, fatSize, 8, 24, 31);
            *(u32 *)(bootSector + 0x24) = low | high;
        }
        if ((u32)(bootSector + 0x28) & 1) {
            bootSector[0x28] = 0;
            bootSector[0x29] = 0;
        } else *(u16 *)(bootSector + 0x28) = 0;
        if ((u32)(bootSector + 0x2A) & 1) {
            bootSector[0x2A] = 0;
            bootSector[0x2B] = 0;
        } else *(u16 *)(bootSector + 0x2A) = 0;
        if ((u32)(bootSector + 0x2C) & 3) {
            bootSector[0x2C] = 2;
            bootSector[0x2D] = 0;
            bootSector[0x2E] = 0;
            bootSector[0x2F] = 0;
        } else *(u32 *)(bootSector + 0x2C) = 0x02000000;
        if ((u32)(bootSector + 0x30) & 1) {
            bootSector[0x30] = 1;
            bootSector[0x31] = 0;
        } else *(u16 *)(bootSector + 0x30) = 0x100;
        bootSector[0x41] = 0;
        bootSector[0x42] = 0x29;
        if ((u32)(bootSector + 0x43) & 3) {
            bootSector[0x43] = 0x34;
            bootSector[0x44] = 0x12;
            bootSector[0x45] = 0;
            bootSector[0x46] = 0;
        } else *(u32 *)(bootSector + 0x4C) = 0x34120000;
    } else {
        if (isAligned) {
            bootSector[0x11] = 0x80;
            bootSector[0x12] = 0;
        } else *(u16 *)(bootSector + 0x12) = 0x8000;
        if ((u32)(bootSector + 0x16) & 1) {
            bootSector[0x16] = fatSize;
            bootSector[0x17] = fatSize >> 8;
        } else *(u16 *)(bootSector + 0x16) = (u16)(((fatSize & 0xFF) << 8) | ((fatSize >> 8) & 0xFF));
        bootSector[0x25] = 0;
        bootSector[0x26] = 0x29;
        if ((u32)(bootSector + 0x27) & 3) {
            bootSector[0x27] = 0x34;
            bootSector[0x28] = 0x12;
            bootSector[0x29] = 0;
            bootSector[0x2A] = 0;
        } else *(u32 *)(bootSector + 0x30) = 0x34120000;
    }

    *fatType = type;
    return 0;
}

#pragma push
#pragma small_data off
#pragma pop
/* Start a NAND command entry: bring the NAND library up on first use (saving its
 * current directory with NANDGetCurrentDir), then mark the entry busy and notify its
 * listeners. Returns 0 on success, -0x14 for a null entry, -0x15 if NANDInit or
 * NANDGetCurrentDir fails. */
extern "C" s32 nandInitOnceAndSubmitEntry(s32 commandEntry) {
    if (!commandEntry) return -0x14;
    if (!s_nandInitialized) {
        if (NANDInit()) return -0x15;
        if (NANDGetCurrentDir((char *)&s_nandCurrentDir)) return -0x15;
        ++s_nandInitialized;
    }
    markEntryBusyAndNotify(commandEntry);
    return 0;
}

extern "C" s32 fiPrepare(s32, void *, s32);
extern "C" unsigned char sDeviceSlotTable[];
#pragma dont_inline on
/* Acquire a NAND file-state slot for a file handle, reusing an existing or free slot and marking it busy. */ extern "C" s32 NandAcquireFileSlot(s32 fileHandle) {
    /* NAND prfile2: acquire a file-state slot for fileHandle.  Reject a slot
     * already being opened, then prefer an existing unopened slot for the
     * handle, else a free one; open a new slot and mark it busy on success.
     * Errors: -20 bad handle, -21 slot busy, -22 no free slot.
     * (lbl_/fn_ names kept: rename_symbol unavailable for game symbols.) */
    #define NandSlots     sDeviceSlotTable
    #define NandSemaphore sNandSlotLock
    #define SLOT_STRIDE   0xF0
    #define SLOT_COUNT    0x17
    #define SLOT_KIND     0x04
    #define SLOT_FLAGS    0xE4
    #define SLOT_BUSY     2

    u8 *found;
    u16 i;
    u8 *cur;
    s32 result;
    u8 *entry;
    VFSemaphoreWait(NandSemaphore);
    if (fileHandle == 0) {
        VFSemaphoreSignal(NandSemaphore);
        return -20;
    }
    for (i = 0; i < SLOT_COUNT; i++) {
        cur = NandSlots + i * SLOT_STRIDE;
        if (*(u32 *)cur == (u32)fileHandle) { entry = cur; break; }
    }
    if (((i == SLOT_COUNT) ? -22 : 0) == 0) {
        if (*(s32 *)(entry + SLOT_FLAGS) & SLOT_BUSY) {
            VFSemaphoreSignal(NandSemaphore);
            return -21;
        }
    }
    for (i = 0; i < SLOT_COUNT; i++) {
        cur = NandSlots + i * SLOT_STRIDE;
        if (*(u32 *)cur == (u32)fileHandle && !(*(s32 *)(cur + SLOT_FLAGS) & SLOT_BUSY)) { found = cur; goto got; }
    }
    for (i = 0; i < SLOT_COUNT; i++) {
        cur = NandSlots + i * SLOT_STRIDE;
        if (*(s32 *)cur == 0 && *(s8 *)(cur + SLOT_KIND) != 0) { found = cur; goto got; }
    }
    found = 0;
got:
    if (found == 0) { VFSemaphoreSignal(NandSemaphore); return -22; }
    if (*(s32 *)found != 0) result = 0;
    else result = fiPrepare(fileHandle, found, 0);
    if (result == 0) *(s32 *)(found + SLOT_FLAGS) |= SLOT_BUSY;
    VFSemaphoreSignal(NandSemaphore);
    return result;

    #undef NandSlots
    #undef NandSemaphore
    #undef SLOT_STRIDE
    #undef SLOT_COUNT
    #undef SLOT_KIND
    #undef SLOT_FLAGS
    #undef SLOT_BUSY
}
#pragma dont_inline on
extern "C" s32 retryInitNandSlot(s32 fileId) {
    /* NAND prfile2: retry-initialize the slot for fileId. Lock the slot table,
     * find the matching slot, temporarily set its opening flag while calling
     * fiPrepare in retry mode, then clear the flag and unlock.
     * Errors: -20 bad handle / slot not found, -22 no matching slot. */
    #define NandSlots     sDeviceSlotTable
    #define NandSemaphore sNandSlotLock
    #define SLOT_STRIDE   0xF0
    #define SLOT_COUNT    0x17
    #define SLOT_FLAGS    0xE4
    #define SLOT_OPENING  4

    u16 slotIndex;
    u8 *slot;
    u8 *entry = 0;
    s32 result;
    s32 lookupResult;
    pfkGetSemaphore(NandSemaphore);
    if (fileId == 0) {
        pfkReleaseSemaphore(NandSemaphore);
        return -0x14;
    }
    for (slotIndex = 0; slotIndex < SLOT_COUNT; slotIndex++) {
        slot = (u8 *)NandSlots + slotIndex * SLOT_STRIDE;
        if (*(u32 *)slot == (u32)fileId) { entry = slot; break; }
    }
    lookupResult = slotIndex == SLOT_COUNT ? -0x16 : 0;
    if (lookupResult != 0) {
        pfkReleaseSemaphore(NandSemaphore);
        return -0x14;
    }
    *(s32 *)(entry + SLOT_FLAGS) |= SLOT_OPENING;
    result = fiPrepare(fileId, entry, 1);
    *(s32 *)(entry + SLOT_FLAGS) &= 0xFFFFFFFB;
    pfkReleaseSemaphore(NandSemaphore);
    return result;

    #undef NandSlots
    #undef NandSemaphore
    #undef SLOT_STRIDE
    #undef SLOT_COUNT
    #undef SLOT_FLAGS
    #undef SLOT_OPENING
}
#pragma dont_inline reset
/* Read blockCount 0x200-byte blocks of the NAND file tagged fileId, starting at block blockIndex, into dst under sNandSlotLock; stores the block count in *blocksRead on success. Returns -20 when fileId or dst is null, otherwise the status from prfile2ReadBlocks. */ extern "C" s32 prfile2ReadBlocksLocked(s32 fileId, s32 dst, s32 blockIndex, s32 blockCount, s32 *blocksRead, s32 unused) {
    /* Read NAND data with locking: validates args, performs operation, returns status. */
    s32 result;
    pfkGetSemaphore(sNandSlotLock);
    *blocksRead = 0;
    if (fileId == 0) {
        pfkReleaseSemaphore(sNandSlotLock);
        return -0x14;
    }
    if (dst == 0) {
        pfkReleaseSemaphore(sNandSlotLock);
        return -0x14;
    }
    result = prfile2ReadBlocks(blockCount, dst, blockIndex, 0x200, blocksRead, fileId);
    if (result != 0) {
        pfkReleaseSemaphore(sNandSlotLock);
        return result;
    }
    pfkReleaseSemaphore(sNandSlotLock);
    return 0;
}
#pragma dont_inline reset
extern "C" s32 NandSlot_writeSectors(s32, s32, s32, s32, s32 *, s32);
#pragma dont_inline on
/* Read/resolve NAND data with locking: validates args, performs operation, returns status. */
/* Write `count` 0x200-byte blocks from `data` at block `startBlock` into the open NAND slot `handle`, under sNandSlotLock; stores the block count in *outBytes. */ extern "C" s32 NandSlot_writeSectorsLocked(s32 handle, s32 data, s32 startBlock, s32 count, s32 *outBytes, s32 unused) {
    s32 result;
    pfkGetSemaphore(sNandSlotLock);
    *outBytes = 0;
    if (handle == 0) {
        pfkReleaseSemaphore(sNandSlotLock);
        return -0x14;
    }
    if (data == 0) {
        pfkReleaseSemaphore(sNandSlotLock);
        return -0x14;
    }
    result = NandSlot_writeSectors(count, data, startBlock, 0x200, outBytes, handle);
    if (result != 0) {
        pfkReleaseSemaphore(sNandSlotLock);
        return result;
    }
    pfkReleaseSemaphore(sNandSlotLock);
    return 0;
}

#pragma opt_common_subs off
#define NandSlots     sDeviceSlotTable
#define NandSemaphore sNandSlotLock
#define SLOT_STRIDE   0xf0
#define SLOT_COUNT    0x17
#define SLOT_ERROR    0xec
#define SLOT_FLAGS    0xe4
#define SLOT_BUSY     2
#define SLOT_HANDLE   0x58
/* Clear a NAND prfile2 slot's error and busy flags, then reset its handle:
 * get the file length, close it, reopen it for writing and seek back to the
 * end.  Fail with -20 for a null ID or missing slot, -22 if no slot matches;
 * on a NAND error store it in the slot's error field. */
extern "C" s32 resetNandFileHandle(s32 fileId)
{
  s32 result;
  s32 nandResult;
  u32 length;
  u16 i;
  u32 off;
  u32 slotId;
  u8 *slot;
  slot = 0;
  VFSemaphoreWait(NandSemaphore);
  if (fileId == 0)
  {
    VFSemaphoreSignal(NandSemaphore);
    return -20;
  }
  for (i = 0; i < SLOT_COUNT; i++)
  {
    off = i * SLOT_STRIDE;
    slotId = *((u32 *) (((u8 *) NandSlots) + off));
    if (slotId == ((u32) fileId))
    {
      *((u32 *) ((((u8 *) NandSlots) + off) + SLOT_ERROR)) = 0;
      break;
    }
  }

  result = (i == SLOT_COUNT) ? (-0x16) : (0);
  if (result == 0)
  {
    for (i = 0; i < SLOT_COUNT; i++)
    {
      NandFileSlot *fileSlot = &((NandFileSlot *) NandSlots)[i];
      if (fileSlot->id == ((u32) fileId))
      {
        slot = (u8 *) fileSlot;
        break;
      }
    }

    if ((i == SLOT_COUNT) ? (-0x16) : (0))
    {
      VFSemaphoreSignal(NandSemaphore);
      return -20;
    }
    *((u32 *) (slot + SLOT_FLAGS)) &= ~SLOT_BUSY;
    nandResult = NANDGetLengthAsync(slot + SLOT_HANDLE, &length);
    if (nandResult != 0)
    {
      result = nandResult;
      goto check;
    }
    nandResult = NANDClose(slot + SLOT_HANDLE);
    if (nandResult < 0)
    {
      result = nandResult;
      goto check;
    }
    nandResult = NANDOpen(slot + 4, slot + SLOT_HANDLE, 3);
    if (nandResult < 0)
    {
      result = nandResult;
      goto check;
    }
    nandResult = NANDSeek(slot + SLOT_HANDLE, length, 0);
    result = nandResult & (nandResult >> 31);
  check:
    if (result < 0)
    {
      for (i = 0; i < SLOT_COUNT; i++)
      {
        off = i * SLOT_STRIDE;
        slotId = *((u32 *) (((u8 *) NandSlots) + off));
        if (slotId == ((u32) fileId))
        {
          *((u32 *) ((((u8 *) NandSlots) + off) + SLOT_ERROR)) = result;
          break;
        }
      }
      VFSemaphoreSignal(NandSemaphore);
      return result;
    }
  }
  VFSemaphoreSignal(NandSemaphore);
  return result;
}
#undef NandSlots
#undef NandSemaphore
#undef SLOT_STRIDE
#undef SLOT_COUNT
#undef SLOT_ERROR
#undef SLOT_FLAGS
#undef SLOT_BUSY
#undef SLOT_HANDLE
#pragma opt_common_subs reset
extern "C" s32 NANDClose(void *);
#define NandSlots     sDeviceSlotTable
#define NandSemaphore sNandSlotLock
#define SLOT_STRIDE   0xf0
#define SLOT_COUNT    0x17
#define SLOT_HANDLE   0x58
/* Close an open NAND file by id: under the NAND semaphore, find the prfile2
 * slot whose id matches, close its handle, wipe the slot, and release it.
 * Returns -20 for a null id or a NAND close failure, -22 if no slot matched. */
extern "C" s32 nandCloseFile(s32 fileId) {
    u8 *slot;
    s32 nandCloseResult = 0;
    u16 slotIndex;

    VFSemaphoreWait(NandSemaphore);
    if (fileId == 0) {
        VFSemaphoreSignal(NandSemaphore);
        return -20;
    }

    for (slotIndex = 0; slotIndex < SLOT_COUNT; slotIndex++) {
        slot = (u8 *)NandSlots + slotIndex * SLOT_STRIDE;
        if (*(u32 *)slot == (u32)fileId) {
            nandCloseResult = NANDClose(slot + SLOT_HANDLE);
            vfMemset((const char *)slot, 0, SLOT_STRIDE);
            break;
        }
    }

    VFSemaphoreSignal(NandSemaphore);
    if (nandCloseResult != 0) {
        return -20;
    }
    return slotIndex == SLOT_COUNT ? -22 : 0;
}
#undef NandSlots
#undef NandSemaphore
#undef SLOT_STRIDE
#undef SLOT_COUNT
#undef SLOT_HANDLE

extern "C" u8 sDeviceSlotTable[];
extern "C" s32 getSlotDiskInfo(s32 deviceId, void *infoOut) {
    // Look up the device slot with id `deviceId` in sDeviceSlotTable (23 x 0xF0
    // records) and fill the caller's DiskInfo geometry from its +0x54 byte size.
    u16 index;
    u8 *entry;
    u8 *found = 0;
    u32 sectors;
    u32 groups;
    u8 *out = (u8 *)infoOut;

    pfkGetSemaphore(sNandSlotLock);
    if (deviceId == 0 || infoOut == 0) {
        pfkReleaseSemaphore(sNandSlotLock);
        return -0x14;
    }
    for (index = 0; index < 0x17; index++) {
        entry = (u8 *)sDeviceSlotTable + index * 0xF0;
        if (*(u32 *)entry == (u32)deviceId) {
            found = entry;
            break;
        }
    }
    if (index == 0x17 ? -0x16 : 0) {
        pfkReleaseSemaphore(sNandSlotLock);
        return -0x14;
    }
    struct DiskInfo {
        u32 total_sectors;
        u16 cylinders;
        u8 heads;
        u8 sectors_per_track;
        u16 bytes_per_sector;
        u32 media_attr;
        void *format_param;
    };
    struct DiskInfo *info = (struct DiskInfo *)infoOut;
    sectors = *(u32 *)(found + 0x54) >> 9;
    info->total_sectors = sectors;
    info->cylinders = ((sectors / 255) / 63) >> 9;
    info->heads = 0xFF;
    info->sectors_per_track = 0x3F;
    info->bytes_per_sector = 0x200;
    info->media_attr = 0;
    info->format_param = 0;
    pfkReleaseSemaphore(sNandSlotLock);
    return 0;
}

#pragma dont_inline reset

extern "C" u8 lbl_802F31F8[];
extern "C" s32 s_nandInitialized;
extern "C" s32 NANDInit(void);
extern "C" s32 NANDGetCurrentDir(char *);
extern "C" const char sPrfile2GetTaskIdErr[];
extern "C" const char sFailedOSGetCurrentThread[];
extern "C" s32 unmountDriveChecked(s8);
/* Construct a NAND device object: install the NAND ops table lbl_802F31F8 at +0 and store deviceParam at +4. */ extern "C" s32 initNandDevice(void *object, s32 deviceParam) {
    /* Construct an object: install vtable lbl_802F31F8 at +0 and store value at +4. */
    *(s32 *)((u8 *)object + 4) = deviceParam;
    *(u8 **)object = lbl_802F31F8;
    return 0;
}

#pragma push
#pragma opt_propagation off
extern "C" s32 fn_800B94EC(s32 arg0, s32 arg1) {
    u8 *base = (u8 *)s_nandCurrentDir;
    u8 *entries;
    u32 i;

    if ((u32)strLenBytes(arg0) >= 0x4C)
        return -0x14;
    if (lbl_8055DD28 == 0) {
        vfMemset((const char *)(base + 0x40), 0, 0x1590);
        u32 *control = (u32 *)(base + 0x15D0);
        lbl_8055DD28++;
        *(u32 *)(base + 0x15D0) = 1;
        control[1] = 1;
        control[2] = (u32)(base + 0x15DC);
        sNandSlotLock = pfkCreateSemaphore(control);
        if (sNandSlotLock == 0)
            return -0x15;
    }

    entries = base + 0x40;
    for (i = 0; i < 0x17; i++) {
        u32 off = (u32)(u16)i * 0xF0;
        u8 *entry = entries + off;
        if (strCmpBytes(entry + 4, (u8 *)arg0) == 0)
            return 0;
        if (*(s32 *)entry == 0) {
            strCopyBytes((char *)(entry + 4), (char *)arg0);
            *(s32 *)(entry + 0x54) = arg1;
            break;
        }
    }
    return ((u16)i == 0x17) ? -0x16 : 0;
}
#pragma pop
/* One entry of the prfile2 file-state table: 0x17 slots of 0xF0 bytes at
 * sDeviceSlotTable (the table inside the prfile2 control block at s_nandCurrentDir,
 * which fn_800B94EC clears and puts its semaphore on).  Each slot holds one
 * NAND file opened to carry a FAT image, tagged with the file handle that
 * owns it; the table is walked by handle under the sNandSlotLock semaphore. */
struct PF2FileSlot {
    u32 fileId;      /* 0x00 handle of the file owning the slot, 0 when free */
    char path[0x50]; /* 0x04 NAND path of the image file */
    u32 fileLength;  /* 0x54 length of the image file in bytes */
    u8 handle[0x8C]; /* 0x58 NAND handle of the open file */
    u32 flags;       /* 0xE4 slot flags: 2 = in use, 4 = being opened */
    u32 padE8;       /* 0xE8 */
    s32 error;       /* 0xEC error the last operation on this slot left */
};
#define PF2_FILE_SLOTS   sDeviceSlotTable
#define PF2_SLOT_AT(off) ((struct PF2FileSlot *)(sDeviceSlotTable + (off)))
#define PF2_SLOT_SIZE    0xF0
#define PF2_SLOT_COUNT   0x17

/* prfile2: leave err in the error field of the slot that holds `key`. */
static inline void fn800B960CSetSlotError(u32 key, s32 err) {
    u16 j;
    for (j = 0; j < PF2_SLOT_COUNT; j++) {
        u32 offset = j * PF2_SLOT_SIZE;
        if (PF2_SLOT_AT(offset)->fileId == key) {
            PF2_SLOT_AT(offset)->error = err;
            break;
        }
    }
}
extern "C" s32 prfile2ReadBlocks(s32 blockCount, s32 dst, s32 blockIndex, s32 blockSize, s32 *blocksRead, s32 fileId) {
    /* prfile2: read blockCount blocks of blockSize bytes out of the NAND image file
     * held open in the file-state slot tagged fileId, starting at block blockIndex,
     * into the buffer at dst.  The slot's NAND handle is seeked to the start
     * position unless NANDGetLengthAsync reports it already sits there, and the
     * data is carried through a 0x200-byte aligned temporary because NAND reads
     * want whole blocks.  A request running past the end of the file still fills
     * dst with the bytes that are there and answers -22; a NAND error is left in
     * the slot's error field and returned as it is.  Answers 0 with blockCount in
     * *blocksRead on success, or -20 when no slot holds fileId. */
    #define PF2_BUF_SIZE 0x200 /* the aligned temporary every block goes through */

    s32 status;
    u32 slotOffset;
    u16 slotIndex;
    u32 fileLength;
    u32 readPos;
    u32 bytesToRead;
    u32 currentPos;
    s32 nandResult;
    u32 bytesRemaining;
    u32 bytesRead;
    struct PF2FileSlot *slot;
    unsigned char buf[PF2_BUF_SIZE] __attribute__((aligned(32)));

    slot = 0;
    for (slotIndex = 0; slotIndex < PF2_SLOT_COUNT; slotIndex++) {
        slotOffset = slotIndex * PF2_SLOT_SIZE;
        if (PF2_SLOT_AT(slotOffset)->fileId == (u32)fileId) {
            slot = PF2_SLOT_AT(slotOffset);
            break;
        }
    }
    if (slotIndex == PF2_SLOT_COUNT) {
        status = -0x16; /* no slot holds this file */
    } else {
        status = 0;
    }
    if (status != 0) {
        return -0x14;
    }

    bytesToRead = blockCount * blockSize;
    fileLength = slot->fileLength;
    readPos = blockIndex * blockSize;

    if (NANDGetLengthAsync(&slot->handle[0], &currentPos) != 0 || currentPos != readPos) {
        nandResult = NANDSeek(&slot->handle[0], readPos, 0);
    } else {
        nandResult = 0;
    }
    if (nandResult < 0) goto fail;

    if (readPos + bytesToRead > fileLength) {
        /* past the end of the file: give back what it has, and say so */
        bytesRemaining = fileLength - readPos;
        bytesRead = 0;
        while (bytesRemaining >= PF2_BUF_SIZE) {
            nandResult = NANDRead(&slot->handle[0], buf, PF2_BUF_SIZE);
            if (nandResult < 0) return -0x16;
            VFipf_memcpy((u8 *)dst + bytesRead, buf, nandResult);
            bytesRead += nandResult;
            bytesRemaining -= nandResult;
        }
        if (bytesRemaining != 0) {
            nandResult = NANDRead(&slot->handle[0], buf, bytesRemaining);
            if (nandResult < 0) return -0x16;
            VFipf_memcpy((u8 *)dst + bytesRead, buf, nandResult);
        }
        return -0x16;
    }

    bytesRead = 0;
    while (bytesToRead >= PF2_BUF_SIZE) {
        nandResult = NANDRead(&slot->handle[0], buf, PF2_BUF_SIZE);
        if (nandResult < 0) {
            fn800B960CSetSlotError((u32)fileId, nandResult);
            return nandResult;
        }
        VFipf_memcpy((u8 *)dst + bytesRead, buf, nandResult);
        bytesRead += nandResult;
        bytesToRead -= nandResult;
    }
    if (bytesToRead != 0) {
        nandResult = NANDRead(&slot->handle[0], buf, bytesToRead);
        if (nandResult < 0) {
            fn800B960CSetSlotError((u32)fileId, nandResult);
            return nandResult;
        }
        VFipf_memcpy((u8 *)dst + bytesRead, buf, nandResult);
    }
    *blocksRead = blockCount;
    return 0;

fail:
    fn800B960CSetSlotError((u32)fileId, nandResult);
    return nandResult;

    #undef PF2_BUF_SIZE
}

extern "C" s32 NandSlot_writeSectors(s32 count, s32 data, s32 startBlock, s32 blockSize, s32 *outCount, s32 handle) {
    /* Write count*blockSize bytes from data into the open NAND file slot with
     * id handle at byte startBlock*blockSize, buffering through an aligned
     * 0x200-byte temp.  On success stores count to *outCount and returns 0; on
     * failure records the NAND error in the slot's error field (+0xEC) and
     * returns a negative status. */
    s32 status;
    u32 slotOffset;
    u16 slotIndex;
    u32 fileLength;
    u32 writePos;
    u32 bytesToWrite;
    u32 currentPos;
    s32 nandResult;
    u32 bytesRemaining;
    u32 bytesWritten;
    unsigned char *slot;
    unsigned char buf[0x200] __attribute__((aligned(32)));

    slot = 0;
    for (slotIndex = 0; slotIndex < 0x17; slotIndex++) {
        slotOffset = slotIndex * 0xF0;
        if (*(u32 *)(sDeviceSlotTable + slotOffset) == (u32)handle) {
            slot = sDeviceSlotTable + slotOffset;
            break;
        }
    }
    if (slotIndex == 0x17) {
        status = -0x16;
    } else {
        status = 0;
    }
    if (status != 0) {
        return -0x14;
    }

    bytesToWrite = count * blockSize;
    fileLength = *(u32 *)(slot + 0x54);
    writePos = startBlock * blockSize;

    if (NANDGetLengthAsync(slot + 0x58, &currentPos) != 0 || currentPos != writePos) {
        nandResult = NANDSeek(slot + 0x58, writePos, 0);
    } else {
        nandResult = 0;
    }
    if (nandResult < 0) goto fail;

    if (writePos + bytesToWrite > fileLength) {
        bytesRemaining = fileLength - writePos;
        bytesWritten = 0;
        while (bytesRemaining >= 0x200) {
            VFipf_memcpy(buf, (u8 *)data + bytesWritten, 0x200);
            nandResult = NANDWrite(slot + 0x58, buf, 0x200);
            if (nandResult < 0) return -0x16;
            bytesRemaining -= nandResult;
            bytesWritten += nandResult;
        }
        if (bytesRemaining != 0) {
            VFipf_memcpy(buf, (u8 *)data + bytesWritten, bytesRemaining);
            NANDWrite(slot + 0x58, buf, bytesRemaining);
        }
        return -0x16;
    }

    bytesWritten = 0;
    while (bytesToWrite >= 0x200) {
        VFipf_memcpy(buf, (u8 *)data + bytesWritten, 0x200);
        nandResult = NANDWrite(slot + 0x58, buf, 0x200);
        if (nandResult < 0) {
            u32 offset;
            u16 j;
            for (j = 0; j < 0x17; j++) {
                offset = j * 0xF0;
                if (*(u32 *)(sDeviceSlotTable + offset) == (u32)handle) {
                    *(s32 *)(sDeviceSlotTable + offset + 0xEC) = nandResult;
                    break;
                }
            }
            return nandResult;
        }
        bytesToWrite -= nandResult;
        bytesWritten += nandResult;
    }
    if (bytesToWrite != 0) {
        VFipf_memcpy(buf, (u8 *)data + bytesWritten, bytesToWrite);
        nandResult = NANDWrite(slot + 0x58, buf, bytesToWrite);
        if (nandResult < 0) {
            u32 offset;
            u16 j;
            for (j = 0; j < 0x17; j++) {
                offset = j * 0xF0;
                if (*(u32 *)(sDeviceSlotTable + offset) == (u32)handle) {
                    *(s32 *)(sDeviceSlotTable + offset + 0xEC) = nandResult;
                    break;
                }
            }
            return nandResult;
        }
    }
    *outCount = count;
    return 0;

fail:
    {
        u32 offset;
        u16 j;
        for (j = 0; j < 0x17; j++) {
            offset = j * 0xF0;
            if (*(u32 *)(sDeviceSlotTable + offset) == (u32)handle) {
                *(s32 *)(sDeviceSlotTable + offset + 0xEC) = nandResult;
                break;
            }
        }
    }
    return nandResult;
}

extern "C" s32 sdRegisterIntrCallback(s32 *, s32, s32 *);
extern "C" u8 querySdStatusByte(s32, u8 *, s32);
extern "C" s32 sdIntrEvent2Callback(s32);
extern "C" s32 sdIntrEventId;
extern "C" const char strFailedToRegistIntrHandlerInter[];
/* Callback invoked for status bit 1: (re)registers the interrupt handler if needed,
 * lazily reads and stores a state byte, performs cleanup and user notification, then marks ready. */
/* SD interrupt handler for status bit 1: registers the event-2 handler, reads a pending status byte, marks the entry busy, notifies the user status callback, then marks the driver ready. */ extern "C" s32 sdIntrEvent1Callback(s32 status) {
    u8 stateByte;

    if ((status & 1) != 1)
        return 0;

    if (*(volatile s32 *)((u8 *)VFiPFSD_state + 8) != 0) {
        sdIntrEventId = 2;
        if (sdRegisterIntrCallback((s32 *)*(volatile s32 *)((u8 *)VFiPFSD_state + 8),
                        (s32)sdIntrEvent2Callback, &sdIntrEventId) != 0)
            OSReport(strFailedToRegistIntrHandlerInter);
    }

    if (*(volatile s32 *)((u8 *)VFiPFSD_state + 0xC) != 0) {
        if (*(volatile s8 *)((u8 *)VFiPFSD_state + 0x14) == 0 &&
            (*querySdStatusByte)(*(volatile s32 *)((u8 *)VFiPFSD_state + 0xC), &stateByte, 1) == 1)
            *(volatile u8 *)((u8 *)VFiPFSD_state + 0x14) = stateByte;

        {
            u8 *state = VFiPFSD_state;
            markEntryBusyAndNotify(*(volatile s32 *)(state + 0xC));
            if (*(volatile s8 *)(state + 0x14) != 0 && sdCardStatusCallback1 != 0)
                ((void (*)(s8))sdCardStatusCallback1)(*(volatile s8 *)(state + 0x14));
        }
    }

    *(volatile s32 *)((u8 *)VFiPFSD_state + 0x10) = 1;
    return 0;
}

extern "C" const char strFailedToRegistIntrHandlerRemoval[];
#pragma dont_inline on
/* SD card-removal interrupt callback (status bit 1): clears the ready flag, re-registers the inter-event handler, caches a pending status byte, clears the busy entry and notifies the user removal callback. */ extern "C" s32 sdIntrEvent2Callback(s32 status) {
    u8 statusByte;

    /* Handle a specific control/event flag: clear state, run pending callback work, and
       optionally deliver a received byte to the registered handler. */
    if ((status & 2) != 2)
        return 0;

    *(volatile s32 *)(VFiPFSD_state + 0x10) = 0;

    if (*(volatile s32 *)(VFiPFSD_state + 8) != 0) {
        sdIntrEventId = 1;
        if (sdRegisterIntrCallback((s32 *)*(volatile s32 *)(VFiPFSD_state + 8), (s32)sdIntrEvent1Callback, &sdIntrEventId) != 0)
            OSReport(strFailedToRegistIntrHandlerRemoval);
    }

    if (*(volatile s32 *)(VFiPFSD_state + 0xC) != 0) {
        if (*(volatile s8 *)(VFiPFSD_state + 0x14) == 0 &&
            (*querySdStatusByte)(*(volatile s32 *)(VFiPFSD_state + 0xC), &statusByte, 1) == 1)
            *(volatile u8 *)(VFiPFSD_state + 0x14) = statusByte;
        clearEntryBusyAndNotify((void *)*(volatile s32 *)(VFiPFSD_state + 0xC));
        if (*(volatile s8 *)(VFiPFSD_state + 0x14) != 0 && sdCardStatusCallback2 != 0)
            ((void (*)(s8))sdCardStatusCallback2)(*(volatile s8 *)(VFiPFSD_state + 0x14));
    }

    return 0;
}

extern "C" u8 lbl_80407320[];
extern "C" s32 IPC_initHeap(void);
extern "C" void closeSdCardDevice(void *);
extern "C" s32 probeSdCard(s32);
#pragma push
#pragma opt_propagation off
/* Lazily open the storage device and register an interrupt callback for the
   given device id: zero id -> 1, a conflicting id -> 0xB, setup failure -> 0x15. */
/* Lazily opens the storage device and registers an interrupt callback for the given device id: zero id -> 1, a conflicting id -> 0xB, setup failure -> 0x15, success -> 0. */ extern "C" s32 openStorageDevice(u32 deviceId) {
    u32 zero = 0;
    void *device;
    s32 status;
    s32 result;
    const char *errorMessages = strFailedToRegistIntrHandlerInter;
    if (deviceId == zero) {
        result = 1;
    } else if (*(volatile u32 *)VFiPFSD_state & 1) {
        OSReport(errorMessages + 0x7C);
        if (deviceId != *(volatile u32 *)(VFiPFSD_state + 0xC)) {
            result = 0xB;
        } else {
            result = 0;
        }
    } else {
        if (!(*(volatile u32 *)VFiPFSD_state & 4)) {
            *(s32 *)(VFiPFSD_state + 4) = 0x200;
            vfMemset((const char *)lbl_80407320, 0, 0x28);
            if (IPC_initHeap() != 0) {
                OSReport(errorMessages + 0xBC);
                return 0x15;
            }
            if (probeSdCard(0) == 0) *(s32 *)(VFiPFSD_state + 0x10) = 1;
            device = lbl_80407320;
            status = openSdCardDevice(0, &device);
            if (status != 0) {
                OSReport(errorMessages + 0xF4, status);
                return 0x15;
            }
            if (*(s32 *)(VFiPFSD_state + 0x10) != 0) {
                sdIntrEventId = 2;
                status = sdRegisterIntrCallback((s32 *)device, (s32)sdIntrEvent2Callback, &sdIntrEventId);
                if (status != 0) {
                    OSReport(errorMessages + 0x130, status);
                    closeSdCardDevice(device);
                    return 0x15;
                }
            } else {
                sdIntrEventId = 1;
                status = sdRegisterIntrCallback((s32 *)device, (s32)sdIntrEvent1Callback, &sdIntrEventId);
                if (status != 0) {
                    OSReport(errorMessages + 0x130, status);
                    closeSdCardDevice(device);
                    return 0x15;
                }
            }
            *(void * volatile *)(VFiPFSD_state + 8) = device;
            *(volatile u32 *)VFiPFSD_state |= 4;
        }
        *(volatile u32 *)(VFiPFSD_state + 0xC) = deviceId;
        *(volatile u32 *)VFiPFSD_state |= 1;
        result = 0;
    }
    return result;
}
#pragma pop
/* Initialize/query an IOS device state with retries and a sequence of control
 * commands, returning 0 on success or a status/error code on failure. */
extern "C" s32 initSdCardDevice(s32 doInit) {
    s32 ioctlValue;
    s32 ioctlBuffer[4];
    s16 ioctlShortValue;
    s32 ioctlResult;
    u32 retryCount;
    const char *logBase = strFailedToRegistIntrHandlerInter;

    if (doInit == 0)
        return 1;
    if (*(s32 *)(VFiPFSD_state + 0x10) == 0)
        return 6;
    if (*(u32 *)VFiPFSD_state & 2) {
        OSReport(logBase + 0x174);
        return 0;
    }
    retryCount = 0;
    do {
        ioctlResult = setupSdCard(*(void **)(VFiPFSD_state + 8));
        if (ioctlResult == 0)
            break;
        OSReport(logBase + 0x1A4, ioctlResult);
        retryCount++;
    } while (retryCount < 5);
    if (retryCount == 5)
        return 0x15;
    ioctlValue = 0;
    if (fn_800BBEA4(*(IosDevice **)(VFiPFSD_state + 8), 0x29, &ioctlValue, 4) != 0) {
        OSReport(logBase + 0x1E4);
        return 0x15;
    }
    vfMemset((const char *)ioctlBuffer, 0, 0x10);
    if (fn_800BBEA4(*(IosDevice **)(VFiPFSD_state + 8), 0xA, ioctlBuffer, 0x10) != 0) {
        OSReport(logBase + 0x214);
        return 0x15;
    }
    ioctlShortValue = 0;
    if (fn_800BBEA4(*(IosDevice **)(VFiPFSD_state + 8), 3, (s32 *)&ioctlShortValue, 2) != 0) {
        OSReport(logBase + 0x244);
        return 0x15;
    }
    *(u32 *)VFiPFSD_state |= 2;
    return 0;
}

#pragma dont_inline reset
/* Validate the device handle: 1 for a null handle, otherwise 0 if the device-ready flag at +0x10 is set, or 6 (not ready) if it is clear. */ extern "C" s32 vfCheckSdReady(s32 deviceHandle) {
    /* Validate the device handle: 1 for a null handle, otherwise 0 if the
       device-ready flag at +0x10 is set, or 6 (not ready) if it is clear. */
    if (deviceHandle == 0) return 1;
    s32 readyFlag = *(s32 *)((u8 *)VFiPFSD_state + 0x10);
    return readyFlag ? 0 : 6;
}
#pragma push
#pragma small_data off
extern "C" u8 huffmanLengthMasks[];
extern "C" u32 bitMasks[];
/* Validate the handle, destination buffer and output pointer, then read
 * `count` sectors of the device's sector size starting at `lba` into `addr`
 * via VFiPFSD_lread (which also reports the sectors done through `outPtr`). */
/* Validate the device handle, buffer and output pointer, then read sectorCount device-size sectors from startSector into bufferAddr via VFiPFSD_lread. */ extern "C" s32 vfsDeviceRead(s32 deviceHandle, s32 bufferAddr, s32 startSector, s32 sectorCount, s32 outSectorsPtr) {
    s32 outCheck;
    s32 sectorSize;
    outCheck = outSectorsPtr;
    if (deviceHandle == 0 || bufferAddr == 0 || outCheck == 0) {
        return 1;
    }
    sectorSize = *(s32 *)(VFiPFSD_state + 4);
    return VFiPFSD_lread(sectorCount, bufferAddr, startSector, sectorSize, (s32 *)outSectorsPtr);
}

extern "C" s32 VFiPFSD_readSectors(void *, s32, s32, s32, s32 *);
/* VF device read entry for the SD card: reject a null handle, buffer or output
   pointer with 1, then read `count` sectors of the card's sector size starting
   at `lba` into `addr`; VFiPFSD_readSectors reports the sectors done through
   `outPtr` and returns the status. */
extern "C" s32 vfsSdDeviceRead(s32 handle, s32 addr, s32 lba, s32 count, s32 outPtr) {
    s32 sectorSize;

    if (handle == 0 || addr == 0 || outPtr == 0) return 1;
    sectorSize = *(s32 *)(VFiPFSD_state + 4);
    return VFiPFSD_readSectors((void *)count, addr, lba, sectorSize, (s32 *)outPtr);
}

/* Clear the device's "initialized" flag (bit 1) in the global SD/IOS state block for a valid handle; a null handle is rejected with 1. */ extern "C" s32 vfSdClearInitFlag(s32 deviceHandle) {
    u32 stateFlags;

    /* Clear the device's "initialized" flag (bit 1) in the global SD/IOS state
     * block for a valid handle; a null handle is rejected with 1. */
    if (deviceHandle == 0) {
        return 1;
    }
    stateFlags = *(volatile u32 *)VFiPFSD_state;
    if (stateFlags & 2) {
        *(volatile s32 *)VFiPFSD_state &= 0xFFFFFFFD;
    }
    return 0;
}

/* Clears SD/device state flags and resets related fields in the global state block. */
/* Releases an SD card device: validates the handle, clears the driver's initialized and attached flags, then resets the stored device id and card status byte. */ extern "C" s32 detachSdCardDevice(s32 handle) {
    u32 flags;
    if (handle == 0) return 1;
    flags = *(volatile u32 *)VFiPFSD_state;
    if (flags & 2) *(volatile u32 *)VFiPFSD_state &= 0xFFFFFFFD;
    (void)*(volatile u32 *)VFiPFSD_state;
    flags = *(volatile u32 *)VFiPFSD_state;
    *(volatile u32 *)VFiPFSD_state = flags & ~1U;
    *(volatile u32 *)((u8 *)VFiPFSD_state + 0xC) = 0;
    *(volatile u8 *)((u8 *)VFiPFSD_state + 0x14) = 0;
    return 0;
}

extern "C" s32 getSdCardCapacity(u32 *, u16 *);
/* Query SD card state and capacity into the caller's info block: check the driver's
 * ready flag, read the card status word, require a present, healthy and initialized
 * card, then fetch capacity/geometry; returns 0 on success or an error/status code. */
extern "C" s32 getSdCardInfo(s32 driveIndex, u32 *info) {
    u32 statusFlags;
    s32 result;
    const char *logBase = strFailedToRegistIntrHandlerInter;

    if (driveIndex == 0 || info == 0)
        return 1;
    if ((*(u32 *)VFiPFSD_state & 2) == 0)
        return 0xF;

    result = readSdCardStatus(*(void **)(VFiPFSD_state + 8), &statusFlags);
    if (result != 0) {
        OSReport(logBase + 0x278, result);
        return 0x15;
    }
    if ((statusFlags & 1) == 0) {
        OSReport(logBase + 0x2A8);
        return 6;
    }
    if (statusFlags & 2) {
        OSReport(logBase + 0x2E0);
        return 6;
    }
    if ((statusFlags & 0x10000) == 0) {
        OSReport(logBase + 0x314);
        return 0x15;
    }

    info[3] = 4;
    if (statusFlags & 4)
        info[3] |= 1;
    result = getSdCardCapacity(info, (u16 *)((u8 *)info + 8));
    if (result != 0) {
        OSReport(logBase + 0x354);
        return 0x15;
    }
    *(u16 *)((u8 *)info + 4) = 0;
    *((u8 *)info + 6) = 0;
    *((u8 *)info + 7) = 0;
    info[4] = 0;
    return 0;
}

extern "C" u8 lbl_802F3218[];
/* Construct an SD device object: install the SD ops table lbl_802F3218 at +0 and store deviceParam at +4. */ extern "C" s32 initSdDevice(void *obj, s32 deviceParam) {
    /* Initialise this object: store the given parameter at +0x4 and install its vtable (lbl_802F3218) at +0x0. */
    *(s32 *)((u8 *)obj + 4) = deviceParam;
    *(u8 **)obj = lbl_802F3218;
    return 0;
}

/* Installs the two subsystem status callbacks (sdCardStatusCallback1/2) and reports success. */ extern "C" s32 setSdCardStatusCallbacks(Unk800B7E18Callback callback0, Unk800B7E18Callback callback1) {
    #define sStatusCallback0 sdCardStatusCallback1
    #define sStatusCallback1 sdCardStatusCallback2
    /* Install the two subsystem status callbacks and report success. */
    sStatusCallback0 = callback0;
    sStatusCallback1 = callback1;
    #undef sStatusCallback0
    #undef sStatusCallback1
    return 0;
}

/* If the SD card is active (state flag bit 0), read one pending status byte via querySdStatusByte and cache it at +0x14; if the notify-pending flag at +0x10 is set, mark the card entry busy and notify listeners, returning 1 (card status changed), else 0. */ extern "C" s32 pollSdCardStatus(void) {
    /* If active, read a pending status byte once, then close/ack the handle when requested. */
    u8 statusByte;
    if (*(u32*)VFiPFSD_state & 1) {
        if (*(s8*)(VFiPFSD_state + 0x14) == 0 &&
            (*querySdStatusByte)(*(s32*)(VFiPFSD_state + 0xC), &statusByte, 1) == 1) {
            VFiPFSD_state[0x14] = statusByte;
        }
        if (*(s32*)(VFiPFSD_state + 0x10) != 0) {
            markEntryBusyAndNotify(*(s32*)(VFiPFSD_state + 0xC));
            return 1;
        }
        return 0;
    }
    return 0;
}

#pragma dont_inline on
/* Collect status bytes for up to maxCount SD-card records whose id matches cardId, writing them to outBytes. */ extern "C" u8 querySdStatusByte(s32 cardId, u8 *outBytes, s32 maxCount) {
    u8 *groupBase;
    u32 i;
    u8 count;
    u8 *out;
    u8 *record;
    u8 j;

    if (outBytes == 0 || maxCount == 0)
        return 0;

    record = (u8 *)resourceManagerState + 0x61C;
    groupBase = (u8 *)vfManagerBlock;
    out = outBytes;
    count = 0;
    for (i = 0; i < 0x1A; i++, record += 0x28) {
        if (isRecordFlag2Set((u32 *)record) != 0 &&
            *(u32 *)(record + 4) == (u32)cardId) {
            u8 *group = groupBase + 0xA0;
            for (j = 0; j < 0x1A; j++, group += 0x1FC8) {
                if (*(u32 *)(group + 0x1FBC) == (u32)record) {
                    count++;
                    *out++ = *(u8 *)(group + 0x1F8E);
                    if ((u32)count == (u32)maxCount)
                        break;
                }
            }
        }
        if ((u32)count == (u32)maxCount)
            break;
    }
    return count;
}

/* Completion callback for an asynchronous SD-card IOS ioctl: report/complete
 * the command's result, clear the one-request busy flag, call the user callback
 * and free the request block. */
/* IOS_IoctlAsync completion callback for SD ioctl 7: report the result (card status on success), clear the one-request busy flag, call the user callback and free the request blocks. */ extern "C" s32 sdCommandAsyncComplete(s32 result, void *request) {
    #define SDCB_HEAP       sdLibHeap    /* SD library heap */
    #define SDCB_BUSY       sdCardBusy    /* "one request at a time" flag */
    #define SDCB_STATUS     sdCardStatus    /* status word: 0x10000 once the card was set up */
    #define SDCB_MSG        sdCardMessages
    #define SDCB_RESET_MSG  lbl_8031B878
    #define SDCB_CMD_READ   0x12
    #define SDCB_CMD_WRITE  0x19

    u8 *req = (u8 *)request;
    s32 command = *(s32 *)(req + 0x0C);
    switch (command) {
    case 4: /* card status / insertion check */
        if (result != 0) {
            /* result 0xC0200000: an SDHC card was inserted but is not supported */
            if ((u32)(result + 0x3F000000) == 0x20) {
                OSReport(SDCB_MSG, result);
            } else {
                OSReport(SDCB_RESET_MSG, result);
            }
            *(s32 *)(*(u8 **)(req + 8) + 0x10) = 0;
        } else {
            u8 *device = *(u8 **)(req + 8);
            if (device != 0) {
                *(s32 *)(device + 0x10) = *(s32 *)(*(u8 **)(req + 0x14));
                SDCB_STATUS = 0x10000;
                *(s32 *)(*(u8 **)(req + 8) + 0x24) = 2;
            }
        }
        SDCB_BUSY = 0;
        break;
    case SDCB_CMD_WRITE:
    case 0x26:
    case SDCB_CMD_READ:
        SDCB_BUSY = 0;
        break;
    default:
        break;
    }
    if (*(s32 *)req != 0 && (u32)result != 0xC2100000U) {
        ((void (*)(s32, s32))*(s32 *)req)(result, *(s32 *)(req + 4));
    }
    if (*(void **)(req + 0x18) != 0) {
        iosFree(SDCB_HEAP, *(void **)(req + 0x18));
    }
    iosFree(SDCB_HEAP, req);
    return result;

    #undef SDCB_HEAP
    #undef SDCB_BUSY
    #undef SDCB_STATUS
    #undef SDCB_MSG
    #undef SDCB_RESET_MSG
    #undef SDCB_CMD_READ
    #undef SDCB_CMD_WRITE
}

#pragma dont_inline reset

extern "C" s32 readSdCardSync(s32,s32,s32,s32);
extern "C" s32 readSdCardSyncAlt(s32,s32,s32,s32);
extern "C" u8 lbl_80407360[];
extern "C" s32 fn_800BA49C(s32 countv, s32 addr, s32 lba, s32 size, s32 *out) {
    const char *str = strFailedToRegistIntrHandlerInter;
    u32 count = (u32)countv;
    s32 total, off, r;
    u32 i;
    if (!(*(u32 *)VFiPFSD_state & 2)) {
        *out = 0;
        return 0xF;
    }
    total = count * size;
    if (total == 0) {
        *out = 0;
        return 1;
    }
    off = lba * size;
    *out = -1;
    if ((addr & 0x1F) == 0) {
        if (*(s32 *)(VFiPFSD_state + 0x10) == 0) {
            *out = 0;
            return 6;
        }
        if (count == 1) {
            r = readSdCardSync(*(s32 *)(VFiPFSD_state + 8), off, addr, total);
            if (r != 0) {
                OSReport(str + 0x398, r);
                *out = 0;
                return 0x15;
            }
        } else {
            r = readSdCardSyncAlt(*(s32 *)(VFiPFSD_state + 8), off, addr, total);
            if (r != 0) {
                OSReport(str + 0x3E0, r);
                *out = 0;
                return 0x15;
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            if (*(s32 *)(VFiPFSD_state + 0x10) == 0) {
                if (i != 0) {
                    *out = i;
                    return 0;
                }
                *out = 0;
                return 6;
            }
            r = readSdCardSync(*(s32 *)(VFiPFSD_state + 8), off, (s32)lbl_80407360, size);
            if (r != 0) {
                OSReport(str + 0x428, r);
                if (i != 0) {
                    *out = i;
                    return 0;
                }
                *out = 0;
                return 0x15;
            }
            VFipf_memcpy((void *)addr, lbl_80407360, size);
            addr += size;
            off += size;
        }
    }
    *out = count;
    return 0;
}

extern "C" s32 writeSdCardSync(s32, s32, s32, s32);
extern "C" s32 writeSdCardSyncMulti(s32, s32, s32, s32);
/* SD card read helper: reads count sectors of given size from lba into addr (or via temp buffer if unaligned), returning status and count read in out. */
extern "C" s32 VFiPFSD_readSectors(void *count, s32 addr, s32 lba, s32 size, s32 *sectorsDone) {
    /* Read `countp` sectors of `size` bytes from `lba` into `addr`, returning status and bytes/blocks read in `out`. */
    const char *str = strFailedToRegistIntrHandlerInter;
    u32 sectorCount = (u32)count;
    s32 totalBytes, byteOffset, result;
    u32 i;
    if (!(*(u32 *)VFiPFSD_state & 2)) {
        *sectorsDone = 0;
        return 0xF;
    }
    totalBytes = sectorCount * size;
    if (totalBytes == 0) {
        *sectorsDone = 0;
        return 1;
    }
    byteOffset = lba * size;
    *sectorsDone = -1;
    if ((addr & 0x1F) == 0) {
        if (*(s32 *)(VFiPFSD_state + 0x10) == 0) {
            *sectorsDone = 0;
            return 6;
        }
        if (sectorCount == 1) {
            result = writeSdCardSync(*(s32 *)(VFiPFSD_state + 8), byteOffset, addr, totalBytes);
            if (result != 0) {
                OSReport(str + 0x470, result);
                *sectorsDone = 0;
                return 0x15;
            }
        } else {
            result = writeSdCardSyncMulti(*(s32 *)(VFiPFSD_state + 8), byteOffset, addr, totalBytes);
            if (result != 0) {
                OSReport(str + 0x4B8, result);
                *sectorsDone = 0;
                return 0x15;
            }
        }
    } else {
        for (i = 0; i < sectorCount; i++) {
            if (*(s32 *)(VFiPFSD_state + 0x10) == 0) {
                if (i != 0) {
                    *sectorsDone = i;
                    return 0;
                }
                *sectorsDone = 0;
                return 6;
            }
            VFipf_memcpy(lbl_80407360, (void *)addr, size);
            result = writeSdCardSync(*(s32 *)(VFiPFSD_state + 8), byteOffset, (s32)lbl_80407360, size);
            if (result != 0) {
                OSReport(str + 0x500, result);
                if (i != 0) {
                    *sectorsDone = i;
                    return 0;
                }
                *sectorsDone = 0;
                return 0x15;
            }
            addr += size;
            byteOffset += size;
        }
    }
    *sectorsDone = sectorCount;
    return 0;
}

struct IosDevice;
extern "C" s32 fn_800BBEA4(IosDevice *, s32, s32 *, s32);
extern "C" const char lbl_8031B7F8[];
#pragma scheduling on
extern "C" s32 getSdCardCapacity(u32 *outSize, u16 *outBlockSize) {
    u32 info[4];
    u32 word0;
    u32 one;
    s32 word1;
    u16 shift;
    u16 clamp;
    u16 factor;
    u16 exponent;
    u16 scale;
    u16 multiplier;
    register u32 mantissa;
    u32 size;
    s32 result;

    vfMemset((const char *)info, 0, 0x10);
    result = fn_800BBEA4((IosDevice *)M2C_FIELD(VFiPFSD_state, void **, 8), 9, (s32 *)info, 0x10);
    if (result != 0) {
        OSReport(lbl_8031B7F8);
        return 0x15;
    }

    word0 = info[1];
    one = 1;
    word1 = info[2];
    factor = 1 << (((word0 >> 7) & 7) + 2);
    exponent = (word1 >> 8) & 0xF;
    mantissa = ((word1 & 3) << 10) | (word0 >> 22);
    mantissa += 1;
    size = mantissa * factor;

    scale = (9 <= exponent) ? exponent : 9;
    if (scale <= 0xB) {
        clamp = scale;
    } else {
        clamp = 0xB;
    }
    shift = clamp - 9;
    multiplier = 1 << shift;
    *outSize = size * multiplier;
    *outBlockSize = 0x200;
    return 0;
}
#pragma scheduling reset
/* The IOS SD module's host-controller register ioctls: ioctl 1 writes a register
   and ioctl 2 reads one (the answer lands in the library's scratch buffer
   sdIoctlBuffer).  Both take the 0x18 byte block the library allocated at
   sdHostRegIoctlBuf.  The game's own report strings name the two helpers
   ISD_SetHCRegister and ISD_GetHCRegister (sdCardMessages +0xC4 and +0x60). */
#define SD_IOCTL_SET_HC_REG 1
#define SD_IOCTL_GET_HC_REG 2

struct SDHostRegIoctl {
    s32 reg;         /* 0x00 the host-controller register to touch, e.g. 0x28 */
    u8  pad04[8];
    s32 field0C;     /* 0x0C what the access is; the only caller passes 1 */
    s32 value;       /* 0x10 value to write (a read returns it in sdIoctlBuffer) */
    s32 pad14;
};

extern "C" s32 getSdHostControllerRegister(void *device, s32 reg, s32 *value, s32 arg3) {
    const char *logStrings = sdCardMessages;
    s32 result;

    /* Read one SD host-controller register through the IOS SD module's ioctl 2:
     * the shared parameter block gets the register at +0x00, arg3 at +0x0C and a
     * zero value at +0x10; on success the 4-byte answer is returned via value.
     * Returns 0, or 0xC1000000 (IPC_E_FAIL) when the SD library was never
     * initialised, value is NULL, or IOS failed; every failure ends in the
     * "%s: exit rc is 0x%X" report. */
    if (sdLibHeap < 0) { /* the SD library's heap: not initialised */
        result = (s32)0xC1000000;
    } else {
        ((SDHostRegIoctl *)sdHostRegIoctlBuf)->reg = reg;
        ((SDHostRegIoctl *)sdHostRegIoctlBuf)->field0C = arg3;
        ((SDHostRegIoctl *)sdHostRegIoctlBuf)->value = 0;
        if (value != 0) {
            result = IOS_Ioctl(*(s32 *)device, SD_IOCTL_GET_HC_REG, sdHostRegIoctlBuf, 0x18, sdIoctlBuffer, 4);
            if (result != 0) {
                OSReport(logStrings + 0x74); /* "Read HC Register Failed" */
                result = (s32)0xC1000000;
            } else {
                *value = *sdIoctlBuffer;
            }
        } else {
            OSReport(logStrings + 0x90); /* "Read HC Register NULL ptr" */
            result = (s32)0xC1000000;
        }
    }
    if (result != 0) {
        OSReport(logStrings + 0xAC, logStrings + 0x60, result); /* "%s: exit rc is 0x%X" / "ISD_GetHCRegister" */
    }
    return result;
}

/* ISD_SetHCRegister - the name this function's own report prints (sdCardMessages +
 * 0xC4).  Writes one SD host-controller register through the IOS SD module's
 * ioctl 1: "device" is the IosDevice whose IOS handle (+0x00) the ioctl goes to,
 * and the library's shared parameter block gets the register at +0x00, arg3 at
 * +0x0C and the value to write - taken from *value - at +0x10.  Returns 0, or
 * 0xC1000000 (IPC_E_FAIL) when the SD library was never initialised, value is
 * NULL, or IOS failed; every failure ends in the "%s: exit rc is 0x%X" report.
 * SDCard_SetBusWidth read-modify-writes register 0x28 with it to switch the bus width. */
extern "C" s32 setSdHostControllerRegister(void *device, s32 reg, s32 *value, s32 accessKind) {
    const char *logStrings = sdCardMessages;
    s32 result;
    if (sdLibHeap < 0) { /* the SD library's heap: not initialised */
        result = (s32)0xC1000000;
    } else {
        ((SDHostRegIoctl *)sdHostRegIoctlBuf)->reg = reg;
        ((SDHostRegIoctl *)sdHostRegIoctlBuf)->field0C = accessKind;
        if (value != 0) {
            ((SDHostRegIoctl *)sdHostRegIoctlBuf)->value = *value;
            result = IOS_Ioctl(*(s32 *)device, SD_IOCTL_SET_HC_REG, sdHostRegIoctlBuf, 0x18, 0, 0);
            if (result != 0) {
                OSReport(logStrings + 0xD8); /* "Write HC Register Failed" */
                result = (s32)0xC1000000;
            }
        } else {
            OSReport(logStrings + 0xF4); /* "Write HC Register NULL ptr" */
            result = (s32)0xC1000000;
        }
    }
    if (result != 0) {
        OSReport(logStrings + 0xAC, logStrings + 0xC4, result); /* "%s: exit rc is 0x%X" / "ISD_SetHCRegister" */
    }
    return result;
}

/* Read a 4-byte status word from the IOS SD module (ioctl 0xB) into the shared buffer and copy it to outValue; the shared sdCardMutex/sdCardBusy pair serializes access. Returns 0 on success or IPC_E_FAIL (0xC1000000) when the library is uninitialised, outValue is NULL, the card is busy or the ioctl fails. */ extern "C" s32 readSdCardStatus(void *iosDevice, u32 *outValue) {
    /* Issues IOS ioctl 0xB to read a 4-byte value into the shared buffer, serializing access with the shared mutex/busy flag. */
    const char *logStrings = sdCardMessages;
    s32 result = (s32)0xC1000000;

    if (sdLibHeap >= 0 && outValue != 0) {
        OSLockMutex(sdCardMutex);
        if (sdCardBusy != 0) {
            OSUnlockMutex(sdCardMutex);
        } else {
            sdCardBusy = 1;
            OSUnlockMutex(sdCardMutex);
            result = IOS_Ioctl(*(s32 *)iosDevice, 0xB, 0, 0, sdIoctlBuffer, 4);
            if (result != 0) {
                OSReport(logStrings + 0x124);
                sdCardBusy = 0;
            } else {
                *outValue = *sdIoctlBuffer;
                sdCardBusy = 0;
            }
        }
    }

    if (result != 0) {
        OSReport(logStrings + 0xAC, logStrings + 0x110, result);
    }
    return result;
}

/* Probe the SD card for slot `slot`: open its IOS device, read the card status
 * word, run the setup sequence when the card is not ready yet, then close the
 * device again. Returns 0 when the card is ready (status bit 0x10000), or
 * -0x33 when the SD library is uninitialised or the device cannot be opened. */
extern "C" s32 probeSdCard(s32 slot) {
    /* Local 0x28-byte device context: IOS handle at +0x00, card status word at
     * +0x10, device state at +0x24 (filled in by openSdCardDevice). */
    u8 contextBuffer[0x28];
    void *context = contextBuffer;
    u32 cardStatus;
    s32 result = -0x33;
    if (sdLibHeap >= 0 && openSdCardDevice(slot, &context) == 0) {
        if (readSdCardStatus(context, &cardStatus) == 0) {
            if (cardStatus & 0x10000) {
                result = 0;  /* card already set up */
            } else {
                result = setupSdCard(context);
                if (sdCardStatus == 0x10000) result = 0;
            }
        }
        /* Close the IOS device: state 0, close the handle, mark it closed. */
        void *closeContext = context;
        *(s32 *)((u8 *)closeContext + 0x24) = 0;
        IOS_Close(*(s32 *)closeContext);
        *(s32 *)closeContext = -1;
    }
    return result;
}

extern "C" s32 readSdCardBlocks(s32,s32,s32,s32,s32,s32);
extern "C" s32 openSdCardDevice(s32, void**);
extern "C" s32 readSdCardStatus(void*, u32*);
extern "C" s32 setupSdCard(void*);
extern "C" s32 IOS_Close(s32);
extern "C" u8 querySdStatusByte(s32,u8*,s32);
extern "C" void markEntryBusyAndNotify(s32);
extern "C" s32 sdLibHeap;
extern "C" u32 sdCardStatus;
extern "C" u8 VFiPFSD_state[];
/* Synchronous SD-card read: read "length" bytes at byte "offset" from the
 * opened "device" into "buffer", with no callback so the transfer is waited on. */
/* Synchronous SD-card read: read length bytes at byte offset from the opened device into buffer, no callback so the transfer is waited on. */ extern "C" s32 readSdCardSync(s32 device, s32 offset, s32 buffer, s32 length) {
    return readSdCardBlocks(device, offset, buffer, length, 0, 0);
}

extern "C" s32 sdCardBusy;
extern "C" s32 *sdIoctlBuffer;
extern "C" s32 sdIoctlScratch;
extern "C" void *sdHostRegIoctlBuf;
extern "C" u8 sdCardMutex[0x18];
extern "C" const char sdCardMessages[];
extern "C" s32 runSdCardCommand(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 SDCard_SetBusWidth(void *, s32, s32);
extern "C" s32 IOS_Ioctl(s32, s32, void *, s32, void *, s32);
extern "C" void DCFlushRange(void *, u32);
extern "C" s32 SDCard_writeBlocks(s32,s32,s32,s32,s32,s32);
/* Synchronous SD-card write: issue the write transfer with no completion
 * callback, so SDCard_writeBlocks waits for the card to finish before returning. */
/* Synchronous SD-card write: send "length" bytes of "buffer" to byte "offset" of the opened "device" with no completion callback, so the transfer is waited on; twin of readSdCardSync. */ extern "C" s32 writeSdCardSync(s32 device, s32 offset, s32 buffer, s32 length) {
    return SDCard_writeBlocks(device, offset, buffer, length, 0, 0);
}

/* Synchronous SD-card read (second copy of readSdCardSync): read `length` bytes at
 * byte `offset` from the opened `device` into `buffer`, no callback so it blocks. */
extern "C" s32 readSdCardSyncAlt(s32 device, s32 offset, s32 buffer, s32 length) {
    return readSdCardBlocks(device, offset, buffer, length, 0, 0);
}

/* Synchronous SD-card write: write "length" bytes from "buffer" at byte
 * "offset" to the opened "device", with no callback so the transfer is waited on. */
/* Synchronous SD-card write of "length" bytes from "buffer" at byte "offset" of the opened "device": the same blocking transfer as writeSdCardSync, kept as a separate entry the multi-sector path calls. */ extern "C" s32 writeSdCardSyncMulti(s32 device, s32 offset, s32 buffer, s32 length) {
    return SDCard_writeBlocks(device, offset, buffer, length, 0, 0);
}

extern "C" s32 sdCommandIoctlv(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

struct IosDevice {
    s32 fd;             /* 0x00 the IOS handle of the opened card */
    u8 pad[0xC];
    s32 field10;        /* 0x10 the argument card commands carry (card address) */
    u8 pad2[0xC];
    u32 offset_limit;   /* 0x20 highest byte offset accepted; 0 = no limit */
    u32 state;          /* 0x24 0 closed, 1 card set up, 2 a raw command ran: set up again */
};

struct SdRequest {
    u32 flags;          /* 0x00 */
    void *drv;          /* 0x04 driver/context object */
    u8 pad8[0xE - 0x8];
    s16 state;          /* 0x0E request state */
    u8 pad10[0x14 - 0x10];
    s32 unk14;          /* 0x14 */
    u8 pad18[0x2C - 0x18];
    void *cbData;       /* 0x2C */
};

/* The SD module takes one MMC/SD command per request through its ioctl 7
   (runSdCardCommand and sdCommandIoctlv build that request block).  The read path
   readSdCardBlocks sends 7, 0x10 and 0x12; its write twin SDCard_writeBlocks sends 0x19. */
#define SD_BLOCK_SIZE       0x200 /* one card block, and the alignment of a transfer */
#define SD_CMD_SEND_CSD     7     /* MMC SEND_CSD */
#define SD_CMD_SET_BLOCKLEN 0x10  /* MMC SET_BLOCKLEN: SD_BLOCK_SIZE byte blocks */
#define SD_CMD_READ         0x12  /* MMC READ_MULTIPLE_BLOCK */
#define SD_CMD_WRITE        0x19  /* MMC WRITE_MULTIPLE_BLOCK */

/* The 0x24 byte request block ioctl 7 takes: one card command, how the SD
   module is to run it and, for a command that moves data, which data.  The
   0x40 byte allocation is what the module reads past 0x24 for. */
struct SDCmdBlock {
    s32 command;     /* 0x00 the MMC/SD command to run */
    s32 type;        /* 0x04 how it is run: callers pass 3, and 0 for 0x40 */
    s32 responseKind; /* 0x08 2 for the 16 byte CSD answer, 1 or 3 otherwise */
    s32 argument;    /* 0x0C the command's argument (card address, block length, ...) */
    s32 count;       /* 0x10 blocks of data */
    s32 blockSize;   /* 0x14 size of one block of data */
    s32 buffer;      /* 0x18 the data itself */
    s32 writeFlag;   /* 0x1C 1: the card reads "buffer" (a write to the card) */
    s32 field20;     /* 0x20 */
};

/* The 0x1c byte block sdCommandAsyncComplete is called back with when a request was left
   running: what to report, what to copy out and what to free. */
struct SDCmdRequest {
    s32 callback;    /* 0x00 called with (result, callbackArg) */
    s32 callbackArg; /* 0x04 */
    s32 field8;      /* 0x08 the device block, used by the status command 4 */
    s32 command;     /* 0x0C the command that was run */
    s32 flag10;      /* 0x10 1, not read back */
    s32 response;    /* 0x14 where the caller wants the card's response */
    SDCmdBlock *cmd; /* 0x18 the request block, freed once the card is done */
};

/*
 * readSdCardBlocks - read "length" bytes of the SD card opened in "device" starting
 * at the byte "offset".  Both have to be whole numbers of the card's 0x200 byte
 * blocks.  With no "callback" IOS runs the read and this waits for it; with a
 * callback the request is left running and the callback (given "callbackArg")
 * reports the result.  A card a raw command left unconfigured (state 2) is set
 * up first: its CSD is read (command 7), it is switched to 0x200 byte blocks
 * (command 0x10) and to a 4 bit bus (SDCard_SetBusWidth).
 *
 * "dev" is an IosDevice: the IOS handle at 0x00, the argument its commands
 * carry at 0x10, an offset limit at 0x20 (0: none) and the state at 0x24.
 * sdLibHeap is the SD library's heap (>= 0 once it was initialised),
 * sdCardMutex its mutex and sdCardBusy the "one request at a time" flag -
 * cleared when the request ends, which for a callback request is when the
 * callback runs.  sdIoctlBuffer and sdIoctlScratch are its ioctl scratch buffers.
 * sdCardMessages is the base of the library's message strings; the second
 * argument of the "%s: ..." reports is the reporting function's name, here at
 * +0x398 (its write twin fn_800BB81C uses the one at +0x438).
 */
/* Read whole 0x200-byte blocks from an open SD card into buffer, optionally completing asynchronously via callback; set up an unconfigured card first (read CSD, set block size and 4-bit bus). */ extern "C" s32 readSdCardBlocks(s32 device, s32 offset, s32 buffer, s32 length, s32 callback, s32 callbackArg) {
const char *messages=sdCardMessages;
u32 blockSize=0x200; /* size of one block of the transfer */
if((u32)length<=0x200)blockSize=(u32)length;
u32 blocks=(u32)length>>9;
s32 result, blockLenOut[4], csdOut[4]; void* dev=(void*)device;
if(sdLibHeap<0) result=(s32)0xC1000000; /* the SD library was not initialised */
else if((u32)length!=blockSize*blocks){OSReport(messages+0x3B0,messages+0x398,(u32)length);result=-4;} /* not whole blocks */
else if((u32)offset!=((u32)offset&0xFFFFFE00)){OSReport(messages+0x3C8,messages+0x398,offset);result=-4;} /* not block aligned */
else if((*(u32*)((u8*)dev+0x20)!=0)&&((u32)offset>*(u32*)((u8*)dev+0x20))){OSReport(messages+0x3E0,messages+0x398,offset);result=-4;} /* past the card */
else if(*(s32*)((u8*)dev+0x24)==0){OSReport(messages+0x3FC,messages+0x398);result=(s32)0xC1000000;} /* the card is closed */
else {
OSLockMutex(sdCardMutex);
if(sdCardBusy!=0){OSUnlockMutex(sdCardMutex);result=(s32)0xC1000000;} /* another request is on the card */
else {
sdCardBusy=1; OSUnlockMutex(sdCardMutex);
if(*(u32*)((u8*)dev+0x24)==2){ /* set the card up before reading */
result=runSdCardCommand(*(s32*)dev,7,3,2,*(s32*)((u8*)dev+0x10),0,0,0,0,(s32)csdOut,0,0);
if(result!=0) OSReport(messages+0x338,result);
else {
*(s32*)((u8*)dev+0x24)=1;
result=runSdCardCommand(*(s32*)dev,0x10,3,1,0x200,0,0,0,0,(s32)blockLenOut,0,0);
if(result!=0) OSReport(messages+0x358,messages+0x234,result);
else {
result=((s32(*)(void*,s32))SDCard_SetBusWidth)(dev,4); /* 4 bit bus */
if(result!=0) OSReport(messages+0x358,messages+0x234,result);
else {
 s32 fd=*(volatile s32*)dev; *sdIoctlBuffer=1; s32 ioctlRes=IOS_Ioctl(fd,6,sdIoctlBuffer,4,0,0); if(ioctlRes!=0){OSReport(messages+0x148);ioctlRes=(s32)0xC1000000;} result=ioctlRes; if(ioctlRes!=0){OSReport(messages+0x358,messages+0x234,ioctlRes);} /* tell the SD module (ioctl 6) the card setup changed */
}
}
}
if(result!=0){sdCardBusy=0;goto done;}
}
DCInvalidateRange((void*)buffer,(u32)length);
result=sdCommandIoctlv(*(s32*)dev,0x12,3,1,offset,buffer,blocks,blockSize,1,sdIoctlScratch,callback,callbackArg); /* MMC READ_MULTIPLE_BLOCK */
if(result!=0){OSReport(messages+0x418,messages+0x398,result);sdCardBusy=0;}
if(callback==0)sdCardBusy=0; /* waited for it: the card is free again */
}
}
done:
return result;
}

/*
 * SDCard_writeBlocks - write "length" bytes of "buffer" to the SD card opened in
 * "device" starting at the byte "offset".  Both have to be whole numbers of
 * the card's 0x200 byte blocks.  With no "callback" IOS runs the write and
 * this waits for it; with a callback the request is left running and the
 * callback (given "callbackArg") reports the result.  The buffer's dirty cache
 * lines are flushed before the card reads them, and a card a raw command left
 * unconfigured (state 2) is set up first, exactly as the read path does it.
 *
 * This is the write twin of fn_800BB4E0: same IosDevice block, same SD library
 * mutex sdCardMutex and "one request at a time" flag sdCardBusy, same
 * message strings sdCardMessages - only the MMC command (0x19
 * WRITE_MULTIPLE_BLOCK), the cache operation and the name the reports print
 * (messages+0x438) differ.
 */
extern "C" s32 SDCard_writeBlocks(s32 device, s32 offset, s32 buffer, s32 length, s32 callback, s32 callbackArg) {
const char *messages=sdCardMessages;
u32 blockSize=0x200; /* size of one block of the transfer */
if((u32)length<=0x200)blockSize=(u32)length;
u32 blocks=(u32)length>>9;
s32 result, blockLenOut[4], csdOut[4]; IosDevice* dev=(IosDevice*)device;
if(sdLibHeap<0) result=(s32)0xC1000000; /* the SD library was not initialised */
else if((u32)length!=blockSize*blocks){OSReport(messages+0x3B0,messages+0x438,(u32)length);result=-4;} /* not whole blocks */
else if((u32)offset!=((u32)offset&0xFFFFFE00)){OSReport(messages+0x454,messages+0x438,offset);result=-4;} /* not block aligned */
else if((dev->offset_limit!=0)&&((u32)offset>dev->offset_limit)){OSReport(messages+0x3E0,messages+0x438,offset);result=-4;} /* past the card */
else if(dev->state==0){OSReport(messages+0x3FC,messages+0x438);result=(s32)0xC1000000;} /* the card is closed */
else {
OSLockMutex(sdCardMutex);
if(sdCardBusy!=0){OSUnlockMutex(sdCardMutex);result=(s32)0xC1000000;} /* another request is on the card */
else {
sdCardBusy=1; OSUnlockMutex(sdCardMutex);
if(dev->state==2){ /* set the card up before writing */
result=runSdCardCommand(dev->fd,SD_CMD_SEND_CSD,3,2,dev->field10,0,0,0,0,(s32)csdOut,0,0);
if(result!=0) OSReport(messages+0x338,result);
else {
dev->state=1;
result=runSdCardCommand(dev->fd,SD_CMD_SET_BLOCKLEN,3,1,SD_BLOCK_SIZE,0,0,0,0,(s32)blockLenOut,0,0);
if(result!=0) OSReport(messages+0x358,messages+0x234,result);
else {
result=((s32(*)(void*,s32))SDCard_SetBusWidth)(dev,4); /* 4 bit bus */
if(result!=0) OSReport(messages+0x358,messages+0x234,result);
else {
 s32 fd=*(volatile s32*)dev; *sdIoctlBuffer=1; s32 ioctlRes=IOS_Ioctl(fd,6,sdIoctlBuffer,4,0,0); if(ioctlRes!=0){OSReport(messages+0x148);ioctlRes=(s32)0xC1000000;} result=ioctlRes; if(ioctlRes!=0){OSReport(messages+0x358,messages+0x234,ioctlRes);} /* tell the SD module (ioctl 6) the card setup changed */
}
}
}
if(result!=0){sdCardBusy=0;goto done;}
}
DCFlushRange((void*)buffer,(u32)length); /* the card must see what the CPU wrote */
result=runSdCardCommand(dev->fd,SD_CMD_WRITE,3,1,offset,buffer,blocks,blockSize,1,sdIoctlScratch,callback,callbackArg); /* MMC WRITE_MULTIPLE_BLOCK */
if(result!=0){OSReport(messages+0x474,messages+0x438,result);sdCardBusy=0;}
if(callback==0)sdCardBusy=0; /* waited for it: the card is free again */
}
}
done:
return result;
}

#pragma push
#pragma opt_propagation off
/* Open SD card device deviceId through IOS (path from sdCardPaths, errors reported via sdCardMessages), store the handle in the caller's device info block and reset its counters; returns 0xC1000000 if the SD library heap is not up. */ extern "C" s32 openSdCardDevice(s32 deviceId, void **deviceInfoOut) {
    const char *pathTable;
    const char *messages = sdCardMessages;
    u32 zero;
    s32 handle;
    s32 returnValue = 0;

    if (sdLibHeap < 0) {
        returnValue = (s32)0xC1000000;
    } else {
        if ((u32)deviceId >= 4) {
            OSReport(messages + 0x498);
            return -4;
        }

        {
            u32 ptr = (u32)*deviceInfoOut;
            zero = 0;
            if (ptr == zero) {
                OSReport(messages + 0x4BC);
                return -4;
            }
        }

        pathTable = (const char *)sdCardPaths;
        handle = IOS_Open(pathTable + ((u32)deviceId << 5), 0);
        if (handle < 0) {
            if (handle == -2) {
                OSReport(messages + 0x2DC,
                         pathTable + (deviceId * 0x20));
            } else if (handle == -6) {
                OSReport(messages + 0x2F0,
                         pathTable + (deviceId * 0x20));
            } else {
                OSReport(messages + 0x304,
                         pathTable + (deviceId * 0x20), handle);
            }
        }

        *(s32 *)*deviceInfoOut = handle;
        if (*(s32 *)*deviceInfoOut < 0) {
            returnValue = -1;
            OSReport(messages + 0x4E0);
        }

        *(s32 *)((u8 *)*deviceInfoOut + 0x24) = 0;
        *(s32 *)((u8 *)*deviceInfoOut + 0x18) = 0x4000;
        *(s32 *)((u8 *)*deviceInfoOut + 0x20) = 0;
    }
    return returnValue;
}
#pragma pop
extern "C" s32 runSdCardCommand(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 sdCardBusy;
extern "C" s32 *sdIoctlBuffer;
extern "C" u8 sdCardMutex[0x18];
extern "C" const char sdCardMessages[];
extern "C" s32 readSdCardScr(void *, s32 *);
extern "C" s32 IOS_Ioctl(s32, s32, void *, s32, void *, s32);

/* Closes the SD card device's IOS handle (offset 0), clears its state word at 0x24, and invalidates the handle to -1. */ extern "C" void closeSdCardDevice(void* ctx) {
    /* Close IOS device handle stored at offset 0, clear state at 0x24, and invalidate handle to -1. */
    *(s32*)((u8*)ctx + 0x24) = 0;
    IOS_Close(*(s32*)ctx);
    *(s32*)ctx = -1;
}

extern "C" void *IPCGetBufferLo(void);
extern "C" void *IPCGetBufferHi(void);
extern "C" void IPCSetBufferLo(void *);
extern "C" s32 iosCreateHeap(void *, s32);
extern "C" void OSInitMutex(void *);
extern "C" void *lbl_8055DD84;
/* One-time IPC/IOS setup: create the shared heap, its mutex and buffers, copy
 * the device path strings, and report -22 if any allocation fails. */
extern "C" s32 IPC_initHeap(void) {
#define gIpcErrorText  sdCardMessages
#define gIpcMutex      sdCardMutex
#define gIpcPaths      sdCardPaths
#define gIpcBufferBase lbl_8055DD84
#define gIpcHeap       sdLibHeap
    const char *messages = gIpcErrorText;
    s32 result = 0;
    s32 irqState = OSDisableInterrupts();

    if (gIpcHeap >= 0) {
        OSRestoreInterrupts(irqState);
    } else {
        OSRestoreInterrupts(irqState);
        sdCardBusy = 0;
        OSInitMutex(gIpcMutex);
        gIpcBufferBase = IPCGetBufferLo();
        IPCGetBufferHi();
        gIpcHeap = iosCreateHeap(gIpcBufferBase, 0x800);
        if (gIpcHeap < 0) {
            result = -22;
        } else {
            sdIoctlBuffer = (s32 *)iosAlloc(gIpcHeap, 0x20);
            if (sdIoctlBuffer == 0) {
                OSReport(messages + 0x4F8);
                result = -22;
            } else {
                lbl_8055DD74 = iosAlloc(gIpcHeap, 0x20);
                if (lbl_8055DD74 == 0) {
                    OSReport(messages + 0x510);
                    result = -22;
                } else {
                    sdIoctlScratch = (s32)iosAlloc(gIpcHeap, 0x20);
                    if (sdIoctlScratch == 0) {
                        OSReport(messages + 0x528);
                        result = -22;
                    } else {
                        sdHostRegIoctlBuf = iosAlloc(gIpcHeap, 0x20);
                        if (sdHostRegIoctlBuf == 0) {
                            OSReport(messages + 0x540);
                            result = -22;
                        } else {
                            lbl_8055DD80 = iosAlloc(gIpcHeap, 0x60);
                            if (lbl_8055DD80 == 0) {
                                OSReport(messages + 0x558);
                                result = -22;
                            } else {
                                IPCSetBufferLo((u8 *)gIpcBufferBase + 0x800);
                                strcpy((char *)gIpcPaths, messages + 0x570);
                                strcpy((char *)gIpcPaths + 0x20, messages + 0x580);
                                strcpy((char *)gIpcPaths + 0x40, messages + 0x590);
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
#undef gIpcHeap
#undef gIpcBufferBase
#undef gIpcPaths
#undef gIpcMutex
#undef gIpcErrorText
}

#pragma scheduling 750
extern "C" s32 fn_800BBEA4(IosDevice *arg0, s32 arg1, s32 *arg2, s32 arg3) {
    const char *str = sdCardMessages;
    s32 r30 = 3;
    s32 cmd = arg1;
    s32 field10 = arg0->field10;
    s32 res;

    if (sdLibHeap < 0) {
        res = (s32)0xC1000000;
    } else if (arg0->state == 0) {
        res = (s32)0xC1000000;
    } else {
        OSLockMutex(sdCardMutex);
        if (sdCardBusy != 0) {
            OSUnlockMutex(sdCardMutex);
            res = (s32)0xC1000000;
        } else {
            sdCardBusy = 1;
            OSUnlockMutex(sdCardMutex);

            if (arg0->state == 1) {
                s32 sp18[6];
                res = runSdCardCommand(arg0->fd, 7, 3, 2, 0, 0, 0, 0, 0, (s32)sp18, 0, 0);
                arg0->state = 2;
                if (res == (s32)0xC1000003) {
                    res = 0;
                } else if (res != 0) {
                    OSReport(str + 0x5B8, res, (s32)0xC1000003);
                }
                sdCardBusy = 0;
                if (res != 0) {
                    goto end;
                }
            }

            if (arg2 == 0 || arg3 == 0) {
                sdCardBusy = 0;
                res = (s32)0xC1000000;
            } else {
                switch (cmd) {
                case 9:
                case 10:
                    r30 = 3;
                    break;

                case 0x33:
                    res = readSdCardScr(arg0, arg2);
                    sdCardBusy = 0;
                    goto end;

                case 0x29:
                    res = 0;
                    if (arg2 != 0) {
                        res = IOS_Ioctl(arg0->fd, 0xC, 0, 0, (void *)sdIoctlBuffer, 4);
                        if (res != 0) {
                            OSReport(str + 0x5E8, res);
                        } else {
                            *arg2 = *sdIoctlBuffer;
                        }
                    }
                    sdCardBusy = 0;
                    goto end;

                case 3:
                    res = 0;
                    *arg2 = arg0->field10;
                    sdCardBusy = 0;
                    goto end;
                }

                res = runSdCardCommand(arg0->fd, cmd, 3, r30, field10, 0, 0, 0, 0, (s32)arg2, 0, 0);
                sdCardBusy = 0;
            }
        }
    }

end:
    if (res != 0) {
        OSReport(str + 0x36C, str + 0x5A0, res);
    }
    return res;
}
typedef s32 (*FnBB0A8)(s32,s32,s32,s32,s32,s32,s32,s32);
extern "C" s32 getSdHostControllerRegister(void *, s32, s32 *, s32);
extern "C" s32 setSdHostControllerRegister(void *, s32, s32 *, s32);
/* SD host helper: configure card mode (select flag from arg1==4), read/modify/write
 * a register field via SD ioctls, reporting errors through OSReport.
 */
/* Select 1- or 4-bit SD card bus width via CMD55/CMD6 and a read-modify-write of host register 0x28. */ extern "C" s32 SDCard_SetBusWidth(void *sdCtx, s32 mode, s32 unused) {
    const char *sdMsgBase = sdCardMessages;
    s32 regValue;
    s32 responseBuf[6];
    s32 result;
    s32 modeFlag = (mode == 4) ? 2 : 0;
    result = runSdCardCommand(*(s32 *)sdCtx, 0x37, 3, 1, *(s32 *)((u8 *)sdCtx + 0x10), 0, 0, 0, 0, (s32)responseBuf, 0, 0);
    if (result) {
        OSReport(sdMsgBase + 0x618);
        OSReport(sdMsgBase + 0x624, sdMsgBase + 0x608, result);
        return result;
    }
    result = runSdCardCommand(*(s32 *)sdCtx, 6, 3, 1, modeFlag, 0, 0, 0, 0, (s32)responseBuf, 0, 0);
    if (result) {
        OSReport(sdMsgBase + 0x638);
        OSReport(sdMsgBase + 0x624, sdMsgBase + 0x608, result);
        return result;
    }
    result = getSdHostControllerRegister(sdCtx, 0x28, &regValue, 1);
    if (result) {
        OSReport(sdMsgBase + 0x648, sdMsgBase + 0x608, 0x28);
        return result;
    }
    if (modeFlag) regValue |= 2;
    else regValue &= ~2;
    result = setSdHostControllerRegister(sdCtx, 0x28, &regValue, 1);
    if (result) {
        OSReport(sdMsgBase + 0x668, sdMsgBase + 0x608, 0x28);
        return result;
    }
    return result;
}

/* Read the SD card's SCR register into outData: set a 4-byte block length, send CMD55 then ACMD51, log the result, and restore the 512-byte block length. Returns 0 on success or an error code. */ s32 readSdCardScr(void *device, s32 *outData) {
    /* Issues a sequence of SD card ioctl commands via runSdCardCommand to query data
       into outData (and logs progress/results via OSReport strings in sdCardMessages).
       Returns 0 on success or an error/status code (0xC1000000 if outData is NULL). */
    const char *baseStr = sdCardMessages;
    s32 ioctlReply[4];
    s32 result = (s32)0xC1000000;
    if (outData != 0) {
        OSReport(baseStr + 0x688);
        runSdCardCommand(*(s32 *)device, 0x10, 3, 1, 4, 0, 0, 0, 0, (s32)ioctlReply, 0, 0);
        result = runSdCardCommand(*(s32 *)device, 0x37, 3, 1, *(s32 *)((u8 *)device + 0x10), 0, 0, 0, 0, (s32)ioctlReply, 0, 0);
        if (result != 0) {
            OSReport(baseStr + 0x6A0, result);
            return result;
        }
        result = runSdCardCommand(*(s32 *)device, 0x33, 3, 1, 0, (s32)outData, 1, 4, 0, (s32)ioctlReply, 0, 0);
        if (result != 0) {
            OSReport(baseStr + 0x6C0, result);
        } else {
            OSReport(baseStr + 0x6E0, outData[0], outData[1]);
        }
        result = runSdCardCommand(*(s32 *)device, 0x10, 3, 1, 0x200, 0, 0, 0, 0, (s32)ioctlReply, 0, 0);
    }
    return result;
}

extern "C" s32 runSdCardCommand(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 sdIoctlScratch;
extern "C" const char sRegisterIntrHandlerName[];
extern "C" const char sSdErrorFmt[];
/* Issues SD command 0x40 via runSdCardCommand with the given callback/argument, validating
 * the SD heap, inputs, and argument pointer, and reports non-zero results. */
extern "C" s32 sdRegisterIntrCallback(s32 *fd, s32 callback, s32 *callbackArg) {
    s32 result;
    s32 handlerArg;
    if (sdLibHeap < 0) {
        result = (s32)0xC1000000;
    } else if (callback == 0) {
        result = (s32)0xC1000000;
    } else {
        if (callbackArg == 0)
            goto neg4;
        handlerArg = *callbackArg;
        goto docall;
neg4:
        result = -4;
        goto report;
docall:
        result = runSdCardCommand(*fd, 0x40, 0, 0, handlerArg, 0, 0, 0, 0, sdIoctlScratch, callback, (s32)callbackArg);
        goto report;
    }
report:
    if (result != 0)
        OSReport(sSdErrorFmt, sRegisterIntrHandlerName, result);
    return result;
}

extern "C" void applyRampScalePair(void *, s16, s16, void *, void *);
extern "C" { DECL_SECTION(".rodata") extern Fn800BC538Tbl sShortEnvelopeTables[6]; }
extern "C" u8 sMixThrBands8;
extern "C" u8 sMixValBands8;
extern "C" u8 sMixThrBands6;
extern "C" u8 sMixValBands6;
static inline void fn_800BC538_setShort(Fn800BC538Obj *obj, s16 *thr, u8 *val) {
    s32 k;
    for (k = 0; k < 12; k++) {
        obj->shortThr[k] = *thr++;
        obj->shortVal[k] = *val++;
    }
}
static inline void fn_800BC538_setShortT(Fn800BC538Obj *obj, Fn800BC538Tbl *t) {
    s16 *thr = t->thr;
    u8 *val = t->val;
    s32 k;
    for (k = 0; k < 12; k++) {
        obj->shortThr[k] = thr[k];
        obj->shortVal[k] = val[k];
    }
}
#pragma push
#pragma use_lmw_stmw on
extern "C" void fn_800BC538(u8 *arg0, u8 *arg1, u8 *arg2, s32 arg3, u8 *arg4, s16 *arg5, s16 *arg6, u8 *arg7, s16 arg_sp8) {
    register Fn800BC538Obj *obj = (Fn800BC538Obj *)arg0;
    register s32 sel;
    register s32 lim;
    register s32 i, j, k;
    register u8 *p;
    register u8 *a;
    register u8 *b;

    if (arg3 & 7) {
        if (obj->longInit == 0) {
            obj->longInit = 1;
            for (k = 0; k < 21; k++)
                obj->longThr[k + 1] = ((s16 *)arg2)[k];
            obj->longThr[0] = 0;
        }
        p = arg1;
        b = arg4 + 0x3F00;
        a = arg4 + 0x1B00;
        for (i = 0; i < obj->longCount; i++) {
            if (*(s32 *)(arg4 + 0x1B00) == 0) {
                *(s32 *)(arg4 + 0x3F00) = 0;
            } else {
                for (k = 20; k >= 0; k--) {
                    if (arg_sp8 > obj->longThr[k]) {
                        lim = obj->longThr[k + 1];
                        break;
                    }
                }
                if (i >= lim)
                    applyRampScalePair(arg0, *(s16 *)(arg7 + 2), arg5[*p + 21], a, b);
            }
            arg4 += 4;
            b += 4;
            a += 4;
            p++;
        }
        return;
    }
    if (arg3 & 0x10) {
        if (obj->shortInit == 0) {
            s32 mode = obj->mode;
            obj->shortInit = 1;
            if (mode == 0 && obj->sub == 0) {
                fn_800BC538_setShort(obj, sShortEnvelopeTables[0].thr, sShortEnvelopeTables[0].val);
            } else if (mode == 0 && obj->sub == 1) {
                fn_800BC538_setShort(obj, sShortEnvelopeTables[1].thr, sShortEnvelopeTables[1].val);
            } else if (mode == 0 && obj->sub == 2) {
                fn_800BC538_setShort(obj, sShortEnvelopeTables[2].thr, sShortEnvelopeTables[2].val);
            } else if (mode == 1 && obj->sub == 0) {
                fn_800BC538_setShort(obj, sShortEnvelopeTables[3].thr, sShortEnvelopeTables[3].val);
            } else if (mode == 1 && obj->sub == 1) {
                fn_800BC538_setShort(obj, sShortEnvelopeTables[4].thr, sShortEnvelopeTables[4].val);
            } else {
                fn_800BC538_setShort(obj, sShortEnvelopeTables[5].thr, sShortEnvelopeTables[5].val);
            }
        }
        p = arg4;
        for (i = 0; i < obj->shortCount; i++) {
            if (*(s32 *)(p + 0x1B00) == 0) {
                *(s32 *)(p + 0x3F00) = 0;
            } else {
                for (k = 0; k < 12; k++) {
                    if (arg_sp8 > obj->shortThr[k]) {
                        lim = obj->shortVal[k];
                        break;
                    }
                }
                if (i >= lim) {
                    for (k = 11; k >= 0; k--) {
                        if (i < obj->shortVal[k]) {
                            sel = 11 - k;
                            break;
                        }
                    }
                    for (j = 0; j < 3; j++)
                        applyRampScalePair(arg0, *(s16 *)(arg7 + 2), (arg6 + sel * 3)[0x24 + j], arg4 + j * 0x900 + i * 4, arg4 + 0x2400 + j * 0x900 + i * 4);
                }
            }
            p += 4;
        }
        return;
    }
    if (obj->mixedInit == 0) {
        obj->mixedInit = 1;
        if (obj->mode == 0) {
            s16 sub = obj->sub;
            for (k = 0; k < 8; k++) {
                obj->mixThr[k] = (&sMixThrBands8)[k];
                obj->mixVal[k] = (&sMixValBands8)[k];
            }
            if (sub == 0) {
                fn_800BC538_setShort(obj, sShortEnvelopeTables[0].thr, sShortEnvelopeTables[0].val);
            } else if (sub == 1) {
                fn_800BC538_setShort(obj, sShortEnvelopeTables[1].thr, sShortEnvelopeTables[1].val);
            } else {
                fn_800BC538_setShort(obj, sShortEnvelopeTables[2].thr, sShortEnvelopeTables[2].val);
            }
        } else {
            s16 sub = obj->sub;
            for (k = 0; k < 6; k++) {
                obj->mixThr[k] = (&sMixThrBands6)[k];
                obj->mixVal[k] = (&sMixValBands6)[k];
            }
            if (sub == 0) {
                fn_800BC538_setShort(obj, sShortEnvelopeTables[3].thr, sShortEnvelopeTables[3].val);
            } else if (sub == 1) {
                fn_800BC538_setShort(obj, sShortEnvelopeTables[4].thr, sShortEnvelopeTables[4].val);
            } else {
                fn_800BC538_setShort(obj, sShortEnvelopeTables[5].thr, sShortEnvelopeTables[5].val);
            }
        }
    }
    b = arg4 + 0x3F00;
    a = arg4 + 0x1B00;
    for (i = 0; i < 36; i++) {
        for (k = 0; k < 8; k++) {
            if (arg_sp8 > obj->mixThr[k]) {
                lim = obj->mixVal[k];
                break;
            }
        }
        if (i >= lim) {
            for (k = 0; k < 8; k++) {
                if (i < obj->mixVal[7 - k]) {
                    sel = k;
                    break;
                }
            }
            applyRampScalePair(arg0, *(s16 *)(arg7 + 2), arg5[sel + 21], a, b);
        }
        a += 4;
        b += 4;
    }
    for (i = 12; i < obj->shortCount; i++) {
        for (k = 0; k < 10; k++) {
            if (arg_sp8 > obj->shortThr[k]) {
                lim = obj->shortVal[k];
                break;
            }
        }
        if (i >= lim) {
            for (k = 8; k >= 0; k--) {
                if (i < obj->shortVal[k]) {
                    sel = 11 - k;
                    break;
                }
            }
            for (j = 0; j < 3; j++)
                applyRampScalePair(arg0, *(s16 *)(arg7 + 2), (arg6 + sel * 3)[0x24 + j], arg4 + j * 0x900 + i * 4, arg4 + 0x2400 + j * 0x900 + i * 4);
        }
    }
}
#pragma pop


/** Apply one ramp step to a pair of 12.20 fixed-point mixer slots.
 *
 * The object at `effectPtr` carries a 33-entry per-instance ramp table (+0xA6E) filled on
 * first use from one of two shared constant ramps: `rampSet` 1 selects the steep one
 * (halving every two entries), any other value the shallow one (halving every four).
 * `step` selects the factor: an odd step keeps slotB equal to slotA and scales slotA in
 * place, an even step writes the scaled value to slotB.  When the object's mode word
 * (+4) is 0 the per-instance table is not used at all: the two 8-entry crossfade ramps
 * (fadeOutRamp/fadeInRamp) are multiplied into the pair instead and both slots are
 * written.  The mixer loops call this for every slot pair of a row block.
 *
 * Every "scaled value" below is a 12.20 fixed-point multiply: fxmul(a, b)
 * is the 64-bit (a * b) >> 20 helper, so a factor of 0x100000 means 1.0.
 *
 * The four ramps are duplicated here as function-local constants, in the same order as
 * the shared table sAudioRampTables (see RampTables) that the byte-identical copies of this
 * routine in the sibling overlays read: reading the shared table from this unit changes
 * the emitted relocations and loses the match. */
extern "C" void applyRampScalePair(void *effectPtr, s16 rampSet, s16 step, void *slotAPtr, void *slotBPtr) {
    /* Crossfade ramps used when the object's mode word is 0: `step` selects the factor
     * that fades slot A out (fadeOutRamp, 1.0 -> 0) and slot B in (fadeInRamp, 0 -> 1.0). */
    static const s32 fadeInRamp[8] = {
        0x00000000, 0x00036195, 0x0005DB3D, 0x00080000,
        0x000A24C2, 0x000C9E6A, 0x00100000, 0x00100000,
    };
    static const s32 fadeOutRamp[8] = {
        0x00100000, 0x000C9E6A, 0x000A24C2, 0x00080000,
        0x0005DB3D, 0x00036195, 0x00000000, 0x00000000,
    };
    /* Per-instance ramp sources.  steepRamp halves every two entries (about -3 dB per
     * ramp step, `rampSet` 1), shallowRamp every four (about -1.5 dB); a few of
     * steepRamp's tail entries repeat 1.0 in the original data.  Only the low 16 bits of
     * the first 33 words are copied.  shallowRamp's trailing words are the byte-pattern
     * constants that follow this ramp in the original .rodata and are never read. */
    static const s32 shallowRamp[42] = {
        0x00100000, 0x00100000, 0x000D744F, 0x000D744F,
        0x000B504F, 0x000B504F, 0x0009837F, 0x0009837F,
        0x00080000, 0x00080000, 0x0006BA27, 0x0006BA27,
        0x0005A827, 0x0005A827, 0x0004C1BF, 0x0004C1BF,
        0x00040000, 0x00040000, 0x00035D13, 0x00035D13,
        0x0002D414, 0x0002D414, 0x000260DF, 0x000260DF,
        0x00020000, 0x00020000, 0x0001AE89, 0x0001AE89,
        0x00016A09, 0x00016A09, 0x0001306F, 0x0001306F,
        0x00010000,
        0x00000D0D, 0x0D0D0D0D, 0x01010E0E, 0x0E0E0E0E,
        0x02020F0F, 0x0F0F0F0F, 0x03030F0F, 0x0F0F0F0F,
        0x04000000,
    };
    static const s32 steepRamp[33] = {
        0x00100000, 0x00100000, 0x000B504F, 0x000B504F,
        0x00080000, 0x00080000, 0x0005A827, 0x0005A827,
        0x00040000, 0x00040000, 0x0002D414, 0x0002D414,
        0x00020000, 0x00020000, 0x00016A09, 0x00016A09,
        0x00010000, 0x00010000, 0x0000B504, 0x0000B504,
        0x00008000, 0x00008000, 0x00005A82, 0x00005A82,
        0x00004000, 0x00004000, 0x00002D41, 0x00002D41,
        0x00100000, 0x00100000, 0x000016A0, 0x000016A0,
        0x00100000,
    };
    RampScaleState *effect = (RampScaleState *)effectPtr;
    s32 *slotA = (s32 *)slotAPtr;
    s32 *slotB = (s32 *)slotBPtr;
    if (effect->mode == 0) {
        s32 curA = *slotA;
        s32 fadeOut = fadeOutRamp[step];
        s32 fadeIn = fadeInRamp[step];
        *slotB = fxmul(curA, fadeOut);
        *slotA = fxmul(*slotA, fadeIn);
        return;
    }
    if (effect->inited == 0) {
        effect->inited = 1;
        if (rampSet == 1) {
            for (s32 i = 0; i < 33; i++) {
                effect->tab[i] = (s16)steepRamp[i];
            }
        } else {
            for (s32 i = 0; i < 33; i++) {
                effect->tab[i] = (s16)shallowRamp[i];
            }
        }
    }
    if ((step & 1) == 1) {
        s32 factor = effect->tab[(s16)(step + 1)];
        *slotB = *slotA;
        *slotA = fxmul(*slotA, factor);
        return;
    }
    *slotB = fxmul(*slotA, effect->tab[step]);
}

extern "C" s16 fn_800BDD7C(s32, s32, s32 *);
extern "C" u16 fn_800BDE18(s32, s32, s32, s32 *);
extern s16 sMp3FrameSizeFullRate[];
extern s16 sMp3FrameSizeHalfRate[];
extern "C" s32 sBandRotationCos[];
extern "C" s32 sBandRotationSin[];
#pragma push
#pragma use_lmw_stmw on
extern "C" void fn_800BD970(s32 arg0, s32 arg1, s8 arg2, s32 arg3, s32 *arg4) {
    s8 row, i;
    s32 i2, n = arg0 * 0x12;
    if (arg3 & 7) {
        s8 row;
        for (row = 0; row < arg2; arg4 += 0x900, ++row) {
            for (i = 1; i < arg0; ++i) {
                s16 k = (s16)(0x10 * i + 2 * i);
                s32 *a = (s32 *)((u8 *)&arg4[k] + 0x1b00);
                s32 *b = (s32 *)((u8 *)&arg4[k - 1] + 0x1b00);
                const s32 *c = sBandRotationCos;
                const s32 *d = sBandRotationSin;
                s32 j;
                for (j = 0; j < 4; ++j) {
                    s32 si = d[0], x = a[0], co = c[0], y = b[0];
                    s64 p0 = (s64)x * si;
                    s64 p1 = (s64)y * co;
                    b[0] = (s32)(p1 >> 24) - (s32)(p0 >> 24);
                    s64 p2 = (s64)x * co;
                    co = c[1];
                    s64 p3 = (s64)y * si;
                    si = d[1];
                    a[0] = (s32)(p2 >> 24) + (s32)(p3 >> 24);
                    x = a[1]; y = b[-1];
                    p0 = (s64)x * si;
                    p1 = (s64)y * co;
                    b[-1] = (s32)(p1 >> 24) - (s32)(p0 >> 24);
                    p2 = (s64)x * co;
                    p3 = (s64)y * si;
                    a[1] = (s32)(p2 >> 24) + (s32)(p3 >> 24);
                    a += 2; b -= 2; c += 2; d += 2;
                }
            }
            for (i2 = arg1; i2 < n; ++i2) {
                arg4[i2 + 0x6C0] = 0;
            }
        }
    } else {
        s8 row;
        for (row = 0; row < arg2; arg4 += 0x900, ++row) {
            s32 *a = (s32 *)((u8 *)arg4 + 0x1b48);
            s32 *b = (s32 *)((u8 *)arg4 + 0x1b44);
            const s32 *c = sBandRotationCos, *d = sBandRotationSin;
            s32 j;
            for (j = 0; j < 4; ++j) {
                s32 si = d[0], x = a[0], co = c[0], y = b[0];
                s64 p0 = (s64)x * si;
                s64 p1 = (s64)y * co;
                b[0] = (s32)(p1 >> 24) - (s32)(p0 >> 24);
                s64 p2 = (s64)x * co;
                co = c[1];
                s64 p3 = (s64)y * si;
                si = d[1];
                a[0] = (s32)(p2 >> 24) + (s32)(p3 >> 24);
                x = a[1]; y = b[-1];
                p0 = (s64)x * si;
                p1 = (s64)y * co;
                b[-1] = (s32)(p1 >> 24) - (s32)(p0 >> 24);
                p2 = (s64)x * co;
                p3 = (s64)y * si;
                a[1] = (s32)(p2 >> 24) + (s32)(p3 >> 24);
                a += 2; b -= 2; c += 2; d += 2;
            }
        }
    }
}
#pragma push
#pragma scheduling 750
extern "C" s16 fn_800BDD7C(s32 arg0, s32 arg1, s32 *arg2) {
    u16 value = ((u16 (*)(s32, s32, s32, s32 *))fn_800BDE18)(arg0, arg1, 0xC, arg2);
    while (value != 0xFFF) {
        value <<= 1;
        value |= ((u16 (*)(s32, s32, s32, s32 *))fn_800BDE18)(arg0, arg1, 1, arg2);
        if (*arg2 > 0x3FFF)
            return 0;
    }
    return 1;
}
#pragma pop
extern "C" u16 fn_800BDE18(s32 arg0, s32 arg1, s32 arg2, s32 *arg3)
{
  s32 remaining = arg2;
  s32 take;
  u32 bitsInByte;
  s32 position = *arg3;
  s32 piece;
  u16 result = 0;
  arg1 += (position >> 3);
  bitsInByte = 8 - (position & 7);
  while (remaining > 0)
  {
    if (bitsInByte == 0)
    {
      bitsInByte = 8;
      arg1++;
    }
    take = bitsInByte;
    if (((u32) remaining) < ((u32) bitsInByte))
    {
      take = remaining;
    }
    piece = lowBitMasks[bitsInByte] & *(u8 *)arg1;
    piece >>= bitsInByte - take;
    result = (u16) (result | (piece << (remaining - take)));
    bitsInByte -= take;
    remaining -= take;
  }

  *arg3 += arg2;
  return result;
}

extern "C" u8 lowBitMasks[];
/* Read bitCount bits MSB-first from the byte buffer data at bit position *bitOffset (byte index wrapped to 8 KiB), advance the position, and return the bits packed into a u16; lowBitMasks[n] gives the low-n-bits mask. */ extern "C" s32 readBitsMSBFirst(const u8 *data, s32 bitCount, u32 *bitOffset) {
    /* Read bitCount bits MSB-first from data at *bitOffset (a byte index wrapped
     * to 8 KiB), advance the offset, and return the bits packed into a u16.
     * lowBitMasks[n] is the low-n-bits mask (0x00, 0x01, 0x03, ... 0xFF). */
    register s32 bitsLeft = bitCount;
    register s32 take;
    register u16 value = 0;
    register s32 byteIndex;
    register s32 bitsInByte;
    register u32 position;
    register s32 piece;

    if (bitsLeft == 0)
        return 0;
    position = *bitOffset;
    byteIndex = (position >> 3) & 0x1FFF;
    bitsInByte = 8 - (position & 7);
    *bitOffset = position + bitsLeft;
    while (bitsLeft > 0) {
        if (bitsInByte == 0) {
            byteIndex += 1;
            byteIndex &= 0x1FFF;
            bitsInByte = 8;
        }
        take = bitsInByte;
        if ((u32)bitsLeft < (u32)bitsInByte)
            take = bitsLeft;
        piece = data[byteIndex] & lowBitMasks[bitsInByte];
        piece >>= bitsInByte - take;
        value = (u16)(value | (piece << (bitsLeft - take)));
        bitsInByte -= take;
        bitsLeft -= take;
    }
    return value;
}

extern "C" void *lbl_8055DD88;
extern "C" void fn_800BC538(u8 *, u8 *, u8 *, s32, u8 *, s16 *, s16 *, u8 *, s16); /* extern */
extern "C" void fn_800BF048(void *, u8 *, u8 *, u8 *, u8 *, u8 *, s32 *, u8 *, s16 *, s16 *, s16 *, s16 *, s16 *, s16 *, s16 *); /* extern */
struct TransformState800C;
extern "C" void fn_800C0E7C(TransformState800C *, s32 (*)[36], s32 (*)[18], s32 *, s32 *, s32 *); /* extern */
extern "C" void transformAndMirrorSamples(void *input, void *output);
extern "C" void fn_800C2590(s32 *a0, s32 *a1, s32 *a2, s32 *a3);
extern "C" void fn_800C280C(s32 *a0, s32 *a1, s32 *a2, s32 *a3);
extern "C" void decodeCompressedRow(void *, const u8 *, s32, s16 *, s16 *, s16 *, s16, s16, s16 *, s8, u8, s16 *, s16 *, s16 *, s16 *, s16 *);
extern "C" u32 lbl_80560DA0;
extern "C" u32 lbl_80560DA8;
extern "C" s32 fn_800C0440(void *, s32, void *, s32, s32, s32, s32, s16, s32, s16 *, s16 *);
extern "C" void fn_800C57B0(s32, s32, s32, s32 *);
extern "C" void fn_800C4CF4(void *, s32, s32, s32, s8, s32);
#pragma push
#pragma use_lmw_stmw on
extern "C" s32 fn_800BDF4C(BDF4CState *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 *arg5, s32 arg6) {
    struct LocalFrame { s16 spA0[12]; s16 spE0; s16 spE2; s32 spE4; s32 spE8; s8 spEC; s32 table; };
    volatile LocalFrame space;
    s16 scratch2C[2], scratch78[4];
    space.table = 0x802F0000;
    s16 *spCursor;
    s32 var_r14;
    s32 temp_r17;
    s8 var_r17;
    s32 result, type, bitDepth, tile;
    s16 samplesC[2][2], samples9[2][2], samples8[2][2], samples4[2][2];
    s16 colorA[2][2][3], colorB[2][2][3], colorC[2][2], colorD[2][2], colorE[2][2], colorF[2][2], colorG[2][2];
    u8 flags[2][2], secondary[2][2], modeBits[2][2];
    s32 rowBits[2][2];
    s16 status;
    s32 temp_r4_2, var_r5, temp_r0_5, temp_r0_6, temp_r0_7;
    u32 temp_r0_4, var_ctr, var_ctr_2;
    u8 temp_r4_3, temp_r4_4;
    u8 *var_r7;
    s32 temp_r7, temp_r6, temp_r3_8, zeroPass;
    u32 zeroCount;
    u8 *zeroBase, *zeroRow, *zeroGroup;
    space.table += 0x3418;
    arg0->field278 = arg3;
    *&arg0->field8 = 0;
    lbl_8055DD88 = arg1;
    if (((s16 (*)(s32, s32, s32))fn_800BDD7C)(arg0->field278, arg2, (s32)((u8 *)arg0 + 8)) == 0)
        return 8;
    temp_r17 = fn_800BDE18(arg0->field278, arg2, 1, &arg0->field8);
    if (fn_800BDE18(arg0->field278, arg2, 2, &arg0->field8) != 1)
        return 0xD;
    var_r14 = *&arg0->field8 - 0xF;
    if (var_r14 < 0)
        var_r14 += arg0->field278 * 8;
    if (temp_r17 == 0) {
        space.spEC = 1;
        arg0->field4 = 1;
    } else {
        space.spEC = 2;
        arg0->field4 = 0;
    }
    space.spE2 = fn_800BDE18(arg0->field278, arg2, 1, &arg0->field8);
    result = fn_800BDE18(arg0->field278, arg2, 0x10, &arg0->field8);
    type = (s16)((result >> 12) & 0xF);
    if (type == 0) return 0xE;
    if (type == 0xF) return 0xE;
    status = (result >> 10) & 3;
    *(volatile s16 *)((u8 *)arg0 + 0x1C) = status;
    if (status == 3) return 0xF;
    tile = (s16)((result >> 6) & 3);
    if (tile == 3) { *(u8 *)arg0 = 1; } else { *(u8 *)arg0 = 2; }
    *(s16 *)((u8 *)arg0 + 0x1E) = (result >> 4) & 3;
    if (arg0->field4 == 0)
        space.spE4 = ((s16 *)(space.table + (*(volatile s16 *)((u8 *)arg0 + 0x1C) << 5)))[type] * 8;
    else
        space.spE4 = ((s16 *)(space.table + 0x60 + (status << 5)))[type] * 8;
    if (((result >> 9) & 1) == 1) space.spE4 += 8;
    *arg5 = space.spE4 / 8;
    space.spE8 = var_r14 + space.spE4;
    if (space.spE2 == 0)
        fn_800BDE18(arg0->field278, arg2, 0x10, &arg0->field8);
    space.spE0 = fn_800BDE18(arg0->field278, arg2, (s16)(9 - arg0->field4), &arg0->field8);
    bitDepth = tile;
    if (bitDepth == 3)
        fn_800BDE18(arg0->field278, arg2, (s16)(5 - (arg0->field4 * 4)), &arg0->field8);
    else
        fn_800BDE18(arg0->field278, arg2, (s16)(3 - arg0->field4), &arg0->field8);
    if (arg0->field4 == 0) {
        spCursor = (s16 *)space.spA0;
        var_r17 = 0;
        while (var_r17 < (s8)*(u8 *)arg0) {
            result = fn_800BDE18(arg0->field278, arg2, 4, &arg0->field8);
            spCursor[0] = (result >> 3) & 1;
            var_r17 += 1;
            spCursor[1] = (result >> 2) & 1;
            spCursor[2] = (result >> 1) & 1;
            spCursor[3] = result & 1;
            spCursor += 4;
        }
    }
    for (s8 pass = 0; pass < space.spEC; ++pass) {
        for (s8 i = 0; i < (s8)*(u8 *)arg0; ++i) {
            s32 value;
            samplesC[pass][i] = fn_800BDE18(arg0->field278, arg2, 0xC, &arg0->field8);
            samples9[pass][i] = fn_800BDE18(arg0->field278, arg2, 9, &arg0->field8);
            samples8[pass][i] = fn_800BDE18(arg0->field278, arg2, 8, &arg0->field8);
            if (arg0->field4 == 0)
                samples4[pass][i] = fn_800BDE18(arg0->field278, arg2, 4, &arg0->field8);
            else
                samples4[pass][i] = fn_800BDE18(arg0->field278, arg2, 9, &arg0->field8);
            value = fn_800BDE18(arg0->field278, arg2, 1, &arg0->field8);
            flags[pass][i] = value;
            if ((s8)value == 1) {
                modeBits[pass][i] = fn_800BDE18(arg0->field278, arg2, 2, &arg0->field8);
                secondary[pass][i] = fn_800BDE18(arg0->field278, arg2, 1, &arg0->field8);
                value = fn_800BDE18(arg0->field278, arg2, 0xA, &arg0->field8);
                colorA[pass][i][0] = (value >> 5) & 0x1F;
                colorA[pass][i][1] = value & 0x1F;
                value = fn_800BDE18(arg0->field278, arg2, 9, &arg0->field8);
                colorB[pass][i][0] = (value >> 6) & 7;
                colorB[pass][i][1] = (value >> 3) & 7;
                colorB[pass][i][2] = value & 7;
                switch ((s8)modeBits[pass][i]) {
                case 0: rowBits[pass][i] = 1; break;
                case 1: rowBits[pass][i] = 2; break;
                case 3: rowBits[pass][i] = 4; break;
                default: rowBits[pass][i] = secondary[pass][i] != 0 ? 8 : 0x10; break;
                }
            } else {
                rowBits[pass][i] = 0;
                secondary[pass][i] = 0;
                value = fn_800BDE18(arg0->field278, arg2, 0xF, &arg0->field8);
                colorA[pass][i][0] = (value >> 10) & 0x1F;
                colorA[pass][i][1] = (value >> 5) & 0x1F;
                colorA[pass][i][2] = value & 0x1F;
                value = fn_800BDE18(arg0->field278, arg2, 7, &arg0->field8);
                colorC[pass][i] = (value >> 3) & 0xF;
                colorD[pass][i] = value & 7;
                rowBits[pass][i] = 1;
            }
            if (arg0->field4 == 0)
                colorE[pass][i] = fn_800BDE18(arg0->field278, arg2, 1, &arg0->field8);
            colorF[pass][i] = fn_800BDE18(arg0->field278, arg2, 1, &arg0->field8);
            colorG[pass][i] = fn_800BDE18(arg0->field278, arg2, 1, &arg0->field8);
        }
    }
    temp_r4_2 = *&arg0->field8;
    if (temp_r4_2 < 0)
        var_r5 = (space.spE8 >> 3) - ((temp_r4_2 >> 3) + arg0->field278);
    else
        var_r5 = (space.spE8 >> 3) - (temp_r4_2 >> 3);
    arg0->field18 = arg0->field14 >> 3;
    var_r7 = (u8 *)arg2 + (*&arg0->field8 >> 3);
    if (var_r5 != 0) {
        temp_r0_4 = (u32)var_r5 >> 2;
        var_ctr = temp_r0_4;
        if (temp_r0_4 != 0) {
            do {
                *(u8 *)((u8 *)arg0 + 0xCD70 + (arg0->field18 & 0x1FFF)) = var_r7[0];
                temp_r0_5 = arg0->field18 + 1;
                arg0->field18 = temp_r0_5;
                *(u8 *)((u8 *)arg0 + 0xCD70 + (temp_r0_5 & 0x1FFF)) = var_r7[1];
                temp_r0_6 = arg0->field18 + 1;
                arg0->field18 = temp_r0_6;
                *(u8 *)((u8 *)arg0 + 0xCD70 + (temp_r0_6 & 0x1FFF)) = var_r7[2];
                temp_r4_3 = var_r7[3];
                var_r7 += 4;
                temp_r0_7 = arg0->field18 + 1;
                arg0->field18 = temp_r0_7;
                *(u8 *)((u8 *)arg0 + 0xCD70 + (temp_r0_7 & 0x1FFF)) = temp_r4_3;
                arg0->field18 = arg0->field18 + 1;
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r5 &= 3;
            if (var_r5 != 0)
                goto block61;
        } else {
block61:
            var_ctr_2 = var_r5;
            do {
                temp_r4_4 = *var_r7;
                var_r7 += 1;
                *(u8 *)((u8 *)arg0 + 0xCD70 + (arg0->field18 & 0x1FFF)) = temp_r4_4;
                arg0->field18 = arg0->field18 + 1;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    temp_r7 = (arg0->field18 * 8) & 0xFFF8;
    arg0->field14 = temp_r7;
    if (arg0->field4 == 0) {
        temp_r6 = *(s32 *)((u8 *)arg0 + 0x10);
        *(s32 *)((u8 *)arg0 + 0x10) = (temp_r7 - (space.spE0 * 8)) - (space.spE4 - *(s16 *)((u8 *)&lbl_80560DA0 + (((s8)*(u8 *)arg0 - 1) * 4) + (space.spE2 * 2)));
    } else {
        temp_r6 = *(s32 *)((u8 *)arg0 + 0x10);
        *(s32 *)((u8 *)arg0 + 0x10) = (temp_r7 - (space.spE0 * 8)) - (space.spE4 - *(s16 *)((u8 *)&lbl_80560DA8 + (((s8)*(u8 *)arg0 - 1) * 4) + (space.spE2 * 2)));
    }
    temp_r6 = *(s32 *)((u8 *)arg0 + 0x10);
    *(s16 *)((u8 *)arg0 + 0x288) = ((s16 *)(space.table + 0xC0 + (arg0->field4 * 6)))[*(s16 *)((u8 *)arg0 + 0x1C)];
    if (temp_r6 < 0) {
        temp_r3_8 = *(s32 *)((u8 *)arg0 + 0xC);
        if (temp_r3_8 == 0 && ((-temp_r6 + 0x200000) - temp_r3_8) > 0x200000) {
            zeroBase = (u8 *)lbl_8055DD88;
            zeroPass = 0;
            while (zeroPass < space.spEC) {
                zeroRow = zeroBase;
                zeroCount = 0x30;
                do {
                    ((s16 *)zeroRow)[0] = 0;
                    ((s16 *)zeroRow)[1] = 0;
                    ((s16 *)zeroRow)[2] = 0;
                    ((s16 *)zeroRow)[3] = 0;
                    ((s16 *)zeroRow)[4] = 0;
                    ((s16 *)zeroRow)[5] = 0;
                    ((s16 *)zeroRow)[6] = 0;
                    ((s16 *)zeroRow)[7] = 0;
                    zeroGroup = zeroRow + 0x10;
                    lbl_8055DD88 = zeroGroup;
                    ((s16 *)zeroRow)[8] = 0;
                    ((s16 *)zeroRow)[9] = 0;
                    ((s16 *)zeroRow)[10] = 0;
                    ((s16 *)zeroRow)[11] = 0;
                    ((s16 *)zeroRow)[12] = 0;
                    ((s16 *)zeroRow)[13] = 0;
                    ((s16 *)zeroRow)[14] = 0;
                    ((s16 *)zeroRow)[15] = 0;
                    zeroRow += 0x10;
                    zeroGroup = zeroRow + 0x10;
                    lbl_8055DD88 = zeroGroup;
                    ((s16 *)zeroRow)[8] = 0;
                    ((s16 *)zeroGroup)[1] = 0;
                    ((s16 *)zeroGroup)[2] = 0;
                    ((s16 *)zeroGroup)[3] = 0;
                    ((s16 *)zeroGroup)[4] = 0;
                    ((s16 *)zeroGroup)[5] = 0;
                    ((s16 *)zeroGroup)[6] = 0;
                    ((s16 *)zeroGroup)[7] = 0;
                    zeroBase = zeroGroup + 0x10;
                    zeroRow = zeroBase;
                    lbl_8055DD88 = zeroBase;
                    zeroCount -= 1;
                } while (zeroCount != 0);
                zeroPass += 1;
            }
            return 0;
        }
    }
    {
        s16 *p40 = &colorE[0][0];
        s16 *p58 = &colorF[0][0];
        s16 *pB0 = &colorB[0][0][0];
        s16 *p50 = &samples8[0][0];
        s32 *p90 = &rowBits[0][0];
        s16 *p2C = scratch2C;
        s16 *p78 = scratch78;
        s16 *p68 = &colorD[0][0];
        s16 *p70 = &colorC[0][0];
        s16 *p60 = &samplesC[0][0];
        s16 *p48 = &samples9[0][0];
        s16 *p80 = &samples4[0][0];
        s16 *p88 = &colorG[0][0];
        s16 *p20a = (s16 *)((u8 *)arg0 + 0x20);
        s16 *p20b = (s16 *)((u8 *)arg0 + 0x20);
        s16 *pC8 = (s16 *)((u8 *)arg0 + 0xC8);
        s16 *pBBA0 = (s16 *)((u8 *)arg0 + 0xBAB0);
        u8 *outRing = (u8 *)arg0 + 0xCD70;
        s32 row;
        for (s8 pass = 0; pass < space.spEC; ++pass) {
            s16 *q40 = &colorE[pass][0];
            s16 *q68 = &colorD[pass][0];
            s16 *q70 = &colorC[pass][0];
            s16 *q78 = p78 + pass * 2;
            s16 *q80 = &samples4[pass][0];
            s16 *q60 = &samplesC[pass][0];
            s16 *q48 = &samples9[pass][0];
            s16 *q88 = &colorG[pass][0];
            s16 *qC8 = &colorA[pass][0][0];
            s32 *q90 = &rowBits[pass][0];
            s16 *qA0 = (s16 *)space.spA0;
            s16 *q20a = p20a + pass * 0x2a;
            s16 *q20b = p20b + pass * 0x2a;
            s16 *qstateC8 = pC8 + pass * 0x48;
            s16 *qBBA0 = pBBA0 + pass * 0x4b0;
            row = 0;
            while ((s8)row < (s8)*(u8 *)arg0) {
                ((u32 (*)(void *, void *, s32, s16 *, s16 *, s16 *, s16, s16, s16 *, s32, s32, s16 *, s16 *, s16 *, s16 *, s16 *))decodeCompressedRow)(arg0, outRing, *q90, q20a, q20b, qstateC8, *q60, *q80, qA0, pass, (s8)row, p2C + pass, q70, q68, q40, q78);
                fn_800C0440(arg0, (s32)outRing, qBBA0, *q48, *q90, *q70, *q68, *q88, (s8)row, qC8, p2C + pass);
                q40++; q68++; q70++; q78++; q80++; q60++; q48++; q88++; q90++; qA0 += 4;
                qC8 += 3; q20a += 0x15; q20b += 0x15; qstateC8 += 0x24; qBBA0 += 0x258; row++;
            }
        }
        p40 = &colorE[0][0];
        p58 = &colorF[0][0];
        pB0 = &colorB[0][0][0];
        p50 = &samples8[0][0];
        p90 = &rowBits[0][0];
        p2C = scratch2C;
        p78 = scratch78;
        row = 0;
        while ((s8)row < (s8)*(u8 *)arg0) {
            ((u32 (*)(void *, void *, void *, void *, void *, void *, s32 *, void *,
                      void *, void *, void *, void *, void *, void *, void *))fn_800BF048)(
                arg0, (u8 *)arg0 + 0x28A, (u8 *)arg0 + 0x4CA,
                (u8 *)arg0 + 0x70A, (u8 *)arg0 + 0x94A,
                (u8 *)arg0 + 0x974, p90, (u8 *)arg0 + 0xAB0,
                (u8 *)arg0 + 0xBAB0, p70, p68, p40,
                (u8 *)arg0 + 0x20, (u8 *)arg0 + 0xC8, p78);
            if (*(s16 *)((u8 *)arg0 + 0x1E) & 2)
                fn_800C57B0(*(s32 *)((u8 *)arg0 + 0x9BC),
                            *(s32 *)((u8 *)arg0 + 0x9C0),
                            *p90, (s32 *)((u8 *)arg0 + 0xAB0));
            if (*(s16 *)((u8 *)arg0 + 0x1E) & 1) {
                ((u32 (*)(void *, void *, void *, s32, void *, s16 *, s16 *, u32 *, s16))fn_800BC538)(
                    arg0, (u8 *)arg0 + 0x28A, (u8 *)arg0 + 0x94A,
                    p90[1], (void *)((u8 *)arg0 + 0xAB0),
                    (s16 *)((u8 *)arg0 + 0x20),
                    (s16 *)((u8 *)arg0 + 0xC8), (u32 *)p78, *p2C);
            }
            if ((*p90 & 0xF) != 0)
                fn_800BD970(*(s32 *)((u8 *)arg0 + 0x9C8),
                            *(s32 *)((u8 *)arg0 + 0x9BC),
                            (s8)*(u8 *)arg0, *p90, (s32 *)((u8 *)arg0 + 0xAB0));
            ((u32 (*)(void *, void *, void *, void *, s32 *, void *))fn_800C0E7C)(arg0, (u8 *)arg0 + 0x72B0,
                        (u8 *)arg0 + 0x96B0, (u8 *)arg0 + 0xA8B0,
                        p90, (u8 *)arg0 + 0xAB0);
            if (arg6 == 0) {
                fn_800C4CF4(arg0, (s32)((u8 *)arg0 + 0x52B0),
                            (s32)((u8 *)arg0 + 0xA8B0),
                            (s32)lbl_8055DD88, (s8)*(u8 *)arg0, arg6);
                lbl_8055DD88 = (u8 *)lbl_8055DD88 + (*(u8 *)arg0 * 0x480);
            } else {
                fn_800C4CF4(arg0, (s32)((u8 *)arg0 + 0x52B0),
                            (s32)((u8 *)arg0 + 0xA8B0),
                            (s32)lbl_8055DD88, (s8)*(u8 *)arg0, arg6);
                lbl_8055DD88 = (u8 *)lbl_8055DD88 + 0x480;
            }
            p40 += 2; p58 += 2; pB0 += 6; p50 += 2; p90 += 2; p2C += 1;
            p78 += 2; p68 += 2; p70 += 2; p60 += 2; p48 += 2;
            pC8 += 0x24; p20a += 0x15; p20b += 0x15;
            pBBA0 += 0x4B0; row += 1;
        }
    }
    return 0;
}
#pragma pop
/* Reads a VFiPFCard's audio settings into the output record: a flag, the
 * sample rate (44.1/48/32 kHz by status mode, halved when unk4 is set), the
 * channel byte, and the two stream-size fields. */
/* Read a VFiPFCard's audio settings into the output record: half-rate flag, sample rate (halved when the stream runs at half rate), channel count, and the two stream-size fields. */ extern "C" void getCardAudioInfo(VFiPFCard *card, void *audioInfo) {
    u32 sampleRate;
    s16 frequencyMode;
    *(s32 *)audioInfo = card->unk4 == 0;
    sampleRate = 0xAC44;
    frequencyMode = card->unk1c;
    if (frequencyMode == 0) {
        sampleRate = 0xAC44;
    } else if (frequencyMode == 1) {
        sampleRate = 0xBB80;
    } else if (frequencyMode == 2) {
        sampleRate = 0x7D00;
    }
    if (*(s32 *)audioInfo == 0)
        sampleRate = (u32)(((s32)((sampleRate >> 31)) + (s32)sampleRate) >> 1);
    *(u32 *)((u8 *)audioInfo + 4) = sampleRate;
    *(s32 *)((u8 *)audioInfo + 8) = card->unk0;
    *(s32 *)((u8 *)audioInfo + 0x10) = card->unkED74;
    *(s32 *)((u8 *)audioInfo + 0xC) = card->unkED70;
}

extern "C" s16 fn_800BDD7C(s32, s32, s32 *); /* scan a bit stream for its 0xFFF sync word */
/* Stream sizes indexed by [sampling frequency (unk1c)][bitrate index from the
 * header]; entries 0 and 15 are unused.  The first table is for a full-rate
 * stream, the second for the half-rate one (unk4). */
extern s16 sMp3FrameSizeFullRate[];
extern s16 sMp3FrameSizeHalfRate[];
#pragma opt_propagation off
#pragma use_lmw_stmw on
/* Set up an audio stream from the header stored in `header`: find the 0xFFF
 * sync word in the bit stream, take the rate bit, check that the 2-bit version
 * field reads 1, then decode the 16-bit field holding the bitrate index, the
 * sampling frequency and the channel count.  The bitrate index and frequency
 * pick a size out of the two tables and the rate bit and channel count a
 * second one; both go on the card.  Returns 0, or an error: 8 no sync word,
 * 0xD bad version, 0xE unusable bitrate, 0xF unusable frequency. */
extern "C" s32 parseAudioStreamHeader(void *stream, s32 header, s32 unused) {
    VFiPFCard *card = (VFiPFCard *)stream;
    s32 one;
    s32 zero = 0;
    s32 bitPosition = zero; /* where the reads pick up in header, in bits */
    s32 rateBit;
    s16 bitrateIndex;
    s32 freqMode;
    s32 frameSize, sizeWords;
    u32 headerFields;
    if (((s16 (*)(s32, s32, s32 *))fn_800BDD7C)(0x400, header, &bitPosition) == 0) return 8;
    one = 1;
    rateBit = ((s16 (*)(s32, s32, s32, s32 *))fn_800BDE18)(card->unk278, header, one, &bitPosition);
    if (((s16 (*)(s32, s32, s32, s32 *))fn_800BDE18)(card->unk278, header, 2, &bitPosition) != 1) return 0xD;
    if (rateBit == 0) card->unk4 = one; /* the stream runs at half rate */
    else card->unk4 = zero;
    one = 1;
    fn_800BDE18(card->unk278, header, one, &bitPosition); /* not used */
    headerFields = ((u32 (*)(s32, s32, s32, s32 *))fn_800BDE18)(card->unk278, header, 0x10, &bitPosition);
    bitrateIndex = (headerFields >> 12) & 15;
    if (bitrateIndex == 0) return 0xE;
    if (bitrateIndex == 15) return 0xE;
    freqMode = (headerFields >> 10) & 3;
    card->unk1c = freqMode;
    if ((s16)freqMode == 3) return 0xF;
    if ((s16)((headerFields >> 6) & 3) == 3) card->unk0 = one; /* mono */
    else card->unk0 = 2; /* stereo */
    if (card->unk4 == 0)
        frameSize = ((s16 (*)[16])sMp3FrameSizeFullRate)[card->unk1c][bitrateIndex] * 8;
    else
        frameSize = ((s16 (*)[16])sMp3FrameSizeHalfRate)[card->unk1c][bitrateIndex] * 8;
    sizeWords = (frameSize + 8) / 8; /* the size, rounded up, in 8-unit words */
    card->unkED70 = sizeWords;
    if ((frameSize + 8) & 7) card->unkED70 = sizeWords + 1;
    if (card->unk4 == 0)
        card->unkED74 = card->unk0 * 0x900;
    else
        card->unkED74 = card->unk0 * 0x480;
    return 0;
}
#pragma opt_propagation reset
extern "C" u8 lbl_802F34E8[];
extern "C" u8 lbl_8031C098[];
extern "C" { DECL_SECTION(".sdata") extern u8 lbl_80560DB0[]; }
#pragma push
#pragma use_lmw_stmw on
void fn_800BF048(void *arg0, u8 *arg1, u8 *arg2, u8 *arg3, u8 *arg4, u8 *arg5, s32 *arg6, u8 *arg7, s16 *arg_sp8, s16 *arg_spC, s16 *arg_sp10, s16 *arg_sp14, s16 *arg_sp18, s16 *arg_sp1C, s16 *arg_sp20) {
    volatile s32 sp1C;
    volatile s32 sp18;
    volatile s32 sp14;
    volatile s32 sp10;
    volatile s32 spC;
    volatile s32 sp8;
    s16 *var_r14_4;
    s16 *var_r16_2;
    s16 *var_r17_6;
    s16 *var_r22;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r11_2;
    s16 temp_r12;
    s16 temp_r12_12;
    s16 temp_r14_3;
    s16 temp_r16_2;
    s16 temp_r17;
    s16 temp_r19_2;
    s16 temp_r19_6;
    s16 temp_r19_7;
    s16 temp_r20;
    s16 temp_r24;
    s16 temp_r26_5;
    s16 temp_r26_6;
    s32 var_r0;
    s16 var_r0_2;
    s16 var_r0_4;
    s16 var_r0_5;
    s16 var_r15_2;
    s32 *var_r9;
    s32 temp_r0_11;
    s32 temp_r0_13;
    s32 temp_r0_19;
    s32 temp_r0_20;
    s32 temp_r0_3;
    s32 temp_r0_5;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r11;
    s32 temp_r11_4;
    s32 temp_r11_5;
    s32 temp_r11_6;
    s32 temp_r11_7;
    s32 temp_r12_11;
    s32 temp_r12_15;
    s32 temp_r12_17;
    s32 temp_r12_19;
    s32 temp_r12_20;
    s32 temp_r12_4;
    s32 temp_r12_6;
    s32 temp_r12_8;
    s32 temp_r12_9;
    s32 temp_r14;
    s32 temp_r14_7;
    s32 temp_r16_6;
    s32 temp_r16_7;
    s32 temp_r19;
    s32 temp_r20_2;
    s32 temp_r21;
    s32 temp_r21_2;
    s32 temp_r21_3;
    s32 temp_r21_4;
    s32 temp_r22_2;
    s32 temp_r22_7;
    s32 temp_r25;
    s32 temp_r25_3;
    s32 temp_r25_4;
    s32 temp_r25_5;
    s32 temp_r25_7;
    s32 temp_r25_8;
    s32 temp_r26_11;
    s32 temp_r26_3;
    s32 temp_r26_4;
    s32 temp_r26_8;
    s32 temp_r26_9;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r27_3;
    s32 temp_r27_5;
    s32 temp_r28;
    s32 temp_r28_3;
    s32 temp_r28_4;
    s32 temp_r28_6;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r29_3;
    s32 temp_r29_4;
    s32 temp_r30;
    s32 var_ctr;
    s32 var_ctr_10;
    s32 var_ctr_2;
    s32 var_ctr_5;
    s32 var_ctr_8;
    s32 var_ctr_9;
    s32 var_r0_3;
    s32 var_r0_6;
    s32 var_r12_10;
    s32 var_r12_3;
    s32 var_r12_4;
    s32 var_r16_3;
    s32 var_r17;
    s32 var_r17_3;
    s32 var_r17_5;
    s32 var_r18;
    s32 var_r18_2;
    s32 var_r18_3;
    s32 var_r18_5;
    s32 var_r21;
    s32 var_r21_3;
    s8 *var_r12_9;
    u16 temp_r0_15;
    u16 temp_r0_9;
    u16 temp_r12_10;
    u16 temp_r12_13;
    u16 temp_r12_16;
    u16 temp_r12_18;
    u16 temp_r12_21;
    u16 temp_r12_2;
    u16 temp_r12_5;
    u16 temp_r12_7;
    u16 temp_r17_2;
    u16 temp_r17_3;
    u16 temp_r17_4;
    u16 temp_r19_3;
    u16 temp_r19_4;
    u16 temp_r19_5;
    u32 temp_r0_10;
    u32 temp_r0_12;
    u32 temp_r0_16;
    u32 temp_r0_17;
    u32 temp_r0_18;
    u32 temp_r0_21;
    u32 temp_r0_4;
    u32 temp_r0_6;
    u32 temp_r11_3;
    u32 temp_r12_14;
    u32 temp_r12_3;
    u32 temp_r14_4;
    u32 temp_r14_5;
    u32 temp_r14_6;
    u32 temp_r16_3;
    u32 temp_r16_4;
    u32 temp_r16_5;
    u32 temp_r18;
    u32 temp_r18_2;
    u32 temp_r22_3;
    u32 temp_r22_4;
    u32 temp_r22_6;
    u32 temp_r26;
    u32 temp_r26_10;
    u32 temp_r26_2;
    u32 temp_r26_7;
    u32 temp_r27_4;
    u32 temp_r28_2;
    u32 temp_r28_5;
    u32 var_ctr_11;
    u32 var_ctr_12;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_ctr_6;
    u32 var_ctr_7;
    u32 var_r11_3;
    u32 var_r11_4;
    u32 var_r11_7;
    u8 *var_r11_2;
    u8 *var_r11_5;
    u8 *var_r11_6;
    u8 *var_r12_11;
    u8 *var_r12_2;
    u8 *var_r12_6;
    u8 *var_r12_8;
    u8 *var_r21_2;
    u8 temp_r0_14;
    u8 temp_r14_2;
    u8 temp_r15;
    u8 temp_r16;
    u8 temp_r22;
    s32 var_r16;
    s32 var_r17_4;
    u8 *temp_r14_8;
    u8 *temp_r20_3;
    u8 *temp_r21_5;
    u8 *temp_r22_5;
    u8 *temp_r25_2;
    u8 *temp_r25_6;
    u8 *var_r10;
    u8 *var_r11;
    u8 *var_r12;
    u8 *var_r12_12;
    u8 *var_r12_5;
    u8 *var_r12_7;
    u8 *var_r14;
    u8 *var_r14_2;
    u8 *var_r14_3;
    u8 *var_r14_5;
    u8 *var_r14_6;
    u8 *var_r15;
    u8 *var_r17_2;
    u8 *var_r18_4;

    u8 *table;
    table = lbl_802F34E8;
    var_r9 = arg6;
    var_r10 = arg7;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x9D8) == 0) {
        temp_r11 = M2C_FIELD(arg0, s32 *, 4);
        M2C_FIELD(arg0, s32 *, 0x9D8) = 1;
        if ((temp_r11 == 0) && ((s16) M2C_FIELD(arg0, s16 *, 0x1C) == 0)) {
            var_r14 = table + 0x5EC;
            M2C_FIELD(arg0, s32 *, 0x9C8) = 0x18;
            var_r15 = table + 0x6C8;
        } else if ((temp_r11 == 0) && ((s16) M2C_FIELD(arg0, s16 *, 0x1C) == 1)) {
            var_r14 = table + 0x618;
            M2C_FIELD(arg0, s32 *, 0x9C8) = 0x16;
            var_r15 = table + 0x710;
        } else if ((temp_r11 == 0) && ((s16) M2C_FIELD(arg0, s16 *, 0x1C) == 2)) {
            var_r14 = table + 0x644;
            M2C_FIELD(arg0, s32 *, 0x9C8) = 0x1F;
            var_r15 = table + 0x758;
        } else if ((temp_r11 == 1) && ((s16) M2C_FIELD(arg0, s16 *, 0x1C) == 0)) {
            var_r14 = table + 0x69C;
            M2C_FIELD(arg0, s32 *, 0x9C8) = 0x1D;
            var_r15 = table + 0x7A0;
        } else if ((temp_r11 == 1) && ((s16) M2C_FIELD(arg0, s16 *, 0x1C) == 1)) {
            var_r14 = table + 0x670;
            M2C_FIELD(arg0, s32 *, 0x9C8) = 0x1E;
            var_r15 = table + 0x7E8;
        } else {
            var_r14 = table + 0x69C;
            M2C_FIELD(arg0, s32 *, 0x9C8) = 0x1D;
            var_r15 = table + 0x830;
        }
        var_r12 = arg5;
        M2C_FIELD(arg4, s16 *, 0) = (s16) M2C_FIELD(var_r14, s16 *, 0);
        M2C_FIELD(arg4, s16 *, 2) = (s16) M2C_FIELD(var_r14, s16 *, 2);
        M2C_FIELD(arg4, s16 *, 4) = (s16) M2C_FIELD(var_r14, s16 *, 4);
        M2C_FIELD(arg4, s16 *, 6) = (s16) M2C_FIELD(var_r14, s16 *, 6);
        M2C_FIELD(arg4, s16 *, 8) = (s16) M2C_FIELD(var_r14, s16 *, 8);
        M2C_FIELD(arg4, s16 *, 0xA) = (s16) M2C_FIELD(var_r14, s16 *, 0xA);
        M2C_FIELD(arg4, s16 *, 0xC) = (s16) M2C_FIELD(var_r14, s16 *, 0xC);
        M2C_FIELD(arg4, s16 *, 0xE) = (s16) M2C_FIELD(var_r14, s16 *, 0xE);
        M2C_FIELD(arg4, s16 *, 0x10) = (s16) M2C_FIELD(var_r14, s16 *, 0x10);
        M2C_FIELD(arg4, s16 *, 0x12) = (s16) M2C_FIELD(var_r14, s16 *, 0x12);
        M2C_FIELD(arg4, s16 *, 0x14) = (s16) M2C_FIELD(var_r14, s16 *, 0x14);
        M2C_FIELD(arg4, s16 *, 0x16) = (s16) M2C_FIELD(var_r14, s16 *, 0x16);
        M2C_FIELD(arg4, s16 *, 0x18) = (s16) M2C_FIELD(var_r14, s16 *, 0x18);
        M2C_FIELD(arg4, s16 *, 0x1A) = (s16) M2C_FIELD(var_r14, s16 *, 0x1A);
        M2C_FIELD(arg4, s16 *, 0x1C) = (s16) M2C_FIELD(var_r14, s16 *, 0x1C);
        M2C_FIELD(arg4, s16 *, 0x1E) = (s16) M2C_FIELD(var_r14, s16 *, 0x1E);
        M2C_FIELD(arg4, s16 *, 0x20) = (s16) M2C_FIELD(var_r14, s16 *, 0x20);
        M2C_FIELD(arg4, s16 *, 0x22) = (s16) M2C_FIELD(var_r14, s16 *, 0x22);
        M2C_FIELD(arg4, s16 *, 0x24) = (s16) M2C_FIELD(var_r14, s16 *, 0x24);
        M2C_FIELD(arg4, s16 *, 0x26) = (s16) M2C_FIELD(var_r14, s16 *, 0x26);
        M2C_FIELD(arg4, s16 *, 0x28) = (s16) M2C_FIELD(var_r14, s16 *, 0x28);
        for (var_ctr = 0; var_ctr < 2; var_ctr++) {
            M2C_FIELD(var_r12, s16 *, 0) = (s16) M2C_FIELD(var_r15, s16 *, 0);
            M2C_FIELD(var_r12, s16 *, 2) = (s16) M2C_FIELD(var_r15, s16 *, 2);
            M2C_FIELD(var_r12, s16 *, 4) = (s16) M2C_FIELD(var_r15, s16 *, 4);
            M2C_FIELD(var_r12, s16 *, 6) = (s16) M2C_FIELD(var_r15, s16 *, 6);
            M2C_FIELD(var_r12, s16 *, 8) = (s16) M2C_FIELD(var_r15, s16 *, 8);
            M2C_FIELD(var_r12, s16 *, 0xA) = (s16) M2C_FIELD(var_r15, s16 *, 0xA);
            M2C_FIELD(var_r12, s16 *, 0xC) = (s16) M2C_FIELD(var_r15, s16 *, 0xC);
            M2C_FIELD(var_r12, s16 *, 0xE) = (s16) M2C_FIELD(var_r15, s16 *, 0xE);
            M2C_FIELD(var_r12, s16 *, 0x10) = (s16) M2C_FIELD(var_r15, s16 *, 0x10);
            M2C_FIELD(var_r12, s16 *, 0x12) = (s16) M2C_FIELD(var_r15, s16 *, 0x12);
            M2C_FIELD(var_r12, s16 *, 0x14) = (s16) M2C_FIELD(var_r15, s16 *, 0x14);
            M2C_FIELD(var_r12, s16 *, 0x16) = (s16) M2C_FIELD(var_r15, s16 *, 0x16);
            M2C_FIELD(var_r12, s16 *, 0x18) = (s16) M2C_FIELD(var_r15, s16 *, 0x18);
            M2C_FIELD(var_r12, s16 *, 0x1A) = (s16) M2C_FIELD(var_r15, s16 *, 0x1A);
            M2C_FIELD(var_r12, s16 *, 0x1C) = (s16) M2C_FIELD(var_r15, s16 *, 0x1C);
            M2C_FIELD(var_r12, s16 *, 0x1E) = (s16) M2C_FIELD(var_r15, s16 *, 0x1E);
            M2C_FIELD(var_r12, s16 *, 0x20) = (s16) M2C_FIELD(var_r15, s16 *, 0x20);
            temp_r0 = M2C_FIELD(var_r15, s16 *, 0x22);
            var_r15 += 0x24;
            M2C_FIELD(var_r12, s16 *, 0x22) = temp_r0;
            var_r12 += 0x24;
            }
        M2C_FIELD(arg0, s32 *, 0x9BC) = (s32) M2C_FIELD(arg4, s16 *, 0x28);
        M2C_FIELD(arg0, s32 *, 0x9C4) = (s32) M2C_FIELD(arg5, s16 *, 0x46);
        M2C_FIELD(arg0, u32 *, 0x9C0) = (u32) (M2C_FIELD(arg5, s16 *, 0x46) / 3);
    }
    sp14 = 0;
loop_236:
    if (sp14 < (s8) M2C_FIELD(arg0, u8 *, 0)) {
        temp_r0_2 = *arg_sp14;
        if (M2C_FIELD(arg0, s16 *, 0x1E) & 2) {
            var_r15_2 = *arg_spC - 2;
        } else {
            var_r15_2 = *arg_spC;
        }
        if (var_r15_2 < 0) {
            var_r15_2 = 0;
        }
        temp_r14 = *var_r9;
        temp_r15 = *(table + 0x400 + var_r15_2);
        temp_r24 = *(s16 *)(lbl_80560DB0 + ((var_r15_2 * 2) & 6));
        if (temp_r14 & 7) {
            if ((s32) M2C_FIELD(arg0, s32 *, 0x9D0) == 0) {
                var_r12_2 = arg1;
                M2C_FIELD(arg0, s32 *, 0x9D0) = 1;
                var_r17 = 0;
loop_39:
                if (var_r17 < (s32) M2C_FIELD(arg0, s32 *, 0x9BC)) {
                    var_r14_2 = arg4;
                    var_r16 = 0;
                    for (var_ctr_2 = 0; var_ctr_2 < 3; var_ctr_2++) {
                        if (var_r17 < (s16) M2C_FIELD(var_r14_2, s16 *, 0)) break;
                        var_r16 += 1;
                        if (var_r17 < (s16) M2C_FIELD(var_r14_2, s16 *, 2)) break;
                        var_r16 += 1;
                        if (var_r17 < (s16) M2C_FIELD(var_r14_2, s16 *, 4)) break;
                        var_r16 += 1;
                        if (var_r17 < (s16) M2C_FIELD(var_r14_2, s16 *, 6)) break;
                        var_r16 += 1;
                        if (var_r17 < (s16) M2C_FIELD(var_r14_2, s16 *, 8)) break;
                        var_r16 += 1;
                        if (var_r17 < (s16) M2C_FIELD(var_r14_2, s16 *, 0xA)) break;
                        var_r16 += 1;
                        if (var_r17 < (s16) M2C_FIELD(var_r14_2, s16 *, 0xC)) break;
                        var_r14_2 += 0xE;
                        var_r16 += 1;
                    }
                    *var_r12_2 = var_r16;
                    var_r17 += 1;
                    var_r12_2 += 1;
                    goto loop_39;
                }
            }
            if (temp_r15 > 0x33U) {
                var_r11 = var_r10;
                var_r12_3 = 0;
loop_43:
                if (var_r12_3 < (s32) M2C_FIELD(arg0, s32 *, 0x9BC)) {
                    M2C_FIELD(var_r11, s32 *, 0x1B00) = 0;
                    var_r11 += 4;
                    var_r12_3 += 1;
                    goto loop_43;
                }
            } else {
                var_r16_2 = arg_sp8;
                var_r17_2 = var_r10;
                var_r11_2 = arg1;
                var_r21 = 0;
loop_74:
                if (var_r21 < (s32) M2C_FIELD(arg0, s32 *, 0x9BC)) {
                    temp_r20 = *var_r16_2;
                    var_r0 = temp_r20;
                    if (temp_r20 == 0) {
                        M2C_FIELD(var_r17_2, s32 *, 0x1B00) = 0;
                    } else {
                        temp_r14_2 = *var_r11_2;
                        temp_r12 = ((s8) *(table + 0x500 + temp_r14_2) * *arg_sp20) + *(s16 *)((u8 *)arg_sp18 + (temp_r14_2 * 2));
                        temp_r14_3 = *(s16 *)(table + 0x518 + (temp_r0_2 * 0x46) + (temp_r12 * 2));
                        if (temp_r20 < 0) {
                            var_r0 = -temp_r20;
                        }
                        if (var_r0 > 0x1FFF) {
                            var_r0 = 0x1FFF;
                        }
                        temp_r12_2 = temp_r15 + *(table + 0x5A4 + (temp_r0_2 * 0x23) + temp_r12);
                        if (!(var_r0 & 0x1F00)) {
                            temp_r0_3 = *(s32 *)(table + (var_r0 * 4));
                            if (temp_r14_3 == 1) {
                                temp_r12_3 = temp_r0_3 * temp_r24;
                                temp_r12_4 = ((s32)(((s64)temp_r0_3 * (s64)temp_r24) >> 20));
                                if (temp_r12_2 > 0x14U) {
                                    var_r12_4 = temp_r12_4 >> (temp_r12_2 - 0x14);
                                } else {
                                    var_r12_4 = temp_r12_4 << (0x14 - temp_r12_2);
                                }
                            } else {
                                temp_r25 = (s32) (temp_r24 * temp_r14_3) >> 4;
                                if (temp_r12_2 > 0x14U) {
                                    temp_r14_4 = temp_r25 * temp_r0_3;
                                    temp_r12_5 = temp_r12_2 - 8;
                                    temp_r12_6 = (((temp_r14_4 << 8) | (temp_r14_4 >> 0x18U)) & ~0xFFFFFF00) | (((s32)(((s64)(temp_r25) * (s64)(temp_r0_3)) >> 32)) << 8);
                                    if (temp_r12_5 < 0x14U) {
                                        var_r12_4 = temp_r12_6 << (0x14 - temp_r12_5);
                                    } else {
                                        var_r12_4 = temp_r12_6 >> (temp_r12_5 - 0x14);
                                    }
                                } else {
                                    temp_r14_5 = temp_r25 * temp_r0_3;
                                    temp_r12_7 = temp_r12_2 - 4;
                                    temp_r12_8 = ((s32)(((s64)temp_r25 * (s64)temp_r0_3) >> 20));
                                    if (temp_r12_7 < 0x14U) {
                                        var_r12_4 = temp_r12_8 << (0x14 - temp_r12_7);
                                    } else {
                                        var_r12_4 = temp_r12_8 >> (temp_r12_7 - 0x14);
                                    }
                                }
                            }
                        } else {
                            temp_r29 = var_r0 * var_r0;
                            temp_r25_2 = lbl_8031C098 + ((var_r0 >> 8) * 0x10);
                            temp_r28 = M2C_FIELD(temp_r25_2, s32 *, 0);
                            temp_r27 = M2C_FIELD(temp_r25_2, s32 *, 4);
                            temp_r0_4 = temp_r29 * temp_r28;
                            temp_r28_2 = temp_r27 * var_r0;
                            temp_r0_5 = ((s32) (((s32)(((s64)temp_r29 * (s64)temp_r28) >> 20)) + ((s32)(((s64)temp_r27 * (s64)var_r0) >> 20)) + M2C_FIELD(temp_r25_2, s32 *, 8)) >> 4) + M2C_FIELD(temp_r25_2, s32 *, 0xC);
                            if (temp_r14_3 == 1) {
                                temp_r12_9 = temp_r0_5 * temp_r24;
                                if (temp_r12_2 > 0x14U) {
                                    var_r12_4 = temp_r12_9 >> (temp_r12_2 - 0x14);
                                } else {
                                    var_r12_4 = temp_r12_9 << (0x14 - temp_r12_2);
                                }
                            } else {
                                temp_r25_3 = temp_r24 * temp_r14_3;
                                temp_r12_10 = temp_r12_2 - 8;
                                temp_r14_6 = temp_r25_3 * temp_r0_5;
                                temp_r14_7 = (((temp_r14_6 << 0x18) | (temp_r14_6 >> 8U)) & ~0xFF000000) | (((s32)(((s64)(temp_r25_3) * (s64)(temp_r0_5)) >> 32)) << 0x18);
                                var_r12_4 = temp_r14_7 >> (temp_r12_10 - 0x14);
                                if (temp_r12_10 < 0x14U) {
                                    var_r12_4 = temp_r14_7 << (0x14 - temp_r12_10);
                                }
                            }
                        }
                        if (temp_r20 < 0) {
                            M2C_FIELD(var_r17_2, s32 *, 0x1B00) = (s32) -var_r12_4;
                        } else {
                            M2C_FIELD(var_r17_2, s32 *, 0x1B00) = var_r12_4;
                        }
                    }
                    var_r16_2 += 2;
                    var_r17_2 += 4;
                    var_r21 += 1;
                    var_r11_2 += 1;
                    goto loop_74;
                }
                var_r12_5 = var_r10 + (var_r21 * 4);
                var_r11_3 = 0x240 - var_r21;
                if (var_r21 < 0x240) {
                    temp_r0_6 = var_r11_3 >> 3U;
                    var_ctr_3 = temp_r0_6;
                    if (temp_r0_6 != 0) {
                        do {
                            M2C_FIELD(var_r12_5, s32 *, 0x1B00) = 0;
                            M2C_FIELD(var_r12_5, s32 *, 0x1B04) = 0;
                            M2C_FIELD(var_r12_5, s32 *, 0x1B08) = 0;
                            M2C_FIELD(var_r12_5, s32 *, 0x1B0C) = 0;
                            M2C_FIELD(var_r12_5, s32 *, 0x1B10) = 0;
                            M2C_FIELD(var_r12_5, s32 *, 0x1B14) = 0;
                            M2C_FIELD(var_r12_5, s32 *, 0x1B18) = 0;
                            M2C_FIELD(var_r12_5, s32 *, 0x1B1C) = 0;
                            var_r12_5 += 0x20;
                            var_ctr_3 -= 1;
                        } while (var_ctr_3 != 0);
                        var_r11_3 &= 7;
                        if (var_r11_3 != 0) {
                            goto block_79;
                        }
                    } else {
block_79:
                        var_ctr_4 = var_r11_3;
                        do {
                            M2C_FIELD(var_r12_5, s32 *, 0x1B00) = 0;
                            var_r12_5 += 4;
                            var_ctr_4 -= 1;
                        } while (var_ctr_4 != 0);
                    }
                }
            }
        } else if (temp_r14 & 0x10) {
            sp8 = -1;
            spC = -1;
            sp10 = -1;
            if ((s32) M2C_FIELD(arg0, s32 *, 0x9D4) == 0) {
                var_r12_6 = arg2;
                M2C_FIELD(arg0, s32 *, 0x9D4) = 1;
                var_r17_3 = 0;
loop_97:
                if (var_r17_3 < (s32) M2C_FIELD(arg0, s32 *, 0x9C4)) {
                    var_r14_3 = arg5;
                    var_r18 = 0;
                    var_ctr_5 = 4;
loop_86:
                    if (var_r17_3 >= (s16) M2C_FIELD(var_r14_3, s16 *, 0)) {
                        var_r18 += 1;
                        if (var_r17_3 >= (s16) M2C_FIELD(var_r14_3, s16 *, 2)) {
                            var_r18 += 1;
                            if (var_r17_3 >= (s16) M2C_FIELD(var_r14_3, s16 *, 4)) {
                                var_r18 += 1;
                                if (var_r17_3 >= (s16) M2C_FIELD(var_r14_3, s16 *, 6)) {
                                    var_r18 += 1;
                                    if (var_r17_3 >= (s16) M2C_FIELD(var_r14_3, s16 *, 8)) {
                                        var_r18 += 1;
                                        if (var_r17_3 >= (s16) M2C_FIELD(var_r14_3, s16 *, 0xA)) {
                                            var_r18 += 1;
                                            if (var_r17_3 >= (s16) M2C_FIELD(var_r14_3, s16 *, 0xC)) {
                                                var_r18 += 1;
                                                if (var_r17_3 >= (s16) M2C_FIELD(var_r14_3, s16 *, 0xE)) {
                                                    var_r18 += 1;
                                                    if (var_r17_3 >= (s16) M2C_FIELD(var_r14_3, s16 *, 0x10)) {
                                                        var_r14_3 += 0x12;
                                                        var_r18 += 1;
                                                        var_ctr_5 -= 1;
                                                        if (var_ctr_5 != 0) {
                                                            goto loop_86;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    var_r17_3 += 1;
                    *var_r12_6 = (var_r18 % 3) + ((var_r18 / 3) * 0x10);
                    var_r12_6 += 1;
                    goto loop_97;
                }
            }
            var_r14_4 = arg_sp8;
            var_r21_2 = arg2;
            var_r18_2 = 0;
loop_130:
            if (var_r18_2 < (s32) M2C_FIELD(arg0, s32 *, 0x9C4)) {
                temp_r17 = *var_r14_4;
                var_r0_2 = temp_r17;
                if (temp_r17 > 0x1FFF) {
                    var_r0_2 = 0x1FFF;
                }
                temp_r22 = *var_r21_2;
                temp_r19 = (temp_r22 * 4) & 0x3C;
                temp_r20_2 = temp_r22 & 0xF;
                temp_r12_11 = *(&sp8 + temp_r19) + 1;
                *(&sp8 + temp_r19) = temp_r12_11;
                if ((temp_r15 > 0x33U) || (var_r0_2 == 0)) {
                    *(s32 *)(var_r10 + (temp_r20_2 * 0x900) + (temp_r12_11 * 4)) = 0;
                } else {
                    temp_r22_2 = temp_r20_2 * 2;
                    temp_r19_2 = *((((temp_r22 >> 4U) & 0xF) * 6) + (temp_r22_2 + arg_sp1C));
                    temp_r11_2 = *(s16 *)(table + 0x518 + (temp_r0_2 * 0x46) + (temp_r19_2 * 2));
                    if (var_r0_2 < 0) {
                        var_r0_2 = -var_r0_2;
                    }
                    temp_r19_3 = *(table + 0x5A4 + (temp_r0_2 * 0x23) + temp_r19_2) + ((s16) (*(s16 *)((u8 *)arg_sp10 + temp_r22_2) * 2) + temp_r15);
                    if (var_r0_2 > 0x1FFF) {
                        var_r0_2 = 0x1FFF;
                    }
                    if (!(var_r0_2 & 0x1F00)) {
                        temp_r0_7 = *(s32 *)(table + (var_r0_2 * 4));
                        if (temp_r11_2 == 1) {
                            temp_r11_3 = temp_r0_7 * temp_r24;
                            temp_r11_4 = ((s32)(((s64)temp_r0_7 * (s64)temp_r24) >> 20));
                            if (temp_r19_3 > 0x14U) {
                                var_r0_3 = temp_r11_4 >> (temp_r19_3 - 0x14);
                            } else {
                                var_r0_3 = temp_r11_4 << (0x14 - temp_r19_3);
                            }
                        } else {
                            temp_r11_5 = (s32) (temp_r24 * temp_r11_2) >> 4;
                            if (temp_r19_3 > 0x14U) {
                                temp_r22_3 = temp_r11_5 * temp_r0_7;
                                temp_r19_4 = temp_r19_3 - 8;
                                temp_r11_6 = (((temp_r22_3 << 8) | (temp_r22_3 >> 0x18U)) & ~0xFFFFFF00) | (((s32)(((s64)(temp_r11_5) * (s64)(temp_r0_7)) >> 32)) << 8);
                                if (temp_r19_4 < 0x14U) {
                                    var_r0_3 = temp_r11_6 << (0x14 - temp_r19_4);
                                } else {
                                    var_r0_3 = temp_r11_6 >> (temp_r19_4 - 0x14);
                                }
                            } else {
                                temp_r22_4 = temp_r11_5 * temp_r0_7;
                                temp_r19_5 = temp_r19_3 - 4;
                                temp_r11_7 = ((s32)(((s64)temp_r11_5 * (s64)temp_r0_7) >> 20));
                                if (temp_r19_5 < 0x14U) {
                                    var_r0_3 = temp_r11_7 << (0x14 - temp_r19_5);
                                } else {
                                    var_r0_3 = temp_r11_7 >> (temp_r19_5 - 0x14);
                                }
                            }
                        }
                    } else {
                        temp_r22_5 = lbl_8031C098 + ((var_r0_2 >> 8) * 0x10);
                        temp_r29_2 = var_r0_2 * var_r0_2;
                        temp_r28_3 = M2C_FIELD(temp_r22_5, s32 *, 0);
                        temp_r27_2 = M2C_FIELD(temp_r22_5, s32 *, 4);
                        temp_r26 = temp_r29_2 * temp_r28_3;
                        temp_r26_2 = temp_r27_2 * var_r0_2;
                        temp_r26_3 = ((s32) (((s32)(((s64)temp_r29_2 * (s64)temp_r28_3) >> 20)) + ((s32)(((s64)temp_r27_2 * (s64)var_r0_2) >> 20)) + M2C_FIELD(temp_r22_5, s32 *, 8)) >> 4) + M2C_FIELD(temp_r22_5, s32 *, 0xC);
                        if (temp_r11_2 == 1) {
                            temp_r0_8 = temp_r26_3 * temp_r24;
                            if (temp_r19_3 > 0x14U) {
                                var_r0_3 = temp_r0_8 >> (temp_r19_3 - 0x14);
                            } else {
                                var_r0_3 = temp_r0_8 << (0x14 - temp_r19_3);
                            }
                        } else {
                            temp_r25_4 = temp_r24 * temp_r11_2;
                            temp_r0_9 = temp_r19_3 - 8;
                            temp_r22_6 = temp_r25_4 * temp_r26_3;
                            temp_r22_7 = (((temp_r22_6 << 0x18) | (temp_r22_6 >> 8U)) & ~0xFF000000) | (((s32)(((s64)(temp_r25_4) * (s64)(temp_r26_3)) >> 32)) << 0x18);
                            var_r0_3 = temp_r22_7 >> (temp_r0_9 - 0x14);
                            if (temp_r0_9 < 0x14U) {
                                var_r0_3 = temp_r22_7 << (0x14 - temp_r0_9);
                            }
                        }
                    }
                    if (temp_r17 < 0) {
                        *(s32 *)(var_r10 + (temp_r20_2 * 0x900) + (temp_r12_11 * 4)) = -var_r0_3;
                    } else {
                        *(s32 *)(var_r10 + (temp_r20_2 * 0x900) + (temp_r12_11 * 4)) = var_r0_3;
                    }
                }
                var_r14_4 += 2;
                var_r18_2 += 1;
                var_r21_2 += 1;
                goto loop_130;
            }
            temp_r18 = var_r18_2 / 3;
            var_r11_4 = 0xC0 - temp_r18;
            var_r12_7 = var_r10 + (temp_r18 * 4);
            if ((s32) temp_r18 < 0xC0) {
                temp_r0_10 = var_r11_4 >> 3U;
                var_ctr_6 = temp_r0_10;
                if (temp_r0_10 != 0) {
                    do {
                        M2C_FIELD(var_r12_7, s32 *, 0) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x900) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x1200) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 4) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x904) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x1204) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 8) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x908) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x1208) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0xC) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x90C) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x120C) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x10) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x910) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x1210) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x14) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x914) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x1214) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x18) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x918) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x1218) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x1C) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x91C) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x121C) = 0;
                        var_r12_7 += 0x20;
                        var_ctr_6 -= 1;
                    } while (var_ctr_6 != 0);
                    var_r11_4 &= 7;
                    if (var_r11_4 != 0) {
                        goto block_135;
                    }
                } else {
block_135:
                    var_ctr_7 = var_r11_4;
                    do {
                        M2C_FIELD(var_r12_7, s32 *, 0) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x900) = 0;
                        M2C_FIELD(var_r12_7, s32 *, 0x1200) = 0;
                        var_r12_7 += 4;
                        var_ctr_7 -= 1;
                    } while (var_ctr_7 != 0);
                }
            }
        } else {
            sp8 = 0xB;
            spC = 0xB;
            sp10 = 0xB;
            if ((s32) M2C_FIELD(arg0, s32 *, 0x9CC) == 0) {
                var_r12_8 = arg3;
                M2C_FIELD(arg0, s32 *, 0x9CC) = 1;
                var_r16_3 = 0;
                do {
                    var_r14_5 = arg4;
                    var_r17_4 = 0;
                    var_ctr_8 = 3;
loop_141:
                    if (var_r16_3 >= (s16) M2C_FIELD(var_r14_5, s16 *, 0)) {
                        var_r17_4 += 1;
                        if (var_r16_3 >= (s16) M2C_FIELD(var_r14_5, s16 *, 2)) {
                            var_r17_4 += 1;
                            if (var_r16_3 >= (s16) M2C_FIELD(var_r14_5, s16 *, 4)) {
                                var_r17_4 += 1;
                                if (var_r16_3 >= (s16) M2C_FIELD(var_r14_5, s16 *, 6)) {
                                    var_r17_4 += 1;
                                    if (var_r16_3 >= (s16) M2C_FIELD(var_r14_5, s16 *, 8)) {
                                        var_r17_4 += 1;
                                        if (var_r16_3 >= (s16) M2C_FIELD(var_r14_5, s16 *, 0xA)) {
                                            var_r17_4 += 1;
                                            if (var_r16_3 >= (s16) M2C_FIELD(var_r14_5, s16 *, 0xC)) {
                                                var_r14_5 += 0xE;
                                                var_r17_4 += 1;
                                                var_ctr_8 -= 1;
                                                if (var_ctr_8 != 0) {
                                                    goto loop_141;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    var_r16_3 += 1;
                    *var_r12_8 = var_r17_4;
                    var_r12_8 += 1;
                } while (var_r16_3 < 0x24);
                var_r12_9 = (s8 *)(arg3 + 0x24);
                var_r17_5 = 0x24;
loop_163:
                if (var_r17_5 < (s32) M2C_FIELD(arg0, s32 *, 0x9C4)) {
                    var_r14_6 = arg5;
                    var_r18_3 = 0;
                    var_ctr_9 = 4;
loop_152:
                    if (var_r17_5 >= (s16) M2C_FIELD(var_r14_6, s16 *, 0)) {
                        var_r18_3 += 1;
                        if (var_r17_5 >= (s16) M2C_FIELD(var_r14_6, s16 *, 2)) {
                            var_r18_3 += 1;
                            if (var_r17_5 >= (s16) M2C_FIELD(var_r14_6, s16 *, 4)) {
                                var_r18_3 += 1;
                                if (var_r17_5 >= (s16) M2C_FIELD(var_r14_6, s16 *, 6)) {
                                    var_r18_3 += 1;
                                    if (var_r17_5 >= (s16) M2C_FIELD(var_r14_6, s16 *, 8)) {
                                        var_r18_3 += 1;
                                        if (var_r17_5 >= (s16) M2C_FIELD(var_r14_6, s16 *, 0xA)) {
                                            var_r18_3 += 1;
                                            if (var_r17_5 >= (s16) M2C_FIELD(var_r14_6, s16 *, 0xC)) {
                                                var_r18_3 += 1;
                                                if (var_r17_5 >= (s16) M2C_FIELD(var_r14_6, s16 *, 0xE)) {
                                                    var_r18_3 += 1;
                                                    if (var_r17_5 >= (s16) M2C_FIELD(var_r14_6, s16 *, 0x10)) {
                                                        var_r14_6 += 0x12;
                                                        var_r18_3 += 1;
                                                        var_ctr_9 -= 1;
                                                        if (var_ctr_9 != 0) {
                                                            goto loop_152;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    var_r17_5 += 1;
                    *var_r12_9 = (var_r18_3 % 3) + ((var_r18_3 / 3) * 0x10);
                    var_r12_9 += 1;
                    goto loop_163;
                }
            }
            var_r17_6 = arg_sp8;
            var_r18_4 = var_r10;
            var_r11_5 = arg3;
            temp_r20_3 = table + 0x518 + (temp_r0_2 * 0x46);
            temp_r14_8 = table + 0x5A4 + (temp_r0_2 * 0x23);
            var_ctr_10 = 0x24;
            do {
                temp_r19_6 = *var_r17_6;
                var_r0_4 = temp_r19_6;
                if ((temp_r15 > 0x33U) || (temp_r19_6 == 0)) {
                    M2C_FIELD(var_r18_4, s32 *, 0x1B00) = 0;
                } else {
                    temp_r16 = *var_r11_5;
                    temp_r12_12 = ((s8) *(table + 0x500 + temp_r16) * *arg_sp20) + *(s16 *)((u8 *)arg_sp18 + (temp_r16 * 2));
                    temp_r16_2 = *(s16 *)(temp_r20_3 + (temp_r12_12 * 2));
                    if (temp_r19_6 < 0) {
                        var_r0_4 = -temp_r19_6;
                    }
                    if (var_r0_4 > 0x1FFF) {
                        var_r0_4 = 0x1FFF;
                    }
                    temp_r12_13 = temp_r15 + *(temp_r14_8 + temp_r12_12);
                    if (temp_r12_13 > 0x33U) {
                        M2C_FIELD(var_r18_4, s32 *, 0x1B00) = 0;
                    } else {
                        if (var_r0_4 > 0x1FFF) {
                            var_r0_4 = 0x1FFF;
                        }
                        if (!(var_r0_4 & 0x1F00)) {
                            temp_r0_11 = *(s32 *)(table + (var_r0_4 * 4));
                            if (temp_r16_2 == 1) {
                                temp_r12_14 = temp_r0_11 * temp_r24;
                                temp_r12_15 = ((s32)(((s64)temp_r0_11 * (s64)temp_r24) >> 20));
                                if (temp_r12_13 > 0x14U) {
                                    var_r12_10 = temp_r12_15 >> (temp_r12_13 - 0x14);
                                } else {
                                    var_r12_10 = temp_r12_15 << (0x14 - temp_r12_13);
                                }
                            } else {
                                temp_r25_5 = (s32) (temp_r24 * temp_r16_2) >> 4;
                                if (temp_r12_13 > 0x14U) {
                                    temp_r16_3 = temp_r25_5 * temp_r0_11;
                                    temp_r12_16 = temp_r12_13 - 8;
                                    temp_r12_17 = (((temp_r16_3 << 8) | (temp_r16_3 >> 0x18U)) & ~0xFFFFFF00) | (((s32)(((s64)(temp_r25_5) * (s64)(temp_r0_11)) >> 32)) << 8);
                                    if (temp_r12_16 < 0x14U) {
                                        var_r12_10 = temp_r12_17 << (0x14 - temp_r12_16);
                                    } else {
                                        var_r12_10 = temp_r12_17 >> (temp_r12_16 - 0x14);
                                    }
                                } else {
                                    temp_r16_4 = temp_r25_5 * temp_r0_11;
                                    temp_r12_18 = temp_r12_13 - 4;
                                    temp_r12_19 = ((s32)(((s64)temp_r25_5 * (s64)temp_r0_11) >> 20));
                                    if (temp_r12_18 < 0x14U) {
                                        var_r12_10 = temp_r12_19 << (0x14 - temp_r12_18);
                                    } else {
                                        var_r12_10 = temp_r12_19 >> (temp_r12_18 - 0x14);
                                    }
                                }
                            }
                        } else {
                            temp_r29_3 = var_r0_4 * var_r0_4;
                            temp_r25_6 = lbl_8031C098 + ((var_r0_4 >> 8) * 0x10);
                            temp_r28_4 = M2C_FIELD(temp_r25_6, s32 *, 0);
                            temp_r27_3 = M2C_FIELD(temp_r25_6, s32 *, 4);
                            temp_r0_12 = temp_r29_3 * temp_r28_4;
                            temp_r28_5 = temp_r27_3 * var_r0_4;
                            temp_r0_13 = ((s32) (((s32)(((s64)temp_r29_3 * (s64)temp_r28_4) >> 20)) + ((s32)(((s64)temp_r27_3 * (s64)var_r0_4) >> 20)) + M2C_FIELD(temp_r25_6, s32 *, 8)) >> 4) + M2C_FIELD(temp_r25_6, s32 *, 0xC);
                            if (temp_r16_2 == 1) {
                                temp_r12_20 = temp_r0_13 * temp_r24;
                                if (temp_r12_13 > 0x14U) {
                                    var_r12_10 = temp_r12_20 >> (temp_r12_13 - 0x14);
                                } else {
                                    var_r12_10 = temp_r12_20 << (0x14 - temp_r12_13);
                                }
                            } else {
                                temp_r25_7 = temp_r24 * temp_r16_2;
                                temp_r12_21 = temp_r12_13 - 8;
                                temp_r16_5 = temp_r25_7 * temp_r0_13;
                                temp_r16_6 = (((temp_r16_5 << 0x18) | (temp_r16_5 >> 8U)) & ~0xFF000000) | (((s32)(((s64)(temp_r25_7) * (s64)(temp_r0_13)) >> 32)) << 0x18);
                                var_r12_10 = temp_r16_6 >> (temp_r12_21 - 0x14);
                                if (temp_r12_21 < 0x14U) {
                                    var_r12_10 = temp_r16_6 << (0x14 - temp_r12_21);
                                }
                            }
                        }
                        if (temp_r19_6 < 0) {
                            M2C_FIELD(var_r18_4, s32 *, 0x1B00) = (s32) -var_r12_10;
                        } else {
                            M2C_FIELD(var_r18_4, s32 *, 0x1B00) = var_r12_10;
                        }
                    }
                }
                var_r17_6 += 2;
                var_r18_4 += 4;
                var_r11_5 += 1;
                var_ctr_10 -= 1;
            } while (var_ctr_10 != 0);
            var_r12_11 = arg3 + 0x24;
            var_r18_5 = 0x24;
            var_r22 = arg_sp8 + 0x24;
            var_r11_6 = arg2 + 0x24;
loop_228:
            if (var_r18_5 < (s32) M2C_FIELD(arg0, s32 *, 0x9C4)) {
                temp_r0_14 = *var_r12_11;
                temp_r19_7 = *var_r22;
                temp_r21 = (temp_r0_14 * 4) & 0x3C;
                temp_r16_7 = temp_r0_14 & 0xF;
                var_r0_5 = temp_r19_7;
                temp_r25_8 = *(&sp8 + temp_r21) + 1;
                *(&sp8 + temp_r21) = temp_r25_8;
                if ((temp_r15 > 0x33U) || (temp_r19_7 == 0)) {
                    *(s32 *)(var_r10 + (temp_r16_7 * 0x900) + (temp_r25_8 * 4)) = 0;
                } else {
                    temp_r26_4 = temp_r16_7 * 2;
                    temp_r26_5 = *((((s32) *var_r11_6 >> 4) * 6) + (temp_r26_4 + arg_sp1C));
                    temp_r26_6 = *(temp_r20_3 + (temp_r26_5 * 2));
                    temp_r17_2 = *(temp_r14_8 + temp_r26_5) + ((s16) (*(s16 *)((u8 *)arg_sp10 + temp_r26_4) * 2) + temp_r15);
                    if (temp_r17_2 > 0x33U) {
                        *(s32 *)(var_r10 + (temp_r16_7 * 0x900) + (temp_r25_8 * 4)) = 0;
                    } else {
                        if (temp_r19_7 > 0x1FFF) {
                            var_r0_5 = 0x1FFF;
                        }
                        if (!(var_r0_5 & 0x1F00)) {
                            temp_r21_2 = *(s32 *)(table + (var_r0_5 * 4));
                            if (temp_r26_6 == 1) {
                                temp_r26_7 = temp_r21_2 * temp_r24;
                                temp_r21_3 = ((s32)(((s64)temp_r21_2 * (s64)temp_r24) >> 20));
                                if (temp_r17_2 > 0x14U) {
                                    var_r0_6 = temp_r21_3 >> (temp_r17_2 - 0x14);
                                } else {
                                    var_r0_6 = temp_r21_3 << (0x14 - temp_r17_2);
                                }
                            } else {
                                temp_r26_8 = (s32) (temp_r24 * temp_r26_6) >> 4;
                                if (temp_r17_2 > 0x14U) {
                                    temp_r0_15 = temp_r17_2 - 8;
                                    temp_r27_4 = temp_r26_8 * temp_r21_2;
                                    temp_r21_4 = (((temp_r27_4 << 8) | (temp_r27_4 >> 0x18U)) & ~0xFFFFFF00) | (((s32)(((s64)(temp_r26_8) * (s64)(temp_r21_2)) >> 32)) << 8);
                                    if (temp_r0_15 < 0x14U) {
                                        var_r0_6 = temp_r21_4 << (0x14 - temp_r0_15);
                                    } else {
                                        var_r0_6 = temp_r21_4 >> (temp_r0_15 - 0x14);
                                    }
                                } else {
                                    temp_r0_16 = temp_r26_8 * temp_r21_2;
                                    temp_r17_3 = temp_r17_2 - 4;
                                    temp_r26_9 = ((s32)(((s64)temp_r26_8 * (s64)temp_r21_2) >> 20));
                                    var_r21_3 = temp_r26_9 >> (temp_r17_3 - 0x14);
                                    if (temp_r17_3 < 0x14U) {
                                        var_r21_3 = temp_r26_9 << (0x14 - temp_r17_3);
                                    }
                                    var_r0_6 = var_r21_3 << (0x14 - temp_r17_3);
                                }
                            }
                        } else {
                            temp_r21_5 = lbl_8031C098 + ((var_r0_5 >> 8) * 0x10);
                            temp_r28_6 = var_r0_5 * var_r0_5;
                            temp_r29_4 = M2C_FIELD(temp_r21_5, s32 *, 0);
                            sp18 = M2C_FIELD(temp_r21_5, s32 *, 8);
                            temp_r30 = M2C_FIELD(temp_r21_5, s32 *, 4);
                            sp1C = M2C_FIELD(temp_r21_5, s32 *, 0xC);
                            temp_r0_17 = temp_r28_6 * temp_r29_4;
                            temp_r0_18 = temp_r30 * var_r0_5;
                            temp_r0_19 = ((s32) (((s32)(((s64)temp_r28_6 * (s64)temp_r29_4) >> 20)) + ((s32)(((s64)temp_r30 * (s64)var_r0_5) >> 20)) + sp18) >> 4) + sp1C;
                            if (temp_r26_6 == 1) {
                                temp_r0_20 = temp_r0_19 * temp_r24;
                                if (temp_r17_2 > 0x14U) {
                                    var_r0_6 = temp_r0_20 >> (temp_r17_2 - 0x14);
                                } else {
                                    var_r0_6 = temp_r0_20 << (0x14 - temp_r17_2);
                                }
                            } else {
                                temp_r27_5 = temp_r24 * temp_r26_6;
                                temp_r17_4 = temp_r17_2 - 8;
                                temp_r26_10 = temp_r27_5 * temp_r0_19;
                                temp_r26_11 = (((temp_r26_10 << 0x18) | (temp_r26_10 >> 8U)) & ~0xFF000000) | (((s32)(((s64)(temp_r27_5) * (s64)(temp_r0_19)) >> 32)) << 0x18);
                                var_r0_6 = temp_r26_11 >> (temp_r17_4 - 0x14);
                                if (temp_r17_4 < 0x14U) {
                                    var_r0_6 = temp_r26_11 << (0x14 - temp_r17_4);
                                }
                            }
                        }
                        if (temp_r19_7 < 0) {
                            *(s32 *)(var_r10 + (temp_r16_7 * 0x900) + (temp_r25_8 * 4)) = -var_r0_6;
                        } else {
                            *(s32 *)(var_r10 + (temp_r16_7 * 0x900) + (temp_r25_8 * 4)) = var_r0_6;
                        }
                    }
                }
                var_r22 += 2;
                var_r18_5 += 1;
                var_r11_6 += 1;
                var_r12_11 += 1;
                goto loop_228;
            }
            temp_r18_2 = var_r18_5 / 3;
            var_r11_7 = 0xC0 - temp_r18_2;
            var_r12_12 = var_r10 + (temp_r18_2 * 4);
            if ((s32) temp_r18_2 < 0xC0) {
                temp_r0_21 = var_r11_7 >> 3U;
                var_ctr_11 = temp_r0_21;
                if (temp_r0_21 != 0) {
                    do {
                        M2C_FIELD(var_r12_12, s32 *, 0) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x900) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x1200) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 4) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x904) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x1204) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 8) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x908) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x1208) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0xC) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x90C) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x120C) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x10) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x910) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x1210) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x14) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x914) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x1214) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x18) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x918) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x1218) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x1C) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x91C) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x121C) = 0;
                        var_r12_12 += 0x20;
                        var_ctr_11 -= 1;
                    } while (var_ctr_11 != 0);
                    var_r11_7 &= 7;
                    if (var_r11_7 != 0) {
                        goto block_233;
                    }
                } else {
block_233:
                    var_ctr_12 = var_r11_7;
                    do {
                        M2C_FIELD(var_r12_12, s32 *, 0) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x900) = 0;
                        M2C_FIELD(var_r12_12, s32 *, 0x1200) = 0;
                        var_r12_12 += 4;
                        var_ctr_12 -= 1;
                    } while (var_ctr_12 != 0);
                }
            }
        }
        var_r9 += 1;
        var_r10 += 0x2400;
        arg_sp14 += 1;
        arg_spC += 1;
        arg_sp8 += 0x258;
        arg_sp18 += 0x15;
        arg_sp20 += 1;
        arg_sp1C += 0x24;
        arg_sp10 += 3;
        sp14 += 1;
        goto loop_236;
    }
}
#pragma pop
extern "C" u8 lbl_802F3D60[];
extern "C" s8 lbl_8031C298[];
extern "C" s32 lbl_8031D580[];
extern "C" s32 lbl_80559270[];
extern "C" s32 decodeHuffmanSymbol(s32, s32, s32*);
extern "C" s32 readBitsMSBFirst(const u8*, s32, u32*);
extern "C" void fn_800C08A8(void*, s32, s32, s16*, s32, s32, s16*);
extern "C" void decodeTernaryQuad(struct Fn800C0B68Context*, s32, s32, s16*, s32, s32, s16*);
extern "C" u16 readBitStreamBits(u8*, s32, u32*);
#pragma push
#pragma use_lmw_stmw on
extern "C" s32 fn_800C0440(
void* arg0, s32 arg1, void* arg2,
s32 arg3, s32 arg4, s32 arg5, s32 arg6, s16 arg7,
s32 arg8, s16* arg9, s16* arg10
) {
struct HuffmanTables800C0440 {
s16 tab0[2][3][16];
s16 tab1[2][3][20];
u8 pad1B0[0x20];
s16 decodeTable[18];
u32 maskTable[17];
};
Fn800C0440Context* ctx = (Fn800C0440Context*)arg0;
void* sp8 = arg2;
s16 spC = arg7;
s16 sp10;
s16 spE;
s32 sp18;
s32 maxOutput;
HuffmanTables800C0440* tables = (HuffmanTables800C0440*)lbl_802F3D60;
s32 i;
s32 outputIndex;
s16* output;
s16* inputCursor = arg9;
s32 status;
s32 type;
s32 maxForPass;
s32 sign;
u32 bits;
u32 byteIndex;
s32 shift;
u32 raw;
s16 decoded;
s16 x;
s16 y;
s32 count1Limit;

if (arg4 & 1) {
s32 tile = *(s32*)((u8*)arg0 + 4);
s16 row = *(s16*)((u8*)arg0 + 0x1C);
sp10 = ((HuffmanTables800C0440*)lbl_802F3D60)->tab0[tile][row][arg5];
spE = ((HuffmanTables800C0440*)lbl_802F3D60)->tab1[tile][row][arg5 + arg6];
} else if (arg4 & 0x10) {
sp10 = 0x24;
} else {
sp10 = (s16)lbl_80559270[*(s32*)((u8*)arg0 + 4)];
}

maxOutput = arg3 * 2;
sp18 = (arg4 & 1) ? 3 : 2;
output = (s16*)sp8;
inputCursor = arg9;
u32* maskTable = tables->maskTable;
s16* decodeTable = tables->decodeTable;
outputIndex = 0;
i = 0;
while (i < sp18) {
type = *inputCursor;
status = lbl_8031C298[type];
if (type > 0x17) {
type = 0x11;
} else if (type > 0xF) {
type = 0x10;
}

if (i == 0) {
maxForPass = sp10;
}
if (arg4 & 1) {
if (i == 1) {
maxForPass = spE;
}
if (i == 2) {
maxForPass = maxOutput;
}
} else if (i == 1) {
maxForPass = maxOutput;
}
if (maxForPass > maxOutput) {
maxForPass = maxOutput;
}

while (outputIndex < maxForPass) {
raw = (u32)readBitStreamBits((u8*)arg1, 0x10, (u32*)&ctx->bitIndex) << 16;
if (type == 0xD || type == 0x10) {
u32 nextBits;
u32 b0;
u32 b1;
u32 val;
bits = ctx->bitIndex;
nextBits = bits + 4;
shift = 0x10 - (bits & 7);
ctx->bitIndex = nextBits;
byteIndex = (bits >> 3) & 0x1FFF;
b0 = ((const u8*)arg1)[byteIndex++];
byteIndex &= 0x1FFF;
b1 = ((const u8*)arg1)[byteIndex];
val = ((b0 << 8) | b1) & maskTable[shift];
ctx->bitIndex = nextBits - 0x14;
val = val >> (shift - 4);
raw |= ((val & 0xF) << 12);
} else {
ctx->bitIndex -= 0x10;
}

decoded = (s16)decodeHuffmanSymbol(raw, decodeTable[type], &lbl_8031D580[type]);
x = (s16)((decoded & 0xF0) >> 4);
y = (s16)(decoded & 0xF);
ctx->bitIndex += (s16)decoded >> 8;

if (x == 0xF && status != 0) {
x = (s16)(x + (u16)readBitsMSBFirst((const u8*)arg1, status, (u32*)&ctx->bitIndex));
}
if (x != 0) {
bits = ctx->bitIndex;
ctx->bitIndex = bits + 1;
byteIndex = (bits >> 3) & 0x1FFF;
shift = 8 - (bits & 7);
sign = (s32)((u8*)arg1)[byteIndex];
shift -= 1;
sign = (sign >> shift) & 1;
if (sign != 0) {
x = -x;
}
}

if (y == 0xF && status != 0) {
y = (s16)(y + (u16)readBitsMSBFirst((const u8*)arg1, status, (u32*)&ctx->bitIndex));
}
if (y != 0) {
bits = ctx->bitIndex;
ctx->bitIndex = bits + 1;
byteIndex = (bits >> 3) & 0x1FFF;
shift = 8 - (bits & 7);
sign = (s32)((u8*)arg1)[byteIndex];
shift -= 1;
sign = (sign >> shift) & 1;
if (sign != 0) {
y = -y;
}
}

output[0] = x;
output[1] = y;
if ((s32)ctx->bitIndex > ctx->limit) {
if (arg8 == 1 && *arg10 == 0) {
*arg10 = (s16)outputIndex;
}
output[0] = 0;
output[1] = 0;
}
output += 2;
outputIndex += 2;
}
++i;
++inputCursor;
}

count1Limit = *(s16*)((u8*)arg0 + 0x288);
if (spC == 0) {
fn_800C08A8(arg0, count1Limit, (s32)arg1, (s16*)arg2, outputIndex, arg8, arg10);
} else {
decodeTernaryQuad((struct Fn800C0B68Context*)arg0, count1Limit, (s32)arg1, (s16*)arg2, outputIndex, arg8, arg10);
}
return 0;
}

/* Decode one Huffman-style symbol from the 4-bit groups of codeBits: walk the compressed 16-way trie in nodeTables for up to maxNodes levels; a branch entry's high bit marks a terminal (low 15 bits = symbol), otherwise its low byte is the branch length (next mask from huffmanLengthMasks) and bits 8-15 the next node index. Returns 0 if no terminal within maxNodes levels. */ s32 decodeHuffmanSymbol(s32 codeBits, s32 maxNodes, s32 *nodeTables) {
    /* Decode a Huffman-style symbol from the 4-bit groups of `codeBits` by walking
     * a compressed 16-way trie for at most `maxNodes` levels. A node entry's high
     * bit marks a terminal (low 15 bits = symbol); otherwise it holds the next
     * node index, the branch length and the bit mask for the following level. */
    u32 branchMask;
    s32 bitShift;
    u32 nodeIndex;
    s32 remaining;
    nodeIndex = 0;
    branchMask = 0xF;
    bitShift = 0x1C;
    for (remaining = maxNodes; remaining > 0; remaining--) {
        u32 *nodeTable = *(u32 **)(*(u32 **)nodeTables + nodeIndex);
        u16 branch = *(u16 *)((u8 *)nodeTable + ((branchMask & (codeBits >> bitShift)) * 2));
        if (branch & 0x8000) {
            return branch & 0x7FFF;
        }
        branchMask = *(u32 *)(huffmanLengthMasks + ((branch * 4) & 0x3C));
        nodeIndex = (u32)(branch >> 8);
        bitShift -= branch & 0xF;
    }
    return 0;
}

#pragma pop
struct Fn800C08A8Context { u8 pad[0xC]; u32 bitIndex; s32 limit; };
extern "C" u8 lbl_8031C2E0[];
#pragma push
#pragma use_lmw_stmw on
extern "C" void fn_800C08A8(void *arg0, s32 arg1, s32 arg2, s16 *arg3, s32 arg4, s32 arg5, s16 *arg6)
{
  s16 *var_r12;
  s32 var_r7;
  s16 *var_r5;
  s16 var_r0;
  s16 var_r31;
  s16 var_r30;
  s16 var_r29;
  Fn800C08A8Context *ctx = (Fn800C08A8Context *)arg0;
  u8 byte0;
  u8 byte1;
  u32 cursor;
  u32 byteIndex;
  s32 maskShift;
  u32 rawValue;
  s32 entry;
  u32 bitPos;
  s32 shift;
  var_r7 = arg4;
  var_r12 = arg3 + var_r7;
  for (; var_r7 < arg1; var_r12 += 4, var_r7 += 4)
  {
    cursor = ctx->bitIndex;
    byteIndex = (cursor >> 3U) & 0x1FFF;
    maskShift = 0x10 - (cursor & 7);
    ctx->bitIndex = cursor + 6;
    byte0 = ((const u8 *) arg2)[byteIndex++];
    byteIndex &= 0x1FFF;
    byte1 = ((const u8 *) arg2)[byteIndex];
    rawValue = ((u32)byte0 << 8) | byte1;
    entry = lbl_8031C2E0[(u16)((rawValue & bitMasks[maskShift]) >> (maskShift - 6))];
    ctx->bitIndex -= (entry >> 4);
    var_r0 = (s16) ((entry >> 3U) & 1);
    var_r31 = (s16) ((entry >> 2U) & 1);
    var_r30 = (s16) ((entry >> 1U) & 1);
    var_r29 = (s16) (entry & 1);
    if (var_r0 != 0)
    {
      bitPos = ctx->bitIndex;
      ctx->bitIndex = bitPos + 1;
      shift = 8 - (bitPos & 7);
      shift -= 1;
      if ((((s32) ((const u8 *) arg2)[(bitPos >> 3U) & 0x1FFF]) >> shift) & 1)
      {
        var_r0 = -var_r0;
      }
    }
    if (var_r31 != 0)
    {
      bitPos = ctx->bitIndex;
      ctx->bitIndex = bitPos + 1;
      shift = 8 - (bitPos & 7);
      shift -= 1;
      if ((((s32) ((const u8 *) arg2)[(bitPos >> 3U) & 0x1FFF]) >> shift) & 1)
      {
        var_r31 = -var_r31;
      }
    }
    if (var_r30 != 0)
    {
      bitPos = ctx->bitIndex;
      ctx->bitIndex = bitPos + 1;
      shift = 8 - (bitPos & 7);
      shift -= 1;
      if ((((s32) ((const u8 *) arg2)[(bitPos >> 3U) & 0x1FFF]) >> shift) & 1)
      {
        var_r30 = -var_r30;
      }
    }
    if (var_r29 != 0)
    {
      bitPos = ctx->bitIndex;
      ctx->bitIndex = bitPos + 1;
      shift = 8 - (bitPos & 7);
      shift -= 1;
      if ((((s32) ((const u8 *) arg2)[(bitPos >> 3U) & 0x1FFF]) >> shift) & 1)
      {
        var_r29 = -var_r29;
      }
    }
    var_r12[0] = var_r0;
    var_r12[1] = var_r31;
    var_r12[2] = var_r30;
    var_r12[3] = var_r29;
    if (((s32) (*((u32 *) (((char *) arg0) + 0xC)))) > (*((s32 *) (((char *) arg0) + 0x10))))
    {
      if ((arg5 == 1) && ((*arg6) == 0))
      {
        *arg6 = (s16) var_r7;
      }
      var_r5 = arg3 + var_r7;
      for (; var_r7 < arg1; var_r7 += 4, var_r5 += 4)
      {
        var_r5[0] = 0;
        var_r5[1] = 0;
        var_r5[2] = 0;
        var_r5[3] = 0;
      }
      return;
    }
  }
}
#pragma pop

struct Fn800C0B68Context { u8 pad[0xC]; u32 bitIndex; s32 limit; };
extern "C" s32 readBitsMSBFirst(const u8 *, s32, u32 *);
#pragma unroll 1
extern "C" void decodeTernaryQuad(Fn800C0B68Context *ctx, s32 countLimit, s32 bitData, s16 *out, s32 outIndex, s32 reportOverrun, s16 *overrunIndex)
{
  s16 value0;
  s16 value1;
  s16 value2;
  s16 value3;
  s32 presence;
  u32 inverted;
  u32 bitPos;
  u32 bitPos2;
  u32 bitPos3;
  u32 bitPos4;
  s32 shift;
  s16 *writePtr;
  s16 *outPtr = out + outIndex;
  value2 = 0;
  for (; outIndex < countLimit; outPtr += 4, outIndex += 4)
  {
  presence = readBitsMSBFirst((const u8 *) bitData, 4, &ctx->bitIndex);

  inverted = ~(presence | presence);
  value0 = (s16) ((inverted >> 3U) & 1);
  value1 = (s16) ((inverted >> 2U) & 1);
  value2 = (s16) ((inverted >> 1U) & 1);
  value3 = (s16) (inverted & 1);
  if (value0 != 0)
  {
    bitPos = ctx->bitIndex;
    ctx->bitIndex = bitPos + 1;
    shift = 8 - (bitPos & 7);
    shift -= 1;
    if ((((s32) (*(((const u8 *) bitData) + ((bitPos >> 3U) & 0x1FFF)))) >> shift) & 1)
    {
      value0 = -value0;
    }
  }
  if (value1 != 0)
  {
    bitPos2 = ctx->bitIndex;
    ctx->bitIndex = bitPos2 + 1;
    shift = 8 - (bitPos2 & 7);
    shift -= 1;
    if ((((s32) (*(((const u8 *) bitData) + ((bitPos2 >> 3U) & 0x1FFF)))) >> shift) & 1)
    {
      value1 = -value1;
    }
  }
  if (value2 != 0)
  {
    bitPos3 = ctx->bitIndex;
    ctx->bitIndex = bitPos3 + 1;
    shift = 8 - (bitPos3 & 7);
    shift -= 1;
    if ((((s32) (*(((const u8 *) bitData) + ((bitPos3 >> 3U) & 0x1FFF)))) >> shift) & 1)
    {
      value2 = -value2;
    }
  }
  if (value3 != 0)
  {
    bitPos4 = ctx->bitIndex;
    ctx->bitIndex = bitPos4 + 1;
    shift = 8 - (bitPos4 & 7);
    shift -= 1;
    if ((((s32) (*(((const u8 *) bitData) + ((bitPos4 >> 3U) & 0x1FFF)))) >> shift) & 1)
    {
      value3 = -value3;
    }
  }
  outPtr[0] = value0;
  outPtr[1] = value1;
  outPtr[2] = value2;
  outPtr[3] = value3;
  if (((s32) ctx->bitIndex) > ctx->limit)
  {
    if ((reportOverrun == 1) && ((*overrunIndex) == 0))
    {
      *overrunIndex = (s16) outIndex;
    }
    writePtr = out + outIndex;
    for (; outIndex < countLimit; outIndex += 4)
    {
      writePtr[0] = 0;
      writePtr[1] = 0;
      writePtr[2] = 0;
      writePtr[3] = 0;
      writePtr += 4;
    }
    return;
  }
  }
}
#pragma unroll reset
/* Read a field of the given bit width from a byte buffer at the bit cursor *bitCursor: mask off the bits below the field, shift it down, and advance the cursor. */ u16 readBitStreamBits(u8 *buffer, s32 bitCount, u32 *bitCursor) {
    u8 byte0;
    u8 byte1;
    u8 byte2;
    u32 cursor = *bitCursor;
    u32 byteIndex = (cursor >> 3) & 0x1FFF;
    s32 maskShift = 0x18 - (cursor & 7);
    *bitCursor = cursor + bitCount;
    if (byteIndex < 0x1FFE) {
        byte0 = buffer[byteIndex++];
        byte1 = buffer[byteIndex++];
        byte2 = buffer[byteIndex];
    } else {
        byte0 = buffer[byteIndex++];
        byteIndex &= 0x1FFF;
        byte1 = buffer[byteIndex++];
        byteIndex &= 0x1FFF;
        byte2 = buffer[byteIndex];
    }
    u32 rawValue = ((u32)byte0 << 16) | ((u32)byte1 << 8) | byte2;
    return (rawValue & bitMasks[maskShift]) >> (maskShift - bitCount);
}

extern "C" void fn_800C2A88(volatile s32 *, volatile s32 *, volatile s32 *, volatile s32 *);
extern "C" void fn_800C2C18(s32 *, s32 *, s32 *, s32 *);
extern "C" void fn_800C2DBC(s32 *, s32 *, s32 *);
extern "C" void scaleMirrorSamples9(s32 *, s32 *, s32 *);
extern "C" void fn_800C21D8(s32 *, s32 *);
extern "C" void fn_800C1E88(const s32 *, const s32 *, s32 *);
extern "C" void combinePairsPlain(volatile u32 *, const volatile u32 *, const volatile u32 *);
extern "C" void combinePairsNegOdd(volatile s32 *, const volatile s32 *, const volatile s32 *);
extern "C" void fn_800C3088(volatile s32 *, const volatile s32 *, const volatile s32 *, const volatile s32 *);
extern "C" const s32 lbl_802F3FB8[];
extern "C" s32 lbl_8031D5C8[];
struct TransformState800C { s8 channels; u8 pad1[0x9C7]; s32 rows; };

/* Transform one six-sample row into out, then set out[1]/out[7] from its
 * differences rotated by the (cos, sin) pair in lbl_8031D5C8. */
static inline void fn_800C0E7C_rotate(s32 *p, s32 *out, s32 *rotation = lbl_8031D5C8, const s32 *matrix = lbl_802F3FB8) {
    s32 v, w;
    fn_800C1E88(p, matrix, out);
    v = p[0] - p[3] - p[4];
    w = p[1] - p[2] - p[5];
    out[1] = fxmul(v, rotation[0]) + fxmul(w, rotation[1]);
    out[7] = fxmul(v, rotation[1]) + fxmul(w, -rotation[0]);
}
#pragma push
#pragma use_lmw_stmw on
extern "C" void fn_800C0E7C(TransformState800C *self, s32 (*a90)[36], s32 (*a48)[18], s32 *a4, s32 *flags, s32 *base) {
    s32 *a4b = a4 + 0x440;
    s32 m2[12], m1[12], m0[12];
    s16 ch;
    for (ch = 0; ch < self->channels; flags++, a90 += 32, base += 0x900, ch++, a4b += 0x20, a4 += 0x20, a48 += 32) {
        s16 i;
        s32 (*p90)[36];
        s32 (*p48)[18];
        s32 *p4;
        s32 *p4b;
        s32 *z;
        int j;
        if (*flags & 7) {
            if (*flags & 1) {
                p90 = a90; p4b = a4b; p4 = a4; p48 = a48;
                for (i = 0; i < self->rows; p90++, p4b++, p4++, p48++, i++) {
                    transformAndMirrorSamples(&base[i * 16 + i * 2] + 0x6C0, *p90);
                    if (!(i & 1))
                        fn_800C2590(*p90, *p48, p4, p4b);
                    else
                        fn_800C280C(*p90, *p48, p4, p4b);
                    fn_800C2DBC(&(*p90)[18], *p48, &(*p48)[17]);
                }
            } else {
                p90 = a90; p4b = a4b; p4 = a4; p48 = a48;
                for (i = 0; i < self->rows; i++, p90++, p4b++, p4++, p48++) {
                    transformAndMirrorSamples(&base[i * 16 + i * 2] + 0x6C0, *p90);
                    if (*flags & 2) {
                        if (!(i & 1))
                            fn_800C2590(*p90, *p48, p4, p4b);
                        else
                            fn_800C280C(*p90, *p48, p4, p4b);
                        scaleMirrorSamples9(&(*p90)[18], *p48, &(*p48)[17]);
                    }
                    if (*flags & 4) {
                        if (!(i & 1))
                            fn_800C2A88(*p90, *p48, p4, p4b);
                        else
                            fn_800C2C18(*p90, *p48, p4, p4b);
                        fn_800C2DBC(&(*p90)[18], *p48, &(*p48)[17]);
                    }
                }
            }
        } else if (*flags & 8) {
            for (j = 0; j < 2; j++) {
                transformAndMirrorSamples(&base[j * 16 + j * 2] + 0x6C0, a90[j]);
                fn_800C21D8(a90[j], &a90[j][17]);
            }
            z = a90[self->rows - 1];
            for (j = 0; j < 36; j++)
                z[j] = 0;
            for (i = 2; i < self->rows - 1; i++) {
                s32 *row = &base[i * 4 + i * 2];
                fn_800C0E7C_rotate(row, m0);
                s32 *row1 = row + 0x240;
                s32 *row2 = row + 0x480;
                fn_800C0E7C_rotate(row1, m1);
                fn_800C0E7C_rotate(row2, m2);
                fn_800C3088(a90[i], m0, m1, m2);
            }
            p48 = a48; p90 = a90; p4 = a4;
            for (i = 0; i < self->rows; p4++, p90++, i++, p48++) {
                if (!(i & 1))
                    combinePairsPlain((u32 *)p4, (u32 *)*p90, (u32 *)*p48);
                else
                    combinePairsNegOdd(p4, *p90, *p48);
                for (j = 0; j < 18; j++)
                    (*p48)[j] = (*p90)[18 + j];
            }
        } else if (*flags & 0x10) {
            z = a90[self->rows - 1];
            for (j = 0; j < 36; j++)
                z[j] = 0;
            for (i = 0; i < self->rows - 1; i++) {
                s32 *row = &base[i * 4 + i * 2];
                fn_800C0E7C_rotate(row, m0);
                s32 *row1 = row + 0x240;
                s32 *row2 = row + 0x480;
                fn_800C0E7C_rotate(row1, m1);
                fn_800C0E7C_rotate(row2, m2);
                fn_800C3088(a90[i], m0, m1, m2);
            }
            p48 = a48; p90 = a90; p4 = a4;
            for (i = 0; i < self->rows; p4++, p90++, i++, p48++) {
                if (!(i & 1))
                    combinePairsPlain((u32 *)p4, (u32 *)*p90, (u32 *)*p48);
                else
                    combinePairsNegOdd(p4, *p90, *p48);
                for (j = 0; j < 18; j++)
                    (*p48)[j] = (*p90)[18 + j];
            }
        }
    }
}
#pragma pop
extern "C" void combineMirrorSamplePairs(s32 *, s32 *);
extern "C" void transformAndMirrorSamples(void *input, void *output) {
    /* Unpack 18 transformed samples: copy temp[9..17] to out[0..8] and
     * negated temp[8..0] in reverse order to out[18..26]. */
    s32 temp[0x12];
    s32 *out = (s32 *)output;
    combineMirrorSamplePairs((s32 *)input, temp);
    out[0] = temp[9];
    out[1] = temp[10];
    out[2] = temp[11];
    out[3] = temp[12];
    out[4] = temp[13];
    out[5] = temp[14];
    out[6] = temp[15];
    out[7] = temp[16];
    out[8] = temp[17];
    out[18] = -temp[8];
    out[19] = -temp[7];
    out[20] = -temp[6];
    out[21] = -temp[5];
    out[22] = -temp[4];
    out[23] = -temp[3];
    out[24] = -temp[2];
    out[25] = -temp[1];
    out[26] = -temp[0];
}

extern "C" s32 mirrorSampleWeights[];
extern "C" s32 mirrorDeltaScales[];
extern "C" void decodeInterleavedSampleBlocks(void *, void *, s32 *);
extern "C" void combineMirrorSamplePairs(s32 *arg0, s32 *arg1) {
    s32 combined[9];
    s32 filtered[9];
    s32 *input = arg0;
    s32 *coeff = mirrorSampleWeights;
    s32 *combinedOut = combined;
    s32 *scale = mirrorDeltaScales;
    s32 *filteredOut = filtered;
    for (s32 i = 0; i < 9; i++) {
        s32 left = *input++;
        s32 k = *coeff++;
        s32 c = *scale++;
        s32 reverseIndex = 0x11 - i;
        s32 right = arg0[reverseIndex];
        s32 reverseK = mirrorSampleWeights[reverseIndex];
        s32 forward = fixedMul20(left, k);
        s32 reverse = fixedMul20(right, reverseK);
        s32 delta = forward - reverse;
        *combinedOut++ = forward + reverse;
        *filteredOut++ = fixedMul20(c, delta);
    }
    decodeInterleavedSampleBlocks(combined, filtered, arg1);
}

extern "C" void applyNineTapFIRFilter(void *, s32 *);
/* Decode two 9-sample blocks and emit their 18 interleaved differential output values. */ extern "C" void decodeInterleavedSampleBlocks(void *firstBlock, void *secondBlock, s32 *out) {
    /* Decode two 9-sample blocks and emit 18 interleaved differential output values. */
    s32 samples[19];
    s32 delta;
    applyNineTapFIRFilter(firstBlock, &samples[9]);
    applyNineTapFIRFilter(secondBlock, &samples[0]);
    *out = samples[9];
    delta = samples[0] - *out;
    out[1] = delta;
    delta = samples[10] - delta;
    out[2] = delta;
    samples[1] -= samples[0];
    delta = samples[1] - out[2];
    out[3] = delta;
    delta = samples[11] - delta;
    out[4] = delta;
    samples[2] -= samples[1];
    delta = samples[2] - out[4];
    out[5] = delta;
    delta = samples[12] - delta;
    out[6] = delta;
    samples[3] -= samples[2];
    delta = samples[3] - out[6];
    out[7] = delta;
    delta = samples[13] - delta;
    out[8] = delta;
    samples[4] -= samples[3];
    delta = samples[4] - out[8];
    out[9] = delta;
    delta = samples[14] - delta;
    out[10] = delta;
    samples[5] -= samples[4];
    delta = samples[5] - out[10];
    out[11] = delta;
    delta = samples[15] - delta;
    out[12] = delta;
    samples[6] -= samples[5];
    delta = samples[6] - out[12];
    out[13] = delta;
    delta = samples[16] - delta;
    out[14] = delta;
    samples[7] -= samples[6];
    delta = samples[7] - out[14];
    out[15] = delta;
    out[16] = samples[17] - delta;
    samples[8] -= samples[7];
    out[17] = samples[8] - out[16];
}

extern "C" void applyNineTapFIRFilter(void *arg0, s32 *out) {
    s32 *in = (s32 *)arg0;
    s32 kA = -0x1BB67A;
    s32 kB = 0x1E11FB;
    s32 kC = -0x58E86;
    s32 kD = -0x188370;
    s32 kE = -0xAF1D3;
    s32 kF = -0x1F8390;
    s32 kG = -0x1491BC;
    s32 t1 = in[1];
    s32 t7 = in[7];
    s32 t0 = in[0];
    s32 d17 = t1 - t7;
    s32 t8 = in[8];
    s32 t2 = in[2];
    s32 t6 = in[6];
    s32 t3 = in[3];
    s32 s80 = t8 + t0;
    s32 s62 = t6 + t2;
    s32 t5 = in[5];
    s32 e1 = s62 - s80;
    s32 s35 = t3 + t5;
    s32 e2 = s35 - s80;
    s32 e3 = s35 - s62;
    s32 d62 = t6 - t2;
    s32 t4 = in[4];
    s32 s17 = t1 + t7;
    s32 d80 = t8 - t0;
    s32 sum = s35 + (s80 + s62);
    s32 d35 = t3 - t5;
    s32 f1 = d62 + d80;
    s32 s4 = t4 + s17;
    s32 A = (s32)(((s64)d17 * kA) >> 20);
    s32 B = (s32)(((s64)e1 * kB) >> 20);
    s32 C = (s32)(((s64)e2 * kC) >> 20);
    s32 D = (s32)(((s64)e3 * kD) >> 20);
    s32 E = (s32)(((s64)f1 * kE) >> 20);
    s32 g1 = d35 - d80;
    s32 g2 = d62 + d35;
    s32 g3 = (d35 - d62) + d80;
    s32 h = (t4 * 2) - s17;
    s32 F;
    s32 G;
    out[6] = -(s4 * 2) + sum;
    out[8] = h + (C + D);
    F = (s32)(((s64)g1 * kF) >> 20);
    out[2] = D - (h + B);
    out[4] = (h - B) - C;
    out[0] = s4 + sum;
    out[5] = (A - E) - F;
    G = (s32)(((s64)g2 * kG) >> 20);
    out[7] = A + (E + G);
    out[1] = G - (A + F);
    out[3] = (s32)(((s64)g3 * kA) >> 20);
}

#pragma push
#pragma scheduling on
extern "C" void fn_800C1E88(const s32 *a, const s32 *b, s32 *out) {
    s32 b5, b4;
    s64 p;
    s32 i;
    s32 a0 = a[0];
    s32 a1 = a[1];
    s32 a2 = a[2];
    s32 a3 = a[3];
    for (i = 0; i < 4; i++) {
        s32 b3 = b[3];
        s32 b0 = b[0];
        s32 b2 = b[2];
        s32 b1 = b[1];
        b5 = b[5];
        b4 = b[4];
        b += 6;
        p = 0;
        p += (s64)a0 * b0;
        p += (s64)a1 * b1;
        p += (s64)a2 * b2;
        p += (s64)a3 * b3;
        p += (s64)a[4] * b4;
        p += (s64)a[5] * b5;
        *out = (s32)(p >> 20);
        if (i & 1) {
            out += 4;
        } else {
            out += 2;
        }
    }
}
#pragma pop
/* Even-row companion of combinePairsNegOdd: add the 18 input pairs and scatter the sums into output at 0x40-word strides, without negating any of them. */ extern "C" void combinePairsPlain(volatile u32 *output, const volatile u32 *left, const volatile u32 *right) {
    /* Adds 18 input values and stores results at 0x40-word strides in the destination buffer. */
    output[0] = left[0] + right[0];
    output[0x40] = left[1] + right[1];
    output[0x80] = left[2] + right[2];
    output[0xC0] = left[3] + right[3];
    output[0x100] = left[4] + right[4];
    output[0x140] = left[5] + right[5];
    output[0x180] = left[6] + right[6];
    output[0x1C0] = left[7] + right[7];
    output[0x200] = left[8] + right[8];
    output[0x240] = left[9] + right[9];
    output[0x280] = left[10] + right[10];
    output[0x2C0] = left[11] + right[11];
    output[0x300] = left[12] + right[12];
    output[0x340] = left[13] + right[13];
    output[0x380] = left[14] + right[14];
    output[0x3C0] = left[15] + right[15];
    output[0x400] = left[16] + right[16];
    output[0x440] = left[17] + right[17];
}

extern "C" void combinePairsNegOdd(volatile s32 *output, const volatile s32 *left, const volatile s32 *right) {
    /* Odd-row companion of combinePairsPlain: add the 18 input pairs and scatter the
       results into output at 0x40-word strides, negating every odd-indexed sum. */
    output[0x000] = left[0] + right[0];
    output[0x040] = -(left[1] + right[1]);
    output[0x080] = left[2] + right[2];
    output[0x0C0] = -(left[3] + right[3]);
    output[0x100] = left[4] + right[4];
    output[0x140] = -(left[5] + right[5]);
    output[0x180] = left[6] + right[6];
    output[0x1C0] = -(left[7] + right[7]);
    output[0x200] = left[8] + right[8];
    output[0x240] = -(left[9] + right[9]);
    output[0x280] = left[10] + right[10];
    output[0x2C0] = -(left[11] + right[11]);
    output[0x300] = left[12] + right[12];
    output[0x340] = -(left[13] + right[13]);
    output[0x380] = left[14] + right[14];
    output[0x3C0] = -(left[15] + right[15]);
    output[0x400] = left[16] + right[16];
    output[0x440] = -(left[17] + right[17]);
}

extern s32 lbl_8031D5E0[];
#pragma push
extern "C" void fn_800C21D8(s32* arg0, s32* arg1) {
    union PtrU { u32 i; s32 *p; };
    register union PtrU qu, pu;
    register s32* coeff = lbl_8031D5E0;
    register s32 c0, c1, value;
    s32 temp;
    s32 temp2;
    s32 temp3;
    c0 = *coeff++;
    temp3 = arg0[0];
    pu.i = (u32)arg0 + 72;
    temp2 = temp3;
    c1 = *coeff++;
    temp = (u32)arg1 + 72;
    qu.i = temp;
    value = temp2;
    arg0[0] = (s32)(((s64)value * c0) >> 20);
    arg1[0] = (s32)(((s64)value * c1) >> 20);
    value = arg0[1];
    c0 = *coeff++;
    c1 = *coeff++;
    arg0[1] = (s32)(((s64)value * c0) >> 20);
    arg1[-1] = (s32)(((s64)value * c1) >> 20);
    value = arg0[2];
    c0 = *coeff++;
    c1 = *coeff++;
    arg0[2] = (s32)(((s64)value * c0) >> 20);
    arg1[-2] = (s32)(((s64)value * c1) >> 20);
    value = arg0[3];
    c0 = *coeff++;
    c1 = *coeff++;
    arg0[3] = (s32)(((s64)value * c0) >> 20);
    arg1[-3] = (s32)(((s64)value * c1) >> 20);
    value = arg0[4];
    c0 = *coeff++;
    c1 = *coeff++;
    arg0[4] = (s32)(((s64)value * c0) >> 20);
    arg1[-4] = (s32)(((s64)value * c1) >> 20);
    value = arg0[5];
    c0 = *coeff++;
    c1 = *coeff++;
    arg0[5] = (s32)(((s64)value * c0) >> 20);
    arg1[-5] = (s32)(((s64)value * c1) >> 20);
    value = arg0[6];
    c0 = *coeff++;
    c1 = *coeff++;
    arg0[6] = (s32)(((s64)value * c0) >> 20);
    arg1[-6] = (s32)(((s64)value * c1) >> 20);
    value = arg0[7];
    c0 = *coeff++;
    c1 = *coeff++;
    arg0[7] = (s32)(((s64)value * c0) >> 20);
    arg1[-7] = (s32)(((s64)value * c1) >> 20);
    value = arg0[8];
    c0 = *coeff++;
    c1 = *coeff++;
    arg0[8] = (s32)(((s64)value * c0) >> 20);
    arg1[-8] = (s32)(((s64)value * c1) >> 20);
    value = pu.p[0];
    c0 = *coeff++;
    c1 = *coeff++;
    pu.p[0] = (s32)(((s64)value * c0) >> 20);
    qu.p[0] = (s32)(((s64)value * c1) >> 20);
    value = pu.p[1];
    c0 = *coeff++;
    c1 = *coeff++;
    pu.p[1] = (s32)(((s64)value * c0) >> 20);
    qu.p[-1] = (s32)(((s64)value * c1) >> 20);
    value = pu.p[2];
    c0 = *coeff++;
    c1 = *coeff++;
    pu.p[2] = (s32)(((s64)value * c0) >> 20);
    qu.p[-2] = (s32)(((s64)value * c1) >> 20);
    value = pu.p[3];
    c0 = *coeff++;
    c1 = *coeff++;
    pu.p[3] = (s32)(((s64)value * c0) >> 20);
    qu.p[-3] = (s32)(((s64)value * c1) >> 20);
    value = pu.p[4];
    c0 = *coeff++;
    c1 = *coeff++;
    pu.p[4] = (s32)(((s64)value * c0) >> 20);
    qu.p[-4] = (s32)(((s64)value * c1) >> 20);
    value = pu.p[5];
    c0 = *coeff++;
    c1 = *coeff++;
    pu.p[5] = (s32)(((s64)value * c0) >> 20);
    qu.p[-5] = (s32)(((s64)value * c1) >> 20);
    value = pu.p[6];
    c0 = *coeff++;
    c1 = *coeff++;
    pu.p[6] = (s32)(((s64)value * c0) >> 20);
    qu.p[-6] = (s32)(((s64)value * c1) >> 20);
    value = pu.p[7];
    c0 = *coeff++;
    c1 = *coeff++;
    pu.p[7] = (s32)(((s64)value * c0) >> 20);
    qu.p[-7] = (s32)(((s64)value * c1) >> 20);
    value = pu.p[8];
    c0 = *coeff++;
    c1 = *coeff++;
    pu.p[8] = (s32)(((s64)value * c0) >> 20);
    qu.p[-8] = (s32)(((s64)value * c1) >> 20);
}
#pragma pop
extern "C" s32 lbl_8031D670[];
#pragma push
extern "C" void fn_800C2590(s32 *a0, s32 *a1, s32 *o2, s32 *o3)
{
  s32 *t = (s32 *) lbl_8031D670;
  s32 x0 = a0[0];
  s32 c0 = *(t++);
  s32 c1 = *(t++);
  s32 p0 = (s32) ((((s64) x0) * c0) >> 20);
  o2[0] = a1[0] + p0;
  s32 q0 = (s32) ((((s64) a0[0]) * c1) >> 20);
  o3[0] = q0 + a1[17];
  s32 x1 = a0[1];
  s32 d0 = *(t++);
  s32 d1 = *(t++);
  s32 p1 = (s32) ((((s64) x1) * d0) >> 20);
  o2[64] = a1[1] + p1;
  s32 q1 = (s32) ((((s64) a0[1]) * d1) >> 20);
  o3[-64] = q1 + a1[16];
  s32 x2 = a0[2];
  s32 e0 = *(t++);
  s32 e1 = *(t++);
  s32 p2 = (s32) ((((s64) x2) * e0) >> 20);
  o2[128] = p2 + a1[2];
  s32 q2;
  o3[-128] = ((s32) ((((s64) x2) * e1) >> 20)) + a1[15];
  s32 x3 = a0[3];
  s32 f0 = *(t++);
  s32 f1 = *(t++);
  s32 p3 = (s32) ((((s64) x3) * f0) >> 20);
  o2[192] = p3 + a1[3];
  s32 q3 = (s32) ((((s64) x3) * f1) >> 20);
  s32 x4 = a0[4];
  o3[-192] = q3 + a1[14];
  s32 g0 = *(t++);
  s32 g1 = *(t++);
  s32 p4;
  o2[256] = ((s32) ((((s64) x4) * g0) >> 20)) + a1[4];
  s32 q4 = (s32) ((((s64) x4) * g1) >> 20);
  o3[-256] = q4 + a1[13];
  s32 x5 = a0[5];
  s32 h0 = *(t++);
  s32 h1 = *(t++);
  s32 p5 = (s32) ((((s64) x5) * h0) >> 20);
  o2[320] = p5 + a1[5];
  s32 q5 = (s32) ((((s64) x5) * h1) >> 20);
  o3[-320] = q5 + a1[12];
  s32 x6 = a0[6];
  s32 i0 = *(t++);
  s32 i1 = *(t++);
  s32 p6 = (s32) ((((s64) x6) * i0) >> 20);
  o2[384] = p6 + a1[6];
  s32 q6 = (s32) ((((s64) x6) * i1) >> 20);
  o3[-384] = q6 + a1[11];
  s32 x7 = a0[7];
  s32 j0 = *(t++);
  s32 j1 = *(t++);
  s32 p7 = (s32) ((((s64) x7) * j0) >> 20);
  o2[448] = p7 + a1[7];
  s32 q7 = (s32) ((((s64) x7) * j1) >> 20);
  o3[-448] = q7 + a1[10];
  s32 x8 = a0[8];
  s32 k0 = *(t++);
  s32 k1 = *(t++);
  s32 p8 = (s32) ((((s64) x8) * k0) >> 20);
  o2[512] = p8 + a1[8];
  s32 q8 = (s32) ((((s64) x8) * k1) >> 20);
  o3[-512] = q8 + a1[9];
}
#pragma pop
extern u32 lbl_8031D6B8[];
extern "C" void fn_800C280C(s32 *a0, s32 *a1, s32 *o2, s32 *o3)
{
  s32 *t = (s32 *) lbl_8031D6B8;
  s32 x0 = a0[0];
  s32 c0 = *(t++);
  s32 c1 = *(t++);
  s32 p0 = (s32) ((((s64) x0) * c0) >> 20);
  s32 temp;
  temp = a1[0] + p0;
  o2[0] = temp;
  s32 q0 = (s32) ((((s64) a0[0]) * c1) >> 20);
  s32 x1 = a0[1];
  o3[0] = q0 - a1[17];
  s32 d0 = *(t++);
  s32 d1 = *(t++);
  s32 p1 = (s32) ((((s64) x1) * d0) >> 20);
  o2[64] = p1 - a1[1];
  s32 q1 = (s32) ((((s64) a0[1]) * d1) >> 20);
  o3[-64] = q1 + a1[16];
  s32 x2 = a0[2];
  s32 e0 = *(t++);
  s32 e1 = *(t++);
  s32 p2 = (s32) ((((s64) x2) * e0) >> 20);
  o2[128] = a1[2] + p2;
  s32 q2 = (s32) ((((s64) a0[2]) * e1) >> 20);
  s32 x3 = a0[3];
  o3[-128] = q2 - a1[15];
  s32 f0 = *(t++);
  s32 f1 = *(t++);
  s32 p3 = (s32) ((((s64) x3) * f0) >> 20);
  o2[192] = p3 - a1[3];
  s32 q3 = (s32) ((((s64) a0[3]) * f1) >> 20);
  o3[-192] = q3 + a1[14];
  s32 x4 = a0[4];
  s32 g0 = *(t++);
  s32 g1 = *(t++);
  s32 p4 = (s32) ((((s64) x4) * g0) >> 20);
  o2[256] = a1[4] + p4;
  s32 q4 = (s32) ((((s64) x4) * g1) >> 20);
  o3[-256] = q4 - a1[13];
  s32 x5 = a0[5];
  s32 h0 = *(t++);
  s32 h1 = *(t++);
  s32 p5 = (s32) ((((s64) x5) * h0) >> 20);
  o2[320] = p5 - a1[5];
  s32 q5 = (s32) ((((s64) x5) * h1) >> 20);
  o3[-320] = q5 + a1[12];
  s32 x6 = a0[6];
  s32 i0 = *(t++);
  s32 i1 = *(t++);
  s32 p6 = (s32) ((((s64) x6) * i0) >> 20);
  o2[384] = p6 + a1[6];
  s32 q6 = (s32) ((((s64) x6) * i1) >> 20);
  o3[-384] = q6 - a1[11];
  s32 x7 = a0[7];
  s32 j0 = *(t++);
  s32 j1 = *(t++);
  s32 p7 = (s32) ((((s64) x7) * j0) >> 20);
  o2[448] = p7 - a1[7];
  s32 q7 = (s32) ((((s64) x7) * j1) >> 20);
  o3[-448] = q7 + a1[10];
  s32 x8 = a0[8];
  s32 k0 = *(t++);
  s32 k1 = *(t++);
  s32 p8 = (s32) ((((s64) x8) * k0) >> 20);
  unsigned short q8 = (s32) ((((s64) x8) * k1) >> 20);
  o2[512] = p8 + a1[8];
  o3[-512] = q8 - a1[9];
}

extern "C" void fn_800C2A88(volatile s32 *va, volatile s32 *vb, volatile s32 *vc, volatile s32 *vd) {
    s32 *a = (s32 *)va;
    s32 *b = (s32 *)vb;
    s32 *c = (s32 *)vc;
    s32 *d = (s32 *)vd;
    s32 *b_end = b + 17;
    s32 *k = lbl_8031D700;
    s32 i;

    for (i = 0; i < 6; i++) {
        s32 x = -(*a++);
        *c = *b++;
        *d = x + *b_end--;
        c += 64;
        d -= 64;
    }
    {
        s32 x = *a++;
        s32 k0 = *k++;
        s32 k1 = *k++;
        *c = (s32)(((s64)x * k0) >> 20) + *b++;
        *d = (s32)(((s64)x * k1) >> 20) + *b_end--;
        c += 64;
        d -= 64;
    }
    {
        s32 x = *a++;
        s64 p0 = (s64)x * *k++;
        s64 p1 = (s64)x * *k++;
        *c = (s32)(p0 >> 20) + *b++;
        *d = (s32)(p1 >> 20) + *b_end--;
        c += 64;
        d -= 64;
    }
    {
        s32 x = *a++;
        s32 k0 = *k++;
        s32 k1 = *k++;
        *c = (s32)(((s64)x * k0) >> 20) + *b++;
        *d = (s32)(((s64)x * k1) >> 20) + *b_end--;
        c += 64;
        d -= 64;
    }
}

union PtrU32 { u32 i; s32 *p; };
extern "C" s32 lbl_8031D718[];
extern "C" void fn_800C2C18(s32 *a, s32 *b, s32 *c, s32 *d) {
    s32 *b_end = b + 17;
    const s32 *k = lbl_8031D718;
    s32 x;

    x = -(*a++); *c = *b++; *d = -(x + *b_end--); c += 64; d -= 64;
    x = -(*a++); *c = -(*b++); *d = x + *b_end--; c += 64; d -= 64;
    x = -(*a++); *c = *b++; *d = -(x + *b_end--); c += 64; d -= 64;
    x = -(*a++); *c = -(*b++); *d = x + *b_end--; c += 64; d -= 64;
    x = -(*a++); *c = *b++; *d = -(x + *b_end--); c += 64; d -= 64;
    x = -(*a++); *c = -(*b++); *d = x + *b_end--; c += 64; d -= 64;
    {
        s32 v = *a++;
        *c = (s32)(((s64)v * *k++) >> 20) + *b++;
        *d = -((s32)(((s64)v * *k++) >> 20) + *b_end--);
        c += 64; d -= 64;
    }
    {
        s32 v = *a++;
        s32 p1 = (s32)(((s64)v * k[1]) >> 20);
        s32 p0 = (s32)(((s64)v * k[0]) >> 20);
        k += 2;
        *c = -(p0 + *b++);
        *d = p1 + *b_end--;
        c += 64; d -= 64;
    }
    {
        s32 v = *a++;
        s32 p0 = (s32)(((s64)v * k[0]) >> 20);
        s32 p1 = (s32)(((s64)v * k[1]) >> 20);
        *c = p0 + *b++;
        *d = -(p1 + *b_end--);
        c += 64; d -= 64;
    }
}

extern u32 lbl_8031D730[];
extern "C" void fn_800C2DBC(s32 *arg0, s32 *arg1, s32 *arg2) {
    s32 *t = (s32 *)lbl_8031D730;
    #define STEP0(i) { s32 a = arg0[i]; arg2[-(i)] = rampMul(a, t, 2*(i)+1); arg1[i] = rampMul(a, t, 2*(i)); }
#define STEP1(i) { s32 a = arg0[i]; s32 c0 = t[2 * (i)]; s32 c1 = t[2 * (i) + 1]; c0 = (s32)(((s64)a * c0) >> 20); arg1[i] = c0; c1 = (s32)(((s64)a * c1) >> 20); arg2[-(i)] = c1; }
    STEP0(0) STEP0(1) STEP0(2) STEP0(3) STEP0(4)
    STEP1(5) STEP1(6) STEP1(7) STEP1(8)
#undef STEP0
#undef STEP1
}

extern "C" s32 lbl_8031D778[];
/* Split 9 samples into forward out[i] and mirrored negOut[-i]: the first 6 pass through with the mirror zeroed, the last 3 are scaled by the Q20 coefficient pairs in lbl_8031D778. */ extern "C" void scaleMirrorSamples9(s32 *in, s32 *out, s32 *negOut) {
    const s32 *coeffs = lbl_8031D778;
    s32 zero = 0;
    s32 value;
    s32 coefficient;
    s32 result;
    s32 negative;
    s64 product;
    s64 second;

    value = in[0]; out[0] = value; negOut[0] = zero;
    value = in[1]; out[1] = value; negOut[-1] = zero;
    value = in[2]; out[2] = value; negOut[-2] = zero;
    value = in[3]; out[3] = value; negOut[-3] = zero;
    value = in[4]; out[4] = value; negOut[-4] = zero;
    value = in[5]; out[5] = value; negOut[-5] = zero;

    value = in[6];
    coefficient = *coeffs++;
    product = (s64)value * coefficient;
    coefficient = *coeffs++;
    result = (s32)(product >> 20);
    second = (s64)value * coefficient;
    negative = (s32)(second >> 20);
    out[6] = result;
    negOut[-6] = negative;

    value = in[7];
    coefficient = *coeffs++;
    product = (s64)value * coefficient;
    coefficient = *coeffs++;
    second = (s64)value * coefficient;
    result = (s32)(product >> 20);
    negative = (s32)(second >> 20);
    out[7] = result;
    negOut[-7] = negative;

    value = in[8];
    coefficient = *coeffs++;
    product = (s64)value * coefficient;
    coefficient = *coeffs++;
    second = (s64)value * coefficient;
    result = (s32)(product >> 20);
    negative = (s32)(second >> 20);
    out[8] = result;
    negOut[-8] = negative;
}

extern "C" const s32 lbl_8031D790[];
extern "C" void fn_800C3088(volatile s32 *out, const volatile s32 *a, const volatile s32 *b, const volatile s32 *c) {
    s32 term1;
    s32 term2;
    const volatile s32 *k = lbl_8031D790;
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    out[3] = 0;
    out[4] = 0;
    out[5] = 0;
    out[6] = fixedMul20(a[0], k[0]);
    out[7] = fixedMul20(a[1], k[1]);
    out[8] = fixedMul20(a[2], k[2]);
    out[9] = fixedMul20(a[2], k[3]);
    out[10] = fixedMul20(a[1], k[4]);
    out[11] = fixedMul20(a[0], k[5]);
    term1 = fixedMul20(a[6], k[6]);
    term2 = fixedMul20(b[0], k[0]);
    out[12] = term1 + term2;
    term1 = fixedMul20(a[7], k[7]);
    term2 = fixedMul20(b[1], k[1]);
    out[13] = term1 + term2;
    term1 = fixedMul20(a[8], k[8]);
    term2 = fixedMul20(b[2], k[2]);
    out[14] = term1 + term2;
    term1 = fixedMul20(a[8], k[9]);
    term2 = fixedMul20(b[2], k[3]);
    out[15] = term1 + term2;
    term1 = fixedMul20(a[7], k[10]);
    term2 = fixedMul20(b[1], k[4]);
    out[16] = term1 + term2;
    term1 = fixedMul20(a[6], k[11]);
    term2 = fixedMul20(b[0], k[5]);
    out[17] = term1 + term2;
    term1 = fixedMul20(b[6], k[6]);
    term2 = fixedMul20(c[0], k[0]);
    out[18] = term1 + term2;
    term1 = fixedMul20(b[7], k[7]);
    term2 = fixedMul20(c[1], k[1]);
    out[19] = term1 + term2;
    term1 = fixedMul20(b[8], k[8]);
    term2 = fixedMul20(c[2], k[2]);
    out[20] = term1 + term2;
    term1 = fixedMul20(b[8], k[9]);
    term2 = fixedMul20(c[2], k[3]);
    out[21] = term1 + term2;
    term1 = fixedMul20(b[7], k[10]);
    term2 = fixedMul20(c[1], k[4]);
    out[22] = term1 + term2;
    term1 = fixedMul20(b[6], k[11]);
    term2 = fixedMul20(c[0], k[5]);
    out[23] = term1 + term2;
    out[24] = fixedMul20(c[6], k[6]);
    out[25] = fixedMul20(c[7], k[7]);
    out[26] = fixedMul20(c[8], k[8]);
    out[27] = fixedMul20(c[8], k[9]);
    out[28] = fixedMul20(c[7], k[10]);
    term1 = fixedMul20(c[6], k[11]);
    out[30] = 0;
    out[31] = 0;
    out[32] = 0;
    out[33] = 0;
    out[34] = 0;
    out[35] = 0;
    out[29] = term1;
}

#pragma dont_inline applySynthStages
/* Two-stage wavetable synth: one synthSamplePair with the primary coefficient bank, then a 15-step synthSampleBlock; mode 0 writes the block with wider spacing (out + 4). */
extern "C" void applySynthStages(s32 table, s32 out, s32 index, s32 mode) {
    typedef void (*Fn3960)(void *, void *, s32, s32, s32, s32);

    if (mode == 0) {
        ((Fn3960)synthSamplePair)((void *)table, synthCoefsPrimary, index, out, 0x3FF, mode);
        synthSampleBlock((void *)table, synthCoefsBlock, index + 1, out + 4, mode);
        return;
    }
    ((Fn3960)synthSamplePair)((void *)table, synthCoefsPrimary, index, out, 0x3FF, mode);
    synthSampleBlock((void *)table, synthCoefsBlock, index + 1, out + 2, mode);
}

#pragma use_lmw_stmw on
extern "C" void synthSampleBlock(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 *win = (s32 *)arg0;
    s32 *c = (s32 *)arg1;
    s16 *out = (s16 *)arg3;
    s32 n = arg2;

    for (arg2 = 0; arg2 < 15; arg2++) {
        s64 a, b;
        a = b = 0;
        s32 s;
        s32 r1;
        s32 r2;

        s = win[n & 0x3FF];
        a += (s64)s * c[0];
        b += (s64)s * c[8];

        s = win[(n + 0x3E0) & 0x3FF];
        a += (s64)s * c[8];
        b += (s64)s * (-c[0]);

        s = win[(n + 0x60) & 0x3FF];
        a += (s64)s * c[1];
        b += (s64)s * c[9];

        s = win[(n + 0x380) & 0x3FF];
        a += (s64)s * (-c[9]);
        b += (s64)s * c[1];

        s = win[(n + 0x80) & 0x3FF];
        a += (s64)s * c[2];
        b += (s64)s * c[10];

        s = win[(n + 0x360) & 0x3FF];
        a += (s64)s * c[10];
        b += (s64)s * (-c[2]);

        s = win[(n + 0xE0) & 0x3FF];
        a += (s64)s * c[3];
        b += (s64)s * c[11];

        s = win[(n + 0x300) & 0x3FF];
        a += (s64)s * (-c[11]);
        b += (s64)s * c[3];

        s = win[(n + 0x100) & 0x3FF];
        a += (s64)s * c[4];
        b += (s64)s * c[12];

        s = win[(n + 0x2E0) & 0x3FF];
        a += (s64)s * c[12];
        b += (s64)s * (-c[4]);

        s = win[(n + 0x160) & 0x3FF];
        a += (s64)s * c[5];
        b += (s64)s * c[13];

        s = win[(n + 0x280) & 0x3FF];
        a += (s64)s * (-c[13]);
        b += (s64)s * c[5];

        s = win[(n + 0x180) & 0x3FF];
        a += (s64)s * c[6];
        b += (s64)s * c[14];

        s = win[(n + 0x260) & 0x3FF];
        a += (s64)s * c[14];
        b += (s64)s * (-c[6]);

        s = win[(n + 0x1E0) & 0x3FF];
        a += (s64)s * c[7];
        b += (s64)s * c[15];

        s = win[(n + 0x200) & 0x3FF];
        a += (s64)s * (-c[15]);
        b += (s64)s * c[7];

        r1 = (s32)(a >> 25);
        r2 = (s32)(b >> 25);
        if ((r1 >> 31) != (r1 >> 15)) {
            r1 = (r1 >> 31) ^ 0x7FFF;
        }
        if ((r2 >> 31) != (r2 >> 15)) {
            r2 = (r2 >> 31) ^ 0x7FFF;
        }
        if (arg4 == 0) {
            out[arg2 << 1] = r1;
            out[0x3C - (arg2 << 1)] = r2;
        } else {
            out[arg2] = r1;
            out[0x1E - arg2] = r2;
        }
        n++;
        c += 16;
    }
}
#pragma use_lmw_stmw on
extern "C" void synthSamplePair(s32 *tbl, s32 *coef, u32 idx, s16 *out, u32 mask, s32 flag) {
    s64 sumA = 0;
    s64 sumB = 0;
    s32 *tbl2 = tbl + 16;
    u32 i;
    s32 a, b;

    for (i = 0; i < 16; i += 2) {
        u32 j0 = idx & mask;
        u32 j1 = (idx + 0x60) & mask;
        sumA += (s64)tbl[j0] * coef[i];
        sumA += (s64)tbl[j1] * coef[i + 1];
        sumB += (s64)tbl2[j1] * coef[i + 17];
        idx += 0x80;
    }

    a = (s32)(sumA >> 25);
    b = (s32)(sumB >> 25);
    if ((a >> 31) != (a >> 15)) {
        a = (a >> 31) ^ 0x7FFF;
    }
    if ((b >> 31) != (b >> 15)) {
        b = (b >> 31) ^ 0x7FFF;
    }
    if (flag == 0) {
        out[0] = a;
        out[32] = b;
    } else {
        out[0] = a;
        out[16] = b;
    }
}
#pragma use_lmw_stmw off

#pragma push
#pragma opt_dead_assignments off
/* Allocate and initialize a 0xED78-byte audio/decode context, then run device init. */
/* Sets up the decode arena, allocates and zeroes a 0xED78-byte stream context from it, records the stream size, parses the MP3 stream header; returns the context, or NULL if the arena ran out. */ extern "C" s32 initAudioStream(s32 streamPtr, s32 streamSize, s32 arenaBuf, s32 arenaSize) {
    s32 *p;
    initDecodeArena(arenaBuf, arenaSize);
    p = (s32 *)allocFromArena(0xED78);
    ((void (*)(void *, s32, s32))fillMemory)(p, 0, 0xED78);
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[5] = 0;
    p[6] = 0;
    *(s32 *)((u8 *)p + 0x9CC) = 0;
    *(s32 *)((u8 *)p + 0x9D0) = 0;
    *(s32 *)((u8 *)p + 0x9D4) = 0;
    *(s32 *)((u8 *)p + 0x9D8) = 0;
    *(s32 *)((u8 *)p + 0x9DC) = 0;
    *(s32 *)((u8 *)p + 0x9E0) = 0;
    *(s32 *)((u8 *)p + 0x9E4) = 0;
    *(s32 *)((u8 *)p + 0x9E8) = 0;
    *(u16 *)((u8 *)p + 0x27C) = 0x400;
    *(s32 *)((u8 *)p + 0x278) = streamSize;
    ((s32 (*)(void *, s32))parseAudioStreamHeader)(p, streamPtr);
    return (s32)p;
}
#pragma pop
/* Tail-call alias that resets the arena bump-allocation cursor via setArenaCursor. */ extern "C" void resetArenaCursor(void) {
    /* Arena reset: tail-call the cursor setter with the caller's new address in r3. */
    setArenaCursor();
}

extern "C" const s8 lbl_802F44C8[];
extern "C" const s8 lbl_802F44D8[];
#pragma push
#pragma use_lmw_stmw on
extern "C" void decodeCompressedRow(void *state, const u8 *data, s32 flags, s16 *out, s16 *prevCoeffs, s16 *out2, s16 frameBits, s16 index, s16 *keepGroups, s8 passIdx, u8 rowIdx, s16 *outBitState, s16 *outMode, s16 *outFlags, s16 *outGroup, s16 *outSubrow) {
/* Decode one row/pass of compressed coefficients from the bitstream 'data' into
   out[21] and the 12x3 matrix out2. 'flags' selects a coefficient layout; 'index'
   splits into four groups with bit widths b0..b3 and sizes n0..n3 that are read
   (or copied from 'prev' when 'keep' is set) through the bit reader readBitsMSBFirst.
   outA..outE carry per-row state (bit usage, mode/submode and flags). */
#define ROWS ((s16 (*)[3])out2)
    Fn800C08A8Context *ctx = (Fn800C08A8Context *)state;
    s32 i;
    s32 j;
    s32 k;
    s32 bitsA;
    s32 bitsB;
    s16 b0;
    s16 b1;
    s16 b2;
    s16 b3;
    s8 n0;
    s8 n1;
    s8 n2;
    s8 n3;
    s32 half;
    s32 rem;
    s8 m;
    s8 end;

    if (*(s32 *)((u8 *)state + 4) == 0) {
        bitsA = lbl_802F44C8[index];
        bitsB = lbl_802F44D8[index];
        ctx->bitIndex = ctx->limit;
        ctx->limit += frameBits;
        *outBitState = 0;
        if (flags & 7) {
            if (flags & 6) {
                *outMode = 7;
                *outFlags = 0x24;
            }
            if (keepGroups[0] == 0 || passIdx == 0) {
                for (i = 0; i < 6; i++) {
                    out[i] = readBitsMSBFirst(data, bitsA, &ctx->bitIndex);
                }
            }
            if (keepGroups[1] == 0 || passIdx == 0) {
                for (i = 6; i < 11; i++) {
                    out[i] = readBitsMSBFirst(data, bitsA, &ctx->bitIndex);
                }
            }
            if (keepGroups[2] == 0 || passIdx == 0) {
                for (i = 11; i < 16; i++) {
                    out[i] = readBitsMSBFirst(data, bitsB, &ctx->bitIndex);
                }
            }
            if (keepGroups[3] == 0 || passIdx == 0) {
                for (i = 16; i < 21; i++) {
                    out[i] = readBitsMSBFirst(data, bitsB, &ctx->bitIndex);
                }
            }
            if (passIdx == 1) {
                if (keepGroups[0] == 1) {
                    for (i = 0; i < 6; i++) {
                        out[i] = prevCoeffs[i];
                    }
                }
                if (keepGroups[1] == 1) {
                    for (i = 6; i < 11; i++) {
                        out[i] = prevCoeffs[i];
                    }
                }
                if (keepGroups[2] == 1) {
                    for (i = 11; i < 16; i++) {
                        out[i] = prevCoeffs[i];
                    }
                }
                if (keepGroups[3] == 1) {
                    for (i = 16; i < 21; i++) {
                        out[i] = prevCoeffs[i];
                    }
                }
            }
        } else if (flags & 8) {
            *outMode = 7;
            *outFlags = 0x24;
            for (i = 0; i < 8; i++) {
                out[i] = readBitsMSBFirst(data, bitsA, &ctx->bitIndex);
            }
            for (k = 3; k < 6; k++) {
                for (j = 0; j < 3; j++) {
                    ROWS[k][j] = readBitsMSBFirst(data, bitsA, &ctx->bitIndex);
                }
            }
            for (k = 6; k < 12; k++) {
                for (j = 0; j < 3; j++) {
                    ROWS[k][j] = readBitsMSBFirst(data, bitsB, &ctx->bitIndex);
                }
            }
        } else if (flags & 0x10) {
            *outMode = 8;
            *outFlags = 0x24;
            for (k = 0; k < 6; k++) {
                for (j = 0; j < 3; j++) {
                    ROWS[k][j] = readBitsMSBFirst(data, bitsA, &ctx->bitIndex);
                }
            }
            for (k = 6; k < 12; k++) {
                for (j = 0; j < 3; j++) {
                    ROWS[k][j] = readBitsMSBFirst(data, bitsB, &ctx->bitIndex);
                }
            }
        }
    }
    if (*(s32 *)((u8 *)state + 4) == 1) {
        if ((*(s16 *)((u8 *)state + 0x1E) != 1 && *(s16 *)((u8 *)state + 0x1E) != 3) || (s32)rowIdx != 1) {
            if (index < 400) {
                b0 = (index >> 4) / 5;
                b1 = (index >> 4) % 5;
                b2 = (index & 0xF) >> 2;
                b3 = index & 3;
                *outGroup = 0;
                if (flags & 0x18) {
                    n0 = 6;
                    n1 = 9;
                    n2 = 9;
                    n3 = 9;
                    if (flags & 0x10) {
                        n0 = 9;
                    }
                } else {
                    n0 = 6;
                    n1 = 5;
                    n2 = 5;
                    n3 = 5;
                }
            }
            if (index >= 400 && index < 500) {
                b0 = ((index - 400) >> 2) / 5;
                b1 = ((index - 400) >> 2) % 5;
                b2 = (index - 400) & 3;
                b3 = 0;
                *outGroup = 0;
                if (flags & 0x18) {
                    n0 = 6;
                    n1 = 9;
                    n2 = 12;
                    n3 = 6;
                    if (flags & 0x10) {
                        n0 = 9;
                    }
                } else {
                    n0 = 6;
                    n1 = 5;
                    n2 = 7;
                    n3 = 3;
                }
            }
            if (index >= 500 && index < 512) {
                b0 = (index - 500) / 3;
                b1 = (index - 500) % 3;
                b2 = 0;
                b3 = 0;
                *outGroup = 1;
                if (flags & 0x18) {
                    n0 = 15;
                    n1 = 18;
                    n2 = 0;
                    n3 = 0;
                    if (flags & 0x10) {
                        n0 = 18;
                    }
                } else {
                    n0 = 11;
                    n1 = 10;
                    n2 = 0;
                    n3 = 0;
                }
            }
        }
        if ((*(s16 *)((u8 *)state + 0x1E) == 1 || *(s16 *)((u8 *)state + 0x1E) == 3) && (s32)rowIdx == 1) {
            half = index >> 1;
            *outSubrow = index & 1;
            if (half < 180) {
                b0 = half / 36;
                rem = half % 36;
                b1 = rem / 6;
                b2 = rem % 6;
                b3 = 0;
                *outGroup = 0;
                if (flags & 0x18) {
                    if (flags & 8) {
                        n0 = 6;
                        n1 = 15;
                        n2 = 12;
                        n3 = 0;
                    } else {
                        n0 = 12;
                        n1 = 12;
                        n2 = 12;
                        n3 = 0;
                    }
                } else {
                    n0 = 7;
                    n1 = 7;
                    n2 = 7;
                    n3 = 0;
                }
            }
            if (half >= 180 && half < 244) {
                b0 = ((half - 180) & 0x30) >> 4;
                b1 = ((half - 180) & 0xF) >> 2;
                b2 = (half - 180) & 3;
                b3 = 0;
                *outGroup = 0;
                if (flags & 0x18) {
                    if (flags & 8) {
                        n0 = 6;
                        n1 = 12;
                        n2 = 9;
                        n3 = 6;
                    } else {
                        n0 = 12;
                        n1 = 9;
                        n2 = 9;
                        n3 = 6;
                    }
                } else {
                    n0 = 6;
                    n1 = 6;
                    n2 = 6;
                    n3 = 3;
                }
            }
            if (half >= 244 && half <= 255) {
                b0 = (half - 244) / 3;
                b1 = (half - 244) % 3;
                b2 = 0;
                b3 = 0;
                *outGroup = 0;
                if (flags & 0x18) {
                    if (flags & 8) {
                        n0 = 6;
                        n1 = 18;
                        n2 = 9;
                        n3 = 0;
                    } else {
                        n0 = 15;
                        n1 = 12;
                        n2 = 9;
                        n3 = 0;
                    }
                } else {
                    n0 = 8;
                    n1 = 8;
                    n2 = 5;
                    n3 = 0;
                }
            }
        }
        for (m = 0; m < 21; m++) {
            out[m] = 0;
        }
        for (m = 0; m < 12; m++) {
            for (k = 0; k < 3; k++) {
                ROWS[m][k] = 0;
            }
        }
        ctx->bitIndex = ctx->limit;
        ctx->limit += frameBits;
        *outBitState = 0;
        if (flags & 0x18) {
            if (flags & 8) {
                *outMode = 7;
                *outFlags = 0x24;
                for (i = 0; i < 6; i++) {
                    out[i] = readBitsMSBFirst(data, b0, &ctx->bitIndex);
                }
                end = (n0 - 6) / 3 + 3;
                for (m = 3; m < end; m++) {
                    for (k = 0; k < 3; k++) {
                        ROWS[m][k] = readBitsMSBFirst(data, b0, &ctx->bitIndex);
                    }
                }
                end = (n0 - 6 + n1) / 3 + 3;
                for (m = (n0 - 6) / 3 + 3; m < end; m++) {
                    for (k = 0; k < 3; k++) {
                        ROWS[m][k] = readBitsMSBFirst(data, b1, &ctx->bitIndex);
                    }
                }
                end = (n0 - 6 + n1 + n2) / 3 + 3;
                for (m = (n0 - 6 + n1) / 3 + 3; m < end; m++) {
                    for (k = 0; k < 3; k++) {
                        ROWS[m][k] = readBitsMSBFirst(data, b2, &ctx->bitIndex);
                    }
                }
                end = (n0 - 6 + n1 + n2 + n3) / 3 + 3;
                for (m = (n0 - 6 + n1 + n2) / 3 + 3; m < end; m++) {
                    for (k = 0; k < 3; k++) {
                        ROWS[m][k] = readBitsMSBFirst(data, b3, &ctx->bitIndex);
                    }
                }
            } else {
                *outMode = 8;
                *outFlags = 0x24;
                end = n0 / 3;
                for (m = 0; m < end; m++) {
                    for (k = 0; k < 3; k++) {
                        ROWS[m][k] = readBitsMSBFirst(data, b0, &ctx->bitIndex);
                    }
                }
                end = (n0 + n1) / 3;
                for (m = n0 / 3; m < end; m++) {
                    for (k = 0; k < 3; k++) {
                        ROWS[m][k] = readBitsMSBFirst(data, b1, &ctx->bitIndex);
                    }
                }
                end = (n0 + n1 + n2) / 3;
                for (m = (n0 + n1) / 3; m < end; m++) {
                    for (k = 0; k < 3; k++) {
                        ROWS[m][k] = readBitsMSBFirst(data, b2, &ctx->bitIndex);
                    }
                }
                end = (n0 + n1 + n2 + n3) / 3;
                for (m = (n0 + n1 + n2) / 3; m < end; m++) {
                    for (k = 0; k < 3; k++) {
                        ROWS[m][k] = readBitsMSBFirst(data, b3, &ctx->bitIndex);
                    }
                }
            }
        } else {
            if (flags & 6) {
                *outMode = 7;
                *outFlags = 0x24;
            }
            for (m = 0; m < n0; m++) {
                out[m] = readBitsMSBFirst(data, b0, &ctx->bitIndex);
            }
            end = n0 + n1;
            for (m = n0; m < end; m++) {
                out[m] = readBitsMSBFirst(data, b1, &ctx->bitIndex);
            }
            end = n0 + n1;
            m = end + n2;
            for (; end < m; end++) {
                out[end] = readBitsMSBFirst(data, b2, &ctx->bitIndex);
            }
            m = n0 + n1 + n2;
            end = m + n3;
            for (; m < end; m++) {
                out[m] = readBitsMSBFirst(data, b3, &ctx->bitIndex);
            }
        }
    }
#undef ROWS
}
#pragma pop

/* Set up the 4-byte-aligned bump arena: the cursor is arenaStart rounded up to
 * a multiple of 4, and the end marker is arenaStart + arenaSize - 4. */
/* Start the bump arena: gArenaCursor = arenaStart rounded up to a 4-byte boundary (always advanced by at least one word) and gArenaEnd = arenaStart + arenaSize - 4 (last usable word start). */ void initDecodeArena(s32 arenaStart, s32 arenaSize) {
    u32 mod4;
    s32 padTo4;
    s32 limit;
    mod4 = (u32)arenaStart << 0x1E;
    padTo4 = (u32)arenaStart >> 0x1F;
    mod4 = mod4 - padTo4;
    limit = arenaStart + arenaSize;
    mod4 = (mod4 << 2) | (mod4 >> 0x1E);
    padTo4 = mod4 + padTo4;
    gArenaEnd = limit - 4;
    padTo4 = 4 - padTo4;
    gArenaCursor = (void *)((u32)arenaStart + padTo4);
}

extern "C" void* allocFromArena(s32 size) {
    /* Bump-allocate size bytes from the arena; returns the previous cursor, or NULL if it would pass the arena end. */
    u32 prevPos = (u32)gArenaCursor;
    u32 newPos = prevPos + (size & 0xFFFFFFFC) + (((u32)(-(size & 3) | (size & 3)) >> 29) & 4);
    gArenaCursor = (void*)newPos;
    if (newPos > (u32)gArenaEnd) {
        gArenaCursor = (void*)prevPos;
        return NULL;
    }
    return (void*)prevPos;
}

extern void *lbl_8055DD94;
/* Arena allocator: set the bump-allocation cursor to a new address (rewind/reset point). */ extern "C" void setArenaCursor(void *cursor) {
    /* Arena allocator: set the bump-allocation cursor to a new address (rewind/reset point). */
    gArenaCursor = cursor;
}

#pragma push
#pragma optimize_for_size off
#pragma opt_unroll_loops on
/* Fill sizeInBytes bytes of dest with the 32-bit value, 16 bytes per loop iteration plus a word tail. */ extern "C" void fillMemory(s32 *dest, s32 value, u32 sizeInBytes) {
    u32 count = sizeInBytes >> 4;
    u32 tail = (sizeInBytes >> 2) & 3;
    for (; count != 0; count--) {
        dest[0] = value;
        dest[1] = value;
        dest[2] = value;
        dest[3] = value;
        dest += 4;
    }
    for (; tail != 0; tail--) {
        *dest++ = value;
    }
}
#pragma pop
extern "C" void applySynthStages(s32, s32, s32, s32);
extern "C" s32 fft32Transform(s32, void *);
#pragma push
#pragma use_lmw_stmw on
#pragma dont_inline applySynthStages
void fn_800C4CF4(void *arg0, s32 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5) {
  struct W16 { s32 v; } w16;
  struct W17 { s32 v; } w17;
  s32 &var_r16 = w16.v;
  s32 &var_r17 = w17.v;
  register s32 var_r29;
  register s32 var_r28;
  register s32 var_r27;
  register s32 var_r26;
  register s32 var_r25;
  register s32 var_r24;
  register s8 inner;
  register s32 var_r22;
  void *new_var;
  var_r29 = 0x480;
  if ((*((s32 *) (((u8 *) arg0) + 4))) == 1)
  {
    var_r29 = 0x240;
  }
  var_r28 = arg2;
  var_r22 = 0;
  var_r27 = 0;
  var_r17 = 0;
  var_r26 = 0;
  var_r16 = 0;
  new_var = arg0;
  do
  {
    *((s16 *) (((u8 *) new_var) + 0x27C)) = (*((s16 *) (((u8 *) arg0) + 0x27C))) - 0x40;
    if ((*((s16 *) (((u8 *) arg0) + 0x27C))) < 0)
    {
      *((s16 *) (((u8 *) arg0) + 0x27C)) = 0x3C0;
    }
    var_r25 = arg1;
    var_r24 = var_r28;
    for (inner = 0; inner < arg4; inner++)
    {
      fft32Transform(var_r24, (void *) (var_r25 + ((*((s16 *) (((u8 *) new_var) + 0x27C))) * 4)));
      var_r25 += 0x1000;
      var_r24 += 0x80;
    }

    if (arg4 == 2)
    {
      if (arg5 == 0)
      {
        ((void (*)(s32, s32, s32, s32)) applySynthStages)(arg1, arg3 + var_r17, *((s16 *) (((u8 *) new_var) + 0x27C)), arg5);
        ((void (*)(s32, s32, s32, s32)) applySynthStages)(arg1 + 0x1000, arg3 + ((var_r27 + 1) * 2), *((s16 *) (((u8 *) arg0) + 0x27C)), arg5);
      }
      else
      {
        ((void (*)(s32, s32, s32, s32)) applySynthStages)(arg1, arg3 + var_r16, *((s16 *) (((u8 *) arg0) + 0x27C)), arg5);
        var_r25 = *((s16 *) (((u8 *) new_var) + 0x27C));
        ((void (*)(s32, s32, s32, s32)) applySynthStages)(arg1 + 0x1000, arg3 + ((var_r26 + var_r29) * 2), var_r25, arg5);
      }
    }
    else
    {
      ((void (*)(s32, s32, s32, s32)) applySynthStages)(arg1, arg3 + var_r16, *((s16 *) (((u8 *) arg0) + 0x27C)), 1);
    }
    var_r28 += 0x100;
    var_r27 += 0x40;
    var_r17 = var_r17 + 0x80;
    var_r26 += 0x20;
    var_r16 += 0x40;
    ++var_r22;
  }
  while (var_r22 < 0x12);
}
#pragma pop

#pragma push
#pragma opt_common_subs off
/* 32-point fixed-point FFT: permute the 32 samples into the scratch block, run the stride-16/8/4/2/1 butterfly stages with the sFft32Twiddles table, then unscramble the result into out (the DC/mirrored bins and the two spectrum halves). */ extern "C" s32 fft32Transform(s32 arg0, void *arg1) {
    s32 sp[0x20];
    s32 temp_r0;
    s32 temp_r0_3;
    s32 temp_r0_5;
    s32 temp_r4;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r5;
    s32 temp_r5_3;
    s32 temp_r6;
    s32 *out = (s32 *)arg1;

    permuteFftInput(sp, (void *)arg0, 0);
    fftButterflyStride16(sp, sp + 16, (s32 *)sFft32Twiddles);
    fftButterflyStride8(sp, sp + 8, (s32 *)((u8 *)sFft32Twiddles + 0x40));
    fftButterflyStride4(sp, sp + 4, (s32 *)((u8 *)sFft32Twiddles + 0x60));
    fftButterflyStride2(sp, sp + 2, (void *)((u8 *)sFft32Twiddles + 0x70));
    fftButterflyStride1(sp, sp + 1, (s32 *)((u8 *)sFft32Twiddles + 0x78));

    out[0xC0 / 4] = -sp[0];
    temp_r0 = sp[31] + sp[30] + (sp[24] + sp[28]);
    out[0xBC / 4] = -(sp[16] + temp_r0);
    temp_r4 = sp[15] + (sp[12] + sp[14]);
    out[0xB8 / 4] = -(sp[8] + temp_r4);
    temp_r5 = sp[23] + (sp[20] + sp[22]);
    out[0xB4 / 4] = -(temp_r5 + temp_r0);
    out[0xB0 / 4] = -(sp[7] + (sp[4] + sp[6]));
    temp_r0 += ((sp[26] + sp[27]) - sp[24]);
    out[0xAC / 4] = -(temp_r5 + temp_r0);
    temp_r4 += (sp[10] + sp[11]);
    out[0xA8 / 4] = -temp_r4;
    out[0xA4 / 4] = -(temp_r0 + (sp[18] + sp[19]));
    out[0xA0 / 4] = -(sp[2] + sp[3]);
    temp_r0 = temp_r0 + (sp[29] - sp[28]);
    out[0x9C / 4] = -(temp_r0 + (sp[18] + sp[19]));
    temp_r4 = temp_r4 + (sp[13] - sp[12]);
    out[0x98 / 4] = -temp_r4;
    temp_r5 += (sp[21] - sp[20]);
    out[0x94 / 4] = -(temp_r5 + temp_r0);
    out[0x90 / 4] = -(sp[7] + (sp[5] + sp[6]));
    temp_r0 += ((sp[25] - sp[26]) - sp[27]);
    out[0x8C / 4] = -(temp_r5 + temp_r0);
    temp_r4 = temp_r4 + ((sp[9] - sp[10]) - sp[11]);
    out[0x88 / 4] = -temp_r4;
    out[0x84 / 4] = -(sp[17] + temp_r0);
    temp_r6 = sp[1];
    out[0] = temp_r6;
    temp_r6 *= -1;
    temp_r0 = temp_r0 - sp[30];
    out[1] = sp[17] + temp_r0;
    out[2] = temp_r4 - sp[14];
    temp_r5 = temp_r5 - sp[22];
    out[3] = temp_r5 + temp_r0;
    out[4] = sp[5] + sp[7];
    temp_r0 += (sp[27] - sp[25]);
    out[5] = temp_r5 + temp_r0;
    out[6] = sp[15] + (sp[11] + sp[13]);
    temp_r0 += sp[19];
    out[7] = temp_r0;
    out[8] = sp[3];
    out[9] = temp_r0 - sp[29];
    out[10] = sp[11] + sp[15];
    out[11] = sp[31] + (sp[23] + sp[27]);
    out[12] = sp[7];
    out[13] = sp[23] + sp[31];
    out[14] = sp[15];
    out[15] = sp[31];
    out[16] = 0;
    out[0x80 / 4] = temp_r6;
    return 0;
}
#pragma pop
extern "C" void fftButterflyStride16(s32 *arg0, s32 *arg1, s32 *arg2)
{
    int unused_choice;
    int record_index;
    s32 i = 0;
    for (; i < 4; i++)
    {
        s32 b, a, s, d;
        b = arg1[0]; a = arg0[0]; s = a + b; d = a - b;
        arg0[0] = s; arg1[0] = (s32)(((s64)d * arg2[0]) >> 24);
        unused_choice = arg0 ? 1 : 2;
        b = arg1[(1)]; a = arg0[(1)]; s = a + b; d = a - b;
        arg0[(1)] = s; arg1[(1)] = (s32)(((s64)arg2[(1)] * d) >> 24);
        b = arg1[2]; a = arg0[2]; s = a + b; d = a - b;
        arg0[2] = s; arg1[2] = (s32)(((s64)arg2[2] * d) >> 24);
        b = arg1[3]; a = arg0[3]; s = a + b; d = a;
 d -= b;
        arg0[3] = s; arg1[3] = (s32)(((s64)arg2[3] * d) >> 24);
        arg0 += 4;
        arg1 += 4;
        arg2 += 4;
    }
}

#pragma push
#pragma opt_lifetimes off
/* Stride-8 butterfly stage of the 32-point fixed-point FFT: over two 16-lane
 * blocks, store each of the 8 lane pairs' sum in `sum` and the difference
 * scaled by a per-lane fixed-point coefficient (>> 24) in `diff`. */
void fftButterflyStride8(s32 *sum, s32 *diff, s32 *scales) {
    s32 i;
    for (i = 0; i < 2; i++) {
        s32 s, d, a;
        s = sum[0] + diff[0]; d = sum[0] - diff[0]; sum[0] = s; diff[0] = (s32)(((s64)d * scales[0]) >> 24);
        s = sum[1] + diff[1]; d = sum[1] - diff[1]; sum[1] = s; diff[1] = (s32)(((s64)d * scales[1]) >> 24);
        s = sum[2] + diff[2]; d = sum[2] - diff[2]; sum[2] = s; diff[2] = (s32)(((s64)d * scales[2]) >> 24);
        s = sum[3] + diff[3]; d = sum[3] - diff[3]; sum[3] = s; diff[3] = (s32)(((s64)d * scales[3]) >> 24);
        s = sum[4] + diff[4]; d = sum[4] - diff[4]; sum[4] = s; diff[4] = (s32)(((s64)d * scales[4]) >> 24);
        s = sum[5] + diff[5]; d = sum[5] - diff[5]; sum[5] = s; diff[5] = (s32)(((s64)d * scales[5]) >> 24);
        s = (a = sum[6]) - (-diff[6]); d = a - diff[6]; sum[6] = s; diff[6] = (s32)(((s64)d * scales[6]) >> 24);
        s = sum[7] + diff[7]; d = sum[7] - diff[7]; sum[7] = s; diff[7] = (s32)(((s64)d * scales[7]) >> 24);
        sum += 16;
        diff += 16;
    }
}
#pragma pop
void fftButterflyStride4(s32 *sum, s32 *diff, s32 *scales) {
    /* One butterfly stage of the fixed-point FFT: over 4 groups of 4 lanes, store
     * each pair's sum in `sum` and the difference scaled by a per-lane
     * fixed-point coefficient (>> 24) in `diff`. */
    s32 scale0 = scales[0];
    s32 scale1 = scales[1];
    s32 scale2 = scales[2];
    s32 scale3 = scales[3];
    for (s32 i = 0; i < 4; i++) {
        s32 bb, aa, dd;
        bb = diff[0]; aa = sum[0]; dd = aa - bb;
        sum[0] = aa + bb; diff[0] = (s32)(((s64)dd * scale0) >> 24);
        bb = diff[1]; aa = sum[1]; dd = aa - bb;
        sum[1] = aa + bb; diff[1] = (s32)(((s64)dd * scale1) >> 24);
        bb = diff[2]; aa = sum[2]; dd = aa - bb;
        aa += bb; sum[2] = aa; diff[2] = (s32)(((s64)dd * scale2) >> 24);
        bb = diff[3]; aa = sum[3]; dd = aa - bb;
        sum[3] = aa + bb; diff[3] = (s32)(((s64)dd * scale3) >> 24);
        sum += 8;
        diff += 8;
    }
}

/* Stride-2 butterfly stage of the 32-point FFT: for each of four 8-lane blocks, combine the pairs at offsets 0, 1, 4, 5 (sum <- sum+diff, diff <- (sum-diff)*scale >> 24) using two fixed-point twiddle factors from scales. */
extern "C" void fftButterflyStride2(void *sumBlock, void *diffBlock, void *scales) {
    s32 scale0 = ((s32 *)scales)[0];
    s32 scale1 = ((s32 *)scales)[1];
    s32 *sum = (s32 *)sumBlock;
    s32 *diff = (s32 *)diffBlock;
    for (s32 laneBlock = 0; laneBlock < 4; laneBlock++) {
        s32 diffVal, sumVal, delta;
        diffVal = diff[0]; sumVal = sum[0]; delta = sumVal - diffVal;
        sum[0] = sumVal + diffVal; diff[0] = (s32)(((s64)delta * scale0) >> 24);
        diffVal = diff[1]; sumVal = sum[1]; delta = sumVal - diffVal;
        sum[1] = sumVal + diffVal; diff[1] = (s32)(((s64)delta * scale1) >> 24);
        diffVal = diff[4]; sumVal = sum[4]; delta = sumVal - diffVal;
        sumVal += diffVal; sum[4] = sumVal; diff[4] = (s32)(((s64)delta * scale0) >> 24);
        diffVal = diff[5]; sumVal = sum[5]; delta = sumVal - diffVal;
        sum[5] = sumVal + diffVal; diff[5] = (s32)(((s64)delta * scale1) >> 24);
        sum += 8;
        diff += 8;
    }
}

/* Stride-1 butterfly stage of the 32-point fixed-point FFT: for each of four 8-lane
 * blocks, combine the adjacent pairs at lanes 0, 2, 4, 6 (sum <- sum+diff,
 * diff <- (sum-diff)*scale >> 24) using one fixed-point twiddle factor. */
extern "C" void fftButterflyStride1(void *sumBlock, void *diffBlock, s32 *scalePtr) {
    s32 scale = *scalePtr;
    s32 *sum = (s32 *)sumBlock;
    s32 *diff = (s32 *)diffBlock;
    for (s32 laneBlock = 0; laneBlock < 4; laneBlock++) {
        s32 diffVal, sumVal, delta;
        diffVal = diff[0]; sumVal = sum[0]; delta = sumVal - diffVal;
        sum[0] = sumVal + diffVal; diff[0] = (s32)(((s64)delta * scale) >> 24);
        diffVal = diff[2]; sumVal = sum[2]; delta = sumVal - diffVal;
        sum[2] = sumVal + diffVal; diff[2] = (s32)(((s64)delta * scale) >> 24);
        diffVal = diff[4]; sumVal = sum[4]; delta = sumVal - diffVal;
        sumVal += diffVal; sum[4] = sumVal; diff[4] = (s32)(((s64)delta * scale) >> 24);
        diffVal = diff[6]; sumVal = sum[6]; delta = sumVal - diffVal;
        sum[6] = sumVal + diffVal; diff[6] = (s32)(((s64)delta * scale) >> 24);
        sum += 8;
        diff += 8;
    }
}

extern "C" void permuteFftInput(void *dst, void *src, s32 isSingleBlock) {
    /* Copy 16 or 32 u32 words from src to dst in the FFT's internal (Gray-code) order; singleBlock == 1 copies only the first half. */
    s32 *dstWords = (s32 *)dst;
    s32 *srcWords = (s32 *)src;

    dstWords[0] = srcWords[0];
    dstWords[1] = srcWords[1];
    dstWords[2] = srcWords[3];
    dstWords[3] = srcWords[2];
    dstWords[4] = srcWords[7];
    dstWords[5] = srcWords[6];
    dstWords[6] = srcWords[4];
    dstWords[7] = srcWords[5];
    dstWords[8] = srcWords[15];
    dstWords[9] = srcWords[14];
    dstWords[10] = srcWords[12];
    dstWords[11] = srcWords[13];
    dstWords[12] = srcWords[8];
    dstWords[13] = srcWords[9];
    dstWords[14] = srcWords[11];
    dstWords[15] = srcWords[10];

    if (isSingleBlock != 1) {
        dstWords[16] = srcWords[31];
        dstWords[17] = srcWords[30];
        dstWords[18] = srcWords[28];
        dstWords[19] = srcWords[29];
        dstWords[20] = srcWords[24];
        dstWords[21] = srcWords[25];
        dstWords[22] = srcWords[27];
        dstWords[23] = srcWords[26];
        dstWords[24] = srcWords[16];
        dstWords[25] = srcWords[17];
        dstWords[26] = srcWords[19];
        dstWords[27] = srcWords[18];
        dstWords[28] = srcWords[23];
        dstWords[29] = srcWords[22];
        dstWords[30] = srcWords[20];
        dstWords[31] = srcWords[21];
    }
}

#pragma optimize_for_size off
void fn_800C57B0(s32 arg0, s32 arg1, s32 arg2, s32 *arg3) {
    s32 i;
    s32 i_b;
    s32 *p5;
    s32 *p7;

    if ((arg2 & 7) != 0) {
        p7 = (s32 *)((u8 *)arg3 + 0x3F00);
        p5 = (s32 *)((u8 *)arg3 + 0x1B00);
        for (i_b = 0; i_b < arg0; i_b++) {
            s32 a = *p5;
            s32 b = *p7;
            *p5++ = a + b;
            *p7++ = a - b;
        }
    } else if ((arg2 & 8) != 0) {
        p5 = (s32 *)((u8 *)arg3 + 0x1B00);
        p7 = (s32 *)((u8 *)arg3 + 0x3F00);
        for (i = 0; i < 36; i++) {
            s32 a = *p5;
            s32 b = *p7;
            *p5++ = a + b;
            *p7++ = a - b;
        }
        p7 = (s32 *)((u8 *)arg3 + 0x2430);
        p5 = (s32 *)((u8 *)arg3 + 0x30);
        for (i = 0; i < arg1; i++) {
            s32 a = *p5;
            s32 b = *p7;
            *p5++ = a + b;
            *p7++ = a - b;
        }
        p7 = (s32 *)((u8 *)arg3 + 0x2D30);
        p5 = (s32 *)((u8 *)arg3 + 0x930);
        for (i = 0; i < arg1; i++) {
            s32 a = *p5;
            s32 b = *p7;
            *p5++ = a + b;
            *p7++ = a - b;
        }
        p7 = (s32 *)((u8 *)arg3 + 0x3630);
        p5 = (s32 *)((u8 *)arg3 + 0x1230);
        for (i = 0; i < arg1; i++) {
            s32 a = *p5;
            s32 b = *p7;
            *p5++ = a + b;
            *p7++ = a - b;
        }
    } else if ((arg2 & 0x10) != 0) {
        p7 = (s32 *)((u8 *)arg3 + 0x2400);
        p5 = arg3;
        for (i = 0; i < arg1; i++) {
            s32 a = *p5;
            s32 b = *p7;
            *p5++ = a + b;
            *p7++ = a - b;
        }
        p7 = (s32 *)((u8 *)arg3 + 0x2D00);
        p5 = (s32 *)((u8 *)arg3 + 0x900);
        for (i = 0; i < arg1; i++) {
            s32 a = *p5;
            s32 b = *p7;
            *p5++ = a + b;
            *p7++ = a - b;
        }
        p7 = (s32 *)((u8 *)arg3 + 0x3600);
        p5 = (s32 *)((u8 *)arg3 + 0x1200);
        for (i = 0; i < arg1; i++) {
            s32 a = *p5;
            s32 b = *p7;
            *p5++ = a + b;
            *p7++ = a - b;
        }
    }
}
/* Encode a block of PCM samples into 4-bit Nintendo ADPCM.
 *
 * Every sample is described by the sign of its difference from the predicted
 * value plus the three steps - a whole step size, half of it and a quarter of
 * it - that difference still fills; those four bits go into the caller's
 * buffer two samples to a byte, the even sample in the high nibble.  The step
 * size itself then stretches by the factor of the step the sample fell in and
 * stays within 127 and 0x6000, which is what lets the encoder follow a
 * signal that grows or fades.  The state of that follow-up - predicted value,
 * step size and the difference left over - is taken from the caller's
 * WENCInfo when flag carries WENC_FLAG_USER_INFO and is written back to it at
 * the end, so a stream is encoded block after block; without it encoding
 * starts again from a silent sample and the smallest step.  The number of
 * samples encoded is returned.
 */
extern "C" s32 WENCGetEncodeData(void *infoArg, u32 flag, const s16 *pcmData, s32 samples, void *adpcmArg) {
    /* step size factor of the eighth the sample's difference fell in */
    const f64 stepSize[] = {0.89843750, 0.89843750, 0.89843750, 0.89843750,
                            1.19921875, 1.59765625, 2.00000000, 2.39843750};

    u8 *dst;
    const s16 *src;
    int i;
    s32 da;
    s32 l3, l2, l1, l0;
    s32 dlx;
    s32 xnc;
    s32 offset;
    s32 index;
    s32 encodeSize;
    s32 xn;
    s32 dl;
    s32 qn;
    s32 dn;
    s32 dlh;
    s32 dlq;
    u8 by;
    WENCInfo *info = (WENCInfo *)infoArg;

    encodeSize = (samples + 1) / 2;
    memset(adpcmArg, 0, encodeSize);

    src = pcmData;
    dst = (u8 *)adpcmArg;

    if ((flag & WENC_FLAG_USER_INFO) == 0) {
        xn = 0;
        dl = 127;
        qn = 0;
        dn = 0;
        dlh = 0;
        dlq = 0;
    } else {
        xn = info->xn;
        dl = info->dl;
        qn = info->qn;
        dn = info->dn;
        dlh = info->dlh;
        dlq = info->dlq;
    }

    for (i = 0; i < samples; i++) {
        l0 = 0;
        l1 = 0;
        l2 = 0;
        l3 = 0;

        da = *src++;
        if (da < xn) {
            l3 = 1;
        }

        dn = __abs(da - xn);
        if (dn >= dl) {
            l2 = 1;
            dn -= dl;
        }

        dlh = dl / 2;
        if (dn >= dlh) {
            l1 = 1;
            dn -= dlh;
        }

        dlq = dlh / 2;
        if (dn >= dlq) {
            l0 = 1;
            dn -= dlq;
        }

        dlx = dlq / 2;
        qn = (1 - l3 * 2) * (dl * l2 + dlh * l1 + dlq * l0 + dlx);

        if (qn > 0xFFFF) {
            qn = 0xFFFF;
        }
        if (qn < -0x10000) {
            qn = -0x10000;
        }

        xnc = xn + qn;
        if (xnc > 0x7FFF) {
            xnc = 0x7FFF;
        }
        if (xnc < -0x8000) {
            xnc = -0x8000;
        }

        xn = xnc;
        offset = (i & 1) == 0 ? 4 : 0;

        by = l3 * 8 + l2 * 4 + l1 * 2 + l0;
        dst[i / 2] |= by << offset;

        index = l2 * 4 + l1 * 2 + l0;
        dl *= stepSize[index];

        if (dl <= 127) {
            dl = 127;
        }
        if (dl >= 0x6000) {
            dl = 0x6000;
        }
    }

    info->xn = xn;
    info->dl = dl;
    info->qn = qn;
    info->dn = dn;
    info->dlh = dlh;
    info->dlq = dlq;

    return samples;
}

/* AXFX allocation hook: allocate size bytes from the home-button manager's allocator (gHomeButtonAllocatorPtr). */ extern "C" void* allocHomeButtonFxMemory(u32 size) {
#define s_hbmAllocator gHomeButtonAllocatorPtr
    /* AXFX allocation hook: allocate `size` bytes from the home-button manager's allocator. */
    return MEMAllocFromAllocator(s_hbmAllocator, size);
#undef s_hbmAllocator
}

extern "C" void HomeButton_shutdownSound(void*);
extern "C" void* gHbmAllocator[];
extern "C" u32 lbl_8055DD90;

/* AXFX free hook: release block back to the home-button manager's allocator (gHomeButtonAllocatorPtr). */ extern "C" void freeHomeButtonFxMemory(u32 ptr) {
#define s_hbmAllocator gHomeButtonAllocatorPtr
    /* AXFX free hook: release `ptr` back to the home-button manager's allocator. */
    MEMFreeToAllocator(s_hbmAllocator, (void*)ptr);
#undef s_hbmAllocator
}

/* Initializes the home-button system from the HBM resource block: builds its heap allocator, allocates and constructs the home-button state object, then runs its setup. */ extern "C" void initHomeButton(void *hbmResources) {
    void *homeButton;

    /* Initialize the home-button heap/allocator from the provided memory block,
       allocate and construct the 0x758-byte home-button state object, and run its setup. */
    MEMInitAllocatorForExpHeap(&gHomeButtonAllocator,
                               MEMCreateExpHeapEx(*(void **)((u8 *)hbmResources + 0x10),
                                                  *(u32 *)((u8 *)hbmResources + 0x24), 0),
                               0x20);
    gHomeButtonAllocatorPtr = &gHomeButtonAllocator;
    sHbmTextAllocator = &gHomeButtonAllocator;
    homeButton = MEMAllocFromAllocator(&gHomeButtonAllocator, 0x758);
    if (homeButton != NULL) {
        if (homeButton != NULL) {
            homeButton = constructHomeButton(homeButton, hbmResources);
        }
        gHomeButton = homeButton;
    }
    fn_800C6CE8(gHomeButton);
}

/* Tears down the Home Button manager: runs the instance's destructor, frees it
 * from the HBM allocator, clears the singleton pointer, and destroys the HBM heap. */
extern "C" void shutdownHomeButtonController(void) {
    deleteHomeButtonController(gHomeButton, -1);
    MEMFreeToAllocator(gHomeButtonAllocatorPtr, gHomeButton);
    gHomeButton = NULL;
    MEMDestroyExpHeap(gHomeButtonAllocatorPtr->heap);
}

/* Initialize the game's HomeButton manager singleton (tail call to homebutton::HomeButton::init on gHomeButton). */
extern "C" void setupHomeButtonManager(void) {
    init__Q210homebutton10HomeButtonFv(gHomeButton);
}

extern "C" void fn_800C81F0(void*, s32);
extern "C" void HomeButton_applyLayoutScale(void*, s32);
/* RealName: HBMUpdateHomeButtonManager (tentative). Updates the Home Button manager with the given input/state arg, returning the manager's result value at +0xAC when state (+0x10) is 0x12, otherwise -1. */
/* Update the Home Button manager; return its result at +0xAC when state (+0x10) is 0x12, else -1. */ extern "C" s32 updateHomeButtonManager(s32 updateArg) {
    fn_800C81F0(gHomeButton, updateArg);
    if (*(s32*)((u8*)gHomeButton + 0x10) != 0x12) {
        return -1;
    }
    return *(s32*)((u8*)gHomeButton + 0xAC);
}

extern "C" void *gHomeButton;
extern "C" f32 lbl_80560DC0;
extern "C" f32 lbl_80560DC4;
extern "C" void setupUntexturedGxState(void);
extern "C" void GXSetTevColor(u32, void *);
extern "C" void GXBegin(u8, u8, u16);
/* drawHomeButtonOverlay: draw the home-button UI quad for the Home menu's 2D
 * overlay (called from HomeMenu_setupGXForOverlay while the menu is active).
 * Dispatches the control block's (gHomeButton) draw callbacks at +0x1E0/+0x1E4
 * with the block's +0x200 buffer, then draws a fullscreen GX quad tinted with
 * the block's RGB (+0x408..+0x40A) and an alpha of value*255/divisor
 * (+0x3FC / +0x400, clamped to a byte). */
extern "C" void drawHomeButtonOverlay(void) {
    s32 i;
    u8 *entry;
    u8 *base = (u8 *)gHomeButton;
    struct Dispatch {
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(void *);
    };

    ((Dispatch **)(base + 0x1E0))[0]->d8(base + 0x200);
    if (*(s32 *)(*(u8 **)(base + 4) + 0x20) == 0) {
        entry = base + 0xC;
        i = 3;
        do {
            ((Dispatch **)(entry + 0x1E4))[0]->d8(base + 0x200);
            i--;
            entry -= 4;
        } while (i >= 0);
    }

    s32 value = *(s32 *)(base + 0x3FC);
    s32 numerator = (value << 8) - value;
    i = (numerator / *(s32 *)(base + 0x400)) & 0xFF;
    setupUntexturedGxState();

    u8 color[4];
    u32 packed;
    color[0] = *(u8 *)(base + 0x408);
    color[1] = *(u8 *)(base + 0x409);
    color[2] = *(u8 *)(base + 0x40A);
    color[3] = (u8)i;
    packed = *(u32 *)color;
    GXSetTevColor(1, &packed);
    GXBegin(0x80, 0, 4);
    *(volatile f32 *)0xCC008000 = lbl_80560DC0;
    *(volatile f32 *)0xCC008000 = lbl_80560DC0;
    *(volatile f32 *)0xCC008000 = lbl_80560DC4;
    *(volatile f32 *)0xCC008000 = lbl_80560DC0;
    *(volatile f32 *)0xCC008000 = lbl_80560DC4;
    *(volatile f32 *)0xCC008000 = lbl_80560DC4;
    *(volatile f32 *)0xCC008000 = lbl_80560DC0;
    *(volatile f32 *)0xCC008000 = lbl_80560DC4;
}

/* Return the Home Button manager's result at +0xAC when its state (+0x10)
 * is 0x12, otherwise -1. */
/* Return the home-button manager's stored result (+0xAC) once its state (+0x10) is 0x12, otherwise -1. */ extern "C" s32 HomeButton_getResult(void) {
    if (*(s32*)((u8*)gHomeButton + 0x10) != 0x12) {
        return -1;
    }
    return *(s32*)((u8*)gHomeButton + 0xAC);
}

// Applies the home-button layout scale to the HBM manager singleton via HomeButton_applyLayoutScale.
/* Turn the Home Button menu's layout scale on or off on the HBM manager singleton. */ extern "C" void homeButtonApplyLayoutScale(u32 enable) {
    HomeButton_applyLayoutScale(gHomeButton, enable);
}

// Returns the status/setting byte at offset 0x88 of the Home Button (HBM) manager singleton.
/* Returns the status byte at offset 0x88 of the nw4hbm::homebutton::HomeButton manager singleton (gHomeButton); set to 1 by the pane-0xF5 handler, cleared when the menu opens, and logged by HomeMenu_processRequest before the reboot/shutdown decision. */ extern "C" u8 homeButtonGetStatusByte(void) {
    return *(u8 *)((char *)gHomeButton + 0x88);
}

extern "C" s32 AIGetDMAStatus(void);
extern "C" s32 TRKPostEvent(void *);
extern "C" s32 TRKMessageSend(void *);
extern "C" void InitSoundSystem__Q36nw4hbm3snd11SoundSystemFll(s32, s32);
extern "C" void *memorySoundArchiveCtor(void *);
extern "C" s32 Setup__Q36nw4hbm3snd18MemorySoundArchiveFPCv(void *, s32);
extern "C" void HBMBase_setupSoundArchivePlayer(void *, void *, s32);
#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
static char s_hbmbase_file[0x4C] = "HBMBase.cpp";
static char s_hbmbase_assert_msg[0x34] = "NW4HBM:Failed assertion mpMemorySoundArchive";
static char s_hbmbase_setup_msg[0x90] = "Cannot setup MemorySoundArchive";
static const char *s_hbmbase_cursorLyt[16] = { s_hbmbase_file };
static const char *s_hbmbase_paneName[48] = { s_hbmbase_file };
static const char *s_hbmbase_groupName[23] = { s_hbmbase_file };
static const char *s_hbmbase_anmName[81] = { s_hbmbase_file };
static const char *s_hbmbase_pairAnmName[68] = { s_hbmbase_file };
static const char *s_hbmbase_pairGroupName[132] = { s_hbmbase_file };
static const char *s_hbmbase_grpAnmName[110] = { s_hbmbase_file };
static const char *s_hbmbase_grpGroupName[103] = { s_hbmbase_file };
static const char *s_hbmbase_textPaneName[83] = { s_hbmbase_file };
static char s_hbmbase_msgB70[0x28] = "a";
static char s_hbmbase_msgB98[0x2C] = "a";
static char s_hbmbase_msgBC4[0x2C] = "a";
static char s_hbmbase_msgBF0[0x30] = "a";
static char s_hbmbase_msgC20[0x30] = "a";
static char s_hbmbase_msgC50[0x34] = "a";
static char s_hbmbase_msgC84[0x34] = "a";
static char s_hbmbase_msgCB8[0x28] = "a";
static char s_hbmbase_layout_msg[0x28] = "NW4HBM:Failed assertion mpLayoutName";
static char s_hbmbase_anime_msg[] = "NW4HBM:Failed assertion mpAnimeName";
/* Home Button sound bring-up (HBMBase.cpp): create the HBM frame heap over heapBuffer
 * and point the shared gHbmAllocator at it, make sure the AI/tracker subsystem is
 * running, start nw4hbm's sound system, then allocate and construct the
 * MemorySoundArchive from the loaded HBM archive data and install it on the
 * gHomeButton singleton (+0x5C8) before handing it to the archive player setup.
 * Panics when the archive cannot be allocated or set up. */
extern "C" void HBMBase_setupMemorySoundArchive(s32 soundArchiveData, void *heapBuffer, u32 heapSize) {
    void *homeButton;
    void *archive;

    MEMInitAllocatorForFrmHeap((MEMAllocator *)gHbmAllocator,
                               MEMCreateFrmHeapEx(heapBuffer, heapSize, 0), 0x20);
    homeButton = gHomeButton;
    if (AIGetDMAStatus() == 0) {
        TRKPostEvent(0);
        ((s32 (*)(void))TRKMessageSend)();
    }
    InitSoundSystem__Q36nw4hbm3snd11SoundSystemFll(4, 3);
    archive = MEMAllocFromAllocator((MEMAllocator *)gHbmAllocator, 0x150);
    if (archive != NULL) {
        if (archive != NULL) {
            archive = memorySoundArchiveCtor(archive);
        }
        *(void **)((u8 *)homeButton + 0x5C8) = archive;
    }
    if (*(void * volatile *)((u8 *)homeButton + 0x5C8) == NULL) {
        Panic__Q26nw4hbm2dbFPCciPCce(s_hbmbase_file, (s32)0xEFC, s_hbmbase_assert_msg);
    }
    if (Setup__Q36nw4hbm3snd18MemorySoundArchiveFPCv(*(void * volatile *)((u8 *)homeButton + 0x5C8), soundArchiveData) == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(s_hbmbase_file, (s32)0xF01, s_hbmbase_setup_msg);
    }
    HBMBase_setupSoundArchivePlayer(homeButton, *(void * volatile *)((u8 *)homeButton + 0x5C8), 0);
}
#pragma pop
/* Shut down the home-button sound manager, then destroy the frame heap backing its allocator. */ extern "C" void homeButtonShutdownAndFreeHeap(void) {
    /* Shut down the home-button sound manager, then destroy the frame heap backing its allocator. */
    HomeButton_shutdownSound(gHomeButton);
    MEMDestroyFrmHeap(*(MEMiHeapHead **)(gHbmAllocator + 1));
}

/* Updates the home button sound archive player and, for the first four slots,
 * advances controller sound state from the manager object. */
/* Per-frame sound update: advance the HBM sound archive player at +0x5C0, then each of the four controllers' sound player (pointers at +0x254..+0x260). */ extern "C" void HomeButton_updateSound(void) {
    s32 i;
    u8 *homeButton;
    homeButton = (u8 *)gHomeButton;
    if (*(void **)(homeButton + 0x5C0) != NULL) {
        Update__Q36nw4hbm3snd18SoundArchivePlayerFv(*(void **)(homeButton + 0x5C0));
    }
    i = 0;
    do {
        if (i < 4) {
            updateSound__Q210homebutton10ControllerFv(*(void **)(homeButton + 0x254));
        }
        i += 1;
        homeButton += 4;
    } while (i < 4);
}

extern "C" void *__ct__Q34nw4r3lyt8DrawInfoFv(void *);
/* Initializes a HomeButton-like object: stores the owner pointer, clears state and
 * display fields, constructs the embedded nw4r::lyt::DrawInfo at +0x200, creates
 * the per-controller OSAlarm pairs plus a final alarm, and clears tail state. */
/* Constructs a home-button state object: stores its HBM data info, resets state/display fields, builds the embedded DrawInfo and per-controller OSAlarms, and returns the object. */ extern "C" void *constructHomeButton(void *homeButton, void *dataInfo) {
    u8 *self = (u8 *)homeButton;
    s32 offset, i;
    M2C_FIELD(self, void **, 4) = dataInfo;
    M2C_FIELD(self, u32 *, 0x1E0) = 0;
    M2C_FIELD(self, u32 *, 0x1F8) = 0;
    __ct__Q34nw4r3lyt8DrawInfoFv(self + 0x200);
    M2C_FIELD(self, u32 *, 0x3FC) = 0;
    M2C_FIELD(self, s32 *, 0x400) = 0x1E;
    M2C_FIELD(self, u32 *, 0x404) = 0;
    M2C_FIELD(self, u8 *, 0x408) = 0;
    M2C_FIELD(self, u8 *, 0x409) = 0;
    M2C_FIELD(self, u8 *, 0x40A) = 0;
    M2C_FIELD(self, s32 *, 0x10) = 2;
    M2C_FIELD(self, s32 *, 0xAC) = -1;
    M2C_FIELD(self, s32 *, 0x14) = -1;
    M2C_FIELD(self, u32 *, 0x18) = 0;
    M2C_FIELD(self, u32 *, 0) = 0;
    M2C_FIELD(self, u32 *, 0x64) = 0;
    M2C_FIELD(self, u8 *, 0x86) = 0;
    M2C_FIELD(self, u32 *, 0x68) = 0;
    M2C_FIELD(self, u32 *, 0x6C) = 0;
    M2C_FIELD(self, u32 *, 0x70) = 0;
    M2C_FIELD(self, u32 *, 0x74) = 0;
    M2C_FIELD(self, u8 *, 0x87) = 0;
    M2C_FIELD(self, u8 *, 0x88) = 0;
    for (i = 0, offset = 0; i < 4; i++, offset += 0x30) {
        OSCreateAlarm((OSAlarm *)(self + offset + 0x410));
        OSCreateAlarm((OSAlarm *)(self + 0x4D0 + offset));
    }
    OSCreateAlarm((OSAlarm *)(self + 0x590));
    M2C_FIELD(self, u32 *, 0x5C0) = 0;
    M2C_FIELD(self, u32 *, 0x5C4) = 0;
    M2C_FIELD(self, u32 *, 0x5C8) = 0;
    M2C_FIELD(self, u32 *, 0x5CC) = 0;
    M2C_FIELD(self, u32 *, 0x5D0) = 0;
    M2C_FIELD(self, u32 *, 0x5D4) = 0;
    return homeButton;
}

extern "C" void *deleteHbController(void *, s32);
extern "C" s32 freeRingObjectIfDeleting(s32, s32);
/* Resources owned by the home-button controller (deleteHomeButtonController).  This ABI puts
   the first declared virtual at vtable +0x8 with four bytes per slot, so a
   one-method class reaches the resource's deleting destructor, which the game
   calls with -1 ("destroy the object and free its memory"). */
class HomeButtonResource { public: virtual void deleteThis(s32); };
/* Same, for the resource at HomeButton+0x264: its vtable pointer sits at +0x1F0
   inside the object instead of at +0x0. */
class HomeButtonResource1F0 : public Pad1F0_800C6A1C { public: virtual void deleteThis(s32); };
/* The sound control at HomeButton+0x1F8; its deleting destructor is the sixth
   declared virtual, vtable +0x1c. */
class HomeButtonSoundControl { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void deleteThis(s32); };
/*
 * Deleting destructor of the home-button overlay controller: the 0x758-byte
 * singleton in gHomeButton that initHomeButton builds.  Every resource it owns is
 * destroyed through its own deleting destructor and then handed back to the
 * home-button heap gHomeButtonAllocatorPtr:
 *
 *   +0x1F4, +0x1E0   single resources (+0x1E0 is the pane accessor)
 *   +0x1E4[4]        the four group accessors, only when the init block pointed
 *                    to by +0x4 has no layout flag (its +0x20 is 0)
 *   +0x268[]         the panes, *(s32 *)(self + 0xC) of them
 *   +0x3C0[0xF]      and two fixed-size arrays of resources,
 *   +0x298[0x4A]     the second the larger of the two
 *   +0x1FC           a plain buffer, freed without a destructor
 *   +0x1F8           the sound control updateTrigPane() plays through
 *   +0x254[4]        resources released by deleteHbController
 *   +0x264           a resource whose vtable pointer sits at +0x1F0; cleared after
 *   +0xA4, +0xA8     two more plain buffers
 *   +0x200           a sub-object embedded in this one, destroyed by freeRingObjectIfDeleting
 *
 * `flag` is the C++ deleting-destructor flag: with flag > 0 the controller
 * itself goes through operator delete (fn_80128668) at the end.
 */
/* Deleting destructor: destroy and free every resource owned by the home-button overlay controller, then free the controller itself when the deleting flag is set. */ extern "C" void *deleteHomeButtonController(void *controller, s32 flag) {
    u8 *self = (u8 *)controller;
    s32 index;
    u8 *resourceSlot;
    if (controller != 0) {
        ((HomeButtonResource *)*(void **)(self + 0x1F4))->deleteThis(-1);
        MEMFreeToAllocator(gHomeButtonAllocatorPtr, *(void **)(self + 0x1F4));
        ((HomeButtonResource *)*(void **)(self + 0x1E0))->deleteThis(-1);
        MEMFreeToAllocator(gHomeButtonAllocatorPtr, *(void **)(self + 0x1E0));
        if (*(s32 *)((u8 *)*(void **)(self + 4) + 0x20) == 0) {
            resourceSlot = self;
            for (index = 0; index < 4; resourceSlot += 4, index++) {
                ((HomeButtonResource *)*(void **)(resourceSlot + 0x1E4))->deleteThis(-1);
                MEMFreeToAllocator(gHomeButtonAllocatorPtr, *(void **)(resourceSlot + 0x1E4));
            }
        }
        resourceSlot = self;
        for (index = 0; index < *(s32 *)(self + 0xC); resourceSlot += 4, index++) {
            ((HomeButtonResource *)*(void **)(resourceSlot + 0x268))->deleteThis(-1);
            MEMFreeToAllocator(gHomeButtonAllocatorPtr, *(void **)(resourceSlot + 0x268));
        }
        resourceSlot = self;
        for (index = 0; index < 0xF; index++, resourceSlot += 4) {
            ((HomeButtonResource *)*(void **)(resourceSlot + 0x3C0))->deleteThis(-1);
            MEMFreeToAllocator(gHomeButtonAllocatorPtr, *(void **)(resourceSlot + 0x3C0));
        }
        resourceSlot = self;
        for (index = 0; index < 0x4A; index++, resourceSlot += 4) {
            ((HomeButtonResource *)*(void **)(resourceSlot + 0x298))->deleteThis(-1);
            MEMFreeToAllocator(gHomeButtonAllocatorPtr, *(void **)(resourceSlot + 0x298));
        }
        MEMFreeToAllocator(gHomeButtonAllocatorPtr, *(void **)(self + 0x1FC));
        ((HomeButtonSoundControl *)*(void **)(self + 0x1F8))->deleteThis(-1);
        MEMFreeToAllocator(gHomeButtonAllocatorPtr, *(void **)(self + 0x1F8));
        resourceSlot = self;
        for (index = 0; index < 4; index++, resourceSlot += 4) {
            deleteHbController(*(void **)(resourceSlot + 0x254), -1);
            MEMFreeToAllocator(gHomeButtonAllocatorPtr, *(void **)(resourceSlot + 0x254));
        }
        ((HomeButtonResource1F0 *)*(void **)(self + 0x264))->deleteThis(-1);
        MEMFreeToAllocator(gHomeButtonAllocatorPtr, *(void **)(self + 0x264));
        *(void **)(self + 0x264) = 0;
        MEMFreeToAllocator(gHomeButtonAllocatorPtr, *(void **)(self + 0xA4));
        MEMFreeToAllocator(gHomeButtonAllocatorPtr, *(void **)(self + 0xA8));
        freeRingObjectIfDeleting((s32)(self + 0x200), -1);
        if (flag > 0)
            ((void (*)(void *))fn_80128668)(controller);
    }
    return controller;
}

extern "C" void* __dt__Q36nw4hbm3lyt19ArcResourceAccessorFv(void* self, s32 deleteFlag) {
    if (self) {
        if ((u8*)self + 0x24 != 0) {
            __dt__Q46nw4hbm2ut6detail12LinkListImplFv((u8*)self + 0x24, 0);
        }
        deleteObjectIfDeleting7(self, 0);
        if (deleteFlag > 0) {
            ((void (*)(void*))fn_80128668)(self);
        }
    }
    return self;
}

extern "C" void parseHomeButtonConfig(unsigned char *);
extern "C" void parseQuotedFieldTable(void *);
extern "C" void *__ct__Q36nw4hbm3lyt19ArcResourceAccessorFv(void *);
extern "C" s32 arcResourceAccessorAttach(void *, void *, const char *);
extern "C" void *fn_800D6EEC(void *);
extern "C" { __declspec(section ".sdata") extern char lbl_805597B8[]; }
static inline bool isDerivedFrom_800C6CE8(const void *const *typeInfo, const void *target) {
    while (typeInfo != NULL) {
        if (typeInfo == target) {
            return true;
        }
        typeInfo = (const void *const *)(*typeInfo);
    }
    return false;
}
extern "C" char *gameStrcat(char *, const char *);
extern "C" void *initHomeButtonFrameController(void *);
extern "C" void *FindGroupByName__Q36nw4hbm3lyt14GroupContainerFPCc(void *, const char *);
extern "C" u16 animTransformGetFrameSize(void *);
extern "C" void initValueSpec(void *, s32, f32, f32, f32);
extern "C" void List_Init__Q26nw4hbm2utFPQ36nw4hbm2ut4ListUs(void *, u16);
extern "C" void *createRemoteSpk(void *, void *);
extern "C" void *homeButtonControllerConstructor(void *, s32, void *);
extern "C" void PSMTXIdentity(f32 (*)[4]);
extern "C" s32 lbl_802F4528[];
extern "C" u8 lbl_8031E700[];
extern "C" s32 gSentinelStateNode;
#pragma push
#pragma optimize_for_size on
void fn_800C6CE8(void *arg0) {
    struct ArcAccessor {
        virtual void v0();
        virtual void *getResource(u32, const char *, u32 *);
    };
    struct LayoutObj {
        virtual void v0();
        virtual void build(const void *, void *);
        virtual void *createAnimTransform(const void *, void *);
    };
    struct PaneObj {
        virtual void v0();
        virtual const void *const *getRuntimeTypeInfo();
        virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
        virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
        virtual void v10(); virtual void v11(); virtual void v12();
        virtual void *findPaneByName(const char *, s32);
        virtual void v14();
        virtual void bindAnimation(void *, s32);
    };
    struct TextBoxObj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24();
        virtual void setString(const u16 *, u16);
    };
    struct EventHandlerObj {
        virtual void v0();
        virtual void setManager(void *);
    };
    struct PaneManagerObj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10();
        virtual void setAllTriggerTarget(s32);
        virtual void v12();
        virtual void createLayoutScene(void *);
        virtual void *getPaneComponentByPane(void *);
        virtual void v15();
        virtual void setDrawInfo(void *);
    };
    struct PaneComponentObj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17();
        virtual void setTriggerTarget(s32);
    };
    struct Node {
        Node *next;
        u32 pad;
        void *object;
    };
    struct GroupObj {
        u8 pad[0x10];
        Node *head;
    };
    struct GroupAnmCtrl {
        u8 pad[0x20];
        GroupObj *mpGroup;
        void *mpAnimRes;
    };
    struct LayoutData {
        u8 pad[0x10];
        PaneObj *mpRootPane;
        void *mpGroupContainer;
    };
    struct HBInfo {
        void *layoutBuf;
        void *spkSeBuf;
        u8 pad08[0x14];
        s32 language;
        s32 backFlag;
        u8 pad24[4];
        f32 frameDelta;
        f32 adjustX;
    };
    struct Vec2 {
        f32 x;
        f32 y;
    };
    struct Mtx34 {
        f32 m[3][4];
    };
    struct DrawInfoFlags {
        u8 pad : 2;
        u8 locationAdjust : 1;
        u8 pad2 : 5;
    };
    struct HomeButtonObj {
        u8 pad00[4];
        HBInfo *mpHBInfo;
        s32 mButtonNum;
        s32 mAnmNum;
        u8 pad10[0x77];
        u8 mAdjustFlag;
        u8 pad88[3];
        u8 mFlag8B;
        u8 mFlag8C;
        u8 mFlag8D;
        u8 pad8E[0x16];
        const char *mpLayoutName;
        const char *mpAnmName;
        u8 padAC[4];
        const u16 *mpText[10][6];
        u8 pad1A0[0x40];
        LayoutData *mpLayout;
        LayoutData *mpCursorLayout[4];
        ArcAccessor *mpResAccessor;
        PaneManagerObj *mpPaneManager;
        void *mpEventHandler;
        u8 mDrawInfo[4];
        Mtx34 mViewMtx;
        u8 pad234[0x10];
        Vec2 mLocationAdjustScale;
        u8 pad24C[4];
        DrawInfoFlags mDrawInfoFlags;
        u8 pad251[3];
        void *mpController[4];
        void *mpRemoteSpk;
        GroupAnmCtrl *mpAnmController[12];
        GroupAnmCtrl *mpGroupAnmController[74];
        GroupAnmCtrl *mpPairGroupAnmController[15];
    };
    struct AnmPair {
        s32 group;
        s32 anm;
    };
    struct HBMData {
        char file[0x110];
        const char *cursorLyt[16];
        const char *paneName[48];
        const char *groupName[23];
        const char *anmName[81];
        const char *pairAnmName[68];
        const char *pairGroupName[132];
        const char *grpAnmName[110];
        const char *grpGroupName[103];
        const char *textPaneName[83];
        char msgB70[0x28];
        char msgB98[0x2C];
        char msgBC4[0x2C];
        char msgBF0[0x30];
        char msgC20[0x30];
        char msgC50[0x34];
        char msgC84[0x34];
        char msgCB8[0x34];
    };

    HomeButtonObj *self = (HomeButtonObj *)arg0;
    HBMData *data = (HBMData *)lbl_8031D840;
    char anmName[0x40];

    self->mFlag8B = 0;
    self->mFlag8C = 0;
    self->mFlag8D = 0;
    parseHomeButtonConfig((u8 *)self);
    parseQuotedFieldTable(self);

    {
        void *acc = MEMAllocFromAllocator(gHomeButtonAllocatorPtr, 0xb0);
        if (acc != NULL) {
            if (acc != NULL) {
                acc = __ct__Q36nw4hbm3lyt19ArcResourceAccessorFv(acc);
            }
            self->mpResAccessor = (ArcAccessor *)acc;
        }
    }
    if (*(void * volatile *)&self->mpResAccessor == NULL) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_8031D840, 0x24c, data->msgB70);
    }
    arcResourceAccessorAttach(self->mpResAccessor, self->mpHBInfo->layoutBuf, lbl_805597B8);

    if (self->mpHBInfo->backFlag == 0) {
        u8 *slot = (u8 *)self;
        const char **lytName = data->cursorLyt;
        for (s32 i = 0; i < 4; i++, lytName++, slot += 4) {
            void *lyt = MEMAllocFromAllocator(gHomeButtonAllocatorPtr, 0x24);
            if (lyt != NULL) {
                if (lyt != NULL) {
                    lyt = fn_800D6EEC(lyt);
                }
                *(LayoutData **)(slot + 0x1e4) = (LayoutData *)lyt;
            }
            if (*(LayoutData * volatile *)(slot + 0x1e4) == NULL) {
                Panic__Q26nw4hbm2dbFPCciPCce(data->file, 0x258, data->msgB98);
            }
            void *res = self->mpResAccessor->getResource(0, *lytName, NULL);
            ((LayoutObj *)(*(LayoutData **)(slot + 0x1e4)))->build(res, self->mpResAccessor);
        }
    }

    {
        void *mainLyt = MEMAllocFromAllocator(gHomeButtonAllocatorPtr, 0x24);
        if (mainLyt != NULL) {
            if (mainLyt != NULL) {
                mainLyt = fn_800D6EEC(mainLyt);
            }
            self->mpLayout = (LayoutData *)mainLyt;
        }
    }
    {
        void *res = self->mpResAccessor->getResource(0, self->mpLayoutName, NULL);
        ((LayoutObj *)self->mpLayout)->build(res, self->mpResAccessor);
    }

    {
        AnmPair *tbl = (AnmPair *)lbl_802F4528;
        u8 *slot = (u8 *)self;
        const char **anmTbl = data->anmName;
        const char **grpTbl = data->groupName;
        for (s32 i = 0; i < self->mAnmNum; tbl++, slot += 4, i++) {
            strcpy(anmName, self->mpAnmName);
            gameStrcat(anmName, anmTbl[tbl->anm]);
            void *anmRes = self->mpResAccessor->getResource(0, anmName, NULL);
            if (anmRes == NULL) {
                Panic__Q26nw4hbm2dbFPCciPCce(data->file, 0x276, data->msgBC4);
            }
            {
                void *ctrl = MEMAllocFromAllocator(gHomeButtonAllocatorPtr, 0x28);
                if (ctrl != NULL) {
                    if (ctrl != NULL) {
                        ctrl = initHomeButtonFrameController(ctrl);
                    }
                    *(GroupAnmCtrl **)(slot + 0x268) = (GroupAnmCtrl *)ctrl;
                }
            }
            if (*(GroupAnmCtrl * volatile *)(slot + 0x268) == NULL) {
                Panic__Q26nw4hbm2dbFPCciPCce(data->file, 0x27c, data->msgBF0);
            }
            (*(GroupAnmCtrl **)(slot + 0x268))->mpAnimRes =
                ((LayoutObj *)self->mpLayout)->createAnimTransform(anmRes, self->mpResAccessor);
            (*(GroupAnmCtrl **)(slot + 0x268))->mpGroup =
                (GroupObj *)FindGroupByName__Q36nw4hbm3lyt14GroupContainerFPCc(
                    self->mpLayout->mpGroupContainer,
                    grpTbl[tbl->group]);
            {
                GroupObj *group = (*(GroupAnmCtrl **)(slot + 0x268))->mpGroup;
                Node *node = group->head;
                Node *end = (Node *)&group->head;
                while (node != end) {
                    if (node == NULL) {
                        Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031E764, 0x23D, lbl_8031E740);
                    }
                    ((PaneObj *)node->object)->bindAnimation((*(GroupAnmCtrl **)(slot + 0x268))->mpAnimRes, 0);
                    node = node->next;
                }
            }
            initValueSpec(
                *(GroupAnmCtrl **)(slot + 0x268),
                0,
                (f32)animTransformGetFrameSize((*(GroupAnmCtrl **)(slot + 0x268))->mpAnimRes),
                0.0f,
                self->mpHBInfo->frameDelta);
        }
    }

    {
        AnmPair *tbl = (AnmPair *)lbl_802F4588;
        u8 *slot = (u8 *)self;
        const char **anmTbl = data->grpAnmName;
        const char **grpTbl = data->grpGroupName;
        for (s32 i = 0; i < 0x4a; i++, slot += 4, tbl++) {
            strcpy(anmName, self->mpAnmName);
            gameStrcat(anmName, anmTbl[tbl->anm]);
            void *anmRes = self->mpResAccessor->getResource(0, anmName, NULL);
            if (anmRes == NULL) {
                Panic__Q26nw4hbm2dbFPCciPCce(data->file, 0x296, data->msgBC4);
            }
            {
                void *ctrl = MEMAllocFromAllocator(gHomeButtonAllocatorPtr, 0x28);
                if (ctrl != NULL) {
                    if (ctrl != NULL) {
                        ctrl = initHomeButtonFrameController(ctrl);
                    }
                    *(GroupAnmCtrl **)(slot + 0x298) = (GroupAnmCtrl *)ctrl;
                }
            }
            if (*(GroupAnmCtrl * volatile *)(slot + 0x298) == NULL) {
                Panic__Q26nw4hbm2dbFPCciPCce(data->file, 0x29c, data->msgC20);
            }
            (*(GroupAnmCtrl **)(slot + 0x298))->mpAnimRes =
                ((LayoutObj *)self->mpLayout)->createAnimTransform(anmRes, self->mpResAccessor);
            (*(GroupAnmCtrl **)(slot + 0x298))->mpGroup =
                (GroupObj *)FindGroupByName__Q36nw4hbm3lyt14GroupContainerFPCc(
                    self->mpLayout->mpGroupContainer,
                    grpTbl[tbl->group]);
            {
                GroupObj *group = (*(GroupAnmCtrl **)(slot + 0x298))->mpGroup;
                Node *node = group->head;
                Node *end = (Node *)&group->head;
                while (node != end) {
                    if (node == NULL) {
                        Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031E764, 0x23D, lbl_8031E740);
                    }
                    ((PaneObj *)node->object)->bindAnimation((*(GroupAnmCtrl **)(slot + 0x298))->mpAnimRes, 0);
                    node = node->next;
                }
            }
            initValueSpec(
                *(GroupAnmCtrl **)(slot + 0x298),
                0,
                (f32)animTransformGetFrameSize((*(GroupAnmCtrl **)(slot + 0x298))->mpAnimRes),
                0.0f,
                self->mpHBInfo->frameDelta);
        }
    }

    {
        u8 *slot = (u8 *)self;
        const char **anmTbl = data->pairAnmName;
        const char **grpTbl = data->pairGroupName;
        for (s32 i = 0; i < 0xf; i++, slot += 4, grpTbl++, anmTbl++) {
            strcpy(anmName, self->mpAnmName);
            gameStrcat(anmName, *anmTbl);
            void *anmRes = self->mpResAccessor->getResource(0, anmName, NULL);
            if (anmRes == NULL) {
                Panic__Q26nw4hbm2dbFPCciPCce(data->file, 0x2b6, data->msgBC4);
            }
            {
                void *ctrl = MEMAllocFromAllocator(gHomeButtonAllocatorPtr, 0x28);
                if (ctrl != NULL) {
                    if (ctrl != NULL) {
                        ctrl = initHomeButtonFrameController(ctrl);
                    }
                    *(GroupAnmCtrl **)(slot + 0x3c0) = (GroupAnmCtrl *)ctrl;
                }
            }
            if (*(GroupAnmCtrl * volatile *)(slot + 0x3c0) == NULL) {
                Panic__Q26nw4hbm2dbFPCciPCce(data->file, 0x2bc, data->msgC50);
            }
            (*(GroupAnmCtrl **)(slot + 0x3c0))->mpAnimRes =
                ((LayoutObj *)self->mpLayout)->createAnimTransform(anmRes, self->mpResAccessor);
            (*(GroupAnmCtrl **)(slot + 0x3c0))->mpGroup =
                (GroupObj *)FindGroupByName__Q36nw4hbm3lyt14GroupContainerFPCc(
                    self->mpLayout->mpGroupContainer,
                    *grpTbl);
            {
                GroupObj *group = (*(GroupAnmCtrl **)(slot + 0x3c0))->mpGroup;
                Node *node = group->head;
                Node *end = (Node *)&group->head;
                while (node != end) {
                    if (node == NULL) {
                        Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031E764, 0x23D, lbl_8031E740);
                    }
                    ((PaneObj *)node->object)->bindAnimation((*(GroupAnmCtrl **)(slot + 0x3c0))->mpAnimRes, 0);
                    node = node->next;
                }
            }
            initValueSpec(
                *(GroupAnmCtrl **)(slot + 0x3c0),
                0,
                (f32)animTransformGetFrameSize((*(GroupAnmCtrl **)(slot + 0x3c0))->mpAnimRes),
                0.0f,
                self->mpHBInfo->frameDelta);
        }
    }

    {
        void *eh = MEMAllocFromAllocator(gHomeButtonAllocatorPtr, 0xc);
        if (eh != NULL) {
            if (eh != NULL) {
                *(void **)eh = lbl_8031E700;
                *(void **)((u8 *)eh + 8) = self;
            }
            self->mpEventHandler = eh;
        }
    }
    if (*(void * volatile *)&self->mpEventHandler == NULL) {
        Panic__Q26nw4hbm2dbFPCciPCce(data->file, 0x2d3, data->msgC84);
    }

    {
        void *pm = MEMAllocFromAllocator(gHomeButtonAllocatorPtr, 0x2c);
        if (pm != NULL) {
            if (pm != NULL) {
                void *ev = self->mpEventHandler;
                void *alloc = gHomeButtonAllocatorPtr;
                *(const void **)pm = lbl_8031E83C;
                *(void **)((u8 *)pm + 4) = ev;
                *(void **)((u8 *)pm + 0x14) = alloc;
                if (ev != NULL) {
                    ((EventHandlerObj *)ev)->setManager(pm);
                }
                List_Init__Q26nw4hbm2utFPQ36nw4hbm2ut4ListUs((u8 *)pm + 8, 8);
                *(const void **)pm = lbl_8031E7E8;
                *(s32 *)((u8 *)pm + 0x24) = 0;
                List_Init__Q26nw4hbm2utFPQ36nw4hbm2ut4ListUs((u8 *)pm + 0x18, 8);
            }
            self->mpPaneManager = (PaneManagerObj *)pm;
        }
    }
    if (*(void * volatile *)&self->mpPaneManager == NULL) {
        Panic__Q26nw4hbm2dbFPCciPCce(data->file, 0x2da, data->msgCB8);
    }

    self->mpPaneManager->createLayoutScene(self->mpLayout);
    self->mpPaneManager->setAllTriggerTarget(0);

    {
        const char **paneName = data->paneName;
        for (s32 i = 0; i < self->mButtonNum; paneName++, i++) {
            void *pane = self->mpLayout->mpRootPane->findPaneByName(*paneName, 1);
            void *comp = self->mpPaneManager->getPaneComponentByPane(pane);
            ((PaneComponentObj *)comp)->setTriggerTarget(1);
        }
    }

    {
        void *spk = MEMAllocFromAllocator(gHomeButtonAllocatorPtr, 0x1f8);
        if (spk != NULL) {
            if (spk != NULL) {
                spk = createRemoteSpk(spk, self->mpHBInfo->spkSeBuf);
            }
            self->mpRemoteSpk = spk;
        }
    }

    {
        u8 *slot = (u8 *)self;
        for (s32 i = 0; i < 4; i++, slot += 4) {
            void *ctrl = MEMAllocFromAllocator(gHomeButtonAllocatorPtr, 0x48);
            if (ctrl != NULL) {
                if (ctrl != NULL) {
                    ctrl = homeButtonControllerConstructor(ctrl, i, self->mpRemoteSpk);
                }
                *(void **)(slot + 0x254) = ctrl;
            }
        }
    }

    self->mpPaneManager->setDrawInfo(self->mDrawInfo);
    {
        Vec2 scale;
        Mtx34 mtx;
        scale.x = 1.0f / self->mpHBInfo->adjustX;
        scale.y = 1.0f;
        self->mLocationAdjustScale = scale;
        self->mDrawInfoFlags.locationAdjust = self->mAdjustFlag;
        PSMTXIdentity(mtx.m);
        {
            struct U32x2 { u32 a, b; };
            U32x2 *dst = (U32x2 *)&self->mViewMtx;
            U32x2 *src = (U32x2 *)&mtx;
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst[3] = src[3];
            dst[4] = src[4];
            dst[5] = src[5];
        }
    }

    {
        const char **textPane = data->textPaneName;
        for (s32 i = 0; i < 3; i++, textPane++) {
            PaneObj *pane = (PaneObj *)self->mpLayout->mpRootPane->findPaneByName(*textPane, 1);
            void *textBox = isDerivedFrom_800C6CE8(pane->getRuntimeTypeInfo(), &gSentinelStateNode) ? pane : NULL;
            ((TextBoxObj *)textBox)->setString(self->mpText[self->mpHBInfo->language][i], 0);
        }
    }
}
#pragma pop
/* CodeWarrior deleting-destructor helper copy: frees the object through fn_80128668 when deleteFlag > 0, then returns the object pointer. */ extern "C" s32 deleteObjectIfDeleting2(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Store value into the 32-bit word at offset +0x04 of obj. */
/* Store a 32-bit value into the word field at offset +4 of the object. */ extern "C" void setWordField4(void *object, s32 word) {
    (*(u32 *)((u8 *)object + 4)) = word;
}

extern void homeButtonEventHandlerEmptySlot38(void);


#pragma push
#pragma optimize_for_size on
/*
 * Advances this group animation controller when it is active and propagates the
 * current animation state to each linked component. While active, the controller
 * updates its animation and copies its current time/frame value (+0xC) into the
 * animation target at +0x24. Each component in the list at +0x20 then has its
 * apply callback invoked with the animation target and the active flag.
 */
void homebutton::GroupAnmController::do_calc() {
    class ComponentDispatch {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void apply(void *, s32, s32);
    };
    struct Node { Node *next; u32 pad; void *object; };
    struct List { u8 pad[0x10]; Node *head; };
    s32 isActive;
    if (*(s32 *)((u8 *)this + 0x14) == 1) {
        calc();
        isActive = 1;
        *(f32 *)((u8 *)*(void **)((u8 *)this + 0x24) + 0x10) = *(f32 *)((u8 *)this + 0xC);
    } else {
        isActive = 0;
    }
    List *componentList = *(List **)((u8 *)this + 0x20);
    struct { Node *node; } cursor;
    cursor.node = componentList->head;
    Node *&node = cursor.node;
    struct { Node *end; } sentinel;
    sentinel.end = (Node *)((u8 *)componentList + 0x10);
    Node *&end = sentinel.end;
    while (node != end) {
        if (node == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031E764, 0x23D, lbl_8031E740);
        }
        ((ComponentDispatch *)node->object)->apply(*(void **)((u8 *)this + 0x24), isActive, 0);
        node = node->next;
    }
}
#pragma pop

#pragma dont_inline refreshPaneCurrentValue
extern "C" void refreshPaneCurrentValue(void *spec);


void homebutton::FrameController::calc() {
    /* Advance the frame controller by m_speed according to m_dir while active (m_state==1), clamping/wrapping m_value and updating state/flag at bounds. */
    if (m_state != 1) return;
    switch (m_dir) {
    case 0: {
        f32 limit = m_min - lbl_80560E20;
        f32 next = m_value + m_speed;
        m_value = next;
        if (next >= limit) {
            m_value = limit;
            m_state = 0;
        }
        return;
    }
    case 1: {
        f32 next = m_value - m_speed;
        m_value = next;
        if (next <= m_max) {
            m_value = m_max;
            m_state = 0;
        }
        return;
    }
    case 2: {
        f32 next = m_value + m_speed;
        m_value = next;
        if (next >= m_min) {
            m_value = next - (m_min - m_max);
        }
        return;
    }
    case 3: {
        if (m_flag == 0) {
            f32 limit = m_min - lbl_80560E20;
            f32 next = m_value + m_speed;
            m_value = next;
            if (next >= limit) {
                m_value = limit;
                m_flag = 1;
            }
            return;
        }
        f32 next = m_value - m_speed;
        m_value = next;
        if (next <= m_max) {
            m_value = m_max;
            m_flag = 0;
        }
        return;
    }
    default:
        return;
    }
}

extern "C" void drawColoredLine(s32 lineWidth, u8 *color, f32 x0, f32 y0, f32 x1, f32 y1, f32 z);


extern "C" void *List_GetNext__Q26nw4hbm2utFPCQ36nw4hbm2ut4ListPCv(const void *, const void *);
extern "C" void List_Remove__Q26nw4hbm2utFPQ36nw4hbm2ut4ListPv(void *, void *);

void homebutton::gui::Manager::init() {
    /* Initialize every managed GUI component in the list. */
    class ComponentDispatch {
    public:
        virtual void d0();
        virtual void init();
    };
    u8 *manager = (u8 *)this;
    u8 *componentList = manager + 8;
    s32 index = 0;
    goto check;
loop:
    {
        void *entry = List_GetNth__Q26nw4hbm2utFPCQ36nw4hbm2ut4ListUs(manager + 8, (u16)index);
        ComponentDispatch *component = *(ComponentDispatch **)((u8 *)entry + 4);
        component->init();
        index++;
    }
check:
    if (componentList == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_805597D0, 0xCF, lbl_8031E938);
    }
    if ((u32)index < *(u16 *)(manager + 0x10)) {
        goto loop;
    }
}

/* Register a GUI component with this manager and append its list node (allocated via manager allocator or fallback). */
void homebutton::gui::Manager::addComponent(homebutton::gui::Component *component) {
    void *first = component->first();
    component->second(this);
    MEMAllocator *allocator = *(MEMAllocator **)((u8 *)this + 0x14);
    if (allocator != 0) {
        void *entry = MEMAllocFromAllocator(allocator, 0x10);
        if (entry != 0) {
            *(void **)entry = first;
            *((void **)entry + 1) = component;
        }
        List_Append__Q26nw4hbm2utFPQ36nw4hbm2ut4ListPv((u8 *)this + 8, entry);
    } else {
        void *entry = defaultOperatorNew(0x10);
        if (entry != 0) {
            *(void **)entry = first;
            *((void **)entry + 1) = component;
        }
        List_Append__Q26nw4hbm2utFPQ36nw4hbm2ut4ListPv((u8 *)this + 8, entry);
    }
}

/* Run an updated pointer/touch past every managed GUI component.  Each
 * component is asked to handle it; any that does makes the update report 1,
 * and the last one that also passes its check() then has the values of the two
 * property masks handed to the manager (this very object, through the notify
 * interface its components call back on). */
s32 homebutton::gui::Manager::update(int pointIndex, f32 x, f32 y, unsigned long mask4, unsigned long param5, unsigned long mask6, void *userData) {
    u32 values4[3]; /* filled by prepare(mask4)/prepare(mask6) */
    u32 values6[3];
    u8 *manager = (u8 *)this;
    s32 handled = 0;
    ComponentUpdateDispatch *last = 0;
    u32 index = 0;
    goto check;
loop:
    {
        /* The component list node holds its component at +4 (addComponent). */
        void *entry = List_GetNth__Q26nw4hbm2utFPCQ36nw4hbm2ut4ListUs(manager + 8, (u16)index);
        if ((*(ComponentUpdateDispatch **)((u8 *)entry + 4))->update(pointIndex, x, y, mask4, param5, mask6, userData)) {
            if ((*(ComponentUpdateDispatch **)((u8 *)entry + 4))->check()) last = *(ComponentUpdateDispatch **)((u8 *)entry + 4);
            handled = 1;
        }
        index++;
    }
check:
    /* nw4hbm/ut/list.h line 0xcf: "Pointer must not be NULL (list)" */
    if (manager + 8 == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_805597D0, 0xCF, lbl_8031E938);
    if (index < *(u16 *)(manager + 0x10)) goto loop;
    if (last != 0) {
        if (mask4 != 0) {
            last->prepare(mask4, values4);
            ((ComponentUpdateManager *)this)->notify(last->id(), 0, userData);
        }
        if (mask6 != 0) {
            last->prepare(mask6, values6);
            ((ComponentUpdateManager *)this)->notify(last->id(), 5, userData);
        }
    }
    return handled;
}

#pragma push
#pragma processor 750

#pragma pop

#pragma push
#pragma small_data on

homebutton::gui::PaneManager::~PaneManager() {
    /* Destroy PaneManager: drain and free pane nodes/resources, then run base Manager list cleanup; uses MEM allocator when present, otherwise object delete/free paths. */
    class Dispatch {
    public:
        virtual void method0();
        virtual void method1();
        virtual void method2();
        virtual void method3();
        virtual void method4();
        virtual void freeEntry(s32);
    };

    u8 *self = (u8 *)this;
    void *node;

    *(const char **)self = lbl_8031E7E8;
    node = List_GetNext__Q26nw4hbm2utFPCQ36nw4hbm2ut4ListPCv(self + 0x18, 0);
    while (node != 0) {
        List_Remove__Q26nw4hbm2utFPQ36nw4hbm2ut4ListPv(self + 0x18, node);
        if (*(MEMAllocator **)(self + 0x14) != 0) {
            MEMFreeToAllocator(*(MEMAllocator **)(self + 0x14),
                               *(void **)((u8 *)node + 4));
            MEMFreeToAllocator(*(MEMAllocator **)(self + 0x14), node);
        } else {
            void *resource = *(void **)((u8 *)node + 4);
            if (resource != 0)
                ((Dispatch *)resource)->freeEntry(1);
            ((void (*)(void *))fn_80128668)(node);
        }
        node = List_GetNext__Q26nw4hbm2utFPCQ36nw4hbm2ut4ListPCv(self + 0x18, 0);
    }

    if (this != 0) {
        *(const char **)self = lbl_8031E83C;
        node = List_GetNext__Q26nw4hbm2utFPCQ36nw4hbm2ut4ListPCv(self + 8, 0);
        while (node != 0) {
            List_Remove__Q26nw4hbm2utFPQ36nw4hbm2ut4ListPv(self + 8, node);
            if (*(MEMAllocator **)(self + 0x14) != 0)
                MEMFreeToAllocator(*(MEMAllocator **)(self + 0x14), node);
            else
                ((void (*)(void *))fn_80128668)(node);
            node = List_GetNext__Q26nw4hbm2utFPCQ36nw4hbm2ut4ListPCv(self + 8, 0);
        }
    }
}

#pragma pop

extern "C" u32 sHomeButtonGuiObjectIndex;
#pragma scheduling on

extern "C" u8 lbl_8031E878[];
extern "C" u8 lbl_8031E780[];
extern "C" const char sAssertFileLinkList[];
extern "C" const char sAssertPNotNull[];
extern "C" const char lbl_8031E92C[];
extern "C" const char lbl_8031E908[];
extern "C" u32 lbl_8055DE00;
extern "C" u32 lytSharedObjectSentinel;
extern "C" void *defaultOperatorNew(s32);
extern "C" void List_Append__Q26nw4hbm2utFPQ36nw4hbm2ut4ListPv(void *, void *);
#pragma opt_propagation off

#pragma opt_propagation reset

#pragma push
#pragma small_data on

#pragma push
#pragma small_data on
void homebutton::gui::PaneManager::setAllBoundingBoxComponentTriggerTarget(bool triggerTarget) {
    /* For each pane in the manager's list, find the component whose class chain
     * contains the bounding-box component type and set its trigger-target flag. */
    void *listItem;
    void *component;
    const void *typeId;
    u32 index;
    u8 *self = (u8 *)this;
    struct ParentDispatch { virtual void v0(); virtual void *parent(); };
    struct TriggerDispatch {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void setTarget(bool);
    };
    index = 0;
    goto loop_check;
loop_body:
    {
        listItem = List_GetNth__Q26nw4hbm2utFPCQ36nw4hbm2ut4ListUs(self + 0x18, (u16)index);
        component = *(void **)listItem;
        typeId = &gRootParentListHead;
        void *classNode = ((ParentDispatch *)component)->parent();
        u32 found;
        goto node_check;
node_compare:
        if (classNode != typeId) goto node_parent;
        found = 1;
        goto type_done;
node_parent:
        classNode = *(void **)classNode;
node_check:
        if (classNode != 0) goto node_compare;
        found = 0;
type_done:
        component = found ? component : 0;
        if (component != 0) {
            ((TriggerDispatch *)*(void **)((u8 *)listItem + 4))->setTarget(triggerTarget);
        }
    }
    ++index;
loop_check:
    if ((void *)(self + 8) == 0) Panic__Q26nw4hbm2dbFPCciPCce(lbl_805597D0, 0xCF, lbl_8031E938);
    if (index < *(u16 *)(self + 0x10)) goto loop_body;
}
#pragma pop

#pragma pop
extern "C" void PSMTXConcatArray(const f32*, const f32*, f32*, u32);
extern "C" void PSMTXMultVec(const f32*, const f32*, f32*);
extern "C" void fn_800DB76C(f32*, void*, f32*);
extern "C" f32 lbl_80560E28;

#pragma cplusplus on

#pragma cplusplus reset

/* nw4r::lyt::Pane, as far as the visibility walk below cares: the link to the
 * pane it sits inside, and the flag byte that says whether it is shown. */
#define LYT_PANE_PARENT(p)      (*(void **)((u8 *)(p) + 0x0C))
#define LYT_PANE_FLAGS(p)       (((u8 *)(p))[0xCF])
#define LYT_PANE_SHOWN          1U                          /* LYT_PANE_FLAGS bit 0 */

/* The two Pane accessors the compiler inlines into that walk. */
#define LytPaneIsShown          isPaneShown                 /* LYT_PANE_FLAGS(p) & LYT_PANE_SHOWN */
#define LytPaneParent           lytPaneParent                 /* LYT_PANE_PARENT(p) */

/* homebutton::gui::PaneComponent: the object drawn/queried through its vtable,
 * and the nw4r::lyt::Pane it stands for. */
#define PANE_COMP_DRAWEE(c)     (*(void **)((u8 *)(c) + 0x28))
#define PANE_COMP_PANE(c)       (*(void **)((u8 *)(c) + 0x2C))

extern "C" s32 isPaneShown(void *pane);
extern "C" s32 lytPaneParent(void *pane);
extern "C" s32 is_visible__Q210homebutton3guiFPQ34nw4r3lyt4Pane(void *pane);


extern "C" s32 isPaneShown(void *pane);


extern "C" s32 lytPaneParent(void *pane);


extern "C" s32 is_visible__Q210homebutton3guiFPQ34nw4r3lyt4Pane(void *pane);
extern "C" s32 is_visible__Q210homebutton3guiFPQ34nw4lyt4Pane(void *);

extern "C" void wpadExtensionCallback__Q210homebutton10ControllerFll(s32, s32);
extern "C" s32 WPADSetSamplingCallback_800603D0(void *);
void homebutton::Controller::wpadConnectCallback(long chan, long status) {
    /* Handle a WPAD remote connecting (status 0) or disconnecting (-1): install or restore the extension sampling callback, update the connected and tone flags, then forward the event to the user callback. */
    void (*callback)(s32, s32);
    switch (status) {
    case 0:
        if (((homebutton::Controller *)((void * volatile *)lbl_80407780)[chan])->pad40 == 0) {
            ((homebutton::Controller *)((void * volatile *)lbl_80407780)[chan])->m_prevExtensionCb =
                (void *)((s32 (*)(s32, void *))WPADSetSamplingCallback_800603D0)(chan, (void *)wpadExtensionCallback__Q210homebutton10ControllerFll);
            ((homebutton::Controller *)((void * volatile *)lbl_80407780)[chan])->pad40 = 1;
        }
        fn_80060CC0((void *)chan, 0, 0);
        break;
    case -1:
        ((s32 (*)(s32, void *))WPADSetSamplingCallback_800603D0)(chan,
            ((homebutton::Controller *)((void * volatile *)lbl_80407780)[chan])->m_prevExtensionCb);
        ((homebutton::Controller *)((void * volatile *)lbl_80407780)[chan])->m_prevExtensionCb = 0;
        ((homebutton::Controller *)((void * volatile *)lbl_80407780)[chan])->pad40 = 0;
        ((homebutton::Controller *)((void * volatile *)lbl_80407780)[chan])->m_soundActive = 0;
        ((homebutton::Controller *)((void * volatile *)lbl_80407780)[chan])->m_stopTiming = 0;
        break;
    }
    callback = (void (*)(s32, s32))((homebutton::Controller *)((void * volatile *)lbl_80407780)[chan])->m_prevConnectCb;
    if (callback) callback(chan, status);
}

extern "C" u8 lbl_804076C0[];
extern "C" void soundOnCallback__Q210homebutton10ControllerFP7OSAlarmP9OSContext(OSAlarm *, OSContext *);
extern "C" void wpadExtensionCallback__Q210homebutton10ControllerFll(s32 chan, s32 status);


extern "C" void soundOnCallback__Q210homebutton10ControllerFP7OSAlarmP9OSContext(OSAlarm *alarm, OSContext *);


extern "C" void *deleteHbController(void *object, s32 freeMode);


extern "C" s32 WPADProbe(s32, void *);
extern "C" void homeButtonSetupRemote(void *controller);


/* Hand WPAD back the two callbacks this controller had installed: each saved
 * callback goes back into its WPAD slot and the saved pointer is cleared, so
 * the home-button layer stops seeing the remote (setCallback saved them when
 * it replaced them with wpadConnectCallback / wpadExtensionCallback). */
void homebutton::Controller::clearCallback() {
    WPADSetSamplingCallback(m_channel, m_prevConnectCb);
    m_prevConnectCb = 0;
    ((s32 (*)(s32, void *))WPADSetSamplingCallback_800603D0)(m_channel, m_prevExtensionCb);
    m_prevExtensionCb = 0;
}

extern "C" void clearControllerFlags(void *controller);


extern "C" void clearRemoteSpeakerFloatFields(void* controller);


extern "C" void Connect__Q210homebutton9RemoteSpkFl(void *, s32);
extern "C" s32 getArcFileAddress(long, long, long, long, long, long);
#pragma opt_tail_call on

extern "C" void homeButtonControllerNoopReset(void);


extern "C" void setSpeakerSlotVolume(void* control, f32 value);


extern "C" void Play__Q210homebutton9RemoteSpkFliSc(void *, long, int, signed char);
extern "C" OSTime OSGetTime(void);
extern "C" s32 WPADiIsSpeakerEnabled(void *);
extern "C" void playRemoteSpeakerSound(void *spk, void *unused, s32 soundId);


extern "C" s32 remoteSpkIsSoundPlaying(void *, s32, s32);
#pragma dont_inline
int homebutton::Controller::isPlayingSoundId(int soundId) const {
    /* Return nonzero if the controller's sound player is playing soundId on
     * this remote's sound slot (m_channel at 0x00, player at 0x24). */
    if (isChannelSoundActive(m_soundPlayer, m_channel) == 0) {
        return 0;
    }
    return remoteSpkIsSoundPlaying(m_soundPlayer, m_channel, soundId);
}
extern "C" void clearRemoteSpkToneFlags(void *arg0);


extern "C" u8 WPADGetDeviceHandle(s32);
extern "C" void updateSound__Q210homebutton10ControllerFv(void *arg0);


extern "C" void isRemoteSpkChannelEnabledForController(void *controller);


extern "C" s32 WPADControlMotor(s32, s32);
extern "C" void HomeButton_startRumble(void *controller);


#pragma dont_inline on
extern "C" void HomeButton_stopRumble(void *controller);

#pragma dont_inline reset

extern "C" void markWpadInfoReceived(s32 channel, s32 result);


/* Per-controller active flags, one byte for each of the four controller slots. */
#define gControllerActive wpadChannelInfoReceived

extern "C" void clearControllerActive(s32 *indexPtr);


#pragma unroll off
extern "C" void fn_800D16C4();

#pragma unroll reset

#pragma pop

extern "C" void Start__Q210homebutton9RemoteSpkFv(void *remoteSpk);


/* ---------------------------------------------------------------------
 * nw4hbm's remote-speaker manager (HBMRemoteSpk.cpp), called pRmtSpk by its
 * own assertion: one object of four slots of 0x68 bytes, each with an OSAlarm
 * of its own at 0x00, the bytes waiting to go out at 0x30, how far that run
 * has got at 0x50/0x54, and the two flags below.  The slots are plain byte
 * pointers through this file, so their fields are named with macros.
 *
 * A slot talks to the Wii Remote's speaker through WPAD's speaker control,
 * fn_80060CC0 = WPADControlSpeaker(chan, command, callback), and the
 * callbacks below are answered with the status that command ended with.
 * WPAD.h cannot be included in this unit - its OSCache.h clashes with this
 * file's own DCInvalidateRange declaration - so the two enums it needs are
 * spelled out here (WPADSpeakerCommand and WPADResult).
 * ------------------------------------------------------------------- */
#define pRmtSpk                  lbl_8055DDB0 /* the RemoteSpk object */
#define RMTSPK_SLOT_SIZE         0x68
#define RMTSPK_SLOT_STREAMING(s) (*(u8 *)((u8 *)(s) + 0x5C)) /* 0x5C its run is being streamed out */
#define RMTSPK_SLOT_PLAYING(s)   (*(u8 *)((u8 *)(s) + 0x62)) /* 0x62 its play command is outstanding */

#define WPAD_SPEAKER_ON              1
#define WPAD_SPEAKER_PLAY            4
#define WPAD_ERR_NO_CONTROLLER      -1 /* nothing to talk to; give up */
#define WPAD_ERR_COMMUNICATION_ERROR -2 /* == WPAD_ERR_BUSY: the command could not go out */

extern void* OSGetAlarmUserData(void);

extern "C" void remoteSpkSpeakerCommandCallback(s32 slot, s32 status);


extern "C" void RemoteSpk_handleAction(s32 speakerIndex, s32 action);


extern "C" void Connect__Q210homebutton9RemoteSpkFl(void *remoteSpk, s32 chan);


extern "C" s32 isChannelSoundActive(void *soundPlayer, s32 channel);


extern "C" s32 remoteSpkIsSoundPlaying(void *soundPlayer, s32 channel, s32 soundId);


extern "C" s32 isRemoteSpkChannelEnabled(void *remoteSpk, s32 channel);


extern void *debugConsoleHead;
extern "C" void __VprintfThunk(const char *, va_list);
extern "C" void Console_VFPrintf__Q26nw4hbm2dbFQ36nw4hbm2db17ConsoleOutputTypePQ46nw4hbm2db6detail11ConsoleHeadPCcP16__va_list_struct(void *, void *, const char *, void *);
extern "C" void dbPrintf(const char *fmt, ...);


struct Fn800D1F7CStringTable { const char header[0x28]; const char summary[0x20]; const char node[1]; };
extern "C" const char sDbgStringTable[];
extern "C" { DECL_SECTION(".sdata") extern const char lbl_805597D8[]; }
extern "C" { DECL_SECTION(".sdata") extern const char lbl_805597DC[]; }
extern "C" void dbPrintf(const char *, ...);
extern "C" s32 fn_800D3824(void);
extern "C" s32 fn_800D40B4(s32, s32, s32, void *, void *);
extern "C" s32 MapFile_Exists__Q26nw4hbm2dbFv(void);
extern "C" s32 MapFile_QuerySymbol__Q26nw4hbm2dbFUlPUcUl(u32, u8 *, u32);
#pragma push
#pragma opt_strength_reduction off

#pragma pop
extern "C" void viSetPreRetraceCallback(s32);
extern "C" void AIRegisterDMACallback_800591F0(void *);
extern "C" s32 fn_800D3634(s32);
extern "C" void Console_Printf__Q26nw4hbm2dbFPQ46nw4hbm2db6detail11ConsoleHeadPCce(void *, const char *, ...);
extern "C" void Console_DrawDirect__Q26nw4hbm2dbFPQ46nw4hbm2db6detail11ConsoleHead(void *);
extern "C" void PPCHalt(void);
extern "C" void fn_800D2098(const char *file, s32 line, const char *msg, va_list vlist);


#pragma opt_tail_call on
extern s32 lbl_8055DDD4;
extern void* lbl_8055DDD4_ptr;
extern void* debugConsoleHead;
extern "C" s32 fn_800D3F94(void*, s32, s32, s32);
extern u32 gDebugFramebufferInfo[];
extern s32 gDebugFontInited;
#pragma opt_tail_call on
void DCStoreRange(const void *, u32);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *, ...) __attribute__((noreturn));
extern "C" void OSLockMutex(void*);
extern "C" void OSUnlockMutex(void*);
extern "C" const char sConsoleSourceFile[];
extern "C" const char sConsoleNotNullMsg[];
extern "C" const char lbl_8031EA40[];
extern "C" const char sPointerMustNotBeNullConsole[];
extern "C" void fillDebugRect(s32, s32, s32, s32);
extern "C" void Console_DrawDirectLines(void*, s32);
extern "C" { DECL_SECTION(".sdata") extern const char sLineFormat[]; }
extern "C" void CharWriter_Printf(s32, const char *, ...);
extern "C" void db_DirectPrint(void *arg0, void *arg1, s32 arg2, const char *fmt, ...);
extern void* debugConsoleHead;
extern "C" void fn_800D2098(const char *, s32, const char *, va_list);
extern "C" void __VprintfThunk(const char*, va_list);
extern "C" void Console_VFPrintf__Q26nw4hbm2dbFQ36nw4hbm2db17ConsoleOutputTypePQ46nw4hbm2db6detail11ConsoleHeadPCcP16__va_list_struct(void*, void*, const char*, void*);
extern "C" s32 ARCGetFileLength(void*);
extern "C" void RemoteSpk_handleAction(s32, s32);
extern "C" s32 ARCCloseFile(void*);
extern "C" u32 fn_80060CC0(void*, u32, u32);
extern "C" void remoteSpkSpeakerCommandCallback(s32, s32);

struct PanicStruct {
    const char *msg;
    const char *file;
    s32 line;
    s32 r7;
    s32 r8;
    s32 r9;
    s32 r10;
    s32 field_68;
    void *field_6C;
    void *field_70;
};

/* Return whether the debug console's font system is initialized and has a framebuffer. */
extern "C" s32 fn_800D2E14(void) {
    s32 ready = 0;
    if (gDebugFontInited != 0) {
        if (gDebugFramebufferInfo[0] != 0) {
            ready = 1;
        }
    }
    return ready;
}

extern void fillDebugRect(s32 x, s32 y, s32 width, s32 height);


extern "C" void fn_800D2FC8(void) {
    /* Flush the debug console framebuffer (base/size in gDebugFramebufferInfo) from the data cache before display. */
    DCStoreRange((void *)gDebugFramebufferInfo[0], gDebugFramebufferInfo[1]);
}

extern "C" const char lbl_8031EBA0[];
extern "C" const char lbl_8031EBB4[];
extern "C" void drawDebugTextLines(s32, s32, const char *, s32, s32);
extern "C" void db_DirectPrint(void *arg0, void *arg1, s32 arg2, const char *fmt, ...) {
    /* Format a debug/direct-print message into a stack buffer and, when the debug print
       system is enabled, forward it to the text drawing routine. Panics if formatting is
       attempted while the required frame buffer/state is unavailable. */
    va_list fmtArgs;
    char formatted[0x100];
    u32 enabled = gDebugFramebufferInfo[0];

    if (enabled == 0) {
        goto done;
    }

    va_start(fmtArgs, fmt);
    if (enabled != 0) {
        goto format;
    }
    Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031EBA0, 0x287, lbl_8031EBB4);

format:
    if (vsnprintf(formatted, sizeof(formatted), fmt, fmtArgs) <= 0) {
        goto done;
    }

    drawDebugTextLines((s32)arg0, (s32)arg1, formatted, (s32)arg2, 0);

done:
    va_end(fmtArgs);
}

extern "C" const char lbl_8031EBF4[];
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *, ...);
extern "C" void fillDebugRect(s32, s32, s32, s32);
extern "C" const char *drawDebugTextLine(s32, s32, const char *, s32);
extern "C" char *strchr(const char *, int);
/* Draw multi-line debug/text on screen, optionally drawing a background box per line and handling wrapping. */
/* Draw a multi-line debug string at x,y, wrapping long lines and optionally boxing each line. */ extern "C" void drawDebugTextLines(s32 x, s32 y, const char *str, s32 wrapLongLines, s32 drawBackground) {
    s32 startX = x;
    u16 screenWidth = *(u16 *)((u8 *)gDebugFramebufferInfo + 8);
    s32 charScale = screenWidth < 400 ? 1 : 2;
    s32 maxColumns = screenWidth / charScale;

    while ((s8)*str != 0) {
        if (drawBackground != 0) {
            const char *scan = str;
            s32 lineLen = 0;
            if (str == NULL) {
                Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031EBA0, 0x132, lbl_8031EBF4);
            }
            for (;;) {
                s8 ch = *scan++;
                if (ch == 0 || ch == '\n') {
                    break;
                }
                if (ch == '\t') {
                    lineLen = (lineLen + 4) & ~3;
                } else {
                    lineLen++;
                }
            }
            fillDebugRect(x - 6, y - 3, (lineLen + 2) * 6, 13);
        }

        const char *next = drawDebugTextLine(x, y, str, (maxColumns - x) / 6);
        s8 ch = *next;
        str = next;
        y += 10;
        if (ch == '\n') {
            x = startX;
            str++;
        } else if (ch != 0) {
            str++;
            if (wrapLongLines == 0) {
                const char *newline = strchr(str, '\n');
                if (newline == NULL) {
                    break;
                }
                x = startX;
                str = newline + 1;
            } else {
                x = 0;
            }
        }
    }
}

extern "C" u8 lbl_802F47D8[];
extern "C" void fn_800D337C(s32,s32,s32);
extern "C" const char *drawDebugTextLine(s32 arg0, s32 arg1, const char *arg2, s32 arg3) {
    s32 count = 0;
    s32 ch;
    u32 base = (u32)lbl_8031EBA0;
    if (!arg2) Panic__Q26nw4hbm2dbFPCciPCce((const char *)(base + 0), 0x2E9, (const char *)(base + 0x54));
    if (arg3 <= 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)(base + 0), 0x2EA, (const char *)(base + 0x7C));
    base = (u32)lbl_802F47D8;
    goto cond;
top:
    if (ch == 10 || ch == 0) return arg2;
    {
        s32 cls = ((const u8 *)base)[(u8)ch & 0x7F];
        if (cls == 0xFD) {
            s32 tmp = 4 - (count & 3);
            count += tmp;
            arg0 += tmp * 6;
        } else {
            if (cls != 0xFF) fn_800D337C(arg0, arg1, cls);
            arg0 += 6;
            count += 1;
        }
    }
    if (count < arg3) goto inc;
    if (arg2[1] == 10) arg2++;
    return arg2;
inc:
    arg2++;
cond:
    ch = *(const s8 *)arg2;
    if (ch != 0) goto top;
    return arg2;
}

extern "C" u16 lbl_80407BE8[];
extern "C" u32 lbl_8031EC40[];
extern "C" u8  lbl_802F4858[];
extern "C" u8  lbl_802F4958[];
#pragma push
#pragma scheduling reset
extern "C" void fn_800D337C(s32 arg0, s32 arg1, s32 arg2)
{
  u16 *dest;
  u32 *pal;
  s32 scaleX;
  s32 scaleY;
  u16 width;
  u16 height;
  s32 idx;
  s32 rem;
  s32 off;
  s32 i;
  s32 n;
  s32 v;
  v = arg2;
  if (arg2 >= 100)
  {
    v -= 100;
  }
  idx = v / 5;
  rem = v - (idx * 5);
  off = rem * 6;
  pal = (u32 *) (lbl_802F4958 + (((idx << 3) - idx) << 2));
  if (arg2 < 100)
  {
    pal = (u32 *) (lbl_802F4858 + (((idx << 3) - idx) << 2));
  }
  width = *((u16 *) (((u8 *) gDebugFramebufferInfo) + 8));
  height = *((u16 *) (((u8 *) gDebugFramebufferInfo) + 0xA));
  scaleX = (width < 400) ? (1) : (2);
  scaleY = (height < 300) ? (1) : (2);
  dest = (u16 *) ((gDebugFramebufferInfo[0] + (((scaleY * arg1) * ((u16) (*((u16 *) (((u8 *) gDebugFramebufferInfo) + 0xC))))) * 2)) + ((arg0 * scaleX) * 2));
  if (arg1 >= 0)
  {
    if (arg0 < 0)
    {
      return;
    }
    if (((s32) width) > (scaleX * (arg0 + 6)))
    {
      if (((s32) height) <= (scaleY * (arg1 + 7)))
      {
        return;
      }
      n = scaleX * 6;
      for (i = 0; i < 7; i++)
      {
        u32 pat = (*(pal++)) << off;
        s32 j;
        if (scaleX == 1)
        {
          pat = (pat >> 1) & 0x7E000000;
        }
        else
        {
          s32 cnt;
          pat = (((lbl_8031EC40[(pat >> 26) & 0xC] << 4) | lbl_8031EC40[(pat >> 24) & 0xC]) | (lbl_8031EC40[(pat >> 28) & 0xC] << 8)) << 19;
        }
                  if (n > 0)
          {
            s32 cnt;
            cnt = (s32) (((u32) (n + 1)) >> 1);
          for (j = 0; j < cnt; j++)
          {
            u32 m27 = pat & 0x40000000;
            u16 p0;
            u16 p1;
            u16 a;
            u16 b;
            u16 c;
            u16 d;
            a = (m27) ? (((u16 *) lbl_80407BE8)[4]) : (0x40);
            b = (pat & 0x80000000) ? (((u16 *) lbl_80407BE8)[5]) : (0x20);
            u32 m26 = pat & 0x20000000;
            c = (m26) ? (((u16 *) lbl_80407BE8)[5]) : (0x20);
            d = (m27) ? (((u16 *) lbl_80407BE8)[2]) : (0);
            p0 = (u16) (d | (a + (c + b)));
            dest[0] = p0;
            if (scaleY > 1)
            {
              dest[*((u16 *) (((u8 *) gDebugFramebufferInfo) + 0xC))] = p0;
            }
            a = (m26) ? (((u16 *) lbl_80407BE8)[7]) : (0x40);
            b = (m27) ? (((u16 *) lbl_80407BE8)[8]) : (0x20);
            c = (pat & 0x10000000) ? (((u16 *) lbl_80407BE8)[8]) : (0x20);
            d = (m26) ? (((u16 *) lbl_80407BE8)[2]) : (0);
            p1 = (u16) (d | (a + (c + b)));
            dest[1] = p1;
            if (scaleY > 1)
            {
              dest[(*((u16 *) (((u8 *) gDebugFramebufferInfo) + 0xC))) + 1] = p1;
            }
            pat <<= 2;
            dest += 2;
          }

        }
        dest += ((*((u16 *) (((u8 *) gDebugFramebufferInfo) + 0xC))) * scaleY) - n;
      }

    }
  }
}
#pragma pop
static const u16 fn_800D3634_defaultDims[2] = {0x280, 0x1E0};
static const u16 fn_800D3634_defaultW = 0x280;
static const u16 fn_800D3634_defaultH = 0x1E0;
extern "C" s32 fn_800D3634(s32 arg0) {
    u8 *mode = (u8 *)arg0;
    u32 irq;
    u8 *fb;
    u32 frame;
#define DST16(o) (*(u16 *)((u8 *)gDebugFramebufferInfo + (o)))
#define COL8(o) (*(u8 *)((u8 *)lbl_80407BE8 + (o)))
#define COL16(o) (*(u16 *)((u8 *)lbl_80407BE8 + (o)))
    if (gDebugFontInited == 0) {
        gDebugFramebufferInfo[0] = 0;
        DST16(8) = 0x280;
        DST16(10) = 0x1E0;
        DST16(12) = 0x280;
        gDebugFramebufferInfo[1] = DST16(12) * DST16(10) * 2;
        COL8(0) = 0xFF;
        COL8(1) = 0xFF;
        COL8(2) = 0xFF;
        COL8(3) = 0xFF;
        COL16(4) = 0xEB00;
        COL16(6) = 0x7F;
        COL16(8) = 0x3F;
        COL16(10) = 0x1F;
        COL16(12) = 0x7F;
        COL16(14) = 0x3F;
        COL16(16) = 0x1F;
        gDebugFontInited = 1;
    }
    fb = (u8 *)getCurrentFrameBuffer();
    if (fb == 0) {
        if (mode == 0) {
            switch (VIGetTvFormat()) {
            case 0: mode = sRenderModeNtscInterlaced; break;
            case 1: mode = lbl_8030398C; break;
            case 5: mode = lbl_803039C8; break;
            case 2: mode = lbl_80303950; break;
            }
        }
        fb = (u8 *)(((u32)OSGetArenaHi() - ((((*(u16 *)(mode + 4) + 0xF) & 0xFFF0) * *(u16 *)(mode + 8)) * 2)) & ~0x1F);
        VIConfigure(mode);
        VISetNextFrameBuffer(fb);
    }
    VISetBlack(0);
    VIFlush();
    irq = (u32)OSEnableInterrupts();
    frame = getVIRetraceCount();
    while (frame == getVIRetraceCount()) {
    }
    OSRestoreInterrupts(irq);
    if (mode != 0) {
        u16 w;
        u16 h;
        w = *(u16 *)(mode + 4);
        h = *(u16 *)(mode + 8);
        gDebugFramebufferInfo[0] = (u32)fb;
        DST16(8) = w;
        DST16(10) = h;
        DST16(12) = (w + 0xF) & 0xFFF0;
        gDebugFramebufferInfo[1] = DST16(12) * DST16(10) * 2;
    } else {
        gDebugFramebufferInfo[0] = (u32)fb;
    }
    return (s32)fb;
#undef DST16
#undef COL8
#undef COL16
}

extern "C" s32 fn_800D3824(void) {
    /* Return 1 if the linked-list registry head lbl_8055DDD4 is set, else 0:
       normalize the nonzero test to a 0/1 boolean via the sign bit of -head | head. */
    s32 listHead = lbl_8055DDD4;
    u32 signBits = (u32)(-listHead) | (u32)listHead;
    return (s32)(signBits >> 31);
}
/* Byte reader for a file whose image is already in RAM: returns the byte at the
   address the caller walks.  fn_800D3F94 stores this in the reader callback
   lbl_8055DDD8 when the file handle carries a memory pointer (instead of
   fn_800D3840, which reads one through a cached DVD read of the open file);
   the path helpers fn_800D3944, fn_800D3A30, fn_800D3B40 and fn_800D3C44 then
   fetch every character of the file through that global. */
extern "C" u8 fn_800D3838(u8 *addr) {
    return *addr;
}

extern "C" s32 OSEnableInterrupts(void);
extern "C" s32 DVDReadAsyncPrio(void *, void *, s32, s32, s32, s32);
extern "C" u8 fn_800D3840(s32 arg0) {
    s32 var_r29;
    s32 temp_r28;
    s32 temp_r31;
    s32 var_r31;
    
    s32 temp_r4;
    u32 temp_r5;

    temp_r5 = (u32)arg0 & 0x7FFFFFFF;
    var_r29 = temp_r5 - lbl_805597E8;
    if (temp_r5 >= lbl_8055DDD0)
        return 0;
    if (lbl_805597E8 < 0 || var_r29 < 0 || var_r29 >= 0x200) {
        temp_r4 = temp_r5 & 0xFFFFFFE0;
        lbl_805597E8 = temp_r4;
        var_r29 = temp_r5 - temp_r4;
        var_r31 = 0x200;
        temp_r5 = *(volatile u32 *)&lbl_8055DDD0;
        if (temp_r5 <= (u32)(temp_r4 + 0x200))
            var_r31 = (temp_r5 - temp_r4 + 0x1F) & 0xFFFFFFE0;
        temp_r28 = OSEnableInterrupts();
        temp_r31 = DVDReadAsyncPrio((void *)lbl_80407E00, (void *)lbl_80407C00, var_r31,
                                    lbl_805597E8, 0, 2);
        do {
        } while (DVDGetCommandBlockStatus((DVDCommandBlock *)lbl_80407E00) != 0);
        OSRestoreInterrupts(temp_r28);
        if (temp_r31 <= 0)
            return 0;
    }
    return lbl_80407C00[var_r29];
}

extern "C" u8 (*lbl_8055DDD8)(const char *);
extern "C" const char lbl_8031EC50[];
extern "C" const char lbl_8031ED84[];
// Fix note: use post-decrement for the delimiter count and signed newline comparison to match the original loop.
extern "C" char *fn_800D3944(char *str, s32 count, u32 delim) {
    s32 inDelim = 0;
    char *p = str;

    /* Find and return a pointer to the Nth non-delimiter token in the string,
       using the configured character reader; returns 0 at end-of-string/newline. */
    if (lbl_8055DDD8 == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031EC50, 0x1B0, lbl_8031ED84);
    }
    if (p == 0) {
        return 0;
    }
    for (;;) {
        u8 c = lbl_8055DDD8(p);
        if (c == 0 || (s32)c == 10) {
            return 0;
        }
        if (inDelim != 0) {
            if (c == delim) {
                inDelim = 0;
            }
        } else if (c != delim) {
            if (count-- == 0) {
                return p;
            }
            inDelim = 1;
        }
        p++;
    }
}

extern "C" u32 fn_800D3A30(const char *arg0) {
    const char *base = lbl_8031EC50;
    u32 value = 0;
    const char *p = arg0;
    u8 c;
    u32 digit;

    if (p == 0) Panic__Q26nw4hbm2dbFPCciPCce(&base[0], 0x1E6, base + 0x164);
    if (lbl_8055DDD8 == 0) Panic__Q26nw4hbm2dbFPCciPCce(&base[0], 0x1E7, base + 0x134);
    for (;;) {
        c = lbl_8055DDD8(p);
        if (c >= '0' && c <= '9') digit = c - '0';
        else if (c >= 'a' && c <= 'z') digit = c - 'W';
        else if (c >= 'A' && c <= 'Z') digit = c - '7';
        else return value;
        if (value >= 0x10000000) return 0;
        p++;
        value = digit + (value << 4);
    }
}

extern "C" u32 fn_800D3B40(const char *str, char *buffer, s32 count, u32 delim) {
    s32 copied = 0;
    const char *base = lbl_8031EC50;
    if (str == 0) Panic__Q26nw4hbm2dbFPCciPCce(&base[0], 0x220, base + 0x18C);
    if (buffer == 0) Panic__Q26nw4hbm2dbFPCciPCce(&base[0], 0x221, base + 0x164);
    if (lbl_8055DDD8 == 0) Panic__Q26nw4hbm2dbFPCciPCce(&base[0], 0x222, base + 0x134);
    count--;
    for (;;) {
        const char *p = str;
        u8 c = lbl_8055DDD8(p);
        str++;
        if ((u32)c == delim || c == 0 || (s32)c == 10) {
            *buffer = 0;
            return copied;
        }
        copied++;
        *buffer = c;
        buffer++;
        if ((u32)copied >= (u32)count) {
            *buffer = 0;
            return copied;
        }
    }
}

extern "C" s32 fn_800D3C44(register char *var_r24, void *arg1, register u32 var_r25, register char *var_r26, register s32 var_r27) {
    register const char *base = lbl_8031EC50;
    void *var_r30 = 0;
    s32 var_r29;
    s32 var_r23;
    u32 var_r28;
    u32 temp_r0;
    char *temp_r23;
    char *temp_r3_4;
    char *temp_r3_5;
    s32 c;

    if (var_r26 == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031EC50, 0x25A, base + 0x1B4);
    }
    if (var_r27 == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031EC50, 0x25B, base + 0x1E0);
    }
    if (arg1 != 0) {
        var_r30 = *(void **)((u8 *)arg1 + 0x10);
        var_r29 = *(s32 *)((u8 *)arg1 + 0xC);
    }

loop_6:
    var_r28 = 0;
    if (lbl_8055DDD8 == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031EC50, 0x18D, base + 0x134);
    }

loop_8:
    var_r23 = 1;
    if (lbl_8055DDD8 == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031EC50, 0x169, base + 0x134);
    }
    if (var_r24 == 0) {
        var_r24 = 0;
    } else {
        goto in1;
        for (;;) {
            if ((s32)c == 0xA && (var_r23 -= 1) <= 0) {
                var_r24++;
                break;
            }
in1:
            var_r24++;
            c = lbl_8055DDD8(var_r24);
            if (c == 0) {
                var_r24 = 0;
                break;
            }
        }
    }
    if (var_r24 == 0) {
        var_r24 = 0;
    } else if ((s32)lbl_8055DDD8(var_r24) != 0x2E) {
        goto loop_8;
    }

    var_r23 = 3;
    if (lbl_8055DDD8 == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031EC50, 0x169, base + 0x134);
    }
    if (var_r24 == 0) {
        var_r24 = 0;
    } else {
        goto in2;
        for (;;) {
            if ((s32)c == 0xA && (var_r23 -= 1) <= 0) {
                var_r24++;
                break;
            }
in2:
            var_r24++;
            c = lbl_8055DDD8(var_r24);
            if (c == 0) {
                var_r24 = 0;
                break;
            }
        }
    }

    if ((var_r30 == 0) ||
        ((var_r28 = *(u32 *)var_r30, var_r25 >= var_r28) &&
         (var_r25 < var_r28 + *(u32 *)((u8 *)var_r30 + 4)))) {
loop_36:
        var_r23 = 1;
        if (lbl_8055DDD8 == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031EC50, 0x169, base + 0x134);
        }
        if (var_r24 == 0) {
            var_r24 = 0;
        } else {
            goto in3;
            for (;;) {
                if ((s32)c == 0xA && (var_r23 -= 1) <= 0) {
                    var_r24++;
                    break;
                }
in3:
                var_r24++;
                c = lbl_8055DDD8(var_r24);
                if (c == 0) {
                    var_r24 = 0;
                    break;
                }
            }
        }
        if (var_r24 == 0) {
            return 0;
        }

        temp_r23 = fn_800D3944(var_r24, 1, 0x20);
        if (temp_r23 != 0) {
            var_r23 = ((u32 (*)(void))fn_800D3A30)();
            temp_r3_4 = fn_800D3944(var_r24, 2, 0x20);
            if (temp_r3_4 != 0) {
                temp_r0 = ((u32 (*)(void))fn_800D3A30)();
                if (temp_r0 != 0) {
                    temp_r0 += var_r28;
                    if (var_r25 >= temp_r0) {
                        temp_r0 += (u32)var_r23;
                        if (temp_r0 <= var_r25) {
                            goto loop_36;
                        }
                        temp_r3_5 = fn_800D3944(var_r24, 5, 0x20);
                        if (temp_r3_5 == 0) {
                            *var_r26 = 0;
                            return 1;
                        }
                        if ((s32)lbl_8055DDD8(temp_r3_5) != 0x2E) {
                            fn_800D3B40(temp_r3_5, var_r26, var_r27, 0x20);
                            return 1;
                        }
                        goto loop_36;
                    }
                }
                goto loop_36;
            }
        }
        goto block_58;
    }

block_58:
    if (var_r30 != 0) {
        var_r29 -= 1;
        if (var_r29 == 0) {
            return 0;
        }
        var_r30 = (void *)((u8 *)var_r30 + 8);
        goto loop_6;
    }
    goto loop_6;
}

extern "C" BOOL DVDFastOpen(s32 entrynum, void *info);
extern "C" BOOL DVDClose(void *info);
extern "C" s32 fn_800D3F94(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    register const char *base = lbl_8031EC50;
    const char *argp = base + 0;
    s32 result;
    if (arg0 == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(argp, 0x2D3, base + 0x6C);
    }
    if (arg2 == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(base, 0x2D4, base + 0x1B4);
    }
    if (*(s32 *)arg0 != 0) {
        lbl_8055DDD8 = (u8 (*)(const char *))fn_800D3838;
        return fn_800D3C44(*(char **)arg0, *(void **)((u8 *)arg0 + 4), (u32)arg1, (char *)arg2, arg3);
    }
    if (*(s32 *)((u8 *)arg0 + 8) >= 0 && DVDFastOpen(*(s32 *)((u8 *)arg0 + 8), lbl_80407E00) != 0) {
        lbl_8055DDD8 = (u8 (*)(const char *))fn_800D3840;
        lbl_8055DDD0 = *(u32 *)(lbl_80407E00 + 0x34);
        result = fn_800D3C44((char *)0x80000000, *(void **)((u8 *)arg0 + 4), (u32)arg1, (char *)arg2, arg3);
        DVDClose(lbl_80407E00);
        return result;
    }
    *(u8 *)arg2 = 0;
    return 0;
}
extern "C" s32 fn_800D40B4(s32 arg0, s32 arg1, s32 arg2, void *unused3, void *unused4) {
    void *node = (void *)lbl_8055DDD4;
    s32 savedArg2 = arg2;
    s32 savedArg1 = arg1;
    s32 savedArg0 = arg0;

    /* Search the linked list headed by lbl_8055DDD4 for an entry accepted by fn_800D3F94; return 1 if found. */
    while (node != NULL) {
        if (fn_800D3F94(node, savedArg0, savedArg1, savedArg2) != 0) return 1;
        node = *(void **)((u8 *)node + 0xC);
    }
    return 0;
}
extern "C" f32 frameEpsilonLow;
extern "C" f32 frameEpsilonHigh;
extern "C" u16 findFrameValue(const void *arg0, u32 arg1, f32 farg0);


extern "C" f32 frameEpsilonLow, frameEpsilonHigh, lbl_80560E50, lbl_80560E54, lbl_80560E58, lbl_80560E5C;
extern "C" f32 evaluateHermiteCurve(const void *keys, u32 keyCount, f32 time);


extern "C" s32 materialNameEquals(const void *, const void *);
extern "C" void AddAnimationLink__Q36nw4hbm3lyt8MaterialFPQ36nw4hbm3lyt13AnimationLink(void *, void *);
extern "C" void *sHbmTextAllocator;
extern "C" f32 lbl_80560E60;
extern "C" char lbl_8031F168[];

void nw4hbm::lyt::AnimTransformBasic::SetResource(const nw4hbm::lyt::res::AnimationBlock *resource, nw4hbm::lyt::ResourceAccessor *accessor)
{
    u8 *self = (u8 *)this;
    const u8 *block = (const u8 *)resource;
    const char *file = lbl_8031EE58;
    u8 *resourceNames;
    u32 *resourceOffsets;
    s32 outputOffset;
    s32 i;
    s32 allocationSize;
    u8 *records;
    void **textureResources;

    if (*(void **)(self + 0x14) != 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(&file[0], 0x1A6, file + 0x14);
    }
    if (*(void **)(self + 0x18) != 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(&file[0], 0x1A7, file + 0x40);
    }

    *(const void **)(self + 0xC) = resource;
    *(void **)(self + 0x14) = 0;
    if (*(u16 *)(block + 0xC) != 0) {
        allocationSize = (u32)*(u16 *)(block + 0xC) << 2;
        textureResources = (void **)MEMAllocFromAllocator((MEMAllocator *)sHbmTextAllocator, allocationSize);
        *(void ***)(self + 0x14) = textureResources;
        if (textureResources != 0) {
            i = 0;
            outputOffset = 0;
            resourceNames = (u8 *)*(const u8 **)(self + 0xC) + 0x14;
            resourceOffsets = (u32 *)resourceNames;
            goto texture_condition;
        texture_body:
            {
                u32 offset = *resourceOffsets;
                void *texture = accessor->GetResource(0x74696D67, (const char *)(resourceNames + offset), 0);
                (resourceOffsets++, i++);
                *(void **)((u8 *)*(void **)(self + 0x14) + outputOffset) = texture;
                outputOffset += 4;
            }
        texture_condition:
            if (i < *(u16 *)((u8 *)*(const u8 **)(self + 0xC) + 0xC)) goto texture_body;
        }
    }

    allocationSize = (u32)*(u16 *)(block + 0xE) << 4;
    records = (u8 *)MEMAllocFromAllocator((MEMAllocator *)sHbmTextAllocator, allocationSize);
    *(u8 **)(self + 0x18) = records;
    if (records != 0) {
        *(u16 *)(self + 0x1C) = *(u16 *)(block + 0xE);
        memset(records, 0, (u32)*(u16 *)(block + 0xE) << 4);
        i = 0;
        goto record_condition;
    record_body:
        {
            u8 *record = *(u8 **)(self + 0x18);
            record += (u16)i << 4;
            if (record != 0) {
                *(u32 *)(record + 0) = 0;
                *(u32 *)(record + 4) = 0;
                record[0xE] = 0;
                *(u32 *)(record + 8) = 0;
                *(u16 *)(record + 0xC) = 0;
            }
            i++;
        }
    record_condition:
        if ((u16)i < *(u16 *)(block + 0xE)) goto record_body;
    }
}

#pragma opt_strength_reduction off
void nw4hbm::lyt::AnimTransformBasic::Bind(nw4hbm::lyt::Material *material) {
    u8 *entries;
    u8 *contentOffsets;
    u16 index;
    entries = (u8 *)*(void **)((u8 *)this + 0xC);
    contentOffsets = entries + *(s32 *)(entries + 0x10);
    index = 0;
    while (index < *(u16 *)((u8 *)*(void **)((u8 *)this + 0xC) + 0xE)) {
        u8 *content = (u8 *)*(void **)((u8 *)this + 0xC) + *(s32 *)(contentOffsets + index * 4);
        if (content[0x15] == 1) {
            if (((s32 (*)(void *, void *))materialNameEquals)((u8 *)material + 4, content) != 0) {
                u8 *link = (u8 *)*(void **)((u8 *)this + 0x18) + index * 0x10;
                *(void **)(link + 8) = (u8 *)this;
                *(u16 *)(link + 0xC) = index;
                link = (u8 *)*(void **)((u8 *)this + 0x18) + index * 0x10;
                AddAnimationLink__Q36nw4hbm3lyt8MaterialFPQ36nw4hbm3lyt13AnimationLink(
                    material, link);
            }
        }
        index++;
    }
}
#pragma opt_strength_reduction reset
/* QUARANTINED (unit would not compile): this draft body uses undeclared nw4hbm
 * types (mpRes, res::AnimationContent, detail::ConvertOffsToPtr,
 * Pane::FindPaneByName/FindMaterialByName, mAnimLinkAry); the compiler stopped at
 * 22389 "undefined identifier 'detail'". Add the missing declarations before
 * re-enabling. */
#if 0

#endif

extern "C" void AddAnimationLink__Q36nw4hbm3lyt4PaneFPQ36nw4hbm3lyt13AnimationLink(void *, void *);




extern "C" void SetTextureNoWrap__Q36nw4hbm3lyt8MaterialFUcP10TPLPalette(void *, u8, void *);
extern "C" s32 fn_800D9330(void *);
extern "C" s32 GetIndTexSRTAry__Q36nw4hbm3lyt8MaterialFv(void *);
extern "C" void SetColorElement__Q36nw4hbm3lyt8MaterialFUls(void *, s32, s16);
extern "C" const char lbl_8031F274[], lbl_8031F23C[], lbl_8031F2B8[], lbl_8031F280[];
#pragma opt_propagation off
void nw4hbm::lyt::AnimTransformBasic::Animate(unsigned long arg1, nw4hbm::lyt::Pane *arg2) {
    struct PaneAnimationDispatch {
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
        virtual void f8(); virtual void f9(); virtual void setVertexColor(u8, u8);
    };
    const char *file = lbl_8031EE58;
    f32 half = lbl_80560E64;
    s32 blockIndex;
    u8 *offsetEntry;
    u8 *record;
    u8 *block;
    s32 itemIndex;
    u8 *entries = (u8 *)*(void **)((u8 *)this + 0xC);
    u8 *animation = entries + *(s32 *)(entries + 0x10);
    block = entries + *(s32 *)(animation + arg1 * 4);
    offsetEntry = block + 0x18;
    blockIndex = 0;
    while (blockIndex < block[0x14]) {
        u8 *record = block + *(s32 *)offsetEntry;
        s32 type = *(s32 *)record;
        u8 *itemOffsets = record + 8;
        switch (type) {
        case 0x524C5041: {
            f32 frame = *(f32 *)((u8 *)this + 0x10);
            s32 itemIndex = 0;
            while (itemIndex < record[4]) {
                u8 *item = record + *(s32 *)itemOffsets;
                if (item[1] >= 0xA) Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0xC5, file + 0x6C);
                if (item[2] != 2) Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0xC6, file + 0xB0);
                f32 value = evaluateHermiteCurve(item + *(s32 *)(item + 8), *(u16 *)(item + 4), frame);
                u32 index = item[1];
                if (index >= 0xA) Panic__Q26nw4hbm2dbFPCciPCce(lbl_805597F0, 0xFA, sAnimTargetPaneMaxAssertMsg);
                *(f32 *)((u8 *)arg2 + index * 4 + 0x2C) = value;
                itemOffsets += 4;
                itemIndex++;
            }
            break;
        }
        case 0x524C5649: {
            f32 frame = *(f32 *)((u8 *)this + 0x10);
            s32 itemIndex = 0;
            while (itemIndex < record[4]) {
                u8 *item = record + *(s32 *)itemOffsets;
                if (item[1] >= 0xA) Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0xD9, file + 0x6C);
                if (item[2] != 1) Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0xDA, file + 0xF4);
                u16 found = findFrameValue(item + *(s32 *)(item + 8), *(u16 *)(item + 4), frame);
                itemOffsets += 4;
                itemIndex++;
                struct PaneFlags { u8 pad : 7; u8 visible : 1; };
                ((PaneFlags *)((u8 *)arg2 + 0xCF))->visible = (found != 0);
            }
            break;
        }
        case 0x524C5643: {
            s32 itemIndex = 0;
            f32 frame = *(f32 *)((u8 *)this + 0x10);
            if ((s32)record[4] <= 0) break;
            while (itemIndex < record[4]) {
                u8 *item = record + *(s32 *)itemOffsets;
                if (item[1] >= 0x11) Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0xED, file + 0x138);
                if (item[2] != 2) Panic__Q26nw4hbm2dbFPCciPCce(file + 0, 0xEE, file + 0xB0);
                u8 value = __OSf32tou8(evaluateHermiteCurve(item + *(s32 *)(item + 8), *(u16 *)(item + 4), frame) + half);
                ((PaneAnimationDispatch *)arg2)->setVertexColor(item[1], value);
                itemOffsets += 4;
                itemIndex++;
            }
            break;
        }
        }
        offsetEntry += 4;
        blockIndex++;
    }
}
#pragma opt_propagation reset
extern "C" const char lbl_8031F1FC[];
extern "C" const char lbl_8031F1D8[];
extern "C" const char lbl_8031F1CC[];
extern "C" const char lbl_8031F1A8[];

#pragma push
#pragma opt_common_subs off

#pragma pop
extern "C" s32 getArcFileAddress(long arcHandle, long dirPath, long subDirFourCC, long fileName, long outSize, long unused);


extern "C" void installResourceAccessorVtable(void *arg0);
#pragma push
#pragma small_data off
extern u8 lbl_8031F43C[]; /* nw4hbm::lyt::ArcResourceAccessor vtable */
#define sArcResourceAccessorVtable lbl_8031F43C
#pragma push
#pragma small_data off
#pragma pop
extern "C" void* __ct__Q36nw4hbm3lyt19ArcResourceAccessorFv(void *accessor);

extern "C" const char sArcResourceAccessorFile[];
#pragma push
#pragma opt_common_subs off
extern "C" s32 arcResourceAccessorAttach(void *arg0, void *arg1, const char *arg2);

#pragma pop

#pragma push
#pragma opt_common_subs off

#pragma pop

#pragma pop

/* nw4hbm::lyt::Bounding vtable: destructor, CalculateMtx, Draw, DrawSelf, Animate, ... */
#define BoundingVtable lbl_8031F540

extern u32 gRootParentListHead;

extern "C" void setByteField24(void *obj, s8 value) {
    /* Set the byte field at offset 0x24 of obj (setPaneManagerDrawInfo writes the same slot as a word). */
    ((u8 *)obj)[0x24] = (u8)value;
}

/* homebutton::gui::PaneManager::setDrawInfo (vtable slot +0x48): store the
 * nw4hbm::lyt::DrawInfo the pane manager draws its layout with (offset 0x24). */
extern "C" void setPaneManagerDrawInfo(void *paneManager, void *drawInfo) {
    ((u32 *)paneManager)[0x24 / 4] = (u32)drawInfo;
}

#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
/**
 * Parse the HomeButton's comma-separated config string ("layout,anime,flag,flag,...")
 * taken from the parameter block at homeButton+4 (string pointer at +0xC):
 * duplicate the layout name into 0xA4 and the anime name into 0xA8 (allocated from
 * gHomeButtonAllocator, panicking on failure with the HBMBase assertions), then turn
 * each ','-separated '1'/'0' flag into an s32 at 0x94 + count*4. The flag count goes
 * to +8 and three times it to +0xC.
 */
extern "C" void parseHomeButtonConfig(u8 *homeButton)
{
    char *start = *(char **)(*(u8 **)(homeButton + 4) + 0xC);
    s32 layoutLen = 0;
    s32 animeLen;
    s32 j;
    s32 flagCount;
    void *name;

    while (start[layoutLen] != 0) {
        if (start[layoutLen] == ',') break;
        layoutLen++;
    }
    name = MEMAllocFromAllocator(gHomeButtonAllocatorPtr, layoutLen + 1);
    *(void **)(homeButton + 0xA4) = name;
    if (name == 0) Panic__Q26nw4hbm2dbFPCciPCce(s_hbmbase_file, 0x318, s_hbmbase_layout_msg);
    strncpy(*(char **)(homeButton + 0xA4), start, layoutLen);
    (*(char **)(homeButton + 0xA4))[layoutLen] = 0;
    start = start + (layoutLen + 1);

    animeLen = 0;
    while (start[animeLen] != 0) {
        if (start[animeLen] == ',') break;
        animeLen++;
    }
    name = MEMAllocFromAllocator(gHomeButtonAllocatorPtr, animeLen + 1);
    *(void **)(homeButton + 0xA8) = name;
    if (name == 0) Panic__Q26nw4hbm2dbFPCciPCce(s_hbmbase_file, 0x322, s_hbmbase_anime_msg);
    strncpy(*(char **)(homeButton + 0xA8), start, animeLen);
    (*(char **)(homeButton + 0xA8))[animeLen] = 0;
    start += animeLen;

    j = 0;
    flagCount = 0;
    for (; start[j] != 0; j++) {
        if (start[j] == ',') {
            if (start[j + 1] == '1') {
                *(s32 *)(homeButton + flagCount * 4 + 0x94) = 1;
            } else {
                *(s32 *)(homeButton + flagCount * 4 + 0x94) = 0;
            }
            flagCount++;
        }
    }
    *(s32 *)(homeButton + 8) = flagCount;
    *(s32 *)(homeButton + 0xC) = flagCount * 3;
}
#pragma pop
extern "C" void parseQuotedFieldTable(void *obj) {
    /* Parse a quoted UTF-16 string in place and store pointers to each quoted field
     * into a 7-column by 6-row table embedded in the context object. */
    struct Context {
        u8 pad0[4];
        void *inner;
        u8 pad8[0xB0 - 8];
        u16 *table[7][6];
    };
    Context *ctx = (Context *)obj;
    s32 row = 0;
    s32 i = 0;
    s32 col = 0;
    s32 in_quote = 0;
    u16 *str = *(u16 **)((u8 *)ctx->inner + 8);

    while (str[i] != 0) {
        if (str[i] == 0x22) {
            str[i] = 0;
            if (in_quote == 0) {
                u16 *elem = &str[i + 1];
                ctx->table[col][row] = elem;
                col++;
                in_quote = 1;
                if (col == 7) {
                    col = 0;
                    row++;
                }
            } else {
                in_quote = 0;
            }
        }
        i++;
    }
}

#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline on
extern "C" void fn_800C7998(void *arg0) {
    class HomeButtonDispatch {
    public:
        virtual void d0(); virtual void setup(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8();
        virtual void apply(s32, s32, s32, s32, s32, f32, f32);
    };
    class LayoutDispatch {
    public:
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
        virtual void d12();
        virtual void *findPane(u32, s32);
    };
    f32 rect[4];
    f32 temp_f31;
    u8 *data = lbl_8031D840;
    u8 *home = (u8 *)arg0;
    s32 zero = 0;
    s32 one = 1;
    s32 var_r30;
    u8 *child;
    s32 childCount;
    void *pane, *layout;
    HomeButtonDispatch *soundControl;
    LayoutDispatch *layoutDispatch;
    u32 *paneNames;
    s32 paneCount;
    u32 soundIndex;
    u8 flags;

    if (home[0x8B] != 0) return;
    home[0x8B] = one;
    home[0x8C] = zero;
    home[0x8D] = zero;
    home[0x8F] = zero;
    if (*(s32 *)(home + 0xAC) != 3) home[0x8E] = zero;
    GXSetCullMode(0);
    *(s32 *)(home + 0x1C) = zero;
    *(s32 *)(home + 0x20) = zero;
    *(s32 *)(home + 0x24) = zero;
    *(s32 *)(home + 0x28) = zero;
    *(s32 *)(home + 0x2C) = zero;
    *(s32 *)(home + 0x30) = zero;
    *(s32 *)(home + 0x34) = zero;
    *(s32 *)(home + 0x38) = zero;
    *(s32 *)(home + 0x3C) = zero;
    *(s32 *)(home + 0x40) = zero;
    *(s32 *)(home + 0x44) = zero;
    *(s32 *)(home + 0x48) = zero;
    *(s32 *)(home + 0x4C) = zero;
    *(s32 *)(home + 0x50) = zero;
    *(s32 *)(home + 0x10) = zero;
    *(s32 *)home = zero;
    home[0x88] = zero;
    updateTrigPane__Q210homebutton10HomeButtonFv(arg0);

    soundControl = *(HomeButtonDispatch **)(home + 0x1F8);
    soundControl->setup();
    for (var_r30 = 0; var_r30 < 8; var_r30++) {
        soundControl = *(HomeButtonDispatch **)(home + 0x1F8);
        soundControl->apply(var_r30, 0, 0, 0, 0, lbl_80560DD8, lbl_80560DD8);
    }

    temp_f31 = lbl_80560DC8;
    child = home;
    childCount = 0;
    var_r30 = 0;
    do {
        if (childCount < 4) {
            *(s32 *)(child + 0x54) = var_r30;
            clearRemoteSpeakerFloatFields(*(void **)(child + 0x254));
            clearControllerFlags(*(void **)(child + 0x254));
            ((void (*)(void *))homeButtonControllerNoopReset)(*(void **)(child + 0x254));
            clearControllerActive((s32 *)*(void **)(child + 0x254));
            homeButtonSetupRemote(*(void **)(child + 0x254));
            clearRemoteSpkToneFlags(*(void **)(child + 0x254));
            *(f32 *)(child + 0x1BC) = temp_f31;
            *(f32 *)(child + 0x1CC) = temp_f31;
        }
        childCount++;
        child += 4;
    } while (childCount < 4);

    layout = *(void **)(home + 0x1E0);
    GetLayoutRect__Q34nw4lyt6LayoutCFv(rect, layout);
    *(f32 *)(home + 0x234) = rect[0];
    *(f32 *)(home + 0x238) = rect[1];
    *(f32 *)(home + 0x23C) = rect[2];
    *(f32 *)(home + 0x240) = rect[3];

    layoutDispatch = *(LayoutDispatch **)((u8 *)layout + 0x10);
    pane = layoutDispatch->findPane(*(u32 *)(data + 0x950), 1);
    flags = ((u8 *)pane)[0xCF];
    ((u8 *)pane)[0xCF] = flags & 0xFE;

    paneNames = (u32 *)(data + 0x9D8);
    paneNames += 2;
    for (paneCount = 2; paneCount < 7; paneCount++) {
        pane = (*(LayoutDispatch **)((u8 *)*(void **)(home + 0x1E0) + 0x10))->findPane(*paneNames, 1);
        flags = ((u8 *)pane)[0xCF];
        ((u8 *)pane)[0xCF] = flags & 0xFE;
        paneNames++;
    }
    data += 0xA24;
    for (paneCount = 0; paneCount < 3; paneCount++) {
        pane = (*(LayoutDispatch **)((u8 *)*(void **)(home + 0x1E0) + 0x10))->findPane(*(u32 *)data, 1);
        flags = ((u8 *)pane)[0xCF];
        ((u8 *)pane)[0xCF] = flags & 0xFE;
        data += 4;
    }

    Start__Q210homebutton9RemoteSpkFv(*(void **)(home + 0x264));
    if (*(void **)(home + 0x5C0) != 0) {
        for (soundIndex = 0; soundIndex < *(u32 *)(*(u8 **)(home + 0x5C0) + 0x70); soundIndex++) {
            void *soundPlayer = GetSoundPlayer__Q36nw4hbm3snd18SoundArchivePlayerFUl(*(void **)(home + 0x5C0), soundIndex);
            SetInitialVolume__Q46nw4hbm3snd6detail10BasicSoundFf_800F877C(soundPlayer, lbl_80560DCC);
        }
    }
    fn_800C81F0(arg0, 0);
    *(s32 *)(home + 0x3FC) = zero;
    *(s32 *)(home + 0x400) = 0x1E;
    *(s32 *)(home + 0x404) = zero;
}
#pragma dont_inline reset
#pragma pop

extern "C" u8 readWpadSpeakerVolume(void);
extern "C" void setWpadSpeakerVolume(s32);
extern "C" f32 lbl_80560DDC,lbl_80560DE0,lbl_80560DE4;
extern "C" f32 lbl_80560DD0,lbl_80560DE8;
#pragma dont_inline off

#pragma dont_inline on
extern "C" s16 TRKGetCCMask1(void);
extern "C" s16 TRKGetCCMask2(void);
extern "C" s16 TRKGetCCMask3(void);
extern "C" void TRKSetCCMask1(u16);
extern "C" void TRKSetCCMask2(u32);
extern "C" void TRKSetCCMask3(u32);
extern "C" void AXGetAuxACallback_8009CDBC(void *, void *);
extern "C" void AXGetAuxACallback(void *, void *);
extern "C" void AXFXSetHooks_8009CDB0(void *, void *);
#include <revolution/AXFX/AXFXReverbHi.h>
extern "C" void AXRegisterAuxACallback(void *, void *);
extern "C" void *allocHomeButtonFxMemory(u32);
extern "C" void freeHomeButtonFxMemory(u32);
extern "C" void AXFXReverbHiAuxACallback(void);
extern "C" f32 lbl_80560DC8, lbl_80560DCC, lbl_80560DF0, lbl_80560DF4;
extern "C" void GXSetCullMode(s32);
extern "C" void GetLayoutRect__Q34nw4lyt6LayoutCFv(f32 *, void *);
extern "C" void *GetSoundPlayer__Q36nw4hbm3snd18SoundArchivePlayerFUl(void *, u32);
extern "C" void SetInitialVolume__Q46nw4hbm3snd6detail10BasicSoundFf_800F877C(void *, f32);
extern "C" void Start__Q210homebutton9RemoteSpkFv(void *);
extern "C" void fn_800C81F0(void *, s32);
extern "C" void homeButtonSetupRemote(void *);
extern "C" void clearControllerFlags(void *);
extern "C" void clearRemoteSpeakerFloatFields(void *);
extern "C" void homeButtonControllerNoopReset(void);
extern "C" void clearRemoteSpkToneFlags(void *);
extern "C" void clearControllerActive(s32 *);
extern "C" f32 lbl_80560DD8;
extern "C" u8 lbl_8031D840[];

/* The AXFX memory hooks -- the SDK's AXFXSetHooks()/AXFXGetHooks() over
 * __AXFXAlloc/__AXFXFree (lbl_805590B0/lbl_805590B4), which AXFXReverbHiExp
 * allocates its delay lines through.  The auto names are misleading:
 * AXGetAuxACallback_8009CDBC reads those hooks, not the Aux A callback (that
 * is the AXGetAuxACallback() called next to it). */
#define AXFXSetHooks AXFXSetHooks_8009CDB0
#define AXFXGetHooks AXGetAuxACallback_8009CDBC

extern "C" s32 transPaneName;
#pragma push
#pragma dont_inline off
extern "C" void updateHomeButtonPanes(void *homeButton, s32 slotStates);

#pragma pop
extern "C" void HomeButton_stopRumble(void *);
extern "C" f32 lbl_80560DF8;
extern "C" void updateHomeButtonPanes(void *, s32);
extern "C" void fn_800C81F0(void *arg0, s32 arg1);


#pragma dont_inline off
void homebutton::HomeButton::calc_battery(int n) {
    u8 *self = (u8 *)this;
    void *obj;
    s32 *ids = (s32 *)((u8 *)homeButtonPaneNames + n * 16);
    u8 *rec = (u8 *)this + n * 0x18;
    s32 i, index;
    for (i = 0; i < 4; i++) {
        u8 *pane;
        if (i < rec[0x16C]) {
            pane = (u8 *)((BatteryLayoutDispatch *)*(void **)((u8 *)*(void **)(self + 0x1E0) + 0x10))->findPane(*ids, 1);
            pane[0xCF] = (pane[0xCF] & 0xFE) | 1;
        } else {
            pane = (u8 *)((BatteryLayoutDispatch *)*(void **)((u8 *)*(void **)(self + 0x1E0) + 0x10))->findPane(*ids, 1);
            pane[0xCF] = pane[0xCF] & 0xFE;
        }
        ids++;
    }
    if (rec[0x16C] < 2) {
        index = findEventSlot(n + 0x1F, 0x15);
        obj = ((void **)self)[index + 166];
        ((void (*)(void *))refreshPaneCurrentValue)(obj);
        *(s32 *)((u8 *)obj + 0x14) = 1;
    } else {
        index = findEventSlot(n + 0x1F, 0x11);
        obj = ((void **)self)[index + 166];
        ((void (*)(void *))refreshPaneCurrentValue)(obj);
        *(s32 *)((u8 *)obj + 0x14) = 1;
    }
    if (*(s32 *)(self + 0x78) < 0x64) *(s32 *)(self + 0x78) = 0;
    ((void (*)(s32 *))clearControllerActive)(*(s32 **)((u8 *)((void **)self + n) + 0x254));
}
extern "C" void fn_800CA064(void) {
    u32 userData = (u32)((void *(*)(void))((void *(*)(const OSAlarm *))OSGetAlarmUserData))();
    u8 *base = (u8 *)gHomeButton;
    s32 index = (s32)(userData >> 16);
    u32 low = userData & 0xFFFF;
    if (WPADiIsSpeakerEnabled((void *)index) == 0 ||
        ((s32 (*)(void *))isRemoteSpkChannelEnabledForController)(*(void **)(base + index * 4 + 0x254)) == 0) {
        u32 ticks;
        u32 period;
        base += 0x4D0 + index * 0x30;
        OSSetAlarmUserData((OSAlarm *)base, (void *)((index << 16) | (index + 2)));
        OSCancelAlarm((OSAlarm *)base);
        ticks = *(volatile u32 *)0x800000F8;
        period = ((ticks >> 2) / 1000U) * 50;
        ((void (*)(OSAlarm *, u32, u32, u32, void (*)(void)))OSSetAlarm)((OSAlarm *)base, 0x10624DD3, 0, period, fn_800CA064);
    } else {
        ((void (*)(void *, void *, s32))playRemoteSpeakerSound)(*(void **)(base + index * 4 + 0x254), *(void **)(base + 0x5C0), low);
    }
}

extern "C" void HomeButton_stopRumble(void*);

extern "C" void wpadStartFastSync(void);
extern "C" void wpadStopFastSync(void);

extern "C" void homeButtonProcessRemoteInput(void *, s32);
extern "C" f32 Atan2FIdx__Q24nw4r4mathFff(f32, f32, f32);
extern "C" void calc_battery__Q210homebutton10HomeButtonFi(void *, s32);
extern "C" void GetLayoutRect__Q36nw4hbm3lyt6LayoutCFv(f32 *, void *);
extern "C" s32 lbl_80559718, lbl_80559724, lbl_80559730;
extern "C" f32 lbl_80560E04, lbl_80560E08;
extern "C" s32 lbl_8031E370[];
extern "C" void fn_800D1054(void *arg0, void *arg1, s32 arg2);

extern "C" void refreshPaneCurrentValue(void *);
extern "C" void setSpeakerSlotVolume(void *, f32);
extern "C" void playRemoteSpeakerSound(void *, void *, s32);
#pragma push
#pragma dont_inline off
extern "C" void homeButtonProcessRemoteInput(void *arg0, s32 arg1);

#pragma pop
/* Switch the home button overlay's trigger panes to the view its state asks
 * for.
 *
 * The ten panes of HB_PANE_NAMES are its button graphics: the plain "B" button
 * and its bar, the five option-button hints, the A and B prompts and the
 * controller picture.  State 0 leaves the plain button, its bar and the
 * controller showing, state 1 the bar and the option hints and state 2 the A
 * and B prompts; every other pane of the set is switched off.  Each pane is
 * looked up by name through the accessor at 0x1E0 and switched with the
 * trigger of the pane taken from the set at 0x1F8.
 */
void homebutton::HomeButton::updateTrigPane() {
    s32 state = this->state;
    switch (state) {
    case 0: {
        s32 pane = 0;
        do {
            if (pane < 2 || pane == 9) {
                this->paneSearch->getPane(
                    this->paneAccessor->lookup->findPane(HB_PANE_NAMES[pane], 1)
                )->setTrigger(1);
            } else {
                this->paneSearch->getPane(
                    this->paneAccessor->lookup->findPane(HB_PANE_NAMES[pane], 1)
                )->setTrigger(0);
            }
            ++pane;
        } while (pane < 10);
        break;
    }
    case 1: {
        s32 pane = 0;
        do {
            if ((pane > 0 && pane < 7) || pane == 9) {
                this->paneSearch->getPane(
                    this->paneAccessor->lookup->findPane(HB_PANE_NAMES[pane], 1)
                )->setTrigger(1);
            } else {
                this->paneSearch->getPane(
                    this->paneAccessor->lookup->findPane(HB_PANE_NAMES[pane], 1)
                )->setTrigger(0);
            }
            ++pane;
        } while (pane < 10);
        break;
    }
    case 2: {
        s32 pane = 0;
        do {
            if (pane < 7 || pane == 9) {
                this->paneSearch->getPane(
                    this->paneAccessor->lookup->findPane(HB_PANE_NAMES[pane], 1)
                )->setTrigger(0);
            } else {
                this->paneSearch->getPane(
                    this->paneAccessor->lookup->findPane(HB_PANE_NAMES[pane], 1)
                )->setTrigger(1);
            }
            ++pane;
        } while (pane < 10);
        break;
    }
    }
}

extern "C" s32 lbl_802F4528[];
extern "C" f32 lbl_80560E18;
#pragma push
#pragma dont_inline on
extern "C" f32 lbl_80560DC8;
#pragma push
#pragma dont_inline off
static inline s32 findBtnSlot(s32 key, s32 val, s32 count) {
    s32 *entry = lbl_802F4528;
    s32 i;
    for (i = 0; i < count; entry += 2, ++i) {
        if (key == entry[0] && entry[1] == val)
            return i;
    }
    return -1;
}
static inline s32 isWait(u8 *self, s32 f10) {
    s32 active = 1;
    s32 a0 = findEventSlot(4, 2);
    s32 a1 = findEventSlot(5, 3);
    s32 a2 = findEventSlot(4, 19);
    s32 a3 = findEventSlot(5, 20);
    if (f10 != 2 ||
        *(s32 *)((u8 *)*(void **)(self + 0x298 + a0 * 4) + 0x14) == 1 ||
        *(s32 *)((u8 *)*(void **)(self + 0x298 + a1 * 4) + 0x14) == 1 ||
        *(s32 *)((u8 *)*(void **)(self + 0x298 + a2 * 4) + 0x14) == 1 ||
        *(s32 *)((u8 *)*(void **)(self + 0x298 + a3 * 4) + 0x14) == 1) {
        active = 0;
    }
    return active;
}
extern "C" void fn_800CB820(void *arg0, const char *arg1, void *arg2) {
#define PLAY_FOCUS_SE() \
    do { \
        if (*(s32 *)(self + 0x64) > 2) { \
            s32 ret = 0; \
            s32 (*callback)(s32, s32) = \
                *(s32 (**)(s32, s32))(*(u8 **)(self + 4) + 0x14); \
            if (callback != 0) \
                ret = callback(5, 4); \
            if (ret == 0 && *(void **)(self + 0x5C0) != 0 && \
                *(void **)(self + 0x5D4) != 0) { \
                ((void (*)(void *))DetachSound__Q34nw4r3snd11SoundHandleFv)( \
                    *(void **)(self + 0x5D4)); \
                detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo( \
                    (u8 *)*(void **)(self + 0x5C0) + 0xC, \
                    *(void **)(self + 0x5D4), 4, 0, 0, 0); \
            } \
            *(s32 *)(self + 0x64) = 0; \
        } \
    } while (0)

    u8 *self = (u8 *)arg0;
    s32 paneNo = ((homebutton::HomeButton *)arg0)->getPaneNo(arg1);
    s32 changed = 0;
    s32 f10 = *(s32 *)(self + 0x10);
    if (f10 == 2 && paneNo != -1 &&
        *(s32 *)(self + 0x1C + paneNo * 4) == 0) {
        if (*(s32 *)self != 2 && paneNo < *(s32 *)(self + 8)) {
            s32 i = findBtnSlot(paneNo, 0, *(s32 *)(self + 0x0C));
            void *pane = *(void **)(self + 0x268 + i * 4);
            ((void (*)(void *))refreshPaneCurrentValue)(pane);
            *(s32 *)((u8 *)pane + 0x14) = 1;
            if (*(s32 *)self == 0) {
                PLAY_FOCUS_SE();
                changed = 1;
            }
        } else {
            switch (paneNo - *(s32 *)(self + 8)) {
            case 0: {
                if (*(s32 *)self == 0) {
                    s32 active = 1;
                    if (f10 != 2 ||
                        *(s32 *)((u8 *)*(void **)(self + 0x3F0) + 0x14) == 1 ||
                        *(s32 *)((u8 *)*(void **)(self + 0x3CC) + 0x14) == 1) {
                        active = 0;
                    }
                    if (active) {
                        void *pane = *(void **)(self + 0x3CC);
                        ((void (*)(void *))refreshPaneCurrentValue)(pane);
                        *(s32 *)((u8 *)pane + 0x14) = 1;
                        *(s32 *)(self + 0x70) = 3;
                        *(s32 *)(self + 0x68) = 0;
                        PLAY_FOCUS_SE();
                        changed = 1;
                    } else {
                        *(s32 *)(self + 0x68) = 3;
                    }
                }
                break;
            }
            case 1:
            case 9: {
                s32 active;
                if (*(s32 *)self == 0) {
                    s32 anm = findEventSlot(4, 2);
                    active = 1;
                    s32 a0 = findEventSlot(4, 2);
                    s32 a1 = findEventSlot(5, 3);
                    s32 a2 = findEventSlot(4, 19);
                    s32 a3 = findEventSlot(5, 20);
                    if (f10 != 2 ||
                        *(s32 *)((u8 *)*(void **)(self + 0x298 + a0 * 4) + 0x14) == 1 ||
                        *(s32 *)((u8 *)*(void **)(self + 0x298 + a1 * 4) + 0x14) == 1 ||
                        *(s32 *)((u8 *)*(void **)(self + 0x298 + a2 * 4) + 0x14) == 1 ||
                        *(s32 *)((u8 *)*(void **)(self + 0x298 + a3 * 4) + 0x14) == 1) {
                        active = 0;
                    }
                    if (active) {
                        void *pane = *(void **)(self + 0x298 + anm * 4);
                        ((void (*)(void *))refreshPaneCurrentValue)(pane);
                        *(s32 *)((u8 *)pane + 0x14) = 1;
                        *(s32 *)(self + 0x74) = anm;
                        *(s32 *)(self + 0x6C) = 0;
                        PLAY_FOCUS_SE();
                        changed = 1;
                    } else {
                        *(s32 *)(self + 0x6C) = anm;
                    }
                } else if (*(s32 *)self == 1) {
                    s32 anm = findEventSlot(4, 19);
                    active = 1;
                    s32 a0 = findEventSlot(4, 2);
                    s32 a1 = findEventSlot(5, 3);
                    s32 a2 = findEventSlot(4, 19);
                    s32 a3 = findEventSlot(5, 20);
                    if (f10 != 2 ||
                        *(s32 *)((u8 *)*(void **)(self + 0x298 + a0 * 4) + 0x14) == 1 ||
                        *(s32 *)((u8 *)*(void **)(self + 0x298 + a1 * 4) + 0x14) == 1 ||
                        *(s32 *)((u8 *)*(void **)(self + 0x298 + a2 * 4) + 0x14) == 1 ||
                        *(s32 *)((u8 *)*(void **)(self + 0x298 + a3 * 4) + 0x14) == 1) {
                        active = 0;
                    }
                    if (active) {
                        void *pane = *(void **)(self + 0x298 + anm * 4);
                        ((void (*)(void *))refreshPaneCurrentValue)(pane);
                        *(s32 *)((u8 *)pane + 0x14) = 1;
                        *(s32 *)(self + 0x74) = anm;
                        *(s32 *)(self + 0x6C) = 0;
                        PLAY_FOCUS_SE();
                        changed = 1;
                    } else {
                        *(s32 *)(self + 0x6C) = anm;
                    }
                }
                break;
            }
            case 2: {
                if (*(s32 *)self == 1) {
                    s32 anm = findEventSlot(6, 4);
                    void *pane = *(void **)(self + 0x298 + anm * 4);
                    ((void (*)(void *))refreshPaneCurrentValue)(pane);
                    *(s32 *)((u8 *)pane + 0x14) = 1;
                    PLAY_FOCUS_SE();
                    changed = 1;
                }
                break;
            }
            case 3: {
                if (*(s32 *)self == 1) {
                    s32 anm = findEventSlot(7, 4);
                    void *pane = *(void **)(self + 0x298 + anm * 4);
                    ((void (*)(void *))refreshPaneCurrentValue)(pane);
                    *(s32 *)((u8 *)pane + 0x14) = 1;
                    PLAY_FOCUS_SE();
                    changed = 1;
                }
                break;
            }
            case 4: {
                if (*(s32 *)self == 1) {
                    s32 anm = findEventSlot(8, 4);
                    void *pane = *(void **)(self + 0x298 + anm * 4);
                    ((void (*)(void *))refreshPaneCurrentValue)(pane);
                    *(s32 *)((u8 *)pane + 0x14) = 1;
                    PLAY_FOCUS_SE();
                    changed = 1;
                }
                break;
            }
            case 5: {
                if (*(s32 *)self == 1) {
                    s32 anm = findEventSlot(9, 4);
                    void *pane = *(void **)(self + 0x298 + anm * 4);
                    ((void (*)(void *))refreshPaneCurrentValue)(pane);
                    *(s32 *)((u8 *)pane + 0x14) = 1;
                    PLAY_FOCUS_SE();
                    changed = 1;
                }
                break;
            }
            case 6: {
                if (*(s32 *)self == 1) {
                    s32 anm = findEventSlot(10, 4);
                    void *pane = *(void **)(self + 0x298 + anm * 4);
                    ((void (*)(void *))refreshPaneCurrentValue)(pane);
                    *(s32 *)((u8 *)pane + 0x14) = 1;
                    PLAY_FOCUS_SE();
                    changed = 1;
                }
                break;
            }
            case 7: {
                if (*(s32 *)self == 2) {
                    s32 anm = findEventSlot(17, 11);
                    void *pane = *(void **)(self + 0x298 + anm * 4);
                    ((void (*)(void *))refreshPaneCurrentValue)(pane);
                    *(s32 *)((u8 *)pane + 0x14) = 1;
                    PLAY_FOCUS_SE();
                    changed = 1;
                }
                break;
            }
            case 8: {
                if (*(s32 *)self == 2) {
                    s32 anm = findEventSlot(18, 11);
                    void *pane = *(void **)(self + 0x298 + anm * 4);
                    ((void (*)(void *))refreshPaneCurrentValue)(pane);
                    *(s32 *)((u8 *)pane + 0x14) = 1;
                    PLAY_FOCUS_SE();
                    changed = 1;
                }
                break;
            }
            }
        }
    }
    if (paneNo == *(s32 *)(self + 8) + 1 || paneNo == *(s32 *)(self + 8) + 9) {
        ++*(s32 *)(self + 0x1C + (*(s32 *)(self + 8) + 1) * 4);
        ++*(s32 *)(self + 0x1C + (*(s32 *)(self + 8) + 9) * 4);
    } else {
        ++*(s32 *)(self + 0x1C + paneNo * 4);
    }
    if (changed && arg2 != 0) {
        s32 *data = (s32 *)arg2;
        if (*(u8 *)((u8 *)*(void **)(self + 0x254 + (*data) * 4) + 0x1C) == 0) {
            if (*(f32 *)(self + 0x1CC + (*data) * 4) <= 0.0f) {
                *(f32 *)(self + 0x1BC + (*data) * 4) = 3.0f;
                ((void (*)(void *))HomeButton_startRumble)(*(void **)(self + 0x254 + (*data) * 4));
            }
        }
    }
#undef PLAY_FOCUS_SE
}
#pragma pop
void homebutton::HomeButton::startLeftEvent(const char *name) {
    int paneNo = getPaneNo(name);
    u8 *self = (u8 *)this;
    s32 *entry = (s32 *)(self + paneNo * 4);
    s32 count = *(s32 *)((u8 *)entry + 0x1c);
    if (count <= 0) return;
    s32 f8 = *(s32 *)(self + 8);
    if (paneNo == f8 + 1) {
        *(s32 *)((u8 *)entry + 0x1c) -= 1;
    } else if (paneNo == f8 + 9) {
        s32 *e1 = (s32 *)(self + (f8 + 1) * 4);
        s32 *e9 = (s32 *)(self + (f8 + 9) * 4);
        *(s32 *)((u8 *)e1 + 0x1c) -= 1;
        *(s32 *)((u8 *)e9 + 0x1c) -= 1;
    } else {
        *(s32 *)((u8 *)entry + 0x1c) -= 1;
    }
    if (*(s32 *)(self + 0x10) != 2) return;
    if (paneNo == -1) return;
    if (*(s32 *)((u8 *)entry + 0x1c) != 0) return;
    if (*(s32 *)self == 2) return;
    if (paneNo < f8) return;
}

extern "C" s32 getPaneNo__Q210homebutton10HomeButtonFPCc(void *, const char *);
extern "C" void setWpadMotorEnabled(void *);
extern "C" const char *lbl_8031E264[];
extern "C" void fn_800CD38C(const char *selfArg, const char *paneName);


static inline s32 findPaneIndex_800A485C(s32 count, s32 *entry, s32 a, s32 b) {
    s32 k;
    for (k = 0; k < count; entry += 2, k++)
        if (a == entry[0] && b == entry[1])
            return k;
    return -1;
}

static inline s32 findPaneIndexUnrolled_800A485C(s32 count, s32 *entry, s32 a, s32 b) {
    s32 k;
    s32 j = 0;
    for (k = 0; k < count; entry += 4, j++, k++) {
        if (a == entry[0] && b == entry[1])
            return j;
        j++;
        if (a == entry[2] && b == entry[3])
            return j;
    }
    return -1;
}

#pragma scheduling on

s32 homebutton::HomeButton::getPaneNo(const char *name) {
    /* Returns the index of a named pane: first searches this instance's pane
       list (count at +8, names in lbl_8031D990), then the 10 global panes in
       lbl_8031E218 (offset by count). Returns -1 if not found. */
    register s32 count = *(s32 *)((u8 *)this + 8);
    register s32 result = -1;
    register s32 i;
    for (i = 0; i < count; i++) {
        if (strcmp(name, lbl_8031D990[i]) == 0) {
            result = i;
            break;
        }
    }
    register s32 j;
    for (j = 0; j < 10; j++) {
        if (strcmp(name, lbl_8031E218[j]) == 0) {
            result = j + count;
            break;
        }
    }
    return result;
}

extern "C" f32 lbl_80560DCC;
extern "C" void GXSetCullMode(s32);
extern "C" void HomeButton_applyLayoutScale(void *homeButton, s32 enable);


extern "C" void fn_800CB820(void *, const char *, void *);
extern "C" void fn_800CD38C(const char *, const char *);
void startLeftEvent__Q210homebutton10HomeButtonFPCc(const char *);
/* Dispatch HomeButton UI events to the appropriate handler based on event type. */
void homebutton::HomeButtonEventHandler::onEvent(unsigned long, unsigned long event, void *arg) {
    EventDispatchA *a = dispatch;
    EventDispatchB *b = (EventDispatchB *)a->first();
    void *owner = b->second();
    const char *t = text;
    const char *name = (const char *)((u8 *)owner + 0xB4);
    switch (event) {
    case 1: fn_800CB820((void *)t, name, arg); break;
    case 2: startLeftEvent__Q210homebutton10HomeButtonFPCc(t); break;
    case 0:
        if ((((unsigned long *)arg)[4] & 0x800) || (((unsigned long *)arg)[4] & 0x01000000))
            fn_800CD38C(t, name);
        break;
    }
}

extern "C" void PSMTXIdentity(f32 (*)[4]);
extern "C" void GXLoadPosMtxImm(const f32*, u32);
extern "C" void GXSetCurrentMtx(u32);
extern "C" void GXClearVtxDesc(void);
extern "C" void GXSetVtxDesc(u32, u32);
extern "C" void GXSetVtxAttrFmt(u32, u32, u32, u32, u32);
extern "C" void GXSetNumChans(u32);
extern "C" void GXSetChanCtrl(u32, u32, u32, u32, u32, u32, u32);
extern "C" void GXSetNumTexGens(u32);
extern "C" void GXSetNumTevStages(u32);
extern "C" void GXSetTevOrder(u32, u32, u32, u32);
extern "C" void GXSetTevColorIn(u32, u32, u32, u32, u32);
extern "C" void GXSetTevColorOp(u32, u32, u32, u32, u32, u32);
extern "C" void GXSetTevAlphaIn(u32, u32, u32, u32, u32);
extern "C" void GXSetTevAlphaOp(u32, u32, u32, u32, u32, u32);
extern "C" void GXSetAlphaCompare(u32, u32, u32, u32, u32);
extern "C" void GXSetBlendMode(u32, u32, u32, u32);
extern "C" void GXSetAlphaUpdate(u32);
extern "C" void GXSetZMode(u32, u32, u32);
extern "C" void setupUntexturedGxState(void);


extern "C" void *__ct__Q36nw4hbm3snd18SoundArchivePlayerFv(void *);
extern "C" u32 GetRequiredMemSize__Q36nw4hbm3snd18SoundArchivePlayerFPCQ36nw4hbm3snd12SoundArchive(void *, void *);
extern "C" u32 GetRequiredStrmBufferSize__Q36nw4hbm3snd18SoundArchivePlayerFPCQ36nw4hbm3snd12SoundArchive(void *, void *);
extern "C" s32 Setup__Q36nw4hbm3snd18SoundArchivePlayerFPCQ36nw4hbm3snd12SoundArchivePvUlPvUl(void *, void *, void *, u32, void *, u32);
extern "C" void *__ct__Q36nw4hbm3snd9SoundHeapFv(void *);
extern "C" void soundHeapCreate(void *, void *, u32);
extern "C" s32 fn_800F6C7C(void *, s32, void *, s32);
#pragma push
#pragma use_lmw_stmw off
extern "C" void HBMBase_setupSoundArchivePlayer(void *object, void *archive, s32 enable);

#pragma pop

extern "C" void CloseDVDSoundArchive(void *);
extern "C" void ResetSoundPlayer(void);
extern "C" void CloseNANDSoundArchive(void);
extern "C" void destroySoundHeapFrameHeap(void);
extern "C" void Shutdown__Q36nw4hbm3snd18SoundArchivePlayerFv(void);
extern "C" void DetachSound__Q34nw4r3snd11SoundHandleFv(void);
extern "C" void ShutdownSoundSystemImpl(void);
extern "C" void HomeButton_shutdownSound(void *homeButton);


extern void homeButtonEmptyMethod(void);


extern "C" s32 strLenBytes(s32);
extern "C" s32 strLenWide(s32);
extern "C" s32 vfiToupper(s32 c);


#pragma optimize_for_size on
extern void* VFipf_memcpy(void* dst, void* src, u32 length);

#pragma optimize_for_size reset

#pragma optimize_for_size on
extern "C" int vfMemset(const char *dstArg, int fill, int count);

#pragma optimize_for_size reset
extern "C" s32 strLenBytes(s32 str);

#pragma pop
extern "C" char *strCopyBytes(char *dst, char *src);


extern "C" s32 strCmpBytes(u8 *left, u8 *right);


#pragma scheduling off

#pragma scheduling on
#pragma push
#pragma dont_inline on
extern "C" s32 strLenWide(s32 str);

#pragma pop

extern "C" Fn800A4B78Ret strCopyWide(u16 *dest, u16 *source);


extern "C" s32 strNCmpWide(u16 *left, u16 *right, s32 count);


extern "C" s32 combineWidth(s32 highWord, s32 lowWord);


extern "C" s32 divideWidth(s32 packed, u16 *outLength, s16 *inLength);


extern "C" u32 readLe16(u8 *bytes);


extern "C" void byteSwapPairs(void *arg0, s32 arg1);


extern "C" void NANDSetUserData(void* block, s32 data);


extern "C" s32 getStrPosCode(void *arg0);


extern "C" void setPathLocalStr(void *path, void *name);


extern "C" s32 getStrPosForm(void *pathName, u32 selector);


extern "C" void VFiPFSTR_MoveStrPos(void *strPos, s16 charCount, s32 unused);


extern "C" s32 initPathStringRange(void *rangeObj, s32 stringPtr, u32 mode);


extern "C" u16 pathTokenStrLen(void *arg0);


extern "C" u16 VFiPFSTR_StrNumChar(s32 context, s32 selector);


#pragma dont_inline on
typedef s32 (*UnicodeCompareCallback)(s32, u16 *);
#pragma scheduling on
extern "C" s32 VFiPFSTR_StrCmp(void *arg0, s32 arg1);

#pragma scheduling reset
extern "C" s32 VFiPFSTR_StrNCmp(s32 arg0_, const void *arg1_, s32 arg2_, s32 arg3, s32 arg4_);


extern "C" void VFipf_memcpy(void *, const void *, u32);
extern "C" void vfSetVolumeName(void *volume, const void *name);


#pragma opt_propagation off
extern "C" void mediaGoneCallback(u32 arg0);

#pragma opt_propagation reset
extern "C" void mediaPresentCallback(u32 arg0);


extern "C" s32 VFiPFVOL_IsMediaPresent(void *volume);


extern "C" s32 VFiPFVOL_IsMountPending(void *volume);


extern "C" void vfClearMountPending(void *volume);


extern "C" s32 vfIsUnmountPending(void *volume);


extern "C" void vfClearUnmountPending(void *volume);


#pragma push
#pragma dont_inline on
extern "C" s32 openVolumeDevice(void *volume);

#pragma pop

#pragma dont_inline on
extern "C" s32 closeVolumeDevice(void *volume);


extern "C" s32 openDeviceForMount(void *);
extern "C" s32 getDeviceInfo(s32, void *);
extern "C" s32 vfParseBootSector(void *, void *);
extern "C" s32 VFiPFFSInfo_ReadFreeClusters(void *, void *, u32 *, u32 *);
/* What getDeviceInfo reads off a device: five words copied straight out of it,
 * of which the mount uses the last two. */
struct VFiPFDeviceInfo {
    u32 word0; /* 0x00 */
    u32 word1; /* 0x04 */
    u32 word2; /* 0x08 */
    u32 flags; /* 0x0C VF_DEV_* */
    u32 value; /* 0x10 handed back to the device when VF_DEV_HAS_VALUE is set */
};

/* VFiPFDeviceInfo.flags, as the device driver reports them. */
#define VF_DEV_WRITE_PROTECTED 0x1 /* the media cannot be written to */
#define VF_DEV_HAS_VALUE       0x2 /* value is meaningful */
#define VF_DEV_KEEP_FAT        0x8 /* the media's FAT is left as it is */

/* The volume fields the mount fills in, by offset; v is a byte pointer, as it
 * is everywhere in this code.  These stay offset casts on purpose: reading the
 * same fields through VFiPFVolume, or casting the byte pointer at all, makes
 * the compiler keep the field addresses in registers of its own. */
#define VF_VOL_DEVICE(v)      (*(void **)((v) + 0x1FBC)) /* the device behind the volume */
#define VF_VOL_FLAGS(v)       (*(u16 *)((v) + 0x1F8C))   /* VF_VOL_* */
#define VF_VOL_FSINFO_SECTOR(v) (*(u16 *)((v) + 0x14))   /* FAT32's FSInfo sector */
#define VF_VOL_FAT_TYPE(v)      (*(s32 *)((v) + 0x1C))   /* which FAT; 2 = FAT32 */
#define VF_VOL_FREE_CLUSTERS(v) (*(s32 *)((v) + 0x38))   /* free clusters; -1 unknown */
#define VF_VOL_NEXT_CLUSTER(v)  (*(s32 *)((v) + 0x3C))   /* next free cluster; -1 unknown */
/* The same two fields as the FSInfo reader's out-arguments. */
#define VF_VOL_FREE_CLUSTERS_REF(v) ((u32 *)((v) + 0x38))
#define VF_VOL_NEXT_CLUSTER_REF(v)  ((u32 *)((v) + 0x3C))
#define VF_VOL_DEVICE_ERROR(v)  (*(s32 *)((v) + 0x1F84)) /* for the retry handler */
#define VF_VOL_DEVICE_VALUE(v)  (*(s32 *)((v) + 0x1FC4)) /* handed to the device */
#define VF_FAT_TYPE_32          2                      /* VF_VOL_FAT_TYPE: FAT32 */

extern "C" s32 VFiPFMountVolume(void *object);


#pragma dont_inline on
extern "C" s32 vfPollVolumeStatus(void *volume, s32 arg);

#pragma dont_inline reset
extern "C" s32 sendDeviceCommand(void *arg0, s32 arg1);


extern "C" s32 freeResourceSlot(s32 *);
extern "C" s32 closeDeviceOperation(void *);
extern "C" s32 clearDeviceCallbacks(void *);
extern "C" s32 volReadSectors(void *arg0, s32 a, s32 b, s32 c, s32 d);


extern "C" s32 writeSectorsToDevice(void *, s32, u32, s32, s32, s32);
extern "C" s32 volWriteSectors(void *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


#pragma opt_tail_call on
#pragma opt_tail_call on
#pragma opt_tail_call on
extern "C" void Console_DrawDirect__Q26nw4hbm2dbFPQ46nw4hbm2db6detail11ConsoleHead(void *consoleHead);


extern "C" void fn_800D272C(void *arg0, void *arg1) {
    s32 var_ctr_2, var_r10, var_r11, var_r9, var_r4, var_r5;
    u32 var_r3;
    u16 temp_r10, temp_r10_2, temp_r11_2, temp_r7, temp_r7_5, temp_r7_6, temp_r9, temp_r9_2, temp_r9_4, temp_r9_5;
    u32 temp_r7_2, var_ctr;
    u8 *var_r12, *var_r29, *var_r31, *var_r8;
    const char *panicFile;
    u8 temp_r11, temp_r7_3, temp_r7_4, temp_r9_3;

    var_r31 = (u8 *)arg1;
    var_r29 = (u8 *)sConsoleSourceFile;
    panicFile = sConsoleSourceFile;
    if (arg0 == NULL) {
        Panic__Q26nw4hbm2dbFPCciPCce(panicFile, 0x2EB, panicFile + 0x10);
    }
    if (var_r31 == NULL) {
        Panic__Q26nw4hbm2dbFPCciPCce(panicFile, 0x2EC, panicFile + 0xF8);
    }
    var_r4 = 2;
    var_r5 = 0x20;
    var_r3 = 0x81;
    var_r8 = ((M2C_FIELD(arg0, u16 *, 4) + 1) * M2C_FIELD(arg0, u16 *, 0xC)) + ((u8 *)M2C_FIELD(arg0, s32 *, 0) + M2C_FIELD(arg0, u16 *, 0xE));
    goto loop_51;
loop_body:
        switch (M2C_FIELD(arg0, u16 *, 0xA) & 2) {
        case 2:
            if ((u16) M2C_FIELD(arg0, u16 *, 0xC) != (u16) M2C_FIELD(arg0, u16 *, 6)) {
                goto loop_50;
            }
            break;
        default:
            goto loop_50;
        }
        goto loop_51;
loop_50:
            temp_r11 = *var_r31;
            if ((s32) temp_r11 != 0) {
                var_r9 = 0;
                if ((s32) temp_r11 == 0xA) {
                    var_r31 += 1;
                    *(((M2C_FIELD(arg0, u16 *, 4) + 1) * M2C_FIELD(arg0, u16 *, 0xC)) + ((u8 *)M2C_FIELD(arg0, s32 *, 0) + M2C_FIELD(arg0, u16 *, 0xE))) = 0;
                    temp_r9 = M2C_FIELD(arg0, u16 *, 0xC) + 1;
                    M2C_FIELD(arg0, u16 *, 0xE) = 0U;
                    M2C_FIELD(arg0, u16 *, 0xC) = temp_r9;
                    M2C_FIELD(arg0, s16 *, 0x10) = 0;
                    if ((temp_r9 == (u16) M2C_FIELD(arg0, u16 *, 6)) && !(M2C_FIELD(arg0, u16 *, 0xA) & 2)) {
                        M2C_FIELD(arg0, u16 *, 0xC) = 0U;
                    }
                    temp_r7 = M2C_FIELD(arg0, u16 *, 0x12);
                    if ((u16) M2C_FIELD(arg0, u16 *, 0xC) == temp_r7) {
                        temp_r9_2 = temp_r7 + 1;
                        M2C_FIELD(arg0, u16 *, 0x12) = temp_r9_2;
                        M2C_FIELD(arg0, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) + 1);
                        if (temp_r9_2 == (u16) M2C_FIELD(arg0, u16 *, 6)) {
                            M2C_FIELD(arg0, u16 *, 0x12) = 0U;
                        }
                    }
                    var_r8 = (u8 *)M2C_FIELD(arg0, s32 *, 0) + ((M2C_FIELD(arg0, u16 *, 4) + 1) * M2C_FIELD(arg0, u16 *, 0xC));
                } else {
                    if ((s32) temp_r11 == 9) {
                        var_r31 += 1;
loop_18:
                        *var_r8 = (u8)var_r4;
                        var_r8 += 1;
                        temp_r11_2 = M2C_FIELD(arg0, u16 *, 0xE) + 1;
                        M2C_FIELD(arg0, u16 *, 0xE) = temp_r11_2;
                        if (temp_r11_2 < (u16) M2C_FIELD(arg0, u16 *, 4)) {
                            if (temp_r11_2 & ((var_r5 << (((u16) M2C_FIELD(arg0, u16 *, 0xA) >> 2U) & 3)) - 1)) {
                                goto loop_18;
                            }
                        }
                        M2C_FIELD(arg0, s16 *, 0x10) = 1;
                    } else {
                        var_r29 = var_r8;
                        var_r12 = var_r31;
                        var_r11 = ((u32) ((temp_r11 | ~var_r3) - ((u32) (temp_r11 - (u8)var_r3) >> 1U)) >> 0x1FU) + 1;
                        temp_r10 = M2C_FIELD(arg0, u16 *, 0xE) + var_r11;
                        if (temp_r10 > M2C_FIELD(arg0, u16 *, 4)) {
                            var_r11 = 0;
                        } else {
                            M2C_FIELD(arg0, u16 *, 0xE) = temp_r10;
                            var_r10 = var_r11;
                            if (var_r11 != 0) {
                                temp_r7_2 = (u32) var_r11 >> 3U;
                                var_ctr = temp_r7_2;
                                if (temp_r7_2 != 0) {
                                    do {
                                        M2C_FIELD(var_r29, u8 *, 0) = M2C_FIELD(var_r12, u8 *, 0);
                                        M2C_FIELD(var_r29, u8 *, 1) = (u8) M2C_FIELD(var_r12, u8 *, 1);
                                        M2C_FIELD(var_r29, u8 *, 2) = (u8) M2C_FIELD(var_r12, u8 *, 2);
                                        M2C_FIELD(var_r29, u8 *, 3) = (u8) M2C_FIELD(var_r12, u8 *, 3);
                                        M2C_FIELD(var_r29, u8 *, 4) = (u8) M2C_FIELD(var_r12, u8 *, 4);
                                        M2C_FIELD(var_r29, u8 *, 5) = (u8) M2C_FIELD(var_r12, u8 *, 5);
                                        M2C_FIELD(var_r29, u8 *, 6) = (u8) M2C_FIELD(var_r12, u8 *, 6);
                                        temp_r7_3 = M2C_FIELD(var_r12, u8 *, 7);
                                        var_r12 += 8;
                                        M2C_FIELD(var_r29, u8 *, 7) = temp_r7_3;
                                        var_r29 += 8;
                                        var_ctr -= 1;
                                    } while (var_ctr != 0);
                                    var_r10 = var_r11 & 7;
                                    if (var_r10 != 0) {
                                        goto block_27;
                                    }
                                } else {
block_27:
                                    var_ctr_2 = var_r10;
                                    do {
                                        temp_r7_4 = *var_r12;
                                        var_r12 += 1;
                                        *var_r29 = temp_r7_4;
                                        var_r29 += 1;
                                        var_ctr_2 -= 1;
                                    } while (var_ctr_2 != 0);
                                }
                            }
                        }
                        if (var_r11 != 0) {
                            M2C_FIELD(arg0, s16 *, 0x10) = 1;
                            var_r31 += var_r11;
                            var_r8 += var_r11;
                        } else {
                            var_r9 = 1;
                        }
                    }
                    temp_r7_5 = M2C_FIELD(arg0, u16 *, 4);
                    temp_r10_2 = M2C_FIELD(arg0, u16 *, 0xE);
                    if (temp_r10_2 >= temp_r7_5) {
                        var_r9 = 1;
                    }
                    if (var_r9 != 0) {
                        if (M2C_FIELD(arg0, u16 *, 0xA) & 1) {
loop_38:
                            temp_r9_3 = *var_r31;
                            if ((s32) temp_r9_3 != 0xA) {
                                if ((s32) temp_r9_3 == 0) {

                                } else {
                                    var_r31 += 1;
                                    goto loop_38;
                                }
                            }
                        } else {
                            if ((s32) *var_r31 == 0xA) {
                                var_r31 += 1;
                            }
                            *(((temp_r7_5 + 1) * M2C_FIELD(arg0, u16 *, 0xC)) + ((u8 *)M2C_FIELD(arg0, s32 *, 0) + temp_r10_2)) = 0;
                            temp_r9_4 = M2C_FIELD(arg0, u16 *, 0xC) + 1;
                            M2C_FIELD(arg0, u16 *, 0xE) = 0U;
                            M2C_FIELD(arg0, u16 *, 0xC) = temp_r9_4;
                            M2C_FIELD(arg0, s16 *, 0x10) = 0;
                            if ((temp_r9_4 == (u16) M2C_FIELD(arg0, u16 *, 6)) && !(M2C_FIELD(arg0, u16 *, 0xA) & 2)) {
                                M2C_FIELD(arg0, u16 *, 0xC) = 0U;
                            }
                            temp_r7_6 = M2C_FIELD(arg0, u16 *, 0x12);
                            if ((u16) M2C_FIELD(arg0, u16 *, 0xC) == temp_r7_6) {
                                temp_r9_5 = temp_r7_6 + 1;
                                M2C_FIELD(arg0, u16 *, 0x12) = temp_r9_5;
                                M2C_FIELD(arg0, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) + 1);
                                if (temp_r9_5 == (u16) M2C_FIELD(arg0, u16 *, 6)) {
                                    M2C_FIELD(arg0, u16 *, 0x12) = 0U;
                                }
                            }
                            var_r8 = (u8 *)M2C_FIELD(arg0, s32 *, 0) + ((M2C_FIELD(arg0, u16 *, 4) + 1) * M2C_FIELD(arg0, u16 *, 0xC));
                        }
                    } else {
                        goto loop_50;
                    }
                }
            }
            goto loop_51;
loop_51:
    temp_r11 = *var_r31;
    if ((s32) temp_r11 != 0) {
        goto loop_body;
    }
    if ((s32) *var_r31 != 0) {
        goto loop_body;
    }
}

extern "C" void fn_800D272C(void*, void*);
extern "C" char lbl_804077D8[0x400];
extern "C" { DECL_SECTION(".sdata") extern const char lbl_805597E4[]; }
extern "C" void Console_VFPrintf__Q26nw4hbm2dbFQ36nw4hbm2db17ConsoleOutputTypePQ46nw4hbm2db6detail11ConsoleHeadPCcP16__va_list_struct(void *outputType, void *console, const char *format, void *args);

#pragma push
#pragma use_lmw_stmw off
extern "C" void Console_Printf__Q26nw4hbm2dbFPQ46nw4hbm2db6detail11ConsoleHeadPCce(void* consoleHead, const char* format, ...);


s32 nw4hbm::db::Console_GetTotalLines(nw4hbm::db::detail::ConsoleHead *console) {
    /* Returns the total number of lines currently stored in the debug console (ring buffer count plus printed lines), with the console mutex held. */
    if (console == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(sConsoleSourceFile, 0x41A, sConsoleNotNullMsg);
    }
    OSLockMutex(&gConsoleMutex);
    if (console == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(sConsoleSourceFile, 0x70, sConsoleNotNullMsg);
    }
    s32 lines = (s32)M2C_FIELD(console, u16 *, 0x0C) - (s32)M2C_FIELD(console, u16 *, 0x12);
    if (lines < 0) lines += M2C_FIELD(console, u16 *, 0x06);
    u16 count = (u16)lines;
    if (M2C_FIELD(console, u16 *, 0x10) != 0) count++;
    s32 result = M2C_FIELD(console, s32 *, 0x14) + count;
    OSUnlockMutex(&gConsoleMutex);
    return result;
}

#pragma pop

extern "C" void hideDebugConsole(void);


/* Prints the debug console's stored lines from its scroll position on: through the
   nw4hbm::ut::CharWriter in charWriter, or straight onto the screen through
   db_DirectPrint when that is 0. At most viewLines lines are drawn, stopping at the
   line being written (which is shown only once terminated). Called by
   Console_DrawDirect under the console mutex. */
/* Draws the console's stored lines from the scroll position via a CharWriter or direct screen print, up to viewLines lines. */ extern "C" void Console_DrawDirectLines(void *consoleHead, s32 charWriter)
{
    nw4hbm::db::detail::ConsoleHead *console = (nw4hbm::db::detail::ConsoleHead *)consoleHead;
    s32 skip;
    u16 line;
    s32 stored;
    u16 drawn = 0;
    char *text;

    /* Lines the caller scrolled past, counted from the oldest line still in the ring. */
    skip = console->topLine - console->droppedLines;
    if (skip < 0) {
        skip = 0;
    } else {
        if (consoleHead == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(sConsoleSourceFile, 0x70, sConsoleNotNullMsg);
        }
        /* Lines in the ring, plus the unterminated one being written. */
        stored = console->writeLine - console->readLine;
        if (stored < 0) {
            stored += console->lineCount;
        }
        stored = (u16)stored;
        if (console->partial != 0) {
            stored = (u16)(stored + 1);
        }
        /* Scrolled past everything the console still holds. */
        if (skip > stored) return;
    }
    line = console->readLine + skip;
    if (line >= console->lineCount) {
        line = line - console->lineCount;
    }
    for (;;) {
        if (line == console->writeLine && console->partial == 0) break;
        text = console->lines + (console->lineWidth + 1) * (u16)line;
        if (charWriter != 0) {
            CharWriter_Printf(charWriter, sLineFormat, text);
        } else {
            /* One line feed of the console's text is 10 pixels. */
            db_DirectPrint((void *)(s32)console->drawX,
                        (void *)(s32)(console->drawY + (u16)drawn * 10), 0,
                        sLineFormat, text);
        }
        drawn++;
        if (line == console->writeLine) break;
        line++;
        if (line == console->lineCount) {
            if (!(console->flags & 2)) {
                line = 0;
            } else {
                break;
            }
        }
        if (drawn >= console->viewLines) break;
    }
}

extern "C" void Play__Q210homebutton9RemoteSpkFliSc(void *arg0, long arg1, int arg2, signed char arg3);


#pragma opt_tail_call on
#pragma opt_tail_call on
extern "C" void RemoteSpk_handleAction(s32, s32);
extern u8 gDebugConsoleAlarmInited;
extern OSAlarm gDebugConsoleHideAlarm;
extern const char sDbgStringTable[];
extern "C" const char lbl_805597DC[2];
extern u32 gDebugConsoleHideDelay;
extern "C" void hideDebugConsole(void);
namespace nw4hbm {
namespace db {
void Warning(const char* file, int line, const char* msg, ...);
}
}
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *file, s32 line, const char *msg, ...);


void nw4hbm::db::Warning(const char* file, int line, const char* msg, ...) {
    const char* str = sDbgStringTable;

    if (gDebugConsoleAlarmInited == 0) {
        OSCreateAlarm(&gDebugConsoleHideAlarm);
        gDebugConsoleAlarmInited = 1;
    }

    va_list vlist;
    va_start(vlist, msg);

    void* console = debugConsoleHead;
    if (console != NULL) {
        Console_Printf__Q26nw4hbm2dbFPQ46nw4hbm2db6detail11ConsoleHeadPCce(console, str + 0xA0, file, line);
        Console_VFPrintf__Q26nw4hbm2dbFQ36nw4hbm2db17ConsoleOutputTypePQ46nw4hbm2db6detail11ConsoleHeadPCcP16__va_list_struct((void*)3, debugConsoleHead, msg, vlist);
        Console_Printf__Q26nw4hbm2dbFPQ46nw4hbm2db6detail11ConsoleHeadPCce(debugConsoleHead, lbl_805597DC);

        msg = (const char*)debugConsoleHead;
        if (msg == NULL) {
            Panic__Q26nw4hbm2dbFPCciPCce(str + 0x70, 0x1B2, str + 0x7C);
        }
        u16 viewLines = *(u16*)((u8*)msg + 0x20);
        s32 lines = Console_GetTotalLines((detail::ConsoleHead*)msg) - viewLines;
        if (lines < 0) {
            lines = 0;
        }
        if (msg == NULL) {
            Panic__Q26nw4hbm2dbFPCciPCce(str + 0x70, 0x22D, str + 0x7C);
        }
        *(s32*)((u8*)msg + 0x18) = lines;

        msg = (const char*)debugConsoleHead;
        if (msg == NULL) {
            Panic__Q26nw4hbm2dbFPCciPCce(str + 0x70, 0x1F1, str + 0x7C);
        }
        *(u8*)((u8*)msg + 0x22) = 1;
    } else {
        OSReport(str + 0xA0, file, line);
        __VprintfThunk(msg, vlist);
        OSReport(lbl_805597DC);
    }

    if (gDebugConsoleHideDelay != 0) {
        OSAlarm* alarm = &gDebugConsoleHideAlarm;
        OSCancelAlarm(alarm);
        OSSetAlarm(alarm, (u64)gDebugConsoleHideDelay, (OSAlarmHandler)hideDebugConsole);
    }
}

extern s32 lbl_8055DDD4;
extern "C" f32 lbl_80560E40;
extern "C" f32 lbl_80560E3C;
  extern "C" s32 WPADiIsSpeakerEnabled(void*);
  extern "C" s32 sNandSlotLock;
  extern "C" s32 pfkGetSemaphore(s32);
  extern "C" s32 pfkReleaseSemaphore(s32);
  extern "C" s32 prfile2ReadBlocks(s32, s32, s32, s32, s32 *, s32);
extern "C" const char lbl_8031E764[];
extern "C" const char lbl_8031E740[];
namespace nw4hbm { namespace db { namespace detail { struct ConsoleHead; } s32 Console_GetTotalLines(detail::ConsoleHead *); } }
extern "C" void OSLockMutex(void*);
extern "C" void OSUnlockMutex(void*);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *, ...) __attribute__((noreturn));
extern "C" const char sConsoleSourceFile[];
extern "C" const char sConsoleNotNullMsg[];
extern "C" void recordRequestResult(void *, s32);

/* Sends an SD command via IOS ioctlv 7 (sync or async): builds a 0x40-byte command block plus a 6-entry ioctlv vector in the shared buffer, and when callback is set allocates an async request for sdCommandAsyncComplete and leaves it running; otherwise issues a synchronous ioctlv, copies the first response word to responseOut if provided, and frees the command block on the sync/error path. */ extern "C" s32 sdCommandIoctlv(s32 fd, s32 command, s32 type, s32 responseKind, s32 argument, s32 dataBuffer, s32 count, s32 blockSize, s32 writeFlag, s32 responseOut, s32 callback, s32 callbackArg) {
    /* RealName: SD_CommandIoctlv (sends an SD command via IOS ioctlv 7, sync or async)
     * Builds a 0x40-byte command block and a 6-entry ioctlv vector in the shared
     * lbl_8055DD80 buffer (request block + response buffer lbl_8055DD74). When callback
     * is non-zero, allocates a 0x1c-byte async request for sdCommandAsyncComplete and leaves it
     * running; otherwise issues a synchronous ioctlv and copies the first response word
     * to responseOut if provided. Frees the command block on the synchronous/error path. */
    const char *messages = sdCardMessages;
    s32 inCount, outCount, result;
    s32 *cmdBuf, *ioctlv;

    if (writeFlag != 0) {
        inCount = 2;
        outCount = 1;
    } else {
        inCount = 1;
        outCount = 2;
    }

    cmdBuf = (s32 *)iosAlloc(sdLibHeap, 0x40);
    if (cmdBuf == 0) {
        OSReport(messages + 0x15c, 0x40);
        result = -0x16;
        goto done;
    }

    cmdBuf[0] = command;
    cmdBuf[1] = type;
    cmdBuf[2] = responseKind;
    cmdBuf[3] = argument;
    cmdBuf[6] = dataBuffer;
    cmdBuf[4] = count;
    cmdBuf[5] = blockSize;
    cmdBuf[7] = 1;

    ioctlv = (s32 *)lbl_8055DD80;
    ioctlv[0] = (s32)cmdBuf;
    ioctlv = (s32 *)lbl_8055DD80;
    ioctlv[1] = 0x24;
    ioctlv = (s32 *)lbl_8055DD80;
    ioctlv[2] = dataBuffer;
    ioctlv = (s32 *)lbl_8055DD80;
    ioctlv[3] = count * blockSize;
    ioctlv = (s32 *)lbl_8055DD80;
    ioctlv[4] = (s32)lbl_8055DD74;
    ioctlv = (s32 *)lbl_8055DD80;
    ioctlv[5] = 0x10;

    if (callback != 0) {
        s32 *asyncReq = (s32 *)iosAlloc(sdLibHeap, 0x1c);
        if (asyncReq == 0) {
            OSReport(messages + 0x188);
            result = -0x16;
            goto done;
        }
        asyncReq[0] = callback;
        asyncReq[1] = callbackArg;
        asyncReq[5] = responseOut;
        asyncReq[3] = command;
        asyncReq[6] = (s32)cmdBuf;
        result = IOS_IoctlvAsync(fd, 7, inCount, outCount, lbl_8055DD80, (void *)sdCommandAsyncComplete, asyncReq);
        if (result != 0) {
            OSReport(messages + 0x19c, result);
        }
    } else {
        result = IOS_Ioctlv(fd, 7, inCount, outCount, lbl_8055DD80);
        if (result != 0) {
            OSReport(messages + 0x19c, result);
        } else if (responseOut != 0) {
            *(s32 *)responseOut = *(s32 *)lbl_8055DD74;
        }
    }

done:
    if (callback == 0 || result != 0) {
        if (cmdBuf != 0) {
            iosFree(sdLibHeap, cmdBuf);
        }
    }
    return result;
}

extern "C" s32 IOS_IoctlAsync(s32, s32, void *, s32, void *, s32, void *, void *);
#pragma push
#pragma use_lmw_stmw off
/*
 * Run one MMC/SD command on the card opened as "fd" through the SD module's
 * ioctl 7.  The command goes over in a 0x24-byte SDCmdBlock and the card's
 * 0x10-byte response comes back in the library's shared buffer lbl_8055DD74,
 * from where it is copied to the caller's "response" (four words).
 * Without "callback" this waits for IOS to finish the request; with one the
 * request is left running and sdCommandAsyncComplete copies the response out, calls
 * callback(callbackArg) and frees both blocks - so this frees the request
 * block itself only when the request never got going (no response, no
 * callback, or IOS refused it).  A command that moves data (the 0x19 write of
 * SDCard_writeBlocks) describes its buffer inside the block; the read path
 * uses the ioctlv twin sdCommandIoctlv instead, which hands the buffer to IOS as
 * its own vector.  sdLibHeap is the SD library's heap and sdCardMessages its
 * message strings.
 */
extern "C" s32 runSdCardCommand(s32 fd, s32 command, s32 type, s32 responseKind,
                                s32 argument, s32 buffer, s32 count, s32 blockSize,
                                s32 writeFlag, s32 response, s32 callback, s32 callbackArg) {
    const char *messages = sdCardMessages;
    s32 res;
    SDCmdBlock *cmd;
    SDCmdRequest *cb;

    cmd = (SDCmdBlock *)iosAlloc(sdLibHeap, 0x40);
    if (!cmd) {
        OSReport(messages + 0x15c, 0x40);
        res = -0x16;
        goto done;
    }
    cmd->command = command;
    cmd->type = type;
    cmd->responseKind = responseKind;
    cmd->argument = argument;
    cmd->buffer = buffer;
    cmd->count = count;
    cmd->blockSize = blockSize;
    cmd->writeFlag = writeFlag;
    if (response) {
        if (callback) {
            cb = (SDCmdRequest *)iosAlloc(sdLibHeap, 0x1c);
            if (!cb) {
                OSReport(messages + 0x188);
                res = -0x16;
                goto done;
            }
            cb->callback = callback;
            cb->callbackArg = callbackArg;
            cb->response = response;
            cb->command = command;
            cb->flag10 = 1;
            cb->cmd = cmd;
            res = IOS_IoctlAsync(fd, 7, cmd, 0x24, lbl_8055DD74, 0x10, (void *)sdCommandAsyncComplete, cb);
            if (res) {
                OSReport(messages + 0x1c4, res);
                res = (s32)0xc1000000;
            }
        } else {
            res = IOS_Ioctl(fd, 7, cmd, 0x24, lbl_8055DD74, 0x10);
            if (res) {
                if ((u32)command == SD_CMD_SEND_CSD) res = 0;
                else OSReport(messages + 0x1e8, res, res, cmd);
            } else {
                ((s32 *)response)[0] = ((s32 *)lbl_8055DD74)[0];
                ((s32 *)response)[1] = ((s32 *)lbl_8055DD74)[1];
                ((s32 *)response)[2] = ((s32 *)lbl_8055DD74)[2];
                ((s32 *)response)[3] = ((s32 *)lbl_8055DD74)[3];
            }
        }
    } else {
        OSReport(messages + 0x218);
        res = (s32)0xc1000000;
    }
done:
    if ((!response || !callback || res) && cmd) iosFree(sdLibHeap, cmd);
    return res;
}
#pragma pop

/* setupSdCard - synchronous twin of sdCommandAsyncComplete case 4 ("card status /
 * insertion check"): issues IOS SD ioctl 4 on "device" (whose IOS handle is at
 * +0x00), serialized with sdCardMutex and the sdCardBusy one-request flag. On
 * success stores the 4-byte card status word at device+0x10, sets sdCardStatus
 * to 0x10000 (card set up) and the device state at +0x24 to 2. On failure it
 * clears device+0x10 and reports either the SDHC-specific message or a generic
 * one carrying the result (0xC1000020 = SDHC card inserted but not supported).
 * Returns the ioctl status, or 0xC1000000 (IPC_E_FAIL) when the SD library was
 * never initialised or another request is already on the card. */
extern "C" s32 setupSdCard(void *device) {
    const char *logStrings = sdCardMessages;
    s32 ioctlStatus;

    if (sdLibHeap < 0) {
        ioctlStatus = (s32)0xC1000000;
    } else {
        OSLockMutex(sdCardMutex);
        if (sdCardBusy != 0) {
            OSUnlockMutex(sdCardMutex);
            ioctlStatus = (s32)0xC1000000;
        } else {
            sdCardBusy = 1;
            OSUnlockMutex(sdCardMutex);
            ioctlStatus = IOS_Ioctl(*(s32 *)device, 4, 0, 0, sdIoctlBuffer, 4);
            if (ioctlStatus != 0) {
                if ((u32)(ioctlStatus + 0x3F000000) == 0x20)
                    OSReport(logStrings + 0x240);
                else
                    OSReport(logStrings + 0x26C, ioctlStatus);
                *(u32 *)((u8 *)device + 0x10) = 0;
                sdCardBusy = 0;
            } else {
                *(u32 *)((u8 *)device + 0x10) = *sdIoctlBuffer;
                sdCardStatus = 0x10000;
                *(u32 *)((u8 *)device + 0x24) = 2;
                sdCardBusy = 0;
            }
        }
    }

    if (ioctlStatus != 0)
        OSReport(logStrings + 0x290, ioctlStatus);
    return ioctlStatus;
}

extern "C" s32 vfPathCmpTailSFN(void *, void *);
#pragma scheduling on
extern "C" s32 VFiPFENT_searchEmptyTailSFN(void *arg0, u32 firstIndex, void *templateArg, s32 *bitmap);

extern "C" void VFiPFSTR_ToUpperNStr(s32 srcStr, u16 maxChars, u8 *dst);

