// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

struct RenderWords5 { unsigned int words[5]; };
struct RenderWords3 { unsigned int words[3]; };
extern int lbl_80344EA0[];
extern char lbl_80344FE0[];
extern char lbl_80345098[];
extern float lbl_80498EAC[3];
extern float lbl_8055F398;
extern float lbl_80563AEC;
extern float lbl_80563AF0;
__declspec(section ".sdata2") extern double lbl_80563B00;
__declspec(section ".rodata") extern float s_floatEpsilon;
__declspec(section ".sdata") extern unsigned char lbl_8055C380[];
extern unsigned char lbl_8055F67C;

extern float lbl_80563AE8;
extern void suppressUiKeySound(void);
extern void playUiSound(int);
extern unsigned char *getAchievementLevelName(int, int);
extern int boundedSprintf(char *, int, const char *, int);
extern const char sLevelFmt[];
extern char lbl_8055C38C;
static inline int IsLowAndFlagged_(void *obj) {
    int result = 0;
    if (*(float *)((char *)obj + 0xCC) < lbl_80563AE8 && *(unsigned char *)((char *)obj + 0xC5) != 0) {
        result = 1;
    }
    return result;
}
extern void *createUIObjects(void);
extern int lbl_80344DE0[];
extern void *achievementBanner;
extern int MRModel_ReleaseModel(int);
extern int releaseTextureRef(int);
extern int fn_80128668(void *);
extern int lbl_80345158;
extern float sUnitFloat;
extern float lbl_80563B14;
extern double mslSqrt(double);
extern float PSVECDotProduct();
#pragma push
#pragma cplusplus on
#pragma pool_strings off
#pragma optimize_for_size on
#pragma scheduling invalid_target
extern "C" void registerAchievementSounds(void) {
    /* Register the achievement sound effects in the global sound bank. */
    class SoundBank {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void apply(void *, void *, int);
    };
    SoundBank *bank = (SoundBank *)createUIObjects();
    achievementBanner = bank;
    bank->apply("achieve_enter\0\0", "a_achieve.sfx\0\0", 0);
    ((SoundBank *)achievementBanner)->apply("achieve_trophy\0", "a_trophy1.sfx\0\0", 0);
    ((SoundBank *)achievementBanner)->apply("achieve_tally\0\0", "a_tally.sfx\0\0\0\0", 1);
}
#pragma pop

#pragma push
#pragma dont_inline on
#pragma cplusplus on
extern "C" void destroyAchievementBannerSingleton(void) {
    /* Destroy the global achievement banner and clear the singleton pointer. */
    class AchievementBanner {
    public:
        virtual void destroy(int);
    };
    if (achievementBanner != 0) {
        ((AchievementBanner*)achievementBanner)->destroy(1);
    }
    achievementBanner = 0;
}
#pragma cplusplus reset
#pragma pop
struct Loc_8025AA90 {
    float v8[3];
    float v14[3];
    float v20[3];
    float v2C[3];
    float v38[3];
    float v44[3];
    float v50[3];
    float rot[9];
    unsigned char info[0x60];
};

#pragma push
#pragma dont_inline on
/* Disabled feature gate: always reports false, so the achievement-row bonus path stays off (row rank > 1 is the only way past). */ int isAchievementUnlockFeatureEnabled(void) { /* Achievement/menu predicate stub: always reports false, so callers take their default path. */ int isEnabled = 0; return isEnabled; }
#pragma pop

extern void *operatorNew(int, const char *);
extern int getAchievementSrcCoefId(int, int, int, const void *, const void *);
extern int RegisterTextureByName(void *, int, float);
extern int runDescriptorUiFlow(int *, int, int, int);
extern void setUiAnimeForceActiveFlag(void);
extern void requestSpeakerRefreshSkip(void);
extern int isAchievementUnlockFeatureEnabled(void);
extern void onAchievementScriptValue(int, float);
extern char lbl_803450F8[];
extern int lbl_80498E98[5];
extern int lbl_802FA63C[5];
extern char dbgEmptyLabel[];
extern char sEmptyItemLabel[];
extern char lbl_8055C260[];
extern char lbl_8055C264[];
extern char lbl_8055C26C[];
extern char lbl_8055C274[];
extern char lbl_8055C27C[];
extern char lbl_8055C284[];
extern char lbl_8055C28C[];
#pragma cplusplus on
#pragma scheduling invalid_target
__declspec(section ".sdata") extern char dbgEmptyLabel[];
__declspec(section ".sdata") extern char sEmptyItemLabel[];
__declspec(section ".sdata") extern char lbl_8055C260[];
__declspec(section ".sdata") extern char lbl_8055C264[];
__declspec(section ".sdata") extern char lbl_8055C26C[];
__declspec(section ".sdata") extern char lbl_8055C274[];
__declspec(section ".sdata") extern char lbl_8055C27C[];
__declspec(section ".sdata") extern char lbl_8055C284[];
__declspec(section ".sdata") extern char lbl_8055C28C[];
__declspec(section ".rodata") extern int lbl_80345158;
extern "C" int fn_80259224(void **arg0) {
    extern float sNullFloat;
    extern unsigned char *getAchievementLevelName(int, int);
    extern int boundedSprintf(char *, int, const char *, int);
    extern int getAchievementLevelValue(int, int);
    extern int getAchievementSrcCoefId(int, int, int, const void *, const void *);
    extern void onAchievementScriptValue(int, float);
    extern char lbl_803450F8[];
    extern int lbl_80498E98[5];
    extern int lbl_802FA63C[5];
    class Dialog_80259224 {
    public:
        virtual void destroy(int);
    };
    unsigned int frame[0x9E];
    unsigned int i;
    register unsigned char *src;
    long size;
    void *button;
    int n;
    void *buttonA;
    register void *buttonB;
    register unsigned char *dst;
    unsigned char c;
    int count;
    register unsigned int result;
    void *dialog = (char *)frame + 0xC0 - 8;

    *(int *)(((char *)frame + 0x110 - 8)) = -1;
    *(char **)(dialog) = (char *)&lbl_80345158;
    *(float *)(((char *)frame + 0x144 - 8)) = sUnitFloat;
    *(float *)(((char *)frame + 0x148 - 8)) = sNullFloat;
    *(float *)(((char *)frame + 0x14C - 8)) = sNullFloat;
    *(float *)(((char *)frame + 0x150 - 8)) = sNullFloat;
    *(float *)(((char *)frame + 0x154 - 8)) = sUnitFloat;
    *(float *)(((char *)frame + 0x158 - 8)) = sNullFloat;
    *(float *)(((char *)frame + 0x15C - 8)) = sNullFloat;
    *(float *)(((char *)frame + 0x160 - 8)) = sNullFloat;
    *(float *)(((char *)frame + 0x164 - 8)) = sUnitFloat;
    *(unsigned char *)(((char *)frame + 0xC4 - 8)) = 0;
    *(unsigned char *)(((char *)frame + 0xF6 - 8)) = 0;
    *(void **)(((char *)frame + 0x168 - 8)) = (void *)RegisterTextureByName((char *)lbl_80344DE0 + 0x108, 0, sUnitFloat);
    *(unsigned char *)(((char *)frame + 0x10A - 8)) = 0;
    *(int *)(((char *)frame + 0x10C - 8)) = 5;

    if (isAchievementUnlockFeatureEnabled() != 0) {
        buttonA = operatorNew(0x78, (char *)lbl_80344DE0 + 0x114);
        if (buttonA) {
            int owner = *(int *)((char *)arg0 + 0x18);
            *(int *)((char *)buttonA + 0x14) = 0;
            *(void **)buttonA = lbl_803450F8;
            *(void **)((char *)buttonA + 0x18) = dialog;
            *(int *)((char *)buttonA + 0x70) = owner;
            *(int *)((char *)buttonA + 0x1C) = 5;
            *(unsigned char *)((char *)buttonA + 0x20) = 0;
            *(int *)((char *)buttonA + 0x74) = 5;
        }
        button = buttonA;
    } else {
        buttonB = operatorNew(0x78, (char *)lbl_80344DE0 + 0x114);
        if (buttonB) {
            int owner;
            size = *(int *)((char *)arg0 + 0xC8);
            owner = *(int *)((char *)arg0 + 0x18);
            *(int *)((char *)buttonB + 0x14) = 0;
            *(void **)buttonB = lbl_803450F8;
            *(void **)((char *)buttonB + 0x18) = dialog;
            *(int *)((char *)buttonB + 0x1C) = size;
            *(int *)((char *)buttonB + 0x70) = owner;
            *(unsigned char *)((char *)buttonB + 0x20) = 0;
            *(int *)((char *)buttonB + 0x74) = size;
        }
        button = buttonB;
    }

    size = *(int *)((char *)arg0 + 0xC8);
    *(volatile int *)(((char *)frame + 0x10C - 8)) = (int)size;
    src = getAchievementLevelName(*(int *)((char *)arg0 + 0x18), size);
    if (src) {
        dst = (unsigned char *)(((char *)frame + 0xC4 - 8));
        count = 0x32;
        for (;;) {
            --count;
            if (0 >= count) {
                dst[-1] = 0;
                break;
            }
            c = *src++;
            *dst++ = c;
            if ((signed char)c == 0)
                break;
        }
    } else {
        *(unsigned char *)(((char *)frame + 0xC4 - 8)) = 0;
    }
    if (size > 0) {
        ((int (*)(char *, int, const char *, ...))boundedSprintf)((char *)(((char *)frame + 0xF6 - 8)), 0x14, (char *)lbl_80344DE0 + 0x128, size);
    } else {
        *(unsigned char *)(((char *)frame + 0xF6 - 8)) = 0;
    }
    *(unsigned char *)(((char *)frame + 0x10A - 8)) = 1;
    for (i = 1; i <= 5; ++i) {
        ((int (*)(char *, int, const char *, ...))boundedSprintf)(((char *)frame + 0x20 - 8) + ((i - 1) << 2) + (i - 1), 0x20, lbl_8055C260,
                    getAchievementLevelValue(*(int *)((char *)arg0 + 0x18), i));
    }

    *(void **)(((char *)frame + 0x188 - 8)) = button;
    *(void **)(((char *)frame + 0x174 - 8)) = onAchievementScriptValue;
    *(int *)(((char *)frame + 0x170 - 8)) = 8;
    *(void **)(((char *)frame + 0x16C - 8)) = dbgEmptyLabel;
    *(int *)(((char *)frame + 0x178 - 8)) = 2;
    *(int *)(((char *)frame + 0x17C - 8)) = 0;
    *(int *)(((char *)frame + 0x180 - 8)) = 0;
    *(int *)(((char *)frame + 0x184 - 8)) = 5;
    *(int *)(((char *)frame + 0x18C - 8)) = 0;
    *(int *)(((char *)frame + 0x190 - 8)) = 0;
    *(void **)(((char *)frame + 0x194 - 8)) = lbl_8055C264;
    *(void **)(((char *)frame + 0x19C - 8)) = dialog;
    *(int *)(((char *)frame + 0x198 - 8)) = 0x13;
    *(int *)(((char *)frame + 0x1A0 - 8)) = 0;
    *(int *)(((char *)frame + 0x1A4 - 8)) = 0;
    *(int *)(((char *)frame + 0x1AC - 8)) = 3;
    *(void **)(((char *)frame + 0x1A8 - 8)) = lbl_8055C264;
    *(void **)(((char *)frame + 0x1B0 - 8)) = (char *)button + 0x20;
    *(int *)(((char *)frame + 0x1B4 - 8)) = 0;
    *(int *)(((char *)frame + 0x1B8 - 8)) = 0;

    result = getAchievementSrcCoefId(*(int *)((char *)arg0 + 0x18), 0x13, 5,
                         lbl_8055C264, lbl_8055C264);

    *(int *)(((char *)frame + 0x1C0 - 8)) = 3;
    *(void **)(((char *)frame + 0x1BC - 8)) = (char *)lbl_80344DE0 + 0x134;
    *(int *)(((char *)frame + 0x1C4 - 8)) = result;
    *(int *)(((char *)frame + 0x1CC - 8)) = 0;
    *(int *)(((char *)frame + 0x1C8 - 8)) = 0;
    *(int *)(((char *)frame + 0x1D4 - 8)) = 3;
    *(void **)(((char *)frame + 0x1D0 - 8)) = (char *)lbl_80344DE0 + 0x148;
    *(int *)(((char *)frame + 0x1D8 - 8)) = *((int *)((char *)lbl_80344DE0 + 0xC0 +
                                    *(int *)((char *)arg0 + 0x24) * 8) + 1);
    *(int *)(((char *)frame + 0x1E0 - 8)) = 0;
    *(int *)(((char *)frame + 0x1DC - 8)) = 0;
    *(int *)(((char *)frame + 0x1E8 - 8)) = 3;
    *(void **)(((char *)frame + 0x1E4 - 8)) = lbl_8055C26C;
    *(void **)(((char *)frame + 0x1EC - 8)) = ((char *)frame + 0x20 - 8);
    *(int *)(((char *)frame + 0x1F0 - 8)) = 0;
    *(int *)(((char *)frame + 0x1F4 - 8)) = 0;
    *(int *)(((char *)frame + 0x1FC - 8)) = 3;
    *(void **)(((char *)frame + 0x1F8 - 8)) = lbl_8055C274;
    *(void **)(((char *)frame + 0x200 - 8)) = ((char *)frame + 0x25 - 8);
    *(int *)(((char *)frame + 0x204 - 8)) = 0;
    *(int *)(((char *)frame + 0x208 - 8)) = 0;
    *(int *)(((char *)frame + 0x210 - 8)) = 3;
    *(void **)(((char *)frame + 0x20C - 8)) = lbl_8055C27C;
    *(void **)(((char *)frame + 0x214 - 8)) = ((char *)frame + 0x2A - 8);
    *(int *)(((char *)frame + 0x218 - 8)) = 0;
    *(int *)(((char *)frame + 0x21C - 8)) = 0;
    *(int *)(((char *)frame + 0x224 - 8)) = 3;
    *(void **)(((char *)frame + 0x220 - 8)) = lbl_8055C284;
    *(void **)(((char *)frame + 0x228 - 8)) = ((char *)frame + 0x2F - 8);
    *(int *)(((char *)frame + 0x22C - 8)) = 0;
    *(int *)(((char *)frame + 0x230 - 8)) = 0;
    *(int *)(((char *)frame + 0x238 - 8)) = 3;
    *(void **)(((char *)frame + 0x234 - 8)) = lbl_8055C28C;
    *(void **)(((char *)frame + 0x23C - 8)) = ((char *)frame + 0x34 - 8);
    *(int *)(((char *)frame + 0x240 - 8)) = 0;
    *(int *)(((char *)frame + 0x244 - 8)) = 0;
    *(void **)(((char *)frame + 0x248 - 8)) = sEmptyItemLabel;
    *(int *)(((char *)frame + 0x24C - 8)) = 6;
    *(int *)(((char *)frame + 0x250 - 8)) = 0;
    *(int *)(((char *)frame + 0x254 - 8)) = -1;
    *(int *)(((char *)frame + 0x258 - 8)) = 0x1B;
    *(int *)(((char *)frame + 0x25C - 8)) = lbl_80498E98[0];
    *(int *)(((char *)frame + 0x260 - 8)) = lbl_80498E98[1];
    *(int *)(((char *)frame + 0x264 - 8)) = lbl_80498E98[2];
    *(int *)(((char *)frame + 0x268 - 8)) = lbl_80498E98[3];
    *(int *)(((char *)frame + 0x26C - 8)) = lbl_80498E98[4];

    *(int *)(((char *)frame + 0x08 - 8)) = lbl_802FA63C[0];
    *(int *)(((char *)frame + 0x10 - 8)) = lbl_802FA63C[2];
    *(void **)(((char *)frame + 0x0C - 8)) = ((char *)frame + 0x16C - 8);
    *(int *)(((char *)frame + 0x18 - 8)) = lbl_802FA63C[4];
    *(int *)(((char *)frame + 0x14 - 8)) = lbl_802FA63C[3];
    setUiAnimeForceActiveFlag();
    requestSpeakerRefreshSkip();
    n = runDescriptorUiFlow((int *)(((char *)frame + 0x08 - 8)), -0x3E7, -0x3E7, 1);

    if (button)
        ((Dialog_80259224 *)button)->destroy(1);

    *(char **)(dialog) = (char *)&lbl_80345158;
    if (*(int *)(((char *)frame + 0x110 - 8)) != -1) {
        MRModel_ReleaseModel(*(int *)(((char *)frame + 0x110 - 8)));
        *(int *)(((char *)frame + 0x110 - 8)) = -1;
    }
    releaseTextureRef(*(int *)(((char *)frame + 0x168 - 8)));
    return n;
}
#pragma scheduling on
#pragma cplusplus reset

/* Deleting destructor of the achievement dialog object (vtable lbl_80345158): release
 * its MR model resource (+0x50, -1 when none) and texture ref (+0xA8), then free the
 * dialog itself when shouldFree is set. */
void *destroyAchievementDialog(void *dialog, int shouldFree) {
    int resourceId;
    if (dialog != 0) {
        resourceId = *(int *)((char *)dialog + 0x50);
        *(void **)dialog = &lbl_80345158;
        if (resourceId != -1) {
            MRModel_ReleaseModel(resourceId);
            *(int *)((char *)dialog + 0x50) = -1;
        }
        releaseTextureRef(*(int *)((char *)dialog + 0xA8));
        if (shouldFree > 0)
            fn_80128668(dialog); /* Mem_freeObject: free through the ring heap */
    }
    return dialog;
}

/* Deleting-destructor helper: free the object with the ring allocator when deleteFlag is set, then return it. */ int freeObjectWhenDeleting4(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0)
        fn_80128668((void *)object);
    return object;
}

extern float sNullFloat;
extern float achievementCountLimit;
extern signed char achievementCountActive;
extern int uiAnimeScriptGetSetValue(void);
/* Achievement-dialog uiAnime script callback: forward to the animation get/set
 * handler, remember the animated value as the banner progress limit
 * (achievementCountLimit) and enable counting (achievementCountActive) when
 * the script mode is 2. uiAnimeScriptGetSetValue takes (channel, valuesOut, valueIn) but
 * here the caller's registers pass through untouched. */
void onAchievementScriptValue(int mode, float value) {
    uiAnimeScriptGetSetValue();
    achievementCountLimit = value;
    achievementCountActive = (mode - 2) == 0;
}

#pragma push
#pragma use_lmw_stmw off
extern int getAchievementLevel(int, int);
extern void fillAchievementCounterValuesThunk(void *);
extern int getLocalizedText(void *);
extern void setCreditsValFileName(void *);
extern char lbl_80345038[];
extern char lbl_8055C294[];
extern char lbl_8055C29C[], lbl_8055C2A4[], lbl_8055C2AC[], lbl_8055C2B8[];
extern char lbl_8055C2C0[], lbl_8055C2C8[], lbl_8055C2D0[], lbl_8055C2D8[];
extern char lbl_8055C2E0[], lbl_8055C2E8[], lbl_8055C2F0[], lbl_8055C2F8[];
extern char lbl_8055C300[], lbl_8055C308[], lbl_8055C310[], lbl_8055C318[];
extern char lbl_8055C320[], lbl_8055C328[], lbl_8055C330[], lbl_8055C338[];
extern char lbl_8055C340[], lbl_8055C348[], lbl_8055C350[], lbl_8055C358[];
extern char lbl_8055C360[], lbl_8055C368[], lbl_8055C370[], lbl_8055C378[];
typedef unsigned char u8;
typedef signed char s8;
#define FS(t, o) (*(t *)((char *)frame + (o) - 8))
typedef int (*fn9c8_t)(int, void *, void *, void *, void *, void *, void *, void *);
#define EF9C8 ((fn9c8_t)getAchievementSrcCoefId)
#define D8 ((int (*)(char *, int, const char *, ...))boundedSprintf)
int fn_8025978C(void **arg0)
{
  unsigned int frame[0x190];
  int size;
  int size2;
  int result;
  int n;
  int i;
  unsigned char *src;
  unsigned char *dst;
  unsigned long long c;
  void *sub;
  int *p30;
  achievementCountActive = 0;
  *((void **) ((((char *) frame) + 0x1B4) - 8)) = (void *) (&lbl_80345158);
  *((int *) ((((char *) frame) + 0x204) - 8)) = -1;
  *((float *) ((((char *) frame) + 0x23C) - 8)) = sNullFloat;
  *((float *) ((((char *) frame) + 0x238) - 8)) = sUnitFloat;
  *((float *) ((((char *) frame) + 0x240) - 8)) = sNullFloat;
  *((float *) ((((char *) frame) + 0x244) - 8)) = sNullFloat;
  *((float *) ((((char *) frame) + 0x248) - 8)) = sUnitFloat;
  *((float *) ((((char *) frame) + 0x24C) - 8)) = sNullFloat;
  *((float *) ((((char *) frame) + 0x250) - 8)) = sNullFloat;
  *((float *) ((((char *) frame) + 0x254) - 8)) = sNullFloat;
  *((float *) ((((char *) frame) + 0x258) - 8)) = sUnitFloat;
  *((u8 *) ((((char *) frame) + 0x1B8) - 8)) = 0;
  *((char *) ((((char *) frame) + 0x1EA) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x25C) - 8)) = RegisterTextureByName(((char *) lbl_80344DE0) + 0x108, 0, sUnitFloat);
  *((s8 *) ((((char *) frame) + 0x1FE) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x200) - 8)) = 5;
  *((void **) ((((char *) frame) + 0x108) - 8)) = (void *) (&lbl_80345158);
  *((int *) ((((char *) frame) + 0x158) - 8)) = -1;
  *((float *) ((((char *) frame) + 0x18C) - 8)) = sUnitFloat;
  *((float *) ((((char *) frame) + 0x190) - 8)) = sNullFloat;
  *((float *) ((((char *) frame) + 0x194) - 8)) = sNullFloat;
  *((float *) ((((char *) frame) + 0x198) - 8)) = sNullFloat;
  *((float *) ((((char *) frame) + 0x19C) - 8)) = sUnitFloat;
  *((float *) ((((char *) frame) + 0x1A0) - 8)) = sNullFloat;
  *((float *) ((((char *) frame) + 0x1A4) - 8)) = sNullFloat;
  *((float *) ((((char *) frame) + 0x1A8) - 8)) = sNullFloat;
  *((float *) ((((char *) frame) + 0x1AC) - 8)) = sUnitFloat;
  *((u8 *) ((((char *) frame) + 0x10C) - 8)) = 0;
  *((char *) ((((char *) frame) + 0x13E) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x1B0) - 8)) = RegisterTextureByName(((char *) lbl_80344DE0) + 0x108, 0, sUnitFloat);
  *((s8 *) ((((char *) frame) + 0x152) - 8)) = (*((u8 *) (((char *) arg0) + 0xC4))) == 0;
  *((void **) ((((char *) frame) + 0xE0) - 8)) = (void *) (&lbl_80345038);
  *((void ***) ((((char *) frame) + 0xF8) - 8)) = (void **) (&(*((void **) ((((char *) frame) + 0x1B4) - 8))));
  *((void **) ((((char *) frame) + 0xFC) - 8)) = arg0;
  *((int *) ((((char *) frame) + 0x100) - 8)) = (*((int *) (((char *) arg0) + 0x18))) & 0xFFFFu;
  *((int *) ((((char *) frame) + 0x104) - 8)) = *((int *) (((char *) arg0) + 0xC8));
  *((int *) ((((char *) frame) + 0xCC) - 8)) = 0;
  *((void **) ((((char *) frame) + 0xB8) - 8)) = (void *) (&lbl_80345038);
  *((void ***) ((((char *) frame) + 0xD0) - 8)) = (void **) (&(*((void **) ((((char *) frame) + 0x108) - 8))));
  *((void **) ((((char *) frame) + 0xD4) - 8)) = arg0;
  *((int *) ((((char *) frame) + 0xD8) - 8)) = *((int *) (((char *) arg0) + 0x18));
  *((int *) ((((char *) frame) + 0xDC) - 8)) = *((int *) (((char *) arg0) + 0xC8));
  size = *((int *) (((char *) arg0) + 0xC8));
  *((int *) ((((char *) frame) + 0x200) - 8)) = size;
  src = getAchievementLevelName(*((int *) (((char *) arg0) + 0x18)), size);
  if (src == 0)
  {
    *((u8 *) ((((char *) frame) + 0x1B8) - 8)) = 0;
  }
  else
  {
    dst = (unsigned char *) (&(*((u8 *) ((((char *) frame) + 0x1B8) - 8))));
    i = 0x32;
    for (;;)
    {
      c = *(src++);
      *(dst++) = c;
      if (((signed char) c) == 0)
      {
        break;
      }
      i--;
      if (i <= 0)
      {
        dst[-1] = 0;
        break;
      }
    }

  }
  if ((size - 1) >= 0)
  {
    if (1)
    {
    }
    D8((char *) (&(*((char *) ((((char *) frame) + 0x1EA) - 8)))), 0x14, ((char *) lbl_80344DE0) + 0x128, size);
  }
  else
  {
    *((char *) ((((char *) frame) + 0x1EA) - 8)) = 0;
  }
  size2 = *((int *) (((char *) arg0) + 0xC8));
  *((int *) ((((char *) frame) + 0x154) - 8)) = size2;
  src = getAchievementLevelName(*((int *) (((char *) arg0) + 0x18)), size2);
  if (src == 0)
  {
    *((u8 *) ((((char *) frame) + 0x10C) - 8)) = 0;
  }
  else
  {
    dst = (unsigned char *) (&(*((u8 *) ((((char *) frame) + 0x10C) - 8))));
    i = 0x32;
    for (;;)
    {
      *(dst++) = (c = *(src++));
      if (((signed char) c) == 0)
      {
        break;
      }
      i--;
      if ((i - 1) < 0)
      {
        dst[-1] = 0;
        break;
      }
    }

  }
  if (size2 > 0)
  {
    D8((char *) (&(*((char *) ((((char *) frame) + 0x13E) - 8)))), 0x14, ((char *) lbl_80344DE0) + 0x128, size2);
  }
  else
  {
    *((char *) ((((char *) frame) + 0x13E) - 8)) = 0;
  }
  D8((char *) (&(*((char *) ((((char *) frame) + 0x98) - 8)))), 0x20, lbl_8055C294, (*((int *) (((char *) arg0) + 0x20))) - (*((int *) (((char *) arg0) + 0x1C))), getLocalizedText(((char *) lbl_80344DE0) + 0x160) + 1);
  for (i = 0; i < 7; i++)
  {
    int v = *((int *) ((((char *) lbl_80344DE0) + 0xC0) + (i * 8)));
    if ((*((int *) ((((char *) lbl_80344DE0) + 0xC0) + (i * 8)))) == (*((int *) (((char *) arg0) + 0x18))))
    {
      *((int *) (((((char *) frame) + 0x60) - 8) + (i * 4))) = 8;
      *((int *) (((((char *) frame) + 0x7C) - 8) + (i * 4))) = 9;
      *((void **) (((((char *) frame) + 0x28) - 8) + (i * 4))) = ((char *) arg0) + 0xC8;
    }
    else
    {
      int sel;
      *((int *) (((((char *) frame) + 0x60) - 8) + (i * 4))) = 0xB;
      *((int *) (((((char *) frame) + 0x7C) - 8) + (i * 4))) = 0xA;
      *((int *) ((((char *) frame) + 8) - 8)) = (*((int *) ((((char *) lbl_80344DE0) + 0xC0) + (i * 8))));
      fillAchievementCounterValuesThunk((void *) (&(*((int *) ((((char *) frame) + 8) - 8)))));
      sel = ((*((int *) (((char *) arg0) + 0x18))) > (*((int *) ((((char *) lbl_80344DE0) + 0xC0) + (i * 8))))) ? (*((int *) ((((char *) frame) + 0x10) - 8))) : (*((int *) ((((char *) frame) + 0xC) - 8)));
      *((int *) (((((char *) frame) + 0x44) - 8) + (i * 4))) = getAchievementLevel((*((int *) ((((char *) lbl_80344DE0) + 0xC0) + (i * 8)))), sel);
      *((void **) (((((char *) frame) + 0x28) - 8) + (i * 4))) = ((((char *) frame) + 0x44) - 8) + (i * 4);
    }
  }

  if (((*((u8 *) (((char *) arg0) + 0xC4))) != 0) && ((*((u8 *) (((char *) arg0) + 0xC5))) != 0))
  {
    setCreditsValFileName(((char *) lbl_80344DE0) + 0x170);
  }
  *((void **) ((((char *) frame) + 0x274) - 8)) = ((char *) lbl_80344DE0) + 0x188;
  sub = ((char *) lbl_80344DE0) + 0x19C;
  *((int *) ((((char *) frame) + 0x270) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x278) - 8)) = 5;
  *((void **) ((((char *) frame) + 0x268) - 8)) = (void *) onAchievementScriptValue;
  *((void **) ((((char *) frame) + 0x264) - 8)) = ((char *) arg0) + 0x60;
  *((int *) ((((char *) frame) + 0x260) - 8)) = 8;
  *((void **) ((((char *) frame) + 0x25C) - 8)) = (void *) dbgEmptyLabel;
  *((void **) ((((char *) frame) + 0x27C) - 8)) = arg0;
  *((int *) ((((char *) frame) + 0x280) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x26C) - 8)) = 2;
  p30 = (int *) (((char *) lbl_80344DE0) + 0xC0);
  *((int *) ((((char *) frame) + 0x284) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x28C) - 8)) = 5;
  *((int *) ((((char *) frame) + 0x288) - 8)) = 0;
  *((void ***) ((((char *) frame) + 0x290) - 8)) = (void **) (&(*((void **) ((((char *) frame) + 0xE0) - 8))));
  *((int *) ((((char *) frame) + 0x298) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x294) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x2A0) - 8)) = 5;
  *((void ***) ((((char *) frame) + 0x2A4) - 8)) = (void **) (&(*((void **) ((((char *) frame) + 0xB8) - 8))));
  *((int *) ((((char *) frame) + 0x2A8) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x2AC) - 8)) = 0;
  *((void **) ((((char *) frame) + 0x2B0) - 8)) = lbl_8055C264;
  *((int *) ((((char *) frame) + 0x2B4) - 8)) = 0x13;
  *((void ***) ((((char *) frame) + 0x2B8) - 8)) = (void **) (&(*((void **) ((((char *) frame) + 0x1B4) - 8))));
  *((int *) ((((char *) frame) + 0x2BC) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x2C0) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x2C8) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x2C4) - 8)) = lbl_8055C264;
  *((void **) ((((char *) frame) + 0x2CC) - 8)) = ((char *) arg0) + 0x60;
  *((int *) ((((char *) frame) + 0x2D0) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x2D4) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x2DC) - 8)) = 0x13;
  *((void **) ((((char *) frame) + 0x2D8) - 8)) = sub;
  *((void ***) ((((char *) frame) + 0x2E0) - 8)) = (void **) (&(*((void **) ((((char *) frame) + 0x108) - 8))));
  *((int *) ((((char *) frame) + 0x2E4) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x2E8) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x2F0) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x2EC) - 8)) = sub;
  *((void **) ((((char *) frame) + 0x2F4) - 8)) = ((char *) (*((void **) ((((char *) frame) + 0xD4) - 8)))) + 0x60;
  *((int *) ((((char *) frame) + 0x2F8) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x2FC) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x304) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x300) - 8)) = ((char *) lbl_80344DE0) + 0x148;
  *((int *) ((((char *) frame) + 0x308) - 8)) = *((int *) ((((char *) p30) + ((*((int *) (((char *) arg0) + 0x24))) * 8)) + 4));
  *((int *) ((((char *) frame) + 0x30C) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x310) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x31C) - 8)) = EF9C8(*((int *) (((char *) arg0) + 0x18)), (void *) (&(*((void **) ((((char *) frame) + 0x108) - 8)))), ((char *) arg0) + 0x60, (void *) (&(*((void **) ((((char *) frame) + 0x1B4) - 8)))), (void *) 0x13, (void *) (&(*((void **) ((((char *) frame) + 0xB8) - 8)))), (void *) (&(*((void **) ((((char *) frame) + 0xE0) - 8)))), (void *) 5);
  *((void **) ((((char *) frame) + 0x314) - 8)) = ((char *) lbl_80344DE0) + 0x134;
  *((int *) ((((char *) frame) + 0x320) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x318) - 8)) = 3;
  *((int *) ((((char *) frame) + 0x324) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x32C) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x328) - 8)) = ((char *) lbl_80344DE0) + 0x1A8;
  *((void **) ((((char *) frame) + 0x330) - 8)) = ((char *) arg0) + 0x2C;
  *((int *) ((((char *) frame) + 0x334) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x338) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x340) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x33C) - 8)) = ((char *) lbl_80344DE0) + 0x1BC;
  *((void **) ((((char *) frame) + 0x344) - 8)) = ((char *) arg0) + 0x40;
  *((int *) ((((char *) frame) + 0x348) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x34C) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x354) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x350) - 8)) = ((char *) lbl_80344DE0) + 0x1D0;
  *((void **) ((((char *) frame) + 0x358) - 8)) = (char *) (&(*((char *) ((((char *) frame) + 0x98) - 8))));
  *((int *) ((((char *) frame) + 0x35C) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x360) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x368) - 8)) = 0x14;
  *((void **) ((((char *) frame) + 0x364) - 8)) = lbl_8055C29C;
  *((void ***) ((((char *) frame) + 0x36C) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x60) - 8))));
  *((int *) ((((char *) frame) + 0x370) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x374) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x37C) - 8)) = 0x14;
  *((void **) ((((char *) frame) + 0x378) - 8)) = lbl_8055C2A4;
  *((void ***) ((((char *) frame) + 0x380) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x7C) - 8))));
  *((int *) ((((char *) frame) + 0x384) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x388) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x390) - 8)) = 2;
  *((void **) ((((char *) frame) + 0x38C) - 8)) = lbl_8055C2AC;
  *((void ***) ((((char *) frame) + 0x394) - 8)) = (void **) (&(*((void **) ((((char *) frame) + 0x28) - 8))));
  *((int *) ((((char *) frame) + 0x398) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x39C) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x3A4) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x3A0) - 8)) = lbl_8055C2A4;
  *((int *) ((((char *) frame) + 0x3A8) - 8)) = *((int *) p30);
  *((int *) ((((char *) frame) + 0x3AC) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x3B0) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x3BC) - 8)) = EF9C8(*((int *) lbl_80344DE0), (void *) (&(*((void **) ((((char *) frame) + 0x28) - 8)))), (void *) (&(*((int *) ((((char *) frame) + 0x7C) - 8)))), (void *) (&(*((int *) ((((char *) frame) + 0x60) - 8)))), (void *) (&(*((char *) ((((char *) frame) + 0x98) - 8)))), ((char *) arg0) + 0x40, ((char *) arg0) + 0x2C, ((char *) lbl_80344DE0) + 0x1A8);
  *((int *) ((((char *) frame) + 0x3B8) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x3B4) - 8)) = lbl_8055C2B8;
  *((int *) ((((char *) frame) + 0x3C0) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x3C4) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x3CC) - 8)) = 0x14;
  *((void **) ((((char *) frame) + 0x3C8) - 8)) = lbl_8055C2C0;
  *((void ***) ((((char *) frame) + 0x3D0) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x64) - 8))));
  *((int *) ((((char *) frame) + 0x3D4) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x3D8) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x3E0) - 8)) = 0x14;
  *((void **) ((((char *) frame) + 0x3DC) - 8)) = lbl_8055C2C8;
  *((void ***) ((((char *) frame) + 0x3E4) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x80) - 8))));
  *((int *) ((((char *) frame) + 0x3E8) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x3EC) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x3F4) - 8)) = 2;
  *((void **) ((((char *) frame) + 0x3F0) - 8)) = lbl_8055C2D0;
  *((void ***) ((((char *) frame) + 0x3F8) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x2C) - 8))));
  *((int *) ((((char *) frame) + 0x3FC) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x400) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x408) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x404) - 8)) = lbl_8055C2C8;
  *((int *) ((((char *) frame) + 0x40C) - 8)) = *((int *) (((char *) p30) + 0xC));
  *((int *) ((((char *) frame) + 0x410) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x414) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x420) - 8)) = EF9C8(*((int *) (((char *) p30) + 8)), (void *) (&(*((int *) ((((char *) frame) + 0x2C) - 8)))), (void *) (&(*((int *) ((((char *) frame) + 0x80) - 8)))), (void *) (&(*((int *) ((((char *) frame) + 0x64) - 8)))), lbl_8055C2B8, lbl_8055C2C0, lbl_8055C2C8, lbl_8055C2D0);
  *((int *) ((((char *) frame) + 0x41C) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x418) - 8)) = lbl_8055C2D8;
  *((int *) ((((char *) frame) + 0x424) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x428) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x430) - 8)) = 0x14;
  *((void **) ((((char *) frame) + 0x42C) - 8)) = lbl_8055C2E0;
  *((void ***) ((((char *) frame) + 0x434) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x68) - 8))));
  *((int *) ((((char *) frame) + 0x438) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x43C) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x444) - 8)) = 0x14;
  *((void **) ((((char *) frame) + 0x440) - 8)) = lbl_8055C2E8;
  *((void ***) ((((char *) frame) + 0x448) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x84) - 8))));
  *((int *) ((((char *) frame) + 0x44C) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x450) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x458) - 8)) = 2;
  *((void **) ((((char *) frame) + 0x454) - 8)) = lbl_8055C2F0;
  *((void ***) ((((char *) frame) + 0x45C) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x30) - 8))));
  *((int *) ((((char *) frame) + 0x460) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x464) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x46C) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x468) - 8)) = lbl_8055C2E8;
  *((int *) ((((char *) frame) + 0x470) - 8)) = *((int *) (((char *) p30) + 0x14));
  *((int *) ((((char *) frame) + 0x474) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x478) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x484) - 8)) = EF9C8(*((int *) (((char *) p30) + 0x10)), (void *) (&(*((int *) ((((char *) frame) + 0x30) - 8)))), (void *) (&(*((int *) ((((char *) frame) + 0x84) - 8)))), (void *) (&(*((int *) ((((char *) frame) + 0x68) - 8)))), lbl_8055C2D8, lbl_8055C2E0, lbl_8055C2E8, lbl_8055C2F0);
  *((int *) ((((char *) frame) + 0x480) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x47C) - 8)) = lbl_8055C2F8;
  *((int *) ((((char *) frame) + 0x488) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x48C) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x494) - 8)) = 0x14;
  *((void **) ((((char *) frame) + 0x490) - 8)) = lbl_8055C300;
  *((void ***) ((((char *) frame) + 0x498) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x6C) - 8))));
  *((int *) ((((char *) frame) + 0x49C) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x4A0) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x4A8) - 8)) = 0x14;
  *((void **) ((((char *) frame) + 0x4A4) - 8)) = lbl_8055C308;
  *((void ***) ((((char *) frame) + 0x4AC) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x88) - 8))));
  *((int *) ((((char *) frame) + 0x4B0) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x4B4) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x4BC) - 8)) = 2;
  *((void **) ((((char *) frame) + 0x4B8) - 8)) = lbl_8055C310;
  *((void ***) ((((char *) frame) + 0x4C0) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x34) - 8))));
  *((int *) ((((char *) frame) + 0x4C4) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x4C8) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x4D0) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x4CC) - 8)) = lbl_8055C308;
  *((int *) ((((char *) frame) + 0x4D4) - 8)) = *((int *) (((char *) p30) + 0x1C));
  *((int *) ((((char *) frame) + 0x4D8) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x4DC) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x4E8) - 8)) = EF9C8(*((int *) (((char *) p30) + 0x18)), (void *) (&(*((int *) ((((char *) frame) + 0x34) - 8)))), (void *) (&(*((int *) ((((char *) frame) + 0x88) - 8)))), (void *) (&(*((int *) ((((char *) frame) + 0x6C) - 8)))), lbl_8055C2F8, lbl_8055C300, lbl_8055C308, lbl_8055C310);
  *((int *) ((((char *) frame) + 0x4E4) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x4E0) - 8)) = lbl_8055C318;
  *((int *) ((((char *) frame) + 0x4EC) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x4F0) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x4F8) - 8)) = 0x14;
  *((void **) ((((char *) frame) + 0x4F4) - 8)) = lbl_8055C320;
  *((void ***) ((((char *) frame) + 0x4FC) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x70) - 8))));
  *((int *) ((((char *) frame) + 0x500) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x504) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x50C) - 8)) = 0x14;
  *((void **) ((((char *) frame) + 0x508) - 8)) = lbl_8055C328;
  *((void ***) ((((char *) frame) + 0x510) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x8C) - 8))));
  *((int *) ((((char *) frame) + 0x514) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x518) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x520) - 8)) = 2;
  *((void **) ((((char *) frame) + 0x51C) - 8)) = lbl_8055C330;
  *((void ***) ((((char *) frame) + 0x524) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x38) - 8))));
  *((int *) ((((char *) frame) + 0x528) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x52C) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x534) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x530) - 8)) = lbl_8055C328;
  *((int *) ((((char *) frame) + 0x538) - 8)) = *((int *) (((char *) p30) + 0x24));
  *((int *) ((((char *) frame) + 0x53C) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x540) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x54C) - 8)) = EF9C8(*((int *) (((char *) p30) + 0x20)), (void *) (&(*((int *) ((((char *) frame) + 0x38) - 8)))), (void *) (&(*((int *) ((((char *) frame) + 0x8C) - 8)))), (void *) (&(*((int *) ((((char *) frame) + 0x70) - 8)))), lbl_8055C318, lbl_8055C320, lbl_8055C328, lbl_8055C330);
  *((int *) ((((char *) frame) + 0x548) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x544) - 8)) = lbl_8055C338;
  *((int *) ((((char *) frame) + 0x550) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x554) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x55C) - 8)) = 0x14;
  *((void **) ((((char *) frame) + 0x558) - 8)) = lbl_8055C340;
  *((void ***) ((((char *) frame) + 0x560) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x74) - 8))));
  *((int *) ((((char *) frame) + 0x564) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x568) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x570) - 8)) = 0x14;
  *((void **) ((((char *) frame) + 0x56C) - 8)) = lbl_8055C348;
  *((void ***) ((((char *) frame) + 0x574) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x90) - 8))));
  *((int *) ((((char *) frame) + 0x578) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x57C) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x584) - 8)) = 2;
  *((void **) ((((char *) frame) + 0x580) - 8)) = lbl_8055C350;
  *((void ***) ((((char *) frame) + 0x588) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x3C) - 8))));
  *((int *) ((((char *) frame) + 0x58C) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x590) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x598) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x594) - 8)) = lbl_8055C348;
  *((int *) ((((char *) frame) + 0x59C) - 8)) = *((int *) (((char *) p30) + 0x2C));
  *((int *) ((((char *) frame) + 0x5A0) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x5A4) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x5B0) - 8)) = EF9C8(*((int *) (((char *) p30) + 0x28)), (void *) (&(*((int *) ((((char *) frame) + 0x3C) - 8)))), (void *) (&(*((int *) ((((char *) frame) + 0x90) - 8)))), (void *) (&(*((int *) ((((char *) frame) + 0x74) - 8)))), lbl_8055C338, lbl_8055C340, lbl_8055C348, lbl_8055C350);
  *((int *) ((((char *) frame) + 0x5AC) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x5A8) - 8)) = lbl_8055C358;
  *((int *) ((((char *) frame) + 0x5B4) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x5B8) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x5C0) - 8)) = 0x14;
  *((void **) ((((char *) frame) + 0x5BC) - 8)) = lbl_8055C360;
  *((void ***) ((((char *) frame) + 0x5C4) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x78) - 8))));
  *((int *) ((((char *) frame) + 0x5C8) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x5CC) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x5D4) - 8)) = 0x14;
  *((void **) ((((char *) frame) + 0x5D0) - 8)) = lbl_8055C368;
  *((void ***) ((((char *) frame) + 0x5D8) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x94) - 8))));
  *((int *) ((((char *) frame) + 0x5DC) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x5E0) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x5E8) - 8)) = 2;
  *((void **) ((((char *) frame) + 0x5E4) - 8)) = lbl_8055C370;
  *((void ***) ((((char *) frame) + 0x5EC) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x40) - 8))));
  *((int *) ((((char *) frame) + 0x5F0) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x5F4) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x5FC) - 8)) = 3;
  *((void **) ((((char *) frame) + 0x5F8) - 8)) = lbl_8055C368;
  *((int *) ((((char *) frame) + 0x600) - 8)) = *((int *) (((char *) p30) + 0x34));
  *((int *) ((((char *) frame) + 0x604) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x608) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x610) - 8)) = 3;
  *((int *) ((((char *) frame) + 0x618) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x61C) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x614) - 8)) = EF9C8(*((int *) (((char *) p30) + 0x30)), (void *) (&(*((int *) ((((char *) frame) + 0x40) - 8)))), (void *) (&(*((int *) ((((char *) frame) + 0x94) - 8)))), (void *) (&(*((int *) ((((char *) frame) + 0x78) - 8)))), lbl_8055C358, lbl_8055C360, lbl_8055C368, lbl_8055C370);
  *((void **) ((((char *) frame) + 0x60C) - 8)) = lbl_8055C378;
  *((int *) ((((char *) frame) + 0x620) - 8)) = lbl_80498E98[0];
  *((int *) ((((char *) frame) + 0x624) - 8)) = lbl_80498E98[1];
  *((int *) ((((char *) frame) + 0x628) - 8)) = lbl_80498E98[2];
  *((int *) ((((char *) frame) + 0x62C) - 8)) = lbl_80498E98[3];
  *((int *) ((((char *) frame) + 0x630) - 8)) = lbl_80498E98[4];
  *((void **) ((((char *) frame) + 0x14) - 8)) = 0;
  *((void ***) ((((char *) frame) + 0x18) - 8)) = (void **) (&(*((int *) ((((char *) frame) + 0x260) - 8))));
  *((int *) ((((char *) frame) + 0x1C) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x20) - 8)) = 0;
  *((int *) ((((char *) frame) + 0x24) - 8)) = 0;
  sub = ((char *) lbl_80344DE0) + 0x1F0;
  if ((*((u8 *) (((char *) arg0) + 0xC4))) != 0)
  {
    sub = ((char *) lbl_80344DE0) + 0x1E0;
  }
  *((void **) ((((char *) frame) + 0x14) - 8)) = sub;
  setUiAnimeForceActiveFlag();
  if ((*((u8 *) (((char *) arg0) + 0xC4))) != 0)
  {
    requestSpeakerRefreshSkip();
  }
  n = runDescriptorUiFlow((int *) (&(*((void **) ((((char *) frame) + 0x14) - 8)))), -0x3E7, -0x3E7, 1);
  result = n;
  i = 1;
  while (i != 0)
  {
    if (result == (-2))
    {
      int skip = 0;
      if (((*((float *) (((char *) arg0) + 0xCC))) < lbl_80563AE8) && ((*((u8 *) (((char *) arg0) + 0xC5))) != 0))
      {
        skip = 1;
      }
      if (skip == 0)
      {
        i = 0;
      }
    }
    else
    {
      i = 0;
    }
  }

  *((void **) ((((char *) frame) + 0x108) - 8)) = (void *) (&lbl_80345158);
  if ((*((int *) ((((char *) frame) + 0x158) - 8))) != (-1))
  {
    MRModel_ReleaseModel(*((int *) ((((char *) frame) + 0x158) - 8)));
    *((int *) ((((char *) frame) + 0x158) - 8)) = -1;
  }
  releaseTextureRef(*((int *) ((((char *) frame) + 0x1B0) - 8)));
  *((void **) ((((char *) frame) + 0x1B4) - 8)) = (void *) (&lbl_80345158);
  if ((*((int *) ((((char *) frame) + 0x204) - 8))) != (-1))
  {
    MRModel_ReleaseModel(*((int *) ((((char *) frame) + 0x204) - 8)));
    *((int *) ((((char *) frame) + 0x204) - 8)) = -1;
  }
  releaseTextureRef(*((int *) ((((char *) frame) + 0x25C) - 8)));
  return result;
}
#pragma pop

__declspec(section ".sdata2") extern double lbl_80563B00;
extern float lbl_80563AF4;
extern float lbl_80563AF8;
extern float lbl_80563AEC;
extern float lbl_80563AF0;
extern int getAchievementLevel(int, int);
extern int getAchievementLevelValue(int, int);
extern void fillAchievementCounterValuesThunk(void *);
extern void writeTextNumber(void *, int, int);
extern int fn_8025978C(void **);
/* Deleting-destructor helper: free the object with the mode-3 ring allocator when deleting, then return it. */ int safeDeleteObject10(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668((void *)object);
    }
    return object;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_8025A204(void) {
    extern unsigned char *getAchievementLevelName(int, int);
    struct State {
        char pad0[0x0C]; volatile int state; volatile int object; volatile int selected; volatile int next;
        volatile int index; float number; char shortText[0x14]; char spareText[0x14];
        float fade; volatile unsigned char flag; char pad1[7]; char title[0x32];
        char pad2[0x32]; volatile unsigned char dialog; unsigned char difference;
        char pad3[2]; int saved; float value;
    } state;
    float base;
    int *entry;
    int index, current, firstResult, result;
    char *src;
    int count;
    char *dst;
    char * volatile text;
    register int zero = 0;
    ((void (*)(void))registerAchievementSounds)();
    base = sNullFloat;
    lbl_80498EAC[0] = base;
    lbl_80498EAC[1] = lbl_80563AEC;
    lbl_80498EAC[2] = base;
    lbl_8055F398 = lbl_80563AF0;
    index = 0;
    entry = lbl_80344EA0;
    do {
        float f;
        int s, n;
        if (*entry == 0) f = lbl_80563AF4;
        else f = lbl_80563AF8;
        state.state = zero;
        text = lbl_80345098;
        state.index = index;
        state.object = *entry;
        state.fade = f;
        state.value = base;
        fillAchievementCounterValuesThunk((void *)&state.object);
        if (lbl_8055F67C != 0) {
            state.next = state.selected + 0x32;
        }
        firstResult = getAchievementLevel(state.object, state.next);
        state.difference = (getAchievementLevel(state.object, state.selected) != firstResult);
        state.number = (float)(int)state.selected;
        current = (int)(state.number + s_floatEpsilon);
        writeTextNumber(state.shortText, 0x14, current);
        firstResult = 1;
        if (state.dialog != 0 && (state.flag != 0 || state.difference == 0))
            firstResult = zero;
        current = getAchievementLevel(state.object, current);
        state.saved = current;
        result = getAchievementLevelValue(state.object, current + 1);
        if (result >= 0) {
            writeTextNumber(state.spareText, 0x14, result);
        } else {
            src = (char *)lbl_8055C380;
            count = 0x14;
            dst = state.spareText;
            while ((*dst++ = *src++) != 0) {
                count -= 1;
                if (count <= 0) { dst[-1] = (char)zero; break; }
            }
        }
        src = (char *)getAchievementLevelName(state.object, state.saved);
        if (src != 0 && firstResult != 0) {
            dst = state.title;
            count = 0x32;
            while ((*dst++ = *src++) != 0) {
                count -= 1;
                if (count <= 0) { dst[-1] = 0; break; }
            }
        } else {
            src = (char *)lbl_8055C380;
            count = 0x32;
            dst = state.title;
            while ((*dst++ = *src++) != 0) {
                count -= 1;
                if (count <= 0) { dst[-1] = 0; break; }
            }
        }
        n = state.next;
        s = state.selected;
        state.dialog = 1;
        if (n != s) {
            register void *vtable = *(void **)achievementBanner;
            ((void (*)(void *, void *))((void **)vtable)[14])(achievementBanner, lbl_80344DE0);
            fn_8025978C((void **)&text);
        }
        index++;
        entry += 2;
    } while (index < 7);
    destroyAchievementBannerSingleton();
}
#pragma pop

extern float lbl_80563AF4;
extern float lbl_80563AF8;
/* CodeWarrior deleting destructor of the achievement row widget (vtable slot 0x8; siblings resetAchievementRow/updateAchievementRow): the row holds only plain text buffers, so it just frees itself through the ring heap when shouldFree is set and returns the pointer. */ int destroyAchievementRow(int row, int shouldFree) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (row != 0 && shouldFree > 0)
        fn_80128668((void *)row);
    return row;
}

extern int getAchievementLevel(int, int);
extern int getAchievementLevelValue(int, int);
extern void fillAchievementCounterValuesThunk(void *);
extern void writeTextNumber(void *, int, int);
extern int fn_80259224(void **);
extern int fn_8025978C(void **);
extern void Abend_Panic(const char *, int);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_8025A50C(void) {
    extern unsigned char *getAchievementLevelName(int, int);
    struct State {
        char pad0[0x0C]; volatile int state; volatile int object; volatile int selected; volatile int next;
        volatile int index; float number; char shortText[0x14]; char spareText[0x14];
        float fade; volatile unsigned char flag; char pad1[7]; char title[0x32];
        char pad2[0x32]; volatile unsigned char dialog; unsigned char difference;
        char pad3[2]; int saved; float value;
    } state;
    float base;
    int index;
    unsigned int running;
    int current, firstResult, secondResult, result, objectValue, changed;
    char *src;
    int count;
    char *dst;
    char * volatile text;
    register int zero = 0;
    ((void (*)(void))registerAchievementSounds)();
    base = sNullFloat;
    lbl_80498EAC[0] = base;
    lbl_80498EAC[1] = lbl_80563AEC;
    lbl_80498EAC[2] = base;
    lbl_8055F398 = lbl_80563AF0;
    index = 0;
    running = 1;
    while (running != 0) {
        state.state = zero;
        objectValue = lbl_80344EA0[index * 2];
        text = lbl_80345098;
        state.index = index;
        state.object = objectValue;
        state.fade = base;
        state.value = base;
        fillAchievementCounterValuesThunk((void *)&state.object);
        if (lbl_8055F67C != 0) {
            state.next = state.selected + 0x32;
            firstResult = getAchievementLevel(state.object, state.next);
            secondResult = getAchievementLevel(state.object, state.selected);
        }
        state.difference = (firstResult != secondResult);
        state.number = (float)(int)state.selected;
        current = (int)(state.number + s_floatEpsilon);
        writeTextNumber(state.shortText, 0x14, current);
        changed = 1;
        if (state.dialog != 0 && state.flag == 0 && state.difference == 0)
            changed = zero;
        current = getAchievementLevel(state.object, current);
        state.saved = current;
        result = getAchievementLevelValue(state.object, current + 1);
        if (result >= 0) {
            writeTextNumber(state.spareText, 0x14, result);
        } else {
            src = (char *)lbl_8055C380;
            count = 0x14;
            dst = state.spareText;
            while ((*dst++ = *src++) != 0) {
                count -= 1;
                if (count <= 0) { dst[-1] = (char)zero; break; }
            }
        }
        src = (char *)getAchievementLevelName(state.object, state.saved);
        if (src != 0 && changed != 0) {
            dst = state.title;
            count = 0x32;
            while ((*dst++ = *src++) != 0) {
                count -= 1;
                if (count <= 0) { dst[-1] = 0; break; }
            }
        } else {
            src = (char *)lbl_8055C380;
            count = 0x32;
            dst = state.title;
            while ((*dst++ = *src++) != 0) {
                count -= 1;
                if (count <= 0) { dst[-1] = 0; break; }
            }
        }
        state.dialog = (unsigned char)zero;
        result = fn_8025978C((void **)&text);
        switch (result) {
        case 1: index = (index + 6) % 7; break;
        case 2: index = (index + 1) % 7; break;
        case 3:
            do { result = fn_80259224((void **)&text); } while (result != -1);
            break;
        case -1: running = 0; break;
        default: ((void (*)(const char *, ...))Abend_Panic)(lbl_80344FE0, result); break;
        }
    }
    ((void (*)(void))destroyAchievementBannerSingleton)();
}
#pragma pop
#pragma cplusplus on
/* Reset the object's 3x3 transform matrix at +0x84 to identity, then call the virtual apply() (vtable slot 0xc) on its +0x4 data. */ extern "C" void resetMatrixToIdentityAndApply(void *object) {
    /* Store a 3x3 identity matrix at +0x84, then hand the object's +0x4 data to apply(). */
    class Obj {
    public:
        virtual void f0();
        virtual void apply(void *);
    };
    float zero = sNullFloat;
    float one = sUnitFloat;
    float *matrix = (float *)((char *)object + 0x84);
    matrix[1] = zero;
    matrix[0] = one;
    matrix[2] = zero;
    matrix[3] = zero;
    matrix[4] = one;
    matrix[5] = zero;
    matrix[6] = zero;
    matrix[7] = zero;
    matrix[8] = one;
    ((Obj *)object)->apply((char *)object + 4);
}
#pragma cplusplus reset
/* Reset the object's 3x3 transform matrix at +0x84 to identity and clear the flag bytes at +4 and +0x36. */ void resetTransformAndClearFlags(void *obj) {
#define kFloatZero sNullFloat
#define kFloatOne  sUnitFloat
    /* Reset the object's 3x3 transform matrix to identity and clear two flag bytes. */
    float offDiag = kFloatZero;
    char zero = 0;
    float diag = kFloatOne;
    float *matrix = (float *)((char *)obj + 0x84);
    matrix[1] = offDiag;
    matrix[0] = diag;
    matrix[2] = offDiag;
    matrix[3] = offDiag;
    matrix[4] = diag;
    matrix[5] = offDiag;
    matrix[6] = offDiag;
    matrix[7] = offDiag;
    matrix[8] = diag;
    ((char *)obj)[4] = zero;
    ((char *)obj)[0x36] = zero;
#undef kFloatOne
#undef kFloatZero
}

extern char lbl_80345208[];
__declspec(section ".sdata") extern char lbl_8055C384[];
extern int isResourceRegistered(char *);
extern int mrModelCreateFromPath(char *, int, int);
extern char *gameStrrchr(char *, int);
extern int strlen(char *);

extern char lbl_80345208[]; /* "*uiaction.res/" */
__declspec(section ".sdata") extern char lbl_8055C384[]; /* ".mo0" */
extern char lbl_80345208[]; /* "*uiaction.res/" path prefix */
__declspec(section ".sdata") extern char lbl_8055C384[]; /* ".mo0" extension */
/* Set UI motion/model for this object: free existing handle, build "*uiaction.res/<name>.mo0"
   from the input (strip extension), load if the resource exists, and reset transform/color
   floats at offsets 0x84-0xA4. */
/* Set an object's UI action model: release any previous handle, build "*uiaction.res/<name>.mo0" from the given action name, load it when the resource exists, then reset the transform/color floats at +0x84..+0xA4. */ void setUiActionModel(void *arg0, char *arg1) {
    char resourcePath[0x40];
    char *actionName = arg1;
    void *obj = arg0;
    char *prefixCursor;
    int count;
    char *pathCursor;
    int modelHandle;
    float one;
    float zero;
    int room;
    char *scan;
    char *extCursor;
    int extRoom;
    char *extScan;
#define kUiActionResPathPrefix lbl_80345208
#define kMo0Extension lbl_8055C384
#define kFloatOne sUnitFloat
#define kFloatZero sNullFloat
    modelHandle = *(int *)((char *)obj + 0x50);
    if (modelHandle != -1) {
        MRModel_ReleaseModel(modelHandle);
        *(int *)((char *)obj + 0x50) = -1;
    }
    if (*(signed char *)actionName != 0 && strlen(actionName) != 0) {
        prefixCursor = kUiActionResPathPrefix;
        pathCursor = resourcePath;
        count = 0x40;
        while ((*pathCursor++ = *prefixCursor++) != 0) {
            if (--count <= 0) {
                pathCursor[-1] = 0;
                break;
            }
        }
        scan = resourcePath;
        room = 0x40;
        while (scan[0] != 0) {
            room--;
            scan++;
        }
        if (room > 0) {
            while ((*scan++ = *actionName++) != 0) {
                if (--room <= 0) {
                    scan[-1] = 0;
                    break;
                }
            }
        }
        if (gameStrrchr(resourcePath, '.') != 0) {
            pathCursor = gameStrrchr(resourcePath, '.');
            *pathCursor = 0;
        }
        extScan = resourcePath;
        extRoom = 0x40;
        extCursor = kMo0Extension;
        while (extScan[0] != 0) {
            extRoom--;
            extScan++;
        }
        if (extRoom > 0) {
            while ((*extScan++ = *extCursor++) != 0) {
                if (--extRoom <= 0) {
                    extScan[-1] = 0;
                    break;
                }
            }
        }
        if (isResourceRegistered(resourcePath))
            *(int *)((char *)obj + 0x50) = mrModelCreateFromPath(resourcePath, 0, 0);
    }
    one = kFloatZero;
    zero = kFloatOne;
    *(float *)((char *)obj + 0x88) = one;
    *(float *)((char *)obj + 0x84) = zero;
    *(float *)((char *)obj + 0x8C) = one;
    *(float *)((char *)obj + 0x90) = one;
    *(float *)((char *)obj + 0x94) = zero;
    *(float *)((char *)obj + 0x98) = one;
    *(float *)((char *)obj + 0x9C) = one;
    *(float *)((char *)obj + 0xA0) = one;
    *(float *)((char *)obj + 0xA4) = zero;
#undef kUiActionResPathPrefix
#undef kMo0Extension
#undef kFloatOne
#undef kFloatZero
}

extern int copyPadStateRecord(void *, int);
extern void noopVec3ElementInit();
extern void vec3DotProduct(void);
extern void vec3Copy(void *, void *);
extern float squareFloat(float);
extern float floatMax(float, float);
extern void approachVector3(void *, float *, float *, float *, float);
extern float floatSqrt(float);
extern void GXInitLightAttnA_801BFEBC(void *, float, float, float);
extern float absFloat(float);
extern void normalizeVectorInPlace(void *);
extern void GXInitLightAttnA_80144B44(void *, float, float, float);
extern void crossProduct(void *, void *, void *);
extern float remapRange(float, float, float, float, float);
extern void lerpVector3(float *, float *, float *, float);
extern void mat33SetRotationY(void *, float);
extern void mat33Mul(void *, void *, void *);
extern void *DrawList_getCurrentMatrix(void);
extern float lbl_8055F398;
extern float lbl_80563AEC, lbl_80563B08, lbl_80563B0C, lbl_80563B10;
extern float lbl_80498EAC[3];
#pragma push
#pragma processor 750
#pragma dont_inline on
#pragma opt_common_subs off
#pragma opt_propagation off
/* Per-frame update of the achievement banner's 3D orientation (skipped while the
 * model handle at +0x50 is unset or the visible flag at +0x4A is clear).  The
 * shared light direction lbl_80498EAC follows the pad's stick (or the stick's
 * analog position), the button flags spin the angle lbl_8055F398 and an
 * orthonormal basis is built in the banner's orientation matrix at +0x84 -- from
 * the light direction, falling back to a second axis when it lies too close
 * (over 0.707, the 45 degrees cosine, and blended in up to 0.996) to the X axis.
 * The basis is then rotated about Y by that angle and multiplied into the current
 * view matrix. */
void updateAchievementBannerOrientation(void *arg0, float farg0) {
    unsigned char pad[0x60];
    float spin[9];
    float blended[3];
    float xCrossRow1[3];
    float row1CrossZ[3];
    float row1CrossX[3];
    float zAxis[3];
    float xAxis[3];
    float stickDir[3];
    unsigned int buttons, stickFlags;
    float spinRight, spinLeft, spinRate, alignment;
    if (*(int *)((char *)arg0 + 0x50) == -1 || ((unsigned char *)arg0)[0x4A] == 0) {
        return;
    }
    if (copyPadStateRecord(pad, 0) != 0) {
        buttons = *(int *)(pad + 0x40);
        spinRight = (buttons & 2) ? sUnitFloat : sNullFloat;
        spinLeft = (buttons & 8) ? lbl_80563AEC : sNullFloat;
        spinRate = spinLeft + spinRight;
        lbl_8055F398 += farg0 * (lbl_80563B08 * spinRate);
        noopVec3ElementInit(stickDir);
        stickFlags = *(int *)(pad + 0x50);
        if (stickFlags & 0x20) {
            vec3Copy(stickDir, (float *)(pad + 0x54));
        } else {
            GXInitLightAttnA_801BFEBC(stickDir,
                *(float *)(pad + 0),
                -floatSqrt(floatMax(sNullFloat,
                    (sUnitFloat - squareFloat(*(float *)(pad + 0))) + squareFloat(*(float *)(pad + 4)))),
                *(float *)(pad + 4));
        }
        approachVector3((char *)arg0 + 0x84, lbl_80498EAC, lbl_80498EAC, stickDir, farg0);
        GXInitLightAttnA_801BFEBC((char *)arg0 + 0x90, lbl_80498EAC[0], -lbl_80498EAC[1], lbl_80498EAC[2]);
        normalizeVectorInPlace((char *)arg0 + 0x90);
    }
    GXInitLightAttnA_80144B44(xAxis, sUnitFloat, sNullFloat, sNullFloat);
    GXInitLightAttnA_80144B44(zAxis, sNullFloat, sNullFloat, sUnitFloat);
    alignment = absFloat(((float (*)(void *, void *))vec3DotProduct)(xAxis, (char *)arg0 + 0x90));
    absFloat(((float (*)(void *, void *))vec3DotProduct)((char *)arg0 + 0x90, zAxis));
    if (alignment > lbl_80563B0C) {
        noopVec3ElementInit(row1CrossX);
        noopVec3ElementInit(row1CrossZ);
        noopVec3ElementInit(xCrossRow1);
        crossProduct(xCrossRow1, xAxis, (char *)arg0 + 0x90);
        crossProduct(row1CrossX, (char *)arg0 + 0x90, xCrossRow1);
        crossProduct(row1CrossZ, (char *)arg0 + 0x90, zAxis);
        alignment = remapRange(lbl_80563B0C, lbl_80563B10, sNullFloat, sUnitFloat, alignment);
        lerpVector3(blended, row1CrossX, row1CrossZ, alignment);
        crossProduct((char *)arg0 + 0x9C, blended, (char *)arg0 + 0x90);
        normalizeVectorInPlace((char *)arg0 + 0x9C);
        crossProduct((char *)arg0 + 0x84, (char *)arg0 + 0x90, (char *)arg0 + 0x9C);
    } else {
        crossProduct((char *)arg0 + 0x9C, xAxis, (char *)arg0 + 0x90);
        normalizeVectorInPlace((char *)arg0 + 0x9C);
        crossProduct((char *)arg0 + 0x84, (char *)arg0 + 0x90, (char *)arg0 + 0x9C);
    }
    mat33SetRotationY(spin, lbl_8055F398);
    mat33Mul((char *)arg0 + 0x84, spin, (char *)arg0 + 0x84);
    mat33Mul((char *)arg0 + 0x84, (char *)arg0 + 0x84, DrawList_getCurrentMatrix());
}
#pragma pop
/* Linearly interpolate two 3D vectors component-wise: out = a + t*(b-a). */
/* Linearly interpolate two 3D vectors component-wise: out = from + t*(to - from). */ void lerpVector3(float *out, float *from, float *to, float t) {
    float toZ;
    float toY;
    float fromX;
    float toX;
    float fromY;
    float fromZ;
    toZ = to[2];
    fromZ = from[2];
    toY = to[1];
    fromY = from[1];
    toX = to[0];
    fromX = from[0];
    out[2] = fromZ + t * (toZ - fromZ);
    out[1] = fromY + t * (toY - fromY);
    out[0] = fromX + t * (toX - fromX);
}

/* Tail-call alias for PSVECDotProduct; callers cast this to a two-vector dot-product function. */
/* Tail-call alias for PSVECDotProduct; callers cast this to a two-vector dot-product function. */ void vec3DotProduct(void) { PSVECDotProduct(); }

#pragma scheduling invalid_target
void approachVector3(void *unused, float *out, float *a, float *b, float t)
{
  float bx;
  float by;
  float dx;
  float bz;
  float ax;
  float dy;
  float ay;
  float az;
  float dz;
  float px;
  float py;
  float rx;
  float pz;
  float ry;
  float rz;
  float max;
  float scale;
  do {
  scale = lbl_80563B14 * t;
  max = sUnitFloat;
  max = (max < scale) ? (max) : (scale);
  } while (0);
  bx = b[0]; ax = a[0]; by = b[1];
  dx = ((float) bx) - ax;
  ay = a[1]; bz = b[2]; dy = by - ay; az = a[2];
  px = max * dx; dz = bz - az; py = max * dy; rx = (ax) + (px); pz = max * dz;
  ry = ay + py; out[0] = rx;
  ;
  out[1] = ry; out[2] = az + pz;
}
#pragma scheduling on
/* Single-precision square root: delegates to the double sqrt wrapper and rounds back to float. */ float floatSqrt(float x) {
    // Single-precision square root: call the double sqrt wrapper and round the result back to float.
    return (float)mslSqrt(x);
}

extern float lbl_802FA628[5];
extern char lbl_80345218[];
extern float lbl_80563B18, lbl_80563B1C, lbl_80563B20, lbl_80563B24, lbl_80563B28, lbl_80563B2C, lbl_80563B30, lbl_8055F39C;
extern void *getCurrentUIContext(void);
extern void identityPointerSource(void);
extern void copyNineWords(void *, const void *);
extern float midpointOfTwoFloats(void *);
extern float sinSingle(float);
extern void buildScaleMatrix3x3(void *, float, float, float);
extern void MRModel_GetBoundingBoxArray(int, void *);
extern void Abend_Log(const char *, ...);
extern void scaleAddVec3(void *, void *, void *);
extern void noopVec3ElementInit(void *);
extern void Mtx33MultVec(void *, void *, void *);
extern void vec3_sub(void *, void *, void *);
extern void addVec3(void *, void *, void *);
extern int setDrawListColor(int);
extern int setLightAmbientColor(int);
extern float setGlobalDrawScalar(float);
extern void *DrawList_getGlobalDrawDirection(void);
extern void DrawList_setGlobalDirection(void *);
extern void setUseReflectionTevPipeline(int);
extern void getTextureSlotTexObj(int);
extern void setEnvMapTexture(void);
extern void DrawList_saveProjection(void *, float, float, float);
extern void MRModel_SetInstanceTransform(int, void *);
extern void DrawList_restoreProjection(void *, int);
#pragma push
#pragma processor 750
#pragma dont_inline on
void fn_8025AE18(void *arg0) {
char *__repair_addr;

    char *obj = (char *)arg0;
    float matrix[9];
    float values[5];
    float ranges[6];
    float color[3], oldcolor[3];
    float state[3], vec[3];
    char *camera, *other;
    int a, b, index;
    float ratio, size, x, z, y, old, t;
__repair_addr = (char *)(obj + 0x50);

    if (*(int *)(__repair_addr) == -1 || *(unsigned char *)(obj + 0x4A) == 0) return;
    copyNineWords(obj + 0x54, ((void *(*)(void *))identityPointerSource)(obj + 0x84));
    other = (char *)getCurrentUIContext();
    x = *(float *)(other + 0x38);
    buildScaleMatrix3x3(matrix, x, x, x);
    mat33Mul(obj + 0x54, obj + 0x54, matrix);
    MRModel_GetBoundingBoxArray(*(int *)(obj + 0x50), ranges);
    *(struct RenderWords5 *)values = *(struct RenderWords5 *)lbl_802FA628;
    index = *(int *)(obj + 0x4C);
    if (index <= 0) {
        Abend_Log(lbl_80345218);
    } else {
        float temp;
        t = lbl_80563B18 * values[index - 1];
        size = t * lbl_80563B1C;
        ratio = size / sinSingle(lbl_80563B1C * lbl_8055F39C);
        temp = lbl_80563B20 + size;
        size = temp;
        camera = (char *)DrawList_getCurrentMatrix();
        floatMax(ratio, size);
        scaleAddVec3(obj + 0x78, camera + 0x24, camera + 0x18);
        noopVec3ElementInit(vec);
        z = midpointOfTwoFloats(&ranges[4]);
        y = midpointOfTwoFloats(&ranges[2]);
        x = midpointOfTwoFloats(&ranges[0]);
        GXInitLightAttnA_801BFEBC(vec, x, y, z);
        Mtx33MultVec(vec, vec, obj + 0x54);
        vec3_sub(obj + 0x78, obj + 0x78, vec);
        addVec3(obj + 0x78, obj + 0x78, other + 0x24);
    }
    color[0] = lbl_80563B24; color[1] = lbl_80563B28; color[2] = lbl_80563B2C;
    a = setDrawListColor(0xFF646464);
    b = setLightAmbientColor(0xFFB4B4B4);
    old = setGlobalDrawScalar(sUnitFloat);
    *(struct RenderWords3 *)oldcolor = *(struct RenderWords3 *)DrawList_getGlobalDrawDirection();
    DrawList_setGlobalDirection(color);
    setUseReflectionTevPipeline(1);
    getTextureSlotTexObj(*(int *)(obj + 0xA8));
    setEnvMapTexture();
    DrawList_saveProjection(state, lbl_80563B20, lbl_80563B30, lbl_8055F39C);
    MRModel_SetInstanceTransform(*(int *)(obj + 0x50), obj + 0x54);
    setUseReflectionTevPipeline(0);
    DrawList_setGlobalDirection(oldcolor);
    setGlobalDrawScalar(old);
    setLightAmbientColor(b);
    setDrawListColor(a);
    DrawList_restoreProjection(state, -1);
}
#pragma pop

extern double sin(double);
typedef unsigned int u32;
typedef float f32;
extern f32 lbl_80563B1C;
/* Return the midpoint of two adjacent floats: values[0] + (values[1] - values[0]) * 0.5, where lbl_80563B1C is the constant 0.5. */
/* Return the midpoint of two adjacent floats: values[0] + (values[1] - values[0]) * 0.5. */ f32 midpointOfTwoFloats(void *pair) {
    f32 *values = (f32 *)pair;
    f32 delta = values[1] - values[0];
    f32 midpoint = values[0];
    midpoint += delta * lbl_80563B1C;
    return midpoint;
}

/* Return the sine of an angle (in radians) as a float. */
/* Single-precision sine: sin of an angle in radians. */ f32 sinSingle(f32 angleRad) {
    return (f32)sin(angleRad);
}

/* Copy 36 bytes (9 words) from src to dst. */
/* Copy a fixed 36-byte (nine-word) block from src to dst. */ void copyNineWords(void *dst, const void *src) {
    struct Copy {
        u32 words[9];
    };
    *(struct Copy *)dst = *(const struct Copy *)src;
}

/* Bare-return identity hook: its empty body leaves the incoming pointer in r3, so the caller gets its argument (the object's source matrix at +0x84) back for copyNineWords. */ void identityPointerSource(void) {
    /* Empty callback: does no work and leaves its incoming pointer in r3, so when called
     * as (void* (*)(void*)) it effectively returns the argument unchanged (identity source for a copy). */
}

/* Refresh an object's cached achievement-level name, "Level %d" label and formatted display text from a resource string. */ void updateAchievementLevelLabel(void *arg0) {
    /* Update this object's cached text/labels from a resource string: copy up to 0x32
     * chars from getAchievementLevelName(id,size) into the child buffer, set a "Level %d" label
     * when size > 0, then format the display string at arg0+0x20. */
    typedef void (*FormatFn)(char *, int, const char *, ...);
    void *tmp = arg0;
    void *child;
    int textSize;
    int resourceId;
    unsigned char ch;
    int remaining;
    unsigned char *dst;
    unsigned char *src;
    textSize = *(int *)((char *)arg0 + 0x1C);
    child = *(void **)((char *)tmp + 0x18);
    resourceId = *(int *)((char *)arg0 + 0x70);
    *(int *)((char *)arg0 + 0x74) = textSize;
    *(int *)((char *)child + 0x4C) = textSize;
    src = getAchievementLevelName(resourceId, textSize);
    if (src == 0)
        goto noSource;
    dst = (unsigned char *)child + 4;
    remaining = 0x32;
    goto copyChar;
nextChar:
    remaining--;
    if (remaining > 0)
        goto copyChar;
    dst[-1] = 0;
    goto copyDone;
copyChar:
    ch = *src++;
    *dst++ = ch;
    if ((signed char)ch == 0)
        goto copyDone;
    goto nextChar;
noSource:
    *((unsigned char *)child + 4) = 0;
copyDone:
    if (textSize > 0)
        ((FormatFn)boundedSprintf)((char *)child + 0x36, 0x14, sLevelFmt, textSize);
    else
        *((unsigned char *)child + 0x36) = 0;
    ((FormatFn)boundedSprintf)((char *)arg0 + 0x20, 0x50, &lbl_8055C38C, getAchievementLevelName(*(int *)((char *)arg0 + 0x70), *(int *)((char *)arg0 + 0x74)));
}

extern int hideActiveWindowGroup(int);
extern int showActiveWindowGroup(int);
/* Update 5-star level indicators: highlight selected (0x74) and show achieved (<= 0x1C). */
/* Show/hide the five star level indicators: highlight the selected star and mark stars up to the achieved level. */ void updateStarLevelIndicators(void *menu) {
    int i;
    for (i = 1; i <= 5; i++) {
        if (*(int *)((char *)menu + 0x74) == i)
            showActiveWindowGroup(i + 5);
        else
            hideActiveWindowGroup(i + 5);
        if (i <= *(int *)((char *)menu + 0x1C)) {
            showActiveWindowGroup(i);
            hideActiveWindowGroup(i + 10);
        } else {
            showActiveWindowGroup(i + 10);
            hideActiveWindowGroup(i);
        }
    }
}

// The achievement-level dialog fn_80259224 builds: the name of the threshold a
// level reached, the "Level %d" line and the level itself.
typedef struct LevelDialog {
    /* 0x00 */ void *vtable;             // lbl_80345158
    /* 0x04 */ char rankName[0x32];      // name of the threshold reached
    /* 0x36 */ char levelText[0x14];     // "Level %d", empty below level 1
    /* 0x4A */ unsigned char flag4A;
    /* 0x4B */ char pad4B;
    /* 0x4C */ int level;                // level the dialog shows
    /* 0x50 */ int sound;                // sound to release when the dialog goes away, -1 when none
    /* 0x54 */ char pad54[0x54];
    /* 0xA8 */ int context;
} LevelDialog;

// The "previous/next level" button of that dialog (operatorNew makes it and
// fn_80259224 fills these in); handleLevelButtonMessage is its message handler.
typedef struct LevelButton {
    /* 0x00 */ void *vtable;             // lbl_803450F8
    /* 0x04 */ char pad04[0x10];
    /* 0x14 */ int pad14;
    /* 0x18 */ LevelDialog *dialog;
    /* 0x1C */ int levelCount;           // how many levels the achievement has
    /* 0x20 */ char description[0x50];   // "%s" filled with the threshold's name
    /* 0x70 */ int achievement;          // which achievement the levels belong to
    /* 0x74 */ int level;                // level the button is on
} LevelButton;

// Message handler of the achievement-level selector button: "one level down"
// (0x128) and "one level up" (0x126) step the level within the achievement's
// thresholds and refresh the dialog's texts with the name and value of the
// threshold now shown; a button already at the first or last level plays the
// "cannot go any further" cue instead.
/* Handle the achievement-level selector button: step the level within the achievement's thresholds and refresh the dialog's name and level text, or play the limit cue when the level cannot change. */ int handleLevelButtonMessage(void *self, int message) {
    typedef void (*Fmt)(char *, int, const char *, ...);
    LevelButton *button = (LevelButton *)self;
    LevelDialog *dialog;
    int level;
    unsigned char *nameSrc;
    unsigned char nameC;
    int nameLeft;
    unsigned char *nameDst;
    int bounded;
    int stepped;
    int oldLevel;
    int achievement;
    int level2;
    LevelDialog *dialog2;
    unsigned char *nameSrc2;
    unsigned char nameC2;
    int nameLeft2;
    unsigned char *nameDst2;
    int bounded2;
    int stepped2;
    int oldLevel2;
    int achievement2;

    switch (message) {
    case 0x128:  // one level down
        oldLevel = button->level;
        level = button->levelCount;
        stepped = oldLevel - 1;
        button->level = stepped;
        bounded = 1;                     // never below the first level
        if (stepped > 1) bounded = stepped;
        if (bounded < level) level = bounded;  // nor above what the achievement has
        button->level = level;
        if (oldLevel != level) {
            achievement = button->achievement;
            dialog = button->dialog;
            dialog->level = level;
            nameSrc = getAchievementLevelName(achievement, level);
            if (nameSrc == 0) goto prev_else;
            nameDst = (unsigned char *)(dialog->rankName);
            nameLeft = 0x32;
            goto prev_copy;
prev_next:
            nameLeft--;
            if (nameLeft > 0) goto prev_copy;
            nameDst[-1] = 0;
            goto prev_done;
prev_copy:
            nameC = *nameSrc++;
            *nameDst++ = nameC;
            if ((signed char)nameC == 0) goto prev_done;
            goto prev_next;
prev_else:
            dialog->rankName[0] = 0;
prev_done:
            if (level > 0) {
                ((Fmt)boundedSprintf)(dialog->levelText, 0x14, sLevelFmt, level);
            } else {
                dialog->levelText[0] = 0;  // below the first threshold: no level
            }
            ((Fmt)boundedSprintf)(button->description, 0x50, &lbl_8055C38C,
                        getAchievementLevelName(button->achievement, button->level));
        } else {
            suppressUiKeySound();
            playUiSound(1);
        }
        return 1;
    case 0x126:  // one level up
        oldLevel2 = button->level;
        level2 = button->levelCount;
        stepped2 = oldLevel2 + 1;
        button->level = stepped2;
        bounded2 = 1;
        if (stepped2 > 1) bounded2 = stepped2;
        if (bounded2 < level2) level2 = bounded2;
        button->level = level2;
        if (oldLevel2 != level2) {
            achievement2 = button->achievement;
            dialog2 = button->dialog;
            dialog2->level = level2;
            nameSrc2 = getAchievementLevelName(achievement2, level2);
            if (nameSrc2 == 0) goto next_else;
            nameDst2 = (unsigned char *)(dialog2->rankName);
            nameLeft2 = 0x32;
            goto next_copy;
next_next:
            nameLeft2--;
            if (nameLeft2 > 0) goto next_copy;
            nameDst2[-1] = 0;
            goto next_done;
next_copy:
            nameC2 = *nameSrc2++;
            *nameDst2++ = nameC2;
            if ((signed char)nameC2 == 0) goto next_done;
            goto next_next;
next_else:
            dialog2->rankName[0] = 0;
next_done:
            if (level2 > 0) {
                ((Fmt)boundedSprintf)(dialog2->levelText, 0x14, sLevelFmt, level2);
            } else {
                dialog2->levelText[0] = 0;
            }
            ((Fmt)boundedSprintf)(button->description, 0x50, &lbl_8055C38C,
                        getAchievementLevelName(button->achievement, button->level));
        } else {
            suppressUiKeySound();
            playUiSound(1);
        }
        return 1;
    default:
        return 0;
    }
}

// One row of the achievements display: a value counting up to a goal, graded
// against the thresholds of one achievement (sSrcCoefTable, "score", "win",
// "AAA", "air", "tree_run", "drift", "rings", ...).  resetAchievementRow fills a row
// in and updateAchievementRow updates it once per frame.
#ifndef ACHIEVEMENT_ROW_DEFINED
#define ACHIEVEMENT_ROW_DEFINED
typedef struct AchievementRow {
    /* 0x00 */ char pad00[0x18];
    /* 0x18 */ int achievement;           // which achievement this row shows
    /* 0x1C */ int startValue;            // value the row starts counting from
    /* 0x20 */ int goal;                  // value the row counts up to
    /* 0x24 */ int pad24;
    /* 0x28 */ float progress;            // value shown, eased towards the goal
    /* 0x2C */ char progressText[0x14];   // progress as text
    /* 0x40 */ char goalText[0x14];       // next threshold as text, empty at the last one
    /* 0x54 */ float rate;                // progress added per second
    /* 0x58 */ unsigned char done;        // the progress has not reached the goal yet
    /* 0x59 */ unsigned char soundPending; // play soundId once, then clear
    /* 0x5C */ int soundId;               // result sound to play
    /* 0x60 */ char rankName[0x32];       // name of the threshold reached
    /* 0x92 */ char shownRankName[0x32];  // rankName as last handed to the achievement list
    /* 0xC4 */ unsigned char flagC4;      // row belongs to the results screen
    /* 0xC5 */ unsigned char flagC5;      // row is live
    /* 0xC8 */ int rank;                  // how many thresholds the value passed
    /* 0xCC */ float timer;               // seconds since the row started
} AchievementRow;
#endif

extern char lbl_80344E20[];
#pragma cplusplus on
/* Reset an achievements-display row to its start value: refresh the progress, goal and rank text, clear counting state, restart the tally banner and hide the result HUD groups. */ extern "C" void resetAchievementRow(void *arg0) {
    // The "achieve tally" banner of the results/pause screen (achievementBanner);
    // slots 12 and 14 are the ones updateAchievementRow uses as show() and setProgress().
    class AchievementBanner {
    public:
        virtual void m0();
        virtual void m1();
        virtual void m2();
        virtual void m3();
        virtual void m4();
        virtual void m5();
        virtual void m6();
        virtual void m7();
        virtual void m8();
        virtual void m9();
        virtual void m10();
        virtual void m11();
        virtual void show(char *name);
        virtual void m13();
        virtual void setProgress(char *name, float amount);
    };
    AchievementRow *row = (AchievementRow *)arg0;
    float start;
    int showName;
    int value;
    int result;
    unsigned char goalC;
    unsigned char *goalSrc;
    int goalLeft;
    unsigned char *goalDst;
    unsigned char *nameSrc;
    unsigned char nameC;
    int nameLeft;
    unsigned char *nameDst;
    unsigned char blankC;
    unsigned char *blankSrc;
    int blankLeft;
    unsigned char *blankDst;
    unsigned char shownC;
    unsigned char *shownSrc;
    int shownLeft;
    unsigned char *shownDst;

    // The row starts at its start value rather than counting up to it from zero.
    start = (float)row->startValue;
    row->progress = start;
    value = (int)(start + s_floatEpsilon);  // 2^-23 bias, then truncate
    writeTextNumber(row->progressText, 0x14, value);
    // A results-screen row keeps its threshold name hidden until it is finished.
    showName = 1;
    if (row->flagC4 != 0) {
        if (row->done != 0 || row->flagC5 == 0) {
            showName = 0;
        }
    }
    result = getAchievementLevel(row->achievement, value);
    row->rank = result;
    result = getAchievementLevelValue(row->achievement, result + 1);
    if (result >= 0) {
        writeTextNumber(row->goalText, 0x14, result);
    } else {
        goalDst = (unsigned char *)(row->goalText);  // last threshold: blank the text
        goalSrc = lbl_8055C380;
        goalLeft = 0x14;
        goto goal_copy;
goal_next:
        goalLeft--;
        if (goalLeft > 0) goto goal_copy;
        goalDst[-1] = 0;
        goto goal_done;
goal_copy:
        goalC = *goalSrc++;
        *goalDst++ = goalC;
        if ((signed char)goalC != 0) goto goal_next;
goal_done:;
    }
    nameSrc = getAchievementLevelName(row->achievement, row->rank);
    if (nameSrc != 0 && showName != 0) {
        nameDst = (unsigned char *)(row->rankName);
        nameLeft = 0x32;
        goto name_copy;
name_next:
        nameLeft--;
        if (nameLeft > 0) goto name_copy;
        nameDst[-1] = 0;
        goto name_done;
name_copy:
        nameC = *nameSrc++;
        *nameDst++ = nameC;
        if ((signed char)nameC == 0) goto name_done;
        goto name_next;
    } else {
        blankDst = (unsigned char *)(row->rankName);  // nothing named: blank it
        blankSrc = lbl_8055C380;
        blankLeft = 0x32;
        goto blank_copy;
blank_next:
        blankLeft--;
        if (blankLeft > 0) goto blank_copy;
        blankDst[-1] = 0;
        goto name_done;
blank_copy:
        blankC = *blankSrc++;
        *blankDst++ = blankC;
        if ((signed char)blankC != 0) goto blank_next;
    }
name_done:
    // Counting state cleared: the row is not done and has no result sound queued.
    row->done = 1;
    row->soundPending = 0;
    row->soundId = -0x3E8;
    if (row->flagC4 != 0) {
        // restart the tally banner ("achieve_tally", the same name updateAchievementRow
        // fills in) from zero progress and show it again
        ((AchievementBanner *)achievementBanner)->setProgress(lbl_80344E20, sNullFloat);
        ((AchievementBanner *)achievementBanner)->show(lbl_80344E20);
    }
    hideActiveWindowGroup(0x10);  // fade the next-threshold and goal-reached elements out
    hideActiveWindowGroup(0xD);
    // The threshold name counts as announced already: updateAchievementRow only reports
    // a name to the achievement list when it changes.
    shownSrc = (unsigned char *)(row->rankName);
    shownDst = (unsigned char *)(row->shownRankName);
    shownLeft = 0x32;
    goto shown_copy;
shown_next:
    shownLeft--;
    if (shownLeft > 0) goto shown_copy;
    shownDst[-1] = 0;
    goto shown_done;
shown_copy:
    shownC = *shownSrc++;
    *shownDst++ = shownC;
    if ((signed char)shownC != 0) goto shown_next;
shown_done:;
}
#pragma cplusplus reset
/* Intentionally empty callback in the achievements display code; does no work. */ void achievementsEmptyCallback(void) {
    /* Intentionally empty callback in the achievements display code: does no work. */
}

extern int stricmp(const char *, const char *);
extern float getFrameDeltaTime(void);           // seconds since the last frame
extern int getAchievementThresholdCount(int achievement);  // how many thresholds an achievement has
extern void activateTrailByName(void *);          // marks the achievement of this name as reached
extern void deactivateTrailByName(void *);          // clears the "reached" flag of this achievement name
extern void requestFade(int);             // asks for a result sound to be played
extern float lbl_80563B34;                // 0.8f: seconds the value waits before it starts climbing

// (AchievementRow is declared above resetAchievementRow.)

#pragma cplusplus on
// One row of the achievements display: eases the shown value towards the goal,
// refreshes the value and next-threshold text and the name of the threshold
// reached, and fades the HUD elements that go with them in and out.
/* Update one achievements-display row: ease the shown value toward the goal, refresh the progress/next-threshold text and threshold name, close the banner on completion, and fade the associated HUD groups in/out. */ extern "C" void updateAchievementRow(void *arg0) {
    class AchievementBanner {
    public:
        virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
        virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
        virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
        virtual void show(char *name);
        virtual void finish(char *name);
        virtual void setProgress(char *name, float amount);
    };
    char *ctx = (char *)lbl_80344DE0;  // +0x20/+0x40 banner names, +0x464 achievement name
    AchievementRow *row = (AchievementRow *)arg0;
    float amount, capped;
    int value, showName, result;
    unsigned char wasDone;
    unsigned char goalC; unsigned char *goalSrc; int goalLeft; unsigned char *goalDst;
    unsigned char rankC; unsigned char *rankSrc; int rankLeft; unsigned char *rankDst;
    unsigned char blankC; unsigned char *blankSrc; int blankLeft; unsigned char *blankDst;
    unsigned char shownC; unsigned char *shownSrc; int shownLeft; unsigned char *shownDst;

    // A new threshold name that has not been handed to the achievement list yet:
    // report the achievement as reached and remember the name.
    if (stricmp(row->shownRankName, row->rankName) != 0 && row->rankName[0] != 0) {
        activateTrailByName(ctx + 0x464);
        shownSrc = (unsigned char *)(row->rankName);
        shownDst = (unsigned char *)(row->shownRankName);
        shownLeft = 0x32;
        goto shown_copy;
shown_next:
        shownLeft--;
        if (shownLeft > 0) goto shown_copy;
        shownDst[-1] = 0;
        goto shown_done;
shown_copy:
        shownC = *shownSrc++;
        *shownDst++ = shownC;
        if ((signed char)shownC != 0) goto shown_next;
shown_done:;
    }
    // Once the pause is over, ease the shown value up by rate * dt, up to the goal.
    if (*(unsigned char *)&achievementCountActive && row->timer >= lbl_80563B34) {
        capped = row->progress + row->rate * getFrameDeltaTime();
        amount = (float)row->goal;
        amount = amount < capped ? amount : capped;
        row->progress = amount;
    }
    wasDone = row->done;
    row->done = (int)(row->progress + s_floatEpsilon) < row->goal;
    row->timer += getFrameDeltaTime();
    if (row->done) {
        // Still counting: keep the banner filled to the shared progress.
        float limit = achievementCountLimit;
        amount = sUnitFloat;
        amount = amount < limit ? amount : limit;
        ((AchievementBanner *)achievementBanner)->setProgress(ctx + 0x40, amount);
    } else if (wasDone) {
        // Just reached the goal: close the banner and play the result jingle.
        ((AchievementBanner *)achievementBanner)->finish(ctx + 0x40);
        if (row->flagC4 && row->flagC5) {
            ((AchievementBanner *)achievementBanner)->show(ctx + 0x20);
            showActiveWindowGroup(0x10);
            row->timer = sNullFloat;
        }
    }
    if (row->soundPending) {
        deactivateTrailByName(ctx + 0x464);
        requestFade(row->soundId);
    }
    value = (int)(row->progress + s_floatEpsilon);
    writeTextNumber(row->progressText, 0x14, value);
    // A results-screen row only shows its threshold name once it is finished.
    showName = 1;
    if (row->flagC4 != 0) {
        if (row->done != 0 || row->flagC5 == 0) {
            showName = 0;
        }
    }
    result = getAchievementLevel(row->achievement, value);
    row->rank = result;
    result = getAchievementLevelValue(row->achievement, result + 1);
    if (result >= 0) {
        writeTextNumber(row->goalText, 0x14, result);
    } else {
        goalDst = (unsigned char *)(row->goalText);  // no threshold left: blank the text
        goalSrc = lbl_8055C380;
        goalLeft = 0x14;
        goto goal_copy;
goal_next:
        goalLeft--;
        if (goalLeft > 0) goto goal_copy;
        goalDst[-1] = 0;
        goto goal_done;
goal_copy:
        goalC = *goalSrc++;
        *goalDst++ = goalC;
        if ((signed char)goalC != 0) goto goal_next;
goal_done:;
    }
    rankSrc = getAchievementLevelName(row->achievement, row->rank);
    if (rankSrc != 0 && showName != 0) {
        rankDst = (unsigned char *)(row->rankName);
        rankLeft = 0x32;
        goto rank_copy;
rank_next:
        rankLeft--;
        if (rankLeft > 0) goto rank_copy;
        rankDst[-1] = 0;
        goto rank_done;
rank_copy:
        rankC = *rankSrc++;
        *rankDst++ = rankC;
        if ((signed char)rankC == 0) goto rank_done;
        goto rank_next;
    } else {
        blankDst = (unsigned char *)(row->rankName);  // nothing to name: blank it
        blankSrc = lbl_8055C380;
        blankLeft = 0x32;
        goto blank_copy;
blank_next:
        blankLeft--;
        if (blankLeft > 0) goto blank_copy;
        blankDst[-1] = 0;
        goto rank_done;
blank_copy:
        blankC = *blankSrc++;
        *blankDst++ = blankC;
        if ((signed char)blankC != 0) goto blank_next;
    }
rank_done:
    // The last threshold has a name of its own instead of a "next goal" line.
    if (row->rank >= getAchievementThresholdCount(row->achievement)) {
        showActiveWindowGroup(0x15); hideActiveWindowGroup(0x14);
    } else {
        showActiveWindowGroup(0x14); hideActiveWindowGroup(0x15);
    }
    if (row->rank == 0 || row->flagC4) hideActiveWindowGroup(0xF);
    else showActiveWindowGroup(0xF);
    if (row->flagC4) hideActiveWindowGroup(0xE);
    else showActiveWindowGroup(0xE);
    if (row->rank < 2 || row->flagC4) hideActiveWindowGroup(0x11);
    else showActiveWindowGroup(0x11);
    if (row->done || IsLowAndFlagged_(row)) hideActiveWindowGroup(0xD);
    else showActiveWindowGroup(0xD);
}
#pragma cplusplus reset

int handleAchievementRowInput(void *self, int input) {
    /* Handle a message for one achievements-display row: while the row is still
       counting, silence input sounds; the message selects a status/sound action
       (force-complete, cancel, or the two navigation directions). */
    AchievementRow *row = (AchievementRow *)self;
    if (row->done != 0 || IsLowAndFlagged_(row) != 0) {
        suppressUiKeySound();
    }
    switch (input) {
    case 0xD:
        if (row->flagC4 != 0) {
            if (row->done != 0) {
                row->progress = (float)row->goal;
            } else if (IsLowAndFlagged_(row) == 0) {
                row->soundPending = 1;
                row->soundId = -2;
            }
            break;
        }
        if (row->rank > 1 || isAchievementUnlockFeatureEnabled() != 0) {
            if (IsLowAndFlagged_(row) == 0) {
                row->soundId = 3;
                row->soundPending = 1;
                break;
            }
        }
        playUiSound(1);
        return 0;
    case 0x1B:
        if (row->flagC4 == 0) {
            row->soundPending = 1;
            row->soundId = -1;
            break;
        }
        return 0;
    case 0x126:
        if (row->flagC4 == 0) {
            row->soundPending = 1;
            row->soundId = 1;
            requestSpeakerRefreshSkip();
            break;
        }
        return 0;
    case 0x128:
        if (row->flagC4 == 0) {
            row->soundPending = 1;
            row->soundId = 2;
            requestSpeakerRefreshSkip();
            break;
        }
        return 0;
    default:
        return 0;
    }
    return 1;
}

extern unsigned char *getAchievementLevelName(int, int);
extern int boundedSprintf(char *, int, const char *, int);
extern const char sLevelFmt[];
/* Copy a bounded achievement-level name into the object's label buffer and format its "Level %d" string. */ void setObjectLevelLabel(void *arg0) {
    /* Copy a bounded text label into the object and format its level string. */
    typedef void (*Fmt)(char *, int, const char *, ...);
    void *request = arg0;
    void *obj;
    int level;
    int textId;
    unsigned char c;
    int count;
    unsigned char *dst;
    unsigned char *src;

    level = *(int *)((char *)arg0 + 0x24);
    textId = *(int *)((char *)arg0 + 0x20);
    obj = *(void **)((char *)request + 0x18);
    *(int *)((char *)obj + 0x4C) = level;
    src = getAchievementLevelName(textId, level);
    if (src == 0)
        goto else_copy;
    dst = (unsigned char *)obj + 4;
    count = 0x32;
    goto copy;
next:
    count--;
    if (count > 0)
        goto copy;
    dst[-1] = 0;
    goto done;
copy:
    c = *src++;
    *dst++ = c;
    if ((signed char)c == 0)
        goto done;
    goto next;
else_copy:
    *((unsigned char *)obj + 4) = 0;
done:
    if (level > 0)
        ((Fmt)boundedSprintf)((char *)obj + 0x36, 0x14, sLevelFmt, level);
    else
        *((unsigned char *)obj + 0x36) = 0;
}

#pragma scheduling invalid_target
/* Refresh an achievement row's display label once the row is live and
 * unfinished: cache its rank and achievement id, copy the resource name into
 * the child label, format its "Level %d" tag and mark the child active. */
/* Refresh a live, unfinished achievement row's display label: cache rank/id, copy the level name into the child, format its "Level %d" tag, mark the child active. */ void refreshAchievementRowLabel(void *item) {
    typedef void (*Fmt)(char *, int, const char *, ...);
    AchievementRow *row = *(AchievementRow **)((char *)item + 0x1C);
    if (row->flagC5 == 0)
        return;
    if (row->done != 0)
        return;
    *(int *)((char *)item + 0x24) = row->rank;
    *(int *)((char *)item + 0x20) = row->achievement;
    {
        void *self = item;
        void *request = self;
        void *child;
        int level;
        int textId;
        unsigned char ch;
        int remaining;
        unsigned char *dst;
        unsigned char *src;

        level = *(int *)((char *)self + 0x24);
        textId = *(int *)((char *)self + 0x20);
        child = *(void **)((char *)request + 0x18);
        *(int *)((char *)child + 0x4C) = level;
        src = getAchievementLevelName(textId, level);
        if (src == 0)
            goto else_copy;
        dst = (unsigned char *)child + 4;
        remaining = 0x32;
        goto copy;
    next:
        remaining--;
        if (remaining > 0)
            goto copy;
        dst[-1] = 0;
        goto done;
    copy:
        ch = *src++;
        *dst++ = ch;
        if ((signed char)ch == 0)
            goto done;
        goto next;
    else_copy:
        *((unsigned char *)child + 4) = 0;
    done:
        if (level > 0)
            ((Fmt)boundedSprintf)((char *)child + 0x36, 0x14, sLevelFmt, level);
        else
            *((unsigned char *)child + 0x36) = 0;
    }
    *(unsigned char *)((char *)*(void **)((char *)item + 0x18) + 0x4A) = 1;
}
#pragma scheduling on
extern void *createUIObjects(void);
extern int MRModel_ReleaseModel(int);
extern int releaseTextureRef(int);
extern int fn_80128668(void *);
extern int lbl_80344DE0[];
extern void *achievementBanner;
extern int lbl_80345158;
extern float sNullFloat;
extern float achievementCountLimit;
extern signed char achievementCountActive;
extern int uiAnimeScriptGetSetValue(void);
