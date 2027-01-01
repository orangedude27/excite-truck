// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "types.h"

extern double mslSqrt(float, float, float);
extern void *taggedMemAlloc(void *, s32);
__declspec(section ".data") extern unsigned int lbl_8032C108;
extern f32 lbl_80562C78;
extern f32 lbl_80562C7C;
extern s32 beginDrawListPass(s32);
extern void updateDrawListActiveFlag(s32, s32, f32, f32, f32, f32, f32);
extern void DrawList_endMeshPass(void);

extern void *boostMan;
extern void *getRegisteredObject();
extern s32 pointInPolygon(s32, f32, f32);
typedef struct Vec_801E1048 { f32 x, y, z; } Vec_801E1048;
typedef struct { float x, y; } Vec2_801E;

static inline void fn_801E1048_xf(const f32 *m, const f32 *src, f32 *dst, f32 x, f32 y, f32 z) {
    if (src == dst) {
        f32 nx = z * m[6] + (x * m[0] + y * m[3]);
        f32 ny = z * m[7] + (x * m[1] + y * m[4]);
        f32 nz = z * m[8] + (x * m[2] + y * m[5]);
        dst[0] = nx;
        dst[1] = ny;
        dst[2] = nz;
    } else {
        x = z * m[6] + (x * m[0] + y * m[3]);
        dst[0] = x;
        y = z * m[7] + (x * m[1] + y * m[4]);
        dst[1] = y;
        dst[2] = z * m[8] + (x * m[2] + y * m[5]);
    }
}

static inline void fn_801E1048_xg(const f32 *m, const f32 *src, f32 *dst) {
    if (src == dst) {
        f32 nx = src[2] * m[6] + (src[0] * m[0] + src[1] * m[3]);
        f32 ny = src[2] * m[7] + (src[0] * m[1] + src[1] * m[4]);
        f32 nz = src[2] * m[8] + (src[0] * m[2] + src[1] * m[5]);
        dst[0] = nx;
        dst[1] = ny;
        dst[2] = nz;
    } else {
        f32 x = src[2] * m[6] + (src[0] * m[0] + src[1] * m[3]);
        f32 y;
        dst[0] = x;
        y = src[2] * m[7] + (x * m[1] + src[1] * m[4]);
        dst[1] = y;
        dst[2] = src[2] * m[8] + (x * m[2] + y * m[5]);
    }
}

static inline void fn_801E1048_xh(const f32 *m, const f32 *src, f32 *dst) {
    f32 x, y, z;
    if (src == dst) {
        f32 xy3, xx0, xx1, yy4, xx2, yy5;
        x = src[0];
        y = src[1];
        z = src[2];
        xy3 = y * m[3];
        xx0 = x * m[0];
        xx1 = x * m[1];
        yy4 = y * m[4];
        xx2 = x * m[2];
        yy5 = y * m[5];
        dst[0] = z * m[6] + (xx0 + xy3);
        dst[1] = z * m[7] + (xx1 + yy4);
        dst[2] = z * m[8] + (xx2 + yy5);
    } else {
        x = src[0];
        y = src[1];
        z = src[2];
        x = z * m[6] + (x * m[0] + y * m[3]);
        dst[0] = x;
        y = z * m[7] + (x * m[1] + y * m[4]);
        dst[1] = y;
        dst[2] = z * m[8] + (x * m[2] + y * m[5]);
    }
}

static inline void fn_801E1048_xi(const f32 *m, const f32 *src, f32 *dst) {
    f32 x, y, z;
    if (src == dst) {
        f32 a, b, c, d, e, f, nx, ny, nz;
        a = m[3];
        b = m[4];
        y = src[1];
        c = m[0];
        a = y * a;
        x = src[0];
        b = y * b;
        d = m[1];
        e = m[2];
        c = x * c;
        d = x * d;
        e = x * e;
        f = y * m[5];
        z = src[2];
        nx = z * m[6] + (c + a);
        ny = z * m[7] + (d + b);
        nz = z * m[8] + (e + f);
        dst[0] = nx;
        dst[1] = ny;
        dst[2] = nz;
    } else {
        x = src[0];
        y = src[1];
        z = src[2];
        x = z * m[6] + (x * m[0] + y * m[3]);
        dst[0] = x;
        y = z * m[7] + (x * m[1] + y * m[4]);
        dst[1] = y;
        dst[2] = z * m[8] + (x * m[2] + y * m[5]);
    }
}

static inline void fn_801E1048_xv(f32 *m, Vec_801E1048 *src, Vec_801E1048 *dst, f32 x, f32 y, f32 z) {
    if (src == dst) {
        f32 nx = z * m[6] + (x * m[0] + y * m[3]);
        f32 ny = z * m[7] + (x * m[1] + y * m[4]);
        f32 nz = z * m[8] + (x * m[2] + y * m[5]);
        dst->x = nx;
        dst->y = ny;
        dst->z = nz;
    } else {
        x = z * m[6] + (x * m[0] + y * m[3]);
        dst->x = x;
        y = z * m[7] + (x * m[1] + y * m[4]);
        dst->y = y;
        dst->z = z * m[8] + (x * m[2] + y * m[5]);
    }
}

static inline void fn_801E1048_xform(f32 *m, Vec_801E1048 *src, Vec_801E1048 *dst) {
    f32 x, y;
    if (src == dst) {
        f32 nx = src->z * m[6] + (src->x * m[0] + src->y * m[3]);
        f32 ny = src->z * m[7] + (src->x * m[1] + src->y * m[4]);
        f32 nz = src->z * m[8] + (src->x * m[2] + src->y * m[5]);
        dst->x = nx;
        dst->y = ny;
        dst->z = nz;
    } else {
        x = src->z * m[6] + (src->x * m[0] + src->y * m[3]);
        dst->x = x;
        y = src->z * m[7] + (x * m[1] + src->y * m[4]);
        dst->y = y;
        dst->z = src->z * m[8] + (x * m[2] + y * m[5]);
    }
}

#pragma cplusplus on
class Dummy801E1520 {
public:
    virtual void d0() {}
    virtual void d1() {}
    virtual void d2() {}
    virtual void d3() {}
    virtual void d4() {}
    virtual void d5(s32 arg0) {}
    virtual void d6() {}
    virtual void d7(s32 arg0) {}
};
class BoostVTable_801E0890 {
public:
    virtual s32 v0() { return 0; }
    virtual void *v1(s32 arg0) { return 0; }
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4(void *a, void *b) {}
};
#pragma cplusplus off

extern void NWC24Data_Init_801E1028(void *);
extern void *releaseBoostAreaRecord(void *, s32);
extern void fn_8002F53C(void *, void *, void *, s32, s32);
extern void *getRaceStateBlock(void);
extern void *operatorNew(s32, void *);
extern void initZeroVtable(void **);
extern void *constructBoostAreaList(void *);
extern void buildBoostAreas(void *);
extern void initBoostSlot(void *);
extern s32 RegisterTextureByName(void *, s32);
extern void registerPhysicsStateListenerThunk(void *);
extern u8 lbl_80339780[];
extern u8 sBoostManVtable[];
typedef struct Vec2_801E0890 {
    f32 x, y;
} Vec2_801E0890;
typedef struct Poly_801E0890 {
    s32 n;
    s32 pad;
    Vec2_801E0890 p[4];
} Poly_801E0890;
typedef struct Cell_801E0890 {
    f32 x, y, z;
    s32 id;
    f32 u, v;
} Cell_801E0890;
/* One boost area (0x1C bytes): the outline quad and the nu x nv grid of cells
 * subdividing it, both allocated by buildBoostAreas and released by releaseBoostAreaRecord. */
typedef struct Rec_801E0890 {
    Poly_801E0890 *quad;
    Cell_801E0890 *cells;
    s32 nv;
    s32 nu;
    f32 cx, cy, cz;
} Rec_801E0890;
typedef struct Obj_801E0890 {
    u8 pad[0x7C];
    Rec_801E0890 *recs;
    s32 count;
} Obj_801E0890;
typedef struct List_801E0890 {
    Rec_801E0890 *data;
    s32 count;
    s32 cap;
} List_801E0890;

/* One player's boost-area draw state (BoostMan.slots[], 0x18 bytes each). */
typedef struct BoostSlot_801E0710 {
    s32 areaId;      /* +0x00 area the player is on, -1 = none */
    u8 pad04;        /* +0x04 set when the player is on the area */
    f32 speed;       /* +0x08 player speed on the previous frame */
    f32 timer;       /* +0x0C glow countdown, raised while boosting */
    s32 arrowColor;  /* +0x10 RGBA used for the arrow pass */
    s32 lineColor;   /* +0x14 RGBA used for the outline pass */
} BoostSlot_801E0710;

/* The draw code reaches a player's colours from a base of BoostMan + slot *
 * 0x18 instead of the slot itself (which starts at +0xC), so the two RGBA
 * fields land at +0x1C and +0x20 of that base. */
typedef struct BoostDrawColors {
    u8 pad00[0x1C];
    s32 arrowColor;  /* +0x1C: slots[slot].arrowColor */
    s32 lineColor;   /* +0x20: slots[slot].lineColor */
} BoostDrawColors;

/* Field accessors for updateBoostSlotGlow, which hand-walks BoostMan with u8*
 * pointers (slot starts at the first slot, +0x0C; slotArea at +0x6C) instead
 * of using the struct types above. */
#define SLOT_AREA_ID(sp)     (*(s32 *)((sp) + 0x0C))  /* slot->areaId */
#define SLOT_ON_AREA(sp)     (*(u8 *)((sp) + 0x10))   /* slot->pad04 */
#define SLOT_PREV_SPEED(sp)  (*(f32 *)((sp) + 0x14))  /* slot->speed */
#define SLOT_GLOW_TIMER(sp)  (*(f32 *)((sp) + 0x18))  /* slot->timer */
#define SLOT_ARROW_COLOR(sp) (*(s32 *)((sp) + 0x1C))  /* slot->arrowColor */
#define SLOT_LINE_COLOR(sp)  (*(s32 *)((sp) + 0x20))  /* slot->lineColor */
#define BOOSTMAN_AREA_ID(sp) (*(s32 *)((sp) + 0x6C))  /* slotArea[slot] */
/* Truck fields the glow check reads (see sDirtyTruckParams users in text_8018185C_.c). */
#define TRUCK_SPEED(truck)   (*(f32 *)((u8 *)(truck) + 0x258C))
#define TRUCK_DIRTY(truck)   (*(u8 *)((u8 *)(truck) + 0x259D))

/* BoostMan (boostMan, allocated 0xB78 bytes under the name "BoostMan"):
 * subdivides every boost area into a grid of cells and redraws the grids into
 * two draw lists, the area outlines (bstrlines.tex) and the arrows on them
 * (bstrarrows.tex).  constructBoostMan builds it, updateBoostSlotGlow updates the colours. */
typedef struct BoostMan_801E0710 {
    void *vtable;                  /* +0x00 */
    void *lineList;                /* +0x04 draw list of the outlines */
    void *arrowList;               /* +0x08 draw list of the arrows */
    BoostSlot_801E0710 slots[4];   /* +0x0C one per player */
    s32 slotArea[4];               /* +0x6C area each player is on */
    List_801E0890 areas;           /* +0x7C boost areas, at most 100 */
    Rec_801E0890 areaStore[100];   /* +0x88 areas.data points here */
} BoostMan_801E0710;

static inline void List_801E0890_Remove(List_801E0890 *l, s32 idx) {
    if (idx >= 0 && idx < l->count) {
        s32 last = l->count - 1;
        if (idx != last)
            l->data[idx] = l->data[last];
        l->count--;
    }
}

extern void *getContestSlotEntry(s32);
extern void *getQuietValueFile();
extern void releaseValueFile(void *);
extern Poly_801E0890 *readNumberedIntPairs(void *);
extern void fn_80131818(void *);
extern Poly_801E0890 *fn_801399FC(void *);
extern f32 fn_801DD88C(f32, f32);
extern Vec2_801E0890 fn_80139C5C(void *);
extern Vec2_801E0890 lerpVec2(Vec2_801E0890 *, Vec2_801E0890 *, f32);
extern f32 getVec2DistanceSquared(Vec2_801E0890 *, Vec2_801E0890 *);
extern void copyWordPair(Vec2_801E0890 *, Vec2_801E0890 *);
extern void sharedNoopStub(Vec2_801E0890 *);
extern void addVector2(Vec2_801E0890 *, Vec2_801E0890 *, Vec2_801E0890 *);
extern void scaleVector2(Vec2_801E0890 *, Vec2_801E0890 *, f32);
extern void subtractVector2(Vec2_801E0890 *, Vec2_801E0890 *, Vec2_801E0890 *);
extern void normalizeVector2(Vec2_801E0890 *);
extern void freeRingAllocBlockAlias(void *);
extern void expandVec2ToVec3(void *, Vec2_801E0890 *);
extern f32 sampleBaseGroundHeight(f32, f32);
extern void queueGroundInfluenceBool(f32 *, s32, f32, f32);
extern void *operatorNewArray(s32, void *);
extern void Abend_Log(const char *, ...);
extern void *createBoostAreaQuad(int);
extern void addScaledVec2(f32 *, f32 *, f32 *, f32);
extern f32 dotVec2(f32 *, f32 *);
extern float getVec2Distance(const void *, const void *);
extern int maxInt(int, int);
extern f32 lbl_80562C8C;
extern f32 lbl_80562C80, lbl_80562C84, lbl_80562C88, lbl_80562C90, lbl_80562C94;

#pragma scheduling invalid_target
#pragma processor 750
#pragma use_lmw_stmw off
/* Construct the BoostMan object (0xB78 bytes) when the race-state flag 0x200000 is
 * set: zeroed vtable replaced by sBoostManVtable, area list default-constructed at
 * +0x7C, the boost line/arrow textures registered at +4/+8, boost areas built from
 * the value file, then the four per-player boost-area indices (+0x6C..) and draw
 * slots (+0xC.., 0x18 stride) reset and a physics listener registered; the object
 * goes to the boostMan global either way. */
void constructBoostMan(void) {
    static char sBoostMan[] = "BoostMan";
    static char sBstrLines[] = "bstrlines.tex";
    static char sBstrArrows[] = "bstrarrows.tex";
    void *boost;
    s32 i;
    s32 areaIndex;
    void *indexBase;
    void *slot;
    if (((u32 *)getRaceStateBlock())[1] & 0x200000) {
        boost = operatorNew(0xB78, sBoostMan);
        if (boost != 0) {
            initZeroVtable((void **)boost);
            *(void **)boost = sBoostManVtable;
            constructBoostAreaList((u8 *)boost + 0x7C);
            *(s32 *)((u8 *)boost + 4) = RegisterTextureByName(sBstrLines, 0);
            *(s32 *)((u8 *)boost + 8) = RegisterTextureByName(sBstrArrows, 0);
            buildBoostAreas(boost);
            indexBase = boost;
            slot = (u8 *)boost + 0xC;
            areaIndex = -1;
            for (i = 0; i < 4; i++, indexBase = (u8 *)indexBase + 4, slot = (u8 *)slot + 0x18) {
                *(s32 *)((u8 *)indexBase + 0x6C) = areaIndex;
                initBoostSlot(slot);
            }
            registerPhysicsStateListenerThunk(boost);
        }
        boostMan = boost;
    }
}
extern void freeRingAllocBlock();
/* Destructor of one boost-area record (BoostMan keeps up to 100 of these
 * 0x1C-byte records in its area store at +0x88; constructBoostAreaList registers this
 * destructor with the store and destroyBoostMan runs it when BoostMan is torn
 * down).  Releases the record's outline quad - which owns its grid of cells -
 * and then frees the record itself when deleteFlag > 0. */
void *releaseBoostAreaRecord(void *self, s32 deleteFlag) {
    if (self != 0) {
        s32 outlineQuad = (s32)((Rec_801E0890 *)self)->quad;
        if (outlineQuad != 0) {
            ((void (*)(s32))freeRingAllocBlock)(outlineQuad);
            ((Rec_801E0890 *)self)->quad = 0;
            freeNewArrayBlock((s32)((Rec_801E0890 *)self)->cells);
            ((Rec_801E0890 *)self)->cells = 0;
        }
        if (deleteFlag > 0)
            fn_80128668((s32)self);
    }
    return self;
}
#pragma scheduling on
/* Initialize one of BoostMan's per-player boost draw slots (BoostSlot_801E0710):
 * no area (-1), the on-area flag cleared, default speed -1.0 and timer 0.0, and
 * transparent arrow/line colors. */
void initBoostSlot(void *slot) {
    float defaultY;
    float defaultX;
    volatile u8 *dst;
    dst = (volatile u8 *)slot;
    defaultX = lbl_80562C78;
    defaultY = lbl_80562C7C;
    *(s32 volatile *)(dst + 0x0) = -1;
    *(u8 volatile *)(dst + 0x4) = 0;
    *(s32 volatile *)(dst + 0x10) = 0;
    *(s32 volatile *)(dst + 0x14) = 0;
    *(float *)((char *)slot + 8) = defaultX;
    *(float *)((char *)slot + 0xC) = defaultY;
}
#pragma cplusplus on
void buildBoostAreas(void *arg0) {
    Obj_801E0890 *obj = (Obj_801E0890 *)arg0;
    Vec2_801E0890 t4, t3, t2, t1;
    Vec2_801E0890 sp40, sp38, sp30, sp28;
    Vec2_801E0890 sp20, sp18, sp10, sp8;
    s32 i, j, best;
    u8 *ref = lbl_80339780;
    int ok;
    void *item;
    Poly_801E0890 *poly;
    Rec_801E0890 *rec;
    Vec2_801E0890 *a;
    register void *it;
    long idx;
    f32 w1, d, v, w;
    void *p;
    register Cell_801E0890 *cell;
    f32 temp;
    p = *(void **)((u8 *)getContestSlotEntry(*(s32 *)getRaceStateBlock()) + 0x20);
    ((BoostVTable_801E0890 *)p)->v4(ref + 0x2C, ref + 0x3C);
    it = getQuietValueFile();
    if (it) {
        for (idx = 0; (item = ((BoostVTable_801E0890 *)it)->v1(idx)) != 0; idx++) {
            rec = &obj->recs[obj->count++];
            poly = readNumberedIntPairs(item);
            ok = 0;
            if (poly->n == 3) {
                best = -1;
                a = &poly->p[0];
                for (i = 0; i < poly->n; a++, i++) {
                    if (best < 0 || (d = getVec2DistanceSquared(a, &poly->p[i % poly->n]), getVec2DistanceSquared(&poly->p[best], &poly->p[best % poly->n]) > d))
                        best = i;
                }
                copyWordPair(&sp8, &poly->p[(best + 2) % poly->n]);
                sharedNoopStub(&sp10);
                a = &poly->p[best];
                addVector2(&sp10, a, &poly->p[(best + 1) % poly->n]);
                scaleVector2(&sp10, &sp10, 0.5f);
                sharedNoopStub(&sp18);
                subtractVector2(&sp18, &sp8, &sp10);
                normalizeVector2(&sp18);
                sharedNoopStub(&sp20);
                subtractVector2(&sp20, a, &sp10);
                addScaledVec2((f32 *)&sp20, (f32 *)&sp20, (f32 *)&sp18, -dotVec2((f32 *)&sp18, (f32 *)&sp20));
                rec->quad = (Poly_801E0890 *)createBoostAreaQuad(4);
                addVector2(&rec->quad->p[0], &sp10, &sp20);
                addScaledVec2((f32 *)&rec->quad->p[1], (f32 *)&sp10, (f32 *)&sp20, -1.0f);
                addScaledVec2((f32 *)&rec->quad->p[2], (f32 *)&sp8, (f32 *)&sp20, -1.0f);
                addVector2(&rec->quad->p[3], &sp8, &sp20);
                rec->quad->n = 4;
                rec->nu = maxInt(2, (s32)((2.5f + getVec2Distance(&rec->quad->p[0], &rec->quad->p[1])) / 5.0f));
                rec->nv = maxInt(2, (s32)((2.5f + getVec2Distance(&rec->quad->p[1], &rec->quad->p[2])) / 5.0f));
                rec->cells = (Cell_801E0890 *)operatorNewArray(rec->nu * rec->nv * 0x18, ref + 0x4C);
                for (i = 0; i < rec->nv; i++) {
                    temp = (f32)i / (f32)(rec->nv - 1);
                    v = temp;
                    t1 = lerpVec2(&rec->quad->p[1], &rec->quad->p[2], v);
                    copyWordPair(&sp28, &t1);
                    t2 = lerpVec2(&rec->quad->p[0], &rec->quad->p[3], v);
                    copyWordPair(&sp30, &t2);
                    w1 = 1.0f - v;
                    for (j = 0; j < rec->nu; j++) {
                        w = (f32)j / (f32)(rec->nu - 1);
                        t3 = lerpVec2(&sp28, &sp30, w);
                        copyWordPair(&sp38, &t3);
                        cell = &rec->cells[i * rec->nu + j];
                        expandVec2ToVec3(cell, &sp38);
                        cell->y = sampleBaseGroundHeight(cell->x, cell->z);
                        queueGroundInfluenceBool(&cell->y, 0, cell->x, cell->z);
                        cell->id = -1;
                        cell->u = w;
                        cell->v = w1;
                    }
                }
                normalizeVector2(&sp20);
                addScaledVec2((f32 *)&rec->quad->p[0], (f32 *)&rec->quad->p[0], (f32 *)&sp20, 1.0f);
                addScaledVec2((f32 *)&rec->quad->p[0], (f32 *)&rec->quad->p[0], (f32 *)&sp18, -2.0f);
                addScaledVec2((f32 *)&rec->quad->p[1], (f32 *)&rec->quad->p[1], (f32 *)&sp20, -1.0f);
                addScaledVec2((f32 *)&rec->quad->p[1], (f32 *)&rec->quad->p[1], (f32 *)&sp18, -2.0f);
                addScaledVec2((f32 *)&rec->quad->p[2], (f32 *)&rec->quad->p[2], (f32 *)&sp20, -1.0f);
                addScaledVec2((f32 *)&rec->quad->p[2], (f32 *)&rec->quad->p[2], (f32 *)&sp18, 2.0f);
                addScaledVec2((f32 *)&rec->quad->p[3], (f32 *)&rec->quad->p[3], (f32 *)&sp20, 1.0f);
                addScaledVec2((f32 *)&rec->quad->p[3], (f32 *)&rec->quad->p[3], (f32 *)&sp18, 2.0f);
                t4 = fn_80139C5C(rec->quad);
                copyWordPair(&sp40, &t4);
                expandVec2ToVec3(&rec->cx, &sp40);
                rec->cy = sampleBaseGroundHeight(rec->cx, rec->cz);
                ok = 1;
            } else {
                Abend_Log((const char *)(ref + 0x58), ((BoostVTable_801E0890 *)item)->v0());
            }
            freeRingAllocBlockAlias(poly);
            if (ok == 0) {
                s32 ri = *(volatile s32 *)&obj->count - 1;
                if (ri >= 0) {
                    s32 cnt = *(volatile s32 *)&obj->count;
                    if (ri < cnt) {
                        s32 last = cnt - 1;
                        if (ri != last) {
                            Rec_801E0890 *dst = &obj->recs[ri];
                            Rec_801E0890 *src = &obj->recs[last];
                            dst->quad = src->quad;
                            dst->cells = src->cells;
                            dst->nv = src->nv;
                            dst->nu = src->nu;
                            *(Vec_801E1048 *)&dst->cx = *(Vec_801E1048 *)&src->cx;
                        }
                        obj->count = *(volatile s32 *)&obj->count - 1;
                    }
                }
            }
        }
        releaseValueFile(it);
    }
}
#pragma cplusplus off
/* Return the larger of two ints; callers use it to clamp a value to a minimum. */
/* Return the larger of two ints; callers use it to clamp a value to a minimum. */ int maxInt(int minValue, int value) {
    return value > minValue ? value : minValue;
}

#pragma scheduling on
/* Return the 2D distance between two boost-area quad points (sqrt of dx^2 + dy^2). */
float getVec2Distance(const void *pointA, const void *pointB) {
    const Vec2_801E0890 *a = (const Vec2_801E0890 *)pointA;
    const Vec2_801E0890 *b = (const Vec2_801E0890 *)pointB;
    Vec2_801E0890 d;
    d.y = a->y - b->y;
    d.x = a->x - b->x;
    return (float)((double (*)(double))mslSqrt)(d.x * d.x + d.y * d.y);
}
#pragma scheduling on
/* Allocates a small block from the "arenabnd" arena sized for `count` 8-byte
 * entries plus an 8-byte header, stores `count` in the header (+0 and +4),
 * and returns the block. */
/* Allocate a boost-area quad: count 8-byte Vec2 entries plus an 8-byte header (count at +0/+4), from the "arenabnd" arena. */ void *createBoostAreaQuad(int pointCount) {
    void *quad;
    void *boostArenaHeader;
    int headerCount;
    int byteSize;
    headerCount = pointCount;
    byteSize = (pointCount << 3) + 8;
    boostArenaHeader = (void *)&lbl_8032C108;
    quad = taggedMemAlloc(boostArenaHeader, byteSize);
    *(int *)((char *)quad + 4) = headerCount;
    *(int *)quad = headerCount;
    return quad;
}

/* 2D vector scaled-add: dst = base + dir * scale, computed component-wise. */
/* 2D vector scaled-add: dst = base + dir * scale, component-wise. */ void addScaledVec2(f32 *dst, f32 *base, f32 *dir, f32 scale) {
    f32 outX = base[0] + dir[0] * scale;
    f32 outY = base[1] + dir[1] * scale;
    dst[0] = outX;
    dst[1] = outY;
}

#pragma push
#pragma scheduling off
/* Return the 2D dot product of lhs and rhs: lhs.x*rhs.x + lhs.y*rhs.y. */
/* Return the 2D dot product of lhs and rhs: lhs.x*rhs.x + lhs.y*rhs.y. */ f32 dotVec2(f32 *lhs, f32 *rhs) {
    f32 lhsY, lhsX, rhsX, rhsY;
    f32 yProduct, xProduct;
    rhsY = rhs[1];
    lhsY = lhs[1];
    rhsX = rhs[0];
    lhsX = lhs[0];
    yProduct = lhsY * rhsY;
    xProduct = lhsX * rhsX;
    return xProduct + yProduct;
}
#pragma pop
/* Default-construct BoostMan's boost-area list (+0x7C): its inline storage of
 * 100 Rec_801E0890 slots (right after the three list words) becomes the data
 * pointer, the count starts at 0 and the capacity is 100. */
void *constructBoostAreaList(void *list) {
    void *slots = (u8 *)list + 0xC;
    ((s32 *)list)[2] = 0x64;
    ((void **)list)[0] = slots;
    ((s32 *)list)[1] = 0;
    fn_8002F53C(slots, NWC24Data_Init_801E1028, releaseBoostAreaRecord, 0x1C, 0x64);
    return list;
}

void NWC24Data_Init_801E1028(void *data) {
    /* Zero the first two words of an NWC24 data element. */
    ((s32 *)data)[0] = 0;
    ((s32 *)data)[1] = 0;
}

extern void lbl_8032CE98(void);
/* Initialize a freshly allocated object's leading vtable pointer to the zeroed initial table at lbl_8032CE98. */ void initZeroVtable(void **obj) {
    #define sInitialTable lbl_8032CE98 /* zeroed initial vtable/table installed by this ctor */
    /* Initialize the object's leading pointer to its initial (zeroed) table. */
    *obj = (void *)&sInitialTable;
    #undef sInitialTable
}

#pragma opt_propagation off
s32 fn_801E1048(void) {
    Vec_801E1048 v;
    u8 *player;
    s32 j;
    s32 i;
    u8 *vec;
    s32 found;
    s32 offset;
    u8 *p;
    u8 *obj = (u8 *)boostMan;
    s32 valid = (obj != 0);
    if (valid != 0) {
        player = (u8 *)getRegisteredObject();
        vec = player + 0x23AC;
        i = 0;
        offset = 0;
        for (; i < *(s32 *)(obj + 0x80); offset += 0x1C, i++) {
            p = vec;
            for (j = 0; j < 4; j++, p += 0x74) {
                f32 *m = (f32 *)(player + 0x3C);
                f32 *src = (f32 *)&v;
                f32 *dst = (f32 *)&v;
                v = *(Vec_801E1048 *)(p + 0x30);
                if (src == dst) {
                    const f32 *rotation = m;
                    f32 x, y, z;
                    f32 m00, m10, m20, m01, m11, m21, m02, m12, m22;
                    m10 = rotation[3]; m11 = rotation[4]; m12 = rotation[5];
                    m00 = rotation[0]; m01 = rotation[1]; m02 = rotation[2];
                    m20 = rotation[6]; m21 = rotation[7]; m22 = rotation[8];
                    x = src[0]; y = src[1]; z = src[2];
                    dst[0] = z * m20 + (x * m00 + y * m10);
                    dst[1] = z * m21 + (x * m01 + y * m11);
                    dst[2] = z * m22 + (x * m02 + y * m12);
                } else {
                    const volatile f32 *rotation = (const volatile f32 *)m;
                    f32 m10, x, m00, y, m20, z, m11, m01, m21, m12, m02, m22;
                    m10 = rotation[3];
                    y = *(volatile f32 *)&v.y;
                    m00 = rotation[0];
                    x = *(volatile f32 *)&v.x;
                    m20 = rotation[6];
                    z = *(volatile f32 *)&v.z;
                    v.x = x * m00 + y * m10 + z * m20;
                    m11 = rotation[4];
                    m01 = rotation[1];
                    m21 = rotation[7];
                    v.y = x * m01 + y * m11 + z * m21;
                    m12 = rotation[5];
                    m02 = rotation[2];
                    m22 = rotation[8];
                    v.z = x * m02 + y * m12 + z * m22;
                }
                v.x += m[9];
                v.y += m[10];
                v.z += m[11];
                found = 0;
                {
                    s32 id = *(s32 *)(*(u8 **)(obj + 0x7C) + offset);
                    if (id != 0 && pointInPolygon(id, v.x, v.z) != 0)
                        found = 1;
                }
                if (found != 0)
                    return 1;
            }
        }
    }
    return 0;
}
#pragma opt_propagation reset
static inline void fn_801E1250_check(u8 *p, s32 arg0, s8 arg1) {
    if (arg0 == *(s32 *)(p + 0xC)) *(p + 0x10) = arg1;
    if (arg0 == *(s32 *)(p + 0x24)) *(p + 0x28) = arg1;
}

/* Set the on-area flag of every BoostMan player slot whose current area id
 * matches areaId (the flag says the player is on that boost area). */
void setBoostSlotOnAreaFlag(s32 areaId, s8 onArea) {
    BoostMan_801E0710 *boost = (BoostMan_801E0710 *)boostMan;
    s32 i;
    if (boost != 0) {
        for (i = 0; i < 4; i++) {
            if (areaId == boost->slots[i].areaId) {
                boost->slots[i].pad04 = onArea;
            }
        }
    }
}



extern s32 getCurrentPlayerIndex(void);
extern s32 GetPlayerCarIndex(s32);
extern void drawBoostArea(s32, s32);
extern s32 boostAreaRecordAt(s32 *, s32);
extern s32 boostAreaListCount(void *);
extern void DrawList_ResetAndBeginMode2(void *);
extern void DrawList_RestoreNormalMode(void);
#pragma scheduling invalid_target
/* Redraw every boost area into the two boost draw lists, tinted with the
 * colours the current player's slot holds (updateBoostSlotGlow works out their RGBA
 * from how much boost that player has built up). */
/* Redraw every boost area into the outline and arrow draw lists, tinted with the current player's slot colors. */ void redrawBoostAreas(void) {
    BoostMan_801E0710 *boost = (BoostMan_801E0710 *)boostMan;
    s32 slot;
    s32 areaIndex;
    BoostDrawColors *slotColors;
    if (boost != 0) {
        slot = getCurrentPlayerIndex();
        boost->slotArea[slot] = GetPlayerCarIndex(slot);
        DrawList_ResetAndBeginMode2(boost->lineList);
        slotColors = (BoostDrawColors *)((u8 *)boost + slot * 0x18);
        for (areaIndex = 0; areaIndex < boostAreaListCount(&boost->areas); areaIndex++) {
            drawBoostArea(boostAreaRecordAt((s32 *)&boost->areas, areaIndex), slotColors->lineColor);
        }
        DrawList_RestoreNormalMode();
        DrawList_ResetAndBeginMode2(boost->arrowList);
        for (areaIndex = 0; areaIndex < boostAreaListCount(&boost->areas); areaIndex++) {
            drawBoostArea(boostAreaRecordAt((s32 *)&boost->areas, areaIndex), slotColors->arrowColor);
        }
        DrawList_RestoreNormalMode();
    }
}
#pragma scheduling on
/* How many boost areas are currently stored in this list (List_801E0890.count, +0x04). */
s32 boostAreaListCount(void *list) { return ((List_801E0890 *)list)->count; }

#pragma scheduling invalid_target
void drawBoostArea(s32 arg0, s32 arg1)
{
  register s32 *desc = (s32 *) arg0;
  register s32 color;
  register s32 x;
  register s32 y;
  register s32 left = arg1;
  char *record;
  char *base;
  s32 height;
  f32 xval;
  f32 yval;
  f32 zval;
  f32 uval;
  f32 vval;
  s32 h;
  s32 h2;
  if ((*((volatile s32 *) desc)) != 0)
  {
    s32 width = *((volatile s32 *) (((char *) desc) + 8));
    height = *((volatile s32 *) (((char *) desc) + 0xC));
    beginDrawListPass(height * ((width - 1) << 1));
    for (x = 1; x < (*((volatile s32 *) (((char *) desc) + 8))); x++)
    {
      height = *((volatile s32 *) (((char *) desc) + 0xC));
      base = (char *) (*((volatile s32 *) (((char *) desc) + 4)));
      height = height * (x - 1);
      record = base + (height * 0x18);
      *((volatile s32 *) (record + 0xC)) = left;
      vval = *((f32 *) (record + 0x14));
      uval = *((f32 *) (record + 0x10));
      xval = *((f32 *) (record + 0));
      yval = *((f32 *) (record + 4));
      zval = *((f32 *) (record + 8));
      updateDrawListActiveFlag(left, 0, xval, yval, zval, uval, vval);
      height = *((volatile s32 *) (((char *) desc) + 0xC));
      base = (char *) (*((volatile s32 *) (((char *) desc) + 4)));
      record = base + ((x * height) * 0x18);
      *((volatile s32 *) (record + 0xC)) = left;
      vval = *((f32 *) (record + 0x14));
      uval = *((f32 *) (record + 0x10));
      xval = *((f32 *) (record + 0));
      yval = *((f32 *) (record + 4));
      zval = *((f32 *) (record + 8));
      updateDrawListActiveFlag(left, 0, xval, yval, zval, uval, vval);
      color = x - 1;
      for (y = 1; (h = *((volatile s32 *) (((char *) desc) + 0xC))) > y; y++)
      {
        char *b = (char *) desc[1];
        s32 h2 = *((volatile s32 *) (((char *) desc) + 0xC));
        *((volatile s32 *) ((b + ((y + (color * h)) * 0x18)) + 0xC)) = left;
        record = b + ((y + (color * h2)) * 0x18);
        vval = *((f32 *) (record + 0x14));
        uval = *((f32 *) (record + 0x10));
        xval = *((f32 *) (record + 0));
        yval = *((f32 *) (record + 4));
        zval = *((f32 *) (record + 8));
        updateDrawListActiveFlag(*((s32 *) (record + 0xC)), 1, xval, yval, zval, uval, vval);
        height = *((volatile s32 *) (((char *) desc) + 0xC));
        base = (char *) (*((volatile s32 *) (((char *) desc) + 4)));
        record = base + ((y + (x * height)) * 0x18);
        *((volatile s32 *) (record + 0xC)) = left;
        vval = *((f32 *) (record + 0x14));
        uval = *((f32 *) (record + 0x10));
        xval = *((f32 *) (record + 0));
        yval = *((f32 *) (record + 4));
        zval = *((f32 *) (record + 8));
        updateDrawListActiveFlag(left, 1, xval, yval, zval, uval, vval);
      }
    }
    DrawList_endMeshPass();
  }
}
/* Return the address of boost-area record `index` from a list whose data pointer is at *listData (records are 0x1C bytes). */
/* Return the address of boost-area record `index` (0x1C bytes each) from the list whose data pointer is at *listData. */ s32 boostAreaRecordAt(s32 *listData, s32 index) { return *listData + index * 0x1C; }

void shutdownBoostMan(void);
#pragma cplusplus on
/* Release and clear the global BoostMan instance (virtual destructor call). */
/* Destroy the global BoostMan singleton: call its virtual destructor with deleteFlag=1 and clear the global pointer. */ void shutdownBoostMan(void) {
#define s_boostMan boostMan

    Dummy801E1520 *boostManInstance = (Dummy801E1520 *)s_boostMan;
    if (boostManInstance != 0) {
        if (boostManInstance != 0)
            boostManInstance->d5(1);
        s_boostMan = 0;
    }

#undef s_boostMan
}
#pragma cplusplus off
#pragma push
#pragma use_lmw_stmw off
#pragma opt_common_subs off
/* BoostMan's virtual destructor (shutdownBoostMan calls it with deleteFlag=1):
 * resets the vtable, unregisters the physics listener, frees every boost-area
 * record's outline quad and cells, releases the two draw-list texture slots
 * (+0x04/+0x08; -2 = invalid), deletes the boost-area store at +0x7C, and
 * frees the object itself when shouldDelete > 0. */
void *destroyBoostMan(BoostMan_801E0710 *self, int shouldDelete) {
    int i;
    void **item;
    int offset;
    int zero;

    if (self != 0) {
        int lineSlot;
        int arrowSlot;
        *(void **)self = &sBoostManVtable;
        unregisterPhysicsListener(self);
        i = 0;
        offset = 0;
        zero = 0;
        for (; i < *(int *)((char *)self + 0x80); offset += 0x1c, i++) {
            item = (void **)(*(char **)((char *)self + 0x7c) + offset);
            if (*item != 0) {
                freeRingAllocBlock(*item);
                item[0] = (void *)zero;
                freeNewArrayBlock(item[1]);
                item[1] = (void *)zero;
            }
        }
        lineSlot = *(int *)((char *)self + 4);
        *(int *)((char *)self + 0x80) = 0;
        if (lineSlot != -2) {
            releaseTextureRef(lineSlot);
            *(int *)((char *)self + 4) = -2;
        }
        arrowSlot = *(int *)((char *)self + 8);
        if (arrowSlot != -2) {
            releaseTextureRef(arrowSlot);
            *(int *)((char *)self + 8) = -2;
        }
        if ((char *)self + 0x7c != 0) {
            __array_delete((char *)self + 0x88, releaseBoostAreaRecord, 0x1c, 0x64);
            if ((char *)self + 0x7c != 0) {
                *(int *)((char *)self + 0x7c) = 0;
                *(int *)((char *)self + 0x80) = 0;
                *(int *)((char *)self + 0x84) = 0;
            }
        }
        if (shouldDelete > 0) {
            fn_80128668(self);
        }
    }
    return self;
}
#pragma pop

/* Empty no-op placeholder next to the BoostMan unit's stubs; no callers. */ void noopStub801E1684(void) {
    /* No-op placeholder (returns immediately). */
}

/* Empty no-op stub in the BoostMan unit; no callers found. */ void noopBoostUnitStub2(void) {
    /* Empty stub (returns immediately). */
}

#pragma scheduling safe_target
/* Initialize BoostMan's four player boost slots (areaId -1, on-area flag 0, speed -1.0, glow timer at its initial value, arrow/line colors 0) and the parallel slotArea[4] car-id array to -1. */ void initBoostManSlots(const void *boost) {
    f32 initialTimer;
    f32 initialValue = lbl_80562C78;
    s32 zero = 0;
    s32 invalidId = -1;
    /* Initialize four per-item status rows (id, flag, value, timer, colors at +0xC..+0x20, stride 0x18)
       and their parallel id array at +0x6C to default / no-item values. */
    *(s32 *)((u8 *)boost + 0x6C) = invalidId;
    *(s32 *)((u8 *)boost + 0x0C) = invalidId;
    *(u8 *)((u8 *)boost + 0x10) = zero;
    *(s32 *)((u8 *)boost + 0x1C) = zero;
    *(s32 *)((u8 *)boost + 0x20) = zero;
    *(f32 *)((u8 *)boost + 0x14) = initialValue;
    initialTimer = lbl_80562C7C;
    *(f32 *)((u8 *)boost + 0x18) = initialTimer;
    *(s32 *)((u8 *)boost + 0x70) = invalidId;
    *(s32 *)((u8 *)boost + 0x24) = invalidId;
    *(u8 *)((u8 *)boost + 0x28) = zero;
    *(s32 *)((u8 *)boost + 0x34) = zero;
    *(s32 *)((u8 *)boost + 0x38) = zero;
    *(f32 *)((u8 *)boost + 0x2C) = initialValue;
    *(f32 *)((u8 *)boost + 0x30) = initialTimer;
    *(s32 *)((u8 *)boost + 0x74) = invalidId;
    *(s32 *)((u8 *)boost + 0x3C) = invalidId;
    *(u8 *)((u8 *)boost + 0x40) = zero;
    *(s32 *)((u8 *)boost + 0x4C) = zero;
    *(s32 *)((u8 *)boost + 0x50) = zero;
    *(f32 *)((u8 *)boost + 0x44) = initialValue;
    *(f32 *)((u8 *)boost + 0x48) = initialTimer;
    *(s32 *)((u8 *)boost + 0x78) = invalidId;
    *(s32 *)((u8 *)boost + 0x54) = invalidId;
    *(u8 *)((u8 *)boost + 0x58) = zero;
    *(s32 *)((u8 *)boost + 0x64) = zero;
    *(s32 *)((u8 *)boost + 0x68) = zero;
    *(f32 *)((u8 *)boost + 0x5C) = initialValue;
    *(f32 *)((u8 *)boost + 0x60) = initialTimer;
}

extern void *getRegisteredObject(s32);
extern s32 GetRacerCount(void);
extern f32 lbl_80562C78, lbl_80562C7C, lbl_80562C8C, lbl_80562CA0, lbl_80562CA4;
#pragma processor 750
#pragma use_lmw_stmw off
/* For each racer, refresh that player's BoostMan glow slot: reset the slot's state when the
 * truck's boost-area id (slotArea[i]) changed, hold the glow timer at 1.0 while the truck is
 * dirty (+0x259D) and its speed (+0x258C) is rising, otherwise decay it ~1/90 per frame, then
 * pick the arrow/outline colors redrawBoostAreas tints with (timer up: yellow arrow + white
 * outline; else on-area: red arrow + white outline; else: gray arrow, no outline). */
void updateBoostSlotGlow(void *boost) {
    u8 *areaIds = (u8 *)boost;  /* walks BoostMan.slotArea[4] at +0x6C, 4 bytes apart */
    u8 *slot = (u8 *)boost;     /* walks the slot at +0x0C, 0x18 bytes apart */
    s32 i;

    for (i = 0; i < GetRacerCount(); areaIds += 4, slot += 0x18, i++) {
        s32 areaId = BOOSTMAN_AREA_ID(areaIds);
        if (areaId != SLOT_AREA_ID(slot)) {
            SLOT_AREA_ID(slot) = -1;
            SLOT_ON_AREA(slot) = 0;
            SLOT_ARROW_COLOR(slot) = 0;
            SLOT_LINE_COLOR(slot) = 0;
            SLOT_PREV_SPEED(slot) = -1.0f;
            SLOT_GLOW_TIMER(slot) = 0.0f;
            SLOT_AREA_ID(slot) = areaId;
        }
        if (SLOT_AREA_ID(slot) != -1) {
            void *truck = getRegisteredObject(SLOT_AREA_ID(slot));
            f32 speed = *(f32 *)((u8 *)truck + 0x258C);
            int dirty = 0;
            int speedRaised = speed > 0.001f;
            f32 currentSpeed;
            if (speedRaised && *(u8 *)((u8 *)truck + 0x259D) != 0) {
                dirty = 1;
            }
            currentSpeed = *(f32 *)((u8 *)truck + 0x258C);
            if (dirty && currentSpeed > SLOT_PREV_SPEED(slot)) {
                SLOT_GLOW_TIMER(slot) = 1.0f;
            } else {
                SLOT_GLOW_TIMER(slot) -= 0.011122227f;
            }
            SLOT_PREV_SPEED(slot) = currentSpeed;
            if (SLOT_GLOW_TIMER(slot) > 0.0f) {
                SLOT_LINE_COLOR(slot) = -1;
                SLOT_ARROW_COLOR(slot) = -0x100;
            } else if (SLOT_ON_AREA(slot) != 0) {
                SLOT_LINE_COLOR(slot) = -1;
                SLOT_ARROW_COLOR(slot) = 0xFFFF0000;
            } else {
                SLOT_LINE_COLOR(slot) = 0xFF7F7F7F;
                SLOT_ARROW_COLOR(slot) = 0;
            }
        }
    }
}
/* No-op stub. */
/* Empty BoostMan stub; no direct callers found in source, likely a no-op vtable slot. */ void noopBoostManMethod(void) {

}

