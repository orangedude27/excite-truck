// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed int s32;
typedef unsigned int u32;
typedef struct { float x, y; } Vec2_2A0F7C;

static inline float Vec2Dot_802A0F7C(const float *a, const float *b) {
    return a[0] * b[0] + a[1] * b[1];
}

extern double fabs(double);
extern float lbl_805646F0;
extern double __fabs(double);
extern float s_floatEpsilon[];
extern float lbl_805646E8, lbl_805646EC, lbl_805646F4;
extern double lbl_805646F8;
extern void probeGroundSurface(s32, float *);
extern void blendVertexOrientationThunk(s32, u32, u32, float, float, float, float, float);
extern void fn_802A9428(void);
extern s32 sDecalDrawList;
extern s32 sDecalTextureId;
extern void DrawList_ResetAndBeginMode2(s32);
extern void drawIfVisibleThunk(s32);
extern void DrawList_RestoreNormalMode(void);
extern void releaseTextureRef(s32);
extern void DrawListWrapper_delete(s32);
extern void destroyZoneLiteDisplay(void);
extern void *getTrackRootObject(void);
extern s32 isChallengeTaskActive(void);
extern char showGroundSflineOption[];
#pragma push
#pragma ppc_psq_save off
#pragma paired off
#pragma paired_single off
#pragma processor 750
#pragma use_lmw_stmw off
void fn_802A0D60(s32 arg0, float *arg1, float *arg2, float *arg3, s32 arg4, float farg0, float farg1) {
    float sp10[5];
    float v;
    s32 i, c;
    u32 color;
    s32 n;
    float zero;
    float temp;
    float temp2;
    float temp3;
    if (arg4 != 0 && !((float)__fabs(farg1) <= s_floatEpsilon[0])) {
        v = lbl_805646E8 * farg1;
        if (v < lbl_805646F0)
            v = v - lbl_805646EC;
        else
            v = lbl_805646EC + v;
        i = (s32)v;
        c = 0xFF;
        i = i > 0 ? i : 0;
        if (i < 0xFF)
            c = i;
        n = -arg4;
        {
            u32 lo, hi;
            lo = __rlwinm((-arg4), 0, 24, 31);
            lo = __rlwimi(lo, n, 8, 16, 23);
            hi = __rlwinm(n, 24, 8, 15);
            hi = __rlwimi(hi, c, 24, 0, 7);
            color = lo | hi;
        }
        zero = lbl_805646F0;
        for (i = 0; i < 4; i++) {
            u32 a = i & 1;
            u32 b = i & 2;
            u32 a1 = a ^ 1;
            u32 a2 = a == 0;
            u32 b1 = (((u32)i >> 1) & 1) ^ 1;
            u32 b2 = b == 0;
            float x, y, u, w;
            temp = arg2[0];
            temp2 = arg2[1];
            temp3 = arg1[1];
            y = temp3 + temp2 * (farg0 * (float)a2) + arg3[1] * (farg0 * (float)b2);
            x = arg1[0] + temp * (farg0 * (float)a1) + arg3[0] * (farg0 * (float)b1);
            sp10[2] = x;
            sp10[3] = zero;
            sp10[4] = y;
            probeGroundSurface(arg0, &sp10[2]);
            u = a != 0 ? 1.0f : 0.0f;
            w = b != 0 ? 1.0f : 0.0f;
            blendVertexOrientationThunk(sDecalDrawList, color, (u32)(((i ^ 1) >> 1) - ((i ^ 1) & i)) >> 31, sp10[2], sp10[3], sp10[4], u, w);
        }
    }
}
#pragma pop

float signedPlaneSideDistance(void * __restrict arg0, void * __restrict arg1, void * __restrict arg2) {
    float * __restrict p0 = arg0;
    float * __restrict p1 = arg1;
    float * __restrict p2 = arg2;
    volatile float d[2];
    float r2;
    float r1;
    float dy;
    float dx;
    float y;
    float x;
    dx = p1[0] - p2[0];
    dy = p1[1] - p2[1];
    x = p0[0];
    y = p0[1];
    r1 = x * dx;
    d[0] = dx;
    r2 = y * dy;
    d[1] = dy;
    return r1 + r2;
}

#pragma cplusplus on
#pragma dont_inline on
#pragma scheduling invalid_target
/* Return whether the ground surface line debug overlay should be shown. */
/* Return whether the ground surface-line debug overlay should be shown: the "show_ground_sfline" debug option must be on (queried through the root config manager), the scene must be a race track type and no challenge task may be running. */ extern "C" s32 shouldShowGroundSflineDebug(void) {
    struct V30 {
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual s32 v30(char *, s32);
    };
    char *root = (char *)getTrackRootObject();
    V30 *obj = *(V30 **)(root + 0x20);
    s32 optionOn = obj->v30((char *)&showGroundSflineOption, 1);
    u32 sceneType = *(u32 *)(root + 8);
    s32 show = 0;
    if (optionOn == 0) goto done;
    if (sceneType == 0x180304) goto done;
    if ((sceneType & 0x100) == 0) goto done;
    if (isChallengeTaskActive() != 0) goto done;
    show = 1;
done:
    return show;
}
#pragma scheduling on
#pragma cplusplus reset
extern float lbl_805646F0;
extern float signedPlaneSideDistance(void *, void *, void *);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
/* Walk the path node ring from the projected node to the node just past the decal
   plane: plane is arg0 (origin +0x00, normal +0x08), node's successor is +0x14, and
   startNode gives the ring base (+0x1C) and node count (+0x18 >> 16) for wrapping. */
void *findPlaneCrossingNode(void *plane, void *node, void *startNode) {
    s32 count = 0;
    do {
        float side = signedPlaneSideDistance((char *)plane + 8, node, plane);
        float nextSide = signedPlaneSideDistance((char *)plane + 8, *(void **)((char *)node + 0x14), plane);
        if (side < 0.0f && nextSide > 0.0f) {
            break;
        }
        if (side < 0.0f) {
            node = *(void **)((char *)node + 0x14);
        } else if (side > 0.0f) {
            void *base = *(void **)((char *)startNode + 0x1c);
            if (node == base) {
                node = (char *)base + ((*(u32 *)((char *)startNode + 0x18) >> 16) * 0x3c) - 0x3c;
            } else {
                node = (char *)node - 0x3c;
            }
        }
    } while (count++ < 10);
    return node;
}
#pragma pop

/* If a decal drawlist is active, set up its textured draw state, submit the list, and finish the pass. */
/* If a decal drawlist is active, set up its textured draw state, submit the list, and finish the pass. */ void drawDecalList(void) {
    if (sDecalDrawList != 0) {
        DrawList_ResetAndBeginMode2(sDecalTextureId);
        drawIfVisibleThunk(sDecalDrawList);
        DrawList_RestoreNormalMode();
    }
}

/* Per-frame zone-lite display update thunk: forwards to fn_802A9428, which keeps the zone-lite (speed-line) selection state for the current player and pushes the chosen model slot's transform. */ void updateZoneLiteThunk(void) {
    /* Tail-call wrapper: run the per-frame entry/timing update in fn_802A9428. */
    fn_802A9428();
}
#pragma scheduling on
extern void *getSceneCallbackSingleton(void);
extern void constructPathFollower(void *);
extern s32 setPathFollowerResource(void *, s32);
extern void fn_801355C0(void *, void *, s32, void *, s32);
extern void *findPlaneCrossingNode(void *, void *, void *);
extern void destroySubobject(void *, s32);
extern float lbl_805646F0;
extern float lbl_805646F4;
extern float lbl_80564700;
extern float signedPlaneSideDistance(void *, void *, void *);
#pragma cplusplus on
extern "C" void *getSceneCallbackSingleton(void);
struct Dummy802A1120 {
    virtual void *getFirst(s32);
    virtual s32 getSecond(s32);
};
extern "C" inline void *fn_802A1120_getFirst(void) {
    return ((Dummy802A1120 *)getSceneCallbackSingleton())->getFirst(0);
}
extern "C" inline void *fn_802A1120_getSecond(void) {
    return (void *)((Dummy802A1120 *)getSceneCallbackSingleton())->getSecond(0);
}
#pragma cplusplus reset
#pragma paired off
#pragma paired_single off
#pragma push
#pragma processor 750
#pragma cplusplus on
/* The decal is laid across the track segment that straddles this plane: the
   interpolation parameter runs over one segment, from 0.0f to 1.0f in 1/40ths. */
#define kSegStart lbl_805646F0 /* 0.0f */
#define kSegEnd lbl_805646F4   /* 1.0f */
#define kSegStep lbl_80564700  /* 0.025f */
/* Find where the track crosses the decal plane. The resource manager hands out the
   path object (whose +0x1C is the plane: origin at +0x00, normal at +0x08) and the
   node the tracking starts from; the plane's origin is projected onto the track, the
   node list is walked to the segment that straddles the plane, and that segment is
   stepped through in 1/40ths until the interpolated point reaches the plane.
   *outPoint gets that crossing point, *outNormal the plane's normal. */
/* Find where the track crosses the decal plane: project the plane onto the path, walk to the straddling segment, then step across it in 1/40ths to write the crossing point and the plane normal. */ extern "C" void findDecalTrackCrossing(float *outPoint, float *outNormal) {
    struct ResourceManager {
        virtual void *getPath(s32);
        virtual void *getStartNode(s32);
    };
    struct Projection { void *node; float fraction; s32 max; };
    char tracker[0x34];
    Projection projection;
    void *path;
    void *node;
    void *plane;
    register float end;
    register float increment;
    register float baseline;
    register float step;
    path = ((ResourceManager *)getSceneCallbackSingleton())->getPath(0);
    plane = *(void **)((char *)path + 0x1C);
    outNormal[0] = *(float *)((char *)plane + 8);
    outNormal[1] = *(float *)((char *)plane + 0xC);
    constructPathFollower(tracker);
    node = ((ResourceManager *)getSceneCallbackSingleton())->getStartNode(0);
    setPathFollowerResource(tracker, (s32)node);
    projection.node = 0;
    projection.max = 0x2710;
    projection.fraction = kSegStart;
    fn_801355C0(tracker, *(void **)((char *)path + 0x1C), 0, &projection, 0);
    node = findPlaneCrossingNode(*(void **)((char *)path + 0x1C), projection.node, node);
    step = kSegStart;
    baseline = kSegStart;
    increment = kSegStep;
    end = kSegEnd;
    while (step < end) {
        outPoint[0] = *(float *)node + step * (*(float *)*(void **)((char *)node + 0x14) -
                                               *(float *)node);
        outPoint[1] = *(float *)((char *)node + 4) +
                  step * (*(float *)((char *)*(void * volatile *)((char *)node + 0x14) + 4) -
                          *(float *)((char *)node + 4));
        if (signedPlaneSideDistance((char *)*(char **)((char *)path + 0x1C) + 8, outPoint,
                        *(void **)((char *)path + 0x1C)) >= baseline)
            break;
        step += increment;
    }
    destroySubobject(tracker, -1);
}
#undef kSegStep
#undef kSegEnd
#undef kSegStart
#pragma pop

extern double mslLog2(double);
extern double mslSqrt(double);
extern void invalidateIndex(void *);
extern s32 shouldShowGroundSflineDebug(void);
extern void findDecalTrackCrossing(float *, float *);
extern void initZoneLiteDisplay(void);
extern s32 DrawListWrapper_create(s32);
extern s32 RegisterTextureByName(void *, s32);
extern char lbl_80349914[];
extern float lbl_8055F848;
extern float lbl_8055F850[2];
extern float lbl_8055F858[2];
extern float lbl_8055F860[2];
extern float lbl_80564704, lbl_80564708, lbl_80564718, lbl_8056471C;
extern double lbl_80564710;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_802A1290(void) {
    float sp18[2];
    float sp10[2];
    float sp8[2];
    s32 n, i, j;
    float k, a, sz, scale, lo, d, b, hi;
    float t, offsetX, offsetY;
    initZoneLiteDisplay();
    if (shouldShowGroundSflineDebug() != 0) {
        sDecalTextureId = RegisterTextureByName(lbl_80349914, 0);
        n = (s32)(lbl_80564704 / lbl_80564708) | 1;
        sz = lbl_80564708 * (float)n;
        sDecalDrawList = DrawListWrapper_create(n * 12 / 2);
        lbl_8055F848 = (float)mslLog2(lbl_80564710);
        findDecalTrackCrossing(lbl_8055F850, lbl_8055F858);
        lbl_8055F860[0] = lbl_8055F858[0];
        lbl_8055F860[1] = lbl_8055F858[1];
        lbl_8055F860[0] = lbl_8055F858[1];
        lbl_8055F860[1] = -lbl_8055F858[0];
        invalidateIndex(sp8);
        a = sz * lbl_805646EC;
        b = lbl_805646EC * (lbl_80564718 * sz);
        d = a - b;
        k = lbl_80564708;
        scale = lbl_8056471C; hi = lbl_805646F4; lo = lbl_805646F0;
        for (i = 0; i < n; i++) {
            for (j = 0; j < 3; j++) {
                sp18[0] = lbl_8055F850[0] + lbl_8055F858[0] * (k * (float)j);
                sp18[1] = lbl_8055F850[1] + lbl_8055F858[1] * (k * (float)j);
                offsetX = lbl_8055F860[0] * (k * (float)i - a);
                offsetY = lbl_8055F860[1] * (k * (float)i - a);
                sp18[0] += offsetX;
                sp18[1] += offsetY;
                sp10[1] = sp18[1] - lbl_8055F850[1];
                sp10[0] = sp18[0] - lbl_8055F850[0];
                t = ((float)mslSqrt(sp10[0] * sp10[0] + sp10[1] * sp10[1]) - b) / d;
                t = hi < t ? hi : t;
                t = t > lo ? t : lo;
                fn_802A0D60((s32)sp8, sp18, lbl_8055F858, lbl_8055F860, (i + j) & 1, lbl_80564708, hi + t * scale);
            }
        }
    } else {
        sDecalDrawList = 0;
        sDecalTextureId = -2;
    }
}

/* Teardown counterpart of the decal display setup (fn_802A1290): release the
 * decal texture reference, delete the decal DrawListWrapper, and destroy the
 * zone-lite display. */
void releaseDecalDisplay(void) {
    if (sDecalTextureId != -2) {
        releaseTextureRef(sDecalTextureId);
        sDecalTextureId = -2;
    }
    if (sDecalDrawList != 0) {
        DrawListWrapper_delete(sDecalDrawList);
        sDecalDrawList = 0;
    }
    destroyZoneLiteDisplay();
}

#pragma pop
