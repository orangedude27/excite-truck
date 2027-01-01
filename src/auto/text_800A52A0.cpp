  #include <types.h>
#include "revolution/OS/OSFastCast.h"
extern "C" {
__declspec(section ".sdata") extern u8 sPathColon[];
/* 12.20 fixed-point multiply. */
 static inline s32 fn_800C0E7C_fxmul(s32 a, s32 b) {
     return (s32)(((s64)a * b) >> 20);
 }
/* Scale `v` by the 12.20 ramp factor `tbl[idx]`: the ramp-step multiply, named after
 * applyRampScalePair (0x800BD710) whose odd/even step pairs index the table doubled. */
static inline s32 fn_800BD710_scale(s32 v, s32 *tbl, s32 idx) {
    return fn_800C0E7C_fxmul(v, tbl[idx]);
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
struct Fn800BD710Tbl {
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
struct Fn800BD710Obj {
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
extern "C" s32 fn_800A9DC0(void *object, void *iterator, s32 arg2, s32 arg3, s32 arg4, s32 *arg5) {
 register u32 attr;
 register u8 *it=(u8 *)iterator;
 u8 flags=it[0x57];
 u8 name[16], buf[13];
 u32 sum,next,word;
 u16 i;
 u32 b,a;
 s32 len;
 u16 hiSwap, loSwap;
 u8 *d0,*d1,*d2,*d3,*d4;
 if (((s32 (*)(u8 *,u8 *,s32,s32,u32,s32,s32 *))VFiPFDIR_CheckEntry)((u8 *)object,it+0x4c,arg2,flags,arg3,arg4,arg5)==1) {
  if ((flags&15)==15) {
   if (VFiPFENT_LoadLFNEntryFieldsFromBuf(object,it+0x4c)) { ((u8 *)object)[0x20a]=0; { u16 __repair_narrow = 0; *(u16 *)object = __repair_narrow; } }
  } else { ((u8 *)object)[0x20a]=0; *(u16 *)object=0; }
  return -1;
 }
 if (!((u8 *)object)[0x20a] && (it[0x58]&0x18)) {
  VFiPFPATH_getLongNameformShortName((void *)((u32)object+0x20e),name,it[0x58]);
  len=((s32 (*)(s16 *,s32))VFiPFPATH_transformInUnicode)((s16 *)object,(s32)name);
  ((u8 *)object)[0x20a]=len/13+(len%13!=0);
  VFiPFFAT_FormatShortNameField(buf,&((u8 *)object)[0x20e],0);
  sum=0;
  for (i=0;i<11;i++) { next=((sum&0xfe)>>1)+((sum&1)?0x80:0)+buf[i]; sum=next&0xff; }
  ((u8 *)object)[0x20c]=sum;
  ((u8 *)object)[0x20b]=1;
 }
 d0=(u8 *)object+0x21e;
 d1=(u8 *)object+0x220;
 d2=(u8 *)object+0x222;
 d3=(u8 *)object+0x224;
 d4=(u8 *)object+0x226;
 attr=it[0x57];
 ((u8 *)object)[0x21c]=(u8)attr;
 if (attr & 0x10) attr = 0x10; else attr = 0;
 ((u8 *)object)[0x21b]=it[0x58]; ((u8 *)object)[0x21d]=it[0x59];
 __sthbrx(*(u16 *)(it+0x5a),d0,0);
 __sthbrx(*(u16 *)(it+0x5c),d1,0);
 __sthbrx(*(u16 *)(it+0x5e),d2,0);
 __sthbrx(*(u16 *)(it+0x62),d3,0);
 __sthbrx(*(u16 *)(it+0x64),d4,0);
 word=*(u32 *)(it+0x68);
 *(u32 *)((u8 *)object+0x228)=(word>>24)|((word>>8)&0xff00)|((word&0xff00)<<8)|(word<<24);
 b=*(u16 *)(it+0x66); a=*(u16 *)(it+0x60);
 hiSwap = (u16)((a>>8)|((a&255)<<8));
 loSwap = (u16)((b>>8)|((b&255)<<8));
 *(u32 *)((u8 *)object+0x234)=((u32)hiSwap<<16)|loSwap;
 *(u32 *)((u8 *)object+0x238)=*(u32 *)(it+0x44);
 *(u16 *)((u8 *)object+0x23c)=*(u16 *)(it+0x48);
 if (attr != 0 && !*(u32 *)((u8 *)object+0x234)) *(u32 *)((u8 *)object+0x234)=1;
 return 0;
}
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
extern "C" u8 lbl_803038D8[];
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
extern "C" s32 VFiPFPATH_SplitDriveAndName(s32, s32, s32, s32);
extern "C" u16 VFiPFSTR_StrNumChar(s32, s32);
extern "C" s32 VFiPFSTR_StrNCmp(s32, const void*, s32, s32, s32);
extern "C" void VFiPFSTR_ToUpperNStr(s32, u16, u8*);
extern "C" s32 getDefaultVolume(void);
extern "C" void *getVolumeByLetter(s8);
extern "C" s32 sColonChar;

/* Tail-call entry point to resourceManagerInit (which zeroes the 0xA2C-byte
 * resource-manager state buffer); initVfSystem calls it to bring up the manager. */
extern "C" int initResourceManager(int flags, int unused) {
    return resourceManagerInit();
}

extern "C" s32 getDeviceValue(void *);
extern "C" s32 VFipdm_device_read(void *, s32, u32, s32, s32, s32);
extern "C" s32 sendDeviceRequest(void *, s32 = 0);
extern "C" s32 processDeviceRequest(void *, s32);
extern "C" s32 acquireResourceSlot(void *, s32 *);
#pragma dont_inline on
/* Load a resource record from loader into outRecord and return the loader's status code. */
/* Load a resource record through the VF drive loader's callback and return its status code. */ extern "C" s32 vfLoadResource(void *loader, s32 *outRecord) {
    s32 result;
    *outRecord = 0;
    result = acquireResourceSlot(loader, outRecord);
    return result & ((-result | result) >> 31);
}

/* Wrapper: forward a resource handle to releaseResourceSlot, which validates and releases its slot; nonzero means failure. */
/* Forward a resource handle to releaseResourceSlot, which validates and releases the slot; nonzero means failure. */ extern "C" s32 releaseResourceSlotThunk(s32 handle) {
    return releaseResourceSlot((void *)handle);
}
/* Register a handle for loader with the given parameter, store it through outHandle, and return the status code. */
/* Acquire a VF device-request slot for the drive and return the request handle/status. */ extern "C" s32 vfAcquireDeviceRequest(void *loader, s32 param, s32 *outHandle) {
    s32 result;
    *outHandle = 0;
    result = acquireDeviceRequestSlot(loader, param, outHandle);
    return result & ((-result | result) >> 31);
}

#pragma dont_inline on
/* Release a request slot (freeResourceSlot) and normalize its status to 0/nonzero by masking it with its own sign. */ extern "C" s32 releaseCacheHandle(s32 handle) {
    /* Release a cache handle: clear its in-use flag and decrement the global
       in-use count, then pass back the zero status from that operation. */
    s32 status = freeResourceSlot((s32 *)handle);
    return status & ((-status | status) >> 31);
}
#pragma dont_inline reset

#pragma dont_inline reset

#pragma opt_common_subs off
/* Derive the FAT geometry from the boot-sector fields the mount parser has
 * already collected into the volume: log2 of the sector and cluster sizes,
 * the root directory's sector count, the first data sector, the cluster count
 * and the FAT type (0 = FAT12 below 4085 clusters, 1 = FAT16 below 65525,
 * 2 = FAT32).  For FAT12/16 the root directory's first sector is stored too;
 * FAT32 leaves it 0 for the parser to fill from the root cluster. */
extern "C" s32 vfComputeFatGeometry(void *volume) {
    struct BootState {
        u16 bytesPerSector;       /* +0x00 BPB 0x0B */
        u16 reservedSectors;      /* +0x02 BPB 0x0E */
        u16 rootDirEntries;       /* +0x04 BPB 0x11 */
        u8 sectorsPerCluster;     /* +0x06 BPB 0x0D */
        u8 fatCount;              /* +0x07 BPB 0x10 */
        u32 totalSectors;         /* +0x08 BPB 0x13, or the FAT32 0x20 field */
        u32 sectorsPerFat;        /* +0x0C BPB 0x16, or the FAT32 0x24 field */
        u8 pad10[0xC];
        s32 fatType;              /* +0x1C 0 = FAT12, 1 = FAT16, 2 = FAT32 */
        volatile u8 sectorShift;  /* +0x20 log2 of bytesPerSector */
        volatile u8 clusterShift; /* +0x21 log2 of sectorsPerCluster */
        u8 pad22[2];
        s16 rootDirSectors;       /* +0x24 ceil(rootDirEntries * 32 / bytesPerSector) */
        u8 pad26[6];
        s32 rootDirFirstSector;   /* +0x2C VF_VOL_ROOT_DIR_FIRST_SECTOR; 0 for FAT32 */
        s32 firstDataSector;      /* +0x30 reserved + root dir + every FAT copy */
        u32 clusterCount;         /* +0x34 (totalSectors - firstDataSector) / sectorsPerCluster */
    };
    BootState *vol = (BootState *)volume;
    u32 scan = vol->bytesPerSector;
    vol->sectorShift = 0;
    while (((scan = (scan >> 1) & 0x7FFF) != 0)) {
        vol->sectorShift++;
    }
    scan = vol->sectorsPerCluster;
    vol->clusterShift = 0;
    while (((scan = (scan >> 1) & 0x7FFF) != 0)) {
        vol->clusterShift++;
    }
    s32 rootDirSectors = ((vol->bytesPerSector + (vol->rootDirEntries << 5)) - 1) >> vol->sectorShift;
    s32 base = (u16)rootDirSectors + vol->reservedSectors;
    vol->rootDirSectors = (s16)rootDirSectors;
    s32 scaled = vol->fatCount * vol->sectorsPerFat;
    s32 total = (vol->fatCount * vol->sectorsPerFat) + ((u16)rootDirSectors + vol->reservedSectors);
    vol->firstDataSector = total;
    u32 clusterCount = ((u32)vol->totalSectors - ((vol->fatCount * vol->sectorsPerFat) + base)) >> vol->clusterShift;
    vol->clusterCount = clusterCount;
    if (clusterCount < 0xFF5) { /* FAT12: fewer than 4085 clusters */
        vol->fatType = 0;
        vol->rootDirFirstSector = vol->reservedSectors + (vol->fatCount * vol->sectorsPerFat);
    } else if (clusterCount < 0xFFF5) { /* FAT16: fewer than 65525 clusters */
        vol->fatType = 1;
        vol->rootDirFirstSector = vol->reservedSectors + (vol->fatCount * vol->sectorsPerFat);
    } else { /* FAT32: the parser fills the root sector in from the root cluster */
        vol->fatType = 2;
        vol->rootDirFirstSector = 0;
    }
}
#pragma opt_common_subs reset
extern "C" s32 vfComputeFatGeometry(void *);
extern "C" s32 isValidBootSector(void *);
#define VF_BPB_LE16(b, off, aoff) ((((u32)((b) + (off))) & 1) ? (u16)((b)[off] | ((b)[(off) + 1] << 8)) : (u16)(((*(u16 *)((b) + (aoff)) >> 8) & 0xFF) | ((*(u16 *)((b) + (aoff)) & 0xFF) << 8)))
#define VF_BPB_LE32(p) ((*(u32 *)(p) >> 24) | ((*(u32 *)(p) >> 8) & 0xFF00) | ((*(u32 *)(p) << 8) & 0xFF0000) | (*(u32 *)(p) << 24))
#pragma use_lmw_stmw off
/* Parse the boot sector's BPB into the volume block (sector/FAT sizes, root entries, media, ext flags), compute FAT geometry, and reject mismatched FAT12/16/32 fields (err 3 = bad boot sector, 4 = bad BPB); returns 0 on success. */ extern "C" s32 vfParseBootSector(void *arg0, void *arg1)
{
  u32 totSec16;
  s32 err = 0;
  u8 *buf = (u8 *)arg1;
  u8 *vol = (u8 *)arg0;
  u32 fatSz16;
  u32 fsVer;
  u16 extFlags;

  if (isValidBootSector(buf) == 0) {
    err = 3;
  } else {
    *(u16 *)(vol + 0x00) = VF_BPB_LE16(buf, 0x0B, 0x0C);
    *(u8 *)(vol + 0x06) = buf[0x0D];
    *(u16 *)(vol + 0x02) = VF_BPB_LE16(buf, 0x0E, 0x0E);
    *(u8 *)(vol + 0x07) = buf[0x10];
    *(u16 *)(vol + 0x04) = VF_BPB_LE16(buf, 0x11, 0x12);
    *(u8 *)(vol + 0x1A) = buf[0x15];
    totSec16 = VF_BPB_LE16(buf, 0x13, 0x14);
    *(u32 *)(vol + 0x08) = (totSec16 == 0) ? VF_BPB_LE32(buf + 0x20) : totSec16;
    fatSz16 = VF_BPB_LE16(buf, 0x16, 0x16);
    *(u32 *)(vol + 0x0C) = (fatSz16 == 0) ? VF_BPB_LE32(buf + 0x24) : fatSz16;
    vfComputeFatGeometry(vol);
    switch (*(s32 *)(vol + 0x1C)) {
    case 0:
    case 1:
      if (fatSz16 == 0) {
        err = 4;
      }
      break;
    case 2:
      if (totSec16 != 0 || fatSz16 != 0) {
        err = 4;
      }
      fsVer = VF_BPB_LE16(buf, 0x2A, 0x2A);
      *(u16 *)(vol + 0x18) = VF_BPB_LE16(buf, 0x28, 0x28);
      *(u32 *)(vol + 0x10) = VF_BPB_LE32(buf + 0x2C);
      *(u16 *)(vol + 0x14) = VF_BPB_LE16(buf, 0x30, 0x30);
      *(u16 *)(vol + 0x16) = VF_BPB_LE16(buf, 0x32, 0x32);
      *(u32 *)(vol + 0x2C) = *(u32 *)(vol + 0x30) + ((*(u32 *)(vol + 0x10) - 2) << *(u8 *)(vol + 0x21));
      if (fsVer != 0) {
        err = 4;
      }
      break;
    default:
      err = 4;
      break;
    }
    extFlags = *(u16 *)(vol + 0x18);
    if (extFlags & 0x80) {
      *(u8 *)(vol + 0x22) = 1;
      *(u32 *)(vol + 0x28) = *(u16 *)(vol + 0x02) + (extFlags & 7) * *(u32 *)(vol + 0x0C);
    } else {
      *(u8 *)(vol + 0x22) = *(u8 *)(vol + 0x07);
      *(u32 *)(vol + 0x28) = *(u16 *)(vol + 0x02);
    }
  }
  return err;
}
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

/* VFiPFFSInfo_ReadFreeClusters: take a FAT32 volume's free-cluster counts (sector
 * offsets 0x1E8 freeClusters and 0x1EC nextFree) out of the FSInfo sector the
 * mount (VFiPFMountVolume) has just read into `fsInfo`.
 *
 * All three signatures of the sector have to be there.  Even then the two
 * counts stay -1 - the "unknown" the mount starts from - unless they are
 * cluster numbers the volume's heap can hold, 2 .. clusters + 1; a sector that
 * is not an FSInfo one simply leaves them unknown.  Always returns 0.
 */
extern "C" s32 VFiPFFSInfo_ReadFreeClusters(void *volume, void *fsInfo, u32 *outFreeClusters, u32 *outNextFree) {
    u32 sig1, sig2, trailer;      /* the sector's three signatures, host order */
    u32 freeClusters, nextFree;   /* 0x1E8 and 0x1EC, likewise */

    *outFreeClusters = -1;
    *outNextFree = -1;

    sig1 = *(u32 *)((u8 *)fsInfo + 0x00);
    sig1 = VF_SWAP32(sig1);
    if (sig1 == VF_FSINFO_SIG1) {
        sig2 = *(u32 *)((u8 *)fsInfo + 0x1E4);
        sig2 = VF_SWAP32(sig2);
        if (sig2 == VF_FSINFO_SIG2) {
            trailer = *(u32 *)((u8 *)fsInfo + 0x1FC);
            trailer = VF_SWAP32(trailer);
            if (trailer == VF_FSINFO_TRAILER) {
                freeClusters = *(u32 *)((u8 *)fsInfo + 0x1E8);
                nextFree = *(u32 *)((u8 *)fsInfo + 0x1EC);
                freeClusters = VF_SWAP32(freeClusters);
                nextFree = VF_SWAP32(nextFree);
                if (freeClusters >= VF_FAT_FIRST_CLUSTER &&
                    freeClusters < (u32)(VF_VOL_CLUSTER_COUNT(volume) + VF_FAT_FIRST_CLUSTER))
                    *outFreeClusters = freeClusters;
                if (nextFree >= VF_FAT_FIRST_CLUSTER &&
                    nextFree < (u32)(VF_VOL_CLUSTER_COUNT(volume) + VF_FAT_FIRST_CLUSTER))
                    *outNextFree = nextFree;
            }
        }
    }
    return 0;
}

extern "C" s32 installDeviceCallbacks(void *, void **, void **);
extern "C" s32 prepareDevice(void *);
extern "C" void mediaPresentCallback(u32);
extern "C" void mediaGoneCallback(u32);
extern "C" s32 VFipdm_disk_convert_sector_into_block(void *ctx, s32 sector, s32 count, u32 sectorSize, s32 *outBlock, s32 *outCount) {
    /* Converts sector/count to block/count for sector sizes != 512.
       For >512 it scales by sectorSize/512 (powers of two up to 8), for <512 it returns error 4. */
    u32 shift;
    s32 result = 0;

    *outBlock = sector;
    *outCount = count;
    if (sectorSize > 0x200) {
        shift = (sectorSize >> 9) & 0x7F;
        if (shift == 2)
            *outBlock <<= 1;
        else if (shift == 4)
            *outBlock <<= 2;
        else if (shift == 8)
            *outBlock <<= 3;

        if (shift == 2)
            *outCount <<= 1;
        else if (shift == 4)
            *outCount <<= 2;
        else if (shift == 8)
            *outCount <<= 3;
    } else if (sectorSize < 0x200) {
        result = 4;
    }
    return result;
}

/* Convert block-based I/O values to 512-byte sector units for the given block size.
   Returns 0 on success, or 4 if blockSize is smaller than 512 bytes. */
extern "C" s32 VFipdm_disk_convert_block_into_sector(void *device, u32 block, u32 count, u32 blockSize, u32 *outSector, u32 *outCount) {
    u32 shift;
    s32 result = 0;

    *outSector = block;
    *outCount = count;
    if (blockSize > 0x200) {
        shift = (blockSize >> 9) & 0x7F;
        if (shift == 2)
            *outSector >>= 1;
        else if (shift == 4)
            *outSector >>= 2;
        else if (shift == 8)
            *outSector >>= 3;

        if (shift == 2)
            *outCount >>= 1;
        else if (shift == 4)
            *outCount >>= 2;
        else if (shift == 8)
            *outCount >>= 3;
    } else if (blockSize < 0x200) {
        result = 4;
    }
    return result;
}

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
/* Initialize the global resource-manager state: zero its 0xA2C-byte state
 * buffer resourceManagerState with a memset-style clear, then report success. */
/* Initialize the resource manager: zero its 0xA2C-byte state buffer and report success. */ extern "C" int resourceManagerInit(void) {
    vfMemset((const char *)&resourceManagerState, 0, 0xA2C);
    return 0;
}

/* Find a free 0x3C-byte slot (max 26, live count u16 at resourceManagerState+2), load an 8-byte resource via the loader's slot-0 callback into resourceLoadBuffer, copy it into the record, init the record's embedded semaphore spec {1,1,&sem at +0x30}, store the handle at +0x14, set the in-use flag and return the record. */ extern "C" s32 acquireResourceSlot(void *loader, s32 *outRecord) {
    u16 slotIndex;
    u32 pairIndex;
    u8 *loadedResource;
    u8 *slot;
    u8 *record;
    u32 semSpec[3];
    s32 semaphore;

    /* Find a free 0x3C-byte slot (count at resourceManagerState+2, max 0x1A), load resource, allocate/init record, mark used, and return it. */
    *outRecord = 0;
    if (*(u16 *)(resourceManagerState + 2) >= 0x1A) {
        return 8;
    }

    slotIndex = 0;
    for (pairIndex = 0; pairIndex < 13; pairIndex++) {
        if ((*(u32 *)(resourceManagerState + (u32)slotIndex * 0x3C + 4) & 1) == 0) {
            break;
        }
        slotIndex++;
        if ((*(u32 *)(resourceManagerState + (u32)slotIndex * 0x3C + 4) & 1) == 0) {
            break;
        }
        slotIndex++;
    }

    if (slotIndex >= 0x1A) {
        return 8;
    }

    loadedResource = resourceLoadBuffer + (u32)slotIndex * 8;
    ((s32 (*)(void *, s32))(*(u32 *)loader))(
        loadedResource, *(s32 *)((u8 *)loader + 4));

    slot = resourceManagerState + (u32)slotIndex * 0x3C;
    record = slot + 4;
    *(u32 *)(slot + 8) = *(u32 *)loadedResource;
    *(u32 *)(slot + 0xC) = *(u32 *)(loadedResource + 4);
    semSpec[0] = 1;
    semSpec[1] = 1;
    semSpec[2] = (u32)(record + 0x30);

    semaphore = pfkCreateSemaphore(semSpec);
    if (semaphore == 0) {
        return 0x13;
    }

    *(u32 *)(record + 0x14) = semaphore;
    *(u32 *)record |= 1;
    *(u16 *)(resourceManagerState + 2) += 1;
    *outRecord = (s32)record;
    return 0;
}

extern "C" s32 pfkDeleteSemaphore(s32);
extern "C" s32 releaseResourceSlot(void *slotEntry) {
    /* Validate and release a slot entry: return error codes if busy fields are set or pfkDeleteSemaphore fails, else clear in-use flag and decrement global count at resourceManagerState+2. */
    volatile u32 *slotFlags = (volatile u32 *)slotEntry;
    if (*(s16 *)((u8 *)slotEntry + 0xC) != 0) return 0x10;
    if (*(s16 *)((u8 *)slotEntry + 0xE) != 0) return 0x11;
    if (pfkDeleteSemaphore(*(s32 *)((u8 *)slotEntry + 0x14)) != 0) return 0x13;
    *slotFlags &= ~1;
    *(volatile u16 *)((u8 *)&resourceManagerState + 2) -= 1;
    return 0;
}

#pragma dont_inline on
/* Bind a request to a device object (its +0x2C request field) and report success. */
/* VFiPF helper: store a request pointer in the device's +0x2C request field and return 0 for success. */ extern "C" s32 bindRequestToDevice(void *device, s32 request) {
    *(s32 *)((char *)device + 0x2C) = request;
    return 0;
}
#pragma dont_inline reset

#pragma dont_inline on
/* Copy the device driver's five-word info record (device+0x18..+0x28) into the caller's VFiPFDeviceInfo; volatile reads and declaration order are kept because the match depends on them. */ extern "C" s32 copyDriverInfoRecord(s32 deviceRec, void *pInfo) {
    /* Copy the device driver's five-word info record into *info (VFiPFDeviceInfo):
     * word0/word1/word2, then flags and the value handed back to the device.
     * Volatile loads keep the word order; declaration order fixes the registers. */
    u32 word1; u32 word0;
    word0 = *(volatile u32 *)((u8 *)deviceRec + 0x18);
    word1 = *(volatile u32 *)((u8 *)deviceRec + 0x1C);
    *(u32 *)((u8 *)pInfo + 0x0) = word0;
    *(u32 *)((u8 *)pInfo + 0x4) = word1;
    u32 flags; u32 word2;
    word2 = *(volatile u32 *)((u8 *)deviceRec + 0x20);
    flags = *(volatile u32 *)((u8 *)deviceRec + 0x24);
    *(u32 *)((u8 *)pInfo + 0x8) = word2;
    *(u32 *)((u8 *)pInfo + 0xC) = flags;
    u32 value = *(volatile u32 *)((u8 *)deviceRec + 0x28);
    *(u32 *)((u8 *)pInfo + 0x10) = value;
    return 0;
}
#pragma dont_inline reset

/* Read the 16-bit field at offset 0x20 of the object into *outValue and return success (0). */
/* Return the 16-bit geometry field (low half of info word 2) at offset 0x20 of the device record through *outValue; success is 0. */ extern "C" s32 getDeviceGeometry(void *object, u16 *outValue) {
    *outValue = *(u16 *)((char *)object + 0x20);
    return 0;
}

#pragma dont_inline on
/* Step a pending device operation: at step 0, run the operation's target device handler
   (vtable slot 0 of the object at +4) under the operation's semaphore (+0x14), recording a
   nonzero result at +0x2C; return 0x14 on semaphore error, 0x15 on handler failure, else
   advance the step counter (+0xC) and return 0. Called by prepareDevice. */
extern "C" s32 stepOperation(void *operation) {
    s16 step = *(s16 *)((u8 *)operation + 0xC);
    s32 status;
    void *target;

    if (step == 0) {
        if (pfkGetSemaphore(*(s32 *)((u8 *)operation + 0x14)) != 0) return 0x14;

        target = *(void **)((u8 *)operation + 4);
        status = ((s32 (*)(void *, void *))(*(u32 **)target))(operation, target);

        if (pfkReleaseSemaphore(*(s32 *)((u8 *)operation + 0x14)) != 0) return 0x14;
        if (status != 0) {
            recordRequestResult((void *)*(s32 *)((u8 *)operation + 0x2C), status);
            return 0x15;
        }
    }

    *(s16 *)((u8 *)operation + 0xC) += 1;
    return 0;
}
#pragma dont_inline reset

/* Advance step 0 of this async device operation: take its semaphore, run the target device's operation slots +0x08 and +0x1C, store any error in the bound request (0x15) or fail with 0x14 when the semaphore is bad, refresh the busy flag from +0x24 bit 0, then advance the step. */ extern "C" s32 advanceDeviceOperation(void *operation) {
    /* Advance async operation in state 0: run callbacks, handle errors, update flags/state. */
    s16 step = *(s16 *)((u8 *)operation + 0xE);
    s32 result;

    if (step == 0) {
        if (pfkGetSemaphore(*(s32 *)((u8 *)operation + 0x14)) != 0)
            return 0x14;

        result = ((s32 (*)(void *, void *))(*(u32 **)((u8 *)*(void **)((u8 *)operation + 4) + 8)))(operation, *(void **)((u8 *)operation + 4));
        if (result != 0) {
            if (pfkReleaseSemaphore(*(s32 *)((u8 *)operation + 0x14)) != 0)
                return 0x14;
            recordRequestResult(*(void **)((u8 *)operation + 0x2C), result);
            return 0x15;
        }

        result = ((s32 (*)(void *, void *))(*(u32 **)((u8 *)*(void **)((u8 *)operation + 4) + 0x1C)))(operation, (u8 *)operation + 0x18);
        if (pfkReleaseSemaphore(*(s32 *)((u8 *)operation + 0x14)) != 0)
            return 0x14;
        if (result != 0) {
            recordRequestResult(*(void **)((u8 *)operation + 0x2C), result);
            return 0x15;
        }

        if (*(u32 *)((u8 *)operation + 0x24) & 1)
            *(u32 *)operation |= 2;
        else
            *(u32 *)operation &= 0xFFFFFFFD;
    }

    *(s16 *)((u8 *)operation + 0xE) += 1;
    return 0;
}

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
/* Run operation slot 0x10 of the device this one drives: take its semaphore, call the
 * operation with the caller's scalar, give the semaphore back, and if the operation
 * failed leave its error in the request being served and report VF_OP_ERROR so the
 * caller goes and reads that error. */
extern "C" s32 runDeviceOperation(void *device, s32 param) {
    s32 result;
    void *target;
    if (VFSemaphoreWait(VF_DEV_SEMAPHORE(device)) != 0) return VF_OP_NO_SEMAPHORE;
    target = VF_DEV_TARGET(device);
    result = ((s32 (*)(void *, s32, void *))(*(u32 **)((u8 *)target + 0x10)))(device, param, target);
    if (VFSemaphoreSignal(VF_DEV_SEMAPHORE(device)) != 0) return VF_OP_NO_SEMAPHORE;
    if (result != 0) {
        recordRequestResult(VF_DEV_REQUEST(device), result);
        return VF_OP_ERROR;
    }
    return 0;
}
#pragma dont_inline reset

/* Move `sectorCount` sectors of `sectorSize` bytes at `sector` between the
 * device and `buffer`: translate the sector range to device blocks, run the
 * device's transfer callback (vtable +0x14) under its semaphore, translate the
 * transferred block count back to sectors, and report I/O errors through the
 * device request. */
extern "C" s32 VFipdm_disk_transferSectors(void *device, s32 buffer, s32 sector, s32 sectorCount, s32 sectorSize, s32 *ioCount) {
    s32 block;
    s32 blockCount;
    s32 outSector;
    s32 result;
    s32 (*convert)(void *, s32, s32, s32, s32 *, s32 *);
    s32 (*convert_back)(void *, s32, s32, s32, s32 *, s32 *);
    s32 (*callback)(void *, s32, s32, s32, s32 *);

    convert = (s32 (*)(void *, s32, s32, s32, s32 *, s32 *))VFipdm_disk_convert_sector_into_block;
    result = convert(device, sector, sectorCount, sectorSize, &block, &blockCount);
    if (result != 0)
        return result;
    if (pfkGetSemaphore(*(s32 *)((u8 *)device + 0x14)) != 0)
        return 0x14;
    callback = *(s32 (**)(void *, s32, s32, s32, s32 *))((u8 *)*(void **)((u8 *)device + 4) + 0x14);
    result = callback(device, buffer, block, blockCount, ioCount);
    if (pfkReleaseSemaphore(*(s32 *)((u8 *)device + 0x14)) != 0)
        return 0x14;
    convert_back = (s32 (*)(void *, s32, s32, s32, s32 *, s32 *))VFipdm_disk_convert_block_into_sector;
    convert_back(device, block, *ioCount, sectorSize, &outSector, ioCount);
    if (result != 0) {
        recordRequestResult((void *)*(s32 *)((u8 *)device + 0x2C), result);
        return 0x15;
    }
    return 0;
}

/* Transfer `sectorCount` sectors of `sectorSize` bytes at `sector` between the
 * device and `buffer`: translate the sector range to device blocks, run the
 * device's disk callback (vtable +0x18) under its semaphore, translate the
 * transferred block count back to sectors, and report I/O errors through the
 * device request. */
extern "C" s32 vfipdmDiskTransfer(void *device, s32 buffer, s32 sector, s32 sectorCount, s32 sectorSize, s32 *ioCount) {
    s32 block;
    s32 blockCount;
    s32 outSector;
    s32 result;
    s32 (*convert)(void *, s32, s32, s32, s32 *, s32 *);
    s32 (*convert_back)(void *, s32, s32, s32, s32 *, s32 *);
    s32 (*callback)(void *, s32, s32, s32, s32 *);

    convert = (s32 (*)(void *, s32, s32, s32, s32 *, s32 *))VFipdm_disk_convert_sector_into_block;
    result = convert(device, sector, sectorCount, sectorSize, &block, &blockCount);
    if (result != 0)
        return result;
    if (VFSemaphoreWait(VF_DEV_SEMAPHORE(device)) != 0)
        return VF_OP_NO_SEMAPHORE;
    callback = *(s32 (**)(void *, s32, s32, s32, s32 *))((u8 *)VF_DEV_TARGET(device) + 0x18);
    result = callback(device, buffer, block, blockCount, ioCount);
    if (VFSemaphoreSignal(VF_DEV_SEMAPHORE(device)) != 0)
        return VF_OP_NO_SEMAPHORE;
    convert_back = (s32 (*)(void *, s32, s32, s32, s32 *, s32 *))VFipdm_disk_convert_block_into_sector;
    convert_back(device, block, *ioCount, sectorSize, &outSector, ioCount);
    if (result != 0) {
        recordRequestResult(VF_DEV_REQUEST(device), result);
        return VF_OP_ERROR;
    }
    return 0;
}

// Matched by preserving the unsigned arg1 comparison while using the existing s32 signature.
extern "C" s32 stepDeviceRequest(void *request, s32 finalize) {
    /* Step a pending device request: while it is active (state 1), run its
       callback under the device semaphore at +0x14; a nonzero callback result
       is recorded into the object at +0x2C (via recordRequestResult) and returned as
       0x15, and a semaphore error returns 0x14. State 0 (idle) returns 0xE.
       Otherwise the state counter drops when the operation completed
       (result == 0) or when finalize (== 1) asks for it. */
    s16 state = *(s16 *)((u8 *)request + 0xE);
    s32 result = 0;
    void *device;
    if (state == 1) {
        if (pfkGetSemaphore(*(s32 *)((u8 *)request + 0x14)) != 0) return 0x14;
        device = *(void **)((u8 *)request + 4);
        result = ((s32 (*)(void *, void *))(*(u32 **)((u8 *)device + 0xC)))(request, device);
        if (pfkReleaseSemaphore(*(s32 *)((u8 *)request + 0x14)) != 0) return 0x14;
        if (result != 0) {
            recordRequestResult(*(void **)((u8 *)request + 0x2C), result);
            result = 0x15;
        }
    } else if (state == 0) return 0xE;
    if (result == 0 || (u32)finalize == 1) *(s16 *)((u8 *)request + 0xE) -= 1;
    return result;
}

/* Steps a pending device operation: when active (state 1) runs the device callback under the semaphore, records a nonzero result, returns 0x15 if failed or 0x14 on semaphore error; returns 0xD when idle (state 0), otherwise decrements the state counter. */
/* Step one iteration of a pending device request: when active (state 1), run the device handler under the request's semaphore and record a nonzero result; return 0x15 on failure, 0x14 on semaphore error, 0xD when idle, otherwise decrement the state countdown. */ extern "C" s32 stepRequest(void *request) {
    s16 state = *(s16 *)((u8 *)request + 0xC);
    s32 result;
    void *device;
    if (state == 1) {
        if (pfkGetSemaphore(*(s32 *)((u8 *)request + 0x14)) != 0) return 0x14;
        device = *(void **)((u8 *)request + 4);
        result = ((s32 (*)(void *, void *))(*(u32 **)((u8 *)device + 4)))(request, device);
        if (pfkReleaseSemaphore(*(s32 *)((u8 *)request + 0x14)) != 0) return 0x14;
        if (result != 0) {
            recordRequestResult((void *)*(s32 *)((u8 *)request + 0x2C), result);
            return 0x15;
        }
    } else if (state == 0) return 0xD;
    *(s16 *)((u8 *)request + 0xC) -= 1;
    return 0;
}

extern "C" void sdNotifyRegisteredDevice(void *, s32);
/* Clear flag bit 2 on object and notify its registered listeners (sdNotifyRegisteredDevice, callback 0). */
/* Clears the busy flag (bit 2) on an SD card entry, then notifies its registered listeners via sdNotifyRegisteredDevice(entry, 0). */ extern "C" void clearEntryBusyAndNotify(void *entry) {
    *(u32 *)entry &= 0xFFFFFFFB;
    sdNotifyRegisteredDevice(entry, 0);
}

#pragma dont_inline on
/* Sets the busy flag (bit 2) on an SD card entry, then notifies its registered listeners via sdNotifyRegisteredDevice(entry, 1). */ extern "C" void markEntryBusyAndNotify(s32 object) {
    /* Set flag bit 2 on object and notify its registered listeners (sdNotifyRegisteredDevice, callback 1). */
    *(u32 *)object |= 4;
    sdNotifyRegisteredDevice((void *)object, 1);
}

extern "C" s32 fn_800A68F0(void *arg0, u32 arg1, s32 *arg2) {
    s32 sp18[4];
    s32 sp8[4];
    s32 *a;
    s32 *b;
    s16 i;
    s16 i_b;
    u8 *p;
    *arg2 = 0;
    p = (u8 *)arg0;
    if (p[0x1FE] != 0x55 || p[0x1FF] != 0xAA) return 2;
    a = sp18;
    b = sp8;
    for (i_b = 0; i_b < 4; i_b++) {
        *a = 0;
        *a = (p[0x1C7] << 8) + p[0x1C6] + (p[0x1C8] << 16) + (p[0x1C9] << 24);
        *b = (p[0x1CB] << 8) + p[0x1CA] + (p[0x1CC] << 16) + (p[0x1CD] << 24);
        if (*a != 0 && *b != 0) {
            if (i_b == 0) *arg2 = 1;
        } else if (i_b == 0) {
            return 2;
        }
        a++;
        b++;
        p += 0x10;
    }
    a = sp8;
    b = sp18;
    for (i = 0; i < 4; i++) {
        if ((u32)(*b + *a) > arg1) {
            if (i == 0) *arg2 = 0;
            return 2;
        }
        a++;
        b++;
    }
    return 0;
}

/* Return nonzero if the 512-byte sector buffer is a valid FAT boot sector/PBR (jump opcode, 0x55AA signature, BPB geometry, media descriptor). */ extern "C" s32 isValidBootSector(void *sectorBuf) {
    /* Returns nonzero if the sector is a valid FAT boot sector/PBR (jump opcode, 0x55AA signature, BPB geometry, and media descriptor). */
    /* Fix note: put the high-byte term first so the compiler builds the low-byte shift as the merge base. */
    u8 *sector = (u8 *)sectorBuf;
    u8 jumpOpcode;
    s32 isValid;
    u16 bytesPerSectorWord;
    u16 bytesPerSector;
    u8 sectorsPerCluster;
    u8 mediaDescriptor;

    isValid = 1;
    jumpOpcode = sector[0];
    if (((jumpOpcode != 0xEB) || (sector[2] != 0x90)) && (jumpOpcode != 0xE9))
        isValid = 0;
    if (sector[0x1FE] != 0x55 || sector[0x1FF] != 0xAA)
        isValid = 0;

    if ((((u32)sectorBuf + 0xB) & 1) != 0) {
        bytesPerSector = (sector[0xB] & ~0xFF00) |
                         ((sector[0xC] << 8) & 0xFF00);
    } else {
        bytesPerSectorWord = *(u16 *)(sector + 0xC);
        bytesPerSector = ((bytesPerSectorWord >> 8) & 0xFF) |
                         ((bytesPerSectorWord << 8) & 0xFF00);
    }

    if (bytesPerSector != 0x200 && bytesPerSector != 0x400 && bytesPerSector != 0x800 && bytesPerSector != 0x1000)
        isValid = 0;

    sectorsPerCluster = sector[0xD];
    if (sectorsPerCluster != 1 && sectorsPerCluster != 2 && sectorsPerCluster != 4 &&
        sectorsPerCluster != 8 && sectorsPerCluster != 0x10 && sectorsPerCluster != 0x20 &&
        sectorsPerCluster != 0x40 && sectorsPerCluster != 0x80)
        isValid = 0;

    mediaDescriptor = sector[0x15];
    if (mediaDescriptor != 0xF0 && mediaDescriptor != 0xF8 && mediaDescriptor != 0xF9 &&
        mediaDescriptor != 0xFA && mediaDescriptor != 0xFB && mediaDescriptor != 0xFC &&
        mediaDescriptor != 0xFD && mediaDescriptor != 0xFE && mediaDescriptor != 0xFF)
        isValid = 0;
    return isValid;
}

extern "C" s32 VFipdm_disk_transferSectors(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 *arg5);
extern "C" s32 fn_800A68F0(void *arg0, u32 arg1, s32 *arg2);
extern "C" s32 fn_800A6B74(void *arg0) {
    s32 flag;
    s32 outLen;
    u32 A[4];
    u32 B[4];
    u8 buf[0x200] __attribute__((aligned(32)));
    u32 mode;
    s32 result;
    u32 count;
    u32 a;
    u32 extBase;
    u16 j;
    u16 i;
    u32 b;

    count = 0;
    *(u32 *)((u8 *)arg0 + 0xC) = 0;
    *(u32 *)((u8 *)arg0 + 0x10) = *(u32 *)((u8 *)*(void **)((u8 *)arg0 + 4) + 0x18);
    mode = *(u32 *)((u8 *)arg0 + 8);
    result = VFipdm_disk_transferSectors(*(void **)((u8 *)arg0 + 4), (s32)buf, 0, 1, 0x200, &outLen);
    if (result != 0) {
        return result;
    }
    fn_800A68F0(buf, *(u32 *)((u8 *)*(void **)((u8 *)arg0 + 4) + 0x18), &flag);
    if (flag != 0) {
        A[0] = buf[0x1C6] + (buf[0x1C7] << 8) + (buf[0x1C8] << 16) + (buf[0x1C9] << 24);
        A[1] = buf[0x1D6] + (buf[0x1D7] << 8) + (buf[0x1D8] << 16) + (buf[0x1D9] << 24);
        A[2] = buf[0x1E6] + (buf[0x1E7] << 8) + (buf[0x1E8] << 16) + (buf[0x1E9] << 24);
        A[3] = buf[0x1F6] + (buf[0x1F7] << 8) + (buf[0x1F8] << 16) + (buf[0x1F9] << 24);
        B[0] = buf[0x1CA] + (buf[0x1CB] << 8) + (buf[0x1CC] << 16) + (buf[0x1CD] << 24);
        B[1] = buf[0x1DA] + (buf[0x1DB] << 8) + (buf[0x1DC] << 16) + (buf[0x1DD] << 24);
        B[2] = buf[0x1EA] + (buf[0x1EB] << 8) + (buf[0x1EC] << 16) + (buf[0x1ED] << 24);
        B[3] = buf[0x1FA] + (buf[0x1FB] << 8) + (buf[0x1FC] << 16) + (buf[0x1FD] << 24);
        count = 0;
        for (i = 0; i < 4; i++) {
            a = A[i];
            b = B[i];
            if (a == 0 || b == 0) {
                return 7;
            }
            result = VFipdm_disk_transferSectors(*(void **)((u8 *)arg0 + 4), (s32)buf, a, 1, 0x200, &outLen);
            if (result != 0) {
                return result;
            }
            fn_800A68F0(buf, *(u32 *)((u8 *)*(void **)((u8 *)arg0 + 4) + 0x18), &flag);
            if (flag != 0) {
                extBase = A[i];
                a = extBase;
                for (j = 0; j < 2; j++) {
                    if (j == 0) {
                        a += buf[0x1C6] + (buf[0x1C7] << 8) + (buf[0x1C8] << 16) + (buf[0x1C9] << 24);
                        b = buf[0x1CA] + (buf[0x1CB] << 8) + (buf[0x1CC] << 16) + (buf[0x1CD] << 24);
                        result = VFipdm_disk_transferSectors(*(void **)((u8 *)arg0 + 4), (s32)buf, a, 1, 0x200, &outLen);
                        if (result != 0) {
                            return result;
                        }
                        if (mode == count) {
                            *(u32 *)((u8 *)arg0 + 0xC) = a;
                            *(u32 *)((u8 *)arg0 + 0x10) = b;
                            return 0;
                        }
                        count++;
                    } else {
                        a = extBase + (buf[0x1D6] + (buf[0x1D7] << 8) + (buf[0x1D8] << 16) + (buf[0x1D9] << 24));
                        b = buf[0x1DA] + (buf[0x1DB] << 8) + (buf[0x1DC] << 16) + (buf[0x1DD] << 24);
                        if (a == 0 || b == 0) {
                            break;
                        }
                        result = VFipdm_disk_transferSectors(*(void **)((u8 *)arg0 + 4), (s32)buf, a, 1, 0x200, &outLen);
                        if (result != 0) {
                            return result;
                        }
                        fn_800A68F0(buf, *(u32 *)((u8 *)*(void **)((u8 *)arg0 + 4) + 0x18), &flag);
                        if (flag == 0) {
                            break;
                        }
                        j = 0;
                    }
                }
            } else {
                if (mode == count) {
                    *(u32 *)((u8 *)arg0 + 0xC) = a;
                    *(u32 *)((u8 *)arg0 + 0x10) = b;
                    break;
                }
                count++;
            }
        }
    } else {
        if (mode >= 2) {
            return 7;
        }
        *(u32 *)((u8 *)arg0 + 0xC) = count;
        *(u32 *)((u8 *)arg0 + 0x10) = *(u32 *)((u8 *)*(void **)((u8 *)arg0 + 4) + 0x18);
    }
    return 0;
}

#pragma push
#pragma opt_propagation off
/* Convert a file offset to a disk sector index on an FIPDM device object: returns the
 * offset plus the object's start sector (field 0xC).  When the file's sector size
 * differs from the device-geometry sector size word (device record +0x20), the start
 * sector is first rescaled by the ratio of the two size encodings (bits 9-15: 2/4/8
 * encode x2/x4/x8); matching sizes skip the rescale. */
extern "C" s32 fipdmOffsetToDiskSector(void *device, s32 offset, u32 sectorSize) {
    u16 geometry;
    getDeviceGeometry(*(void **)((u8 *)device + 4), &geometry);
    if (sectorSize == geometry)
        return offset + M2C_FIELD(device, u32 *, 0xC);
    u32 diskSector = M2C_FIELD(device, u32 *, 0xC);
    u32 geometryShift = (geometry >> 9) & 0x7F;
    if (geometryShift == 2)
        diskSector <<= 1;
    else if (geometryShift == 4)
        diskSector <<= 2;
    else if (geometryShift == 8)
        diskSector <<= 3;
    u32 fileShift = (sectorSize >> 9) & 0x7F;
    if (fileShift == 2)
        diskSector >>= 1;
    else if (fileShift == 4)
        diskSector >>= 2;
    else if (fileShift == 8)
        diskSector >>= 3;
    return offset + diskSector;
}
/* Allocates a device request slot from the global pool at resourceManagerState and binds it to the device. */
/* Find a free 0x28-byte device request slot (pool at resourceManagerState+0x61C, max 26), bind it to the device via bindRequestToDevice, mark it in use, and return its handle through outHandle. */ extern "C" s32 acquireDeviceRequestSlot(void *device, s32 param, s32 *outHandle) {
    u8 *base;
    u16 slotIndex;
    u32 i;
    u32 slotOffset;
    u8 *slotBase;
    u16 activeCount;
    s32 *slotEntry;
    s32 result;

    *outHandle = 0;
    if (*(u16 *)&resourceManagerState >= 0x1A)
        return 10;

    i = 0;
    base = (u8 *)&resourceManagerState;
    slotIndex = 0;
    for (; i < 13; i++) {
        u8 *entry = base + slotIndex * 0x28;
        if ((*(u32 *)(entry + 0x61C) & 1) == 0)
            goto found;
        slotIndex++;
        entry = base + slotIndex * 0x28;
        if ((*(u32 *)(entry + 0x61C) & 1) == 0)
            goto found;
        slotIndex++;
    }

found:
    if (slotIndex == 0x1A)
        return 10;

    slotOffset = (u32)slotIndex * 0x28;
    result = bindRequestToDevice(device, (s32)((u8 *)&resourceManagerState + slotOffset + 0x61C));
    if (result != 0)
        return result;

    activeCount = *(u16 *)&resourceManagerState;
    slotBase = (u8 *)((u32)&resourceManagerState + slotOffset);
    slotEntry = (s32 *)(slotBase + 0x61C);
    *(u16 *)&resourceManagerState = activeCount + 1;
    *(u32 *)(slotBase + 0x61C) |= 1;
    *(s32 *)(slotBase + 0x620) = (s32)device;
    *(s32 *)(slotBase + 0x624) = param;
    *outHandle = (s32)slotEntry;
    return 0;
}
#pragma pop

/* Release a cache handle: clear its in-use flag and decrement the global in-use count. */
/* Release a cache handle: clear its in-use flag and decrement the resource manager's global in-use count; always returns 0. */ extern "C" s32 freeResourceSlot(s32 *handle) {
    *(volatile u32 *)handle &= 0xFFFFFFFE;
    *(volatile u16 *)&resourceManagerState -= 1;
    return 0;
}

#pragma dont_inline reset

/* Return bit 2 of a cache record's flag word at +0x0 (its status flag). */
/* Return bit 2 of a record's flag word at +0x0 (device-request slots: 0x28 bytes each, pool at resourceManagerState+0x61C; +0x4 holds the device). */ extern "C" s32 isRecordFlag2Set(u32 *record) {
    return ((u32) *record >> 2U) & 1;
}

/* Store a device request's result/return value in its word at +0x14. */
extern "C" void recordRequestResult(void *request, s32 result) {
    (*(s32 *)((u8 *)request + 0x14)) = result;
}

extern "C" s32 copyDriverInfoRecord(s32, void *);
/* Return the device's result/parsed-value word at +0x14 (the field recordRequestResult writes). */
extern "C" s32 getDeviceValue(void *device) {
    return (*(s32 *)((u8 *)device + 0x14));
}

/* Reads the device's info record into *info; forwards the copy helper's result
 * through a sign mask (zero when it reports success). */
/* Copy the device driver's info record into *p_info; pass the helper's result through a sign mask (zero when it succeeds). */ extern "C" s32 getDeviceInfo(s32 p_device, void *p_info) {
    s32 result;

    result = copyDriverInfoRecord(*(s32 *)((u8 *)p_device + 4), p_info);
    return result & ((s32)(-result | result) >> 0x1F);
}

extern "C" s32 bindRequestToDevice(void *, s32);
extern "C" s32 stepOperation(void *);
/* Bind the device's request and step its operation once, then set its ready flag (+0 word, bit 4); returns 0xB if already ready. */ extern "C" s32 prepareDevice(void *device) {
    /* Mark the device as ready: call its prepare/open handlers once if not already done. */
    s32 bindStatus;
    s32 stepStatus;

    if ((*(u32 *)device & 4) != 0) {
        goto already_ready;
    }

    bindStatus = bindRequestToDevice(*(void **)((u8 *)device + 4), (s32)device);
    if (bindStatus != 0) {
        return bindStatus;
    }

    stepStatus = stepOperation(*(void **)((u8 *)device + 4));
    if (stepStatus != 0) {
        return stepStatus;
    }
    goto mark_ready;

already_ready:
    return 0xB;

mark_ready:
    *(u32 *)device |= 4;
    return 0;
}

extern "C" s32 advanceDeviceOperation(void *);
extern "C" s32 stepDeviceRequest(void *, s32);
extern "C" s32 fn_800A6B74(void *);
/* Bring a volume's device up for mounting: reject if it is already open (0xC), bind the request to the target device, advance the async operation, then read the boot directory; on success clear the busy flag and mark the device open, otherwise step the request and return the error. */
extern "C" s32 openDeviceForMount(void *device) {
    s32 result;
    if ((*(u32 *)device & 8) != 0)
        goto alreadyOpen;
    result = bindRequestToDevice(*(void **)((u8 *)device + 4), (s32)device);
    if (result != 0)
        return result;
    result = advanceDeviceOperation(*(void **)((u8 *)device + 4));
    if (result != 0)
        return result;
    result = fn_800A6B74(device);
    if (result == 0)
        goto markOpen;
    stepDeviceRequest(*(void **)((u8 *)device + 4), 0);
    return result;
alreadyOpen:
    return 0xC;
markOpen:
    *(u32 *)device = (*(u32 *)device & ~2) | 8;
    return 0;
}

/* Bind the object to its underlying device handle, then perform a control step
   on it; return 0 on success or a negative-clamped nonzero status. */
/* Bind the request to the device it belongs to, run the device's control operation, and normalize the status to 0 or itself */ extern "C" s32 sendDeviceRequest(void *request, s32 command) {
    s32 result = bindRequestToDevice(*(void **)((u8 *)request + 4), (s32)request);
    if (result != 0) {
        return result;
    }
    result = runDeviceOperation(*(void **)((u8 *)request + 4), command);
    return result & ((s32)(-result | result) >> 31);
}

#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline on
/* Read sectors from an opened FIPDM device object: require open & not-error flags, bind the request, reject offsets past end, clamp the length to the object size, then transfer via VFipdm_disk_transferSectors. */ extern "C" s32 VFipdm_device_read(void *device, s32 buffer, u32 offset, s32 length, s32 sectorSize, s32 blocksRead) {
    /* Read from an opened device/file object: require open & not-error flags, bind
       the object, reject offsets past end, clamp the length to the object size,
       then read via VFipdm_disk_transferSectors at the sector computed by fipdmOffsetToDiskSector. */
    s32 result;
    u32 flags;
    u32 size;
    u32 end;
    flags = *(u32 *)device;
    if (((flags & 8) != 8) || ((flags & 2) == 2)) {
        return 0xF;
    }
    result = bindRequestToDevice(*(void **)((u8 *)device + 4), (s32)device);
    if (result != 0) {
        return result;
    }
    size = *(u32 *)((u8 *)device + 0x10);
    if (size <= offset) {
        return 0x12;
    }
    end = offset + length;
    if (size < end) {
        length -= end - size;
    }
    result = VFipdm_disk_transferSectors(*(void **)((u8 *)device + 4), buffer, fipdmOffsetToDiskSector(device, offset, sectorSize), length, sectorSize, (s32 *)blocksRead);
    if (result != 0) {
        return result;
    }
    return 0;
}
// Reads from a file/device object into a buffer, clamping the request to the available size.
/* Writes sectorCount sectors of sectorSize bytes from buffer at sector on the opened device/file object, clamping the run to the object's size and rejecting invalid state (0xF) or out-of-range sector (0x12); the actual transfer goes through vfipdmDiskTransfer. */ extern "C" s32 writeSectorsToDevice(void *target, s32 buffer, u32 sector, s32 sectorCount, s32 sectorSize, s32 ioCount) {
    s32 result;
    u32 flags;
    u32 size;
    u32 end;

    flags = *(u32 *)target;
    if (((flags & 8) != 8) || ((flags & 2) == 2)) {
        return 0xF;
    }

    result = bindRequestToDevice(*(void **)((u8 *)target + 4), (s32)target);
    if (result != 0) {
        return result;
    }

    size = *(u32 *)((u8 *)target + 0x10);
    if (size <= sector) {
        return 0x12;
    }

    end = sector + sectorCount;
    if (size < end) {
        sectorCount -= end - size;
    }

    result = vfipdmDiskTransfer(*(void **)((u8 *)target + 4), buffer, fipdmOffsetToDiskSector(target, sector, sectorSize), sectorCount, sectorSize, (s32 *)ioCount);
    if (result != 0) {
        return result;
    }

    return 0;
}

#pragma pop

#pragma dont_inline on
extern "C" s32 processDeviceRequest(void *request, s32 finalize) {
    /* Process a VFiPF device-request object: if it is open (flag bit 3), bind it to
     * its driver (+4) and step it via stepDeviceRequest, propagating driver errors;
     * a closed object returns 0xE. When the step completed (result==0) or finalize
     * ==1 forces it, clear the busy (bit 2) and open (bit 8) flags. */
    s32 ret = 0;
    s32 drvRet;
    if (*(u32 *)request & 8) {
        drvRet = bindRequestToDevice(*(void **)((u8 *)request + 4), (s32)request);
        if (drvRet != 0) {
            return drvRet;
        }
        drvRet = stepDeviceRequest(*(void **)((u8 *)request + 4), finalize);
        if (drvRet != 0) {
            ret = drvRet;
        }
    } else {
        ret = 0xE;
    }
    if ((ret == 0) || ((u32)finalize == 1U)) {
        *(u32 *)request &= ~2U;
        *(u32 *)request &= ~8U;
    }
    return ret;
}

/* Tear down a device operation: if its ready flag (bit 2) is set, release its device bind and step the request, then clear the flag; otherwise return 0xD (not ready). */ extern "C" s32 closeDeviceOperation(void *op) {
    s32 status;
    /* Tear down an operation: if its ready flag (bit 2) is set, run the two release handlers and clear the flag; otherwise return 0xD (not ready). */
    if ((*(u32 *)op & 4) == 0) {
        goto not_ready;
    }

    status = bindRequestToDevice(*(void **)((u8 *)op + 4), (s32)op);
    if (status != 0) {
        return status;
    }

    status = stepRequest(*(void **)((u8 *)op + 4));
    if (status != 0) {
        return status;
    }
    goto mark_clear;

not_ready:
    return 0xD;

mark_clear:
    *(u32 *)op &= ~4U;
    return 0;
}

/* Install a device object's two callback pointers at +0x20/+0x24 from the caller's pair; returns 0. */ extern "C" s32 installDeviceCallbacks(void *object, void **callbacks, void **unused) {
    /* Installs the two callback pointers into the object at +0x20/+0x24; returns 0. */
    *(void **)((u8 *)object + 0x20) = callbacks[0];
    *(void **)((u8 *)object + 0x24) = callbacks[1];
    return 0;
}

/* Clear the object's two stored callback pointers at +0x20/+0x24; returns 0. */
/* Clears a volume device's two stored callback pointers (+0x20/+0x24); returns 0. */ extern "C" s32 clearDeviceCallbacks(void *device) {
    *(u32 *)((u8 *)device + 0x20) = 0;
    *(u32 *)((u8 *)device + 0x24) = 0;
    return 0;
}

#pragma push
#pragma opt_propagation off
/* Sets the busy flag (bit 1) on every device-request slot (pool at resourceManagerState+0x61C) bound to device, then invokes that slot's listener callback: +0x24 when clearing (settingBusy == 0), otherwise +0x20. */ extern "C" void sdNotifyRegisteredDevice(void *device, s32 settingBusy) {
    u16 index;

    for (index = 0; index < 0x1A; index++) {
        s32 flags;
        s32 *dev;
        u8 *entry = (u8 *)resourceManagerState + index * 0x28;
        dev = (s32 *)(entry + 0x61C);
        flags = *dev;

        if ((flags & 1) != 0 && *(void **)(entry + 0x620) == device) {
            *dev = flags | 2;
            if (settingBusy == 0 && *(void (**)(void *))(entry + 0x640) != 0) {
                (*(void (**)(void *))(entry + 0x640))(dev);
            } else if (*(void (**)(void *))(entry + 0x63C) != 0) {
                (*(void (**)(void *))(entry + 0x63C))(dev);
            }
        }
    }
}
#pragma pop
extern "C" s32 fn_800A7774(void *a, void *out, void *base, void *data, u16 count, void *sizearg, s32 flag)
{
  u8 *b = (u8 *) base;
  s32 d;
  u32 stride;
  u32 i;
  u32 advance;
  u32 rem;
  u32 last;
  u8 *p;
  u8 *end;
  u32 flags;
  *((void **) out) = base;
  u32 step = ((*((u16 *) a)) >> 9) * ((u32) sizearg);
  u32 n = ((u32) count) / (((*((u16 *) a)) >> 9) * ((u32) sizearg));
  if (n == 0)
  {
    return 0x1e;
  }
  if (n == 1)
  {
    *((void **) (b + 0x24)) = b;
    *((void **) (b + 0x20)) = b;
    *((u32 *) (b + 4)) = (u32) data;
    *((u32 *) (b + 8)) = (u32) data;
    *((u32 *) (b + 12)) = 0;
    *((u32 *) (b + 16)) = 0;
    *((u32 *) (b + 20)) = (u32) sizearg;
    *((s32 *) (b + 24)) = -1;
    *((u16 *) (b + 2)) = 0;
    *((u32 *) (b + 28)) = 0;
    flags = (*((u16 *) b)) & 0xfffc;
    *((u16 *) b) = flags;
    if (flag)
    {
      *((u16 *) b) = flags | 4;
    }
    else
    {
      *((u16 *) b) = flags & (~4);
    }
    return 0;
  }
  rem = ((u32) count) % step;
  flags = ((u32) count) - rem;
  last = flags - step;
  flags = (*((u16 *) b)) & 0xfffc;
  end = b + (last * 40);
  advance = step * 40;
  p = b + advance;
  *((u32 *) (b + 4)) = (u32) data;
  *((u32 *) (b + 8)) = (u32) data;
  *((u32 *) (b + 12)) = 0;
  *((u32 *) (b + 16)) = 0;
  *((u32 *) (b + 20)) = (u32) sizearg;
  *((void **) (b + 0x24)) = end;
  *((void **) (b + 0x20)) = p;
  *((s32 *) (b + 24)) = -1;
  *((u16 *) (b + 2)) = 0;
  *((u32 *) (b + 28)) = 0;
  *((u16 *) b) = flags;
  if (flag)
  {
    *((u16 *) b) = flags | 4;
  }
  else
  {
    *((u16 *) b) = flags & (~4);
  }
  stride = step << 9;
  i = step;
  d = ((u32) data) + stride;
  while (i < last)
  {
    *((void **) (p + 0x24)) = (void *) (b + ((i - step) * 40));
    *((void **) (p + 0x20)) = (void *) (b + ((i + step) * 40));
    *((u32 *) (p + 4)) = d;
    *((u32 *) (p + 8)) = d;
    *((u32 *) (p + 12)) = 0;
    *((u32 *) (p + 16)) = 0;
    *((u32 *) (p + 20)) = (u32) sizearg;
    *((s32 *) (p + 24)) = -1;
    *((u16 *) (p + 2)) = 0;
    *((u32 *) (p + 28)) = 0;
    *((u16 *) p) &= 0xfffc;
    if (flag)
    {
      *((u16 *) p) |= 4;
    }
    else
    {
      *((u16 *) p) &= ~4;
    }
    p += advance;
    d += stride;
    i += step;
  }

  {
    u32 prevOff = ((((u32) count) - rem) - step) - step;
    s32 last2 = (((s32) count) - ((s32) rem)) - ((s32) step);
    u8 *q;
    *((void **) ((b + (last2 * 40)) + 0x24)) = (void *) (b + (prevOff * 40));
    *((void **) ((b + (last2 * 40)) + 0x20)) = b;
    *((u32 *) ((b + (last2 * 40)) + 4)) = ((u32) data) + (last2 << 9);
    *((u32 *) ((b + (last2 * 40)) + 8)) = ((u32) data) + (last2 << 9);
    *((u32 *) ((b + (last2 * 40)) + 12)) = 0;
    *((u32 *) ((b + (last2 * 40)) + 16)) = 0;
    *((u32 *) ((b + (last2 * 40)) + 20)) = (u32) sizearg;
    *((s32 *) ((b + (last2 * 40)) + 24)) = -1;
    *((u16 *) ((b + (last2 * 40)) + 2)) = 0;
    *((u32 *) ((b + (last2 * 40)) + 28)) = 0;
    *((u16 *) end) &= 0xfffc;
    if (flag)
    {
      *((u16 *) end) |= 4;
    }
    else
    {
      *((u16 *) end) &= ~4;
    }
  }
  return 0;
}

/* Find the cached page covering `sector` in the page-cache list, point its data pointer at that sector and return the page node; NULL when no cached page covers it. */ extern "C" s32 VFiPFCACHE_SearchForPage(s32 volume, s32 headPage, s32 sector) {
    /* Searches the page-cache list starting at listHead for targetPage; on hit, updates
       the node's current data pointer from its base and page offset and returns the node. */
    u32 targetPage = (u32)sector;
    u32 pageNode;
    u32 pageStart;

    if (targetPage + 0x10000 == 0xFFFFU)
        return 0;
    if ((*(u16 *)headPage & 1) == 0)
        return 0;

    pageStart = *(u32 *)(headPage + 0x18);
    if (pageStart <= targetPage && pageStart + *(u32 *)(headPage + 0x14) - 1 >= targetPage) {
        *(u32 *)(headPage + 8) = *(u32 *)(headPage + 4) + ((targetPage - pageStart) << *(u8 *)(volume + 0x20));
        return headPage;
    }

    pageNode = *(u32 *)(headPage + 0x20);
    while (pageNode != (u32)headPage) {
        if ((*(u16 *)pageNode & 1) == 0)
            return 0;
        pageStart = *(u32 *)(pageNode + 0x18);
        if (pageStart <= targetPage && pageStart + *(u32 *)(pageNode + 0x14) - 1 >= targetPage) {
            *(u32 *)(pageNode + 8) = *(u32 *)(pageNode + 4) + ((targetPage - pageStart) << *(u8 *)(volume + 0x20));
            return pageNode;
        }
        pageNode = *(u32 *)(pageNode + 0x20);
    }
    return 0;
}

/* Searches the page-cache circular list starting at head->next for a free
 * page (flags bit 0 clear) or a reclaimable page (sector/count field != -1).
 * Returns 1 and sets *outPage for a free page, 0 and sets *outPage for a
 * reclaimable page, or 0 with *outPage NULL if none found. */
extern "C" s32 VFiPFCACHE_SearchForFreePage(void *cacheHead, void **outPage) {
    void *page = *(void **)((u8 *)cacheHead + 0x24);
    while (page != cacheHead) {
        u16 flags = *(u16 *)page;
        if ((flags & 1) == 0) {
            *outPage = page;
            return 1;
        }
        if (*(u32 *)((u8 *)page + 0x18) != 0xFFFFFFFF) {
            *outPage = page;
            return 0;
        }
        page = *(void **)((u8 *)page + 0x24);
    }
    if ((*(u16 *)page & 1) == 0) {
        *outPage = page;
        return 1;
    }
    if (*(u32 *)((u8 *)page + 0x18) != 0xFFFFFFFF) {
        *outPage = page;
        return 0;
    }
    *outPage = 0;
    return 0;
}

/* Write back a dirty cache block: when `block` carries the CHANGED flag (bit 1)
 * and a valid first sector (0x18 != -1), write the dirty range - or the page's
 * whole run when nothing is marked changed - to disk through volWriteSectors,
 * require every sector to be transferred (else 0x11, a short transfer), then
 * clear the changed range (0x0C/0x10) and the CHANGED flag.  Returns the write
 * error, 0x11, or 0. */
extern "C" s32 flushDirtyBlock(void *volume, void *block) {
    u32 sectorsWritten;
    u8 sectorShift;
    u32 firstSector;
    u32 sectorsExpected;
    s32 result;
    u32 pageCount;
    u32 lastSector;
    s32 changedFrom;

    if (block != 0) {
        if ((*(u16 *)block & 2) != 0) {
            firstSector = *(u32 *)((u8 *)block + 0x18);
            if (firstSector != 0xFFFFFFFFU) {
                changedFrom = *(s32 *)((u8 *)block + 0x0C);
                if (changedFrom == 0) {
                    /* nothing marked: write the page's whole run of sectors */
                    sectorsExpected = *(u32 *)((u8 *)block + 0x14);
                    result = volWriteSectors(volume, *(s32 *)((u8 *)block + 4), (s32)firstSector, (s32)sectorsExpected, (s32)&sectorsWritten);
                } else {
                    /* write just the changed range, in sectors of volume+0x20 bytes */
                    sectorShift = *(u8 *)((u8 *)volume + 0x20);
                    pageCount = (*(u32 *)((u8 *)block + 0x10) >> sectorShift) - ((u32)changedFrom >> sectorShift) + 1;
                    lastSector = firstSector + (((u32)changedFrom - *(u32 *)((u8 *)block + 4)) >> sectorShift);
                    result = volWriteSectors(volume, changedFrom, (s32)lastSector, (s32)pageCount, (s32)&sectorsWritten);
                    sectorsExpected = pageCount;
                }
                if (result != 0) {
                    return result;
                }
                if (sectorsWritten != sectorsExpected) {
                    return 0x11;
                }
                u32 flags = *(u16 *)block;
                *(u32 *)((u8 *)block + 0x0C) = 0;
                *(u32 *)((u8 *)block + 0x10) = 0;
                *(u16 *)block = (u16)(flags & 0xFFFFFFFD);
            }
        }
    }
    return 0;
}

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
/* Take the cache page covering `sector` off one of the volume's page lists
 * (`list` is the address of the list head: volume+0x1630 for the FAT pages,
 * volume+0x1634 for the file data pages) and hand it back in *outPage, with
 * *outCached telling whether a page already covered the sector.
 *
 * A page that already covers it is only moved to the front of the list.
 * Otherwise a page is taken from the list; when none is free the search still
 * names the one to evict, which is written back first (flushDirtyBlock) and has
 * its changed range cleared - a list with no page at all gives
 * VF_ERR_NO_FREE_PAGE.  The page then takes the run of VF_PAGE_SECTORS of its
 * size that `sector` falls in, aligned to the start of that run, and points
 * VF_PAGE_DATA at `sector` inside the run.  A data page of a FAT32 volume
 * holds the FSInfo sector on its own, and the VF_NO_SECTOR request leaves the
 * run empty with VF_PAGE_DATA at the page's first byte.  Marked in use and
 * moved to the front of the list, the page is the caller's until the cache
 * hands it out again.
 */
/* Find or reserve the cache page covering a sector, configure its range/data pointer, move it to the list front, and report whether it was already cached. */ extern "C" s32 VFiPFCACHE_AcquirePage(void *volume, void **list, u32 sector, void **outPage, s32 *outCached) {
    u8 *page;
    s32 r;
    /* the page covering the sector, if the list already has one */
    r = VFiPFCACHE_SearchForPage((s32)volume, (s32)*list, (s32)sector);
    *outPage = (void *)r;
    if (r != 0) {
        *outCached = 1;
    } else {
        *outCached = 0;
        /* a free page, or the least recently used one to write back */
        if (VFiPFCACHE_SearchForFreePage(*list, outPage) == 0) {
            if (*outPage == 0) {
                *outPage = 0;
                return VF_ERR_NO_FREE_PAGE;
            }
            r = flushDirtyBlock(volume, *outPage);
            if (r != 0) {
                *outPage = 0;
                return r;
            }
            VF_PAGE_CHANGED_FROM(*outPage) = 0;
            VF_PAGE_CHANGED_TO(*outPage) = 0;
        }
        if (!VF_SECTOR_IS_END(sector)) {
            page = (u8 *)*outPage;
            if (VF_PAGE_FLAGS(page) & VF_PAGE_FAT) {
                /* a FAT page spans the whole FAT, not just one run */
                VF_PAGE_FIRST(page) = sector - sector % VF_PAGE_SECTORS(page);
                page = (u8 *)*outPage;
                VF_PAGE_DATA(page) = VF_PAGE_BUFFER(page) + ((sector % VF_PAGE_SECTORS(page)) << VF_VOL_SECTOR_SHIFT((u8 *)volume));
            } else {
                if (VF_VOL_FAT_TYPE((u8 *)volume) == VF_FAT_TYPE_32 &&
                    (sector < VF_VOL_DATA_START((u8 *)volume) || sector >= VF_VOL_TOTAL_SECTORS((u8 *)volume)) &&
                    sector == VF_VOL_FSINFO_SECTOR((u8 *)volume)) {
                    /* the FSInfo sector of a FAT32 volume gets a page to itself */
                    VF_PAGE_SECTORS(page) = 1;
                }
                page = (u8 *)*outPage;
                VF_PAGE_FIRST(page) = sector - sector % VF_PAGE_SECTORS(page);
                page = (u8 *)*outPage;
                VF_PAGE_DATA(page) = VF_PAGE_BUFFER(page) + ((sector % VF_PAGE_SECTORS(page)) << VF_VOL_SECTOR_SHIFT((u8 *)volume));
            }
        } else {
            /* no sector asked for: an empty page at the start of the buffer */
            page = (u8 *)*outPage;
            VF_PAGE_FIRST(page) = sector;
            page = (u8 *)*outPage;
            VF_PAGE_DATA(page) = VF_PAGE_BUFFER(page);
        }
        page = (u8 *)*outPage;
        VF_PAGE_FLAGS(page) |= VF_PAGE_IN_USE;
    }
    {
        /* move the page to the front of the list (it is the LRU tail) */
        u8 *taken = (u8 *)*outPage;
        u8 *head = (u8 *)*list;
        if (taken != head) {
            if (taken == VF_PAGE_PREV(head)) {
                *list = taken;
            } else {
                VF_PAGE_NEXT(VF_PAGE_PREV(taken)) = VF_PAGE_NEXT(taken);
                VF_PAGE_PREV(VF_PAGE_NEXT(taken)) = VF_PAGE_PREV(taken);
                head = (u8 *)*list;
                VF_PAGE_NEXT(taken) = head;
                VF_PAGE_PREV(taken) = VF_PAGE_PREV(*list);
                VF_PAGE_PREV(head) = taken;
                VF_PAGE_NEXT(VF_PAGE_PREV(taken)) = taken;
                *list = taken;
            }
        }
    }
    return 0;
}

/* VFiPFCACHE_DoReadPage: bring the cache page covering `sector` into one of the
 * volume's page lists (`listAddr` is the address of the list head: volume+0x1630
 * for the FAT pages, volume+0x1634 for the file data pages) and hand it out
 * through `outPageAddr`.  VFiPFCACHE_AcquirePage finds or reserves the page and reports in
 * `cached` whether it was already in memory; only a page that had to be brought
 * in is read here, as one run of sectors with volReadSectors.  A read that fails,
 * or one that comes back short without stopping at the end of the volume, drops
 * the page again -- IN_USE and CHANGED cleared, changed range cleared, empty run
 * (first = -1), no owner, and off the list: either the head moves to its
 * successor, or the page is unlinked and re-linked in front of the head -- and
 * the read answers with its own error or VF_ERR_SHORT_TRANSFER.  A page that was
 * read whole is no longer changed, and is claimed for the file the volume is
 * working for (VF_VOL_PAGE_OWNER) when `claim` asks for an owner. */
extern "C" s32 VFiPFCACHE_DoReadPage(void *volume, s32 listAddr, s32 sector, s32 outPageAddr, s32 claim) {
    u32 sectorsRead;
    s32 cached;
    s32 result;
    void **list = (void **)listAddr;
    result = VFiPFCACHE_AcquirePage(volume, list, (u32)sector, (void **)outPageAddr, &cached);
    if (result != 0) return result;
    if (cached == 0) {
        result = volReadSectors(volume, (s32)VF_PAGE_BUFFER(*(void **)outPageAddr), (s32)VF_PAGE_FIRST(*(void **)outPageAddr), (s32)VF_PAGE_SECTORS(*(void **)outPageAddr), (s32)&sectorsRead);
        if (result != 0) {
            void *page = *(void **)outPageAddr;
            void *head;
            void *oldHead;
            VF_PAGE_FLAGS(page) = (u16)(VF_PAGE_FLAGS(page) & ~(VF_PAGE_IN_USE | VF_PAGE_CHANGED));
            VF_PAGE_CHANGED_FROM(page) = 0;
            VF_PAGE_CHANGED_TO(page) = 0;
            VF_PAGE_FIRST(page) = -1;
            VF_PAGE_OWNER(page) = 0;
            head = *list;
            if (page == head) {
                *list = VF_PAGE_NEXT(page);
            } else {
                oldHead = *list;
                if (page != VF_PAGE_PREV(oldHead)) {
                    VF_PAGE_NEXT(VF_PAGE_PREV(page)) = VF_PAGE_NEXT(page);
                    VF_PAGE_PREV(VF_PAGE_NEXT(page)) = VF_PAGE_PREV(page);
                    head = *list;
                    VF_PAGE_NEXT(page) = head;
                    oldHead = *list;
                    VF_PAGE_PREV(page) = VF_PAGE_PREV(oldHead);
                    VF_PAGE_PREV(head) = page;
                    VF_PAGE_NEXT(VF_PAGE_PREV(page)) = page;
                }
            }
            return result;
        }
        {
            void *page = *(void **)outPageAddr;
            if (sectorsRead != VF_PAGE_SECTORS(page) && VF_VOL_TOTAL_SECTORS(volume) != (u32)(VF_PAGE_FIRST(page) + (s32)sectorsRead)) {
                void *head;
                void *oldHead;
                VF_PAGE_FLAGS(page) = (u16)(VF_PAGE_FLAGS(page) & ~(VF_PAGE_IN_USE | VF_PAGE_CHANGED));
                VF_PAGE_CHANGED_FROM(page) = 0;
                VF_PAGE_CHANGED_TO(page) = 0;
                VF_PAGE_FIRST(page) = -1;
                VF_PAGE_OWNER(page) = 0;
                head = *list;
                if (page == head) {
                    *list = VF_PAGE_NEXT(page);
                } else {
                    oldHead = *list;
                    if (page != VF_PAGE_PREV(oldHead)) {
                        VF_PAGE_NEXT(VF_PAGE_PREV(page)) = VF_PAGE_NEXT(page);
                        VF_PAGE_PREV(VF_PAGE_NEXT(page)) = VF_PAGE_PREV(page);
                        head = *list;
                        VF_PAGE_NEXT(page) = head;
                        oldHead = *list;
                        VF_PAGE_PREV(page) = VF_PAGE_PREV(oldHead);
                        VF_PAGE_PREV(head) = page;
                        VF_PAGE_NEXT(VF_PAGE_PREV(page)) = page;
                    }
                }
                return VF_ERR_SHORT_TRANSFER;
            }
        }
        {
            void *page = *(void **)outPageAddr;
            VF_PAGE_FLAGS(page) = (u16)(VF_PAGE_FLAGS(page) & ~VF_PAGE_CHANGED);
            VF_PAGE_CHANGED_FROM(*(void **)outPageAddr) = 0;
            VF_PAGE_CHANGED_TO(*(void **)outPageAddr) = 0;
            if (claim != 0) {
                VF_PAGE_OWNER(*(void **)outPageAddr) = (u32)VF_VOL_PAGE_OWNER(volume);
            } else {
                VF_PAGE_OWNER(*(void **)outPageAddr) = 0;
            }
        }
    }
    return 0;
}

/* The file a page was read for, and the file the volume is reading for now:
 * before a page goes to another file its old owner's changes are written back.
 * VF_VOL_PAGE_OWNER, VF_VOL_CACHE_FLAGS, VF_CACHE_ACTIVE and
 * VF_ERR_SHORT_TRANSFER are named again further down, with the same text. */
#define VF_PAGE_OWNER(p)          (*(u32 *)((u8 *)(p) + 0x1C))     /* 0x1C file the page is claimed for */
#define VF_VOL_PAGE_OWNER(v)      (*(void **)((u8 *)(v) + 0x1644)) /* pages read now belong to this file */
#define VF_VOL_CACHE_FLAGS(v)     (*(u32 *)((u8 *)(v) + 0x1624))   /* state of the page cache */
#define VF_CACHE_ACTIVE           2U                               /* the page cache has been set up */
#define VF_ERR_SHORT_TRANSFER     0x11                             /* a read stopped short of its run */

/* Takes the cache page covering `sector` off one of the volume's page lists
 * (`list` is the address of the head: volume+0x1630 for the FAT pages,
 * volume+0x1634 for the file data pages) and, when the list had no page for it
 * yet, reads that page's whole run of sectors in (volReadSectors).  A read that
 * fails, or one that comes back short without stopping at the end of the
 * volume, drops the page again - flags cleared, changed range cleared, empty
 * run (first = 0xFFFFFFFF), no owner and off the list - and answers with the
 * read's error or VF_ERR_SHORT_TRANSFER.  A page that was read whole is no
 * longer changed and is claimed for the file the volume is working for
 * (VF_VOL_PAGE_OWNER) when `claim` asks for a owner, unclaimed otherwise.
 *
 * A page the list already had is handed out as it is, except when `claim` asks
 * for a owner and the page still belongs to another file: a changed page of a
 * live cache whose owner is not the volume's current one is written back first
 * (flushDirtyBlock), and one that will not go to disk is not handed out at all
 * (*outPage = 0).
 *
 * VFiPFCACHE_DoReadPage (fn_800A7E44) is the same read without the write-back:
 * a page the list already had is handed out untouched, and only a page it had
 * to read in itself gets cleared of CHANGED and claimed (or unclaimed).
 */
/* Bring the cache page covering `sector` into one of the volume's page lists, reading it in if needed; write back changed foreign-owned pages first; hand the page out through outPageAddr. */ extern "C" s32 VFiPFCACHE_DoReadPageWithWriteBack(void *volume, s32 listAddr, s32 sector, s32 outPageAddr, s32 claim) {
    u32 sectorsRead;
    s32 cached;
    s32 result;
    void **outPage = (void **)outPageAddr;
    void **list = (void **)listAddr;
    result = VFiPFCACHE_AcquirePage(volume, list, (u32)sector, outPage, &cached);
    if (result != 0) return result;
    if (cached == 0) {
        result = volReadSectors(volume, (s32)VF_PAGE_BUFFER(*outPage), (s32)VF_PAGE_FIRST(*outPage), (s32)VF_PAGE_SECTORS(*outPage), (s32)&sectorsRead);
        if (result != 0) {
            void *page = *outPage;
            void *h1;
            void *h2;
            VF_PAGE_FLAGS(page) = (u16)(VF_PAGE_FLAGS(page) & ~(VF_PAGE_IN_USE | VF_PAGE_CHANGED));
            VF_PAGE_CHANGED_FROM(page) = 0;
            VF_PAGE_CHANGED_TO(page) = 0;
            VF_PAGE_FIRST(page) = -1;
            VF_PAGE_OWNER(page) = 0;
            h1 = *list;
            if (page == h1) {
                *list = VF_PAGE_NEXT(page);
            } else {
                h2 = *list;
                if (page != VF_PAGE_PREV(h2)) {
                    VF_PAGE_NEXT(VF_PAGE_PREV(page)) = VF_PAGE_NEXT(page);
                    VF_PAGE_PREV(VF_PAGE_NEXT(page)) = VF_PAGE_PREV(page);
                    h1 = *list;
                    VF_PAGE_NEXT(page) = h1;
                    h2 = *list;
                    VF_PAGE_PREV(page) = VF_PAGE_PREV(h2);
                    VF_PAGE_PREV(h1) = page;
                    VF_PAGE_NEXT(VF_PAGE_PREV(page)) = page;
                }
            }
            return result;
        }
        {
            void *pg = *outPage;
            if (sectorsRead != VF_PAGE_SECTORS(pg) && VF_VOL_TOTAL_SECTORS(volume) != (u32)(VF_PAGE_FIRST(pg) + (s32)sectorsRead)) {
                void *h1;
                void *h2;
                VF_PAGE_FLAGS(pg) = (u16)(VF_PAGE_FLAGS(pg) & ~(VF_PAGE_IN_USE | VF_PAGE_CHANGED));
                VF_PAGE_CHANGED_FROM(pg) = 0;
                VF_PAGE_CHANGED_TO(pg) = 0;
                VF_PAGE_FIRST(pg) = -1;
                VF_PAGE_OWNER(pg) = 0;
                h1 = *list;
                if (pg == h1) {
                    *list = VF_PAGE_NEXT(pg);
                } else {
                    h2 = *list;
                    if (pg != VF_PAGE_PREV(h2)) {
                        VF_PAGE_NEXT(VF_PAGE_PREV(pg)) = VF_PAGE_NEXT(pg);
                        VF_PAGE_PREV(VF_PAGE_NEXT(pg)) = VF_PAGE_PREV(pg);
                        h1 = *list;
                        VF_PAGE_NEXT(pg) = h1;
                        h2 = *list;
                        VF_PAGE_PREV(pg) = VF_PAGE_PREV(h2);
                        VF_PAGE_PREV(h1) = pg;
                        VF_PAGE_NEXT(VF_PAGE_PREV(pg)) = pg;
                    }
                }
                return VF_ERR_SHORT_TRANSFER;
            }
        }
        {
            void *pg = *outPage;
            VF_PAGE_FLAGS(pg) = (u16)(VF_PAGE_FLAGS(pg) & ~VF_PAGE_CHANGED);
            VF_PAGE_CHANGED_FROM(*outPage) = 0;
            VF_PAGE_CHANGED_TO(*outPage) = 0;
            if (claim != 0) {
                VF_PAGE_OWNER(*outPage) = (u32)VF_VOL_PAGE_OWNER(volume);
            } else {
                VF_PAGE_OWNER(*outPage) = 0;
            }
        }
    } else {
        if (claim != 0) {
            void *pg = *outPage;
            if ((VF_PAGE_FLAGS(pg) & VF_PAGE_CHANGED) && (VF_VOL_CACHE_FLAGS(volume) & VF_CACHE_ACTIVE) && VF_PAGE_OWNER(pg) != (u32)VF_VOL_PAGE_OWNER(volume)) {
                result = flushDirtyBlock(volume, pg);
                if (result != 0) {
                    *outPage = 0;
                    return result;
                }
            }
        }
    }
    return 0;
}

extern "C" s32 volReadSectors(void *, s32, s32, s32, s32);
#pragma opt_propagation off
extern "C" s32 VFiPFCACHE_DoReadNumSector(void *object, s32 list, s32 dest, u32 start, s32 amount, s32 output) {
    /* Read `amount` sectors starting at `start` into `dest`: volReadSectors does the
     * underlying read, then each cached page overlapping the range is copied in
     * with VFipf_memcpy; report VF_ERR_SHORT_TRANSFER if it came up short. */
    u8 *volume = (u8 *)object;
    u32 readEnd;
    u8 *page;
    u32 remaining;
    register u32 pageFirst;
    u32 runSectors;
    u8 sectorShift;
    s32 status;
    struct { u32 count; u32 end; } readInfo;
    u32 *read = (u32 *)output;
    *read = 0;
    status = volReadSectors(object, dest, start, amount, output);
    if (status) return status;
    readInfo.count = *read; page = 0; remaining = readInfo.count; readInfo.end = start + readInfo.count;
    do {
        if (!page) page = *(u8 **)list;
        else { page = *(u8 **)(page + 0x20); if (page == *(u8 **)list) { page = 0; goto next; } }
        goto scan;
valid:
        if (VF_PAGE_FIRST(page) != 0xffffffff) {
            VF_PAGE_DATA(page) = VF_PAGE_BUFFER(page); goto next;
        }
        page = *(u8 **)(page + 0x20);
scan:
        if (VF_PAGE_FLAGS(page) & VF_PAGE_IN_USE) goto valid;
        page = 0;
next:
        if (page) {
            pageFirst = VF_PAGE_FIRST(page);
            if (pageFirst != 0xffffffff) {
                if (pageFirst <= start && pageFirst + VF_PAGE_SECTORS(page) >= readInfo.end) {
                    sectorShift = VF_VOL_SECTOR_SHIFT(volume);
                    VFipf_memcpy((void *)dest, VF_PAGE_BUFFER(page) + ((start - pageFirst) << sectorShift), readInfo.count << sectorShift);
                    remaining -= readInfo.count;
                } else if (pageFirst >= start && pageFirst + VF_PAGE_SECTORS(page) <= readInfo.end) {
                    runSectors = VF_PAGE_SECTORS(page);
                    sectorShift = VF_VOL_SECTOR_SHIFT(volume);
                    VFipf_memcpy((u8 *)dest + ((pageFirst - start) << sectorShift), VF_PAGE_BUFFER(page), runSectors << sectorShift);
                    remaining -= VF_PAGE_SECTORS(page);
                } else if (pageFirst > start && pageFirst < readInfo.end && pageFirst + VF_PAGE_SECTORS(page) >= readInfo.end) {
                    union { u32 u; } countPun;
                    countPun.u = readInfo.count;
                    readEnd = countPun.u + start;
                    sectorShift = VF_VOL_SECTOR_SHIFT(volume);
                    VFipf_memcpy((u8 *)dest + ((pageFirst - start) << sectorShift), VF_PAGE_BUFFER(page), (readEnd - pageFirst) << sectorShift);
                    remaining -= readEnd - VF_PAGE_FIRST(page);
                } else if (pageFirst < start && pageFirst + VF_PAGE_SECTORS(page) > start && pageFirst + VF_PAGE_SECTORS(page) <= readInfo.end) {
                    runSectors = VF_PAGE_SECTORS(page);
                    sectorShift = VF_VOL_SECTOR_SHIFT(volume);
                    VFipf_memcpy((void *)dest, VF_PAGE_BUFFER(page) + ((start - pageFirst) << sectorShift), (runSectors - (start - pageFirst)) << sectorShift);
                    remaining -= VF_PAGE_SECTORS(page) - (start - VF_PAGE_FIRST(page));
                }
            }
        }
    } while (page && remaining);
    if (*read != (u32)amount && VF_VOL_TOTAL_SECTORS(volume) != start + *read) return VF_ERR_SHORT_TRANSFER;
    return 0;
}

#pragma pop
extern "C" s32 flushDirtyBlock(void *, void *);
extern "C" s32 touchCachePage(void *volume, void *listHeadPtr, s32 nodePtr, s32 setTimestamp) {
    /* Move node to the front of the cache-block list, mark it dirty, update its
     * tracked range/timestamp, and flush it through flushDirtyBlock when required. */
    s32 scratch0;
    s32 flushResult;
    s32 cachedStart;
    s32 managerFlags;
    s32 nodeStart;
    void *headNode;
    void *oldHead;
    volatile u16 *nodeFlags;

    headNode = *(void **)listHeadPtr;
    if ((void *)nodePtr != headNode) {
        if ((void *)nodePtr == (void *)M2C_FIELD(headNode, void **, 0x24)) {
            *(void **)listHeadPtr = (void *)nodePtr;
        } else {
            M2C_FIELD(M2C_FIELD((void *)nodePtr, void **, 0x24), void **, 0x20) = (void *)M2C_FIELD((void *)nodePtr, void **, 0x20);
            M2C_FIELD(M2C_FIELD((void *)nodePtr, void **, 0x20), void **, 0x24) = (void *)M2C_FIELD((void *)nodePtr, void **, 0x24);
            oldHead = *(void **)listHeadPtr;
            M2C_FIELD((void *)nodePtr, void **, 0x20) = oldHead;
            M2C_FIELD((void *)nodePtr, void **, 0x24) = (void *)M2C_FIELD(*(void **)listHeadPtr, void **, 0x24);
            M2C_FIELD(oldHead, void **, 0x24) = (void *)nodePtr;
            M2C_FIELD(M2C_FIELD((void *)nodePtr, void **, 0x24), void **, 0x20) = (void *)nodePtr;
            *(void **)listHeadPtr = (void *)nodePtr;
        }
    }

    nodeFlags = (volatile u16 *)nodePtr;
    scratch0 = *nodeFlags;
    cachedStart = M2C_FIELD((void *)nodePtr, s32 *, 0xC);
    *nodeFlags = (u16)(scratch0 | 2);
    if (cachedStart == 0) {
        scratch0 = M2C_FIELD((void *)nodePtr, s32 *, 8);
        M2C_FIELD((void *)nodePtr, s32 *, 0xC) = scratch0;
        M2C_FIELD((void *)nodePtr, s32 *, 0x10) = scratch0;
    } else {
        nodeStart = M2C_FIELD((void *)nodePtr, s32 *, 8);
        if ((u32)nodeStart < (u32)cachedStart) {
            M2C_FIELD((void *)nodePtr, s32 *, 0xC) = nodeStart;
        } else if ((u32)nodeStart > (u32)M2C_FIELD((void *)nodePtr, s32 *, 0x10)) {
            M2C_FIELD((void *)nodePtr, s32 *, 0x10) = nodeStart;
        }
    }

    if (setTimestamp != 0) {
        M2C_FIELD((void *)nodePtr, s32 *, 0x1C) = (s32)M2C_FIELD(volume, s32 *, 0x1644);
    } else {
        M2C_FIELD((void *)nodePtr, s32 *, 0x1C) = 0;
    }

    managerFlags = M2C_FIELD(volume, s32 *, 0x1624);
    if ((managerFlags & 1) || ((managerFlags & 4) && (*nodeFlags & 4))) {
        flushResult = ((s32 (*)(void *, void *))flushDirtyBlock)(volume, (void *)nodePtr);
        if (flushResult != 0) {
            return flushResult;
        }
    }
    return 0;
}

/* Write one sector through a volume's page cache: if the sector is cached, copy the data into its page, mark the page dirty and widen its changed range, then flush it; if it is not cached, write it straight to disk and report 0x11 when the device did not take the whole sector. */ extern "C" s32 VFiPFCACHE_WriteSector(void *volume, void *cache, s32 buffer, u32 sector) {
    u32 writeCount;
    void *page;
    s32 result;
    /* Writes a sector to the page cache if present (copies into page, marks dirty, flushes) or performs a direct write; returns 0 on success. */
    page = (void *)VFiPFCACHE_SearchForPage((s32)volume, *(s32 *)cache, (s32)sector);
    if (page != 0) {
        volatile u16 *nodeFlags;
        s32 pageFlags;
        s32 changedFrom;
        s32 pageData;
        VFipf_memcpy(VF_PAGE_DATA(page), (const void *)buffer, *(u16 *)volume);
        nodeFlags = (volatile u16 *)page;
        pageFlags = *nodeFlags;
        *nodeFlags = (u16)(pageFlags | 2);
        changedFrom = VF_PAGE_CHANGED_FROM(page);
        if (changedFrom == 0) {
            VF_PAGE_CHANGED_FROM(page) = (s32)VF_PAGE_DATA(page);
            VF_PAGE_CHANGED_TO(page) = (s32)VF_PAGE_DATA(page);
        } else {
            pageData = (s32)VF_PAGE_DATA(page);
            if ((u32)pageData < (u32)changedFrom) {
                VF_PAGE_CHANGED_FROM(page) = pageData;
            } else if ((u32)pageData > (u32)VF_PAGE_CHANGED_TO(page)) {
                VF_PAGE_CHANGED_TO(page) = pageData;
            }
        }
        result = flushDirtyBlock(volume, page);
        if (result != 0)
            return result;
    } else {
        result = volWriteSectors(volume, buffer, (s32)sector, 1, (s32)&writeCount);
        if (result != 0)
            return result;
        if (writeCount != 1)
            return 0x11;
    }
    return 0;
}

extern "C" s32 volWriteSectors(void *, s32, s32, s32, s32);
extern "C" s32 fn_800A8730(void *arg0, u32 *arg1, void *arg2, u32 arg3, s32 arg4, s32 *arg5)
{
  void *var_r30;
  s32 var_r29;
  struct { u32 count; u32 end; } writeInfo;
  s32 temp_r0_2;
  s32 temp_r3;
  s32 temp_r3_2;
  s32 temp_r3_3;
  s32 temp_r3_4;
  s32 temp_r3_7;
  s32 temp_r3_8;
  s32 temp_r4_2;
  s32 temp_r4_4;
  s32 temp_r5_5;
  s32 temp_r5_6;
  u8 temp_r5;
  u8 temp_r5_2;
  u8 temp_r5_3;
  u8 temp_r5_4;
  s32 temp_r6;
  u32 temp_r0;
  u32 temp_r0_3;
  u32 temp_r3_5_u;
  u32 temp_r3_6_u;
  u32 temp_r4_u;
  u8 temp_r6_2;
  u32 temp_r7;
  var_r29 = arg4;
  writeInfo.count = arg4;
  writeInfo.end = arg3 + arg4;
  *((volatile s32 *) arg5) = (s32) (var_r30 = 0);
  loop_1:
  if (var_r30 == 0)
  {
    var_r30 = (void *) (*arg1);
    goto loop_scan;
  }

  var_r30 = *((void **) (((u8 *) var_r30) + 0x20));
  if (var_r30 == ((void *) (*arg1)))
  {
    var_r30 = 0;
    goto loop_2;
  }
  goto loop_scan;
  loop_9:
  if (((u32) ((*((u32 *) (((u8 *) var_r30) + 0x18))) + 0x10000)) != 0xFFFF)
  {
    *((u32 *) (((u8 *) var_r30) + 8)) = *((u32 *) (((u8 *) var_r30) + 4));
    goto loop_2;
  }

  var_r30 = *((void **) (((u8 *) var_r30) + 0x20));
  loop_scan:
  if (((*((u16 *) var_r30)) & 1) == 0)
  {
    var_r30 = 0;
  }
  else
  {
    goto loop_9;
  }

  loop_2:
  if (var_r30 != 0)
  {
    temp_r7 = *((u32 *) (((u8 *) var_r30) + 0x18));
    if (temp_r7 != 0xFFFFFFFF)
    {
      if ((temp_r7 <= arg3) && (((u32) (temp_r7 + (*((u32 *) (((u8 *) var_r30) + 0x14))))) >= writeInfo.end))
      {
        temp_r5 = *((u8 *) (((u8 *) arg0) + 0x20));
        VFipf_memcpy(((u8 *) (*((void **) (((u8 *) var_r30) + 4)))) + ((arg3 - temp_r7) << temp_r5), arg2, writeInfo.count << temp_r5);
        temp_r3_2 = (*arg5) + var_r29;
        var_r29 = 0;
        *arg5 = temp_r3_2;
        *((u16 *) var_r30) |= 2;
        temp_r5_2 = *((u8 *) (((u8 *) arg0) + 0x20));
        temp_r6 = *((s32 *) (((u8 *) var_r30) + 0xC));
        temp_r3_3 = (s32) (((u8 *) (*((void **) (((u8 *) var_r30) + 4)))) + ((arg3 - (*((u32 *) (((u8 *) var_r30) + 0x18)))) << temp_r5_2));
        temp_r4_u = ((u32) temp_r3_3) + ((writeInfo.count - 1) << temp_r5_2);
        if (temp_r6 == 0)
        {
          *((s32 *) (((u8 *) var_r30) + 0xC)) = temp_r3_3;
          *((u32 *) (((u8 *) var_r30) + 0x10)) = temp_r4_u;
        }
        else
          if (((u32) temp_r3_3) < ((u32) temp_r6))
        {
          *((s32 *) (((u8 *) var_r30) + 0xC)) = temp_r3_3;
        }
        else
          if ((*((u32 *) (((u8 *) var_r30) + 0x10))) < temp_r4_u)
        {
          *((u32 *) (((u8 *) var_r30) + 0x10)) = temp_r4_u;
        }
      }
      else
        if ((temp_r7 >= arg3) && ((temp_r4_2 = *((s32 *) (((u8 *) var_r30) + 0x14)), ((u32) (temp_r7 + temp_r4_2)) <= writeInfo.end)))
      {
        temp_r5_3 = *((u8 *) (((u8 *) arg0) + 0x20));
        VFipf_memcpy(*((void **) (((u8 *) var_r30) + 4)), ((u8 *) arg2) + ((temp_r7 - arg3) << temp_r5_3), temp_r4_2 << temp_r5_3);
        temp_r3_4 = *((s32 *) (((u8 *) var_r30) + 0x14));
        var_r29 -= temp_r3_4;
        *arg5 += temp_r3_4;
        *((u16 *) var_r30) |= 2;
        *((s32 *) (((u8 *) var_r30) + 0xC)) = *((s32 *) (((u8 *) var_r30) + 4));
        *((u32 *) (((u8 *) var_r30) + 0x10)) = (*((u32 *) (((u8 *) var_r30) + 4))) + (((*((u32 *) (((u8 *) var_r30) + 0x14))) - 1) << (*((u8 *) (((u8 *) arg0) + 0x20))));
      }
      else
        if (((temp_r7 > arg3) && (temp_r7 < writeInfo.end)) && (((u32) (temp_r7 + (*((u32 *) (((u8 *) var_r30) + 0x14))))) >= writeInfo.end))
      {
        union { u32 u; s32 s; } countPun;
        u32 temp_r4_3;
        temp_r5_4 = *((u8 *) (((u8 *) arg0) + 0x20));
        VFipf_memcpy(*((void **) (((u8 *) var_r30) + 4)), ((u8 *) arg2) + ((temp_r7 - arg3) << temp_r5_4), (writeInfo.end - temp_r7) << temp_r5_4);
        countPun.s = (s32)writeInfo.count;
        temp_r4_3 = countPun.u + arg3;
        temp_r4_4 = temp_r4_3 - (*((u32 *) (((u8 *) var_r30) + 0x18)));
        var_r29 -= temp_r4_4;
        *arg5 += temp_r4_4;
        *((u16 *) var_r30) |= 2;
        temp_r5_5 = *((s32 *) (((u8 *) var_r30) + 4));
        temp_r3_5_u = temp_r5_5 + (((temp_r4_3 - 1) - (*((u32 *) (((u8 *) var_r30) + 0x18)))) << (*((u8 *) (((u8 *) arg0) + 0x20))));
        *((s32 *) (((u8 *) var_r30) + 0xC)) = temp_r5_5;
        temp_r0 = *((u32 *) (((u8 *) var_r30) + 0x10));
        if ((((s32) temp_r0) == 0) || (temp_r0 < temp_r3_5_u))
        {
          *((u32 *) (((u8 *) var_r30) + 0x10)) = temp_r3_5_u;
        }
      }
      else
        if (temp_r7 < arg3)
      {
        temp_r0_2 = *((s32 *) (((u8 *) var_r30) + 0x14));
        temp_r3_6_u = temp_r7 + temp_r0_2;
        if ((temp_r3_6_u > arg3) && (temp_r3_6_u <= writeInfo.end))
        {
          temp_r6_2 = *((u8 *) (((u8 *) arg0) + 0x20));
          temp_r3_7 = arg3 - temp_r7;
          VFipf_memcpy(((u8 *) (*((void **) (((u8 *) var_r30) + 4)))) + (temp_r3_7 << temp_r6_2), arg2, (temp_r0_2 - temp_r3_7) << temp_r6_2);
          temp_r3_8 = (*((u32 *) (((u8 *) var_r30) + 0x14))) - (arg3 - (*((u32 *) (((u8 *) var_r30) + 0x18))));
          *arg5 += temp_r3_8;
          var_r29 -= temp_r3_8;
          *((u16 *) var_r30) |= 2;
          temp_r5_6 = *((s32 *) (((u8 *) var_r30) + 0xC));
          temp_r0_3 = ((u32) (*((s32 *) (((u8 *) var_r30) + 4)))) + ((((*((u32 *) (((u8 *) var_r30) + 0x14))) - (arg3 - (*((u32 *) (((u8 *) var_r30) + 0x18))))) - 1) << (*((u8 *) (((u8 *) arg0) + 0x20))));
          if ((temp_r5_6 == 0) || (temp_r0_3 < ((u32) temp_r5_6)))
          {
            *((s32 *) (((u8 *) var_r30) + 0xC)) = (s32) temp_r0_3;
          }
          *((u32 *) (((u8 *) var_r30) + 0x10)) = (*((u32 *) (((u8 *) var_r30) + 4))) + (((*((u32 *) (((u8 *) var_r30) + 0x14))) - 1) << (*((u8 *) (((u8 *) arg0) + 0x20))));
        }
      }
    }
  }

  if ((var_r30 != 0) && (var_r29 != 0))
  {
    goto loop_1;
  }
  if (var_r29 != 0)
  {
    temp_r3 = volWriteSectors(arg0, (s32) arg2, arg3, writeInfo.count, (s32) arg5);
    if (temp_r3 != 0)
    {
      return temp_r3;
    }
  }
  return 0;
}

/* Flush all in-use pages in a circular cache-page list, returning the first flush error. */ /* Walks the circular cache-page list from its head, flushing every page that still carries the in-use flag until it loops back; returns the first flush error, or 0 when the list or volume flags say there is nothing to flush. */ extern "C" s32 vfFlushCachePageList(void *volume, void *pageList) {
    /* Flush all in-use pages in a circular cache-page list, returning the first flush error. */
    void *listHead = pageList;
    void *pageNode = pageList;
    u16 flags = *(u16 *)pageList;
    s32 result = 0;
    s32 volumeFlags;
    if ((flags & 1) == 0)
        return 0;
    volumeFlags = *(s32 *)((u8 *)volume + 0x1624);
    if ((volumeFlags & 1) || ((volumeFlags & 4) && (flags & 4)))
        return 0;
    do {
        s32 flushError;
        if ((*(u16 *)pageNode & 1) == 0)
            break;
        flushError = flushDirtyBlock(volume, pageNode);
        if (flushError != 0 && result == 0)
            result = flushError;
        pageNode = *(void **)((u8 *)pageNode + 0x20);
    } while (pageNode != listHead);
    return result;
}

#pragma dont_inline reset
/* Stores the page-cache settings on a VFiPFVolume: cacheObject (+0x162C),
   cacheBuffer (+0x1638), cachePages (+0x1628) and cacheExtra (+0x162A). */
/* Stores cache object/buffer pointers and page counts on a VFiPFVolume. */ extern "C" void vfSetVolumeCacheSettings(void *p_volume, s32 cacheObject, s32 cacheBuffer, s16 cachePages, s16 cacheExtra) {
    *(s32 *)((u8 *)p_volume + 0x162C) = cacheObject;
    *(s32 *)((u8 *)p_volume + 0x1638) = cacheBuffer;
    *(s16 *)((u8 *)p_volume + 0x1628) = cachePages;
    *(s16 *)((u8 *)p_volume + 0x162A) = cacheExtra;
}

/* Sets how many sectors a volume reads at a time; a zero setting is ignored. */ extern "C" void vfSetCacheSectors(void *volume, s32 cacheSectors) {
    /* Set how many sectors a volume reads at a time; a zero setting is ignored. */
    if (cacheSectors != 0) {
        *(s32 *)((u8 *)volume + 0x163C) = cacheSectors;
    }
}

/* Sets a volume's sectors-per-cluster (+0x1640); a zero value leaves it unchanged. */
/* Sets a volume's sectors-per-cluster (+0x1640); a zero value leaves it unchanged. */ extern "C" void vfSetSectorsPerCluster(void *volume, s32 sectorsPerCluster) {
    if (sectorsPerCluster != 0) {
        *(s32 *)((u8 *)volume + 0x1640) = sectorsPerCluster;
    }
}

extern "C" s32 fn_800A7774(void *, void *, void *, void *, u16, void *, s32);
extern "C" s32 VFiPFCACHE_InitCaches(void *context) {
    /* Initialize the primary and secondary page-file caches for a VFi context. */
    struct CacheHdr1624 *cacheHeader = (struct CacheHdr1624 *)((u8 *)context + 0x1624);
    cacheHeader->flags &= ~1U;
    cacheHeader->flags |= 2U;
    cacheHeader->flags &= ~4U;

    s32 totalPages = (s32)cacheHeader->count + (s32)cacheHeader->extra;
    vfMemset((const char *)*(void **)((u8 *)context + 0x1638), 0, totalPages << 9);

    s32 result = fn_800A7774(context, (u8 *)context + 0x1630,
                             *(void **)((u8 *)context + 0x162C),
                             *(void **)((u8 *)context + 0x1638),
                             *(u16 *)((u8 *)context + 0x1628),
                             *(void **)((u8 *)context + 0x163C), 1);
    if (result != 0) {
        return result;
    }

    u16 secondCount = *(u16 *)((u8 *)context + 0x1628);
    void *base = *(void **)((u8 *)context + 0x162C);
    s32 status = fn_800A7774(context, (u8 *)context + 0x1634,
                             (u8 *)base + secondCount * 0x28,
                             (u8 *)*(void **)((u8 *)context + 0x1638) + (secondCount << 9),
                             *(u16 *)((u8 *)context + 0x162A),
                             *(void **)((u8 *)context + 0x1640), 0);
    return status & ((-status | status) >> 31);
}

extern "C" s32 VFiPFCACHE_AcquirePage(void *arg0, void **arg1, u32 arg2, void **arg3, s32 *arg4);
#pragma scheduling on
/* Returns a page from the volume's FAT-page cache for the requested sector; if the volume has no FAT-page list, initializes the base cache object from the cache buffer and returns that object instead. */
extern "C" s32 vfGetFatPage(void *volume, s32 sector, void **outPage, s32 *cached) {
    struct VolumeCacheInfo {
        u8 pad0[0x162C];
        void *cacheObject;
        s32 fatPageList;
        s32 dataPageList;
        void *cacheBuffer;
    };
    struct VolumeCacheInfo *vol = (struct VolumeCacheInfo *)volume;
    s32 result;
    if (vol->fatPageList == 0) {
        *(s32 *)((u8 *)vol->cacheObject + 4) = (s32)vol->cacheBuffer;
        *(s32 *)((u8 *)vol->cacheObject + 8) = (s32)vol->cacheBuffer;
        *outPage = vol->cacheObject;
        return 0;
    }
    result = VFiPFCACHE_AcquirePage(volume, (void **)&vol->fatPageList, (u32)sector, outPage, cached);
    return result & ((s32)(-result | result) >> 31);
}
extern "C" s32 VFiPFCACHE_AcquirePage(void *, void **, u32, void **, s32 *);
/* Take a page of the volume's file-data cache covering `sector` (the page list head
 * is at volume+0x1634) and hand it back in *outPage; *cachedFlagPtr tells whether a
 * page already covered the sector.  A volume with no data-page list has not set its
 * cache up yet: the base cache object's links are seeded from the cache buffer, that
 * object is returned as the page and the call succeeds.  Otherwise the result of the
 * acquire is passed through unchanged. */
extern "C" s32 vfClaimCachePage(s32 volume, void **sector, s32 *outPage, s32 cached, s32 *unused) {
    struct VolumeCacheInfo {
        u8 pad0[0x162C];
        void *cacheObject;  /* the volume's base cache object */
        s32 fatPageList;    /* head of the FAT-page list */
        s32 dataPageList;   /* head of the file-data page list */
        void *cacheBuffer;  /* memory the cache pages live in */
    };
    struct VolumeCacheInfo *vol = (struct VolumeCacheInfo *)volume;
    s32 pageResult;
    if (vol->dataPageList == 0) {
        *(s32 *)((u8 *)vol->cacheObject + 4) = (s32)vol->cacheBuffer;
        *(s32 *)((u8 *)vol->cacheObject + 8) = (s32)vol->cacheBuffer;
        *outPage = (s32)vol->cacheObject;
        return 0;
    }
    pageResult = VFiPFCACHE_AcquirePage((void *)volume, (void **)&vol->dataPageList, (u32)sector, (void **)outPage, (s32 *)cached);
    return pageResult & ((s32)(-pageResult | pageResult) >> 31);
}

extern "C" void VFiPFCACHE_FreeFATPage(void *cache, void *pagePtr) {
    u8 *page = (u8 *)pagePtr;
    void *head = *(void **)((u8 *)cache + 0x1630);
    void *nextHead;
    void *tail;
    if (head == 0)
        return;
    *(u32 *)(page + 0xC) = 0;
    *(u16 *)page &= 0xFFFC;
    *(u32 *)(page + 0x10) = 0;
    *(u32 *)(page + 0x18) = -1;
    *(u32 *)(page + 0x1C) = 0;
    head = *(void **)((u8 *)cache + 0x1630);
    if (pagePtr == head) {
        *(void **)((u8 *)cache + 0x1630) = *(void **)(page + 0x20);
        return;
    }
    if (pagePtr == *(void **)((u8 *)head + 0x24))
        return;
    *(void **)(*(u8 **)(page + 0x24) + 0x20) = *(void **)(page + 0x20);
    *(void **)(*(u8 **)(page + 0x20) + 0x24) = *(void **)(page + 0x24);
    nextHead = *(void **)((u8 *)cache + 0x1630);
    *(void **)(page + 0x20) = nextHead;
    tail = *(void **)((u8 *)cache + 0x1630);
    *(void **)(page + 0x24) = *(void **)((u8 *)tail + 0x24);
    *(void **)((u8 *)nextHead + 0x24) = pagePtr;
    *(void **)(*(u8 **)(page + 0x24) + 0x20) = pagePtr;
}

extern "C" void VFiPFCACHE_FreeFATPage_800A8E10(void *cache, void *pagePtr) {
    /* The SDK's VFiPFCACHE_FreeDataPage (pf_cache.h): clears a data cache page and
     * removes or relinks it in the volume's data-page list at cache+0x1634. The
     * address suffix only marks it apart from the SDK's VFiPFCACHE_FreeFATPage at
     * 0x800A8D80, which works on the FAT-list at +0x1630; the two bodies differ
     * only in that list offset. */
    u8 *page = (u8 *)pagePtr;
    void *head = *(void **)((u8 *)cache + 0x1634);
    void *nextHead;
    void *tail;
    if (head == 0)
        return;
    *(u32 *)(page + 0xC) = 0;
    *(u16 *)page &= 0xFFFC;
    *(u32 *)(page + 0x10) = 0;
    *(u32 *)(page + 0x18) = -1;
    *(u32 *)(page + 0x1C) = 0;
    head = *(void **)((u8 *)cache + 0x1634);
    if (pagePtr == head) {
        *(void **)((u8 *)cache + 0x1634) = *(void **)(page + 0x20);
        return;
    }
    if (pagePtr == *(void **)((u8 *)head + 0x24))
        return;
    *(void **)(*(u8 **)(page + 0x24) + 0x20) = *(void **)(page + 0x20);
    *(void **)(*(u8 **)(page + 0x20) + 0x24) = *(void **)(page + 0x24);
    nextHead = *(void **)((u8 *)cache + 0x1634);
    *(void **)(page + 0x20) = nextHead;
    tail = *(void **)((u8 *)cache + 0x1634);
    *(void **)(page + 0x24) = *(void **)((u8 *)tail + 0x24);
    *(void **)((u8 *)nextHead + 0x24) = pagePtr;
    *(void **)(*(u8 **)(page + 0x24) + 0x20) = pagePtr;
}

#pragma dont_inline on
/* Reads the cached FAT-list page for `sector` (the page cache anchored at volume+0x1630) and hands it back via *pageOut; returns the error code, or 0 on success. */ extern "C" s32 VFiPFCACHE_ReadFatListPage(void *volume, u32 sector, void **pageOut) {
    /* VFiPFCACHE_ReadFATPage: read the FAT-list page (+0x1630) for `sector`, hand it back via *pageOut; 0 on success. */
    s32 error = VFiPFCACHE_DoReadPage(volume, (s32)((u8 *)volume + 0x1630), (s32)sector, (s32)pageOut, 0);
    return error & ((s32)(-error | error) >> 31);
}
#pragma dont_inline reset

extern "C" s32 VFiPFCACHE_DoReadPage(void *, s32, s32, s32, s32);
extern "C" s32 VFiPFCACHE_DoReadNumSector(void *, s32, s32, u32, s32, s32);
/* Read the data-page-list (+0x1634) cache page for `sector` via VFiPFCACHE_DoReadPage, claiming it under `claimPage`, and return its result unchanged (the sign mask is an identity for every value). */ extern "C" s32 cacheReadDataPage(void *cache, s32 sector, s32 pageOut, s32 claimPage, s32 unused) {
    /* Read a page via the data-page list (+0x1634); return the result clamped to <= 0. */
    s32 result = VFiPFCACHE_DoReadPage(cache, (s32)((u8 *)cache + 0x1634), sector, pageOut, claimPage);
    return result & ((s32)(-result | result) >> 31);
}

extern "C" s32 VFiPFCACHE_DoReadPageWithWriteBack(void *, s32, s32, s32, s32);
/* VFiPFCACHE_ReadDataPageAndFlushIfNeeded of the VF SDK: read the data-cache page
   holding `sector` (the file-data page list at volume+0x1634), flushing a changed page
   of another file first, and hand it back through *pageOut - claimed for the volume's
   current file when `claim` is set.  Returns 0 on success, else the cache's error. */
extern "C" s32 VFiPFCACHE_ReadDataPageFlushIfNeeded(void *volume, s32 sector, s32 pageOutAddr, s32 claim) {
    s32 result = VFiPFCACHE_DoReadPageWithWriteBack(volume, (s32)((u8 *)volume + 0x1634), sector, pageOutAddr, claim);
    return result & ((s32)(-result | result) >> 31);
}

/* Reads data sectors through the cache page at +0x1634, returning 0 on success or 0x10 if the sector is out of range. */
extern "C" s32 VFiPFCACHE_WriteDataNumSectorAndFreeIfNeeded(void *cache, void *buffer, u32 sector, s32 sectorCount, s32 sectorsWritten) {
    s32 result;
    if (sector >= *(u32 *)((u8 *)cache + 8))
        return 0x10;
    result = ((s32 (*)(void *, s32, s32, u32, s32, s32))VFiPFCACHE_DoReadNumSector)(cache, (s32)((u8 *)cache + 0x1634), (s32)buffer, sector, sectorCount, sectorsWritten);
    return result & ((-result | result) >> 31);
}

extern "C" s32 touchCachePage(void *, void *, s32, s32);
/* Moves a page to the front of the volume's FAT-sector cache list and marks it dirty without a timestamp; returns 1 when that failed. */ extern "C" s32 VFiPFCACHE_TouchFatListPage(void *volume, s32 page) {
    /* Touch a FAT-list cache page (list at volume+0x1630) without a timestamp
       through the core page routine; 0 on success. */
#define Cache_TouchPage touchCachePage
    s32 result = Cache_TouchPage(volume, (u8 *)volume + 0x1630, page, 0);
    return result & ((s32)(-result | result) >> 31);
#undef Cache_TouchPage
}

extern "C" s32 VFiPFCACHE_TouchPageForWrite(void *volume, s32 page, s32 setTimestamp) {
    /* Mark a data-cache page dirty after a write and flush it when required;
       a negative status is clamped to 0. */
    s32 result = touchCachePage(volume, (u8 *)volume + 0x1634, page, setTimestamp);
    return result & ((s32)(-result | result) >> 31);
}

extern "C" s32 VFiPFCACHE_WriteSector(void *, void *, s32, u32);
extern "C" s32 VFiPFCACHE_SearchForPage(s32, s32, s32);
extern "C" s32 vfFlushCachePageList(void *, void *);
// Writes a FAT sector via the volume's FAT cache, returning 0 on success, 0x10 if out of range, or -1 on error.
extern "C" s32 VFiPFCACHE_WriteFATSectorAndFreeIfNeeded(void *volume, s32 buffer, u32 sector) {
    s32 result;
    if (sector >= *(u32 *)((u8 *)volume + 8))
        return 0x10;
    result = VFiPFCACHE_WriteSector(volume, (u8 *)volume + 0x1630, buffer, sector);
    return result & ((s32)(-result | result) >> 31);
}

extern "C" s32 fn_800A8730(void *, u32 *, void *, u32, s32, s32 *);
extern "C" s32 VFiPFCACHE_WriteDataNumSectorAndFreeIfNeeded_800A9098(void *volume, void *buffer, u32 sector, s32 sectorCount, s32 sectorsWritten) {
    s32 result;
    if (sector >= *(u32 *)((u8 *)volume + 8))
        return 0x10;
    result = ((s32 (*)(void *, s32, s32, u32, s32, s32))fn_800A8730)(volume, (s32)((u8 *)volume + 0x1634), (s32)buffer, sector, sectorCount, sectorsWritten);
    return result & ((-result | result) >> 31);
}

/* Look for the file-data cache page (list head at volume+0x1634) that covers `sector`
 * without reading anything in; the page node, or NULL, comes back in r3 and callers
 * pick it up with a function-pointer cast. */
extern "C" void VFiPFCACHE_SearchForCachedPage(void *volume, s32 sector) {
    VFiPFCACHE_SearchForPage((s32)volume, *(s32 *)((u8 *)volume + 0x1634), sector);
}

/* Flush this volume's in-use cache pages (dirty field at +0x1630) and pass back the first flush error. */ extern "C" s32 vfFlushFatPages(void *volume) {
    /* Flush this volume's in-use cache pages and pass back the first error code. */
    s32 firstError = ((s32 (*)(void *, s32))vfFlushCachePageList)(volume, *(s32 *)((u8 *)volume + 0x1630));
    return firstError & ((s32)(-firstError | firstError) >> 31);
}

/* Write back every dirty data-cache page of the volume whose owner signature (+0x1C, at the list head volume+0x1634 and along p_next) is 0 or matches `signature`; stop at the first I/O error. Used by file close to push a file's cached pages to disk. */ extern "C" s32 vfFlushDataCacheSpecific(void *p_vol, u32 signature) {
    s32 result = 0;
    void *page;
    void *next;
    if (*(u32 *)((u8 *)p_vol + 0x1624) & 7) {
        page = *(void **)((u8 *)p_vol + 0x1634);
        if (*(u32 *)((u8 *)page + 0x1C) == 0 || *(u32 *)((u8 *)page + 0x1C) == signature) {
            result = ((s32 (*)(void *, void *))flushDirtyBlock)(p_vol, page);
            if (result != 0) return result;
        }
        next = *(void **)((u8 *)page + 0x20);
        while (next != page) {
            if (*(u32 *)((u8 *)next + 0x1C) == 0 || *(u32 *)((u8 *)next + 0x1C) == signature) {
                result = ((s32 (*)(void *, void *))flushDirtyBlock)(p_vol, next);
                if (result != 0) return result;
            }
            next = *(void **)((u8 *)next + 0x20);
        }
    }
    return result;
}

struct CachePage {
    s32 next;
    s32 prev;
    u32 pad[5];
};
extern "C" s32 VFiPFCACHE_FlushAllCaches(void *volume) {
    /* Flush all dirty pages in both volume cache lists (FAT at +0x1630, data at +0x1634);
     * return 0 on success or the first/last nonzero flush error. */
    s32 result;

    result = ((s32 (*)(void *, s32))vfFlushCachePageList)(volume, *(s32 *)((u8 *)volume + 0x1630));
    if (result != 0) {
        return result;
    }
    result = ((s32 (*)(void *, s32))vfFlushCachePageList)(volume, *(s32 *)((u8 *)volume + 0x1634));
    return result & ((s32)(-result | result) >> 31);
}

/* Free all cached pages of a virtual-file volume: repeatedly take the head of the
 * FAT-page and data-page circular lists while it is still marked in use, clear its
 * state, and unlink/reinsert it just before the head so it becomes the free tail. */
extern "C" void VFiPFCACHE_FreeAllCaches(void *volumeArg) {
    struct VFPage {
        volatile u16 flags;
        u16 unk2;
        u8 *buffer;
        u8 *data;
        u32 changedFrom;
        u32 changedTo;
        u32 sectors;
        u32 first;
        u32 owner;
        VFPage *next;
        VFPage *prev;
    };
    struct VFVol {
        u8 pad[0x1630];
        VFPage *fatHead;
        VFPage *dataHead;
    };
    VFVol *volume = (VFVol *)volumeArg;
    struct HHead { VFPage *p; } headHolder;
    VFPage **headSlot = &headHolder.p;
    VFPage *fatPage;
    VFPage *dataPage;

    while (fatPage = volume->fatHead, fatPage->flags & 1) {
        if (fatPage != 0) {
            fatPage->flags &= ~3;
            fatPage->changedFrom = 0;
            fatPage->changedTo = 0;
            fatPage->first = -1;
            fatPage->owner = 0;
            *headSlot = volume->fatHead;
            if (fatPage == *headSlot) {
                volume->fatHead = fatPage->next;
            } else if (fatPage != (*headSlot)->prev) {
                fatPage->prev->next = fatPage->next;
                fatPage->next->prev = fatPage->prev;
                *headSlot = volume->fatHead;
                fatPage->next = *headSlot;
                fatPage->prev = volume->fatHead->prev;
                (*headSlot)->prev = fatPage;
                fatPage->prev->next = fatPage;
            }
        }
    }

    while (dataPage = volume->dataHead, dataPage->flags & 1) {
        if (dataPage != 0) {
            dataPage->flags &= ~3;
            dataPage->changedFrom = 0;
            dataPage->changedTo = 0;
            dataPage->first = -1;
            dataPage->owner = 0;
            *headSlot = volume->dataHead;
            if (dataPage == *headSlot) {
                volume->dataHead = dataPage->next;
            } else if (dataPage != (*headSlot)->prev) {
                dataPage->prev->next = dataPage->next;
                dataPage->next->prev = dataPage->prev;
                *headSlot = volume->dataHead;
                dataPage->next = *headSlot;
                dataPage->prev = volume->dataHead->prev;
                (*headSlot)->prev = dataPage;
                dataPage->prev->next = dataPage;
            }
        }
    }
}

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

/* Keep the stream's "which cluster of the file is being read" hint in step with
 * the position a read has just reached.
 *
 * `diskSector` is the sector of the volume the position now reads from; the
 * handle's own sector field says which sector of the file that is.  A position
 * that lands exactly on a cluster boundary has just left the cluster before it,
 * so the hint steps one sector back; a position at the start of the file has no
 * cluster to remember and both words go back to 0.
 */
extern "C" void VFiPFCLUSTER_UpdateLastAccessCluster(void *handle, s32 diskSector) {
    s32 pos;        /* byte position in the file */
    s32 fileSector; /* which sector of the file that is */
    u8 *vol;        /* the volume the file is read through */

    pos = VF_HANDLE_POS(handle);
    if (pos == 0) {
        /* Nothing has been read yet, so there is no cluster to start from. */
        VF_STREAM_LAST_CLUSTER(handle) = 0;
        VF_STREAM_LAST_CLUSTER_INDEX(handle) = 0U;
        return;
    }
    if (handle == 0) vol = 0;
    else vol = VF_STREAM_VOLUME(VF_HANDLE_STREAM(handle));

    /* On a sector boundary, and that sector starts a cluster: the read has just
     * moved on, so the cluster touched last is the one before it. */
    if (!(pos & (VF_VOL_SECTOR_SIZE(vol) - 1))) {
        fileSector = VF_HANDLE_SECTOR(handle);
        if (!(fileSector & (VF_VOL_SECTORS_PER_CLUSTER(vol) - 1))) {
            if (fileSector == 0) return; /* the file's very first cluster */
            VF_STREAM_LAST_CLUSTER_INDEX(handle) = (u32)((u32)(fileSector - 1) >> VF_VOL_CLUSTER_SHIFT(vol));
            VF_STREAM_LAST_CLUSTER(handle) = (s32)(((u32)((diskSector - 1) - VF_VOL_DATA_START(vol)) >> VF_VOL_CLUSTER_SHIFT(vol)) + VF_FAT_FIRST_CLUSTER);
            return;
        }
    }
    VF_STREAM_LAST_CLUSTER_INDEX(handle) = (u32)((u32)VF_HANDLE_SECTOR(handle) >> VF_VOL_CLUSTER_SHIFT(vol));
    VF_STREAM_LAST_CLUSTER(handle) = (s32)(((u32)(diskSector - VF_VOL_DATA_START(vol)) >> VF_VOL_CLUSTER_SHIFT(vol)) + VF_FAT_FIRST_CLUSTER);
}

extern "C" s32 VFiPFFAT_TraceClustersChain(void *, s32, s32 *);
extern "C" s32 vfFatGetEndOfChainMarker(void *);
extern "C" s32 VFiPFFAT_SeekCluster(void *, u32, s32, s32 *, u32 *, s32);
#pragma push
#pragma use_lmw_stmw off
/* Compute the byte length of a file's FAT cluster-chain tail for VFiPFFILE_p_finfo
 * and write it through *out.  `handle` is a file handle whose stream (+0x08) holds
 * the first cluster (+0x270), the file size (+0x264), a cached cluster step count
 * (+0x14) and the volume (+0x268).  Returns 0x26 when the stream is not in use and
 * open, 0 on success, or an error from one of the FAT chain helpers. */
/* Compute the byte length of a file's FAT cluster-chain tail for VFiPFFILE_p_finfo and write it through *out; returns 0x26 when the stream is closed, 0 on success, or a FAT-helper error. */ extern "C" s32 VFiPFFAT_GetChainTailBytes(void *handle, void *out) {
    volatile s32 *pResult = (volatile s32 *)out;
    u8 *stream;
    void *volume;
    u32 firstCluster;
    u32 clusterBytes;
    s32 allocBytes;
    u32 fileSize;
    u32 totalBytes;
    s32 error;
    u32 chainEndCluster;
    u32 currentCluster;
    s32 clustersWalked;
    struct ChainScratch { u32 nextCluster; u32 walkCluster; u32 foundCluster; } scratch;

    *pResult = 0;
    stream = (u8 *)*(u32 *)((u8 *)handle + 8);
    if ((*(u32 *)stream & 1) == 0 || (*(u32 *)stream & 2) == 0)
        return 0x26;

    if (handle == 0)
        volume = 0;
    else
        volume = *(void **)(stream + 0x268);

    firstCluster = *(u32 *)(stream + 0x270);
    clusterBytes = (u32)*(u16 *)volume << *((u8 *)volume + 0x21);
    if (firstCluster != 0) {
        fileSize = *(u32 *)(stream + 0x264);
        u32 remainder = fileSize % clusterBytes;
        s32 clusterSteps = *(s32 *)(stream + 0x14);
        allocBytes = fileSize + (remainder != 0 ? clusterBytes - remainder : 0);

        if (clusterSteps != 0) {
            totalBytes = (u32)(clusterSteps + 1) * clusterBytes;
            goto finish;
        }

        if (fileSize != 0) {
            error = VFiPFFAT_SeekCluster(stream + 4, firstCluster, fileSize,
                                (s32 *)&scratch.foundCluster, &scratch.walkCluster, (s32)stream);
            if (error != 0)
                return error;
        } else {
            scratch.walkCluster = firstCluster;
        }
        chainEndCluster = (u32)vfFatGetEndOfChainMarker(volume);
        currentCluster = scratch.walkCluster;
        clustersWalked = 0;
        while (currentCluster != chainEndCluster) {
            clustersWalked++;
            error = VFiPFFAT_TraceClustersChain(volume, (s32)currentCluster,
                                                (s32 *)&scratch.nextCluster);
            if (error != 0)
                return error;
            currentCluster = scratch.nextCluster;
            scratch.walkCluster = currentCluster;
        }
        totalBytes = (u32)allocBytes + (u32)clustersWalked * clusterBytes;
finish:
        *pResult = (s32)(totalBytes - (u32)allocBytes);
    }
    return 0;
}
#pragma pop

#pragma push
#pragma opt_common_subs off
/* Looks one directory entry up for a file-info block: builds the requested path, asks the FAT layer for the entry at the current directory index, then copies that entry's time/date/size, attribute and 8.3 name into the block, preferring the volume's five-slot cache when it already knows the entry. */
extern "C" s32 getEntryInfo(void *fileInfo) {
    struct Local {
        u32 entryIndex;      /* out: index of the directory entry found */
        s32 entrySector;     /* out: sector/offset of that entry */
        u8 path[0x10];       /* PF path context holding the requested name */
        u8 temp[0x10];       /* scratch for the entry iterator */
        u8 input[0x38];      /* directory-iterator state */
        u8 parsed[0x240];    /* the parsed on-disc directory entry */
    } local;

    u8 *info = (u8 *)fileInfo;   /* the caller's file-info block being filled in */
    s32 result;
    s32 index;
    s32 offset;
    u32 key0;
    u32 key1;
    u16 key2;
    u8 *volume;

    local.entrySector = 0;
    local.entryIndex = 0;
    index = 0;
    if ((M2C_FIELD(fileInfo, u32 *, 0x14) & 1) == 1) {
        result = initPathStringRange(local.path, (s32)(info + 0x1C), 1);
    } else {
        result = initPathStringRange(local.path, (s32)(info + 0x444), 2);
    }
    if (result != 0) {
        return result;
    }
    setPathLocalStr(local.path, info + 0x1C);
    while (local.entryIndex < 0xF423F) {
        if (M2C_FIELD(fileInfo, u32 *, 0x10) >= 0xF423F) {
            return 10;
        }
        *(s32 *)(local.parsed + 0x234) = M2C_FIELD(fileInfo, s32 *, 0xC);
        VFiPFENT_InitIterator(local.input, local.temp,
                    (s32)M2C_FIELD(fileInfo, void **, 8),
                    (s32)(local.parsed + 0x234));
        result = ((s32 (*)(void *, void *, s32, s32, s32, s32, s32 *, s32 *))findVFiPDirectoryEntry)(
            local.input, local.parsed, (s32)M2C_FIELD(fileInfo, u32 *, 0x10),
            (s32)local.path, (s32)M2C_FIELD(fileInfo, u8 *, 0x1B), 0,
            &local.entrySector, (s32 *)&local.entryIndex);
        if (result != 0) {
            return result;
        }
        M2C_FIELD(fileInfo, u32 *, 0x10) = local.entryIndex + 1;
        if ((local.entryIndex - 0xF0000) == 0x423F) {
            return 3;
        }
        break;
    }

    strCopyBytes((char *)(info + 0x22D), (char *)(local.parsed + 0x20E));
    if ((M2C_FIELD(fileInfo, u32 *, 0x14) & 2) == 2) {
        ((s32 (*)(s16 *, s32))VFiPFPATH_transformInUnicode)(
            (s16 *)(info + 0x64C), (s32)(info + 0x22D));
    }

    if (*(u16 *)local.parsed != 0) {
        if ((((u32)vfManagerBlock[0x60 / 4] & 2U) == 2U)) {
            vfManagerBlock[0x60 / 4] = (vfManagerBlock[0x60 / 4] & ~3) | 1;
            VFiPFPATH_transformFromUnicodeToNormal(
                (u16 *)(info + 0x23A), (u16 *)local.parsed);
            vfManagerBlock[0x60 / 4] = (vfManagerBlock[0x60 / 4] & ~3) | 2;
        } else {
            VFiPFPATH_transformFromUnicodeToNormal(
                (u16 *)(info + 0x23A), (u16 *)local.parsed);
        }
        if ((M2C_FIELD(fileInfo, u32 *, 0x14) & 2) == 2) {
            strCopyWide((u16 *)(info + 0x666), (u16 *)local.parsed);
        }
    } else {
        info[0x23A] = 0;
        if ((M2C_FIELD(fileInfo, u32 *, 0x14) & 2) == 2) {
            *(u16 *)(info + 0x666) = 0;
        }
    }

    volume = (u8 *)M2C_FIELD(fileInfo, void **, 8);
    if (*(s32 *)(volume + 0x161C) != 0) {
        key0 = *(u32 *)(local.parsed + 0x22C);
        key1 = *(u32 *)(local.parsed + 0x238);
        index = 0;
        key2 = *(u16 *)(local.parsed + 0x23C);
        offset = 0;
        while (index < 5) {
            u8 *cacheEntry = volume + offset;
            u32 flags = *(u32 *)(cacheEntry + 0x40);
            if ((flags & 1) != 0 && (flags & 2) != 0 &&
                key0 == *(u32 *)(cacheEntry + 0x2A8) &&
                key1 == *(u32 *)(cacheEntry + 0x2B4) &&
                key2 == *(u16 *)(cacheEntry + 0x2B8)) {
                *(u32 *)(info + 0x228) = *(u32 *)((volume + 0x2A4) + (index * 0x29C));
                *(u16 *)(info + 0x224) = *(u16 *)((u8 *)M2C_FIELD(fileInfo, void **, 8) + index * 0x29C + 0x2A0);
                *(u16 *)(info + 0x226) = *(u16 *)((u8 *)M2C_FIELD(fileInfo, void **, 8) + index * 0x29C + 0x2A2);
                info[0x22C] = ((u8 *)M2C_FIELD(fileInfo, void **, 8))[index * 0x29C + 0x298];
                info[0x18] = ((u8 *)M2C_FIELD(fileInfo, void **, 8))[index * 0x29C + 0x286];
                info[0x19] = ((u8 *)M2C_FIELD(fileInfo, void **, 8))[index * 0x29C + 0x287];
                info[0x1A] = ((u8 *)M2C_FIELD(fileInfo, void **, 8))[index * 0x29C + 0x288];
                break;
            }
            offset += 0x29C;
            index++;
        }
    }

    if (*(s32 *)((u8 *)M2C_FIELD(fileInfo, void **, 8) + 0x161C) == 0 || index == 5) {
        *(u32 *)(info + 0x228) = *(u32 *)(local.parsed + 0x228);
        *(u16 *)(info + 0x224) = *(u16 *)(local.parsed + 0x224);
        *(u16 *)(info + 0x226) = *(u16 *)(local.parsed + 0x226);
        info[0x22C] = local.parsed[0x21C];
        info[0x18] = local.parsed[0x20A];
        info[0x19] = local.parsed[0x20B];
        info[0x1A] = local.parsed[0x20C];
    }
    return 0;
}

extern "C" void vfPathSplitDriveAndNameAllowWildcards(s32, s32, s32, s32);
extern "C" void resolvePathToFatEntry(s32, s32, s32, s32);
extern "C" void getNamesFromPathToken(char *, u16 *, void *);
/* Resolve `path` on `volume` to its entry and fill the caller's info record:
 * split the path, look the entry up, require a directory entry (attribute
 * 0x10), copy its cluster/size fields, then store its short and long names in
 * the encoding the path token uses and hand the record to the finalizer. */
extern "C" s32 getEntryInfoFromPath(void *volume, s32 path, s32 indexByte, void *pInfo) {
    u32 scratch[0xB4];

    s32 result = ((s32 (*)(s32, void *, void *))vfPathSplitDriveAndNameAllowWildcards)(
        path, (u8 *)scratch + 0x10, scratch);
    if (result != 0)
        return result;

    result = ((s32 (*)(void *, void *, s32, void *))resolvePathToFatEntry)(
        (u8 *)scratch + 0x20, (u8 *)scratch + 0x90, (s32)volume,
        (u8 *)scratch + 0x10);
    if (result != 0)
        return result;

    if ((((u8 *)scratch)[0x2AC] & 0x10) == 0)
        return 0x14;

    register s32 zero = 0;
    *(s32 *)((u8 *)pInfo + 0xC) = *(s32 *)((u8 *)scratch + 0x2C4);
    *(s32 *)((u8 *)pInfo + 0x10) = zero;
    *(s32 *)((u8 *)pInfo + 8) = *(s32 *)((u8 *)scratch + 0x2BC);
    *((s8 *)pInfo + 0x1B) = (s8)indexByte;
    *(s32 *)((u8 *)pInfo + 0x14) = zero;

    if ((u32)getStrPosCode(scratch) == 1U) {
        ((void (*)(void *, void *, void *))getNamesFromPathToken)(
            (u8 *)pInfo + 0x1C, (void *)zero, scratch);
        *(s32 *)((u8 *)pInfo + 0x14) |= 1;
    } else {
        ((void (*)(void *, void *, void *))getNamesFromPathToken)(
            (u8 *)pInfo + 0x1C, (u16 *)((u8 *)pInfo + 0x444), scratch);
        *(s32 *)((u8 *)pInfo + 0x14) |= 2;
    }

    return getEntryInfo(pInfo);
}

#pragma pop
extern "C" void VFiPFDIR_FinalizeAllDirs(u8 *volumeState) {
    /* Reset per-directory state for all 3 directory slots and clear the volume's cached-directory flags/count. */
    u16 dirIndex;

    for (dirIndex = 0; dirIndex < 3; dirIndex++) {
        u8 *directory = volumeState + dirIndex * 0x280;
        *(s32 *)(directory + 0xE3C) = 0;
        vfFinalizeFile(directory + 0xE44);
    }
    *(u32 *)(volumeState + 0x15BC) &= ~1U;
    *(u32 *)(volumeState + 0x15DC) &= ~1U;
    *(u32 *)(volumeState + 0x15FC) &= ~1U;
    *(s32 *)(volumeState + 0x1620) = 0;
}

#pragma use_lmw_stmw off
#pragma dont_inline on
/* Open a file by path on the current VF volume, returning status and filling file info on success. */
extern "C" s32 openFileByPath(void *path, s32 indexByte, s32 info) {
    void *vol;
    s32 result;

    vol = ((void *(*)(void))getVolumeByPath)();
    vfLockAcquire((u8 *)vol + 0x1F90);
    result = VFiPFVOL_UpdateMountState(vol);
    if (result != 0) {
        vfLockRelease((void *)((volatile u8 *)vol + 0x1F90));
        vfManagerBlock[16] = result;
        *(s32 *)((u8 *)vol + 0x1F80) = result;
        return result;
    }
    result = getEntryInfoFromPath(vol, (s32)path, indexByte, (void *)info);
    if (result != 0) {
        *(s32 *)((u8 *)info + 8) = 0;
        vfManagerBlock[16] = result;
        *(s32 *)((u8 *)vol + 0x1F80) = result;
    }
    vfLockRelease((void *)((volatile u8 *)vol + 0x1F90));
    return result;
}
#pragma dont_inline reset
#pragma use_lmw_stmw on

#pragma dont_inline on
#pragma push
#pragma opt_common_subs off
// Ensure the file handle's volume is ready, then resolve/refresh the file state.
// Holds the volume lock (vol + 0x1F90) across the operation, stores the result
// as the last VF error (vfManagerBlock[16] and vol + 0x1F80), and returns it.
extern "C" void *openFileByInfo(void *fileInfo) {
    void *volume;
    s32 result;

    volume = *(void **)((u8 *)fileInfo + 8);
    vfLockAcquire((u8 *)volume + 0x1F90);
    result = VFiPFVOL_UpdateMountState(volume);
    if (result != 0) {
        vfLockRelease((u8 *)volume + 0x1F90);
        vfManagerBlock[16] = result;
        *(s32 *)((u8 *)volume + 0x1F80) = result;
        return (void *)result;
    }
    result = getEntryInfo(fileInfo);
    if (result != 0) {
        vfManagerBlock[16] = result;
        *(s32 *)((u8 *)volume + 0x1F80) = result;
    }
    vfLockRelease((u8 *)volume + 0x1F90);
    return (void *)result;
}
#pragma pop
#pragma dont_inline reset
extern "C" s32 VFiPFFAT_FormatShortNameField(void *, void *, s32);
#define RET_fn_800B3BEC s32
extern "C" RET_fn_800B3BEC getFatShortName(u8 *, u8 *, u8);
extern "C" s32 vfPathCmpNameUni(s32, s32);
extern "C" s32 VFiPFPATH_cmpName(void *, s32, s32);
#pragma push
#pragma use_lmw_stmw off
/* Check a candidate FAT directory entry against a requested name and attribute filter.
 * Returns 0 on match, 1 when rejected, counting each rejection in *rejectCount. */
extern "C" s32 VFiPFDIR_CheckEntry(u8 *candidate, u8 *fatEntry, s32 searchKey, s32 attrMask, u32 requiredAttr, s32 excludedAttr, s32 *rejectCount, s32 arg_sp0) {
 s32 isVolumeLabel;
 s32 reject = 1, attrValid = 1;
 u8 shortName[13];
 u32 checksum, next;
 u16 i;
 if ((attrMask & 15) == 15) { reject = 1; goto done; }
 if (attrMask == 0) attrMask = 0x40;
 if (requiredAttr & 0x80) {
  s32 excluded = excludedAttr & 0x7f, required = requiredAttr & 0x7f;
  if ((required && required != (required & attrMask)) || (excluded && excluded == (excluded & attrMask))) attrValid = 0;
 } else if (requiredAttr != 0x7f && (u32)attrMask != requiredAttr && (!(attrMask & requiredAttr) || (attrMask & excludedAttr))) attrValid = 0;
 if (!attrValid) { reject = 1; goto done; }
 isVolumeLabel = attrMask & 8;
 if (isVolumeLabel) { *(u8*)(&candidate[0x20a]) = 0; *(u16*)candidate = 0; }
 getFatShortName(&candidate[0x20e], (u8*)fatEntry, *(u8*)((u8*)fatEntry + 0xb));
 if (*(s8*)(&candidate[0x20e]) == 5) *(s8*)(&candidate[0x20e]) = -27;
 if (*(u8*)(&candidate[0x20a]) && *(u8*)(&candidate[0x20b]) == 1) {
  VFiPFFAT_FormatShortNameField(shortName, &candidate[0x20e], 0);
  checksum = 0;
  for (i = 0; i < 11; i++) {
  next = ((checksum & 0xfe) >> 1) + ((checksum & 1) ? 0x80 : 0) + shortName[i];
  checksum = next & 0xff;
 }
  if (*(u8*)(&candidate[0x20c]) == checksum) reject = vfPathCmpNameUni((s32)candidate, searchKey) != 0;
 }
 if (reject == 1) {
  if (((u32)vfManagerBlock[0x60/4] & 2U) == 2U && !isVolumeLabel) {
   if (!VFiPFPATH_cmpName(&candidate[0x20e], searchKey, 0)) reject = 0;
  } else if (!VFiPFPATH_cmpName(&candidate[0x20e], searchKey, 1)) reject = 0;
 }
 if (reject == 1) ++*rejectCount;
done:
 return reject;
}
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
#pragma opt_propagation off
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
extern "C" s32 readFat32ClusterEntry(void *, s32, s32 *);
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
extern "C" s32 setFatEntry16(void *cache, s32 sampleIndex, u16 value, void *state, s32 arg4);


extern "C" s32 readFatClusterEntryPage(void *arg0, s32 arg1, u32 *arg2, void *arg3);

#pragma pop

extern "C" s32 readFat32ClusterEntry(void *context, s32 clusterIndex, s32 *outEntry);


extern "C" s32 setFatEntry32NoPage(void *volume, s32 cluster, s32 value);


extern "C" s32 VFiPFFAT_SetEntry32Page(void *arg0, u32 arg1, u32 arg2, void *arg3, s32 arg4);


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

extern "C" s32 vfUpdateMountState(void *);
#define FN786C_RET s32
extern "C" FN786C_RET vfWriteComplete(void *);
extern "C" void *VFiPFFILE_p_fclose(void *file);


extern "C" s32 vfReadFile(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 *arg4);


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
extern "C" void getNamesFromPathToken(char *arg0, u16 *arg1, void *arg2);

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

extern "C" s32 unmountVfiPFVolume(void *volume, s32 force) {
    /* Unmount a mounted VFiPF volume: finalize files/dirs, flush and free the caches, unmount it, then drop the device hooks and the mount count. Returns 0 on success, otherwise an error. */
    s32 error = 0;
    s32 flushResult;
    s32 unmountResult;

    if (!(VF_VOLUME(volume)->flags & VF_VOL_MOUNTED)) {
        return 9;
    }

    VFiPFFILE_FinalizeAllFiles((u8 *)volume);
    VFiPFDIR_FinalizeAllDirs((u8 *)volume);
    flushResult = VFiPFCACHE_FlushAllCaches(volume);
    if (flushResult != 0) {
        error = flushResult;
    }
    if (flushResult == 0 || (force & 1)) {
        VFiPFCACHE_FreeAllCaches(volume);
        unmountResult = vfPollVolumeStatus(volume, force);
        switch (unmountResult) {
        case 0:
            if (VF_VOLUME(volume)->flags & VF_VOL_MOUNTED) {
                VF_VOLUME(volume)->cache[0].flag = 0;
                VF_VOLUME(volume)->cache[1].flag = 0;
                VF_VOLUME(volume)->cache[2].flag = 0;
                VF_VOLUME(volume)->cache[3].flag = 0;
            }
            VF_VOLUME(volume)->flags &= ~VF_VOL_MOUNTED;
            unmountResult = 0;
            break;
        default:
            break;
        }
        if (unmountResult != 0 && error == 0) {
            error = unmountResult;
        }
    }
    if (error == 0 || (force & 1)) {
        vfClearMountPending(volume);
        vfClearUnmountPending(volume);
        VF_MOUNT_COUNT--;
    }
    return error;
}

#pragma opt_strength_reduction reset

extern "C" s32 initializeVfFileSystem(u32 arg0, void *arg1);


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

#pragma pop
extern s32 detachDriveByLetter(s8 driveLetter);




extern "C" s32 unmountVfiPFVolume(void *, s32);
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


#pragma dont_inline on
extern "C" s32 vfStatusToMask(s32 status);

#pragma dont_inline reset

extern "C" s32 vfStatusToMask(s32);

#pragma dont_inline on

#pragma dont_inline reset

#pragma dont_inline on
extern "C" s32 detachDriveMasked(s8 drive);

#pragma dont_inline reset

extern "C" void* VFiPFFILE_p_fclose(void*);

extern "C" void* VFiPFFILE_GetFileInfo(void*, void*);

extern "C" s32 vfReadFile(s32, s32, s32, s32, s32 *);
extern "C" s32 vfFread(s32 buffer, s32 size, s32 count, s32 file);


extern "C" s32 vfSeekFile(void *, u32, s32);

extern "C" s32 initPathStringRange(void *, s32, u32);
extern "C" s32 openFileByPath(void *, s32, s32);
extern "C" void findFirstFileByPath(void *path, s32 arg1, s32 arg2);


extern "C" void* openFileByInfo(void*);

#pragma dont_inline on
extern "C" s32 initVfiP(s32 flags, s32 callback);

#pragma dont_inline reset

extern "C" s32 unmountDriveByLetter(s8, s32);
#pragma dont_inline unmountDriveChecked
extern "C" s32 unmountDriveChecked(s8 drive);


extern "C" void initVolumeLock(void *state);


extern "C" void finalizeVolumeLock(void *object);


extern "C" s32 vfLockAcquire(void *lock);


extern "C" void vfLockRelease(void *lock);


extern void *lbl_8055DD10;
extern "C" void __AXDSPInitCallback_800B7860(void);


extern "C" FN786C_RET vfWriteComplete(void *file);


extern void vfInitSuccessHook(void);


extern void getCurrentTaskIdThunk(void);


extern "C" void getCalendarDateTime(void *dateOut, void *timeOut);


extern "C" s32 sSdDeviceOps;
extern "C" s32 pollSdCardStatus(void);

extern "C" s32 initVfiP(s32, s32);
extern "C" s32 gVfInitialized;
extern "C" s32 gVfInitBusy;
extern "C" s32 gResMgrInitialized;

extern "C" void dispatchSecondStatusCallback(u32);

extern "C" void dispatchFirstStatusCallback(u32 status);


extern "C" void dispatchSecondStatusCallback(u32 status);


#pragma dont_inline on

extern "C" s32 getCurrentTaskId(s32 *outTaskId);


extern "C" s32 pfkCreateSemaphore(void *arg0);


#pragma dont_inline reset
extern "C" const char sInvalidDeleteSemaphoreMsg[];
extern "C" s32 pfkDeleteSemaphore(s32 semaphore);


extern "C" void OSReport(const char *, ...);
extern "C" s32 OSWaitSemaphore(void *);
extern "C" s32 unmountDriveChecked(s8);
extern "C" const char sPrfile2GetTaskIdErr[];
extern "C" const char sFailedOSGetCurrentThread[];
extern "C" const char lbl_8031B24C[];
#pragma dont_inline
extern "C" s32 pfkGetSemaphore(s32 arg0);


extern "C" s32 OSSignalSemaphore(void);
extern "C" const char lbl_8031B27C[];
#pragma dont_inline
extern "C" s32 pfkReleaseSemaphore(s32 arg0);


#pragma push
#pragma small_data off
extern "C" s32 NANDGetType(char *);
extern "C" s32 NANDOpen(void *, void *, s32);
extern "C" s32 formatNandFatImage(void *);
extern "C" s32 fiPrepare(s32 arg0, void *fileState, s32 retryMode);


extern "C" s32 formatNandFatImage(void *fileState);


#pragma push
#pragma global_optimizer off

#pragma pop

#pragma push
#pragma small_data off
#pragma pop

extern "C" s32 fiPrepare(s32, void *, s32);
extern "C" unsigned char sDeviceSlotTable[];
#pragma dont_inline on

#pragma dont_inline on

#pragma dont_inline reset

#pragma dont_inline reset
extern "C" s32 NandSlot_writeSectors(s32, s32, s32, s32, s32 *, s32);
#pragma dont_inline on

#pragma opt_common_subs off
#define NandSlots     sDeviceSlotTable
#define NandSemaphore sNandSlotLock
#define SLOT_STRIDE   0xf0
#define SLOT_COUNT    0x17
#define SLOT_ERROR    0xec
#define SLOT_FLAGS    0xe4
#define SLOT_BUSY     2
#define SLOT_HANDLE   0x58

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

extern "C" u8 sDeviceSlotTable[];

#pragma dont_inline reset

extern "C" u8 lbl_802F31F8[];
extern "C" s32 s_nandInitialized;
extern "C" s32 NANDInit(void);
extern "C" s32 NANDGetCurrentDir(char *);
extern "C" const char sPrfile2GetTaskIdErr[];
extern "C" const char sFailedOSGetCurrentThread[];
extern "C" s32 unmountDriveChecked(s8);

extern "C" s32 fn_800B94EC(s32 arg0, s32 arg1);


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
extern "C" s32 prfile2ReadBlocks(s32 blockCount, s32 dst, s32 blockIndex, s32 blockSize, s32 *blocksRead, s32 fileId);


extern "C" s32 NandSlot_writeSectors(s32 count, s32 data, s32 startBlock, s32 blockSize, s32 *outCount, s32 handle);


extern "C" s32 sdRegisterIntrCallback(s32 *, s32, s32 *);
extern "C" u8 querySdStatusByte(s32, u8 *, s32);
extern "C" s32 sdIntrEvent2Callback(s32);
extern "C" s32 sdIntrEventId;
extern "C" const char strFailedToRegistIntrHandlerInter[];

extern "C" const char strFailedToRegistIntrHandlerRemoval[];
#pragma dont_inline on
extern "C" s32 sdIntrEvent2Callback(s32 arg0);


extern "C" u8 lbl_80407320[];
extern "C" s32 IPC_initHeap(void);
extern "C" void closeSdCardDevice(void *);
extern "C" s32 probeSdCard(s32);
#pragma push
#pragma opt_propagation off

#pragma pop

#pragma dont_inline reset

#pragma push
#pragma small_data off
extern "C" u8 huffmanLengthMasks[];
extern "C" u32 bitMasks[];

extern "C" s32 VFiPFSD_readSectors(void *, s32, s32, s32, s32 *);

extern "C" s32 getSdCardCapacity(u32 *, u16 *);

extern "C" u8 lbl_802F3218[];

extern "C" s32 setSdCardStatusCallbacks(Unk800B7E18Callback callback0, Unk800B7E18Callback callback1);


extern "C" s32 pollSdCardStatus(void);


#pragma dont_inline on
extern "C" u8 querySdStatusByte(s32 arg0, u8 *arg1, s32 arg2);


extern "C" s32 sdCommandAsyncComplete(s32 result, void *request);


#pragma dont_inline reset

extern "C" s32 readSdCardSync(s32,s32,s32,s32);
extern "C" s32 readSdCardSyncAlt(s32,s32,s32,s32);
extern "C" u8 lbl_80407360[];

extern "C" s32 writeSdCardSync(s32, s32, s32, s32);
extern "C" s32 writeSdCardSyncMulti(s32, s32, s32, s32);
extern "C" s32 VFiPFSD_readSectors(void *count, s32 addr, s32 lba, s32 size, s32 *sectorsDone);


struct IosDevice;
extern "C" s32 fn_800BBEA4(IosDevice *, s32, s32 *, s32);
extern "C" const char lbl_8031B7F8[];
#pragma scheduling on
extern "C" s32 getSdCardCapacity(u32 *outSize, u16 *outBlockSize);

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

extern "C" s32 getSdHostControllerRegister(void *arg0, s32 arg1, s32 *arg2, s32 arg3);


extern "C" s32 setSdHostControllerRegister(void *device, s32 reg, s32 *value, s32 arg3);


extern "C" s32 readSdCardStatus(void *device, u32 *outValue);


extern "C" s32 probeSdCard(s32 arg0);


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
extern "C" s32 readSdCardSync(s32 device, s32 offset, s32 buffer, s32 length);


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
extern "C" s32 writeSdCardSync(s32 device, s32 offset, s32 buffer, s32 length);


extern "C" s32 readSdCardSyncAlt(s32 device, s32 offset, s32 buffer, s32 length);


extern "C" s32 writeSdCardSyncMulti(s32 device, s32 offset, s32 buffer, s32 length);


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

extern "C" s32 readSdCardBlocks(s32 device, s32 offset, s32 buffer, s32 length, s32 callback, s32 callbackArg);


extern "C" s32 SDCard_writeBlocks(s32 device, s32 offset, s32 buffer, s32 length, s32 callback, s32 callbackArg);


extern "C" s32 openSdCardDevice(s32 arg0, void **arg1);


extern "C" s32 runSdCardCommand(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 sdCardBusy;
extern "C" s32 *sdIoctlBuffer;
extern "C" u8 sdCardMutex[0x18];
extern "C" const char sdCardMessages[];
extern "C" s32 readSdCardScr(void *, s32 *);
extern "C" s32 IOS_Ioctl(s32, s32, void *, s32, void *, s32);

extern "C" void closeSdCardDevice(void* ctx);


extern "C" void *IPCGetBufferLo(void);
extern "C" void *IPCGetBufferHi(void);
extern "C" void IPCSetBufferLo(void *);
extern "C" s32 iosCreateHeap(void *, s32);
extern "C" void OSInitMutex(void *);
extern "C" void *lbl_8055DD84;
extern "C" s32 IPC_initHeap(void);


#pragma push
#pragma processor 750
#pragma opt_strength_reduction off
extern "C" s32 fn_800BBEA4(IosDevice *dev, s32 arg1, s32 *arg2, s32 arg3);

#pragma pop
typedef s32 (*FnBB0A8)(s32,s32,s32,s32,s32,s32,s32,s32);
extern "C" s32 getSdHostControllerRegister(void *, s32, s32 *, s32);
extern "C" s32 setSdHostControllerRegister(void *, s32, s32 *, s32);
extern "C" s32 SDCard_SetBusWidth(void *sdCtx, s32 mode, s32 unused);


extern s32 readSdCardScr(void *device, s32 *outData);


extern "C" s32 runSdCardCommand(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 sdIoctlScratch;
extern "C" const char sRegisterIntrHandlerName[];
extern "C" const char sSdErrorFmt[];
extern "C" s32 sdRegisterIntrCallback(s32 *arg0, s32 arg1, s32 *arg2);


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
extern "C" void fn_800BC538(u8 *arg0, u8 *arg1, u8 *arg2, s32 arg3, u8 *arg4, s16 *arg5, s16 *arg6, u8 *arg7, s16 arg_sp8);

#pragma pop


extern s32 sAudioRampTables[];
extern "C" void applyRampScalePair(void *arg0, s16 arg1, s16 arg2, void *arg3, void *arg4);


extern "C" s16 fn_800BDD7C(s32, s32, s32 *);
extern "C" s16 fn_800BDE18(s32, s32, s32, s32 *);
extern s16 sMp3FrameSizeFullRate[];
extern s16 sMp3FrameSizeHalfRate[];
extern "C" s32 sBandRotationCos[];
extern "C" s32 sBandRotationSin[];
#pragma push
#pragma use_lmw_stmw on

#pragma push
#pragma scheduling 750
extern "C" s16 fn_800BDD7C(s32 arg0, s32 arg1, s32 *arg2);

#pragma pop
extern "C" s16 fn_800BDE18(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);


extern "C" u8 lowBitMasks[];
extern "C" s32 readBitsMSBFirst(const u8 *data, s32 bitCount, u32 *bitOffset);


extern "C" void *lbl_8055DD88;
extern "C" void fn_800BC538(u8 *, u8 *, u8 *, s32, u8 *, s16 *, s16 *, u8 *, s16); /* extern */
extern "C" void fn_800BF048(void *, u8 *, u8 *, u8 *, u8 *, u8 *, s32 *, u8 *, s16 *, s16 *, s16 *, s16 *, s16 *, s16 *, s16 *); /* extern */
struct TransformState800C;
extern "C" u32 fn_800C0E7C(TransformState800C *, s32 (*)[36], s32 (*)[18], s32 *, s32 *, s32 *); /* extern */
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

#pragma pop

extern "C" s16 fn_800BDD7C(s32, s32, s32 *); /* scan a bit stream for its 0xFFF sync word */
/* Stream sizes indexed by [sampling frequency (unk1c)][bitrate index from the
 * header]; entries 0 and 15 are unused.  The first table is for a full-rate
 * stream, the second for the half-rate one (unk4). */
extern s16 sMp3FrameSizeFullRate[];
extern s16 sMp3FrameSizeHalfRate[];
#pragma opt_propagation off
#pragma use_lmw_stmw on
extern "C" s32 parseAudioStreamHeader(void *stream, s32 header, s32 unused);

#pragma opt_propagation reset
extern "C" u8 lbl_802F34E8[];
extern "C" u8 lbl_8031C098[];
extern "C" { DECL_SECTION(".sdata") extern u8 lbl_80560DB0[]; }
#pragma push
#pragma use_lmw_stmw on
extern void fn_800BF048(void *arg0, u8 *arg1, u8 *arg2, u8 *arg3, u8 *arg4, u8 *arg5, s32 *arg6, u8 *arg7, s16 *arg_sp8, s16 *arg_spC, s16 *arg_sp10, s16 *arg_sp14, s16 *arg_sp18, s16 *arg_sp1C, s16 *arg_sp20);

#pragma pop
extern "C" u8 lbl_802F3D60[];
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
);


extern s32 decodeHuffmanSymbol(s32 codeBits, s32 maxNodes, s32 *nodeTables);


#pragma pop
struct Fn800C08A8Context { u8 pad[0xC]; u32 bitIndex; s32 limit; };
extern "C" u8 lbl_8031C2E0[];
#pragma push
#pragma use_lmw_stmw on
extern "C" void fn_800C08A8(void *arg0, s32 arg1, s32 arg2, s16 *arg3, s32 arg4, s32 arg5, s16 *arg6);

#pragma pop

struct Fn800C0B68Context { u8 pad[0xC]; u32 bitIndex; s32 limit; };
extern "C" s32 readBitsMSBFirst(const u8 *, s32, u32 *);
#pragma unroll 1
extern "C" void decodeTernaryQuad(Fn800C0B68Context *arg0, s32 arg1, s32 arg2, s16 *arg3, s32 arg4, s32 arg5, s16 *arg6);

#pragma unroll reset
extern u16 readBitStreamBits(u8 *arg0, s32 arg1, u32 *arg2);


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
    out[1] = fn_800C0E7C_fxmul(v, rotation[0]) + fn_800C0E7C_fxmul(w, rotation[1]);
    out[7] = fn_800C0E7C_fxmul(v, rotation[1]) + fn_800C0E7C_fxmul(w, -rotation[0]);
}
#pragma push
#pragma use_lmw_stmw on
extern "C" u32 fn_800C0E7C(TransformState800C *self, s32 (*a90)[36], s32 (*a48)[18], s32 *a4, s32 *flags, s32 *base);

#pragma pop
extern "C" void combineMirrorSamplePairs(s32 *, s32 *);
extern "C" void transformAndMirrorSamples(void *input, void *output);


extern "C" s32 mirrorSampleWeights[];
extern "C" s32 mirrorDeltaScales[];
extern "C" void decodeInterleavedSampleBlocks(void *, void *, s32 *);
extern "C" void combineMirrorSamplePairs(s32 *arg0, s32 *arg1);


extern "C" void applyNineTapFIRFilter(void *, s32 *);
extern "C" void decodeInterleavedSampleBlocks(void *firstBlock, void *secondBlock, s32 *out);


extern "C" void applyNineTapFIRFilter(void *arg0, s32 *out);


#pragma push
#pragma use_lmw_stmw on
#pragma scheduling 750
extern "C" void fn_800C1E88(const s32 *a, const s32 *b, s32 *out);

#pragma pop
extern "C" void combinePairsPlain(volatile u32 *dst, const volatile u32 *a, const volatile u32 *b);


extern "C" void combinePairsNegOdd(volatile s32 *output, const volatile s32 *left, const volatile s32 *right);


extern s32 lbl_8031D5E0[];
#pragma push
#pragma scheduling off
extern "C" void fn_800C21D8(s32* arg0, s32* arg1);

#pragma pop
extern "C" s32 lbl_8031D670[];
#pragma push
extern "C" void fn_800C2590(s32 *a0, s32 *a1, s32 *o2, s32 *o3);

#pragma pop
extern u32 lbl_8031D6B8[];
extern "C" void fn_800C280C(s32 *a0, s32 *a1, s32 *o2, s32 *o3);


extern "C" void fn_800C2A88(volatile s32 *a, volatile s32 *b, volatile s32 *c, volatile s32 *d);


union PtrU32 { u32 i; s32 *p; };
extern "C" s32 lbl_8031D718[];
extern "C" void fn_800C2C18(s32 *a, s32 *b, s32 *o1, s32 *o2);


extern u32 lbl_8031D730[];
extern "C" void fn_800C2DBC(s32 *arg0, s32 *arg1, s32 *arg2);


extern "C" s32 lbl_8031D778[];
extern "C" void scaleMirrorSamples9(s32 *in, s32 *out, s32 *negOut);


extern "C" const s32 lbl_8031D790[];
extern "C" void fn_800C3088(volatile s32 *out, const volatile s32 *a, const volatile s32 *b, const volatile s32 *c);


#pragma dont_inline applySynthStages
extern "C" void applySynthStages(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


#pragma use_lmw_stmw on
extern "C" void synthSampleBlock(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);

#pragma use_lmw_stmw on
extern "C" void synthSamplePair(s32 *tbl, s32 *coef, u32 idx, s16 *out, u32 mask, s32 flag);

#pragma use_lmw_stmw off

#pragma push
#pragma opt_dead_assignments off

#pragma pop

extern "C" const s8 lbl_802F44C8[];
extern "C" const s8 lbl_802F44D8[];
#pragma push
#pragma use_lmw_stmw on
extern "C" void decodeCompressedRow(void *arg0, const u8 *data, s32 flags, s16 *out, s16 *prev, s16 *out2, s16 frameBits, s16 index, s16 *keep, s8 pass, u8 row, s16 *outA, s16 *outB, s16 *outC, s16 *outD, s16 *outE);

#pragma pop

extern void initDecodeArena(s32 arenaStart, s32 arenaSize);


extern "C" void* allocFromArena(s32 size);


extern void *lbl_8055DD94;
extern "C" void setArenaCursor(void *newCursor);


#pragma optimize_for_size on
#pragma unroll off
extern "C" void fillMemory(s32 *p, s32 value, u32 size);

#pragma unroll reset
#pragma optimize_for_size reset
extern "C" void applySynthStages(s32, s32, s32, s32);
extern "C" s32 fft32Transform(s32, void *);
#pragma push
#pragma use_lmw_stmw on
#pragma dont_inline applySynthStages
extern void fn_800C4CF4(void *arg0, s32 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5);

#pragma pop

#pragma push
#pragma opt_common_subs off
extern "C" s32 fft32Transform(s32 arg0, void *arg1);

#pragma pop
extern "C" void fftButterflyStride16(s32 *arg0, s32 *arg1, s32 *arg2);


extern void fftButterflyStride8(s32* arg0, s32* arg1, s32* arg2);


extern void fftButterflyStride4(s32 *a, s32 *b, s32 *coeff);


extern "C" void fftButterflyStride2(void *sumBlock, void *diffBlock, void *scales);


extern "C" void fftButterflyStride1(void *sumBlock, void *diffBlock, s32 *scalePtr);


    extern "C" void permuteFftInput(void *dst, void *src, s32 singleBlock);


#pragma optimize_for_size on
extern void fn_800C57B0(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);

#pragma optimize_for_size reset
extern "C" s32 WENCGetEncodeData(void *infoArg, u32 flag, const s16 *pcmData, s32 samples, void *adpcmArg);


extern "C" void* allocHomeButtonFxMemory(u32 size);


extern "C" void HomeButton_shutdownSound(void*);
extern "C" void* gHbmAllocator[];
extern "C" u32 lbl_8055DD90;

extern "C" void freeHomeButtonFxMemory(u32 ptr);


extern "C" void fn_800C81F0(void*, s32);
extern "C" void HomeButton_applyLayoutScale(void*, s32);

extern "C" void *gHomeButton;
extern "C" f32 lbl_80560DC0;
extern "C" f32 lbl_80560DC4;
extern "C" void setupUntexturedGxState(void);
extern "C" void GXSetTevColor(u32, void *);
extern "C" void GXBegin(u8, u8, u16);

extern "C" s32 AIGetDMAStatus(void);
extern "C" s32 TRKPostEvent(void *);
extern "C" s32 TRKMessageSend(void *);
extern "C" void InitSoundSystem__Q36nw4hbm3snd11SoundSystemFll(s32, s32);
extern "C" void *memorySoundArchiveCtor(void *);
extern "C" s32 Setup__Q36nw4hbm3snd18MemorySoundArchiveFPCv(void *, s32);
extern "C" void HBMBase_setupSoundArchivePlayer(void *, void *, s32);
#pragma push
#pragma opt_propagation off

#pragma pop

extern "C" void *__ct__Q34nw4r3lyt8DrawInfoFv(void *);
extern "C" void *constructHomeButton(void *obj, void *owner);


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
extern "C" void *deleteHomeButtonController(void *controller, s32 flag);


extern "C" void parseHomeButtonConfig(unsigned char *);
extern "C" void parseQuotedFieldTable(void *);
extern "C" void *__ct__Q36nw4hbm3lyt19ArcResourceAccessorFv(void *);
extern "C" s32 arcResourceAccessorAttach(void *, void *, const char *);
extern "C" void *fn_800D6EEC(void *);
extern "C" char lbl_805597B8[];
extern void fn_800C6CE8(void *arg0);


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
            case 0: mode = lbl_803038D8; break;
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

#pragma opt_lifetimes off
extern "C" void parseHomeButtonConfig(u8 *self);

#pragma opt_lifetimes reset
extern "C" void parseQuotedFieldTable(void *arg0);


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

    paneNames = (u32 *)(data + 0x9D8 + 8);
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

/* Takes over the AX Aux A bus with its own AXFX high-quality reverb.  Fields
 * of this object:
 *   +0x004 sound system; its +0x14 is a callback run with (0, 0) before and
 *          (1, 0) after the reverb is rebuilt
 *   +0x0AC sound mode; 3 = no reverb here, leave AX as it is
 *   +0x5D8 the three audio level limits, saved here (TRKGetCCMask1..TRKSetCCMask3)
 *   +0x5E0 the AXFX alloc/free hooks, saved here
 *   +0x5E8 the AXFX reverb this object runs (0x160 bytes, see below)
 *   +0x748 the Aux A callback and its context, saved here
 * The saved values are what a later shutdown puts back. */
extern "C" void setupAuxAReverb(void *arg0) {
    u8 *self = (u8 *)arg0;
    void *system;
    void (*notify)(s32, s32);
    f32 mix, coloration, reverbTime, zero;
    if (*(s32 *)(self + 0xAC) == 3) return;
    system = *(void **)(self + 4);
    notify = *(void (**)(s32, s32))((u8 *)system + 0x14);
    if (notify != 0) notify(0, 0);
    *(s16 *)(self + 0x5D8) = TRKGetCCMask1();
    *(s16 *)(self + 0x5DA) = TRKGetCCMask2();
    *(s16 *)(self + 0x5DC) = TRKGetCCMask3();
    AXFXGetHooks((void *)(self + 0x5E0), (void *)(self + 0x5E4));
    AXGetAuxACallback(self + 0x748, self + 0x74C);
    /* the reverb's delay lines come from the game's sound allocator */
    AXFXSetHooks((void *)allocHomeButtonFxMemory, (void *)freeHomeButtonFxMemory);
    zero = lbl_80560DC8;       /* 0.0f */
    reverbTime = lbl_80560DF0; /* 2.5s */
    coloration = lbl_80560DF4; /* 0.5f */
    mix = lbl_80560DCC;        /* 1.0f */
    ((AXFX_REVERBHI *)(self + 0x5E8))->preDelay = zero;
    ((AXFX_REVERBHI *)(self + 0x5E8))->time = reverbTime;
    ((AXFX_REVERBHI *)(self + 0x5E8))->coloration = coloration;
    ((AXFX_REVERBHI *)(self + 0x5E8))->damping = zero;
    ((AXFX_REVERBHI *)(self + 0x5E8))->crosstalk = zero;
    ((AXFX_REVERBHI *)(self + 0x5E8))->mix = mix;
    AXFXReverbHiInit((AXFX_REVERBHI *)(self + 0x5E8));
    /* AXFXReverbHiAuxACallback is the AXFXReverbHiCallback() stub: it tail-calls
     * AXFXReverbHiExpCallback() with this reverb as its context */
    AXRegisterAuxACallback((void *)AXFXReverbHiAuxACallback, (AXFX_REVERBHI *)(self + 0x5E8));
    TRKSetCCMask1(0x8000);
    TRKSetCCMask2(0);
    TRKSetCCMask3(0);
    system = *(void **)(self + 4);
    notify = *(void (**)(s32, s32))((u8 *)system + 0x14);
    if (notify != 0) notify(1, 0);
    self[0x8E] = 1;
}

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
extern "C" s32 lbl_80559718, lbl_80559724, lbl_80559730;
extern "C" f32 lbl_80560E04, lbl_80560E08;
extern "C" s32 lbl_8031E370[];
extern "C" void fn_800D1054(void *arg0, void *arg1, s32 arg2);

extern "C" void refreshPaneCurrentValue(void *);
extern "C" void setSpeakerSlotVolume(void *, f32);
extern "C" void playRemoteSpeakerSound(void *, void *, s32);
#pragma push
#pragma dont_inline on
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
extern "C" void fn_800CB820(void *arg0, const char *arg1, void *arg2) {
    s32 paneNo = ((homebutton::HomeButton *)arg0)->getPaneNo(arg1);
    s32 changed = 0;
    if (*(s32 *)(((u8 *)arg0) + 0x10) == 2 && paneNo != -1 &&
        *(s32 *)(((u8 *)arg0) + 0x1C + paneNo * 4) == 0) {
        if (*(s32 *)((u8 *)arg0) != 2 && paneNo < *(s32 *)(((u8 *)arg0) + 8)) {
            s32 i;
            s32 count = *(s32 *)(((u8 *)arg0) + 0x0C);
            s32 *entry = lbl_802F4528;
            for (i = 0; i < count; ++i, entry += 2) {
                if (paneNo != entry[0])
                    continue;
                if (entry[1] == 0)
                    goto found_entry;
            }
            i = -1;
found_entry:
            void *pane = *(void **)(((u8 *)arg0) + 0x268 + i * 4);
            refreshPaneCurrentValue(pane);
            *(s32 *)((u8 *)pane + 0x14) = 1;
            if (*(s32 *)((u8 *)arg0) == 0) {
                if (*(s32 *)(((u8 *)arg0) + 0x64) > 2) {
                    void *callbackObject = *(void **)(((u8 *)arg0) + 4);
                    s32 (*callback)(s32, s32) =
                        *(s32 (**)(s32, s32))((u8 *)callbackObject + 0x14);
                    if (callback != 0 && callback(5, 4) == 0 &&
                        *(void **)(((u8 *)arg0) + 0x5C0) != 0 &&
                        *(void **)(((u8 *)arg0) + 0x5D4) != 0) {
                        ((void (*)(void *))DetachSound__Q34nw4r3snd11SoundHandleFv)(*(void **)(((u8 *)arg0) + 0x5D4));
                        detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
                            (u8 *)*(void **)(((u8 *)arg0) + 0x5C0) + 0xC,
                            *(void **)(((u8 *)arg0) + 0x5D4), 4, 0, 0, 0);
                    }
                    *(s32 *)(((u8 *)arg0) + 0x64) = 0;
                }
                changed = 1;
            }
        } else {
            switch (paneNo - *(s32 *)(((u8 *)arg0) + 8)) {
            case 0: {
                if (arg2 == 0) {
                    s32 activate = 1;
                    if (*(s32 *)((u8 *)arg0) == 2) {
                        void *left = *(void **)(((u8 *)arg0) + 0x3F0);
                        if (*(s32 *)((u8 *)left + 0x14) != 1) {
                            void *right = *(void **)(((u8 *)arg0) + 0x3CC);
                            if (*(s32 *)((u8 *)right + 0x14) != 1)
                                activate = 0;
                        }
                    }
                    if (activate) {
                        void *right = *(void **)(((u8 *)arg0) + 0x3CC);
                        refreshPaneCurrentValue(right);
                        *(s32 *)((u8 *)right + 0x14) = 1;
                        *(s32 *)(((u8 *)arg0) + 0x70) = 3;
                        *(s32 *)(((u8 *)arg0) + 0x68) = 0;
                        if (*(s32 *)(((u8 *)arg0) + 0x64) > 2) {
                            void *callbackObject = *(void **)(((u8 *)arg0) + 4);
                            s32 (*callback)(s32, s32) =
                                *(s32 (**)(s32, s32))((u8 *)callbackObject + 0x14);
                            s32 result = 0;
                            if (callback != 0)
                                result = callback(5, 4);
                            if (result == 0 &&
                                *(void **)(((u8 *)arg0) + 0x5C0) != 0 &&
                                *(void **)(((u8 *)arg0) + 0x5D4) != 0) {
                                ((void (*)(void *))DetachSound__Q34nw4r3snd11SoundHandleFv)(*(void **)(((u8 *)arg0) + 0x5D4));
                                detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
                                    (u8 *)*(void **)(((u8 *)arg0) + 0x5C0) + 0xC,
                                    *(void **)(((u8 *)arg0) + 0x5D4), 4, 0, 0, 0);
                            }
                            *(s32 *)(((u8 *)arg0) + 0x64) = 0;
                        }
                        changed = 1;
                    } else {
                        *(s32 *)(((u8 *)arg0) + 0x68) = 3;
                    }
                }
                break;
            }
            case 1: {
                if (arg2 == 0) {
                    s32 i;
                    s32 index = 0;
                    s32 *entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 4 && entry[1] == 2)
                            goto found_case1_0;
                        ++index;
                        if (entry[2] == 4 && entry[3] == 2)
                            goto found_case1_0;
                        ++index;
                    }
                    index = -1;
found_case1_0:;
                    s32 indexA = 0;
                    s32 indexB = 0;
                    s32 indexC = 0;
                    s32 indexD = 0;
                    entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 4 && entry[1] == 2)
                            goto found_case1_1;
                        ++indexA;
                        if (entry[2] == 4 && entry[3] == 2)
                            goto found_case1_1;
                        ++indexA;
                    }
                    indexA = -1;
found_case1_1:;
                    entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 5 && entry[1] == 3)
                            goto found_case1_2;
                        ++indexB;
                        if (entry[2] == 5 && entry[3] == 3)
                            goto found_case1_2;
                        ++indexB;
                    }
                    indexB = -1;
found_case1_2:;
                    entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 4 && entry[1] == 0x13)
                            goto found_case1_3;
                        ++indexC;
                        if (entry[2] == 4 && entry[3] == 0x13)
                            goto found_case1_3;
                        ++indexC;
                    }
                    indexC = -1;
found_case1_3:;
                    entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 5 && entry[1] == 0x14)
                            goto found_case1_4;
                        ++indexD;
                        if (entry[2] == 5 && entry[3] == 0x14)
                            goto found_case1_4;
                        ++indexD;
                    }
                    indexD = -1;
found_case1_4:;
                    if (*(s32 *)arg0 == 2 &&
                        *(s32 *)((u8 *)*(void **)(((u8 *)arg0) + 0x298 + indexA * 4) + 0x14) != 1 &&
                        *(s32 *)((u8 *)*(void **)(((u8 *)arg0) + 0x298 + indexB * 4) + 0x14) != 1 &&
                        *(s32 *)((u8 *)*(void **)(((u8 *)arg0) + 0x298 + indexC * 4) + 0x14) != 1 &&
                        *(s32 *)((u8 *)*(void **)(((u8 *)arg0) + 0x298 + indexD * 4) + 0x14) != 1) {
                        *(s32 *)(((u8 *)arg0) + 0x6C) = index;
                    } else {
                        void *pane = *(void **)(((u8 *)arg0) + 0x298 + index * 4);
                        refreshPaneCurrentValue(pane);
                        *(s32 *)((u8 *)pane + 0x14) = 1;
                        *(s32 *)(((u8 *)arg0) + 0x74) = index;
                        *(s32 *)(((u8 *)arg0) + 0x6C) = 0;
                        if (*(s32 *)(((u8 *)arg0) + 0x64) > 2) {
                            void *callbackObject = *(void **)(((u8 *)arg0) + 4);
                            s32 (*callback)(s32, s32) =
                                *(s32 (**)(s32, s32))((u8 *)callbackObject + 0x14);
                            if (callback != 0 && callback(5, 4) == 0 &&
                                *(void **)(((u8 *)arg0) + 0x5C0) != 0 &&
                                *(void **)(((u8 *)arg0) + 0x5D4) != 0) {
                                ((void (*)(void *))DetachSound__Q34nw4r3snd11SoundHandleFv)(*(void **)(((u8 *)arg0) + 0x5D4));
                                detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
                                    (u8 *)*(void **)(((u8 *)arg0) + 0x5C0) + 0xC,
                                    *(void **)(((u8 *)arg0) + 0x5D4), 4, 0, 0, 0);
                            }
                            *(s32 *)(((u8 *)arg0) + 0x64) = 0;
                        }
                        changed = 1;
                    }
                }
                if ((s32)arg2 == 1) {
                    s32 i;
                    s32 index = 0;
                    s32 *entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 4 && entry[1] == 0x13)
                            goto found_case1b_0;
                        ++index;
                        if (entry[2] == 4 && entry[3] == 2)
                            goto found_case1b_0;
                        ++index;
                    }
                    index = -1;
found_case1b_0:;
                    s32 indexA = 0;
                    s32 indexB = 0;
                    s32 indexC = 0;
                    s32 indexD = 0;
                    entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 4 && entry[1] == 2)
                            goto found_case1b_1;
                        ++indexA;
                        if (entry[2] == 4 && entry[3] == 2)
                            goto found_case1b_1;
                        ++indexA;
                    }
                    indexA = -1;
found_case1b_1:;
                    entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 5 && entry[1] == 3)
                            goto found_case1b_2;
                        ++indexB;
                        if (entry[2] == 5 && entry[3] == 3)
                            goto found_case1b_2;
                        ++indexB;
                    }
                    indexB = -1;
found_case1b_2:;
                    entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 4 && entry[1] == 0x13)
                            goto found_case1b_3;
                        ++indexC;
                        if (entry[2] == 4 && entry[3] == 0x13)
                            goto found_case1b_3;
                        ++indexC;
                    }
                    indexC = -1;
found_case1b_3:;
                    entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 5 && entry[1] == 0x14)
                            goto found_case1b_4;
                        ++indexD;
                        if (entry[2] == 5 && entry[3] == 0x14)
                            goto found_case1b_4;
                        ++indexD;
                    }
                    indexD = -1;
found_case1b_4:;
                    if (*(s32 *)arg0 == 2 &&
                        *(s32 *)((u8 *)*(void **)(((u8 *)arg0) + 0x298 + indexA * 4) + 0x14) != 1 &&
                        *(s32 *)((u8 *)*(void **)(((u8 *)arg0) + 0x298 + indexB * 4) + 0x14) != 1 &&
                        *(s32 *)((u8 *)*(void **)(((u8 *)arg0) + 0x298 + indexC * 4) + 0x14) != 1 &&
                        *(s32 *)((u8 *)*(void **)(((u8 *)arg0) + 0x298 + indexD * 4) + 0x14) != 1) {
                        *(s32 *)(((u8 *)arg0) + 0x6C) = index;
                    } else {
                        void *pane = *(void **)(((u8 *)arg0) + 0x298 + index * 4);
                        refreshPaneCurrentValue(pane);
                        *(s32 *)((u8 *)pane + 0x14) = 1;
                        *(s32 *)(((u8 *)arg0) + 0x74) = index;
                        *(s32 *)(((u8 *)arg0) + 0x6C) = 0;
                        if (*(s32 *)(((u8 *)arg0) + 0x64) > 2) {
                            void *callbackObject = *(void **)(((u8 *)arg0) + 4);
                            s32 (*callback)(s32, s32) =
                                *(s32 (**)(s32, s32))((u8 *)callbackObject + 0x14);
                            if (callback != 0 && callback(5, 4) == 0 &&
                                *(void **)(((u8 *)arg0) + 0x5C0) != 0 &&
                                *(void **)(((u8 *)arg0) + 0x5D4) != 0) {
                                ((void (*)(void *))DetachSound__Q34nw4r3snd11SoundHandleFv)(*(void **)(((u8 *)arg0) + 0x5D4));
                                detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
                                    (u8 *)*(void **)(((u8 *)arg0) + 0x5C0) + 0xC,
                                    *(void **)(((u8 *)arg0) + 0x5D4), 4, 0, 0, 0);
                            }
                            *(s32 *)(((u8 *)arg0) + 0x64) = 0;
                        }
                        changed = 1;
                    }
                }
                break;
            }
            case 2: {
                if (arg2 == 0) {
                    s32 i;
                    s32 index = 0;
                    s32 *entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 4 && entry[1] == 0x13)
                            goto found_entry_1;
                        ++index;
                        if (entry[2] == 4 && entry[3] == 0x13)
                            goto found_entry_1;
                        ++index;
                    }
                    index = -1;
found_entry_1:;
                    void *pane = *(void **)(((u8 *)arg0) + 0x298 + index * 4);
                    if (*(s32 *)((u8 *)pane + 0x14) != 1) {
                        refreshPaneCurrentValue(pane);
                        *(s32 *)((u8 *)pane + 0x14) = 1;
                        changed = 1;
                    }
                    if (*(s32 *)(((u8 *)arg0) + 0x64) > 2) {
                        void *callbackObject = *(void **)(((u8 *)arg0) + 4);
                        s32 (*callback)(s32, s32) =
                            *(s32 (**)(s32, s32))((u8 *)callbackObject + 0x14);
                        s32 result = 0;
                            if (callback != 0)
                                result = callback(5, 4);
                        if (result == 0 &&
                            *(void **)(((u8 *)arg0) + 0x5C0) != 0 &&
                            *(void **)(((u8 *)arg0) + 0x5D4) != 0) {
                            ((void (*)(void *))DetachSound__Q34nw4r3snd11SoundHandleFv)(*(void **)(((u8 *)arg0) + 0x5D4));
                            detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
                                (u8 *)*(void **)(((u8 *)arg0) + 0x5C0) + 0xC,
                                *(void **)(((u8 *)arg0) + 0x5D4), 4, 0, 0, 0);
                        }
                        *(s32 *)(((u8 *)arg0) + 0x64) = 0;
                    }
                    *(s32 *)(((u8 *)arg0) + 0x70) = 2;
                    *(s32 *)(((u8 *)arg0) + 0x68) = 0;
                }
                break;
            }
            case 3: {
                if (arg2 == 0) {
                    s32 i;
                    s32 index = 0;
                    s32 *entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 5 && entry[1] == 3)
                            goto found_entry_2;
                        ++index;
                        if (entry[2] == 5 && entry[3] == 3)
                            goto found_entry_2;
                        ++index;
                    }
                    index = -1;
found_entry_2:;
                    void *pane = *(void **)(((u8 *)arg0) + 0x298 + index * 4);
                    if (*(s32 *)((u8 *)pane + 0x14) != 1) {
                        refreshPaneCurrentValue(pane);
                        *(s32 *)((u8 *)pane + 0x14) = 1;
                        changed = 1;
                    }
                    if (*(s32 *)(((u8 *)arg0) + 0x64) > 2) {
                        void *callbackObject = *(void **)(((u8 *)arg0) + 4);
                        s32 (*callback)(s32, s32) =
                            *(s32 (**)(s32, s32))((u8 *)callbackObject + 0x14);
                        s32 result = 0;
                            if (callback != 0)
                                result = callback(5, 4);
                        if (result == 0 &&
                            *(void **)(((u8 *)arg0) + 0x5C0) != 0 &&
                            *(void **)(((u8 *)arg0) + 0x5D4) != 0) {
                            ((void (*)(void *))DetachSound__Q34nw4r3snd11SoundHandleFv)(*(void **)(((u8 *)arg0) + 0x5D4));
                            detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
                                (u8 *)*(void **)(((u8 *)arg0) + 0x5C0) + 0xC,
                                *(void **)(((u8 *)arg0) + 0x5D4), 4, 0, 0, 0);
                        }
                        *(s32 *)(((u8 *)arg0) + 0x64) = 0;
                    }
                    *(s32 *)(((u8 *)arg0) + 0x70) = 3;
                    *(s32 *)(((u8 *)arg0) + 0x68) = 0;
                }
                break;
            }
            case 4: {
                if (arg2 == 0) {
                    s32 i;
                    s32 index = 0;
                    s32 *entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 4 && entry[1] == 0x13)
                            goto found_entry_3;
                        ++index;
                        if (entry[2] == 4 && entry[3] == 0x13)
                            goto found_entry_3;
                        ++index;
                    }
                    index = -1;
found_entry_3:;
                    void *pane = *(void **)(((u8 *)arg0) + 0x298 + index * 4);
                    if (*(s32 *)((u8 *)pane + 0x14) != 1) {
                        refreshPaneCurrentValue(pane);
                        *(s32 *)((u8 *)pane + 0x14) = 1;
                        changed = 1;
                    }
                    if (*(s32 *)(((u8 *)arg0) + 0x64) > 2) {
                        void *callbackObject = *(void **)(((u8 *)arg0) + 4);
                        s32 (*callback)(s32, s32) =
                            *(s32 (**)(s32, s32))((u8 *)callbackObject + 0x14);
                        s32 result = 0;
                            if (callback != 0)
                                result = callback(5, 4);
                        if (result == 0 &&
                            *(void **)(((u8 *)arg0) + 0x5C0) != 0 &&
                            *(void **)(((u8 *)arg0) + 0x5D4) != 0) {
                            ((void (*)(void *))DetachSound__Q34nw4r3snd11SoundHandleFv)(*(void **)(((u8 *)arg0) + 0x5D4));
                            detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
                                (u8 *)*(void **)(((u8 *)arg0) + 0x5C0) + 0xC,
                                *(void **)(((u8 *)arg0) + 0x5D4), 4, 0, 0, 0);
                        }
                        *(s32 *)(((u8 *)arg0) + 0x64) = 0;
                    }
                    *(s32 *)(((u8 *)arg0) + 0x70) = 4;
                    *(s32 *)(((u8 *)arg0) + 0x68) = 0;
                }
                break;
            }
            case 5: {
                if (arg2 == 0) {
                    s32 i;
                    s32 index = 0;
                    s32 *entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 5 && entry[1] == 0x14)
                            goto found_entry_4;
                        ++index;
                        if (entry[2] == 5 && entry[3] == 0x14)
                            goto found_entry_4;
                        ++index;
                    }
                    index = -1;
found_entry_4:;
                    void *pane = *(void **)(((u8 *)arg0) + 0x298 + index * 4);
                    if (*(s32 *)((u8 *)pane + 0x14) != 1) {
                        refreshPaneCurrentValue(pane);
                        *(s32 *)((u8 *)pane + 0x14) = 1;
                        changed = 1;
                    }
                    if (*(s32 *)(((u8 *)arg0) + 0x64) > 2) {
                        void *callbackObject = *(void **)(((u8 *)arg0) + 4);
                        s32 (*callback)(s32, s32) =
                            *(s32 (**)(s32, s32))((u8 *)callbackObject + 0x14);
                        s32 result = 0;
                            if (callback != 0)
                                result = callback(5, 4);
                        if (result == 0 &&
                            *(void **)(((u8 *)arg0) + 0x5C0) != 0 &&
                            *(void **)(((u8 *)arg0) + 0x5D4) != 0) {
                            ((void (*)(void *))DetachSound__Q34nw4r3snd11SoundHandleFv)(*(void **)(((u8 *)arg0) + 0x5D4));
                            detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
                                (u8 *)*(void **)(((u8 *)arg0) + 0x5C0) + 0xC,
                                *(void **)(((u8 *)arg0) + 0x5D4), 4, 0, 0, 0);
                        }
                        *(s32 *)(((u8 *)arg0) + 0x64) = 0;
                    }
                    *(s32 *)(((u8 *)arg0) + 0x70) = 5;
                    *(s32 *)(((u8 *)arg0) + 0x68) = 0;
                }
                break;
            }
            case 6: {
                if (arg2 == 0) {
                    s32 i;
                    s32 index = 0;
                    s32 *entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 6 && entry[1] == 4)
                            goto found_entry_5;
                        ++index;
                        if (entry[2] == 6 && entry[3] == 4)
                            goto found_entry_5;
                        ++index;
                    }
                    index = -1;
found_entry_5:;
                    void *pane = *(void **)(((u8 *)arg0) + 0x298 + index * 4);
                    refreshPaneCurrentValue(pane);
                    *(s32 *)((u8 *)pane + 0x14) = 1;
                    changed = 1;
                    if (*(s32 *)(((u8 *)arg0) + 0x64) > 2) {
                        void *callbackObject = *(void **)(((u8 *)arg0) + 4);
                        s32 (*callback)(s32, s32) =
                            *(s32 (**)(s32, s32))((u8 *)callbackObject + 0x14);
                        s32 result = 0;
                            if (callback != 0)
                                result = callback(5, 4);
                        if (result == 0 &&
                            *(void **)(((u8 *)arg0) + 0x5C0) != 0 &&
                            *(void **)(((u8 *)arg0) + 0x5D4) != 0) {
                            ((void (*)(void *))DetachSound__Q34nw4r3snd11SoundHandleFv)(*(void **)(((u8 *)arg0) + 0x5D4));
                            detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
                                (u8 *)*(void **)(((u8 *)arg0) + 0x5C0) + 0xC,
                                *(void **)(((u8 *)arg0) + 0x5D4), 4, 0, 0, 0);
                        }
                        *(s32 *)(((u8 *)arg0) + 0x64) = 0;
                    }
                }
                break;
            }
            case 7: {
                if (arg2 == 0) {
                    s32 i;
                    s32 index = 0;
                    s32 *entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 7 && entry[1] == 4)
                            goto found_entry_6;
                        ++index;
                        if (entry[2] == 7 && entry[3] == 4)
                            goto found_entry_6;
                        ++index;
                    }
                    index = -1;
found_entry_6:;
                    void *pane = *(void **)(((u8 *)arg0) + 0x298 + index * 4);
                    refreshPaneCurrentValue(pane);
                    *(s32 *)((u8 *)pane + 0x14) = 1;
                    changed = 1;
                    if (*(s32 *)(((u8 *)arg0) + 0x64) > 2) {
                        void *callbackObject = *(void **)(((u8 *)arg0) + 4);
                        s32 (*callback)(s32, s32) =
                            *(s32 (**)(s32, s32))((u8 *)callbackObject + 0x14);
                        s32 result = 0;
                            if (callback != 0)
                                result = callback(5, 4);
                        if (result == 0 &&
                            *(void **)(((u8 *)arg0) + 0x5C0) != 0 &&
                            *(void **)(((u8 *)arg0) + 0x5D4) != 0) {
                            ((void (*)(void *))DetachSound__Q34nw4r3snd11SoundHandleFv)(*(void **)(((u8 *)arg0) + 0x5D4));
                            detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
                                (u8 *)*(void **)(((u8 *)arg0) + 0x5C0) + 0xC,
                                *(void **)(((u8 *)arg0) + 0x5D4), 4, 0, 0, 0);
                        }
                        *(s32 *)(((u8 *)arg0) + 0x64) = 0;
                    }
                }
                break;
            }
            case 8: {
                if (arg2 == 0) {
                    s32 i;
                    s32 index = 0;
                    s32 *entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 8 && entry[1] == 4)
                            goto found_entry_7;
                        ++index;
                        if (entry[2] == 8 && entry[3] == 4)
                            goto found_entry_7;
                        ++index;
                    }
                    index = -1;
found_entry_7:;
                    void *pane = *(void **)(((u8 *)arg0) + 0x298 + index * 4);
                    refreshPaneCurrentValue(pane);
                    *(s32 *)((u8 *)pane + 0x14) = 1;
                    changed = 1;
                    if (*(s32 *)(((u8 *)arg0) + 0x64) > 2) {
                        void *callbackObject = *(void **)(((u8 *)arg0) + 4);
                        s32 (*callback)(s32, s32) =
                            *(s32 (**)(s32, s32))((u8 *)callbackObject + 0x14);
                        s32 result = 0;
                            if (callback != 0)
                                result = callback(5, 4);
                        if (result == 0 &&
                            *(void **)(((u8 *)arg0) + 0x5C0) != 0 &&
                            *(void **)(((u8 *)arg0) + 0x5D4) != 0) {
                            ((void (*)(void *))DetachSound__Q34nw4r3snd11SoundHandleFv)(*(void **)(((u8 *)arg0) + 0x5D4));
                            detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
                                (u8 *)*(void **)(((u8 *)arg0) + 0x5C0) + 0xC,
                                *(void **)(((u8 *)arg0) + 0x5D4), 4, 0, 0, 0);
                        }
                        *(s32 *)(((u8 *)arg0) + 0x64) = 0;
                    }
                }
                break;
            }
            case 9: {
                if (arg2 == 0) {
                    s32 i;
                    s32 index = 0;
                    s32 *entry = lbl_802F4588;
                    for (i = 0; i < 0x25; ++i, entry += 4) {
                        if (entry[0] == 9 && entry[1] == 4)
                            goto found_entry_8;
                        ++index;
                        if (entry[2] == 9 && entry[3] == 4)
                            goto found_entry_8;
                        ++index;
                    }
                    index = -1;
found_entry_8:;
                    void *pane = *(void **)(((u8 *)arg0) + 0x298 + index * 4);
                    refreshPaneCurrentValue(pane);
                    *(s32 *)((u8 *)pane + 0x14) = 1;
                    changed = 1;
                    if (*(s32 *)(((u8 *)arg0) + 0x64) > 2) {
                        void *callbackObject = *(void **)(((u8 *)arg0) + 4);
                        s32 (*callback)(s32, s32) =
                            *(s32 (**)(s32, s32))((u8 *)callbackObject + 0x14);
                        s32 result = 0;
                            if (callback != 0)
                                result = callback(5, 4);
                        if (result == 0 &&
                            *(void **)(((u8 *)arg0) + 0x5C0) != 0 &&
                            *(void **)(((u8 *)arg0) + 0x5D4) != 0) {
                            ((void (*)(void *))DetachSound__Q34nw4r3snd11SoundHandleFv)(*(void **)(((u8 *)arg0) + 0x5D4));
                            detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
                                (u8 *)*(void **)(((u8 *)arg0) + 0x5C0) + 0xC,
                                *(void **)(((u8 *)arg0) + 0x5D4), 4, 0, 0, 0);
                        }
                        *(s32 *)(((u8 *)arg0) + 0x64) = 0;
                    }
                }
                break;
            }
            }
        }
    }
    if (paneNo == *(s32 *)(((u8 *)arg0) + 8) + 1 || paneNo == *(s32 *)(((u8 *)arg0) + 8) + 9) {
        s32 base = *(s32 *)(((u8 *)arg0) + 8);
        ++*(s32 *)(((u8 *)arg0) + 0x20 + base * 4);
        ++*(s32 *)(((u8 *)arg0) + 0x40 + base * 4);
    } else {
        ++*(s32 *)(((u8 *)arg0) + 0x1C + paneNo * 4);
    }
    if (arg2 != 0 && changed) {
        s32 i = *(s32 *)arg2;
        void *pane = *(void **)(((u8 *)arg0) + 0x254 + i * 4);
        if (*(u8 *)((u8 *)pane + 0x1C) == 0 &&
            *(f32 *)(((u8 *)arg0) + 0x1CC + i * 4) <= 0.0f) {
            *(f32 *)(((u8 *)arg0) + 0x1BC + i * 4) = lbl_80560E18;
            HomeButton_startRumble(pane);
        }
    }
}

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
extern "C" void HomeButton_applyLayoutScale(void *homeButton, s32 on);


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
extern void VFipf_memcpy(void *dstArg, const void *srcArg, u32 size);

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


extern "C" void byteSwapPairs(void *buffer, s32 numBytes);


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
/* Sets a volume's name, copying at most 11 characters and NUL-terminating it. */ extern "C" void vfSetVolumeName(void *volume, const void *name) {
    /* Set a volume's name: copy at most 11 bytes, then NUL-terminate at byte 12. */
    VFipf_memcpy(VF_VOLUME(volume)->name, name, 0xB);
    VF_VOLUME(volume)->name[0xB] = 0;
}

#pragma push
#pragma opt_propagation on
/* Media-change callback: for every volume slot attached to this device, clear
 * its media-present/mounted flags and queue an unmount if it was mounted. */
extern "C" void mediaGoneCallback(u32 device) {
    VFiPFVolume *vol = (VFiPFVolume *)((u8 *)vfManagerBlock + 0xA0);
    s32 i;
    for (i = 0; i < VF_MAX_VOLUMES; vol++, i++) {
        if ((u32)vol->device == device) {
            if (vol->flags & VF_VOL_MOUNTED) {
                vol->flags |= VF_VOL_UNMOUNT_PENDING;
            }
            vol->flags &= ~(VF_VOL_MEDIA_PRESENT | VF_VOL_MOUNTED);
        }
    }
}
#pragma pop
/* Media-change callback: mark every volume slot attached to this device as
 * media-present, with a mount queued. */
extern "C" void mediaPresentCallback(u32 device) {
    VFiPFVolume *vol = (VFiPFVolume *)((u8 *)vfManagerBlock + 0xA0);
    s32 i;
    for (i = 0; i < VF_MAX_VOLUMES; vol++, i++) {
        if ((u32)vol->device == device) {
            vol->flags |= VF_VOL_MEDIA_PRESENT | VF_VOL_MOUNT_PENDING;
        }
    }
}

/* Return whether media is present in this volume's drive: the
 * VF_VOL_MEDIA_PRESENT bit (bit 2) of VFiPFVolume.flags. */
extern "C" s32 VFiPFVOL_IsMediaPresent(void *volume) {
    return ((u16)VF_VOLUME(volume)->flags >> 2U) & 1;
}

/* Return whether a mount is queued for this volume: the
 * VF_VOL_MOUNT_PENDING bit (bit 4) of VFiPFVolume.flags. */
extern "C" s32 VFiPFVOL_IsMountPending(void *volume) {
    return ((u16)VF_VOLUME(volume)->flags >> 4U) & 1;
}

/* Clear bit 4 (0x10) of this volume's flags word at +0x1F8C. */
/* Clears VF_VOL_MOUNT_PENDING (bit 4, 0x10) in this volume's flags word at +0x1F8C. */ extern "C" void vfClearMountPending(void *volume) {
#define VF_VOL_FLAGS(v) (*(u16 *)((u8 *)(v) + 0x1F8C))
    VF_VOL_FLAGS(volume) = (u16)(VF_VOL_FLAGS(volume) & 0xFFFFFFEF);
#undef VF_VOL_FLAGS
}

/* Return 1 when a VFiPFVolume's VF_VOL_UNMOUNT_PENDING flag (bit 5 of its
   flags word at +0x1F8C) is set. */
/* Returns 1 when VF_VOL_UNMOUNT_PENDING (bit 5) is set in the volume's flag word at +0x1F8C. */ extern "C" s32 vfIsUnmountPending(void *volume) {
    return ((u16)VF_VOLUME(volume)->flags >> 5U) & 1;
}

/* Clears VF_VOL_UNMOUNT_PENDING (bit 5) in the volume's flag word at +0x1F8C. */
/* Clears VF_VOL_UNMOUNT_PENDING in the volume's flag word at +0x1F8C. */ extern "C" void vfClearUnmountPending(void *volume) { *(u16 *)((u8 *)volume + 0x1F8C) = (u16)(*(u16 *)((u8 *)volume + 0x1F8C) & ~VF_VOL_UNMOUNT_PENDING); }

#pragma push
#pragma dont_inline on
extern "C" s32 openVolumeDevice(void *volume) {
    /* Open a volume's device: install the two media-change callbacks, prepare the
       device, and on a retriable failure (VF_DEV_FAILED) cache the device's error
       code in the VF instance and the volume and answer VF_ERR_DEVICE_RETRY so the
       caller can retry.  The volume's fields stay offset casts on purpose (see the
       VF_VOL_* defines); the callbacks[] array and the installDeviceCallbacks cast
       are what the match needs. */
    void *callbacks[2];
    s32 status;
    s32 deviceError;

    callbacks[0] = (void *)mediaPresentCallback;
    callbacks[1] = (void *)mediaGoneCallback;

    if (((s32 (*)(void *, void **))installDeviceCallbacks)(*(void **)((u8 *)volume + 0x1FBC), callbacks) != 0)
        return -1;

    status = prepareDevice(*(void **)((u8 *)volume + 0x1FBC));
    if (status != 0) {
        clearDeviceCallbacks(*(void **)((u8 *)volume + 0x1FBC));
        if (status == VF_DEV_FAILED) {
            deviceError = getDeviceValue(*(void **)((u8 *)volume + 0x1FBC));
            VF_LAST_DEVICE_ERROR = deviceError;
            *(s32 *)((u8 *)volume + 0x1F84) = deviceError; /* for the volume's retry handler */
            return VF_ERR_DEVICE_RETRY;
        }
        return -1;
    }
    return 0;
}
#pragma pop

#pragma dont_inline on
extern "C" s32 closeVolumeDevice(void *volume) {
    /* Close a volume's device: drop its media-change callbacks, release the
       device, and on a retriable device failure cache the device's error code in
       the VF instance and the volume and answer VF_ERR_DEVICE_RETRY so the caller
       can retry.  This is the counterpart of openVolumeDevice. */
    s32 status;
    s32 deviceError;

    if (clearDeviceCallbacks(*(void **)((u8 *)volume + 0x1FBC)) == 0)
        goto continue_check;
    return -1;
continue_check:
    status = closeDeviceOperation(*(void **)((u8 *)volume + 0x1FBC));
    if (status == 0)
        goto done;
    if (status != VF_DEV_FAILED)
        goto error;
    deviceError = getDeviceValue(*(void **)((u8 *)volume + 0x1FBC));
    VF_LAST_DEVICE_ERROR = deviceError;
    *(s32 *)((u8 *)volume + 0x1F84) = deviceError;
    return VF_ERR_DEVICE_RETRY;
error:
    return -1;
done:
    return 0;
}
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

/*
 * Mount a volume - what the file system does before anything can be read.
 *
 * Brings the volume's device up (openDeviceForMount) and takes the device's own info
 * over into the volume's flags: whether it refuses writes, the value the mount
 * has to hand back to it, and whether its FAT is to be left as it is.  The
 * boot sector is then read into a cache page and the volume's FAT fields are
 * filled from it; on a FAT32 volume the FSInfo sector is read as well, for its
 * free-cluster counts.  Any device error unmounts the device again and leaves
 * its code in the volume and in the VF instance, answered with
 * VF_ERR_DEVICE_RETRY so the caller can run the volume's retry handler; a boot
 * sector that is not a FAT one is 7.
 */
/* Mount a FAT volume: bring up the device, copy its flags into the volume, read and parse the boot sector, load FAT32 FSInfo counts if present, and unmount the device with a retryable error on failure. */ extern "C" s32 VFiPFMountVolume(void *object) {
    u8 *p = (u8 *)object;
    VFiPFDeviceInfo info; /* flags: the device's own, value: handed back to it */
    s32 pageNo;
    VFiPFCACHEPage *page;
    s32 result, devErr, blocksRead;

    result = openDeviceForMount(VF_VOL_DEVICE(p));
    if (result) {
        if (result == VF_DEV_FAILED) {
            devErr = getDeviceValue(VF_VOL_DEVICE(p));
            VF_LAST_DEVICE_ERROR = devErr;
            VF_VOL_DEVICE_ERROR(p) = devErr;
            return VF_ERR_DEVICE_RETRY;
        }
        return -1;
    }
    if (getDeviceInfo((s32)VF_VOL_DEVICE(p), &info)) { processDeviceRequest(VF_VOL_DEVICE(p), 0); return -1; }
    if (info.flags & VF_DEV_WRITE_PROTECTED) VF_VOL_FLAGS(p) |= VF_VOL_WRITE_PROTECTED;
    else VF_VOL_FLAGS(p) &= ~VF_VOL_WRITE_PROTECTED;
    if (info.flags & VF_DEV_HAS_VALUE) { s32 v = info.value; VF_VOL_FLAGS(p) |= VF_VOL_GIVE_VALUE; VF_VOL_DEVICE_VALUE(p) = v; }
    if (info.flags & VF_DEV_KEEP_FAT) VF_VOL_FLAGS(p) |= VF_VOL_KEEP_FAT;
    ((Fn800A8D08C4 *)(s32 (*)(s32, void **, s32 *, s32, s32 *))vfClaimCachePage)(object, -1, (void **)&page, &pageNo);

    /* The boot sector, read into the page's buffer. */
    result = VFipdm_device_read(VF_VOL_DEVICE(p), (s32)page->buffer, 0, 1, 0x200, (s32)&blocksRead);
    if (result) {
        if (result == VF_DEV_FAILED) { devErr = getDeviceValue(VF_VOL_DEVICE(p)); VF_LAST_DEVICE_ERROR = devErr; VF_VOL_DEVICE_ERROR(p) = devErr; result = VF_ERR_DEVICE_RETRY; }
        else result = -1;
        processDeviceRequest(VF_VOL_DEVICE(p), 0);
        return result;
    }
    if (vfParseBootSector(object, page->buffer)) { processDeviceRequest(VF_VOL_DEVICE(p), 0); return 7; }
    VF_VOL_FREE_CLUSTERS(p) = -1;
    VF_VOL_NEXT_CLUSTER(p) = -1;
    if (VF_VOL_FAT_TYPE(p) == VF_FAT_TYPE_32) {
        /* FAT32 keeps its free-cluster counts in the FSInfo sector. */
        result = VFipdm_device_read(VF_VOL_DEVICE(p), (s32)page->buffer, VF_VOL_FSINFO_SECTOR(p), 1, 0x200, (s32)&blocksRead);
        if (result) {
            if (result == VF_DEV_FAILED) { devErr = getDeviceValue(VF_VOL_DEVICE(p)); VF_LAST_DEVICE_ERROR = devErr; VF_VOL_DEVICE_ERROR(p) = devErr; result = VF_ERR_DEVICE_RETRY; }
            else result = -1;
            processDeviceRequest(VF_VOL_DEVICE(p), 0); return result;
        }
        if (VFiPFFSInfo_ReadFreeClusters(object, page->buffer, VF_VOL_FREE_CLUSTERS_REF(p), VF_VOL_NEXT_CLUSTER_REF(p))) { processDeviceRequest(VF_VOL_DEVICE(p), 0); return -1; }
    }
    return 0;
}

#pragma dont_inline on
/* Polls the volume's device via processDeviceRequest (forceComplete==1 forces completion);
   on result 21 reads the device status, caches it in vfManagerBlock+0x44 and
   the volume at +0x1F84, and returns 0x1000; returns -1 on other errors, 0 if the device is not ready. */
extern "C" s32 vfPollVolumeStatus(void *volume, s32 forceComplete) {
    s32 result;
    s32 status;
    result = processDeviceRequest(*(void **)((u8 *)volume + 0x1FBC), (forceComplete - 1) == 0);
    if (result == 0)
        goto notReady;
    if (result != 21)
        goto fail;
    status = ((s32 (*)(void *))getDeviceValue)(*(void **)((u8 *)volume + 0x1FBC));
    *(s32 *)((u8 *)vfManagerBlock + 0x44) = status;
    *(s32 *)((u8 *)volume + 0x1F84) = status;
    return 0x1000;
fail:
    return -1;
notReady:
    return 0;
}
#pragma dont_inline reset
/* Run a control command on the volume's device; on status 21 cache the parsed device value (global context +0x44 and object +0x1F84) and return 0x1000, else -1 on error or 0. */ extern "C" s32 sendDeviceCommand(void *object, s32 command) {
#define gParserContext vfManagerBlock
#define ParserStep sendDeviceRequest
#define GetParsedValue getDeviceValue
    /* Queries parser state for arg1; on command 21 caches the parsed value in the global context and object, returning 0x1000. */
    s32 status;
    s32 value;
    status = ParserStep(*(void **)((u8 *)object + 0x1FBC), command);
    if (status == 0) goto zero;
    if (status != 21) goto fail;
    value = ((s32 (*)(void *))GetParsedValue)(*(void **)((u8 *)object + 0x1FBC));
    *(s32 *)((u8 *)gParserContext + 0x44) = value;
    *(s32 *)((u8 *)object + 0x1F84) = value;
    return 0x1000;
fail: return -1;
zero: return 0;
#undef gParserContext
#undef ParserStep
#undef GetParsedValue
}

extern "C" s32 freeResourceSlot(s32 *);
extern "C" s32 closeDeviceOperation(void *);
extern "C" s32 clearDeviceCallbacks(void *);
/* Read from the volume's device and, on a 0x15 (partial/OK) result, record the
 * device status in the global at vfManagerBlock+0x44 and in the volume at 0x1F84.
 * Returns 0x1000 on that result, -1 on other non-zero results, or 0 on zero. */
extern "C" s32 volReadSectors(void *volume, s32 buffer, s32 offset, s32 length, s32 blocksRead) {
    s32 result;
    s32 value;
    result = ((s32 (*)(void *, s32, s32, s32, u16, s32))VFipdm_device_read)(*(void **)((u8 *)volume + 0x1FBC), buffer, offset, length, *(u16 *)volume, blocksRead);
    if (result == 0) goto zero;
    if (result != 21) goto fail;
    value = ((s32 (* volatile)(void *))getDeviceValue)(*(void **)((u8 *)volume + 0x1FBC));
    *(s32 *)((u8 *)vfManagerBlock + 0x44) = value;
    *(s32 *)((u8 *)volume + 0x1F84) = value;
    return 0x1000;
fail: return -1;
zero: return 0;
}

extern "C" s32 writeSectorsToDevice(void *, s32, u32, s32, s32, s32);
/* Write a run of sectors through the volume's device: hand the device, buffer,
 * first sector, sector count, the volume's sector size (its first halfword) and
 * the out-count to writeSectorsToDevice.  A retriable device failure
 * (VF_DEV_FAILED) caches the device's own error code in the VF instance and in
 * the volume at +0x1F84 and answers VF_ERR_DEVICE_RETRY so the caller can run
 * the volume's retry handler; any other error is -1 and success is 0. */
extern "C" s32 volWriteSectors(void *volume, s32 buffer, s32 sector, s32 sectorCount, s32 ioCount) {
    s32 result;
    s32 deviceError;
    result = ((s32 (*)(void *, s32, s32, s32, u16, s32))writeSectorsToDevice)(*(void **)((u8 *)volume + 0x1FBC), buffer, sector, sectorCount, *(u16 *)volume, ioCount);
    if (result == 0) goto zero;
    if (result != VF_DEV_FAILED) goto fail;
    deviceError = ((s32 (* volatile)(void *))getDeviceValue)(*(void **)((u8 *)volume + 0x1FBC));
    VF_LAST_DEVICE_ERROR = deviceError;
    VF_VOL_DEVICE_ERROR((u8 *)volume) = deviceError;
    return VF_ERR_DEVICE_RETRY;
fail: return -1;
zero: return 0;
}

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

extern "C" s32 sdCommandIoctlv(s32 fd, s32 command, s32 type, s32 responseKind, s32 argument, s32 dataBuffer, s32 count, s32 blockSize, s32 writeFlag, s32 responseOut, s32 callback, s32 callbackArg);


extern "C" s32 IOS_IoctlAsync(s32, s32, void *, s32, void *, s32, void *, void *);
#pragma push
#pragma use_lmw_stmw off
extern "C" s32 runSdCardCommand(s32 fd, s32 command, s32 type, s32 responseKind,
                                s32 argument, s32 buffer, s32 count, s32 blockSize,
                                s32 writeFlag, s32 response, s32 callback, s32 callbackArg);

#pragma pop

extern "C" s32 setupSdCard(void *arg0);


extern "C" s32 vfPathCmpTailSFN(void *, void *);
#pragma scheduling on
extern "C" s32 VFiPFENT_searchEmptyTailSFN(void *arg0, u32 firstIndex, void *templateArg, s32 *bitmap);

extern "C" void VFiPFSTR_ToUpperNStr(s32 srcStr, u16 maxChars, u8 *dst);

