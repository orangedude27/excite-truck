// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
typedef void FN81138_RET;
#pragma cplusplus on
namespace ebi {
namespace title {
class TPlaneSub {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual int v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
};

class TBlackPlane {
public:
    TBlackPlane() {}
    void* m_pad;
    TPlaneSub* m_a;
    TPlaneSub* m_b;
    void updateAfterCamera();
};

class TPlaneObj {
public:
    char pad[0x1c];
    TPlaneSub* m_sub;
};
}
}
#pragma cplusplus reset
#pragma cplusplus on
struct Fn8027F288Obj {
    virtual void v0();
    virtual void v1();
    virtual const char *getName();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int v8();
    virtual void v9();
    virtual int v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int v14();
    virtual void v15();
    virtual int v16();
};
#pragma cplusplus reset
typedef struct Fn8027F958Widget {
    void *vtable;
    char pad04[0x10];
    int unk14;
    unsigned char unk18;
    char pad19[7];
    int unk20, unk24;
    char pad28[0x10];
    float unk38, unk3C;
    int unk40;
    unsigned char unk44;
    char pad45[0xB];
    unsigned char unk50;
    char pad51[0xB];
    unsigned char unk5C;
    char pad5D[3];
    void *object;
    unsigned char unk64;
    char pad65[0xB];
    int unk70;
    unsigned char unk74;
    char pad75[9];
    unsigned char unk7E;
    char pad7F[0x31];
    int unkB0;
    float values[6];
    unsigned char unkCC;
    char padCD[3];
} Fn8027F958Widget;
typedef struct Fn8027F958Entry {
    void *label;
    int type;
    void *value;
    int flags;
    int id;
} Fn8027F958Entry;
typedef struct Fn8027F958Menu {
    int header[5];
    Fn8027F958Entry entries[32];
    int footer[5];
} Fn8027F958Menu;
typedef struct Fn8027F958Local {
    int textIds[3][3];
    Fn8027F958Menu menu;
} Fn8027F958Local;
typedef struct Fn8027F958Stack {
    int textIds[3][3];
    Fn8027F958Menu menu;
    int pad;
    Fn8027F958Widget widgets[5];
    int tail[4];
} Fn8027F958Stack;

#pragma cplusplus on
struct Fn802857A8Child {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual int v10(); virtual int v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual int v15(); virtual int v16(); virtual int v17(); virtual int v18();
};
struct Fn802857A8Drawer {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(const char *);
};
#pragma cplusplus reset
struct Fn80283E28Vt { void *pad[3]; char *(*v3)(void *); void *pad2[3]; char *(*v7)(void *); int (*v8)(void *); int (*v9)(void *); };
struct Fn80283E28Sub { struct Fn80283E28Vt *vt; };
struct Fn80283E28Obj { char pad[0x60]; struct Fn80283E28Sub *sub; };
struct Fn80283E28List { struct Fn80283E28Obj **items; int count; };
static struct Fn80283E28Obj *fn_80283E28_get(struct Fn80283E28List *l, int i) {
    if (i >= 0 && i < l->count && l->items[i]->sub != 0) return l->items[i];
    return 0;
}
extern char sEventPathNoBestText[];
extern int gSelectedRecordId;
extern int fn_80128668();
extern void initCareerManager(void);
extern char sEbiListWidgetVtable[];
extern unsigned int gSelectedEntry;
 struct Fn8027F834List { void **items; int count; int pad[2]; };
 extern struct Fn8027F834List gUiEntryList;
struct Fn8027F958Global {
    int fields[5];
    char pad[0x4B];
    struct Fn8027F834List list;
    char pad2[0x18];
    char name[0x90];
};
 

/* One entry of the ebi UI's record list: it shows the record its +0x60 child points at
   and carries the flags the list walks to move the selection (selectedEbiEntry) over it.
   Built by buildEbiRecordListItem, destroyed by destroyEbiRecordListItem. */
struct EbiListItem {
    void *vtable;            /* 0x00 */
    char pad04[0x10];
    int unk14;               /* 0x14 */
    unsigned char flag18;    /* 0x18 */
    char pad19[7];
    int unk20;               /* 0x20 */
    int state24;             /* 0x24 2 while alive, 1 once destroyed */
    char pad28[0x10];
    float unk38;             /* 0x38 */
    float unk3C;             /* 0x3C */
    int unk40;               /* 0x40 */
    unsigned char flag44;    /* 0x44 */
    char pad45[0xB];
    unsigned char flag50;    /* 0x50 */
    char pad51[0xB];
    unsigned char flag5C;    /* 0x5C */
    char pad5D[3];
    void *child;             /* 0x60 the record this entry lists */
    char pad64[8];
    char name[0x1E];         /* 0x6C the child's name, copied in at build */
    char text[0xA];          /* 0x8A */
    int selected;            /* 0x94 this entry is the current selection */
    unsigned char flag98;    /* 0x98 */
    unsigned char flag99;    /* 0x99 */
    char pad9A[2];
    int mode;                /* 0x9C */
};

/* The live entries of that list: the list at gUiMenuState+0xE0, entry pointers at
   +0x00 and the count at +0x04. */
#define EBI_ITEMS ((void **)ebiEntryList[0])
#define EBI_ITEM_COUNT (ebiEntryList[1])

extern void *gCareerManager;
#pragma dont_inline on
#pragma push
#pragma cplusplus on
#pragma push
#pragma cplusplus on
extern "C" void *createUIObjects(void);
extern "C" const char *getEventNameById(unsigned int);
extern "C" void *gCareerManager;
extern "C" char gCareerUiStrings[];
extern "C" char sBronzeText;
extern "C" char sSilverText;
extern "C" char sGoldText;
extern "C" char sDiamondText;
extern "C" char sNormalText;
extern "C" char sOutlineText;
extern "C" void initCareerManager(void) {
    class InitObj {
    public:
        virtual void v0();
        virtual void v1(const void *, const void *, int);
        virtual void v2(const void *, const void *);
        virtual void v3(const void *, const void *, int);
        virtual void v4();
        virtual void v5();
    };
    #pragma opt_propagation off
    const char *base = gCareerUiStrings;
    const char *idName;
    gCareerManager = ((void *(*)(void))createUIObjects)();
    ((InitObj *)gCareerManager)->v1(base, base+0x14, 4);
    ((InitObj *)gCareerManager)->v1(base+0x24, base+0x14, 3);
    ((InitObj *)gCareerManager)->v1(base+0x30, base+0x14, 1);
    ((InitObj *)gCareerManager)->v1(base+0x3c, base+0x14, 2);
    ((InitObj *)gCareerManager)->v1(base+0x48, base+0x14, 4);
    idName = getEventNameById(0x180201);
    ((InitObj *)gCareerManager)->v1(idName, base+0x58, 1);
    idName = getEventNameById(0x180302);
    ((InitObj *)gCareerManager)->v1(idName, base+0x58, 2);
    ((InitObj *)gCareerManager)->v1(base+0x68, base+0x58, 1);
    ((InitObj *)gCareerManager)->v1(&sBronzeText, base+0x78, 0);
    ((InitObj *)gCareerManager)->v1(&sSilverText, base+0x78, 1);
    ((InitObj *)gCareerManager)->v1(&sGoldText, base+0x78, 2);
    ((InitObj *)gCareerManager)->v1(base+0x88, base+0x78, 3);
    ((InitObj *)gCareerManager)->v1(&sDiamondText, base+0x78, 4);
    ((InitObj *)gCareerManager)->v1(base+0x94, base+0x78, 5);
    ((InitObj *)gCareerManager)->v1(base+0xA0, base+0xB4, 1);
    ((InitObj *)gCareerManager)->v1(base+0xC0, base+0xB4, 0);
    ((InitObj *)gCareerManager)->v1(base+0xD0, base+0xE0, 0);
    ((InitObj *)gCareerManager)->v1(base+0xF0, base+0xE0, 1);
    ((InitObj *)gCareerManager)->v1(base+0x100, base+0x110, 0);
    ((InitObj *)gCareerManager)->v1(base+0x120, base+0x110, 1);
    ((InitObj *)gCareerManager)->v1(base+0x130, base+0x140, 6);
    ((InitObj *)gCareerManager)->v2(&sNormalText, base+0x14C);
    ((InitObj *)gCareerManager)->v2(&sOutlineText, base+0x158);
    ((InitObj *)gCareerManager)->v3(base+0x164, base+0x174, 1);
    ((InitObj *)gCareerManager)->v3(base+0x180, base+0x190, 0);
    ((InitObj *)gCareerManager)->v3(base+0x1A0, base+0x1AC, 0);
    ((InitObj *)gCareerManager)->v3(base+0x1BC, base+0x1D0, 0);
    ((InitObj *)gCareerManager)->v3(base+0x1E0, base+0x1D0, 0);
    ((InitObj *)gCareerManager)->v3(base+0x1F8, base+0x204, 0);
    ((InitObj *)gCareerManager)->v3(base+0x214, base+0x190, 0);
    ((InitObj *)gCareerManager)->v3(base+0x228, base+0x238, 0);
}
#pragma scheduling reset
#pragma cplusplus reset
#pragma pop

extern "C" void destroyCareerManager(void) {
    /* Destroy the singleton career manager object, if present, and clear the global pointer. */
    class Obj {
    public:
        virtual void destroy(int);
    };
    if (gCareerManager != 0) {
        ((Obj *)gCareerManager)->destroy(1);
    }
    gCareerManager = 0;
}
#pragma cplusplus reset
#pragma pop
#pragma dont_inline reset
#pragma dont_inline on
/* Return the singleton career/UI manager object created by createUIObjects. */ void* getCareerManager(void) {
#define gCareerObj gCareerManager
    /* Get the singleton career/UI manager object created by initCareerManager. */
    return gCareerObj;
#undef gCareerObj
}
#pragma dont_inline reset

extern int runDescriptorUiFlow(int *, int, int, int, int, int, int, int);
extern int sTitlePopupHeaderWords;
extern int sMessageItemName;
__declspec(section ".data") extern int sTitlePopupHeaderWords;
__declspec(section ".data") extern int gUiMenuState;
__declspec(section ".data") extern int sMessageItemName;
__declspec(section ".data") extern int sTitleItemName;
__declspec(section ".data") extern int sEmptyItemLabel;
/* One line of a debug menu passed to runDescriptorUiFlow (see text_8025E034_.c). */
typedef struct CareerMenuItem {
    void *name;
    int type;
    void *data;
    int a;
    int b;
} CareerMenuItem;
typedef struct CareerMenu {
    int w0;
    CareerMenuItem *items;
    int w2;
    int w3;
    int w4;
} CareerMenu;
static inline void CareerMenuItemSet(CareerMenuItem *item, void *name, int type, void *data, int a, int b) {
    item->name = name;
    item->type = type;
    item->data = data;
    item->a = a;
    item->b = b;
}
#pragma use_lmw_stmw off
#pragma opt_propagation off
/* Title message popup; shows a popup with the given name/text pair. */
void showTitleMessagePopup(int arg0, int arg1, int arg2) {
    CareerMenu menu;
    CareerMenuItem items[4];
    int c0 = 0;
    int c3 = 3;
    void *s1 = &sMessageItemName;
    void *s0 = &sTitleItemName;
    int c6 = 6;
    void *s2 = &sEmptyItemLabel;
    int cm2 = -2;
    int c13 = 13;
    int *atable = (int *)&sTitlePopupHeaderWords;
    int *bp = (int *)&gUiMenuState;
    int b0 = bp[0];
    int b1 = bp[1];
    int b2 = bp[2];
    int b3 = bp[3];
    int b4 = bp[4];
    int a0 = *atable++;
    int a2 = atable[1];
    int a3 = atable[2];
    int a4 = atable[3];
    void *temp;
    void *temp2;
    void *temp3;
    temp3 = (void *)arg0;
    temp2 = temp3;
    temp = temp2;
    CareerMenuItemSet(&items[0], s0, c3, temp, c0, c0);
    CareerMenuItemSet(&items[1], s1, c3, (void *)arg1, c0, c0);
    CareerMenuItemSet(&items[2], s2, c6, (void *)c0, cm2, c13);
    CareerMenuItemSet(&items[3], (void *)b0, b1, (void *)b2, b3, b4);
    menu.w2 = a2;
    menu.w0 = a0;
    menu.w3 = a3;
    menu.w4 = a4;
    menu.items = items;
    ((int (*)(void *, int, int, int, int, int, int, int))runDescriptorUiFlow)(&menu, -999, -999, 1, a4, a3, a2, a0);
#pragma opt_propagation on
#pragma scheduling invalid_target
}
/* Set the one-shot career level-up flag when `selection` is 2, then refresh
 * the menu; the flag drives playCareerLevelUpSound's unlock sound. */
/* Set the selection-mode-2 flag when selection is 2, then request the uiAnime value refresh. */ void setSelectionMode2Flag(int selection) {
    extern unsigned char selectionMode2Flag;
    extern int uiAnimeScriptGetSetValue(void);
    *(signed char*)&selectionMode2Flag = (selection == 2);
    uiAnimeScriptGetSetValue();
}

#pragma cplusplus on
struct CareerObj_8027EE88 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12(const char *);
};
#pragma cplusplus off

#pragma push
#pragma cplusplus on
#pragma dont_inline on
extern "C" unsigned char selectionMode2Flag, careerLevelUpSoundPlayed;
extern "C" const char sUnlockedCareerLevelUpSfx[];
extern "C" void *getCareerManager(void);
/* One-shot trigger to play the career level-up unlock sound. */
/* Once per session in selection mode 2, plays the "unlocked_career_a_levelup.sfx" unlock sound via the career object. */ extern "C" int playCareerLevelUpSound(void) {
    if (careerLevelUpSoundPlayed == 0 && selectionMode2Flag != 0) {
        careerLevelUpSoundPlayed = 1;
        CareerObj_8027EE88 *careerObj = (CareerObj_8027EE88 *)getCareerManager();
        careerObj->f12(sUnlockedCareerLevelUpSfx);
    }
    return 0;
}
#pragma dont_inline reset

#pragma push
#pragma use_lmw_stmw off
#pragma opt_propagation off
extern "C" void showCareerDifficultyUnlockPopup(int arg0) {
    /* Shows the "career difficulty unlocked" popup for event `arg0`: builds the
     * "EventPath:CAREER_DIFFICULTY_%d_UNLOCKED" text, resolves the congratulations
     * text, and runs the title/message descriptor popup flow. */
    extern void boundedSprintf(char *, int, const char *, ...);
    extern int getLocalizedText(int);
    extern int sDifficultyPopupHeaderWords[];
    extern int sDifficultyPopupExtraWords[];
    extern char sCareerDifficultyUnlockedEventPath[];
    extern char sEventPathCongratulationsText[];
    extern char gLocalizedTextBuffer[];
    extern int sMessageFieldName;
    extern int sTitleFieldName;
    extern int dbgEmptyLabel;
    char buffer[100];
    int objects[6][5];
    int desc[5];
    int arr[3];
    int index;
    
    int hash2;
    int *atable;
    int a0, a1, a2;
    register int d1, d2, d3, d4;
    register int b0, b1, b2, b3, b4;
    register int zero = 0;
    register int three;
    register int six, b860, minusTwo, thirteen, eight, bab8, two;
    register void *func;
    int *temp;

    boundedSprintf(buffer, 0x64, sCareerDifficultyUnlockedEventPath, arg0);
    objects[0][0] = zero;
    objects[0][1] = 5;
    objects[0][2] = (int)gLocalizedTextBuffer;
    index = arg0 - 1;
    objects[0][3] = zero;
    objects[0][4] = zero;
    arg0 = ((int (*)(int, int))getLocalizedText)((int)sEventPathCongratulationsText, (int)gLocalizedTextBuffer);
    three = 3;
    objects[1][3] = 0;
    objects[1][0] = (int)&sTitleFieldName;
    objects[1][1] = three;
    objects[1][2] = arg0;
    objects[1][4] = zero;
    hash2 = getLocalizedText((int)buffer);
    atable = (int *)sDifficultyPopupHeaderWords;
    arr[0] = *atable++;
    arr[2] = atable[1];
    arr[1] = atable[0];
    d1 = sDifficultyPopupExtraWords[1];
    d2 = sDifficultyPopupExtraWords[2];
    d3 = sDifficultyPopupExtraWords[3];
    d4 = sDifficultyPopupExtraWords[4];
    b0 = ((int *)&gUiMenuState)[0];
    temp = (int *)&gUiMenuState;
    b1 = temp[1];
    b4 = temp[4];
    b3 = temp[3];
    b2 = temp[2];
    func = (void *)setSelectionMode2Flag;
    six = 6;
    b860 = sEmptyItemLabel;
    minusTwo = -2;
    thirteen = 13;
    eight = 8;
    bab8 = (int)&dbgEmptyLabel;
    two = 2;
    objects[2][0] = (int)&sMessageFieldName;
    objects[2][1] = three;
    objects[2][2] = hash2;
    objects[3][1] = six;
    objects[3][0] = b860;
    objects[2][3] = 0;
    objects[2][4] = zero;
    objects[3][2] = zero;
    objects[3][3] = minusTwo;
    objects[3][4] = thirteen;
    objects[4][0] = bab8;
    objects[4][1] = eight;
    objects[4][2] = (int)func;
    objects[4][3] = two;
    objects[4][4] = zero;
    objects[5][0] = b0;
    objects[5][4] = b4;
    objects[5][1] = b1;
    objects[5][2] = b2;
    objects[5][3] = b3;
    desc[4] = d4;
    desc[3] = d3;
    desc[2] = d2;
    desc[1] = d1;
    desc[0] = arr[index];
    desc[1] = (int)objects;
    selectionMode2Flag = 0;
    careerLevelUpSoundPlayed = 0;
    ((int (*)(void *, int, int, int))runDescriptorUiFlow)(desc, -999, -999, 1);
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
#pragma opt_propagation off
extern "C" void showUnlockMessagePopup(int arg0) {
    /* Shows the title message popup for an unlocked entry: formats the
     * localized message at base+0x3D8 with the entry number, fills the
     * title/message fields from the UI menu state, and runs the popup flow. */
    extern void boundedSprintf(char *, int, const char *, ...);
    extern int getLocalizedText(int);
    extern char sUnlockPopupHeaderWords[];
    extern char gLocalizedTextBuffer[];
    extern int sTitleFieldName;
    extern int sMessageFieldName;
    struct Local {
        int args[30];
        char buffer[0x64];
        char pad[8];
    } local;
    register const char *base = gCareerUiStrings;
    register int result1;
    int result2;
    int *atable;
    int b0, b1, b2, b3, b4;
    int a0, a2, a3, a4;
    register int c7d8, six, b860, minusTwo, thirteen;
    register int z0, z1, z2;

    boundedSprintf(local.buffer, 0x64, base + 0x3D8, arg0);
    z0 = 0;
    local.args[5] = z0;
    local.args[6] = 5;
    local.args[7] = (int)gLocalizedTextBuffer;
    z1 = 0;
    local.args[8] = z0;
    local.args[9] = z0;
    result1 = getLocalizedText((int)(base + 0x40C));
    local.args[12] = result1;
    local.args[10] = (int)&sTitleFieldName;
    local.args[11] = 3;
    z2 = 0;
    local.args[13] = z1;
    local.args[14] = z0;
    result2 = getLocalizedText((int)local.buffer);
    local.args[16] = 3;

    b0 = ((int *)&gUiMenuState)[0];
    b1 = ((int *)&gUiMenuState)[1];
    b2 = ((int *)&gUiMenuState)[2];
    b3 = ((int *)&gUiMenuState)[3];
    b4 = ((int *)&gUiMenuState)[4];
    atable = (int *)sUnlockPopupHeaderWords;
    a0 = *atable++;
    a2 = atable[1];
    a3 = atable[2];
    a4 = atable[3];
    c7d8 = (int)&sMessageFieldName;
    six = 6;
    b860 = (int)&sEmptyItemLabel;
    minusTwo = -2;
    thirteen = 13;
    local.args[15] = c7d8;
    local.args[17] = result2;
    local.args[18] = z2;
    local.args[19] = z0;
    local.args[21] = six;
    local.args[20] = b860;
    local.args[22] = z0;
    local.args[23] = minusTwo;
    local.args[24] = thirteen;
    local.args[25] = b0;
    local.args[26] = b1;
    local.args[27] = b2;
    local.args[28] = b3;
    local.args[29] = b4;
    local.args[0] = a0;
    local.args[2] = a2;
    local.args[3] = a3;
    local.args[4] = a4;
    local.args[1] = (int)&local.args[5];
    class Draw {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void use(const char *);
    };
    ((Draw *)getCareerManager())->use(base + 0x214);
    ((int (*)(int *, int, int, int))runDescriptorUiFlow)(
        local.args, -0x3E7, -0x3E7, 1);
}
#pragma pop

struct AnimWaitList {
    char pad[0x40];
    char *buffer;
    volatile int count;
    int max;
};

#pragma cplusplus on
extern "C" void Abend_Log(const char *, ...);
extern "C" int gActiveUiListState;
extern "C" const char sAnimWaitListFullMsg[];
#pragma scheduling invalid_target
/* Appends a fixed-size (0x1E-byte) copy of src into the string buffer managed
 * by the global state in gActiveUiListState, or reports overflow via Abend_Log. */
/* Copies an animation name (at most 0x1E bytes) into the pending wait list's string buffer, logging an overflow message when the list is full. */ extern "C" void addAnimToWaitFor(char *animName) {
    char *out;
    int remainingChars;
    int pendingCount;
    struct AnimWaitList *state = (struct AnimWaitList *)gActiveUiListState;

    if (state == 0) return;
    pendingCount = state->count;
    if (pendingCount + 1 <= state->max) {
        remainingChars = 0x1e;
        out = state->buffer + state->count++ * 0x1e;
        goto enter;
        for (;;) {
            if (--remainingChars <= 0) {
                out[-1] = 0;
                return;
            }
        enter:
            if ((*out++ = *animName++) == 0) {
                return;
            }
        }
    }
    Abend_Log(sAnimWaitListFullMsg, pendingCount);
}

extern "C" void showCareerRecordPopup(Fn8027F288Obj *arg0, Fn8027F288Obj *arg1) {
    typedef int (*GetInt0)(void *);
    typedef const char *(*GetName0)(void *);
    typedef void *(*GetItemAt)(void *, int);
    typedef unsigned char (*GetByte0)(void *);
    typedef char *(*GetString0)(void *);
    typedef void (*Draw8)(void *, void *, int, int, int, int, int, int);
    extern void boundedSprintf(char *, int, const char *, ...);
    extern int getLocalizedText(int);
    extern int runDescriptorUiFlow(int *, int, int, int, int, int, int, int);
    extern void *getCareerManager();
    extern int getPrimaryUiGroup();
    extern int hideActiveWindowGroup(int);
    extern int showActiveWindowGroup(int);
    extern char gCareerUiStrings[];
    extern char sNocupUnlockTitle[];
    extern int sCareerRecordHeaderWords[];
    extern int sTitleFieldName, sMessageFieldName, sPathLabel, sBlankText;
    extern float sFourFloat_805641F8, sFillComplete, sZeroFloat_80564200;
    extern void *gCareerManager;
    extern unsigned int gSelectedEntry;
    struct Entry { void *label; int type; void *value; int flags; int id; };
    struct Frame {
        int sp8, spC;
        int *sp10;
        int sp14, sp18, sp1C;
        char buf20[0x64];
        char buf84[0x64];
        struct Entry obj[10];
        int footer[5];
        int pad1c4;
        Fn8027F958Widget widget;
    } frame;
    register char *strings = gCareerUiStrings;
    register char *state = (char *)&gUiMenuState;
    register struct Fn8027F834List *lst = (struct Fn8027F834List *)(state + 0x50);
    register int zero = 0, two = 2, three = 3, five = 5;
    register int six = 6, minusTwo = -2, thirteen = 0xD;
    register void *item;
    register int rr, i, idx, cnt;
    register void **storage;
    register void *mgr;
    int h1, h2;
    int b0, b1, b2, b3, b4;

    if (arg1 != 0) {
        boundedSprintf(frame.buf84, 0x64, strings + 0x46C,
                    ((GetName0)(*(void ***)arg0)[4])(arg0));
    } else if (arg0 != 0 && ((GetInt0)(*(void ***)arg0)[10])(arg0) != 0) {
        boundedSprintf(frame.buf84, 0x64, strings + 0x488,
                    ((GetName0)(*(void ***)arg0)[4])(arg0));
    } else {
        boundedSprintf(frame.buf84, 0x64, strings + 0x4B0,
                    ((GetName0)(*(void ***)arg0)[4])(arg0));
    }
    rr = getPrimaryUiGroup();
    if (rr != 0) hideActiveWindowGroup(0x1F);

    cnt = lst->count;
    frame.widget.unk14 = zero;
    frame.widget.unk38 = sFourFloat_805641F8;
    frame.widget.unk40 = two;
    frame.widget.unk3C = sFillComplete;
    frame.widget.unk18 = zero;
    frame.widget.unk50 = zero;
    frame.widget.unk5C = zero;
    frame.widget.unk24 = two;
    frame.widget.unk20 = zero;
    frame.widget.unk44 = zero;
    frame.widget.vtable = (void *)sEbiListWidgetVtable;
    frame.widget.object = 0;
    frame.widget.unk64 = zero;
    frame.widget.unk70 = zero;
    frame.widget.unk74 = zero;
    lst->count = cnt + 1;
    storage = *(void ***)(state + 0x50);
    storage[cnt] = &frame.widget;
    frame.widget.unk7E = zero;
    frame.widget.unkB0 = zero;

    if (arg1 != 0) {
        frame.widget.object = arg1;
        i = zero;
        frame.widget.unk64 = 1;
        for (; i < ((GetInt0)(*(void ***)frame.widget.object)[6])(frame.widget.object); ++i) {
            item = ((GetItemAt)(*(void ***)frame.widget.object)[7])(frame.widget.object, i);
            frame.widget.values[i] = ((GetInt0)(*(void ***)item)[16])(item) ? sFillComplete : sZeroFloat_80564200;
        }
        frame.widget.unkCC = ((GetByte0)(*(void ***)frame.widget.object)[10])(frame.widget.object);
    }
    { struct Raw64 { char b[0x64]; } *d = (struct Raw64 *)frame.buf20;
      struct Raw64 *s = (struct Raw64 *)sNocupUnlockTitle; *d = *s; }

    if (arg1 != 0)
        boundedSprintf(frame.buf20, 0x64, strings + 0x4D8,
                    ((GetName0)(*(void ***)arg1)[4])(arg1));
    else
        boundedSprintf(frame.buf20, 0x64, strings + 0x4D8,
                    ((GetName0)(*(void ***)arg0)[4])(arg0));

    mgr = getCareerManager();
    h1 = ((int (*)(void *, void *))(*(void ***)mgr)[10])(mgr, frame.buf20);
    mgr = getCareerManager();
    h2 = ((int (*)(void *, void *))(*(void ***)mgr)[11])(mgr, frame.buf20);
    frame.sp8 = h2;

    frame.obj[0].label = 0;
    frame.obj[0].type = five;
    frame.obj[0].value = (void *)(state + 0x20);
    frame.obj[0].flags = zero;
    frame.obj[0].id = zero;
    frame.obj[1].label = (void *)(strings + 0x4E4);
    frame.obj[1].type = three;
    frame.obj[1].value = (void *)h1;
    frame.obj[1].flags = zero;
    frame.obj[1].id = zero;
    frame.obj[2].label = (void *)(strings + 0x4E4);
    frame.obj[2].type = two;
    frame.obj[2].value = &frame.sp8;
    frame.obj[2].flags = zero;
    frame.obj[2].id = zero;
    frame.obj[3].label = (void *)&sPathLabel;
    frame.obj[3].type = five;
    frame.obj[3].value = &frame.widget;
    frame.obj[3].flags = zero;
    frame.obj[3].id = zero;

    frame.obj[4].label = (void *)(strings + 0x4F0);
    frame.obj[4].type = three;
    frame.obj[4].value = frame.widget.object != 0
        ? ((GetString0)(*(void ***)frame.widget.object)[3])(frame.widget.object)
        : (void *)&sBlankText;
    frame.obj[4].flags = zero;
    frame.obj[4].id = zero;
    frame.obj[5].label = (void *)(strings + 0x4FC);
    frame.obj[5].type = three;
    frame.obj[5].value = &frame.widget.unk7E;
    frame.obj[5].flags = zero;
    frame.obj[5].id = zero;
    frame.obj[6].label = (void *)(strings + 0x4FC);
    frame.obj[6].type = two;
    frame.obj[6].value = &frame.widget.unkB0;
    frame.obj[6].flags = zero;
    frame.obj[6].id = zero;
    frame.obj[7].value = (void *)getLocalizedText((int)(strings + 0x3A8));
    frame.obj[7].label = (void *)&sTitleFieldName;
    frame.obj[7].type = three;
    frame.obj[7].flags = zero;
    frame.obj[7].id = zero;
    frame.obj[8].value = (void *)getLocalizedText((int)frame.buf84);
    frame.obj[8].label = (void *)&sMessageFieldName;
    frame.obj[8].type = three;
    frame.obj[8].flags = zero;
    frame.obj[8].id = zero;
    frame.obj[9].label = (void *)&sEmptyItemLabel;
    frame.obj[9].type = six;
    frame.obj[9].value = 0;
    frame.obj[9].flags = minusTwo;
    frame.obj[9].id = thirteen;
    {
        int *bp = (int *)state;
        b0 = bp[0];
        b1 = bp[1];
        b2 = bp[2];
        b3 = bp[3];
        b4 = bp[4];
    }
    frame.footer[0] = b0;
    frame.footer[1] = b1;
    frame.footer[2] = b2;
    frame.footer[3] = b3;
    frame.footer[4] = b4;
    frame.spC = sCareerRecordHeaderWords[0];
    frame.sp14 = sCareerRecordHeaderWords[2];
    frame.sp18 = sCareerRecordHeaderWords[3];
    frame.sp1C = sCareerRecordHeaderWords[4];
    frame.sp10 = (int *)&frame.obj[0];

    ((Draw8)(*(void ***)gCareerManager)[14])(gCareerManager,
        (void *)(strings + 0x1F8),
        sCareerRecordHeaderWords[4], sCareerRecordHeaderWords[3], sCareerRecordHeaderWords[2], sCareerRecordHeaderWords[0],
        b4, b3);
    ((void (*)(void *, int, int, int))runDescriptorUiFlow)(&frame.spC, -999, -999, 1);

    if (rr != 0) showActiveWindowGroup(0x1F);

    frame.widget.vtable = (void *)sEbiListWidgetVtable;
    if (gSelectedEntry == (unsigned int)&frame.widget) gSelectedEntry = 0;
    {
        void **p = *(void ***)(state + 0x50);
        int n = lst->count;
        idx = 0;
        for (; idx < n; ++idx) {
            if (*p != &frame.widget) goto increment;
            goto found;
        increment:
            ++p;
        }
        idx = -1;
    found:
        ;
    }
    if (idx != -1 && idx >= 0 && idx < (cnt = lst->count)) {
        if (idx != cnt - 1)
            (*(void ***)(state + 0x50))[idx] = (*(void ***)(state + 0x50))[cnt - 1];
        lst->count = lst->count - 1;
    }
    if (&frame.widget != 0) {
        frame.widget.unk18 = zero;
        frame.widget.unk50 = zero;
        frame.widget.unk5C = zero;
        frame.widget.unk24 = 1;
        frame.widget.unk20 = zero;
        frame.widget.unk44 = zero;
    }
}

#pragma scheduling reset
#pragma cplusplus off
static inline int fn_8027F834_find(void **p, void *value, int count) {
    int i = 0;
    for (; i < count; ++i) {
        if (*p != value) goto increment;
        return i;
    increment:
        ++p;
    }
    return -1;
}

#define WIDGET_VTABLE sEbiListWidgetVtable
#define WIDGET_LIST gUiEntryList
#define SELECTED_WIDGET gSelectedEntry
/* Destructor of an ebi list widget (this is slot 0 of the vtable at sEbiListWidgetVtable):
   restore the plain widget vtable, drop the widget from the live-widget list, clear
   the selection when it was the selected widget, mark it destroyed (state24 = 1)
   and, when the flag is above 0, hand its memory back to the allocator. */
void *destroyEbiListItem(struct EbiListItem *widget, int freeMemory) {
    /* Destructor (vtable slot 0) of an ebi record-list item: give the widget back its
       plain vtable, drop it from the live-widget list (swap-with-last, then shrink) and
       from the current-selection slot, clear the flags the list walks, mark it
       destroyed (state 1) and, when asked to, hand its memory back to the allocator. */
    int slot, count;
    if (widget != 0) {
        widget->vtable = WIDGET_VTABLE;
        if (SELECTED_WIDGET == (unsigned int)widget) SELECTED_WIDGET = 0;
        slot = fn_8027F834_find(WIDGET_LIST.items, widget, WIDGET_LIST.count);
        if (slot != -1 && slot >= 0 && slot < (count = *(volatile int *)&WIDGET_LIST.count)) {
            if (slot != count - 1)
                WIDGET_LIST.items[slot] = WIDGET_LIST.items[count - 1];
            *(volatile int *)&WIDGET_LIST.count = *(volatile int *)&WIDGET_LIST.count - 1;
        }
        if (widget != 0) {
            widget->flag18 = 0;
            widget->flag50 = 0;
            widget->flag5C = 0;
            widget->state24 = 1;
            widget->unk20 = 0;
            widget->flag44 = 0;
        }
        if (freeMemory > 0) fn_80128668((int)widget);
    }
    return widget;
}
#undef SELECTED_WIDGET
#undef WIDGET_LIST
#undef WIDGET_VTABLE

#pragma scheduling on
int runEntryPageMenu(int *selection, void *collection) {
    struct Fn8027F958State {
        char pad[0x50];
        struct Fn8027F834List list;
    };
    extern char gCareerUiStrings[];
    extern int dbgEmptyLabel, sEmptyLabel, sBlankText;
    extern int sPath1Label, sPath2Label, sPath3Label, sPath4Label, sPath5Label;
    extern int gSavedListEntry, gReturnToEntry;
    extern void *gPendingUnlockEntry;
    extern unsigned char gAdvanceSelectionPending;
    extern float sFourFloat_805641F8, sFillComplete, sZeroFloat_80564200;
    extern int getLocalizedText(int);
    extern int activateSelectedEntryTrail(void), goBackToListEntry(void), returnToPageEntry(void), prevEntryOnPage(void);
    extern FN81138_RET playSelectionAndUnlockTrails(void);
    extern int nextEntryOnPage(void), isUiObjectSelected(void);
    typedef void *(*GetItem)(void *, int);
    typedef int (*GetInt)(void *);
    typedef unsigned char (*GetByte)(void *);
    typedef char *(*GetString)(void *);
    Fn8027F958Stack stack;
    void *object, *item;
    Fn8027F958Widget *widget;
    void **items, **storage;
    char *const constants = (char *)&sTitlePopupHeaderWords;
    char *const state = (char *)&gUiMenuState;
    char *const strings = gCareerUiStrings;
    float defaultValue;
    float defaultScale;
    void *widgetVtable;
    char *src, *dst;
    int i, j, index, remaining, result, mode, count, reported;
    float *value;
    object = ((GetItem)(*(void ***)collection)[4])(collection, 0);
    mode = ((GetInt)(*(void ***)object)[5])(object);
    defaultScale = sFourFloat_805641F8;
    defaultValue = sFillComplete;
    widgetVtable = sEbiListWidgetVtable;
    index = gUiEntryList.count;
    storage = gUiEntryList.items;
    stack.widgets[0].unk14 = 0;
    stack.widgets[0].unk38 = defaultScale;
    stack.widgets[0].unk40 = 2;
    stack.widgets[0].unk3C = defaultValue;
    stack.widgets[0].unk18 = 0;
    stack.widgets[0].unk50 = 0;
    stack.widgets[0].unk5C = 0;
    stack.widgets[0].unk24 = 2;
    stack.widgets[0].unk20 = 0;
    stack.widgets[0].unk44 = 0;
    stack.widgets[0].vtable = widgetVtable;
    stack.widgets[0].object = 0;
    stack.widgets[0].unk64 = 0;
    stack.widgets[0].unk70 = 0;
    stack.widgets[0].unk74 = 0;
    gUiEntryList.count = index + 1;
    storage[index] = &stack.widgets[0];
    stack.widgets[0].unk7E = 0;
    stack.widgets[0].unkB0 = 0;
    index = gUiEntryList.count;
    storage = gUiEntryList.items;
    stack.widgets[1].unk14 = 0;
    stack.widgets[1].unk38 = defaultScale;
    stack.widgets[1].unk40 = 2;
    stack.widgets[1].unk3C = defaultValue;
    stack.widgets[1].unk18 = 0;
    stack.widgets[1].unk50 = 0;
    stack.widgets[1].unk5C = 0;
    stack.widgets[1].unk24 = 2;
    stack.widgets[1].unk20 = 0;
    stack.widgets[1].unk44 = 0;
    stack.widgets[1].vtable = widgetVtable;
    stack.widgets[1].object = 0;
    stack.widgets[1].unk64 = 0;
    stack.widgets[1].unk70 = 0;
    stack.widgets[1].unk74 = 0;
    gUiEntryList.count = index + 1;
    storage[index] = &stack.widgets[1];
    stack.widgets[1].unk7E = 0;
    stack.widgets[1].unkB0 = 0;
    index = gUiEntryList.count;
    storage = gUiEntryList.items;
    stack.widgets[2].unk14 = 0;
    stack.widgets[2].unk38 = defaultScale;
    stack.widgets[2].unk40 = 2;
    stack.widgets[2].unk3C = defaultValue;
    stack.widgets[2].unk18 = 0;
    stack.widgets[2].unk50 = 0;
    stack.widgets[2].unk5C = 0;
    stack.widgets[2].unk24 = 2;
    stack.widgets[2].unk20 = 0;
    stack.widgets[2].unk44 = 0;
    stack.widgets[2].vtable = widgetVtable;
    stack.widgets[2].object = 0;
    stack.widgets[2].unk64 = 0;
    stack.widgets[2].unk70 = 0;
    stack.widgets[2].unk74 = 0;
    gUiEntryList.count = index + 1;
    storage[index] = &stack.widgets[2];
    stack.widgets[2].unk7E = 0;
    stack.widgets[2].unkB0 = 0;
    index = gUiEntryList.count;
    storage = gUiEntryList.items;
    stack.widgets[3].unk14 = 0;
    stack.widgets[3].unk38 = defaultScale;
    stack.widgets[3].unk40 = 2;
    stack.widgets[3].unk3C = defaultValue;
    stack.widgets[3].unk18 = 0;
    stack.widgets[3].unk50 = 0;
    stack.widgets[3].unk5C = 0;
    stack.widgets[3].unk24 = 2;
    stack.widgets[3].unk20 = 0;
    stack.widgets[3].unk44 = 0;
    stack.widgets[3].vtable = widgetVtable;
    stack.widgets[3].object = 0;
    stack.widgets[3].unk64 = 0;
    stack.widgets[3].unk70 = 0;
    stack.widgets[3].unk74 = 0;
    gUiEntryList.count = index + 1;
    storage[index] = &stack.widgets[3];
    stack.widgets[3].unk7E = 0;
    stack.widgets[3].unkB0 = 0;
    index = gUiEntryList.count;
    storage = gUiEntryList.items;
    stack.widgets[4].unk14 = 0;
    stack.widgets[4].unk38 = defaultScale;
    stack.widgets[4].unk40 = 2;
    stack.widgets[4].unk3C = defaultValue;
    stack.widgets[4].unk18 = 0;
    stack.widgets[4].unk50 = 0;
    stack.widgets[4].unk5C = 0;
    stack.widgets[4].unk24 = 2;
    stack.widgets[4].unk20 = 0;
    stack.widgets[4].unk44 = 0;
    stack.widgets[4].vtable = widgetVtable;
    stack.widgets[4].object = 0;
    stack.widgets[4].unk64 = 0;
    stack.widgets[4].unk70 = 0;
    stack.widgets[4].unk74 = 0;
    gUiEntryList.count = index + 1;
    storage[index] = &stack.widgets[4];
    stack.widgets[4].unk7E = 0;
    stack.widgets[4].unkB0 = 0;
    reported = ((GetInt)(*(void ***)collection)[3])(collection);
    count = 5;
    if (reported < 5) count = reported;
    widget = stack.widgets;
    for (i = 0; i < count; ++widget, ++i) {
        widget->object = ((GetItem)(*(void ***)collection)[4])(collection, i);
        widget->unk64 = 0;
        value = widget->values;
        for (j = 0; j < ((GetInt)(*(void ***)widget->object)[6])(widget->object); ++j) {
            item = ((GetItem)(*(void ***)widget->object)[7])(widget->object, j);
            *value++ = ((GetInt)(*(void ***)item)[16])(item) ? sFillComplete : sZeroFloat_80564200;
        }
        widget->unkCC = ((GetByte)(*(void ***)widget->object)[10])(widget->object);
    }
    stack.menu.entries[0].value = (void *)(&playSelectionAndUnlockTrails);
    stack.menu.entries[1].label = (void *)(strings + 0x518);
    stack.menu.entries[0].type = (int)(8);
    stack.menu.entries[0].label = (void *)(&sEmptyLabel);
    stack.menu.entries[0].flags = (int)(0);
    stack.menu.entries[0].id = (int)(0);
    stack.menu.entries[1].type = (int)(3);
    stack.menu.entries[1].value = (void *)(state + 0x70);
    stack.menu.entries[1].flags = (int)(0);
    stack.menu.entries[1].id = (int)(0);
    stack.menu.entries[2].type = (int)(5);
    stack.menu.entries[2].label = (void *)(&sPath1Label);
    stack.menu.entries[2].value = (void *)(&stack.widgets[0].vtable);
    stack.menu.entries[2].flags = (int)(0);
    stack.menu.entries[2].id = (int)(0);
    stack.menu.entries[3].type = (int)(2);
    stack.menu.entries[3].label = (void *)(strings + 0x524);
    stack.menu.entries[3].value = (void *)(&stack.widgets[0].unk70);
    stack.menu.entries[3].flags = (int)(0);
    stack.menu.entries[3].id = (int)(0);
    object = stack.widgets[0].object;
    stack.menu.entries[4].value = object != 0 ? ((GetString)(*(void ***)object)[3])(object) : (char *)&sBlankText;
    stack.menu.entries[4].label = (void *)(strings + 0x530);
    stack.menu.entries[4].type = (int)(3);
    stack.menu.entries[4].flags = (int)(0);
    stack.menu.entries[4].id = (int)(0);
    stack.menu.entries[5].type = (int)(3);
    stack.menu.entries[5].label = (void *)(strings + 0x53C);
    stack.menu.entries[5].value = (void *)(&stack.widgets[0].unk74);
    stack.menu.entries[5].flags = (int)(0);
    stack.menu.entries[5].id = (int)(0);
    stack.menu.entries[6].type = (int)(5);
    stack.menu.entries[6].label = (void *)(&sPath2Label);
    stack.menu.entries[6].value = (void *)(&stack.widgets[1].vtable);
    stack.menu.entries[6].flags = (int)(0);
    stack.menu.entries[6].id = (int)(0);
    stack.menu.entries[7].type = (int)(2);
    stack.menu.entries[7].label = (void *)(strings + 0x550);
    stack.menu.entries[7].value = (void *)(&stack.widgets[1].unk70);
    stack.menu.entries[7].flags = (int)(0);
    stack.menu.entries[7].id = (int)(0);
    object = stack.widgets[1].object;
    stack.menu.entries[8].value = object != 0 ? ((GetString)(*(void ***)object)[3])(object) : (char *)&sBlankText;
    stack.menu.entries[8].label = (void *)(strings + 0x55C);
    stack.menu.entries[8].type = (int)(3);
    stack.menu.entries[8].flags = (int)(0);
    stack.menu.entries[8].id = (int)(0);
    stack.menu.entries[9].type = (int)(3);
    stack.menu.entries[9].label = (void *)(strings + 0x568);
    stack.menu.entries[9].value = (void *)(&stack.widgets[1].unk74);
    stack.menu.entries[9].flags = (int)(0);
    stack.menu.entries[9].id = (int)(0);
    stack.menu.entries[10].type = (int)(5);
    stack.menu.entries[10].label = (void *)(&sPath3Label);
    stack.menu.entries[10].value = (void *)(&stack.widgets[2].vtable);
    stack.menu.entries[10].flags = (int)(0);
    stack.menu.entries[10].id = (int)(0);
    stack.menu.entries[11].type = (int)(2);
    stack.menu.entries[11].label = (void *)(strings + 0x57C);
    stack.menu.entries[11].value = (void *)(&stack.widgets[2].unk70);
    stack.menu.entries[11].flags = (int)(0);
    stack.menu.entries[11].id = (int)(0);
    object = stack.widgets[2].object;
    stack.menu.entries[12].value = object != 0 ? ((GetString)(*(void ***)object)[3])(object) : (char *)&sBlankText;
    stack.menu.entries[12].label = (void *)(strings + 0x588);
    stack.menu.entries[12].type = (int)(3);
    stack.menu.entries[12].flags = (int)(0);
    stack.menu.entries[12].id = (int)(0);
    stack.menu.entries[13].type = (int)(3);
    stack.menu.entries[13].label = (void *)(strings + 0x594);
    stack.menu.entries[13].value = (void *)(&stack.widgets[2].unk74);
    stack.menu.entries[13].flags = (int)(0);
    stack.menu.entries[13].id = (int)(0);
    stack.menu.entries[14].type = (int)(5);
    stack.menu.entries[14].label = (void *)(&sPath4Label);
    stack.menu.entries[14].value = (void *)(&stack.widgets[3].vtable);
    stack.menu.entries[14].flags = (int)(0);
    stack.menu.entries[14].id = (int)(0);
    stack.menu.entries[15].type = (int)(2);
    stack.menu.entries[15].label = (void *)(strings + 0x5A8);
    stack.menu.entries[15].value = (void *)(&stack.widgets[3].unk70);
    stack.menu.entries[15].flags = (int)(0);
    stack.menu.entries[15].id = (int)(0);
    object = stack.widgets[3].object;
    stack.menu.entries[16].value = object != 0 ? ((GetString)(*(void ***)object)[3])(object) : (char *)&sBlankText;
    stack.menu.entries[16].label = (void *)(strings + 0x5B4);
    stack.menu.entries[16].type = (int)(3);
    stack.menu.entries[16].flags = (int)(0);
    stack.menu.entries[16].id = (int)(0);
    stack.menu.entries[17].type = (int)(3);
    stack.menu.entries[17].label = (void *)(strings + 0x5C0);
    stack.menu.entries[17].value = (void *)(&stack.widgets[3].unk74);
    stack.menu.entries[17].flags = (int)(0);
    stack.menu.entries[17].id = (int)(0);
    stack.menu.entries[18].type = (int)(5);
    stack.menu.entries[18].label = (void *)(&sPath5Label);
    stack.menu.entries[18].value = (void *)(&stack.widgets[4].vtable);
    stack.menu.entries[18].flags = (int)(0);
    stack.menu.entries[18].id = (int)(0);
    stack.menu.entries[19].type = (int)(2);
    stack.menu.entries[19].label = (void *)(strings + 0x5D4);
    stack.menu.entries[19].value = (void *)(&stack.widgets[4].unk70);
    stack.menu.entries[19].flags = (int)(0);
    stack.menu.entries[19].id = (int)(0);
    stack.textIds[0][0] = *(int *)(constants + 0x2c);
    stack.textIds[0][1] = *(int *)(constants + 0x30);
    stack.textIds[0][2] = *(int *)(constants + 0x34);
    stack.textIds[1][0] = *(int *)(constants + 0x38);
    stack.textIds[1][1] = *(int *)(constants + 0x3c);
    stack.textIds[1][2] = *(int *)(constants + 0x40);
    stack.textIds[2][0] = *(int *)(constants + 0x44);
    stack.textIds[2][1] = *(int *)(constants + 0x48);
    stack.textIds[2][2] = *(int *)(constants + 0x4c);
    stack.menu.entries[20].type = (int)(3);
    stack.menu.entries[20].label = (void *)(strings + 0x5E0);
    object = stack.widgets[4].object;
    stack.menu.entries[20].value = object != 0 ? ((GetString)(*(void ***)object)[3])(object) : (char *)&sBlankText;
    stack.menu.entries[20].flags = (int)(0);
    stack.menu.entries[20].id = (int)(0);
    stack.menu.entries[21].type = (int)(3);
    stack.menu.entries[21].label = (void *)(strings + 0x5EC);
    stack.menu.entries[21].value = (void *)(&stack.widgets[4].unk74);
    stack.menu.entries[21].flags = (int)(0);
    stack.menu.entries[21].id = (int)(0);
    stack.menu.entries[22].type = (int)(3);
    stack.menu.entries[22].label = (void *)(strings + 0x600);
    stack.menu.entries[22].value = (void *)(stack.textIds[2][mode]);
    stack.menu.entries[22].flags = (int)(0);
    stack.menu.entries[22].id = (int)(0);
    stack.menu.entries[23].type = (int)(3);
    stack.menu.entries[23].label = (void *)(strings + 0x610);
    stack.menu.entries[23].value = (void *)(stack.textIds[1][mode]);
    stack.menu.entries[23].flags = (int)(0);
    stack.menu.entries[23].id = (int)(0);
    stack.menu.entries[24].value = (void *)(getLocalizedText(stack.textIds[0][mode]));
    stack.menu.entries[24].label = (void *)(strings + 0x620);
    stack.menu.entries[24].type = (int)(3);
    stack.menu.entries[24].flags = (int)(0);
    stack.menu.entries[24].id = (int)(0);
    stack.menu.entries[25].label = (void *)(&sEmptyItemLabel);
    stack.menu.entries[25].type = (int)(6);
    stack.menu.entries[25].value = (void *)(&prevEntryOnPage);
    stack.menu.entries[25].flags = (int)(0);
    stack.menu.entries[25].id = (int)(0x125);
    stack.menu.entries[26].label = (void *)(&sEmptyItemLabel);
    stack.menu.entries[26].type = (int)(6);
    stack.menu.entries[26].value = (void *)(&nextEntryOnPage);
    stack.menu.entries[26].flags = (int)(0);
    stack.menu.entries[26].id = (int)(0x127);
    stack.menu.entries[27].label = (void *)(&sEmptyItemLabel);
    stack.menu.entries[27].type = (int)(6);
    stack.menu.entries[27].value = (void *)(&returnToPageEntry);
    stack.menu.entries[27].flags = (int)(0);
    stack.menu.entries[27].id = (int)(0x128);
    stack.menu.entries[28].label = (void *)(&sEmptyItemLabel);
    stack.menu.entries[28].type = (int)(6);
    stack.menu.entries[28].value = (void *)(&goBackToListEntry);
    stack.menu.entries[28].flags = (int)(0);
    stack.menu.entries[28].id = (int)(0x126);
    stack.menu.entries[29].label = (void *)(&sEmptyItemLabel);
    stack.menu.entries[29].type = (int)(6);
    stack.menu.entries[29].value = (void *)(&activateSelectedEntryTrail);
    stack.menu.entries[29].flags = (int)(-2);
    stack.menu.entries[29].id = (int)(0xD);
    stack.menu.entries[30].label = (void *)(&sEmptyItemLabel);
    stack.menu.entries[30].type = (int)(6);
    stack.menu.entries[30].value = (void *)(&isUiObjectSelected);
    stack.menu.entries[30].flags = (int)(-1);
    stack.menu.entries[30].id = (int)(0x1B);
    stack.menu.entries[31].label = (void *)(&dbgEmptyLabel);
    stack.menu.entries[31].type = (int)(8);
    stack.menu.entries[31].value = (void *)(&setSelectionMode2Flag);
    stack.menu.entries[31].flags = (int)(2);
    stack.menu.entries[31].id = (int)(0);
    stack.menu.header[0] = *(int *)(constants + 0x108);
    stack.menu.footer[0] = ((int *)&gUiMenuState)[0];
    stack.menu.header[1] = *(int *)(constants + 0x10c);
    stack.menu.footer[1] = ((int *)&gUiMenuState)[1];
    stack.menu.header[2] = *(int *)(constants + 0x110);
    stack.menu.footer[2] = ((int *)&gUiMenuState)[2];
    stack.menu.header[3] = *(int *)(constants + 0x114);
    stack.menu.footer[3] = ((int *)&gUiMenuState)[3];
    stack.menu.header[4] = *(int *)(constants + 0x118);
    stack.menu.footer[4] = ((int *)&gUiMenuState)[4];
    stack.menu.header[1] = (int)stack.menu.entries;
    if (gAdvanceSelectionPending != 0) {
        gAdvanceSelectionPending = 0;
    *(char *)(state + 0x70) = 0;
    index = *selection;
    if (index >= 0 && index < gUiEntryList.count) {
        object = gUiEntryList.items[index];
        gSelectedEntry = (unsigned int)object;
        if (object != 0 && ((Fn8027F958Widget *)object)->object != 0) {
            item = ((Fn8027F958Widget *)object)->object;
            src = ((GetString)(*(void ***)item)[12])(item);
            dst = state + 0x70;
            remaining = 100;
            do {
                char c = *src++;
                *dst++ = c;
                if (c == 0) break;
                if (--remaining <= 0) { dst[-1] = 0; break; }
            } while (1);
        }
    } else gSelectedEntry = 0;

        if (*selection < ((GetInt)(*(void ***)collection)[3])(collection) - 1) {
            ++*selection;
            gPendingUnlockEntry = &stack.widgets[*selection];
        }
    }
  else {
    *(char *)(state + 0x70) = 0;
    index = *selection;
    if (index >= 0 && index < gUiEntryList.count) {
        object = gUiEntryList.items[index];
        gSelectedEntry = (unsigned int)object;
        if (object != 0 && ((Fn8027F958Widget *)object)->object != 0) {
            item = ((Fn8027F958Widget *)object)->object;
            src = ((GetString)(*(void ***)item)[12])(item);
            dst = state + 0x70;
            remaining = 100;
            do {
                char c = *src++;
                *dst++ = c;
                if (c == 0) break;
                if (--remaining <= 0) { dst[-1] = 0; break; }
            } while (1);
        }
    } else gSelectedEntry = 0;
    }
    result = (((int (*)(int *, int, int, int))runDescriptorUiFlow)(stack.menu.header, -999, -999, 1) + 2) == 0;
    if (result) {
        for (i = 0; i < gUiEntryList.count; ++i)
            if ((unsigned int)gUiEntryList.items[i] == gSelectedEntry) break;
        *selection = i < gUiEntryList.count ? i : -1;
    }
    gSelectedEntry = 0;
    gUiEntryList.count = 0;
    gSavedListEntry = 0;
    gReturnToEntry = 0;
    *(char *)(state + 0x70) = 0;
    gPendingUnlockEntry = 0;
    widget = &stack.widgets[4];
    widget->vtable = widgetVtable;
    if (gSelectedEntry == (unsigned int)widget) gSelectedEntry = 0;
    items = gUiEntryList.items;
    count = gUiEntryList.count;
    for (index = 0; index < count; ++items, ++index) {
        if (*items == widget) break;
    }
    if (index == count) index = -1;
    if (index != -1 && index >= 0 && index < gUiEntryList.count) {
        count = gUiEntryList.count - 1;
        if (index != count) gUiEntryList.items[index] = gUiEntryList.items[count];
        gUiEntryList.count = gUiEntryList.count - 1;
    }
    widget->unk18 = 0;
    widget->unk50 = 0;
    widget->unk5C = 0;
    widget->unk24 = 1;
    widget->unk20 = 0;
    widget->unk44 = 0;
    widget = &stack.widgets[3];
    widget->vtable = widgetVtable;
    if (gSelectedEntry == (unsigned int)widget) gSelectedEntry = 0;
    items = gUiEntryList.items;
    count = gUiEntryList.count;
    for (index = 0; index < count; ++items, ++index) {
        if (*items == widget) break;
    }
    if (index == count) index = -1;
    if (index != -1 && index >= 0 && index < gUiEntryList.count) {
        count = gUiEntryList.count - 1;
        if (index != count) gUiEntryList.items[index] = gUiEntryList.items[count];
        gUiEntryList.count = gUiEntryList.count - 1;
    }
    widget->unk18 = 0;
    widget->unk50 = 0;
    widget->unk5C = 0;
    widget->unk24 = 1;
    widget->unk20 = 0;
    widget->unk44 = 0;
    widget = &stack.widgets[2];
    widget->vtable = widgetVtable;
    if (gSelectedEntry == (unsigned int)widget) gSelectedEntry = 0;
    items = gUiEntryList.items;
    count = gUiEntryList.count;
    for (index = 0; index < count; ++items, ++index) {
        if (*items == widget) break;
    }
    if (index == count) index = -1;
    if (index != -1 && index >= 0 && index < gUiEntryList.count) {
        count = gUiEntryList.count - 1;
        if (index != count) gUiEntryList.items[index] = gUiEntryList.items[count];
        gUiEntryList.count = gUiEntryList.count - 1;
    }
    widget->unk18 = 0;
    widget->unk50 = 0;
    widget->unk5C = 0;
    widget->unk24 = 1;
    widget->unk20 = 0;
    widget->unk44 = 0;
    widget = &stack.widgets[1];
    widget->vtable = widgetVtable;
    if (gSelectedEntry == (unsigned int)widget) gSelectedEntry = 0;
    items = gUiEntryList.items;
    count = gUiEntryList.count;
    for (index = 0; index < count; ++items, ++index) {
        if (*items == widget) break;
    }
    if (index == count) index = -1;
    if (index != -1 && index >= 0 && index < gUiEntryList.count) {
        count = gUiEntryList.count - 1;
        if (index != count) gUiEntryList.items[index] = gUiEntryList.items[count];
        gUiEntryList.count = gUiEntryList.count - 1;
    }
    widget->unk18 = 0;
    widget->unk50 = 0;
    widget->unk5C = 0;
    widget->unk24 = 1;
    widget->unk20 = 0;
    widget->unk44 = 0;
    widget = &stack.widgets[0];
    widget->vtable = widgetVtable;
    if (gSelectedEntry == (unsigned int)widget) gSelectedEntry = 0;
    items = gUiEntryList.items;
    count = gUiEntryList.count;
    for (index = 0; index < count; ++items, ++index) {
        if (*items == widget) break;
    }
    if (index == count) index = -1;
    if (index != -1 && index >= 0 && index < gUiEntryList.count) {
        count = gUiEntryList.count - 1;
        if (index != count) gUiEntryList.items[index] = gUiEntryList.items[count];
        gUiEntryList.count = gUiEntryList.count - 1;
    }
    widget->unk18 = 0;
    widget->unk50 = 0;
    widget->unk5C = 0;
    widget->unk24 = 1;
    widget->unk20 = 0;
    widget->unk44 = 0;
    return result;
}
#undef gUiEntryList
 #pragma scheduling invalid_target

extern int suppressUiKeySound(void);
/* Menu action: report 1 while a UI object is selected; with no selection, signal back and report 0. */
/* Returns 1 when a UI object is selected; with no selection, suppresses the UI key sound and returns 0. */ int isUiObjectSelected(void) {
#define SELECTED_OBJECT gSelectedEntry
#define SignalBack suppressUiKeySound
    extern unsigned int gSelectedEntry;
    if (SELECTED_OBJECT == 0) {
        SignalBack();
        return 0;
    }
    return 1;
#undef SignalBack
#undef SELECTED_OBJECT
}

#pragma scheduling invalid_target
#pragma cplusplus on
/* Activate the trail effect of the UI entry the player has selected: the entry
 * must be present in gUiEntryList and still active (its object exists and the
 * object reports itself active, or a reset is pending), in which case the
 * "select_<slot>" trail is activated and 1 returned; otherwise the key sound is
 * suppressed and the error sound played, and 0 returned. */
extern "C" int activateSelectedEntryTrail(void) {
    /* Only the entry object's vtable slot 7 is needed here. */
    class UiEntryObject {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual int isActive();
    };
    struct EntryQuery {
        static int findEntryIndex(void **items, int count, void *key) {
            int i;
            for (i = 0; i < count; i++) {
                if (items[i] == key)
                    return i;
            }
            return -1;
        }
        static int entryIsActive(void *entry) {
            struct Entry {
                char pad[0x60];
                UiEntryObject *obj;
            };
            Entry *e = (Entry *)entry;
            int active = 0;
            if (e->obj != 0) {
                if (getResetRequestedFlag() != 0 || e->obj->isActive()) {
                    active = 1;
                }
            }
            return active;
        }
        static int getEntrySlot(void *key) {
            /* Slot 5 is the entry's own fixed slot; anything else is listed. */
            if (*(unsigned char *)((char *)key + 0x64) != 0)
                return 5;
            return findEntryIndex(gUiEntryList.items, gUiEntryList.count, key);
        }
    };
    extern int getResetRequestedFlag(void);
    extern int playUiSound(int);
    extern void boundedSprintf();
    extern void activateTrailByName(char *);
    extern char sSelectTrailNameFormat[];
    char effectName[0x1E];
    int entryIndex;

    entryIndex = EntryQuery::findEntryIndex(gUiEntryList.items, gUiEntryList.count, (void *)gSelectedEntry);
    if (entryIndex >= 0) {
        if (EntryQuery::entryIsActive(gUiEntryList.items[entryIndex])) {
            ((void (*)(char *, int, const char *, ...))boundedSprintf)(
                effectName, 0x1E, sSelectTrailNameFormat,
                EntryQuery::getEntrySlot((void *)gSelectedEntry) + 1);
            activateTrailByName(effectName);
            return 1;
        }
        suppressUiKeySound();
        playUiSound(1);
        return 0;
    }
    suppressUiKeySound();
    return 0;
}
#pragma cplusplus reset
#pragma scheduling on

#pragma scheduling invalid_target
#pragma cplusplus on
#pragma use_lmw_stmw off
/* Menu action: step from an entry of a page (one whose key is not 0) to the
   page-0 entry (the list) the menu keeps with it, remembering this entry so the
   list can bring it back.  The list entry is looked up once - the first entry
   whose key is 0 - and kept, as is this one; the entry then becomes the
   selection and its text is copied to the buffer the menu shows.  Doing nothing
   but returning 0 leaves the selection as it was; returnToPageEntry is the reverse. */
/* Step from a page entry to the page-0 list entry, remembering the entry so the list can bring it back. */ extern "C" int goBackToListEntry(void) {
    /* What the menu keeps at +0x60 of an entry: the page the entry belongs to
       (getKey, 0 for the list itself) and the text to show for it. */
    class Object {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual int getKey(); virtual char *getText();
    };
    struct ItemFinder {
        /* Where `entry` sits in the menu's list of entries, or -1. */
        static int indexOf(void *entry) {
            void **items = gUiEntryList.items;
            int count = gUiEntryList.count;
            int i;
            for (i = 0; i < count; i++) {
                if (items[i] == entry)
                    return i;
            }
            return -1;
        }
    };
    extern int gSavedListEntry;                  /* the entry of page 0, the list */
    extern int gReturnToEntry;                  /* the page entry to come back to */
    extern unsigned char gShownSelectionText[];      /* text shown for the selection */
    int i;
    int index;
    void *item;

    if (gSelectedEntry == 0)                    /* nothing selected */
        goto done;
    if (*(Object * volatile *)((char *)gSelectedEntry + 0x60) == 0)
        goto done;
    if ((*(Object **)((char *)gSelectedEntry + 0x60))->getKey() == 0)
        goto done;                            /* the list entry itself: no further back */

    gReturnToEntry = gSelectedEntry;              /* remember where to come back to */
    if (gSavedListEntry == 0) {                  /* find the list entry once */
        for (i = 0; i < gUiEntryList.count; i++) {
            void *entry = gUiEntryList.items[i];
            Object *o = *(Object **)((char *)entry + 0x60);
            if (o != 0 && o->getKey() == 0) {
                gSavedListEntry = (int)entry;
                break;
            }
        }
    }
    if (*(volatile int *)&gSavedListEntry == 0)  /* the menu has no list entry */
        goto done;

    {
        index = ItemFinder::indexOf((void *)gSavedListEntry);
        gShownSelectionText[0] = 0;                  /* the shown text goes with the selection */
        if (index < 0 || index >= *(volatile int *)&gUiEntryList.count)
            goto clear;
        item = gUiEntryList.items[index];
        gSelectedEntry = (unsigned int)item;    /* select the list entry */
        if (item != 0 && *(Object * volatile *)((char *)item + 0x60) != 0) {
            Object *o = *(Object **)((char *)item + 0x60);
            char *src = o->getText();
            int n = 100;                      /* at most this much of it fits */
            char *dst = (char *)gShownSelectionText;
            goto copy_test;
            for (;;) {
                if (--n <= 0) {
                    dst[-1] = 0;
                    break;
                }
copy_test:
                if ((*dst++ = *src++) == 0)
                    break;
            }
        }
    }
    goto done;
clear:
    gSelectedEntry = 0;                         /* gone: leave nothing selected */
done:
    return 0;
}
#pragma scheduling on
/* Return to the remembered page entry (gReturnToEntry): save the current
   selection, select that entry in the list and copy its text for display. */
/* Menu action: return to the remembered page entry, reselect it in the widget list, and copy its text into the menu's display buffer. */ extern "C" int returnToPageEntry(void) {
    class Object {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual int getKey(); virtual char *getText();
    };
    struct ItemFinder {
        static int indexOf(void *entry) {
            void **items = gUiEntryList.items;
            int count = gUiEntryList.count;
            int i;
            for (i = 0; i < count; i++) {
                if (items[i] == entry)
                    return i;
            }
            return -1;
        }
    };
    extern int gSavedListEntry;                  /* the entry of page 0, the list */
    extern int gReturnToEntry;                  /* the page entry to come back to */
    extern unsigned char gShownSelectionText[];      /* text shown for the selection */
    int i;
    int index;
    void *item;

    if (gSelectedEntry == 0)                    /* nothing selected */
        goto done;
    if (*(Object * volatile *)((char *)gSelectedEntry + 0x60) == 0)
        goto done;
    if ((*(Object **)((char *)gSelectedEntry + 0x60))->getKey() != 0)
        goto done;

    gSavedListEntry = gSelectedEntry;              /* remember the current selection */
    if (gReturnToEntry == 0) {
        for (i = 0; i < gUiEntryList.count; i++) {
            void *entry = gUiEntryList.items[i];
            Object *o = *(Object **)((char *)entry + 0x60);
            if (o != 0 && o->getKey() != 0) {
                gReturnToEntry = (int)entry;
                break;
            }
        }
    }
    if (*(volatile int *)&gReturnToEntry == 0)
        goto done;

    {
        index = ItemFinder::indexOf((void *)gReturnToEntry);
        gShownSelectionText[0] = 0;                  /* the shown text goes with the selection */
        if (index < 0 || index >= *(volatile int *)&gUiEntryList.count)
            goto clear;
        item = gUiEntryList.items[index];
        gSelectedEntry = (unsigned int)item;
        if (item != 0 && *(Object * volatile *)((char *)item + 0x60) != 0) {
            Object *o = *(Object **)((char *)item + 0x60);
            char *src = o->getText();
            int n = 100;                      /* at most this much of it fits */
            char *dst = (char *)gShownSelectionText;
            goto copy_test;
            for (;;) {
                if (--n <= 0) {
                    dst[-1] = 0;
                    break;
                }
copy_test:
                if ((*dst++ = *src++) == 0)
                    break;
            }
        }
    }
    goto done;
clear:
    gSelectedEntry = 0;                         /* gone: leave nothing selected */
done:
    return 0;
}
#pragma cplusplus on
extern unsigned char gShownSelectionText[];
typedef unsigned int (*GetKeyFn)(void *);
typedef char *(*GetTextFn)(void *);
extern "C" int nextEntryOnPage(void) {
    /* Menu action: step the selection forward to the next entry on the same page
     * (same getKey) as the current one, show that entry's text in the selection
     * buffer, and reset the menu when nothing is selected. */
    class Object {
    public:
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
        virtual void f8(); virtual unsigned int getKey(); virtual char *getText();
    };
    struct ItemFinder {
        static int indexOf(void *entry) {
            void **items = gUiEntryList.items;
            int count = gUiEntryList.count;
            int i;
            for (i = 0; i < count; i++) {
                if (items[i] == entry)
                    return i;
            }
            return -1;
        }
    };
    unsigned int pageKey;
    int index;
    void *item;
    Object *object;

    if (*(volatile unsigned int *)&gSelectedEntry == 0)
        goto reset;
    index = ItemFinder::indexOf((void *)gSelectedEntry);
    item = gUiEntryList.items[index];
    if (*(Object * volatile *)((char *)item + 0x60) == 0)
        goto finish;
    object = *(Object **)((char *)item + 0x60);
    pageKey = object->getKey();
    index++;
    while (index < gUiEntryList.count) {
        item = gUiEntryList.items[index];
        object = *(Object **)((char *)item + 0x60);
        if (object != 0 && object->getKey() == pageKey)
            break;
        index++;
    }
    if (index >= gUiEntryList.count)
        goto finish;
    gShownSelectionText[0] = 0;
    if (index < 0)
        goto clear;
    if (index >= gUiEntryList.count)
        goto clear;
    item = gUiEntryList.items[index];
    gSelectedEntry = (unsigned int)item;
    if (item != 0 && *(Object * volatile *)((char *)item + 0x60) != 0) {
        Object *selected = *(Object **)((char *)item + 0x60);
        char *sourceText = selected->getText();
        int remaining = 100;
        char *display = (char *)gShownSelectionText;
        goto copy_test;
        for (;;) {
            if (--remaining <= 0) {
                display[-1] = 0;
                break;
            }
copy_test:
            if ((*display++ = *sourceText++) == 0)
                break;
        }
    }
    goto finish;
clear:
    gSelectedEntry = 0;
    goto finish;
reset:
    suppressUiKeySound();
finish:
    return 0;
}

#pragma cplusplus off
#pragma push
#pragma cplusplus on
extern "C" int suppressUiKeySound(void);
#pragma push
#pragma scheduling invalid_target
extern "C" int prevEntryOnPage(void) {
    /* Menu action: step the selection backward to the previous entry on the same page
     * (same getKey) as the current one and show that entry's text in the selection
     * buffer; with nothing selected, play the key-suppress sound. */
    class Object {
    public:
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
        virtual void f8(); virtual void *getKey(); virtual const char *getText();
    };
    struct ItemFinder {
        static int indexOf(void **items, int count, void *key) {
            int i;
            for (i = 0; i < count; ++items, ++i) {
                if (*items == key)
                    return i;
            }
            return -1;
        }
    };
    unsigned int selected;
    void *pageKey;
    int index;
    void *item;
    Object *object;
    int prevIndex;

    if (*(volatile unsigned int *)&gSelectedEntry == 0)
        goto reset;
    selected = *(volatile unsigned int *)&gSelectedEntry;
    index = ItemFinder::indexOf(gUiEntryList.items, gUiEntryList.count, (void *)selected);
    item = gUiEntryList.items[index];
    if (*(Object * volatile *)((char *)item + 0x60) != 0) {
        object = *(Object **)((char *)item + 0x60);
        pageKey = object->getKey();
        prevIndex = index - 1;
        while (prevIndex >= 0) {
            Object *prevObject = *(Object **)((char *)gUiEntryList.items[prevIndex] + 0x60);
            if (prevObject != 0 && pageKey == prevObject->getKey())
                break;
            prevIndex--;
        }
        if (prevIndex < 0)
            goto finish;
        *(volatile unsigned char *)gShownSelectionText = 0;
        if (prevIndex < 0)
            goto clear;
        {
            int count = *(volatile int *)((char *)&gUiEntryList + 4);
            if (prevIndex >= count)
                goto clear;
            item = gUiEntryList.items[prevIndex];
            gSelectedEntry = (unsigned int)item;
            if (item != 0 && *(Object * volatile *)((char *)item + 0x60) != 0) {
                Object *selectedObject = *(Object **)((char *)item + 0x60);
                const char *src = selectedObject->getText();
                int remaining = 100;
                char *dst = (char *)gShownSelectionText;
                goto copy_test;
                for (;;) {
                    if (--remaining <= 0) {
                        dst[-1] = 0;
                        break;
                    }
copy_test:
                    if ((*dst++ = *src++) == 0)
                        break;
                }
            }
        }
    }
    goto finish;
clear:
    *(volatile unsigned int *)&gSelectedEntry = 0;
    goto finish;
reset:
    suppressUiKeySound();
finish:
    return 0;
}
#pragma scheduling reset
#pragma pop
static inline int fn_80281138_find(void **items, int count, void *key) {
    int i;
    for (i = 0; i < count; ++i, ++items) {
        if (*items == key)
            return i;
    }
    return -1;
}

/* Per-frame menu trail trigger: replay the "back_select_<slot>" trail of the entry
 * the menu has selected (found in the shared entry list, and only while the uiAnime
 * direction flag is clear), then, if an entry was just unlocked, drop the selection
 * and play that entry's "unlock_<slot>" trail instead. */
extern "C" FN81138_RET playSelectionAndUnlockTrails(void) {
    struct Finder {
        /* Position of `key` in the menu's entry list, or -1 when it is not listed. */
        static int find(void **items, int count, void *key) {
            int i;
            for (i = 0; i < count; i++) {
                if (items[i] == key)
                    return i;
            }
            return -1;
        }
        /* Animation slot of `key`: entries flagged at +0x64 use the fixed slot 5,
           every other entry uses its position in the menu list. */
        static int getSlot(void *key) {
            if (*(unsigned char *)((char *)key + 0x64) != 0)
                return 5;
            return find(gUiEntryList.items, gUiEntryList.count, key);
        }
    };
    extern int boundedSprintf(char *, int, const char *, const char *, int);
    extern int isUiAnimeDirectionClear(void);
    extern void activateTrailByName(char *);
    extern void *gPendingUnlockEntry;
    extern char sBackSelectTrailFormat[];
    extern char sUnlockTrailFormat[];
    int selectedIndex;
    void *unlockEntry;

    selectedIndex = Finder::find(gUiEntryList.items, gUiEntryList.count,
                                 (void *)gSelectedEntry);
    if (selectedIndex >= 0 && isUiAnimeDirectionClear() != 0) {
        char backSelectName[0x1E];
        ((void (*)(char *, int, const char *, ...))boundedSprintf)(
            backSelectName, 0x1E, sBackSelectTrailFormat,
            Finder::getSlot((void *)gSelectedEntry) + 1);
        activateTrailByName(backSelectName);
    }
    unlockEntry = gPendingUnlockEntry;
    if (unlockEntry != 0) {
        char unlockName[0x1E];
        gSelectedEntry = 0;
        ((void (*)(char *, int, const char *, ...))boundedSprintf)(
            unlockName, 0x1E, sUnlockTrailFormat,
            Finder::getSlot(unlockEntry) + 1);
        activateTrailByName(unlockName);
    }
}
#pragma scheduling on

#pragma cplusplus on
extern "C" unsigned char sUiListStateVtable[];
extern "C" unsigned char gAdvanceSelectionPending;
extern "C" int sTitlePopupHeaderWords;
extern "C" int gUiMenuState;
extern "C" float sFiveFloat_80564204, sFillComplete, sZeroFloat_80564200, sThirtyFloat_80564208;
extern "C" unsigned char sRecordEntryDestructVtable[];
extern "C" char sSlashText[8];
extern "C" void *selectedEbiEntry;
extern "C" void formatGroupedInt(char *, int, const char *);
extern "C" void *__AXGetStackHead(void);
extern "C" void *operatorNew(int, const char *);
extern "C" char sCareerPrefixText[];
extern "C" void constructDynoTexPool(void *, int, int);
extern "C" int Difficulty_ReadBool(void *, int, int);
extern "C" int buildEbiRecordListItem(int *arg0, void *arg1, int *arg2, void *arg3) {
    /* Runs the record-list item editor for the career menu: builds a stack UI
     * list state (+0x230) and a fresh EBI entry record (+0x798) with the
     * grouped-int "current/total" text for the current item, and returns the
     * item (non-zero when the selection was confirmed, with the chosen child
     * index written through arg0). */
    struct Item { void **vtable; };
    struct List { void **vtable; };
    class Child {
    public:
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual int value();
        virtual void f7(); virtual void f8(); virtual void f9(); virtual const char *text();
        virtual void f11(); virtual void f12(); virtual void f13();
        virtual int isZero();
    };
    struct Record {
        void *vtable;
        unsigned char pad04[0x10];
        int unk14;
        unsigned char unk18;
        unsigned char pad19[7];
        int unk20;
        int unk24;
        unsigned char pad28[0x10];
        float unk38;
        float unk3C;
        int unk40;
        unsigned char unk44;
        unsigned char pad45[0x1B];
        void *child;
        unsigned char pad64[8];
        char name[0x1E];
        char text[10];
        int selected;
        unsigned char flag98, flag99;
        unsigned char pad9A[2];
        int mode;
    };
    volatile unsigned char frame[0xAB0];
    volatile unsigned char *sp = frame;
    Item *item = (Item *)arg1; List *list = (List *)arg3;
    char *p24 = (char *)&sTitlePopupHeaderWords, *p25 = (char *)&gUiMenuState, *p26 = gCareerUiStrings;
    float f30, f31;
    int selectedIndex;
    void *ret = ((void *(*)(void *))item->vtable[5])(item);
    int flag = ((volatile unsigned char *)arg2)[0xE];
    *(volatile void **)(sp + 0xAB8) = ret;
    *(volatile void **)(sp + 0x230) = sUiListStateVtable;
    *(volatile void **)(sp + 0x234) = sUiListStateVtable + 0x50;
    *(volatile int *)(sp + 0x248) = 0;
    *(volatile void **)(sp + 0x270) = (void *)(sp + 0x27C);
    *(volatile int *)(sp + 0x278) = 10;
    *(volatile int *)(sp + 0x274) = 0;
    gActiveUiListState = (int)(sp + 0x230);
    *(volatile int *)(sp + 0x24C) = 0;
    *(volatile int *)(sp + 0x250) = 0;
    *(volatile int *)(sp + 0x254) = -1;
    *(volatile int *)(sp + 0x3AC) = -1;
    *(volatile unsigned char *)(sp + 0x25B) = 0;
    *(volatile int *)(sp + 0x260) = 0;
    *(volatile int *)(sp + 0x25C) = 0;
    *(volatile unsigned char *)(sp + 0x264) = 0;
    *(volatile int *)(sp + 0x268) = 0;
    *(volatile unsigned char *)(sp + 0x26C) = 0;
    if (flag != 0) {
        int i = 0;
        while (i < ((int (*)(void *))list->vtable[3])(list)) {
            if (((Item *(*)(void *, int))list->vtable[4])(list, i) == item) break;
            ++i;
        }
        int n = ((int (*)(void *))list->vtable[3])(list);
        if (i < n - 1) ((Item *(*)(void *, int))list->vtable[4])(list, i + 1);
        if (i < n) {
            *(volatile void **)(sp + 0x25C) = item;
            *(volatile int *)(sp + 0x260) = 0;
            *(volatile unsigned char *)(sp + 0x25B) = 1;
            *(volatile unsigned char *)(sp + 0x26C) = 1;
            gAdvanceSelectionPending = 0;
        }
    }
    if (((unsigned char *)arg2)[0x10] != 0) *(volatile unsigned char *)(sp + 0x26C) = 1;
    if (((unsigned char *)arg2)[0x11] != 0) *(volatile unsigned char *)(sp + 0x26C) = 1;
    *(volatile unsigned char *)(sp + 0x271) = (unsigned char)(p24 != p25);
    *(volatile unsigned char *)(sp + 0x272) = (unsigned char)(p26 != 0);

    {
        volatile unsigned char *o = sp + 0x798;
        volatile Record *rec = (volatile Record *)o;
        char *base = (char *)&gUiMenuState;
        int count = *(int *)(base + 0xE4);
        void **pool = *(void ***)(base + 0xE0);
        rec->unk14 = 0;
        rec->unk40 = 1;
        rec->unk38 = sFiveFloat_80564204;
        rec->unk3C = sFillComplete;
        rec->unk18 = 0;
        *(volatile unsigned char *)((unsigned char *)o + 0x50) = 0;
        *(volatile unsigned char *)((unsigned char *)o + 0x5C) = 0;
        rec->unk24 = 2;
        rec->unk20 = 0;
        rec->unk44 = 0;
        rec->vtable = sRecordEntryDestructVtable;
        rec->child = 0;
        pool[count] = (void *)o;
        *(int *)(base + 0xE4) = count + 1;
    }

    {
        volatile unsigned char *o = sp + 0x798;
        volatile Record *rec = (volatile Record *)o;
        void *child = (void *)rec->child;
        if (child != 0) {
            void **vt = *(void ***)child;
            const char *src = ((const char *(*)(void *))vt[10])(child);
            formatGroupedInt((char *)o + 0x6C, 0x1E, src);
            {
                char *d = (char *)o + 0x6C; const char *s = sSlashText; int n = 0x1E;
                while (*d != 0) { n--; d++; }
                if (n > 0) { while ((*d++ = *s++) != 0) { if (--n <= 0) { d[-1] = 0; break; } } }
            }
            child = (void *)rec->child;
            vt = *(void ***)child;
            src = ((const char *(*)(void *))vt[15])(child);
            formatGroupedInt((char *)(sp + 0xB0), 0x14, src);
            {
                char *d = (char *)o + 0x6C; const char *s = (const char *)(sp + 0xB0); int n = 0x1E;
                while (*d != 0) { n--; d++; }
                if (n > 0) { while ((*d++ = *s++) != 0) { if (--n <= 0) { d[-1] = 0; break; } } }
            }
            child = (void *)rec->child;
            vt = *(void ***)child;
            rec->mode = ((int (*)(void *))vt[16])(child) != 0;
            child = (void *)rec->child;
            vt = *(void ***)child;
            int mode = ((int (*)(void *))vt[11])(child);
            if (mode >= 0 && mode < 5) {
                char *s = (char *)__AXGetStackHead();
                char *d = (char *)o + 0x8A; int n = 10;
                while ((*d++ = *s++) != 0) { if (--n <= 0) { d[-1] = 0; break; } }
            }
        }
        rec->selected = (selectedEbiEntry == (void *)o);
    }

    {
        volatile unsigned char *o = sp + 0x838;
        volatile Record *rec = (volatile Record *)o;
        char *base = (char *)&gUiMenuState;
        int count = *(int *)(base + 0xE4);
        void **pool = *(void ***)(base + 0xE0);
        rec->unk14 = 0;
        rec->unk40 = 1;
        rec->unk38 = sFiveFloat_80564204;
        rec->unk3C = sFillComplete;
        rec->unk18 = 0;
        *(volatile unsigned char *)((unsigned char *)o + 0x50) = 0;
        *(volatile unsigned char *)((unsigned char *)o + 0x5C) = 0;
        rec->unk24 = 2;
        rec->unk20 = 0;
        rec->unk44 = 0;
        rec->vtable = sRecordEntryDestructVtable;
        rec->child = 0;
        pool[count] = (void *)o;
        *(int *)(base + 0xE4) = count + 1;
    }

    {
        volatile unsigned char *o = sp + 0x838;
        volatile Record *rec = (volatile Record *)o;
        void *child = (void *)rec->child;
        if (child != 0) {
            void **vt = *(void ***)child;
            const char *src = ((const char *(*)(void *))vt[10])(child);
            formatGroupedInt((char *)o + 0x6C, 0x1E, src);
            {
                char *d = (char *)o + 0x6C; const char *s = sSlashText; int n = 0x1E;
                while (*d != 0) { n--; d++; }
                if (n > 0) { while ((*d++ = *s++) != 0) { if (--n <= 0) { d[-1] = 0; break; } } }
            }
            child = (void *)rec->child;
            vt = *(void ***)child;
            src = ((const char *(*)(void *))vt[15])(child);
            formatGroupedInt((char *)(sp + 0x9C), 0x14, src);
            {
                char *d = (char *)o + 0x6C; const char *s = (const char *)(sp + 0x9C); int n = 0x1E;
                while (*d != 0) { n--; d++; }
                if (n > 0) { while ((*d++ = *s++) != 0) { if (--n <= 0) { d[-1] = 0; break; } } }
            }
            child = (void *)rec->child;
            vt = *(void ***)child;
            rec->mode = ((int (*)(void *))vt[16])(child) != 0;
            child = (void *)rec->child;
            vt = *(void ***)child;
            int mode = ((int (*)(void *))vt[11])(child);
            if (mode >= 0 && mode < 5) {
                char *s = (char *)__AXGetStackHead();
                char *d = (char *)o + 0x8A; int n = 10;
                while ((*d++ = *s++) != 0) { if (--n <= 0) { d[-1] = 0; break; } }
            }
        }
        rec->selected = (selectedEbiEntry == (void *)o);
    }

    {
        volatile unsigned char *o = sp + 0x8D8;
        volatile Record *rec = (volatile Record *)o;
        char *base = (char *)&gUiMenuState;
        int count = *(int *)(base + 0xE4);
        void **pool = *(void ***)(base + 0xE0);
        rec->unk14 = 0;
        rec->unk40 = 1;
        rec->unk38 = sFiveFloat_80564204;
        rec->unk3C = sFillComplete;
        rec->unk18 = 0;
        *(volatile unsigned char *)((unsigned char *)o + 0x50) = 0;
        *(volatile unsigned char *)((unsigned char *)o + 0x5C) = 0;
        rec->unk24 = 2;
        rec->unk20 = 0;
        rec->unk44 = 0;
        rec->vtable = sRecordEntryDestructVtable;
        rec->child = 0;
        pool[count] = (void *)o;
        *(int *)(base + 0xE4) = count + 1;
    }

    {
        volatile unsigned char *o = sp + 0x8D8;
        volatile Record *rec = (volatile Record *)o;
        void *child = (void *)rec->child;
        if (child != 0) {
            void **vt = *(void ***)child;
            const char *src = ((const char *(*)(void *))vt[10])(child);
            formatGroupedInt((char *)o + 0x6C, 0x1E, src);
            {
                char *d = (char *)o + 0x6C; const char *s = sSlashText; int n = 0x1E;
                while (*d != 0) { n--; d++; }
                if (n > 0) { while ((*d++ = *s++) != 0) { if (--n <= 0) { d[-1] = 0; break; } } }
            }
            child = (void *)rec->child;
            vt = *(void ***)child;
            src = ((const char *(*)(void *))vt[15])(child);
            formatGroupedInt((char *)(sp + 0x88), 0x14, src);
            {
                char *d = (char *)o + 0x6C; const char *s = (const char *)(sp + 0x88); int n = 0x1E;
                while (*d != 0) { n--; d++; }
                if (n > 0) { while ((*d++ = *s++) != 0) { if (--n <= 0) { d[-1] = 0; break; } } }
            }
            child = (void *)rec->child;
            vt = *(void ***)child;
            rec->mode = ((int (*)(void *))vt[16])(child) != 0;
            child = (void *)rec->child;
            vt = *(void ***)child;
            int mode = ((int (*)(void *))vt[11])(child);
            if (mode >= 0 && mode < 5) {
                char *s = (char *)__AXGetStackHead();
                char *d = (char *)o + 0x8A; int n = 10;
                while ((*d++ = *s++) != 0) { if (--n <= 0) { d[-1] = 0; break; } }
            }
        }
        rec->selected = (selectedEbiEntry == (void *)o);
    }

    {
        volatile unsigned char *o = sp + 0x978;
        volatile Record *rec = (volatile Record *)o;
        char *base = (char *)&gUiMenuState;
        int count = *(int *)(base + 0xE4);
        void **pool = *(void ***)(base + 0xE0);
        rec->unk14 = 0;
        rec->unk40 = 1;
        rec->unk38 = sFiveFloat_80564204;
        rec->unk3C = sFillComplete;
        rec->unk18 = 0;
        *(volatile unsigned char *)((unsigned char *)o + 0x50) = 0;
        *(volatile unsigned char *)((unsigned char *)o + 0x5C) = 0;
        rec->unk24 = 2;
        rec->unk20 = 0;
        rec->unk44 = 0;
        rec->vtable = sRecordEntryDestructVtable;
        rec->child = 0;
        pool[count] = (void *)o;
        *(int *)(base + 0xE4) = count + 1;
    }

    {
        volatile unsigned char *o = sp + 0x978;
        volatile Record *rec = (volatile Record *)o;
        void *child = (void *)rec->child;
        if (child != 0) {
            void **vt = *(void ***)child;
            const char *src = ((const char *(*)(void *))vt[10])(child);
            formatGroupedInt((char *)o + 0x6C, 0x1E, src);
            {
                char *d = (char *)o + 0x6C; const char *s = sSlashText; int n = 0x1E;
                while (*d != 0) { n--; d++; }
                if (n > 0) { while ((*d++ = *s++) != 0) { if (--n <= 0) { d[-1] = 0; break; } } }
            }
            child = (void *)rec->child;
            vt = *(void ***)child;
            src = ((const char *(*)(void *))vt[15])(child);
            formatGroupedInt((char *)(sp + 0x88), 0x14, src);
            {
                char *d = (char *)o + 0x6C; const char *s = (const char *)(sp + 0x88); int n = 0x1E;
                while (*d != 0) { n--; d++; }
                if (n > 0) { while ((*d++ = *s++) != 0) { if (--n <= 0) { d[-1] = 0; break; } } }
            }
            child = (void *)rec->child;
            vt = *(void ***)child;
            rec->mode = ((int (*)(void *))vt[16])(child) != 0;
            child = (void *)rec->child;
            vt = *(void ***)child;
            int mode = ((int (*)(void *))vt[11])(child);
            if (mode >= 0 && mode < 5) {
                char *s = (char *)__AXGetStackHead();
                char *d = (char *)o + 0x8A; int n = 10;
                while ((*d++ = *s++) != 0) { if (--n <= 0) { d[-1] = 0; break; } }
            }
        }
        rec->selected = (selectedEbiEntry == (void *)o);
    }

    {
        volatile unsigned char *o = sp + 0xA18;
        volatile Record *rec = (volatile Record *)o;
        char *base = (char *)&gUiMenuState;
        int count = *(int *)(base + 0xE4);
        void **pool = *(void ***)(base + 0xE0);
        rec->unk14 = 0;
        rec->unk40 = 1;
        rec->unk38 = sFiveFloat_80564204;
        rec->unk3C = sFillComplete;
        rec->unk18 = 0;
        *(volatile unsigned char *)((unsigned char *)o + 0x50) = 0;
        *(volatile unsigned char *)((unsigned char *)o + 0x5C) = 0;
        rec->unk24 = 2;
        rec->unk20 = 0;
        rec->unk44 = 0;
        rec->vtable = sRecordEntryDestructVtable;
        rec->child = 0;
        pool[count] = (void *)o;
        *(int *)(base + 0xE4) = count + 1;
    }

    {
        volatile unsigned char *o = sp + 0xA18;
        volatile Record *rec = (volatile Record *)o;
        void *child = (void *)rec->child;
        if (child != 0) {
            void **vt = *(void ***)child;
            const char *src = ((const char *(*)(void *))vt[10])(child);
            formatGroupedInt((char *)o + 0x6C, 0x1E, src);
            {
                char *d = (char *)o + 0x6C; const char *s = sSlashText; int n = 0x1E;
                while (*d != 0) { n--; d++; }
                if (n > 0) { while ((*d++ = *s++) != 0) { if (--n <= 0) { d[-1] = 0; break; } } }
            }
            child = (void *)rec->child;
            vt = *(void ***)child;
            src = ((const char *(*)(void *))vt[15])(child);
            formatGroupedInt((char *)(sp + 0x88), 0x14, src);
            {
                char *d = (char *)o + 0x6C; const char *s = (const char *)(sp + 0x88); int n = 0x1E;
                while (*d != 0) { n--; d++; }
                if (n > 0) { while ((*d++ = *s++) != 0) { if (--n <= 0) { d[-1] = 0; break; } } }
            }
            child = (void *)rec->child;
            vt = *(void ***)child;
            rec->mode = ((int (*)(void *))vt[16])(child) != 0;
            child = (void *)rec->child;
            vt = *(void ***)child;
            int mode = ((int (*)(void *))vt[11])(child);
            if (mode >= 0 && mode < 5) {
                char *s = (char *)__AXGetStackHead();
                char *d = (char *)o + 0x8A; int n = 10;
                while ((*d++ = *s++) != 0) { if (--n <= 0) { d[-1] = 0; break; } }
            }
        }
        rec->selected = (selectedEbiEntry == (void *)o);
    }

    int limit = ((int (*)(void *))item->vtable[6])(item);
    if (limit >= 5) limit = 5;
    constructDynoTexPool((void *)(sp + 0xD8), limit,
        Difficulty_ReadBool(p26 + 0x658, ((int (*)(void *))item->vtable[5])(item), -1));
    selectedIndex = *arg0;
    int state = -1;
    if (((unsigned char *)arg2)[0] != 0) {
        void *current = ((void *(*)(void *, int))item->vtable[7])(item, selectedIndex);
        int advance;
        if (((int (*)(void *))item->vtable[8])(item) != 0) {
            void **cv = *(void ***)current;
            advance = ((int (*)(void *))cv[18])(current);
        } else {
            void **cv = *(void ***)current;
            advance = ((int (*)(void *))cv[16])(current);
        }
        if (advance != 0 && selectedIndex < limit - 1) ++selectedIndex;
    }
    f30 = sThirtyFloat_80564208;
    f31 = sZeroFloat_80564200;
    {
        int i = 0;
        volatile Record *rec = (volatile Record *)(sp + 0x798);
        for (; i < limit; ++i, rec = (volatile Record *)((volatile unsigned char *)rec + 0xA0)) {
            void *child = ((void *(*)(void *, int))item->vtable[7])(item, i);
            void **cv = *(void ***)child;
            if (((unsigned char *)arg2)[0] != 0 &&
                arg2[2] == ((int (*)(void *))cv[8])(child)) {
                int delta = arg2[1];
                state = i;
                *(volatile void **)(sp + 0x24C) = child;
                *(volatile int *)(sp + 0x254) = i;
                if (delta > 0) {
                    int value = ((int (*)(void *))cv[10])(child);
                    void *entry = operatorNew(0x14, p26 + 0x664);
                    if (entry != 0) {
                        *(int *)entry = value - delta;
                        *(int *)((char *)entry + 4) = value;
                        *(unsigned char *)((char *)entry + 0xC) = 0;
                        *(float *)((char *)entry + 8) = f30;
                    }
                    *(volatile void **)(sp + 0x250) = entry;
                    *(float *)((char *)entry + 0x10) = f31;
                }
                *(volatile int *)(sp + 0x3AC) = selectedIndex;
                rec->child = (void *)(sp + 0x230);
            } else {
                rec->child = child;
            }
            void *object = (void *)rec->child;
            if (object != 0) {
                void **vt = *(void ***)object;
                const char *src = ((const char *(*)(void *))vt[10])(object);
                formatGroupedInt((char *)rec + 0x6C, 0x1E, src);
                {
                    char *d = (char *)rec + 0x6C;
                    const char *s = sSlashText;
                    int n = 0x1E;
                    while (*d != 0) { n--; d++; }
                    if (n > 0) { while ((*d++ = *s++) != 0) { if (--n <= 0) { d[-1] = 0; break; } } }
                }
                object = (void *)rec->child;
                vt = *(void ***)object;
                src = ((const char *(*)(void *))vt[15])(object);
                formatGroupedInt((char *)(sp + 0x4C), 0x14, src);
                {
                    char *d = (char *)rec + 0x6C;
                    const char *s = (const char *)(sp + 0x4C);
                    int n = 0x1E;
                    while (*d != 0) { n--; d++; }
                    if (n > 0) { while ((*d++ = *s++) != 0) { if (--n <= 0) { d[-1] = 0; break; } } }
                }
                object = (void *)rec->child;
                vt = *(void ***)object;
                rec->mode = ((int (*)(void *))vt[16])(object) != 0;
                object = (void *)rec->child;
                vt = *(void ***)object;
                int mode = ((int (*)(void *))vt[11])(object);
                if (mode >= 0 && mode < 5) {
                    char *srcHead = (char *)__AXGetStackHead();
                    char *d = (char *)rec + 0x8A;
                    int n = 10;
                    while ((*d++ = *srcHead++) != 0) { if (--n <= 0) { d[-1] = 0; break; } }
                }
            }
            rec->selected = (selectedEbiEntry == (void *)rec);
            ((void (*)(void *))cv[8])(child);
        }
        *(volatile int *)(sp + 0x34) = state;
    }
    {
        void *object = (void *)(sp + 0xA18);
        char *base = (char *)&gUiMenuState;
        int count = *(int *)(base + 0xE4);
        void **pool = *(void ***)(base + 0xE0);
        int i = 0;
        if (selectedEbiEntry == object) selectedEbiEntry = 0;
        for (; i < count; ++i) if (pool[i] == object) break;
        if (i < count) {
            if (i < count - 1) pool[i] = pool[count - 1];
            *(int *)(base + 0xE4) = count - 1;
        }
    }
    {
        void *object = (void *)(sp + 0x978);
        char *base = (char *)&gUiMenuState;
        int count = *(int *)(base + 0xE4);
        void **pool = *(void ***)(base + 0xE0);
        int i = 0;
        if (selectedEbiEntry == object) selectedEbiEntry = 0;
        for (; i < count; ++i) if (pool[i] == object) break;
        if (i < count) {
            if (i < count - 1) pool[i] = pool[count - 1];
            *(int *)(base + 0xE4) = count - 1;
        }
    }
    {
        void *object = (void *)(sp + 0x8D8);
        char *base = (char *)&gUiMenuState;
        int count = *(int *)(base + 0xE4);
        void **pool = *(void ***)(base + 0xE0);
        int i = 0;
        if (selectedEbiEntry == object) selectedEbiEntry = 0;
        for (; i < count; ++i) if (pool[i] == object) break;
        if (i < count) {
            if (i < count - 1) pool[i] = pool[count - 1];
            *(int *)(base + 0xE4) = count - 1;
        }
    }
    {
        void *object = (void *)(sp + 0x838);
        char *base = (char *)&gUiMenuState;
        int count = *(int *)(base + 0xE4);
        void **pool = *(void ***)(base + 0xE0);
        int i = 0;
        if (selectedEbiEntry == object) selectedEbiEntry = 0;
        for (; i < count; ++i) if (pool[i] == object) break;
        if (i < count) {
            if (i < count - 1) pool[i] = pool[count - 1];
            *(int *)(base + 0xE4) = count - 1;
        }
    }
    {
        void *object = (void *)(sp + 0x798);
        char *base = (char *)&gUiMenuState;
        int count = *(int *)(base + 0xE4);
        void **pool = *(void ***)(base + 0xE0);
        int i = 0;
        if (selectedEbiEntry == object) selectedEbiEntry = 0;
        for (; i < count; ++i) if (pool[i] == object) break;
        if (i < count) {
            if (i < count - 1) pool[i] = pool[count - 1];
            *(int *)(base + 0xE4) = count - 1;
        }
    }
    f30 = sThirtyFloat_80564208;
    f31 = sZeroFloat_80564200;
    *(volatile unsigned char *)(sp + 0x270) = (unsigned char)(f30 != f31);
    {
        int value = *(volatile int *)(sp + 0x250);
        *(volatile void **)(sp + 0x230) = sUiListStateVtable;
        *(volatile void **)(sp + 0x234) = sUiListStateVtable + 0x50;
        *(volatile int *)&gActiveUiListState = 0;
        if (value != 0) fn_80128668();
        *(volatile int *)(sp + 0x270) = 0;
        *(volatile int *)(sp + 0x274) = 0;
        *(volatile int *)(sp + 0x278) = 0;
    }
    if (selectedIndex >= 0) *(volatile int *)arg0 = -1;
    return (int)arg1;
}

#pragma pop

extern int suppressUiKeySound();
extern int fn_8025C204(int);
extern unsigned char selectionMode2Flag;
extern void *selectedEbiEntry;
extern int gActiveUiListState;
extern unsigned char sUiListStateVtable[];
extern unsigned int ebiEntryList[];
/* Deleting-destructor helper: free the object with operator delete when deleteFlag is set, then return it. */
int safeDeleteObject19(int object, int deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668((void *)object);
    }
    return object;
}

/* Destructor (vtable slot 0) of an ebi record-list entry: install the destructor's vtable,
   drop the entry from the live-entry list (the last entry moves into its slot) and from the
   current selection, clear the flags the list walks, mark it destroyed (state24 = 1) and,
   when shouldFree is above 0, hand the entry's memory back to the allocator. */
void *destroyEbiRecordItem(struct EbiListItem *entry, int shouldFree) {
#define sDestructorVtable sRecordEntryDestructVtable /* destructor vtable of a record-list entry */
#define sSelectedEntry selectedEbiEntry /* the entry the list currently shows as selected */
    int index;
    int count;
    if (entry != 0) {
        *(void **)entry = sDestructorVtable;
        if (sSelectedEntry == entry) sSelectedEntry = 0;
        index = fn_8027F834_find(EBI_ITEMS, entry, (int)EBI_ITEM_COUNT);
        if (index != -1 && index >= 0 && index < (count = *(volatile int *)&EBI_ITEM_COUNT)) {
            if (index != count - 1)
                EBI_ITEMS[index] = EBI_ITEMS[count - 1];
            *(volatile int *)&EBI_ITEM_COUNT = *(volatile int *)&EBI_ITEM_COUNT - 1;
        }
        if (entry != 0) {
            entry->flag18 = 0;
            entry->flag50 = 0;
            entry->flag5C = 0;
            entry->state24 = 1;
            entry->unk20 = 0;
            entry->flag44 = 0;
        }
        if (shouldFree > 0) fn_80128668((int)entry);
    }
    return entry;
}

/* Linear search of the EBI record-entry list (the list at ebiEntryList: entry
 * pointers at +0x00, count at +0x04): returns the index of value, or -1. */
static inline int fn_80283814_find(void **p, void *value, int count) {
    int i = 0;
    for (; i < count; ++i) {
        if (*p != value) goto increment;
        return i;
increment:
        ++p;
    }
    return -1;
}

/* Destructor of an ebi UI record entry: installs the destructor's vtable, clears the list
 * selection if it pointed here, removes the entry from the live-entry list (the last entry
 * moves into its slot), resets the entry's flags and, when shouldFree is positive, frees
 * the entry itself. */
void *destroyEbiRecordEntry(struct EbiListItem *entry, int shouldFree) {
    int index;
    int count;
    if (entry != 0) {
        *(void **)entry = sRecordEntryDestructVtable;
        if (selectedEbiEntry == entry) selectedEbiEntry = 0;
        index = fn_80283814_find(EBI_ITEMS, entry, (int)EBI_ITEM_COUNT);
        if (index != -1 && index >= 0 && index < (count = *(volatile int *)&EBI_ITEM_COUNT)) {
            if (index != count - 1)
                EBI_ITEMS[index] = EBI_ITEMS[count - 1];
            EBI_ITEM_COUNT--;
        }
        if (entry != 0) {
            entry->flag18 = 0;
            entry->flag50 = 0;
            entry->flag5C = 0;
            entry->state24 = 1;
            entry->unk20 = 0;
            entry->flag44 = 0;
        }
        if (shouldFree > 0) fn_80128668(entry);
    }
    return entry;
}

/* Destructor of the active UI list state: re-installs its vtable pair, clears the global
 * active-state pointer, frees the owned field at +0x20, resets the embedded string list
 * (buffer/count/capacity at +0x40) and, when shouldFree > 0, frees the object itself. */
void *destroyUiListState(void *object, int shouldFree) {
    struct UiListState {
        void *vtable;       /* 0x00: sUiListStateVtable */
        void *vtable2;      /* 0x04: sUiListStateVtable + 0x50 */
        char pad08[0x18];
        void *owned;        /* 0x20: freed here when non-null */
        char pad24[0x1C];
        void **entries;     /* 0x40: string buffer (up to 10 entries of 0x1E bytes) */
        int count;          /* 0x44 */
        int capacity;       /* 0x48 */
    };
    struct UiListState *self = (struct UiListState *)object;

    if (object != 0) {
        self->vtable = sUiListStateVtable;
        self->vtable2 = (char *)sUiListStateVtable + 0x50;
        gActiveUiListState = 0;
        if (self->owned != 0) fn_80128668((int)self->owned);
        if ((unsigned int)self + 0x40 != 0) {
            if ((unsigned int)self + 0x40 != 0) {
                self->entries = 0;
                self->count = 0;
                self->capacity = 0;
            }
        }
        if (shouldFree > 0) fn_80128668((int)object);
    }
    return object;
}

#pragma cplusplus on
extern "C" int activateSelectedEbiEntry(void) {
    /* Key handler: when the selection-mode-2 flag and selectedEbiEntry are set,
     * call the entry object's next() and get() (vtable slots +0x24 and +0x20)
     * and pass both results to fn_8025C204; otherwise suppress the UI key sound. */
    class Object {
    public:
        virtual void v0(); virtual void v1(); virtual void v2();
        virtual void v3(); virtual void v4(); virtual void v5();
        virtual int get(void *);
        virtual int next();
    };
    int value, result;
    if (selectionMode2Flag != 0 && selectedEbiEntry != 0) {
        Object *entryObj = *(Object **)((char *)selectedEbiEntry + 0x60);
        value = entryObj->next();
        entryObj = *(Object **)((char *)selectedEbiEntry + 0x60);
        result = entryObj->get(selectedEbiEntry);
        ((int (*)(int, int))fn_8025C204)(result, value);
    } else {
        suppressUiKeySound();
    }
    return 0;
}
#pragma cplusplus reset
static inline int fn_80283A50_find(void **p, unsigned int value, int count) {
    int i = 0;
    for (; i < count; ++i) {
        if (*p != (void *)value) goto increment;
        return i;
increment:
        ++p;
    }
    return -1;
}
/* Return 1 if selectedEbiEntry is present in the ebiEntryList entry list, otherwise run fallback and return 0. */
/* Returns 1 if the selected EBI list entry is present in the live entry list; otherwise suppresses the UI key sound and returns 0. */ int selectedEbiItemExists(void) {
    int index;
    index = fn_80283A50_find((void **)ebiEntryList[0], (unsigned int)selectedEbiEntry, (int)ebiEntryList[1]);
    if (index >= 0) return 1;
    suppressUiKeySound();
    return 0;
}

/* Linear search of the EBI entry list for value; returns the entry index or -1.
 * Inlined into selectedEbiItemHasRecord. */
static inline int findEbiEntryIndex(void **items, int count, unsigned int value) {
    void **p = items;
    int i;
    for (i = 0; i < count; ++i) {
        if (*p != (void *)value) goto increment;
        return i;
increment:
        ++p;
    }
    return -1;
}
/* Return 1 if the currently selected EBI list item (selectedEbiEntry) is present in the
 * live entry list (ebiEntryList) and has an associated record child at +0x60;
 * otherwise suppress UI key sounds and return 0. */
int selectedEbiItemHasRecord(void) {
    int entryIndex = findEbiEntryIndex((void **)ebiEntryList[0], (int)ebiEntryList[1], (unsigned int)selectedEbiEntry);
    if (entryIndex >= 0 && *(int *)((char *)((void **)ebiEntryList[0])[entryIndex] + 0x60)) {
        return 1;
    }
    suppressUiKeySound();
    return 0;
}

static inline int fn_80283B58_find(struct Fn80283E28List *l, unsigned int value) {
    struct Fn80283E28Obj **p = l->items;
    int i;
    for (i = 0; i < l->count; ++i) {
        if ((unsigned int)*p != value) goto increment;
        return i;
increment:
        ++p;
    }
    return -1;
}

#pragma cplusplus on
extern "C" int getCurrentIdentSlot(void);
extern "C" int statValueIsSet(void *);
extern "C" int initRecordValueInPlace(void *, int, int, int, int);
extern "C" int getStatCurrentValue(void *);
extern "C" int formatTime(void *, int, int);
extern "C" int getLocalizedText(int);
extern "C" int selectNextEbiRecord(void) {
    class Child {
    public:
        virtual void d0();
        virtual const char *f3();
        virtual void d1(); virtual void d2(); virtual void d3();
        virtual const char *f7();
        virtual int f8();
        virtual int f9();
    };
    struct Obj { char pad[0x60]; Child *sub; };
    struct List { Obj **items; int count; };
    char *base = (char *)&gUiMenuState;
    List &list = *(List *)(base + 0xE0);
    int n;
    int count;
    int idx;
    Obj **items;
    unsigned int value;
    int i;
    Obj *obj;
    count = list.count;
    items = list.items;
    value = (unsigned int)selectedEbiEntry;
    idx = fn_80283B58_find((struct Fn80283E28List *)&list, value);
    if (idx >= 0) {
        i = idx;
        do {
            i++;
            if (i >= count) i = 0;
        } while (items[i]->sub == 0 && i != idx);
        {
            Obj *cand;
            if (i >= 0 && i < ((volatile List *)(base + 0xE0))->count && (cand = ((Obj * volatile *)items)[i])->sub != 0) {
                selectedEbiEntry = (void *)cand;
            } else {
                selectedEbiEntry = 0;
            }
        }
        if (i >= 0 && i < ((volatile List *)(base + 0xE0))->count && items[i]->sub != 0) {
            obj = items[i];
            if (obj != 0) {
                const char *s;
                char *d;
                unsigned char c;
                char tmp[0x20];
                s = obj->sub->f3();
                n = 0x20;
                d = base + 0x100;
                goto copyText;
                for (;;) {
                    if (--n <= 0) { d[-1] = 0; break; }
                copyText:
                    c = *s++;
                    *d++ = c;
                    if ((signed char)c == 0) break;
                }
                s = obj->sub->f7();
                d = base + 0x120;
                n = 0x20;
                goto copySound;
                for (;;) {
                    if (--n <= 0) { d[-1] = 0; break; }
                copySound:
                    c = *s++;
                    *d++ = c;
                    if ((signed char)c == 0) break;
                }
                initRecordValueInPlace(tmp, getCurrentIdentSlot(), 0x20507, obj->sub->f8(), obj->sub->f9());
                if (statValueIsSet(tmp) != 0) {
                    getStatCurrentValue(tmp);
                    formatTime(base + 0x140, 0x14, 3);
                } else {
                    s = (const char *)getLocalizedText((int)sEventPathNoBestText);
                    d = base + 0x140;
                    n = 0x14;
                    goto copyIcon;
                    for (;;) {
                        if (--n <= 0) { d[-1] = 0; break; }
                    copyIcon:
                        c = *s++;
                        *d++ = c;
                        if ((signed char)c == 0) break;
                    }
                }
                gSelectedRecordId = obj->sub->f8();
            } else {
                *(volatile char *)(base + 0x120) = 0;
                *(volatile char *)(base + 0x100) = 0;
                gSelectedRecordId = -1;
            }
        } else {
            *(volatile char *)(base + 0x120) = 0;
            *(volatile char *)(base + 0x100) = 0;
            gSelectedRecordId = -1;
        }
    } else {
        suppressUiKeySound();
    }
    return 0;
}
extern "C" int selectPreviousEbiRecord(void) {
    class Child {
    public:
        virtual void d0();
        virtual const char *f3();
        virtual void d1(); virtual void d2(); virtual void d3();
        virtual const char *f7();
        virtual int f8();
        virtual int f9();
    };
    struct Obj { char pad[0x60]; Child *sub; };
    struct List { Obj **items; int count; };
    char *base = (char *)&gUiMenuState;
    List &list = *(List *)(base + 0xE0);
                int n;
    int count;
    int idx;
    Obj **items;
    unsigned int value;
    int i;
    Obj *obj;
    count = ((struct List *)(base + 0xE0))->count;
    items = ((struct List *)(base + 0xE0))->items;
    value = (unsigned int)selectedEbiEntry;
    idx = fn_80283B58_find((struct Fn80283E28List *)(base + 0xE0), value);
    if (idx >= 0) {
        i = idx;
        do {
            i--;
            if (i < 0) i += count;
        } while (items[i]->sub == 0 && i != idx);
        {
            Obj *cand;
            if (i >= 0 && i < ((volatile List *)(base + 0xE0))->count && (cand = ((Obj * volatile *)items)[i])->sub != 0) {
                selectedEbiEntry = (void *)cand;
            } else {
                selectedEbiEntry = 0;
            }
        }
        if (i >= 0 && i < ((volatile List *)(base + 0xE0))->count && items[i]->sub != 0) {
            obj = items[i];
            if (obj != 0) {
                const char *s;
                char *d;
                int a, b;
                unsigned char c;
                char tmp[0x20];
                s = obj->sub->f3();
                n = 0x20;
                d = base + 0x100;
                goto copyText;
                for (;;) {
                    if (--n <= 0) { d[-1] = 0; break; }
                copyText:
                    c = *s++;
                    *d++ = c;
                    if ((signed char)c == 0) break;
                }
                s = obj->sub->f7();
                d = base + 0x120;
                n = 0x20;
                goto copySound;
                for (;;) {
                    if (--n <= 0) { d[-1] = 0; break; }
                copySound:
                    c = *s++;
                    *d++ = c;
                    if ((signed char)c == 0) break;
                }
                initRecordValueInPlace(tmp, getCurrentIdentSlot(), 0x20507, obj->sub->f8(), obj->sub->f9());
                if (statValueIsSet(tmp) != 0) {
                    getStatCurrentValue(tmp);
                    formatTime(base + 0x140, 0x14, 3);
                } else {
                    s = (const char *)getLocalizedText((int)sEventPathNoBestText);
                    d = base + 0x140;
                    n = 0x14;
                    goto copyIcon;
                    for (;;) {
                        if (--n <= 0) { d[-1] = 0; break; }
                    copyIcon:
                        c = *s++;
                        *d++ = c;
                        if ((signed char)c == 0) break;
                    }
                }
                gSelectedRecordId = obj->sub->f8();
            } else {
                base[0x120] = 0;
                base[0x100] = 0;
                gSelectedRecordId = -1;
            }
        } else {
            base[0x120] = 0;
            base[0x100] = 0;
            gSelectedRecordId = -1;
        }
    } else {
        suppressUiKeySound();
    }
    return 0;
}
#pragma cplusplus off

#pragma scheduling on
/* Tail-call alias for initCareerManager, which builds the career UI manager
 * (createUIObjects) and registers its item/identifier table. Called from the
 * contest-entry flow in text_8027D264_.c after the menu list is re-obtained. */
void initCareerManagerThunk(void) {
    initCareerManager();
}

/* Destroys the global career/UI manager singleton (gCareerObj) by delegating
 * to destroyCareerManager, which calls its virtual destructor and clears the pointer. */
/* Tail-call thunk over destroyCareerManager (destroys the gCareerManager singleton). */ void destroyCareerManagerThunk(void) {
    destroyCareerManager();
}

#pragma cplusplus on
extern "C" unsigned char lbl_8055F67C;
extern "C" int runEntryPageMenu(int *, void *);
extern "C" int buildEbiRecordListItem(int *, void *, int *, void *);
extern "C" void showCareerDifficultyUnlockPopup(int);
extern "C" void *constructChassisList(int);
extern "C" int getCareerCompletedChassisCount(void);
extern "C" int showCareerCompletedCarUnlock(void);
extern "C" void buildAndPlaySequenceBuffer(int, int, void *, int);
extern "C" int startCredits(int, int, int);
extern "C" void showUnlockMessagePopup(int);
extern "C" void *memset(void *, int, unsigned int);
#pragma cplusplus on
/* Find the menu item whose child value matches *selectedValue (-1: the first
   available one), apply the options' state-byte effects while walking the list,
   and store the chosen value back through selectedValue; returns 1 when the
   selection changed, 0 when an effect consumed it (e.g. credits start). */
extern "C" int selectMenuItemValue(int *selectedValue, void *itemList, const int *optionsIn, const void *reserved) {
    class Child {
    public:
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5();
        virtual int value();
        virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12();
        virtual void f13(); virtual void f14(); virtual void f15();
        virtual int isZero();
    };
    class Node {
    public:
        virtual void f0(); virtual void f1(); virtual void f2();
        virtual int state();
        virtual int count();
        virtual Child *at(int);
        virtual int isEmpty();
    };
    class List {
    public:
        virtual void f0();
        virtual int count();
        virtual Node *at(int);
    };
    class Sequence {
    public:
        virtual void hide(int);
        virtual void setup(int, int, int);
        virtual void finish(int, int);
    };
    struct Options { int fields[5]; } options;
    int selNode;
    int selChild;
    int firstItemMode;
    int adjusted;
    int i;
    int j;
    int k;
    Node *node;
    int changed;
    int keepGoing;
    List *list;
    Child *child;
    Sequence *sequence;
    unsigned char *stateBytes;

    lbl_8055F67C = 0;
    options = *(const struct Options *)optionsIn;
    firstItemMode = (*selectedValue == -1);
    selNode = -1;
    selChild = -1;
    if ((unsigned)firstItemMode != 0) {
        i = 0;
        while (i < ((List *)itemList)->count()) {
            node = ((List *)itemList)->at(i);
            if (node->isEmpty() == 0) {
                selNode = i;
                j = 0;
                while (j < node->count()) {
                    child = node->at(j);
                    if (child->isZero() == 0) {
                        selChild = j;
                        break;
                    }
                    j++;
                }
            } else {
                i += 1;
                continue;
            }
            break;
        }
        if (selNode < 0) {
            selNode = 0;
        }
        if (0 > selChild) {
            selChild = 0;
        }
    } else {
        i = 0;
        while (i < ((List *)itemList)->count()) {
            node = ((List *)itemList)->at(i);
            k = 0;
            while (k < node->count()) {
                child = node->at(k);
                if (*selectedValue == child->value()) {
                    selNode = i;
                    selChild = k;
                }
                k += 1;
            }
            i++;
        }
    }
    int prevNode = selNode;
    keepGoing = firstItemMode == 0;
    changed = 0;
    while (keepGoing != 0 || runEntryPageMenu(&selNode, itemList) != 0) {
        Node *curNode = ((List *)itemList)->at(selNode);
        if (selNode != prevNode) {
            selChild = 0;
        }
        prevNode = selNode;
        adjusted = buildEbiRecordListItem(&selChild, curNode, options.fields, itemList);
        stateBytes = (unsigned char *)&options.fields[4];
        if (stateBytes[1] != 0) {
            showCareerDifficultyUnlockPopup(curNode->state() + 1);
        }
        if (stateBytes[2] != 0) {
            sequence = (Sequence *)constructChassisList(1);
            sequence->setup(getCareerCompletedChassisCount(), 1, 0);
            sequence->finish(0, showCareerCompletedCarUnlock());
            buildAndPlaySequenceBuffer(0, 0, sequence, 0);
            if (sequence) {
                sequence->hide(1);
            }
        }
        if ((stateBytes[0] != 0 && curNode->state() == 1) ||
            (stateBytes[1] != 0 && curNode->state() == 2)) {
            int flag = stateBytes[2] == 0;
            startCredits(flag, curNode->state() == 2, 1);
        }
        if (stateBytes[1] != 0) {
            return 0;
        }
        if (stateBytes[0] != 0 && curNode->state() < 2) {
            showUnlockMessagePopup(curNode->state() + 1);
        }
        memset(options.fields, 0, 0x14);
        if (adjusted != 0) {
            child = curNode->at(selChild);
            *selectedValue = child->value();
            changed = 1;
            goto exit_loop;
        }
        keepGoing = 0;
    }
exit_loop:
    return changed;
}
extern "C" int getUnlockableCount(void);
extern "C" void *getUnlockableEntry(int);
extern "C" int playCrossedCarSequence(void *, int);
extern "C" int stricmp(const char *, ...);
extern "C" int sCarCategoryNameUpper;
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void buildAndPlaySequenceBuffer(int oldPos, int newPos, void *srcSeq, int param) {
    // Build a playback buffer from srcSeq plus "CAR" entries crossed between oldPos/newPos, play it, then free it.
    class Source {
    public:
        virtual void f0(); virtual void f1(); virtual void f2();
        virtual int getCount();
        virtual void *getAt(int);
        virtual void f5(); virtual void f6(); virtual void f7();
        virtual int getType(int);
    };
    class Buffer {
    public:
        virtual void destroy(int);
        virtual void set(void *, int, int);
        virtual void insert(int, int);
        virtual int getCount();
    };
    int sourceCount;
    if (srcSeq != 0)
        sourceCount = ((Source *)srcSeq)->getCount();
    else
        sourceCount = 0;
    int total = getUnlockableCount();
    total += sourceCount;
    Buffer *destination = (Buffer *)constructChassisList(total);
    if (srcSeq != 0) {
        int itemType;
        int sourceIndex = 0;
        while (sourceIndex < ((Source *)srcSeq)->getCount()) {
            destination->set(((Source *)srcSeq)->getAt(sourceIndex), 1, 0);
            itemType = ((Source *)srcSeq)->getType(sourceIndex);
            destination->insert(destination->getCount() - 1, itemType);
            ++sourceIndex;
        }
    }
    int entryIndex = 0;
    while (entryIndex < getUnlockableCount()) {
        char **carEntry = (char **)getUnlockableEntry(entryIndex);
        if (((int (*)(const char *, const char *))stricmp)(carEntry[0], (const char *)&sCarCategoryNameUpper) == 0) {
            int triggerPos = *(int *)((char *)carEntry + 8);
            if (oldPos < triggerPos && newPos >= triggerPos)
                destination->set(*(void **)((char *)carEntry + 4), 1, 0);
        }
        ++entryIndex;
    }
    if (destination->getCount() > 0)
        playCrossedCarSequence(destination, param);
    if (destination != 0)
        destination->destroy(1);
}

extern "C" int getUiCustomControlGroup(void);
extern "C" int getTrailStatusByName(char *);
extern "C" char sCupPerfectedTrailName[];
extern "C" char sCountFormat[1];
extern "C" unsigned int gSelectedEntry;
extern "C" float sZeroFloat_80564200;
extern "C" void boundedSprintf(char *, int, const char *, ...);
extern "C" void activateTrailByName(char *);
extern "C" void addAnimToWaitFor(char *);
/* Per-frame update of the ring menu widget: refresh its centre, show flag and context, then fill the earned/total counter, highlighted item name and value readouts from the item list and message manager. */ extern "C" void updateRingMenuInfo(void *widget) {
    /* Per-frame update of the ring menu's information fields.  The widget owns
     * an item list (+0x60); this refreshes where the ring is drawn, whether it
     * may be shown, and the three readouts next to it: the "earned/total"
     * counter (+0x74), the highlighted item's name (+0x7E) and its value
     * (+0xB0), the last two looked up by item id in the message manager
     * (getCareerManager).  Widget fields used here:
     *   +0x04/+0x08 ring centre x/y      +0x18 shown flag   +0x1C context id
     *   +0x20 status (0 ok, 1 no list)   +0x48/+0x4C centre passed on to the
     *   drawer, +0x50 update flag, +0x60 item list, +0x64 frozen flag,
     *   +0x68 float field, +0x6C centre x, +0x70 mode for ready(),
     *   +0x74 counter text, +0x7E name text, +0xB0 item value,
     *   +0xCC trail flag, +0xCD "show info" flag. */
    class Item { public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual int active();
    };
    class Widget { public:
        virtual void v0(); virtual void v1(); virtual int getId(); virtual void v3();
        virtual int count(); virtual Item *get(int); virtual void v6();
        virtual int ready(int); virtual int isActive();
    };
    class Lookup { public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual const char *getName(int); virtual int getValue(int);
    };
    unsigned char *p = (unsigned char *)widget;
    int temp;
    if (p[0x64] == 0) { /* not frozen: ask to be shown and refresh the context */
        p[0x18] = 1;
        *(int *)(p + 0x1c) = getUiCustomControlGroup();
    }
    if (*(Widget **)(p + 0x60) != 0) {
        int y;
        int x;
        float zero;
        x = *(volatile int *)(p + 4);
        y = *(volatile int *)(p + 8);
        zero = *(volatile float *)&sZeroFloat_80564200; /* 0.0f */
        *(volatile int *)(p + 0x20) = 0;         /* status: fine */
        p[0x50] = 1;
        *(int *)(p + 0x48) = x;   /* hand the ring's centre on to the drawer */
        *(int *)(p + 0x4c) = y;
        *(int *)(p + 0x6c) = x;
        *(float *)(p + 0x68) = zero;
        if (*(Widget **)(p + 0x60) != 0) {
            int sel;
            /* While the list is playing a trail, (re)select the "cup_perfected"
             * one and queue its name (sCupPerfectedTrailName is that name table). */
            if ((*(Widget **)(p + 0x60))->isActive() != 0 && p[0xcc] == 0) {
                activateTrailByName(sCupPerfectedTrailName);
                addAnimToWaitFor(sCupPerfectedTrailName);
            }
            temp = 0;
            /* -1 while this is the widget the menu points at, 0 otherwise. */
            sel = -(widget == (void *)gSelectedEntry);
            *(int *)(p + 0x70) = sel + 7;
            if ((*(Widget **)(p + 0x60))->ready(sel) != 0) {
                if ((*(Widget **)(p + 0x60))->isActive() == 0 ||
                    getTrailStatusByName(sCupPerfectedTrailName) != 0)
                    temp = 1;
            }
            p[0xcd] = temp; /* show the readouts? */
            if (temp != 0) {
                int active, n;
                /* "earned/total" items, e.g. "3/5". */
                n = (*(Widget **)(p + 0x60))->count();
                active = 0;
                for (temp = 0; temp < n; temp++) {
                    if ((*(Widget **)(p + 0x60))->get(temp)->active() != 0)
                        active++;
                }
                boundedSprintf((char *)(p + 0x74), 10, sCountFormat, active, n);
            } else {
                p[0x74] = 0;
            }
        }
        {
            const char *name;
            /* The highlighted item's name, copied into the 50 bytes at +0x7E. */
            temp = (*(Widget **)(p + 0x60))->getId();
            name = ((Lookup *)((void *(*)(void))getCareerManager)())->getName(temp);
            if (name != 0) {
                unsigned char ch;
                int room = 0x32;
                char *dst = (char *)(p + 0x7e);
                goto copy;
            check:
                if (--room > 0) goto copy;
                dst[-1] = 0; /* truncated: keep it terminated */
                goto done;
            copy:
                ch = *(unsigned char *)name++;
                *dst++ = ch;
                if ((char)ch != 0) goto check;
            done:;
            }
            temp = (*(Widget **)(p + 0x60))->getId();
            *(int *)(p + 0xb0) =
                ((Lookup *)((void *(*)(void))getCareerManager)())->getValue(temp);
        }
    } else {
        *(int *)(p + 0x20) = 1; /* status: nothing to show */
    }
}

extern "C" int getResetRequestedFlag(void);
extern "C" int showActiveWindowGroup(int);
extern "C" int hideActiveWindowGroup(int);
extern "C" void UIMoveGroup(int, int, int);
extern "C" float getFrameDeltaTime(void);
extern "C" void deactivateTrailByName(char *);
extern "C" void *gPendingUnlockEntry;
extern "C" char sUnlockTrailFormat[];
extern "C" float sFillComplete;
extern "C" float lbl_8056420C;
extern "C" float lbl_80564210;
extern "C" float lbl_80564214;
extern "C" float lbl_80564218;
extern "C" float sCareerEntryFadeSeconds;
extern "C" float lbl_8056422C;
extern unsigned char gShownSelectionText[];
#pragma push
#pragma processor 750
extern "C" void updateCareerEntryList(void *arg0) {
    class Item { public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual int active();
    };
    class Widget { public:
        virtual void v0(); virtual void v1(); virtual int getId(); virtual void v3();
        virtual int count(); virtual Item *get(int); virtual void v6();
        virtual int ready(); virtual int isActive(); virtual void v9();
        virtual const char *getDesc();
    };
    class Lookup { public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual const char *getName(int); virtual int getValue(int);
    };
    struct CareerEntry {
        char pad00[4];
        int x04;
        int x08;
        char pad0c[0x10];
        int group;
        int state;
        int prevState;
        int startX;
        int startY;
        int endX;
        int endY;
        float speed;
        float progress;
        int mode;
        unsigned char hideWhenDone;
        char pad45[3];
        int snapX;
        int snapY;
        unsigned char snapFlag;
        char pad51[3];
        int moveX;
        int moveY;
        unsigned char moveFlag;
        char pad5d[3];
        Widget *widget;
        unsigned char isDummy;
        char pad65[3];
        float selFade;
        char pad6c[4];
        int selState;
        char countStr[10];
        char nameStr[0x32];
        int value;
        float starFill[6];
        unsigned char wasActive;
        unsigned char visible;
        bool isDone() const {
            return progress >= 1.0f;
        }
    };
    struct EntryHelper {
        static int findIndex(void *a) {
            for (int i = 0; i < gUiEntryList.count; i++) {
                if (gUiEntryList.items[i] == a)
                    return i;
            }
            return -1;
        }
        static int index(CareerEntry *q) {
            if (q->isDummy != 0)
                return 5;
            for (int i = 0; i < gUiEntryList.count; i++) {
                if (gUiEntryList.items[i] == (void *)q)
                    return i;
            }
            return -1;
        }
    };
    CareerEntry *p = (CareerEntry *)arg0;
    int idx, active, n, v;
    float a, f4, f2, f5, f3, shape;
    const char *name;
    unsigned char ch;
    int room;
    char *dst;

    if (p->isDummy == 0) {
        if (p->state != p->prevState) {
            if (p->state == 0)
                showActiveWindowGroup(p->group);
            else
                hideActiveWindowGroup(p->group);
            p->prevState = p->state;
        }
        if (p->snapFlag != 0) {
            int x4c, x48;
            x48 = p->snapX;
            x4c = p->snapY;
            p->endX = x48;
            p->startX = x48;
            p->endY = x4c;
            p->startY = x4c;
            UIMoveGroup(p->group, x48 - p->x04, x4c - p->x08);
            p->snapFlag = 0;
            p->progress = 1.1f;
        }
        if (p->moveFlag != 0) {
            p->startX = p->x04;
            p->startY = p->x08;
            p->endX = p->moveX;
            p->endY = p->moveY;
            p->progress = 0.0f;
            p->moveFlag = 0;
        }
        a = p->progress + p->speed * getFrameDeltaTime();
        p->progress = a;
        switch (p->mode) {
        case 1:
            a = (a < 1.0f) ? a : 1.0f;
            shape = a * a;
            break;
        case 2:
            a = (a < 1.0f) ? a : 1.0f;
            if (a < -1.0f)
                shape = -1.0f;
            else if (a > 1.0f)
                shape = 1.0f;
            else if (a > 0.0f)
                shape = a * (-2.0f * a * a) + 3.0f * a * a;
            else
                shape = a * (-2.0f * a * a) - 3.0f * a * a;
            break;
        default:
            shape = (p->progress < 1.0f) ? p->progress : 1.0f;
            break;
        }
        f4 = (float)p->endX;
        f2 = (float)p->startX;
        f5 = (float)p->endY;
        f3 = (float)p->startY;
        {
            int ny, nx;
            nx = (int)(f2 + shape * (f4 - f2));
            ny = (int)(f3 + shape * (f5 - f3));
            UIMoveGroup(p->group, nx - p->x04, ny - p->x08);
        }
        if (p->hideWhenDone != 0) {
            if (p->isDone()) {
                p->hideWhenDone = 0;
                p->state = 1;
            }
        }
    }

    if (p->widget != 0) {
        if (p->widget != 0) {
            bool temp;
            if (p->widget->isActive() != 0 && p->wasActive == 0) {
                activateTrailByName(sCupPerfectedTrailName);
                addAnimToWaitFor(sCupPerfectedTrailName);
            }
            p->selState = (p == (CareerEntry *)gSelectedEntry) ? 6 : 7;
            temp = (p->widget->ready() != 0 &&
                    (p->widget->isActive() == 0 ||
                     getTrailStatusByName(sCupPerfectedTrailName) != 0));
            p->visible = temp;
            if (temp != 0) {
                n = p->widget->count();
                active = 0;
                for (idx = 0; idx < n; idx++) {
                    if (p->widget->get(idx)->active() != 0)
                        active++;
                }
                boundedSprintf(p->countStr, 10, sCountFormat, active, n);
            } else {
                p->countStr[0] = 0;
            }
        }
        name = ((Lookup *)((void *(*)(void))getCareerManager)())->getName(p->widget->getId());
        if (name != 0) {
            dst = p->nameStr;
            room = 0x32;
            goto copy1;
        check1:
            if (--room > 0) goto copy1;
            dst[-1] = 0;
            goto done1;
        copy1:
            ch = *(unsigned char *)name++;
            *dst++ = ch;
            if ((char)ch != 0) goto check1;
        done1:;
        }
        v = p->widget->getId();
        p->value = ((Lookup *)((void *(*)(void))getCareerManager)())->getValue(v);
        if (p->widget->ready() != 0)
            showActiveWindowGroup(EntryHelper::index(p) + 0xb);
        else
            hideActiveWindowGroup(EntryHelper::index(p) + 0xb);
        if (p->wasActive != 0)
            showActiveWindowGroup(EntryHelper::index(p) + 0x15);
        else
            hideActiveWindowGroup(EntryHelper::index(p) + 0x15);
        p->wasActive = (unsigned char)p->widget->isActive();
        {
            float half = getFrameDeltaTime() / 0.5f;
            float *f = p->starFill;
            for (int i = 0; i < p->widget->count(); i++) {
                float delta = p->widget->get(i)->active() != 0 ? half : -half;
                float val = *f + delta;
                val = (1.0f < val) ? 1.0f : val;
                val = (val > 0.0f) ? val : 0.0f;
                *f++ = val;
            }
        }
        {
            float dt = getFrameDeltaTime() / 0.1f;
            if (p == (CareerEntry *)gSelectedEntry) {
                float val = p->selFade + dt;
                val = (1.0f < val) ? 1.0f : val;
                p->selFade = val;
            } else {
                float val = p->selFade - dt;
                val = (0.0f > val) ? 0.0f : val;
                p->selFade = val;
            }
        }
        if (p == (CareerEntry *)gPendingUnlockEntry) {
            char buf[0x1e];
            boundedSprintf(buf, 0x1e, sUnlockTrailFormat, EntryHelper::index(p) + 1);
            if (getTrailStatusByName(buf) == 2) {
                deactivateTrailByName(buf);
                gPendingUnlockEntry = 0;
                idx = EntryHelper::findIndex(p);
                gShownSelectionText[0] = 0;
                if (idx >= 0 && idx < *(volatile int *)&gUiEntryList.count) {
                    CareerEntry *next = (CareerEntry *)gUiEntryList.items[idx];
                    gSelectedEntry = (unsigned int)next;
                    if (next != 0 && *(Widget * volatile *)&next->widget != 0) {
                        const char *s = next->widget->getDesc();
                        dst = (char *)gShownSelectionText;
                        room = 0x64;
                        goto copy2;
                    check2:
                        if (--room > 0) goto copy2;
                        dst[-1] = 0;
                        goto done2;
                    copy2:
                        ch = *(unsigned char *)s++;
                        *dst++ = ch;
                        if ((char)ch != 0) goto check2;
                    done2:;
                    }
                } else {
                    gSelectedEntry = 0;
                }
            }
        }
    } else {
        hideActiveWindowGroup(EntryHelper::index(p) + 0xb);
        hideActiveWindowGroup(EntryHelper::index(p) + 0x15);
        hideActiveWindowGroup(EntryHelper::index(p) + 1);
    }

    if (EntryHelper::index(p) == 0) {
        CareerEntry *selEntry = (CareerEntry *)gSelectedEntry;
        if (selEntry != 0) {
            bool ok = (selEntry->widget != 0 &&
                (getResetRequestedFlag() != 0 || selEntry->widget->ready() != 0));
            if (ok) {
                showActiveWindowGroup(0x1f);
                return;
            }
        }
        hideActiveWindowGroup(0x1f);
    }
}
#pragma pop
#pragma push
#pragma processor 750
/* Draws the career menu's entry-icon ring. The icons of the widget's entry list
 * (+0x60) are placed on a circle around the widget centre: the first icon sits at
 * 3*pi/2 (bottom), the step between icons is 40 degrees when the list has four
 * entries and 35 degrees otherwise, and the ring radius is 0.3 * the widget width.
 * An idle entry draws the empty star ("star_small_empty"), an active one the full
 * star ("star_small_full") - or, while the entry's fill amount (the float at
 * +0xB4 + 4*entry, animated towards 1 by updateCareerEntryList) is still below 1, it draws the
 * empty star and blends the full one on top with 2.0 - fill.
 *
 * Widget fields used: +0x04/+0x08 screen position, +0x0C width, +0x10 height,
 * +0x60 the entry list, +0xB4+4*entry per-entry fill amount, +0xCD visible flag. */
extern "C" void drawCareerIconRing(void *widget) {
    class CareerRingItem { public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual int active();
    };
    class CareerRingList { public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual int count(); virtual CareerRingItem *get(int);
    };
    class SpriteBlitter { public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void draw(void *art, int size, int mode, float x, float y);
        virtual void blend(void *art, int size, int mode, float x, float y, float alpha);
    };
    struct CareerRingWidget {
        char pad00[0x04];
        int x;                          /* +0x04 */
        int y;                          /* +0x08 */
        int width;                      /* +0x0C */
        int height;                     /* +0x10 */
        char pad14[0x4C];               /* +0x14 */
        CareerRingList *entries;        /* +0x60 */
        char pad64[0x69];               /* +0x64, per-entry fill amounts start at +0xB4 */
        unsigned char visible;          /* +0xCD */
    };
    extern void screenToCentered(float *, float *, int, int);
    extern double cos(double), sin(double), __fabs(double);
    /* Ring geometry constants (radians/degrees as stored): radius scale 0.3 of the
     * widget width, 40-degree step for a 4-entry ring, 35 degrees otherwise, base
     * angle 3*pi/2 (bottom of the circle), and the blend base 2.0 used as
     * alpha = 2.0 - fill while an unlocked entry's star fades in. */
    extern float sCareerRingRadiusScale;
    extern float sCareerRingStepAngleFour;
    extern float sCareerRingStepAngleDefault;
    extern float sCareerRingBaseAngle;
    extern float sCareerRingBlendBase;
    extern float sFillComplete;
    extern float s_floatEpsilon[];
    extern int sEmptyStarArt[], sFullStarArt[];
    float stepAngle, centerX, centerY, ringRadius, baseAngle, blendBase, fullFill, angle, iconX, iconY;
    char *fillOffset;
    int entry;
    CareerRingWidget *ring = (CareerRingWidget *)widget;
    if (ring->entries == 0 || ring->visible == 0) {
        return;
    }
    screenToCentered(&iconX, &iconY, ring->x, ring->y);
    centerX = iconX + 0.5f * (float)ring->width;
    centerY = iconY - 0.5f * (float)ring->height;
    ringRadius = sCareerRingRadiusScale * (float)ring->width;
    if (ring->entries->count() == 4) {
        stepAngle = sCareerRingStepAngleFour;
    } else {
        stepAngle = sCareerRingStepAngleDefault;
    }
    baseAngle = sCareerRingBaseAngle;
    blendBase = sCareerRingBlendBase;
    fullFill = sFillComplete;
    /* fillOffset walks the per-entry fill amounts (float at +0xB4 + 4*entry).
     * Each icon is a 20x20 sprite blitted through the career manager singleton. */
    for (fillOffset = (char *)ring, entry = 0; entry < ring->entries->count(); fillOffset += 4, entry++) {
        angle = baseAngle + stepAngle * ((float)entry - 0.5f * (float)(ring->entries->count()-1));
        iconX = centerX + ringRadius * (float)cos(angle);
        iconY = centerY + ringRadius * (float)sin(angle);
        if (ring->entries->get(entry)->active()) {
            /* An active entry whose fill amount has not reached 1 yet shows the empty
             * star with the full star blended over it, fading in as the fill rises. */
            if (!((float)__fabs(*(float *)(fillOffset+0xb4)-fullFill) <= s_floatEpsilon[0])) {
                ((SpriteBlitter *)getCareerManager())->draw(sEmptyStarArt,20,-1,iconX,iconY);
                ((SpriteBlitter *)getCareerManager())->blend(sFullStarArt,20,-1,iconX,iconY,blendBase-*(float *)(fillOffset+0xb4));
            } else {
                ((SpriteBlitter *)getCareerManager())->draw(sFullStarArt,20,-1,iconX,iconY);
            }
        } else {
            ((SpriteBlitter *)getCareerManager())->draw(sEmptyStarArt,20,-1,iconX,iconY);
        }
    }
}
#pragma pop

#pragma cplusplus off
extern char sNameNumberFormat;
static inline void fn_802857A8_post(void *entry, const char *name) {
    /* Formats a message naming `name` and this entry's 1-based slot in the entry list, then posts it. */
    char text[0x64];
    boundedSprintf(text, 0x64, &sNameNumberFormat, name,
                fn_80283814_find((void **)ebiEntryList[0], entry, ebiEntryList[1]) + 1);
    activateTrailByName(text);
    addAnimToWaitFor(text);
}

#pragma push
#pragma cplusplus off
#pragma dont_inline getCareerManager
void setupEbiEntry(void *arg0) {
    extern char sNameNumberFormat;
    extern unsigned int ebiEntryList[];
    extern char gCareerUiStrings[];
    char *base = gCareerUiStrings;
    unsigned char *p = (unsigned char *)arg0;
    register void *obj;
    int b, a;
    int mode;
    const char *s;
    long n;
    char *d;
    char tmp0[0x64], tmp1[0x64], tmp2[0x64], tmp3[0x64], other[0x14], *stack;
    p[0x18] = 1;
    *(int *)(p + 0x1c) = getUiCustomControlGroup();
    obj = *(void **)(p + 0x60);
    if (obj) {
        b = *(int *)(p + 8);
        a = *(int *)(p + 4);
        *(int *)(p + 0x20) = 0;
        p[0x50] = 1;
        *(int *)(p + 0x48) = a;
        *(int *)(p + 0x4c) = b;
        *(int *)(p + 0x68) = a;
        *(float *)(p + 0x64) = 0.0f;
#pragma cplusplus on
        {
            class Child {
            public:
                virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
                virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
                virtual const char *v8(); virtual int v9();
                virtual int v10(); virtual int v11();
                virtual void v12(); virtual const char *v13(); virtual int v14();
                virtual int v15(); virtual int v16(); virtual int v17(); virtual int v18();
            };
            class Drawer {
            public:
                virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
                virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
                virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
                virtual void v12(const char *); virtual void v13(); virtual void v14(const char *);
            };
            Child *c = (Child *)obj;
            p[0x98] = (unsigned char)c->v14();
            c = (Child *)*(void **)(p + 0x60);
            p[0x99] = (unsigned char)c->v16();
            c = (Child *)*(void **)(p + 0x60);
            if (c) {
                formatGroupedInt((char *)(p + 0x6c), 0x1e, (const char *)c->v8());
                s = sSlashText;
                n = 0x1e;
                d = (char *)(p + 0x6c);
                while (*d != 0) { --n; ++d; }
                if (n > 0) {
                    while ((*d++ = *s++) != 0) {
                        if (--n <= 0) { d[-1] = 0; break; }
                    }
                }
                c = (Child *)*(void **)(p + 0x60);
                formatGroupedInt(other, 0x14, (const char *)c->v13());
                n = 0x1e;
                d = (char *)(p + 0x6c);
                while (*d != 0) { --n; ++d; }
                if (n > 0) {
                    s = other + 1;
                    while ((*d++ = *s++) != 0) {
                        if (--n <= 0) { d[-1] = 0; break; }
                    }
                }
                if (p[0x98] == 0) {
                    c = (Child *)*(void **)(p + 0x60);
                    if (c->v14() != 0) {
                        ((Drawer *)getCareerManager())->v12(base + 0x1bc);
                        s = base + 0xb00;
                        boundedSprintf(tmp0, 0x64, &sNameNumberFormat, s,
                            fn_80283814_find((void **)ebiEntryList[0], p, ebiEntryList[1]) + 1);
                        activateTrailByName(tmp0);
                        addAnimToWaitFor(tmp0);
                    }
                }
                if (p[0x99] == 0) {
                    c = (Child *)*(void **)(p + 0x60);
                    if (c->v16() != 0) {
                        ((Drawer *)getCareerManager())->v12(base + 0x1e0);
                        s = base + 0xb10;
                        boundedSprintf(tmp1, 0x64, &sNameNumberFormat, s,
                            fn_80283814_find((void **)ebiEntryList[0], p, ebiEntryList[1]) + 1);
                        activateTrailByName(tmp1);
                        addAnimToWaitFor(tmp1);
                    }
                }
                c = (Child *)*(void **)(p + 0x60);
                if (c->v14() != 0) *(int *)(p + 0x9c) = 1;
                else *(int *)(p + 0x9c) = 0;
                c = (Child *)*(void **)(p + 0x60);
                mode = c->v9();
                if (mode >= 0 && mode < 5) {
                    stack = (char *)__AXGetStackHead();
                    if (((int (*)(const char *, const char *))stricmp)(stack, (char *)(p + 0x8a)) != 0) {
                        if (!mode) {
                            ((Drawer *)getCareerManager())->v12(base + 0x1a0);
                            s = base + 0xb24;
                            boundedSprintf(tmp2, 0x64, &sNameNumberFormat, s,
                                fn_80283814_find((void **)ebiEntryList[0], p, ebiEntryList[1]) + 1);
                            activateTrailByName(tmp2);
                            addAnimToWaitFor(tmp2);
                        } else {
                            ((Drawer *)getCareerManager())->v12(base + 0x180);
                            s = base + 0xb30;
                            boundedSprintf(tmp3, 0x64, &sNameNumberFormat, s,
                                fn_80283814_find((void **)ebiEntryList[0], p, ebiEntryList[1]) + 1);
                            activateTrailByName(tmp3);
                            addAnimToWaitFor(tmp3);
                        }
                    }
                    {
                        register char *dst = (char *)(p + 0x8a);
                        n = 10;
                        while ((*dst++ = *stack++) != 0) {
                            if ((int)--n <= 0) { dst[-1] = 0; break; }
                        }
                    }
                }
                *(int *)(p + 0x94) = ((void *)p == selectedEbiEntry);
            } else {
                p[0x6c] = 0;
                p[0x8a] = 0;
                *(int *)(p + 0x94) = 0;
                p[0x98] = 0;
                p[0x99] = 0;
            }
        }
#pragma cplusplus reset
    } else {
        *(int *)(p + 0x20) = 1;
    }
}

#pragma cplusplus off
extern char sNameNumberFormat;
/* Formats a message naming `name` and this entry's 1-based slot in the entry list, then posts it. */
static inline void fn_80285CB8_post(void *entry, const char *name) {
    char text[0x64];
    boundedSprintf(text, 0x64, &sNameNumberFormat, name,
                fn_80283814_find((void **)ebiEntryList[0], entry, ebiEntryList[1]) + 1);
    activateTrailByName(text);
    addAnimToWaitFor(text);
}

#pragma cplusplus off
#pragma auto_inline off
void updateEbiEntry(void *arg0) {
    extern unsigned int ebiEntryList[];
    extern int showActiveWindowGroup(int);
    extern int hideActiveWindowGroup(int);
    extern float getFrameDeltaTime(void);
    extern void UIMoveGroup(int, int, int);
    extern void formatGroupedInt(char *, int, const char *);
    extern void *getCareerManager(void);
    extern void *__AXGetStackHead(void);
    extern int stricmp(const char *, ...);
    extern void *selectedEbiEntry;
    extern char sSlashText[8];
    extern char gCareerUiStrings[];
    unsigned char *b = (unsigned char *)arg0;
    char *base = gCareerUiStrings;
    float alpha;
    float f4, f2, f5, f3, shape, dt;
    double lim;
    const char *s;
    int count;
    register char *d;
    int v7;
    char other[0x14];

    if (*(int *)(b + 0x20) != *(int *)(b + 0x24)) {
        if (*(int *)(b + 0x20) == 0)
            showActiveWindowGroup(*(int *)(b + 0x1C));
        else
            hideActiveWindowGroup(*(int *)(b + 0x1C));
        *(int *)(b + 0x24) = *(int *)(b + 0x20);
    }
    if (b[0x50] != 0) {
        int x4C;
        int x48 = *(int *)(b + 0x48);
        x4C = *(int *)(b + 0x4C);
        *(int *)(b + 0x30) = x48;
        *(int *)(b + 0x28) = x48;
        *(int *)(b + 0x34) = x4C;
        *(int *)(b + 0x2C) = x4C;
        UIMoveGroup(*(int *)(b + 0x1C), x48 - *(int *)(b + 0x04),
                    x4C - *(int *)(b + 0x08));
        b[0x50] = 0;
        *(float *)(b + 0x3C) = 1.1f;
    }
    if (b[0x5C] != 0) {
        *(int *)(b + 0x28) = *(int *)(b + 0x04);
        *(int *)(b + 0x2C) = *(int *)(b + 0x08);
        *(int *)(b + 0x30) = *(int *)(b + 0x54);
        *(int *)(b + 0x34) = *(int *)(b + 0x58);
        *(float *)(b + 0x3C) = 0.0f;
        b[0x5C] = 0;
    }
    alpha = *(float *)(b + 0x3C) + *(float *)(b + 0x38) * getFrameDeltaTime();
    *(float *)(b + 0x3C) = alpha;
    switch (*(int *)(b + 0x40)) {
    case 1:
        alpha = (alpha < 1.0f) ? alpha : 1.0f;
        shape = alpha * alpha;
        break;
    case 2:
        alpha = (alpha < 1.0f) ? alpha : 1.0f;
        shape = (alpha < -1.0f) ? -1.0f
              : (alpha > 1.0f) ? 1.0f
              : (alpha > 0.0f)
                    ? alpha * (-2.0f * alpha * alpha) + 3.0f * alpha * alpha
                    : alpha * (-2.0f * alpha * alpha) - 3.0f * alpha * alpha;
        break;
    default:
        shape = (*(float *)(b + 0x3C) < 1.0f) ? *(float *)(b + 0x3C) : 1.0f;
        break;
    }
    f4 = (float)*(int *)(b + 0x30);
    f2 = (float)*(int *)(b + 0x28);
    f5 = (float)*(int *)(b + 0x34);
    f3 = (float)*(int *)(b + 0x2C);
    {
        int nx = (int)(f2 + shape * (f4 - f2));
        int ny = (int)(f3 + shape * (f5 - f3));
        UIMoveGroup(*(int *)(b + 0x1C), nx - *(int *)(b + 0x04),
                    ny - *(int *)(b + 0x08));
    }
    if (b[0x44] != 0) {
        register int done = *(float *)(b + 0x3C) >= 1.0f;
        if (done) {
            b[0x44] = 0;
            *(int *)(b + 0x20) = 1;
        }
    }

    if (*(void **)(b + 0x60) != 0) {
#pragma cplusplus on
        class Child {
        public:
            virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
            virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
            virtual const char *text(); virtual int mode();
            virtual void v10(); virtual void v11(); virtual void v12();
            virtual const char *suffix(); virtual int flagA(); virtual int v15(); virtual int flagB();
        };
        class Drawer {
        public:
            virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
            virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
            virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
            virtual void use(const char *);
        };
        char *stack;
        int mode;
        int v28;
        if (*(void **)(b + 0x60) != 0) {
            formatGroupedInt((char *)(b + 0x6C), 0x1E, (*(Child **)(b + 0x60))->text());
            s = sSlashText;
            count = 0x1E;
            d = (char *)(b + 0x6C);
            while (*d != 0) { count--; d++; }
            if (count > 0) {
                while ((*d++ = *s++) != 0) {
                    if (--count <= 0) { d[-1] = 0; break; }
                }
            }
            formatGroupedInt(other, 0x14, (*(Child **)(b + 0x60))->suffix());
            d = (char *)(b + 0x6C);
            count = 0x1E;
            while (*d != 0) { count--; d++; }
            if (0 < count) {
                s = other + 1;
                while ((*d++ = *s++) != 0) {
                    if (--count <= 0) { d[-1] = 0; break; }
                }
            }
            if (b[0x98] == 0 && (*(Child **)(b + 0x60))->flagA() != 0) {
                ((Drawer *)((void *(*)(void))getCareerManager)())->use(base + 0x1BC);
                fn_80285CB8_post(b, base + 0xB00);
            }
            if (b[0x99] == 0 && (*(Child **)(b + 0x60))->flagB() != 0) {
                ((Drawer *)((void *(*)(void))getCareerManager)())->use(base + 0x1E0);
                fn_80285CB8_post(b, base + 0xB10);
            }
            if ((*(Child **)(b + 0x60))->flagA() != 0) *(int *)(b + 0x9C) = 1;
            else *(int *)(b + 0x9C) = 0;
            mode = (*(Child **)(b + 0x60))->mode();
            if (mode >= 0 && mode < 5) {
                stack = (char *)__AXGetStackHead();
                if (((int (*)(const char *, const char *))stricmp)(stack, (char *)(b + 0x8A)) != 0) {
                    if (mode == 0) {
                        ((Drawer *)((void *(*)(void))getCareerManager)())->use(base + 0x1A0);
                        fn_80285CB8_post(b, base + 0xB24);
                    } else {
                        ((Drawer *)((void *(*)(void))getCareerManager)())->use(base + 0x180);
                        fn_80285CB8_post(b, base + 0xB30);
                    }
                }
                d = (char *)(b + 0x8A);
                count = 10;
                while ((*d++ = *stack++) != 0) {
                    if (--count <= 0) { d[-1] = 0; break; }
                }
            }
            *(int *)(b + 0x94) = ((void *)b == selectedEbiEntry);
        } else {
            b[0x6C] = 0;
            b[0x8A] = 0;
            *(int *)(b + 0x94) = 0;
            b[0x98] = 0;
            b[0x99] = 0;
        }
        v28 = (int)(-27.0f * *(float *)(b + 0x64));
        dt = getFrameDeltaTime() / 0.1f;
        dt = ((void *)b == selectedEbiEntry) ? dt : -dt;
        lim = *(float *)(b + 0x64) + dt;
        lim = (sFillComplete < lim) ? sFillComplete : lim;
        lim = (lim > sZeroFloat_80564200) ? lim : sZeroFloat_80564200;
        v7 = (int)(-27.0f * (float)lim);
        *(int *)(b + 0x4C) = *(int *)(b + 0x08);
        b[0x50] = 1;
        *(float *)(b + 0x64) = lim;
        *(int *)(b + 0x48) = *(int *)(b + 0x68) + v7;
        UIMoveGroup(fn_80283814_find((void **)ebiEntryList[0], b, ebiEntryList[1]) + 0x0B, (v28 = v7 - v28), 0);
        UIMoveGroup(fn_80283814_find((void **)ebiEntryList[0], b, ebiEntryList[1]) + 0x15, v28, 0);
        if (b[0x98] != 0)
            showActiveWindowGroup(fn_80283814_find((void **)ebiEntryList[0], b, ebiEntryList[1]) + 0x0B);
        else
            hideActiveWindowGroup(fn_80283814_find((void **)ebiEntryList[0], b, ebiEntryList[1]) + 0x0B);
        if (b[0x99] != 0)
            showActiveWindowGroup(fn_80283814_find((void **)ebiEntryList[0], b, ebiEntryList[1]) + 0x15);
        else
            hideActiveWindowGroup(fn_80283814_find((void **)ebiEntryList[0], b, ebiEntryList[1]) + 0x15);
        b[0x98] = (unsigned char)(*(Child **)(b + 0x60))->flagA();
        b[0x99] = (unsigned char)(*(Child **)(b + 0x60))->flagB();
        return;
    }
    hideActiveWindowGroup(fn_80283814_find((void **)ebiEntryList[0], b, ebiEntryList[1]) + 0x0B);
    hideActiveWindowGroup(fn_80283814_find((void **)ebiEntryList[0], b, ebiEntryList[1]) + 0x15);
}
#pragma auto_inline reset
#pragma cplusplus on
extern "C" int showActiveWindowGroup(int);
extern "C" int hideActiveWindowGroup(int);
/* Forward virtual v1() to this title plane's sub-object (m_sub at +0x1C). */
/* Vtable thunk: forward the title plane's virtual v1() to its sub-object (m_sub at +0x1C). */ extern "C" void forwardTPlaneSubV1(void* plane) {
    ((ebi::title::TPlaneObj*)plane)->m_sub->v1();
}
#pragma cplusplus on
/* Vtable thunk: forward the title plane's virtual v2() to its sub-object (m_sub at +0x1C). */ extern "C" void forwardTPlaneSubV2(void* plane) {
    /* Forward virtual v2() to this title plane's sub-object (m_sub at +0x1C). */
    ((ebi::title::TPlaneObj*)plane)->m_sub->v2();
}
#pragma cplusplus on
/* Vtable thunk: forward the title plane's virtual v3() to its sub-object (m_sub at +0x1C). */ extern "C" void forwardTPlaneSubV3(void* plane) {
    /* Forward virtual v3() to this title plane's sub-object (m_sub at +0x1C). */
    ((ebi::title::TPlaneObj*)plane)->m_sub->v3();
}
#pragma cplusplus on
/* Vtable thunk: forward the title plane's virtual v4() to its sub-object (m_sub at +0x1C). */ extern "C" void forwardTPlaneSubV4(void* plane) {
    /* Forward virtual v4() to this title plane's sub-object (m_sub at +0x1C). */
    ((ebi::title::TPlaneObj*)plane)->m_sub->v4();
}
#pragma cplusplus on
/* Vtable thunk: forwards the title plane's virtual v5() (slot 0x1C) to its sub-object (m_sub at +0x1C). */ extern "C" void forwardTPlaneSubV5(void* plane) {
    /* Forward v5() to the sub-object of this title plane. */
    ((ebi::title::TPlaneObj*)plane)->m_sub->v5();
}
#pragma cplusplus on
/* Vtable thunk: forward the title plane's virtual v6() to its sub-object (m_sub at +0x1C). */ extern "C" void forwardTPlaneSubV6(void* plane) {
    /* Forward v6() to the sub-object of this title plane. */
    ((ebi::title::TPlaneObj*)plane)->m_sub->v6();
}
#pragma cplusplus on
struct Fn867B0Iface {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual int v8();
};
struct Fn87238A {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual int v14();
};
struct Fn87238B {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(char *);
};
#pragma cplusplus on
/* Vtable thunk: forward the title plane's virtual v7() to its sub-object (m_sub at +0x1C). */ extern "C" void forwardTPlaneSubV7(void *plane) {
    /* Forward v7 (vtable slot 0x24) to the title plane's sub-object (m_sub at +0x1C). */
    ((ebi::title::TPlaneObj*)plane)->m_sub->v7();
}
#pragma cplusplus off
/* Title plane value: if the plane has a value spec at +0x20, return its
 * value (int at +0, scaled by the float at +0x10) clamped to its max (int at +4);
 * otherwise forward v8() to the plane's sub-object (m_sub at +0x1C). */
int getTitlePlaneValue(void *__restrict plane) {
    register void *valueSpec = *(void **)((char *)plane + 0x20);
    if (valueSpec != 0) {
        int scaledValue = (int)((float)*(int *)valueSpec + *(float *)((char *)valueSpec + 0x10));
        int maxValue = *(int *)((char *)valueSpec + 4);
        if (scaledValue < maxValue)
            return scaledValue;
        return maxValue;
    }
#pragma cplusplus on
    return ((ebi::title::TPlaneObj*)plane)->m_sub->v8();
#pragma cplusplus reset
}

/* Refresh this object: query its value (vtable slot 8) and apply it back (vtable slot 10). */
void refreshObjectValue(void *self) {
    void *obj = self;
    int value;
#pragma cplusplus on
    struct ValueObject {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual int getValue(); virtual void v9(); virtual void applyValue(int);
    };
    /* Query the object's current value and write it straight back. */
    value = ((struct ValueObject *)obj)->getValue();
    ((struct ValueObject *)obj)->applyValue(value);
#pragma cplusplus reset
}

#pragma cplusplus on
/* Forward virtual method v10 to the plane's TPlaneSub sub-object. */
/* Vtable thunk: forward the title plane's virtual v10() to its sub-object (m_sub at +0x1C). */ extern "C" void forwardTPlaneSubV10(void* plane) {
    ((ebi::title::TPlaneObj*)plane)->m_sub->v10();
}
#pragma cplusplus on
/* Vtable thunk: forward the title plane's virtual v11() to its sub-object (m_sub at +0x1C). */ extern "C" void forwardTPlaneSubV11(void* plane) {
    /* Forward virtual method v11 to the plane's TPlaneSub sub-object. */
    ((ebi::title::TPlaneObj*)plane)->m_sub->v11();
}
#pragma cplusplus on
/* Forward virtual method v12 to the plane's TPlaneSub sub-object. */
/* Vtable thunk: forward the title plane's virtual v12() to its sub-object (m_sub at +0x1C). */ extern "C" void forwardTPlaneSubV12(void* plane) {
    ((ebi::title::TPlaneObj*)plane)->m_sub->v12();
}
#pragma cplusplus on
/* Forward virtual v13() to this title plane's sub-object (m_sub at +0x1C). */ extern "C" void forwardTPlaneSubV13(void* plane) {
    /* Forward virtual v13() to this title plane's sub-object (m_sub at +0x1C). */
    ((ebi::title::TPlaneObj*)plane)->m_sub->v13();
}
#pragma cplusplus on
/* TPlaneSub predicate: nonzero if virtual v13 (vtable+0x3c) is <= the value of virtual v8 (vtable+0x28); v17 variant is TPlaneSub_isBelowLimit. */ extern "C" int isPlaneSubBelowLimit13(void *plane) {
    /* Returns nonzero if the object's virtual method at slot 13 returns a value <= the value returned by the virtual method at slot 8. */
    class Dummy {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual int v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual int v13();
    };
    Dummy *o = (Dummy *)plane;
    int value13 = o->v13();
    return value13 <= o->v8();
}
#pragma cplusplus reset
/* Forward virtual v15() to this title plane's sub-object (m_sub at +0x1C). */ extern "C" void forwardTPlaneSubV15(void* plane) {
    /* Forward the v15() virtual call to the TPlaneSub (m_sub) of the TPlaneObj. */
    ((ebi::title::TPlaneObj*)plane)->m_sub->v15();
}
#pragma cplusplus on
/* TPlaneSub predicate: reads the class's two int-returning virtuals on the same
 * plane - v17 (vtable+0x4c) first, then v8 (vtable+0x28) - and reports whether
 * the first has come down to or below the second.  isPlaneSubBelowLimit13 is the same test
    * with v13 (vtable+0x3c) in place of v17. */
/* Report whether TPlaneSub's v17 value has come down to or below its v8 value. */ extern "C" int TPlaneSub_isBelowLimit(ebi::title::TPlaneSub* plane) {
    int value17 = plane->v17();
    return value17 <= plane->v8();
}
/* Vtable thunk: forward the title plane's virtual v17() to its sub-object (m_sub at +0x1C). */ extern "C" void forwardTPlaneSubV17(void* plane) {
    /* Forward virtual v17() to this title plane's sub-object (m_sub at +0x1C). */
    ((ebi::title::TPlaneObj*)plane)->m_sub->v17();
}
#pragma cplusplus off
extern float s_floatEpsilon[];
extern float getFrameDeltaTime(void);
extern void requestFade(int);
extern char sRankCategoryNameUpper[4];
static inline void fn_80286A34_select(int idx);
#pragma cplusplus on
class Fn86A34Draw { public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void use(char *);
};
extern "C" int showActiveWindowGroup(int);
extern "C" int getLocalizedText(int);
#pragma cplusplus off
/* Tally panel control handler: request 13 skips the score-up animation by snapping
 * the rolling counter to its final value (the counter's whole span end - start),
 * unless the panel already skipped the tally. Returns 1 when the request was
 * handled, 0 otherwise. */
int handleTallyPanelControl(void *tally, int request) {
    struct Panel {
        char _pad00[0x20];
        void *counterWidget;         /* +0x20: rolling score counter */
        unsigned char _pad24[0x04];
        unsigned char style;         /* +0x28 */
        unsigned char skipped;       /* +0x29 */
    };
    struct Counter {
        int start;                   /* +0x00: value the count-up starts from */
        int end;                     /* +0x04: value the count-up ends at */
        unsigned char _pad08[0x08];
        float shown;                 /* +0x10: value currently displayed */
    };
    struct Panel *panel = (struct Panel *)tally;
    struct Counter *counter;
    int span;

    switch (request) {
    case 13:
        counter = (struct Counter *)panel->counterWidget;
        if (counter != 0 && panel->skipped == 0) {
            span = counter->end - counter->start;
            counter->shown = (float)span;
            return 1;
        }
        break;
    }
    return 0;
}

#pragma push
#pragma cplusplus on
static int fn_80286A34_size(struct Fn80283E28List *l) { return l->count; }
extern "C" void updateEbiEntryPanel(void *panel) {
    /* Per-frame update of the EBI entry panel: watches the scroll span, refreshes
     * the selected entry's detail fields (name/value/time readouts in
     * gUiMenuState), posts trail messages when a trail finishes, and raises the
     * record/unlock popup requests (+0x2B/+0x34) when the scroll crosses an
     * unlockable entry's threshold. */
    class Child {
    public:
        virtual void d0();
        virtual char *f3();
        virtual void d1(); virtual void d2(); virtual void d3();
        virtual char *f7();
        virtual int f8();
        virtual int f9();
    };
    struct Obj { char pad[0x60]; Child *sub; };
    struct List {
        Obj **items;
        int count;
        int size() { return count; }
    };
    struct Span {
        int start;
        int end;
        float rate;
        unsigned char flag;
        float pos;
        int getCurrent() {
            int v = (int)((float)start + pos);
            int e = end;
            if (v < e) e = v;
            return e;
        }
    };
    struct StatKey { char buf[0x24]; };
    char *strs = (char *)gCareerUiStrings;
    char *base = (char *)&gUiMenuState;
    char *self = (char *)panel;
    Span *st = *(Span **)(self + 0x20);
    if (st != 0) {
        if (*(unsigned char *)(self + 0x29) == 0) {
            if (st->getCurrent() == *(int *)((char *)st + 4)) {
                *(unsigned char *)(self + 0x29) = 1;
                ((Fn86A34Draw *)((void *(*)(void))getCareerManager)())->use(strs + 0x164);
            }
        } else if (*(unsigned char *)(self + 0x2A) == 0) {
            int i, off, flag;
            for (i = 0, off = 0; i < *(int *)(self + 0x44); off += 0x1e, i++) {
                if (getTrailStatusByName((char *)(*(int *)(self + 0x40) + off)) != 0) {
                    *(float *)(self + 0x178) = sFillComplete;
                    flag = 1;
                    goto check_flag;
                }
            }
            {
                float t = *(float *)(self + 0x178) - getFrameDeltaTime();
                float m = sZeroFloat_80564200;
                m = (m > t) ? m : t;
                *(float *)(self + 0x178) = m;
                flag = (*(float *)(self + 0x178) > s_floatEpsilon[0]);
            }
        check_flag:
            if (flag == 0) {
                int idx;
                showActiveWindowGroup(0x1F);
                idx = *(int *)(self + 0x17C);
                if (idx >= 0) {
                    Obj *obj;
                    if (idx >= 0 && idx < ((List *)(base + 0xE0))->size() && ((List *)(base + 0xE0))->items[idx]->sub != 0)
                        selectedEbiEntry = (void *)((List *)(base + 0xE0))->items[idx];
                    else
                        selectedEbiEntry = 0;
                    if (idx >= 0 && idx < ((List *)(base + 0xE0))->size() && ((List *)(base + 0xE0))->items[idx]->sub != 0) {
                        obj = ((List *)(base + 0xE0))->items[idx];
                        if (obj != 0) {
                            char *s; int c; char *d; int a, b; StatKey tmp;
                            s = obj->sub->f3();
                            c = 0x20;
                            d = base + 0x100;
                            while ((*d++ = *s++) != 0) { if (--c <= 0) { d[-1] = 0; break; } }
                            s = obj->sub->f7();
                            c = 0x20;
                            d = base + 0x120;
                            while ((*d++ = *s++) != 0) { if (--c <= 0) { d[-1] = 0; break; } }
                            a = obj->sub->f9();
                            b = obj->sub->f8();
                            initRecordValueInPlace(tmp.buf, getCurrentIdentSlot(), 0x20507, b, a);
                            if (statValueIsSet(tmp.buf) != 0) {
                                getStatCurrentValue(tmp.buf);
                                formatTime(base + 0x140, 0x14, 3);
                            } else {
                                s = (char *)getLocalizedText((int)(strs + 0x7DC));
                                c = 0x14;
                                d = base + 0x140;
                                while ((*d++ = *s++) != 0) { if (--c <= 0) { d[-1] = 0; break; } }
                            }
                            gSelectedRecordId = obj->sub->f8();
                        } else {
                            base[0x120] = 0; base[0x100] = 0; gSelectedRecordId = -1;
                        }
                    } else {
                        base[0x120] = 0; base[0x100] = 0; gSelectedRecordId = -1;
                    }
                } else {
                    int idx2 = *(int *)(self + 0x24);
                    Obj *obj;
                    if (idx2 >= 0 && idx2 < ((List *)(base + 0xE0))->size() && ((List *)(base + 0xE0))->items[idx2]->sub != 0)
                        selectedEbiEntry = (void *)((List *)(base + 0xE0))->items[idx2];
                    else
                        selectedEbiEntry = 0;
                    if (idx2 >= 0 && idx2 < ((List *)(base + 0xE0))->size() && ((List *)(base + 0xE0))->items[idx2]->sub != 0) {
                        obj = ((List *)(base + 0xE0))->items[idx2];
                        if (obj != 0) {
                            char *s; int c; char *d; int a, b; StatKey tmp;
                            s = obj->sub->f3();
                            c = 0x20;
                            d = base + 0x100;
                            while ((*d++ = *s++) != 0) { if (--c <= 0) { d[-1] = 0; break; } }
                            s = obj->sub->f7();
                            c = 0x20;
                            d = base + 0x120;
                            while ((*d++ = *s++) != 0) { if (--c <= 0) { d[-1] = 0; break; } }
                            a = obj->sub->f9();
                            b = obj->sub->f8();
                            initRecordValueInPlace(tmp.buf, getCurrentIdentSlot(), 0x20507, b, a);
                            if (statValueIsSet(tmp.buf) != 0) {
                                getStatCurrentValue(tmp.buf);
                                formatTime(base + 0x140, 0x14, 3);
                            } else {
                                s = (char *)getLocalizedText((int)(strs + 0x7DC));
                                c = 0x14;
                                d = base + 0x140;
                                while ((*d++ = *s++) != 0) { if (--c <= 0) { d[-1] = 0; break; } }
                            }
                            gSelectedRecordId = obj->sub->f8();
                        } else {
                            base[0x120] = 0; base[0x100] = 0; gSelectedRecordId = -1;
                        }
                    } else {
                        base[0x120] = 0; base[0x100] = 0; gSelectedRecordId = -1;
                    }
                }
                *(unsigned char *)(self + 0x2A) = 1;
                if (*(unsigned char *)(self + 0x2B) != 0)
                    ((void (*)(int, int))showCareerRecordPopup)(*(int *)(self + 0x2C), *(int *)(self + 0x30));
                if (*(unsigned char *)(self + 0x34) != 0)
                    showUnlockMessagePopup(*(int *)(self + 0x38));
                if (*(unsigned char *)(self + 0x3C) != 0)
                    requestFade(-1);
            }
        }
        if (selectionMode2Flag != 0) {
            float dt = getFrameDeltaTime();
            Span *p = *(Span **)(self + 0x20);
            int lo = p->getCurrent();
            int hi, i;
            if (lo < *(int *)((char *)p + 4)) {
                p->pos += p->rate * dt;
                hi = p->getCurrent();
                if (p->flag != 0) {
                    for (i = 0; i < getUnlockableCount(); i++) {
                        int *e = (int *)getUnlockableEntry(i);
                        char name[0x14];
                        char text[0xc8];
                        if (lo < e[2] && hi >= e[2]) {
                            if (((int (*)(char *, char *))stricmp)((char *)e[0], (char *)&sCarCategoryNameUpper) == 0) {
                                char *s = (char *)getLocalizedText((int)(strs + 0xB3C));
                                int c = 0x14; char *d = name;
                                while ((*d++ = *s++) != 0) { if (--c <= 0) { d[-1] = 0; break; } }
                                s = (char *)e[1]; c = 0xc8; d = text;
                                while ((*d++ = *s++) != 0) { if (--c <= 0) { d[-1] = 0; break; } }
                            } else if (((int (*)(char *, char *))stricmp)((char *)e[0], sRankCategoryNameUpper) == 0) {
                                char *s = (char *)getLocalizedText((int)(strs + 0xB58));
                                int c = 0x14; char *d = name;
                                while ((*d++ = *s++) != 0) { if (--c <= 0) { d[-1] = 0; break; } }
                                s = (char *)e[1]; c = 0xc8; d = text;
                                while ((*d++ = *s++) != 0) { if (--c <= 0) { d[-1] = 0; break; } }
                            }
                            ((void (*)(char *, char *))showTitleMessagePopup)(name, text);
                        }
                    }
                }
            }
        }
    }
}
#pragma pop
extern float s_floatEpsilon[];
extern float getFrameDeltaTime(void);
extern void requestFade(int);
extern char sRankCategoryNameUpper[];
static inline void fn_80286A34_select(int idx) {
    /* Selects entry `idx` of the EBI list: sets selectedEbiEntry and fills the
     * detail fields (name at +0x100, value string at +0x120, stat time or the
     * localized "none" text at +0x140, id into gSelectedRecordId). */
    char *base = (char *)&gUiMenuState;
    struct Fn80283E28Obj **items = *(struct Fn80283E28Obj ***)(base + 0xE0);
    struct Fn80283E28Obj *obj;
    if (idx >= 0 && idx < ((struct Fn80283E28List *)(base + 0xE0))->count && items[idx]->sub != 0)
        selectedEbiEntry = (void *)items[idx];
    else
        selectedEbiEntry = 0;
    if (idx >= 0 && idx < ((struct Fn80283E28List *)(base + 0xE0))->count && items[idx]->sub != 0) {
        obj = items[idx];
        if (obj != 0) {
            char *s; char *d; int c; int a, b; char tmp[0x20];
            s = obj->sub->vt->v3(obj->sub);
            d = base + 0x100;
            for (c = 0x20;;) { char ch = *s++; *d++ = ch; if (ch == 0) break; if (--c <= 0) { d[-1] = 0; break; } }
            s = obj->sub->vt->v7(obj->sub);
            d = base + 0x120;
            for (c = 0x20;;) { char ch = *s++; *d++ = ch; if (ch == 0) break; if (--c <= 0) { d[-1] = 0; break; } }
            a = obj->sub->vt->v9(obj->sub);
            b = obj->sub->vt->v8(obj->sub);
            initRecordValueInPlace(tmp, getCurrentIdentSlot(), 0x20507, b, a);
            if (statValueIsSet(tmp) != 0) {
                getStatCurrentValue(tmp);
                formatTime(base + 0x140, 0x14, 3);
            } else {
                s = (char *)getLocalizedText((int)sEventPathNoBestText);
                d = base + 0x140;
                for (c = 0x14;;) { char ch = *s++; *d++ = ch; if (ch == 0) break; if (--c <= 0) { d[-1] = 0; break; } }
            }
            gSelectedRecordId = obj->sub->vt->v8(obj->sub);
        } else {
            base[0x120] = 0; base[0x100] = 0; gSelectedRecordId = -1;
        }
    } else {
        base[0x120] = 0; base[0x100] = 0; gSelectedRecordId = -1;
    }
}

typedef struct TallyPanel {
    void **vtable;               /* +0x00 */
    unsigned char _pad04[0x1c];  /* +0x04 */
    void *counterWidget;         /* +0x20 */
    unsigned char _pad24[0x04];  /* +0x24 */
    unsigned char style;         /* +0x28 */
    unsigned char skipped;       /* +0x29 */
    unsigned char flag2A;        /* +0x2a */
    unsigned char _pad2B[0x14d]; /* +0x2b */
    float barValue;              /* +0x178 */
} TallyPanel;

#pragma dont_inline on
/* Starts the score-up tally of the results screen.  When the panel owns a
 * counter widget the widget is zeroed, the panel's style byte is re-read
 * through its vtable, the "scoreup_tally" sound is played through the career/UI
 * manager, window group 0x1F is closed and the bar is filled to 1.0f.  Without a
 * counter widget the tally is marked skipped and the bar is emptied. */
void startScoreUpTally(void *tally) {
    extern float sZeroFloat_80564200; // 0.0f
    extern float sFillComplete; // 1.0f
    extern char sScoreupTallyName[]; // "scoreup_tally"
    extern int hideActiveWindowGroup(int);
    extern void *getCareerManager(void);
    TallyPanel *panel = (TallyPanel *)tally;
    void *counterWidget = panel->counterWidget;
    if (counterWidget != 0) {
        *(float *)((char *)counterWidget + 0x10) = sZeroFloat_80564200;
        panel->skipped = 0;
        panel->flag2A = 0;
#pragma cplusplus on
        panel->style = (unsigned char)((struct Fn87238A *)tally)->v14();
        ((struct Fn87238B *)getCareerManager())->v12(sScoreupTallyName);
#pragma cplusplus reset
        hideActiveWindowGroup(0x1f);
        panel->barValue = sFillComplete;
        return;
    }
    {
        float zero = sZeroFloat_80564200;
        panel->skipped = 1;
        panel->flag2A = 0;
        panel->barValue = zero;
    }
}
#pragma dont_inline reset
extern float sZeroFloat_80564200;
extern float sFillComplete;
extern void* getCareerManager(void);
extern int hideActiveWindowGroup(int);
#pragma cplusplus on
/* Vtable thunk: forwards the black plane's virtual v1() to its sub-object (m_a at +4). */ extern "C" void forwardTBlackPlaneSubV1(void* plane) {
    /* Forward to virtual method v1 of the title black plane's sub-object. */
    ((ebi::title::TBlackPlane*)plane)->m_a->v1();
}
#pragma cplusplus on
/* Forwards the virtual v2() call to the m_a (front-plane) child of the TBlackPlane. */ extern "C" void forwardTBlackPlaneSubV2(void* blackPlane) {
    /* Forward to virtual method v2 of the title black plane's sub-object. */
    ((ebi::title::TBlackPlane*)blackPlane)->m_a->v2();
}
#pragma cplusplus on
/* Forward virtual v3() to this black plane's sub-object (m_a). */ extern "C" void forwardTBlackPlaneSubV3(void* plane) {
    /* Forward the virtual v3() call to the TPlaneSub member (m_a) of this TBlackPlane. */
    ((ebi::title::TBlackPlane*)plane)->m_a->v3();
}
#pragma cplusplus off
#pragma cplusplus on
/* Vtable thunk: forward the black plane's virtual v4() to its front sub-object (m_a). */ extern "C" void forwardTBlackPlaneSubV4(void* plane) {
    /* Forward to virtual method v4 of the title black plane's sub-object. */
    ((ebi::title::TBlackPlane*)plane)->m_a->v4();
}
#pragma cplusplus on
struct Obj8732C {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void *get();
};
#pragma cplusplus on
extern "C" void *fetchCachedByKey(void *cache, int key) {
    /* One-slot cache: returns the cached object when its key (+0xC) matches
     * key, otherwise fetches a new one through the owner's get() at +0x4. */
    class Obj {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
        virtual void *get(int);
    };
    void *cached = *(void **)((char *)cache + 8);
    if (cached == 0) goto miss;
    if (key != *(int *)((char *)cache + 12)) goto miss;
    return cached;
miss:
    Obj *obj = *(Obj **)((char *)cache + 4);
    return obj->get(key);
}
#pragma cplusplus off
/* Empty no-op stub in the title (ebi::title) code; has no effect. */ void noopTitleStub80287360(void) {
    /* Empty no-op stub within the title (ebi::title) code; has no effect. */
}

#pragma cplusplus on
/* Return 1 if every item in `list` passes its virtual readiness check (vtable
 * slot 0x40), or 0 on the first item that returns 0. */
extern "C" int allListItemsReady(void *itemList) {
    /* Return 1 if every item in the list passes its virtual readiness check,
     * or 0 on the first item that returns 0. */
    class ItemList {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual long count();
        virtual void *item(long);
    };
    class ListItem {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13();
        virtual long isReady();
    };
    long itemIndex = 0;
    while (itemIndex < ((ItemList *)itemList)->count()) {
        if (((ListItem *)((ItemList *)itemList)->item(itemIndex))->isReady() == 0)
            return 0;
        itemIndex++;
    }
    return 1;
}
/* Forward virtual v7() to this black plane's sub-object (m_a at +4). */ extern "C" void forwardTBlackPlaneSubV7(void* plane) {
    /* Forward virtual v7() to the title plane's sub-object (m_a at +4). */
    ((ebi::title::TBlackPlane*)plane)->m_a->v7();
}
#pragma cplusplus on
/* Returns nonzero only if every item in the list reports itself valid. */
extern "C" int allListItemsValid(void *list) {
    class List {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual long count();
        virtual void *item(long);
    };
    class Item {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual long valid();
    };
    long index = 0;
    while (index < ((List *)list)->count()) {
        if (((Item *)((List *)list)->item(index))->valid() == 0)
            return 0;
        index++;
    }
    return 1;
}
#pragma cplusplus reset
/* Forward v9() to the sub-object m_a of this black plane. */
/* Vtable thunk: forwards the black plane's virtual v9() to its sub-object (m_a at +4). */ extern "C" void forwardTBlackPlaneSubV9(void* plane) {
    ((ebi::title::TBlackPlane*)plane)->m_a->v9();
}
#pragma cplusplus on
/* Forward virtual v10() to this black plane's sub-object (m_a). */ extern "C" void forwardTBlackPlaneSubV10(void* plane) {
    /* Forward v10() to the sub-object m_a of this black plane. */
    ((ebi::title::TBlackPlane*)plane)->m_a->v10();
}
#pragma cplusplus off
#define M2C_FIELD(expr, T, offset) (*(T)((char *)(expr) + (offset)))
#pragma cplusplus on
struct Fn80280F7CObj {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void *f11();
    virtual char *f12();
};
#pragma cplusplus reset
#pragma cplusplus on
class Fn80280F7CObject {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10();
    virtual void* f11(); virtual const char* f12();
};
#pragma cplusplus reset
#pragma cplusplus on
struct Fn80280A38Obj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual int ready(); virtual char *getName();
};
#pragma cplusplus reset
#pragma cplusplus on
struct V80280A38 {
    virtual int f0(); virtual int f1(); virtual int f2(); virtual int f3();
    virtual int f4(); virtual int f5(); virtual int f6(); virtual int f7();
    virtual int f8(); virtual int f9(); virtual int f10(); virtual int test();
    virtual const char *name();
};
#pragma cplusplus off
#pragma cplusplus on
struct Fn80284760Obj {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5();
 virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
 virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16();
};
#pragma cplusplus reset