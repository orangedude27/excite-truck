// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <stdarg.h>
extern void Text_drawWordWrapped();
extern f32 gHudBarWidth, gHudBarHeight, gHudBarAlphaScale, gFloatHalf, gFloatHundred, gFloatOne;
extern s32 sPercentSFormatString;
s32 gGlyphIndexTable[34] = {
    0, 0, 4,
    1, 1, 5,
    2, 1, 5,
    3, 1, 5,
    4, 1, 5,
    5, 1, 5,
    6, 2, 6,
    7, 2, 6,
    8, 2, 6,
    9, 2, 6,
    10, 1, 5,
    0,
};
static u8 s_uiDataPad_88[0x148] = { 1 };
static char s_hlparrow_mod[13] = "hlparrow.mod";
static char sHudList0ArtName[13] = "1E0";
static char sHudList1ArtName[13] = "1F0";
static char sCountdownArtName[9] = "200";
static char s_interlude_art[14] = "interlude.art";
static char s_uifnt_gtx[10] = "uifnt.gtx";
static char sHudIconArtName[13] = "228";
static char sContinuePromptArtName[9] = "238";
static char sFrameArtName[9] = "244";
static char sDashFontName[13] = "250";
static char sSaveDataFileName[13] = "260";
#define s_uiStr_1E0 sHudList0ArtName
#define s_uiStr_1F0 sHudList1ArtName
#define s_uiStr_200 sCountdownArtName
#define s_uiStr_228 sHudIconArtName
#define s_uiStr_238 sContinuePromptArtName
#define s_uiStr_244 sFrameArtName
#define s_uiStr_250 sDashFontName
#define s_uiStr_260 sSaveDataFileName
static inline void setRange(s32 *p, s32 a, s32 b) {
    p[1] = a;
    p[2] = b;
}
typedef struct UnkF4F0Style {
    s32 unk_0x00, unk_0x04, unk_0x08, unk_0x0C;
    f32 unk_0x10;
    s32 unk_0x14;
    u32 unk_0x18;
    s32 unk_0x1C;
} UnkF4F0Style;
extern int vsprintf(char *, const char *, va_list);
extern unsigned int strlen(const char *);
__declspec(section ".data") extern s32 gHudList2;


extern s32 gDefaultUiFont;
extern s32 gUiTextScaleDivisor;
extern f32 gUITextScale;
extern void queueTextDraw(char *, s32, s32, s32, f32, f32, f32);
extern f64 lbl_80560268;
extern f64 lbl_805602D8;
extern s32 fn_8023441C(void);
extern s32 fontGlyphHeight(s32);
extern f32 measureMaxDigitWidth(void);
extern s32 loadFontTexture(s32);
extern char gBigTextTextureName[];
extern s32 gUiScaleFactor;
extern f32 gFloatHalf;
extern f32 gFloatHundred;
extern f32 gSplitTopBlendLow;
extern f32 gSplitTopBlendHigh;
extern f32 getScreenLayoutTop(void);
extern f32 getScreenLayoutVerticalCentre(void);
extern f32 getLayoutRegionSplitTop(s32);
extern f32 getLayoutRegionTop(s32);
extern s32 bigTextFontHandle;
extern void shutdownTextRendering(void);
extern void releaseFontBlock();

extern s32 gQueuedQuadCount;
extern s32 sHudColorWhite64;
extern s32 sHudColorBlack64;
extern s32 lbl_802ED758[4];
extern s32 lbl_802ED770[4];

/* Buffered HUD gradient-quad entry (0x18 bytes): left, top, width, height and two
 * corner colours (top, bottom); replayed by flushQueuedQuads via drawGradientQuad. */
typedef struct Unk0x18 {
    f32 unk_0x00; /* left */
    f32 unk_0x04; /* top */
    f32 unk_0x08; /* width */
    f32 unk_0x0C; /* height */
    s32 unk_0x10; /* colorTop */
    s32 unk_0x14; /* colorBottom */
} Unk0x18;
static Unk0x18 gQueuedQuadEntries[0x100] = { 0 };
static f32 gScreenLayoutBox[5] = { 0.0f };
static f32 sFullScreenLayoutBox[5] = { 0.0f };
static f32 regionAnchorRecords[20] = { 0.0f };
static f32 gLayoutRegionTops[4][6] = { 0.0f };
extern void drawGradientQuad(f32, f32, f32, f32, s32, s32);
extern void beginQuadDrawBatch(void);
extern void restoreNormalRenderMode(void);
extern void DrawList_ResetAndBeginMode2(s32);
extern void DrawList_RestoreNormalMode(void);
extern void resetTextDrawQueue(void);
extern void *flushQueuedQuads(void *);

extern void flushTextQueue(void);

extern s32 gContinuePromptArtSet;
extern s32 gInterludeArtFile;
extern s32 gValueBannerFont;
extern s32 gInterludeBannerFont;
extern s32 ArtSetGet();
extern void releaseArtSet();
__declspec(section ".data") extern s32 gHudList0;
__declspec(section ".data") extern s32 gHudList1;
/* 3-2-1 countdown state: file handle opened by initCountdown and released by
 * shutdownCountdown (releaseArtSet drops one reference to it). */
extern s32 gCountdownFileHandle;
/* Any object whose vtable begins with the two destructor slots; the first
 * declared method therefore sits at vtable+0x8. */
typedef struct UnkF22C UnkF22C;
typedef struct UnkF22CVtable {
    void *unk_0x0;
    void *unk_0x4;
    void (*unk_0x8)();
} UnkF22CVtable;
struct UnkF22C {
    UnkF22CVtable *vtable;
};
extern UnkF22C *gCountdownLowSound; /* Sound for "321low.sfx" (each countdown step) */
extern UnkF22C *gCountdownHighSound; /* Sound for "321high.sfx" ("GO!") */
  extern void releaseFontBlock();
  extern char gBigTextTextureName[];
extern s32 loadFontTexture(s32);
/* The HUD's global row-picture box (a C++ global object with its own destructor,
 * registered in initHudStaticState). Words 0..3 (f32): height of a row; words
 * 4..0x13 (bytes 0x10..0x4F): up to eight {f32 width; f32 height;} pictures
 * cached out of the row art set; word 0x14: the art-set handle; word 0x15: the
 * tint colour (0x66000000). initUiModule fills it in, shutdownUiModule releases
 * the art set and deletes the object. */
extern s32 sArtSetHolderObject[0x54];
extern s32 dashFont;
extern char lbl_802FC518[];
extern s32 sPercentSFormatString;
extern f32 gFloatZero;
extern f32 gFloatOne;
extern void drawFormattedTextLine(f32, s32, f32, s32, f32, f32, s32, f32, const char *, ...);
extern UnkF22C *saveDataObject;
extern void MRModel_ReleaseModel(s32);
/* Handle of the UI arrow model ("hlparrow.mod") loadDashArrowModel loads at startup and
 * unloadDashArrowModel unloads again. */
extern s32 sArrowModelHandle;
/* mrModelLoad: load a MODL resource by path (variant/flags select within it) and
 * create its instance; returns the handle mrModelUnload (MRModel_ReleaseModel) releases. */
extern s32 mrModelCreateFromPath(s32, s32, s32);
  extern void shutdownTextRendering(void);
  extern s32 bigTextFontHandle;
  extern s32 gUiScaleFactor;
  extern s32 fn_8023441C(void);
  extern f32 measureMaxDigitWidth(void);
      extern s32 GetRacerCount(void);
  extern f32 getScreenLayoutTop(void);
  extern f32 getScreenLayoutVerticalCentre(void);
  extern f32 getLayoutRegionSplitTop(s32);
  extern f32 getLayoutRegionTop(s32);
  extern f32 gFloatHundred;
  extern f32 gSplitTopBlendLow;
  extern f32 gSplitTopBlendHigh;
extern s32 createSoundObject(void *, s32);
extern void formatOrdinalText(void *, s32, s32);
extern s32 getOrdinalText(s32);
extern char *strcpy(char *, const char *);
extern f32 gFloatOnePointFive;
extern f32 gFloatOnePointEight;
extern char sCenterItemScaleAssertMsg[];
extern f64 lbl_80560278;
extern f64 fmodThunk(f64);
extern void getGameTimeSeconds(void);
extern char centerItemColorPanicMsg[];
extern s32 Abend_Panic(void *, ...);
extern char sCountdownLowSoundName[];
extern char sCountdownHighSoundName[];
#pragma push
#pragma scheduling invalid_target
#pragma scheduling on
/* Load the dash HUD's arrow model ("hlparrow.mod") and keep its instance handle,
   which this module's shutdown routine releases again. */
void loadDashArrowModel(const char *modelPath) {
    sArrowModelHandle = mrModelCreateFromPath((s32)modelPath, 0, 0);
}

/* Unload the dash HUD arrow model held in sArrowModelHandle and reset the handle to
   MODEL_INVALID (-1). */
void unloadDashArrowModel(void) {
    MRModel_ReleaseModel(sArrowModelHandle);
    sArrowModelHandle = -1;
}

/* Initializes the 3-2-1 countdown assets: caches the handle from ArtSetGet and loads the two sound objects. */
void initCountdown(void) {
    s32 createSoundFlag;
    createSoundFlag = 1;
    gCountdownFileHandle = ArtSetGet();
    gCountdownLowSound = (UnkF22C *)createSoundObject(sCountdownLowSoundName, createSoundFlag);
    gCountdownHighSound = (UnkF22C *)createSoundObject(sCountdownHighSoundName, createSoundFlag);
}

#pragma push
#pragma cplusplus on
/* Shut the 3-2-1 countdown down: drop the file handle initCountdown opened
 * (releaseArtSet releases a refcounted file handle) and destroy the two Sound
 * objects it made from "321low.sfx" and "321high.sfx".  Each destroy is the
 * virtual destructor (vtable slot 0x8) called with the delete flag, behind
 * the usual double null check. */
/* Release the countdown file handle and destroy the two 3-2-1 Sound objects. */ extern "C" void shutdownCountdown(void) {
    struct Sound { virtual void destroy(int); };
#define countdownFileHandle gCountdownFileHandle
#define lowSound gCountdownLowSound
#define highSound gCountdownHighSound
    void *sound;
    if (countdownFileHandle != 0) {
        releaseArtSet(countdownFileHandle);
    }
    countdownFileHandle = 0;
    sound = lowSound;
    if (sound != 0) {
        volatile void *soundCheck = sound;
        if (soundCheck != 0) {
            ((Sound *)sound)->destroy(1);
        }
    }
    sound = highSound;
    if (sound != 0) {
        volatile void *soundCheck = sound;
        if (soundCheck != 0) {
            ((Sound *)sound)->destroy(1);
        }
    }
#undef countdownFileHandle
#undef lowSound
#undef highSound
}
#pragma pop
#pragma cplusplus reset
/* Opens two refcounted archive/file handles via ArtSetGet and stores them in globals
 * gHudList0 and gHudList1 (released later by releaseHudArtSets). */
/* Opens the two HUD display-list art sets by name into gHudList0/gHudList1 (released by releaseHudArtSets). */ void loadHudArtSets(s32 artName0, s32 artName1) {
    gHudList0 = ArtSetGet(artName0);
    gHudList1 = ArtSetGet(artName1);
}

/* Release the art set of each HUD display list (word 0 of gHudList0 and gHudList1,
 * loaded by loadHudArtSets); a null word 0 means that list's art was never loaded. */
/* Release the art set of each HUD display list (word 0 of gHudList0/gHudList1) when loaded. */ void releaseHudArtSets(void) {
    if (gHudList0 != 0) releaseArtSet(gHudList0);
    if (gHudList1 != 0) releaseArtSet(gHudList1);
}

/* Load the resources the two bottom-of-screen banners are drawn from: the
 * "interlude.art" sprite sheet (drawValueBanner / drawInterludeBanner draw it),
 * the value banner's font, and the interlude banner's font. The caller
 * initUiModule passes the same "uifnt.gtx" name twice (second arg as pointer,
 * third as s32). */
void loadInterludeBannerResources(const char *artName, const char *valueFontName, s32 interludeFontName) {
#define INTERLUDE_ART gInterludeArtFile /* the "interlude.art" file handle */
#define VALUE_FONT gValueBannerFont /* font of the value banner drawValueBanner */
#define INTERLUDE_FONT gInterludeBannerFont /* font of the interlude banner drawInterludeBanner */
    INTERLUDE_ART = ArtSetGet(artName);
    VALUE_FONT = loadFontTexture((s32)valueFontName);
    INTERLUDE_FONT = loadFontTexture(interludeFontName);
#undef INTERLUDE_ART
#undef VALUE_FONT
#undef INTERLUDE_FONT
}

/* Free the interlude banner resources (art set and two font objects) loaded by loadInterludeBannerResources. */
/* Free the interlude banner resources (art set and two font references) loaded by loadInterludeBannerResources. */ void releaseInterludeBannerResources(void) {
    if (gInterludeArtFile != 0) {
        releaseArtSet(gInterludeArtFile);
        gInterludeArtFile = 0;
    }
    if (gValueBannerFont != 0) {
        releaseFontBlock(gValueBannerFont);
        gValueBannerFont = 0;
    }
    if (gInterludeBannerFont != 0) {
        releaseFontBlock(gInterludeBannerFont);
        gInterludeBannerFont = 0;
    }
}

/* Load the ArtSet for the given resource path and cache its handle in the global. */
void loadContinuePromptArtSet(const char *resourceName) {
    gContinuePromptArtSet = ArtSetGet(resourceName);
}

/* Releases the Continue-prompt art set loaded at startup by loadContinuePromptArtSet and clears the handle. */ void releaseContinuePromptArtSet(void) {
    /* Release the global ArtSet created by loadContinuePromptArtSet and clear its pointer. */
    if (gContinuePromptArtSet != 0) {
        releaseArtSet(gContinuePromptArtSet);
        gContinuePromptArtSet = 0;
    }
}

extern s32 gHudIconArtSet;
extern s32 gDefaultUiFont;
extern s32 gUiTextScaleDivisor;
extern f32 gUITextScale;
extern f64 lbl_80560268;
extern s32 fn_8023441C(void);
extern s32 fontGlyphHeight(s32);
extern f32 measureMaxDigitWidth(void);
extern s32 loadFontTexture(s32);
extern char gBigTextTextureName[];
extern s32 gUiScaleFactor;
/* Caches the ArtSet named by the resource-name string: ArtSetGet opens it by name
 * and takes a reference, released later by releaseHudIconArtSet. */
void loadHudIconArtSet(const char *resourceName) {
    gHudIconArtSet = ArtSetGet(resourceName);
}

/* Releases the globally cached ArtSet (gHudIconArtSet) on teardown, if one is loaded. */
/* Releases the HUD icon art set opened at startup by loadHudIconArtSet and clears the handle. */ void releaseHudIconArtSet(void) {
    if (gHudIconArtSet != 0) {
        releaseArtSet(gHudIconArtSet);
        gHudIconArtSet = 0;
    }
}

extern s32 fontGlyphHeight(s32);
extern s32 gDefaultUiFont;
extern f32 gUITextScale;
extern f64 lbl_80560268;
/* The UI's 9-slice frame art set: openFrameArt opens it by name, drawUiFrameAlt
 * lays its nine pictures as a frame, shutdownFrameArt releases it. */
extern s32 frameArtSet;
/* Caches the UI's 9-slice frame art set: opens the ArtSet named by `name`
 * (forwarded in r3 from the UI config table) and stores its handle in
 * the art-set slot for later use by drawUiFrameAlt / shutdownFrameArt. */
void openFrameArt(const char *name) {
    frameArtSet = ArtSetGet(name);
}

/* Shuts the UI frame art down: drops this module's reference to the 9-slice
 * frame art set that openFrameArt cached at startup (ArtSetGet opens it by
 * name, drawUiFrameAlt lays its nine pictures as the frame) and clears the slot,
 * so the art set is freed once nothing else holds it.  Called by the UI module's
 * shutdown shutdownUiModule. */
/* Releases the cached 9-slice frame art set (if held) and clears the slot on UI shutdown. */ void shutdownFrameArt(void) {
    if (frameArtSet != 0) {
        releaseArtSet(frameArtSet);
        frameArtSet = 0;
    }
}

extern f64 ceil(f64);
extern char *getLocalizedTextThunk(const char *);
extern void boundedSprintf(char *, s32, const char *, ...);
extern void hudDrawFormatted(void *, void *, const char *, ...);
extern void *getGameStateSub(void);
extern void setFontTemplateWord(s32);
extern void resetFontTemplateWord(void);
extern void DrawList_saveViewport(void *, s32, s32, s32, s32);
extern void DrawList_restoreViewport(void *, s32);
extern s32 sCountdownLastNumber;
extern s32 sScreenWidth, sScreenHeight;
extern f32 gFloatThree, gFloatZeroPointZeroOne, gFloatZeroPointSeven;
#pragma cplusplus on
/** Draw the pre-race "3, 2, 1, GO!" countdown HUD. During the final three
 *  seconds of the race-start timer it shows the scaled elapsed-digit
 *  (retriggering the low step sound when the digit changes); in the last
 *  1.5 seconds it shows the "GO!" message, fading its alpha out. The text
 *  is drawn through two style templates fetched from the save-data object,
 *  at the saved full-screen viewport. */
#pragma processor 750
extern "C" void drawRaceCountdown(void)
{
  struct SaveDataObj {
      virtual void dummy();
      virtual UnkF4F0Style *lookup(const char *);
  };
  char *strPool;
  char msg[32];
  char numBuf[20];
  UnkF4F0Style styleA;
  UnkF4F0Style styleB;
  s32 viewport[4];
  f32 raceTime;
  f32 glyphScale;
  s32 countNum;
  u32 alpha;
  s32 copyCount;
  char *srcText;
  char *dstPtr;
  UnkF4F0Style *styleARec;
  UnkF4F0Style *styleBRec;
  strPool = (char *) gGlyphIndexTable;
  DrawList_saveViewport(viewport, 0, 0, sScreenWidth, sScreenHeight);
  raceTime = *((f32 *) (((u8 *) getGameStateSub()) + 0x10));
  countNum = -1;
  *((s32 *) (msg + 0)) = 0;
  *((s32 *) (msg + 4)) = 0;
  *((s32 *) (msg + 8)) = 0;
  *((s32 *) (msg + 12)) = 0;
  *((s32 *) (msg + 16)) = 0;
  *((s32 *) (msg - (-20))) = 0;
  *((s32 *) (msg + 24)) = 0;
  *((s32 *) (msg + 28)) = 0;
  glyphScale = gFloatZero;
  alpha = 255;
  if (!(raceTime > gFloatThree))
  {
    if ((raceTime > gFloatZeroPointZeroOne) && (raceTime <= gFloatThree))
    {
      countNum = (copyCount = (s32) ((f32) ceil(raceTime)));
      if (countNum != sCountdownLastNumber)
      {
        u8 *snd = (u8 *) gCountdownLowSound;
        snd[0x49] = 1;
        snd[0x4B] = 0;
        snd[0x4A] = 0;
      }
      glyphScale = ((f32) countNum) - raceTime;
      boundedSprintf(numBuf, 20, strPool + 0x190, countNum);
      srcText = getLocalizedTextThunk(numBuf);
      dstPtr = msg;
      copyCount = 32;
      while ((*(dstPtr++) = *(srcText++)) != 0)
      {
        if ((--copyCount) <= 0)
        {
          dstPtr[-1] = 0;
          break;
        }
      }

    }
    else
      if ((-raceTime) < gFloatOnePointFive)
    {
      f32 t;
      f32 fadeDist;
      f32 scaleTemp;
      countNum = 0;
      if (sCountdownLastNumber != 0)
      {
        u8 *snd = (u8 *) gCountdownHighSound;
        snd[0x49] = 1;
        snd[0x4B] = 0;
        snd[0x4A] = 0;
      }
      t = ((-raceTime) - gFloatHalf) / gFloatOne;
      t = (gFloatOne < t) ? (gFloatOne) : (t);
      t = (t > gFloatZero) ? (t) : (gFloatZero);
      scaleTemp = gFloatZero + (t * gFloatOne);
      glyphScale = scaleTemp;
      fadeDist = gFloatOnePointFive - (-raceTime);
      if (fadeDist < gFloatZeroPointSeven)
      {
        f32 fade;
        fade = fadeDist / gFloatZeroPointSeven;
        alpha = (s32)(((f32)alpha) * fade);
      }
      srcText = getLocalizedTextThunk(strPool + 0x1A4);
      dstPtr = msg;
      copyCount = 32;
      while ((*(dstPtr++) = *(srcText++)) != 0)
      {
        if ((--copyCount) <= 0)
        {
          dstPtr[-1] = 0;
          break;
        }
      }

    }
  }
  sCountdownLastNumber = countNum;
  if (saveDataObject)
  {
    styleARec = ((SaveDataObj *)saveDataObject)->lookup(strPool + 0x1B8);
    styleBRec = ((SaveDataObj *)saveDataObject)->lookup(strPool + 0x1C4);
    if (styleARec && styleBRec)
    {
      struct Arr2 { s32 v[2]; };
      styleA.unk_0x00 = styleARec->unk_0x00;
      *(Arr2 *)&styleA.unk_0x04 = *(Arr2 *)&styleARec->unk_0x04;
      styleA.unk_0x0C = styleARec->unk_0x0C;
      styleA.unk_0x10 = styleARec->unk_0x10;
      styleA.unk_0x14 = styleARec->unk_0x14;
      styleA.unk_0x18 = styleARec->unk_0x18;
      styleA.unk_0x1C = styleARec->unk_0x1C;
      styleB.unk_0x00 = styleBRec->unk_0x00;
      *(Arr2 *)&styleB.unk_0x04 = *(Arr2 *)&styleBRec->unk_0x04;
      styleB.unk_0x0C = styleBRec->unk_0x0C;
      styleB.unk_0x10 = styleBRec->unk_0x10;
      styleB.unk_0x14 = styleBRec->unk_0x14;
      styleB.unk_0x18 = styleBRec->unk_0x18;
      styleB.unk_0x1C = styleBRec->unk_0x1C;
      (&styleA)->unk_0x18 = (alpha << 24) | (styleA.unk_0x18 & 0xFFFFFF);
      styleB.unk_0x18 = styleA.unk_0x18;
      setFontTemplateWord(-1);
      hudDrawFormatted(&styleA, &styleB, (const char *) (&sPercentSFormatString), msg, glyphScale);
      resetFontTemplateWord();
    }
  }
  DrawList_restoreViewport(viewport, -1);
}
#pragma cplusplus reset
#pragma use_lmw_stmw off
/* Initialise the dashboard/HUD module. Loads the arrow model, both HUD
 * display-list art sets, the 3-2-1 countdown, the interlude banner resources,
 * the HUD icon / continue-prompt art, the 9-slice frame art, the dash font and
 * the save-data object; then sets up the row-picture box the per-driver rows are
 * drawn from ("centerrows2.art" for two or more drivers, "center_rows.art" for
 * one): it caches the width and height of up to eight pictures out of that art
 * set and the height of a row (13 or 23 pixels). Finally it picks the maximum
 * width of a centre-item text (128 pixels for 3+ drivers, 240 otherwise), points
 * the glyph table's first record at the matching row layout and resets the
 * countdown's last-shown-digit cache. */
void initUiModule(void) {
    extern s32 getRecordEntryCount();
    extern s32 createSaveObject(s32);
    extern s32 countArtSetEntries(s32);
    extern f32 getPictureWidth(s32, s32);
    extern f32 getPictureHeight(s32, s32);
    extern void Abend_Log(const char *, ...);
    extern char sArtNotFoundLogMsg[]; /* "init_box_info: art resource %s was not found!" */
    extern char sArtNotEnoughPartsLogMsg[]; /* "init_box_info: art resource %s doesn't have enough parts!" */
    extern s32 gMultiRowArtName;    /* "centerrows2.art": rows for 2+ drivers */
    extern s32 gSingleRowArtName;    /* "center_rows.art": row for a single driver */
    extern f32 gCenterItemMaxWidth;    /* maximum width of a centred HUD text */
    extern f32 sRowHeightThirteen, sRowHeightTwentyThree, sCenterItemMaxWidthNarrow, sCenterItemMaxWidthWide; /* 13.0f, 23.0f, 128.0f, 240.0f */
    s32 driverCount;
    u32 artName;
    u32 soloArtName;
    s32 artSet;
    f32 rowHeight;
    u8 *picture;
    s32 pictureIndex;

    ((void (*)(s32))loadDashArrowModel)((s32)s_hlparrow_mod);
    ((void (*)(s32, s32))loadHudArtSets)((s32)sHudList0ArtName, (s32)sHudList1ArtName);
((void (*)(s32))initCountdown)((s32)sCountdownArtName);
((void (*)(s32, s32, s32))loadInterludeBannerResources)((s32)s_interlude_art, (s32)s_uifnt_gtx, (s32)s_uifnt_gtx);
((void (*)(s32))loadHudIconArtSet)((s32)sHudIconArtName);
((void (*)(s32))loadContinuePromptArtSet)((s32)sContinuePromptArtName);
((void (*)(s32))openFrameArt)((s32)sFrameArtName);
dashFont = loadFontTexture((s32)sDashFontName);
saveDataObject = (UnkF22C *)createSaveObject((s32)sSaveDataFileName);
    driverCount = getRecordEntryCount();
    if (driverCount > 1) {
        artName = gMultiRowArtName;
        artSet = ArtSetGet(artName);
        sArtSetHolderObject[0x14] = artSet; /* the box's art-set handle */
        if (artSet == 0) {
            Abend_Log(sArtNotFoundLogMsg, artName);
        } else if (countArtSetEntries(artSet) < 4) {
            Abend_Log(sArtNotEnoughPartsLogMsg, artName);
            releaseArtSet(sArtSetHolderObject[0x14]);
        } else {
            sArtSetHolderObject[0x15] = 0x66000000; /* translucent black tint */
            artSet = countArtSetEntries(sArtSetHolderObject[0x14]);
            pictureIndex = 8;
            if (artSet < 8) pictureIndex = artSet;
            picture = (u8 *)sArtSetHolderObject + pictureIndex * 8;
            /* Cache width/height of up to eight pictures, back to front. */
            while (picture -= 8, pictureIndex-- > 0) {
                *(f32 *)(picture + 0x10) = getPictureWidth(sArtSetHolderObject[0x14], pictureIndex);
                *(f32 *)(picture + 0x14) = getPictureHeight(sArtSetHolderObject[0x14], pictureIndex);
            }
            rowHeight = sRowHeightThirteen; /* 13.0f: height of one of several rows */
            ((f32 *)sArtSetHolderObject)[0] = rowHeight;
            ((f32 *)sArtSetHolderObject)[1] = rowHeight;
            ((f32 *)sArtSetHolderObject)[3] = rowHeight;
            ((f32 *)sArtSetHolderObject)[2] = rowHeight;
        }
    } else {
        soloArtName = gSingleRowArtName;
        artSet = ArtSetGet(soloArtName);
        sArtSetHolderObject[0x14] = artSet; /* the box's art-set handle */
        if (artSet == 0) {
            Abend_Log(sArtNotFoundLogMsg, soloArtName);
        } else if (countArtSetEntries(artSet) < 4) {
            Abend_Log(sArtNotEnoughPartsLogMsg, soloArtName);
            releaseArtSet(sArtSetHolderObject[0x14]);
        } else {
            sArtSetHolderObject[0x15] = 0x66000000; /* translucent black tint */
            artSet = countArtSetEntries(sArtSetHolderObject[0x14]);
            pictureIndex = 8;
            if (artSet < 8) pictureIndex = artSet;
            picture = (u8 *)sArtSetHolderObject + pictureIndex * 8;
            /* Cache width/height of up to eight pictures, back to front. */
            while (picture -= 8, pictureIndex-- > 0) {
                *(f32 *)(picture + 0x10) = getPictureWidth(sArtSetHolderObject[0x14], pictureIndex);
                *(f32 *)(picture + 0x14) = getPictureHeight(sArtSetHolderObject[0x14], pictureIndex);
            }
            rowHeight = sRowHeightTwentyThree; /* 23.0f: height of the single row */
            ((f32 *)sArtSetHolderObject)[0] = rowHeight;
            ((f32 *)sArtSetHolderObject)[1] = rowHeight;
            ((f32 *)sArtSetHolderObject)[3] = rowHeight;
            ((f32 *)sArtSetHolderObject)[2] = rowHeight;
        }
    }
    if (driverCount > 2) {
        gCenterItemMaxWidth = sCenterItemMaxWidthNarrow; /* 128.0f: centred text must fit beside 3+ rows */
    } else {
        gCenterItemMaxWidth = sCenterItemMaxWidthWide; /* 240.0f */
    }
    if (driverCount == 1) {
        gGlyphIndexTable[1] = 0; /* glyph row for the single padded row */
        gGlyphIndexTable[2] = 4;
    } else {
        gGlyphIndexTable[1] = 3; /* glyph row for the compact multi-row layout */
        gGlyphIndexTable[2] = 7;
    }
    sCountdownLastNumber = -1;
}
#pragma use_lmw_stmw on

#pragma dont_inline on
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void shutdownUiModule(void) {
    struct Obj {
        virtual void v0(int);
    };
    s32 artSetHandle;

    /* Shut the dashboard/UI module down: release the dash background art set and
     * font texture, destroy the save-data object, then shut down the UI submodules
     * (cached art sets, interlude banner, arrow model, sound handles, 3-2-1
     * countdown and the UI frame art). */
    artSetHandle = sArtSetHolderObject[0x14];
    if (artSetHandle != 0) {
        ((void (*)(s32))releaseArtSet)(artSetHandle);
    }
    sArtSetHolderObject[0x14] = 0;
    releaseFontBlock(dashFont, sArtSetHolderObject);
    dashFont = 0;
    if (saveDataObject != 0) {
        if (saveDataObject != 0) {
            ((Obj *)saveDataObject)->v0(1);   /* virtual destructor */
        }
    }
    saveDataObject = 0;
    releaseContinuePromptArtSet();  /* release the global ArtSet */
    releaseHudIconArtSet();  /* release the cached ArtSet */
    releaseInterludeBannerResources();  /* free the interlude banner resources */
    unloadDashArrowModel();  /* unload the arrow model */
    releaseHudArtSets();  /* release the two HUD display lists' art sets */
    shutdownCountdown();  /* shut down the 3-2-1 countdown */
    shutdownFrameArt();  /* release the UI frame art set */
}
#pragma cplusplus reset
#pragma scheduling on
extern void drawRaceCountdown(void);
/* Tail-call thunk forwarding to the countdown/start-timer renderer (drawRaceCountdown), invoked by race setup once the remaining time drops below its display threshold. */ void drawCountdownTimer(void) {
    /* Tail-call thunk forwarding to the countdown/start-timer renderer
     * (drawRaceCountdown), invoked by race setup once the remaining time drops
     * below its display threshold. */
    drawRaceCountdown();
}

#pragma scheduling invalid_target
void drawContinuePromptBacking(f32 xPos, f32 yPos, f32 scale) {
    /* Draws the backing bar behind the Continue prompt: a small left cap
       (art index 4) followed by a full-width body bar (art index 5). */
    extern f32 getPictureHeight(s32, s32);
    extern s32 gHudIconArtSet;
    extern f32 lbl_80560290, lbl_805602F8, lbl_805602FC;
    extern void drawPictureAt(f32, f32, f32, f32, s32, s32);
    f32 thickness;
    f32 drawX;
    f32 drawY;
    f32 scaledHeight;
    f32 midY;

    yPos += gFloatOne;
    scaledHeight = getPictureHeight(gHudIconArtSet, 4);
    scaledHeight = scaledHeight * scale;
    midY = yPos + (scaledHeight * gFloatHalf);
    thickness = lbl_805602F8 + scaledHeight;
    drawY = lbl_80560290 + midY;
    drawX = xPos - lbl_80560290;
    ((void (*)(s32, s32, f32, f32, f32, f32))drawPictureAt)(gContinuePromptArtSet, 4, drawX, drawY, thickness, thickness);
    ((void (*)(s32, s32, f32, f32, f32, f32))drawPictureAt)(gContinuePromptArtSet, 5, drawX + thickness, drawY, lbl_805602FC, thickness);
}

#pragma push
#pragma processor 750
#pragma paired_single off
/* Draw the centered "%d"-style value banner near the top of the screen: the value
   string twice (black shadow offset by TEXT_SHADOW_OFFSET, then the main copy),
   scaled to the banner font's glyph height, flanked by the two interlude-art
   frames when that sheet is loaded. arg1 is unused. */
void drawValueBanner(s32 value, s32 unused) {
    extern s32 fontGlyphHeight(s32);
    extern f32 getScreenLayoutTop(void);
    extern f32 getHudScreenCenterX(void);
    extern f32 getPictureWidth(s32, s32);
    extern f32 getPictureHeight(s32, s32);
    extern void drawPictureAt(f32, f32, f32, f32, s32, s32);
    extern void drawFormattedTextLine(f32, s32, f32, s32, f32, f32, s32, f32, const char *, ...);
    extern f32 lbl_80560300;
    extern f32 lbl_80560304;
    extern f32 lbl_805602B0;
    f32 textScale;
    f32 baseX;
    f32 baseY;
    f32 iconWidth;
    f32 iconX;
    f32 iconY;
    f32 temp_f1;
    f32 totalIconWidth;

    /* Draw the value banner: a centered value string with a black shadow, flanked
     * by two frames from the interlude-art sheet when that sheet is present. */
    temp_f1 = (f32)fontGlyphHeight(gValueBannerFont);
    textScale = lbl_80560300 / temp_f1;
    baseX = getHudScreenCenterX();
    baseY = getScreenLayoutTop();
    if (gInterludeArtFile != 0) {
        iconWidth = getPictureWidth(gInterludeArtFile, 0);
        totalIconWidth = iconWidth + getPictureWidth(gInterludeArtFile, 1);
        iconX = baseX - (gFloatHalf * totalIconWidth);
        iconY = (baseY - lbl_80560304) + (gFloatHalf * getPictureHeight(gInterludeArtFile, 0));
        ((void (*)(s32, s32, f32, f32, f32, f32))drawPictureAt)(gInterludeArtFile, 0, iconX, iconY, gFloatZero, gFloatZero);
        ((void (*)(s32, s32, f32, f32, f32, f32))drawPictureAt)(gInterludeArtFile, 1, iconX + iconWidth, iconY, gFloatZero, gFloatZero);
    }
    drawFormattedTextLine(lbl_805602B0 + baseX, gValueBannerFont, baseY - lbl_805602B0,
                0xFF000000, gFloatZero, textScale, 0xC, gFloatOne,
                (const char *)&sPercentSFormatString, value);
    drawFormattedTextLine(baseX, gValueBannerFont, baseY, -1,
                gFloatZero, textScale, 0xC, gFloatOne,
                (const char *)&sPercentSFormatString, value);
}

extern void drawSolidQuad(s32, f32, f32, f32, f32);
extern f32 lbl_80560308, lbl_8056030C, lbl_80560310, lbl_80560314;
extern f32 lbl_805602B0, sRowHeightThirteen;

/* Resources loadInterludeBannerResources loads for the interlude banner (names from the string
 * table at gGlyphIndexTable: "interlude.art" and the "uifnt.gtx" UI font). */
#define INTERLUDE_ART gInterludeArtFile /* "interlude.art" sprite sheet, 0 when absent */
#define INTERLUDE_FONT gInterludeBannerFont /* "uifnt.gtx" */
#define INTERLUDE_END_CAP 2 /* its frame drawn at both ends of the banner */

/* Layout of the banner, all .sdata2 floats: the text is scaled to
 * INTERLUDE_TEXT_HEIGHT pixels and centred INTERLUDE_BOTTOM_GAP above the
 * screen's bottom edge, inside a panel INTERLUDE_PANEL_HEIGHT tall with
 * INTERLUDE_SIDE_PAD of room past the text on each side. */
#define INTERLUDE_TEXT_HEIGHT lbl_80560308 /* 27.0f */
#define INTERLUDE_BOTTOM_GAP sRowHeightThirteen /* 13.0f */
#define INTERLUDE_SIDE_PAD lbl_8056030C /* 7.0f */
#define INTERLUDE_EXTRA_WIDTH lbl_80560310 /* 14.0f, i.e. 2 * INTERLUDE_SIDE_PAD */
#define INTERLUDE_PANEL_HEIGHT lbl_80560314 /* 26.0f, i.e. 2 * INTERLUDE_BOTTOM_GAP */
#define TEXT_SHADOW_OFFSET lbl_805602B0 /* 2.0f: how far above the base line the text sits */
#define ONE_PIXEL gFloatOne /* 1.0f: the shadow's pixel offset, and the text draw's default spacing */
#define HALF_PIXEL gFloatHalf /* 0.5f */
#define DEFAULT_SCALE gFloatZero /* 0.0f: "unscaled" for the sprite draw drawPictureAt */
#define COLOR_PANEL 0x66000000 /* black at 40% alpha */
#define COLOR_TEXT_SHADOW 0xFF000000 /* opaque black */
#define COLOR_TEXT (-1) /* 0xFFFFFFFF: opaque white */
#define TEXT_ALIGN_CENTER 0x14 /* applyTextAlignmentOffset bits 0x4|0x10: centre the text on the pen point */
#pragma push
#pragma processor 750
#pragma paired_single off
#pragma scheduling on
/* Draw one line of interlude text as a banner at the bottom of the screen: a
 * translucent black panel with the "interlude.art" end caps on both ends, and the
 * message (a "%s" printf of one argument, measured with getTextWidth) scaled to
 * INTERLUDE_TEXT_HEIGHT pixels and centred on the screen's middle, white over a
 * black shadow. Called from runPendingBannerMessages while an interlude message is pending.
 * The original took a second, unused argument. */
/* Draws a bottom-screen interlude text banner: a translucent panel with end caps and centred, shadowed text. */ void drawInterludeBanner(const char *text) {
    extern f32 getScreenLayoutBottom(void);
    extern f32 getHudScreenCenterX(void);
    extern f32 getTextWidth(s32, f32);
    extern f32 getPictureHeight(s32, s32);
    extern f32 getPictureWidth(s32, s32);
    extern void drawPictureAt(f32, f32, f32, f32, s32, s32);
    /* Scale the UI font so a line is INTERLUDE_TEXT_HEIGHT pixels tall, and lay
     * the text out centred on the screen's horizontal middle. */
    f32 textScale = INTERLUDE_TEXT_HEIGHT / (f32)fontGlyphHeight(INTERLUDE_FONT);
    f32 centerX = getHudScreenCenterX();
    f32 baseY = INTERLUDE_BOTTOM_GAP + getScreenLayoutBottom();
    f32 textWidth = textScale * ((f32 (*)(s32, const char *, f32))getTextWidth)(
        INTERLUDE_FONT, text, ONE_PIXEL);
    f32 left = centerX - (HALF_PIXEL * textWidth);

    /* Translucent panel behind the whole banner, then the end caps hanging off
     * both ends of the text, vertically centred on the banner's middle. */
    drawSolidQuad(COLOR_PANEL, left - INTERLUDE_SIDE_PAD,
                INTERLUDE_BOTTOM_GAP + baseY, INTERLUDE_EXTRA_WIDTH + textWidth,
                INTERLUDE_PANEL_HEIGHT);
    if (INTERLUDE_ART != 0) {
        f32 capY = baseY + (HALF_PIXEL * getPictureHeight(INTERLUDE_ART, INTERLUDE_END_CAP));
        ((void (*)(s32, s32, f32, f32, f32, f32))drawPictureAt)(
            INTERLUDE_ART, INTERLUDE_END_CAP,
            (left - getPictureWidth(INTERLUDE_ART, INTERLUDE_END_CAP)) - INTERLUDE_SIDE_PAD,
            capY, DEFAULT_SCALE, DEFAULT_SCALE);
        ((void (*)(s32, s32, f32, f32, f32, f32))drawPictureAt)(
            INTERLUDE_ART, INTERLUDE_END_CAP,
            INTERLUDE_SIDE_PAD + (left + textWidth),
            capY, DEFAULT_SCALE, DEFAULT_SCALE);
    }
    {
        /* Black copy one pixel down and right of the white text; both are drawn
         * centred on their pen point (TEXT_ALIGN_CENTER). */
        f32 textY = TEXT_SHADOW_OFFSET + baseY;
        drawFormattedTextLine(ONE_PIXEL + centerX, INTERLUDE_FONT,
                    textY - ONE_PIXEL, COLOR_TEXT_SHADOW,
                    DEFAULT_SCALE, textScale, TEXT_ALIGN_CENTER, ONE_PIXEL,
                    (const char *)&sPercentSFormatString, text);
        drawFormattedTextLine(centerX, INTERLUDE_FONT, textY, COLOR_TEXT,
                    DEFAULT_SCALE, textScale, TEXT_ALIGN_CENTER, ONE_PIXEL,
                    (const char *)&sPercentSFormatString, text);
    }
}
#pragma pop

#pragma push
#pragma processor 750
void drawScaledText(s32 fontSet, s32 adjustFlags, const char *fmt, f32 scale, f32 x, f32 y, ...) {
    #pragma scheduling invalid_target
    char buffer[0x200];
    va_list args;

    /* Format a printf-style string and queue it for drawing with queueTextDraw,
       applying gUITextScale (0.733333) to the scale; adjustFlags selects the
       alignment pass handled inside queueTextDraw. */
    va_start(args, y);
    vsprintf(buffer, fmt, args);
    queueTextDraw(buffer, fontSet, adjustFlags, 0, x, y, gUITextScale * scale);
}
#pragma pop

#pragma scheduling on
extern f32 lbl_805602B0;
extern void queueTextDraw(char *, s32, s32, s32, f32, f32, f32);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Format a printf-style string and draw it twice with queueTextDraw: a shadow pass
   offset by TEXT_SHADOW_OFFSET (2.0f) that uses the high byte of fontSet as the font,
   then the main pass at (x, y). Text size is scaled by the UI text scale gUITextScale
   (0.733333). */
void drawShadowedText(s32 fontSet, s32 color, const char *fmt, f32 size, f32 x, f32 y, ...) {
    char textBuffer[0x200];
    va_list args;
    va_start(args, y);
    vsprintf(textBuffer, fmt, args);
    queueTextDraw(textBuffer, fontSet & 0xFF000000, color, 0,
                TEXT_SHADOW_OFFSET + x, y - TEXT_SHADOW_OFFSET, gUITextScale * size);
    queueTextDraw(textBuffer, fontSet, color, 0, x, y, gUITextScale * size);
}
#pragma scheduling on
#pragma pop

extern void drawTextLine(char *, s32, s32, s32, f32, f32, f32, f32, f32);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Format a string with vsprintf into a stack buffer, then draw it as one line of default UI text (scaled size, zero spacing, alpha 1) at the given position. */ void drawUITextf(s32 color, s32 lineHeight, const char *fmt, f32 scale, f32 x, f32 y, ...) {
    char textBuffer[0x200];
    va_list args;

    /* Format a string and draw it at (x, y) using the given color and scaled text size. */
    va_start(args, y);
    vsprintf(textBuffer, fmt, args);
    drawTextLine(textBuffer, gDefaultUiFont, color, lineHeight,
                x, y, gUITextScale * scale,
                gFloatZero, gFloatOne);
}

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Format a printf-style dash-helper message into a 512-byte buffer and draw it with the
   dash font via drawFormattedTextLine (spacing 0, alpha 1, "%s" passthrough) in the given color/font
   at the scaled position; panics with "dashhelper: oversized text elem" if the buffer
   overflows, and does nothing until dashFont is loaded. */
void drawDashHelperText(s32 color, s32 fontId, const char *fmt, f32 y, f32 x, f32 scale, ...) {
    char buffer[0x200];
    va_list args;

    if (dashFont != 0) {
        va_start(args, scale);
        vsprintf(buffer, fmt, args);
        if (strlen(buffer) >= 0x200)
            Abend_Panic((void *)lbl_802FC518, strlen(buffer), fmt);
        drawFormattedTextLine(x, dashFont, scale, color,
                    gFloatZero, y, fontId, gFloatOne,
                    (const char *)&sPercentSFormatString, buffer);
    }
}
#pragma scheduling on
#pragma pop

#pragma scheduling on
#pragma pop

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* printf-style text draw: format the message into a scratch buffer, then queue a
   word-wrapped draw (Text_drawWordWrapped) with the default UI font, the given color
   and flags at (x, y), wrapped at `width` and scaled by `scale` times gUITextScale.
   The trailing 1 selects the queued-draw mode. */
void drawWordWrappedText(s32 color, s32 flags, f32 scale, f32 x, f32 y, f32 width, const char *fmt, ...) {
    char message[0x200];
    va_list args;
    va_start(args, fmt);
    vsprintf(message, fmt, args);
    Text_drawWordWrapped(message, gDefaultUiFont,
                x, y, width,
                gUITextScale * scale,
                gFloatZero, gFloatOne,
                color, flags, 1);
}

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* printf-style draw with the large font: formats the message into a scratch buffer
   and queues a draw of it (drawTextLine) with the "bigtext.gtx" font context
   (bigTextFontHandle) in the given colour and line height, at (x, y) and at the given
   text scale -- unlike drawUITextf, which draws the same way with the normal UI
   font, the scale is used as-is and not multiplied by the UI scale gUITextScale.
   The two trailing floats are the default 0.0f and 1.0f pen values. */
/* printf-style draw with the large font: formats the message into a scratch buffer and queues drawTextLine with the bigtext.gtx font, scale as-is, trailing 0.0f/1.0f pen defaults. */ void drawBigTextf(s32 color, s32 lineHeight, const char *fmt, f32 scale, f32 x, f32 y, ...) {
    char textBuffer[0x200];
    va_list args;
    va_start(args, y);
    vsprintf(textBuffer, fmt, args);
    drawTextLine(textBuffer, bigTextFontHandle, color, lineHeight, x, y, scale, gFloatZero, gFloatOne);
}
#pragma scheduling on
#pragma pop

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Draw a message inside a label box at a layout region: an entry count of three
 * or more selects the highlighted style, then the panel, its border strips and
 * the scaled text are drawn. */
void drawUiLabel(s32 message, s32 regionId, s32 unused) {
    extern s32 getPlayerEntryCount(void);
    extern f32 scaledTextWidth(f32, s32);
    extern f32 getLayoutRegionBaseX(s32);
    extern f32 getLayoutRegionSplitTop(s32);
    extern void queueColoredQuad(s32, f32, f32, f32, f32);
    extern void queueHorizontalLabelBorder(f32, f32, f32);
    extern void queueVerticalLabelBorder(f64, f64, f64);
    extern void drawScaledText(s32, s32, const char *, f32, f32, f32, ...);
    extern f32 gFloatHalf;
    extern f32 gFloatOne;
    extern f32 sRowHeightTwentyThree;
    extern f32 lbl_805602F8;
    extern f32 lbl_80560314;
    extern f32 lbl_80560318;
    s32 entryCount;
    s32 temp;
    s32 mask;
    s32 textOffset;
    s32 isHighlighted;
    f32 boxHeight;
    f32 textScale;
    f32 boxWidth;
    f32 boxX;
    f32 baseX;
    f32 textY;

    entryCount = getPlayerEntryCount();
    temp = entryCount ^ 2;
    mask = temp >> 1;
    temp &= entryCount;
    temp = mask - temp;
    isHighlighted = ((u32)temp) >> 31;
    if (isHighlighted != 0)
        textScale = gFloatOne;
    else
        textScale = lbl_80560318;
    boxWidth = lbl_805602F8 + scaledTextWidth(textScale, message);
    if (isHighlighted != 0)
        boxHeight = sRowHeightTwentyThree;
    else
        boxHeight = lbl_80560314;
    boxX = (-boxWidth * gFloatHalf) + getLayoutRegionBaseX(regionId);
    baseX = getLayoutRegionBaseX(regionId);
    textOffset = (isHighlighted != 0) ? 0 : -0x28;
    textY = (f32)textOffset + getLayoutRegionSplitTop(regionId);
    queueColoredQuad(0x90000000, boxX, textY, boxWidth, boxHeight);
    queueHorizontalLabelBorder(boxX, gFloatOne + textY, gFloatOne + boxWidth);
    queueVerticalLabelBorder(boxX + boxWidth, textY, boxHeight);
    queueHorizontalLabelBorder(boxX, textY - boxHeight, gFloatOne + boxWidth);
    queueVerticalLabelBorder(boxX, textY, boxHeight);
    drawScaledText(-1, 0xC, (const char *)message, textScale, baseX, textY);
}
#pragma scheduling on
#pragma use_lmw_stmw reset
#pragma pop
extern void addTextToHudList2(char *, s32);
extern f32 gFloatZero;
extern f32 getTextWidth(s32, f32);
extern f32 getPictureHeight(s32, s32);
extern f32 gFloatHalf;
extern f32 gFloatOne;
extern f32 lbl_80560290;
extern f32 lbl_805602F8;
extern f32 lbl_805602FC;
extern s32 gUiTextScaleDivisor;
extern s32 dashFont;
  extern UnkF22C *saveDataObject;
  extern char lbl_802FC518[];
  extern s32 sPercentSFormatString;
  extern void drawFormattedTextLine(f32, s32, f32, s32, f32, f32, s32, f32, const char *, ...);
typedef void (*RegisterTextEntry)(s32 name, s32 id);
/* Register an impaired-driver text line under HUD list id 0xD. */ void registerImpairedText(s32 text) {
    /* Register a text entry under the fixed id 0xD (13). */
    ((RegisterTextEntry)addTextToHudList2)(text, 0xD);
}

#pragma push
#pragma processor 750
#pragma paired_single off
void drawEventMessage(s32 x, s32 y, s32 textId) {
#define msgBoxPadX        lbl_80560310  /* 14.0f: extra width added around the text */
#define msgBoxPadY        lbl_8056031C  /* 6.0f: extra height added around the text */
#define screenRightEdge   lbl_80560320  /* 320.0f */
#define screenBottomEdge  sCenterItemMaxWidthWide  /* 240.0f */
#define centerScale       gFloatHalf  /* 0.5f */
#define uiTextScaleMetric gUiTextScaleDivisor
#define percentSFormat    sPercentSFormatString  /* "%s" */
    extern s32 scaledTextWidthFixed();
    extern s32 scaleByFontMetric(s32);
    extern f32 metricToScale(s32);
    extern void queueColoredQuad(s32, f32, f32, f32, f32);
    extern f32 msgBoxPadX;
    extern f32 msgBoxPadY;
    extern f32 screenRightEdge;
    extern f32 screenBottomEdge;
    f32 textWidth;
    f32 boxWidth;
    f32 boxLeft;
    f32 boxTop;
    f32 boxHeight;
    f32 anchorX;
    f32 xFloat;
    f32 textScale;

    /* Draw an event message: queue a translucent background quad (color 0x80000000) sized to
       the message text (textId) plus fixed padding, anchored at (x - 320, 240 - y), then draw
       the text itself with drawScaledText at full UI scale. */
    textWidth = (f32)((s32 (*)(s32, s32))scaledTextWidthFixed)(0x10, textId);
    boxWidth = msgBoxPadX + textWidth;
    boxHeight = msgBoxPadY + (f32)scaleByFontMetric(0x10);
    xFloat = (f32)x;
    anchorX = xFloat - screenRightEdge;
    boxLeft = anchorX - (boxWidth * centerScale);
    boxTop = (screenBottomEdge - (f32)y) + (boxHeight * centerScale);
    ((void (*)(s32, f32, f32, f32, f32, f32, f32))queueColoredQuad)(0x80000000, boxLeft, boxTop, boxWidth, boxHeight, anchorX, xFloat);
    textScale = metricToScale(uiTextScaleMetric);
    ((void (*)(s32, s32, const char *, f32, ...))drawScaledText)(-1, 0x14, (const char *)&percentSFormat, textScale, textId, boxLeft, boxTop);
#undef percentSFormat
#undef uiTextScaleMetric
#undef centerScale
#undef screenBottomEdge
#undef screenRightEdge
#undef msgBoxPadY
#undef msgBoxPadX
}
#pragma push
#pragma processor 750
#pragma paired_single off
/* Scaled text width in fixed units: measure text at scale 1.0, multiply by scaleValue, divide by gUiTextScaleDivisor. */ s32 scaledTextWidthFixed(s32 scaleValue, s32 text) {
    /* Return a scaled text width in fixed units: measure text with the default UI font and scale factor 1.0, multiply by scaleValue, and divide by gUiTextScaleDivisor. */
    f32 defaultScale = 1.0f;
    return (s32)(((f32)scaleValue * ((f32 (*)(s32, s32, f32))getTextWidth)(gDefaultUiFont, text, defaultScale)) / (f32)gUiTextScaleDivisor);
}
#pragma pop
/* Measures text width with the default UI font, scaled by the given factor and the UI text scale. */
/* Text width of a string in the default UI font, scaled by the given factor and gUITextScale. */ f32 scaledTextWidth(f32 scale, s32 text) {
    return (scale * ((f32 (*)(s32, s32, f32))getTextWidth)(gDefaultUiFont, text, gFloatOne)) * gUITextScale;
}
#pragma pop
extern s32 gUiTextScaleDivisor;
#pragma push
#pragma processor 750
#pragma paired_single off
#pragma fp_contract off
/* Scale a value by the UI text scale (gUITextScale) and the default font's glyph height. */ f32 scaledTextHeight(f32 value) {
    /* Scale a value by the UI text scale factor (gUITextScale) and a count
     * queried from the UI/font object (gDefaultUiFont). */
    f32 glyphHeight;
    glyphHeight = (f32)fontGlyphHeight(gDefaultUiFont);
    return gUITextScale * (value * glyphHeight);
}
#pragma pop
/* Scale an integer value by the default UI font's glyph height using fixed point:
 * (value * fontGlyphHeight(gDefaultUiFont)) / gUiTextScaleDivisor. */
s32 scaleByFontMetric(s32 value) {
    extern s32 fontGlyphHeight(s32);
    extern s32 gDefaultUiFont;
    extern s32 gUiTextScaleDivisor;
    return (s32)(value * fontGlyphHeight(gDefaultUiFont)) / (s32)gUiTextScaleDivisor;
}

extern s32 fontGlyphHeight(s32);
extern s32 gDefaultUiFont;
extern s32 gUiTextScaleDivisor;
extern f32 gUITextScale;
extern f64 lbl_80560268;
/* Convert a signed integer to float divided by a fixed-point scale constant. */
/* Convert a metric value to UI scale units by dividing by gUiTextScaleDivisor. */ f32 metricToScale(s32 value)
{
    return (f32)value / (f32)gUiTextScaleDivisor;
}

#pragma dont_inline drawSolidQuad
/* Sets up and draws an axis-aligned colored quad using the same color for all corners. */
/* Draw an axis-aligned single-colour quad: reset the draw list, draw it via drawGradientQuad with the same colour on all four corners, then restore the render mode. */ void drawSolidQuad(s32 color, f32 left, f32 top, f32 width, f32 height) {
    f32 sp8;
    f32 spC;
    f32 sp10;
    f32 sp14;
    s32 sp18;
    s32 sp1C;

    sp8 = left;
    spC = top;
    sp10 = width;
    sp14 = height;
    sp18 = color;
    sp1C = color;
    beginQuadDrawBatch();
    drawGradientQuad(left, top, width, height, color, color);
    restoreNormalRenderMode();
}

extern void fillVertex(void *, s32, f32, f32, f32, f32, f32);
extern void DrawList_SubmitTriangles(void *, s32, u16 *, s32);
struct QuadIndexList {
    u16 idx[6];
};
extern struct QuadIndexList quadIndexList;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling on
void drawGradientQuad(f32 left, f32 top, f32 width, f32 height, s32 colorTop, s32 colorBottom) {
    /* Draw an axis-aligned two-colour quad: four untextured vertices (z = 1, s = t = 0)
     * with colorTop on the (left, top) and (left, top - height) corners and
     * colorBottom on the two right-hand corners, submitted as two triangles with the
     * shared quad index list. */
    struct Frame {
        struct QuadIndexList indices;
        u8 pad[4];
        f32 topLeft[6];
        f32 topRight[6];
        f32 bottomLeft[6];
        f32 bottomRight[6];
    } __attribute__((aligned(16))) frame;

    fillVertex(frame.topLeft, colorTop, left, top, 1.0f, 0.0f, 0.0f);
    fillVertex(frame.topRight, colorBottom, left + width, top, 1.0f, 0.0f, 0.0f);
    fillVertex(frame.bottomLeft, colorTop, left, top - height, 1.0f, 0.0f, 0.0f);
    fillVertex(frame.bottomRight, colorBottom, left + width, top - height, 1.0f, 0.0f, 0.0f);
    frame.indices = quadIndexList;
    DrawList_SubmitTriangles(frame.topLeft, 4, frame.indices.idx, 6);
}
#pragma pop
/* Reset the draw list with no texture slot selected (-1), then begin drawing a quad. */
void beginQuadDrawBatch(void) {
    DrawList_ResetAndBeginMode2(-1);
}

/* Tail-call wrapper for DrawList_RestoreNormalMode: restores the
 * normal GX render mode after a batched quad flush (flushQueuedQuads). */
/* Tail-call wrapper: restores the normal GX render mode after a batched quad flush (flushQueuedQuads). */ void restoreNormalRenderMode(void) {
    DrawList_RestoreNormalMode();
}

/* Buffer a colored quad entry (left, top, width, height, color) if the queue has space. */
/* Buffer a colored quad entry (left, top, width, height, color on both corners) in the HUD quad queue if there is space; flushQueuedQuads replays it later. */ void queueColoredQuad(s32 color, float left, float top, float width, float height) {
    volatile s32 spill_color_a;
    volatile s32 spill_color_b;
    volatile float spill_height;
    volatile float spill_width;
    volatile float spill_top;
    volatile float spill_left;
    register s32 index;
    index = gQueuedQuadCount;
    spill_left = left;
    spill_top = top;
    spill_width = width;
    spill_height = height;
    spill_color_b = color;
    spill_color_a = color;
    if (index < 0x100) {
        Unk0x18 *entry = &gQueuedQuadEntries[index];
        entry->unk_0x00 = (float)(double)left;
        entry->unk_0x04 = (float)(double)top;
        entry->unk_0x08 = (float)(double)width;
        entry->unk_0x0C = (float)(double)height;
        entry->unk_0x10 = color;
        gQueuedQuadCount = index + 1;
        entry->unk_0x14 = color;
    }
}

#pragma dont_inline on
#pragma scheduling invalid_target
/* Replays the buffered gradient quads and resets the queue count. */ void *flushQueuedQuads(void *unused) {
    /* Flush queued quad entries: replay each buffered entry through drawGradientQuad
     * and reset the entry count. */
    Unk0x18 *quad;
    s32 quadIndex;

    if (gQueuedQuadCount > 0) {
        beginQuadDrawBatch();
        quad = gQueuedQuadEntries;
        quadIndex = 0;
        while (quadIndex < gQueuedQuadCount) {
            drawGradientQuad(quad->unk_0x00, quad->unk_0x04, quad->unk_0x08,
                        quad->unk_0x0C, quad->unk_0x10, quad->unk_0x14);
            quad++;
            quadIndex++;
        }
        restoreNormalRenderMode();
        gQueuedQuadCount = 0;
    }
}
#pragma scheduling on
/* Queue a horizontal label-border strip pair: a white quad (x, y, stripWidth,
   table height from lbl_802ED758[3]) followed by a black shadow quad offset
   (+1, -1) with the height from lbl_802ED770[3], appended to the queued-quad
   buffer used by drawUiLabel. */
void queueHorizontalLabelBorder(f32 x, f32 y, f32 stripWidth) {
    volatile s32 sp34, sp30;
    volatile f32 sp2C, sp28, sp24, sp20;
    volatile s32 sp1C, sp18;
    volatile f32 sp14, sp10, spC, sp8;
    register s32 index, next, offset, count;
    register u32 *configA, *configB;
    register Unk0x18 *base, *current, *following;
    register f32 temp_f0, temp_f4, temp_f5, temp_f6, temp_f7, temp_f8, temp_f9;
    s32 word;
    s32 a0, a1, a2, b0, b1, b2;
    register s32 value484, value488;
    s32 temp;

    index = gQueuedQuadCount;
    if (index < 0xFF) {
        u32 *temp2;
        offset = index * 0x18;
        temp_f0 = *(volatile f32 *)&gFloatOne;
        temp_f8 = (f32)(double)x;
        temp = *(volatile s32 *)&sHudColorWhite64;
        value488 = *(volatile s32 *)&sHudColorBlack64;
        value484 = temp;
        base = gQueuedQuadEntries;
        temp_f7 = (f32)(double)y;
        temp2 = (u32 *)&lbl_802ED758;
        configA = temp2;
        temp_f6 = (f32)(double)stripWidth;
        temp_f5 = temp_f0 + x;
        temp_f4 = y - temp_f0;
        current = (Unk0x18 *)((u8 *)base + offset);
        word = configA[3];
        current->unk_0x00 = temp_f8;
        configB = (u32 *)&lbl_802ED770;
        *(volatile u32 *)&sp2C = word;
        next = index + 1;
        offset = next * 0x18;
        a0 = configA[0];
        current->unk_0x04 = temp_f7;
        temp_f9 = sp2C;
        current->unk_0x08 = temp_f6;
        following = (Unk0x18 *)((u8 *)base + offset);
        b0 = configB[0];
        a1 = configA[1];
        current->unk_0x0C = temp_f9;
        word = configB[3];
        count = next + 1;
        current->unk_0x10 = value484;
        *(volatile u32 *)&sp14 = word;
        current->unk_0x14 = value484;
        b1 = configB[1];
        a2 = configA[2];
        following->unk_0x00 = temp_f5;
        b2 = configB[2];
        following->unk_0x04 = temp_f4;
        temp_f9 = sp14;
        following->unk_0x08 = temp_f6;
        following->unk_0x0C = temp_f9;
        *(volatile u32 *)&sp20 = a0;
        *(volatile u32 *)&sp24 = a1;
        *(volatile u32 *)&sp28 = a2;
        *(volatile u32 *)&sp8 = b0;
        *(volatile u32 *)&spC = b1;
        *(volatile u32 *)&sp10 = b2;
        following->unk_0x10 = value488;
        sp20 = x;
        sp24 = y;
        sp28 = stripWidth;
        sp30 = value484;
        sp34 = value484;
        sp8 = temp_f5;
        spC = temp_f4;
        sp10 = stripWidth;
        sp18 = value488;
        sp1C = value488;
        gQueuedQuadCount = count;
        following->unk_0x14 = value488;
    }
}
#pragma scheduling invalid_target
extern u32 lbl_802ED788[];
extern u32 lbl_802ED7A0[];
extern s32 sHudColorWhite64;
extern s32 sHudColorBlack64;
#pragma scheduling invalid_target
/* Queue a vertical label-border strip pair: a white quad (x, y, table width from
   lbl_802ED788[2], stripHeight) followed by a black shadow quad offset (+1, -1)
   with the width from lbl_802ED7A0[2], appended to the queued-quad buffer used by
   drawUiLabel. */
void queueVerticalLabelBorder(f64 x, f64 y, f64 stripHeight) {
    register u32 *configA;
    register Unk0x18 *current;
    volatile s32 sp34, sp30;
    volatile f32 sp2C, sp28, sp24, sp20;
    volatile s32 sp1C, sp18;
    volatile f32 sp14, sp10, spC, sp8;
    register s32 index, next, offset;
    register u32 *configB;
    register Unk0x18 *base;
    register Unk0x18 *following;
    register s32 value484;
    register s32 value488;
    register f32 temp_f0;
    register f32 temp_f5;
    register f32 temp_f6;
    register f32 temp_f4_2;
    register f32 temp_f4_1;
    u32 word;

    index = gQueuedQuadCount;
    if (index < 0xFF) {
        f32 temp;
        configA = (u32 *)&lbl_802ED788;
        value484 = *(volatile s32 *)&sHudColorWhite64;
        temp_f0 = (f32)x;
        offset = index * 0x18;
        word = configA[2];
        temp_f5 = (f32)y;
        value488 = *(volatile s32 *)&sHudColorBlack64;
        base = gQueuedQuadEntries;
        temp_f6 = (f32)stripHeight;
        *(volatile u32 *)&sp28 = word;
        current = (Unk0x18 *)((u8 *)base + offset);
        next = index + 1;
        current->unk_0x00 = temp_f0;
        current->unk_0x04 = temp_f5;
        current->unk_0x08 = sp28;
        current->unk_0x0C = temp_f6;
        current->unk_0x14 = value484;
        current->unk_0x10 = value484;
        temp_f4_1 = *(volatile f32 *)&gFloatOne;
        temp = temp_f4_1 + (f32)x;
        temp_f5 = temp;
        temp_f4_2 = (f32)y - temp_f4_1;
        configB = (u32 *)&lbl_802ED7A0;
        *(volatile u32 *)&sp10 = configB[2];
        offset = next * 0x18;
        following = (Unk0x18 *)((u8 *)base + offset);
        *(volatile u32 *)&sp20 = configA[0];
        following->unk_0x04 = temp_f4_2;
        following->unk_0x00 = temp_f5;
        *(volatile u32 *)&sp24 = configA[1];
        *(volatile u32 *)&sp2C = configA[3];
        following->unk_0x08 = sp10;
        following->unk_0x0C = temp_f6;
        *(volatile u32 *)&sp8 = configB[0];
        *(volatile u32 *)&spC = configB[1];
        *(volatile u32 *)&sp14 = configB[3];
        following->unk_0x10 = value488;
        sp20 = (f32)x;
        sp24 = (f32)y;
        sp2C = (f32)stripHeight;
        sp30 = value484;
        sp34 = value484;
        sp8 = temp_f5;
        spC = temp_f4_2;
        sp14 = (f32)stripHeight;
        sp18 = value488;
        sp1C = value488;
        gQueuedQuadCount = next + 1;
        following->unk_0x14 = value488;
    }
}

void resetHudList0(void);
void resetHudList1(void);
void resetHudList2(void);
void clearAllHudLists(void) {
    /* Empty all three HUD display lists: clear each list's entry count and
     * active flag. Counterpart to drawAllHudLists, which draws all three. */
    resetHudList0();
    resetHudList1();
    resetHudList2();
}

typedef struct Unk80350F88Entry {
    char name[0x28];
    u8 unk_0x28;
    u8 pad_0x29[3];
    s32 unk_0x2C;
    s32 unk_0x30;
    s32 unk_0x34;
    s32 unk_0x38;
    f32 unk_0x3C;
} Unk80350F88Entry;

typedef struct Unk80350F88 {
    s32 unk_0x00;
    u8 unk_0x04;
    u8 pad_0x05[3];
    Unk80350F88Entry entries[10];
    s32 unk_0x288;
} Unk80350F88;
extern char *strncpy(char *, const char *, unsigned long);
extern f32 gFloatOne;
extern f32 gFloatZero;
extern void drawPicture(f32, f32, f32, f32, f32, f32);
extern void drawPictureScaled(s32, s32, s32, f32, f32, f32, f32, f32);
extern void drawPictureAt(f32, f32, f32, f32, s32, s32);
/* Draw one art-set picture at (x,y): unscaled via drawPicture at the default scale, otherwise a sized quad. */ void drawPictureAt(f32 x, f32 y, f32 scaleX, f32 scaleY, s32 artSet, s32 pictureIndex) {
    /* Draw a picture at (x,y): when both scales are the DEFAULT_SCALE (zero)
       draw it unscaled via drawPicture, otherwise draw a sized quad. */
    if (DEFAULT_SCALE == scaleX && DEFAULT_SCALE == scaleY) {
        drawPicture(x, y, ONE_PIXEL, scaleY, scaleY, scaleX);
    } else {
        drawPictureScaled(artSet, pictureIndex, -1, x, y, ONE_PIXEL, scaleX, scaleY);
    }
}
#pragma scheduling off
/* Clear the HUD display list at gHudList0: zero its entry count at +0x288 and its active flag at +0x4. */ void resetHudList0(void) {
    /* Clear the HUD display list at gHudList0: zero its entry count at
     * +0x288 and its active flag at +0x4. */
    s8 *hudList;
    s32 *entryCount;
    hudList = (s8 *)&gHudList0;
    entryCount = (s32 *)(hudList + 0x288);
    *entryCount = 0;
    *(s8 *)(hudList + 0x4) = 0;
}

/* Clear the second HUD display list (gHudList1): zero its entry count at +0x288 and its active flag at +0x4. */ void resetHudList1(void) {
    /* Clear the second HUD display list (gHudList1): zero its entry count
       at +0x288 and its active flag at +0x4. */
    s8 *hudList;
    s32 *entryCount;
    hudList = (s8 *)&gHudList1;
    entryCount = (s32 *)(hudList + 0x288);
    *entryCount = 0;
    *(s8 *)(hudList + 0x4) = 0;
}

/* Clear the third HUD display list (gHudList2): zero its entry count at +0x288 and its active flag at +0x4. */ void resetHudList2(void) {
    /* Clear the HUD display list at gHudList2: zero its entry count at
     * +0x288 and its active flag at +0x4. */
    s8 *hudList;
    s32 *entryCount;
    hudList = (s8 *)&gHudList2;
    entryCount = (s32 *)(hudList + 0x288);
    *entryCount = 0;
    *(s8 *)(hudList + 0x4) = 0;
}

#pragma scheduling on
extern void drawUiFrameAt(s32, s32, f32, f32, f32, f32);
extern void drawLeftHudList(s32);
extern void drawRightHudList(s32);
extern void drawCenterHudList(s32);
#pragma push
#pragma scheduling 750
/* Append one 2D marker entry to HUD list 0 (gHudList0, the left list): copy up to
   0x28 bytes of the marker name (MSG_DAMAGE / MSG_KILLED), then store x/y at
   +0x2C/+0x30, z at +0x34 as 0, the icon id at +0x38 and the scale float at
   +0x3C; the entry count at +0x288 is bumped first.  Used by the damage/incident
   HUD code (see addHudListMarker3D for the z-coordinate variant). */
void addHudListMarker(char *name, s32 x, s32 y, s32 iconId, f32 scale) {
    s32 idx;
    Unk80350F88 *base;
    volatile Unk80350F88Entry *entry;
    char *n;
    base = (Unk80350F88 *)&gHudList0;
    idx = base->unk_0x288;
    n = name;
    base->unk_0x288 = idx + 1;
    entry = &base->entries[idx];
    strncpy((char *)entry->name, n, 0x28);
    entry->unk_0x28 = 0;
    entry->unk_0x2C = x;
    entry->unk_0x30 = y;
    entry->unk_0x34 = 0;
    entry->unk_0x38 = iconId;
    entry->unk_0x3C = scale;
}
#pragma pop
void addTextToHudList2(char *name, s32 id) {
    extern f32 gCenterItemMaxWidth;
    extern f32 getCenterItemScale(s32);
    extern f32 scaledTextWidth(f32, s32);
    extern void *memset(void *, s32, u32);
    extern char *strncpy(char *, const char *, unsigned long);
    char buf[0x200];
    Unk80350F88 *root;
    volatile Unk80350F88Entry *entry;
    char *bufp;
    register char *namep;
    s32 zero;
    s32 len;
    s32 space;
    s32 idx;
    s32 i;
    f32 temp_f31;
    f32 temp_f30;
    f32 temp_f29;

    temp_f30 = gCenterItemMaxWidth;
    temp_f29 = getCenterItemScale(id);
    if (scaledTextWidth(temp_f29, (s32)name) > temp_f30) {
        root = (Unk80350F88 *)&gHudList2;
        temp_f31 = gFloatOne;
        bufp = buf;
        zero = 0;
        namep = name;
        while (*namep != 0) {
            memset(buf, zero, 0x200);
            len = 0;
            space = -1;
            while (*namep != 0 && *namep != '\n' && scaledTextWidth(temp_f29, (s32)buf) < temp_f30) {
                if (*(volatile char *)namep == ' ') {
                    space = len;
                    len = space;
                }
                buf[len] = *namep;
                namep++;
                len++;
            }
            if (*namep == '\n') {
                namep++;
            } else if (*namep != 0 && space >= 0) {
                buf[space] = (char)zero;
                namep -= (len - space) - 1;
            }
            idx = root->unk_0x288;
            root->unk_0x288 = idx + 1;
            entry = &root->entries[idx];
            strncpy((char *)entry->name, buf, 0x28);
            entry->unk_0x28 = (u8)zero;
            entry->unk_0x2C = zero;
            entry->unk_0x30 = zero;
            entry->unk_0x34 = zero;
            entry->unk_0x38 = id;
            entry->unk_0x3C = temp_f31;
        }
    } else {
        root = (Unk80350F88 *)&gHudList2;
        idx = root->unk_0x288;
        root->unk_0x288 = idx + 1;
        entry = &root->entries[idx];
        strncpy((char *)entry->name, name, 0x28);
        entry->unk_0x28 = 0;
        entry->unk_0x2C = 0;
        entry->unk_0x30 = 0;
        entry->unk_0x34 = 0;
        entry->unk_0x38 = id;
        entry->unk_0x3C = gFloatOne;
    }
}
#pragma push
#pragma optimization_level 1
#pragma use_lmw_stmw off
#pragma scheduling 603
/* Like addHudListMarker, but the entry also carries a z coordinate at +0x34
   (store order differs: +0x38/+0x3C before +0x34); the alternate-mode damage
   marker in the HUD code uses it. */
void addHudListMarker3D(char *name, s32 x, s32 y, s32 z, s32 iconId, f32 scale) {
    s32 idx;
    Unk80350F88 *base;
    volatile Unk80350F88Entry *entry;
    char *n;

    base = (Unk80350F88 *)&gHudList0;
    idx = base->unk_0x288;
    n = name;
    base->unk_0x288 = idx + 1;
    entry = &base->entries[idx];
    strncpy((char *)entry->name, n, 0x28);
    entry->unk_0x28 = 0;
    entry->unk_0x2C = x;
    entry->unk_0x30 = y;
    entry->unk_0x38 = iconId;
    entry->unk_0x3C = scale;
    entry->unk_0x34 = z;
}
#pragma pop
/* Draw all three HUD lists for one player: list 0 (drawLeftHudList), list 1 (drawRightHudList)
   and the shared layout list gHudList2 (drawCenterHudList); a negative playerIndex
   selects the shared default layout. */
void drawAllHudLists(s32 playerIndex) {
    extern void drawLeftHudList(s32);
    extern void drawRightHudList(s32);
    extern void drawCenterHudList(s32);
    drawLeftHudList(playerIndex);
    drawRightHudList(playerIndex);
    drawCenterHudList(playerIndex);
}

/* Alternate entry to the 9-slice frame drawer: tail-call drawUiFrameAt with the cached frame art-set handle, forwarding color and the four float coords/scales still live in the float registers. */ void drawUiFrameAlt(s32 color) {
    /* Alternate entry to the 9-slice frame drawer: tail-call drawUiFrameAt with the
       cached frame art-set handle (frameArtSet) in its second slot, forwarding
       color and the four float coords/scales still live in the float registers. */
    ((void (*)(s32, s32))drawUiFrameAt)(color, frameArtSet);
}

extern f32 getPictureWidth(s32, s32);
/* Draws a 9-slice UI frame from the art-set `artSet` in `color`: the four
   corner slices (0-3) go at their corners, the four edge slices (4-7) are
   stretched between them and the middle slice (8) fills the interior.
   frameX/frameY is the top-left corner; frameW/frameH the outer size. */
void drawUiFrameAt(s32 arg0, s32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    struct {
        f32 x;
        f32 y;
    } pos;
    f32 w;
    f32 h;
    f32 t;

    w = getPictureWidth(arg1, 0);
    h = getPictureHeight(arg1, 0);
    pos.x = farg0;
    pos.y = farg1;
    drawPictureScaled(arg1, 0, arg0, pos.x, pos.y, gFloatZero, w, h);

    w = getPictureWidth(arg1, 1);
    pos.x = (farg0 + farg2) - w;
    pos.y = farg1;
    h = getPictureHeight(arg1, 1);
    drawPictureScaled(arg1, 1, arg0, pos.x, pos.y, gFloatZero, w, h);

    w = getPictureWidth(arg1, 2);
    t = getPictureHeight(arg1, 2);
    pos.x = farg0;
    pos.y = t + (farg1 - farg3);
    h = getPictureHeight(arg1, 2);
    drawPictureScaled(arg1, 2, arg0, pos.x, pos.y, gFloatZero, w, h);

    w = getPictureWidth(arg1, 3);
    pos.x = (farg0 + farg2) - w;
    t = getPictureHeight(arg1, 3);
    pos.y = t + (farg1 - farg3);
    h = getPictureHeight(arg1, 3);
    drawPictureScaled(arg1, 3, arg0, pos.x, pos.y, gFloatZero, w, h);

    t = getPictureWidth(arg1, 0);
    pos.x = farg0 + t;
    pos.y = farg1;
    w = farg2 - (t + getPictureWidth(arg1, 1));
    h = getPictureHeight(arg1, 0);
    drawPictureScaled(arg1, 4, arg0, pos.x, pos.y, gFloatZero, w, h);

    t = getPictureWidth(arg1, 2);
    pos.x = farg0 + t;
    w = farg2 - (t + getPictureWidth(arg1, 3));
    {
        f32 h5 = getPictureHeight(arg1, 2);
        pos.y = h5 + (farg1 - farg3);
        drawPictureScaled(arg1, 5, arg0, pos.x, pos.y, 0.0f, w, h5);
    }

    w = getPictureWidth(arg1, 0);
    t = getPictureHeight(arg1, 0);
    pos.x = farg0;
    pos.y = farg1 - t;
    h = farg3 - (t + getPictureHeight(arg1, 2));
    drawPictureScaled(arg1, 6, arg0, pos.x, pos.y, gFloatZero, w, h);

    w = getPictureWidth(arg1, 1);
    pos.x = (farg0 + farg2) - w;
    t = getPictureHeight(arg1, 1);
    pos.y = farg1 - t;
    h = farg3 - (t + getPictureHeight(arg1, 3));
    drawPictureScaled(arg1, 7, arg0, pos.x, pos.y, gFloatZero, w, h);

    t = getPictureWidth(arg1, 0);
    pos.x = farg0 + t;
    w = (farg2 - t) - getPictureWidth(arg1, 1);
    t = getPictureHeight(arg1, 0);
    pos.y = farg1 - t;
    h = (farg3 - t) - getPictureHeight(arg1, 2);
    drawPictureScaled(arg1, 8, arg0, pos.x, pos.y, gFloatZero, w, h);
}
#pragma scheduling on
extern f64 sin(f32);
extern f64 cos(f32);
extern s32 getCurrentUIContext(void);
extern void DrawList_beginMode2Draw(s32, s32);
extern s32 beginMeshPass(s32);
extern s32 addMeshVertex(s32, s32, f32, f32, f32, f32, f32);
extern void endMeshPass(void);
extern f32 gFloatHalf, gFloatOne, gFloatZero, lbl_805602E0, lbl_805602E4;
extern f32 lbl_805602E0;
extern f32 lbl_805602E4;
 #pragma scheduling on
 #define FPRBIND(n, r) register float n a##sm(r)
/* Draw `count` screen-space quads in one mode-2 mesh pass (the primitive behind
   drawScreenSpaceLines): begin DrawList_beginMode2Draw(layer, current UI context)
   and beginMeshPass(count*4), then per quad emit four addMeshVertex calls at the
   screen position (farg0, farg1) rotated by the angle farg4 (sin/cos scaled by
   farg2, aspect farg3/farg2), each vertex colour lerped between the two endpoint
   colours (farg6/farg7 and the sp8/spC stack arguments) by a clamped
   0..1 parameter.  arg0 is the packed mesh colour/base id, arg1 the quad count,
   arg2 the draw layer. */
void drawScreenSpaceQuads(s32 arg0, s32 arg1, s32 arg2, register f32 farg0, register f32 farg1, register f32 farg2, register f32 farg3, register f32 farg4, register f32 farg5, register f32 farg6, register f32 farg7, register f32 arg_sp8, register f32 arg_spC)
{
  volatile f32 sp14;
  volatile f32 sp10;
  volatile f32 spC;
  volatile f32 sp8;
  f32 temp_f0;
  f32 temp_f0_2;
  f32 temp_f0_3;
  f32 temp_f0_4;
  f32 temp_f23;
  f32 temp_f25;
  f32 temp_f1_2;
  f32 temp_f28;
  f32 temp_f27;
  f32 temp_f29;
  f32 temp_f26;
  f32 temp_f2;
  f32 temp_f2_2;
  f32 temp_f30;
  f32 temp_f31;
  f32 temp_f3;
  f32 temp_f4_1;
  f32 temp_f4_2_;
  f32 temp_f4_2;
  f32 temp_f4_3;
  f32 temp_f5;
  f32 var_f0;
  f32 var_f0_2;
  f32 var_f1;
  f32 var_f1_2;
  f32 var_f3;
  f32 temp_f23_2;
  f32 var_f4;
  f32 var_f5;
  f32 var_f5_2;
  f32 temp_f25_2;
  f32 w;
  f64 temp_f1;
  s32 var_r31;
  if (arg1 > 0)
  {
    DrawList_beginMode2Draw(arg2, getCurrentUIContext());
    beginMeshPass(arg1 * 4);
    w = farg4;
    temp_f25 = (f32) sin(w);
    temp_f1 = cos(w);
    w = farg3 / farg2;
    var_f5 = gFloatOne;
    sp14 = temp_f25;
    temp_f4_1 = (f32) temp_f1;
    sp10 = temp_f4_1;
    spC = temp_f25 * farg2;
    sp8 = temp_f4_1 * farg2;
    temp_f0 = (temp_f4_1 - lbl_805602E0) / 2.0f;
    var_f5 = (var_f5 < temp_f0) ? (var_f5) : (temp_f0);
    var_f5 = (var_f5 > gFloatZero) ? (var_f5) : (gFloatZero);
    temp_f29 = farg6 + (var_f5 * (arg_sp8 - farg6));
    temp_f0_2 = sp14;
    var_f3 = gFloatOne;
    temp_f0_2 = (temp_f0_2 - var_f3) / lbl_805602E4;
    var_f3 = (var_f3 < temp_f0_2) ? (var_f3) : (temp_f0_2);
    var_f3 = (var_f3 > gFloatZero) ? (var_f3) : (gFloatZero);
    temp_f0_2 = var_f3 * (arg_spC - farg7);
    addMeshVertex(arg0, 0, farg0 + sp8, farg1 + spC, gFloatZero, temp_f29, farg7 + temp_f0_2);
    var_f4 = gFloatOne;
    temp_f0_3 = ((w * sp10) - lbl_805602E0) / 2.0f;
    var_f4 = (var_f4 < temp_f0_3) ? (var_f4) : (temp_f0_3);
    var_f4 = (var_f4 > gFloatZero) ? (var_f4) : (gFloatZero);
    temp_f29 = farg6 + (var_f4 * (arg_sp8 - farg6));
    var_f5_2 = gFloatOne;
    temp_f0_4 = ((w * sp14) - var_f5_2) / lbl_805602E4;
    var_f5_2 = (var_f5_2 < temp_f0_4) ? (var_f5_2) : (temp_f0_4);
    var_f5_2 = (var_f5_2 > gFloatZero) ? (var_f5_2) : (gFloatZero);
    temp_f0_2 = var_f5_2 * (arg_spC - farg7);
    addMeshVertex(arg0, 0, farg0 + (w * sp8), farg1 + (w * spC), gFloatZero, temp_f29, (0, farg7 + temp_f0_2));
    temp_f29 = arg_sp8 - farg6;
    temp_f25_2 = gFloatOne;
    temp_f31 = arg_spC - farg7;
    temp_f28 = gFloatZero;
    temp_f26 = lbl_805602E0;
    temp_f27 = gFloatHalf;
    var_r31 = 0;
    temp_f30 = lbl_805602E4;
    do
    {
      temp_f4_2_ = sp8;
      temp_f23 = (f32) cos(farg5);
      temp_f5 = (f32) sin(farg5);
      temp_f0_3 = spC;
      spC = (temp_f23 * temp_f0_3) + (temp_f4_2_ * temp_f5);
      temp_f4_2 = temp_f4_2_ * temp_f23;
      temp_f3 = temp_f5 * temp_f0_3;
      temp_f2 = temp_f4_2 - ((0, temp_f3));
      sp8 = temp_f2;
      temp_f4_1 = sp10;
      temp_f23_2 = (f32) cos(farg5);
      temp_f4_3 = (f32) sin(farg5);
      temp_f2_2 = (temp_f4_1 * temp_f23_2) - (sp14 * temp_f4_3);
      temp_f1_2 = (temp_f4_1 * temp_f4_3) + (sp14 * temp_f23_2);
      sp10 = temp_f2_2;
      sp14 = temp_f1_2;
      var_f1 = (temp_f2_2 - temp_f26) * temp_f27;
      if (temp_f25_2 < var_f1)
      {
        var_f1 = temp_f25_2;
      }
      var_f1 = (var_f1 > temp_f28) ? (var_f1) : (temp_f28);
      temp_f4_2 = farg6 + (var_f1 * temp_f29);
      var_f0 = (sp14 - temp_f25_2) / temp_f30;
      if (temp_f25_2 < var_f0)
      {
        var_f0 = temp_f25_2;
      }
      var_f0 = (var_f0 > temp_f28) ? (var_f0) : (temp_f28);
      ;
      addMeshVertex(arg0, 1, farg0 + sp8, farg1 + spC, gFloatZero, temp_f4_2, (0, farg7 + (var_f0 * temp_f31)));
      var_f1_2 = ((w * sp10) - temp_f26) * temp_f27;
      if (temp_f25_2 < var_f1_2)
      {
        var_f1_2 = temp_f25_2;
      }
      var_f1_2 = (var_f1_2 > temp_f28) ? (var_f1_2) : (temp_f28);
      temp_f4_2 = farg6 + (var_f1_2 * temp_f29);
      var_f0_2 = ((w * sp14) - temp_f25_2) / temp_f30;
      if (temp_f25_2 < var_f0_2)
      {
        var_f0_2 = temp_f25_2;
      }
      var_f0_2 = (var_f0_2 > temp_f28) ? (var_f0_2) : (temp_f28);
      ;
      addMeshVertex(arg0, 1, farg0 + (w * sp8), farg1 + (w * spC), gFloatZero, temp_f4_2, (0, farg7 + (var_f0_2 * temp_f31)));
      var_r31++;
    }
    while (var_r31 < arg1);
    endMeshPass();
    DrawList_RestoreNormalMode();
  }
}
#pragma scheduling invalid_target
/* Draw everything queued for this frame: flushQueuedQuads replays the quads buffered in
 * gQueuedQuadEntries through drawGradientQuad and empties that queue, then flushTextQueue draws
 * the text strings queued in the font object and empties its own.  Neither reads a
 * real argument: r3 only travels from the caller through the flush into the drawer,
 * which is why decompilers show one as the other's argument. */
/* Draw everything queued this frame: replay the buffered gradient quads, then the queued text strings. */ void flushQueuedDrawing(void *frameBase) {
    flushQueuedQuads(frameBase);
    flushTextQueue();
}

/* Discard everything queued for drawing this frame: empty the quad queue and
 * then reset the on-screen text draw queue. */
#define s_quadCount gQueuedQuadCount
/* Reset the message draw state: zero the buffered quad count and reset the text draw queue. */
void resetMessageState(void) {
    gQueuedQuadCount = 0;
    resetTextDrawQueue();
}
#undef s_quadCount

extern void computeLayoutRegionInsets(s32 *, s32 *, s32 *, s32 *);
extern s32 sLayoutPlayerCount;
extern s8 sSplitLayoutReady;
extern f32 gFloatZero, lbl_80560290, sCenterItemMaxWidthWide, lbl_805602FC;
extern f32 lbl_80560320, lbl_80560324, lbl_80560328, lbl_8056032C;
extern f32 lbl_80560330, lbl_80560334, lbl_80560338, lbl_8056033C;
extern f32 lbl_80560340, lbl_80560344;
/* Build the split-screen HUD layout for numPlayers (1, 2 or 4): store the count,
 * apply the screen's layout-region insets, fill each player's region box
 * {top, left, right, bottom, centreX} (regionAnchorRecords / gLayoutRegionTops),
 * set the whole-screen box gScreenLayoutBox (half-size when split), and raise
 * sSplitLayoutReady. Called during race setup before any HUD text is queued. */
void setupSplitScreenLayouts(s32 numPlayers)
{
    f32 sp[4][5];
    s32 insetLeft;
    s32 insetRight;
    s32 insetTop;
    s32 insetBottom;
    f32 fLeft, fRight, fTop, fBottom;
    s32 i;
    s32 count;
    s32 divY, divX;

    sLayoutPlayerCount = numPlayers;
    computeLayoutRegionInsets(&insetTop, &insetBottom, &insetLeft, &insetRight);
    fLeft = (f32)insetLeft;
    fRight = (f32)insetRight;
    fTop = (f32)insetTop;
    fBottom = (f32)insetBottom;
    if (numPlayers == 1) {
        sp[0][0] = fTop;
        sp[0][3] = fBottom;
        sp[0][1] = fLeft;
        sp[0][2] = fRight;
        sp[0][4] = 320.0f;
    } else if (numPlayers == 2) {
        sp[0][0] = fTop;
        sp[0][3] = 0.0f;
        sp[0][1] = fLeft;
        sp[0][2] = fRight;
        sp[1][0] = 0.0f;
        sp[1][3] = fBottom;
        sp[1][1] = fLeft;
        sp[1][2] = fRight;
        sp[0][4] = 320.0f;
        sp[1][4] = 320.0f;
    } else {
        sp[0][0] = fTop;
        sp[0][3] = 0.0f;
        sp[0][1] = fLeft;
        sp[0][2] = 5.0f;
        sp[1][0] = fTop;
        sp[1][3] = 0.0f;
        sp[1][1] = 5.0f;
        sp[1][2] = fRight;
        sp[2][0] = 0.0f;
        sp[2][3] = fBottom;
        sp[2][1] = fLeft;
        sp[2][2] = 5.0f;
        sp[3][0] = 0.0f;
        sp[3][3] = fBottom;
        sp[3][1] = 5.0f;
        sp[3][2] = fRight;
        sp[0][4] = (5.0f - fLeft) / 2.0f;
        sp[1][4] = (fRight - 5.0f) / 2.0f;
        sp[2][4] = (5.0f - fLeft) / 2.0f;
        sp[3][4] = (fRight - 5.0f) / 2.0f;
    }

    sFullScreenLayoutBox[0] = 240.0f - fTop;
    sFullScreenLayoutBox[3] = -240.0f + fBottom;
    sFullScreenLayoutBox[1] = -320.0f + fLeft;
    sFullScreenLayoutBox[2] = 320.0f - fRight;

    if (numPlayers < 3) {
        gScreenLayoutBox[0] = sFullScreenLayoutBox[0];
        gScreenLayoutBox[1] = sFullScreenLayoutBox[1];
        gScreenLayoutBox[2] = sFullScreenLayoutBox[2];
        gScreenLayoutBox[3] = sFullScreenLayoutBox[3];
        gScreenLayoutBox[4] = sFullScreenLayoutBox[4];
    } else {
        gScreenLayoutBox[0] = 120.0f - fTop;
        gScreenLayoutBox[3] = -120.0f + fBottom;
        gScreenLayoutBox[1] = -160.0f + fLeft;
        gScreenLayoutBox[2] = 160.0f - fRight;
    }

    count = sLayoutPlayerCount;
    divY = ((count > 1) + 1) * 2;
    divX = ((count > 2) + 1) * 2;
    for (i = 0; i < count; i++) {
        s32 j;
        f32 *dst = &regionAnchorRecords[i * 5];
        f32 *reg = gLayoutRegionTops[i];
        for (j = 0; j < 5; j++) {
            dst[j] = sp[i][j];
        }
        reg[0] = (480.0f / (f32)divY) - sp[i][0];
        reg[3] = (-480.0f / (f32)divY) + sp[i][3];
        reg[1] = (-640.0f / (f32)divX) + sp[i][1];
        reg[2] = (640.0f / (f32)divX) - sp[i][2];
        reg[4] = (reg[1] + reg[2]) / 2.0f;
        reg[5] = (reg[0] + reg[3]) / 2.0f;
    }
    sSplitLayoutReady = 1;
}

/* Returns the stored top Y of the first column of HUD layout region regionId from gLayoutRegionTops. */ f32 getLayoutRegionTop(s32 regionId) {
    /* First stored top of layout region regionId (the [region][0] column of gLayoutRegionTops). */
    return gLayoutRegionTops[regionId][0];
}

/* Left edge of layout region regionId (the [region][1] column of gLayoutRegionTops). */ f32 getLayoutRegionLeft(s32 regionId) {
    /* Left edge of layout region regionId (the [region][1] column of gLayoutRegionTops). */
    return gLayoutRegionTops[regionId][1];
}

/* Width of layout region regionId (the [region][2] column of gLayoutRegionTops). */ f32 getLayoutRegionWidth(s32 regionId) {
    /* Width of layout region regionId (the [region][2] column of gLayoutRegionTops). */
    return gLayoutRegionTops[regionId][2];
}

/* Base X anchor of layout region regionId: gLayoutRegionTops[regionId][4]. */ f32 getLayoutRegionBaseX(s32 regionId) {
    /* Base X position of layout region regionId (the [region][4] column of
     * gLayoutRegionTops), used as the anchor for region-local text. */
    return gLayoutRegionTops[regionId][4];
}

/* Second stored top of layout region regionId (the [region][5] column of gLayoutRegionTops), used to blend split-screen layout vertically. */ f32 getLayoutRegionSplitTop(s32 regionId) {
    /* Second stored top of layout region regionId (the [region][5] column of gLayoutRegionTops), used to blend split-screen layout vertically. */
    return gLayoutRegionTops[regionId][5];
}

/* Left edge of the whole-screen layout box gScreenLayoutBox ({top, left, right, bottom}). */ f32 getScreenLayoutLeft(void) {
    /* Left edge of the whole-screen layout box gScreenLayoutBox, stored as {top, left, right, bottom}. */
    return gScreenLayoutBox[1];
}

/* Return the right edge of the whole-screen layout box gScreenLayoutBox (top, left, right, bottom). */ f32 getScreenLayoutBoxRight(void) {
    /* Right edge of the whole-screen layout box gScreenLayoutBox, stored as {top, left, right, bottom}. */
    return gScreenLayoutBox[2];
}

/* Returns the top edge of the full-screen layout box gScreenLayoutBox, stored {top, left, right, bottom}. */ f32 getScreenLayoutTop(void) {
    /* Top edge of the whole-screen layout box gScreenLayoutBox, stored as {top, left, right, bottom}. */
    return gScreenLayoutBox[0];
}

/* Bottom edge of the whole-screen layout box gScreenLayoutBox, stored as {top, left, right, bottom}. */
/* Bottom edge of the whole-screen layout box gScreenLayoutBox ({top, left, right, bottom}). */ f32 getScreenLayoutBottom(void) {
    return gScreenLayoutBox[3];
}

/* Horizontal centre of the HUD layout box: (gScreenLayoutBox left + right) * 0.5. */ f32 getHudScreenCenterX(void) {
    f32 centerX;
    /* Horizontal centre of the whole-screen layout box gScreenLayoutBox, stored as
     * {top, left, right, bottom}: (left + right) * 0.5 (gFloatHalf). */
    centerX = gScreenLayoutBox[1] + gScreenLayoutBox[2];
    return centerX * gFloatHalf;
}

/* Vertical centre of the whole-screen layout box gScreenLayoutBox, stored as
 * {top, left, right, bottom}: (top + bottom) * 0.5 (gFloatHalf). */
/* Vertical centre of the whole-screen layout box gScreenLayoutBox ({top,left,right,bottom}): (top + bottom) * 0.5. */ f32 getScreenLayoutVerticalCentre(void) {
    f32 verticalCenter;
    verticalCenter = gScreenLayoutBox[0] + gScreenLayoutBox[3];
    return verticalCenter * gFloatHalf;
}

/* Horizontal anchor for layout region regionId: the [2] float of its 5-float record in regionAnchorRecords. */ f32 getRegionAnchorX(s32 regionId) {
    /* Horizontal anchor for layout region regionId: the [2] column of its
     * 5-float record in regionAnchorRecords, used as a target when easing a box's
     * centre toward the region. */
    return regionAnchorRecords[regionId * 5 + 2];
}

f32 getRegionAnchorTop(s32 regionIndex) {
    /* Vertical anchor for layout region regionId: the [0] column of its 5-float record in regionAnchorRecords, the companion to the horizontal anchor at [2]. */
    return regionAnchorRecords[regionIndex * 5];
}

__declspec(section ".sdata") extern char sDigitCharFormat[];
extern int sprintf(char *, const char *, ...);
#pragma push
#pragma processor 750
#pragma scheduling on
#pragma dont_inline on
/* Returns the maximum scaled width among digit glyphs '0' through '9' for the font/UI object. */
/* Measure the text width of each digit glyph '0'..'9' at the UI text scale and return the widest one. */ f32 measureMaxDigitWidth(void) {
    char glyphString[0x10];
    f32 digitScale = 0.73333335f;
    f32 widestGlyph = 0.0f;
    f32 width;
    s32 digitIndex = 0;

    do {
        sprintf(glyphString, sDigitCharFormat, (char)(digitIndex + 0x30));
        width = digitScale * ((f32 (*)(s32, char *, f32))getTextWidth)(
            gDefaultUiFont, glyphString, gFloatOne);
        if (width > widestGlyph) {
            widestGlyph = width;
        }
        digitIndex++;
    } while (digitIndex < 10);

    return widestGlyph;
}
#pragma pop

/* Build the dashboard sound player (shutdownDashSoundPlayer tears it down again): a
 * 0x1C-byte block, kept in gDashSoundPlayer, holding the round-robin slot the
 * dashboard sounds play from (+0x00) and two groups of three sounds -- the
 * "rd_press.sfx" button sounds at +0x04..+0x0C and the "rd_accept.sfx" ones at
 * +0x10..+0x18, each loaded by createSoundObject (0 when it will not load).  activateDashSoundSlot
 * and playNextDashSound play the next slot of either group and wrap the index at
 * three.  The block is allocated under the "DashSoundPlayer" pool tag, then the
 * saved "effects_volume" option (defaulting to, and being written back as, full
 * volume) is handed to every sound that loaded: a sound whose volume differs
 * gets the new value and its volumeDirty byte set so it passes the volume on to
 * its voice. */
/* Allocate the dashboard sound player block, load the three press and three accept sounds, then apply the saved effects_volume option to every loaded sound. */ void InitDashSoundPlayer(void) {
    extern s32 *operatorNew(s32, const char *);
    extern s32 createSoundObject(void *, s32);
    extern void LoadFloatOption(s32, void *, f32 *);
    extern char lbl_802FC550[];
    extern char lbl_802FC560[];
    extern char lbl_802FC570[];
    extern char lbl_802FC580[];
    extern s32 *gDashSoundPlayerBlock;
    #define STR_DASH_SOUND_PLAYER lbl_802FC550 /* "DashSoundPlayer": pool tag of the block */
    #define STR_SFX_ACCEPT        lbl_802FC560 /* "rd_accept.sfx" */
    #define STR_SFX_PRESS         lbl_802FC570 /* "rd_press.sfx" */
    #define STR_EFFECTS_VOLUME    lbl_802FC580 /* "effects_volume" */
    #define FULL_VOLUME           gFloatOne /* 1.0f */
    #define OPTIONS_SECTION_SOUND 4            /* the [SOUND] options section */
    #define DASH_SLOTS            3            /* sounds in each group */
    #define SOUND_VOLUME          0x08         /* f32: a Sound's volume */
    #define SOUND_VOLUME_DIRTY    0x4D         /* byte: hand that volume to the sound */

    f32 volume;
    f32 value;
    s32 *block;
    s32 i;
    s32 j;
    s32 *slot;
    s32 *acceptSlot;
    s32 n;
    void *sound;

    block = operatorNew(0x1C, STR_DASH_SOUND_PLAYER);
    if (block != 0) {
        *block = 0; /* the slot the next press/accept plays from */
        slot = block;
        i = 0;
        do { /* three button-press sounds at +0x04, +0x08, +0x0C */
            sound = (void *)createSoundObject(STR_SFX_PRESS, 0);
            i++;
            slot[1] = (s32)sound;
            slot++;
        } while (i < DASH_SLOTS);
        acceptSlot = block;
        n = 0;
        do { /* three accept sounds at +0x10, +0x14, +0x18 */
            sound = (void *)createSoundObject(STR_SFX_ACCEPT, 0);
            n++;
            acceptSlot[4] = (s32)sound;
            acceptSlot++;
        } while (n < DASH_SLOTS);
        volume = FULL_VOLUME;
        LoadFloatOption(OPTIONS_SECTION_SOUND, (void *)STR_EFFECTS_VOLUME, &volume);
        slot = block;
        for (i = 0; i < 2; i++) { /* both groups */
            for (j = 1; j < 4; j++) {
                sound = (void *)slot[j];
                if (sound != 0) {
                    value = volume;
                    if (value != *(f32 *)((char *)sound + SOUND_VOLUME)) {
                        *((u8 *)sound + SOUND_VOLUME_DIRTY) = 1;
                        *(f32 *)((char *)sound + SOUND_VOLUME) = value;
                    }
                }
            }
            slot += DASH_SLOTS;
        }
    }
    gDashSoundPlayerBlock = block;
    #undef STR_DASH_SOUND_PLAYER
    #undef STR_SFX_ACCEPT
    #undef STR_SFX_PRESS
    #undef STR_EFFECTS_VOLUME
    #undef FULL_VOLUME
    #undef OPTIONS_SECTION_SOUND
    #undef DASH_SLOTS
    #undef SOUND_VOLUME
    #undef SOUND_VOLUME_DIRTY
}

extern s32 *gDashSoundPlayerBlock;
extern void fn_80128668(void *);
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Tear down the dashboard sound player: release each sound in its two groups of
 * three, free the block, and clear the global pointer. */
extern "C" void shutdownDashSoundPlayer(void) {
    #define gDashSoundPlayer gDashSoundPlayerBlock
    struct Sound {
        virtual void release(s32);
        virtual void v1();
        virtual void v2();
    };
    s32 slotIndex;
    s32 groupIndex;
    u8 *groupBase;
    u8 *slotPtr;
    s32 *playerBlock;
    if ((playerBlock = gDashSoundPlayer) != 0) {
        slotIndex = 0;
        groupIndex = 0;
        groupBase = (u8 *)playerBlock;
        slotPtr = groupBase;
        for (; groupIndex < 2; ++groupIndex, groupBase += 0xC) {
            slotPtr = groupBase;
            slotIndex = 0;
            for (; slotIndex < 3; ++slotIndex, slotPtr += 4) {
                /* Each 0xC-byte group holds three 4-byte slot tables; the sound
                 * object pointer sits 4 bytes into the slot. */
                void *soundObject = *(void **)(slotPtr + 4);
                if (soundObject == 0)
                    goto next;
                if (soundObject == 0)
                    goto next;
                ((struct Sound *)soundObject)->release(1);
            next:
                ;
            }
        }
        fn_80128668(playerBlock);
    }
    gDashSoundPlayer = 0;
    #undef gDashSoundPlayer
}
#pragma cplusplus reset
/* Activates the current entry in gDashSoundPlayerBlock's primary slot table, sets its active/state flags, and advances/wraps the table index. */
void activateDashSoundSlot(void) {
    u8 *dashSoundPlayer;
    s32 *playerBlock;
    playerBlock = (s32 *)gDashSoundPlayerBlock;
    dashSoundPlayer = *(u8 **)((u8 *)playerBlock + playerBlock[0] * 4 + 4);
    if (dashSoundPlayer == 0) return;
    dashSoundPlayer[0x49] = 1;
    dashSoundPlayer[0x4B] = 0;
    dashSoundPlayer[0x4A] = 0;
    if (++playerBlock[0] < 3) return;
    playerBlock[0] = 0;
}

/* Activate the next queued object in slot group 2 of the state at gDashSoundPlayerBlock: set its flags (0x49=1, 0x4B=0, 0x4A=0) and advance the index, wrapping at 3. */
void playNextDashSound(void) {
    u8 *dashSoundPlayer;
    s32 *playerBlock;
    playerBlock = (s32 *)gDashSoundPlayerBlock;
    dashSoundPlayer = *(u8 **)((u8 *)playerBlock + playerBlock[0] * 4 + 0x10);
    if (dashSoundPlayer == 0) return;
    dashSoundPlayer[0x49] = 1;
    dashSoundPlayer[0x4B] = 0;
    dashSoundPlayer[0x4A] = 0;
    if (++playerBlock[0] < 3) return;
    playerBlock[0] = 0;
}

extern void LoadFloatOption(s32, void *, f32 *);
extern char lbl_802FC580[];
__declspec(section ".data") extern char lbl_802FC580[];
#define STR_EFFECTS_VOLUME    lbl_802FC580 /* "effects_volume" */
#define OPTIONS_SECTION_SOUND 4            /* the [SOUND] options section */
#pragma unroll off
#pragma optimize_for_size on
#pragma scheduling invalid_target
/* Reload the saved "effects_volume" setting and apply it to all loaded sounds in
 * the dashboard sound player block (gDashSoundPlayerBlock). Both groups of three sound
 * slots are updated; a sound whose volume differs is given the new value and has
 * its volume-dirty flag set so the change reaches its voice. */
/* Reload the saved "effects_volume" option and apply it to the six dashboard sounds, setting each changed sound's volume-dirty flag. */ void applyEffectsVolume(void) {
    f32 volume = 1.0f;
    s32 *soundGroup;
    s32 groupIndex;
    register f32 soundVolume;
    void *sound0;
    void *sound1;
    void *sound2;
    soundGroup = (s32 *)gDashSoundPlayerBlock;
    LoadFloatOption(OPTIONS_SECTION_SOUND, (void *)STR_EFFECTS_VOLUME, &volume);
    for (groupIndex = 0; groupIndex < 2; groupIndex++) {
        sound0 = (void *)soundGroup[1];
        if (sound0 != 0) {
            soundVolume = volume;
            if (soundVolume != *(f32 *)((u8 *)sound0 + 8)) {
                *((u8 *)sound0 + 0x4D) = 1;
                *(f32 *)((u8 *)sound0 + 8) = soundVolume;
            }
        }
        sound1 = (void *)soundGroup[2];
        if (sound1 != 0) {
            soundVolume = volume;
            if (soundVolume != *(f32 *)((u8 *)sound1 + 8)) {
                *((u8 *)sound1 + 0x4D) = 1;
                *(f32 *)((u8 *)sound1 + 8) = soundVolume;
            }
        }
        sound2 = (void *)soundGroup[3];
        if (sound2 != 0) {
            soundVolume = volume;
            if (soundVolume != *(f32 *)((u8 *)sound2 + 8)) {
                *((u8 *)sound2 + 0x4D) = 1;
                *(f32 *)((u8 *)sound2 + 8) = soundVolume;
            }
        }
        soundGroup += 3;
    }
}
// Formats the ordinal string for number into outBuffer and returns outBuffer.
/* Format number as an ordinal string ("21st") into outBuffer and return the buffer. */ s32 formatOrdinalString(s32 number, s32 outBuffer) {
    struct { char sp8[0x14]; volatile s32 sp1C; } frame;

    formatOrdinalText(frame.sp8, 0x14, number);
    frame.sp1C = getOrdinalText(number);
    strcpy((char *)outBuffer, frame.sp8);
    return outBuffer;
}

void shutdownUiFontHandles(void) {
    /* Release what initUiFontHandles loaded: the big-text texture, then the active
       font and text queue, and clear the cached default UI font handle. */
    releaseFontBlock(bigTextFontHandle);
    shutdownTextRendering();
    gDefaultUiFont = 0;
}

extern void formatOrdinalText(void *, s32, s32);
extern s32 getOrdinalText(s32);
extern char *strcpy(char *, const char *);
extern f32 gFloatOnePointFive;
extern f32 gFloatOnePointEight;
extern char sCenterItemScaleAssertMsg[];
extern f64 lbl_80560278;
extern f64 fmodThunk(f64);
extern void getGameTimeSeconds(void);
extern s32 gGlyphIndexTable[];
#define sBlinkPeriodSec lbl_80560278
#define sBlinkHalfDuty gFloatHalf
#define Math_fmod(x, y) ((f64 (*)(f32, f64))fmodThunk)(x, y)
#define Game_getTimeSec() ((f32 (*)(void))getGameTimeSeconds)()

enum {
    BAR_BLINK_MAX_PCT  = 15,
    BAR_LOW_MAX_PCT    = 40,
    BAR_MID_MAX_PCT    = 70,
    BAR_COLOR_WHITE    = -1,
    BAR_COLOR_RED      = (s32)0xFFF70000,
    BAR_COLOR_AMBER    = (s32)0xFFE5A703,
    BAR_COLOR_GREEN    = (s32)0xFF278F27
};
/* Return word 1 of the 3-word record `index` in the glyph-index table gGlyphIndexTable (getGlyphRecordWord2 returns word 2); used by the text layout code. */
/* Return word 1 of the 3-word record `index` in gGlyphIndexTable (getGlyphRecordWord2 returns word 2); used by the text layout code. */ s32 getGlyphRecordWord1(s32 index) {
    return gGlyphIndexTable[index * 3 + 1];
}

/* Return the third word (offset +8) of the 12-byte attribute record for
 * `index` in the gGlyphIndexTable lookup table. */
/* Word 2 (offset +8) of the 12-byte glyph record `index` in gGlyphIndexTable. */ s32 getGlyphRecordWord2(s32 index) {
    return gGlyphIndexTable[index * 3 + 2];
}

/* Geometry of the 89 x 17 pixel HUD bar box used by the results/HUD row lists. */
#define HUD_BAR_WIDTH     gHudBarWidth /* 89.0f: full bar width */
#define HUD_BAR_HEIGHT    gHudBarHeight /* 17.0f: bar height */
#define HUD_BAR_PCT_SCALE gHudBarAlphaScale /* 2.55f: 0..100 percent -> 0..255 alpha */
#define HUD_BAR_HALF      gFloatHalf /* 0.5f */
#define HUD_BAR_FULL      gFloatHundred /* 100.0f: percent denominator */
#define HUD_ROW_MARKER    9            /* row type whose bar carries a fade marker */
/* 0x40-byte HUD row entry (lists at gHudList0 / gHudList1); only the tail is used here. */
typedef struct HudBarRow {
    char pad[0x2C];
    s32 valuePct;   /* +0x2C: colored fill percent (also picks the bar color) */
    s32 backingPct; /* +0x30: white backing bar percent */
    s32 markerPct;  /* +0x34: marker alpha / position percent */
    s32 rowType;    /* +0x38: row type (6..9 draw bars) */
} HudBarRow;
#pragma optimize_for_size off
/* Draw one HUD/results bar row at (x, y): for marker rows a teal quad whose alpha
 * follows markerPct, the white backing bar, the colored fill bar (both widths are
 * value percent of the 89 x 17 bar box), then the row's "%s" text centered over it. */
void drawHudBarRow(const void *entry, s32 barColor, f32 x, f32 y) {
    const HudBarRow *row = (const HudBarRow *)entry;
    s32 markerPct = row->markerPct;

    if (markerPct > 0 && row->rowType == HUD_ROW_MARKER) {
        ((void (*)(u32, f32, f32, f32, f32))drawSolidQuad)(
            (u32)(((s32)(HUD_BAR_PCT_SCALE * (f32)markerPct) << 24) | 0x00FDB300),
            x, y + HUD_BAR_HEIGHT * HUD_BAR_HALF,
            HUD_BAR_WIDTH, HUD_BAR_HEIGHT);
    }
    ((void (*)(u32, f32, f32, f32, f32))drawSolidQuad)(
        (u32)-1, x, y + HUD_BAR_HEIGHT * HUD_BAR_HALF,
        ((f32)row->backingPct * HUD_BAR_WIDTH) / HUD_BAR_FULL,
        HUD_BAR_HEIGHT);
    ((void (*)(u32, f32, f32, f32, f32))drawSolidQuad)(
        (u32)barColor, x, y + HUD_BAR_HEIGHT * HUD_BAR_HALF,
        ((f32)row->valuePct * HUD_BAR_WIDTH) / HUD_BAR_FULL,
        HUD_BAR_HEIGHT);
    ((void (*)(s32, s32, const char *, const void *, f32, ...))drawShadowedText)(
        -1, 0x14, (const char *)&sPercentSFormatString, entry,
        gFloatOne, x + HUD_BAR_WIDTH * HUD_BAR_HALF, y);
}
extern f32 gHudBarWidth, gHudBarHeight, gHudBarAlphaScale, gFloatHalf, gFloatHundred, gFloatOne, gUiTextInset;
#pragma push
#pragma scheduling 603
#pragma opt_lifetimes off
/* Case-9 bar of HUD list 1 (gHudList1): when the entry's type (+0x38) is 9 and
 * its marker percent (+0x34) is positive, lay a full-width 0xFDB300 tint quad with
 * alpha 2.55*marker behind the bar, then a white bar for the secondary value (+0x30)
 * and the caller's colored bar for the primary value (+0x2C), each 89*value/100 wide
 * and 17 tall, and finally a "%s" label 4px inside the bar's left edge. */
void drawHudList1Bar(const void *entry, s32 barColor, f32 x, f32 y) {
    const s32 *p = (const s32 *)entry;
    s32 marker = p[13];
    if (marker > 0 && p[14] == 9) {
        ((void (*)(u32, f32, f32, f32, f32))drawSolidQuad)(
            (u32)(((s32)(gHudBarAlphaScale * (f32)marker) << 24) | 0x00FDB300),
            x, y + gHudBarHeight * gFloatHalf,
            gHudBarWidth, gHudBarHeight);
    }
    ((void (*)(u32, f32, f32, f32, f32))drawSolidQuad)(
        (u32)-1, x, y + gHudBarHeight * gFloatHalf,
        ((f32)p[12] * gHudBarWidth) / gFloatHundred,
        gHudBarHeight);
    ((void (*)(u32, f32, f32, f32, f32))drawSolidQuad)(
        (u32)barColor, x, y + gHudBarHeight * gFloatHalf,
        ((f32)p[11] * gHudBarWidth) / gFloatHundred,
        gHudBarHeight);
    ((void (*)(s32, s32, const char *, const void *, f32, ...))drawShadowedText)(
        -1, 0x11, (const char *)&sPercentSFormatString, entry,
        gFloatOne, gUiTextInset + x, y);
}
#pragma pop
/* ARGB text color for a HUD entry color index: white (0xFFFFFFFF) for the
 * default/0, then red (0xFFD6003C) for 1, green (0xFF2DC82D) for 2,
 * blue (0xFF2D2DC8) for 3 and yellow (0xFFFFFF00) for 4. */
s32 hudTextColorForIndex(s32 colorIndex) {
    switch (colorIndex) {
    default:
    case 0:
        return -1;
    case 1:
        return -0x29FFC4;
    case 2:
        return 0xFF2DC82D;
    case 3:
        return 0xFF2D2DC8;
    case 4:
        return -0x100;
    }
}

/* HudBar_getColorForPercent: choose the ARGB fill color for a HUD percentage bar (blinking white/red at <=15%, red at <=40%, amber at <=70%, green above 70%). */
/* ARGB fill color for a HUD percentage bar: blinking white/red at <=15%, red at <=40%, amber at <=70%, green above. */ s32 hudBarColorForPercent(s32 percent) {
    s32 barColor;
    if (percent <= BAR_BLINK_MAX_PCT) {
        if ((f32)Math_fmod(Game_getTimeSec(), sBlinkPeriodSec) > sBlinkHalfDuty)
            return BAR_COLOR_WHITE;
    }
    if (percent <= BAR_LOW_MAX_PCT) return BAR_COLOR_RED;
    barColor = BAR_COLOR_GREEN;
    if (percent <= BAR_MID_MAX_PCT) barColor = BAR_COLOR_AMBER;
    return barColor;
}

/* Draw the gHudList0 rows (kind at entry +0x38) down the left layout edge of
   player region `playerIndex` (negative: whole screen): text kinds 1-5 with
   shadow, bar kinds 6-9, walking rows by their +0x3C anchor fraction. */
void drawLeftHudList(s32 playerIndex) {
    extern s32 sHudColorGray;
    extern s32 sPercentSFormatString;
    extern char lbl_80558AA8;
    extern char lbl_80558AAC;
    extern char lbl_80558AB0;
    extern char lbl_80558AB8;
    extern char lbl_80558ABC;
    extern f32 getScreenLayoutLeft(void);
    extern f32 getLayoutRegionLeft(s32);
    extern f32 getScreenLayoutTop(void);
    extern f32 getLayoutRegionTop(s32);
    extern s32 getGlyphRecordWord1(s32);
    extern s32 getGlyphRecordWord2(s32);
    extern f32 getPictureHeight(s32, s32);
    extern f32 getPictureWidth(s32, s32);
    extern f32 getRegionAnchorTop(s32);
    extern s32 hudTextColorForIndex(s32);
    extern void drawHudBarRow(const void *, s32, f32, f32);
    extern s32 hudBarColorForPercent(s32);
    extern void drawShadowedText(s32, s32, const char *, f32, f32, f32, ...);
    extern s32 formatOrdinalString(s32, s32);
    extern void drawSolidQuad(s32, f32, f32, f32, f32);
    extern int sprintf(char *, const char *, ...);
    char buf[16];
    char *base, *entry;
    s32 color, i, a, b;
    f32 width, y, h, inset, aWidth, x0, x2, x, x1, y1, limit, v, half;
    if (*(s32 *)((char *)&gHudList0 + 0x288) < 1) return;
    if (playerIndex < 0) y = getScreenLayoutTop();
    else y = getLayoutRegionTop(playerIndex);
    h = getPictureHeight(gHudList0, (a = getGlyphRecordWord1(0)));
    limit = getRegionAnchorTop(playerIndex) - h;
    v = 0.0f;
    v = v < limit ? v : limit;
    y = v + y - 50.0f;
    if (playerIndex < 0) width = getScreenLayoutLeft();
    else width = getLayoutRegionLeft(playerIndex);
    inset = *(u8 *)((char *)&gHudList0 + 4) ? 56.0f : 0.0f;
    base = (char *)&gHudList0;
    limit = 0.0f;
    color = sHudColorGray;
    half = gFloatHalf;
    entry = base + 8;
    for (i = 0; i < *(s32 *)(base + 0x288); entry += 0x40, i++) {
        f32 temp;
        a = getGlyphRecordWord1(*(s32 *)(entry + 0x38));
        b = getGlyphRecordWord2(*(s32 *)(entry + 0x38));
        aWidth = getPictureWidth(gHudList0, a) + inset;
        h = getPictureHeight(gHudList0, a);
        temp = width + aWidth - -5.0f;
        x = -5.0f + *(f32 *)(entry + 0x3c) * temp - aWidth;
        getPictureWidth(gHudList0, b);
        x0 = 5.0f + x;
        x2 = x + aWidth - 5.0f;
        y1 = 1.0f + (y - h * half);
        x1 = 5.0f + x0;
        switch (*(s32 *)(entry + 0x38)) {
        case 1:
            drawShadowedText(hudTextColorForIndex(*(s32 *)(entry + 0x2c)), 0x11, (const char *)&sPercentSFormatString, 1.0f, x1, y1, entry);
            break;
        case 2:
            drawShadowedText(-1, 0x12, (const char *)&lbl_80558AAC, 1.0f,
                        ((f32 (*)(const char *, f32))scaledTextWidth)(&lbl_80558AA8, 1.0f) + x1, y1, *(s32 *)(entry + 0x2c));
            drawShadowedText(-1, 0x11, (const char *)&sPercentSFormatString, 1.0f,
                        ((f32 (*)(const char *, f32))scaledTextWidth)(&lbl_80558AB0, 1.0f) + x1, y1, entry);
            break;
        case 3:
            sprintf(buf, (const char *)&lbl_80558AAC, *(s32 *)(entry + 0x2c));
            switch (*(s32 *)(entry + 0x30)) {
            case 5: formatOrdinalString(*(s32 *)(entry + 0x2c), (s32)buf); break;
            case 6: sprintf(buf, (const char *)&lbl_80558AB8, *(s32 *)(entry + 0x2c)); break;
            }
            drawShadowedText(hudTextColorForIndex(*(s32 *)(entry + 0x30)), 0x11, (const char *)&sPercentSFormatString, 1.0f, x1, y1, entry);
            drawShadowedText(hudTextColorForIndex(*(s32 *)(entry + 0x30)), 0x12, (const char *)&sPercentSFormatString, 1.0f, x2 - 4.0f, y1, buf);
            break;
        case 4:
            drawShadowedText(-1, 0x11, (const char *)&sPercentSFormatString, 1.0f, x1, y1, entry);
            drawShadowedText(-1, 0x12, (const char *)&lbl_80558ABC, 1.0f, x2 - 4.0f, y1, *(s32 *)(entry + 0x2c), *(s32 *)(entry + 0x30));
            break;
        case 5:
            drawShadowedText(-0x2fc1, 0x11, (const char *)&sPercentSFormatString, 1.0f, x1, y1, entry);
            if ((f32)((f64 (*)(f32, f64))fmodThunk)(((f32 (*)(void))getGameTimeSeconds)(), 0.5) > 0.1f)
                drawShadowedText(-0x2fc1, 0x12, (const char *)&lbl_80558ABC, 1.0f, x2 - 4.0f, y1, *(s32 *)(entry + 0x2c), *(s32 *)(entry + 0x30));
            break;
        case 6:
            a = hudBarColorForPercent(*(s32 *)(entry + 0x2c));
            drawHudBarRow(entry, a, x0 + inset, y1);
            break;
        case 7:
            {
                f32 barX;
                f32 xStart;
                a = hudBarColorForPercent(*(s32 *)(entry + 0x2c));
                drawHudBarRow(entry, a, x0 + inset, y1);
                barX = x0 + inset;
                xStart = barX + 89.0f * (f32)*(s32 *)(entry + 0x34) / 100.0f;
                drawSolidQuad(color, xStart, y1 + 17.0f * half, (89.0f + barX) - xStart, 17.0f);
            }
            break;
        case 8:
            a = hudBarColorForPercent(*(s32 *)(entry + 0x2c));
            drawHudBarRow(entry, a, x0 + inset, y1);
            break;
        case 9:
            drawHudBarRow(entry, 0xFF2D2DC8, x0 + inset, y1);
            break;
        }
        limit = limit > *(f32 *)(entry + 0x3c) ? limit : *(f32 *)(entry + 0x3c);
        y -= h - 1.0f;
    }
}

extern s32 getGlyphRecordWord1(s32);
extern s32 getGlyphRecordWord2(s32);
extern s32 hudTextColorForIndex(s32);
extern s32 hudBarColorForPercent(s32);
extern f32 getLayoutRegionWidth(s32);
extern f32 getScreenLayoutLeft(void);
extern f32 getRegionAnchorTop(s32);
extern s32 sScreenWidth, sHudColorGray;
extern f32 lbl_80560288, lbl_80560290, lbl_805602A0, lbl_805602A4, lbl_805602A8, lbl_805602AC, lbl_805602B0, lbl_805602B4;
extern f64 lbl_80560298;
extern char lbl_80558AAC, lbl_80558AB8, lbl_80558ABC, lbl_80558AC4;
#pragma push
#pragma opt_common_subs on
/* Draw the gHudList1 rows anchored at the right screen edge for player region
   `playerIndex` (negative: whole screen); same row kinds as drawLeftHudList,
   plus kind 10 which draws an icon from gHudIconArtSet. */
void drawRightHudList(s32 playerIndex) {
    char buf[16];
    char *entry, *end;
    s32 i, a, b, color;
    f32 width, y, h, inset, limit, x, y1, aWidth, half, twenty, two, v;
    if (*(s32 *)((char *)&gHudList1 + 0x288) < 1) return;
    if (playerIndex < 0) width = getScreenLayoutLeft();
    else width = getLayoutRegionWidth(playerIndex);
    if (playerIndex < 0) y = getScreenLayoutTop();
    else y = getLayoutRegionTop(playerIndex);
    a = getGlyphRecordWord1(0);
    h = getPictureHeight(gHudList1, a);
    limit = getRegionAnchorTop(playerIndex) - h;
    v = 0.0f;
    v = v < limit ? v : limit;
    y = v + y;
    inset = *(u8 *)((char *)&gHudList1 + 4) ? 56.0f : 0.0f;
    end = (char *)&gHudList1;
    entry = end + 8;
    limit = 0.0f;
    color = sHudColorGray;
    two = lbl_805602B0;
    half = gFloatHalf;
    twenty = lbl_805602B4;
    for (i = 0; i < *(s32 *)(end + 0x288); entry += 0x40, i++) {
        f32 x1, x2;
        a = getGlyphRecordWord1(*(s32 *)(entry + 0x38));
        b = getGlyphRecordWord2(*(s32 *)(entry + 0x38));
        aWidth = inset + getPictureWidth(gHudList1, a);
        h = getPictureHeight(gHudList1, a);
        x = 5.0f + (f32)sScreenWidth;
        x += *(f32 *)(entry + 0x3c) * (width - x);
        getPictureWidth(gHudList1, b);
        x1 = 9.0f + x;
        x2 = 5.0f + x;
        x += aWidth;
        y1 = 1.0f + (y - h * half);
        switch (*(s32 *)(entry + 0x38)) {
        case 1:
            drawScaledText(hudTextColorForIndex(*(s32 *)(entry + 0x2c)), 0x12, (const char *)&sPercentSFormatString, 1.1f, x1, y1, entry);
            break;
        case 2:
            drawScaledText(-1, 0x12, (const char *)&lbl_80558AC4, 1.4f, x1, y1, *(s32 *)(entry + 0x2c), entry);
            break;
        case 3:
            sprintf(buf, (const char *)&lbl_80558AAC, *(s32 *)(entry + 0x2c));
            switch (*(s32 *)(entry + 0x30)) {
            case 5:
                formatOrdinalString(*(s32 *)(entry + 0x2c), (s32)buf);
                break;
            case 6:
                sprintf(buf, (const char *)&lbl_80558AB8, *(s32 *)(entry + 0x2c));
                break;
            }
            drawScaledText(hudTextColorForIndex(*(s32 *)(entry + 0x30)), 0x11, (const char *)&sPercentSFormatString, 1.0f, x1, y1, entry);
            drawScaledText(hudTextColorForIndex(*(s32 *)(entry + 0x30)), 0x12, (const char *)&sPercentSFormatString, 1.0f, x - 4.0f, y1, buf);
            break;
        case 4:
            drawScaledText(-1, 0x11, (const char *)&sPercentSFormatString, 1.0f, x1, y1, entry);
            drawScaledText(-1, 0x12, (const char *)&lbl_80558ABC, 1.0f, x - 4.0f, y1, *(s32 *)(entry + 0x2c), *(s32 *)(entry + 0x30));
            break;
        case 5:
            drawScaledText(-0x2fc1, 0x11, (const char *)&sPercentSFormatString, 1.0f, x1, y1, entry);
            if ((f32)((f64 (*)(f32, f64))fmodThunk)(((f32 (*)(void))getGameTimeSeconds)(), lbl_80560298) > 0.1f)
                drawScaledText(-0x2fc1, 0x12, (const char *)&lbl_80558ABC, 1.0f, x - 4.0f, y1, *(s32 *)(entry + 0x2c), *(s32 *)(entry + 0x30));
            break;
        case 6:
            a = hudBarColorForPercent(*(s32 *)(entry + 0x2c));
            drawHudBarRow(entry, a, x2, y1);
            break;
        case 7:
            a = hudBarColorForPercent(*(s32 *)(entry + 0x2c));
            drawHudBarRow(entry, a, x2, y1);
            drawSolidQuad(color, x2 + ((f32)*(s32 *)(entry + 0x34) * 89.0f) / 100.0f - 1.0f, y1 + 17.0f * half, two, 17.0f);
            break;
        case 8:
            a = hudBarColorForPercent(*(s32 *)(entry + 0x2c));
            drawHudBarRow(entry, a, x2 + inset, y1);
            break;
        case 9:
            drawHudList1Bar(entry, 0xFF2D2DC8, x2, y1);
            break;
        case 10:
            aWidth = y1 + half * twenty;
            drawScaledText(hudTextColorForIndex(*(s32 *)(entry + 0x2c)), 0x12, (const char *)&sPercentSFormatString, 1.0f, x1, y1, entry);
            if (*(s32 *)(entry + 0x30) >= 0)
                ((void (*)(s32, s32, f32, f32, f32, f32))drawPictureAt)(gHudIconArtSet, *(s32 *)(entry + 0x30), x1, aWidth, twenty, twenty);
            break;
        }
        limit = limit > *(f32 *)(entry + 0x3c) ? limit : *(f32 *)(entry + 0x3c);
        y -= h - 1.0f;
    }
    a = getGlyphRecordWord1(0);
    b = getGlyphRecordWord2(0);
    getPictureWidth(gHudList1, a);
    getPictureWidth(gHudList1, b);
    getPictureHeight(gHudList1, a);
}
#pragma pop
/* The draw scale of a DCIT center item of the given kind.
 * With more than two racers every center item draws at 1.0; kinds 12 and 14 use
 * 1.5, kind 13 uses 1.8 and kind 11 uses 1.0.  Any other kind is a fatal error. */
f32 getCenterItemScale(s32 itemKind) {
    if (GetRacerCount() > 2)
        return gFloatOne;
    switch (itemKind) {
    case 12:
        return gFloatOnePointFive;
    case 13:
        return gFloatOnePointEight;
    case 14:
        return gFloatOnePointFive;
    default:
        Abend_Panic(&sCenterItemScaleAssertMsg, itemKind);
    case 11:
        return gFloatOne;
    }
}

/* Get the center-item color value for a DCIT menu item kind; invalid kinds log and return -1. */
/* Color value for a center (DCIT_) menu item kind: 11/13 are white (-1), 12/14 are -0x5400; any other kind panics. */ s32 getCenterItemColor(s32 itemKind) {
    switch (itemKind) {
    case 12:
        return -0x5400;
    case 13:
        return -1;
    case 14:
        return -0x5400;
    default:
        Abend_Panic(centerItemColorPanicMsg, itemKind);
    case 11:
        return -1;
    }
}

#pragma dont_inline on
/* Returns the top edge of a HUD list inside layout region regionId (negative: whole screen), blending the region's stored tops for multi-player races and centering it by half the list height. */ f32 getHudListTop(s32 regionId, f32 listHeight) {
    /* Top edge of a HUD list of the given total height inside layout region
     * regionId (negative: the whole screen, whose box is gScreenLayoutBox as
     * {top, left, right, bottom}, so getScreenLayoutVerticalCentre is its vertical centre).
     * With one player (GetRacerCount is the player count) the list simply starts
     * 100 below the region's top; with more players the top is blended 0.2/0.8
     * between the region's two stored tops (gLayoutRegionTops[region][0] and [5]),
     * and half the list's height is added back to centre it. */
    f32 top;
    f32 scaledTop;
    f32 scaledAltTop;
    if (GetRacerCount() == 1) {
        if (regionId < 0) top = getScreenLayoutTop();
        else top = getLayoutRegionTop(regionId);
        return top - gFloatHundred; /* 100.0f */
    }
    if (regionId < 0) top = getScreenLayoutVerticalCentre();
    else {
        scaledTop = gSplitTopBlendLow * getLayoutRegionTop(regionId); /* 0.2f */
        scaledAltTop = getLayoutRegionSplitTop(regionId) * gSplitTopBlendHigh; /* 0.8f */
        top = scaledAltTop + scaledTop;
    }
    return top + (gFloatHalf * listHeight); /* 0.5f */
}

#pragma push
#pragma optimize_for_size off
#pragma unroll on
#pragma scheduling on
#pragma use_lmw_stmw off
/* Draw the centered gHudList2 DCIT items for player region `playerRegion`
   (negative: whole screen): sum the item scales for the list top, then draw
   each row centered with getCenterItemColor/Scale, stacking downward. */
void drawCenterHudList(register s32 playerRegion) {
    extern f32 getCenterItemScale(s32);
    extern s32 getCenterItemColor(s32);
    extern f32 getHudListTop(s32, f32);
    extern void drawShadowedText(s32, s32, const char *, f32, f32, f32, ...);
    extern f32 getHudScreenCenterX(void);
    u8 *root;
    u8 *entry1;
    u8 *entry2;
    u8 *root2;
    s32 i2;
    s32 i1;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f28;
    f32 temp_f27;
    f32 temp_f26;
    f32 temp_f25;
    if (*(s32 *)((u8 *)&gHudList2 + 0x288) != 0) {
        if (playerRegion < 0) temp_f29 = getHudScreenCenterX();
        else temp_f29 = getLayoutRegionBaseX(playerRegion);
        entry1 = root = (u8 *)&gHudList2;
        temp_f30 = gFloatZero;
        i1 = 0;
        while (i1 < *(s32 *)(root + 0x288)) {
            temp_f30 += getCenterItemScale(*(s32 *)(entry1 + 0x40));
            entry1 += 0x40;
            i1++;
        }
        temp_f30 *= (f32)gUiTextScaleDivisor;
        temp_f28 = getHudListTop(playerRegion, temp_f30);
        root2 = (u8 *)&gHudList2;
        entry2 = root + 8;
        i1 = 0;
        while (i1 < *(s32 *)(root2 + 0x288)) {
            temp_f27 = getCenterItemScale(*(s32 *)(entry2 + 0x38));
            temp_f26 = temp_f27 * (f32)gUiTextScaleDivisor;
            temp_f25 = temp_f28 - 0.5f * temp_f26;
            drawShadowedText(getCenterItemColor(*(s32 *)(entry2 + 0x38)), 0x14,
                        (const char *)entry2, temp_f27, temp_f29, temp_f25);
            temp_f28 -= temp_f26;
            entry2 += 0x40;
            i1++;
        }
    }
}
#pragma pop
/* Initialize UI font/text handles and scaling: cache the default font handle and its scaled metric, store the computed scale factor, and load the big text texture. */
/* Cache the default UI font handle and its scaled glyph height, store the digit-width scale factor, and load the big text texture. */ void initUiFontHandles(void) {
#define defaultUiFontHandle   gDefaultUiFont
#define uiTextScaleMetric     gUiTextScaleDivisor
#define uiScaleFactor         gUiScaleFactor
#define uiTextScaleMultiplier gUITextScale
#define bigTextTextureName    gBigTextTextureName
    s32 fontHandle;
    f32 fontSize;

    fontHandle = fn_8023441C();
    defaultUiFontHandle = fontHandle;
    fontSize = (f32)fontGlyphHeight(fontHandle);
    uiTextScaleMetric = (s32)(uiTextScaleMultiplier * fontSize);
    *(f32 *)&uiScaleFactor = measureMaxDigitWidth();
    bigTextFontHandle = loadFontTexture((s32)bigTextTextureName);
#undef bigTextTextureName
#undef uiTextScaleMultiplier
#undef uiScaleFactor
#undef uiTextScaleMetric
#undef defaultUiFontHandle
}

