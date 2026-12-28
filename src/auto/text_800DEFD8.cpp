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
extern "C" void *deleteObjectIfDeleting7(void *object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

extern "C" void installResourceAccessorVtable(void **this_) {
    /* Base-class construction helper for nw4hbm::lyt::ArcResourceAccessor: install the ResourceAccessor vtable pointer (ResourceAccessorVtable) at the start of the object. */
    *this_ = (void *)&ResourceAccessorVtable;
}

/* Default status callback: always reports zero (false / no error). */
extern "C" s32 defaultStatusCallback(void) {
    return 0;
}

extern "C" void packColorMapping(void *dst, const void *src) {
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
extern "C" void *__ct__Q36nw4hbm3lyt7TextBoxFPCQ46nw4hbm3lyt3res7TextBoxRCQ36nw4hbm3lyt11ResBlockSet(void *this_, const void *res, const void *blockSet) {
    extern char sVtableTextBox[];
    extern const char sLytTextBoxMsgs[];
    extern void *sHbmTextAllocator;
    extern f32 sFltZero;
    extern void deleteCppObjectElement(void);
    struct TextBoxVTable {
        virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
        virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
        virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
        virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15();
        virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19();
        virtual void m20(); virtual void m21(); virtual void m22();
        virtual void reserve(u16);
        virtual void m24(); virtual void m25();
        virtual void setText(const void *, s32, u16);
    };
    struct ResAccessor {
        virtual void m0();
        virtual void *findByName(u32, void *, s32);
        virtual void *find(void *);
    };

    u8 *self = (u8 *)this_;
    const u8 *textBoxRes = (const u8 *)res;
    const u8 *blockSetBytes = (const u8 *)blockSet;
    const char *msg = sLytTextBoxMsgs;
    volatile f32 sp8;
    volatile f32 spc;
    u16 count;
    u8 q;
    u8 rem;
    u8 value;
    const u8 *entry;
    void *font;
    void *material;

    __ct__Q36nw4hbm3lyt4PaneFPCQ46nw4hbm3lyt3res4Pane(this_, res);
    *(void **)self = (void *)sVtableTextBox;
    fn_8002F53C(self + 0xD8, (void *)fn_800D7F6C, (void *)deleteCppObjectElement, 4, 2);

    count = ((u32)*(const u16 *)(textBoxRes + 0x4C) >> 1) & 0xFFFF;
    f32 zero = sFltZero;
    *(f32 *)(self + 0xE4) = zero;
    *(f32 *)(self + 0xE8) = zero;
    if (count != 0) {
        count = (u16)(count - 1);
        q = self[0xFC] / 3;
        *(u32 *)(self + 0xD4) = 0;
        *(u16 *)(self + 0xF8) = 0;
        *(u16 *)(self + 0xFA) = 0;
        *(u32 *)(self + 0xE0) = 0;
        value = q * 3 + 1;
        rem = value % 3;
        sp8 = zero;
        spc = zero;
        *(f32 *)(self + 0xE4) = zero;
        *(f32 *)(self + 0xE8) = sFltZero;
        *(f32 *)(self + 0xEC) = sFltZero;
        *(f32 *)(self + 0xF0) = zero;
        *(u32 *)(self + 0xF4) = 0;
        self[0xFC] = (u8)(rem + 3);
        memset(self + 0xFD, 0, 1);
    }
    if (count != 0) {
        ((TextBoxVTable *)this_)->reserve(count);
    }

    if (*(u16 *)(textBoxRes + 0x4E) >= 2 && *(u32 *)(self + 0xD4) != 0) {
        u16 textLength = *(u16 *)(textBoxRes + 0x4E) >> 1;
        u32 index = (u32)(textLength - 1);
        const u8 *string = textBoxRes + *(const u32 *)(textBoxRes + 0x58);
        ((TextBoxVTable *)this_)->setText(string, 0, (u16)index);
    }

    *(u32 *)(self + 0xD8) = *(const u32 *)(textBoxRes + 0x5C);
    *(u32 *)(self + 0xDC) = *(const u32 *)(textBoxRes + 0x60);
    *(f32 *)(self + 0xE4) = *(const f32 *)(textBoxRes + 0x64);
    *(f32 *)(self + 0xE8) = *(const f32 *)(textBoxRes + 0x68);
    self[0xFC] = textBoxRes[0x54];
    *(f32 *)(self + 0xF0) = *(const f32 *)(textBoxRes + 0x6C);
    *(f32 *)(self + 0xEC) = *(const f32 *)(textBoxRes + 0x70);
    if (*(void **)(blockSetBytes + 4) == 0) {
        ((void (*)(const char *, s32, const char *, ...))Panic__Q26nw4hbm2dbFPCciPCce)(msg + 0x10, 0x18B, msg + 0x50);
    }
    if (*(u16 *)(textBoxRes + 0x52) >= *(u16 *)(*(u32 *)(blockSetBytes + 4) + 8)) {
        ((void (*)(const char *, s32, const char *, ...))Panic__Q26nw4hbm2dbFPCciPCce)(msg + 0x10, 0x18C, msg + 0x88);
    }

    {
        const u8 *table = *(const u8 **)(blockSetBytes + 4) + 0xC;
        u32 entryOffset = *(const u32 *)(table + *(const u16 *)(textBoxRes + 0x52) * 8);
        entry = table + entryOffset;
        {
            void *ret = ((ResAccessor *)*(void **)(blockSetBytes + 0xC))->find((void *)entry);
            if (ret != 0) {
                *(void **)(self + 0xE0) = ret;
            } else {
      void *resource;
                resource = ((ResAccessor *)*(void **)(blockSetBytes + 0xC))->findByName(0x666F6E74, (void *)entry, 0);
                if (resource != 0) {
                    font = MEMAllocFromAllocator(sHbmTextAllocator, 0x18);
                    if (font != 0) {
                        if (font != 0) {
                            font = __ct__Q36nw4hbm2ut7ResFontFRCQ36nw4hbm2ut7ResFont(font);
                        }
                        if (SetResource__Q36nw4hbm2ut7ResFontFPv(font, resource) == 0) {
                            ((void (*)(const char *, s32, const char *, ...))Panic__Q26nw4hbm2dbFPCciPCce)(msg + 0x10, 0x19A, msg + 0xD4);
                        }
                        *(void **)(self + 0xE0) = font;
                        self[0xFD] |= 0x80;
                    }
                }
            }
        }
    }

    material = MEMAllocFromAllocator(sHbmTextAllocator, 0x5C);
    if (material != 0) {
        if (*(u32 *)(blockSetBytes + 8) == 0) {
            ((void (*)(const char *, s32, const char *, ...))Panic__Q26nw4hbm2dbFPCciPCce)(msg + 0x10, 0x1A4, msg + 0xEC);
        }
        {
            const u8 *table = *(const u8 **)(blockSetBytes + 8);
            u16 index = *(const u16 *)(textBoxRes + 0x50);
            const u8 *materialRes = table + *(const u32 *)(table + index * 4 + 0xC);
            if (material != 0) {
                material = __ct__Q36nw4hbm3lyt8MaterialFPCQ46nw4hbm3lyt3res8MaterialRCQ36nw4hbm3lyt11ResBlockSet(material, materialRes, blockSet);
            }
        }
        *(void **)(self + 0x28) = material;
    }
    return this_;
}
#pragma pop
extern const char sAssertMsgPointerMustNotBeNull[];
extern "C" void *__dt__Q36nw4hbm3lyt4PaneFv(void *, s32);
extern "C" void __array_delete(void *, void *, s32, s32);
extern f32 sFltZero;
extern char sVtableTextBox[];
extern void deleteCppObjectElement(void);
#pragma push
#pragma processor 750
extern "C" void *__dt__Q36nw4hbm3lyt7TextBoxFv(void *arg0, s32 arg1) {
    struct FontMetrics { virtual s32 method0(); virtual s32 method1(); };
    struct OwnedFont { virtual void destroy(s32); };
    struct PaneObj { virtual void destroy(s32); };
    struct TextBox {
        virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
        virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
        virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
        virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15();
        virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19();
        virtual void m20(); virtual void m21(); virtual void m22(); virtual void m23();
        virtual void m24();
    };
    struct FontFlags { u8 ownsFont : 1; u8 otherFlags : 7; };
    if (arg0 != 0) {
        u8 *self = (u8 *)arg0;
        *(void **)self = sVtableTextBox;
        FontFlags *flags = (FontFlags *)(self + 0xFD);
        if (flags->ownsFont) {
            if (*(void **)(self + 0xE0) == 0)
                ((void (*)(const char *, s32, const char *, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileNameLytTextBox, 0x307, sAssertMsgPointerMustNotBeNull);
            ((OwnedFont *)*(void **)(self + 0xE0))->destroy(-1);
            MEMFreeToAllocator(sHbmTextAllocator, *(void **)(self + 0xE0));
            flags->ownsFont = 0;
            *(void **)(self + 0xE0) = 0;
            goto set_default_font;
        }
        {
            f32 w = (f32)((FontMetrics *)*(void **)(self + 0xE0))->method0();
            f32 h = (f32)((FontMetrics *)*(void **)(self + 0xE0))->method1();
            *(f32 *)(self + 0xE4) = h;
            *(f32 *)(self + 0xE8) = w;
        }
        goto font_ready;
      set_default_font:
        {
            volatile f32 zeroStack[2];
            f32 zero = sFltZero;
            zeroStack[0] = zero;
            zeroStack[1] = zero;
            *(f32 *)(self + 0xE4) = zero;
            *(f32 *)(self + 0xE8) = zero;
        }
      font_ready:
        if (*(void **)(self + 0x28) != 0 &&
            *((u8 *)*(void **)(self + 0x28) + 0x54) == 0) {
            ((PaneObj *)*(void **)(self + 0x28))->destroy(-1);
            MEMFreeToAllocator(sHbmTextAllocator, *(void **)(self + 0x28));
            *(void **)(self + 0x28) = 0;
        }
        ((TextBox *)arg0)->m24();
        __array_delete(self + 0xD8, deleteCppObjectElement, 4, 2);
        __dt__Q36nw4hbm3lyt4PaneFv(arg0, 0);
        if (arg1 > 0)
            ((s32 (*)(void *))fn_80128668)(arg0);
    }
    return arg0;
}
#pragma pop

extern "C" void GetVtxColor__Q36nw4hbm3lyt7TextBoxCFUl(void *this_ptr, void *arg1, u32 index);
extern "C" void GetTextColor__Q36nw4hbm3lyt7TextBoxCFUl(void *this_ptr, const void *src, u32 index);
extern "C" void SetTextColor__Q36nw4hbm3lyt7TextBoxFUlQ36nw4hbm2ut5Color(void *this_ptr, u32 index, const void *color);
extern "C" void SetVtxColor__Q36nw4hbm3lyt7TextBoxFUlQ36nw4hbm2ut5Color(void *this_ptr, u32 index, const void *color);

extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *) __attribute__((noreturn));
extern "C" void GetVtxColor__Q36nw4hbm3lyt7TextBoxCFUl(void *textBox, void *outColor, u32 vertexIndex) {
    /* Get a TextBox vertex color by mapping vertex index (0..3) to text color
       index (0..1) and delegating to GetTextColor; panics if vertexIndex >= 4. */
    if (vertexIndex >= 4) {
        ((void (*)(const char *, s32, const char *, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileNameLytTextBox, 0x1d3, sAssertIdxLtVertexColorMax);
    }
    GetTextColor__Q36nw4hbm3lyt7TextBoxCFUl(textBox, outColor, vertexIndex >> 1);
}

/* Copy one of a TextBox's two text colors (slot 0 or 1 at +0xD8) into outColor as four RGBA bytes; panics for any other colorIndex. */
void GetTextColor__Q36nw4hbm3lyt7TextBoxCFUl(void *outColor, const void *textBox, u32 colorIndex) {
    /* Copy one of a TextBox's two text colors (slot 0 or 1, at +0xD8) as four RGBA
       bytes into outColor; panics if colorIndex is not 0 or 1. */
    if (colorIndex >= 2) {
        ((void (*)(const char *, s32, const char *, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sAssertFileTextBoxHGet, 0x5f, sAssertTypeLtTextColorMaxGet);
    }
    const u8 *colorSrc = (const u8 *)textBox + (colorIndex * 4);
    ((u8 *)outColor)[0] = colorSrc[0xD8];
    ((u8 *)outColor)[1] = colorSrc[0xD9];
    ((u8 *)outColor)[2] = colorSrc[0xDA];
    ((u8 *)outColor)[3] = colorSrc[0xDB];
}

void SetVtxColor__Q36nw4hbm3lyt7TextBoxFUlQ36nw4hbm2ut5Color(void *this_ptr, u32 index, const void *color) {
    /* Set a vertex color (0..3) on a TextBox by copying the RGBA bytes and forwarding to SetTextColor for the paired color slot. */
    if (index >= 4) {
        ((void (*)(const char *, s32, const char *, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileNameLytTextBox, 0x1de, sAssertIdxLtVertexColorMax);
    }
    u8 vertexColor[4];
    const u8 *sourceColor = (const u8 *)color;
    vertexColor[0] = sourceColor[0];
    vertexColor[1] = sourceColor[1];
    vertexColor[2] = sourceColor[2];
    vertexColor[3] = sourceColor[3];
    SetTextColor__Q36nw4hbm3lyt7TextBoxFUlQ36nw4hbm2ut5Color(this_ptr, index >> 1, vertexColor);
}

/* Set one of the TextBox text colors (0 or 1) at +0xD8 by copying the 4 RGBA bytes from the given color. */
void SetTextColor__Q36nw4hbm3lyt7TextBoxFUlQ36nw4hbm2ut5Color(void *this_ptr, u32 index, const void *color) {
    if (index >= 2) {
        ((void (*)(const char *, s32, const char *, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sAssertFileTextBoxHSet, 0x60, sAssertTypeLtTextColorMaxSet);
    }
    const u8 *src = (const u8 *)color;
    u8 *dst = (u8 *)this_ptr + (index * 4);
    dst[0xD8] = src[0];
    dst[0xD9] = src[1];
    dst[0xDA] = src[2];
    dst[0xDB] = src[3];
}

extern "C" u8 GetVtxColorElement__Q36nw4hbm3lyt7TextBoxCFUl(void *this_ptr, u32 index) {
    if (index >= 0x10) {
        ((void (*)(const char *, s32, const char *, ...))Panic__Q26nw4hbm2dbFPCciPCce)(sFileNameLytTextBox, 0x1e6, sAssertIdxLtAnimTargetVertexColorMax);
    }
    u32 wordOffset = (index >> 1) & 0x7FFFFFFC;
    u32 byteOffset = index & 3;
    u8 *base = (u8 *)this_ptr + wordOffset;
    return base[byteOffset + 0xD8];
}

/* nw4hbm::lyt::TextBox::SetVtxColorElement(u32 idx, u8 color): store one color
 * channel of one of the vertex colors an animation may target. A TextBox has
 * no vertex colors of its own: it animates through its two text colors at
 * +0xD8, each an RGBA Color, and an animation target numbers their 8 bytes
 * (element idx is byte idx & 3 of the color at (idx >> 3) * 4), asserting the
 * index is in range. */
extern "C" void SetVtxColorElement__Q36nw4hbm3lyt7TextBoxFUlUc(void *self, u32 idx, u8 color) {
    extern void Panic__Q26nw4hbm2dbFPCciPCce(const char*, int, const char*, ...);
    #define sAssertFile_lyt_textBox sFileNameLytTextBox /* __FILE__ of these asserts: "lyt_textBox.cpp" */
    #define sAssertIdxAnimTargetVtxColor sAssertIdxLtAnimTargetVertexColorMax /* "NW4HBM:Failed assertion idx < ANIMTARGET_VERTEXCOLOR_MAX" */
    /* the TextBox's text colors seen as the single bytes an animation target
     * indexes; the library asserts against 16 of them */
    enum { ANIMTARGET_VERTEXCOLOR_MAX = 16 };

    if (idx >= ANIMTARGET_VERTEXCOLOR_MAX) {
        Panic__Q26nw4hbm2dbFPCciPCce(sAssertFile_lyt_textBox, 0x1ee, sAssertIdxAnimTargetVtxColor);
    }
    u32 colorOff = (idx >> 1) & 0x7FFFFFFC; /* (idx >> 3) * 4: the color's slot */
    u32 channel = idx & 3;
    u8 *base = (u8 *)self + colorOff;
    base[channel + 0xD8] = color;

    #undef sAssertFile_lyt_textBox
    #undef sAssertIdxAnimTargetVtxColor
}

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
extern "C" void DrawSelf__Q36nw4hbm3lyt7TextBoxFRCQ36nw4hbm3lyt8DrawInfo(register u8 *self) {
    CWBuf w;
    f32 bounds[4];
    f32 line[4];
    u32 c2, c3;
    u16 q0[4], q1[4];
    u8 k0[4], k1[4];
    u32 t0, t1;
    u8 flag;
    f32 fa;
    f32 zero;
    const u16 *str;
    s32 n;
    register const char *msg = sLytTextBoxMsgs;
    if (*(s32 *)(self + 0xD4) != 0 && *(s32 *)(self + 0xE0) != 0) {
    if (*(s32 *)(self + 0x28) == 0) return;
    ((DD70CVTab *)self)->call();
    fn_80111B64(&w);
    SetFont__Q36nw4hbm2ut10CharWriterFRCQ36nw4hbm2ut4Font(&w, *(void **)(self + 0xE0));
    SetFontSize__Q36nw4hbm2ut10CharWriterFff(&w, *(f32 *)(self + 0xE4), *(f32 *)(self + 0xE8));
    SetCursorX__Q36nw4hbm2ut10CharWriterFf_80111D88(&w, *(f32 *)(self + 0xEC));
    SetCursorX__Q36nw4hbm2ut10CharWriterFf_80111EAC(&w, *(f32 *)(self + 0xF0));
    k0[0] = self[0xD8]; k0[1] = self[0xD9]; k0[2] = self[0xDA]; k0[3] = self[0xDB];
    MultipleAlpha__Q34nw4r3lyt6detailFQ34nw4r2ut5ColorUc(&t0, (u32 *)k0, self[0xCE]);
    k1[0] = self[0xDC]; k1[1] = self[0xDD]; k1[2] = self[0xDE]; k1[3] = self[0xDF];
    MultipleAlpha__Q34nw4r3lyt6detailFQ34nw4r2ut5ColorUc(&t1, (u32 *)k1, self[0xCE]);
    SetGradationMode__Q36nw4hbm2ut10CharWriterFQ46nw4hbm2ut10CharWriter13GradationMode(&w, t0 != t1 ? 2 : 0);
    c2 = t0; c3 = t1;
    SetTextColor__Q36nw4hbm2ut10CharWriterFQ36nw4hbm2ut5ColorQ36nw4hbm2ut5Color(&w, &c2, &c3);
    {
        u16 *m = *(u16 **)(self + 0x28);
        u32 a, b;
        q0[0] = m[0x24/2]; q0[1] = m[0x26/2]; q0[2] = m[0x28/2]; q0[3] = m[0x2A/2];
        packColorMapping(&a, q0);
        m = *(u16 **)(self + 0x28);
        q1[0] = m[0x2C/2]; q1[1] = m[0x2E/2]; q1[2] = m[0x30/2]; q1[3] = m[0x32/2];
        packColorMapping(&b, q1);
        c2 = a; c3 = b;
        SetColorMapping__Q36nw4hbm2ut10CharWriterFQ36nw4hbm2ut5ColorQ36nw4hbm2ut5Color(&w, &c2, &c3);
    }
    if (*(s32 *)(self + 0xF4) != 0)
        SetFont__Q36nw4hbm2ut10CharWriterFRCQ36nw4hbm2ut4Font_80112200(&w, 0);
    SetupGX__Q36nw4hbm2ut10CharWriterFv(&w);
    calcTextBoxRect(bounds, self, &w);
    switch (self[0xFC] % 3) {
    case 1: fa = 0.5f; break;
    case 2: fa = 1.0f; break;
    default: fa = 0.0f; break;
    }
    str = *(const u16 **)(self + 0xD4);
    SetCursor__Q36nw4hbm2ut10CharWriterFff(&w, bounds[0], bounds[1]);
    n = *(u16 *)(self + 0xFA);
    zero = 0.0f;
    while (n > 0) {
        CWBuf w2;
        s32 used;
        f32 mx = *(f32 *)(self + 0x4C);
        PTRCHECK(&w, 0x113, 0x194)
        PTRCHECK(str, 0x114, 0x1D0)
        if (n < 0) PANIC(msg + 0x10, 0x115, msg + 0x208, n, 0);
        w2 = w;
        line[0] = line[1] = line[2] = line[3] = zero;
        SetCursor__Q36nw4hbm2ut10CharWriterFff(&w2, zero, zero);
        used = fn_800DDDF4(line, &w2, str, n, &flag, mx);
        __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_80111BB8(&w2, -1);
        SetCursorX__Q36nw4hbm2ut10CharWriterFf(&w, bounds[0] + fa * ((bounds[2] - bounds[0]) - (line[2] - line[0])));
        textWriterPrint(&w, str, used);
        if (flag) charWriterWriteString(&w, &sTextLineBreakCode);
        n -= used;
        str += used;
    }
    __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_80111BB8(&w, -1);
    }
}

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
extern "C" void AllocStringBuffer__Q36nw4hbm3lyt7TextBoxFUs(void *this_ptr, u16 len) {
    class TextBox {
    public:
        virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
        virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
        virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
        virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15();
        virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19();
        virtual void m20(); virtual void m21(); virtual void m22(); virtual void m23();
        virtual void FreeStringBuffer();
    };
#define mStringBuffer ((u8 *)this_ptr + 0xD4)
#define mStringBufferSize ((u8 *)this_ptr + 0xF8)
#define sTextAllocator sHbmTextAllocator
    /* Ensure the string buffer holds len wide characters plus a terminator,
     * freeing the old buffer and reallocating when its capacity is too small. */
    if (len != 0) {
        u16 neededBytes = (len + 1) * 2;
        u16 oldCapacity = *(u16 *)mStringBufferSize;
        if (neededBytes > oldCapacity) {
            ((TextBox *)this_ptr)->FreeStringBuffer();
            void *newBuffer = MEMAllocFromAllocator(sHbmTextAllocator, neededBytes);
            *(void **)mStringBuffer = newBuffer;
            if (newBuffer != NULL) *(u16 *)mStringBufferSize = neededBytes;
        }
    }
#undef mStringBuffer
#undef mStringBufferSize
#undef sTextAllocator
}
#pragma scheduling on
/* nw4hbm::lyt::TextBox::FreeStringBuffer: frees the text box's string buffer
 * back to the HBM text allocator, then resets the buffer pointer and size. */
extern "C" void FreeStringBuffer__Q36nw4hbm3lyt7TextBoxFv(void *this_ptr) {
#define sTextAllocator sHbmTextAllocator
    void **stringBuffer = (void **)((u8 *)this_ptr + 0xD4);
    if (*stringBuffer != NULL) {
        MEMFreeToAllocator(sHbmTextAllocator, *stringBuffer);
        *stringBuffer = NULL;
        *(u16 *)((u8 *)this_ptr + 0xF8) = 0;
    }
#undef sTextAllocator
}

#pragma optimization_level 2
extern "C" void SetString__Q36nw4hbm3lyt7TextBoxFPCwUs(void *this_ptr, const wchar_t *str, u32 len) {
    /* Set the text box string, computing its wide-character length for the virtual setter. */
    class TextBox {
    public:
        virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
        virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
        virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
        virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15();
        virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19();
        virtual void m20(); virtual void m21(); virtual void m22(); virtual void m23();
        virtual void m24(); virtual void m25();
        virtual void setString(const wchar_t *, u32, u32);
    };
    u32 stringLength = countWideStringChars((const u16 *)str);
    ((TextBox *)this_ptr)->setString(str, len, (u32)(u16)stringLength);
}
#pragma use_lmw_stmw off
extern "C" u16 SetString__Q36nw4hbm3lyt7TextBoxFPCwUsUs(void *this_ptr, const u16 *str, u32 offset, u32 len)
{
  /* nw4hbm::lyt::TextBox::SetString(pw, offs, len): copy `len` wide characters
   * from `str` into the box's own string buffer (+0xD4, allocated by
   * AllocStringBuffer__Q36nw4hbm3lyt7TextBoxFUs) starting at character
   * `offset`, NUL-terminate it and store the new string length at +0xFA.
   * The buffer holds mStringBufferSize (+0xF8) / 2 - 1 characters, so an
   * offset past the end gives up and a too-long string is cut short, each
   * with a nw4hbm::db message (file/line/text from the block sLytTextBoxMsgs).
   * Returns the number of characters copied. */
  u8 *self;
  u32 copied;
  u32 capacity;
  const char *strings = sLytTextBoxMsgs;
  if ((*((void **) (((u8 *) this_ptr) + 0xD4))) == 0) /* no string buffer */
  {
    WARNING(strings + 0x10, 0x2C4, strings + 0x328);
    return 0;
  }
  self = (u8 *) this_ptr;
  if ((*((u16 *) (((u8 *) this_ptr) + 0xF8))) == 0) /* mStringBufferSize */
  {
    capacity = 0;
  }
  else
  {
    if ((*((u16 *) (self + 0xF8))) < 2)
    {
      PANIC(strings + 0x10, 0x25D, strings + 0x2EC);
    }
    capacity = ((((u32) (*((u16 *) (self + 0xF8)))) >> 1) - 1) & 0xffff;
  }
  if (offset >= capacity)
  {
    WARNING(strings + 0x10, 0x2CC, strings + 0x33C);
    return 0;
  }
  capacity = (capacity - offset) & 0xffff;
  copied = len;
  if (len > capacity)
  {
    copied = capacity;
  }
  if (((u16) copied) < len)
  {
    WARNING(strings + 0x10, 0x2D1, strings + 0x358, len - ((u16) copied));
  }
  memcpy(((u8 *) (*((u16 **) (self + 0xD4)))) + (((u16) offset) * 2), str, ((u16) copied) * 2);
  {
    u32 end = offset + copied;
    *((u16 *) (((u8 *) this_ptr) + 0xFA)) = (u16) end; /* mStringLength */
    ((u16 *) (*((u16 **) (self + 0xD4))))[(u16) end] = 0;
  }
  return copied;
}
/* CodeWarrior deleting-destructor helper copy: frees the object through fn_80128668 when deleteFlag > 0, then returns the object pointer. */ extern "C" s32 deleteObjectIfDeleting5(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

#pragma opt_propagation off
extern "C" void calcTextBoxRect(f32 *rect, u8 *pane, void *textWriter) {
    /* Calculate a text box's aligned bounding rect by measuring its string with a CharWriter copy. */
    const char *msg = sLytTextBoxMsgs;
    f64 pos;
    u16 *textBuf;
    int textLen;
    register SoundEntry60 writerCopy;
    f32 maxWidth;
    u64 vtxPos;
    f32 rectHeight, rectWidth;
    f32 alignXFactor, alignYFactor;
    s32 textAlign;
    f32 newLeft;
    f32 newTop;
    register f32 zero = sFltZero;

    rect[0] = zero;
    rect[1] = zero;
    rect[2] = zero;
    rect[3] = zero;
    SetCursor__Q36nw4hbm2ut10CharWriterFff(textWriter, zero, zero);
    maxWidth = *(f32 *)(pane + 0x4C);
    textLen = *(u16 *)(pane + 0xFA);
    textBuf = *(u16 **)(pane + 0xD4);
    PTRCHECK(textWriter, 0x137, 0x194)
    PTRCHECK(rect, 0x138, 0x240)
    PTRCHECK(textBuf, 0x139, 0x1D0)
    if (textLen < 0) {
        ((void (*)(const char *, s32, const char *, ...))Panic__Q26nw4hbm2dbFPCciPCce)(msg + 0x10, 0x13A, msg + 0x208, textLen, 0);
    }
    ((u8 *)&writerCopy)[0] = ((u8 *)textWriter)[0]; ((u8 *)&writerCopy)[1] = ((u8 *)textWriter)[1];
    ((u8 *)&writerCopy)[2] = ((u8 *)textWriter)[2]; ((u8 *)&writerCopy)[3] = ((u8 *)textWriter)[3];
    ((u8 *)&writerCopy)[4] = ((u8 *)textWriter)[4]; ((u8 *)&writerCopy)[5] = ((u8 *)textWriter)[5];
    ((u8 *)&writerCopy)[6] = ((u8 *)textWriter)[6]; ((u8 *)&writerCopy)[7] = ((u8 *)textWriter)[7];
    ((u8 *)&writerCopy)[8] = ((u8 *)textWriter)[8]; ((u8 *)&writerCopy)[9] = ((u8 *)textWriter)[9];
    ((u8 *)&writerCopy)[10] = ((u8 *)textWriter)[10]; ((u8 *)&writerCopy)[11] = ((u8 *)textWriter)[11];
    ((u8 *)&writerCopy)[12] = ((u8 *)textWriter)[12]; ((u8 *)&writerCopy)[13] = ((u8 *)textWriter)[13];
    ((u8 *)&writerCopy)[14] = ((u8 *)textWriter)[14]; ((u8 *)&writerCopy)[15] = ((u8 *)textWriter)[15];
    ((u8 *)&writerCopy)[16] = ((u8 *)textWriter)[16]; ((u8 *)&writerCopy)[17] = ((u8 *)textWriter)[17];
    ((u8 *)&writerCopy)[18] = ((u8 *)textWriter)[18]; ((u8 *)&writerCopy)[19] = ((u8 *)textWriter)[19];
    ((u8 *)&writerCopy)[20] = ((u8 *)textWriter)[20]; ((u8 *)&writerCopy)[21] = ((u8 *)textWriter)[21];
    ((u8 *)&writerCopy)[22] = ((u8 *)textWriter)[22]; ((u8 *)&writerCopy)[23] = ((u8 *)textWriter)[23];
    ((u8 *)&writerCopy)[24] = ((u8 *)textWriter)[24]; ((u8 *)&writerCopy)[25] = ((u8 *)textWriter)[25];
    ((u8 *)&writerCopy)[26] = ((u8 *)textWriter)[26]; ((u8 *)&writerCopy)[27] = ((u8 *)textWriter)[27];
    ((u8 *)&writerCopy)[28] = ((u8 *)textWriter)[28]; ((u8 *)&writerCopy)[29] = ((u8 *)textWriter)[29];
    ((u8 *)&writerCopy)[30] = ((u8 *)textWriter)[30]; ((u8 *)&writerCopy)[31] = ((u8 *)textWriter)[31];
    writerCopy.w[0] = ((s32 *)textWriter)[8];
    { s32 u1; s32 u0; s32 temp; temp = ((volatile s32 *)textWriter)[9]; u0 = temp; u1 = ((volatile s32 *)textWriter)[10]; writerCopy.w[1] = u0; writerCopy.w[2] = u1; }
    { s32 u1; s32 u0; u0 = ((volatile s32 *)textWriter)[11]; u1 = ((volatile s32 *)textWriter)[12]; writerCopy.w[3] = u0; writerCopy.w[4] = u1; }
    writerCopy.w[5] = ((s32 *)textWriter)[13];
    { s32 u1; s32 u0; u0 = ((volatile s32 *)textWriter)[14]; u1 = ((volatile s32 *)textWriter)[15]; writerCopy.w[6] = u0; writerCopy.w[7] = u1; }
    writerCopy.c[0] = ((u8 *)textWriter)[0x40]; writerCopy.c[1] = ((u8 *)textWriter)[0x41];
    writerCopy.c[2] = ((u8 *)textWriter)[0x42]; writerCopy.c[3] = ((u8 *)textWriter)[0x43];
    writerCopy.f0 = ((f32 *)textWriter)[0x11]; writerCopy.i0 = ((s32 *)textWriter)[0x12];
    writerCopy.f1 = ((f32 *)textWriter)[0x13]; writerCopy.f2 = ((f32 *)textWriter)[0x14];
    writerCopy.i1 = ((s32 *)textWriter)[0x15]; writerCopy.i2 = ((s32 *)textWriter)[0x16]; writerCopy.i3 = ((s32 *)textWriter)[0x17];
    textBoxMeasureString(rect, &writerCopy, textBuf, textLen, maxWidth);
    __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_80111BB8(&writerCopy, -1);
    vtxPos = GetVtxPos__Q34nw4r3lyt4PaneCFv(pane);
    pos = *(f64 *)&vtxPos;
    textAlign = pane[0xFC];
    switch ((u8)(textAlign % 3)) {
    case 0: default: alignXFactor = sFltZero; break;
    case 1: alignXFactor = sFltHalf; break;
    case 2: alignXFactor = sFltOne; break;
    }
    switch ((u8)(textAlign / 3)) {
    case 0: default: alignYFactor = sFltZero; break;
    case 1: alignYFactor = sFltHalf; break;
    case 2: alignYFactor = sFltOne; break;
    }
    rectHeight = rect[3] - rect[1];
    {
        f32 dy = *(f32 *)(pane + 0x50) - rectHeight;
        rectWidth = rect[2] - rect[0];
        f32 dx = *(f32 *)(pane + 0x4C) - rectWidth;
        newTop = ((f32 *)&pos)[1] + dy * alignYFactor;
        newLeft = ((f32 *)&pos)[0] + dx * alignXFactor;
        rect[0] = newLeft;
        rect[1] = newTop;
        rect[2] = newLeft + rectWidth;
        rect[3] = newTop + rectHeight;
    }
}
#pragma opt_propagation reset
extern "C" void SetCursor__Q36nw4hbm2ut10CharWriterFff(void *, f32, f32);
extern "C" s32 fn_800DDDF4(f32 *, void *, const u16 *, s32, u8 *, f32);
extern "C" unsigned long sTextLineBreakCode;
/* lyt_textBox.cpp:218 - measure a whole (multi-line) string.
 * Puts the text writer's cursor back at the origin, lays `length` characters of
 * `str` out a line at a time with fn_800DDDF4 - which stops at the first
 * character that would pass `maxWidth` and reports whether the line wrapped -
 * and grows `rect` (left, top, right, bottom) into the box around every line:
 * left and top keep the smallest, right and bottom the largest value seen.
 * A wrapped line has the line-break code measured too, so the drop to the next
 * line is part of the box. */
extern "C" void textBoxMeasureString(f32 *rect, void *textWriter, const u16 *str, s32 length, f32 maxWidth) {
    f32 lineRect[4];
    u8 lineWrapped;
    f32 curLeft, curTop, curRight, curBottom;
    f32 lineLeft, lineTop, lineRight, lineBottom;
    s32 charsConsumed, charsLeft = length;
    const u16 *textCursor = str;
    const char *msg = sLytTextBoxMsgs;

    /* nw4hbm's debug checks: msg + 0x10 is this file's name, the other offsets
     * its assert messages; they check the pointers and a negative length. */
    PTRCHECK(textWriter, 0xDA, 0x194)
    PTRCHECK(rect, 0xDB, 0x240)
    PTRCHECK(str, 0xDC, 0x1D0)
    if (charsLeft < 0) {
        PANIC(msg + 0x10, 0xDD, msg + 0x208, charsLeft, 0);
    }
    {
        f32 zero = FLOAT_ZERO;
        rect[0] = zero;
        rect[2] = zero;
        rect[1] = zero;
        rect[3] = zero;
        SetCursor__Q36nw4hbm2ut10CharWriterFff(textWriter, zero, zero);
    }
    {
        f32 zero = FLOAT_ZERO;
        do {
            lineRect[0] = zero;
            lineRect[1] = zero;
            lineRect[2] = zero;
            lineRect[3] = zero;
            charsConsumed = fn_800DDDF4(&lineRect[0], textWriter, textCursor, charsLeft, &lineWrapped, maxWidth);
            if (lineWrapped != 0) {
                fn_800DDDF4(&lineRect[0], textWriter, (const u16 *)&LINE_BREAK_CODE, 1, &lineWrapped, maxWidth);
            }
            lineLeft = lineRect[0];
            curLeft = rect[0];
            textCursor += charsConsumed;
            charsLeft -= charsConsumed;
            lineLeft = curLeft > lineLeft ? lineLeft : curLeft;
            rect[0] = lineLeft;
            curTop = rect[1];
            lineTop = lineRect[1];
            lineTop = curTop > lineTop ? lineTop : curTop;
            rect[1] = lineTop;
            curRight = rect[2];
            lineRight = lineRect[2];
            lineRight = curRight < lineRight ? lineRight : curRight;
            rect[2] = lineRight;
            curBottom = rect[3];
            lineBottom = lineRect[3];
            lineBottom = curBottom < lineBottom ? lineBottom : curBottom;
            rect[3] = lineBottom;
        } while (charsLeft > 0);
    }
}

/* Return the address of gSentinelStateNode, the sentinel node that anchors the
 * empty state list. */
extern "C" unsigned int *getSentinelStateNodeAddr(void) {
    extern unsigned int gSentinelStateNode;
    return &gSentinelStateNode;
}

