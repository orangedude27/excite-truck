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
extern unsigned int __GXBreakPtAddress;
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

void *GXInit(void *arg0, unsigned int arg1);
void GXSetVtxDescv(unsigned int *list);
void __GXCalculateVLim(void);
void GXSetDrawSync(void);
void GXBegin(s32 prim, unsigned char vtxfmt, unsigned short nverts);
void __GXSendFlushPrim(void);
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
extern unsigned int __GXBreakPtAddress;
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

extern unsigned int *__memReg;
extern char __GXIsGPFifoReady(void);
extern signed long long OSGetTime(void);
#pragma dont_inline on
#pragma use_lmw_stmw off
#pragma dont_inline reset
#pragma use_lmw_stmw off
extern char __GXIsGPFifoReady(void) __attribute__((noinline));
#pragma dont_inline reset
#pragma use_lmw_stmw off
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

#pragma dont_inline on
#pragma dont_inline reset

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
#pragma push
#pragma opt_common_subs on
#pragma use_lmw_stmw off
void GXSetFog(int type, GXColor color, f32 start, f32 end, f32 near, f32 far) {
    f32 a, c;
    u32 a_bits, c_bits;

    u32 fogColorReg = 0;
    u32 fogParamReg0 = 0;
    u32 fogParamReg1 = 0;
    register u32 fogParamReg2 = 0;
    u32 fogParamReg3 = 0;

    u32 fsel = GX_FOG_GET_FSEL(type);
    int ortho = GX_FOG_GET_PROJ(type);

    if (ortho) {
        if (far == near || end == start) {
            a = 0.0f;
            c = 0.0f;
        } else {
            a = (1.0f / (end - start)) * (far - near);
            c = (1.0f / (end - start)) * (start - near);
        }
    } else {
        f32 f28, f25, f24;
        u32 expB, magB, shiftB;

        if (far == near || end == start) {
            f28 = 0.0f;
            f25 = 0.5f;
            f24 = 0.0f;
        } else {
            f28 = (far * near) / ((far - near) * (end - start));
            f25 = far / (far - near);
            f24 = start / (end - start);
        }

        expB = 0;
        while (f25 > 1.0l) {
            f25 /= 2.0f;
            ++expB;
        }
        while (f25 > 0.0f && f25 < 0.5l) {
            f25 *= 2.0f;
            expB--;
        }

        a = f28 / (1 << (u32)expB + 1);
        magB = 8388638.0f * f25;
        shiftB = expB + 1;
        c = f24;

        GX_BP_SET_FOGPARAM1_B_MAG(fogParamReg1, magB);
        GX_BP_SET_OPCODE(fogParamReg1, GX_BP_REG_FOGPARAM1);
        GX_BP_SET_FOGPARAM2_B_SHIFT(fogParamReg2, shiftB);
        GX_BP_SET_OPCODE(fogParamReg2, GX_BP_REG_FOGPARAM2);
    }

    a_bits = *(u32*)&a;
    c_bits = *(u32*)&c;

    GX_BP_SET_FOGCOLOR_RGB(fogColorReg, *(u32*)&color >> 8);
    GX_BP_SET_OPCODE(fogColorReg, GX_BP_REG_FOGCOLOR);

    GX_BP_SET_FOGPARAM3_C_MANT(fogParamReg3, c_bits >> 12 & 0x7FF);
    GX_BP_SET_FOGPARAM3_C_EXP(fogParamReg3, c_bits >> 23 & 0xFF);
    GX_BP_SET_FOGPARAM3_C_SIGN(fogParamReg3, c_bits >> 31);
    GX_BP_SET_FOGPARAM3_PROJ(fogParamReg3, ortho);
    GX_BP_SET_FOGPARAM3_FSEL(fogParamReg3, fsel);
    GX_BP_SET_OPCODE(fogParamReg3, GX_BP_REG_FOGPARAM3);

    GX_BP_SET_FOGPARAM0_A_MANT(fogParamReg0, a_bits >> 12 & 0x7FF);
    GX_BP_SET_FOGPARAM0_A_EXP(fogParamReg0, a_bits >> 23 & 0xFF);
    GX_BP_SET_FOGPARAM0_A_SIGN(fogParamReg0, a_bits >> 31);
    GX_BP_SET_OPCODE(fogParamReg0, GX_BP_REG_FOGPARAM0);

    GX_BP_LOAD_REG(fogParamReg0);
    GX_BP_LOAD_REG(fogParamReg1);
    GX_BP_LOAD_REG(fogParamReg2);
    GX_BP_LOAD_REG(fogParamReg3);
    GX_BP_LOAD_REG(fogColorReg);

    *(u16 *)((u8 *)__GXData + 2) = 0;
}
#pragma pop
void GXSetFogRangeAdj(int adjEnable, u16 center, const u16 *rangeAdjTable) {
    u32 fogRangeReg;
    u32 fogRangeKReg;
    s32 i;

    /* Set fog range adjustment table (BP 0xE9-0xED) and center/enable (BP 0xE8). */
    if (adjEnable) {
        for (i = 0; i < 10; i += 2) {
            fogRangeKReg = 0;
            fogRangeKReg = __rlwimi(fogRangeKReg, rangeAdjTable[i], 0, 20, 31);
            fogRangeKReg = __rlwimi(fogRangeKReg, rangeAdjTable[i + 1], 12, 8, 19);
            fogRangeKReg = __rlwimi(fogRangeKReg, 0xE9 + (i / 2), 24, 0, 7);
            *(volatile u8 *)0xCC008000 = 0x61;
            *(volatile u32 *)0xCC008000 = fogRangeKReg;
        }
    }
    fogRangeReg = 0;
    fogRangeReg = __rlwimi(fogRangeReg, center + 342, 0, 22, 31);
    fogRangeReg = __rlwimi(fogRangeReg, adjEnable, 10, 21, 21);
    fogRangeReg = __rlwimi(fogRangeReg, 0xE8, 24, 0, 7);
    *(volatile u8 *)0xCC008000 = 0x61;
    *(volatile u32 *)0xCC008000 = fogRangeReg;
    *(volatile u16 *)((u8 *)__GXData + 2) = 0;
}

void GXSetBlendMode(s32 mode, s32 srcFactor, s32 dstFactor, s32 logicOp) {
    unsigned int *gxData = __GXData;
    unsigned int blendModeReg = gxData[0x220 / 4];
    int subtractBlend;

    /* Configure GX blend/logic operation mode and write the blend mode register. */
    blendModeReg = __rlwimi(blendModeReg, __cntlzw(mode - 3), 6, 20, 20);
    subtractBlend = __cntlzw(mode - 2);
    *(volatile unsigned char *)0xCC008000 = 0x61;
    blendModeReg = __rlwimi(blendModeReg, mode, 0, 31, 31);
    blendModeReg = __rlwimi(blendModeReg, subtractBlend, 28, 30, 30);
    blendModeReg = __rlwimi(blendModeReg, logicOp, 12, 16, 19);
    blendModeReg = __rlwimi(blendModeReg, srcFactor, 8, 21, 23);
    blendModeReg = __rlwimi(blendModeReg, dstFactor, 5, 24, 26);
    *(volatile unsigned int *)0xCC008000 = blendModeReg;
    gxData[0x220 / 4] = blendModeReg;
    *(volatile unsigned short *)((unsigned char *)gxData + 2) = 0;
}

/* Set the color-update BP register: pack the enable bit into the word shadowed
 * at __GXData+0x220, send it (with command 0x61) to the write-gather FIFO, and
 * clear the pending-write flag at __GXData+2. */
void GXSetColorUpdate(s32 enable) {
    union {
        unsigned int value;
        struct {
            unsigned int unused0 : 28;
            unsigned int colorUpdate : 1;
            unsigned int unused1 : 3;
        } bits;
    } reg;
    unsigned int *data = __GXData;
    reg.value = data[0x220 / 4];
    reg.bits.colorUpdate = enable;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = reg.value;
    data[0x220 / 4] = reg.value;
    *(unsigned short *)((char *)data + 2) = 0;
}

/* Sets GX's alpha-update enable bit in control register 0x61, writing the new
 * value to the FIFO and caching it in the shadowed __GXData register state. */
void GXSetAlphaUpdate(s32 enable) {
    union {
        unsigned int value;
        struct {
            unsigned int unused0 : 27;
            unsigned int alphaUpdate : 1;
            unsigned int unused1 : 4;
        } bits;
    } reg;
    unsigned int *data = __GXData;
    reg.value = data[0x220 / 4];
    reg.bits.alphaUpdate = enable;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = reg.value;
    data[0x220 / 4] = reg.value;
    *(unsigned short *)((char *)data + 2) = 0;
}

/* Set the depth-test mode: pack the test enable, compare function and
 * write-enable into the Z-mode BP register shadowed at __GXData+0x228, push it
 * to the BP through the write-gather FIFO, and mark the last FIFO write as a
 * BP one. */
void GXSetZMode(s32 enable, s32 func, s32 update) {
    union {
        unsigned int value;
        struct {
            unsigned int unused : 27;
            unsigned int update : 1;
            unsigned int func : 3;
            unsigned int enable : 1;
        } bits;
    } reg;
    unsigned int *data = __GXData;

    reg.value = data[0x228 / 4];
    reg.bits.enable = enable;
    reg.bits.func = func;
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    reg.bits.update = update;
    WGPIPE.i = reg.value;
    data[0x228 / 4] = reg.value;
    ((GXDrawData *)data)->lastWriteWasXF = FALSE;
}

/* Selects whether the depth comparison happens before (nonzero) or after texturing: updates the
 * zCompLoc bit of the shadowed BP register in __GXData, then sends it to the BP through the FIFO. */
void GXSetZCompLoc(s32 beforeTex) {
    union {
        unsigned int value;
        struct {
            unsigned int unused0 : 25;
            unsigned int zCompLoc : 1;
            unsigned int unused1 : 6;
        } bits;
    } reg;
    unsigned int *data = __GXData;
    reg.value = data[0x22C / 4];
    reg.bits.zCompLoc = beforeTex;
    data[0x22C / 4] = reg.value;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = data[0x22C / 4];
    *(unsigned short *)((char *)data + 2) = 0;
}

extern u32 lbl_80303CA8[];
void GXSetPixelFmt(s32 pixelFmt, s32 zFmt) {
    /* Set the pixel format and Z format in GX state (PE control registers),
       update dirty state when changed, and configure destination alpha for
       formats whose mapped pixel-format table entry is 4. */
    unsigned int oldZControl;
    unsigned int zControlReg;
    unsigned int offset;
    unsigned int *gxRegs;
    unsigned int *pixelFormatTable;
    gxRegs = __GXData;
    pixelFormatTable = (unsigned int *)lbl_80303CA8;
    offset = (unsigned int)pixelFmt * 4;
    oldZControl = gxRegs[0x22C / 4];
    zControlReg = oldZControl;
    zControlReg = __rlwimi(zControlReg, pixelFormatTable[pixelFmt], 0, 29, 31);
    zControlReg = __rlwimi(zControlReg, zFmt, 3, 26, 28);
    gxRegs[0x22C / 4] = zControlReg;
    if (oldZControl != zControlReg) {
        *(volatile u8 *)0xCC008000 = 0x61;
        *(volatile unsigned int *)0xCC008000 = gxRegs[0x22C / 4];
        gxRegs[0x254 / 4] = __rlwimi(gxRegs[0x254 / 4], __cntlzw(pixelFmt - 2), 4, 22, 22);
        gxRegs[0x5FC / 4] |= 4;
    }
    if (pixelFormatTable[pixelFmt] == 4) {
        unsigned int dstAlpha = gxRegs[0x224 / 4];
        dstAlpha = __rlwimi(dstAlpha, pixelFmt - 4, 9, 21, 22);
        dstAlpha = __rlwimi(dstAlpha, 0x42, 24, 0, 7);
        gxRegs[0x224 / 4] = dstAlpha;
        *(volatile u8 *)0xCC008000 = 0x61;
        *(volatile unsigned int *)0xCC008000 = gxRegs[0x224 / 4];
    }
    *(volatile u16 *)((u8 *)gxRegs + 2) = 0;
}

/* Enable or disable dithering: pack the dither bit into the BP register shadowed
 * at __GXData+0x220, send it (with command 0x61) to the write-gather FIFO, and
 * clear the pending-write flag at __GXData+2. */
void GXSetDither(s32 enable) {
    union {
        unsigned int value;
        struct {
            unsigned int unused0 : 29;
            unsigned int dither : 1;
            unsigned int unused1 : 2;
        } bits;
    } ditherReg;
    unsigned int *gxData = __GXData;
    ditherReg.value = gxData[0x220 / 4];
    ditherReg.bits.dither = enable;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = ditherReg.value;
    gxData[0x220 / 4] = ditherReg.value;
    *(unsigned short *)((char *)gxData + 2) = 0;
}

/* Write the destination-alpha BP register: pack the enable bit and 8-bit alpha
 * value, send them to the GPU, cache the result and mark the last write as BP. */
void GXSetDstAlpha(s32 enable, s32 alpha) {
    union {
        unsigned int value;
        struct {
            unsigned int unused : 23;
            unsigned int enable : 1;
            unsigned int alpha : 8;
        } bits;
    } reg;
    unsigned int *data = __GXData;

    reg.value = data[0x224 / 4];
    reg.bits.alpha = alpha;
    reg.bits.enable = enable;
    GX_BP_LOAD_REG(reg.value);
    data[0x224 / 4] = reg.value;
    gxdraw->lastWriteWasXF = FALSE;
}

/* Set the BP field-mask register (0x44): pack the even/odd field enables into its
   low bits, push the word through the write-gather FIFO, and mark GXData's last
   FIFO write as a BP load. */
void GXSetFieldMask(s32 even, s32 odd) {
    union {
        u32 value;
        struct {
            unsigned int type : 8;
            unsigned int reserved : 22;
            unsigned int even : 1;
            unsigned int odd : 1;
        } bits;
    } reg;
#define GX_BP_REG_FIELD_MASK 0x44
    reg.value = 0;
    reg.bits.odd = odd;
    reg.bits.even = even;
    *(volatile unsigned char *)0xCC008000 = GX_FIFO_CMD_LOAD_BP_REG;
    reg.bits.type = GX_BP_REG_FIELD_MASK;
    *(volatile unsigned int *)0xCC008000 = reg.value;
    ((GXDrawData *)__GXData)->lastWriteWasXF = FALSE;
#undef GX_BP_REG_FIELD_MASK
}

void GXSetFieldMode(s32 mode, s32 field) {
    /* Update the field-mode bit in GX state, flush texture state, then send the mode command. */
    unsigned int *gx = __GXData;
    unsigned int value = gx[0x7C / 4];
    value = __rlwimi(value, field, 22, 9, 9);
    gx[0x7C / 4] = value;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = gx[0x7C / 4];
    __GXFlushTextureState();
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = mode | 0x68000000;
    __GXFlushTextureState();
}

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
