// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).


extern int fn_80128668();
extern int getTrailStatusByName(void *);

extern void requestSpeakerRefreshSkip(void);
extern void requestFade(int);
extern float getPictureHeight(void *, int);
extern float getPictureWidth(void *, int);
extern void drawArtPictureRotated(void *, int, unsigned int, float, float, float, float, float, float);
typedef struct SparkParticle {
    float x, y, vx, vy, a10, a14, life;
    int id;
} SparkParticle;
typedef struct SparkList {
    char pad0[0x2c];
    float gx, gy;
    char pad1[0x58 - 0x34];
    SparkParticle *items;
    int count;
} SparkList;
extern float getFrameDeltaTime(void);
extern float s_floatEpsilon[];
static inline void fn_80264D5C_update(SparkList *l, float dt) {
    int i = 0;
    while (i < l->count) {
        SparkParticle *p = &l->items[i];
        p->life -= dt;
        if (p->life < s_floatEpsilon[0]) {
            int count = l->count;
            if (i >= 0 && i < count) {
                if (i != count - 1) {
                    *p = l->items[count - 1];
                }
                l->count = count - 1;
            }
        } else {
            i++;
            p->x += (p->vx += l->gx * dt) * dt;
            p->y += (p->vy += l->gy * dt) * dt;
            p->a10 += p->a14 * dt;
        }
    }
}
extern float lbl_80563C00;
extern float lbl_80563BF0;
extern float lbl_80563BF8, lbl_80563C18, lbl_80563C1C;
extern void UIStyle_getTextBounds(int, void *, float *, float *, float *, float *, float, float);
extern int getUIStyleAlign(int);
extern void fn_8022BD40(int, void *, int, int, float, float, float, float, float, float);
extern int creditsAdvanceRequested(void);
extern void suppressUiKeySound(void);
extern void *sCreditsObject;
extern void *gCurrentCreditsPage;
extern void releaseArtSet(void *);
extern void freeNewArrayBlock(void *);
extern void *lbl_8055C458;
extern void uiAnimeScriptGetSetValue(void);
extern void assignCreditsItemType(void *, int);
extern void *getActiveCreditsEffect(void);
extern void *getCreditsObject(void);
#pragma push
#pragma cplusplus on
struct PropertyReader802640C4 {
    virtual ~PropertyReader802640C4();
    virtual void slot0C();
    virtual void slot10();
    virtual char *getString(const char *);
    virtual void slot18();
    virtual int getInt(const char *);
    virtual void slot20();
    virtual void slot24();
    virtual float getFloat(const char *, float);
};
#pragma pop

/* lbl_80346338 is the credits module's string/descriptor table (.data):
 *   +0x000 "credits.bik"  - the credits movie; lbl_8055C450 is a char* pointing at it
 *   +0x02C a 15-word float descriptor (the symbol lbl_80346364, copied by fn_802646D0)
 *   +0x068 "credits.val"   - the value table holding the credits page
 *   +0x074 "credits: failed to push my movie (%s) onto the stack!"
 *   +0x0AC "credits_page"  - the .val entry startCredits looks for
 *   +0x0C0 "credits: failed to pop my movie from the stack!"
 *   +0x0F0 "firetext",  +0x0FC "TextWoot"    - item types Credits_BuildItem builds
 *   +0x108 "extra_delay", +0x114 "ExtraDelay"
 *   +0x120 "allow_keys",  +0x12C "KeyEnabler"
 *   +0x138 "ValTable_UIDialogMapping: can't handle item type '%s'"
 */
enum {
    CREDITS_VAL_NAME = 0x68,      /* "credits.val" */
    CREDITS_PAGE_NAME = 0xAC,     /* "credits_page" */
    CREDITS_PUSH_FAIL_MSG = 0x74, /* "credits: failed to push my movie (%s) onto the stack!" */
    CREDITS_POP_FAIL_MSG = 0xC0   /* "credits: failed to pop my movie from the stack!" */
};

extern char lbl_80346338[];      /* credits string table, see above */
extern int lbl_8055C450;         /* char *creditsMovieName -> "credits.bik" */
extern unsigned char creditsSkipFlag; /* set while the credits may be skipped (read by creditsAdvanceRequested) */

extern int getActiveSongId(void);
extern void musicRequestSong(int);
extern void requestCreditsFadeOut(void);
extern void *getQuietValueFile(void *);
extern void releaseValueFile(void *);
extern int fn_802ECF00(int);
extern int fn_802ECF04(void);
extern void Abend_Panic(const char *, ...);
extern void startFadeIn(void);
extern void *fn_802646D0(void *);
extern void initCreditsObject(void *);
extern int stricmp(const char *, const char *);
extern int showCreditsPage(void *);
extern int Credits_DestroyTimer(int, int);
extern void *Credits_DestroyPage(void *, int);

#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma cplusplus on
/* Starts the credits sequence.
 *
 * Pushes the credits movie (lbl_8055C450 -> "credits.bik") onto the movie stack, opens the
 * "credits.val" table and hands the entry named "credits_page" to showCreditsPage, which builds
 * the credits_page_items list and posts the request that shows them, then pops the movie
 * again.  The music song is switched to 1 for the walk and restored at the end; fadeOut and
 * fadeIn ask for the screen fade before and after it (requestCreditsFadeOut = "fade_out",
 * startFadeIn = "fade_in"), and skip is the flag creditsAdvanceRequested reports the credits as
 * finished on.  Returns nothing; does nothing at all if credits.val is missing.
 */
extern "C" void startCredits(int fadeOut, unsigned char skip, int fadeIn) {
    struct ValEntry { virtual const char *getName(); };             /* .val item, vtable+0x8 = getName */
    struct ValList { virtual void f0(); virtual void *get(int); };  /* .val list, vtable+0xC = get(index) */
    char timerObj[0x28];  /* sp8:  fade/timer object, vtable lbl_803466D8 */
    char pageObj[0xE0];   /* sp30: credits page object, vtable lbl_80346678 */
    register const char *base asm("r31") = lbl_80346338;
    register int prevSong asm("r30");
    register void *valList asm("r29");
    register void *entry asm("r28");
    register int keepGoing asm("r27");
    register int fadeOutOrIndex asm("r26") = fadeOut; /* the .val walk index takes over below */
    register int doFadeIn asm("r25") = fadeIn;
    creditsSkipFlag = skip;
    prevSong = getActiveSongId();
    musicRequestSong(1);
    if (fadeOutOrIndex != 0) {
        requestCreditsFadeOut();
    }
    valList = getQuietValueFile((void *)(base + CREDITS_VAL_NAME));
    if (valList != 0) {
        if (fn_802ECF00(lbl_8055C450) == 0) {
            Abend_Panic(base + CREDITS_PUSH_FAIL_MSG, lbl_8055C450);
        }
        startFadeIn();
        fn_802646D0(pageObj);
        initCreditsObject(timerObj);
        keepGoing = 1;
        fadeOutOrIndex = 0;
        while (keepGoing != 0 && (entry = ((ValList *)valList)->get(fadeOutOrIndex)) != 0) {
            if (stricmp(((ValEntry *)entry)->getName(), base + CREDITS_PAGE_NAME) == 0) {
                keepGoing = showCreditsPage(entry);
            }
            fadeOutOrIndex++;
        }
        musicRequestSong(-1);
        requestCreditsFadeOut();
        if (fn_802ECF04() == 0) {
            Abend_Panic(base + CREDITS_POP_FAIL_MSG);
        }
        releaseValueFile(valList);
        Credits_DestroyTimer((int)timerObj, -1);
        Credits_DestroyPage(pageObj, -1);
    }
    if (doFadeIn != 0) {
        startFadeIn();
    }
    musicRequestSong(prevSong);
}
#pragma cplusplus off
#pragma use_lmw_stmw on
#pragma dont_inline on

/* Store the item-type word at +0x04 of a 0x14-byte credits-page item (the same
 * layout as CreditsItem below; the constructors dispatch on this type). */
void assignCreditsItemType(void *item, int itemType) {
    struct CreditsItemHeader { void *vtable; int type; };
    ((struct CreditsItemHeader *)item)->type = itemType;
}
#pragma dont_inline off

#pragma cplusplus on
extern void *operator new(unsigned long, void *);
#pragma push
void fn_802640A0(void *arg0) {
    struct CreditsMenuItem {
        void *name;
        int type;
        void *data;
        int a;
        int b;
    };
    struct CreditsMenuItem *item = (struct CreditsMenuItem *)arg0;
    item->name = &lbl_8055C458;
    item->type = 0x7b;
    item->data = 0;
    item->a = 0;
    item->b = 0;
}
#pragma pop
#pragma cplusplus reset

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma cplusplus on
extern unsigned char creditsItemList[];
/* Appends obj to the credits item list (creditsItemList: void **items; int count). */
#define ADD_CREDITS_ITEM(obj) \
    do { \
        void **items_ = *(void ***)creditsItemList; \
        int count_ = (*(int *)(creditsItemList + 4))++; \
        items_[count_] = (obj); \
    } while (0)
#pragma dont_inline on
/* Build a credits-page item descriptor, dispatching on the entry's type to the string, firetext, delay or key constructor. */ extern "C" void Credits_BuildItem(void *item, void *entry) {
    /* Builds one 0x14-byte credits-page item descriptor from a .val entry: reads the "type"
       property and dispatches to the string, firetext, extra_delay or allow_keys constructor,
       registering constructed items in the global credits item list. */
    extern char lbl_8055C45C[4], lbl_8055C464[4], lbl_8055C46C[4], lbl_8055C474[4], lbl_8055C47C[4], lbl_8055C484[4];
    extern void *operatorNew(unsigned int, void *);
    extern void initCreditsFiretextItem(void *), initCreditsExtraDelayItem(void *), constructCreditsObject(void *);
    extern void fillFiretextCreditsItem(void *, int, char *, float), setCreditsExtraDelay(void *, float), setCreditsCountdownStartValue(void *, float);
    char *strings=lbl_80346338;
    char *type;
    PropertyReader802640C4 *props = (PropertyReader802640C4 *)entry;
    void *textItem;
    char *line;
    int fontId;
    float timer;
    void *delayItem;
    void *keyItem;
    type = props->getString(lbl_8055C45C);
    if (stricmp(type,lbl_8055C464)==0) {
        *(char **)item=props->getString(lbl_8055C46C);
        assignCreditsItemType(item,3);
        *(char **)((char *)item+8)=props->getString(lbl_8055C474);
        *(int *)((char *)item+12)=0;
    } else if (stricmp(type,strings+0xf0)==0) {
        textItem=operatorNew(0xbc,strings+0xfc);
        if (textItem) textItem=((void *(*)(void *))initCreditsFiretextItem)(textItem);
        timer=props->getFloat(lbl_8055C484,lbl_80563BF0);
        line=props->getString(lbl_8055C474);
        fontId=props->getInt(lbl_8055C47C);
        fillFiretextCreditsItem(textItem,fontId,line,timer);
        ADD_CREDITS_ITEM(textItem);
        *(char **)item=props->getString(lbl_8055C46C);
        assignCreditsItemType(item,5);
        *(void **)((char *)item+8)=textItem;
    } else if (stricmp(type,strings+0x108)==0) {
        delayItem=operatorNew(0x20,strings+0x114);
        if(delayItem) delayItem=((void *(*)(void *))initCreditsExtraDelayItem)(delayItem);
        timer=props->getFloat(lbl_8055C484,lbl_80563BF0);
        setCreditsExtraDelay(delayItem,timer);
        ADD_CREDITS_ITEM(delayItem);
        *(int *)item=0;
        assignCreditsItemType(item,5);
        *(void **)((char *)item+8)=delayItem;
    } else if (stricmp(type,strings+0x120)==0) {
        keyItem=operatorNew(0x24,strings+0x12c);
        if(keyItem) keyItem=((void *(*)(void *))constructCreditsObject)(keyItem);
        timer=props->getFloat(lbl_8055C484,lbl_80563BF0);
        setCreditsCountdownStartValue(keyItem,timer);
        ADD_CREDITS_ITEM(keyItem);
        *(int *)item=0;
        assignCreditsItemType(item,5);
        *(void **)((char *)item+8)=keyItem;
    } else {
        Abend_Panic(strings+0x138,type);
    }
}
#pragma pop

#pragma scheduling invalid_target
/* Initialize an object: set its vtable-like base pointer, store an initial field value, then install a callback and mode. */
/* Initializes a type-8 credits page item (callback entry): default name, the uiAnime script get/set callback at +8, flags 2 (update phase). */ void initCreditsCallbackItem(void *object) {
    *(void **)object = &lbl_8055C458;
    assignCreditsItemType(object, 8);
    *(void (**)(void))((char *)object + 8) = uiAnimeScriptGetSetValue;
    *(int *)((char *)object + 0xc) = 2;
}
#pragma scheduling on
typedef struct CreditsItem {
    void *vtable;   /* +0x00: interface pointer, zero for object-reference items */
    int type;       /* +0x04: item type */
    void *object;   /* +0x08: object this item refers to */
    char pad[0xC];  /* +0x0C..0x13: item is 0x14 bytes total */
} CreditsItem;

enum {
    CREDITS_ITEM_REF = 5  /* item holds a reference to another credits object */
};

/* Initializes a credits page item that references the active particle effect. */
void initCreditsEffectItem(void *arg0) {
    /* Initialize a credits page item that references the active credits effect object. */
    CreditsItem *item = (CreditsItem *)arg0;
    item->vtable = 0;
    assignCreditsItemType(item, CREDITS_ITEM_REF);
    item->object = getActiveCreditsEffect();
}

/* Initializes a credits page item that references the active timer/fade object. */
/* Initialize a credits page item as a reference item pointing at the current credits object. */ void initCreditsRefItem(void *arg0) {
#define setCreditsItemType assignCreditsItemType
#define getCreditsTimer getCreditsObject
    CreditsItem *item = (CreditsItem *)arg0;
    item->vtable = 0;
    setCreditsItemType(item, CREDITS_ITEM_REF);
    item->object = getCreditsTimer();
#undef setCreditsItemType
#undef getCreditsTimer
}

/* Credits-page item that references the "QuitHotkey" handler object: allocates and
 * initializes it, registers it in the global credits item list, then stores it in the item. */
/* Credits-page item referencing the "QuitHotkey" handler object: allocate+init it, register it in the global credits item list, then store it in this item. */ void initQuitHotkeyCreditsItem(void *itemRaw) {
    extern void *operatorNew(unsigned int, void *);
    extern char quitHotkeyLabel[];
    extern char quitHotkeyVtable[];
    extern unsigned char creditsItemList[];
    void *quitHotkey;
    CreditsItem *item = (CreditsItem *)itemRaw;

    quitHotkey = operatorNew(0x18, quitHotkeyLabel);
    if (quitHotkey != 0) {
        *(int *)((char *)quitHotkey + 0x14) = 0;
        *(void **)quitHotkey = quitHotkeyVtable;
    }
    ADD_CREDITS_ITEM(quitHotkey);
    item->vtable = 0;
    assignCreditsItemType(item, CREDITS_ITEM_REF);
    item->object = quitHotkey;
}

#pragma scheduling invalid_target
/* Construct the credits object: install its vtable, clear the state word, publish it as sCreditsObject. */ void initCreditsObject(void *obj) {
    /* Construct the credits/timer object: install its vtable at +0, clear the
     * state word at +0x14, and publish it as the current object sCreditsObject. */
    extern char lbl_803466D8[];
    *(void **)obj = lbl_803466D8;
    *(int *)((char *)obj + 0x14) = 0;
    sCreditsObject = obj;
}
#pragma scheduling on
/* Deleting-destructor for the credits timer object: clear the current-object pointer and free the object when shouldFree > 0; return self. */ int Credits_DestroyTimer(int self, int shouldFree) {
    /* Destructor-like cleanup: clear global object pointer sCreditsObject and free if requested. */
#define sCurrentObject sCreditsObject
    if (self != 0) {
        sCurrentObject = 0;
        if (shouldFree > 0) fn_80128668();
    }
    return self;
#undef sCurrentObject
}

/* Returns the current credits/timer object published by the constructor (sCreditsObject). */
/* Return the credits/timer object published by the constructor (sCreditsObject). */ void* getCreditsObject(void) {
#define sCurrentObject sCreditsObject
    return sCurrentObject;
#undef sCurrentObject
}

#pragma dont_inline on
/* Return the credits clock (sCreditsObject field +0x20) when the credits gate is open; else -1. */
float getCreditsClock(void) {
    extern int creditsGateIsOpen(void);
    extern float lbl_80563BF4; /* -1 sentinel */
    if (creditsGateIsOpen() != 0) {
        return *(float *)((char *)sCreditsObject + 0x20);
    }
    return lbl_80563BF4;
}

/* True when the credits object's gate timer (+0x18) is within float epsilon of zero. */ int creditsGateIsOpen(void) {
    extern float s_floatEpsilon[];
    /* True when the current credits object's gate field (+0x18) is within float
     * epsilon of zero (s_floatEpsilon[0] = 2^-23), i.e. the gate is open. */
    float gate = *(float *)((char *)sCreditsObject + 0x18);
    double absGate = __fabs((double)gate);
    return (float)absGate <= s_floatEpsilon[0];
}

/* Copy the shared credits timer global into the current credits object's timer field (+0x1C). */
void syncCreditsObjectTimer(void) {
    extern float sCreditsTimer;
    *(float *)((char *)sCreditsObject + 0x1C) = sCreditsTimer;
}
#pragma dont_inline off

#pragma scheduling invalid_target
/* Initialize a credits/gate object: gate (+0x18) = 0.5, timer (+0x1C) = 1.5, rise (+0x20) = 0.0. */ void initCreditsGateObject(void *obj) {
    extern float lbl_80563BF8;
    extern float sCreditsTimer;
    extern float lbl_80563BF0;
    float riseValue;
    float gateValue;
    float timerValue;
    /* Initialize a credits/gate object: gate (+0x18) = 0.5, timer (+0x1C) = 1.5, rise (+0x20) = 0.0. */
    gateValue = lbl_80563BF8;
    riseValue = lbl_80563BF0;
    *(float *)((char *)obj + 0x18) = gateValue;
    timerValue = sCreditsTimer;
    *(float *)((char *)obj + 0x1C) = timerValue;
    *(float *)((char *)obj + 0x20) = riseValue;
}
#pragma dont_inline on
void updateCreditsTimer(void *obj) {
    extern float s_floatEpsilon[];
    extern float lbl_80563BF0;
    extern float getFrameDeltaTime(void);
    extern int creditsGateIsOpen(void);
    extern void requestFadeResult(void *, int);
    extern void requestSpeakerRefreshSkip(void);
#define sZeroFloor lbl_80563BF0 /* 0.0f, the shared float constant */
    float absTimer;
    float dt;
    float field;
    float minValue;

    /* When the timer (+0x1C) has reached zero, request the fade-out and skip the next
     * speaker refresh; then decay the gate (+0x18) and timer (+0x1C) by the frame delta
     * (never below zero), accumulating the credits clock (+0x20) while the gate is open. */
    absTimer = (float)__fabs((double)*(float *)((char *)obj + 0x1C));
    if (absTimer <= s_floatEpsilon[0]) {
        requestFadeResult(obj, 0);
        requestSpeakerRefreshSkip();
    }
    dt = getFrameDeltaTime();
    field = *(float *)((char *)obj + 0x18);
    minValue = sZeroFloor;
    field = field - dt;
    field = minValue > field ? minValue : field;
    *(float *)((char *)obj + 0x18) = field;
    if (creditsGateIsOpen() != 0) {
        dt = getFrameDeltaTime();
        field = *(float *)((char *)obj + 0x20);
        field = field + dt;
        *(float *)((char *)obj + 0x20) = field;
    }
    dt = getFrameDeltaTime();
    field = *(float *)((char *)obj + 0x1C);
    minValue = sZeroFloor;
    field = field - dt;
    field = minValue > field ? minValue : field;
    *(float *)((char *)obj + 0x1C) = field;
#undef sZeroFloor
}

#pragma push
#pragma processor gekko
#pragma scheduling on
#pragma use_lmw_stmw off
void *fn_802646D0(void *arg0)
{
  extern int lbl_802FA700[];
  extern int lbl_80346364[];
  extern int lbl_80346678[];
  extern char lbl_8055C490[4];
  extern void *ArtSetGet(const char *);
  extern void *operatorNewArray(int, void *);
  struct Desc
  {
    int a[15];
  };
  struct SparkArray
  {
    void *items;
    unsigned int count;
    int capacity;
    void *items2;
  };
  const struct Desc *src = (const struct Desc *) lbl_802FA700;
  char *p = (char *) arg0;
  int n_1;
  float min_val;
  float f_2;
  float f_4;
  float f_6;
  int d14;
  int d13;
  int d12;
  int d11;
  int d10;
  int d9;
  int d8;
  int d7;
  int d6;
  int d5;
  int d4;
  int d3;
  int d2;
  int d1;
  int d0;

  d0 = src->a[0];
  d1 = src->a[1];
  d2 = src->a[2];
  d3 = src->a[3];
  d4 = src->a[4];
  d5 = src->a[5];
  d6 = src->a[6];
  d7 = src->a[7];
  d8 = src->a[8];
  d9 = src->a[9];
  d10 = src->a[10];
  d11 = src->a[11];
  d12 = src->a[12];
  d13 = src->a[13];
  d14 = src->a[14];
  *((int *) (p + 0x14)) = 0;
  *((int **) (p + 0)) = lbl_80346678;
  *((int *) (p + 0x18)) = d0;
  *((int *) (p + 0x1c)) = d1;
  *((int *) (p + 0x20)) = d2;
  *((int *) (p + 0x24)) = d3;
  *((int *) (p + 0x28)) = d4;
  *((int *) (p + 0x2c)) = d5;
  *((int *) (p + 0x30)) = d6;
  *((int *) (p + 0x34)) = d7;
  *((int *) (p + 0x38)) = d8;
  *((int *) (p + 0x3c)) = d9;
  *((int *) (p + 0x40)) = d10;
  *((int *) (p + 0x44)) = d11;
  *((int *) (p + 0x48)) = d12;
  *((int *) (p + 0x4c)) = d13;
  *((int *) (p + 0x50)) = d14;
  *((void **) (p + 0x54)) = ArtSetGet((const char *) d0);
  n_1 = src->a[9];
  {
    struct SparkArray *arr = (struct SparkArray *) (p + 0x58);
    void *mem = operatorNewArray(n_1 * 32, lbl_8055C490);
    arr->items = mem;
    arr->capacity = n_1;
    arr->count = 0;
    arr->items2 = mem;
  }
  f_2 = *((float *) (p + 0x44));
  min_val = 0.001f;
  f_2 = (min_val > f_2) ? min_val : f_2;
  *((float *) (p + 0x68)) = 1.0f / f_2;
  f_2 = *((float *) (p + 0x44));
  min_val = 0.001f;
  f_4 = (min_val > f_2) ? min_val : f_2;
  *((float *) (p + 0x6c)) = 255.0f / f_4;
  f_2 = *((float *) (p + 0x48));
  min_val = 0.001f;
  f_6 = (min_val > f_2) ? min_val : f_2;
  *((float *) (p + 0x70)) = 1.0f / f_6;
  *((int *) (p + 0x5c)) = 0;
  *((float *) (p + 0x74)) = 0.0f;
  {
    const struct Desc *src2 = (const struct Desc *) lbl_80346364;
    *((struct Desc *) (p + 0x78)) = *src2;
    *((void **) (p + 0xb4)) = ArtSetGet(*((const char **) (p + 0x78)));
    n_1 = src2->a[9];
  }
  {
    struct SparkArray *arr = (struct SparkArray *) (p + 0xb8);
    void *mem = operatorNewArray(n_1 * 32, lbl_8055C490);
    arr->items = mem;
    arr->capacity = n_1;
    arr->count = 0;
    arr->items2 = mem;
  }
  f_2 = *((float *) (p + 0xa4));
  min_val = 0.001f;
  f_2 = (min_val > f_2) ? min_val : f_2;
  *((float *) (p + 0xc8)) = 1.0f / f_2;
  f_2 = *((float *) (p + 0xa4));
  min_val = 0.001f;
  f_4 = (min_val > f_2) ? min_val : f_2;
  *((float *) (p + 0xcc)) = 255.0f / f_4;
  f_2 = *((float *) (p + 0xa8));
  min_val = 0.001f;
  f_6 = (min_val > f_2) ? min_val : f_2;
  *((float *) (p + 0xd0)) = 1.0f / f_6;
  *((int *) (p + 0xbc)) = 0;
  *((float *) (p + 0xd4)) = 0.0f;
  gCurrentCreditsPage = arg0;
  return arg0;
}
#pragma pop

#pragma dont_inline off
/* Destructor-like cleanup for the credits page object built by fn_802646D0: clears the current-page
 * global, releases the two owned art sets/buffer arrays, and optionally frees the object itself. */
void *Credits_DestroyPage(void *page, int freeIt) {
    struct ObjectView {
        char pad_00[0x54];
        void *resource54;
        void *buffer58;
        void *bufferCount5C;
        void *bufferCapacity60;
        void *bufferStorage64;
        char pad_68[0x4C];
        void *resourceB4;
        void *bufferB8;
        void *bufferCountBC;
        void *bufferCapacityC0;
        void *bufferStorageC4;
    };
    struct ObjectView *self = (struct ObjectView *)page;
    if (page != 0) {
        gCurrentCreditsPage = 0;
        if ((char *)page + 0x78 != 0) {
            if (self->resourceB4 != 0) {
                releaseArtSet(self->resourceB4);
                self->resourceB4 = 0;
            }
            if (&self->bufferB8 != 0) {
                freeNewArrayBlock(self->bufferStorageC4);
                if (&self->bufferB8 != 0) {
                    self->bufferB8 = 0;
                    self->bufferCountBC = 0;
                    self->bufferCapacityC0 = 0;
                }
            }
        }
        if ((char *)page + 0x18 != 0) {
            if (self->resource54 != 0) {
                releaseArtSet(self->resource54);
                self->resource54 = 0;
            }
            if (&self->buffer58 != 0) {
                freeNewArrayBlock(self->bufferStorage64);
                if (&self->buffer58 != 0) {
                    self->buffer58 = 0;
                    self->bufferCount5C = 0;
                    self->bufferCapacity60 = 0;
                }
            }
        }
        if (freeIt > 0) fn_80128668(page);
    }
    return page;
}

extern void *gCurrentCreditsPage;
/* Return the current credits-page object pointer (created during startCredits); 0 if none is active. */ void* getActiveCreditsEffect(void) {
#define currentCreditsObject gCurrentCreditsPage
    /* Return the current credits page object created by fn_802646D0 (0 if none). */
    return currentCreditsObject;
#undef currentCreditsObject
}

#pragma push
#pragma processor 750
#pragma cplusplus on
extern "C" void fn_80264A5C(float farg0, float farg1) {
    extern float s_floatEpsilon[];
    extern float lbl_80563BF0;
    extern float lbl_80563C08;
    extern float lbl_80563C0C;
    extern float getFrameDeltaTime(void);
    extern void screenToCentered(float *, float *, int, int);
    extern float randFloatInRange(int, float, float);
    extern int randomInt(int, int);
    extern int countArtSetEntries(int);
    extern double cos(double);
    extern double sin(double);
    volatile float sp1C;
    volatile float sp18;
    volatile float sp14;
    volatile float sp10;
    float spC;
    float sp8;
    float temp_f0;
    float temp_f0_2;
    float temp_f2;
    float temp_f30;
    float temp_f30_2;
    float temp_f31;
    float temp_f31_2;
    float temp_f3;
    float temp_f4;
    int temp_r0;
    int temp_r0_2;
    int temp_r4;
    int temp_r4_2;
    int temp_r5;
    int temp_r5_2;
    int temp_r6;
    int temp_r6_2;
    void *temp_r30;
    void *temp_r31;
    void *temp_r30_2;
    void *temp_r31_2;
    if (!((float)__fabs((double)getFrameDeltaTime()) <= s_floatEpsilon[0])) {
        screenToCentered(&spC, &sp8, (int)farg0, (int)farg1);
        temp_f4 = spC + (farg0 - (float)(int)farg0);
        temp_f3 = sp8 - (farg1 - (float)(int)farg1);
        spC = temp_f4;
        sp8 = temp_f3;
        sp18 = temp_f4;
        temp_r31 = gCurrentCreditsPage;
        temp_f0 = 1.0f;
        temp_f0 = *(float *)((char *)temp_r31 + 0x74) + *(float *)((char *)temp_r31 + 0x40);
        sp1C = temp_f3;
        *(float *)((char *)temp_r31 + 0x74) = temp_f0;
        if (temp_f0 > 1.0f && *(int *)((char *)temp_r31 + 0x5C) + 1 <= *(int *)((char *)temp_r31 + 0x60)) {
            *(float *)((char *)temp_r31 + 0x74) = *(float *)((char *)temp_r31 + 0x74) - 1.0f;
            temp_r5 = *(int *)((char *)temp_r31 + 0x5C);
            temp_r6 = *(int *)((char *)temp_r31 + 0x58);
            temp_r4 = temp_r5 + 1;
            *(int *)((char *)temp_r31 + 0x5C) = temp_r4;
            temp_r0 = temp_r5 << 5;
            temp_r30 = (void *)((char *)temp_r6 + temp_r0);
            *(float *)((char *)temp_r6 + temp_r0) = temp_f4;
            *(float *)((char *)temp_r30 + 4) = temp_f3;
            temp_f30 = randFloatInRange(6, *(float *)((char *)temp_r31 + 0x1C), *(float *)((char *)temp_r31 + 0x20));
            temp_f31 = randFloatInRange(6, *(float *)((char *)temp_r31 + 0x24), *(float *)((char *)temp_r31 + 0x28));
            *(float *)((char *)temp_r30 + 8) = temp_f31 * (float)cos((double)temp_f30);
            *(float *)((char *)temp_r30 + 0xC) = temp_f31 * (float)sin((double)temp_f30);
            *(float *)((char *)temp_r30 + 0x10) = randFloatInRange(6, 0.0f, 6.283185f);
            *(float *)((char *)temp_r30 + 0x14) = randFloatInRange(6, *(float *)((char *)temp_r31 + 0x34), *(float *)((char *)temp_r31 + 0x38));
            *(float *)((char *)temp_r30 + 0x18) = *(float *)((char *)temp_r31 + 0x44);
            *(int *)((char *)temp_r30 + 0x1C) = randomInt(6, countArtSetEntries(*(int *)((char *)temp_r31 + 0x54)));
        }
        temp_r31_2 = gCurrentCreditsPage;
        temp_f4 = spC;
        temp_f0_2 = *(float *)((char *)temp_r31_2 + 0xD4) + *(float *)((char *)temp_r31_2 + 0xA0);
        temp_f2 = lbl_80563C0C + sp8;
        sp10 = temp_f4;
        *(float *)((char *)temp_r31_2 + 0xD4) = temp_f0_2;
        sp14 = temp_f2;
        if (temp_f0_2 > 1.0f && *(int *)((char *)temp_r31_2 + 0xBC) + 1 <= *(int *)((char *)temp_r31_2 + 0xC0)) {
            *(float *)((char *)temp_r31_2 + 0xD4) = *(float *)((char *)temp_r31_2 + 0xD4) - 1.0f;
            temp_r5_2 = *(int *)((char *)temp_r31_2 + 0xBC);
            temp_r6_2 = *(int *)((char *)temp_r31_2 + 0xB8);
            temp_r4_2 = temp_r5_2 + 1;
            *(int *)((char *)temp_r31_2 + 0xBC) = temp_r4_2;
            temp_r0_2 = temp_r5_2 << 5;
            temp_r30_2 = (void *)((char *)temp_r6_2 + temp_r0_2);
            *(float *)((char *)temp_r6_2 + temp_r0_2) = temp_f4;
            *(float *)((char *)temp_r30_2 + 4) = temp_f2;
            temp_f30_2 = randFloatInRange(6, *(float *)((char *)temp_r31_2 + 0x7C), *(float *)((char *)temp_r31_2 + 0x80));
            temp_f31_2 = randFloatInRange(6, *(float *)((char *)temp_r31_2 + 0x84), *(float *)((char *)temp_r31_2 + 0x88));
            *(float *)((char *)temp_r30_2 + 8) = temp_f31_2 * (float)cos((double)temp_f30_2);
            *(float *)((char *)temp_r30_2 + 0xC) = temp_f31_2 * (float)sin((double)temp_f30_2);
            *(float *)((char *)temp_r30_2 + 0x10) = randFloatInRange(6, 0.0f, 6.283185f);
            *(float *)((char *)temp_r30_2 + 0x14) = randFloatInRange(6, *(float *)((char *)temp_r31_2 + 0x94), *(float *)((char *)temp_r31_2 + 0x98));
            *(float *)((char *)temp_r30_2 + 0x18) = *(float *)((char *)temp_r31_2 + 0xA4);
            *(int *)((char *)temp_r30_2 + 0x1C) = randomInt(6, countArtSetEntries(*(int *)((char *)temp_r31_2 + 0xB4)));
        }
    }
}
#pragma push
#pragma processor gekko
#pragma scheduling on
#pragma fp_relaxed off
#pragma cplusplus on
extern "C" void fn_80264D5C(void *arg0) {
    struct Vec2 {
        float x;
        float y;
    };
    struct Particle {
        Vec2 pos;
        Vec2 vel;
        float a10;
        float a14;
        float life;
        int id;
    };
    struct Emitter {
        char pad0[0x2c];
        Vec2 gravity;
        char pad1[0x58 - 0x34];
        Particle *items;
        int count;

        void remove(int i) {
            if (i >= 0 && i < count) {
                if (i != count - 1) {
                    items[i] = items[count - 1];
                }
                count--;
            }
        }

        void update() {
            float dt = getFrameDeltaTime();
            int i = 0;
            while (i < count) {
                Particle *p = &items[i];
                p->life -= dt;
                if (p->life < s_floatEpsilon[0]) {
                    remove(i);
                } else {
                    i++;
                    p->vel.x += gravity.x * dt;
                    p->vel.y += gravity.y * dt;
                    p->pos.x += p->vel.x * dt;
                    p->pos.y += p->vel.y * dt;
                    p->a10 += p->a14 * dt;
                }
            }
        }
    };
    struct System {
        Emitter e1;
        Emitter e2;
    };

    ((System *)arg0)->e1.update();
    ((System *)arg0)->e2.update();
}
#pragma cplusplus off
#pragma pop
/* C-linkage virtual-dispatch thunk: invoke the object's virtual method at vtable +0x1c (the sixth entry after the vtable header). */ extern "C" void callObjectVirtualSlot1C(void *object) {
    struct Dummy {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
    };
    /* Virtual-dispatch thunk: invoke the 6th virtual method (vtable +0x1c). */
    ((Dummy*)object)->f5();
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" float fn_80235F64(void *a, int b);
extern "C" float fn_80235EF0(void *a, int b);
extern "C" void fn_80235AFC(void *a, int b, int c, float d, float e, float f, float g, float h, float i);
extern "C" void fn_80264FE4(void *arg0)
{
  char *p = (char *) arg0;
  float base;
  float intensity;
  float value;
  float limit_1;
  float limit_2;
  float zero;
  int id;
  int offset;
  char *item;
  int i;
  int alpha;
  int a;
  limit_1 = lbl_80563C00;
  zero = lbl_80563BF0;
  offset = 0;
  i = 0;
  while (i < (*((int *) (p + 0xBC))))
  {
    item = (*((char **) (p + 0xB8))) + offset;
    value = (*((float *) (p + 0xD0))) * ((*((float *) (p + 0xA4))) - (*((float *) (item + 0x18))));
    if (limit_1 < value)
    {
      if (base)
      {
        value = limit_1;
      }
      else
      {
        value = limit_1;
      }
    }
    value = (value > zero) ? (value) : (zero);
    alpha = 0xFF;
    a = (int) (value * ((*((float *) (item + 0x18))) * (*((float *) (p + 0xCC)))));
    a = (a > 0) ? (a) : (0);
    if (a < 0xFF)
    {
      alpha = a;
    }
    id = *((int *) (item + 0x1C));
    base = (*((float *) (p + 0xAC))) + ((*((float *) (p + 0xB0))) * (limit_1 - ((*((float *) (item + 0x18))) * (*((float *) (p + 0xC8))))));
    intensity = base * getPictureHeight(*((void **) (p + 0xB4)), id);
    drawArtPictureRotated(*((void **) (p + 0xB4)), id, (((unsigned int) alpha) << 24) | 0xFFFFFF, *((float *) item), *((float *) (item + 4)), lbl_80563BF0, base * getPictureWidth(*((void **) (p + 0xB4)), *((int *) (item + 0x1C))), intensity, *((float *) (item + 0x10)));
    offset += 0x20;
    i++;
  }

  limit_2 = lbl_80563C00;
  zero = (0, lbl_80563BF0);
  i = 0;
  offset = 0;
  while (i < (*((int *) (p + 0x5C))))
  {
    item = (*((char **) (p + 0x58))) + offset;
    value = (*((float *) (p + 0x70))) * ((*((float *) (p + 0x44))) - (*((float *) (item + 0x18))));
    if (limit_2 < value)
    {
      value = limit_2;
    }
    value = (value > zero) ? (value) : (zero);
    alpha = 0xFF;
    a = (int) (value * ((*((float *) (item + 0x18))) * (*((float *) (p + 0x6C)))));
    a = (a > 0) ? (a) : (0);
    if (a < 0xFF)
    {
      alpha = (int) a;
    }
    id = *((int *) (item + 0x1C));
    base = (*((float *) (p + 0x4C))) + ((*((float *) (p + 0x50))) * (limit_2 - ((*((float *) (item + 0x18))) * (*((float *) (p + 0x68))))));
    intensity = base * getPictureHeight(*((void **) (p + 0x54)), id);
    drawArtPictureRotated(*((void **) (p + 0x54)), id, (((unsigned int) alpha) << 24) | 0xFFFFFF, *((float *) item), *((float *) (item + 4)), lbl_80563BF0, base * getPictureWidth(*((void **) (p + 0x54)), *((int *) (item + 0x1C))), intensity, *((float *) (item + 0x10)));
    offset += 0x20;
    i++;
  }

}
#pragma pop

#pragma cplusplus off
/* Constructor for a "firetext" credits line (class vtable lbl_80346618): set the vtable, clear the anchor/font/text/length fields, and give it a default start time. */
/* Initialize a credits item as a firetext line: set vtable, clear anchor/font/text/length, default start time. */ void initCreditsFiretextItem(void *item) {
    extern char lbl_80346618[];
    extern float lbl_80563BF0;
    float startTime = lbl_80563BF0;
    *(void **)item = lbl_80346618;
    *(int *)((char *)item + 0x14) = 0;
    *(int *)((char *)item + 0x18) = 0;
    *(unsigned char *)((char *)item + 0x1C) = 0;
    *(int *)((char *)item + 0xB4) = 0;
    *(float *)((char *)item + 0xB8) = startTime;
}

int strlen(char *);
/* fillFiretextCreditsItem - fill a firetext credits item: store its font id (+0x18), copy at most 0x96 characters of the line into its text buffer (+0x1C, NUL-terminating), then record the string length (+0xB4) and start time (+0xB8). */
void fillFiretextCreditsItem(void *item, int fontId, char *line, float startTime) {
    int count = 0x96;
    char *dst = (char *)item + 0x1C;
    char *src = line;
    unsigned char c;
    *(int *)((char *)item + 0x18) = fontId;
    goto copy;
count_check:
    if (--count > 0)
        goto copy;
    dst[-1] = 0;
    goto done;
copy:
    c = *src++;
    *dst++ = c;
    if ((signed char)c != 0)
        goto count_check;
    goto done;
done:
    *(int *)((char *)item + 0xB4) = strlen(&((char *)item)[0x1C]);
    *(float *)((char *)item + 0xB8) = startTime;
}

/* A "firetext" credits item.  Credits_BuildItem builds it under the name "TextWoot" (0xbc bytes)
   and fillFiretextCreditsItem hands it the line to show; its class vtable is lbl_80346618 and
   FireTextDraw is that vtable's slot 0x28 (draw the line). */
typedef struct FireText {
    /* 0x00 */ void *vt;
    /* 0x04 */ int x;           /* anchor of the line, kept as an int, drawn as a float */
    /* 0x08 */ int y;
    /* 0x0C */ char pad0C[0x0C];
    /* 0x18 */ int fontId;      /* the text object UIStyle_getTextBounds measures / fn_8022BD40 draws */
    /* 0x1C */ char text[0x98]; /* the line, at most 0x96 characters (fillFiretextCreditsItem) */
    /* 0xB4 */ int length;      /* strlen(text) */
    /* 0xB8 */ float startTime; /* the credits clock the line starts typing out at */
} FireText;

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Draws one credits line (vtable slot 0x28 of lbl_80346618).
 *
 * The line types itself out at lbl_80563C18 (30) characters a second from startTime, so the
 * text is cut at the character reached and only that part is measured and drawn.  The anchor
 * is shifted back by the width still hidden (all of it when the text object is right aligned,
 * half when centred) so the line keeps its place while it grows.  Until the whole line is up,
 * fn_80264A5C throws sparks at the character being typed, part way into it (lbl_80563C1C = 10
 * pixels for a whole character) and at the vertical middle of the text.
 * Nothing happens at all until startTime comes up.
 */
/* Draw one "firetext" credits line: type it out at 30 chars/s from startTime, draw the shown part at the anchor shifted back by the hidden width, and throw sparks at the character being typed. */ void FireTextDraw(void *arg0) {
    FireText *item = (FireText *)arg0;
    char *cut;
    float box[8];              /* [0..3] the shown part, [4..7] the whole line: minX, minY, maxX, maxY */
    float typed, hidden, x;
    int index, length, done;
    signed char saved;
    float now;

    now = getCreditsClock(); /* the credits clock */
    if (now < item->startTime) return;
    typed = lbl_80563C18 * (now - item->startTime); /* how many characters are up by now */
    UIStyle_getTextBounds(item->fontId, item->text, &box[4], &box[5], &box[6], &box[7], (float)item->x, (float)item->y);
    index = (int)typed;
    length = item->length;
    done = index > length;
    if (done) {
        index = length;
    } else {
        syncCreditsObjectTimer(); /* keep the credits clock from running on */
    }
    cut = (char *)item + index; /* text[index]: the character the typing has reached */
    saved = cut[0x1C];          /* the line starts 0x1C bytes into the item */
    cut[0x1C] = 0;              /* end the string here, so only the shown part is measured */
    UIStyle_getTextBounds(item->fontId, item->text, &box[0], &box[1], &box[2], &box[3], (float)item->x, (float)item->y);
    hidden = (box[6] - box[4]) - (box[2] - box[0]); /* the width of the characters still hidden */
    x = (float)item->x;
    {
        int align = getUIStyleAlign(item->fontId); /* the text object's alignment flags */
        if (align & 2) {                       /* right aligned */
            x = x - hidden;
        } else if (align & 4) {                /* centred */
            x = x - lbl_80563BF8 * hidden;
        }
    }
    fn_8022BD40(item->fontId, item->text, 0, 0, x, (float)item->y, lbl_80563BF0, box[6] - box[4], box[7] - box[5], lbl_80563C00);
    cut[0x1C] = saved; /* put the rest of the line back */
    if (!done) {
        float rest = typed - (float)index;    /* how far into the current character we are */
        float spark = lbl_80563C1C * rest;
        fn_80264A5C((float)(int)spark + ((box[4] + box[2]) - box[0]), (box[7] + box[5]) / 2.0f);
    }
}
#pragma pop
typedef struct ExtraDelayItem {
    char pad0[0x14];
    int field14;
    float delay;
    float field1C;
} ExtraDelayItem;

void initCreditsExtraDelayItem(void *obj) {
    /* Construct a credits extra_delay item: install its method table lbl_803465B8, clear field14, and zero-init the delay/timer floats. */
    extern char lbl_803465B8[];
    extern float lbl_80563BF0;
    ExtraDelayItem *item = (ExtraDelayItem *)obj;
    float value = lbl_80563BF0;
    *(void **)obj = lbl_803465B8;
    item->field14 = 0;
    item->delay = value;
    item->field1C = value;
}

/* ExtraDelay credits item: store the delay time into the float field at +0x18. */ void setCreditsExtraDelay(void *item, float extraDelay) {
    /* ExtraDelay credits item: store the delay time into the float field at +0x18. */
    ((ExtraDelayItem *)item)->delay = extraDelay;
}

/* Save the shared credits timer into this extra-delay item's field1C, then switch the shared timer to the item's delay. */ void armExtraDelayTimer(void *item) {
    extern float sCreditsTimer;
    /* Store the shared timer (sCreditsTimer) into this object's timer field at
     * +0x1C, then reload the global from the object's gate field at +0x18. */
    *(float *)((char *)item + 0x1C) = sCreditsTimer;
    sCreditsTimer = *(float *)((char *)item + 0x18);
}

extern char creditsObjectVtable[];
extern float lbl_80563BF0;
extern float sCreditsTimer;
/* Inverse of armExtraDelayTimer: restore the shared credits timer from the item's saved timer field at +0x1C. */ void restoreExtraDelayTimer(void *obj) {
    extern float sCreditsTimer;
    /* Publish this object's timer field (+0x1C) as the shared timer global. */
#define s_sharedTimer sCreditsTimer
    s_sharedTimer = *(float *)((char *)obj + 0x1C);
#undef s_sharedTimer
}

/* Construct the current credits object: install its vtable (creditsObjectVtable),
 * clear the field at 0x14, publish it as the global current object, and zero
 * the float at 0x1C. */
/* Construct the current credits object: install its vtable, clear the field at 0x14, publish it as the global current object, and zero the float at 0x1C. */ void constructCreditsObject(void *creditsObject) {
    extern void *gCreditsObject;
    extern char creditsObjectVtable[];
    extern float lbl_80563BF0;
    void *vtable = creditsObjectVtable;
    float initialValue = lbl_80563BF0;
    *(void **)creditsObject = vtable;
    *(int *)((char *)creditsObject + 0x14) = 0;
    gCreditsObject = creditsObject;
    *(float *)((char *)creditsObject + 0x1C) = initialValue;
}

/* Clear the global credits-object pointer and free the object when requested; return it. */ int destroyCreditsObject(int arg0, int arg1) {
    extern void *gCreditsObject;
#define currentObject gCreditsObject
    /* Destructor-like cleanup: clear current object pointer and free if requested. */
    if (arg0 != 0) {
        currentObject = 0;
        if (arg1 > 0) fn_80128668();
    }
    return arg0;
#undef currentObject
}

typedef float f32;
/* Set the countdown timer's starting value (offset 0x1C), copied into the countdown on reset. */
/* Set the credits countdown timer's starting value (offset 0x1C), which reset copies into the running countdown. */ void setCreditsCountdownStartValue(void *timer, f32 startValue) { *(f32 *)((char *)timer + 0x1C) = startValue; }

/* Reset a countdown timer: clear the completion flag at +0x20 and copy the
 * starting value at +0x1C into the countdown at +0x18. */
/* Resets a credits countdown timer: clears the completion flag at +0x20 and reloads the countdown at +0x18 from its start value at +0x1C. */ void resetCreditsCountdownItem(void *timer) {
    *(unsigned char *)((char *)timer + 0x20) = 0;
    *(float *)((char *)timer + 0x18) = *(float *)((char *)timer + 0x1C);
}

#pragma dont_inline on
/* Advance a countdown timer and mark it complete when it expires. */
void updateCreditsCountdownItem(void *item) {
    extern float s_floatEpsilon[];
    extern float getFrameDeltaTime();
    syncCreditsObjectTimer();
    if (*(float *)((char *)item + 0x18) > s_floatEpsilon[0]) {
        *(float *)((char *)item + 0x18) -= getFrameDeltaTime();
    } else {
        *(unsigned char *)((char *)item + 0x20) = 1;
    }
}

/* Credits skip handler: when a transition is pending or the credits are skippable, request a fade-out (-1) and report handled (1); otherwise suppress the UI key sound and report 0. */ int handleCreditsSkip(void) {
    /* Gate on creditsAdvanceRequested: when a transition is pending, submit -1 and
     * report 1; otherwise raise the ready flag and report 0. */
    if (creditsAdvanceRequested() != 0) {
        requestFade(-1);
        return 1;
    }
    suppressUiKeySound();
    return 0;
}

extern void *operatorNewArray(int, void *);
extern void *constructNewArray(void *, int, int, int);
extern void Credits_BuildItem(void *, void *);
extern void fn_80236910(void *);
extern int runDescriptorUiFlow();
extern char lbl_803464B4[], lbl_803464C8[];
__declspec(section ".sdata") extern char lbl_8055C498[];
__declspec(section ".sdata") extern char lbl_8055C4A0[];
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Builds and shows the credits page dialog: counts the "item" entries in the
 * value list, allocates a "credits_page_items" list, fills it with one 0x14-byte
 * descriptor per item plus four fixed descriptors, loads "a_credits.val", runs
 * the dialog, frees the list and destroys every registered credits object.
 * Returns 1 unless the dialog was cancelled (result -1). */
extern "C" int showCreditsPage(void *valueList) {
    struct ValEntry { virtual const char *getName(); };
    struct Deletable { virtual void destroy(int); };
    struct ValList {
        virtual void f08(); virtual void f0C(); virtual void f10();
        virtual int find(const char *);
        virtual void f18(); virtual void f1C(); virtual void f20(); virtual void f24();
        virtual void f28(); virtual void f2C(); virtual void f30(); virtual void f34();
        virtual void f38(); virtual void f3C(); virtual void f40(); virtual void f44();
        virtual void f48(); virtual void f4C(); virtual void f50(); virtual void f54();
        virtual void f58(); virtual void f5C();
        virtual void *getItem(int);
    };
    union IntConv { unsigned int u; int i; } conv;
    extern unsigned char creditsItemList[];
    int dialogParams[5];
    int itemCount = 0;
    int countIdx = 0;
    int cleanupIdx, fillIdx;
    int dialogResult;
    void *entry;
    void *pageItems;
    int capacity;

    while ((entry = ((ValList *)valueList)->getItem(countIdx)) != 0) {
        if (stricmp(((ValEntry *)entry)->getName(), lbl_8055C498) == 0) {
            itemCount++;
        }
        countIdx++;
    }
    conv.u = (unsigned int)(itemCount + 5);
    capacity = conv.i;
    pageItems = ((void *(*)(void *, void *, int, int, int))constructNewArray)(
        operatorNewArray(capacity * 0x14 + 0x10, lbl_803464B4), fn_802640A0, 0, 0x14, capacity);
    itemCount = 0;
    fillIdx = 0;
    while ((entry = ((ValList *)valueList)->getItem(fillIdx)) != 0) {
        if (stricmp(((ValEntry *)entry)->getName(), lbl_8055C498) == 0) {
            Credits_BuildItem((char *)pageItems + itemCount++ * 0x14, entry);
        }
        fillIdx++;
    }
    initCreditsCallbackItem((char *)pageItems + itemCount++ * 0x14);
    initCreditsEffectItem((char *)pageItems + itemCount++ * 0x14);
    initCreditsRefItem((char *)pageItems + itemCount++ * 0x14);
    initQuitHotkeyCreditsItem((char *)pageItems + itemCount * 0x14);
    dialogParams[0] = 0; dialogParams[1] = 0; dialogParams[2] = 0; dialogParams[3] = 0; dialogParams[4] = 0;
    dialogParams[0] = ((ValList *)valueList)->find(lbl_8055C4A0);
    dialogParams[1] = (int)pageItems;
    fn_80236910(lbl_803464C8);
    dialogResult = ((int (*)(int *, int, int, int))runDescriptorUiFlow)(dialogParams, -999, -999, 1);
    if (pageItems != 0) {
        freeNewArrayBlock((char *)pageItems - 0x10);
    }
    cleanupIdx = 0;
    while (cleanupIdx < *(int *)(creditsItemList + 4)) {
        void *obj = (*(void ***)creditsItemList)[cleanupIdx];
        if (obj != 0) {
            ((Deletable *)obj)->destroy(1);
        }
        cleanupIdx++;
    }
    *(int *)(creditsItemList + 4) = 0;
    return (unsigned)((-1 - dialogResult) | (dialogResult + 1)) >> 31;
}
#pragma cplusplus off
#pragma pop
extern char sFadeInTrailName[8]; /* "fade_in" */
extern void activateTrailByName(void *queue);
/* Start the "fade_in" trail: activate its named trail entry (which clears the
 * other entries of its group) and leave it to updateFadeInTrail to finish. */
void startFadeInTrail(void) {
    activateTrailByName(sFadeInTrailName);
}

/* Fade-in trail callback: run the uiAnime script value pass, then when the "fade_in" trail has finished (status 2) request the fade result 0 and skip the next speaker-volume refresh. */ void updateFadeInTrail(void) {
    /* Fade-in callback: after updating the trail manager, if the "fade_in" trail exists
       but is no longer active (status 2), set the completion flags. */
    uiAnimeScriptGetSetValue();
    if (getTrailStatusByName(sFadeInTrailName) == 2) {
        requestSpeakerRefreshSkip();
        requestFade(0);
    }
}

extern int runDescriptorUiFlow();
extern int lbl_80498F58[5];
extern int lbl_802FA73C[5];
__declspec(section ".sdata") extern char sEmptyLabel[];
__declspec(section ".sdata") extern char dbgEmptyLabel[];
extern void startFadeInTrail(void);
extern void updateFadeInTrail(void);
#pragma push
#pragma use_lmw_stmw off
void startFadeIn(void)
{
    /* Runs the "fade_in" UI flow: builds a two-entry menu on the stack — entry 0 fires
     * startFadeInTrail (activates the "fade_in" trail), entry 1 fires updateFadeInTrail
     * (ticks the trail and sets the fade-completion flags when it is done) — copies the
     * rodata descriptor template at lbl_802FA73C, stamps the menu pointer into slot 1,
     * and hands it to runDescriptorUiFlow. */
    struct Header
    {
      int v[5];
    };
    struct MenuEntry
    {
      void *label;
      int type;
      void *value;
      int flags;
      int id;
    };
    struct Menu
    {
      struct MenuEntry entries[2];
      struct Header footer;
    };
    struct Menu fadeInMenu;
    struct Header descriptor;

    fadeInMenu.entries[0].label = (void *)sEmptyLabel;
    fadeInMenu.entries[0].type = 8;
    fadeInMenu.entries[0].value = (void *)startFadeInTrail;
    fadeInMenu.entries[0].flags = 0;
    fadeInMenu.entries[0].id = 0;

    fadeInMenu.entries[1].type = 8;
    fadeInMenu.entries[1].label = (void *)dbgEmptyLabel;
    fadeInMenu.entries[1].value = (void *)updateFadeInTrail;
    fadeInMenu.entries[1].flags = 2;
    fadeInMenu.entries[1].id = 0;

    fadeInMenu.footer.v[0] = lbl_80498F58[0];
    fadeInMenu.footer.v[1] = lbl_80498F58[1];
    fadeInMenu.footer.v[2] = lbl_80498F58[2];
    fadeInMenu.footer.v[3] = lbl_80498F58[3];
    fadeInMenu.footer.v[4] = lbl_80498F58[4];
    descriptor = *(struct Header *)lbl_802FA73C;
    descriptor.v[1] = (int)&fadeInMenu;
    runDescriptorUiFlow(descriptor.v, -999, -999, 1);
}
#pragma pop
extern void activateTrailByName(void *);
extern int getTrailStatusByName(void *);
extern void requestSpeakerRefreshSkip(void);
extern void requestFade(int);
extern char fadeOutTrailName[];
#define sFadeOutTrailName fadeOutTrailName /* "fade_out" trail/achievement name */
extern void *gCreditsObject;
extern unsigned char creditsSkipFlag;
int fn_80128668(void); /* C++ "new" deallocator: MemFreeRing(object, 3); cast the pointer at call sites */
#pragma push
#pragma small_data off
/* Registers the "fade_out" trail with the trail manager (marks it as reached). */
/* Registers the "fade_out" trail with the trail manager by name (marks it as reached). */ void registerFadeOutTrail(void) {
    activateTrailByName(sFadeOutTrailName);
}
#pragma pop
void checkFadeOutTrailDone(void) {
    /* Fade-out callback: after the uiAnime value step, if the "fade_out" trail exists
       but is no longer active (status 2), set the completion flags. */
    uiAnimeScriptGetSetValue();
    if (getTrailStatusByName(fadeOutTrailName) == 2) {
        requestSpeakerRefreshSkip();
        requestFade(0);
    }
}

extern int sCreditsFadeOutDescriptor[5];
extern void registerFadeOutTrail(void);
extern void checkFadeOutTrailDone(void);
#pragma push
#pragma use_lmw_stmw off
/* Posts the credits fade-out UI flow: builds a two-item menu (registerFadeOutTrail, then checkFadeOutTrailDone) over the credits_fade.lyt descriptor and runs it modally via runDescriptorUiFlow. */ void requestCreditsFadeOut(void)
{
  struct Header
  {
    int v[5];
  };
  struct MenuEntry
  {
    void *label;
    int type;
    void *value;
    int flags;
    int id;
  };
  struct Menu
  {
    struct MenuEntry entries[2];
    struct Header footer;
  };
  struct Menu fadeOutMenu;
  struct Header uiDescriptor;

  fadeOutMenu.entries[0].label = (void *)sEmptyLabel;
  fadeOutMenu.entries[0].type = 8;
  fadeOutMenu.entries[0].value = (void *)registerFadeOutTrail;
  fadeOutMenu.entries[0].flags = 0;
  fadeOutMenu.entries[0].id = 0;

  fadeOutMenu.entries[1].type = 8;
  fadeOutMenu.entries[1].label = (void *)dbgEmptyLabel;
  fadeOutMenu.entries[1].value = (void *)checkFadeOutTrailDone;
  fadeOutMenu.entries[1].flags = 2;
  fadeOutMenu.entries[1].id = 0;

  fadeOutMenu.footer.v[0] = lbl_80498F58[0];
  fadeOutMenu.footer.v[1] = lbl_80498F58[1];
  fadeOutMenu.footer.v[2] = lbl_80498F58[2];
  fadeOutMenu.footer.v[3] = lbl_80498F58[3];
  fadeOutMenu.footer.v[4] = lbl_80498F58[4];
  uiDescriptor = *(struct Header *)sCreditsFadeOutDescriptor;
  uiDescriptor.v[1] = (int)&fadeOutMenu;
  runDescriptorUiFlow(uiDescriptor.v, -999, -999, 1);
}
#pragma pop

/* True when a credits transition is pending (the current object's +0x20 flag) or the credits are skippable; false otherwise. */
int creditsAdvanceRequested(void) {
    int result = 1;
    void *obj = gCreditsObject;
    int transitionPending = 0;

    if (obj != 0 && *((unsigned char *)obj + 0x20) != 0) {
        transitionPending = 1;
    }
    if (transitionPending != 0) {
        goto done;
    }
    if (creditsSkipFlag == 0) {
        result = 0;
    }
done:
    return result;
}

int freeObjectWhenDeleting5(int object, int deleteFlag) {
    /* Deleting-destructor helper: free the object with the ring allocator (fn_80128668) when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* CodeWarrior deleting destructor of the credits extra_delay item (vtable lbl_803465B8 slot 0x8): the item holds only its delay (+0x18) and timer (+0x1C) floats, so it just frees itself through the ring heap when shouldFree is set and returns the pointer. */ int destroyCreditsExtraDelayItem(int item, int shouldFree) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (item != 0 && shouldFree > 0) {
        fn_80128668();
    }
    return item;
}

/* Deleting-destructor helper: free the object with operator delete when deleteFlag is set, then return it. */
int safeDeleteObject18(int object, int deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        ((void (*)(void *))fn_80128668)((void *)object);
    }
    return object;
}

