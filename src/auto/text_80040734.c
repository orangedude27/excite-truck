// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>
/* GX dirty-state bits: __GXData[0x5FC/4] says which transform/BP registers to resend. */
#define GXD_SU_TEX         (1 << 0)
#define GXD_BP_MASK        (1 << 1)
#define GXD_GEN_MODE       (1 << 2)
#define GXD_VCD            (1 << 3)
#define GXD_VAT            (1 << 4)
#define GXD_AMB_COLOR0     (1 << 8)
#define GXD_AMB_COLOR1     (1 << 9)
#define GXD_MAT_COLOR0     (1 << 10)
#define GXD_MAT_COLOR1     (1 << 11)
#define GXD_NUM_COLORS     (1 << 24)
#define GXD_NUM_TEX        (1 << 25)
#define GXD_MTX_IDX        (1 << 26)
#define GXD_PROJECTION     (1 << 27)
#define GXD_VIEWPORT       (1 << 28)
#define GXD_AMB_MAT_MASK   (0xF00)
#define GXD_LIGHT_CHAN_MASK (0x0100F000)
#define GXD_TEX_GEN_MASK    (0x02FF0000)
extern void __GXSetDirtyState(void);
extern void __GXFlushTextureState(void);
extern void __GXSetVAT(void);
extern void __GXSetSUTexRegs(void);
extern void __GXUpdateBPMask(void);
extern void __GXSetProjection(void);
extern void __GXSetViewport(void);
extern void __GXSetMatrixIndex(s32);
extern void GXCPInterruptHandler(short, void *);
typedef void (*GXFifoIntrHandler)(short, void *);
extern void *OSGetCurrentThread(void);
extern void OSSleepThread(void *);
extern void memset(void *, int, unsigned int);
extern unsigned int lbl_8055D958;
extern void *lbl_8055D95C;
extern void *lbl_8055D94C;
extern void OSClearContext(void *);
extern void OSSetCurrentContext(void *);
extern void OSResumeThread(void *);
extern void OSSuspendThread(void *);
#define GXD (*(unsigned int * volatile *)&__GXData)
extern unsigned char lbl_80558E80;
extern int __cntlzw(unsigned int);
extern unsigned int lbl_8055D954;
extern unsigned int lbl_8055D950;
extern unsigned char lbl_8055D948;
extern unsigned int * const __GXData;
#define GX_CP_DISP 0x23C
#define GX_CP_TEX  0x24C
extern u8 FifoObj_8037BA40[];
extern u8 GXShutdownFuncInfo_803036D0[];
extern u32 GXTexRegionAddrTable_80303610[];
typedef union { volatile unsigned char u8; volatile unsigned int u32; } GXCopyFifo;
#define GXCopyWGFifo (*(GXCopyFifo *)0xCC008000)
#define GX_WGPIPE_WPAR 0x0C008000 /* WPAR value aiming the write-gather pipe at 0xCC008000 */
#define WPAR_BUSY 0x1             /* WPAR low bit: write-gather pipe still draining */
extern unsigned int gFinishThreadQueue;
extern unsigned int lbl_8055D930;
extern unsigned int lbl_8055D938;
extern unsigned int lbl_8055D93C;
extern unsigned int lbl_8055D940;
extern unsigned char gDrawDoneFlag;
extern unsigned short *__cpReg;
extern unsigned short *__peReg;
extern unsigned char lbl_8037C0C0[];
extern unsigned char lbl_8037C0E4[];
extern unsigned int *__piReg;
extern unsigned int *__memReg;
extern signed long long OSGetTime(void);
extern unsigned int GXSetBreakPtCallback(unsigned int);
extern unsigned int GXGetLightDir(unsigned int);
extern unsigned int GXLoadLightObjIndx(unsigned int);
extern void GXGetVtxAttrFmt(void);

typedef struct {
    void *base;
    void *top;
    int size;
    int hiWatermark;
    int loWatermark;
    void *rdPtr;
    void *wrPtr;
    int count;
    unsigned char wrap;
} GXFifoObjInternal;
extern unsigned int gDrawDoneCallback;
extern f32 lbl_80560B40;
extern f64 lbl_80560B48;
extern f32 lbl_80560B88;
extern u32 __cvt_fp2unsigned(f32);
  extern void GXGetVtxDesc(void);
  extern void __GXSaveFifo(void);
typedef struct {
    u8 r, g, b, a;
} GXColor;

#ifndef GX_BITSET
#define GX_BITSET(field, pos, size, value) \
    __rlwimi((field), (value), 31 - (pos) - (size) + 1, (pos), (pos) + (size) - 1)
#endif
#define GX_FOG_GET_PROJ(x) ((x) >> 3 & 1)
#define GX_FOG_GET_FSEL(x) ((x) & 7)
#define GX_BP_SET_OPCODE(cmd, opcode) (cmd) = GX_BITSET(cmd, 0, 8, (opcode))
#define GX_BP_SET_FOGPARAM0_A_MANT(reg, x) ((reg) = GX_BITSET((reg), 21, 11, x))
#define GX_BP_SET_FOGPARAM0_A_EXP(reg, x) ((reg) = GX_BITSET((reg), 13, 8, x))
#define GX_BP_SET_FOGPARAM0_A_SIGN(reg, x) ((reg) = GX_BITSET((reg), 12, 1, x))
#define GX_BP_SET_FOGPARAM1_B_MAG(reg, x) ((reg) = GX_BITSET((reg), 8, 24, x))
#define GX_BP_SET_FOGPARAM2_B_SHIFT(reg, x) ((reg) = GX_BITSET((reg), 27, 5, x))
#define GX_BP_SET_FOGPARAM3_C_MANT(reg, x) ((reg) = GX_BITSET((reg), 21, 11, x))
#define GX_BP_SET_FOGPARAM3_C_EXP(reg, x) ((reg) = GX_BITSET((reg), 13, 8, x))
#define GX_BP_SET_FOGPARAM3_C_SIGN(reg, x) ((reg) = GX_BITSET((reg), 12, 1, x))
#define GX_BP_SET_FOGPARAM3_PROJ(reg, x) ((reg) = GX_BITSET((reg), 11, 1, x))
#define GX_BP_SET_FOGPARAM3_FSEL(reg, x) ((reg) = GX_BITSET((reg), 8, 3, x))
#define GX_BP_SET_FOGCOLOR_RGB(reg, x) ((reg) = GX_BITSET((reg), 8, 24, x))
// BP scissor box offset (GXHardwareBP.h): the 20 data bits are one 10-bit
// offset per axis, each already biased and halved by the caller.
#define GX_BP_REG_SCISSOROFFSET 0x59
#define GX_BP_SET_SCISSOROFFSET_OX(reg, x) ((reg) = GX_BITSET((reg), 22, 10, x))
#define GX_BP_SET_SCISSOROFFSET_OY(reg, x) ((reg) = GX_BITSET((reg), 12, 10, x))
#define GX_BP_REG_FOGPARAM0 0xEE
#define GX_BP_REG_FOGPARAM1 0xEF
#define GX_BP_REG_FOGPARAM2 0xF0
#define GX_BP_REG_FOGPARAM3 0xF1
#define GX_BP_REG_FOGCOLOR  0xF2
static volatile union {
    char c;
    short s;
    int i;
    unsigned char uc;
    unsigned short us;
    unsigned int ui;
    float f;
} WGPIPE : 0xCC008000;
#define GX_FIFO_CMD_LOAD_BP_REG 0x61
#define GX_BP_LOAD_REG(data) \
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG; \
    WGPIPE.i = (data)
#define GX_FIFO_CMD_NOOP 0x00
#define GX_FIFO_CMD_LOAD_CP_REG 0x08
#define GX_CP_LOAD_REG(addr, data) \
    WGPIPE.c = GX_FIFO_CMD_LOAD_CP_REG; \
    WGPIPE.c = (addr); \
    WGPIPE.i = (data)

// CP vertex attribute format registers, one per group, the eight vertex
// formats addressed by the low bits (include/revolution/GX/GXHardwareCP.h)
#define GX_CP_REG_VAT_GROUP0 0x70 // position
#define GX_CP_REG_VAT_GROUP1 0x80 // normal
#define GX_CP_REG_VAT_GROUP2 0x90 // colour and texture coordinates

// GXData's vertex attribute table: vatA/vatB/vatC hold one register word per
// vertex format at 0x1C, 0x3C and 0x5C, and 0x5FB is the byte of dirty bits.
#define GX_VAT_DIRTY(base) (*(unsigned char *)((char *)(base) + 0x5FB))
#define GX_VAT_WORD(ptr, off) ((ptr)[(off) / sizeof(unsigned int)])

typedef struct {
    unsigned short unused0 : 11;
    unsigned short pointSize : 1;
    unsigned short unused1 : 4;
} GXPointSizeReg;

typedef struct {
    unsigned short unused0 : 12;
    unsigned short attenuationK : 1;
    unsigned short unused1 : 3;
} GXAttnKReg;

typedef struct {
    unsigned short unused0 : 13;
    unsigned short distanceAttn : 1;
    unsigned short unused1 : 2;
} GXDistAttnReg;

typedef struct {
    unsigned int unused0 : 23;
    unsigned int gamma : 2;
    unsigned int unused1 : 7;
} GXDispCopyGammaReg;

typedef struct {
    unsigned int unused : 28;
    unsigned int wrapT : 2;
    unsigned int wrapS : 2;
} GXTexWrapReg;

typedef struct {
    int attr;
    int compCnt;
    int compType;
    unsigned char shift;
} GXVtxAttrFmtList;

          static void __GXGetTexTileShift_8003DB9C(unsigned int fmt, unsigned int *rowTileS, unsigned int *colTileS) {
      switch (fmt) {
      case 0x0:
      case 0x8:
      case 0xE:
      case 0x20:
      case 0x30:
          *rowTileS = 3;
          *colTileS = 3;
          break;
      case 0x1:
      case 0x2:
      case 0x9:
      case 0x11:
      case 0x22:
      case 0x27:
      case 0x28:
      case 0x29:
      case 0x39:
      case 0x3A:
          *rowTileS = 3;
          *colTileS = 2;
          break;
      case 0x3:
      case 0x4:
      case 0x5:
      case 0x6:
      case 0xA:
      case 0x13:
      case 0x16:
      case 0x23:
      case 0x2B:
      case 0x2C:
      case 0x3C:
          *rowTileS = 2;
          *colTileS = 2;
          break;
      default:
          *rowTileS = *colTileS = 0;
          break;
      }
  }

typedef struct _GXLightObjImpl {
      char UNK_0x0[0xC];
      char UNK_0xC[0x4];
      f32 aa;
      f32 ab;
      f32 ac;
      f32 ka;
      f32 kb;
      f32 kc;
  } GXLightObjImpl;

  typedef enum _GXDistAttnFn {
      GX_DA_OFF,
      GX_DA_GENTLE,
      GX_DA_MEDIUM,
      GX_DA_STEEP
  } GXDistAttnFn;

  extern char lbl_8055D949;
  extern char lbl_8055D960;
  extern int OSDisableInterrupts(void);
  extern void OSRestoreInterrupts(void);

int __GXShutdown(int shutdown);
void *GXInit(void *arg0, unsigned int arg1);
void GXSetVtxDescv(unsigned int *list);
f32 GXGetYScaleFactor(u32 efbHeight, u32 xfbHeight);
void GXLoadTexObjPreLoaded(void *__restrict obj, void *__restrict region, int map);

void GXSetMisc(s32, u32);
void __GXFifoInit(void);
void GXInitFifoBase(void *, void *, u32);
void GXSetCPUFifo(void *);
void GXSetGPFifo(unsigned int *);
void OSRegisterShutdownFunction(void *);
void __GXPEInit(void);
u32 PPCMfhid2(void);
void PPCMtwpar(u32);
void PPCMthid2(u32);
void __GXFlushTextureState(void);
void __GXInitRevisionBits(void);
void GXInitTexCacheRegion(void *, signed char, unsigned int, int, unsigned int, int);
void GXInitTlutRegion(unsigned int *, int, int);
void __GXSetIndirectMask(s32);
void __GXSetTmemConfig(s32);
void __GXInitGX(void);
void OSRegisterVersion(s32);
#pragma push
#pragma opt_common_subs off
#pragma pop
int VIGetTvFormat(void);
extern unsigned char lbl_803034A0[];
extern unsigned char lbl_803038D8[];
extern unsigned char lbl_80303950[];
extern unsigned char lbl_8030398C[];
extern unsigned char lbl_803039C8[];
extern unsigned char lbl_80560B24;
extern unsigned char lbl_80560B25;
extern unsigned char lbl_80560B26;
extern unsigned char lbl_80560B27;
extern unsigned char lbl_80560B28;
extern unsigned char lbl_80560B29;
extern unsigned char lbl_80560B2A;
extern unsigned char lbl_80560B2B;
extern float lbl_80560B2C;
extern float lbl_80560B30;
void GXClearVtxDesc(void);
void GXInvalidateVtxCache(void);
void GXSetNumTexGens(unsigned int value);
void GXSetArray(s32 arg0, unsigned int arg1, unsigned int arg2);
void GXSetVtxAttrFmtv(s16 fmt, const GXVtxAttrFmtList *list);
void GXSetTexCoordGen2(unsigned int coord, int func, unsigned int line, unsigned int nrm, unsigned int normalize, int postmtx);
void GXSetLineWidth(s32 width, s32 format);
void GXSetPointSize(s32 size, s32 format);
void GXEnableTexOffsets(s32 texMap, s32 line, s32 point);
void GXLoadPosMtxImm(const f32 mtx[3][4], u32 id);
void GXLoadNrmMtxImm(const f32 mtx[3][4], u32 id);
void GXSetCurrentMtx(s32 arg0);
void GXLoadTexMtxImm(const f32 *mtx, u32 id, s32 type);
void GXSetViewport(f32 xOrig, f32 yOrig, f32 width, f32 height, f32 nearZ, f32 farZ);
void GXSetProjectionv(float *arg0);
void GXSetCoPlanar(s32 enable);
void GXSetCullMode(unsigned int mode);
void GXSetClipMode(s32 arg0);
void GXSetScissor(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GXSetScissorBoxOffset();
void GXSetNumChans(s32 num);
void GXSetChanAmbColor_Internal(s32 type, void *color);
void GXSetChanMatColor_Internal(s32 type, void *color);
void GXInvalidateTexAll(void);
void *GXSetTexRegionCallback(void *callback);
void *GXSetTlutRegionCallback(void *callback);
void GXInitTexObj(void *obj, void *image, unsigned short width, unsigned short height, int format, int wrapS, int wrapT, int mipmap);
 void GXLoadTexObj(void *obj, unsigned int map);
void GXSetTevOrder(int stage, int texCoord, int texMap, int color);
void GXSetNumTevStages(u8 count);
void GXSetTevOp(int stage, int mode);
void GXSetAlphaCompare(s32 comp0, s32 ref0, s32 op, s32 comp1, s32 ref1);
void GXSetZTexture(s32 op, s32 format, s32 bias);
void GXSetTevKColorSel(s32 arg0, s32 arg1);
void GXSetTevKAlphaSel(s32 arg0, s32 arg1);
void GXSetTevSwapMode(s32 arg0, s32 arg1, s32 arg2);
void GXSetTevSwapModeTable(s32 index, s32 rasSel, s32 texSel, s32 rasSel2, s32 texSel2);
void GXSetTevDirect(int arg0);
void GXSetNumIndStages(unsigned int value);
void GXSetIndTexCoordScale(s32 stage, s32 scaleS, s32 scaleT);
void GXSetFog(int type, GXColor color, f32 start, f32 end, f32 near, f32 far);
void GXSetFogRangeAdj(int adjEnable, u16 center, const u16 *rangeAdjTable);
void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
void GXSetColorUpdate(s32 enable);
void GXSetAlphaUpdate(s32 enable);
void GXSetZMode(s32 enable, s32 func, s32 update);
void GXSetZCompLoc(s32 enable);
void GXSetDither(s32 enable);
void GXSetDstAlpha(s32 enable, s32 alpha);
void GXSetPixelFmt(s32 pixelFmt, s32 zFmt);
void GXSetFieldMask(s32 even, s32 odd);
void GXSetFieldMode(s32 mode, s32 field);
void GXSetDispCopySrc(s32 left, s32 top, s32 width, s32 height);
void GXSetDispCopyDst();
unsigned int GXSetDispCopyYScale(f32 yScale);
void GXSetCopyClamp(s32 value);
void GXSetCopyFilter(int arg0, unsigned char *arg1, int arg2, unsigned char *arg3);
void GXSetDispCopyGamma(s32 arg0);
void GXSetDispCopyFrame2Field(s32 value);
void GXClearBoundingBox(void);
void GXInitLightAttnK(s32 arg0);
void GXGetPointSize(s32 arg0);
void GXInitLightDistAttn(unsigned int arg0);
void GXInitLightAttnA(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GXGetCullMode(s32 arg0, u8 arg1);
void GXGetLineWidth(s32 arg0);
void GXInitLightSpot(s32 arg0, s32 arg1);
void GXGetLightPos(unsigned int x, unsigned int y, unsigned int z);
void GXSetGPMetric(unsigned int metric1, unsigned int metric2);
void GXClearGPMetric(void);
void GXSetCopyClear(unsigned char *color, unsigned int depth);
void GXSetChanCtrl(int, unsigned char, int, int, int, int, int);

extern unsigned char lbl_8037C0C0[0x24];
extern void OSReport(void *, ...);
extern char lbl_803036E0[];
extern char lbl_803036F8[];

#pragma use_lmw_stmw off
typedef struct GPFifoCopy {
    unsigned int w0, w1, w2, w3, w4, w5, w6, w7, w8;
} GPFifoCopy;
#pragma push
#pragma opt_pointer_aliasing on
#pragma pop

#pragma dont_inline on
#pragma dont_inline reset


extern unsigned int lbl_8055D954;
extern unsigned short *__cpReg;
extern unsigned int lbl_8055D950;
extern unsigned char lbl_8055D948;
extern void GXGetVtxDesc(void);
extern void __GXSaveFifo(void);

// The texture filter and anisotropy codes of GXTypes.h; this unit carries no
// Revolution headers, so the two the texture-object setters take are spelled out.
typedef enum _GXTexFilter {
    GX_NEAR,
    GX_LINEAR,
    GX_NEAR_MIP_NEAR,
    GX_LIN_MIP_NEAR,
    GX_NEAR_MIP_LIN,
    GX_LIN_MIP_LIN
} GXTexFilter;

typedef enum _GXAnisotropy {
    GX_ANISO_1,
    GX_ANISO_2,
    GX_ANISO_4,
    GX_MAX_ANISOTROPY
} GXAnisotropy;

// The first two words of a GXTexObj: images of the BP texmode0/texmode1 registers,
// which the driver sends out when the texture is bound.
typedef struct { unsigned int mode0; unsigned int mode1; } __GXTexObjInt;

// Where the level-of-detail settings live in those two words (GX_BITSET positions,
// counted from the MSB; the BP bit number counted from the LSB is 31 - position).
#define TEXMODE0_LODBIAS_FIELD 15   // 8 bits: lod_bias * 32
#define TEXMODE0_BIASCLAMP_FIELD 10 // 1 bit:  keep the LOD bias in range
#define TEXMODE0_ANISO_FIELD 11     // 2 bits: GXAnisotropy
#define TEXMODE0_EDGELOD_FIELD 23   // 1 bit:  set when edge LOD is off
#define TEXMODE0_MINFILT_FIELD 24   // 3 bits: GX2HWFiltConv[min_filt]
#define TEXMODE0_MAGFILT_FIELD 27   // 1 bit:  set when mag_filt == GX_LINEAR
#define TEXMODE1_MINLOD_FIELD 24    // 8 bits: min_lod * 16
#define TEXMODE1_MAXLOD_FIELD 16    // 8 bits: max_lod * 16

static unsigned char GX2HWFiltConv[6] = { 0x00, 0x04, 0x01, 0x05, 0x02, 0x06 };
#pragma dont_inline on
#pragma dont_inline reset

#pragma dont_inline on
#pragma dont_inline reset

#pragma dont_inline on
#pragma dont_inline reset

extern GXFifoIntrHandler __OSSetInterruptHandler(int, GXFifoIntrHandler);
extern unsigned int __OSUnmaskInterrupts(unsigned int);


extern void *lbl_8055D94C;


// GXAttr as this build of the GX library counts it: GX_VA_NBT still sits right
// after GX_VA_NRM here. include/revolution/GX/GXTypes.h documents the newer
// numbering, where NBT moved down next to GX_VA_MAX_ATTR - GXSetVtxDescv below
// was built with that one.
typedef enum _GXAttr {
    GX_VA_PNMTXIDX,   // position / normal matrix index
    GX_VA_TEX0MTXIDX, // GX_TEXCOORD0 matrix index
    GX_VA_TEX1MTXIDX,
    GX_VA_TEX2MTXIDX,
    GX_VA_TEX3MTXIDX,
    GX_VA_TEX4MTXIDX,
    GX_VA_TEX5MTXIDX,
    GX_VA_TEX6MTXIDX,
    GX_VA_TEX7MTXIDX,
    GX_VA_POS,        // 09 position
    GX_VA_NRM,        // 10 normal
    GX_VA_NBT,        // 11 normal, binormal and tangent
    GX_VA_CLR0,       // 12 color 0
    GX_VA_CLR1,       // 13 color 1
    GX_VA_TEX0,       // 14 texture coordinate 0
    GX_VA_TEX1,
    GX_VA_TEX2,
    GX_VA_TEX3,
    GX_VA_TEX4,
    GX_VA_TEX5,
    GX_VA_TEX6,
    GX_VA_TEX7,       // 21 texture coordinate 7
    GX_POS_MTX_ARRAY, // 22
    GX_NRM_MTX_ARRAY, // 23
    GX_TEX_MTX_ARRAY, // 24
    GX_LIGHT_ARRAY,   // 25

    GX_VA_NULL = 0xff
} GXAttr;

// How one attribute's data reaches the display list.
typedef enum _GXAttrType {
    GX_NONE,   // no data sent
    GX_DIRECT, // data sent directly to the FIFO
    GX_INDEX8, // 8-bit index sent to the FIFO
    GX_INDEX16 // 16-bit index sent to the FIFO
} GXAttrType;

// Where each attribute's GXAttrType lives (GX_BITSET position, counted from the
// MSB) in the vcdLo / vcdHi vertex descriptor words.
#define VCD_PNMTXIDX_FIELD 31
#define VCD_TEX0MTXIDX_FIELD 30
#define VCD_TEX1MTXIDX_FIELD 29
#define VCD_TEX2MTXIDX_FIELD 28
#define VCD_TEX3MTXIDX_FIELD 27
#define VCD_TEX4MTXIDX_FIELD 26
#define VCD_TEX5MTXIDX_FIELD 25
#define VCD_TEX6MTXIDX_FIELD 24
#define VCD_TEX7MTXIDX_FIELD 23
#define VCD_POS_FIELD 21
#define VCD_NRM_FIELD 19
#define VCD_CLR0_FIELD 17
#define VCD_CLR1_FIELD 15
#define VCD_TC0_FIELD 30
#define VCD_TC1_FIELD 28
#define VCD_TC2_FIELD 26
#define VCD_TC3_FIELD 24
#define VCD_TC4_FIELD 22
#define VCD_TC5_FIELD 20
#define VCD_TC6_FIELD 18
#define VCD_TC7_FIELD 16

#define DIRTY_VCD 0x8 // vertex descriptor changed; GX_DIRTY_VCD in GXTypes.h

// __GXData's vertex-descriptor part. The library grew __GXData_struct
// (include/revolution/GX/__gx.h) past the GameCube layout it describes, so the
// normal bookkeeping sits at 0x520 and the dirty flags at 0x5FC here.
typedef struct {
    u8 unused_000[0x14];
    u32 vcdLo;                    // 0x14 descriptor for attributes 0-13
    u32 vcdHi;                    // 0x18 descriptor for GX_VA_TEX0-7
    u8 unused_01C[0x520 - 0x1C];
    u32 normalType;               // 0x520 GXAttrType of the normal data
    u8 normal;                    // 0x524 GX_VA_NRM is enabled
    u8 binormal;                  // 0x525 GX_VA_NBT is enabled
    u8 unused_526[0x5FC - 0x526];
    u32 dirtyState;               // 0x5FC what __GXSetDirtyState has to resend
} GXVtxDescData;

// Written as a cast rather than a local pointer: every case reloads __GXData.
#define gxdata ((GXVtxDescData *)__GXData)

// __GXData's draw bookkeeping head, what GXBegin, __GXSendFlushPrim and
// __GXCalculateVLim work on. include/revolution/GX/GXInit.h spells the same
// block out but leaves 0x4 unnamed (SHORT_0x4): it is the channel count the
// driver flushes, and 0x6 is the vertex size __GXCalculateVLim derives from the
// vertex descriptor.
typedef struct {
    u16 unused_000;     // 0x00 primitive word GXBegin tests for "no primitive"
    u16 lastWriteWasXF; // 0x02 last FIFO command was an XF load, not a BP one
    u16 numChans;       // 0x04 color channels to send with the flush primitive
    u16 vLim;           // 0x06 attribute words per channel
} GXDrawData;

#define gxdraw ((GXDrawData *)__GXData)

// GXPrimitive of GXTypes.h: the strip that carries the flush data.
#define GX_TRIANGLESTRIP 0x98

extern unsigned char lbl_80558E38;
extern unsigned char lbl_80558E3C;
extern unsigned char lbl_80558E40;


static inline void SETVAT(unsigned int *vatA, unsigned int *vatB, unsigned int *vatC,
                          int attr, int compCnt, int compType, unsigned char shift) {
    switch (attr) {
    case 9:
        *vatA = __rlwimi(*vatA, compCnt, 0, 31, 31);
        *vatA = __rlwimi(*vatA, compType, 1, 28, 30);
        *vatA = __rlwimi(*vatA, shift, 4, 23, 27);
        break;
    case 10:
    case 25:
        *vatA = __rlwimi(*vatA, compType, 10, 19, 21);
        if (compCnt == 2) {
            *vatA = __rlwimi(*vatA, 1, 9, 22, 22);
            *vatA = __rlwimi(*vatA, 1, 31, 0, 0);
        } else {
            *vatA = __rlwimi(*vatA, compCnt, 9, 22, 22);
            *vatA = __rlwimi(*vatA, 0, 31, 0, 0);
        }
        break;
    case 11:
        *vatA = __rlwimi(*vatA, compCnt, 13, 18, 18);
        *vatA = __rlwimi(*vatA, compType, 14, 15, 17);
        break;
    case 12:
        *vatA = __rlwimi(*vatA, compCnt, 17, 14, 14);
        *vatA = __rlwimi(*vatA, compType, 18, 11, 13);
        break;
    case 13:
        *vatA = __rlwimi(*vatA, compCnt, 21, 10, 10);
        *vatA = __rlwimi(*vatA, compType, 22, 7, 9);
        *vatA = __rlwimi(*vatA, shift, 25, 2, 6);
        break;
    case 14:
        *vatB = __rlwimi(*vatB, compCnt, 0, 31, 31);
        *vatB = __rlwimi(*vatB, compType, 1, 28, 30);
        *vatB = __rlwimi(*vatB, shift, 4, 23, 27);
        break;
    case 15:
        *vatB = __rlwimi(*vatB, compCnt, 9, 22, 22);
        *vatB = __rlwimi(*vatB, compType, 10, 19, 21);
        *vatB = __rlwimi(*vatB, shift, 13, 14, 18);
        break;
    case 16:
        *vatB = __rlwimi(*vatB, compCnt, 18, 13, 13);
        *vatB = __rlwimi(*vatB, compType, 19, 10, 12);
        *vatB = __rlwimi(*vatB, shift, 22, 5, 9);
        break;
    case 17:
        *vatB = __rlwimi(*vatB, compCnt, 27, 4, 4);
        *vatB = __rlwimi(*vatB, compType, 28, 1, 3);
        *vatC = __rlwimi(*vatC, shift, 0, 27, 31);
        break;
    case 18:
        *vatC = __rlwimi(*vatC, compCnt, 5, 26, 26);
        *vatC = __rlwimi(*vatC, compType, 6, 23, 25);
        *vatC = __rlwimi(*vatC, shift, 9, 18, 22);
        break;
    case 19:
        *vatC = __rlwimi(*vatC, compCnt, 14, 17, 17);
        *vatC = __rlwimi(*vatC, compType, 15, 14, 16);
        *vatC = __rlwimi(*vatC, shift, 18, 9, 13);
        break;
    case 20:
        *vatC = __rlwimi(*vatC, compCnt, 23, 8, 8);
        *vatC = __rlwimi(*vatC, compType, 24, 5, 7);
        *vatC = __rlwimi(*vatC, shift, 27, 0, 4);
        break;
    }
}


static inline void SETVAT_LIST(unsigned int *vatA, unsigned int *vatB, unsigned int *vatC,
                               const GXVtxAttrFmtList *list) {
    int attr = list->attr;
    unsigned char shift = list->shift;
    int compType = list->compType;
    int compCnt = list->compCnt;

    switch (attr) {
    case 9:
        *vatA = __rlwimi(*vatA, compCnt, 0, 31, 31);
        *vatA = __rlwimi(*vatA, compType, 1, 28, 30);
        *vatA = __rlwimi(*vatA, shift, 4, 23, 27);
        break;
    case 10:
    case 25:
        *vatA = __rlwimi(*vatA, compType, 10, 19, 21);
        if (compCnt == 2) {
            *vatA = __rlwimi(*vatA, 1, 9, 22, 22);
            *vatA = __rlwimi(*vatA, 1, 31, 0, 0);
        } else {
            *vatA = __rlwimi(*vatA, compCnt, 9, 22, 22);
            *vatA = __rlwimi(*vatA, 0, 31, 0, 0);
        }
        break;
    case 11:
        *vatA = __rlwimi(*vatA, compCnt, 13, 18, 18);
        *vatA = __rlwimi(*vatA, compType, 14, 15, 17);
        break;
    case 12:
        *vatA = __rlwimi(*vatA, compCnt, 17, 14, 14);
        *vatA = __rlwimi(*vatA, compType, 18, 11, 13);
        break;
    case 13:
        *vatA = __rlwimi(*vatA, compCnt, 21, 10, 10);
        *vatA = __rlwimi(*vatA, compType, 22, 7, 9);
        *vatA = __rlwimi(*vatA, shift, 25, 2, 6);
        break;
    case 14:
        *vatB = __rlwimi(*vatB, compCnt, 0, 31, 31);
        *vatB = __rlwimi(*vatB, compType, 1, 28, 30);
        *vatB = __rlwimi(*vatB, shift, 4, 23, 27);
        break;
    case 15:
        *vatB = __rlwimi(*vatB, compCnt, 9, 22, 22);
        *vatB = __rlwimi(*vatB, compType, 10, 19, 21);
        *vatB = __rlwimi(*vatB, shift, 13, 14, 18);
        break;
    case 16:
        *vatB = __rlwimi(*vatB, compCnt, 18, 13, 13);
        *vatB = __rlwimi(*vatB, compType, 19, 10, 12);
        *vatB = __rlwimi(*vatB, shift, 22, 5, 9);
        break;
    case 17:
        *vatB = __rlwimi(*vatB, compCnt, 27, 4, 4);
        *vatB = __rlwimi(*vatB, compType, 28, 1, 3);
        *vatC = __rlwimi(*vatC, shift, 0, 27, 31);
        break;
    case 18:
        *vatC = __rlwimi(*vatC, compCnt, 5, 26, 26);
        *vatC = __rlwimi(*vatC, compType, 6, 23, 25);
        *vatC = __rlwimi(*vatC, shift, 9, 18, 22);
        break;
    case 19:
        *vatC = __rlwimi(*vatC, compCnt, 14, 17, 17);
        *vatC = __rlwimi(*vatC, compType, 15, 14, 16);
        *vatC = __rlwimi(*vatC, shift, 18, 9, 13);
        break;
    case 20:
        *vatC = __rlwimi(*vatC, compCnt, 23, 8, 8);
        *vatC = __rlwimi(*vatC, compType, 24, 5, 7);
        *vatC = __rlwimi(*vatC, shift, 27, 0, 4);
        break;
    }
}

void GXSetMisc(s32 token, u32 value) {
    /* Apply a GX misc setting: token 1 updates vertex/dirty state, tokens 2 and 3 set boolean flags in GX state. */
    switch (token) {
    case 2:
        goto set_flag_5f9;
    case 0:
        goto out;
    case 1:
        goto set_vertex_misc;
    case 3:
        goto set_flag_5fa;
    default:
        goto out;
    }

set_vertex_misc:
    {
        u32 maskedValue;
        u32 leadingZeros;
        unsigned int *gxData;
        maskedValue = value & 0xFFFF;
        gxData = __GXData;
        *(u16 *)((u8 *)gxData + 4) = (u16)value;
        leadingZeros = __cntlzw((unsigned int)maskedValue);
        *(u16 *)gxData = (u16)(leadingZeros >> 5);
        *(u16 *)((u8 *)gxData + 2) = 1;
        if (maskedValue == 0) return;
        gxData[0x5FC / 4] |= 8;
        return;
    }

set_flag_5f9:
    *((u8 *)__GXData + 0x5F9) = value != 0;
    return;

set_flag_5fa:
    *((u8 *)__GXData + 0x5FA) = value != 0;
    return;

out:
    return;
}

void GXGetVtxDesc(void) {
    /* GX state sync used in this unit: if dirty flags are set, flush GX state,
     * then issue 8 zero writes to the write-gather pipe and sync. */
    if (__GXData[0x5FC / 4] != 0) {
        __GXSetDirtyState();
    }
    *(volatile unsigned int *)0xCC008000 = 0;
    *(volatile unsigned int *)0xCC008000 = 0;
    *(volatile unsigned int *)0xCC008000 = 0;
    *(volatile unsigned int *)0xCC008000 = 0;
    *(volatile unsigned int *)0xCC008000 = 0;
    *(volatile unsigned int *)0xCC008000 = 0;
    *(volatile unsigned int *)0xCC008000 = 0;
    *(volatile unsigned int *)0xCC008000 = 0;
    PPCSync();
}

void GXGetVtxDescv(void) {
    /* Wait for the write-gather pipe to finish draining, then re-aim WPAR at
       the write-gather FIFO (0xCC008000). */
    while (PPCMfwpar() & WPAR_BUSY) {
    }
    PPCMtwpar(GX_WGPIPE_WPAR);
}

extern unsigned int *__memReg;
extern char __GXIsGPFifoReady(void);
extern signed long long OSGetTime(void);
#pragma dont_inline on
#pragma use_lmw_stmw off
  /* RealName: __GXAbort (RVL SDK GXMisc.h) -- the name this unit was given is the
   * SDK's vertex-format getter, which lives in GXAttr.c.
   *
   * Wait for the GP read pointer to hold still for 8 ticks (the command FIFO has
   * drained and the Graphics processor is idle), then pulse the PI frame-abort
   * register to kill the frame in flight.  __GXShutdown() runs this right after
   * marking the GX FIFO live; the longer sibling below (GXAbortFrame) is the same
   * wait followed by the FIFO cleanup. */
void GXGetVtxAttrFmt(void) {
    #define GX_FIFO_LIVE     0x5FA                            /* __GXData byte: the GX FIFO is set up */
    #define GP_READ_PTR_HI   0x4E                             /* __memReg: GP read pointer, high half */
    #define GP_READ_PTR_LO   0x50                             /* __memReg: GP read pointer, low half */
    #define PI_FRAME_ABORT   (*(volatile unsigned int *)0xCC003018) /* __piReg[6]: abort the frame in flight */
    #define FIFO_IDLE_TICKS  8                                /* the read pointer must hold still this long */
    #define ABORT_HOLD_TICKS 50                               /* frame abort held active */
    #define ABORT_GAP_TICKS  5                                /* and idle after it drops */
    unsigned int prevPtr, curPtr;
    signed long long startTime, nowTime;
    unsigned int *gxData = __GXData;

    if (*(unsigned char *)((char *)gxData + GX_FIFO_LIVE) &&
        (((unsigned int)__GXIsGPFifoReady() & 0xFF) != 0)) {
        unsigned int hi, prevHi, lo;
        volatile unsigned short *reg = (volatile unsigned short *)__memReg;
        hi = reg[GP_READ_PTR_HI / 2];
        do {
            prevHi = hi;
            lo = reg[GP_READ_PTR_LO / 2];
            hi = reg[GP_READ_PTR_HI / 2];
        } while (hi != prevHi);
        prevPtr = (hi << 16) | lo;

        for (;;) {
            unsigned int hi2, prevHi2, lo2;
            startTime = OSGetTime();
            do {
                nowTime = OSGetTime();
            } while (nowTime - startTime <= FIFO_IDLE_TICKS);
            {
                volatile unsigned short *reg2 = (volatile unsigned short *)__memReg;
                hi2 = reg2[GP_READ_PTR_HI / 2];
                do {
                    prevHi2 = hi2;
                    lo2 = reg2[GP_READ_PTR_LO / 2];
                    hi2 = reg2[GP_READ_PTR_HI / 2];
                } while (hi2 != prevHi2);
            }
            curPtr = (hi2 << 16) | lo2;
            {
                unsigned int previous = prevPtr;
                prevPtr = curPtr;
                if (curPtr != previous)
                    continue;
            }
            break;
        }
    }

    PI_FRAME_ABORT = 1;
    startTime = OSGetTime();
    do { nowTime = OSGetTime(); } while (nowTime - startTime <= ABORT_HOLD_TICKS);
    PI_FRAME_ABORT = 0;
    startTime = OSGetTime();
    do { nowTime = OSGetTime(); } while (nowTime - startTime <= ABORT_GAP_TICKS);
    #undef GX_FIFO_LIVE
    #undef GP_READ_PTR_HI
    #undef GP_READ_PTR_LO
    #undef PI_FRAME_ABORT
    #undef FIFO_IDLE_TICKS
    #undef ABORT_HOLD_TICKS
    #undef ABORT_GAP_TICKS
}
#pragma dont_inline reset
#pragma use_lmw_stmw off
extern char __GXIsGPFifoReady(void) __attribute__((noinline));
#pragma dont_inline reset
#pragma use_lmw_stmw off
void GXGetVtxAttrFmtv(void) {
    /* Reset the GX command FIFO so the CPU can take the Graphics back: spin until
     * the GP read pointer stops moving (the FIFO has drained), pulse the PI frame
     * abort to kill the frame in flight, clean the GP FIFO and GX's revision
     * bits, drop the cached BP state and push 32 bytes of zero down the
     * write-gather pipe.  The game runs this just before GXInit() when it
     * re-initialises video (GXReinit) and from OSFatal() before it takes over
     * the framebuffer. */
    #define GX_FIFO_LIVE     0x5FA                            /* __GXData byte: the GX FIFO is set up */
    #define GX_DIRTY_STATE   0x5FC                            /* __GXData word: state __GXSetDirtyState() must resend */
    #define GP_READ_PTR_HI   0x4E                             /* __memReg: GP read pointer, high half */
    #define GP_READ_PTR_LO   0x50                             /* __memReg: GP read pointer, low half */
    #define PI_FRAME_ABORT   (*(volatile unsigned int *)0xCC003018) /* __piReg[6]: abort the frame in flight */
    #define WGPIPE_WORD      (*(volatile unsigned int *)0xCC008000) /* GX_WRITE_U32's port */
    #define FIFO_IDLE_TICKS  8                                /* the read pointer must hold still this long */
    #define ABORT_HOLD_TICKS 50                               /* frame abort held active */
    #define ABORT_GAP_TICKS  5                                /* and idle after it drops */
    unsigned int prevPtr, curPtr;
    signed long long startTime, nowTime;
    unsigned int *gxData = __GXData;
    if (*(unsigned char *)((char *)gxData + GX_FIFO_LIVE) &&
        (((unsigned int)__GXIsGPFifoReady() & 0xFF) != 0)) {
        unsigned int prevHi, hi, lo;
        volatile unsigned short *reg = (volatile unsigned short *)__memReg;
        hi = reg[GP_READ_PTR_HI / 2];
        do {
            prevHi = hi;
            lo = reg[GP_READ_PTR_LO / 2];
            hi = reg[GP_READ_PTR_HI / 2];
        } while (hi != prevHi);
        prevPtr = (hi << 16) | lo;
        for (;;) {
            unsigned int prevHi2, lo2, hi2;
            startTime = OSGetTime();
            do {
                nowTime = OSGetTime();
            } while (nowTime - startTime <= FIFO_IDLE_TICKS);
            {
                volatile unsigned short *reg2 = (volatile unsigned short *)__memReg;
                hi2 = reg2[GP_READ_PTR_HI / 2];
                do {
                    prevHi2 = hi2;
                    lo2 = reg2[GP_READ_PTR_LO / 2];
                    hi2 = reg2[GP_READ_PTR_HI / 2];
                } while (hi2 != prevHi2);
            }
            curPtr = (hi2 << 16) | lo2;
            {
                unsigned int previous = prevPtr;
                prevPtr = curPtr;
                if (curPtr != previous)
                    continue;
            }
            break;
        }
    }
    PI_FRAME_ABORT = 1;
    startTime = OSGetTime();
    do {
        nowTime = OSGetTime();
    } while (nowTime - startTime <= ABORT_HOLD_TICKS);
    PI_FRAME_ABORT = 0;
    startTime = OSGetTime();
    do {
        nowTime = OSGetTime();
    } while (nowTime - startTime <= ABORT_GAP_TICKS);
    if (((unsigned int)__GXIsGPFifoReady() & 0xFF) == 0)
        return;
    __GXCleanGPFifo();
    __GXInitRevisionBits();
    gxData[GX_DIRTY_STATE / 4] = 0;
    if (gxData[GX_DIRTY_STATE / 4] != 0) {
        __GXSetDirtyState();
    }
    WGPIPE_WORD = 0;
    WGPIPE_WORD = 0;
    WGPIPE_WORD = 0;
    WGPIPE_WORD = 0;
    WGPIPE_WORD = 0;
    WGPIPE_WORD = 0;
    WGPIPE_WORD = 0;
    WGPIPE_WORD = 0;
    PPCSync();
    #undef GX_FIFO_LIVE
    #undef GX_DIRTY_STATE
    #undef GP_READ_PTR_HI
    #undef GP_READ_PTR_LO
    #undef PI_FRAME_ABORT
    #undef WGPIPE_WORD
    #undef FIFO_IDLE_TICKS
    #undef ABORT_HOLD_TICKS
    #undef ABORT_GAP_TICKS
}
#pragma use_lmw_stmw reset

// __GXData is the GX data block (the SDK's `gx`). The game's copy is bigger than
// struct __GXData_struct in <revolution/GX/__gx.h> -- its dirtyState sits at
// 0x5FC, not 0x4F0 -- so only the head fields this file uses are named here.
typedef struct {
    /* 0x000 */ unsigned short vNum;
    /* 0x002 */ unsigned short bpSent;
    /* 0x004 */ char pad_004[0x5F8];
    /* 0x5FC */ unsigned int dirtyState;
} GXDataHead;
#define GX_DATA ((GXDataHead *)__GXData)

// RAS command word that pushes a 16-bit draw token to the BP: token in bits
// 0-15, BP register address (0 here) in bits 16-23, opcode in bits 24-31. The
// SDK's GXSetDrawSync sends its token twice, once with each opcode.
#define GX_RAS_TOKEN_OPCODE_FIRST 0x48
#define GX_RAS_TOKEN_OPCODE_LAST 0x47

// This unit declares OSRestoreInterrupts as taking no argument, so the saved
// mask has to be passed through a pointer of the right type.
typedef void (*GXRestoreInterruptsFn)(s32);

/* Pushes a 16-bit draw token to the BP as a pair of RAS commands (the FIFO byte
 * GX_FIFO_CMD_LOAD_BP_REG hands the next word to the BP as a command), re-sends
 * the BP state if it went dirty, flushes the write-gather pipe with 32 bytes of
 * zero and clears gx->bpSent so the next draw pushes the BP state again.
 * Interrupts stay off so no other thread can interleave a FIFO write. */
void GXMiscInit(s32 token) {
    union {
        unsigned int value;
        struct {
            unsigned int top : 8;
            unsigned int middle : 8;
            unsigned int low : 16;
        } fields;
    } command;
    s32 interruptMask;
    volatile unsigned char *fifoByte = (volatile unsigned char *)0xCC008000;
    volatile unsigned int *fifoWord = (volatile unsigned int *)0xCC008000;

    interruptMask = OSDisableInterrupts();
    command.value = (unsigned int)token | (GX_RAS_TOKEN_OPCODE_FIRST << 24);
    *fifoByte = GX_FIFO_CMD_LOAD_BP_REG;
    *fifoWord = command.value;
    command.fields.low = (unsigned int)token;
    command.fields.top = GX_RAS_TOKEN_OPCODE_LAST;
    *fifoByte = GX_FIFO_CMD_LOAD_BP_REG;
    *fifoWord = command.value;

    if (GX_DATA->dirtyState != 0) {
        __GXSetDirtyState();
    }

    *fifoWord = 0;
    *fifoWord = 0;
    *fifoWord = 0;
    *fifoWord = 0;
    *fifoWord = 0;
    *fifoWord = 0;
    *fifoWord = 0;
    *fifoWord = 0;
    PPCSync();
    ((GXRestoreInterruptsFn)OSRestoreInterrupts)(interruptMask);
    GX_DATA->bpSent = 0;
}

/* Issue a GX draw-sync (token 0) command, flush dirty state, sync, and clear the draw-done flag. */
void GXSetDrawSync(void) {
    s32 interruptState = OSDisableInterrupts();
    volatile unsigned char *fifo8 = (volatile unsigned char *)0xCC008000;
    volatile unsigned int *fifo = (volatile unsigned int *)0xCC008000;

    *fifo8 = 0x61;
    *fifo = 0x45000002;
    if (__GXData[0x5FC / 4] != 0) {
        __GXSetDirtyState();
    }
    *fifo = 0;
    *fifo = 0;
    *fifo = 0;
    *fifo = 0;
    *fifo = 0;
    *fifo = 0;
    *fifo = 0;
    *fifo = 0;
    PPCSync();
    gDrawDoneFlag = 0;
    ((void (*)(s32))OSRestoreInterrupts)(interruptState);
}

void GXSetDrawSyncCallback(void) {
    s32 state1 = OSDisableInterrupts();
    volatile unsigned char *fifo8 = (volatile unsigned char *)0xCC008000;
    volatile unsigned int *fifo = (volatile unsigned int *)0xCC008000;

    /* Issue a draw-sync command/token sequence to the GX FIFO, flush dirty state, then wait for completion. */
    *fifo8 = 0x61;
    *fifo = 0x45000002;
    if (__GXData[0x5FC / 4] != 0) {
        __GXSetDirtyState();
    }
    *fifo = 0;
    *fifo = 0;
    *fifo = 0;
    *fifo = 0;
    *fifo = 0;
    *fifo = 0;
    *fifo = 0;
    *fifo = 0;
    PPCSync();
    gDrawDoneFlag = 0;
    ((void (*)(s32))OSRestoreInterrupts)(state1);
    {
        s32 state2 = OSDisableInterrupts();
        while (gDrawDoneFlag == 0) {
            OSSleepThread(&gFinishThreadQueue);
        }
        ((void (*)(s32))OSRestoreInterrupts)(state2);
    }
}

/* Push the cached gen-mode word (__GXData+0x22C) to the BP through the GX FIFO,
 * then clear the last-write-was-XF halfword at __GXData+2. */
void __GXSetGenMode(void) {
    *(volatile unsigned char *)0xCC008000 = GX_FIFO_CMD_LOAD_BP_REG;
    *(volatile unsigned int *)0xCC008000 = __GXData[0x22C / 4];
    *(unsigned short *)((char *)__GXData + 2) = 0;
}

/* Poke the alpha-compare mode (compare function and 8-bit threshold) into PE register 3.
 * Despite the symbol name this is the SDK's GXPokeAlphaMode, called by GXInit. */
void GXGetCullMode(s32 func, u8 threshold) {
    __peReg[3] = (func << 8) | threshold;
}

/* Pokes the 2-bit line width into PE register 4, with the fixed format bit 2 set. */
void GXGetLineWidth(s32 width) {
    struct {
        unsigned short unused : 14;
        unsigned short lineWidth : 2;
    } reg = {0, 0};
    reg.lineWidth = width;
    __peReg[4] = *(unsigned short *)&reg | 4;
}

void GXGetPointSize(s32 pointSize) {
    /* Store the one-bit point-size flag into the point-size register word. */
    ((GXPointSizeReg *)&__peReg[1])->pointSize = pointSize;
}

void GXInitLightAttnA(s32 fn, s32 aa, s32 ab, s32 ac) {
    int funcType = 0;
    int cntlzwA;
    unsigned int regValue = __peReg[1];
    /* Pack the light's angular-attenuation function and its a/b/c coefficients into PE register 1. */
    if (fn == 1 || fn == 3) {
        funcType = 1;
    }
    regValue = __rlwimi(regValue, funcType, 0, 31, 31);
    cntlzwA = __cntlzw(fn - 3);
    regValue = __rlwimi(regValue, cntlzwA, 6, 20, 20);
    regValue = __rlwimi(regValue, __cntlzw(fn - 2), 28, 30, 30);
    regValue = __rlwimi(regValue, ac, 12, 16, 19);
    regValue = __rlwimi(regValue, aa, 8, 21, 23);
    regValue = __rlwimi(regValue, ab, 5, 24, 26);
    regValue = __rlwimi(regValue, 0x41, 24, 0, 7);
    __peReg[1] = regValue;
}

void GXInitLightAttnK(s32 attenuationK) {
    /* Set the light attenuation-K bit in PE register 1. */
    ((GXAttnKReg *)&__peReg[1])->attenuationK = attenuationK;
}

void GXInitLightSpot(s32 enable, s32 alpha) {
    /* Pack destination alpha (bits 0-7) and its enable flag (bit 8) into PE register 2. */
    union {
        unsigned int reg;
        struct {
            unsigned int pad : 23;
            unsigned int enable : 1;
            unsigned int alpha : 8;
        } fields;
    } data = {0};

    data.fields.alpha = alpha;
    data.fields.enable = enable;
    __peReg[2] = data.reg;
}

/* Set the light distance-attenuation bit in PE register 1. */
void GXInitLightDistAttn(unsigned int distanceAttn) {
    ((GXDistAttnReg *)&__peReg[1])->distanceAttn = distanceAttn;
}

/* Pack x (1 bit), y (3 bits) and z (1 bit) into the low halfword of PE register 0. */
void GXGetLightPos(unsigned int x, unsigned int y, unsigned int z) {
    union {
        unsigned int reg;
        struct {
            unsigned int pad : 27;
            unsigned int zBit : 1;
            unsigned int yBits : 3;
            unsigned int xBit : 1;
        } fields;
    } data = {0};

    data.fields.xBit = x;
    data.fields.yBits = y;
    data.fields.zBit = z;
    *__peReg = (unsigned short)data.reg;
}

void GXInitLightDir(unsigned int col, unsigned int row, unsigned int *out) {
    /* GX read-back helper (the name is a misnomer): read one depth word from the
     * GX read window at pixel (col, row) into *out. */
    union {
        unsigned int addr;
        struct {
            unsigned int prefix : 8;
            unsigned int flag : 2;
            unsigned int rowBits : 10;
            unsigned int colBits : 10;
            unsigned int low : 2;
        } fields;
    } address;

    address.addr = 0xC8000000;
    address.fields.colBits = col;
    address.fields.rowBits = row;
    address.fields.flag = 1;
    *out = *(unsigned int *)address.addr;
}

unsigned int GXGetLightDir(unsigned int value) {
    /* Atomically replace gDrawSyncCallback with value and return the previous value. */
    extern unsigned int gDrawSyncCallback;
    extern void OSRestoreInterrupts(void);
    unsigned int previousValue = gDrawSyncCallback;
    OSDisableInterrupts();
    gDrawSyncCallback = value;
    OSRestoreInterrupts();
    return previousValue;
}

extern unsigned short *__peReg;
extern unsigned int gDrawSyncCallback;
extern int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(void);
extern void OSClearContext(void *);
extern void OSSetCurrentContext(void *);
extern unsigned int gFinishThreadQueue;
extern unsigned char gDrawDoneFlag;

typedef struct { char pad[0x2C8]; } OSContext;

#define SET_REG_FIELD(line, reg, size, shift, val) \
    ((reg) = ((unsigned int)(reg) & ~(((1 << (size)) - 1) << (shift))) | ((unsigned int)(val) << (shift)))

typedef void (*GXPEIntrHandler)(short, void *);
extern GXPEIntrHandler __OSSetInterruptHandler(int type, GXPEIntrHandler handler);
extern void __GXFifoInit(void);
extern unsigned int __OSUnmaskInterrupts(unsigned int userMask);
extern void OSWakeupThread(void *);
extern void OSSleepThread(void *);
extern void OSInitThreadQueue(void *);
extern void (*lbl_8055D978_callback)(unsigned short);
#pragma scheduling on
/* PE draw-sync token interrupt handler: run the registered draw-sync callback with the token from PE register 7 on a temporary OS context, then acknowledge the token interrupt. */
void GXInitSpecularDir(unsigned int intr, void *currentCtx) {
    extern unsigned int gDrawSyncCallback;
    extern unsigned short *__peReg;
    extern void OSClearContext(void *);
    extern void OSSetCurrentContext(void *);
    char local[0x2D0];
    unsigned short token = __peReg[7];
    if (gDrawSyncCallback != 0) {
        OSClearContext(local);
        OSSetCurrentContext(local);
        ((void (*)(unsigned short))gDrawSyncCallback)(token);
        OSClearContext(local);
        OSSetCurrentContext(currentCtx);
    }
    *(volatile unsigned short *)&__peReg[5] |= 4;
}
/* Atomically sets and returns the previous value of the light-object index global. */
unsigned int GXLoadLightObjIndx(unsigned int lightObjIndex) {
    unsigned int previousIndex = gDrawDoneCallback;

    OSDisableInterrupts();
    gDrawDoneCallback = lightObjIndex;
    OSRestoreInterrupts();
    return previousIndex;
}

/* PE token interrupt handler: acknowledge PE reg bit, set pending flag, run the
 * registered callback on a temporary OSContext if present, then wake waiters. */
void GXSetChanAmbColor(short intr, void *ctx) {
    char local[0x2D0];

    __peReg[5] |= 8;
    gDrawDoneFlag = 1;
    if (gDrawDoneCallback != 0) {
        OSClearContext(local);
        OSSetCurrentContext(local);
        ((void (*)(void))gDrawDoneCallback)();
        OSClearContext(local);
        OSSetCurrentContext(ctx);
    }
    OSWakeupThread(&gFinishThreadQueue);
}

void __GXPEInit(void) {
    /* Install PE token/done interrupt handlers, initialize their wait queue,
       and enable the PE-related OS interrupts and PE control bits. */
    __OSSetInterruptHandler(0x12, (GXPEIntrHandler)GXInitSpecularDir);
    __OSSetInterruptHandler(0x13, (GXPEIntrHandler)GXSetChanAmbColor);
    OSInitThreadQueue(&gFinishThreadQueue);
    __OSUnmaskInterrupts(0x2000);
    __OSUnmaskInterrupts(0x1000);

    __peReg[5] |= 0xF;
}

/* Flush the GX state marked dirty in __GXData: resend changed texture/BP/VCD/VAT
 * registers, then each dirty XF register group (ambient+material, light channels,
 * tex gens, matrix indices, projection, viewport) to the write-gather FIFO. */
void __GXSetDirtyState(void) {
    unsigned int *gxdt = __GXData;
    unsigned int dirtyFlags = gxdt[0x5FC / 4];
    unsigned int ambMatFlags;
    unsigned int xfReg;
    unsigned int chanBits;
    u8 *colorCtrl;
    unsigned int dualTexReg;
    u8 *texRegs;
    unsigned int texBits;

    if (dirtyFlags & GXD_SU_TEX) {
        __GXSetSUTexRegs();
    }
    if (dirtyFlags & GXD_BP_MASK) {
        __GXUpdateBPMask();
    }
    if (dirtyFlags & GXD_GEN_MODE) {
        WGPIPE.c = 0x61;
        WGPIPE.i = __GXData[0x254 / 4];
        *(unsigned short *)((char *)__GXData + 2) = 0;
    }
    if (dirtyFlags & GXD_VCD) {
        __GXSetVCD();
    }
    if (dirtyFlags & GXD_VAT) {
        __GXSetVAT();
    }
    if (dirtyFlags & (GXD_VCD | GXD_VAT)) {
        __GXCalculateVLim();
    }
    dirtyFlags &= ~0xFF;
    if (dirtyFlags) {
        ambMatFlags = dirtyFlags & GXD_AMB_MAT_MASK;
        if (ambMatFlags) {
            if (ambMatFlags & GXD_AMB_COLOR0) {
                WGPIPE.c = 0x10;
                WGPIPE.i = 0x100A;
                WGPIPE.i = gxdt[0xA8 / 4];
            }
            if (ambMatFlags & GXD_AMB_COLOR1) {
                WGPIPE.c = 0x10;
                WGPIPE.i = 0x100B;
                WGPIPE.i = gxdt[0xAC / 4];
            }
            if (ambMatFlags & GXD_MAT_COLOR0) {
                WGPIPE.c = 0x10;
                WGPIPE.i = 0x100C;
                WGPIPE.i = gxdt[0xB0 / 4];
            }
            if (ambMatFlags & GXD_MAT_COLOR1) {
                WGPIPE.c = 0x10;
                WGPIPE.i = 0x100D;
                WGPIPE.i = gxdt[0xB4 / 4];
            }
        }
        chanBits = dirtyFlags & GXD_LIGHT_CHAN_MASK;
        if (chanBits) {
            xfReg = 0x100E;
            if (chanBits & GXD_NUM_COLORS) {
                unsigned int numColors = (gxdt[0x254 / 4] >> 4) & 7;
                WGPIPE.c = 0x10;
                WGPIPE.i = 0x1009;
                WGPIPE.i = numColors;
            }
            colorCtrl = (u8*)gxdt;
            chanBits >>= 12;
            chanBits &= 0xF;
            while (chanBits) {
                if (chanBits & 1) {
                    WGPIPE.c = 0x10;
                    WGPIPE.i = xfReg;
                    WGPIPE.i = *(u32*)(colorCtrl + 0xB8);
                }
                chanBits >>= 1;
                colorCtrl += 4;
                xfReg += 1;
            }
        }
        texBits = dirtyFlags & GXD_TEX_GEN_MASK;
        if (texBits) {
            xfReg = 0x1040;
            if (texBits & GXD_NUM_TEX) {
                unsigned int numTex = gxdt[0x254 / 4] & 0xF;
                WGPIPE.c = 0x10;
                WGPIPE.i = 0x103F;
                WGPIPE.i = numTex;
            }
            texRegs = (u8*)gxdt;
            texBits >>= 16;
            texBits &= 0xFF;
            while (texBits != 0) {
                dualTexReg = xfReg + 0x10;
                if (texBits & 1) {
                    WGPIPE.c = 0x10;
                    WGPIPE.i = xfReg;
                    WGPIPE.i = *(u32*)(texRegs + 0xC8);
                    WGPIPE.c = 0x10;
                    WGPIPE.i = dualTexReg;
                    WGPIPE.i = *(u32*)(texRegs + 0xE8);
                }
                texBits >>= 1;
                xfReg++;
                texRegs += 4;
            }
        }
        if (dirtyFlags & GXD_MTX_IDX) {
            __GXSetMatrixIndex(0);
            __GXSetMatrixIndex(5);
        }
        if (dirtyFlags & GXD_VIEWPORT) {
            __GXSetViewport();
        }
        if (dirtyFlags & GXD_PROJECTION) {
            __GXSetProjection();
        }
        *(unsigned short *)((char *)gxdt + 2) = 1;
    }
    gxdt[0x5FC / 4] = 0;
}

static void __GXSendFlushPrim_inl(void) {
    u32 i;
    u32 sz = gxdraw->numChans * gxdraw->vLim;

    WGPIPE.uc = GX_TRIANGLESTRIP;
    WGPIPE.us = gxdraw->numChans;

    for (i = 0; i < sz; i += 4) {
        WGPIPE.i = 0;
    }

    gxdraw->lastWriteWasXF = TRUE;
}

/* Begin drawing nverts vertices as primitive prim in vertex format vtxfmt: flush any GX state marked dirty, send the flush primitive if no primitive word is set yet, then push the packed prim|vtxfmt command word and vertex count to the write-gather FIFO. */ void GXBegin(s32 prim, unsigned char vtxfmt, unsigned short nverts) {
    if (gxdata->dirtyState != 0) {
        __GXSetDirtyState();
    }

    if (*(u32 *)__GXData == 0) {
        __GXSendFlushPrim_inl();
    }

    WGPIPE.c = vtxfmt | prim;
    WGPIPE.s = nverts;
}

#pragma dont_inline on
void __GXSendFlushPrim(void) {
    u32 i;
    u32 sz = gxdraw->numChans * gxdraw->vLim;

    WGPIPE.uc = GX_TRIANGLESTRIP;
    WGPIPE.us = gxdraw->numChans;

    for (i = 0; i < sz; i += 4) {
        WGPIPE.i = 0;
    }

    gxdraw->lastWriteWasXF = TRUE;
}
#pragma dont_inline reset
/* Set the line rasterization width and format: pack the width (bits 24-31)
 * and format (bits 13-15) into the line-width BP register shadowed at
 * __GXData+0x7C, push it to the BP through the write-gather FIFO, and mark the
 * last FIFO write as a BP one. */
void GXSetLineWidth(s32 width, s32 format) {
    union {
        unsigned int value;
        struct {
            unsigned int unused0 : 13;
            unsigned int format : 3;
            unsigned int unused1 : 8;
            unsigned int width : 8;
        } bits;
    } reg;
    unsigned int *data = __GXData;

    reg.value = data[0x7C / 4];
    reg.bits.width = width;
    reg.bits.format = format;
    data[0x7C / 4] = reg.value;
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.i = data[0x7C / 4];
    ((GXDrawData *)data)->lastWriteWasXF = FALSE;
}

/* Set the point rasterization size and format: pack the size (bits 16-23) and
 * format (bits 10-12) into the point-size BP register shadowed at __GXData+0x7C,
 * push it to the BP through the write-gather FIFO, and mark the last FIFO write
 * as a BP one. */
void GXSetPointSize(s32 size, s32 format) {
    union {
        unsigned int value;
        struct {
            unsigned int unused0 : 10;
            unsigned int format : 3;
            unsigned int unused1 : 3;
            unsigned int size : 8;
            unsigned int unused2 : 8;
        } bits;
    } reg;
    unsigned int *data = __GXData;

    reg.value = data[0x7C / 4];
    reg.bits.size = size;
    reg.bits.format = format;
    data[0x7C / 4] = reg.value;
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.i = data[0x7C / 4];
    ((GXDrawData *)data)->lastWriteWasXF = FALSE;
}

void GXEnableTexOffsets(s32 coordId, s32 lineOfs, s32 pointOfs) {
    /* Enable line/point offsets for a texture coordinate: set the two flag bits in
       its shadowed register, push that word to the BP through the write-gather
       FIFO (load-BP-register command 0x61), then clear dirty state. */
    union {
        unsigned int value;
        struct {
            unsigned int unused0 : 12;
            unsigned int point_bit : 1;
            unsigned int line_bit : 1;
            unsigned int unused1 : 18;
        } bits;
    } reg;
    unsigned int *data = __GXData;
    reg.value = data[coordId + 0x108 / 4];
    reg.bits.line_bit = lineOfs;
    reg.bits.point_bit = pointOfs;
    data[coordId + 0x108 / 4] = reg.value;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = data[coordId + 0x108 / 4];
    *(volatile unsigned short *)((char *)data + 2) = 0;
}

/* Set the hardware cull mode: swap the low two bits of mode into the cull field
 * of the gen-mode word at 0x254 and mark gen-mode dirty (bit 2 at 0x5FC). */
void GXSetCullMode(unsigned int mode) {
    unsigned int bits;
    union {
        unsigned int reg;
        struct {
            unsigned int pad : 16;
            unsigned int cull : 2;
            unsigned int rest : 14;
        } fields;
    } data;

    bits = ((mode << 1) & 2);
    bits |= (mode >> 1) & 1;
    data.reg = __GXData[0x254 / 4];
    data.fields.cull = bits;
    __GXData[0x254 / 4] = data.reg;
    __GXData[0x5FC / 4] |= 4;
}

/* Set the coplanar clipping mode: update bit 12 of the shadowed CP control register,
   then write the mask/value pair for the coplanar register (0x61) to the graphics FIFO. */
void GXSetCoPlanar(s32 enable) {
    union {
        unsigned int value;
        struct {
            unsigned int pad0 : 12;
            unsigned int coplanar : 1;
            unsigned int pad1 : 19;
        } bits;
    } reg;
    reg.value = __GXData[0x254 / 4];
    reg.bits.coplanar = enable;
    __GXData[0x254 / 4] = reg.value;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = 0xFE080000;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = __GXData[0x254 / 4];
}

/* GXDrawCylinder(from, to, insetX, insetY)
 *
 * Copies the 0x3C-byte VI/render-mode record `from` over `to` (unless they are
 * the same record) and re-fits its screen rectangle for a border of insetX
 * pixels and insetY lines left around the picture.  This is the record the
 * game keeps in gCurrentRenderMode - the five modes at lbl_803038D8..lbl_803039C8
 * and the working copy lbl_804C9724 that gxInitRenderMode builds - and the fields
 * are the ones the GX setup calls read: +0x04/+0x06/+0x08 are the frame-buffer
 * width, efb height and xfb height GXSetScissor, GXSetDispCopySrc and
 * GXGetYScaleFactor take, and +0x0A/+0x0C is a rectangle origin with its size
 * at +0x0E/+0x10.  Each size loses twice the inset (dx and dy below) while the
 * origin moves in by (insetX, insetY), so the rectangle shrinks on all four
 * sides; +0x06 is scaled by efbHeight/xfbHeight, +0x08 only loses half the
 * vertical inset when the mode (low two bits of word 0) is 0 and the flag at
 * +0x14 is clear, and +0x10 loses twice dy when the mode is 1.  The name is
 * the game's own symbol; nothing here draws a cylinder.
 */
void GXDrawCylinder(void *srcMode, void *dstMode, int insetX, int insetY) {
    unsigned int dx = (insetX << 1) & 0xFFFE; /* what every width loses */
    unsigned int dy = (insetY << 1) & 0xFFFE; /* what every height loses */
    unsigned int word0, word1, mode;
    unsigned short value;
    if (srcMode != dstMode) {
        word1 = *(unsigned int *)((char *)srcMode + 0x00); word0 = *(unsigned int *)((char *)srcMode + 0x04);
        *(unsigned int *)((char *)dstMode + 0x00) = word1; *(unsigned int *)((char *)dstMode + 0x04) = word0;
        word0 = *(unsigned int *)((char *)srcMode + 0x08); word1 = *(unsigned int *)((char *)srcMode + 0x0C);
        *(unsigned int *)((char *)dstMode + 0x08) = word0; *(unsigned int *)((char *)dstMode + 0x0C) = word1;
        word0 = *(unsigned int *)((char *)srcMode + 0x10); word1 = *(unsigned int *)((char *)srcMode + 0x14);
        *(unsigned int *)((char *)dstMode + 0x10) = word0; *(unsigned int *)((char *)dstMode + 0x14) = word1;
        word0 = *(unsigned int *)((char *)srcMode + 0x18); word1 = *(unsigned int *)((char *)srcMode + 0x1C);
        *(unsigned int *)((char *)dstMode + 0x18) = word0; *(unsigned int *)((char *)dstMode + 0x1C) = word1;
        word0 = *(unsigned int *)((char *)srcMode + 0x20); word1 = *(unsigned int *)((char *)srcMode + 0x24);
        *(unsigned int *)((char *)dstMode + 0x20) = word0; *(unsigned int *)((char *)dstMode + 0x24) = word1;
        word0 = *(volatile unsigned int *)((char *)srcMode + 0x28);
        word1 = *(volatile unsigned int *)((char *)srcMode + 0x2C);
        *(unsigned int *)((char *)dstMode + 0x28) = word0; *(unsigned int *)((char *)dstMode + 0x2C) = word1;
        word0 = *(volatile unsigned int *)((char *)srcMode + 0x30);
        word1 = *(volatile unsigned int *)((char *)srcMode + 0x34);
        *(unsigned int *)((char *)dstMode + 0x30) = word0; *(unsigned int *)((char *)dstMode + 0x34) = word1;
        word0 = *(unsigned int *)((char *)srcMode + 0x38);
        *(unsigned int *)((char *)dstMode + 0x38) = word0;
    }
    value = *(volatile unsigned short *)((char *)srcMode + 4);
    mode = *(volatile unsigned int *)srcMode & 3;
    *(unsigned short *)((char *)dstMode + 4) = value - dx;
    value = *(volatile unsigned short *)((char *)srcMode + 6);
    *(unsigned short *)((char *)dstMode + 6) = value - ((dy * value) / *(volatile unsigned short *)((char *)srcMode + 8));
    if (*(int *)((char *)srcMode + 0x14) == 0 && mode == 0)
        *(unsigned short *)((char *)dstMode + 8) = *(volatile unsigned short *)((char *)srcMode + 8) - ((dy >> 1) & 0x7FFF);
    else
        *(unsigned short *)((char *)dstMode + 8) = *(volatile unsigned short *)((char *)srcMode + 8) - dy;
    *(unsigned short *)((char *)dstMode + 0xE) = *(unsigned short *)((char *)srcMode + 0xE) - dx;
    if (mode == 1)
        *(unsigned short *)((char *)dstMode + 0x10) = *(unsigned short *)((char *)srcMode + 0x10) - ((dy << 1) & 0x1FFFE);
    else
        *(unsigned short *)((char *)dstMode + 0x10) = *(unsigned short *)((char *)srcMode + 0x10) - dy;
    *(unsigned short *)((char *)dstMode + 0xA) = *(unsigned short *)((char *)srcMode + 0xA) + insetX;
    *(unsigned short *)((char *)dstMode + 0xC) = *(unsigned short *)((char *)srcMode + 0xC) + insetY;
}

#pragma scheduling on
void __GetImageTileCount(unsigned int, int, int, int *, int *, int *);

/* Display-copy Y scale (BP register 0x4D) is a 9-bit 8.8 fixed-point value:
 * GX_YSCALE_ONE is 1:1, only GX_YSCALE_MASK+1 values exist, and a copy never
 * produces more than GX_XFB_MAX_LINES XFB lines. */
#define GX_YSCALE_ONE   256.0f
#define GX_YSCALE_MASK  0x1FF
#define GX_XFB_MAX_LINES 0x400


extern f32 lbl_80560B40;

#pragma opt_common_subs off
#pragma opt_propagation reset

typedef struct {
    unsigned char pad_000[0x220];
    unsigned int cmode0;                   /* 0x220 colour and alpha compare modes */
    unsigned char pad_224[4];
    unsigned int zmode;                    /* 0x228 depth test and write modes */
    unsigned int peCtrl;                   /* 0x22C pixel type and z-update control */
    unsigned int dispSrc;                  /* 0x230 copy source */
    unsigned int dispSize;                 /* 0x234 copy size */
    unsigned int dispStride;               /* 0x238 copy stride */
    unsigned int dispCtrl;                 /* 0x23C display copy control */
} GXDispCopyData;
#define GXDispRegs (*(GXDispCopyData *)__GXData)

#pragma optimization_level 3
#pragma optimization_level reset
/* The GX data block (__GXData) holds every BP register GX has set so that it can
 * re-send them; this build of GX keeps them 0x50 above the release SDK's
 * layout, and only the fields the texture copy needs are named here. */
typedef struct {
    unsigned char pad_000[0x002];
    unsigned short bpSent;                 /* 0x002 BP state the CP is not told about */
    unsigned char pad_004[0x220 - 0x004];
    unsigned int cmode0;                   /* 0x220 colour and alpha compare modes */
    unsigned char pad_224[4];
    unsigned int zmode;                    /* 0x228 depth test and write modes */
    unsigned int peCtrl;                   /* 0x22C pixel type and z-update control */
    unsigned char pad_230[0x240 - 0x230];
    unsigned int cpTexSrc;                 /* 0x240 copy source: format and address */
    unsigned int cpTexSize;                /* 0x244 copy width and height */
    unsigned int cpTexStride;              /* 0x248 copy stride */
    unsigned int cpTex;                    /* 0x24C copy control: clear bit and destination */
    unsigned char cpTexZ;                  /* 0x250 the copy covers the depth buffer too */
} GXTexCopyData;
#define GXRegs (*(GXTexCopyData *)__GXData)

/* Large magnitude (~1.7e26) used to push the light's position far along its
 * direction so the light behaves as if placed at infinity. */
#define GX_LIGHT_FAR_POS_SCALE lbl_80560B5C

// The argument types of GXSetChanCtrl, from include/revolution/GX/GXTypes.h.
typedef enum _GXChannelID {
    GX_COLOR0,   // 0 color channel 0
    GX_COLOR1,   // 1 color channel 1
    GX_ALPHA0,   // 2 alpha channel 0
    GX_ALPHA1,   // 3 alpha channel 1
    GX_COLOR0A0, // 4 color 0 and its alpha: ALPHA0CNTRL follows it
    GX_COLOR1A1, // 5 color 1 and its alpha: ALPHA1CNTRL follows it

    GX_COLOR_NULL = 255
} GXChannelID;

// GXBool of include/revolution/GX/GXTypes.h.
typedef unsigned char GXBool;

// Where a channel's color comes from: the XF register or the vertex.
typedef enum _GXColorSrc { GX_SRC_REG, GX_SRC_VTX } GXColorSrc;

typedef enum _GXLightID {
    GX_LIGHT0 = (1 << 0),
    GX_LIGHT1 = (1 << 1),
    GX_LIGHT2 = (1 << 2),
    GX_LIGHT3 = (1 << 3), // the four low ones go to LMASKLO,
    GX_LIGHT4 = (1 << 4), // the four high ones to LMASKHI
    GX_LIGHT5 = (1 << 5),
    GX_LIGHT6 = (1 << 6),
    GX_LIGHT7 = (1 << 7),

    GX_MAX_LIGHT = (1 << 8),
    GX_LIGHT_NULL = 0
} GXLightID;

typedef enum _GXDiffuseFn { GX_DF_NONE, GX_DF_SIGN, GX_DF_CLAMP } GXDiffuseFn;

// Counted the other way round from the names: specular is 0, "no attenuation"
// is the last of the three.
typedef enum _GXAttnFn { GX_AF_SPEC, GX_AF_SPOT, GX_AF_NONE } GXAttnFn;

// __GXData's channel part; GXVtxDescData above names 0x5FC the same way.
#define XF_COLOR0CNTRL 0xB8 // COLOR0CNTRL..COLOR3CNTRL, one word per channel
#define XF_ALPHA0CNTRL 0xC0 // ALPHA0CNTRL
#define XF_ALPHA1CNTRL 0xC4 // ALPHA1CNTRL
#define XF_DIRTY_STATE 0x5FC

// The dirty bits of GXDirtyFlag (GXTypes.h) for the four channel words.
#define DIRTY_CHAN_COLOR0 0x1000 // 1 << 12
#define DIRTY_CHAN_COLOR1 0x2000 // 1 << 13
#define DIRTY_CHAN_ALPHA0 0x4000 // 1 << 14
#define DIRTY_CHAN_ALPHA1 0x8000 // 1 << 15

// One XF COLORnCNTRL / ALPHAnCNTRL word. The bit numbers are the hardware's,
// counted from the MSB; see COLOR0CNTRL in
// include/revolution/GX/GXHardwareXF.h.
typedef union _GXChanCtrl {
    u32 value;
    struct {
        u32 pad0 : 17;       // 00-16
        u32 lightMaskHi : 4; // 17-20 GX_LIGHT4..GX_LIGHT7
        u32 attnSelect : 1;  // 21    0: specular, 1: spot attenuation
        u32 attnEnable : 1;  // 22    attenuation used at all
        u32 diffuse : 2;     // 23-24 GXDiffuseFn
        u32 ambSrc : 1;      // 25    ambient: GXColorSrc
        u32 lightMaskLo : 4; // 26-29 GX_LIGHT0..GX_LIGHT3
        u32 light : 1;       // 30    the channel is lit
        u32 matSrc : 1;      // 31    material: GXColorSrc
    } f;
} GXChanCtrl;

extern void *jumptable_80303BF0[];

extern void GXInitTexObj(void *, void *, unsigned short, unsigned short, int, int, int, int);

// __GXData's texture-loading tail: the two region callbacks GXLoadTexObj and
// GXLoadTexObjPreLoaded call.  include/revolution/GX/GXTypes.h names the types
// they trade in (GXTexRegion *, GXTlutRegion *); the library grew __GXData past
// the layout in include/revolution/GX/__gx.h, so they sit at 0x518 and 0x51C here.
typedef struct {
    u8 unused_000[0x518];
    void *(*texRegionCallback)(void *obj, unsigned int map); // 0x518 GXTexRegion *(*)(GXTexObj *, GXTexMapID)
    void *(*tlutRegionCallback)(unsigned int tlutName);      // 0x51C GXTlutRegion *(*)(u32)
} GXTexRegionData;

// Volatile: GXLoadTexObj reads the block pointer before it saves its arguments.
#define gxtexdata (*(GXTexRegionData * volatile *)&__GXData)

extern unsigned char lbl_80558E48, lbl_80558E50, lbl_80558E58;
extern unsigned char lbl_80558E60, lbl_80558E68, lbl_80558E70, lbl_80558E78;
/* The seven BP register addresses (low byte of the word) that get stamped into the
   words below, one table per word and one byte per texmap channel: channels 0..3
   sit at 0x80..0x9B, channels 4..7 in the mirrored block at 0xA0..0xBB. */
#define gTex0RegTab lbl_80558E48
#define gTex1RegTab lbl_80558E50
#define gTex2RegTab lbl_80558E58
#define gTlutARegTab lbl_80558E60
#define gTlutBRegTab lbl_80558E68
#define gTex3RegTab lbl_80558E70
#define gTlutIdRegTab lbl_80558E78
#define GX_BP_TEX_CHANGE 0x61   /* RFIFOP opcode: writes one BP register per word */
#define GX_TEX_IMAGE_WORD 0x564 /* __GXData: per-channel TEX2 (image address) word */
#define GX_TEX_MODE_WORD 0x584  /* __GXData: per-channel TEX0 word */
#define GX_WRITE_FIFO_LOCK 2    /* __GXData: held while a BP write is being built */

#undef GX_WRITE_FIFO_LOCK
#undef GX_TEX_MODE_WORD
#undef GX_TEX_IMAGE_WORD
#undef GX_BP_TEX_CHANGE
#undef gTlutIdRegTab
#undef gTex3RegTab
#undef gTlutBRegTab
#undef gTlutARegTab
#undef gTex2RegTab
#undef gTex1RegTab
#undef gTex0RegTab

#pragma optimization_level 4
#pragma optimization_level reset

extern void GXSetTevIndirect(s32, s32, s32, s32, s32, s32, s32, s32, u8, s32);

/* Use volatile byte and word FIFO stores, then clear the GXData halfword. */
#pragma dont_inline on
#pragma dont_inline reset

extern unsigned int lbl_80303C30[];

// GXData caches the BP's per-stage TEV combiner registers, one word per stage:
// the colour combiner (BP register 0xC0 + stage) at 0x180 and the alpha
// combiner (0xC1 + stage) at 0x1C0.  The colour word holds the four 4-bit
// input selectors k0..k3 in its low 16 bits, the alpha word the four 3-bit
// selectors k0..k3 below the operation fields.
#define GX_TEV_COLOR_COMBINER 0x180

extern unsigned int lbl_80303C80[];


typedef u32 GXFogType;

extern u32 lbl_80303CA8[];

#pragma dont_inline on
#pragma use_lmw_stmw off
#pragma use_lmw_stmw reset
#pragma dont_inline reset
extern void GXSetCPUFifo(void *);
extern char lbl_8037C108[];

#pragma optimize_for_size off
#pragma optimize_for_size reset

extern float lbl_80560BC8;
extern float lbl_80560BCC;
extern float lbl_80560BD0;
#pragma push
#pragma paired on
#pragma paired_single on
#pragma pop

#pragma push
#pragma processor gekko
#pragma paired on
#pragma paired_single on
#pragma pop

#pragma push
#pragma processor 750
#pragma paired on
#pragma paired_single on

#pragma push
#pragma paired_single on
#pragma paired on
#pragma pop

#define GX_JITTER_HALF_PIXEL lbl_80560BCC // 0.5f: vertical offset for even interlaced fields
#define GX_FIELD_EVEN 0
#define GX_DIRTY_VIEWPORT (1 << 28)

/* CP (GX command processor) registers: the four GP metric counters that
 * GXClearGPMetric() clears above. Each counter is 32 bits held in a low and a
 * high 16-bit register. */
#define CP_GP_COUNT0_LO (0x40 / 2)
#define CP_GP_COUNT0_HI (0x42 / 2)
#define CP_GP_COUNT1_LO (0x44 / 2)
#define CP_GP_COUNT1_HI (0x46 / 2)
#define CP_GP_COUNT2_LO (0x48 / 2)
#define CP_GP_COUNT2_HI (0x4A / 2)
#define CP_GP_COUNT3_LO (0x4C / 2)
#define CP_GP_COUNT3_HI (0x4E / 2)

typedef struct { unsigned int unk[9]; unsigned char unk24[3]; } GXSetCPUFifoObj;
