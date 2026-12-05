// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

typedef struct {
    char unk_0x00[0xC];
    char unk_0x0C[0xC];
    char unk_0x18[0xC];
    char unk_0x24[0xC];
    char unk_0x30[0xC];
    char unk_0x3C[4];
} fn_80203C50Data;


void fn_80203D84(s32* arg0);
void fn_80203DC8(void);
void setupCarPreviewScreen(void);
void fn_80203EC4(void);
extern void fn_802CAC54(s32);
extern void fn_802CB228(void);
extern void Texture_BindShadowMap(s32);
extern void getTextureSlotTexObj(s32);
extern void fn_802D050C(s32);
extern void fn_802D30DC(s32);
extern void fn_802D9230(void);
extern void fn_80203B20();
extern void fn_802D050C_var(void);
#define fn_802D050C(...) fn_802D050C_var()
extern u32 fn_80202BE4(void);
extern f32 lbl_805630DC;
extern f32 lbl_805630E0;
extern double lbl_805630E8;
extern double fn_8002EFAC(double);
extern void fn_802D94E4(f32, s32, s32);
typedef struct { s32 w0; s32 w1; } lbl_8048897C_entry;
struct lbl_8048897C_t { lbl_8048897C_entry* ptr; s32 count; s32 unk_08; s32 unk_0C; };
extern struct lbl_8048897C_t lbl_8048897C;
extern s32 lbl_8055ECFC;
extern s32 lbl_8055ED00;
extern s32 lbl_8055ED04;
extern s32 lbl_8055ED0C;
extern u8 lbl_8055ED10;
extern u8 lbl_8055ED08;
extern int __cntlzw(unsigned int);
extern f32 lbl_80563134, lbl_80563138, lbl_8056313C;
extern void Texture_BindRenderTarget(s32);
extern void fn_802C9294(s32, s32);
extern void DrawList_loadMatrix(f32 *, f32, f32, f32);
extern void DrawList_setViewport(s32, s32, s32, s32);
extern void setCameraProjection(f32, f32, f32);
extern void setSavedFadeColor(s32);
extern void HomeMenu_applySavedFade(s32);
extern s32 lbl_8055ED14;
#pragma use_lmw_stmw off
#pragma dont_inline on
extern s8 lbl_8055ED18;
extern s32 lbl_8055ED1C;
extern f32 lbl_80563130;
struct lbl_80488B88_t { s32 w[12]; };
extern struct lbl_80488B88_t lbl_80488B88;
extern void drawShadowMapPasses(s32);
extern void fn_80203380(void*);
extern void fn_802036E4(s32, u8*, s32, s32, f32, f32);
#define LBL_80488B88_F ((f32*)&lbl_80488B88)
extern u16 lbl_8055ECF0;
extern f32 lbl_80563124, lbl_8056312C;
extern void fn_802D3ECC(u16);
extern s32 fn_802BE07C(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 fn_802C8BD0(s32);
extern void DrawList_RestoreNormalMode(void);
extern void gxSetAlphaUpdateEnable(s32);
extern void gxEnableDstAlpha(s32);
typedef struct { u8 pad[0x24]; f32 x; f32 y; f32 z; } unk_80203A88_dest;
void fn_802039CC(s32 arg0, struct lbl_80488B88_t* arg1);
extern s32 beginDrawListPass(s32, ...);
extern void fn_80202D50();
extern void fn_802C8B98(s32, s32);
extern f32 PSVECMag(const void *);
extern float __fabsf(float);
extern double __fabs(double);
extern double fn_8002F234(f32, f32);
extern double fn_8002EFB0(f32, f32);
extern void *DrawList_getGlobalDrawDirection(void);
extern void PSVECCrossProduct(f32 *, f32 *, f32 *);
extern void fn_802C8E00(s32, s32, f32, f32, f32, f32, f32);
extern void DrawList_endMeshPass(void);
extern double cos(double);
extern double sin(double);
extern f32 lbl_805630D8, lbl_805630F0, lbl_805630F4, lbl_805630F8, lbl_805630FC;
extern f32 lbl_80563100, lbl_80563104, lbl_80563110;
extern f64 lbl_80563108, lbl_80563118;

/* Branchless test: 1 when the scene state (lbl_8055ED14) is not 2, 0 when it is 2.
   For x != 2, (2 - x) | (x - 2) has its sign bit set, so >>31 yields the boolean. */
u32 fn_80202BE4(void) {
    return (u32)((2 - lbl_8055ED14) | (lbl_8055ED14 - 2)) >> 0x1FU;
}

extern s32 kNoTexSlot, kBlackColor, kWhiteColor;
extern f32 kShadowQuadMin, lbl_805630CC, kShadowQuadMax, lbl_805630D4;
extern u16 kShadowQuadIndices[];
extern void fn_802C8C04(s32);
extern void DrawList_SubmitTriangles(f32*, s32, u16*, s32);
#pragma push
#pragma paired_single off
#pragma processor 750
#pragma scheduling invalid_target
/* Draw the shadow/SWL map in two passes: pass 0 renders a black quad with no
   texture slot selected, pass 1 renders the same quad in white into the map's
   own texture slot. Each pass sets up an orthographic 2D draw list
   (fn_802C8C04), submits a 256x256 quad at (50,50) spanning the full S/T range
   (kShadowQuadIndices), then restores the normal draw mode. */
void drawShadowMapPasses(s32 shadowMapTexSlot) {
    /* One vertex of the submitted quad: position, color and S/T coordinates. */
    typedef struct { f32 pos[3]; u32 color; f32 s, t; } ShadowQuadVertex;
    typedef struct { s32 colors[2]; s32 texSlots[2]; u16 indices[6]; u16 pad[2]; ShadowQuadVertex vertices[4]; } ShadowWork;
    ShadowWork work;
    register f32 oneCoord;
    register f32 maxCoord;
    register f32 zeroCoord;
    register f32 minCoord;
    register volatile u16 *indexTable;
    register s32 *texSlotPtr;
    register s32 *colorPtr;
    register u32 pass;
    u16 tbl0, tbl1, tbl2, tbl3, tbl4, tbl5;
    s32 passColor;

    texSlotPtr = work.texSlots;
    work.texSlots[0] = *(volatile s32 *)&kNoTexSlot;
    colorPtr = work.colors;
    minCoord = kShadowQuadMin;
    indexTable = (volatile u16 *)kShadowQuadIndices;
    work.texSlots[1] = shadowMapTexSlot;
    zeroCoord = lbl_805630CC;
    pass = 0;
    work.colors[0] = *(volatile s32 *)&kBlackColor;
    maxCoord = kShadowQuadMax;
    work.colors[1] = *(volatile s32 *)&kWhiteColor;
    oneCoord = lbl_805630D4;
    do {
        fn_802C8C04(*texSlotPtr);
        tbl0 = indexTable[0]; tbl1 = indexTable[1]; tbl2 = indexTable[2];
        tbl3 = indexTable[3]; tbl4 = indexTable[4]; tbl5 = indexTable[5];
        work.indices[0] = tbl0; work.indices[1] = tbl1; work.indices[2] = tbl2;
        work.indices[3] = tbl3; work.indices[4] = tbl4; work.indices[5] = tbl5;
        work.vertices[0].pos[0] = minCoord; work.vertices[0].pos[1] = minCoord; work.vertices[0].pos[2] = zeroCoord;
        work.vertices[1].pos[0] = maxCoord; work.vertices[1].pos[1] = minCoord; work.vertices[1].pos[2] = zeroCoord;
        work.vertices[2].pos[0] = minCoord; work.vertices[2].pos[1] = maxCoord; work.vertices[2].pos[2] = zeroCoord;
        work.vertices[3].pos[0] = maxCoord; work.vertices[3].pos[1] = maxCoord; work.vertices[3].pos[2] = zeroCoord;
        work.vertices[2].s = zeroCoord; work.vertices[0].s = zeroCoord; work.vertices[3].s = oneCoord;
        work.vertices[1].s = oneCoord; work.vertices[1].t = zeroCoord; work.vertices[0].t = zeroCoord;
        work.vertices[3].t = oneCoord; work.vertices[2].t = oneCoord;
        passColor = *colorPtr;
        work.vertices[3].color = passColor; work.vertices[2].color = passColor;
        work.vertices[1].color = passColor; work.vertices[0].color = passColor;
        DrawList_SubmitTriangles((f32 *)work.vertices, 4, work.indices, 6);
        DrawList_RestoreNormalMode();
        pass++; texSlotPtr++; colorPtr++;
    } while (pass < 2);
}

#pragma scheduling invalid_target
void fn_80202D50(f32 *arg0) {
    f32 y, mag, inv, ny, lo, t, th;
    s32 i, n, r;
    lbl_8048897C_entry *e;
    lbl_8048897C_entry *a;
    lbl_8048897C_entry *b;
    s32 ha, hb;
    union { f64 d; u32 w[2]; } cvt1, cvt2;
    cvt1.w[0] = 0x43300000;
    cvt2.w[0] = 0x43300000;
    mag = PSVECMag(arg0);
    mag = (mag > lbl_805630D8) ? mag : lbl_805630D8;
    inv = lbl_805630D4 / mag;
    lo = lbl_805630CC;
    y = arg0[1] * inv;
    arg0[0] = arg0[0] * inv;
    ny = -y;
    arg0[1] = y;
    arg0[2] = arg0[2] * inv;
    ny = (lo > ny) ? lo : ny;
    th = (lbl_805630DC * (f32)fn_8002EFAC(ny)) / lbl_805630E0;
    e = lbl_8048897C.ptr + 1;
    n = lbl_8048897C.count;
    r = 0;
    {
        f64 bias = lbl_805630E8;
        for (i = 1; i < n; i++, e++) {
            cvt1.w[1] = (u32)e->w1 ^ 0x80000000U;
            if ((f32)(cvt1.d - bias) > th) {
                f32 u = lbl_805630D4;
                a = lbl_8048897C.ptr + i;
                b = lbl_8048897C.ptr + (i - 1);
                cvt1.w[0] = 0x43300000;
                cvt1.w[1] = (u32)a->w1 ^ 0x80000000U;
                cvt2.w[0] = 0x43300000;
                cvt2.w[1] = (u32)b->w1 ^ 0x80000000U;
                t = ((th - (f32)(cvt2.d - bias)) / ((f32)(cvt1.d - bias) - (f32)(cvt2.d - bias)));
                u = (u < t) ? u : t;
                u = (u > lbl_805630CC) ? u : lbl_805630CC;
                t = lbl_805630CC + u * lbl_805630D4;
                ha = ((s32 (*)(s32))getTextureSlotTexObj)(a->w0);
                hb = ((s32 (*)(s32))getTextureSlotTexObj)(b->w0);
                getTextureSlotTexObj(lbl_8055ED0C);
                fn_802D94E4(t, hb, ha);
                r = ((s32 (*)(s32))getTextureSlotTexObj)(lbl_8055ED0C);
                break;
            }
        }
    }
    if (r == 0) {
        r = ((s32 (*)(s32))getTextureSlotTexObj)(lbl_8048897C.ptr[lbl_8048897C.count - 1].w0);
    }
    fn_802D30DC(r);
}

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
void fn_80202F58(const void *arg0, const void *arg1, void *arg2) {
    union { f32 f; u32 u; } work[28];
    f32 var_f1, var_f2;
    f32 temp_f0, temp_f0_2, temp_f0_3;
    f32 temp_f1, temp_f1_2, temp_f1_3, temp_f1_4, temp_f1_5, temp_f1_6, temp_f1_7, temp_f1_8;
    f32 temp_f2, temp_f2_2, temp_f2_3;
    f32 temp_f30, temp_f30_2, temp_f30_3, temp_f31;
    f32 temp_f3, temp_f3_10, temp_f3_2, temp_f3_3, temp_f3_4, temp_f3_5, temp_f3_6, temp_f3_7, temp_f3_8, temp_f3_9;
    f32 temp_f4, temp_f4_2, temp_f4_3, temp_f5, temp_f5_2, temp_f6, temp_f6_2, temp_f7;
    f64 temp_f29;
    void *temp_r3;
    f32 scale, zero, one;
    u32 copy1, copy0;

    if ((f32)__fabs((double)(*(const f32 *)((const u8 *)arg1 + 0x1C))) < 0.999f) {
        temp_f6 = (*(const f32 *)((const u8 *)arg0 + 0)) - (*(const f32 *)((const u8 *)arg1 + 0x24));
        temp_f3 = (*(const f32 *)((const u8 *)arg0 + 8)) - (*(const f32 *)((const u8 *)arg1 + 0x2C));
        temp_f5 = (*(const f32 *)((const u8 *)arg0 + 4));
        temp_f1 = temp_f6 * lbl_805630F4;
        work[13].f = temp_f6;
        temp_f4 = temp_f5 - (*(const f32 *)((const u8 *)arg1 + 0x28));
        temp_f0 = temp_f3 * lbl_805630F4;
        work[15].f = temp_f3;
        work[14].f = temp_f4;
        work[25].f = lbl_805630CC;
        work[26].f = lbl_805630CC;
        work[27].f = lbl_805630CC;
        work[22].f = temp_f1;
        work[24].f = temp_f0;
        work[23].f = lbl_805630CC;
        temp_f1_2 = PSVECMag((const void *)&work[22].f);
        var_f2 = lbl_805630D8;
        var_f2 = var_f2 > temp_f1_2 ? var_f2 : temp_f1_2;
        temp_f4_2 = lbl_805630D4 / var_f2;
        temp_f3_2 = work[22].f * temp_f4_2;
        temp_f2 = work[23].f * temp_f4_2;
        temp_f1_3 = work[24].f * temp_f4_2;
        work[22].f = temp_f3_2;
        work[23].f = temp_f2;
        work[24].f = temp_f1_3;
        work[19].f = lbl_805630CC;
        work[20].f = lbl_805630D4;
        work[21].f = lbl_805630CC;
        work[10].u = work[13].u;
        work[11].u = work[14].u;
        work[12].u = work[15].u;
        fn_80202D50((void *)&work[10].f);
        PSVECCrossProduct((f32 *)&work[19].f, (f32 *)&work[22].f, (f32 *)&work[16].f);
        fn_802C8B98(lbl_8055ED00, (s32)&work[16].f);
        copy0 = ((volatile u32 *)&work[16].f)[0];
        copy1 = ((volatile u32 *)&work[16].f)[1];
        scale = lbl_805630F4;
        (*(u32 *)((u8 *)arg2 + 0)) = copy0;
        (*(u32 *)((u8 *)arg2 + 4)) = copy1;
        (*(u32 *)((u8 *)arg2 + 8)) = ((volatile u32 *)&work[16])[2];
        (*(u32 *)((u8 *)arg2 + 0xC)) = ((volatile u32 *)&work[16].f)[3];
        (*(u32 *)((u8 *)arg2 + 0x10)) = ((volatile u32 *)&work[16].f)[4];
        (*(u32 *)((u8 *)arg2 + 0x14)) = ((volatile u32 *)&work[16].f)[5];
        (*(u32 *)((u8 *)arg2 + 0x18)) = ((volatile u32 *)&work[16].f)[6];
        (*(u32 *)((u8 *)arg2 + 0x1C)) = ((volatile u32 *)&work[16].f)[7];
        (*(u32 *)((u8 *)arg2 + 0x20)) = ((volatile u32 *)&work[16].f)[8];
        (*(u32 *)((u8 *)arg2 + 0x24)) = ((volatile u32 *)&work[16].f)[9];
        (*(u32 *)((u8 *)arg2 + 0x28)) = ((volatile u32 *)&work[16].f)[10];
        (*(u32 *)((u8 *)arg2 + 0x2C)) = ((volatile u32 *)&work[16].f)[11];
        (*(f32 *)((u8 *)arg2 + 0)) = (f32)((*(f32 *)((u8 *)arg2 + 0)) * scale);
        (*(f32 *)((u8 *)arg2 + 4)) = (f32)((*(f32 *)((u8 *)arg2 + 4)) * scale);
        (*(f32 *)((u8 *)arg2 + 8)) = (f32)((*(f32 *)((u8 *)arg2 + 8)) * scale);
    } else {
        work[4].f = lbl_805630CC;
        work[5].f = lbl_805630CC;
        work[6].f = lbl_805630D4;
        work[7].u = work[4].u;
        work[8].u = work[5].u;
        work[9].u = work[6].u;
        fn_80202D50((void *)&work[7].f);
        fn_802C8BD0(lbl_8055ED00);
        zero = lbl_805630CC;
        one = lbl_805630D4;
        (*(f32 *)((u8 *)arg2 + 4)) = zero;
        (*(f32 *)((u8 *)arg2 + 0)) = one;
        (*(f32 *)((u8 *)arg2 + 8)) = zero;
        (*(f32 *)((u8 *)arg2 + 0xC)) = zero;
        (*(f32 *)((u8 *)arg2 + 0x10)) = one;
        (*(f32 *)((u8 *)arg2 + 0x14)) = zero;
        (*(f32 *)((u8 *)arg2 + 0x18)) = zero;
        (*(f32 *)((u8 *)arg2 + 0x1C)) = zero;
        (*(f32 *)((u8 *)arg2 + 0x20)) = one;
        (*(f32 *)((u8 *)arg2 + 0x24)) = zero;
        (*(f32 *)((u8 *)arg2 + 0x28)) = zero;
        (*(f32 *)((u8 *)arg2 + 0x2C)) = zero;
    }
    if (((s32 (*)(s32))beginDrawListPass)(4) != 0) {
        temp_r3 = DrawList_getGlobalDrawDirection();
        temp_f0 = (*(f32 *)((u8 *)temp_r3 + 0));
        temp_f2_2 = (*(f32 *)((u8 *)temp_r3 + 8));
        work[2].f = temp_f0;
        work[3].f = temp_f2_2;
        temp_f0_2 = (f32)fn_8002F234((temp_f0 * temp_f0) + (temp_f2_2 * temp_f2_2), temp_f2_2);
        var_f1 = lbl_805630F8;
        var_f1 = var_f1 > temp_f0_2 ? var_f1 : temp_f0_2;
        temp_f4_3 = lbl_805630D4 / var_f1;
        temp_f3_3 = work[2].f * temp_f4_3;
        temp_f0_3 = temp_f3_3 * lbl_805630F4;
        temp_f2_3 = work[3].f * temp_f4_3 * lbl_805630F4;
        work[2].f = temp_f0_3;
        work[3].f = temp_f2_3;
        temp_f1_4 = (f32)fn_8002EFB0(-temp_f0_3, temp_f2_3);
        temp_f31 = lbl_805630FC;
        work[0].f = temp_f31;
        temp_f29 = -temp_f1_4;
        work[1].f = lbl_80563100;
        temp_f30 = (f32)cos(temp_f29);
        temp_f3_4 = (f32)sin(temp_f29);
        temp_f1_5 = ((f32)temp_f31 * temp_f30) - (work[1].f * temp_f3_4);
        work[0].f = temp_f1_5;
        temp_f3_5 = (temp_f3_4 * temp_f31) + (work[1].f * temp_f30);
        work[1].f = temp_f3_5;
        fn_802C8E00(-1, 0, temp_f1_5, lbl_805630CC, temp_f3_5, lbl_80563104, lbl_80563104);
        temp_f30_2 = (f32)cos(lbl_80563108);
        temp_f5_2 = (f32)sin(lbl_80563108);
        temp_f7 = work[0].f * temp_f30_2;
        temp_f6_2 = temp_f3_5 * temp_f5_2;
        temp_f3_6 = (work[0].f * temp_f5_2) + (temp_f3_5 * temp_f30_2);
        temp_f1_6 = temp_f7 - temp_f6_2;
        work[1].f = temp_f3_6;
        work[0].f = temp_f1_6;
        fn_802C8E00(-1, 0, temp_f1_6, lbl_805630CC, temp_f3_6, lbl_80563110, lbl_80563104);
        temp_f1_7 = temp_f1_6 * lbl_805630F4;
        temp_f3_7 = work[1].f * lbl_805630F4;
        work[0].f = temp_f1_7;
        work[1].f = temp_f3_7;
        fn_802C8E00(-1, 1, temp_f1_7, lbl_805630CC, temp_f3_7, lbl_80563104, lbl_80563110);
        temp_f30_3 = (f32)cos(lbl_80563118);
        temp_f3_8 = (f32)sin(lbl_80563118);
        temp_f3_9 = work[0].f * temp_f3_8;
        temp_f1_8 = (work[0].f * temp_f30_3) - (work[1].f * temp_f3_8);
        work[0].f = temp_f1_8;
        temp_f3_10 = temp_f3_9 + (work[1].f * temp_f30_3);
        work[1].f = temp_f3_10;
        fn_802C8E00(-1, 1, temp_f1_8, lbl_805630CC, temp_f3_10, lbl_80563110, lbl_80563110);
        DrawList_endMeshPass();
    }
    DrawList_RestoreNormalMode();
}
#pragma pop
extern s32 beginDrawListPass(s32, ...);
extern void fn_802C8E00(s32, s32, f32, f32, f32, f32, f32);
extern void DrawList_endMeshPass(void);
extern double fn_801DCF48(s32, f32, f32);
extern f32 PSVECMag(const void *);
extern double cos(double);
extern double sin(double);
extern u32 lbl_802F9D58[4];
extern f32 lbl_805630CC;
extern f32 lbl_805630D4;
extern f32 lbl_805630E0;
extern double lbl_805630E8;
extern f32 lbl_805630F8;
extern f32 lbl_80563120;
extern f32 lbl_80563124;
extern f32 lbl_80563128;
extern f32 lbl_805630CC, lbl_805630D4, lbl_805630E0, lbl_805630F8;
extern f32 lbl_80563120, lbl_80563124, lbl_80563128;
#pragma scheduling invalid_target
void fn_80203380(void *argp) {
    f32 *arg0 = (f32 *)argp;
    struct {
        volatile f32 radius;
        volatile f32 height;
        f32 vec2[3];
        f32 vec1[3];
        volatile f32 x;
        volatile f32 y;
        volatile f32 z;
        f32 pad;
        u32 heights[4];
        u32 cvt[2];
    } work;
    u32 *data;
    f32 *height;
    f32 secondY, colorScale, one, minMag, radius, angleDivisor, angleScale;
    double bias;
    s32 angle;
    u32 row;
    s32 count;
    u32 first, second, third, fourth;

    fn_802C8BD0(-1);
    data = lbl_802F9D58;
    first = *data++;
    second = data[0];
    third = data[1];
    fourth = data[2];
    work.heights[0] = first;
    work.heights[1] = second;
    work.heights[2] = third;
    work.heights[3] = fourth;
    fn_802C8DBC(0xA0, third, second, first);

    minMag = lbl_805630F8;
    height = (f32 *)work.heights;
    bias = lbl_805630E8;
    angleScale = lbl_805630E0;
    angleDivisor = lbl_80563120;
    radius = lbl_805630CC;
    one = lbl_805630D4;
    colorScale = lbl_80563124;
    secondY = lbl_80563128;

    for (row = 0; row < 4; row++, height++) {
        f32 h = *height;
        for (count = 0, angle = 0; count < 0x14; count++, angle += 2) {
            union { f64 d; u32 w[2]; } *cvt = (void *)work.cvt;
            f32 c, theta, s, x, z, y, q0, q1, q2, q3, baseX, baseZ, dx, dy, dz, mag, scale, denom, t0, t1, t2, t3, t4, t5;

            work.radius = radius;
            work.height = h;
            cvt->w[0] = 0x43300000;
            cvt->w[1] = ((u32)angle) ^ 0x80000000U;
            theta = angleScale * (f32)(cvt->d - bias) / angleDivisor;
            c = (f32)cos((double)theta);
            s = (f32)sin((double)theta);
            baseX = arg0[9];
            q0 = h * c;
            q1 = radius * s;
            q2 = radius * c;
            baseZ = arg0[11];
            q3 = h * s;
            z = (q1 + q0) + baseZ;
            x = (q2 - q3) + baseX;
            work.height = z;
            work.radius = x;
            y = (f32)fn_801DCF48(0, x, z);
            work.y = y;
            work.x = work.radius;
            work.z = z;

            dx = work.radius - arg0[9];
            dy = work.y - arg0[10];
            dz = z - arg0[11];
            t0 = dy * arg0[1];
            t1 = dx * arg0[0];
            t2 = dx * arg0[3];
            t3 = dy * arg0[4];
            t4 = dx * arg0[6];
            t5 = dy * arg0[7];
            t1 = t1 + t0;
            t2 = t2 + t3;
            t4 = t4 + t5;
            t0 = dz * arg0[2];
            t3 = dz * arg0[5];
            t5 = dz * arg0[8];
            work.vec1[0] = t0 + t1;
            work.vec1[1] = t3 + t2;
            work.vec1[2] = t5 + t4;
            mag = PSVECMag((const void *)work.vec1);
            if (minMag > mag) {
                mag = minMag;
                scale = one / mag;
                work.vec1[0] *= scale;
                work.vec1[1] *= scale;
                work.vec1[2] *= scale;
                denom = one + work.vec1[1];
                fn_802C8E00((s32)0xFF000000, 1,
                    (colorScale * work.vec1[0]) / denom, lbl_805630CC,
                    (colorScale * work.vec1[2]) / denom, lbl_805630CC, lbl_805630CC);
            }

            dx = work.x - arg0[9];
            dy = secondY - arg0[10];
            dz = z - arg0[11];
            t0 = dy * arg0[1];
            t1 = dx * arg0[0];
            t2 = dx * arg0[3];
            t3 = dy * arg0[4];
            t4 = dx * arg0[6];
            t5 = dy * arg0[7];
            t1 = t1 + t0;
            t2 = t2 + t3;
            t4 = t4 + t5;
            t0 = dz * arg0[2];
            t3 = dz * arg0[5];
            t5 = dz * arg0[8];
            work.vec2[0] = t0 + t1;
            work.vec2[1] = t3 + t2;
            work.vec2[2] = t5 + t4;
            mag = PSVECMag((const void *)work.vec2);
            if (minMag > mag) {
                mag = minMag;
                scale = one / mag;
                work.vec2[0] *= scale;
                work.vec2[1] *= scale;
                work.vec2[2] *= scale;
                denom = one + work.vec2[1];
                fn_802C8E00((s32)0xFF000000, 1,
                    (colorScale * work.vec2[0]) / denom, lbl_805630CC,
                    (colorScale * work.vec2[2]) / denom, lbl_805630CC, lbl_805630CC);
            }
        }
    }
    fn_802C8E48();
    fn_802C8D74();
}

#pragma processor 750
#pragma opt_strength_reduction off
void fn_802036E4(s32 arg0, u8* arg1, s32 arg2, s32 arg3, f32 farg0, f32 farg1) {
    struct { f32 n[2]; f32 d[3]; f32 v[3]; f32 p[3]; } s;
    register f32 f31;
    f32* g;
    s32 j;
    s32 bit1, bit0;
    s32 i;
    u8* e;
    register f32 f28, f27, f26;
    f32 mag;
    f32 dx, dy, dz;
    f32 inv;
    f32 den;
    f32 a, b, c;

    if (arg0 != lbl_8055ED1C) {
        lbl_8055ED1C = arg0;
        DrawList_RestoreNormalMode();
        fn_802C8BD0(lbl_8055ED1C);
        fn_802D3ECC(lbl_8055ECF0);
    }
    if (((s32 (*)(s32))beginDrawListPass)(arg3 * 8) != 0) {
        g = (f32*)&lbl_80488B88;
        f26 = lbl_805630F8;
        f27 = lbl_805630D4;
        f28 = lbl_80563124;
        f31 = lbl_8056312C;
        for (i = 0; i < arg3; i++) {
            e = arg1 + i * arg2;
            dx = *(f32*)e - g[9];
            dz = ((f32*)e)[2] - g[11];
            dy = ((f32*)e)[1] - g[10];
            s.v[0] = dx;
            s.v[1] = dy;
            s.v[2] = dz;
            s.n[0] = dz;
            s.n[1] = -dx;
            mag = (f32)((double (*)(f32))fn_8002F234)(dz * dz + s.n[1] * s.n[1]);
            if (mag > f31) {
                inv = f27 / mag;
                s.n[0] *= inv;
                s.n[1] *= inv;
                for (j = 0; j < 4; j++) {
                    {
                        f32 p0 = ((f32*)e)[0];
                        f32 p1 = ((f32*)e)[1];
                        f32 p2 = ((f32*)e)[2];
                        s.p[0] = p0;
                        s.p[1] = p1;
                        s.p[2] = p2;
                    }
                    bit0 = j & 1;
                    if (bit0 != 0) {
                        s.p[0] = s.p[0] + s.n[0] * farg0;
                        s.p[2] = s.p[2] + s.n[1] * farg0;
                    } else {
                        s.p[0] = s.p[0] - s.n[0] * farg0;
                        s.p[2] = s.p[2] - s.n[1] * farg0;
                    }
                    bit1 = j & 2;
                    if (bit1 != 0) {
                        s.p[1] += farg1;
                    }
                    a = s.p[0] - g[9];
                    b = s.p[1] - g[10];
                    c = s.p[2] - g[11];
                    s.d[0] = a * g[0] + b * g[1] + c * g[2];
                    s.d[1] = a * g[3] + b * g[4] + c * g[5];
                    s.d[2] = a * g[6] + b * g[7] + c * g[8];
                    mag = PSVECMag(s.d);
                    if (f26 > mag) {
                        mag = f26;
                    }
                    inv = f27 / mag;
                    s.d[0] = s.d[0] * inv;
                    s.d[1] = s.d[1] * inv;
                    s.d[2] = s.d[2] * inv;
                    den = f27 + s.d[1];
                    fn_802C8E00((s32)0xFF404040, j >= 2, (f28 * s.d[0]) / den, lbl_805630CC, (f28 * s.d[2]) / den,
                                bit1 != 0 ? f27 : lbl_805630CC, bit0 != 0 ? lbl_805630D4 : lbl_805630CC);
                }
            }
        }
        DrawList_endMeshPass();
    }
}
#pragma opt_strength_reduction reset
void fn_802039CC(s32 arg0, struct lbl_80488B88_t *arg1)
{
  s32 *dest;
  s32 w0;
  s32 w1;
  s32 w2;
  s32 w3;
  s32 w4;
  s32 w5;
  s32 w6;
  s32 w7;
  s32 w8;
  s32 w9;
  s32 w10;
  unsigned short w11;
  lbl_8055ED1C = -1;
  fn_802C8BD0(-1);
  w0 = arg1->w[0];
  w1 = arg1->w[1];
  w2 = arg1->w[2];
  w3 = arg1->w[3];
  w4 = arg1->w[4];
  w6 = arg1->w[6];
  w7 = arg1->w[7];
  w8 = arg1->w[8];
  w9 = arg1->w[9];
  w11 = arg1->w[11];
  w5 = arg1->w[5];
  w10 = arg1->w[10];
  dest = &lbl_80488B88.w[0];
  *(dest++) = w0;
  *(dest++) = w1;
  *(dest++) = w2;
  *(dest++) = w3;
  *(dest++) = w4;
  *(dest++) = w5;
  *(dest++) = w6;
  *(dest++) = w7;
  *(dest++) = w8;
  *(dest++) = w9;
  *(dest++) = w10;
  *dest = w11;
  fn_802BE07C(arg0 + 0x24, (s32) fn_802036E4, w10, w9, w8, w7, w6, w5);
  fn_802C8D74();
}
#pragma scheduling invalid_target
void fn_80203A88(const void* arg0, s32 arg1, unk_80203A88_dest* arg2) {
    f32 var_f0;
    f32 var_f1;
    f32 var_f2;
    f32 var_f3;

    if (fn_80202BE4() == 0) {
        gxSetAlphaUpdateEnable(1);
        gxEnableDstAlpha(0x5A);
        var_f2 = ((f32*)arg0)[1];
        var_f0 = lbl_80563130;
        var_f0 = var_f2 + var_f0;
        var_f1 = ((f32*)arg0)[2];
        arg2->x = (var_f3 = ((f32*)arg0)[0]);
        arg2->z = var_f1;
        arg2->y = var_f0;
        fn_802039CC(arg1, (struct lbl_80488B88_t*)arg2);
        fn_80203380(arg2);
        gxEnableDstAlpha(0);
    }
}
#pragma push
#pragma scheduling on
void fn_80203B20(s32 arg0, s32 arg1, s32 arg2)
{
  u8 stack[0x60];
  fn_802CB274(lbl_8055ECFC);
  if (lbl_8055ED08 != 0)
  {
    fn_802C9294(lbl_8055ECFC, 0);
    ((f32 *) (stack + 0x30))[9] = lbl_805630CC;
    ((f32 *) (stack + 0x30))[10] = lbl_80563134;
    ((f32 *) (stack + 0x30))[11] = lbl_805630CC;
    ((f32 *) (stack + 0x30))[0] = lbl_805630D4;
    ((f32 *) (stack + 0x30))[1] = lbl_805630CC;
    ((f32 *) (stack + 0x30))[2] = lbl_805630CC;
    ((f32 *) (stack + 0x30))[3] = lbl_805630CC;
    ((f32 *) (stack + 0x30))[4] = lbl_805630CC;
    ((f32 *) (stack + 0x30))[5] = lbl_805630D4;
    ((f32 *) (stack + 0x30))[6] = lbl_805630CC;
    ((f32 *) (stack + 0x30))[7] = lbl_805630F4;
    ((f32 *) (stack + 0x30))[8] = lbl_805630CC;
    fn_802C8638((f32 *) (stack + 0x30), lbl_805630D4, lbl_80563134, lbl_805630CC);
    fn_802C87B4(0, 0, 0x100, 0x100);
    fn_802C974C(lbl_805630D4, lbl_80563138, lbl_8056313C);
    setSavedFadeColor(0xFF00FF00);
    fn_802C88BC(-1);
    fn_80202F58((void *) arg1, (void *) arg0, (s32 *) stack);
    if ((fn_80202BE4() == 0) && (arg2 != 0))
    {
      fn_80203A88((void *) arg1, arg0, (unk_80203A88_dest *) stack);
    }
    fn_802C9294(-1, 0);
    lbl_8055ED08 = (short) (lbl_8055ED08 == 0);
  }
}
#pragma pop
extern s32 fn_8012C33C(char *);
extern void boundedSprintf(char *, s32, const char *, ...);
extern s32 RegisterTextureByName(const char *, s32);
extern s32 fn_802CAE98(s32, const char *);
extern s32 TextureSlot_setModes(s32, s32, s32);
extern s32 fn_802CB128(s32, s32, s32, s32);
extern const char lbl_8033BA88[];
extern u8 lbl_8055ED08;
#pragma push
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
void fn_80203C50(unsigned int arg0)
{
  char name[0x20];
  const char *base = lbl_8033BA88;
  const char *first = base + 0;
  s32 i;
  s32 count;
  lbl_8048897C_entry *entries;
  s32 resource;
  lbl_8055ED14 = arg0;
  lbl_8055ED18 = 1;
  if (arg0 == 1)
  {
    first = base + 0xC;
  }
  lbl_8055ED00 = fn_802CAC28(first, 0);
  lbl_8055ED04 = fn_802CAC28(base + 0x18, 0);
  lbl_8055ED0C = fn_802CAC28(base + 0x24, 0);
  for (i = 0; i < 0x5A; i++)
  {
    boundedSprintf(name, 0x20, base + 0x30, i);
    if (fn_8012C33C(name) != 0)
    {
      resource = fn_802CAC28(name, 0);
      count = lbl_8048897C.count;
      entries = lbl_8048897C.ptr;
      lbl_8048897C.count = count + 1;
      entries[count].w0 = resource;
      entries[count].w1 = i;
    }
  }

  resource = fn_802CB128(0x100, 0x100, 0, 1);
  lbl_8055ECFC = resource;
  fn_802CAE98(resource, first);
  fn_802CAE98(lbl_8055ED00, base + 0x3C);
  fn_802CAF1C(lbl_8055ECFC, 6, 0x50);
  fn_80202BE4();
  lbl_8055ED08 = 1;
}
#pragma pop
/* Release a resource handle slot if it is valid and mark it as unused (-2). */
void fn_80203D84(s32* arg0) {
    s32 temp_r0;

    temp_r0 = *arg0;
    if (temp_r0 != -2) {
        fn_802CAC54(temp_r0);
        *arg0 = -2;
    }
}
#pragma dont_inline off

#pragma scheduling invalid_target
void fn_80203DC8(void) {
    /* Release global texture/resource handles, reset cached resources, and clear all entries in the global resource list. */
    struct lbl_8048897C_t *resourceListBase;
    struct lbl_8048897C_t *resourceList;
    s32 byteOffset;
    s32 index;
    s32 savedResource;

    savedResource = lbl_8055ECFC;
    *(volatile u8 *)&lbl_8055ED18 = 0;
    if (savedResource != -2) {
        fn_802CB228();
        lbl_8055ECFC = -2;
    }
    fn_80203D84(&lbl_8055ED00);
    fn_80203D84(&lbl_8055ED04);
    fn_80203D84(&lbl_8055ED0C);
    ((void (*)(void *))fn_802D050C)(0);
    fn_802D30DC(0);
    resourceListBase = (struct lbl_8048897C_t *)((s32)&lbl_8048897C - 0x8000);
    resourceList = (struct lbl_8048897C_t *)((s32)resourceListBase + 0x8000);
    index = 0;
    byteOffset = 0;
    while (index < resourceList->count) {
        fn_80203D84((s32 *)((u8 *)lbl_8048897C.ptr + byteOffset));
        byteOffset += 8;
        index += 1;
    }
    resourceList->count = 0;
}
extern void fn_802D050C(void*);
void setupCarPreviewScreen(void) {
    /* Set up the screen before drawing a UI car preview: draw the shadow/SWL map
     * for this view, bind its environment texture into GX, then restore the
     * normal draw mode. Arguments the callers pass are intentionally ignored. */
    #define DrawShadowMap   fn_80203B20   /* renders the shadow/SWL-map overlay; uses the caller's live registers */
    #define GetTexSlotField getTextureSlotTexObj   /* reads field +0x28 of the texture-slot record at the given index */
    #define LoadEnvTexture  fn_802D9230   /* loads the environment texture object into GX */
    #define SetDrawMode     fn_802D050C   /* stores the current draw mode (0 = normal) */
    #define ShadowMapSlot   lbl_8055ECFC  /* texture-slot index of the shadow/SWL map */
    #define EnvMapSlot      lbl_8055ED04  /* texture-slot index of the environment map */

    ((void (*)(void))DrawShadowMap)();
    GetTexSlotField(ShadowMapSlot);
    LoadEnvTexture();
    GetTexSlotField(EnvMapSlot);
    SetDrawMode(0);

    #undef DrawShadowMap
    #undef GetTexSlotField
    #undef LoadEnvTexture
    #undef SetDrawMode
    #undef ShadowMapSlot
    #undef EnvMapSlot
}

/* No-op stub in the rendering group: called during the scene draw sequence but does nothing. */
void fn_80203EC0(void) {

}

/* When scene state (lbl_8055ED14) equals 2 -- fn_80202BE4 is false for that value
 * -- resolve the shadow/SWL map's texture-slot record via Texture_BindShadowMap.
 * lbl_8055ECFC is that map's texture-slot index. */
void fn_80203EC4(void) {
    if (fn_80202BE4() == 0) {
        Texture_BindShadowMap(lbl_8055ECFC);
    }
}

void fn_80203EF4(void) {
    /* If the shadow-map enable flag is set, run the shadow/SWL map work for the current map slot. */
    if (lbl_8055ED10 == 0) {
        return;
    }
    drawShadowMapPasses(lbl_8055ECFC);
}

/* Empty hook closing the scene draw group, right after the shadow/SWL-map pass
 * fn_80203EF4: the shipped game leaves it a bare `blr`. */
void fn_80203F0C(void) {

}

