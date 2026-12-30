// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

#pragma cplusplus on
    struct State_80162BA8 {
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
        virtual s32 f9();
        virtual s32 f10();
        virtual void f11();
        virtual void f12();
        virtual void f13();
        virtual void f14();
        virtual void f15();
        virtual void f16();
        virtual void f17();
        virtual void f18();
        virtual void f19();
        virtual void f20();
        virtual void f21();
        virtual void f22();
        virtual void f23();
        virtual void f24(s32);
        virtual void f25();
        virtual void f26();
        virtual void f27();
        virtual void f28();
        virtual void f29();
        virtual void f30();
        virtual void f31();
        virtual void f32();
        virtual void f33();
        virtual void f34();
        virtual void f35();
        virtual void f36();
        virtual void f37(s32, s32);
    };

struct Dummy_80161D50 {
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
    virtual int test(const char *, int);
};
#pragma cplusplus off

extern s32 *getRaceStateBlock(void);
extern void setMenuHoldsGameFlag(unsigned char);
extern void *getContestSlotEntry();
extern void *operatorNew(s32, void *);
extern char lbl_8032F5DC[];
extern char lbl_8032F71C[];
extern char lbl_8032F760[];

/* getRaceStateBlock is one of the game's three-instruction
 * address-of stubs (src/game/game_ax_stubs.c): it hands back &lbl_804303E0, the
 * current race's state block.  Its first word is the contest being raced, an
 * index into the global contest table. */
#define current_contest_index (*getRaceStateBlock())
/* lbl_8032F5DC: the parameter-table element "challenge". */
#define challenge_element lbl_8032F5DC
/* lbl_8032F71C / lbl_8032F760: the allocation tag "chalsubtaskmgr" and the
 * vtable of the challenge sub-task manager. */
#define chalsubtaskmgr_tag lbl_8032F71C
#define chalsubtaskmgr_vtable lbl_8032F760

/* One entry of the global contest table (contestEntryTable, stride 0x28, count
 * contestEntryCount); getContestSlotEntry(index) answers with entry `index`. */
struct ContestEntry {
    /* 0x00 */ s32 index;    /* its index in the table */
    /* 0x04 */ s32 eventId;  /* the event the contest belongs to */
    /* 0x08 */ s32 type;     /* contest type; getRaceEventDisplayName turns it into a name */
    /* 0x0C */ s32 unk_0C[5];
    /* 0x20 */ void *table;  /* the contest's parameter table object */
    /* 0x24 */ s32 inUse;    /* the entry holds a contest */
};

#pragma cplusplus on
/* One element of a contest's parameter table; slot 0x08 returns its name. */
struct ContestParamElement {
    virtual const char *getName();
};

/* A contest's parameter table object (ContestEntry+0x20): a table of named
 * elements.  Slot 0x20 reads one as an int, falling back on the default it is
 * handed; slot 0x5C looks one up by name and answers 0 when the table holds no
 * such element; slot 0x60 returns element `index` (or 0 past the end). */
struct ContestParamTable {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual s32 getInt(const void *, s32); virtual void f7();
    virtual void f8(); virtual void f9(); virtual s32 test(const char *, s32); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
    virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual s32 findElement(const void *);
    virtual struct ContestParamElement *getElement(s32);
};
#pragma cplusplus off

extern s32 sTitleAttrKey;
extern s32 sNoAttrDefault;

extern int isDebugModeEnabled(void);
extern void tryShowPopup(int, int);
extern int getDeitySlotCount(void);
extern void copyCameraSourceState(int);
extern void restartPhysicsFade(void);
extern s32 isChallengeTaskActive(void);

#pragma cplusplus on
struct Obj_80164CDC {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4(void *, void *);
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
};
static inline void fn_80164CDC_call(void *arg0) {
    ((Obj_80164CDC *)*(void **)((char *)arg0 + 4))->f4(&sTitleAttrKey, &sNoAttrDefault);
}
#pragma cplusplus off


#pragma cplusplus on
struct Dummy_80163550 {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual s32 f7(); virtual s32 f8();
};

/* One goal of a tutorial level, made from a child of its "tutorial_level"
   node (buildContestEntries): the kind of event that meets it (-1 until the level
   script picks one), how much of that is needed, and whether it is met. */
struct TutorialGoal {
    s32 type;
    s32 target;
    u8 met;
};

/* The tutorial level object (vtable lbl_8032F858, 0x5BC bytes). */
struct TutorialLevel {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6();
    virtual s32 f7();                  // 0x24: goals done / level over
    char pad4[0x570 - 0x4];
    TutorialGoal *goals;               // 0x570: goalCount goals of 0xC bytes
    s32 goalCount;                     // 0x574
    char pad578[0x5AC - 0x578];
    s32 metCount;                      // 0x5AC: goals met so far
};

/* Vehicle type FourCC at +0x10 of the trucks in the car table gCarTable
   ('CAR ', 'PCAR', 'ACAR', 'NCAR', 'TRLR' all appear in the game). */
#define CAR_TAG_PLAYER_CAR 0x50434152 /* 'PCAR' */
#pragma cplusplus off

extern s32 getCurrentIdentSlot(void);
extern void LoadIntOptionValue(s32, s32, s32 *);
extern void buildContestEntries(void);
extern s32 sTutorialLevelName;
extern s32 lbl_8055A0B4;
extern s32 sTutorialLevelValue;
extern s32 gTutorialChallengeCount;
extern u8 lbl_8055E2DC;

extern s32 findTutorialContest(s32);

extern void *sUiManager;
extern int drawEntryText(void);
extern float sFadeHalf;
extern float sCurrentGameTime;
extern float kTipsViewDelay;
extern int isSubTaskChallengeOver(void);
extern unsigned char lbl_8032FCB0[];
extern int gCarTable[];
extern float lbl_80561848;
extern unsigned char sItemRegistry[0x10];
extern int selectedSubtaskIndex;
extern s32 sTitleAttrKey;
extern s32 sNoAttrDefault;
extern u8 gTutorialSkipSound;

#pragma cplusplus on
struct Dummy_801619A8 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
};
#pragma cplusplus off

#pragma cplusplus on
struct Dummy_801638A0 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual s32 f7();
    virtual s32 f8();
    virtual s32 f9();
    virtual s32 f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22(s32);
    virtual void f23();
    virtual void f24(s32);
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35(void *, s32);
    virtual void f36();
    virtual void f37(void *, s32);
};
#pragma cplusplus off

#pragma cplusplus on
struct Dummy_80163F7C {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual const char *f6(const char *, const char *);
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual s32 f12(const char *, s32);
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual s32 f23(const char *, ...);
};
struct Dummy_80163F7C_VT1 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual const char *f4(const char *, const char *);
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual s32 f10(const char *, s32);
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual s32 f21(const char *);
    virtual void f22();
    virtual void f23();
};
struct Dummy_80163F7C_VT3 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual const char *f4(const char *, const char *);
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual s32 f10(const char *, s32);
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual s32 f21(const char *, s32, void *);
    virtual void f22();
    virtual void f23();
};
extern "C" {
static inline s32 fn_80163F7C_method_flag(void *obj, const char *key, s32 value) {
    return ((Dummy_80163F7C_VT1 *)obj)->f10(key, value);
}
static inline const char *fn_80163F7C_method_string(void *obj, const char *key, const char *fallback) {
    return ((Dummy_80163F7C_VT1 *)obj)->f4(key, fallback);
}
static inline s32 fn_80163F7C_method_has(void *obj, const char *key) {
    return ((Dummy_80163F7C_VT1 *)obj)->f21(key);
}
static inline s32 fn_80163F7C_method_read(void *obj, const char *key, s32 index, void *data) {
    return ((Dummy_80163F7C_VT3 *)obj)->f21(key, index, data);
}
}
#pragma cplusplus off

extern s32 sCurrentContestEntry;
extern unsigned char lbl_8032F858[];
extern int sValueScreen;
extern int lbl_8055A0F8;
extern int lbl_8055A100;
extern f32 lbl_80561860;
extern s32 getLocalizedText(void *);
extern int sTextureBarTop;
extern int sTextureBarBot;
extern int sTextureTutPass;
extern int sTextureTutFail;
extern int sTextureTutTimer;
extern int sUiArtSet;
extern unsigned char sUiNamePool[];

// Names inside the UI string pool at sUiNamePool, as offsets into it.  The
// HUD manager (sUiManager) looks elements up by name; getLocalizedText() looks a
// message up in the game's message table by its "Group:NAME" key.
#define UI_RESULTS_ART   0x4C8 // "results_art":  banner graphic
#define UI_RESULTS_TITLE 0x4D4 // "results1":     banner title text element
#define UI_RESULTS_BODY  0x57C // "results2":     banner body text element
#define UI_CONTINUE      0x110 // "continue":     "press on" prompt
// Popup widget names used by drawPopupFrameAndMessage (inferred from usage;
// the pool strings past the first NUL could not be dumped directly).
#define UI_POPUP_BACK    0xC8  // popup back frame panel (translucent)
#define UI_POPUP_ARTSET  0xD4  // popup frame art set name
#define UI_POPUP_FRONT   0xE4  // popup front frame panel (opaque)
#define UI_POPUP_MESSAGE 0xF0  // popup message text element
#define UI_POPUP_TITLE   0xFC  // popup title text element
#define MSG_PASSED_HEAD  0x4E0 // "Tutorial:PASSED_HEAD"
#define MSG_PASSED_BODY  0x4F8 // "Tutorial:PASSED_BODY"
#define MSG_FAILED_HEAD  0x510 // "Tutorial:FAILED_HEAD"
#define MSG_FAILED_STUNT 0x528 // "Tutorial:FAILED_BODY_STUNT"
#define MSG_FAILED_CRASH 0x544 // "Tutorial:FAILED_BODY_CRASH"
#define MSG_FAILED_TIME  0x560 // "Tutorial:FAILED_BODY_TIME"
// How the tutorial was lost, in the HUD object's word at +8.
#define FAIL_REASON_STUNT 4
#define FAIL_REASON_CRASH 2
extern void *createSaveObject(void *);
extern void *RegisterTextureByName(void *, int);
extern void *ArtSetGet(void *);
/* Static destructor for the global inline-buffer object: zeroes its data/count/capacity header, then operator-deletes it when shouldDelete > 0. */ void* destroyGlobalBufferObject(void* obj, s32 shouldDelete) {
    /* Destroy a small struct by clearing its three fields and optionally freeing it. */
    if (obj != 0) {
        if (obj != 0) {
            *(s32 *)obj = 0;
            *((s32 *)obj + 1) = 0;
            *((s32 *)obj + 2) = 0;
        }
        if (shouldDelete > 0)
            fn_80128668(obj);
    }
    return obj;
}

#pragma push
#pragma dont_inline on
/* Number of challenge levels unlocked so far: the goal count at which the
 * current challenge step ends (sTutorialLevelValue) minus the number of
 * challenge levels in the contests before this one
 * (gTutorialChallengeCount).  With no challenge active the base is -1, so
 * every level is unlocked.  The challenge level-select menu uses this as its
 * highest selectable entry. */
s32 getUnlockedChallengeLevelCount(void) {
    return sTutorialLevelValue - gTutorialChallengeCount;
}
#pragma pop

#pragma push
#pragma cplusplus on
#pragma processor 750
#pragma ppc_psq_save off
#pragma use_lmw_stmw off
extern "C" char lbl_8032F790[];
extern "C" void addBonusListener(void *);
extern "C" s32 getBonusCategoryIndex(s32);
static inline void fn_80160CF4_clear(void *p) {
    (void)p;
}
extern "C" int stricmp(const char *, const char *);
extern "C" char lbl_8055A0D4;
extern "C" f32 lbl_8056183C;
extern "C" char lbl_8055A0C4;
extern "C" char lbl_8055A0CC;
extern "C" f32 lbl_80561838;
extern "C" f32 lbl_80561840;
extern "C" char lbl_8032F8D0[];
extern "C" char lbl_8032F7F0[];
extern "C" char *lbl_802F94A8[];
extern void *memset(void *, s32, u32);
extern void *memset(void *, int, unsigned int);
extern "C" void buildContestEntries(void) {
    struct Node {
        virtual const char *name();
        virtual void f1(); virtual void f2();
        virtual const char *attr(const char *);
        virtual void f4(); virtual s32 attrInt(const char *);
        virtual void f6(); virtual void f7();
        virtual f32 attrF(const char *, f32);
        virtual void f9(); virtual s32 attrB(const char *, s32);
        virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
        virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18();
        virtual void f19(); virtual void f20(); virtual void f21();
        virtual Node *child(s32);
    };
    struct Root { s32 pad[8]; Node *node; };
    struct Base1 { virtual void b1(); u8 pad[0x56C - 4]; };
    struct Base2 { virtual void b2(); };
    struct Derived : Base1, Base2 {};
    char *text;
    Root *root;
    char *o;
    char *o2;
    Node *c;
    s32 i;
    s32 j;
    const char *a;
    s32 *ent;
    const char * const *p;
    const char *kind;
    s32 idx;
    Node *n;
    f32 f31;
    void *obj;
    s32 lst;
    text = (char *)sUiNamePool;
    root = (Root *)getContestSlotEntry(*getRaceStateBlock());
    sCurrentContestEntry = 0;
    obj = operatorNew(0xC, text + 0x48);
    if (obj != 0) *(s32 *)obj = (s32)lbl_8032F790;
    idx = 0;
    {
        s32 *arr = *(s32 **)sItemRegistry;
        lst = *(s32 *)(sItemRegistry + 4);
        *(s32 *)(sItemRegistry + 4) = lst + 1;
        arr[lst] = (s32)obj;
    }
    n = root->node->child(idx++);
    f31 = lbl_8056183C;
    for (; n != 0; n = root->node->child(idx++)) {
        if (stricmp(n->name(), text + 0x54) != 0) continue;
        kind = n->attr((const char *)&lbl_8055A0C4);
        if (stricmp(kind, (const char *)&lbl_8055A0CC) == 0) {
            o = (char *)operatorNew(0x5BC, text + 0x60);
            if (o != 0) {
                s32 cnt, diff, nn, mm, check, flag, hi;
                u32 start, end;
                s32 valid;
                *(s32 *)(o + 0x34) = (s32)(o + 0x40);
                *(s32 *)(o + 0x3C) = 8;
                *(s32 *)(o + 0x38) = 0;
                start = (u32)o + 0x134; end = (u32)o + 0x56C; valid = start < end;
                *(s32 *)(o + 4) = (s32)n;
                *(s32 *)o = (s32)lbl_8032F8D0;
                *(s32 *)(o + 0xE0) = (s32)(o + 0xEC);
                *(s32 *)(o + 0xE8) = 0x10;
                *(s32 *)(o + 0xE4) = 0;
                if (valid) {
                    diff = (s32)(end - start); i = (diff + 0x47); nn = i / 72; mm = nn + 1;
                    if (mm > 8) {
                        check = 0;
                        if (start <= end) {
                            flag = 1;
                            if ((diff & (s32)0x80000000) == 0 && ((diff + 0x47) & (s32)0x80000000) != 0) flag = 0;
                            if (flag != 0) check = 1;
                        }
                        if (check != 0) {
                            hi = nn & (s32)0x80000000;
                            if (hi == 0 && hi != (mm & (s32)0x80000000)) {
                                fn_80160CF4_clear(o + 0x134);
                            }
                        }
                    }
                }
                *(s32 *)(o + 0x80) = 0;
                *(f32 *)(o + 0x84) = n->attrF(text + 0x70, lbl_80561838);
                *(f32 *)(o + 0xCC) = f31;
                *(s32 *)o = (s32)lbl_8032F858;
                *(s32 *)(o + 0x56C) = (s32)(lbl_8032F858 + 0x68);
                *(s32 *)(o + 0x570) = (s32)(o + 0x57C);
                *(s32 *)(o + 0x578) = 4;
                *(s32 *)(o + 0x574) = 0;
                *(u8 *)(o + 0x5B0) = (u8)n->attrB(text + 0x7C, 0);
                i = 0;
                c = n->child(i);
                while (c != 0) {
                    if (stricmp(c->name(), (const char *)&lbl_8055A0CC) == 0) {
                        const char *names[4] = { "nice_landing", "turbo_jump", "pow_item", "morph_trigger" };
                        ent = (s32 *)(*(s32 *)(o + 0x570) + (*(s32 *)(o + 0x574))++ * 0xC);
                        a = c->attr((const char *)&lbl_8055A0C4);
                        ent[0] = -1;
                        for (j = 0, p = names; j < 4; j++, p++) if (stricmp(a, *p) == 0) ent[0] = j + 0x10;
                        if (ent[0] == -1) ent[0] = getBonusCategoryIndex((s32)a);
                        ent[1] = c->attrInt((const char *)&lbl_8055A0D4);
                    }
                    i++;
                    c = n->child(i);
                }
                *(f32 *)(o + 0x5B8) = n->attrF(text + 0x88, lbl_80561840);
                addBonusListener((Base2 *)(Derived *)o);
            }
            lst = *(s32 *)(sItemRegistry + 4);
            *(s32 *)(sItemRegistry + 4) = lst + 1;
            *(s32 *)(*(s32 *)sItemRegistry + lst * 4) = (s32)o;
        } else if (stricmp(kind, text + 0x98) == 0) {
            o2 = (char *)operatorNew(0x578, text + 0xA4);
            if (o2 != 0) {
                s32 diff, nn, mm, check, flag, hi;
                u32 start, end;
                s32 valid;
                *(s32 *)(o2 + 0x34) = (s32)(o2 + 0x40);
                *(s32 *)(o2 + 0x3C) = 8;
                *(s32 *)(o2 + 0x38) = 0;
                start = (u32)o2 + 0x134; end = (u32)o2 + 0x56C; valid = start < end;
                *(s32 *)(o2 + 4) = (s32)n;
                *(s32 *)o2 = (s32)lbl_8032F8D0;
                *(s32 *)(o2 + 0xE0) = (s32)(o2 + 0xEC);
                *(s32 *)(o2 + 0xE8) = 0x10;
                *(s32 *)(o2 + 0xE4) = 0;
                if (valid) {
                    diff = (s32)(end - start); nn = (diff + 0x47) / 72; mm = nn + 1;
                    if (mm > 8) {
                        check = 0;
                        if (start <= end) {
                            flag = 1;
                            if ((diff & (s32)0x80000000) == 0 && ((diff + 0x47) & (s32)0x80000000) != 0) flag = 0;
                            if (flag != 0) check = 1;
                        }
                        if (check != 0) {
                            hi = nn & (s32)0x80000000;
                            if (hi == 0 && hi != (mm & (s32)0x80000000)) {
                                fn_80160CF4_clear(o2 + 0x134);
                            }
                        }
                    }
                }
                *(s32 *)(o2 + 0x80) = 0;
                *(f32 *)(o2 + 0x84) = n->attrF(text + 0x70, lbl_80561838);
                *(f32 *)(o2 + 0xCC) = f31;
                *(s32 *)o2 = (s32)lbl_8032F7F0;
                *(s32 *)(o2 + 0x570) = 0;
                for (i = 0; (c = n->child(i)) != 0; i++) {
                    if (stricmp(c->name(), (const char *)&lbl_8055A0CC) == 0) *(s32 *)(o2 + 0x570) = c->attrInt(text + 0xB8);
                }
            }
            lst = *(s32 *)(sItemRegistry + 4);
            *(s32 *)(sItemRegistry + 4) = lst + 1;
            *(s32 *)(*(s32 *)sItemRegistry + lst * 4) = (s32)o2;
#pragma dont_inline on
        }
    }
}

#pragma pop

void *destroyGateChallengeAndFree(void *challenge, s32 deleteFlag) {
    /* Deleting destructor of a gate-challenge object: tear down the two embedded
       entry lists (three words each, at +0xE0 and +0x34), then free the object
       through the game's operator delete when deleteFlag is positive.  The
       repeated nesting is what the compiler's inline empty sub-destructors left. */
    if (challenge != 0) {
        if ((u32)challenge + 0xE0 != 0) {
            if ((u32)challenge + 0xE0 != 0) {
                ((s32 *)challenge)[56] = 0;
                ((s32 *)challenge)[57] = 0;
                ((s32 *)challenge)[58] = 0;
            }
        }
        if (challenge != 0) {
            if ((u32)challenge + 0x34 != 0) {
                if ((u32)challenge + 0x34 != 0) {
                    ((s32 *)challenge)[13] = 0;
                    ((s32 *)challenge)[14] = 0;
                    ((s32 *)challenge)[15] = 0;
                }
            }
        }
        if (deleteFlag > 0) fn_80128668(challenge);
    }
    return challenge;
}

/* Clear three dwords at +0x34..+0x3C when present, optionally freeing the object. */
/* Clear the three-word entry list embedded at +0x34 of a gate-challenge object, then free the object through operator delete when deleteFlag is positive; returns the object. */ #define freeCppObject fn_80128668 /* the game's operator delete: MemFreeRing(obj, 3) */
void *clearGateChallengeEntryList(void *challenge, s32 deleteFlag) {
    if (challenge != 0) {
        if ((u32)challenge + 0x34 != 0) {
            if ((u32)challenge + 0x34 != 0) {
                ((s32 *)challenge)[13] = 0;
                ((s32 *)challenge)[14] = 0;
                ((s32 *)challenge)[15] = 0;
            }
        }
        if (deleteFlag > 0) {
            freeCppObject(challenge);
        }
    }
    return challenge;
}
#undef freeCppObject

/* Deleting destructor of a challenge-system object with no data members: when the object is non-null and deleteFlag is positive it hands it to the game's operator delete (fn_80128668, MemFreeRing id 3), then returns the object. */ s32 destroyChallengeObjectOnDelete(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

#pragma dont_inline on
/* Handles system event 3 for an active challenge task: clears the selected subtask index (selectedSubtaskIndex) and restarts the physics fade via restartPhysicsFade, returning 1 if handled. */
s32 handleChallengeSystemEvent(s32 eventId) {
    if (isChallengeTaskActive() != 0) {
        switch (eventId) {
        case 3:
            selectedSubtaskIndex = 0;
            restartPhysicsFade();
            return 1;
        }
    }
    return 0;
}
#pragma dont_inline reset

extern int strFormatS;
extern f32 sPopupWrapMargin;
extern void drawUiFrameArtSet(void *, s32, s32);
extern void gameToScreenPosition(f32 *, f32 *, s32, f32, f32);
extern void drawWordWrappedText(s32, s32, s32 *, s32, f32, f32, f32, f32, ...);
extern void setUiText(void *, const char *, ...);
#pragma scheduling 603
#pragma cplusplus on
/* Popup draw callback (registered with pushPopup): draws the popup's two frame
 * panels from the popup art set, draws the body message word-wrapped inside the
 * back panel's width, sets the formatted title text, then draws the "continue"
 * prompt.  titleMessageId is the title's message id, bodyMessageId the body's,
 * popupEntry the popup's data argument from pushPopup (not used while drawing). */
extern "C" void drawPopupFrameAndMessage(s32 titleMessageId, s32 bodyMessageId, s32 popupEntry) {
    // HUD manager vtable (object: sUiManager, created with the "hud" save object
    // name).  f0/f2 are unused slots; find() returns a named text element (its
    // +4/+8 position, +0xC justification mode, +0x10 scale, +0x14/+0x18 string),
    // lookup() a named frame panel (+0x10 width), create() instantiates a named
    // art-set resource.
    struct UiManager {
        virtual void f0();
        virtual void *find(const char *);
        virtual void f2();
        virtual void *lookup(const char *);
        virtual s32 create(const char *);
    };
    u8 *uiNames = sUiNamePool;
    f32 screenX;
    f32 screenY;
    void *backPanel;
    void *frontPanel;
    register void *messageElement;

    if (sUiManager != 0) {
        backPanel = ((UiManager *)sUiManager)->lookup((const char *)uiNames + UI_POPUP_BACK);
        if (backPanel != 0) {
            drawUiFrameArtSet(backPanel, 0x96FFFFFF,
                (s32)((UiManager *)sUiManager)->create((const char *)uiNames + UI_POPUP_ARTSET));
        }
        frontPanel = ((UiManager *)sUiManager)->lookup((const char *)uiNames + UI_POPUP_FRONT);
        if (frontPanel != 0) {
            drawUiFrameArtSet(frontPanel, -1,
                (s32)((UiManager *)sUiManager)->create((const char *)uiNames + UI_POPUP_ARTSET));
        }
        messageElement = ((UiManager *)sUiManager)->find((const char *)uiNames + UI_POPUP_MESSAGE);
        ((void (*)(f32 *, f32 *, f32, f32, s32))gameToScreenPosition)(
            &screenX,
            &screenY,
            *(f32 *)((u8 *)messageElement + 4),
            *(f32 *)((u8 *)messageElement + 8),
            *(s32 *)((u8 *)messageElement + 0xC));
        f32 panelWidth = *(f32 *)((u8 *)backPanel + 0x10);
        f32 textScale = *(f32 *)((u8 *)messageElement + 0x10);
        f32 wrapWidth = panelWidth - sPopupWrapMargin;
        drawWordWrappedText(*(s32 *)((u8 *)messageElement + 0x18),
            *(s32 *)((u8 *)messageElement + 0x14), (s32 *)&strFormatS, bodyMessageId,
            textScale, screenX, screenY, wrapWidth);
        setUiText(sUiManager, (const char *)uiNames + UI_POPUP_TITLE,
            &strFormatS, titleMessageId);
        ((UiManager *)sUiManager)->find((const char *)uiNames + UI_CONTINUE);
        drawEntryText();
    }
}
#pragma cplusplus off
#pragma scheduling on

/* Sum the "challenge" element counts of every contest whose tutorial id is in [0, tutorialIdLimit); used for gTutorialChallengeCount in startTutorialChallenge. */
s32 sumChallengeElements(s32 tutorialIdLimit) {
    s32 total = 0;
    s32 tutorialId = 0;
    goto test;
body:
    findTutorialContest(tutorialId);
    total = total + countChallengeElements();
    tutorialId = tutorialId + 1;
test:
    if (tutorialId < tutorialIdLimit) goto body;
    return total;
}

void initContestEntryList(void) {
    /* Build the contest entry list for the current ident: load an option
       value, append entries via buildContestEntries, cache the first entry
       and selection state, then run slot1() on every registered entry. */
    s32 byteOffset;
    s32 index;
    s32 identSlot;
    void *entry;
    identSlot = getCurrentIdentSlot();
    sTutorialLevelValue = 1;
    LoadIntOptionValue(identSlot + 0xC, sTutorialLevelName, &sTutorialLevelValue);
    lbl_8055E2DC = 0;
    lbl_8055A0B4 = sTutorialLevelValue;
    gTutorialSkipSound = 0;
    buildContestEntries();
    if (*(s32 *)(sItemRegistry + 4) > 1) {
        selectedSubtaskIndex = 0;
        sCurrentContestEntry = **(s32 **)sItemRegistry;
    } else {
        sCurrentContestEntry = 0;
        selectedSubtaskIndex = -1;
    }
    index = 0;
    byteOffset = 0;
    while (index < *(s32 *)(sItemRegistry + 4)) {
        entry = *(void **)(*(s32 *)sItemRegistry + byteOffset);
#pragma cplusplus on
        struct Interface {
            virtual void slot0();
            virtual void slot1();
            virtual void slot2();
            virtual void slot3();
        };
        ((struct Interface *)entry)->slot1();
#pragma cplusplus reset
        byteOffset += 4;
        index++;
    }
}

extern int setIntOption(int, int, int);
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void clearContestEntries(void) {
    /* Save the tutorial-level option for the current ident, run() every entry of
       the global contest-entry list (sItemRegistry), reset each entry, then empty
       the list and clear the current selection. */
    register s32 *itemCount;
    register s32 itemOffset;
    register s32 index;
    void *item;
#pragma cplusplus on
    /* One entry of the global contest-entry list; slot 0x08 runs it. */
    struct ContestEntryItem {
        virtual void f0();
        virtual void f1();
        virtual void run();
    };
    /* The same entry seen as resettable; slot 0x00 resets it (1 = hard). */
    struct ResettableEntry {
        virtual void reset(int);
    };
#pragma cplusplus off

    setIntOption(getCurrentIdentSlot() + 0xC, sTutorialLevelName, sTutorialLevelValue);
    itemCount = (s32 *)((u8 *)sItemRegistry + 4);
    index = 0;
    itemOffset = 0;
    goto test_loop;
loop:
    item = *(void **)((u8 *)*(void **)sItemRegistry + itemOffset);
#pragma cplusplus on
    ((ContestEntryItem *)item)->run();
#pragma cplusplus off
    item = *(void **)((u8 *)*(void **)sItemRegistry + itemOffset);
    if (item != 0) {
#pragma cplusplus on
        ((ResettableEntry *)item)->reset(1);
#pragma cplusplus off
    }
    itemOffset += 4;
    index += 1;
test_loop:
    if (index < *itemCount) {
        goto loop;
    }
    *itemCount = 0;
    sCurrentContestEntry = 0;
}

#pragma cplusplus on
extern "C" void releaseTextureRef(int);
extern "C" void releaseArtSet(int);
#pragma scheduling invalid_target
/* Loads global resource handles from named configuration entries, then calls setup() on each item in the global item list. */
/* Creates the two UI screens, registers the UI textures and art set, then calls setup() on every registered item. */ extern "C" void setupUiResources(void) {
    class Item {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void setup();
    };
    s32 itemOffset;
    s32 itemIndex;
    s32 *itemCount;
    void *item;

    sUiManager = createSaveObject(sUiNamePool + 0x11C);
    sValueScreen = (int)createSaveObject(sUiNamePool + 0x12C);
    sTextureBarTop = (int)RegisterTextureByName(sUiNamePool + 0x138, 0);
    sTextureBarBot = (int)RegisterTextureByName(sUiNamePool + 0x148, 0);
    sTextureTutPass = (int)RegisterTextureByName(sUiNamePool + 0x158, 0);
    sTextureTutFail = (int)RegisterTextureByName(sUiNamePool + 0x168, 0);
    sTextureTutTimer = (int)RegisterTextureByName(sUiNamePool + 0x178, 0);
    sUiArtSet = (int)ArtSetGet(sUiNamePool + 0x188);

    itemCount = (s32 *)(sItemRegistry + 4);
    itemIndex = 0;
    itemOffset = 0;
    while (itemIndex < *itemCount) {
        item = *(void **)(*(s32 *)sItemRegistry + itemOffset);
        ((Item *)item)->setup();
        itemOffset += 4;
        itemIndex++;
    }
}

#pragma cplusplus on
#pragma scheduling invalid_target
extern "C" void teardownUiResources(void) {
    /* Teardown counterpart to setupUiResources: release the registered UI
     * textures and art set, destroy the two UI screen objects, then call
     * teardown() on every item of the global item list (sItemRegistry holds the
     * item pointer array at +0 and its count at +4). */
    class UiScreen {
    public:
        virtual void destroy(s32 shouldFree);
    };
    class UiItem {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void setup();
        virtual void teardown();
    };
    s32 offset;
    s32 index;
    s32 *count;
    void *item;

    releaseTextureRef(sTextureBarTop);
    releaseTextureRef(sTextureBarBot);
    releaseTextureRef(sTextureTutPass);
    releaseTextureRef(sTextureTutFail);
    releaseTextureRef(sTextureTutTimer);
    releaseArtSet(sUiArtSet);

    if (sUiManager != 0 && sUiManager != 0) {
        ((UiScreen *)sUiManager)->destroy(1);
    }
    if (sValueScreen != 0 && sValueScreen != 0) {
        ((UiScreen *)sValueScreen)->destroy(1);
    }

    count = (s32 *)(sItemRegistry + 4);
    index = 0;
    offset = 0;
    while (index < *count) {
        item = *(void **)(*(s32 *)sItemRegistry + offset);
        ((UiItem *)item)->teardown();
        offset += 4;
        index++;
    }
}

#pragma scheduling on
#pragma cplusplus reset
extern s32 sTutorialLevelName;
extern s32 sTutorialLevelValue;
#pragma cplusplus on
/* Pick the contest entry at the selected menu index (if in range) into sCurrentContestEntry, run its virtual update (slot 0x18), and clear the entry-active flag. */ extern "C" void updateSelectedContestEntry(void) {
    // Select entry by index from the global list, call its virtual update (vfunc6), then clear active flag.
    #define SELECTED_INDEX selectedSubtaskIndex
    #define ENTRY_LIST_PTR *((char **)sItemRegistry)
    #define ENTRY_LIST_COUNT *(s32 *)(sItemRegistry + 4)
    #define CURRENT_ENTRY sCurrentContestEntry
    #define ACTIVE_FLAG gTutorialSkipSound

    s32 index = SELECTED_INDEX;
    if (index >= 0 && index < ENTRY_LIST_COUNT) {
        CURRENT_ENTRY = *(s32 *)(ENTRY_LIST_PTR + index * 4);
    }
    if (CURRENT_ENTRY != 0) {
        ((Dummy_801619A8 *)CURRENT_ENTRY)->f6();
    }
    ACTIVE_FLAG = 0;

    #undef SELECTED_INDEX
    #undef ENTRY_LIST_PTR
    #undef ENTRY_LIST_COUNT
    #undef CURRENT_ENTRY
    #undef ACTIVE_FLAG
}
#pragma cplusplus on
/* Advance the active challenge sub-task one step via virtual slot 0x1C; no-op when none is active. */ extern "C" void advanceContestSubTask(void) {
    /* Advance the active challenge sub-task (the level-select menu or a
     * StuntChallenge tutorial screen held in sCurrentContestEntry) one step via virtual
     * slot 0x1C; does nothing when no sub-task is active. */
    struct ChallengeSubTask {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void update();
    };
    ChallengeSubTask *subTask = (ChallengeSubTask *)sCurrentContestEntry;
    if (subTask != 0) {
        subTask->update();
    }
}
#pragma cplusplus on
/* Forward (action, index, value) to the active contest entry's virtual dispatch at vtable+0x40; no-op when none is active. */ extern "C" void dispatchChallengeSubTask(s32 action, s32 index, s32 value) {
    /* Forwards three arguments to the active challenge sub-task's virtual dispatch at vtable+0x40; does nothing if none is active. */
    struct ChallengeSubTask {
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
        virtual void dispatch(s32, s32, s32);
    };
    ChallengeSubTask *subTask = (ChallengeSubTask *)sCurrentContestEntry;
    if (subTask != 0) {
        subTask->dispatch(action, index, value);
    }
}
#pragma cplusplus on
/* Draw the screen the challenge sub-task manager is showing.  Its current
 * sub-task (sCurrentContestEntry: the level-select menu at index 0 of the list at
 * sItemRegistry, or one of the "StuntChallenge" tutorial screens made from that
 * configuration's "challenge" nodes) says with slot 0x24 whether its challenge
 * is over and its "finish_delay" has run out; the manager then draws the
 * results view (slot 0x48) instead of the running one (slot 0x44).  What the
 * draw method returns comes back; with no current sub-task nothing is drawn
 * and 0 comes back. */
/* Draw the current contest sub-task: results view if its challenge is over, else the running view; returns the draw result, 0 with none. */ extern "C" s32 drawCurrentContestSubTask(void) {
    /* A sub-task of the manager.  The level-select menu (vtable lbl_8032F790)
     * and a tutorial screen (vtable lbl_8032F858) share this layout.  MWCC puts
     * two empty words (offset-to-top and type info, both null with RTTI off) in
     * front of the method table, so the first method declared here is the one
     * at vtable+0x08 -- the destructor destroyStuntChallengeScreen. */
    struct ChallengeSubTask {
        virtual void m08();
        virtual void m0C();
        virtual void m10();
        virtual void m14();
        virtual void m18();
        virtual void m1C();
        virtual void m20();  /* resetTutorialLevel: reset */
        virtual s32 isOver();  /* isChallengeOver: over, and its finish delay past */
        virtual void m28();
        virtual void m2C();
        virtual void m30();
        virtual void m34();
        virtual void m38();
        virtual void m3C();
        virtual void m40();  /* handleChallengeAction: dispatch(action, index, ...) */
        virtual s32 draw(s32);  /* the running view: timer / level list */
        virtual s32 drawResults(s32);  /* the results banner; the menu draws nothing */
    };
#define current_subtask sCurrentContestEntry
    if (current_subtask != 0) {
        if (((ChallengeSubTask *)current_subtask)->isOver() != 0) {
            return ((ChallengeSubTask *)current_subtask)->drawResults(0);
        }
        return ((ChallengeSubTask *)current_subtask)->draw(0);
    }
#undef current_subtask
    return 0;
}
/* During the world-geometry draw pass, call virtual slot 0x4C (no args) on the active challenge sub-task, if any. */ extern "C" void drawChallengeSubtasks(void) {
    /* Call virtual slot 0x4C on the active challenge sub-task (sCurrentContestEntry), if any,
       as part of the challenge subsystem's shutdown; the slot takes no arguments. */
    struct ChallengeSubTask {
        virtual void v0(); virtual void v1(); virtual void v2();
        virtual void v3(); virtual void v4(); virtual void v5();
        virtual void v6(); virtual void v7(); virtual void v8();
        virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14();
        virtual void v15(); virtual void v16(); virtual void call();
    };
    ChallengeSubTask *subTask = (ChallengeSubTask *)sCurrentContestEntry;
    if (subTask != 0) {
        subTask->call();
    }
}
#pragma cplusplus on
extern "C" int playNextDashSound(void);
#pragma cplusplus on
#pragma scheduling invalid_target
/* If the current subtask exists and reports completion (f10), clear the active flag
   (triggering playNextDashSound once on the transition) and report that it is done. */
extern "C" s32 checkContestSubTaskFinished(void) {
    /* If the active challenge sub-task exists and reports completion (virtual slot
       0x30), play the next dash sound once (while flag gTutorialSkipSound is clear),
       clear that flag and report it is done; otherwise report 0. */
    struct ChallengeSubTask {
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
        virtual s32 isFinished();  /* vtable slot 0x30: challenge complete */
    };
    if (sCurrentContestEntry != 0 &&
        ((ChallengeSubTask *)sCurrentContestEntry)->isFinished() != 0) {
        if (gTutorialSkipSound == 0) {
            playNextDashSound();
        }
        gTutorialSkipSound = 0;
        return 1;
    }
    return 0;
}
#pragma scheduling on
#pragma cplusplus reset
/* Return the active challenge sub-task's float value (vtable slot 0x34), or 0.0 when no sub-task is active. */ extern "C" f32 getChallengeGreenFlagDelay(void) {
    /* Return the active challenge sub-task's float value (vtable slot 0x34), or 0.0 when none is active. */
    struct ChallengeSubTask {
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
        virtual f32 getValue();
    };
    ChallengeSubTask *subTask = (ChallengeSubTask *)sCurrentContestEntry;
    if (subTask != 0) {
        return subTask->getValue();
    }
    return lbl_80561848;
}
#pragma cplusplus on
/* Ask the active challenge sub-task for the value at vtable slot 0x2c (zero means clear/idle); default to 0 when none is active. */ extern "C" s32 isChallengeSubTaskClear(void) {
    /* Ask the active challenge sub-task for the value at vtable slot 0x2c (zero means clear/idle); default to 0 when none is active. */
    struct ChallengeSubTask {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual s32 v9();
    };
    ChallengeSubTask *subTask = (ChallengeSubTask *)sCurrentContestEntry;
    if (subTask != 0) {
        return subTask->v9();
    }
    return 0;
}

#pragma cplusplus on
/* Return whether the active challenge sub-task reports its challenge over (its
 * finish delay elapsed), via virtual slot 0x24; 0 when no sub-task is active. */
/* Return whether the active challenge sub-task reports its challenge over (its finish delay elapsed), via virtual slot 0x24; 0 when no sub-task is active. */ extern "C" int isSubTaskChallengeOver(void) {
    struct ChallengeSubTask {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual int isOver();
    };
    ChallengeSubTask *subTask = (ChallengeSubTask *)sCurrentContestEntry;
    if (subTask != 0) {
        return subTask->isOver();
    }
    return 0;
}
#pragma cplusplus on
#define ChallengeSubTask_Call queryContestEntryHandle /* forward a request to the active challenge sub-task */
extern "C" s32 queryContestEntryHandle(s32 placement, s32 slot, s32 startType) {
    /* Forward three arguments to the active challenge sub-task's virtual at vtable+0x3C and return
       its result (non-zero means the sub-task handled/blocked the request); 0 if none is active. */
    struct ChallengeSubTask {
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
        virtual s32 handle(s32, s32, s32);
    };
    ChallengeSubTask *subTask = (ChallengeSubTask *)sCurrentContestEntry;
    if (subTask != 0) {
        return subTask->handle(placement, slot, startType);
    }
    return 0;
}
#pragma cplusplus off
void updateContestSubTaskTipsCamera(void) {
    /* Call virtual slot 0x58 -- the per-frame tips-camera update -- on the active
       challenge sub-task (sCurrentContestEntry), if any: updateTipsCamera on the
       tutorial screen, startTipsOverlayCamera on the level-select menu; a no-op
       when no sub-task is active. */
    void *subTask = (void *)sCurrentContestEntry;
    if (subTask != 0) {
#pragma cplusplus on
        struct ChallengeSubTask {
            virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
            virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
            virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
            virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
            virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
            virtual void tipsCamera();  /* slot 0x58: updateTipsCamera / startTipsOverlayCamera */
        };
        ((struct ChallengeSubTask *)subTask)->tipsCamera();
#pragma cplusplus reset
    }
}

/* Returns nonzero while a challenge sub-task is active (sCurrentContestEntry non-null). */ s32 isChallengeTaskActive(void) {
    // Nonzero while a challenge sub-task is active; sCurrentContestEntry holds its pointer.
    return sCurrentContestEntry != 0;
}

#pragma cplusplus on
/* Return whether the challenge sub-task still runs (virtual slot 0x50); 1 when no sub-task is active. */ extern "C" s32 isChallengeRunning(void) {
    /* Ask the active challenge sub-task for the value at vtable slot 0x50; default to 1 when none is active. */
    struct ChallengeSubTask {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual s32 v18();
    };
    ChallengeSubTask *subTask = (ChallengeSubTask *)sCurrentContestEntry;
    if (subTask != 0) {
        return subTask->v18();
    }
    return 1;
}
#pragma cplusplus on
/* Ask the active challenge sub-task for the value at vtable slot 0x54; default to 1 when none is active. */
/* Ask the active challenge sub-task (virtual slot 0x54) whether opening the game-loop menu is allowed; 1 when none is active. */ extern "C" s32 isChallengeMenuAllowed(void) {
    struct ChallengeSubTask {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual s32 v19();
    };
    ChallengeSubTask *subTask = (ChallengeSubTask *)sCurrentContestEntry;
    if (subTask != 0) {
        return subTask->v19();
    }
    return 1;
}
/* Builds the challenge sub-task manager for the contest being raced: only when the contest's parameter table holds a "challenge" element is a 4-byte manager (the chalsubtaskmgr vtable) allocated; otherwise 0. */ extern "C" void **createChallengeSubTaskManager(void) {
    struct ContestEntry *contestEntry;
    struct ContestParamTable *paramTable;
    s32 element;
    void **subTaskManager;

    contestEntry = (struct ContestEntry *)getContestSlotEntry(current_contest_index);
    paramTable = (struct ContestParamTable *)contestEntry->table;
    element = paramTable->findElement(challenge_element);
    if (((u32)(-element | element) >> 31) != 0) {
        subTaskManager = (void **)operatorNew(4, chalsubtaskmgr_tag);
        if (subTaskManager != 0) {
            *subTaskManager = chalsubtaskmgr_vtable;
        }
        return subTaskManager;
    }
    return 0;
}
#pragma cplusplus off
/* Reads the current player's "tutorial_level" option.  The options live in the
   player's own section (OPTIONS_SECTION_PLAYER0 + the player index getCurrentIdentSlot
   answers with), and LoadIntOptionValue writes the value it is handed back into the
   table when that option isn't in it yet, so an option that was never written
   reads back as the default 1. */
/* Read the current player's "tutorial_level" option, defaulting to 1 when it was never written. */ s32 getTutorialLevel(void) {
#define OPT_TUTORIAL_LEVEL sTutorialLevelName /* points at the name "tutorial_level" */
#define OPTIONS_SECTION_PLAYER0 12      /* [PLAYER0]; + player index picks [PLAYER<n>] */
    s32 tutorialLevel;
    s32 playerIndex = getCurrentIdentSlot();
    tutorialLevel = 1;
    LoadIntOptionValue(playerIndex + OPTIONS_SECTION_PLAYER0, OPT_TUTORIAL_LEVEL, &tutorialLevel);
    return tutorialLevel;
#undef OPT_TUTORIAL_LEVEL
#undef OPTIONS_SECTION_PLAYER0
}

extern char sMandatoryParamName[];
#pragma use_lmw_stmw off
#pragma dont_inline on
s32 countMandatoryChallengeGoals(void) {
    /* Sum countChallengeElements over every tutorial contest whose parameter
     * table's test against "mandatory" succeeds. */
    register s32 tutorialCount;
    register s32 mandatoryGoalTotal;
    register s32 contestIndex;
    register void *contest;
    s32 isMandatory;

    tutorialCount = countTutorialContests();
    mandatoryGoalTotal = 0;
    contestIndex = 0;
    goto test_loop;
loop:
    findTutorialContest(contestIndex);
    contest = getContestSlotEntry();
#pragma cplusplus on
    isMandatory = ((Dummy_80161D50 *)*(void **)((u8 *)contest + 0x20))->test(sMandatoryParamName, 0);
#pragma cplusplus off
    if (isMandatory != 0) {
        mandatoryGoalTotal += countChallengeElements(*(s32 *)contest);
    }
    contestIndex += 1;
test_loop:
    if (contestIndex < tutorialCount) {
        goto loop;
    }
    return mandatoryGoalTotal;
}
#pragma dont_inline reset
#pragma use_lmw_stmw reset

extern s32 getContestSlotCount();
extern const char sTutorialParamName[];

#pragma dont_inline on
/* Compute the total data size for all valid tutorial levels and store it in the "tutorial_level" setting. */
/* Store the total size of the current profile's tutorial levels into the "tutorial_level" integer option of the current ident slot. */ void updateTutorialLevelSize(void) {
    s32 tutorialSize;
    tutorialSize = sumChallengeElements(countTutorialContests() - 1);
    findTutorialContest(countTutorialContests() - 1);
    tutorialSize = (s32)((char *)countChallengeElements() + tutorialSize);
    setIntOption(getCurrentIdentSlot() + 0xC, sTutorialLevelName, tutorialSize + 1);
}

/* Return the index of the first contest whose parameter table reads the
 * "tutorial" element (default -999) as tutorialId, or -1 when none does. */
s32 findTutorialContest(s32 tutorialId) {
    s32 contestIndex;
    struct ContestEntry *contest;
    for (contestIndex = 0; contestIndex < getContestSlotCount(); contestIndex++) {
        contest = (struct ContestEntry *)getContestSlotEntry(contestIndex);
#pragma cplusplus on
        if (((struct ContestParamTable *)contest->table)->getInt(sTutorialParamName, -999) == tutorialId) {
            return contestIndex;
        }
#pragma cplusplus off
    }
    return -1;
}

#pragma dont_inline off
extern s32 getContestSlotCount();
extern const char sTutorialParamName[];

int countTutorialContests(void) {
    int index;

    for (index = 0; findTutorialContest(index) >= 0; index++)
        ;

    return index;
}

#pragma push
#pragma use_lmw_stmw off
extern s32 getIdentSlotName(void);
extern void *getContestSlotEntry(void);
extern void *getCarDef(s32);
extern void *findVehicleByCarDefId(s32);
extern void *findRecordByName(s32);
extern s32 getVehicleByNumber(s32);
extern s32 setIdentSlotName(s32);
extern s32 applyDriverSelection(s32, s32, s32, s32);
extern s32 clearAchievementBlocksThunk(void);
extern s32 setBaseEntryCount(s32);
extern s32 resetDriverSlot(s32);
extern s32 initLeagueEntry(s32);
extern s32 sumChallengeElements(s32);
extern s32 getTutorialLevel(void);
extern s32 MSingle_DoEventForTarget(s32, void *);
extern s32 getInputNibble(void);
extern s32 saveGameNow(void);
#pragma cplusplus on
/* A contest's parameter table (ContestEntry+0x20) seen through the slots the
 * tutorial start needs: 0x0C "has element named X", 0x14 "string value of X",
 * 0x1C "index of X" (both used for the "player_car"/"player_color" entries). */
struct TutorialParamTable {
    virtual void unused0();
    virtual s32 has(const char *);
    virtual void unused2();
    virtual void *set(const char *);
    virtual void unused4();
    virtual s32 index(const char *);
};
#pragma cplusplus off
extern char sPlayerCarParamName[];
extern char sPlayerColorParamName[];
extern s32 gTutorialValue;
extern s32 gTutorialChallengeCount;
#pragma push
#pragma use_lmw_stmw off
#pragma pool_strings off
#pragma readonly_strings off
#pragma dont_inline on
#pragma cplusplus on
__declspec(section ".data") extern char sPlayerCarParamName[];
__declspec(section ".data") extern char sPlayerColorParamName[];
/* Start tutorial challenge `tutorialId`: configure the player's driver and vehicle from the contest's "player_car"/"player_color" parameters, publish the tutorial id and challenge count, run the event, then reset state and save. */ /* Start tutorial challenge `tutorialId`: configure the player's driver and vehicle from the current contest's "player_car"/"player_color" parameters, publish the tutorial id and its challenge count, run the contest's event, then reset the tutorial state and save the memcard image. */ extern "C" void startTutorialChallenge(s32 tutorialId, s32 unused) {
    s32 resultBuffer[0x2e];
    s32 contestIndex;
    void *contest;
    s32 driverIndex;

    getTutorialLevel();
    contestIndex = findTutorialContest(tutorialId);
    contest = getContestSlotEntry();
    setBaseEntryCount(1);
    for (driverIndex = 0; driverIndex < 1; driverIndex++) {
        s32 *driverId;
        s32 *vehicleNumber;
        s32 overrideValue;
        s32 colorIndex;

        ((void (*)(s32, s32))initLeagueEntry)(getInputNibble(), driverIndex);
        driverId = *(s32 **)((char *)getCarDef(driverIndex) + 4);
        vehicleNumber = *(s32 **)((char *)findVehicleByCarDefId((s32)driverId) + 4);
        if (((TutorialParamTable *)*(void **)((char *)contest + 0x20))->has(sPlayerCarParamName)) {
            vehicleNumber = *(s32 **)((char *)((void *(*)(void *, s32))findRecordByName)(
                ((TutorialParamTable *)*(void **)((char *)contest + 0x20))->set(sPlayerCarParamName), 0) + 4);
        }
        overrideValue = *(s32 *)((char *)getCarDef((s32)driverId) + 0x50);
        if (((TutorialParamTable *)*(void **)((char *)contest + 0x20))->has(sPlayerColorParamName)) {
            colorIndex = ((TutorialParamTable *)*(void **)((char *)contest + 0x20))->index(sPlayerColorParamName);
            overrideValue = *(s32 *)((char *)getVehicleByNumber((s32)vehicleNumber) + colorIndex * 4 + 0x64);
        }
        getCurrentIdentSlot();
        ((s32 (*)(s32, s32))setIdentSlotName)(getIdentSlotName(), driverIndex);
        applyDriverSelection(driverIndex, (s32)driverId, (s32)vehicleNumber, overrideValue);
    }
    gTutorialValue = tutorialId;
    gTutorialChallengeCount = sumChallengeElements(tutorialId);
    MSingle_DoEventForTarget(contestIndex, &resultBuffer[0]);
    gTutorialValue = -1;
    gTutorialChallengeCount = -1;
    resetDriverSlot(0);
    clearAchievementBlocksThunk();
    getTutorialLevel();
    saveGameNow();
}
#pragma cplusplus off
#pragma dont_inline reset
#pragma pop

#pragma push
#pragma use_lmw_stmw off
/* Count "challenge"-named elements in the current contest's parameter table; contest index is passed in r3 by the caller's findTutorialContest. */ int countChallengeElements(void) {
    /* Count how many "challenge" elements ("challenge", lbl_8032F5DC) appear in
     * the contest parameter table returned by getContestSlotEntry (taking the contest
     * index left in r3 by the preceding findTutorialContest call). */
    extern int stricmp(const char *, const char *);
    struct ContestEntry *contest = (struct ContestEntry *)getContestSlotEntry();
    int challengeCount = 0;
    int index = 0;
    struct ContestParamTable *table;
    struct ContestParamElement *element;
loop:
    table = (struct ContestParamTable *)contest->table;
    {
        int cur = index++;
        element = table->getElement(cur);
    }
    if (element == 0)
        goto done;
    {
        const char *elementName = element->getName();
        if (stricmp(elementName, challenge_element) == 0)
            challengeCount++;
    }
    goto loop;
done:
    return challengeCount;
}
#pragma pop
/* Tail-call wrapper around handleChallengeSystemEvent (event 3 clears the
 * selected subtask index and restarts the physics fade). */
s32 challengeSystemEventAlias(s32 eventId) {
    return handleChallengeSystemEvent(eventId);
}

/* CodeWarrior deleting-destructor helper: free the object via the C++ deallocator (MemFreeRing source 3) when the delete flag is positive, then return it. */ int deleteObjectIfDeleting28(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Empty stub. */
/* Empty no-op stub in the challenge-system unit; reached only through a data/vtable reference, does nothing. */ void challengeSystemNoopStub(void) {

}

/* Empty stub in the challenge-system module; nothing references it and the
 * shipped game leaves it a no-op. */
void challengeModuleNoopStub(void) {
}

void fn_801F62178_dummy(void);
#pragma cplusplus on
extern "C" void resetChallengeTitlePopups(void *challenge, s32 arg1) {
    struct TitleProvider {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void *getTitle(s32 *, s32 *);
    };
    extern void drawPopupFrameAndMessage(void);
    extern void pushPopup(void *, s32, void (*)(void), s32);
    s32 entryOffset;
    s32 *popupEntry;
    s32 index;

    /* Clear the challenge's title state and queue one popup per title-table
     * entry, built by the provider object from its "title" attribute. */
    *(s32 *)((char *)challenge + 8) = 0;
    *(u8 *)((char *)challenge + 0x10) = 0;
    *(float *)((char *)challenge + 0xC) = -1000.0f;
    for (index = 0, entryOffset = 0; index < *(s32 *)((char *)challenge + 0x38); entryOffset += 8, index++) {
        void *provider = *(void **)((char *)challenge + 4);
        char *entries = *(char **)((char *)challenge + 0x34);
        popupEntry = (s32 *)(entries + entryOffset);
        void *title = ((TitleProvider *)provider)->getTitle(&sTitleAttrKey, &sNoAttrDefault);
        pushPopup(title, popupEntry[0], drawPopupFrameAndMessage, popupEntry[1]);
    }
}
#pragma cplusplus off
/* Shows popup 8 when the DSP capability flag read by isDebugModeEnabled is clear. */
/* Shows popup 8 (debug-mode-disabled notice) when debug mode is not enabled. */ void notifyDebugModeDisabled(void) {
    if (isDebugModeEnabled() == 0) {
        tryShowPopup(8, 0);
    }
}

/* Stub among the popup/menu helpers that always returns 0 (success/false);
 * the counterpart of the alwaysTrueStub family. */
int alwaysZeroStub(void) {
    return 0;
}

/* Constant-zero stub among the popup/menu helpers; sibling of alwaysZeroStub, reached only via callback tables. */ int alwaysZeroStubB(void) {
    /* Unused stub among the popup/menu helpers: always returns zero. */
    return 0;
}

/* Empty stub (no-op placeholder among the popup/menu helpers). */
/* Empty popup/menu placeholder stub (first of the pair at 0x80162258/0x8016225C); reached only through data callback tables, does nothing. */ void popupMenuNoopStubA(void) {

}

/* Empty stub (no-op placeholder among the popup/menu helpers). */
/* Second empty popup/menu placeholder stub (pair with popupMenuNoopStubA at 0x80162258); does nothing. */ void popupMenuNoopStubB(void) {
}

/* Third trivial always-0 stub among the popup/menu helpers; sibling of
    * alwaysZeroStub (0x80162248) and the stub at 0x80162250. */
int alwaysZeroStubC(void) {
    return 0;
}

extern f64 mslSqrt(f32);
extern f32 PSVECSquareDistance(void *, void *);
extern s32 isPointInsideBound(void *, s32);
extern void *getArenaMaster(void);
extern f32 lbl_80561840, lbl_80561850, lbl_80561854, lbl_80561858;
extern f32 s_floatEpsilon[];
#pragma push
#pragma processor 750
#pragma cplusplus on
extern "C" void GateChallenge_update(void *challengeMgr) {
    /* Per-frame update of the gate-challenge subtask.  In its scoring phase (f7()==0)
     * it walks the player trucks and the active gates, scoring a pass when a truck
     * crosses a gate with enough speed in the gate's direction or comes within range.
     * The other phase resets the trucks and advances the challenge step.  Unlike
     * GateChallenge_updateWithTimeout, this variant omits the extra flag check. */
    s32 carIndex,gateIndex;
    int *carTable;
    u8 *mgr=(u8 *)challengeMgr;
    u8 *gate;
    int *resetCarTable;
    s32 gateOffset;
    u8 *car,*carGateFlags,*uiState;
    f32 velocity[2],length,scale;
    f32 minAlignment,one,minSpeedSq;
    f32 dirX,dirY;
    s32 resetCarIndex;
    if (isDebugModeEnabled()==0) tryShowPopup(8,0);
    if (((Dummy_801638A0 *)mgr)->f7()==0) {
        one=lbl_80561840; minAlignment=lbl_80561854; minSpeedSq=lbl_80561850;
        for (carIndex=0,carTable=gCarTable;carIndex<getDeitySlotCount();carTable++,carIndex++) {
            car=(u8 *)*carTable;
            if (*(u32 *)(car+0x10)!=CAR_TAG_PLAYER_CAR) continue;
            for (gateIndex=0,gateOffset=0;gateIndex<*(s32 *)(mgr+0xE4);gateOffset+=0x48,gateIndex++) {
                gate=(u8 *)*(s32 *)(mgr+0xE0)+gateOffset;
                if (!gate[0x3C]) continue;
                if (*(s32 *)(gate+0x34)) {
                    if (isPointInsideBound(car,*(s32 *)(gate+0x34))) {
                        carGateFlags=gate+carIndex;
                        if (!carGateFlags[0x3D]) {
                            velocity[0]=*(f32 *)(car+0x118);
                            velocity[1]=*(f32 *)(car+0x120);
                            length=velocity[0]*velocity[0]+velocity[1]*velocity[1];
                            if (length>minSpeedSq) {
                                length=(f32)mslSqrt(length);
                                dirY=*(f32 *)(gate+0x30);
                                scale=one/length;
                                dirX=*(f32 *)(gate+0x2C);
                                velocity[0]*=scale;
                                velocity[1]*=scale;
                                if (velocity[0]*dirX+velocity[1]*dirY>minAlignment) {
                                    ++*(s32 *)(mgr+0x94);
                                    gate[0x3C]=0;
                                    uiState=*(u8 **)(mgr+0xDC);
                                    uiState[0x49]=1; uiState[0x4B]=0; uiState[0x4A]=0;
                                }
                            }
                        }
                        carGateFlags[0x3D]=1;
                        break;
                    } else if (gate[0x3C]) (gate+carIndex)[0x3D]=0;
                } else if (PSVECSquareDistance(gate,car+0x60)<*(f32 *)(mgr+0xCC)**(f32 *)(mgr+0xCC)) {
                    ++*(s32 *)(mgr+0x94);
                    gate[0x3C]=0;
                    uiState=*(u8 **)(mgr+0xDC);
                    uiState[0x49]=1; uiState[0x4B]=0; uiState[0x4A]=0;
                    break;
                }
            }
        }
        *(f32 *)(mgr+0x98)+=lbl_80561858;
        if (*(f32 *)(mgr+0x98)>=*(f32 *)(mgr+0x84)) ((Dummy_801638A0 *)mgr)->f22(3);
        if (*(s32 *)(mgr+0x94)>=*(s32 *)(mgr+0x80)&&mgr[0x9C]) {
            ((Dummy_801638A0 *)mgr)->f22(1);
            mgr[0x88]=1;
        }
    } else {
        if ((f32)__fabs(*(f32 *)(mgr+0x8C))<=s_floatEpsilon[0]) {
            copyCameraSourceState(0);
            for (resetCarIndex=0,resetCarTable=gCarTable;resetCarIndex<getDeitySlotCount();resetCarTable++,resetCarIndex++) {
                Dummy_801638A0 *manager=(Dummy_801638A0 *)getArenaMaster();
                manager->f35((void *)*resetCarTable,resetCarIndex);
            }
        }
        *(f32 *)(mgr+0x8C)+=lbl_80561858;
        if (mgr[0x90]) {
            if (((Dummy_801638A0 *)mgr)->f8()&&selectedSubtaskIndex==getUnlockedChallengeLevelCount()) {
                s32 old=sTutorialLevelValue;
                lbl_8055E2DC=1;
                lbl_8055A0B4=old;
                sTutorialLevelValue=old+1;
            } else lbl_8055E2DC=0;
            selectedSubtaskIndex=0;
            if (*(s32 *)(sItemRegistry+4)>0) restartPhysicsFade();
        }
    }
}
extern "C" void fn_801625E0(const void *arg0) {
    struct Dummy {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void *f4(s32 *, s32 *);
    };
    extern float lbl_80561848;
    extern float lbl_8056184C;
    extern void drawPopupFrameAndMessage(void);
    extern void pushPopup(void *, s32, void (*)(void), s32);
    extern void snapPointToGround(void *);
    extern void zoneLiteOrientationUpdateThunk(f32 *, f32 *, f32, f32);
    extern void setZoneLiteForceSlot(s32);
    s32 i;
    s32 offset;
    float resetValue;
    *(s32 *)((char *)arg0 + 8) = 0;
    i = 0;
    *(u8 *)((char *)arg0 + 0x10) = 0;
    offset = 0;
    resetValue = lbl_8056184C;
    *(float *)((char *)arg0 + 0xC) = resetValue;
    while (i < *(s32 *)((char *)arg0 + 0x38)) {
        void *obj = *(void **)((char *)arg0 + 4);
        char *entries = *(char **)((char *)arg0 + 0x34);
        s32 *entry = (s32 *)(entries + offset);
        void *result = ((Dummy *)obj)->f4(&sTitleAttrKey, &sNoAttrDefault);
        pushPopup(result, entry[0], drawPopupFrameAndMessage, entry[1]);
        offset += 8;
        i++;
    }
    resetValue = lbl_80561848;
    *(s32 *)((char *)arg0 + 0x94) = 0;
    *(float *)((char *)arg0 + 0x98) = resetValue;
    *(u8 *)((char *)arg0 + 0x88) = 0;
    *(float *)((char *)arg0 + 0x8C) = resetValue;
    *(u8 *)((char *)arg0 + 0x90) = 0;
    *(u8 *)((char *)arg0 + 0x91) = 0;
    *(u8 *)((char *)arg0 + 0x9C) = 1;
    for (s32 i2 = 0; i2 < *(s32 *)((char *)arg0 + 0xE4); i2++) {
        char *obj = (char *)*(void **)((char *)arg0 + 0xE0) + i2 * 0x48;
        char *child;
        u32 j;
        snapPointToGround(obj);
        *(float *)(obj + 4) += *(float *)(obj + 0x38);
        if (*(s32 *)(obj + 0x34) != 0) {
            child = obj + 0xC;
            j = 0;
            __repair_rows: {
                snapPointToGround(child);
                j++;
                child += 0xC;
            }
if (j < 2) goto __repair_rows;
        }
        *(u8 *)(obj + 0x3C) = 1;
        if (*(s32 *)(obj + 0x34) != 0) {
            ((void (*)(void *, void *))zoneLiteOrientationUpdateThunk)(obj + 0x24, obj + 0x2C);
            setZoneLiteForceSlot(1);
        }
    }
}
#pragma cplusplus reset
#pragma scheduling on

#pragma pop
#pragma cplusplus on
#pragma cplusplus off
/* Return nonzero when the object's state field at offset 8 is set. */
/* Returns nonzero when the challenge task's state field at +8 is set. */ s32 isChallengeTaskStateSet(void *task) { return *(s32 *)((u8 *)task + 8) != 0; }

/* Return nonzero when the object's state field at offset 8 is exactly 1. */
s32 isChallengeTaskStateOne(void *challengeTask) { return *(s32 *)((u8 *)challengeTask + 8) == 1; }

#pragma cplusplus on
extern "C" void handleChallengeEvent(void *object, s32 event, s32 index) {
    /* Challenge sub-task event handler: while check() (slot 0x1C) is 0 and the event
       is 0, if gCarTable[index]'s car is the player car ('PCAR' tag at +0x10),
       call finish(2) (slot 0x58) and set the object's +0x91 flag. */
    class ChallengeEventObj {
    public:
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6(); virtual s32 check();
        virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
        virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
        virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
        virtual void f20(); virtual void f21(); virtual void finish(s32);
    };
    ChallengeEventObj *obj = (ChallengeEventObj *)object;
    if (obj->check() != 0) {
        goto done;
    }
    switch (event) {
    case 0:
        goto body;
    default:
        goto done;
    }
body:
    if (((s32 *)gCarTable[index])[4] == (s32)CAR_TAG_PLAYER_CAR) {
        obj->finish(2);
        *((u8 *)object + 0x91) = 1;
    }
done:
    ;
}
#pragma cplusplus off

#pragma push
#pragma small_data off
extern char strTimerArt[];
extern char strTimerTitle[];
#pragma pop
#pragma cplusplus on
struct Dummy_80162800 {
    virtual void f0();
    virtual void f1(void *);
    virtual void *f2(void *);
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual s32 f8();
    virtual void f9();
    virtual void f10();
    virtual f32 f11();
};
#pragma cplusplus off
extern int sTextureTutTimer;
extern int strTimer;
extern int strFormatS;
extern int drawArtPanel(int, int, int);
extern void formatTime(void *, int, int, float);
extern void setUiTextRaw(void *, ...);
#pragma cplusplus on
#pragma processor 750
/* Timer display check: when f11() drops below the threshold and f8() has not shown
 * the panel yet, show the "timer_title"/"timer_art" elements and report the elapsed
 * time (arg0+0x84 minus arg0+0x98) through the "timer"/"%s" debug message. */
extern "C" s32 drawTutorialTimer(void *arg0) {
    /* Draws the tutorial countdown-timer HUD.  Once the seconds played have passed the
     * object's own show delay (vtable slot 0x34) and the run has not ended (slot 0x28):
     * it draws the "timer_art" graphic with its animation resource, draws the
     * "timer_title" caption, and writes the time left -- the target time at +0x84 minus
     * the run time at +0x98, to tenths -- into the "timer" text element.  Returns 0 so
     * the HUD object stays on the draw list. */
    class HudObject {
    public:
        virtual void m08(); virtual void m0C(); virtual void m10(); virtual void m14();
        virtual void m18(); virtual void m1C(); virtual void m20(); virtual void m24();
        virtual s32 isOver();   // vtable slot 0x28: the run has already ended
        virtual void m2C(); virtual void m30();
        virtual f32 getDelay(); // vtable slot 0x34: seconds of play before the timer shows
    };
    class UiManager {
    public:
        virtual void m08();
        virtual void *getText(const char *); // vtable slot 0xC: named text element
        virtual void *getArt(const char *);  // vtable slot 0x10: named graphic element
    };
    char timeStr[0x14];
    HudObject *obj = (HudObject *)arg0;
    f32 playTime = sCurrentGameTime; // seconds played so far
    if (playTime > obj->getDelay()) {
        if (obj->isOver() == 0) {
            drawArtPanel((s32)((UiManager *)sUiManager)->getArt(strTimerArt), -1, sTextureTutTimer); // "timer_art" + its anim resource
            ((void (*)(void *))drawEntryText)(((UiManager *)sUiManager)->getText(strTimerTitle)); // "timer_title"
            formatTime(timeStr, 0x14, 3, *(f32 *)((u8 *)arg0 + 0x84) - *(f32 *)((u8 *)arg0 + 0x98)); // time left, to tenths
            setUiTextRaw(sUiManager, &strTimer, &strFormatS, timeStr); // "timer": "%s"
        }
    }
    return 0;
}
#pragma cplusplus on
extern char strContinue[];
extern void *sUiManager;
extern int drawEntryText(void);
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" s32 drawContinueText(void *hud) {
    /* If the timer at offset 0x8C exceeds 0.5, trigger "continue" and notify the handler. */
    struct Dummy {
        virtual void v0();
        virtual void call(char *);
    };
    if (*(f32 *)((u8 *)hud + 0x8C) > 0.5f) {
        ((Dummy *)sUiManager)->call(strContinue);
        drawEntryText();
    }
    return 1;
}
#pragma cplusplus off
#pragma scheduling on
/* Destructor of the StuntChallenge tutorial screen: re-stamp both vtables, clear its three embedded entry lists (+0x34/+0xE0/+0x570), unregister its Base2 sub-object at +0x56C from the dispatch list, and free the screen when shouldFree > 0. */ void *destroyStuntChallengeScreen(void *screen, s32 shouldFree) {
    char *base2;
    void *base2Vtable;
    void *vtable;
    if (screen != 0) {
        vtable = lbl_8032F858;
        base2Vtable = (char *)vtable + 0x68;
        *(void **)screen = vtable;
        *((void **)screen + 0x56C / 4) = base2Vtable;
        base2 = (char *)screen;
        if (screen != 0) base2 += 0x56C;
        BonusListenerList_RemoveObject(base2);
        if ((u32)screen + 0x570 != 0) {
            if ((u32)screen + 0x570 != 0) {
                *(s32 *)((char *)screen + 0x570) = 0;
                *(s32 *)((char *)screen + 0x574) = 0;
                *(s32 *)((char *)screen + 0x578) = 0;
            }
        }
        if (screen != 0) {
            if ((u32)screen + 0xE0 != 0) {
                if ((u32)screen + 0xE0 != 0) {
                    *(s32 *)((char *)screen + 0xE0) = 0;
                    *(s32 *)((char *)screen + 0xE4) = 0;
                    *(s32 *)((char *)screen + 0xE8) = 0;
                }
            }
            if (screen != 0) {
                if ((u32)screen + 0x34 != 0) {
                    if ((u32)screen + 0x34 != 0) {
                        *(s32 *)((char *)screen + 0x34) = 0;
                        *(s32 *)((char *)screen + 0x38) = 0;
                        *(s32 *)((char *)screen + 0x3C) = 0;
                    }
                }
            }
        }
        if (shouldFree > 0) fn_80128668(screen);
    }
    return screen;
}

#pragma cplusplus on
#pragma scheduling invalid_target
/* Reset the tutorial-level challenge: rebuild the popup list from the "title" descriptor, reset every gate entry, and clear the goals and counters. */ extern "C" void resetTutorialLevel(void *challenge) {
    /* The parameter node at +4: a named-attribute tree node. */
    struct ChallengeParamNode { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void *attrString(s32 *, s32 *); };
    extern void pushPopup(void *, s32, void (*)(void), s32);
    extern void snapPointToGround(void *);
    extern void zoneLiteOrientationUpdateThunk(f32 *, f32 *, f32, f32);
    extern void setZoneLiteForceSlot(s32);
    s32 index;
    u32 pointIndex;
    char *self;
    char *gate;
    s32 gateOffset;
    char *gatePoint;
    s32 entryOffset;
    s32 *popupEntry;
    unsigned int goalOffset;
    s32 goalIndex;
    float initValue;

    /* Reset the tutorial-level challenge: rebuild the popup list from the
     * "title" descriptor, reset every gate entry, and clear the goals and
     * counters. */
    initValue = -1000.0f;
    *(s32 *)((char *)challenge + 8) = 0;
    self = (char *)challenge;
    index = 0;
    *(u8 *)((char *)challenge + 0x10) = 0;
    entryOffset = 0;
    *(float *)((char *)challenge + 0xC) = initValue;
    while (index < *(s32 *)(self + 0x38)) {
        void *paramNode = *(void **)(self + 4);
        popupEntry = (s32 *)(*(char **)(self + 0x34) + entryOffset);
        void *title = ((ChallengeParamNode *)paramNode)->attrString(&sTitleAttrKey, &sNoAttrDefault);
        pushPopup(title, popupEntry[0], (void (*)())drawPopupFrameAndMessage, popupEntry[1]);
        entryOffset += 8;
        index++;
    }

    initValue = 0.0f;
    *(s32 *)(self + 0x94) = 0;
    index = 0;
    *(float *)(self + 0x98) = initValue;
    gateOffset = 0;
    *(u8 *)(self + 0x88) = 0;
    *(float *)(self + 0x8C) = initValue;
    *(u8 *)(self + 0x90) = 0;
    *(u8 *)(self + 0x91) = 0;
    *(u8 *)(self + 0x9C) = 1;
    while (index < *(s32 *)(self + 0xE4)) {
        gate = (char *)*(void **)(self + 0xE0) + gateOffset;
        snapPointToGround(gate);
        *(float *)(gate + 4) += *(float *)(gate + 0x38);
        if (*(s32 *)(gate + 0x34) != 0) {
            for (pointIndex = 0, gatePoint = gate + 0xC; pointIndex < 2; pointIndex++, gatePoint += 0xC)
                snapPointToGround(gatePoint);
        }
        *(u8 *)(gate + 0x3C) = 1;
        if (*(s32 *)(gate + 0x34) != 0) {
            ((void (*)(void *, void *))zoneLiteOrientationUpdateThunk)(gate + 0x24, gate + 0x2C);
            setZoneLiteForceSlot(1);
        }
        gateOffset += 0x48;
        index++;
    }

    goalIndex = 0;
    goalOffset = 0;
    while (goalIndex < *(s32 *)(self + 0x574)) {
        goalIndex++;
        *((u8 *)*(void **)(self + 0x570) + goalOffset + 8) = 0;
        goalOffset += 0xC;
    }
    initValue = 0.0f;
    *(s32 *)(self + 0x5AC) = 0;
    *(float *)(self + 0x5B4) = initValue;
}

#pragma push
#pragma processor 750
/* Per-frame update for the checkpoint challenge: when every checkpoint is passed it
 * scores player trucks against each active gate (velocity alignment or proximity),
 * advances the completion timers and changes step once the goal is met; otherwise it
 * resets the trucks and advances the intro step. */
extern "C" void updateCheckpointChallenge(void *challengeMgr) {
    s32 allCheckpointsPassed, index, carIndex, gateIndex;
    int *carTable;
    u8 *gate;
    int *introCarTable;
    s32 gateOffset;
    u8 *car;
    u8 *mgr = (u8 *)challengeMgr;
    u8 *gateFlags, *uiState;
    f32 minAlignment, one, minSpeedSq;
    f32 velocity[2];
    f32 scale, length, dirX, dirY;
    index = 0;
    for (s32 checkpointsLeft = *(s32 *)(mgr + 0x574); checkpointsLeft > 0; checkpointsLeft--) {
        if (*(u8 *)(*(u8 **)(mgr + 0x570) + index + 8) == 0) {
            allCheckpointsPassed = 0;
            goto done;
        }
        index += 0xC;
    }
    allCheckpointsPassed = 1;
done:
    if (allCheckpointsPassed != 0) {
        *(f32 *)(mgr + 0x5B4) += lbl_80561858;
        mgr[0x9C] = 1;
        if (mgr[0x5B0] != 0 && *(s32 *)(mgr + 0x574) > 0) {
            ((State_80162BA8 *)mgr)->f24(1);
        }
    } else {
        mgr[0x9C] = 0;
    }
    if (isDebugModeEnabled() == 0) tryShowPopup(8, 0);
    if (((State_80162BA8 *)mgr)->f9() == 0) {
        one = lbl_80561840; minAlignment = lbl_80561854; minSpeedSq = lbl_80561850;
        for (carIndex = 0, carTable = gCarTable; carIndex < getDeitySlotCount(); carTable++, carIndex++) {
            car = (u8 *)*carTable;
            if (*(u32 *)(car + 0x10) != 0x50434152) continue;
            for (gateIndex = 0, gateOffset = 0; gateIndex < *(s32 *)(mgr + 0xE4); gateOffset += 0x48, gateIndex++) {
                gate = *(u8 **)(mgr + 0xE0) + gateOffset;
                if (!gate[0x3C]) continue;
                if (*(s32 *)(gate + 0x34)) {
                    if (isPointInsideBound(car, *(s32 *)(gate + 0x34))) {
                        gateFlags = gate + carIndex;
                        if (!gateFlags[0x3D]) {
                            velocity[0] = *(f32 *)(car + 0x118);
                            velocity[1] = *(f32 *)(car + 0x120);
                            length = velocity[0] * velocity[0] + velocity[1] * velocity[1];
                            if (length > minSpeedSq) {
                                length = (f32)mslSqrt(length);
                                dirY = *(f32 *)(gate + 0x30);
                                scale = one / length;
                                dirX = *(f32 *)(gate + 0x2C);
                                velocity[0] *= scale;
                                velocity[1] *= scale;
                                if (velocity[0] * dirX + velocity[1] * dirY > minAlignment) {
                                    ++*(s32 *)(mgr + 0x94);
                                    gate[0x3C] = 0;
                                    uiState = *(u8 **)(mgr + 0xDC);
                                    uiState[0x49] = 1; uiState[0x4B] = 0; uiState[0x4A] = 0;
                                }
                            }
                        }
                        gateFlags[0x3D] = 1;
                        break;
                    } else if (gate[0x3C]) (gate + carIndex)[0x3D] = 0;
                } else if (PSVECSquareDistance(gate, car + 0x60) < *(f32 *)(mgr + 0xCC) * *(f32 *)(mgr + 0xCC)) {
                    ++*(s32 *)(mgr + 0x94);
                    gate[0x3C] = 0;
                    uiState = *(u8 **)(mgr + 0xDC);
                    uiState[0x49] = 1; uiState[0x4B] = 0; uiState[0x4A] = 0;
                    break;
                }
            }
        }
        *(f32 *)(mgr + 0x98) += lbl_80561858;
        if (*(f32 *)(mgr + 0x98) >= *(f32 *)(mgr + 0x84))
            ((State_80162BA8 *)mgr)->f24(3);
        if (*(s32 *)(mgr + 0x94) >= *(s32 *)(mgr + 0x80) && mgr[0x9C]) {
            ((State_80162BA8 *)mgr)->f24(1);
            mgr[0x88] = 1;
        }
    } else {
        if ((f32)__fabs(*(f32 *)(mgr + 0x8C)) <= *(f32 *)&s_floatEpsilon) {
            copyCameraSourceState(0);
            for (index = 0, introCarTable = gCarTable; index < getDeitySlotCount(); introCarTable++, index++) {
                void *manager = getArenaMaster();
                ((State_80162BA8 *)manager)->f37(*introCarTable, index);
            }
        }
        *(f32 *)(mgr + 0x8C) += lbl_80561858;
        if (mgr[0x90]) {
            if (((State_80162BA8 *)mgr)->f10() && selectedSubtaskIndex == getUnlockedChallengeLevelCount()) {
                s32 stepCount = sTutorialLevelValue;
                lbl_8055E2DC = 1;
                lbl_8055A0B4 = stepCount;
                sTutorialLevelValue = stepCount + 1;
            } else lbl_8055E2DC = 0;
            selectedSubtaskIndex = 0;
            if (*(s32 *)(sItemRegistry + 4) > 0) restartPhysicsFade();
        }
    }
    if (allCheckpointsPassed == 0 && *(s32 *)(mgr + 0x94) >= *(s32 *)(mgr + 0x80)) {
        ((State_80162BA8 *)mgr)->f24(4);
    }
}
#pragma pop

#pragma cplusplus reset
#pragma scheduling on

#pragma push
#pragma processor 750
#pragma scheduling on
#pragma cplusplus on
/* Virtual isOver: cleared challenges are over once the finish-delay timer passes; otherwise the state flag at +8 decides. */ extern "C" s32 isChallengeOver(const void *subTask) {
    /* A cleared challenge draws results once its finish-delay timer passes:
     * isCompleted() (vtable+0x28) is the cleared flag, +0x5B4 counts up each
     * frame and is compared with the +0x5B8 delay threshold; otherwise the
     * state flag at +8 decides. */
    class ChallengeSubTask {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
        virtual void v5(); virtual void v6(); virtual void v7();
        virtual s32 isCompleted();
    };
    ChallengeSubTask *task = (ChallengeSubTask *)subTask;
    f32 finishDelay = *(const f32 *)((const char *)subTask + 0x5B8);
    if (task->isCompleted() != 0) {
        return *(f32 *)((char *)task + 0x5B4) > finishDelay;
    }
    return *(s32 *)((char *)task + 8) != 0;
}
#pragma cplusplus off
#pragma pop
/* Return true when the object's state word at +8 equals 1. */
/* Returns true when the challenge object's state word at +8 equals 1. */ s32 isChallengeEventStateOne(void *task) {
    struct ObjState { char pad0[8]; s32 state; } *d = (struct ObjState *)task;
    return d->state == 1;
}

#pragma cplusplus on
/* Dispatches an object action based on arg1 when the object is ready; for case 0, if the indexed table entry (gCarTable[arg2]) has tag 'PCAR' at +0x10 it finalizes and sets a flag at +0x91. */
/* Handle a challenge sub-task action: forward events 1-4 as dispatches, and on action 0 finish the challenge if the selected car is the player car. */ extern "C" void handleChallengeAction(void *object, s32 action, s32 index) {
    class Obj {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual s32 check();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void finish(s32);
        virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
        virtual void dispatch(s32, s32, s32);
    };
    Obj *obj = (Obj *)object;

    if (obj->check() == 0) {
        switch (action) {
        case 2: obj->dispatch(0x10, index, 5); break;
        case 1: obj->dispatch(0x11, index, 5); break;
        case 3: obj->dispatch(0x12, index, 5); break;
        case 4: obj->dispatch(0x13, index, 5); break;
        }
    }

    if (obj->check() != 0)
        goto done;
    switch (action) {
    case 0:
        goto check_tag;
    default:
        goto done;
    }

check_tag:
    if (*(u32 *)(gCarTable[index] + 0x10) == 0x50434152) {
        obj->finish(2);
        *((u8 *)object + 0x91) = 1;
    }

done:
    return;
}
#pragma cplusplus off

#pragma processor 750
#pragma cplusplus on
/* Draws the countdown-timer HUD.  Once the seconds played have passed the object's own
 * show delay (vtable slot 0x34) and the run has not ended (vtable slot 0x28): it draws
 * the "timer_art" graphic with its animation resource, draws the "timer_title" caption,
 * and writes the time left -- the target time at +0x84 minus the time run at +0x98 --
 * into the "timer" text element.  Returns 0 so the HUD object stays on the draw list. */
/* Draw the countdown-timer HUD (timer_art graphic, timer_title caption, time-left text) once play time passes the object's delay and the run is not over; returns 0. */ extern "C" s32 drawTimerHud(void *hudObj) {
    class HudObject {
    public:
        virtual void m08(); virtual void m0C(); virtual void m10(); virtual void m14();
        virtual void m18(); virtual void m1C(); virtual void m20(); virtual void m24();
        virtual s32 isOver();   // vtable slot 0x28: the run has already ended
        virtual void m2C(); virtual void m30();
        virtual f32 getDelay(); // vtable slot 0x34: seconds of play before the timer shows
    };
    class UiManager {
    public:
        virtual void m08();
        virtual void *getText(const char *); // vtable slot 0xC: named text element
        virtual void *getArt(const char *);  // vtable slot 0x10: named graphic element
    };
    char timeStr[0x14];
    HudObject *obj = (HudObject *)hudObj;
    f32 playTime = sCurrentGameTime; // seconds played so far
    if (playTime > obj->getDelay()) {
        if (obj->isOver() == 0) {
            drawArtPanel((s32)((UiManager *)sUiManager)->getArt(strTimerArt), -1, sTextureTutTimer); // "timer_art" + its anim resource
            ((void (*)(void *))drawEntryText)(((UiManager *)sUiManager)->getText(strTimerTitle)); // "timer_title"
            formatTime(timeStr, 0x14, 3, *(f32 *)((u8 *)hudObj + 0x84) - *(f32 *)((u8 *)hudObj + 0x98)); // time left, to tenths
            setUiTextRaw(sUiManager, &strTimer, &strFormatS, timeStr); // "timer": "%s"
        }
    }
    return 0;
}
// Draws the tutorial results banner: the top and bottom bars, the
// "results_art" graphic in the pass or fail colour, the banner's title line
// ("results1") and body line ("results2", whose text comes from the message
// table and says why the tutorial was lost), and, once the banner is far
// enough in, the "continue" prompt.  Returns 1 to keep the HUD object alive.
/* Draws the tutorial results banner: the top/bottom bars, the results_art graphic (pass or fail color), the title line (results1) and body line (results2, from the message table), and once faded in far enough, the continue prompt. Returns 1 to keep the HUD object alive. */ extern "C" s32 drawTutorialResultsBanner(void *hudBanner) {
    class HudObject {
    public:
        virtual void m08(); virtual void m0C(); virtual void m10(); virtual void m14();
        virtual void m18(); virtual void m1C(); virtual void m20(); virtual void m24();
        virtual s32 isOn();     // vtable slot 0x28: banner already on screen
    };
    class UiManager {
    public:
        virtual void m08();
        virtual void *getText(const char *); // vtable slot 0xC: named text element
        virtual void *getBar(const char *);  // vtable slot 0x10: named bar element
    };
    char *namePool = (char *)sUiNamePool; // pool of UI element / message names
    f32 screenX, screenY;
    void *artBar;
    void *bodyTextElem;
    void *artworkBar;
    s32 bodyStr;

    drawArtPanel((s32)(artBar = ((UiManager *)sUiManager)->getBar((const char *)&lbl_8055A0F8)), -1, sTextureBarTop); // "bar_top"
    drawArtPanel((s32)(artBar = ((UiManager *)sUiManager)->getBar((const char *)&lbl_8055A100)), -1, sTextureBarBot); // "bar_bot"
    if (((HudObject *)hudBanner)->isOn() != 0) {
        artBar = ((UiManager *)sUiManager)->getBar(namePool + UI_RESULTS_ART);
        drawArtPanel((s32)artBar, -1, sTextureTutPass); // passing artwork
        setUiText(sUiManager, namePool + UI_RESULTS_TITLE,
            getLocalizedText(namePool + MSG_PASSED_HEAD));
        bodyStr = getLocalizedText(namePool + MSG_PASSED_BODY);
    } else {
        artBar = ((UiManager *)sUiManager)->getBar(namePool + UI_RESULTS_ART);
        drawArtPanel((s32)artBar, -1, sTextureTutFail); // failing artwork
        setUiText(sUiManager, namePool + UI_RESULTS_TITLE,
            getLocalizedText(namePool + MSG_FAILED_HEAD));
        if (*(s32 *)((u8 *)hudBanner + 8) == FAIL_REASON_STUNT)
            bodyStr = getLocalizedText(namePool + MSG_FAILED_STUNT);
        else if (*(s32 *)((u8 *)hudBanner + 8) == FAIL_REASON_CRASH)
            bodyStr = getLocalizedText(namePool + MSG_FAILED_CRASH);
        else
            bodyStr = getLocalizedText(namePool + MSG_FAILED_TIME);
    }
    bodyTextElem = ((UiManager *)sUiManager)->getText(namePool + UI_RESULTS_BODY);
    artworkBar = ((UiManager *)sUiManager)->getBar(namePool + UI_RESULTS_ART);
    if (bodyTextElem != 0 && artworkBar != 0) {
        f32 x = *(f32 *)((u8 *)bodyTextElem + 4);
        f32 y = *(volatile f32 *)((u8 *)bodyTextElem + 8);
        s32 mode = *(s32 *)((u8 *)bodyTextElem + 0xC);
        gameToScreenPosition(&screenX, &screenY, mode, x, y); // element position -> screen
        f32 barFill = *(f32 *)((u8 *)artworkBar + 0x10);
        f32 textScale = *(f32 *)((u8 *)bodyTextElem + 0x10);
        f32 fill = barFill - lbl_80561860; // 100.0f = a full bar
        drawWordWrappedText(*(s32 *)((u8 *)bodyTextElem + 0x18),
            *(s32 *)((u8 *)bodyTextElem + 0x14), (s32 *)&strFormatS /* "%s" */, bodyStr,
            textScale, screenX, screenY, fill);
    }
    if (*(f32 *)((u8 *)hudBanner + 0x8C) > sFadeHalf) { // faded in past 0.5
        ((UiManager *)sUiManager)->getText(namePool + UI_CONTINUE);
        drawEntryText(); // draws it; takes the element above in r3
    }
    return 1;
}
#pragma cplusplus off
#pragma scheduling on

#pragma pop

#pragma cplusplus on
/* Returns 1 if the object's virtual v7() reports nonzero and its enabled flag at offset 0x90 is set, otherwise 0. */
extern "C" s32 isTutorialLevelOverAndConfirmed(void *levelObj) {
    class TutorialLevel {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6();
        virtual s32 isLevelOver(); // vtable slot 0x24: goals done / level over
    };
    s32 confirmed = 0;
    if (((TutorialLevel *)levelObj)->isLevelOver() != 0 && *((u8 *)levelObj + 0x90) != 0) confirmed = 1;
    return confirmed;
}

/* Records tutorial goal progress for the player car: for each unmet goal whose event type matches (or maps via the paired-event rules), marks it met once the progress value reaches its target. */ extern "C" void recordTutorialProgress(TutorialLevel *level, s32 eventType, s32 carIndex, s32 progressValue) {
    /* Records tutorial goal progress for the player car when an event meets a goal's type/threshold. */
    s32 offset;
    s32 i;
    s32 type;
    TutorialGoal *goal;
    s32 goalMet;

    if (*(u32 *)(gCarTable[carIndex] + 0x10) != CAR_TAG_PLAYER_CAR)
        return;
    if (level->metCount >= level->goalCount)
        return;
    if (level->f7() != 0)
        return;

    i = 0;
    offset = 0;
    goalMet = 1;
    goto loop_check;

loop_body:
    goal = (TutorialGoal *)((char *)level->goals + offset);
    if (goal->met == 0) {
        type = goal->type;
        if (type == eventType ||
            (type == 4 && eventType == 5) ||
            (type == 11 && eventType == 12)) {
            if (goal->target <= progressValue) {
                goal->met = goalMet;
                level->metCount = level->metCount + 1;
            }
        }
    }
    offset += 0xC;
    i++;

loop_check:
    if (i < level->goalCount)
        goto loop_body;
}

#pragma cplusplus off
/* Destroys/clears two embedded subobjects at offsets 0xE0 and 0x34 and optionally finalizes. */
/* Destroys the embedded subobjects at +0xE0 and +0x34 (each a 12-byte, 3-word object), then frees the object when deleteFlag is positive. */ void *destroyObjectAndFree(void *object, s32 deleteFlag) {
    if (object != 0) {
        if (object != 0) {
            if ((u32)object + 0xE0 != 0) {
                if ((u32)object + 0xE0 != 0) {
                    ((s32 *)object)[56] = 0;
                    ((s32 *)object)[57] = 0;
                    ((s32 *)object)[58] = 0;
                }
            }
            if (object != 0) {
                if ((u32)object + 0x34 != 0) {
                    if ((u32)object + 0x34 != 0) {
                        ((s32 *)object)[13] = 0;
                        ((s32 *)object)[14] = 0;
                        ((s32 *)object)[15] = 0;
                    }
                }
            }
        }
        if (deleteFlag > 0) fn_80128668(object);
    }
    return object;
}

#pragma cplusplus on
#pragma scheduling on
/* Reset the timed gate challenge: rebuild the popup list from the "title" descriptor, reset every gate entry, clear the progress flags and timer, then re-select the ring set of the selected sub-task. */ extern "C" void resetGateChallengeWithTimeout(void *challenge) {
    struct Dummy {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void *f4(s32 *, s32 *);
    };
    extern void pushPopup(void *, s32, void (*)(void), s32);
    extern void snapPointToGround(void *);
    extern void zoneLiteOrientationUpdateThunk(f32 *, f32 *, f32, f32);
    extern void setZoneLiteForceSlot(s32);
    extern s32 RingChallengeMaster_SelectSet(s32, s32, s32);
    s32 index;
    u32 pointIndex;
    char *self;
    char *gate;
    s32 gateOffset;
    char *gatePoint;
    s32 entryOffset;
    s32 *popupEntry;
    float initValue;

    initValue = -1000.0f;
    *(s32 *)((char *)challenge + 8) = 0;
    self = (char *)challenge;
    index = 0;
    *(u8 *)((char *)challenge + 0x10) = 0;
    entryOffset = 0;
    *(float *)((char *)challenge + 0xC) = initValue;
    while (index < *(s32 *)(self + 0x38)) {
        void *obj = *(void **)(self + 4);
        popupEntry = (s32 *)(*(char **)(self + 0x34) + entryOffset);
        void *result = ((Dummy *)obj)->f4(&sTitleAttrKey, &sNoAttrDefault);
        pushPopup(result, popupEntry[0], (void (*)())drawPopupFrameAndMessage, popupEntry[1]);
        entryOffset += 8;
        index++;
    }

    initValue = 0.0f;
    *(s32 *)(self + 0x94) = 0;
    index = 0;
    *(float *)(self + 0x98) = initValue;
    gateOffset = 0;
    *(u8 *)(self + 0x88) = 0;
    *(float *)(self + 0x8C) = initValue;
    *(u8 *)(self + 0x90) = 0;
    *(u8 *)(self + 0x91) = 0;
    *(u8 *)(self + 0x9C) = 1;
    while (index < *(s32 *)(self + 0xE4)) {
        gate = (char *)*(void **)(self + 0xE0) + gateOffset;
        snapPointToGround(gate);
        *(float *)(gate + 4) += *(float *)(gate + 0x38);
        if (*(s32 *)(gate + 0x34) != 0) {
            for (pointIndex = 0, gatePoint = gate + 0xC; pointIndex < 2; pointIndex++, gatePoint += 0xC)
                snapPointToGround(gatePoint);
        }
        *(u8 *)(gate + 0x3C) = 1;
        if (*(s32 *)(gate + 0x34) != 0) {
            ((void (*)(void *, void *))zoneLiteOrientationUpdateThunk)(gate + 0x24, gate + 0x2C);
            setZoneLiteForceSlot(1);
        }
        gateOffset += 0x48;
        index++;
    }

    initValue = 0.0f;
    *(u8 *)(self + 0x56C) = 0;
    *(u8 *)(self + 0x56D) = 0;
    *(float *)(self + 0x574) = initValue;
    if (selectedSubtaskIndex > 0)
        RingChallengeMaster_SelectSet(0, 0, selectedSubtaskIndex - 1);
}
#pragma cplusplus reset
#pragma scheduling on

/* Return this object's +0x56C progress-reached flag. */
/* Return the challenge object's +0x56C progress-reached flag (raised by handleProgressUpdateEvent). */ u8 getChallengeProgressReached(void *challenge) {
    return *((u8 *)challenge + 0x56C);
}

/* On event type 5, while this object's stop flag (+0x56D) is still clear: set
 * the flag at +0x56C when progressValue reaches the value at +0x570, then set
 * the stop flag. */
/* On a progress-update event (type 5) while the timed run/challenge is still going (+0x56D clear): raise the progress-reached flag (+0x56C) once progressValue reaches the target at +0x570, then stop the run. */ void handleProgressUpdateEvent(void *challengeMgr, s32 eventType, s32 carIndex, s32 progressValue) {
    if (eventType == 5 && *((u8 *)challengeMgr + 0x56D) == 0) {
        if (progressValue >= *((s32 *)((char *)challengeMgr + 0x570))) {
            *((u8 *)challengeMgr + 0x56C) = 1;
        }
        *((u8 *)challengeMgr + 0x56D) = 1;
    }
}

#pragma cplusplus on
#pragma push
#pragma processor 750
// Per-frame update of the gate-challenge subtask.  In its scoring phase (f7()==0)
// it walks the player trucks and the active gates, scoring a pass when a truck
// crosses a gate with enough speed in the gate's direction or comes within range;
// once the elapsed clock (+0x98) passes the limit (+0x84) it raises the stop flag
// (+0x56D).  The other phase resets the trucks and advances the challenge step.
extern "C" void GateChallenge_updateWithTimeout(void *challengeMgr) {
    s32 carIndex,gateIndex;
    int *carTable;
    u8 *mgr=(u8 *)challengeMgr;
    u8 *gate;
    int *resetCarTable;
    s32 gateOffset;
    u8 *car,*carGateFlags,*uiState;
    f32 velocity[2],length,scale;
    f32 minAlignment,one,minSpeedSq;
    f32 dirX,dirY;
    /* The time limit was reached: stop the challenge before anything else. */
    if (((*(f32 *)(mgr+0x98)>*(f32 *)(mgr+0x84))&1)!=0) mgr[0x56D]=1;
    if (isDebugModeEnabled()==0) tryShowPopup(8,0);
    if (((Dummy_801638A0 *)mgr)->f7()==0) {
        one=lbl_80561840; minAlignment=lbl_80561854; minSpeedSq=lbl_80561850;
        for (carIndex=0,carTable=gCarTable;carIndex<getDeitySlotCount();carTable++,carIndex++) {
            car=(u8 *)*carTable;
            if (*(u32 *)(car+0x10)!=CAR_TAG_PLAYER_CAR) continue;
            for (gateIndex=0,gateOffset=0;gateIndex<*(s32 *)(mgr+0xE4);gateOffset+=0x48,gateIndex++) {
                gate=(u8 *)*(s32 *)(mgr+0xE0)+gateOffset;
                if (!gate[0x3C]) continue;
                if (*(s32 *)(gate+0x34)) {
                    if (isPointInsideBound(car,*(s32 *)(gate+0x34))) {
                        carGateFlags=gate+carIndex;
                        if (!carGateFlags[0x3D]) {
                            velocity[0]=*(f32 *)(car+0x118);
                            velocity[1]=*(f32 *)(car+0x120);
                            length=velocity[0]*velocity[0]+velocity[1]*velocity[1];
                            if (length>minSpeedSq) {
                                length=(f32)mslSqrt(length);
                                dirY=*(f32 *)(gate+0x30);
                                scale=one/length;
                                dirX=*(f32 *)(gate+0x2C);
                                velocity[0]*=scale;
                                velocity[1]*=scale;
                                if (velocity[0]*dirX+velocity[1]*dirY>minAlignment) {
                                    ++*(s32 *)(mgr+0x94);
                                    gate[0x3C]=0;
                                    uiState=*(u8 **)(mgr+0xDC);
                                    uiState[0x49]=1; uiState[0x4B]=0; uiState[0x4A]=0;
                                }
                            }
                        }
                        carGateFlags[0x3D]=1;
                        break;
                    } else if (gate[0x3C]) (gate+carIndex)[0x3D]=0;
                } else if (PSVECSquareDistance(gate,car+0x60)<*(f32 *)(mgr+0xCC)**(f32 *)(mgr+0xCC)) {
                    ++*(s32 *)(mgr+0x94);
                    gate[0x3C]=0;
                    uiState=*(u8 **)(mgr+0xDC);
                    uiState[0x49]=1; uiState[0x4B]=0; uiState[0x4A]=0;
                    break;
                }
            }
        }
        *(f32 *)(mgr+0x98)+=lbl_80561858;
        if (*(f32 *)(mgr+0x98)>=*(f32 *)(mgr+0x84)) ((Dummy_801638A0 *)mgr)->f22(3);
        if (*(s32 *)(mgr+0x94)>=*(s32 *)(mgr+0x80)&&mgr[0x9C]) {
            ((Dummy_801638A0 *)mgr)->f22(1);
            mgr[0x88]=1;
        }
    } else {
        if ((f32)__fabs(*(f32 *)(mgr+0x8C))<=s_floatEpsilon[0]) {
            copyCameraSourceState(0);
            for (carIndex=0,resetCarTable=gCarTable;carIndex<getDeitySlotCount();resetCarTable++,carIndex++) {
                Dummy_801638A0 *manager=(Dummy_801638A0 *)getArenaMaster();
                manager->f35((void *)*resetCarTable,carIndex);
            }
        }
        *(f32 *)(mgr+0x8C)+=lbl_80561858;
        if (mgr[0x90]) {
            if (((Dummy_801638A0 *)mgr)->f8()&&selectedSubtaskIndex==getUnlockedChallengeLevelCount()) {
                s32 prevStep=sTutorialLevelValue;
                lbl_8055E2DC=1;
                lbl_8055A0B4=prevStep;
                sTutorialLevelValue=prevStep+1;
            } else lbl_8055E2DC=0;
            selectedSubtaskIndex=0;
            if (*(s32 *)(sItemRegistry+4)>0) restartPhysicsFade();
        }
    }
}
#pragma pop

#pragma push
#pragma processor 750
#pragma cplusplus on
// Draws the countdown-timer HUD.  While the timed run is still going (the flag at
// +0x56D clear), play time has passed the object's own delay (vtable slot 0x34)
// and the run has not ended (vtable slot 0x28): it shows the "timer_art" graphic
// and the "timer_title" caption and writes the time left -- the target time at
// +0x84 minus the time run at +0x98 -- into the "timer" text element.
// Returns 0 so the HUD object stays on the draw list.
/* Draw the countdown-timer HUD (art, title caption and time-left text) while the timed run is active; returns 0 to stay on the draw list. */ extern "C" s32 drawCountdownTimerHud(void *hudObj) {
    class HudObject {
    public:
        virtual void m08(); virtual void m0C(); virtual void m10(); virtual void m14();
        virtual void m18(); virtual void m1C(); virtual void m20(); virtual void m24();
        virtual s32 isOver();   // vtable slot 0x28: the run has already ended
        virtual void m2C(); virtual void m30();
        virtual f32 getDelay(); // vtable slot 0x34: seconds of play before the timer shows
    };
    class UiManager {
    public:
        virtual void m08();
        virtual void *getText(const char *); // vtable slot 0xC: named text element
        virtual void *getArt(const char *);  // vtable slot 0x10: named graphic element
    };
    char timeStr[0x14];
    HudObject *obj = (HudObject *)hudObj;
    f32 playTime;
    if (*((u8 *)hudObj + 0x56D) == 0) { // timer not stopped
        playTime = sCurrentGameTime; // seconds played so far
        if (playTime > obj->getDelay()) {
            if (obj->isOver() == 0) {
                drawArtPanel((s32)((UiManager *)sUiManager)->getArt(strTimerArt), -1, sTextureTutTimer); // "timer_art"
                ((void (*)(void *))drawEntryText)(((UiManager *)sUiManager)->getText(strTimerTitle)); // "timer_title"
                formatTime(timeStr, 0x14, 3, *(f32 *)((u8 *)hudObj + 0x84) - *(f32 *)((u8 *)hudObj + 0x98));
                setUiTextRaw(sUiManager, &strTimer, &strFormatS, timeStr); // "timer": "%s"
            }
        }
        return 0;
    }
    return 0;
}
#pragma cplusplus off

#pragma cplusplus on
// Draws the tutorial/progress HUD: the top and bottom bar graphics, a status
// text line and the bar fill, picking the message from the object's state.
/* Draw the tutorial/progress HUD: top and bottom bars, a status line and bar fill whose message depends on whether the tracked objective is on, over the limit, or flagged. */ extern "C" s32 drawTutorialHud(void *hud) {
    class HudObject {
    public:
        virtual void m08(); virtual void m0C(); virtual void m10(); virtual void m14();
        virtual void m18(); virtual void m1C(); virtual void m20(); virtual void m24();
        virtual s32 isOn();
    };
    class UiManager {
    public:
        virtual void m08();
        virtual void *getText(const char *); // vtable slot 0xC: named text element
        virtual void *getBar(const char *);  // vtable slot 0x10: named bar element
    };
    char *uiNames = (char *)sUiNamePool; // table of UI element names
    s32 msgId;
    f32 screenX, screenY;
    u8 *textElem;
    u8 *barElem;
    s32 pastTarget;
    drawArtPanel((s32)((UiManager *)sUiManager)->getBar((const char *)&lbl_8055A0F8), -1, sTextureBarTop);
    drawArtPanel((s32)((UiManager *)sUiManager)->getBar((const char *)&lbl_8055A100), -1, sTextureBarBot);
    if (((HudObject *)hud)->isOn() != 0) {
        drawArtPanel((s32)((UiManager *)sUiManager)->getBar(uiNames + 0x4C8), -1, sTextureTutPass);
        setUiText(sUiManager, uiNames + 0x4D4, getLocalizedText(uiNames + 0x4E0));
        msgId = getLocalizedText(uiNames + 0x4F8);
    } else {
        drawArtPanel((s32)((UiManager *)sUiManager)->getBar(uiNames + 0x4C8), -1, sTextureTutFail);
        setUiText(sUiManager, uiNames + 0x4D4, getLocalizedText(uiNames + 0x510));
        pastTarget = *(f32 *)((u8 *)hud + 0x98) > *(f32 *)((u8 *)hud + 0x84);
        if (pastTarget) {
            msgId = getLocalizedText(uiNames + 0x560);
        } else if (*((u8 *)hud + 0x91) != 0) {
            msgId = getLocalizedText(uiNames + 0x544);
        } else {
            msgId = getLocalizedText(uiNames + 0x528);
        }
    }
    textElem = (u8 *)((UiManager *)sUiManager)->getText(uiNames + 0x57C);
    barElem = (u8 *)((UiManager *)sUiManager)->getBar(uiNames + 0x4C8);
    if (textElem != 0 && barElem != 0) {
        f32 x = *(f32 *)(textElem + 4);
        f32 y = *(f32 *)(textElem + 8);
        s32 mode = *(s32 *)(textElem + 0xC);
        f32 fill;
        f32 scale;
        gameToScreenPosition(&screenX, &screenY, mode, x, y);
        fill = *(f32 *)(barElem + 0x10) - lbl_80561860;
        scale = *(f32 *)(textElem + 0x10);
        drawWordWrappedText(*(s32 *)(textElem + 0x18), *(s32 *)(textElem + 0x14), (s32 *)&strFormatS, msgId, scale, screenX, screenY, fill);
    }
    if (*(f32 *)((u8 *)hud + 0x8C) > sFadeHalf) {
        ((UiManager *)sUiManager)->getText(uiNames + 0x110);
        drawEntryText();
    }
    return 1;
}
#pragma cplusplus off
/* Returns the challenge/timed-run object's timer-stopped flag (+0x56D):
 * 1 once the countdown has been stopped, 0 while the run is still going. */
unsigned char isTimerStopped(void *hud) {
    return *((unsigned char *)hud + 0x56D);
}

/* Second copy of the timer-stopped getter (see isTimerStopped): reads the
 * challenge/HUD object's +0x56D byte, 1 once the countdown has been stopped and
 * 0 while the timed run is still running. */
unsigned char isTimerStoppedB(void *hud) {
    return *((unsigned char *)hud + 0x56D);
}

extern void Abend_Log(const char *, const char *);
extern void MRModel_GetBoundingBoxArray(s32, f32 *);
extern s32 createSoundObject(void *, s32);
extern void *readNumberedIntPairs(void);
extern void PSVECNormalize(f32 *, f32 *);
extern void PSVECCrossProduct(f32 *, f32 *, f32 *);
extern int sscanf(const char *, const char *, ...);
extern const char lbl_8055A108[4];
extern const char lbl_8055A10C[4];
extern f32 lbl_80561864;
extern s32 mrModelCreateFromPath(const char *, s32, s32);
#pragma cplusplus on
extern "C" void fn_80163F7C(void *arg0)
{
    struct Vec2 {
        f32 x, y;
    };
    struct Vec3 {
        f32 x, y, z;
    };
    struct PointList {
        s32 count;
        s32 pad;
        Vec2 points[1];
    };
    u8 *self = (u8 *)arg0;
    u8 *base = sUiNamePool;
    const char *name = (const char *)(base + 0x588);
    s32 result = mrModelCreateFromPath(name, 0, 0);
    *(s32 *)(self + 0xA0) = result;
    if (result == -1) {
        ((void (*)(const char *, ...))Abend_Log)((const char *)(base + 0x598), name);
    } else {
        f32 bounds[6];
        f32 first, second;
        MRModel_GetBoundingBoxArray(result, bounds);
        first = bounds[5] - bounds[4];
        second = bounds[3] - bounds[2];
        first = (second > first) ? second : first;
        second = bounds[1] - bounds[0];
        first = (second > first) ? second : first;
        *(f32 *)(self + 0xCC) = first * sFadeHalf;
    }
    *(void **)(self + 0xD0) = RegisterTextureByName(base + 0x5C0, 0);
    *(s32 *)(self + 0xDC) = createSoundObject(base + 0x5D0, 1);
    *(u8 *)(self + 0xD8) = (u8)((Dummy_80163F7C_VT1 *)*(u8 **)(self + 4))->f10((const char *)(base + 0x5DC), 0);
    {
        const char *value = ((Dummy_80163F7C_VT1 *)*(u8 **)(self + 4))->f4((const char *)(base + 0x5EC), (const char *)(base + 0x5FC));
        if (sscanf(value, lbl_8055A108, (s32 *)(self + 0xD4)) != 1) {
            *(s32 *)(self + 0xD4) = -1;
        }
    }
    u8 *obj = *(u8 **)(self + 4);
    *(s32 *)(self + 0xE4) = 0;
    if (obj != 0) {
        s32 keyResult = ((Dummy_80163F7C_VT1 *)obj)->f21(lbl_8055A10C);
        if (((u32)(-keyResult | keyResult)) >> 31) {
            s32 entryIndex = *(s32 *)(self + 0xE4);
            u8 *out = *(u8 **)(self + 0xE0) + entryIndex * 0x48;
            *(s32 *)(self + 0xE4) = entryIndex + 1;
            ((Dummy_80163F7C_VT3 *)obj)->f21(lbl_8055A10C, entryIndex, *(void **)(self + 0xE0));
            PointList *table = (PointList *)readNumberedIntPairs();
            *(PointList **)(out + 0x34) = table;

            Vec3 cross;
            Vec3 vecB;
            Vec3 vecA;
            Vec2 v0;
            Vec2 v2;
            Vec2 p1;
            Vec2 p0;
            Vec2 diff;

            s32 bestIndex = -1;
            f32 best = -999.0f;
            Vec2 *points = table->points;
            for (s32 i = 1; i <= table->count; i++) {
                s32 n = *(volatile s32 *)&table->count;
                s32 next = i % n;
                s32 prev = (i - 1) % n;
                diff.y = points[prev].y - points[next].y;
                diff.x = points[prev].x - points[next].x;
                f32 lenSq = diff.x * diff.x + diff.y * diff.y;
                if (lenSq > best) {
                    best = lenSq;
                    bestIndex = i;
                }
            }

            {
                s32 idx0 = (bestIndex - 1) % *(volatile s32 *)&table->count;
                *(f32 *)(out + 0x0C) = table->points[idx0].x;
                *(f32 *)(out + 0x10) = 0.0f;
                *(f32 *)(out + 0x14) = table->points[idx0].y;
                p0.x = *(f32 *)(out + 0x0C);
                p0.y = *(f32 *)(out + 0x14);
            }
            {
                PointList *t1 = *(PointList **)(out + 0x34);
                s32 idx1 = bestIndex % t1->count;
                *(f32 *)(out + 0x18) = t1->points[idx1].x;
                *(f32 *)(out + 0x1C) = 0.0f;
                *(f32 *)(out + 0x20) = t1->points[idx1].y;
                p1.x = *(f32 *)(out + 0x18);
                p1.y = *(f32 *)(out + 0x20);
            }

            *(f32 *)(out + 0x24) = (p0.x + p1.x) * 0.5f;
            *(f32 *)(out + 0x28) = (p0.y + p1.y) * 0.5f;

            v0.x = p0.x - p1.x;
            v0.y = p0.y - p1.y;
            {
                PointList *t2 = *(PointList **)(out + 0x34);
                s32 idx2 = (bestIndex + 1) % t2->count;
                v2.x = t2->points[idx2].x - p1.x;
                v2.y = t2->points[idx2].y - p1.y;
            }

            vecA.x = v2.x;
            vecA.y = 0.0f;
            vecA.z = v2.y;
            vecB.x = v0.x;
            vecB.y = 0.0f;
            vecB.z = v0.y;
            PSVECNormalize(&vecA.x, &vecA.x);
            PSVECNormalize(&vecB.x, &vecB.x);
            PSVECCrossProduct(&vecA.x, &vecB.x, &cross.x);

            if (cross.y > 0.0f) {
                *(f32 *)(out + 0x2C) = p0.x - *(f32 *)(out + 0x24);
                *(f32 *)(out + 0x30) = p0.y - *(f32 *)(out + 0x28);
            } else {
                *(f32 *)(out + 0x2C) = p1.x - *(f32 *)(out + 0x24);
                *(f32 *)(out + 0x30) = p1.y - *(f32 *)(out + 0x28);
            }

            {
                f32 tmp = *(f32 *)(out + 0x2C);
                *(f32 *)(out + 0x2C) = -*(f32 *)(out + 0x30);
                *(f32 *)(out + 0x30) = tmp;
                f32 nx = *(f32 *)(out + 0x2C);
                f32 ny = *(f32 *)(out + 0x30);
                f32 invLen = 1.0f / (f32)mslSqrt(nx * nx + ny * ny);
                *(f32 *)(out + 0x2C) *= invLen;
                *(f32 *)(out + 0x30) *= invLen;
            }

            *(u8 *)(out + 0x3D) = 0;
            *(u8 *)(out + 0x3E) = 0;
            *(u8 *)(out + 0x3F) = 0;
            *(u8 *)(out + 0x40) = 0;
            *(u8 *)(out + 0x41) = 0;
            *(u8 *)(out + 0x42) = 0;
            *(u8 *)(out + 0x43) = 0;
            *(u8 *)(out + 0x44) = 0;
            *(u8 *)(out + 0x3C) = 1;
            *(s32 *)(self + 0x80) += 1;
        }
    }
}
#pragma cplusplus off
/* Release the beam object's resources: free each entry's point table, destroy its sound sub-object, release its texture and model handles. */
int releaseBeamObjectResources(void *beamObject) {
    extern void freeRingAllocBlock(int);
    extern void releaseTextureRef(int);
    extern void MRModel_ReleaseModel(int);
#pragma cplusplus on
    struct DeletableObject {
        virtual void destroy(int);
    };
#pragma cplusplus off
    int entryOffset = 0;
    int entryIndex = 0;
    void *object;
    while (entryIndex < *((int *)((char *)beamObject + 0xE4))) {
        int pointTable;
        int *entry;
        object = *((void **)((char *)beamObject + 0xE0));
        entry = (int *)((char *)object + entryOffset);
        pointTable = entry[0x34 / 4];
        if (pointTable != 0) {
            freeRingAllocBlock(pointTable);
        }
        entryOffset += 0x48;
        entryIndex += 1;
    }
    object = *((void **)((char *)beamObject + 0xDC));
    if (object != 0) {
        ((struct DeletableObject *)object)->destroy(1);
    }
    releaseTextureRef(*((int *)((char *)beamObject + 0xD0)));
    MRModel_ReleaseModel(*((int *)((char *)beamObject + 0xA0)));
}
/* True while the fade/elapsed value at +0x8C is below the halfway point (sFadeHalf = 0.5). */
/* True while the object's fade value at +0x8C is below the halfway point (sFadeHalf = 0.5). */ int isFadeBelowHalf(void *hudObject) {
    return *((float *)((char *)hudObject + 0x8C)) < sFadeHalf;
}

#pragma cplusplus on
extern "C" void buildTipsViewMatrix(int *, float *);
extern "C" void Camera_SetViewMatrix(int *, int, float);
extern "C" void queuePlayerGameOverride(int, int);
#pragma cplusplus on
/* Drive the tips overlay camera: once the active tip has been on screen for kTipsViewDelay, build and apply its view matrix and queue the show event (0x15); otherwise queue the keep-hidden event (0x20). */ extern "C" void updateTipsCamera(void *tipsObject) {
    /* If object is active, trigger event 0x15 or 0x20 based on elapsed time threshold. */
    int viewMatrix[12];
    float viewAngle;

    if (((Dummy_801638A0 *)tipsObject)->f7() != 0) {
        if ((sCurrentGameTime - *((float *)((char *)tipsObject + 0xC))) > kTipsViewDelay) {
            buildTipsViewMatrix(viewMatrix, &viewAngle);
            Camera_SetViewMatrix(viewMatrix, 0, viewAngle);
            queuePlayerGameOverride(0x15, -1);
            return;
        }
        queuePlayerGameOverride(0x20, -1);
    }
}
#pragma cplusplus off
extern s32 fn_802A96E8(void *, s32, s32, s32, s32);
extern s32 setDrawListColor(s32);
extern s32 setLightAmbientColor(s32);
#pragma use_lmw_stmw off
/* Draw each active entry's sprite when the object is initialized and drawing is enabled. */
/* With the draw-list color/ambient forced, draw a 2-point beam effect (fn_802A96E8) for each active entry whose point table is set and whose drawing flag (+0xD8) is enabled, then restore both states. */ void drawEntryBeams(void *object, s32 arg1) {
    s32 entryOffset;
    s32 savedColorState;
    s32 savedDrawState;
    s32 i;
    void *entry;

    savedColorState = setDrawListColor(-0x100);
    savedDrawState = setLightAmbientColor(0);
    if (*(s32 *)((char *)object + 0xA0) != -1) {
        i = 0;
        entryOffset = 0;
        while (i < *(s32 *)((char *)object + 0xE4)) {
            entry = (char *)*(void **)((char *)object + 0xE0) + entryOffset;
            if (*(u8 *)((char *)entry + 0x3C) != 0 && *(s32 *)((char *)entry + 0x34) != 0 && *(u8 *)((char *)object + 0xD8) != 0) {
                fn_802A96E8((char *)entry + 0xC, 2, *(s32 *)((char *)object + 0xD4), *(s32 *)((char *)object + 0xD0), 0);
            }
            entryOffset += 0x48;
            i++;
        }
    }
    setDrawListColor(savedColorState);
    setLightAmbientColor(savedDrawState);
}
#pragma use_lmw_stmw reset
extern s32 sTitleAttrKey;
extern s32 sNoAttrDefault;
extern u8 gTutorialSkipSound;
/* Handle special key/button inputs (0x58, 0x1B) when a timer/value at +0x8C is above threshold; sets flags and returns nonzero on handled input. */
/* Handle tutorial-level confirm/skip input once the level has faded in past half (sFadeHalf): button 0x58 marks the level confirmed (+0x90) and button 0x1B suppresses the completion dash sound; returns 1 when the input was handled. */ s32 handleTutorialLevelInput(void *level, s32 button) {
    if (*(float *)((char *)level + 0x8C) > sFadeHalf) {
        if (button == 0x58) {
            if (*(u8 *)((char *)level + 0x90) != 0)
                gTutorialSkipSound = 1;
            *(u8 *)((char *)level + 0x90) = 1;
            return 1;
        }
        if ((u32)button == 0x1B)
            return (gTutorialSkipSound = 1, 1);
    }
    return 0;
}

/* Return nonzero once the tutorial HUD's elapsed value (+0x98) has passed its limit (+0x84). */ s32 hudTimerPastLimit(void *hudObj) {
    /* HUD timer: true once the elapsed value (+0x98) has passed its limit (+0x84). */
    return *(float *)((char *)hudObj + 0x98) > *(float *)((char *)hudObj + 0x84);
}

extern void *getQuietValueFile(void *);
extern void releaseValueFile(void *);
extern void boundedSprintf(char *, s32, const char *, s32);
extern s32 fn_80146C2C(s32, s32);
extern char tutorialCmdValueFileName[];
extern const char lbl_8055A110, lbl_8055A118;

#pragma cplusplus on
/* The scene's named parameter list: hasName (vtable slot 1) says whether a name
   is in it, getValue (slot 3) hands back the object stored under it. */
struct TutorialParamNameList {
    virtual void slot0();
    virtual s32 hasName(const char *);
    virtual void slot2();
    virtual void *getValue(const char *);
};
/* The "tutcmd.val" table loaded by getQuietValueFile.  Its first virtual turns one
   of the parameter list's value objects into the collection of items that
   value names; fn_80146C2C builds a value object out of such a collection for
   the screen that asked. */
struct TutorialValueTable {
    virtual void *getCollection(void *value);
};
/* buildTutorialValueEntries's object: the parameter list its names are read
   out of, and the (description, value) table it builds from them. */
struct TutorialEntriesState {
    u8 pad0[4];
    void *list;
    u8 pad8[0x2C];
    void *entries;
    s32 entryCount;
};
/* One entry of that table: the "desc<N>" object, and the value object its
   "lyt<N>" name resolves to (0 when it has none). */
struct TutorialValueEntry {
    void *object;
    s32 value;
};
#pragma cplusplus on
/* Build a tutorial object's (description, value) table from the scene's named parameters: scan desc<N>/lyt<N> names, resolve each value through the tutcmd.val table, and clamp the table to the entries present. */ extern "C" void buildTutorialValueEntries(void *state) {
    /* Build this object's (description, value) table out of the scene's named
     * parameter list.  "desc1", "desc2", ... in the list are the descriptions;
     * their number is found by looking for the first "desc<N>" the list does
     * not have.  An entry that also has a "lyt<N>" parameter gets a value as
     * well: the name that "lyt<N>" holds is looked up in the "tutcmd.val"
     * value table, and the collection it resolves to is turned into a value
     * object owned by the current screen (sValueScreen) and stored next to the
     * description.  The value table is released again on the way out. */
    TutorialEntriesState *self = (TutorialEntriesState *)state;
    char paramName[0x10];
    TutorialValueEntry *entry;
    s32 descCount;
    void *valueTable;
    s32 i;

    self->entryCount = 0;
    valueTable = getQuietValueFile(tutorialCmdValueFileName); /* "tutcmd.val" */
    descCount = 0;
    do {
        descCount++;
        /* name = "desc<count>" */
        ((void (*)(char *, s32, const char *, ...))boundedSprintf)(paramName, 0x10, (const char *)&lbl_8055A110, descCount);
    } while (((TutorialParamNameList *)self->list)->hasName(paramName) != 0);

    i = 0;
    while (i < descCount - 1) {
        s32 index = i + 1;
        entry = &((TutorialValueEntry *)self->entries)[self->entryCount++];
        /* name = "desc<index>": the entry's description object */
        ((void (*)(char *, s32, const char *, ...))boundedSprintf)(paramName, 0x10, (const char *)&lbl_8055A110, index);
        entry->object = ((TutorialParamNameList *)self->list)->getValue(paramName);
        /* name = "lyt<index>": the name of the value table entry, if any */
        ((void (*)(char *, s32, const char *, ...))boundedSprintf)(paramName, 0x10, (const char *)&lbl_8055A118, index);
        entry->value = 0;
        if (((TutorialParamNameList *)self->list)->hasName(paramName) != 0) {
            void *value = ((TutorialParamNameList *)self->list)->getValue(paramName);
            if (valueTable != 0) {
                void *collection = ((TutorialValueTable *)valueTable)->getCollection(value);
                if (collection != 0)
                    entry->value = fn_80146C2C(sValueScreen, (s32)collection);
            }
        }
        i++;
    }
    if (valueTable != 0)
        releaseValueFile(valueTable);
}
/* Release the value objects that buildTutorialValueEntries stored in this object's
 * entry table: hand each non-null value to the first virtual method of its class
 * with the release flag 1, then reset the entry count. */
extern "C" void releaseTutorialValueEntries(void *state) {
    struct ValueObject {
        virtual void release(s32 flag);
    };
    TutorialEntriesState *self = (TutorialEntriesState *)state;
    TutorialValueEntry *entry;
    s32 offset;
    s32 index;
    void *object;

    offset = 0;
    index = 0;
    while (index < self->entryCount) {
        entry = (TutorialValueEntry *)((char *)self->entries + offset);
        object = (void *)entry->value;
        if (object != 0) {
            if (object != 0) {
                ((ValueObject *)object)->release(1);
            }
        }
        offset += 8;
        index += 1;
    }
    self->entryCount = 0;
}
#pragma cplusplus off
/* Default predicate for this path/route object: it has no state to test,
   so it always reports success (true). */
/* Default predicate stub for this path/route object: no state to test, so it always reports true. */ BOOL alwaysTruePredicateStub(void) {
    return TRUE;
}

/* Start this object's timer if it is not running yet: record the id and the
   current play time (sCurrentGameTime, seconds played), then mark it active. */
/* Start this object's timer if it is not running yet: record the id and the current play time (sCurrentGameTime), then mark it active. */ void startTimerIfIdle(void *timer, s32 id) {
    if (*(u8 *)((char *)timer + 0x10) == 0) {
        *(s32 *)((char *)timer + 8) = id;
        *(u8 *)((char *)timer + 0x10) = 1;
        *(float *)((char *)timer + 0xC) = sCurrentGameTime;
    }
}

/* Reads float element 'index' from the array at offset 0x14 of 'base' into *out; returns 1 on success. */
/* Copy element `elementIndex` of the float array at `arrayBase` + 0x14 into *outValue; returns 1 (success). */ s32 getFloatParam(s32 arrayBase, void *outValue, s32 elementIndex) {
    *(float *)outValue = *(float *)(0x14 + arrayBase + (elementIndex << 2));
    return 1;
}

#pragma cplusplus on
struct Vec2_648 { float x; float y; };
struct MathVec2_648 {
    float x;
    float y;
    MathVec2_648() {}
    MathVec2_648(float x_, float y_) : x(x_), y(y_) {}
    MathVec2_648 &operator=(const MathVec2_648 &o) {
        *(double *)this = *(const double *)&o;
        return *this;
    }
    MathVec2_648 operator-(const MathVec2_648 &o) const {
        return MathVec2_648(x - o.x, y - o.y);
    }
    float LengthSq() const {
        return x * x + y * y;
    }
    static MathVec2_648 Lerp(const MathVec2_648 &a, const MathVec2_648 &b, float t) {
        return MathVec2_648(a.x + t * (b.x - a.x), a.y + t * (b.y - a.y));
    }
    static float LerpF(float a, float b, float t) {
        return a + t * (b - a);
    }
    static float LerpFRef(const float &a, const float &b, float t) {
        return a + t * (b - a);
    }
    static float EdgeLenSq(const MathVec2_648 *pts, s32 i) {
        return MathVec2_648(pts[i].x - pts[i + 1].x, pts[i].y - pts[i + 1].y).LengthSq();
    }
    static s32 FindLongest(const MathVec2_648 *pts) {
        s32 best = 2;
        float bestLen = MathVec2_648(pts[2].x - pts[0].x, pts[2].y - pts[0].y).LengthSq();
        for (s32 i = 0; i < 2; i++) {
            float d = EdgeLenSq(pts, i);
            if (d > bestLen) {
                bestLen = d;
                best = i;
            }
        }
        return best;
    }
    static void AssignMid(MathVec2_648 &dst, float x, float y) {
        dst = MathVec2_648(x, y);
    }
    static void AssignMidWrap(MathVec2_648 &dst, float x, float y) {
        AssignMid(dst, x, y);
    }
};
struct ObjInner_648 {
    virtual void i0(); virtual void i1(); virtual void i2(); virtual void i3();
    virtual void i4(); virtual void i5(); virtual void i6(); virtual void i7();
    virtual void i8(); virtual void i9(); virtual void i10(); virtual void i11();
    virtual void i12(); virtual void i13(); virtual void i14(); virtual void i15();
    virtual void i16(); virtual void i17(); virtual void i18(); virtual void i19();
    virtual void i20(); virtual void *i21(char *);
};
struct Obj2_648 {
    virtual void o0(); virtual void o1(); virtual void o2(); virtual void o3();
    virtual void o4(); virtual void o5(); virtual void o6(); virtual void o7();
    virtual float o8(char *, float); virtual void o9(); virtual s32 o10(char *, s32);
    virtual void o11(); virtual void o12(); virtual Vec2_648 o13(char *);
};
struct Mgr_648 {
    virtual void m0(); virtual s32 m1(s32);
};
#pragma cplusplus off
extern void *constructPathFollower(void *);
extern void *destroySubobject(void *, s32);
extern void fn_801355C0(void *, void *, s32, void *, s32);
extern s32 setPathFollowerResource(void *, s32);
extern void *getSceneCallbackSingleton(void);
extern void setupGroundCameraFrame(void *, void *, void *);
extern char STR_PLACE_FORMAT[];
extern char STR_ON_RACINGLINE[];
extern char STR_BOUND_FORMAT;
extern char STR_SPEED;
extern float lbl_80561840;
extern float lbl_8056186C;
extern void *constructPathFollower(void *);
extern void *destroySubobject(void *, s32);
extern void fn_801355C0(void *, void *, s32, void *, s32);
extern s32 setPathFollowerResource(void *, s32);
extern void *getSceneCallbackSingleton(void);
extern void setupGroundCameraFrame(void *, void *, void *);
extern char STR_PLACE_FORMAT[];
extern char STR_ON_RACINGLINE[];
extern char STR_BOUND_FORMAT;
extern char STR_SPEED;
extern float lbl_80561840;
extern float lbl_8056186C;
#pragma opt_common_subs reset
#pragma cplusplus on
extern "C" s32 setupCameraAtPlace(void *manager, void *camera, s32 placeIndex)
{
  struct State
  {
    void *node;
    float frac;
    s32 id;
  };
  char pathFollower[0x40];
  MathVec2_648 pts[3];
  char placeName[0x10];
  State state;
  char boundName[0x10];
  MathVec2_648 pos;
  MathVec2_648 dir;
  MathVec2_648 copy;
  void *place;
  void *scalePtr;
  s32 i;
  MathVec2_648 *p;
  s32 best;
  float len;
  float inv;
  void *node;
  float speed;
  float scale;
  scalePtr = ((char *) manager) + (placeIndex * 4);
  *((float *) (((char *) scalePtr) + 0x14)) = lbl_80561848;
  if ((*((void **) (((char *) manager) + 4))) != 0)
  {
    ((void (*)(char *, s32, const char *, ...)) boundedSprintf)(placeName, 0x10, STR_PLACE_FORMAT, placeIndex);
    place = ((ObjInner_648 *) (*((void **) (((char *) manager) + 4))))->i21(placeName);
    if (place != 0)
    {
      pos.x = lbl_80561848;
      pos.y = lbl_80561848;
      dir.x = lbl_80561848;
      dir.y = lbl_80561848;
      p = pts;
      i = 0;
      do
      {
        ((void (*)(char *, s32, const char *, ...)) boundedSprintf)(boundName, 0x10, (char *) (&STR_BOUND_FORMAT), i);
        Vec2_648 ret = ((Obj2_648 *) place)->o13(boundName);
        p->x = ret.x;
        p->y = ret.y;
        p++;
        i++;
      }
      while (i < 3);
      best = MathVec2_648::FindLongest(pts);
      {
        s32 i1 = (best + 1) % 3;
        MathVec2_648::AssignMidWrap(
          copy,
          MathVec2_648::LerpF(pts[best].x, pts[i1].x, 0.5f),
          MathVec2_648::LerpF(pts[best].y, pts[i1].y, 0.5f)
        );
        pos.x = copy.x;
        pos.y = copy.y;
        dir.x = pts[(best + 2) % 3].x - copy.x;
        dir.y = pts[(best + 2) % 3].y - copy.y;
      }
      len = (float) mslSqrt((dir.x * dir.x) + (dir.y * dir.y));
      inv = lbl_80561840 / len;
      dir.x = dir.x * inv;
      dir.y = dir.y * inv;
      if (((Obj2_648 *) place)->o10(STR_ON_RACINGLINE, 1) != 0)
      {
        constructPathFollower(pathFollower);
        setPathFollowerResource(pathFollower, ((Mgr_648 *) getSceneCallbackSingleton())->m1(0));
        state.node = 0;
        state.id = 0x2710;
        state.frac = lbl_80561848;
        fn_801355C0(pathFollower, &pos, 0, &state, 0);
        node = state.node;
        pos.x = MathVec2_648::LerpF(*((float *) node), *((float *) (*((void **) (((char *) node) + 0x14)))), state.frac);
        pos.y = MathVec2_648::LerpF(*((float *) (((char *) node) + 4)), *((float *) (((char *) (*((void **) (((char *) node) + 0x14)))) + 4)), state.frac);
        dir.x = MathVec2_648::LerpF(*((float *) (((char *) node) + 8)), *((float *) (((char *) (*((void **) (((char *) node) + 0x14)))) + 8)), state.frac);
        dir.y = MathVec2_648::LerpF(*((float *) (((char *) node) + 0xC)), *((float *) (((char *) (*((void **) (((char *) node) + 0x14)))) + 0xC)), state.frac);
        len = (float) mslSqrt((dir.x * dir.x) + (dir.y * dir.y));
        inv = lbl_80561840 / len;
        dir.x = dir.x * inv;
        dir.y = dir.y * inv;
        destroySubobject(pathFollower, -1);
      }
      setupGroundCameraFrame(camera, &pos, &dir);
      speed = ((Obj2_648 *) place)->o8((char *) (&STR_SPEED), lbl_80561848);
      scale = lbl_8056186C * speed;
      *((float *) (((char *) camera) + 0x30)) = (*((float *) (((char *) camera) + 0x18))) * scale;
      *((float *) (((char *) camera) + 0x34)) = (*((float *) (((char *) camera) + 0x1C))) * scale;
      *((float *) (((char *) camera) + 0x38)) = (*((float *) (((char *) camera) + 0x20))) * scale;
      *((float *) (((char *) scalePtr) + 0x14)) = scale;
      return 1;
    }
  }
  return 0;
}
#pragma cplusplus off
#pragma opt_common_subs reset
extern f32 lbl_80561870;
extern f32 getFiveConstant(void);
/* Trivial getter for the fixed float constant 5.0f stored in the read-only
 * .sdata2 global lbl_80561870 (no project callers; referenced via a table). */
f32 getFiveConstant(void) {
    return lbl_80561870;
}

#pragma cplusplus on
/* Set the "title" attribute to the empty default string on the interface object held at +4. */ extern "C" void setEmptyTitleAttr(void *owner) {
    /* Invoke virtual method f4 (vtable slot 0x18) on the interface object held at +4, passing "title" and the empty string. */
    Obj_80164CDC *obj = *(Obj_80164CDC **)((char *)owner + 4);
    obj->f4(&sTitleAttrKey, &sNoAttrDefault);
}
#pragma cplusplus off
extern int fn_80128668(void);
/* CodeWarrior deleting-destructor helper: free the object via the C++ deallocator (MemFreeRing source 3) when the delete flag is positive, then return it. */ int deleteGateChallengeObjectIfRequested(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Reset the challenge level-select menu (struct LevelSelectMenu): nothing confirmed/done, no popup shown, selection defaulted to the first entry. */ void resetLevelSelectMenu(void *menu) {
    /* Reset the challenge level-select menu: nothing confirmed/done, no popup
     * shown, and selection defaulted to the first entry. */
    *(int *)((char *)menu + 8) = 1;
    *(u8 *)((char *)menu + 4) = 0;
    *(u8 *)((char *)menu + 5) = 0;
    *(u8 *)((char *)menu + 6) = 0;
    *(u8 *)((char *)menu + 7) = 0;
}

/* Empty virtual at slot +0x10 of the challenge level-select menu vtable lbl_8032F790, before the empty slots at +0x14/+0x18; reached only through the vtable. */
/* Empty virtual at slot +0x10 of the challenge level-select menu vtable lbl_8032F790; reached only through the vtable. */ void levelSelectMenuNoopSlot0x10(void) {

}

/* Empty stub (no-op placeholder among the popup/menu helpers). */
/* Empty no-op stub among the popup/menu helper stubs (siblings levelSelectMenuNoopSlot0x10, levelSelectMenuNoopSlot0x18); reached only through a data/vtable reference, does nothing. */ void popupMenuNoopStub(void) {
}

/* Empty stub. */
/* Empty virtual at slot +0x18 of the challenge level-select menu vtable lbl_8032F790, after the two empty slots at +0x10/+0x14; reached only through the vtable. */ void levelSelectMenuNoopSlot0x18(void) {

}

extern void setTruckBrakeValue(void *, f32);
extern void setTruckSteeringField25E0(void *, f32);
extern void setTruckFloat25DC(void *, f32);
extern void setNodeTransformAndVectors(void *, u32 *, f32 *, f32 *);
extern void requestPhysicsMode(int, int);
extern void startDspIfIdle(void);
extern f32 lbl_80561878;
extern f32 lbl_80561874;
extern f64 lbl_80561880;
extern s32 gCarCount;

/* The challenge step the player is on: the goals met when it started, and the
 * number of met goals that finishes it.  countMandatoryChallengeGoals counts the mandatory goals
 * met so far, so [challenge_step_min, challenge_step_max) means "still on this
 * step"; the challenge screens advance it with challenge_step_min =
 * challenge_step_max++ (GateChallenge_update and friends). */
#define challenge_step_min lbl_8055A0B4
#define challenge_step_max sTutorialLevelValue
/* The car table: one pointer per vehicle of the race (each carries its FourCC
 * tag at +0x10), and how many entries are in use. */
#define car_table gCarTable
#define car_count gCarCount
/* The challenge sub-task list (data pointer, count, capacity and an inline
 * array of pointers -- see initContestEntryList), and the entry the player picked, which
 * the manager makes its current sub-task (sCurrentContestEntry). */
#define subtask_list sItemRegistry
#define selected_subtask_index selectedSubtaskIndex

/* The challenge level-select menu sub-task (vtable lbl_8032F790): the fields
 * resetLevelSelectMenu resets, initChallengeLevelSelectMenu seeds and handleMenuNavigationInput edits from menu input. */
struct LevelSelectMenu {
    /* 0x00 */ void *vtable;
    /* 0x04 */ u8 confirmed;   /* the player confirmed the selection */
    /* 0x05 */ u8 done;        /* the menu is over (slots 0x24..0x2C answer it) */
    /* 0x06 */ u8 unk06;       /* input mode; handleMenuNavigationInput takes the other branch */
    /* 0x07 */ u8 popupShown;  /* help popup 8 has been asked for */
    /* 0x08 */ s32 selection;  /* the entry picked, 1..count of the sub-task list */
};
/* The literals the compiler pooled in .sdata2 for this function. */
#define FLOAT_ONE lbl_80561840  /* 1.0f */
#define FLOAT_ZERO lbl_80561848 /* 0.0f */
#pragma scheduling invalid_target
/* One update of the challenge level-select menu (vtable lbl_8032F790 keeps this
 * at slot 0x1C).  While the mandatory goals met so far sit inside the challenge
 * step the player is on, the menu asks for help popup 8 once, its byte +7
 * recording the request.  It then parks every vehicle of the car table: the
 * three physics floats at +0x25DC/+0x25E0/+0x25E4 go to 0, 0 and 1, and the
 * vehicle's transform block (+0x3C..+0x68, a 3x3 matrix and the anchor vector
 * added to it) is handed back through setNodeTransformAndVectors with the anchor set to
 * (0, 999 + 20 * index, 0) and the two vectors kept at +0x118 and +0x124
 * cleared, so the trucks sit out of the way, 20 apart, while the menu is up.
 * With a choice confirmed (byte +4) the menu clears that flag, marks itself
 * done, hands the picked entry to the manager (selected_subtask_index) and
 * starts the fade out: a mode-2 switch with the fade flag for an entry of the
 * sub-task list, the plain fade for the last one. */
/* One update of the challenge level-select menu: park the vehicles, ask for help popup 8 once, and on confirmation record the choice and start the fade out. */ void updateChallengeLevelSelectMenu(void *menu, s32 unused) {
    struct MtxHead { u32 word[8]; };
    /* the transform block of +0x3C..+0x68 split where the source split it: the
     * first eight words, then the ninth word and the three anchor floats */
    struct Work { f32 vec124[3]; f32 vec118[3]; struct MtxHead mtxHead; u32 mtxTail[4]; } work;
    register u32 anchorY;
    register u32 anchorX;
    register int *carSlot;
    register int carIndex;
    register void *car;
    if (challenge_step_min <= countMandatoryChallengeGoals()) {
        if (challenge_step_max > countMandatoryChallengeGoals()) {
            if (((struct LevelSelectMenu *)menu)->popupShown == 0) {
                tryShowPopup(8, 1);
                ((struct LevelSelectMenu *)menu)->popupShown = 1;
            }
        }
    }
    for (carSlot = car_table, carIndex = 0; carIndex < car_count; carSlot++, carIndex++) {
        car = (void *)*carSlot;
        setTruckBrakeValue(car, FLOAT_ONE);
        setTruckSteeringField25E0(car, FLOAT_ZERO);
        setTruckFloat25DC(car, FLOAT_ZERO);
        work.mtxHead = *(struct MtxHead *)((u8 *)car + 0x3C);
        work.mtxTail[0] = *(u32 *)((u8 *)car + 0x5C);
        anchorX = *(volatile u32 *)((u8 *)car + 0x60);
        anchorY = *(volatile u32 *)((u8 *)car + 0x64);
        work.mtxTail[1] = anchorX;
        work.mtxTail[2] = anchorY;
        work.mtxTail[3] = *(volatile u32 *)((u8 *)car + 0x68);
        ((f32 *)work.mtxTail)[1] = 0.0f;
        ((f32 *)work.mtxTail)[2] = 999.0f + 20.0f * (f32)carIndex;
        ((f32 *)work.mtxTail)[3] = 0.0f;
        work.vec124[2] = work.vec124[1] = work.vec124[0] = 0.0f;
        work.vec118[2] = work.vec118[1] = work.vec118[0] = 0.0f;
        setNodeTransformAndVectors(car, work.mtxHead.word, work.vec118, work.vec124);
    }
    if (((struct LevelSelectMenu *)menu)->confirmed) {
        register s32 choice;
        register s32 listCount;
        setMenuHoldsGameFlag(0);
        choice = ((struct LevelSelectMenu *)menu)->selection;
        ((struct LevelSelectMenu *)menu)->confirmed = 0;
        ((struct LevelSelectMenu *)menu)->done = 1;
        selected_subtask_index = choice;
        listCount = *(s32 *)((u8 *)subtask_list + 4);
        if (choice < listCount)
            requestPhysicsMode(0x8002, 0);
        else
            startDspIfIdle();
    }
#undef FLOAT_ONE
#undef FLOAT_ZERO
}
#pragma scheduling invalid_target
/* Seed the challenge level-select menu: raise the "menu is up" hold flag, start
 * the selection at the number of unlocked challenge levels (clamped to the
 * challenge sub-task list count), clear the menu state bytes, set the camera and
 * the popup range values, and push the level-select popup with the two message
 * keys held in the UI string pool. */
void initChallengeLevelSelectMenu(void *arg0) {
    extern void setMenuHoldsGameFlag(unsigned char);
    extern s32 getLocalizedText(void *);
    extern void zoneLiteOrientationUpdateThunk(f32 *, f32 *, f32, f32);
    extern void setCurrentCameraByName(void *, s32);
    extern void pushPopup(void *, s32, void (*)(void), s32);
    extern u8 lbl_8055E2DC;
    extern u8 sUiNamePool[];
    extern u8 sItemRegistry[];
    extern f32 lbl_80561848;
    struct LevelSelectMenu *menu = (struct LevelSelectMenu *)arg0;
    f32 out[2];
    f32 in[2];
    s32 unlocked;
    s32 popupMessage;
    s32 popupArg;
    u8 *uiStrings = sUiNamePool;
    f32 upper;
    f32 lower;
    f32 floorValue;
    f32 *outPtr;
    f32 *inPtr;

    setMenuHoldsGameFlag(1);
    unlocked = getUnlockedChallengeLevelCount();
    if (lbl_8055E2DC != 0 && unlocked <= *(s32 *)(subtask_list + 4)) {
        menu->selection = unlocked;
    }
    if (menu->selection >= *(s32 *)(subtask_list + 4)) {
        menu->selection = *(s32 *)(subtask_list + 4);
    }
    menu->confirmed = 0;
    upper = 9999.0f;
    outPtr = out;
    lower = 1.0f;
    inPtr = in;
    menu->unk06 = 0;
    floorValue = lbl_80561848;
    menu->done = 0;
    outPtr[0] = upper;
    outPtr[1] = upper;
    inPtr[0] = lower;
    inPtr[1] = floorValue;
    zoneLiteOrientationUpdateThunk(outPtr, inPtr, lower, upper);
    setCurrentCameraByName(uiStrings + 0x630, 0);
    popupMessage = getLocalizedText(uiStrings + 0x654);
    popupArg = getLocalizedText(uiStrings + 0x63C);
    pushPopup((void *)popupArg, popupMessage, (void (*)())drawPopupFrameAndMessage, 0);
}
extern void setMenuHoldsGameFlag(unsigned char);
typedef struct Work_80164D64 {
    f32 vectorA[3];
    f32 vectorB[3];
    u32 data[12];
} Work_80164D64;
/* Level-select menu vtable getter (slot 0x24): reports the `done` flag set by updateChallengeLevelSelectMenu; siblings isLevelSelectMenuDone/0x50 are identical. */
/* Level-select menu vtable slot 0x24: report the `done` flag at +0x05 (same as slots 0x28/0x2C). */ unsigned char isLevelSelectMenuDoneA(void *menu) {
    return ((struct LevelSelectMenu *)menu)->done;
}

/* Level-select menu vtable getter (slot 0x28): reports the `done` flag; identical to siblings isLevelSelectMenuDoneA/0x50. */
/* Level-select menu vtable slot 0x28: report whether the menu is done. */ unsigned char isLevelSelectMenuDone(void *menu) {
    return ((struct LevelSelectMenu *)menu)->done;
}

/* Level-select menu vtable getter (slot 0x2C): reports the `done` flag; identical to siblings isLevelSelectMenuDoneA/0x48. */
/* Level-select menu vtable slot 0x2C: report whether the menu is done (same as slot 0x28). */ unsigned char isLevelSelectMenuComplete(void *menu) {
    return ((struct LevelSelectMenu *)menu)->done;
}

/* Handle menu/navigation input (up/down/select/back/cancel) when not blocked; updates selection at +8. */
s32 handleMenuNavigationInput(void *menu, s32 button) {
    s32 previousIndex;
    s32 nextIndex;
    if ((s32)*(u32 *)((u8 *)getPlayerFrameData() + 0xDB0) == 0) {
        if (*(u8 *)((u8 *)menu + 6) == 0) {
            switch (button) {
            case 0x126:
                previousIndex = *(s32 *)((u8 *)menu + 8) - 1;
                *(s32 *)((u8 *)menu + 8) = previousIndex;
                if (previousIndex < 1) {
                    *(s32 *)((u8 *)menu + 8) = *(s32 *)((u8 *)&sItemRegistry + 4);
                } else {
                    register u8 *menuLimits = (u8 *)&sItemRegistry;
                    if (previousIndex > *(s32 *)(menuLimits + 4))
                        *(s32 *)((u8 *)menu + 8) = 1;
                    else if ((previousIndex > getUnlockedChallengeLevelCount()) && (previousIndex < *(s32 *)(menuLimits + 4)))
                        *(s32 *)((u8 *)menu + 8) = getUnlockedChallengeLevelCount();
                }
                updateUiAnimationClock(1);
                return 1;
            case 0x128:
                nextIndex = *(s32 *)((u8 *)menu + 8) + 1;
                *(s32 *)((u8 *)menu + 8) = nextIndex;
                if (nextIndex < 1) *(s32 *)((u8 *)menu + 8) = *(s32 *)((u8 *)&sItemRegistry + 4);
                else if (nextIndex > *(s32 *)((u8 *)&sItemRegistry + 4)) *(s32 *)((u8 *)menu + 8) = 1;
                else if ((nextIndex > getUnlockedChallengeLevelCount()) && (nextIndex < *(s32 *)((u8 *)&sItemRegistry + 4))) *(s32 *)((u8 *)menu + 8) = *(s32 *)((u8 *)&sItemRegistry + 4);
                updateUiAnimationClock(1);
                return 1;
            case 0x58: *(u8 *)((u8 *)menu + 4) = 1; return 1;
            case 0x1B: gTutorialSkipSound = 1; return 1;
            }
        } else {
            switch (button) {
            case 0x58: *(s32 *)((u8 *)menu + 8) = *(s32 *)((u8 *)&sItemRegistry + 4); *(u8 *)((u8 *)menu + 4) = 1; return 1;
            case 0x53: *(u8 *)((u8 *)menu + 6) = 0; return 1;
            }
        }
    }
    return 0;
}

extern f32 defaultSubTaskValue(void);
/* Default virtual: returns 0.0f, held by the original as a .sdata2 float (lbl_80561848). */
/* Default sub-task value virtual: returns 0.0f (the .sdata2 zero float lbl_80561848). */ f32 defaultSubTaskValue(void) {
    return 0.0f;
}

/* Level-select menu vtable slot 0x3C: default/no-op virtual returning 0. */
/* Level-select menu vtable slot 0x3C: default virtual that always reports zero. */ int levelSelectDefaultZeroVirtual(void) {
    return 0;
}

/* Empty stub. */
/* Empty virtual at slot +0x40 of the challenge level-select menu vtable lbl_8032F790, between levelSelectDefaultZeroVirtual and drawChallengeLevelSelectMenu; reached only through the vtable. */ void levelSelectMenuNoopSlot0x40(void) {

}

extern void hudDrawWidgetArt(void *, void *, const char *, s32);
extern void computeHighlightPulse(void *, void *, void *, s32);
extern void hudSetEntryText(void *, const char *, s32);
extern int getOverlayFadeValue(void);
extern s32 getCurrentEventName(s32);
extern int updateUiAnimationClock();
extern char lbl_8055A130, lbl_8055A138, lbl_8055A140, lbl_8055A148;
extern u8 lbl_8055E308;
#pragma cplusplus on
/* Level-select vtable slot 0x44: draws the contest title and one row per challenge level
 * (entry icon, selection sprite and a locked/unlocked marker, with the highlight pulse on
 * the currently selected level). */
extern "C" s32 drawChallengeLevelSelectMenu(void *menu) {
 struct UiManager {virtual void m0();virtual void *getText(const char *);virtual void *getBarTop(const char *);virtual void *getBarSel(const char *);};
 struct ContestNames {virtual void g0();virtual void g1();virtual void g2();virtual void g3();virtual const char *eventName(const char *, s32);};
 struct ContestRec {s32 index; s32 pad[7]; ContestNames *names;};
 struct SubTask {virtual void h0();virtual void h1();virtual void h2();virtual void h3();virtual void h4();virtual void h5();virtual void h6();virtual void h7();virtual void h8();virtual void h9();virtual void ha();virtual void hb();virtual void hc();virtual void hd();virtual void he();virtual void hf();virtual void hg();virtual void hh();virtual void hi();virtual void hj();virtual void hk();virtual s32 label();};
 struct Pos {s32 x; s32 y;};
 struct EntryIcon {s32 unk0; Pos pos; s32 unk10; f32 scaleX; s32 unk18; u32 color; s32 unk1C;};
 struct SelIcon {s32 unk0; Pos pos; s32 unk10; f32 scaleX; f32 scaleY; u32 color;};
#define FX(r)(*(f32*)&(r).pos.x)
#define FY(r)(*(f32*)&(r).pos.y)
 char *uiNames=(char*)sUiNamePool; ContestRec *contest; void *baseIcon,*altIcon,*selectionSprite,*markerSprite; SelIcon markerLocked,markerUnlocked,sel; EntryIcon entry; char levelName[10]; f32 pulse; u8 pulseAlpha;
 if(*((u8*)menu+6)!=0){s32 bodyText=getLocalizedText(uiNames+0x680);s32 headText=getLocalizedText(uiNames+0x66C);((void(*)(s32,s32))drawPopupFrameAndMessage)(headText,bodyText);}
 else{
  if(getOverlayFadeValue()>100)updateUiAnimationClock(1);
  drawArtPanel((s32)((UiManager*)sUiManager)->getBarTop((const char*)&lbl_8055A0F8),-1,sTextureBarTop);
  drawArtPanel((s32)((UiManager*)sUiManager)->getBarTop((const char*)&lbl_8055A100),-1,sTextureBarBot);
  contest=(ContestRec*)((void*(*)(s32))getContestSlotEntry)(current_contest_index);
  ((UiManager*)sUiManager)->getText(uiNames+0x694); drawEntryText();
  setUiText(sUiManager,uiNames+0x6A0,(const char*)&strFormatS,contest->names->eventName(uiNames+0x6AC,getCurrentEventName(contest->index)));
  ((UiManager*)sUiManager)->getText(uiNames+UI_CONTINUE); drawEntryText();
  baseIcon=((UiManager*)sUiManager)->getText(&lbl_8055A130); altIcon=((UiManager*)sUiManager)->getText(&lbl_8055A138);
  selectionSprite=((UiManager*)sUiManager)->getBarSel(&lbl_8055A140); markerSprite=((UiManager*)sUiManager)->getBarSel(uiNames+0x6BC);
  if(baseIcon!=0&&altIcon!=0){
   s32 level=1; s32 dimmed; s32 itemOffset=4;
   for(;level<=*(s32*)(subtask_list+4);itemOffset+=4,level++){
    EntryIcon *srcIcon;
    ((void(*)(char*,s32,const char*,...))boundedSprintf)(levelName,10,&lbl_8055A148,level);
    srcIcon=(EntryIcon*)((UiManager*)sUiManager)->getText(levelName);
    if(srcIcon!=0){
     f32 dy,dx; entry=*srcIcon;
     dx=FX(entry)-*(f32*)&((EntryIcon*)baseIcon)->pos.x; dy=FY(entry)-*(f32*)&((EntryIcon*)baseIcon)->pos.y;
     sel=*(SelIcon*)selectionSprite; dimmed=(level!=*(s32*)((u8*)menu+8));
     if(level>getUnlockedChallengeLevelCount()&&level!=*(s32*)(subtask_list+4))sel.color=0x55FFFFFF;
     FY(sel)+=dy; FX(sel)+=dx; hudDrawWidgetArt(sUiManager,&sel,uiNames+0x6C8,dimmed);
     if(level>getUnlockedChallengeLevelCount()&&level<*(s32*)(subtask_list+4))entry.color=((EntryIcon*)altIcon)->color; else entry.color=((EntryIcon*)baseIcon)->color;
     pulseAlpha=0xFF; pulse=0.0f;
     if(level==*(s32*)((u8*)menu+8)){
      computeHighlightPulse(&pulseAlpha,&pulse,&entry.color,1);
      FX(sel)-=0.5f*sel.scaleX*pulse; FY(sel)-=0.5f*sel.scaleY*pulse;
      sel.scaleX=sel.scaleX*(1.0f+pulse); sel.scaleY=sel.scaleY*(1.0f+pulse);
      sel.color=(sel.color&0x00FF0000)|((u32)pulseAlpha<<24)|(sel.color&0xFFFF);
      hudDrawWidgetArt(sUiManager,&sel,uiNames+0x6C8,dimmed);
     }
      if(level!=*(s32*)(subtask_list+4)){
       if(level<getUnlockedChallengeLevelCount()){
        markerUnlocked=*(SelIcon*)markerSprite; FY(markerUnlocked)+=dy; FX(markerUnlocked)+=dx;
        hudDrawWidgetArt(sUiManager,&markerUnlocked,uiNames+0x6D8,2);
       }else{
        bool unlocked=(level<=getUnlockedChallengeLevelCount()); markerLocked=*(SelIcon*)markerSprite; FY(markerLocked)+=dy; FX(markerLocked)+=dx;
        if(!unlocked)markerLocked.color=0x55FFFFFF;
        hudDrawWidgetArt(sUiManager,&markerLocked,uiNames+0x6D8,3);
       }
      }
      if(level<*(s32*)(subtask_list+4)){
       SubTask *subtask=*(SubTask**)(*(s32*)subtask_list+itemOffset);
       ((void(*)(EntryIcon*,const char*,...))hudSetEntryText)(&entry,(const char*)&strFormatS,subtask->label());
      }else ((void(*)(EntryIcon*,const char*,...))hudSetEntryText)(&entry,(const char*)&strFormatS,getLocalizedText(uiNames+0x66C));
    }else if(!lbl_8055E308){lbl_8055E308=1;((void(*)(const char*,const char*,...))Abend_Log)((const char*)&strFormatS,uiNames+0x6E8);}
   }
  }
 }
 return 1;
}
#pragma cplusplus off

/* Level-select menu vtable slot 0x48: no-op handler that always reports handled (1). */ int levelSelectMenuHandledStub(void) {
    /* No-op default callback among the level-select/UI handlers: always reports handled (1). */
    return 1;
}

/* Show the tips overlay: build its view matrix, apply it to camera 0, and queue event 0x15 for all players. */
void startTipsOverlayCamera(void) {
    int viewMatrix[12];
    float viewAngle;

    buildTipsViewMatrix(viewMatrix, &viewAngle);
    Camera_SetViewMatrix(viewMatrix, 0, viewAngle);
    queuePlayerGameOverride(0x15, -1);
}

/* Empty stub. */
/* Empty virtual at slot +0x4C of the challenge level-select menu vtable lbl_8032F790, after levelSelectMenuHandledStub; reached only through the vtable. */ void levelSelectMenuNoopSlot0x4C(void) {
}

/* No-op default callback returning 0, one of the placeholder handlers for the challenge-list UI (levelSelectMenuNoopSlot0x4C/0x2C/0x40). */
/* Challenge-list UI placeholder callback: always reports 0 (like siblings at 0x8016582C/challengeListUiZeroStubC). */ int challengeListUiZeroStub(void) { return 0; }

/* No-op default callback returning 0, sibling of challengeListUiZeroStub in the challenge-list UI placeholder block. */
/* Challenge-list UI placeholder callback: always reports 0, sibling of challengeListUiZeroStub. */ int challengeListUiZeroStubB(void) { return 0; }

/* AX "get studio name" accessor stub, dispatched indirectly through a function-pointer table; this build returns the placeholder label string "Challenge List" (lbl_8032FCB0). */
void *__AXGetStudio_80165834(void) {
    #define sStudioName lbl_8032FCB0
    return sStudioName;
    #undef sStudioName
}

/* No-op default callback returning 0, sibling of challengeListUiZeroStub/0x2C in the challenge-list UI placeholder block. */
/* Challenge-list UI placeholder callback: always reports 0 (sibling of challengeListUiZeroStub/B). */ int challengeListUiZeroStubC(void) {
    return 0;
}

#pragma dont_inline on
/* If the active challenge sub-task reports its challenge over, ORs flags 0x1150 into statusFlags and returns handled (1); else 0. */ int reportChallengeOver(int unused0, int unused1, int unused2, int unused3, int unused4, int *statusFlags) {
    /* Sets status flags and reports handled when isSubTaskChallengeOver indicates active. */
    if (isSubTaskChallengeOver() != 0) {
        *statusFlags |= 0x1150;
        return 1;
    }
    return 0;
}
#pragma dont_inline off

#pragma cplusplus on
/* If the challenge slot at slotIndex is active, writes the default 0.0f and calls the cached object's virtual method 12 with (outValue, slotIndex); always returns 0. */ extern "C" int getChallengeSlotValue(s32 unused0, s32 unused1, float *outValue, s32 slotIndex) {
    /* If the slot at index is active, writes a default value and dispatches to
     * a cached object's virtual method (slot 12). Always returns 0. */
#define cacheSlotActive gCarTable
#define cacheTableBase sItemRegistry
#define cacheObjectIndex selectedSubtaskIndex
#define cacheDefaultValue lbl_80561848
    struct CacheObject {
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
        virtual void invoke(float *, s32);
    };
    if (cacheSlotActive[slotIndex]) {
        *outValue = cacheDefaultValue;
        ((CacheObject **)(*(char **)cacheTableBase))[cacheObjectIndex]->invoke(outValue, slotIndex);
    }
    return 0;
#undef cacheSlotActive
#undef cacheTableBase
#undef cacheObjectIndex
#undef cacheDefaultValue
}
#pragma cplusplus off
/* Placeholder handler for the challenge-list UI: always answers "yes".  Reached only
 * through the module's callback table, and paired with alwaysFalseStubE, which always
 * answers "no". */
/* Challenge-list UI callback stub: always answers "yes" via the module's callback table. */ int alwaysTrueStubE(void) { return 1; }

/* Always-0 (false) companion stub of alwaysTrueStubE, reached through the
 * challenge-list UI callback table / chalsubtaskmgr vtable slot 0x1C. */
int alwaysFalseStubE(void) { return 0; }
typedef struct VtblA18 { void *pad[7]; void (*f)(void); } VtblA18;
typedef struct ObjA18 { VtblA18 *vtable; } ObjA18;
struct Vtbl_80163D34 { void *v[4]; void (*method)(void *, const char *); };
struct Obj_80163D34 { struct Vtbl_80163D34 *vt; };

