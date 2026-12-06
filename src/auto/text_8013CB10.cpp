#include "types.h"
/* The virtual calls drawGateStarArt makes: v9 is the zone HUD's own test (+0x24),
 * v10/vC are the scene object it holds at +0x54 looking something up by name
 * (+0x10 gives the object it finds, +0x0C the same kind of lookup, unused). */
struct V9_8013FAC4 { virtual void d0(); virtual void d1(); virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3(); virtual void m4(); virtual void *v9(int); };
struct ZoneV9_80141574 { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual s32 v9(); };
struct V10_8013FAC4 { virtual void d0(); virtual void d1(); virtual void *v10(void *); };
struct VC_8013FAC4 { virtual void d0(); virtual void vC(void *); };
extern "C" void *memset(void *, s32, u32);
extern "C" f32 fn_801B306C(void);
extern "C" s32 fn_80009C84(void);
extern "C" s32 fn_80179630(s32);
extern "C" void fn_801CB5DC(s32, s32, s32);
extern "C" void fn_801CB648(s32, s32, f32);
extern "C" f32 lbl_8056158C, lbl_80561590;
extern "C" f32 lbl_80558DC4[];
extern "C" u8 lbl_802F93B0[];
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
 * fn_80141EB0 pops the oldest record, fn_80141F28 looks `n` records ahead. */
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
extern "C" s32 fn_80207848(void *, s32);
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
extern "C" void fn_8001DAE0(void *, f32);
extern "C" void *fn_801414A4(void *);
extern "C" f32 lbl_805614C0;
extern "C" f32 lbl_805614AC;
extern "C" f32 lbl_805614C4;
struct Timer8013D2C4 {
    u32 t[2];
    inline Timer8013D2C4(f32 v) { fn_8001DAE0(this, v); }
    inline void init(f32 v) { fn_8001DAE0(this, v); }
};
/* The zone system's two effect textures, loaded by name by fn_801414A4
 * ("zonelite.tex" and "zoneglow.tex"); each holds a texture-table slot. */
struct ZoneTextures {
    void *liteTex;
    void *glowTex;
    inline ZoneTextures() { fn_801414A4(this); }
    inline void init() { fn_801414A4(this); }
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
    RingBuf8013D2C4 rb;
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
    s32 r = fn_80207848((void *)s, 1);
    *dst = r;
    if (r == 0) {
        Abend_Panic(base + 0x148, s);
    }
}
extern "C" s32 lbl_8055E1C0;
extern "C" void *fn_80145E70(const char *);
extern "C" void **__AXFXGetLfoSinTable_801769CC(void);
extern "C" u8 *getContestSlotEntry(void *);
extern "C" s32 fn_80171698(void);
extern "C" s32 __AXGetStudio_8000AC2C(void);
extern "C" void *getQuietValueFile(const char *);
extern "C" void releaseValueFile(void *);
extern "C" void fn_802049DC(const char *, void *, f32, f32, f32);
extern "C" char lbl_80559D20;
extern "C" void *fn_8013E6E4(void *arg0);
extern "C" void fn_8002F30C(void *, s32, s32, void (*)(), void (*)());
extern "C" void *fn_801F181C(void *, const char *, void *, void *);
extern "C" void initTimeBonusParams(void *, void *);
extern "C" void fn_8013CC20(void *, s32);
extern "C" void LoadFloatOption(void *, void *, const char *);
extern "C" void Abend_Panic(const char *, ...);
extern "C" void *fn_802C6FC0(const char *, s32, s32);
extern "C" f32 lbl_805614C4;
class TPathDocument;
extern "C" void *fn_8013D8D0(void *out, TPathDocument *document);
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
extern "C" s32 fn_80207848(void *, s32);
extern "C" void *fn_801414A4(void *);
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
extern "C" f64 fn_8002F234(f32);
extern "C" s32 fn_801E9E30(void *, f32 *);
extern "C" s32 fn_80136594(void **, s32, f32 *, f32);
extern "C" s32 fn_80178C9C(void);
extern "C" f32 PSVECSquareDistance(void *, void *);
extern "C" void fn_802A9BFC(void *, void *, s32, s32, s32, s32, s32, f32);
extern "C" f32 lbl_80561504;
extern "C" f32 lbl_80561508;
struct PathNode { u8 data[0x24]; };
struct PathGroup { s32 count; PathNode *nodes; s32 pad[3]; };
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
extern "C" f32 fn_801E7E24(void);
extern "C" void fn_802981F8(void *);
extern "C" f32 *DrawList_getCurrentMatrix(void);
extern "C" s32 GetPlayerCarIndex(s32);
extern "C" void fn_80140D1C(void *, void *, void *);
extern "C" void qsort(void *, u32, u32, int (*)(const void *, const void *));
extern "C" void *memset(void *, s32, u32);
extern "C" void resetAnimPlayer(int);
extern "C" f32 lbl_80561594;
extern "C" f32 lbl_80561598;
extern "C" f32 lbl_8056159C;
extern "C" f32 fn_8001DAF0(f32 *);
extern "C" u8 lbl_8042FB3C[];
extern "C" char lbl_8032C96C[];
extern "C" void destroyEntrySetHolder(int, int);
extern "C" void fn_8001DAE0(void *, f32);
extern "C" f32 lbl_805614FC;
extern "C" f32 lbl_80561500;
extern "C" f32 lbl_80558DC4[];
extern "C" f32 lbl_805614A4;
extern "C" f32 lbl_805614AC;
extern "C" f32 lbl_805614BC;
extern "C" s32 fn_80128670(s32);
extern "C" void fn_80128668(void);
extern "C" f32 fn_8001DAE8(void *);
extern "C" void fn_8001DAE8_2(void *, f32);
extern "C" s32 lbl_802F9398[6];
struct S6_8013D18C { s32 v[6]; };
extern "C" void **operatorNew(s32, void *);
extern "C" f32 lbl_80561498;
extern "C" f32 lbl_805614A4;
extern "C" f32 lbl_805614AC;
extern "C" f32 lbl_80558DC4[];
extern "C" u8 lbl_8055E1BC; /* sudden-death mode is active */
extern "C" char lbl_8032CA64[]; /* "sudden_death" object name */
extern "C" f32 fn_8001DAE8(void *);
extern "C" f32 fn_8013CB3C(void);
extern "C" s32 getGameFlowState(void);
extern "C" int strcmp(const char *, const char *);

extern "C" f32 lbl_80561584;

extern "C" u8 lbl_8032CAC0;
extern "C" s32 fn_8013D224(f32, f32);
extern "C" u8 *getDeitySlot(s32);
extern "C" f32 __fabsf(f32);
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* 28-byte zone/item-group state block: seven raw words copied by value
 * between a saved slot and the live state (fn_80142118, e.g. +0x48 -> +0x64). */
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
extern "C" f32 parseScaledTextNumber(void *, const char *);
extern "C" void hudDrawWidgetPair(void *, const char *, const char *, s32);
extern "C" f32 lbl_805614C0, lbl_805614D0, lbl_8056150C, lbl_80561588, lbl_805615AC;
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
extern "C" void *fn_8002F37C(void *, void (*)(), void (*)(), s32, s32);
extern "C" int sprintf(char *, const char *, ...);
extern "C" char lbl_80559D28, lbl_80559D30, lbl_80559D38, lbl_80559D44, lbl_80559D4C, lbl_80559D50;
extern "C" f32 lbl_805614C4;

// Quaternion and Vec types for vector/quaternion math
typedef struct Vec { f32 x, y, z; } Vec;
typedef struct Quaternion { f32 x, y, z, w; } Quaternion;

// Forward declarations for vector/quaternion functions
extern "C" void PSVECCrossProduct(const Vec *, const Vec *, Vec *);
extern "C" void PSVECNormalize(const Vec* in, Vec* out);

extern "C" void fn_801E9DC4(s16 *);

extern "C" char lbl_80559D40[4];
extern "C" char lbl_80559D58[7];
extern "C" char lbl_80559D60[7];

extern "C" void drawZoneHudPlayer(void *, int);
extern "C" s32 fn_801B8514(void);
  extern "C" u8 *getRegisteredObject(s32);
  extern "C" u32 fn_8013D148(u8 *, f32);
  extern "C" void *fn_802C6C34(s32);
  extern "C" void fn_802C70AC(s32, void *, s32, s32);
  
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
extern "C" void fn_80130980(void *, s32, s32, f32);
extern "C" void fn_801312EC(void *, void *);
extern "C" void fn_80131318(void *);
extern "C" int fn_801609C4(s32);
extern "C" char *__AXGetStackHead(void);
extern "C" void fn_802ADFF4(s32, s32);
extern "C" void fn_802AE02C(s32, s32);
extern "C" void fn_802AE0B8(s32, s32);
extern "C" void fn_802AE168(s32);
extern "C" unsigned int strlen(const char *);
extern "C" char lbl_80559D6C, lbl_80559D84;
extern "C" char lbl_80559D80[1];
extern "C" s8 lbl_8055E1C8;
extern "C" u32 cacheGeneration;
extern "C" u8 lbl_8042FB78[], lbl_8032CA74[];
extern "C" f32 sCurrentGameTime;
extern "C" void *fn_8013E33C(void *, s32);
extern "C" void fn_8013E338(void);

extern "C" s32 fn_8013D1F0(s32);

extern "C" s32 isActiveGameplay(void) {
    /* 1 while the game-flow state reported by getGameFlowState is 2 (active gameplay). */
    return getGameFlowState() == 2;
}

#define GAME_TIME sCurrentGameTime  /* .sbss: current game time in seconds, advanced every frame */
#pragma dont_inline on
extern "C" f32 fn_8013CB3C(void) {
    /* Return the current game time (seconds played). */
    return GAME_TIME;
}
#pragma dont_inline off

/* Return 1 if the object's virtual name equals the given name, 0 otherwise. */
extern "C" s32 fn_8013CB44(const char *name, TObj10 *obj) {
    return strcmp((const char *)obj->v10(), name) == 0;
}

#pragma dont_inline on
#pragma scheduling invalid_target
extern "C" void fn_8013CB90(void *arg0) {
    /* Shift the 2D position at +0x4/+0x8 back by half the velocity at +0x10/+0x14
     * (lbl_80561498 is 0.5). Declaration order fixes the FPR allocation. */
    f32 dy;
    f32 half;
    f32 dx;

    dx = *(f32 *)((u8 *)arg0 + 0x10);
    half = lbl_80561498;
    dy = *(f32 *)((u8 *)arg0 + 0x14);
    *(f32 *)((u8 *)arg0 + 4) = *(f32 *)((u8 *)arg0 + 4) - dx * half;
    *(f32 *)((u8 *)arg0 + 8) = *(f32 *)((u8 *)arg0 + 8) - dy * half;
}

extern "C" f32 lbl_805614A8;
extern "C" f32 lbl_805614B0;
extern "C" f32 PSQUATMultiply(void *, void *);
#pragma processor 750
extern "C" s32 fn_8013CBC0(void *arg0, s32 arg1) {
    void *obj;
    u8 *p;
    volatile f32 sp9C, sp98, sp94, sp90, sp8C, sp88, sp84, sp80, sp7C, sp78, sp74, sp70;
    volatile f32 sp6C, sp68, sp64, sp60, sp5C, sp58, sp54, sp50, sp4C, sp48;
    volatile f32 sp40a, sp44a, sp3C, sp38, sp34, sp30, sp2C, sp28, sp24, sp20;
    volatile f32 sp1C, sp18;
    f32 sp14, sp10, spC, sp8;
    f32 f10, f9, f13, f7, f12, f8, f6, f30, f29;
    f32 f12b, f29b, f4b, f30b, f31b, f13b, f7b, f8b, f6b, f10b, f9b, f5b;
    f32 v26, f26a, v27, f27a, f2v, f0b, f3x, f4x, f1x, f5x, f6x, f3y, f4y;
    f32 f7y, f6y, f5y, f4y2, f1y, f1z, f2z, f0z, f26c;
    volatile f64 paird;
    s32 cond, r29;

#define F(q, o) (*(f32 *)((char *)(q) + (o)))
    r29 = 0;
    p = getRegisteredObject(arg1);
    f10 = F(p, 0x5bc);
    obj = *(void **)((char *)arg0 + 0x104);
    f9 = F(obj, 0);
    f13 = F(p, 0x94) + F(p, 0x54) * f10;
    f7 = F(obj, 0xc);
    f12 = F(p, 0x9c) + F(p, 0x5c) * f10;
    f8 = F(obj, 8);
    f6 = F(obj, 0x14);
    f30 = F(p, 0x120);
    f29 = F(p, 0x118);
    sp88 = f13;
    sp90 = f12;
    sp68 = f13;
    sp6C = f12;
    sp8C = F(p, 0x98) + F(p, 0x58) * f10;
    sp18 = f29;
    sp1C = f30;
    sp60 = f13 + f29 * lbl_805614A0;
    sp64 = f12 + f30 * lbl_805614A0;
    sp58 = f9;
    sp5C = f8;
    sp50 = f7;
    sp54 = f6;
    sp48 = f9 - f7;
    sp4C = f8 - f6;
    sp8 = f7 - f13;
    spC = f6 - f12;
    sp10 = f9 - f13;
    sp14 = f8 - f12;
    cond = (sp10 * sp10 + sp14 * sp14) < (sp8 * sp8 + spC * spC);
    v26 = cond ? lbl_80561498 * F(arg0, 0x128) : lbl_805614A4;
    v27 = cond ? lbl_805614A4 : lbl_80561498 * F(arg0, 0x128);
    f2v = lbl_805614A8;
    f0b = (f32)fn_8002F234(sp48 * sp48 + sp4C * sp4C);
    if (f2v > f0b) {
    } else {
        f2v = f0b;
    }
    f4b = lbl_805614AC / f2v;
    f12b = sp48 * f4b;
    f29b = sp4C * f4b;
    f4x = lbl_805614B0 + v26;
    sp48 = f12b;
    sp4C = f29b;
    f30b = sp58 + f12b * f4x;
    f31b = sp5C + f29b * f4x;
    f13b = -(lbl_805614B0 + v27);
    *(f64 *)&sp40a = (paird = *(f64 *)&sp48);
    f7b = sp6C - f31b;
    f8b = sp68 - f30b;
    f6b = sp60 - f30b;
    f10b = sp44a;
    f9b = -sp40a;
    f5b = sp64 - f31b;
    f26a = f9b;
    sp58 = f30b;
    sp5C = f31b;
    f27a = (f10b * f6b) + (f26a * f5b);
    f0b = (f10b * f8b) + (f26a * f7b);
    sp40a = f10b;
    sp44a = f9b;
    sp50 = sp50 + f12b * f13b;
    sp54 = sp54 + f29b * f13b;
    sp38 = f8b;
    sp3C = f7b;
    sp30 = f6b;
    sp34 = f5b;
    if (f0b * f27a <= lbl_805614A4) {
        f3x = -f10b;
        r29 = 1;
        if ((f26a * f8b + f3x * f7b) > lbl_805614A4) {
        } else if ((f26a * f6b + f3x * f5b) <= lbl_805614A4) {
            goto skip;
        }
        f6x = sp68 - sp50;
        f4y = sp60 - sp50;
        f5x = sp6C - sp54;
        f3y = sp64 - sp54;
        sp28 = f6x;
        sp2C = f5x;
        sp20 = f4y;
        sp24 = f3y;
        if ((f5x * sp40a + (-f6x) * sp44a) > lbl_805614A4) {
        } else if ((f3y * sp40a + (-f4y) * sp44a) <= lbl_805614A4) {
            goto skip;
        }
        r29 = 2;
    }
skip:
    if (r29 == 2 && F(obj, 0x1e) != 0) {
        f7y = F(obj, 8);
        f6y = F(obj, 4);
        f5y = F(obj, 0xc);
        f4y2 = F(obj, 0);
        f2z = f7y + lbl_80561498 * (F(obj, 0x14) - f7y);
        f1y = f6y + lbl_80561498 * (F(obj, 0x10) - f6y);
        sp9C = f2z;
        f0z = f4y2 + lbl_80561498 * (f5y - f4y2);
        sp98 = f1y;
        sp94 = f0z;
        f26c = PSQUATMultiply(obj, (char *)obj + 0xc) * lbl_80561498;
        sp74 = F(obj, 0x20);
        sp70 = f0z;
        sp78 = sp9C;
        f2z = F(p, 0x5bc);
        sp7C = F(p, 0x94) + F(p, 0x54) * f2z;
        sp80 = F(p, 0x98) + F(p, 0x58) * f2z;
        f1z = F(p, 0x5c) * f2z;
        sp84 = F(p, 0x9c) + f1z;
        if (PSVECSquareDistance((f32 *)&sp7C, (f32 *)&sp70) > f26c * f26c) {
            r29 = 1;
        }
    }
    return r29;
#undef F
}
extern "C" f32 lbl_805614B4;
extern "C" f32 lbl_805614B8;
extern "C" f32 PSVECDotProduct(const f32 *, const f32 *);
extern "C" s32 fn_8013CFF0(const f32 *arg0, const f32 *arg1, f32 *arg2) {
    f32 dot;
    f32 mid[3];
    f32 diff[3];
    s32 ret;
    mid[0] = arg0[0] + (arg0[3] - arg0[0]) * 0.5f;
    mid[1] = arg0[1] + (arg0[4] - arg0[1]) * 0.5f;
    mid[2] = arg0[2] + (arg0[5] - arg0[2]) * 0.5f;
    diff[0] = mid[0] - arg1[9];
    diff[1] = mid[1] - arg1[10];
    diff[2] = mid[2] - arg1[11];
    dot = PSVECDotProduct(diff, diff);
    ret = 0;
    if (dot < 275625.0f) {
        ret = PSVECDotProduct(diff, arg1 + 6) > -0.1f;
        if (!ret) {
            diff[0] = arg0[3] - arg1[9];
            diff[1] = arg0[4] - arg1[10];
            diff[2] = arg0[5] - arg1[11];
            ret = PSVECDotProduct(diff, arg1 + 6) > -0.1f;
        }
        if (ret && arg2 != 0) *arg2 = dot;
    }
    return ret;
}

extern "C" u32 fn_8013D148(u8 *arg0, f32 arg1) {
    /* Return the last item whose key (+0x18) is <= arg1 in a 0x24-stride array. */
    #define itemCount (*(s32 *)arg0)
    #define itemBase  (*(u8 **)(arg0 + 4))

    s32 i = 0;
    s32 count = itemCount;
    u8 *items = itemBase;
    u8 *result = items + count * 0x24 - 0x24;
    while (count > 0) {
        u8 *item = items + i;
        if (*(f32 *)(item + 0x18) > arg1) return (u32)result;
        result = item;
        i += 0x24;
        count--;
    }
    return (u32)result;

    #undef itemCount
    #undef itemBase
}

extern "C" u32 fn_8013D18C(u32 arg0) {
    /* Return one of six constant values selected by the given index (modulo 6). */
    u32 index = arg0 % 6;
    s32 values[6];
    s32 *src = lbl_802F9398;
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
extern "C" s32 fn_8013D1F0(s32 index) {
    struct TEntryInfoAccessor {
        virtual void d0();
        virtual void d1();
        virtual u8 *getInfo();
    };
    TEntryInfoAccessor *accessor = (TEntryInfoAccessor *)((void *(*)(void))getDeitySlot)();
    u8 *info = accessor->getInfo();
    return *(s32 *)(info + 0x10);
}

extern "C" s32 fn_8013D224(f32 a, f32 b) {
    /* Compare a and b: return 0 if nearly equal (within epsilon), 1 if a > b, -1 if a < b. */
    f32 diff;
    f32 absDiff;
    f32 signValue;

    diff = a - b;
    absDiff = (f32)__fabs((f64)diff);
    if (absDiff <= lbl_80558DC4[0]) {
        return 0;
    }
    if (diff > lbl_805614A4) {
        signValue = lbl_805614AC;
    } else {
        signValue = lbl_805614BC;
    }
    return (s32)signValue;
}

/* qsort-style comparator: order two entries by the float score at offset 0x18 of each. */
extern "C" void fn_8013D27C(void *lhs, void *rhs) {
    fn_8013D224(*(f32 *)((u8 *)lhs + 0x18), *(f32 *)((u8 *)rhs + 0x18));
}

extern "C" u8 lbl_8032CAC0_vt[48];
extern "C" void **operatorNew(s32, void *);
extern "C" char lbl_80559D18[5];
#pragma dont_inline on
#pragma scheduling invalid_target
extern "C" void fn_8013D288(void) {
#define RegisterClassSlot operatorNew
#define ZstmTag lbl_80559D18
#define ZstmVtable lbl_8032CAC0_vt
    /* Register the "zstm" class: look up its 4-byte slot in the class
       registry and install its vtable there. */
    void **slot = RegisterClassSlot(4, (void *)ZstmTag);
    if (slot != 0) {
        *slot = (void *)ZstmVtable;
    }
#undef RegisterClassSlot
#undef ZstmTag
#undef ZstmVtable
}

#pragma push
#pragma scheduling invalid_target
#pragma dont_inline off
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
    ZoneMaster *obj = (ZoneMaster *)arg0;
    u8 *src = (u8 *)arg1;
    const char *base = (const char *)zoneHudLayout;
    u8 *self = (u8 *)obj;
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
    void *w0 = fn_80145E70(base + 0x0);
    obj->w54 = w0;
    obj->sa.push(w0);
    void *w1 = fn_80145E70(base + 0xC);
    obj->w58 = w1;
    obj->sa.push(w1);
    void *w2 = fn_80145E70(base + 0x1C);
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
    *(void **)(self + 0xB8) = fn_8002F37C(operatorNewArray(n * 0x12C + 0x10, base + 0x78), (void (*)())fn_8013E6E4, 0, 0x12C, n);
    *(s32 *)(self + 0x130) = 0;
    for (s32 off = 0, i = 0; i < *(s32 *)(self + 0xBC); src += 0x78, off += 0x12C, i++) {
        *(bool *)((u8 *)(*(void **)(self + 0xB8)) + off + 0x118) = (*(s32 *)(src + 0x20) == 0x50);
        if (((u8 *)(*(void **)(self + 0xB8)) + off)[0x118] != 0) {
            *(s32 *)(self + 0x130) += 1;
        }
    }
    *(s32 *)(self + 0x60) = 0;
    u8 *mgr = getContestSlotEntry(*__AXFXGetLfoSinTable_801769CC());
    if (((V30 *)*(void **)(mgr + 0x20))->v30(base + 0x88, 1) != 0) {
        *(s32 *)(self + 0x60) = fn_80171698();
    }
    mgr = getContestSlotEntry(*__AXFXGetLfoSinTable_801769CC());
    s32 res18 = ((V18 *)*(void **)(mgr + 0x20))->v18(base + 0x98, &lbl_80559D20);
    s32 studio = __AXGetStudio_8000AC2C();
    char buf[256];
    boundedSprintf(buf, 0x100, base + 0xA4, studio, res18);
    void *docA = getQuietValueFile(buf);
    void *docB = getQuietValueFile(base + 0xB0);
    if (docA != 0) {
        void *attr = 0;
        if (docB != 0 && ((V08_10 *)docB)->v10(&lbl_80559D28) != 0) {
            attr = ((V08_10 *)docB)->v08(&lbl_80559D28);
        }
        initTimeBonusParams(lbl_8042FB3C, attr);
        void **p64 = operatorNew(8, (void *)(base + 0xC0));
        if (p64 != 0) {
            p64 = (void **)fn_8013D8D0(p64, (TPathDocument *)docA);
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
    fn_802049DC(base + 0xE8, lbl_8042FB3C + 0x24, lbl_80561498, lbl_805614C8, lbl_805614CC);
    fn_802049DC(base + 0xFC, lbl_8042FB3C + 0x20, lbl_805614CC, lbl_805614C4, lbl_805614CC);
    fn_802049DC(base + 0x110, lbl_8042FB3C + 0x1C, lbl_805614CC, lbl_805614D0, lbl_805614CC);
    fn_802049DC(base + 0x120, lbl_8042FB3C + 0x18, lbl_805614C4, lbl_805614D4, lbl_805614C4);
    *(f32 *)(self + 0x268) = lbl_805614AC;
    ((void (*)(s32, const char *, void *))LoadFloatOption)(4, base + 0x12C, self + 0x268);
    const char *s1 = base + 0x13C;
    s32 r1 = fn_80207848((void *)s1, 1);
    *(s32 *)(self + 0x270) = r1;
    if (r1 == 0) {
        Abend_Panic(base + 0x148, s1);
    }
    const char *s2 = base + 0x15C;
    s32 r2 = fn_80207848((void *)s2, 1);
    *(s32 *)(self + 0x278) = r2;
    if (r2 == 0) {
        Abend_Panic(base + 0x148, s2);
    }
    const char *s3 = base + 0x168;
    s32 r3 = fn_80207848((void *)s3, 1);
    *(s32 *)(self + 0x27C) = r3;
    if (r3 == 0) {
        Abend_Panic(base + 0x148, s3);
    }
    const char *s4 = base + 0x178;
    s32 r4 = fn_80207848((void *)s4, 1);
    *(s32 *)(self + 0x274) = r4;
    if (r4 == 0) {
        Abend_Panic(base + 0x148, s4);
    }
    *(s32 *)(self + 0x288) = -1;
    self[0x26C] = 0;
    *(void **)(self + 0xB4) = fn_802C6FC0(base + 0x184, 0, 0);
    *(s32 *)(self + 0x254) = fn_80207848((void *)(base + 0x194), 1);
    self[0x258] = 0;
    return self;
}
#pragma pop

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
extern "C" s32 fn_80207848(void *, s32);
extern "C" void *fn_801414A4(void *);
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

extern "C" s32 fn_8013D890(s32 object, s32 deleteFlag) {
    /* Deleting-destructor helper: free `object` (MemFree mode 3) when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) fn_80128668();
    return object;
}

extern "C" s32 fn_8013DDD4(TObjC *, const char *);
extern "C" s32 fn_8013DE7C(TObj60 *, const char *);
extern "C" void fn_8013DF24(void *, void *, void *);
extern "C" void fn_8013E054(void *, void *, f32);
extern "C" void fn_8013E19C(void *, f32);
extern "C" void fn_8013E2AC(void *, void *);
extern "C" f32 fn_8013E300(void *);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma dont_inline on
extern "C" void *fn_8013D8D0(void *out, TPathDocument *document) {
    char name[32];
    PathData *data=(PathData *)out;
    const char *base=(const char *)zoneHudLayout;
    int n=fn_8013DDD4((TObjC *)document,base+0x1a8);
    data->count=n;
    data->groups=(PathGroup *)fn_8002F37C(operatorNewArray(n*0x14+0x10,base+0x1b4),0,(void (*)())fn_8013E33C,0x14,n);
    f32 factor=lbl_805614C4;
    int index=0, groupIndex=0;
    while (document->child(index)) {
        TPathElement *element=(TPathElement *)document->child(index);
        if(fn_8013CB44(base+0x1a8,(TObj10 *)element)) {
            PathGroup *previous=groupIndex>0 ? data->groups : 0;
            PathGroup *group=&data->groups[groupIndex];
            if(previous) {
                int count=previous->count;
                group->count=count;
                group->nodes=(PathNode *)fn_8002F37C(operatorNewArray(count*0x24+0x10,&lbl_80559D30),fn_8013E338,0,0x24,count);
                TPathValue *attr=(TPathValue *)element->attribute(&lbl_80559D38);
                TVec2 tangent=attr->vector(lbl_80559D40);
                float scale=getDifficultySettingFloat(base+0x1c0);
                scale=factor*fn_8013E300(&tangent)*scale;
                for(int i=0;i<group->count;i++) {
                    fn_8013E2AC(&group->nodes[i],&previous->nodes[i]);
                    fn_8013E19C(&group->nodes[i],scale);
                }
            } else {
                int count=fn_8013DE7C((TObj60 *)element,&lbl_80559D38);
                group->count=count;
                group->nodes=(PathNode *)fn_8002F37C(operatorNewArray(count*0x24+0x10,&lbl_80559D44),fn_8013E338,0,0x24,count);
                TPathValue *attr=(TPathValue *)element->attribute(&lbl_80559D28);
                float scale=attr->number(base+0x1d0,lbl_805614AC);
                scale=getDifficultySettingFloat(base+0x1c0)*scale;
                int used=0;
                for(int j=0;element->child(j);j++) {
                    TPathElement *node=(TPathElement *)element->child(j);
                    if(fn_8013CB44(&lbl_80559D38,(TObj10 *)node)) {
                        fn_8013E054(&group->nodes[used],node,scale);
                        used++;
                    }
                }
            }
            for(int j=0;j<group->count;j++) {
                PathNode *node=&group->nodes[j];
                if(node->data[0x1e]) {
                    PathNode *before=0,*after=0;
                    for(unsigned int k=1;k<(unsigned int)group->count;k++) {
                        before=&group->nodes[(group->count+(j-k))%group->count];
                        if(!before->data[0x1e])break;
                    }
                    for(int k=1;k<group->count;k++) {
                        after=&group->nodes[(group->count+j+k)%group->count];
                        if(!after->data[0x1e])break;
                    }
                    fn_8013DF24(node,before,after);
                }
            }
            *(f32 *)((char *)group+8)=getDifficultySettingFloat(base+0x1e0);
            group->pad[1]=1;
            group->pad[2]=10;
            sprintf(name,base+0x1f0,groupIndex+1);
            if(document->has(name)) {
                TDispatchStringInt20 *settings=(TDispatchStringInt20 *)document->find(name);
                group=&data->groups[groupIndex];
                if(settings) {
                    group->pad[1]=settings->v20(&lbl_80559D4C,groupIndex+1);
                    group->pad[2]=settings->v20(&lbl_80559D50,10);
                } else {
                    group->pad[1]=groupIndex+1;
                    group->pad[2]=10;
                }
                group->pad[2]=(s32)((f32)group->pad[2]*getDifficultySettingFloat(base+0x200));
            } else {
                group=&data->groups[groupIndex];
                group->pad[1]=groupIndex+1;
                group->pad[2]=10;
                group->pad[2]=(s32)((f32)group->pad[2]*getDifficultySettingFloat(base+0x200));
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
// Count elements in the collection whose name matches, as tested by fn_8013CB44.
extern "C" s32 fn_8013DDD4(TObjC *collection, const char *name) {
    s32 count = 0;
    s32 index = 0;

    while (collection->vC(index) != 0) {
        if (fn_8013CB44(name, (TObj10 *)collection->vC(index))) {
            count++;
        }
        index++;
    }
    return count;
}

#pragma dont_inline on
/* Count how many elements in the container have the given name (compared via fn_8013CB44). */
extern "C" s32 fn_8013DE7C(TObj60 *container, const char *name) {
    s32 count = 0;
    s32 index = 0;

    while (container->v60(index) != 0) {
        if (fn_8013CB44(name, (TObj10 *)container->v60(index))) {
            count++;
        }
        index++;
    }
    return count;
}

#pragma push
#pragma processor 750
extern "C" void fn_8013DF24(void *arg0, void *arg1, void *arg2) {
    f32 *from = (f32 *)arg1;
    f32 *to = (f32 *)arg2;
    f32 *out = (f32 *)arg0;
    f32 s[2], e[2], d[2], c[2], o[2];
    f32 unit = 0.0f;
    u32 i = 0;
    f32 one = 1.0f;
    f32 temp;
    do {
        s[0] = from[0];
        s[1] = from[2];
        e[0] = to[0];
        e[1] = to[2];
        { __typeof__(e[0]) t0 = e[0], t1 = s[0]; d[0] = t0 - t1; }
        d[1] = e[1] - s[1];
        f32 length = (f32)fn_8002F234(d[0] * d[0] + d[1] * d[1]);
        i++;
        f32 scale = one / length;
        c[0] = out[0];
        temp = d[0];
        d[0] = temp * (one / length);
        o[0] = c[0] - s[0];
        d[1] = d[1] * (one / length);
        c[1] = out[2];
        o[1] = c[1] - s[1];
        from += 3;
        to += 3;
        f32 p = d[0] * o[0] + d[1] * o[1];
        c[0] = s[0] + d[0] * p;
        c[1] = s[1] + d[1] * p;
        out[0] = c[0];
        out[1] = unit;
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
    TVec2 center = ((TVec2 (*)(void *, const char *))(*(void ***)objPtr)[0x3C / 4])(objPtr, lbl_80559D58);
    TVec2 tanv = ((TVec2 (*)(void *, const char *))(*(void ***)objPtr)[0x3C / 4])(objPtr, lbl_80559D40);
    f32 a = center.x;
    f32 b = center.y;
    register f32 c = tanv.x;
    f32 d = tanv.y;
    f32 negAngle = -angle;
    f32 nc = -c;
    *(f32 *)(out + 4) = lbl_805614A4;
    *(f32 *)(out + 0x10) = lbl_805614A4;
    *(f32 *)(out + 0xC) = a + d * angle;
    *(f32 *)(out + 0x8) = b + nc * negAngle;
    *(f32 *)(out + 0x0) = a + d * negAngle;
    *(f32 *)(out + 0x14) = b + nc * angle;
    fn_801E9DC4((s16 *)(out + 0x1C));
    register u8 flag = ((u8 (*)(void *, const char *))(*(void ***)objPtr)[0xC / 4])(objPtr, lbl_80559D60);
    *(u8 *)(out + 0x1E) = flag;
    if (flag) {
        *(f32 *)(out + 0x20) = ((f32 (*)(void *, const char *))(*(void ***)objPtr)[0x24 / 4])(objPtr, lbl_80559D60);
    }
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
// Overload: used by fn_8013E19C for f32 return, fn_80140B98 uses the void version
extern "C" f32 PSQUATMultiply(void *, void *);
extern "C" void PSQUATMultiply_v(const Quaternion* a, const Quaternion* b, Quaternion* prod);

// Wrapper that matches the 2-arg call signature used in fn_80140B98 and fn_8013E19C
static inline f32 PSQUATMultiply_f32(void *a, void *b) {
    return PSQUATMultiply(a, b);
}
extern "C" f32 lbl_80561498, lbl_805614A4;
#pragma push
#pragma processor 750
extern "C" void fn_8013E19C(void *arg0, float arg1)
{
  int s[9];
  float *p = (float *) arg0;
  float unit = lbl_805614A4;
  void *other;
  p[4] = unit;
  p[1] = unit;
  float t = arg1 / PSQUATMultiply(arg0, ((char *) arg0) + 0xC);
  float c = p[4];
  float g = p[0];
  float d = p[1];
  float b = p[2];
  float e = p[3];
  float a = p[5];
  float y = d + (lbl_80561498 * (c - d));
  float z = g + (lbl_80561498 * (e - g));
  float x = b + (lbl_80561498 * (a - b));
  *((float *) (&s[8])) = x;
  *((float *) (&s[6])) = z;
  *((float *) (&s[7])) = y;
  float qx;
  float qy = y + (t * (d - y));
  float qz = z + (t * (g - z));
  float rx = x + (t * (a - x));
  float ry = y + (t * (c - y));
  float rz = z + (t * (e - z));
  *((float *) (&s[5])) = x + (t * (b - x));
  *((float *) (&s[3])) = qz;
  *((float *) (&s[4])) = qy;
  *((float *) (&s[0])) = rz;
  *((float *) (&s[2])) = rx;
  *((float *) (&s[1])) = ry;
  p[5] = rx;
  p[2] = x + (t * (b - x));
  p[0] = qz;
  p[1] = qy;
  p[3] = rz;
  p[4] = ry;
}
#pragma pop

/* Copies one path node over another: the six words of its two edge points, the float at
   0x18, the short at 0x1C, the flag byte at 0x1E and the value at 0x20. fn_8013D8D0
   starts a new path group by copying the previous group's nodes and then scaling the
   copies with fn_8013E19C. */
extern "C" void fn_8013E2AC(void *destPtr, void *srcPtr) {
    /* A path node as fn_8013E054 builds it: the two 3D points of the road's edges at
       this node (their y is the constant at lbl_805614A4), a short written through
       fn_801E9DC4, a flag byte read off the node's source element and, when that flag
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
extern "C" f64 fn_8002F234(f32);
#pragma scheduling on
extern "C" f32 fn_8013E300(void * __restrict vec) {
    /* Return the length of the 2D vector {x, y} at vec (sqrt of x*x + y*y). */
    const f32 *p = (const f32 *)vec;
    f32 y = p[1];
    f32 x = p[0];
    return (f32)fn_8002F234(x * x + y * y);
}
/* Element-constructor callback for the 0x24-byte PathNode arrays of a path group:
 * fn_8013D8D0 hands it to the runtime array constructor fn_8002F37C, which calls
 * it as ctor(node, 1) for every node it lays out.  A PathNode is plain data that
 * fn_8013E054/fn_8013E2AC fill in afterwards, so there is nothing to initialize. */
extern "C" void fn_8013E338(void) {

}

extern "C" void *fn_8013E33C(void *object, s32 deleteFlag) {
    /* Destroying destructor for a path/group object: free its owned buffer at +4
     * (allocated with a 0x10-byte header) and optionally delete the object. */
    void *buffer;
    if (object != 0) {
        buffer = *(void **)((u8 *)object + 4);
        if (buffer != 0) {
            fn_80128670((s32)buffer - 0x10);
        }
        *(void **)((u8 *)object + 4) = 0;
        if (deleteFlag > 0) {
            ((void (*)(void *))fn_80128668)(object);
        }
    }
    return object;
}

/* The game's one global time-bonus / race-rule block (the .bss block
 * lbl_8042FB3C, 0x3C bytes).  initTimeBonusParams fills it from the zone's attribute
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
#define gTimeBonus (*(TimeBonusParams *)lbl_8042FB3C)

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
/* Initialize this object's float scale/weight fields (0x98..0xD8) to their default values. */
extern "C" void *fn_8013E6E4(void *self) {
    fn_8001DAE0((u8 *)self + 0x98, 1.0f);
    fn_8001DAE0((u8 *)self + 0xA0, 1.25f);
    fn_8001DAE0((u8 *)self + 0xA8, 1.25f);
    fn_8001DAE0((u8 *)self + 0xB0, 1.25f);
    fn_8001DAE0((u8 *)self + 0xB8, 1.65f);
    fn_8001DAE0((u8 *)self + 0xC0, 1.0f);
    fn_8001DAE0((u8 *)self + 0xC8, 0.5f);
    fn_8001DAE0((u8 *)self + 0xD0, 0.5f);
    fn_8001DAE0((u8 *)self + 0xD8, 0.5f);
    return self;
}
#pragma pop
extern "C" void fn_802C6CF8(s32);
extern "C" void fn_802CAC54(s32);
extern "C" void fn_8002F6AC(s32, void *);
extern "C" void *fn_8013E33C(void *, s32);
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
        fn_802C6CF8(*(s32 *)(self+0xB4));  /* release the stream/handle at +0xB4 */
        i=0; offset=0;
        while (i<*(s32 *)(self+0xC)) {  /* every object loaded into the +8 array */
            obj=*(VObj **)(*(u8 **)(self+8)+offset);
            if (obj != 0) obj->destroy(1);
            offset+=4; i++;
        }
        fn_802CAC54(*(s32 *)(self+0xA0));  /* the five zone textures */
        fn_802CAC54(*(s32 *)(self+0xA4));
        fn_802CAC54(*(s32 *)(self+0xA8));
        fn_802CAC54(*(s32 *)(self+0xAC));
        fn_802CAC54(*(s32 *)(self+0xB0));
        obj=*(VObj **)(self+0x64);  /* the path data ... */
        if (obj != 0) {
            fn_8002F6AC(*(s32 *)((u8 *)obj+4),(void *)fn_8013E33C);  /* ... whose groups were allocated with fn_8013E33C as their destructor */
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
        if (obj != 0) fn_80128670((s32)obj-0x10);  /* destroy the "ZoneMaster::tab" heap */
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
        if ((u32)self+0xC0 != 0) { if ((u32)self+0xC0 != 0) *(s32 *)(self+0xC0)=0; }  /* ~RingBuf8013D2C4() */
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

extern "C" void fn_8013EB0C(void *owner, s32 index) {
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
    f32 elapsed = fn_8013CB3C() - *(f32 *)(self + 0x290);
    u8 *obj = *(u8 **)(self + 0xB8) + GetPlayerCarIndex(0) * 0x12C;
    Vec3 b;
    u8 *item = *(u8 **)(obj + 0x104);
    if (item != 0) {
        s32 idx = *(s32 *)(obj + 0xE8);
        s32 total = *(s32 *)(lbl_8042FB3C + 4);
        if (total - idx < 3) {
            Vec3 a;
            while (item[0x1E] != 0) {
                PathNode *nodes = PathGroupAt(self)->nodes;
                PathNode *last = &PathGroupAt(self)->nodes[PathGroupAt(self)->count] - 1;
                item = (PathNode *)item == last ? (u8 *)nodes : item + 0x24;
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
                if (*(u8 **)(self + 0x28C) != item) {
                    *(u8 **)(self + 0x28C) = item;
                    *(f32 *)(self + 0x290) = fn_8013CB3C();
                }
                a = *(Vec3 *)item;
                b = *(Vec3 *)(item + 0xC);
                y = a.f[1] > b.f[1] ? a.f[1] : b.f[1];
                y = lbl_80561508 + y;
                b.f[1] = y;
                a.f[1] = y;
                r7 = 0;
                r9 = 0x48;
                if (*(s32 *)(self + 0x68) == *(s32 *)(lbl_8042FB3C + 0x14) - 1) {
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
            spread = lbl_80561498;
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
                if (ok != 0 && fn_8013CFF0((f32 *)item, pos, &dist) != 0) {
                    Entry *e;
                    s32 v;
                    u8 *p;
                    if (list.count + 1 > list.cap) break;
                    p = item;
                    v = 0;
                    do {
                        fn_801E9E30(item + 0x1C, (f32 *)p);
                        *(f32 *)(p + 4) += spread;
                        v++;
                        p += 0xC;
                    } while ((u32)v < 2);
                    e = &list.data[list.count++];
                    e->item = item;
                    e->dist = (f32)fn_8002F234(dist);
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
        f32 v = fn_801E7E24();
        if (!((f32)__fabs((f64)v) <= *(f32 *)&lbl_80558DC4)) {
            u32 pp;
            s32 off;
            k = 0;
            off = 0;
            for (; k < list.count; off += 8, k++) {
                it = *(u8 **)((u8 *)list.data + off);
                pp = *(u32 *)((u8 *)list.data + off);
                if (it[0x1E] == 0) {
                    w = 0;
                    do {
                        fn_802981F8(it);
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
extern "C" f32 lbl_80561510;
extern "C" f32 lbl_80561514;
extern "C" void fn_802AE220(int);
extern "C" int fn_8001DFCC(void);
extern "C" f32 fn_8013EFB0(f32 value) {
    /* Shift a screen X coordinate relative to the 320.0f centre line (half of the
     * 640-wide frame); counterpart of fn_8013EFBC's reflected 240.0f offset. */
    return value - lbl_80561510;
}

extern f32 lbl_80561514;
extern f32 lbl_80561510;
extern void fn_802AE220(int);
extern int fn_8001DFCC(void);
extern f32 lbl_805614A4;
extern f32 lbl_805614AC;
extern f32 lbl_80561530;
extern f32 lbl_80561538;
extern f32 lbl_8056153C;
extern f32 lbl_80561540;
extern f32 lbl_80561498;
extern f32 lbl_805614FC;
extern f32 lbl_80561500;
extern "C" void fn_8001DAE0(void *, f32);
/* Returns lbl_80561514 (240.0f) minus value: the reflected distance fed to the
   HUD gauge/text drawing path (the counterpart of fn_8013EFB0's 320.0f offset). */
#pragma dont_inline on
extern "C" f32 fn_8013EFBC(f32 value) { return lbl_80561514 - value; }
#pragma dont_inline reset

#pragma scheduling invalid_target
extern "C" unsigned int fn_8013EFC8(const void *zoneMaster, int index) {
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
#define kFloatEps        lbl_80558DC4
#define StopEffects      fn_802AE220
#define ShowContinueMenu fn_8001DFCC
    /* RealName: CheckZoneMasterMotion. When the master's motion (+0x250) is
       near zero, optionally notify it and stop its effects; otherwise just
       notify it. Show the continue overlay if queried, and report whether its
       event-state field (+0x134) is anything but 4. */
    f32 magnitude = (f32)__fabs((f64)*(const f32 *)((const u8 *)zoneMaster + 0x250));
    if (magnitude <= *(f32 *)&kFloatEps) {
        if (*(const u8 *)((const u8 *)zoneMaster + 0x13C) != 0)
            ((ZoneQuery *)zoneMaster)->notify(index);
        s32 effectHandle = *(const s32 *)((const u8 *)zoneMaster + 0x140);
        if (effectHandle != 0)
            ((void (*)(s32, s32))StopEffects)(effectHandle, 0);
    } else {
        ((ZoneQuery *)zoneMaster)->notify(index);
    }
    if (((ZoneQuery *)zoneMaster)->needsContinue())
        ShowContinueMenu();
    return *(const s32 *)((const u8 *)zoneMaster + 0x134) != 4;
#undef kFloatEps
#undef StopEffects
#undef ShowContinueMenu
}
#pragma scheduling on
extern "C" s32 fn_8013F088(void *zoneMaster) {
    /* Zone-master predicate: true when its event-state field (+0x134) equals 2. */
    return (*(s32 *)((u8 *)zoneMaster + 0x134) - 2) == 0;
}

/* Tail-call thunk: forwards to drawZoneHudPlayer, the per-player HUD effect update.
 * The no-argument function-pointer cast makes the compiler emit a tail branch. */
extern "C" void fn_8013F09C(void) {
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
extern "C" void fn_80147F30(unsigned long, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" void *fn_80147C50(u32, s32, f32);
extern "C" void fn_801476D8(void *, void *, s32);
extern "C" void fn_80147EE0(void *, f32);
extern "C" void fn_80147BD0(s32, s32, s32, s32, s32, f32);
extern "C" void hudPrintFormatted(void *, void *, const char *, f64, ...);
extern "C" f32 lbl_8056154C;
extern "C" void fn_801476C4(void *arg0);
extern "C" void fn_8013CB90(void *arg0);
/* The 0x28-byte sprite record the HUD art carries: a screen position and a
 * size, plus the four parameters fn_801476D8 draws the corners with.
 * fn_8013CB90 rewinds its position by half its size and fn_80147EE0 scales the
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
#pragma scheduling invalid_target
extern "C" void fn_8013F0A0(void *arg0, void *arg1, void *arg2) {
    struct VStringFloat { virtual void d0(); virtual void d1(); virtual u8 *v10(const char *, f32); };
    struct RenderData { u32 f0; u32 f4; u32 f8; u32 fC; f32 f10; f32 f14; f32 f18; f32 f1C; f32 f20; f32 f24; };
    f32 delta, normalized, progress, scale, factor, f28, f27, f29;
    register u8 *dataObj;
    register char *labels;
    s32 drawCount, active = 0;
    s32 enabled;
    void *result;
    void *firstResult;
    RenderData data;
    enabled = *(s32 *)((u8 *)arg2 + 0x104);
    dataObj = (u8 *)arg2;
    labels = (char *)zoneHudLayout;
    if (enabled != 0) {
        delta = fn_8001DAE8(dataObj + 0xC8) - *(f32 *)(dataObj + 0xCC);
        scale = lbl_805614A4;
        active = 0;
        if (delta >= lbl_805614A4) {
            if (delta < *(f32 *)(dataObj + 0xC8)) active = 1;
        }
        if (active != 0) {
            delta = (fn_8001DAF0((f32 *)(dataObj + 0xC8)) - lbl_80561498) / lbl_80561498;
            factor = lbl_805614AC;
            factor = factor > delta ? factor : delta;
            factor = factor > lbl_805614A4 ? lbl_805614A4 : factor;
            scale = lbl_805614A4 + factor * lbl_805614AC;
        } else scale = lbl_805614AC;
        delta = fn_8013CB3C() - *(f32 *)(dataObj + 0x84);
        delta = (delta - *(f32 *)(lbl_8042FB3C + 0x24) - lbl_805614A4) / (*(f32 *)(lbl_8042FB3C + 0x20) - lbl_805614A4);
        normalized = lbl_805614AC;
        normalized = normalized < delta ? delta : normalized;
        normalized = normalized > lbl_805614A4 ? lbl_805614A4 : normalized;
        factor = normalized * lbl_805614BC;
        progress = lbl_805614AC + factor;
        firstResult = ((VStringFloat *)*(void **)((u8 *)arg0 + 0x54))->v10(labels + 0x394, factor);
        f28 = *(f32 *)((u8 *)firstResult + 0x10) * scale;
        f27 = *(f32 *)((u8 *)firstResult + 4);
        f29 = *(f32 *)((u8 *)firstResult + 8);
        drawCount = (s32)(lbl_80561520 * progress);
        if (drawCount > 0) {
            ((void (*)(unsigned long, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32))fn_80147F30)((unsigned long)0xFF00FF00, drawCount, *(s32 *)((u8 *)arg0 + 0xB0), f27, f29, f28, lbl_805614A4, lbl_80561524, lbl_80561528, lbl_805614A4, lbl_805614A4, lbl_805614AC, lbl_805614AC);
            ((void (*)(unsigned long, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32))fn_80147F30)((unsigned long)0xFF000000, 1, *(s32 *)((u8 *)arg0 + 0xB0), f27, f29, f28, lbl_805614A4, lbl_80561524, lbl_8056152C, lbl_805614A4, lbl_805614A4, lbl_805614AC, lbl_805614AC);
            ((void (*)(unsigned long, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32))fn_80147F30)((unsigned long)0xFF000000, 1, *(s32 *)((u8 *)arg0 + 0xB0), f27, f29, f28, lbl_805614A4, lbl_80561524 + lbl_80561528 * (f32)drawCount, lbl_8056152C, lbl_805614A4, lbl_805614A4, lbl_805614AC, lbl_805614AC);
        }
        ((VStringFloat *)*(void **)((u8 *)arg0 + 0x54))->v10(labels + 0x3A0, 0.0f);
        result = ((VStringFloat *)*(void **)((u8 *)arg0 + 0x54))->v10(labels + 0x3B0, 0.0f);
        data = *(RenderData *)result;
        *(f32 *)&data.f4 = *(f32 *)((u8 *)firstResult + 4);
        *(f32 *)&data.f8 = *(f32 *)((u8 *)firstResult + 8);
        fn_8013CB90(&data);
        fn_80147EE0(&data, scale);
        delta = (progress - lbl_80561530) / lbl_80561534;
        factor = lbl_805614AC;
        factor = factor < delta ? delta : factor;
        factor = factor > lbl_805614A4 ? lbl_805614A4 : factor;
        fn_801476D8(&data, fn_80147C50(0xFFFFFF, -1, lbl_805614AC + factor * lbl_805614BC), *(s32 *)((u8 *)arg0 + 0xAC));
    }
}
#pragma scheduling on
/* Empty no-op stage of the zone HUD draw pass (drawZoneHudPlayer): called with no
 * arguments between the progress-gauge stage fn_8013F0A0 and the icon/text
 * stage fn_8013F580, and its body compiles to a bare 'blr'.  The original
 * kept the call site, so the (empty) function has to stay in the build. */
extern "C" void fn_8013F434(void) {

}

extern "C" f32 lbl_80561530;
extern "C" f32 lbl_80561538;
extern "C" f32 lbl_8056153C;
extern "C" f32 lbl_80561540;
extern "C" f32 lbl_805614A4, lbl_805614AC, lbl_80561530, lbl_80561538, lbl_8056153C, lbl_80561540;
#pragma push
#pragma processor 750
#pragma scheduling on
#pragma dont_inline on
/* Remap value from [0.2, 0.8] into [0,1], clamp it there, then scale into [-200,200]. */
extern "C" s32 fn_8013F438(f32 value) {
    f32 normalized = (value - 0.2f) / 0.6f;
    f32 clamped = (1.0f < normalized) ? 1.0f : normalized;
    clamped = (clamped > 0.0f) ? clamped : 0.0f;
    return (s32)(lbl_8056153C + clamped * lbl_80561540);
}
#pragma dont_inline reset
#pragma pop
extern float lbl_805614A4, lbl_805614AC, lbl_805614F8, lbl_80561518, lbl_80561544, lbl_80561548;
#pragma scheduling on
extern "C" void fn_8013F498(void *arg0, void *arg1, f32 farg0_in) {
    struct Vec2 {
        f32 x, y;
        Vec2(f32 x_, f32 y_) : x(x_), y(y_) {}
        void addTo(Vec2 *out, const Vec2 &o) const {
            out->x = x + o.x;
            out->y = y + o.y;
        }
    };
    f32 farg0 = farg0_in;
    f32 var_f3 = lbl_805614AC;
    f32 temp_f0 = (farg0 - lbl_805614A4) / var_f3;
    var_f3 = var_f3 < temp_f0 ? var_f3 : temp_f0;
    var_f3 = var_f3 > lbl_805614A4 ? var_f3 : lbl_805614A4;
    farg0 = farg0 * farg0;
    f32 var_f4 = lbl_805614AC;
    f32 temp_f6 = lbl_80561544 + var_f3 * lbl_805614F8;
    f32 temp_f7;
    f32 temp_f8 = temp_f6 * lbl_80561518;
    f32 temp_f0_2 = (farg0 - lbl_805614A4) / var_f4;
    var_f4 = var_f4 < temp_f0_2 ? var_f4 : temp_f0_2;
    var_f4 = var_f4 > lbl_805614A4 ? var_f4 : lbl_805614A4;
    temp_f7 = lbl_805614A4 + var_f4 * lbl_80561548;
    Vec2 center(lbl_805614A4, temp_f7);
    center.addTo((Vec2 *)arg0, Vec2((f32)(-temp_f6), temp_f8));
    center.addTo((Vec2 *)arg1, Vec2(temp_f6, (f32)(-temp_f8)));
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
        diff = fn_8001DAE8(self + 0x74) - *(f32 *)(self + 0x78);
        active = 0;
        if (diff >= lbl_805614A4 && diff < *(f32 *)(self + 0x74)) active = 1;
        if (active) {
            ratio = (fn_8001DAF0((f32 *)(self + 0x74)) - lbl_80561538) / lbl_8056154C;
            ratio = lbl_805614AC < ratio ? lbl_805614AC : ratio;
            ratio = ratio > lbl_805614A4 ? ratio : lbl_805614A4;
            opacity = lbl_805614A4 + ratio * lbl_805614AC;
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
                scaledSize = draw.size * lbl_80561498;
                *(f32 *)&draw.b[0] -= scaledSize * (f32)*(s32 *)(other + 0x74);
                for (i = 0; i < *(s32 *)(other + 0x74); ++i) {
                    fn_80147BD0((s32)&draw, (s32)icon, -1, -1, *(s32 *)(self + 0xAC), opacity);
                    *(f32 *)&draw.b[0] += draw.size;
                }
            }
        } else {
            diff = fn_8001DAE8(self + 0x6C) - *(f32 *)(self + 0x70);
            active = 0;
            if (diff >= lbl_805614A4 && diff < *(f32 *)(self + 0x6C)) active = 1;
            if (active) {
                ratio = (fn_8001DAF0((f32 *)(self + 0x6C)) - lbl_80561538) / lbl_8056154C;
                ratio = lbl_805614AC < ratio ? lbl_805614AC : ratio;
                ratio = ratio > lbl_805614A4 ? ratio : lbl_805614A4;
                opacity = lbl_805614A4 + ratio * lbl_805614AC;
                item = (*(Lookup **)(self + 0x54))->find(labels + 0x3FC);
                if (item) {
                    s32 nextIndex = *(s32 *)(self + 0x68) + 1;
                    text2 = *(TextStyle *)item;
                    text2.size *= lbl_80561550;
                    text2.color = 0xFFFFFF;
                    hudPrintFormatted(item, &text2, labels + 0x430, opacity, nextIndex);
                }
            }
        }
    }
}
extern "C" s32 fn_8013F438(f32);
extern "C" void fn_8013F498(void *, void *, f32);
extern "C" f32 fn_8013EFBC(f32);
extern "C" void drawScaledText(s32, s32, void *, f32, f32, f32);
#pragma dont_inline fn_8013F438
extern "C" void fn_8013F918(void *arg0, void *arg1, void *arg2)
{
  u8 *a0 = (u8 *) arg0;
  u8 *b = (u8 *) arg2;
  f32 outA[2];
  f32 outB[2];
  f32 tmp = fn_8001DAE8(b + 0xA8) - (*((f32 *) (b + 0xAC)));
  s32 flag = 0;
  if ((tmp >= lbl_805614A4) && (tmp < (*((f32 *) (b + 0xA8)))))
  {
    flag = 1;
  }
  if (flag != 0)
  {
    f32 v = fn_8001DAF0((f32 *) (b + 0xA8));
    s32 c = fn_8013F438(v);
    s32 col = (c << 24) | 0xFF7F00;
    fn_8013F498(outA, outB, v);
    f32 t = (v - lbl_805614E4) / lbl_80561554;
    f32 f = lbl_805614AC;
    f = (f < t) ? (f) : (t);
    f = (f > lbl_805614A4) ? (f) : (lbl_805614A4);
    f32 res = lbl_80561558 + (f * lbl_8056155C);
    ((void (*)(s32, s32, void *, f32, f32, f32, ...)) drawScaledText)(col, 0xC, &lbl_8032C96C, res, lbl_805614A4, fn_8013EFBC(outA[1]));
  }
  f32 x = *((f32 *) (b + 0x94));
  if (x < (*((f32 *) (lbl_8042FB3C + 8))))
  {
    f32 q = x / (*((f32 *) (lbl_8042FB3C + 8)));
    f32 one = lbl_805614AC;
    f32 diff = one - q;
    ((void (*)(s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32)) fn_80147F30)((((s32) (lbl_8056151C * diff)) << 24) | 0xFFFFFF, (s32) (lbl_80561568 * (one - diff)), *((s32 *) (a0 + 0xA8)), lbl_80561510, lbl_80561560, lbl_80561548, lbl_805614A4, lbl_80561524, lbl_80561564, lbl_805614A4, lbl_805614A4, one, one);
  }
}

#pragma scheduling on
extern "C" int fn_8013FC6C(void* self) {
    /* Counts active entries (flag at +0x118 in each 0x12C-byte record, base at
       +0xB8, count at +0xBC) for which virtual slot a6(index) returns 0, and
       returns 1 once that count reaches the threshold at +0x130. */
    struct V {
        virtual int a0(int); virtual int a1(int); virtual int a2(int);
        virtual int a3(int); virtual int a4(int); virtual int a5(int);
        virtual int a6(int);
    };
    int entryOffset = 0, matchCount = 0, index = 0;
    V* obj = (V*)self;
    while (index < *(int*)((char*)self + 0xBC)) {
        if (*(unsigned char*)(*(char**)((char*)self + 0xB8) + entryOffset + 0x118)) {
            if (obj->a6(index) == 0) {
                matchCount++;
                if (matchCount >= *(int*)((char*)self + 0x130)) return 1;
            }
        }
        entryOffset += 0x12C;
        index++;
    }
    return 0;
}
#pragma scheduling on
extern "C" s32 fn_8013FD20(const void *arg0, s32 index) {
    /* True unless the entry at `index` in this object's record array (records of
     * 0x12C bytes, base at +0xB8) is flagged timed (+0x11C) while the object's
     * timer is not running.  The timer counts a duration in seconds (+0x74) from
     * the start stamp taken from the game clock (+0x78), the same pair
     * fn_80142978 measures; fn_8001DAE8 reads that clock and ignores its
     * argument. */
    const u8 *self = (const u8 *)arg0;
    const u8 *entry = *(u8 *const *)(self + 0xB8) + index * 0x12C;
    s32 result = 1;
    if (*(const s32 *)(entry + 0x11C) != 0) {
        f32 elapsed = fn_8001DAE8((void *)(self + 0x74)) - *(const f32 *)(self + 0x78);
        s32 timerRunning = 0;
        if (elapsed >= lbl_805614A4 /* 0.0f */ && elapsed < *(const f32 *)(self + 0x74)) {
            timerRunning = 1;
        }
        if (timerRunning == 0) {
            result = 0;
        }
    }
    return result;
}

extern "C" void fn_802C8BD0(s32);
extern "C" s32 beginDrawListPass(s32);
extern "C" void fn_802C8E00(s32, s32, f32, f32, f32, f32, f32);
extern "C" void DrawList_endMeshPass(void);
extern "C" void DrawList_RestoreNormalMode(void);
extern "C" f32 fn_8013EFB0(f32);
extern "C" f32 fn_8013EFBC(f32);
extern "C" u8 lbl_8055E1BC;
extern "C" s32 lbl_8055E1C4;
extern "C" f32 lbl_8056156C, lbl_80561570, lbl_80561574, lbl_80561578, lbl_8056157C, lbl_80561580;
extern "C" void fn_8013FDB0(void *arg0, void *arg1, void *arg2) {
#pragma dont_inline on
#define DRAW(tex, mode, x, y, c1, c2) fn_802C8E00(tex, mode, x, y, lbl_805614A4, c1, c2)
    extern f32 lbl_80559D68, lbl_80559D70, lbl_80559D78;
    extern void *lbl_802F93C4[];
    extern void fn_801475D0(void *, const char *, void *, ...);
    extern void fn_80147CEC(void *, s32, s32, f32);
    extern void fn_801474EC(void *, void *, ...);
    struct VStr { virtual void d0(); virtual void d1(); virtual void *get(const char *); };
    struct VStr2 { virtual void d0(); virtual void *lookup(const char *); };
    u8 *a = (u8 *)arg0;
    u8 *b = (u8 *)arg2;
    char *base = (char *)zoneHudLayout;
    void *node;
    f32 x, y, h, w;
    if (lbl_8055E1BC != 0) {
        s32 tex;
        fn_802C8BD0(*(s32 *)(a + 0xA0));
        if (beginDrawListPass(0x10) == 0) return;
        node = ((VStr *)*(void **)(a + 0x54))->get(base + 0x464);
        x = fn_8013EFB0(*(f32 *)((char *)node + 4));
        y = fn_8013EFBC(*(f32 *)((char *)node + 8));
        h = *(f32 *)((char *)node + 0x14);
        w = *(f32 *)((char *)node + 0x10);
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
        DRAW(-1, 1, x + w, y, lbl_805614AC, lbl_80561578);
        DRAW(-1, 1, x + w, y - h, lbl_805614AC, lbl_805614AC);
        DRAW(-1, 1, x + w - lbl_8056157C, y, lbl_80561580, lbl_80561578);
        DRAW(-1, 1, x + w - lbl_8056157C, y - h, lbl_80561580, lbl_805614AC);
        DrawList_endMeshPass();
        DrawList_RestoreNormalMode();
        return;
    }
    {
        u8 sp20[0x14];
        u8 sp58[0x20], sp38[0x20];
        f32 d1, d2;
        f32 v26;
        fn_80130980(sp20, 0x14, 3, *(f32 *)(b + 0x108));
        fn_801475D0(*(void **)(a + 0x54), base + 0x470, &lbl_80559D68, sp20);
        hudDrawWidgetPair(*(void **)(a + 0x54), base + 0x47C, base + 0x48C, 0);
        {
            s32 flag = 0;
            d1 = fn_8001DAE8(a + 0x7C) - *(f32 *)(a + 0x80);
            if ((d1 >= lbl_805614A4) && (d1 < *(f32 *)(a + 0x7C))) flag = 1;
            if (flag != 0) {
                d2 = fn_8001DAF0((f32 *)(a + 0x7C));
                v26 = lbl_805614BC;
                if (d2 >= lbl_805614BC) {
                    v26 = lbl_805614AC;
                    if (d2 <= lbl_805614AC) {
                        if (d2 > lbl_805614A4) {
                            f32 t1 = d2 * (lbl_8056150C * d2 * d2);
                            f32 t2 = lbl_805614D0 * d2 * d2;
                            v26 = t1 + t2;
                        } else {
                            f32 t1 = d2 * (lbl_8056150C * d2 * d2);
                            f32 t2 = lbl_805614D0 * d2 * d2;
                            v26 = t1 - t2;
                        }
                    }
                }
                {
                    s32 r1 = (s32)((VStr2 *)*(void **)(a + 0x54))->lookup(base + 0x4A0);
                    s32 r2 = (s32)((VStr2 *)*(void **)(a + 0x54))->lookup(base + 0x4B4);
                    fn_80147CEC(sp58, r1, r2, v26);
                    fn_801474EC(sp58, &lbl_80559D70, *(f32 *)(a + 0x98));
                }
            }
        }
        {
            s32 flag = 0;
            d1 = fn_8001DAE8(a + 0x84) - *(f32 *)(a + 0x88);
            if ((d1 >= lbl_805614A4) && (d1 < *(f32 *)(a + 0x84))) flag = 1;
            if (flag != 0) {
                d2 = fn_8001DAF0((f32 *)(a + 0x84));
                v26 = lbl_805614BC;
                if (d2 >= lbl_805614BC) {
                    v26 = lbl_805614AC;
                    if (d2 <= lbl_805614AC) {
                        if (d2 > lbl_805614A4) {
                            f32 t1 = d2 * (lbl_8056150C * d2 * d2);
                            f32 t2 = lbl_805614D0 * d2 * d2;
                            v26 = t1 + t2;
                        } else {
                            f32 t1 = d2 * (lbl_8056150C * d2 * d2);
                            f32 t2 = lbl_805614D0 * d2 * d2;
                            v26 = t1 - t2;
                        }
                    }
                }
                {
                    s32 r1 = (s32)((VStr2 *)*(void **)(a + 0x54))->lookup(base + 0x4C8);
                    s32 r2 = (s32)((VStr2 *)*(void **)(a + 0x54))->lookup(base + 0x4DC);
                    fn_80147CEC(sp38, r1, r2, v26);
                    fn_801474EC(sp38, &lbl_80559D78, *(f32 *)(a + 0x9C));
                }
            }
        }
        {
            f32 f30 = fn_8013CB3C();
            f32 f31 = lbl_805614AC;
            f32 f26 = lbl_805614A4;
            f32 f27 = lbl_805614BC;
            f32 f28 = lbl_8056150C;
            f32 f29 = lbl_805614D0;
            s32 k, r5, r7, limit;
            k = 0;
            r5 = *(s32 *)(a + 0xCC);
            r7 = *(s32 *)(a + 0xC4);
            limit = (r7 + (*(s32 *)(a + 0xC8) - r5)) % r7;
            while (k < limit) {
                s32 idx = (*(s32 *)(a + 0xC0) + ((k + r7 + r5) % r7) * 0xC);
                if (idx != 0) {
                    f32 f25 = (f30 - *(f32 *)idx) / f31;
                    s32 r25 = (s32)((VStr *)*(void **)(a + 0x54))->get(base + 0x4F0);
                    s32 r26 = (s32)((VStr *)*(void **)(a + 0x54))->get(base + 0x504);
                    s32 r3v = (s32)((VStr *)*(void **)(a + 0x54))->get(base + 0x3A0);
                    s32 arr[6];
                    s32 mask = -1;
                    u32 c;
                    f32 *fp;
                    s32 *ip;
                    f32 f0, f2, ratio, val;
                    arr[0] = r25; arr[1] = r26; arr[2] = r3v;
                    arr[3] = ((s32 *)lbl_802F93C4)[0];
                    arr[4] = ((s32 *)lbl_802F93C4)[1];
                    arr[5] = ((s32 *)lbl_802F93C4)[2];
                    c = 1;
                    fp = (f32 *)&arr[1];
                    while (c < 2 && f25 < *fp) { fp++; c++; }
                    f0 = fp[-1];
                    f2 = *fp;
                    ratio = (f25 - f0) / (f2 - f0);
                    if (ratio > f31) ratio = f31;
                    if (ratio > f26) ratio = f26;
                    f2 = f26 + ratio * f31;
                    if (f2 < f27) val = f27;
                    else if (f2 > f31) val = f31;
                    else if (f2 > f26) val = f2 * (f28 * f2 * f2) + f29 * f2 * f2;
                    else val = f2 * (f28 * f2 * f2) - f29 * f2 * f2;
                    ip = (s32 *)fp + c + 1;
                    fn_80147BD0(ip[0], ip[1], -1, mask, *(s32 *)(a + 0xAC), val);
                }
                k++;
                r5 = *(s32 *)(a + 0xCC);
                r7 = *(s32 *)(a + 0xC4);
                limit = (r7 + (*(s32 *)(a + 0xC8) - r5)) % r7;
            }
        }
    }
}

extern "C" f32 fn_8001DAF0(f32 *);
extern "C" s32 GetPlayerCarIndex(s32);
extern "C" void notifyScoreOverlayUpdate(s32, s32);
extern "C" f64 lbl_805614D8;
/* Compute a clamped/adjusted value and forward it to notifyScoreOverlayUpdate for the given handle/state. */
extern "C" void fn_8014052C(void *unused, s32 arg0, u8 *arg1) {
    s32 v = *(s32 *)(arg1 + 0x10C) - *(s32 *)(arg1 + 0x114);
    f32 f = fn_8001DAE8((void *)(arg1 + 0x98)) - *(f32 *)(arg1 + 0x9C);
    s32 flag = 0;
    if (f >= lbl_805614A4 && f < *(f32 *)(arg1 + 0x98))
        flag = 1;
    if (flag != 0 && *(s32 *)(arg1 + 0x80) > 0x32) {
        f32 delta = lbl_805614AC - fn_8001DAF0((f32 *)(arg1 + 0x98));
        f32 count = (f32)*(s32 *)(arg1 + 0x80);
        v = *(s32 *)(arg1 + 0x10C) - (s32)(count * delta);
    }
    notifyScoreOverlayUpdate(GetPlayerCarIndex(arg0), v);
}

extern "C" s32 fn_80147ABC(void *, void *, const char *, f64, ...);
extern "C" char lbl_8032CA48[];
extern "C" char lbl_8032CA58[];
#pragma push
#pragma scheduling invalid_target
/* When one axis delta is in range and the other is out of range, looks up "missed_start"/"missed_end" items and reports squared magnitude. */
extern "C" void fn_80140614(void *obj, void *unused, void *boundsPtr) {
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
    f32 d1 = fn_8001DAE8((void *)&bounds->low1) - bounds->high1;
    s32 flag = 0;
    if (d1 >= lbl_805614A4) {
        if (d1 < bounds->low1)
            flag = 1;
    }
    if (flag == 0) {
        f32 d2 = fn_8001DAE8((void *)&bounds->low0) - bounds->high0;
        flag = 0;
        if (d2 >= lbl_805614A4) {
            if (d2 < bounds->low0)
                flag = 1;
        }
        if (flag != 0) {
            void *r1 = ((Item *)*(void **)((char *)obj + 0x54))->lookup(lbl_8032CA48);
            void *r2 = ((Item *)*(void **)((char *)obj + 0x54))->lookup(lbl_8032CA58);
            f32 d = fn_8001DAF0((f32 *)&bounds->low0);
            fn_80147ABC(r1, r2, (const char *)*(s32 *)((char *)r1 + 0x1C), (f64)(d * d));
        }
    }
}

#pragma processor 750
#pragma push
#pragma optimize level=4
#pragma scheduling invalid_target
extern void fn_80147BD0(s32, s32, s32, s32, s32, f32);
extern f32 lbl_805614C4;
extern f32 fn_8001DAF0(f32 *);
extern f32 fn_8013CB3C(void);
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
    f32 temp_f1 = fn_8001DAE8((u8 *)item + 0xD8) - *(f32 *)((u8 *)item + 0xDC);
    unsigned var_r0 = 0;
    void *temp_r29;
    register void *temp_r28;
    void *temp_r3;
    if ((temp_f1 >= lbl_805614A4) && (temp_f1 < *(f32 *)((u8 *)item + 0xD8))) {
        var_r0 = 1;
    }
    if (var_r0) {
        fn_8001DAF0((f32 *)((u8 *)item + 0xD8));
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
            fn_8013CB90(sp30);
            fn_8013CB90(sp58);
            if (*(s32 *)((u8 *)item + 0x60) > 0) {
                f32 delta = fn_8013CB3C() - *(f32 *)((u8 *)item + 0xDC);
                f32 x = *(f32 *)((u8 *)item + 0xD8);
                f32 scaled = x * lbl_80561498;
                f32 ratio = ((delta - lbl_805614A4)) / (scaled - lbl_805614A4);
                f32 v = lbl_805614AC;
                v = (v < ratio) ? v : ratio;
                v = (v > lbl_805614A4) ? v : lbl_805614A4;
                fn_80147BD0((s32)sp58, (s32)sp8, -1, 0xFFFFFF, *(s32 *)((u8 *)obj + 0xAC), lbl_805614A4 + (v * lbl_805614AC));
                delta = fn_8013CB3C() - *(f32 *)((u8 *)item + 0xDC);
                x = *(f32 *)((u8 *)item + 0xD8);
                scaled = x * lbl_80561498;
                ratio = (delta - scaled) / (x - scaled);
                v = lbl_805614AC;
                v = (v < ratio) ? v : ratio;
                v = (v > lbl_805614A4) ? v : lbl_805614A4;
                fn_80147BD0((s32)sp30, (s32)sp8, -1, 0xFFFFFF, *(s32 *)((u8 *)obj + 0xAC), lbl_805614A4 + (v * lbl_805614AC));
            } else {
                f32 ratio = lbl_805614C4 * fn_8001DAF0((f32 *)((u8 *)item + 0xD8));
                f32 v = lbl_805614AC;
                v = (v < ratio) ? v : ratio;
                v = (v > lbl_805614A4) ? v : lbl_805614A4;
                fn_80147BD0((s32)sp30, (s32)sp8, -1, 0xFFFFFF, *(s32 *)((u8 *)obj + 0xAC), v);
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
        fn_8013F0A0(hud, (void *)playerIndex, playerRecord);
        ((void (*)(void *, void *, void *))fn_8013F434)(hud, (void *)playerIndex, playerRecord);
        fn_8013F580(hud, (void *)playerIndex, playerRecord);
        drawGateStarArt(hud, playerIndex, playerRecord);
        ((void (*)(void *, void *, void *))fn_8013FDB0)(hud, (void *)playerIndex, playerRecord);
        fn_8013F918(hud, (void *)playerIndex, playerRecord);
        fn_8014052C(hud, playerIndex, (unsigned char *)playerRecord);
        updateQueuedStringItem(hud, (void *)playerIndex, playerRecord);
        fn_80140614(hud, (void *)playerIndex, playerRecord);
        if (lbl_8055E1BC != 0) {
            scene = *(void **)((char *)hud + 0x54);
            effect = ((VObj *)scene)->check(lbl_8032CA64);
            if (effect != 0)
                fn_801476D8((void *)effect, (void *)-1, *(int *)((char *)hud + 0xA0));
        }
    }
}
extern "C" void fn_80140B98(void *arg0, void *arg1, s32 arg2) {
    f32* p = (f32*)arg1;
    Vec m[4];
    Vec mid;
    f32 z1 = p[5], z0 = p[2];
    f32 k = lbl_80561498;
    f32 y1 = p[4], y0 = p[1];
    f32 x1 = p[3], x0 = p[0];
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
    m[1].x = lbl_805614A4;
    m[1].y = lbl_805614AC;
    m[1].z = lbl_805614A4;
    PSVECCrossProduct(&m[0], &m[1], &m[2]);
    f32 denom = lbl_80561584;
    f32 scale = PSQUATMultiply(arg1, (u8*)arg1 + 0xC) / denom;
    f32 s0 = m[0].x * scale;
    f32 s1 = m[0].y * scale;
    f32 s2 = m[0].z * scale;
    f32 s3 = m[1].x * scale;
    f32 s4 = m[1].y * scale;
    f32 s5 = m[1].z * scale;
    f32 s6 = m[2].x * scale;
    f32 s7 = m[2].y * scale;
    f32 s8 = m[2].z * scale;
    m[0].x = s0;
    m[0].y = s1;
    m[0].z = s2;
    m[1].x = s3;
    m[1].y = s4;
    m[1].z = s5;
    m[2].x = s6;
    m[2].y = s7;
    m[2].z = s8;
    m[3].y = p[8];
    fn_802C70AC(*(u32*)((u8*)arg0 + 0xB4), m, -1, arg2);
}

#pragma scheduling reset
#pragma pop
extern "C" void fn_8013EB30(void *);
extern "C" void fn_80140B98(void *, void *, s32);
extern "C" void fn_80141558(void *, s32, s32, s32);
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
// fn_80140D1C: processes array items, flushing buffer to fn_80141558 when item[0x1E] set, or stores to dst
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
  StageVec st;
  for (; count >= 0; count--)
  {
    u8 *arr = (u8 *)(*((void **) arg1));
    item = *((u8 **) (arr + (count * 8)));
    if (item[0x1E])
    {
      if (st.idx > 0)
      {
        fn_80141558(((u8 *) arg0) + 0x280, (s32) st.buf, st.idx, *((s32 *) (((u8 *) arg0) + 0x288)));
        st.idx = 0;
      }
      fn_80140B98(arg0, *((u8 **) (arr + (count * 8))), 2);
    }
    else
    {
      dst = &st.buf[st.idx++ * 3];
      dst[0] = *((f32 *) item);
      dst[1] = *((f32 *) (item + 4));
      dst[2] = *((f32 *) (item + 8));
      item = *((u8 **) (arr + (count * 8)));
      dst = &st.buf[st.idx++ * 3];
      dst[0] = *((f32 *) (item + 0xC));
      dst[1] = *((f32 *) (item + 0x10));
      dst[2] = *((f32 *) (item + 0x14));
    }
  }

  if (st.idx > 0)
  {
    fn_80141558(((u8 *) arg0) + 0x280, (s32) st.buf, st.idx, *((s32 *) (((u8 *) arg0) + 0x288)));
    st.idx = 0;
  }
  s32 j = 0;
  RingBuf8013D2C4 *rb = (RingBuf8013D2C4 *)(((u8 *)arg0) + 0xC0);
  for (; rb->peek(j) != 0; j++)
  {
    fn_80140B98(arg0, *(void **)(rb->peek(j) + 8), 4);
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
#define formatTimeMMSS fn_80130980
#define loadMessage fn_801312EC
#define refreshMessage fn_80131318
#define rankIndexForScore fn_801609C4
#define animStart fn_802ADFF4
#define animPause fn_802AE02C
#define animResume fn_802AE0B8
#define animAdvance fn_802AE168
#define fmtInt lbl_80559D6C
#define emptyStr lbl_80559D80
#define dashStr lbl_80559D84
#define zeroF lbl_805614A4
#define oneF lbl_805614AC
#define bonusBaseF lbl_80561498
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
 * each subsystem sets itself up, and its pair fn_80141458 is called from the
 * matching teardown (ShutdownGameMenuSubsystems).  Both bodies are empty -- the zone system
 * is really built by ZoneMaster_Create -- so this compiles to a bare 'blr'
 * and the call site keeps it in the build. */
extern "C" void fn_80141454(void) {

}

/* Zone system's teardown pair to fn_80141454: called with no arguments from the
 * game/menu shutdown sequence (ShutdownGameMenuSubsystems) right after fn_801AED58.  The body
 * is empty -- the zone system is really torn down elsewhere -- so this compiles
 * to a bare 'blr'. */
extern "C" void fn_80141458(void) {

}

extern "C" char lbl_8032CA94[];
extern "C" void *fn_8013D2C4(void *, void *);
/* RealName: ZoneMaster_Create
 * Allocates a 0x298-byte object tagged "ZoneMaster" and initializes it with
 * fn_8013D2C4 when allocation succeeds.
 */
extern "C" void fn_8014145C(void *arg0) {
#define sZoneMasterTag lbl_8032CA94
#define ZoneMaster_Alloc operatorNew
#define ZoneMaster_Init fn_8013D2C4
    void **zoneMaster = ZoneMaster_Alloc(0x298, sZoneMasterTag);
    if (zoneMaster != 0) {
        ZoneMaster_Init(zoneMaster, arg0);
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
 * pair. ZoneMaster owns one at +0x280, fn_80171698's object one at +0xA14. */
extern "C" void *fn_801414A4(void *arg0) {
    #define LoadTexture RegisterTextureByName
    #define zoneLiteTexName lbl_8032CAA0
    #define zoneGlowTexName lbl_8032CAB0
    ZoneTextures *textures = (ZoneTextures *)arg0;
    textures->liteTex = LoadTexture(zoneLiteTexName, 0);
    textures->glowTex = LoadTexture(zoneGlowTexName, 0);
    #undef LoadTexture
    #undef zoneLiteTexName
    #undef zoneGlowTexName
    return arg0;
}

extern "C" void *__dt__Q210JASDrumSet5TPercFv(void *arg0, s32 arg1) {
    /* JASDrumSet::TPerc destructor (scalar deleting): release the two owned
     * sound/velocity resources at +0x0 and +0x4 via fn_802CAC54, then free
     * this object with mode 3 (fn_80128668) when arg1 > 0. */
    void *self = arg0;

    if (self != 0) {
        fn_802CAC54(*(s32 *)self);
        fn_802CAC54(*(s32 *)((u8 *)self + 4));
        if (arg1 > 0) ((void (*)(void *))fn_80128668)(self);
    }
    return arg0;
}

extern "C" void fn_802A96E8(s32, s32, s32, s32, s32, void *);
extern "C" void fn_80141558(void *params, s32 points, s32 count, s32 color) {
    /* Flush a buffer of point positions to fn_802A96E8, passing the two camera
     * handles stored at +0/+4 of the params block and the block itself. */
    fn_802A96E8(points, count, color, *(s32 *)((char *)params + 0), *(s32 *)((char *)params + 4), params);
}

extern "C" u8 *fn_80142D3C(void *, s32);
extern "C" s32 fn_80142D34(void);
extern "C" s32 fn_80141F28(RingBuf8013D2C4 *, s32);
extern "C" void fn_80142948(void *);
extern "C" s32 fn_80142978(void *);
extern "C" u8 *fn_801421C0(u8 *);
extern "C" void fn_801421C84(void *, s32);
extern "C" f32 fn_801429D0(f32, f32);
extern "C" f32 fn_801429E0(f32, f32);
extern "C" void fn_801429F0(void *);
extern "C" void fn_801421D8(void *, void *);
extern "C" s32 fn_8013CBC0(void *, s32);
extern "C" s32 fn_8013D1F0(s32);
extern "C" void fn_8013EB0C(void *, s32);
extern "C" u32 updateResultsOverlayRow(void *, void *);
extern "C" void fn_80141C84(void *, s32);
extern "C" f32 fn_80141C9C(f32);
extern "C" void fn_80141CC0(char *);
extern "C" void fn_80141DAC(char *);
extern "C" s32 fn_80141E90(f32 *, f32);
extern "C" void *fn_80141EB0(RingBuf8013D2C4 *);
extern "C" s32 fn_80141F7C(f32);
extern "C" u8 fn_80141FA0(void *);
extern "C" s32 suddenDeathAdjustLevel(void *, f32);
extern "C" s32 fn_801420D4(void *);
extern "C" void fn_80142104(void *);
extern "C" ZoneState28 fn_80142118(ZoneState28);
extern "C" s32 fn_80142154(void *);
extern "C" void fn_80142650(void *);
extern "C" s32 fn_801427DC(void *, s32);
extern "C" s32 fn_80142870(void *, void *);
extern "C" void fn_80142B60(void *);
extern "C" void fn_80142B78(void *, f32);
extern "C" s32 fn_80142B94(s32, s32, s32);
extern "C" s32 fn_80142BB4(RingBuf8013D2C4 *);
extern "C" void *fn_80142BD8(void *);
extern "C" void *fn_80142C28(void *, void *);
extern "C" void fn_80142C5C(void *, u8 *);
extern "C" u8 *fn_80142C9C(u8 *, s32);
extern "C" f32 fn_8013CB3C(void);
extern "C" f32 lbl_805614A4, lbl_80561498, lbl_805614FC, lbl_80561588;
extern "C" u8 lbl_8055E1BC;
extern "C" u8 lbl_8042FB3C[];
#pragma scheduling on
extern "C" void fn_80141574(char *arg0) {
    u8 *tab;
    u8 *cfg;
    s32 flag;
    u8 *e;
    s32 i;
    u8 *self = (u8 *)arg0;
    f32 t = fn_801B306C();
    if (*(u8 *)(self + 0x258) == 0 && t < lbl_80561588) {
        *(u8 *)(self + 0x258) = 1;
        if (*(void **)(self + 0x254) != 0 && fn_80009C84() == 0) {
            u8 *c = *(u8 **)(self + 0x254);
            c[0x49] = 1;
            c[0x4B] = 0;
            c[0x4A] = 0;
        }
    }
    if (((ZoneV9_80141574 *)self)->v9() == 0) {
        f32 f31 = lbl_805614A4;
        f32 f30;
        f32 f29 = lbl_8056158C;
        cfg = lbl_8042FB3C;
        tab = lbl_802F93B0;
        for (i = 0; i < *(s32 *)(self + 0xBC); i++) {
            e = fn_80142D3C(self, i);
            f30 = fn_8013CB3C();
            if (*(u8 *)(e + 0x118) != 0 && *(s32 *)(e + 0x11C) != 1) {
                if (fn_801B306C() <= f31) {
                    if (((s32 (*)(void *, f32))fn_80142D34)(self, f30) == 0 && *(void **)(e + 0x104) == 0 && fn_8013D1F0(i) > 0) {
                        *(void **)(e + 0x104) = fn_80142C9C((u8 *)self, i);
                        fn_80142C5C(e, (u8 *)getRegisteredObject(i));
                    }
                    flag = 0;
                    if (*(void **)(e + 0x104) != 0) {
                        if (*(f32 *)(e + 0x84) < f31)
                            *(f32 *)(e + 0x84) = f30;
                        if (*(u8 *)(*(u8 **)(e + 0x104) + 0x1E) != 0) {
                            switch (fn_8013CBC0(e, i)) {
                            case 1:
                                *(void **)(e + 0x104) = fn_80142C28(self, *(void **)(e + 0x104));
                                break;
                            case 2: {
                                void *r = fn_80142BD8(self + 0xC0);
                                *(f32 *)((u8 *)r + 4) = *(f32 *)(cfg + 0x38);
                                *(f32 *)((u8 *)r + 0) = f30;
                                *(void **)((u8 *)r + 8) = *(void **)(e + 0x104);
                                *(s32 *)(e + 0x110) = *(s32 *)(e + 0x110) + 1;
                                *(s32 *)(e + 0x10C) = *(s32 *)(e + 0x10C) + 1;
                                *(void **)(e + 0x104) = fn_80142C28(self, *(void **)(e + 0x104));
                                s32 idx = fn_80142B94(fn_80142BB4((RingBuf8013D2C4 *)(self + 0xC0)) - 1, 0, 4);
                                fn_80142B78((void *)*(s32 *)(self + 0x274), *(f32 *)(tab + idx * 4));
                                fn_80142B60((void *)*(s32 *)(self + 0x274));
                                break;
                            }
                            }
                        } else {
                            switch (fn_8013CBC0(e, i)) {
                            case 1: {
                                fn_801429F0(e);
                                *(f32 *)(e + 0x108) = fn_801429D0(fn_801429E0(*(f32 *)(e + 0x108), lbl_805614FC), *(f32 *)(e + 0x108) - *(f32 *)(cfg + 0x34));
                                *(void **)(e + 0x104) = fn_80142C28(self, *(void **)(e + 0x104));
                                s32 c = *(s32 *)(e + 0xC);
                                *(s32 *)(e + 0xC) = c + 1;
                                if (fn_80142978(e + 0xA8) == 0)
                                    fn_80142B60((void *)*(s32 *)(self + 0x27C));
                                if (fn_80142978(self + 0x84) != 0)
                                    *(f32 *)(self + 0x9C) = *(f32 *)(self + 0x9C) + *(f32 *)(cfg + 0x34);
                                else {
                                    fn_80142948(self + 0x84);
                                    *(f32 *)(self + 0x9C) = *(f32 *)(cfg + 0x34);
                                }
                                break;
                            }
                            case 2: {
                                if (*(s32 *)(e + 0xE8) == *(s32 *)(e + 0x100) && fn_80142870(self, e) == fn_801427DC(self, *(s32 *)(self + 0x68))) {
                                    *(s32 *)(e + 0x100) = *(s32 *)(e + 0x100) + 1;
                                } else {
                                    if (*(s32 *)(e + 0x100) > 0)
                                        fn_80142948(e + 0xD0);
                                    *(s32 *)(e + 0x100) = 0;
                                }
                                fn_80142650(e);
                                fn_801421D8(self, e);
                                if (*(s32 *)(e + 0xE8) == *(s32 *)(cfg + 4)) {
                                    s32 base = *(s32 *)(fn_801421C0(self) + 4);
                                    void *cur = *(void **)(e + 0x104);
                                    s32 n = (s32)((u8 *)cur - (u8 *)base) / 36;
                                    flag = fn_80142154(self) == 0;
                                    if (*(s32 *)(e + 0x100) == *(s32 *)(cfg + 4)) {
                                        s32 fc = *(s32 *)(e + 0xFC);
                                        *(s32 *)(e + 0xFC) = fc + 1;
                                        fn_80142948(self + 0x74);
                                    }
                                    ((void (*)(void *, void *))fn_80142118)(e + 0x64, e + 0x48);
                                    fn_80142B60((void *)*(s32 *)(self + 0x278));
                                    fn_80142104(e);
                                    void *np = (void *)((u8 *)base + n * 0x24);
                                    *(void **)(e + 0x104) = fn_80142C28(self, np);
                                } else {
                                    *(void **)(e + 0x104) = fn_80142C28(self, *(void **)(e + 0x104));
                                    fn_80142B60((void *)*(s32 *)(self + 0x270));
                                }
                                f32 f2 = *(f32 *)(fn_801421C0(self) + 8);
                                f32 f28 = *(f32 *)(cfg + 0x28) * f2;
                                *(f32 *)(e + 0x108) = *(f32 *)(e + 0x108) + f28;
                                if (fn_80142978(self + 0x7C) != 0)
                                    *(f32 *)(self + 0x98) = *(f32 *)(self + 0x98) + f28;
                                else {
                                    fn_80142948(self + 0x7C);
                                    *(f32 *)(self + 0x98) = f28;
                                }
                                break;
                            }
                            }
                        }
                        getRegisteredObject(i);
                        f32 vf = fn_801420D4(e) != 0 ? lbl_80561498 : lbl_805614A4;
                        *(f32 *)(e + 0x108) = fn_801429D0(vf, *(f32 *)(e + 0x108) - f29);
                        if (suddenDeathAdjustLevel(e, lbl_80561590) == 0 && ((s32 (*)(void *))fn_80141FA0)((void *)*(s32 *)(self + 0x27C)) == 0)
                            fn_80142B60((void *)*(s32 *)(self + 0x27C));
                        if (lbl_8055E1BC == 0 && fn_80141F7C(*(f32 *)(e + 0x108)) != 0)
                            *(f32 *)(e + 0x94) = f31;
                        u32 rr = (u32)fn_80141F28((RingBuf8013D2C4 *)(self + 0xC0), 0);
                        if (rr != 0) {
                            while (rr != 0) {
                                if (fn_80141E90((f32 *)rr, f30) != 0) {
                                    f32 add = *(f32 *)((u8 *)rr + 4);
                                    *(f32 *)(self + 0x94) = *(f32 *)(self + 0x94) + add;
                                    fn_80141EB0((RingBuf8013D2C4 *)(self + 0xC0));
                                }
                                rr = (u32)fn_80141F28((RingBuf8013D2C4 *)(self + 0xC0), 0);
                            }
                            if (*(f32 *)(self + 0x94) > f31)
                                fn_80142948(self + 0x8C);
                        } else if (fn_80142978(self + 0x8C) == 0) {
                            *(f32 *)(self + 0x94) = f31;
                        }
                    }
                    if (fn_80142978(self + 0x74) != 0 && fn_80142978(self + 0x6C) != 0)
                        fn_80142948(self + 0x6C);
                    if (flag != 0 || fn_80141F7C(*(f32 *)(e + 0x94)) != 0 ||
                        *(s32 *)(cfg + 0x14) == *(s32 *)(self + 0x68) || *(s32 *)(e + 0x124) < 0) {
                        if (fn_80141F7C(*(f32 *)(e + 0x94)) != 0)
                            fn_80141DAC((char *)(self + 0x134));
                        else
                            fn_80141CC0((char *)(self + 0x134));
                        *(s32 *)(e + 0x11C) = 1;
                        *(f32 *)(e + 0x120) = f30;
                        s32 v = (s32)fn_80141C9C(*(f32 *)(e + 0x108));
                        *(s32 *)(e + 0x114) = v;
                        s32 tot = *(s32 *)(e + 0x10C) + v;
                        *(s32 *)(e + 0x10C) = tot;
                        fn_801CB5DC(i, tot, fn_801609C4(tot));
                        fn_801CB648(i, 1, *(f32 *)(e + 0x108));
                        if (*(u8 *)(e + 0x118) != 0)
                            fn_80141C84(self, i);
                    }
                }
            }
            fn_8013EB0C(self, i);
        }
    } else {
        f32 f0 = *(f32 *)(self + 0x250) - lbl_8056158C;
        f32 v = lbl_805614A4;
        v = v < f0 ? f0 : v;
        *(f32 *)(self + 0x250) = v;
        if ((f32)__fabs((f64)v) <= lbl_80558DC4[0]) {
            updateResultsOverlayRow(self + 0x134, (void *)(*(u8 **)(self + 0xB8) + fn_80179630(0) * 0x12C));
        }
    }
}
extern "C" void fn_80141C84(void *owner, s32 index) {
    /* Refresh the indexed item record's s32 field at +0x88 from the value stored at +0x10C (records live at owner+0xB8, stride 0x12C). */
    u8 *record = *(u8 **)((u8 *)owner + 0xB8) + index * ITEM_RECORD_STRIDE;
    *(s32 *)(record + 0x88) = *(s32 *)(record + 0x10C);
}

extern "C" double floor(double);
extern "C" f32 lbl_805614AC;
extern "C" u8 *getLocalizedText(const char *);
extern "C" char lbl_80559D80[1];
extern "C" char lbl_8032CC1C[];
extern "C" char lbl_8032CC40[];
extern "C" char lbl_8032CC64[];
// Returns floor(value): the greatest integer less than or equal to value.
extern "C" f32 fn_80141C9C(f32 value) {
    return floor(value);
}

#pragma push
#pragma scheduling invalid_target
/* Copy three bounded (20-byte) name strings into fixed fields of the record:
   offsets 0xC6 and 0xDA from looked-up names, and 0xEE from a default string. */
extern "C" void fn_80141CC0(char *arg0) {
    {
        char *src = (char *)getLocalizedText(lbl_8032CC1C);
        char c;
        long len = 20;
        char *dst = arg0 + 0xC6;

        goto copy_a;
    check_a:
        if (--len > 0)
            goto copy_a;
        dst[-1] = 0;
        goto done_a;
    copy_a:
        c = *src++;
        *dst++ = c;
        if ((signed char)c == 0)
            goto done_a;
        goto check_a;
    done_a:
        ;
    }

    {
        char *src = (char *)getLocalizedText(lbl_8032CC40);
        char c;
        long len = 20;
        char *dst = arg0 + 0xDA;

        goto copy_b;
    check_b:
        if (--len > 0)
            goto copy_b;
        dst[-1] = 0;
        goto done_b;
    copy_b:
        c = *src++;
        *dst++ = c;
        if ((signed char)c == 0)
            goto done_b;
        goto check_b;
    done_b:
        ;
    }

    {
        char c;
        char *src = lbl_80559D80;
        long len = 20;
        char *dst = arg0 + 0xEE;

        goto copy_c;
    check_c:
        if (--len > 0)
            goto copy_c;
        dst[-1] = 0;
        goto done_c;
    copy_c:
        c = *src++;
        *dst++ = c;
        if ((signed char)c == 0)
            goto done_c;
        goto check_c;
    done_c:
        ;
    }
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
// Initializes several fixed-size string fields on a record (copies a results overlay timeout label and two empty strings).
extern "C" void fn_80141DAC(char *arg0) {
    {
        char *src = (char *)getLocalizedText(lbl_8032CC64);
        char c;
        long len = 20;
        char *dst = arg0 + 0xEE;

        goto copy_a;
    check_a:
        if (--len > 0)
            goto copy_a;
        dst[-1] = 0;
        goto done_a;
    copy_a:
        c = *src++;
        *dst++ = c;
        if ((signed char)c == 0)
            goto done_a;
        goto check_a;
    done_a:
        ;
    }

    {
        char c;
        char *src = lbl_80559D80;
        long len = 20;
        char *dst = arg0 + 0xC6;

        goto copy_b;
    check_b:
        if (--len > 0)
            goto copy_b;
        dst[-1] = 0;
        goto done_b;
    copy_b:
        c = *src++;
        *dst++ = c;
        if ((signed char)c == 0)
            goto done_b;
        goto check_b;
    done_b:
        ;
    }

    {
        char c;
        char *src = lbl_80559D80;
        long len = 20;
        char *dst = arg0 + 0xDA;

        goto copy_c;
    check_c:
        if (--len > 0)
            goto copy_c;
        dst[-1] = 0;
        goto done_c;
    copy_c:
        c = *src++;
        *dst++ = c;
        if ((signed char)c == 0)
            goto done_c;
        goto check_c;
    done_c:
        ;
    }
}
#pragma pop
extern "C" s32 fn_80141E90(f32 *baseline, f32 value) {
    /* Return whether value exceeds the stored baseline at baseline by at least 1.0 (lbl_805614AC). */
    return value - *baseline >= lbl_805614AC;
}

/* ZoneMaster's ring buffer (ZoneMaster::rb, at ZoneMaster+0xC0) hands out its
 * 12-byte records oldest first: this takes the one at the read index and steps
 * the read index on. It returns 0 once head has caught up with tail, which is
 * how the caller knows the buffer has run dry (fn_80141574 loops on it). */
extern "C" void *fn_80141EB0(RingBuf8013D2C4 *rb) {
    s32 capacity = rb->cap;
    void *entry;
    if ((capacity + (rb->head - rb->tail)) % capacity <= 0) {
        entry = 0;
    } else {
        entry = (void *)((s32)rb->ptr +
                         ((capacity + ((volatile RingBuf8013D2C4 *)rb)->tail) % capacity) * 12);
    }
    if (entry != 0) {
        rb->tail = (((volatile RingBuf8013D2C4 *)rb)->tail + 1) % ((volatile RingBuf8013D2C4 *)rb)->cap;
    }
    return entry;
}

/* ZoneMaster's ring buffer peek (ZoneMaster::rb, at ZoneMaster+0xC0): hands back
 * a pointer to the 12-byte record `n` places ahead of the read index `tail`,
 * wrapping at `cap`, or 0 once n reaches the number of queued records
 * ((cap + head - tail) % cap).  Unlike fn_80141EB0 it does not step the read
 * index, so a caller can look at the oldest queued record without consuming it. */
extern "C" s32 fn_80141F28(RingBuf8013D2C4 *rb, s32 n) {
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
extern "C" s32 fn_80141F7C(f32 value) {
#define FLOAT_EPS lbl_80558DC4[0]
    /* True when value is effectively zero (its magnitude is within 2^-23). */
    return (f32)__fabs((f64)value) <= FLOAT_EPS;
#undef FLOAT_EPS
}
#pragma small_data on
extern "C" u8 lbl_8055E1BC;
/* Return the one-byte state flag at offset 0x19 of the given object/sub-object. */
extern "C" u8 fn_80141FA0(void *object) {
    return *(u8 *)((u8 *)object + 0x19);
}

extern "C" u8 lbl_8055E1BC;
extern "C" f32 lbl_8056149C;
extern "C" f32 lbl_805614A4;
extern "C" f32 lbl_805614AC;
extern "C" u8 lbl_8055E1BC;
extern "C" f32 fn_8001DAE8(void *);
extern "C" f32 fn_8013CB3C(void);
extern "C" void fn_8001DAE8_2(void *, f32);
#pragma scheduling on
extern "C" s32 suddenDeathAdjustLevel(void *zone, f32 delta) {
    /* SuddenDeath_AdjustLevel: while sudden-death mode is on, move the zone's 0..1
     * progress level (+0x94) by delta/5 and record an increase at +0xEC. When the
     * level decays back to zero from a nonzero value, flush the zone's pending
     * event counters and return 0; otherwise return 1. */
    s32 stillActive = 1;
    if (lbl_8055E1BC != 0) {
        u8 *base = (u8 *)zone;
        f32 oldLevel = *(f32 *)(base + 0x94);
        f32 newLevel = lbl_805614AC;
        newLevel = (newLevel < (oldLevel + delta / lbl_8056149C)) ? newLevel : (oldLevel + delta / lbl_8056149C);
        newLevel = (newLevel > lbl_805614A4) ? newLevel : lbl_805614A4;
        *(f32 *)(base + 0x94) = newLevel;
        if (oldLevel < (f32)(f64)newLevel) {
            *(f32 *)(base + 0xEC) = (f32)(f64)newLevel - oldLevel;
            goto done;
        }
        newLevel = (f32)__fabs((f64)(f32)(f64)newLevel);
        {
            s32 decayedToZero = newLevel <= *(f32 *)&lbl_80558DC4;
            if (decayedToZero == 0) goto done;
        }
        oldLevel = (f32)__fabs((f64)oldLevel);
        if (oldLevel <= *(f32 *)&lbl_80558DC4) goto done;
        {
            s32 pendingCount = *(volatile s32 *)(base + 0xE4);
            if (pendingCount > 0) {
                *(s32 *)(base + 0xF4) = pendingCount;
                *(f32 *)(base + 0xF0) = fn_8013CB3C();
                *(volatile s32 *)(base + 0xE4) = 0;
            }
            pendingCount = *(volatile s32 *)(base + 0x100);
            if (pendingCount > 0) *(f32 *)(base + 0xD4) = fn_8001DAE8(base + 0xD0);
            *(volatile s32 *)(base + 0x100) = 0;
            *(f32 *)(base + 0xAC) = fn_8001DAE8(base + 0xA8);
            if (lbl_8055E1BC == 0) *(u8 *)(base + 0xF8) = 1;
            stillActive = 0;
        }
    }
done:
    return stillActive;
}
extern "C" s32 fn_801420D4(void *entity) {
    /* Nonzero when the entity's float field at 0x2690 is meaningfully nonzero,
       i.e. its magnitude exceeds the near-zero epsilon in lbl_80558DC4[0]. */
    return !((f32)__fabs((f64)*(f32 *)((u8 *)entity + 0x2690)) <= lbl_80558DC4[0]);
}

/* Clears the three pending-event counters on the zone object at +0xE8, +0x104 and +0x100. */
extern "C" void fn_80142104(void *zone) {
    *(s32 *)((u8 *)zone + 0xE8) = 0;
    *(s32 *)((u8 *)zone + 0x104) = 0;
    *(s32 *)((u8 *)zone + 0x100) = 0;
}

/* Return a by-value copy of the 28-byte zone-state block (save/restore helper).
 * Readable name: copyZoneState28. */
extern "C" ZoneState28 fn_80142118(ZoneState28 state) {
    return state;
}

extern "C" s32 fn_80142154(void *arg0) {
    s32 result = 0;
    /* Advance to the next zone/item group if one remains: bump the current index, refresh its timer
       and cached value, and report success. */
    if (*(s32 *)((u8 *)arg0 + 0x68) < *(s32 *)(*(s32 **)((u8 *)arg0 + 0x64)) - 1) {
        *(s32 *)((u8 *)arg0 + 0x68) += 1;
        *(f32 *)((u8 *)arg0 + 0x70) = fn_8001DAE8((u8 *)arg0 + 0x6C);
        *(s32 *)((u8 *)arg0 + 0x288) = fn_8013D18C(*(s32 *)((u8 *)arg0 + 0x68));
        result = 1;
    }
    return result;
}
#pragma dont_inline off
/* Return a pointer to the current 0x14-byte entry in the active group's table,
 * selected by the manager's current index (see fn_80142154 for advancing it). */
extern "C" u8 *fn_801421C0(u8 *state) {
    s32 index = *(s32 *)(state + 0x68);
    u8 *group = *(u8 **)(state + 0x64);
    return *(u8 **)(group + 4) + index * 0x14;
}

extern "C" f32 fn_8013CB3C(void);
extern "C" u8 lbl_8042FB3C[];
#pragma scheduling on
extern "C" void fn_801421D8(void *arg0, void *arg1) {
    u8 *a = (u8 *)arg0;
    u8 *b = (u8 *)arg1;
    s32 m, n2;
    u8 *row;
    register s32 n;
    *(f32 *)(b + 0xB4) = fn_8001DAE8(b + 0xB0);
    f32 time = fn_8013CB3C() - *(f32 *)(b + 0x84);
    time -= *(f32 *)(lbl_8042FB3C + 0x24);
    f32 one = lbl_805614A4;
    f32 span = *(f32 *)(lbl_8042FB3C + 0x20);
    f32 value = lbl_805614AC;
    f32 position = *(f32 *)(lbl_8042FB3C + 0x1C);
    time -= one;
    f32 ratio = time / (span - one);
    value = value < ratio ? value : ratio;
    value = value > lbl_805614A4 ? value : lbl_805614A4;
    f32 result = position + value * (lbl_805614A4 - position);
    if (result > lbl_805614A4) {
        f32 current = *(f32 *)(lbl_8042FB3C + 0x1C);
        f32 rounded;
        if (!(current < lbl_805614A4)) {
            rounded = lbl_80561498 + current;
        } else {
            rounded = current - lbl_80561498;
        }
        n = (s32)rounded;
    } else {
        n = 0;
    }
    row = fn_801421C0(a);
    {
        f32 scale = *(f32 *)(lbl_8042FB3C + 0x1C);
        f32 first = (f32)*(s32 *)(row + 0x10);
        f32 second = (f32)*(s32 *)(row + 0xC);
        f32 scaled = scale * first * second;
        f32 adj;
        if (scaled < lbl_805614A4) {
            adj = scaled - lbl_80561498;
        } else {
            adj = lbl_80561498 + scaled;
        }
        m = adj;
    }
    if (n == m) *(s32 *)b = 3;
    else if (0 < n) *(s32 *)b = 2;
    else *(s32 *)b = 1;
    *(s32 *)(b + 0x5C) = *(s32 *)(fn_801421C0(a) + 0x10);
    *(s32 *)(b + (s32)0x48) = *(s32 *)(fn_801421C0(a) + 0xC);
    *(s32 *)(b + 0x4C) = 1;
    if (*(s32 *)(b + 0x100) == *(s32 *)(lbl_8042FB3C + 4))
        *(s32 *)(b + 0x58) = (*(s32 *)(a + 0x68) + 1) * *(s32 *)(lbl_8042FB3C + 0x2C);
    else *(s32 *)(b + 0x58) = 0;
    *(s32 *)(b + 0x50) = 1;
    *(s32 *)(b + 0x54) = *(s32 *)b;
    time = fn_8013CB3C() - *(f32 *)(b + 0x84);
    time -= *(f32 *)(lbl_8042FB3C + 0x24);
    one = lbl_805614A4;
    span = *(f32 *)(lbl_8042FB3C + 0x20);
    value = lbl_805614AC;
    position = *(f32 *)(lbl_8042FB3C + 0x1C);
    time -= one;
    ratio = time / (span - one);
    value = value < ratio ? value : ratio;
    value = value > lbl_805614A4 ? value : lbl_805614A4;
    result = position + value * (lbl_805614A4 - position);
    if (result > lbl_805614A4) {
        f32 current = *(f32 *)(lbl_8042FB3C + 0x1C);
        f32 rounded;
        if (!(current < lbl_805614A4)) {
            rounded = lbl_80561498 + current;
        } else {
            rounded = current - lbl_80561498;
        }
        n2 = (s32)rounded;
    } else {
        n2 = 0;
    }
    *(s32 *)(b + 0x60) = n2;
    *(s32 *)(b + 0x80) = *(s32 *)(b + 0x48) * *(s32 *)(b + 0x4C) * (*(s32 *)(b + 0x5C) * *(s32 *)(b + 0x50)) + (n2 + *(s32 *)(b + 0x58));
    *(f32 *)(b + 0x84) = fn_8013CB3C();
    *(f32 *)(b + 0xDC) = fn_8001DAE8(b + 0xD8);
    *(f32 *)(b + 0xCC) = fn_8001DAE8(b + 0xC8);
    *(s32 *)(b + 0x10C) += *(s32 *)(b + 0x80);
    *(f32 *)(b + 0x9C) = fn_8001DAE8(b + 0x98);
    s32 progressFlag = lbl_8055E1BC;
    row = fn_801421C0(a);
    if (progressFlag) {
        f32 x = *(f32 *)(b + 0x94);
        f32 f = x + *(f32 *)(row + 8) / lbl_8056149C;
        f = f < lbl_805614AC ? f : lbl_805614AC;
        f = f > lbl_805614A4 ? f : lbl_805614A4;
        f64 r = f;
        *(f32 *)(b + 0x94) = f;
        if (x < (f32)r) {
            *(f32 *)(b + 0xEC) = (f32)r - x;
        } else {
            long close = *(f32*)&lbl_80558DC4 >= (f32)__fabs(r);
            if (close != 0) {
                if (!(*(f32*)&lbl_80558DC4 >= (f32)__fabs((f64)x))) {
                    if (*(s32 *)(b + 0xE4) > 0) {
                        *(s32 *)(b + 0xF4) = *(s32 *)(b + 0xE4);
                        *(f32 *)(b + 0xF0) = fn_8013CB3C();
                        *(s32 *)(b + 0xE4) = 0;
                    }
                    if (*(s32 *)(b + 0x100) > 0) {
                        *(f32 *)(b + 0xD4) = fn_8001DAE8(b + 0xD0);
                        *(s32 *)(b + 0x100) = 0;
                    }
                    *(f32 *)(b + 0xAC) = fn_8001DAE8(b + 0xA8);
                    if (!lbl_8055E1BC) b[0xF8] = 1;
                }
            }
        }
    }
    ++*(s32 *)(b + *(s32 *)(b + 0x54) * 4 + 0xC);
}
  extern "C" f32 __fabsf(f32);
#pragma scheduling invalid_target
extern "C" void fn_80142650(void *arg0)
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
    u8 *temp;
    temp = (u8 *) (base + 0xF8);
    *temp = 0;
    if (lbl_8055E1BC != 0)
    {
      f32 x = *((f32 *) (base + 0x94));
      f32 progress = lbl_805614AC;
      f32 f = x + (lbl_8056149C / lbl_8056149C);
      progress = (progress < f) ? (progress) : (f);
      progress = (progress > lbl_805614A4) ? (progress) : (lbl_805614A4);
      f64 r = progress;
      *((f32 *) (base + 0x94)) = progress;
      if (x < ((f32) r))
      {
        *((f32 *) (base + 0xEC)) = ((f32) r) - x;
      }
      else
      {
        s32 close = ((f32) __fabs(r)) <= (*((f32 *) (&lbl_80558DC4)));
        if (close != 0)
        {
          if (!(((0, (f32) __fabs((f64) x))) <= (*((f32 *) (&lbl_80558DC4)))))
          {
            if ((*((s32 *) (base + 0xE4))) > 0)
            {
              *((s32 *) (base + 0xF4)) = *((s32 *) (base + 0xE4));
              *((f32 *) (base + 0xF0)) = fn_8013CB3C();
              do
              {
                *((s32 *) (base + 0xE4)) = 0;
              }
              while (0);
            }
            if ((*((s32 *) (base + 0x100))) > 0)
            {
              *((f32 *) (base + 0xD4)) = fn_8001DAE8(base + 0xD0);
            }
            *((s32 *) (base + 0x100)) = 0;
            *((f32 *) (base + 0xAC)) = fn_8001DAE8(base + 0xA8);
            if (!lbl_8055E1BC)
            {
              base[0xF8] = 1;
            }
          }
        }
      }
    }
  }
  if (((*((s32 *) (base + 0xE4))) % (*((s32 *) (lbl_8042FB3C + 0xC)))) == 0)
  {
    *((f32 *) (base + 0xBC)) = fn_8001DAE8(base + 0xB8);
  }
}
  extern "C" f32 lbl_8042FB3C_arr[8];
#pragma push
#pragma processor 750
extern "C" s32 fn_801427DC(void *arg0, s32 arg1)
{
  u8 *table = *((u8 **) (((u8 *) arg0) + 0x64));
  f32 scale = *((f32 *) (lbl_8042FB3C + 0x1C));
  u8 *items = *((u8 **) (table + 4));
  u8 *item = items + (arg1 * 0x14);
  f32 first = (f32) (*((s32 *) (item + 0x10)));
  f32 second = (f32) (*((s32 *) (item + 0xC)));
  f32 value = ((0, first * scale)) * second;
  f32 out;
  if (value < lbl_805614A4)
  {
 __repair_rows: { out = value - lbl_80561498; }
if (0) goto __repair_rows;
  }
  else
  {
    out = lbl_80561498 + value;
  }
  return (s32) out;
}
#pragma pop
extern "C" s32 fn_80142870(void *zone, void *entry) {
    /* Item entry (the ZoneMaster+0xB8 record) time-bonus check: the "Time-Bonus X"
     * multiplier keeps its value for bonusFreeze seconds after the entry's game-time
     * stamp at +0x84, then fades linearly to 0 over bonusFadeout seconds.  While any
     * of it is left the entry still scores the whole (rounded) multiplier; once the
     * fade has run out it scores nothing.  arg0 is the ZoneMaster and is unused. */
    f32 elapsed = fn_8013CB3C() - *(f32 *)((u8 *)entry + 0x84);
    elapsed -= gTimeBonus.bonusFreeze;
    f32 zero = lbl_805614A4;         /* 0.0f */
    f32 fadeout = gTimeBonus.bonusFadeout;
    f32 progress = lbl_805614AC;     /* 1.0f */
    f32 bonusX = gTimeBonus.bonusX;
    elapsed -= zero;
    f32 fraction = elapsed / (fadeout - zero);

    progress = progress < fraction ? progress : fraction;
    progress = progress > lbl_805614A4 ? progress : lbl_805614A4;

    f32 remaining = bonusX + progress * (lbl_805614A4 - bonusX);
    if (remaining > lbl_805614A4) {
        f32 current = gTimeBonus.bonusX;
        f32 rounded;
        if (!(current < lbl_805614A4)) {
            rounded = lbl_80561498 + current;   /* 0.5f: round to nearest */
        } else {
            rounded = current - lbl_80561498;
        }
        return (s32)rounded;
    }
    return 0;
}

extern "C" void fn_80142948(void *timer) {
    /* Record the current game time (fn_8001DAE8) as this timer's start stamp at
       offset +4; fn_80142978 measures elapsed time against the duration at +0. */
    *(f32 *)((u8 *)timer + 4) = fn_8001DAE8(timer);
}

extern "C" s32 fn_80142978(void *timer) {
    /* Returns true if the elapsed time since the timer's start (offset +4)
     * is in [0, duration) where duration is at offset +0. */
    f32 elapsed = fn_8001DAE8(timer) - *(f32 *)((u8 *)timer + 4);
    return elapsed >= lbl_805614A4 && elapsed < *(f32 *)timer;
}

extern "C" f32 fn_801429D0(f32 a, f32 b) {
    /* Return the larger of two floats (a > b ? a : b). */
    if (!(a > b)) return b;
    return a;
}

extern "C" f32 fn_801429E0(f32 a, f32 b) {
    /* Return the smaller of two floats (a < b ? a : b). */
    if (!(a < b)) return b;
    return a;
}

extern "C" f32 fabs(f32);
#pragma push
#pragma dont_inline off
extern "C" void fn_801429F0(void *arg0) {
    u8 *p = (u8 *)arg0;
    *(f32 *)(p + 0xA4) = fn_8001DAE8(p + 0xA0);
    s32 temp_r0 = *(s32 *)(p + 0xE4);
    if (temp_r0 > 0) {
        s32 *temp;
        temp = (s32 *)(p + 0xF4);
        *temp = temp_r0;
        *(f32 *)(p + 0xF0) = fn_8013CB3C();
        *(s32 *)(p + 0xE4) = 0;
    }
    if (*(s32 *)(p + 0x100) > 0)
        *(f32 *)(p + 0xD4) = fn_8001DAE8(p + 0xD0);
    *(s32 *)(p + 0x100) = 0;
    if (lbl_8055E1BC != 0) goto done;
    if (lbl_8055E1BC == 0) goto done;

    f32 old = *(f32 *)(p + 0x94);
    f32 var_f2 = lbl_805614AC;
    var_f2 = (var_f2 < (old + lbl_8056149C / lbl_8056149C)) ? var_f2 : (old + lbl_8056149C / lbl_8056149C);
    var_f2 = (var_f2 > lbl_805614A4) ? var_f2 : lbl_805614A4;
    *(f32 *)(p + 0x94) = var_f2;
    if (old < (f32)(f64)var_f2) {
        *(f32 *)(p + 0xEC) = (f32)(f64)var_f2 - old;
        goto done;
    }
    var_f2 = (f32)__fabs((f64)(f32)(f64)var_f2);
    s32 close = var_f2 <= lbl_80558DC4[0];
    if (close == 0) goto done;
    old = (f32)__fabs((f64)old);
    if (old <= lbl_80558DC4[0]) goto done;

    temp_r0 = *(s32 *)(p + 0xE4);
    if (temp_r0 > 0) {
        *(s32 *)(p + 0xF4) = temp_r0;
        *(f32 *)(p + 0xF0) = fn_8013CB3C();
        *(s32 *)(p + 0xE4) = 0;
    }
    temp_r0 = *(s32 *)(p + 0x100);
    if (temp_r0 > 0)
        *(f32 *)(p + 0xD4) = fn_8001DAE8(p + 0xD0);
    *(s32 *)(p + 0x100) = 0;
    *(f32 *)(p + 0xAC) = fn_8001DAE8(p + 0xA8);
    if (lbl_8055E1BC == 0) *(u8 *)(p + 0xF8) = 1;
done:
    ;
}
#pragma pop
extern "C" void fn_80142B60(void *arg0) {
    /* Mark a UI widget for refresh: raise the update flag at +0x49 and clear the two state bytes at +0x4A/+0x4B. */
    u8 *widget = (u8 *)arg0;
    widget[0x49] = 1;
    widget[0x4B] = 0;
    widget[0x4A] = 0;
}

/* If `value` differs from the object's float field at +4, store it and flag the object changed at +0x4E. */
extern "C" void fn_80142B78(void *object, f32 value) {
    if (value != *(f32 *)((u8 *)object + 4)) {
        *(f32 *)((u8 *)object + 4) = value;
        *(u8 *)((u8 *)object + 0x4E) = 1;
    }
}

/* Clamps value into [low, high], returning min(high, max(value, low)). */
extern "C" s32 fn_80142B94(s32 value, s32 low, s32 high) {
    s32 clamped = low;
    if (value > clamped) clamped = value;
    if (clamped < high) high = clamped;
    return high;
}

/* Return the number of records currently held in the circular ring buffer: the
 * wrapped distance from the read index (tail) to the write index (head) modulo cap. */
extern "C" s32 fn_80142BB4(RingBuf8013D2C4 *rb) {
    s32 capacity = rb->cap;
    return (capacity + (rb->head - rb->tail)) % capacity;
}

#pragma push
#pragma scheduling invalid_target
#pragma opt_propagation off
extern "C" void *fn_80142BD8(void *arg0) {
    /* Allocates the next 12-byte slot in a circular ring buffer (base/count/write/read at 0/4/8/C),
       advancing the write index and dropping the oldest entry if the buffer is full. */
    s32 *ring = (s32 *)arg0;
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
extern "C" void *fn_80142C28(void *manager, void *current) {
    u8 *table = (u8 *)*(void **)((u8 *)manager + 0x64);
    s32 index = *(s32 *)((u8 *)manager + 0x68);
    u8 *entry = *(u8 **)(table + 4) + index * 0x14;
    u8 *array = *(u8 **)(entry + 4);
    u8 *end = array + *(s32 *)entry * 0x24;
    if (current == end - 0x24) return array;
    return (u8 *)current + 0x24;
}

#pragma dont_inline off
extern "C" void fn_80142C5C(void *out, u8 *car) {
    /* Store (model->0x30 - model->0x2C) into out+0x128, using the model looked up from the car's id at +0x59C. */
    void *model = fn_802C6C34(*(s32 *)(car + 0x59C));
    *(f32 *)((u8 *)out + 0x128) = *(f32 *)((u8 *)model + 0x30) - *(f32 *)((u8 *)model + 0x2C);
}

extern "C" u8 *getRegisteredObject(s32);
extern "C" u32 fn_8013D148(u8 *, f32);
extern "C" void *fn_802C6C34(s32);
extern "C" u8 *fn_80142C9C(u8 *arg0, s32 arg1) {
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
    u8 *result = (u8 *)fn_8013D148(item, value);

    index = *(s32 *)(self + 0x68);
    items = *(u8 **)(self + 0x64);
    base = *(u8 **)(items + 4);
    s32 offset = *(s32 *)(base += index * 0x14);
    u8 *array = *(u8 **)(base + 4);
    u8 *end = array + offset * 0x24;
    u8 *out = array;
    if (result != end - 0x24) {
        out = result + 0x24;
    }
    return out;
}

extern "C" s32 fn_80142D34(void) {
    /* Always returns 0: a no-op status/predicate whose callers treat zero as
       the success (or "false") result. */
    return 0;
}

/* Returns a pointer to the indexed item record in the table at owner+0xB8. */
extern "C" u8 *fn_80142D3C(void *owner, s32 index) { return *(u8 **)((u8 *)owner + 0xB8) + index * ITEM_RECORD_STRIDE; }

#pragma use_lmw_stmw off
extern "C" void fn_80142D4C(void *arg0)
{
  u8 *self = (u8 *) arg0;
  {
    u8 *root;
    u8 *point;
    register f32 spread = 0.5f;
    s32 groupOffset;
    s32 groupIndex;
    lbl_8055E1BC = 0;
    *((u8 *) (self + 0x294)) = 0;
    *((s32 *) (self + 0x28C)) = 0;
    groupOffset = 0;
    groupIndex = 0;
    for (; groupIndex < (*((s32 *) (root = *((u8 **) (self + 0x64))))); groupIndex++, groupOffset += 0x14)
    {
      s32 itemIndex;
      s32 itemOffset;
      u8 *group;
      u8 *groupBase = *((u8 **) (root + 4));
      itemIndex = 0;
      itemOffset = 0;
      for (; itemIndex < (*((s32 *) (group = groupBase + groupOffset))); itemOffset += 0x24, itemIndex++)
      {
        u8 *item = (*((u8 **) (group + 4))) + itemOffset;
        {
          u32 vertex;
          vertex = 0;
          point = item;
          do
          {
            fn_801E9E30(point + 0x1C, (f32 *) point);
            *((f32 *) (point + 4)) += spread;
            point += 0xC;
            vertex++;
          }
          while (vertex < 2);
        }
        {
          f32 x0;
          f32 x1;
          f32 y0;
          f32 y1;
          f32 z0;
          f32 z1;
          z1 = *((f32 *) (item + 0x14));
          z0 = *((f32 *) (item + 8));
          y1 = *((f32 *) (item + 0x10));
          y0 = *((f32 *) (item + 4));
          x1 = *((f32 *) (item + 0xC));
          x0 = *((f32 *) (item + 0));
          f32 z = z0 + (spread * (z1 - z0));
          f32 y = y0 + (spread * (y1 - y0));
          f32 x = x0 + (spread * (x1 - x0));
          f32 coords[4];
          volatile f32 padding;
          struct Out
          {
            void *ptr;
            f32 weight;
          } out;
          f32 pair[2];
          coords[3] = z;
          coords[2] = y;
          coords[1] = x;
          s32 handle = fn_80178C9C();
          pair[0] = coords[1];
          pair[1] = coords[3];
          fn_80136594((void **) (&out), handle, pair, coords[3]);
          *((f32 *) (item + 0x18)) = (*((f32 *) (((u8 *) out.ptr) + 0x1C))) + ((*((f32 *) (((u8 *) out.ptr) + 0x18))) * out.weight);
        }
      }

      qsort(*((u8 **) (group + 4)), *((u32 *) group), 0x24, (int (*)(const void *, const void *)) fn_8013D27C);
    }

  }
  {
    register f32 missing = -999.0f;
    *((s32 *) (self + 0x68)) = 0;
    *((f32 *) (self + 0x70)) = missing;
    *((f32 *) (self + 0x78)) = missing;
    *((f32 *) (self + 0x80)) = missing;
    *((f32 *) (self + 0x88)) = missing;
    *((f32 *) (self + 0x90)) = missing;
  }
  *((s32 *) (self + 0x288)) = fn_8013D18C(0);
  {
    register f32 negative = 1.0f;
    register f32 defaultValue = -999.9f;
    register f32 one = 0.0f;
    register f32 zero = -999.0f;
    s32 index = 0;
    s32 offset = 0;
    for (; index < (*((s32 *) (self + 0xBC))); offset += 0x12C, index++)
    {
      u8 *p = (*((u8 **) (self + 0xB8))) + offset;
      memset(p + 0xC, 0, 0x10);
      *((f32 *) (p + 0xC4)) = zero;
      *((s32 *) (p + 0x0)) = 1;
      *((s32 *) (p + 0x4)) = 1;
      *((f32 *) (p + 0x8)) = one;
      *((s32 *) (p + 0x1C)) = 0;
      *((u8 *) (p + 0xF8)) = 0;
      *((s32 *) (p + 0x80)) = 0;
      *((f32 *) (p + 0x84)) = defaultValue;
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
      *((f32 *) (p + 0xA4)) = zero;
      *((f32 *) (p + 0xAC)) = zero;
      *((f32 *) (p + 0xB4)) = zero;
      *((f32 *) (p + 0xBC)) = zero;
      *((f32 *) (p + 0x9C)) = zero;
      *((f32 *) (p + 0xCC)) = zero;
      *((f32 *) (p + 0xDC)) = zero;
      *((f32 *) (p + 0xEC)) = one;
      *((s32 *) (p + 0x88)) = -1;
      *((s32 *) (p + 0x8C)) = -1;
      *((f32 *) (p + 0x94)) = negative;
      *((s32 *) (p + 0xE4)) = 0;
      *((s32 *) (p + 0xE0)) = 0;
      *((s32 *) (p + 0xE8)) = 0;
      *((s32 *) (p + 0x104)) = 0;
      *((f32 *) (p + 0xF0)) = defaultValue;
      *((s32 *) (p + 0x100)) = 0;
      *((s32 *) (p + 0xFC)) = 0;
      *((f32 *) (p + 0x108)) = *((f32 *) (lbl_8042FB3C + 0x18));
      *((u8 *) (p + 0x92)) = 0;
      *((u8 *) (p + 0x91)) = 0;
      *((u8 *) (p + 0x90)) = 0;
      *((s32 *) (p + 0x11C)) = 0;
      *((s32 *) (p + 0x10C)) = 0;
      *((s32 *) (p + 0x110)) = 0;
      *((s32 *) (p + 0x114)) = 0;
      *((s32 *) (p + 0x124)) = 3;
      *((f32 *) (p + 0x120)) = defaultValue;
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
extern "C" void fn_80143128(u8 *obj) {
    ((TObj4C *)obj)->v4C();
}

#pragma use_lmw_stmw off

#pragma use_lmw_stmw off
#pragma scheduling invalid_target
extern "C" void fn_80143138(u8 *self, u8 *out) {
    class TObj10Local {
    public:
        virtual void d0();
        virtual void d1();
        virtual u8 *v10();
    };
    /* Copies header/state fields into out and serializes per-entry data for each element (count at +0xBC, stride 0x12C/0x14) using getDeitySlot entry info and table at +0xB8. */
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
extern "C" void fn_801431F4(ZoneMaster *self) {
    /* Set the ZoneMaster's +0x26C boolean flag to true (its paired clear is fn_80143200). */
    self->f26C = 1;
}

extern "C" void fn_80143200(u8 *obj) {
    /* Clear this object's flag byte at +0x26C (paired with fn_801431F4,
     * which sets the same flag). */
    *(u8 *)(obj + 0x26C) = 0;
}

extern "C" s32 fn_8014320C(void) {
    /* Return this getter's fixed value 0x1008 (an object-kind/size tag). */
    return 0x1008;
}

extern "C" void fn_8013D288(void);

/* Forward to the "zstm" class registrar (fn_8013D288), which installs the
 * class's vtable in its registry slot; kept as a separate entry point. */
extern "C" void fn_80143214(void) {
    fn_8013D288();
}

extern "C" void fn_801352B8(void *);
extern "C" void fn_80135D60(void *, s32);
extern "C" s32 fn_80156A40(void);
extern "C" void fn_801B8048(void *, void *, void *, f32, f32);
extern "C" void fn_8013530C(void *, s32, f32, f32, f32);
extern "C" f32 lbl_805614A4;
extern "C" f32 lbl_805615A0;
extern "C" f32 lbl_805615A4;
extern "C" f32 lbl_805615A8;
#pragma scheduling invalid_target
/* Computes and stores a transformed/scaled position from the given object state, updating its active flag and cleaning up the temporary transform context. */
extern "C" s32 fn_80143218(s32 arg0, u8 *arg1) {
    u8 transformCtx[0x38];
    volatile f32 *inputPos = (volatile f32 *)(arg1 + 0x18);
    f32 *outputPos = (f32 *)(arg1 + 0x30);
    f32 scaledX, scaledY, scaledZ;

    fn_801352B8(transformCtx);
    fn_80135D60(transformCtx, ((TObjC *)fn_80156A40())->vC(0));
    u8 *linked = *(u8 **)(transformCtx + 0x2C);
    fn_801B8048(arg1, transformCtx, linked, lbl_805614A4,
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
    *(s32 *)(arg1 + 0x44) = 1;
    outputPos[2] = scaledZ;
    fn_8013530C(transformCtx, -1, scaledY, scaledX, scale);
    return 1;
}
#pragma scheduling on
extern "C" void fn_801B8A68(void *, s32);
/* Update one indexed sub-entry's state when active, then dispatch a follow-up handler. */
extern "C" void fn_801432D4(TObj20b *owner, s32 index) {
    u8 *entry = *(u8 **)((u8 *)owner + 0xB8) + index * 0x12C;
    s32 zero = 0;
    if (entry[0x118] != 0 && owner->v20() != 0) {
        *(s32 *)(entry + 0x104) = zero;
        if (*(s32 *)(entry + 0xE4) > 0) {
            *(s32 *)(entry + 0xF4) = *(s32 *)(entry + 0xE4);
            *(f32 *)(entry + 0xF0) = fn_8013CB3C();
            *(s32 *)(entry + 0xE4) = zero;
        }
        if (*(s32 *)(entry + 0x100) > 0) {
            *(f32 *)(entry + 0xD4) = fn_8001DAE8(entry + 0xD0);
        }
        *(s32 *)(entry + 0x100) = zero;
    }
    fn_801B8A68(owner, index);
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
extern "C" void fn_80143398(void *obj) {
    ((VTable43398 *)obj)->f41();
}

static inline float HudEase(float t) {
    if (t < lbl_805614BC) return lbl_805614BC;
    if (t > lbl_805614AC) return lbl_805614AC;
    if (t > lbl_805614A4) return t * (-2.0f * t * t) + 3.0f * t * t;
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
    tTotal=lbl_80561588;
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
            fade=fade>lbl_805614A4 ? fade : lbl_805614A4;
            fade=lbl_805614A4+fade*lbl_805614AC;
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
                *(f32 *)&local.b-=lbl_80561498*parseScaledTextNumber(&local,text);
                hudPrintFormatted(&local,detailHandle,text,HudEase(fade));
            }
        }
        if(elapsed<tFadeOut2) {
            hudDrawWidgetPair(*(void **)(hud+0x54),base+0x47c,base+0x48c,0);
            f32 fade=(elapsed-tFadeIn2)/(tFadeStart-tFadeIn2);
            fade=lbl_805614AC<fade ? lbl_805614AC : fade;
            fade=fade>lbl_805614A4 ? fade : lbl_805614A4;
            fade=lbl_805614A4+fade*lbl_805614AC;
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
                *(f32 *)&local.b+=lbl_80561498*parseScaledTextNumber(&local,text);
                hudPrintFormatted(&local,detailHandle,text,HudEase(fade));
            }
        }
    }
    return 1;
}
#pragma pop

extern f32 lbl_805615B0;
/* Return the fixed constant 7.75f (lbl_805615B0) used by this subsystem. */
extern "C" f32 fn_80143C44(void) {
    return lbl_805615B0;
}

/* Constant getter: this subsystem's flag is always true (1), likely a virtual
 * IsEnabled-style query returning a fixed value. */
extern "C" u32 fn_80143C4C(void) { return 1; }

extern "C" s32 fn_802ADDD8(s32);
extern "C" void fn_80143DC8(void *);
extern "C" void resetArtAnimState(void *);
extern "C" char lbl_8032CD54[];
extern "C" void fn_80143C54(void *arg0) {
    /* Initialize the ArtAnim manager: allocate an 8-byte handle tagged "ArtAnimManager",
       construct it with fn_802ADDD8, store it at +0x140, then initialize and reset the
       embedded subobject at +0x134. */
    void *check = operatorNew(8, lbl_8032CD54);
    if (check != 0) {
        check = (void *)((s32 (*)(void *, s32))fn_802ADDD8)(check, 1);
    }
    *(void **)((u8 *)arg0 + 0x140) = check;

    volatile u8 *p = (volatile u8 *)arg0;
    fn_80143DC8((void *)(p + 0x134));
    resetArtAnimState((void *)(p + 0x134));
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
extern "C" void fn_80130980(void *, s32, s32, f32);
extern "C" s32 fn_80204CF0(void);
extern "C" s32 fn_80207848(void *, s32);
extern "C" s32 fn_802ADF34(void *, char *, s32 *);
extern "C" s32 lbl_802FAA40[3];
extern "C" u8 lbl_80559D8C, lbl_80559D94, lbl_80559D98, lbl_80559D9C;
extern "C" f32 lbl_805615B4;
#pragma push
#pragma optimize_for_size on
#pragma scheduling invalid_target
extern "C" void fn_80143DC8(void *arg0) {
    union Word { s32 i; void *p; } stack[95];
    register u8 *obj;
    register char *base;
    volatile s32 *var_r4;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r10;
    s32 temp_r10_2;
    s32 temp_r11;
    s32 temp_r11_2;
    s32 temp_r12_2;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r8;
    s32 temp_r9;
    register u32 var_ctr;
    s32 var_r20;
    s32 var_r6;
    s32 var_r6_2;
    u8 *var_r24;
    u8 *var_r4_2;
    u8 *var_r5;
    u8 *var_r5_2;
    u8 *var_r7;
    u8 *var_r7_2;
    u8 temp_r4_2;
    u8 temp_r4_3;
    u8 temp_r5_2;
    s32 one;
    s32 three;
    s32 sp188;
    s32 sp18c;
    s32 sp190;
    void *temp_r12;
    void *temp_r21;
    void *temp_r22;
    void *temp_r23;
    void *temp_r24;
    void *temp_r25;
    void *temp_r25_2;
    void *temp_r26;
    void *temp_r26_2;
    void *temp_r27;
    void *temp_r29;

    obj = (u8 *)arg0;
    base = (char *)zoneHudLayout;
    var_r4 = (volatile s32 *)&stack[47].i;
    for (var_ctr = 0; var_ctr < 0x19; var_ctr++) {
        var_r4[1] = 0;
        var_r4 += 2;
        var_r4[0] = 0;
    }
    var_r4[1] = 0;

    one = 1;
    temp_r0 = (s32)(obj + 0x10C);
    stack[47].i = temp_r0;
    temp_r12 = base + 0x290;
    temp_r26 = base + 0x840;
    stack[50].i = temp_r0;
    temp_r27 = base + 0x834;
    temp_r10 = (s32)(obj + 0x110);
    three = 3;
    stack[45].i = three;
    temp_r9 = (s32)(obj + 0x114);
    temp_r7 = (s32)(obj + 0x118);
    stack[48].i = three;
    temp_r29 = base + 0x84C;
    temp_r6 = (s32)(obj + 0x30);
    stack[46].p = temp_r27;
    temp_r5 = (s32)(obj + 0x44);
    temp_r25 = base + 0x858;
    stack[49].p = temp_r27;
    temp_r4 = (s32)(obj + 0x58);
    temp_r24 = base + 0x870;
    stack[42].i = three;
    temp_r0_2 = (s32)(obj + 0x6C);
    stack[43].p = temp_r12;
    stack[44].i = temp_r10;
    stack[51].i = three;
    stack[52].p = temp_r12;
    stack[53].i = temp_r10;
    stack[39].i = three;
    stack[40].p = &lbl_80559D8C;
    stack[41].i = temp_r9;
    stack[54].i = three;
    stack[55].p = &lbl_80559D8C;
    stack[56].i = temp_r9;
    stack[36].i = three;
    stack[37].p = temp_r26;
    stack[38].i = temp_r7;
    stack[57].i = three;
    stack[58].p = temp_r26;
    stack[59].i = temp_r7;
    stack[33].i = one;
    stack[34].p = temp_r29;
    stack[35].i = temp_r6;
    stack[60].i = one;
    stack[61].p = temp_r29;
    stack[62].i = temp_r6;
    stack[30].i = one;
    stack[31].p = temp_r12;
    stack[32].i = temp_r5;
    stack[63].i = one;
    stack[64].p = temp_r12;
    stack[65].i = temp_r5;
    stack[27].i = one;
    stack[28].p = temp_r25;
    stack[29].i = temp_r4;
    stack[66].i = one;
    stack[67].p = temp_r25;
    stack[68].i = temp_r4;
    stack[24].i = one;
    stack[25].p = temp_r24;
    stack[26].i = temp_r0_2;
    stack[69].i = one;
    stack[70].p = temp_r24;
    stack[71].i = temp_r0_2;
    stack[21].i = one;

    sp188 = lbl_802FAA40[0];
    temp_r8 = (s32)(obj + 0x80);
    sp18c = lbl_802FAA40[1];
    temp_r4 = (s32)(obj + 0x9E);
    sp190 = lbl_802FAA40[2];
    temp_r29 = obj + 0x94;
    stack[72].i = one;
    temp_r26_2 = base + 0x840;
    temp_r12_2 = (s32)(obj + 0xB2);
    stack[23].i = temp_r8;
    temp_r25_2 = base + 0x87C;
    temp_r11_2 = (s32)(obj + 0xC6);
    stack[73].p = temp_r26_2;
    temp_r23 = base + 0x898;
    temp_r10_2 = (s32)(obj + 0xDA);
    stack[74].i = temp_r8;
    temp_r22 = base + 0x8B0;
    stack[18].i = one;
    temp_r9 = (s32)(obj + 0xEE);
    temp_r21 = base + 0x8DC;
    stack[20].i = (s32)temp_r29;
    temp_r7_2 = (s32)(obj + 0x104);
    stack[75].i = one;
    var_r24 = &lbl_80559D8C;
    temp_r8 = 2;
    stack[19].p = var_r24;
    var_r20 = 0x14;
    stack[76].p = var_r24;
    var_r24 = &lbl_80559D94;
    stack[77].i = (s32)temp_r29;
    stack[15].i = one;
    stack[16].p = temp_r25_2;
    stack[17].i = temp_r4;
    stack[78].i = one;
    stack[79].p = temp_r25_2;
    stack[80].i = temp_r4;
    stack[12].i = one;
    stack[13].p = temp_r27;
    stack[14].i = temp_r12_2;
    stack[81].i = one;
    stack[82].p = temp_r27;
    stack[83].i = temp_r12_2;
    stack[9].i = one;
    stack[10].p = temp_r23;
    stack[11].i = temp_r11_2;
    stack[84].i = one;
    stack[85].p = temp_r23;
    stack[86].i = temp_r11_2;
    stack[6].i = one;
    stack[7].p = temp_r22;
    stack[8].i = temp_r10_2;
    stack[87].i = one;
    stack[88].p = temp_r22;
    stack[89].i = temp_r10_2;
    stack[3].i = one;
    stack[4].p = temp_r21;
    stack[5].i = temp_r9;
    stack[90].i = one;
    stack[91].p = temp_r21;
    stack[92].i = temp_r9;
    stack[0].i = 2;
    stack[1].p = temp_r21;
    stack[2].i = temp_r7_2;
    stack[93].i = 2;
    stack[94].p = temp_r21;
    stack[95].i = temp_r7_2;
    stack[96].i = sp188;
    stack[97].i = sp18c;
    stack[98].i = sp190;

    var_r4_2 = obj + 0x9E;
    var_r24 = &lbl_80559D94;
    var_r20 = 0x14;
    goto loop_5_copy;
loop_5_count:
    var_r20 -= 1;
    if (var_r20 > 0) goto loop_5_copy;
    *(signed char *)(var_r4_2 - 1) = 0;
    goto loop_5_done;
loop_5_copy:
    temp_r5_2 = *var_r24;
    var_r24 += 1;
    *var_r4_2 = temp_r5_2;
    var_r4_2 += 1;
    if ((signed char)temp_r5_2 != 0) goto loop_5_count;
loop_5_done:
    var_r7 = obj + 0x44;
    var_r5 = &lbl_80559D98;
    var_r6 = 0x14;
    goto loop_9_copy;
loop_9_count:
    var_r6 -= 1;
    if (var_r6 > 0) goto loop_9_copy;
    *(signed char *)(var_r7 - 1) = 0;
    goto loop_9_done;
loop_9_copy:
    temp_r4_2 = *var_r5;
    var_r5 += 1;
    *var_r7 = temp_r4_2;
    var_r7 += 1;
    if ((signed char)temp_r4_2 != 0) goto loop_9_count;
loop_9_done:
    var_r7_2 = obj + 0x80;
    var_r5_2 = &lbl_80559D9C;
    var_r6_2 = 0x14;
    goto loop_13_copy;
loop_13_count:
    var_r6_2 -= 1;
    if (var_r6_2 > 0) goto loop_13_copy;
    *(signed char *)(var_r7_2 - 1) = 0;
    goto loop_13_done;
loop_13_copy:
    temp_r4_3 = *var_r5_2;
    var_r5_2 += 1;
    *var_r7_2 = temp_r4_3;
    var_r7_2 += 1;
    if ((signed char)temp_r4_3 != 0) goto loop_13_count;
loop_13_done:
    fn_80130980(obj + 0xB2, 0x14, 2, lbl_805615B4);
    *(s32 *)(obj + 0x104) = fn_80204CF0() + 1;
    *(s32 *)(obj + 0x108) = fn_802ADF34(*(void **)(obj + 0xC), base + 0x8F0, &stack[48].i);
    *(s32 *)(obj + 0x14) = fn_80207848(base + 0x904, 1);
    *(s32 *)(obj + 0x18) = fn_80207848(base + 0x918, 1);
    *(s32 *)(obj + 0x1C) = fn_80207848(base + 0x934, 1);
    *(s32 *)(obj + 0x24) = fn_80207848(base + 0x948, 1);
    *(s32 *)(obj + 0x28) = fn_80207848(base + 0x15C, 1);
    *(s32 *)(obj + 0x2C) = fn_80207848(base + 0x95C, 1);
}
#pragma scheduling on
#pragma optimize_for_size reset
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
 * fn_801442D4/fn_801442D8/fn_801442FC/fn_80144300.  Calling it does nothing;
 * it compiles to a bare 'blr'. */
extern "C" void fn_801442D4(void) {

}

extern "C" void fn_801442D8(void) {
    /* No-op callback stub of the zone system: an empty virtual slot (second in
       the fn_801442D4/fn_801442D8/... run) of the ZoneMaster vtable lbl_8032CAF0.
       Does nothing; compiles to a bare 'blr'. */
}

extern "C" void fn_801442DC(void *obj) {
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
    /* Thunk: invoke the object's v20 callback (vtable slot +0x20). */
    ((TObj20 *)obj)->v20();
}

// Trivial stub in this vtable's callback group; always returns 0 (false).
extern "C" s32 fn_801442EC(void) { return 0; }

// Trivial stub in this vtable's callback group; always returns 0 (false).
extern "C" s32 fn_801442F4(void) { return 0; }

/* No-op virtual callback stub of the zone system: an empty slot (between
 * fn_801442D8 and fn_80144300) in the ZoneMaster vtable lbl_8032CAF0 group; does nothing. */
extern "C" void fn_801442FC(void) {
}

/* No-op virtual callback stub of the zone system: one of the empty slots (fn_801442D4/fn_801442D8/fn_801442FC/fn_80144300) in the ZoneMaster vtable lbl_8032CAF0 group; does nothing, compiles to a bare 'blr'. */
extern "C" void fn_80144300(void) {
}

/* Empty no-op callback stub of the zone system: one of the run of empty
 * virtual slots here (fn_801442D4/fn_801442D8/fn_801442FC/fn_80144300/
 * fn_80144304 ...), several of them referenced by the ZoneMaster vtable
 * lbl_8032CAF0.  Calling it does nothing; it compiles to a bare 'blr'. */
extern "C" void fn_80144308(void) {
}

/* No-op virtual stub: an empty callback slot of the ZoneMaster vtable group
 * (lbl_8032CAF0), whose other stubs are fn_801442D4..fn_80144300.  Calling it
 * does nothing. */
extern "C" void fn_80144304(void) {
}

/* Empty virtual slot: part of the zone system's run of unimplemented class
 * methods here -- 4-byte no-ops (fn_80144304, fn_8014430C, fn_80144310)
 * alternating with stubs that just return 0 (fn_80144314, fn_8014431C), the
 * shape a class with empty overrides leaves behind.  Does nothing. */
extern "C" void fn_8014430C(void) {
}

/* Empty virtual slot in the zone system's run of unimplemented callbacks
 * (fn_801442D4..fn_8014432C, the group the ZoneMaster vtable lbl_8032CAF0
 * points into).  Calling it does nothing; it compiles to a bare 'blr'. */
extern "C" void fn_80144310(void) {
}

// Trivial stub in this vtable's callback group; always returns 0 (false).
extern "C" s32 fn_80144314(void) { return 0; }

extern "C" s32 fn_8014431C(void) {
    /* Trivial stub in this vtable's callback group; always returns 0 (false). */
    return 0;
}

// Trivial stub in this vtable's callback group; always returns 0 (false).
extern "C" s32 fn_80144324(void) { return 0; }

extern "C" s32 fn_8014432C(void) {
    /* Trivial stub in this vtable's callback group; always returns 0 (false). */
    return 0;
}

/* Empty virtual slot in the same run of unimplemented zone-system callbacks
 * (fn_801442D4..fn_80144358); calling it does nothing. */
extern "C" void fn_80144334(void) {
}

// No-op stub in this vtable's callback group; does nothing.
extern "C" void fn_80144338(void) {
}

/* Empty virtual slot in the same run of unimplemented zone-system callbacks
 * (fn_801442D4..fn_80144358); calling it does nothing. */
extern "C" void fn_8014433C(void) {
}

/* Empty virtual slot in the zone system's run of unimplemented callbacks
 * (fn_801442D4..fn_80144358), where void no-ops alternate with stubs that
 * just return 0 or 1.  Calling it does nothing. */
extern "C" void fn_80144340(void) {
}

// Trivial stub in this vtable's callback group; always returns 0 (false).
extern "C" s32 fn_80144344(void) { return 0; }

/* Empty virtual slot in the zone system's run of unimplemented callbacks
 * (fn_801442D4..fn_80144358), between the return-0 stubs fn_80144344 and
 * fn_80144350.  Calling it does nothing; it compiles to a bare 'blr'. */
extern "C" void fn_8014434C(void) {
}

// Trivial stub in this vtable's callback group; always returns 0 (false).
extern "C" s32 fn_80144350(void) { return 0; }

/* Empty virtual slot closing the zone system's run of unimplemented callbacks
 * (fn_801442D4..fn_80144358); the next stub, fn_8014435C, always returns 1.
 * Calling it does nothing; it compiles to a bare 'blr'. */
extern "C" void fn_80144358(void) {
}

// Trivial stub in this vtable's callback group; always returns 1 (true).
extern "C" u32 fn_8014435C(void) { return 1; }

// Trivial stub in this vtable's callback group; always returns 0 (false).
extern "C" s32 fn_80144364(void) { return 0; }

extern "C" s32 fn_8014436C(TObj20 *arg0, s32 arg1) {
    /* Return 1 if the global flag from fn_801B8514 is set and the object's v20 callback returns 0. */
    s32 result = 0;
    if (fn_801B8514() != 0 && arg0->v20(arg1) == 0)
        result = 1;
    return result;
}

extern "C" s32 fn_801B8514(void);
// Trivial stub in this vtable's callback group; always returns 0 (false).
extern "C" s32 fn_801443E0(void) { return 0; }

// Trivial stub in this vtable's callback group; always returns 1 (true).
extern "C" u32 fn_801443E8(void) { return 1; }

// Trivial stub in this vtable's callback group; always returns 0 (false).
extern "C" s32 fn_801443F0(void) { return 0; }

// Trivial stub in this vtable's callback group; always returns 0 (false).
extern "C" s32 fn_801443F8(void) { return 0; }

// Trivial stub in this vtable's callback group; always returns 0 (false).
extern "C" s32 fn_80144400(void) { return 0; }

/* Empty destructor of this vtable's class -- nothing to release, so it is a
 * bare 'blr'.  Its deleting-destructor helper follows as fn_8014440C. */
extern "C" void fn_80144408(void) {

}

extern "C" void fn_80128668(void);
extern "C" s32 fn_8014440C(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) fn_80128668();
    return object;
}

// Trivial stub in this vtable's callback group; always returns 0 (false).
extern "C" s32 fn_8014444C(void) { return 0; }

// Trivial stub in this vtable's callback group; always returns 0 (false).
extern "C" s32 fn_80144454(void) { return 0; }

extern "C" s32 fn_8013D1F0(s32);
#pragma scheduling invalid_target
/* Vtable callback: ignore the receiver, look up the current entry-info field (+0x10) through fn_8013D1F0 and report whether it is below 10. */ extern "C" s32 fn_8014445C(s32 self, s32 index) {
    return fn_8013D1F0(index) < 10;
}
/* Vtable callback that ignores its first argument and returns the second unchanged. */
extern "C" s32 fn_80144494(s32 self, s32 value) { return value; }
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
extern "C" void fn_80147BD0(s32, s32, s32, s32, s32, f32);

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
    extern void fn_801476C4();
    /* The sprite record the art carries: the screen point at +4/+8 (floats to
     * fn_8013CB90, copied here as words), a mode word, the size at +0x10/+0x14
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
    elapsed = fn_8001DAE8(gate + 0xC8) - *(f32 *)(gate + 0xCC);
    inWindow = 0;
    if (elapsed >= lbl_805614A4) { /* 0.0 */
        if (elapsed < *(f32 *)(gate + 0xC8)) inWindow = 1;
    }
    if (inWindow != 0) {
        /* Progress past the window's half way point, kept in 0..1. */
        elapsed = (fn_8001DAF0((f32 *)(gate + 0xC8)) - lbl_80561498) / lbl_80561498; /* 0.5 */
        growth = lbl_805614AC; /* 1.0 */
        growth = growth < elapsed ? growth : elapsed;
        growth = growth > lbl_805614A4 ? growth : lbl_805614A4;
        scale = lbl_805614A4 + growth * lbl_805614AC;
    } else scale = lbl_805614AC;
    {
        void *scene = *(void **)((u8 *)hud + 0x54);
        result = ((V10_8013FAC4 *)scene)->v10(lbl_8032C978);
    }
    if (result != 0) {
        sprite = *(Sprite *)result;
        fn_8013CB90(&sprite);
        fn_80147EE0(&sprite, scale);
        fn_801476D8(&sprite, (void *)-1, *(s32 *)((u8 *)hud + 0xAC));
    }
    {
        void *scene = *(void **)((u8 *)hud + 0x54);
        ((VC_8013FAC4 *)scene)->vC(lbl_8032C988);
    }
    fn_801476C4();
}
#pragma optimize reset
#pragma pop
// fn_80140B98 - quaternion-based vector transformation
extern "C" void fn_80140B98(void *arg0, void *arg1, s32 arg2);
// Event dispatch and transition controls recovered from 0x801433A8.
struct EventChild433A8 {
    virtual void d0(); virtual void d1(); virtual void d2();
    virtual void d3(); virtual void d4(); virtual void d5();
    virtual void end(); virtual void d7(); virtual void start();
};
struct EventReceiver433A8 { virtual void unused0(); virtual void unused1(); virtual void unused2(); virtual void unused3(); virtual void unused4(); virtual void unused5(); virtual void unused6(); virtual void unused7(); virtual void unused8(); virtual void unused9(); virtual void unused10(); virtual void unused11(); virtual void unused12(); virtual void unused13(); virtual void unused14(); virtual void unused15(); virtual void unused16(); virtual void unused17(); virtual void unused18(); virtual void unused19(); virtual void unused20(); virtual void unused21(); virtual void unused22(); virtual void unused23(); virtual int active(); };
extern "C" void Abend_Log(const char *, ...);
extern "C" void fn_802AE118(int);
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
    unsigned char *object = fn_8017960C(0);
    Abend_Log(labels + 0x750, gFrameCount);
    Abend_Log(labels + 0x764);
    Abend_Log(labels + 0x770, *((float *) (object + 0x64)));
    Abend_Log(labels + 0x780, *((float *) (object + 0x60)), *((float *) (object + 0x68)));
    float direction[2];
    direction[0] = *((float *) (object + 0x118));
    direction[1] = *((float *) (object + 0x120));
    unsigned char *vectors = *((unsigned char **) ((*((unsigned char **) ((*((unsigned char **) (self + 0x64))) + 4))) + 4));
    float scale = lbl_80561498 * PSQUATMultiply(vectors, vectors + 0xC);
    float sum = (direction[1] * direction[1]) + (((0, new_var = direction[0])) * direction[0]);
    float length = (float) fn_8002F234(sum);
    if (!(((float) __fabs(length)) <= lbl_80558DC4[0]))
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
          if ((time > lbl_805614A4) && ((now - time) < lbl_805614AC))
          {
            self[0x144] = 1;
            if (*((int *) (self + 0x140)))
            {
              fn_802AE118(*((int *) (self + 0x140)));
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
            *((float *) (self + 0x138)) = now - lbl_805614AC;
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
    tTotal=lbl_80561588;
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
            fade=fade>lbl_805614A4 ? fade : lbl_805614A4;
            fade=lbl_805614A4+fade*lbl_805614AC;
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
                *(f32 *)&local.b-=lbl_80561498*parseScaledTextNumber(&local,text);
                hudPrintFormatted(&local,detailHandle,text,HudEase(fade));
            }
        }
        if(elapsed<tFadeOut2) {
            hudDrawWidgetPair(*(void **)(hud+0x54),base+0x47c,base+0x48c,0);
            f32 fade=(elapsed-tFadeIn2)/(tFadeStart-tFadeIn2);
            fade=lbl_805614AC<fade ? lbl_805614AC : fade;
            fade=fade>lbl_805614A4 ? fade : lbl_805614A4;
            fade=lbl_805614A4+fade*lbl_805614AC;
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
                *(f32 *)&local.b+=lbl_80561498*parseScaledTextNumber(&local,text);
                hudPrintFormatted(&local,detailHandle,text,HudEase(fade));
            }
        }
    }
    return 1;
}
#pragma pop

#pragma pop
