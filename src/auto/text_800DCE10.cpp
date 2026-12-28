// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <string.h>

extern void *sHbmTextAllocator;
extern "C" void *MEMAllocFromAllocator(void *, u32);
extern "C" void MEMFreeToAllocator(void *, void *);
extern "C" u16 countWideStringChars(const u16 *);

struct DD70CVTab {
    virtual void v00(){} virtual void v01(){} virtual void v02(){} virtual void v03(){}
    virtual void v04(){} virtual void v05(){} virtual void v06(){} virtual void v07(){}
    virtual void v08(){} virtual void v09(){} virtual void v10(){} virtual void v11(){}
    virtual void v12(){} virtual void v13(){} virtual void v14(){} virtual void v15(){}
    virtual void v16(){} virtual void v17(){} virtual void v18(){} virtual void v19(){}
    virtual void v20(){} virtual void v21(){}
    virtual void call() {}
};

extern "C" void ResourceAccessorVtable(void);
extern const char sFileNameLytTextBox[];
extern const char sAssertIdxLtVertexColorMax[];
extern const char sAssertIdxLtAnimTargetVertexColorMax[];
extern const char sAssertTypeLtTextColorMaxGet[];
extern const char sAssertFileTextBoxHGet[];
extern const char sAssertFileTextBoxHSet[];
extern const char sAssertTypeLtTextColorMaxSet[];
extern "C" s32 fn_80128668(void);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *);
extern "C" void Warning__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *, ...);
extern const char sLytTextBoxMsgs[];

extern "C" u64 GetVtxPos__Q34nw4r3lyt4PaneCFv(void *);
extern "C" void __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_80111BB8(void *, s32);
extern f32 sFltHalf;
extern f32 sFltOne;
extern f32 sFltZero;
extern "C" void SetCursor__Q36nw4hbm2ut10CharWriterFff(void *, f32, f32);
extern "C" void textBoxMeasureString(f32 *arg0, void *arg1, const u16 *arg2, s32 arg3, f32 arg4);
#define PTRCHECK(p, line, off) { \
    int c0 = 1, c1 = 1, c2 = 1, c3 = 1, c4 = 1, c5 = 1; \
    u32 hi = (u32)(p) & 0xFF000000; \
    if ((hi != 0x80000000U) && (((u32)(p) & 0xFF800000) != 0x81000000U)) c5 = 0; \
    if ((!c5) && (((u32)(p) & 0xF8000000) != 0x90000000U)) c4 = 0; \
    if ((!c4) && (hi != 0xC0000000U)) c3 = 0; \
    if ((!c3) && (((u32)(p) & 0xFF800000) != 0xC1000000U)) c2 = 0; \
    if ((!c2) && (((u32)(p) & 0xF8000000) != 0xD0000000U)) c1 = 0; \
    if ((!c1) && (((u32)(p) & 0xFFFFC000) != 0xE0000000U)) c0 = 0; \
    if (!c0) ((void (*)(const char *, s32, const char *, ...))Panic__Q26nw4hbm2dbFPCciPCce)(msg + 0x10, line, msg + off, p); }
/* nw4hbm::db::Panic: the declaration above takes no varargs, so the calls go
 * through this cast (the file's pointer checks use it the same way). */
#define PANIC ((void (*)(const char *, s32, const char *, ...))Panic__Q26nw4hbm2dbFPCciPCce)
/* nw4hbm::db::Warning, spelled the same way (its declaration above already
 * takes varargs, but the calls in this file all go through the cast). */
#define WARNING ((void (*)(const char *, s32, const char *, ...))Warning__Q26nw4hbm2dbFPCciPCce)

struct Vec2f { f32 x, y; };
struct CWBuf {
    u32 a, b;
    u8 c[0x18];
    u32 d;
    f64 e, f;
    u32 g;
    f64 h;
    u16 i;
    u8 j, k;
    f32 l;
    u32 m;
    f32 n, o;
    u32 p, q, r;
};
extern "C" unsigned long sTextLineBreakCode;
/* nw4hbm::ut::Rect, as the text helpers pass it around: left, top, right, bottom. */
struct Rect { f32 left, top, right, bottom; };

#define FLOAT_ZERO      sFltZero  /* the 0.0f these helpers share */
#define LINE_BREAK_CODE sTextLineBreakCode  /* wchar_t 0x0a00: TextBox's line break */
extern "C" s32 fn_800DDDF4(f32 *arg0_ptr, void *arg1_ptr, const u16 *arg2_ptr, s32 arg3, u8 *arg4, f32 farg0);
struct SoundEntry60 {
    u8 b[32];
    s32 w[8];
    u8 c[4];
    f32 f0;
    s32 i0;
    f32 f1;
    f32 f2;
    s32 i1, i2, i3;
};

/* CodeWarrior's "delete" helper for destructors (nw4hbm::lyt classes call it at
 * the end of their __dt__): frees `object` with the game's heap free
 * (fn_80128668 -> MemFreeRing(obj, 3), "MemFree") when the destructor ran with
 * the deleting flag set.  The free is declared argument-less above, so the
 * pointer stays in r3 for the tail call. */
/* CodeWarrior deleting-destructor helper: free the object through the heap free when deleting, then return it. */ extern "C" void *deleteObjectIfDeleting7(void *self, s32 deleteFlag) {
    if (self != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return self;
}

/* Install the ResourceAccessor vtable pointer (ResourceAccessorVtable) at the start of the object, as nw4hbm::lyt::ArcResourceAccessor's base-class construction helper. */ extern "C" void installResourceAccessorVtable(void **this_) {
    /* Base-class construction helper for nw4hbm::lyt::ArcResourceAccessor: install the ResourceAccessor vtable pointer (ResourceAccessorVtable) at the start of the object. */
    *this_ = (void *)&ResourceAccessorVtable;
}

/* Default status callback for the nw4hbm text helpers: always reports zero (false / no error) to its caller. */
extern "C" s32 defaultStatusCallback(void) { return 0; }

/* Clamps four signed 16-bit color channels to 0..255, stores them as bytes and writes the packed 32-bit ut::Color to dst. */ extern "C" void packColorMapping(void *dst, const void *src) {
    /* Clamp four signed 16-bit color channels to 0..255, store as bytes, and
     * write the packed 32-bit value to dst (used by nw4hbm::lyt::TextBox). */
    const s16 *channels = (const s16 *)src;
    volatile u8 packedBytes[4];
    s16 channel;

    channel = channels[0];
    packedBytes[0] = (u8)((channel < 0) ? 0 : (channel > 255) ? 255 : channel);
    channel = channels[1];
    packedBytes[1] = (u8)((channel < 0) ? 0 : (channel > 255) ? 255 : channel);
    channel = channels[2];
    packedBytes[2] = (u8)((channel < 0) ? 0 : (channel > 255) ? 255 : channel);
    channel = channels[3];
    packedBytes[3] = (u8)((channel < 0) ? 0 : (channel > 255) ? 255 : channel);
    *(u32 *)dst = *(const volatile u32 *)packedBytes;
}

extern "C" void *fn_8002F53C(void *, void *, void *, s32, s32);
extern "C" void fn_800D7F6C(s32 *);
extern "C" void *__ct__Q36nw4hbm3lyt4PaneFPCQ46nw4hbm3lyt3res4Pane(void *, const void *);
extern "C" void *__ct__Q36nw4hbm3lyt8MaterialFPCQ46nw4hbm3lyt3res8MaterialRCQ36nw4hbm3lyt11ResBlockSet(void *, const void *, const void *);
extern "C" void *__ct__Q36nw4hbm2ut7ResFontFRCQ36nw4hbm2ut7ResFont(void *);
extern "C" s32 SetResource__Q36nw4hbm2ut7ResFontFPv(void *, void *);
#pragma push
#pragma small_data off

#pragma pop
extern const char sAssertMsgPointerMustNotBeNull[];
extern "C" void *__dt__Q36nw4hbm3lyt4PaneFv(void *, s32);
extern "C" void __array_delete(void *, void *, s32, s32);
extern f32 sFltZero;
extern char sVtableTextBox[];
extern void deleteCppObjectElement(void);
#pragma push
#pragma processor 750

#pragma pop

extern "C" void GetVtxColor__Q36nw4hbm3lyt7TextBoxCFUl(void *this_ptr, void *arg1, u32 index);
extern "C" void GetTextColor__Q36nw4hbm3lyt7TextBoxCFUl(void *this_ptr, const void *src, u32 index);
extern "C" void SetTextColor__Q36nw4hbm3lyt7TextBoxFUlQ36nw4hbm2ut5Color(void *this_ptr, u32 index, const void *color);
extern "C" void SetVtxColor__Q36nw4hbm3lyt7TextBoxFUlQ36nw4hbm2ut5Color(void *this_ptr, u32 index, const void *color);

extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *) __attribute__((noreturn));

extern "C" void fn_80111B64(void *);
extern "C" void SetFont__Q36nw4hbm2ut10CharWriterFRCQ36nw4hbm2ut4Font(void *, void *);
extern "C" void SetFontSize__Q36nw4hbm2ut10CharWriterFff(void *, f32, f32);
extern "C" void SetCursorX__Q36nw4hbm2ut10CharWriterFf_80111D88(void *, f32);
extern "C" void SetCursorX__Q36nw4hbm2ut10CharWriterFf_80111EAC(void *, f32);
extern "C" void SetCursorX__Q36nw4hbm2ut10CharWriterFf(void *, f32);
extern "C" void MultipleAlpha__Q34nw4r3lyt6detailFQ34nw4r2ut5ColorUc(u32 *, u32 *, u8);
extern "C" void SetGradationMode__Q36nw4hbm2ut10CharWriterFQ46nw4hbm2ut10CharWriter13GradationMode(void *, s32);
extern "C" void SetTextColor__Q36nw4hbm2ut10CharWriterFQ36nw4hbm2ut5ColorQ36nw4hbm2ut5Color(void *, u32 *, u32 *);
extern "C" void SetColorMapping__Q36nw4hbm2ut10CharWriterFQ36nw4hbm2ut5ColorQ36nw4hbm2ut5Color(void *, u32 *, u32 *);
extern "C" void SetFont__Q36nw4hbm2ut10CharWriterFRCQ36nw4hbm2ut4Font_80112200(void *, void *);
extern "C" void SetupGX__Q36nw4hbm2ut10CharWriterFv(void *);
extern "C" void textWriterPrint(void *, const u16 *, s32);
extern "C" void charWriterWriteString(void *, void *);
extern "C" void calcTextBoxRect(f32 *arg0, u8 *arg1, void *arg2);

extern "C" s32 fn_800DDDF4(f32 *arg0_ptr, void *arg1_ptr, const u16 *arg2_ptr, s32 arg3, u8 *arg4, f32 farg0) {

extern void GetCharStrmReader__Q36nw4hbm2ut4FontCFv(void*,u32);
extern s32 GetFont__Q36nw4hbm2ut10CharWriterCFv(s32);
extern void **GetFont__Q36nw4hbm2ut10CharWriterCFv_80112410(s32);
extern f32 GetScaleH__Q36nw4hbm2ut10CharWriterCFv(s32),GetScaleH__Q36nw4hbm2ut10CharWriterCFv_80105C2C(s32),GetScaleH__Q36nw4hbm2ut10CharWriterCFv_80106658(s32),GetScaleH__Q36nw4hbm2ut10CharWriterCFv_80111FD0(s32);
extern s32 IsWidthFixed__Q36nw4hbm2ut10CharWriterCFv(s32);
extern void SetCursorX__Q36nw4hbm2ut10CharWriterFf(s32,f32);
extern s32 fn_8002F72C(void*,const void*);
extern u16 fn_8002F768(s32*);
extern f32 GetGlyphWidth__Q36nw4hbm2ut10CharWriterCFv(s32);
extern f32 sFltZero;
extern const char sLytTextBoxMsgs[],sMsgReadFuncEqReadNextChar[],sFileCharStrmReaderHReadFunc[],sMsgStreamPtrError[],sFileCharStrmReaderHStream[],sMsgStreamAlignmentError[],sFileCharStrmReaderHAlign[],sMsgReaderThisPtrErrorA[],sFileCharStrmReaderHThisA[],sMsgReaderThisPtrErrorB[],sFileCharStrmReaderHThisB[],nw4hbmPointerErrorMsg[],sFileCharStrmReaderHCursor[];
class Reader { public: s32 cursor; u16 (Reader::*next)(); };
Reader reader;
struct Context { s32 writer,str; u32 x,y; s32 flags; } context;
class Font { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual s32 ascent(); virtual void x0(); virtual void x1(); virtual void x2(); virtual void x3(); virtual s32 width(u16); };
class Processor { public: virtual void d0(); virtual void d1(); virtual s32 rectCall(f32*,u16,Context*); };
const char *base = sLytTextBoxMsgs;
struct Rect { f32 left,top,right,bottom; } saved;
f32 rect[4];

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f27;
    f32 temp_f28;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_r25;
    s32 var_r3_3;
    f32 var_f1_5;
    f32 var_f1_6;
    f32 var_f2;
    f32 var_f31;
    s32 temp_r10;
    s32 temp_r11;
    s32 temp_r11_2;
    s32 temp_r14;
    s32 var_r7;
    s32 temp_r22;
    s32 temp_r23;
    s32 temp_r24;
    register f32 var_f1_3;
    u32 temp_r3;
    s32 temp_r3_3;
    register s32 temp_r3_4;
    s32 var_r9_6;
    s32 temp_r3_6;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 temp_r7;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r10;
    s32 var_r10_2;
    s32 var_r10_3;
    s32 var_r21;
    s32 var_r3;
    s32 var_r3_2;
    f32 var_f1_4;
    s32 var_r3_4;
    s32 var_r3_5;
    unsigned var_r3_6;
    s32 var_r3_7;
    register s32 var_r3_8;
    s32 var_r4;
    s32 var_r4_2;
    unsigned long var_r4_3;
    s32 var_r4_4;
    s32 var_r4_5;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r5_3;
    unsigned var_r5_4;
    s32 var_r5_5;
    s32 var_r5_6;
    s32 var_r5_7;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    s32 var_r6_5;
    s32 var_r6_6;
    s32 var_r7_4;
    s32 temp_r20;
    register s32 var_r7_2;
    s32 var_r7_3;
    s32 var_r6_7;
    s32 var_r7_5;
    long var_r7_6;
    s32 var_r8;
    register s32 var_r9_2;
    s32 var_r8_3;
    s32 var_r8_4;
    s32 var_r8_5;
    s32 var_r8_6;
    s32 var_r9;
    s32 var_r8_2;
    u16 var_r26;
    s32 var_r9_4;
    s32 var_r9_5;
    s32 var_r9_7;
    s32 var_r9_3;
    u32 temp_r31;
    s32 temp_r30;
    u32 temp_r3_2;
    u32 temp_r3_7;

    temp_r11 = ((s32)arg1_ptr) & 0xFF000000;
    var_r5 = 1;
    var_r6 = 1;
    var_r7 = 1;
    var_r8 = 1;
    var_r9 = 1;
    var_r10 = 1;
    if (((u32) (temp_r11) != 0x80000000U) && ((u32) ((((s32)arg1_ptr) & 0xFF800000)) != 0x81000000U)) {
        var_r10 = 0;
    }
    if ((var_r10 == 0) && ((u32) ((((s32)arg1_ptr) & 0xF8000000)) != 0x90000000U)) {
        var_r9 = 0;
    }
    if ((!var_r9) && ((u32) (temp_r11) != 0xC0000000U)) {
        var_r8 = 0;
    }
    if ((var_r8 == 0) && ((u32) ((((s32)arg1_ptr) & 0xFF800000)) != 0xC1000000U)) {
        var_r7 = 0;
    }
    if ((var_r7 == 0) && ((u32) ((((s32)arg1_ptr) & 0xF8000000)) != 0xD0000000U)) {
        var_r6 = 0;
    }
    if ((var_r6 == 0) && ((u32) ((((s32)arg1_ptr) & 0xFFFFC000)) != 0xE0000000U)) {
        var_r5 = 0;
    }
    if (var_r5 == 0) {
        ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(base + 0x10, 0x47, base + 0x194, ((s32)arg1_ptr));
    }
    temp_r10 = ((s32)arg0_ptr) & 0xFF000000;
    var_r4 = 1;
    var_r7_2 = 1;
    var_r5_2 = 1;
    var_r6_2 = 1;
    var_r9_2 = 1;
    var_r8_2 = 1;
    if (((u32) (temp_r10) != 0x80000000U) && ((u32) ((((s32)arg0_ptr) & 0xFF800000)) != 0x81000000U)) {
        var_r9_2 = 0;
    }
    if ((var_r9_2 == 0) && ((u32) ((((s32)arg0_ptr) & 0xF8000000)) != 0x90000000U)) {
        var_r8_2 = 0;
    }
    if ((var_r8_2 == 0) && ((u32) (temp_r10) != 0xC0000000U)) {
        var_r7_2 = 0;
    }
    if ((var_r7_2 == 0) && ((u32) ((((s32)arg0_ptr) & 0xFF800000)) != 0xC1000000U)) {
        var_r6_2 = 0;
    }
    if ((var_r6_2 == 0) && ((u32) ((((s32)arg0_ptr) & 0xF8000000)) != 0xD0000000U)) {
        var_r5_2 = 0;
    }
    if ((var_r5_2 == 0) && ((u32) ((((s32)arg0_ptr) & 0xFFFFC000)) != 0xE0000000U)) {
        var_r4 = 0;
    }
    if (var_r4 == 0) {
        ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(base + 0x10, 0x48, base + 0x240, ((s32)arg0_ptr));
    }
    temp_r14 = ((s32)arg2_ptr) & 0xFF000000;
    var_r4_2 = 1;
    var_r5_3 = 1;
    var_r6_3 = 1;
    var_r7_3 = 1;
    var_r8_3 = 1;
    var_r9_3 = 1;
    if (((u32) (temp_r14) != 0x80000000U) && ((u32) ((((s32)arg2_ptr) & 0xFF800000)) != 0x81000000U)) {
        var_r9_3 = 0;
    }
    if ((var_r9_3 == 0) && ((u32) ((((s32)arg2_ptr) & 0xF8000000)) != 0x90000000U)) {
        var_r8_3 = 0;
    }
    if ((!var_r8_3) && ((u32) (temp_r14) != 0xC0000000U)) {
        var_r7_3 = 0;
    }
    if ((var_r7_3 == 0) && ((u32) ((((s32)arg2_ptr) & 0xFF800000)) != 0xC1000000U)) {
        var_r6_3 = 0;
    }
    if ((var_r6_3 == 0) && ((u32) ((((s32)arg2_ptr) & 0xF8000000)) != 0xD0000000U)) {
        var_r5_3 = 0;
    }
    if ((var_r5_3 == 0) && ((u32) ((((s32)arg2_ptr) & 0xFFFFC000)) != 0xE0000000U)) {
        var_r4_2 = 0;
    }
    if (var_r4_2 == 0) {
        ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(base + 0x10, 0x49, base + 0x1D0, ((s32)arg2_ptr));
    }
    if (0 > arg3) {
        ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(base + 0x10, 0x4A, base + 0x208, arg3, 0);
    }
    context.writer = ((s32)arg1_ptr);
    context.x = 0;
    context.y = 0;
    context.flags = 0;
    context.str = ((s32)arg2_ptr);
    temp_r3_3 = GetFont__Q36nw4hbm2ut10CharWriterCFv(((s32)arg1_ptr));
    temp_r11_2 = temp_r3_3 & 0xFF000000;
    var_f31 = sFltZero;
    var_r21 = 0;
    var_r5_4 = 1;
    var_r6_4 = 1;
    var_r7_4 = 1;
    var_r8_4 = 1;
    var_r9_4 = 1;
    var_r10_2 = 1;
    if (((u32) (temp_r11_2) != 0x80000000U) && ((u32) ((temp_r3_3 & 0xFF800000)) != 0x81000000U)) {
        var_r10_2 = 0;
    }
    if (((unsigned)var_r10_2 == 0) && ((u32) ((temp_r3_3 & 0xF8000000)) != 0x90000000U)) {
        var_r9_4 = 0;
    }
    if ((var_r9_4 == 0) && ((u32) (temp_r11_2) != 0xC0000000U)) {
        var_r8_4 = 0;
    }
    if ((var_r8_4 == 0) && ((u32) ((temp_r3_3 & 0xFF800000)) != 0xC1000000U)) {
        var_r7_4 = 0;
    }
    if ((var_r7_4 == 0) && ((u32) ((temp_r3_3 & 0xF8000000)) != 0xD0000000U)) {
        var_r6_4 = 0;
    }
    if ((var_r6_4 == 0) && ((u32) ((temp_r3_3 & 0xFFFFC000)) != 0xE0000000U)) {
        var_r5_4 = 0;
    }
    if (var_r5_4 == 0) {
        ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(base + 0x10, 0x53, base + 0x278, temp_r3_3);
    }
    GetCharStrmReader__Q36nw4hbm2ut4FontCFv(&reader.cursor, (u32)temp_r3_3);
    var_r4_3 = 1;
    temp_r25 = (s32) &reader.cursor & 0xFF000000;
    var_r5_5 = 1;
    var_r6_5 = 1;
    var_r7_5 = 1;
    var_r8_5 = 1;
    var_r9_5 = 1;
    if (((u32) (temp_r25) != 0x80000000U) && ((u32) (((s32) &reader.cursor & 0xFF800000)) != 0x81000000U)) {
        var_r9_5 = 0;
    }
    if ((var_r9_5 == 0) && ((u32) (((s32) &reader.cursor & 0xF8000000)) != 0x90000000U)) {
        var_r8_5 = 0;
    }
    if ((var_r8_5 == 0) && ((u32) (temp_r25) != 0xC0000000U)) {
        var_r7_5 = 0;
    }
    if ((var_r7_5 == 0) && ((u32) (((s32) &reader.cursor & 0xFF800000)) != 0xC1000000U)) {
        var_r6_5 = 0;
    }
    if ((var_r6_5 == 0) && ((u32) (((s32) &reader.cursor & 0xF8000000)) != 0xD0000000U)) {
        var_r5_5 = 0;
    }
    if ((var_r5_5 == 0) && ((u32) (((s32) &reader.cursor & 0xFFFFC000)) != 0xE0000000U)) {
        var_r4_3 = 0;
    }
    if (var_r4_3 == 0) {
        ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileCharStrmReaderHThisB, 0x44, sMsgReaderThisPtrErrorB, (s32) &reader.cursor);
    }
    temp_r20 = reader.cursor;
    *(f32*)(((s32)arg0_ptr) + 0) = (f32) sFltZero;
    *(f32*)(((s32)arg0_ptr) + 8) = (f32) sFltZero;
    var_f1 = GetGlyphWidth__Q36nw4hbm2ut10CharWriterCFv(((s32)arg1_ptr));
    var_f1 = (sFltZero > var_f1) ? var_f1 : sFltZero;
    *(f32*)(((s32)arg0_ptr) + 4) = var_f1;
    var_f1_2 = GetGlyphWidth__Q36nw4hbm2ut10CharWriterCFv(((s32)arg1_ptr));
    var_f1_2 = (sFltZero < var_f1_2) ? var_f1_2 : sFltZero;
    *(f32*)(((s32)arg0_ptr) + 0xC) = var_f1_2;
    var_r6_6 = 0;
    *arg4 = 0;
    if (((u32) (temp_r25) == 0x80000000U) || ((((u32) (((s32) &reader.cursor & 0xFF800000)) == 0x81000000U) != 0)) || (temp_r3_4 = (s32) &reader.cursor & 0xF8000000, (((u32) (temp_r3_4) == 0x90000000U) != 0)) || ((u32) (temp_r25) == 0xC0000000U) || ((u32) (((s32) &reader.cursor & 0xFF800000)) == 0xC1000000U) || ((u32) (temp_r3_4) == 0xD0000000U) || ((u32) (((s32) &reader.cursor & 0xFFFFC000)) == 0xE0000000U)) {
        var_r6_6 = 1;
    }
    if (var_r6_6 == 0) {
        ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileCharStrmReaderHThisA, 0x3B, sMsgReaderThisPtrErrorA, (s32) &reader.cursor);
    }
    if (((s32)arg2_ptr) & 1) {
        ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileCharStrmReaderHAlign, 0x3C, sMsgStreamAlignmentError, ((s32)arg2_ptr));
    }
    var_r5_6 = 0;
    if (((u32) (temp_r14) == 0x80000000U) || (temp_r4_2 = ((s32)arg2_ptr) & 0xFF800000, (((u32) (temp_r4_2) == 0x81000000U) != 0)) || ((((u32) ((((s32)arg2_ptr) & 0xF8000000)) == 0x90000000U) != 0)) || ((u32) (temp_r14) == 0xC0000000U) || ((u32) (temp_r4_2) == 0xC1000000U) || ((u32) ((((s32)arg2_ptr) & 0xF8000000)) == 0xD0000000U) || ((u32) ((((s32)arg2_ptr) & 0xFFFFC000)) == 0xE0000000U)) {
        var_r5_6 = 1;
    }
    if (var_r5_6 == 0) {
        ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileCharStrmReaderHStream, 0x3D, sMsgStreamPtrError, ((s32)arg2_ptr));
    }
    if (fn_8002F72C(&reader.next, base) != 0) {
        ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileCharStrmReaderHReadFunc, 0x3E, sMsgReadFuncEqReadNextChar);
    }
    reader.cursor = ((s32)arg2_ptr);
    saved.left = *(f32*)((arg0_ptr) + 0);
    var_r6_7 = 0;
    saved.top = *(f32*)(((s32)arg0_ptr) + 4);
    saved.right = *(f32*)(((s32)arg0_ptr) + 8);
    saved.bottom = *(f32*)(((s32)arg0_ptr) + 0xC);
    if (((u32) (temp_r25) == 0x80000000U) || ((((u32) (((s32) &reader.cursor & 0xFF800000)) == 0x81000000U) != 0)) || (temp_r3_6 = (s32) &reader.cursor & 0xF8000000, (((u32) (temp_r3_6) == 0x90000000U) != 0)) || ((u32) (temp_r25) == 0xC0000000U) || ((u32) (((s32) &reader.cursor & 0xFF800000)) == 0xC1000000U) || ((u32) (temp_r3_6) == 0xD0000000U) || ((u32) (((s32) &reader.cursor & 0xFFFFC000)) == 0xE0000000U)) {
        var_r6_7 = 1;
    }
    if (var_r6_7 == 0) {
        ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileCharStrmReaderHCursor, 0x4A, nw4hbmPointerErrorMsg, (s32) &reader.cursor);
    }
    var_r26 = fn_8002F768(&reader.cursor);
    temp_f27 = sFltZero;
    temp_r24 = (s32) &reader.cursor & 0xFF800000;
    temp_r23 = (s32) &reader.cursor & 0xF8000000;
    temp_r22 = (s32) &reader.cursor & 0xFFFFC000;
    temp_r31 = temp_r25;
loop_262:
    var_r3 = 0;
    if ((temp_r31 == 0x80000000U) || ((u32) (temp_r24) == 0x81000000U) || ((u32) (temp_r23) == 0x90000000U) || ((u32) (temp_r25) == 0xC0000000U) || ((u32) (temp_r24) == 0xC1000000U) || ((u32) (temp_r23) == 0xD0000000U) || ((u32) (temp_r22) == 0xE0000000U)) {
        var_r3 = 1;
    }
    if (var_r3 == 0) {
        ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileCharStrmReaderHThisB, 0x44, sMsgReaderThisPtrErrorB, (s32) &reader.cursor);
    }
    temp_r3_7 = reader.cursor - ((s32)arg2_ptr);
    if (temp_r3_7 / 2 > arg3) {
        goto block_273;
    }
    if ((s32) var_r26 < 0x20) {
        rect[0] = var_f31;
        var_r3_2 = 0;
        rect[1] = temp_f27;
        rect[2] = temp_f27;
        rect[3] = temp_f27;
        if (((u32) (temp_r25) == 0x80000000U) || ((u32) (temp_r24) == 0x81000000U) || ((u32) (temp_r23) == 0x90000000U) || ((u32) (temp_r25) == 0xC0000000U) || ((u32) (temp_r24) == 0xC1000000U) || ((u32) (temp_r23) == 0xD0000000U) || ((u32) (temp_r22) == 0xE0000000U)) {
            var_r3_2 = 1;
        }
        if (var_r3_2 == 0) {
            ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileCharStrmReaderHThisB, 0x44, sMsgReaderThisPtrErrorB, (s32) &reader.cursor);
        }
        context.str = reader.cursor;
        context.flags = var_r21 == 0;
        SetCursorX__Q36nw4hbm2ut10CharWriterFf(((s32)arg1_ptr), var_f31);
        temp_r30 = ((Processor*)GetFont__Q36nw4hbm2ut10CharWriterCFv_80112410(((s32)arg1_ptr)))->rectCall(rect, var_r26, &context);
        var_r0 = 1;
        var_r3_3 = 1;
        temp_r7 = context.str & 0xFF000000;
        var_r4_4 = 1;
        var_r5_7 = 1;
        var_r9_6 = 1;
        var_r10_3 = 1;
        if (((u32) (temp_r7) != 0x80000000U) && ((u32) ((context.str & 0xFF800000)) != 0x81000000U)) {
            var_r10_3 = 0;
        }
        if ((var_r10_3 == 0) && ((u32) ((context.str & 0xF8000000)) != 0x90000000U)) {
            var_r9_6 = 0;
        }
        if ((var_r9_6 == 0) && ((u32) (temp_r7) != 0xC0000000U)) {
            var_r5_7 = 0;
        }
        if ((var_r5_7 == 0) && ((u32) ((context.str & 0xFF800000)) != 0xC1000000U)) {
            var_r4_4 = 0;
        }
        if ((var_r4_4 == 0) && ((u32) ((context.str & 0xF8000000)) != 0xD0000000U)) {
            var_r3_3 = 0;
        }
        if ((var_r3_3 == 0) && ((u32) ((context.str & 0xFFFFC000)) != 0xE0000000U)) {
            var_r0 = 0;
        }
        if (var_r0 == 0) {
            ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(base + 0x10, 0x7B, base + 0x2B0);
        }
        var_r3_4 = 0;
        if (((u32) (temp_r25) == 0x80000000U) || ((u32) (temp_r24) == 0x81000000U) || ((u32) (temp_r23) == 0x90000000U) || ((u32) (temp_r25) == 0xC0000000U) || ((u32) (temp_r24) == 0xC1000000U) || ((u32) (temp_r23) == 0xD0000000U) || ((u32) (temp_r22) == 0xE0000000U)) {
            var_r3_4 = 1;
        }
        if (var_r3_4 == 0) {
            ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileCharStrmReaderHThisA, 0x3B, sMsgReaderThisPtrErrorA, (s32) &reader.cursor);
        }
        if (context.str & 1) {
            ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileCharStrmReaderHAlign, 0x3C, sMsgStreamAlignmentError, context.str);
        }
        temp_r5 = context.str & 0xFF000000;
        var_r0_2 = 1;
        var_r3_5 = 1;
        var_r7_6 = 1;
        var_r4_5 = 1;
        var_r8_6 = 1;
        var_r9_7 = 1;
        if (((u32) (temp_r5) != 0x80000000U) && ((u32) ((context.str & 0xFF800000)) != 0x81000000U)) {
            var_r9_7 = 0;
        }
        if ((var_r9_7 == 0) && ((u32) ((context.str & 0xF8000000)) != 0x90000000U)) {
            var_r8_6 = 0;
        }
        if ((var_r8_6 == 0) && ((u32) (temp_r5) != 0xC0000000U)) {
            var_r7_6 = 0;
        }
        if ((var_r7_6 == 0) && ((u32) ((context.str & 0xFF800000)) != 0xC1000000U)) {
            var_r4_5 = 0;
        }
        if ((var_r4_5 == 0) && ((u32) ((context.str & 0xF8000000)) != 0xD0000000U)) {
            var_r3_5 = 0;
        }
        if ((var_r3_5 == 0) && ((u32) ((context.str & 0xFFFFC000)) != 0xE0000000U)) {
            var_r0_2 = 0;
        }
        if (var_r0_2 == 0) {
            ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileCharStrmReaderHStream, 0x3D, sMsgStreamPtrError, context.str);
        }
        if (fn_8002F72C(&reader.next, sLytTextBoxMsgs) != 0) {
            ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileCharStrmReaderHReadFunc, 0x3E, sMsgReadFuncEqReadNextChar);
        }
        reader.cursor = context.str;
        var_f1_3 = rect[0];
        temp_f0 = *(f32*)(((s32)arg0_ptr) + 0);
        var_f1_3 = (temp_f0 > var_f1_3) ? var_f1_3 : temp_f0;
        *(f32*)(((s32)arg0_ptr) + 0) = var_f1_3;
        temp_f0_2 = *(f32*)(((s32)arg0_ptr) + 4);
        var_f1_4 = rect[1];
        var_f1_4 = (temp_f0_2 > var_f1_4) ? var_f1_4 : temp_f0_2;
        *(f32*)(((s32)arg0_ptr) + 4) = var_f1_4;
        temp_f0_3 = *(f32*)(((s32)arg0_ptr) + 8);
        var_f1_5 = rect[2];
        var_f1_5 = (temp_f0_3 < var_f1_5) ? var_f1_5 : temp_f0_3;
        *(f32*)(((s32)arg0_ptr) + 8) = var_f1_5;
        temp_f0_4 = *(f32*)(((s32)arg0_ptr) + 0xC);
        var_f1_6 = rect[3];
        var_f1_6 = (temp_f0_4 < var_f1_6) ? var_f1_6 : temp_f0_4;
        *(f32*)(((s32)arg0_ptr) + 0xC) = var_f1_6;
        var_f31 = GetScaleH__Q36nw4hbm2ut10CharWriterCFv_80106658(((s32)arg1_ptr));
        if ((*(f32*)(((s32)arg0_ptr) + 8) - *(f32*)(((s32)arg0_ptr) + 0)) > farg0) {
            *arg4 = 1;
            goto block_273;
        }
        switch (temp_r30) {
        case 3: goto block_273;                         /* irregular */
        case 4:
            return arg3;
        case 1:
            var_r21 = 0;
            goto block_241;
        case 2:
            var_r21 = 1;
            goto block_241;
        }
    } else {
        if (var_r21 != 0) {
            var_f31 += GetScaleH__Q36nw4hbm2ut10CharWriterCFv_80111FD0(((s32)arg1_ptr));
        }
        var_r21 = 1;
        if (IsWidthFixed__Q36nw4hbm2ut10CharWriterCFv(((s32)arg1_ptr)) != 0) {
            var_f31 += GetScaleH__Q36nw4hbm2ut10CharWriterCFv_80105C2C(((s32)arg1_ptr));
        } else {
            temp_f28 = GetScaleH__Q36nw4hbm2ut10CharWriterCFv(((s32)arg1_ptr));
            var_f31 += (f32) ((Font*)GetFont__Q36nw4hbm2ut10CharWriterCFv(((s32)arg1_ptr)))->width(var_r26) * temp_f28;
        }
        var_f0 = *(f32*)(((s32)arg0_ptr) + 0);
        if (var_f0 > var_f31) {
            var_f0 = var_f31;
        }
        var_f2 = *(f32*)(((s32)arg0_ptr) + 8);
        *(f32*)(((s32)arg0_ptr) + 0) = var_f0;
        if (var_f2 < var_f31) {
            var_f2 = var_f31;
        }
        *(f32*)(((s32)arg0_ptr) + 8) = var_f2;
        if (((f32) var_f2 - *(f32*)(((s32)arg0_ptr) + 0)) > farg0) {
            *arg4 = 1;
block_273:
            if (((s32) *arg4 != 0) && (temp_r20 != 0)) {
                temp_r3_2 = temp_r20 - ((s32)arg2_ptr);
                *(f32*)(((s32)arg0_ptr) + 0) = saved.left;
                *(f32*)(((s32)arg0_ptr) + 4) = saved.top;
                *(f32*)(((s32)arg0_ptr) + 8) = saved.right;
                *(f32*)(((s32)arg0_ptr) + 0xC) = saved.bottom;
                return (s32)temp_r3_2 / 2;
            }
            var_r3_6 = 0;
            if (((u32) ((u32)temp_r25) == 0x80000000U) || ((u32) (temp_r24) == 0x81000000U) || ((u32) (temp_r23) == 0x90000000U) || ((u32) (temp_r25) == 0xC0000000U) || ((u32) (temp_r24) == 0xC1000000U) || ((u32) (temp_r23) == 0xD0000000U) || ((u32) (temp_r22) == 0xE0000000U)) {
                var_r3_6 = 1;
            }
            if (var_r3_6 == 0) {
                ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileCharStrmReaderHThisB, 0x44, sMsgReaderThisPtrErrorB, (s32) &reader.cursor);
            }
            temp_r3 = reader.cursor - ((s32)arg2_ptr);
            return temp_r3 / 2;
        }
block_241:
        var_r3_7 = 0;
        if ((temp_r31 == 0x80000000U) || ((u32) (temp_r24) == 0x81000000U) || ((u32) (temp_r23) == 0x90000000U) || ((u32) (temp_r25) == 0xC0000000U) || ((u32) (temp_r24) == 0xC1000000U) || ((u32) (temp_r23) == 0xD0000000U) || ((u32) (temp_r22) == 0xE0000000U)) {
            var_r3_7 = 1;
        }
        if (var_r3_7 == 0) {
            ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileCharStrmReaderHThisB, 0x44, sMsgReaderThisPtrErrorB, (s32) &reader.cursor);
        }
        var_r3_8 = 0;
        if ((temp_r31 == 0x80000000U) || ((u32) (temp_r24) == 0x81000000U) || ((u32) (temp_r23) == 0x90000000U) || ((u32) (temp_r25) == 0xC0000000U) || ((u32) (temp_r24) == 0xC1000000U) || ((u32) (temp_r23) == 0xD0000000U) || ((u32) (temp_r22) == 0xE0000000U)) {
            var_r3_8 = 1;
        }
        if (var_r3_8 == 0) {
            ((void (*)(const char*, s32, const char*, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileCharStrmReaderHCursor, 0x4A, nw4hbmPointerErrorMsg, (s32) &reader.cursor);
        }
        var_r26 = fn_8002F768(&reader.cursor);
        saved.left = *(f32*)(((s32)arg0_ptr) + 0);
        saved.top = *(f32*)((arg0_ptr) + 4);
        saved.right = *(f32*)(((s32)arg0_ptr) + 8);
        saved.bottom = *(f32*)(((s32)arg0_ptr) + 0xC);
        goto loop_262;
    }
}

extern const char sMsgPointerErrorThis[];
extern u32 sAssertFileFontH;
#pragma small_data on
namespace nw4hbm { namespace ut { struct CharStrmReader {
    /* ReadFunc: a 12-byte pointer-to-member-function (Font stores it at +4) */
    struct ReadFunc { s32 unk0; s32 unk4; s32 unk8; };
    CharStrmReader() {}
    CharStrmReader(ReadFunc func) : unk0(0), unk4(func.unk0), unk8(func.unk4), unkC(func.unk8) {}
    s32 unk0; s32 unk4; s32 unk8; s32 unkC; }; struct Font { CharStrmReader GetCharStrmReader() const; }; } }
nw4hbm::ut::CharStrmReader nw4hbm::ut::Font::GetCharStrmReader() const {
    /* Return a CharStrmReader initialized with this font's read function (+4), after
     * asserting that 'this' lies in a valid memory region (MEM1/MEM2/arena ranges). */
    s32 validStep5;
    s32 validStep4;
    s32 validStep3;
    s32 validStep2;
    s32 validStep1;
    s32 validStep0;
    u32 hi;
    s32 font = (s32)this;

    hi = (u32)font & 0xFF000000;
    validStep5 = 1;
    validStep4 = 1;
    validStep3 = 1;
    validStep2 = 1;
    validStep1 = 1;
    validStep0 = 1;
    if ((hi != 0x80000000U) && (((u32)font & 0xFF800000) != 0x81000000U)) {
        validStep0 = 0;
    }
    if ((validStep0 == 0) && (((u32)font & 0xF8000000) != 0x90000000U)) {
        validStep1 = 0;
    }
    if ((validStep1 == 0) && (hi != 0xC0000000U)) {
        validStep2 = 0;
    }
    if ((validStep2 == 0) && (((u32)font & 0xFF800000) != 0xC1000000U)) {
        validStep3 = 0;
    }
    if ((validStep3 == 0) && (((u32)font & 0xF8000000) != 0xD0000000U)) {
        validStep4 = 0;
    }
    if ((validStep4 == 0) && (((u32)font & 0xFFFFC000) != 0xE0000000U)) {
        validStep5 = 0;
    }
    if (validStep5 == 0) {
        ((void (*)(const char *, s32, const char *, ...))Panic__Q26nw4hbm2dbFPCciPCce)(
            (const char *)&sAssertFileFontH, 0x75, sMsgPointerErrorThis, font);
    }

    return nw4hbm::ut::CharStrmReader(*(nw4hbm::ut::CharStrmReader::ReadFunc *)((u8 *)font + 4));
}

#pragma scheduling on

#pragma optimization_level 2

#pragma use_lmw_stmw off

#pragma opt_propagation off

#pragma opt_propagation reset
extern "C" void SetCursor__Q36nw4hbm2ut10CharWriterFff(void *, f32, f32);
extern "C" s32 fn_800DDDF4(f32 *, void *, const u16 *, s32, u8 *, f32);
extern "C" unsigned long sTextLineBreakCode;

