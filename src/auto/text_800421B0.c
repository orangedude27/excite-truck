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
extern unsigned int lbl_8055D968;
extern unsigned int lbl_8055D930;
extern unsigned int lbl_8055D938;
extern unsigned int lbl_8055D93C;
extern unsigned int lbl_8055D940;
extern unsigned char lbl_8055D970;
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
extern unsigned int lbl_8055D974;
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
/*
 * Default texture region callback: selects a GXTexRegion based on mipmap
 * configuration for the given texture object and texmap.
 */
void *__GXDefaultTexRegionCallback(void *obj, unsigned int region) {
    int mipmap;
    int hasMipMap;
    unsigned int shifted;
    unsigned int carry;

    mipmap = GXGetTexObjMipMap(obj);
    hasMipMap = GXGetTexObjAll(obj);
    shifted = region << 29;
    carry = region >> 31;
    shifted -= carry;
    region = (unsigned int)((int)((shifted << 3) | (shifted >> 29)) - -(int)carry);

    switch (mipmap) {
    case 6:
        if ((unsigned char)hasMipMap != 0) {
            return (char *)__GXData + region * 16 + 0x358;
        }
        return (char *)__GXData + region * 16 + 0x2D8;
    case 8:
    case 9:
    case 10:
        return (char *)__GXData + region * 16 + 0x258;
    default:
        if ((unsigned char)hasMipMap != 0) {
            return (char *)__GXData + region * 16 + 0x2D8;
        }
        return (char *)__GXData + region * 16 + 0x258;
    }
}

/* Return a pointer to the default TLUT region with the given id, or NULL if out of range. */
s32 __GXDefaultTlutRegionCallback(unsigned int id) {
    if (id >= 0x14) {
        return 0;
    }
    return (s32)((char *)__GXData + id * 0x10 + 0x3D8);
}

int __GXShutdown(int shutdown) {
    /* On poll, detect PE register/token progress to decide if GX is idle; on shutdown, reset GX/CP state. */
    signed long long now;
    unsigned int oldLow;
    unsigned int oldHigh;
    unsigned long long previous;
    unsigned int current;
    unsigned int low;
    unsigned int firstHigh;
    unsigned int high;
    volatile unsigned short *mem;

    if (shutdown == 0) {
        if (lbl_8055D940 == 0) {
            mem = (volatile unsigned short *)__memReg;
            high = mem[0x4E / 2];
            do {
                firstHigh = high;
                low = mem[0x50 / 2];
                high = mem[0x4E / 2];
            } while (high != firstHigh);
            lbl_8055D930 = (high << 16) | low;
            now = OSGetTime();
            lbl_8055D938 = (unsigned int)(now >> 32);
            lbl_8055D93C = (unsigned int)now;
            lbl_8055D940 = 1;
            return 0;
        }

        now = OSGetTime();
        {
        unsigned int high2, first2, low2;
        mem = (volatile unsigned short *)__memReg;
        high2 = mem[0x4E / 2];
        do {
            first2 = high2;
            low2 = mem[0x50 / 2];
            high2 = mem[0x4E / 2];
        } while (high2 != first2);
        current = (high2 << 16) | low2;
        previous = *(volatile unsigned long long *)&lbl_8055D938;
        if ((signed long long)((unsigned long long)now - previous) < 10) {
            return 0;
        }
        if (current != lbl_8055D930) {
            lbl_8055D938 = (unsigned int)(now >> 32);
            lbl_8055D930 = current;
            lbl_8055D93C = (unsigned int)now;
            return 0;
        }
        goto done;
        }
    }

    GXSetBreakPtCallback(0);
    GXGetLightDir(0);
    GXLoadLightObjIndx(0);
    *(volatile unsigned int *)0xCC008000 = 0;
    *(volatile unsigned int *)0xCC008000 = 0;
    *(volatile unsigned int *)0xCC008000 = 0;
    *(volatile unsigned int *)0xCC008000 = 0;
    *(volatile unsigned int *)0xCC008000 = 0;
    *(volatile unsigned int *)0xCC008000 = 0;
    *(volatile unsigned int *)0xCC008000 = 0;
    *(volatile unsigned int *)0xCC008000 = 0;
    PPCSync();
    __cpReg[1] = 0;
    __cpReg[2] = 3;
    *((volatile unsigned char *)__GXData + 0x5FA) = 1;
    GXGetVtxAttrFmt();
done:
    return 1;
}

void __GXInitRevisionBits(void) {
    unsigned int *p = __GXData;
    unsigned int n = 0;
    volatile unsigned char *b = (volatile unsigned char *)0xCC008000;
    volatile unsigned int *w = (volatile unsigned int *)0xCC008000;
    unsigned int i;
    unsigned int code_1;
    unsigned int code_2;
    unsigned int code_3;

    for (i = 0; i < 2; i++) {
        p[7] |= 0x40000000;
        *b = 8;
        code_1 = 0x80 | n++;
        *b = (unsigned char)code_1;
        p[15] |= 0x80000000;

        *w = p[15];
        p[8] |= 0x40000000;
        p[16] |= 0x80000000;
        *b = 8;
        *b = (unsigned char)(code_1 = 0x80 | n++);

        code_2 = 0x80 | n++;
        *w = p[16];
        p[9] |= 0x40000000;
        p[17] |= 0x80000000;
        *b = 8;
        *b = (unsigned char)code_2;

        code_3 = 0x80 | n++;
        *w = p[17];
        p[10] |= 0x40000000;
        p[18] |= 0x80000000;
        *b = 8;
        *b = (unsigned char)code_3;
        *w = p[18];
        p += 4;
    }

    *b = 0x10;
    *w = 0x1000;
    *b = 0x10;
    *w = 0x3F;
    *w = 0x1012;
    *b = 0x61;
    *w = 1;
    *w = 0x5800000F;
}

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
void *GXInit(void *arg0, unsigned int arg1) {
    static int shutdownFuncRegistered = 0;
    unsigned int hid;
    unsigned int *p;
    unsigned int *q;
    int i;
    extern s32 __GXVersion;
    extern unsigned int * const __GXData;
    OSRegisterVersion(__GXVersion);
    {
        unsigned int *gx = __GXData;
        ((unsigned char *)gx)[0x5F8] = 0;
        ((unsigned char *)gx)[0x5F9] = 1;
        ((unsigned char *)gx)[0x5FA] = 1;
        gx[0x5E4/4] = 0;
        gx[0x5E8/4] = 0;
    }
    GXSetMisc(1, 0);
    __cpReg = (unsigned short *)0xCC000000;
    __piReg = (unsigned int *)0xCC003000;
    __peReg = (unsigned short *)0xCC001000;
    __memReg = (unsigned int *)0xCC004000;
    __GXFifoInit();
    GXInitFifoBase(&FifoObj_8037BA40, arg0, arg1);
    GXSetCPUFifo(&FifoObj_8037BA40);
    GXSetGPFifo((unsigned int *)&FifoObj_8037BA40);
    if (shutdownFuncRegistered == 0) {
        OSRegisterShutdownFunction(&GXShutdownFuncInfo_803036D0);
        shutdownFuncRegistered = 1;
    }
    __GXPEInit();
    hid = PPCMfhid2();
    PPCMtwpar(0x0C008000);
    PPCMthid2(hid | 0x40000000);
    p = *(unsigned int * volatile *)&__GXData;
    p[0x254/4] = 0;
    p[0x174/4] = __rlwimi(0xFF, 0x0F, 24, 0, 7);
    q = p;
    p[0x7C/4] = __rlwimi(0, 0x22, 24, 0, 7);
    {
        unsigned int n = 0;
        unsigned int v = 0xC0;
        for (i = 0; i < 8; i++) {
            unsigned int idx = n >> 1;
            unsigned int *r27 = (unsigned int *)((unsigned char *)p + ((n << 1) & 0xFFFFFFFC));
            unsigned int n2 = n + 1;
            unsigned int a = idx + 0xF6;
            unsigned int b = idx + 0x28;
            unsigned int off2 = (n2 << 1) & 0xFFFFFFFC;
            unsigned int idx2 = n2 >> 1;
            unsigned int *r27b;
            unsigned int r4, r11, r10;
            q[0x180/4] = 0;
            q[0x1C0/4] = 0;
            n = n2 + 1;
            r27[0x150/4] = 0;
            q[0x5A4/4] = 0xFF;
            q[0x180/4] = __rlwimi(q[0x180/4], v, 24, 0, 7);
            r11 = v + 3;
            r10 = v + 2;
            q[0x1C0/4] = __rlwimi(q[0x1C0/4], v + 1, 24, 0, 7);
            r27[0x200/4] = __rlwimi(r27[0x200/4], a, 24, 0, 7);
            r27[0x150/4] = __rlwimi(r27[0x150/4], b, 24, 0, 7);
            r27b = (unsigned int *)((unsigned char *)p + off2);
            q[0x184/4] = 0;
            q[0x1C4/4] = 0;
            r27b[0x150/4] = 0;
            q[0x5A8/4] = 0xFF;
            r4 = __rlwimi(q[0x184/4], r10, 24, 0, 7);
            v = r10 + 2;
            q[0x184/4] = r4;
            q[0x1C4/4] = __rlwimi(q[0x1C4/4], r11, 24, 0, 7);
            q += 2;
            r27b[0x200/4] = __rlwimi(r27b[0x200/4], idx2 + 0xF6, 24, 0, 7);
            r27b[0x150/4] = __rlwimi(r27b[0x150/4], idx2 + 0x28, 24, 0, 7);
        }
    }
    {
        unsigned int *gx2 = __GXData;
        gx2[0x170/4] = __rlwimi(0, 0x27, 24, 0, 7);
        {
            unsigned int *r3 = p;
            unsigned int val = 0x30;
            unsigned int ctr = 2;
            do {
                unsigned int val2, val3, val4;
                r3[0x108/4] = __rlwimi(0, val, 24, 0, 7);
                val2 = val + 2;
                r3[0x128/4] = __rlwimi(0, val + 1, 24, 0, 7);
                r3[0x10C/4] = __rlwimi(0, val2, 24, 0, 7);
                val3 = val2 + 2;
                r3[0x12C/4] = __rlwimi(0, val + 3, 24, 0, 7);
                r3[0x110/4] = __rlwimi(0, val3, 24, 0, 7);
                val4 = val3 + 2;
                r3[0x130/4] = __rlwimi(0, val2 + 3, 24, 0, 7);
                r3[0x114/4] = __rlwimi(0, val4, 24, 0, 7);
                val = val4 + 2;
                r3[0x134/4] = __rlwimi(0, val3 + 3, 24, 0, 7);
                r3 += 4;
            } while (--ctr != 0);
        }
        p = *(unsigned int * volatile *)&__GXData;
        p[0x148/4] = __rlwimi(p[0x148/4], 0x20, 24, 0, 7);
        p[0x14C/4] = __rlwimi(p[0x14C/4], 0x21, 24, 0, 7);
        p[0x220/4] = __rlwimi(p[0x220/4], 0x41, 24, 0, 7);
        p[0x224/4] = __rlwimi(p[0x224/4], 0x42, 24, 0, 7);
        p[0x228/4] = __rlwimi(p[0x228/4], 0x40, 24, 0, 7);
        p[0x22C/4] = __rlwimi(p[0x22C/4], 0x43, 24, 0, 7);
        p[0x24C/4] &= 0xFFFFFE7F;
        ((float *)p)[0x560/4] = 16777215.0f;
        ((float *)p)[0x55C/4] = 0.0f;
        p[0x5FC/4] = 0;
        ((unsigned char *)p)[0x5FB] = 0;
        {
            unsigned int tmp = *(unsigned int *)0x800000F8 / 500;
            __GXFlushTextureState();
            *(volatile unsigned char *)0xCC008000 = 0x61;
            *(volatile unsigned int *)0xCC008000 = ((tmp >> 11) | 0x69000400);
            __GXFlushTextureState();
            *(volatile unsigned char *)0xCC008000 = 0x61;
            *(volatile unsigned int *)0xCC008000 = ((tmp / 4224) | 0x46000200);
        }
        __GXInitRevisionBits();
        {
            unsigned char *r29 = (unsigned char *)p + 0x258;
            unsigned char *r27b = (unsigned char *)p + 0x2D8;
            unsigned char *r30 = (unsigned char *)p + 0x358;
            u32 *tbl = GXTexRegionAddrTable_80303610;
            unsigned int n = 0;
            do {
                GXInitTexCacheRegion(r29, 0, tbl[0], 0, tbl[8], 0);
                GXInitTexCacheRegion(r27b, 0, tbl[16], 0, tbl[24], 0);
                GXInitTexCacheRegion(r30, 1, tbl[32], 0, tbl[40], 0);
                n++;
                r29 += 0x10; r27b += 0x10; r30 += 0x10; tbl += 1;
            } while (n < 8);
        }
        {
            unsigned char *base = (unsigned char *)gx2 + 0x3D8;
            unsigned int addr = 0xC0000;
            unsigned int n = 0;
            do {
                GXInitTlutRegion((unsigned int *)base, addr, 0x10);
                n++;
                base += 0x10; addr += 0x2000;
            } while (n < 16);
        }
        {
            unsigned int addr = 0xE0000;
            unsigned int n = 0;
            do {
                GXInitTlutRegion((unsigned int *)((unsigned char *)gx2 + 0x3D8 + (n+16)*0x10), addr, 0x40);
                n++;
                addr += 0x8000;
            } while (n < 4);
        }
        __cpReg[3] = 0;
        gx2[0x5F4/4] &= 0xFFFFFF0F;
        *(volatile unsigned char *)0xCC008000 = 8;
        *(volatile unsigned char *)0xCC008000 = 0x20;
        *(volatile unsigned int *)0xCC008000 = gx2[0x5F4/4];
        *(volatile unsigned char *)0xCC008000 = 0x10;
        *(volatile unsigned int *)0xCC008000 = 0x1006;
        *(volatile unsigned int *)0xCC008000 = 0;
        *(volatile unsigned char *)0xCC008000 = 0x61;
        *(volatile unsigned int *)0xCC008000 = 0x23000000;
        *(volatile unsigned char *)0xCC008000 = 0x61;
        *(volatile unsigned int *)0xCC008000 = 0x24000000;
        *(volatile unsigned char *)0xCC008000 = 0x61;
        *(volatile unsigned int *)0xCC008000 = 0x67000000;
        __GXSetIndirectMask(0);
        __GXSetTmemConfig(2);
        __GXInitGX();
        return &FifoObj_8037BA40;
    }
}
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
void __GXInitGX(void) {
    typedef struct {
        u32 unk0;
        u16 fbWidth;
        u16 efbHeight;
        u16 xfbHeight;
        u16 viXOrigin;
        u16 viYOrigin;
        u16 viWidth;
        s32 viHeight;
        u16 unk12;
        u16 unk14;
        u16 unk16;
        u8 fieldMode;
        u8 filter;
        u8 samples[24];
        u8 vfilter[7];
    } RenderMode;
    GXColor clearColor;
    GXColor matColor;
    GXColor copyColor;
    u32 ambBlack4;
    u32 matTmp4;
    u32 ambBlack5;
    u32 matTmp5;
    GXColor fogColor;
    RenderMode *mode;
    unsigned char *base;
    int tv;
    register u32 i;
    f32 mtx[3][4];
    unsigned int texObj[8];

    base = lbl_803034A0;
    clearColor.r = lbl_80560B24; clearColor.g = lbl_80560B25;
    clearColor.b = lbl_80560B26; clearColor.a = lbl_80560B27;
    matColor.r = lbl_80560B28; matColor.g = lbl_80560B29;
    matColor.b = lbl_80560B2A; matColor.a = lbl_80560B2B;
    tv = VIGetTvFormat();
    switch (tv) {
    case 0: mode = (RenderMode *)lbl_803038D8; break;
    case 1: mode = (RenderMode *)lbl_8030398C; break;
    case 5: mode = (RenderMode *)lbl_803039C8; break;
    case 2: mode = (RenderMode *)lbl_80303950; break;
    default: mode = (RenderMode *)lbl_803038D8; break;
    }
    copyColor = clearColor;
    GXSetCopyClear((unsigned char *)&copyColor, 0xFFFFFF);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 5, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(2, 1, 6, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(3, 1, 7, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(4, 1, 8, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(5, 1, 9, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(6, 1, 10, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(7, 1, 11, 0x3C, 0, 0x7D);
    GXSetNumTexGens(1);
    GXClearVtxDesc();
    GXInvalidateVtxCache();
    for (i = 9; i <= 0x18; i++) GXSetArray(i, (unsigned int)*(u32 * volatile *)&__GXData, 0);
    for (i = 0; i < 8; i++) GXSetVtxAttrFmtv(i, (const GXVtxAttrFmtList *)&base[0x80]);
    GXSetLineWidth(6, 0);
    GXSetPointSize(6, 0);
    GXEnableTexOffsets(0, 0, 0);
    GXEnableTexOffsets(1, 0, 0);
    GXEnableTexOffsets(2, 0, 0);
    GXEnableTexOffsets(3, 0, 0);
    GXEnableTexOffsets(4, 0, 0);
    GXEnableTexOffsets(5, 0, 0);
    GXEnableTexOffsets(6, 0, 0);
    GXEnableTexOffsets(7, 0, 0);
    mtx[0][0]=lbl_80560B2C; mtx[0][1]=0.0f; mtx[0][2]=0.0f; mtx[0][3]=0.0f;
    mtx[1][0]=0.0f; mtx[1][1]=lbl_80560B2C; mtx[1][2]=0.0f; mtx[1][3]=0.0f;
    mtx[2][0]=0.0f; mtx[2][1]=0.0f; mtx[2][2]=lbl_80560B2C; mtx[2][3]=0.0f;
    GXLoadPosMtxImm(mtx, 0);
    GXLoadNrmMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    GXLoadTexMtxImm((const f32 *)mtx, 0x3C, 0);
    GXLoadTexMtxImm((const f32 *)mtx, 0x7D, 0);
    GXSetViewport(0.0f, 0.0f, (f32)mode->fbWidth, (f32)mode->xfbHeight, 0.0f, 1.0f);
    GXSetProjectionv((float *)&base[0x150]);
    GXSetCoPlanar(0);
    GXSetCullMode(2);
    GXSetClipMode(0);
    GXSetScissor(0, 0, mode->fbWidth, mode->efbHeight);
    GXSetScissorBoxOffset(0, 0);
    GXSetNumChans(0);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    ambBlack4 = 0;
    GXSetChanAmbColor_Internal(4, &ambBlack4);
    matTmp4 = *(u32 *)&matColor;
    GXSetChanMatColor_Internal(4, &matTmp4);
    GXSetChanCtrl(5, 0, 0, 1, 0, 0, 2);
    ambBlack5 = 0;
    GXSetChanAmbColor_Internal(5, &ambBlack5);
    matTmp5 = *(u32 *)&matColor;
    GXSetChanMatColor_Internal(5, &matTmp5);
    GXInvalidateTexAll();
    GXSetTexRegionCallback((void *)__GXDefaultTexRegionCallback);
    GXSetTlutRegionCallback((void *)__GXDefaultTlutRegionCallback);
    GXInitTexObj(texObj, &base[0x60], 4, 4, 3, 0, 0, 0);
    GXLoadTexObj(texObj, 0);
    GXLoadTexObj(texObj, 1);
    GXLoadTexObj(texObj, 2);
    GXLoadTexObj(texObj, 3);
    GXLoadTexObj(texObj, 4);
    GXLoadTexObj(texObj, 5);
    GXLoadTexObj(texObj, 6);
    GXLoadTexObj(texObj, 7);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOrder(1, 1, 1, 4);
    GXSetTevOrder(2, 2, 2, 4);
    GXSetTevOrder(3, 3, 3, 4);
    GXSetTevOrder(4, 4, 4, 4);
    GXSetTevOrder(5, 5, 5, 4);
    GXSetTevOrder(6, 6, 6, 4);
    GXSetTevOrder(7, 7, 7, 4);
    GXSetTevOrder(8, 0xFF, 0xFF, 0xFF);
    GXSetTevOrder(9, 0xFF, 0xFF, 0xFF);
    GXSetTevOrder(10, 0xFF, 0xFF, 0xFF);
    GXSetTevOrder(11, 0xFF, 0xFF, 0xFF);
    GXSetTevOrder(12, 0xFF, 0xFF, 0xFF);
    GXSetTevOrder(13, 0xFF, 0xFF, 0xFF);
    GXSetTevOrder(14, 0xFF, 0xFF, 0xFF);
    GXSetTevOrder(15, 0xFF, 0xFF, 0xFF);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 3);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZTexture(0, 0x11, 0);
    for (i = 0; i < 16; i++) { GXSetTevKColorSel(i, 6); GXSetTevKAlphaSel(i, 0); GXSetTevSwapMode(i, 0, 0); }
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetTevSwapModeTable(1, 0, 0, 0, 3);
    GXSetTevSwapModeTable(2, 1, 1, 1, 3);
    GXSetTevSwapModeTable(3, 2, 2, 2, 3);
    for (i = 0; i < 16; i++) GXSetTevDirect(i);
    GXSetNumIndStages(0);
    GXSetIndTexCoordScale(0, 0, 0);
    GXSetIndTexCoordScale(1, 0, 0);
    GXSetIndTexCoordScale(2, 0, 0);
    GXSetIndTexCoordScale(3, 0, 0);
    *(u32 *)&fogColor = 0;
    GXSetFog(0, fogColor, 0.0f, lbl_80560B2C, lbl_80560B30, lbl_80560B2C);
    GXSetFogRangeAdj(0, 0, 0);
    GXSetBlendMode(0, 4, 5, 0);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
    GXSetZMode(1, 3, 1);
    GXSetZCompLoc(1);
    GXSetDither(1);
    GXSetDstAlpha(0, 0);
    GXSetPixelFmt(0, 0);
    GXSetFieldMask(1, 1);
    if (2 * mode->xfbHeight == mode->viHeight)
        GXSetFieldMode(mode->fieldMode, 1);
    else
        GXSetFieldMode(mode->fieldMode, 0);
    GXSetDispCopySrc(0, 0, mode->fbWidth, mode->efbHeight);
    GXSetDispCopyDst(mode->fbWidth, mode->efbHeight);
    GXSetDispCopyYScale((f32)mode->xfbHeight / (f32)mode->efbHeight);
    GXSetCopyClamp(3);
    GXSetCopyFilter(mode->filter, mode->samples, 1, mode->vfilter);
    GXSetDispCopyGamma(0);
    GXSetDispCopyFrame2Field(0);
    GXClearBoundingBox();
    GXInitLightAttnK(1);
    GXGetPointSize(1);
    GXInitLightDistAttn(0);
    GXInitLightAttnA(0, 0, 1, 0xF);
    GXGetCullMode(7, 0);
    GXGetLineWidth(1);
    GXInitLightSpot(0, 0);
    GXGetLightPos(1, 7, 1);
    GXSetGPMetric(0x23, 0x16);
    GXClearGPMetric();
}

/* Handle CP (command-processor) FIFO interrupts: resume the GX thread when the
 * FIFO drains past the high watermark, suspend it at the low watermark, and run
 * the break-point callback when a break/overflow condition is signalled. */
void GXCPInterruptHandler(short intr, void *ctx) {
    #define GX_DATA_CP_ENABLE   2   /* GXData.cpEnable: CP interrupt enables (written to CP_CONTROL) */
    #define GX_DATA_CP_STATUS   3   /* GXData.cpStatus: status latched from CP_STATUS */
    #define GX_DATA_CP_CLR      4   /* GXData.cpClr: value written to CP_CLEAR_STATUS */
    #define CP_ENABLE_HI_WM     3   /* high-watermark interrupt enable bit */
    #define CP_ENABLE_LO_WM     2   /* low-watermark interrupt enable bit */
    #define CP_ENABLE_OVF       5   /* overflow / break interrupt enable bit */
    #define CP_STATUS_HI_WM     1   /* high-watermark reached bit in CP status */
    #define CP_STATUS_OVF       4   /* overflow / break bit in CP status */
    #define GxFifoSuspend       lbl_8055D958    /* __GXFifoSuspend */
    #define GxFifoBreakThread   lbl_8055D95C    /* __GXFifoBreakPtr */
    #define BreakPtCallback     lbl_8055D954    /* set by GXSetBreakPtCallback */

    unsigned char tempContext[0x2c8];
    unsigned int *gxData = __GXData;
    unsigned int *cpClr;
    gxData[GX_DATA_CP_STATUS] = *__cpReg;
    if (((gxData[GX_DATA_CP_ENABLE] >> CP_ENABLE_HI_WM) & 1) &&
        ((gxData[GX_DATA_CP_STATUS] >> CP_STATUS_HI_WM) & 1)) {
        OSResumeThread(GxFifoBreakThread);
        GxFifoSuspend = 0;
        cpClr = GXD;
        cpClr[GX_DATA_CP_CLR] |= 3;
        *(volatile unsigned short *)((char *)__cpReg + 4) = cpClr[GX_DATA_CP_CLR];
        gxData[GX_DATA_CP_ENABLE] = (gxData[GX_DATA_CP_ENABLE] | 4) & ~8;
        *(volatile unsigned short *)((char *)__cpReg + 2) = gxData[GX_DATA_CP_ENABLE];
    }
    if (((gxData[GX_DATA_CP_ENABLE] >> CP_ENABLE_LO_WM) & 1) && (gxData[GX_DATA_CP_STATUS] & 1)) {
        lbl_8055D94C = (char *)lbl_8055D94C + 1;
        cpClr = GXD;
        {
            union { unsigned int word; struct { unsigned int high:28; unsigned int overflow:1; unsigned int underflow:1; unsigned int low:2; } bits; } control;
            control.word = gxData[GX_DATA_CP_ENABLE];
            control.bits.underflow = 0;
            control.bits.overflow = 1;
            gxData[GX_DATA_CP_ENABLE] = control.word;
        }
        *(volatile unsigned short *)((char *)__cpReg + 2) = gxData[GX_DATA_CP_ENABLE];
        cpClr[GX_DATA_CP_CLR] = (cpClr[GX_DATA_CP_CLR] | 1) & ~2;
        *(volatile unsigned short *)((char *)__cpReg + 4) = cpClr[GX_DATA_CP_CLR];
        GxFifoSuspend = 1;
        OSSuspendThread(GxFifoBreakThread);
    }
    if (((gxData[GX_DATA_CP_ENABLE] >> CP_ENABLE_OVF) & 1) &&
        ((gxData[GX_DATA_CP_STATUS] >> CP_STATUS_OVF) & 1)) {
        gxData[GX_DATA_CP_ENABLE] &= ~0x20;
        *(volatile unsigned short *)((char *)__cpReg + 2) = gxData[GX_DATA_CP_ENABLE];
        if (BreakPtCallback != 0) {
            OSClearContext(tempContext);
            OSSetCurrentContext(tempContext);
            ((void (*)(void))BreakPtCallback)();
            OSClearContext(tempContext);
            OSSetCurrentContext(ctx);
        }
    }

    #undef GX_DATA_CP_ENABLE
    #undef GX_DATA_CP_STATUS
    #undef GX_DATA_CP_CLR
    #undef CP_ENABLE_HI_WM
    #undef CP_ENABLE_LO_WM
    #undef CP_ENABLE_OVF
    #undef CP_STATUS_HI_WM
    #undef CP_STATUS_OVF
    #undef GxFifoSuspend
    #undef GxFifoBreakThread
    #undef BreakPtCallback
}

void GXInitFifoBase(void *fifoObj, void *base, u32 size) {
    /* Initialize a GX FIFO object's base/top pointers, watermarks, and read/write state. */
    struct Fifo {
        u8 *base;
        u8 *top;
        u32 size;
        u32 hi;
        u32 lo;
        void *rd;
        void *wr;
        s32 count;
    };
    struct Fifo *fifo = (struct Fifo *)fifoObj;
    s32 hiWatermark = (s32)size - 0x4000;
    s32 topPtr = (s32)((u32)base + size) - 4;
    s32 loWatermark = (size >> 1) & 0x7FFFFFE0;
    s32 zero = 0;

    fifo->base = (u8 *)base;
    fifo->top = (u8 *)topPtr;
    fifo->size = size;
    fifo->count = zero;
    fifo->hi = hiWatermark;
    fifo->lo = loWatermark;
    OSDisableInterrupts();
    fifo->rd = base;
    fifo->wr = base;
    fifo->count = zero;
    if (fifo->count < 0) {
        fifo->count = fifo->size;
    }
    OSRestoreInterrupts();
}

extern unsigned char lbl_8037C0C0[0x24];
extern void OSReport(void *, ...);
extern char lbl_803036E0[];
extern char lbl_803036F8[];
int CPGPLinkCheck(void) {
    int error = 0;
    unsigned int first;
    unsigned int second;
    int diff1;
    int diff2;

    if (lbl_8055D948 == 0 || (unsigned char)lbl_8055D949 == 0) {
        return 0;
    }
    second = *(unsigned int *)lbl_8037C0C0;
    first = *(unsigned int *)lbl_8037C0E4;
    if (first == second) {
        error = 1;
    }
    second = *(unsigned int *)(lbl_8037C0C0 + 4);
    first = *(unsigned int *)(lbl_8037C0E4 + 4);
    if (first == second) {
        error++;
    }
    if ((unsigned int)error == 2) {
        return 1;
    }
    diff1 = (int)*(unsigned int *)(lbl_8037C0E4 + 4) -
            (int)*(unsigned int *)lbl_8037C0C0;
    diff2 = (int)*(unsigned int *)(lbl_8037C0C0 + 4) -
            (int)*(unsigned int *)lbl_8037C0E4;
    error = 0;
    if ((diff1 > 0 && diff2 > 0) || (diff1 < 0 && diff2 < 0)) {
        error = 1;
    }
    if (error != 0) {
        OSReport(lbl_803036E0);
        OSReport(lbl_803036F8, *(unsigned int *)lbl_8037C0C0,
                 *(unsigned int *)(lbl_8037C0C0 + 4));
    }
    return 0;
}

#pragma use_lmw_stmw off
void GXSetCPUFifo(void *fifoObj) {
    /* RVL SDK GXFifo.c: install the CPU (read) FIFO, or clear it when fifoObj
     * is NULL.  Programs the PI FIFO registers and CP status for the
     * linked/unlinked CPU-GP FIFO case, all under an interrupt lock.
     * (lbl_ names kept: rename_symbol is unavailable for game symbols.)
     *   CpuFifo      lbl_8037C0E4  __Fifo      CPU -> GX read FIFO object
     *   CpuFifoBusy  lbl_8055D948  __FifoBusy  CPU FIFO installed flag
     *   FifoLinked   lbl_8055D960              CPU/GP FIFOs share a buffer
     */
    #define CpuFifo      lbl_8037C0E4
    #define CpuFifoBusy  lbl_8055D948
    #define FifoLinked   lbl_8055D960

    union {
        unsigned int word;
        struct {
            unsigned int pad0 : 3;
            unsigned int payload : 24;
            unsigned int pad1 : 5;
        } bits;
    } piWord;
    GXFifoObjInternal *newFifo;
    GXFifoObjInternal *cpuFifo;
    struct { GXFifoObjInternal *ptr; } tail;
    int intState;
    unsigned int *gxData;
    struct { unsigned int value; } temp;
    unsigned int *gxDataElse;

    intState = OSDisableInterrupts();
    if (fifoObj == 0) {
        CpuFifoBusy = 0;
        FifoLinked = 0;
        ((unsigned char *)CpuFifo)[0x22] = 0;
        ((unsigned char *)CpuFifo)[0x21] = 0;
        ((void (*)(int))OSRestoreInterrupts)(intState);
        return;
    }

    newFifo = (GXFifoObjInternal *)fifoObj;
    cpuFifo = (GXFifoObjInternal *)CpuFifo;
    *cpuFifo = *newFifo;
    CpuFifoBusy = 1;
    ((unsigned char *)cpuFifo)[0x21] = 1;

    if ((CPGPLinkCheck() & 0xFF) != 0) {
        FifoLinked = 1;
        ((unsigned char *)cpuFifo)[0x22] = 1;
        __piReg[3] = (*(unsigned int *)CpuFifo) & 0x3FFFFFFFu;
        __piReg[4] = (unsigned int)cpuFifo->top & 0x3FFFFFFFu;
        piWord.word = 0;
        piWord.bits.payload = (unsigned int)cpuFifo->wrPtr >> 5;
        __piReg[5] = piWord.word;

        gxData = __GXData;
        temp.value = gxData[4] | 3u;
        gxData[4] = temp.value;
        __cpReg[2] = (unsigned short)temp.value;
        temp.value = (gxData[2] | 4u) & 0xFFFFFFF7u;
        gxData[2] = temp.value;
        __cpReg[1] = (unsigned short)temp.value;
        temp.value = gxData[2] | 0x10u;
        gxData[2] = temp.value;
        __cpReg[1] = (unsigned short)temp.value;
    } else {
        ((unsigned char *)cpuFifo)[0x22] = 0;
        if ((unsigned char)FifoLinked != 0) {
            gxData = __GXData;
            temp.value = gxData[2] & 0xFFFFFFEFu;
            gxData[2] = temp.value;
            __cpReg[1] = (unsigned short)temp.value;
            FifoLinked = 0;
        }
        gxDataElse = __GXData;
        temp.value = gxDataElse[2] & 0xFFFFFFF3u;
        gxDataElse[2] = temp.value;
        __cpReg[1] = (unsigned short)temp.value;

        tail.ptr = (GXFifoObjInternal *)CpuFifo;
        __piReg[3] = (*(unsigned int *)CpuFifo) & 0x3FFFFFFFu;
        __piReg[4] = (unsigned int)tail.ptr->top & 0x3FFFFFFFu;
        piWord.word = 0;
        piWord.bits.payload = (unsigned int)tail.ptr->wrPtr >> 5;
        __piReg[5] = piWord.word;
    }
    PPCSync();
    ((void (*)(int))OSRestoreInterrupts)(intState);

    #undef CpuFifo
    #undef CpuFifoBusy
    #undef FifoLinked
}
typedef struct GPFifoCopy {
    unsigned int w0, w1, w2, w3, w4, w5, w6, w7, w8;
} GPFifoCopy;
#pragma push
#pragma opt_pointer_aliasing on
void GXSetGPFifo(unsigned int *fifo)
{
  unsigned int a;
  unsigned int b;
  unsigned int tmp;
    unsigned int __repair_tmp_1;
  int intStatus;
  intStatus = OSDisableInterrupts();
  tmp = __GXData[2];
  tmp = tmp & 0xFFFFFFFEu;
  __GXData[2] = tmp;
  __cpReg[1] = tmp;
  __repair_tmp_1 = __GXData[2] & 0xFFFFFFF3u;
  __GXData[2] = __repair_tmp_1;
  __cpReg[1] = __repair_tmp_1;
  if (fifo == 0)
  {
    lbl_8055D949 = 0;
    lbl_8055D960 = 0;
    __repair_tmp_1 = __GXData[2] & 0xFFFFFFEFu;
    __GXData[2] = __repair_tmp_1;
    __cpReg[1] = __repair_tmp_1;
    ((unsigned char *) lbl_8037C0C0)[0x21] = 0;
    ((unsigned char *) lbl_8037C0C0)[0x22] = 0;
    ((void (*)(int)) OSRestoreInterrupts)(intStatus);
    return;
  }
  if (__repair_tmp_1)
  {
    a = fifo[0];
    b = fifo[1];
    ((unsigned int *) lbl_8037C0C0)[0] = a;
    ((unsigned int *) lbl_8037C0C0)[1] = b;
    b = fifo[2];
    a = fifo[3];
    ((unsigned int *) lbl_8037C0C0)[2] = b;
    ((unsigned int *) lbl_8037C0C0)[3] = a;
    b = fifo[4];
    a = fifo[5];
    ((unsigned int *) lbl_8037C0C0)[4] = b;
    ((unsigned int *) lbl_8037C0C0)[5] = a;
    b = fifo[6];
    a = fifo[7];
    ((unsigned int *) lbl_8037C0C0)[6] = b;
    ((unsigned int *) lbl_8037C0C0)[7] = a;
    ((unsigned int *) lbl_8037C0C0)[8] = fifo[8];
    lbl_8055D949 = 1;
    ((unsigned char *) lbl_8037C0C0)[0x22] = 1;
    __cpReg[0x20 / 2] = ((unsigned int *) lbl_8037C0C0)[0];
    __cpReg[0x24 / 2] = ((unsigned int *) lbl_8037C0C0)[1];
    __cpReg[0x30 / 2] = ((unsigned int *) lbl_8037C0C0)[7];
    __cpReg[0x34 / 2] = ((unsigned int *) lbl_8037C0C0)[6];
    __cpReg[0x38 / 2] = ((unsigned int *) lbl_8037C0C0)[5];
    __cpReg[0x28 / 2] = ((unsigned int *) lbl_8037C0C0)[3];
    __cpReg[0x2C / 2] = ((unsigned int *) lbl_8037C0C0)[4];
    __cpReg[0x22 / 2] = (((unsigned int *) lbl_8037C0C0)[0] >> 16) & 0x3FFF;
    __cpReg[0x26 / 2] = (((unsigned int *) lbl_8037C0C0)[1] >> 16) & 0x3FFF;
    __cpReg[0x32 / 2] = ((int) ((unsigned int *) lbl_8037C0C0)[7]) >> 16;
    __cpReg[0x36 / 2] = (((unsigned int *) lbl_8037C0C0)[6] >> 16) & 0x3FFF;
    __cpReg[0x3A / 2] = (((unsigned int *) lbl_8037C0C0)[5] >> 16) & 0x3FFF;
    __cpReg[0x2A / 2] = ((unsigned int *) lbl_8037C0C0)[3] >> 16;
    __cpReg[0x2E / 2] = ((unsigned int *) lbl_8037C0C0)[4] >> 16;
    PPCSync();
  }
  else
  {
    a = fifo[0];
    b = fifo[1];
    ((unsigned int *) lbl_8037C0C0)[0] = a;
    ((unsigned int *) lbl_8037C0C0)[1] = b;
    b = fifo[2];
    a = fifo[3];
    ((unsigned int *) lbl_8037C0C0)[2] = b;
    ((unsigned int *) lbl_8037C0C0)[3] = a;
    b = fifo[4];
    a = fifo[5];
    ((unsigned int *) lbl_8037C0C0)[4] = b;
    ((unsigned int *) lbl_8037C0C0)[5] = a;
    b = fifo[6];
    a = fifo[7];
    ((unsigned int *) lbl_8037C0C0)[6] = b;
    ((unsigned int *) lbl_8037C0C0)[7] = a;
    ((unsigned int *) lbl_8037C0C0)[8] = fifo[8];
    lbl_8055D949 = 1;
    ((unsigned char *) lbl_8037C0C0)[0x22] = 1;
    __cpReg[0x20 / 2] = ((unsigned int *) lbl_8037C0C0)[0];
    __cpReg[0x24 / 2] = ((unsigned int *) lbl_8037C0C0)[1];
    __cpReg[0x30 / 2] = ((unsigned int *) lbl_8037C0C0)[7];
    __cpReg[0x34 / 2] = ((unsigned int *) lbl_8037C0C0)[6];
    __cpReg[0x38 / 2] = ((unsigned int *) lbl_8037C0C0)[5];
    __cpReg[0x28 / 2] = ((unsigned int *) lbl_8037C0C0)[3];
    __cpReg[0x2C / 2] = ((unsigned int *) lbl_8037C0C0)[4];
    __cpReg[0x22 / 2] = (((unsigned int *) lbl_8037C0C0)[0] >> 16) & 0x3FFF;
    __cpReg[0x26 / 2] = (((unsigned int *) lbl_8037C0C0)[1] >> 16) & 0x3FFF;
    __cpReg[0x32 / 2] = ((int) ((unsigned int *) lbl_8037C0C0)[7]) >> 16;
    __cpReg[0x36 / 2] = (((unsigned int *) lbl_8037C0C0)[6] >> 16) & 0x3FFF;
    __cpReg[0x3A / 2] = (((unsigned int *) lbl_8037C0C0)[5] >> 16) & 0x3FFF;
    __cpReg[0x2A / 2] = ((unsigned int *) lbl_8037C0C0)[3] >> 16;
    __cpReg[0x2E / 2] = ((unsigned int *) lbl_8037C0C0)[4] >> 16;
    PPCSync();
  }
  if ((CPGPLinkCheck() & 0xFF) != 0)
  {
    lbl_8055D960 = 1;
    ((unsigned char *) lbl_8037C0C0)[0x21] = 1;
    __repair_tmp_1 = (__GXData[2] | 4u) & 0xFFFFFFF7u;
    __GXData[2] = __repair_tmp_1;
    __cpReg[1] = __repair_tmp_1;
    __repair_tmp_1 = __GXData[2] | 0x10u;
    __GXData[2] = __repair_tmp_1;
    __cpReg[1] = __repair_tmp_1;
  }
  else
  {
    lbl_8055D960 = 0;
    ((unsigned char *) lbl_8037C0C0)[0x21] = 0;
    __repair_tmp_1 = __GXData[2] & 0xFFFFFFF3u;
    __GXData[2] = __repair_tmp_1;
    do
    {
      __cpReg[1] = __repair_tmp_1; __repair_tmp_1 = __GXData[2] & 0xFFFFFFEFu;
    }
    while (0 != 0U);
    __GXData[2] = __repair_tmp_1;
    __cpReg[1] = __repair_tmp_1;
  }
  tmp = __GXData[2] & 0xFFFFFFFDu;
  __cpReg[1] = tmp & 0xFFFFFFDFu;
  __cpReg[1] = __GXData[2];
  tmp = __GXData[4] | 3u;
  __GXData[4] = tmp;
  __cpReg[2] = tmp;
  tmp = __GXData[2] | 1u;
  __GXData[2] = tmp;
  __cpReg[1] = tmp;
  ((void (*)(int)) OSRestoreInterrupts)(intStatus);
}
#pragma pop
void __GXSaveFifo(void) {
    register int level;
    register GXFifoObjInternal *fifo;
    register unsigned int *pi;
    register u8 hasCPUFifo;
    register u16 *cp;
    register u32 reg;
    level = OSDisableInterrupts();
    hasCPUFifo = lbl_8055D948;
    if (hasCPUFifo) {
        pi = __piReg;
        fifo = (GXFifoObjInternal *)lbl_8037C0E4;
        reg = pi[5];
        fifo->wrap = (u8)((reg >> 29) & 1);
        fifo->wrPtr = (void *)((reg & 0x1FFFFFE0) + 0x80000000);
    }
    if (*(u8 *)&lbl_8055D949 != 0) {
        cp = (u16 *)__cpReg;
        fifo = (GXFifoObjInternal *)lbl_8037C0C0;
        fifo->rdPtr = (void *)((((u32)cp[0x3A / 2] << 16) | cp[0x38 / 2]) + 0x80000000);
        fifo->count = ((u32)cp[0x32 / 2] << 16) | cp[0x30 / 2];
    }
    if (*(u8 *)&lbl_8055D960 != 0) {
        (*(GXFifoObjInternal *)lbl_8037C0E4).rdPtr = (*(GXFifoObjInternal *)lbl_8037C0C0).rdPtr;
        (*(GXFifoObjInternal *)lbl_8037C0E4).count = (*(GXFifoObjInternal *)lbl_8037C0C0).count;
        (*(GXFifoObjInternal *)lbl_8037C0C0).wrPtr = (*(GXFifoObjInternal *)lbl_8037C0E4).wrPtr;
        (*(GXFifoObjInternal *)lbl_8037C0C0).wrap = (*(GXFifoObjInternal *)lbl_8037C0E4).wrap;
    } else if (hasCPUFifo) {
        int count = (char *)(*(GXFifoObjInternal *)lbl_8037C0E4).wrPtr - (char *)(*(GXFifoObjInternal *)lbl_8037C0E4).rdPtr;
        (*(GXFifoObjInternal *)lbl_8037C0E4).count = count;
        if (0 > count) {
            (*(GXFifoObjInternal *)lbl_8037C0E4).count = count + (*(GXFifoObjInternal *)lbl_8037C0E4).size;
        }
    }
    ((void (*)(int))OSRestoreInterrupts)(level);
}

#pragma dont_inline on
/* Returns lbl_8055D949 (GpFifoReady / __FifoIdle): nonzero once the graphics
 * processor's FIFO has gone idle and is ready for more commands. */
char __GXIsGPFifoReady(void) {
    return lbl_8055D949;
}
#pragma dont_inline reset

/* Reads the graphics processor status register into the overrun/underrun/idle/breakpoint flags. */
void GXGetGPStatus(char *overhi, char *underlow, char *readIdle, char *cmdIdle, char *brkpt) {
    unsigned int *gxData = __GXData;
    unsigned short *cp = __cpReg;
    unsigned int status = *cp;
    gxData[3] = status;
    *overhi = status & 1;
    *underlow = (gxData[3] >> 1) & 1;
    *readIdle = (gxData[3] >> 2) & 1;
    *cmdIdle = (gxData[3] >> 3) & 1;
    *brkpt = (gxData[3] >> 4) & 1;
}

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
/* Copy the current CPU FIFO object state into `fifo`; returns 0 if GX is not initialized. */
int GXGetCPUFifo(void *fifo) {
    struct Pair {
        unsigned int first;
        unsigned int second;
    };
    if (!lbl_8055D948) {
        return 0;
    }
    GXGetVtxDesc();
    __GXSaveFifo();
    {
        struct Pair *src = (struct Pair *)lbl_8037C0E4;
        struct Pair *dst = (struct Pair *)fifo;

        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        ((unsigned int *)dst)[8] = ((unsigned int *)src)[8];
    }
    return 1;
}
#pragma dont_inline reset

/* Return the CPU FIFO's current read and write pointers through rdPtr/wrPtr. */
void GXGetFifoPtrs(const void *fifo, void **rdPtr, void **wrPtr) {
    const struct {
        char pad[0x14];
        void *rdPtr;
        void *wrPtr;
    } *realFifo = fifo;
    *rdPtr = realFifo->rdPtr;
    *wrPtr = realFifo->wrPtr;
}

/* Return the base address of the graphics FIFO described by fifo. */
int GXGetFifoBase(void *fifo) {
    return *(int *)fifo;
}

/* Return the configured size of the graphics FIFO's base buffer. */
int GXGetFifoSize(void *fifo) {
    return ((int *)fifo)[2];
}

#pragma dont_inline on
/* Return the current number of bytes queued in the graphics FIFO. */
int GXGetFifoCount(void *fifo) {
    return ((int *)fifo)[0x1C / 4];
}
#pragma dont_inline reset

#pragma dont_inline on
/* Return the graphics FIFO's wrap flag byte at offset 0x20. */
unsigned char GXGetFifoWrap(void *fifo) { return *(unsigned char *)((char *)fifo + 0x20); }
#pragma dont_inline reset

/* Sets the GX breakpoint callback and returns the previous callback. */
unsigned int GXSetBreakPtCallback(unsigned int callback) {
    extern void OSRestoreInterrupts(void);
    unsigned int previousCallback = lbl_8055D954;
    OSDisableInterrupts();
    lbl_8055D954 = callback;
    OSRestoreInterrupts();
    return previousCallback;
}

// Enable breakpoint for trace capture at the given address
void GXEnableBreakPt(u32 address) {
    s32 interruptState = OSDisableInterrupts();
    s32 value;
    s32 cleared;
    u32 addressField;
    unsigned char *gxData;

    gxData = (unsigned char *)__GXData;
    addressField = (address >> 16) & 0x3FFF;
    value = *(u32 *)(gxData + 8);
    cleared = __rlwinm(value, 0, 0, 30);
    *(u32 *)(gxData + 8) = cleared;
    *(volatile s16 *)((u8 *)__cpReg + 2) = (s16)cleared;
    *(volatile s16 *)((u8 *)__cpReg + 0x3C) = (s16)address;
    *(volatile s16 *)((u8 *)__cpReg + 0x3E) = (s16)addressField;

    value = *(u32 *)(gxData + 8);
    value = __rlwinm(value, 0, 31, 29);
    cleared = __rlwinm(value, 0, 27, 25);
    *(u32 *)(gxData + 8) = cleared;
    *(volatile s16 *)((u8 *)__cpReg + 2) = (s16)cleared;

    value = *(u32 *)(gxData + 8) | 0x22;
    *(u32 *)(gxData + 8) = value;
    *(volatile s16 *)((u8 *)__cpReg + 2) = (s16)value;

    lbl_8055D950 = address;
    value = *(u32 *)(gxData + 8) | 1;
    *(u32 *)(gxData + 8) = value;
    *(volatile s16 *)((u8 *)__cpReg + 2) = (s16)value;

    ((void (*)(s32))OSRestoreInterrupts)(interruptState);
}

/* Disable the GX breakpoint and clear its saved address while interrupts are disabled. */
void GXDisableBreakPt(void) {
    int savedInterruptState;
    unsigned int cpStatus;
    unsigned int clearedCpStatus;
    unsigned int *gxData;
    savedInterruptState = OSDisableInterrupts();
    gxData = __GXData;
    cpStatus = gxData[2];
    cpStatus = __rlwinm(cpStatus, 0, 31, 29);
    clearedCpStatus = __rlwinm(cpStatus, 0, 27, 25);
    gxData[2] = clearedCpStatus;
    *(unsigned short *)((char *)__cpReg + 2) = (unsigned short)clearedCpStatus;
    lbl_8055D950 = 0;
    ((void (*)(int))OSRestoreInterrupts)(savedInterruptState);
}

extern GXFifoIntrHandler __OSSetInterruptHandler(int, GXFifoIntrHandler);
extern unsigned int __OSUnmaskInterrupts(unsigned int);
/* RVL SDK GXFifo.c __GXFifoInit(), called from GXInit: hooks the CP (FIFO)
 * interrupt onto GXCPInterruptHandler and unmasks it, remembers the thread GX
 * runs on so the break-point handler can wake or suspend it, and clears the
 * CPU (read) and GP (write) FIFO objects along with their busy/ready flags. */
void __GXFifoInit(void) {
    /* revolution/OS/OSInterrupt.h, not included by this file */
    #define OS_INTR_PI_CP       0x11
    #define OS_INTR_MASK(intr)  (1 << (31 - (intr)))
    #define GX_FIFO_OBJ_SIZE    0x24                            /* sizeof(GXFifoObjInternal) */
    #define CpuFifo             lbl_8037C0E4                    /* __Fifo:  CPU -> GX read FIFO */
    #define GpFifo              lbl_8037C0C0                    /* __Fifo1: GX write FIFO */
    #define CpuFifoBusy         lbl_8055D948                    /* __FifoBusy */
    #define GpFifoReady         lbl_8055D949                    /* __FifoIdle */
    #define GxFifoSuspend       lbl_8055D958                    /* __GXFifoSuspend */
    #define GxFifoBreakThread   lbl_8055D95C                    /* __GXFifoBreakPtr */

    __OSSetInterruptHandler(OS_INTR_PI_CP, (GXFifoIntrHandler)GXCPInterruptHandler);
    __OSUnmaskInterrupts(OS_INTR_MASK(OS_INTR_PI_CP));
    GxFifoBreakThread = OSGetCurrentThread();
    GxFifoSuspend = 0;
    memset(CpuFifo, 0, GX_FIFO_OBJ_SIZE);
    memset(GpFifo, 0, GX_FIFO_OBJ_SIZE);
    CpuFifoBusy = 0;
    GpFifoReady = 0;

    #undef OS_INTR_PI_CP
    #undef OS_INTR_MASK
    #undef GX_FIFO_OBJ_SIZE
    #undef CpuFifo
    #undef GpFifo
    #undef CpuFifoBusy
    #undef GpFifoReady
    #undef GxFifoSuspend
    #undef GxFifoBreakThread
}

/* RVL SDK GXFifo.c __GXCleanGPFifo(): reclaim the GP write FIFO after the GP
 * has drained it.  With interrupts disabled, reprogram the CP read pointers
 * from the GP FIFO object, sync, and when the CPU/GP FIFOs are linked copy its
 * pointers into the CPU FIFO and re-aim the PI write pointer.  Finally clear
 * the breakpoint address and mark the GP FIFO ready for reuse. */
void __GXCleanGPFifo(void) {
    #define GpFifoReady   lbl_8055D949                 /* __FifoIdle: GP FIFO drained */
    #define GpFifo        lbl_8037C0C0                 /* __Fifo1: GX write FIFO object */
    #define CpuFifo       lbl_8037C0E4                 /* __Fifo: CPU read FIFO object */
    #define FifoLinked    lbl_8055D960                 /* CPU/GP FIFOs share a buffer */
    #define GXBreakPtAddr lbl_8055D950                 /* saved GX breakpoint address */

    int zero;
    unsigned int *gpFifo;
    unsigned int *gxData;
    int intStatus;
    unsigned int tmp;
    unsigned int maskResult;
    unsigned int *gxDataReload;
    if ((unsigned char)GpFifoReady == 0) {
        return;
    }
    intStatus = OSDisableInterrupts();
    zero = 0;
    gxData = __GXData;
    gpFifo = (unsigned int *)GpFifo;
    gxData[2] &= ~1u;
    __cpReg[1] = (unsigned short)gxData[2];
    gxData[2] &= 0xFFFFFFF3u;
    __cpReg[1] = (unsigned short)gxData[2];
    gpFifo[7] = zero;
    gpFifo[5] = gpFifo[6];
    __cpReg[0x30 / 2] = (unsigned short)zero;
    __cpReg[0x34 / 2] = (unsigned short)gpFifo[6];
    __cpReg[0x38 / 2] = (unsigned short)gpFifo[5];
    __cpReg[0x32 / 2] = (unsigned short)((int)gpFifo[7] >> 16);
    __cpReg[0x36 / 2] = (unsigned short)((gpFifo[6] >> 16) & 0x3FFF);
    __cpReg[0x3A / 2] = (unsigned short)((gpFifo[5] >> 16) & 0x3FFF);
    PPCSync();
    if ((unsigned char)FifoLinked != 0) {
        unsigned int *cpuFifo = (unsigned int *)CpuFifo;
        cpuFifo[5] = gpFifo[5];
        cpuFifo[6] = gpFifo[6];
        cpuFifo[7] = gpFifo[7];
        zero = __rlwimi(zero, gpFifo[6], 0, 3, 26);
        __piReg[5] = zero;
        tmp = (gxData[2] | 4u) & 0xFFFFFFF7u;
        gxData[2] = tmp;
        __cpReg[1] = (unsigned short)tmp;
        tmp = gxData[2] | 0x10u;
        gxData[2] = tmp;
        __cpReg[1] = (unsigned short)tmp;
    }
    tmp = gxData[2] & ~2u;
    maskResult = tmp & ~0x20u;
    gxData[2] = maskResult;
    __cpReg[1] = (unsigned short)maskResult;
    GXBreakPtAddr = 0;
    gxDataReload = *(unsigned int * volatile *)&__GXData;
    tmp = gxDataReload[4] | 3u;
    gxDataReload[4] = tmp;
    __cpReg[2] = (unsigned short)tmp;
    tmp = gxData[2] | 1u;
    gxData[2] = tmp;
    __cpReg[1] = (unsigned short)tmp;
    ((void (*)(int))OSRestoreInterrupts)(intStatus);

    #undef GpFifoReady
    #undef GpFifo
    #undef CpuFifo
    #undef FifoLinked
    #undef GXBreakPtAddr
}

extern void *lbl_8055D94C;
/** @brief Get the thread currently attached to the GX context (NULL if none). */
void* GXGetCurrentGXThread(void) {
#define currentGXThread lbl_8055D94C
    return currentGXThread;
#undef currentGXThread
}

/* Detach the current GX thread: return its previous value, then clear the global slot. */
void *GXInitVtxDescList(void) {
#define currentGXThread lbl_8055D94C
    void *previousThread = currentGXThread;
    currentGXThread = 0;
    return previousThread;
#undef currentGXThread
}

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

// Sets how one vertex attribute reaches the geometry pipeline: its GXAttrType is
// written into the vcdLo/vcdHi vertex descriptor. attr is a GXAttr (the dispatch
// below is an unsigned compare, so it stays a plain u32). GX_VA_NRM and GX_VA_NBT
// are the two post-transform normal groups: enabling one only remembers its type
// and turns the other off, and the descriptor's normal field is rewritten from
// that at the end. Finally the descriptor is marked dirty so __GXSetDirtyState
// resends it before the next draw.
void GXSetVtxDesc(unsigned int attr, unsigned int type) {
    switch (attr) {
    case GX_VA_PNMTXIDX:
        gxdata->vcdLo = GX_BITSET(gxdata->vcdLo, VCD_PNMTXIDX_FIELD, 1, type);
        break;
    case GX_VA_TEX0MTXIDX:
        gxdata->vcdLo = GX_BITSET(gxdata->vcdLo, VCD_TEX0MTXIDX_FIELD, 1, type);
        break;
    case GX_VA_TEX1MTXIDX:
        gxdata->vcdLo = GX_BITSET(gxdata->vcdLo, VCD_TEX1MTXIDX_FIELD, 1, type);
        break;
    case GX_VA_TEX2MTXIDX:
        gxdata->vcdLo = GX_BITSET(gxdata->vcdLo, VCD_TEX2MTXIDX_FIELD, 1, type);
        break;
    case GX_VA_TEX3MTXIDX:
        gxdata->vcdLo = GX_BITSET(gxdata->vcdLo, VCD_TEX3MTXIDX_FIELD, 1, type);
        break;
    case GX_VA_TEX4MTXIDX:
        gxdata->vcdLo = GX_BITSET(gxdata->vcdLo, VCD_TEX4MTXIDX_FIELD, 1, type);
        break;
    case GX_VA_TEX5MTXIDX:
        gxdata->vcdLo = GX_BITSET(gxdata->vcdLo, VCD_TEX5MTXIDX_FIELD, 1, type);
        break;
    case GX_VA_TEX6MTXIDX:
        gxdata->vcdLo = GX_BITSET(gxdata->vcdLo, VCD_TEX6MTXIDX_FIELD, 1, type);
        break;
    case GX_VA_TEX7MTXIDX:
        gxdata->vcdLo = GX_BITSET(gxdata->vcdLo, VCD_TEX7MTXIDX_FIELD, 1, type);
        break;
    case GX_VA_POS:
        gxdata->vcdLo = GX_BITSET(gxdata->vcdLo, VCD_POS_FIELD, 2, type);
        break;
    case GX_VA_NRM:
        if (type != GX_NONE) {
            gxdata->normal = TRUE;
            // GX_VA_NRM and GX_VA_NBT should not be enabled at the same time
            gxdata->binormal = FALSE;
            gxdata->normalType = type;
        } else {
            gxdata->normal = FALSE;
        }
        break;
    case GX_VA_NBT:
        if (type != GX_NONE) {
            gxdata->binormal = TRUE;
            // GX_VA_NRM and GX_VA_NBT should not be enabled at the same time
            gxdata->normal = FALSE;
            gxdata->normalType = type;
        } else {
            gxdata->binormal = FALSE;
        }
        break;
    case GX_VA_CLR0:
        gxdata->vcdLo = GX_BITSET(gxdata->vcdLo, VCD_CLR0_FIELD, 2, type);
        break;
    case GX_VA_CLR1:
        gxdata->vcdLo = GX_BITSET(gxdata->vcdLo, VCD_CLR1_FIELD, 2, type);
        break;
    case GX_VA_TEX0:
        gxdata->vcdHi = GX_BITSET(gxdata->vcdHi, VCD_TC0_FIELD, 2, type);
        break;
    case GX_VA_TEX1:
        gxdata->vcdHi = GX_BITSET(gxdata->vcdHi, VCD_TC1_FIELD, 2, type);
        break;
    case GX_VA_TEX2:
        gxdata->vcdHi = GX_BITSET(gxdata->vcdHi, VCD_TC2_FIELD, 2, type);
        break;
    case GX_VA_TEX3:
        gxdata->vcdHi = GX_BITSET(gxdata->vcdHi, VCD_TC3_FIELD, 2, type);
        break;
    case GX_VA_TEX4:
        gxdata->vcdHi = GX_BITSET(gxdata->vcdHi, VCD_TC4_FIELD, 2, type);
        break;
    case GX_VA_TEX5:
        gxdata->vcdHi = GX_BITSET(gxdata->vcdHi, VCD_TC5_FIELD, 2, type);
        break;
    case GX_VA_TEX6:
        gxdata->vcdHi = GX_BITSET(gxdata->vcdHi, VCD_TC6_FIELD, 2, type);
        break;
    case GX_VA_TEX7:
        gxdata->vcdHi = GX_BITSET(gxdata->vcdHi, VCD_TC7_FIELD, 2, type);
        break;
    case GX_LIGHT_ARRAY: // vertex light indices: nothing to describe
        break;
    }

    if (gxdata->normal || gxdata->binormal) {
        gxdata->vcdLo = GX_BITSET(gxdata->vcdLo, VCD_NRM_FIELD, 2, gxdata->normalType);
    } else {
        gxdata->vcdLo &= 0xFFFFE7FF; // clear the normal field
    }

    gxdata->dirtyState |= DIRTY_VCD;
}

/* Walk a GX_VA_NULL-terminated vertex descriptor list and update GX vtx-desc
 * (VCD lo/hi), normal/binormal flags, and direct/normal-type fields in __GXData.
 * Marks VCD dirty when done. */
void GXSetVtxDescv(unsigned int *list) {
    unsigned int *gxData = __GXData;
    while ((int)list[0] != 0xff) {
        unsigned int attr = *(volatile unsigned int *)list;
        unsigned int type = *(volatile unsigned int *)(list + 1);
        switch (attr) {
        case 0: gxData[5] = __rlwimi(gxData[5],type,0,31,31); break;
        case 1: gxData[5] = __rlwimi(gxData[5],type,1,30,30); break;
        case 2: gxData[5] = __rlwimi(gxData[5],type,2,29,29); break;
        case 3: gxData[5] = __rlwimi(gxData[5],type,3,28,28); break;
        case 4: gxData[5] = __rlwimi(gxData[5],type,4,27,27); break;
        case 5: gxData[5] = __rlwimi(gxData[5],type,5,26,26); break;
        case 6: gxData[5] = __rlwimi(gxData[5],type,6,25,25); break;
        case 7: gxData[5] = __rlwimi(gxData[5],type,7,24,24); break;
        case 8: gxData[5] = __rlwimi(gxData[5],type,8,23,23); break;
        case 9: gxData[5] = __rlwimi(gxData[5],type,9,21,22); break;
        case 10:
            if (type) { ((u8 *)gxData)[0x524]=1; ((u8 *)gxData)[0x525]=0; gxData[0x520/4]=type; }
            else ((u8 *)gxData)[0x524]=0;
            break;
        case 25:
            if (type) { ((u8 *)gxData)[0x525]=1; ((u8 *)gxData)[0x524]=0; gxData[0x520/4]=type; }
            else ((u8 *)gxData)[0x525]=0;
            break;
        case 11: gxData[5] = __rlwimi(gxData[5],type,13,17,18); break;
        case 12: gxData[5] = __rlwimi(gxData[5],type,15,15,16); break;
        case 13: gxData[6] = __rlwimi(gxData[6],type,0,30,31); break;
        case 14: gxData[6] = __rlwimi(gxData[6],type,2,28,29); break;
        case 15: gxData[6] = __rlwimi(gxData[6],type,4,26,27); break;
        case 16: gxData[6] = __rlwimi(gxData[6],type,6,24,25); break;
        case 17: gxData[6] = __rlwimi(gxData[6],type,8,22,23); break;
        case 18: gxData[6] = __rlwimi(gxData[6],type,10,20,21); break;
        case 19: gxData[6] = __rlwimi(gxData[6],type,12,18,19); break;
        case 20: gxData[6] = __rlwimi(gxData[6],type,14,16,17); break;
        }
        list += 2;
    }
    if (((u8 *)gxData)[0x524] || ((u8 *)gxData)[0x525])
        gxData[5] = __rlwimi(gxData[5], gxData[0x520/4], 11, 19, 20);
    else gxData[5] &= 0xffffe7ff;
    gxData[0x5fc/4] |= 8;
}

void __GXSetVCD(void)
{
  unsigned int count;
  unsigned int value;
  unsigned int compCount;
  unsigned int vatPart;
  unsigned int vatCount;
  
  unsigned int sizeCount;
  unsigned int sizePart;
  unsigned int countPart;
  volatile unsigned char *fifo8 = (volatile unsigned char *) 0xCC008000;
  volatile unsigned int *fifo32 = (volatile unsigned int *) 0xCC008000;
  unsigned int *data = __GXData;
  *fifo8 = 8;
  *fifo8 = 0x50;
  *fifo32 = data[0x14 / 4];
  *fifo8 = (0, 8);
  *fifo8 = 0x60;
  *fifo32 = data[0x18 / 4];
  if ((*(((unsigned char *) data) + 0x525)) != 0)
  {
    count = 2;
  }
  else
  {
    unsigned int flag = *(((unsigned char *) data) + 0x524);
    count = ((unsigned int) ((-((int) flag)) | ((int) flag))) >> 31;
  }
  compCount = (data[0x14 / 4] >> 13) & 0xF;
  vatPart = __cntlzw(compCount);
  compCount = data[0x18 / 4] & 0xFFFF;
  *fifo8 = 0x10;
  vatPart = 0x21u - vatPart;
  sizeCount = __cntlzw(compCount);
  sizeCount = 0x21u - sizeCount;
  vatCount = vatPart >> 1;
  sizePart = (sizeCount << 3) & 0xFFFFFFF0u;
  *fifo32 = 0x1008;
  value = ((vatCount & 0xFFFFu) | sizePart) | (countPart = count << 2);
  *fifo32 = value;
  *((unsigned short *) (((char *) data) + 2)) = 1;
}

extern unsigned char lbl_80558E38;
extern unsigned char lbl_80558E3C;
extern unsigned char lbl_80558E40;
void __GXCalculateVLim(void) {
    register unsigned int *gx = __GXData;
    register unsigned int flags;
    register int extra;
    register unsigned char *table;
    register unsigned int vtx;
    register int sum;
    int tableValue;

    if (*(unsigned short *)((char *)gx + 4) == 0) return;

    flags = gx[0x14 / 4];
    extra = gx[0x1C / 4];
    table = &lbl_80558E40;

    sum = flags & 1;
    sum += (flags >> 1) & 1;
    sum = sum + ((flags >> 2) & 1);
    sum += (flags >> 3) & 1;
    sum += (flags >> 4) & 1;
    vtx = gx[0x18 / 4];
    tableValue = table[(flags >> 11) & 3];
    sum += (flags >> 5) & 1;
    sum += (flags >> 6) & 1;
    sum += (flags >> 7) & 1;

    sum = (((flags >> 8) & 1)) + (sum);
    sum += table[(flags >> 9) & 3];
    sum += tableValue * (((extra >> 9) & 1) == 1 ? 3 : 1);

    table = &lbl_80558E38;
    do { sum += table[(flags >> 13) & 3];
    sum += table[(flags >> 15) & 3];

    table = &lbl_80558E3C;
    sum += table[(vtx >> 0) & 3];
    sum += table[(vtx >> 2) & 3];
    sum += table[(vtx >> 4) & 3];
    sum += table[(vtx >> 6) & 3];
    sum += table[(vtx >> 8) & 3];
    sum += table[(vtx >> 10) & 3];
    sum += table[(vtx >> 12) & 3]; } while (0);
    sum += table[(vtx >> 14) & 3];

    *(unsigned short *)((char *)gx + 6) = sum;
}

void GXClearVtxDesc(void) {
    /* Clear the vertex descriptor and the normal/binormal enables, then flag VCD dirty. */
    unsigned int *data = __GXData;
    unsigned int zero = 0;
    unsigned int value = 1;
    unsigned int field = __rlwimi(0, value, 9, 21, 22);
    GXVtxDescData *desc = (GXVtxDescData *)data;
    desc->vcdLo = field;
    desc->vcdHi = zero;
    desc->normal = zero;
    desc->binormal = zero;
    desc->dirtyState |= DIRTY_VCD;
}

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

/* Configure a vertex attribute format entry (VAT A/B/C) for the given GX vertex format and mark it dirty. */
void GXSetVtxAttrFmt(unsigned int vtxfmt, unsigned int attr, int compCnt,
                     unsigned int compType, unsigned int frac)
{
    unsigned int *vatBase = (unsigned int *)((unsigned char *)__GXData + (vtxfmt << 2));
    unsigned int *vatA = &vatBase[0x1C / 4];
    unsigned int *vatB = &vatBase[0x3C / 4];
    unsigned int *vatC = &vatBase[0x5C / 4];

    switch (attr) {
    case 9:
        *vatA = __rlwimi(*vatA, compCnt, 0, 31, 31);
        *vatA = __rlwimi(*vatA, compType, 1, 28, 30);
        *vatA = __rlwimi(*vatA, frac, 4, 23, 27);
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
        *vatA = __rlwimi(*vatA, frac, 25, 2, 6);
        break;
    case 14:
        *vatB = __rlwimi(*vatB, compCnt, 0, 31, 31);
        *vatB = __rlwimi(*vatB, compType, 1, 28, 30);
        *vatB = __rlwimi(*vatB, frac, 4, 23, 27);
        break;
    case 15:
        *vatB = __rlwimi(*vatB, compCnt, 9, 22, 22);
        *vatB = __rlwimi(*vatB, compType, 10, 19, 21);
        *vatB = __rlwimi(*vatB, frac, 13, 14, 18);
        break;
    case 16:
        *vatB = __rlwimi(*vatB, compCnt, 18, 13, 13);
        *vatB = __rlwimi(*vatB, compType, 19, 10, 12);
        *vatB = __rlwimi(*vatB, frac, 22, 5, 9);
        break;
    case 17:
        *vatB = __rlwimi(*vatB, compCnt, 27, 4, 4);
        *vatB = __rlwimi(*vatB, compType, 28, 1, 3);
        *vatC = __rlwimi(*vatC, frac, 0, 27, 31);
        break;
    case 18:
        *vatC = __rlwimi(*vatC, compCnt, 5, 26, 26);
        *vatC = __rlwimi(*vatC, compType, 6, 23, 25);
        *vatC = __rlwimi(*vatC, frac, 9, 18, 22);
        break;
    case 19:
        *vatC = __rlwimi(*vatC, compCnt, 14, 17, 17);
        *vatC = __rlwimi(*vatC, compType, 15, 14, 16);
        *vatC = __rlwimi(*vatC, frac, 18, 9, 13);
        break;
    case 20:
        *vatC = __rlwimi(*vatC, compCnt, 23, 8, 8);
        *vatC = __rlwimi(*vatC, compType, 24, 5, 7);
        *vatC = __rlwimi(*vatC, frac, 27, 0, 4);
        break;
    }

    __GXData[0x5FC / 4] |= 0x10;
    *((unsigned char *)__GXData + 0x5FB) |= (unsigned char)(1 << (vtxfmt & 0xFF));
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

/* Fill the vertex attribute table (VAT A/B/C) words for one vertex format from a
 * null-terminated attribute list, then mark the format dirty. */
void GXSetVtxAttrFmtv(s16 vtxfmt, const GXVtxAttrFmtList *list) {
    unsigned int *vatBase = (unsigned int *)((unsigned char *)__GXData + (vtxfmt << 2));
    unsigned int *vatA = &vatBase[0x1C / 4];
    unsigned int *vatB = &vatBase[0x3C / 4];
    unsigned int *vatC = &vatBase[0x5C / 4];

    for (; list->attr != 0xFF; list++) {
        int attr = *(volatile int *)&list->attr;
        unsigned char shift = list->shift;
        int compCnt;
        int compType;
        compType = list->compType;
        compCnt = list->compCnt;

        // attr: 9=POS, 10/25=NRM/NBT, 11=CLR0, 12=CLR1, 13..20=TEX0..7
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

    __GXData[0x5FC / 4] |= GXD_VAT;
    *((unsigned char *)__GXData + 0x5FB) |= (unsigned char)(1 << (vtxfmt & 0xFF));
}
// Push the vertex attribute table (VAT) to the command processor: every vertex
// format whose bit is set in GXData's dirty byte gets its three VAT group
// registers reloaded through the FIFO, and the dirty byte is cleared.
void __GXSetVAT(void) {
    unsigned int *ptr;
    unsigned int *data;
    unsigned int i;
    unsigned int mask;

    data = __GXData;
    ptr = data; // walks one word per format: format i's word is ptr[off / 4]
    i = 0;
    mask = GX_VAT_DIRTY(data);
    do {
        if (mask & 1) {
            GX_CP_LOAD_REG(GX_CP_REG_VAT_GROUP0 | i, GX_VAT_WORD(ptr, 0x1C)); // vatA[i]
            GX_CP_LOAD_REG(GX_CP_REG_VAT_GROUP1 | i, GX_VAT_WORD(ptr, 0x3C)); // vatB[i]
            GX_CP_LOAD_REG(GX_CP_REG_VAT_GROUP2 | i, GX_VAT_WORD(ptr, 0x5C)); // vatC[i]
        }
        mask >>= 1;
        ptr++;
        i++;
    } while (mask);
    WGPIPE.c = GX_FIFO_CMD_NOOP;
    GX_VAT_DIRTY(data) = 0;
}

void GXSetArray(s32 attr, unsigned int base, unsigned int stride) {
    s32 attrIndex;
    s32 arrayIndex;
    /* Point a vertex attribute's array at a base address and stride via the CP registers in the FIFO. */
    attrIndex = attr;
    if (attrIndex == 0x19) {
        attrIndex = 0xA;
    }
    arrayIndex = attrIndex - 0x9;
    *(volatile unsigned char *)0xCC008000 = 8;
    *(volatile unsigned char *)0xCC008000 = arrayIndex | 0xA0;
    *(volatile unsigned int *)0xCC008000 = base & 0x3FFFFFFF;
    *(volatile unsigned char *)0xCC008000 = 8;
    *(volatile unsigned char *)0xCC008000 = arrayIndex | 0xB0;
    *(volatile unsigned int *)0xCC008000 = stride;
}

void GXInvalidateVtxCache(void) {
    #define GX_CP_CMD_INVALIDATE_VTX_CACHE 0x48
    /* Invalidate the GP's cached vertex data by writing the CP invalidate command to the write-gather FIFO. */
    *(volatile unsigned char *)0xCC008000 = GX_CP_CMD_INVALIDATE_VTX_CACHE;
    #undef GX_CP_CMD_INVALIDATE_VTX_CACHE
}

/* Configure texture coordinate generation parameters for the given GX tex coord. */
void GXSetTexCoordGen2(unsigned int coord, int func, unsigned int srcParam, unsigned int mtx, unsigned int normalize, int postmtx) {
    typedef union {
        u32 val;
        struct { u32 p : 20; u32 n : 6; u32 q : 6; } s6;
        struct { u32 p : 14; u32 n : 6; u32 q : 12; } s12;
        struct { u32 p : 8; u32 n : 6; u32 q : 18; } s18;
        struct { u32 p : 2; u32 n : 6; u32 q : 24; } s24;
        struct { u32 p : 26; u32 n : 6; } s0;
    } NrmVal;
    typedef union {
        u32 val;
        struct { u32 pad : 30; u32 one : 1; u32 zero : 1; } f;
    } Bit1;
    u32 tgSrc;
    u32 projection;
    u32 reg;

    reg = 0;
    projection = 0;
    tgSrc = 5;
    switch (srcParam) {
    case 0: tgSrc = 0; projection = 1; break;
    case 1: tgSrc = 1; projection = 1; break;
    case 2: tgSrc = 3; projection = 1; break;
    case 3: tgSrc = 4; projection = 1; break;
    case 19: tgSrc = 2; break;
    case 20: tgSrc = 2; break;
    case 4: tgSrc = 5; break;
    case 5: tgSrc = 6; break;
    case 6: tgSrc = 7; break;
    case 7: tgSrc = 8; break;
    case 8: tgSrc = 9; break;
    case 9: tgSrc = 10; break;
    case 10: tgSrc = 11; break;
    case 11: tgSrc = 12; break;
    default: break;
    }

    switch (func) {
    case 1:
        reg = __rlwimi(reg, projection, 2, 29, 29);
        reg = __rlwimi(reg, tgSrc, 7, 20, 24);
        break;
    case 0:
        {
            Bit1 t;
            t.val = 0;
            t.f.one = 1;
            reg = t.val;
        }
        reg = __rlwimi(reg, projection, 2, 29, 29);
        reg = __rlwimi(reg, tgSrc, 7, 20, 24);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        reg = __rlwimi(reg, projection, 2, 29, 29);
        reg = __rlwimi(reg, 1, 4, 25, 27);
        reg = __rlwimi(reg, tgSrc, 7, 20, 24);
        reg = __rlwimi(reg, srcParam - 0xC, 12, 17, 19);
        reg = __rlwimi(reg, func - 2, 15, 14, 16);
        break;
    case 10:
        reg = __rlwimi(reg, projection, 2, 29, 29);
        if ((int)srcParam == 0x13)
            reg = __rlwimi(reg, 2, 4, 25, 27);
        else
            reg = __rlwimi(reg, 3, 4, 25, 27);
        reg = __rlwimi(reg, 2, 7, 20, 24);
        break;
    default:
        break;
    }

    *(u32 *)((char *)__GXData + coord * 4 + 0xC8) = reg;
    __GXData[0x5FC / 4] |= 0x10000 << coord;
    {
        u32 postMtxReg = __rlwimi(0, postmtx - 0x40, 0, 26, 31);
        postMtxReg = __rlwimi(postMtxReg, normalize & 1, 8, 23, 23);
        *(u32 *)((char *)__GXData + coord * 4 + 0xE8) = postMtxReg;
    }

    switch (coord) {
    case 0: ((NrmVal *)&__GXData[0x80/4])->s6.n = mtx; break;
    case 1: ((NrmVal *)&__GXData[0x80/4])->s12.n = mtx; break;
    case 2: ((NrmVal *)&__GXData[0x80/4])->s18.n = mtx; break;
    case 3: ((NrmVal *)&__GXData[0x80/4])->s24.n = mtx; break;
    case 4: ((NrmVal *)&__GXData[0x84/4])->s0.n = mtx; break;
    case 5: ((NrmVal *)&__GXData[0x84/4])->s6.n = mtx; break;
    case 6: ((NrmVal *)&__GXData[0x84/4])->s12.n = mtx; break;
    default: ((NrmVal *)&__GXData[0x84/4])->s18.n = mtx; break;
    }
    __GXData[0x5FC / 4] |= 0x4000000;
}

/* Set the number of texture generators (texture-coordinate transforms) and flag
 * the corresponding GP state bits dirty. */
void GXSetNumTexGens(unsigned int nTexGens) {
    union {
        unsigned int reg;
        struct {
            unsigned int pad : 28;
            unsigned int texGens : 4;
        } fields;
    } tex;

    union {
        unsigned int reg;
        struct {
            unsigned int pad0 : 6;
            unsigned int upper : 1;
            unsigned int pad1 : 22;
            unsigned int lower : 1;
            unsigned int pad2 : 2;
        } fields;
    } flags;

    tex.reg = __GXData[0x254 / 4];
    tex.fields.texGens = nTexGens;
    __GXData[0x254 / 4] = tex.reg;

    flags.reg = __GXData[0x5FC / 4];
    flags.fields.upper = 1;
    flags.fields.lower = 1;
    __GXData[0x5FC / 4] = flags.reg;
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
/* RealName: GXAbortFrame (RVL SDK GXMisc.c) -- the name this unit was given is
 * the SDK's vertex-format getter, which lives in GXAttr.c.
 *
 * Wait for the GP read pointer to hold still for 8 ticks (the command FIFO has
 * drained and the Graphics processor is idle), then pulse the PI frame-abort
 * register to kill the frame in flight.  __GXShutdown() runs this right after
 * marking the GX FIFO live; the longer sibling below is the same wait followed
 * by the FIFO cleanup. */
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
    lbl_8055D970 = 0;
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
    lbl_8055D970 = 0;
    ((void (*)(s32))OSRestoreInterrupts)(state1);
    {
        s32 state2 = OSDisableInterrupts();
        while (lbl_8055D970 == 0) {
            OSSleepThread(&lbl_8055D968);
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
extern unsigned int lbl_8055D968;
extern unsigned char lbl_8055D970;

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
    unsigned int previousIndex = lbl_8055D974;

    OSDisableInterrupts();
    lbl_8055D974 = lightObjIndex;
    OSRestoreInterrupts();
    return previousIndex;
}

/* PE token interrupt handler: acknowledge PE reg bit, set pending flag, run the
 * registered callback on a temporary OSContext if present, then wake waiters. */
void GXSetChanAmbColor(short intr, void *ctx) {
    char local[0x2D0];

    __peReg[5] |= 8;
    lbl_8055D970 = 1;
    if (lbl_8055D974 != 0) {
        OSClearContext(local);
        OSSetCurrentContext(local);
        ((void (*)(void))lbl_8055D974)();
        OSClearContext(local);
        OSSetCurrentContext(ctx);
    }
    OSWakeupThread(&lbl_8055D968);
}

void __GXPEInit(void) {
    /* Install PE token/done interrupt handlers, initialize their wait queue,
       and enable the PE-related OS interrupts and PE control bits. */
    __OSSetInterruptHandler(0x12, (GXPEIntrHandler)GXInitSpecularDir);
    __OSSetInterruptHandler(0x13, (GXPEIntrHandler)GXSetChanAmbColor);
    OSInitThreadQueue(&lbl_8055D968);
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

void GXBegin(s32 prim, unsigned char vtxfmt, unsigned short nverts)
{
  unsigned int *data = __GXData;
  unsigned int *dim;
  unsigned int new_var2[2];
  unsigned int i;
  unsigned short width;
  volatile unsigned short *new_var;
  if (data[0x5FC / 4] != 0)
  {
    __GXSetDirtyState();
  }
  if (data[0] == 0)
  {
    dim = *((unsigned int * volatile *) (&__GXData));
    width = *((unsigned short *) (((char *) dim) + 4));
    new_var2[0] = *((unsigned short *) (((char *) dim) + 6));
    *((volatile unsigned char *) 0xCC008000) = 0x98;
    new_var = (volatile unsigned short *) 0xCC008000;
    new_var2[1] = ((unsigned int) width) * new_var2[0];
    *new_var = *((volatile unsigned short *) (((char *) dim) + 4));
    for (i = 0; i < new_var2[1]; i += 4)
    {
      *((volatile unsigned int *) 0xCC008000) = 0;
    }

    *((unsigned short *) (((char *) data) + 2)) = 1;
  }
  *((volatile unsigned char *) 0xCC008000) = vtxfmt | prim;
  *((volatile unsigned short *) 0xCC008000) = nverts;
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
 * and the working render-mode copy that render-mode selection builds - and the fields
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

void GXSetDispCopySrc(s32 left, s32 top, s32 width, s32 height) {
    /* Set the source rectangle for a display copy: upper-left corner (left,top) and
     * size (width,height), packed into the two GX display-copy source commands. */
    union {
        u32 value;
        struct {
            unsigned int tag : 8;
            unsigned int reserved : 4;
            unsigned int y : 10;
            unsigned int x : 10;
        } bits;
    } src, dst;
    unsigned int *data = __GXData;

    src.value = 0;
    dst.value = 0;
    src.bits.x = left;
    src.bits.y = top;
    src.bits.tag = 0x49;
    dst.bits.x = width - 1;
    dst.bits.y = height - 1;
    dst.bits.tag = 0x4A;
    data[0x230 / 4] = src.value;
    data[0x234 / 4] = dst.value;
}

void GXSetTexCopySrc(s32 x, s32 y, s32 width, s32 height) {
    /* Set the source rectangle for a texture copy: upper-left corner (x,y) and
     * size (width,height), packed into the two GX texture-copy source commands. */
    union {
        u32 value;
        struct {
            unsigned int tag : 8;
            unsigned int reserved : 4;
            unsigned int y : 10;
            unsigned int x : 10;
        } bits;
    } src, dst;
    unsigned int *data = __GXData;

    src.value = 0;
    dst.value = 0;
    src.bits.x = x;
    src.bits.y = y;
    src.bits.tag = 0x49;
    dst.bits.x = width - 1;
    dst.bits.y = height - 1;
    dst.bits.tag = 0x4A;
    data[0x240 / 4] = src.value;
    data[0x244 / 4] = dst.value;
}

#pragma scheduling on
/* Set the display copy destination stride register for the given framebuffer width. */
void GXSetDispCopyDst(s32 width, s32 height) {
    union DispCopyStride {
        u32 reg;
        struct {
            u32 constant : 8;
            u32 pad : 14;
            u32 stride : 10;
        } fields;
    } *dispCopyDst = (union DispCopyStride *)&__GXData[0x238 / 4];

    dispCopyDst->reg = 0;
    dispCopyDst->fields.stride = ((width << 1) & 0xFFFE) >> 5;
    dispCopyDst->fields.constant = 0x4D;
}
void __GetImageTileCount(unsigned int, int, int, int *, int *, int *);
void GXSetTexCopyDst(u16 width, u16 height, int format, int depth)
{
  typedef struct 
  {
    u32 unusedTop : 15;
    u32 copyMode : 2;
    u32 unusedMiddle : 5;
    u32 depthBit : 1;
    u32 unusedLowMiddle : 2;
    u32 formatLow : 3;
    u32 formatHigh : 1;
    u32 unusedLow : 3;
  } CopyControlReg;
  union 
  {
    u32 reg;
    struct 
    {
      u32 constant : 8;
      u32 pad : 14;
      u32 stride : 10;
    } f;
  } data;
  int tilesX;
  int tilesY;
  int compressed;
  CopyControlReg *reg;
  unsigned int *gx = __GXData;
  unsigned int *gx2;
  int fmt;
  *(((u8 *) gx) + 0x250) = 0;
  fmt = format & 0xF;
  if (format == 0x13)
  {
    fmt = 0xB;
  }
  switch (format)
  {
    case 0x0:

    case 0x1:

    case 0x2:

    case 0x3:

    case 0x26:
      reg = (CopyControlReg *) (((u8 *) gx) + 0x24C);
      reg->copyMode = 3;
      break;

    default:
      reg = (CopyControlReg *) (((u8 *) gx) + 0x24C);
      reg->copyMode = 2;
      break;

  }

  *(((u8 *) gx) + 0x250) = (format >> 4) & 1;
  reg->formatHigh = (fmt >> 3) & 1;
  gx2 = *((unsigned int * volatile *) (&__GXData));
  __GetImageTileCount(format, width, height, &tilesX, &tilesY, &compressed);
  gx2[0x248 / 4] = 0;
  data.reg = 0;
  data.f.stride = tilesX * compressed;
  data.f.constant = 0x4D;
  gx2[0x248 / 4] = data.reg;
  reg->depthBit = depth;
  reg->formatLow = fmt;
}

void GXSetDispCopyFrame2Field(s32 mode) {
    /* Set the 2-bit frame-to-field mode in the display-copy control register (0x23C)
     * and clear the corresponding field in the register at 0x24C. */
    union {
        unsigned int reg;
        struct {
            unsigned int pad : 18;
            unsigned int field : 2;
            unsigned int rest : 12;
        } fields;
    } data;
    unsigned int *gx = __GXData;
    data.reg = gx[0x23C / 4];
    data.fields.field = mode;
    gx[0x23C / 4] = data.reg;
    gx[0x24C / 4] &= 0xFFFFCFFF;
}

/* GXCopyClamp bitmask: bit 0 (top) and bit 1 (bottom) are copied into both
 * the display-copy (cpDisp) and texture-copy (cpTex) control registers. */
void GXSetCopyClamp(s32 clamp) {
    u32 reg;
    reg = __GXData[GX_CP_DISP / 4];
    reg = __rlwimi(reg, clamp, 0, 31, 31);
    reg = __rlwimi(reg, clamp, 0, 30, 30);
    __GXData[GX_CP_DISP / 4] = reg;
    reg = __GXData[GX_CP_TEX / 4];
    reg = __rlwimi(reg, clamp, 0, 31, 31);
    reg = __rlwimi(reg, clamp, 0, 30, 30);
    __GXData[GX_CP_TEX / 4] = reg;
}

/* Display-copy Y scale (BP register 0x4D) is a 9-bit 8.8 fixed-point value:
 * GX_YSCALE_ONE is 1:1, only GX_YSCALE_MASK+1 values exist, and a copy never
 * produces more than GX_XFB_MAX_LINES XFB lines. */
#define GX_YSCALE_ONE   256.0f
#define GX_YSCALE_MASK  0x1FF
#define GX_XFB_MAX_LINES 0x400

f32 GXGetYScaleFactor(u32 efbHeight, u32 xfbHeight) {
    f32 prevScale;
    f32 yScale;
    u32 lineSpan, xfbLines, numXfbLines, yScaleBits;

    /* Pick the display-copy Y scale that turns an EFB of efbHeight lines into
     * xfbHeight XFB lines (GXRenderModeObj's efbHeight/xfbHeight at the call
     * site).  The BP Y-Scale field is 9 bits of 8.8 fixed point, so the code
     * walks a trial XFB line count down and then back up, each time working
     * out - with the calculation GXGetNumXfbLines() does, which the SDK's
     * -inline auto folded in here - how many XFB lines that scale would
     * really copy, and stops once it can reach xfbHeight.  Returns the
     * xfbLines/efbHeight ratio to hand to GXSetDispCopyYScale(); it is the
     * last one that did not copy more than xfbHeight lines.
     * (GXFrameBuf.h declares the two parameters as u16; this build's code
     * converts them to f32 as unsigned 32-bit values.) */
    yScale = (f32)xfbHeight / (f32)efbHeight;
    xfbLines = xfbHeight;
    yScaleBits = (u32)(GX_YSCALE_ONE / yScale) & GX_YSCALE_MASK;
    lineSpan = (efbHeight - 1) << 8;
    numXfbLines = lineSpan / yScaleBits + 1;

    /* between 1:1 and 2:1, a scale that divides efbHeight exactly copies one
     * line more than the integer division says */
    if (yScaleBits > 0x80 && yScaleBits < 0x100) {
        while (!(yScaleBits & 1))
            yScaleBits >>= 1;
        if (efbHeight % yScaleBits == 0)
            numXfbLines++;
    }

    if (numXfbLines > GX_XFB_MAX_LINES)
        numXfbLines = GX_XFB_MAX_LINES;

    while (numXfbLines > xfbHeight) {
        xfbLines--;
        yScale = (f32)xfbLines / (f32)efbHeight;
        yScaleBits = (u32)(GX_YSCALE_ONE / yScale) & GX_YSCALE_MASK;
        numXfbLines = lineSpan / yScaleBits + 1;
        if (yScaleBits > 0x80 && yScaleBits < 0x100) {
            while (!(yScaleBits & 1))
                yScaleBits >>= 1;
            if (efbHeight % yScaleBits == 0)
                numXfbLines++;
        }
        if (numXfbLines > GX_XFB_MAX_LINES)
            numXfbLines = GX_XFB_MAX_LINES;
    }

    prevScale = yScale;

    while (numXfbLines < xfbHeight) {
        xfbLines++;
        prevScale = yScale;
        yScale = (f32)xfbLines / (f32)efbHeight;
        yScaleBits = (u32)(GX_YSCALE_ONE / yScale) & GX_YSCALE_MASK;
        numXfbLines = lineSpan / yScaleBits + 1;
        if (yScaleBits > 0x80 && yScaleBits < 0x100) {
            while (!(yScaleBits & 1))
                yScaleBits >>= 1;
            if (efbHeight % yScaleBits == 0)
                numXfbLines++;
        }
        if (numXfbLines > GX_XFB_MAX_LINES)
            numXfbLines = GX_XFB_MAX_LINES;
    }

    return prevScale;
}

extern f32 lbl_80560B40;
/* Sets the display-copy vertical scale register and returns the number of XFB lines produced. */
unsigned int GXSetDispCopyYScale(f32 vscale) {
    unsigned int vscaleReg = (unsigned int)(256.0f / vscale);
    unsigned int vscaleBits = vscaleReg & 0x1FF;
    unsigned int efbHeight;
    unsigned int numLines;
    unsigned int efbHeightPlus1;
    unsigned int rangeCheck;
    volatile unsigned int *fifo = (volatile unsigned int *)0xCC008000;
    union {
        unsigned int value;
        struct {
            unsigned int tag : 8;
            unsigned int reserved : 15;
            unsigned int scale : 9;
        } fields;
    } packet;
    union {
        unsigned int value;
        struct {
            unsigned int reserved : 21;
            unsigned int flag : 1;
            unsigned int other : 10;
        } fields;
    } copyState;

    packet.value = 0;
    packet.fields.scale = vscaleReg;
    packet.fields.tag = 0x4E;
    *(volatile unsigned char *)fifo = 0x61;
    *fifo = packet.value;
    ((volatile unsigned short *)__GXData)[1] = 0;
    rangeCheck = (0x100 - vscaleBits) | (vscaleBits - 0x100);
    copyState.value = __GXData[0x23C / 4];
    copyState.fields.flag = rangeCheck >> 31;
    __GXData[0x23C / 4] = copyState.value;
    efbHeight = (__GXData[0x234 / 4] >> 10) & 0x3FF;
    efbHeightPlus1 = efbHeight + 1;
    numLines = (((efbHeightPlus1 - 1) << 8) / vscaleBits) + 1;
    if (vscaleBits > 0x80 && vscaleBits < 0x100) {
        while ((vscaleBits & 1) == 0) {
            vscaleBits >>= 1;
        }
        if (efbHeightPlus1 % vscaleBits == 0) numLines++;
    }
    if (numLines > 0x400) numLines = 0x400;
    return numLines;
}

#pragma opt_common_subs off
void GXSetCopyClear(unsigned char *color, unsigned int depth) {
    unsigned int first = 0;
    unsigned int second = 0;
    unsigned int third = 0;
    unsigned int *data;
    first = __rlwimi(first, color[0], 0, 24, 31);
    *(volatile unsigned char *)0xCC008000 = 0x61;
    first = __rlwimi(first, color[3], 8, 16, 23);
    first = __rlwimi(first, 0x4F, 24, 0, 7);
    *(volatile unsigned int *)0xCC008000 = first;
    second = __rlwimi(second, color[2], 0, 24, 31);
    second = __rlwimi(second, color[1], 8, 16, 23);
    *(volatile unsigned char *)0xCC008000 = 0x61;
    second = __rlwimi(second, 0x50, 24, 0, 7);
    data = __GXData;
    *(volatile unsigned int *)0xCC008000 = second;
    third = __rlwimi(third, depth, 0, 8, 31);
    third = __rlwimi(third, 0x51, 24, 0, 7);
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = third;
    *(unsigned short *)((char *)data + 2) = 0;
}
void GXSetCopyFilter(int arg0, unsigned char *arg1, int arg2, unsigned char *arg3) {
    union MSLoc {
        unsigned int word;
        struct {
            unsigned int tag : 8;
            unsigned int n5 : 4;
            unsigned int n4 : 4;
            unsigned int n3 : 4;
            unsigned int n2 : 4;
            unsigned int n1 : 4;
            unsigned int n0 : 4;
        } bits;
    };
    union Coeff {
        unsigned int word;
        struct {
            unsigned int tag : 8;
            unsigned int f3 : 6;
            unsigned int f2 : 6;
            unsigned int f1 : 6;
            unsigned int f0 : 6;
        } bits;
    };
    union MSLoc a,b,c,d;
    union Coeff coeff0,coeff1;

    if (arg0 != 0) {
        a.word = 0;
        b.word = 0;
        c.word = 0;
        d.word = 0;
        d.bits.n0 = arg1[18];
        c.bits.n0 = arg1[12];
        b.bits.n0 = arg1[6];
        a.bits.n0 = arg1[0];
        d.bits.n1 = arg1[19];
        c.bits.n1 = arg1[13];
        b.bits.n1 = arg1[7];
        a.bits.n1 = arg1[1];
        d.bits.n2 = arg1[20];
        c.bits.n2 = arg1[14];
        b.bits.n2 = arg1[8];
        a.bits.n2 = arg1[2];
        d.bits.n3 = arg1[21];
        c.bits.n3 = arg1[15];
        b.bits.n3 = arg1[9];
        a.bits.n3 = arg1[3];
        d.bits.n4 = arg1[22];
        c.bits.n4 = arg1[16];
        b.bits.n4 = arg1[10];
        a.bits.n4 = arg1[4];
        d.bits.n5 = arg1[23];
        c.bits.n5 = arg1[17];
        b.bits.n5 = arg1[11];
        a.bits.n5 = arg1[5];
        d.bits.tag = 4;
        c.bits.tag = 3;
        b.bits.tag = 2;
        a.bits.tag = 1;
    } else {
        a.word = 0x01666666u;
        b.word = 0x02666666u;
        c.word = 0x03666666u;
        d.word = 0x04666666u;
    }

    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = a.word;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = b.word;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = c.word;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = d.word;

    coeff0.word = 0;
    coeff0.bits.tag = 0x53;
    coeff1.word = 0;
    coeff1.bits.tag = 0x54;
    if (arg2 != 0) {
        coeff0.bits.f0 = arg3[0];
        coeff0.bits.f1 = arg3[1];
        coeff0.bits.f2 = arg3[2];
        coeff0.bits.f3 = arg3[3];
        coeff1.bits.f0 = arg3[4];
        coeff1.bits.f1 = arg3[5];
        coeff1.bits.f2 = arg3[6];
    } else {
        coeff0.bits.f0 = 0;
        coeff0.bits.f1 = 0;
        coeff0.bits.f2 = 21;
        coeff0.bits.f3 = 22;
        coeff1.bits.f0 = 21;
        coeff1.bits.f1 = 0;
        coeff1.bits.f2 = 0;
    }

    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = coeff0.word;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = coeff1.word;
    *(volatile unsigned short *)((unsigned char *)__GXData + 2) = 0;
}
#pragma opt_propagation reset
void GXSetDispCopyGamma(s32 gamma) {
    // Set the gamma correction value used when copying the frame buffer to the display.
    ((GXDispCopyGammaReg *)&__GXData[0x23c / 4])->gamma = gamma;
}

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
void GXCopyDisp(unsigned int source, int clear) {
    volatile unsigned int *gx;
    volatile unsigned int *gx2;
    volatile unsigned int *reg;
    unsigned int value;
    unsigned int zmode;
    unsigned int sourceValue;
    register int changed;

    if (clear != 0) {
        u32 marker = 0x61;
        unsigned int temp;
        gx = __GXData;
        zmode = gx[0x228 / 4] | 0xF;
        GXCopyWGFifo.u8 = marker;
        GXCopyWGFifo.u32 = zmode;
        value = gx[0x220 / 4];
        temp = value & ~3u;
        GXCopyWGFifo.u8 = marker;
        GXCopyWGFifo.u32 = temp;
    }

    changed = 0;
    if (clear == 0) {
        gx = (volatile unsigned int *)*(volatile unsigned int * volatile *)(void *)&__GXData;
        gx2 = gx;
        value = gx[0x22C / 4];
        reg = (volatile unsigned int *)((volatile unsigned char *)gx + 0x22C);
        if ((value & 7) == 3) {
            gx = (volatile unsigned int *)*(volatile unsigned int * volatile *)(void *)&__GXData;
            gx2 = gx;
            value = gx[0x22C / 4];
            reg = (volatile unsigned int *)((volatile unsigned char *)gx + 0x22C);
            if (((value >> 6) & 1) == 1) {
                GXCopyWGFifo.u8 = 0x61;
                value &= ~0x40u;
                GXCopyWGFifo.u32 = value;
                changed = 1;
            }
        }
    }

    gx = __GXData;
    GXCopyWGFifo.u8 = 0x61;
    GXCopyWGFifo.u32 = gx[0x230 / 4];
    GXCopyWGFifo.u8 = 0x61;
    GXCopyWGFifo.u32 = gx[0x234 / 4];
    GXCopyWGFifo.u8 = 0x61;
    GXCopyWGFifo.u32 = gx[0x238 / 4];

    sourceValue = __rlwimi(0, source, 27, 8, 31);
    sourceValue = __rlwimi(sourceValue, 0x4B, 24, 0, 7);
    GXCopyWGFifo.u8 = 0x61;
    GXCopyWGFifo.u32 = sourceValue;

    value = gx[0x23C / 4];
    value = __rlwimi(value, clear, 11, 20, 20);
    value |= 0x4000;
    value = __rlwimi(value, 0x52, 24, 0, 7);
    gx[0x23C / 4] = value;
    GXCopyWGFifo.u8 = 0x61;
    value = gx[0x23C / 4];
    GXCopyWGFifo.u32 = value;

    if (clear != 0) {
        GXCopyWGFifo.u8 = 0x61;
        GXCopyWGFifo.u32 = gx[0x228 / 4];
        GXCopyWGFifo.u8 = 0x61;
        GXCopyWGFifo.u32 = gx[0x220 / 4];
    }
    if (changed != 0) {
        GXCopyWGFifo.u8 = 0x61;
        GXCopyWGFifo.u32 = *reg;
    }
    *(volatile unsigned short *)((volatile unsigned char *)gx2 + 2) = 0;
}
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

/* Copy the texture the TEV pipeline produced into the frame-buffer target at
 * dest: re-send the depth, colour and pixel-engine registers the copy needs,
 * then the copy source, size, stride, destination and control registers.  With
 * clear the depth buffer is cleared along with the image, so the depth test is
 * forced on and colour writes turned off first, and both registers are re-sent
 * once the copy has been queued. */
void GXCopyTex(void *dest, s32 clear) {
    s32 changePeCtrl;
    u32 reg;
    if (clear != 0) {
        u32 marker = 0x61;   /* GP_RAS_REG: write one BP register */
        u32 zmode;
        zmode = GXRegs.zmode | 0xF;             /* depth test and write always on */
        GXCopyWGFifo.u8 = marker;
        GXCopyWGFifo.u32 = zmode;
        reg = GXRegs.cmode0;
        GXCopyWGFifo.u8 = marker;
        GXCopyWGFifo.u32 = reg & 0xFFFFFFFC;    /* colour and alpha compare off */
    }
    changePeCtrl = 0;
    reg = GXRegs.peCtrl;
    if (GXRegs.cpTexZ != 0 && (reg & 7) != 3) { /* a depth copy needs the Z pixel type */
        changePeCtrl = 1;
        reg = __rlwimi(reg, 3, 0, 29, 31);
    }
    if ((clear != 0 || (reg & 7) == 3) && ((reg >> 6) & 1) == 1) {
        changePeCtrl = 1;
        reg &= 0xFFFFFFBF;                      /* let the copy write the depth */
    }
    if (changePeCtrl != 0) {
        GXCopyWGFifo.u8 = 0x61;
        GXCopyWGFifo.u32 = reg;
    }
    GXCopyWGFifo.u8 = 0x61;
    GXCopyWGFifo.u32 = GXRegs.cpTexSrc;
    GXCopyWGFifo.u8 = 0x61;
    GXCopyWGFifo.u32 = GXRegs.cpTexSize;
    GXCopyWGFifo.u8 = 0x61;
    GXCopyWGFifo.u32 = GXRegs.cpTexStride;
    reg = __rlwimi(0, (u32)dest, 27, 8, 31);    /* destination, in 32-byte units */
    reg = __rlwimi(reg, 0x4B, 24, 0, 7);        /* CP_TEX_COPY_DEST */
    GXCopyWGFifo.u8 = 0x61;
    GXCopyWGFifo.u32 = reg;
    reg = GXRegs.cpTex;
    reg = __rlwimi(reg, clear, 11, 20, 20);     /* the clear-image bit */
    reg &= 0xFFFFBFFF;                          /* a texture copy, not a display copy */
    reg = __rlwimi(reg, 0x52, 24, 0, 7);        /* CP_TEX_COPY */
    GXRegs.cpTex = reg;
    GXCopyWGFifo.u8 = 0x61;
    reg = *(volatile unsigned int *)((char *)__GXData + 0x24C); /* reload what gets queued */
    GXCopyWGFifo.u32 = reg;
    if (clear != 0) {
        GXCopyWGFifo.u8 = 0x61;
        GXCopyWGFifo.u32 = GXRegs.zmode;
        GXCopyWGFifo.u8 = 0x61;
        GXCopyWGFifo.u32 = GXRegs.cmode0;
    }
    if (changePeCtrl != 0) {
        GXCopyWGFifo.u8 = 0x61;
        GXCopyWGFifo.u32 = GXRegs.peCtrl;
    }
    GXRegs.bpSent = 0;
}

void GXClearBoundingBox(void) {
    register volatile unsigned int *fifo = (volatile unsigned int *)0xCC008000;
    /* Reset both bounding-box BP registers (0x55/0x56) to 0x3FF and note a BP write in GXData. */
    *(volatile unsigned char *)0xCC008000 = GX_FIFO_CMD_LOAD_BP_REG;
    *fifo = 0x550003FF;
    *(volatile unsigned char *)0xCC008000 = GX_FIFO_CMD_LOAD_BP_REG;
    *fifo = 0x560003FF;
    ((GXDrawData *)__GXData)->lastWriteWasXF = 0;
}

void GXInitLightAttn(void *arg0, float aa, float ab, float ac, float ka, float kb, float kc) {
    /* Set a light object's angle (aa,ab,ac) and distance (ka,kb,kc) attenuation. */
    float *p = (float *)((char *)arg0 + 0x10);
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
    volatile int image0;
    volatile short image3;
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
/* Configures indirect texturing for a TEV stage by writing its indirect control register. */
void GXSetTevIndirect(s32 tevStage, s32 indStage, s32 format, s32 biasSel, s32 matrixSel, s32 wrapS, s32 wrapT, s32 addPrev, u8 utcLod, s32 alphaSel) {
    u32 cmd = 0;
    u32 opcode = tevStage + 0x10;
    unsigned int *gxData;
    cmd = __rlwimi(cmd, indStage, 0, 30, 31);
    cmd = __rlwimi(cmd, format, 2, 28, 29);
    *(volatile unsigned char *)0xCC008000 = 0x61;
    cmd = __rlwimi(cmd, biasSel, 4, 25, 27);
    cmd = __rlwimi(cmd, alphaSel, 7, 23, 24);
    gxData = __GXData;
    cmd = __rlwimi(cmd, matrixSel, 9, 19, 22);
    cmd = __rlwimi(cmd, wrapS, 13, 16, 18);
    cmd = __rlwimi(cmd, wrapT, 16, 13, 15);
    cmd = __rlwimi(cmd, utcLod, 19, 12, 12);
    cmd = __rlwimi(cmd, addPrev, 20, 11, 11);
    cmd = __rlwimi(cmd, opcode, 24, 0, 7);
    *(volatile unsigned int *)0xCC008000 = cmd;
    *(unsigned short *)((char *)gxData + 2) = 0;
}

void GXSetIndTexMtx(s32 type, f32 *matrix, s32 scale) {
    s32 index3;
    u32 first;
    u32 second;
    u32 third;
    s32 scaleField;
    volatile u8 *fifo8 = (volatile u8 *)0xCC010000;
    volatile u32 *fifo32 = (volatile u32 *)0xCC010000;
    switch (type) {
    case 1: case 2: case 3:
        type -= 1;
        break;
    case 5: case 6: case 7:
        type -= 5;
        break;
    case 9: case 10: case 11:
        type -= 9;
        break;
    default:
        type = 0;
        break;
    }
    index3 = (type << 2) - type;
    scaleField = scale + 0x11;
    first = __rlwimi(0, (s32)(lbl_80560B88 * matrix[0]), 0, 21, 31);
    first = __rlwimi(first, (s32)(lbl_80560B88 * matrix[3]), 11, 10, 20);
    first = __rlwimi(first, index3 + 6, 24, 0, 7);
    first = __rlwimi(first, scaleField, 22, 8, 9);
    second = __rlwimi(0, (s32)(lbl_80560B88 * matrix[1]), 0, 21, 31);
    second = __rlwimi(second, (s32)(lbl_80560B88 * matrix[4]), 11, 10, 20);
    second = __rlwimi(second, scaleField, 20, 8, 9);
    second = __rlwimi(second, index3 + 7, 24, 0, 7);
    third = __rlwimi(0, (s32)(lbl_80560B88 * matrix[2]), 0, 21, 31);
    third = __rlwimi(third, (s32)(lbl_80560B88 * matrix[5]), 11, 10, 20);
    third = __rlwimi(third, scaleField, 18, 8, 9);
    third = __rlwimi(third, index3 + 8, 24, 0, 7);
    fifo8[-0x8000] = 0x61;
    fifo32[-0x8000 / 4] = first;
    fifo8[-0x8000] = 0x61;
    fifo32[-0x8000 / 4] = second;
    fifo8[-0x8000] = 0x61;
    fifo32[-0x8000 / 4] = third;
    *(volatile u16 *)((u8 *)__GXData + 2) = 0;
}

void GXSetIndTexCoordScale(s32 stage, s32 scaleS, s32 scaleT) {
    u32 reg;

    /* Configure indirect texture coordinate S/T scale for the given stage and write the register to the GX FIFO. */
    switch (stage) {
    case 0:
        reg = __GXData[0x178 / 4];
        reg = __rlwimi(reg, scaleS, 0, 28, 31);
        reg = __rlwimi(reg, scaleT, 4, 24, 27);
        reg = __rlwimi(reg, 0x25, 24, 0, 7);
        __GXData[0x178 / 4] = reg;
        *(volatile u8 *)0xCC008000 = 0x61;
        *(volatile u32 *)0xCC008000 = __GXData[0x178 / 4];
        break;
    case 1:
        reg = __GXData[0x178 / 4];
        reg = __rlwimi(reg, scaleS, 8, 20, 23);
        reg = __rlwimi(reg, scaleT, 12, 16, 19);
        reg = __rlwimi(reg, 0x25, 24, 0, 7);
        __GXData[0x178 / 4] = reg;
        *(volatile u8 *)0xCC008000 = 0x61;
        *(volatile u32 *)0xCC008000 = __GXData[0x178 / 4];
        break;
    case 2:
        reg = __GXData[0x17C / 4];
        reg = __rlwimi(reg, scaleS, 0, 28, 31);
        reg = __rlwimi(reg, scaleT, 4, 24, 27);
        reg = __rlwimi(reg, 0x26, 24, 0, 7);
        __GXData[0x17C / 4] = reg;
        *(volatile u8 *)0xCC008000 = 0x61;
        *(volatile u32 *)0xCC008000 = __GXData[0x17C / 4];
        break;
    case 3:
        reg = __GXData[0x17C / 4];
        reg = __rlwimi(reg, scaleS, 8, 20, 23);
        reg = __rlwimi(reg, scaleT, 12, 16, 19);
        reg = __rlwimi(reg, 0x26, 24, 0, 7);
        __GXData[0x17C / 4] = reg;
        *(volatile u8 *)0xCC008000 = 0x61;
        *(volatile u32 *)0xCC008000 = __GXData[0x17C / 4];
        break;
    }
    *(volatile u16 *)((u8 *)__GXData + 2) = 0;
}

/* Set indirect texture stage order: bind tex map/coord (0xFF -> 0) and write BP reg. */
void GXSetIndTexOrder(s32 arg0, s32 arg1, s32 arg2) {
    s32 r4 = arg1;
    s32 r5 = arg2;
    union {
        unsigned int value;
        struct {
            unsigned int unused : 8;
            unsigned int coord3 : 3;
            unsigned int map3 : 3;
            unsigned int coord2 : 3;
            unsigned int map2 : 3;
            unsigned int coord1 : 3;
            unsigned int map1 : 3;
            unsigned int coord0 : 3;
            unsigned int map0 : 3;
        } fields;
    } reg;

    if (r5 == 0xFF) {
        r5 = 0;
    }
    if (r4 == 0xFF) {
        r4 = 0;
    }

    switch (arg0) {
    case 0:
        reg.value = __GXData[0x170 / 4];
        reg.fields.map0 = r5;
        reg.fields.coord0 = r4;
        __GXData[0x170 / 4] = reg.value;
        break;
    case 1:
        reg.value = __GXData[0x170 / 4];
        reg.fields.map1 = r5;
        reg.fields.coord1 = r4;
        __GXData[0x170 / 4] = reg.value;
        break;
    case 2:
        reg.value = __GXData[0x170 / 4];
        reg.fields.map2 = r5;
        reg.fields.coord2 = r4;
        __GXData[0x170 / 4] = reg.value;
        break;
    case 3:
        reg.value = __GXData[0x170 / 4];
        reg.fields.map3 = r5;
        reg.fields.coord3 = r4;
        __GXData[0x170 / 4] = reg.value;
        break;
    }

    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = __GXData[0x170 / 4];
    __GXData[0x5FC / 4] |= 3;
    *(volatile unsigned short *)((char *)__GXData + 2) = 0;
}

// Sets the number of indirect texture stages in the GX register and marks the register dirty.
void GXSetNumIndStages(unsigned int nIndStages) {
    union {
        unsigned int reg;
        struct {
            unsigned int pad : 13;
            unsigned int stages : 3;
            unsigned int rest : 16;
        } fields;
    } ind;

    ind.reg = __GXData[0x254 / 4];
    ind.fields.stages = nIndStages;
    __GXData[0x254 / 4] = ind.reg;
    __GXData[0x5FC / 4] |= 6;
}

extern void GXSetTevIndirect(s32, s32, s32, s32, s32, s32, s32, s32, u8, s32);
/* GXSetTevDirect: configures TEV stage to sample directly (no indirect texturing)
 * by setting all GXSetTevIndirect parameters to their "off/default" values.
 */
void GXSetTevDirect(int stage) {
    GXSetTevIndirect(stage, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

/* GX internal hook called by __GXSetDirtyState when the GXD_BP_MASK dirty
 * flag is set; the retail SDK leaves it as an empty stub. */
void __GXUpdateBPMask(void) {}

/* Set the indirect-texture mask: pack the 8-bit mask into the low byte of the
 * indirect mask BP register shadowed at __GXData+0x174, push it to the BP via
 * the write-gather FIFO and mark the last FIFO write as a BP one. */
void __GXSetIndirectMask(s32 mask) {
    union {
        unsigned int value;
        struct {
            unsigned int unused : 24;
            unsigned int imask : 8;
        } bits;
    } imaskReg;
    unsigned int *data = __GXData;
    imaskReg.value = data[0x174 / 4];
    imaskReg.bits.imask = mask;
    data[0x174 / 4] = imaskReg.value;
    *(volatile unsigned char *)0xCC008000 = GX_FIFO_CMD_LOAD_BP_REG;
    *(volatile unsigned int *)0xCC008000 = data[0x174 / 4];
    ((GXDrawData *)data)->lastWriteWasXF = 0;
}

/* Use volatile byte and word FIFO stores, then clear the GXData halfword. */
#pragma dont_inline on
/* Push the cached indirect-mask BP word (__GXData+0x174) to the BP through the
 * GX FIFO, then clear the last-write-was-XF halfword. */
void __GXFlushTextureState(void) {
    *(volatile unsigned char *)0xCC008000 = GX_FIFO_CMD_LOAD_BP_REG;
    *(volatile unsigned int *)0xCC008000 = __GXData[0x174 / 4];
    gxdraw->lastWriteWasXF = FALSE;
}
#pragma dont_inline reset

extern unsigned int lbl_80303C30[];
void GXSetTevOp(int stage, int mode)
{
  unsigned int *base = lbl_80303C30;
  unsigned int *tev;
  unsigned int *data;
  unsigned int *color;
  unsigned int *alpha;
  unsigned int value;
  unsigned int oldValue;
  unsigned int inputValue;
  unsigned int __repair_inputValue_1;
  if (stage == 0)
  {
    color = base;
    alpha = base + 10;
    color += mode;
    alpha += mode & 0xFFFF;
  }
  else
  {
    color = base + 5;
    alpha = base + 15;
    color += mode;
    alpha += mode;
  }
  data = __GXData;
  tev = data + stage;
  inputValue = *color;
  oldValue = tev[0x180 / 4];
  *((volatile unsigned char *) 0xCC008000) = 0x61;
  value = oldValue & 0xFF000000;
  value = __rlwimi(value, inputValue, 0, 8, 31);
  *((volatile unsigned int *) 0xCC008000) = value;
  tev[0x180 / 4] = value;
  oldValue = tev[0x1C0 / 4];
  __repair_inputValue_1 = *alpha;
  value = oldValue & 0xFF00000F;
  *((volatile unsigned char *) 0xCC008000) = 0x61;
  value = __rlwimi(value, __repair_inputValue_1, 0, 8, 27);
  *((volatile unsigned int *) 0xCC008000) = value;
  tev[0x1C0 / 4] = value;
  *((unsigned short *) (((char *) data) + 2)) = 0;
}

// GXData caches the BP's per-stage TEV combiner registers, one word per stage:
// the colour combiner (BP register 0xC0 + stage) at 0x180 and the alpha
// combiner (0xC1 + stage) at 0x1C0.  The colour word holds the four 4-bit
// input selectors k0..k3 in its low 16 bits, the alpha word the four 3-bit
// selectors k0..k3 below the operation fields.
#define GX_TEV_COLOR_COMBINER 0x180

/* Set the four colour input sources of one TEV stage: pack the four 4-bit
   selectors into the stage's colour combiner register, push it to the BP
   through the write-gather FIFO and keep GXData's copy up to date. */
void GXSetTevColorIn(s32 stage, s32 aSel, s32 bSel, s32 cSel, s32 dSel) {
    unsigned int *tev;
    unsigned int *base = __GXData;
    tev = (unsigned int *)((unsigned char *)base + stage * 4);
    {
        unsigned int colorIn = tev[GX_TEV_COLOR_COMBINER / 4];
        colorIn = __rlwimi(colorIn, aSel, 12, 16, 19); /* k0ColorSel */
        colorIn = __rlwimi(colorIn, bSel, 8, 20, 23);  /* k1ColorSel */
        WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
        colorIn = __rlwimi(colorIn, cSel, 4, 24, 27);  /* k2ColorSel */
        colorIn = __rlwimi(colorIn, dSel, 0, 28, 31);  /* k3ColorSel */
        WGPIPE.i = colorIn;
        tev[GX_TEV_COLOR_COMBINER / 4] = colorIn;
    }
    ((GXDrawData *)base)->lastWriteWasXF = FALSE; /* the FIFO's last write was a BP one */
}

/* Set the four alpha input sources for one TEV stage: pack the selectors into
   the stage's alpha-input register, send it to the GX FIFO and cache it. */
void GXSetTevAlphaIn(s32 stage, s32 aSel, s32 bSel, s32 cSel, s32 dSel) {
    unsigned int *tev;
    unsigned int *base = __GXData;
    tev = (unsigned int *)((unsigned char *)base + stage * 4);
    {
        unsigned int alphaIn = tev[0x1C0 / 4];
        alphaIn = __rlwimi(alphaIn, aSel, 13, 16, 18);
        alphaIn = __rlwimi(alphaIn, bSel, 10, 19, 21);
        *(volatile unsigned char *)0xCC008000 = 0x61;
        alphaIn = __rlwimi(alphaIn, cSel, 7, 22, 24);
        alphaIn = __rlwimi(alphaIn, dSel, 4, 25, 27);
        *(volatile unsigned int *)0xCC008000 = alphaIn;
        tev[0x1C0 / 4] = alphaIn;
    }
    *(unsigned short *)((unsigned char *)base + 2) = 0;
}

/* Configure the TEV color combiner operation for a stage and write its BP register. */
void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg) {
    unsigned int reg;
    reg = __GXData[stage + 0x180 / 4];
    reg = __rlwimi(reg, op, 18, 13, 13);
    if (op <= 1) {
        reg = __rlwimi(reg, scale, 20, 10, 11);
        reg = __rlwimi(reg, bias, 16, 14, 15);
    } else {
        reg = __rlwimi(reg, op, 19, 10, 11);
        reg |= 0x30000;
    }
    *(volatile unsigned char *)0xCC008000 = 0x61;
    reg = __rlwimi(reg, clamp, 19, 12, 12);
    reg = __rlwimi(reg, outReg, 22, 8, 9);
    *(volatile unsigned int *)0xCC008000 = reg;
    __GXData[stage + 0x180 / 4] = reg;
    *(volatile unsigned short *)((unsigned char *)__GXData + 2) = 0;
}

/* Set the alpha combiner operation for a TEV stage. */
void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg) {
    unsigned int reg;
    reg = __GXData[stage + 0x1C0 / 4];
    reg = __rlwimi(reg, op, 18, 13, 13);
    if (op <= 1) {
        reg = __rlwimi(reg, scale, 20, 10, 11);
        reg = __rlwimi(reg, bias, 16, 14, 15);
    } else {
        reg = __rlwimi(reg, op, 19, 10, 11);
        reg |= 0x30000;
    }
    *(volatile unsigned char *)0xCC008000 = 0x61;
    reg = __rlwimi(reg, clamp, 19, 12, 12);
    reg = __rlwimi(reg, outReg, 22, 8, 9);
    *(volatile unsigned int *)0xCC008000 = reg;
    __GXData[stage + 0x1C0 / 4] = reg;
    *(volatile unsigned short *)((unsigned char *)__GXData + 2) = 0;
}

void GXSetTevColor(s32 tevReg, const unsigned int *color) {
    /* Pack the RGBA8 color into two TEV RAS words for registers 0xE0+2*tevReg and 0xE1+2*tevReg, emit them with 0x61 tokens, and clear gx->bpSent. */
    unsigned int colorBits = *color;
    s32 regIndex = tevReg * 2;
    unsigned int colorWord0 = __rlwimi(__rlwimi((regIndex + 0xE0) << 24, colorBits, 8, 24, 31), colorBits, 12, 12, 19);
    unsigned int colorWord1 = __rlwimi(__rlwimi((regIndex + 0xE1) << 24, colorBits, 24, 24, 31), colorBits, 28, 12, 19);
    unsigned int *gxData = __GXData;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = colorWord0;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = colorWord1;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = colorWord1;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = colorWord1;
    *(unsigned short *)((char *)gxData + 2) = 0;
}

/* Set the signed-10-bit TEV color for tevReg: pack the r/g and b/a color words into two RAS registers (0xE0+reg*2, 0xE1+reg*2), write each four times to the GX FIFO, and mark the BP registers dirty. */ void GXSetTevColorS10(s32 tevReg, const void *color) {
    unsigned int colorRG = ((unsigned int *)color)[0];
    unsigned int colorBA = ((unsigned int *)color)[1];
    unsigned int *gxData = __GXData;
    s32 regIndex = tevReg << 1;
    unsigned int regRA = __rlwimi(__rlwimi((regIndex + 0xE0) << 24, colorRG, 16, 21, 31), colorBA, 12, 9, 19);
    unsigned int regBG = __rlwimi(__rlwimi((regIndex + 0xE1) << 24, colorBA, 16, 21, 31), colorRG, 12, 9, 19);
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = regRA;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = regBG;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = regBG;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = regBG;
    *(unsigned short *)((char *)gxData + 2) = 0;
}

/* Write the two GX command words that set a TEV constant-color register, then mark the register dirty in GXData. */ void GXSetTevKColor(s32 tevReg, const unsigned int *color) {
    unsigned int regIndex = tevReg << 1;
    unsigned int colorBits = *color;
    unsigned int cmdWord0 = __rlwimi(__rlwimi(__rlwimi((regIndex + 0xE0) << 24, colorBits, 8, 24, 31), colorBits, 12, 12, 19), 8, 20, 8, 11);
    unsigned int cmdWord1 = __rlwimi(__rlwimi(__rlwimi((regIndex + 0xE1) << 24, colorBits, 24, 24, 31), colorBits, 28, 12, 19), 8, 20, 8, 11);
    unsigned int *gxData = __GXData;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = cmdWord0;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = cmdWord1;
    *(unsigned short *)((char *)gxData + 2) = 0;
}

void GXSetTevKColorSel(s32 stage, s32 sel) {
    union TevKColorReg {
        u32 value;
        struct { u32 pad0 : 13; u32 selector : 5; u32 pad1 : 14; } odd;
        struct { u32 pad0 : 23; u32 selector : 5; u32 pad1 : 4; } even;
    } *reg = (union TevKColorReg *)((char *)__GXData + ((stage * 2) & ~3) + 0x200);

    if (stage & 1) {
        reg->odd.selector = sel;
    } else {
        reg->even.selector = sel;
    }
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = reg->value;
    *(volatile unsigned short *)((char *)__GXData + 2) = 0;
}

/* Set the constant alpha (K-alpha) selector for a TEV stage. */
void GXSetTevKAlphaSel(s32 stage, s32 sel) {
    union TevKAlphaReg {
        u32 value;
        struct { u32 pad0 : 8; u32 selector : 5; u32 pad1 : 19; } odd;
        struct { u32 pad0 : 18; u32 selector : 5; u32 pad1 : 9; } even;
    } *reg = (union TevKAlphaReg *)((char *)__GXData + ((stage * 2) & ~3) + 0x200);

    if (stage & 1) {
        reg->odd.selector = sel;
    } else {
        reg->even.selector = sel;
    }
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = reg->value;
    *(volatile unsigned short *)((char *)__GXData + 2) = 0;
}

void GXSetTevSwapMode(s32 stage, s32 rasSel, s32 texSel) {
    /* Set the raster/texture swap selectors for one TEV stage: merge them into the
       stage's shadowed swap-mode word, push that word to the BP through the
       write-gather FIFO (load-BP-register command 0x61), then clear dirty state. */
    unsigned int *entry;
    unsigned int *base = __GXData;
    entry = (unsigned int *)((unsigned char *)base + stage * 4);
    {
        unsigned int value = entry[0x1C0 / 4];
        value = __rlwimi(value, rasSel, 0, 30, 31);
        value = __rlwimi(value, texSel, 2, 28, 29);
        entry[0x1C0 / 4] = value;
    }
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = entry[0x1C0 / 4];
    *(unsigned short *)((unsigned char *)base + 2) = 0;
}

/* Set the TEV swap-mode table for swapSel: pack the two RAS/TEX channel-selector pairs into the table's two 32-bit words in GXData, write each to the GX FIFO as a BP register write (token 0x61), then mark the BP registers dirty. */ void GXSetTevSwapModeTable(s32 swapSel, s32 rasSel, s32 texSel, s32 rasSel2, s32 texSel2) {
    union {
        u32 value;
        struct {
            unsigned int unused : 28;
            unsigned int texSel : 2;
            unsigned int rasSel : 2;
        } fields;
    } word;
    u32 wordOffset1;
    u32 wordOffset0;
    u32 tableIndex;
    unsigned int *swapTable;
    unsigned int *gxData;

    tableIndex = (u32)swapSel << 1;
    wordOffset0 = tableIndex << 2;
    wordOffset1 = tableIndex + 1;
    gxData = __GXData;
    swapTable = (unsigned int *)((char *)gxData + 0x200);

    word.value = *(u32 *)((char *)swapTable + wordOffset0);
    word.fields.rasSel = rasSel;
    word.fields.texSel = texSel;
    *(u32 *)((char *)swapTable + wordOffset0) = word.value;

    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = *(u32 *)((char *)swapTable + wordOffset0);

    wordOffset1 <<= 2;
    word.value = *(u32 *)((char *)swapTable + wordOffset1);
    word.fields.rasSel = rasSel2;
    word.fields.texSel = texSel2;
    *(u32 *)((char *)swapTable + wordOffset1) = word.value;

    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = *(u32 *)((char *)swapTable + wordOffset1);
    *(volatile unsigned short *)((char *)gxData + 2) = 0;
}

/* Set per-fragment alpha comparison: pack the two compare functions (comp0/comp1),
 * their reference values (ref0/ref1) and the combining op into BP register 0xF3
 * (the packed word's top byte), push it through the write-gather FIFO and mark
 * GXData's last FIFO write as a BP load. */
void GXSetAlphaCompare(s32 comp0, s32 ref0, s32 op, s32 comp1, s32 ref1) {
    union {
        u32 value;
        struct {
            unsigned int reserved : 8;
            unsigned int op : 2;
            unsigned int comp1 : 3;
            unsigned int comp0 : 3;
            unsigned int ref1 : 8;
            unsigned int ref0 : 8;
        } bits;
    } reg;

    reg.value = 0xF3000000; /* BP register 0xF3 (alpha compare) */
    reg.bits.ref0 = ref0;
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    reg.bits.ref1 = ref1;
    reg.bits.comp0 = comp0;
    reg.bits.comp1 = comp1;
    reg.bits.op = op;
    WGPIPE.i = reg.value;
    ((GXDrawData *)__GXData)->lastWriteWasXF = FALSE;
}

/* Set Z-texture operation, format, and bias by writing BP registers 0xF4 and 0xF5, then clear bpSentNot. */
void GXSetZTexture(s32 op, s32 format, s32 bias) {
    u32 zTexBiasReg;
    u32 zTexOpReg;
    u32 zTexFmt;

    zTexBiasReg = 0;
    zTexBiasReg = GX_BITSET(zTexBiasReg, 8, 24, bias);
    zTexBiasReg = GX_BITSET(zTexBiasReg, 0, 8, 0xF4);

    zTexOpReg = 0;
    switch (format) {
    case 0x11:
        zTexFmt = 0;
        break;
    case 0x13:
        zTexFmt = 1;
        break;
    case 0x16:
        zTexFmt = 2;
        break;
    default:
        zTexFmt = 2;
        break;
    }
    zTexOpReg = GX_BITSET(zTexOpReg, 30, 2, zTexFmt);
    zTexOpReg = GX_BITSET(zTexOpReg, 28, 2, op);
    zTexOpReg = GX_BITSET(zTexOpReg, 0, 8, 0xF5);

    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = zTexBiasReg;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = zTexOpReg;
    *(volatile unsigned short *)((char *)__GXData + 2) = 0;
}

extern unsigned int lbl_80303C80[];
void GXSetTevOrder(int stage, int texCoord, int texMap, int color) {
    unsigned int map = (unsigned int)texMap & ~0x100u;
    unsigned int *data = __GXData;
    int stageAdj = stage + ((unsigned int)stage >> 31);
    unsigned int *bp = (unsigned int *)((char *)data + 0x150 + ((stageAdj << 1) & ~3));
    unsigned int *stageData = (unsigned int *)((char *)data + ((unsigned int)stage << 2));
    unsigned int mapSel = (map >= 8) ? 0 : map;
    int colorSel;
    int texEnable;
    union {
        unsigned int value;
        struct {
            unsigned int unused2 : 10;
            unsigned int color1 : 3;
            unsigned int enable1 : 1;
            unsigned int coord1 : 3;
            unsigned int map1 : 3;
            unsigned int unused0 : 2;
            unsigned int color0 : 3;
            unsigned int enable0 : 1;
            unsigned int coord0 : 3;
            unsigned int map0 : 3;
        } fields;
    } tev;
    stageData[0x5a4 / 4] = texMap;
    if (texCoord >= 8) {
        texCoord = 0;
        data[0x5e8 / 4] &= ~(1 << stage);
    } else {
        data[0x5e8 / 4] |= 1 << stage;
    }
    if (stage & 1) {
        tev.value = bp[0];
        tev.fields.map1 = mapSel;
        tev.fields.coord1 = texCoord;
        bp[0] = tev.value;
        if (color == 0xFF) {
            colorSel = 7;
        } else {
            colorSel = lbl_80303C80[color];
        }
        tev.fields.color1 = colorSel;
        bp[0] = tev.value;
        texEnable = 0;
        if (texMap != 0xFF && !(texMap & 0x100)) {
            texEnable = 1;
        }
        tev.fields.enable1 = texEnable;
        bp[0] = tev.value;
    } else {
        tev.value = bp[0];
        tev.fields.map0 = mapSel;
        tev.fields.coord0 = texCoord;
        bp[0] = tev.value;
        if (color == 0xFF) {
            colorSel = 7;
        } else {
            colorSel = lbl_80303C80[color];
        }
        tev.fields.color0 = colorSel;
        bp[0] = tev.value;
        texEnable = 0;
        if (texMap != 0xFF && !(texMap & 0x100)) {
            texEnable = 1;
        }
        tev.fields.enable0 = texEnable;
        bp[0] = tev.value;
    }
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = bp[0];
    *(volatile unsigned short *)((char *)__GXData + 2) = 0;
    __GXData[0x5fc / 4] |= 1;
}

/* Set the number of TEV stages: store (numStages - 1) in the four-bit field at
   __GXData+0x254 and mark the TEV state dirty at __GXData+0x5FC. */
void GXSetNumTevStages(u8 numStages) {
    unsigned int stagesMinusOne = numStages - 1;
    unsigned int tevReg = __GXData[0x254 / 4];
    tevReg = __rlwimi(tevReg, stagesMinusOne, 10, 18, 21);
    __GXData[0x254 / 4] = tevReg;
    __GXData[0x5FC / 4] |= 4;
}

typedef u32 GXFogType;
void GXSetFog(int type, GXColor color, f32 start, f32 end, f32 near, f32 far) {
    f32 a, c;
    u32 a_bits, c_bits;

    u32 fogColorReg = 0;
    u32 fogParamReg0 = 0;
    u32 fogParamReg1 = 0;
    register u32 fogParamReg2 = 0;
    u32 fogParamReg3 = 0;

    register u32 fsel = GX_FOG_GET_FSEL(type);
    register u32 ortho = GX_FOG_GET_PROJ(type);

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

    GX_BP_SET_FOGPARAM0_A_MANT(fogParamReg0, a_bits >> 12 & 0x7FF);
    GX_BP_SET_FOGPARAM0_A_EXP(fogParamReg0, a_bits >> 23 & 0xFF);
    GX_BP_SET_FOGPARAM0_A_SIGN(fogParamReg0, a_bits >> 31);
    GX_BP_SET_OPCODE(fogParamReg0, GX_BP_REG_FOGPARAM0);

    GX_BP_SET_FOGPARAM3_C_MANT(fogParamReg3, c_bits >> 12 & 0x7FF);
    GX_BP_SET_FOGPARAM3_C_EXP(fogParamReg3, c_bits >> 23 & 0xFF);
    GX_BP_SET_FOGPARAM3_C_SIGN(fogParamReg3, c_bits >> 31);
    GX_BP_SET_FOGPARAM3_PROJ(fogParamReg3, ortho);
    GX_BP_SET_FOGPARAM3_FSEL(fogParamReg3, fsel);
    GX_BP_SET_OPCODE(fogParamReg3, GX_BP_REG_FOGPARAM3);

    GX_BP_SET_OPCODE(fogColorReg, GX_BP_REG_FOGCOLOR);
    GX_BP_SET_FOGCOLOR_RGB(fogColorReg, *(u32*)&color >> 8);

    GX_BP_LOAD_REG(fogParamReg0);
    GX_BP_LOAD_REG(fogParamReg1);
    GX_BP_LOAD_REG(fogParamReg2);
    GX_BP_LOAD_REG(fogParamReg3);
    GX_BP_LOAD_REG(fogColorReg);

    *(u16 *)((u8 *)__GXData + 2) = 0;
}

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
void GXBeginDisplayList(void *list, u32 size) {
    extern char lbl_8037C108[];
    extern void GXSetCPUFifo(void *);
    register unsigned char *base = (unsigned char *)lbl_8037C108;
    register unsigned char *fifo = base;
    register unsigned int *data = __GXData;
    register unsigned char *saveArea = base + 0x80;
    unsigned char *end;
    if (data[0x5FC / 4] != 0) {
        __GXSetDirtyState();
    }
    if (*(unsigned char *)((unsigned char *)data + 0x5F9) != 0) {
        memcpy(saveArea, data, 0x600);
    }
    end = (unsigned char *)list + size - 4;
    *(void **)(fifo + 0x0) = list;
    *(void **)(fifo + 0x4) = end;
    *(u32 *)(fifo + 0x8) = size;
    *(u32 *)(fifo + 0x1C) = 0;
    *(void **)(fifo + 0x14) = list;
    *(void **)(fifo + 0x18) = list;
    *((unsigned char *)data + 0x5F8) = 1;
    GXGetCPUFifo(base + 0x680);
    GXSetCPUFifo(fifo);
    GXGetVtxDescv();
}
#pragma use_lmw_stmw reset
#pragma dont_inline reset
extern void GXSetCPUFifo(void *);
extern char lbl_8037C108[];

#pragma optimize_for_size off
u32 GXEndDisplayList(void) {
    void *fifo = lbl_8037C108;
    u8 wrap;
    void *data;
    void *data2;
    int interruptState;
    unsigned int saved;
    GXGetCPUFifo((u8 *)fifo + 0);
    wrap = GXGetFifoWrap((u8 *)fifo + 0);
    GXSetCPUFifo((u8 *)fifo + 0x680);
    data = __GXData;
    if (*((u8 *)data + 0x5F9) != 0) {
        interruptState = OSDisableInterrupts();
        data2 = *(unsigned int * volatile *)&__GXData;
        saved = *(unsigned int *)((u8 *)data2 + 8);
        memcpy(data2, (u8 *)fifo + 0x80, 0x600);
        *(unsigned int *)((u8 *)data2 + 8) = saved;
        ((void (*)(int))OSRestoreInterrupts)(interruptState);
    }
    *((u8 *)data + 0x5F8) = 0;
    if (wrap == 0) {
        return GXGetFifoCount((u8 *)fifo + 0);
    }
    return 0;
}
#pragma optimize_for_size reset
/* Issues a GX display list call to the graphics FIFO: flushes dirty state and
 * pending primitive data as needed, then writes opcode 0x40 with the list
 * address and byte size. */
void GXCallDisplayList(unsigned int listAddr, unsigned int byteSize) {
    volatile unsigned int *gxData = __GXData;
    unsigned int savedListAddr = listAddr;
    unsigned int savedByteSize = byteSize;
    if (gxData[0x5FC / 4] != 0) {
        __GXSetDirtyState();
    }
    if (gxData[0] == 0) {
        __GXSendFlushPrim();
    }
    *(volatile unsigned char *)0xCC008000 = 0x40;
    *(volatile unsigned int *)0xCC008000 = savedListAddr;
    *(volatile unsigned int *)0xCC008000 = savedByteSize;
}

extern float lbl_80560BC8;
extern float lbl_80560BCC;
extern float lbl_80560BD0;
#pragma push
#pragma paired on
#pragma paired_single on
void __GXSetProjection(void) {
    double *src = (double *)((u8 *)__GXData + 0x52C);
    volatile double *fifo = (volatile double *)0xCC008000;
    *(volatile u8 *)0xCC008000 = 0x10;
    *(volatile u32 *)0xCC008000 = 0x61020;
    fifo[0] = src[0];
    fifo[0] = src[1];
    fifo[0] = src[2];
    *(volatile u32 *)0xCC008000 = *(u32 *)((u8 *)__GXData + 0x528);
}
#pragma pop
void GXSetProjection(float *arg0, int arg1) {
    unsigned int *data = __GXData;
    register float fourth, third, second, first;
    register float perspectiveB, perspectiveA, orthographicB, orthographicA;

    /* Stores projection matrix parameters into GX state for the given projection type. */
    first = arg0[0];
    data[0x528 / 4] = arg1;
    second = arg0[5];
    *(float *)((char *)data + 0x52C) = first;
    third = arg0[10];
    *(float *)((char *)data + 0x534) = second;
    fourth = arg0[11];
    *(float *)((char *)data + 0x53C) = third;
    *(float *)((char *)data + 0x540) = fourth;
    if (arg1 == 1) {
        perspectiveA = arg0[3];
        perspectiveB = arg0[7];
        *(float *)((char *)data + 0x530) = perspectiveA;
        *(float *)((char *)data + 0x538) = perspectiveB;
    } else {
        orthographicA = arg0[2];
        orthographicB = arg0[6];
        *(float *)((char *)data + 0x530) = orthographicA;
        *(float *)((char *)data + 0x538) = orthographicB;
    }
    data[0x5FC / 4] |= 0x08000000;
}

#pragma push
#pragma processor gekko
#pragma paired on
#pragma paired_single on
void GXSetProjectionv(float *arg0) {
    unsigned int *data;
    enum E { GX_PERSPECTIVE, GX_ORTHOGRAPHIC };
    enum E type;
    if (lbl_80560BC8 == arg0[0]) type = GX_PERSPECTIVE;
    else type = GX_ORTHOGRAPHIC;
    data = __GXData;
    data[0x528 / 4] = type;
    *(float *)((char *)data + 0x52C) = arg0[1];
    *(float *)((char *)data + 0x534) = arg0[2];
    *(float *)((char *)data + 0x53C) = arg0[4];
    data[0x5FC / 4] |= 0x08000000;
}
#pragma pop

#pragma push
#pragma processor 750
#pragma paired on
#pragma paired_single on
void GXLoadPosMtxImm(const f32 mtx[3][4], u32 id) {
    volatile u8 *fifo8 = (volatile u8 *)0xCC008000;
    volatile u32 *fifo32 = (volatile u32 *)0xCC008000;
    volatile f64 *fifo64 = (volatile f64 *)0xCC008000;
    f64 p0 = *(const f64 *)&mtx[0][0];
    f64 p1 = *(const f64 *)&mtx[0][2];
    f64 p2 = *(const f64 *)&mtx[1][0];
    f64 p3 = *(const f64 *)&mtx[1][2];
    f64 p4 = *(const f64 *)&mtx[2][0];
    f64 p5 = *(const f64 *)&mtx[2][2];

    *fifo8 = 0x10;
    *fifo32 = (id << 2) | 0xB0000;
    *fifo64 = p0;
    *fifo64 = p1;
    *fifo64 = p2;
    *fifo64 = p3;
    *fifo64 = p4;
    *fifo64 = p5;
}

#pragma push
#pragma paired_single on
#pragma paired on
void GXLoadNrmMtxImm(const f32 mtx[3][4], u32 id) {
    f64 row0, row1, row2;
    f32 tail0, tail1, tail2;
    u32 cmd = 0;
    cmd |= (id << 2) - id + 0x400;
    cmd |= 8 << 16;
    *(volatile u8 *)0xCC008000 = 0x10;
    *(volatile u32 *)0xCC008000 = cmd;
    row0 = *(const volatile f64 *)&mtx[0][0];
    tail0 = *(const volatile f32 *)&mtx[0][2];
    row1 = *(const volatile f64 *)&mtx[1][0];
    tail1 = *(const volatile f32 *)&mtx[1][2];
    row2 = *(const volatile f64 *)&mtx[2][0];
    tail2 = *(const volatile f32 *)&mtx[2][2];
    *(volatile f64 *)0xCC008000 = row0;
    *(volatile f32 *)0xCC008000 = tail0;
    *(volatile f64 *)0xCC008000 = row1;
    *(volatile f32 *)0xCC008000 = tail1;
    *(volatile f64 *)0xCC008000 = row2;
    *(volatile f32 *)0xCC008000 = tail2;
}
#pragma pop

/* Select the current matrix for subsequent vertex transforms: write the 6-bit
 * matrix id into the matrix index register (through its low-six-bit field so the
 * compiler emits a single rlwimi) and mark the matrix state dirty to be flushed. */
void GXSetCurrentMtx(s32 id) {
    struct {
        unsigned int pad : 26;
        unsigned int matrix : 6;
    } *mtxReg = (void *)&__GXData[0x20];
    mtxReg->matrix = id;
    __GXData[0x17F] |= 0x04000000;
}

void GXLoadTexMtxImm(const f32 *mtx, u32 id, s32 type) {
    u32 addr;
    u32 num;
    const f64 *src = (const f64 *)mtx;
    volatile f64 *fifo = (volatile f64 *)0xCC008000;

    addr = id >= 0x40 ? (id - 0x40) * sizeof(f32) + 0x500 : id * 4 + (u64)0;
    num = type == 1 ? (u64)(2 * 4) : 3 * 4;
    *(volatile unsigned char *)0xCC008000 = 0x10;
    *(volatile unsigned int *)0xCC008000 = ((num - 1) << 16) | addr;

    if (type == 0) {
        f64 f5 = src[0], f4 = src[1], f3 = src[2];
        f64 f2 = src[3], f1 = src[4], f0 = src[5];
        fifo[0] = f5; fifo[0] = f4; fifo[0] = f3;
        fifo[0] = f2; fifo[0] = f1; fifo[0] = f0;
    } else {
        f64 f3 = src[0], f2 = src[1], f1 = src[2], f0 = src[3];
        fifo[0] = f3; fifo[0] = f2; fifo[0] = f1; fifo[0] = f0;
    }
}

void __GXSetViewport(void) {
    unsigned int *data = __GXData;
    f32 halfWidth, negHalfHeight, depthRange, xCenter, yCenter, farPlusOffset;
    f32 nearZ, farZ;
    volatile u8 *fifo8 = (volatile u8 *)0xCC008000;
    volatile u32 *fifo32 = (volatile u32 *)0xCC008000;
    volatile f32 *fifoF = (volatile f32 *)0xCC008000;
#define vpOx   (*(f32 *)((u8 *)data + 0x544))
#define vpOy   (*(f32 *)((u8 *)data + 0x548))
#define vpSx   (*(f32 *)((u8 *)data + 0x54C))
#define vpSy   (*(f32 *)((u8 *)data + 0x550))
#define vpNear (*(f32 *)((u8 *)data + 0x554))
#define vpFar  (*(f32 *)((u8 *)data + 0x558))
#define offsetZ (*(f32 *)((u8 *)data + 0x55C))
#define scaleZ (*(f32 *)((u8 *)data + 0x560))

    /* Flush the cached viewport rectangle and depth range into the GX XF
     * viewport registers through the graphics FIFO. */
    halfWidth = vpSx / 2.0f;
    negHalfHeight = -vpSy / 2.0f;
    xCenter = vpOx + (vpSx / 2.0f) + 342.0f;
    yCenter = vpOy + (vpSy / 2.0f) + 342.0f;
    nearZ = vpNear * scaleZ;
    farZ = vpFar * scaleZ;
    depthRange = farZ - nearZ;
    farPlusOffset = farZ + offsetZ;

    *fifo8 = 0x10;
    *fifo32 = 0x5101A;
    *fifoF = halfWidth;
    *fifoF = negHalfHeight;
    *fifoF = depthRange;
    *fifoF = xCenter;
    *fifoF = yCenter;
    *fifoF = farPlusOffset;
#undef scaleZ
#undef offsetZ
#undef vpFar
#undef vpNear
#undef vpSy
#undef vpSx
#undef vpOy
#undef vpOx
}

#define GX_JITTER_HALF_PIXEL lbl_80560BCC // 0.5f: vertical offset for even interlaced fields
#define GX_FIELD_EVEN 0
#define GX_DIRTY_VIEWPORT (1 << 28)

/* Set the viewport rectangle and depth range, applying a half-pixel vertical jitter for even interlaced fields. */
void GXSetViewportJitter(s32 nextField, f32 ox, f32 oy, f32 sx, f32 sy, f32 nearZ, f32 farZ) {
    extern f32 lbl_80560BCC;
    if (nextField == GX_FIELD_EVEN) {
        oy -= GX_JITTER_HALF_PIXEL;
    }
    ((f32 *)__GXData)[0x544 / 4] = ox;
    ((f32 *)__GXData)[0x548 / 4] = oy;
    ((f32 *)__GXData)[0x54C / 4] = sx;
    ((f32 *)__GXData)[0x550 / 4] = sy;
    ((f32 *)__GXData)[0x554 / 4] = nearZ;
    ((f32 *)__GXData)[0x558 / 4] = farZ;
    __GXData[0x5FC / 4] |= GX_DIRTY_VIEWPORT;
}

/* Set the viewport rectangle and depth range in the GX state, then flag the viewport registers dirty. */
void GXSetViewport(f32 xOrig, f32 yOrig, f32 width, f32 height, f32 nearZ, f32 farZ) {
    ((f32 *)__GXData)[0x544 / 4] = xOrig;
    ((f32 *)__GXData)[0x548 / 4] = yOrig;
    ((f32 *)__GXData)[0x54C / 4] = width;
    ((f32 *)__GXData)[0x550 / 4] = height;
    ((f32 *)__GXData)[0x554 / 4] = nearZ;
    ((f32 *)__GXData)[0x558 / 4] = farZ;
    __GXData[0x5FC / 4] |= GX_DIRTY_VIEWPORT;
}

/* Set the scissor rectangle (left, top, width, height) in screen coordinates, writing the packed scissor registers to the FIFO and clearing the dirty state. */
void GXSetScissor(s32 left, s32 top, s32 width, s32 height) {
    unsigned int *gxData = __GXData;
    s32 scissorLeft = left + 0x156;
    s32 scissorTop = top + 0x156;
    s32 tmpBottom = scissorTop + height;
    s32 tmpRight = scissorLeft + width;
    s32 scissorBottom = tmpBottom - 1;
    s32 scissorRight = tmpRight - 1;
    unsigned int tl;
    unsigned int br;
    tl = gxData[0x148 / 4];
    tl = __rlwimi(tl, scissorTop, 0, 21, 31);
    tl = __rlwimi(tl, scissorLeft, 12, 9, 19);
    gxData[0x148 / 4] = tl;
    br = gxData[0x14C / 4];
    br = __rlwimi(br, scissorBottom, 0, 21, 31);
    br = __rlwimi(br, scissorRight, 12, 9, 19);
    gxData[0x14C / 4] = br;
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = gxData[0x148 / 4];
    *(volatile unsigned char *)0xCC008000 = 0x61;
    *(volatile unsigned int *)0xCC008000 = gxData[0x14C / 4];
    *(volatile unsigned short *)((char *)gxData + 2) = 0;
}

/* Program the BP scissor-box offset: bias and halve each axis offset, pack both into a BP register, send it to the FIFO and note the last write was BP. */
void GXSetScissorBoxOffset(u32 offsetX, u32 offsetY) {
    u32 cmd = 0;

    GX_BP_SET_SCISSOROFFSET_OX(cmd, (offsetX + 342) / 2);
    GX_BP_SET_SCISSOROFFSET_OY(cmd, (offsetY + 342) / 2);
    GX_BP_SET_OPCODE(cmd, GX_BP_REG_SCISSOROFFSET);

    GX_BP_LOAD_REG(cmd);
    gxdraw->lastWriteWasXF = FALSE;
}

// Sets the hardware clipping mode (enable/disable) through the GX FIFO.
void GXSetClipMode(s32 mode) {
    register volatile unsigned char *fifo = (volatile unsigned char *)0xCC008000;
    *fifo = 0x10;
    *(volatile unsigned int *)fifo = 0x1005;
    *(volatile unsigned int *)fifo = mode;
    *(unsigned short *)((char *)__GXData + 2) = 1;
}

void __GXSetMatrixIndex(s32 index) {
    unsigned int *gxData;
    /* Write the current position/normal or texture matrix index to the GX FIFO/BP regs
       (index < 5 selects matIdx 0x30/reg 0x1018 via GXData+0x80, else 0x40/0x1019 via +0x84)
       and mark GX state dirty. */
    if (index < 5) {
        *(volatile unsigned char *)0xCC008000 = 8;
        *(volatile unsigned char *)0xCC008000 = 0x30;
        gxData = __GXData;
        *(volatile unsigned int *)0xCC008000 = gxData[0x80 / 4];
        *(volatile unsigned char *)0xCC008000 = 0x10;
        *(volatile unsigned int *)0xCC008000 = 0x1018;
        *(volatile unsigned int *)0xCC008000 = gxData[0x80 / 4];
    } else {
        *(volatile unsigned char *)0xCC008000 = 8;
        *(volatile unsigned char *)0xCC008000 = 0x40;
        gxData = __GXData;
        *(volatile unsigned int *)0xCC008000 = gxData[0x84 / 4];
        *(volatile unsigned char *)0xCC008000 = 0x10;
        *(volatile unsigned int *)0xCC008000 = 0x1019;
        *(volatile unsigned int *)0xCC008000 = gxData[0x84 / 4];
    }
    *(unsigned short *)((char *)gxData + 2) = 1;
}

/* Configure the two GX performance metrics, clearing the previous metric selections and programming the requested counters. */
void GXSetGPMetric(unsigned int perf0, unsigned int perf1) {
    unsigned int *data = __GXData;
    switch (data[0x5EC / 4]) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
    case 34:
        WGPIPE.c = 0x10;
        WGPIPE.i = 0x1006;
        WGPIPE.i = 0;
        break;
    case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20:
    case 21: case 22: case 23: case 24: case 25: case 26:
        WGPIPE.c = 0x61;
        WGPIPE.i = 0x23000000;
        break;
    case 27: case 28: case 29: case 30: case 31: case 32: case 33:
        WGPIPE.c = 0x61;
        WGPIPE.i = 0x24000000;
        break;
    case 35:
        break;
    default:
        break;
    }
    switch (data[0x5F0 / 4]) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
    case 21:
        WGPIPE.c = 0x61;
        WGPIPE.i = 0x67000000;
        break;
    case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        data[0x5F4 / 4] &= 0xFFFFFF0F;
        WGPIPE.c = 8;
        WGPIPE.c = 0x20;
        WGPIPE.i = data[0x5F4 / 4];
        break;
    case 17: case 18: case 19: case 20:
        __cpReg[3] = 0;
        break;
    case 22:
        break;
    default:
        break;
    }
    data[0x5EC / 4] = perf0;
    switch (perf0) {
    case 0:
        WGPIPE.c = 0x10; WGPIPE.i = 0x1006; WGPIPE.i = 0x273; break;
    case 1:
        WGPIPE.c = 0x10; WGPIPE.i = 0x1006; WGPIPE.i = 0x14A; break;
    case 2:
        WGPIPE.c = 0x10; WGPIPE.i = 0x1006; WGPIPE.i = 0x16B; break;
    case 3:
        WGPIPE.c = 0x10; WGPIPE.i = 0x1006; WGPIPE.i = 0x84; break;
    case 4:
        WGPIPE.c = 0x10; WGPIPE.i = 0x1006; WGPIPE.i = 0xC6; break;
    case 5:
        WGPIPE.c = 0x10; WGPIPE.i = 0x1006; WGPIPE.i = 0x210; break;
    case 6:
        WGPIPE.c = 0x10; WGPIPE.i = 0x1006; WGPIPE.i = 0x252; break;
    case 7:
        WGPIPE.c = 0x10; WGPIPE.i = 0x1006; WGPIPE.i = 0x231; break;
    case 8:
        WGPIPE.c = 0x10; WGPIPE.i = 0x1006; WGPIPE.i = 0x1AD; break;
    case 9:
        WGPIPE.c = 0x10; WGPIPE.i = 0x1006; WGPIPE.i = 0x1CE; break;
    case 34:
        WGPIPE.c = 0x10; WGPIPE.i = 0x1006; WGPIPE.i = 0x21; break;
    case 10:
        WGPIPE.c = 0x10; WGPIPE.i = 0x1006; WGPIPE.i = 0x153; break;
    case 11:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2300AE7F; break;
    case 12:
        WGPIPE.c = 0x61; WGPIPE.i = 0x23008E7F; break;
    case 13:
        WGPIPE.c = 0x61; WGPIPE.i = 0x23009E7F; break;
    case 14:
        WGPIPE.c = 0x61; WGPIPE.i = 0x23001E7F; break;
    case 15:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2300AC3F; break;
    case 16:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2300AC7F; break;
    case 17:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2300ACBF; break;
    case 18:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2300ACFF; break;
    case 19:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2300AD3F; break;
    case 20:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2300AD7F; break;
    case 21:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2300ADBF; break;
    case 22:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2300ADFF; break;
    case 23:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2300AE3F; break;
    case 24:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2300A27F; break;
    case 25:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2300A67F; break;
    case 26:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2300AA7F; break;
    case 27:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2402C0C6; break;
    case 28:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2402C16B; break;
    case 29:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2402C0E7; break;
    case 30:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2402C108; break;
    case 31:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2402C129; break;
    case 32:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2402C14A; break;
    case 33:
        WGPIPE.c = 0x61; WGPIPE.i = 0x2402C1AD; break;
    case 35:
        break;
    }
    data[0x5F0 / 4] = perf1;
    switch (perf1) {
    case 0:
        WGPIPE.c = 0x61; WGPIPE.i = 0x67000042; break;
    case 1:
        WGPIPE.c = 0x61; WGPIPE.i = 0x67000084; break;
    case 2:
        WGPIPE.c = 0x61; WGPIPE.i = 0x67000063; break;
    case 3:
        WGPIPE.c = 0x61; WGPIPE.i = 0x67000129; break;
    case 8:
        WGPIPE.c = 0x61; WGPIPE.i = 0x67000252; break;
    case 21:
        WGPIPE.c = 0x61; WGPIPE.i = 0x67000021; break;
    case 4:
        WGPIPE.c = 0x61; WGPIPE.i = 0x6700014B; break;
    case 5:
        WGPIPE.c = 0x61; WGPIPE.i = 0x6700018D; break;
    case 6:
        WGPIPE.c = 0x61; WGPIPE.i = 0x670001CF; break;
    case 7:
        WGPIPE.c = 0x61; WGPIPE.i = 0x67000211; break;
    case 9:
        data[0x5F4 / 4] = GX_BITSET(data[0x5F4 / 4], 24, 4, 2); WGPIPE.c = 8; WGPIPE.c = 0x20; WGPIPE.i = data[0x5F4 / 4]; break;
    case 10:
        data[0x5F4 / 4] = GX_BITSET(data[0x5F4 / 4], 24, 4, 3); WGPIPE.c = 8; WGPIPE.c = 0x20; WGPIPE.i = data[0x5F4 / 4]; break;
    case 11:
        data[0x5F4 / 4] = GX_BITSET(data[0x5F4 / 4], 24, 4, 4); WGPIPE.c = 8; WGPIPE.c = 0x20; WGPIPE.i = data[0x5F4 / 4]; break;
    case 12:
        data[0x5F4 / 4] = GX_BITSET(data[0x5F4 / 4], 24, 4, 5); WGPIPE.c = 8; WGPIPE.c = 0x20; WGPIPE.i = data[0x5F4 / 4]; break;
    case 13:
        data[0x5F4 / 4] = GX_BITSET(data[0x5F4 / 4], 24, 4, 6); WGPIPE.c = 8; WGPIPE.c = 0x20; WGPIPE.i = data[0x5F4 / 4]; break;
    case 14:
        data[0x5F4 / 4] = GX_BITSET(data[0x5F4 / 4], 24, 4, 7); WGPIPE.c = 8; WGPIPE.c = 0x20; WGPIPE.i = data[0x5F4 / 4]; break;
    case 15:
        data[0x5F4 / 4] = GX_BITSET(data[0x5F4 / 4], 24, 4, 9); WGPIPE.c = 8; WGPIPE.c = 0x20; WGPIPE.i = data[0x5F4 / 4]; break;
    case 16:
        data[0x5F4 / 4] = GX_BITSET(data[0x5F4 / 4], 24, 4, 8); WGPIPE.c = 8; WGPIPE.c = 0x20; WGPIPE.i = data[0x5F4 / 4]; break;
    case 17:
        __cpReg[3] = 2; break;
    case 18:
        __cpReg[3] = 3; break;
    case 19:
        __cpReg[3] = 4; break;
    case 20:
        __cpReg[3] = 5; break;
    case 22:
        break;
    }
    *(unsigned short *)((char *)data + 2) = 0;
}

/* Clear the four GP (graphics processor) metric counters: writing 4 to CP's
 * clear-status register (__cpReg[2], offset 0x4) resets them. */
void GXClearGPMetric(void) {
    __cpReg[2] = 4;
}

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

/* Reads the four GX GP metric counters out of the CP registers. Each counter is
 * a 32-bit count held in two 16-bit registers, so the high half is read again
 * after the low half and the pair is only taken once two reads of the high
 * half agree - the count cannot be torn by a carry between the two reads.
 * The counters come back rotated: count0/count1 get CP counters 2 and 3,
 * count2/count3 get CP counters 0 and 1.
 * REXE01's symbol table names this KPADSetBtnRepeat, but it is GX code: the
 * neighbour above, GXClearGPMetric, is what clears these counters. */
void KPADSetBtnRepeat(u32 *count0, u32 *count1, u32 *count2, u32 *count3) {
    {
        unsigned int low, previous, high;
        volatile unsigned short *cp = __cpReg;
        high = cp[CP_GP_COUNT0_HI];
        for (;;) {
            previous = high;
            low = cp[CP_GP_COUNT0_LO];
            high = cp[CP_GP_COUNT0_HI];
            if (high == previous) break;
        }
        *count2 = (high << 16) | low;
    }
    {
        unsigned int low, previous, high;
        volatile unsigned short *cp = __cpReg;
        high = cp[CP_GP_COUNT1_HI];
        for (;;) {
            previous = high;
            low = cp[CP_GP_COUNT1_LO];
            high = cp[CP_GP_COUNT1_HI];
            if (high == previous) break;
        }
        *count3 = (high << 16) | low;
    }
    {
        unsigned int low, previous, high;
        volatile unsigned short *cp = __cpReg;
        high = cp[CP_GP_COUNT2_HI];
        for (;;) {
            previous = high;
            low = cp[CP_GP_COUNT2_LO];
            high = cp[CP_GP_COUNT2_HI];
            if (high == previous) break;
        }
        *count0 = (high << 16) | low;
    }
    {
        unsigned int low, previous, high;
        volatile unsigned short *cp = __cpReg;
        high = cp[CP_GP_COUNT3_HI];
        for (;;) {
            previous = high;
            low = cp[CP_GP_COUNT3_LO];
            high = cp[CP_GP_COUNT3_HI];
            if (high == previous) break;
        }
        *count1 = (high << 16) | low;
    }
}
typedef struct { unsigned int unk[9]; unsigned char unk24[3]; } GXSetCPUFifoObj;
