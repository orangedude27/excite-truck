// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern "C" void Abend_Log(const char *, ...);
extern "C" s32 getHeapRingAllocBytes(s32);
extern "C" void initSimpleHeap(void);
extern "C" void queueAndWaitForResourceSet(const char *);
extern "C" void advanceProgressMessage(void);
extern "C" void dropProgressMessage(const char *, s32);
extern "C" void startUIMusic(void);
extern "C" void loadUiFont(void);
extern "C" void fn_8022A5E4(void);
extern "C" void resetUiWindowGroupState(void);
extern "C" s32 ArtSetGet(const char *);
extern "C" void *stringListInit(void *, s32, s32);
extern "C" void stringListAppend(s32, const char *, s32);
extern "C" void *uiCreateTable(void *, s32, s32, s32 *);
extern "C" void UITable_WriteCell(s32, s32, s32, const char *, s32);
extern "C" void *initTagProcessorFields(void *, const char *, const char *, s32, s32);
extern "C" void *stringListInitNames(void *, s32 *, s32, s32);
extern "C" s32 createSoundObject(const char *, s32);
extern u8 kNoLastLayoutSentinel[];
extern "C" unsigned char gUiSoundGroups[];
extern "C" int sprintf(char *, const char *, ...);
extern "C" char *lbl_8055B6B0;
extern "C" int sUiMode;
extern "C" float sFrameDeltaTime;
extern "C" float lbl_80563434;
extern "C" void *lbl_8055EF38;
extern "C" void *operatorNew(s32, const char *);
struct S12Ptr { char *v[12]; };
struct S3Word { s32 w[3]; };
struct Ent18 { const char *name; f32 f; s32 v[4]; };
extern "C" S12Ptr lbl_802F9E68;
extern "C" S3Word lbl_802F9E98;
extern "C" s32 lbl_8055EF08;
extern "C" s32 lbl_8055EF3C;
extern "C" char lbl_8055B718;
extern "C" s32 lbl_80563430;
extern "C" f32 lbl_80563438;
extern "C" f32 lbl_8056343C;
extern "C" void *memset(void *, int, unsigned long);
extern "C" void HomeMenu_setMode(int);
extern "C" void stringListDestroy(s32, s32);
extern "C" void uiTableDestroy(s32, s32);
extern "C" void destroyIfFlagged(s32, s32);
extern "C" void destroyNameTable(s32, s32);
extern "C" void shutdownUiWindowGroupSubsystem(void);
extern "C" void shutdownUiStyleSubsystem(void);
extern "C" void shutdownMusicSystem(void);
extern "C" void releaseArtSet(s32);
extern "C" void releaseImageArt(s32);
extern "C" void unloadUiFont(void);
extern "C" void releaseResourceSetStub(void *);
extern "C" void destroySimpleHeap(void);
extern "C" s32 lbl_80490528[];
extern "C" char lbl_8033CC10[];
extern "C" char lbl_8033CD88[];
extern "C" s32 lbl_8055EF18;
extern "C" s32 menuArrowArtSetA;
extern "C" s32 menuArrowArtSetB;
extern "C" s32 lbl_8055EF24;
extern "C" s32 lbl_8055EF28;
extern "C" s32 lbl_8055EF2C;
extern "C" s32 lbl_8055EF30;
extern "C" s32 lbl_8055EF34;
extern "C" void pumpAndResetPointerEvents(void);
extern "C" void *fn_8022E4C0(void *);
extern "C" void *loadLayout(const void *);
extern "C" void setCurrentCameraFromEntry(void *, s32);
extern "C" void DrawList_RestoreNormalMode(void);
extern "C" void DrawList_endMeshPass(void);
extern "C" s32 gxGetImageArt(char *);
extern "C" s32 gxGetImageWidth(void *);
extern "C" s32 gxGetImageHeight(void *);
extern "C" void *createWidgetWindow(const char *, s32, s32, s32, s32, s32);
extern "C" void *UiGroup_Init(void *, const char *, s32, s32, s32, s32, s32);
extern "C" int strcmp(const char *, const char *);
extern "C" void uiAnimeScriptGetSetValue(void);
extern "C" char lbl_8033D590[];
extern "C" char lbl_8055B7F8[8];
extern "C" char lbl_8055B7FC[8];
extern "C" s32 sScreenWidth;
extern "C" s32 sScreenHeight;
extern "C" void *lbl_8055EF44;
extern "C" void *lbl_8055EF38;
extern "C" void *fn_8022E4C0(void *);
extern "C" void *loadLayout(const void *);
extern "C" void setCurrentCameraFromEntry(void *, s32);
extern "C" void DrawList_RestoreNormalMode(void);
extern "C" void DrawList_endMeshPass(void);
extern "C" s32 gxGetImageArt(char *);
extern "C" s32 gxGetImageWidth(void *);
extern "C" s32 gxGetImageHeight(void *);
extern "C" void *createWidgetWindow(const char *, s32, s32, s32, s32, s32);
extern "C" void *UiGroup_Init(void *, const char *, s32, s32, s32, s32, s32);
extern "C" int strcmp(const char *, const char *);
extern "C" void uiAnimeScriptGetSetValue(void);
extern "C" char lbl_8033D590[];
extern "C" char lbl_8055B6A8;
extern "C" char lbl_8055B7F8[8];
extern "C" char lbl_8055B7FC[8];
extern "C" s32 sScreenWidth;
extern "C" s32 sScreenHeight;
extern "C" void *lbl_8055EF44;
extern "C" void fn_802141A0(void **, void *, s32, s32, s32, s32);
extern "C" void UiGroup_SelectWidgetById(void *, s32);
extern "C" void destroyLayoutBuilder(void *);
extern "C" s32 fn_802168F0(void *);
extern "C" void destroyWidgetWindow(void *);
extern "C" void alarmReloadLastLayout(void *, void *, void (*)(void));
extern "C" void uiAnimeNoopHook(void);
extern "C" void setRenderEnabled(s32);
extern "C" void fileNoopSceneTransitionHook(void);
extern "C" void ClearKeyHistory(void);
extern "C" char lbl_8033D1E0[];
extern "C" u8 *lbl_8055B6BC;
extern "C" void fn_8022BAD0(s32, s32, s32, s32, s32, s32, s32, long long, s32, f32);

extern "C" s32 uiWindowSetNodeContext(s32, s32);
extern "C" s32 Abend_Panic(const char *);
extern "C" s32 buildPathInDir(const void *, s32, void *, s32);
extern "C" s32 gameStrrchr(const char *, s32);
extern "C" s32 boundedSprintf(void *, s32, const char *, s32, s32, const char *);
extern "C" unsigned long strlen(const char *);
#pragma small_data on
extern "C" char lbl_8055B808[8];
#define PATH_FORMAT_DIR_NAME lbl_8055B808  // "%s\\%.*s": a directory and a name cut at its '.'

extern "C" __declspec(section ".sdata") const char lbl_8055B724[], lbl_8055B728[], lbl_8055B720[], lbl_8055B730[];
extern "C" __declspec(section ".sdata") const char lbl_8055B738[], lbl_8055B73C[], lbl_8055B744[], lbl_8055B748[];
#pragma small_data off
extern "C" s32 stampGetFrameCount(s32);
extern "C" s32 gxCanvasDrawStamp(s32, s32, s32, s32, s32);
extern "C" s32 loadTransitionFile(void *);
extern "C" char sNoActiveWindowMessage[];
extern "C" char sTransoutDir[];
extern "C" char lbl_8055B810;
#define TRANSITION_DIR_IN lbl_8055B810  // "transin": directory holding the enter-transition scripts

extern "C" s32 getPrimaryUiGroup(void);
extern "C" s32 uiWindowDisableGroup(s32, s32);
extern "C" s32 uiWindowIsGroupVisible(s32);
extern "C" s32 uiWindowHideGroupThunk(s32, float);
extern "C" s32 uiWindowDispatchToGroup(s32, s32, s32);
extern "C" char gNoActiveWindowMsg[];
extern "C" char sUIMoveGroupNoActiveWindowMsg[];
extern "C" char lbl_8033D2A0[];
extern "C" char lbl_8033D274[];

extern "C" s32 setUiMenuIndex(s32, s32);
extern "C" char lbl_8033D3B0[];
#define STR_UI_SET_MENU_INDEX lbl_8033D3B0 /* "UISetMenuIndex: No active window" */

extern "C" s32 uiWindowDisableGroup(s32, s32);
extern "C" s32 uiWindowIsGroupVisible(s32);
extern "C" s32 uiWindowHideGroupThunk(s32, float);
extern "C" s32 uiWindowDispatchToGroup(s32, s32, s32);
extern "C" char gNoActiveWindowMsg[];
extern "C" char sUIMoveGroupNoActiveWindowMsg[];
extern "C" char lbl_8033D2A0[];
extern "C" char lbl_8033D274[];

/* The widget interface the wrapper methods below forward to. CodeWarrior keeps
 * two slots at the head of the vtable (both null in lbl_8033D480 and
 * sMenuTextWidgetVtable), so vfN sits at vtable offset 0x8 + 4*N. */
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
    virtual void vf9();     // vtable 0x2C
    virtual void vf10();    // vtable 0x30
    virtual void vf11();    // vtable 0x34; the widget's show hook (sets its flag at +0x19)
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
      virtual void vf16();
      virtual void vf17();
    virtual s32 vf18();     // vtable 0x50; returns a status code
    virtual void vf19();
     virtual s32 vf20();     // vtable 0x58
        virtual void vf21();    // vtable 0x5C
};

/* A widget's head, as the widget code lays it out: the vtable pointer and the
 * rectangle a move writes (moveWidgetTo keeps left, top, right and bottom
 * here).  The wrapper methods below reach it through the widget at +0x244. */
struct WidgetRect {
    void *vtable;  /* 0x00 */
    s32 left;      /* 0x04 */
    s32 top;       /* 0x08 */
    s32 right;     /* 0x0C */
    s32 bottom;    /* 0x10 */
};

extern "C" void destroyWidgetBase(void *, unsigned int);

extern "C" void markChildWidgetDirty(void);
extern "C" s32 getWidgetControlValue(s32, s32);
extern "C" void releaseOneResourceRef(s32);
extern "C" void unloadLayout(s32);
extern "C" s32 isDollarTagged(u8 *);
#pragma small_data on
extern "C" char hashNameFormat[];
#pragma small_data off
extern "C" int sprintf(char *, const char *, ...);
extern "C" int stricmp(const char *, const char *);
extern "C" void *memcpy(void *, const void *, unsigned long);
extern u8 kNoLastLayoutSentinel[];
extern "C" s32 runMessageDialogFlow(s32, s32, s32);
extern "C" s32 defaultResultCallback(void);
#pragma small_data on
extern "C" s32 lbl_802F9EB8[];
extern "C" s32 lbl_80490510[];
extern "C" char lbl_8033D3F8[], lbl_8033D404[];
extern "C" char lbl_8055B820, lbl_8055B824, lbl_8055B830;
extern "C" u8 sEmptyItemLabel;
#pragma small_data off
#pragma small_data on
extern "C" s32 lbl_802F9EB8[];
extern "C" char lbl_8033D3F8[];
extern "C" char lbl_8033D404[];
extern "C" char lbl_8055B820;
#pragma small_data off
extern "C" s32 fn_80214FE0(s32, s32, s32, s32);
extern "C" s32 hasSoundManager(void);
extern "C" s32 drawTextIntArgs(s32, s32, s32, s32, s32, s32, s32, s32, s32, float);
extern "C" s32 screenToViewportRect(s32, s32, s32, s32, s32, s32, s32, s32);
extern float lbl_80563450;
extern "C" float getEffectiveMasterVolume(void);
extern "C" int sUiSoundSlot;
extern "C" unsigned char gUiSoundGroups[];
extern "C" char *lbl_8055B6B0;

extern "C" s32 fn_80128668(void);
extern "C" s32 (*sUiFlowResultCallback)(s32 *);
extern "C" s32 requestFade(s32);
/* Deleting-destructor thunk for the UI global object at lbl_80489C88+0x6630: clears its three header words, frees it through the ring allocator when deleteFlag > 0, and returns the object. */ extern "C" void *destroyUiGlobalObject(void *obj, s32 deleteFlag) {
    /* Reset the object's three 32-bit fields to 0, then free it when arg1 > 0 (deleting-destructor helper). */
    if (obj != 0) {
        if (obj != 0) {
            *(s32 *)obj = 0;
            *((s32 *)obj + 1) = 0;
            *((s32 *)obj + 2) = 0;
        }
        if (deleteFlag > 0)
            ((void (*)(void *))fn_80128668)(obj);
    }
    return obj;
}

/* Reset a three-word header and, when requested, free the object (deleting-
 * destructor helper). Returns the object pointer. */
/* Clear the object's three header words, then free it when deleteFlag > 0 (deleting-destructor helper); returns the object pointer. */ extern "C" void *destroyRegisteredObject(void *obj, s32 deleteFlag) {
    if (obj != 0) {
        if (obj != 0) {
            *(s32 *)obj = 0;
            *((s32 *)obj + 1) = 0;
            *((s32 *)obj + 2) = 0;
        }
        if (deleteFlag > 0)
            ((void (*)(void *))fn_80128668)(obj);
    }
    return obj;
}

/* Tail-call forwarder to getWidgetControlValue: reads a value out of gWidgetControlTable
 * (lbl_80490528) by column and row. */
/* Tail-call forwarder reading a widget control value by column and row from gWidgetControlTable. */ extern "C" s32 getWidgetControlValueThunk(s32 column, s32 row) {
    return getWidgetControlValue(column, row);
}

extern s32 menuArrowArtSetA;
extern s32 menuArrowArtSetB;
#pragma optimization_level 0
/* Return menuArrowArtSetA (index 0) or menuArrowArtSetB (any other index) */ extern "C" s32 getMenuArrowArtSet(s32 artIndex) {
    /* Select one of the two loaded menu-arrow art sets: index 0 returns the
     * first handle (menuArrowArtSetA), any other value the second (menuArrowArtSetB). */
    if (artIndex != 0) goto selectSecond;
    return menuArrowArtSetA;
selectSecond:
    return menuArrowArtSetB;
}
#pragma optimization_level reset
/* True when the layout data's leading byte is the 0x24 ('$') tag; callers use it to pick the teardown/load handler. */
extern "C" s32 isDollarTagged(u8 *data) {
    return ((s8) *data - 0x24) == 0;
}

extern "C" void initUiSubsystem(s32 arg0)
{
  char **srow;
  const char *base = (const char *) kNoLastLayoutSentinel;
  int drow_index;
  S12Ptr tbl;
  S3Word w3;
  char buf58[0x40];
  char buf38[0x20];
  char buf18[0x20];
  s32 sp8;
  s32 isZero;
  s32 notZero;
  s32 i;
  s32 i_b;
  s32 j;
  const char *r25;
  initSimpleHeap();
  j = arg0;
  sUiMode = j;
  isZero = arg0 == 0;
  notZero = isZero == 0;
  lbl_8055EF18 = getHeapRingAllocBytes(0);
  lbl_8055EF08 = 1;
  if (isZero == 0)
  {
    queueAndWaitForResourceSet(base + 0x128);
    if (notZero != 0)
    {
      advanceProgressMessage();
    }
  }
  startUIMusic();
  if (isZero == 0)
  {
    loadUiFont();
  }
  tbl = lbl_802F9E68;
  srow = tbl.v;
  drow_index = 0;
  for (i_b = 0; i_b < 3; i_b++)
  {
    s32 *d = (lbl_80490528 + drow_index);
    char **s = srow;
    for (j = 0; j < 4; j++)
    {
      char *art = *s;
      if (isZero != 0)
      {
        if ((i_b == 2) && (((u32) j) <= 1))
        {
          *d = gxGetImageArt(art);
        }
        else
        {
          *d = 0;
        }
      }
      else
      {
        *d = gxGetImageArt(art);
      }
      d++;
      s++;
    }

    drow_index += 4;
    srow += 4;
  }

  if (isZero == 0)
  {
    menuArrowArtSetA = ArtSetGet(base + 0x138);
    menuArrowArtSetB = ArtSetGet(base + 0x148);
  }
  sFrameDeltaTime = lbl_80563434;
  fn_8022A5E4();
  resetUiWindowGroupState();
  if (isZero == 0)
  {
    void *p = operatorNew(0x14, base + 0x158);
    if (p != 0)
    {
      p = stringListInit(p, 0x20, 0x40);
    }
    lbl_8055EF24 = (s32) p;
    p = operatorNew(0x14, base + 0x168);
    if (p != 0)
    {
      p = stringListInit(p, 8, 0x40);
    }
    lbl_8055EF28 = (s32) p;
    for (i = 0; i < 0x20; i++)
    {
      s32 k;
      sprintf(buf58, base + 0x17C, i + 1);
      k = (i % 4) - 1;
      if (k < 0)
      {
        k = 0;
      }
      stringListAppend(lbl_8055EF24, buf58, k);
    }

    for (i = 0; i < 8; i++)
    {
      sprintf(buf38, base + 0x188, i);
      stringListAppend(lbl_8055EF28, buf38, i * 4);
    }

    sp8 = lbl_80563430;
    p = operatorNew(0x30, base + 0x194);
    if (p != 0)
    {
      p = uiCreateTable(p, 0x14, 1, &sp8);
    }
    lbl_8055EF2C = (s32) p;
    for (i = 0; i < (*((s32 *) (lbl_8055EF2C + 0xC))); i++)
    {
      sprintf(buf18, base + 0x1A4, i + 1);
      UITable_WriteCell(lbl_8055EF2C, i, 0, buf18, i % 3);
    }

    p = operatorNew(0x1C, base + 0x1B0);
    if (p != 0)
    {
      p = initTagProcessorFields(p, base + 0xE8, base + 0x108, 8, 0);
    }
    lbl_8055EF30 = (s32) p;
    w3 = lbl_802F9E98;
    p = operatorNew(0x48, base + 0x1C4);
    if (p != 0)
    {
      p = stringListInitNames(p, w3.w, 3, 0);
    }
    lbl_8055EF34 = (s32) p;
  }
  else
  {
    lbl_8055EF24 = 0;
    lbl_8055EF28 = 0;
  }
  memset(gUiSoundGroups, 0, 0xC0);
  if (arg0 == 1)
  {
    const char *s = base + 0x1D8;
    Ent18 *e = (Ent18 *) gUiSoundGroups;
    ((Ent18 *) gUiSoundGroups)[0].name = base + 0x1E8;
    e[0].f = lbl_80563438;
    memset(e[0].v, 0, 0x10);
    e[2].name = s;
    e[2].f = lbl_80563438;
    memset(e[2].v, 0, 0x10);
    e[3].name = base + 0x1F4;
    e[3].f = lbl_80563438;
    memset(e[3].v, 0, 0x10);
    e[1].name = base + 0x200;
    e[1].f = lbl_8056343C;
    memset(e[1].v, 0, 0x10);
    e[4].name = base + 0x20C;
    e[4].f = lbl_80563438;
    memset(e[4].v, 0, 0x10);
    e[5].name = base + 0x21C;
    e[5].f = lbl_8056343C;
    memset(e[5].v, 0, 0x10);
    e[6].name = s;
    e[6].f = lbl_80563438;
    memset(e[6].v, 0, 0x10);
    e[7].name = s;
    e[7].f = lbl_80563438;
    memset(e[7].v, 0, 0x10);
  }
  else
  {
    Ent18 *e = (Ent18 *) gUiSoundGroups;
    const char *s = base + 0x238;
    ((Ent18 *) gUiSoundGroups)[0].name = base + 0x228;
    e[0].f = lbl_80563438;
    memset(e[0].v, 0, 0x10);
    e[2].name = s;
    e[2].f = lbl_80563438;
    memset(e[2].v, 0, 0x10);
    e[3].name = s;
    e[3].f = lbl_80563438;
    memset(e[3].v, 0, 0x10);
    e[1].name = s;
    e[1].f = lbl_80563438;
    memset(e[1].v, 0, 0x10);
    e[4].name = base + 0x248;
    e[4].f = lbl_80563438;
    memset(e[4].v, 0, 0x10);
    e[5].name = 0;
    e[5].f = lbl_80563438;
    memset(e[5].v, 0, 0x10);
    e[6].name = base + 0x258;
    e[6].f = lbl_80563438;
    memset(e[6].v, 0, 0x10);
    e[7].name = base + 0x264;
    e[7].f = lbl_80563438;
    memset(e[7].v, 0, 0x10);
  }
  {
    Ent18 *e = (Ent18 *) gUiSoundGroups;
    for (i = 0; i < 8; i++, e++)
    {
      if (e->name != 0)
      {
        for (j = 0; j < 4; j++)
        {
          e->v[j] = createSoundObject(e->name, 0);
        }

      }
    }

  }
  lbl_8055EF3C = -1;
  lbl_8055EF38 = (void *) (-1);
  if (notZero != 0)
  {
    dropProgressMessage(base + 0x274, 0);
  }
  {
    char *dst = (char *) base;
    const char *src = lbl_8055B6B0;
    s32 n = 0x64;
    for (;;)
    {
      char c = *(src++);
      *(dst++) = c;
      if (c != 0)
      {
        if ((--n) > 0)
        {
 do { continue; } while (0);
        }
        dst[-1] = 0;
      }
      break;
    }

  }
  r25 = (const char *) (&lbl_8055B718);
  if (isZero != 0)
  {
    r25 = base + 0x280;
  }
  Abend_Log(base + 0x28C, r25, (getHeapRingAllocBytes(0) - lbl_8055EF18) / 1024);
  HomeMenu_setMode(1);
}

#pragma use_lmw_stmw off
/* Shuts the UI subsystem down again; takes the same mode as the initUiSubsystem bootstrap.
 * Deletes the 8x4 table of UI sound objects and clears it, frees the five tables and
 * pools that bootstrap built, and shuts the three subsystems it started back down.
 * A non-zero mode is the full teardown: it also releases the two menu-arrow art sets,
 * all twelve loaded art sets and the "uiaction.res" resource; mode 0 only drops the two
 * blinker art sets that mode had loaded. Finally logs the heap still in use when that
 * changed while the UI was up, and destroys the heap itself. */
extern "C" void shutdownUISubsystem(int mode) {
#pragma scheduling invalid_target
    struct Obj { virtual ~Obj(); };
    struct SoundSlot { char pad[8]; Obj *sounds[4]; }; /* the Ent18 initUiSubsystem fills */
    int j;
    bool isMinimalShutdown;
    int i;
    int heapBytesInUse;

#define s_soundSlots      gUiSoundGroups /* 8 x {name, f32, 4 sound objects} = 0xC0 bytes */
#define s_artSets         lbl_80490528 /* 3 x 4 art sets loaded by name, 0 when not loaded */
#define s_heapBytesAtInit lbl_8055EF18 /* heap in use when initUiSubsystem set the UI up */

    HomeMenu_setMode(0); /* home-menu mode: the normal shutdown message */
    isMinimalShutdown = (mode == 0);
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            Obj *sound = ((SoundSlot *)s_soundSlots)[i].sounds[j];
            if (sound != 0) delete sound;
        }
    }
    memset(s_soundSlots, 0, 0xC0);
    /* The name/id tables and pools the bootstrap allocated. */
    if (lbl_8055EF24 != 0) { stringListDestroy(lbl_8055EF24, 1); lbl_8055EF24 = 0; } /* 0x20 entries */
    if (lbl_8055EF28 != 0) { stringListDestroy(lbl_8055EF28, 1); lbl_8055EF28 = 0; } /* 8 entries */
    if (lbl_8055EF2C != 0) { uiTableDestroy(lbl_8055EF2C, 1); lbl_8055EF2C = 0; }
    if (lbl_8055EF30 != 0) { destroyIfFlagged(lbl_8055EF30, 1); lbl_8055EF30 = 0; }
    if (lbl_8055EF34 != 0) { destroyNameTable(lbl_8055EF34, 1); lbl_8055EF34 = 0; }
    /* Back down the three subsystems startUIMusic, fn_8022A5E4 and resetUiWindowGroupState started. */
    shutdownUiWindowGroupSubsystem();
    shutdownUiStyleSubsystem();
    shutdownMusicSystem();
    if (!isMinimalShutdown) {
        if (menuArrowArtSetA != 0) releaseArtSet(menuArrowArtSetA); /* the two menu-arrow art sets */
        menuArrowArtSetA = 0;
        if (menuArrowArtSetB != 0) releaseArtSet(menuArrowArtSetB);
        menuArrowArtSetB = 0;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 4; j++) {
                releaseImageArt(((s32 (*)[4])s_artSets)[i][j]);
                ((s32 (*)[4])s_artSets)[i][j] = 0;
            }
        }
        unloadUiFont();
        releaseResourceSetStub(lbl_8033CC10); /* "uiaction.res" */
    } else {
        /* Mode 0 loaded nothing but the two blinker images. */
        releaseImageArt(s_artSets[8]); /* "blinkerlt.img" */
        s_artSets[8] = 0;
        releaseImageArt(s_artSets[9]); /* "blinkerrt.img" */
        s_artSets[9] = 0;
    }
    heapBytesInUse = getHeapRingAllocBytes(0);
    if (heapBytesInUse != s_heapBytesAtInit) Abend_Log(lbl_8033CD88, heapBytesInUse, s_heapBytesAtInit); /* "UI overlap: %d K vs %d K" */
    destroySimpleHeap(); /* SimpleHeap_Destroy */

#undef s_soundSlots
#undef s_artSets
#undef s_heapBytesAtInit
}
#pragma use_lmw_stmw reset
extern "C" void initUiSubsystem(s32);
extern "C" void shutdownUISubsystem(int);
extern "C" int KERNEL_GetTimeMs(void);
extern "C" int HomeMenu_isActive(void);
extern "C" int sLastFrameTickMs;
extern "C" float sFrameDeltaTime;
extern "C" int sUiMode;
extern "C" float lbl_80563434;
extern "C" float lbl_80563440;
extern "C" float lbl_80563444;
extern "C" double lbl_80563448;
/* Bootstraps the UI subsystem (initUiSubsystem) in mode 1 during game-menu init. */
/* Tail call: bootstrap the UI subsystem in mode 1 (InitGameMenuSubsystems, MSingle_EndEventFrame). */ extern "C" void initUiSubsystemMode1(void) { initUiSubsystem(1); }

/* Shuts the UI subsystem down for good: the counterpart of the initUiSubsystemMode1
 * bootstrap. The non-zero argument takes shutdownUISubsystem's full-release path,
 * which also frees the two menu-arrow art sets and the 3x4 table of loaded
 * fonts (a zero argument there only drops two entries of that table). */
/* Shuts the UI subsystem down for good: tail call to shutdownUISubsystem(1), the full-release path. */ extern "C" void shutdownUiCompletely(void) { shutdownUISubsystem(1); }

/* True while the UI subsystem (set up by initUiSubsystem) has no mode active: sUiMode == 0. */ extern "C" int isUiModeInactive(void) {
    /* True while the UI subsystem set up by initUiSubsystem has no mode active (its mode flag is still 0). */
    #define s_uiMode sUiMode
    return s_uiMode == 0;
    #undef s_uiMode
}

/* Per-frame UI delta time: while the Wii Home menu is inactive, deltaTime = min(0.25, 0.001 * ms since the last frame); when it is active the delta is frozen at 0. The current tick is always saved for the next frame. */ extern "C" void updateFrameDeltaTime(void) {
    /* Update a global delta-time value from the frame timer unless paused/disabled; always store the last tick. */
    float scaledDelta;
    float deltaTime;
    int nowMs;
    nowMs = KERNEL_GetTimeMs();
    if (HomeMenu_isActive() == 0) {
        deltaTime = lbl_80563444;
        scaledDelta = lbl_80563440 * (float)(nowMs - sLastFrameTickMs);
        if (deltaTime < scaledDelta) {
            deltaTime = deltaTime;
        } else {
            deltaTime = scaledDelta;
        }
        sFrameDeltaTime = deltaTime;
    } else {
        sFrameDeltaTime = lbl_80563434;
    }
    sLastFrameTickMs = nowMs;
}

#pragma scheduling invalid_target
/* UI-flow window callback: query the active result callback (default -2) and requestFade to its result when it approves. */ extern "C" void requestFadeFromResultCallback(void) {
#define sResultCallback sUiFlowResultCallback
#define RequestResult requestFade
    /* Query an optional callback for a result value and, if provided, request it. */
    s32 result;
    s32 (*callback)(s32 *);
    callback = sResultCallback;
    result = -2;
    if (callback != 0) {
        if (callback(&result) != 0) {
            RequestResult(result);
        }
    }
#undef sResultCallback
#undef RequestResult
}
#pragma scheduling on
extern "C" void *operatorNew(s32, const char *);
extern "C" s32 isResourceRegistered(s32);
extern "C" s32 loadStamp(s32);
extern "C" s32 gxCanvasLoad(s32);
extern "C" void *constructCollisionSpace(void *, s32, s32, s32);
extern "C" void *constructPictureObject(s32);
#pragma use_lmw_stmw off
extern "C" void *makeImageFromPath(char *path, s32 countDivisor, s32 width, s32 height, s32 unused) {
    extern int lbl_8033D528[];
    extern char lbl_8033D504[];
    extern const char lbl_8033CDA4[];
    struct StampImage { void *vtable; void *value; };
    struct CanvasImage { void *vtable; void *value; s32 count; s32 divisor; };
    /* Allocate an image object chosen by the path's extension (the text after the
       last '.'): stp -> stamp, cvs -> canvas, img -> image, art -> art; else panic. */
    char *dot = (char *)gameStrrchr(path, 0x2e);
    StampImage *stamp;
    CanvasImage *canvas;
    void *obj;
    if (stricmp(dot + 1, lbl_8055B724) == 0) {
        stamp = (StampImage *)operatorNew(8, lbl_8055B728);
        if (stamp) {
            stamp->vtable = lbl_8033D528;
            stamp->value = (void *)loadStamp((s32)path);
        }
        return stamp;
    }
    if (stricmp(dot + 1, lbl_8055B720) == 0) {
        canvas = (CanvasImage *)operatorNew(16, lbl_8055B730);
        if (canvas) {
            canvas->vtable = lbl_8033D504;
            if (isResourceRegistered((s32)path)) {
                obj = (void *)gxCanvasLoad((s32)path);
                canvas->value = obj;
                canvas->count = *(s32 *)((char *)obj + 12) / countDivisor;
            } else {
                canvas->value = 0;
                canvas->count = 0;
            }
            canvas->divisor = countDivisor;
        }
        return canvas;
    }
    if (stricmp(dot + 1, lbl_8055B738) == 0) {
        obj = operatorNew(16, lbl_8055B73C);
        if (obj)
            return constructCollisionSpace(obj, (s32)path, width, height);
        return obj;
    }
    if (stricmp(dot + 1, lbl_8055B744) == 0) {
        obj = operatorNew(8, lbl_8055B748);
        if (obj)
            return ((void *(*)(void *, s32))constructPictureObject)(obj, (s32)path);
        return obj;
    }
    ((s32 (*)(const char *, const char *, ...))Abend_Panic)(lbl_8033CDA4, dot + 1);
    return 0;
}

extern "C" s32 fn_80128668(void);
/* If ptr is set and count is positive, free the object (fn_80128668 receives
 * ptr in r3); always return ptr unchanged. */
/* Deleting-destructor helper: frees ptr via operator delete (fn_80128668) when count > 0, always returns ptr. */ extern "C" s32 deleteObjectWhenCountPositive(s32 ptr, s32 count) {
    if (ptr != 0 && count > 0) {
        fn_80128668();
    }
    return ptr;
}

extern s32 (*sUiFlowResultCallback)(s32 *);
/* Copy the argument's 32 bits into an s32 result via memcpy (bit-preserving identity; sibling of bitsToFloat's s32-to-float bitcast). */ extern "C" s32 bitcastWord(s32 bits) {
    /* Bit-preserving cast: copy the argument's 32 bits into the s32 result via memcpy. */
    s32 value;
    memcpy(&value, &bits, 4);
    return value;
}

#pragma dont_inline bitsToFloat
/* Reinterpret the 32-bit integer argument's bits as a float via memcpy. */ extern "C" float bitsToFloat(s32 bits) {
    /* Bit-preserving cast: reinterpret the argument's 32 bits as a float via memcpy. */
    float value;
    memcpy(&value, &bits, 4);
    return value;
}

extern "C" void releaseOneResourceRef(s32);
extern "C" void unloadLayout(s32);
extern "C" s32 isDollarTagged(u8 *);
extern "C" char hashNameFormat[4];
extern "C" int sprintf(char *, const char *, ...);
extern "C" int stricmp(const char *, const char *);
#pragma small_data on
#pragma small_data off
/* Find a layout node entry by type and case-insensitive name (with or without a '#' prefix); stops at an empty entry (type 0x7B). */ extern "C" void *findLayoutNode(void *entries, const char *name, s32 type)
{
  char buf[0x100];
  if (name[0] == '#')
  {
    name++;
  }
  sprintf(buf, hashNameFormat, name);
  while (*((s32 *)(((char *)entries) + 4)) != 0x7B)
  {
    if (*((s32 *)(((char *)entries) + 4)) == type && *((char **)entries) != 0)
    {
      if (stricmp(*((char **)entries), name) == 0 || stricmp(*((char **)entries), buf) == 0)
      {
        return entries;
      }
    }
    entries = ((char *)entries) + 0x14;
  }
  return 0;
}
// Default no-op callback used by the layout builder when a node has no handler: returns 0.
/* Default no-op callback used by the layout builder when a node has no handler: returns 0. */ extern "C" s32 defaultNoOpHandler(void) { return 0; }

#define releaseHandle  releaseOneResourceRef
#define destroyLayout  unloadLayout

#pragma dont_inline on
/* Tear down a layout builder: release its secondary handle (+0x10), then release or destroy its loaded layout depending on the '$' tag, and clear the field. */ extern "C" void destroyLayoutBuilder(void *__restrict builder) {
    /* Tear down a layout builder: release its secondary handle (+0x10), then,
       * if it holds source data, either release the node handle (+0x0C) or destroy
       * the loaded layout when that data is '$'-tagged, and clear the field. */
    s32 secondaryHandle = *(s32 *)((char *)builder + 0x10);
    s32 *fields = (s32 *)builder;
    if (secondaryHandle != 0) {
        releaseHandle(secondaryHandle);
        fields[4] = 0;
    }
    if ((u8 *)fields[0] != 0) {
        if (isDollarTagged((u8 *)fields[0]) == 0) {
            releaseHandle(fields[3]);
        } else {
            destroyLayout(fields[3]);
        }
        fields[3] = 0;
    }
}
#pragma dont_inline off
extern "C" s32 constructDynamicTextWidget(void *, s32, s32, s32, s32, s32, s32);
extern "C" s32 initChoiceListWidget(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern "C" void uiGroup_AddWidgetThunk(void *, void *, s32);
extern "C" char lbl_8055B758[];
extern "C" s32 constructColumnWidget(void *, void *, s32, s32);
extern "C" s32 constructIntensityFade(void *, s32, void *, s32, s32);
extern "C" s32 constructOverlayQuadWidget(void *, char *, s32, s32, s32, f32);
extern "C" s32 isWidgetTrackingEnabled(void);
extern "C" char lbl_8055B770[];
extern "C" char lbl_8055B760[];
extern "C" char lbl_8055B780[];
extern "C" char lbl_8033D54C[];
extern "C" s32 constructMemoryCardResource(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 fn_8021B460(void *, void *, s32, s32);
extern "C" void fn_802123B8(void *, void *, void *);
extern "C" s32 constructDerivedWidget(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 constructCellWidget(void *, s32, s32, s32, s32, s32, s32, s32);
extern "C" char lbl_8055B778[];
extern "C" char *strstr(const char *, const char *);
extern "C" s32 constructWidgetWithWatch(void *, s32, s32, s32, s32, s32);
extern "C" s32 constructTextLabel(void *, void *, s32, s32);
extern "C" s32 constructNamedMenuTextWidget(void *, s32, s32, s32, s32, s32);
extern "C" s32 constructCursorWidget(void *, s32, s32, s32, s32, s32);
extern "C" char lbl_8055B788[8];
extern "C" char lbl_8055B790[];
extern "C" char lbl_8055B798[];
extern "C" s32 lbl_8055EF48;
extern "C" s32 lbl_8055EF4C;
extern "C" s32 constructValueStepperWidget(void *, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 constructSliderBar(void *, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 countStringListEntries(s32);
extern "C" s32 constructHSlider(void *, s32, s32, s32, s32, s32, s32, f32, f32);
extern "C" s32 constructFloatSliderWidget(void *, s32, s32, s32, s32, s32, s32, f32, f32);
extern "C" s32 constructFloatTextReadout(void *, s32, s32, s32, s32, s32, f32, f32);
extern "C" s32 constructIntTextReadout(void *, s32, s32, s32, s32, s32, f32, f32);
extern "C" s32 getAbs(s32);
extern "C" char lbl_8055B7A0[];
extern "C" char lbl_8055B7A8[];
extern "C" s32 lbl_8055EF50;
extern "C" f32 s_floatEpsilon;
extern "C" f32 lbl_80563454;
extern "C" void computeWidgetLayoutSpan(s32 *, s32 *, s32 *, s32 *, s32, s32, u32);
extern "C" s32 constructValueRowsWidget(void *, s32, s32, s32, s32, s32, s32);
extern "C" s32 constructCursorIconWidget(void *, s32, s32, s32, s32, s32);
extern "C" s32 lbl_8055B754;
extern "C" char lbl_8055B7B8[];
extern "C" s32 lbl_8055EF54;
extern "C" s32 initSelectorWidget(void *, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 constructSliderTabWidget(void *, s32, s32, s32, s32, s32);
extern "C" s32 constructSliderTabArrowWidget(void *, s32, s32, s32, s32, s32);
extern "C" char lbl_8055B7B0[];
extern "C" s32 initTextEditWidget(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 constructUiWidgetBase(void *, s32, s32, s32, s32, s32);
extern "C" s32 constructCircleListWidget(void *, void *, s32);
extern "C" s32 constructListWidget(void *, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 initPanelWidget(void *, s32, s32, s32, s32, s32, s32);
extern "C" s32 constructArrowButtonWidget(void *, s32, s32, s32, s32, s32);
extern "C" char lbl_8055B7C0[];
extern "C" char lbl_8055B7C8[8];
extern "C" char lbl_8055B7D0[];
extern "C" s32 lbl_8055EF24;
extern "C" char lbl_8033D480[];
extern void *constructImageWidget(void *, void *);
extern void *constructTextBoxWidget(s32, void *);
extern void *constructScrollList(s32, void *);
extern void *constructRotImage(void *, void *);
extern void *fn_80226CBC(void *, void *);
extern void *ColorBackgroundCtor(void *, void *);
extern void *constructTopTabDisplay(void *, s32, void *, s32);
extern void *constructTabItemBox(void *, void *);
extern void *initMovieWidget(void *, void *, s32);
extern void *initSwfElement(void *, void *, s32, s32);
extern void *constructKeyBindingWidget(void *, s32, s32, s32, s32, s32);
extern void *fn_802230A4(void *, s32, s32, s32, s32);
extern void *ImageWidget_construct(void *, void *, s32);
extern void *MovieWidget_construct(void *, void *, s32);
extern f32 bitsToFloat(s32);
extern void *constructValueSlider(void *, void *, s32, s32, f32, f32);
extern "C" float bitsToFloat(s32);
#pragma dont_inline bitsToFloat
extern "C" char lbl_8055B7E0;
extern "C" char lbl_8055B7E8;
extern "C" char lbl_8055B7F0;
extern "C" float __fabsf(float);
#pragma paired_single off
#pragma small_data on
extern "C" s32 bitcastWord(s32);
#pragma dont_inline bitcastWord
extern "C" char lbl_8055B758[8];
extern "C" char lbl_8055B760[8];
extern "C" char lbl_8055B768[8];
extern "C" char lbl_8055B770[8];
extern "C" char lbl_8055B778[8];
extern "C" char lbl_8055B780[8];
extern "C" char lbl_8055B790[8];
extern "C" char lbl_8055B798[8];
extern "C" char lbl_8055B7A0[8];
extern "C" char lbl_8055B7A8[8];
extern "C" char lbl_8055B7B0[8];
extern "C" char lbl_8055B7B8[8];
extern "C" char lbl_8055B7C0[8];
extern "C" char lbl_8055B7D0[8];
extern "C" char lbl_8055B7D8[8];
extern "C" void fn_802123B8(void *arg0, void *arg1, void *arg2) {
    extern void *lbl_8055EF38;
    extern s32 lbl_8055EF2C;
    extern s32 lbl_80490510[];
    extern s32 lbl_8055EF58;
    extern s32 lbl_8055EF24;
    void *results[4] = { 0 };
    s32 count = 0;
    s32 i;
    s32 type;
    s32 a, b, c, d;
    register const char *strings = (const char *)kNoLastLayoutSentinel;
    register const char *data = (const char *)lbl_80490510;
    *(s32 *)&lbl_8055EF38 = *(s32 *)((char *)arg1 + 0x8C);
    type = *(s32 *)((char *)arg1 + 0);
    switch (type) {
    case 5: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 3);
        void *node;
        if (child != 0) {
            void *child2 = findLayoutNode(arg2, (char *)arg1 + 0x20, 2);
            node = operatorNew(0x368, strings + 0x2FC);
            if (node != 0) {
                s32 value = child2 != 0 ? *(s32 *)((char *)child2 + 8) : 0;
                node = (void *)constructDynamicTextWidget(node, *(s32 *)((char *)arg1 + 8),
                    *(s32 *)((char *)arg1 + 0xC), *(s32 *)((char *)child + 8),
                    *(s32 *)((char *)arg1 + 4), value, 0);
            }
        } else {
            child = findLayoutNode(arg2, (char *)arg1 + 0x20, 7);
            node = operatorNew(0x2C4, lbl_8055B758);
            if (node != 0) node = (void *)initChoiceListWidget(node,
                *(s32 *)((char *)arg1 + 8), *(s32 *)((char *)arg1 + 0xC),
                *(s32 *)((char *)child + 8), *(s32 *)((char *)child + 0xC),
                *(s32 *)((char *)arg1 + 4), 0, 0, 0);
        }
        results[0] = node; count = 1; break;
    }
    case 28: {
        void *primary = 0;
        void *child = 0;
        void *node;
        if (*(u8 *)((char *)arg1 + 0x40) == '#') {
            primary = findLayoutNode(arg2, (char *)arg1 + 0x41, 3);
            if (primary == 0) {
                child = findLayoutNode(arg2, (char *)arg1 + 0x41, 7);
                if (child != 0) {
                    s32 v1 = bitcastWord(*(s32 *)((char *)arg1 + 0x9C));
                    s32 v2 = bitcastWord(*(s32 *)((char *)arg1 + 0xA0));
                    node = operatorNew(0x2C8, strings + 0x308);
                    if (node != 0) node = (void *)constructMemoryCardResource(node,
                        *(s32 *)((char *)arg1 + 8), *(s32 *)((char *)arg1 + 0xC),
                        *(s32 *)((char *)child + 8), *(s32 *)((char *)child + 0xC),
                        (s32)((char *)arg1 + 0x20), *(s32 *)((char *)arg1 + 4), v1, v2);
                    results[0] = node; count = 1;
                    break;
                }
            }
            child = findLayoutNode(arg2, (char *)arg1 + 0x41, 2);
        }
        node = operatorNew(0x374, strings + 0x314);
        if (node != 0) {
            s32 v1 = child != 0 ? *(s32 *)((char *)child + 8) : 0;
            s32 v2 = primary != 0 && *(s32 *)((char *)primary + 8) != 0 ?
                *(s32 *)((char *)primary + 8) : (s32)((char *)arg1 + 0x40);
            node = (void *)fn_8021B460(node, arg1, v2, v1);
        }
        results[0] = node; count = 1;
        break;
    }
    case 31: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x40, 0xD);
        void *node = operatorNew(0x264, lbl_8055B770);
        if (node != 0) node = (void *)constructColumnWidget(node, arg1,
            child != 0 ? *(s32 *)((char *)child + 8) : lbl_8055EF2C,
            child != 0 ? *(s32 *)((char *)child + 0xC) : 0);
        results[0] = node; count = 1; break;
    }
    case 2: {
        void *first = findLayoutNode(arg2, (char *)arg1 + 0x20, 0);
        void *second = 0;
        if (*(u8 *)((char *)arg1 + 0x40) == '#')
            second = findLayoutNode(arg2, (char *)arg1 + 0x41, 3);
        s32 value1 = first != 0 ? *(s32 *)((char *)first + 0xC) : 0;
        s32 value2 = second != 0 ? *(s32 *)((char *)second + 8) : (s32)((char *)arg1 + 0x40);
        s32 value3 = first != 0 ? *(s32 *)((char *)first + 8) : (s32)defaultNoOpHandler;
        void *inner = operatorNew(0xC, strings + 0x32C);
        if (inner != 0) {
            *(void **)inner = lbl_8033D54C;
            *(s32 *)((char *)inner + 8) = *(s32 *)((char *)arg1 + 4);
            *(s32 *)((char *)inner + 4) = value2;
        }
        if (*(u32 *)((char *)arg1 + 0x9C) == 1 || isWidgetTrackingEnabled() == 0) {
            void *node = operatorNew(0x260, lbl_8055B778);
            if (node != 0) node = (void *)constructDerivedWidget(node, value1,
                *(s32 *)((char *)arg1 + 0x9C), *(s32 *)((char *)arg1 + 8),
                *(s32 *)((char *)arg1 + 0xC), *(s32 *)((char *)arg1 + 0x14),
                *(s32 *)((char *)arg1 + 0x18), (s32)inner, 0,
                (*(s32 *)((char *)arg1 + 0x9C) != 0));
            results[0] = node;
        } else {
            void *node = operatorNew(0x268, lbl_8055B780);
            if (node != 0) node = (void *)constructCellWidget(node, value1,
                *(s32 *)((char *)arg1 + 8), *(s32 *)((char *)arg1 + 0xC),
                *(s32 *)((char *)arg1 + 0x14), *(s32 *)((char *)arg1 + 0x18),
                (s32)inner, value3);
            results[0] = node;
        }
        count = 1;
        break;
    }
    case 42: {
        void *first = findLayoutNode(arg2, (char *)arg1 + 0x20, 0);
        void *second = findLayoutNode(arg2, (char *)arg1 + 0x20, 2);
        s32 value1 = first != 0 ? *(s32 *)((char *)first + 0xC) : 0;
        s32 value2 = first != 0 ? *(s32 *)((char *)first + 8) : (s32)defaultNoOpHandler;
        s32 value3 = second != 0 ? *(s32 *)((char *)second + 8) : 0;
        void *node = operatorNew(0x28C, strings + 0x338);
        if (node != 0) node = (void *)constructIntensityFade(node, value1, arg1, value2, value3);
        results[0] = node; count = 1; break;
    }
    case 3:
        Abend_Log(strings + 0x344);
        break;
    case 34: {
        void *node = operatorNew(0x258, strings + 0x388);
        if (node != 0) node = (void *)constructOverlayQuadWidget(node, (char *)arg1 + 0x40,
            1, 1, 1, (f32)*(s32 *)((char *)arg1 + 0x10));
        results[0] = node; count = 1; break;
    }
    case 17:
        Abend_Log(strings + 0x394);
        break;
    case 33: {
        u32 index = *(u32 *)((char *)arg1 + 4) - 2;
        s32 enabled = index <= 3 && ((1u << index) & 0xD) != 0;
        void *first = findLayoutNode(arg2, (char *)arg1 + 0x20, 2);
        void *second = findLayoutNode(arg2, (char *)arg1 + 0x20, 3);
        char *text = second != 0 ? *(char **)((char *)second + 8) : (char *)arg1 + 0x40;
        s32 extra = enabled ? (s32)((char *)arg1 + 0x20) :
            (first != 0 ? *(s32 *)((char *)first + 8) : 0);
        void *node;
        if (strstr(text, lbl_8055B788) != 0) {
            node = operatorNew(0x258, strings + 0x3E4);
            if (node != 0) {
                void *child = operatorNew(0x10, lbl_8055B790);
                if (child != 0) child = constructCollisionSpace(child, (s32)text,
                    *(s32 *)((char *)arg1 + 0x14), *(s32 *)((char *)arg1 + 0x18));
                node = (void *)constructWidgetWithWatch(node, *(s32 *)((char *)arg1 + 8),
                    *(s32 *)((char *)arg1 + 0xC), *(s32 *)((char *)arg1 + 0x10),
                    (s32)child, extra);
            }
        } else {
            node = operatorNew(0x284, strings + 0x3F4);
            if (node != 0) node = (void *)constructTextLabel(node, arg1, (s32)text, extra);
        }
        results[0] = node; count = 1;
        break;
    }
    case 13: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 1);
        void *node = operatorNew(0x358, strings + 0x400);
        if (node != 0) node = (void *)constructNamedMenuTextWidget(node,
            *(s32 *)((char *)arg1 + 8), *(s32 *)((char *)arg1 + 0xC),
            (s32)((char *)arg1 + 0x40),
            child != 0 ? *(s32 *)((char *)child + 8) : lbl_8055EF48,
            *(s32 *)((char *)arg1 + 4));
        results[0] = node; count = 1;
        break;
    }
    case 14: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 2);
        void *node = operatorNew(0x25C, strings + 0x40C);
        if (node != 0) {
            void *inner = operatorNew(0xC, lbl_8055B798);
            s32 value = child != 0 ? *(s32 *)((char *)child + 8) : lbl_8055EF4C;
            if (inner != 0) {
                *(void **)inner = lbl_8033D54C;
                *(s32 *)((char *)inner + 8) = *(s32 *)((char *)arg1 + 4);
                *(s32 *)((char *)inner + 4) = (s32)((char *)arg1 + 0x40);
            }
            node = (void *)constructCursorWidget(node, *(s32 *)((char *)arg1 + 8),
                *(s32 *)((char *)arg1 + 0xC), *(s32 *)((char *)arg1 + 0x9C), value,
                (s32)inner);
        }
        results[0] = node; count = 1;
        break;
    }
    case 15: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 2);
        void *node = operatorNew(0x25C, strings + 0x418);
        if (node != 0) {
            s32 value = child != 0 ? *(s32 *)((char *)child + 8) : lbl_8055EF4C;
            void *extra = makeImageFromPath((char *)arg1 + 0x40, 2, -1, -1, 0);
            node = (void *)constructCursorWidget(node, *(s32 *)((char *)arg1 + 8),
                *(s32 *)((char *)arg1 + 0xC), *(s32 *)((char *)arg1 + 0x9C),
                value, (s32)extra);
        }
        results[0] = node; count = 1;
        break;
    }
    case 8: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 2);
        s32 text;
        s32 value;
        s32 flags;
        if (child != 0) {
            text = *(s32 *)((char *)child + 8);
            value = *(s32 *)((char *)child + 0xC);
            flags = *(s32 *)((char *)child + 0x10);
        } else {
            child = findLayoutNode(arg2, (char *)arg1 + 0x20, 7);
            if (child != 0) {
                text = *(s32 *)((char *)child + 8);
                value = 0;
                flags = countStringListEntries(*(s32 *)((char *)child + 0xC));
            } else {
                text = lbl_8055EF4C; value = 0; flags = 5;
            }
        }
        void *node = operatorNew(0x264, strings + 0x428);
        if (node != 0) {
            s32 control = ((s32 (*)(s32, s32))getWidgetControlValue)(0, 1);
            node = (void *)constructValueStepperWidget(node,
                *(s32 *)((char *)arg1 + 8), *(s32 *)((char *)arg1 + 0xC) + 1,
                text, value, flags, -1, control);
        }
        results[0] = node; count = 1;
        s32 delta = *(s32 *)((char *)arg1 + 0x14) - 0x25;
        if (delta > 10) {
            void *node2 = operatorNew(0x264, strings + 0x434);
            if (node2 != 0) node2 = (void *)constructSliderBar(node2,
                *(s32 *)((char *)arg1 + 8) + 0x15,
                *(s32 *)((char *)arg1 + 0xC), delta,
                *(s32 *)((char *)arg1 + 0x18), text, value, flags);
            results[1] = node2; count = 2;
        }
        node = operatorNew(0x264, strings + 0x428);
        if (node != 0) {
            s32 control = ((s32 (*)(s32, s32))getWidgetControlValue)(1, 1);
            node = (void *)constructValueStepperWidget(node,
                *(s32 *)((char *)arg1 + 8) + *(s32 *)((char *)arg1 + 0x14) - 0xE,
                *(s32 *)((char *)arg1 + 0xC) + 1,
                text, value, flags, 1, control);
        }
        results[count] = node;
        count++;
        break;
    }
    case 18: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 9);
        f32 value1 = lbl_80563434;
        f32 value2 = lbl_80563450;
        if (child != 0) {
            value1 = *(f32 *)((char *)child + 0xC);
            value2 = *(f32 *)((char *)child + 0x10);
        }
        f32 diff = __fabsf(value1 - value2);
        if (diff > s_floatEpsilon && *(s32 *)((char *)arg1 + 0x9C) != 0) {
            s32 delta = *(s32 *)((char *)arg1 + 0x14) - 0x25;
            if (delta > 10) {
                void *node = operatorNew(0x27C, lbl_8055B7A0);
                if (node != 0) node = (void *)constructHSlider(node,
                    *(s32 *)((char *)arg1 + 8) + 0x15, *(s32 *)((char *)arg1 + 0xC),
                    delta, *(s32 *)((char *)arg1 + 0x18),
                    child != 0 ? *(s32 *)((char *)child + 8) : lbl_8055EF50,
                    *(s32 *)((char *)arg1 + 0x9C), value1, value2);
                results[0] = node; count = 1;
            }
            void *node0 = operatorNew(0x268, strings + 0x440);
            if (node0 != 0) {
                s32 text = child != 0 ? *(s32 *)((char *)child + 8) : lbl_8055EF50;
                s32 control = ((s32 (*)(s32, s32))getWidgetControlValue)(0, 1);
                s32 state = getAbs(*(s32 *)((char *)arg1 + 0x9C));
                node0 = (void *)constructFloatSliderWidget(node0,
                    *(s32 *)((char *)arg1 + 8), *(s32 *)((char *)arg1 + 0xC) + 1,
                    text, -1, control, state, value1, value2);
            }
            results[count++] = node0;
            void *node1 = operatorNew(0x268, strings + 0x440);
            if (node1 != 0) {
                s32 text = child != 0 ? *(s32 *)((char *)child + 8) : lbl_8055EF50;
                s32 control = ((s32 (*)(s32, s32))getWidgetControlValue)(1, 1);
                s32 state = getAbs(*(s32 *)((char *)arg1 + 0x9C));
                node1 = (void *)constructFloatSliderWidget(node1,
                    *(s32 *)((char *)arg1 + 8) + *(s32 *)((char *)arg1 + 0x14) - 0xE,
                    *(s32 *)((char *)arg1 + 0xC) + 1, text, 1, control, state,
                    value1, value2);
            }
            results[count++] = node1;
        }
        break;
    }
    case 6: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 9);
        void *node = operatorNew(0x2B4, lbl_8055B7A8);
        if (node != 0) node = (void *)constructFloatTextReadout(node,
            *(s32 *)((char *)arg1 + 8), *(s32 *)((char *)arg1 + 0xC),
            child != 0 ? *(s32 *)((char *)child + 8) : lbl_8055EF50,
            (s32)((char *)arg1 + 0x40), *(s32 *)((char *)arg1 + 4),
            lbl_80563454, lbl_80563434);
        results[0] = node; count = 1;
        break;
    }
    case 7: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 2);
        void *node = operatorNew(0x2B4, strings + 0x44C);
        if (node != 0) node = (void *)constructIntTextReadout(node,
            *(s32 *)((char *)arg1 + 8), *(s32 *)((char *)arg1 + 0xC),
            child != 0 ? *(s32 *)((char *)child + 8) : lbl_8055EF4C,
            (s32)((char *)arg1 + 0x40), *(s32 *)((char *)arg1 + 4),
            lbl_80563450, lbl_80563434);
        results[0] = node; count = 1;
        break;
    }
    case 9: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 0xC);
        s32 text = child != 0 ? *(s32 *)((char *)child + 8) :
            *(s32 *)((char *)data + 0x160);
        s32 mode = *(s32 *)((char *)arg1 + 4);
        if (mode == 4) {
            void *node = operatorNew(0x25C, strings + 0x458);
            if (node != 0) node = (void *)constructSliderTabWidget(node,
                *(s32 *)((char *)arg1 + 8) + 0xF,
                *(s32 *)((char *)arg1 + 0xC),
                *(s32 *)((char *)arg1 + 0x14) - 0x1E,
                *(s32 *)((char *)arg1 + 0x18), text);
            results[0] = node;
            node = operatorNew(0x25C, strings + 0x464);
            if (node != 0) node = (void *)constructSliderTabArrowWidget(node,
                *(s32 *)((char *)arg1 + 8) + 1,
                *(s32 *)((char *)arg1 + 0xC) + 2,
                ((s32 (*)(s32, s32))getWidgetControlValue)(0, 2), -1, text);
            results[1] = node;
            node = operatorNew(0x25C, strings + 0x464);
            if (node != 0) node = (void *)constructSliderTabArrowWidget(node,
                *(s32 *)((char *)arg1 + 8) + *(s32 *)((char *)arg1 + 0x14) - 0xF,
                *(s32 *)((char *)arg1 + 0xC) + 2,
                ((s32 (*)(s32, s32))getWidgetControlValue)(1, 2), 1, text);
            results[2] = node; count = 3;
        } else {
            computeWidgetLayoutSpan(&a, &b, &c, &d, *(s32 *)((char *)arg1 + 8),
                *(s32 *)((char *)arg1 + 0xC), *(u32 *)((char *)arg1 + 0x14));
            void *node = operatorNew(0x2BC, lbl_8055B7B0);
            if (node != 0) node = (void *)initSelectorWidget(node, b,
                *(s32 *)((char *)arg1 + 0xC), text,
                mode == 1 ? 0x14 : 0xF, a, c, d);
            results[0] = node; count = 1;
        }
        break;
    }
    case 49: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 0x10);
        computeWidgetLayoutSpan(&a, &b, &c, &d, *(s32 *)((char *)arg1 + 8),
            *(s32 *)((char *)arg1 + 0xC), *(u32 *)((char *)arg1 + 0x14));
        void *node = operatorNew(0x26C, strings + 0x47C);
        if (node != 0) node = (void *)constructValueRowsWidget(node, a, b, c, d,
            *(s32 *)((char *)arg1 + 4),
            child != 0 ? *(s32 *)((char *)child + 0xC) : *(s32 *)((char *)data + 0x18C));
        results[0] = node; count = 1;
        break;
    }
    case 10: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 7);
        s32 text = child != 0 ? *(s32 *)((char *)child + 8) : lbl_8055EF4C;
        void *node;
        s32 size = *(s32 *)((char *)arg1 + 0x14);
        if (size > 0 && size - 0x25 > 10) {
            computeWidgetLayoutSpan(&a, &b, &c, &d, *(s32 *)((char *)arg1 + 8),
                *(s32 *)((char *)arg1 + 0xC), *(u32 *)((char *)arg1 + 0x14));
            node = operatorNew(0x2C4, lbl_8055B758);
            if (node != 0) node = (void *)initChoiceListWidget(node, b,
                *(s32 *)((char *)arg1 + 0xC), text, 0xF, a, c, d,
                (s32)((char *)arg1 + 0x40));
        } else {
            node = operatorNew(0x2C4, lbl_8055B758);
            if (node != 0) node = (void *)initChoiceListWidget(node,
                *(s32 *)((char *)arg1 + 8), *(s32 *)((char *)arg1 + 0xC),
                text, 0, 0, 0, 0, 0);
        }
        results[0] = node; count = 1;
        break;
    }
    case 16: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 2);
        void *node = operatorNew(0x25C, strings + 0x48C);
        if (node != 0) {
            s32 value = child != 0 ? *(s32 *)((char *)child + 8) : lbl_8055EF54;
            void *inner = operatorNew(0xC, lbl_8055B7B8);
            if (inner != 0) {
                *(void **)inner = lbl_8033D54C;
                *(s32 *)((char *)inner + 8) = *(s32 *)((char *)arg1 + 4);
                *(void **)((char *)inner + 4) = (char *)arg1 + 0x40;
            }
            node = (void *)constructCursorIconWidget(node, *(s32 *)((char *)arg1 + 8),
                *(s32 *)((char *)arg1 + 0xC), *(s32 *)((char *)arg1 + 0x9C),
                value, (s32)inner);
        }
        results[0] = node; count = 1;
        break;
    }
    case 27: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 2);
        void *node = operatorNew(0x25C, strings + 0x498);
        if (node != 0) {
            s32 value = child != 0 ? *(s32 *)((char *)child + 8) : lbl_8055EF54;
            void *extra = makeImageFromPath((char *)arg1 + 0x40, 1, -1, -1, 0);
            node = (void *)constructCursorIconWidget(node, *(s32 *)((char *)arg1 + 8),
                *(s32 *)((char *)arg1 + 0xC), *(s32 *)((char *)arg1 + 0x9C),
                value, (s32)extra);
        }
        results[0] = node; count = 1;
        break;
    }
    case 11: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 3);
        s32 text = child != 0 ? *(s32 *)((char *)child + 8) :
            (s32)((char *)data + 0x1A0);
        s32 color = child != 0 ? *(s32 *)((char *)child + 0xC) : 0x40;
        void *node = operatorNew(0xA64, lbl_8055B7C0);
        if (node != 0) node = (void *)initTextEditWidget(node,
            *(s32 *)((char *)arg1 + 8), *(s32 *)((char *)arg1 + 0xC),
            *(s32 *)((char *)arg1 + 0x14), 0xA, text, color, 1,
            *(s32 *)((char *)arg1 + 4), 0);
        results[0] = node; count = 1;
        break;
    }
    case 26: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 5);
        s32 index = 0;
        void *node;
        s32 *ref;
        if (child != 0) {
            ref = (s32 *)*(s32 *)((char *)child + 8);
        } else {
            extern s32 lbl_8055EF58;
            index = (lbl_8055EF58 + 1) & 0xF;
            lbl_8055EF58 = index;
            ref = (s32 *)((char *)data + 0x200 + index * 0x18);
        }
        node = operatorNew(0x248, lbl_8055B7C8);
        if (node != 0) {
            constructUiWidgetBase(node, *(s32 *)((char *)arg1 + 8),
                *(s32 *)((char *)arg1 + 0xC),
                *(s32 *)((char *)arg1 + 8) + *(s32 *)((char *)arg1 + 0x14),
                *(s32 *)((char *)arg1 + 0xC) + *(s32 *)((char *)arg1 + 0x18),
                *(s32 *)((char *)arg1 + 0x10));
            *(void **)node = lbl_8033D480;
            *(s32 *)((char *)node + 0x244) = (s32)ref;
            ref[5] = (s32)node;
            ref[1] = *(s32 *)((char *)arg1 + 8);
            ref[2] = *(s32 *)((char *)arg1 + 0xC);
            ref[3] = *(s32 *)((char *)arg1 + 0x14);
            ref[4] = *(s32 *)((char *)arg1 + 0x18);
        }
        results[0] = node; count = 1;
        break;
    }
    case 35: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 0xA);
        void *node = operatorNew(0x258, strings + 0x4A4);
        if (node != 0) node = (void *)constructCircleListWidget(node, arg1,
            child != 0 ? *(s32 *)((char *)child + 8) : lbl_8055EF24);
        results[0] = node; count = 1;
        break;
    }
    case 23: {
        void *first = findLayoutNode(arg2, (char *)arg1 + 0x20, 2);
        void *second = findLayoutNode(arg2, (char *)arg1 + 0x20, 0xA);
        void *third = findLayoutNode(arg2, (char *)arg1 + 0x20, 0xB);
        void *node = operatorNew(0x26C, lbl_8055B7D0);
        if (node != 0) node = (void *)constructListWidget(node,
            *(s32 *)((char *)arg1 + 8), *(s32 *)((char *)arg1 + 0xC),
            *(s32 *)((char *)arg1 + 0x14), *(s32 *)((char *)arg1 + 0x18),
            third != 0 ? *(s32 *)((char *)third + 8) : (s32)((char *)kNoLastLayoutSentinel + 0x380),
            first != 0 ? *(s32 *)((char *)first + 8) : lbl_8055EF4C,
            second != 0 ? *(s32 *)((char *)second + 8) : lbl_8055EF24);
        results[0] = node; count = 1;
        break;
    }
    case 20: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 0xB);
        s32 text = child != 0 ? *(s32 *)((char *)child + 8) :
            (s32)((char *)kNoLastLayoutSentinel + 0x380);
        void *node = operatorNew(0x260, strings + 0x4B0);
        if (node != 0) node = (void *)initPanelWidget(node,
            *(s32 *)((char *)arg1 + 8) - 3,
            *(s32 *)((char *)arg1 + 0xC) + 0x15,
            *(s32 *)((char *)arg1 + 0x14),
            *(s32 *)((char *)arg1 + 0x18) - 0x28, text, 0);
        results[0] = node;
        void *second = operatorNew(0x25C, strings + 0x4BC);
        if (second != 0) second = (void *)constructArrowButtonWidget(second,
            *(s32 *)((char *)arg1 + 8), *(s32 *)((char *)arg1 + 0xC),
            text, -1, ((s32 (*)(s32, s32))getWidgetControlValue)(2, 0));
        results[1] = second;
        void *third = operatorNew(0x25C, strings + 0x4BC);
        if (third != 0) third = (void *)constructArrowButtonWidget(third,
            *(s32 *)((char *)arg1 + 8) + *(s32 *)((char *)arg1 + 0x18) - 0x12,
            *(s32 *)((char *)arg1 + 0xC) + 3, text, 1,
            ((s32 (*)(s32, s32))getWidgetControlValue)(3, 0));
        results[2] = third; count = 3;
        break;
    }
    case 21: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 0xB);
        s32 text = child != 0 ? *(s32 *)((char *)child + 8) :
            (s32)((char *)kNoLastLayoutSentinel + 0x380);
        void *node = operatorNew(0x260, strings + 0x4C8);
        if (node != 0) node = (void *)initPanelWidget(node,
            *(s32 *)((char *)arg1 + 8) + 0x15,
            *(s32 *)((char *)arg1 + 0xC),
            *(s32 *)((char *)arg1 + 0x14) - 0x28,
            *(s32 *)((char *)arg1 + 0x18), text, 1);
        results[0] = node;
        void *second = operatorNew(0x25C, strings + 0x4BC);
        if (second != 0) second = (void *)constructArrowButtonWidget(second,
            *(s32 *)((char *)arg1 + 8), *(s32 *)((char *)arg1 + 0xC),
            text, -1, ((s32 (*)(s32, s32))getWidgetControlValue)(0, 0));
        results[1] = second;
        void *third = operatorNew(0x25C, strings + 0x4BC);
        if (third != 0) third = (void *)constructArrowButtonWidget(third,
            *(s32 *)((char *)arg1 + 8) + *(s32 *)((char *)arg1 + 0x14) - 0x12,
            *(s32 *)((char *)arg1 + 0xC) + 3, text, 1,
            ((s32 (*)(s32, s32))getWidgetControlValue)(1, 0));
        results[2] = third; count = 3;
        break;
    }
    case 12: {
        extern char lbl_8055B7D8[];
            void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 4);
        void *node = operatorNew(0x274, lbl_8055B7D8);
        if (node != 0) node = (void *)constructKeyBindingWidget(node,
            *(s32 *)((char *)arg1 + 8), *(s32 *)((char *)arg1 + 0xC),
            child != 0 ? *(s32 *)((char *)child + 0xC) : (s32)((char *)kNoLastLayoutSentinel + 0x4D4),
            child != 0 ? *(s32 *)((char *)child + 8) : (s32)((char *)data + 0x1E0), 6);
        results[0] = node; count = 1; break;
    }
    case 36: {
        extern s32 lbl_8055EF28;
        extern s32 lbl_8055EF4C;
        void *first = findLayoutNode(arg2, (char *)arg1 + 0x20, 2);
        void *second = findLayoutNode(arg2, (char *)arg1 + 0x20, 0xA);
        void *node = operatorNew(0x420, strings + 0x4E8);
        if (node != 0) node = (void *)constructKeyBindingWidget(node,
            *(s32 *)((char *)arg1 + 8), *(s32 *)((char *)arg1 + 0xC),
            second != 0 ? *(s32 *)((char *)second + 0xC) : lbl_8055EF28,
            first != 0 ? *(s32 *)((char *)first + 8) : lbl_8055EF4C, 6);
        results[0] = node; count = 1; break;
    }
    case 37: {
        extern s32 lbl_8055EF28;
        extern s32 lbl_8055EF4C;
        void *first = findLayoutNode(arg2, (char *)arg1 + 0x20, 2);
        void *second = findLayoutNode(arg2, (char *)arg1 + 0x20, 0xA);
        void *node = operatorNew(0x424, &lbl_8055B7E0);
        if (node != 0) node = (void *)fn_802230A4(node,
            *(s32 *)((char *)arg1 + 8), *(s32 *)((char *)arg1 + 0xC),
            second != 0 ? *(s32 *)((char *)second + 8) : lbl_8055EF28,
            first != 0 ? *(s32 *)((char *)first + 8) : lbl_8055EF4C);
        results[0] = node; count = 1; break;
    }
    case 38: {
        extern s32 lbl_8055EF30;
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 0xE);
        void *node = operatorNew(0x268, strings + 0x4F4);
        if (node != 0) node = (void *)ImageWidget_construct(node, arg1,
            child != 0 ? *(s32 *)((char *)child + 8) : lbl_8055EF30);
        results[0] = node; count = 1; break;
    }
    case 39: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 3);
        void *node;
        if (child != 0) {
            node = operatorNew(0x268, strings + 0x500);
            if (node != 0) node = (void *)MovieWidget_construct(node, arg1, *(s32 *)((char *)child + 8));
        } else {
            node = operatorNew(0x268, strings + 0x500);
            if (node != 0) node = (void *)MovieWidget_construct(node, arg1, 0);
        }
        results[0] = node; count = 1; break;
    }
    case 41: {
        void *node = operatorNew(0x258, strings + 0x518);
        if (node != 0) node = (void *)constructImageWidget(node, arg1);
        results[0] = node; count = 1; break;
    }
    case 43: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 3);
        void *node = operatorNew(0x2A0, &lbl_8055B7E8);
        if (node != 0) node = (void *)constructTextBoxWidget(child != 0 ? *(s32 *)((char *)child + 8) : 0, arg1);
        results[0] = node; count = 1; break;
    }
    case 44: {
        extern s32 lbl_8055EF30;
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 0xE);
        void *node = operatorNew(0x284, strings + 0x530);
        if (node != 0) node = (void *)constructScrollList(child != 0 ? *(s32 *)((char *)child + 8) : lbl_8055EF30, arg1);
        results[0] = node; count = 1; break;
    }
    case 45: {
        void *node = operatorNew(0x260, strings + 0x53C);
        if (node != 0) node = (void *)constructRotImage(node, arg1);
        results[0] = node; count = 1; break;
    }
    case 46: {
        void *node = operatorNew(0x264, strings + 0x548);
        if (node != 0) node = (void *)fn_80226CBC(node, arg1);
        results[0] = node; count = 1; break;
    }
    case 47: {
        void *node = operatorNew(0x274, strings + 0x558);
        if (node != 0) node = (void *)ColorBackgroundCtor(node, arg1);
        results[0] = node; count = 1; break;
    }
    case 48: {
        extern s32 lbl_8055EF34;
        void *first = findLayoutNode(arg2, (char *)arg1 + 0x20, 0xF);
        void *second = findLayoutNode(arg2, (char *)arg1 + 0x20, 3);
        s32 value = first != 0 ? *(s32 *)((char *)first + 8) : lbl_8055EF34;
        void *node = operatorNew(0x25C, strings + 0x568);
        if (node != 0) node = (void *)constructTopTabDisplay(node, value, arg1,
            second != 0 ? *(s32 *)((char *)second + 8) : 0);
        results[0] = node; count = 1; break;
    }
    case 51: {
        void *node = operatorNew(0x248, &lbl_8055B7F0);
        if (node != 0) node = (void *)constructTabItemBox(node, arg1);
        results[0] = node; count = 1; break;
    }
    case 50: {
        void *first = findLayoutNode(arg2, (char *)arg1 + 0x20, 9);
        void *second = findLayoutNode(arg2, (char *)arg1 + 0x20, 2);
        void *node = operatorNew(0x268, strings + 0x578);
        if (node != 0) {
            f32 height;
            f32 width;
            if (first != 0) height = *(f32 *)((char *)first + 0x10);
            else height = lbl_80563450;
            if (first != 0) width = *(f32 *)((char *)first + 0xC);
            else width = lbl_80563434;
            s32 value = second != 0 ? **(s32 **)((char *)second + 8) : 10;
            node = (void *)constructValueSlider(node, arg1,
                first != 0 ? *(s32 *)((char *)first + 8) : 0,
                value, width, height);
        }
        results[0] = node; count = 1; break;
    }
    case 52: {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 0x11);
        void *node = operatorNew(0x24C, strings + 0x588);
        if (node != 0) node = (void *)initMovieWidget(node, arg1,
            child != 0 ? *(s32 *)((char *)child + 8) : 0);
        results[0] = node; count = 1; break;
    }
    case 53: {
        void *first = findLayoutNode(arg2, (char *)arg1 + 0x20, 0x12);
        void *second = findLayoutNode(arg2, (char *)arg1 + 0x20, 2);
        void *node = operatorNew(0x24C, strings + 0x594);
        if (node != 0) node = (void *)initSwfElement(node, arg1,
            first != 0 ? *(s32 *)((char *)first + 8) : 0,
            second != 0 ? *(s32 *)((char *)second + 8) : 0);
        results[0] = node; count = 1; break;
    }
    case 54:
        break;
    default:
        ((s32 (*)(const char *, ...))Abend_Panic)(strings + 0x5A4, type);
        break;
    }
    {
        void *child = findLayoutNode(arg2, (char *)arg1 + 0x20, 0x14);
        if (child == 0) child = findLayoutNode(arg2, (char *)arg1 + 0x40, 0x14);
        for (i = 0; i < count; ++i) {
            if (child != 0) *(s32 *)((char *)results[i] + 0x240) = *(s32 *)((char *)child + 8);
            uiGroup_AddWidgetThunk(arg0, results[i], *(s32 *)((char *)arg1 + 0x88));
        }
    }
    *(s32 *)&lbl_8055EF38 = -1;
}
#pragma paired_single reset
void fn_802141A0(void **arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    register void *head = *(void **)((u8 *)arg1 + 4);
    register u8 *base = kNoLastLayoutSentinel;
    register void *node;
    register s32 v28;
    register s32 v27;
    void *top;
    u8 *it;
    s32 flag28;
    void *out;
    if (*(void **)arg1 != NULL) {
        if (isDollarTagged((u8 *)*(void **)arg1) != 0) {
            fn_8022E4C0(arg1);
        }
        node = loadLayout(*(void **)arg1);
        *(void **)((u8 *)arg1 + 0xC) = node;
        lbl_8055EF44 = *(void **)arg1;
    }
    node = *(void **)((u8 *)arg1 + 0xC);
    *(void **)((u8 *)arg1 + 0x10) = NULL;
    if ((s8)((u8 *)node)[0x25] != 0) {
        if (sUiMode == 0) {
            setCurrentCameraFromEntry((u8 *)node + 0x28, 1);
        } else {
            Abend_Log((const char *)(base + 0x694), (const char *)((u8 *)node + 0x28));
        }
    }
    v28 = sScreenWidth;
    v27 = sScreenHeight;
    {
        char *msg = (char *)((u8 *)(*(void **)((u8 *)arg1 + 0xC)) + 4);
        if (msg != NULL && strstr(msg, lbl_8055B788) != NULL && isResourceRegistered((s32)msg) != 0) {
            s32 res = gxGetImageArt((char *)msg);
            if (gxGetImageWidth((void *)res) > 0) {
                if (gxGetImageHeight((void *)res) > 0) {
                    v28 = gxGetImageWidth((void *)res);
                    v27 = gxGetImageHeight((void *)res);
                }
                releaseImageArt(res);
            }
        }
    }
    if (arg2 == -999) {
        s32 diff = sScreenWidth - v28;
        arg2 = diff / 2;
    }
    if (arg3 == -999) {
        s32 diff2 = sScreenHeight - v27;
        arg3 = diff2 / 2;
    }
    if (arg5 != 0) {
        void *rec = operatorNew(0xDE8, (const char *)(base + 0x6c0));
        if (rec != NULL) {
            out = UiGroup_Init(rec, lbl_8055B7F8, arg2, arg3, v28, v27, arg4);
        } else {
            out = createWidgetWindow((const char *)((u8 *)(*(void **)((u8 *)arg1 + 0xC)) + 4), arg2, arg3, v28, v27, arg4);
        }
    } else {
        out = createWidgetWindow((const char *)((u8 *)(*(void **)((u8 *)arg1 + 0xC)) + 4), arg2, arg3, v28, v27, arg4);
    }
    *arg0 = out;
    {
        union PU { u32 i; u8 *p; } pu;
        pu.i = (u32)*(u8 **)((u8 *)node + 0x64);
        while (*(s32 *)pu.p != 0)
            pu.i += 0x134;
    }
    if ((s8)((u8 *)node)[0x24] != 0) {
        top = loadLayout((const void *)(base + 0x6d0));
        *(void **)((u8 *)arg1 + 0x10) = top;
        {
            union PU { u32 i; u8 *p; } pu;
            pu.i = (u32)*(u8 **)((u8 *)top + 0x64);
            while (*(s32 *)pu.p != 0)
                pu.i += 0x134;
        }
    }
    {
        u8 *q = (u8 *)head;
        s32 z = 0;
        s32 ng = -1;
        register void *lbl480 = (void *)&lbl_8033D480;
        do {
            if (*(s32 *)(q + 4) == 5) {
                char *sp = *(char **)q;
                if (sp != NULL && strcmp(sp, &lbl_8055B6A8) == 0) {
                    *(s32 *)&lbl_8055EF38 = z;
                    void *rec = operatorNew(0x248, lbl_8055B7C8);
                    if (rec != NULL) {
                        void *in8 = *(void **)(q + 8);
                        constructUiWidgetBase(rec, 0, 0, 0, 0, 0);
                        *(void **)rec = lbl480;
                        *(void **)((u8 *)rec + 0x244) = in8;
                        *(void **)((u8 *)in8 + 0x14) = rec;
                        *(s32 *)((u8 *)in8 + 4) = z;
                        *(s32 *)((u8 *)in8 + 8) = z;
                        *(s32 *)((u8 *)in8 + 0xC) = z;
                        *(s32 *)((u8 *)in8 + 0x10) = z;
                        uiGroup_AddWidgetThunk(out, rec, -1);
                    }
                    *(s32 *)&lbl_8055EF38 = ng;
                }
            }
            q = q + 0x14;
        } while (*(s32 *)(q + 4) != 0x7b);
    }
    if ((s8)((u8 *)node)[0x24] != 0) {
        void *top2 = *(void **)((u8 *)arg1 + 0x10);
        union PU { u32 i; u8 *p; } pu;
        pu.i = (u32)*(u8 **)((u8 *)top2 + 0x64);
        do {
            fn_802123B8(out, pu.p, head);
            pu.i += 0x134;
        } while (*(s32 *)pu.p != 0);
    }
    {
        union PU { u32 i; u8 *p; } pu;
        pu.i = (u32)*(u8 **)((u8 *)node + 0x64);
        do {
            fn_802123B8(out, pu.p, head);
            pu.i += 0x134;
        } while (*(s32 *)pu.p != 0);
    }
    {
        u8 *q = (u8 *)head;
        s32 z = 0;
        s32 ng = -1;
        register void *lbl480b = (void *)&lbl_8033D480;
        register void *lbl590 = (void *)&lbl_8033D590;
        flag28 = 0;
        do {
            s32 type = *(s32 *)(q + 4);
            switch (type) {
            case 6: {
                *(s32 *)&lbl_8055EF38 = z;
                void *rec = operatorNew(0x250, lbl_8055B7FC);
                if (rec != NULL) {
                    void *a8 = *(void **)(q + 8);
                    s32 aC = *(s32 *)(q + 0xC);
                    u16 a10 = (u16)*(s32 *)(q + 0x10);
                    constructUiWidgetBase(rec, 0, 0, 0, 0, 0);
                    *(void **)rec = lbl590;
                    *(s32 *)((u8 *)rec + 0x24C) = aC;
                    *(void **)((u8 *)rec + 0x248) = a8;
                    *(u16 *)((u8 *)rec + 0x244) = a10;
                    uiGroup_AddWidgetThunk(out, rec, -1);
                }
                *(s32 *)&lbl_8055EF38 = ng;
                break;
            }
            case 8: {
                s32 v = *(s32 *)(q + 0xC);
                switch (v) {
                case 0:
                    *(void **)((u8 *)out + 0x438) = *(void **)(q + 8);
                    break;
                case 1:
                    *(void **)((u8 *)out + 0x43C) = *(void **)(q + 8);
                    break;
                case 2:
                    flag28 = 1;
                    *(void **)((u8 *)out + 0x440) = *(void **)(q + 8);
                    break;
                case 3:
                    *(void **)((u8 *)out + 0x444) = *(void **)(q + 8);
                    break;
                default:
                    Abend_Panic((const char *)(base + 0x6e0));
                    break;
                }
                break;
            }
            case 5: {
                if (*(void **)q == NULL) {
                    *(s32 *)&lbl_8055EF38 = z;
                    void *rec = operatorNew(0x248, lbl_8055B7C8);
                    if (rec != NULL) {
                        void *in8 = *(void **)(q + 8);
                        constructUiWidgetBase(rec, 0, 0, 0, 0, 0);
                        *(void **)rec = lbl480b;
                        *(void **)((u8 *)rec + 0x244) = in8;
                        *(void **)((u8 *)in8 + 0x14) = rec;
                        *(s32 *)((u8 *)in8 + 4) = z;
                        *(s32 *)((u8 *)in8 + 8) = z;
                        *(s32 *)((u8 *)in8 + 0xC) = z;
                        *(s32 *)((u8 *)in8 + 0x10) = z;
                        uiGroup_AddWidgetThunk(out, rec, -1);
                    }
                    *(s32 *)&lbl_8055EF38 = ng;
                }
                break;
            }
            default:
                break;
            }
            q = q + 0x14;
        } while (*(s32 *)(q + 4) != 0x7b);
    }
    if (flag28 == 0) {
        *(void **)((u8 *)out + 0x440) = (void *)&uiAnimeScriptGetSetValue;
    }
}
#pragma small_data off
#pragma dont_inline off

#pragma push
#pragma dont_inline on
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
// Runs a mapped UI/dialog flow for the given descriptor: sets up runtime/context, swaps in
// the descriptor callback, executes/tears down the flow, reports overlap mismatch, then copies
// the descriptor name (or fallback) into a bounded global buffer before returning the result.
extern "C" s32 runDescriptorUiFlow(void *descriptor, s32 arg1, s32 arg2, s32 arg3,
                            s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    void *window;
    s32 flowResult;
    s32 heapBefore;
    s32 heapAfter;
    u8 ch;
    s32 remaining;
    u8 *dst;
    u8 *src;
    void *flowData;
    s32 (*savedResultCallback)(s32 *);

    setRenderEnabled(1);
    heapBefore = getHeapRingAllocBytes(0);
    fn_802141A0(&window, descriptor, arg1, arg2, arg3, 0);
    pumpAndResetPointerEvents();
    ClearKeyHistory();
    savedResultCallback = sUiFlowResultCallback;
    UiGroup_SelectWidgetById(window, 0);
    sUiFlowResultCallback = *(s32 (**)(s32 *))((char *)descriptor + 8);
    flowData = *(void **)descriptor;
    {
        register void *obj = window;
        *(void **)((char *)obj + 0x434) = (void *)requestFadeFromResultCallback;
        alarmReloadLastLayout(flowData, obj, requestFadeFromResultCallback);
    }
    flowResult = fn_802168F0(window);
    if (sUiMode != 0) fileNoopSceneTransitionHook();
    uiAnimeNoopHook();
    destroyWidgetWindow(window);
    sUiFlowResultCallback = savedResultCallback;
    destroyLayoutBuilder(descriptor);
    heapAfter = getHeapRingAllocBytes(0);
    if (heapAfter != heapBefore) {
        Abend_Log(lbl_8033D1E0, *(void **)descriptor, heapAfter, heapBefore);
    }
    setRenderEnabled(0);

    src = *(u8 **)descriptor;
    switch ((s32)src) {
    case 0:
        src = lbl_8055B6BC;
        break;
    default:
        break;
    }
    dst = kNoLastLayoutSentinel;
    remaining = 0x64;
    goto copy_char;
count_check:
    remaining--;
    if (remaining > 0) goto copy_char;
    dst[-1] = 0;
    goto copy_done;
copy_char:
    ch = *src;
    src++;
    *dst = ch;
    dst++;
    if ((s8)ch != 0) goto count_check;
copy_done:
    return flowResult;
}
#pragma scheduling on
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma pop

#pragma scheduling on
extern "C" s32 isSingleMovieMode(void);
extern "C" void Abend_Log(const char *, ...);
extern "C" s32 runDescriptorUiFlow(void *, s32, s32, s32, s32, s32, s32, s32);
extern "C" u8 kNoLastLayoutSentinel[];
extern "C" s32 lbl_80490510[];
extern "C" s32 lbl_802F9EA4[];
extern "C" u8 sEmptyItemLabel;
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Transition-file dialog: unless a single movie is playing, log the file name with the shared message format strings and run a two-entry UI dialog (a label showing the file name and an OK button with id 0xD) over the shared descriptor flow. */
extern "C" s32 loadTransitionFile(void *fileName) {
    struct Header { s32 v[5]; };
    struct MenuEntry { void *label; s32 type; void *value; s32 flags; s32 id; };
    struct Menu { struct MenuEntry entries[2]; struct Header footer; };
    struct Menu dialog;
    struct Header header;
    u8 *dataBlob = kNoLastLayoutSentinel;
    if (isSingleMovieMode() == 0) {
        Abend_Log((const char *)(dataBlob + 0x72C), fileName);
        dialog.entries[0].type = 3;
        dialog.entries[0].label = (void *)(dataBlob + 0x750);
        dialog.entries[0].value = fileName;
        dialog.entries[0].flags = 0;
        dialog.entries[0].id = 0;
        dialog.entries[1].type = 6;
        dialog.entries[1].label = (void *)&sEmptyItemLabel;
        dialog.entries[1].value = 0;
        dialog.entries[1].flags = -2;
        dialog.entries[1].id = 0xD;
        dialog.footer.v[0] = lbl_80490510[0];
        dialog.footer.v[1] = lbl_80490510[1];
        dialog.footer.v[2] = lbl_80490510[2];
        dialog.footer.v[3] = lbl_80490510[3];
        dialog.footer.v[4] = lbl_80490510[4];
        header = *(struct Header *)lbl_802F9EA4;
        header.v[1] = (s32)&dialog;
        ((s32 (*)(s32 *, s32, s32, s32))runDescriptorUiFlow)(header.v, -999, -999, 1);
        Abend_Log((const char *)(dataBlob + 0x760), fileName);
    }
}
#pragma scheduling on
#pragma use_lmw_stmw reset

#pragma push
#pragma small_data on
/* Format a directory-and-name path into `buffer` (outSize bytes), dropping the extension of `sourcePath` at its last '.'; returns the number of characters written. */ extern "C" s32 buildPathInDir(const void* dir, s32 sourcePath, void* buffer, s32 bufferSize) {
    /* Write "<dir>\<name>" into out, where <name> is `path` cut at its first '.'
       (the extension is dropped); returns the number of characters written. */
    s32 extensionPos = gameStrrchr((const char*)sourcePath, '.');
    if (extensionPos == 0) {
        extensionPos = (s32)((const char*)sourcePath + strlen((const char*)sourcePath));
    }
    return ((s32 (*)(void*, s32, const char*, ...))boundedSprintf)(buffer, bufferSize, PATH_FORMAT_DIR_NAME, (s32)dir, extensionPos - sourcePath, (const char*)sourcePath);
}
#pragma small_data off
#pragma pop

#pragma push
#pragma dont_inline on
/* Build the transin directory path for scriptName and hand it to the transition file loader. */ extern "C" void loadEnterTransition(s32 scriptName) {
    char path[0x64];
    /* Build "transin\\<name>" (extension stripped) and hand it to the transition handler. */
    buildPathInDir(&TRANSITION_DIR_IN, scriptName, path, 0x64);
    loadTransitionFile(path);
}
#pragma dont_inline reset
#pragma pop
extern "C" s32 uiWindowSetNodeContext(s32, s32);
extern "C" s32 buildPathInDir(const void*, s32, void*, s32);
extern "C" s32 loadTransitionFile(void*);
extern "C" char sNoActiveWindowMessage[];
extern "C" char sTransoutDir[];
#pragma push
#pragma dont_inline on
extern "C" void loadTransitionOut(s32 fileName) {
    char path[0x64];
    /* Load a transition-out clip: build "transout\<name>" (extension dropped) and hand the path to the transition loader. */
    buildPathInDir(sTransoutDir, fileName, path, 0x64);
    loadTransitionFile(path);
}
#pragma dont_inline reset
#pragma pop

#pragma scheduling invalid_target
/* Return whether the given UI group is visible in the active window (0 if there is none). */ extern "C" s32 UIIsGroupVisible(s32 groupId) {
    /* Return whether the given UI group is visible in the active window, or 0 if there is none. */
    s32 isVisible = 0;
    s32 window = getPrimaryUiGroup();
    if (window != 0)
        isVisible = ((s32 (*)(s32, s32))uiWindowIsGroupVisible)(window, groupId);
    else
        ((void (*)(const char *, ...))Abend_Panic)(lbl_8033D274);
    return isVisible;
}
#pragma scheduling on
extern "C" void updateWidgetBindings(void);
extern "C" void updateWidgetFadeTimersThunk(void);
#pragma scheduling invalid_target
/* UIHideGroup(groupId): hides one widget group of the currently active UI
 * window.  getPrimaryUiGroup is the active-window getter and uiWindowHideGroupThunk the
 * window's hide-group method (it sets the group's bit in the window's
 * hidden-group mask at +0x464 and starts a fade-out on every slot the group
 * is set in, UIWindow_FadeOutSlot).  The fade time is 0.0f, so the group vanishes at
 * once; with no active window the game prints the message below instead.
 * UIShowGroup (showActiveWindowGroup) is the way back. */
#pragma push
#pragma dont_inline on
/* Hide the active UI window group with a fade; panic if no window is active. */
extern "C" void hideActiveWindowGroup(s32 groupId) {
#define UIGetActiveWindow getPrimaryUiGroup
#define UIWindow_HideGroup uiWindowHideGroupThunk
#define UIPanic Abend_Panic
#define UIHideGroup_noWindowMsg lbl_8033D2A0
#define groupFadeTime lbl_80563434
    s32 activeWindow = UIGetActiveWindow();
    if (activeWindow != 0) {
        ((s32 (*)(s32, s32, float))UIWindow_HideGroup)(activeWindow, groupId, groupFadeTime);
    } else {
        ((s32 (*)(const char *, ...))UIPanic)(UIHideGroup_noWindowMsg);
    }
#undef groupFadeTime
#undef UIHideGroup_noWindowMsg
#undef UIPanic
#undef UIWindow_HideGroup
#undef UIGetActiveWindow
}
#pragma scheduling on
extern "C" s32 uiWindowShowGroup(s32, s32, float);
extern "C" char lbl_8033D2C0[];
/* UIShowGroup(groupId): shows one widget group of the currently active UI
 * window.  getPrimaryUiGroup is the active-window getter and uiWindowShowGroup the
 * window's show-group method (it clears the group's bit in the window's
 * hidden-group mask at +0x464 and starts a fade-in on every slot the group
 * is set in, UIWindow_FadeInSlot).  The fade time is 0.0f, so the group appears at
 * once; with no active window the game panics with the message below.
 * UIHideGroup (hideActiveWindowGroup) is the way back. */
/* Show one widget group of the active UI window (fade time 0), or panic if no window is active. */ extern "C" void showActiveWindowGroup(s32 groupId) {
#define UIGetActiveWindow getPrimaryUiGroup
#define UIWindow_ShowGroup uiWindowShowGroup
#define UIPanic Abend_Panic
#define UIShowGroup_noWindowMsg lbl_8033D2C0
#define groupFadeTime lbl_80563434
    s32 window = UIGetActiveWindow();
    if (window != 0) {
        ((s32 (*)(s32, s32, float))UIWindow_ShowGroup)(window, groupId, groupFadeTime);
    } else {
        ((s32 (*)(const char *, ...))UIPanic)(UIShowGroup_noWindowMsg);
    }
#undef groupFadeTime
#undef UIShowGroup_noWindowMsg
#undef UIPanic
#undef UIWindow_ShowGroup
#undef UIGetActiveWindow
}
#pragma pop

#pragma scheduling invalid_target
/* RealName: UIDisableGroup — disable a UI group on the active window, or warn if none is active. */
/* Disable a UI group on the active window, or panic if no window is active. */ extern "C" void disableActiveWindowGroup(s32 groupId) {
    s32 window = getPrimaryUiGroup();
    if (window != 0) {
        ((s32 (*)(s32, s32))uiWindowDisableGroup)(window, groupId);
    } else {
        ((s32 (*)(const char *, ...))Abend_Panic)(gNoActiveWindowMsg);
    }
}
#pragma scheduling on
extern "C" s32 uiWindowEnableGroup(s32);
extern "C" char sNoActiveWindowMsg[];
/* Enables a UI group on the active window, or panics if none is active. */ extern "C" void enableActiveWindowGroup(s32 group) {
    s32 window = getPrimaryUiGroup();
    if (window != 0) {
        ((s32 (*)(s32, s32))uiWindowEnableGroup)(window, group);
    } else {
        ((s32 (*)(const char *, ...))Abend_Panic)(sNoActiveWindowMsg);
    }
}

extern "C" void UIMoveGroup(s32 groupId, s32 deltaX, s32 deltaY) {
    /* Move the given child group of the active UI window by (deltaX, deltaY),
     * or report when no window is active. */
    s32 window = getPrimaryUiGroup();
    if (window != 0) {
        ((void (*)(s32, s32, s32, s32))uiWindowDispatchToGroup)(window, groupId, deltaX, deltaY);
    } else {
        ((s32 (*)(const char *, ...))Abend_Panic)(sUIMoveGroupNoActiveWindowMsg);
    }
}

/* Forward update-anime-context data to the active UI window, or panic if none is active. */
extern "C" void uiNodeSetContext(s32 updateId, s32 context) {
    s32 window = getPrimaryUiGroup();
    if (window != 0) {
        ((void (*)(s32, s32, s32))uiWindowSetNodeContext)(window, updateId, context);
    } else {
        ((s32 (*)(const char *, ...))Abend_Panic)(sNoActiveWindowMessage);
    }
}

#pragma dont_inline on
/* Set the active UI window's menu index, or report if no window is active. */ extern "C" void setActiveWindowMenuIndex(s32 menuIndex) {
    /* Set the active UI window's menu index, or report if no window is active. */
    s32 window = getPrimaryUiGroup();
    if (window != 0) {
        ((s32 (*)(s32, s32))setUiMenuIndex)(window, menuIndex);
    } else {
        ((s32 (*)(const char *, ...))Abend_Panic)(STR_UI_SET_MENU_INDEX);
    }
}
#pragma dont_inline reset

extern "C" s32 lbl_80490528[];
extern "C" s32 getPrimaryUiGroup(void);
extern "C" s32 findWindowMenuIndex(void);
extern "C" s32 Abend_Panic(const char *);
extern "C" char sNoActiveWindowText[];
#pragma dont_inline on
/* Return the active UI window's selected menu index; panic with sNoActiveWindowText when no window is active. */ extern "C" s32 getActiveWindowMenuIndex(void) {
    /* Return the active UI window's menu index, or 0 and log if no window is active. */
    if (getPrimaryUiGroup() != 0) {
        return findWindowMenuIndex();
    } else {
        ((s32 (*)(const char *, ...))Abend_Panic)(sNoActiveWindowText);
    }
    return 0;
}
#pragma dont_inline reset
#define DELTA_TIME sFrameDeltaTime  /* .sbss: clamped per-frame delta time, updated by updateFrameDeltaTime */
/* Return the current frame's delta time in seconds, as clamped by updateFrameDeltaTime. */
extern "C" f32 getFrameDeltaTime(void) {
    return sFrameDeltaTime;
}

#pragma use_lmw_stmw off
extern "C" void playUiSound(s32 groupIndex) {
    #pragma opt_common_subs off
    struct UiSoundGroup {
        s32 soundName;
        f32 baseScale;
        void *objects[4];
    };
    s32 slotIndex;
    struct UiSoundGroup *groups;
    s32 entryOffset;
    void *sound;
    f32 scaledVolume;
    /* Play the UI sound of group `groupIndex` if the sound manager is up:
     * advance the rotating emitter slot and give that slot's sound object the
     * group's scaled volume. */
    if (hasSoundManager() == 0)
        return;
    slotIndex = sUiSoundSlot + 1;
    sUiSoundSlot = slotIndex;
    if (slotIndex >= 4) {
        slotIndex = 0;
        sUiSoundSlot = 0;
    }
    entryOffset = groupIndex * 0x18;
    groups = (struct UiSoundGroup *)gUiSoundGroups;
    sound = groups[groupIndex].objects[slotIndex];
    if (sound == 0)
        return;
    scaledVolume = *(f32 *)((u8 *)groups + entryOffset + 4) * getEffectiveMasterVolume();
    if (scaledVolume != *(f32 *)((char *)sound + 8)) {
        *((u8 *)sound + 0x4D) = 1;
        *(f32 *)((char *)sound + 8) = scaledVolume;
    }
    *((u8 *)sound + 0x49) = 1;
    *((u8 *)sound + 0x4B) = 0;
    *((u8 *)sound + 0x4A) = 0;
}

#pragma push
#pragma dont_inline on
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma small_data on
extern "C" s32 runMessageDialogFlow(s32 arg0, s32 arg1, s32 arg2) {
    s32 stack[47];
    s32 *ctx, *values;
    s32 state, zero;
    s32 context0, context2, context3, context4;
    s32 value0, value1, value2, value3, value4;
    s32 labelD3F8, labelD404, labelB820, labelB824, labelB830, labelB860;

    stack[0] = 2;
    labelD3F8 = (s32)lbl_8033D3F8;
    state = getPrimaryUiGroup();
    if (state != 0) {
        hideActiveWindowGroup(0x1F);
    }

    values = lbl_80490510;
    value0 = values[0];
    value1 = values[1];
    value2 = values[2];
    value3 = values[3];
    value4 = values[4];
    ctx = lbl_802F9EB8;
    context0 = *ctx++;
    context2 = ctx[1];
    context3 = ctx[2];
    zero = 0;
    labelD404 = (s32)lbl_8033D404;
    context4 = ctx[3];
    labelB820 = (s32)&lbl_8055B820;
    labelB824 = (s32)&lbl_8055B824;
    labelB830 = (s32)&lbl_8055B830;
    labelB860 = (s32)&sEmptyItemLabel;

    stack[28] = labelD3F8;
    stack[6] = labelB820;
    stack[7] = 2;
    stack[8] = (s32)&stack[0];
    stack[10] = zero;
    stack[9] = zero;
    stack[11] = labelB820;
    stack[13] = zero;
    stack[17] = 6;
    stack[14] = -2;
    stack[12] = zero;
    stack[20] = 0x1B;
    stack[19] = -1;
    stack[22] = 6;
    stack[18] = zero;
    stack[15] = zero;
    stack[16] = labelB860;
    stack[21] = labelB860;
    stack[23] = zero;
    stack[24] = -2;
    stack[25] = 0xD;
    stack[27] = 3;
    stack[26] = labelD404;
    stack[29] = 4;
    stack[30] = zero;
    stack[31] = labelB824;
    stack[32] = 3;
    stack[33] = arg0;
    stack[34] = 0x20;
    stack[35] = zero;
    stack[37] = 3;
    stack[36] = labelB830;
    stack[38] = arg1;
    stack[39] = 4;
    stack[40] = zero;
    stack[41] = value0;
    stack[42] = value1;
    stack[43] = value2;
    stack[44] = value3;
    stack[45] = value4;
    stack[1] = context0;
    stack[4] = context3;
    stack[2] = (s32)&stack[6];
    stack[5] = context4;
    stack[3] = context2;
    if (arg2 == 0) {
        stack[3] = (s32)defaultResultCallback;
    }

    runDescriptorUiFlow(&stack[1], -0x3E7, -0x3E7, 1,
                context2, context0, value4, value3);
    if (state != 0) {
        showActiveWindowGroup(0x1F);
    }
}
#pragma small_data off
#pragma scheduling on
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma pop

#pragma use_lmw_stmw reset
/* Open a message dialog with the given title and body text via runMessageDialogFlow, using default options. */ extern "C" void openMessageDialog(s32 title, s32 message) {
    /* Open a message dialog with the given title and body text, using the default options. */
    ((s32 (*)(s32, s32, s32))runMessageDialogFlow)(title, message, 0);
}

#pragma push
#pragma use_lmw_stmw off
#pragma small_data on
extern "C" s32 lbl_802F9ECC[];
extern "C" char lbl_8033D420[];
extern "C" char lbl_8055B6A8;
extern "C" char lbl_8055B824;
extern "C" char lbl_8055B830;
extern "C" char lbl_8055B838;
extern "C" char lbl_8055B83C;
extern "C" s32 fn_80214FE0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    struct Header {
        s32 v[5];
    };
    struct DialogObj {
        void *vtable;
        s32 pad[4];
        s32 unk14;
        u8 flag;
        u8 pad19[3];
    };
    struct MenuEntry {
        void *label;
        s32 type;
        void *value;
        s32 flags;
        s32 id;
    };
    struct Menu {
        struct MenuEntry entries[6];
        struct Header footer;
    };
    struct DialogObj obj;
    struct Menu menu;
    struct Header header;
    s32 state;
    s32 result;

    state = getPrimaryUiGroup();
    if (state != 0) {
        hideActiveWindowGroup(0x1F);
    }

    obj.flag = (u8)arg3;
    {
        register void *sNo = &lbl_8055B83C;
        register void *sYes = &lbl_8055B838;
        register void *sMsg = &lbl_8055B830;
        register void *sTitle = &lbl_8055B824;
        register s32 cZero = 0;
        register s32 cFour = 4;
        register s32 cThree = 3;
        register s32 cNeg2 = -2;
        register s32 cNeg3 = -3;
        register s32 cSix = 6;
        register void *sEmpty = &sEmptyItemLabel;
        register s32 cKey = 0x1B;

        menu.entries[0].label = &lbl_8055B6A8;
        obj.vtable = lbl_8033D420;

        obj.unk14 = cZero;
        menu.entries[0].type = 5;
        menu.entries[0].value = &obj;
        menu.entries[0].flags = cZero;
        menu.entries[0].id = cZero;

        menu.entries[1].type = cThree;
        menu.entries[1].label = sTitle;
        menu.entries[1].value = (void *)arg0;
        menu.entries[1].flags = cFour;
        menu.entries[1].id = cZero;

        menu.entries[2].type = cThree;
        menu.entries[2].label = sMsg;
        menu.entries[2].value = (void *)arg1;
        menu.entries[2].flags = cFour;
        menu.entries[2].id = cZero;

        menu.entries[3].type = cZero;
        menu.entries[3].label = sYes;
        menu.entries[3].value = (void *)cZero;
        menu.entries[3].flags = cNeg2;
        menu.entries[3].id = cZero;

        menu.entries[4].label = sNo;
        menu.entries[4].type = cZero;
        menu.entries[4].value = (void *)cZero;
        menu.entries[4].flags = cNeg3;
        menu.entries[4].id = cZero;

        menu.entries[5].type = cSix;
        menu.entries[5].label = sEmpty;
        menu.entries[5].value = (void *)cZero;
        menu.entries[5].flags = cNeg3;
        menu.entries[5].id = cKey;
    }

    menu.footer.v[0] = lbl_80490510[0];
    menu.footer.v[1] = lbl_80490510[1];
    menu.footer.v[2] = lbl_80490510[2];
    menu.footer.v[3] = lbl_80490510[3];
    menu.footer.v[4] = lbl_80490510[4];
    header = *(struct Header *)lbl_802F9ECC;
    header.v[1] = (s32)&menu;
    header.v[2] = arg2;

    result = (((s32 (*)(s32 *, s32, s32, s32))runDescriptorUiFlow)(header.v, -999, -999, 1) + 2) == 0;
    if (state != 0) {
        showActiveWindowGroup(0x1F);
    }
    return result;
}
#pragma optimization on

/* CodeWarrior deleting-destructor helper: free the object with MemFree when
 * deleting (flag > 0), then return the object pointer. */
/* Deleting-destructor helper: free the object with MemFree when deleteFlag > 0, then return it. */ extern "C" s32 freeUiObjectWhenDeleting(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Deleting-destructor helper: free the object with MemFree when deleteFlag > 0, then return it. */ extern "C" s32 releaseUiObjectWhenDeleting(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

extern "C" s32 fn_80214FE0(s32, s32, s32, s32);
/* Show a Yes/No confirm box: hand the title and body message ids and a context
 * value to the message-box builder with its dialog flag fixed to 1. */
extern "C" void showConfirmBox(s32 titleMsg, s32 bodyMsg, s32 context) {
    fn_80214FE0(titleMsg, bodyMsg, context, 1);
}

/* Confirmation message box: shows heading/body message ids and returns the user's choice flag. */ extern "C" void showConfirmDialog(s32 headingMsg, s32 bodyMsg, s32 flag) {
    /* Show a confirmation message box with the given heading/body message ids. */
    fn_80214FE0(headingMsg, bodyMsg, 0, flag);
}

/* Return TRUE when the current layout name (lbl_8055B6B0) equals the "__OOPS_NO_LAST_LAYOUT__" sentinel, i.e. no last layout is recorded. */ extern "C" s32 isLastLayoutUnset(void) {
    /* Return TRUE when the stored last-layout name matches the current layout name (case-insensitive). */
    return stricmp((const char *)kNoLastLayoutSentinel, lbl_8055B6B0) == 0;
}

extern void *lbl_8055EF38;
#define gCurrentItemIndex lbl_8055EF38 // scratch item index handed to widget constructors
/* Returns the scratch item index (lbl_8055EF38) that widget constructors cache at field +0x23C; the global stays void* because MWCC rejects implicit pointer/int conversions at the scattered assignment sites. */ extern "C" void* getCurrentItemIndex(void) {
    /* Return the current item index that widget constructors copy into field +0x23C. */
    return gCurrentItemIndex;
}

extern u8 kNoLastLayoutSentinel[];
// Return the base of the layout string table; its first entry is the "__OOPS_NO_LAST_LAYOUT__" sentinel.
extern "C" void *getLastLayoutName(void) {
    return kNoLastLayoutSentinel;
}

/* gWidgetControlTable: 3 rows by 4 columns of widget control values in .bss,
 * indexed [row][column]; rows >= 3 fall back to row 1. */
#define gWidgetControlTable lbl_80490528

/* Look up a widget control value by column and row in the row-major table;
 * rows 3 and above fall back to row 1. */
/* Look up a widget control value by column and row in the row-major 4-column table; rows 3 and above fall back to row 1. */ extern "C" s32 getWidgetControlValue(s32 column, s32 row) {
    s32 *rowBase;
    if (row >= 3) {
        row = 1;
    }
    rowBase = gWidgetControlTable + (row * 4);
    return rowBase[column];
}

/* Derive four layout coordinates from a node's x, y and unsigned width: the base x,
 * x plus half the width (rounded toward zero), x plus the width minus 0x1A, and y plus 4. */
/* Compute a layout node's widget span: left x, centre x, right x (x + width - 0x1A) and y + 4. */ extern "C" void computeWidgetLayoutSpan(s32 *outX, s32 *outHalfX, s32 *outEndX, s32 *outY, s32 x, s32 y, u32 width) {
    *outX = x;
    *outEndX = x + width - 0x1A;
    *outHalfX = x + ((((s32)((u32)width >> 31)) + (s32)width) >> 1);
    *outY = y + 4;
}

#pragma dont_inline on
/* No-op hook in the sound result-callback path; kept out of line for callers such as defaultResultCallback. */
/* No-op hook in the sound result-callback path; kept out of line for callers such as defaultResultCallback. */ extern "C" void noopResultHook(void) {
}
#pragma dont_inline reset

extern "C" s32 baseWidgetOnMessage(void *, s32);
#pragma dont_inline on
extern "C" void noopResultHook(void);
#pragma dont_inline reset
extern "C" s32 defaultResultCallback(void) {
    /* Default result callback: invokes the no-op hook, then reports no result (0). */
    noopResultHook();
    return 0;
}
extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_802152F0(void *self, int shouldDelete) {
    /* Deleting destructor for nw4hbm::snd::MemorySoundArchive: run base destructor, optionally free storage. */
    if (self != 0) {
        destroyWidgetBase(self, 0);
        if (shouldDelete > 0) ((s32 (*)(void *))fn_80128668)(self);
    }
    return self;
}

extern "C" s32 __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_80215348(void *self, s32 shouldDelete) {
    /* nw4hbm::snd::MemorySoundArchive destructor variant: run base teardown, then
     * free the object when requested (shouldDelete > 0). */
    if (self != 0) {
        destroyWidgetBase(self, 0);
        if (shouldDelete > 0) {
            ((s32 (*)(void *))fn_80128668)(self);
        }
    }
    return (s32)self;
}

/* No-op slot in the nw4hbm::snd sound-archive group: does nothing when invoked. */ extern "C" void sndArchiveNoopHook(void) {
}

extern "C" s32 requestFade(s32);
extern "C" void destroyWidgetBase(void *, unsigned int);
/* Stub predicate in the nw4hbm::snd sound-archive group: always reports failure/zero. */ extern "C" s32 sndArchiveAlwaysZeroStub(void) {
    /* Stub predicate in the nw4hbm::snd sound-archive group: always reports failure/zero. */
    return 0;
}

extern "C" s32 confirmPendingPrompt(void *prompt, u32 expectedId) {
    /* Confirms a pending UI prompt by id: if the record's pending id (+0x244)
     * matches expectedId, run its confirm callback (+0x248) on the stored value
     * (+0x24C).  Unless the callback vetoes by returning 0, request a fade for
     * that value and report handled (1); a non-matching id reports 0. */
    s32 (*callback)(s32);
    if (expectedId == *(u16 *)((char *)prompt + 0x244)) {
        callback = *(s32 (**)(s32))((char *)prompt + 0x248);
        if (callback == 0 || callback(*(s32 *)((char *)prompt + 0x24C)) != 0) {
            requestFade(*(s32 *)((char *)prompt + 0x24C));
        }
        return 1;
    }
    return 0;
}

/* Default (empty) virtual hook in the VfWidget method group: does nothing, so a
 * subclass that doesn't override it simply gets no behaviour. */
/* Empty default virtual at sUiWidgetVtable slot 0x0C; subclasses that don't override it get no behaviour. */ extern "C" void vfWidgetEmptyVirtualStub0C(void) {

}

/* Default (empty) virtual hook in the VfWidget method group: does nothing, so a
 * subclass that doesn't override it simply gets no behaviour. */
/* No-op hook in the sound result-callback path; kept out of line for callers such as defaultResultCallback. */ extern "C" void vfWidgetDefaultVirtualStub(void) {

}

/* Base widget class (vtable sUiWidgetVtable) default for vtable slot 0x14, the
 * third virtual (VfObj::vf3) after the destructor and the empty slots at
 * 0x0C/0x10; the layout wrapper forwards its own slot 0x14 to the object held
 * at +0x244 (forwardWidgetValueSubscribe).  A widget that reads a live value overrides it to
 * subscribe to that value -- registerChoiceListEntry, registerSliderBarEntry, registerValueSliderEntry and
 * initWidgetNotifyWatch all register (group +0x2C, id) with insertSortedPair, cache the entry
 * and watch it through addWidgetNotifyData.  The base widget watches nothing, so the
 * default does nothing. */
/* Base widget class (vtable sUiWidgetVtable) slot 0x14 default for the value-subscribe hook: the base widget watches no live value, so it does nothing (value widgets override it). */ extern "C" void widgetDefaultValueSubscribeStub(void *widget) {

}

/* Base widget class (vtable sUiWidgetVtable) default for vtable slot 0x28, the
 * widget's draw method (VfObj::vf8; the layout wrapper forwards its own slot
 * 0x28 to the widget held at +0x244 -- forwardWidgetVf8).  Derived widgets override
 * it to draw their content: drawWidgetText draws a text line through drawTextIntArgs,
 * drawBoxViaCallback hands the box to a callback, and the option widget's drawOptionBlinkerArrows
 * chains to drawWidgetText before drawing its blinker arrows.  The base widget has
 * nothing of its own to draw, so the default does nothing. */
/* Base sUiWidgetVtable draw method (slot 0x28); empty default, derived widgets override. */ extern "C" void uiWidgetDrawStub(void *widget) {

}

/* Empty default of the base widget class (vtable sUiWidgetVtable) at vtable slot
 * 0x30, between the draw slot 0x28 and the pair at 0x34/0x38 that set and clear
 * the widget's flag byte at +0x19.  The layout wrapper forwards its own slot
 * 0x30 to the object at +0x244 (forwardWidgetHook0x2C), but no widget class gives this
 * hook a body: sMenuTextWidgetVtable, lbl_8033F4B8, lbl_8033F768, derivedWidgetVtable,
 * lbl_8033EBA0, lbl_8033ED44 and lbl_8033EF68 all still point here, so the
 * default is to do nothing. */
/* Empty default for base widget vtable slot 0x30 (between the draw slot 0x28 and the flag setters at 0x34/0x38); no widget class overrides it. */ extern "C" void uiWidgetSlot30Stub(void *widget) {

}

/* Set this VfWidget's flag byte at +0x19 and, when its layout option (+0x1A) is set, mark it dirty (+0x234) so it gets redrawn. */ extern "C" void markVfWidgetVisible(void *widget) {
    /* Set this VfWidget's flag byte at +0x19 and, when its layout option
     * (+0x1A) is set, mark it dirty (+0x234) so it gets redrawn. */
    *(u8 *)((char *)widget + 0x19) = 1;
    if (*(u8 *)((char *)widget + 0x1A) != 0) {
        *(u8 *)((char *)widget + 0x234) = 1;
    }
}

extern "C" void VfWidget_clearFlagAndMarkDirty(void *widget) {
    // Clear this VfWidget's flag byte at +0x19 and, when its layout option
    // (+0x1A) is set, mark it dirty (+0x234) so it gets redrawn.
    *(u8 *)((char *)widget + 0x19) = 0;
    if (*(u8 *)((char *)widget + 0x1A) != 0) {
        *(u8 *)((char *)widget + 0x234) = 1;
    }
}

/* Base widget class (vtable sUiWidgetVtable) default for vtable slot 0x3C: the
 * "the pointer was pressed on me at (x, y)" hook, just after the pair that set
 * and clear the flag byte at +0x19.  The base widget ignores the press.
 * Widgets that react to it override it: the slider's updateSliderFromPoint drags the
 * value driven through +0x248 to wherever x falls along the track (restoring
 * the saved value when the point is outside the box grown by 32 pixels), and
 * widgetPressMarkBusyAndUpdate raises its busy flag at +0x254 before running the widget's
 * update virtual at slot 0x84. */
/* Base widget class (vtable sUiWidgetVtable) slot 0x3C default for the "pointer pressed on me at (x, y)" hook; the base widget ignores it (sliders and busy-marking widgets override it). */ extern "C" void widgetDefaultPointerPressedStub(void *widget, s32 x, s32 y) {

}

/* Base widget class (vtable sUiWidgetVtable) default for vtable slot 0x40 (vf14):
 * the "the pointer was released on me" hook, right after the press hook at
 * slot 0x3C.  The base widget ignores the release.  Widgets that track a press
 * override it to finish theirs, each clearing the flag its slot-0x3C press
 * handler raised: the slider's handleSliderRelease runs its update virtual (slot 0x4C)
 * and clears its pending flag at +0x244, and releaseWidgetPress runs its update
 * (slot 0x84), clears its busy flag at +0x254 and notifies the value through
 * its callback at +0x258.  The layout wrapper forwards its own slot 0x48 to
 * the widget held at +0x244 (forwardWidgetRelease). */
/* Base sUiWidgetVtable release hook (slot 0x40); empty default, press-tracking widgets override. */ extern "C" void uiWidgetReleaseStub(void *widget) {

}

/* Empty default of the base widget class (vtable sUiWidgetVtable) at vtable slot
 * 0x44 (VfObj::vf15): the base widget's no-op enable hook, dispatched by the
 * layout wrapper's enable forwarder (widgetWrapperEnable, which sets the +0x18 flag) on
 * the wrapped widget.  A subclass that wants behaviour on enable overrides it;
 * the base widget has nothing to do, so the default does nothing. */
/* Base sUiWidgetVtable enable hook (slot 0x44); empty default, subclasses override. */ extern "C" void uiWidgetEnableStub(void) {

}

/* Base widget class (vtable sUiWidgetVtable) default for vtable slot 0x48 (vf16):
 * the "you have just been turned off" notice, paired with slot 0x44 (vf15) on
 * the way in.  The layout wrapper dispatches it when disabling the widget held
 * at +0x244: its slot 0x5C handler widgetWrapperDisable clears that widget's enable
 * flag at +0x18 and then calls its slot 0x48.  No widget class gives this hook
 * a body -- sMenuTextWidgetVtable, lbl_8033F4B8, lbl_8033F768, derivedWidgetVtable,
 * lbl_8033EBA0, lbl_8033ED44, lbl_8033EF68 and lbl_8033ECB8 all still point
 * here -- so the default is to do nothing. */
/* Empty default for base widget vtable slot 0x48 (vf16), the just-turned-off notice widgetWrapperDisable makes after clearing the enable flag at +0x18; no widget class overrides it. */ extern "C" void uiWidgetSlot48Stub(void *widget) {

}

/* Base widget class (vtable sUiWidgetVtable) default for vtable slot 0x4C (vf17):
 * the widget's update handler, run right after its switch-on flag at +0x244 is
 * set (enableWidgetAndRunUpdate raises the flag and dispatches it; the layout wrapper's
 * slot 0x34 handler widgetWrapperPress sets its own flags and forwards the call to
 * the widget at +0x244).  The slider overrides it as VfWidget_runPendingUpdate, which re-runs
 * its press handler vf13 while that flag is set, and its release handler
 * handleSliderRelease runs this update before clearing the flag.  The base widget has
 * nothing to refresh, so the default does nothing. */
/* Base widget class (vtable sUiWidgetVtable) slot 0x4C default update handler, dispatched once the widget's switch-on flag at +0x244 is set; the base widget has nothing to refresh. */ extern "C" void widgetDefaultUpdateStub(void *widget) {

}

/* Raise the widget's enable flag at +0x18 (clear twin: clearWidgetEnabledFlag). */ extern "C" void setWidgetEnabledFlag(void* widget) {
    /* Enable this VfWidget by setting its flag byte at +0x18 (paired with
     * clearWidgetEnabledFlag, which clears the same flag to disable it). */
    *(u8*)((char*)widget + 0x18) = 1;
}

/* Disable the widget: clear its enable flag at +0x18 (the clear twin of setWidgetEnabledFlag). */
/* Disable the widget by clearing its enable flag at +0x18 (clear twin of setWidgetEnabledFlag). */ extern "C" void clearWidgetEnabledFlag(void* widget) {
    *(u8*)((char*)widget + 0x18) = 0;
}

/* Default widget hook: reports a zero result (subclasses may override it). */
/* Default widget hook: reports a zero result (subclasses may override it). */ extern "C" s32 defaultWidgetZeroQuery(void) {
    return 0;
}

/* Default no-argument virtual hook that reports a zero result; it sits beside
 * defaultWidgetZeroQuery (the widget classes' zero-returning vtable default),
 * and subclasses may override it. */
extern "C" s32 defaultZeroResultHook(void) {
    return 0;
}

extern "C" void markVfWidgetDirtyIfLayoutOption(void *widget) {
    struct VfWidget {
        u8 pad[0x1A];
        u8 layoutOption;              /* +0x1A */
        u8 pad2[0x234 - 0x1B];
        u8 dirty;                     /* +0x234 */
    };
    VfWidget *w = (VfWidget *)widget;
    /* Mark this VfWidget dirty (+0x234) when its layout option (+0x1A) is set. */
    if (w->layoutOption != 0) {
        w->dirty = 1;
    }
}

// Default VfWidget hook: reports 1 (true); subclasses may override it.
/* Default VfWidget vtable hook: always reports true (1); subclasses may override it. */ extern "C" u32 alwaysTrueWidgetHook(void) { return 1; }

/* Deleting-destructor helper: free the object with MemFree when deleteFlag > 0, then return it. */ extern "C" s32 deleteUiRecordWhenDeleting(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Empty no-op: a default callback/virtual slot with no behaviour. */
/* Empty no-op: default callback/virtual slot with no behaviour. */ extern "C" void uiWidgetNoopHook(void) {

}

#pragma push
#pragma scheduling 603
/* Draw a text line through drawTextIntArgs using the record's style id (+8) and text handle (+4), at (x, y) with the given width/height, char index, zero depth and full scale. */ extern "C" void drawRecordText(void *record, s32 x, s32 y, s32 unused, s32 width, s32 height, s32 charIndex)
{
  drawTextIntArgs(*((s32 *) (((u8 *) record) + 8)), x, y, 0, width, height, *((s32 *) (((u8 *) record) + 4)), charIndex, 0, 1.0f);
}
#pragma pop
/* Widget hook: report where this widget's text (+4) lies on screen by asking screenToViewportRect for its rect with the widget's style (+8) at (screenX, screenY), returning the four edges. */ extern "C" void getWidgetTextScreenRect(void *widget, s32 screenX, s32 screenY, s32 outLeft, s32 outTop, s32 outRight, s32 outBottom) {
    /* Forward screen-space query args using the two context handles stored at +4 and +8. */
    screenToViewportRect(*(s32 *)((char *)widget + 8), *(s32 *)((char *)widget + 4), screenX, screenY, outLeft, outTop, outRight, outBottom);
}

/* Fixed value 4 returned by this class's no-argument virtual getter. */
/* No-argument virtual getter returning the constant 4; owning class/vtable slot not identified in the image. */ extern "C" s32 virtualQueryReturns4(void) {
    return 4;
}

extern "C" void releaseStamp(void*);
extern "C" int lbl_8033D528[];
/* Destroys a CollisionSpace instance: installs this class's vtable, releases the
 * owned subobject at offset 4, and conditionally frees the storage. */
extern "C" void* __dt__14CollisionSpaceFv_802155B4(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = &lbl_8033D528;
        releaseStamp(((void**)arg0)[1]);
        if (arg1 > 0) {
            ((s32 (*)(void*))fn_80128668)(arg0);
        }
    }
    return arg0;
}

extern "C" s32 gameStrrchr(const char *, s32);
extern "C" s32 boundedSprintf(void *, s32, const char *, s32, s32, const char *);
extern "C" unsigned long strlen(const char *);
extern "C" s32 stampGetFrameCount(s32);
extern "C" s32 gxCanvasDrawStamp(s32, s32, s32, s32, s32);
/* Wraps a modulo by the count from stampGetFrameCount(self+4) and forwards (arg1,arg2,rem,0) to gxCanvasDrawStamp. */
/* Draw one frame of a STMP stamp at (x, y), wrapping the frame index by the stamp's frame count. */ extern "C" void drawStampFrameAt(void *stamp, s32 x, s32 y, s32 frame) {
    s32 rem = frame % stampGetFrameCount(*(s32 *)((char *)stamp + 4));
    gxCanvasDrawStamp(*(s32 *)((char *)stamp + 4), x, y, rem, 0);
}

extern "C" void stampGetOffsets(s32, s32 *, s32 *);
extern "C" s32 stampGetWidth(s32);
extern "C" s32 stampGetHeight(s32);
#pragma use_lmw_stmw off
extern "C" void getStampLocalRect(void *self, s32 x, s32 y,
                            s32 *outLeft, s32 *outTop, s32 *outRight, s32 *outBottom,
                            s32 unused) {
    /* Compute a local-space rect for the stamp at self+4 from point (x,y): get
     * its draw origin, output left/top relative to it in outLeft/outTop, and
     * right/bottom in outRight/outBottom by adding the stamp's width/height. */
    s32 originX = 0;
    s32 originY = 0;

    stampGetOffsets(*(s32 *)((u8 *)self + 4), &originX, &originY);
    *outLeft = x - originX;
    *outTop = y - originY;
    *outRight = *outLeft + stampGetWidth(*(s32 *)((u8 *)self + 4));
    *outBottom = *outTop + stampGetHeight(*(s32 *)((u8 *)self + 4));
}
#pragma use_lmw_stmw reset
typedef struct CanvasHandleObj {
    void *vtable;
    s32 canvas;
} CanvasHandleObj;
/* Returns the frame count of the canvas/stamp handle held at +4 of the object, the modulo used when cycling frames. */ extern "C" s32 getCanvasHandleFrameCount(void *obj) {
    /* Return the tile/cell count of the canvas handle held in this object's owned handle (+4). */
    return stampGetFrameCount(((CanvasHandleObj *)obj)->canvas);
}

  void releaseResourceHandleRef(int);
  s32 fn_80128668(void *);
extern "C" void gxCanvasAlphaBlitWhole(void *, s32, s32);
void stampGetOffsets(int, int *, int *);
int stampGetWidth(int);
int stampGetHeight(int);
extern "C" char lbl_8033D504[];
extern "C" s32 releaseResourceHandleRef(s32);
/* Deleting destructor for a CanvasImage (makeImageFromPath's .cvs objects):
 * reinstall the class vtable lbl_8033D504, release the loaded canvas handle
 * at +4 via releaseResource, and free the object when deleteFlag is positive. */
extern "C" void *destroyCanvasImage(void *object, s32 deleteFlag) {
    s32 canvasHandle;
    if (object != 0) {
        canvasHandle = *(s32 *)((char *)object + 4);
        *(char **)object = lbl_8033D504;
        if (canvasHandle != 0) releaseResourceHandleRef(canvasHandle);
        if (deleteFlag > 0) ((s32 (*)(void *))fn_80128668)(object);
    }
    return object;
}

/* Grid layout: if a draw callback is set, blit item `index` at (x, y - rowStep * (index % columns)). */ extern "C" void drawGridItem(void *layout, s32 x, s32 y, u32 index) {
    /* Grid layout: if a draw callback is set, draw item `index` at (x, y - rowStep * (index % columns)). */
    u32 columns = *(u32 *)((u8 *)layout + 0xC);
    s32 drawCallback = *(s32 *)((u8 *)layout + 4);
    u32 column = index % columns;
    if (drawCallback != 0) {
        gxCanvasAlphaBlitWhole((void *)drawCallback, x, y - *(s32 *)((u8 *)layout + 8) * column);
    }
}

/* Write the child's position outputs: raw (x,y), plus x shifted by the parent pane's +8 offset and y shifted by this pane's +8 offset. */ extern "C" void resolvePaneChildPosition(void *pane, s32 x, s32 y, s32 *outX, s32 *outY, s32 *outXPlusParent, s32 *outYPlusOffset) {
    /* Copy (x,y) to the first two outputs; add the parent's +8 field to x and this object's +8 field to y for the last two. */
    s32 parentOffset;
    void *parent;

    *outX = x;
    *outY = y;
    parent = *(void **)((u8 *)pane + 4);
    if (parent != 0) {
        parentOffset = *(s32 *)((u8 *)parent + 8);
    } else {
        parentOffset = 0;
    }
    *outXPlusParent = *outX + parentOffset;
    *outYPlusOffset = *outY + *(s32 *)((u8 *)pane + 8);
}

/* Returns the 32-bit field at offset 0xC of obj (e.g. a layout pane's parent pointer). */ extern "C" s32 getLayoutPaneParentFieldC(void *obj) {
    // Returns the 32-bit field at offset 0xC of obj (e.g. a layout pane's parent pointer).
    return ((s32 *)obj)[0xC / 4];
}

/* Empty no-op: a default callback/virtual slot with no behaviour. */ extern "C" void doNothingNoOpCallback(void) {
    /* Empty no-op: a default callback/virtual slot with no behaviour. */
}

/* Thunk that forwards args 1-3 and 6 to virtual slot 2 of self, dropping args 4 and 5. */ extern "C" void forwardArgsToVirtualSlot2(void *self, void *a1, void *a2, void *a3, void *unused1, void *unused2, void *a6) {
    /* Forward to virtual slot 2 of self, passing args 1-3 and 6 (args 4 and 5 are ignored). */
    struct Obj {
        virtual void v0();
        virtual void v1();
        virtual void v2(void *, void *, void *, void *);
    };
    ((Obj *)self)->v2(a1, a2, a3, a6);
}

/* Return 1 if the point (x,y) lies inside the widget's bounds [left,right) x [top,bottom), queried through its virtual bounds method. */ extern "C" s32 isPointInBounds(void *self, s32 boundsArg0, s32 boundsArg1, s32 x, s32 y) {
    /* Query bounds via virtual call and return 1 if (x,y) is inside [left,right) x [top,bottom). */
    struct Local {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void call(s32, s32, s32*, s32*, s32*, s32*);
    };
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    s32 inside;
    ((Local*)self)->call(boundsArg0, boundsArg1, &left, &top, &right, &bottom);
    inside = 0;
    if (x >= left && x < right && y >= top && y < bottom)
        inside = 1;
    return inside;
}

/* Widget-wrapper vtable slot 0x0C: forward to the wrapped widget at +0x244 (an empty default hook in every widget class). */ extern "C" void widgetWrapperForwardSlot0x0C(void *wrapper) {
    /* Forward vf1() (vtable slot 0x0C) to the widget held at +0x244 of the wrapper. */
    VfObj *widget = *(VfObj **)((char *)wrapper + 0x244);
    widget->vf1();
}

class Vf4Obj {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};

/* Widget-wrapper forwarder: calls the wrapped widget's vtable slot 0x10 hook (an empty hook slot in the base widget class). */ extern "C" void forwardWidgetHook0x10(void *wrapper) {
    /* Forward vf2() (vtable slot 0x10) to the widget held at +0x244 of the wrapper. */
    Vf4Obj *widget = *(Vf4Obj **)((char *)wrapper + 0x244);
    widget->vf2();
}

/* Forward the value-subscribe hook (vf3, slot 0x14) to the widget held at +0x244 of the wrapper. */ extern "C" void forwardWidgetValueSubscribe(void *wrapper) {
    /* Forward vf3() to the widget (VfObj) held at +0x244 of the wrapper. */
    VfObj *widget = *(VfObj **)((char *)wrapper + 0x244);
    widget->vf3();
}

/* Refresh the wrapper's tracked widget slots, then call vf5 on its widget at +0x244. */ extern "C" void updateBindingsAndNotifyWidget(void *wrapper) {
    /* Refresh the wrapper's tracked widget slots, then call vf5 on its widget at +0x244. */
    updateWidgetBindings();
    ((VfObj *)*(void **)((char *)wrapper + 0x244))->vf5();
}

/* Widget-wrapper virtual: advance the shared widget fade timers, then forward vf6 (slot 0x20) to the widget held at +0x244 of the wrapper. */ extern "C" void tickWidgetFadeTimersAndUpdate(void *self) {
    /* Tick the shared widget state, then forward vf6 to the widget held at +0x244 of the wrapper. */
    updateWidgetFadeTimersThunk();
    ((VfObj *)*(void **)((char *)self + 0x244))->vf6();
}

/* Forward vf10 (vtable slot 0x28) to the widget held at +0x244 of the wrapper. */
/* Forwards the wrapper's vtable slot 0x28 (vf10) to the widget held at +0x244. */ extern "C" void forwardWidgetVf10(void *wrapper) {
    ((VfObj *)*(void **)((char *)wrapper + 0x244))->vf10();
}

/* Forwards vf11 to the widget (VfObj) stored at +0x244 of the wrapper. */
/* Forward vf11 (slot 0x34, the wrapped widget's show hook) to the widget held at +0x244 of the wrapper. */ extern "C" void forwardWidgetShow(void *wrapper) {
    VfObj *widget = *(VfObj **)((char *)wrapper + 0x244);
    widget->vf11();
}

/* Forward vf13 (vtable slot 0x3C) to the widget held at +0x244 of the wrapper. */
/* Widget-wrapper forwarder: calls the wrapped widget's vtable slot 0x3C hook (vf13). */ extern "C" void forwardWidgetHook0x3C(void *wrapper) {
    ((VfObj *)*(void **)((char *)wrapper + 0x244))->vf13();
}

// Forward vf14() to the VfObj subobject stored at offset 0x244 of the given container.
/* Widget-wrapper forwarder: runs the wrapped widget's slot 0x40 (vf14) pointer-release hook. */ extern "C" void forwardWidgetRelease(void *widget) {
    ((VfObj *)*(void **)((char *)widget + 0x244))->vf14();
}

/* Widget-wrapper forwarder: calls the wrapped widget's vtable slot 0x54 hook (vf19). */ extern "C" void forwardWidgetHook0x54(void *wrapper) {
    /* Forward vf19 (vtable slot 0x54) to the widget held at +0x244 of the wrapper. */
    VfObj *widget = *(VfObj **)((char *)wrapper + 0x244);
    widget->vf19();
}

/* Widget-wrapper forwarder: calls the wrapped widget's vtable slot 0x18 hook (vf4). */ extern "C" void forwardWidgetHook0x18(void *wrapper) {
    /* Forward vf4 (vtable slot 0x18) to the widget held at +0x244 of the wrapper. */
    VfObj *widget = *(VfObj **)((char *)wrapper + 0x244);
    widget->vf4();
}

/* Forwards the wrapper's vtable slot 0x38 (vf12) to the widget held at +0x244. */ extern "C" void forwardWidgetVf12(void *wrapper) {
    /* Forward vf12 (vtable slot 0x38) to the widget held at +0x244 of the wrapper. */
    VfObj *widget = *(VfObj **)((char *)wrapper + 0x244);
    widget->vf12();
}

/* Raises the layout wrapper's enable flag (+0x18) and dispatches the wrapped widget's vf15 enable hook. */ extern "C" void widgetWrapperEnable(void *wrapper) {
    /* Widget wrapper: set the +0x18 flag (enable the widget) and dispatch
     * vf15 (vtable slot 0x44) on the widget held at +0x244. */
    *(u8 *)((u8 *)wrapper + 0x18) = 1;
    ((VfObj *)*(void **)((u8 *)wrapper + 0x244))->vf15();
}

/* Clears the layout wrapper's enable flag (+0x18) and dispatches the wrapped widget's vf16 disable hook. */ extern "C" void widgetWrapperDisable(void *wrapper) {
    *(u8 *)((u8 *)wrapper + 0x18) = 0;
    ((VfObj *)*(void **)((u8 *)wrapper + 0x244))->vf16();
}

/* Widget-wrapper press hook (vtable slot 0x3C): raise the pressed flag (+0x19), mark the widget dirty (+0x234) when the layout option at +0x1A is set, then run the wrapped widget's update virtual (vf17). */ extern "C" void widgetWrapperPress(void *wrapper) {
    /* Widget wrapper: set the +0x19 flag and, when the +0x1A option is set,
     * flag +0x234, then dispatch vf17 (vtable slot 0x4C) on the widget at +0x244. */
    register u32 pressedFlag = 1;
    *(u8 *)((u8 *)wrapper + 0x19) = pressedFlag;
    if (*(u8 *)((u8 *)wrapper + 0x1A)) {
        *(u8 *)((u8 *)wrapper + 0x234) = pressedFlag;
    }
    ((VfObj *)*(void **)((u8 *)wrapper + 0x244))->vf17();
}

#pragma dont_inline on
#pragma dont_inline reset
extern "C" s32 widgetWrapperOnMessage(void *, s32);
#pragma scheduling invalid_target
extern "C" s32 widgetWrapperRelease(void *arg0, s32 arg1) {
    /* Widget-wrapper release hook: clear the pressed flag (+0x19), mark the widget
       dirty when its layout option (+0x1A) is set, then forward vf18 (vtable slot
       0x50) to the wrapped widget at +0x244 and return its status. */
    u8 *wrapper = (u8 *)arg0;
    wrapper[0x19] = 0;
    if (wrapper[0x1A] != 0) {
        wrapper[0x234] = 1;
    }
    return ((VfObj *)*(void **)(wrapper + 0x244))->vf18();
}
#pragma scheduling on
/* Vtable slot 0x64 of the widget wrapper (vtable lbl_8033D480): forward the
 * call to the wrapped widget at +0x244 through its vtable slot 0x58, and report
 * 1 when that answers nonzero; otherwise fall back on the base handler
 * baseWidgetOnMessage, which answers 0. */
/* Widget-wrapper vtable slot 0x64: forward the message to the wrapped widget at +0x244 (vtable slot 0x58) and return 1 if it handles it, else fall back on baseWidgetOnMessage. */ extern "C" s32 widgetWrapperOnMessage(void *wrapper, s32 message) {
    VfObj *widget = *(VfObj **)((u8 *)wrapper + 0x244);
    if (widget->vf20() != 0) return 1;
    return baseWidgetOnMessage(wrapper, message);
}

/* Forward to the wrapped widget at +0x244 and invoke its vtable slot 0x5C (vf21). */
/* Call the wrapped widget at +0x244's disable hook (vf21), which clears its enable flag. */ extern "C" void disableWrappedWidget(void *wrapper) {
    VfObj *widget = *(VfObj **)((char *)wrapper + 0x244);
    widget->vf21();
}

/* Forward vf7 (slot 0x24, the wrapped widget's pre-draw hook) to the widget held at +0x244 of the wrapper. */ extern "C" void forwardWidgetPreDraw(void *wrapper) {
    /* Forward vf7() to the widget (VfObj) held at +0x244 of the wrapper. */
    VfObj *widget = *(VfObj **)((char *)wrapper + 0x244);
    widget->vf7();
}

/* Forwards the wrapper's vf8() virtual call to the widget wrapped at +0x244. */ extern "C" void forwardWidgetVf8(void *wrapper) {
    /* Forward the vf8() virtual call to the widget wrapped at +0x244. */
    VfObj *widget = *(VfObj **)((char *)wrapper + 0x244);
    widget->vf8();
}

/* Forwards the vf9() virtual call (vtable slot 0x2C) to the widget wrapped at +0x244. */ extern "C" void forwardWidgetHook0x2C(void *wrapper) {
    /* Forward the vf9() virtual call to the widget wrapped at +0x244. */
    VfObj *widget = *(VfObj **)((char *)wrapper + 0x244);
    widget->vf9();
}

extern "C" void moveWidgetTo(void);
/* Vtable slot 0x1C of the widget wrapper (vtable lbl_8033D480): move to
 * (left, top).  The call below is the widget code's own move; the wrapper's
 * arguments are already in r3-r5, so it moves the wrapper and recomputes its
 * right and bottom edges.  The wrapper then hands the new position to the
 * widget it wraps at +0x244, which keeps its own left and top. */
/* Widget-wrapper vtable slot 0x1C move: move the wrapper to (left, top) and update the wrapped widget's left/top. */ extern "C" void widgetWrapperMoveTo(void *wrapper, s32 left, s32 top) {
#define Widget_move moveWidgetTo /* move(widget, left, top) in text_80218E98.cpp */
    Widget_move();
    ((WidgetRect *)*(void **)((char *)wrapper + 0x244))->left = left;
    ((WidgetRect *)*(void **)((char *)wrapper + 0x244))->top = top;
#undef Widget_move
}

/* Widget-wrapper vtable method at slot 0x18: default implementation returns -1 as an invalid/empty sentinel. */
/* Widget-wrapper vtable method at slot 0x18: default implementation returns -1 as an invalid/empty sentinel. */ extern "C" s32 widgetWrapperDefaultInvalidSentinel(void) {
    return -1;
}

/* Vtable slot 0x2C of the widget wrapper (vtable lbl_8033D480): empty default
 * handler.  Unlike the neighbouring slots 0x24/0x28/0x30 it forwards nothing to
 * the widget wrapped at +0x244. */
/* Empty default for widget wrapper vtable slot 0x2C (lbl_8033D480); unlike neighbouring slots 0x24/0x28/0x30 it forwards nothing to the wrapped widget at +0x244. */ extern "C" void widgetWrapperSlot2CStub(void) {

}

/* Empty default of the base widget class (vtable sUiWidgetVtable) at slot 0x50 (vf18), between the update hook at 0x4C and the enable-flag setter at 0x58. */ extern "C" void uiWidgetSlot50Stub(void) {
    /* Empty no-op: a default widget-wrapper vtable method with no behaviour. */
}

/* Empty no-op: a default widget-wrapper vtable method with no behaviour. */
/* Empty no-op: default widget-wrapper vtable method with no behaviour. */ extern "C" void uiWidgetWrapperNoopMethod(void) {

}

/* Default widget-wrapper vtable method: returns 0 (false / no-error), the zero counterpart to widgetWrapperDefaultInvalidSentinel's -1 sentinel. */
/* Default widget-wrapper vtable method: returns 0 (false / no-error), the zero counterpart to widgetWrapperDefaultInvalidSentinel's -1 sentinel. */ extern "C" s32 widgetWrapperDefaultZeroResult(void) {
    return 0;
}

extern "C" void setActiveWindowMenuIndex(s32);
extern "C" void updateUiAnimationClock(s32);
/* Hit test: 1 when (x, y) is inside the widget rectangle (left/top edges in, right/bottom out). */ extern "C" s32 isPointInWidgetRect(WidgetRect *rect, s32 x, s32 y) {
    /* Hit test: answers 1 when the point (x, y) falls inside this widget's
     * rectangle.  The left and top edges belong to the rectangle, the right
     * and bottom ones do not. */
    s32 inside;

    inside = 0;
    if (x >= rect->left && x < rect->right && y >= rect->top && y < rect->bottom) {
        inside = 1;
    }
    return inside;
}

/* Returns the width (right minus left) of a widget's rectangle. */
/* Returns the width (right minus left) of a widget's rectangle. */ extern "C" s32 getWidgetRectWidth(void *widget) {
    WidgetRect *rect = (WidgetRect *)widget;
    return rect->right - rect->left;
}

/* Set the active window's menu index from this widget's flag at +0x18: 1 when the flag is clear, 0 when set. */
/* Set the active window's menu index from this widget's flag at +0x18: 1 when the flag is clear, 0 when set. */ extern "C" void setMenuIndexFromWidgetFlag(void *widget) {
    setActiveWindowMenuIndex(*(u8 *)((char *)widget + 0x18) == 0);
}

/* Widget menu command handler: 0x125/0x127 switch the active window's menu index and reset the UI animation clock; 0x126/0x128 are no-ops; returns 1 if handled. */ extern "C" s32 handleWindowMenuCommand(s32 unused, s32 command) {
    /* Handle menu/UI command codes 0x125-0x128; returns 1 if handled, 0 otherwise. */
    switch (command) {
    case 0x125:
        setActiveWindowMenuIndex(0);
        updateUiAnimationClock(0);
        goto done;
    case 0x127:
        setActiveWindowMenuIndex(1);
        updateUiAnimationClock(0);
        goto done;
    case 0x126:
    case 0x128:
        goto done;
    default:
        return 0;
    }
done:
    return 1;
}

/* Empty no-op: a default widget-wrapper vtable method with no behaviour. */ extern "C" void emptyWidgetVtableMethod(void) {
    /* Empty no-op: a default widget-wrapper vtable method with no behaviour. */
}

/* Empty no-op: second default slot of the widget-wrapper vtable, no behaviour. */ extern "C" void emptyWidgetVtableMethod2(void) {
}

/* Widget-wrapper vtable slot: forwards to markChildWidgetDirty so the wrapped child widget is flagged for redraw. */ extern "C" void widgetWrapperMarkChildDirty(void) {
	/* Widget-wrapper vtable method: forward to the helper that marks the wrapped VfWidget dirty. */
	markChildWidgetDirty();
}

/* Empty no-op: a default widget-wrapper vtable method with no behaviour. */ extern "C" void uiWidgetWrapperEmptyMethod(void) {
    /* Empty no-op: a default widget-wrapper vtable method with no behaviour. */
}

/* Empty no-op at vtable slot 0x20 of the confirmation-dialog vtable lbl_8033D420 (the DialogObj built by fn_80214FE0); this slot has no behaviour in this build. */ extern "C" void uiDialogSlot20Stub(void) {
    /* Empty no-op: a default widget-wrapper vtable method with no behaviour. */
}

/* Unoverridden default at vtable slot 0x24 of the timed UI-group controller family (base vtable sEmptyWidgetVtable, instances sTimedUiGroupVtable and lbl_803489C0); does nothing. */ extern "C" void timedUiGroupSlot24Stub(void) {
    /* Empty no-op: a default widget-wrapper vtable method with no behaviour. */
}

/* Empty no-op: a default widget-wrapper vtable method with no behaviour. */ extern "C" void emptyWidgetWrapperDefaultMethod(void) {
    /* Empty no-op: a default widget-wrapper vtable method with no behaviour. */
}

/* Empty no-op at vtable slot 0x2C of the confirmation-dialog vtable lbl_8033D420 (the DialogObj built by fn_80214FE0); this slot has no behaviour in this build. */ extern "C" void uiDialogSlot2CStub(void) {
    /* Empty no-op: a default widget-wrapper vtable method with no behaviour. */
}

/* Empty no-op: a default widget-wrapper vtable method with no behaviour. */ extern "C" void emptyWidgetWrapperSlotMethod(void) {
    /* Empty no-op: a default widget-wrapper vtable method with no behaviour. */
}

/* Unoverridden default at vtable slot 0x38 of the timed UI-group controller family (base vtable sEmptyWidgetVtable); does nothing. */ extern "C" void timedUiGroupSlot38Stub(void) {
}

/* Empty default hook at vtable slot 0x3C of the UI-group timeout controller.
 * That class (base vtable sEmptyWidgetVtable) hides UI group 0x1D when started (its
 * slot 0xC resetTimedUiGroup / resetTimedUiGroupCopy stores the start time at +0x18, clears
 * the expired flag at +0x1C and hides the group) and shows the group again
 * once the 1.5 s timer expires (slot 0x1C tickTimedUiGroup / tickTimedUiGroupCopy; slot 0x58
 * reports whether it is still running).  The two global instances registered
 * by initTimedUiGroup and initGlobalUiObjects use the derived vtables sTimedUiGroupVtable and
 * lbl_803489C0, and neither overrides this slot, so it does nothing. */
/* Empty default hook at vtable slot 0x3C of the UI-group timeout controller (no derived vtable overrides it). */ extern "C" void uiGroupTimeoutNoopHook(void *controller) {

}

/* Unoverridden default at vtable slot 0x40 of the timed UI-group controller family (base vtable sEmptyWidgetVtable); does nothing. */ extern "C" void timedUiGroupSlot40Stub(void) {
    /* Empty no-op: an unoverridden default vtable method with no behaviour. */
}

/* Empty default hook at vtable slot 0x44 of the UI-group timeout controller (no derived vtable overrides it). */ extern "C" void timedUiGroupSlot44Stub(void) {
    /* Empty no-op: an unoverridden default vtable method with no behaviour. */
}

/* Base default for vtable slot 0x48 of the timed UI-group controller class
 * (base vtable sEmptyWidgetVtable; the instances registered by initTimedUiGroup and
 * initGlobalUiObjects use the derived vtables sTimedUiGroupVtable and lbl_803489C0).  That
 * class hides UI group 0x1D when started (slot 0xC resetTimedUiGroup / resetTimedUiGroupCopy)
 * and shows it again once its 1.5 s timer expires (slot 0x1C tickTimedUiGroup /
 * tickTimedUiGroupCopy), while slot 0x58 reports whether it is still running.  None of
 * the three vtables overrides this slot, so the default does nothing. */
/* Default no-op for vtable slot 0x48 of the timed UI-group controller; none of its vtables overrides this slot. */ extern "C" void timedUiGroupDefaultSlot48(void *self) {

}

/* Empty default for vtable slot 0x4C of the timed UI-group controller family
 * (base vtable sEmptyWidgetVtable; the instances registered by initTimedUiGroup and
 * initGlobalUiObjects use the derived vtables sTimedUiGroupVtable and lbl_803489C0).
 * The class implements only the timer start (slot 0xC), the 1.5 s expiry tick
 * (slot 0x1C) and the still-running test (slot 0x58), so every vtable of the
 * family keeps this default and it does nothing. */
extern "C" void timedUiGroupSlot4CStub(void *self) {

}

/* Base default for vtable slot 0x50 of the timed UI-group controller class
 * (base vtable sEmptyWidgetVtable; the instances registered by initTimedUiGroup and
 * initGlobalUiObjects use the derived vtables sTimedUiGroupVtable and lbl_803489C0), the
 * first of the two message slots 0x50/0x54 that sit just before the
 * still-running test at slot 0x58.  The class implements only the timer start
 * (slot 0xC), the expiry tick (slot 0x1C) and that test, so no vtable of the
 * family overrides this slot and the default does nothing. */
/* Default no-op for vtable slot 0x50 (message slot) of the timed UI-group controller; no vtable of the family overrides it. */ extern "C" void timedUiGroupDefaultSlot50(void *self) {

}

// Default no-op handler among the empty stubs: returns 0 (no result available).
/* Default no-op handler among the empty stubs: returns 0 (no result available). */ extern "C" s32 emptyStubReturnsNoResult(void) { return 0; }

/* Widget-wrapper vtable method returning 0 (default/false), grouped with the adjacent no-op stubs. */
/* Widget-wrapper vtable method returning 0 (default/false), grouped with the adjacent no-op stubs. */ extern "C" s32 widgetWrapperStubReturnsZero(void) {
    return 0;
}

/* Unoverridden default at vtable slot 0x34 of the timed UI-group controller family (base vtable sEmptyWidgetVtable); does nothing. */ extern "C" void timedUiGroupSlot34Stub(void) {
    /* Empty no-op: a default widget-wrapper vtable method with no behaviour. */
}

