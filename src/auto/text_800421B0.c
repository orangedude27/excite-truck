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
    GXColor color; // at 0xC
    f32 aa;        // at 0x10
    f32 ab;
    f32 ac;
    f32 ka;
    f32 kb;
    f32 kc;
    f32 posX;      // at 0x28
    f32 posY;
    f32 posZ;
    f32 dirX;      // at 0x34
    f32 dirY;
    f32 dirZ;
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

void *__GXDefaultTexRegionCallback(void *obj, unsigned int region);
void *GXInit(void *arg0, unsigned int arg1);
void GXSetVtxDescv(unsigned int *list);
void __GXCalculateVLim(void);
void GXSetDrawSync(void);
void GXBegin(s32 prim, unsigned char vtxfmt, unsigned short nverts);
void __GXSendFlushPrim(void);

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

void GXInitLightAttn(void *lightObj, float aa, float ab, float ac, float ka, float kb, float kc) {
    /* Set a light object's angle (aa,ab,ac) and distance (ka,kb,kc) attenuation. */
    float *p = (float *)((char *)lightObj + 0x10);
    p[0] = aa;
    p[1] = ab;
    p[2] = ac;
    p[3] = ka;
    p[4] = kb;
    p[5] = kc;
}

/* Computes distance attenuation coefficients (ka, kb, kc) for a light from distance and brightness. */
void GXInitLightDistAttn_Internal(GXLightObjImpl* light, f32 distance, f32 brightness,
                                  GXDistAttnFn fn) {
    f32 a, b, c;

    if (distance < 0.0f) {
        fn = GX_DA_OFF;
    }

    if (brightness <= 0.0f || brightness >= 1.0f) {
        fn = GX_DA_OFF;
    }

    switch (fn) {
    case GX_DA_GENTLE:
        a = 1.0f;
        b = (1.0f - brightness) / (brightness * distance);
        c = 0.0f;
        break;
    case GX_DA_MEDIUM:
        a = 1.0f;
        b = (0.5f * (1.0f - brightness)) / (brightness * distance);
        c = (0.5f * (1.0f - brightness)) / (distance * (brightness * distance));
        break;
    case GX_DA_STEEP:
        a = 1.0f;
        b = 0.0f;
        c = (1.0f - brightness) / (distance * (brightness * distance));
        break;
    case GX_DA_OFF:
    default:
        a = 1.0f;
        b = 0.0f;
        c = 0.0f;
        break;
    }

    light->ka = a;
    light->kb = b;
    light->kc = c;
}

/* Set the light object's position vector (fields at 0x28/0x2C/0x30). */
void GXInitLightPos(void *light, float x, float y, float z) {
    *(float *)((char *)light + 0x28) = x;
    *(float *)((char *)light + 0x2C) = y;
    *(float *)((char *)light + 0x30) = z;
}

/* Large magnitude (~1.7e26) used to push the light's position far along its
 * direction so the light behaves as if placed at infinity. */
#define GX_LIGHT_FAR_POS_SCALE lbl_80560B5C
/* Set a light's direction: scale the direction vector by a huge constant so the
 * light's position is effectively at infinity, and store the unit direction.
 * Writes GXLightObjImpl fields posX/Y/Z (0x28/0x2C/0x30) and dirX/Y/Z (0x34/0x38/0x3C). */
void GXGetLightDir_Internal(void *light, float posDirX, float posDirY, float posDirZ, float dirX, float dirY, float dirZ) {
 extern const float lbl_80560B5C;
 float scaledZ, scaledY, scaledX;
 *(volatile float *)((char *)light + 0x34) = dirX;
 scaledX = lbl_80560B5C * posDirX;
 scaledY = lbl_80560B5C * posDirY;
 *(volatile float *)((char *)light + 0x38) = dirY;
 scaledZ = lbl_80560B5C * posDirZ;
 *(volatile float *)((char *)light + 0x3C) = dirZ;
 *(volatile float *)((char *)light + 0x28) = scaledX;
 *(volatile float *)((char *)light + 0x2C) = scaledY;
 *(volatile float *)((char *)light + 0x30) = scaledZ;
}

void GXInitLightColor(void *light, s32 *color) {
    /* Copy the packed RGBA word into the light object's color field at +0xC. */
    *(s32 *)((char *)light + 0xC) = *color;
}

void GXLoadLightObjImm(void *arg0, s32 arg1) {
    volatile unsigned char *fifo8 = (volatile unsigned char *)0xCC008000;
    volatile unsigned int *fifo32 = (volatile unsigned int *)0xCC008000;
    volatile double *fifo64 = (volatile double *)0xCC008000;
    const double *src = (const double *)((char *)arg0 + 0x10);
    unsigned int count = 31 - __cntlzw(arg1);

    *fifo8 = 0x10;
    fifo32[0] = (((count & 7) << 4) + 0x600) | 0xF0000;
    fifo32[0] = *(unsigned int *)((char *)arg0 + 0xC);
    fifo32[0] = 0;
    fifo32[0] = 0;
    fifo64[0] = src[0];
    fifo64[0] = src[1];
    fifo64[0] = src[2];
    fifo64[0] = src[3];
    fifo64[0] = src[4];
    fifo64[0] = src[5];
    ((volatile unsigned short *)__GXData)[1] = 1;
}

void GXSetChanAmbColor_Internal(s32 type, void *color) {
    /* Update a GX channel ambient color register (RGB, alpha, or full word) for channel 0/1 and mark it dirty. */
    unsigned int value;
    register unsigned int which;
    unsigned int colorValue;
    unsigned char alpha;
    union {
        unsigned int value;
        struct {
            unsigned int high : 24;
            unsigned int low : 8;
        } fields;
    } merged;

    switch (type) {
    case 0:
        which = 0;
        colorValue = *(unsigned int *)color;
        merged.value = __GXData[0xA8 / 4];
        merged.fields.high = colorValue >> 8;
        value = merged.value;
        break;
    case 1:
        which = 1;
        colorValue = *(unsigned int *)color;
        merged.value = __GXData[0xAC / 4];
        merged.fields.high = colorValue >> 8;
        value = merged.value;
        break;
    case 2:
        which = 0;
        alpha = ((unsigned char *)color)[3];
        merged.value = __GXData[0xA8 / 4];
        merged.fields.low = alpha;
        value = merged.value;
        break;
    case 3:
        which = 1;
        alpha = ((unsigned char *)color)[3];
        merged.value = __GXData[0xAC / 4];
        merged.fields.low = alpha;
        value = merged.value;
        break;
    case 4:
        which = 0;
        value = *(unsigned int *)color;
        break;
    case 5:
        which = 1;
        value = *(unsigned int *)color;
        break;
    default:
        return;
    }
    __GXData[0x5FC / 4] |= 0x100 << which;
    *(unsigned int *)((unsigned char *)__GXData + 0xA8 + (which << 2)) = value;
}

void GXSetChanMatColor_Internal(s32 type, void *color) {
    /* Update a GX channel material color register (RGB, alpha, or full word) for channel 0/1 and mark it dirty. */
    unsigned int value;
    register unsigned int which;
    unsigned int colorValue;
    unsigned char alpha;
    union {
        unsigned int value;
        struct {
            unsigned int high : 24;
            unsigned int low : 8;
        } fields;
    } merged;

    switch (type) {
    case 0:
        which = 0;
        colorValue = *(unsigned int *)color;
        merged.value = __GXData[0xB0 / 4];
        merged.fields.high = colorValue >> 8;
        value = merged.value;
        break;
    case 1:
        which = 1;
        colorValue = *(unsigned int *)color;
        merged.value = __GXData[0xB4 / 4];
        merged.fields.high = colorValue >> 8;
        value = merged.value;
        break;
    case 2:
        which = 0;
        alpha = ((unsigned char *)color)[3];
        merged.value = __GXData[0xB0 / 4];
        merged.fields.low = alpha;
        value = merged.value;
        break;
    case 3:
        which = 1;
        alpha = ((unsigned char *)color)[3];
        merged.value = __GXData[0xB4 / 4];
        merged.fields.low = alpha;
        value = merged.value;
        break;
    case 4:
        which = 0;
        value = *(unsigned int *)color;
        break;
    case 5:
        which = 1;
        value = *(unsigned int *)color;
        break;
    default:
        return;
    }
    __GXData[0x5FC / 4] |= 0x400 << which;
    *(unsigned int *)((unsigned char *)__GXData + 0xB0 + (which << 2)) = value;
}

void GXSetNumChans(s32 num) {
    /* Set the number of color channels in the GenMode register (3-bit field at bit 25)
       and mark the channel/te state dirty so it is flushed to the graphics processor. */
    union {
        unsigned int reg;
        struct {
            unsigned int pad0 : 25;
            unsigned int chans : 3;
            unsigned int pad1 : 4;
        } fields;
    } u;

    u.reg = __GXData[0x254 / 4];
    u.fields.chans = num;
    __GXData[0x254 / 4] = u.reg;
    __GXData[0x5FC / 4] |= 0x01000004;
}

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

/* Writes the XF COLORnCNTRL word of one color or alpha channel: whether it is
   lit, where its ambient and material colors come from, which lights reach it
   and how its diffuse/attenuation term is computed. GX_COLOR0A0 and GX_COLOR1A1
   copy the word into ALPHA0CNTRL/ALPHA1CNTRL too. The channel's dirty bit makes
   __GXSetDirtyState resend the words to the XF before the next draw. */
void GXSetChanCtrl(int chan, unsigned char enable, int ambSrc, int matSrc,
                    int lightMask, int diffFn, int attnFn) {
    GXChanCtrl u;
    unsigned int *gxData;
    unsigned int *chanCtrl;
    unsigned int regIdx = chan & 3;
    unsigned int diffuse = diffFn;

    u.value = 0;
    u.f.light = enable;
    u.f.matSrc = matSrc;
    u.f.ambSrc = ambSrc;
    /* specular light has no distance attenuation to speak of */
    if (attnFn == GX_AF_SPEC) {
        diffuse = GX_DF_NONE;
    }
    u.f.diffuse = diffuse;
    u.f.attnEnable = (attnFn != GX_AF_NONE);
    u.f.attnSelect = (attnFn != GX_AF_SPEC);
    u.f.lightMaskLo = lightMask;
    u.f.lightMaskHi = ((unsigned int)lightMask) >> 4;
    gxData = __GXData;
    chanCtrl = gxData + regIdx;
    chanCtrl[XF_COLOR0CNTRL / 4] = u.value;
    gxData[XF_DIRTY_STATE / 4] |= DIRTY_CHAN_COLOR0 << regIdx;
    if (chan == GX_COLOR0A0) {
        gxData[XF_ALPHA0CNTRL / 4] = u.value;
        gxData[XF_DIRTY_STATE / 4] |= DIRTY_CHAN_COLOR0 | DIRTY_CHAN_ALPHA0;
        return;
    }
    if (chan == GX_COLOR1A1) {
        gxData[XF_ALPHA1CNTRL / 4] = u.value;
        gxData[XF_DIRTY_STATE / 4] |= DIRTY_CHAN_COLOR1 | DIRTY_CHAN_ALPHA1;
    }
}

unsigned int GXGetTexBufferSize(unsigned short width, unsigned short height, unsigned int format, unsigned int mipmap, unsigned int max_lod)
{
    unsigned int tileShiftX;
    unsigned int tileShiftY;
    unsigned int tileBytes;
    unsigned int bufferSize;
    unsigned int nx;
    unsigned int ny;
    unsigned int level;

    /* Computes the GX texture buffer size in bytes for a format, dimensions, and mip levels. */
    __GXGetTexTileShift_8003DB9C(format, &tileShiftX, &tileShiftY);
    if (format == 0x6 || format == 0x16) {
        tileBytes = 64;
    } else {
        tileBytes = 32;
    }
    if (mipmap == 1) {
        nx = 1 << (31 - __cntlzw(width));
        ny = 1 << (31 - __cntlzw(height));

        bufferSize = 0;
        for (level = 0; level < max_lod; level++) {
            nx = (width + (1 << tileShiftX) - 1) >> tileShiftX;
            ny = (height + (1 << tileShiftY) - 1) >> tileShiftY;
            bufferSize += tileBytes * (nx * ny);
            if (width == 1 && height == 1) {
                break;
            }
            width = (width > 1) ? (width >> 1) : 1;
            height = (height > 1) ? (height >> 1) : 1;
        }
    } else {
        nx = (width + (1 << tileShiftX) - 1) >> tileShiftX;
        ny = (height + (1 << tileShiftY) - 1) >> tileShiftY;
        bufferSize = nx * ny * tileBytes;
    }
    return bufferSize;
}

void __GetImageTileCount(unsigned int format, int width, int height, int *tilesX, int *tilesY, int *tileBlocks) {
    /* Compute tile counts and block compression factor for a GX texture/copy format. */
    int tileWidthShift;
    int tileHeightShift;

    switch (format) {
    case 0x0:
    case 0x8:
    case 0xE:
    case 0x20:
    case 0x30:
        tileWidthShift = 3;
        tileHeightShift = 3;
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
        tileWidthShift = 3;
        tileHeightShift = 2;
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
        tileWidthShift = 2;
        tileHeightShift = 2;
        break;
    default:
        tileHeightShift = 0;
        tileWidthShift = 0;
        break;
    }

    if (width == 0)
        width = 1;
    if (height == 0)
        height = 1;

    *tilesX = (width + (1 << tileWidthShift) - 1) >> tileWidthShift;
    *tilesY = (height + (1 << tileHeightShift) - 1) >> tileHeightShift;
    *tileBlocks = ((int)format == 6 || (int)format == 0x16) ? 2 : 1;
}

extern void *jumptable_80303BF0[];
void GXInitTexObj(void *obj, void *image, unsigned short width, unsigned short height, int format, int wrapS, int wrapT, int mipmap)
{
  typedef struct 
  {
    u32 mode0;
    u32 mode1;
    u32 image0;
    u32 image3;
    void *userData;
    u32 fmt;
    u32 tlutName;
    u16 loadCnt;
    u8 loadFmt;
    u8 flags;
  } GXTexObjInt;
  GXTexObjInt *t = (GXTexObjInt *) obj;
  u32 mode;
  u32 image0;
  u32 image3;
  u32 maxLOD;
  int rowShift;
  int colShift;
  memset(t, 0, 0x20);
  mode = t->mode0;
  mode = __rlwimi(mode, wrapS, 0, 30, 31);
  mode = __rlwimi(mode, wrapT, 2, 28, 29);
  mode |= 0x10;
  t->mode0 = mode;
  if (mipmap != 0)
  {
    t->flags |= 1;
    if (((u32) (format - 8)) <= 2)
    {
      t->mode0 = __rlwimi(mode, 5, 5, 24, 26);
    }
    else
    {
      t->mode0 = __rlwimi(mode, 6, 5, 24, 26);
    }
    if (width > height)
    {
      maxLOD = 31 - __cntlzw(width);
    }
    else
    {
      maxLOD = 31 - __cntlzw(height);
    }
    t->mode1 = __rlwimi(t->mode1, (u8) (16.0f * ((f32) maxLOD)), 8, 16, 23);
  }
  else
  {
    t->mode0 = __rlwimi(mode, 4, 5, 24, 26);
  }
  t->fmt = format;
  image0 = t->image0;
  image0 = __rlwimi(image0, width - 1, 0, 22, 31);
  t->fmt = format;
  image0 = __rlwimi(image0, height - 1, 10, 12, 21);
  image3 = t->image3;
  image3 = __rlwimi((short) image3, (u32) image, 27, 8, 31);
  image0 = __rlwimi(image0, format, 20, 8, 11);
  t->image3 = image3;
  t->image0 = image0;
  switch (format & 15)
  {
    case 0:

    case 8:
      t->loadFmt = 1;
      rowShift = 3;
      colShift = 3;
      break;

    case 1:

    case 2:

    case 9:
      t->loadFmt = 2;
      rowShift = 3;
      colShift = 2;
      break;

    case 3:

    case 4:

    case 5:

    case 10:
      t->loadFmt = 2;
      rowShift = 2;
      colShift = 2;
      break;

    case 6:
      t->loadFmt = 3;
      rowShift = 2;
      colShift = 2;
      break;

    case 14:
      t->loadFmt = 0;
      rowShift = 3;
      colShift = 3;
      break;

    default:
      t->loadFmt = 2;
      rowShift = 2;
      colShift = 2;
      break;

  }

  t->loadCnt = ((((width + (1 << rowShift)) - 1) >> rowShift) * (((height + (1 << colShift)) - 1) >> colShift)) & 0x7fff;
  t->flags |= 2;
}

extern void GXInitTexObj(void *, void *, unsigned short, unsigned short, int, int, int, int);
void GXInitTexObjCI(void *obj, void *image, unsigned short width, unsigned short height, int format, int wrap_s, int wrap_t, int mipmap, int tlut_name) {
    /* Initialize a color-indexed texture object, then set its TLUT name and clear CI flag bit. */
#define tlutNameField (*(int *)((char *)obj + 0x18))
#define ciFlagsByte (*(unsigned char *)((char *)obj + 0x1F))
    GXInitTexObj(obj, image, width, height, format, wrap_s, wrap_t, mipmap);
    tlutNameField = tlut_name;
    ciFlagsByte &= ~2;
#undef tlutNameField
#undef ciFlagsByte
}

// Level-of-detail half of a texture object: packs the min and mag filters, the LOD
// bias, the min and max LODs, the anisotropy and the edge-LOD flag into the
// object's two mode words. The bias is a x32 fixed-point number clamped to
// [-4.0, 3.99] and the LODs are x16 fixed-point clamped to [0.0, 10.0], which is
// all each field can hold.
void GXInitTexObjLOD(void *obj, GXTexFilter min_filt, GXTexFilter mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, GXAnisotropy max_aniso) {
    __GXTexObjInt *t = (__GXTexObjInt *)obj;
    u32 mode0;
    u32 mode1;
    u8 lbias;
    u8 lmin;
    u8 lmax;

    if (lod_bias < -4.0f) {
        lod_bias = -4.0f;
    } else if (lod_bias >= 4.0f) {
        lod_bias = 3.99f;
    }
    lbias = 32.0f * lod_bias;
    mode0 = t->mode0;
    mode0 = GX_BITSET(mode0, TEXMODE0_LODBIAS_FIELD, 8, lbias);
    // __cntlzw has bit 5 set only when its argument was zero, so these two insert
    // the 1-bit tests without a branch; the rotate amount picks that bit out.
    mode0 = __rlwimi(mode0, __cntlzw(mag_filt - GX_LINEAR), 31, TEXMODE0_MAGFILT_FIELD, TEXMODE0_MAGFILT_FIELD);
    t->mode0 = mode0;
    mode0 = GX_BITSET(mode0, TEXMODE0_MINFILT_FIELD, 3, GX2HWFiltConv[min_filt]);
    mode0 = __rlwimi(mode0, __cntlzw(do_edge_lod), 3, TEXMODE0_EDGELOD_FIELD, TEXMODE0_EDGELOD_FIELD);
    mode1 = mode0 & ~0x00060000; // the two bits below the anisotropy go with it
    mode1 = GX_BITSET(mode1, TEXMODE0_ANISO_FIELD, 2, max_aniso);
    mode1 = GX_BITSET(mode1, TEXMODE0_BIASCLAMP_FIELD, 1, bias_clamp);
    t->mode0 = mode1;

    if (min_lod < 0.0f) {
        min_lod = 0.0f;
    } else if (min_lod > 10.0f) {
        min_lod = 10.0f;
    }
    lmin = 16.0f * min_lod;
    if (max_lod < 0.0f) {
        max_lod = 0.0f;
    } else if (max_lod > 10.0f) {
        max_lod = 10.0f;
    }
    lmax = 16.0f * max_lod;
    mode1 = t->mode1;
    mode1 = GX_BITSET(mode1, TEXMODE1_MINLOD_FIELD, 8, lmin);
    mode1 = GX_BITSET(mode1, TEXMODE1_MAXLOD_FIELD, 8, lmax);
    t->mode1 = mode1;
}

void GXInitTexObjWrapMode(int *obj, int wrap_s, int wrap_t) {
    /* Set the S and T texture-coordinate wrap modes in a texture object's wrap register. */
    ((GXTexWrapReg *)obj)->wrapS = wrap_s;
    ((GXTexWrapReg *)obj)->wrapT = wrap_t;
}

/* Set a texture object's TLUT name field (offset 0x18). */
void GXInitTexObjTlut(void* obj, int tlut_name) {
    *(int*)((char*)obj + 0x18) = tlut_name;
}

void GXInitTexObjFilter(s32 *texObj, s32 minFilter, s32 magFilter) {
    union {
        s32 value;
        struct {
            unsigned int high : 24;
            unsigned int filter : 3;
            unsigned int mip : 1;
            unsigned int low : 4;
        } fields;
    } data;

    data.value = *texObj;
    data.fields.mip = ((unsigned int)__cntlzw(magFilter - 1) >> 5);
    *texObj = data.value;
    data.fields.filter = ((unsigned char *)&lbl_80558E80)[minFilter];
    *texObj = data.value;
}

/* Write the packed width/height word at offset 0x10 of a GX texture object (the word GXGetTexObjHeight reads) to value. */
void GXGetTexObjWidth(void *texObj, s32 value) {
    *(s32 *)((char *)texObj + 0x10) = value;
}

int GXGetTexObjHeight(void *texObj) {
    // Read the texture height field (the word at offset 0x10) from a GX texture object.
    return ((int *)texObj)[4];
}

/* Return the texture format of a GXTexObj: the format field packed into the
 * word at +0xC, shifted into place for the hardware texture-mode encoding. */
s32 GXGetTexObjFmt(void *texObj) {
    return (*(s32 *)((char *)texObj + 0xC) << 5) & 0x1FFFFFE0;
}

/* Return the S-axis wrap mode of a GXTexObj: bits 0..9 of mode0 (+8), plus one
 * to turn the stored zero-based bias into a GXTexWrapMode value. */
unsigned short GXGetTexObjWrapS(void *texObj) {
    return (unsigned short)(((*(unsigned int *)((char *)texObj + 8)) & 0x3FF) + 1);
}

/* Return the T-axis wrap mode of a GXTexObj: bits 10..19 of mode0 (+8), plus one to turn the stored zero-based bias into a GXTexWrapMode value. */
unsigned short GXGetTexObjWrapT(void *texObj) {
    return (unsigned short)(((*(unsigned int *)((char *)texObj + 8)) >> 10) & 0x3ff) + 1;
}

/* Return the word at offset 0x14 of a GX texture object, used by callers as its mipmap value. */
int GXGetTexObjMipMap(void *texObj) {
    return *(int *)((char *)texObj + 0x14);
}

int GXGetTexObjLODAll(int *texObj) {
    /* Return the low 2-bit LOD/filter field of a GXTexObj's first word. */
    return *texObj & 3;
}

/* Return the T-axis wrap mode (bits 2..3) from a raw GX texture mode0 word. */
int GXGetTexObjWrap_Internal(unsigned int *mode0) {
    return (*mode0 >> 2) & 3;
}

/* Return bit 0 of a GXTexObj's flags byte at +0x1F: the mipmap-enable flag that
 * GXInitTexObj sets and __GXDefaultTexRegionCallback tests as "hasMipMap". */
int GXGetTexObjAll(void *texObj) {
    return (*(unsigned char *)((char *)texObj + 0x1F)) & 1;
}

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

/* Bind a texture object that already has a texture cache region to one texmap
 * channel: stamp the channel's BP register address into the object's four image
 * words and the region's two TLUT words and write all six to the BP. For a
 * non-CLUT texture the same is done for the TLUT region the object's tlut name
 * maps to. The channel then remembers its TEX0/TEX2 words in __GXData, the BP
 * state is marked dirty and the FIFO write is released. */
void GXLoadTexObjPreLoaded(void *__restrict obj, void *__restrict region, int map) {
    unsigned int *tex = (unsigned int *)obj;
    unsigned int *tlut = (unsigned int *)region;
    unsigned int tex0, tex1, tex2, tlut0, tlut1, tex3;
    GXTexRegionData *data;
    unsigned int *tlutRegion;
    unsigned char opcode = GX_BP_TEX_CHANGE;

    tex0 = __rlwimi(tex[0], (&gTex0RegTab)[map], 24, 0, 7);
    tex1 = __rlwimi(tex[1], (&gTex1RegTab)[map], 24, 0, 7);
    tex2 = __rlwimi(tex[2], (&gTex2RegTab)[map], 24, 0, 7);
    tlut0 = __rlwimi(tlut[0], (&gTlutARegTab)[map], 24, 0, 7);
    tlut1 = __rlwimi(tlut[1], (&gTlutBRegTab)[map], 24, 0, 7);
    tex3 = __rlwimi(tex[3], (&gTex3RegTab)[map], 24, 0, 7);

    *(volatile unsigned char *)0xCC008000 = opcode;
    *(volatile unsigned int *)0xCC008000 = tex0;
    *(volatile unsigned char *)0xCC008000 = opcode;
    *(volatile unsigned int *)0xCC008000 = tex1;
    *(volatile unsigned char *)0xCC008000 = opcode;
    *(volatile unsigned int *)0xCC008000 = tex2;
    *(volatile unsigned char *)0xCC008000 = opcode;
    *(volatile unsigned int *)0xCC008000 = tlut0;
    *(volatile unsigned char *)0xCC008000 = opcode;
    *(volatile unsigned int *)0xCC008000 = tlut1;
    *(volatile unsigned char *)0xCC008000 = opcode;

    tex[0] = tex0;
    tex[1] = tex1;
    tex[2] = tex2;
    tlut[0] = tlut0;
    tlut[1] = tlut1;
    tex[3] = tex3;
    *(volatile unsigned int *)0xCC008000 = tex3;

    if ((*(unsigned char *)((char *)obj + 0x1F) & 2) == 0) {
        data = (GXTexRegionData *)__GXData;
        tlutRegion = (unsigned int *)data->tlutRegionCallback(*(unsigned int *)((char *)obj + 0x18));
        tlutRegion[1] = __rlwimi(tlutRegion[1], (&gTlutIdRegTab)[map], 24, 0, 7);
        *(volatile unsigned char *)0xCC008000 = opcode;
        *(volatile unsigned int *)0xCC008000 = tlutRegion[1];
    }
    ((unsigned int *)((char *)__GXData + GX_TEX_IMAGE_WORD))[map] = tex[2];
    ((unsigned int *)((char *)__GXData + GX_TEX_MODE_WORD))[map] = tex[0];
    __GXData[0x5FC / 4] |= 1;
    *(unsigned short *)((char *)__GXData + GX_WRITE_FIFO_LOCK) = 0;
}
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

void GXLoadTexObj(void *obj, unsigned int map) {
    /* Bind a texture object to one texmap channel: ask the installed texture-region
     * callback which GXTexRegion the object belongs in, then load the object into it.
     * The SDK's GXLoadTexObj also checks the channel id and the callback pointer here;
     * this build compiles those assertions out. */
    GXTexRegionData *data = gxtexdata;
    void *region;
    region = data->texRegionCallback(obj, map);
    GXLoadTexObjPreLoaded(obj, region, map);
}

/* Initialize a GX TLUT object: pack the CLUT address (>>5) and type 0x64 into
 * its attribute word, and store the lookup format and entry count. */
void GXInitTlutObj(void *tlutObj, unsigned int lut, int fmt, short nEntries) {
    union {
        unsigned int reg;
        struct {
            unsigned int type : 8;
            unsigned int format : 24;
        } fields;
    } attrReg;
    union {
        unsigned int reg;
        struct {
            unsigned int pad : 20;
            unsigned int size : 2;
            unsigned int rest : 10;
        } fields;
    } sizeReg = {0};

    attrReg.reg = *(unsigned int *)((char *)tlutObj + 4);
    attrReg.fields.format = lut >> 5;
    sizeReg.fields.size = fmt;
    *(short *)((char *)tlutObj + 8) = nEntries;
    attrReg.fields.type = 0x64;
    *(unsigned int *)tlutObj = sizeReg.reg;
    *(unsigned int *)((char *)tlutObj + 4) = attrReg.reg;
}

/* Return the CLUT entry count stored at +8 of a GX TLUT object (written by GXInitTlutObj). */
unsigned short GXGetTexObjTlut(void *tlutObj) {
    return *(unsigned short *)((char *)tlutObj + 8);
}

/* Load a texture lookup table (TLUT) from data into the GX TLUT identified by tlut: resolve the destination through the GX data callback, push the load-BP-reg FIFO commands, then copy and pack the source words into the TLUT entry. */
void GXLoadTlut(const void *data, int tlut) {
    union Low10 {
        unsigned int v;
        struct { unsigned int hi : 22; unsigned int lo : 10; } f;
    };
    unsigned int *src = (unsigned int *)data;
    unsigned int *dst = ((unsigned int *(*)(int))__GXData[0x51C / 4])(tlut);
    union Low10 v;
    __GXFlushTextureState();
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = src[1];
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = dst[0];
    __GXFlushTextureState();
    v.v = src[0];
    v.f.lo = dst[0];
    dst[1] = v.v;
    dst[2] = src[1];
    dst[3] = src[2];
    src[0] = v.v;
}

/* Initialize a texture cache region's even/odd TMEM blocks and mipmap/cache flags. */
void GXInitTexCacheRegion(void *region, signed char is32bMipmap, unsigned int tmemEven, int sizeEven, unsigned int tmemOdd, int sizeOdd) {
    union {
        unsigned int word;
        struct {
            unsigned int pad : 11;
            unsigned int imageCount : 3;
            unsigned int size : 3;
            unsigned int tmem : 15;
        } fields;
    } reg;
    int widthExp = sizeEven;

    switch (widthExp) {
    case 0:
        widthExp = 3;
        break;
    case 1:
        widthExp = 4;
        break;
    case 2:
        widthExp = 5;
        break;
    }

    reg.word = 0;
    reg.fields.tmem = tmemEven >> 5;
    reg.fields.size = widthExp;
    reg.fields.imageCount = widthExp;
    *(unsigned int *)region = reg.word;

    switch (sizeOdd) {
    case 0:
        widthExp = 3;
        break;
    case 1:
        widthExp = 4;
        break;
    case 2:
        widthExp = 5;
        break;
    case 3:
        widthExp = 0;
        break;
    }

    reg.word = 0;
    reg.fields.tmem = tmemOdd >> 5;
    reg.fields.size = widthExp;
    reg.fields.imageCount = widthExp;
    *(unsigned char *)((char *)region + 0xC) = is32bMipmap;
    *((unsigned char *)region + 0xD) = 1;
    *(unsigned int *)((char *)region + 4) = reg.word;
}

/* Pack a TLUT region descriptor into a 32-bit GX register: type 0x65, the TLUT name,
   and the TMEM address in 512-byte units ((tmem_addr - 0x80000) >> 9). */
void GXInitTlutRegion(unsigned int *region, int tmem_addr, int tlut_name) {
    typedef struct {
        unsigned int type : 8;
        unsigned int unused : 3;
        unsigned int name : 11;
        unsigned int addr : 10;
    } TlutRegion;
    TlutRegion value = {0, 0, 0, 0};
    value.addr = (unsigned int)(tmem_addr - 0x80000) >> 9;
    value.name = tlut_name;
    value.type = 0x65;
    *region = *(unsigned int *)&value;
}

void GXInvalidateTexAll(void) {
    /* Invalidate all texture caches by flushing texture state and writing BP invalidate commands
       (0x66001000, 0x66001100) to the GX FIFO, then flushing again. */
    __GXFlushTextureState();
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = 0x66001000;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = 0x66001100;
    __GXFlushTextureState();
}

void *GXSetTexRegionCallback(void *callback) {
    // Replace the GX texture-region allocation callback (GXData+0x518) and return the previous one.
    void *oldCallback = (void *)*((unsigned int *)((char *)__GXData + 0x518));
    *((unsigned int *)((char *)__GXData + 0x518)) = (unsigned int)callback;
    return oldCallback;
}

/* Installs the TLUT-region lookup callback in GXData (+0x51C) and returns the old one. */
void *GXSetTlutRegionCallback(void *callback) {
    void *old = (void *)*((unsigned int *)((char *)__GXData + 0x51C));
    *((unsigned int *)((char *)__GXData + 0x51C)) = (unsigned int)callback;
    return old;
}

/* Load one texture channel's size into the SU registers for a texcoord and push them: store width-1/height-1 from the TEX2 image word into the high half of the SU S/T size words, set each mirror bit from the TEX0 wrap mode, write both words to the BP FIFO and release the FIFO write lock. */ void __SetSURegs(s32 texMap, s32 texCoord) {
    unsigned int *suChannel;
    unsigned int *texChannel;
    unsigned int *gx;
    unsigned int value;
    unsigned int sSize;
    unsigned int tSize;
    unsigned int sSizeReg;
    unsigned int tSizeReg;
    unsigned int tex0;
    union { unsigned int v; struct { unsigned int lo : 16; unsigned int hi : 16; } f; } u;
    gx = __GXData;
    texChannel = gx + texMap;
    suChannel = gx + texCoord;
    sSize = (texChannel[0x564 / 4]) & 0x3FF;
    tSize = ((texChannel[0x564 / 4]) >> 10) & 0x3FF;
    sSizeReg = suChannel[0x108 / 4];
    u.v = sSizeReg;
    u.f.hi = sSize;
    sSizeReg = u.v;
    (gx + texCoord)[0x108 / 4] = sSizeReg;
    tSizeReg = suChannel[0x128 / 4];
    u.v = tSizeReg;
    u.f.hi = tSize;
    tSizeReg = u.v;
    suChannel[0x128 / 4] = tSizeReg;
    tex0 = texChannel[0x584 / 4];
    sSizeReg = __rlwimi(sSizeReg, __cntlzw((tex0 & 3) - 1), 11, 15, 15);
    suChannel[0x108 / 4] = sSizeReg;
    tSizeReg = __rlwimi(tSizeReg, __cntlzw(((tex0 >> 2) & 3) - 1), 11, 15, 15);
    suChannel[0x128 / 4] = tSizeReg;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = suChannel[0x108 / 4];
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = suChannel[0x128 / 4];
    *((unsigned short *)((char *)gx + 2)) = 0;
}

/* Pushes dirty texture stage unit (SU) registers to the GPU: first the indirect
 * texture stages (from the iref register), then the normal texture stages, skipping
 * any coordinate already managed manually (tcsManEnab). */
void __GXSetSUTexRegs(void) {
    unsigned int *gx = __GXData;
    unsigned int *g2;
    unsigned int count, j, i, limit, map, coord, word, off;
    if (gx[0x5E4 / 4] != 0xFF) {
        word = gx[0x254 / 4];
        count = (word >> 16) & 7;
        limit = ((word >> 10) & 0xF) + 1;
        for (i = 0; i < count; i++) {
            switch (i) {
            case 0:
                word = gx[0x170 / 4]; map = word & 7; coord = (word >> 3) & 7; break;
            case 1:
                word = gx[0x170 / 4]; map = (word >> 6) & 7; coord = (word >> 9) & 7; break;
            case 2:
                word = gx[0x170 / 4]; map = (word >> 12) & 7; coord = (word >> 15) & 7; break;
            case 3:
                word = gx[0x170 / 4]; map = (word >> 18) & 7; coord = (word >> 21) & 7; break;
            }
            if ((gx[0x5E4 / 4] & (1 << coord)) == 0) __SetSURegs(map, coord);
        }
        g2 = GXD;
        for (j = 0; j < limit; j++) {
            i = j;
            off = (i & ~1) << 1;
            map = g2[0x5A4 / 4 + i] & ~0x100;
            if (i & 1) coord = (*(unsigned int *)((char *)g2 + 0x150 + off) >> 15) & 7;
            else coord = (*(unsigned int *)((char *)g2 + 0x150 + off) >> 3) & 7;
            if (map != 0xFF && (gx[0x5E4 / 4] & (1 << coord)) == 0 && (g2[0x5E8 / 4] & (1 << i)) != 0)
                __SetSURegs(map, coord);
        }
    }
}

#pragma optimization_level 4
/* Configures the GPU's TMEM (texture memory) layout by writing a sequence of
   GX FIFO commands.  mode selects the tile size: 0 = 16x16, 1 = 16x32, 2 = 16x64. */
void __GXSetTmemConfig(s32 mode) {
    volatile u8 *fifo8 = (volatile u8 *)0xCC008000;
    volatile u32 *fifo32 = (volatile u32 *)0xCC008000;
    switch (mode) {
    case 2:
    *fifo8 = 0x61;
    *fifo32 = 0x8C0D8000;
    *fifo8 = 0x61;
    *fifo32 = 0x900DC000;
    *fifo8 = 0x61;
    *fifo32 = 0x8D0D8800;
    *fifo8 = 0x61;
    *fifo32 = 0x910DC800;
    *fifo8 = 0x61;
    *fifo32 = 0x8E0D9000;
    *fifo8 = 0x61;
    *fifo32 = 0x920DD000;
    *fifo8 = 0x61;
    *fifo32 = 0x8F0D9800;
    *fifo8 = 0x61;
    *fifo32 = 0x930DD800;
    *fifo8 = 0x61;
    *fifo32 = 0xAC0DA000;
    *fifo8 = 0x61;
    *fifo32 = 0xB00DC400;
    *fifo8 = 0x61;
    *fifo32 = 0xAD0DA800;
    *fifo8 = 0x61;
    *fifo32 = 0xB10DCC00;
    *fifo8 = 0x61;
    *fifo32 = 0xAE0DB000;
    *fifo8 = 0x61;
    *fifo32 = 0xB20DD400;
    *fifo8 = 0x61;
    *fifo32 = 0xAF0DB800;
    *fifo8 = 0x61;
    *fifo32 = 0xB30DDC00;
    break;
    case 1:
    *fifo8 = 0x61;
    *fifo32 = 0x8C0D8000;
    *fifo8 = 0x61;
    *fifo32 = 0x900DC000;
    *fifo8 = 0x61;
    *fifo32 = 0x8D0D8800;
    *fifo8 = 0x61;
    *fifo32 = 0x910DC800;
    *fifo8 = 0x61;
    *fifo32 = 0x8E0D9000;
    *fifo8 = 0x61;
    *fifo32 = 0x920DD000;
    *fifo8 = 0x61;
    *fifo32 = 0x8F0D9800;
    *fifo8 = 0x61;
    *fifo32 = 0x930DD800;
    *fifo8 = 0x61;
    *fifo32 = 0xAC0DA000;
    *fifo8 = 0x61;
    *fifo32 = 0xB00DE000;
    *fifo8 = 0x61;
    *fifo32 = 0xAD0DA800;
    *fifo8 = 0x61;
    *fifo32 = 0xB10DE800;
    *fifo8 = 0x61;
    *fifo32 = 0xAE0DB000;
    *fifo8 = 0x61;
    *fifo32 = 0xB20DF000;
    *fifo8 = 0x61;
    *fifo32 = 0xAF0DB800;
    *fifo8 = 0x61;
    *fifo32 = 0xB30DF800;
    break;
    case 0:
    default:
    *fifo8 = 0x61;
    *fifo32 = 0x8C0D8000;
    *fifo8 = 0x61;
    *fifo32 = 0x900DC000;
    *fifo8 = 0x61;
    *fifo32 = 0x8D0D8400;
    *fifo8 = 0x61;
    *fifo32 = 0x910DC400;
    *fifo8 = 0x61;
    *fifo32 = 0x8E0D8800;
    *fifo8 = 0x61;
    *fifo32 = 0x920DC800;
    *fifo8 = 0x61;
    *fifo32 = 0x8F0D8C00;
    *fifo8 = 0x61;
    *fifo32 = 0x930DCC00;
    *fifo8 = 0x61;
    *fifo32 = 0xAC0D9000;
    *fifo8 = 0x61;
    *fifo32 = 0xB00DD000;
    *fifo8 = 0x61;
    *fifo32 = 0xAD0D9400;
    *fifo8 = 0x61;
    *fifo32 = 0xB10DD400;
    *fifo8 = 0x61;
    *fifo32 = 0xAE0D9800;
    *fifo8 = 0x61;
    *fifo32 = 0xB20DD800;
    *fifo8 = 0x61;
    *fifo32 = 0xAF0D9C00;
    *fifo8 = 0x61;
    *fifo32 = 0xB30DDC00;
    break;
    }
}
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
