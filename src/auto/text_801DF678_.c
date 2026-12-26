// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma cplusplus on
class MenuResource_801DFFB4 {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void* find(const char*) = 0;
};
#pragma cplusplus off
extern int gCarTable[4];
extern double fmodThunk(void);
extern void drawArtPanel(int, int);
extern void fn_80128668(void*);
extern void* gEffectManager;
extern float f32Two;
extern float sSlipZero;
extern float lbl_80562C3C;
extern float sSlipTimerInactive;
extern float f32Twenty;
extern float f32SeedLimit;
extern int gCarCount;
extern float PSVECMag(void*);
extern char gEmptyPopupValue;
/* Scalar-deleting style destructor/cleanup for a small 3-word object: clears
 * its three 32-bit fields to 0 and, if deleteFlags > 0, frees the storage.
 * Returns this. (The redundant inner null check is intentional.) */
/* Deleting destructor for the global Container at gPopupTable+0x108 (registered by fn_801DF3BC): clears its elems/count/capacity words and, when deleteFlags > 0, frees it via the C++ delete entry MemFreeRing(ptr, 3). Returns this_. */ void* destroyRegisteredContainer(void* self, int shouldDelete) {
    if (self != 0) {
        if (self != 0) {
            *(int*)self = 0;
            *((int*)self + 1) = 0;
            *((int*)self + 2) = 0;
        }
        if (shouldDelete > 0)
            fn_80128668(self);
    }
    return self;
}

#pragma scheduling invalid_target
/* Initialize one pool element: clear its counters, point its two default
 * pointers at the shared empty value, and set the index word to -1. */
void initPopupElem(void* elem) {
    int zero = 0;
    void* ptr = &gEmptyPopupValue;
    *(int*)((char*)elem + 0x18) = zero;
    *(void**)((char*)elem + 4) = ptr;
    *(void**)((char*)elem + 8) = ptr;
    *(char*)elem = zero;
    *(int*)((char*)elem + 0xC) = zero;
    *(int*)((char*)elem + 0x10) = zero;
    *(int*)((char*)elem + 0x14) = -1;
}
#pragma scheduling on
extern void *operatorNew(int, void *);
extern void *getValueFile(void *);
extern void releaseValueFile(void *);
extern int createSaveObject(void *);
extern void registerManager(void *);
extern int createSoundObject(void *, int);
extern int RegisterTextureByName(void *, int);
extern int stricmp(const char *, const char *);
extern char sNw4rEffectVTable[], lbl_803395D8[], lbl_80339744[];
__declspec(section ".sdata") extern const char lbl_8055AE44[], lbl_8055AE4C[];
extern void *gEffectManager;
#pragma push
#pragma scheduling on
#pragma use_lmw_stmw off
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
#pragma cplusplus on
extern "C" void fn_801DF6FC(void) {
    struct VFile {
        virtual void *getList(const char *);
    };
    struct VList {
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
        virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
        virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
        virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
        virtual void f20(); virtual void f21();
        virtual void *getEntry(int);
    };
    struct VEntry {
        virtual char *getType();
        virtual void f1();
        virtual void f2();
        virtual char *getStr(const char *);
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual float getFloat(const char *);
    };
    int zero = 0;
    void *obj;
    int j;
    VEntry *entry;
    VList *list;
    VFile *iter;
    int i;
    char *p_a1;
    char *p;
    char *entry_dst;
    int i_a1;
    int n;
    float f, keep;
    obj = operatorNew(0x1B4, (void *)"crashmode");
    if (obj) {
        *(void **)obj = sNw4rEffectVTable;
        registerManager(obj);
        *(void **)obj = lbl_80339744;
        gEffectManager = obj;
        *(int *)((char *)obj + 0xE4) = createSaveObject((void *)"crashlyt.val");
        *(int *)((char *)obj + 0xF0) = RegisterTextureByName((void *)"boost1.tex", 0);
        *(int *)((char *)obj + 0xE8) = RegisterTextureByName((void *)"zonetex.tex", 0);
        *(int *)((char *)obj + 0xEC) = RegisterTextureByName((void *)"tapbut.tex", 0);
        *(int *)((char *)obj + 0xF4) = RegisterTextureByName((void *)"betatex2.tex", 0);
        *(int *)((char *)obj + 0xF8) = createSoundObject((void *)"crashbst.sfx", 1);
        for (i = 0; i < 3; i++) {
            *(int *)((char *)obj + i * 4 + 0xFC) = createSoundObject((void *)"crashpump.sfx", 1);
        }
        *(int *)((char *)obj + 0x108) = zero;
        *(int *)((char *)obj + 0x10C) = createSoundObject((void *)"crashfail.sfx", 1);
        *(int *)((char *)obj + 0x1B0) = zero;
        iter = (VFile *)getValueFile((void *)"crash.val");
        if (iter) {
            list = (VList *)iter->getList("crash_scores");
            for (j = 0; (entry = (VEntry *)list->getEntry(j)) != 0; j++) {
                p = entry->getType();
                if (stricmp(p, "score") == 0) {
                    char *q;
                    char *p_a1;
                    keep = entry->getFloat("score");
                    p_a1 = entry->getStr("name");
                    f = entry->getFloat("damage_thresh");
                    n = *(int *)((char *)obj + 0x1B0);
                    *(int *)((char *)obj + 0x1B0) = n + 1;
                    entry_dst = (char *)obj + n * 0x28;
                    *(float *)(entry_dst + 0x110) = f;
                    q = entry_dst + 0x114;
                    i_a1 = 0x20;
                    while ((*q++ = *p_a1++) != 0) {
                        if (--i_a1 <= 0) {
                            q[-1] = zero;
                            break;
                        }
                    }
                    *(float *)(entry_dst + 0x134) = keep;
                }
            }
            releaseValueFile(iter);
        }
    }
}
#pragma pop
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
__declspec(section ".sdata") extern char lbl_8055AE58[];
#pragma cplusplus on
extern "C" int GetPlayerCarIndex(int);
extern "C" float lbl_8055AE40;
extern "C" float lbl_80562C20;
extern "C" float lbl_80562C24;
extern "C" float lbl_80562C28;
extern "C" float lbl_80562C2C;
extern "C" float lbl_80562C30;
extern "C" float lbl_80562C34;
extern "C" float lbl_80562C38;
extern "C" float getSlipAngle(void *);
extern "C" int isNearlyZero(float);
extern "C" void *GetRacerCount(void);
extern "C" void showPaneText(void *, void *);
extern "C" float clampFloat(float, float, float);
extern "C" float getGlobalTimeScale(void);
extern "C" float getGameTimeSeconds(void);
extern "C" float floatMax(float, float);
extern "C" int packRGBAColor(unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" void lerpPackedColor(int, int, float);
extern "C" void drawArtPanelThroughObject(void *, int, int, int);
extern "C" void drawArtPanelDefaultColor(void *, int, int);
extern "C" void drawArtPanelWithDefaultColor(int, int);
extern "C" int getCarTableSlot(int);
extern "C" float remapRange(float, float, float, float, float);
extern "C" void copyDrawRectDescriptor(void *, void *);
extern "C" void copyDrawDesc(void *, void *);
extern "C" float smoothStepSigned(float);
extern "C" float fmodSingle(double, double);
extern "C" long long lerpVec2(const float *, const float *, float);
extern "C" void copyPoint2D(float *, const float *);
extern "C" void hudPrintFormatted(void *, void *, void *, float, ...);
extern "C" void *getLocalizedText(void *);
extern "C" void *getRaceStateBlock(void);
extern "C" int fn_801DF93C(int arg0)
{
int __repair_literal;

  struct Pane
  {
    virtual void v0();
    virtual void *find(void *);
    virtual void *get(void *);
    virtual void v3();
    virtual void v4();
    virtual void update();
  };
  struct DrawMat
  {
    char pad0[0x10];
    float w;
    char pad1[0xc];
    float h;
    char pad2[4];
  };
  long long pair;
  struct DrawMat m2;
  struct DrawMat m;
  register char *entry;
  register int subject;
  register char *base;
  register char *mgr;
  float f31;
  float f27;
  float f30;
  float opacity;
  float now;
  int c1;
  int c2;
  int c3;
  void *obj1;
  void *obj2;
  void *obj3;
  void *obj4;
  void *obj5;
  void *obj6;
  float w;
  float v;
  float ratio;
  float r1;
  float r2;
  float ease;
  float rem;
  float t;
  float interp;
  mgr = (char *) gEffectManager;
  base = (char *) lbl_803395D8;
  subject = GetPlayerCarIndex(arg0);
  if (isNearlyZero(getSlipAngle((void *) getCarTableSlot(subject))) != 0)
  {
    return 0;
  }
__repair_literal = 1;

  if (((int) GetRacerCount()) > __repair_literal)
  {
    showPaneText(*((void **) (mgr + 0xE4)), lbl_8055AE58);
    return 1;
  }
  entry = mgr + (subject * 0x1C);
  (*((Pane **) (mgr + 0xE4)))->update();
  opacity = clampFloat(*((float *) (entry + 4)), sSlipZero, lbl_80562C20);
  f27 = lbl_8055AE40 / getGlobalTimeScale();
  f30 = f27 / lbl_80562C24;
  now = getGameTimeSeconds();
  f31 = floatMax(sSlipZero, f27 - (now - (*((float *) (entry + 8)))));
  if ((f31 > (f27 - f30)) || ((*((unsigned char *) (entry + 0xC))) == 0))
  {
    c1 = packRGBAColor(0xFF, 0x1E, 0x64, 0xF0);
    c2 = packRGBAColor(0xFF, 0xF0, 0x32, 0);
    lerpPackedColor(c1, c2, opacity);
    drawArtPanelThroughObject(*((void **) (mgr + 0xE4)), (int) (base + 0xAC), -1, *((int *) (mgr + 0xF0)));
    drawArtPanelThroughObject(*((void **) (mgr + 0xE4)), (int) (base + 0xB8), -1, *((int *) (mgr + 0xF0)));
    obj1 = (*((Pane **) (mgr + 0xE4)))->get(base + 0xC4);
    obj2 = (*((Pane **) (mgr + 0xE4)))->get(base + 0xD4);
    if ((obj1 != 0) && (obj2 != 0))
    {
      w = *((float *) (((char *) obj1) + 0x10));
      ratio = w / (w + (*((float *) (((char *) obj2) + 0x10))));
      r1 = remapRange(sSlipZero, ratio, sSlipZero, lbl_80562C20, opacity);
      r2 = remapRange(ratio, lbl_80562C20, sSlipZero, lbl_80562C20, opacity);
      copyDrawRectDescriptor(&m, obj1);
      m.w *= r1;
      m.h *= r1;
      ((void (*)(void *, int, int, float)) drawArtPanel)(&m, -1, *((int *) (mgr + 0xF0)), m.w);
      copyDrawDesc(&m, obj2);
      m.w *= r2;
      m.h *= r2;
      ((void (*)(void *, int, int, float)) drawArtPanel)(&m, -1, *((int *) (mgr + 0xF0)), m.w);
    }
    packRGBAColor((unsigned char) ((int) (lbl_80562C28 * opacity)), 0xFF, 0xFF, 0xFF);
    if ((*((unsigned char *) (entry + 0xC))) == 0)
    {
      showPaneText(*((void **) (mgr + 0xE4)), base + 0xE4);
    }
    if (isNearlyZero(f31) != 0)
    {
      rem = fmodSingle((lbl_80562C2C * getGameTimeSeconds()) * getGlobalTimeScale(), lbl_80562C20);
      if (rem < lbl_80562C30)
      {
        v = remapRange(sSlipZero, lbl_80562C30, sSlipZero, lbl_80562C20, rem);
      }
      else
      {
        v = remapRange(lbl_80562C30, lbl_80562C20, lbl_80562C20, sSlipZero, rem);
      }
      c3 = packRGBAColor((unsigned char) ((int) (lbl_80562C28 * v)), 0xFF, 0xFF, 0xFF);
      drawArtPanelThroughObject(*((void **) (mgr + 0xE4)), (int) (base + 0xF0), c3, *((int *) (mgr + 0xEC)));
      drawArtPanelThroughObject(*((void **) (mgr + 0xE4)), (int) (base + 0xFC), c3, *((int *) (mgr + 0xEC)));
      if ((rem > lbl_80562C34) && (rem < lbl_80562C38))
      {
        drawArtPanelDefaultColor(*((void **) (mgr + 0xE4)), (int) (base + 0x10C), *((int *) (mgr + 0xEC)));
      }
      else
      {
        drawArtPanelDefaultColor(*((void **) (mgr + 0xE4)), (int) (base + 0x118), *((int *) (mgr + 0xEC)));
      }
      ease = smoothStepSigned(v);
      obj3 = (*((Pane **) (mgr + 0xE4)))->get(base + 0x124);
      obj4 = (*((Pane **) (mgr + 0xE4)))->get(base + 0x130);
      if ((obj3 != 0) && (obj4 != 0))
      {
        copyDrawRectDescriptor(&m2, obj3);
        pair = lerpVec2((const float *) (((char *) obj3) + 4), (const float *) (((char *) obj4) + 4), ease);
        copyPoint2D((float *) (((char *) &m2) + 4), (const float *) (&pair));
        drawArtPanelWithDefaultColor((int) &m2, *((int *) (mgr + 0xEC)));
      }
      showPaneText(*((void **) (mgr + 0xE4)), base + 0x13C);
    }
  }
  if ((isNearlyZero(f31) == 0) && ((*((unsigned char *) (entry + 0xC))) != 0))
  {
    t = lbl_8055AE40 / getGlobalTimeScale();
    interp = remapRange(t - f30, t - (t * lbl_80562C30), sSlipZero, lbl_80562C20, f31);
    ease = smoothStepSigned(interp);
    obj5 = (*((Pane **) (mgr + 0xE4)))->find(base + 0xE4);
    obj6 = (*((Pane **) (mgr + 0xE4)))->find(base + 0x148);
    if ((obj5 != 0) && (obj6 != 0))
    {
      hudPrintFormatted(obj5, obj6, getLocalizedText(base + 0x154), ease);
    }
  }
  getRaceStateBlock();
  return 1;
}
#pragma cplusplus off
void drawArtPanel(int, int);
/* Draws the art panel with the default colour index (-1), like drawArtPanelDefaultColor but without the vtable lookup. */ void drawArtPanelWithDefaultColor(int object, int value) { ((void (*)(int, int, int))drawArtPanel)(object, -1, value); }

#pragma cplusplus on
struct Dummy_801DFE50 {
    virtual void d0() {}
    virtual void d1() {}
    virtual void d2() {}
    virtual void d3() {}
    virtual void d4() {}
};
extern "C" void drawArtPanelDefaultColor(void *object, int unused, int value) {
    /* Draw the art panel the object's vtable slot 2 returns, with the default colour (-1). */
    struct ObjectVTable {
        virtual void d0();
        virtual void d1();
        virtual void *getTarget();
    };
    void *target = ((ObjectVTable *)object)->getTarget();
    ((void (*)(void *, int, int))drawArtPanel)(target, -1, value);
}
#pragma cplusplus reset

/* Single-precision fmod: double remainder fmodThunk(a, b) rounded to float. */ float fmodSingle(double a, double b) {
    /* Single-precision fmod: compute the double-precision remainder fmodThunk(x, y) and round it to float. */
    return (float)((double (*)(double, double))fmodThunk)(a, b);
}

typedef void (*Fn)(void *);
#pragma cplusplus on
extern "C" void drawArtPanelThroughObject(void *object, int unused, int color, int drawList) {
    /* Draw the art that the object's vtable returns (slot 2) with the given colour index and draw list. */
    struct ObjectVTable {
        virtual void d0();
        virtual void d1();
        virtual void *getTarget();
    };
    void *target = ((ObjectVTable *)object)->getTarget();
    ((void (*)(void *, int, int))drawArtPanel)(target, color, drawList);
}
#pragma cplusplus reset
/* Return the vehicle stored in the car table (gCarTable) at the given slot index. */
/* Return the vehicle stored in the car table (gCarTable) at the given slot index. */ int getCarTableSlot(int index) { return gCarTable[index]; }

/* One slip/skid instance: how far one vehicle's tyres have been sliding, and
 * the sound zone and screen effect that slip has reached.  resetSlipRecord sets one
 * up, clearAllSlipRecords clears them all and updateSlipSkidEffects runs them once a frame. */
struct SlipRecord {
    float charge;           /* 0x00: 0.15..1.0, how strong the effect is */
    float timer;            /* 0x04: when it was raised; < 0 while waiting */
    unsigned char active;   /* 0x08: it has been raised */
    char pad09[3];          /* 0x09 */
    float elapsed;          /* 0x0C: seconds it has been running */
    float slip;             /* 0x10: slip built up since it started */
    unsigned char started;  /* 0x14: its sound has been started */
    char pad15[3];          /* 0x15 */
    int zone;               /* 0x18: sound zone that slip reached, -1 none */
};

/* The manager built by fn_801DF6FC (the object in gEffectManager) holds one slip
 * record per vehicle of gCarTable, starting at its +4.  Its setters address
 * slot i as the object plus i * 0x1C, so a slot begins one word before the
 * record it holds: that word is the previous slot's zone. */
struct SlipSlot {
    int prevZone;             /* 0x00: the previous slot's SlipRecord.zone */
    struct SlipRecord record; /* 0x04 */
};

/* Start one vehicle's slip/skid record in the manager at gEffectManager: the
 * effect begins at its minimum charge, unraised and inactive, its timers and
 * sound zone cleared, and its slip is seeded from the speed the vehicle already
 * has (20 * 2 * speed / 53.3333) so that a vehicle which is already sliding
 * reaches the sound zones updateSlipSkidEffects tests without waiting for it to build up. */
void resetSlipRecord(int carIndex) {
    #define SLIP_SEED_SCALE f32Twenty /* 20.0 */
    #define SLIP_SPEED_SCALE f32Two /* 2.0 */
    #define SLIP_SEED_LIMIT f32SeedLimit /* 53.3333 */
    struct SlipSlot *slot = (struct SlipSlot *)((char *)gEffectManager + carIndex * 0x1C);
    void *vehicle = ((void **)gCarTable)[carIndex];
    float longAgo = -100.0f;
    float zero = 0.0f;
    float minCharge = 0.15f;

    slot->record.charge = minCharge;
    slot->record.elapsed = zero;
    slot->record.timer = longAgo;
    slot->record.active = 0;
    slot->record.slip =
        SLIP_SEED_SCALE * (SLIP_SPEED_SCALE * PSVECMag((char *)vehicle + 0x118)) / SLIP_SEED_LIMIT;
    slot->record.started = 0;
    slot->record.zone = -1;
    #undef SLIP_SEED_SCALE
    #undef SLIP_SPEED_SCALE
    #undef SLIP_SEED_LIMIT
}

extern float lbl_8055AE40, lbl_80562C18, lbl_80562C4C, sSlipZero;
extern double __fabs(double);
__declspec(section ".data") extern float s_floatEpsilon;
extern float lbl_80562C30, lbl_80562C20, lbl_80562C28;
extern double lbl_80562C50;
extern int sScreenWidth;
extern char lbl_80339738[];
extern int GetPlayerCarIndex(int);
extern int getRecordPlayerCount(void);
extern int isArenaSlotAvailable(int);
extern int isPhysicsReady(void);
extern int isSubTaskChallengeOver(void);
extern float getGameTimeSeconds(void);
extern float getDisplayAspectScale(void);
extern void drawPaneQuad(void *);
#pragma push
#pragma processor 750
#pragma cplusplus on
extern "C" void drawWhiteoutFlash(void) {
    /* Render the "whiteout" screen flash: derive a 0..1 opacity from how long
     * ago the event fired, write white-with-alpha into the "whiteout" menu pane,
     * set its width and refresh it, guarded on the active game/subsystem state.
     *   WO_DURATION/WO_DURATION_DIV = 1.5/3 -> 0.5s half-window,
     *   WO_MIN_ALPHA/WO_MAX_ALPHA = 0/1, WO_ALPHA_SCALE = 255,
     *   WO_FADE_SCALE = 0.5, WO_TIME_OFFSET = 0.1, WO_REF_WIDTH = 640. */
    #define WO_DURATION      lbl_8055AE40
    #define WO_DURATION_DIV  lbl_80562C18
    #define WO_MIN_ALPHA     sSlipZero
    #define WO_MAX_ALPHA     lbl_80562C20
    #define WO_ALPHA_SCALE   lbl_80562C28
    #define WO_FADE_SCALE    lbl_80562C30
    #define WO_TIME_OFFSET   lbl_80562C4C
    #define WO_EPSILON       s_floatEpsilon
    #define WO_REF_WIDTH     sScreenWidth

    register int subjectIndex;
    register float halfWindow;
    register float remaining;
    float temp;
    float fadeStart;
    float fade;
    float opacity;
    register void *whiteoutPane;
    void *manager;
    void *(*findFn)(void *, const char *);

    manager = gEffectManager;
    subjectIndex = GetPlayerCarIndex(0);
    if (getRecordPlayerCount() == 1 && isArenaSlotAvailable(subjectIndex) && !isPhysicsReady() && !isSubTaskChallengeOver()) {
        halfWindow = WO_DURATION / WO_DURATION_DIV;
        temp = getGameTimeSeconds() - *(float *)((char *)manager + subjectIndex * 0x1C + 8);
        temp = halfWindow - temp;
        temp = WO_TIME_OFFSET + temp;
        remaining = WO_MIN_ALPHA;
        remaining = (remaining > temp) ? remaining : temp;

        if (!((float)__fabs((double)remaining) <= WO_EPSILON)) {
            whiteoutPane = *(void **)((char *)manager + 0xE4);
            whiteoutPane = ((MenuResource_801DFFB4 *)whiteoutPane)->find(lbl_80339738);
            fadeStart = halfWindow * WO_FADE_SCALE;
            opacity = WO_MAX_ALPHA;
            fade = (remaining - fadeStart) / (WO_TIME_OFFSET - fadeStart);
            opacity = (opacity < fade) ? opacity : fade;
            opacity = (opacity > WO_MIN_ALPHA) ? opacity : WO_MIN_ALPHA;
            *(int *)((char *)whiteoutPane + 0x18) = ((int)(opacity * WO_ALPHA_SCALE + WO_MIN_ALPHA) << 24) | 0xFFFFFF;
            temp = getDisplayAspectScale();
            *(float *)((char *)whiteoutPane + 0x10) = (float)WO_REF_WIDTH / temp;
            drawPaneQuad(whiteoutPane);
        }
    }

    #undef WO_DURATION
    #undef WO_DURATION_DIV
    #undef WO_MIN_ALPHA
    #undef WO_MAX_ALPHA
    #undef WO_ALPHA_SCALE
    #undef WO_FADE_SCALE
    #undef WO_TIME_OFFSET
    #undef WO_EPSILON
    #undef WO_REF_WIDTH
}
#pragma pop
#pragma cplusplus on
extern "C" void unregisterManager(void *);
extern "C" void releaseTextureRef(int);
extern "C" void *destroyEffectManager(void *manager, int shouldFree) {
    /* Scalar deleting destructor for the effect manager (the object fn_801DF6FC
     * builds and stores in gEffectManager): destroy the owned subobjects and
     * release the texture slots it holds, clear the global, run the base-class
     * destructor, and free the storage when shouldFree > 0. Returns the object. */
    struct Owned {
        virtual void release(int);   /* virtual destructor, 1 = delete children too */
    };
    Owned *owned;
    char *slot;
    int i;
    void *result = manager;

    if (manager != 0) {
        owned = *(Owned **)((char *)manager + 0x10C);
        *(void **)manager = lbl_80339744;    /* this class's vtable */
        if (owned != 0) {
            if (owned != 0)
                owned->release(1);
        }

        slot = (char *)manager;
        i = 0;
        do {
            owned = *(Owned **)(slot + 0xFC);   /* slots at 0xFC, 0x100, 0x104 */
            if (owned != 0) {
                if (owned != 0)
                    owned->release(1);
            }
            ++i;
            slot += 4;
        } while (i < 3);

        owned = *(Owned **)((char *)manager + 0xF8);
        if (owned != 0) {
            if (owned != 0)
                owned->release(1);
        }

        releaseTextureRef(*(int *)((char *)manager + 0xF4));   /* release texture slots */
        releaseTextureRef(*(int *)((char *)manager + 0xEC));
        releaseTextureRef(*(int *)((char *)manager + 0xE8));
        releaseTextureRef(*(int *)((char *)manager + 0xF0));
        gEffectManager = 0;

        owned = *(Owned **)((char *)manager + 0xE4);     /* whiteout menu pane */
        if (owned != 0)
            owned->release(1);

        if (manager != 0) {
            *(void **)manager = sNw4rEffectVTable;            /* base-class vtable */
            unregisterManager(manager);                        /* base-class destructor */
        }
        if (shouldFree > 0)
            fn_80128668(manager);
    }
    return result;
}
#pragma cplusplus reset

/* No-op stub. */
/* Empty stand-in for an effect unit's update/callback slot. */ void noopEffectUnitStub(void) {

}

/* No-op stub. */
/* Empty stand-in for an effect unit's update/callback slot. */ void noopStub801E02AC(void) {

}

void clearAllSlipRecords(void *manager) {
    /* Clear every vehicle's slip/skid record: zero the charge, elapsed time and
       slip, clear the two flags, put the activation timer far in the past and
       set the sound zone to -1 (none). */
    float zeroValue;
    float inactiveTimer;
    struct SlipRecord *record;
    int i;
    inactiveTimer = sSlipTimerInactive;
    zeroValue = sSlipZero;
    record = (struct SlipRecord *)((char *)manager + 4);
    i = 0;
    while (i < gCarCount) {
        record->active = 0;
        i++;
        record->timer = inactiveTimer;
        record->elapsed = zeroValue;
        record->slip = zeroValue;
        record->started = 0;
        record->zone = -1;
        record->charge = zeroValue;
        record++;
    }
}

/* The record layout is in struct SlipRecord, above resetSlipRecord; the array
 * starts at the manager's +4 and holds gCarCount records, one per vehicle
 * of gCarTable. */

extern void *getRaceStateBlock(void);
extern void dispatchBetaraceEvent(int, int, float);
extern int isSceneActive(void);
extern float PSVECDotProduct(void *, void *);
extern void *getArenaMaster(void);
extern double __fabs(double);
extern float lbl_8055AE34, lbl_8055AE38, lbl_8055AE3C, sCurrentGameTime;
extern float lbl_80562C58, lbl_80562C5C, lbl_80562C60, lbl_80562C64, lbl_80562C68, lbl_80562C6C, lbl_80562C70, lbl_80562C74;
__declspec(section ".data") extern float s_floatEpsilon;

extern void *getRaceStateBlock(void);
extern void dispatchBetaraceEvent(int, int, float);
extern int isSceneActive(void);
extern float PSVECDotProduct(void *, void *);
extern void *getArenaMaster(void);
extern float lbl_8055AE34, lbl_8055AE38, lbl_8055AE3C, sCurrentGameTime;
extern float lbl_80562C58, lbl_80562C5C, lbl_80562C60, lbl_80562C64, lbl_80562C68, lbl_80562C6C, lbl_80562C70, lbl_80562C74;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
/* One frame of the slip/skid effects the manager built by fn_801DF6FC holds.
 *
 * For every running instance (one per vehicle in gCarTable) it adds a
 * frame to the instance's timers and, while its sound has not started yet,
 * builds up slip from the vehicle's speed and spin; once that slip passes a
 * named zone's threshold the zone's sound is started.  A waiting instance
 * charges up while the vehicle is slipping, and reaching full charge - or
 * the slip stopping - raises the effect and pokes one of the manager's three
 * cycling effect objects to play it; a raised or never-started instance then
 * fades back down and tells the sound manager about the change.
 */
/* Run one frame of the slip/skid effects: build each vehicle's slip from speed/spin, start the zone sound at its threshold, charge/raise the effect and cycle a screen-effect object, then fade and notify the sound manager of changes. */ extern "C" void updateSlipSkidEffects(void *manager) {
    struct FxIface {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
        virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
        virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
        virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
        virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
        virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
        virtual void notify(int, int);   /* slot 0xA0: instance, vehicle field 0x26A4 */
    };
    char *vehicle;
    char *zone;
    int *vehicles;
    struct SlipRecord *entry;
    int i, j, changed, muted;
    float fadeStep, chargeMin, chargeDecay, fullCharge, chargeMax, chargeStep, zero,
          slipScale, spinLimit, speedLimit, frameTime, time, sinceSlip, slipLimit,
          timerValue, timeDiv;
    if ((((int *)getRaceStateBlock())[1] & 0x4000) != 0) return;   /* session flags */
    vehicles = gCarTable;
    zero = sSlipZero; chargeStep = lbl_80562C4C; chargeMax = lbl_80562C68;
    entry = (struct SlipRecord *)((char *)manager + 4);
    chargeDecay = lbl_80562C6C; chargeMin = lbl_80562C3C;
    i = 0;
    frameTime = lbl_80562C58; speedLimit = lbl_80562C60; slipScale = lbl_80562C5C; spinLimit = lbl_80562C64;
    fadeStep = lbl_80562C70; timerValue = lbl_80562C74; timeDiv = lbl_80562C18; fullCharge = lbl_80562C20;
    for (; i < gCarCount; vehicles++, entry++, i++) {
        vehicle = (char *)*vehicles;
        if ((float)__fabs((double)*(float *)(vehicle + 0x2690)) <= s_floatEpsilon) continue;
        entry->elapsed += frameTime;
        if (entry->started == 0) {
            float spin = PSVECMag(vehicle + 0x124);
            float velocity = PSVECMag(vehicle + 0x118);
            entry->slip += frameTime * (lbl_8055AE34 * velocity + lbl_8055AE38 * spin);
            muted = ((int *)getRaceStateBlock())[1] == 0x180201;
            if (!muted && entry->elapsed > lbl_8055AE3C) {
                entry->zone = -1;
                zone = (char *)manager;
                for (j = 0; j < *(int *)((char *)manager + 0x1B0); zone += 0x28, j++) {
                    if (entry->slip > *(float *)(zone + 0x110)) entry->zone = j;
                }
                if (entry->zone >= 0)
                    dispatchBetaraceEvent(i, 4, *(float *)((char *)manager + entry->zone * 0x28 + 0x134));
                entry->started = 1;
            }
        }
        {
            float speed = *(float *)(vehicle + 0x25D4);
            time = sCurrentGameTime;
            sinceSlip = time - *(float *)(vehicle + 0x26A0);
            slipLimit = lbl_80562C5C;
            if (speed > speedLimit || PSVECDotProduct(vehicle + 0x124, vehicle + 0x124) > spinLimit)
                slipLimit *= slipScale;
        }
        changed = 0;
        if (entry->timer < zero && entry->active == 0) {
            if (*(unsigned char *)(vehicle + 0x260E) != 0 && sinceSlip < slipLimit && getRecordPlayerCount() == 1) {
                entry->charge += chargeStep;
                if (*(int *)((char *)manager + *(int *)((char *)manager + 0x108) * 4 + 0xFC) != 0 && *(int *)(vehicle + 0x1F0) == 0x50 && isSceneActive() == 0) {
                    char *effect = (char *)*(int *)((char *)manager + *(int *)((char *)manager + 0x108) * 4 + 0xFC);
                    effect[0x49] = 1; effect[0x4B] = 0; effect[0x4A] = 0;
                    *(int *)((char *)manager + 0x108) = (*(int *)((char *)manager + 0x108) + 1) % 3;
                }
            }
            if (entry->charge >= chargeMax) {
                entry->charge = fullCharge;
                entry->active = 1;
                entry->timer = time;
                if (*(int *)((char *)manager + 0xF8) != 0 && *(int *)(vehicle + 0x1F0) == 0x50 && isSceneActive() == 0) {
                    char *effect = (char *)*(int *)((char *)manager + 0xF8);
                    effect[0x49] = 1; effect[0x4B] = 0; effect[0x4A] = 0;
                }
            } else if (sinceSlip >= slipLimit) {
                entry->timer = time;
                if (*(int *)((char *)manager + 0x10C) != 0 && *(int *)(vehicle + 0x1F0) == 0x50 && isSceneActive() == 0) {
                    char *effect = (char *)*(int *)((char *)manager + 0x10C);
                    effect[0x49] = 1; effect[0x4B] = 0; effect[0x4A] = 0;
                }
            } else {
                float down = entry->charge - chargeDecay;
                entry->charge = down > chargeMin ? down : chargeMin;
            }
        } else {
            if (entry->active == 0) {
                float down = entry->charge - fadeStep;
                entry->charge = down > zero ? down : zero;
            }
            if (time - entry->timer > lbl_8055AE40 / timeDiv) {
                changed = 1;
                if (entry->active != 0) {
                    *(float *)(vehicle + 0x258C) = timerValue;
                    *(unsigned char *)(vehicle + 0x259D) = 0;
                }
            }
        }
        if (changed != 0) {
            FxIface *o = (FxIface *)getArenaMaster();
            o->notify(i, *(int *)(vehicle + 0x26A4));
        }
    }
}
#pragma cplusplus reset
#pragma pop
