#include "types.h"
/* The virtual calls drawGateStarArt makes: v9 is the zone HUD's own test (+0x24),
 * v10/vC are the scene object it holds at +0x54 looking something up by name
 * (+0x10 gives the object it finds, +0x0C the same kind of lookup, unused). */
struct V9_8013FAC4 { virtual void d0(); virtual void d1(); virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3(); virtual void m4(); virtual void *v9(int); };
struct ZoneV9_80141574 { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual s32 v9(); };
typedef struct ZoneV9_80141574 ChallengeManagerVTable;
struct V10_8013FAC4 { virtual void d0(); virtual void d1(); virtual void *v10(void *); };
struct VC_8013FAC4 { virtual void d0(); virtual void vC(void *); };
extern "C" void *memset(void *, s32, u32);
extern "C" f32 getGreenFlagTimeRemaining(void);
extern "C" s32 isSceneActive(void);
extern "C" s32 getVehicleSlotIndex(s32);
extern "C" void pushAwardIfEnabled(s32, s32, s32);
extern "C" void pushAwardsRaceTimeIfEnabled(s32, s32, f32);
extern "C" f32 timeBonusDecayPerFrame, negTimeBonusDecayPerFrame;
extern "C" f32 s_floatEpsilon[];
extern "C" u8 bonusBankVolumeLevels[];
struct SubArray8013D2C4 {
    void **ptr;
    s32 count;
    s32 cap;
    void *storage[16];
    inline SubArray8013D2C4() : ptr(storage), count(0), cap(0x10) {}
    inline void init() {
        ptr = storage;
        cap = 0x10;
        count = 0;
    }
    inline void push(void *w) {
        s32 idx = count;
        void **arr = ptr;
        count = idx + 1;
        arr[idx] = w;
    }
};
/* Circular queue of 12-byte records (ZoneMaster::rb, ZoneMaster+0xC0): the
 * read index is `tail`, the write index `head`, and both wrap at `cap`.
 * ringBufPop pops the oldest record, ringBufPeek looks `n` records ahead. */
struct RingBuf8013D2C4 {
    void *ptr;
    s32 cap;
    s32 head;
    s32 tail;
    u8 storage[0x64];
    inline RingBuf8013D2C4() : ptr(storage), cap(8), head(0), tail(0) {}
    inline void init() {
        head = 0;
        cap = 8;
        ptr = storage;
        tail = 0;
    }
    inline s32 peek(s32 n) {
        s32 t = tail;
        s32 c = cap;
        s32 count = c + (head - t);
        if (n >= count % c)
            return 0;
        char *tmp = (char *)c + t;
        s32 *base = (s32 *)ptr;
        s32 index = (s32)(tmp + n) % c;
        return (s32)base + index * 12;
    }
};
typedef struct RingBuf8013D2C4 TimeBonusRingBuf;
extern "C" s32 createSoundObject(void *, s32);
extern "C" void Abend_Panic(const char *, ...);
struct Sub134_8013D2C4 {
    u8 pad0[0x8];
    void *p140;
    u8 pad1[4];
    void *p148;
    void *p14C;
    void *p150;
    u8 pad2[4];
    void *p158;
    void *p15C;
    void *p160;
    char s164[0x14];
    char s178[0x14];
    char s18C[0x14];
    char s1A0[0x14];
    char s1B4[0x14];
    char s1C8[0xA];
    char s1D2[0x14];
    char s1E6[0x14];
    char s1FA[0x14];
    char s20E[0x14];
    char s222[0x1A];
    inline Sub134_8013D2C4() : p140(0), p148(0), p14C(0), p150(0), p158(0), p15C(0), p160(0) {
        memset(s164, 0x7A, 3); s164[3] = 0;
        memset(s178, 0x7A, 3); s178[3] = 0;
        memset(s18C, 0x7A, 3); s18C[3] = 0;
        memset(s1A0, 0x7A, 3); s1A0[3] = 0;
        memset(s1B4, 0x7A, 3); s1B4[3] = 0;
        memset(s1C8, 0x7A, 3); s1C8[3] = 0;
        memset(s1D2, 0x7A, 3); s1D2[3] = 0;
        memset(s1E6, 0x7A, 3); s1E6[3] = 0;
        memset(s1FA, 0x7A, 3); s1FA[3] = 0;
        memset(s20E, 0x7A, 3); s20E[3] = 0;
        memset(s222, 0x7A, 3); s222[3] = 0;
    }
    inline void init(s32 z = 0) {
        p140 = (void *)z;
        p148 = (void *)z;
        p14C = (void *)z;
        p150 = (void *)z;
        p158 = (void *)z;
        p15C = (void *)z;
        p160 = (void *)z;
        memset(s164, 0x7A, 3); s164[3] = z;
        memset(s178, 0x7A, 3); s178[3] = z;
        memset(s18C, 0x7A, 3); s18C[3] = z;
        memset(s1A0, 0x7A, 3); s1A0[3] = z;
        memset(s1B4, 0x7A, 3); s1B4[3] = z;
        memset(s1C8, 0x7A, 3); s1C8[3] = z;
        memset(s1D2, 0x7A, 3); s1D2[3] = z;
        memset(s1E6, 0x7A, 3); s1E6[3] = z;
        memset(s1FA, 0x7A, 3); s1FA[3] = z;
        memset(s20E, 0x7A, 3); s20E[3] = z;
        memset(s222, 0x7A, 3); s222[3] = z;
    }
};
extern "C" void setFloatField(void *, f32);
extern "C" void *loadZoneEffectTextures(void *);
extern "C" f32 lbl_805614C0;
extern "C" f32 lbl_805614AC;
extern "C" f32 lbl_805614C4;
struct Timer8013D2C4 {
    u32 t[2];
    inline Timer8013D2C4(f32 v) { setFloatField(this, v); }
    inline void init(f32 v) { setFloatField(this, v); }
};
/* The zone system's two effect textures, loaded by name by loadZoneEffectTextures
 * ("zonelite.tex" and "zoneglow.tex"); each holds a texture-table slot. */
struct ZoneTextures {
    void *liteTex;
    void *glowTex;
    inline ZoneTextures() { loadZoneEffectTextures(this); }
    inline void init() { loadZoneEffectTextures(this); }
};
extern "C" u8 lbl_8032CAF0[];
/* ZoneMaster - the zone system's owner object (vtable lbl_8032CAF0).
 * It loads zlmain/zlclosure/zlresult, the zone textures and the zone table
 * it allocates from the heap it names "ZoneMaster::tab" (zoneHudLayout+0x78);
 * the game keeps its single instance in lbl_8055E1C0. */
struct ZoneMaster {
    void *vt;
    u32 unk4;
    SubArray8013D2C4 sa;
    void *w54;
    void *w58;
    void *w5C;
    s32 f60;
    void **p64;
    s32 f68;
    Timer8013D2C4 t6C;
    Timer8013D2C4 t74;
    Timer8013D2C4 t7C;
    Timer8013D2C4 t84;
    Timer8013D2C4 t8C;
    u8 pad94[0xC];
    void *a0;
    void *a4;
    void *a8;
    void *ac;
    void *b0;
    void *b4;
    void *b8;
    s32 bc;
    TimeBonusRingBuf rb;
    s32 f130;
    Sub134_8013D2C4 sub;
    u8 pad23C[0x18];
    s32 f254;
    u8 f258;
    u8 pad259[0xF];
    f32 f268;
    u8 f26C;
    u8 pad26D[3];
    s32 f270;
    s32 f274;
    s32 f278;
    s32 f27C;
    ZoneTextures zoneTex;
    s32 f288;
    inline void *operator new(u32, void *p) { return p; }
    inline void init() {
        f32 fc0 = lbl_805614C0;
        vt = lbl_8032CAF0;
        sa.init();
        t6C.init(fc0);
        t74.init(lbl_805614C0);
        t7C.init(lbl_805614AC);
        t84.init(lbl_805614AC);
        t8C.init(lbl_805614C4);
        rb.init();
        sub.init();
        zoneTex.init();
    }
    inline ZoneMaster() : vt(lbl_8032CAF0), sa(), t6C(lbl_805614C0), t74(lbl_805614C0), t7C(lbl_805614AC), t84(lbl_805614AC), t8C(lbl_805614C4), rb(), sub(), zoneTex() {}
    inline void initWidgets(const char *base);
};
extern "C" void *fn_80145E70(const char *);
extern "C" void *RegisterTextureByName(const char *, s32);
inline void ZoneMaster::initWidgets(const char *base) {
    void *w0 = fn_80145E70(base + 0x0);
    w54 = w0;
    sa.push(w0);
    void *w1 = fn_80145E70(base + 0xC);
    w58 = w1;
    sa.push(w1);
    void *w2 = fn_80145E70(base + 0x1C);
    w5C = w2;
    sa.push(w2);
    a0 = RegisterTextureByName(base + 0x2C, 0);
    a4 = RegisterTextureByName(base + 0x38, 0);
    a8 = RegisterTextureByName(base + 0x48, 0);
    ac = RegisterTextureByName(base + 0x58, 0);
    b0 = RegisterTextureByName(base + 0x68, 0);
}
static inline void LoadWidget8013D2C4(s32 *dst, const char *base, s32 off) {
    const char *s = base + off;
    s32 r = createSoundObject((void *)s, 1);
    *dst = r;
    if (r == 0) {
        Abend_Panic(base + 0x148, s);
    }
}
extern "C" s32 lbl_8055E1C0;
extern "C" void *fn_80145E70(const char *);
extern "C" void *createSaveObject(const char *);
extern "C" void **getRaceStateBlock(void);
extern "C" u8 *getContestSlotEntry(void *);
extern "C" s32 createZoneEffectsManager(void);
extern "C" s32 AXGetStudio(void);
extern "C" void *getQuietValueFile(const char *);
extern "C" void releaseValueFile(void *);
extern "C" void addFloatSliderRow(const char *, void *, f32, f32, f32);
extern "C" char lbl_80559D20;
extern "C" void *initItemRecordDefaults(void *record);
extern "C" void fn_8002F30C(void *, s32, s32, void (*)(), void (*)());
extern "C" void *fn_801F181C(void *, const char *, void *, void *);
extern "C" void initTimeBonusParams(void *, void *);
extern "C" void fn_8013CC20(void *, s32);
extern "C" void LoadFloatOption(void *, void *, const char *);
extern "C" void Abend_Panic(const char *, ...);
extern "C" void *mrModelCreateFromPath(const char *, s32, s32);
extern "C" f32 lbl_805614C4;
class TPathDocument;
extern "C" void *loadPathGroups(void *out, TPathDocument *document);
extern "C" void fn_80141B58(void *);
extern "C" f32 lbl_80561494;
extern "C" f32 lbl_8056149C;
extern "C" f32 lbl_805614A0;
extern "C" u8 lbl_8032CAF0[];
extern "C" u8 lbl_8032CBB8[];
extern "C" u8 lbl_8032CC04[];
extern "C" f32 lbl_805614C0;
extern "C" f32 lbl_805614C4;
extern "C" f32 lbl_805614C8;
extern "C" f32 lbl_805614CC;
extern "C" f32 lbl_805614D0;
extern "C" f32 lbl_805614D4;
extern "C" void *fn_8007DF60(void *);
extern "C" void fn_8001DA84(void *);
extern "C" s32 createSoundObject(void *, s32);
extern "C" void *loadZoneEffectTextures(void *);
extern "C" void fn_80141748(void *);
extern "C" void fn_80141890(void *, void *, const char *, const char *, const char *, s32);
extern "C" void *RegisterTextureByName(const char *, s32);
extern "C" void *fn_802AE340(s32);
extern "C" s32 fn_802ADBA8(void *, const char *, void *, void *);
extern "C" void *fn_802AE0A4(s32, const char *);
extern "C" void *fn_801686B0(void *, const char *, f32, f32);
extern "C" void fn_80168734(void *, f32, f32, f32, f32);
extern "C" void *fn_80178A9C(void);
extern "C" void *fn_80178AA4(void);
extern "C" f64 mslSqrt(f32);
extern "C" s32 probeGroundSurface(void *, f32 *);
extern "C" s32 samplePathAtPoint(void **, s32, f32 *, f32);
extern "C" s32 getSessionOwner(void);
extern "C" f32 PSVECSquareDistance(void *, void *);
extern "C" void fn_802A9BFC(void *, void *, s32, s32, s32, s32, s32, f32);
extern "C" f32 lbl_80561504;
extern "C" f32 lbl_80561508;
struct PathNode { u8 data[0x24]; };
/* One zone path group: a ring of PathNode checkpoints. cfg.timeScale is the zone's
 * zone_time_scale difficulty multiplier; cfg.mode/cfg.flag come from the group's
 * "scoring_level%d" document keys "m"/"flag" (see loadPathGroupSettings). */
struct PathGroup {
    s32 count;        /* number of nodes */
    PathNode *nodes;  /* node array (0x24 bytes each, 0x10-byte heap header) */
    union {
        s32 pad[3];   /* legacy indexing */
        struct {
            f32 timeScale;    /* +0x08 */
            s32 mode;         /* "m" setting, default = lap id */
            s32 flag;         /* "flag" setting x zone score scale, default 10 */
        } cfg;
    };
};
struct PathData { s32 count; PathGroup *groups; };
static inline PathGroup *PathGroupAt(u8 *self) {
    return &(*(PathData **)(self + 0x64))->groups[*(s32 *)(self + 0x68)];
}
static inline u8 *NextPathNode1(u8 *self, u8 *item) {
    PathGroup *g = PathGroupAt(self);
    PathNode *last = &g->nodes[g->count] - 1;
    return (PathNode *)item == last ? (u8 *)g->nodes : item + 0x24;
}
static inline u8 *NextPathNode(u8 *self, u8 *item) {
    PathNode *last = &PathGroupAt(self)->nodes[PathGroupAt(self)->count] - 1;
    return (PathNode *)item == last ? (u8 *)PathGroupAt(self)->nodes : item + 0x24;
}
extern "C" f32 readFrameTime(void);
extern "C" void spawnTorchFireEffect(void *);
extern "C" f32 *DrawList_getCurrentMatrix(void);
extern "C" s32 GetPlayerCarIndex(s32);
extern "C" void fn_80140D1C(void *, void *, void *);
extern "C" void qsort(void *, u32, u32, int (*)(const void *, const void *));
extern "C" void *memset(void *, s32, u32);
extern "C" void resetAnimPlayer(int);
extern "C" f32 lbl_80561594;
extern "C" f32 lbl_80561598;
extern "C" f32 lbl_8056159C;
extern "C" f32 getTimerFraction(f32 *);
extern "C" u8 gTimeBonusParams[];
extern "C" char lbl_8032C96C[];
extern "C" void destroyEntrySetHolder(int, int);
extern "C" void setFloatField(void *, f32);
extern "C" f32 timeBonusCap;
extern "C" f32 lbl_80561500;
extern "C" f32 s_floatEpsilon[];
extern "C" f32 kZeroScalar;
extern "C" f32 lbl_805614AC;
extern "C" f32 lbl_805614BC;
extern "C" s32 freeNewArrayBlock(s32);
extern "C" void fn_80128668(void);
extern "C" f32 getGameElapsedSeconds(void *);
extern "C" void fn_8001DAE8_2(void *, f32);
extern "C" s32 gZoneEffectColors[6];
struct S6_8013D18C { s32 v[6]; };
extern "C" void **operatorNew(s32, void *);
extern "C" f32 kHalfScalar;
extern "C" f32 kZeroScalar;
extern "C" f32 lbl_805614AC;
extern "C" f32 s_floatEpsilon[];
extern "C" u8 suddenDeathModeActive; /* sudden-death mode is active */
extern "C" char lbl_8032CA64[]; /* "sudden_death" object name */
extern "C" f32 getGameElapsedSeconds(void *);
extern "C" f32 getCurrentGameTime(void);
extern "C" s32 getGameFlowState(void);
extern "C" int strcmp(const char *, const char *);

extern "C" f32 lbl_80561584;

extern "C" u8 lbl_8032CAC0;
extern "C" s32 compareFloatsWithEpsilon_2(f32, f32);
extern "C" u8 *getDeitySlot(s32);
extern "C" f32 __fabsf(f32);
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* 28-byte zone/item-group state block: seven raw words copied by value
 * between a saved slot and the live state (getZoneState28Copy, e.g. +0x48 -> +0x64). */
struct ZoneState28 { s32 word[7]; };
typedef struct ZoneState28 S28_80142118;

struct TVec2 { f32 x; f32 y; };
struct HudTextStyle { u32 a, b, c, d; f32 size; u32 f, g, h; };
extern "C" void *getGameStateSub(void);
extern "C" void drawCountdownTimer(void);
extern "C" s32 isChallengeTaskActive(void);
extern "C" void getStatHandlerRank(void);
extern "C" s32 getStatTableValue(void);
extern "C" void formatTenthsTime(void *, s32, f32);
extern "C" f32 measureStyledTextWidth(void *, const char *);
extern "C" void hudDrawWidgetPair(void *, const char *, const char *, s32);
extern "C" f32 lbl_805614C0, lbl_805614D0, lbl_8056150C, k6Point75Seconds, lbl_805615AC;
class TPathDocument {
public:
    virtual void *find(const char *);
    virtual void *child(s32);
    virtual s32 has(const char *);
};
class TPathElement {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20();
    virtual void *attribute(const char *);
    virtual void *child(s32);
};
class TPathValue {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual f32 number(const char *, f32);
    virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12();
    virtual TVec2 vector(const char *);
};
extern "C" void *operatorNewArray(s32, const char *);
extern "C" void *constructNewArray(void *, void (*)(), void (*)(), s32, s32);
extern "C" int sprintf(char *, const char *, ...);
extern "C" char sConfigStr, sZoneArrTagStr, sZoneStr, sZoneBracketStr, sMStr, sFlagStr;
extern "C" f32 lbl_805614C4;

// Quaternion and Vec types for vector/quaternion math
typedef struct Vec { f32 x, y, z; } Vec;
typedef struct Quaternion { f32 x, y, z, w; } Quaternion;

// Forward declarations for vector/quaternion functions
extern "C" void PSVECCrossProduct(const Vec *, const Vec *, Vec *);
extern "C" void PSVECNormalize(const Vec* in, Vec* out);

extern "C" void invalidateIndex(s16 *);

extern "C" char sTanStr[4];
extern "C" char lbl_80559D58[7];
extern "C" char lbl_80559D60[7];

extern "C" void drawZoneHudPlayer(void *, int);
extern "C" s32 isArenaEventActive(void);
  extern "C" u8 *getRegisteredObject(s32);
  extern "C" u32 findLastPathNodeAtOrBefore(u8 *, f32);
  extern "C" void *mrModelGetInstanceGroupList(s32);
  extern "C" void MRModel_SubmitInstanceAt(s32, void *, s32, s32);
  
  // user virtuals start at vtable offset 0x8 (two destructor slots first)
class TObj4C {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16();
    virtual void v4C(); // 0x4C
    virtual void d18(); virtual void d19(); virtual void d20();
    virtual void d21(); virtual void d22(); virtual void d23();
    virtual s32 v68(); // 0x68
};

class TObj24 {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6();
    virtual u8 v24(); // 0x24
};

class TObj8 {
public:
    virtual void d0();
    virtual u8 *v8();
};

class TObj10 {
public:
    virtual u8 *v10(); // 0x8
};

class TObj18 {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5();
    virtual u8 *v18();
};

class TObjC {
public:
    virtual void d0();
    virtual s32 vC(s32); // 0xC
};

class TObj60 {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21();
    virtual s32 v60(s32);
};

class TObj20b {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5();
    virtual s32 v20();
};

class TObj20 {
public:
    virtual void d0(); virtual void d1(); virtual void d2();
    virtual void d3(); virtual void d4(); virtual void d5();
    virtual s32 v20(s32);
};

class TObjCPlus {
public:
    virtual void d0();
    virtual s32 vC(s32);
};

class TDispatchStringInt20 {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5();
    virtual s32 v20(const char *, s32);
};

class TDispatchStringFloat28 {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual f32 v28(const char *, f32);
};

extern "C" u8 zoneHudLayout[0x500];
extern "C" f32 lbl_805614E0;
extern "C" f32 lbl_805614E4;
extern "C" f32 lbl_805614E8;
extern "C" f32 lbl_805614EC;
extern "C" f32 lbl_805614F0;
extern "C" f32 lbl_805614F4;
extern "C" f32 lbl_805614F8;
extern "C" f64 lbl_805614D8;
extern "C" f32 getDifficultySettingFloat(const char *);
extern "C" void boundedSprintf(void *, s32, const char *, ...);
extern "C" void formatGroupedInt(void *, s32, s32);
extern "C" void formatTime(void *, s32, s32, f32);
extern "C" void initLocalizedMessage(void *, void *);
extern "C" void resolveLocalizedMessage(void *);
extern "C" int getGradeRank(s32);
extern "C" char *__AXGetStackHead(void);
extern "C" void startArtAnim(s32, s32);
extern "C" void pauseArtAnim(s32, s32);
extern "C" void resumeArtAnim(s32, s32);
extern "C" void advanceAnimPlayer(s32);
extern "C" unsigned int strlen(const char *);
extern "C" char lbl_80559D6C, lbl_80559D84;
extern "C" char lbl_80559D80[1];
extern "C" s8 lbl_8055E1C8;
extern "C" u32 cacheGeneration;
extern "C" u8 lbl_8042FB78[], lbl_8032CA74[];
extern "C" f32 sCurrentGameTime;
extern "C" void *destroyPathGroup(void *, s32);
extern "C" void pathNodeElementCtor(void);

extern "C" s32 getEntryInfoValue(s32);

/* Returns 1 while the game-flow state (getGameFlowState) is 2, i.e. active gameplay; 0 otherwise. */ extern "C" s32 isActiveGameplay(void) {
    /* 1 while the game-flow state reported by getGameFlowState is 2 (active gameplay). */
    return getGameFlowState() == 2;
}

#pragma dont_inline on
extern "C" f32 getCurrentGameTime(void) {
    /* Current game time in seconds played, advanced every frame. */
    return sCurrentGameTime;
}
/* Return 1 if the object's virtual name equals the given name, 0 otherwise. */
/* Return 1 if obj's virtual name (vtable slot 0x8) equals name, else 0. */ extern "C" s32 elementHasName(const char *name, TObj10 *obj) {
    return strcmp((const char *)obj->v10(), name) == 0;
}

#pragma dont_inline on
#pragma scheduling invalid_target
extern "C" void renderRectToTopLeft(void *arg0) {
    /* The 0x28-byte HUD render record: a kind, the screen position at +0x4/+0x8,
     * a corner-mapping mode, the size at +0x10/+0x14 and the four parameters the
     * corners are drawn with from +0x18.
     * Move the position back by half the size, i.e. from the record's
     * centre-anchored position to the top-left corner of the sprite. Declaration
     * order fixes the FPR allocation. */
    struct RenderRect {
        u32 kind;
        f32 x;
        f32 y;
        u32 mode;
        f32 sizeX;
        f32 sizeY;
        f32 p18;
        f32 p1C;
        f32 p20;
        f32 p24;
    };
    f32 sizeY;
    f32 half;
    f32 sizeX;
    RenderRect *rect = (RenderRect *)arg0;

    sizeX = rect->sizeX;
    half = kHalfScalar;
    sizeY = rect->sizeY;
    rect->x = rect->x - sizeX * half;
    rect->y = rect->y - sizeY * half;
}

extern "C" f32 lbl_805614A8;
extern "C" f32 lbl_805614B0;
extern "C" f32 PSQUATMultiply(void *, void *);
#pragma processor 750
/* Predicts whether the car (arg1's registered object) crosses the checkpoint
 * gate at entry+0x104 this frame: 0 = not crossed, 1 = crossed, 2 = through
 * the gate centre (only for centre-type gates, obj+0x1E). */
extern "C" s32 testCheckpointCrossing(void *arg0, s32 arg1) {
char *__repair_addr;

    struct Vec2 { f32 x, y; };
    Vec center;
    Vec pPos;
    Vec pPos2;
    Vec mid;
    Vec2 pt0;
    Vec2 pt1;
    Vec2 end0;
    Vec2 end1;
    Vec2 dir;
    Vec2 perp;
    Vec2 v0;
    Vec2 v1;
    Vec2 w0;
    Vec2 w1;
    Vec2 vel;
    Vec2 d0;
    Vec2 d1;
    u8 *obj = *(u8 **)((u8 *)arg0 + 0x104);
    s32 res = 0;
    u8 *p = getRegisteredObject(arg1);
    f32 t = *(f32 *)(p + 0x5bc);
__repair_addr = (char *)(p + 0x94);


    pPos.x = *(f32 *)(__repair_addr) + *(f32 *)(p + 0x54) * t;
    pPos.z = *(f32 *)(p + 0x9c) + *(f32 *)(p + 0x5c) * t;
    pPos.y = *(f32 *)(p + 0x98) + *(f32 *)(p + 0x58) * t;

    pt0.x = pPos.x;
    pt0.y = pPos.z;

    end0.x = *(f32 *)(obj + 0x0);
    end0.y = *(f32 *)(obj + 0x8);

    end1.x = *(f32 *)(obj + 0xc);
    end1.y = *(f32 *)(obj + 0x14);

    d0.x = end0.x - pt0.x;
    d0.y = end0.y - pt0.y;

    d1.x = end1.x - pt0.x;
    d1.y = end1.y - pt0.y;

    vel.x = *(f32 *)(p + 0x118);
    vel.y = *(f32 *)(p + 0x120);

    pt1.x = pt0.x + vel.x * lbl_805614A0;
    pt1.y = pt0.y + vel.y * lbl_805614A0;

    dir.x = end0.x - end1.x;
    dir.y = end0.y - end1.y;

    bool closerTo0 = (d0.x * d0.x + d0.y * d0.y) < (d1.x * d1.x + d1.y * d1.y);
    f32 ext0 = closerTo0 ? (kHalfScalar * *(f32 *)((u8 *)arg0 + 0x128)) : kZeroScalar;
    f32 ext1 = !closerTo0 ? (kHalfScalar * *(f32 *)((u8 *)arg0 + 0x128)) : kZeroScalar;

    f32 len = (f32)((f64 (*)(f64))mslSqrt)(dir.y * dir.y + dir.x * dir.x);
    f32 minLen = (lbl_805614A8 > len) ? lbl_805614A8 : len;

    f32 invLen = lbl_805614AC / minLen;
    dir.x *= invLen;
    dir.y *= invLen;

    f32 off0 = lbl_805614B0 + ext0;
    end0.x += dir.x * off0;
    end0.y += dir.y * off0;

    f32 off1 = -(lbl_805614B0 + ext1);
    end1.x += dir.x * off1;
    end1.y += dir.y * off1;

    *(f64 *)&perp = *(f64 *)&dir;
    f32 px = perp.y;
    f32 py = -perp.x;
    perp.x = px;
    perp.y = py;

    v0.x = pt0.x - end0.x;
    v0.y = pt0.y - end0.y;

    v1.x = pt1.x - end0.x;
    v1.y = pt1.y - end0.y;

    f32 dot1 = perp.x * v1.x + perp.y * v1.y;
    f32 dot0 = perp.x * v0.x + perp.y * v0.y;

    if (dot0 * dot1 <= kZeroScalar) {
        f32 nx = py;
        f32 ny = -px;
        res = 1;
        if ((nx * v0.x + ny * v0.y) > kZeroScalar || (nx * v1.x + ny * v1.y) > kZeroScalar) {
            w0.x = pt0.x - end1.x;
            w0.y = pt0.y - end1.y;

            w1.x = pt1.x - end1.x;
            w1.y = pt1.y - end1.y;

            if ((w0.y * perp.x + (-w0.x) * perp.y) > kZeroScalar || (w1.y * perp.x + (-w1.x) * perp.y) > kZeroScalar) {
                res = 2;
            }
        }
    }

    if (res == 2 && *(u8 *)(obj + 0x1e) != 0) {
        f32 p1, p0;
        p1 = *(f32 *)(obj + 0x14);
        p0 = *(f32 *)(obj + 0x8);
        center.z = p0 + kHalfScalar * (p1 - p0);
        p1 = *(f32 *)(obj + 0x10);
        p0 = *(f32 *)(obj + 0x4);
        center.y = p0 + kHalfScalar * (p1 - p0);
        p1 = *(f32 *)(obj + 0xc);
        p0 = *(f32 *)(obj + 0x0);
        center.x = p0 + kHalfScalar * (p1 - p0);

        f32 dist = PSQUATMultiply(obj, obj + 0xc);
        f32 halfDist = dist * kHalfScalar;

        mid.y = *(f32 *)(obj + 0x20);
        mid.x = center.x;
        mid.z = center.z;

        f32 t2 = *(f32 *)(p + 0x5bc);
        pPos2.x = *(f32 *)(p + 0x94) + *(f32 *)(p + 0x54) * t2;
        pPos2.y = *(f32 *)(p + 0x98) + *(f32 *)(p + 0x58) * t2;
        pPos2.z = *(f32 *)(p + 0x9c) + *(f32 *)(p + 0x5c) * t2;

        if (PSVECSquareDistance(&pPos2, &mid) > halfDist * halfDist) {
            res = 1;
        }
    }

    return res;
}
extern "C" f32 kTorchCameraRadiusSq;
extern "C" f32 kTorchPlaneBias;
extern "C" f32 PSVECDotProduct(const f32 *, const f32 *);
/* True when a torch prop's segment (two 3-float endpoints) is within 525 units of the camera eye and in front of its view plane; the midpoint is tested first, then the segment's far endpoint, and *outDistSq gets the squared eye distance. cameraMatrix holds the view direction at +0x18 and the eye at +0x24. */ extern "C" s32 isTorchInCameraRange(const f32 *torch, const f32 *cameraMatrix, f32 *outDistSq) {
    f32 distSq;
    f32 mid[3];
    f32 rel[3];
    s32 hit;
    f32 vx;
    f32 vy;
    f32 p0;
    f32 vz;
    f32 p1;
    p1 = torch[5];
    p0 = torch[2];
    vx = p0 + (p1 - p0) * 0.5f;
    p1 = torch[4];
    p0 = torch[1];
    vy = p0 + (p1 - p0) * 0.5f;
    
    p1 = torch[3];
    vz = (torch[0]) + (p1 - (torch[0])) * 0.5f;
    mid[1] = vy;
    mid[0] = vz;
    mid[2] = vx;
    rel[0] = mid[0] - cameraMatrix[9];
    rel[1] = mid[1] - cameraMatrix[10];
    rel[2] = mid[2] - cameraMatrix[11];
    distSq = PSVECDotProduct(rel, rel);
    hit = 0;
    if (distSq < kTorchCameraRadiusSq) {
        hit = PSVECDotProduct(rel, cameraMatrix + 6) > kTorchPlaneBias;
        if (!hit) {
            rel[0] = torch[3] - cameraMatrix[9];
            rel[1] = torch[4] - cameraMatrix[10];
            rel[2] = torch[5] - cameraMatrix[11];
            hit = PSVECDotProduct(rel, cameraMatrix + 6) > kTorchPlaneBias;
        }
        if (hit && outDistSq != 0) *outDistSq = distSq;
    }
    return hit;
}

/* Find the last PathNode of this PathGroup (0x24-byte nodes) whose +0x18 key is <= key;
   if every key is greater, the last node is returned. */
extern "C" u32 findLastPathNodeAtOrBefore(u8 *group, f32 key) {
    #define itemCount (*(s32 *)group)
    #define nodeBase  (*(u8 **)(group + 4))

    s32 i = 0;
    s32 count = itemCount;
    u8 *items = nodeBase;
    u8 *result = items + count * 0x24 - 0x24;
    while (count > 0) {
        u8 *item = items + i;
        if (*(f32 *)(item + 0x18) > key) return (u32)result;
        result = item;
        i += 0x24;
        count--;
    }
    return (u32)result;

    #undef itemCount
    #undef nodeBase
}

/* Return the effect color for a zone index: gZoneEffectColors[zoneIndex % 6]. */ extern "C" u32 getZoneEffectColor(u32 zoneIndex) {
    /* Return one of six constant values selected by the given index (modulo 6). */
    u32 index = zoneIndex % 6;
    s32 values[6];
    s32 *src = gZoneEffectColors;
    values[0] = *src++;
    values[1] = *src++;
    values[2] = *src++;
    values[3] = *src++;
    values[4] = *src++;
    values[5] = *src;
    return values[index];
}

/* Look up entry info through the accessor returned by getDeitySlot and return
 * its 32-bit field at +0x10. */
/* Read the 32-bit entry-info field at +0x10 of the current entry; the parameter is unused (the accessor is fetched through the getDeitySlot trampoline). */ extern "C" s32 getEntryInfoValue(s32 unusedIndex) {
    struct TEntryInfoAccessor {
        virtual void d0();
        virtual void d1();
        virtual u8 *getInfo();
    };
    TEntryInfoAccessor *accessor = (TEntryInfoAccessor *)((void *(*)(void))getDeitySlot)();
    u8 *entryInfo = accessor->getInfo();
    return *(s32 *)(entryInfo + 0x10);
}

/* qsort-style three-way float compare: 0 when |a-b| is within the zero epsilon, else the sign of a-b (+1.0f/-1.0f from the shared .sdata2 constants). */ extern "C" s32 compareFloatsWithEpsilon_2(f32 a, f32 b) {
    /* Compare a and b: return 0 if nearly equal (within epsilon), 1 if a > b, -1 if a < b. */
    f32 diff;
    f32 magnitude;
    f32 signValue;

    diff = a - b;
    magnitude = (f32)__fabs((f64)diff);
    if (magnitude <= s_floatEpsilon[0]) {
        return 0;
    }
    if (diff > kZeroScalar) {
        signValue = lbl_805614AC;
    } else {
        signValue = lbl_805614BC;
    }
    return (s32)signValue;
}

/* qsort-style comparator: order two entries by the float score at offset 0x18 of each. */
/* qsort comparator: three-way compare of the float weight at offset 0x18 of each record. */ extern "C" void compareRecordsByWeight(void *lhs, void *rhs) {
    compareFloatsWithEpsilon_2(*(f32 *)((u8 *)lhs + 0x18), *(f32 *)((u8 *)rhs + 0x18));
}

extern "C" u8 lbl_8032CAC0_vt[48];
extern "C" void **operatorNew(s32, void *);
extern "C" char sZstmClassName[5];
#pragma dont_inline on
#pragma scheduling invalid_target
/* Allocate the 4-byte "zstm" class slot and install its vtable (static initializer helper). */ extern "C" void constructZstmClass(void) {
#define RegisterClassSlot operatorNew
#define ZstmTag sZstmClassName
#define ZstmVtable lbl_8032CAC0_vt
    /* Register the "zstm" class: look up its 4-byte slot in the class
       registry and install its vtable there. */
    void **classSlot = RegisterClassSlot(4, (void *)ZstmTag);
    if (classSlot != 0) {
        *classSlot = (void *)ZstmVtable;
    }
#undef RegisterClassSlot
#undef ZstmTag
#undef ZstmVtable
}

#pragma dont_inline off
#pragma use_lmw_stmw off
extern "C" void *fn_8013D2C4(void *arg0, void *arg1) {
    struct V18 { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual s32 v18(const char *, const char *); };
    struct V30 {
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual s32 v30(const char *, s32);
    };
    struct V08_10 {
        virtual void *v08(const char *);
        virtual void d1();
        virtual s32 v10(const char *);
    };
    u8 *src = (u8 *)arg1;
    u8 *self = (u8 *)arg0;
    ZoneMaster *obj = (ZoneMaster *)arg0;
    const char *base = (const char *)zoneHudLayout;
    f32 fc0 = lbl_805614C0;
    obj->vt = lbl_8032CAF0;
    obj->sa.init();
    obj->t6C.init(fc0);
    obj->t74.init(lbl_805614C0);
    obj->t7C.init(lbl_805614AC);
    obj->t84.init(lbl_805614AC);
    obj->t8C.init(lbl_805614C4);
    obj->rb.init();
    obj->sub.init();
    obj->zoneTex.init();
    void *w0 = createSaveObject(base + 0x0);
    obj->w54 = w0;
    obj->sa.push(w0);
    void *w1 = createSaveObject(base + 0xC);
    obj->w58 = w1;
    obj->sa.push(w1);
    void *w2 = createSaveObject(base + 0x1C);
    obj->w5C = w2;
    obj->sa.push(w2);
    obj->a0 = RegisterTextureByName(base + 0x2C, 0);
    obj->a4 = RegisterTextureByName(base + 0x38, 0);
    obj->a8 = RegisterTextureByName(base + 0x48, 0);
    obj->ac = RegisterTextureByName(base + 0x58, 0);
    obj->b0 = RegisterTextureByName(base + 0x68, 0);
    s32 n = *(s32 *)(src + 0x3E0);
    lbl_8055E1C0 = (s32)self;
    *(s32 *)(self + 0xBC) = n;
    *(void **)(self + 0xB8) = constructNewArray(operatorNewArray(n * 0x12C + 0x10, base + 0x78), (void (*)())initItemRecordDefaults, 0, 0x12C, n);
    *(s32 *)(self + 0x130) = 0;
    for (s32 off = 0, i = 0; i < *(s32 *)(self + 0xBC); src += 0x78, off += 0x12C, i++) {
        *(bool *)((u8 *)(*(void **)(self + 0xB8)) + off + 0x118) = (*(s32 *)(src + 0x20) == 0x50);
        if (((u8 *)(*(void **)(self + 0xB8)) + off)[0x118] != 0) {
            *(s32 *)(self + 0x130) += 1;
        }
    }
    *(s32 *)(self + 0x60) = 0;
    u8 *mgr = getContestSlotEntry(*getRaceStateBlock());
    if (((V30 *)*(void **)(mgr + 0x20))->v30(base + 0x88, 1) != 0) {
        *(s32 *)(self + 0x60) = createZoneEffectsManager();
    }
    mgr = getContestSlotEntry(*getRaceStateBlock());
    s32 res18 = ((V18 *)*(void **)(mgr + 0x20))->v18(base + 0x98, &lbl_80559D20);
    s32 studio = AXGetStudio();
    char buf[256];
    boundedSprintf(buf, 0x100, base + 0xA4, studio, res18);
    void *docA = getQuietValueFile(buf);
    void *docB = getQuietValueFile(base + 0xB0);
    if (docA != 0) {
        void *attr = 0;
        if (docB != 0 && ((V08_10 *)docB)->v10(&sConfigStr) != 0) {
            attr = ((V08_10 *)docB)->v08(&sConfigStr);
        }
        initTimeBonusParams(gTimeBonusParams, attr);
        void **p64 = operatorNew(8, (void *)(base + 0xC0));
        if (p64 != 0) {
            p64 = (void **)loadPathGroups(p64, (TPathDocument *)docA);
        }
        *(void ***)(self + 0x64) = p64;
        if (docB != 0) {
            releaseValueFile(docB);
        }
        releaseValueFile(docA);
    } else {
        Abend_Panic(base + 0xCC, buf);
        *(s32 *)(self + 0x64) = 0;
    }
    addFloatSliderRow(base + 0xE8, gTimeBonusParams + 0x24, kHalfScalar, lbl_805614C8, lbl_805614CC);
    addFloatSliderRow(base + 0xFC, gTimeBonusParams + 0x20, lbl_805614CC, lbl_805614C4, lbl_805614CC);
    addFloatSliderRow(base + 0x110, gTimeBonusParams + 0x1C, lbl_805614CC, lbl_805614D0, lbl_805614CC);
    addFloatSliderRow(base + 0x120, gTimeBonusParams + 0x18, lbl_805614C4, lbl_805614D4, lbl_805614C4);
    *(f32 *)(self + 0x268) = lbl_805614AC;
    ((void (*)(s32, const char *, void *))LoadFloatOption)(4, base + 0x12C, self + 0x268);
    const char *s1 = base + 0x13C;
    s32 r1 = createSoundObject((void *)s1, 1);
    *(s32 *)(self + 0x270) = r1;
    if (r1 == 0) {
        Abend_Panic(base + 0x148, s1);
    }
    const char *s2 = base + 0x15C;
    s32 r2 = createSoundObject((void *)s2, 1);
    *(s32 *)(self + 0x278) = r2;
    if (r2 == 0) {
        Abend_Panic(base + 0x148, s2);
    }
    const char *s3 = base + 0x168;
    s32 r3 = createSoundObject((void *)s3, 1);
    *(s32 *)(self + 0x27C) = r3;
    if (r3 == 0) {
        Abend_Panic(base + 0x148, s3);
    }
    const char *s4 = base + 0x178;
    s32 r4 = createSoundObject((void *)s4, 1);
    *(s32 *)(self + 0x274) = r4;
    if (r4 == 0) {
        Abend_Panic(base + 0x148, s4);
    }
    *(s32 *)(self + 0x288) = -1;
    self[0x26C] = 0;
    *(void **)(self + 0xB4) = mrModelCreateFromPath(base + 0x184, 0, 0);
    *(s32 *)(self + 0x254) = createSoundObject((void *)(base + 0x194), 1);
    self[0x258] = 0;
    return self;
}

extern "C" u8 lbl_8032CAF0[];
extern "C" u8 lbl_8032CBB8[];
extern "C" u8 lbl_8032CC04[];
extern "C" f32 lbl_805614C0;
extern "C" f32 lbl_805614C4;
extern "C" f32 lbl_805614C8;
extern "C" f32 lbl_805614CC;
extern "C" f32 lbl_805614D0;
extern "C" f32 lbl_805614D4;
extern "C" void *fn_8007DF60(void *);
extern "C" void fn_8001DA84(void *);
extern "C" s32 createSoundObject(void *, s32);
extern "C" void *loadZoneEffectTextures(void *);
extern "C" void fn_80141748(void *);
extern "C" void fn_80141890(void *, void *, const char *, const char *, const char *, s32);
extern "C" void *RegisterTextureByName(const char *, s32);
extern "C" void *fn_802AE340(s32);
extern "C" s32 fn_802ADBA8(void *, const char *, void *, void *);
extern "C" void *fn_802AE0A4(s32, const char *);
extern "C" void *fn_801686B0(void *, const char *, f32, f32);
extern "C" void fn_80168734(void *, f32, f32, f32, f32);
extern "C" void *fn_80178A9C(void);
extern "C" void *fn_80178AA4(void);

/* Deleting destructor of an object whose destructor body is empty: free the
 * storage through operator delete when the hidden delete flag is positive (a
 * plain destructor call passes 0), then return the object pointer. */
extern "C" s32 deleteTrivialObjectIfDeleting(s32 self, s32 deleteFlag) {
    if (self != 0 && deleteFlag > 0) fn_80128668();
    return self;
}

extern "C" s32 countChildrenNamed(TObjC *, const char *);
extern "C" s32 countEntriesNamed(TObj60 *, const char *);
extern "C" void projectNodeOntoNeighborLine(void *, void *, void *);
extern "C" void fn_8013E054(void *, void *, f32);
extern "C" void scalePathNode(void *, f32);
extern "C" void copyPathNode(void *, void *);
extern "C" f32 vectorLength2D(void *);
#pragma push
#pragma dont_inline off
static inline void initPathGroup(PathGroup *group, TPathElement *element, PathGroup *previous, const char *base) {
    if (previous) {
        int count = previous->count;
        group->count = count;
        group->nodes = (PathNode *)constructNewArray(
            operatorNewArray(count * 0x24 + 0x10, &sZoneArrTagStr),
            pathNodeElementCtor,
            0,
            0x24,
            count
        );
        TPathValue *attr = (TPathValue *)element->attribute(&sZoneStr);
        TVec2 tangent = attr->vector(sTanStr);
        float scale = (2.0f * vectorLength2D(&tangent)) * getDifficultySettingFloat(base + 0x1c0);
        for (int i = 0; i < group->count; i++) {
            copyPathNode(&group->nodes[i], &previous->nodes[i]);
            scalePathNode(&group->nodes[i], scale);
        }
    } else {
        int count = countEntriesNamed((TObj60 *)element, &sZoneStr);
        group->count = count;
        group->nodes = (PathNode *)constructNewArray(
            operatorNewArray(count * 0x24 + 0x10, &sZoneBracketStr),
            pathNodeElementCtor,
            0,
            0x24,
            count
        );
        TPathValue *attr = (TPathValue *)element->attribute(&sConfigStr);
        float scale = getDifficultySettingFloat(base + 0x1c0) * attr->number(base + 0x1d0, lbl_805614AC);
        int j = 0;
        int used = 0;
        while (element->child(j) != 0) {
            TPathElement *node = (TPathElement *)element->child(j);
            if (elementHasName(&sZoneStr, (TObj10 *)node)) {
                fn_8013E054(&group->nodes[used], node, scale);
                used++;
            }
            j++;
        }
    }
    for (int j = 0; j < group->count; j++) {
        PathNode *node = &group->nodes[j];
        if (node->data[0x1e]) {
            PathNode *before = 0;
            for (int k = 1; k < group->count; k++) {
                before = &group->nodes[(group->count + (j - k)) % group->count];
                if (!before->data[0x1e]) break;
            }
            PathNode *after = 0;
            for (int k = 1; k < group->count; k++) {
                int d = group->count + k;
                after = &group->nodes[(j + d) % group->count];
                if (!after->data[0x1e]) break;
            }
            projectNodeOntoNeighborLine(node, before, after);
        }
    }
    group->cfg.timeScale = getDifficultySettingFloat(base + 0x1e0);
    group->cfg.mode = 1;
    group->cfg.flag = 10;
}
static inline void loadPathGroupSettings(PathGroup *group, TDispatchStringInt20 *settings, int lapId, const char *base) {
    if (settings) {
        group->cfg.mode = settings->v20(&sMStr, lapId);
        group->cfg.flag = settings->v20(&sFlagStr, 10);
    } else {
        group->cfg.mode = lapId;
        group->cfg.flag = 10;
    }
    group->cfg.flag = (s32)((f32)group->cfg.flag * getDifficultySettingFloat(base + 0x200));
}
static inline void allocPathData(PathData *data, int n, const char *tag) {
    data->count = n;
    data->groups = (PathGroup *)constructNewArray(
        operatorNewArray(n * 0x14 + 0x10, tag),
        0,
        (void (*)())destroyPathGroup,
        0x14,
        n
    );
}
#pragma pop
/* Builds the zone's path groups from a parsed zone document: allocates the PathData
 * group array sized by the document's "ZoneLevel" element count, initializes each
 * group from its element (reusing the previous group's nodes when present) and
 * applies the group's "scoring_level%d" settings when the document defines them.
 * Returns the PathData it filled in. */
#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline off
extern "C" void *loadPathGroups(void *out, TPathDocument *document) {
    PathData *data = (PathData *)out;
    allocPathData(
        data,
        countChildrenNamed((TObjC *)document, (const char *)zoneHudLayout + 0x1a8), /* "ZoneLevel" */
        (const char *)zoneHudLayout + 0x1b4 /* "ZoneLevel[]" */
    );
    const char *base = (const char *)zoneHudLayout; /* shared zone string block */
    int index = 0;
    int groupIndex = 0;
    while (document->child(index) != 0) {
        TPathElement *element = (TPathElement *)document->child(index);
        if (elementHasName(base + 0x1a8, (TObj10 *)element)) { /* "ZoneLevel" */
            PathGroup *previous = groupIndex > 0 ? data->groups : 0;
            initPathGroup(&data->groups[groupIndex], element, previous, base);
            char name[32];
            sprintf(name, base + 0x1f0, groupIndex + 1); /* "scoring_level%d" */
            if (document->has(name)) {
                loadPathGroupSettings(&data->groups[groupIndex], (TDispatchStringInt20 *)document->find(name), groupIndex + 1, base);
            } else {
                loadPathGroupSettings(&data->groups[groupIndex], 0, groupIndex + 1, base);
            }
            groupIndex++;
        }
        index++;
    }
    return out;
}
#pragma pop

#pragma dont_inline off

#pragma dont_inline on
// Count elements in the collection whose name matches, as tested by elementHasName.
/* Counts the children of a collection whose virtual name equals `name` (case-sensitive strcmp via elementHasName). */ extern "C" s32 countChildrenNamed(TObjC *collection, const char *name) {
    s32 count = 0;
    s32 index = 0;

    while (collection->vC(index) != 0) {
        if (elementHasName(name, (TObj10 *)collection->vC(index))) {
            count++;
        }
        index++;
    }
    return count;
}

#pragma dont_inline on
/* Count how many elements in the container have the given name (compared via elementHasName). */
/* Counts the elements of a container whose virtual name equals `name` (case-sensitive strcmp via elementHasName). */ extern "C" s32 countEntriesNamed(TObj60 *container, const char *name) {
    s32 count = 0;
    s32 index = 0;

    while (container->v60(index) != 0) {
        if (elementHasName(name, (TObj10 *)container->v60(index))) {
            count++;
        }
        index++;
    }
    return count;
}
#pragma dont_inline off

#pragma push
#pragma processor 750
/* Projects both XZ positions of a flagged path node onto the line through its nearest unflagged before/after neighbors, flattening Y to 0. */ extern "C" void projectNodeOntoNeighborLine(void *node, void *before, void *after) {
    f32 *from = (f32 *)before;
    f32 *to = (f32 *)after;
    f32 *out = (f32 *)node;
    f32 s[2], e[2], d[2], c[2], o[2];
    u32 i = 0;
    f32 flatY = 0.0f;
    f32 one = 1.0f;
    f32 temp;
    do {
        s[0] = from[0];
        s[1] = from[2];
        e[0] = to[0];
        e[1] = to[2];
        { __typeof__(e[0]) t0 = e[0], t1 = s[0]; d[0] = t0 - t1; }
        d[1] = e[1] - s[1];
        f32 length = (f32)mslSqrt(d[0] * d[0] + d[1] * d[1]);
        i++;
        f32 scale = one / length;
        d[0] *= scale;
        d[1] *= scale;
        c[0] = out[0];
        o[0] = c[0] - s[0];
        c[1] = out[2];
        o[1] = c[1] - s[1];
        from += 3;
        to += 3;
        f32 p = d[0] * o[0] + d[1] * o[1];
        c[0] = s[0] + d[0] * p;
        c[1] = s[1] + d[1] * p;
        out[0] = c[0];
        out[1] = flatY;
        out[2] = c[1];
        out += 3;
    } while (i < 2);
}
#pragma pop
static inline TVec2 TVec2MulAdd8013E054(const TVec2 &base, const TVec2 &dir, f32 s) {
    TVec2 r;
    r.x = base.x + dir.x * s;
    r.y = base.y + dir.y * s;
    return r;
}
class TObjFn8013E054 {
public:
    virtual void d0(); virtual u8 vC(const char *); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6();
    virtual f32 v24(const char *);
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12();
    virtual TVec2 v3C(const char *);
};
#pragma push
#pragma processor 750
extern "C" void fn_8013E054(void *outPtr, void *objPtr, f32 angle) {
    u8 *out = (u8 *)outPtr;
    TObjFn8013E054 *obj = (TObjFn8013E054 *)objPtr;
    TVec2 center = obj->v3C(lbl_80559D58);
    TVec2 tanv = obj->v3C(sTanStr);
    f32 tmp = tanv.x;
    tanv.x = tanv.y;
    tanv.y = -tmp;

    TVec2 p;
    p.x = center.x + tanv.x * angle;
    p.y = center.y + tanv.y * angle;
    *(f32 *)(out + 0x0C) = p.x;
    *(f32 *)(out + 0x10) = kZeroScalar;
    *(f32 *)(out + 0x14) = p.y;

    p.x = center.x + tanv.x * -angle;
    p.y = center.y + tanv.y * -angle;
    *(f32 *)(out + 0x00) = p.x;
    *(f32 *)(out + 0x04) = kZeroScalar;
    *(f32 *)(out + 0x08) = p.y;

    invalidateIndex((s16 *)(out + 0x1C));
    u8 flag = obj->vC(lbl_80559D60);
    *(u8 *)(out + 0x1E) = flag;
    if (flag) {
        *(f32 *)(out + 0x20) = obj->v24(lbl_80559D60);
    }
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
// Overload: used by scalePathNode for f32 return, fn_80140B98 uses the void version
extern "C" f32 PSQUATMultiply(void *, void *);
extern "C" void PSQUATMultiply_v(const Quaternion* a, const Quaternion* b, Quaternion* prod);

// Wrapper that matches the 2-arg call signature used in fn_80140B98 and scalePathNode
static inline f32 PSQUATMultiply_f32(void *a, void *b) {
    return PSQUATMultiply(a, b);
}
extern "C" f32 kHalfScalar, kZeroScalar;
#pragma push
#pragma processor 750
/* Rescale a path node's two edge points about their midpoint by `scale` (normalized by PSQUATMultiply), swapping the endpoints. */ extern "C" void scalePathNode(void *node, float scale)
{
  int s[9];
  float *p = (float *) node;
  p[4] = 0.0f;
  p[1] = 0.0f;
  float t = scale / PSQUATMultiply(node, ((char *) node) + 0xC);
  float p0y, p0z, p0x, p1x, p1y, p1z;
  p1z = p[5];
  p0z = p[2];
  p1y = p[4];
  p0y = p[1];
  p1x = p[3];
  p0x = p[0];
  float midz = p0z + (kHalfScalar * (p1z - p0z));
  float midy = p0y + (kHalfScalar * (p1y - p0y));
  float midx = p0x + (kHalfScalar * (p1x - p0x));
  *((float *) (&s[8])) = midz;
  *((float *) (&s[6])) = midx;
  *((float *) (&s[7])) = midy;
  float az = midz + (t * (p0z - midz));
  float ay = midy + (t * (p0y - midy));
  float ax = midx + (t * (p0x - midx));
  float bz = midz + (t * (p1z - midz));
  float by = midy + (t * (p1y - midy));
  float bx = midx + (t * (p1x - midx));
  *((float *) (&s[5])) = az;
  *((float *) (&s[3])) = ax;
  *((float *) (&s[4])) = ay;
  *((float *) (&s[0])) = bx;
  *((float *) (&s[1])) = by;
  *((float *) (&s[2])) = bz;
  p[2] = az;
  p[0] = ax;
  p[1] = ay;
  p[3] = bx;
  p[4] = by;
  p[5] = bz;
}
#pragma pop

/* Copies one path node over another: the six words of its two edge points, the float at
   0x18, the short at 0x1C, the flag byte at 0x1E and the value at 0x20. loadPathGroups
   starts a new path group by copying the previous group's nodes and then scaling the
   copies with scalePathNode. */
/* Copies one path node over another: edge points, field_18, the short, the flag byte and the value. */ extern "C" void copyPathNode(void *destPtr, void *srcPtr) {
    /* A path node as fn_8013E054 builds it: the two 3D points of the road's edges at
       this node (their y is the constant at kZeroScalar), a short written through
       invalidateIndex, a flag byte read off the node's source element and, when that flag
       is set, the element's value. */
    struct Node {
        u32 edge[6]; /* 0x00 two x/y/z points, kept as words so they copy untouched */
        f32 field_18;
        s16 field_1C;
        u8 flag;     /* 0x1E */
        char pad;
        f32 value;   /* 0x20 */
    };
    volatile Node *src = (volatile Node *)srcPtr;
    Node *dest = (Node *)destPtr;
    u32 word5, word4, word3, word2, word1, word0;
    f32 value, field18;
    s16 half;
    u8 flag;

    word0 = src->edge[0];
    word1 = src->edge[1];
    word2 = src->edge[2];
    word3 = src->edge[3];
    word4 = src->edge[4];
    word5 = src->edge[5];
    field18 = src->field_18;
    half = src->field_1C;
    flag = src->flag;
    value = src->value;

    dest->edge[0] = word0;
    dest->edge[1] = word1;
    dest->edge[2] = word2;
    dest->edge[3] = word3;
    dest->edge[4] = word4;
    dest->edge[5] = word5;
    dest->field_18 = field18;
    dest->field_1C = half;
    dest->flag = flag;
    dest->value = value;
}

#pragma dont_inline off
extern "C" f64 mslSqrt(f32);
#pragma scheduling on
/* Return the length of the 2D vector {x, y} at vec (sqrt of x*x + y*y). */ extern "C" f32 vectorLength2D(void * __restrict vec) {
    /* Return the length of the 2D vector {x, y} at vec (sqrt of x*x + y*y). */
    const f32 *v = (const f32 *)vec;
    f32 y = v[1];
    f32 x = v[0];
    return (f32)mslSqrt(x * x + y * y);
}
/* Element-constructor callback for the 0x24-byte PathNode arrays of a path group:
 * loadPathGroups hands it to the runtime array constructor constructNewArray, which calls
 * it as ctor(node, 1) for every node it lays out.  A PathNode is plain data that
 * fn_8013E054/copyPathNode fill in afterwards, so there is nothing to initialize. */
/* Empty element constructor for PathNode arrays: constructNewArray calls it per node, but PathNode is plain data filled in afterwards. */ extern "C" void pathNodeElementCtor(void) {

}

/* Destroying destructor of one PathGroup: free its node array (allocated 0x10 bytes into the MSL heap block) and, when deleteFlag > 0, the group itself (fn_80128668 is operator delete). */ extern "C" void *destroyPathGroup(void *group, s32 deleteFlag) {
    /* Destroying destructor for a path/group object: free its owned buffer at +4
     * (allocated with a 0x10-byte header) and optionally delete the object. */
    void *nodeArray;
    if (group != 0) {
        nodeArray = *(void **)((u8 *)group + 4);
        if (nodeArray != 0) {
            freeNewArrayBlock((s32)nodeArray - 0x10);
        }
        *(void **)((u8 *)group + 4) = 0;
        if (deleteFlag > 0) {
            ((void (*)(void *))fn_80128668)(group);
        }
    }
    return group;
}

/* The game's one global time-bonus / race-rule block (the .bss block
 * gTimeBonusParams, 0x3C bytes).  initTimeBonusParams fills it from the zone's attribute
 * set; the HUD, the path-following code and the scoring code read it back.
 * The four fields the debug menu exposes carry the names at
 * zoneHudLayout+0xE8 ("Time-Bonus Freeze"), +0xFC ("Time-Bonus Fadeout"),
 * +0x110 ("Time-Bonus X") and +0x120 ("Start Time").  Each comment gives the
 * attribute key (an offset into the zoneHudLayout string block) and the value
 * used when the key or the whole attribute set is missing. */
struct TimeBonusParams {
    f32 f00;          /* key +0x230, default 0.95 */
    s32 nodeCount;    /* key +0x220, default 10; last checkpoint of the path */
    f32 f08;          /* key +0x248, default 0.4; span of a HUD colour ramp */
    s32 i0C;          /* key +0x210, default 25; period of a modulo test */
    f32 f10;          /* key +0x258, default 5.0 */
    s32 groupCount;   /* key +0x270, default 10; number of path groups */
    f32 startTime;    /* key +0x280, default 40.0; "Start Time" */
    f32 bonusX;       /* key +0x290, default 1.0; "Time-Bonus X" */
    f32 bonusFadeout; /* key +0x2B0, default 1.0; "Time-Bonus Fadeout" */
    f32 bonusFreeze;  /* key +0x29C, default 2.22; "Time-Bonus Freeze" */
    f32 f28;          /* key +0x2C0, default 0.7 */
    s32 bonusTime;    /* key +0x2E8, default 100000, scaled by the +0x200 factor */
    f32 f30;          /* key +0x2D4, default 5.0 */
    f32 f34;          /* value of key +0x310 in the global numeric table */
    f32 f38;          /* key +0x300, default 1.0 */
};

/* The one global instance of that block, filled by initTimeBonusParams. */
#define gTimeBonus (*(TimeBonusParams *)gTimeBonusParams)

#pragma scheduling invalid_target
// Fill the game's one TimeBonusParams block from the zone's attribute set
// (the "zoneconf.val" document the caller opened): every field is looked up
// by name with the default used when the key - or the whole set - is absent,
// then the two table-only values are read through getDifficultySettingFloat and the time
// bonus is scaled by the table's global factor.
/* Fill the global TimeBonusParams block from the zone's attribute set, using documented defaults for missing keys, then read two values from the global numeric table and scale the checkpoint bonus by its factor. */ extern "C" void initTimeBonusParams(void *params, void *attrs) {
    TimeBonusParams *p = (TimeBonusParams *)params;
    const char *keys = (const char *)zoneHudLayout;
    s32 intValue;
    f32 floatValue;
    f32 scale;

    if (attrs) intValue = ((TDispatchStringInt20 *)attrs)->v20(keys + 0x210, 0x19);
    else intValue = 0x19;
    p->i0C = intValue;

    /* path nodes left to the finish */
    if (attrs) intValue = ((TDispatchStringInt20 *)attrs)->v20(keys + 0x220, 0xA);
    else intValue = 0xA;
    p->nodeCount = intValue;

    if (attrs) floatValue = ((TDispatchStringFloat28 *)attrs)->v28(keys + 0x230, lbl_805614E0);
    else floatValue = lbl_805614E0;
    p->f00 = floatValue;

    if (attrs) floatValue = ((TDispatchStringFloat28 *)attrs)->v28(keys + 0x248, lbl_805614E4);
    else floatValue = lbl_805614E4;
    p->f08 = floatValue;

    if (attrs) floatValue = ((TDispatchStringFloat28 *)attrs)->v28(keys + 0x258, lbl_805614E8);
    else floatValue = lbl_805614E8;
    p->f10 = floatValue;

    /* number of path groups (laps) in the zone */
    if (attrs) intValue = ((TDispatchStringInt20 *)attrs)->v20(keys + 0x270, 0xA);
    else intValue = 0xA;
    p->groupCount = intValue;

    if (attrs) floatValue = ((TDispatchStringFloat28 *)attrs)->v28(keys + 0x280, lbl_805614EC);
    else floatValue = lbl_805614EC;
    p->startTime = floatValue;

    if (attrs) floatValue = ((TDispatchStringFloat28 *)attrs)->v28(keys + 0x290, lbl_805614AC);
    else floatValue = lbl_805614AC;
    p->bonusX = floatValue;

    if (attrs) floatValue = ((TDispatchStringFloat28 *)attrs)->v28(keys + 0x29C, lbl_805614F0);
    else floatValue = lbl_805614F0;
    p->bonusFreeze = floatValue;

    if (attrs) floatValue = ((TDispatchStringFloat28 *)attrs)->v28(keys + 0x2B0, lbl_805614AC);
    else floatValue = lbl_805614AC;
    p->bonusFadeout = floatValue;

    if (attrs) floatValue = ((TDispatchStringFloat28 *)attrs)->v28(keys + 0x2C0, lbl_805614F4);
    else floatValue = lbl_805614F4;
    p->f28 = floatValue;

    if (attrs) floatValue = ((TDispatchStringFloat28 *)attrs)->v28(keys + 0x2D4, lbl_805614E8);
    else floatValue = lbl_805614E8;
    p->f30 = floatValue;

    /* time bonus for the last checkpoint, in the table's own units */
    if (attrs) intValue = ((TDispatchStringInt20 *)attrs)->v20(keys + 0x2E8, 0x186A0);
    else intValue = 0x186A0;
    p->bonusTime = intValue;

    if (attrs) floatValue = ((TDispatchStringFloat28 *)attrs)->v28(keys + 0x300, lbl_805614AC);
    else floatValue = lbl_805614AC;
    p->f38 = floatValue;

    /* the two values the attribute set cannot carry come from the global
     * numeric table, and the bonus is scaled by its global factor */
    p->f34 = getDifficultySettingFloat(keys + 0x310);
    scale = getDifficultySettingFloat(keys + 0x200);
    f32 conv = (f32)p->bonusTime;
    p->bonusFreeze = lbl_805614F8;
    p->bonusTime = (s32)(conv * scale);
}
#pragma push
#pragma processor 750
/* Constructor for one 0x12C-byte ZoneMaster item record (the table lives at owner+0xB8):
 * set the nine float timing-window fields at 0x98..0xD8 to their default durations. */
/* Sets the nine float timing-window fields of a ZoneMaster item record to their defaults and returns it. */ extern "C" void *initItemRecordDefaults(void *record) {
    setFloatField((u8 *)record + 0x98, 1.0f);
    setFloatField((u8 *)record + 0xA0, 1.25f);
    setFloatField((u8 *)record + 0xA8, 1.25f);
    setFloatField((u8 *)record + 0xB0, 1.25f);
    setFloatField((u8 *)record + 0xB8, 1.65f);
    setFloatField((u8 *)record + 0xC0, 1.0f);
    setFloatField((u8 *)record + 0xC8, 0.5f);
    setFloatField((u8 *)record + 0xD0, 0.5f);
    setFloatField((u8 *)record + 0xD8, 0.5f);
    return record;
}
#pragma pop
extern "C" void MRModel_ReleaseModel(s32);
extern "C" void releaseTextureRef(s32);
extern "C" void freeArrayWithCallback(s32, void *);
extern "C" void *destroyPathGroup(void *, s32);
extern "C" void *__dt__Q210JASDrumSet5TPercFv(void *, s32);
extern "C" u8 lbl_8032CAF0[];
extern "C" s32 lbl_8055E1C0;
/* ZoneMaster::~ZoneMaster() - the deleting destructor of the zone master
 * object (vtable lbl_8032CAF0, layout at the top of this file).  Everything
 * the master owns goes with it: the child at +0x254, the objects it loaded
 * into its +8 array (zlmain/zlclosure/zlresult), the five zone texture
 * handles at +0xA0..+0xB0, the path data at +0x64, the zone table heap
 * "ZoneMaster::tab" at +0xB8, the JASDrumSet::TPerc member at +0x280 and the
 * sub-objects at +0x134, +0xC0 and +8.  The instance pointer lbl_8055E1C0 is
 * cleared on the way, and delete_flag > 0 (the object was allocated) frees
 * the ZoneMaster itself at the end. */
/* Deleting destructor of ZoneMaster (vtable lbl_8032CAF0): release the child at +0x254, the stream handle, the loaded-object array, the five zone textures, path data, owned sub-objects, the "ZoneMaster::tab" heap and the JASDrumSet::TPerc member, clear the singleton lbl_8055E1C0, and free the object when delete_flag > 0. */ extern "C" void *destroyZoneMaster(void *instance, s32 delete_flag) {
    class VObj { public: virtual void destroy(int); };  /* owned object: slot +8 is its destructor */
    u8 *self=(u8 *)instance;
    VObj *obj;
    VObj *child;
    s32 i,offset;
    if (self != 0) {
        child=*(VObj **)(self+0x254);
        *(void **)self=lbl_8032CAF0;  /* destroy from this class down */
        if (child != 0) { if (child != 0) child->destroy(1); }
        MRModel_ReleaseModel(*(s32 *)(self+0xB4));  /* release the stream/handle at +0xB4 */
        i=0; offset=0;
        while (i<*(s32 *)(self+0xC)) {  /* every object loaded into the +8 array */
            obj=*(VObj **)(*(u8 **)(self+8)+offset);
            if (obj != 0) obj->destroy(1);
            offset+=4; i++;
        }
        releaseTextureRef(*(s32 *)(self+0xA0));  /* the five zone textures */
        releaseTextureRef(*(s32 *)(self+0xA4));
        releaseTextureRef(*(s32 *)(self+0xA8));
        releaseTextureRef(*(s32 *)(self+0xAC));
        releaseTextureRef(*(s32 *)(self+0xB0));
        obj=*(VObj **)(self+0x64);  /* the path data ... */
        if (obj != 0) {
            freeArrayWithCallback(*(s32 *)((u8 *)obj+4),(void *)destroyPathGroup);  /* ... whose groups were allocated with destroyPathGroup as their destructor */
            *(s32 *)((u8 *)obj+4)=0;
            ((void (*)(void *))fn_80128668)(obj);
        }
        /* the owned objects, each cleared as the next one is taken over */
        obj=*(VObj **)(self+0x27C);
        *(VObj **)(self+0x64)=0;
        if (obj != 0) obj->destroy(1);
        obj=*(VObj **)(self+0x278);
        *(VObj **)(self+0x27C)=0;
        if (obj != 0) obj->destroy(1);
        obj=*(VObj **)(self+0x270);
        *(VObj **)(self+0x278)=0;
        if (obj != 0) obj->destroy(1);
        obj=*(VObj **)(self+0x274);
        *(VObj **)(self+0x270)=0;
        if (obj != 0) obj->destroy(1);
        obj=*(VObj **)(self+0x60);
        *(VObj **)(self+0x274)=0;
        if (obj != 0) { if (obj != 0) obj->destroy(1); *(VObj **)(self+0x60)=0; }
        obj=*(VObj **)(self+0xB8);
        if (obj != 0) freeNewArrayBlock((s32)obj-0x10);  /* destroy the "ZoneMaster::tab" heap */
        *(VObj **)(self+0xB8)=0;
        lbl_8055E1C0=0;  /* the instance is gone */
        __dt__Q210JASDrumSet5TPercFv(self+0x280,-1);  /* the drum set member */
        if ((u32)self+0x134 != 0) {  /* ~Sub134_8013D2C4(), "if (this)" guard and all */
            obj=*(VObj **)(self+0x140);
            if (obj != 0) { destroyEntrySetHolder((s32)obj,1); *(VObj **)(self+0x140)=0; }
            obj=*(VObj **)(self+0x148);
            if (obj != 0) { if (obj != 0) obj->destroy(1); *(VObj **)(self+0x148)=0; }
            obj=*(VObj **)(self+0x14C);
            if (obj != 0) { if (obj != 0) obj->destroy(1); *(VObj **)(self+0x14C)=0; }
            obj=*(VObj **)(self+0x150);
            if (obj != 0) { if (obj != 0) obj->destroy(1); *(VObj **)(self+0x150)=0; }
            obj=*(VObj **)(self+0x158);
            if (obj != 0) { if (obj != 0) obj->destroy(1); *(VObj **)(self+0x158)=0; }
            obj=*(VObj **)(self+0x15C);
            if (obj != 0) { if (obj != 0) obj->destroy(1); *(VObj **)(self+0x15C)=0; }
            obj=*(VObj **)(self+0x160);
            if (obj != 0) { if (obj != 0) obj->destroy(1); *(VObj **)(self+0x160)=0; }
        }
        if ((u32)self+0xC0 != 0) { if ((u32)self+0xC0 != 0) *(s32 *)(self+0xC0)=0; }  /* ~TimeBonusRingBuf() */
        if ((u32)self+8 != 0) {  /* ~SubArray8013D2C4(): the loaded-object array */
            if ((u32)self+8 != 0) {
                if ((u32)self+8 != 0) {
                    *(s32 *)(self+8)=0; *(s32 *)(self+0xC)=0; *(s32 *)(self+0x10)=0;
                }
            }
        }
        if (delete_flag>0) ((void (*)(void *))fn_80128668)(instance);  /* operator delete, deleting destructor */
    }
    return instance;
}

#define ITEM_RECORD_STRIDE 0x12C /* size of one entry in the item table at self+0xB8 */
#define ITEM_RECORD_ACTIVE 0x118 /* nonzero while the item entry is active */

/* Zone-update per-entry step: if the entry (0x12C record in the ZoneMaster table at +0xB8) is active (+0x118), set its first s32 word to 1; no reader of word 0 found in the project. */ extern "C" void setZoneEntryFirstWord(void *owner, s32 index) {
    /* Mark word 0 of an active item record to 1 (the item table lives at owner+0xB8). */
    u8 *record = *(u8 **)((u8 *)owner + 0xB8) + index * ITEM_RECORD_STRIDE;
    if (*(u8 *)(record + ITEM_RECORD_ACTIVE))
        *(s32 *)record = 1;
}

#pragma push
#pragma processor 750
#pragma opt_common_subs off
extern "C" void fn_8013EB30(void *arg0) {
    union Vec3 { u32 w[3]; f32 f[3]; };
    u8 *self = (u8 *)arg0;
    f32 elapsed = getCurrentGameTime() - *(f32 *)(self + 0x290);
    s32 carIdx = GetPlayerCarIndex(0);
    u8 *obj = *(u8 **)(self + 0xB8) + carIdx * 0x12C;
    Vec3 b;
    u8 *item = *(u8 **)(obj + 0x104);
    if (item != 0) {
        s32 idx = *(s32 *)(obj + 0xE8);
        s32 total = *(s32 *)(gTimeBonusParams + 4);
        if (total - idx < 3) {
            Vec3 a;
            if (item[0x1E] != 0) {
                PathNode *nodes = PathGroupAt(((u8 *)arg0))->nodes;
                while (item[0x1E] != 0) {
                    PathNode *last = &PathGroupAt(self)->nodes[PathGroupAt(self)->count] - 1;
                    item = (PathNode *)item == last ? (u8 *)nodes : item + 0x24;
                }
            }
            {
                s32 j;
                for (j = idx + 1; j < total; j++) {
                    do {
                        PathNode *nodes = PathGroupAt(self)->nodes;
                        PathNode *last = &PathGroupAt(self)->nodes[PathGroupAt(self)->count] - 1;
                        item = (PathNode *)item == last ? (u8 *)nodes : item + 0x24;
                    } while (item[0x1E] != 0);
                }
            }
            if (item == *(u8 **)(self + 0x28C) ||
                PSVECSquareDistance(item, (0, (u8 *)DrawList_getCurrentMatrix() + 0x24)) < lbl_80561504) {
                s32 r7, r9;
                f32 y;
                s32 groupIdx;
                if (*(u8 **)(self + 0x28C) != item) {
                    *(u8 **)(self + 0x28C) = item;
                    *(f32 *)(self + 0x290) = getCurrentGameTime();
                }
                a = *(Vec3 *)item;
                b = *(Vec3 *)(item + 0xC);
                y = a.f[1] > b.f[1] ? a.f[1] : b.f[1];
                groupIdx = *(s32 *)(self + 0x68);
                y = lbl_80561508 + y;
                b.f[1] = y;
                a.f[1] = y;
                r7 = 0;
                r9 = 0x48;
                if (groupIdx == *(s32 *)(gTimeBonusParams + 0x14) - 1) {
                    r7 = 0x48;
                    r9 = 0x72;
                }
                fn_802A9BFC(&a, &b, *(s32 *)(self + 0xA4), 0, r7, 0x100, r9, elapsed);
            }
        }
    }
}
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma opt_dead_assignments off
extern "C" void fn_8013ED74(void *arg0) {
    struct Entry {
        u8 *item;
        f32 dist;
    };
    struct List {
        Entry *data;
        s32 count;
        s32 cap;
    };
    Entry storage[8];
    List list;
    f32 dist;
    u8 *self = (u8 *)arg0;
    s32 i;
    f32 *pos;
    s32 a, b;
    u8 *item;
    s32 off;
    u32 w;
    s32 k;
    u8 *it;

    list.data = storage;
    list.cap = 8;
    list.count = 0;
    {
        s32 idx = GetPlayerCarIndex(-1);
        u8 *obj = *(u8 **)(self + 0xB8) + idx * 0x12C;
        item = *(u8 **)(obj + 0x104);
        if (*(u8 *)(obj + 0x118) != 0 && item != 0) {
            f32 spread;
            b = 0;
            a = 0;
            pos = DrawList_getCurrentMatrix();
            spread = kHalfScalar;
            i = 0;
            do {
                s32 ok = 1;
                u8 flag = item[0x1E];
                if (flag != 0 && a < 5) {
                    a++;
                } else if (flag == 0 && b < 2) {
                    b++;
                } else {
                    ok = 0;
                }
                if (ok != 0 && isTorchInCameraRange((f32 *)item, pos, &dist) != 0) {
                    Entry *e;
                    s32 v;
                    u8 *p;
                    if (list.count + 1 > list.cap) break;
                    p = item;
                    v = 0;
                    do {
                        probeGroundSurface(item + 0x1C, (f32 *)p);
                        *(f32 *)(p + 4) += spread;
                        v++;
                        p += 0xC;
                    } while ((u32)v < 2);
                    e = &list.data[list.count++];
                    e->item = item;
                    e->dist = (f32)mslSqrt(dist);
                }
                {
                    u8 *group = *(u8 **)(*(u8 **)(self + 0x64) + 4) + *(s32 *)(self + 0x68) * 0x14;
                    u8 *array = *(u8 **)(group + 4);
                    u8 *last = array + *(s32 *)group * 0x24 - 0x24;
                    u8 *next = (item == last) ? array : item + 0x24;
                    i++;
                    item = next;
                }
            } while (i < 10);
        }
    }
    if (list.count > 0) {
        f32 v = readFrameTime();
        if (!((f32)__fabs((f64)v) <= *(f32 *)&s_floatEpsilon)) {
            s32 off;
            k = 0;
            off = 0;
            for (; k < list.count; off += 8, k++) {
                it = *(u8 **)((u8 *)list.data + off);
                if (it[0x1E] == 0) {
                    w = 0;
                    do {
                        spawnTorchFireEffect(it);
                        w++;
                        it += 0xC;
                    } while (w < 2);
                }
            }
        }
        ((void (*)(void *, void *))fn_80140D1C)(arg0, &list);
    }
    list.data = 0;
    list.count = 0;
    list.cap = 0;
}
#pragma pop
extern "C" f32 kScreenCenterX;
extern "C" f32 kScreenCenterY;
extern "C" void applyEffectTimeline(int);
extern "C" int showContinueMenu(void);
/* Converts a HUD layout X coordinate into screen-centred X: subtracts kScreenCenterX (320.0f, half the 640-wide frame). */ extern "C" f32 toCenteredScreenX(f32 x) {
    /* Shift a screen X coordinate relative to the 320.0f centre line (half of the
     * 640-wide frame); counterpart of layoutYToScreenY's reflected 240.0f offset. */
    return x - kScreenCenterX;
}

extern f32 kScreenCenterY;
extern f32 kScreenCenterX;
extern void applyEffectTimeline(int);
extern int showContinueMenu(void);
extern f32 kZeroScalar;
extern f32 lbl_805614AC;
extern f32 lbl_80561530;
extern f32 lbl_80561538;
extern f32 kHudAlphaMax;
extern f32 kHudAlphaSlope;
extern f32 kHalfScalar;
extern f32 timeBonusCap;
extern f32 lbl_80561500;
extern "C" void setFloatField(void *, f32);
/* Returns kScreenCenterY (240.0f) minus value: the reflected distance fed to the
   HUD gauge/text drawing path (the counterpart of toCenteredScreenX's 320.0f offset). */
#pragma dont_inline on
/* Mirror a HUD layout Y around kScreenCenterY (240.0f) into screen-space Y for drawing. */ extern "C" f32 layoutYToScreenY(f32 value) { return kScreenCenterY - value; }
#pragma dont_inline reset

#pragma scheduling invalid_target
extern "C" unsigned int checkZoneMasterMotion(const void *zoneMaster, int index) {
    /* ZoneMaster vtable layout; only slots 17 (notify) and 23 (needsContinue)
       are used here, the rest are unnamed placeholders. */
    class ZoneQuery {
    public:
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
        virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
        virtual void d16(); virtual void notify(int);
        virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21();
        virtual void d22(); virtual void d23(); virtual int needsContinue();
    };
    /* When the master's speed (+0x250) is near zero, notify it only if its
       notify flag (+0x13C) is set and stop its effect timeline (+0x140);
       otherwise always notify. Show the continue overlay if the master asks,
       and return whether its event state (+0x134) is anything but 4. */
    f32 speed = (f32)__fabs((f64)*(const f32 *)((const u8 *)zoneMaster + 0x250));
    if (speed <= *(f32 *)&s_floatEpsilon) {
        if (*(const u8 *)((const u8 *)zoneMaster + 0x13C) != 0)
            ((ZoneQuery *)zoneMaster)->notify(index);
        s32 effects = *(const s32 *)((const u8 *)zoneMaster + 0x140);
        if (effects != 0)
            ((void (*)(s32, s32))applyEffectTimeline)(effects, 0);
    } else {
        ((ZoneQuery *)zoneMaster)->notify(index);
    }
    if (((ZoneQuery *)zoneMaster)->needsContinue())
        showContinueMenu();
    return *(const s32 *)((const u8 *)zoneMaster + 0x134) != 4;
}
#pragma scheduling on
/* Zone-master predicate: true when its event-state field (+0x134) equals 2. */ extern "C" s32 isZoneEventState2(void *zoneMaster) {
    /* Zone-master predicate: true when its event-state field (+0x134) equals 2. */
    return (*(s32 *)((u8 *)zoneMaster + 0x134) - 2) == 0;
}

/* Tail-call thunk: forwards to drawZoneHudPlayer, the per-player HUD effect update.
 * The no-argument function-pointer cast makes the compiler emit a tail branch. */
/* Tail-call thunk forwarding to drawZoneHudPlayer, the per-player zone HUD effect update; the no-argument function-pointer cast makes the compiler emit a tail branch. */ extern "C" void zoneHudPlayerDrawThunk(void) {
    ((void(*)())drawZoneHudPlayer)();
}

extern "C" f32 lbl_80561520;
extern "C" f32 lbl_80561524;
extern "C" f32 lbl_80561528;
extern "C" f32 lbl_8056152C;
extern "C" f32 lbl_80561534;
extern "C" f32 lbl_8056151C;
extern "C" f32 lbl_80561544;
extern "C" f32 lbl_80561548;
extern "C" f32 lbl_80561550;
extern "C" f32 lbl_80561554;
extern "C" f32 lbl_80561558;
extern "C" f32 lbl_8056155C;
extern "C" f32 lbl_80561560;
extern "C" f32 lbl_80561564;
extern "C" f32 lbl_80561568;
extern "C" void drawScreenSpaceLines(unsigned long, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" void *lerpPackedColor(u32, s32, f32);
extern "C" void drawArtPanel(void *, void *, s32);
extern "C" void scaleRectAboutCenter(void *, f32);
extern "C" void drawLerpedIcon(s32, s32, s32, s32, s32, f32);
extern "C" void hudPrintFormatted(void *, void *, const char *, f64, ...);
extern "C" f32 lbl_8056154C;
extern "C" void drawEntryText(void *arg0);
extern "C" void renderRectToTopLeft(void *arg0);
/* The 0x28-byte sprite record the HUD art carries: a screen position and a
 * size, plus the four parameters drawArtPanel draws the corners with.
 * renderRectToTopLeft rewinds its position by half its size and scaleRectAboutCenter scales the
 * size (and the position with it). */
struct RenderData {
    /* 0x00 */ u32 kind;
    /* 0x04 */ f32 x;   /* position */
    /* 0x08 */ f32 y;
    /* 0x0C */ u32 mode; /* how the corners are mapped when drawn */
    /* 0x10 */ f32 dx;  /* size */
    /* 0x14 */ f32 dy;
    /* 0x18 */ f32 p18; /* the four corner parameters */
    /* 0x1C */ f32 p1C;
    /* 0x20 */ f32 p20;
    /* 0x24 */ f32 p24;
};
#pragma scheduling on
/* Draw the zone HUD gauge: a timer-driven sweep of screen-space lines plus two
   label texts and a panel scaled by the same timer progress. */
extern "C" void drawZoneHudGauge(const void *hudObj, const void *arg1, const void *hud) {
    struct VString { virtual void d0(); virtual void d1(); virtual u8 *v10(const char *); };
    struct VStringFloat { virtual void d0(); virtual void d1(); virtual u8 *v10(const char *, f32); };
    struct RenderData { u32 f0; u32 pos[2]; u32 fC; f32 f10; f32 f14; f32 f18; f32 f1C; f32 f20; f32 f24; };
    f32 delta, progress, scale, normalized, factor, posZ, posX, posY;
    register u8 *hudBytes;
    register char *labels;
    s32 sweepLines, active = 0;
    s32 enabled;
    void *secondText;
    void *firstText;
    RenderData data;
    enabled = *(s32 *)((u8 *)hud + 0x104);
    hudBytes = (u8 *)hud;
    labels = (char *)zoneHudLayout;
    if (enabled != 0) {
        delta = getGameElapsedSeconds(hudBytes + 0xC8) - *(f32 *)(hudBytes + 0xCC);
        active = 0;
        if (delta >= 0.0f) {
            if (delta < *(f32 *)(hudBytes + 0xC8)) active = 1;
        }
        if (active != 0) {
            delta = (getTimerFraction((f32 *)(hudBytes + 0xC8)) - 0.5f) / 0.5f;
            factor = (1.0f < delta) ? 1.0f : delta;
            factor = (factor > 0.0f) ? factor : 0.0f;
            scale = kZeroScalar + factor * lbl_805614AC;
        } else {
            scale = 1.0f;
        }
        delta = getCurrentGameTime() - *(f32 *)(hudBytes + 0x84);
        delta -= *(f32 *)(gTimeBonusParams + 0x24);
        {
            f32 zero = kZeroScalar;
            f32 span = *(f32 *)(gTimeBonusParams + 0x20);
            f32 value = lbl_805614AC;
            delta -= zero;
            f32 ratio = delta / (span - zero);
            value = (value < ratio) ? value : ratio;
            value = (value > kZeroScalar) ? value : kZeroScalar;
            factor = value * lbl_805614BC;
        }
        progress = 1.0f + factor;
        firstText = ((VStringFloat *)*(void **)((u8 *)hudObj + 0x54))->v10(labels + 0x394, factor);
        posZ = *(f32 *)((u8 *)firstText + 0x10) * scale;
        posX = *(f32 *)((u8 *)firstText + 4);
        posY = *(f32 *)((u8 *)firstText + 8);
        sweepLines = (s32)(360.0f * progress);
        if (sweepLines > 0) {
            ((void (*)(f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, unsigned long, s32, s32))drawScreenSpaceLines)(
                posX, posY, posZ, 0.0f, 1.5707963705062866f, 0.01745329238474369f, 0.0f, 0.0f, 1.0f, 1.0f,
                (unsigned long)0xFF00FF00, sweepLines, *(s32 *)((u8 *)hudObj + 0xB0));
            ((void (*)(f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, unsigned long, s32, s32))drawScreenSpaceLines)(
                posX, posY, posZ, 0.0f, 1.5707963705062866f, 0.06981316953897476f, 0.0f, 0.0f, 1.0f, 1.0f,
                (unsigned long)0xFF000000, 1, *(s32 *)((u8 *)hudObj + 0xB0));
            {
                f32 step = 0.01745329238474369f * (f32)sweepLines;
                ((void (*)(f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, unsigned long, s32, s32))drawScreenSpaceLines)(
                    posX, posY, posZ, 0.0f, 1.5707963705062866f + step, 0.06981316953897476f, 0.0f, 0.0f, 1.0f, 1.0f,
                    (unsigned long)0xFF000000, 1, *(s32 *)((u8 *)hudObj + 0xB0));
            }
        }
        ((VString *)*(void **)((u8 *)hudObj + 0x54))->v10(labels + 0x3A0);
        secondText = ((VString *)*(void **)((u8 *)hudObj + 0x54))->v10(labels + 0x3B0);
        data = *(RenderData *)secondText;
        *(f32 *)&data.pos[0] = *(f32 *)((u8 *)firstText + 4);
        *(f32 *)&data.pos[1] = *(f32 *)((u8 *)firstText + 8);
        renderRectToTopLeft(&data);
        scaleRectAboutCenter(&data, scale);
        delta = (progress - 0.2f) / -0.2f;
        factor = (1.0f < delta) ? 1.0f : delta;
        factor = (factor > 0.0f) ? factor : 0.0f;
        drawArtPanel(&data, lerpPackedColor(0xFFFFFF, -1, 1.0f + factor * lbl_805614BC), *(s32 *)((u8 *)hudObj + 0xAC));
    }
}
/* Empty no-op stage of the zone HUD draw pass (drawZoneHudPlayer): called with no
 * arguments between the progress-gauge stage drawZoneHudGauge and the icon/text
 * stage fn_8013F580, and its body compiles to a bare 'blr'.  The original
 * kept the call site, so the (empty) function has to stay in the build. */
/* Empty no-op stage of the zone HUD draw pass (drawZoneHudPlayer); the original kept the call site, so this must stay. */ extern "C" void zoneHudNoopStage(void) {

}

extern "C" f32 lbl_80561530;
extern "C" f32 lbl_80561538;
extern "C" f32 kHudAlphaMax;
extern "C" f32 kHudAlphaSlope;
extern "C" f32 kZeroScalar, lbl_805614AC, lbl_80561530, lbl_80561538, kHudAlphaMax, kHudAlphaSlope;
#pragma push
#pragma processor 750
#pragma scheduling on
#pragma dont_inline on
/* Remap value from [0.2, 0.8] into [0,1], clamp it there, then scale into [-200,200]. */
extern "C" s32 timerFractionToAlpha(f32 fraction) {
    f32 remapped = (fraction - 0.2f) / 0.6f;
    f32 fade01 = (1.0f < remapped) ? 1.0f : remapped;
    fade01 = (fade01 > 0.0f) ? fade01 : 0.0f;
    return (s32)(kHudAlphaMax + fade01 * kHudAlphaSlope);
}
#pragma dont_inline reset
#pragma pop
extern float kZeroScalar, lbl_805614AC, lbl_805614F8, lbl_80561518, lbl_80561544, lbl_80561548;
#pragma scheduling on
extern "C" void computeHudTimerPoints(void *pointA, void *pointB, f32 fractionIn) {
    /* Zone HUD: from the timer fraction (t clamped to 0..1) compute two screen-space
       points at mid-height 50t^2 (t^2 clamped to 0..1) with half-width 150-100t,
       each offset +-width/4 (lbl_80561544=150, lbl_805614F8=-100, lbl_80561518=0.25, lbl_80561548=50). */
    struct Vec2 {
        f32 x, y;
        Vec2(f32 x_, f32 y_) : x(x_), y(y_) {}
        void addTo(Vec2 *out, const Vec2 &o) const {
            out->x = x + o.x;
            out->y = y + o.y;
        }
    };
    f32 fraction = fractionIn;
    f32 zero = 0.0f;
    f32 clampedT = 1.0f;
    f32 remapped = (fraction - zero) / clampedT;
    clampedT = clampedT < remapped ? clampedT : remapped;
    clampedT = clampedT > kZeroScalar ? clampedT : kZeroScalar;
    f32 halfWidth = lbl_80561544 + clampedT * lbl_805614F8;
    f32 midY;
    f32 quarterWidth = halfWidth * lbl_80561518;
    f32 one = lbl_805614AC;
    f32 tSquared = (fraction * fraction - kZeroScalar) / one;
    one = one < tSquared ? one : tSquared;
    one = one > kZeroScalar ? one : kZeroScalar;
    midY = kZeroScalar + one * lbl_80561548;
    Vec2 center(kZeroScalar, midY);
    center.addTo((Vec2 *)pointA, Vec2((f32)(-halfWidth), quarterWidth));
    center.addTo((Vec2 *)pointB, Vec2(halfWidth, (f32)(-quarterWidth)));
}
#pragma use_lmw_stmw off
extern "C" void fn_8013F580(void *arg0, void *arg1, void *arg2) {
    struct Lookup {
        virtual void dummy();
        virtual void *find(const char *);
        virtual void *get(const char *);
    };
    struct TextStyle { u32 a; u32 b[2]; u32 d; f32 size; u32 f, color, h; };
    struct DrawStyle { u32 a; u32 b[2]; u32 d; f32 size, f, g, h, i, j; };
    u8 *self = (u8 *)arg0;
    u8 *other = (u8 *)arg2;
    char *labels = (char *)zoneHudLayout;
    f32 diff, ratio, opacity;
    void *item, *icon;
    s32 active, i;
    TextStyle text, text2;
    DrawStyle draw;
    Lookup *lookup;
    if (*(s32 *)(self + 0x68) > 0) {
        diff = getGameElapsedSeconds(self + 0x74) - *(f32 *)(self + 0x78);
        active = 0;
        if (diff >= kZeroScalar && diff < *(f32 *)(self + 0x74)) active = 1;
        if (active) {
            ratio = (getTimerFraction((f32 *)(self + 0x74)) - lbl_80561538) / lbl_8056154C;
            ratio = lbl_805614AC < ratio ? lbl_805614AC : ratio;
            ratio = ratio > kZeroScalar ? ratio : kZeroScalar;
            opacity = kZeroScalar + ratio * lbl_805614AC;
            lookup = *(Lookup **)(self + 0x54);
            item = lookup->find(labels + 0x3FC);
            if (item) {
                text = *(TextStyle *)item;
                text.size *= lbl_80561550;
                text.color = 0xFFFFFF;
                hudPrintFormatted(item, &text, labels + 0x40C, opacity);
            }
            item = (*(Lookup **)(self + 0x54))->get(labels + 0x41C);
            icon = (*(Lookup **)(self + 0x54))->get(labels + 0x3A0);
            if (item) {
                f32 scaledSize;
                draw = *(DrawStyle *)item;
                scaledSize = draw.size * kHalfScalar;
                *(f32 *)&draw.b[0] -= scaledSize * (f32)*(s32 *)(other + 0x74);
                for (i = 0; i < *(s32 *)(other + 0x74); ++i) {
                    drawLerpedIcon((s32)&draw, (s32)icon, -1, -1, *(s32 *)(self + 0xAC), opacity);
                    *(f32 *)&draw.b[0] += draw.size;
                }
            }
        } else {
            diff = getGameElapsedSeconds(self + 0x6C) - *(f32 *)(self + 0x70);
            active = 0;
            if (diff >= kZeroScalar && diff < *(f32 *)(self + 0x6C)) active = 1;
            if (active) {
                ratio = (getTimerFraction((f32 *)(self + 0x6C)) - lbl_80561538) / lbl_8056154C;
                ratio = lbl_805614AC < ratio ? lbl_805614AC : ratio;
                ratio = ratio > kZeroScalar ? ratio : kZeroScalar;
                opacity = kZeroScalar + ratio * lbl_805614AC;
                item = (*(Lookup **)(self + 0x54))->find(labels + 0x3FC);
                if (item) {
                    s32 nextIndex = *(s32 *)(self + 0x68) + 1;
                    text2 = *(TextStyle *)item;
                    text2.size *= 0.3f;
                    text2.color = 0xFFFFFF;
                    hudPrintFormatted(item, &text2, labels + 0x430, opacity, nextIndex);
                }
            }
        }
    }
}
extern "C" s32 timerFractionToAlpha(f32);
extern "C" void computeHudTimerPoints(void *, void *, f32);
extern "C" f32 layoutYToScreenY(f32);
extern "C" void drawScaledText(s32, s32, void *, f32, f32, f32);
#pragma push
#pragma scheduling 603
extern "C" void fn_8013F918(void *arg0, void *arg1, void *arg2)
{
  u8 *a0 = (u8 *) arg0;
  u8 *b = (u8 *) arg2;
  f32 outA[2];
  f32 outB[2];
  f32 tmp = getGameElapsedSeconds(b + 0xA8) - (*((f32 *) (b + 0xAC)));
  s32 flag = 0;
  f32 temp;
  if ((tmp >= kZeroScalar) && (tmp < (*((f32 *) (b + 0xA8)))))
  {
    flag = 1;
  }
  if (flag != 0)
  {
    f32 v = getTimerFraction((f32 *) (b + 0xA8));
    s32 c = timerFractionToAlpha(v);
    s32 col = (c << 24) | 0xFF7F00;
    computeHudTimerPoints(outA, outB, v);
    f32 t = (v - lbl_805614E4) / lbl_80561554;
    f32 f = lbl_805614AC;
    f = (f < t) ? (f) : (t);
    f = (f > kZeroScalar) ? (f) : (kZeroScalar);
    f32 res = lbl_80561558 + (f * lbl_8056155C);
    ((void (*)(s32, s32, void *, f32, f32, f32, ...)) drawScaledText)(col, 0xC, &lbl_8032C96C, res, kZeroScalar, layoutYToScreenY(outA[1]));
  }
  f32 x = *((f32 *) (b + 0x94));
  temp = *((f32 *) (gTimeBonusParams + 8));
  if (x < temp)
  {
    f32 q = x / (*((f32 *) (gTimeBonusParams + 8)));
    f32 one = 1.0f;
    f32 diff = one - q;
    f32 alpha = 255.0f * diff;
    ((void (*)(f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32)) drawScreenSpaceLines)(320.0f, 160.0f, 50.0f, 0.0f, lbl_80561524, lbl_80561564, 0.0f, 0.0f, one, one, (((s32) alpha) << 24) | 0xFFFFFF, (s32) (100.0f * (one - diff)), *((s32 *) (a0 + 0xA8)));
  }
}
#pragma pop
extern "C" int allActiveZoneEntriesExpired(void *self) {
    /* ZoneMaster (vtable lbl_8032CAF0, slot 0x24): return 1 once every entry
       flagged active (byte at +0x118 of each 0x12C-byte record in the table at
       +0xB8) fails its timer check - zoneEntryNotExpired, vtable slot 0x20, which answers
       0 when the record is timed (+0x11C) while the zone timer (+0x74/+0x78) is
       not running.  The number of entries to satisfy is the +0x130 count taken
       when the table was built; returns 0 while any active entry is still ok. */
    struct V {
        virtual int a0(int); virtual int a1(int); virtual int a2(int);
        virtual int a3(int); virtual int a4(int); virtual int a5(int);
        virtual int zoneEntryNotTimedOut(int);
    };
    int entryOffset = 0, expiredCount = 0, index = 0;
    V* obj = (V*)self;
    while (index < *(int*)((char*)self + 0xBC)) {
        if (*(unsigned char*)(*(char**)((char*)self + 0xB8) + entryOffset + 0x118)) {
            if (obj->zoneEntryNotTimedOut(index) == 0) {
                expiredCount++;
                if (expiredCount >= *(int*)((char*)self + 0x130)) return 1;
            }
        }
        entryOffset += 0x12C;
        index++;
    }
    return 0;
}
#pragma scheduling on
extern "C" s32 zoneEntryNotExpired(const void *zoneMaster, s32 entryIndex) {
    /* True unless the entry at `index` in this object's record array (records of
     * 0x12C bytes, base at +0xB8) is flagged timed (+0x11C) while the object's
     * timer is not running.  The timer counts a duration in seconds (+0x74) from
     * the start stamp taken from the game clock (+0x78), the same pair
     * isTimerRunning measures; getGameElapsedSeconds reads that clock and ignores its
     * argument. */
    const u8 *self = (const u8 *)zoneMaster;
    const u8 *entry = *(u8 *const *)(self + 0xB8) + entryIndex * 0x12C;
    s32 notExpired = 1;
    if (*(const s32 *)(entry + 0x11C) != 0) {
        f32 elapsed = getGameElapsedSeconds((void *)(self + 0x74)) - *(const f32 *)(self + 0x78);
        s32 timerRunning = 0;
        if (elapsed >= kZeroScalar /* 0.0f */ && elapsed < *(const f32 *)(self + 0x74)) {
            timerRunning = 1;
        }
        if (timerRunning == 0) {
            notExpired = 0;
        }
    }
    return notExpired;
}

extern "C" void DrawList_ResetAndBeginMode2(s32);
extern "C" s32 beginDrawListPass(s32);
extern "C" void updateDrawListActiveFlag(s32, s32, f32, f32, f32, f32, f32);
extern "C" void DrawList_endMeshPass(void);
extern "C" void DrawList_RestoreNormalMode(void);
extern "C" f32 toCenteredScreenX(f32);
extern "C" f32 layoutYToScreenY(f32);
extern "C" u8 suddenDeathModeActive;
extern "C" s32 lbl_8055E1C4;
extern "C" f32 lbl_8056156C, lbl_80561570, lbl_80561574, lbl_80561578, lbl_8056157C, lbl_80561580;
extern "C" void fn_8013FDB0(void *arg0, void *arg1, void *arg2) {
s32 *temp;
#pragma dont_inline on
#define DRAW(tex, mode, x, y, c1, c2) updateDrawListActiveFlag(tex, mode, x, y, kZeroScalar, c1, c2)
    extern f32 lbl_80559D68, lbl_80559D70, lbl_80559D78;
    extern void *lbl_802F93C4[];
    extern void setUiTextRaw(void *, const char *, void *, ...);
    extern void interpolateHudEntry(void *, s32, s32, f32);
    extern void hudSetEntryTextRaw(void *, void *, ...);
    struct VStr { virtual void d0(); virtual void d1(); virtual void *get(const char *); };
    struct VStr2 { virtual void d0(); virtual void *lookup(const char *); };
    u8 *a = (u8 *)arg0;
    char *base = (char *)zoneHudLayout;
    if (suddenDeathModeActive != 0) {
        u8 *b = (u8 *)arg2;
        void *node;
        f32 x, y, h, w;
        s32 tex;
        temp = (s32 *)(a + 0xA0);
        DrawList_ResetAndBeginMode2(*temp);
        if (beginDrawListPass(0x10) == 0) return;
        node = ((VStr *)*(void **)(a + 0x54))->get(base + 0x464);
        x = toCenteredScreenX(*(f32 *)((char *)node + 4));
        y = layoutYToScreenY(*(f32 *)((char *)node + 8));
        w = *(f32 *)((char *)node + 0x10);
        h = *(f32 *)((char *)node + 0x14);
        DRAW(-1, 0, x, y, lbl_8056156C, lbl_80561570);
        DRAW(-1, 0, x, y - h, lbl_8056156C, lbl_80561570);
        DRAW(-1, 1, x + w, y, lbl_8056156C, lbl_80561570);
        DRAW(-1, 1, x + w, y - h, lbl_8056156C, lbl_80561570);
        tex = lbl_8055E1C4;
        DRAW(tex, 0, x, y, lbl_8056156C, lbl_80561570);
        DRAW(tex, 0, x, y - h, lbl_8056156C, lbl_80561570);
        DRAW(tex, 1, x + w * *(f32 *)(b + 0x94), y, lbl_8056156C, lbl_80561570);
        DRAW(tex, 1, x + w * *(f32 *)(b + 0x94), y - h, lbl_8056156C, lbl_80561570);
        DRAW(-1, 0, x, y, lbl_80561574, lbl_80561578);
        DRAW(-1, 0, x, y - h, lbl_80561574, lbl_805614AC);
        DRAW(-1, 1, lbl_8056157C + x, y, lbl_80561580, lbl_80561578);
        DRAW(-1, 1, lbl_8056157C + x, y - h, lbl_80561580, lbl_805614AC);
        DRAW(-1, 1, x + w - lbl_8056157C, y, lbl_80561580, lbl_80561578);
        DRAW(-1, 1, x + w - lbl_8056157C, y - h, lbl_80561580, lbl_805614AC);
        DRAW(-1, 1, x + w, y, lbl_805614AC, lbl_80561578);
        DRAW(-1, 1, x + w, y - h, lbl_805614AC, lbl_805614AC);
        DrawList_endMeshPass();
        DrawList_RestoreNormalMode();
        return;
    }
    {
        u8 sp58[0x20];
        u8 sp38[0x20];
        u8 sp20[0x14];
        f32 d1, d2;
        f32 v26;
        formatTime(sp20, 0x14, 3, *(f32 *)((u8 *)arg2 + 0x108));
        setUiTextRaw(*(void **)(a + 0x54), base + 0x470, &lbl_80559D68, sp20);
        hudDrawWidgetPair(*(void **)(a + 0x54), base + 0x47C, base + 0x48C, 0);
        {
            d1 = getGameElapsedSeconds(a + 0x7C) - *(f32 *)(a + 0x80);
            s32 flag = 0;
            if ((d1 >= kZeroScalar) && (d1 < *(f32 *)(a + 0x7C))) flag = 1;
            if (flag) {
                d2 = getTimerFraction((f32 *)(a + 0x7C));
                if (d2 < lbl_805614BC) v26 = lbl_805614BC;
                else if (d2 > lbl_805614AC) v26 = lbl_805614AC;
                else if (d2 > kZeroScalar) v26 = d2 * (-2.0f * d2 * d2) + 3.0f * d2 * d2;
                else v26 = d2 * (-2.0f * d2 * d2) - 3.0f * d2 * d2;
                {
                    s32 r1 = (s32)((VStr2 *)*(void **)(a + 0x54))->lookup(base + 0x4A0);
                    s32 r2 = (s32)((VStr2 *)*(void **)(a + 0x54))->lookup(base + 0x4B4);
                    interpolateHudEntry(sp58, r1, r2, v26);
                    hudSetEntryTextRaw(sp58, &lbl_80559D70, *(f32 *)(a + 0x98));
                }
            }
        }
        {
            d1 = getGameElapsedSeconds(a + 0x84) - *(f32 *)(a + 0x88);
            s32 flag = 0;
            if ((d1 >= kZeroScalar) && (d1 < *(f32 *)(a + 0x84))) flag = 1;
            if (flag) {
                d2 = getTimerFraction((f32 *)(a + 0x84));
                if (d2 < lbl_805614BC) v26 = lbl_805614BC;
                else if (d2 > lbl_805614AC) v26 = lbl_805614AC;
                else if (d2 > kZeroScalar) v26 = d2 * (-2.0f * d2 * d2) + 3.0f * d2 * d2;
                else v26 = d2 * (-2.0f * d2 * d2) - 3.0f * d2 * d2;
                {
                    s32 r1 = (s32)((VStr2 *)*(void **)(a + 0x54))->lookup(base + 0x4C8);
                    s32 r2 = (s32)((VStr2 *)*(void **)(a + 0x54))->lookup(base + 0x4DC);
                    interpolateHudEntry(sp38, r1, r2, v26);
                    hudSetEntryTextRaw(sp38, &lbl_80559D78, *(f32 *)(a + 0x9C));
                }
            }
        }
        {
            f32 f30 = getCurrentGameTime();
            const s32 *tbl = (const s32 *)lbl_802F93C4;
            f32 f31 = lbl_805614AC;
            f32 f26 = kZeroScalar;
            s32 k = 0;
            s32 count, head, cap;
            goto loop_cond;
            do {
                f32 *entry = (f32 *)((k >= count) ? (void *)0 : (void *)(*(s32 *)(a + 0xC0) + ((k + (cap + head)) % cap) * 0xC));
                f32 f25 = (f30 - *entry) / f31;
                void *r25 = ((VStr *)*(void **)(a + 0x54))->get(base + 0x4F0);
                void *r26 = ((VStr *)*(void **)(a + 0x54))->get(base + 0x504);
                void *r3v = ((VStr *)*(void **)(a + 0x54))->get(base + 0x3A0);
                void *nodes[3];
                f32 times[3];
                s32 mask = -1;
                u32 c;
                u32 off;
                f32 *tp;
                void **np;
                f32 f0, f2, ratio, val;
                nodes[0] = r25;
                nodes[1] = r26;
                nodes[2] = r3v;
                ((s32 *)times)[0] = tbl[0];
                ((s32 *)times)[1] = tbl[1];
                ((s32 *)times)[2] = tbl[2];
                for (c = 1; (f25 > times[c]) && (c < 2); c++) {}
                if (c == 2) {
                    mask = 0xFFFFFF;
                }
                off = c << 2;
                tp = (f32 *)((char *)times + off);
                f0 = tp[-1];
                f2 = tp[0];
                ratio = (f25 - f0) / (f2 - f0);
                if (f31 < ratio) ratio = f31;
                ratio = (ratio > f26) ? ratio : f26;
                f2 = f26 + ratio * f31;
                if (f2 < -1.0f) val = -1.0f;
                else if (f2 > f31) val = f31;
                else if (f2 > f26) val = f2 * (-2.0f * f2 * f2) + 3.0f * f2 * f2;
                else val = f2 * (-2.0f * f2 * f2) - 3.0f * f2 * f2;
                np = (void **)((char *)nodes + off);
                drawLerpedIcon((s32)np[-1], (s32)np[0], -1, mask, *(s32 *)(a + 0xAC), val);
                k++;
            loop_cond:
                head = *(s32 *)(a + 0xCC);
                cap = *(s32 *)(a + 0xC4);
                count = (cap + (*(s32 *)(a + 0xC8) - head)) % cap;
            } while (((k >= count) ? (void *)0 : (void *)(*(s32 *)(a + 0xC0) + ((k + (cap + head)) % cap) * 0xC)) != NULL);
        }
    }
}

extern "C" f32 getTimerFraction(f32 *);
extern "C" s32 GetPlayerCarIndex(s32);
extern "C" void notifyScoreOverlayUpdate(s32, s32);
extern "C" f64 lbl_805614D8;
/* Report the player's score-HUD value to the score/grade overlays: the latest zone score addition counts up into the running total while its display window is fresh, otherwise total minus time bonus. */ extern "C" void updateScoreHudCountup(void *unused, s32 playerIndex, u8 *record) {
    s32 shownScore = *(s32 *)(record + 0x10C) - *(s32 *)(record + 0x114);
    f32 sinceLastAdd = getGameElapsedSeconds((void *)(record + 0x98)) - *(f32 *)(record + 0x9C);
    s32 freshAdd = 0;
    if (sinceLastAdd >= kZeroScalar && sinceLastAdd < *(f32 *)(record + 0x98))
        freshAdd = 1;
    if (freshAdd != 0 && *(s32 *)(record + 0x80) > 0x32) {
        f32 remainingFrac = lbl_805614AC - getTimerFraction((f32 *)(record + 0x98));
        f32 lastAddScore = (f32)*(s32 *)(record + 0x80);
        shownScore = *(s32 *)(record + 0x10C) - (s32)(lastAddScore * remainingFrac);
    }
    notifyScoreOverlayUpdate(GetPlayerCarIndex(playerIndex), shownScore);
}

extern "C" s32 hudDrawFormatted(void *, void *, const char *, f64, ...);
extern "C" char lbl_8032CA48[];
extern "C" char lbl_8032CA58[];
#pragma push
#pragma scheduling invalid_target
/* When one axis delta is in range and the other is out of range, looks up "missed_start"/"missed_end" items and reports squared magnitude. */
/* Zone-HUD stage: if a zone window's axis delta is out of range, look up the "missed_start"/"missed_end" items and report the window ratio squared. */ extern "C" void checkMissedZoneWindow(void *obj, void *unused, void *boundsPtr) {
    class Item {
    public:
        virtual void d0();
        virtual void *lookup(void *);
    };
    struct Bounds {
        u8 pad[0xA0];
        volatile f32 low0;
        volatile f32 high0;
        volatile f32 low1;
        volatile f32 high1;
    };
    Bounds *bounds = (Bounds *)boundsPtr;
    f32 axis1Delta = getGameElapsedSeconds((void *)&bounds->low1) - bounds->high1;
    s32 missed = 0;
    if (axis1Delta >= kZeroScalar) {
        if (axis1Delta < bounds->low1)
            missed = 1;
    }
    if (missed == 0) {
        f32 axis0Delta = getGameElapsedSeconds((void *)&bounds->low0) - bounds->high0;
        missed = 0;
        if (axis0Delta >= kZeroScalar) {
            if (axis0Delta < bounds->low0)
                missed = 1;
        }
        if (missed != 0) {
            void *missedStartItem = ((Item *)*(void **)((char *)obj + 0x54))->lookup(lbl_8032CA48);
            void *missedEndItem = ((Item *)*(void **)((char *)obj + 0x54))->lookup(lbl_8032CA58);
            f32 windowRatio = getTimerFraction((f32 *)&bounds->low0);
            hudDrawFormatted(missedStartItem, missedEndItem, (const char *)*(s32 *)((char *)missedStartItem + 0x1C), (f64)(windowRatio * windowRatio));
        }
    }
}

#pragma processor 750
#pragma push
#pragma optimize level=4
#pragma scheduling invalid_target
extern void drawLerpedIcon(s32, s32, s32, s32, s32, f32);
extern f32 lbl_805614C4;
extern f32 getTimerFraction(f32 *);
extern f32 getCurrentGameTime(void);
#pragma processor 750
#pragma processor 750
#pragma push
#pragma optimize level=4
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Per-frame update of a queued string item: once its time window elapses, copy its three string states, adjust their positions, and hand the interpolated pair to the draw list. */ extern "C" void updateQueuedStringItem(void *obj, void *index, void *item) {
    /* Per-frame update of one queued string item: when its time window has
     * elapsed, hand its string states to the draw list. */
    struct VString { virtual void d0(); virtual void d1(); virtual u8 *get(const char *); };
    u8 *base = zoneHudLayout;
    f32 temp_f1 = getGameElapsedSeconds((u8 *)item + 0xD8) - *(f32 *)((u8 *)item + 0xDC);
    unsigned var_r0 = 0;
    void *temp_r29;
    register void *temp_r28;
    void *temp_r3;
    if ((temp_f1 >= kZeroScalar) && (temp_f1 < *(f32 *)((u8 *)item + 0xD8))) {
        var_r0 = 1;
    }
    if (var_r0) {
        getTimerFraction((f32 *)((u8 *)item + 0xD8));
        temp_r28 = ((VString *)*(void **)((u8 *)obj + 0x54))->get((const char *)(base + 0x3B0));
        temp_r29 = ((VString *)*(void **)((u8 *)obj + 0x54))->get((const char *)(base + 0x448));
        temp_r3 = ((VString *)*(void **)((u8 *)obj + 0x54))->get((const char *)(base + 0x3A0));
        if ((temp_r28 != NULL) && (temp_r29 != NULL) && (temp_r3 != NULL)) {
            u8 sp58[0x28];
            u8 sp30[0x28];
            u8 sp8[0x28];
            unsigned int a8, a4, b8, b4, c8, c4;
            *(s32 *)sp58 = *(s32 *)temp_r28;
            a4 = *(s32 *)((u8 *)temp_r28 + 4);
            a8 = *(s32 *)((u8 *)temp_r28 + 8);
            *(s32 *)(sp58 + 4) = a4;
            *(s32 *)(sp58 + 8) = a8;
            *(s32 *)(sp58 + 0xC) = *(s32 *)((u8 *)temp_r28 + 0xC);
            *(f32 *)(sp58 + 0x10) = *(f32 *)((u8 *)temp_r28 + 0x10);
            *(f32 *)(sp58 + 0x14) = *(f32 *)((u8 *)temp_r28 + 0x14);
            *(f32 *)(sp58 + 0x18) = *(f32 *)((u8 *)temp_r28 + 0x18);
            *(f32 *)(sp58 + 0x1C) = *(f32 *)((u8 *)temp_r28 + 0x1C);
            *(f32 *)(sp58 + 0x20) = *(f32 *)((u8 *)temp_r28 + 0x20);
            *(f32 *)(sp58 + 0x24) = *(f32 *)((u8 *)temp_r28 + 0x24);
            *(s32 *)sp30 = *(s32 *)temp_r29;
            b4 = *(s32 *)((u8 *)temp_r29 + 4);
            b8 = *(s32 *)((u8 *)temp_r29 + 8);
            *(s32 *)(sp30 + 4) = b4;
            *(s32 *)(sp30 + 8) = b8;
            *(s32 *)(sp30 + 0xC) = *(s32 *)((u8 *)temp_r29 + 0xC);
            *(f32 *)(sp30 + 0x10) = *(f32 *)((u8 *)temp_r29 + 0x10);
            *(f32 *)(sp30 + 0x14) = *(f32 *)((u8 *)temp_r29 + 0x14);
            *(f32 *)(sp30 + 0x18) = *(f32 *)((u8 *)temp_r29 + 0x18);
            *(f32 *)(sp30 + 0x1C) = *(f32 *)((u8 *)temp_r29 + 0x1C);
            *(f32 *)(sp30 + 0x20) = *(f32 *)((u8 *)temp_r29 + 0x20);
            *(f32 *)(sp30 + 0x24) = *(f32 *)((u8 *)temp_r29 + 0x24);
            *(s32 *)sp8 = *(s32 *)temp_r3;
            c4 = *(s32 *)((u8 *)temp_r3 + 4);
            c8 = *(s32 *)((u8 *)temp_r3 + 8);
            *(s32 *)(sp8 + 4) = c4;
            *(s32 *)(sp8 + 8) = c8;
            *(s32 *)(sp8 + 0xC) = *(s32 *)((u8 *)temp_r3 + 0xC);
            *(f32 *)(sp8 + 0x10) = *(f32 *)((u8 *)temp_r3 + 0x10);
            *(f32 *)(sp8 + 0x14) = *(f32 *)((u8 *)temp_r3 + 0x14);
            *(f32 *)(sp8 + 0x18) = *(f32 *)((u8 *)temp_r3 + 0x18);
            *(f32 *)(sp8 + 0x1C) = *(f32 *)((u8 *)temp_r3 + 0x1C);
            *(f32 *)(sp8 + 0x20) = *(f32 *)((u8 *)temp_r3 + 0x20);
            *(f32 *)(sp8 + 0x24) = *(f32 *)((u8 *)temp_r3 + 0x24);
            renderRectToTopLeft(sp30);
            renderRectToTopLeft(sp58);
            if (*(s32 *)((u8 *)item + 0x60) > 0) {
                f32 delta = getCurrentGameTime() - *(f32 *)((u8 *)item + 0xDC);
                f32 x = *(f32 *)((u8 *)item + 0xD8);
                f32 scaled = x * kHalfScalar;
                f32 ratio = ((delta - kZeroScalar)) / (scaled - kZeroScalar);
                f32 v = lbl_805614AC;
                v = (v < ratio) ? v : ratio;
                v = (v > kZeroScalar) ? v : kZeroScalar;
                drawLerpedIcon((s32)sp58, (s32)sp8, -1, 0xFFFFFF, *(s32 *)((u8 *)obj + 0xAC), kZeroScalar + (v * lbl_805614AC));
                delta = getCurrentGameTime() - *(f32 *)((u8 *)item + 0xDC);
                x = *(f32 *)((u8 *)item + 0xD8);
                scaled = x * kHalfScalar;
                ratio = (delta - scaled) / (x - scaled);
                v = lbl_805614AC;
                v = (v < ratio) ? v : ratio;
                v = (v > kZeroScalar) ? v : kZeroScalar;
                drawLerpedIcon((s32)sp30, (s32)sp8, -1, 0xFFFFFF, *(s32 *)((u8 *)obj + 0xAC), kZeroScalar + (v * lbl_805614AC));
            } else {
                f32 ratio = lbl_805614C4 * getTimerFraction((f32 *)((u8 *)item + 0xD8));
                f32 v = lbl_805614AC;
                v = (v < ratio) ? v : ratio;
                v = (v > kZeroScalar) ? v : kZeroScalar;
                drawLerpedIcon((s32)sp30, (s32)sp8, -1, 0xFFFFFF, *(s32 *)((u8 *)obj + 0xAC), v);
            }
        }
    }
}
extern "C" void drawGateStarArt(void *, int, void *);
#pragma scheduling on
/* One stage of the zone-HUD draw pass outside active gameplay: select this
 * player's 0x12C-byte record, apply the nine setup helpers, and in sudden-death
 * mode draw its effect when the HUD's scene object has one. */
extern "C" void drawZoneHudPlayer(void *hud, int playerIndex) {
    /* One stage of the zone-HUD draw pass, run for each player while gameplay is
       not active: select this player's 0x12C-byte record out of the HUD's table,
       run the nine per-record setup helpers, and in sudden-death mode also draw
       the record's effect when the HUD's scene object has one. */
    extern char lbl_8032CA64[];
    class VObj { public: virtual void d0(); virtual void d1(); virtual int check(const char *); };
    struct Ent { char pad[0x12C]; };
    void *playerRecord;
    void *scene;
    int effect;
    int recordIndex = GetPlayerCarIndex(playerIndex);
    Ent *records = *(Ent **)((char *)hud + 0xB8);
    playerRecord = records + recordIndex;
    if (((int (*)(int))isActiveGameplay)(playerIndex) == 0) {
        drawZoneHudGauge(hud, (void *)playerIndex, playerRecord);
        ((void (*)(void *, void *, void *))zoneHudNoopStage)(hud, (void *)playerIndex, playerRecord);
        fn_8013F580(hud, (void *)playerIndex, playerRecord);
        drawGateStarArt(hud, playerIndex, playerRecord);
        ((void (*)(void *, void *, void *))fn_8013FDB0)(hud, (void *)playerIndex, playerRecord);
        fn_8013F918(hud, (void *)playerIndex, playerRecord);
        updateScoreHudCountup(hud, playerIndex, (unsigned char *)playerRecord);
        updateQueuedStringItem(hud, (void *)playerIndex, playerRecord);
        checkMissedZoneWindow(hud, (void *)playerIndex, playerRecord);
        if (suddenDeathModeActive != 0) {
            scene = *(void **)((char *)hud + 0x54);
            effect = ((VObj *)scene)->check(lbl_8032CA64);
            if (effect != 0)
                drawArtPanel((void *)effect, (void *)-1, *(int *)((char *)hud + 0xA0));
        }
    }
}
extern "C" void fn_80140B98(const void *arg0, const void *arg1, s32 arg2) {
    const f32* p = (const f32*)arg1;
    Vec m[4];
    Vec mid;
    f32 z1 = p[5];
    f32 z0 = p[2];
    f32 y1 = p[4];
    f32 y0 = p[1];
    f32 x1 = p[3];
    f32 x0 = p[0];
    f32 k = 0.5f;
    mid.z = z0 + k * (z1 - z0);
    mid.y = y0 + k * (y1 - y0);
    mid.x = x0 + k * (x1 - x0);
    m[3].x = mid.x;
    m[3].y = mid.y;
    m[3].z = mid.z;
    m[0].x = x0 - x1;
    m[0].y = y0 - y1;
    m[0].z = z0 - z1;
    PSVECNormalize(&m[0], &m[0]);
    m[1].x = kZeroScalar;
    m[1].y = lbl_805614AC;
    m[1].z = kZeroScalar;
    PSVECCrossProduct(&m[0], &m[1], &m[2]);
    f32 denom = lbl_80561584;
    f32 scale = PSQUATMultiply((void*)arg1, (u8*)arg1 + 0xC) / denom;
    m[0].x *= scale;
    m[0].y *= scale;
    m[0].z *= scale;
    m[1].x *= scale;
    m[1].y *= scale;
    m[1].z *= scale;
    m[2].x *= scale;
    m[2].y *= scale;
    m[2].z *= scale;
    m[3].y = p[8];
    MRModel_SubmitInstanceAt(*(u32*)((u8*)arg0 + 0xB4), m, -1, arg2);
}

#pragma scheduling reset
#pragma pop
extern "C" void fn_8013EB30(void *);

extern "C" void drawPointBillboards(void *, s32, s32, s32);
struct StageVec {
    f32 *buf;
    s32 idx;
    s32 cap;
    f32 storage[96];
    inline StageVec() {
        buf = storage;
        cap = 32;
        idx = 0;
    }
    inline ~StageVec() {
        buf = 0;
        idx = 0;
        cap = 0;
    }
};
// fn_80140D1C: processes array items, flushing buffer to drawPointBillboards when item[0x1E] set, or stores to dst
#pragma push
#pragma dont_inline off
#pragma inline_depth(8)
#pragma opt_propagation on
#pragma opt_common_subs on
#pragma optimize_for_size on
#pragma scheduling on
extern "C" void fn_80140D1C(void *arg0, void *arg1, void *arg2)
{
  s32 i;
  s32 count;
  u8 *item;
  f32 *dst;

  fn_8013EB30(arg0);
  count = (*((s32 *) (((u8 *) arg1) + 4))) - 1;
  s32 off;
  StageVec st;
  for (off = count * 8; count >= 0; count--, off -= 8)
  {
    u8 *arr = (u8 *)(*((void **) arg1));
    item = *((u8 **) (arr + off));
    if (item[0x1E])
    {
      if (st.idx > 0)
      {
        drawPointBillboards(((u8 *) arg0) + 0x280, (s32) st.buf, st.idx, *((s32 *) (((u8 *) arg0) + 0x288)));
        st.idx = 0;
      }
      fn_80140B98(arg0, *((u8 **) (arr + off)), 2);
    }
    else
    {
      dst = &st.buf[st.idx++ * 3];
      dst[0] = *((f32 *) item);
      dst[1] = *((f32 *) (item + 4));
      dst[2] = *((f32 *) (item + 8));
      item = *((u8 **) (arr + off));
      dst = &st.buf[st.idx++ * 3];
      dst[0] = *((f32 *) (item + 0xC));
      dst[1] = *((f32 *) (item + 0x10));
      dst[2] = *((f32 *) (item + 0x14));
    }
  }

  if (st.idx > 0)
  {
    drawPointBillboards(((u8 *) arg0) + 0x280, (s32) st.buf, st.idx, *((s32 *) (((u8 *) arg0) + 0x288)));
    st.idx = 0;
  }
  TimeBonusRingBuf *rb = (TimeBonusRingBuf *)(((u8 *)arg0) + 0xC0);
  for (i = 0; rb->peek(i) != 0; i++)
  {
    fn_80140B98(arg0, *(void **)(rb->peek(i) + 8), 4);
  }
}
#pragma pop
/* One update of a row of the results overlay (the panel at owner+0x134) for the
 * item record it shows.  It refreshes the row's text fields - the record's
 * three bonus parts (+0x10, +0x14, +0x18) summed at +0x30, the time bonus at
 * +0xb2 as a mm:ss time and its label at +0x58 (both blank when the row's
 * no-bonus flag is set, otherwise the label is the localized
 * "ResultsOverlay:TIME_BONU" message), the mode at +0x6c, the total score at
 * +0x80, the score without the bonus at +0x9e, and the rank name the total
 * falls into at +0x94 ("-" when it falls into none).  While the record still
 * reports a bonus the shown value counts up from 0 to it over one second, the
 * remaining bonus counting down beside it; the animation starts the first time
 * the row is drawn.  The row's stage field then walks 0..4, driving the row's
 * ArtAnim animation (its manager at +0xc, index at +0x108) and its widgets:
 * start the animation and show the bonus and label widgets (0), pause the
 * animation once the row's own bonus field (+0x114) appeared (1), resume it
 * with the ready widget (2) and pause it again once the row's done flag
 * (+0x118) is set (3).  The animation manager is advanced afterwards, and the
 * row reports whether it is still running. */
/* Update one row of the results overlay panel: refresh its text fields (bonus parts, time bonus, mode, total/base score, rank name) and advance its stage/animation. */ extern "C" u32 updateResultsOverlayRow(void *panel, void *item) {
#define formatInt boundedSprintf
#define formatScore formatGroupedInt
#define formatTimeMMSS formatTime
#define loadMessage initLocalizedMessage
#define refreshMessage resolveLocalizedMessage
#define rankIndexForScore getGradeRank
#define animStart startArtAnim
#define animPause pauseArtAnim
#define animResume resumeArtAnim
#define animAdvance advanceAnimPlayer
#define fmtInt lbl_80559D6C
#define emptyStr lbl_80559D80
#define dashStr lbl_80559D84
#define zeroF kZeroScalar
#define oneF lbl_805614AC
#define bonusBaseF kHalfScalar
#define gameTimeNow sCurrentGameTime
#define msgLoadedFlag lbl_8055E1C8
#define messageMgr lbl_8042FB78
#define timeBonusMsgId lbl_8032CA74
#define messageTypeTag cacheGeneration
    u8 *row = (u8 *)panel, *record = (u8 *)item;
    f32 startTime, gameTime, sinceStart, elapsed, progress;
    if (*(s32 *)(row+0xc)==0) return 0; /* no animation manager: no row */
    s32 mode=*(s32 *)(record+0x110);
    s32 totalScore=*(s32 *)(record+0x88);
    s32 timeBonus=*(s32 *)(record+0x114);
    s32 counted=0, remaining=timeBonus;
    s32 partA=*(s32 *)(record+0x10);
    s32 partB=*(s32 *)(record+0x14);
    s32 partC=*(s32 *)(record+0x18);
    s32 parts=partA+partB;
    parts+=partC;
    formatInt(row+0x30,0x14,&fmtInt,parts); /* "%d" */
    if(timeBonus!=0) {
        /* animate the bonus counting up over the second after the row started */
        startTime=*(f32 *)(row+4);
        if(*(f32 *)(row+4)>zeroF) { /* 0.0f: not started yet */
            gameTime=gameTimeNow;
            progress=oneF; /* 1.0f: the animation's length */
            sinceStart=gameTime-startTime;
            elapsed=sinceStart-zeroF;
            elapsed=elapsed/progress;
            progress=(progress<elapsed) ? progress : elapsed;
            progress=(progress>zeroF) ? progress : zeroF;
            counted=(s32)(zeroF+progress*((bonusBaseF+(f32)timeBonus)-zeroF));
            remaining=timeBonus-counted;
        }
    }
    formatInt(row+0x44,0x14,&fmtInt,counted);
    if(row[0x10]) {
        /* no time bonus for this row: blank its value and its label */
        {char c; char *src=emptyStr; long len=0x14; char *dst=(char*)row+0xb2;
       goto copy0;
check0: if (--len>0) goto copy0; dst[-1]=0; goto done0;
copy0: c=*src++; *dst++=c; if ((signed char)c==0) goto done0; goto check0;
done0:;}
        {char c; char *src=emptyStr; long len=0x14; char *dst=(char*)row+0x58;
       goto copy1;
check1: if (--len>0) goto copy1; dst[-1]=0; goto done1;
copy1: c=*src++; *dst++=c; if ((signed char)c==0) goto done1; goto check1;
done1:;}
    } else {
        if(!msgLoadedFlag){loadMessage(messageMgr,timeBonusMsgId);msgLoadedFlag=1;}
        formatTimeMMSS(row+0xb2,0x14,2,(f32)remaining); /* the bonus as mm:ss */
        if(*(u32 *)(messageMgr+8)!=messageTypeTag)refreshMessage(messageMgr);
        {char c; char *src=*(char **)(messageMgr+4); long len=0x14; char *dst=(char*)row+0x58;
       goto copy2;
check2: if (--len>0) goto copy2; dst[-1]=0; goto done2;
copy2: c=*src++; *dst++=c; if ((signed char)c==0) goto done2; goto check2;
done2:;}
    }
    formatInt(row+0x6c,0x14,&fmtInt,mode);
    formatScore(row+0x80,0x14,totalScore);
    formatScore(row+0x9e,0x14,totalScore-timeBonus);
    if(rankIndexForScore(totalScore)!=-1) {
        /* the rank name of the band rankIndexForScore just returned the index of */
        {char c; char *src=(char *)__AXGetStackHead(); long len=10; char *dst=(char*)row+0x94;
       goto copy3;
check3: if (--len>0) goto copy3; dst[-1]=0; goto done3;
copy3: c=*src++; *dst++=c; if ((signed char)c==0) goto done3; goto check3;
done3:;}
    } else {
        {char c; char *src=&dashStr; long len=10; char *dst=(char*)row+0x94; /* "-" */
       goto copy4;
check4: if (--len>0) goto copy4; dst[-1]=0; goto done4;
copy4: c=*src++; *dst++=c; if ((signed char)c==0) goto done4; goto check4;
done4:;}
    }
    if(*(s32 *)(row+0x10c))row[8]=0;
    switch(*(s32 *)row) {
    case 0: /* first frame: start the animation and show the row's widgets */
        animStart(*(s32 *)(row+0xc),*(s32 *)(row+0x108));
        if(strlen((char *)row+0xee)) {
            u8 *widget=*(u8 **)(row+0x2c);
                if(widget && !widget[0x19]){widget[0x49]=1;widget[0x4b]=0;widget[0x4a]=0;}
        } else {
            u8 *widget=*(u8 **)(row+0x28);
            if(widget && !widget[0x19]){widget[0x49]=1;widget[0x4b]=0;widget[0x4a]=0;}
        }
        if(timeBonus>0) {
            u8 *widget=*(u8 **)(row+0x14);
            if(widget){widget[0x49]=1;widget[0x4b]=0;widget[0x4a]=0;}
        } else {
            u8 *widget=*(u8 **)(row+0x18);
            if(widget){widget[0x49]=1;widget[0x4b]=0;widget[0x4a]=0;}
        }
        *(s32 *)row=1;
        break;
    case 1:
        if(*(s32 *)(row+0x110) && *(f32 *)(row+4)<zeroF) *(f32 *)(row+4)=gameTimeNow;
        if(*(s32 *)(row+0x110)==2 && !row[0x20]) {
            u8 *widget=*(u8 **)(row+0x1c);
            row[0x20]=1;
            if(widget){widget[0x49]=1;widget[0x4b]=0;widget[0x4a]=0;}
        }
        if(*(s32 *)(row+0x114)) {
            animPause(*(s32 *)(row+0xc),*(s32 *)(row+0x108));
            *(s32 *)row=2;
        }
        break;
    case 2:
        if(row[9]) {
            animResume(*(s32 *)(row+0xc),*(s32 *)(row+0x108));
            u8 *widget=*(u8 **)(row+0x24);
            if(widget){widget[0x49]=1;widget[0x4b]=0;widget[0x4a]=0;}
            *(s32 *)row=3;
        }
        break;
    case 3:
        if(*(s32 *)(row+0x118)) {
            animPause(*(s32 *)(row+0xc),*(s32 *)(row+0x108));
            *(s32 *)row=4;
        }
        break;
    case 4:
        break;
    }
    animAdvance(*(s32 *)(row+0xc));
    return *(s32 *)row!=4;
#undef formatInt
#undef formatScore
#undef formatTimeMMSS
#undef loadMessage
#undef refreshMessage
#undef rankIndexForScore
#undef animStart
#undef animPause
#undef animResume
#undef animAdvance
#undef fmtInt
#undef emptyStr
#undef dashStr
#undef zeroF
#undef oneF
#undef bonusBaseF
#undef gameTimeNow
#undef msgLoadedFlag
#undef messageMgr
#undef timeBonusMsgId
#undef messageTypeTag
}
#pragma pop

/* Zone system's bootstrap entry point: the game/menu init sequence
 * (InitGameMenuSubsystems in src/game/game_menu_init.c) calls it with no arguments where
 * each subsystem sets itself up, and its pair zoneMasterTeardownStub is called from the
 * matching teardown (ShutdownGameMenuSubsystems).  Both bodies are empty -- the zone system
 * is really built by ZoneMaster_Create -- so this compiles to a bare 'blr'
 * and the call site keeps it in the build. */
/* Empty zone-system init entry called by InitGameMenuSubsystems; the real zone system is built by ZoneMaster_Create. */ extern "C" void zoneMasterInitStub(void) {

}

/* Zone system's teardown pair to zoneMasterInitStub: called with no arguments from the
 * game/menu shutdown sequence (ShutdownGameMenuSubsystems) right after raceResultsTeardownStub.  The body
 * is empty -- the zone system is really torn down elsewhere -- so this compiles
 * to a bare 'blr'. */
/* Empty zone-system teardown stub; the zone system is really torn down elsewhere. */ extern "C" void zoneMasterTeardownStub(void) {

}

extern "C" char lbl_8032CA94[];
extern "C" void *fn_8013D2C4(void *, void *);
/* RealName: ZoneMaster_Create
 * Allocates a 0x298-byte object tagged "ZoneMaster" and initializes it with
 * fn_8013D2C4 when allocation succeeds.
 */
/* Allocate a 0x298-byte ZoneMaster-tagged object and initialize it from src when allocation succeeds. */ extern "C" void createZoneMaster(void *src) {
#define sZoneMasterTag lbl_8032CA94
#define ZoneMaster_Alloc operatorNew
#define ZoneMaster_Init fn_8013D2C4
    void **zoneMaster = ZoneMaster_Alloc(0x298, sZoneMasterTag);
    if (zoneMaster != 0) {
        ZoneMaster_Init(zoneMaster, src);
    }
#undef sZoneMasterTag
#undef ZoneMaster_Alloc
#undef ZoneMaster_Init
}

extern "C" char lbl_8032CAA0[];
extern "C" char lbl_8032CAB0[];
extern "C" void *RegisterTextureByName(const char *, s32);
/* ZoneTextures::init -- load the zone system's two effect textures by name
 * through the texture manager (RegisterTextureByName(path, type) opens a ".tex" in the
 * 0x200-entry texture table) and keep the slots it hands back; returns the
 * pair. ZoneMaster owns one at +0x280, createZoneEffectsManager's object one at +0xA14. */
extern "C" void *loadZoneEffectTextures(void *self) {
    #define LoadTexture RegisterTextureByName
    #define zoneLiteTexName lbl_8032CAA0
    #define zoneGlowTexName lbl_8032CAB0
    ZoneTextures *textures = (ZoneTextures *)self;
    textures->liteTex = LoadTexture(zoneLiteTexName, 0);
    textures->glowTex = LoadTexture(zoneGlowTexName, 0);
    #undef LoadTexture
    #undef zoneLiteTexName
    #undef zoneGlowTexName
    return self;
}

extern "C" void *__dt__Q210JASDrumSet5TPercFv(void *arg0, s32 arg1) {
    /* JASDrumSet::TPerc destructor (scalar deleting): release the two owned
     * sound/velocity resources at +0x0 and +0x4 via releaseTextureRef, then free
     * this object with mode 3 (fn_80128668) when arg1 > 0. */
    void *self = arg0;

    if (self != 0) {
        releaseTextureRef(*(s32 *)self);
        releaseTextureRef(*(s32 *)((u8 *)self + 4));
        if (arg1 > 0) ((void (*)(void *))fn_80128668)(self);
    }
    return arg0;
}

extern "C" void fn_802A96E8(s32, s32, s32, s32, s32, void *);
/* Flush a buffer of point positions to the billboard draw routine, passing the two camera handles stored at +0/+4 of the params block and the block itself. */ extern "C" void drawPointBillboards(void *params, s32 points, s32 count, s32 color) {
    /* Flush a buffer of point positions to fn_802A96E8, passing the two camera
     * handles stored at +0/+4 of the params block and the block itself. */
    fn_802A96E8(points, count, color, *(s32 *)((char *)params + 0), *(s32 *)((char *)params + 4), params);
}

extern "C" u8 *getItemRecord(void *, s32);
extern "C" s32 entryGateAlwaysOpen(void);
extern "C" s32 ringBufPeek(TimeBonusRingBuf *, s32);
extern "C" void startTimer(void *);
extern "C" s32 isTimerRunning(void *);
extern "C" u8 *getCurrentZoneEntry(u8 *);
extern "C" void fn_801421C84(void *, s32);
extern "C" f32 floatMax(f32, f32);
extern "C" f32 floatMin(f32, f32);
extern "C" void updateCarEntryState(void *);
extern "C" void updateRecordTimeBonus(void *, void *);
extern "C" s32 testCheckpointCrossing(void *, s32);
extern "C" s32 getEntryInfoValue(s32);
extern "C" void setZoneEntryFirstWord(void *, s32);
extern "C" u32 updateResultsOverlayRow(void *, void *);
extern "C" void updateRecordTotalScore(void *, s32);
extern "C" f32 floorFloat(f32);
extern "C" void setChallengeCompleteTexts(char *);
extern "C" void setChallengeTimedOutText(char *);
extern "C" s32 hasElapsedAtLeastOneSecond(f32 *, f32);
extern "C" void *ringBufPop(TimeBonusRingBuf *);
extern "C" s32 isNearlyZero(f32);
extern "C" u8 isSoundObjectPlaying(void *);
extern "C" s32 suddenDeathAdjustLevel(void *, f32);
extern "C" s32 isSpinning(void *);
extern "C" void resetZoneEntryCounters(void *);
extern "C" ZoneState28 getZoneState28Copy(ZoneState28);
extern "C" s32 advanceToNextZone(void *);
extern "C" void recordCarEntryCheckpoint(void *);
extern "C" s32 getZoneEntryBonusScore(void *, s32);
extern "C" s32 getTimeBonusScore(void *, void *);
extern "C" void invalidateWidget(void *);
extern "C" void setSoundObjectVolume2(void *, f32);
extern "C" s32 clampS32(s32, s32, s32);
extern "C" s32 ringBufCount(TimeBonusRingBuf *);
extern "C" void *ringBufPushSlot(void *);
extern "C" void *nextArrayItemWrapped(void *, void *);
extern "C" void initCarEntryFromModel(void *, u8 *);
extern "C" u8 *findCarNextCheckpoint(u8 *, s32);
extern "C" f32 getCurrentGameTime(void);
extern "C" f32 kZeroScalar, kHalfScalar, timeBonusCap, k6Point75Seconds;
extern "C" u8 suddenDeathModeActive;
extern "C" u8 gTimeBonusParams[];
#pragma scheduling on
/** Per-frame update of the challenge manager.  Fires the intro flag once the
 * green-flag countdown drops below the threshold, then - while the manager's
 * v9 gate is clear - walks every enabled, unfinished challenge record: spawns
 * its car at the next checkpoint node when missing, advances it through
 * checkpoints (banking time bonuses through the +0xC0 ring buffer), decays its
 * timer and finishes records that ran out of time, passed the last zone or
 * were skipped, with the award and results-overlay texts.  Otherwise it counts
 * the results-overlay delay (+0x250) down and refreshes its row at zero. */
extern "C" void updateChallengeManager(char *manager) {
    u8 *volumeTable;
    u8 *bonusParams;
    s32 noZonesLeft;
    u8 *entry;
    s32 i;
    u8 *self = (u8 *)manager;
    f32 greenFlagTime = getGreenFlagTimeRemaining();
    if (*(u8 *)(self + 0x258) == 0 && greenFlagTime < k6Point75Seconds) {
        *(u8 *)(self + 0x258) = 1;
        if (*(void **)(self + 0x254) != 0 && isSceneActive() == 0) {
            u8 *scene = *(u8 **)(self + 0x254);
            scene[0x49] = 1;
            scene[0x4B] = 0;
            scene[0x4A] = 0;
        }
    }
    if (((ChallengeManagerVTable *)self)->v9() == 0) {
        f32 zero = kZeroScalar;
        f32 now;
        f32 decayRate = timeBonusDecayPerFrame;
        bonusParams = gTimeBonusParams;
        volumeTable = bonusBankVolumeLevels;
        for (i = 0; i < *(s32 *)(self + 0xBC); i++) {
            entry = getItemRecord(self, i);
            now = getCurrentGameTime();
            if (*(u8 *)(entry + 0x118) != 0 && *(s32 *)(entry + 0x11C) != 1) {
                if (getGreenFlagTimeRemaining() <= zero) {
                    if (((s32 (*)(void *, f32))entryGateAlwaysOpen)(self, now) == 0 && *(void **)(entry + 0x104) == 0 && getEntryInfoValue(i) > 0) {
                        *(void **)(entry + 0x104) = findCarNextCheckpoint((u8 *)self, i);
                        initCarEntryFromModel(entry, (u8 *)getRegisteredObject(i));
                    }
                    noZonesLeft = 0;
                    if (*(void **)(entry + 0x104) != 0) {
                        if (*(f32 *)(entry + 0x84) < zero)
                            *(f32 *)(entry + 0x84) = now;
                        if (*(u8 *)(*(u8 **)(entry + 0x104) + 0x1E) != 0) {
                            switch (testCheckpointCrossing(entry, i)) {
case 0: break;

                            case 1:
                                *(void **)(entry + 0x104) = nextArrayItemWrapped(self, *(void **)(entry + 0x104));
                                break;
                            case 2: {
                                void *rec = ringBufPushSlot(self + 0xC0);
                                *(f32 *)((u8 *)rec + 4) = *(f32 *)(bonusParams + 0x38);
                                *(f32 *)((u8 *)rec + 0) = now;
                                *(void **)((u8 *)rec + 8) = *(void **)(entry + 0x104);
                                *(s32 *)(entry + 0x110) = *(s32 *)(entry + 0x110) + 1;
                                *(s32 *)(entry + 0x10C) = *(s32 *)(entry + 0x10C) + 1;
                                *(void **)(entry + 0x104) = nextArrayItemWrapped(self, *(void **)(entry + 0x104));
                                s32 volumeIndex = clampS32(ringBufCount((TimeBonusRingBuf *)(self + 0xC0)) - 1, 0, 4);
                                setSoundObjectVolume2((void *)*(s32 *)(self + 0x274), *(f32 *)(volumeTable + volumeIndex * 4));
                                invalidateWidget((void *)*(s32 *)(self + 0x274));
                                break;
                                }
                            }
                        } else {
                            switch (testCheckpointCrossing(entry, i)) {
                                                            case 0: break;

                              case 1: {
                                updateCarEntryState(entry);
                                *(f32 *)(entry + 0x108) = floatMax(floatMin(*(f32 *)(entry + 0x108), timeBonusCap), *(f32 *)(entry + 0x108) - *(f32 *)(bonusParams + 0x34));
                                *(void **)(entry + 0x104) = nextArrayItemWrapped(self, *(void **)(entry + 0x104));
                                s32 passCount = *(s32 *)(entry + 0xC);
                                *(s32 *)(entry + 0xC) = passCount + 1;
                                if (isTimerRunning(entry + 0xA8) == 0)
                                    invalidateWidget((void *)*(s32 *)(self + 0x27C));
                                if (isTimerRunning(self + 0x84) != 0)
                                    *(f32 *)(self + 0x9C) = *(f32 *)(self + 0x9C) + *(f32 *)(bonusParams + 0x34);
                                else {
                                    startTimer(self + 0x84);
                                    *(f32 *)(self + 0x9C) = *(f32 *)(bonusParams + 0x34);
                                }
                                break;
                            }
                            case 2: {
                                if (*(s32 *)(entry + 0xE8) == *(s32 *)(entry + 0x100) && getTimeBonusScore(self, entry) == getZoneEntryBonusScore(self, *(s32 *)(self + 0x68))) {
                                    *(s32 *)(entry + 0x100) = *(s32 *)(entry + 0x100) + 1;
                                } else {
                                    if (*(s32 *)(entry + 0x100) > 0)
                                        startTimer(entry + 0xD0);
                                    *(s32 *)(entry + 0x100) = 0;
                                }
                                recordCarEntryCheckpoint(entry);
                                updateRecordTimeBonus(self, entry);
                                if (*(s32 *)(entry + 0xE8) == *(s32 *)(bonusParams + 4)) {
                                    s32 nodeSkip = (s32)((u8 *)*(void **)(entry + 0x104) - *(u8 **)(getCurrentZoneEntry(self) + 4)) / 36;
                                    noZonesLeft = advanceToNextZone(self) == 0;
                                    if (*(s32 *)(entry + 0x100) == *(s32 *)(bonusParams + 4)) {
                                        s32 fc = *(s32 *)(entry + 0xFC);
                                        *(s32 *)(entry + 0xFC) = fc + 1;
                                        startTimer(self + 0x74);
                                    }
                                    ((void (*)(void *, void *))getZoneState28Copy)(entry + 0x64, entry + 0x48);
                                    invalidateWidget((void *)*(s32 *)(self + 0x278));
                                    resetZoneEntryCounters(entry);
                                    *(void **)(entry + 0x104) = (void *)(*(u8 **)(getCurrentZoneEntry(self) + 4) + nodeSkip * 0x24);
                                    *(void **)(entry + 0x104) = nextArrayItemWrapped(self, *(void **)(entry + 0x104));
                                } else {
                                    *(void **)(entry + 0x104) = nextArrayItemWrapped(self, *(void **)(entry + 0x104));
                                    invalidateWidget((void *)*(s32 *)(self + 0x270));
                                }
                                f32 entryTimeScale = *(f32 *)(getCurrentZoneEntry(self) + 8);
                                f32 timeBonus = *(f32 *)(bonusParams + 0x28) * entryTimeScale;
                                *(f32 *)(entry + 0x108) = *(f32 *)(entry + 0x108) + timeBonus;
                                if (isTimerRunning(self + 0x7C) != 0)
                                    *(f32 *)(self + 0x98) = *(f32 *)(self + 0x98) + timeBonus;
                                else {
                                    startTimer(self + 0x7C);
                                    *(f32 *)(self + 0x98) = timeBonus;
                                }
                                break;
                            }
                            }
                        }
                        f32 spinFloor = isSpinning((u8 *)getRegisteredObject(i)) != 0 ? kHalfScalar : kZeroScalar;
                        *(f32 *)(entry + 0x108) = floatMax(spinFloor, *(f32 *)(entry + 0x108) - decayRate);
                        if (suddenDeathAdjustLevel(entry, negTimeBonusDecayPerFrame) == 0 && ((s32 (*)(void *))isSoundObjectPlaying)((void *)*(s32 *)(self + 0x27C)) == 0)
                            invalidateWidget((void *)*(s32 *)(self + 0x27C));
                        if (suddenDeathModeActive == 0 && isNearlyZero(*(f32 *)(entry + 0x108)) != 0)
                            *(f32 *)(entry + 0x94) = zero;
                        if (ringBufPeek((TimeBonusRingBuf *)(self + 0xC0), 0) != 0) {
                            while (ringBufPeek((TimeBonusRingBuf *)(self + 0xC0), 0) != 0 &&
                                   hasElapsedAtLeastOneSecond((f32 *)ringBufPeek((TimeBonusRingBuf *)(self + 0xC0), 0), now) != 0) {
                                f32 bonusAdd = *(f32 *)((u8 *)ringBufPeek((TimeBonusRingBuf *)(self + 0xC0), 0) + 4);
                                *(f32 *)(self + 0x94) = *(f32 *)(self + 0x94) + bonusAdd;
                                ringBufPop((TimeBonusRingBuf *)(self + 0xC0));
                            }
                            if (*(f32 *)(self + 0x94) > zero)
                                startTimer(self + 0x8C);
                        } else if (isTimerRunning(self + 0x8C) == 0) {
                            *(f32 *)(self + 0x94) = zero;
                        }
                    }
                    if (isTimerRunning(self + 0x74) != 0 && isTimerRunning(self + 0x6C) != 0)
                        startTimer(self + 0x6C);
                    if (noZonesLeft != 0 || isNearlyZero(*(f32 *)(entry + 0x94)) != 0 ||
                        *(s32 *)(bonusParams + 0x14) == *(s32 *)(self + 0x68) || *(s32 *)(entry + 0x124) < 0) {
                        if (isNearlyZero(*(f32 *)(entry + 0x94)) != 0)
                            setChallengeTimedOutText((char *)(self + 0x134));
                        else
                            setChallengeCompleteTexts((char *)(self + 0x134));
                        *(s32 *)(entry + 0x11C) = 1;
                        *(f32 *)(entry + 0x120) = now;
                        *(s32 *)(entry + 0x114) = (s32)floorFloat(*(f32 *)(entry + 0x108));
                        *(s32 *)(entry + 0x10C) += *(s32 *)(entry + 0x114);
                        pushAwardIfEnabled(i, *(s32 *)(entry + 0x10C), getGradeRank(*(s32 *)(entry + 0x10C)));
                        pushAwardsRaceTimeIfEnabled(i, 1, *(f32 *)(entry + 0x108));
                        if (*(u8 *)(entry + 0x118) != 0)
                            updateRecordTotalScore(self, i);
                    }
                }
            }
            setZoneEntryFirstWord(self, i);
        }
    } else {
        f32 countdownDelta = *(f32 *)(self + 0x250) - timeBonusDecayPerFrame;
        f32 clamped = kZeroScalar;
        clamped = clamped > countdownDelta ? clamped : countdownDelta;
        *(f32 *)(self + 0x250) = clamped;
        if ((f32)__fabs((f64)(*(f32 *)(self + 0x250))) <= s_floatEpsilon[0]) {
            s32 slot = getVehicleSlotIndex(0);
            updateResultsOverlayRow(self + 0x134, (void *)(*(u8 **)(self + 0xB8) + slot * 0x12C));
        }
    }
}
/* Commit the indexed item record's running total (+0x10C) into its recorded total score field (+0x88); records live at owner+0xB8 with stride ITEM_RECORD_STRIDE. */ extern "C" void updateRecordTotalScore(void *owner, s32 index) {
    /* Refresh the indexed item record's s32 field at +0x88 from the value stored at +0x10C (records live at owner+0xB8, stride 0x12C). */
    u8 *record = *(u8 **)((u8 *)owner + 0xB8) + index * ITEM_RECORD_STRIDE;
    *(s32 *)(record + 0x88) = *(s32 *)(record + 0x10C);
}

extern "C" double floor(double);
extern "C" f32 lbl_805614AC;
extern "C" u8 *getLocalizedText(const char *);
extern "C" char lbl_80559D80[1];
extern "C" char challengeComplete1Key[];
extern "C" char challengeComplete2Key[];
extern "C" char challengeTimedOutKey[];
// Returns floor(value): the greatest integer less than or equal to value.
/* Return floor(value) as a float: widen to double, call floor(), narrow back with frsp. */ extern "C" f32 floorFloat(f32 value) {
    return floor(value);
}

#pragma push
#pragma scheduling invalid_target
/* Fill the three 20-byte text lines of a results-overlay row (+0xC6, +0xDA,
 * +0xEE): the "challenge complete" messages of both players, and an empty third
 * line, which clears the "timed out" message setChallengeTimedOutText writes
 * there. Each copy is the bounded strncpy-style loop the original compiled from. */
extern "C" void setChallengeCompleteTexts(char *arg0) {
    {
        char *complete1Src = (char *)getLocalizedText(challengeComplete1Key);
        char ch;
        long len = 20;
        char *line1 = arg0 + 0xC6;

        goto copy_a;
    check_a:
        if (--len > 0)
            goto copy_a;
        line1[-1] = 0;
        goto done_a;
    copy_a:
        ch = *complete1Src++;
        *line1++ = ch;
        if ((signed char)ch == 0)
            goto done_a;
        goto check_a;
    done_a:
        ;
    }

    {
        char *complete2Src = (char *)getLocalizedText(challengeComplete2Key);
        char ch;
        long len = 20;
        char *line2 = arg0 + 0xDA;

        goto copy_b;
    check_b:
        if (--len > 0)
            goto copy_b;
        line2[-1] = 0;
        goto done_b;
    copy_b:
        ch = *complete2Src++;
        *line2++ = ch;
        if ((signed char)ch == 0)
            goto done_b;
        goto check_b;
    done_b:
        ;
    }

    {
        char ch;
        char *emptySrc = lbl_80559D80;
        long len = 20;
        char *line3 = arg0 + 0xEE;

        goto copy_c;
    check_c:
        if (--len > 0)
            goto copy_c;
        line3[-1] = 0;
        goto done_c;
    copy_c:
        ch = *emptySrc++;
        *line3++ = ch;
        if ((signed char)ch == 0)
            goto done_c;
        goto check_c;
    done_c:
        ;
    }
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
/* Fill a results-overlay row's three 20-byte text lines with the localized
 * "challenge timed out" message at +0xEE and two empty strings at +0xC6 and +0xDA,
 * clearing the rest of the row. Each copy is the bounded strncpy-style loop the
 * original compiled from. */
extern "C" void setChallengeTimedOutText(char *row) {
    {
        char *timeoutSrc = (char *)getLocalizedText(challengeTimedOutKey);
        char ch;
        long len = 20;
        char *timeoutLine = row + 0xEE;

        goto copy_a;
    check_a:
        if (--len > 0)
            goto copy_a;
        timeoutLine[-1] = 0;
        goto done_a;
    copy_a:
        ch = *timeoutSrc++;
        *timeoutLine++ = ch;
        if ((signed char)ch == 0)
            goto done_a;
        goto check_a;
    done_a:
        ;
    }

    {
        char ch;
        char *emptySrc = lbl_80559D80;
        long len = 20;
        char *line1 = row + 0xC6;

        goto copy_b;
    check_b:
        if (--len > 0)
            goto copy_b;
        line1[-1] = 0;
        goto done_b;
    copy_b:
        ch = *emptySrc++;
        *line1++ = ch;
        if ((signed char)ch == 0)
            goto done_b;
        goto check_b;
    done_b:
        ;
    }

    {
        char ch;
        char *emptySrc = lbl_80559D80;
        long len = 20;
        char *line2 = row + 0xDA;

        goto copy_c;
    check_c:
        if (--len > 0)
            goto copy_c;
        line2[-1] = 0;
        goto done_c;
    copy_c:
        ch = *emptySrc++;
        *line2++ = ch;
        if ((signed char)ch == 0)
            goto done_c;
        goto check_c;
    done_c:
        ;
    }
}
#pragma pop
/* Return whether now - entryTime >= 1.0 (lbl_805614AC), i.e. the timestamp is at least one second old. */ extern "C" s32 hasElapsedAtLeastOneSecond(f32 *entryTime, f32 now) {
    /* Return whether value exceeds the stored baseline at baseline by at least 1.0 (lbl_805614AC). */
    return now - *entryTime >= lbl_805614AC;
}

/* ZoneMaster's ring buffer (ZoneMaster::rb, at ZoneMaster+0xC0) hands out its
 * 12-byte records oldest first: this takes the one at the read index and steps
 * the read index on. It returns 0 once head has caught up with tail, which is
 * how the caller knows the buffer has run dry (updateChallengeManager loops on it). */
/* Pop ZoneMaster's ring buffer: return the oldest 12-byte record and advance the read index, or 0 if empty. */ extern "C" void *ringBufPop(TimeBonusRingBuf *rb) {
    s32 capacity = rb->cap;
    void *entry;
    if ((capacity + (rb->head - rb->tail)) % capacity <= 0) {
        entry = 0;
    } else {
        entry = (void *)((s32)rb->ptr +
                         ((capacity + ((volatile TimeBonusRingBuf *)rb)->tail) % capacity) * 12);
    }
    if (entry != 0) {
        rb->tail = (((volatile TimeBonusRingBuf *)rb)->tail + 1) % ((volatile TimeBonusRingBuf *)rb)->cap;
    }
    return entry;
}

/* ZoneMaster's ring buffer peek (ZoneMaster::rb, at ZoneMaster+0xC0): hands back
 * a pointer to the 12-byte record `n` places ahead of the read index `tail`,
 * wrapping at `cap`, or 0 once n reaches the number of queued records
 * ((cap + head - tail) % cap).  Unlike ringBufPop it does not step the read
 * index, so a caller can look at the oldest queued record without consuming it. */
/* Ring-buffer peek: returns a pointer to the record n entries past the read index, 0 if none queued. */ extern "C" s32 ringBufPeek(TimeBonusRingBuf *rb, s32 n) {
    s32 tail = rb->tail;
    s32 capacity = rb->cap;
    s32 count = capacity + (rb->head - tail);
    if (n >= count % capacity)
        return 0;
    char *tmp = (char *)capacity + tail;
    s32 *base = (s32 *)rb->ptr;
    s32 index = (s32)(tmp + n) % capacity;
    return (s32)base + index * 12;
}
#pragma small_data off
extern "C" s32 isNearlyZero(f32 value) {
    /* True when value is effectively zero: |value| <= 2^-23 (FLT_EPSILON). */
    return (f32)__fabs((f64)value) <= s_floatEpsilon[0];
}
#pragma small_data on
extern "C" u8 suddenDeathModeActive;
/* Return the SoundObject's "playing" state byte (+0x19), cleared by initSoundBase
 * and raised while the sound is playing. */
extern "C" u8 isSoundObjectPlaying(void *soundObject) {
    return *(u8 *)((u8 *)soundObject + 0x19);
}

extern "C" u8 suddenDeathModeActive;
extern "C" f32 lbl_8056149C;
extern "C" f32 kZeroScalar;
extern "C" f32 lbl_805614AC;
extern "C" u8 suddenDeathModeActive;
extern "C" f32 getGameElapsedSeconds(void *);
extern "C" f32 getCurrentGameTime(void);
extern "C" void fn_8001DAE8_2(void *, f32);
#pragma scheduling on
extern "C" s32 suddenDeathAdjustLevel(void *zone, f32 delta) {
    /* SuddenDeath_AdjustLevel: while sudden-death mode is on, move the zone's 0..1
     * progress level (+0x94) by delta/5 and record an increase at +0xEC. When the
     * level decays back to zero from a nonzero value, flush the zone's pending
     * event counters and return 0; otherwise return 1. */
    s32 stillActive = 1;
    if (suddenDeathModeActive != 0) {
        u8 *base = (u8 *)zone;
        f32 oldLevel = *(f32 *)(base + 0x94);
        f32 newLevel = lbl_805614AC;
        newLevel = (newLevel < (oldLevel + delta / lbl_8056149C)) ? newLevel : (oldLevel + delta / lbl_8056149C);
        newLevel = (newLevel > kZeroScalar) ? newLevel : kZeroScalar;
        *(f32 *)(base + 0x94) = newLevel;
        if (oldLevel < (f32)(f64)newLevel) {
            *(f32 *)(base + 0xEC) = (f32)(f64)newLevel - oldLevel;
            goto done;
        }
        newLevel = (f32)__fabs((f64)(f32)(f64)newLevel);
        {
            s32 decayedToZero = newLevel <= *(f32 *)&s_floatEpsilon;
            if (decayedToZero == 0) goto done;
        }
        oldLevel = (f32)__fabs((f64)oldLevel);
        if (oldLevel <= *(f32 *)&s_floatEpsilon) goto done;
        {
            s32 pendingCount = *(volatile s32 *)(base + 0xE4);
            if (pendingCount > 0) {
                *(s32 *)(base + 0xF4) = pendingCount;
                *(f32 *)(base + 0xF0) = getCurrentGameTime();
                *(volatile s32 *)(base + 0xE4) = 0;
            }
            pendingCount = *(volatile s32 *)(base + 0x100);
            if (pendingCount > 0) *(f32 *)(base + 0xD4) = getGameElapsedSeconds(base + 0xD0);
            *(volatile s32 *)(base + 0x100) = 0;
            *(f32 *)(base + 0xAC) = getGameElapsedSeconds(base + 0xA8);
            if (suddenDeathModeActive == 0) *(u8 *)(base + 0xF8) = 1;
            stillActive = 0;
        }
    }
done:
    return stillActive;
}
/* Nonzero when the vehicle's spin (slip angle at +0x2690) is larger than the near-zero epsilon, i.e. it is sliding/spinning rather than gripping. */ extern "C" s32 isSpinning(void *obj) {
    /* Nonzero when the entity's float field at 0x2690 is meaningfully nonzero,
       i.e. its magnitude exceeds the near-zero epsilon in s_floatEpsilon[0]. */
    return !((f32)__fabs((f64)*(f32 *)((u8 *)obj + 0x2690)) <= s_floatEpsilon[0]);
}

/* Clears the three pending-event counters on the zone object at +0xE8, +0x104 and +0x100. */
/* Zero the zone entry's progress counters (+0xE8, +0x100, +0x104) when moving to the next zone. */ extern "C" void resetZoneEntryCounters(void *zoneEntry) {
    *(s32 *)((u8 *)zoneEntry + 0xE8) = 0;
    *(s32 *)((u8 *)zoneEntry + 0x104) = 0;
    *(s32 *)((u8 *)zoneEntry + 0x100) = 0;
}

/* Return a by-value copy of the 28-byte zone-state block (save/restore helper).
 * Readable name: copyZoneState28. */
/* Return a by-value copy of the 28-byte zone-state block (save/restore helper). */ extern "C" ZoneState28 getZoneState28Copy(ZoneState28 state) {
    return state;
}

/* Advances the race manager to the next zone if one remains: bumps the index, refreshes the timer and cached value, returns 1 if it advanced. */ extern "C" s32 advanceToNextZone(void *mgr) {
    s32 result = 0;
    /* Advance to the next zone/item group if one remains: bump the current index, refresh its timer
       and cached value, and report success. */
    if (*(s32 *)((u8 *)mgr + 0x68) < *(s32 *)(*(s32 **)((u8 *)mgr + 0x64)) - 1) {
        *(s32 *)((u8 *)mgr + 0x68) += 1;
        *(f32 *)((u8 *)mgr + 0x70) = getGameElapsedSeconds((u8 *)mgr + 0x6C);
        *(s32 *)((u8 *)mgr + 0x288) = getZoneEffectColor(*(s32 *)((u8 *)mgr + 0x68));
        result = 1;
    }
    return result;
}
#pragma dont_inline off
/* Return a pointer to the current 0x14-byte entry in the active group's table,
 * selected by the manager's current index (see advanceToNextZone for advancing it). */
/* Return the manager's current 0x14-byte zone row from the zone group's table (advanceToNextZone advances the index). */ extern "C" u8 *getCurrentZoneEntry(u8 *manager) {
    s32 zoneIndex = *(s32 *)(manager + 0x68);
    u8 *zoneGroup = *(u8 **)(manager + 0x64);
    return *(u8 **)(zoneGroup + 4) + zoneIndex * 0x14;
}

extern "C" f32 getCurrentGameTime(void);
extern "C" u8 gTimeBonusParams[];
#pragma scheduling on
/* Recomputes a challenge record's time-bonus rank from the current game time
 * and the zone entry's bonus fields: sets the record's state word at +0 to
 * 3 (rank matches), 2 (rank positive) or 1, and copies the zone entry's
 * fields into record+0x5C/+0x48/+0x4C. */
extern "C" void updateRecordTimeBonus(void *arg0, void *arg1) {
    u8 *a = (u8 *)arg0;
    u8 *b = (u8 *)arg1;
    s32 m, n2;
    u8 *row;
    register s32 n;
    f32 *temp;
    temp = (f32 *)(b + 0xB4);
    *temp = getGameElapsedSeconds(b + 0xB0);
    f32 time = getCurrentGameTime() - *(f32 *)(b + 0x84);
    time -= *(f32 *)(gTimeBonusParams + 0x24);
    f32 one = kZeroScalar;
    f32 span = *(f32 *)(gTimeBonusParams + 0x20);
    f32 value = lbl_805614AC;
    f32 position = *(f32 *)(gTimeBonusParams + 0x1C);
    time -= one;
    f32 ratio = time / (span - one);
    value = value < ratio ? value : ratio;
    value = value > kZeroScalar ? value : kZeroScalar;
    f32 result = position + value * (kZeroScalar - position);
    if (result > kZeroScalar) {
        f32 current = *(f32 *)(gTimeBonusParams + 0x1C);
        f32 rounded;
        if (!(current < kZeroScalar)) {
            rounded = kHalfScalar + current;
        } else {
            rounded = current - kHalfScalar;
        }
        n = (s32)rounded;
    } else {
        n = 0;
    }
    row = getCurrentZoneEntry(a);
    {
        f32 scale = gTimeBonus.bonusX;
        f32 first = (f32)*(s32 *)(row + 0x10);
        f32 prod = scale * first;
        f32 scaled = prod * (f32)*(s32 *)(row + 0xC);
        f32 adj;
        if (scaled < kZeroScalar) {
            adj = scaled - kHalfScalar;
        } else {
            adj = kHalfScalar + scaled;
        }
        m = adj;
    }
    if (n == m) *(s32 *)b = 3;
    else if (0 < n) *(s32 *)b = 2;
    else *(s32 *)b = 1;
    *(s32 *)(b + 0x5C) = *(s32 *)(getCurrentZoneEntry(a) + 0x10);
    *(s32 *)(b + (s32)0x48) = *(s32 *)(getCurrentZoneEntry(a) + 0xC);
    *(s32 *)(b + 0x4C) = 1;
    if (*(s32 *)(b + 0x100) == *(s32 *)(gTimeBonusParams + 4))
        *(s32 *)(b + 0x58) = (*(s32 *)(a + 0x68) + 1) * *(s32 *)(gTimeBonusParams + 0x2C);
    else *(s32 *)(b + 0x58) = 0;
    *(s32 *)(b + 0x50) = 1;
    *(s32 *)(b + 0x54) = *(s32 *)b;
    time = getCurrentGameTime() - *(f32 *)(b + 0x84);
    time -= *(f32 *)(gTimeBonusParams + 0x24);
    one = kZeroScalar;
    span = *(f32 *)(gTimeBonusParams + 0x20);
    value = lbl_805614AC;
    position = *(f32 *)(gTimeBonusParams + 0x1C);
    time -= one;
    ratio = time / (span - one);
    value = value < ratio ? value : ratio;
    value = value > kZeroScalar ? value : kZeroScalar;
    result = position + value * (kZeroScalar - position);
    if (result > kZeroScalar) {
        f32 current = *(f32 *)(gTimeBonusParams + 0x1C);
        f32 rounded;
        if (!(current < kZeroScalar)) {
            rounded = kHalfScalar + current;
        } else {
            rounded = current - kHalfScalar;
        }
        n2 = (s32)rounded;
    } else {
        n2 = 0;
    }
    *(s32 *)(b + 0x60) = n2;
    *(s32 *)(b + 0x80) = *(s32 *)(b + 0x48) * *(s32 *)(b + 0x4C) * (*(s32 *)(b + 0x5C) * *(s32 *)(b + 0x50)) + (n2 + *(s32 *)(b + 0x58));
    *(f32 *)(b + 0x84) = getCurrentGameTime();
    *(f32 *)(b + 0xDC) = getGameElapsedSeconds(b + 0xD8);
    *(f32 *)(b + 0xCC) = getGameElapsedSeconds(b + 0xC8);
    *(s32 *)(b + 0x10C) += *(s32 *)(b + 0x80);
    *(f32 *)(b + 0x9C) = getGameElapsedSeconds(b + 0x98);
    f32 delta = *(f32 *)(getCurrentZoneEntry(a) + 8);
    if (suddenDeathModeActive) {
        f32 x = *(f32 *)(b + 0x94);
        f32 f = x + delta / lbl_8056149C;
        f = lbl_805614AC < f ? lbl_805614AC : f;
        f = f > kZeroScalar ? f : kZeroScalar;
        f64 r = f;
        *(f32 *)(b + 0x94) = f;
        if (x < (f32)r) {
            *(f32 *)(b + 0xEC) = (f32)r - x;
        } else {
            f32 eps = *(f32 *)&s_floatEpsilon;
            f32 av = (f32)__fabs((f64)(f32)r);
            long close = av <= eps;
            if (close != 0) {
                f32 ax = (f32)__fabs((f64)x);
                if (!(ax <= eps)) {
                    if (*(s32 *)(b + 0xE4) > 0) {
                        *(s32 *)(b + 0xF4) = *(s32 *)(b + 0xE4);
                        *(f32 *)(b + 0xF0) = getCurrentGameTime();
                        *(s32 *)(b + 0xE4) = 0;
                    }
                    if (*(s32 *)(b + 0x100) > 0) {
                        *(f32 *)(b + 0xD4) = getGameElapsedSeconds(b + 0xD0);
                    }
                    *(s32 *)(b + 0x100) = 0;
                    *(f32 *)(b + 0xAC) = getGameElapsedSeconds(b + 0xA8);
                    if (!suddenDeathModeActive) b[0xF8] = 1;
                }
            }
        }
    }
    ++*(s32 *)(b + *(s32 *)(b + 0x54) * 4 + 0xC);
}
  extern "C" f32 __fabsf(f32);
#pragma scheduling invalid_target
/* Per-checkpoint car-entry update: bump the checkpoint counter (+0xE4), keep its peak (+0xE0) and running total (+0xE8); if the one-shot flag (+0xF8) is set, clear it and advance the +0x94 accumulator toward the lbl_805614AC cap while snapshotting pending counts/timers (as in updateCarEntryState); every time the counter hits a multiple of the config interval at gTimeBonusParams+0xC, record the +0xB8 timer elapsed into +0xBC. */ extern "C" void recordCarEntryCheckpoint(void *arg0)
{
  u8 *base = (u8 *) arg0;
  s32 tmp5 = (*((s32 *) (base + 0xE4))) + 1;
  s32 tmpE0 = *((s32 *) (base + 0xE0));
  *((s32 *) (base + 0xE4)) = tmp5;
  *((s32 *) (base + 0xE8)) = (*((s32 *) (base + 0xE8))) + 1;
  if (tmpE0 > tmp5)
  {
    tmp5 = tmpE0;
  }
  *((s32 *) (base + 0xE0)) = tmp5;
  if ((*((u8 *) (base + 0xF8))) != 0)
  {
    *((u8 *) (base + 0xF8)) = 0;
    if (suddenDeathModeActive != 0)
    {
      f32 x = *((f32 *) (base + 0x94));
      f32 progress = lbl_805614AC;
      f32 f = x + (lbl_8056149C / lbl_8056149C);
      progress = (progress < f) ? (progress) : (f);
      progress = (progress > kZeroScalar) ? (progress) : (kZeroScalar);
      f64 r = progress;
      *((f32 *) (base + 0x94)) = progress;
      if (x < ((f32) r))
      {
        *((f32 *) (base + 0xEC)) = ((f32) r) - x;
      }
      else
      {
        f32 av = (f32) __fabs((f64)(f32)r);
        s32 close = av <= (*((f32 *) (&s_floatEpsilon)));
        if (close != 0)
        {
          f32 ax = (f32) __fabs((f64) x);
          if (!(ax <= (*((f32 *) (&s_floatEpsilon)))))
          {
            if ((*((s32 *) (base + 0xE4))) > 0)
            {
              *((s32 *) (base + 0xF4)) = *((s32 *) (base + 0xE4));
              *((f32 *) (base + 0xF0)) = getCurrentGameTime();
              do
              {
                *((s32 *) (base + 0xE4)) = 0;
              }
              while (0);
            }
            if ((*((s32 *) (base + 0x100))) > 0)
            {
              *((f32 *) (base + 0xD4)) = getGameElapsedSeconds(base + 0xD0);
            }
            *((s32 *) (base + 0x100)) = 0;
            *((f32 *) (base + 0xAC)) = getGameElapsedSeconds(base + 0xA8);
            if (!suddenDeathModeActive)
            {
              base[0xF8] = 1;
            }
          }
        }
      }
    }
  }
  if (((*((s32 *) (base + 0xE4))) % (*((s32 *) (gTimeBonusParams + 0xC)))) == 0)
  {
    *((f32 *) (base + 0xBC)) = getGameElapsedSeconds(base + 0xB8);
  }
}
  extern "C" f32 lbl_8042FB3C_arr[8];
#pragma push
#pragma processor 750
/* Rounded time-bonus score for the zone entry at index arg1:
 * bonusX * entry[0x10] * entry[0xC], rounded with the +-0.5 epsilon rule. */
extern "C" s32 getZoneEntryBonusScore(void *arg0, s32 arg1)
{
  u8 *table;
  f32 scale;
  u8 *items;
  u8 *item;
  f32 first;
  f32 second;
  f32 value;
  f32 out;
  table = *((u8 **) (((u8 *) arg0) + 0x64));
  scale = *((f32 *) (gTimeBonusParams + 0x1C));
  items = *((u8 **) (table + 4));
  __repair_rows: { item = items + (arg1 * 0x14); }
if (0) goto __repair_rows;
  do { do { do { first = (f32) (*((s32 *) (item + 0x10))); } while (0); } while (0); } while (0);
  value = ((0, first * scale)) * (second = (f32) (*((s32 *) (item + 0xC))));
  if (value < kZeroScalar)
  {
 do { out = value - kHalfScalar; } while (0);
  }
  else
  {
    out = kHalfScalar + value;
  }
  return (s32) out;
}
#pragma pop
/* Time-bonus multiplier score for one item entry: full (rounded) bonusX while freezing/fading, 0 once faded out. */ extern "C" s32 getTimeBonusScore(void *unusedZone, void *itemEntry) {
    /* Item entry (the ZoneMaster+0xB8 record) time-bonus check: the "Time-Bonus X"
     * multiplier keeps its value for bonusFreeze seconds after the entry's game-time
     * stamp at +0x84, then fades linearly to 0 over bonusFadeout seconds.  While any
     * of it is left the entry still scores the whole (rounded) multiplier; once the
     * fade has run out it scores nothing.  arg0 is the ZoneMaster and is unused. */
    f32 elapsed = getCurrentGameTime() - *(f32 *)((u8 *)itemEntry + 0x84);
    elapsed -= gTimeBonus.bonusFreeze;
    f32 zero = kZeroScalar;         /* 0.0f */
    f32 fadeout = gTimeBonus.bonusFadeout;
    f32 progress = lbl_805614AC;     /* 1.0f */
    f32 bonusX = gTimeBonus.bonusX;
    elapsed -= zero;
    f32 fraction = elapsed / (fadeout - zero);

    progress = progress < fraction ? progress : fraction;
    progress = progress > kZeroScalar ? progress : kZeroScalar;

    f32 remaining = bonusX + progress * (kZeroScalar - bonusX);
    if (remaining > kZeroScalar) {
        f32 current = gTimeBonus.bonusX;
        f32 rounded;
        if (!(current < kZeroScalar)) {
            rounded = kHalfScalar + current;   /* 0.5f: round to nearest */
        } else {
            rounded = current - kHalfScalar;
        }
        return (s32)rounded;
    }
    return 0;
}

/* Stamp the timer's start point (+4) with the current game-elapsed time; isTimerRunning measures elapsed time against the duration at +0. */ extern "C" void startTimer(void *timer) {
    /* Record the current game time (getGameElapsedSeconds) as this timer's start stamp at
       offset +4; isTimerRunning measures elapsed time against the duration at +0. */
    *(f32 *)((u8 *)timer + 4) = getGameElapsedSeconds(timer);
}

/* True if time since the timer's start point is still within its duration. */ extern "C" s32 isTimerRunning(void *timer) {
    /* Returns true if the elapsed time since the timer's start (offset +4)
     * is in [0, duration) where duration is at offset +0. */
    f32 elapsed = getGameElapsedSeconds(timer) - *(f32 *)((u8 *)timer + 4);
    return elapsed >= kZeroScalar && elapsed < *(f32 *)timer;
}

/* Return the larger of two floats: a if a > b, else b (NaN picks b). */ extern "C" f32 floatMax(f32 a, f32 b) {
    /* Return the larger of two floats (a > b ? a : b). */
    if (!(a > b)) return b;
    return a;
}

/* Return the smaller of two floats: a if a < b, else b (NaN picks b). */ extern "C" f32 floatMin(f32 a, f32 b) {
    /* Return the smaller of two floats (a < b ? a : b). */
    if (!(a < b)) return b;
    return a;
}

extern "C" f32 fabs(f32);
#pragma push
#pragma dont_inline off
/* Per-frame entry refresh: snapshot the two elapsed-time timers (+0xA4, +0xD4), move any pending counts (+0xE4, +0x100) into their +0xF4/+0xF0 slots, and advance the +0x94 counter toward its 1.0 cap, recording the increment at +0xEC when it moves off zero. */
extern "C" void updateCarEntryState(void *arg0) {
    u8 *p = (u8 *)arg0;
    *(f32 *)(p + 0xA4) = getGameElapsedSeconds(p + 0xA0);
    s32 pending = *(s32 *)(p + 0xE4);
    if (pending > 0) {
        *(s32 *)(p + 0xF4) = pending;
        *(f32 *)(p + 0xF0) = getCurrentGameTime();
        *(s32 *)(p + 0xE4) = 0;
    }
    if (*(s32 *)(p + 0x100) > 0)
        *(f32 *)(p + 0xD4) = getGameElapsedSeconds(p + 0xD0);
    *(s32 *)(p + 0x100) = 0;
    if (suddenDeathModeActive != 0) goto done;
    if (suddenDeathModeActive == 0) goto done;

    f32 oldValue = *(f32 *)(p + 0x94);
    f32 capped = lbl_805614AC;
    capped = (capped < (oldValue + lbl_8056149C / lbl_8056149C)) ? capped : (oldValue + lbl_8056149C / lbl_8056149C);
    f32 clamped = (capped > kZeroScalar) ? capped : kZeroScalar;
    *(f32 *)(p + 0x94) = clamped;
    if (oldValue < (f32)(f64)clamped) {
        *(f32 *)(p + 0xEC) = (f32)(f64)clamped - oldValue;
        goto done;
    }
    f32 absCapped = (f32)__fabs((f64)(f32)(f64)clamped);
    s32 close = absCapped <= s_floatEpsilon[0];
    if (close == 0) goto done;
    oldValue = (f32)__fabs((f64)oldValue);
    if (oldValue <= s_floatEpsilon[0]) goto done;

    pending = *(s32 *)(p + 0xE4);
    if (pending > 0) {
        *(s32 *)(p + 0xF4) = pending;
        *(f32 *)(p + 0xF0) = getCurrentGameTime();
        *(s32 *)(p + 0xE4) = 0;
    }
    pending = *(s32 *)(p + 0x100);
    if (pending > 0)
        *(f32 *)(p + 0xD4) = getGameElapsedSeconds(p + 0xD0);
    *(s32 *)(p + 0x100) = 0;
    *(f32 *)(p + 0xAC) = getGameElapsedSeconds(p + 0xA8);
    if (suddenDeathModeActive == 0) *(u8 *)(p + 0xF8) = 1;
done:
    ;
}
#pragma pop
/* Mark a UI widget for refresh: raise its update flag at +0x49 and clear the two state bytes at +0x4A/+0x4B. */ extern "C" void invalidateWidget(void *arg0) {
    /* Mark a UI widget for refresh: raise the update flag at +0x49 and clear the two state bytes at +0x4A/+0x4B. */
    u8 *widget = (u8 *)arg0;
    widget[0x49] = 1;
    widget[0x4B] = 0;
    widget[0x4A] = 0;
}

/* If `value` differs from the object's float field at +4, store it and flag the object changed at +0x4E. */
/* Set a SoundObject's second volume (+0x04), queuing it via the 0x4E flag only when it changes. */ extern "C" void setSoundObjectVolume2(void *sndObj, f32 volume2) {
    if (volume2 != *(f32 *)((u8 *)sndObj + 4)) {
        *(f32 *)((u8 *)sndObj + 4) = volume2;
        *(u8 *)((u8 *)sndObj + 0x4E) = 1;
    }
}

/* Clamps value into [low, high], returning min(high, max(value, low)). */
/* Clamp value into [low, high]: min(high, max(value, low)). */ extern "C" s32 clampS32(s32 value, s32 low, s32 high) {
    s32 clamped = low;
    if (value > clamped) clamped = value;
    if (clamped < high) high = clamped;
    return high;
}

/* Return the number of records currently held in the circular ring buffer: the
 * wrapped distance from the read index (tail) to the write index (head) modulo cap. */
/* Return the number of records currently held in the ring buffer: wrapped distance from read index (tail) to write index (head) modulo capacity. */ extern "C" s32 ringBufCount(TimeBonusRingBuf *rb) {
    s32 capacity = rb->cap;
    return (capacity + (rb->head - rb->tail)) % capacity;
}

#pragma push
#pragma scheduling invalid_target
#pragma opt_propagation off
extern "C" void *ringBufPushSlot(void *ringStruct) {
    /* Allocates the next 12-byte slot in a circular ring buffer (base/count/write/read at 0/4/8/C),
       advancing the write index and dropping the oldest entry if the buffer is full. */
    s32 *ring = (s32 *)ringStruct;
    s32 capacity;
    u8 *buffer;
    s32 writeIndex;
    s32 readIndex;
    s32 nextWrite;
    s32 slotOffset;
    void *slotPtr;
    writeIndex = ring[2];
    capacity = ring[1];
    readIndex = ring[3];
    buffer = (u8 *)ring[0];
    slotOffset = writeIndex * 12;
    nextWrite = (writeIndex + 1) % capacity;
    slotPtr = buffer + slotOffset;
    ring[2] = nextWrite;
    if (nextWrite == readIndex)
        ring[3] = (readIndex + 1) % capacity;
    return slotPtr;
}
#pragma pop
/* Advance from `current` to the next 0x24-byte item in the array held by the
 * 0x14-byte entry selected by manager's table (+0x64) and index (+0x68),
 * wrapping back to the first item past the last one. */
/* Advance from current to the next 0x24-byte item in the array of the entry selected by the manager's table (+0x64) and index (+0x68), wrapping to the first item past the last. */ extern "C" void *nextArrayItemWrapped(void *manager, void *current) {
    u8 *tableList = (u8 *)*(void **)((u8 *)manager + 0x64);
    s32 index = *(s32 *)((u8 *)manager + 0x68);
    u8 *entrySlot = *(u8 **)(tableList + 4) + index * 0x14;
    u8 *items = *(u8 **)(entrySlot + 4);
    u8 *itemsEnd = items + *(s32 *)entrySlot * 0x24;
    if (current == itemsEnd - 0x24) return items;
    return (u8 *)current + 0x24;
}

#pragma dont_inline off
/* The car's model instance group list: two floats at +0x2C/+0x30 (a size pair, e.g. bounds). */
struct ModelGroupList { u8 pad0[0x2C]; f32 lo; f32 hi; };
/* Store the model group-list's hi-lo size pair into entry+0x128, looking the model up by the car's id at +0x59C. */ extern "C" void initCarEntryFromModel(void *entry, u8 *car) {
    /* Store the model group-list's hi-lo size pair into out+0x128, looking the model up by the car's id at +0x59C. */
    struct ModelGroupList *model = (struct ModelGroupList *)mrModelGetInstanceGroupList(*(s32 *)(car + 0x59C));
    *(f32 *)((u8 *)entry + 0x128) = model->hi - model->lo;
}

extern "C" u8 *getRegisteredObject(s32);
extern "C" u32 findLastPathNodeAtOrBefore(u8 *, f32);
extern "C" void *mrModelGetInstanceGroupList(s32);
/* The checkpoint node the car should target next: the path node at or before
 * the car's progress position (manager+0x270 model, +0x48), advanced one node
 * and wrapped to the zone entry's node-array start past the last node. */
extern "C" u8 *findCarNextCheckpoint(u8 *arg0, s32 arg1) {
    struct Object {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual u8 *get();
    };
    register u8 *self = arg0;
    u8 *manager = (u8 *)getRegisteredObject(arg1);
    u8 *base = *(u8 **)(manager + 0x270);
    u8 *object = ((Object *)base)->get();
    s32 index = *(s32 *)(self + 0x68);
    f32 value = *(f32 *)(object + 0x48);
    u8 *items = *(u8 **)(self + 0x64);
    u8 *item = *(u8 **)(items + 4) + index * 0x14;
    u8 *result = (u8 *)findLastPathNodeAtOrBefore(item, value);

    index = *(s32 *)(self + 0x68);
    items = *(u8 **)(self + 0x64);
    base = *(u8 **)(items + 4);
    s32 offset = *(s32 *)(base += index * 0x14);
    u8 *array = *(u8 **)(base + 4);
    u8 *end = array + offset * 0x24;
    u8 *out = array;
    if (result == end - 0x24) {
    } else {
        out = result + 0x24;
    }
    return out;
}

extern "C" s32 entryGateAlwaysOpen(void) {
    /* Gate predicate that always passes: its caller spawns car entries only when it returns 0. */
    return 0;
}

/* Returns a pointer to the indexed item record in the table at owner+0xB8. */
/* Return a pointer to the indexed item record in the table at owner+0xB8. */ extern "C" u8 *getItemRecord(void *owner, s32 index) { return *(u8 **)((u8 *)owner + 0xB8) + index * ITEM_RECORD_STRIDE; }

#pragma use_lmw_stmw off
extern "C" void fn_80142D4C(void *arg0)
{
  u8 *self = (u8 *) arg0;
  u8 *point;
  u8 *temp;
  s32 groupOffset;
  u8 *root;
  s32 itemIndex;
  s32 itemOffset;
  u8 *group;
  u32 vertex;
  f32 x0;
  f32 x1;
  f32 y0;
  f32 y1;
  f32 z0;
  f32 z1;
  volatile f32 padding;
  {
    s32 groupIndex;
    suddenDeathModeActive = 0;
    temp = (u8 *) (self + 0x294);
    *temp = 0;
    *((s32 *) (self + 0x28C)) = 0;
    groupOffset = 0;
    groupIndex = 0;
    for (; groupIndex < (*((s32 *) (root = *((u8 **) (self + 0x64))))); groupIndex++, groupOffset += 0x14)
    {
      u8 *groupBase = *((u8 **) (root + 4));
      itemOffset = 0;
      itemIndex = 0;
      for (; itemIndex < (*((s32 *) (group = groupBase + groupOffset))); itemIndex++, itemOffset += 0x24)
      {
        u8 *item = (*((u8 **) (group + 4))) + itemOffset;
        {
          vertex = 0;
          point = item;
          do
          {
            probeGroundSurface(item + 0x1C, (f32 *) point);
            *((f32 *) (point + 4)) += 0.5f;
            point += 0xC;
            vertex++;
          }
          while (vertex < 2);
        }
        {
          z1 = *((f32 *) (item + 0x14));
          z0 = *((f32 *) (item + 8));
          y1 = *((f32 *) (item + 0x10));
          y0 = *((f32 *) (item + 4));
          x1 = *((f32 *) (item + 0xC));
          x0 = *((f32 *) (item + 0));
          f32 z = z0 + (0.5f * (z1 - z0));
          f32 y = y0 + (0.5f * (y1 - y0));
          f32 x = x0 + (0.5f * (x1 - x0));
          f32 coords[4];
          struct Out
          {
            void *ptr;
            f32 weight;
          } out;
          f32 pair[2];
          coords[3] = z;
          coords[2] = y;
          coords[1] = x;
          s32 handle = getSessionOwner();
          pair[0] = coords[1];
          pair[1] = coords[3];
          samplePathAtPoint((void **) (&out), handle, pair, coords[3]);
          *((f32 *) (item + 0x18)) = (*((f32 *) (((u8 *) out.ptr) + 0x1C))) + ((*((f32 *) (((u8 *) out.ptr) + 0x18))) * out.weight);
        }
      }

      qsort(*((u8 **) (group + 4)), *((u32 *) group), 0x24, (int (*)(const void *, const void *)) compareRecordsByWeight);
    }

  }
  {
    *((s32 *) (self + 0x68)) = 0;
    *((f32 *) (self + 0x70)) = -999.0f;
    *((f32 *) (self + 0x78)) = -999.0f;
    *((f32 *) (self + 0x80)) = -999.0f;
    *((f32 *) (self + 0x88)) = -999.0f;
    *((f32 *) (self + 0x90)) = -999.0f;
  }
  *((s32 *) (self + 0x288)) = getZoneEffectColor(0);
  {
    s32 index = 0;
    s32 offset = 0;
    for (; index < (*((s32 *) (self + 0xBC))); offset += 0x12C, index++)
    {
      u8 *p = (*((u8 **) (self + 0xB8))) + offset;
      memset(p + 0xC, 0, 0x10);
      *((f32 *) (p + 0xC4)) = -999.0f;
      *((s32 *) (p + 0x0)) = 1;
      *((s32 *) (p + 0x4)) = 1;
      *((f32 *) (p + 0x8)) = 0.0f;
      *((s32 *) (p + 0x1C)) = 0;
      *((u8 *) (p + 0xF8)) = 0;
      *((s32 *) (p + 0x80)) = 0;
      *((f32 *) (p + 0x84)) = -999.9f;
      *((s32 *) (p + 0x20)) = 4;
      *((s32 *) (p + 0x24)) = 4;
      *((s32 *) (p + 0x28)) = 4;
      *((s32 *) (p + 0x2C)) = 4;
      *((s32 *) (p + 0x30)) = 4;
      *((s32 *) (p + 0x34)) = 4;
      *((s32 *) (p + 0x38)) = 4;
      *((s32 *) (p + 0x3C)) = 4;
      *((s32 *) (p + 0x40)) = 4;
      *((s32 *) (p + 0x44)) = 4;
      *((f32 *) (p + 0xA4)) = -999.0f;
      *((f32 *) (p + 0xAC)) = -999.0f;
      *((f32 *) (p + 0xB4)) = -999.0f;
      *((f32 *) (p + 0xBC)) = -999.0f;
      *((f32 *) (p + 0x9C)) = -999.0f;
      *((f32 *) (p + 0xCC)) = -999.0f;
      *((f32 *) (p + 0xDC)) = -999.0f;
      *((f32 *) (p + 0xEC)) = 0.0f;
      *((s32 *) (p + 0x88)) = -1;
      *((s32 *) (p + 0x8C)) = -1;
      *((f32 *) (p + 0x94)) = 1.0f;
      *((s32 *) (p + 0xE4)) = 0;
      *((s32 *) (p + 0xE0)) = 0;
      *((s32 *) (p + 0xE8)) = 0;
      *((s32 *) (p + 0x104)) = 0;
      *((f32 *) (p + 0xF0)) = -999.9f;
      *((s32 *) (p + 0x100)) = 0;
      *((s32 *) (p + 0xFC)) = 0;
      *((f32 *) (p + 0x108)) = *((f32 *) (gTimeBonusParams + 0x18));
      *((u8 *) (p + 0x92)) = 0;
      *((u8 *) (p + 0x91)) = 0;
      *((u8 *) (p + 0x90)) = 0;
      *((s32 *) (p + 0x11C)) = 0;
      *((s32 *) (p + 0x10C)) = 0;
      *((s32 *) (p + 0x110)) = 0;
      *((s32 *) (p + 0x114)) = 0;
      *((s32 *) (p + 0x124)) = 3;
      *((f32 *) (p + 0x120)) = -999.9f;
    }

  }
  {
    s32 handle = *((s32 *) (self + 0x140));
    s32 zero = 0;
    f32 reset = -1.0f;
    *((s32 *) (self + 0xC8)) = zero;
    *((s32 *) (self + 0xCC)) = zero;
    *((s32 *) (self + 0x134)) = zero;
    *((f32 *) (self + 0x138)) = reset;
    *((u8 *) (self + 0x13C)) = 1;
    *((u8 *) (self + 0x13D)) = 0;
    *((u8 *) (self + 0x144)) = 0;
    *((s32 *) (self + 0x240)) = zero;
    *((s32 *) (self + 0x244)) = zero;
    *((s32 *) (self + 0x248)) = zero;
    *((s32 *) (self + 0x24C)) = zero;
    if (handle != 0)
    {
      resetAnimPlayer(handle);
    }
  }
  {
    u8 *resource = *((u8 **) (self + 0x148));
    if (resource != 0)
    {
      resource[0x4A] = 1;
      resource[0x4C] = 0;
    }
  }
  {
    u8 *resource = *((u8 **) (self + 0x14C));
    if (resource != 0)
    {
      resource[0x4A] = 1;
      resource[0x4C] = 0;
    }
  }
  {
    u8 *resource = *((u8 **) (self + 0x150));
    if (resource != 0)
    {
      resource[0x4A] = 1;
      resource[0x4C] = 0;
    }
  }
  {
    u8 *resource = *((u8 **) (self + 0x158));
    *((u8 *) (self + 0x154)) = 0;
    if (resource != 0)
    {
      resource[0x4A] = 1;
      resource[0x4C] = 0;
    }
  }
  {
    u8 *resource = *((u8 **) (self + 0x15C));
    if (resource != 0)
    {
      resource[0x4A] = 1;
      resource[0x4C] = 0;
    }
  }
  {
    u8 *resource = *((u8 **) (self + 0x160));
    if (resource != 0)
    {
      resource[0x4A] = 1;
      resource[0x4C] = 0;
    }
  }
  {
    u8 *resource = *((u8 **) (self + 0x254));
    *((f32 *) (self + 0x250)) = 1.5f;
    if (resource != 0)
    {
      resource[0x4A] = 1;
      resource[0x4C] = 0;
    }
  }
  *((u8 *) (self + 0x258)) = 0;
}
#pragma use_lmw_stmw reset
extern "C" u8 *getDeitySlot(s32);

/* C-linkage adapter: call virtual slot v4C() on the TObj4C object. */
/* C-linkage thunk: forward the call to vtable slot 0x4C (TObj4C::v4C) of `obj`, so the virtual can be used as a plain C callback. */ extern "C" void dispatchObjectSlot4C(u8 *obj) {
    ((TObj4C *)obj)->v4C();
}

#pragma use_lmw_stmw off

#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Fill the zone-system summary buffer `out`: the header holds the entry count
   (self+0xBC), the match target (self+0x130) and two flag bytes (+0xC = 0, +0xD from
   vtable slot 0x24), then one 0x14-byte record per racer slot: the slot's racer-state
   word (+4, via getDeitySlot(i)->v10()) and the zone entry's score word (+0x10C of
   the 0x12C-byte entry in the table at self+0xB8). */
extern "C" void fillZoneEntrySummary(u8 *self, u8 *out) {
    class TObj10Local {
    public:
        virtual void d0();
        virtual void d1();
        virtual u8 *v10();  /* vtable +0x10: the slot's racer-state block */
    };
    *(s32 *)out = *(s32 *)(self + 0xBC);
    *(s32 *)(out + 4) = *(s32 *)(self + 0x130);
    *(u8 *)(out + 0xD) = ((TObj24 *)self)->v24();
    s32 zero = 0;
    u8 *entryOut = out + 0x10;
    *(u8 *)(out + 0xC) = zero;
    s32 entryOffset;
    s32 index;
    index = 0;
    entryOffset = 0;
    while (index < *(s32 *)(self + 0xBC)) {
        *(u8 *)(entryOut + 0x10) = zero;
        u8 *entryInfo = ((TObj10Local *)getDeitySlot(index))->v10();
        index++;
        *(s32 *)(entryOut + 4) = *(s32 *)(entryInfo + 4);
        *(s32 *)(entryOut + 8) = *(s32 *)(*(u8 **)(self + 0xB8) + entryOffset + 0x10C);
        entryOffset += 0x12C;
        entryOut += 0x14;
    }
}
/* Sets the ZoneMaster's boolean flag at +0x26C (its paired clear is clearZoneMasterFlag26C). */ extern "C" void setZoneMasterFlag26C(ZoneMaster *self) {
    /* Set the ZoneMaster's +0x26C boolean flag to true (its paired clear is clearZoneMasterFlag26C). */
    self->f26C = 1;
}

extern "C" void clearZoneMasterFlag26C(ZoneMaster *self) {
    /* Clear the ZoneMaster's +0x26C boolean flag (paired with setZoneMasterFlag26C). */
    self->f26C = 0;
}

/* ZoneMaster vtable lbl_8032CAF0 slot +0x54: fixed-value getter; no caller in
 * source references it yet.  Returns the tag 0x1008 (an object-kind/size code). */
extern "C" s32 getZoneMasterTagStub(void) {
    return 0x1008;
}

extern "C" void constructZstmClass(void);

/* Forward to the "zstm" class registrar (constructZstmClass), which installs the
 * class's vtable in its registry slot; kept as a separate entry point. */
/* Tail-call alias kept as a separate entry point; registers the "zstm" class. */ extern "C" void constructZstmClassAlias(void) {
    constructZstmClass();
}

extern "C" void constructPathFollower(void *);
extern "C" void setPathFollowerResource(void *, s32);
extern "C" s32 getSceneCallbackSingleton(void);
extern "C" void applyPathSampleMode0(void *, void *, void *, f32, f32);
extern "C" void destroySubobject(void *, s32, f32, f32, f32);
extern "C" f32 kZeroScalar;
extern "C" f32 lbl_805615A0;
extern "C" f32 lbl_805615A4;
extern "C" f32 lbl_805615A8;
#pragma scheduling invalid_target
/* Computes and stores a transformed/scaled position from the given object state, updating its active flag and cleaning up the temporary transform context. */
/* Positions obj via a temporary path-follower query (scene resource id from the PSSystem singleton, applyPathSampleMode0 with the (linked+8 - 25) - 35 interpolation), then scales obj+0x18 by lbl_805615A8 (4.44444f) into obj+0x30, sets obj+0x44 and returns 1. */ extern "C" s32 positionAndScaleObjectFromPath(s32 unused, u8 *obj) {
    u8 transformCtx[0x38];
    volatile f32 *inputPos = (volatile f32 *)(obj + 0x18);
    f32 *outputPos = (f32 *)(obj + 0x30);
    f32 scaledX, scaledY, scaledZ;

    constructPathFollower(transformCtx);
    setPathFollowerResource(transformCtx, ((TObjC *)getSceneCallbackSingleton())->vC(0));
    u8 *linked = *(u8 **)(transformCtx + 0x2C);
    applyPathSampleMode0(obj, transformCtx, linked, kZeroScalar,
                (*(f32 *)(linked + 8) - lbl_805615A0) - lbl_805615A4);

    scaledX = inputPos[0];
    register f32 scale = *(volatile f32 *)&lbl_805615A8;
    scaledY = inputPos[1];
    scaledZ = inputPos[2];
    scaledX *= scale;
    scaledY *= scale;
    scaledZ *= scale;
    outputPos[0] = scaledX;
    outputPos[1] = scaledY;
    *(s32 *)(obj + 0x44) = 1;
    outputPos[2] = scaledZ;
    destroySubobject(transformCtx, -1, scaledY, scaledX, scale);
    return 1;
}
#pragma scheduling on
extern "C" void submitDeitySlotByIndex(void *, s32);
/* Finalize one 0x12C-byte ZoneMaster entry (table base at owner+0xB8): while the
 * entry is active (+0x118) and the owner's slot-8 check passes, clear +0x104,
 * finish any live countdown (+0xE4 -> saved at +0xF4, end stamp +0xF0), refresh
 * the elapsed-seconds field +0xD4 from the game clock, and clear +0x100; then
 * forward the slot request for this index. */
extern "C" void finalizeZoneMasterEntry(TObj20b *owner, s32 index) {
    u8 *entry = *(u8 **)((u8 *)owner + 0xB8) + index * 0x12C;
    s32 zero = 0;
    if (entry[0x118] != 0 && owner->v20() != 0) {
        *(s32 *)(entry + 0x104) = zero;
        if (*(s32 *)(entry + 0xE4) > 0) {
            *(s32 *)(entry + 0xF4) = *(s32 *)(entry + 0xE4);
            *(f32 *)(entry + 0xF0) = getCurrentGameTime();
            *(s32 *)(entry + 0xE4) = zero;
        }
        if (*(s32 *)(entry + 0x100) > 0) {
            *(f32 *)(entry + 0xD4) = getGameElapsedSeconds(entry + 0xD0);
        }
        *(s32 *)(entry + 0x100) = zero;
    }
    submitDeitySlotByIndex(owner, index);
}

/* Big interface: the unused virtual slots keep f41 at vtable offset 0xAC. */
class VTable43398 {
public:
    virtual void f0();  virtual void f1();  virtual void f2();  virtual void f3();
    virtual void f4();  virtual void f5();  virtual void f6();  virtual void f7();
    virtual void f8();  virtual void f9();  virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
    virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23();
    virtual void f24(); virtual void f25(); virtual void f26(); virtual void f27();
    virtual void f28(); virtual void f29(); virtual void f30(); virtual void f31();
    virtual void f32(); virtual void f33(); virtual void f34(); virtual void f35();
    virtual void f36(); virtual void f37(); virtual void f38(); virtual void f39();
    virtual void f40(); virtual void f41(); virtual void f42(); virtual void f43();
};
/* Forward a call through the object's vtable slot 41 (offset 0xAC). */
/* Re-dispatch through the object's vtable slot 0xAC (slot 41). */ extern "C" void forwardVtableSlot0xAC(void *obj) {
    ((VTable43398 *)obj)->f41();
}

static inline float HudEase(float t) {
    if (t < lbl_805614BC) return lbl_805614BC;
    if (t > lbl_805614AC) return lbl_805614AC;
    if (t > kZeroScalar) return t * (-2.0f * t * t) + 3.0f * t * t;
    return t * (-2.0f * t * t) - 3.0f * t * t;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Draws the zone HUD's two timed info panels (score and player-data) as they slide in
 * and out on a fixed timeline relative to the round clock. Skipped while a challenge
 * sub-task is active. */
extern "C" s32 drawZoneHudInfoPanels(void *hudObj, s32 playerIndex) {
    void *style;
    u8 *hud=(u8 *)hudObj;
    /* zoneHudLayout is the zone HUD layout table: its slots at +0x470..+0x808 hold
     * localized string ids, text-style handles and the sliding-panel text offsets. */
    char *base=(char *)zoneHudLayout;
    f32 tTotal,tFadeOut1,elapsed,tFadeIn1,tFadeOut2,tFadeIn2,tFadeStart;
    elapsed=*(f32 *)((u8 *)getGameStateSub()+0x10);
    tTotal=k6Point75Seconds;
    tFadeOut1=tTotal-lbl_805614C0;
    tFadeIn1=tFadeOut1-lbl_80561550;
    tFadeOut2=tFadeIn1-lbl_805615AC;
    tFadeIn2=tFadeOut2-lbl_805614C0;
    tFadeStart=tFadeIn2-lbl_80561550;
    void *bgHandle=(void *)((TObjC *)*(void **)(hud+0x54))->vC((s32)(base+0x7a8));
    void *fgHandle=(void *)((TObjC *)*(void **)(hud+0x54))->vC((s32)(base+0x7b8));
    if(elapsed<tFadeStart)drawCountdownTimer();
    if(isChallengeTaskActive()==0) {
        if(elapsed<tTotal) {
            f32 fade=(elapsed-tFadeOut1)/(tFadeIn1-tFadeOut1);
            fade=lbl_805614AC<fade ? lbl_805614AC : fade;
            fade=fade>kZeroScalar ? fade : kZeroScalar;
            fade=kZeroScalar+fade*lbl_805614AC;
            style=(void *)((TObjC *)*(void **)(hud+0x54))->vC((s32)(base+0x7c8));
            void *detailHandle=(void *)((TObjC *)*(void **)(hud+0x54))->vC((s32)(base+0x7d4));
            notifyScoreOverlayUpdate(GetPlayerCarIndex(playerIndex),0);
            if(bgHandle && fgHandle && style && detailHandle) {
                hudPrintFormatted(bgHandle,fgHandle,(const char *)getLocalizedText(base+0x7e0),HudEase(fade));
                getStatHandlerRank();
                char text[0x14];
                formatGroupedInt(text,0x14,getStatTableValue());
                HudTextStyle local;
                HudTextStyle *src=(HudTextStyle *)style;
                local.a=src->a;
                { int cword; int bword; bword=*(volatile int *)((char *)src+4); cword=*(volatile int *)((char *)src+8); *(int *)&local.b=bword; local.c=cword; }
                local.d=src->d;local.size=src->size;
                local.f=src->f;local.g=src->g;local.h=src->h;
                *(f32 *)&local.b-=kHalfScalar*measureStyledTextWidth(&local,text);
                hudPrintFormatted(&local,detailHandle,text,HudEase(fade));
            }
        }
        if(elapsed<tFadeOut2) {
            hudDrawWidgetPair(*(void **)(hud+0x54),base+0x47c,base+0x48c,0);
            f32 fade=(elapsed-tFadeIn2)/(tFadeStart-tFadeIn2);
            fade=lbl_805614AC<fade ? lbl_805614AC : fade;
            fade=fade>kZeroScalar ? fade : kZeroScalar;
            fade=kZeroScalar+fade*lbl_805614AC;
            style=(void *)((TObjC *)*(void **)(hud+0x54))->vC((s32)(base+0x7fc));
            void *detailHandle=(void *)((TObjC *)*(void **)(hud+0x54))->vC((s32)(base+0x470));
            if(bgHandle && fgHandle && style && detailHandle) {
                hudPrintFormatted(bgHandle,fgHandle,(const char *)getLocalizedText(base+0x808),HudEase(fade));
                int player=GetPlayerCarIndex(0);
                f32 number=*(f32 *)(*(u8 **)(hud+0xb8)+player*0x12c+0x108);
                char text[0x14];
                formatTenthsTime(text,0x14,number);
                HudTextStyle local;
                HudTextStyle *src=(HudTextStyle *)style;
                local.a=src->a;
                { int cword; int bword; bword=*(volatile int *)((char *)src+4); cword=*(volatile int *)((char *)src+8); *(int *)&local.b=bword; local.c=cword; }
                local.d=src->d;local.size=src->size;
                local.f=src->f;local.g=src->g;local.h=src->h;
                *(f32 *)&local.b+=kHalfScalar*measureStyledTextWidth(&local,text);
                hudPrintFormatted(&local,detailHandle,text,HudEase(fade));
            }
        }
    }
    return 1;
}
#pragma pop

extern f32 kSeven75Scalar;
/* Return the fixed constant 7.75f (kSeven75Scalar) used by this subsystem. */
extern "C" f32 getSeven75Scalar(void) {
    /* Returns the fixed 7.75f constant (kSeven75Scalar) from .sdata2. */
    return kSeven75Scalar;
}

/* Constant getter: this subsystem's flag is always true (1), likely a virtual
 * IsEnabled-style query returning a fixed value. */
extern "C" u32 alwaysEnabledFlag(void) {
    /* IsEnabled-style query whose flag is hardwired true: always returns 1. */
    return 1;
}

extern "C" s32 createAnimList(s32);
extern "C" void initArtAnimState(void *);
extern "C" void resetArtAnimState(void *);
extern "C" char artAnimManagerTag[];
/* Create the ArtAnim manager on `owner`: allocate an 8-byte handle tagged "ArtAnimManager", construct it with createAnimList(handle, 1), store it at +0x140, then initialize and reset the embedded ArtAnim state at +0x134. */ extern "C" void createArtAnimManager(void *owner) {
    /* Initialize the ArtAnim manager: allocate an 8-byte handle tagged "ArtAnimManager",
       construct it with createAnimList, store it at +0x140, then initialize and reset the
       embedded subobject at +0x134. */
    void *manager = operatorNew(8, artAnimManagerTag);
    if (manager != 0) {
        manager = (void *)((s32 (*)(void *, s32))createAnimList)(manager, 1);
    }
    *(void **)((u8 *)owner + 0x140) = manager;

    volatile u8 *stateBase = (volatile u8 *)owner;
    initArtAnimState((void *)(stateBase + 0x134));
    resetArtAnimState((void *)(stateBase + 0x134));
}

extern "C" void resetAnimPlayer(int);
#pragma push
#pragma scheduling invalid_target
/* Reset the ArtAnim sub-state at +0x134 of an ArtAnim manager: idle state/timer, cleared counters, stop every cue in its DSA animation player and reactivate its six tracked items. */
/* Resets the ArtAnim sub-state at +0x134: idle state/timer, cleared counters, stops every cue in its animation player and reactivates its six tracked items. */ extern "C" void resetArtAnimState(void *artAnim) {
    struct AnimItem {
        u8 pad0[0x4A];
        u8 active;
        u8 pad4B;
        u8 state;
    };
    struct ArtAnimState {
        int state;
        float time;
        u8 active;
        u8 resumeFlag;
        u8 padA[2];
        int animPlayer;
        u8 flag10;
        u8 pad11[3];
        AnimItem *item14;
        AnimItem *item18;
        AnimItem *item1C;
        u8 flag20;
        u8 pad21[3];
        AnimItem *item24;
        AnimItem *item28;
        AnimItem *item2C;
        u8 pad30[0xDC];
        int counter0;
        int counter1;
        int counter2;
        int counter3;
    };
    ArtAnimState *mgr = (ArtAnimState *)artAnim;
    int zero = 0;
    int animPlayer = mgr->animPlayer;
    mgr->state = zero;
    mgr->time = -1.0f;
    mgr->active = 1;
    mgr->resumeFlag = zero;
    mgr->flag10 = zero;
    mgr->counter0 = zero;
    mgr->counter1 = zero;
    mgr->counter2 = zero;
    mgr->counter3 = zero;
    if (animPlayer != 0) resetAnimPlayer(animPlayer);
    AnimItem *item;
    item = mgr->item14;
    if (item != 0) { item->active = 1; item->state = 0; }
    item = mgr->item18;
    if (item != 0) { item->active = 1; item->state = 0; }
    item = mgr->item1C;
    if (item != 0) { item->active = 1; item->state = 0; }
    item = mgr->item24;
    mgr->flag20 = zero;
    if (item != 0) { item->active = 1; item->state = zero; }
    item = mgr->item28;
    if (item != 0) { item->active = 1; item->state = 0; }
    item = mgr->item2C;
    if (item != 0) { item->active = 1; item->state = 0; }
}
#pragma pop
extern "C" void formatTime(void *, s32, s32, f32);
extern "C" s32 getDifficultySceneType(void);
extern "C" s32 createSoundObject(void *, s32);
extern "C" s32 addAnimByName(void *, char *, s32 *);
extern "C" s32 lbl_802FAA40[3];
extern "C" u8 lbl_80559D8C, lbl_80559D94, lbl_80559D98, lbl_80559D9C;
extern "C" f32 lbl_805615B4;
#pragma push
#pragma cplusplus off
/* Constructs the ArtAnim sub-state at +0x134 of an owner (the ArtAnim manager
   created by createArtAnimManager): builds the 17-entry animation-parameter table
   that maps zoneHudLayout string-block names to the state's fields, seeds three
   0x14-byte name buffers and the formatted time/difficulty fields, then adds the
   animation by name and creates the state's six sound objects. */
void initArtAnimState(void *arg0) {
int __repair_literal;

    struct Obj {
        u8 pad0[0xC];
        void *f0C;
        u8 pad10[4];
        s32 f14;
        s32 f18;
        s32 f1C;
        u8 pad20[4];
        s32 f24;
        s32 f28;
        s32 f2C;
        char f30[0x14];
        char f44[0x14];
        char f58[0x14];
        char f6C[0x14];
        char f80[0x14];
        char f94[0xA];
        char f9E[0x14];
        char fB2[0x14];
        char fC6[0x14];
        char fDA[0x14];
        char fEE[0x16];
        s32 f104;
        s32 f108;
        s32 f10C;
        s32 f110;
        s32 f114;
        s32 f118;
    };
    struct ParamEntry {
        s32 kind;
        const char *name;
        void *ptr;
    };
    struct Obj *obj = (struct Obj *)arg0;
    char *const base = (char *)zoneHudLayout;
    struct ParamEntry table[17] = { 0 };
    struct ParamEntry e0, e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15;
    char *dst_1;
    char *dst_2;
    char *dst_3;
    const char *src;
    s32 n;

    e0.kind = 3; e0.name = base + 0x834; e0.ptr = &obj->f10C;
    table[0] = e0;
    e1.kind = 3; e1.name = base + 0x290; e1.ptr = &obj->f110;
    table[1] = e1;
    e2.kind = 3; e2.name = (const char *)&lbl_80559D8C; e2.ptr = &obj->f114;
    table[2] = e2;
    e3.kind = 3; e3.name = base + 0x840; e3.ptr = &obj->f118;
    table[3] = e3;
    e4.kind = 1; e4.name = base + 0x84C; e4.ptr = obj->f30;
    table[4] = e4;
    e5.kind = 1; e5.name = base + 0x290; e5.ptr = obj->f44;
    table[5] = e5;
    e6.kind = 1; e6.name = base + 0x858; e7.kind = 1;
    e6.ptr = obj->f58;
    table[6] = e6; e7.name = base + 0x870; e7.ptr = obj->f6C;
    table[7] = e7;
    e8.kind = 1; e8.name = base + 0x840; e8.ptr = obj->f80;
    table[8] = e8;
    e9.kind = 1; e9.ptr = obj->f94; e9.name = (const char *)&lbl_80559D8C;
    table[9] = e9;
    e10.kind = 1; e10.name = base + 0x87C; e10.ptr = obj->f9E;
    table[10] = e10;
    e11.kind = 1; e11.name = base + 0x834; e11.ptr = obj->fB2;
    table[11] = e11;
    e12.kind = 1; e12.name = base + 0x898; e12.ptr = obj->fC6;
    table[12] = e12;
    e13.kind = 1; e13.name = base + 0x8B0; e13.ptr = obj->fDA;
    table[13] = e13;
    e14.name = base + 0x8C8; e14.kind = 1; e14.ptr = obj->fEE;
    table[14] = e14;
    e15.kind = 2; e15.name = base + 0x8DC; e15.ptr = &obj->f104;
    table[15] = e15;
    table[16] = *(const struct ParamEntry *)lbl_802FAA40;

    dst_1 = obj->f9E;
    src = (const char *)&lbl_80559D94;
    n = 0x14;
    while ((*dst_1++ = *src++) != 0) {
__repair_literal = 0;

        if (--n <= __repair_literal) {
            dst_1[-1] = 0;
            break;
        }
    }

    dst_2 = obj->f44;
    src = (const char *)&lbl_80559D98;
    n = 0x14;
    while ((*dst_2++ = *src++) != 0) {
        if (--n <= 0) {
            dst_2[-1] = 0;
            break;
        }
    }

    dst_3 = obj->f80;
    src = (const char *)&lbl_80559D9C;
    n = 0x14;
    while ((*dst_3++ = *src++) != 0) {
        if (--n <= 0) {
            dst_3[-1] = 0;
            break;
        }
    }

    formatTime(obj->fB2, 0x14, 2, lbl_805615B4);
    obj->f104 = getDifficultySceneType() + 1;
    obj->f108 = addAnimByName(obj->f0C, base + 0x8F0, (s32 *)table);
    obj->f14 = createSoundObject(base + 0x904, 1);
    obj->f18 = createSoundObject(base + 0x918, 1);
    obj->f1C = createSoundObject(base + 0x934, 1);
    obj->f24 = createSoundObject(base + 0x948, 1);
    obj->f28 = createSoundObject(base + 0x15C, 1);
    obj->f2C = createSoundObject(base + 0x95C, 1);
}
#pragma pop

extern "C" void destroyEntrySetHolder(int, int);
extern "C" void releaseZoneMasterResources(void *zone) {
 class SubObject { public: virtual void destroy(int); };
 /* Releases the resource block ZoneMaster owns (the sub-object group under
    +0x134): destroys the entry-set holder at +0x140 through destroyEntrySetHolder,
    then destroys the six destroyable sub-objects at +0x148..+0x160 (the word at
    +0x154 is a flag, not a pointer), nulling each slot after use. */
 int entrySet = *(int*)((char*)zone+0x140);
 if(entrySet){destroyEntrySetHolder(entrySet,1);*(int*)((char*)zone+0x140)=0;}
 SubObject *sub;
 sub=*(SubObject**)((char*)zone+0x148);
 if(sub){if(sub)sub->destroy(1);*(SubObject**)((char*)zone+0x148)=0;}
 sub=*(SubObject**)((char*)zone+0x14C);
 if(sub){if(sub)sub->destroy(1);*(SubObject**)((char*)zone+0x14C)=0;}
 sub=*(SubObject**)((char*)zone+0x150);
 if(sub){if(sub)sub->destroy(1);*(SubObject**)((char*)zone+0x150)=0;}
 sub=*(SubObject**)((char*)zone+0x158);
 if(sub){if(sub)sub->destroy(1);*(SubObject**)((char*)zone+0x158)=0;}
 sub=*(SubObject**)((char*)zone+0x15C);
 if(sub){if(sub)sub->destroy(1);*(SubObject**)((char*)zone+0x15C)=0;}
 sub=*(SubObject**)((char*)zone+0x160);
 if(sub){if(sub)sub->destroy(1);*(SubObject**)((char*)zone+0x160)=0;}
}

/* Empty no-op callback stub of the zone system: virtual slot +0x14 of the
 * ZoneMaster vtable lbl_8032CAF0, first in the run of empty slots
 * zoneMasterSlot14Noop/zoneMasterSlot18Noop/zoneMasterSlot40Noop/zoneMasterSlot48Noop.  Calling it does nothing;
 * it compiles to a bare 'blr'. */
/* Empty no-op callback at virtual slot +0x14 of the ZoneMaster vtable (lbl_8032CAF0), first of a run of empty slots; compiles to a bare blr. */ extern "C" void zoneMasterSlot14Noop(void) {

}

/* No-op virtual slot in the ZoneMaster vtable (lbl_8032CAF0); compiles to a bare 'blr'. */ extern "C" void zoneMasterSlot18Noop(void) {
    /* No-op callback stub of the zone system: an empty virtual slot (second in
   the zoneMasterSlot14Noop/zoneMasterSlot18Noop/... run) of the ZoneMaster vtable lbl_8032CAF0.
   Does nothing; compiles to a bare 'blr'. */
}

/* ZoneMaster callback slot: forward the call to vtable slot +0x20 of the object
 * handed in, so a virtual can be invoked from a plain C callback slot. */
extern "C" void dispatchObjectSlot20(void *obj) {
    class TObj20 {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void v20();
    };
    ((TObj20 *)obj)->v20();
}

/* ZoneMaster vtable lbl_8032CAF0 callback slot +0x30: always reports zero (false). */
extern "C" s32 alwaysFalseZoneQuery(void) { return 0; }

// Trivial stub in this vtable's callback group; always returns 0 (false).
extern "C" s32 alwaysReturnFalse(void) {
    /* Trivial vtable callback stub: always returns 0 (false). */
    return 0;
}

/* No-op virtual callback stub of the zone system: an empty slot (between
 * zoneMasterSlot18Noop and zoneMasterSlot48Noop) in the ZoneMaster vtable lbl_8032CAF0 group; does nothing. */
/* No-op virtual callback at slot +0x40 of the ZoneMaster vtable lbl_8032CAF0; does nothing. */ extern "C" void zoneMasterSlot40Noop(void) {
}

/* No-op virtual callback stub of the zone system: one of the empty slots (zoneMasterSlot14Noop/zoneMasterSlot18Noop/zoneMasterSlot40Noop/zoneMasterSlot48Noop) in the ZoneMaster vtable lbl_8032CAF0 group; does nothing, compiles to a bare 'blr'. */
/* Empty no-op virtual callback at slot +0x48 of the ZoneMaster vtable (lbl_8032CAF0); compiles to a bare blr. */ extern "C" void zoneMasterSlot48Noop(void) {
}

/* Empty no-op callback stub of the zone system: one of the run of empty
 * virtual slots here (zoneMasterSlot14Noop/zoneMasterSlot18Noop/zoneMasterSlot40Noop/zoneMasterSlot48Noop/
 * zoneMasterNoopStub80144304 ...), several of them referenced by the ZoneMaster vtable
 * lbl_8032CAF0.  Calling it does nothing; it compiles to a bare 'blr'. */
/* Empty no-op callback in the ZoneMaster unimplemented-callback run (zoneMasterSlot14Noop..zoneMasterNoopStub80144310); does nothing, compiles to a bare blr. */ extern "C" void zoneNoopCallbackStub(void) {
}

/* No-op virtual stub: an empty callback slot of the ZoneMaster vtable group
 * (lbl_8032CAF0), whose other stubs are zoneMasterSlot14Noop..zoneMasterSlot48Noop.  Calling it
 * does nothing. */
/* No-op ZoneMaster vtable-group callback slot; calling it does nothing. */ extern "C" void zoneMasterNoopStub80144304(void) {
}

/* Empty virtual slot: part of the zone system's run of unimplemented class
 * methods here -- 4-byte no-ops (zoneMasterNoopStub80144304, zoneMasterNoopStub, zoneMasterNoopStub80144310)
 * alternating with stubs that just return 0 (alwaysFalseZoneCallback, zoneStubReturnZero), the
 * shape a class with empty overrides leaves behind.  Does nothing. */
/* Empty no-op in the zone system's run of unimplemented vtable callbacks (zoneMasterNoopStub80144304/zoneMasterNoopStub/zoneMasterNoopStub80144310); compiles to a bare blr. */ extern "C" void zoneMasterNoopStub(void) {
}

/* Empty virtual slot in the zone system's run of unimplemented callbacks
 * (zoneMasterSlot14Noop..unimplementedZoneCallback, the group the ZoneMaster vtable lbl_8032CAF0
 * points into).  Calling it does nothing; it compiles to a bare 'blr'. */
/* Empty no-op callback in the ZoneMaster unimplemented-callback run; compiles to a bare blr. */ extern "C" void zoneMasterNoopStub80144310(void) {
}

// Trivial stub in this vtable's callback group; always returns 0 (false).
/* Zone-system virtual stub: unimplemented override that always reports false (returns 0). */ extern "C" s32 alwaysFalseZoneCallback(void) { return 0; }

extern "C" s32 zoneStubReturnZero(void) {
    /* Unimplemented zone-system callback in the ZoneMaster vtable group; always returns 0 (false). */
    return 0;
}

/* Zone-system vtable callback stub (run zoneMasterSlot14Noop..zoneNoopCallbackStub7): always reports zero (false). */
extern "C" s32 alwaysFalseZoneStub(void) { return 0; }

/* Unimplemented zone-system virtual callback: always reports false (returns 0). */ extern "C" s32 unimplementedZoneCallback(void) {
    /* Trivial stub in this vtable's callback group; always returns 0 (false). */
    return 0;
}

/* Empty virtual slot in the same run of unimplemented zone-system callbacks
 * (zoneMasterSlot14Noop..zoneNoopCallbackStub7); calling it does nothing. */
/* Empty no-op callback in the ZoneMaster unimplemented-callback run (zoneMasterSlot14Noop..zoneNoopCallbackStub7); does nothing, compiles to a bare blr. */ extern "C" void zoneNoopCallbackStub2(void) {
}

// No-op stub in this vtable's callback group; does nothing.
/* Empty no-op callback in the ZoneMaster unimplemented-callback run (zoneMasterSlot14Noop..zoneNoopCallbackStub7); does nothing, compiles to a bare blr. */ extern "C" void zoneNoopCallbackStub3(void) {
}

/* Empty virtual slot in the same run of unimplemented zone-system callbacks
 * (zoneMasterSlot14Noop..zoneNoopCallbackStub7); calling it does nothing. */
/* Empty no-op callback in the ZoneMaster unimplemented-callback run (zoneMasterSlot14Noop..zoneNoopCallbackStub7); does nothing, compiles to a bare blr. */ extern "C" void zoneNoopCallbackStub4(void) {
}

/* Empty virtual slot in the zone system's run of unimplemented callbacks
 * (zoneMasterSlot14Noop..zoneNoopCallbackStub7), where void no-ops alternate with stubs that
 * just return 0 or 1.  Calling it does nothing. */
/* Empty no-op callback in the ZoneMaster unimplemented-callback run (zoneMasterSlot14Noop..zoneNoopCallbackStub7); does nothing, compiles to a bare blr. */ extern "C" void zoneNoopCallbackStub5(void) {
}

// Trivial stub in this vtable's callback group; always returns 0 (false).
extern "C" s32 zoneStubAlwaysFalse(void) {
    /* Unimplemented zone-system callback in the vtable group; always returns 0 (false). */
    return 0;
}

/* Empty virtual slot in the zone system's run of unimplemented callbacks
 * (zoneMasterSlot14Noop..zoneNoopCallbackStub7), between the return-0 stubs zoneStubAlwaysFalse and
 * unimplementedZoneStubFalse.  Calling it does nothing; it compiles to a bare 'blr'. */
/* Empty no-op callback in the ZoneMaster unimplemented-callback run (zoneStubAlwaysFalse..unimplementedZoneStubFalse); does nothing, compiles to a bare blr. */ extern "C" void zoneNoopCallbackStub6(void) {
}

/* Zone-system virtual stub: one of the unimplemented overrides in the
 * zoneMasterSlot14Noop..zoneNoopCallbackStub7 run; reports false (returns 0). */
extern "C" s32 unimplementedZoneStubFalse(void) { return 0; }

/* Empty virtual slot closing the zone system's run of unimplemented callbacks
 * (zoneMasterSlot14Noop..zoneNoopCallbackStub7); the next stub, alwaysTrueZoneStub, always returns 1.
 * Calling it does nothing; it compiles to a bare 'blr'. */
/* Empty no-op callback closing the ZoneMaster unimplemented-callback run (next stub alwaysTrueZoneStub returns 1); compiles to a bare blr. */ extern "C" void zoneNoopCallbackStub7(void) {
}

/* Zone-system vtable callback stub (run zoneMasterSlot14Noop..alwaysTrueZoneStub): always reports one (true). */
extern "C" u32 alwaysTrueZoneStub(void) { return 1; }

// Trivial stub in this vtable's callback group; always returns 0 (false).
extern "C" s32 zoneStubZeroCallback(void) {
    /* Trivial zone-system vtable callback stub; always returns 0 (false). */
    return 0;
}

extern "C" s32 isArenaEventActiveForObject(TObj20 *object, s32 context) {
    /* True when the arena-event master is running and the object's v20 check (context) reports 0. */
    s32 active = 0;
    if (isArenaEventActive() != 0 && object->v20(context) == 0)
        active = 1;
    return active;
}

extern "C" s32 isArenaEventActive(void);
// Trivial stub in this vtable's callback group; always returns 0 (false).
/* Default vtable callback stub: always reports false (returns 0). */ extern "C" s32 defaultFalseCallback(void) { return 0; }

// Trivial stub in this vtable's callback group; always returns 1 (true).
/* Zone-system vtable callback stub (run zoneMasterSlot14Noop..alwaysTrueZoneStub): always reports one (true). */ extern "C" u32 defaultTrueCallback(void) { return 1; }

/* Default zone-system vtable callback stub: always reports false (returns 0). */
extern "C" s32 zeroReturningZoneCallback(void) { return 0; }

// Trivial stub in this vtable's callback group; always returns 0 (false).
/* Second identical default vtable callback stub: always reports false (returns 0). */ extern "C" s32 defaultFalseCallback2(void) { return 0; }

// Trivial stub in this vtable's callback group; always returns 0 (false).
extern "C" s32 zoneStubFalseThird(void) {
    /* Third identical default-false vtable callback stub in this group: always returns 0. */
    return 0;
}

/* Empty destructor of this vtable's class -- nothing to release, so it is a
 * bare 'blr'.  Its deleting-destructor helper follows as deleteTrivialObjectIfDeleting2. */
/* Empty destructor of the vtable's class: nothing to release, so it compiles to a bare blr. */ extern "C" void trivialClassDestructor(void) {

}

extern "C" void fn_80128668(void);
/* fn_80128668 is the project-wide C++ deallocator: operator delete, freeing the
 * object through MemFreeRing with allocation source id 3 ("new"). */
#define freeCppObject fn_80128668
/* Free the object via the C++ deallocator when deleteFlag is positive, then return it. */ extern "C" s32 deleteTrivialObjectIfDeleting2(s32 objectPtr, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper for the class whose destructor is
     * empty: free the object through the C++ deallocator when deleteFlag is
     * positive, then return the object pointer. */
    if (objectPtr != 0 && deleteFlag > 0) freeCppObject();
    return objectPtr;
}
#undef freeCppObject

// Trivial stub in this vtable's callback group; always returns 0 (false).
/* Third identical default vtable callback stub: always reports false (returns 0). */ extern "C" s32 defaultFalseCallback3(void) { return 0; }

// Trivial stub in this vtable's callback group; always returns 0 (false).
/* Fourth identical default vtable callback stub: always reports false (returns 0). */ extern "C" s32 defaultFalseCallback4(void) { return 0; }

extern "C" s32 getEntryInfoValue(s32);
#pragma scheduling invalid_target
/* Vtable callback: ignore the receiver and report whether the entry-info field at +0x10 (via getEntryInfoValue) is below 10. */ /* Vtable callback: ignore the receiver, look up the current entry-info field (+0x10) through getEntryInfoValue and report whether it is below 10. */ extern "C" s32 isEntryInfoBelowTen(s32 self, s32 index) {
    return getEntryInfoValue(index) < 10;
}
/* Vtable callback that ignores its first argument and returns the second unchanged. */
extern "C" s32 returnSecondArgument(s32 self, s32 value) {
    /* Vtable callback that ignores its first argument and returns the second unchanged. */
    return value;
}
struct Fn8013FC6CDispatch {
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual int test(int);
};
class TObj10DispatchA6C { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void v10(const char *); };
struct TObj24A { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void *v24(); };
struct S3FAC4 { s32 a, b, c, d; f32 e, f, g, h, i, j; };
struct S32_80140728 { s32 v[8]; f32 f[6]; };
extern "C" f32 lbl_805614C4;
extern "C" u8 zoneHudLayout[0x500];
extern "C" void drawLerpedIcon(s32, s32, s32, s32, s32, f32);

#pragma processor 750
#pragma push
#pragma optimize level=4
#pragma scheduling invalid_target
/* One stage of the zone HUD draw pass: draw the "gate_star_art" sprite of the
 * gate record arg2.  Nothing is drawn while the record is switched off or the
 * HUD's own test on arg1 still holds.  Inside the record's timing window
 * (+0xC8 long, starting at +0xCC) the sprite grows in over the window's second
 * half; outside it, it is drawn at full size.  Its position is rewound by half
 * its size and scaled before the four corners are handed to the drawer. */
/* Draw the gate_star_art sprite for a gate record, growing it in during the record's timing window and submitting its four corners to the drawer. */ extern "C" void drawGateStarArt(void *hud, int arg1, void *arg2) {
    extern char lbl_8032C978[]; /* "gate_star_art" */
    extern char lbl_8032C988[]; /* "next_gate" */
    extern void drawEntryText();
    /* The sprite record the art carries: the screen point at +4/+8 (floats to
     * renderRectToTopLeft, copied here as words), a mode word, the size at +0x10/+0x14
     * and the four parameters the corners are drawn with from +0x18. */
    struct Pair { u32 xBits; u32 yBits; };
    struct Sprite { u32 kind; Pair position; u32 mode; f32 dx, dy; f32 p18, p1C, p20, p24; };
    register u8 *gate;
    f32 elapsed, scale, growth;
    s32 inWindow;
    s32 enabled;
    void *result;
    Sprite sprite;
    enabled = *(s32 *)((u8 *)arg2 + 0x104);
    gate = (u8 *)arg2;
    if (enabled == 0) return;
    result = ((V9_8013FAC4 *)hud)->v9(arg1);
    if (result != 0) return;
    elapsed = getGameElapsedSeconds(gate + 0xC8) - *(f32 *)(gate + 0xCC);
    inWindow = 0;
    if (elapsed >= kZeroScalar) { /* 0.0 */
        if (elapsed < *(f32 *)(gate + 0xC8)) inWindow = 1;
    }
    if (inWindow != 0) {
        /* Progress past the window's half way point, kept in 0..1. */
        elapsed = (getTimerFraction((f32 *)(gate + 0xC8)) - kHalfScalar) / kHalfScalar; /* 0.5 */
        growth = lbl_805614AC; /* 1.0 */
        growth = growth < elapsed ? growth : elapsed;
        growth = growth > kZeroScalar ? growth : kZeroScalar;
        scale = kZeroScalar + growth * lbl_805614AC;
    } else scale = lbl_805614AC;
    {
        void *scene = *(void **)((u8 *)hud + 0x54);
        result = ((V10_8013FAC4 *)scene)->v10(lbl_8032C978);
    }
    if (result != 0) {
        sprite = *(Sprite *)result;
        renderRectToTopLeft(&sprite);
        scaleRectAboutCenter(&sprite, scale);
        drawArtPanel(&sprite, (void *)-1, *(s32 *)((u8 *)hud + 0xAC));
    }
    {
        void *scene = *(void **)((u8 *)hud + 0x54);
        ((VC_8013FAC4 *)scene)->vC(lbl_8032C988);
    }
    drawEntryText();
}
#pragma optimize reset
#pragma pop
// fn_80140B98 - quaternion-based vector transformation

// Event dispatch and transition controls recovered from 0x801433A8.
struct EventChild433A8 {
    virtual void d0(); virtual void d1(); virtual void d2();
    virtual void d3(); virtual void d4(); virtual void d5();
    virtual void end(); virtual void d7(); virtual void start();
};
struct EventReceiver433A8 { virtual void unused0(); virtual void unused1(); virtual void unused2(); virtual void unused3(); virtual void unused4(); virtual void unused5(); virtual void unused6(); virtual void unused7(); virtual void unused8(); virtual void unused9(); virtual void unused10(); virtual void unused11(); virtual void unused12(); virtual void unused13(); virtual void unused14(); virtual void unused15(); virtual void unused16(); virtual void unused17(); virtual void unused18(); virtual void unused19(); virtual void unused20(); virtual void unused21(); virtual void unused22(); virtual void unused23(); virtual int active(); };
extern "C" void Abend_Log(const char *, ...);
extern "C" void syncArtAnimTimes(int);
extern "C" unsigned char *fn_8017960C(int);
extern "C" int gFrameCount;
extern "C" __declspec(section ".sdata") char lbl_80559D88[];
#pragma push
#pragma use_lmw_stmw off
extern "C" int fn_801433A8(unsigned char *self, int unused, int event)
{
  float new_var;
  const char *labels = (const char *) zoneHudLayout;
  if (event == 0x73)
  {
    int i = 0;
    int offset = 0;
    while (i < (*((int *) (self + 0xC))))
    {
      (*((EventChild433A8 **) (((unsigned char *) (*((void **) (self + 8)))) + offset)))->start();
      offset += 4;
      ++i;
    }

  }
  else
    if (event == 0x65)
  {
    int offset = 0;
    int i = 0;
    while (i < (*((int *) (self + 0xC))))
    {
      (*((EventChild433A8 **) (((unsigned char *) (*((void **) (self + 8)))) + offset)))->end();
      offset += 4;
      ++i;
    }

  }
  else
    if (event == 9)
  {
    *((int *) (self + 4)) = ((*((int *) (self + 4))) + 1) % 2;
  }
  if (((EventReceiver433A8 *) self)->active() && (event == 0x58))
  {
    self[0x294] = 1;
  }
  if (event == 0x72)
  {
    unsigned char *object = getRegisteredObject(0);
    Abend_Log(labels + 0x750, gFrameCount);
    Abend_Log(labels + 0x764);
    Abend_Log(labels + 0x770, *((float *) (object + 0x64)));
    Abend_Log(labels + 0x780, *((float *) (object + 0x60)), *((float *) (object + 0x68)));
    float direction[2];
    direction[0] = *((float *) (object + 0x118));
    direction[1] = *((float *) (object + 0x120));
    unsigned char *vectors = *((unsigned char **) ((*((unsigned char **) ((*((unsigned char **) (self + 0x64))) + 4))) + 4));
    float scale = kHalfScalar * PSQUATMultiply(vectors, vectors + 0xC);
    float sum = (direction[1] * direction[1]) + (((0, new_var = direction[0])) * direction[0]);
    float length = (float) mslSqrt(sum);
    if (!(((float) __fabs(length)) <= s_floatEpsilon[0]))
    {
      float ratio = scale / length;
      direction[0] *= ratio;
      direction[1] *= ratio;
    }
    Abend_Log(labels + 0x798, direction[0], direction[1]);
    Abend_Log(lbl_80559D88);
  }
  if (event == 0x58)
  {
    if (((EventReceiver433A8 *) self)->active())
    {
      if ((*((volatile int *) (self + 0x134))) == 2)
      {
        self[0x13D] = 1;
      }
    }
    else
      if ((*((volatile int *) (self + 0x134))) != 0)
    {
      float now = sCurrentGameTime;
      if (((*((volatile int *) (self + 0x134))) == 1) && (self[0x144] == 0))
      {
        float time = *((float *) (self + 0x138));
        if ((time > kZeroScalar) && ((now - time) < lbl_805614AC))
        {
          self[0x144] = 1;
          if (*((int *) (self + 0x140)))
          {
            syncArtAnimTimes(*((int *) (self + 0x140)));
          }
          unsigned char *child = *((unsigned char **) (self + 0x148));
          if (child)
          {
            if (1)
            {
            }
            child[0x4A] = 1;
            child[0x4C] = 0;
          }
          child = *((unsigned char **) (self + 0x14C));
          if (child)
          {
            child[0x4A] = 1;
            child[0x4C] = 0;
          }
          child = *((unsigned char **) (self + 0x15C));
          if (child)
          {
            child[0x4A] = 1;
            child[0x4C] = 0;
          }
          child = *((unsigned char **) (self + 0x160));
          if (child)
          {
            child[0x4A] = 1;
            child[0x4C] = 0;
          }
          self[0x13C] = 0;
          *((float *) (self + 0x138)) = sCurrentGameTime - 1.0f;
        }
      }
    }
  }
  return 0;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Draws the two timed zone-HUD info panels (score and player data) as they fade on a fixed countdown timeline taken from the round clock: the score panel while elapsed < tTotal, then the player-data panel while elapsed < tFadeOut2, each eased in over its fade window; skipped while a challenge sub-task is active. */ extern "C" s32 drawScoreHudInfoPanels(void *hudObj, s32 playerIndex) {
    void *style;
    u8 *hud=(u8 *)hudObj;
    /* zoneHudLayout is the zone HUD layout table: its slots at +0x470..+0x808 hold
     * localized string ids, text-style handles and the sliding-panel text offsets. */
    char *base=(char *)zoneHudLayout;
    f32 tTotal,tFadeOut1,elapsed,tFadeIn1,tFadeOut2,tFadeIn2,tFadeStart;
    elapsed=*(f32 *)((u8 *)getGameStateSub()+0x10);
    tTotal=k6Point75Seconds;
    tFadeOut1=tTotal-lbl_805614C0;
    tFadeIn1=tFadeOut1-lbl_80561550;
    tFadeOut2=tFadeIn1-lbl_805615AC;
    tFadeIn2=tFadeOut2-lbl_805614C0;
    tFadeStart=tFadeIn2-lbl_80561550;
    void *bgHandle=(void *)((TObjC *)*(void **)(hud+0x54))->vC((s32)(base+0x7a8));
    void *fgHandle=(void *)((TObjC *)*(void **)(hud+0x54))->vC((s32)(base+0x7b8));
    if(elapsed<tFadeStart)drawCountdownTimer();
    if(isChallengeTaskActive()==0) {
        if(elapsed<tTotal) {
            f32 fade=(elapsed-tFadeOut1)/(tFadeIn1-tFadeOut1);
            fade=lbl_805614AC<fade ? lbl_805614AC : fade;
            fade=fade>kZeroScalar ? fade : kZeroScalar;
            fade=kZeroScalar+fade*lbl_805614AC;
            style=(void *)((TObjC *)*(void **)(hud+0x54))->vC((s32)(base+0x7c8));
            void *detailHandle=(void *)((TObjC *)*(void **)(hud+0x54))->vC((s32)(base+0x7d4));
            notifyScoreOverlayUpdate(GetPlayerCarIndex(playerIndex),0);
            if(bgHandle && fgHandle && style && detailHandle) {
                hudPrintFormatted(bgHandle,fgHandle,(const char *)getLocalizedText(base+0x7e0),HudEase(fade));
                getStatHandlerRank();
                char text[0x14];
                formatGroupedInt(text,0x14,getStatTableValue());
                HudTextStyle local;
                HudTextStyle *src=(HudTextStyle *)style;
                local.a=src->a;
                { int cword; int bword; bword=*(volatile int *)((char *)src+4); cword=*(volatile int *)((char *)src+8); *(int *)&local.b=bword; local.c=cword; }
                local.d=src->d;local.size=src->size;
                local.f=src->f;local.g=src->g;local.h=src->h;
                *(f32 *)&local.b-=kHalfScalar*measureStyledTextWidth(&local,text);
                hudPrintFormatted(&local,detailHandle,text,HudEase(fade));
            }
        }
        if(elapsed<tFadeOut2) {
            hudDrawWidgetPair(*(void **)(hud+0x54),base+0x47c,base+0x48c,0);
            f32 fade=(elapsed-tFadeIn2)/(tFadeStart-tFadeIn2);
            fade=lbl_805614AC<fade ? lbl_805614AC : fade;
            fade=fade>kZeroScalar ? fade : kZeroScalar;
            fade=kZeroScalar+fade*lbl_805614AC;
            style=(void *)((TObjC *)*(void **)(hud+0x54))->vC((s32)(base+0x7fc));
            void *detailHandle=(void *)((TObjC *)*(void **)(hud+0x54))->vC((s32)(base+0x470));
            if(bgHandle && fgHandle && style && detailHandle) {
                hudPrintFormatted(bgHandle,fgHandle,(const char *)getLocalizedText(base+0x808),HudEase(fade));
                int player=GetPlayerCarIndex(0);
                f32 number=*(f32 *)(*(u8 **)(hud+0xb8)+player*0x12c+0x108);
                char text[0x14];
                formatTenthsTime(text,0x14,number);
                HudTextStyle local;
                HudTextStyle *src=(HudTextStyle *)style;
                local.a=src->a;
                { int cword; int bword; bword=*(volatile int *)((char *)src+4); cword=*(volatile int *)((char *)src+8); *(int *)&local.b=bword; local.c=cword; }
                local.d=src->d;local.size=src->size;
                local.f=src->f;local.g=src->g;local.h=src->h;
                *(f32 *)&local.b+=kHalfScalar*measureStyledTextWidth(&local,text);
                hudPrintFormatted(&local,detailHandle,text,HudEase(fade));
            }
        }
    }
    return 1;
}
#pragma pop

#pragma pop
