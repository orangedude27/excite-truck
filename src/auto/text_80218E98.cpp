// Code of main that had no source file yet: decomp.wtf gave it this one.
// build-probe
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

#pragma push
#pragma cplusplus off
typedef struct { u32 words[9]; } MatrixCopy_8021AA18;
typedef struct { u32 words[3]; } VectorCopy_8021AA18;
#pragma always_inline on
static inline void CopyMatrix_8021AA18(void *dst, const void *src) {
    *(MatrixCopy_8021AA18 *)dst = *(const MatrixCopy_8021AA18 *)src;
}
static inline void CopyVector_8021AA18(void *dst, const void *src) {
    *(VectorCopy_8021AA18 *)dst = *(const VectorCopy_8021AA18 *)src;
}
#pragma pop

/* Keys a menu item's handler sees.  The arrows are the Windows virtual-key
   codes with a 0x100 base; Return and Escape keep their plain codes. */
enum {
    MENU_KEY_RETURN = 0xD,
    MENU_KEY_ESCAPE = 0x1B,
    MENU_KEY_LEFT = 0x125,
    MENU_KEY_UP = 0x126,
    MENU_KEY_RIGHT = 0x127,
    MENU_KEY_DOWN = 0x128
};

extern "C" f64 lbl_805634B8;
extern "C" char lbl_8033DAD8[];
extern "C" s32 randomIntInRange(s32, s32, s32);
extern "C" s32 getLocalizedText(void *);
extern "C" s32 fontGlyphHeight(void *);
extern "C" void applyTextBoxRotation(void *, f32, f32, f32);
extern f32 lbl_805634E0;
extern "C" s32 lbl_80490920[];
extern "C" s32 lbl_802F9EE0[];
extern "C" char lbl_8033D9A4[];
#pragma push
#pragma small_data on
extern "C" char lbl_8055B890;
extern "C" char lbl_8055B898;
extern "C" char lbl_8055B8A0;
extern "C" char sEmptyItemLabel;
#pragma pop
extern "C" double fabs(double);
extern "C" f32 fabsf(f32);
#define FN8021C18C_ABS(x) __fabs(x)
extern "C" char lbl_8055B884;
extern "C" void drawCanvasText(s32, s32, const char *, s32);

extern "C" s32 RegisterTextureByName(void *, s32);
extern "C" char lbl_8033DC20[];
extern f32 pulsePixels;

extern "C" s32 UIStyle_getPadding(s32, s32, s32);
extern "C" f32 UIStyle_getTextWidth(void *, char *);
extern "C" s32 getUIStyleAlign(s32);
extern "C" s32 getMenuArrowArtSet(s32);
extern "C" f32 sArrowAlphaBase;
extern "C" f32 sArrowAlphaStep;
extern "C" void *gLocaleInfo;

extern "C" void notifySelectionChanged(void);

extern "C" u8 lbl_8033DA84[];
extern "C" char sTextWidgetVtable[];
extern "C" f32 lbl_8056352C;
extern "C" f32 lbl_80563530;

extern "C" void *sJ2DTextBoxVtable[];
extern "C" void *memset(void *, int, unsigned long);
extern "C" char lbl_8033DCE8[];
extern "C" s32 isResourceRegistered(void *);
extern "C" s32 mrModelCreateFromPath(void *, s32, s32);

extern "C" void refreshScrollListWidget(void *);
extern "C" s32 getWidgetControlValueThunk(s32, s32);
extern "C" s32 UIStyle_getTextOffsetX(s32, s32);
extern "C" char lbl_8033EE50[];

extern "C" u8 lbl_8033E7F4[];
extern "C" char sliderFillImageName[];

struct DummyTextBoxV { virtual void g0(); virtual void g1(); virtual void g2(); virtual void g3(); virtual void g4(); virtual void g5(); virtual void g6(); virtual void g7(); virtual void g8(); virtual void g9(); virtual void g10(); virtual void g11(); virtual void g12(); virtual void g13(); virtual void g14(); virtual void g15(); virtual void g16(); virtual void g17(); virtual void g18(); virtual void g19(); virtual void g20(); virtual void g21(); virtual void g22(); virtual void g23(); virtual void g24(); virtual void g25(); virtual void g26(); virtual void g27(); virtual s32 g28(); };
struct Dummy2455C { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(int, int); };
#define TB(o, T) (*(T *)((u8 *)this_ + (o)))
static s32 abs_val(s32 x) {
    s32 sign = x >> 31;
    return (x ^ sign) - sign;
}

extern "C" void refreshSelectorWidget(void *);
extern "C" void clampOptionListScroll(void *);

extern "C" s32 OptionList_handleKey(void *, s32);
extern "C" void fn_8021E684(void *arg0);
extern "C" void fn_8021E6D4(void *arg0);
extern "C" void fn_8021E724(void *arg0);
extern "C" void fn_8021E774(void *arg0);
extern "C" void fn_8021E7C4(void *arg0);
extern "C" s32 UIStyle_getTextHeight(s32, const char *);
extern "C" void *lbl_8033EA90[];
#pragma push
#pragma small_data on
extern "C" char lbl_8055B880;
#pragma pop
extern "C" void *sImageWidgetVtable[];
extern "C" void *TopTabDisplayVTable[];
extern "C" void Abend_Log(const char *, ...);
extern "C" s32 countStringListEntries(const char *);
extern "C" const char lbl_8033D940[];

extern "C" s32 stricmp(const char *, const char *);
// Font helpers (src/auto/text_801E4A2C_.c): fontStringWidth adds up the s16 glyph
// widths the font keeps at +0x204 for every byte of the string, so it measures
// the string in pixels; fontLineHeight is the font's full line height.
extern "C" s32 fontStringWidth(s32 font, s32 str);
extern "C" s32 fontLineHeight(s32 font);
extern "C" void releaseFontBlock(void *);
extern "C" f32 getFrameDeltaTime(void);
extern "C" void updateTextBoxDisplay(s32, f32);
extern "C" void drawPictureScaled(s32, s32, s32, f32, f32, f32, f32, f32);
extern "C" void drawScrollingOverlayQuad(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" void drawTextWithXWrap(s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern "C" void fn_80230650(s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern "C" void drawTextWithYWrap(s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern "C" double fmodThunk(double, double);
extern "C" double sin(double);
extern "C" f32 lbl_805634C0;
extern "C" f64 lbl_805634D0;
extern "C" f32 lbl_805634DC;

extern "C" u8 lbl_8033E140[];
extern "C" void uiContextRelease(void *);
extern "C" void UIStyle_release(s32);
extern "C" void *lbl_8033E1C4[];
#pragma push
#pragma small_data on
extern "C" char lbl_8055B88C;
#pragma pop


extern "C" void *pushIdentityUIContext(void);

extern "C" char derivedWidgetVtable[];
extern "C" char STR_UIBIG_RES_FMT[];
extern "C" char STR_IMAGE_LOAD_FAILED[];

extern "C" void localizeDecimalSeparator(char *);

extern "C" void localizeDecimalSeparator(char *);

#pragma push
#pragma small_data off
extern "C" char sTabBoxArtName[];
extern "C" char sTabBoxArtLoadFailMsg[];
extern "C" void *gTabItemBoxVtable[];
#pragma pop

extern "C" void drawBoxFill(s32, f32, f32, f32, f32);
extern "C" void drawSolidRect(s32, s32, f32, f32, f32, f32, f32);
extern "C" f32 lbl_80563514;
extern "C" { __declspec(section ".data") extern char lbl_8033E038; }
extern "C" u8 lbl_8055EFBC;
extern "C" char sGTextFormat[4];
extern "C" s32 countArtSetEntries(s32);
extern "C" void applyPictureEulerRotation(void *, f32, f32, f32);

extern "C" s32 createOverlayQuad(s32, s32, s32, s32, f32);
extern f32 lbl_805634E4;

extern "C" void *getCurrentItemIndex(void);
extern "C" void initUiWidgetFields(void *, s32, s32, s32, s32, s32);

extern "C" s32 drawOverlayQuad(s32);
extern "C" s32 updateOverlayQuadFrame(s32);

class WidgetNotifyTarget {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Call(s32, s32, s32, s32);
};

class Fn80229A94Dispatch {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void Call(s32, s32);
};

class Fn80229DE8Dispatch {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void Call(s32);
};

class Fn80229DE8Dispatch2 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void Call(s32, s32);
};

struct Fn8021C9D8Object {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void First();
    virtual void Second();
};

struct Fn80219264VTable {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Call(s32, s32);
};

struct Fn80229900VTable {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void Call(s32, s32);
};

struct Fn8021E8DCVTable {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual s32 Get();
};

struct Fn8021C4D4VTable {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual s32 At1C();
    virtual s32 At20();
};
#pragma push
#pragma small_data off
extern "C" u8 gStyledTextWidgetVtable[];
#pragma pop
extern f32 lbl_805634F0;
extern f32 lbl_805634F4;
extern f32 lbl_805634F8;
extern "C" void *uiContextNewFromTransform(f32);
extern "C" s32 strlen(const char *);
extern "C" f32 lbl_805634D8;
extern "C" f32 lbl_80563528;
#pragma push
#pragma small_data on
extern "C" char lbl_8055B8A8[];
#pragma pop
extern "C" void buildEulerRotationMatrix(void *, f32 *, s32, f32, f32, f32);
extern "C" void mat33Mul(void *, void *, void *);
extern "C" s32 stringListGetEntry(s32, s32, s32 *, s32, s32);
extern "C" void drawTextLine(char *, s32, s32, s32, f32, f32, f32, f32, f32);
extern "C" s32 movieOpen(s32, s32);
extern "C" s32 movieFinished(void);
extern "C" s32 movieMatchesName(s32);
extern f64 lbl_805634B8;
extern s32 sScreenWidth;
extern s32 sScreenHeight;
extern f32 lbl_8056357C;
extern f32 lbl_80563580;
extern "C" int lbl_8033F998[];
extern "C" int lbl_8033E350[];
extern "C" s32 movieDestroy(s32);
extern "C" void moviePlay(void);
extern "C" s32 gxGetImageArt(s32, void *);
extern "C" s32 gxGetImageWidth(s32);
extern "C" s32 gxGetImageHeight(s32);
extern "C" void *lbl_8033E878[];
extern "C" void *modelViewVtable[];
extern "C" void updateWidgetBindings(void *);
extern "C" f32 getFrameDeltaTime(void);
extern "C" f32 sArrowFadeSeconds;
extern "C" f32 lbl_80563510;
extern "C" void initArtWidget(void *, s32, s32, s32, s32, s32, s32);
extern "C" void refreshChoiceListWidget(void *);
extern "C" u8 memoryCardResourceVTable[];
extern "C" char sUnknownOptionText;
extern "C" int sprintf(char *, const char *, ...);
extern "C" void drawFormattedText(s32, s32, s32, s32, s32, s32);
extern "C" u8 columnWidgetVTable[];
extern "C" void refreshTextReadout(void *);
#define RET_802223C4 void*
extern "C" RET_802223C4 destroyGridMenuWidget(void *arg0, s32 arg1);
extern f32 floatHalf;
#pragma push
#pragma small_data off
extern "C" void *lbl_8033EC2C[];
#pragma pop
extern "C" f32 getActiveTimeSeconds(void);
extern "C" s32 packCellId(s32, s32);
extern "C" s32 suppressUiKeySound();
extern "C" s32 selectNextMenuEntry(s32);
extern "C" s32 selectPreviousMenuEntry(s32);
extern "C" s32 getCurrentUIContext(void);
extern "C" void UIContext_combine(void *, s32, s32);
extern "C" void pushUIContext(void *);
extern "C" void popUIContext(void);
extern "C" void drawTexturedQuad(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);

#pragma always_inline on
static inline void Rot3Vec(f32 *m, f32 *src, f32 *dst) {
    if (dst == src) {
        f32 x = src[0] * m[0] + src[1] * m[3] + src[2] * m[6];
        f32 y = src[0] * m[1] + src[1] * m[4] + src[2] * m[7];
        f32 z = src[0] * m[2] + src[1] * m[5] + src[2] * m[8];
        dst[0] = x;
        dst[1] = y;
        dst[2] = z;
    } else {
        dst[0] = src[0] * m[0] + src[1] * m[3] + src[2] * m[6];
        dst[1] = src[0] * m[1] + src[1] * m[4] + src[2] * m[7];
        dst[2] = src[0] * m[2] + src[1] * m[5] + src[2] * m[8];
    }
}
struct RotV3 { f32 x, y, z; };
static inline void Rot3Vec(f32 *m, RotV3 *src, RotV3 *dst) {
    if (dst == src) {
        f32 rx = src->z * m[6] + (src->x * m[0] + src->y * m[3]);
        f32 ry = src->z * m[7] + (src->x * m[1] + src->y * m[4]);
        f32 rz = src->z * m[8] + (src->x * m[2] + src->y * m[5]);
        dst->x = rx;
        dst->y = ry;
        dst->z = rz;
    } else {
        dst->x = src->z * m[6] + (src->x * m[0] + src->y * m[3]);
        dst->y = src->z * m[7] + (src->x * m[1] + src->y * m[4]);
        dst->z = src->z * m[8] + (src->x * m[2] + src->y * m[5]);
    }
}
#pragma always_inline reset

class ObjBF { public: virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void e(); virtual void f(); virtual void g(); virtual void h(); virtual s32 i(); virtual s32 j(); };

class TruckIface {
public:
    virtual ~TruckIface();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
};

class Dispatch19718 { public: virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void e(); virtual void f(); virtual void g(); virtual void set(s32, s32); };
class Dispatch19718_1C { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void set(s32, s32); };

class Vf78 { public:
virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();
virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14();
virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19();
virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23(); virtual void a24();
virtual void a25(); virtual void a26(); virtual void a27(); virtual s32 get();
};

class Vf78x { public:
 virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();
 virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
 virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14();
 virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19();
 virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23(); virtual void a24();
 virtual void a25(); virtual void a26(); virtual void a27(); virtual s32 get(); };

class V24x { public: virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void e(); virtual void f(); virtual void g(); virtual f32 get(); };
class V20x { public: virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual f32 get(); };
class V14x { public: virtual void a(); virtual void b(); virtual void c(); virtual f32 get(); };
class V18x { public: virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual f32 get(); };

class VfObjCall {
public:
    virtual void vf2(s32);
};

class VfObj {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual s32 vf28();
    virtual s32 vf29();
    virtual s32 vf30();
    virtual s32 vf31();    // vtable 0x84
          virtual s32 vf32();    // vtable 0x88
  };

struct S_80229DC8 {
    u8 pad_0x260[4];
    u8 field_268;
};

class Vf14Apply {
public:
    virtual void a();
    virtual void b();
    virtual void c();
    virtual void apply(s32, s32, s32, f32);
};

extern "C" void drawSw2Animation(s32);
extern "C" void requestFade(void *);
extern "C" void *gridMenuEntryAt(s32);
extern "C" void *lbl_8033F90C[];
extern "C" int sMenuTextWidgetVtable[];
extern "C" void releaseTextureRef(int);
extern "C" char lbl_8033DFB4[];
extern "C" s32 fn_80128668(void *);
extern "C" void addWidgetNotifyData(void *, s32, void *, s32);
extern "C" void freeNewArrayBlock(s32);
extern "C" int lbl_8033F4B8[];
extern "C" int sUiWidgetVtable[];
extern "C" void *constructWidget(void *, s32, s32, s32, s32, s32, s32);
extern "C" void *constructUiWidgetFromLayout(void *, void *);
extern "C" char lbl_8033E560[];
extern "C" char lbl_8033DA60[];
extern "C" s32 loadFontTexture(s32);
extern "C" void Abend_Panic(const char *, ...);
extern f32 lbl_8056351C;
extern f64 lbl_80563520;
extern "C" void unloadSw2Animation(s32);
extern "C" void deleteSw2MovieState(s32, s32);
extern "C" s32 fn_80128668(void *);
extern "C" s32 operatorNew(s32, const char *);
extern "C" s32 resetAnimState(void);
extern "C" void loadSw2Animation(s32, void *);
extern char sSwfElementVtable[];
extern char gMovieWidgetVTable[];
extern char kSw2MovieClassName[];


extern "C" void drawTextIntArgs(s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern "C" s32 operatorNewArray(void *, const char *);
extern "C" void *memcpy(void *, const void *, unsigned long);
extern "C" char *strcpy(char *, const char *);
extern "C" void *constructMenuTextWidget(void *, s32, s32, s32, s32, s32, s32, s32);
extern "C" void updateWidgetBounds(void *);
extern "C" u8 lbl_8033F3B0[];
extern "C" u8 TextLabelVTable[];
extern "C" void addWidgetNotifyData(void *, s32, void *, s32);
extern f32 oneScalar;
extern "C" f32 zeroScalar;
extern "C" void gxIsPointInsideImage(void *, s32, s32, s32, s32, void *);
extern char sWidgetNotifyOldDataTag[];
extern "C" void *lbl_8033E770[];
extern char lbl_8033F768[];
extern "C" u32 *getUiModeFlag(void);
extern "C" s32 constructUiWidgetBase(void *, s32, s32, s32, s32, s32);
extern "C" void UIStyle_drawText(s32, s32, s32, s32, s32);
extern "C" s32 gxGetImageFrameCount(s32);
extern "C" s32 gxDrawPictureAt(s32, s32, f32, f32, f32);
extern "C" void screenToCentered(f32 *, f32 *, s32, s32);
extern "C" void drawPicture(s32, s32, f32, f32, f32);
extern "C" f32 getPictureWidth(s32, s32);
extern "C" f32 getPictureHeight(s32, s32);
extern "C" void gxDrawPicture(s32, s32, f32, f32, f32, f32, f32);
extern "C" s32 gxGetImageWidth(s32);
extern "C" s32 gxGetImageHeight(s32);
extern "C" s32 gxCanvasSwitch(s32);
extern f32 zeroScalar;
extern f32 highlightFadeSeconds;
extern int lbl_8033F6E0[];
extern "C" char lbl_8033EBA0[];
extern "C" char sFloatSliderWidgetVtable[];
extern "C" s32 gTextColorShadow;

extern "C" void updateWidgetFadeTimers(void *);
#pragma push
#pragma small_data off
extern "C" char lbl_8033F548[];
#pragma pop
extern "C" void releaseImageArt(void *);
extern "C" s32 fn_80128668(void *);
extern "C" void *lbl_8033EDC8[];
extern "C" void *lbl_8033ED44[];

extern f32 minusOneScalar;
extern f32 timerExpireThreshold;
extern f32 oneScalar;
extern f32 fadeIdleLevel;
extern f32 fadeOutTimerFloor;
extern s32 screenWidthPx;
extern s32 screenHeightPx;
extern "C" s32 gxDefaultFillColor;
extern f32 lbl_80563500;

/* Save the drawing object's clip rectangle -- the four words left/top/right/bottom
 * at +0x14 -- into the caller's savedRect buffer (restoreCanvasClipRect restores it). */
/* Save a widget's clip rectangle (left/top/right/bottom words at +0x14) into the caller's buffer. */ extern "C" void saveCanvasClipRect(void *widget, void *savedRect) {
    s32 bottom, right, top, left;
    volatile s32 *clipWords = (volatile s32 *)((u8 *)widget + 0x14);
    s32 *saveWords = (s32 *)savedRect;
    left = clipWords[0];
    top = clipWords[1];
    right = clipWords[2];
    bottom = clipWords[3];
    saveWords[0] = left;
    saveWords[1] = top;
    saveWords[2] = right;
    saveWords[3] = bottom;
}

/* Restore a widget's clip rectangle (left/top/right/bottom words at +0x14) from a saved buffer. */ extern "C" void restoreCanvasClipRect(void *drawObj, void *savedRect) {
    /* Restore a drawing object's clip rectangle (the four s32 words at +0x14) from a saved buffer; inverse of saveCanvasClipRect. */
    s32 bottom, right, top, left;
    volatile s32 *savedWords = (volatile s32 *)savedRect;
    s32 *clipWords = (s32 *)((u8 *)drawObj + 0x14);
    left = savedWords[0];
    top = savedWords[1];
    right = savedWords[2];
    bottom = savedWords[3];
    clipWords[0] = left;
    clipWords[1] = top;
    clipWords[2] = right;
    clipWords[3] = bottom;
}

/* Clip the drawing object's rectangle to the one given: the object keeps only the part
 * it shares with (left, top, right, bottom) -- the later of the two left and top edges,
 * the earlier of the two right and bottom ones. saveCanvasClipRect and restoreCanvasClipRect save and
 * restore these same four words around a clipped draw. */
/* Clip a drawing object's rectangle to the intersection with the given rect. */ extern "C" void clipCanvasToRect(void *arg0, s32 left, s32 top, s32 right, s32 bottom) {
    /* the object's clip rectangle, the four words at +0x14 */
    struct ClipRect {
        u8 pad[0x14];
        s32 left;
        s32 top;
        s32 right;
        s32 bottom;
    };
    ClipRect *clip = (ClipRect *)arg0;
    s32 ownLeft;
    s32 ownTop;
    s32 ownRight;
    s32 ownBottom;
    s32 newLeft = left;
    s32 newTop = top;
    s32 newRight = right;
    s32 newBottom = bottom;

    ownLeft = clip->left;
    if (ownLeft > newLeft)
        newLeft = ownLeft;
    ownTop = clip->top;
    clip->left = newLeft;
    if (ownTop > newTop)
        newTop = ownTop;
    ownRight = clip->right;
    clip->top = newTop;
    if (ownRight < newRight)
        newRight = ownRight;
    ownBottom = clip->bottom;
    clip->right = newRight;
    if (ownBottom < newBottom)
        newBottom = ownBottom;
    clip->bottom = newBottom;
}

#pragma dont_inline on
/* Construct a UI widget base: install the widget vtable, initialize bounds/scales via initUiWidgetFields, cache the current item index at +0x23C and clear +0x240. */ extern "C" s32 constructUiWidgetBase(void *object, s32 left, s32 top, s32 right, s32 bottom, s32 flags) {
    /* Construct a UI/widget object: install its vtable, initialize base fields, cache a shared object, and clear its state. */
    *(void **)object = sUiWidgetVtable;
    initUiWidgetFields(object, left, top, right, bottom, flags);
    *(void **)((u8 *)object + 0x23C) = getCurrentItemIndex();
    *(s32 *)((u8 *)object + 0x240) = 0;
    return (s32)object;
}
#pragma dont_inline reset

#pragma push
#pragma scheduling invalid_target
/* Base UI widget constructor taking a layout/bounds record: install the widget vtable and initialize the widget's bounds from the record's x, y, width, height and flags, then cache the current item index and clear the linked-item field. */ extern "C" void *constructUiWidgetFromLayout(void *widget, void *layoutRecord) {
    /* Constructs an object: installs vtable sUiWidgetVtable, initializes its bounds
     * from arg1 (x, y, w, h, flags), sets field +0x23C from getCurrentItemIndex(), and
     * clears field +0x240. */
    *(void **)widget = sUiWidgetVtable;
    register void *bounds = layoutRecord;
    s32 y = *(s32 *)((u8 *)layoutRecord + 0xC);
    s32 x = *(s32 *)((u8 *)layoutRecord + 8);
    initUiWidgetFields(widget, x, y,
                x + *(s32 *)((u8 *)bounds + 0x14),
                y + *(s32 *)((u8 *)bounds + 0x18),
                *(s32 *)((u8 *)bounds + 0x10));
    *(void **)((u8 *)widget + 0x23C) = getCurrentItemIndex();
    *(s32 *)((u8 *)widget + 0x240) = 0;
    return widget;
}
#pragma pop
#define constructUiWidgetFromLayout() ((void (*)(void))constructUiWidgetFromLayout)()

/* Initializes UI bounds/state fields: enables flags, sets default scales/extents, stores bounds/flags, and clears transient state. */
/* Initialize a UI widget's bounds, default scales (-1/+1), visibility flags, and clear transient state. */ extern "C" void initUiWidgetFields(void *obj, s32 left, s32 top, s32 right, s32 bottom, s32 flags) {
    *(u8 *)((u8 *)obj + 0x1A) = 1;
    *(u8 *)((u8 *)obj + 0x1B) = 1;
    *(f32 *)((u8 *)obj + 0x1C) = -1.0f;
    *(f32 *)((u8 *)obj + 0x20) = -1.0f;
    *(f32 *)((u8 *)obj + 0x24) = 1.0f;
    *(f32 *)((u8 *)obj + 0x28) = 1.0f;
    *(u8 *)((u8 *)obj + 0x234) = 1;
    *(s32 *)((u8 *)obj + 0x238) = 0;
    *(u8 *)((u8 *)obj + 0x18) = 0;
    *(s32 *)((u8 *)obj + 0x230) = 0;
    *(s32 *)((u8 *)obj + 4) = left;
    *(s32 *)((u8 *)obj + 0xC) = right;
    *(s32 *)((u8 *)obj + 8) = top;
    *(s32 *)((u8 *)obj + 0x10) = bottom;
    *(s32 *)((u8 *)obj + 0x14) = flags;
    *(u8 *)((u8 *)obj + 0x19) = 0;
    *(s32 *)((u8 *)obj + 0x2C) = 0;
}

/* Updates fade timers at +0x1C/+0x20 based on state flag +0x1A, decaying by dt * rate until threshold and setting dirty flag +0x234 on transitions. */
/* Decays the widget's on/off fade timers (+0x1C/+0x20) by rate * frame time; when a timer passes timerExpireThreshold the shown flag at +0x1A flips and the dirty flag +0x234 is set, otherwise the timer resets to minusOneScalar. */ extern "C" void updateWidgetFadeTimers(void *obj) {
    u8 *p = (u8 *)obj;
    u8 state;
    f32 onExpireAt;
    f32 onDecayRate;
    f32 onTimer;
    f32 onDecay;
    f32 frameDt;
    f32 onRemaining;
    f32 offExpireAt;
    f32 offDecayRate;
    f32 offTimer;
    f32 offDecay;
    f32 frameDt2;
    f32 offRemaining;
    if (*(u8 *)(p + 0x1A) != 0) {
        if (*(f32 *)(p + 0x1C) >= zeroScalar) {
            frameDt = getFrameDeltaTime();
            onDecayRate = *(f32 *)(p + 0x24);
            onTimer = *(f32 *)(p + 0x1C);
            onDecay = onDecayRate * frameDt;
            onExpireAt = timerExpireThreshold;
            onRemaining = onTimer - onDecay;
            *(f32 *)(p + 0x1C) = onRemaining;
            if (onRemaining <= onExpireAt) {
                state = *(u8 *)(p + 0x1A);
                if ((unsigned)state != 0) {
                    if (state != 0) {
                        *(u8 *)(p + 0x234) = 1;
                    }
                    *(u8 *)(p + 0x1A) = 0;
                }
                *(f32 *)(p + 0x1C) = minusOneScalar;
            }
        }
    } else {
        *(f32 *)(p + 0x1C) = minusOneScalar;
    }
    if (*(u8 *)(p + 0x1A) == 0) {
        if (*(f32 *)(p + 0x20) >= zeroScalar) {
            frameDt2 = getFrameDeltaTime();
            offDecayRate = *(f32 *)(p + 0x28);
            offTimer = *(f32 *)(p + 0x20);
            offDecay = offDecayRate * frameDt2;
            offExpireAt = timerExpireThreshold;
            offRemaining = offTimer - offDecay;
            *(f32 *)(p + 0x20) = offRemaining;
            if (offRemaining <= offExpireAt) {
                state = *(u8 *)(p + 0x1A);
                if (!state) {
                    *(u8 *)(p + 0x1A) = 1;
                    *(u8 *)(p + 0x234) = 1;
                }
                *(f32 *)(p + 0x20) = minusOneScalar;
            }
        }
    } else {
        *(f32 *)(p + 0x20) = minusOneScalar;
    }
}

#pragma dont_inline on
#pragma push
#pragma scheduling 603
  /* Base UI widget destructor: install the widget vtable, free each owned subobject
     pointer (0x10-byte slots from +0x3C, count at +0x230), and free this object when
     deletingFlag > 0. */
/* Base UI widget destructor: install the widget vtable, free owned subobject slots, free the object if deletingFlag > 0. */ extern "C" void *destroyWidgetBase(void *self, u32 deletingFlag) {
    u8 *slot;
    s32 slotIndex;

    if (self != 0) {
        *(void **)self = sUiWidgetVtable;
        slot = (u8 *)self;
        slotIndex = 0;
        while (slotIndex < *(s32 *)((u8 *)self + 0x230)) {
            freeNewArrayBlock(*(s32 *)(slot + 0x3C));
            slot += 0x10;
            slotIndex++;
        }
        if ((s32)deletingFlag > 0) {
            fn_80128668(self); /* Mem_freeObject: free through the ring heap */
        }
    }
    return self;
}
#pragma pop
#pragma dont_inline off

struct MovieWidgetLayout {
    void *vtable;    /* 0x000 */
    u8 pad_004[0x250];
    s32 movieHandle; /* 0x254 active movie handle opened by movieOpen */
};
#define MovieWidget_vtable lbl_8033E350
#define Movie_destroy      movieDestroy
#define Widget_dtor        destroyWidgetBase
#define Mem_freeObject     fn_80128668

/* Move the widget to (left, top), updating its right/bottom edges from its width and current height. */ extern "C" void moveWidgetTo(void *widget, s32 left, s32 top) {
    /* Move the widget to (left, top), updating its right/bottom edges from its width and current height. */
    s32 bottom;
    s32 right;
    right = left + ((VfObj *)widget)->vf28();
    *(s32 *)((u8 *)widget + 4) = left;
    bottom = top + (*(s32 *)((u8 *)widget + 0x10) - *(s32 *)((u8 *)widget + 8));
    *(s32 *)((u8 *)widget + 0xC) = right;
    *(s32 *)((u8 *)widget + 8) = top;
    *(s32 *)((u8 *)widget + 0x10) = bottom;
}

#pragma scheduling invalid_target
// Invokes the widget's virtual Call with its stored left/top plus the given x/y offsets.
extern "C" void callWidgetWithOffset(void *widget, s32 dx, s32 dy) {
    // Invoke the widget's virtual Call with its stored left/top plus the x/y offsets.
    ((Fn80219264VTable *)widget)->Call(
        *(s32 *)((u8 *)widget + 4) + dx,
        *(s32 *)((u8 *)widget + 8) + dy);
}
#pragma scheduling on
/* Compute a widget's right/bottom edge fields (+0xC/+0x10) from its left/top position (+4/+8) plus the given width and height. */ extern "C" void setWidgetEdges(void *widget, s32 width, s32 height) {
    /* Set the widget's right/bottom edges (+0xC/+0x10) from its left/top position plus the given width and height. */
    *(s32 *)((u8 *)widget + 0xC) = *(s32 *)((u8 *)widget + 4) + width;
    *(s32 *)((u8 *)widget + 0x10) = *(s32 *)((u8 *)widget + 8) + height;
}

/* Intentional no-op (compiles to a bare return): a do-nothing default hook used by the widget/layout code. */
/* Intentional no-op: do-nothing default pre-draw hook in the widget/layout code. */ extern "C" void widgetPreDrawHook(void) {

}

#pragma dont_inline on
/* Base widget message handler (vtable sUiWidgetVtable, slot 0x64).  The base
 * widget class claims no message, so it always answers 0 ("not handled");
 * derived widgets' handlers call it as the fallback for every key they do not
 * use themselves (see cursorIconOnMessage, soundListOnMessage and the text field's handler). */
/* Base widget message handler (sUiWidgetVtable slot 0x64): the base class claims no message, so it always answers 0 ("not handled"); derived handlers call it as their fallback. */ extern "C" s32 baseWidgetOnMessage(void *widget, s32 message) { return 0; }
extern "C" int memcmp(const void *, const void *, size_t);
extern "C" void *memcpy(void *, const void *, size_t);
#pragma use_lmw_stmw off
/* For each tracked slot, copy changed source data to destination and
 * invoke the slot callback; then update this object's internal timers/state. */
/* For each of the widget's tracked binding slots (count at +0x230, stride 0x10), copy the source buffer (+0x30) to the destination (+0x3C) when memcmp shows it changed and fire the vtable's Call(+0x34 id, +0x30 src) notify; then update the widget's fade timers. */ extern "C" void updateWidgetBindings(void *widget) {
    char *slot = (char *)widget;
    size_t size;
    void *src;
    void *dst;
    s32 index;

    for (index = 0; index < *(s32 *)((u8 *)widget + 0x230); slot += 0x10, index++) {
        size = *(size_t *)(slot + 0x38);
        dst = *(void **)(slot + 0x3C);
        src = *(void **)(slot + 0x30);
        if (memcmp(src, dst, size) != 0) {
            memcpy(dst, src, size);
            ((Fn80229900VTable *)widget)->Call(*(s32 *)(slot + 0x34), *(s32 *)(slot + 0x30));
        }
    }
    ((void (*)(void *))updateWidgetFadeTimers)(widget);
}
#pragma use_lmw_stmw reset
extern "C" void UIWindow_HideGroupImpl(s32, s32, f32);
extern "C" void UIWindow_ShowGroupImpl(s32, s32, f32);

/* Tail-call thunk into updateWidgetFadeTimers; no extra argument or state touched. */ extern "C" void updateWidgetFadeTimersThunk(void) { ((void (*)(void))updateWidgetFadeTimers)(); }

extern f32 minusOneScalar;
extern f32 oneScalar;
extern f32 fadeIdleLevel;
extern f32 fadeOutTimerFloor;
#pragma push
#pragma scheduling invalid_target
/* Fade a widget slot in: below the 0.1f idle level mark it visible (flag +0x1A, dirty +0x234) and stop; otherwise, if it was hidden and its fade-in timer +0x20 is fresh, reset that timer to oneScalar and set the decay rate +0x28 to oneScalar/max(value, idle level), then start the fade-in timer +0x1C at minusOneScalar. */ extern "C" void UIWindow_FadeInSlot(void *widget, f32 value) {
    /* Update fade flags/timers based on a threshold: mark active when below it, otherwise initialize/reset fade timing. */
    register f32 threshold = fadeIdleLevel;
    if (value < threshold) {
        if (*(u8 *)((u8 *)widget + 0x1A) != 0)
            return;
        *(u8 *)((u8 *)widget + 0x1A) = 1;
        *(u8 *)((u8 *)widget + 0x234) = 1;
        return;
    }
    if (*(u8 *)((u8 *)widget + 0x1A) == 0) {
        if (*(f32 *)((u8 *)widget + 0x20) < fadeOutTimerFloor) {
            f32 fadeDivisor;
            *(f32 *)((u8 *)widget + 0x20) = oneScalar;
            if (value > threshold)
                fadeDivisor = value;
            else
                fadeDivisor = threshold;
            *(f32 *)((u8 *)widget + 0x28) = oneScalar / fadeDivisor;
        }
    }
    *(f32 *)((u8 *)widget + 0x1C) = minusOneScalar;
}
#pragma scheduling on
#pragma pop
/* Fades a widget slot out: when `value` is under the minimum fade amount the widget is
 * hidden at once (visible flag +0x1A cleared, dirty flag +0x234 set); otherwise, while
 * its fade timer +0x1C has not yet expired (fadeOutTimerFloor), the timer resets to
 * oneScalar and the decay rate +0x24 becomes oneScalar/value, then the fade-out timer
 * +0x20 resets to minusOneScalar. */
extern "C" void UIWindow_FadeOutSlot(void *obj, f32 value) {
    const f32 minFadeAmount = 0.1f;
    if (value < minFadeAmount) {
        u8 shown = *(u8 *)((u8 *)obj + 0x1A);
        if (shown == 0)
            return;
        if (shown != 0)
            *(u8 *)((u8 *)obj + 0x234) = 1;
        *(u8 *)((u8 *)obj + 0x1A) = 0;
        return;
    }
    if (*(u8 *)((u8 *)obj + 0x1A) != 0) {
        if (*(f32 *)((u8 *)obj + 0x1C) < fadeOutTimerFloor) {
            *(f32 *)((u8 *)obj + 0x1C) = oneScalar;
            *(f32 *)((u8 *)obj + 0x24) = oneScalar / MAX(value, minFadeAmount);
        }
    }
    *(f32 *)((u8 *)obj + 0x20) = minusOneScalar;
}

#pragma dont_inline on
/* Registers a watch entry: copies `size` bytes at `data` (tag picks which watch
 * kind) into the widget's old-data list at +0x30 (stride 0x10, count at +0x230)
 * so the widget is told when the watched value changes. */
extern "C" void addWidgetNotifyData(void *widget, s32 tag, void *data, s32 size) {
    void *copy = (void *)operatorNewArray((void *)size, sWidgetNotifyOldDataTag);
    *(s32 *)((u8 *)widget + ((*(s32 *)((u8 *)widget + 0x230)) << 4) + 0x34) = tag;
    *(s32 *)((u8 *)widget + ((*(s32 *)((u8 *)widget + 0x230)) << 4) + 0x30) = (s32)data;
    *(s32 *)((u8 *)widget + ((*(s32 *)((u8 *)widget + 0x230)) << 4) + 0x38) = size;
    *(void **)((u8 *)widget + ((*(s32 *)((u8 *)widget + 0x230)) << 4) + 0x3C) = copy;
    memcpy(copy, data, (unsigned long)size);
    *(s32 *)((u8 *)widget + 0x230) = *(s32 *)((u8 *)widget + 0x230) + 1;
}
#pragma dont_inline reset

extern "C" void focusNextSelectableWidget(s32);
extern void UiGroup_SetCurrentWidget(s32, s32);
#pragma dont_inline on
// Tab handler: advance the focus of the menu group this widget belongs to
// (its pointer is held at +0x2C) to the next selectable widget.
/* Tab handler: advance the focus of the widget's menu group (pointer at +0x2C) to the next selectable widget via focusNextSelectableWidget. */ extern "C" void focusNextWidget(void* widget) {
    focusNextSelectableWidget(*(s32*)((u8*)widget + 0x2C));
}
#pragma dont_inline reset

// Clear this widget's menu-screen current selection (screen held at +0x2C).
extern "C" void clearMenuScreenSelection(void* widget) {
    UiGroup_SetCurrentWidget(*(s32*)((u8*)widget + 0x2C), 0);
}

extern "C" void UiGroup_FocusPreviousWidget(s32);
#pragma dont_inline on
// Tab navigation: hand the menu-group pointer held by this widget at +0x2C to
// the group's selectable-widget focus search.
/* Shift-Tab handler: hand the widget's menu-group pointer (+0x2C) to the group's previous-selectable-widget focus search. */ extern "C" void focusPreviousWidget(void* widget) {
    UiGroup_FocusPreviousWidget(*(s32*)((u8*)widget + 0x2C));
}
#pragma dont_inline reset

/* Enable text scrolling on this menu widget: store the negated x/y offsets as the
 * scroll origin (+0x244/+0x248) and set the scroll-enabled flag byte (+0x24C),
 * which applyTextScrollOffset later applies to the widget's target position (+0x454/+0x458). */
/* Enable text scrolling on a menu widget by storing the negated x/y scroll origin and setting the scroll-enabled flag. */ extern "C" void setTextScrollOrigin(void *widget, s32 offsetX, s32 offsetY) {
    s32 scrollX = -offsetX;
    s32 scrollY = -offsetY;
    *(s32 *)((u8 *)widget + 0x244) = scrollX;
    *(u8 *)((u8 *)widget + 0x24C) = 1;
    *(s32 *)((u8 *)widget + 0x248) = scrollY;
}

#pragma scheduling on
/* Apply this widget's enabled text scroll to its target's position: add the scroll
 * origin (+0x244/+0x248, set by setTextScrollOrigin) and the given offsets to the target
 * (widget +0x2C) position at +0x454/+0x458; nothing happens unless +0x24C is set. */
extern "C" void applyTextScrollOffset(void* widget, s32 addX, s32 addY) {
char *__repair_addr;

    void* target = *(void**)((u8*)widget + 0x2C);
    if (*(u8*)((u8*)widget + 0x24C) != 0) {
        s32 deltaX = *(s32*)((u8*)widget + 0x244) + addX;
        s32 posX = *(s32*)((u8*)target + 0x454);
        s32 deltaY = *(s32*)((u8*)widget + 0x248) + addY;
        s32 posY = *(s32*)((u8*)target + 0x458);
__repair_addr = (char *)((u8*)target + 0x454);

        *(s32*)(__repair_addr) = (deltaX) + (posX);
        *(s32*)((u8*)target + 0x458) = posY + deltaY;
    }
}
/* Construct a menu text widget: base bounds, the menu-text vtable, scroll offsets zeroed, and the cursor/style fields at 0x24C-0x250. */ extern "C" void *constructMenuTextWidget(void *obj, s32 x, s32 y, s32 flags, s32 drawArg, s32 width, s32 height, s32 unused) {
    /* Initialize a menu text widget: set up base bounds, vtable, and fields at 0x244-0x250. */
    constructUiWidgetBase(obj, x, y, x + width, y + height, flags);
    *(s32 *)((u8 *)obj + 0x244) = 0;
    *(void **)obj = sMenuTextWidgetVtable;
    *(s32 *)((u8 *)obj + 0x248) = 0;
    *(s32 *)((u8 *)obj + 0x24C) = flags;
    *(s32 *)((u8 *)obj + 0x250) = drawArg;
    return obj;
}

/* Draw this menu text widget (its draw method, vtable slot 0x24 of the widget
 * vtables lbl_8033F768 and sMenuTextWidgetVtable): first make arg1 the canvas drawing
 * happens on -- gxCanvasSwitch swaps it into gxcanvas' current-canvas global
 * gxCurrentCanvas -- then hand the text drawer UIStyle_drawText the widget's +0x250
 * field (an argument the drawer no longer uses), its own offsets +0x244 and
 * +0x248, the string vf32() (vtable 0x88) answers with, and the draw style
 * vf31() (vtable 0x84) answers with: bit 0 marks the entry the menu cursor
 * stands on and bit 1 the UI mode, which pick the drawer's colour and offset
 * pair. */
/* Draws a menu text widget's string with UIStyle_drawText after switching to its canvas. */ extern "C" void drawMenuTextWidget(void *widget, s32 canvas) {
    gxCanvasSwitch(canvas);
    VfObj *obj = (VfObj *)widget;
    s32 style = obj->vf31();
    s32 text = obj->vf32();
    UIStyle_drawText(*(s32 *)((u8 *)widget + 0x250), *(s32 *)((u8 *)widget + 0x244), *(s32 *)((u8 *)widget + 0x248), text, style);
}

/* Default no-argument widget virtual: answers 0 (no result / unimplemented
 * query); subclasses override it where the query is meaningful.  It sits in the
 * widget-default cluster, between the menu-text and generic text draw hooks. */
extern "C" s32 widgetQueryStubReturnsZero(void) {
    return 0;
}

#pragma push
#pragma scheduling invalid_target
/* Draw this widget's text: compute the on-screen bounds from the widget rect
 * (+4/+8/+0x10) plus its scroll offsets (+0x244/+0x248), query the vtable for the
 * content height (vf28), draw style (vf31) and string (vf32), and forward them to
 * drawTextIntArgs at full scale. */
extern "C" void drawWidgetText(void *arg0) {
    register void *self = arg0;
    register s32 textSlot;
    register s32 textIndex;
    register s32 height;
    register s32 left;
    register s32 top;
    top = *(s32 *)((u8 *)self + 8);
    left = *(s32 *)((u8 *)self + 4);
    height = *(s32 *)((u8 *)self + 0x10) - top;
    textIndex = ((VfObj *)self)->vf31();
    textSlot = ((VfObj *)self)->vf32();
    register s32 contentHeight = ((VfObj *)self)->vf28();
    f32 scale = 1.0f;
    ((void (*)(s32, s32, s32, s32, s32, s32, s32, s32, f32, u8))drawTextIntArgs)(
        *(s32 *)((u8 *)self + 0x250),
        *(s32 *)((u8 *)self + 0x244) + left,
        *(s32 *)((u8 *)self + 0x248) + top,
        *(s32 *)((u8 *)self + 0x24C),
        contentHeight, height, textSlot, textIndex, scale, 0);
}
#pragma scheduling on
#pragma pop

extern "C" void screenToViewportRect(s32, s32, s32, s32, s32 *, s32 *, s32 *, s32 *);
/* Recompute this widget's on-screen bounds from its layout data and update its position and size. */ extern "C" void updateWidgetBounds(void *widget) {
    /* Recompute this label/widget's bounds from its layout data and update its position/size. */
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    s32 originY;
    s32 width;
    s32 rightEdge;
    s32 bottomEdge;

    screenToViewportRect(*(s32 *)((u8 *)widget + 0x250), ((VfObj *)widget)->vf32(),
        *(s32 *)((u8 *)widget + 0x244) + *(s32 *)((u8 *)widget + 4),
        *(s32 *)((u8 *)widget + 0x248) + *(s32 *)((u8 *)widget + 8),
        &left, &top, &right, &bottom);
    left = left < *(s32 *)((u8 *)widget + 4) ? left : *(s32 *)((u8 *)widget + 4);
    originY = *(s32 *)((u8 *)widget + 4);
    width = ((VfObj *)widget)->vf28();
    right = right > originY + width ? right : originY + width;
    top = top < *(s32 *)((u8 *)widget + 8) ? top : *(s32 *)((u8 *)widget + 8);
    bottom = bottom > *(s32 *)((u8 *)widget + 0x10) ? bottom : *(s32 *)((u8 *)widget + 0x10);
    *(s32 *)((u8 *)widget + 0x244) += *(s32 *)((u8 *)widget + 4) - left;
    *(s32 *)((u8 *)widget + 0x248) += *(s32 *)((u8 *)widget + 8) - top;
    ((Dispatch19718_1C *)widget)->set(left, top);
    rightEdge = right - left;
    bottomEdge = bottom - top;
    setWidgetEdges(widget, rightEdge, bottomEdge);
}

/* Construct a named menu-text widget: menu text base, this widget's vtable, the name copy, a watched notify id and a bounds update. */ extern "C" void *constructNamedMenuTextWidget(void *widget, s32 left, s32 top, char *text, s32 notifyId, s32 style, s32 unused, s32 flags) {
    /* Initialize the object, install its vtable, copy the name, store arg4, and run setup. */
    ((void *(*)(void *, s32, s32, s32, s32, s32, s32, s32))constructMenuTextWidget)(widget, left, top, 0, style, 0, 0, flags);
    *(void **)widget = lbl_8033F768;
    strcpy((char *)widget + 0x258, text);
    *(s32 *)((u8 *)widget + 0x254) = notifyId;
    addWidgetNotifyData(widget, 0, (void *)notifyId, 1);
    updateWidgetBounds(widget);
    return widget;
}

extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_80219900(void *self, int shouldDelete) {
    /* Destroys a MemorySoundArchive instance and optionally deletes it. */
    if (self != 0) {
        destroyWidgetBase(self, 0);
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}

#pragma dont_inline on
/* Forward a widget message to the default message handler (baseWidgetOnMessage),
 * which always reports the message as unhandled. Kept out-of-line by the
 * surrounding #pragma dont_inline so the call is a tail call. */
/* Widget vtable message entry that forwards straight to the base handler (unhandled fallback), kept out-of-line as a tail call by the surrounding pragma. */ extern "C" s32 uiWidgetForwardMessageThunk(void *widget, s32 message) {
    return baseWidgetOnMessage(widget, message);
}
#pragma dont_inline reset
/* Construct a widget like constructWidget, then store a watched 4-byte value pointer at +0x254, install the derived vtable, and register a notify watch on it when nonzero. */ extern "C" void *constructWidgetWithWatch(void *self, s32 x, s32 y, s32 flags, s32 drawer, s32 watched) {
    /* Initialize a UI object: set up base layout, store arg5 at 0x254, install vtable lbl_8033F4B8, and optionally attach data when arg5 is nonzero. */
    constructWidget(self, x, y, flags, 0, 0, drawer);
    *(s32 *)((u8 *)self + 0x254) = watched;
    *(void **)self = lbl_8033F4B8;
    if (watched != 0) {
        addWidgetNotifyData(self, 0, (void *)watched, 4);
    }
    return self;
}

extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_802199D0(void *self, int shouldDelete) {
    /* Destroy a base subobject and optionally delete storage. */
    if (self != 0) {
        destroyGridMenuWidget(self, 0);
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}

/* One record of the menu layout script; the widget factory fn_802123B8 builds
   an object from each record.  Only the fields the text-label constructor
   reads are named here. */
struct LayoutEntry {
    u8 pad0[0x4];
    s32 drawKind; /* 0x04: which draw routine the label runs (see drawArtWidget) */
    u8 pad8[0x94];
    s32 field9C;  /* -> label+0x250: value shown when nothing is being watched */
    s32 fieldA0;  /* -> label+0x254: text style handed to the draw call */
    s32 fieldA4;  /* -> label+0x280: draw the glyph at its own size */
};

/* The dynamic text-label widget's vtable (0x284-byte object; built by
   constructTextLabel, drawn by drawArtWidget, destroyed by destroyArtWidget). */

#pragma push
#pragma use_lmw_stmw off
/* Builds a dynamic text label from a menu layout record and initializes its font, text and fit scale. */ extern "C" void *constructTextLabel(void *textLabel, LayoutEntry *entry, s32 textData, s32 watchSource) {
    /* Build one dynamic text label (0x284 bytes) for a layout record: run the
       base widget constructor over the raw object, install this class's
       vtable, then let initArtWidget pick the font and the scale that fits the
       string in the box.  `text` is the string to draw and `watched` the
       value (or font file name) the label follows; the factory picks both out
       of the record. */
    constructUiWidgetFromLayout(); /* base constructor; label and entry are still in r3/r4 */
    *(void **)textLabel = TextLabelVTable;
    initArtWidget(textLabel, entry->drawKind, textData, entry->field9C, watchSource,
        entry->fieldA0, entry->fieldA4 != 0);
    return textLabel;
}

extern "C" s32 fn_80232B70(s32);
extern "C" f32 getTextWidth(s32, s32, f32);
extern "C" s32 ArtSetGet(s32);
extern "C" void releaseArtSet(void *);
extern char lbl_8033D8B8[];

/* The fields initArtWidget sets up below the 0x244-byte base widget, which the
 * drawer drawArtWidget and the destructor destroyArtWidget read back:
 *   0x244 kind: what the label draws (2,4,5 text; 3,6,8,9 a picture)
 *   0x248 the loaded resource: a gText font (text) or an ArtSet (picture)
 *   0x24C the font file name, or the value the label follows (3,6)
 *   0x250 value shown while nothing is being followed (layout field 9C)
 *   0x254 text style handed to the draw call (layout field A0)
 *   0x258 the string as handed in, and 0x25C the label's own 32-byte copy
 *   0x27C the scale the string is drawn at (f32)
 *   0x280 draw the glyphs at their own size (layout field A4)
 * The base widget holds its box at 0x08/0x10 (bottom - top is its height) and
 * answers its width through vtable slot 0x70 (VfObj::vf28). */
#pragma push
#pragma processor 750
/* Configure a dynamic text-label (ArtWidget): copy its string, load its font or art set, and compute the scale that fits the text in the widget's box. */ extern "C" void initArtWidget(void *widget, s32 kind, s32 text, s32 idleValue, s32 watched, s32 style, s32 ownSize) {
    /* Set up one dynamic text label (constructTextLabel builds the object this runs on):
     * remember what it draws -- the string `text`, the value or font name it
     * follows, where to put it -- and work out the scale to draw the string at so
     * it fits the widget.  Kinds 2, 4 and 5 draw text, so the gText font named by
     * `watched` is loaded; kinds 3, 6, 8 and 9 draw a picture, so the ArtSet named
     * by the string is loaded instead, and kinds 3 and 6 also start following the
     * value at `watched`.  The scale is the smaller of two ratios, the widget's
     * width over the font's own height and the box's height over the width of the
     * string -- kinds 2 and 5 pair those two the other way round.  An unknown kind
     * is only reported. */
    #define GTexLoadFont   loadFontTexture /* gText: the font texture of an archive file name */
    #define GTexFontHeight fn_80232B70 /* gText: a font's nominal glyph height */
    #define GTexMeasure    getTextWidth /* gText: how wide a string is in a font */
    #define ArtSetLoad     ArtSetGet /* the ArtSet picture set of a resource name */
    #define WatchValue     addWidgetNotifyData /* start following the value at a pointer */
    #define FLOAT_ONE      oneScalar /* 1.0f */
    #define UNKNOWN_KIND   lbl_8033D8B8 /* "ArtWidget: unknown type %d" */

    const char *str = (const char *)text;
    const char *src = str;
    s32 count = 32;
    u8 *obj = (u8 *)widget;
    char *dst = (char *)obj + 0x25C;
    *(s32 *)(obj + 0x24C) = watched;
    *(s32 *)(obj + 0x258) = (s32)str;
    *(s32 *)(obj + 0x254) = style;
    *(s32 *)(obj + 0x250) = idleValue;
    *(s32 *)(obj + 0x244) = kind;
    while ((*dst++ = *src++) != 0) {
        if (--count <= 0) { dst[-1] = 0; break; }
    }
    f32 one = FLOAT_ONE;
    *(u8 *)(obj + 0x280) = ownSize;
    *(s32 *)(obj + 0x248) = 0;
    s32 fontName = 0;
    *(f32 *)(obj + 0x27C) = one;
    if (kind != 6 && kind != 3) fontName = watched;
    switch (kind) {
    case 4:
        if (fontName) {
            *(s32 *)(obj+0x248) = GTexLoadFont(fontName);
            s32 fontHeight = GTexFontHeight(*(s32 *)(obj+0x248));
            s32 minFontHeight = fontHeight < 1 ? 1 : fontHeight;
            f32 heightScale = (f32)((VfObj *)obj)->vf28() / (f32)minFontHeight;
            f32 textWidth = GTexMeasure(*(s32 *)(obj+0x248),(s32)str,FLOAT_ONE);
            textWidth = textWidth > FLOAT_ONE ? textWidth : FLOAT_ONE;
            f32 widthScale = (f32)(*(s32 *)(obj+0x10)-*(s32 *)(obj+8)) / textWidth;
            *(f32 *)(obj+0x27C) = heightScale < widthScale ? heightScale : widthScale;
        }
        break;
    case 2:
        if (fontName) {
            *(s32 *)(obj+0x248) = GTexLoadFont(fontName);
            s32 fontHeight = GTexFontHeight(*(s32 *)(obj+0x248));
            f32 heightScale = (f32)(*(s32 *)(obj+0x10)-*(s32 *)(obj+8)) / (f32)(fontHeight < 1 ? 1 : fontHeight);
            f32 textWidth = GTexMeasure(*(s32 *)(obj+0x248),(s32)str,FLOAT_ONE);
            textWidth = textWidth > FLOAT_ONE ? textWidth : FLOAT_ONE;
            f32 widthScale = (f32)((VfObj *)obj)->vf28() / textWidth;
            *(f32 *)(obj+0x27C) = heightScale < widthScale ? heightScale : widthScale;
        }
        break;
    case 9:
        *(s32 *)(obj+0x248) = ArtSetLoad((s32)str);
        break;
    case 3: case 6: case 8:
        *(s32 *)(obj+0x248) = ArtSetLoad((s32)str);
        if(watched) WatchValue(obj,0,(void *)watched,4);
        break;
    case 5:
        if (fontName) {
            *(s32 *)(obj+0x248) = GTexLoadFont(fontName);
            s32 fontHeight = GTexFontHeight(*(s32 *)(obj+0x248));
            f32 heightScale = (f32)(*(s32 *)(obj+0x10)-*(s32 *)(obj+8)) / (f32)(fontHeight < 1 ? 1 : fontHeight);
            f32 textWidth = GTexMeasure(*(s32 *)(obj+0x248),(s32)str,FLOAT_ONE);
            textWidth = textWidth > FLOAT_ONE ? textWidth : FLOAT_ONE;
            f32 widthScale = (f32)((VfObj *)obj)->vf28() / textWidth;
            *(f32 *)(obj+0x27C) = heightScale < widthScale ? heightScale : widthScale;
        }
        break;
    default: Abend_Panic(UNKNOWN_KIND); break;
    }
    #undef GTexLoadFont
    #undef GTexFontHeight
    #undef GTexMeasure
    #undef ArtSetLoad
    #undef WatchValue
    #undef FLOAT_ONE
    #undef UNKNOWN_KIND
}

extern "C" void *destroyArtWidget(void *widget, s32 shouldDelete) {
    /* Destructor of the dynamic text-label widget (built by constructTextLabel): restore the
       class vtable, release the resource loaded at +0x248 according to the draw kind at
       +0x244 (kinds 2/4/5 are text -> gText font block, kinds 3/6/8/9 are pictures ->
       ArtSet), clear the resource slot, run the base widget destructor, and free the
       storage when shouldDelete > 0. */
    if (widget != 0) {
        *(void **)widget = TextLabelVTable;
        switch (*(s32 *)((u8 *)widget + 0x244)) {
        case 3:
        case 6:
        case 8:
        case 9:
            if (*(void **)((u8 *)widget + 0x248) != 0)
                releaseArtSet(*(void **)((u8 *)widget + 0x248));
            break;
        case 2:
        case 4:
        case 5:
            if (*(void **)((u8 *)widget + 0x248) != 0)
                releaseFontBlock(*(void **)((u8 *)widget + 0x248));
            break;
        }
        *(void **)((u8 *)widget + 0x248) = 0;
        destroyWidgetBase(widget, 0);
        if (shouldDelete > 0)
            fn_80128668(widget);
    }
    return widget;
}

extern "C" void strcollThunk(void);
/* Per-frame update of a dynamic text-label widget: refresh the watched fields,
 * then -- for picture kinds 3/6/8/9 only -- reload the ArtSet at +0x248 when the
 * source string at +0x258 differs from the cached copy at +0x25C. */
extern "C" void updateArtWidget(void *widget) {
    struct ArtWidget {
        u8 pad[0x244];
        s32 kind;         /* 0x244 draw kind: 3/6/8/9 show a picture */
        s32 artSet;       /* 0x248 loaded ArtSet handle, or 0 */
        u8 pad24C[12];    /* 0x24C watched value, 0x250 idle value, 0x254 style */
        char *source;     /* 0x258 resource name of the picture */
        char text[0x20];  /* 0x25C 32-byte cache of the source name */
    };
    ArtWidget *w = (ArtWidget *)widget;

    updateWidgetBindings(widget);
    switch (w->kind) {
    case 3:
    case 6:
    case 8:
    case 9:
        break;
    default:
        return;
    }

    if (((s32 (*)(char *, char *, s32))strcollThunk)(
            w->text, w->source, 0x1F) == 0)
        return;
    if (w->artSet != 0)
        releaseArtSet((void *)w->artSet);
    w->artSet = ArtSetGet((s32)w->source);
    {
        u8 c;
        char *source = w->source;
        s32 count = 0x20;
        char *destination = w->text;
        goto copy_loop;
    count_loop:
        count--;
        if (count > 0) goto copy_loop;
        destination[-1] = 0;
        return;
    copy_loop:
        c = *source++;
        *destination++ = c;
        if ((s8)c != 0) goto count_loop;
    }
}

#pragma push
#pragma optimization_level 4
/* Draw one frame of a dynamic text label (ArtWidget, built by constructTextLabel):
 * convert the widget box to overlay coordinates, then dispatch on the draw
 * kind at +0x244 -- 0/1 scroll a number overlay, 2/4/5 draw text scaled to
 * fit the box (x-wrap, clamped wrap, y-wrap), 3/6 draw a watched picture at
 * box size or its own size, 8 draw a picture that pulses in size on a 1 Hz
 * sine when the selection is even, 9 draw an ArtSet filmstrip, and 7 fill
 * the box with a solid rectangle. */
extern "C" void drawArtWidget(void *widget)
{
  /* The base widget's vtable and box plus the fields initArtWidget sets up
     below the 0x244-byte base widget; see initArtWidget's comment for their
     meaning. */
  struct ArtWidget {
      void *vtable;     /* 0x00 class vtable (TextLabelVTable) */
      s32 x;            /* 0x04 box left (screen x) */
      s32 y;            /* 0x08 box top (screen y) */
      s32 padC;         /* 0x0C unused here */
      s32 bottom;       /* 0x10 box bottom; bottom - y is the box height */
      u8 pad14[0x230];
      u32 kind;         /* 0x244 what the label draws (see the switch below) */
      s32 resource;     /* 0x248 loaded gText font (2/4/5) or ArtSet (3/6/8/9), or 0 */
      s32 *watched;     /* 0x24C the watched value (3/6/8) or the font name */
      s32 idleValue;    /* 0x250 value shown while nothing is watched */
      s32 style;        /* 0x254 text style handed to the draw calls */
      s32 source;       /* 0x258 the string as handed in */
      char text[0x20];  /* 0x25C the label's own 32-byte copy */
      f32 scale;        /* 0x27C the scale the string is drawn at */
      u8 ownSize;       /* 0x280 draw at the glyph's/picture's own size */
  } *self = (struct ArtWidget *) widget;
  f32 time = getActiveTimeSeconds();
  f32 zero = zeroScalar;
  f32 x = zero;
  f32 y = zero;
  screenToCentered(&x, &y, self->x, self->y);
  switch (self->kind)
  {
    case 0:

    case 1:
    {
      s32 flag = 2;
      if (self->kind == 0)
      {
        flag = 1;
      }
      s32 h = self->bottom - self->y;
      f32 wf = (f32) ((VfObj *) self)->vf28();
      /* Scroll the idle value across the box as a scrolling overlay quad. */
      ((void (*)(f32, f32, f32, f32, f32, f32, f32, s32, s32, f32)) drawScrollingOverlayQuad)(x, y - ((f32) h), zero, wf, (f32) h, (f32) (self->idleValue), time, self->style, flag | 8, lbl_805634C0);
      break;
    }

    case 9:
    {
      s32 obj = self->resource;
      if (obj != 0)
      {
        s32 w = ((VfObj *) self)->vf28();
        /* Filmstrip: centre the first picture, then lay the next ones out
           beside it; the row height comes from the locale record at +0x70. */
        f32 base = (*((f32 *) (((u8 *) gLocaleInfo) + 0x70))) + ((f32) w);
        x = x - (base * floatHalf);
        f32 hf = (f32) ((self->bottom) - (self->y));
        drawPictureScaled(obj, 0, -1, x, y, zero, base, hf);
        s32 n = countArtSetEntries(obj);
        if (n >= 2)
        {
          f32 g = getPictureWidth(obj, 1);
          drawPictureScaled(obj, 1, -1, x - g, y, zero, g, hf);
        }
        if (n >= 3)
        {
          f32 g2 = getPictureWidth(obj, 2);
          drawPictureScaled(obj, 2, -1, x + base, y, zero, g2, hf);
        }
      }
      break;
    }

    case 8:
    {
      s32 obj = self->resource;
      if (obj != 0)
      {
        s32 sel;
        if (self->watched != 0)
        {
          sel = *(self->watched);
        }
        else
        {
          sel = self->idleValue;
        }
        if ((sel % 2) == 0)
        {
          /* Even selection: pulse the picture's size on a 1 Hz sine
             (amplitude 0..10.0f) about the point (x, y). */
          f32 size = pulsePixels;  /* 10.0f pulse amplitude */
          f32 t = (f32) fmodThunk(getActiveTimeSeconds(), lbl_805634D0);  /* fmod(time, 1.0) */
          f32 s = (f32) sin(lbl_805634D8 * t);  /* sin(2 * pi * t) */
          f32 amp = (size * (floatHalf + (floatHalf * s))) - (size * floatHalf);
          drawPictureScaled(obj, sel, -1, x - (floatHalf * amp), y + (floatHalf * amp), zeroScalar, amp + ((f32) ((VfObj *) self)->vf28()), amp + ((f32) ((self->bottom) - (self->y))));
        }
        else
        {
          drawPictureScaled(obj, sel, -1, x, y, zeroScalar, (f32) ((VfObj *) self)->vf28(), (f32) ((self->bottom) - (self->y)));
        }
      }
      break;
    }

    case 3:

    case 6:
    {
      s32 obj = self->resource;
      if (obj != 0)
      {
        s32 sel;
        if (self->watched != 0)
        {
          sel = *(self->watched);
        }
        else
        {
          sel = self->idleValue;
        }
        if (self->ownSize != 0)
        {
          /* Draw the watched picture at its own size. */
          drawPictureScaled(obj, sel, -1, x, y, zeroScalar, getPictureWidth(obj, sel), getPictureHeight(obj, sel));
        }
        else
        {
          /* Otherwise stretch it to fill the widget's box. */
          drawPictureScaled(obj, sel, -1, x, y, zeroScalar, (f32) ((VfObj *) self)->vf28(), (f32) ((self->bottom) - (self->y)));
        }
      }
      break;
    }

    case 2:
      if (self->resource != 0)
    {
      /* Text with horizontal scroll/wrap: alignment 9, 60.0f margin. */
      ((void (*)(s32, s32, f32, f32, f32, f32, f32, f32, s32, s32, f32)) drawTextWithXWrap)(self->source, self->resource, x, y, zero, self->scale, (f32) (self->idleValue), time, self->style, 9, lbl_805634C0);
    }
      break;

    case 4:
      if (self->resource != 0)
    {
      /* Text with the clamped wrapped-range drawer: 0x41 flag, 40.0f extent. */
      ((void (*)(s32, s32, f32, f32, f32, f32, f32, f32, s32, s32, f32)) fn_80230650)(self->source, self->resource, x, y, zero, self->scale, (f32) (self->idleValue), time, self->style, 0x41, lbl_805634DC);
    }
      break;

    case 5:
      if (self->resource != 0)
    {
      /* Text with vertical wrap: alignment 9, 5.0f extent. */
      ((void (*)(s32, s32, f32, f32, f32, f32, f32, f32, s32, s32, f32)) drawTextWithYWrap)(self->source, self->resource, x, y, zero, self->scale, (f32) (self->idleValue), time, self->style, 9, lbl_805634E0);
    }
      break;

    case 7:
    {
      /* Fill the widget's box with one solid overlay rectangle. */
      ((void (*)(s32, f32, f32, f32, f32, f32)) drawSolidRect)(self->style, x, y, x + ((f32) ((VfObj *) self)->vf28()), y - ((f32) ((self->bottom) - (self->y))), zero);
      break;
    }

  }

}
extern "C" void initArtWidget(void *, s32, s32, s32, s32, s32, s32);
extern "C" u8 lbl_8033F3B0[];
extern "C" u8 TextLabelVTable[];
/* Construct the overlay-quad label widget (0x258 bytes, vtable lbl_8033F3B0, the
   handler for UI layout node type 34): build the base widget, then bind the widget's
   text/drawable key (+0x248), its height (+0x24C), the two enable bytes (+0x250/+0x251),
   the value at +0x254 and clear its cached overlay-quad handle (+0x244). */
extern "C" void *constructOverlayQuadWidget(void *object, s32 label, u8 flagA, u8 flagB, s32 value, f32 height) {
    constructUiWidgetBase(object, 0, 0, 0, 0, (s32)height);
    *(s32 *)((u8 *)object + 0x248) = label;
    *(void **)object = lbl_8033F3B0;
    *(f32 *)((u8 *)object + 0x24C) = height;
    *(u8 *)((u8 *)object + 0x250) = flagA;
    *(u8 *)((u8 *)object + 0x251) = flagB;
    *(s32 *)((u8 *)object + 0x254) = value;
    *(s32 *)((u8 *)object + 0x244) = 0;
    return object;
}

/* Destroys a nw4hbm::snd::MemorySoundArchive variant (base subobject via destroyWidgetBase)
 * and, if shouldDelete > 0, frees the storage. */
extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_8021A650(void *self, int shouldDelete) {
    if (self != 0) {
        destroyWidgetBase(self, 0);
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}

/* Advance the widget's cached overlay quad one frame (scroll/drift) and redraw it, if one exists. */ extern "C" void updateCachedOverlayQuad(void *widget) {
    /* RealName: ReleaseCachedDisplayObject (finalizes and frees the cached object at offset 0x244, if present). */
    s32 cachedObject = *(s32 *)((u8 *)widget + 0x244);
    if (cachedObject != 0) {
        updateOverlayQuadFrame(cachedObject);
        drawOverlayQuad(*(s32 *)((u8 *)widget + 0x244));
    }
}

/* Initialize this object's display/state fields and create its drawable handle. */
/* Initialize the label widget's display state (both enable bytes, 30.0 height, value 1) and create its cached overlay-quad display from the label key at +0x248. */ extern "C" void createOverlayQuadDisplay(void *widget) {
    u8 *p = (u8 *)widget;
    *(u8 *)(p + 0x250) = 1;
    *(u8 *)(p + 0x251) = 1;
    *(f32 *)(p + 0x24C) = 30.0f;
    *(s32 *)(p + 0x254) = 1;
    *(s32 *)(p + 0x244) = createOverlayQuad(*(s32 *)(p + 0x248), 1, 1, 1, 30.0f);
}

extern "C" void releaseBackgroundQuad(s32);
/* Release the widget's cached background quad handle (+0x244) and clear the slot. */ extern "C" void releaseCursorIconWidget(void *widget) {
    /* Release this cursor-bound icon widget's cached display object (the
       graphic handle at +0x244) and clear the slot. */
    releaseBackgroundQuad(*(s32 *)((u8 *)widget + 0x244));
    *(s32 *)((u8 *)widget + 0x244) = 0;
}

extern "C" int sCursorWidgetVtable[];
/* Construct a cursor-bound icon widget (vtable sCursorWidgetVtable) at (x, y), bound to *cursorPtr == cursorId. */
/* Construct a cursor-bound icon widget at (x, y) that watches *cursorPtr for cursorId: build the base widget, install sCursorWidgetVtable, store the cursor pointer/id, and register the watched cursor value. */ extern "C" void *constructCursorWidget(void *self, s32 x, s32 y, s32 cursorIndex, s32 cursorValuePtr, s32 drawerId) {
    constructWidget(self, x, y, 0, 0, 0, drawerId);
    *(s32 *)((u8 *)self + 0x254) = cursorValuePtr;
    *(void **)self = sCursorWidgetVtable;
    *(s32 *)((u8 *)self + 0x258) = cursorIndex;
    if (cursorValuePtr != 0) {
        addWidgetNotifyData(self, 0, (void *)cursorValuePtr, 4);
    }
    return self;
}

extern "C" s32 createOverlayQuad(s32, s32, s32, s32, f32);
extern "C" s32 drawOverlayQuad(s32);
extern "C" s32 updateOverlayQuadFrame(s32);
extern f32 lbl_805634E4;
#pragma dont_inline on
/* Tail-call forwarder to the base widget message handler baseWidgetOnMessage, which
 * reports every message as unhandled (returns 0). */
/* Cursor-bound widget message handler (sCursorWidgetVtable slot 0x64): passes every message to baseWidgetOnMessage, so it reports nothing as handled. */ extern "C" s32 cursorWidgetOnMessage(void *self, s32 message) {
    return baseWidgetOnMessage(self, message);
}

/* Cursor-bound icon widget (0x25C bytes), built by constructCursorIconWidget (vtable
 * lbl_8033F298, UI layout node types 16 and 27 in initUiSubsystem) and by the plain
 * constructCursorWidget (vtable sCursorWidgetVtable), which watches only the cursor.  The base
 * widget (constructWidget) keeps its box at +0x04/+0x08, the values it watches at
 * +0x30 (stride 0x10, count +0x230, added by addWidgetNotifyData), the drawer that
 * names the graphic to draw at +0x244 and where to draw it at
 * +0x248/+0x24C/+0x250.  This class adds the binding: +0x254 points at the
 * selection the menu cursor writes and +0x258 is the entry this widget stands
 * for, so drawCursorIcon draws it full size only while *cursor == cursorId, and
 * dims it while the UI mode byte behind getUiModeFlag() is clear. */
struct CursorIconWidget {
    void *vtable;        /* 0x00 */
    u8 _04[0x254 - 0x04];
    s32 *cursor;         /* 0x254: selection the menu cursor writes; NULL when unbound */
    s32 cursorId;        /* 0x258: the entry this widget stands for */
};

extern "C" int lbl_8033F298[];
/* Builds a cursor-bound icon widget at (x, y): the drawer names the graphic it
 * shows, cursor is the selection this menu entry is bound to and cursorId the
 * value that selects it.  Both the selection (tag 0, only when there is one)
 * and the UI mode byte (tag 1) are handed to addWidgetNotifyData to watch, so the
 * widget is told when either changes. */
/* Build a cursor-bound icon widget at (x, y): the drawer names the graphic, cursor is the menu selection it is bound to and cursorId the value that selects it; watch tag 0 (the selection, when there is one) and tag 1 (the UI mode byte) so the widget is told when either changes. */ extern "C" void *constructCursorIconWidget(void *widgetObject, s32 x, s32 y, s32 cursorId, s32 *cursor, s32 drawer) {
    CursorIconWidget *widget = (CursorIconWidget *)widgetObject;

    constructWidget(widgetObject, x, y, 0, 0, 0, drawer);
    widget->cursor = cursor;
    *(void **)widgetObject = lbl_8033F298;
    widget->cursorId = cursorId;
    if (cursor != 0) {
        addWidgetNotifyData(widgetObject, 0, cursor, 4);
    }
    addWidgetNotifyData(widgetObject, 1, getUiModeFlag(), 1);
    return widgetObject;
}

#pragma dont_inline reset
extern "C" void *initChoiceListWidget(void *, s32, s32, s32, const char *, s32, s32, s32, s32);
extern "C" s32 UIStyle_allocate(void *);
extern "C" void clearMenuGroupSelection(s32);
extern "C" void UiGroup_SetCurrentWidget(s32, void *);
/* Notify this widget of a state change, clear its bound value, and if its cursor still selects it, mark this widget as the current selection. */
/* Dispatch widget action 2, clear its menu group's selection key, and re-mark this widget current if the cursor still selects it. */ extern "C" void resetWidgetSelection(void *widget) {
    struct Dispatch {
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
        virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
        virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
        virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
        virtual void d24(); virtual void d25(); virtual void d26();
        virtual void call(s32, s32);
    };
    ((Dispatch *)widget)->call(2, 0);
    clearMenuGroupSelection(*(s32 *)((u8 *)widget + 0x2C));
    if (*(s32 *)*(s32 **)((u8 *)widget + 0x254) == *(s32 *)((u8 *)widget + 0x258))
        UiGroup_SetCurrentWidget(*(s32 *)((u8 *)widget + 0x2C), widget);
}

extern "C" void updateCursorIconSelection(void *widget, s32 mode) {
    /* Cursor-icon override: show the icon's UI group (fade 0.3 s) while the menu
       cursor still selects this entry, hide it otherwise; mode 2 switches
       instantly.  Then run the base-class handler at vtable slot 0x84. */
    CursorIconWidget *icon = (CursorIconWidget *)widget;
    s32 cursorId = icon->cursorId;
    if (*icon->cursor == cursorId) {
        UIWindow_ShowGroupImpl(*(s32 *)((u8 *)widget + 0x2C), cursorId,
                    mode == 2 ? zeroScalar : highlightFadeSeconds);
    } else {
        UIWindow_HideGroupImpl(*(s32 *)((u8 *)widget + 0x2C), cursorId,
                    mode == 2 ? zeroScalar : highlightFadeSeconds);
    }
    ((VfObj *)widget)->vf31();
}

#pragma scheduling invalid_target
extern "C" s32 getCursorIconState(void *widgetObject) {
    /* Menu state for this cursor-bound widget: -1 while the menu cursor selects
     * this entry, 2 when the UI mode flag byte is set, otherwise 0. */
    CursorIconWidget *widget = (CursorIconWidget *)widgetObject;
    unsigned int uiModeFlag = *(unsigned char *)getUiModeFlag();
    s32 modeState;
    s32 selected;
    s32 *cursor;
    s32 selectedMask;
    modeState = 0;
    if (uiModeFlag != 0)
        modeState = 2;
    selected = 0;
    cursor = widget->cursor;
    if (cursor != 0 && *cursor == widget->cursorId)
        selected = 1;
    selectedMask = (s32)(((unsigned int)((-selected) | selected)) >> 31);
    return selectedMask | modeState;
}
#pragma dont_inline off
/* Draw a cursor-bound icon: copy the current UI transform, damp its X translation while the entry is unselected (or the UI mode byte is clear), apply it, then pass the graphic and its box to the widget's drawer callback. */ extern "C" void drawCursorIcon(void *widget) {
    /* Draw a cursor-bound icon: copy the current transform, damp its X
     * translation when the entry is not selected, apply it, then hand the
     * graphic and its box to the drawer callback. */
    struct State { u32 a[12]; f32 x, y, z; } transform;
    u32 *src = (u32 *)getCurrentUIContext();
    s32 selected = 0;
    CopyMatrix_8021AA18(transform.a, src);
    CopyVector_8021AA18(transform.a + 9, src + 9);
    transform.x = ((f32 *)src)[12];
    transform.y = ((f32 *)src)[13];
    transform.z = ((f32 *)src)[14];
    struct Callback { virtual void first(); virtual void call(s32, s32, s32, s32, s32, s32); };
    u8 *p = (u8 *)widget;
    s32 *cursor = *(s32 **)(p + 0x254);
    if (cursor && *cursor == *(s32 *)(p + 0x258)) selected = 1;
    if (((u8 *)getUiModeFlag())[0] == 0 && selected == 0) transform.x *= highlightFadeSeconds;
    pushUIContext((s32 *)&transform);
    s32 height;
    s32 boxSpan;
    s32 width;
    boxSpan = *(s32 *)(p + 0x10) - *(s32 *)(p + 8);
    height = ((VfObj *)widget)->vf32();
    width = ((VfObj *)widget)->vf28();
    ((Callback *)*(void **)(p + 0x244))->call(
        *(s32 *)(p + 0x248), *(s32 *)(p + 0x24C), *(s32 *)(p + 0x250), width, boxSpan, height);
    popUIContext();
}
#pragma dont_inline reset
/* Reports a default value of 0 for the cursor-icon widget code: takes no
 * input and has no side effects. */
/* Zero-returning query stub in the cursor-icon widget group: always answers 0 (counterpart of defaultWidgetZeroQuery). */ extern "C" s32 cursorIconWidgetZeroQuery(void) { return 0; }

#pragma push
#pragma scheduling 603
/* Cursor-icon widget message handler: UP/DOWN move the owning menu group's selection, other keys go to the base widget handler. */ extern "C" s32 cursorIconOnMessage(void *widget, s32 message) {
    if (*(u8 *)getUiModeFlag() == 0)
        goto fallback;
    if (message == MENU_KEY_RIGHT)
        goto fallback;
    if (message >= MENU_KEY_RIGHT)
        goto checkUpper;
    if (message < MENU_KEY_UP)
        goto fallback;
    goto callLower;
checkUpper:
    if (message < MENU_KEY_DOWN + 1)
        goto callUpper;
    goto fallback;
callLower:
    UiGroup_FocusPreviousWidget(*(s32 *)((u8 *)widget + 0x2C));
    return 1;
callUpper:
    focusNextSelectableWidget(*(s32 *)((u8 *)widget + 0x2C));
    return 1;
fallback:
    return baseWidgetOnMessage(widget, message);
}
#pragma scheduling on
#pragma pop
/* Construct an animated image widget: size its rectangle from image imageId, install the widget vtable (lbl_8033F6E0), remember the image at +0x250 and reset the animation clock (+0x244 stopped, +0x248 time 0.0, +0x24C step 0.3); rangeMin is ignored here. */ extern "C" void *constructAnimatedImageWidget(void *widget, s32 x, s32 y, s32 imageId, s32 rangeMinUnused) {
    /* Construct an animated image widget: size its rectangle from the image,
     * install the widget vtable, remember the image at +0x250, and reset the
     * animation clock (+0x244 running, +0x248 time, +0x24C step). */
    u8 *widgetBase = (u8 *)widget;
    s32 height = gxGetImageHeight(imageId);
    s32 width = gxGetImageWidth(imageId);
    constructUiWidgetBase(widget, x, y, x + width, y + height, 0);
    *(void **)widgetBase = lbl_8033F6E0;
    *(s32 *)(widgetBase + 0x250) = imageId;
    *(u8 *)(widgetBase + 0x244) = 0;
    *(f32 *)(widgetBase + 0x248) = 0.0f;
    *(f32 *)(widgetBase + 0x24C) = 0.3f;
    return widget;
}

/* Animated-image widget handler: set the current canvas (text style), then re-query the image's frame count; query again only if frames exist. */ extern "C" void switchCanvasAndCheckImageFrames(void *widget, s32 canvas) {
    gxCanvasSwitch(canvas);
    gxGetImageFrameCount(*(s32 *)((u8 *)widget + 0x250));
    if (gxGetImageFrameCount(*(s32 *)((u8 *)widget + 0x250)) > 0)
        gxGetImageFrameCount(*(s32 *)((u8 *)widget + 0x250));
}

#pragma push
#pragma scheduling invalid_target
/* Draw an animated image widget: pick a frame index from its state flags, wrap
 * it to the image's frame count, then draw centred on the screen at its position. */
/* Draw an animated image widget: pick a frame index from its state flags, wrap it to the image's frame count, then draw it centred on the screen at the widget's position. */ extern "C" void drawAnimatedImageWidget(void *widget) {
    s32 frameIndex;
    s32 drawX;
    s32 drawY;

    if (*(u8 *)((u8 *)widget + 0x18) != 0) {
        frameIndex = (*(u8 *)((u8 *)widget + 0x244) != 0) + 2;
    } else {
        frameIndex = 0;
    }

    if (gxGetImageFrameCount(*(s32 *)((u8 *)widget + 0x250)) == 3 && frameIndex == 3) {
        frameIndex = 1;
    }

    if (gxGetImageFrameCount(*(s32 *)((u8 *)widget + 0x250)) > 0) {
        frameIndex %= gxGetImageFrameCount(*(s32 *)((u8 *)widget + 0x250));
    }

    drawX = *(s32 *)((u8 *)widget + 4) - screenWidthPx / 2;
    drawY = screenHeightPx / 2 - *(s32 *)((u8 *)widget + 8);

    gxDrawPictureAt(*(s32 *)((u8 *)widget + 0x250), frameIndex,
        (f32)drawX, (f32)drawY, zeroScalar);
}
#pragma scheduling on
#pragma pop
extern "C" f32 twoScalar;

// View of the animated widget class updateAnimWidgetClock belongs to: +0x248 counts down
// to the next update and +0x24C is how long one update step lasts (the
// constructor constructAnimatedImageWidget starts them at 0.0 and 0.3).
struct AnimClock_8021AE18 {
    void *vtable;                 // 0x00
    u8 pad_0x04[0x18 - 0x04];
    u8 visible;                   // 0x18 drawn this frame
    u8 pad_0x19[0x244 - 0x19];
    u8 animating;                 // 0x244 clock running
    u8 pad_0x245[0x248 - 0x245];
    f32 time;                     // 0x248 time left before the next update
    f32 step;                     // 0x24C length of one update step
};

// Advances the widget's animation clock by the frame time and calls its
// virtual Update (vtable slot 0x84) once per elapsed step, at most 11 catch-up
// steps; every step run shortens itself to 1 / (2 + 1 / step), so a widget
// that fell behind eases back onto the frame rate. A stopped or hidden clock
// just restarts at 0.0 / 0.3.
#pragma push
#pragma processor 750
extern "C" void updateAnimWidgetClock(AnimClock_8021AE18 *clock) {
    /* Advance the widget's animation clock by the frame delta and fire its
     * virtual Update once per elapsed step (at most 11 catch-up steps); each
     * step shortens itself to 1 / (2 + 1 / step), easing a widget that fell
     * behind back onto the frame rate.  A stopped or hidden widget restarts its
     * clock at 0.0 with a 0.3 s step. */
    struct WidgetVtable {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28(); virtual void v29(); virtual void v30();
        virtual void Update(f32);
    };
    register f32 two;
    register f32 one;
    register f32 zero;
    if (clock->animating != 0 && clock->visible != 0) {
        f32 frameTime = getFrameDeltaTime();
        f32 time = clock->time;
        zero = *(volatile f32 *)&zeroScalar;
        time -= frameTime;
        clock->time = time;
        if (time < zero) {
            one = oneScalar;
            two = twoScalar;
            s32 catchUps = 10;
            goto loop_test;
        loop_body:
            register f32 updateAt = clock->time;
            clock->time = updateAt + clock->step;
            ((WidgetVtable *)clock)->Update(updateAt);
            clock->step = one / (two + one / clock->step);
            catchUps--;
            if (catchUps < 0)
                goto done;
        loop_test:
            if (clock->time < zero)
                goto loop_body;
        done:
            clock->time = clock->step;
        }
    } else {
        f32 initialStep;
        f32 initialTime;
        initialTime = zeroScalar;
        initialStep = highlightFadeSeconds;
        clock->time = initialTime;
        clock->step = initialStep;
    }
}
#pragma pop
/* Construct a float range-slider widget: build the animated image base, install this class' vtable, then bind the watched value (+0x254), the range bounds (+0x258/+0x25C), the segment count (+0x260) and the step scale (+0x264). */ extern "C" void *constructFloatSliderWidget(void *widget, s32 left, s32 top, s32 valuePtr, s32 segmentCount, s32 stepScale, s32 imageId, f32 rangeMin, f32 rangeMax) {
    constructAnimatedImageWidget(widget, left, top, imageId, segmentCount);
    *(s32 *)((u8 *)widget + 0x254) = valuePtr;
    *(void **)widget = sFloatSliderWidgetVtable;
    *(f32 *)((u8 *)widget + 0x258) = rangeMin;
    *(f32 *)((u8 *)widget + 0x25C) = rangeMax;
    *(s32 *)((u8 *)widget + 0x260) = segmentCount;
    *(s32 *)((u8 *)widget + 0x264) = stepScale;
    return widget;
}
#pragma dont_inline reset
extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_8021AF9C(void *self, int shouldDelete) {
    /* Scalar deleting destructor: destroy contents, then free this object when requested. */
    if (self != 0) {
        destroyWidgetBase(self, 0);
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}

extern double lbl_805634B8;
extern float floatHalf;
/* Advance a float range-slider's watched value (+0x254) by stepScale (+0x264) value steps, round it to the nearest whole step, then clamp it into [rangeMin(+0x258), rangeMax(+0x25C)]. */ extern "C" void updateFloatValueStep(void *widget) {
    f32 valueStep = (*(f32 *)((u8 *)widget + 0x25C) - *(f32 *)((u8 *)widget + 0x258)) / (f32)(*(s32 *)((u8 *)widget + 0x260) - 1);
    *(f32 *)*(void **)((u8 *)widget + 0x254) += (f32)*(s32 *)((u8 *)widget + 0x264) * valueStep;
    *(f32 *)*(void **)((u8 *)widget + 0x254) = valueStep * (f32)(s32)(0.5f + *(f32 *)*(void **)((u8 *)widget + 0x254) / valueStep);
    if (*(f32 *)*(void **)((u8 *)widget + 0x254) < *(f32 *)((u8 *)widget + 0x258)) {
        *(f32 *)*(void **)((u8 *)widget + 0x254) = *(f32 *)((u8 *)widget + 0x258);
    }
    if (*(f32 *)*(void **)((u8 *)widget + 0x254) > *(f32 *)((u8 *)widget + 0x25C)) {
        *(f32 *)*(void **)((u8 *)widget + 0x254) = *(f32 *)((u8 *)widget + 0x25C);
    }
}
extern "C" char lbl_8033F5D0[];
#pragma dont_inline on
/* Initialize a UI object that steps/clamps an integer value: set up the base
   widget state, install this type's vtable, and store the value pointer, range
   bounds, and step amount. */
/* Construct an animated-image widget that steps a value (at valuePtr) within [rangeMin, rangeMax] by step; returns the object. */ extern "C" void *constructValueStepperWidget(void *obj, s32 x, s32 y, s32 valuePtr, s32 rangeMin, s32 rangeMax, s32 step, s32 resourceId, s32 unused) {
    constructAnimatedImageWidget(obj, x, y, resourceId, rangeMin);
    *(void **)obj = lbl_8033F5D0;
    *(s32 *)((u8 *)obj + 0x254) = valuePtr;
    *(s32 *)((u8 *)obj + 0x258) = rangeMin;
    *(s32 *)((u8 *)obj + 0x25C) = rangeMax;
    *(s32 *)((u8 *)obj + 0x260) = step;
    return obj;
}
#pragma push
#pragma scheduling invalid_target
/* Advance the integer bound through +0x254 by the step at +0x260, then keep it inside
   the range [+0x258, +0x25C): wrap around when the range spans exactly two values,
   otherwise clamp to the range limits. */
extern "C" void updateIntValueStep(void *arg0) {
    register s32 *valuePtr = *(s32 **)((u8 *)arg0 + 0x254);
    s32 stepAmount = *(s32 *)((u8 *)arg0 + 0x260);
    s32 currentValue = *valuePtr;
    s32 rangeMax;
    s32 rangeMin;
    rangeMin = *(s32 *)((u8 *)arg0 + 0x258);
    rangeMax = *(s32 *)((u8 *)arg0 + 0x25C);
    *valuePtr = currentValue + stepAmount;
    u32 wrapTest = __cntlzw(rangeMax - rangeMin - 2);
    s32 *valuePtr2 = *(s32 **)((u8 *)arg0 + 0x254);
    s32 upperBound = *(s32 *)((u8 *)arg0 + 0x25C);
    int wrapMode = wrapTest >> 5;
    if (*valuePtr2 >= upperBound) {
        if (wrapMode)
            *valuePtr2 = *(s32 *)((u8 *)arg0 + 0x258);
        else
            *valuePtr2 = upperBound - 1;
    }
    {
        s32 *valuePtr3 = *(s32 **)((u8 *)arg0 + 0x254);
        s32 lowerBound = *(s32 *)((u8 *)arg0 + 0x258);
        if (*valuePtr3 < lowerBound) {
            if (wrapMode)
                *valuePtr3 = *(s32 *)((u8 *)arg0 + 0x25C) - 1;
            else
                *valuePtr3 = lowerBound;
        }
    }
}
#pragma scheduling on
#pragma pop
/* Constructs a small arrow button beside a panel's label: builds the animated arrow
   image at (x, y) from imageId, installs the arrow-button vtable, and remembers the
   direction the arrow steps in (+0x254: -1 back, +1 forward) and the panel's label
   text (+0x258). */
extern "C" void *constructArrowButtonWidget(void *widget, s32 x, s32 y, s32 label, s32 step, s32 imageId) {
    void *vtable;

    constructAnimatedImageWidget(widget, x, y, imageId, step);
    vtable = lbl_8033F548;
    *(s32 *)((u8 *)widget + 0x254) = step;
    *(void **)widget = vtable;
    *(s32 *)((u8 *)widget + 0x258) = label;
    return widget;
}
#pragma dont_inline reset

extern "C" char dynamicLabelVtable[];
/* Steps the state object's clamped index (+8) up or down by 1 based on the direction flag at +0x254. */
/* Scrolls the bound scroll state (total at +0, visible at +4, offset at +8) one line forward when the direction flag at +0x254 is 1, backward otherwise, clamping the offset to [0, total-visible]. */ extern "C" void stepScrollOffset(void *obj) {
    s32 maxScroll;
    s32 offsetStep;
    s32 maxScrollNeg;
    s32 offsetStepNeg;
    void *scrollState;
    void *scrollStateNeg;
    if (*(s32 *)((u8 *)obj + 0x254) == 1) {
        scrollState = *(void **)((u8 *)obj + 0x258);
        offsetStep = *(s32 *)((u8 *)scrollState + 8) + 1;
        *(s32 *)((u8 *)scrollState + 8) = offsetStep;
        maxScroll = *(s32 *)scrollState - *(s32 *)((u8 *)scrollState + 4);
        if (offsetStep > maxScroll)
            *(s32 *)((u8 *)scrollState + 8) = maxScroll;
        if (*(s32 *)((u8 *)scrollState + 8) < 0)
            *(s32 *)((u8 *)scrollState + 8) = 0;
    } else {
        scrollStateNeg = *(void **)((u8 *)obj + 0x258);
        offsetStepNeg = *(s32 *)((u8 *)scrollStateNeg + 8) - 1;
        *(s32 *)((u8 *)scrollStateNeg + 8) = offsetStepNeg;
        maxScrollNeg = *(s32 *)scrollStateNeg - *(s32 *)((u8 *)scrollStateNeg + 4);
        if (offsetStepNeg > maxScrollNeg)
            *(s32 *)((u8 *)scrollStateNeg + 8) = maxScrollNeg;
        if (*(s32 *)((u8 *)scrollStateNeg + 8) < 0)
            *(s32 *)((u8 *)scrollStateNeg + 8) = 0;
    }
}

#pragma dont_inline constructMenuTextWidget
/* Constructs a dynamic text label widget: initializes the base label at (x, y), binds the watched string pointer (+0x254) and caches its initial text (+0x268), stores the state pointer (+0x264), and computes the text bounds. */
extern "C" void *constructDynamicTextWidget(void *widget, s32 x, s32 y, const char *textPtr, s32 fontId, s32 statePtr, s32 align) {
    ((void *(*)(void *, s32, s32, s32, s32, s32, s32))constructMenuTextWidget)(widget, x, y, align, fontId, 0, 0);
    *(s32 *)((u8 *)widget + 0x254) = (s32)textPtr;
    *(void **)widget = dynamicLabelVtable;
    strcpy((char *)widget + 0x268, textPtr);
    *(s32 *)((u8 *)widget + 0x264) = statePtr;
    updateWidgetBounds(widget);
    return widget;
}
extern "C" int strcmp(const char *, const char *);
/* Refresh a dynamic text label: if the watched string changed, copy it into the cache, recompute bounds, and mark dirty when active. */ extern "C" void refreshWatchedTextWidget(void *widget) {
    /* Refresh a dynamic text label: if the watched string changed, copy it into the cache, recompute bounds, and mark dirty when active. */
    s32 textPtr;
    updateWidgetBindings(widget);
    textPtr = *(s32 *)((u8 *)widget + 0x254);
    if (strcmp((char *)textPtr, (char *)widget + 0x268) != 0) {
        strcpy((char *)widget + 0x268, (char *)textPtr);
        updateWidgetBounds(widget);
        if (*(u8 *)((u8 *)widget + 0x1A) != 0) {
            *(u8 *)((u8 *)widget + 0x234) = 1;
        }
    }
}

#pragma dont_inline reset

/* Return the int at the state pointer bound at +0x264 (see constructDynamicTextWidget), or 0 when none is bound. */
extern "C" s32 getBoundStateValue(void *widget) {
    s32 *statePtr = *(s32 **)((u8 *)widget + 0x264);
    if (statePtr != 0) return *statePtr;
    return 0;
}

extern "C" s32 gxCanvasFillRect(s32, s32, s32, s32, s32);
/* Switch to a canvas, then fill the widget's stored rectangle (x, y, w, h, color) on it. */
extern "C" void fillStoredRectOnCanvas(void *widget, s32 canvasState) {
    s32 *rect = (s32 *)((u8 *)widget + 0x244);
    gxCanvasSwitch(canvasState);
    gxCanvasFillRect(rect[0], rect[1], rect[2], rect[3], rect[4]);
}

extern "C" s32 fn_80128668(void*);
/* DisposeCallbackManager destructor helper: if object is non-null, run base
 * destructor logic via destroyWidgetBase(object, 0), and if shouldDelete > 0, free it. */
extern "C" void* __dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_8021B404(
    void* object, s32 shouldDelete) {
    if (object) {
        if (object != NULL) {
            destroyWidgetBase(object, 0);
        }

        if (shouldDelete > 0) {
            fn_80128668(object);
        }
    }
    return object;
}

#pragma always_inline on
static inline void Rot3Vec_8021B460(f32 *m, f32 *src, f32 *dst) {
    if (dst == src) {
        f32 x = src[0] * m[0] + src[1] * m[3] + src[2] * m[6];
        f32 y = src[0] * m[1] + src[1] * m[4] + src[2] * m[7];
        f32 z = src[0] * m[2] + src[1] * m[5] + src[2] * m[8];
        dst[0] = x;
        dst[1] = y;
        dst[2] = z;
    } else {
        dst[0] = src[0] * m[0] + src[1] * m[3] + src[2] * m[6];
        dst[1] = src[0] * m[1] + src[1] * m[4] + src[2] * m[7];
        dst[2] = src[0] * m[2] + src[1] * m[5] + src[2] * m[8];
    }
}
#pragma always_inline reset

#pragma dont_inline on
/* Styled dynamic text widget constructor (layout node factory case): base-construct the
 * label, install gStyledTextWidgetVtable, allocate a UI style from the layout descriptor,
 * then build the widget's local transform from the descriptor's position/rotation fields. */
extern "C" void *fn_8021B460(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    f32 matrix[12];
    f32 matrix2[9];
    s32 made;
    f32 zero;
    f32 one;

    constructDynamicTextWidget(arg0, *(s32 *)((u8 *)arg1 + 8), *(s32 *)((u8 *)arg1 + 0xC),
        (const char *)arg2, 8, arg3, *(s32 *)((u8 *)arg1 + 0x10));
    *(void **)arg0 = (void *)&gStyledTextWidgetVtable;

    *(u8 *)((u8 *)arg0 + 0x36C) = (u8)(*(u32 *)((u8 *)arg1 + 4) >> 31);
    s32 parms[22] = {0};
    parms[0] = (s32)((u8 *)arg1 + 0x20);
    *(f32 *)&parms[1] = *(f32 *)((u8 *)arg1 + 0x1C);
    parms[2] = *(s32 *)((u8 *)arg1 + 4);
    parms[3] = *(s32 *)((u8 *)arg1 + 0x90);
    parms[4] = *(s32 *)((u8 *)arg1 + 0x90);
    parms[7] = *(s32 *)((u8 *)arg1 + 0x84);
    parms[10] = *(s32 *)((u8 *)arg1 + 0x94);
    parms[11] = *(s32 *)((u8 *)arg1 + 0x94);
    parms[14] = *(s32 *)((u8 *)arg1 + 0x84);
    made = UIStyle_allocate(parms);
    *(s32 *)((u8 *)arg0 + 0x368) = made;
    *(s32 *)((u8 *)arg0 + 0x250) = made;
    updateWidgetBounds(arg0);

    zero = zeroScalar;
    one = oneScalar;
    matrix[0] = one;
    matrix[1] = zero;
    matrix[2] = zero;
    matrix[3] = zero;
    matrix[4] = one;
    matrix[5] = zero;
    matrix[6] = zero;
    matrix[7] = zero;
    matrix[8] = one;
    matrix[9] = zero;
    matrix[10] = zero;
    matrix[11] = zero;

    f32 vec[3] = {0};
    f32 rot[3];
    f32 transformed[3];
    f32 transformed2[3];
    f32 vector2[3];
    vec[0] = (f32)*(s32 *)((u8 *)arg1 + 8) - lbl_805634F0;
    vec[1] = lbl_805634F4 - (f32)*(s32 *)((u8 *)arg1 + 0xC);
    {
        f32 *src = vec;
        f32 *dst = transformed;
        if (src == dst) {
            f32 y = src[1], x = src[0];
            f32 m10 = matrix[3], m00 = matrix[0];
            f32 m11 = matrix[4], m01 = matrix[1];
            f32 m02 = matrix[2], m12 = matrix[5];
            f32 m20 = matrix[6], m21 = matrix[7], m22 = matrix[8];
            f32 z = src[2];
            f32 rx = z * m20 + (x * m00 + y * m10);
            f32 ry = z * m21 + (x * m01 + y * m11);
            f32 rz = z * m22 + (x * m02 + y * m12);
            dst[0] = rx;
            dst[1] = ry;
            dst[2] = rz;
        } else {
            f32 y = src[1], x = src[0];
            f32 m10 = matrix[3], m00 = matrix[0];
            f32 m11 = matrix[4], m01 = matrix[1];
            f32 m02 = matrix[2], m12 = matrix[5];
            f32 m20 = matrix[6], m21 = matrix[7], m22 = matrix[8];
            f32 z = src[2];
            f32 rx = z * m20 + (x * m00 + y * m10);
            f32 ry = z * m21 + (x * m01 + y * m11);
            f32 rz = z * m22 + (x * m02 + y * m12);
            dst[0] = rx;
            dst[1] = ry;
            dst[2] = rz;
        }
    }
    matrix[9] += transformed[0];
    matrix[10] += transformed[1];
    matrix[11] += transformed[2];

    memcpy(&vector2[2], (u8 *)arg1 + 0xA4, 4);
    memcpy(&vector2[1], (u8 *)arg1 + 0xA8, 4);
    memcpy(&vector2[0], (u8 *)arg1 + 0xAC, 4);
    if (zeroScalar == vector2[2] && zeroScalar == vector2[1] && zeroScalar == vector2[0]) {
        *(s32 *)((u8 *)arg0 + 0x370) = 0;
    } else {
        rot[0] = lbl_805634F8 * vector2[2];
        rot[1] = lbl_805634F8 * vector2[1];
        rot[2] = lbl_805634F8 * vector2[0];
        ((void (*)(void *, f32 *))buildEulerRotationMatrix)(matrix2, rot);
        mat33Mul(matrix, matrix2, matrix);
        vec[0] = -vec[0];
        vec[1] = -vec[1];
        {
            f32 *dst = transformed2;
            f32 *src = vec;
            if (src == dst) {
                f32 y = src[1], x = src[0];
                f32 m10 = matrix[3], m00 = matrix[0];
                f32 m11 = matrix[4], m01 = matrix[1];
                f32 m02 = matrix[2], m12 = matrix[5];
                f32 m20 = matrix[6], m21 = matrix[7], m22 = matrix[8];
                f32 z = src[2];
                f32 rx = z * m20 + (x * m00 + y * m10);
                f32 ry = z * m21 + (x * m01 + y * m11);
                f32 rz = z * m22 + (x * m02 + y * m12);
                dst[0] = rx;
                dst[1] = ry;
                dst[2] = rz;
            } else {
                f32 y = src[1], x = src[0];
                f32 m10 = matrix[3], m00 = matrix[0];
                f32 m11 = matrix[4], m01 = matrix[1];
                f32 m02 = matrix[2], m12 = matrix[5];
                f32 m20 = matrix[6], m21 = matrix[7], m22 = matrix[8];
                f32 z = src[2];
                f32 rx = z * m20 + (x * m00 + y * m10);
                f32 ry = z * m21 + (x * m01 + y * m11);
                f32 rz = z * m22 + (x * m02 + y * m12);
                dst[0] = rx;
                dst[1] = ry;
                dst[2] = rz;
            }
        }
        matrix[9] += transformed2[0];
        matrix[10] += transformed2[1];
        matrix[11] += transformed2[2];
        *(s32 *)((u8 *)arg0 + 0x370) = ((s32 (*)(f32 *, f32))uiContextNewFromTransform)(matrix, oneScalar);
    }
    return arg0;
}

/* UIStyle_release releases one UI style record (counterpart of UIStyle_allocate); its
 * rename to uiStyleRelease is blocked by the unconfigured leftover
 * src/game/iy_nw4r_snd.cpp (ninja: unknown target), so alias it locally. */
#define uiStyleRelease UIStyle_release
/* Deleting destructor of the styled text widget: reset the vtable, release the owned
 * UI context (+0x370), free the UI style record (+0x368), run the base widget
 * cleanup, and free the widget itself when shouldDelete > 0. Returns the widget. */
extern "C" void *destroyStyledTextWidget(void *widget, s32 shouldDelete) {
    if (widget != 0) {
        void *ownedPtr = *(void **)((u8 *)widget + 0x370);
        *(void **)widget = gStyledTextWidgetVtable;
        if (ownedPtr != 0) {
            uiContextRelease(ownedPtr);
            *(void **)((u8 *)widget + 0x370) = 0;
        }
        uiStyleRelease(*(s32 *)((u8 *)widget + 0x368));
        if (widget != 0) {
            if (widget != 0) {
                destroyWidgetBase(widget, 0);
            }
        }
        if (shouldDelete > 0) {
            fn_80128668(widget);
        }
    }
    return widget;
}
#undef uiStyleRelease

#pragma dont_inline reset
/* If the widget has a local UI transform (+0x370), push the combined context, draw the text, then pop. */ extern "C" void drawWidgetTextInLocalContext(void *arg0) {
    /* If this object has a local UI transform, push it onto the draw-context stack, draw, then restore. */
    u8 localContext[0x40];
    if (*(void **)((u8 *)arg0 + 0x370) != 0) {
        UIContext_combine(localContext, (s32)*(void **)((u8 *)arg0 + 0x370), getCurrentUIContext());
        pushUIContext(localContext);
    }
    drawWidgetText(arg0);
    if (*(void **)((u8 *)arg0 + 0x370) != 0) {
        popUIContext();
    }
}
extern "C" void initColumnWidget(void *, s32, s32, s32, s32, void *, s32, s32, s32, s32, s32, s32, s32);

#pragma push
#pragma small_data off
/* Column widget constructor (layout node factory case 31): base-construct the widget via
 * constructUiWidgetFromLayout, install columnWidgetVTable, then initialize it through initColumnWidget from
 * the layout descriptor (format +0x4, box +0x14/+0x18/+0x1C, style data +0x20, style words
 * +0x84/+0x90/+0x94/+0x98/+0xA4) and the caller's table/field25C pair. */
extern "C" void *constructColumnWidget(void *widget, void *desc, s32 table, s32 field25C) {
    constructUiWidgetFromLayout(); /* base ctor; widget and descriptor are still in r3/r4 */
    *(u32 *)widget = (u32)(void *)&columnWidgetVTable;
    initColumnWidget(
        widget,
        *(s32 *)((u8 *)desc + 0x14),
        *(s32 *)((u8 *)desc + 0x18),
        table,
        field25C,
        (u8 *)desc + 0x20,
        *(s32 *)((u8 *)desc + 4),
        *(s32 *)((u8 *)desc + 0x90),
        *(s32 *)((u8 *)desc + 0xA4),
        *(s32 *)((u8 *)desc + 0x94),
        *(s32 *)((u8 *)desc + 0x98),
        (s32)*(f32 *)((u8 *)desc + 0x1C),
        *(s32 *)((u8 *)desc + 0x84));
    return widget;
}

extern "C" char SAMPLE_TEXT_FOO;
extern "C" void fn_8022D924(void *, s32);
/* Initialize a column widget: keep its table and line height/placement, build the
 * text style from the layout descriptor's style fields (UIStyle_allocate hands back a
 * free slot of the 0x100 UI text styles), and re-lay the table out for
 * areaHeight / lineHeight rows.  The format bits pick the text's alignment
 * offsets: half the box width when centered, the full width when right aligned;
 * likewise the line height for the vertical ones. */
extern "C" void initColumnWidget(void *column, s32 width, s32 areaHeight, s32 table, s32 field25C, void *styleData,
                                 s32 format, s32 field90, s32 unused, s32 field94, s32 field98, s32 lineHeight, s32 field84) {
    s32 offsetX = 0;
    s32 offsetY = 0;
    s32 style;

    *(s32 *)((u8 *)column + 0x25C) = field25C;
    *(s32 *)((u8 *)column + 0x254) = table;
    *(s32 *)((u8 *)column + 0x250) = lineHeight;
    *(s32 *)((u8 *)column + 0x258) = 0;

    if (format & 4)
        offsetX = width / 2;
    else if (format & 2)
        offsetX = width;

    if (format & 0x60)
        offsetY = lineHeight;
    else if (format & 0x10)
        offsetY = lineHeight / 2;

    s32 styleDesc[22] = {0};
    styleDesc[0] = (s32)styleData;
    styleDesc[2] = format;
    styleDesc[3] = field90;
    styleDesc[4] = field98;
    styleDesc[5] = field84;
    styleDesc[6] = offsetX;
    styleDesc[7] = offsetY;
    styleDesc[10] = field94;
    styleDesc[11] = field98;
    styleDesc[12] = field84;
    styleDesc[13] = offsetX;
    styleDesc[14] = offsetY;

    style = UIStyle_allocate(styleDesc);
    *(s32 *)((u8 *)column + 0x244) = style;
    style = UIStyle_getTextHeight(style, &SAMPLE_TEXT_FOO) - 0x17;
    *(s32 *)((u8 *)column + 0x260) = style / 2;
    addWidgetNotifyData(column, 0, (u8 *)table + 0x24, 4);
    fn_8022D924((void *)table, areaHeight / lineHeight);
}

#pragma pop
extern "C" void UIStyle_release(s32);
extern "C" void initColumnWidget(void *, s32, s32, s32, s32, void *, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 getCurrentUIContext(void);
extern "C" void UIContext_combine(void *, s32, s32);
extern "C" void pushUIContext(void *);
extern "C" void popUIContext(void);
#pragma push
#pragma small_data off
/* Column widget destructor (the layout factory's destroy case): reinstall columnWidgetVTable,
 * release the widget's UI style (+0x244) and its owned ImageArt (+0x258), run the base
 * widget destructor without a delete flag, then free the object when shouldDelete is set. */
extern "C" void *destroyColumnWidget(void *column, s32 shouldDelete) {
    if (column != 0) {
        *(void **)column = columnWidgetVTable;
        UIStyle_release(*(s32 *)((u8 *)column + 0x244)); /* uiStyleRelease: release the UI style record */
        {
            void *imageArt = *(void **)((u8 *)column + 0x258);
            if (imageArt != 0) {
                releaseImageArt(imageArt);
            }
        }
        destroyWidgetBase(column, 0); /* base widget destructor, no delete flag */
        if (shouldDelete > 0) {
            fn_80128668(column); /* Mem_freeObject: free through the ring heap */
        }
    }
    return column;
}
#pragma pop
extern "C" s32 UITable_ReadCellText(void *, s32, s32, s32 *); /* read a grid cell and its tag */
extern f32 lbl_805634FC; /* 25.0f, icon width/height */
  #pragma push
 #pragma scheduling invalid_target
/* Draw one row of a character grid: for each cell read its glyph and tag, draw
 * an icon for tags above 2, then draw the glyph at the running x position. */
/* Draw one row of a character grid widget: per cell, read glyph+tag, draw an icon for tags above 2, then the glyph at the running x position. */ extern "C" void drawGridRow(void *widget, void *unused) {
    s32 tag;
    f32 iconX;
    f32 iconY;
    s32 flags;
    s32 lastCell;
    s32 boxWidth;
    s32 cellX;
    s32 cellIndex;
    s32 columns;
    void *grid = *(void **)((u8 *)widget + 0x254);
    boxWidth = *(s32 *)((u8 *)widget + 4);
    columns = *(s32 *)((u8 *)grid + 0x10);
    cellIndex = *(s32 *)((u8 *)grid + 0x20) * columns;
    cellX = *(s32 *)((u8 *)widget + 8);
    lastCell = cellIndex + columns;
    if (*(s32 *)((u8 *)grid + 8) < lastCell) {
        lastCell = *(s32 *)((u8 *)grid + 8);
    }
    s32 zero = 0;

    for (; cellIndex < lastCell; cellIndex++, cellX += *(s32 *)((u8 *)widget + 0x250)) {
        tag = zero;
        s32 glyph = UITable_ReadCellText(*(void **)((u8 *)widget + 0x254),
            cellIndex, *(s32 *)((u8 *)widget + 0x25C), &tag);
        if (tag > 2) {
            tag -= 3;
            screenToCentered(&iconX, &iconY, boxWidth - 0x1C,
                cellX + *(s32 *)((u8 *)widget + 0x260));
            if (*(s32 *)((u8 *)widget + 0x258) != 0) {
                gxDrawPicture(*(s32 *)((u8 *)widget + 0x258),
                    tag % gxGetImageFrameCount(*(s32 *)((u8 *)widget + 0x258)),
                    iconX, iconY, zeroScalar, lbl_805634FC, lbl_805634FC);
            }
        }
        flags = zero;
        ((void (*)(s32, s32, s32, s32, s32, s32, s32, s32, s32, f32))drawTextIntArgs)(
            *(s32 *)((u8 *)widget + 0x244), boxWidth, cellX,
            0, 0, 0, glyph, tag, flags, 1.0f);
    }
}
#pragma scheduling on
#pragma pop
/* Draws this widget's label using gxCanvasSwitch style and drawFormattedText. */ extern "C" void drawWidgetLabel(void *widget, s32 textStyle) {
    gxCanvasSwitch(textStyle);
    ((void (*)(s32, ...))drawFormattedText)(
        *(s32 *)((u8 *)widget + 0x348),
        0,
        9,
        *(s32 *)((u8 *)widget + 4),
        *(s32 *)((u8 *)widget + 8),
        *(s32 *)((u8 *)widget + 0x244)
    );
}

/* Text readout widget (0x2B4 bytes), built by constructIntTextReadout (vtable lbl_8033ECB8,
 * UI layout node type 7, alloc tag kNoLastLayoutSentinel + 0x44C) and by constructFloatTextReadout
 * (vtable lbl_8033EF68).  The base widget (constructUiWidgetBase / constructMenuTextWidget) keeps its box
 * at +0x04/+0x08 (left/top) and +0x10, the values it watches at +0x30 (stride 0x10,
 * count +0x230, added by addWidgetNotifyData), a text scroll offset at +0x244/+0x248, a draw
 * style at +0x250 and a redraw request at +0x234.  This class adds the readout
 * itself: the value to show, the sprintf format to print it with, the scale/offset
 * that turn the value into the shown number, and the text.  constructIntTextReadout's class
 * reads the watched value as an s32 and prints it rounded to the nearest whole,
 * constructFloatTextReadout's reads it as an f32 and prints the raw value beside it. */
struct TextReadoutWidget {
    void *vtable;        /* 0x00 */
    u8 _04[0x1A - 0x04];
    u8 live;             /* 0x1A: bound to a live value, so ask for a redraw */
    u8 _1B[0x234 - 0x1B];
    u8 redraw;           /* 0x234: set to ask the screen to redraw this widget */
    u8 _235[0x244 - 0x235];
    s32 scrollX;         /* 0x244: how far the text is scrolled out to the left */
    s32 scrollY;         /* 0x248: ... and out to the top */
    s32 _24C;            /* 0x24C: base widget field (constructMenuTextWidget sets it) */
    s32 style;           /* 0x250: text style/handle screenToViewportRect draws with */
    f32 scale;           /* 0x254: multiplies the watched value */
    f32 offset;          /* 0x258: added to the scaled value */
    void *value;         /* 0x25C: the watched value this readout shows */
    const char *format;  /* 0x260: sprintf format, from the layout node */
    char text[4];        /* 0x264: the printed text (sprintf destination) */
};

#pragma push
#pragma small_data off
extern "C" __declspec(align(32)) char lbl_8033EF68[];
#pragma scheduling invalid_target
/* Builds a floating-point text readout: after the base widget's box it installs this
   class' vtable and the readout itself - the f32 to watch, the sprintf format to
   print it with and the scale/offset that turn it into the shown number - starts
   watching the value through addWidgetNotifyData and prints it once. */
extern "C" void *constructFloatTextReadout(void *widgetObj, s32 x, s32 y, void *value, const char *format,
                             s32 style, f32 scale, f32 offset) {
    TextReadoutWidget *widget = (TextReadoutWidget *)widgetObj;

    ((void *(*)(void *, s32, s32, s32, s32, s32, s32))constructMenuTextWidget)(widgetObj, x, y, 0, style, 0, 0);
    widget->value = value;
    *(void **)widgetObj = lbl_8033EF68;
    widget->scale = scale;
    widget->offset = offset;
    widget->format = format;
    widget->text[0] = 0;
    addWidgetNotifyData(widgetObj, 0, value, 4);
    refreshTextReadout(widgetObj);
    return widgetObj;
}

#pragma dont_inline on
/* Reformat this readout's text from the value it watches: print
 * offset + value * scale with the widget's sprintf format into its text buffer,
 * localize the decimal separator, refresh the widget bounds, and ask for a redraw
 * when the widget is live. */
extern "C" void refreshTextReadout(void *widgetObj) {
    TextReadoutWidget *widget = (TextReadoutWidget *)widgetObj;
    f32 value = *(f32 *)widget->value;
    volatile char *buf = widget->text;
    sprintf((char *)buf, widget->format, widget->offset + value * widget->scale, value);
    localizeDecimalSeparator(widget->text);
    updateWidgetBounds(widgetObj);
    if (widget->live != 0)
        widget->redraw = 1;
}
#pragma dont_inline reset

#pragma scheduling on
/* Widget virtual: refresh this numeric text label by delegating to the
 * formatter refreshTextReadout (recompute the displayed value and mark it dirty). */
/* Text-readout widget virtual: refresh this numeric label by delegating to refreshTextReadout. */ extern "C" void textReadoutRefreshVirtual(void *readout) {
    refreshTextReadout(readout);
}

extern "C" char lbl_8033EEDC[];
extern "C" void *initSelectorWidget(void *widget, s32 x, s32 y, void *selector, s32 style,
                                    s32 bound0, s32 bound1, s32 boundY) {
    /* Constructor of the two-mark selector widget (drawn by updateSelectorWidget,
       keys handled by SelectorWidget_handleKey): build the base menu-text widget,
       install the selector object (+0x2A4) and this class' vtable, cache the two
       mark positions (+0x2B0/+0x2B4) and their shared vertical (+0x2B8), pull the
       selector's initial text through GetData and register it for watching, refresh
       the layout, and cache the widget's grid cell (packCellId(x, y)) at +0x2AC. */
    struct SelectorData {
        virtual void v0();
        virtual void GetData(s32 *outData, s32 *outSize);
    };
    s32 data;
    s32 size;

    constructMenuTextWidget(widget, x, y, 0, style, 0, 0, boundY);
    *(void **)((u8 *)widget + 0x2A4) = selector;
    *(void **)widget = lbl_8033EEDC;
    *(s32 *)((u8 *)widget + 0x2B0) = bound0;
    *(s32 *)((u8 *)widget + 0x2B4) = bound1;
    *(s32 *)((u8 *)widget + 0x2B8) = boundY;
    ((SelectorData *)selector)->GetData(&data, &size);
    if (size > 0)
        addWidgetNotifyData(widget, 0, (void *)data, size);
    refreshSelectorWidget(widget);
    *(s32 *)((u8 *)widget + 0x2A8) = 0;
    *(s32 *)((u8 *)widget + 0x2AC) = packCellId(x, y);
    return widget;
}

extern "C" s32 isWidgetTrackingEnabled(void);
extern "C" void *insertSortedPair(s32, s32, void *);
extern "C" void refreshTextReadout(void *);
extern "C" void refreshSelectorWidget(void *);
extern "C" int sprintf(char *, const char *, ...);
extern "C" void localizeDecimalSeparator(char *);
/* When active, registers this widget's key/value pair and caches the resulting handle. */
/* Register this selector widget in its parent's sorted widget table under its grid cell id, then cache and watch the returned entry (twin of registerWidgetCellEntry). */ extern "C" void registerSelectorWidgetEntry(void *widget) {
    void *entry;
    if (isWidgetTrackingEnabled() != 0) {
        entry = insertSortedPair(*(s32 *)((u8 *)widget + 0x2C),
                             *(s32 *)((u8 *)widget + 0x2AC), widget);
        *(void **)((u8 *)widget + 0x2A8) = entry;
        ((void (*)(void *, s32, void *, s32))addWidgetNotifyData)(widget, 1, entry, 4);
    }
}

extern "C" s32 getWidgetControlValueThunk(s32, s32);
extern "C" s32 gxDrawPictureAt(s32, s32, f32, f32, f32);
#pragma push
#pragma processor 750
/* Widget update for a two-mark selector: refresh the base widget's text, and when the
 * selector's two bounds (+0x2B0 and +0x2B4) differ, draw each value mark as a picture at
 * that bound's screen-centred position (+0x2B8 is the shared vertical), dimmed unless the
 * cached selection (+0x2A8, whose id must still match +0x2AC) is current, and only when
 * the selector object (+0x2A4) reports that mark visible. */
extern "C" void updateSelectorWidget(void *widget) {
    struct Selector {
        virtual void slot08();
        virtual void slot0C();
        virtual void slot10();
        virtual void slot14();
        virtual void slot18();
        virtual s32 showMark1(); /* vtable +0x1C */
        virtual s32 showMark0(); /* vtable +0x20 */
    };
    f32 markX;
    f32 markY;
    s32 isSelected;
    s32 *selection;
    s32 picture0;
    s32 picture1;
    f32 scale;

    drawWidgetText(widget);
    if (*(s32 *)((u8 *)widget + 0x2B0) != *(s32 *)((u8 *)widget + 0x2B4)) {
        selection = *(s32 **)((u8 *)widget + 0x2A8);
        isSelected = 0;
        if ((selection != 0) && (*(s32 *)((u8 *)widget + 0x2AC) == *selection)) {
            isSelected = 1;
        }
        picture0 = getWidgetControlValueThunk(0, 2);
        picture1 = getWidgetControlValueThunk(1, 2);
        scale = zeroScalar;
        markX = scale;
        markY = scale;
        screenToCentered(&markX, &markY, *(s32 *)((u8 *)widget + 0x2B0), *(s32 *)((u8 *)widget + 0x2B8));
        if (((Selector *)*(void **)((u8 *)widget + 0x2A4))->showMark0() != 0) {
            gxDrawPictureAt(picture0, isSelected, markX, markY, scale);
        }
        screenToCentered(&markX, &markY, *(s32 *)((u8 *)widget + 0x2B4), *(s32 *)((u8 *)widget + 0x2B8));
        if (((Selector *)*(void **)((u8 *)widget + 0x2A4))->showMark1() != 0) {
            gxDrawPictureAt(picture1, isSelected, markX, markY, scale);
        }
    }
}
#pragma pop
/* Tail-call thunk to refreshSelectorWidget, which refreshes the selector widget left in r3 by the caller. */ extern "C" void refreshSelectorWidgetThunk(void) {
    /* Tail-call thunk: jump to refreshSelectorWidget without supplying its widget
       pointer, so that routine applies/refresh-layouts the selector object
       left in r3 by the caller and flags it active when appropriate. */
    ((void (*)())refreshSelectorWidget)();
}

/* Refresh a selector widget's label: have the selector object (+0x2A4) write its
   current value text into the widget's 0x50-byte text buffer (+0x254), then recompute
   the layout and mark the widget dirty when it is showing. */
extern "C" void refreshSelectorWidget(void *widget) {
    class SelectorValue {
    public:
        virtual void v0();
        virtual void v1();
        virtual void FormatText(char *, s32); /* vtable 0x10: writes the value text */
    };
    SelectorValue *selector = (SelectorValue *)*(void **)((u8 *)widget + 0x2A4);
    selector->FormatText((char *)widget + 0x254, 0x50);
    updateWidgetBounds(widget);
    if (*(u8 *)((u8 *)widget + 0x1A) != 0)
        *(u8 *)((u8 *)widget + 0x234) = 1;
}

extern "C" char s_floatEpsilon[];
#pragma push
#pragma processor 750
/* Key handler of a widget that steps through a selector: the widget's cached
 * selection state (+0x2A8, whose value must still match the id at +0x2AC) is
 * still current, so step the selector object (+0x2A4) forward on 0x127 and back
 * on 0x125 -- when its position does not change the ends were reached and the UI
 * key sound is suppressed -- or, on 0x126/0x128, ask the screen (+0x2C) for the
 * previous/next page of its list when it holds more than one.  Returns 1 when
 * the message was handled. */
/* Handle navigation keys for a selector widget: step the selector on up/down (muting the key sound at the ends) or page the parent menu group on left/right; returns 1 when the key was handled. */ extern "C" s32 SelectorWidget_handleKey(void *widget, s32 msg) {
    /* the selector at widget+0x2A4: value() is where it stands now, moveNext()
       and movePrev() step it; two destructor slots lead its vtable, so the
       methods below sit at the offsets in the comments */
    struct Selector {
        virtual void slot08();
        virtual void slot0C();
        virtual void slot10();
        virtual f32 moveNext(); /* +0x14 */
        virtual f32 movePrev(); /* +0x18 */
        virtual void slot1C();
        virtual void slot20();
        virtual f32 value();    /* +0x24 */
    };
    f32 before;
    s32 *selection = *(s32 **)((u8 *)widget + 0x2A8);
    if (selection == 0)
        return 0;
    if (*(s32 *)((u8 *)widget + 0x2AC) != *selection)
        return 0;
    before = ((Selector *)*(void **)((u8 *)widget + 0x2A4))->value();
    switch (msg) {
    case 0x127:
        ((Selector *)*(void **)((u8 *)widget + 0x2A4))->moveNext();
        /* s_floatEpsilon is an epsilon (0x34 read as a float, about 7e-43), so this
           is "the position did not change": suppressUiKeySound mutes the UI key sound */
        if ((f32)FN8021C18C_ABS((double)(before - ((Selector *)*(void **)((u8 *)widget + 0x2A4))->value())) <= *(f32 *)&s_floatEpsilon)
            suppressUiKeySound();
        return 1;
    case 0x125:
        ((Selector *)*(void **)((u8 *)widget + 0x2A4))->movePrev();
        if ((f32)FN8021C18C_ABS((double)(before - ((Selector *)*(void **)((u8 *)widget + 0x2A4))->value())) <= *(f32 *)&s_floatEpsilon)
            suppressUiKeySound();
        return 1;
    case 0x126:
        if (*(s32 *)((u8 *)*(void **)((u8 *)widget + 0x2C) + 0x494) > 1) {
            selectPreviousMenuEntry(*(s32 *)((u8 *)widget + 0x2C)); /* the list's previous page */
            return 1;
        }
        goto done;
    case 0x128:
        if (*(s32 *)((u8 *)*(void **)((u8 *)widget + 0x2C) + 0x494) > 1) {
            selectNextMenuEntry(*(s32 *)((u8 *)widget + 0x2C)); /* and its next page */
            return 1;
        }
    }
done:
    return 0;
}
#pragma pop
/* Status query: 0 if no status pointer is set, otherwise 1 when the pointed-to status equals the +0x2AC expected value. */
/* Returns 1 when the selector's current selection equals the widget's cached cell id (+0x2AC); 0 if no selection pointer is set. */ extern "C" s32 isSelectorOnWidgetCell(void *widget) {
    s32 *selectionPtr = *(s32 **)((u8 *)widget + 0x2A8);
    if (selectionPtr == 0) return 0;
    return *selectionPtr == *(s32 *)((u8 *)widget + 0x2AC);
}

extern "C" void *initScrollListWidget(void *self, s32 x, s32 y, void *selectorObj, s32 param4, s32 lineHeight, s32 textY, s32 flags, s32 textId, s32 mode) {
    struct SelectorCallback {
        virtual void v0();
        virtual void Call(s32 *, s32 *);
    };
    s32 textPtr;
    s32 textLen;
    s32 lineBottom;

    /* Constructor of a scrollable list/selector widget: builds the base menu-text
     * widget, installs the selector callback and vtable, caches the layout fields
     * (line height, text Y, flags, text id, mode) and the text column offset,
     * pulls the initial text through the callback, refreshes the bounds and
     * caches the widget's grid cell (x + y*1000) at +0x2AC. */
    constructMenuTextWidget(self, x, y, 0, param4, 0, 0, flags);
    *(void **)((u8 *)self + 0x2A4) = selectorObj;
    *(void **)self = lbl_8033EE50;
    *(s32 *)((u8 *)self + 0x2B0) = lineHeight;
    *(s32 *)((u8 *)self + 0x2B4) = textY;
    *(s32 *)((u8 *)self + 0x2B8) = flags;
    *(s32 *)((u8 *)self + 0x2C8) = textId;
    if (mode == 1) {
        *(s32 *)((u8 *)self + 0x2CC) = 0;
    } else {
        *(s32 *)((u8 *)self + 0x2CC) = 1;
    }
    *(s32 *)((u8 *)self + 0x2BC) = lineHeight;
    *(s32 *)((u8 *)self + 0x2C4) = 8;
    lineBottom = textY + gxGetImageWidth(getWidgetControlValueThunk(1, 2));
    *(s32 *)((u8 *)self + 0x2C0) =
        lineBottom - UIStyle_getTextOffsetX(*(s32 *)((u8 *)self + 0x2C4), textId);
    *(u8 *)((u8 *)self + 0x2D0) = 0;
    ((SelectorCallback *)selectorObj)->Call(&textPtr, &textLen);
    if (textLen > 0) {
        addWidgetNotifyData(self, 0, (void *)textPtr, textLen);
    }
    refreshScrollListWidget(self);
    *(s32 *)((u8 *)self + 0x2A8) = 0;
    *(s32 *)((u8 *)self + 0x2AC) = packCellId(x, y);
    return self;
}

/* If active (isWidgetTrackingEnabled), inserts the pair (field +0x2C, field +0x2AC) for self
 * into the table via insertSortedPair, stores the result at +0x2A8, and notifies via
 * addWidgetNotifyData with tag 1 and size 4. */
/* Registers the widget in its parent's sorted widget table under its grid cell id, then caches and watches the returned table entry. */ extern "C" void registerWidgetCellEntry(void *widget) {
    void *entry;
    if (isWidgetTrackingEnabled() != 0) {
        entry = insertSortedPair(*(s32 *)((u8 *)widget + 0x2C),
                            *(s32 *)((u8 *)widget + 0x2AC), widget);
        *(void **)((u8 *)widget + 0x2A8) = entry;
        ((void (*)(void *, s32, void *, s32))addWidgetNotifyData)(widget, 1, entry, 4);
    }
}

/* Update a scrollable text/list widget: notify the base, register a selection
 * rectangle for the current line based on its mode, then draw start/end
 * markers through the callback when the two line positions differ. */
/* Update a scrollable list widget: draw the base text, highlight the selected line for its mode, and draw start/end markers when the two line positions differ. */ extern "C" void updateScrollListWidget(void *widget) {
    register u8 *self = (u8 *)widget;
    s32 *statusPtr;
    s32 mode;
    s32 isActive;
    s32 markerActive;
    s32 handleA;
    s32 handleB;
    f32 posX;
    f32 posY;
    drawWidgetText((void *)self);
    statusPtr = *(s32 **)(self + 0x2A8);
    isActive = 0;
    if (statusPtr != 0) {
        if (*statusPtr == *(s32 *)(self + 0x2AC))
            isActive = 1;
    }
    mode = *(s32 *)(self + 0x2CC);
    isActive = (s32)(((u32)((-isActive) | isActive)) >> 31);
    if (mode == 0 && *(s32 *)(self + 0x2C8) != 0) {
        ((void (*)(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32))drawTextIntArgs)(
            *(s32 *)(self + 0x2C4), *(s32 *)(self + 0x2BC),
            *(s32 *)(self + 0x2B8) - 3, 0, 0, 0,
            *(s32 *)(self + 0x2C8), isActive, 0.0f, 1);
    } else if (mode == 1 && *(s32 *)(self + 0x2C8) != 0) {
        ((void (*)(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32))drawTextIntArgs)(
            *(s32 *)(self + 0x2C4), *(s32 *)(self + 0x2C0),
            *(s32 *)(self + 0x2B8) - 3, 0, 0, 0,
            *(s32 *)(self + 0x2C8), isActive, 0.0f, 1);
    }
    if (*(s32 *)(self + 0x2B0) != *(s32 *)(self + 0x2B4) &&
        *(u8 *)(self + 0x2D0) != 0) {
        markerActive = 0;
        statusPtr = *(s32 **)(self + 0x2A8);
        if (statusPtr != 0 &&
            *(s32 *)(self + 0x2AC) == *statusPtr)
            markerActive = 1;
        handleA = getWidgetControlValueThunk(0, 2);
        handleB = getWidgetControlValueThunk(1, 2);
        posX = zeroScalar;
        posY = zeroScalar;
        screenToCentered(&posX, &posY, *(s32 *)(self + 0x2B0), *(s32 *)(self + 0x2B8));
        if (((Fn8021C4D4VTable *)*(void **)(self + 0x2A4))->At20() != 0)
            gxDrawPictureAt(handleA, markerActive, posX, posY, zeroScalar);
        screenToCentered(&posX, &posY, *(s32 *)(self + 0x2B4), *(s32 *)(self + 0x2B8));
        if (((Fn8021C4D4VTable *)*(void **)(self + 0x2A4))->At1C() != 0)
            gxDrawPictureAt(handleB, markerActive, posX, posY, zeroScalar);
    }
}

extern "C" void refreshScrollListWidget(void *);
extern "C" void uiContextRelease(void *);
extern "C" void *gIntensityFadeVtable[];
extern "C" u8 rotImageVtable[];
/* Tail-call thunk into refreshScrollListWidget, passing the caller's r3 object pointer through unchanged. */ extern "C" void refreshScrollListWidgetThunk(void) {
    /* Argument-forwarding thunk: tail-branch to refreshScrollListWidget. The no-argument call
       keeps the incoming r3 (the object pointer) intact as the callee's `this`. */
    ((void (*)())refreshScrollListWidget)();
}

/* Refresh a scrollable list/selector widget's label: have the selector callback
   (+0x2A4) format its current value into the widget's 0x50-byte text buffer (+0x254),
   then recompute the layout and mark the widget dirty when it is showing. */
extern "C" void refreshScrollListWidget(void *widget) {
    class SelectorCallback {
    public:
        virtual void v0();
        virtual void v1();
        virtual void FormatText(char *, s32); /* vtable 0x10: writes the value text */
    };
    SelectorCallback *selector = (SelectorCallback *)*(void **)((u8 *)widget + 0x2A4);
    selector->FormatText((char *)widget + 0x254, 0x50);
    updateWidgetBounds(widget);
    if (*(u8 *)((u8 *)widget + 0x1A) != 0)
        *(u8 *)((u8 *)widget + 0x234) = 1;
}

/* The screen a menu item belongs to.  Its items are kept in a sorted list of
   {key, item} pairs -- the count at 0x494, the keys at 0x4A0 and the items at
   0x4A4, eight bytes per entry -- and 0x498 holds the key of the selected one. */
typedef struct MenuScreen {
    char pad000[0x494];
    s32 entryCount; /* 0x494 number of items in the list */
} MenuScreen;

/* The value a menu item shows and steps.  Two leading destructor slots, so the
   first declared method sits at 0x8. */
struct ValueWidget {
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void increment(); /* 0x14 the right arrow raises the value */
    virtual void decrement(); /* 0x18 the left arrow lowers it */
    virtual void f1C();
    virtual void f20();
    virtual f32 get(); /* 0x24 the value as it now stands */
};

/* A menu item that shows a value; while it is being edited the left/right
   arrows step that value instead of moving the selection. */
typedef struct MenuValueItem {
    char pad000[0x2C];
    MenuScreen *screen;  /* 0x2C the screen holding this item */
    char pad030[0x2A4 - 0x30];
    ValueWidget *value;  /* 0x2A4 the value the arrows step */
    s32 *selectedKey;    /* 0x2A8 -> the key the screen has selected */
    s32 key;             /* 0x2AC this item's key in the screen's list */
    char pad2B0[0x2D0 - 0x2B0];
    u8 editing;          /* 0x2D0 the arrows step the value, not the selection */
} MenuValueItem;

/* Keys a menu item's handler sees.  The arrows are the Windows virtual-key
   codes with a 0x100 base (see the TEXT_KEY_* enum further down this file);
   Return and Escape keep their plain codes. */
/* The screen's "move the selection to the neighbouring item" helpers:
   moveMenuSelection(screen, axis, direction) for each of the four arrows. */
#define MoveSelectionLeft moveMenuSelectionLeft
#define MoveSelectionRight moveMenuSelectionRight
#define MoveSelectionUp moveSelectionUp
#define MoveSelectionDown moveMenuSelectionUp

extern "C" void moveMenuSelectionLeft();
extern "C" void moveMenuSelectionRight();
extern "C" void moveSelectionUp();
extern "C" void moveMenuSelectionUp();
extern "C" f32 fabsf(f32);
#pragma push
#pragma processor 750
/* Key handler of a menu item that shows a steppable value.  It only reacts
   while the screen's selection is on this item: Return starts editing and
   Escape leaves it; while editing the left/right arrows step the value and
   up/down do nothing, otherwise all four arrows move the selection to the
   neighbouring item.  A step that leaves the value where it was (it is already
   at its limit) asks for the screen's key sound to be skipped.  Returns
   whether the key was used. */
/* Handles keys for a steppable-value menu item: Return/Escape toggle editing, arrows step the value while editing or move the screen selection otherwise. */ extern "C" s32 handleMenuValueKey(MenuValueItem *item, s32 keyCode) {
    s32 *selectedKey = item->selectedKey;
    if (!selectedKey) return 0;
    if (item->key != *selectedKey) return 0;
    f32 valueBefore = item->value->get();
    switch (keyCode) {
    case MENU_KEY_RIGHT:
        if (item->editing) {
            item->value->increment();
            if ((f32)__fabs((double)(valueBefore - item->value->get())) <= *(f32 *)&s_floatEpsilon) suppressUiKeySound();
            return 1;
        }
        if (item->screen->entryCount > 1) { ((void (*)(MenuScreen *))MoveSelectionRight)(item->screen); return 1; }
        break;
    case MENU_KEY_LEFT:
        if (item->editing) {
            item->value->decrement();
            if ((f32)__fabs((double)(valueBefore - item->value->get())) <= *(f32 *)&s_floatEpsilon) suppressUiKeySound();
            return 1;
        }
        if (item->screen->entryCount > 1) { ((void (*)(MenuScreen *))MoveSelectionLeft)(item->screen); return 1; }
        break;
    case MENU_KEY_UP:
        if (!item->editing && item->screen->entryCount > 1) { ((void (*)(MenuScreen *))MoveSelectionUp)(item->screen); return 1; }
        break;
    case MENU_KEY_DOWN:
        if (!item->editing && item->screen->entryCount > 1) { ((void (*)(MenuScreen *))MoveSelectionDown)(item->screen); return 1; }
        break;
    case MENU_KEY_RETURN:
        *(s8 *)&item->editing = !item->editing;
        return 1;
    case MENU_KEY_ESCAPE:
        if (item->editing) { item->editing = 0; return 1; }
        return 0;
    }
    return 0;
}
#pragma pop
/* Default no-op handler for this menu object: returns 0 (nothing handled /
   no value).  Neighbouring menu-item handlers return 1 when they consume a
   key; this stub is the zero-returning default. */
/* Default no-op menu handler: returns 0 (nothing handled); neighbouring handlers return 1 when they consume a key. */ extern "C" s32 menuHandlerDefaultReturnsZero(void) { return 0; }

extern "C" void *constructSliderTabArrowWidget(void *widget, s32 x, s32 y, s32 imageId, s32 direction, s32 tabImage)
{
    /* Construct a slider tab arrow widget: initialize the animated-image widget base,
     * store the arrow direction at +0x258, install the derived vtable, and store the
     * tab image at +0x254. */
    constructAnimatedImageWidget(widget, x, y, imageId, direction);
    *(s32 *)((u8 *)widget + 0x258) = direction;
    *(void **)widget = lbl_8033EDC8;
    *(s32 *)((u8 *)widget + 0x254) = tabImage;
    return (void *)((char *)widget + 0);
}

/* Slider-tab arrow widget: call First() on the tab image (+0x254) when the arrow direction (+0x258) is positive, otherwise Second(). */ extern "C" void updateSliderTabArrowImage(void *item) {
    /* Call First() on the +0x254 helper when the +0x258 count is positive, otherwise Second(). */
    if (*(s32 *)((u8 *)item + 0x258) > 0) {
        (*(Fn8021C9D8Object **)((u8 *)item + 0x254))->First();
    } else {
        (*(Fn8021C9D8Object **)((u8 *)item + 0x254))->Second();
    }
}

extern "C" int lbl_8033D924[];
extern "C" int lbl_8033D934[];
/* Initialize a slider/tab UI object with bounds, resource, images, and default state. */
/* Construct the slider/tab UI widget: build the widget base with bounds, store the image resource, size from the resource's dims, load the slider/tab images and default scale, and return the object. */ extern "C" void *constructSliderTabWidget(void *obj, s32 x, s32 y, s32 w, s32 h, void *resource) {
    s32 width;
    s32 height;
    struct Arg5Type {
        virtual void v0();
        virtual void get_dims(s32 *, s32 *);
    };

    constructUiWidgetBase(obj, x, y, x + w, y + h, 0);
    *(void **)((u8 *)obj + 0x248) = resource;
    *(void **)obj = lbl_8033ED44;
    *(u8 *)((u8 *)obj + 0x244) = 0;
    ((Arg5Type *)resource)->get_dims(&width, &height);
    if (height > 0)
        addWidgetNotifyData(obj, 0, (void *)width, height);
    *(s32 *)((u8 *)obj + 0x24C) = ((s32 (*)(void *))gxGetImageArt)(lbl_8033D924);
    *(s32 *)((u8 *)obj + 0x250) = ((s32 (*)(void *))gxGetImageArt)(lbl_8033D934);
    s32 imageWidth = ((s32 (*)(void))gxGetImageWidth)();
    f32 defaultScale = minusOneScalar;
    *(s32 *)((u8 *)obj + 0x254) = imageWidth;
    *(f32 *)((u8 *)obj + 0x258) = defaultScale;
    return obj;
}

extern "C" void releaseImageArt(void *);
extern "C" s32 fn_80128668(void *);
/* Deleting destructor of the slider/tab widget constructSliderTabWidget builds: restore its vtable,
 * release the two images it loaded, run the base Widget destructor and, when the deleting
 * flag is set (scalar deleting destructor), free the object itself. */
/* Deleting destructor of the slider/tab widget: restore its vtable, release the slider and tab images, run the base Widget destructor, and free the object when deletingFlag is set. */ extern "C" void *destroySliderTabWidget(void *self, s32 deletingFlag) {
    /* The slider/tab widget constructSliderTabWidget builds into a 0x25C-byte UI node. */
    struct SliderWidget {
        void *vtable;      /* +0x000 */
        u8 widget[0x240];  /* +0x004 base Widget state */
        u8 flag;           /* +0x244 cleared by constructSliderTabWidget */
        u8 pad_0x245[3];   /* +0x245 */
        void *resource;    /* +0x248 image resource the widget size comes from */
        void *sliderImage; /* +0x24C HGSlider.img */
        void *tabImage;    /* +0x250 HGTab.img */
    };
    #define Slider_vtable lbl_8033ED44
    #define Image_release releaseImageArt

    if (self != NULL) {
        ((SliderWidget *)self)->vtable = Slider_vtable;
        Image_release(((SliderWidget *)self)->sliderImage);
        Image_release(((SliderWidget *)self)->tabImage);
        Widget_dtor(self, 0);
        if (deletingFlag > 0) {
            Mem_freeObject(self);
        }
    }

    #undef Slider_vtable
    #undef Image_release
    return self;
}

#pragma scheduling invalid_target
/* Slider widget draw virtual (vtable slot 0x24): switch to the given canvas, draw the
   widget's resource image, then form its own virtual value minus the tab image width
   at +0x254 as a double (the shipped build discards the result). */
extern "C" void drawSliderOnCanvas(void *widget, s32 canvas) {
    struct ResourceImage {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void call();
    };
    struct WidgetQuery {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual void v21();
        virtual void v22();
        virtual void v23();
        virtual void v24();
        virtual void v25();
        virtual void v26();
        virtual void v27();
        virtual s32 get();
    };

    gxCanvasSwitch(canvas);
    (*(ResourceImage **)((u8 *)widget + 0x248))->call();
    (f64)(((WidgetQuery *)widget)->get() - *(s32 *)((u8 *)widget + 0x254));
}
/* Draw a slider/tab widget: draw its track at the widget's screen-centred
 * position, then offset the tab by scrollRate * (current value - base value)
 * and draw it there.  The integer scratch registers hold the centred screen
 * position first, then the tab's screen position. */
extern "C" void drawSlider(void *widget) {
    /* Draw a slider: its track picture centred at the widget's box (raised by the
     * track art's 8-pixel offset), then its tab picture moved along the track by
     * value * (track width - tab width).  The integer scratch registers hold the
     * centred screen position first, then the tab's screen position. */
    register s32 centeredX;
    register s32 centeredY;
    f32 drawX;
    f32 drawY;
    register f32 value;
    centeredX = *(s32 *)((u8 *)widget + 4) - screenWidthPx / 2;
    drawX = (f32)centeredX;
    centeredY = screenHeightPx / 2 - *(s32 *)((u8 *)widget + 8);
    drawY = (f32)centeredY;
    gxDrawPictureAt(*(s32 *)((u8 *)widget + 0x24C), 0,
                drawX, drawY - 8.0f, 0.0f);
    value = (*(V24x **)((u8 *)widget + 0x248))->get();
    centeredX = ((VfObj *)widget)->vf28();
    centeredY = *(s32 *)((u8 *)widget + 0x254);
    centeredX = (s32)(value * (f32)(centeredX - centeredY));
    screenToCentered(&drawX, &drawY,
                centeredX + *(s32 *)((u8 *)widget + 4),
                3 + *(s32 *)((u8 *)widget + 8));
    gxDrawPictureAt(*(s32 *)((u8 *)widget + 0x250), 0, drawX, drawY, 0.0f);
}

#pragma push
#pragma scheduling invalid_target
/* Set a slider's value from a screen point: cache the original value on the first call, restore it outside the widget's padded box, and scrub to the point's position along the tab's travel when inside. */
extern "C" void updateSliderFromPoint(void *widget, s32 x, s32 y) {
    #define FLOAT_ONE  oneScalar /* 1.0f: the slider's far end */
    #define FLOAT_ZERO zeroScalar /* 0.0f: its near end */
    /* The value this slider drives (+0x248): get() at vtable +0x24, set() at
     * +0x28.  V24x is the project's name for the class up to get(). */
    class SliderValue : public V24x {
    public:
        virtual void set(f32);
    };
    u8 *self = (u8 *)widget;
    if (self[0x244] == 0) {
        /* First pass: keep hold of the value the slider had before it was moved. */
        self[0x244] = 1;
        SliderValue *value = *(SliderValue **)(self + 0x248);
        *(f32 *)(self + 0x258) = value->get();
    }
    s32 left = *(s32 *)(self + 4);
    if (x < left - 0x20 ||
        y < *(s32 *)(self + 8) - 0x20 ||
        x > left + ((VfObj *)widget)->vf28() + 0x20 ||
        y > *(s32 *)(self + 0x10) + 0x20) {
        /* The point is off the slider (its box grown by 32 pixels): put the
         * value back the way it was. */
        SliderValue *value = *(SliderValue **)(self + 0x248);
        value->set(*(f32 *)(self + 0x258));
        return;
    }
    /* On the slider: where the point sits along the track the tab can travel,
     * measured from the tab's centre, becomes the new value in [0,1]. */
    left = *(s32 *)(self + 4);
    s32 tabSize = *(s32 *)(self + 0x254);
    s32 trackWidth = ((VfObj *)widget)->vf28();
    f32 clamped = FLOAT_ONE;
    s32 travel = trackWidth - tabSize;
    s32 offset = x - left - tabSize / 2;
    f32 fTravel = (f32)travel;
    f32 fOffset = (f32)offset;
    f32 fraction = fOffset / fTravel;
    clamped = (clamped < fraction) ? clamped : fraction;    /* MIN(1.0f, fraction) */
    clamped = (clamped > FLOAT_ZERO) ? clamped : FLOAT_ZERO; /* MAX(fraction, 0.0f) */
    SliderValue *value = *(SliderValue **)(self + 0x248);
    value->set(clamped);
    #undef FLOAT_ONE
    #undef FLOAT_ZERO
}
#pragma pop
extern "C" void VfWidget_runPendingUpdate(void *widget) {
    // If this widget has a pending update (+0x244), run its vf13() handler.
    if (*(u8 *)((u8 *)widget + 0x244) != 0)
        ((VfObj *)widget)->vf13();
}

/* Slider pointer-release handler: runs the slider's update virtual (vtable slot 0x4C) and clears its pending flag (+0x244). */ extern "C" void handleSliderRelease(void *slider) {
    /* Runs this widget's vf17() update, then clears its pending flag (+0x244). */
    struct PendingWidget {
        VfObj obj;          /* 0x00: vtable */
        u8 pad_0x4[0x240];
        u8 pending;         /* 0x244: set while an update is pending */
    };
    PendingWidget *widget = (PendingWidget *)slider;

    widget->obj.vf17();
    widget->pending = 0;
}

extern char lbl_8033ECB8[];
extern "C" void refreshIntTextReadout(void *);
/* Builds the integer text-readout widget (vtable lbl_8033ECB8): after the base menu
   text widget's box it installs this class' vtable and the readout itself - the s32 to
   watch, the sprintf format and the scale/offset that turn the watched value into the
   shown whole number - starts watching the value through addWidgetNotifyData and
   prints it once through refreshIntTextReadout. */
extern "C" void *constructIntTextReadout(void *object, s32 x, s32 y, s32 value, s32 format,
                                         s32 style, f32 scale, f32 offset) {
    TextReadoutWidget *widget = (TextReadoutWidget *)object;

    ((void *(*)(void *, s32, s32, s32, s32, s32, s32))constructMenuTextWidget)(object, x, y, 0, style, 0, 0);
    widget->value = (void *)value;
    *(void **)object = lbl_8033ECB8;
    widget->scale = scale;
    widget->offset = offset;
    widget->format = (const char *)format;
    widget->text[0] = 0;
    addWidgetNotifyData(object, 0, (void *)value, 4);
    refreshIntTextReadout(object);
    return object;
}

/* floatHalf is the 0.5f that rounds the scaled value to the nearest whole. */
#define WIDGET_ROUND_HALF floatHalf

#pragma push
#pragma scheduling invalid_target
/* Refreshes this numeric readout: prints the watched integer as
 * offset + value * scale rounded to the nearest whole number, swaps the '.' of
 * the result for the current locale's decimal separator, re-fits the text to
 * the widget's box and asks for a redraw when the widget is live. */
extern "C" void refreshIntTextReadout(void *widgetPtr) {
    TextReadoutWidget *widget = (TextReadoutWidget *)widgetPtr;
    f32 value = (f32)*(s32 *)widget->value;
    volatile char *buf = widget->text;
    sprintf((char *)buf, widget->format, (s32)(widget->offset + value * widget->scale + WIDGET_ROUND_HALF));
    localizeDecimalSeparator(widget->text);
    updateWidgetBounds(widgetPtr);
    if (widget->live != 0)
        widget->redraw = 1;
}
#pragma scheduling on
#pragma pop
void refreshIntTextReadout(void);
void constructAnimatedImageWidget(void *, int, int, int);
extern "C" void refreshIntTextReadout(void);
/* Tail-call alias for refreshIntTextReadout (numeric text-readout widget update); callers pass the widget pointer through. */
/* Tail-call alias for refreshIntTextReadout (numeric text-readout widget update); callers pass the widget pointer through. */ extern "C" void refreshIntTextReadoutAlias(void) { refreshIntTextReadout(); }

/* Initializes a multi-choice list UI object: sets base fields/vtable, copies the packed
 * string options into an allocated table, selects the initial string, and computes an id. */
extern "C" void *initChoiceListWidget(void *obj, s32 left, s32 top, s32 selectedIndexPtr, const char *stringList,
                             s32 width, s32 height, s32 param7, s32 param8) {
    constructMenuTextWidget(obj, left, top, 0, width, 0, 0, param7);
    *(s32 *)((u8 *)obj + 0x25C) = height;
    *(void **)obj = lbl_8033EBA0;
    *(s32 *)((u8 *)obj + 0x260) = param7;
    *(s32 *)((u8 *)obj + 0x264) = param8;
    *(s32 *)((u8 *)obj + 0x254) = selectedIndexPtr;
    *(s32 *)((u8 *)obj + 0x258) = 0;
    *(s32 *)((u8 *)obj + 0x2B8) =
        operatorNewArray((void *)(countStringListEntries(stringList) * 4), lbl_8033D940);

    char *option;
    for (option = (char *)stringList; *option != 0; option += strlen(option) + 1) {
        void **optionTable = *(void ***)((u8 *)obj + 0x2B8);
        optionTable[(*(u32 *)((u8 *)obj + 0x258))++] = option;
    }

    addWidgetNotifyData(obj, 0, (void *)selectedIndexPtr, 4);
    refreshChoiceListWidget(obj);
    *(s32 *)((u8 *)obj + 0x2BC) = 0;
    *(s32 *)((u8 *)obj + 0x2C0) = packCellId(left, top);
    return obj;
}

/* Registers the option-list widget in its parent's sorted widget table under its grid cell id, then caches and watches the returned table entry. */ extern "C" void registerChoiceListEntry(void *widget) {
    void *entry;

    /* If enabled, register (+0x2C0, +0x2C) and cache the returned entry at +0x2BC, then notify (tag 1, size 4). */
    if (isWidgetTrackingEnabled() != 0) {
        entry = insertSortedPair(*(s32 *)((u8 *)widget + 0x2C),
                            *(s32 *)((u8 *)widget + 0x2C0), widget);
        *(void **)((u8 *)widget + 0x2BC) = entry;
        ((void (*)(void *, s32, void *, s32))addWidgetNotifyData)(widget, 1, entry, 4);
    }
}

/* Choice-list display-state query: 0 when the tracked entry (+0x2BC) is unset, 4 when the active flag (+0x1B) is clear, else 1 when the tracked selection id equals the widget's cell id (+0x2C0). */ extern "C" s32 getChoiceListDisplayState(void *listWidget) {
    /* Status query: 0 if no status pointer is set, 4 if the +0x1B flag is clear,
     * otherwise 1 when the pointed-to status equals the +0x2C0 expected value. */
    s32 *trackedIdPtr = *(s32 **)((u8 *)listWidget + 0x2BC);
    if (trackedIdPtr == 0)
        return 0;
    if (*(u8 *)((u8 *)listWidget + 0x1B) != 0)
        return *trackedIdPtr == *(s32 *)((u8 *)listWidget + 0x2C0);
    return 4;
}

/* Key handler of the option widget initChoiceListWidget builds: only the widget
 * the screen currently selects reacts (its linked selection id at +0x2BC is set
 * and equals its own id at +0x2C0).  RIGHT/LEFT then step the index of the
 * option in use (+0x254) through the option count (+0x258), wrapping at both
 * ends; UP/DOWN page the parent menu group (+0x2C) while it holds more than one
 * page.  Returns 1 when the key was handled. */
extern "C" s32 OptionWidget_handleKey(void *widget, s32 key) {
    s32 *selectedId = *(s32 **)((u8 *)widget + 0x2BC);
    if (selectedId == 0)
        return 0;
    if (*(s32 *)((u8 *)widget + 0x2C0) != *selectedId)
        return 0;
    switch (key) {
    case MENU_KEY_RIGHT:
        if (*(*(s32 **)((u8 *)widget + 0x254)) < *(s32 *)((u8 *)widget + 0x258) - 1)
            ++*(*(s32 **)((u8 *)widget + 0x254));
        else
            *(*(s32 **)((u8 *)widget + 0x254)) = 0;
        return 1;
    case MENU_KEY_LEFT:
        if (*(*(s32 **)((u8 *)widget + 0x254)) > 0)
            --*(*(s32 **)((u8 *)widget + 0x254));
        else
            *(*(s32 **)((u8 *)widget + 0x254)) = *(s32 *)((u8 *)widget + 0x258) - 1;
        return 1;
    case MENU_KEY_UP:
        if (*(s32 *)((u8 *)*(void **)((u8 *)widget + 0x2C) + 0x494) > 1) {
            selectPreviousMenuEntry(*(s32 *)((u8 *)widget + 0x2C));
            return 1;
        }
        goto done;
    case MENU_KEY_DOWN:
        if (*(s32 *)((u8 *)*(void **)((u8 *)widget + 0x2C) + 0x494) > 1) {
            selectNextMenuEntry(*(s32 *)((u8 *)widget + 0x2C));
            return 1;
        }
    done:
    default:
        return 0;
    }
}

/* Destructor of the option widget initChoiceListWidget builds (its vtable lbl_8033EBA0):
 * hand the object back its base-widget vtable, free the table of option strings
 * it was given at +0x2B8, run the base Widget destructor and then free the
 * object itself when shouldDelete > 0.  The derived-class part is already gone
 * by here, which is why the base destructor is called with 0 and the freeing is
 * done by hand. */
/* Destructor of the choice-list option widget: restores the base-widget vtable, frees the option-string table at +0x2B8, runs the base Widget destructor and frees the object when shouldDelete > 0. */ extern "C" void *destroyChoiceListWidget(void *self, s32 shouldDelete) {
    if (self != 0) {
        *(void **)self = lbl_8033EBA0; /* back to the base widget's vtable */
        freeNewArrayBlock(*(s32 *)((u8 *)self + 0x2B8)); /* the option strings */
        if (self != 0)
            Widget_dtor(self, 0);
        if (shouldDelete > 0)
            Mem_freeObject(self);
    }
    return self;
}

/* The option widget built by initChoiceListWidget (vtable lbl_8033EBA0): a base widget
 * (its box at +0x04/+0x08) holding the option strings and the index of the one
 * in use, plus the screen positions of the two "blinker" arrows that flank it.
 * registerChoiceListEntry links the widget to the screen with insertSortedPair, which returns
 * the slot holding the id the screen currently selects; the widget's own id is
 * packCellId(x, y), so the two are equal while this is the widget being
 * changed. */
struct OptionWidget {
    void *vtable;    /* 0x00 */
    u8 _04[0x254 - 0x04];
    s32 *index;      /* 0x254: index of the option in use */
    s32 count;       /* 0x258: how many options there are */
    s32 leftX;       /* 0x25C: screen x of the left arrow */
    s32 rightX;      /* 0x260: screen x of the right arrow */
    s32 arrowY;      /* 0x264: their screen y */
    u8 _268[0x2B8 - 0x268];
    char **options;  /* 0x2B8: the option strings (refreshChoiceListWidget copies the current one) */
    s32 *selectedId; /* 0x2BC: id the screen selects now; 0 while unlinked */
    s32 id;          /* 0x2C0: this widget's own id */
};

/* The screen's indicator graphics (lbl_80490528), four sides to a set, picked
 * with getWidgetControlValueThunk(side, set): set 0 is the slider art (a_lslide, a_rslide,
 * a_uscroll, ...), set 2 the blinker arrows flanking a changeable option
 * (blinkerlt, blinkerrt, blinkerup, blinkerdn). */
enum IndicatorSide { INDICATOR_LEFT = 0, INDICATOR_RIGHT = 1, INDICATOR_UP = 2, INDICATOR_DOWN = 3 };
#define INDICATOR_SET_BLINKER 2

#pragma push
#pragma processor 750
/* Draws the option widget's two blinker arrows after the widget's own frame:
 * the left one at leftX and the right one at rightX, both at arrowY, and
 * nothing at all while the widget has no room for them (both x equal).  Each
 * arrow is the blinker art (getWidgetControlValueThunk) drawn at its natural width and
 * stretched to the current UI scale (the +0x34 of getCurrentUIContext()'s screen) from
 * its bottom edge, and is taken from the art's second frame - the lit one -
 * while this widget is the option the screen currently selects.
 *
 * screenToCentered turns a screen position into the screen-centred one the art is
 * drawn in, gxDrawPicture(art, frame, x, y, z, width, height) draws the art and
 * gxGetImageHeight / gxGetImageWidth are its height and width. */
/* Draws the option widget's two blinker arrows at its arrow positions from the blinker art, using the lit frame while this widget is the screen's selected option. */ extern "C" void drawOptionBlinkerArrows(void *widgetObj, s32 drawDevice) {
    OptionWidget *widget = (OptionWidget *)widgetObj;
    f32 scale, zero, leftHeight, rightHeight;
    f32 x, y;
    s32 frame;
    s32 *selectedId;
    s32 leftArt, rightArt;

    drawWidgetText(widgetObj);
    if (widget->leftX == widget->rightX)
        return;
    selectedId = widget->selectedId;
    frame = 0;
    if (selectedId == 0)
        goto checked;
    if (widget->id != *selectedId)
        goto checked;
    frame = 1;
checked:
    leftArt = getWidgetControlValueThunk(INDICATOR_LEFT, INDICATOR_SET_BLINKER);
    rightArt = getWidgetControlValueThunk(INDICATOR_RIGHT, INDICATOR_SET_BLINKER);
    scale = *(f32 *)((u8 *)getCurrentUIContext() + 0x34);
    zero = zeroScalar;
    x = zero;
    y = zero;
    screenToCentered(&x, &y, widget->leftX, widget->arrowY);
    leftHeight = scale * (f32)gxGetImageHeight(leftArt);
    gxDrawPicture(leftArt, frame, x, y - ((f32)gxGetImageHeight(leftArt) - leftHeight), zero,
                (f32)gxGetImageWidth(leftArt), leftHeight);
    screenToCentered(&x, &y, widget->rightX, widget->arrowY);
    rightHeight = scale * (f32)gxGetImageHeight(rightArt);
    gxDrawPicture(rightArt, frame, x, y - ((f32)gxGetImageHeight(rightArt) - rightHeight), zero,
                (f32)gxGetImageWidth(rightArt), rightHeight);
}
#pragma pop

#pragma dont_inline on
/* Draw a menu entry: switch to `canvas`, fill the entry's span with the text-shadow color when its linked selection id (+0x2BC) matches +0x2C0, then draw its text (drawMenuTextWidget). */ extern "C" void drawSelectedMenuEntry(void *widget, s32 canvas) {
    /* Set the active gx canvas, then if this object's linked selection id
       (+0x2BC) matches the expected id (+0x2C0), draw the object's horizontal
       span via gxCanvasFillRect using vf28() as width and global gTextColorShadow
       (sbss, purpose unclear). Finally forward to drawMenuTextWidget. */
    gxCanvasSwitch(canvas);
    s32 *selectionIdPtr = *(s32 **)((u8 *)widget + 0x2BC);
    if (selectionIdPtr != 0 && *(s32 *)((u8 *)widget + 0x2C0) == *selectionIdPtr) {
        s32 left = *(s32 *)((u8 *)widget + 4);
        s32 top = *(s32 *)((u8 *)widget + 8);
        s32 width = ((VfObj *)widget)->vf28();
        gxCanvasFillRect(left, top, left + width, *(s32 *)((u8 *)widget + 0x10), gTextColorShadow);
    }
    drawMenuTextWidget(widget, canvas);
}
#pragma dont_inline reset
/* OptionWidget's empty onPress(widget, x, y) override at vtable slot +0x3C; it does not react to a press. */ extern "C" void optionWidgetPointerDownStub(void *widget, s32 x, s32 y) {
    /* OptionWidget's override of the base widget's onPress(widget, x, y) virtual
     * (widgetDefaultPointerPressedStub) at vtable slot +0x3C, called by UiGroup_PointerDown / UiGroup_PointerPress
     * when the pointer goes down on the widget. The option widget does not react
     * to a press itself, so this handler is intentionally empty. */
}

/* Tail-call thunk into refreshChoiceListWidget; forwards r3 as the widget's `this`. */ extern "C" void refreshChoiceListWidgetThunk(void) {
    ((void (*)(void))refreshChoiceListWidget)();
}

/* Copy the currently selected option string into the widget's text buffer (or the "???" placeholder when the index is out of range), refresh its layout, and mark it dirty when active. */ extern "C" void refreshChoiceListWidget(void *widget) {
    /* Copies the currently selected option string into self+0x268 (or "???" if out of range), refreshes layout, and sets a dirty flag. */
    s32 selectedIndex = *(s32 *)*(s32 **)((u8 *)widget + 0x254);
    if (selectedIndex >= 0 && selectedIndex < *(s32 *)((u8 *)widget + 0x258)) {
        strcpy((char *)widget + 0x268,
               *(char **)(*(s32 *)((u8 *)widget + 0x2B8) + selectedIndex * 4));
    } else {
        strcpy((char *)widget + 0x268, (char *)&sUnknownOptionText);
    }
    updateWidgetBounds(widget);
    if (*(u8 *)((u8 *)widget + 0x1A) != 0)
        *(u8 *)((u8 *)widget + 0x234) = 1;
}

/* Game::MemoryCard::Resource constructor: initializes the object as a choice-list widget
 * (option strings at +0x2B8, selected index at +0x254), installs memoryCardResourceVTable,
 * allocates a UI text style from the layout descriptor's style words (bit-cast floats) and
 * keeps the handle at +0x2C4 (released by the destructor) and as the widget's style at
 * +0x250, then recomputes the widget bounds. */
extern "C" void *constructMemoryCardResource(void *resource, s32 left, s32 top, s32 selectedIndexPtr,
                                             u8 *optionStrings, s32 styleData, s32 format,
                                             s32 styleValue1, s32 styleValue2) {
    s32 zero = 0;
    s32 handle;

    ((void *(*)(void *, s32, s32, s32, u8 *, s32, s32, s32, s32))initChoiceListWidget)(
        resource, left, top, selectedIndexPtr, optionStrings, 8, 0, 0, zero);
    *(void **)resource = memoryCardResourceVTable;
    {
        s32 config[22] = {};
        config[0] = styleData;
        config[2] = format;
        config[3] = styleValue1;
        config[4] = styleValue1;
        config[5] = styleValue2;
        config[10] = styleValue1;
        config[11] = styleValue1;
        config[12] = styleValue2;
        handle = UIStyle_allocate(config);
    }
    *(s32 *)((u8 *)resource + 0x2C4) = handle;
    *(s32 *)((u8 *)resource + 0x250) = handle;
    updateWidgetBounds(resource);
    return resource;
}

extern "C" void *__dt__Q34Game10MemoryCard8ResourceFv(void *self, s32 shouldDelete) {
    /* Deleting destructor: restore the vtable, release the resource slot at +0x2C4, run the base destructor, and optionally delete. */
    if (self != 0) {
        *(void **)self = memoryCardResourceVTable;
        UIStyle_release(*(s32 *)((u8 *)self + 0x2C4));
        destroyChoiceListWidget(self, 0);
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}

#pragma optimization_level 3
extern "C" void *constructValueRowsWidget(void *widget, s32 x, s32 y, s32 width, s32 height, s32 textMode, s32 valueSource) {
    /* Construct the value-rows menu widget (painted by paintValueRows): build the
     * menu-text base over the given rect, install this widget's vtable, store the
     * ValueSource at +0x254, the text/mode context at +0x268, the grid cell id at
     * +0x25C, clear the selection pointer at +0x258, and start both row fade
     * windows (+0x260, +0x264) 0.3 s before now. */
    f32 fadeStart;
    ((void *(*)(void *, s32, s32, s32, s32, s32, s32))constructMenuTextWidget)(widget, x, y, 0, textMode, width, height);
    *(void **)widget = lbl_8033EC2C;
    fadeStart = getActiveTimeSeconds() - 0.3f;
    *(s32 *)((u8 *)widget + 0x254) = valueSource;
    *(s32 *)((u8 *)widget + 0x268) = textMode;
    *(f32 *)((u8 *)widget + 0x264) = fadeStart;
    *(f32 *)((u8 *)widget + 0x260) = fadeStart;
    *(s32 *)((u8 *)widget + 0x258) = 0;
    *(s32 *)((u8 *)widget + 0x25C) = packCellId(x, y);
    return widget;
}
#pragma optimization_level 4
/* Forwards the sixth virtual method (vtable slot +0x1C) to the ValueSource at +0x254 of the widget. */ extern "C" void forwardValueSourceV5(void *widget) {
    /* Forward the sixth virtual method (vtable slot at +0x1C) to the polymorphic
       helper object bound at +0x254 of this UI widget. */
    struct BaseA {
        int a, b, c;
    };
    struct ClassB : public BaseA {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
    };
    ClassB *helper = *(ClassB **)((u8 *)widget + 0x254);
    helper->v5();
}

/* Register this widget's tracking entry (key +0x2C, cell id +0x25C) in the sorted table, cache it at +0x258 and add the watch entry (tag 1). */ extern "C" void registerMenuTextTrackingEntry(void *widget) {
    /* If enabled, register (+0x25C, +0x2C) and cache the returned entry at +0x258, then notify (tag 1, size 4). */
    void *entry;
    if (isWidgetTrackingEnabled() != 0) {
        entry = insertSortedPair(*(s32 *)((u8 *)widget + 0x2C), *(s32 *)((u8 *)widget + 0x25C), widget);
        *(void **)((u8 *)widget + 0x258) = entry;
        ((void (*)(void *, s32, void *, s32))addWidgetNotifyData)(widget, 1, entry, 4);
    }
}

extern "C" s32 getMenuTextDisplayState(void *widget) {
    /* Return this menu-text widget's display state code: 0 when its tracking entry at
       +0x258 is unregistered, 4 when the widget is inactive (flag at +0x1B clear),
       otherwise 1/0 from the related object at +0x254 (its v1() when v0() is nonzero,
       else whether the tracked entry's key matches this widget's cell id at +0x25C). */
    struct BaseA {
        int a, b, c;
    };
    struct RelatedObj : public BaseA {
        virtual s32 v0();
        virtual s32 v1();
    };

    if (*(void **)((u8 *)widget + 0x258) == 0) {
        return 0;
    }
    if (*(u8 *)((u8 *)widget + 0x1B) != 0) {
        s32 state;
        RelatedObj *relatedObj = *(RelatedObj **)((u8 *)widget + 0x254);
        if (relatedObj->v0() != 0) {
            state = (*(RelatedObj **)((u8 *)widget + 0x254))->v1();
        } else {
            state = **(s32 **)((u8 *)widget + 0x258) == *(s32 *)((u8 *)widget + 0x25C);
        }
        return state != 0;
    }
    return 4;
}

extern "C" s32 suppressUiKeySound();
extern "C" s32 updateUiAnimationClock(s32);
extern "C" f32 getActiveTimeSeconds();
/* Handle a menu/navigation input for this widget: verify resource state, then trigger actions (0x125/0x127) or navigate the parent list (0x126/0x128), returning 1 when handled. */ extern "C" s32 routeMenuInput(void *widget, s32 command) {
    /* Handle a menu/navigation input for this object: verify its bound resource state,
     * then process command ids (0x125/0x127 trigger actions and stamp getActiveTimeSeconds time,
     * 0x126/0x128 navigate the parent list at +0x2C when allowed), returning 1 if handled. */
    struct BaseA {
        int a, b, c;
    };
    struct ClassB : public BaseA {
        virtual s32 v0();
        virtual void v1();
        virtual s32 v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual s32 v8();
        virtual s32 v9();
    };

    if ((*(ClassB **)((u8 *)widget + 0x254))->v0() != 0) {
        if ((*(ClassB **)((u8 *)widget + 0x254))->v2() == 0)
            return 0;
    } else {
        s32 *boundKey = *(s32 **)((u8 *)widget + 0x258);
        if (boundKey == 0)
            return 0;
        if (*(s32 *)((u8 *)widget + 0x25C) != *boundKey)
            return 0;
    }

    switch (command) {
    case 0x127:
        if ((*(ClassB **)((u8 *)widget + 0x254))->v9() != 0) {
            (*(ClassB **)((u8 *)widget + 0x254))->v7();
            *(f32 *)((u8 *)widget + 0x264) = getActiveTimeSeconds();
        } else {
            suppressUiKeySound();
        }
        return 1;

    case 0x125:
        if ((*(ClassB **)((u8 *)widget + 0x254))->v8() != 0) {
            (*(ClassB **)((u8 *)widget + 0x254))->v6();
            *(f32 *)((u8 *)widget + 0x260) = getActiveTimeSeconds();
        } else {
            suppressUiKeySound();
        }
        return 1;

    case 0x126:
        if ((*(ClassB **)((u8 *)widget + 0x254))->v0() == 0 && *(s32 *)((u8 *)*(void **)((u8 *)widget + 0x2C) + 0x494) > 1) {
            selectPreviousMenuEntry(*(s32 *)((u8 *)widget + 0x2C));
            updateUiAnimationClock(0);
            return 1;
        }
        break;

    case 0x128:
        if ((*(ClassB **)((u8 *)widget + 0x254))->v0() == 0 && *(s32 *)((u8 *)*(void **)((u8 *)widget + 0x2C) + 0x494) > 1) {
            selectNextMenuEntry(*(s32 *)((u8 *)widget + 0x2C));
            updateUiAnimationClock(0);
            return 1;
        }
        break;

    default:
        break;
    }

    return 0;
}

#pragma push
#pragma optimization_level 2
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void paintValueRows(u8 *self) {
    /* Draws the widget's two value rows: pick each row's arrow style from the
       ValueSource's active/selection state, slide each panel in from 10 px
       over 0.3 s while fading its alpha from opaque over 0.15 s, then emit
       both rows as textured quads. */
    struct ValueSource {
        int a, b, c;
        virtual s32 isActive();
        virtual s32 getSelection();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual char *getText(f32);
        virtual void v6();
        virtual void v7();
        virtual s32 isRow0Hidden();
        virtual s32 isRow1Hidden();
    };
    s32 selection;
    s32 row1Style;
    f32 slide0;
    f32 slide1;
    f32 rowHeight;
    f32 arrow0X;
    f32 arrow1X;

    ValueSource *source = *(ValueSource **)(self + 0x254);
    if (source->isActive() != 0) {
        selection = (*(ValueSource **)(self + 0x254))->getSelection();
    } else {
        selection = 0;
        s32 *selectionPtr = *(s32 **)(self + 0x258);
        if (selectionPtr != 0 && *(s32 *)(self + 0x25C) == *selectionPtr)
            selection = 1;
    }
    f32 originX = zeroScalar;
    f32 originY = zeroScalar;
    screenToCentered(&originX, &originY, *(s32 *)(self + 4), *(s32 *)(self + 8));
    f32 frameIndex = (f32)((VfObj *)self)->vf28();
    rowHeight = *(f32 *)((u8 *)gLocaleInfo + 0x70) + frameIndex;
    f32 rectHeight = (f32)(*(s32 *)(self + 0x10) - *(s32 *)(self + 8));
    drawWidgetText(self);
    s32 row0Style;
    if (selection != 0) {
        if (highlightFadeSeconds + *(f32 *)(self + 0x260) >= getActiveTimeSeconds())
            row0Style = 2;
        else
            row0Style = 1;
    } else {
        row0Style = 0;
    }
    if (selection != 0) {
        if (highlightFadeSeconds + *(f32 *)(self + 0x264) >= getActiveTimeSeconds())
            row1Style = 2;
        else
            row1Style = 1;
    } else {
        row1Style = 0;
    }
    s32 row0Art = getMenuArrowArtSet(0);
    s32 row1Art = getMenuArrowArtSet(1);
    f32 nowSlide0 = getActiveTimeSeconds();
    f32 slideFade0 = oneScalar;
    f32 slideT0 = ((highlightFadeSeconds + *(f32 *)(self + 0x260)) - nowSlide0 - zeroScalar) / highlightFadeSeconds;
    slideFade0 = (slideFade0 < slideT0) ? slideFade0 : slideT0;
    slideFade0 = (slideFade0 > zeroScalar) ? slideFade0 : zeroScalar;
    slide0 = zeroScalar + slideFade0 * pulsePixels;
    f32 nowSlide1 = getActiveTimeSeconds();
    f32 slideFade1 = oneScalar;
    f32 slideT1 = ((highlightFadeSeconds + *(f32 *)(self + 0x264)) - nowSlide1 - zeroScalar) / highlightFadeSeconds;
    slideFade1 = (slideFade1 < slideT1) ? slideFade1 : slideT1;
    slideFade1 = (slideFade1 > zeroScalar) ? slideFade1 : zeroScalar;
    slide1 = zeroScalar + slideFade1 * pulsePixels;
    s32 textPad = UIStyle_getPadding(*(s32 *)(self + 0x268), 0, 3);
    f32 textPadF = (f32)textPad;
    arrow1X = originX + textPadF;
    UIStyle_getTextWidth(*(void **)(self + 0x268), (*(ValueSource **)(self + 0x254))->getText(textPadF));
    textPad = UIStyle_getPadding(*(s32 *)(self + 0x268), 1, 3);
    originY = originY - (f32)textPad;
    arrow0X = (arrow1X - getPictureWidth(row0Art, row0Style)) - slide0;
    arrow1X += slide1;
    s32 alignFlags = getUIStyleAlign(*(s32 *)(self + 0x268));
    if (alignFlags & 4) {
        f32 halfHeight = rowHeight * floatHalf;
        arrow0X -= halfHeight;
        arrow1X += halfHeight;
    } else {
        s32 downward = alignFlags & 2;
        if (downward)
            arrow0X -= rowHeight;
        if (!downward)
            arrow1X += rowHeight;
    }
    s32 color0 = -1;
    s32 color1 = -1;
    ValueSource *source0 = *(ValueSource **)(self + 0x254);
    if (source0 == 0 || source0->isRow0Hidden() == 0) {
        f32 nowColor = getActiveTimeSeconds();
        f32 alphaFade = oneScalar;
        f32 alphaT = ((nowColor - *(f32 *)(self + 0x260)) - zeroScalar) / sArrowFadeSeconds;
        alphaFade = (alphaFade < alphaT) ? alphaFade : alphaT;
        alphaFade = (alphaFade > zeroScalar) ? alphaFade : zeroScalar;
        color0 = ((s32)(sArrowAlphaBase + alphaFade * sArrowAlphaStep) << 24) | 0xFFFFFF;
    }
    ValueSource *source1 = *(ValueSource **)(self + 0x254);
    if (source1 == 0 || source1->isRow1Hidden() == 0) {
        f32 nowColor = getActiveTimeSeconds();
        f32 alphaFade = oneScalar;
        f32 alphaT = ((nowColor - *(f32 *)(self + 0x264)) - zeroScalar) / sArrowFadeSeconds;
        alphaFade = (alphaFade < alphaT) ? alphaFade : alphaT;
        alphaFade = (alphaFade > zeroScalar) ? alphaFade : zeroScalar;
        color1 = ((s32)(sArrowAlphaBase + alphaFade * sArrowAlphaStep) << 24) | 0xFFFFFF;
    }
    if ((*(ValueSource **)(self + 0x254) == 0 || (*(ValueSource **)(self + 0x254))->isRow0Hidden() != 0 || (f32)__fabs((double)slide0) > *(f32 *)&s_floatEpsilon) && row0Art != 0) {
        f32 arrowWidth = getPictureWidth(row0Art, row0Style);
        f32 arrowHeight = getPictureHeight(row0Art, row0Style);
        drawPictureScaled(row0Art, row0Style, color0, arrow0X, originY + arrowHeight * floatHalf, zeroScalar, arrowWidth, arrowHeight);
    }
    if ((*(ValueSource **)(self + 0x254) == 0 || (*(ValueSource **)(self + 0x254))->isRow1Hidden() != 0 || (f32)__fabs((double)slide1) > *(f32 *)&s_floatEpsilon) && row1Art != 0) {
        f32 arrowWidth = getPictureWidth(row1Art, row1Style);
        f32 arrowHeight = getPictureHeight(row1Art, row1Style);
        drawPictureScaled(row1Art, row1Style, color1, arrow1X, originY + arrowHeight * floatHalf, zeroScalar, arrowWidth, arrowHeight);
    }
}
#pragma pop

#pragma push
#pragma scheduling on
#pragma small_data on
/* Constructs a list/option widget: builds the base UI object, sizes the option grid from the style's text height, stores the option table/index/value pointers, and registers the widget's items. */ extern "C" void *constructListWidget(void *self, s32 x, s32 y, s32 width, s32 height, void *optionTable, void *indexPtr, void *value, s32 flags) {
    // Initialize a text/option list object and register its widgets.
    constructUiWidgetBase(self, x, y, x + width, y + height, 0);
    f32 alpha = zeroScalar;
    void *vtable = lbl_8033EA90;
    *(u8 *)((u8 *)self + 0x268) = 0;
    *(void **)self = vtable;
    *(s32 *)((u8 *)self + 0x260) = 0;
    *(f32 *)((u8 *)self + 0x264) = alpha;
    s32 stride = UIStyle_getTextHeight(7, (const char *)&lbl_8055B880) + 2;
    *(void **)((u8 *)self + 0x244) = optionTable;
    *(s32 *)((u8 *)self + 0x258) = stride;
    *(void **)((u8 *)self + 0x25C) = indexPtr;
    *(void **)((u8 *)self + 0x248) = value;
    *(s32 *)((u8 *)self + 0x250) = width / 8;
    *(s32 *)((u8 *)self + 0x254) = height / stride;
    if (value) {
        *(u32 *)value = *(u32 *)((u8 *)optionTable + 8);
        *(s32 *)((u8 *)value + 4) = *(s32 *)((u8 *)self + 0x254);
        addWidgetNotifyData(self, 0, value, 0xC);
        clampOptionListScroll(self);
    }
    addWidgetNotifyData(self, 0, (u8 *)indexPtr, 4);
    addWidgetNotifyData(self, 0, (u8 *)optionTable + 0xC, 4);
    return self;
}
#pragma pop

extern "C" void fn_8021E1C8(void *arg0, s32 arg1, s32 arg2)
{
  s32 temp_r4;
  s32 temp_r4_2;
  s32 temp_r4_4;
  s32 var_r5;
  void *temp_r6;
  s32 var_r7;
  s32 *temp_r4_3;
  *((s32 *) (((u8 *) arg0) + 0x260)) = 0;
  if ((*((u8 *) (((u8 *) arg0) + 0x268))) != 0)
  {
    if ((*((u8 *) (((u8 *) arg0) + 0x1A))) != 0)
    {
      *((u8 *) (((u8 *) arg0) + 0x234)) = 1;
    }
    temp_r6 = *((void **) (((u8 *) arg0) + 0x248));
    var_r7 = 0;
    if (temp_r6 != 0)
    {
      var_r7 = *((s32 *) (((u8 *) temp_r6) + 8));
    }
    var_r5 = var_r7 + (((arg2 - (*((s32 *) (((u8 *) arg0) + 8)))) - 2) / (*((s32 *) (((u8 *) arg0) + 0x258))));
    if (var_r5 < 0)
    {
      var_r5 = 0;
    }
    temp_r4 = *((s32 *) (((u8 *) (*((void **) (((u8 *) arg0) + 0x244)))) + 8));
    if (var_r5 >= temp_r4)
    {
      var_r5 = temp_r4 - 1;
    }
    if (temp_r6 != 0)
    {
      temp_r4_2 = *((s32 *) (((u8 *) temp_r6) + 8));
      if (var_r5 < temp_r4_2)
      {
        *((s32 *) (((u8 *) arg0) + 0x260)) = -1;
        var_r5 = temp_r4_2;
      }
      u8 *p = *((u8 **) (((u8 *) arg0) + 0x248));
      temp_r4_4 = *((s32 *) (p + 4)) + *((s32 *) (p + 8));
      if (var_r5 >= temp_r4_4)
      {
        *((s32 *) (((u8 *) arg0) + 0x260)) = 1;
        var_r5 = temp_r4_4 - 1;
      }
    }
    if ((var_r5 >= 0) && (var_r5 < (*((s32 *) (((u8 *) (*((void **) (((u8 *) arg0) + 0x244)))) + 8)))))
    {
      void *dst = *((void **) (((u8 *) arg0) + 0x25C));
      *((s32 *) dst) = var_r5;
    }
  }
}

/* Update a timed scroll/step state: accumulates delta into a timer, and when it
   leaves [0, 0.15) advances a bounded counter by a signed step and writes the
   resulting index (or end index for positive step) through an output pointer. */
extern "C" void updateTimedScrollStep(void *widget) {
    f32 zero, previousTime, delta, time, upperBound, currentTime, clampedTime, overflow;
    updateWidgetBindings(widget);
    if (*(void **)((u8 *)widget + 0x248) == 0) goto reset;
    if (*(s32 *)((u8 *)widget + 0x260) == 0) goto reset;
    delta = getFrameDeltaTime();
    previousTime = *(f32 *)((u8 *)widget + 0x264);
    zero = zeroScalar;
    time = previousTime + delta;
    *(f32 *)((u8 *)widget + 0x264) = time;
    if (time < zero) goto adjust;
    if (time >= sArrowFadeSeconds) goto adjust;
    goto done;
adjust:
    currentTime = *(f32 *)((u8 *)widget + 0x264);
    upperBound = sArrowFadeSeconds;
    clampedTime = lbl_80563510;
    overflow = currentTime - upperBound;
    clampedTime = (clampedTime > overflow) ? clampedTime : overflow;
    *(f32 *)((u8 *)widget + 0x264) = clampedTime;
    s32 stepped;
    s32 maxValue;
    s32 *range;
    range = *(s32 **)((u8 *)widget + 0x248);
    stepped = range[2] + *(s32 *)((u8 *)widget + 0x260);
    range[2] = stepped;
    maxValue = range[0] - range[1];
    if (stepped > maxValue) range[2] = maxValue;
    if (range[2] < 0) range[2] = 0;
    if (*(s32 *)((u8 *)widget + 0x260) < 0) {
        range = *(s32 **)((u8 *)widget + 0x248);
        *(s32 *)*(s32 **)((u8 *)widget + 0x25C) = range[2];
        goto done;
    }
    range = *(s32 **)((u8 *)widget + 0x248);
    *(s32 *)*(s32 **)((u8 *)widget + 0x25C) = range[2] + range[1] - 1;
    goto done;
reset:
    *(f32 *)((u8 *)widget + 0x264) = zeroScalar;
done:
    ;
}

#pragma push
#pragma scheduling invalid_target
extern "C" void drawListWidgetItems(void *widget, s32 canvasHandle) {
    s32 scratch;
    register s32 highlightColor;
    register s32 itemIndex;
    register s32 entryBaseIndex;
    register s32 visibleRow;
    register s32 isSelectedRow;
    register s32 rectYOrTextY;
    register s32 rectXOrTextX;
    register s32 itemTextPtr;
    register s32 drawFlags;

    void *entries = *(void **)((u8 *)widget + 0x248);
    entryBaseIndex = 0;
    if (entries != 0)
        entryBaseIndex = *(s32 *)((u8 *)entries + 8);
    ((void (*)(void *, s32))widgetPreDrawHook)(widget, canvasHandle);
    gxCanvasSwitch(canvasHandle);

    /* Draw visible list items: highlight the selected row and draw each item's label/text with selection/scratch flags. */
    highlightColor = gxDefaultFillColor;
    scratch = 0;
    visibleRow = 0;
    goto check_visible_rows;

draw_row:
    isSelectedRow = **(s32 **)((u8 *)widget + 0x25C) == itemIndex;
    if (isSelectedRow) {
        rectYOrTextY = *(s32 *)((u8 *)widget + 4);
        rectXOrTextX = *(s32 *)((u8 *)widget + 8);
        itemTextPtr = rectYOrTextY + ((VfObj *)widget)->vf28();
        gxCanvasFillRect(rectYOrTextY + 2,
                    rectXOrTextX + visibleRow * *(s32 *)((u8 *)widget + 0x258) + 2,
                    itemTextPtr - 2,
                    rectXOrTextX + (visibleRow + 1) * *(s32 *)((u8 *)widget + 0x258) + 2,
                    highlightColor);
    }

    {
        s32 tmpSel = -isSelectedRow | isSelectedRow;
        rectYOrTextY = *(s32 *)((u8 *)widget + 8);
        s32 tmpScr = -scratch | scratch;
        rectXOrTextX = *(s32 *)((u8 *)widget + 4);
        drawFlags = (tmpScr >> 31) & 2;
        isSelectedRow = (u32)tmpSel >> 31;
    }
    itemTextPtr = ((s32 (*)(s32, s32, s32 *))stringListGetEntry)(
        *(s32 *)((u8 *)widget + 0x244), itemIndex, 0);
    UIStyle_drawText(7, rectXOrTextX + 2,
                rectYOrTextY + visibleRow * *(s32 *)((u8 *)widget + 0x258) + 2,
                itemTextPtr, isSelectedRow | drawFlags);
    ++visibleRow;

check_visible_rows:
    if (visibleRow < *(s32 *)((u8 *)widget + 0x254)) {
        itemIndex = visibleRow + entryBaseIndex;
        if (((s32 (*)(s32, s32, s32 *))stringListGetEntry)(
                *(s32 *)((u8 *)widget + 0x244), itemIndex, &scratch) != 0)
            goto draw_row;
    }
}
#pragma scheduling on
#pragma pop
extern "C" s32 stringListGetEntry(s32, s32, s32 *, s32, s32);
#pragma scheduling invalid_target
extern "C" void fn_8021E51C(void *widget, s32 arg1) {
    s32 scratch;
    register s32 yBase;
    register s32 entryBaseIndex;
    register s32 visibleRow;
    register s32 drawFlags;
    register s32 isSelectedRow;
    register s32 itemIndex;
    register s32 xBase;
    register s32 itemTextPtr;

    void *entries = *(void **)((u8 *)widget + 0x248);
    entryBaseIndex = 0;
    if (entries != 0)
        entryBaseIndex = *(s32 *)((u8 *)entries + 8);
    scratch = 0;
    visibleRow = 0;
    goto check_visible_rows;

draw_row:
    isSelectedRow = **(s32 **)((u8 *)widget + 0x25C) == itemIndex;
    {
        s32 tmpSel = -isSelectedRow | isSelectedRow;
        yBase = *(s32 *)((u8 *)widget + 8);
        s32 tmpScr = -scratch | scratch;
        xBase = *(s32 *)((u8 *)widget + 4);
        drawFlags = (tmpScr >> 31) & 2;
        isSelectedRow = (u32)tmpSel >> 31;
    }
    itemTextPtr = ((s32 (*)(s32, s32, s32 *))stringListGetEntry)(
        *(s32 *)((u8 *)widget + 0x244), itemIndex, 0);
    ((void (*)(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32))drawTextIntArgs)(
        7, xBase + 2,
        yBase + visibleRow * *(s32 *)((u8 *)widget + 0x258) + 2,
        0, 0, 0, itemTextPtr, isSelectedRow | drawFlags, 1.0f, 0);
    ++visibleRow;

check_visible_rows:
    if (visibleRow < *(s32 *)((u8 *)widget + 0x254)) {
        itemIndex = visibleRow + entryBaseIndex;
        if (((s32 (*)(s32, s32, s32 *))stringListGetEntry)(
                *(s32 *)((u8 *)widget + 0x244), itemIndex, &scratch) != 0)
            goto draw_row;
    }
}
#pragma scheduling on
extern "C" void clampOptionListScroll(void *);
// Manual jump table dispatch to match target
#pragma push
#pragma optimization_level 4
// Match jump table dispatch structure from target
extern "C" s32 OptionList_handleKey(void *widget, s32 key) {
    /* Navigation keys for the option list: move the selection (+0x25C) by one
     * line or one page and slide the visible window (+0x248), clamp with
     * clampOptionListScroll, and return 1 for a handled key. */
    switch (key) {
    case 0x121: {
        if (**(s32 **)((u8 *)widget + 0x25C) > 0)
            (**(s32 **)((u8 *)widget + 0x25C))--;
        clampOptionListScroll(widget);
        return 1;
    }
    case 0x122: {
        s32 *indexPtr = *(s32 **)((u8 *)widget + 0x25C);
        s32 nextIndex = *indexPtr + 1;
        if (nextIndex < *(s32 *)((u8 *)*(void **)((u8 *)widget + 0x244) + 8))
            *indexPtr = nextIndex;
        clampOptionListScroll(widget);
        return 1;
    }
    case 0x123: {
        s32 *countPtr = *(s32 **)((u8 *)widget + 0x244);
        s32 *windowPtr = *(s32 **)((u8 *)widget + 0x248);
        s32 *indexPtr = *(s32 **)((u8 *)widget + 0x25C);
        s32 lastIndex = countPtr[2] - 1;
        s32 pageRows = windowPtr[1];
        s32 index = *indexPtr;
        s32 newIndex = index + pageRows;
        if (lastIndex < newIndex)
            newIndex = lastIndex;
        *indexPtr = newIndex;
        {
            s32 *window = *(s32 **)((u8 *)widget + 0x248);
            window[2] += window[1];
            if (window[2] > window[0] - window[1])
                window[2] = window[0] - window[1];
            if (window[2] < 0)
                window[2] = 0;
        }
        clampOptionListScroll(widget);
        return 1;
    }
    case 0x124: {
        s32 *indexPtr = *(s32 **)((u8 *)widget + 0x25C);
        s32 index = *indexPtr;
        s32 pageRows = *(s32 *)((u8 *)*(void **)((u8 *)widget + 0x248) + 4);
        s32 newIndex = index - pageRows;
        *indexPtr = newIndex & ~(newIndex >> 31);
        {
            s32 *window = *(s32 **)((u8 *)widget + 0x248);
            window[2] -= window[1];
            if (window[2] > window[0] - window[1])
                window[2] = window[0] - window[1];
            if (window[2] < 0)
                window[2] = 0;
        }
        clampOptionListScroll(widget);
        return 1;
    }
    case 0x125:
        *(s32 *)*(s32 **)((u8 *)widget + 0x25C) = 0;
        clampOptionListScroll(widget);
        return 1;
    case 0x126: {
        s32 lastIndex = *(s32 *)((u8 *)*(void **)((u8 *)widget + 0x244) + 8) - 1;
        *(s32 *)*(s32 **)((u8 *)widget + 0x25C) = lastIndex;
        clampOptionListScroll(widget);
        return 1;
    }
    case 0x127:
    case 0x128:
    default:
        return 0;
    }
}
#pragma pop

/* Clamp the visible range at widget+0x248 so it stays within bounds and includes the current index at widget+0x25C. */
/* Scroll the option-list window (total rows, rows per page, top row) so the selected index at widget+0x25C stays inside the visible page. */ extern "C" void clampOptionListScroll(void *widget) {
    s32 maxTopRow;
    s32 maxVisible2;
    s32 rowsPerPage;
    s32 newTopRow;
    void *windowReload;
    s32 selectedIndex2;
    s32 selectedIndex;
    void *window;

    window = *(void **)((u8 *)widget + 0x248);
    if (window != 0) {
        rowsPerPage = *(s32 *)((u8 *)window + 4);
        selectedIndex = **(s32 **)((u8 *)widget + 0x25C);
        if (selectedIndex > (rowsPerPage + *(s32 *)((u8 *)window + 8)) - 1) {
            newTopRow = (selectedIndex - rowsPerPage) + 1;
            *(s32 *)((u8 *)window + 8) = newTopRow;
            maxTopRow = *(s32 *)window - *(s32 *)((u8 *)window + 4);
            if (newTopRow > maxTopRow) *(s32 *)((u8 *)window + 8) = maxTopRow;
            if (*(s32 *)((u8 *)window + 8) < 0) *(s32 *)((u8 *)window + 8) = 0;
        }
        windowReload = *(void **)((u8 *)widget + 0x248);
        selectedIndex2 = **(s32 **)((u8 *)widget + 0x25C);
        if (selectedIndex2 < *(s32 *)((u8 *)windowReload + 8)) {
            *(s32 *)((u8 *)windowReload + 8) = selectedIndex2;
            maxVisible2 = *(s32 *)windowReload - *(s32 *)((u8 *)windowReload + 4);
            if (selectedIndex2 > maxVisible2) *(s32 *)((u8 *)windowReload + 8) = maxVisible2;
            if (*(s32 *)((u8 *)windowReload + 8) < 0) *(s32 *)((u8 *)windowReload + 8) = 0;
        }
    }
}

extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_8021E884(void *this_, int flag) {
    /* nw4hbm::snd::MemorySoundArchive scalar-deleting destructor (8021E884):
       if non-null, run the base destructor destroyWidgetBase(this_, 0), then free
       storage with the deleting operator fn_80128668 when flag > 0. Returns
       this_. (Mirrors __dt__...Fv_80111BB8 but with base destroyWidgetBase.) */
    if (this_ != 0) {
        destroyWidgetBase(this_, 0);
        if (flag > 0) fn_80128668(this_);
    }
    return this_;
}

/* Draw a labeled UI widget: optionally run its inner layout/content passes, then fill the frame and draw the widget's width label. */ extern "C" void drawLabeledWidget(void *widget, s32 drawContext) {
    /* Draws a labeled UI widget: optionally performs inner layout/content passes
       when enabled, then draws the frame and renders "width label" text. */
    char labelBuffer[0x58];
    s32 rightBound;
    s32 layoutWidth;
    s32 x;
    s32 y;
    s32 savedLeft;
    s32 innerWidth;
    register char *labelText;

    if (*(u8 *)((u8 *)widget + 0x268) != 0) {
        ((Fn80219264VTable *)widget)->Call(
            *(s32 *)((u8 *)widget + 4), *(s32 *)((u8 *)widget + 0x10) + 3);
        rightBound = *(s32 *)((u8 *)widget + 8);
        layoutWidth = *(s32 *)((u8 *)widget + 0x10) - rightBound;
        savedLeft = ((Fn8021E8DCVTable *)widget)->Get();
        setWidgetEdges(widget, *(s32 *)((u8 *)widget + 0x26C),
                    *(s32 *)((u8 *)widget + 0x270));
        drawListWidgetItems(widget, drawContext);
        setWidgetEdges(widget, savedLeft, layoutWidth);
        rightBound = *(s32 *)((u8 *)widget + 8);
        ((Fn80219264VTable *)widget)->Call(
            *(s32 *)((u8 *)widget + 4),
            rightBound * 2 - 3 - *(s32 *)((u8 *)widget + 0x10));
    }

    gxCanvasSwitch(drawContext);
    ((void (*)(void *, s32))widgetPreDrawHook)(widget, drawContext);
    x = *(s32 *)((u8 *)widget + 4);
    y = *(s32 *)((u8 *)widget + 8);
    rightBound = ((Fn8021E8DCVTable *)widget)->Get();
    innerWidth = x + rightBound;
    gxCanvasFillRect(x, y, innerWidth, *(s32 *)((u8 *)widget + 0x10), gxDefaultFillColor);
    labelText = ((char *(*)(s32, s32, s32))stringListGetEntry)(
        *(s32 *)((u8 *)widget + 0x244),
        **(s32 **)((u8 *)widget + 0x25C), 0);
    sprintf(labelBuffer, (const char *)&lbl_8055B884, *(s32 *)((u8 *)widget + 0x250),
            labelText != 0 ? labelText : (char *)&lbl_8055B88C);
    drawCanvasText(*(s32 *)((u8 *)widget + 4) + 1,
                *(s32 *)((u8 *)widget + 8) + 1, labelBuffer, gTextColorShadow);
}

#pragma scheduling invalid_target
extern "C" void *initTextEditWidget(void *self, s32 x, s32 y, s32 width, s32 height, char *textBuffer, s32 columns, s32 rows, s32 unkA8, u8 clearText) {
    extern char textEditWidgetVTable[];
    extern char lbl_8033D96C[];
    extern char lbl_8033D978[];
    s32 *fields = (s32 *)self;

    /* Initialize a text edit control: set bounds and vtable, optionally clear the buffer, load slider/caret images, and seed its text content. */
    constructUiWidgetBase(self, x, y, x + width, y + height + 3, 0);
    *(void **)self = textEditWidgetVTable;
    if (clearText != 0)
        *textBuffer = 0;
    *(char **)((u8 *)self + 0xA54) = textBuffer;
    *(s32 *)((u8 *)self + 0xA58) = unkA8;
    fields[0x248 / 4] = ((columns >> 31) ^ columns) - (columns >> 31);
    fields[0x24C / 4] = rows;
    if (rows == 1 && columns > 0)
        fields[0xA60 / 4] = ((s32 (*)(void *))gxGetImageArt)(lbl_8033D96C);
    else
        fields[0xA60 / 4] = 0;
    fields[0x244 / 4] = 0;
    fields[0xA5C / 4] = ((s32 (*)(void *))gxGetImageArt)(lbl_8033D978);
    fields[0x250 / 4] = strlen(textBuffer);
    addWidgetNotifyData(self, 0, textBuffer, fields[0x248 / 4] * fields[0x24C / 4]);
    if (fields[0xA60 / 4] != 0) {
        s32 sliderHeight = gxGetImageHeight(fields[0xA60 / 4]);
        setWidgetEdges(self, ((Vf78 *)self)->get(), sliderHeight);
    }
    return self;
}
#pragma scheduling on
extern "C" void findClosestCharIndex(void *, s32, s32, s32, s32, s32, s32);
extern "C" char textEditWidgetVTable[];
/* Destructor-like cleanup: install this object's vtable, release resources at
   offsets 0xA5C and 0xA60, run base cleanup, and optionally free the object. */
/* Deleting destructor of the text edit widget built by initTextEditWidget: restore its vtable, release the caret image (+0xA5C) and the optional scrollbar image (+0xA60), run the base widget destructor, and free the object when deletingFlag > 0. */ extern "C" void *destroyTextEditWidget(void *self, s32 deletingFlag) {
    if (self != 0) {
        *(void **)self = textEditWidgetVTable;
        releaseImageArt(*(void **)((u8 *)self + 0xA5C));
        if (*(void **)((u8 *)self + 0xA60) != 0)
            releaseImageArt(*(void **)((u8 *)self + 0xA60));
        destroyWidgetBase(self, 0);
        if (deletingFlag > 0)
            fn_80128668(self);
    }
    return self;
}

extern "C" void gxCanvasSetClipRect(s32, s32, s32, s32, s32);
extern "C" void clipImageHalvesHorizontal(s32, s32, s32, s32, s32, s32);
extern "C" void measureTextEndPosition(s32, s32, s32, s32*, s32*);
extern "C" void gxDrawLine(s32, s32, s32, s32, s32, s32);
extern "C" void gxCanvasResetClipRect(s32);
extern "C" s32 lbl_8055FBF8;
/* Draw a text box onto the given canvas: clip to the box, run its layout hook, draw the optional slider image and text, then a short caret bar while the box is being edited. */ extern "C" void drawTextBoxOnCanvas(void* box, s32 canvas) {
    s32 outX, outY;
    s32 posY, posX, posX_2, posY_2, posX_3, posY_3, drawX, drawY;
    gxCanvasSwitch(canvas);
    posX = *(s32*)((u8*)box+4);
    posY = *(s32*)((u8*)box+8);
    gxCanvasSetClipRect(canvas, posX, posY, posX + ((Vf78*)box)->get(), *(s32*)((u8*)box+0x10));
    ((void(*)(void*,s32))widgetPreDrawHook)(box,canvas);
    if (*(s32*)((u8*)box+0xA60)) {
        posY_2 = *(s32*)((u8*)box+8);
        posX_2 = *(s32*)((u8*)box+4);
        clipImageHalvesHorizontal(canvas, *(s32*)((u8*)box+0xA60), posX_2, posY_2, ((Vf78*)box)->get(), 0);
    }
    posX_3 = *(s32*)((u8*)box+4);
    posY_3 = *(s32*)((u8*)box+8);
    gxCanvasSetClipRect(canvas, posX_3, posY_3, posX_3 + ((Vf78*)box)->get(), *(s32*)((u8*)box+0x10));
    UIStyle_drawText(*(s32*)((u8*)box+0xA58),*(s32*)((u8*)box+4),*(s32*)((u8*)box+8),*(s32*)((u8*)box+0xA54),(*(u8*)((u8*)box+0x19)!=0));
    if (*(u8*)((u8*)box+0x19)) {
        measureTextEndPosition(*(s32*)((u8*)box+0xA58),*(s32*)((u8*)box+0xA54),*(s32*)((u8*)box+0x250),&outX,&outY);
        drawY = outY + *(s32*)((u8*)box+8);
        drawX = outX + *(s32*)((u8*)box+4);
        ((void(*)(s32,s32,s32,s32,s32))gxDrawLine)(drawX,drawY+2,drawX,drawY+0xC,lbl_8055FBF8);
    }
    gxCanvasResetClipRect(canvas);
}

#pragma push
#pragma processor 750
/* Draws one text box on the canvas being drawn on: first its "slider.img"
 * graphic, stretched to the box' width (a single-row box only, the field is 0
 * otherwise), then its text in the box' UI style, and finally the caret - a
 * one-pixel-wide 0xFFFFFF00 bar at the x the text reaches when cut at the caret
 * index.  Nothing is drawn at the box' own coordinates: +0x04/+0x08 count from
 * the middle of the screen with y upwards, so every position goes through the
 * same centring before gxDrawPicture/drawTextIntArgs/drawSolidRect see it.  No code
 * calls this; it is reached through the object' vtable. */
extern "C" void drawTextBox(void *self) {
    /* The text box being drawn; only the fields used here are named. */
    struct TextBox {
        void *vtable;                /* 0x00; the virtual at 0x78 is the width */
        s32 x;                       /* 0x04 left, from the screen centre */
        s32 y;                       /* 0x08 top, from the screen centre */
        u8 pad0C[0x19 - 0x0C];
        u8 showCaret;                /* 0x19: the box is being edited */
        u8 pad1A[0x250 - 0x1A];
        s32 caretIndex;              /* 0x250 character the caret stands before */
        u8 pad254[0xA54 - 0x254];
        char *text;                  /* 0xA54 the string shown */
        s32 style;                   /* 0xA58 UI style index, see UIStyle_get */
        u8 padA5C[4];                /* 0xA5C the "ibeam.img" cursor graphic */
        s32 sliderArt;               /* 0xA60 "slider.img", single-row boxes */
    };
#define kZeroFloat   zeroScalar
#define kOneFloat    oneScalar
#define kThreeFloat  lbl_80563514
    TextBox *box = (TextBox *)self;
    char caretText[256]; /* the box' text, cut where the caret stands */
    if (box->sliderArt) {
        f32 height, x, y;
        x = (f32)(box->x - screenWidthPx / 2);
        y = (f32)(screenHeightPx / 2 - box->y);
        height = (f32)gxGetImageHeight(box->sliderArt);
        f32 width = (f32)((Vf78 *)self)->get();
        gxDrawPicture(box->sliderArt, 0, x, y, kZeroFloat, width, height);
    }
    s32 zero = 0;
    ((void (*)(s32, s32, s32, s32, s32, s32, s32, s32, s32, f32))drawTextIntArgs)(
        box->style, box->x, box->y,
        0, 0, 0, (s32)box->text, box->showCaret != 0,
        zero, 1.0f);
    if (box->showCaret) {
        f32 x = (f32)(box->x - screenWidthPx / 2);
        f32 y = (f32)(screenHeightPx / 2 - box->y);
        strcpy(caretText, box->text);
        if (box->caretIndex >= 0) caretText[box->caretIndex] = zero;
        x += (f32)UIStyle_getTextOffsetX(box->style, (s32)caretText);
        f32 height = (f32)UIStyle_getTextHeight(box->style, caretText);
        ((void (*)(s32,f32,f32,f32,f32,f32))drawSolidRect)(-0x100, x, y - kThreeFloat, kOneFloat + x, kThreeFloat + (y - height), kZeroFloat);
    }
#undef kThreeFloat
#undef kOneFloat
#undef kZeroFloat
}

#pragma pop

/* The text-edit widget this unit's key handlers work on (its members sit in
   the object's own tail; the widget base class ends around 0x234).  Only the
   fields the key handler touches are named. */
typedef struct TextField {
    char pad000[0x019];
    u8 editing;   /* 0x19 caret shown, the field takes keys only when set */
    u8 active;    /* 0x1A a change marks the widget dirty when set */
    char pad01B[0x234 - 0x01B];
    u8 dirty;     /* 0x234 redraw needed */
    char pad235[0x248 - 0x235];
    s32 columns;  /* 0x248 width in characters */
    s32 rows;     /* 0x24C number of lines; columns * rows is the capacity */
    s32 cursor;   /* 0x250 caret position in text */
    char pad254[0xA54 - 0x254];
    char *text;   /* 0xA54 the editable string (0xA58 font, 0xA5C ibeam.img) */
} TextField;

/* Move the text field's caret to the character whose position is nearest the
   given point (offsets from the widget's top-left); a change marks the widget
   dirty when it is active. */
extern "C" void setTextFieldCaretFromPoint(void *widget, s32 x, s32 y) {
    TextField *field = (TextField *)widget;
    s32 dx = x - *(s32 *)((u8 *)widget + 4);
    s32 dy = y - *(s32 *)((u8 *)widget + 8);
    field->cursor = ((s32 (*)(s32, s32, s32, s32))findClosestCharIndex)(
        *(s32 *)((u8 *)widget + 0xA58), (s32)field->text, dx, dy);
    if (field->active != 0)
        field->dirty = 1;
}

/* Mark the text field dirty when it is active, then forward a neutral (0) key
 * code to the field's key handler through the widget vtable (slot 0x64, the
 * text edit widget's handleTextFieldKey). */
extern "C" void markTextFieldDirtyAndForwardKey(void *textField) {
    if (((TextField *)textField)->active != 0)
        ((TextField *)textField)->dirty = 1;
    class TextFieldVtable {
    public:
        virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03(); virtual void f04();
        virtual void f05(); virtual void f06(); virtual void f07(); virtual void f08(); virtual void f09();
        virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
        virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
        virtual void f20(); virtual void f21(); virtual void f22();
        virtual void handleKey(s32);
    };
    ((TextFieldVtable *)textField)->handleKey(0);
}

/* Virtual key codes the text field handles.  The ten codes from 0x160 on are
   the digit keys and stand for '0'..'9'; the rest are the UI's navigation
   keys, which each kind of widget interprets for itself. */
enum {
    TEXT_KEY_BACKSPACE = 0x8,
    TEXT_KEY_TAB = 0x9,
    TEXT_KEY_END = 0x123,
    TEXT_KEY_HOME = 0x124,
    TEXT_KEY_LEFT = 0x125,
    TEXT_KEY_RIGHT = 0x127,
    TEXT_KEY_DELETE = 0x12E,
    TEXT_KEY_DIGIT_0 = 0x160,
    TEXT_KEY_DIGIT_9 = 0x169,
    TEXT_KEY_DIGIT_BASE = 0x130 /* digit key - this = its ASCII code */
};

extern "C" s32 strlen(const char *);
extern "C" s32 isKeyPressed(s32);
/* Key handler of a text-edit field: moves the caret (home/end/left/right),
   erases with backspace/delete, inserts a typed character at the caret and
   hands tab to the widget group to move the focus.  Returns whether the key
   was used. */
extern "C" s32 handleTextFieldKey(void *widget, s32 keyCode) {
    s32 insertCursor;
    char *text;
    s32 capacity;
    TextField *field;
    s32 key;
    key=keyCode; field=(TextField *)widget;
    text=field->text;
    if(field->cursor>strlen(text))field->cursor=strlen(text);
    capacity=field->columns * field->rows;
    if(field->editing==0)return 0;
    if(field->active!=0)field->dirty=1;
    /* the digit keys stand for their ASCII code: key + 0xFED0 == key - 0x130 */
    if((u32)key>=TEXT_KEY_DIGIT_0&&(u32)key<=TEXT_KEY_DIGIT_9)key=(key+0xFED0)&0xFFFF;
    switch(key) {
    case TEXT_KEY_HOME: field->cursor=0;if(field->active!=0)field->dirty=1;goto handled;
    case TEXT_KEY_END: field->cursor=strlen(field->text);if(field->active!=0)field->dirty=1;goto handled;
    case TEXT_KEY_LEFT: { s32 cursor=field->cursor;if(cursor>0){cursor--;field->cursor=cursor;if(field->active!=0)field->dirty=1;}goto handled; }
    case TEXT_KEY_RIGHT: { s32 length=strlen(field->text);s32 cursor=field->cursor;if((u32)cursor<(u32)length){cursor++;field->cursor=cursor;if(field->active!=0)field->dirty=1;}goto handled; }
    case TEXT_KEY_DELETE: { s32 index;char *base;char *current;char next;char *deleteText=field->text;if(strlen(deleteText)!=0){index=field->cursor;if((u32)index<(u32)strlen(deleteText)){goto delete_check;delete_copy:next=current[1];index++;*current=next;delete_check:base=field->text;current=base+index;if((s8)base[index]!=0)goto delete_copy;}}if(field->active!=0)field->dirty=1;goto handled; }
    case TEXT_KEY_BACKSPACE: { s32 index;char *base;char *current;char next;if(strlen(field->text)!=0){index=field->cursor;if(index>0){index--;field->cursor=index;goto backspace_check;backspace_copy:next=current[1];index++;*current=next;backspace_check:base=field->text;current=base+index;if((s8)base[index]!=0)goto backspace_copy;}}if(field->active!=0)field->dirty=1;goto handled; }
    case TEXT_KEY_TAB: if(isKeyPressed(0xFD)==0)focusNextWidget(widget);else focusPreviousWidget(widget);goto handled;
    default:
        if(((u32)key&0x100)==0&&(u32)key>0x1F){
            text=field->text;
            if((u32)strlen(text)<(u32)(capacity-1)){
                char previous;
                char *slot;
                s32 insertIndex=strlen(text)+1;
                goto insert_check;
insert_copy:
                slot=field->text+insertIndex;
                previous=slot[-1];
                insertIndex--;
                *slot=previous;
insert_check:
                insertCursor=field->cursor;
                if(insertIndex>insertCursor)goto insert_copy;
                text=field->text;
                text[insertCursor]=key;
                insertCursor++;
                field->cursor=insertCursor;
            }
            if(field->active!=0)field->dirty=1;
            goto handled;
        }
        return baseWidgetOnMessage(widget,key);
    }
handled:
#pragma scheduling off
    return 1;
#pragma scheduling on
}

#pragma push
#pragma small_data off
extern "C" void *lbl_8033E8FC[];
#pragma pop
extern "C" char lbl_80490934[];
extern "C" void updatePointerState(s32);
extern "C" s32 getNextTriggeredInput(s32);
extern "C" void writeControlBindingText(void *, s32, s32);
extern "C" void ClearKeyHistory(void);
/* A control the player can bind: which kind of input, from which of the four
   devices, and which key, button or axis of it.  The input-binding helpers of
   the text_801A75B4 unit look a descriptor like this up in the binding table,
   and write one when a bound control is triggered; the recovered prototypes
   above pass it as an int. */
typedef struct KeyBinding {
    s32 type;   /* 0x00 1 keyboard key, 2 pad axis, 3 pad byte, 4 pad button
                   mask, 5 pointer axis, 6 pointer button */
    s32 device; /* 0x04 device, 0..3 */
    s32 value;  /* 0x08 key code, or axis/button number */
    u8 flag;    /* 0x0C cleared by the poller */
} KeyBinding;
/* What the key-binding field of constructKeyBindingWidget keeps while its dialog is open:
   the name the field shows, and the descriptor of the control that name was
   resolved from. */
typedef struct KeyPrompt {
    char name[0x18];     /* 0x00 display name of the bound control */
    KeyBinding *binding; /* 0x18 the control that name names */
} KeyPrompt;
#define gKeyPrompt       lbl_80490934 /* the KeyPrompt record above */
#define Input_Update     updatePointerState  /* re-read the devices (1: reset them) and the pointer */
#define Input_NextKey    getNextTriggeredInput  /* next triggered control -> its descriptor */
#define Input_KeyName    writeControlBindingText  /* descriptor -> display name */
#define KeyHistory_Clear ClearKeyHistory  /* drop the typed-key history */
#pragma push
#pragma small_data off
/* Construct the key-binding widget: build a menu text widget at (left, top), install the key-binding vtable, keep dialogParam at +0x26C and the watched KeyBinding at +0x270, show the binding's control name at +0x254, and refresh the bounds. */ extern "C" void *constructKeyBindingWidget(void *widget, s32 left, s32 top, s32 dialogParam, s32 binding, s32 textParam) {
    /* Initialize object, set vtable lbl_8033E8FC, store arg3/arg4, and prepare subdata. */
    ((void *(*)(void *, s32, s32, s32, s32, s32, s32))constructMenuTextWidget)(widget, left, top, 0, textParam, 0, 0);
    *(s32 *)((u8 *)widget + 0x26C) = dialogParam;
    *(void **)widget = lbl_8033E8FC;
    *(s32 *)((u8 *)widget + 0x270) = binding;
    writeControlBindingText((u8 *)widget + 0x254, 0x18, binding);
    addWidgetNotifyData(widget, 0, (void *)binding, 0x10);
    updateWidgetBounds(widget);
    return widget;
}
#pragma pop
/* Refreshes the key-binding field's display name from its stored control id and marks it changed when active. */
/* Refreshes the key-binding widget's displayed control name from its watched KeyBinding (+0x270) and sets the changed flag (+0x234) when the widget is active (+0x1A). */ extern "C" void refreshKeyBindingText(void *widget) {
    writeControlBindingText((u8 *)widget + 0x254, 0x18, *(s32 *)((u8 *)widget + 0x270));
    if (*(u8 *)((u8 *)widget + 0x1A) != 0)
        *(u8 *)((u8 *)widget + 0x234) = 1;
}

#pragma push
#pragma small_data off
/* While the key-binding field of constructKeyBindingWidget has its dialog open, take the
   next control the player triggers: refresh the input state, ask the input
   bindings for one that is triggered (the poll writes it over the descriptor
   the staged binding points at), put that control's display name in the
   staging record, drop the typed-key history and hand back the dialog result
   -2, which tells the dialog its value changed.  Returns whether a control
   was taken. */
/* While the key-binding field of constructKeyBindingWidget has its dialog open, take the next control the player triggers: refresh the input state, ask the input bindings for one that is triggered (the poll writes it over the descriptor the staged binding points at), put that control's display name in the staging record, drop the typed-key history and hand back the dialog result -2, which tells the dialog its value changed.  Returns whether a control was taken. */ extern "C" s32 pollKeyBindingPrompt(s32 *dialogResult) {
    KeyPrompt *prompt;

    Input_Update(1);
    prompt = (KeyPrompt *) gKeyPrompt;
    if (Input_NextKey((s32) prompt->binding) != 0) {
        Input_KeyName(prompt->name, 0x18, (s32) prompt->binding);
        KeyHistory_Clear();
        *dialogResult = -2;
        return 1;
    }
    return 0;
}
#pragma pop
extern "C" void fn_801A7A5C(void);
extern "C" s32 runDescriptorUiFlow(void *, s32, s32, s32, void *, s32, s32, s32);
extern "C" void clearMenuScreenSelection(void *);
#pragma use_lmw_stmw off
extern "C" void fn_8021F4F0(void *arg0, void *)
{
  struct MapS
  {
    s32 a;
    s32 pad;
    s32 b;
    s32 c;
    s32 d;
  };
  s32 args[30];
  s32 *values;
  struct MapS *map;
  s32 m0;
  s32 m2;
  s32 m3;
  s32 m4;
  s32 v0;
  s32 v1;
  s32 v2;
  s32 v3;
  s32 v4;
  fn_801A7A5C();
  strcpy((char *) lbl_80490934, 0x254 + ((char *) arg0));
  *((s32 *) (((char *) lbl_80490934) + 0x18)) = (((((((((*((s32 *) (((char *) arg0) + 0x270))) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu;
  args[7] = (s32) lbl_8033D9A4;
  args[8] = 0x80;
  args[5] = (s32) (&lbl_8055B890);
  args[6] = 3;
  args[9] = 0;
  char a10;
  s32 a12;
  a10 = (s32) (&lbl_8055B898);
  a12 = *((s32 *) (((char *) arg0) + 0x26c));
  values = lbl_80490920;
  v0 = values[0];
  v1 = values[1];
  v2 = values[2];
  v3 = values[3];
  v4 = values[4];
  map = (struct MapS *) lbl_802F9EE0;
  m0 = map->a;
  args[1] = map->pad;
  m2 = map->b;
  m3 = map->c;
  m4 = map->d;
  args[11] = 3;
  args[10] = a10;
  args[12] = a12;
  args[13] = 0x80;
  args[14] = 0;
  args[16] = 0;
  args[15] = (s32) (&lbl_8055B8A0);
  args[17] = 0;
  args[18] = -1;
  args[19] = 0;
  args[21] = 6;
  args[20] = (s32) (&sEmptyItemLabel);
  args[22] = 0;
  args[23] = -1;
  args[24] = 0x1b;
  args[25] = v0;
  args[26] = v1;
  args[27] = v2;
  args[28] = v3;
  args[29] = v4;
  args[0] = m0;
  args[2] = m2;
  args[3] = m3;
  args[4] = m4;
  args[1] = (s32) (&args[5]);
  if (runDescriptorUiFlow(args, -999, -999, 1, (void *) m4, m3, m2, m0) == (-2))
  {
    strcpy(((char *) arg0) + 0x254, (char *) lbl_80490934);
    updateWidgetBounds(arg0);
  }
  clearMenuScreenSelection(arg0);
  if ((*(((u8 *) arg0) + 0x1a)) != 0)
  {
    *(((u8 *) arg0) + 0x234) = 1;
  }
}
/* Horizontal slider widget (vtable lbl_8033E878, constructed by constructHSlider). */
typedef struct SliderWidget {
    void *vtable;       /* 0x000 HSlider vtable (lbl_8033E878) */
    s32 left;           /* 0x004 widget rectangle left */
    s32 top;            /* 0x008 widget rectangle top */
    char pad00C[4];
    s32 bottom;         /* 0x010 widget rectangle bottom */
    char pad014[0x230];
    u8 dragging;      /* 0x244 non-zero while the user is dragging the thumb */
    char pad245[3];
    f32 minValue;     /* 0x248 minimum slider value */
    f32 maxValue;     /* 0x24C maximum slider value */
    f32 *valuePtr;    /* 0x250 bound float value */
    s32 stepCount;    /* 0x254 number of discrete positions */
    u8 reversed;      /* 0x258 sign bit of stepCount argument */
    char pad259[3];
    s32 trackImg;     /* 0x25C "slider1.img" texture handle */
    s32 fillImg;      /* 0x260 fill/thumb texture handle */
    s32 trackX;       /* 0x264 track left X in pixels */
    s32 trackY;       /* 0x268 track top Y in pixels */
    s32 trackWidth;   /* 0x26C track width in pixels */
    s32 trackHeight;  /* 0x270 track height in pixels */
    s32 *cursorPtr;   /* 0x274 pointer to active menu cursor index */
    s32 cursorId;     /* 0x278 this widget's menu cursor id */
} SliderWidget;

enum {
    SLIDER_HIT_MARGIN = 0x14
};

extern "C" char sliderTrackImageName[];
extern "C" char sliderFillImageName[];
#pragma push
#pragma scheduling on
/* Build a horizontal slider widget over the rect (left, top, width, height):
 * store the bound float value, its min/max limits and the step count (whose sign
 * marks reversal), load the slider1.img track / slider2.img fill images, size the
 * track from the fill image height, and register the initial menu cursor id. */
/* Build a horizontal slider widget over the rect (left, top, width, height): store the bound value pointer and its min/max limits, the step count (negative steps marks reversal), load the slider1.img track / slider2.img fill images, size the track from them, and register the initial menu cursor id. */ extern "C" void *constructHSlider(void *self, s32 left, s32 top, s32 width, s32 height,
                             f32 *valuePtr, s32 steps, f32 minValue, f32 maxValue) {
    #define HSlider_vtable lbl_8033E878
    #define TrackImageName sliderTrackImageName
    #define FillImageName sliderFillImageName

    SliderWidget *slider = (SliderWidget *)self;
    s32 end;
    s32 count;
    s32 len;
    constructUiWidgetBase(self, left, top, left + width, top + height, 0);
    slider->vtable = HSlider_vtable;
    slider->valuePtr = valuePtr;
    slider->minValue = minValue;
    slider->maxValue = maxValue;
    slider->dragging = 0;
    slider->stepCount = (steps < 0) ? -steps : steps;
    slider->reversed = (u32)steps >> 31;
    slider->trackImg = ((s32 (*)(void *))gxGetImageArt)(TrackImageName);
    slider->fillImg = ((s32 (*)(void *))gxGetImageArt)(FillImageName);
    slider->trackX = *(s32 *)((u8 *)self + 4);
    slider->trackY = *(s32 *)((u8 *)self + 8);
    slider->trackWidth = ((Vf78 *)self)->get();
    len = *(s32 *)((u8 *)self + 8);
    end = *(s32 *)((u8 *)self + 0x10);
    slider->trackHeight = end - len;
    count = ((s32 (*)(s32))gxGetImageHeight)(slider->trackImg);
    len = *(s32 *)((u8 *)self + 8);
    end = *(s32 *)((u8 *)self + 0x10);
    if (end - len > count) count = end - len;
    ((void (*)(void *, s32, s32))setWidgetEdges)(self, ((Vf78 *)self)->get() - 1, count);
    ((void (*)(void *, s32, void *, s32))addWidgetNotifyData)(self, 0, (void *)valuePtr, 4);
    slider->cursorPtr = 0;
    slider->cursorId = packCellId(left, top);

    #undef HSlider_vtable
    #undef TrackImageName
    #undef FillImageName
    return self;
}
#pragma pop
/* Initialize this object's cached handle (+0x274) from table entry +0x278
 * under key +0x2C when isWidgetTrackingEnabled() allows, then register it via addWidgetNotifyData
 * with tag 1 and size 4. */
/* When tracking is enabled, registers this widget's key (+0x2C)/value (+0x278) pair in the sorted table, caches the handle at +0x274, and adds a 4-byte notify watch (tag 1) for it. */ extern "C" void initWidgetNotifyWatch(void *widget) {
    void *watchHandle;

    if (isWidgetTrackingEnabled() != 0) {
        watchHandle = insertSortedPair(*(s32 *)((u8 *)widget + 0x2C),
                             *(s32 *)((u8 *)widget + 0x278), widget);
        *(void **)((u8 *)widget + 0x274) = watchHandle;
        ((void (*)(void *, s32, void *, s32))addWidgetNotifyData)(widget, 1, watchHandle, 4);
    }
}

extern "C" f32 lbl_80563518;
#pragma push
#pragma opt_common_subs on
/* Key handler of the step slider built by constructHSlider (vtable lbl_8033E878).
 * While the cached selection entry at +0x274 still matches the slider's cursor id
 * at +0x278, LEFT/RIGHT move the bound value (+0x250) by one of its stepCount
 * (+0x254) discrete positions, clamped to [minValue, maxValue] (+0x248/+0x24C) --
 * 0.005f is the rounding bias that turns the current value into a step index --
 * and skip the key sound when the value cannot move.  UP/DOWN move the parent
 * menu's selection when it has more than one entry.  Returns whether the key was
 * used. */
extern "C" s32 handleStepSliderKey(void *sliderArg, s32 key)
{
  s32 *selectedEntry = *((s32 **) (((u8 *) sliderArg) + 0x274));
  if (selectedEntry == 0)
  {
    return 0;
  }
  if ((*((s32 *) (((u8 *) sliderArg) + 0x278))) != (*selectedEntry))
  {
    return 0;
  }
  f32 *valuePtr = *((f32 **) (((u8 *) sliderArg) + 0x250));
  f32 oldValue = *valuePtr;
  switch (key)
  {
    case MENU_KEY_RIGHT:
    {
      s32 lastStep = (*((s32 *) (((u8 *) sliderArg) + 0x254))) - 1;
      s32 stepIndex = ((s32) (lbl_80563518 + ((((f32) lastStep) * (oldValue - *((f32 *) (((u8 *) sliderArg) + 0x248)))) / (*((f32 *) (((u8 *) sliderArg) + 0x24c)) - *((f32 *) (((u8 *) sliderArg) + 0x248)))))) + 1;
      f32 newValue = *((f32 *) (((u8 *) sliderArg) + 0x248)) + ((((f32) stepIndex) * (*((f32 *) (((u8 *) sliderArg) + 0x24c)) - *((f32 *) (((u8 *) sliderArg) + 0x248)))) / ((f32) lastStep));
      if (newValue < (*((f32 *) (((u8 *) sliderArg) + 0x248))))
      {
        newValue = *((f32 *) (((u8 *) sliderArg) + 0x248));
      }
      if (newValue > (*((f32 *) (((u8 *) sliderArg) + 0x24c))))
      {
        newValue = *((f32 *) (((u8 *) sliderArg) + 0x24c));
      }
      *valuePtr = newValue;
      if (((f32) __fabs((double) ((*(*((f32 **) (((u8 *) sliderArg) + 0x250)))) - oldValue))) <= (*((f32 *) (&s_floatEpsilon))))
      {
        suppressUiKeySound();
      }
      return 1;
    }

    case MENU_KEY_LEFT:
    {
      s32 lastStep = (*((s32 *) (((u8 *) sliderArg) + 0x254))) - 1;
      s32 stepIndex = ((s32) (lbl_80563518 + ((((f32) lastStep) * (oldValue - *((f32 *) (((u8 *) sliderArg) + 0x248)))) / (*((f32 *) (((u8 *) sliderArg) + 0x24c)) - *((f32 *) (((u8 *) sliderArg) + 0x248)))))) - 1;
      f32 newValue = *((f32 *) (((u8 *) sliderArg) + 0x248)) + ((((f32) stepIndex) * (*((f32 *) (((u8 *) sliderArg) + 0x24c)) - *((f32 *) (((u8 *) sliderArg) + 0x248)))) / ((f32) lastStep));
      if (newValue < (*((f32 *) (((u8 *) sliderArg) + 0x248))))
      {
        newValue = *((f32 *) (((u8 *) sliderArg) + 0x248));
      }
      if (newValue > (*((f32 *) (((u8 *) sliderArg) + 0x24c))))
      {
        newValue = *((f32 *) (((u8 *) sliderArg) + 0x24c));
      }
      *valuePtr = newValue;
      if (((f32) __fabs((double) ((*(*((f32 **) (((u8 *) sliderArg) + 0x250)))) - oldValue))) <= (*((f32 *) (&s_floatEpsilon))))
      {
        suppressUiKeySound();
      }
      return 1;
    }

    case MENU_KEY_UP:
    {
      void *parent = *((void **) (((u8 *) sliderArg) + 0x2C));
      if ((*((s32 *) (((u8 *) parent) + 0x494))) > 1)
      {
        selectPreviousMenuEntry((s32) parent);
        return 1;
      }
      break;
    }

    case MENU_KEY_DOWN:
    {
      void *parent = *((void **) (((u8 *) sliderArg) + 0x2C));
      if ((*((s32 *) (((u8 *) parent) + 0x494))) > 1)
      {
        selectNextMenuEntry((s32) parent);
        return 1;
      }
      break;
    }

  }

  return 0;
}
#pragma pop
extern "C" s32 hitTestSliderWidget(void *, s32, s32);
#pragma push
#pragma processor gekko
#pragma scheduling on
#pragma opt_common_subs on
#pragma opt_lifetimes off
/* Slider drag handler: while dragging over the track, map the cursor's X to the nearest of stepCount discrete positions between minValue and maxValue (0.005f rounds the step index), clamp to the range, and write the bound value. */ extern "C" void handleSliderDrag(void *slider, s32 cursorX, s32 cursorY) {
    register s32 temp_r3;
    register s32 temp_r4;
    register s32 temp_r5;
    register s32 temp_r6;
    s32 span;
    s32 step;
    f32 dist;
    f32 fraction;
    f32 result;

    if (*(u8 *)((u8 *)slider + 0x244) == 0) {
        return;
    }
    if (hitTestSliderWidget(slider, cursorX, cursorY) == 0) {
        return;
    }
    temp_r5 = *(s32 *)((u8 *)slider + 0x254);
    temp_r4 = *(s32 *)((u8 *)slider + 0x26C);
    temp_r3 = *(s32 *)((u8 *)slider + 0x264);
    temp_r6 = temp_r5 - 1;
    span = temp_r4 - temp_r4 / temp_r5;
    temp_r3 = cursorX - temp_r3;
    dist = ((f32)temp_r3 * (*(f32 *)((u8 *)slider + 0x24C) - *(f32 *)((u8 *)slider + 0x248))) / (f32)span;
    fraction = ((f32)temp_r6 * (*(f32 *)((u8 *)slider + 0x248) + dist - *(f32 *)((u8 *)slider + 0x248))) /
               (*(f32 *)((u8 *)slider + 0x24C) - *(f32 *)((u8 *)slider + 0x248));
    step = (s32)(lbl_80563518 + fraction);
    result = *(f32 *)((u8 *)slider + 0x248) +
             (((f32)step * (*(f32 *)((u8 *)slider + 0x24C) - *(f32 *)((u8 *)slider + 0x248))) / (f32)temp_r6);
    if (result < *(f32 *)((u8 *)slider + 0x248)) {
        result = *(f32 *)((u8 *)slider + 0x248);
    }
    if (result > *(f32 *)((u8 *)slider + 0x24C)) {
        result = *(f32 *)((u8 *)slider + 0x24C);
    }
    **(f32 **)((u8 *)slider + 0x250) = result;
}
#pragma pop
/* Hit test of the horizontal slider: 1 when the cursor position (x, y) lies
 * inside the slider track's box, widened by SLIDER_HIT_MARGIN pixels on every
 * side.  The three nested flags keep the original's chain of early exits. */
extern "C" s32 hitTestSliderWidget(void *widget, s32 x, s32 y) {
    SliderWidget *slider = (SliderWidget *)widget;
    s32 trackX;
    s32 insideAll = 0;
    s32 insideTop = 0;
    s32 insideX = 0;
    trackX = slider->trackX;
    if ((x >= trackX - SLIDER_HIT_MARGIN) && (x < trackX + slider->trackWidth + SLIDER_HIT_MARGIN)) {
        insideX = 1;
    }
    if ((insideX != 0) && (y >= slider->trackY - SLIDER_HIT_MARGIN)) {
        insideTop = 1;
    }
    if ((insideTop != 0) && (y < slider->trackY + slider->trackHeight + SLIDER_HIT_MARGIN)) {
        insideAll = 1;
    }
    return insideAll;
}

#pragma push
#pragma scheduling invalid_target
/* Draw the horizontal slider's halves: clip the track image to the widget rect and the fill image (inset 5px) to the pixel width matching the current value's progress. */ extern "C" void drawSliderWidgetHalves(void *slider, s32 canvas) {
    s32 *cursorPtr;
    s32 top;
    s32 left;
    s32 fillWidth;
    s32 active;
    f32 stepValue;

    gxCanvasSwitch(canvas);
    ((void (*)(void *, s32))widgetPreDrawHook)(slider, canvas);

    stepValue = (f32)(((VfObj *)slider)->vf28() - 11);
    fillWidth = (s32)((stepValue * (**(f32 **)((u8 *)slider + 0x250) - *(f32 *)((u8 *)slider + 0x248))) /
        (*(f32 *)((u8 *)slider + 0x24C) - *(f32 *)((u8 *)slider + 0x248)));

    active = 0;
    cursorPtr = *(s32 **)((u8 *)slider + 0x274);
    if (cursorPtr != 0 && *cursorPtr == *(s32 *)((u8 *)slider + 0x278)) {
        active = 1;
    }
    top = *(s32 *)((u8 *)slider + 8);
    left = *(s32 *)((u8 *)slider + 4);
    clipImageHalvesHorizontal(canvas, *(s32 *)((u8 *)slider + 0x25C),
        left, top, ((VfObj *)slider)->vf28(), active);

    clipImageHalvesHorizontal(canvas, *(s32 *)((u8 *)slider + 0x260),
        *(s32 *)((u8 *)slider + 4) + 5, *(s32 *)((u8 *)slider + 8) + 5,
        fillWidth, active);
}
#pragma pop
extern "C" s32 gxDrawPictureUV(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw off
/* Draw the horizontal slider widget: the track image with the thumb at the
 * current value, and the fill overlay drawn over it. */
/* Draw the slider: the track image, its thumb at the current value and the fill overlay, offset from the screen centre. */ /* Draw the horizontal slider widget: the track image with the thumb at the current value, and the fill overlay drawn over it. */ extern "C" void drawSliderWidget(void *arg0, s32 arg1) {
    SliderWidget *slider = (SliderWidget *)arg0;
    s32 *cursor;
    s32 progress;
    s32 active;
    f32 stepValue;
    f32 fullRange;
    f32 z;
    f32 x;
    f32 y;
    s32 centerX;
    s32 centerY;
    s32 top;

    stepValue = (f32)(((VfObj *)arg0)->vf28() - 11);
    progress = (s32)((stepValue * (*slider->valuePtr - slider->minValue)) /
        (slider->maxValue - slider->minValue));

    active = 0;
    cursor = slider->cursorPtr;
    if (cursor != 0 && *cursor == slider->cursorId) { active = 1; }

    fullRange = (f32)((VfObj *)arg0)->vf28();
    top = slider->top;
    z = (f32)(slider->bottom - top);
    centerX = ((s32) screenWidthPx / 2);
    centerY = ((s32) screenHeightPx / 2);
    x = (f32)(slider->left - centerX);
    y = (f32)(centerY - top);
    gxDrawPicture(slider->trackImg, active, x, y, 0.0f, fullRange, z);
    ((s32 (*)(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32))gxDrawPictureUV)(slider->fillImg, active, x, y, 0.0f, (f32)progress, z, 0.0f, 0.0f, (f32)progress / fullRange, 1.0f);
}
#pragma pop

#pragma paired_single off
/* Construct a value-slider widget over rect (left, top, width, height): init base
 * bounds, install the value-slider vtable, store its type, value range and per-step
 * size, load the slider2.img fill handle, assign a packed grid-cell id, and cache
 * the current time minus a fixed 0.3s highlight-fade offset in both timer slots. */
extern "C" void *constructValueSlider(void *self, void *bounds, s32 type, s32 steps, f32 minValue, f32 maxValue) {
    /* Value-slider fields following the shared UI widget base (offset 0x244). */
    struct ValueSlider {
        s32 sliderType;   /* 0x244 slider type */
        f32 minValue;     /* 0x248 lower value bound */
        f32 maxValue;     /* 0x24C upper value bound */
        f32 stepSize;     /* 0x250 value span per step: (maxValue - minValue) / steps */
        s32 fillImg;      /* 0x254 slider2.img texture handle */
        s32 selected;     /* 0x258 selected cell id (0 = none) */
        s32 cellId;       /* 0x25C packed grid-cell id of the widget position */
        f32 timeA;        /* 0x260 highlight fade timer A */
        f32 timeB;        /* 0x264 highlight fade timer B */
    };
    f32 range;
    f32 timeOffset;
    s32 left;
    s32 top;
    ValueSlider *slider = (ValueSlider *)((u8 *)self + 0x244);
    top = *(s32 *)((u8 *)bounds + 0xC);
    left = *(s32 *)((u8 *)bounds + 8);
    constructUiWidgetBase(self, left, top,
                          left + *(s32 *)((u8 *)bounds + 0x14),
                          top + *(s32 *)((u8 *)bounds + 0x18), 0);
    range = maxValue - minValue;
    *(void **)self = lbl_8033E7F4;
    slider->sliderType = type;
    slider->minValue = minValue;
    slider->maxValue = maxValue;
    slider->stepSize = range / (f32)steps;
    slider->fillImg =
        ((s32 (*)(void *, void *))gxGetImageArt)(sliderFillImageName, lbl_8033E7F4);
    slider->selected = 0;
    slider->cellId =
        packCellId(*(s32 *)((u8 *)bounds + 8),
                   *(s32 *)((u8 *)bounds + 0xC));
    timeOffset = getActiveTimeSeconds() - highlightFadeSeconds;
    slider->timeB = timeOffset;
    slider->timeA = timeOffset;
    return self;
}
extern "C" u8 lbl_8033E7F4[];
/* Destroys a Game::MemoryCard::Resource instance and optionally frees its storage. */
extern "C" void* __dt__Q34Game10MemoryCard8ResourceFv_8022003C(void* self, s32 shouldDelete) {
    if (self != 0) {
        *(void**)self = lbl_8033E7F4;
        releaseImageArt(*(void**)((u8*)self + 0x254));
        destroyWidgetBase(self, 0);
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}

extern "C" s32 getMenuArrowArtSet(s32);
extern "C" f32 sArrowAlphaBase;
extern "C" f32 sArrowAlphaStep;
#pragma push
#pragma processor 750
/* Draw the value-slider widget: the track picture with a fill UV from the normalized value,
   plus left/right arrow art sets whose highlight pulses and tints white while the value sits
   at the matching end. */
extern "C" void drawValueSlider(void *widget) {
    f32 *value = *(f32 **)((u8 *)widget + 0x244);
    f32 fill;
    f32 leftX;
    f32 rightX;
    if (value != 0) {
        fill = (*value - *(f32 *)((u8 *)widget + 0x248)) / (*(f32 *)((u8 *)widget + 0x24C) - *(f32 *)((u8 *)widget + 0x248));
    } else {
        fill = oneScalar;
    }
    f32 centerX = zeroScalar;
    f32 centerY = zeroScalar;
    f32 sp8 = oneScalar;
    screenToCentered(&centerX, &centerY, *(s32 *)((u8 *)widget + 4), *(s32 *)((u8 *)widget + 8));
    f32 step = (f32)((VfObj *)widget)->vf28();
    f32 range = (f32)(*(s32 *)((u8 *)widget + 0x10) - *(s32 *)((u8 *)widget + 8));
    f32 fillPos = fill * (f32)gxGetImageWidth(*(s32 *)((u8 *)widget + 0x254));
    f32 height = (f32)gxGetImageHeight(*(s32 *)((u8 *)widget + 0x254));
    s32 state = 0;
    s32 *modePtr = *(s32 **)((u8 *)widget + 0x258);
    if (modePtr != 0 && *modePtr == *(s32 *)((u8 *)widget + 0x25C))
        state = 1;
    s32 stateB;
    s32 leftArt;
    s32 rightArt;
    s32 colorA;
    s32 colorB;
    ((s32 (*)(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32))gxDrawPictureUV)(
        *(s32 *)((u8 *)widget + 0x254), state,
        centerX + 0.5f * (step - (f32)gxGetImageWidth(*(s32 *)((u8 *)widget + 0x254))),
        centerY + (height - range) / 2.0f,
        0.0f, fillPos, height, 0.0f, 0.0f, fill, 1.0f);
    leftArt = getMenuArrowArtSet(0);
    rightArt = getMenuArrowArtSet(1);
    s32 activeA = 0;
    s32 *modePtr2 = *(s32 **)((u8 *)widget + 0x258);
    if (modePtr2 != 0 && *modePtr2 == *(s32 *)((u8 *)widget + 0x25C))
        activeA = 1;
    if (activeA != 0) {
        if (highlightFadeSeconds + *(f32 *)((u8 *)widget + 0x260) > getActiveTimeSeconds())
            state = 2;
        else
            state = 1;
    } else {
        state = 0;
    }
    s32 activeB = 0;
    s32 *modePtr3 = *(s32 **)((u8 *)widget + 0x258);
    if (modePtr3 != 0 && *modePtr3 == *(s32 *)((u8 *)widget + 0x25C))
        activeB = 1;
    if (activeB != 0) {
        if (highlightFadeSeconds + *(f32 *)((u8 *)widget + 0x264) > getActiveTimeSeconds())
            stateB = 2;
        else
            stateB = 1;
    } else {
        stateB = 0;
    }
    f32 timeNowA = getActiveTimeSeconds();
    f32 fadeA = oneScalar;
    f32 fadeTA = ((highlightFadeSeconds + *(f32 *)((u8 *)widget + 0x260)) - timeNowA - zeroScalar) / highlightFadeSeconds;
    fadeA = (fadeA < fadeTA) ? fadeA : fadeTA;
    fadeA = (fadeA > zeroScalar) ? fadeA : zeroScalar;
    height = zeroScalar + fadeA * pulsePixels;
    f32 timeNowB = getActiveTimeSeconds();
    f32 fadeB = oneScalar;
    f32 fadeTB = ((highlightFadeSeconds + *(f32 *)((u8 *)widget + 0x264)) - timeNowB - zeroScalar) / highlightFadeSeconds;
    fadeB = (fadeB < fadeTB) ? fadeB : fadeTB;
    fadeB = (fadeB > zeroScalar) ? fadeB : zeroScalar;
    leftX = fadeB * pulsePixels;
    rightX = zeroScalar + leftX;
    fillPos = rightX;
    leftX = (centerX - getPictureWidth(leftArt, state)) - height;
    rightX = fillPos + (centerX + step);
    colorA = -1;
    colorB = -1;
    if (fill <= *(f32 *)&s_floatEpsilon) {
        f32 timeNowC = getActiveTimeSeconds();
        f32 fadeC = oneScalar;
        f32 fadeTC = ((timeNowC - *(f32 *)((u8 *)widget + 0x260)) - zeroScalar) / sArrowFadeSeconds;
        fadeC = (fadeC < fadeTC) ? fadeC : fadeTC;
        fadeC = (fadeC > zeroScalar) ? fadeC : zeroScalar;
        colorA = ((s32)(sArrowAlphaBase + fadeC * sArrowAlphaStep) << 24) | 0xFFFFFF;
    }
    if (fill >= oneScalar - *(f32 *)&s_floatEpsilon) {
        f32 timeNowD = getActiveTimeSeconds();
        f32 fadeD = oneScalar;
        f32 fadeTD = ((timeNowD - *(f32 *)((u8 *)widget + 0x264)) - zeroScalar) / sArrowFadeSeconds;
        fadeD = (fadeD < fadeTD) ? fadeD : fadeTD;
        fadeD = (fadeD > zeroScalar) ? fadeD : zeroScalar;
        colorB = ((s32)(sArrowAlphaBase + fadeD * sArrowAlphaStep) << 24) | 0xFFFFFF;
    }
    if (leftArt != 0) {
        f32 artW = getPictureWidth(leftArt, state);
        f32 artH = getPictureHeight(leftArt, state);
        drawPictureScaled(leftArt, state, colorA, leftX, centerY + (artH - range) / 2.0f, zeroScalar, artW, artH);
    }
    if (rightArt != 0) {
        f32 artW = getPictureWidth(rightArt, stateB);
        f32 artH = getPictureHeight(rightArt, stateB);
        drawPictureScaled(rightArt, stateB, colorB, rightX, centerY + (artH - range) / 2.0f, zeroScalar, artW, artH);
    }
}
#pragma pop
extern "C" s32 handleValueSliderKey(void *slider, s32 key) {
    /* Key handler of the continuous-value slider built by constructValueSlider (vtable
     * lbl_8033E7F4). While its cached selection entry (+0x258) still matches the
     * id at +0x25C: LEFT/RIGHT step the value at *+0x244 by +0x250 within the
     * bounds +0x248/+0x24C and stamp the decrease/increase time at +0x260/+0x264
     * (the draw drawValueSlider fades the bar ends from it); UP/DOWN move the
     * selection in the parent list at +0x2C when it has several entries.
     * Returns 1 when the key was handled. */
    struct ValueSlider {
        u8 widget[0x244];   /* +0x000 base Widget state */
        f32 *value;         /* +0x244 value the slider steps */
        f32 minValue;       /* +0x248 lowest value */
        f32 maxValue;       /* +0x24C highest value */
        f32 step;           /* +0x250 range / steps */
        u32 barImage;       /* +0x254 bar image */
        s32 *entry;         /* +0x258 cached selection entry */
        s32 entryId;        /* +0x25C id the cached entry must still match */
        f32 decreaseTime;   /* +0x260 time LEFT last moved the value */
        f32 increaseTime;   /* +0x264 time RIGHT last moved the value */
    };
    s32 *selectedEntry;
    f32 *valuePtr;
    f32 limit;
    f32 newValue;
    s32 keyHandled;
    selectedEntry = ((ValueSlider *)slider)->entry;
    if (selectedEntry == 0 || *selectedEntry != ((ValueSlider *)slider)->entryId)
        return 0;
    keyHandled = 1;
    switch (key) {
    case MENU_KEY_RIGHT:
        valuePtr = ((ValueSlider *)slider)->value;
        if (valuePtr != 0 && *valuePtr != ((ValueSlider *)slider)->maxValue) {
            ((ValueSlider *)slider)->increaseTime = getActiveTimeSeconds();
            valuePtr = ((ValueSlider *)slider)->value;
            limit = ((ValueSlider *)slider)->maxValue;
            newValue = *valuePtr + ((ValueSlider *)slider)->step;
            newValue = newValue < limit ? newValue : limit;
            *valuePtr = newValue;
        }
        break;
    case MENU_KEY_LEFT:
        valuePtr = ((ValueSlider *)slider)->value;
        if (valuePtr != 0 && *valuePtr != ((ValueSlider *)slider)->minValue) {
            ((ValueSlider *)slider)->decreaseTime = getActiveTimeSeconds();
            valuePtr = ((ValueSlider *)slider)->value;
            limit = ((ValueSlider *)slider)->minValue;
            newValue = *valuePtr - ((ValueSlider *)slider)->step;
            newValue = newValue > limit ? newValue : limit;
            *valuePtr = newValue;
        }
        break;
    case MENU_KEY_UP:
        if (*(s32 *)((u8 *)*(s32 **)((u8 *)slider + 0x2C) + 0x494) > 1) {
            selectPreviousMenuEntry(*(s32 *)((u8 *)slider + 0x2C)); /* previous entry */
            updateUiAnimationClock(0);
        } else {
            return 0;
        }
        break;
    case MENU_KEY_DOWN:
        if (*(s32 *)((u8 *)*(s32 **)((u8 *)slider + 0x2C) + 0x494) > 1) {
            selectNextMenuEntry(*(s32 *)((u8 *)slider + 0x2C)); /* next entry */
            updateUiAnimationClock(0);
        } else {
            return 0;
        }
        break;
    default:
        return 0;
    }
    return keyHandled;
}

/* Registers the value slider in its parent's sorted widget table under its selection id, then caches and watches the returned table entry. */ extern "C" void registerValueSliderEntry(void *widget) {
    /* If enabled, register the current selection (+0x25C) with its id (+0x2C), store the returned table entry at +0x258, and notify (tag 1, size 4). */
    void *entry;
    if (isWidgetTrackingEnabled() != 0) {
        entry = insertSortedPair(*(s32 *)((u8 *)widget + 0x2C), *(s32 *)((u8 *)widget + 0x25C), widget);
        *(void **)((u8 *)widget + 0x258) = entry;
        ((void (*)(void *, s32, void *, s32))addWidgetNotifyData)(widget, 1, entry, 4);
    }
}

/* Build the slider bar widget (vtable sliderBarWidgetVtable) over the rect (x, y, width, height): load the slider1.img groove and slider2.img fill, size the widget from them, store the value pointer with its min/max, and register the initial menu cursor id. */ /* Build the slider bar widget (vtable sliderBarWidgetVtable) over the rect (x, y, width, height): load slider1.img groove and slider2.img fill, size the widget from them, store the value pointer and its min/max, and register the initial menu cursor id. */ extern "C" void *constructSliderBar(void *self, s32 x, s32 y, s32 width, s32 height, s32 valuePtr, s32 minValue, s32 maxValue) {
    extern void *sliderBarWidgetVtable[];
    /* Initializes a slider-like UI object: sets bounds, vtable, image resources, and an initial value. */
    constructUiWidgetBase(self, x, y, x + width, y + height, 0);
    *(s32 *)((u8 *)self + 0x244) = valuePtr;
    *(void **)self = sliderBarWidgetVtable;
    *(s32 *)((u8 *)self + 0x250) = minValue;
    *(s32 *)((u8 *)self + 0x254) = maxValue;
    addWidgetNotifyData(self, 0, (void *)valuePtr, 4);
    *(s32 *)((u8 *)self + 0x248) = ((s32 (*)(void *))gxGetImageArt)(sliderTrackImageName);
    *(s32 *)((u8 *)self + 0x24C) = ((s32 (*)(void *))gxGetImageArt)(sliderFillImageName);
    if (*(s32 *)((u8 *)self + 0x248) != 0) {
        s32 trackHeight = gxGetImageHeight(*(s32 *)((u8 *)self + 0x248));
        setWidgetEdges(self, ((Vf78 *)self)->get(), trackHeight);
    }
    *(u8 *)((u8 *)self + 0x258) = 0;
    *(s32 *)((u8 *)self + 0x25C) = 0;
    *(s32 *)((u8 *)self + 0x260) = packCellId(x, y);
    return self;
}

extern "C" void *sliderBarWidgetVtable[];
/* Deleting destructor of the slider bar widget that constructSliderBar builds: restore its
 * vtable, release the groove (slider1.img) and fill (slider2.img) images it loaded, run the
 * base widget destructor and, when the deleting flag is set, free the object itself. */
extern "C" void *destroySliderBarWidget(void *self, s32 deletingFlag) {
    struct SliderBarWidget {
        void *vtable;     /* +0x000 */
        u8 widget[0x240]; /* +0x004 base Widget state */
        s32 *value;       /* +0x244 index the slider moves */
        void *trackImage; /* +0x248 slider1.img groove, drawn full size */
        void *barImage;   /* +0x24C slider2.img fill, scaled to *value */
        s32 minValue;     /* +0x250 lowest index */
        s32 maxValue;     /* +0x254 one past the highest */
    };

    if (self != NULL) {
        ((SliderBarWidget *)self)->vtable = sliderBarWidgetVtable;
        releaseImageArt(((SliderBarWidget *)self)->trackImage);
        releaseImageArt(((SliderBarWidget *)self)->barImage);
        Widget_dtor(self, 0);
        if (deletingFlag > 0) {
            Mem_freeObject(self);
        }
    }
    return self;
}

/* Registers the slider bar widget in its menu group's sorted table under its cell id (+0x260), caches the entry at +0x25C and watches it (twin of registerWidgetCellEntry). */ extern "C" void registerSliderBarEntry(void *widget) {
    /* If enabled, register (+0x260, +0x2C) and cache the returned entry at +0x25C, then notify (tag 1, size 4). */
    void *entry;
    if (isWidgetTrackingEnabled() != 0) {
        entry = insertSortedPair(*(s32 *)((u8 *)widget + 0x2C),
                            *(s32 *)((u8 *)widget + 0x260), widget);
        *(void **)((u8 *)widget + 0x25C) = entry;
        ((void (*)(void *, s32, void *, s32))addWidgetNotifyData)(widget, 1, entry, 4);
    }
}

/* Handles the slider-style menu widget's navigation keys: steps the selected index on RIGHT/LEFT (muting the key sound at the ends) or pages the menu group on UP/DOWN. */ extern "C" s32 handleMenuNavigation(void *menu, s32 message) {
    /* Key handler of the slider-style menu widget: while its cached selection
     * state (+0x25C) is still current (its id matches the widget id at +0x260),
     * RIGHT/LEFT step the selected index (+0x244) within [min (+0x250), max
     * (+0x254)), muting the UI key sound at the ends; UP/DOWN page the menu
     * group (+0x2C) to its previous/next entry when it holds more than one.
     * Returns 1 when the message was handled. */
    s32 *selectionState = *(s32 **)((u8 *)menu + 0x25C);
    if (selectionState == 0)
        return 0;
    if (*(s32 *)((u8 *)menu + 0x260) != *selectionState)
        return 0;
    switch (message) {
    case MENU_KEY_RIGHT: {
        s32 *selectedIndex = *(s32 **)((u8 *)menu + 0x244);
        if (*selectedIndex < *(s32 *)((u8 *)menu + 0x254) - 1)
            *selectedIndex = *selectedIndex + 1;
        else
            suppressUiKeySound();
        return 1;
    }
    case MENU_KEY_LEFT: {
        s32 *selectedIndex = *(s32 **)((u8 *)menu + 0x244);
        if (*selectedIndex > *(s32 *)((u8 *)menu + 0x250))
            *selectedIndex = *selectedIndex - 1;
        else
            suppressUiKeySound();
        return 1;
    }
    case MENU_KEY_UP:
        if (*(s32 *)((u8 *)*(void **)((u8 *)menu + 0x2C) + 0x494) > 1) {
            selectPreviousMenuEntry(*(s32 *)((u8 *)menu + 0x2C));
            return 1;
        }
        goto done;
    case MENU_KEY_DOWN:
        if (*(s32 *)((u8 *)*(void **)((u8 *)menu + 0x2C) + 0x494) > 1) {
            selectNextMenuEntry(*(s32 *)((u8 *)menu + 0x2C));
            return 1;
        }
    done:
    default:
        return 0;
    }
}

extern "C" void updateMenuSelectionTween(void *menu, s32 frameNow) {
    /* Dispatch interface of the menu object; the 29th virtual (slot +0x78) returns the widget's duration. */
    struct MenuDispatch {
        virtual s32 v0(); virtual s32 v1(); virtual s32 v2(); virtual s32 v3();
        virtual s32 v4(); virtual s32 v5(); virtual s32 v6(); virtual s32 v7();
        virtual s32 v8(); virtual s32 v9(); virtual s32 v10(); virtual s32 v11();
        virtual s32 v12(); virtual s32 v13(); virtual s32 v14(); virtual s32 v15();
        virtual s32 v16(); virtual s32 v17(); virtual s32 v18(); virtual s32 v19();
        virtual s32 v20(); virtual s32 v21(); virtual s32 v22(); virtual s32 v23();
        virtual s32 v24(); virtual s32 v25(); virtual s32 v26(); virtual s32 v27();
        virtual s32 getDuration();
    };
    /* Advance a menu's selection index from its start toward its target over the
     * widget's duration, marking it active and clamping to the valid index range. */
    *(u8 *)((u8 *)menu + 0x258) = 1;
    register s32 frame = frameNow;
    register s32 startFrame = *(s32 *)((u8 *)menu + 4);
    register s32 startIndex = *(s32 *)((u8 *)menu + 0x250);
    s32 span = ((MenuDispatch *)menu)->getDuration() - 10;
    register s32 targetIndex = *(volatile s32 *)((u8 *)menu + 0x254);
    register s32 elapsed = frame - startFrame - 5;
    register s32 delta = targetIndex - startIndex;
    register s32 index = startIndex + delta * elapsed / span;
    index = index < startIndex ? startIndex : index;
    register s32 upperBound = *(volatile s32 *)((u8 *)menu + 0x254);
    upperBound -= 1;
    index = index >= upperBound ? upperBound : index;
    *(s32 *)*(void **)((u8 *)menu + 0x244) = index;
}

/* Deactivate this menu widget: run its virtual update (vf17, vtable slot +0x4C), then clear its active flag (+0x258). */ extern "C" void deactivateMenuWidget(void *menuWidget) {
    /* Deactivates this menu widget: runs its virtual update (vtable slot +0x4C) then clears its active flag (+0x258). */
    struct VfWidget {
        VfObj obj;          /* 0x00: vtable; slot +0x4C advances the widget */
        u8 pad_0x4[0x254];
        u8 active;          /* 0x258: nonzero while the widget is active */
    };
    VfWidget *widget = (VfWidget *)menuWidget;

    widget->obj.vf17();
    widget->active = 0;
}

/* Run this widget's vf13() update handler if its active flag (+0x258) is set */ extern "C" void updateMenuWidgetIfActive(void *widget) {
    /* If this widget's +0x258 flag byte is set, run its vf13() handler. */
    if (*(u8 *)((u8 *)widget + 0x258) != 0)
        ((VfObj *)widget)->vf13();
}

/* Draw a slider widget on the given canvas: the track image (+0x248) at full width, then the fill image (+0x24C) inset by 5 pixels and scaled to the current value (+0x244) within [minValue (+0x250), maxValue (+0x254)); both are highlighted when the focused id (+0x25C) matches this widget's id (+0x260). */ extern "C" void drawSliderBarOnCanvas(void *slider, s32 canvas) {
    /* Draw this slider's track and fill on the given canvas: the track image
       (+0x248) spans the widget's full width at (x,y), and the fill image
       (+0x24C) spans a proportion of that width (inset by 5 pixels) from the
       current value *valuePtr (+0x244) within [minValue (+0x250), maxValue
       (+0x254)). Both are drawn highlighted when the focused id (*+0x25C)
       matches this widget's id (+0x260). */
    s32 *value;
    u32 minValue;
    s32 *focusedId;
    s32 y;
    s32 x;
    s32 fillWidth;
    s32 width;
    gxCanvasSwitch(canvas);
    s32 trackSpan = ((VfObj *)slider)->vf28() - 11;
    value = *(s32 **)((u8 *)slider + 0x244);
    focusedId = *(s32 **)((u8 *)slider + 0x25C);
    s32 highlighted = 0;
    minValue = *(u32 *)((u8 *)slider + 0x250);
    fillWidth = ((*value - (s32)minValue) * trackSpan) / ((s32)*(s32 *)((u8 *)slider + 0x254) - (s32)minValue - 1);
    if (focusedId != 0 && *focusedId == *(s32 *)((u8 *)slider + 0x260)) {
        highlighted = 1;
    }
    y = *(s32 *)((u8 *)slider + 8);
    x = *(s32 *)((u8 *)slider + 4);
    width = ((VfObj *)slider)->vf28();
    clipImageHalvesHorizontal(canvas, *(s32 *)((u8 *)slider + 0x248), x, y, width, highlighted);
    clipImageHalvesHorizontal(canvas, *(s32 *)((u8 *)slider + 0x24C), *(s32 *)((u8 *)slider + 4) + 5, *(s32 *)((u8 *)slider + 8) + 5, fillWidth, highlighted);
}

#pragma push
#pragma processor 750
/* Draw a slider bar's groove and value-scaled fill, highlighted when the widget is focused. */ extern "C" void drawSliderBar(void *arg0)
{
  /* Draw the slider bar constructSliderBar builds: the groove (slider1.img, +0x248) at
   * full widget width, then the fill (slider2.img, +0x24C) inset by 5px and
   * scaled to *valuePtr (+0x244) within [minValue (+0x250), maxValue-1
   * (+0x254)]. Both are highlighted when the focused id (*+0x25C) equals
   * this widget's id (+0x260). */
  register void *self = arg0;
  s32 *valuePtr;
  register s32 fillWidth;
  s32 minValue;
  s32 *focusedId;
  s32 maxValue;
  register s32 highlighted;
  s32 value;
  s32 trackSpan = ((Vf78 *) self)->get() - 0xB;
  valuePtr = *((s32 **) (((u8 *) self) + 0x244));
  focusedId = *((s32 **) (((u8 *) self) + 0x25C));
  highlighted = 0;
  minValue = *((s32 *) (((u8 *) self) + 0x250));
  value = *valuePtr;
  maxValue = *((s32 *) (((u8 *) self) + 0x254));
  fillWidth = (trackSpan * (value - minValue)) / ((maxValue - minValue) - 1);
  if ((focusedId != 0) && ((*focusedId) == (*((s32 *) (((u8 *) self) + 0x260)))))
  {
    highlighted = 1;
  }
  f32 trackHeight, x, y;
  x = (f32)((*(s32 *) (((u8 *) self) + 4)) - screenWidthPx / 2);
  y = (f32)(screenHeightPx / 2 - (*(s32 *) (((u8 *) self) + 8)));
  trackHeight = (f32)gxGetImageHeight(*(s32 *) (((u8 *) self) + 0x248));
  f32 width = (f32)((Vf78 *) self)->get();
  gxDrawPicture(*(s32 *) (((u8 *) self) + 0x248), highlighted, x, y, zeroScalar, width, trackHeight);
  f32 fillHeight = (f32)gxGetImageHeight(*(s32 *) (((u8 *) self) + 0x24C));
  gxDrawPicture(*(s32 *) (((u8 *) self) + 0x24C), highlighted, lbl_805634E0 + x, y - lbl_805634E0, zeroScalar, (f32)fillWidth, fillHeight);
}
#pragma pop

extern "C" void gxCanvasBlitWhole(s32, s32, s32);
/* Sets the active text/canvas style, then blits this widget's stored picture
 * rectangle (at +0x244) onto the canvas at the widget's (x,y) position. */
/* Switch to the given canvas, then blit the widget's stored picture (handle at +0x244) at the widget's (x, y) position (+4, +8). */ extern "C" void drawWidgetPicture(void *widget, s32 canvasState) {
#define SetTextStyle gxCanvasSwitch
#define DrawPicture  gxCanvasBlitWhole
    SetTextStyle(canvasState);
    DrawPicture(*(s32 *)((u8 *)widget + 0x244), *(s32 *)((u8 *)widget + 4), *(s32 *)((u8 *)widget + 8));
#undef DrawPicture
#undef SetTextStyle
}

/* Initializes a UI panel with textures based on mode. */
/* Initialize a UI panel widget: construct its base, install the panel vtable, load two textures by mode, position/size it via the virtual set and edge helpers, then store the value and mode fields. */ extern "C" void *initPanelWidget(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    struct Dispatch {
        virtual void method0();
        virtual void method1();
        virtual void method2();
        virtual void method3();
        virtual void method4();
        virtual void set(s32 x, s32 y);
    };
    u8 *p = (u8 *)arg0;
    char *strBase = sWidgetNotifyOldDataTag;
    s32 value = arg5;
    s32 mode = arg6;
    constructUiWidgetBase(arg0, arg1, arg2, arg1 + arg3, arg2 + arg4, 0);
    *(void **)p = lbl_8033E770;
    if (mode == 0) {
        *(s32 *)(p + 0x248) = ((s32 (*)(void *))gxGetImageArt)(strBase + 0x150);
        *(s32 *)(p + 0x24C) = ((s32 (*)(void *))gxGetImageArt)(strBase + 0x15C);
    } else {
        *(s32 *)(p + 0x248) = ((s32 (*)(void *))gxGetImageArt)(strBase + 0x168);
        *(s32 *)(p + 0x24C) = ((s32 (*)(void *))gxGetImageArt)(strBase + 0x174);
    }
    ((Dispatch *)arg0)->set(*(s32 *)(p + 4), *(s32 *)(p + 8));
    if (mode == 0) {
        setWidgetEdges(arg0, gxGetImageWidth(*(s32 *)(p + 0x248)),
                    *(s32 *)(p + 0x10) - *(s32 *)(p + 8));
    } else {
        s32 width = gxGetImageHeight(*(s32 *)(p + 0x248));
        s32 height = ((Vf78 *)arg0)->get();
        setWidgetEdges(arg0, height, width);
    }
    *(s32 *)(p + 0x244) = value;
    *(s32 *)(p + 0x254) = mode;
    addWidgetNotifyData(arg0, 0, (void *)value, 0xC);
    *(u8 *)(p + 0x250) = 0;
    return arg0;
}

/* Scroll bar drag: if pos is on the thumb, remember the grab offset; otherwise
 * page the child's scroll position (+8, clamped to [0, total - visible]) toward pos.
 * Returns 1 when it paged. */
static inline BOOL ScrollBarDrag(s32 *child, f32 scale, s32 base, s32 pos, s32 *grab) {
    s32 begin = base + (s32)(scale * (f32)child[2]) + 5;
    s32 end = base + (s32)(scale * (f32)(child[2] + child[1])) - 5;
    s32 size;
    s32 limit;

    if (pos >= begin && pos <= end) {
        *grab = (s32)(scale * (f32)child[2]) - pos;
        return FALSE;
    }
    if (pos < begin) {
        size = (s32)((f32)child[2] - (oneScalar / scale) * (f32)((end - begin) + 5));
    } else {
        size = (s32)((oneScalar / scale) * (f32)((end - begin) + 5) + (f32)child[2]);
    }
    child[2] = size;
    limit = child[0] - child[1];
    if (size > limit) {
        child[2] = limit;
    }
    if (child[2] < 0) {
        child[2] = 0;
    }
    return TRUE;
}

#pragma scheduling invalid_target
extern "C" void scrollBarOnPress(void *scrollBar, s32 mouseX, s32 mouseY) {
    /* On a scroll-bar press: if the pointer lands on the thumb, remember the grab
       offset (so dragging can track the pointer); if it lands on the track, page
       the scroll position toward the pointer and clamp it, clearing the drag flag. */
    class Vf78Arg {
    public:
        virtual void a0() = 0; virtual void a1() = 0; virtual void a2() = 0; virtual void a3() = 0;
        virtual void a4() = 0; virtual void a5() = 0; virtual void a6() = 0; virtual void a7() = 0;
        virtual void a8() = 0; virtual void a9() = 0; virtual void a10() = 0; virtual void a11() = 0;
        virtual void a12() = 0; virtual void a13() = 0; virtual void a14() = 0; virtual void a15() = 0;
        virtual void a16() = 0; virtual void a17() = 0; virtual void a18() = 0; virtual void a19() = 0;
        virtual void a20() = 0; virtual void a21() = 0; virtual void a22() = 0; virtual void a23() = 0;
        virtual void a24() = 0; virtual void a25() = 0; virtual void a26() = 0; virtual void a27() = 0;
        virtual s32 get(void *) = 0;
    };
    u8 *bar = (u8 *)scrollBar;
    s32 *state;
    f32 scale;
    f32 pageFactor;
    f32 pageDelta;
    s32 thumbStart;
    s32 thumbEnd;
    s32 candidateOffset;
    s32 maxScroll;

    *(s8 *)(bar + 0x250) = 1;
    if (*(s32 *)(bar + 0x254) == 0) {
        state = *(s32 **)(bar + 0x244);
        scale = (f32)(*(s32 *)(bar + 0x10) - *(s32 *)(bar + 8)) / (f32)state[0];
        thumbStart = *(s32 *)(bar + 8) + (s32)(scale * (f32)state[2]) + 5;
        thumbEnd = *(s32 *)(bar + 8) + (s32)(scale * (f32)(state[2] + state[1])) - 5;
        if (mouseY >= thumbStart && mouseY <= thumbEnd) {
            *(s32 *)(bar + 0x25C) = (s32)(scale * (f32)state[2]) - mouseY;
            return;
        }
        if (mouseY < thumbStart) {
            candidateOffset = (s32)((f32)state[2] - (oneScalar / scale) * (f32)((thumbEnd - thumbStart) + 5));
            state[2] = candidateOffset;
            maxScroll = state[0] - state[1];
            if (candidateOffset > maxScroll) {
                state[2] = maxScroll;
            }
            if (state[2] < 0) {
                state[2] = 0;
            }
        } else {
            pageFactor = oneScalar / scale;
            pageDelta = pageFactor * (f32)((thumbEnd - thumbStart) + 5);
            candidateOffset = (s32)(pageDelta + (f32)state[2]);
            state[2] = candidateOffset;
            maxScroll = state[0] - state[1];
            if (candidateOffset > maxScroll) {
                state[2] = maxScroll;
            }
            if (state[2] < 0) {
                state[2] = 0;
            }
        }
        *(s8 *)(bar + 0x250) = 0;
        return;
    }
    {
        s32 total = **(s32 **)(bar + 0x244);
        scale = (f32)((Vf78Arg *)scrollBar)->get(*(void **)(bar + 0x244)) / (f32)total;
        state = *(s32 * volatile *)(bar + 0x244);
        thumbStart = *(s32 *)(bar + 4) + (s32)(scale * (f32)state[2]) + 5;
        thumbEnd = *(s32 *)(bar + 4) + (s32)(scale * (f32)(state[2] + state[1])) - 5;
        if (mouseX >= thumbStart && mouseX <= thumbEnd) {
            *(s32 *)(bar + 0x258) = (s32)(scale * (f32)state[2]) - mouseX;
            return;
        }
        if (mouseX < thumbStart) {
            candidateOffset = (s32)((f32)state[2] - (oneScalar / scale) * (f32)((thumbEnd - thumbStart) + 5));
            state[2] = candidateOffset;
            maxScroll = state[0] - state[1];
            if (candidateOffset > maxScroll) {
                state[2] = maxScroll;
            }
            if (state[2] < 0) {
                state[2] = 0;
            }
        } else {
            pageFactor = oneScalar / scale;
            pageDelta = pageFactor * (f32)((thumbEnd - thumbStart) + 5);
            candidateOffset = (s32)(pageDelta + (f32)state[2]);
            state[2] = candidateOffset;
            maxScroll = state[0] - state[1];
            if (candidateOffset > maxScroll) {
                state[2] = maxScroll;
            }
            if (state[2] < 0) {
                state[2] = 0;
            }
        }
        *(s8 *)(bar + 0x250) = 0;
    }
}
/* While dragging a scroll bar, map the pointer position along the track to a content offset and clamp it to [0, total - page size]. */ extern "C" void updateScrollBarDrag(void *scrollBar, s32 pointerX, s32 pointerY) {
    /* While dragging a scroll bar, turn the pointer position into a content
     * offset using the track length and clamp it to [0, total - page size]. */
    void *scrollData;
    s32 contentOffset;
    if (*(u8 *)((u8 *)scrollBar + 0x250) == 0) return;
    if (*(s32 *)((u8 *)scrollBar + 0x254) == 0) {
        scrollData = *(void **)((u8 *)scrollBar + 0x244);
        contentOffset = (s32)(((f32)*(s32 *)scrollData / (f32)(*(s32 *)((u8 *)scrollBar + 0x10) - *(s32 *)((u8 *)scrollBar + 8))) * (f32)(pointerY + *(s32 *)((u8 *)scrollBar + 0x25C)));
        *(s32 *)((u8 *)scrollData + 8) = contentOffset;
        if (contentOffset > *(s32 *)scrollData - *(s32 *)((u8 *)scrollData + 4)) *(s32 *)((u8 *)scrollData + 8) = *(s32 *)scrollData - *(s32 *)((u8 *)scrollData + 4);
        if (*(s32 *)((u8 *)scrollData + 8) < 0) *(s32 *)((u8 *)scrollData + 8) = 0;
    } else {
        s32 totalSize = *(s32 *)(*(void **)((u8 *)scrollBar + 0x244));
        f32 unitsPerPixel = (f32)totalSize / (f32)((Vf78 *)scrollBar)->get();
        contentOffset = (s32)(unitsPerPixel * (f32)(pointerX + *(s32 *)((u8 *)scrollBar + 0x258)));
        scrollData = *(void **)((u8 *)scrollBar + 0x244);
        *(s32 *)((u8 *)scrollData + 8) = contentOffset;
        if (contentOffset > *(s32 *)scrollData - *(s32 *)((u8 *)scrollData + 4)) *(s32 *)((u8 *)scrollData + 8) = *(s32 *)scrollData - *(s32 *)((u8 *)scrollData + 4);
        if (*(s32 *)((u8 *)scrollData + 8) < 0) *(s32 *)((u8 *)scrollData + 8) = 0;
    }
}

extern "C" void endScrollBarDrag(void *scrollBar) {
    /* End a scroll-bar drag: clear the "dragging" flag that updateScrollBarDrag checks. */
    *(u8 *)((u8 *)scrollBar + 0x250) = 0;
}

extern "C" void clipImageHalvesVertical(s32, s32, s32, s32, s32, s32);
extern "C" s32 lbl_8055FBE0;
extern "C" s32 lbl_8055FBFC;
#pragma push
#pragma processor 750
#pragma opt_propagation off
extern "C" void fn_80221544(void *arg0, s32 arg1) {
    struct Child { s32 base; s32 length; s32 offset; };
    struct Object {
        u8 pad0[4]; s32 x; s32 y; u8 padC[4]; s32 end;
        u8 pad14[0x230]; Child *child; s32 texture; s32 overlay; s32 state; s32 flag;
    };
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    s32 color;
    Child *child;
    s32 childBase;
    Object *self = (Object *)arg0;
    gxCanvasSwitch(arg1);
    if (self->flag == 0) {
        clipImageHalvesVertical(arg1, self->texture, self->x, self->y,
                    self->end - self->y, 0);
    } else {
        s32 y = self->y;
        s32 x = self->x;
        s32 result = ((Vf78 *)arg0)->get();
        clipImageHalvesHorizontal(arg1, self->texture, x, y, result, 0);
    }
    child = self->child;
    childBase = child->base;
    if (child->length < childBase) {
        if (self->flag == 0) {
            s32 x = self->x;
            left = x + 1;
            f32 scale = (f32)(self->end - self->y) / (f32)childBase;
            s32 scroll = ((Vf78 *)arg0)->get();
            right = x + scroll - 1;
            top = self->y + (s32)(scale * (f32)self->child->offset) + 5;
            bottom = self->y + (s32)(scale * (f32)(self->child->offset + self->child->length)) - 5;
            if (bottom - 1 > top + 1 && right - 1 > left + 1) {
                if (self->overlay != 0) {
                    s32 diff = gxGetImageWidth(self->texture) - gxGetImageWidth(self->overlay);
                    clipImageHalvesVertical(arg1, self->overlay, left + diff / 2,
                                top, bottom - top, 0);
                } else {
                    gxCanvasFillRect(left, top, right, bottom, gxDefaultFillColor);
                    color = lbl_8055FBE0;
                    gxCanvasFillRect(left, bottom - 1, right, bottom, color);
                    gxCanvasFillRect(right - 1, top, right, bottom, color);
                    color = lbl_8055FBFC;
                    gxCanvasFillRect(left, top, right, top + 1, color);
                    gxCanvasFillRect(left, top, left + 1, bottom, color);
                }
            }
        } else {
            s32 scroll = ((Vf78 *)arg0)->get();
            f32 scale = (f32)scroll / (f32)childBase;
            bottom = self->end - 1;
            top = self->y + 1;
            left = self->x + (s32)(scale * (f32)self->child->offset) + 5;
            right = self->x + (s32)(scale * (f32)(self->child->offset + self->child->length)) - 5;
            if (right - 1 > left + 1 && bottom - 1 > top + 1) {
                if (self->overlay != 0) {
                    s32 diff = gxGetImageHeight(self->texture) - gxGetImageHeight(self->overlay);
                    clipImageHalvesHorizontal(arg1, self->overlay, left, top + diff / 2,
                                right - left, 0);
                } else {
                    gxCanvasFillRect(left, top, right, bottom, gxDefaultFillColor);
                    color = lbl_8055FBE0;
                    gxCanvasFillRect(left, bottom - 1, right, bottom, color);
                    gxCanvasFillRect(right - 1, top, right, bottom, color);
                    color = lbl_8055FBFC;
                    gxCanvasFillRect(left, top, right, top + 1, color);
                    gxCanvasFillRect(left, top, left + 1, bottom, color);
                }
            }
        }
    }
}

extern "C" char lbl_8033D9F8[];
struct Fn80221970Child { s32 base; s32 length; s32 offset; };
struct Fn80221970Object {
    u8 pad0[4]; s32 x; s32 y; u8 padC[4]; s32 end;
    u8 pad14[0x230]; Fn80221970Child *child; s32 texture; s32 overlay; s32 state; s32 flag;
};
#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
extern "C" void fn_80221970(void *arg0) {
    struct Child { s32 base; s32 length; s32 offset; };
    struct Object {
        u8 pad0[4]; s32 x; s32 y; u8 padC[4]; s32 end;
        u8 pad14[0x230]; Child *child; s32 texture; s32 overlay; s32 state; s32 flag;
    };
    Object *self = (Object *)arg0;
    Child *child;
    s32 base;
    unsigned int x;
    s32 left;
    s32 color;
    s32 right;
    s32 y0;
    s32 diff;
    s32 y1;
    s32 scroll;
    s32 bottom;
    
    f32 scale;
f32 __repair_scale_1;
    f32 spC;
    f32 sp8;
    s32 temp;

    spC = (f32)(self->x - screenWidthPx / 2);
    sp8 = (f32)(screenHeightPx / 2 - self->y);
    gxDrawPicture(self->texture, 0, spC, sp8, zeroScalar,
                (f32)((Vf78 *)arg0)->get(), (f32)(self->end - self->y));
    child = self->child;
    base = child->base;
    if (child->length < base) {
        if (self->flag == 0) {
            x = self->x;
            left = (self->x) + 1;
            scale = (f32)(self->end - self->y) / (f32)base;
            scroll = ((Vf78 *)arg0)->get();
            right = x + scroll - 1;
            child = self->child;
            y0 = self->y + (s32)(scale * (f32)child->offset) + 5;
            temp = child->length;
            y1 = self->y + (s32)(scale * (f32)((temp + child->offset))) - 5;
            if (y1 - 1 > y0 + 1 && right - 1 > left + 1) {
                if (self->overlay != 0) {
                    diff = gxGetImageWidth(self->texture) - gxGetImageWidth(self->overlay);
                    screenToCentered(&spC, &sp8, left + diff / 2, y0);
                    gxDrawPicture(self->overlay, 0, spC, sp8, zeroScalar,
                                (f32)gxGetImageWidth(self->overlay), (f32)(y1 - y0));
                } else {
                    Abend_Log(lbl_8033D9F8);
                    gxCanvasFillRect(left, y0, right, y1, gxDefaultFillColor);
                    color = lbl_8055FBE0;
                    gxCanvasFillRect(left, y1 - 1, right, y1, color);
                    gxCanvasFillRect(right - 1, y0, right, y1, color);
                    color = lbl_8055FBFC;
                    gxCanvasFillRect(left, y0, right, y0 + 1, color);
                    gxCanvasFillRect(left, y0, left + 1, y1, color);
                }
            }
        } else {
            scroll = ((Vf78 *)arg0)->get();
            child = self->child;
            __repair_scale_1 = (f32)scroll / (f32)base;
            scroll = self->y + 1;
            bottom = self->end - 1;
            left = self->x + (s32)(__repair_scale_1 * (f32)child->offset) + 5;
            right = self->x + (s32)(__repair_scale_1 * (f32)(child->offset + child->length)) - 5;
            if (right - 1 > left + 1 && bottom - 1 > scroll + 1) {
                if (self->overlay != 0) {
                    diff = gxGetImageHeight(self->texture) - gxGetImageHeight(self->overlay);
                    screenToCentered(&spC, &sp8, left, scroll + diff / 2);
                    gxDrawPicture(self->overlay, 0, spC, sp8, zeroScalar,
                                (f32)(right - left), (f32)gxGetImageHeight(self->overlay));
                } else {
                    Abend_Log(lbl_8033D9F8);
                    gxCanvasFillRect(left, scroll, right, bottom, gxDefaultFillColor);
                    color = lbl_8055FBE0;
                    gxCanvasFillRect(left, bottom - 1, right, bottom, color);
                    gxCanvasFillRect(right - 1, scroll, right, bottom, color);
                    color = lbl_8055FBFC;
                    gxCanvasFillRect(left, scroll, right, scroll + 1, color);
                    gxCanvasFillRect(left, scroll, left + 1, bottom, color);
                }
            }
        }
    }
}
#pragma pop

#pragma pop
/**
 * Marks the child widget held at parent+0x14 as needing a redraw, but only
 * if it is currently active (flag at +0x1A); the dirty flag is at +0x234.
 */
extern "C" void markChildWidgetDirty(void *parent) {
    void *child = *(void **)((u8 *)parent + 0x14);
    if (child != 0 && *(u8 *)((u8 *)child + 0x1A) != 0)
        *(u8 *)((u8 *)child + 0x234) = 1;
}

#pragma dont_inline on
/**
 * Registers one tracked field with the field-list manager held at `panel`+0x14:
 * forwards the field id, a pointer to its value and that value's byte size,
 * which the manager copies and records for change notification.
 */
/* Registers one tracked field (id, value pointer, byte size) with the field-list manager at panel+0x14. */ extern "C" void registerPanelField(void *panel, s32 fieldId, void *value, s32 size) {
    addWidgetNotifyData(*(void **)((u8 *)panel + 0x14), fieldId, value, size);
}
#pragma dont_inline reset
extern "C" char sGetGroupNotFoundMsg[];
#pragma push
#pragma scheduling 603
/* Return the index of the single set bit in the control's widget group mask, panicking if none matches. */ extern "C" s32 getUiCustomControlGroup(void *control) {
    extern char sGetGroupNotFoundMsg[];
    void *widget = *(void**)((u8*)control + 0x14);
    u32 mask = *(u32*)((u8*)widget + 0x238);
    for (s32 bit = 0; bit < 32; bit++) {
        if (mask == (1u << bit)) {
            return bit;
        }
    }
    Abend_Panic(sGetGroupNotFoundMsg, mask);
    return 0;
}
#pragma pop
/* Callback thunk: ignore the context and request a fade with the given result code. */ extern "C" void requestFadeResult(void *ctx, s32 fadeResult) {
    /* Callback thunk: ignore the context and request a fade with the given result. */
    requestFade((void *)fadeResult);
}

extern "C" s32 lbl_8055FBE4;
extern "C" void drawCanvasText(s32, s32, const char *, s32);
#pragma push
#pragma scheduling invalid_target
extern "C" void fn_80221F9C(s32 temp_r23, s32 arg1) {
    s32 var_r31;
    s32 temp_r30;
    s32 temp_r29;
    s32 temp_r28;
    long var_r27;
    s32 var_r20;
    s32 var_r25;
    unsigned int var_r26;
    void *arg0;
    s32 var_r22;
    void *temp_r21;
    s32 temp_r18;
    s32 var_r24;
    s32 temp_r20;
    unsigned int var_r18;
    register s32 *items;
    arg0 = (void *)(s32)temp_r23;
    gxCanvasSwitch(arg1);
    temp_r18 = *(s32 *)((u8 *)arg0 + 4);
    temp_r20 = *(s32 *)((u8 *)arg0 + 8);
    var_r18 = ((VfObj *)arg0)->vf28();
    gxCanvasFillRect(temp_r18, temp_r20, temp_r18 + var_r18, temp_r20 + 0xA, lbl_8055FBE4);
    var_r24 = *(s32 *)((u8 *)arg0 + 4);
    var_r22 = 0;
    temp_r23 = *(s32 *)((u8 *)arg0 + 8);
    var_r31 = 0;
    temp_r30 = gTextColorShadow;
    temp_r29 = lbl_8055FBFC;
    temp_r28 = lbl_8055FBF8;
    goto outer_check;
outer_body:
    temp_r21 = *(void **)((u8 *)items + var_r31);
    drawCanvasText(var_r24 + 2, temp_r23 + 2, (const char *)((u8 *)items + var_r31 + 4), temp_r30);
    if (var_r22 == *(s32 *)((u8 *)arg0 + 0x24C)) {
        temp_r20 = *(s32 *)((u8 *)temp_r21 + 8);
        gxCanvasFillRect(var_r24, temp_r23 + 0xA, var_r24 + 0x32, (temp_r20 + 1) * 0xA + temp_r23, temp_r29);
        var_r26 = temp_r23 + 0xB;
        var_r25 = temp_r23 + 0xC;
        var_r20 = 0;
        var_r27 = 0;
        while (var_r20 < *(s32 *)((u8 *)temp_r21 + 8)) {
            if (var_r20 == *(s32 *)((u8 *)arg0 + 0x250))
                gxCanvasFillRect(var_r24 + 1, var_r26, var_r24 + 0x31, var_r27 + temp_r23 + 0x13, temp_r30);
            temp_r18 = temp_r30;
            if (var_r20 == *(s32 *)((u8 *)arg0 + 0x250))
                temp_r18 = temp_r28;
            drawCanvasText(var_r24 + 2, var_r25, (const char *)((s32 (*)(s32 *, s32))gridMenuEntryAt)((s32 *)temp_r21, var_r20), temp_r18);
            var_r27 += 0xA;
            var_r26 += 0xA;
            var_r25 += 0xA;
            var_r20 += 1;
        }
    }
    var_r24 += 0x32;
    var_r31 += 0x24;
    var_r22++;
outer_check:
    items = *(s32 **)((u8 *)arg0 + 0x244);
    if (var_r22 < items[0x120 / 4])
        goto outer_body;
}
#pragma scheduling on
#pragma pop
/* Mark the widget update pending (+0x248), run its refresh virtual, and flag it dirty (+0x234) when visible (+0x1A). */ extern "C" void requestWidgetUpdate(void *widget) {
    /* Marks selection pending, refreshes, and flags redraw when active. */
    *(u8 *)((u8 *)widget + 0x248) = 1;
    ((VfObj *)widget)->vf17();
    if (*(u8 *)((u8 *)widget + 0x1A) != 0)
        *(u8 *)((u8 *)widget + 0x234) = 1;
}

extern "C" void confirmGridMenuSelection(void *widget) {
    /* Confirms the pending grid-menu selection (column at +0x24C, row at +0x250):
       looks up the entry in the selected column, runs its optional callback (+0x24)
       with the entry's target (+0x20) and requests a fade unless the callback vetoes;
       then clears both indices and marks the widget dirty (+0x234) if it is active (+0x1A). */
    s32 rowIndex;
    s32 columnIndex;
    void *entry;
    s32 (*callback)(void *);
    ((VfObj *)widget)->vf17();
    columnIndex = *(s32 *)((u8 *)widget + 0x24C);
    *(u8 *)((u8 *)widget + 0x248) = 0;
    if (columnIndex < 0)
        goto done;
    rowIndex = *(s32 *)((u8 *)widget + 0x250);
    if (rowIndex < 0)
        goto done;
    entry = ((void *(*)(void *, s32))gridMenuEntryAt)(*(void **)(*(s32 *)((u8 *)widget + 0x244) + columnIndex * 0x24), rowIndex);
    callback = *(s32 (**)(void *))((u8 *)entry + 0x24);
    if (callback == 0 || callback(*(void **)((u8 *)entry + 0x20)) != 0)
        requestFade(*(void **)((u8 *)entry + 0x20));
done:
    *(s32 *)((u8 *)widget + 0x24C) = -1;
    *(s32 *)((u8 *)widget + 0x250) = -1;
    if (*(u8 *)((u8 *)widget + 0x1A) != 0)
        *(u8 *)((u8 *)widget + 0x234) = 1;
}

extern "C" void updateGridMenuSelection(void *widget, s32 pointerX, s32 pointerY) {
    /* Hit-test the grid menu at pointer (x,y): above the rows set the selected column (+0x24C), otherwise set the selected row (+0x250) within the current column's 50px band. */
    s32 left, columnIndex, top, columnCount, rowIndex, hitColumn;
    s32 *state = (s32 *)widget;
    s32 *columns;
    s32 *columnEntry;
    if (*((u8 *)widget + 0x248) == 0) return;
    columns = *(s32 **)((u8 *)widget + 0x244);
    columnIndex = state[0x24C / 4];
    columnCount = columns[0x120 / 4];
    if (columnIndex >= columnCount) state[0x24C / 4] = -1;
    top = state[2];
    if (pointerY < top + 10) {
        left = state[1];
        hitColumn = (pointerX - left) / 50;
        if (hitColumn < 0) return;
        columns = *(s32 **)((u8 *)widget + 0x244);
        if (hitColumn >= columns[0x120 / 4]) return;
        state[0x24C / 4] = hitColumn;
        state[0x250 / 4] = -1;
        return;
    }
    columnIndex = state[0x24C / 4];
    if (columnIndex < 0) return;
    left = state[1];
    s32 colLeft = columnIndex * 50;
    colLeft += left;
    if (pointerX < colLeft) goto fail_x;
    s32 colRight = (columnIndex + 1) * 50;
    colRight += left;
    if (pointerX > colRight) goto fail_x;
    s32 deltaY = pointerY - top;
    columns = *(s32 **)((u8 *)widget + 0x244);
    columnEntry = *(s32 **)((u8 *)columns + columnIndex * 0x24);
    rowIndex = (deltaY - 10) / 10;
    if (rowIndex < 0) goto fail_row;
    if (rowIndex >= columnEntry[2]) goto fail_row;
    state[0x250 / 4] = rowIndex;
    return;
fail_row:
    state[0x250 / 4] = -1;
    return;
fail_x:
    state[0x250 / 4] = -1;
}

#pragma diag_default 1735
extern "C" void addWidgetNotifyData(void *arg0, s32 arg1, void *arg2, s32 arg3);
#pragma push
#pragma use_lmw_stmw off
/* Construct a UI widget: lay out its box from (x, y) and (width, height), install
 * the widget vtable, store its position/id/drawer fields and run its Init method. */
extern "C" void *constructWidget(void *self, s32 x, s32 y, s32 flags, s32 width, s32 height, s32 drawer) {
    struct Dummy {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual void v21();
        virtual void v22();
        virtual void v23();
        virtual void v24();
        virtual void v25();
        virtual void v26();
        virtual void v27();
        virtual void v28();
        virtual void v29();
        virtual void v30();
        virtual void Init();
    };
    constructUiWidgetBase(self, x, y, x + width, y + height, flags);
    *(s32 *)((u8 *)self + 0x248) = x;
    *(void **)self = lbl_8033F90C;
    *(s32 *)((u8 *)self + 0x24C) = y;
    *(s32 *)((u8 *)self + 0x250) = flags;
    *(s32 *)((u8 *)self + 0x244) = drawer;
    ((Dummy *)self)->Init();
    return self;
}
#pragma pop

#pragma scheduling invalid_target
/* Grid-menu widget destructor (its vtable is lbl_8033F90C, built by constructWidget):
 * reinstall the vtable, destroy the owned column list at +0x244, run the UI
 * widget base destructor and free the object when the delete flag is positive. */
extern "C" RET_802223C4 destroyGridMenuWidget(void *self, s32 shouldDelete) {
    s32 columnList;
    if (self != 0) {
        columnList = *(s32 *)((u8 *)self + 0x244);
        *(void **)self = lbl_8033F90C;
        if (columnList != 0) {
            /* Vtable slot 0 of the column list with delete flag 1: release it. */
            struct ColumnList { virtual void destroyDeleting(s32); };
            ((ColumnList *)columnList)->destroyDeleting(1);
        }
        destroyWidgetBase(self, 0); /* the UI widget base destructor (Widget_dtor) */
        if (shouldDelete > 0) {
            fn_80128668(self); /* Mem_freeObject: free through the ring heap */
        }
    }
    return (RET_802223C4)self;
}
#pragma scheduling on
/* Set this VfWidget's dirty flag (+0x234) when its layout option (+0x1A) is set */ extern "C" void requestVfWidgetRedraw(void *widget) {
    /* Mark this VfWidget dirty (+0x234) when its layout option (+0x1A) is set. */
    if (*(u8 *)((char *)widget + 0x1A) != 0) {
        *(u8 *)((char *)widget + 0x234) = 1;
    }
}

/* Grid-menu widget move handler (grid-menu vtable slot +0x1C): reposition via the
 * base moveWidgetTo, then remember the new origin at +0x248/+0x24C. */
extern "C" void moveGridMenuWidget(void *widget, s32 x, s32 y) {
    moveWidgetTo(widget, x, y);
    *(s32 *)((u8 *)widget + 0x248) = x;
    *(s32 *)((u8 *)widget + 0x24C) = y;
}

/* Constructs a derived UI widget: initializes the base widget via constructWidget with position (x, y), size (width, height), and id, installs vtable derivedWidgetVtable, and initializes derived fields at +0x254..+0x25C. */
/* Construct a derived UI widget: initialize the base via constructWidget, install derivedWidgetVtable, store the extra fields at +0x254..+0x25C and clear the two bytes below them. */ extern "C" void *constructDerivedWidget(void *self, s32 value25C, s32 x, s32 y,
                             s32 width, s32 height, s32 id, s32 value258,
                             u8 flag256, u8 flag257) {
    constructWidget(self, x, y, 0, width, height, id);
    *(void **)self = derivedWidgetVtable;
    *(s32 *)((u8 *)self + 0x25C) = value25C;
    *(s32 *)((u8 *)self + 0x258) = value258;
    *(u8 *)((u8 *)self + 0x256) = flag256;
    *(u8 *)((u8 *)self + 0x257) = flag257;
    *(u8 *)((u8 *)self + 0x255) = 0;
    *(u8 *)((u8 *)self + 0x254) = 0;
    return self;
}
#pragma scheduling invalid_target
extern "C" void releaseFontBlock(void*);
extern "C" s32 gTextItemVTable[];
extern "C" s32 loadFontTexture(s32);
#pragma scheduling invalid_target
/* Constructs a gText display item: loads the font file named by fontName through
 * the gText loader, remembers the string to draw with it, and installs the text
 * item's vtable (draw drawGTextItem, measure measureTextItemBounds, dtor __dt__14CollisionSpaceFv_80222584). */
extern "C" void *constructGTextItem(void *self, const char *fontName, const char *text) {
    struct GTextItem {
        void *vtable;      /* 0x0 */
        void *font;        /* 0x4: the loaded gText font block */
        const char *text;  /* 0x8: the string to draw */
    };

    ((GTextItem *)self)->vtable = &gTextItemVTable;
    ((GTextItem *)self)->font = (void *)loadFontTexture((s32)fontName);
    ((GTextItem *)self)->text = text;
    return self;
}
#pragma scheduling invalid_target
#pragma scheduling invalid_target
/* Destructor for CollisionSpace: restores its vtable, releases the owned
 * resource at offset +4, and deletes the object when shouldDelete > 0. */
extern "C" void* __dt__14CollisionSpaceFv_80222584(void* self, s32 shouldDelete) {
    if (self != 0) {
        *(void**)self = &gTextItemVTable;
        releaseFontBlock(((void**)self)[1]);
        if (shouldDelete > 0) {
            ((s32 (*)(void*))fn_80128668)(self);
        }
    }
    return self;
}
extern "C" void drawTextFormatted(s32, s32, s32, const char *, f32, f32, f32, ...);
extern "C" char sGTextFormat[4];
/* gText item draw method: draw item->text with item->font at the screen-centered position of the grid coordinates. */ extern "C" void drawGTextItem(void *item, s32 gridX, s32 gridY) {
    /* Convert grid coordinates to world position and draw the object's text at offset +4 with format "%s". */
    f32 worldX;
    f32 worldY;

    screenToCentered(&worldX, &worldY, gridX, gridY);
    f32 z = zeroScalar;
    drawTextFormatted(*(s32 *)((u8 *)item + 4), -1, 9, sGTextFormat, worldX, worldY, z,
                *(s32 *)((u8 *)item + 8));
}

extern "C" void measureTextItemBounds(void *item, s32 gridX, s32 gridY, s32 *outLeft, s32 *outTop, s32 *outRight, s32 *outBottom) {
    /* gText item measure method: report the item's screen bounds.  The grid
     * position is the left/top corner; the right edge adds the string's measured
     * width and the bottom edge the font's glyph height, both to the left corner
     * (that is what the game does). */
    struct GTextItem {
        void *vtable;  /* 0x0 */
        void *font;    /* 0x4: the loaded gText font block */
        s32 text;      /* 0x8: the string to measure */
    };
    GTextItem *gtext = (GTextItem *)item;
    f32 textScale = 1.0f;
    *outLeft = gridX;
    *outTop = gridY;
    s32 textWidth = (s32)getTextWidth((s32)gtext->font, gtext->text, textScale);
    *outRight = gridX + textWidth;
    *outBottom = gridX + fontGlyphHeight(gtext->font);
}
#pragma scheduling on
/* Construct the '.img' picture object: install the pictureObjectVTable vtable and store the art set loaded by resource name. */ extern "C" void *constructPictureObject(void *obj, s32 resourceName) {
    /* RealName: InitWithVTableAndResource_802226D4. Initialize object with vtable pictureObjectVTable and store resource loaded from resourceId. */
    extern char pictureObjectVTable[];
    extern s32 ArtSetGet(s32);
    *(volatile char **)obj = pictureObjectVTable;
    *(s32 *)((u8 *)obj + 4) = ArtSetGet(resourceName);
    return obj;
}

void releaseArtSet(int);
extern "C" char pictureObjectVTable[];
/* Destructor-like cleanup: saves the owned resource handle at +4, resets the
 * vtable to pictureObjectVTable, releases the previous handle via releaseArtSet if set,
 * and optionally frees the object when deleting > 0. */
/* Picture-object destructor: reset the vtable to pictureObjectVTable, release the owned art set, and free the object when deleting > 0. */ extern "C" void *destroyPictureObject(void *object, s32 deleting) {
    s32 ownedHandle;
    if (object != 0) {
        ownedHandle = *(s32 *)((char *)object + 4);
        *(char **)object = pictureObjectVTable;
        if (ownedHandle != 0) releaseArtSet(ownedHandle);
        if (deleting > 0) ((s32 (*)(void *))fn_80128668)(object);
    }
    return object;
}

#pragma push
#pragma processor 750
/* If the object has an associated art-set handle, convert the screen position to centered coords and draw the picture with a zero scale. */ extern "C" void drawPictureObject(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    /* If the object has an associated handle, convert (arg1,arg2) and forward the result with a constant scale. */
    f32 outX;
    f32 outY;

    if (*(s32 *)((u8 *)arg0 + 4) != 0) {
        f32 scale = zeroScalar;
        screenToCentered(&outX, &outY, arg1, arg2);
        drawPicture(*(s32 *)((u8 *)arg0 + 4), arg4, outX, outY, scale);
    }
}
#pragma pop
/* Measure a picture object's bounds: origin (x,y), extent via getPictureWidth/Height (or a 10x10 fallback when the handle is null); note the original adds the height to x, not y, for outBottom. */ extern "C" void measurePictureBounds(void *object, s32 x, s32 y, s32 *outX, s32 *outY, s32 *outRight, s32 *outBottom) {
    /* Compute bounds for a resource: returns (x,y) and (x+width, x+height); uses 10x10 when the handle is null. */
    *outX = x;
    *outY = y;
    s32 pictureHandle = *(s32 *)((u8 *)object + 4);
    if (pictureHandle == 0) {
        *outRight = x + 10;
        *outBottom = y + 10;
    } else {
        *outRight = x + (s32)getPictureWidth(pictureHandle, 0);
        *outBottom = x + (s32)getPictureHeight(*(s32 *)((u8 *)object + 4), 0);
    }
}
#pragma pop
/* CollisionSpace constructor (image flavor): install the vtable, load the image art
    * by name via gxGetImageArt, and store width/height as floats -- the given size when
 * both are positive, otherwise the art's own dimensions. Paired with
 * __dt__14CollisionSpaceFv_80222998, which restores the same vtable. */
extern "C" void *constructCollisionSpace(void *space, s32 name, s32 width, s32 height) {
    typedef s32 (*CreateFn)(s32);
    *(void **)space = lbl_8033F998;
    *(s32 *)((u8 *)space + 4) = ((CreateFn)gxGetImageArt)(name);
    if (width > 0 && height > 0) {
        *(f32 *)((u8 *)space + 8) = (f32)width;
        *(f32 *)((u8 *)space + 0xC) = (f32)height;
    } else {
        *(f32 *)((u8 *)space + 8) = (f32)gxGetImageWidth(*(s32 *)((u8 *)space + 4));
        *(f32 *)((u8 *)space + 0xC) = (f32)gxGetImageHeight(*(s32 *)((u8 *)space + 4));
    }
    return space;
}

extern "C" int lbl_8033F998[];
/* CollisionSpace::~CollisionSpace (scalars deleting): restore vtable, release resource handle, and optionally delete. */
extern "C" void* __dt__14CollisionSpaceFv_80222998(void* this_, s32 flag) {
    if (this_ != 0) {
        *(void**)this_ = &lbl_8033F998;
        releaseImageArt(((void**)this_)[1]);
        if (flag > 0) {
            ((s32 (*)(void*))fn_80128668)(this_);
        }
    }
    return this_;
}

/* Query the CollisionSpace's image art (+0x4) frame count; if the art holds frames the count helper is invoked a second time and the result discarded (matching the original binary). */ extern "C" void checkCollisionSpaceImage(void *space) {
    /* Dispose of an object's art-set handle at +0x4: if it still holds pictures,
     * the picture-count helper is invoked a second time (as in the original). */
    if (gxGetImageFrameCount(*(s32 *)((u8 *)space + 4)) != 0) {
        gxGetImageFrameCount(*(s32 *)((u8 *)space + 4));
    }
}

#pragma push
#pragma processor 750
extern "C" void drawCollisionSpace(void *space, s32 x, s32 y, s32 unused, s32 frame) {
    f32 screenX;
    f32 screenY;
    register f32 z;

    /* If the space holds a non-empty image, center (x,y) on screen and draw the
     * requested frame (unless -1) at the space's float width/height. */
    if (gxGetImageFrameCount(*(s32 *)((u8 *)space + 4)) != 0) {
        z = zeroScalar;
        screenX = z;
        screenY = z;
        screenToCentered(&screenX, &screenY, x, y);
        if ((u32)(frame + 0x10000) != 0xFFFFU) {
            gxDrawPicture(*(s32 *)((u8 *)space + 4),
                        frame % gxGetImageFrameCount(*(s32 *)((u8 *)space + 4)),
                        screenX, screenY, z,
                        *(f32 *)((u8 *)space + 8),
                        *(f32 *)((u8 *)space + 0xC));
        }
    }
}
#pragma pop
extern "C" void getCollisionSpaceBounds(void *space, s32 x, s32 y, s32 *outLeft, s32 *outTop,
                                        s32 *outRight, s32 *outBottom) {
    /* CollisionSpace vtable slot 3 (the bounds query): store the box origin (x,y), then
       widen it by the space's float width (+8) and height (+0xC) into right/bottom. */
    *outLeft = x;
    *outTop = y;
    *outRight = *outLeft + (s32) *(f32 *)((u8 *)space + 8);
    *outBottom = *outTop + (s32) *(f32 *)((u8 *)space + 0xC);
}

extern "C" s32 isPointInsidePictureBounds(void *self, s32 param1, s32 param2, s32 x, s32 y) {
    struct V {
        virtual void a0();
        virtual void a1();
        virtual void a2();
        virtual void Call(s32, s32, s32*, s32*, s32*, s32*);
    };
    s32 bottom, right, top, left, result;

    /* Query the widget's bounds through vtable slot 3; hit inside [left,right) x [top,bottom). */
    ((V*)self)->Call(param1, param2, &left, &top, &right, &bottom);
    result = 0;
    if (x >= left && x < right && y >= top && y < bottom) {
        result = 1;
    }
    return result;
}

/* Query the image/resource-set handle stored at +4 of this object and return its frame count. */ extern "C" s32 getSelfImageFrameCount(void *self) {
    /* Query the image/resource-set handle stored at +4 of this object. */
    return gxGetImageFrameCount(*(s32*)((u8*)self + 4));
}

extern "C" char lbl_8033E560[];
extern "C" char lbl_8033DA60[];
extern "C" void Abend_Panic(const char *, ...);
extern f32 lbl_8056351C;
extern f64 lbl_80563520;
#pragma push
#pragma scheduling invalid_target
/* Construct the "Widget CircleList" UI resource: run the base widget constructor, install this class's vtable, load the list's font texture from the name in params, then copy the font block and metric fields into it. */ extern "C" void *constructCircleListWidget(void *widget, void *params, s32 resourceId) {
#define initBase          constructUiWidgetFromLayout
#define loadFont          loadFontTexture
#define panic             Abend_Panic
#define gCircleListVtable lbl_8033E560
#define sInvalidFontMsg   lbl_8033DA60
    /* Construct a "Widget CircleList" memory-card resource: run the base object
     * constructor, install this class's vtable, load the list's font texture from
     * the name in params, then copy the font block and metric fields into it. */
    ((void *(*)(void *, void *))initBase)(widget, params);
    *(s32 *)((u8 *)widget + 0x244) = resourceId;
    *(void **)widget = gCircleListVtable;
    s32 fontHandle = loadFont((s32)params + 0x40);
    *(s32 *)((u8 *)widget + 0x248) = fontHandle;
    if (fontHandle == 0) {
        panic(sInvalidFontMsg, (char *)params + 0x40);
    }
    *(s32 *)((u8 *)widget + 0x24C) = *(s32 *)((u8 *)params + 0xA0);
    f32 fontMetric = *(u32 *)((u8 *)params + 0x9C);
    *(f32 *)((u8 *)widget + 0x254) = 0.2094f;
    *(f32 *)((u8 *)widget + 0x250) = fontMetric;
    return widget;
#undef sInvalidFontMsg
#undef gCircleListVtable
#undef panic
#undef loadFont
#undef initBase
}
#pragma pop
extern "C" void * __dt__Q34Game10MemoryCard8ResourceFv_80222C8C(void *arg0, s32 arg1) {
    /* Deleting destructor for the object using vtable lbl_8033E560: reset the
       vtable, destroy the owned object at +0x248 (releaseFontBlock), run the base
       destructor (destroyWidgetBase), and delete if arg1 > 0. */
    if (arg0 != 0) {
        *(void **)arg0 = lbl_8033E560;
        releaseFontBlock((void *)*(s32 *)((u8 *)arg0 + 0x248));
        destroyWidgetBase(arg0, 0);
        if (arg1 > 0) fn_80128668(arg0);
    }
    return arg0;
}

#pragma push
#pragma processor 750
extern "C" char lbl_8055B8A8[4];
extern "C" void fn_80222CFC(void *arg0, s32 arg1) {
  struct TransformArgs
  {
    s32 x, y;
    f32 z;
  };
  f32 sp38[9];
  struct Scratch
  {
    char sp8[4];
    f32 spC, sp10, sp14, sp18, sp1C;
    TransformArgs sp20;
    f32 sp2C, sp30, sp34;
  } stack;
  f32 temp_f31;
  f32 temp_f30;
  f32 temp_f29;
  f32 temp_f28;
  f32 var_f28_2;
  f32 temp_f1;
  f32 temp_f0;
  f32 temp_f3;
  s32 temp_r31;
  s32 var_r30;
  void *temp_r29;
  void *temp_r28;
  char *temp_r27;
  long var_r26;
  s32 var_r21;
  void *temp_r3;
  (void)arg1;
  temp_r3 = *(void **)((u8 *)arg0 + 0x244);
  temp_r31 = *(s32 *)((u8 *)temp_r3 + 8);
  temp_f1 = ((f32 (*)(void *))getActiveTimeSeconds)(arg0);
  temp_f0 = *(f32 *)((u8 *)arg0 + 0x254);
  temp_f0 = -temp_f0;
  temp_f31 = temp_f0 * temp_f1;
  if (temp_r31 <= 0) return;
  temp_f28 = zeroScalar;
  for (var_r21 = 0; var_r21 < temp_r31; var_r21++) {
    temp_f28 += getTextWidth(*(s32 *)((u8 *)arg0 + 0x248), (s32)((char *(*)(s32, s32, s32))stringListGetEntry)( *(s32 *)((u8 *)arg0 + 0x244), var_r21, 0), oneScalar);
  }
  temp_f3 = lbl_805634D8 * *(f32 *)((u8 *)arg0 + 0x250);
  temp_f3 -= temp_f28;
  temp_f30 = temp_f3 / (f32)temp_r31;
  temp_f1 = temp_f30 * (f32)temp_r31;
  temp_f1 = temp_f28 + temp_f1;
  temp_f29 = lbl_80563528 / temp_f1;
  screenToCentered(&stack.sp10, &stack.spC, *(s32 *)((u8 *)arg0 + 4), *(s32 *)((u8 *)arg0 + 8));
  temp_r29 = (void *)getCurrentUIContext();
  temp_r28 = ((void *(*)(void *, f32))uiContextNewFromTransform)(temp_r29, *(f32 *)((u8 *)temp_r29 + 0x30));
  var_f28_2 = zeroScalar;
  var_r21 = 0;
  for (var_r30 = 0; var_r30 < temp_r31; var_r30++) {
    temp_r27 = ((char *(*)(s32, s32, s32))stringListGetEntry)( *(s32 *)((u8 *)arg0 + 0x244), var_r30, 0);
    for (var_r26 = 0; var_r26 < strlen(temp_r27); var_r26++) {
      sprintf(stack.sp8, lbl_8055B8A8, (s32)(s8)temp_r27[var_r26]);
      *(MatrixCopy_8021AA18 *)temp_r28 = *(const MatrixCopy_8021AA18 *)temp_r29;
      *(VectorCopy_8021AA18 *)((u8 *)temp_r28 + 0x24) = *(const VectorCopy_8021AA18 *)((u8 *)temp_r29 + 0x24);
      *(volatile u32 *)&stack.sp2C = var_r21;
      *(volatile u32 *)&stack.sp30 = var_r21;
      *(volatile u32 *)&stack.sp34 = var_r21;
      *(volatile f32 *)&stack.sp2C = stack.sp10;
      *(volatile f32 *)&stack.sp30 = stack.spC;
      {
        f32 *m = (f32 *)temp_r28;
        if (&stack.sp14 == &stack.sp2C)
        {
          f32 y = stack.spC, x = stack.sp10;
          f32 m10 = m[3], m00 = m[0];
          f32 m11 = m[4], m01 = m[1];
          f32 m12 = m[5], m02 = m[2];
          f32 m20 = m[6], z = stack.sp34, m21 = m[7], m22 = m[8];
          f32 rx = z * m20 + (x * m00 + y * m10);
          f32 ry = z * m21 + (x * m01 + y * m11);
          f32 rz = z * m22 + (x * m02 + y * m12);
          stack.sp14 = rx;
          stack.sp18 = ry;
          stack.sp1C = rz;
        }
        else
        {
          f32 y = stack.spC, x = stack.sp10;
          f32 m10 = m[3], m00 = m[0], m20 = m[6], z = stack.sp34;
          stack.sp14 = z * m20 + (x * m00 + y * m10);
          {
            f32 m11 = m[4], m01 = m[1], m21 = m[7];
            stack.sp18 = z * m21 + (x * m01 + y * m11);
          }
          {
            f32 m12 = m[5], m02 = m[2], m22 = m[8];
            stack.sp1C = z * m22 + (x * m02 + y * m12);
          }
        }
      }
      ((f32 *)temp_r28)[9] += stack.sp14;
      ((f32 *)temp_r28)[10] += stack.sp18;
      ((f32 *)temp_r28)[11] += stack.sp1C;
      *(volatile u32 *)&stack.sp20.z = var_r21;
      stack.sp20.x = var_r21;
      stack.sp20.y = var_r21;
      stack.sp20.z = temp_f31 + temp_f29 * var_f28_2;
      ((void (*)(void *, void *))buildEulerRotationMatrix)(&sp38, &stack.sp20);
      mat33Mul(temp_r28, &sp38, temp_r28);
      pushUIContext(temp_r28);
      drawTextLine(stack.sp8, *(s32 *)((u8 *)arg0 + 0x248), *(s32 *)((u8 *)arg0 + 0x24C), 9, zeroScalar, (*(f32 *)((u8 *)arg0 + 0x250)), oneScalar, zeroScalar, oneScalar);
      popUIContext();
      var_f28_2 += getTextWidth(*(s32 *)((u8 *)arg0 + 0x248), (s32)stack.sp8, oneScalar);
    }
    var_f28_2 += temp_f30;
  }
  uiContextRelease(temp_r28);
}

#pragma push
#pragma scheduling 603
extern "C" void *fn_802230A4(u8 *obj, s32 arg1, s32 arg2, u8 *input, s32 arg4) {
    register s32 offset;
    register u8 *row;
    register s32 i;
    register s32 data = arg4;
    register f32 defaultValue;
    s32 zero;
    register s32 one;
    register s32 minusOne;
    s32 scratch;
    s32 count;
    long texture;
    f32 baseValue;
    register f32 scale;
    register f32 lastValue;
    f32 resetValue;

    constructUiWidgetBase(obj, arg1, arg2, 0, 0, 0);
    count = *(s32 *)(input + 8);
    ((s32 *)obj)[0] = (s32)sTextWidgetVtable;
    ((s32 *)obj)[0x2C8 / 4] = count;
    ((s32 *)obj)[0x2CC / 4] = data;
    texture = ((s32 (*)(const char *, const char *))loadFontTexture)(
        (const char *)lbl_8033DA84, sTextWidgetVtable);
    scale = 18.0f;
    i = 0;
    *(s32 *)(obj + 0x3FC) = texture;
    defaultValue = 0.0f;
    zero = 0;
    *(f32 *)(obj + 0x400) = scale;
    one = 1;
    minusOne = -1;
    baseValue = 1.0f;
    *(f32 *)(obj + 0x404) = baseValue;
    offset = 0;

loop:
    *(u8 *)(obj + i + 0x2D0) = zero;
    if (i >= *(s32 *)(obj + 0x2C8)) goto empty;
    scratch = 0;
    data = ((s32 (*)(void *, s32, s32 *))stringListGetEntry)(input, i, &scratch);
    if ((scratch & 3) != 1)
        *(u8 *)(obj + (unsigned)i + 0x2D0) = one;
    row = obj + offset;
    *(s32 *)(row + 0x378) = (scratch >> 2) & 0x3F;
    {
        f32 width = getTextWidth(*(s32 *)(obj + 0x3FC), data, 1.0f);
        *(f32 *)(row + 0x2F4) = *(f32 *)(obj + 0x404) * width;
    }
    *(s32 *)(row + 0x244) = data;
    goto next;
empty:
    row = obj + offset;
    *(s32 *)(row + 0x244) = (int)zero;
    *(f32 *)(row + 0x2F4) = defaultValue;
    *(s32 *)(row + 0x378) = minusOne;
next:
    ++i;
    offset += 4;
    if (i < 0x21) goto loop;

    resetValue = 0.0f;
    lastValue = -240.0f;
    *(f32 *)(obj + 0x414) = resetValue;
    *(f32 *)(obj + 0x410) = resetValue;
    *(f32 *)(obj + 0x40C) = resetValue;
    *(f32 *)(obj + 0x408) = lastValue;
    *(u8 *)(obj + 0x41C) = zero;
    ((void (*)(void *))notifySelectionChanged)(obj);
    return obj;
}
/* Deleting destructor of the gText text widget built by fn_802230A4: releases
 * the "uifnt.gtx" font block the widget holds at +0x3FC, runs the widget base
 * destructor and frees the object when called through delete. */
/* Deleting destructor of the text widget: install its vtable, release the font block at +0x3FC, run the widget base destructor, and free the object when deletingFlag > 0. */ extern "C" void *destroyTextWidget(void *widget, unsigned int shouldDelete) {
    #define TextWidgetVTable sTextWidgetVtable /* this widget's vtable */
    #define ReleaseFontBlock releaseFontBlock  /* gText: drop a loaded font block */
    #define WidgetBaseDtor destroyWidgetBase    /* the widget base class destructor */
    #define HeapFree fn_80128668          /* operator delete */
    if (widget != 0) {
        *(void **)widget = TextWidgetVTable;
        ReleaseFontBlock(*(void **)((u8 *)widget + 0x3FC)); // the loaded font block
        *(s32 *)((u8 *)widget + 0x3FC) = 0;
        WidgetBaseDtor(widget, 0);
        if ((s32)shouldDelete > 0) {
            HeapFree(widget);
        }
    }
    #undef TextWidgetVTable
    #undef ReleaseFontBlock
    #undef WidgetBaseDtor
    #undef HeapFree
    return widget;
}

#pragma pop
extern "C" void drawSolidRect(s32, s32, f32, f32, f32, f32, f32);

extern "C" s32 getRowTextColor(void *, s32);
extern "C" void notifySelectionChanged(void);
extern "C" void drawTextLine(char *, s32, s32, s32, f32, f32, f32, f32, f32);
extern "C" f32 lbl_805634F4;
extern "C" f32 lbl_80563534;
static inline void fn_80223280_screen_touch(f32, f32) {}
#pragma push
#pragma processor 750
extern "C" void fn_80223280(void *arg0, s32 arg1)
{
    struct Menu {
        u8 pad0[0x8];
        s32 y;
        u8 padC[0x238];
        char *labels[0x21];
        s32 count;
        s32 *selPtr;
        u8 pad2D0[0x24];
        f32 widths[0x42];
        s32 font;
        f32 padX;
        f32 scale;
        f32 startX;
    };
    Menu *self = (Menu *)arg0;
    f32 baseY = 240.0f - (f32)self->y;
    f32 curX = self->startX;
    f32 selX = curX;
    s32 i = 0;

    for (; i < self->count; i++) {
        if (i == *self->selPtr) {
            selX = curX;
            curX += self->padX + self->widths[i] / 2.0f;
            if (i + 1 < self->count) {
                curX += self->widths[i + 1] / 2.0f;
            }
        } else {
            drawTextLine(self->labels[i], self->font, 0xFF000000, 0xC,
                         curX + 2.0f, baseY - 2.0f, self->scale, 0.0f, 1.0f);
            drawTextLine(self->labels[i], self->font, getRowTextColor(self, i), 0xC,
                         curX, baseY, self->scale, 0.0f, 1.0f);
            curX += self->padX + self->widths[i] / 2.0f;
            if (i + 1 < self->count) {
                curX += self->widths[i + 1] / 2.0f;
            }
        }
    }

    i = *self->selPtr;
    (void)((f64)(*(volatile s32 *)&screenWidthPx) + 0.0);
    (void)((f64)(*(volatile s32 *)&screenHeightPx) + 0.0);
    f32 left = selX - self->widths[i] / 2.0f - self->padX / 2.0f + 4.0f;
    f32 boxH = self->scale * (f32)fontGlyphHeight((void *)self->font) + 2.0f;
    f32 boxW = self->padX + self->widths[i];

    ((void (*)(s32, f32, f32, f32, f32, f32))drawSolidRect)(
        0x96646464, left, baseY - 2.0f, left + boxW, (baseY - boxH) - 4.0f, 0.0f);
    ((void (*)(s32, f32, f32, f32, f32, f32))drawSolidRect)(
        0x96282828, left, baseY - 2.0f, left + 2.0f, (baseY - boxH) - 4.0f, 0.0f);
    ((void (*)(s32, f32, f32, f32, f32, f32))drawSolidRect)(
        0x96282828, left, baseY - 2.0f, left + boxW, baseY - 4.0f, 0.0f);
    ((void (*)(s32, f32, f32, f32, f32, f32))drawSolidRect)(
        0x96AAAAAA, left, (baseY - boxH) - 2.0f, left + boxW, (baseY - boxH) - 4.0f, 0.0f);
    ((void (*)(s32, f32, f32, f32, f32, f32))drawSolidRect)(
        0x96AAAAAA, (left + boxW) - 2.0f, baseY - 2.0f, left + boxW, (baseY - boxH) - 4.0f, 0.0f);

    drawTextLine(self->labels[i], self->font, 0xFF000000, 0xC,
                 selX + 4.0f, baseY - 4.0f, self->scale, 0.0f, 1.0f);
    drawTextLine(self->labels[i], self->font, getRowTextColor(self, i), 0xC,
                 selX + 2.0f, baseY - 2.0f, self->scale, 0.0f, 1.0f);
}
#pragma pop
extern "C" void selectNextEnabledItem(void *list) {
    /* Move selection forward to the next enabled item (flag at +0x2D0), wrapping
     * by scanning backward from the current index if none found ahead. */
    s32 *selectedIndexPtr = *(s32 **)((u8 *)list + 0x2CC);
    s32 candidateIndex;
    s32 rowCount = *(s32 *)((u8 *)list + 0x2C8);
    s32 selectedIndex = *selectedIndexPtr;
    u32 selectedEntryAddr = (u32)list + selectedIndex;
    s32 distance;
    for (distance = 1, candidateIndex = selectedIndex + 1; candidateIndex < rowCount; distance++, candidateIndex++) {
        if (*(u8 *)(distance + selectedEntryAddr + 0x2D0) != 0) {
            *selectedIndexPtr += distance;
            ((void (*)(void *))notifySelectionChanged)(list);
            return;
        }
    }
    for (distance = selectedIndex; distance > 0; distance--) {
        if (((u8 *)list)[selectedIndex - distance + 0x2D0] != 0) {
            *selectedIndexPtr -= distance;
            ((void (*)(void *))notifySelectionChanged)(list);
            return;
        }
    }
}

#pragma opt_common_subs off
/* Moves the scroll list's selection to the previous enabled entry: scans the
 * entries before the current index, then the ones after it, and on a hit updates
 * the selected index (+0x2CC) and notifies the selection-change hook. */
extern "C" void selectPrevEnabledItem(void *list) {
    s32 searchStep = 1;
    s32 *selectedIndexPtr = *(s32 **)((u8 *)list + 0x2CC);
    s32 currentIndex = *selectedIndexPtr;
    goto search_backward_cond;

search_backward_body:
    {
        u8 *candidate = (u8 *)list + (currentIndex - searchStep);
        if (candidate[0x2D0] != 0) {
            *selectedIndexPtr -= searchStep;
            ((void (*)(void *))notifySelectionChanged)(list);
            return;
        }
    }
    searchStep++;

search_backward_cond:
    if (currentIndex - searchStep >= 0) goto search_backward_body;

    s32 itemCount = *(s32 *)((u8 *)list + 0x2C8);
    u8 *selectedEntry = (u8 *)list + currentIndex;
    s32 tailCount = itemCount - currentIndex;
    for (s32 offset = tailCount - 1; offset > 0; offset--) {
        u8 *candidate = (u8 *)((u32)offset + (u32)selectedEntry);
        if (candidate[0x2D0]) {
            *selectedIndexPtr += offset;
            ((void (*)(void *))notifySelectionChanged)(list);
            return;
        }
    }
}
#pragma opt_common_subs reset
extern "C" void notifySelectionChanged(void);
extern "C" void selectNextEnabledItem(void *);
extern "C" void selectPrevEnabledItem(void *);
/* Returns a display/color code for entry arg1: special value when disabled (0x41C), highlight when it's the selected entry (0x2CC) and the marker (0x414) matches, otherwise enabled/disabled based on flag at 0x2D0. */
/* ARGB text color for row `row` of a row list: dim 0xE6969696 when the whole list is disabled (+0x41C), gold 0xFFFFD03F for the selected row (+0x2CC) whose highlight marker (+0x414) is 1.0, white for an enabled row and gray 0xFF9F9F9F for a disabled one (+0x2D0 per-row flags). */ extern "C" s32 getRowTextColor(void *list, s32 row) {
    if (*(u8 *)((u8 *)list + 0x41C) != 0)
        return (s32)0xE6969696;
    u8 *rowStart = (u8 *)list + row;
    u8 rowEnabled = rowStart[0x2D0];
    s32 color = (s32)0xFF9F9F9F;
    if (rowEnabled != 0)
        color = -1;
    if (row == *(s32 *)*(s32 **)((u8 *)list + 0x2CC) &&
        oneScalar == *(f32 *)((u8 *)list + 0x414))
        color = -0x2FC1;
    return color;
}

/* Commits pending tracked binding changes, then sets the widget's +0x414 highlight marker to 1.0 so the current entry is highlighted. */ extern "C" void highlightWidgetEntry(void *widget) {
    /* Commit pending tracked changes, then set the +0x414 marker to 1.0 so the current entry highlights. */
    updateWidgetBindings(widget);
    *(f32 *)((u8 *)widget + 0x414) = oneScalar;
}

/* No-op hook: the text/menu widget code forwards its object here after
 * resetting the tracked values at +0x408..+0x41C; this build ignores it. */
/* Intentional no-op: do-nothing default pre-draw hook in the widget/layout code. */ extern "C" void notifySelectionChanged(void) {
}

extern "C" s32 rowListOnCursorKey(void *list, s32 key) {
    /* Left/right cursor keys move the row list's selection to the previous/next
     * enabled row, unless the list's input is disabled; 1 when the key was handled. */
    if (*(u8 *)((u8 *)list + 0x41C) != 0)
        return 0;
    switch (key) {
    case MENU_KEY_LEFT:
        selectPrevEnabledItem(list);
        return 1;
    case MENU_KEY_RIGHT:
        selectNextEnabledItem(list);
        return 1;
    default:
        return 0;
    }
}

/* Set the sound-list's input-disabled flag (MenuSoundList.disabled at 0x41C). */
/* Disable menu sound-list input: raise MenuSoundList.disabled at +0x41C. */ extern "C" void disableMenuSoundListInputFlag(void *list) {
    *(u8 *)((u8 *)list + 0x41C) = 1;
}

extern "C" void clearMenuSoundListInputFlag(void *list) {
    /* Re-enable input on a menu sound list by clearing its disabled flag (MenuSoundList.disabled at 0x41C). */
    *(u8 *)((u8 *)list + 0x41C) = 0;
}

/* Return the number of rows in a sound list (MenuSoundList.rowCount at +0x2C8). */
/* Return the number of rows in a sound list (MenuSoundList.rowCount at +0x2C8). */ extern "C" s32 getSoundListRowCount(void *list) {
    return *(s32 *)((u8 *)list + 0x2C8);
}

/* Returns the sound id of row `row` (a menu sound list keeps its row sound ids in a table at +0x378). */
extern "C" s32 getSoundListRowSoundId(s32 list, s32 row) {
    return *(s32 *)(list + (row << 2) + 0x378);
}


extern "C" int lbl_8033E458[];
/* constructMenuSoundList - MenuSoundList widget constructor: builds the base sound-row list (fn_802230A4), installs the MenuSoundList vtable lbl_8033E458, stores the data source at +0x420, and registers notify watches for it (when non-null) and the current UI-mode flag. */ extern "C" void *constructMenuSoundList(void *widget, s32 left, s32 top, s32 stringList, void *dataSource) {
    ((void (*)(void))fn_802230A4)();
    *(void **)((u8 *)widget + 0x420) = dataSource;
    *(void **)widget = lbl_8033E458;
    if (dataSource != 0) {
        addWidgetNotifyData(widget, 0, dataSource, 4);
    }
    addWidgetNotifyData(widget, 1, getUiModeFlag(), 1);
    return widget;
}

extern "C" void clearMenuSoundListInputFlag(void *);
/* Run the widget's vtable action 2, clear its input-disabled flag, and reset its menu group selection. */ extern "C" void resetMenuSoundListWidget(void *obj) {
    /* Invoke vtable action 2, clear pending flag, and reset linked object. */
    class CallIface { public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26();
        virtual void call(s32, s32);
    };
    ((CallIface *)obj)->call(2, 0);
    clearMenuSoundListInputFlag(obj);
    clearMenuGroupSelection(*(s32 *)((u8 *)obj + 0x2C));
}

// View of the sound-list class updateSoundListLevels belongs to: a menu whose rows each
// carry a sound id (fn_80223280 draws the same rows as text).
struct MenuSoundList {
    void *vtable;                // 0x00
    u8 pad_0x04[0x1A - 0x04];
    u8 active;                   // 0x1A set while the list is running
    u8 pad_0x1B[0x2C - 0x1B];
    s32 soundMgr;                // 0x2C sound manager: UIWindow_HideGroupImpl mutes / UIWindow_ShowGroupImpl unmutes one sound id
    u8 pad_0x30[0x234 - 0x30];
    u8 dirty;                    // 0x234 set to ask the list for an update
    u8 pad_0x235[0x2C8 - 0x235];
    s32 rowCount;                // 0x2C8 rows in the list (getSoundListRowCount)
    u8 pad_0x2CC[0x378 - 0x2CC];
    s32 soundIds[1];             // 0x378 sound id of each row (getSoundListRowSoundId)
    u8 pad_0x37C[0x41C - 0x37C];
    u8 disabled;                 // 0x41C cursor keys ignored while set (disableMenuSoundListInputFlag/clearMenuSoundListInputFlag)
    u8 pad_0x41D[0x420 - 0x41D];
    s32 *selected;               // 0x420 -> row the cursor is on
};

// Unmutes the sound of the row the cursor is on and mutes every other row's.
// zeroScalar is 0.0 and highlightFadeSeconds is 0.3: mode 2 switches the sounds at
// once, any other mode fades them over 0.3 (see UIWindow_FadeInSlot / UIWindow_FadeOutSlot).
#pragma push
#pragma processor 750
extern "C" void updateSoundListLevels(MenuSoundList *list, s32 fadeMode) {
    register f32 rowLevel;
    s32 soundMgr;
    s32 row = 0;
    while (row < getSoundListRowCount(list)) {
        if (row == *list->selected) {
            if (fadeMode == 2) rowLevel = zeroScalar;
            else rowLevel = highlightFadeSeconds;
            soundMgr = list->soundMgr;
            UIWindow_ShowGroupImpl(soundMgr, getSoundListRowSoundId((s32)list, row), rowLevel);
        } else {
            if (fadeMode == 2) rowLevel = zeroScalar;
            else rowLevel = highlightFadeSeconds;
            soundMgr = list->soundMgr;
            UIWindow_HideGroupImpl(soundMgr, getSoundListRowSoundId((s32)list, row), rowLevel);
        }
        row++;
    }
    if (list->active)
        list->dirty = 1;
}
#pragma pop
/* MenuSoundList message handler: while the UI mode flag (getUiModeFlag) is set, the
 * left/right cursor keys (MENU_KEY_LEFT/MENU_KEY_RIGHT) move the list selection to the
 * previous/next enabled entry and the key is handled (1); every other key -- and any key
 * outside UI mode -- falls through to the base widget handler, which claims nothing. */
extern "C" s32 soundListOnMessage(void *widget, s32 message) {
    if (*(u8 *)getUiModeFlag() == 0)
        goto fallback;
    if (message == MENU_KEY_UP)
        goto fallback;
    if (message < MENU_KEY_UP) {
        if (message < MENU_KEY_LEFT)
            goto fallback;
        goto lower;
    }
    if (message >= MENU_KEY_DOWN)
        goto fallback;
    ((void (*)(void *))selectNextEnabledItem)(widget);
    return 1;
lower:
    ((void (*)(void *))selectPrevEnabledItem)(widget);
    return 1;
fallback:
    return baseWidgetOnMessage(widget, message);
}

/* Row-draw override for the sound-list menu (it replaces the base class's
 * fn_80223280 in slot 0x28 of vtable lbl_8033E458): the menu only takes
 * left/right cursor input while the UI mode byte behind getUiModeFlag() is set,
 * so this clears the list's input-disabled flag when it is and sets it when
 * clear, then runs the base class's row drawer. */
extern "C" void drawSoundListRows(MenuSoundList *list) {
#define uiModeFlag  getUiModeFlag
#define enableList  clearMenuSoundListInputFlag
#define disableList disableMenuSoundListInputFlag
#define drawRows    fn_80223280

    if (*(u8 *)uiModeFlag() != 0) {
        enableList(list);
    } else {
        disableList(list);
    }
    ((void (*)(void *))drawRows)(list);

#undef uiModeFlag
#undef enableList
#undef disableList
#undef drawRows
}

/* Always-true stub of the menu-list class family implemented here: reports 1
 * ("yes" / "message handled") without looking at the object or its arguments.
 * The base version of the same hook answers 0 (baseWidgetOnMessage) and the working
 * overrides are rowListOnCursorKey (cursor keys) and soundListOnMessage.  It is not one of
 * the first 24 slots of the sibling vtables sImageWidgetVtable, lbl_8033E458 or
 * sTextWidgetVtable, so it overrides a later slot or is used as a plain callback. */
/* Always-true stub of the menu-list on-message hook: reports 1 ("message handled") without inspecting the object or arguments. */ extern "C" u32 menuListOnMessageAlwaysTrueStub(void) { return 1; }

#pragma fp_contract on
/* Constructs an image widget (class vtable sImageWidgetVtable): runs the base widget ctor,
 * installs the vtable, centres the widget box on the descriptor's x/y, loads the
 * picture named by the descriptor's path (+0x40) and gives it the descriptor's width
 * (+0x14) as a square draw size, starts the fade scalar at 1.0, allocates the widget's
 * own identity UI context, and records watchedId, the id the fade follows. */
extern "C" void *ImageWidget_construct(void *widget, void *descriptor, s32 watchedId) {
#define imageWidgetVtable   sImageWidgetVtable
#define DESC_X              0x8   /* descriptor: widget box left  */
#define DESC_Y              0xC   /* descriptor: widget box top   */
#define DESC_SIZE           0x14  /* descriptor: square draw size */
#define DESC_IMAGE_PATH     0x40  /* descriptor: picture name     */
#define DESC_WATCH_ID       0x9C  /* descriptor: watched id       */
#define WIDGET_X            0x244 /* widget: centred x            */
#define WIDGET_Y            0x248 /* widget: centred y            */
#define WIDGET_ID           0x24C /* widget: cached watched id    */
#define WIDGET_IMAGE        0x250 /* widget: picture handle       */
#define WIDGET_WIDTH        0x254 /* widget: draw width           */
#define WIDGET_HEIGHT       0x258 /* widget: draw height          */
#define WIDGET_FADE         0x25C /* widget: fade scalar          */
#define WIDGET_CONTEXT      0x260 /* widget: UI context           */
#define WIDGET_WATCH_ID     0x264 /* widget: watched id           */

    constructUiWidgetFromLayout();  /* base ctor; widget and descriptor are still in r3/r4 */
    *(void **)widget = imageWidgetVtable;
    screenToCentered((f32 *)((u8 *)widget + WIDGET_X),
                     (f32 *)((u8 *)widget + WIDGET_Y),
                     *(s32 *)((u8 *)descriptor + DESC_X),
                     *(s32 *)((u8 *)descriptor + DESC_Y));
    *(s32 *)((u8 *)widget + WIDGET_ID) = *(s32 *)((u8 *)descriptor + DESC_WATCH_ID);
    if ((u8 *)descriptor + DESC_IMAGE_PATH != 0) {
        *(s32 *)((u8 *)widget + WIDGET_IMAGE) =
            ((s32 (*)(void *))gxGetImageArt)((u8 *)descriptor + DESC_IMAGE_PATH);
    } else {
        *(s32 *)((u8 *)widget + WIDGET_IMAGE) = 0;
    }
    *(f32 *)((u8 *)widget + WIDGET_WIDTH) = *(s32 *)((u8 *)descriptor + DESC_SIZE);
    *(f32 *)((u8 *)widget + WIDGET_HEIGHT) = *(s32 *)((u8 *)descriptor + DESC_SIZE);
    *(f32 *)((u8 *)widget + WIDGET_FADE) = 1.0f;
    *(void **)((u8 *)widget + WIDGET_CONTEXT) = pushIdentityUIContext();
    *(s32 *)((u8 *)widget + WIDGET_WATCH_ID) = watchedId;
    return widget;
#undef imageWidgetVtable
#undef DESC_X
#undef DESC_Y
#undef DESC_SIZE
#undef DESC_IMAGE_PATH
#undef DESC_WATCH_ID
#undef WIDGET_X
#undef WIDGET_Y
#undef WIDGET_ID
#undef WIDGET_IMAGE
#undef WIDGET_WIDTH
#undef WIDGET_HEIGHT
#undef WIDGET_FADE
#undef WIDGET_CONTEXT
#undef WIDGET_WATCH_ID
}
#pragma fp_contract off
extern "C" void *sImageWidgetVtable[];
/* Destructor-like cleanup: reset vtable, release owned resources/children, run
 * base cleanup, and optionally delete the object. */
extern "C" void *ImageWidget_destroy(void *widget, s32 deletingFlag) {
    /* Deleting destructor of an image widget (sImageWidgetVtable slot +0x8): drop the
       picture art at +0x250 and the UI context at +0x260 it owns, run the base widget
       destructor, and free the widget itself when deletingFlag > 0. */
    #define WIDGET_IMAGE    0x250 /* picture handle */
    #define WIDGET_CONTEXT  0x260 /* UI context     */
    if (widget != 0) {
        void *image = *(void **)((u8 *)widget + WIDGET_IMAGE);
        *(void **)widget = sImageWidgetVtable;
        if (image != 0)
            releaseImageArt(image);
        *(void **)((u8 *)widget + WIDGET_IMAGE) = 0;
        uiContextRelease(*(void **)((u8 *)widget + WIDGET_CONTEXT));
        destroyWidgetBase(widget, 0);
        if (deletingFlag > 0)
            fn_80128668(widget);
    }
    return widget;
    #undef WIDGET_IMAGE
    #undef WIDGET_CONTEXT
}

#pragma processor 750
extern "C" void ImageWidget_draw(void *widget) {
    /* Draw this image widget faded by its progress value, using a temporary UI context on the context stack. */
    #define WIDGET_X        0x244 /* centred x      */
    #define WIDGET_Y        0x248 /* centred y      */
    #define WIDGET_IMAGE    0x250 /* picture handle */
    #define WIDGET_WIDTH    0x254 /* draw width     */
    #define WIDGET_HEIGHT   0x258 /* draw height    */
    #define WIDGET_FADE     0x25C /* fade scalar    */
    #define WIDGET_CONTEXT  0x260 /* UI context     */
    register f32 zero = 0.0f;
    u8 localContext[0x40];
    *(f32 *)((u8 *)*(void **)((u8 *)widget + WIDGET_CONTEXT) + 0x30) = 1.0f - *(f32 *)((u8 *)widget + WIDGET_FADE);
    if (*(f32 *)((u8 *)*(void **)((u8 *)widget + WIDGET_CONTEXT) + 0x30) > zero && *(s32 *)((u8 *)widget + WIDGET_IMAGE) != 0) {
        UIContext_combine(localContext, (s32)*(void **)((u8 *)widget + WIDGET_CONTEXT), getCurrentUIContext());
        pushUIContext(localContext);
        gxDrawPicture(*(s32 *)((u8 *)widget + WIDGET_IMAGE), 0,
            *(f32 *)((u8 *)widget + WIDGET_X), *(f32 *)((u8 *)widget + WIDGET_Y), zero,
            *(f32 *)((u8 *)widget + WIDGET_WIDTH), *(f32 *)((u8 *)widget + WIDGET_HEIGHT));
        popUIContext();
    }
    #undef WIDGET_X
    #undef WIDGET_Y
    #undef WIDGET_IMAGE
    #undef WIDGET_WIDTH
    #undef WIDGET_HEIGHT
    #undef WIDGET_FADE
    #undef WIDGET_CONTEXT
}
#pragma processor pop
/* Refresh this widget's match flag: store 0.0f at +0x25C when the cached id at +0x24C equals the watched object's id at +0xC, otherwise 1.0f, then notify watchers through updateWidgetBindings. */
/* Stores a 0/1 float match flag at +0x25C when the cached id (+0x24C) equals the watched object's id (+0xC), then notifies watchers via updateWidgetBindings. */ extern "C" void updateWidgetWatchMatchFlag(void *widget) {
#define FLOAT_ZERO zeroScalar
#define FLOAT_ONE  oneScalar
    void *watchedObj = *(void **)((u8 *)widget + 0x264);
    s32 cachedId = *(s32 *)((u8 *)widget + 0x24C);
    s32 watchedId = *(s32 *)((u8 *)watchedObj + 0xC);
    if (cachedId == watchedId)
        *(f32 *)((u8 *)widget + 0x25C) = FLOAT_ZERO;
    else
        *(f32 *)((u8 *)widget + 0x25C) = FLOAT_ONE;
    updateWidgetBindings(widget);
}

extern "C" s32 isWidescreenMode(s32, void *);
extern "C" f32 lbl_80563538;
#pragma push
#pragma scheduling invalid_target
/* Constructor for a movie widget - a widget that plays a movie over its box.
   Runs the base widget constructor, then, when the display is not in widescreen
   mode, re-centres a full-screen widget's box and stretches it horizontally by
   4/3 about the screen centre so it still fills a 4:3 television.  It finishes
   by storing the box in screen-centre coordinates, choosing the movie to play
   (the caller's own when given, otherwise the descriptor's name at +0x40) and
   whether it loops, and clearing the movie handle and completion callback. */
extern "C" void *MovieWidget_construct(void *widget, void *descriptor, s32 movieName, s32 unusedArg) {
#define IsWidescreen    isWidescreenMode
#define Screen_toCentre screenToCentered
#define Screen_width    sScreenWidth
#define Screen_height   sScreenHeight
#define STRETCH_4_TO_3  lbl_80563538 /* 4/3: what a 4:3 display squashes by */
#define FLOAT_ZERO      zeroScalar
    f32 scaledLeft;
    f32 scaledTop;
    f32 rawHeight;
    f32 roundedLeft;
    f32 roundedTop;
    f32 roundedWidth;
    f32 roundedHeight;
    register s32 newLeft;
    register s32 newTop;
    f32 scaledWidth;

    constructUiWidgetFromLayout();

    *(void **)widget = MovieWidget_vtable;
    *(s32 *)((u8 *)widget + 0x258) = 0;
    *(u8 *)((u8 *)widget + 0x25C) = 0;
    *(s32 *)((u8 *)widget + 0x264) = -2;
    *(s32 *)((u8 *)widget + 0x260) = 0;

    if (((s32 (*)(void))IsWidescreen)() == 0) {
        /* Only a widget covering nearly the whole screen needs the 4:3 stretch. */
        if (((VfObj *)widget)->vf28() > 0x258) {
            s32 top = *(s32 *)((u8 *)widget + 8);
            if (*(s32 *)((u8 *)widget + 0x10) - top > 0x1CC) {
                s32 centreX = (Screen_width / 2);
                scaledLeft = STRETCH_4_TO_3 * (f32)(*(s32 *)((u8 *)widget + 4) - centreX);
                if (scaledLeft < FLOAT_ZERO) {
                    roundedLeft = scaledLeft - WIDGET_ROUND_HALF;
                } else {
                    roundedLeft = WIDGET_ROUND_HALF + scaledLeft;
                }
                s32 centreY = (Screen_height / 2);
                newLeft = centreX + (s32)roundedLeft;
                scaledTop = (f32)(top - centreY);
                if (scaledTop < FLOAT_ZERO) {
                    roundedTop = scaledTop - WIDGET_ROUND_HALF;
                } else {
                    roundedTop = WIDGET_ROUND_HALF + scaledTop;
                }
                newTop = centreY + (s32)roundedTop;
                scaledWidth = STRETCH_4_TO_3 * (f32)((VfObj *)widget)->vf28();
                roundedWidth = (scaledWidth < FLOAT_ZERO) ? scaledWidth - WIDGET_ROUND_HALF : WIDGET_ROUND_HALF + scaledWidth;
                s32 scaledWidthInt = (s32)roundedWidth;
                rawHeight = (f32)(*(s32 *)((u8 *)widget + 0x10) - *(s32 *)((u8 *)widget + 8));
                roundedHeight = (rawHeight < FLOAT_ZERO) ? rawHeight - WIDGET_ROUND_HALF : WIDGET_ROUND_HALF + rawHeight;
                *(s32 *)((u8 *)widget + 4) = newLeft;
                *(s32 *)((u8 *)widget + 8) = newTop;
                *(s32 *)((u8 *)widget + 0xC) = newLeft + scaledWidthInt;
                *(s32 *)((u8 *)widget + 0x10) = newTop + (s32)roundedHeight;
            }
        }
    }
    Screen_toCentre((f32 *)((u8 *)widget + 0x244), (f32 *)((u8 *)widget + 0x248), *(s32 *)((u8 *)widget + 4), *(s32 *)((u8 *)widget + 8));
    *(f32 *)((u8 *)widget + 0x24C) = (f32)((VfObj *)widget)->vf28();
    *(f32 *)((u8 *)widget + 0x250) = (f32)(*(s32 *)((u8 *)widget + 0x10) - *(s32 *)((u8 *)widget + 8));
    if (movieName != 0) {
        *(s32 *)((u8 *)widget + 0x258) = movieName;
    } else {
        *(s32 *)((u8 *)widget + 0x258) = (s32)((u8 *)descriptor + 0x40);
    }
    s32 loopFlag = *(s32 *)((u8 *)descriptor + 0xA4);
    *(u8 *)((u8 *)widget + 0x25C) = loopFlag != 0;
    *(s32 *)((u8 *)widget + 0x254) = 0;
    return widget;
}
#pragma pop
#undef FLOAT_ZERO
#undef STRETCH_4_TO_3
#undef Screen_height
#undef Screen_width
#undef Screen_toCentre
#undef IsWidescreen
/* MovieWidget deleting destructor: restore MovieWidget's vtable, destroy any
 * active movie handle at +0x254, run the base Widget destructor, and free the
 * widget when deletingFlag > 0. */
/* Deleting destructor: restores the MovieWidget vtable, destroys any active movie, runs the base widget destructor and frees the widget. */ extern "C" void* deleteMovieWidget(void* self, s32 deletingFlag) {
    if (self != NULL) {
        s32 movieHandle = ((MovieWidgetLayout*)self)->movieHandle;
        ((MovieWidgetLayout*)self)->vtable = MovieWidget_vtable;
        if (movieHandle != 0) Movie_destroy(movieHandle);
        Widget_dtor(self, 0);
        if (deletingFlag > 0) Mem_freeObject(self);
    }
    return self;
}

extern "C" const char STR_MOVIE_LOAD_FAILED[];
/* Per-frame MovieWidget update: opens/reopens the requested movie, fires the end callback when playback finishes or a load fails, and plays the active movie. */ extern "C" void updateMovieWidget(void *widget) {
    s32 handle;
    s32 (*onMovieEnd)(void *);

    /* Per-frame MovieWidget update: keep the requested movie loaded (reload it
       when the name changes), fire the completion callback when playback ends
       or a load fails, and advance the active movie at the end. */
    updateWidgetBindings(widget);
    handle = *(s32 *)((u8 *)widget + 0x254);
    if (handle != 0) {
        goto active;
    }
    if (*(s32 *)((u8 *)widget + 0x258) == 0) {
        goto done;
    }
    handle = movieOpen(*(s32 *)((u8 *)widget + 0x258),
        *(u8 *)((u8 *)widget + 0x25C) == 0);
    *(s32 *)((u8 *)widget + 0x254) = handle;
    if (handle != 0) {
        goto done;
    }
    if (*(u8 *)((u8 *)widget + 0x25C) == 0) {
        goto done;
    }
    onMovieEnd = *(s32 (**)(void *))((u8 *)widget + 0x260);
    if ((onMovieEnd == 0) || (onMovieEnd(*(void **)((u8 *)widget + 0x264)) != 0)) {
        requestFade(*(void **)((u8 *)widget + 0x264));
    }
    goto done;

active:
    if (*(u8 *)((u8 *)widget + 0x25C) != 0) {
        if (((s32 (*)(s32))movieFinished)(handle) != 0) {
            onMovieEnd = *(s32 (**)(void *))((u8 *)widget + 0x260);
            if ((onMovieEnd == 0) || (onMovieEnd(*(void **)((u8 *)widget + 0x264)) != 0)) {
                requestFade(*(void **)((u8 *)widget + 0x264));
            }
        }
    }
    if (*(s32 *)((u8 *)widget + 0x258) != 0 &&
        ((s32 (*)(s32, s32))movieMatchesName)(*(s32 *)((u8 *)widget + 0x254), *(s32 *)((u8 *)widget + 0x258)) == 0) {
        movieDestroy(*(s32 *)((u8 *)widget + 0x254));
        Abend_Log(STR_MOVIE_LOAD_FAILED, *(s32 *)((u8 *)widget + 0x258));
        *(s32 *)((u8 *)widget + 0x254) = movieOpen(
            *(s32 *)((u8 *)widget + 0x258),
            *(u8 *)((u8 *)widget + 0x25C) == 0);
    }

done:
    if (*(s32 *)((u8 *)widget + 0x254) != 0) {
        ((void (*)(s32))moviePlay)(*(s32 *)((u8 *)widget + 0x254));
    }
}

/* Per-frame movie-widget update: decay the widget's fade timers, then advance the
 * movie record at +0x254 (if any) through moviePlay. */
extern "C" void updateMovieWidgetFrame(void *widget) {
    s32 movieRecord;
    updateWidgetFadeTimersThunk();
    movieRecord = *(s32 *)((u8 *)widget + 0x254);
    if (movieRecord != 0) {
        ((void (*)(s32))moviePlay)(movieRecord);
    }
}

extern "C" void drawMovieFrame(s32, f32, f32, f32, f32);
extern "C" void moviePlay(void);
extern "C" void *lbl_8033E2CC[];
extern "C" void drawMovieWidget(void *widget) {
    /* Draw this movie widget's movie record (+0x254), if any, at the cached
     * position/size floats (+0x244..+0x250) via drawMovieFrame. */
    s32 movieRecord = *(s32 *)((u8 *)widget + 0x254);
    if (movieRecord)
        drawMovieFrame(movieRecord, *(f32 *)((u8 *)widget + 0x244), *(f32 *)((u8 *)widget + 0x248), *(f32 *)((u8 *)widget + 0x24C), *(f32 *)((u8 *)widget + 0x250));
}

/* Constructs a simple image widget (class vtable lbl_8033E2CC): runs the base widget
 * ctor, centres the box on the descriptor's x/y, caches the descriptor's width (+0x14)
 * and height (+0x18) as draw floats, then loads the picture named by the descriptor's
 * path (+0x40) from "*uibig.res/%s"; logs the failure and returns the widget if the
 * image resource cannot be loaded. */
extern "C" void *constructImageWidget(void *widget, void *descriptor) {
#define imageVtable      lbl_8033E2CC
#define DESC_X           0x8   /* descriptor: widget box left  */
#define DESC_Y           0xC   /* descriptor: widget box top   */
#define DESC_WIDTH       0x14  /* descriptor: draw width       */
#define DESC_HEIGHT      0x18  /* descriptor: draw height      */
#define DESC_IMAGE_PATH  0x40  /* descriptor: picture name     */
#define WIDGET_X         0x244 /* widget: centred x float      */
#define WIDGET_Y         0x248 /* widget: centred y float      */
#define WIDGET_WIDTH     0x24C /* widget: cached width float   */
#define WIDGET_HEIGHT    0x250 /* widget: cached height float  */
#define WIDGET_IMAGE     0x254 /* widget: picture handle       */
    char pathBuffer[256];

    constructUiWidgetFromLayout();  /* base ctor; widget and descriptor are still in r3/r4 */
    *(void **)widget = imageVtable;

    screenToCentered((f32 *)((u8 *)widget + WIDGET_X),
                     (f32 *)((u8 *)widget + WIDGET_Y),
                     *(s32 *)((u8 *)descriptor + DESC_X),
                     *(s32 *)((u8 *)descriptor + DESC_Y));
    *(f32 *)((u8 *)widget + WIDGET_WIDTH) = *(s32 *)((u8 *)descriptor + DESC_WIDTH);
    *(f32 *)((u8 *)widget + WIDGET_HEIGHT) = *(s32 *)((u8 *)descriptor + DESC_HEIGHT);

    sprintf(pathBuffer, STR_UIBIG_RES_FMT, (char *)descriptor + DESC_IMAGE_PATH);
    s32 imageRes = ((s32 (*)(void *))gxGetImageArt)(pathBuffer);
    *(s32 *)((u8 *)widget + WIDGET_IMAGE) = imageRes;
    if (imageRes == 0) {
        Abend_Log(STR_IMAGE_LOAD_FAILED, pathBuffer);
    }

    return widget;
#undef imageVtable
#undef DESC_X
#undef DESC_Y
#undef DESC_WIDTH
#undef DESC_HEIGHT
#undef DESC_IMAGE_PATH
#undef WIDGET_X
#undef WIDGET_Y
#undef WIDGET_WIDTH
#undef WIDGET_HEIGHT
#undef WIDGET_IMAGE
}

/* Destructor for a UI image object: restores its vtable, releases the owned image resource, resets base state, and optionally deletes the object. */
/* Destroy the image widget: restore its vtable, release the owned image art, clear the handle, run the base widget destructor and free the object when deleting. */ extern "C" void *destroyImageWidget(void *self, s32 deletingFlag) {
    s32 imageArt;
    if (self) {
        imageArt = *(s32 *)((u8 *)self + 0x254);
        *(void ***)self = lbl_8033E2CC;
        if (imageArt)
            releaseImageArt((void *)imageArt);
        *(s32 *)((u8 *)self + 0x254) = 0;
        destroyWidgetBase(self, 0);
        if (deletingFlag > 0)
            fn_80128668(self);
    }
    return self;
}

/* Draw this UI image's owned resource (the handle at +0x254), if present,
 * using the cached position/size floats at +0x244..+0x250 and z=0
 * (zeroScalar) through the image draw wrapper gxDrawPicture. */
/* Draw this image widget's owned resource (+0x254), if present, at the cached position/size (+0x244..+0x250) with z=0 via gxDrawPicture. */ extern "C" void drawImageWidget(void *self) {
    s32 resource = *(s32 *)((u8 *)self + 0x254);
    if (resource)
        gxDrawPicture(resource, 0, *(f32 *)((u8 *)self + 0x244), *(f32 *)((u8 *)self + 0x248), zeroScalar, *(f32 *)((u8 *)self + 0x24C), *(f32 *)((u8 *)self + 0x250));
}

#pragma scheduling invalid_target
/* Build an intensity-fade widget (vtable gIntensityFadeVtable) over a preallocated UI
 * object: initialize the base widget from the layout resource, center its screen position,
 * derive the fade mode and speed from the signed fade rate at resource+0x9C (sign picks the
 * resting intensity 0.0/0.1, magnitude the ramp speed), seed the start time, take two
 * identity UI contexts, and load the image art named at resource+0x40, logging a failure
 * when the handle comes back 0. */
extern "C" void *constructIntensityFade(u8 *self, s32 initial, u8 *resource,
                             s32 length, s32 *link) {
    char imageName[0x100];

    ((void *(*)(void *, void *))constructUiWidgetFromLayout)(self, resource);
    *(void **)self = gIntensityFadeVtable;
    screenToCentered((f32 *)(self + 0x270), (f32 *)(self + 0x274),
                     *(s32 *)(resource + 8), *(s32 *)(resource + 0xc));

    *(f32 *)(self + 0x278) = (f32)*(s32 *)(resource + 0x14);
    *(f32 *)(self + 0x27c) = (f32)*(s32 *)(resource + 0x18);
    *(u8 *)(self + 0x260) = 0;  /* fadingIn */
    *(u8 *)(self + 0x261) = 0;  /* fadingOut */

    u32 mode = *(u32 *)(resource + 0x9c) >> 31;
    *(u32 *)(self + 0x248) = mode;
    f32 restValue = (mode == 0) ? zeroScalar : fadeIdleLevel;
    *(f32 *)(self + 0x26c) = restValue;  /* startValue */
    *(f32 *)(self + 0x268) = restValue;  /* value */

    *(s32 *)(self + 0x254) =
        packCellId(*(s32 *)(self + 4), *(s32 *)(self + 8));
    *(s32 *)(self + 0x258) = 0;
    *(s32 *)(self + 0x25c) = length;
    *(s32 *)(self + 0x250) = initial;
    s32 fadeRate = *(s32 *)(resource + 0x9c);
    s32 sign = fadeRate >> 31;
    *(s32 *)(self + 0x264) = (sign ^ fadeRate) - sign;  /* speed = |fade rate| */

    *(void **)(self + 0x284) = pushIdentityUIContext();
    *(void **)(self + 0x288) = pushIdentityUIContext();
    *(f32 *)(self + 0x24c) = 0.0f;  /* startTime */

    *(s32 *)(self + 0x244) = (link != 0) ? *link : 0;
    strcpy(imageName, (char *)(resource + 0x40));
    s32 imageHandle = ((s32 (*)(void *))gxGetImageArt)(imageName);
    *(s32 *)(self + 0x280) = imageHandle;
    if (imageHandle == 0)
        Abend_Log(STR_IMAGE_LOAD_FAILED, imageName);

    return self;
}
/* Destructor: reset vtable, release owned resources, destroy base, and optionally delete self. */
/* Deleting destructor of the intensity-fade widget: restore the vtable, release the image art (+0x280) and both UI contexts (+0x284/+0x288), run the base widget destructor, then free this when deletingFlag > 0. */ extern "C" void *destroyIntensityFade(void *self, s32 deletingFlag) {
    if (self != 0) {
        void *imageArt = *(void **)((u8 *)self + 0x280);
        *(void **)self = gIntensityFadeVtable;
        if (imageArt != 0)
            releaseImageArt(imageArt);
        *(void **)((u8 *)self + 0x280) = 0;
        uiContextRelease(*(void **)((u8 *)self + 0x288));
        uiContextRelease(*(void **)((u8 *)self + 0x284));
        destroyWidgetBase(self, 0);
        if (deletingFlag > 0)
            fn_80128668(self);
    }
    return self;
}

/* Register the widget's tracked id (+0x254) in its owner's sorted table, save it as a watched old-data record, and kick the widget's change notify. */ extern "C" void watchWidgetId(void *widget) {
    /* Register the widget's notify slot (key 0x254) in its table and save its previous 4-byte value
       as a "WidgetNotify::old_data" record (tag 0) so the change can be observed/notified. */
    void *tracker = (void *)insertSortedPair(*(s32 *)((u8 *)widget + 0x2C), *(s32 *)((u8 *)widget + 0x254), widget);
    *(void **)((u8 *)widget + 0x258) = tracker;
    addWidgetNotifyData(widget, 0, tracker, 4);
    ((Dummy2455C *)widget)->d27(0, 0);
}

extern "C" double sin(double);

/* --- Intensity fade ----------------------------------------------------
 * constructIntensityFade builds one of these (vtable gIntensityFadeVtable) from a resource whose
 * +0x9C word gives the fade rate, its sign picking the mode.  startIntensityFade
 * starts a fade when the effect starts or stops playing, updateIntensityFade runs it
 * every frame and renderIntensityFade hands the value to the effect slot at +0x284,
 * whose +0x30 float scales what is drawn through it.  Only the fields the fade
 * uses are named; the ones around them belong to the functions here.
 */
typedef struct IntensityFade {
    u8 header[0x248];  /* the object this is part of, see constructIntensityFade */
    s32 mode;          /* 0x248: 0 fades in/out of 0.0, 1 of 0.1 */
    f32 startTime;     /* 0x24C: getActiveTimeSeconds() time the current fade began at */
    u8 pad_250[0x10];
    u8 fadingIn;       /* 0x260: rising towards the wave */
    u8 fadingOut;      /* 0x261: falling towards the resting level */
    u8 pad_262[2];
    s32 speed;         /* 0x264: ramp rate and wave frequency */
    f32 value;         /* 0x268: the intensity the fade drives */
    f32 startValue;    /* 0x26C: value a fall-off started from */
} IntensityFade;

extern f32 lbl_8056353C, lbl_80563540;
#define FADE_OFF     zeroScalar  /* 0.0f: where mode 0 rests */
#define FADE_IDLE    fadeIdleLevel  /* 0.1f: where mode 1 rests */
#define FADE_HALF    floatHalf  /* 0.5f: mode 0 wave centre and swing */
#define FADE_DONE_0  lbl_80563518  /* 0.005f: mode 0 is done fading out below this */
#define FADE_SWING_1 lbl_8056353C  /* 0.45f: mode 1 wave swing */
#define FADE_DONE_1  lbl_80563540  /* 0.105f: mode 1 is done fading out below this */

#pragma push
#pragma processor 750
/* Runs one frame of the intensity fade.  Coming in, the value climbs linearly
 * with the time since the fade started but never above a sine of the same rate
 * (so it pulses its way up); going out, it falls from the value it had when the
 * fade started at that same rate down to the mode's resting level, and clears
 * the flag once it is within a hair of it.  updateWidgetBindings then refreshes the
 * links this object drives. */
/* Advance an intensity fade one frame: ramp or pulse its value toward the mode's resting level in the current mode, then refresh the links this object drives. */ extern "C" void updateIntensityFade(IntensityFade *fade) {
    if (getActiveTimeSeconds() < fade->startTime)
        fade->startTime = getActiveTimeSeconds();
    switch (fade->mode) {
    case 0:
        if (fade->fadingIn) {
            f32 wave = FADE_HALF + FADE_HALF * (f32)sin((f32)(fade->speed+1)*(getActiveTimeSeconds()-fade->startTime));
            f32 ramp = (f32)(fade->speed+1)*(getActiveTimeSeconds()-fade->startTime);
            fade->value = ramp < wave ? ramp : wave;
        } else if (fade->fadingOut) {
            if (fade->value < FADE_DONE_0) {
                f32 end = FADE_OFF;
                fade->fadingOut=0;
                fade->value=end;
            } else {
                f32 ramp = fade->startValue-(f32)(fade->speed+1)*(getActiveTimeSeconds()-fade->startTime);
                fade->value=ramp > FADE_OFF ? ramp : FADE_OFF;
            }
        }
        break;
    case 1:
        if (fade->fadingIn) {
            f32 wave = FADE_SWING_1 + (FADE_IDLE + FADE_SWING_1*(f32)sin((f32)-fade->speed*(getActiveTimeSeconds()-fade->startTime)));
            f32 ramp = FADE_IDLE + (f32)fade->speed*(getActiveTimeSeconds()-fade->startTime);
            fade->value=ramp < wave ? ramp : wave;
        } else if (fade->fadingOut) {
            if (fade->value < FADE_DONE_1) {
                f32 end = FADE_IDLE;
                fade->fadingOut=0;
                fade->value=end;
            } else {
                f32 ramp = fade->startValue-(f32)fade->speed*(getActiveTimeSeconds()-fade->startTime);
                fade->value=ramp > FADE_IDLE ? ramp : FADE_IDLE;
            }
        }
        break;
    }
    updateWidgetBindings(fade);
}
#pragma pop
/* Start an intensity fade when the watched effect begins or stops playing: compare the
   effect's counter at +0x254 against the value reached through the pointer at +0x258 to
   choose fade-in or fade-out, flip the fadingIn/fadingOut flags to match, then latch the
   fade's start time and the intensity value it falls back to. */
extern "C" void startIntensityFade(IntensityFade *fade) {
    u8 wasFadingIn = fade->fadingIn;

    if (wasFadingIn == 0) {
        if (*(s32 *)((u8 *)fade + 0x254) ==
            *(volatile s32 *)*(volatile s32 **)((u8 *)fade + 0x258)) {
            fade->fadingOut = 0;
            fade->fadingIn = 1;
            goto after_state_update;
        }
    }
    if (wasFadingIn != 0) {
        if (*(s32 *)((u8 *)fade + 0x254) !=
            *(volatile s32 *)*(volatile s32 **)((u8 *)fade + 0x258)) {
            fade->fadingIn = 0;
            fade->fadingOut = 1;
        }
    }
after_state_update:
    fade->startTime = getActiveTimeSeconds();
    fade->startValue = fade->value;
}

#pragma push
#pragma ppc_psq_save off
#pragma scheduling invalid_target
/* Render the intensity-fade effect: pick its intensity scale from the widget state, combine it with the current UI draw context, and draw the current animation frame at the effect's position/size. */ extern "C" void renderIntensityFade(void *effect) {
    /* Render the intensity-fade effect: set the effect slot's scale, combine it
     * with the current draw context, and submit the image for this frame. */
    u8 *self = (u8 *)effect;
    if (*(s32 *)(self + 0x280) == 0) return;
    if (self[0x1B] == 0)
        *(f32 *)(*(u8 **)(self + 0x284) + 0x30) = floatHalf;
    else if (self[0x260] != 0)
        *(f32 *)(*(u8 **)(self + 0x284) + 0x30) = *(f32 *)(self + 0x268);
    else
        *(f32 *)(*(u8 **)(self + 0x284) + 0x30) = (*(s32 *)(self + 0x248) == 1) ? oneScalar : zeroScalar;
    UIContext_combine(*(void **)(self + 0x288), getCurrentUIContext(), (s32)*(u32 *)(self + 0x284));
    pushUIContext(*(void **)(self + 0x288));
    s32 frame;
    s32 frameRemainder;
    frameRemainder = *(s32 *)(self + 0x10) - *(s32 *)(self + 8);
    s32 frameCount = gxGetImageFrameCount(*(s32 *)(self + 0x280));
    s32 frameIndex = *(s32 *)(self + 0x244);
    frame = frameIndex % frameCount;
    s32 gotFrames = ((Vf78x *)effect)->get();
    f32 gotFramesFloat = (f32)gotFrames;
    f32 frameRemainderFloat = (f32)frameRemainder;
    gxDrawPicture(*(s32 *)(self + 0x280), frame, *(f32 *)(self + 0x270),
        *(f32 *)(self + 0x274), zeroScalar, gotFramesFloat, frameRemainderFloat);
    popUIContext();
}
#pragma scheduling on
#pragma pop
// ---------------------------------------------------------------------------
// One handler of the menu widget that tracks an entry of the list its owner
// holds at +0x2C (insertSortedPair makes the tracking object for an id and
// addWidgetNotifyData links it in; watchWidgetId is what stores it here).  Of the
// fields this handler touches:
//
//   +0x250 s32          the value handed to the confirm callback
//   +0x254 s32          the id this widget tracks
//   +0x258 void*        the tracking object for that id; its first word is
//                       the id it is still valid for, so the handler does
//                       nothing once that has moved on
//   +0x25C s32 (*)(s32) confirm callback, called with +0x250; returning 0
//                       swallows the confirm
//
// requestFade hands the value to the dialog loop waiting in fn_802168F0, and
// selectPreviousMenuEntry / selectNextMenuEntry step the list at +0x2C back / forward one entry.
// The same three actions, on another widget, are handleGridMessage.
#define ACTION_CONFIRM 0xD    // the confirm action
#define ACTION_PREV    0x126  // step to the previous entry of the list
#define ACTION_NEXT    0x128  // step to the next entry of the list

/* Handle one UI-widget action (confirm / prev / next), but only while the widget's tracked id is still valid. */ extern "C" s32 handleUiWidgetAction(void *widget, s32 action) {
    // One action of the widget, only while the tracking object it was given
    // still carries the id it tracks: confirm answers the dialog with the
    // widget's value, unless the confirm callback refuses it, and the two step
    // actions move the tracked entry of the list back or forward one.
    s32 *trackedId = *(s32 **)((u8 *)widget + 0x258);
    s32 (*confirm)(s32);
    if (trackedId == 0) {
        return 0;
    }
    if (*(s32 *)((u8 *)widget + 0x254) != *trackedId) {
        return 0;
    }
    switch (action) {
    case ACTION_CONFIRM:
        confirm = *(s32 (**)(s32))((u8 *)widget + 0x25C);
        if (confirm != 0 && confirm(*(s32 *)((u8 *)widget + 0x250)) == 0) {
            return 1;
        }
        requestFade((void *)*(s32 *)((u8 *)widget + 0x250));
        return 1;
    case ACTION_PREV:
        selectPreviousMenuEntry(*(s32 *)((u8 *)widget + 0x2C));
        return 1;
    case ACTION_NEXT:
        selectNextMenuEntry(*(s32 *)((u8 *)widget + 0x2C));
        return 1;
    default:
        return 0;
    }
}

/* True for commands 0xD/0x126/0x128, but only while the widget's tracked object id still matches. */ extern "C" s32 widgetHandlesCommand(void *widget, s32 action) {
    /* Return whether this action is handled, but only while the tracked object id still matches. */
    void *trackedObject = *(void **)((u8 *)widget + 0x258);
    if (trackedObject != 0 && *(s32 *)((u8 *)widget + 0x254) != *(s32 *)trackedObject)
        return 0;
    return action == 0xD || (u32)action == 0x126 || (u32)action == 0x128;
}

#pragma push
#pragma opt_propagation off
extern "C" void *constructTextBoxWidget(void *arg0, s32 arg1, void *arg2) {
    s32 first;
    void *p2 = arg2;
    volatile u8 *self = (volatile u8 *)arg0;
    f32 sp10;
    f32 spC;
    f32 sp8;
    ((void *(*)(void *, void *))constructUiWidgetFromLayout)((void *)arg0, arg2);
    *(void *volatile *)self = lbl_8033E1C4;
    strcpy((char *)(self + 0x259), &lbl_8055B88C);
    self[0x258] = 0;
    switch (*(s32 *)((u8 *)p2 + 0xA0)) {
    case 0:
        self[0x258] = 1;
        strcpy((char *)(self + 0x259), &lbl_8055B88C);
        break;
    case 1:
        first = randomIntInRange(1, 1, 8);
        sprintf((char *)(self + 0x259), lbl_8033DAD8, randomIntInRange(1, 0x42, 0x45), first);
        break;
    }
    if (arg1 != 0) {
        *(s32 *)(self + 0x244) = arg1;
    } else {
        *(s32 *)(self + 0x244) = getLocalizedText((u8 *)p2 + 0x20);
    }
    *(s32 *)(self + 0x248) = loadFontTexture((s32)((u8 *)p2 + 0x40));
    *(s32 *)(self + 0x24C) = *(s32 *)((u8 *)p2 + 0x90);
    *(s32 *)(self + 0x250) = *(s32 *)((u8 *)p2 + 4);
    {
        *(f32 *)(self + 0x254) = *(f32 *)((u8 *)p2 + 0x1C) / (f32)((s32 (*)(void))fontGlyphHeight)();
        *(u8 *)(self + 0x299) = 0;
        *(s32 *)(self + 0x29C) = 0;
    }
    memcpy(&sp10, (u8 *)p2 + 0xA4, 4);
    memcpy(&spC, (u8 *)p2 + 0xA8, 4);
    memcpy(&sp8, (u8 *)p2 + 0xAC, 4);
    if (!(*(f32 *)&s_floatEpsilon >= (f32)FN8021C18C_ABS((double)sp10)) ||
        !(*(f32 *)&s_floatEpsilon >= (f32)FN8021C18C_ABS((double)spC)) ||
        !(*(f32 *)&s_floatEpsilon >= (f32)FN8021C18C_ABS((double)sp8))) {
        applyTextBoxRotation((void *)self, sp10, spC, sp8);
    }
    return (void *)self;
}
#pragma pop
extern "C" void *destroyTextBoxWidget(void *self, s32 deleteFlags) {
    /* Deleting destructor of the "TextBox" widget: restore the vtable, release the
     * owned 3D UI context (+0x29C) when the ownership flag (+0x299) is set, free the
     * font texture (+0x248), clear the text pointer (+0x244) and the continuation-name
     * buffer (+0x259), run the base widget destructor (Widget_dtor), and free the
     * object itself when deleteFlags > 0. */
    if (self != 0) {
        u8 ownsContext = *(u8 *)((u8 *)self + 0x299);

        *(void **)self = lbl_8033E1C4;
        if (ownsContext != 0) {
            uiContextRelease(*(void **)((u8 *)self + 0x29C));
        }

        releaseFontBlock(*(void **)((u8 *)self + 0x248));
        *(s32 *)((u8 *)self + 0x248) = 0;

        char *nameDst = (char *)self + 0x259;
        char *emptyStr = (char *)&lbl_8055B88C;
        *(s32 *)((u8 *)self + 0x244) = 0;
        strcpy(nameDst, emptyStr);

        Widget_dtor(self, 0);
        if (deleteFlags > 0) {
            fn_80128668(self);
        }
    }
    return self;
}
#pragma scheduling on
/* Rotate the "TextBox" widget's own 3D UI context by the given Euler angles in
   degrees: take ownership of the context (+0x299), create it, convert the angles to
   radians and left-multiply the widget's context by the resulting rotation matrix. */
extern "C" void applyTextBoxRotation(void *widget, f32 xDeg, f32 yDeg, f32 zDeg) {
    f32 result[11];
    f32 angles[3];
    *(u8 *)((u8 *)widget + 0x299) = 1;
    *(void **)((u8 *)widget + 0x29C) = pushIdentityUIContext();
    angles[0] = 0.017453292f * xDeg;
    angles[1] = 0.017453292f * yDeg;
    angles[2] = 0.017453292f * zDeg;
    void *context = *(void **)((u8 *)widget + 0x29C);
    ((void (*)(void *, void *, f32, f32))buildEulerRotationMatrix)(&result[0], &angles[0], angles[0], angles[1]);
    mat33Mul(context, &result[0], context);
}
extern "C" f32 lbl_80563544;
extern "C" void drawJustifiedTextLine(char *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
#pragma push
#pragma processor 750
extern "C" void fn_80224E74(void *this_) {
    char buf1[0x200];
    char buf2[0x200];
    u8 tmp[0x40];
    f32 inv = lbl_80563544;
    f32 hh;
    f32 hf;
    f32 xx;
    f32 yy;
    f32 half = floatHalf;
    if (TB(0x299, u8) != 0) {
        UIContext_combine(tmp, TB(0x29C, s32), getCurrentUIContext());
        pushUIContext(tmp);
    }
    s32 h = ((DummyTextBoxV *)this_)->g28();
    s32 x0 = TB(8, s32);
    char *p = TB(0x244, char *);
    hh = (f32)h;
    hf = (f32)(TB(0x10, s32) - x0);
    strlen(p);
    xx = (f32)TB(4, s32);
    yy = (f32)x0;
    if (TB(0x250, u32) & 0x10) {
        s32 n = 0;
        while (*p != 0) {
            char *start = p;
            char *dst;
            n++;
            memset(buf1, 0, 0x200);
            dst = buf1;
            do {
                u8 c = *p;
                char *e = ((c & 0xF0) == 0xE0) ? p + 3 : ((c & 0xE0) == 0xC0) ? p + 2 : p + 1;
                s32 len = e - p;
                for (s32 i = 0; i < len; i++) *dst++ = *p++;
                if (!(TB(0x254, f32) * getTextWidth(TB(0x248, s32), (s32)buf1, oneScalar) < hh)) break;
            } while (*p != 0 && *p != 10);
            char *save = p;
            if (*p != 0) {
                while (*p != 0x20 && *p != 10 && p > start) p--;
            }
            if (p <= start) p = save;
            if (*p == 0x20 || *p == 10) p++;
        }
        f32 lh = (f32)(TB(0x10, s32) - TB(8, s32));
        yy += floatHalf * lh;
        yy -= floatHalf * (f32)(n - 1) * TB(0x254, f32) * (f32)fn_80232B70(TB(0x248, s32));
    }
    f64 f31 = yy;
    p = TB(0x244, char *);
    s32 row = 0;
    while (*p != 0) {
        char *start = p;
        s32 n;
        s32 fits;
        memset(buf2, 0, 0x200);
        n = 0;
        do {
            u8 c = *p;
            char *e = ((c & 0xF0) == 0xE0) ? p + 3 : ((c & 0xE0) == 0xC0) ? p + 2 : p + 1;
            s32 len = e - p;
            for (s32 i = 0; i < len; i++) buf2[n++] = *p++;
            fits = TB(0x254, f32) * getTextWidth(TB(0x248, s32), (s32)buf2, oneScalar) < hh;
        } while (fits && *p != 0 && *p != 10);
        char *save = p;
        s32 saven = n;
        if (*p != 0) {
            while (*p != 0x20 && p != start && *p != 10) {
                p--;
                n--;
            }
        }
        if (p == start) {
            p = save;
            n = saven;
        }
        buf2[n] = 0;
        if (*p == 0x20 || *p == 10) p++;
        for (s32 i = 0; i < n; i++) {
            if (buf2[i] == 0x5E) buf2[i] = 0x20;
        }
        s32 W = screenWidthPx;
        s32 H = screenHeightPx;
        f32 x = (f32)W / inv + xx;
        f32 y = (f32)H * half - ((f32)f31 + (f32)row * (TB(0x254, f32) * (f32)fn_80232B70(TB(0x248, s32))));
        row++;
        if (TB(0x258, u8) == 0 && y < (f32)H * half - (hf + (f32)TB(8, s32))) {
            drawTextLine((char *)this_ + 0x259, TB(0x248, s32), TB(0x24C, s32), 10, x + hh, y, TB(0x254, f32) - fadeIdleLevel, zeroScalar, oneScalar);
            break;
        }
        u32 flags = TB(0x250, u32);
        if (flags & 4) x += hh * half;
        if (flags & 2) {
            drawJustifiedTextLine(buf2, TB(0x248, s32), TB(0x24C, s32), 9, x, y, TB(0x254, f32), hh, zeroScalar, oneScalar);
        } else {
            drawTextLine(buf2, TB(0x248, s32), TB(0x24C, s32), 0, x, y, TB(0x254, f32), zeroScalar, oneScalar);
        }
    }
    if (TB(0x299, u8) != 0) popUIContext();
}
#pragma pop
extern "C" u8 lbl_8033DA84[];
extern "C" u8 lbl_8033DAEC[];
extern "C" u8 lbl_8033E140[];
#define ScrollList_vtable lbl_8033E140 /* vtable of the scrolling list widget; its
                                        * deleting destructor is slot 0x8 */
extern f32 lbl_80563544;
extern f32 lbl_805634E0;

/* Local names for the generated symbols the scrolling-list constructor uses. */
#define Widget_construct  constructUiWidgetFromLayout  /* base widget ctor: vtable, bounds, flags */
#define getFontHeight     fn_80232B70  /* font glyph height byte */
#define debugNew          operatorNewArray  /* tagged heap allocate ("new[]" source) */
#define activeTime        getActiveTimeSeconds  /* accumulated active time, in seconds */
#define packGridId        packCellId  /* (column, row) -> grid element id */
#define UI_FONT_FILE      lbl_8033DA84 /* "uifnt.gtx" */
#define BUTTON_INFO_TAG   lbl_8033DAEC /* "button_info": the row table's tag */

/* The row table the scrolling list walks (built elsewhere; constructScrollList reads its
 * counts and handleScrollListMessage asks it before accepting a message). */
typedef struct ScrollRowTable {
    u8   header[8];
    s32  rowCount;        /* 0x08: rows in the list */
    s32  topRowCount;     /* 0x0C: rows stacked before the list wraps */
    u8   pad_10[4];
    s32 (*callback)(void);/* 0x14: optional gate for message 0xD */
    u8   enabled;         /* 0x18: gates the up/down messages */
} ScrollRowTable;

/* One row of the scrolling list: where it draws, and the two ends of the
 * scroll it is settling. */
typedef struct ScrollRow {
    f32 y;      /* 0x00: the row's current y */
    f32 fromY;  /* 0x04: the y the current scroll started from */
    f32 toY;    /* 0x08: the y the scroll leaves the row at */
} ScrollRow;

/* The scrolling list of text rows constructScrollList builds (a results/credits
 * roller): rows sit rowHeight apart inside the band [yMin, yMax] and wrap by
 * loopHeight.  A scroll message moves every row's target one rowHeight and
 * starts a SCROLL_TWEEN_TIME second settle; only the fields used by the
 * functions here are named. */
typedef struct ScrollList {
    u8             header[4];
    s32            left;       /* 0x04: widget box left, set by the base ctor */
    s32            top;        /* 0x08: widget box top */
    s32            right;      /* 0x0C: widget box right */
    s32            bottom;     /* 0x10: widget box bottom */
    s32            flags;      /* 0x14 */
    u8             pad_18[0x22C];
    ScrollRowTable *rowTable;  /* 0x244 */
    void           *fontRes;   /* 0x248: text resource, see loadFontTexture */
    s32            drawRows;   /* 0x24C: rows drawn, 1..3 */
    f32            scrollStart; /* 0x250: getActiveTimeSeconds() time the scroll began */
    f32            x;          /* 0x254 */
    f32            yCenter;    /* 0x258 */
    f32            rowHeight;  /* 0x25C: one row step */
    f32            loopHeight; /* 0x260: rowHeight * rowCount, one full wrap */
    f32            yMax;       /* 0x264: top of the band rows wrap inside */
    f32            yMin;       /* 0x268: bottom of that band */
    f32            fade;       /* 0x26C */
    f32            time;       /* 0x270 */
    s32            scrollDir;  /* 0x274: 0 settled, 1 rows moving down, 2 up */
    ScrollRow     *rows;       /* 0x278: rowCount of them */
    void          *entry;      /* 0x27C: entry-list handle, see registerScrollListEntry */
    s32            elementId;  /* 0x280: grid id, see packCellId */
} ScrollList;

/* Menu-item descriptor the widget factory (fn_802123B8) hands to the widget
 * constructors: layout bounds at +0x08..+0x18 (read by the base widget ctor),
 * a child-entry table at +0x20, and a count word at +0x9C that here means the
 * number of rows to draw. */
typedef struct MenuDesc {
    u8   header[0x9C];
    s32  drawRows;      /* 0x9C: rows drawn, clamped to 1..3 by the list ctor */
} MenuDesc;

#pragma scheduling on
/* Constructs a scrolling text-list widget (a results/credits roller): installs
 * its vtable, borrows the UI font, clamps the drawn-row count to 1..3, and lays
 * the row table's rows out rowHeight apart inside [yMin, yMax], wrapping by
 * loopHeight; the leading rows are placed last so the list starts out full. */
/* Constructs the scrolling text-list widget: borrows the UI font, clamps drawn rows to 1..3, lays rows rowHeight apart inside [yMin, yMax] wrapping by loopHeight. */ extern "C" void *constructScrollList(void *self, void *rowTable, void *setup)
{
  ScrollList *list = (ScrollList *) self;
  s32 count;
  register s32 byteOffset;
  register s32 rowIndex;
  register s32 slot;
  f32 halfLoop;
  f32 value;
  f32 y;
  f32 halfW;
  f32 screenH;
  ((void (*)(void *, void *))Widget_construct)(self, setup);
  list->rowTable = (ScrollRowTable *)rowTable;
  *(void **)self = ScrollList_vtable;
  list->fontRes = (void *)loadFontTexture((s32)UI_FONT_FILE);
  count = 1;
  if (((MenuDesc *)setup)->drawRows > count)
  {
    count = ((MenuDesc *)setup)->drawRows;
  }
  count = (count < 3) ? (count) : (3);
  list->drawRows = count;
  halfW = ((f32)screenWidthPx) / (-2.0f);
  list->x = halfW + ((f32)(list->left));
  screenH = (f32)screenHeightPx;
  list->yCenter = (screenH / 2.0f) - ((f32)(list->top));
  list->rowHeight = ((f32)getFontHeight((s32)list->fontRes)) + 5.0f;
  value = (list->rowHeight) * ((f32)(list->rowTable->rowCount));
  halfLoop = 0.5f * value;
  list->loopHeight = value;
  list->yMax = (list->yCenter) + halfLoop;
  list->yMin = (list->yCenter) - halfLoop;
  slot = 0;
  list->rows = (ScrollRow *)debugNew((void *)((list->rowTable->rowCount) * 0xC), (const char *)BUTTON_INFO_TAG);
  count = list->rowTable->topRowCount;
  byteOffset = count * 0xC;
  rowIndex = count;
  while (rowIndex < (list->rowTable->rowCount))
  {
    ((ScrollRow *)((u8 *)list->rows + byteOffset))->y = (list->yCenter) - ((list->rowHeight) * ((f32)slot));
    y = ((ScrollRow *)((u8 *)list->rows + byteOffset))->y;
    if (y < (list->yMin))
    {
      ((ScrollRow *)((u8 *)list->rows + byteOffset))->y = y + (list->loopHeight);
    }
    slot++;
    rowIndex++;
    value = ((ScrollRow *)((u8 *)list->rows + byteOffset))->y;
    ((ScrollRow *)((u8 *)list->rows + byteOffset))->toY = value;
    ((ScrollRow *)((u8 *)list->rows + byteOffset))->fromY = value;
    byteOffset += 0xC;
  }

  rowIndex = 0;
  byteOffset = 0;
  while (rowIndex < (list->rowTable->topRowCount))
  {
    ((ScrollRow *)((u8 *)list->rows + byteOffset))->y = (list->yCenter) - ((list->rowHeight) * ((f32)slot));
    y = ((ScrollRow *)((u8 *)list->rows + byteOffset))->y;
    if (y < (list->yMin))
    {
      ((ScrollRow *)((u8 *)list->rows + byteOffset))->y = y + (list->loopHeight);
    }
    slot++;
    rowIndex++;
    value = ((ScrollRow *)((u8 *)list->rows + byteOffset))->y;
    ((ScrollRow *)((u8 *)list->rows + byteOffset))->toY = value;
    ((ScrollRow *)((u8 *)list->rows + byteOffset))->fromY = value;
    byteOffset += 0xC;
  }

  list->scrollDir = 0;
  list->scrollStart = activeTime();
  list->fade = 0.0f;
  list->time = activeTime();
  list->entry = 0;
  list->elementId = packGridId(list->left, list->top);
  return self;
}

/* Deleting destructor of the scrolling text-list widget constructScrollList builds (this
 * is slot 0x8 of ScrollList_vtable): frees the row table it allocated, releases
 * the text resource it borrowed, drops its row-table pointer, runs the base
 * class's destructor and, when called through delete (deleting > 0), frees the
 * object itself. */
/* Deleting destructor of the scrolling text-list widget: frees its row table, releases the borrowed font resource, clears the pointers, runs the base destructor and frees the object when deleting. */ extern "C" void *destroyScrollList(void *self, s32 deleting) {
    ScrollList *list = (ScrollList *)self;

    if (self != 0) {
        ScrollRow *rows = list->rows;
        *(void **)self = ScrollList_vtable;
        if (rows != 0) {
            freeNewArrayBlock((s32)rows);
        }
        void *fontRes = list->fontRes;
        list->rows = 0;
        if (fontRes != 0) {
            releaseFontBlock(fontRes);
        }
        list->fontRes = 0;
        list->rowTable = 0;
        destroyWidgetBase(self, 0);
        if (deleting > 0) {
            fn_80128668(self);
        }
    }
    return self;
}

extern "C" void registerScrollListEntry(void *list) {
    /* Register the object at +0x280 in the table at +0x2C and append a copy of it to the entry list. */
    void *entry;

    entry = insertSortedPair(*(s32 *)((u8 *)list + 0x2C), *(s32 *)((u8 *)list + 0x280), list);
    *(void **)((u8 *)list + 0x27C) = entry;
    addWidgetNotifyData(list, 1, entry, 4);
}

#pragma pop
/* C-linkage thunk: forwards to updateWidgetBindings to flush this widget's changed
 * tracked slots (copy src to dst and notify watchers). */
/* C-linkage thunk: forwards to updateWidgetBindings to flush this widget's changed tracked slots. */ extern "C" void updateWidgetBindingsThunk(void *widget) {
    updateWidgetBindings(widget);
}

extern "C" f32 lbl_80563548;

#define SCROLL_TWEEN_TIME lbl_80563548 /* 0.2f: how long a one-row scroll takes */

#pragma push
#pragma unroll off
#pragma opt_loop_invariants off
/* Runs one frame of the list's one-row scroll.  A scroll message (handleScrollListMessage,
 * after moveScrollListTargets moved every row's target one rowHeight and wrapped it into
 * the band) leaves scrollDir 1 for rows moving down or 2 for rows moving up and
 * stamps scrollStart; here each row's y is interpolated from the y that scroll
 * started at toward its target over SCROLL_TWEEN_TIME seconds.  A target that
 * wrapped past the band's edge is reached through the wrapped side, so a row
 * keeps going the way it was heading instead of turning back across the screen.
 * Once the time is up every row is left exactly on its target and the scroll
 * ends. */
/* Advance one frame of a scroll list's row tween, wrapping rows inside the band and ending the scroll when the tween time is up. */ extern "C" void updateScrollListTween(void *arg0) {
    ScrollList *list = (ScrollList *)arg0;
    if (list->scrollDir == 0)
        return;
    f32 now = getActiveTimeSeconds();
    f32 *startTime = &list->scrollStart;
    if (*startTime > now)
        *startTime = now - SCROLL_TWEEN_TIME;
    f32 duration = SCROLL_TWEEN_TIME;
    f32 elapsed = now - *startTime;
    if (elapsed > duration) {
        for (s32 i = 0; i < list->rowTable->rowCount; i++) {
            f32 end = list->rows[i].toY;
            list->rows[i].y = end;
            list->rows[i].fromY = end;
        }
        list->scrollDir = 0;
        return;
    }
    for (s32 i = 0; i < list->rowTable->rowCount; i++) {
        switch (list->scrollDir) {
        case 0: break;
        case 2: { /* rows moving up */
            ScrollRow *row = &list->rows[i];
            f32 low, high;
            high = row->toY;
            low = row->fromY;
            if (high > low)
                row->y = low + (elapsed / duration) * (high - low);
            else if (high < low) { /* the target wrapped below the band */
                if (row->y > high) {
                    f32 base = list->yMax + (high - list->yMin);
                    row->y = low + (elapsed / duration) * (base - low);
                } else if (row->y < high) {
                    f32 base = list->yMin - (list->yMax - low);
                    row->y = base + (elapsed / duration) * (high - base);
                }
            }
            break;
        }
        case 1: { /* rows moving down */
            ScrollRow *row = &list->rows[i];
            f32 low, high;
            high = row->toY;
            low = row->fromY;
            if (high < low)
                row->y = low + (elapsed / duration) * (high - low);
            else if (high > low) { /* the target wrapped above the band */
                if (row->y < high) {
                    f32 base = list->yMin - (list->yMax - high);
                    row->y = low + (elapsed / duration) * (base - low);
                } else if (row->y > high) {
                    f32 base = list->yMax + (low - list->yMin);
                    row->y = base + (elapsed / duration) * (high - base);
                }
            }
            break;
        }
        }
        ScrollRow *row = &list->rows[i];
        if (row->y > list->yMax)
            row->y -= list->loopHeight;
        else if (row->y < list->yMin)
            row->y += list->loopHeight;
    }
}

extern "C" f32 lbl_8056354C;
extern "C" f32 lbl_80563550;
extern "C" f32 lbl_80563554;
extern "C" f32 lbl_80563558;
extern "C" f32 lbl_8056355C;
extern "C" f64 lbl_80563520;
extern "C" int peekSelectorElementAt(void *, int);
extern "C" void drawText(u8 *, s32, s32, s32, f32, f32, f32);
extern "C" void updateScrollListTween(void *);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void fn_80225B6C(void *arg0)
{
    ScrollList *list = (ScrollList *)arg0;
    f32 posTab[9];
    f32 alphaTab[9];
    s32 grayTab[9];
    u8 colorA[9];
    u8 colorB[9];
    f32 *tab = (f32 *)lbl_802F9EE0;

    updateScrollListTween(arg0);

    if (*(u8 *)((u8 *)arg0 + 0x1B) == 0) {
        if ((f32)FN8021C18C_ABS((double)list->fade) <= *(f32 *)&s_floatEpsilon ||
            getActiveTimeSeconds() < list->time)
            list->time = getActiveTimeSeconds();
        f32 t = list->fade + lbl_80563534 * (getActiveTimeSeconds() - list->time);
        f32 v = (oneScalar < t) ? oneScalar : t;
        v = (v > lbl_8056354C) ? v : lbl_8056354C;
        list->fade = v;
        list->time = getActiveTimeSeconds();
    } else {
        if ((f32)FN8021C18C_ABS((double)(list->fade - *(volatile f32 *)&oneScalar)) <= *(f32 *)&s_floatEpsilon ||
            getActiveTimeSeconds() < list->time)
            list->time = getActiveTimeSeconds();
        f32 v = lbl_80563550;
        f32 t = list->fade - lbl_80563534 * (getActiveTimeSeconds() - list->time);
        v = (v < t) ? v : t;
        v = (v > zeroScalar) ? v : zeroScalar;
        list->fade = v;
        list->time = getActiveTimeSeconds();
    }

    f32 centerY = list->yCenter;
    f32 rowHeight = list->rowHeight;

    posTab[0] = centerY + lbl_80563534 * rowHeight;
    posTab[1] = centerY + lbl_80563514 * rowHeight;
    posTab[2] = centerY + twoScalar * rowHeight;
    posTab[3] = centerY + rowHeight;
    posTab[4] = centerY;
    posTab[5] = centerY - rowHeight;
    posTab[6] = centerY - twoScalar * rowHeight;
    posTab[7] = centerY - lbl_80563514 * rowHeight;
    posTab[8] = centerY - lbl_80563534 * rowHeight;

    ((s32 *)alphaTab)[0] = ((s32 *)tab)[5];
    ((s32 *)alphaTab)[1] = ((s32 *)tab)[6];
    ((s32 *)alphaTab)[2] = ((s32 *)tab)[7];
    ((s32 *)alphaTab)[3] = ((s32 *)tab)[8];
    ((s32 *)alphaTab)[4] = ((s32 *)tab)[9];
    ((s32 *)alphaTab)[5] = ((s32 *)tab)[10];
    ((s32 *)alphaTab)[6] = ((s32 *)tab)[11];
    ((s32 *)alphaTab)[7] = ((s32 *)tab)[12];
    ((s32 *)alphaTab)[8] = ((s32 *)tab)[13];

    {
        f32 v = oneScalar;
        f32 t = ((f32)list->drawRows - lbl_80563514) / v;
        v = (v < t) ? v : t;
        v = (v > zeroScalar) ? v : zeroScalar;
        alphaTab[0] = zeroScalar + v * sArrowFadeSeconds;
    }
    {
        f32 v = oneScalar;
        f32 t = ((f32)list->drawRows - twoScalar) / v;
        v = (v < t) ? v : t;
        v = (v > zeroScalar) ? v : zeroScalar;
        alphaTab[1] = zeroScalar + v * sArrowFadeSeconds;
    }
    {
        f32 v = oneScalar;
        f32 t = ((f32)list->drawRows - v) * floatHalf;
        v = (v < t) ? v : t;
        v = (v > zeroScalar) ? v : zeroScalar;
        alphaTab[2] = zeroScalar + v * lbl_80563554;
    }
    {
        f32 v = oneScalar;
        f32 t = ((f32)list->drawRows - zeroScalar) / lbl_80563514;
        v = (v < t) ? v : t;
        v = (v > zeroScalar) ? v : zeroScalar;
        alphaTab[3] = zeroScalar + v * lbl_80563558;
    }
    {
        f32 v = oneScalar;
        f32 t = ((f32)list->drawRows - zeroScalar) / lbl_80563514;
        v = (v < t) ? v : t;
        v = (v > zeroScalar) ? v : zeroScalar;
        alphaTab[5] = zeroScalar + v * lbl_80563558;
    }
    {
        f32 v = oneScalar;
        f32 t = ((f32)list->drawRows - v) * floatHalf;
        v = (v < t) ? v : t;
        v = (v > zeroScalar) ? v : zeroScalar;
        alphaTab[6] = zeroScalar + v * lbl_80563554;
    }
    {
        f32 v = oneScalar;
        f32 t = ((f32)list->drawRows - twoScalar) / v;
        v = (v < t) ? v : t;
        v = (v > zeroScalar) ? v : zeroScalar;
        alphaTab[7] = zeroScalar + v * sArrowFadeSeconds;
    }
    {
        f32 v = oneScalar;
        f32 t = ((f32)list->drawRows - lbl_80563514) / v;
        v = (v < t) ? v : t;
        v = (v > zeroScalar) ? v : zeroScalar;
        alphaTab[8] = zeroScalar + v * sArrowFadeSeconds;
    }

    colorA[0] = ((u8 *)tab)[0x38];
    colorA[1] = ((u8 *)tab)[0x39];
    colorA[2] = ((u8 *)tab)[0x3A];
    colorA[3] = ((u8 *)tab)[0x3B];
    colorA[4] = ((u8 *)tab)[0x3C];
    colorA[5] = ((u8 *)tab)[0x3D];
    colorA[6] = ((u8 *)tab)[0x3E];
    colorA[7] = ((u8 *)tab)[0x3F];
    colorA[8] = ((u8 *)tab)[0x40];
    colorB[0] = ((u8 *)tab)[0x44];
    colorB[1] = ((u8 *)tab)[0x45];
    colorB[2] = ((u8 *)tab)[0x46];
    colorB[3] = ((u8 *)tab)[0x47];
    colorB[4] = ((u8 *)tab)[0x48];
    colorB[5] = ((u8 *)tab)[0x49];
    colorB[6] = ((u8 *)tab)[0x4A];
    colorB[7] = ((u8 *)tab)[0x4B];
    colorB[8] = ((u8 *)tab)[0x4C];
    grayTab[0] = ((s32 *)tab)[20];
    grayTab[1] = ((s32 *)tab)[21];
    grayTab[2] = ((s32 *)tab)[22];
    grayTab[3] = ((s32 *)tab)[23];
    grayTab[4] = ((s32 *)tab)[24];
    grayTab[5] = ((s32 *)tab)[25];
    grayTab[6] = ((s32 *)tab)[26];
    grayTab[7] = ((s32 *)tab)[27];
    grayTab[8] = ((s32 *)tab)[28];

    s32 swapped = 0;
    if (list->entry != 0 && list->elementId != *(s32 *)list->entry)
        swapped = 1;
    u8 *useC = !swapped ? colorA : colorB;
    f32 *useB = !swapped ? alphaTab : (f32 *)grayTab;

    f32 one = oneScalar;
    f32 zero = zeroScalar;
    f32 k255 = sArrowAlphaBase;
    f32 k15 = lbl_8056355C;
    f32 k3 = lbl_80563514;
    f32 half = floatHalf;
    for (s32 row = 0, off = 0; row < list->rowTable->rowCount; off += 0xC, row++) {
        f32 v = *(f32 *)((u8 *)list->rows + off);
        if ((f32)FN8021C18C_ABS((double)(v - list->yCenter)) <=
            half + k3 * list->rowHeight) {
            u8 c0 = 0;
            u8 c1 = 0;
            f32 b0 = zero;
            f32 b1 = zero;
            s32 j;
            for (j = 0; j < 9; j++) {
                if (v <= posTab[j] && v > posTab[j + 1]) {
                    c0 = useC[j];
                    b0 = useB[j];
                    b1 = useB[j + 1];
                    c1 = useC[j + 1];
                    break;
                }
            }
            f32 ratio = (f32)FN8021C18C_ABS((double)(v - posTab[j])) /
                        (f32)FN8021C18C_ABS((double)(posTab[j + 1] - posTab[j]));
            f32 b = b0 + ratio * (b1 - b0);
            if (ratio > one)
                ratio = one;
            if (ratio < zero)
                ratio = zero;
            s32 color = (s32)((f32)c0 + ratio * ((f32)c1 - (f32)c0));
            s32 shade = 0xFF - (u8)color;
            s32 packed = shade << 24;
            packed |= shade << 16;
            packed |= shade;
            packed |= (s32)(k255 * b) << 24;
            drawText((u8 *)peekSelectorElementAt(list->rowTable, row), (s32)list->fontRes, packed, 0xC,
                        k15 + list->x, v - k15, zero);
            s32 packed2 = color << 24;
            packed2 |= color << 16;
            packed2 |= color;
            packed2 |= (s32)(k255 * b) << 24;
            drawText((u8 *)peekSelectorElementAt(list->rowTable, row), (s32)list->fontRes, packed2, 0xC,
                        list->x, v, zero);
        }
    }
}
#pragma pop
extern "C" s32 selectNextMenuEntry(s32);
extern "C" s32 selectPreviousMenuEntry(s32);
extern "C" void moveScrollListTargets(void *, s32);
extern "C" s32 selectorPeekTag(void *);
extern "C" s32 advanceSelectorIndex(void *);
extern "C" s32 decrementSelectorIndex(void *);
/* Handles the scroll list widget's menu messages: only while its linked state
 * object is this instance (or none is linked).  LEFT/RIGHT step the menu group's
 * selection while the row table is enabled; UP/DOWN step the row table's
 * selector and move every row one rowHeight (setting the tween direction and
 * stamping the scroll start); RETURN confirms - it reads the selector's current
 * tag, runs the row table's optional gate callback and, unless it vetoes,
 * requests the fade/transition with that tag.  Returns 1 when handled. */
extern "C" s32 handleScrollListMessage(void *self, s32 message) {
    ScrollList *list = (ScrollList *)self;
    void *activeEntry = list->entry;
    s32 result;
    if (activeEntry != 0 && list->elementId != (s32)*(void **)activeEntry)
        return 0;

    switch (message) {
    case MENU_KEY_RIGHT:
        if (list->rowTable->enabled == 0)
            goto default_case;
        selectNextMenuEntry(*(s32 *)((u8 *)self + 0x2C));
        return 1;
    case MENU_KEY_LEFT:
        if (list->rowTable->enabled == 0)
            goto default_case;
        selectPreviousMenuEntry(*(s32 *)((u8 *)self + 0x2C));
        return 1;
    case MENU_KEY_DOWN:
        advanceSelectorIndex(list->rowTable);
        moveScrollListTargets(self, -1);
        list->scrollDir = 2;
        list->scrollStart = activeTime();
        return 1;
    case MENU_KEY_UP:
        decrementSelectorIndex(list->rowTable);
        moveScrollListTargets(self, 1);
        list->scrollDir = 1;
        list->scrollStart = activeTime();
        return 1;
    case MENU_KEY_RETURN: {
        ScrollRowTable *table = list->rowTable;
        s32 (*callback)(void) = table->callback;
        result = selectorPeekTag(table);
        if (callback == 0 || callback() != 0)
            requestFade((void *)(u32)result);
        return 1;
    }
    default_case:
    default:
        return 0;
    }
}

extern "C" void *constructDerivedWidget(void *, s32, s32, s32, s32, s32, s32, s32, u8, u8);
extern "C" char lbl_8033F7F4[];
/* True for commands 0xD/0x126/0x128 when the text box's linked state id (+0x280) still matches (+0x27C); else 0. */ extern "C" s32 textBoxHandlesCommand(void *arg0, s32 arg1) {
#define selfStatePtr  (*(s32 **)((u8 *)arg0 + 0x27C))
#define selfStateId   (*(s32 *)((u8 *)arg0 + 0x280))
    /* Return true for accepted command IDs when the linked state object matches this instance. */
    s32 *statePtr = selfStatePtr;
    if (statePtr != 0 && selfStateId != *statePtr)
        return 0;
    return arg1 == 0xD || (u32)arg1 == 0x126 || (u32)arg1 == 0x128;
#undef selfStatePtr
#undef selfStateId
}

extern "C" void moveScrollListTargets(void *self, s32 dir) {
    /* Move every row's scroll target (toY) one rowHeight in direction `dir`
     * (-1 down, +1 up), wrapping it back into the [yMin, yMax] band by the
     * full loop height; also caches y into fromY for the tween. */
    ScrollList *list = (ScrollList *)self;
    s32 i;

    for (i = 0; i < list->rowTable->rowCount; i++) {
        list->rows[i].fromY = list->rows[i].y;
        list->rows[i].toY -= list->rowHeight * (f32)dir;
        if (list->rows[i].toY > list->yMax) {
            list->rows[i].toY -= list->loopHeight;
        }
        if (list->rows[i].toY < list->yMin) {
            list->rows[i].toY += list->loopHeight;
        }
    }
}

/* Construct a cell widget: run the derived base constructor (vtable derivedWidgetVtable) with the box and id, install the cell vtable lbl_8033F7F4, cache packCellId(x, y) at +0x260 and clear +0x264. */ extern "C" void *constructCellWidget(void *self, s32 value25C, s32 x, s32 y, s32 width, s32 height, s32 id, s32 value258) {
    /* Constructor: initialize base (constructDerivedWidget), set vtable, cache computed value at +0x260 and clear +0x264. */
    constructDerivedWidget(self, value25C, x, y, width, height, id, value258, 1, 0);
    *(void **)self = (void *)&lbl_8033F7F4;
    *(s32 *)((u8 *)self + 0x260) = packCellId(x, y);
    *(s32 *)((u8 *)self + 0x264) = 0;
    return self;
}

extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_802266B0(void *self, s32 shouldDelete) {
    /* Scalar deleting destructor: destroy contents, then free this object when requested. */
    if (self != 0) {
        destroyGridMenuWidget(self, 0);
        if (shouldDelete > 0)
            fn_80128668(self);
    }
    return self;
}

/* Register this grid-menu cell widget in its owner's sorted table under its cell id (+0x260), cache the returned entry at +0x264 and watch it (tag 1, size 4). */ extern "C" void registerGridCellEntry(void *widget) {
    void *entry;
    entry = insertSortedPair(*(s32 *)((u8 *)widget + 0x2C), *(s32 *)((u8 *)widget + 0x260), widget);
    *(void **)((u8 *)widget + 0x264) = entry;
    addWidgetNotifyData(widget, 1, entry, 4);
}

/* Update the id this widget tracks (+0x264) to its cached value (+0x260). */ extern "C" void updateTrackedIdFromCache(void *widget) {
    /* Update the id this object tracks (+0x264) to its cached value (+0x260). */
    s32 cachedId = *(s32 *)((u8 *)widget + 0x260);
    s32 *idSlot = *(s32 **)((u8 *)widget + 0x264);
    *idSlot = cachedId;
}

/* If this grid-menu widget is active (+0x18) and its optional confirm callback (+0x258) allows the value at +0x25C, request a fade with that value. */ extern "C" void requestGridWidgetFade(void *self) {
    /* If active (+0x18) and the optional callback at +0x258 allows it, notify via requestFade with the value at +0x25C. */
    s32 (*callback)(s32);
    if (*(u8 *)((u8 *)self + 0x18) != 0) {
        callback = *(s32 (**)(s32))((u8 *)self + 0x258);
        if (callback == 0 || callback(*(s32 *)((u8 *)self + 0x25C)) != 0)
            requestFade((void *)*(s32 *)((u8 *)self + 0x25C));
    }
}

/* Handles grid/cell widget messages: confirm (0xD) runs the optional callback at +0x258 with the value at +0x25C and, unless it vetoes, notifies via requestFade; 0x126/0x128 step the menu group's selection at +0x2C and refresh the UI animation clock; only while the tracking object at +0x264 still carries the cell id at +0x260. Returns 1 when handled. */ extern "C" s32 handleGridMessage(void *widget, s32 message) {
    /* Handle action codes for this object when its tracked/validated id matches: confirm callback, close, or play forward/back. */
    s32 *trackedIdPtr = *(s32 **)((u8 *)widget + 0x264);
    s32 (*confirmCallback)(s32);
    if (!trackedIdPtr) return 0;
    if (*(s32 *)((u8 *)widget + 0x260) != *trackedIdPtr) return 0;
    switch (message) {
    case 0xD:
        confirmCallback = *(s32 (**)(s32))((u8 *)widget + 0x258);
        if (confirmCallback == 0 || confirmCallback(*(s32 *)((u8 *)widget + 0x25C)) != 0)
            requestFade((void *)*(s32 *)((u8 *)widget + 0x25C));
        return 1;
    case 0x126: selectPreviousMenuEntry(*(s32 *)((u8 *)widget + 0x2C)); updateUiAnimationClock(0); return 1;
    case 0x128: selectNextMenuEntry(*(s32 *)((u8 *)widget + 0x2C)); updateUiAnimationClock(0); return 1;
    default: return 0;
    }
}

/* Returns 1 if arg1 is an accepted command id (0xD, 0x126, 0x128), but first
 * rejects (returns 0) when the object's state pointer at +0x264 is set and its
 * value differs from the current state id stored at +0x260.
 */
extern "C" s32 canHandleGridMessage(void *widget, s32 message) {
    /* True when this grid-menu widget may handle message: rejected while its
     * tracked id (+0x264) disagrees with its cell id (+0x260); then accepted
     * for the codes it acts on -- confirm 0xD, previous 0x126, next 0x128. */
    s32 *trackedIdPtr = *(s32 **)((u8 *)widget + 0x264);
    if (trackedIdPtr != 0 && *(s32 *)((u8 *)widget + 0x260) != *trackedIdPtr)
        return 0;
    return message == 0xD || (u32)message == 0x126 || (u32)message == 0x128;
}

/* Return this menu cell widget's display state code: 0 when untracked, else match/active flags, downgraded by the related object's f5() query and forced to 4 when inactive (+0x1B). */ extern "C" u32 getCellDisplayState(void *widget) {
    class Obj7 { public: virtual s32 f0(); virtual s32 f1(); virtual s32 f2(); virtual s32 f3(); virtual s32 f4(); virtual s32 f5(); virtual s32 f6(); virtual s32 f7(); };
    /* Compute a UI/state result from tracked/flag fields and a related object's vtable query. */
    s32 *trackedIdPtr;
    s32 matchesCellId;
    u32 stateCode;
    void *relatedObj;
    trackedIdPtr = *(s32 **)((char *)widget + 0x264);
    if (trackedIdPtr == 0) return 0;
    matchesCellId = (*(s32 *)((char *)widget + 0x260) == *trackedIdPtr);
    if (*(u8 *)((char *)widget + 0x18) != 0)
        stateCode = (u32)(matchesCellId != 0) + 2;
    else
        stateCode = (u32)(matchesCellId != 0);
    relatedObj = *(void **)((char *)widget + 0x244);
    if (((Obj7 *)relatedObj)->f5() == 3 && stateCode == 3) stateCode = 1;
    if (*(u8 *)((char *)widget + 0x1B) == 0) stateCode = 4;
    return stateCode;
}

extern char lbl_8033DAF8[];
extern "C" void Abend_Log(const char *, ...);
extern "C" void *pushIdentityUIContext(void);
/* Build a "RotImage" widget: install its vtable, resolve its named image (aborting if
 * missing), take a fresh identity draw context, centre the region on the widget's
 * layout box, and place the region from the widget's current f28() time at half scale. */
extern "C" void *constructRotImage(void *obj, void *resource) {
    #define ROT_IMAGE_VTABLE   rotImageVtable
    #define ROT_IMAGE_ERR_MSG  lbl_8033DAF8   /* "RotImage: couldn't find image %s!" */
    #define ROT_IMAGE_HALF     floatHalf   /* 0.5f */

    class RotImage { public:
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
        virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
        virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
        virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
        virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24();
        virtual void f25(); virtual void f26(); virtual void f27(); virtual s32 f28();
        s32 left; s32 top; s32 right; s32 bottom; u8 pad14[0x230];
        s32 imageHandle; void *region; f32 centredX; f32 centredY; f32 heightDiff; f32 startTime; s32 count;
    };
    register RotImage *image = (RotImage *)obj;
    constructUiWidgetFromLayout();
    *(void **)image = ROT_IMAGE_VTABLE;
    if ((image->imageHandle = ((s32 (*)(void *))gxGetImageArt)((u8 *)resource + 0x40)) == 0)
        Abend_Log(ROT_IMAGE_ERR_MSG, (u8 *)((u32)resource + 0x40));
    image->region = pushIdentityUIContext();
    screenToCentered(&image->centredX, &image->centredY, image->left, image->top);
    image->heightDiff = (f32)(image->bottom - image->top);
    struct { f32 value; } scaleStorage;
    f32 &factor = scaleStorage.value;
    f32 elapsedNow;
    elapsedNow = (f32)image->f28();
    factor = ROT_IMAGE_HALF;
    image->startTime = elapsedNow;
    *(f32 *)((u8 *)image->region + 0x24) = image->centredX + elapsedNow * factor;
    *(f32 *)((u8 *)image->region + 0x28) = image->centredY - image->heightDiff * factor;
    image->count = *(s32 *)((u8 *)resource + 0x9C);
    return obj;

    #undef ROT_IMAGE_VTABLE
    #undef ROT_IMAGE_ERR_MSG
    #undef ROT_IMAGE_HALF
}

/* fn_80128668 frees a C++ "new" object via MemFreeRing (alloc source id 3).
 * A project-wide rename is blocked (265 units reference it, over the 15-unit
 * limit), so alias it locally, matching src/auto/text_80179D08_.c. */
#define freeCppObject fn_80128668

/* Deleting destructor of the RotImage widget: release its identity UI region
 * (+0x248) and image art (+0x244), clear both fields, run the base widget
 * destructor, and free the object when deleting. */
extern "C" void *destroyRotImage(void *widget, s32 deleting) {
    if (widget != 0) {
        void *region = *(void **)((u8 *)widget + 0x248);
        *(void **)widget = rotImageVtable;
        if (region != 0)
            uiContextRelease(region);
        *(void **)((u8 *)widget + 0x248) = 0;

        void *imageHandle = *(void **)((u8 *)widget + 0x244);
        if (imageHandle != 0)
            releaseImageArt(imageHandle);
        *(volatile u32 *)((u8 *)widget + 0x244) = 0;

        register void *self = widget;
        Widget_dtor(self, 0);
        if (deleting > 0)
            freeCppObject(self);
    }
    return widget;
}

#undef freeCppObject

extern "C" void buildEulerRotationMatrix(void *, f32 *, s32, f32, f32, f32);
extern "C" void mat33Mul(void *, void *, void *);
extern "C" f32 lbl_805634E4;
extern "C" f32 oneScalar;
extern "C" extern f64 lbl_805634B8;
#pragma push
#pragma processor reset
#pragma scheduling reset
/* Update a "RotImage" widget each frame: reset its UI region (+0x248) to an identity
 * matrix, spin it about Z by (elapsed/30) * count, re-centre it from centredX/Y with
 * half-scale drifts of startTime (+0x258) and heightDiff (+0x254), then draw the image
 * art (+0x244) into a context combined with the current one. */
extern "C" void updateRotImage(void *obj) {
    class RotImage { public:
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
        virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
        virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
        virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
        virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24();
        virtual void f25(); virtual void f26(); virtual void f27(); virtual s32 f28();
        s32 left; s32 top; s32 right; s32 bottom; u8 pad14[0x230];
        s32 imageHandle; void *region; f32 centredX; f32 centredY; f32 heightDiff; f32 startTime; s32 count;
    };
    register RotImage *image = (RotImage *)obj;
    u8 scratch[0x70];
    f32 timeScale = getActiveTimeSeconds() / 30.0f;
    f32 *matrix = (f32 *)image->region;
    f32 zero;
    f32 one;
    f32 x;
    f32 drift;
    f32 half;
    f32 y;
    f32 heightDrift;

    one = 1.0f;
    zero = 0.0f;
    matrix[0] = one;
    matrix[1] = zero;
    matrix[2] = zero;
    matrix[3] = zero;
    matrix[4] = one;
    matrix[5] = zero;
    matrix[6] = zero;
    matrix[7] = zero;
    matrix[8] = one;
    matrix[9] = zero;
    matrix[10] = zero;
    matrix[11] = zero;

    f32 spin = timeScale * (f32)image->count;
    *(f32 *)(scratch + 0x00) = zero;
    *(f32 *)(scratch + 0x04) = zero;
    *(f32 *)(scratch + 0x08) = spin;

    {
        void *region = image->region;
        ((void (*)(void *, void *))buildEulerRotationMatrix)(scratch + 0x0c, scratch);
        mat33Mul(region, scratch + 0x0c, region);
    }

    drift = image->startTime;
    half = floatHalf;
    x = image->centredX;
    drift *= half;
    x += drift;
    *(f32 *)((u8 *)image->region + 0x24) = x;

    heightDrift = image->heightDiff;
    y = image->centredY;
    heightDrift *= half;
    y -= heightDrift;
    *(f32 *)((u8 *)image->region + 0x28) = y;

    if (image->imageHandle != 0) {
        s32 value = getCurrentUIContext();
        UIContext_combine(scratch + 0x30, (s32)image->region, value);
        pushUIContext(scratch + 0x30);
        f32 a = image->startTime;
        f32 b = image->heightDiff;
        gxDrawPicture(image->imageHandle, 0, -a * floatHalf, b * floatHalf, zeroScalar, a, b);
        popUIContext();
    }
}
#pragma pop

#pragma push
#pragma opt_common_subs off
#pragma processor 750
extern "C" s32 fn_8023512C(s32);
#pragma push
#pragma scheduling 603
extern "C" void *fn_80226CBC(void *arg0, void *arg1) {
    u8 *self = (u8 *)arg0;
    u8 *arg = (u8 *)arg1;
    char *base = sWidgetNotifyOldDataTag;
    f32 x, y, z;
    ((void *(*)(void *, void *))constructUiWidgetFromLayout)(arg0, arg1);
    *(void **)self = &lbl_8033E038;
    *(f32 *)(self + 0x250) = (f32)(*(s32 *)(self + 0x10) - *(s32 *)(self + 8));
    *(f32 *)(self + 0x254) = (f32)((Vf78 *)self)->get();
    s32 type = *(s32 *)(arg + 0x9C);
    *(s32 *)(self + 0x258) = type;
    if (type < 0 || type > 15) Abend_Log(base + 0x2A4, type);
    if (*(s32 *)(self + 0x258) == 0 || *(s32 *)(self + 0x258) == 1) {
        if (!lbl_8055EFBC) {
            lbl_8055EFBC = 1;
            Abend_Log(sGTextFormat, base + 0x2D0);
        }
        if (*(s32 *)(self + 0x258) == 0) *(s32 *)(self + 0x258) = 4;
        else *(s32 *)(self + 0x258) = 7;
    }
    char *name = base + 0x328;
    *(s32 *)(self + 0x244) = ArtSetGet((s32)name);
    if (!*(s32 *)(self + 0x244)) Abend_Log(base + 0x338, name);
    if (*(s32 *)(self + 0x244) && countArtSetEntries(*(s32 *)(self + 0x244)) != 15) {
        Abend_Log(base + 0x368, name, countArtSetEntries(*(s32 *)(self + 0x244)));
        releaseArtSet(*(void **)(self + 0x244));
        *(s32 *)(self + 0x244) = 0;
    }
    *(u8 *)(self + 0x260) = 0;
    *(s32 *)(self + 0x25C) = 0;
    memcpy(&x, arg + 0xA4, 4);
    memcpy(&y, arg + 0xA8, 4);
    memcpy(&z, arg + 0xAC, 4);
    f32 lim = *(f32 *)s_floatEpsilon;
    if (! (lim >= (f32)__fabs((double)x)) || ! (lim >= (f32)__fabs((double)y)) || ! (lim >= (f32)__fabs((double)z)))
        applyPictureEulerRotation(self, x, y, z);
    return self;
}
extern "C" { __declspec(section ".data") extern char lbl_8033E038; }
extern "C" void releaseArtSet(void *);
extern "C" void *destroyPictureWidget(void *self, s32 shouldDelete) {
    /* Deleting destructor: restore vtable lbl_8033E038, release optional resource at +0x25C when flag +0x260 is set (uiContextRelease), release object at +0x244 (releaseArtSet) and clear it, run base destructor destroyWidgetBase, then free if shouldDelete > 0. */
    if (self != 0) {
        *(void **)self = &lbl_8033E038;
        if (*(u8 *)((u8 *)self + 0x260) != 0)
            uiContextRelease(*(void **)((u8 *)self + 0x25C));
        void *artSet = *(void **)((u8 *)self + 0x244);
        if (artSet != 0)
            releaseArtSet(artSet);
        *(volatile s32 *)((u8 *)self + 0x244) = 0;
        destroyWidgetBase(self, 0);
        if (shouldDelete > 0)
            fn_80128668(self);
    }
    return self;
}

extern "C" void drawPictureWidget(void *arg0) {
    /* Virtual draw for the picture widget: optionally push a temporary UI context
       built from the widget's matrix context, convert the box to screen-centre
       coordinates, and draw the selected picture from its art set scaled. */
    struct PictureWidget {
        u8 pad0[4];
        s32 width;
        s32 height;
        u8 pad1[0x238];
        void *artSet;
        f32 x;
        f32 y;
        f32 heightScale;
        f32 widthScale;
        s32 pictureIndex;
        s32 matrixContext;
        u8 hasMatrix;
    };
    u8 matrixScratch[0x40];
    PictureWidget *widget = (PictureWidget *)arg0;

    if (widget->hasMatrix != 0) {
        UIContext_combine(matrixScratch, widget->matrixContext, getCurrentUIContext());
        pushUIContext(matrixScratch);
    }
    screenToCentered(&widget->x, &widget->y, widget->width, widget->height);
    if (widget->artSet != 0 && widget->pictureIndex >= 0 && widget->pictureIndex < 0xF) {
        drawPictureScaled((s32)widget->artSet, widget->pictureIndex, -1,
                    widget->x, widget->y, zeroScalar, widget->widthScale, widget->heightScale);
    }
    if (widget->hasMatrix != 0) {
        popUIContext();
    }
}

#pragma push
#pragma processor 750
#pragma scheduling on
/* Give the picture widget a rotation: mark it as having a matrix (+0x260), create an identity UI context (+0x25C), convert the degree Euler angles to radians, build the rotation matrix and combine it into the context. */ extern "C" void applyPictureEulerRotation(void *widget, f32 x, f32 y, f32 z) {
    f32 scratch[11];
    f32 radians[3];
    *(u8 *)((u8 *)widget + 0x260) = 1;
    *(void **)((u8 *)widget + 0x25C) = pushIdentityUIContext();
    radians[0] = 0.017453292f * x;
    radians[1] = 0.017453292f * y;
    radians[2] = 0.017453292f * z;
    void *context = *(void **)((u8 *)widget + 0x25C);
    ((void (*)(void *, void *, f32, f32))buildEulerRotationMatrix)(&scratch[0], &radians[0], radians[0], radians[1]);
    mat33Mul(context, &scratch[0], context);
}
#pragma pop
/* Constructor of a ColorBackground widget - the flat textured panel the menus
 * draw behind their items (its own error string names the class).
 * Runs the base widget constructor, installs this class's vtable and caches the
 * widget box (+4/+8/+0xC/+0x10 = left/top/right/bottom) as a screen-centre
 * position and a size:
 *   +0x244,+0x248  f32  box top-left, relative to the screen centre
 *   +0x24C         f32  width  (the base class's virtual getter, vtable +0x78)
 *   +0x250         f32  height (bottom - top)
 *   +0x254         s32  texture handle loaded from the descriptor's name at +0x40
 *   +0x258         f32  fade time in seconds: the descriptor's count at +0x9C / 10
 *   +0x25C         f32  time of this construction (the draw handler's "last frame")
 *   +0x260         ptr  identity UI matrix the panel is drawn through
 *   +0x264         u8   1 while the panel is fading in
 *   +0x268         f32  alpha, 0..1
 *   +0x26C         f32  texture scroll offset
 *   +0x270         u8   scroll direction, from the descriptor's flag at +0xB0
 * fn_802272D4 is the draw/update handler that animates these. */
/* Constructs a ColorBackground widget: runs the base widget constructor, installs the ColorBackground vtable, and caches the widget box as a screen-centre position/size plus a texture slot, fade timing, alpha and scroll state. */ extern "C" void *ColorBackgroundCtor(void *widgetMem, void *descriptor) {
#define Widget_ctor              constructUiWidgetFromLayout
#define ColorBackground_vtable   lbl_8033DFB4
#define Screen_toCentre          screenToCentered
#define LoadTexture              RegisterTextureByName
#define ReportError              Abend_Log
#define NoTextureMsg             lbl_8033DC20 /* "Widget: ColorBackground can't find texture" */
#define FadeTime_divisor         pulsePixels /* 10.0f: descriptor count -> seconds */
#define Time_inSeconds           getActiveTimeSeconds
#define UiMatrix_identity        pushIdentityUIContext
    u8 *self = (u8 *)widgetMem;
    u8 *widgetDesc = (u8 *)descriptor;

    ((void (*)(void *, void *))Widget_ctor)(widgetMem, descriptor);
    *(void **)self = ColorBackground_vtable;

    Screen_toCentre((f32 *)(self + 0x244), (f32 *)(self + 0x248),
                    *(s32 *)(self + 4), *(s32 *)(self + 8));
    *(f32 *)(self + 0x250) =
        (f32)(*(s32 *)(self + 0x10) - *(s32 *)(self + 8));

    *(f32 *)(self + 0x24c) = (f32)((VfObj *)self)->vf28();

    *(s32 *)(self + 0x254) = -1;
    if (widgetDesc + 0x40 != 0)
        *(s32 *)(self + 0x254) = LoadTexture((void *)(widgetDesc + 0x40), 0);

    s32 textureSlot = *(s32 *)(self + 0x254);
    if (textureSlot == -2)
        goto report;
    if (textureSlot == -1)
        goto report;
    goto next;
report:
    ReportError(NoTextureMsg);
next:
    u32 fadeFrameCount = *(u32 *)(widgetDesc + 0x9c);
    *(f32 *)(self + 0x258) = (f32)fadeFrameCount / FadeTime_divisor;
    *(f32 *)(self + 0x25c) = Time_inSeconds();
    *(void **)(self + 0x260) = UiMatrix_identity();
    *(u8 *)(self + 0x264) = 1;
    register f32 zero = 0.0f;
    *(f32 *)(self + 0x268) = zero;
    *(f32 *)(self + 0x26c) = zero;
    if (*(s32 *)(widgetDesc + 0xb0) != 0)
        *(u8 *)(self + 0x270) = 1;
    else
        *(u8 *)(self + 0x270) = 0;
    return self;
#undef Widget_ctor
#undef ColorBackground_vtable
#undef Screen_toCentre
#undef LoadTexture
#undef ReportError
#undef NoTextureMsg
#undef FadeTime_divisor
#undef Time_inSeconds
#undef UiMatrix_identity
}
#pragma scheduling on

#pragma pop
/* Destroy a ColorBackground widget: vtable, UI matrix context and texture handle, then the base widget destructor and optional free. */ extern "C" void *destroyColorBackground(void *widget, s32 freeWidget) {
    /* Widget destructor: reinstall vtable lbl_8033DFB4, release the buffer at +0x260
       and the handle at +0x254, run the base destructor, then free on request. */
    if (widget != 0) {
        *(void **)widget = &lbl_8033DFB4;
        uiContextRelease(*(void **)((u8 *)widget + 0x260));
        s32 textureHandle = *(s32 *)((u8 *)widget + 0x254);
        if (textureHandle != -2 && textureHandle != -1)
            ((void (*)(int))releaseTextureRef)(textureHandle);
        *(s32 *)((u8 *)widget + 0x254) = -1;
        destroyWidgetBase(widget, 0);
        if (freeWidget > 0)
            fn_80128668(widget);
    }
    return widget;
}

extern "C" f32 floatHalf;
extern "C" f32 highlightFadeSeconds;
extern "C" f32 lbl_805634FC;
extern "C" f32 lbl_80563560;
#pragma dont_inline off
extern "C" void fn_802272D4(void *arg0) {
    struct LocalRot {
        static inline void mul(f32 *m, RotV3 *src, RotV3 *dst) {
            if (dst == src) {
                f32 x = src->x, y = src->y, z = src->z;
                f32 m10 = m[3], m00 = m[0];
                f32 m11 = m[4], m01 = m[1];
                f32 m12 = m[5], m02 = m[2];
                f32 m20 = m[6], m21 = m[7], m22 = m[8];
                f32 rx = z * m20 + (x * m00 + y * m10);
                f32 ry = z * m21 + (x * m01 + y * m11);
                f32 rz = z * m22 + (x * m02 + y * m12);
                dst->x = rx;
                dst->y = ry;
                dst->z = rz;
            } else {
                f32 m10 = m[3], m00 = m[0], m20 = m[6];
                dst->x = src->z * m20 + (src->x * m00 + src->y * m10);
                f32 m11 = m[4], m01 = m[1], m21 = m[7];
                dst->y = src->z * m21 + (src->x * m01 + src->y * m11);
                f32 m12 = m[5], m02 = m[2], m22 = m[8];
                dst->z = src->z * m22 + (src->x * m02 + src->y * m12);
            }
        }
    };
    u8 *p = (u8 *)arg0;
    f32 sp2C[9];
    RotV3 v;
    RotV3 r;
    RotV3 t;
    f32 now = getActiveTimeSeconds();
    s32 id = *(s32 *)(p + 0x254);
    if (id != -2 && id != -1) {
        f32 d = (now - *(f32 *)(p + 0x25C)) / *(f32 *)(p + 0x258);
        if (*(u8 *)(p + 0x264) != 0) {
            f32 tmp = *(f32 *)(p + 0x268) + d;
            *(f32 *)(p + 0x268) = tmp;
            if (tmp > 1.0f) {
                *(f32 *)(p + 0x268) = 1.0f;
                *(u8 *)(p + 0x264) = 0;
            }
        } else {
            f32 tmp = *(f32 *)(p + 0x268) - d;
            *(f32 *)(p + 0x268) = tmp;
            if (tmp < 0.0f) {
                *(f32 *)(p + 0x268) = 0.0f;
                *(u8 *)(p + 0x264) = 1;
            }
        }
        f32 *m = *(f32 **)(p + 0x260);
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f; m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f; m[9] = 0.0f; m[10] = 0.0f; m[11] = 0.0f;
        v.z = 0.0f;
        v.x = (f32)-screenWidthPx * 0.5f;
        v.y = (f32)-screenHeightPx * 0.5f;
        m = *(f32 **)(p + 0x260);
        LocalRot::mul(m, (RotV3 *)(u32)&v, (RotV3 *)(u32)&r);
        m[9] += r.x; m[10] += r.y; m[11] += r.z;
        if (*(u8 *)(p + 0x270) != 0) {
            *(f32 *)(p + 0x26C) = *(f32 *)(p + 0x26C) - (now - *(f32 *)(p + 0x25C)) / 30.0f;
        } else {
            *(f32 *)(p + 0x26C) = *(f32 *)(p + 0x26C) + (now - *(f32 *)(p + 0x25C)) / 25.0f;
        }
        v.x = 0.0f; v.y = 0.0f; v.z = *(f32 *)(p + 0x26C);
        void *h = *(void **)(p + 0x260);
        ((void (*)(void *, f32 *))buildEulerRotationMatrix)(sp2C, &v.x);
        mat33Mul(h, sp2C, h);
        v.x = (f32)screenWidthPx / 2.0f;
        v.y = (f32)screenHeightPx / 2.0f;
        v.z = 0.0f;
        m = *(f32 **)(p + 0x260);
        LocalRot::mul(m, (RotV3 *)(u32)&v, (RotV3 *)(u32)&t);
        m[9] += t.x; m[10] += t.y; m[11] += t.z;
        *(f32 *)(*(u8 **)(p + 0x260) + 0x30) = 0.3f + 0.7f * *(f32 *)(p + 0x268);
        pushUIContext(*(void **)(p + 0x260));
        ((void (*)(f32, f32, f32, f32, f32, f32, f32, f32, s32, s32))drawTexturedQuad)(*(f32 *)(p + 0x244), *(f32 *)(p + 0x248), *(f32 *)(p + 0x24C), *(f32 *)(p + 0x250), 0.0f, 0.0f, 1.0f, 1.0f, *(s32 *)(p + 0x254), -1);
        ((void (*)(f32, f32, f32, f32, f32, f32, f32, f32, s32, s32))drawTexturedQuad)(*(f32 *)(p + 0x244) - (f32)screenWidthPx, *(f32 *)(p + 0x248), *(f32 *)(p + 0x24C), *(f32 *)(p + 0x250), 0.0f, 0.0f, 1.0f, 1.0f, *(s32 *)(p + 0x254), -1);
        ((void (*)(f32, f32, f32, f32, f32, f32, f32, f32, s32, s32))drawTexturedQuad)(*(f32 *)(p + 0x244), *(f32 *)(p + 0x248) - (30.0f + (f32)screenHeightPx), *(f32 *)(p + 0x24C), *(f32 *)(p + 0x250), 0.0f, 0.0f, 1.0f, 1.0f, *(s32 *)(p + 0x254), -1);
        ((void (*)(f32, f32, f32, f32, f32, f32, f32, f32, s32, s32))drawTexturedQuad)(*(f32 *)(p + 0x244) - (f32)screenWidthPx, *(f32 *)(p + 0x248) - (30.0f + (f32)screenHeightPx), *(f32 *)(p + 0x24C), *(f32 *)(p + 0x250), 0.0f, 0.0f, 1.0f, 1.0f, *(s32 *)(p + 0x254), -1);
        popUIContext();
    }
    *(f32 *)(p + 0x25C) = now;
}
extern "C" void drawBoxFill(s32 imageSet, f32 x, f32 y, f32 width, f32 height) {
    /* Filled UI box: the (x,y)-(x+width,y-height) rect drawn twice - a light
     * 0x40FFFFFF wash, then a 0x99000000 dark overlay.  imageSet (the widget's
     * border art set, used by drawBoxBorder) is not needed for the fill. */
    ((void (*)(s32, f32, f32, f32, f32, f32))drawSolidRect)(
        0x40FFFFFF, x, y, x + width, y - height, zeroScalar);
    ((void (*)(s32, f32, f32, f32, f32, f32))drawSolidRect)(
        0x99000000, x, y, x + width, y - height, zeroScalar);
}
#pragma pop
extern "C" void drawPictureScaled(s32, s32, s32, f32, f32, f32, f32, f32);
#pragma scheduling invalid_target
#pragma processor 750
extern "C" void drawBoxBorder(s32 imageSet, f32 x, f32 y, f32 width, f32 height) {
    /* Tile an art set's border frames around the rectangle (x, y, width, height):
     * repeat the top and bottom edge frames across its width, the left and right
     * edge frames down its height (stretching the last frame to fit), then place
     * the four corner frames. */
    if (imageSet) {
        {
            f32 pos = zeroScalar;
            s32 frame = 8;
            while (pos < width) {
                f32 frameWidth = getPictureWidth(imageSet, frame);
                if (frameWidth - 1.0f < width - pos) {
                    drawPicture(imageSet, frame, x + pos, y, zeroScalar);
                } else {
                    drawPictureScaled(imageSet, frame, -1, x + pos, y, zeroScalar, width - pos, getPictureHeight(imageSet, frame));
                }
                pos += frameWidth - 1.0f;
                if (++frame >= 10)
                    frame = 8;
            }
        }
        {
            f32 pos = zeroScalar;
            s32 frame = 10;
            f32 frameHeight = getPictureHeight(imageSet, 10);
            f32 yPos = frameHeight + (y - height);
            while (pos < width) {
                f32 frameWidth = getPictureWidth(imageSet, frame);
                if (frameWidth - 1.0f < width - pos) {
                    drawPicture(imageSet, frame, x + pos, yPos, zeroScalar);
                } else {
                    drawPictureScaled(imageSet, frame, -1, x + pos, yPos, zeroScalar, width - pos, frameHeight);
                }
                pos += frameWidth - 1.0f;
                if (++frame >= 12)
                    frame = 10;
            }
        }
        {
            f32 pos = zeroScalar;
            s32 frame = 4;
            while (pos < height) {
                f32 frameHeight = getPictureHeight(imageSet, frame);
                if (frameHeight - 1.0f < height - pos) {
                    drawPicture(imageSet, frame, x, y - pos, zeroScalar);
                } else {
                    drawPictureScaled(imageSet, frame, -1, x, y - pos, zeroScalar, getPictureWidth(imageSet, frame), height - pos);
                }
                pos += frameHeight - 1.0f;
                if (++frame >= 6)
                    frame = 4;
            }
        }
        {
            f32 pos = zeroScalar;
            s32 frame = 4;
            f32 xPos = (x + width) - getPictureWidth(imageSet, 4);
            while (pos < height) {
                f32 frameHeight = getPictureHeight(imageSet, frame);
                if (frameHeight - 1.0f < height - pos) {
                    drawPicture(imageSet, frame, xPos, y - pos, zeroScalar);
                } else {
                    drawPictureScaled(imageSet, frame, -1, xPos, y - pos, zeroScalar, getPictureWidth(imageSet, frame), height - pos);
                }
                pos += frameHeight - 1.0f;
                if (++frame >= 8)
                    frame = 6;
            }
        }
        drawPicture(imageSet, 0, x - twoScalar, twoScalar + y, zeroScalar);
        drawPicture(imageSet, 1, (twoScalar + (x + width)) - getPictureWidth(imageSet, 1), twoScalar + y, zeroScalar);
        drawPicture(imageSet, 2, x - twoScalar, ((y - height) - twoScalar) + getPictureHeight(imageSet, 2), zeroScalar);
        y = ((y - height) - twoScalar) + getPictureHeight(imageSet, 3);
        drawPicture(imageSet, 3, (twoScalar + (x + width)) - getPictureWidth(imageSet, 3), y, zeroScalar);
    }
}

/* Draw the box background: a filled wash plus the tiled border art for the same rectangle. */ extern "C" void drawBoxBackground(s32 imageSet, f32 x, f32 y, f32 width, f32 height) {
    /* Draw a filled background and its border for the same rectangle. */
    drawBoxFill(imageSet, x, y, width, height);
    drawBoxBorder(imageSet, x, y, width, height);
}

/* Construct a TabItemBox: run the base widget layout init, install its vtable, load the tab_box.art artwork set, and log an error if it is missing. */ extern "C" void *constructTabItemBox(void *object) {
    /* Construct a TabItemBox object: run base init, install its vtable, load box artwork, and warn on failure. */
    s32 artSet;
    void *vtable;

    constructUiWidgetFromLayout();
    vtable = gTabItemBoxVtable;
    *(void **)object = vtable;
    artSet = ((s32 (*)(void *, void *))ArtSetGet)(sTabBoxArtName, gTabItemBoxVtable);
    *(s32 *)((u8 *)object + 0x244) = artSet;
    if (artSet == 0)
        Abend_Log(sTabBoxArtLoadFailMsg);
    return object;
}

/* Destructor-like cleanup: installs vtable, releases owned object at +0x244, runs base destructor, optionally frees self. */
/* TabItemBox destructor: reinstalls the class vtable, releases the owned box art set at +0x244, runs the base widget destructor, and frees the object when the delete flag is set. */ extern "C" void *destroyTabItemBox(void *widget, s32 deletingFlag) {
    s32 artSet;
    if (widget) {
        artSet = *(s32 *)((u8 *)widget + 0x244);
        *(void ***)widget = gTabItemBoxVtable;
        if (artSet)
            releaseArtSet((void *)artSet);
        *(s32 *)((u8 *)widget + 0x244) = 0;
        destroyWidgetBase(widget, 0);
        if (deletingFlag > 0)
            fn_80128668(widget);
    }
    return widget;
}

#pragma scheduling reset
/* Draw the TabItemBox widget: convert its on-screen rectangle to centred draw
 * coordinates, then fill and border it with its box art set (+0x244). */
extern "C" void drawTabItemBox(void *self) {
    /* vtable shape of the TabItemBox class (gTabItemBoxVtable); slot 0x78 gives the box width. */
    class TabItemBoxVtable {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual s32 getBoxWidth();
        virtual void v29(); virtual void v30(); virtual void v31();
        virtual s32 At88(s32);
    };
    f32 drawX;
    f32 drawY;
    screenToCentered(&drawX, &drawY, *(s32 *)((char *)self + 4), *(s32 *)((char *)self + 8));
    drawBoxBackground(*(s32 *)((char *)self + 0x244), drawX, drawY,
                (f32)((TabItemBoxVtable *)self)->getBoxWidth(),
                (f32)(*(s32 *)((char *)self + 0x10) - *(s32 *)((char *)self + 8)));
}
/* Construct a TopTabDisplay tab-slider widget: base widget setup from descriptor bounds, store the entry string table (+0x248) and label override (+0x24C), set the pre-centred flag (+0x244) when the descriptor's font selection is 1, then load the uifnt.gtx font (+0x250), top_tab.art (+0x254) and tab_box.art (+0x258) art sets, logging an abnormal-end message when a resource fails. */ extern "C" void *constructTopTabDisplay(void *widget, s32 stringTable, void *descriptor, s32 labelOverride) {
    /* Initialize this UI widget: run base setup, store vtable/config fields, load resources and log on failure. */
    char *base = sWidgetNotifyOldDataTag;
    s32 resource;

    ((void *(*)(void *, void *))constructUiWidgetFromLayout)(widget, descriptor);
    *(s32 *)((u8 *)widget + 0x248) = stringTable;
    *(void **)widget = TopTabDisplayVTable;
    *(s32 *)((u8 *)widget + 0x24C) = labelOverride;
    resource = *(s32 *)((u8 *)descriptor + 0xB0);
    *(u8 *)((u8 *)widget + 0x244) = (s8)((resource - 1) == 0);
    resource = ((s32 (*)(const char *, s32))loadFontTexture)(base + 0x20C, resource);
    *(s32 *)((u8 *)widget + 0x250) = resource;
    if (resource == 0)
        Abend_Log(base + 0x408);
    resource = ((s32 (*)(const char *))ArtSetGet)(base + 0x42C);
    *(s32 *)((u8 *)widget + 0x254) = resource;
    if (resource == 0)
        Abend_Log(base + 0x438);
    resource = ((s32 (*)(const char *))ArtSetGet)(base + 0x3D4);
    *(s32 *)((u8 *)widget + 0x258) = resource;
    if (resource == 0)
        Abend_Log(base + 0x3E0);
    return widget;
}

/* TopTabDisplay destructor: release the font texture (+0x250) and top_tab/tab_box art sets (+0x254/+0x258), run the base widget destructor, and free self when deleteFlag is set. */ extern "C" void *destructTopTabDisplay(void *self, s32 deleteFlag) {
    if (self != 0) {
        s32 fontTexture = *(s32 *)((u8 *)self + 0x250);
        *(void **)self = TopTabDisplayVTable;
        if (fontTexture != 0) {
            releaseFontBlock((void *)fontTexture);
        }
        s32 topTabArt = *(s32 *)((u8 *)self + 0x254);
        *(s32 *)((u8 *)self + 0x250) = 0;
        if (topTabArt != 0) {
            releaseArtSet((void *)topTabArt);
        }
        s32 tabBoxArt = *(s32 *)((u8 *)self + 0x258);
        *(s32 *)((u8 *)self + 0x254) = 0;
        if (tabBoxArt != 0) {
            releaseArtSet((void *)tabBoxArt);
        }
        *(s32 *)((u8 *)self + 0x258) = 0;
        destroyWidgetBase(self, 0);
        if (deleteFlag > 0) {
            fn_80128668(self);
        }
    }
    return self;
}

extern "C" s32 stringListGetCount(s32);
extern "C" s32 stringTableGetLastEntry(s32);
extern "C" s32 stringTableGetEntry(s32, s32);
extern "C" void drawBoxFill(s32, f32, f32, f32, f32);
extern f32 twoScalar;
extern f32 lbl_80563564;
extern f32 lbl_80563568;
extern f32 lbl_8056356C;
extern f32 lbl_80563570;
extern f32 lbl_80563574;
extern f32 lbl_80563578;
#pragma push
#pragma ppc_psq_save off
#pragma scheduling invalid_target
extern "C" void drawTabItemSlider(void *arg0)
{
  /* Draws this tab-item slider widget: first the entry dots (art picture 0 before
   * each dot, picture 1 stretched to the entry's text width and picture 2 after it)
   * starting at the widget's screen position, then the filled track (picture 5)
   * between its two end arrows (pictures 3 and 4) with the current entry's label
   * centred on it, and the border art set around the whole thing.
   *   +0x244 u8   nonzero: the position is already centred, skip screenToCentered
   *   +0x248      string table holding the entries (count and last index)
   *   +0x24C      label override for the track; 0 = use the last entry's glyph
   *   +0x250      font the entries are measured and drawn with
   *   +0x254      art set of the dots, arrows and track
   *   +0x258      art set of the border */
  if ((((*((s32 *) (((u8 *) arg0) + 0x250))) == 0) || ((*((s32 *) (((u8 *) arg0) + 0x254))) == 0)) || ((*((s32 *) (((u8 *) arg0) + 0x258))) == 0)) return;
  {
    f32 dotWidth = getPictureWidth(*((s32 *) (((u8 *) arg0) + 0x254)), 0);
    f32 gapWidth = getPictureWidth(*((s32 *) (((u8 *) arg0) + 0x254)), 2);
    f32 dotHeight = getPictureHeight(*((s32 *) (((u8 *) arg0) + 0x254)), 1);
    s32 lastEntry = stringTableGetLastEntry(*((s32 *) (((u8 *) arg0) + 0x248)));
    f32 negDotHeight = -dotHeight;
    f32 rowX = -259.0f;
    f32 rowY = 207.0f;
    if ((*((u8 *) (((u8 *) arg0) + 0x244))) == 0)
    {
      screenToCentered(&rowX, &rowY, *((s32 *) (((u8 *) arg0) + 4)), *((s32 *) (((u8 *) arg0) + 8)));
      rowX -= -32.0f;
      rowY -= negDotHeight;
    }
    s32 entryCount = stringListGetCount(*((s32 *) (((u8 *) arg0) + 0x248)));
    bool multiEntry = (entryCount > 1);
    f32 dotX = 2.0f + rowX;
    if (multiEntry)
    {
      for (s32 index = 0; index < entryCount; index++)
      {
        bool isLastEntry = (index == lastEntry);
        s32 glyph = stringTableGetEntry(*((s32 *) (((u8 *) arg0) + 0x248)), index);
        f32 glyphWidth = getTextWidth(*((s32 *) (((u8 *) arg0) + 0x250)), glyph, 1.0f);
        f32 entryWidth = (0.0f > glyphWidth) ? 0.0f : glyphWidth;
        f32 y = rowY;
        drawPicture(*((s32 *) (((u8 *) arg0) + 0x254)), 0, dotX, y, 0.0f);
        dotX += dotWidth;
        drawPictureScaled(*((s32 *) (((u8 *) arg0) + 0x254)), 1, -1, dotX, y, 0.0f, entryWidth, dotHeight);
        f32 textX = dotX + (entryWidth / 2.0f);
        f32 textY = y - (dotHeight / 2.0f);
        drawTextLine((char *) glyph, *((s32 *) (((u8 *) arg0) + 0x250)), (isLastEntry) ? (-1) : (0xFF707070), 0x14, textX, textY, 1.0f, 0.0f, 1.0f);
        dotX += entryWidth;
        drawPicture(*((s32 *) (((u8 *) arg0) + 0x254)), 2, dotX, y, 0.0f);
        dotX += 9.0f + gapWidth;
      }
    }
    f32 trackX = -32.0f + rowX;
    f32 trackBottom = rowY + negDotHeight;
    f32 fillWidth;
    f32 trackWidth;
    f32 penX;
    f32 trackHeight;
    f32 labelX;
    f32 leftArrowWidth;
    f32 trackY;
    fillWidth = (f32) ((VfObj *) arg0)->vf28();
    trackY = (rowY - dotHeight) - 7.0f;
    leftArrowWidth = getPictureWidth(*((s32 *) (((u8 *) arg0) + 0x254)), 3);
    f32 rightArrowWidth = getPictureWidth(*((s32 *) (((u8 *) arg0) + 0x254)), 4);
    f32 arrowsWidth = (multiEntry) ? (leftArrowWidth + rightArrowWidth) : 0.0f;
    trackWidth = fillWidth - arrowsWidth;
    trackHeight = getPictureHeight(*((s32 *) (((u8 *) arg0) + 0x254)), 5);
    ((void (*)(f32, f32, f32, f32)) drawBoxFill)(trackX, rowY - dotHeight, fillWidth, (f32) ((*((s32 *) (((u8 *) arg0) + 0x10))) - (*((s32 *) (((u8 *) arg0) + 8)))));
    penX = trackX;
    if (multiEntry)
    {
      drawPicture(*((s32 *) (((u8 *) arg0) + 0x254)), 3, trackX, trackY, 0.0f);
      penX = trackX + leftArrowWidth;
    }
    drawPictureScaled(*((s32 *) (((u8 *) arg0) + 0x254)), 5, -1, penX, trackY, 0.0f, trackWidth, trackHeight);
    labelX = penX + (0.5f * trackWidth);
    s32 label = *((s32 *) (((u8 *) arg0) + 0x24C));
    label = (label != 0) ? label : stringTableGetEntry(*((s32 *) (((u8 *) arg0) + 0x248)), lastEntry);
    drawTextLine((char *) label, *((s32 *) (((u8 *) arg0) + 0x250)), -1, 0x14, labelX, (5.0f + trackY) - (0.5f * trackHeight), 1.2f, 0.0f, 1.0f);
    if (multiEntry)
    {
      penX += trackWidth;
      drawPicture(*((s32 *) (((u8 *) arg0) + 0x254)), 4, penX, trackY, 0.0f);
    }
    drawBoxBorder(*((s32 *) (((u8 *) arg0) + 0x258)), trackX, trackBottom, fillWidth, (f32) ((*((s32 *) (((u8 *) arg0) + 0x10))) - (*((s32 *) (((u8 *) arg0) + 8)))));
  }
}
#pragma pop
#pragma push
#pragma small_data off
extern "C" char sTabBoxArtName[];
extern "C" char sTabBoxArtLoadFailMsg[];
extern "C" void *gTabItemBoxVtable[];
#pragma pop

/* Constructs the SW2 movie widget: runs the base layout constructor, installs
 * gMovieWidgetVTable, attaches an external animation handle (movieId) or
 * allocates and initializes an owned 0x18-byte "SW2Movie" animation state
 * (owned flag at +0x248), then loads the animation from the layout's name at +0x40. */
extern "C" void *initMovieWidget(void *widget, void *layout, s32 movieId) {
    s32 anim;
    constructUiWidgetFromLayout();
    *(s32 *)((u8 *)widget + 0x244) = 0;
    *(void **)widget = gMovieWidgetVTable;
    *(u8 *)((u8 *)widget + 0x248) = 0;
    if (movieId) {
        *(s32 *)((u8 *)widget + 0x244) = movieId;
    } else {
        anim = operatorNew(0x18, kSw2MovieClassName);
        if (anim)
            anim = resetAnimState();
        *(s32 *)((u8 *)widget + 0x244) = anim;
        *(u8 *)((u8 *)widget + 0x248) = 1;
    }
    loadSw2Animation(*(s32 *)((u8 *)widget + 0x244), (u8 *)layout + 0x40);
    return widget;
}

/* SW2 movie widget deleting destructor: unload the SWF animation, free the animation
 * state this widget owns (+0x248 flag), then run the base Widget destructor and free
 * the widget itself when deletingFlag > 0. */
extern "C" void *destroyMovieWidget(void *widget, s32 deletingFlag) {
    if (widget) {
        *(void **)widget = gMovieWidgetVTable;
        unloadSw2Animation(*(s32 *)((u8 *)widget + 0x244));
        if (*(u8 *)((u8 *)widget + 0x248))
            deleteSw2MovieState(*(s32 *)((u8 *)widget + 0x244), 1);
        *(s32 *)((u8 *)widget + 0x244) = 0;
        register void *self = widget;
        Widget_dtor(self, 0);
        if (deletingFlag > 0)
            Mem_freeObject(widget);
    }
    return widget;
}

// Draw the current frame of the SWF animation this UI element owns (state handle at +0x244).
/* Draw the current frame of the SWF animation this UI element owns (state handle at +0x244). */ extern "C" void drawElementSw2Animation(void *element){drawSw2Animation(*(s32*)((u8*)element+0x244));}

extern "C" void advanceAnimationFrame(s32);
// Advance the SWF animation this UI element owns (state handle at +0x244) to its next frame.
/* Advance the SWF animation this UI widget owns (state handle at +0x244) to its next frame. */ extern "C" void advanceOwnedWidgetAnimation(void *widget){advanceAnimationFrame(*(s32*)((u8*)widget+0x244));}

/* Constructor of an SWF-animation UI element: runs the base layout constructor, then stores the animation state handle (+0x244), installs sSwfElementVtable and stores the extra state pointer (+0x248). */ extern "C" void *initSwfElement(void *element, void *layout, s32 animState, s32 statePtr)
{
    /* Constructor/init: runs base constructUiWidgetFromLayout(obj, config) via the file's no-arg macro,
     * stores value244 at +0x244, installs vtable sSwfElementVtable, stores value248 at +0x248. */
    constructUiWidgetFromLayout();
    *(s32 *)((u8 *)element + 0x244) = animState;
    *(void **)element = sSwfElementVtable;
    *(s32 *)((u8 *)element + 0x248) = statePtr;
    return (void *)((char *)element + 0);
}

extern "C" void drawPictureByKey(s32, s32, s32, s32, s32, s32);
extern "C" void drawSolidRect(s32, s32, f32, f32, f32, f32, f32);
extern "C" void drawSwfElement(void *element) {
    /* Per-frame draw of an SWF-animation UI element: converts its screen
       position to the screen-centred space, reads the extra state word the
       element's +0x248 pointer refers to, then draws the animation handle at
       +0x244 with the element's width and height, or, when the element owns no
       animation, a filled rectangle of the same bounds. */
    f32 x, y;
    s32 stateValue;
    s32 *statePtr;
    screenToCentered(&x, &y, *(s32 *)((u8 *)element + 4), *(s32 *)((u8 *)element + 8));
    statePtr = *(s32 **)((u8 *)element + 0x248);
    stateValue = statePtr ? *statePtr : 0;
    if (*(s32 *)((u8 *)element + 0x244) != 0) {
        drawPictureByKey(*(s32 *)((u8 *)element + 0x244), stateValue, (s32)x, (s32)y,
                    ((Vf78 *)element)->get(),
                    *(s32 *)((u8 *)element + 0x10) - *(s32 *)((u8 *)element + 8));
        return;
    }
    drawSolidRect(0x8FAFBFCF, *(s32 *)((u8 *)element + 8), x, y,
                x + (f32)((Vf78 *)element)->get(),
                y - (f32)(*(s32 *)((u8 *)element + 0x10) - *(s32 *)((u8 *)element + 8)),
                zeroScalar);
}

#pragma push
#pragma fp_contract on
/* Initialize a widget that displays a spinning 3D model: build its base, install the widget vtable, then allocate an owned ModelView subobject with an identity transform, an mrModel handle from config when present, and a spin speed of 2*pi / item count. */ extern "C" void *initSpinningModelWidget(void *widget, void *config, s32 field244) {
    void *modelView;
    u32 itemCount;

    /* Initialize a spinning 3D-model-view text widget: install its vtable,
       clear its state, and allocate the ModelView subobject it owns at +0x268.
       The subobject gets an identity transform, an mrModel handle loaded from
       config (+0x40) when present, and a spin speed of 2*pi / item count. */
    constructUiWidgetFromLayout();
    *(s32 *)((u8 *)widget + 0x244) = field244;
    *(void **)((u8 *)widget + 0x268) = 0;
    *(void **)widget = sJ2DTextBoxVtable;
    *(u8 *)((u8 *)widget + 0x26C) = 0;
    memset((u8 *)widget + 0x248, 0, 0x20);

    modelView = (void *)operatorNew(0x40, lbl_8033DCE8);
    if (modelView != 0) {
        f32 initialSpin = zeroScalar;
        f32 identityZero, identityOne;
        *(void **)modelView = modelViewVtable;
        *(s32 *)((u8 *)modelView + 4) = -1;
        *(f32 *)((u8 *)modelView + 0x38) = initialSpin;
        *(f32 *)((u8 *)modelView + 0x3C) = initialSpin;
        if (isResourceRegistered((u8 *)config + 0x40) != 0)
            *(s32 *)((u8 *)modelView + 4) = mrModelCreateFromPath((void *)((s32)config + 0x40), 0, 0);

        itemCount = *(u32 *)((u8 *)config + 0x9C);
        if (itemCount != 0) {
            f32 denominator = (f32)itemCount;
            f32 spinSpeed = lbl_805634D8 / denominator;
            *(f32 *)((u8 *)modelView + 0x3C) = spinSpeed;
        }

        identityOne = oneScalar;
        identityZero = zeroScalar;
        *(f32 *)((u8 *)modelView + 8) = identityOne;
        *(f32 *)((u8 *)modelView + 0xC) = identityZero;
        *(f32 *)((u8 *)modelView + 0x10) = identityZero;
        *(f32 *)((u8 *)modelView + 0x14) = identityZero;
        *(f32 *)((u8 *)modelView + 0x18) = identityOne;
        *(f32 *)((u8 *)modelView + 0x1C) = identityZero;
        *(f32 *)((u8 *)modelView + 0x20) = identityZero;
        *(f32 *)((u8 *)modelView + 0x24) = identityZero;
        *(f32 *)((u8 *)modelView + 0x28) = identityOne;
        *(f32 *)((u8 *)modelView + 0x2C) = identityZero;
        *(f32 *)((u8 *)modelView + 0x30) = identityZero;
        *(f32 *)((u8 *)modelView + 0x34) = identityZero;
    }

    *(void **)((u8 *)widget + 0x268) = modelView;
    *(u8 *)((u8 *)widget + 0x26C) = 1;
    return widget;
}
#pragma pop
extern "C" void *memset(void *, int, unsigned long);
extern "C" void *sJ2DTextBoxVtable[];
/* deleteCppObject: fn_80128668 wraps MemFreeRing(object, 3) for C++ delete; its rename is blocked (253 units). */
#define deleteCppObject fn_80128668
extern "C" s32 deleteObjectIfFlaggedAndReturn(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) deleteCppObject((void *)object);
    return object;
}

/* Construct a J2DTextBox widget: base layout, the text-box vtable, model view at 0x268 and state cleared. */ extern "C" void *constructJ2DTextBox(void *textBox, s32 unused, s32 modelView, s32 field244) {
    /* Initialize a J2DTextBox-derived widget with its model view and default state. */
    constructUiWidgetFromLayout();
    *(s32 *)((u8 *)textBox + 0x244) = field244;
    *(s32 *)textBox = (s32)sJ2DTextBoxVtable;
    *(s32 *)((u8 *)textBox + 0x268) = modelView;
    *(u8 *)((u8 *)textBox + 0x26C) = 0;
    memset((u8 *)textBox + 0x248, 0, 0x20);
    return textBox;
}

extern "C" void *__dt__10J2DTextBoxFv(void *self, s32 shouldDelete) {
    /* J2DTextBox destructor: release owned subobject (+0x268) if flagged (+0x26C), chain to base destructor, and optionally delete. */
    if (self != 0) {
        u8 ownsSubObject = *(u8 *)((u8 *)self + 0x26C);
        *(void ***)self = (void **)&sJ2DTextBoxVtable;
        if (ownsSubObject != 0) {
            void *subObject = *(void **)((u8 *)self + 0x268);
            if (subObject != 0) ((VfObjCall *)subObject)->vf2(1);
            *(void **)((u8 *)self + 0x268) = 0;
        }
        destroyWidgetBase(self, 0);
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}

/* Forward vf2 (vtable slot 0x10) to the child object held at +0x268. */
/* Forwards J2DTextBox virtual vf1 (vtable slot 0xC) to the child display subobject at +0x268 via its vf2 (vtable slot 0x10). */ extern "C" void forwardChildWidgetHook0x10(void *widget) {
    ((VfObj *)*(void **)((u8 *)widget + 0x268))->vf2();
}

extern "C" void spinningModelViewSlot10Stub(void) {
    /* Empty no-op at vtable slot +0x10 of the SpinningModelView vtable (modelViewVtable),
       between modelViewReload (+0xC) and fn_8022A210 (+0x14); compiles to a bare 'blr'. */
}

#pragma push
#pragma scheduling invalid_target
extern "C" void updateTextBoxText(void *widget) {
    /* If the source string (+0x244) differs from the cached text (+0x248),
     * copy up to 0x20 bytes into the cache (null-terminating on truncation),
     * then notify the display subobject (+0x268, vtable slot at 0xC). Finally
     * refresh the display via updateTextBoxDisplay with the frame delta time. */
    class CopyDispatch {
    public:
        virtual void v0();
        virtual void copy(char *);
    };
    struct Object {
        u8 pad[0x244];
        char *source;
        char text[0x20];
        CopyDispatch *dispatch;
    };
    Object *object = (Object *)widget;
    if (object->source != 0 && stricmp(object->text, object->source) != 0) {
        u8 c;
        char *source = object->source;
        s32 count = 0x20;
        char *destination = object->text;
        goto copy_loop;
    count_loop:
        count--;
        if (count > 0) goto copy_loop;
        destination[-1] = 0;
        goto copy_done;
    copy_loop:
        c = *source++;
        *destination++ = c;
        if ((s8)c != 0) goto count_loop;
    copy_done:
        object->dispatch->copy(object->text);
    }
    updateTextBoxDisplay((s32)object, getFrameDeltaTime());
}
#pragma pop
extern "C" f32 getFrameDeltaTime(void);
extern "C" void updateTextBoxDisplay(s32, f32);
extern "C" void DrawList_saveViewport(void *, s32, s32, s32, s32);
extern "C" void HomeMenu_applySavedFade(s32);
extern "C" void DrawList_restoreViewport(void *, s32);
/* Callback wrapper: invoke updateTextBoxDisplay on the given object (passed as a raw
 * pointer), supplying the global float setting returned by getFrameDeltaTime(). */
/* Widget virtual-method wrapper: refresh the text box display with the frame delta time. */ extern "C" void updateTextBoxWidget(s32 widget) {
    updateTextBoxDisplay(widget, getFrameDeltaTime());
}

/* Forward vf4() to the child VfObj stored at +0x268 of the given container. */
/* Forwards the vf4() virtual call (vtable slot 0x18) to the child VfObj stored at +0x268 of the container. */ extern "C" void forwardChildWidgetHook0x18(void *container) {
    void *child = *(void **)((u8 *)container + 0x268);
    ((VfObj *)child)->vf4();
}

/* Empty no-op virtual method in the J2DTextBox widget vtable; compiles to a bare blr. */ extern "C" void emptyTextBoxWidgetVtableMethod(void) {
}

/* J2DTextBox draw routine: save the draw viewport from the widget's params
 * (mode +0x270, viewport +0x274..0x27C), apply the saved fade, draw the child
 * display subobject (+0x268, vf5), then restore the viewport. */
extern "C" void renderTextBox(void *textBox) {
    s32 mode = *(s32 *)((u8 *)textBox + 0x270);
    s32 savedState[2];
    DrawList_saveViewport(savedState, mode, *(s32 *)((u8 *)textBox + 0x274),
        *(s32 *)((u8 *)textBox + 0x278), *(s32 *)((u8 *)textBox + 0x27C));
    HomeMenu_applySavedFade(2);
    ((VfObj *)*(void **)((u8 *)textBox + 0x268))->vf5();
    DrawList_restoreViewport(savedState, -1);
}

#pragma processor 750
extern "C" void updateTextBoxDisplay(s32 arg0, f32 farg0) {
    f32 saved_arg = farg0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f4;
    f32 var_f4_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r30;
    s32 temp_r3;
    s32 temp_r4;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r4;
    s32 var_r7;
    s32 got;

    var_f4 = oneScalar;
    temp_f0 = ((f32)*(s32 *)(arg0 + 4) - zeroScalar) / lbl_8056357C;
    var_f4 = var_f4 < temp_f0 ? temp_f0 : var_f4;
    var_f4 = var_f4 > zeroScalar ? zeroScalar : var_f4;
    var_r4 = sScreenWidth - 2;
    temp_r0 = (s32)(zeroScalar + (var_f4 * ((f32)sScreenWidth - zeroScalar)));
    var_r4 = temp_r0 < var_r4 ? temp_r0 : var_r4;
    *(s32 *)(arg0 + 0x270) = var_r4;

    var_f4_2 = oneScalar;
    temp_f0_2 = ((f32)*(s32 *)(arg0 + 8) - zeroScalar) / lbl_80563580;
    var_f4_2 = var_f4_2 < temp_f0_2 ? temp_f0_2 : var_f4_2;
    var_f4_2 = var_f4_2 > zeroScalar ? zeroScalar : var_f4_2;
    var_r0 = sScreenHeight - 2;
    temp_r4 = (s32)(zeroScalar + (var_f4_2 * ((f32)sScreenHeight - zeroScalar)));
    var_r0 = temp_r4 < var_r0 ? temp_r4 : var_r0;
    *(s32 *)(arg0 + 0x274) = var_r0;

    temp_r30 = sScreenWidth;
    got = ((Vf78 *)arg0)->get();
    temp_f1 = ((f32)temp_r30 * (f32)got) / lbl_8056357C;
    if (temp_f1 < zeroScalar) {
        var_f0 = temp_f1 - floatHalf;
    } else {
        var_f0 = floatHalf + temp_f1;
    }
    var_r0_2 = temp_r30 - *(s32 *)(arg0 + 0x270);
    temp_r3 = (s32)var_f0;
    if (temp_r3 < var_r0_2)
        var_r0_2 = temp_r3;
    *(s32 *)(arg0 + 0x278) = var_r0_2;

    temp_f1_2 = ((f32)sScreenHeight * (f32)(*(s32 *)(arg0 + 0x10) - *(s32 *)(arg0 + 8))) / lbl_80563580;
    if (temp_f1_2 < zeroScalar) {
        var_f0_2 = temp_f1_2 - floatHalf;
    } else {
        var_f0_2 = floatHalf + temp_f1_2;
    }
    var_r7 = sScreenHeight - *(s32 *)(arg0 + 0x274);
    temp_r0_2 = (s32)var_f0_2;
    if (temp_r0_2 < var_r7)
        var_r7 = temp_r0_2;
    *(s32 *)(arg0 + 0x27C) = var_r7;
    ((Vf14Apply *)*(void **)(arg0 + 0x268))->apply(
        *(s32 *)(arg0 + 0x270), *(s32 *)(arg0 + 0x274),
        *(s32 *)(arg0 + 0x278), saved_arg);
}
// Forward vf6() to the TruckIface stored at offset 0x268 of the given widget.
/* Forward vf6 (TruckIface vtable slot 0x20) to the TruckIface stored at +0x268 of the widget. */ extern "C" void forwardTruckIfaceHook0x20(void *widget) {
    TruckIface *iface = *(TruckIface **)((u8 *)widget + 0x268);
    iface->vf6();
}

/* Default no-op virtual for this TruckIface widget: returns 0.  Sits among
   the vf6()/vf7() forwarding methods, supplying a zero for a query the base
   interface leaves unimplemented. */
/* Default no-op menu handler: returns 0 (nothing handled); neighbouring handlers return 1 when they consume a key. */ extern "C" s32 widgetQueryDefaultReturnsZero(void) { return 0; }

// Forward vf7() to the TruckIface stored at offset 0x268 of the given widget.
/* Forwards the vf7() virtual call (TruckIface vtable slot 0x24) to the TruckIface stored at +0x268 of the widget. */ extern "C" void forwardTruckIfaceHook0x24(void *widget) {
    TruckIface *iface = *(TruckIface **)((u8 *)widget + 0x268);
    iface->vf7();
}

/* Default no-op virtual in the TruckIface widget dispatch table (compiles to a
   bare return), alongside the vf6()/vf7() forwarding methods. */
/* modelViewVtable slot +0x24: no behaviour in this build (bare return). */ extern "C" void modelViewSlot24Stub(void) { }

/* clipImageHalvesHorizontal - switch to the canvas, then intersect its clip rect
   with the side-by-side halves of the image region at (x, y) (split at half of
   `width`, rounded like the vertical twin), saving and restoring the clip around
   each piece; the ROM keeps no draw call, so only the canvas switch persists. */
extern "C" void clipImageHalvesHorizontal(s32 canvas, s32 image, s32 x, s32 y, s32 width, s32 unused) {
    s32 savedRect;
    s32 imageHeight;
    s32 midX;
    u32 halfRounded;

    gxCanvasSwitch(canvas);
    saveCanvasClipRect((void *)canvas, &savedRect);
    gxGetImageWidth(image);
    imageHeight = gxGetImageHeight(image);
    halfRounded = (u32)width >> 31;
    halfRounded += (u32)width;
    midX = x + ((s32)halfRounded >> 1);
    clipCanvasToRect((void *)canvas, x, y, midX, y + imageHeight);
    restoreCanvasClipRect((void *)canvas, &savedRect);
    clipCanvasToRect((void *)canvas, midX, y, x + width, y + imageHeight);
    restoreCanvasClipRect((void *)canvas, &savedRect);
}

extern "C" void saveCanvasClipRect(void *, void *);
extern "C" void restoreCanvasClipRect(void *, void *);
extern "C" void clipCanvasToRect(void *, s32, s32, s32, s32);
/* Switch to the canvas, then intersect its clip rect with the top and bottom halves of the image region at (x,y) of size width x height (split at half of height), saving/restoring the clip around each piece; the ROM keeps no draw call, so only the canvas switch persists. */ extern "C" void clipImageHalvesVertical(s32 canvas, s32 image, s32 x, s32 y, s32 height, s32 unused) {
    /* Draw an image in two clipped pieces split vertically at the midpoint of arg4, saving/restoring the draw rectangle around each piece. */
    s32 savedRect;
    s32 imageWidth;
    s32 imageHeight;
    s32 midY;
    u32 halfRounded;

    gxCanvasSwitch(canvas);
    saveCanvasClipRect((void *)canvas, &savedRect);
    imageWidth = gxGetImageWidth(image);
    imageHeight = gxGetImageHeight(image);
    halfRounded = (u32)height >> 31;
    halfRounded += (u32)height;
    midY = y + ((s32)halfRounded >> 1);
    clipCanvasToRect((void *)canvas, x, y, x + imageHeight, midY);
    restoreCanvasClipRect((void *)canvas, &savedRect);
    clipCanvasToRect((void *)canvas, x, midY, x + imageWidth, y + height);
    restoreCanvasClipRect((void *)canvas, &savedRect);
}

/* Pack a screen-grid (column, row) position into a unique element id, 1000 columns per row. */
extern "C" s32 packCellId(s32 column, s32 row) {
    return column + row * 1000;
}

extern "C" void *destroyTextWidget(void *, unsigned int);
extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_80228F4C(void *archive, int shouldDelete) {
    /* Destruct this MemorySoundArchive variant (via destroyTextWidget base
     * destructor), deleting the object when shouldDelete > 0. */
    if (archive != 0) {
        destroyTextWidget(archive, 0);
        if (shouldDelete > 0) fn_80128668(archive);
    }
    return archive;
}

/* nw4hbm::snd::MemorySoundArchive deleting destructor: tears down base sound-archive state via destroyWidgetBase, then frees storage when deletingFlag > 0. (rename_symbol unavailable for mangled/game symbols) */
extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_80228FA4(void *object, int deletingFlag) {
    if (object != 0) {
        destroyWidgetBase(object, 0);
        if (deletingFlag > 0) fn_80128668(object);
    }
    return object;
}

/* Scalar deleting destructor for nw4hbm::snd::MemorySoundArchive: runs the base
 * subobject destructor (destroyWidgetBase, deletingFlag 0) and, when deletingFlag > 0,
 * frees the object (fn_80128668 = operator delete, mode 3). Returns this_. */
extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_80228FFC(void *this_, int deletingFlag) {
    if (this_ != 0) {
        destroyWidgetBase(this_, 0);
        if (deletingFlag > 0) fn_80128668(this_);
    }
    return this_;
}

/* Destroys a DisposeCallbackManager's base list (via destroyWidgetBase) and, if requested, frees the object storage. */
extern "C" void* __dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_80229054(
    void* this_, s32 deleteFlag) {
    if (this_) {
        if (this_ != NULL) {
            destroyWidgetBase(this_, 0);
        }

        if (deleteFlag > 0) {
            fn_80128668(this_);
        }
    }
    return this_;
}

/* Deleting destructor for nw4hbm::snd::detail::DisposeCallbackManager. */
extern "C" void* __dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_802290B0(
    void* this_, s32 deletingFlag) {
    if (this_) {
        if (this_ != NULL) {
            destroyWidgetBase(this_, 0);
        }

        if (deletingFlag > 0) {
            fn_80128668(this_);
        }
    }
    return this_;
}

/* Deleting destructor for nw4hbm::snd::detail::DisposeCallbackManager. */
extern "C" void* __dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_8022910C(
    void* this_, s32 deletingFlag) {
    if (this_) {
        if (this_ != NULL) {
            destroyWidgetBase(this_, 0);
        }

        if (deletingFlag > 0) {
            fn_80128668(this_);
        }
    }
    return this_;
}

/* nw4hbm::snd::detail::DisposeCallbackManager destructor helper:
 * destroys the base/subobject when non-null, then optionally frees storage. */
extern "C" void* __dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_80229168(
    void* this_, s32 flag) {
    if (this_) {
        if (this_ != NULL) {
            destroyWidgetBase(this_, 0);
        }

        if (flag > 0) {
            fn_80128668(this_);
        }
    }
    return this_;
}

/* nw4hbm::snd::detail::DisposeCallbackManager destructor helper:
 * destroys the base/subobject when non-null, then optionally frees storage. */
extern "C" void* __dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_802291C4(
    void* object, s32 shouldDelete) {
    if (object) {
        if (object != NULL) {
            destroyWidgetBase(object, 0);
        }

        if (shouldDelete > 0) {
            fn_80128668(object);
        }
    }
    return object;
}

extern "C" void *__dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_80229220(void *self, s32 deletingFlag) {
    /* nw4hbm::snd::detail::DisposeCallbackManager deleting destructor: run cleanup, then free storage if requested. */
    if (self) {
        if (self != NULL) {
            destroyWidgetBase(self, 0);
        }

        if (deletingFlag > 0) {
            fn_80128668(self);
        }
    }
    return self;
}

/* nw4hbm::snd::detail::DisposeCallbackManager destructor helper:
 * destroys the base/subobject when non-null, then optionally frees storage. */
extern "C" void* __dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_8022927C(
    void* this_, s32 flag) {
    if (this_) {
        if (this_ != NULL) {
            destroyWidgetBase(this_, 0);
        }

        if (flag > 0) {
            fn_80128668(this_);
        }
    }
    return this_;
}

/* Scalar deleting destructor for nw4hbm::snd::MemorySoundArchive: runs the base
 * subobject destructor (destroyWidgetBase, deletingFlag 0) and, when deletingFlag > 0,
 * frees the object (fn_80128668 = operator delete, mode 3). Returns this_. */
extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_802292D8(void *this_, int deletingFlag) {
    if (this_ != 0) {
        destroyWidgetBase(this_, 0);
        if (deletingFlag > 0) fn_80128668(this_);
    }
    return this_;
}

extern "C" void *__dt__Q46nw4hbm2ut6detail12LinkListImplFv(void *, unsigned int);
extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_80229330(void *self, int shouldDelete) {
    /* Destroy an embedded LinkListImpl subobject and optionally delete storage. */
    if (self != 0) {
        __dt__Q46nw4hbm2ut6detail12LinkListImplFv(self, 0);
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}

extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_80229388(void *self, int shouldDelete) {
    /* Scalar deleting destructor: destroy base/subobject, then free storage when requested. */
    if (self != 0) {
        destroyGridMenuWidget(self, 0);
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}

/* nw4hbm::snd::detail::DisposeCallbackManager scalar deleting destructor.
 * Destroys the subobject via destroyWidgetBase when non-null, then frees storage
 * with fn_80128668 (operator delete, mode 3) if deletingFlag > 0. */
extern "C" void* __dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_802293E0(
    void* thisPtr, s32 deletingFlag) {
    if (thisPtr) {
        if (thisPtr != NULL) {
            destroyWidgetBase(thisPtr, 0);
        }

        if (deletingFlag > 0) {
            fn_80128668(thisPtr);
        }
    }
    return thisPtr;
}

/* nw4hbm::snd::detail::DisposeCallbackManager destructor helper:
 * destroys the base/subobject when non-null, then optionally frees storage. */
extern "C" void* __dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_8022943C(
    void* this_, s32 flag) {
    if (this_) {
        if (this_ != NULL) {
            destroyWidgetBase(this_, 0);
        }

        if (flag > 0) {
            fn_80128668(this_);
        }
    }
    return this_;
}

extern "C" void *__dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_80229498(void *self, s32 deletingFlag) {
    /* nw4hbm::snd::detail::DisposeCallbackManager deleting destructor: run cleanup, then free storage if requested. */
    if (self) {
        if (self != NULL) {
            destroyWidgetBase(self, 0);
        }

        if (deletingFlag > 0) {
            fn_80128668(self);
        }
    }
    return self;
}

/* Deleting destructor for nw4hbm::snd::detail::DisposeCallbackManager. */
extern "C" void* __dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_802294F4(
    void* this_, s32 deletingFlag) {
    if (this_) {
        if (this_ != NULL) {
            destroyWidgetBase(this_, 0);
        }

        if (deletingFlag > 0) {
            fn_80128668(this_);
        }
    }
    return this_;
}

#pragma dont_inline on
/* Deleting destructor for nw4hbm::snd::detail::DisposeCallbackManager. */
extern "C" void* __dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_80229550(
    void* self, s32 deletingFlag) {
    if (self) {
        if (self != NULL) {
            destroyGridMenuWidget(self, 0);
        }

        if (deletingFlag > 0) {
            fn_80128668(self);
        }
    }
    return self;
}
#pragma dont_inline reset
extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_802295AC(void *this_, int flag) {
    /* nw4hbm::snd::MemorySoundArchive scalar-deleting destructor (802295AC):
       if non-null, run the base destructor destroyWidgetBase(this_, 0), then free
       storage with the deleting operator fn_80128668 when flag > 0. Returns
       this_. */
    if (this_ != 0) {
        destroyWidgetBase(this_, 0);
        if (flag > 0) fn_80128668(this_);
    }
    return this_;
}

/* Turn this widget's text scroll back off by clearing the scroll-enabled byte at
 * +0x24C that setTextScrollOrigin sets and applyTextScrollOffset tests. */
extern "C" void clearTextScrollFlag(void *widget) {
    *(u8 *)((u8 *)widget + 0x24C) = 0;
}

/* Intentional no-op: do-nothing default pre-draw hook in the widget/layout code. */ extern "C" void doNothingWidgetCallback(void) {
    /* Default widget-manager callback: does nothing (paired with the
       always-true predicate widgetManagerAlwaysTruePredicate in the default callback set). */
}

/* Default widget-manager callback: an always-true predicate, reporting success to its caller. */
/* Default widget-manager callback: an always-true predicate, reporting success to its caller. */ extern "C" u32 widgetManagerAlwaysTruePredicate(void) { return 1; }

/* Default widget-manager callback: does nothing (paired with the always-true predicate widgetManagerDefaultPredicateTrue). */ extern "C" void widgetManagerNoopCallback(void) {
    /* Default widget-manager callback: does nothing (paired with the
       always-true predicate widgetManagerDefaultPredicateTrue in the default callback set). */
}

/* Default widget-manager callback: an always-true predicate, reporting success to its caller. */
/* Default widget-manager callback: an always-true predicate, reporting success to its caller. */ extern "C" u32 widgetManagerDefaultPredicateTrue(void) { return 1; }

/* Base widget press hook (vtable slot 0x3C, counterpart of releaseWidgetPress): raise the widget's busy flag at +0x254, then run its update virtual (slot 0x84). */
extern "C" void widgetPressMarkBusyAndUpdate(void *widget) {
    *(u8 *)((u8 *)widget + 0x254) = 1;
    ((VfObj *)widget)->vf31();
}

extern "C" void releaseWidgetPress(void *self) {
    /* Base-widget override for vtable slot 0x40, "pointer released on me": run the
       widget's update virtual (slot 0x84), drop the busy flag its press hook raised
       (+0x254), and then, while the widget is enabled (+0x18) and holds a pending
       result id (+0x25C, any value but the -66666 "no request" sentinel), ask the
       optional veto callback (+0x258) and hand the id to the UI fade loop through
       requestFade. */
    class PendingResultWidget {
    public:
        VfObj obj;              /* 0x00: vtable; slot 0x84 runs the widget update */
        u8 pad_0x04[0x14];
        u8 enabled;             /* 0x18: nonzero while the widget is turned on */
        u8 pad_0x19[0x254 - 0x19];
        u8 busy;                /* 0x254: raised by the press hook, cleared here */
        s32 (*veto)();          /* 0x258: optional veto callback, NULL when unused */
        s32 requestId;          /* 0x25C: pending result id, -66666 when none */
    };
    PendingResultWidget *widget = (PendingResultWidget *)self;
    s32 (*callback)();

    widget->obj.vf31();
    widget->busy = 0;
    if (widget->enabled == 0) return;
    if ((u32)(widget->requestId + 0x20000) == 0xFB96) return;
    callback = widget->veto;
    if (callback != 0) {
        if (callback() == 0) return;
    }
    requestFade((void *)widget->requestId);
}

/* Default widget callback: return the widget's display state (0 inactive, 1 sentinel id at +0x25C, 2 idle, 3 busy), downgrading busy to 1 when the object linked at +0x244 reports state 3. */ extern "C" s32 getWidgetDisplayState(void *widget) {
    /* Return a player/archive state code based on flags and the linked player's f5() result. */
    class Obj5 {
    public:
        virtual s32 f0(); virtual s32 f1(); virtual s32 f2();
        virtual s32 f3(); virtual s32 f4(); virtual s32 f5();
    };
    void *linkedObject;
    u32 displayState;
    if ((u32)(*(s32 *)((u8 *)widget + 0x25C) + 0x20000) != 0xFB96U) {
        if (*(u8 *)((u8 *)widget + 0x18) != 0)
            displayState = (*(u8 *)((u8 *)widget + 0x254) != 0) + 2;
        else
            displayState = 0;
    } else {
        displayState = 1;
    }
    linkedObject = *(void **)((u8 *)widget + 0x244);
    if (((Obj5 *)linkedObject)->f5() == 3 && displayState == 3)
        displayState = 1;
    return displayState;
}

extern "C" void updateWidgetBindings(void *);
/* Turn this widget on: run its virtual update (vf31, vtable slot +0x84), then set its active flag (+0x18). disableWidget is the mirror that clears it. */ extern "C" void enableWidget(void *widgetObj) {
    /* Turns this widget on: runs its virtual update (vtable slot +0x84) and then
     * sets its active flag (+0x18). disableWidget is the mirror that clears it. */
    struct VfWidget {
        VfObj obj;          /* 0x00: vtable; slot +0x84 updates the widget */
        u8 pad_0x4[0x14];
        u8 active;          /* 0x18: nonzero while the widget is turned on */
    };
    VfWidget *widget = (VfWidget *)widgetObj;

    widget->obj.vf31();
    widget->active = 1;
}

/* Turns this widget off: runs its virtual update (vtable slot +0x84) and clears its active flag (+0x18); the mirror of enableWidget. */ extern "C" void disableWidget(void *widgetObj) {
    /* Turns this widget off: runs its virtual update (vtable slot +0x84) and then
     * clears its active flag (+0x18), the mirror image of enableWidget. */
    struct VfWidget {
        VfObj obj;          /* 0x00: vtable; slot +0x84 updates the widget */
        u8 pad_0x4[0x14];
        u8 active;          /* 0x18: nonzero while the widget is turned on */
    };
    VfWidget *widget = (VfWidget *)widgetObj;

    widget->obj.vf31();
    widget->active = 0;
}

#pragma scheduling on
/* If the widget's active/busy flags are set and its optional callback allows it, request a fade for its status value; then update widget bindings. */ extern "C" void requestFadeIfAllowed(void *widget) {
    /* If active/busy flags (+0x257, +0x254, +0x18) are set and the optional callback at +0x258
     * allows it, notifies via requestFade with the status value at +0x25C, then updates tracked slots via updateWidgetBindings. */
    s32 (*callback)(s32);
    if (*(u8 *)((u8 *)widget + 0x257) != 0 &&
        *(u8 *)((u8 *)widget + 0x254) != 0 &&
        *(u8 *)((u8 *)widget + 0x18) != 0) {
        callback = *(s32 (**)(s32))((u8 *)widget + 0x258);
        if (callback == 0 || callback(*(s32 *)((u8 *)widget + 0x25C)) != 0) {
            requestFade((void *)*(s32 *)((u8 *)widget + 0x25C));
        }
    }
    updateWidgetBindings(widget);
}
/* Toggle the boolean byte the widget points at through its +0x254 field: 1 when clear, 0 when set. */ extern "C" void toggleWidgetBoolFlag(void *widget) {
    /* Toggle the boolean flag this widget points to through its +0x254 field:
     * set it to 1 when clear, back to 0 when set. */
    u8 *flag = *(u8 **)((u8 *)widget + 0x254);
    *flag = (u8)((s8)(*flag == 0));
}

/* Turns this VfWidget on (active flag +0x18 = 1), first requesting a redraw (+0x234) when its layout option (+0x1A) is set. */ extern "C" void vfWidgetEnable(void *pWidget) {
    /* Turn this VfWidget on: set its active flag (+0x18) and, when its layout
     * option (+0x1A) is set, mark it dirty (+0x234) so it gets redrawn. */
    if ((*(u8 *)((u8 *)pWidget + 0x1A)) != 0) {
        (*(u8 *)((u8 *)pWidget + 0x234)) = 1;
    }
    (*(u8 *)((u8 *)pWidget + 0x18)) = 1;
}

// Deactivate a UI widget: clear its active flag (+0x18), and if it is still live
// (+0x1A) mark it dirty (+0x234) so the screen redraws it.
/* Deactivate a UI widget: clear its active flag (+0x18) and, if it still tracks a live value (+0x1A), mark it dirty (+0x234) so the screen redraws it. */ extern "C" void deactivateWidget(void *widget) {
    if ((*(u8 *)((u8 *)widget + 0x1A)) != 0) {
        (*(u8 *)((u8 *)widget + 0x234)) = 1;
    }
    (*(u8 *)((u8 *)widget + 0x18)) = 0;
}

/* Field-offset helper: return a pointer to a UI widget's field at +0x258. */ extern "C" s32 widgetField258Ptr(s32 widgetBase) {
    /* Field-offset helper: return a pointer to a UI widget's field at +0x258. */
    return widgetBase + 0x258;
}

/* Widget status query: bit 1 when the widget is active (+0x18), bit 0 when its value byte (+0x254) is nonzero. */ extern "C" s32 getWidgetStatusFlags(void *self) {
    /* Status bits: bit 1 (2) if this widget's active flag (+0x18) is set,
     * bit 0 (1) if the byte pointed to by +0x254 is nonzero. */
    s32 status = 0;
    if (*(u8 *)((char *)self + 0x18) != 0) {
        status = 2;
    }
    return (*(*(u8 **)((char *)self + 0x254)) != 0) | status;
}

/* Return the value at the widget's +0x254 field pointer, or 0 if unset. */ extern "C" int getWidgetFieldValue(void *widget) {
    /* Return the value pointed to by the widget's +0x254 field, or 0 if unset. */
    int *valuePtr = *(int **)((char *)widget + 0x254);
    if (valuePtr != 0) {
        return *valuePtr;
    }
    return 0;
}

/* Empty no-op: a default widget vtable method with no behaviour. */ extern "C" void noopWidgetVTableMethod(void) {
    /* Empty no-op: a default widget vtable method with no behaviour. */
}

/* Empty no-op widget vtable method at 0x802298FC; paired with the no-op at noopWidgetVTableMethod. */ extern "C" void noopWidgetVtableMethodFC(void) {
}

/* Invokes the object's virtual Call callback with both arguments zeroed. */
/* Fires the UI widget's vtable Call notify callback with both arguments zeroed. */ extern "C" void notifyWidgetWithZeroArgs(void *widget) {
    ((Fn80229900VTable *)widget)->Call(0, 0);
}

/* Turn this widget on: run its virtual update (vf31, vtable slot +0x84), then set its active flag (+0x18). disableWidget is the mirror that clears it. */ extern "C" void enableEntryWidget(void *widgetObj) {
    /* Turns this widget on: runs its virtual update (vtable slot +0x84) and then
     * sets its active flag (+0x18), the flag that makes its state queries report
     * the "on" bit and lets its notification callback run.  disableEntryWidget is the
     * mirror image that clears the same flag. */
    struct VfWidget {
        VfObj obj;          /* 0x00: vtable; slot +0x84 updates the widget */
        u8 pad_0x4[0x14];
        u8 active;          /* 0x18: nonzero while the widget is turned on */
    };
    VfWidget *widget = (VfWidget *)widgetObj;

    widget->obj.vf31();
    widget->active = 1;
}

/* Turns this widget off: runs its virtual update (vtable slot +0x84) and clears its active flag (+0x18); the mirror of enableWidget. */ extern "C" void disableEntryWidget(void *widgetObj) {
    /* Turns this widget off: runs its virtual update (vtable slot +0x84) and then
     * clears its active flag (+0x18), the mirror image of enableEntryWidget. */
    struct VfWidget {
        VfObj obj;          /* 0x00: vtable; slot +0x84 updates the widget */
        u8 pad_0x4[0x14];
        u8 active;          /* 0x18: nonzero while the widget is turned on */
    };
    VfWidget *widget = (VfWidget *)widgetObj;

    widget->obj.vf31();
    widget->active = 0;
}

/* Select this entry: if the widget is bound to a cursor slot (+0x254), write its own id (+0x258) into it. */ extern "C" void selectWidgetEntry(void *widget) {
    /* Select this entry: if the widget is bound to a cursor (+0x254), write its own id (+0x258) into it. */
    int *cursor = *(int **)((char *)widget + 0x254);
    if (cursor != 0) {
        *cursor = *(int *)((char *)widget + 0x258);
    }
}

#pragma scheduling invalid_target
/* Widget state query: returns -1 when the bound cursor (+0x254) holds this widget's id (+0x258) (selected), else 2 when the active flag (+0x18) is set, else 0. */ extern "C" s32 queryWidgetState(void *widget) {
    s32 result = 0;
    s32 *p;
    s32 value;
    u32 temp;

    if (*(u8 *)((u8 *)widget + 0x18) != 0)
        result = 2;
    value = 0;
    p = *(s32 **)((u8 *)widget + 0x254);
    if (p != 0) {
        if (*p == *(s32 *)((u8 *)widget + 0x258))
            value = 1;
    }
    temp = ((u32)(-value | value)) >> 31;
    return temp | result;
}
#pragma scheduling reset
/* Dispatch current object range/state to the target callback at +0x244 with args from +0x248/+0x24C/+0x250. */
/* Widget draw method: convert the top edge with vtable slot 0x88, read the current value with slot 0x78, and hand the box (height and converted top) plus the stored args at +0x248/+0x24C/+0x250 to the dispatch callback at +0x244. */ extern "C" void drawBoxViaCallback(void *widget) {
    class LocalObject {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual s32 At78();
        virtual void v29(); virtual void v30(); virtual void v31();
        virtual s32 At88(s32);
    };
    class LocalApply {
    public:
        virtual void v0();
        virtual void Apply(s32, s32, s32, s32, s32, s32);
    };
    s32 top = *(s32 *)((u8 *)widget + 8);
    s32 convertedTop;
    s32 height;
    height = *(s32 *)((u8 *)widget + 0x10) - top;
    convertedTop = ((LocalObject *)widget)->At88(top);
    s32 current = ((LocalObject *)widget)->At78();
    LocalApply *callback = *(LocalApply **)((u8 *)widget + 0x244);
    callback->Apply(*(s32 *)((u8 *)widget + 0x248),
             *(s32 *)((u8 *)widget + 0x24C),
             *(s32 *)((u8 *)widget + 0x250), current, height, convertedTop);
}

extern "C" void *TopTabDisplayVTable[];
extern "C" void *gTabItemBoxVtable[];
extern "C" void releaseFontBlock(void *);
extern "C" void drawBoxBackground(s32, f32, f32, f32, f32);
extern "C" f64 lbl_805634B8;
/* Widget press handler: set the pressed flag (+0x19), mark it dirty if the +0x1A option is set, then invoke Call with the stored arguments (+4/+8). */ extern "C" void pressWidgetAndNotify(void *self) {
    /* Mark the object active (and flag +0x234 when the +0x1A option is set), then dispatch Call with the two stored arguments. */
    register u32 one = 1;
    *(u8 *)((u8 *)self + 0x19) = one;
    if (*(u8 *)((u8 *)self + 0x1A)) {
        *(u8 *)((u8 *)self + 0x234) = one;
    }
    ((Fn80229A94Dispatch *)self)->Call(
        *(s32 *)((u8 *)self + 4),
        *(s32 *)((u8 *)self + 8));
}

/* Select this entry if the widget is bound to a cursor (+0x254): write its id (+0x258) into it. */ extern "C" void selectWidgetEntryIfBound(void *widget) {
    /* Select this entry: if the widget is bound to a cursor (+0x254), write its own id (+0x258) into it. */
    int *cursor = *(int **)((char *)widget + 0x254);
    if (cursor != 0) {
        *cursor = *(int *)((char *)widget + 0x258);
    }
}

/* Default widget-manager callback: an always-true predicate, reporting success to its caller. */
/* Always-true default predicate in the cursor-selection callback set; reports success to its caller. */ extern "C" u32 cursorSelectDefaultPredicateTrue(void) { return 1; }

/* Forward a notify Call through this widget's dispatch target (+0x244) with its two stored arguments (+0x248/+0x24C) plus value1/value2. */ extern "C" void forwardWidgetNotify(void *self, s32 value1, s32 value2) {
    /* Forward a call to this widget's dispatch target with its two stored arguments plus value1/value2. */
    void *dispatch = *(void **)((u8 *)self + 0x244);
    ((WidgetNotifyTarget *)dispatch)->Call(
        *(s32 *)((u8 *)self + 0x248),
        *(s32 *)((u8 *)self + 0x24C),
        value1,
        value2);
}

/* Move this widget relatively by (dx,dy): notify through callWidgetWithOffset's virtual Call at the offset position, then shift the stored position pair (+0x248/+0x24C) by the same delta. */ extern "C" void moveWidgetBy(void *widget, s32 dx, s32 dy) {
    /* Forward (arg1,arg2) via callWidgetWithOffset, then add them to the object's fields at +0x248 and +0x24C. */
    ((void (*)(void *, s32, s32))callWidgetWithOffset)(widget, dx, dy);
    s32 newLeft = *(s32 *)((u8 *)widget + 0x248) + dx;
    s32 newTop = *(s32 *)((u8 *)widget + 0x24C) + dy;
    *(s32 *)((u8 *)widget + 0x24C) = newTop;
    *(s32 *)((u8 *)widget + 0x248) = newLeft;
}

/* Default no-op virtual for this UI widget: returns 0 (unimplemented query). */
/* Default no-op menu handler: returns 0 (nothing handled); neighbouring handlers return 1 when they consume a key. */ extern "C" s32 widgetQueryDefaultReturnsZero2(void) { return 0; }

// Getter: return the 32-bit value this object stores at +0x254 (a bound handle/selection used by UI widgets).
/* Getter: return the 32-bit value this widget stores at +0x254 (its bound cursor handle/selection). */ extern "C" s32 getWidgetCursorHandle(void *widget) {
    return *(s32 *)((u8 *)widget + 0x254);
}

extern "C" char lbl_8033EFF4[];
extern "C" s32 destroyBitmapFont(s32, const char *);
extern "C" void * __dt__Q34Game10MemoryCard8ResourceFv_80229B78(void *arg0, s32 arg1) {
    /* Deleting destructor for the object using vtable lbl_8033EFF4: reset the
       vtable, release the resource handle at +0x348 (destroyBitmapFont), run the base
       destructor (destroyWidgetBase), and delete if arg1 > 0. */
    if (arg0 != 0) {
        *(void **)arg0 = lbl_8033EFF4;
        destroyBitmapFont(*(s32 *)((u8 *)arg0 + 0x348), lbl_8033EFF4);
        destroyWidgetBase(arg0, 0);
        if (arg1 > 0) fn_80128668(arg0);
    }
    return arg0;
}

/*
 * Text pane: bring the drawn string up to date.
 *
 * First flushes the values bound to this pane (updateWidgetBindings() copies every
 * watched block that changed and calls the notification slot for it). Then, if
 * the string the pane was asked to show (this+0x244, a char*) differs from the
 * one it currently draws (the buffer at this+0x248), the new string is copied
 * in, measured in the pane's font (this+0x348) and the pane's bounding box is
 * grown by that width - never less than the pane's own minimum width, from
 * vtable slot 0x78 - and by the font's line height. A pane that is attached to
 * a layout (this+0x1A) marks itself dirty (this+0x234) so it gets redrawn.
 */
/* Refresh the pane's drawn string and resize the pane to fit it when the string changed. */ extern "C" void updateTextPaneText(void *this_) {
    struct TextPaneVTable {
        // Two destructor slots lead this ABI's vtables, so the 29th declared
        // method is the one at 0x78.
        virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
        virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
        virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual s32 getMinWidth();
    };
    updateWidgetBindings(this_);
    char *text = TB(0x244, char *);
    if (strcmp(text, (char *)this_ + 0x248) != 0) {
        strcpy((char *)this_ + 0x248, text);
        s32 textWidth = fontStringWidth(TB(0x348, s32), TB(0x244, s32));
        s32 ownWidth = ((TextPaneVTable *)this_)->getMinWidth();
        if (ownWidth > textWidth)
            textWidth = ownWidth;
        setWidgetEdges(this_, textWidth, fontLineHeight(TB(0x348, s32)));
        if (TB(0x1A, u8) != 0)
            TB(0x234, u8) = 1;
    }
}

/* Widget virtual that returns the address of the widget's watched-state slot at
 * +0x264: the layout binding system writes the value a widget watches (an int,
 * a float or an object pointer, depending on the class) into that slot. */
extern "C" s32 widgetWatchedStateFieldPtr(s32 widget) {
    return widget + 0x264;
}

/* Field-offset helper: return a pointer to a UI widget's field at +0x254. */ extern "C" s32 widgetField254Ptr(s32 widgetBase) {
    /* Return the address of a field at offset 0x254 within a UI widget (base + 0x254). */
    return widgetBase + 0x254;
}

extern "C" s32 widgetCursorHandleFieldOffset(s32);
/* Return the address of the widget's cursor-handle field at offset 0x254 (widget + 0x254). */ extern "C" s32 widgetCursorHandleFieldOffset(s32 widget) {
    /* Return the address of a field at offset 0x254 within a UI widget (base + 0x254). */
    return widget + 0x254;
}

/* Start a UI widget's animation clock: set its animating flag, reset its timer to zero, and mark it dirty if enabled. */ extern "C" void startWidgetAnimation(void *widget) {
    /* Start a UI widget's animation clock: set its animating flag (+0x244),
       restart its timer at zero (+0x248), and mark it dirty (+0x234) so it
       gets redrawn when it is enabled (+0x1A). */
    (*(u8 *)((u8 *)widget + 0x244)) = 1;
    (*(f32 *)((u8 *)widget + 0x248)) = 0.0f;
    if ((*(u8 *)((u8 *)widget + 0x1A)) != 0) {
        (*(u8 *)((u8 *)widget + 0x234)) = 1;
    }
}

extern "C" void stopWidgetAnimation(void *widget) {
    /* Stop a UI widget's animation: clear its animating flag (+0x244) and mark
       it dirty (+0x234) so it gets redrawn when it is enabled (+0x1A). */
    (*(u8 *)((u8 *)widget + 0x244)) = 0;
    if ((*(u8 *)((u8 *)widget + 0x1A)) != 0) {
        (*(u8 *)((u8 *)widget + 0x234)) = 1;
    }
}

extern "C" void gxIsPointInsideImage(void *, s32, s32, s32, s32, void *);
extern "C" f32 zeroScalar;
/* Show a UI widget: set visible flag, reset animation timer, mark dirty when enabled */ extern "C" void showUiWidget(void *widget) {
    /* Show a UI widget: set its visible flag (+0x18), restart its animation
     * timer at zero (+0x248), and mark it dirty (+0x234) so it gets redrawn
     * when it is enabled (+0x1A). */
    (*(u8 *)((u8 *)widget + 0x18)) = 1;
    (*(f32 *)((u8 *)widget + 0x248)) = 0.0f;
    if ((*(u8 *)((u8 *)widget + 0x1A)) != 0) {
        (*(u8 *)((u8 *)widget + 0x234)) = 1;
    }
}
/* Deactivate a UI widget: clear its active flag (+0x18), and if it is still live
 * (+0x1A) mark it dirty (+0x234) so the screen redraws it. */
/* Deactivate a UI widget: clear its active flag (+0x18); if it was live (+0x1A), mark it dirty (+0x234) for redraw. */ extern "C" void deactivateUiWidget(void *widget) {
    *(u8 *)((u8 *)widget + 0x18) = 0;
    if ((s32)*(u8 *)((u8 *)widget + 0x1A) != 0) {
        *(u8 *)((u8 *)widget + 0x234) = 1;
    }
}

#pragma scheduling reset
/* Hit-test a UI widget: translate the screen point into the image at widget+0x250 by subtracting the widget position (+4,+8) and ask gxIsPointInsideImage if it lies inside. */ extern "C" void checkUiWidgetHit(void *widget, s32 screenX, s32 screenY) {
    /* Hit-test a UI widget: translate the screen point into the image held at
     * widget+0x250 by subtracting the widget's position (+4,+8), and ask
     * gxIsPointInsideImage whether the resulting point lies inside that image. */
    void *self = widget;
    widget = *(void **)((u8 *)widget + 0x250);
    gxIsPointInsideImage(widget,
                screenX - *(s32 *)((u8 *)self + 4),
                screenY - *(s32 *)((u8 *)self + 8),
                0,
                *(s32 *)((u8 *)self + 4),
                self);
}
extern "C" s32 widgetField264Ptr(s32);
/* Return the address of the field at offset 0x264 within a UI widget (widget + 0x264). */ extern "C" s32 widgetField264Ptr(s32 widget) {
    /* Field-offset helper: return a pointer to a UI widget's field at +0x264. */
    return widget + 0x264;
}

extern "C" void *__dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_80229D64(void *self, s32 deletingFlag) {
    /* nw4hbm::snd::detail::DisposeCallbackManager deleting destructor: run cleanup, then free storage if requested. */
    if (self) {
        if (self != NULL) {
            destroyWidgetBase(self, 0);
        }

        if (deletingFlag > 0) {
            fn_80128668(self);
        }
    }
    return self;
}

/* Add the 0x268 field offset to a base value (address of the field at +0x268). */
/* Field-offset helper: return a pointer to a UI widget's field at +0x268. */ extern "C" s32 widgetField268Ptr(s32 widgetBase) {
    return widgetBase + 0x268;
}

#pragma peephole off
/* Reset the flags at +0x260/+0x268, then dispatch the virtual Call with both arguments unchanged */ extern "C" void resetStateAndDispatchCall(void *self, s32 unused, s32 value) {
    /* Reset the sound object's bookkeeping flags at +0x260/+0x268, then dispatch
     * its virtual Call with both arguments passed through unchanged. */
    *(u32 *)((u8 *)self + 0x260) = 0;
    *(u8 *)((u8 *)self + 0x268) = 1;
    ((Fn80229DE8Dispatch2 *)self)->Call(unused, value);
}
#pragma peephole reset
/* Reset the object's bookkeeping flags at +0x260 and +0x268, then dispatch its
 * virtual Call with `unused` and `value` reduced by the index span
 * (end - start) plus 3. */
/* Reset the widget's flags at +0x260/+0x268, then dispatch its virtual Call with value reduced by the span (end - start) + 3. */ extern "C" void resetStateAndCallWithSpanOffset(void *self, s32 unused, s32 value) {
    register u32 zero = 0;
    register u32 one = 1;
    s32 start = *(s32 *)((u8 *)self + 8);
    *(u32 *)((u8 *)self + 0x260) = zero;
    s32 end = *(s32 *)((u8 *)self + 0x10);
    *(u8 *)((u8 *)self + 0x268) = one;
    ((Fn80229DE8Dispatch2 *)self)->Call(unused, value - (end - start) - 3);
}

extern "C" void fn_8021E1C8(void *, s32, s32);
/* Delegate to fn_8021E1C8 with value reduced by the object's index span (end - start) plus 3. */
/* Select a list item via fn_8021E1C8 with the value offset by the object's index span (end - start) minus 3. */ extern "C" void selectListItemWithOffset(void *self, s32 unused, s32 value) {
    s32 start = *(s32 *)((u8 *)self + 8);
    s32 end = *(s32 *)((u8 *)self + 0x10);
    fn_8021E1C8(self, unused, value - (end - start) - 3);
}

/* Advance the count/index at +8 of the linked range object at +0x248 by one, saturating it into [0, range+0 - range+4]; increment twin of decrementVisibleRangeCount. */ extern "C" void incrementVisibleRangeCount(void *widget) {
    /* Advance the +8 index of the sub-object stored at +0x248 by one,
     * saturating it into the range [0, (+0)-(+4)]. */
    s32 limit;
    s32 next;
    void *range;

    range = *(void **)((u8 *)widget + 0x248);
    next = *(s32 *)((u8 *)range + 8) + 1;
    *(s32 *)((u8 *)range + 8) = next;
    limit = *(s32 *)((u8 *)range + 0) - *(s32 *)((u8 *)range + 4);
    if (next > limit) {
        *(s32 *)((u8 *)range + 8) = limit;
    }
    if (*(s32 *)((u8 *)range + 8) < 0) {
        *(s32 *)((u8 *)range + 8) = 0;
    }
}

/* Step the visible-range count at +8 of the range object at +0x248 down by one, saturating into [0, limit]; decrement twin of incrementVisibleRangeCount. */ extern "C" void decrementVisibleRangeCount(void *widget) {
    /* Decrement the visible-range count at range+8 by one, clamped to [0, range+0 - range+4]. */
    s32 limit;
    s32 count;
    void *range;

    range = *(void **)((u8 *)widget + 0x248);
    count = *(s32 *)((u8 *)range + 8) - 1;
    *(s32 *)((u8 *)range + 8) = count;
    limit = *(s32 *)((u8 *)range + 0) - *(s32 *)((u8 *)range + 4);
    if (count > limit) {
        *(s32 *)((u8 *)range + 8) = limit;
    }
    if (*(s32 *)((u8 *)range + 8) < 0) {
        *(s32 *)((u8 *)range + 8) = 0;
    }
}

/* Reset a list widget's selection/step result (+0x260) and clear its active flag (+0x268). */ extern "C" void clearListWidgetSelection(void *widget) {
    /* Reset the list widget's selection/step result (+0x260) and its active flag (+0x268). */
    *(u8 *)((char *)widget + 0x268) = 0;
    *(s32 *)((char *)widget + 0x260) = 0;
}

/* Default widget-manager callback: an always-true predicate, reporting success to its caller. */
/* Always-true default predicate in the list-selection callback set; reports success to its caller. */ extern "C" u32 listSelectionDefaultPredicateTrue(void) { return 1; }

/* Default widget-manager callback: an always-true predicate, reporting success to its caller. */
/* Default list-selection callback: an always-true predicate, reporting success to its caller. */ extern "C" u32 listSelectionAlwaysTrueCallback(void) { return 1; }

/* Turn this VfWidget on (duplicate of vfWidgetEnable): set its active flag (+0x18) and, when its layout option (+0x1A) is set, mark it dirty (+0x234) so it gets redrawn. */ extern "C" void vfWidgetEnableDup(void *pWidget) {
    // Activate the widget (flag +0x18 = 1) and, if it tracks a live value (+0x1A), request a redraw (+0x234).
    if ((*(u8 *)((u8 *)pWidget + 0x1A)) != 0) {
        (*(u8 *)((u8 *)pWidget + 0x234)) = 1;
    }
    (*(u8 *)((u8 *)pWidget + 0x18)) = 1;
}

extern "C" void deactivateWidgetAlt(void *widget) {
    /* Deactivate a UI widget (duplicate of deactivateWidget): clear its active
       flag (+0x18) and, if it is still live (+0x1A), mark it dirty (+0x234) so
       the screen redraws it. */
    if ((*(u8 *)((u8 *)widget + 0x1A)) != 0) {
        (*(u8 *)((u8 *)widget + 0x234)) = 1;
    }
    (*(u8 *)((u8 *)widget + 0x18)) = 0;
}

/* Return this text widget's s32 field at +0xA5C (its ibeam cursor graphic handle). */
/* Return this text widget's s32 field at +0xA5C (its ibeam cursor graphic handle). */ extern "C" s32 getTextWidgetIbeamGraphic(void *self) {
    return *(s32 *)((char *)self + 0xA5C);
}

/* Activate a UI widget: set its active flag (+0x18); if it is live (+0x1A), mark it dirty (+0x234) for redraw. */ extern "C" void activateUiWidget(void *widget) {
    /* Activate this widget (flag +0x18) and, if it tracks a live value (+0x1A), mark it dirty for a redraw (+0x234). */
    *(u8 *)((char *)widget + 0x18) = 1;
    if (*(u8 *)((char *)widget + 0x1A) != 0) {
        *(u8 *)((char *)widget + 0x234) = 1;
    }
}

// Deactivate a UI widget: clear its active flag (+0x18), and if it is still live
// (+0x1A) mark it dirty (+0x234) so the screen redraws it.
/* Deactivate a UI widget: clear its active flag (+0x18); if it was live (+0x1A), mark it dirty (+0x234) for redraw. */ extern "C" void deactivateUiWidget2(void *widget) {
    *(u8 *)((u8 *)widget + 0x18) = 0;
    if ((s32)*(u8 *)((u8 *)widget + 0x1A) != 0) {
        *(u8 *)((u8 *)widget + 0x234) = 1;
    }
}

extern "C" s32 uiWidgetField254Ptr(s32);
/* Field-offset helper: return a pointer to a UI widget's field at +0x254. */ extern "C" s32 uiWidgetField254Ptr(s32 widgetBase) {
    /* Field-offset helper: return a pointer to a UI widget's field at +0x254. */
    return widgetBase + 0x254;
}

/* Return state 2 when this widget's active flag (+0x18) is set, otherwise 0. */ extern "C" s32 queryWidgetActiveState(void *widget) {
    /* Return state 2 when this widget is active (flag +0x18), otherwise 0. */
    volatile u8 *active = (volatile u8 *)((char *)widget + 0x18);
    s32 state = 0;
    if (*active != 0) {
        state = 2;
    }
    return state;
}

/* Deleting destructor of the horizontal slider widget constructHSlider builds
 * (vtable lbl_8033E878): restore the widget's own vtable, release the two
 * images it loaded -- the track (slider1.img) at +0x25C and the fill
 * (slider2.img) at +0x260 -- run the base Widget destructor, and free the
 * widget when deletingFlag > 0. */
/* Deleting destructor of the horizontal slider widget: restore the widget vtable, release the track and fill images, run the base Widget destructor, and free the object when deletingFlag > 0. */ extern "C" void *destroySliderWidget(void *self, s32 deletingFlag) {
    #define Slider_vtable lbl_8033E878
    #define Image_release releaseImageArt

    if (self != NULL) {
        *(void **)self = Slider_vtable;
        Image_release((void *)((SliderWidget *)self)->trackImg);
        Image_release((void *)((SliderWidget *)self)->fillImg);
        Widget_dtor(self, 0);
        if (deletingFlag > 0) {
            Mem_freeObject(self);
        }
    }

    #undef Slider_vtable
    #undef Image_release
    return self;
}

extern "C" void *lbl_8033E878[];
extern "C" void *modelViewVtable[];
extern "C" void MRModel_ReleaseModel(s32);
/* Enable this UI widget (flag +0x244) and run its virtual vf17() update */ extern "C" void enableWidgetAndRunUpdate(void *widget) {
    /* Enable a UI widget (flag +0x244) and run its virtual vf17() update. */
    *(u8 *)((u8 *)widget + 0x244) = 1;
    ((VfObj *)widget)->vf17();
}

/* Disable a UI widget by clearing its enabled flag byte at +0x244
   (the mirror of enableWidgetAndRunUpdate, without running its update). */
extern "C" void clearWidgetEnabledFlag0x244(void *widget) {
    *(u8 *)((u8 *)widget + 0x244) = 0;
}

extern "C" void vfWidgetEnableAlt(void *widget) {
    /* Turn this VfWidget on (duplicate of vfWidgetEnable): set its active flag
       (+0x18) and, when its layout option (+0x1A) is set, mark it dirty
       (+0x234) so it gets redrawn. */
    if ((*(u8 *)((u8 *)widget + 0x1A)) != 0) {
        (*(u8 *)((u8 *)widget + 0x234)) = 1;
    }
    (*(u8 *)((u8 *)widget + 0x18)) = 1;
}

extern "C" void deactivateWidgetAlt2(void *widget) {
    /* Deactivate a UI widget (duplicate of deactivateWidget): clear its active
       flag (+0x18) and, if it is still live (+0x1A), mark it dirty (+0x234) so
       the screen redraws it. */
    if ((*(u8 *)((u8 *)widget + 0x1A)) != 0) {
        (*(u8 *)((u8 *)widget + 0x234)) = 1;
    }
    (*(u8 *)((u8 *)widget + 0x18)) = 0;
}

extern "C" void *lbl_8033E770[];
/* Scroll bar widget deleting destructor (vtable lbl_8033E770, widget built by
 * initPanelWidget): restore the widget's own vtable, release the two images it
 * loaded -- the bar (vscroll/hscroll.img) at +0x248 and the thumb
 * (vthumb/hthumb.img) at +0x24C -- run the base Widget destructor, and free the
 * widget when deletingFlag > 0. */
/* Scrollbar widget deleting destructor: restore its vtable, free the bar and thumb images, run the base Widget destructor, and free the widget when deleteFlag > 0. */ extern "C" void *destroyScrollBarWidget(void *scrollBar, s32 deleteFlag) {
    /* the scroll bar widget built by initPanelWidget; mode 0 is the vertical bar */
    struct ScrollBarWidget {
        void *vtable;     /* +0x00 */
        u8 widget[0x240]; /* +0x04 base Widget state */
        u8 enabled;       /* +0x244 set by enableWidgetAndRunUpdate, cleared by clearWidgetEnabledFlag0x244 */
        u8 pad_0x245[3];  /* +0x245 */
        void *barImage;   /* +0x248 vscroll.img (mode 0) or hscroll.img (mode 1) */
        void *thumbImage; /* +0x24C vthumb.img (mode 0) or hthumb.img (mode 1) */
    };
    #define ScrollBar_vtable lbl_8033E770
    #define Image_release    releaseImageArt

    if (scrollBar != NULL) {
        ((ScrollBarWidget *)scrollBar)->vtable = ScrollBar_vtable;
        Image_release(((ScrollBarWidget *)scrollBar)->barImage);
        Image_release(((ScrollBarWidget *)scrollBar)->thumbImage);
        Widget_dtor(scrollBar, 0);
        if (deleteFlag > 0) {
            Mem_freeObject(scrollBar);
        }
    }

    #undef ScrollBar_vtable
    #undef Image_release
    return scrollBar;
}

extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_8022A0CC(void *self, int shouldDelete) {
    /* nw4hbm::snd::MemorySoundArchive scalar deleting destructor: run the base
     * teardown, then free the storage when shouldDelete > 0. */
    if (self != 0) {
        destroyWidgetBase(self, 0);
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}

/* Deleting destructor of the spinning-model view that initSpinningModelWidget allocates
 * and keeps at widget+0x268: restore its own vtable, release the mrModel handle at +0x04
 * and free the object itself when deletingFlag > 0. */
extern "C" void *destroySpinningModelView(void *self, s32 deletingFlag) {
    /* the model view allocated by initSpinningModelWidget (0x40 bytes) */
    struct ModelView {
        void *vtable;   /* +0x00 */
        s32 modelId;    /* +0x04 mrModel instance id, -1 when none */
        f32 matrix[12]; /* +0x08 3x4 transform plus translation */
        f32 spinAngle;  /* +0x38 advanced by spinSpeed every frame */
        f32 spinSpeed;  /* +0x3C radians per frame */
    };
    s32 modelId;

    if (self != NULL) {
        modelId = ((ModelView *)self)->modelId;
        ((ModelView *)self)->vtable = modelViewVtable;
        if (modelId != -1) {
            MRModel_ReleaseModel(modelId);
            ((ModelView *)self)->modelId = -1;
        }
        if (deletingFlag > 0) {
            Mem_freeObject(self);
        }
    }
    return self;
}

extern "C" s32 isResourceRegistered(void *);
extern "C" s32 mrModelCreateFromPath(void *, s32, s32);
/* Release the model-view's mrModel handle, then reload it from a resource path when that resource exists. */ extern "C" void modelViewReload(void *view, void *path) {
#define MrModel_ReleaseHandle MRModel_ReleaseModel
#define MrModel_LoadHandle mrModelCreateFromPath
#define Resource_Exists isResourceRegistered
    /* Reload the model-view's mrModel handle from a resource path when the resource exists. */
    s32 modelHandle = *(s32 *)((u8 *)view + 4);
    if (modelHandle != -1) {
        MrModel_ReleaseHandle(modelHandle);
        *(s32 *)((u8 *)view + 4) = -1;
    }
    if (Resource_Exists(path) != 0) {
        *(s32 *)((u8 *)view + 4) = MrModel_LoadHandle(path, 0, 0);
    }
#undef MrModel_ReleaseHandle
#undef MrModel_LoadHandle
#undef Resource_Exists
}

extern "C" void *DrawList_getCurrentMatrix(void);
extern "C" void MRModel_GetBoundingBoxArray(s32, f32 *);
extern "C" void DrawList_getViewParams(f32 *, f32 *, f32 *, f32 *);
extern "C" f64 mslSqrt(f32);
extern "C" f64 atan(f32);
extern "C" f32 lbl_80563584;


#pragma push
#pragma processor 750
#pragma opt_propagation off
extern "C" void fn_8022A210(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5)
{
  register s32 width = arg3;
  register void *obj = arg0;
  register s32 height = arg4;
  f32 scratch[26];
  register f32 temp_f31;
  register f32 var_f30;
  register f32 var_f2;
  register f32 temp_f0;
  register f32 axisZero;
  register f32 axisValue;
  register f32 deltaY;
  register f32 deltaX;
  register f32 deltaZ;
  volatile u8 *dst;
  u32 *source;
  u32 second;
  u32 first;
  if ((*((s32 *) (((u8 *) obj) + 4))) == (-1))
  {
    return;
  }
  *((f32 *) (((u8 *) arg0) + 0x38)) += (*((f32 *) (((u8 *) arg0) + 0x3C))) * arg5;
  source = (u32 *) DrawList_getCurrentMatrix();
  first = source[0];
  second = source[1];
  axisValue = *((f32 *) (((u8 *) obj) + 0x38));
  *((u32 *) (((u8 *) arg0) + 8)) = first;
  axisZero = zeroScalar;
  *((u32 *) (((u8 *) arg0) + 0xC)) = second;
  second = source[2];
  first = source[3];
  *((u32 *) (((u8 *) arg0) + 0x10)) = second;
  *((u32 *) (((u8 *) arg0) + 0x14)) = first;
  second = source[4];
  first = source[5];
  *((u32 *) (((u8 *) arg0) + 0x18)) = second;
  *((u32 *) (((u8 *) arg0) + 0x1C)) = first;
  second = source[6];
  first = source[7];
  *((u32 *) (((u8 *) arg0) + 0x20)) = second;
  *((u32 *) (((u8 *) obj) + 0x24)) = first;
  first = source[8];
  *((u32 *) (((u8 *) obj) + 0x28)) = first;
  second = source[9];
  first = source[10];
  *((u32 *) (((u8 *) obj) + 0x2C)) = second;
  *((u32 *) (((u8 *) obj) + 0x30)) = first;
  first = source[11];
  *((u32 *) (((u8 *) obj) + 0x34)) = first;
  scratch[4] = axisZero;
  scratch[5] = axisValue;
  scratch[6] = axisZero;
  ((void (*)(void *, f32 *)) buildEulerRotationMatrix)(&scratch[16], &scratch[4]);
  dst = ((u8 *) obj) + 8;
  mat33Mul((void *) dst, &scratch[16], (void *) dst);
  MRModel_GetBoundingBoxArray(*((s32 *) (((u8 *) obj) + 4)), &scratch[10]);
  deltaY = scratch[13] - scratch[12];
  deltaX = scratch[11] - scratch[10];
  deltaZ = scratch[15] - scratch[14];
  temp_f31 = (deltaY * deltaY) + (deltaX * deltaX);
  temp_f31 += deltaZ * deltaZ;
  temp_f31 = (f32) mslSqrt(temp_f31);
  temp_f31 = floatHalf * temp_f31;
  DrawList_getViewParams(&scratch[1], &scratch[3], &scratch[2], &scratch[0]);
  var_f30 = temp_f31 / scratch[0];
  var_f2 = temp_f31 / ((f32) sin((f64) ((f32) atan((scratch[1] * ((f32) height)) / ((f32) width)))));
  temp_f0 = temp_f31 + (lbl_80563584 * scratch[3]);
  var_f2 = (var_f2 > temp_f0) ? (var_f2) : (temp_f0);
  var_f30 = (var_f30 > var_f2) ? (var_f30) : (var_f2);
  *((f32 *) (((u8 *) obj) + 0x34)) += var_f30;
  scratch[9] = scratch[14] + ((scratch[15] - scratch[14]) * floatHalf);
  scratch[8] = scratch[12] + ((scratch[13] - scratch[12]) * floatHalf);
  scratch[7] = scratch[10] + ((scratch[11] - scratch[10]) * floatHalf);
  f32 *out = &scratch[7];
  f32 *in = &scratch[7];
  f32 *mat = (f32 *) (((u8 *) obj) + 8);
  if (out == in)
  {
    f32 x = ((in[0] * mat[0]) + (in[1] * mat[3])) + (in[2] * mat[6]);
    f32 y = ((in[0] * mat[1]) + (in[1] * mat[4])) + (in[2] * mat[7]);
    f32 z = ((in[0] * mat[2]) + (in[1] * mat[5])) + (in[2] * mat[8]);
    out[0] = x;
    out[1] = y;
    out[2] = z;
  }
  else
  {
    out[0] = ((in[0] * mat[0]) + (in[1] * mat[3])) + (in[2] * mat[6]);
    out[1] = ((in[0] * mat[1]) + (in[1] * mat[4])) + (in[2] * mat[7]);
    out[2] = ((in[0] * mat[2]) + (in[1] * mat[5])) + (in[2] * mat[8]);
  }
  *((f32 *) (((u8 *) obj) + 0x2C)) -= scratch[7];
  *((f32 *) (((u8 *) obj) + 0x30)) -= scratch[8];
  *((f32 *) (((u8 *) arg0) + 0x34)) -= scratch[9];
}
#pragma pop
extern "C" void MRModel_SetInstanceTransform(s32, void *);
/* Submit this object's model (handle at +4) for drawing with its embedded transform at +8; -1 means no model */ extern "C" void drawModelIfPresent(void *object) {
    /* Submit this object's model (handle at +4) for drawing with its embedded transform at +8; -1 means no model. */
    s32 modelHandle = *(s32 *)((u8 *)object + 4);
    if (modelHandle == -1) {
        return;
    }
    MRModel_SetInstanceTransform(modelHandle, (u8 *)object + 8);
}

extern "C" s32 widgetField254Ptr(s32);
extern "C" s32 widgetWatchedStateFieldPtr(s32);
extern "C" void startWidgetAnimation(void *);
extern "C" void stopWidgetAnimation(void *);

extern "C" int sprintf(char *, const char *, ...);
extern "C" void drawFormattedText(s32, s32, s32, s32, s32, s32);
extern "C" void *lbl_8033E1C4[];
class CallObj80223880 {
public:
    virtual void dummy0();
    virtual void dummy1();
    virtual void dummy2();
    virtual void dummy3();
    virtual void dummy4();
    virtual void dummy5();
    virtual void dummy6();
    virtual void dummy7();
    virtual void dummy8();
    virtual void dummy9();
    virtual void dummy10();
    virtual void dummy11();
    virtual void dummy12();
    virtual void dummy13();
    virtual void dummy14();
    virtual void dummy15();
    virtual void dummy16();
    virtual void dummy17();
    virtual void dummy18();
    virtual void dummy19();
    virtual void dummy20();
    virtual void dummy21();
    virtual void dummy22();
    virtual void dummy23();
    virtual void dummy24();
    virtual void dummy25();
    virtual void dummy26();
    virtual void dummy27();
    virtual void dummy28();
    virtual void call(s32, s32);
};

