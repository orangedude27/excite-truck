typedef signed long s32;
extern s32 getInputNibble(void);
extern void runDescriptorUiFlow(void *, s32, s32, s32);
extern s32 getLocalizedText(s32 *);
extern s32 lbl_802FA378[5];
extern s32 gMenuFooter[5];
extern char lbl_80343720[];
extern char lbl_80343280[];
extern char lbl_80343294[];
extern char lbl_8055BE80;
extern char lbl_8055BE88;
extern s32 currentMenuIndex;
s32 MRollBothControllersReady(void);
s32 disableActiveWindowGroup(s32);
s32 enableActiveWindowGroup(s32);
typedef s32 (*UnkFunc)(s32);
extern float gFullMusicVolume;
extern float lbl_805638A8;
extern double lbl_805638A0;
void setMusicVolumeScaledBySaved(float);
void PumpSystemTasks(void);
void KERNEL_WaitMilliseconds(s32);
void setMusicVolumeSetting(float);
void stopMusic(void);
s32 KERNEL_GetTimeMs(void);
void showActiveWindowGroup(s32);
void hideActiveWindowGroup(s32);
extern char cupTileVtable[16];
/* Menu widget for a "cup" tile: two art models, a track image and a text label. */
typedef struct cupTileWidget {
    void *vtable;
    char pad[0x10];
    s32 widgetState;       /* +0x14: widget state word; cleared when the widget is built */
    s32 highlightedCupArt; /* +0x18: "tile_cup_s.art" model (refcounted) */
    s32 cupArt;            /* +0x1C: "tile_cup.art" model (refcounted) */
    s32 trackImageArt;     /* +0x20: "e3_trks.img" image */
    s32 tileCount;         /* +0x24: number of tiles drawn; the cup select screen sets 2 */
    s32 chosenIndex;       /* +0x28: index chosen by the UI flow */
    float tileScroll;      /* +0x2C: eased scroll toward chosenIndex; cleared to 0.0 when built */
    s32 *labelObject;      /* +0x30: text label object (uifnt_o.gtx font); [0] = string resource */
} cupTileWidget;
/* Temporary bridge macros: removed once every use below is updated. */
#define field14 widgetState
#define field18 highlightedCupArt
#define field1C cupArt
#define field20 trackImageArt
#define field24 tileCount
#define field28 chosenIndex
#define field2C tileScroll
#define field30 labelObject
void releaseArtSet(s32);
void releaseImageArt(s32);
void releaseFontBlock(s32);
/* Frees an object on the game's ring heap (MemFreeRing, allocation source id 3).
   A project-wide rename of fn_80128668 exceeds the rename unit limit, so this
   unit aliases it locally. */
#define deleteRingObject fn_80128668
s32 MatchKeySequence(unsigned short *, unsigned short, unsigned short, unsigned short, unsigned short);
void musicPreRaceMuteStub(s32);
extern unsigned short lbl_802FA48C[6];
extern float lbl_805638B0;
s32 getUiCustomControlGroup(void);
extern s32 sLogoMoverBase;
extern void *sLogoMoverObject;
extern void setActiveWindowMenuIndex(s32);
extern s32 lbl_802FA3B4[];
extern void* gMenuSelectIndex;

typedef struct lbl_8055F278_struct {
    char pad00[0x04];
    s32 unk04;
    s32 unk08;
    char pad0C[0x38];
    unsigned char unk44;
    char pad45[0x03];
    s32 unk48;
    s32 unk4C;
    unsigned char unk50;
    char pad51[0x03];
    s32 unk54;
    s32 unk58;
    unsigned char unk5C;
} lbl_8055F278_struct;
extern float lbl_805638B0;
#pragma push
#pragma small_data off
extern float lbl_805638C8;
#pragma pop
float getFrameDeltaTime(void);
unsigned char RjoyIsReady(s32);
void requestFadeResult(void *, s32);
#pragma push
#pragma small_data off
extern float lbl_805638CC;
#pragma pop
extern float s_floatEpsilon[];


// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char gDemoRunning;
extern unsigned char lbl_803432EC[];
extern void showLogoLayout(void *);
extern char lbl_80343780[];
extern float sSavedMusicVolume;
extern unsigned char lbl_8055F268;
extern char attractMovieName[];
extern char demoIdxParamName[];
extern char lbl_8034397C[];
extern char songIdParamName;
extern float getMusicVolumeSetting(void);
extern void setControlScheme(s32);
extern void initPadStates(void);
extern void ClearKeyHistory(void);
extern void InitMenuSelectionState(void);
extern s32 runCupTileSelectScreen(void);
extern s32 resourceExists(const char *);
extern s32 getEveRecordCount(void);
extern void *getEveRecord(s32);
extern void musicPreRaceSelectSongStub(s32);
extern void gameDoEvent(s32, s32);
extern void startLogoMover(void);
extern void showKioskText(s32);
extern void Abend_Panic(const char *, ...);
#pragma push
#pragma use_lmw_stmw off
#pragma optimization_level 4
#pragma scheduling invalid_target
#pragma opt_propagation off
s32 fn_80246938(void) {
    struct TextObj {
        void *vt;
        s32 pad[4];
        s32 f14;
        s32 itemIndex;
        s32 pad2[2];
    };
    struct MenuEntry {
        void *label;
        s32 type;
        void *value;
        s32 flags;
        s32 id;
    };
    struct MenuHeader {
        void *layout;
        struct MenuEntry *entries;
        void *callback;
        s32 a;
        s32 b;
    };
    s32 index;
    struct MenuEntry *temp;

    index = getInputNibble();
    if (index >= 0 && index < 4) {
        hideActiveWindowGroup(0x1F);
        while (((s32 (*)(s32))RjoyIsReady)(index) != 0) {
            struct TextObj textObj;
            struct MenuEntry items[4];
            struct MenuHeader menu;
            s32 f1;
            s32 f2;
            void *l1;
            void *l2;

            textObj.f14 = 0;
            textObj.vt = lbl_80343720;
            textObj.itemIndex = index;

            items[0].type = 5;
            items[0].label = 0;
            items[0].value = &textObj;
            items[0].flags = 0;
            items[0].id = 0;

            f1 = 0;
            items[1].value = (void *)getLocalizedText((s32 *)lbl_80343280);
            l1 = &lbl_8055BE80;
            items[1].type = 3;
            items[1].label = l1;
            items[1].flags = f1;
            items[1].id = 0;

            f2 = 0;
            items[2].value = (void *)getLocalizedText((s32 *)lbl_80343294);
            l2 = &lbl_8055BE88;
            items[2].type = 3;
            items[2].label = l2;
            items[2].flags = f2;
            items[2].id = 0;

            items[3].label = (void *)gMenuFooter[0];
            items[3].type = gMenuFooter[1];
            items[3].value = (void *)gMenuFooter[2];
            items[3].flags = gMenuFooter[3];
            items[3].id = gMenuFooter[4];

            menu = *(struct MenuHeader *)lbl_802FA378;
            menu.entries = items;
            runDescriptorUiFlow(&menu, -999, -999, 1);
        }
        showActiveWindowGroup(0x1F);
    }
    return 1;
}
#pragma opt_propagation reset

/* Deleting-destructor helper: free the object with the ring allocator when deleting, then return it (clone of freeObjectWhenDeleting). */ int freeObjectWhenDeleting(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) fn_80128668((void *)object);
    return object;
}

/* Destroys a PSSystem::SeqHeap object: installs its vtable, tears down the owned
 * resource at +0x18, and optionally frees the object storage. */
void *__dt__Q28PSSystem7SeqHeapFv_80246C48(void *arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void **)arg0 = lbl_80343780;
        ((void (*)(s32, void *))releaseArtSet)(*(s32 *)((char *)arg0 + 0x18), lbl_80343780);
        if (arg1 > 0) fn_80128668(arg0);
    }
    return arg0;
}

#pragma dont_inline on
/* Set the music volume to `volume` (fade factor) times the volume saved before demo mode; 0.0 silences playback. */ void setMusicVolumeScaledBySaved(float volume) {
    /* Set the music master volume (setMusicVolumeSetting) to volume scaled by the level saved when demo mode began (sSavedMusicVolume); 0.0 silences playback. */
#define SAVED_DEMO_VOLUME sSavedMusicVolume
    setMusicVolumeSetting(volume * SAVED_DEMO_VOLUME);
#undef SAVED_DEMO_VOLUME
}
#pragma dont_inline reset

extern char textElementVtable[];
extern void requestSpeakerRefreshSkip(void);
extern void runDescriptorUiFlow(void *, s32, s32, s32);
#pragma push
#pragma use_lmw_stmw off
#pragma optimization_level 3
#pragma opt_propagation off
/* Show a logo splash menu for a layout file ("LogoNint.lyt", "LogoMnst.lyt" or
   "LogoDlby.lyt"): describes a menu holding a single centred text element
   (2500 ms, shown once) followed by the shared gMenuFooter entry, and hands it
   to runDescriptorUiFlow, which displays it until the player leaves. */
void showLogoLayout(void *layoutName) {
    s32 text[12];    /* text element: [0] vtable, [7] start time, [8] duration in ms, [9] show once */
    s32 item[10];    /* menu entries: one type-5 text element, then the 5 footer words */
    s32 menu[6];     /* menu description: [0] layout name, [1] entry list, [2..4] unused */
    s32 textAddr = (s32)text;
    s32 layoutAddr = (s32)layoutName;
    text[5] = 0;
    text[0] = (s32)textElementVtable;
    text[8] = 2500;
    text[9] = 1;
    text[10] = 0;
    text[7] = KERNEL_GetTimeMs();
    text[6] = 1;
    item[1] = 5;
    item[0] = 0;
    item[2] = textAddr;
    item[3] = 0;
    item[4] = 0;
    item[5] = gMenuFooter[0];
    item[6] = gMenuFooter[1];
    item[7] = gMenuFooter[2];
    item[8] = gMenuFooter[3];
    item[9] = gMenuFooter[4];
    menu[2] = 0;
    menu[3] = 0;
    menu[4] = 0;
    menu[0] = layoutAddr;
    menu[1] = (s32)item;
    requestSpeakerRefreshSkip();
    runDescriptorUiFlow(menu, -999, -999, 1);
}
#pragma pop

/* Deleting-destructor helper: free the object with the ring allocator when deleting, then return it (clone of freeObjectWhenDeleting). */ int freeObjectWhenDeleting2(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree
     * when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) fn_80128668((void *)object);
    return object;
}

/* Show the Nintendo logo splash ("LogoNint.lyt") via the shared logo-layout flow. */
void showNintendoLogo(void) {
    showLogoLayout(lbl_803432EC);
}

extern unsigned char lbl_803432FC[];
/* Show the Monster logo splash ("LogoMnst.lyt") via the shared logo-layout flow. */
void showMonsterLogo(void) {
    showLogoLayout(lbl_803432FC);
}

extern unsigned char lbl_8034330C[];
/* Show the Dolby logo splash via the "LogoDlby.lyt" layout file. */
void showDolbyLogo(void) {
    showLogoLayout(lbl_8034330C);
}

int freeObjectWhenDeleting3(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        deleteRingObject((void *)object);
    }
    return object;
}

#pragma push
#pragma use_lmw_stmw off
#pragma optimization_level 3
extern char cupTileVtable[];
extern char tileCupShadowArtName[];
extern char tileCupArtName[];
extern char e3TrksImageName[];
extern char uiFontTextureName[];
extern char fontAllocName;
extern float lbl_8056389C;
extern s32 e3TrackMenuTemplate[5];
extern void playUiSingleMovie(void);
extern void retireSingleMovie(void);
extern int gxGetImageArt(const char *);
extern s32 loadFontTexture(const char *);
extern void *operatorNew(unsigned long, void *);
extern s32 ArtSetGet();
#pragma opt_pointer_aliasing on
/* Show the "cup" tile select screen: one cup tile with its two art models, a
 * track image and a text label. Returns the index the UI flow picked, or -1
 * when the flow returned neither "selected" nor "cancelled". */
s32 runCupTileSelectScreen(void) {
    s32 labelText[11];
    cupTileWidget obj;
    s32 listItem[15];
    s32 menuHeader[5];
    s32 uiResult;
    s32 selectedIndex = 0;
    s32 *label;
    register float scale;

    playUiSingleMovie();
    labelText[5] = selectedIndex;
    labelText[0] = (s32)textElementVtable;
    labelText[8] = 60000;
    labelText[9] = 3;
    labelText[10] = selectedIndex;
    labelText[7] = KERNEL_GetTimeMs();
    labelText[10] = 3;
    labelText[6] = 1;
    obj.widgetState = selectedIndex;
    obj.vtable = &cupTileVtable;
    obj.highlightedCupArt = ((s32 (*)(void *, void *))ArtSetGet)(tileCupShadowArtName, &cupTileVtable);
    obj.cupArt = ArtSetGet(tileCupArtName);
    obj.trackImageArt = gxGetImageArt(e3TrksImageName);

    label = (s32 *)operatorNew(0x14, &fontAllocName);
    if (label) {
        label[0] = selectedIndex;
        label[1] = -1;
        label[2] = 9;
        scale = 1.0f;
        ((float *)label)[3] = scale;
        ((float *)label)[4] = scale;
        label[0] = loadFontTexture(uiFontTextureName);
    }
    obj.labelObject = label;
    ((float *)label)[3] = 0.7f;

    obj.labelObject[2] = (obj.labelObject[2] & ~7) | 4;
    obj.labelObject[2] = (obj.labelObject[2] & ~0x58) | 0x10;

    obj.tileCount = 2;
    obj.chosenIndex = selectedIndex;
    obj.tileScroll = (float)selectedIndex;

    listItem[1] = 5;
    listItem[0] = selectedIndex;
    listItem[2] = (s32)labelText;
    listItem[3] = selectedIndex;
    listItem[4] = selectedIndex;
    listItem[6] = 5;
    listItem[5] = selectedIndex;
    listItem[7] = (s32)&obj;
    listItem[8] = selectedIndex;
    listItem[9] = selectedIndex;

    listItem[10] = gMenuFooter[0];
    listItem[11] = gMenuFooter[1];
    listItem[12] = gMenuFooter[2];
    listItem[13] = gMenuFooter[3];
    listItem[14] = gMenuFooter[4];

    {
        struct MenuWords { s32 words[5]; };
        *(struct MenuWords *)menuHeader = *(struct MenuWords *)e3TrackMenuTemplate;
    }
    menuHeader[1] = (s32)listItem;

    uiResult = ((s32 (*)(s32 *, s32, s32, s32))runDescriptorUiFlow)(menuHeader, -999, -999, 1);

    if (uiResult == -2) {
        selectedIndex = obj.chosenIndex;
    } else if (uiResult == -0xEA) {
        startLogoMover();
        selectedIndex = -1;
    } else {
        selectedIndex = -1;
    }

    retireSingleMovie();
    obj.vtable = &cupTileVtable;
    releaseArtSet(obj.highlightedCupArt);
    releaseArtSet(obj.cupArt);
    releaseImageArt(obj.trackImageArt);
    label = obj.labelObject;
    if (label != 0) {
        releaseFontBlock(label[0]);
        label[0] = 0;
        fn_80128668(label);
    }
    return selectedIndex;
}

#pragma push
#pragma scheduling invalid_target
/* Destructor for the "cup" menu tile: releases its two art models, its track
   image and its text label, then deletes the object itself when deleteFlag > 0. */
cupTileWidget *destroyCupTileWidget(cupTileWidget *self, s32 deleteFlag) {
    s32 *label;
    if (self != 0) {
        self->vtable = &cupTileVtable;
        releaseArtSet(self->highlightedCupArt);
        releaseArtSet(self->cupArt);
        releaseImageArt(self->trackImageArt);
        label = self->labelObject;
        if (label != 0) {
            releaseFontBlock(*label);
            *label = 0;
            deleteRingObject(label);
        }
        if (deleteFlag > 0) deleteRingObject(self);
    }
    return self;
}
#pragma pop
#pragma push
#pragma processor 750
/* Fade the master music volume from full to silence over 50 steps (~16 ms apart, yielding to background tasks each step), then stop playback and restore full volume. */ void fadeOutMusic(void)
{
  /* Fade the master music volume from full to silence over 50 steps (~16 ms apart,
     yielding to background tasks each step), then stop playback and restore full volume. */
  s32 step = 0;
  do
  {
    register float divisor;
    register float base;
    setMusicVolumeScaledBySaved(1.0f - (((float) step) / 49.0f));
    PumpSystemTasks();
    if (0 != 1)
    {
      KERNEL_WaitMilliseconds((char) 0x10);
      step++;
    }
  }
  while (step < 0x32);
  stopMusic();
  setMusicVolumeScaledBySaved(gFullMusicVolume);
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma dont_inline on
#pragma cplusplus on
extern "C" void runKioskDemoSelection(void) {
    /* Kiosk/demo selection flow: initialize demo state, wait for a valid demo
       selection (retrying and showing attract.avi on -0xEA), locate the chosen
       demo's "demo_idx" and "song_id" resource values, then start the demo. */
    struct DemoResourceNode {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual s32 find(const char *name, s32 index) = 0;
    };
    s32 demoIndex;
    s32 selectResult;
    s32 selectedRootIndex;
    s32 selectedResource;
    s32 rootIndex;
    s32 candidateDemoIndex;
    void *root;
    void *demoSubobject;

    if (lbl_8055F268 == 0) {
        sSavedMusicVolume = getMusicVolumeSetting();
        lbl_8055F268 = 1;
    }
    gDemoRunning = 1;
    setControlScheme(0);
    initPadStates();
    ClearKeyHistory();
    InitMenuSelectionState();

    demoIndex = 0;
    for (;;) {
        if (demoIndex != 0) {
            demoIndex = 0;
        } else {
            showNintendoLogo();
            showMonsterLogo();
            showDolbyLogo();
        }
        selectResult = ((s32 (*)(void))showKioskText)();
        if (selectResult == -0xEA) {
            if (resourceExists(attractMovieName) == 0) {
                demoIndex = 1;
            }
            if (demoIndex == 0) {
                fadeOutMusic();
            }
            continue;
        }
        demoIndex = runCupTileSelectScreen();
        if (demoIndex < 0) {
            demoIndex = 1;
            continue;
        }
        break;
    }

    Abend_Panic(lbl_8034397C);

    selectedRootIndex = -1;
    selectedResource = -1;
    rootIndex = 0;
    goto loop_check;

loop_items:
    root = getEveRecord(rootIndex);
    demoSubobject = *(void **)((char *)root + 0x80);
    candidateDemoIndex = ((DemoResourceNode *)demoSubobject)->find(demoIdxParamName, -1);
    if (demoIndex == candidateDemoIndex) {
        selectedRootIndex = rootIndex;
        root = getEveRecord(rootIndex);
        demoSubobject = *(void **)((char *)root + 0x80);
        selectedResource = ((DemoResourceNode *)demoSubobject)->find(&songIdParamName, -1);
        goto loop_done;
    }
    rootIndex++;

loop_check:
    if (rootIndex < getEveRecordCount()) {
        goto loop_items;
    }

loop_done:
    musicPreRaceSelectSongStub(selectedResource);
    stopMusic();
    gameDoEvent(selectedRootIndex, 0);
    startLogoMover();
    musicPreRaceSelectSongStub(-1);
    gDemoRunning = 0;
}
#pragma cplusplus reset
#pragma pop

#pragma dont_inline showNintendoLogo
#pragma dont_inline showMonsterLogo
#pragma dont_inline showDolbyLogo
#pragma dont_inline fadeOutMusic
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma dont_inline on
/* No-op hook stub: always returns 0; kept out of line for its hook-wrapper callers. */ s32 noopHookReturnZero(void) {
    /* No-op hook: does nothing and returns 0. Kept out of line for its callers. */
    return 0;
}
#pragma dont_inline reset
#pragma pop

extern char gDemoRunning, lbl_8055F269, lbl_8055F26A;
extern unsigned int s_optionFlags, cacheGeneration;
extern char lbl_80343270[], lbl_80498980[], lbl_8049898C[];
extern void startMusic(void), playUiSingleMovie(void), clearResetRequest(void);
extern void setActiveController(int), createNewProfile(void), useExistingProfile(void);
extern void runCareerScreen(int), fn_80260954(int), launchHeadToHeadMode(void);
extern void initLocalizedMessage(void *, const char *), resolveLocalizedMessage(void *);
extern void openMessageDialog(void *, void *), fn_80239F74(void);
extern s32 getCurrentIdentSlot(void);
extern int isIdentSlotEmpty(void);
extern void writeMemCardSaveImage(void), setBaseEntryCount(int);
extern char *getIdentName(int);
extern void setIdentSlotName(const char *, int);
extern s32 getInputNibble(void);
extern void initLeagueEntry(int, int), runSingleEventSelection(void);
extern void fn_8025812C(void), fn_8025C054(void), requestReset(void), updateTutorialLevelSize(void);
extern void initAttractMenuState(void), startCredits(int,int,int);
extern void Abend_Panic(const char *, ...);
extern s32 lbl_802FA38C[5];
extern char lbl_803432C0[];
extern char lbl_80343970[];
extern char lbl_80498908[];
extern char lbl_8055BE90;
extern s32 lbl_8055F25C;
extern s32 sEmptyItemLabel;
extern s32 ArtSetGet(void *);
extern s32 fn_80246938(void);

#pragma push
#pragma opt_propagation off
s32 fn_80246AE8(void) {
    struct Header {
        s32 v[5];
    };
    struct MenuEntry {
        void *label;
        s32 type;
        void *value;
        s32 flags;
        s32 id;
    };
    struct Menu {
        struct MenuEntry entries[3];
        struct Header footer;
    };
    struct Frame {
        struct Header args;
        struct {
            s32 vtable;
            long long pad1;
            s32 pad2;
            s32 unk14;
            s32 artSet;
        } text;
        struct Menu menu;
    } frame;

    void *textPtr;

    lbl_8055F25C = KERNEL_GetTimeMs();
    frame.text.unk14 = 0;
    frame.text.vtable = (s32)lbl_80343780;
    textPtr = &frame.text;
    frame.text.artSet = ArtSetGet(lbl_80343970);
    lbl_80498908[0] = 0;
    frame.menu.entries[0].type = 5;
    frame.menu.entries[0].label = lbl_803432C0;
    frame.menu.entries[0].value = textPtr;
    frame.menu.entries[0].flags = 0;
    frame.menu.entries[0].id = 0;
    frame.menu.entries[1].flags = 0x40;
    frame.menu.entries[1].label = &lbl_8055BE90;
    frame.menu.entries[1].type = 3;
    frame.menu.entries[1].value = lbl_80498908;
    frame.menu.entries[1].id = 0;
    frame.menu.entries[2].type = 6;
    frame.menu.entries[2].label = &sEmptyItemLabel;
    frame.menu.entries[2].value = (void *)fn_80246938;
    frame.menu.entries[2].flags = -2;
    frame.menu.entries[2].id = 0xD;
    frame.menu.footer.v[0] = gMenuFooter[0];
    frame.menu.footer.v[1] = gMenuFooter[1];
    frame.menu.footer.v[2] = gMenuFooter[2];
    frame.menu.footer.v[3] = gMenuFooter[3];
    frame.menu.footer.v[4] = gMenuFooter[4];
    frame.args = *(struct Header *)lbl_802FA38C;
    frame.args.v[1] = (s32)&frame.menu;
    runDescriptorUiFlow(frame.args.v, -0x3E7, -0x3E7, 1);
    frame.text.vtable = (s32)lbl_80343780;
    releaseArtSet(frame.text.artSet);
    return 1;
}
#pragma pop
/* The attract/demo main loop, which enterDemoMode runs when the game comes up in
 * demo main mode: it turns the music on, puts the "uisingle" movie on screen and
 * then keeps asking fn_80247C18 -- which shows the attract menu and waits for the
 * demo's (or a waiting player's) choice -- what to do next.  Every code is one
 * entry of that menu's table: the two profile dialogs, the career and challenge
 * screens, head-to-head (with the missing-controller warning pop-up behind it), a
 * memory-card save, handing the profile to player 1, the other menus, and the
 * requests to reset or to drop back to the attract screen.  Only the profile
 * dialog leaves this stretch, and it sends the loop back to the menu at the top;
 * while it runs isDemoRunning reports the demo-mode flag this sets. */
#pragma push
#pragma use_lmw_stmw off
/* Run the attract/demo menu: play its music and movie, dispatch the chosen menu action, lazily resolve the missing-controller warning text, and loop until the menu asks to return. */ void runAttractMenu(void) {
#define gMessages       lbl_80343270 /* this file's strings, "pop_warn.lyt" first */

#define gMenuFlag       s_optionFlags /* bit 0: the menu owns the screens */
#define gWarnLine1      lbl_80498980 /* the warning pop-up's two message entries */
#define gWarnLine2      lbl_8049898C
#define gWarnLine1Shown lbl_8055F269 /* their text has been asked for once */
#define gWarnLine2Shown lbl_8055F26A
#define gMessageStamp   cacheGeneration /* message-table generation stamp */
    char *messages = gMessages;
    int again;
    int priorSlot;

    gDemoRunning = 1;
    startMusic();  /* let the music play */
    playUiSingleMovie();  /* and show the "uisingle" movie on its own */
    goto check_a;
    for (;;) {
        int action, saved, menuFlag;
    loop_top:
        clearResetRequest(); /* forget a quit/reset an action may have asked for */
        again = 1;
        do {
            setActiveController(0);
            /* the attract menu's choice, from fn_80247C18's entry table */
            action = fn_80247C18();
            switch (action) {
            case -1: createNewProfile(); break;   /* make a new profile */
            case 0: useExistingProfile(); break;    /* use an existing profile */
            case 1: runCareerScreen(0); break;   /* the three career screens */
            case 2: runCareerScreen(1); break;
            case 3: runCareerScreen(2); break;
            case 4: fn_80260954(0); break;   /* the two challenge screens */
            case 5: fn_80260954(1); break;
            case 6: /* head-to-head, then the warning pop-up if a pad is missing */
                saved = gMenuFlag; menuFlag = saved & 1; gMenuFlag = saved | 1;
                launchHeadToHeadMode();
                if (MRollBothControllersReady() == 0) {
                    /* both lines of the pop-up are filled in lazily: ask for the
                     * text once, and re-resolve it whenever the message table has
                     * moved on since it was last read */
                    if (!gWarnLine1Shown) { initLocalizedMessage(gWarnLine1, messages + 0x114); gWarnLine1Shown = 1; }
                    if (!gWarnLine2Shown) { initLocalizedMessage(gWarnLine2, messages + 0x13c); gWarnLine2Shown = 1; }
                    if (*(unsigned int *)(gWarnLine1 + 8) != gMessageStamp) resolveLocalizedMessage(gWarnLine1);
                    if (*(unsigned int *)(gWarnLine2 + 8) != gMessageStamp) resolveLocalizedMessage(gWarnLine2);
                    openMessageDialog(*(void **)(gWarnLine1 + 4), *(void **)(gWarnLine2 + 4));
                }
                gMenuFlag = (gMenuFlag & ~1) | menuFlag; break;
            case 7: /* a profile screen: save and leave the demo once the current
                     * profile slot reports itself unloaded */
                fn_80239F74(); getCurrentIdentSlot();
                if (isIdentSlotEmpty()) { writeMemCardSaveImage(); again = 0; } break;
            case 8: writeMemCardSaveImage(); break;    /* write the memory-card save */
            case 9: /* hand the current profile slot over to player 1 */
                saved = gMenuFlag; menuFlag = saved & 1; gMenuFlag = saved | 1;
                setIdentSlotName(getIdentName(0), 0); setBaseEntryCount(1);
                priorSlot = getCurrentIdentSlot(); initLeagueEntry(getInputNibble(), priorSlot);
                setActiveController(getInputNibble()); runSingleEventSelection(); gMenuFlag = (gMenuFlag & ~1) | menuFlag; break;
            case 10: fn_8025812C(); break;
            case 11: fn_8025C054(); break;
            case 12: requestReset(); break;   /* ask for a quit/reset */
            case 13: updateTutorialLevelSize(); initAttractMenuState(); break;
            case 14: startCredits(1,1,1); break;
            case 15: again = 0; break;       /* back out to the attract screen */
            case 16: case 17: break;         /* nothing bound to these entries */
            default: Abend_Panic(messages + 0x168); break;
            }
        } while (again);
        /* The attract screen runs until the profile dialog runProfileSelectDialog reports
         * that the menu should come back; fn_80246AE8 always says it is still
         * running, so this only leaves through that goto. */
        do {
            if (runProfileSelectDialog()) goto loop_top;
    check_a:
            ;
        } while (fn_80246AE8());
        break;
    }
    gDemoRunning = 0;
#undef gMessages
#undef gMenuFlag
#undef gWarnLine1
#undef gWarnLine2
#undef gWarnLine1Shown
#undef gWarnLine2Shown
#undef gMessageStamp
}
#pragma pop
/* Returns gDemoRunning, the flag runAttractMenu raises while the attract/demo menu runs. */ char isDemoRunning(void) {
    /* Returns gDemoRunning, the flag raised by the attract/demo (kiosk)
     * selection flow runKioskDemoSelection while it runs; callers test it to take
     * demo-specific paths. */
    return gDemoRunning;
}

/* Blink window group 1 on a 1500 ms timer: hidden for the first 500 ms of each cycle, shown for the remaining 1000 ms. */ s32 blinkWindowGroup1(void) {
    /* Periodically toggles a UI state flag on/off based on the millisecond timer (on for 2/3 of each 1500ms cycle). */
    if (KERNEL_GetTimeMs() % 1500 > 500) showActiveWindowGroup(1);
    else hideActiveWindowGroup(1);
    return 0;
}

#pragma scheduling invalid_target
/* Selects the current menu entry's default item, then walks the selectable child
 * item indices (count from the menu config table at gMenuConfigTable[menuIndex].count)
 * toggling each group's state, and finally hides group 0x14. */
void applyMenuDefaults(void) {
#define gSelectedMenuItem gMenuSelectIndex
#define gMenuConfigTable lbl_802FA3B4
#define gCurrentMenuIndex currentMenuIndex
    s32 itemIndex;

    setActiveWindowMenuIndex((s32)gSelectedMenuItem);
    itemIndex = 1;
    goto check;
loop:
    disableActiveWindowGroup(itemIndex);
    itemIndex += 1;
check:
    if (itemIndex < *(s32 *)((char *)gMenuConfigTable + gCurrentMenuIndex * 0xC + 8))
        goto loop;
    hideActiveWindowGroup(0x14);
#undef gSelectedMenuItem
#undef gMenuConfigTable
#undef gCurrentMenuIndex
}
#pragma scheduling on
/* Disable window group 4 when both controllers are ready and a menu is selected (currentMenuIndex > 0); otherwise enable it. */ s32 updateMultiplayerMenuItem(void) {
    /* Enable menu item 4 when multiplayer is allowed and a menu is selected; otherwise disable it. */
    register s32 hasMultiplayerMenu = 0;
    UnkFunc setItemState;
    if (MRollBothControllersReady() != 0 && currentMenuIndex > 0) hasMultiplayerMenu = 1;
    if (hasMultiplayerMenu) setItemState = disableActiveWindowGroup;
    else setItemState = enableActiveWindowGroup;
    return (setItemState(4), 0);
}

extern s32 lbl_8055BEA8;
extern s32 lbl_8055BEBC;
s32 getActiveWindowMenuIndex(void);
/* Store the active UI window's menu index as the global selected menu item. */
/* Store the active UI window's menu index as the global selected menu item */ void cacheMenuSelectIndex(void) {
#define gSelectedMenuItem gMenuSelectIndex
    gSelectedMenuItem = (void*)getActiveWindowMenuIndex();
#undef gSelectedMenuItem
}

extern void *lbl_8055BEB0;
extern s32 lbl_8055BEB8;
extern s32 currentMenuIndex;
#pragma push
#pragma processor gekko
void fn_8024778C(void) {
#pragma push
#pragma scheduling 603
    s32 var_r31;
    s32 current;
    if (lbl_8055BEB8 != (current = currentMenuIndex)) {
        lbl_8055BEB8 = current;
        switch (current) {
        case 2:
            lbl_8055BEB0 = (void *)1;
            break;
        case 3:
            lbl_8055BEB0 = (void *)2;
            break;
        default:
            lbl_8055BEB0 = 0;
            break;
        }
    }
    setActiveWindowMenuIndex((s32)lbl_8055BEB0);
    switch (currentMenuIndex) {
    case 1:
        disableActiveWindowGroup(2);
        hideActiveWindowGroup(3);
        break;
    case 2:
        if (validatePlayerGroupSlot(1) != 0) {
            disableActiveWindowGroup(3);
        } else {
            hideActiveWindowGroup(3);
        }
        break;
    }
    var_r31 = 0;
    do {
        if (isCurrentPlayerGroupListValid(var_r31) == 0) {
            hideActiveWindowGroup(var_r31 + 0xB);
        }
        var_r31 += 1;
    } while (var_r31 < 3);
}
extern void* lbl_8055BEB0;
extern s32 cachedWindowMenuIndex;
#define gSelectedMenuIndex lbl_8055BEB0 /* active UI window's menu index; mirrors cacheMenuSelectIndex */
/* Store the active UI window's menu index as the global menu selection (mirrors cacheMenuSelectIndex's gSelectedMenuItem). */
/* Cache the active UI window's menu index into the alternate selection global (mirrors cacheMenuSelectIndex). */ void cacheMenuSelectIndexAlt(void) {
    gSelectedMenuIndex = (void*)getActiveWindowMenuIndex();
}

#pragma optimization_level 4
void fn_802478A4(void) {
    extern s32 lbl_802FA3F0[5];
    extern s32 sEmptyLabel;
    extern s32 lbl_8055BABC;
    extern s32 sEmptyItemLabel;
    struct Header {
        s32 v[5];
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
    struct Menu menu;
    struct Header header;
    register s32 f0 = gMenuFooter[0];
    register s32 f1 = gMenuFooter[1];
    register s32 f2 = gMenuFooter[2];
    register s32 f3 = gMenuFooter[3];
    register s32 f4 = gMenuFooter[4];

    menu.entries[0].type = 8;
    menu.entries[0].label = &sEmptyLabel;
    menu.entries[0].value = (void *)fn_8024778C;
    menu.entries[0].flags = 0;
    menu.entries[0].id = 0;

    menu.entries[1].type = 8;
    menu.entries[1].label = &lbl_8055BABC;
    menu.entries[1].value = (void *)cacheMenuSelectIndexAlt;
    menu.entries[1].flags = 1;
    menu.entries[1].id = 0;

    menu.entries[2].type = 0;
    menu.entries[2].value = 0;
    menu.entries[2].flags = 3;
    menu.entries[2].id = 0;

    menu.entries[3].type = 0;
    menu.entries[3].value = 0;
    menu.entries[3].flags = 4;
    menu.entries[3].id = 0;

    menu.entries[4].type = 0;
    menu.entries[4].value = 0;
    menu.entries[4].flags = 5;
    menu.entries[4].id = 0;

    menu.entries[5].type = 6;
    menu.entries[5].label = &sEmptyItemLabel;
    menu.entries[5].value = 0;
    menu.entries[5].flags = -1;
    menu.entries[5].id = 0x1B;

    menu.entries[2].label = lbl_80343270 + 0x2A0;
    menu.entries[3].label = lbl_80343270 + 0x2AC;
    menu.entries[4].label = lbl_80343270 + 0x2B8;
    menu.footer.v[0] = f0;
    menu.footer.v[1] = f1;
    menu.footer.v[2] = f2;
    menu.footer.v[3] = f3;
    menu.footer.v[4] = f4;
    header = *(struct Header *)lbl_802FA3F0;
    header.v[1] = (s32)&menu;
    runDescriptorUiFlow(header.v, -999, -999, 1);
}


static void fn_80247A0C_init(s32 a, s32 b) {
    if (a != b) {
        lbl_8055BEBC = b;
        if (b == 5) {
            cachedWindowMenuIndex = 1;
        } else {
            cachedWindowMenuIndex = 0;
        }
    }
}

#pragma push
#pragma opt_propagation off
#pragma opt_lifetimes off
void fn_80247A0C(void) {
    s32 var_r31;
    s32 a = lbl_8055BEBC;
    s32 b = lbl_8055BEA8;
    if (a != b) {
        lbl_8055BEBC = b;
        switch (b) {
        case 5:
            cachedWindowMenuIndex = 1;
            break;
        default:
            cachedWindowMenuIndex = 0;
            break;
        }
    }
    setActiveWindowMenuIndex(cachedWindowMenuIndex);
    switch (lbl_8055BEBC) {
    case 4:
        disableActiveWindowGroup(2);
        break;
    default:
        break;
    }
    var_r31 = 0;
    do {
        if (isCurrentPlayerSecondaryListValid(var_r31) == 0) {
            do { hideActiveWindowGroup(var_r31 + 0xB); } while (0);
        }
        var_r31 += 1;
    } while (var_r31 < 2);
}
#pragma pop
// Caches the active UI window's current-menu index into the global menu-index state.
/* Cache the active UI window's current menu index into the global cached index. */ void cacheWindowMenuIndex(void) {
    cachedWindowMenuIndex = (s32) (void*)getActiveWindowMenuIndex();
}

extern s32 lbl_802FA404[5];
extern s32 sEmptyLabel, lbl_8055BABC, sEmptyItemLabel;
extern char lbl_80343544[], lbl_80343550[];
extern void fn_80247A0C(void);
extern void cacheWindowMenuIndex(void);
extern s32 lbl_802FA404[5];
#pragma push
#pragma scheduling on
void fn_80247AD0(void) {
    struct Header {
        s32 v[5];
    };
    struct MenuEntry {
        void *label;
        s32 type;
        void *value;
        s32 flags;
        s32 id;
    };
    struct Menu {
        struct MenuEntry entries[5];
        struct Header footer;
    };
    struct Menu menu;
    struct Header header;
    register s32 f0 = gMenuFooter[0];
    register s32 f1 = gMenuFooter[1];
    register s32 f2 = gMenuFooter[2];
    register s32 f3 = gMenuFooter[3];
    register s32 f4 = gMenuFooter[4];

    menu.entries[0].type = 8;
    menu.entries[0].label = &sEmptyLabel;
    menu.entries[0].value = (void *)fn_80247A0C;
    menu.entries[0].flags = 0;
    menu.entries[0].id = 0;

    menu.entries[1].type = 8;
    menu.entries[1].label = &lbl_8055BABC;
    menu.entries[1].value = (void *)cacheWindowMenuIndex;
    menu.entries[1].flags = 1;
    menu.entries[1].id = 0;

    menu.entries[2].type = 0;
    menu.entries[2].id = 0;
    menu.entries[2].value = 0;
    menu.entries[2].flags = 6;

    menu.entries[3].id = 0;
    menu.entries[3].type = 0;
    menu.entries[3].flags = 7;
    menu.entries[3].value = 0;

    menu.entries[4].type = 6;
    menu.entries[4].value = 0;
    menu.entries[4].label = &sEmptyItemLabel;
    menu.entries[4].flags = -1;
    menu.entries[4].id = 0x1b;

    menu.footer.v[0] = f0;
    menu.footer.v[1] = f1;
    menu.footer.v[2] = f2;
    menu.footer.v[3] = f3;
    menu.footer.v[4] = f4;
    header = *(struct Header *)lbl_802FA404;
    menu.entries[3].label = lbl_80343550;
    menu.entries[2].label = lbl_80343544;
    header.v[1] = (s32)&menu;
    runDescriptorUiFlow(header.v, -999, -999, 1);
}
extern s32 countMandatoryChallengeGoals(void), getTutorialLevel(void), getResetRequestedFlag(void);
extern s32 checkPlayerGroupListValid(s32);
extern s32 lbl_8055BEC0;
extern unsigned char lbl_8055F270, lbl_8055F271;
extern char lbl_803435A0[], lbl_802FA418[], lbl_8055BEC4, lbl_8055BEA0, lbl_8055BED0, lbl_8055BED8, lbl_8055BEE0, lbl_8055BEE8;
#pragma push
#pragma opt_propagation off
int fn_80247C18() {
 struct Entry { s32 id; unsigned char enabled; char pad[3]; };
 struct Frame { s32 args[5]; s32 title; s32 pad[4]; s32 zero; struct Entry *entries; s32 count; s32 capacity; struct Entry data[10]; s32 items[75]; } frame;
 char *base = lbl_80343270; s32 a; s32 *table; s32 b, missing, v, result, flag; struct Entry *entry;
 currentMenuIndex = 0;
 a = countMandatoryChallengeGoals();
 b = getTutorialLevel();
 { s32 d = b ^ a; s32 half = d >> 1; s32 masked = d & b; s32 diff = half - masked; if ((unsigned long)diff >> 31) {
   currentMenuIndex = 1;
   if (checkPlayerGroupListValid(0)) {
     currentMenuIndex = 2;
     if (checkPlayerGroupListValid(1)) currentMenuIndex = 3;
   }
 }
 }
 lbl_8055BEA8 = 4;
 if (isCurrentPlayerSecondaryListValid(0)) lbl_8055BEA8 = 5;
 if (getResetRequestedFlag()) { currentMenuIndex = 3; lbl_8055BEA8 = 5; }
 table = lbl_802FA3B4 + currentMenuIndex * 3;
 frame.zero = 0; frame.count = 0; frame.title = (s32)lbl_803435A0;
 frame.entries = frame.data; frame.capacity = 10;
 b = checkPlayerGroupListValid(2); flag = 0;
 missing = (b == 0); if (missing && currentMenuIndex >= 2) flag = 1; entry = &frame.entries[frame.count++]; entry->id = 11; entry->enabled = flag;
 flag = 0; if (missing && currentMenuIndex >= 3) flag = 1; entry = &frame.entries[frame.count++]; entry->id = 12; entry->enabled = flag;
 entry = &frame.entries[frame.count++]; entry->id = 13; entry->enabled = (int)b;
 b = isCurrentPlayerSecondaryListValid(1);
 flag = 0; if (b == 0 && lbl_8055BEA8 >= 5) flag = 1; entry = &frame.entries[frame.count++]; entry->id = 14; entry->enabled = flag;
 entry = &frame.entries[frame.count++]; entry->id = 15; entry->enabled = b;
 entry = &frame.entries[frame.count++]; entry->id = 16; entry->enabled = 0;
 v = getCurrentIdentSlot();
 if (lbl_8055BEC0 < 0 || lbl_8055BEC0 != v) gMenuSelectIndex = (void *)table[0];
 lbl_8055BEC0 = v;
 frame.items[0] = 0; frame.items[1] = 5; frame.items[2] = (s32)&frame.title; frame.items[4] = 0; frame.items[3] = 0;
 frame.items[5] = (s32)&sEmptyLabel; frame.items[6] = 8; frame.items[7] = (s32)applyMenuDefaults; frame.items[9] = 0; frame.items[8] = 0;
 frame.items[10] = (s32)&lbl_8055BABC; frame.items[11] = 8; frame.items[12] = (s32)cacheMenuSelectIndex; frame.items[13] = 1; frame.items[14] = 0;
 frame.items[16] = 6; frame.items[15] = (s32)&sEmptyItemLabel; frame.items[17] = 0; frame.items[18] = -1; frame.items[19] = 0x1b;
 frame.items[21] = 0; frame.items[20] = (s32)(base + 0x2ec); frame.items[22] = 0; frame.items[23] = 1; frame.items[24] = 0;
 frame.items[26] = 0; frame.items[25] = (s32)&lbl_8055BEC4; frame.items[27] = 0; frame.items[28] = 2; frame.items[29] = 0;
 frame.items[31] = 0; frame.items[30] = (s32)(base + 0x2a0); frame.items[32] = 0; frame.items[33] = 3; frame.items[34] = 0;
 frame.items[36] = 0; frame.items[35] = (s32)(base + 0x2f8); frame.items[37] = 0; frame.items[38] = 6; frame.items[39] = 0;
 frame.items[41] = 0; frame.items[40] = (s32)&lbl_8055BEA0; frame.items[42] = 0; frame.items[43] = 8; frame.items[44] = 0;
 frame.items[46] = 0; frame.items[45] = (s32)(base + 0x304); frame.items[47] = 0; frame.items[48] = 12; frame.items[49] = 0;
 frame.items[50] = (s32)&lbl_8055BED0; frame.items[51] = 0; frame.items[52] = 0; frame.items[53] = 9; frame.items[54] = 0;
 frame.items[56] = 0; frame.items[55] = (s32)&lbl_8055BED8; frame.items[57] = 0; frame.items[58] = 10; frame.items[59] = 0;
 frame.items[61] = 0; frame.items[60] = (s32)&lbl_8055BEE0; frame.items[62] = 0; frame.items[63] = 11; frame.items[64] = 0;
 frame.items[66] = 0; frame.items[65] = (s32)&lbl_8055BEE8; frame.items[67] = 0; frame.items[68] = 16; frame.items[69] = 0;
 frame.items[70] = gMenuFooter[0]; frame.items[71] = gMenuFooter[1]; frame.items[72] = gMenuFooter[2]; frame.items[73] = gMenuFooter[3]; frame.items[74] = gMenuFooter[4];
 for (;;) {
   if (lbl_8055F270) result = 3;
   else if (lbl_8055F271) result = 6;
   else {
     frame.args[0] = ((s32 *)lbl_802FA418)[0]; frame.args[1] = ((s32 *)lbl_802FA418)[1]; frame.args[2] = ((s32 *)lbl_802FA418)[2]; frame.args[3] = ((s32 *)lbl_802FA418)[3]; frame.args[4] = ((s32 *)lbl_802FA418)[4];
     frame.args[0] = table[1]; frame.args[1] = (s32)frame.items;
     result = ((s32 (*)(void *, s32, s32, s32))runDescriptorUiFlow)(frame.args, -999, -999, 1);
   }
   if (result == 3) {
      result = ((s32 (*)(void))fn_802478A4)();
      if (result != -1) { lbl_8055F270 = 1; frame.entries = 0; frame.count = 0; frame.capacity = 0; return result; }
      lbl_8055F270 = 0;
   } else if (result == 6) {
      result = ((s32 (*)(void))fn_80247AD0)();
      if (result != -1) { lbl_8055F271 = 1; frame.entries = 0; frame.count = 0; frame.capacity = 0; return result; }
      lbl_8055F271 = 0;
   } else break;
 }
 frame.entries = 0; frame.count = 0; frame.capacity = 0;
 return result;
}
#pragma pop

#pragma pop
/* Deleting destructor of a UI object: zeroes the three member words at +0x18,
 * +0x1C and +0x20, frees the object through the ring allocator when
 * shouldDelete is set, and returns the object.  The two identical self-checks
 * are the null checks of the inlined sub-object destructors; keep them. */
void *destroyUiObject(void *object, int shouldDelete) {
    if (object != 0) {
        if ((unsigned int)object + 0x18 != 0) {
            if ((unsigned int)object + 0x18 != 0) {
                *(int *)((char *)object + 0x18) = 0;
                *(int *)((char *)object + 0x1C) = 0;
                *(int *)((char *)object + 0x20) = 0;
            }
        }
        if (shouldDelete > 0) fn_80128668(object);
    }
    return object;
}

/* "logo_mover" (startLogoMover): the animation of the "thankyou.lyt" text.  While
 * it runs it installs warpTextPosition as the text drawer's position-warp hook. */
extern s32 animationStartMs;                /* ms stamp of when the animation started */
extern float lbl_805638AC, lbl_805638B0, lbl_805638B4, lbl_805638B8;
extern double sin(double);
/* The hook's curve: nine (screen x, vertical offset) control points, the x
 * values ascending from -200 to 200. */
typedef struct LogoCurvePoint { float x; float y; } LogoCurvePoint;
typedef struct LogoCurve { LogoCurvePoint point[9]; } LogoCurve;
extern float thankyouCurve[18];
extern void *memcpy(void *, const void *, unsigned long);
extern float gFullMusicVolume, lbl_805638AC, lbl_805638B0, lbl_805638B4, lbl_805638B8;
#pragma push
#pragma processor 750
/* Position-warp hook of the "logo_mover" animation of the "thankyou.lyt" text
 * (installed by startLogoMover with setTextRenderHook): the text drawer (drawTextWithTransform)
 * runs every glyph position it places through here.  The time since the
 * animation started, less a 1500 ms delay, is turned into a 0..1 progress over
 * the following second, and `remaining` counts that back down from 1 to 0.  The
 * glyph is shaken sideways by 3.0 * sin(956 * remaining) and offset vertically
 * by the curve read off logoCurve at its x, scaled by `remaining`, so the text
 * settles onto the position it was given; outside that one-second window the
 * clamps leave `remaining` at 0 and the glyph passes through untouched. */
/* Shimmer-warp hook for the thankyou.lyt text: shake and offset a glyph position by the logo curve. */ void warpTextPosition(float *outX, float *outY, float x, float y) {
#define startTime   animationStartMs /* ms stamp startLogoMover took at the start */
#define one         gFullMusicVolume /* 1.0f */
#define msPerSecond lbl_805638AC /* 1000.0f */
#define zero        lbl_805638B0 /* 0.0f */
#define shakeRate   lbl_805638B4 /* 956.0f radians per second */
#define shakeAmount lbl_805638B8 /* 3.0f pixels */
#define logoCurve   thankyouCurve /* the (x, offset) curve, copied below */

    typedef struct { float v[18]; } CurveCopy; /* nine LogoCurvePoint pairs */
    CurveCopy curve;
    float xLow, xHigh, yLow, yHigh, frac;
    float progress, remaining;
    float rawFrac;
    s32 ms, high, offHigh, offLow;

    ms = (KERNEL_GetTimeMs() - startTime) - 0x5DC; /* 1500 ms before it starts */
    progress = (one < (float)ms / msPerSecond) ? one : (float)ms / msPerSecond;
    progress = (progress > zero) ? progress : zero;
    remaining = one - progress;
    *outX = x + (shakeAmount * (float)sin(shakeRate * remaining));
    curve = *(CurveCopy *)logoCurve;
    for (high = 1; high < 8; high++) {
        if (x < curve.v[high * 2]) break;
    }
    offHigh = high * 8;
    offLow = (high - 1) * 8;
    xLow = *(float *)((char *)curve.v + offLow);
    xHigh = *(float *)((char *)curve.v + offHigh);
    yHigh = *(float *)((char *)curve.v + 4 + offHigh);
    yLow = *(float *)((char *)curve.v + 4 + offLow);
    rawFrac = (x - xLow) / (xHigh - xLow);
    if (one < rawFrac) {
        frac = one;
    } else {
        frac = rawFrac;
    }
    frac = (frac > zero) ? frac : zero;
    *outY = y + (remaining * (yLow + (frac * (yHigh - yLow))));

#undef startTime
#undef one
#undef msPerSecond
#undef zero
#undef shakeRate
#undef shakeAmount
#undef logoCurve
}
#pragma pop
/* Logo mover callback: cache the object's +0x04/+0x08 state, arm both update blocks (flags 0x50/0x5C) with their offsets, and clear flag 0x44. */ void armLogoMoverState(void) {
    /* Sync cached UI state from the global object, arming two update blocks and clearing its active flag. */
#define gStateObject sLogoMoverObject
#define gBaseOffset  sLogoMoverBase
    s32 targetOffset;
    s32 baseA;
    s32 baseB;
    lbl_8055F278_struct *state;

    state = (lbl_8055F278_struct *)gStateObject;
    if (state != 0) {
        baseA = state->unk04;
        baseB = state->unk08;
        targetOffset = gBaseOffset + baseA;
        state->unk50 = 1;
        state->unk48 = targetOffset;
        state->unk4C = baseB;
        state = (lbl_8055F278_struct *)gStateObject;
        state->unk5C = 1;
        state->unk54 = baseA;
        state->unk58 = baseB;
        state->unk44 = 0;
    }
#undef gStateObject
#undef gBaseOffset
}

extern char lbl_803437E0[];
extern char lbl_80343590[];
extern s32 lbl_802FA478[5];
extern float lbl_8055BEF4;
extern void setTextRenderHook(s32);
#pragma push
#pragma optimization_level 3
void startLogoMover(void)
{
  struct Object
  {
    void *vtable;
    char pad04[0x10];
    s32 unk14;
    unsigned char unk18;
    char pad19[7];
    s32 unk20;
    s32 unk24;
    char pad28[0x10];
    float unk38;
    float unk3C;
    s32 unk40;
    unsigned char unk44;
    char pad45[0x0B];
    unsigned char unk50;
    char pad51[0x0B];
    unsigned char unk5C;
  };
  struct Frame
  {
    volatile s32 args[5];
    s32 text[11];
    s32 item[20];
    struct Object object;
  } frame;
  register s32 *textPtr = frame.text;
  register s32 zero = 0;
  register s32 one;
  register struct Object *objectPtr;
  register void *objVtable = lbl_803437E0;
  register void *itemFn = armLogoMoverState;
  register void *itemVtable = lbl_80343590;
  register s32 two = 2;
  textPtr[5] = zero;
  textPtr[0] = (s32) textElementVtable;
  textPtr[8] = 0x1388;
  textPtr[9] = zero;
  textPtr[10] = zero;
  textPtr[7] = KERNEL_GetTimeMs();
  one = 1;
  textPtr[6] = one;
  frame.object.unk14 = zero;
  frame.object.vtable = lbl_803437E0;
  frame.object.unk38 = gFullMusicVolume / lbl_8055BEF4;
  frame.object.unk40 = 2;
  frame.object.unk3C = gFullMusicVolume;
  frame.object.unk18 = 0;
  frame.object.unk50 = 0;
  frame.object.unk5C = 0;
  frame.object.unk24 = 2;
  frame.object.unk20 = zero;
  frame.object.unk44 = 0;
  frame.item[1] = 8;
  frame.item[0] = (s32) (&sEmptyLabel);
  frame.item[2] = (s32) armLogoMoverState;
  frame.item[3] = zero;
  frame.item[4] = zero;
  frame.item[5] = (s32) lbl_80343590;
  frame.item[6] = 5;
  objectPtr = &frame.object;
  frame.item[7] = (s32) objectPtr;
  frame.item[8] = zero;
  frame.item[9] = zero;
  frame.item[11] = 5;
  frame.item[10] = zero;
  frame.item[12] = (s32) textPtr;
  frame.item[13] = zero;
  frame.item[14] = zero;
  frame.item[15] = gMenuFooter[0];
  frame.item[16] = gMenuFooter[1];
  frame.item[17] = gMenuFooter[2];
  frame.item[18] = gMenuFooter[3];
  frame.item[19] = gMenuFooter[4];
  animationStartMs = KERNEL_GetTimeMs();
  sLogoMoverObject = objectPtr;
  { struct W5 { s32 w[5]; }; *(struct W5 *)frame.args = *(struct W5 *)lbl_802FA478; }
  frame.args[1] = (s32) frame.item;
  setTextRenderHook((s32) warpTextPosition);
  runDescriptorUiFlow((void *) frame.args, -999, -999, 1);
  setTextRenderHook(0);
  sLogoMoverObject = 0;
  frame.object.unk18 = 0;
  frame.object.unk50 = 0;
  frame.object.unk5C = 0;
  frame.object.unk24 = 1;
  frame.object.unk20 = 0;
  frame.object.unk44 = 0;
}
#pragma pop
/* Deleting destructor of the UI group object (vtable lbl_803437E0): clears the
 * active flag at +0x18 and the state bytes at +0x50/+0x5C, puts the group id at
 * +0x20 and the mode words at +0x24/+0x44 back to their idle values (1/0), then
 * frees the object through the ring allocator when shouldDelete is set. */
void* destroyUiGroupObject(void *object, s32 shouldDelete) {
    if (object != 0) {
        *(unsigned char *)((unsigned char *)object + 0x18) = 0; /* active flag */
        *(unsigned char *)((unsigned char *)object + 0x50) = 0;
        *(unsigned char *)((unsigned char *)object + 0x5C) = 0;
        *(s32 *)((unsigned char *)object + 0x24) = 1;
        *(s32 *)((unsigned char *)object + 0x20) = 0; /* group id */
        *(unsigned char *)((unsigned char *)object + 0x44) = 0;
        if (shouldDelete > 0) fn_80128668(object);
    }
    return object;
}
#pragma scheduling on
/* Secret key-code check: copies the trigger sequence stored in .rodata (device 1
 * key codes 0x126, 0x128, 0x125, 0x127, then the 0 terminator) and asks the
 * debug input history (MatchKeySequence, filled by recordInputHistory) whether those keys
 * were the last ones entered.  If they were, the music is silenced -
 * setMusicVolumeScaledBySaved scales its argument by the volume saved when the demo mode
 * started, so 0.0 is silence - and the pre-race music hook is called.
 * Always returns 0. */
/* If the stored secret key sequence was entered last (MatchKeySequence), silence the music and notify the pre-race music hook; returns 0. */ s32 checkSecretKeyCodes(void) {
#define keySequence lbl_802FA48C /* the key codes that trigger this */
#define silenceVolume lbl_805638B0 /* 0.0f */
    unsigned short sequence[5];
    unsigned short *src = keySequence;

    sequence[0] = *src++;
    sequence[1] = *src++;
    sequence[2] = *src++;
    sequence[3] = *src++;
    sequence[4] = *src++;
    if (MatchKeySequence(sequence, sequence[3], sequence[2], sequence[1], sequence[0]) != 0) {
        setMusicVolumeScaledBySaved(silenceVolume);
        musicPreRaceMuteStub(1);
    }
#undef keySequence
#undef silenceVolume
    return 0;
}

extern s32 getMusicPlayFlag(void);
extern s32 lbl_802FA498[5];
extern void startMusic(void);
#pragma opt_propagation off
#pragma cplusplus on
extern "C" char lbl_803432B4[];
/* Ensure music is on, then show the kiosk text screen: a one-shot 30 s text element plus the footer entry, run through the kiosk.lyt descriptor flow. */ extern "C" void showKioskText(s32 unused) {
    struct TextObj {
        void *vt;
        s32 pad[4];
        s32 f14;
        s32 f18;
        s32 startTime;
        s32 durationMs;
        s32 showOnce;
        s32 f28;
        s32 pad2C;
    };
    struct MenuEntry {
        void *label;
        s32 type;
        void *value;
        s32 flags;
        s32 id;
    };
    struct MenuHeader {
        void *layout;
        struct MenuEntry *entries;
        void *callback;
        s32 a;
        s32 b;
    };
    struct TextObj textElement;
    void *textPtr;
    if (getMusicPlayFlag() == 0) {
        startMusic();
    }
    textElement.f14 = 0;
    textElement.vt = textElementVtable;
    textPtr = &textElement;
    textElement.durationMs = 30000;
    textElement.showOnce = 1;
    textElement.f28 = 0;
    textElement.startTime = KERNEL_GetTimeMs();
    textElement.f18 = 1;

    struct MenuEntry items[2];
    items[0].type = 5;
    items[0].label = 0;
    items[0].value = textPtr;
    items[0].flags = 0;
    items[0].id = 0;
    items[1] = *(struct MenuEntry *)gMenuFooter;

    struct MenuHeader menu = { lbl_803432B4, items, (void *)checkSecretKeyCodes, 0, 0 };
    runDescriptorUiFlow(&menu, -999, -999, 1);
}
#pragma cplusplus off

/* Enable a UI window group and allocate its group id from the free-id bitmask. */ void activateUiWindowGroup(void *group) {
    /* Activate a UI window group: mark it enabled and allocate a group id from
     * the free-id bitmask. The id is later passed to UIWindow_Show/HideGroup. */
    #define AllocGroupId getUiCustomControlGroup  /* returns the index of the first free group id (first set bit) */
    #define GROUP_ACTIVE 0x18         /* u8 enabled flag */
    #define GROUP_ID     0x1C         /* s32 allocated group id */
    *(unsigned char*)((char*)group + GROUP_ACTIVE) = 1;
    *(s32*)((char*)group + GROUP_ID) = AllocGroupId();
    #undef GROUP_ID
    #undef GROUP_ACTIVE
    #undef AllocGroupId
}

// Deactivate a UI window group by clearing its enabled flag (counterpart of activateUiWindowGroup).
/* Deactivate a UI window group by clearing its enabled flag at +0x18. */ void deactivateUiWindowGroup(void *group) {
    #define GROUP_ACTIVE 0x18  /* u8 enabled flag */
    *(unsigned char*)((char*)group + GROUP_ACTIVE) = 0;
    #undef GROUP_ACTIVE
}

#pragma push
#pragma opt_propagation off
void updateTextElementMotion(void *element) {
    extern void UIMoveGroup(s32, s32, s32);
    extern float lbl_805638B8, lbl_805638BC, lbl_805638C0, lbl_805638C4;
    float progress, endX, startX, endY, startY, easing, cubicA, cubicB, cubicC;
    s32 y, x;
    /* Advance a text-layout element's position interpolation by one frame. Handle
     * a pending group/mode change and forced start/target moves, accumulate the
     * frame delta into progress, apply the mode's easing, then forward the new
     * position and mark a one-shot move complete when progress reaches 1. */
    if (*(s32 *)((char *)element + 0x20) != *(s32 *)((char *)element + 0x24)) {
        if (*(s32 *)((char *)element + 0x20) == 0) showActiveWindowGroup(*(s32 *)((char *)element + 0x1C));
        else hideActiveWindowGroup(*(s32 *)((char *)element + 0x1C));
        *(s32 *)((char *)element + 0x24) = *(s32 *)((char *)element + 0x20);
    }
    if (*(unsigned char *)((char *)element + 0x50)) {
        x = *(s32 *)((char *)element + 0x48);
        y = *(s32 *)((char *)element + 0x4C);
        *(s32 *)((char *)element + 0x30) = x;
        *(s32 *)((char *)element + 0x28) = x;
        *(s32 *)((char *)element + 0x34) = y;
        *(s32 *)((char *)element + 0x2C) = y;
        UIMoveGroup(*(s32 *)((char *)element + 0x1C), x - *(s32 *)((char *)element + 0x4), y - *(s32 *)((char *)element + 0x8));
        progress = lbl_805638BC;
        *(unsigned char *)((char *)element + 0x50) = 0;
        *(float *)((char *)element + 0x3C) = progress;
    }
    if (*(unsigned char *)((char *)element + 0x5C)) {
        *(s32 *)((char *)element + 0x28) = *(s32 *)((char *)element + 0x4);
        *(s32 *)((char *)element + 0x2C) = *(s32 *)((char *)element + 0x8);
        *(s32 *)((char *)element + 0x30) = *(s32 *)((char *)element + 0x54);
        *(s32 *)((char *)element + 0x34) = *(s32 *)((char *)element + 0x58);
        *(float *)((char *)element + 0x3C) = 0.0f;
        *(unsigned char *)((char *)element + 0x5C) = 0;
    }
    progress = *(float *)((char *)element + 0x3C) + *(float *)((char *)element + 0x38) * getFrameDeltaTime();
    *(float *)((char *)element + 0x3C) = progress;
    switch (*(s32 *)((char *)element + 0x40)) {
    case 1:
        progress = progress < gFullMusicVolume ? progress : gFullMusicVolume;
        easing = progress * progress;
        break;
    case 2:
        progress = progress < gFullMusicVolume ? progress : gFullMusicVolume;
        easing = progress < lbl_805638C0 ? lbl_805638C0:
            progress > gFullMusicVolume ? gFullMusicVolume:
            progress > lbl_805638B0 ? (cubicA = lbl_805638C4 * progress, cubicB = lbl_805638B8 * progress, cubicC = cubicA * progress, progress * cubicC + cubicB * progress) :
            (cubicA = lbl_805638C4 * progress, cubicB = lbl_805638B8 * progress, cubicC = cubicA * progress, progress * cubicC - cubicB * progress);
        break;
    default:
        easing = *(float *)((char *)element + 0x3C);
        easing = easing < gFullMusicVolume ? easing : gFullMusicVolume;
    }
    endX = (float)*(s32 *)((char *)element + 0x30);
    startX = (float)*(s32 *)((char *)element + 0x28);
    endY = (float)*(s32 *)((char *)element + 0x34);
    startY = (float)*(s32 *)((char *)element + 0x2C);
    x = (s32)(startX + easing * (endX - startX));
    y = (s32)(startY + easing * (endY - startY));
    UIMoveGroup(*(s32 *)((char *)element + 0x1C), x - *(s32 *)((char *)element + 0x4), y - *(s32 *)((char *)element + 0x8));
    if (*(unsigned char *)((char *)element + 0x44)) {
        s32 done = (*(float *)((char *)element + 0x3C) >= gFullMusicVolume);
        if (done) {
            *(unsigned char *)((char *)element + 0x44) = 0;
            *(s32 *)((char *)element + 0x20) = 1;
        }
    }
}
#pragma pop
/* Reset a UI element's local X scroll offset at +0x1C to 0.0f. */
void resetScrolledPictureOffset(void *element) {
    *(float*)((char*)element + 0x1C) = lbl_805638B0;
}

#pragma scheduling invalid_target
/* Ramp a UI element's local X scroll offset by 200 units/s once it passes 370,
 * otherwise by 50 units/s, scaled by the current frame's delta time. */
/* Ramp a UI element's local X scroll offset by 200 units/s once it passes 370, otherwise by 50 units/s, scaled by the current frame's delta time. */ void advanceScrolledPictureOffset(void *element) {
#define SCROLL_FAST_THRESHOLD 370.0f
#define SCROLL_FAST_RATE      0xC8 /* 200 units/s */
#define SCROLL_SLOW_RATE      0x32 /* 50 units/s */
    float *scrollOffset = (float *)((char *)element + 0x1C);
    s32 scrollRate;
    if (*scrollOffset > SCROLL_FAST_THRESHOLD) scrollRate = SCROLL_FAST_RATE;
    else scrollRate = SCROLL_SLOW_RATE;
    *scrollOffset = *scrollOffset + (float)scrollRate * getFrameDeltaTime();
#undef SCROLL_SLOW_RATE
#undef SCROLL_FAST_RATE
#undef SCROLL_FAST_THRESHOLD
}
#pragma scheduling on
void screenToCentered(float *, float *, s32, s32);
float getPictureHeight(s32, s32);
void drawPicture(s32, s32, float, float, float);
#pragma push
#pragma processor 750
/* Draw a scrolling element's picture: wrap its +0x1C scroll offset into one element width, pick picture 0 or 1 once the offset passes 370 (lbl_805638C8), and draw it at the screen-centered layout position, bottom-aligned via getPictureHeight. */ void drawScrolledPicture(void *element) {
    /* Position a UI element relative to layout coords, wrapping its local X
     * offset within the element width and placing it with computed Y. */
    float layoutX, layoutY;
    float width, height;
    s32 useOffset;
    screenToCentered(&layoutX, &layoutY, *(s32*)((char*)element+4), *(s32*)((char*)element+8));
    width = (float)*(s32*)((char*)element+0xC);
    height = (float)*(s32*)((char*)element+0x10);
    if (*(float*)((char*)element+0x1C) > width)
        *(float*)((char*)element+0x1C) -= width;
    useOffset = *(float*)((char*)element+0x1C) > lbl_805638C8;
    drawPicture(*(s32*)((char*)element+0x18), useOffset, layoutX + *(float*)((char*)element+0x1C), (layoutY-height)+getPictureHeight(*(s32*)((char*)element+0x18), useOffset), lbl_805638B0);
}
#pragma pop

/* UI element that waits for a controller to become ready: a countdown it restarts
 * from 2 seconds (restartControllerWaitCountdown) and holds while that controller is ready, then runs
 * down -- showing UI group 0x1E -- until it closes the screen through requestFadeResult
 * (per-frame update updateControllerWaitCountdown, confirm handler handleControllerWaitConfirm). */
typedef struct ControllerWait {
    char pad0[0x18];
    s32 controllerIndex;      /* +0x18: rjoy controller slot to watch */
    unsigned char ready;      /* +0x1C: that controller's ready flag */
    char pad1D[3];
    float timer;              /* +0x20: countdown, in seconds */
} ControllerWait;

#define COUNTDOWN_SECONDS 2.0f /* the countdown every restart begins from */

#pragma scheduling invalid_target
/* Restart the controller-wait countdown: put the timer back to its full two
 * seconds and sample the watched controller's ready flag (rjoy state record
 * +0x124, RjoyIsReady) once.  The per-frame update updateControllerWaitCountdown holds the timer
 * here while the controller stays ready and counts it down once it is not. */
/* Restart the controller-wait countdown: reset the timer to its full 2 seconds and sample the watched controller's ready flag once. */ void restartControllerWaitCountdown(ControllerWait *wait) {
    wait->timer = COUNTDOWN_SECONDS;
    wait->ready = RjoyIsReady(wait->controllerIndex);
}
#pragma scheduling on
/* Per-frame update of the controller-wait element: sample the watched controller's
 * ready flag, hold the countdown at two seconds while it is ready (hiding UI group
 * 0x1E), otherwise run the countdown down (showing the group); at zero, request the
 * fade result that closes the screen. */
void updateControllerWaitCountdown(ControllerWait *wait) {
    unsigned char ready;

    ready = RjoyIsReady(wait->controllerIndex);
    wait->ready = ready;
    if (ready != 0) {
        wait->timer = COUNTDOWN_SECONDS;
        hideActiveWindowGroup(0x1E);
    } else {
        wait->timer -= getFrameDeltaTime();
        showActiveWindowGroup(0x1E);
    }
    if (wait->timer < s_floatEpsilon[0]) {
        requestFadeResult(wait, 0);
    }
}

int handleControllerWaitConfirm(ControllerWait *wait, s32 button) {
    /* Confirm handler: while the watched controller is not ready, the confirm
     * button (13) skips the wait and closes the screen; returns 1 when consumed. */
    if (wait->ready == 0 && button == 13) {
        requestFadeResult(wait, 0);
        return 1;
    } else {
        return 0;
    }
}

#define FADE_ZERO      lbl_805638B0 /* 0.0f */
#define FADE_ONE       gFullMusicVolume /* 1.0f */
#define FADE_MILLIS    lbl_805638D0 /* 500.0f: length of a fade ramp, in ms */
#define FADE_ALPHA_MAX lbl_805638D4 /* 255.0f */
#define FADE_ROUND     lbl_805638D8 /* 0.5f, added for round-to-nearest */
extern float lbl_805638D0, lbl_805638D4, lbl_805638D8;
extern s32 drawFullscreenQuad(s32);
/* Drive a white full-screen fade overlay's alpha: opaque at start, clear through the middle, opaque again at the end, then draw it as ARGB. */ void updateFadeOverlay(void *effect)
{
  register s32 elapsed;
  s32 duration;
  s32 alpha;
  s32 truncatedAlpha;
  s32 nonNegative;
  float factor;
  float scaled;
  float endFade;
  float rounded;
  s32 nowMs;
  /* Drive a white overlay's alpha: opaque at the start, clear through the
   * middle, opaque again at the end, then apply it as ARGB. */
  nowMs = KERNEL_GetTimeMs();
  factor = FADE_ZERO;
  elapsed = nowMs - (*((s32 *) (((char *) effect) + 0x1C)));
  if (elapsed < 0x1F4)
  {
    factor = (factor > (FADE_ONE - (((float) elapsed) / FADE_MILLIS)))
      ? factor : (FADE_ONE - (((float) elapsed) / FADE_MILLIS));
  }
  duration = *((s32 *) (((char *) effect) + 0x20));
  if ((duration != 0) || ((*((s32 *) (((char *) effect) + 0x18))) != 1))
  {
    if (elapsed > (duration - 0x1F4))
    {
      endFade = FADE_ONE - (((float) (duration - elapsed)) / FADE_MILLIS);
      factor = (factor > endFade) ? factor : endFade;
    }
  }
  scaled = FADE_ALPHA_MAX * factor;
  if (scaled < FADE_ZERO)
  {
    rounded = scaled - FADE_ROUND;
  }
  else
  {
    rounded = FADE_ROUND + scaled;
  }
  truncatedAlpha = (s32) rounded;
  nonNegative = truncatedAlpha & (((-truncatedAlpha) & (~truncatedAlpha)) >> 31);
  alpha = (nonNegative < 0xFF) ? nonNegative : 0xFF;
  drawFullscreenQuad((alpha << 24) | 0xFFFFFF);
}

/* An "mdemo" end-of-demo timer: the demo window opens at startMs (a
 * KERNEL_GetTimeMs() millisecond stamp) and stays open durationMs milliseconds;
 * endingType says how the demo is ended once the window has run out. */
typedef struct MdemoEnding {
    char pad0[0x18];
    s32 endingType;   /* +0x18: 1, 2 or 4; also the bit set in musicEndings */
    s32 startMs;      /* +0x1C: when the window opened */
    s32 durationMs;   /* +0x20: how long it stays open */
    char pad24[4];    /* +0x24: another field, not read here */
    s32 musicEndings; /* +0x28: ending types that fade the music out first */
} MdemoEnding;

extern float lbl_805638DC;
extern char lbl_803438A0[];
extern void stopMusic(void);
#define MUSIC_FADE_MS 0x190        /* 400: ms of music fade-out before the end */
#define MUSIC_FADE_F  lbl_805638DC /* the same 400 ms as a float */
#define UNHANDLED_ENDING lbl_803438A0 /* "mdemo: unhandled ending type %d" */

#pragma push
#pragma scheduling invalid_target
/* Run one frame of an mdemo's end timer: fade the music over the last 400 ms of the window when this ending type fades music, then end the demo with a type-specific result and restore music volume. */ void updateMdemoEnding(MdemoEnding *demo) {
    /* Run one frame of an mdemo end-of-demo timer.  Over the last 400 ms of the
     * demo window the music is faded out - for the ending types flagged in
     * musicEndings, and only while a tune is playing (getMusicPlayFlag) - and once
     * the window has run out the fade-out that ends the demo is requested, with
     * a result code saying which ending it was; the music is then stopped and
     * its volume put back.  A type-1 demo with no duration ends on its own, so
     * this timer does nothing for it. */
    register s32 now;
    s32 duration;
    register s32 elapsed;

    if (demo->durationMs == 0 && demo->endingType == 1)
        return;

    now = KERNEL_GetTimeMs();
    if ((demo->musicEndings & demo->endingType) != 0 && getMusicPlayFlag() != 0) {
        elapsed = now - demo->startMs;
        duration = demo->durationMs;
        if (elapsed > duration - MUSIC_FADE_MS) {
            float volume = FADE_ONE;
            float remaining = (float)(duration - elapsed) / MUSIC_FADE_F;
            volume = volume < remaining ? volume : remaining;
            volume = volume > FADE_ZERO ? volume : FADE_ZERO;
            setMusicVolumeScaledBySaved(volume);
        }
    }

    if (now > demo->startMs + demo->durationMs) {
        switch (demo->endingType) {
        case 1: requestFadeResult(demo, -0xEA); break;
        case 4: requestFadeResult(demo, -1); break;
        case 2: requestFadeResult(demo, -2); break;
        default: Abend_Panic(UNHANDLED_ENDING, demo->endingType); break;
        }
        if ((demo->musicEndings & demo->endingType) != 0 && getMusicPlayFlag() != 0) {
            stopMusic();
            setMusicVolumeScaledBySaved(FADE_ONE);
        }
    }
}
#pragma pop
/* Timed input window for a stunt tracker: while ready and inside the window, an enabled button 13/27 press latches state 2/4 and restarts the window; returns 1 when a press was latched. */ s32 checkStuntInputWindow(void *tracker, s32 button) {
    s32 nowMs, startMs, durationMs;
    /* Timed input window for a stunt tracker (+0x18 state, +0x1C start ms,
     * +0x20 duration ms, +0x24 enabled-button mask): while ready (state 1)
     * and inside the window, an enabled button 13/27 press moves the state
     * to 2/4 and restarts the window. */
    nowMs = KERNEL_GetTimeMs();
    startMs = *(s32 *)((char *)tracker + 0x1C);
    if (nowMs < startMs + 750) return 0;
    durationMs = *(s32 *)((char *)tracker + 0x20);
    if (durationMs != 0 && nowMs - startMs > durationMs - 500) return 0;
    if (*(s32 *)((char *)tracker + 0x18) != 1) return 0;
    switch (button) {
    case 27:
        if (*(s32 *)((char *)tracker + 0x24) & 2)
            *(s32 *)((char *)tracker + 0x18) = 4;
        else return 0;
        break;
    case 13:
        if (*(s32 *)((char *)tracker + 0x24) & 1)
            *(s32 *)((char *)tracker + 0x18) = 2;
        else return 0;
        break;
    default: return 0;
    }
    *(s32 *)((char *)tracker + 0x1C) = nowMs - *(s32 *)((char *)tracker + 0x20) + 500;
    return 1;
}
#pragma scheduling on
/* Initializes the object: clears the flag byte at +0x1C, records the current time at +0x18, and triggers action 1 or 2 depending on isWidescreenMode(). */
/* Starts the screen wait state: clears the waited byte (+0x1C), stamps the current time at +0x18, and hides the active window group (action 1 in widescreen, else 2). */ void startScreenWaitState(void *obj) {
    unsigned char *objBytes = (unsigned char *)obj;

    *(objBytes + 0x1C) = 0;
    *(s32 *)((char *)obj + 0x18) = KERNEL_GetTimeMs();
    if (isWidescreenMode() != 0) {
        hideActiveWindowGroup(1);
    } else {
        hideActiveWindowGroup(2);
    }
}

/* Screen wait timeout (15 s): while the object's "waited" byte (+0x1C) is still clear
 * 15000 ms after the start stamp at +0x18, ask the screen loop to exit with code -2. */
void checkScreenWaitTimeout15s(void *obj) {
    /* The wait state startScreenWaitState sets up in this object. */
    struct WaitTimer {
        char pad[0x18];
        s32 startTime;        /* +0x18 KERNEL_GetTimeMs() millisecond stamp */
        unsigned char waited; /* +0x1C cleared on start, set to stop the timeout */
    };
    struct WaitTimer *wait = (struct WaitTimer *)obj;

    if (wait->waited == 0 && KERNEL_GetTimeMs() - wait->startTime >= 15000) {
        requestFade(-2);
    }
}

/* Screen wait timeout (1.5 s): while the object's "waited" byte (+0x1C) is still clear
 * 1500 ms after the start stamp taken at +0x18, ask the screen loop to exit with code -2.
 * Returns 1 so the caller keeps the wait running. */
s32 checkScreenWaitTimeout(void *arg0) {
    /* The wait state startScreenWaitState sets up in this object. */
    struct WaitTimer {
        char pad[0x18];
        s32 startTime;        /* +0x18 KERNEL_GetTimeMs() millisecond stamp */
        unsigned char waited; /* +0x1C cleared on start, set to stop the timeout */
    };
    struct WaitTimer *wait = (struct WaitTimer *)arg0;

    if (wait->waited == 0 && KERNEL_GetTimeMs() - wait->startTime >= 1500) {
        requestFade(-2);
    }
    return 1;
}

extern float lbl_805638E0, lbl_805638E4, lbl_805638E8, lbl_805638EC, lbl_805638F0, lbl_805638F4, lbl_805638F8, lbl_805638FC, lbl_80563900;
extern char sMexicoLabel, sFijiLabel;
extern float getPictureWidth(s32, s32);
extern void drawPicture(s32, s32, float, float, float);
extern void drawPictureScaled(s32, s32, s32, float, float, float, float, float);
extern void drawTextStyled(s32, char *, float, float, ...);
extern int __cntlzw(unsigned int);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling on
/* Draws the cup-select tile row: for each of the tileCount slots it draws the cup model
   (highlighted "tile_cup_s.art" for the chosen index chosenIndex, otherwise "tile_cup.art"),
   the track image and the country label ("FIJI" for slot 0, otherwise "MEXICO"), tinting
   unselected art and text grey (0xC0202020); then eases the scroll offset tileScroll toward
   the chosen index chosenIndex by 5% per frame. */
void drawCupTiles(const void *widget)
{
  cupTileWidget *tile = (cupTileWidget *)widget;
  int cupModel;
  int slot;
  int selected;
  float scroll;

  for (slot = 0; slot < tile->tileCount; slot++)
  {
    float offset = 300.0f * ((float)slot - tile->tileScroll) - 100.0f;
    selected = (slot == tile->chosenIndex);
    if (selected)
    {
      cupModel = tile->highlightedCupArt;
    }
    else
    {
      cupModel = tile->cupArt;
    }
    drawPicture(cupModel, 0, (200.0f + offset) - getPictureWidth(cupModel, 0), 100.0f, 0.0f);
    ((void (*)(s32, s32, float, float, float, float, float, s32))drawPictureScaled)(
        tile->trackImageArt, slot, 30.0f + offset, 70.0f, 0.0f, 140.0f, 140.0f,
        selected ? -0x100 : (int)0xC0202020);
    {
      s32 *text = tile->labelObject;
      text[1] = selected ? -0x100 : (int)0xC0202020;
    }
    ((void (*)(float, float, s32, char *, ...))drawTextStyled)(
        (100.0f + offset) - 20.0f, -86.0f, (s32)tile->labelObject,
        (slot == 0) ? &sFijiLabel : &sMexicoLabel);
  }

  {
    float target = (float)tile->chosenIndex;
    scroll = tile->tileScroll;
    tile->tileScroll += (target - scroll) * 0.05f;
  }
}
#pragma pop
/* Handle menu navigation input: adjust selected index at +0x28 within [0, count at +0x24), calling playUiSound(0) on move or (1) on boundary. */
s32 handleMenuNavInput(void *menu, s32 input) {
    s32 *index = (s32 *)((char *)menu + 0x28);

    switch (input) {
    case 0x126:
        break;
    case 0x125:
        if (*index > 0) {
            playUiSound(0);
            *index = *index - 1;
        } else {
            playUiSound(1);
        }
        break;
    case 0x127:
        if (*index + 1 < *(s32 *)((char *)menu + 0x24)) {
            playUiSound(0);
            *index = *index + 1;
        } else {
            playUiSound(1);
        }
        break;
    }
    return 0;
}

/* One entry of the UI group list applyMenuGroupVisibility walks. */
typedef struct UIGroupEntry {
    s32 groupId;           /* 0x00: group handed to UIShowGroup/UIHideGroup */
    unsigned char shown;   /* 0x04: non-zero shows the group, zero hides it */
} UIGroupEntry;            /* 8 bytes */

/* Head of such a list, as kept by the menu object applyMenuGroupVisibility is called with. */
typedef struct UIGroupList {
    char pad00[0x18];
    UIGroupEntry *entries; /* 0x18 */
    s32 count;             /* 0x1C */
} UIGroupList;

#pragma push
#pragma optimization_level 3
/* Show or hide every UI group of a menu: walks the list of entries and calls
 * UIShowGroup (showActiveWindowGroup) for the ones flagged shown, UIHideGroup
 * (hideActiveWindowGroup) for the rest, on the window those two pick up themselves. */
void applyMenuGroupVisibility(void *menu) {
    s32 offset = 0;
    s32 i = 0;
    register UIGroupList *list = (UIGroupList *)menu;
    while (i < list->count) {
        UIGroupEntry *entry = (UIGroupEntry *)((char *)list->entries + offset);
        if (entry->shown != 0)
            showActiveWindowGroup(entry->groupId);
        else
            hideActiveWindowGroup(entry->groupId);
        offset += 8;
        i += 1;
    }
}
#pragma pop
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma dont_inline showNintendoLogo
#pragma dont_inline showMonsterLogo
#pragma dont_inline showDolbyLogo
#pragma dont_inline fadeOutMusic
