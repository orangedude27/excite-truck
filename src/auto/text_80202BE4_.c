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


void releaseTextureHandle(s32* arg0);
void releaseCachedResources(void);
void setupCarPreviewScreen(void);
void bindShadowMapTexture(void);
extern void releaseTextureRef(s32);
extern void freeTextureSlot(void);
extern void Texture_BindShadowMap(s32);
extern void getTextureSlotTexObj(s32);
extern void gxSetDrawState(s32);
extern void gxSetBumpMapGfxState(s32);
extern void setEnvMapTexture(void);
extern void renderShadowMapFrame();
extern void fn_802D050C_var(void);
#define gxSetDrawState(...) fn_802D050C_var()
extern u32 isNotShadowMapMode(void);
extern f32 lbl_805630DC;
extern f32 lbl_805630E0;
extern double lbl_805630E8;
extern double asinThunk(double);
extern void drBlendTextures(f32, s32, s32);
typedef struct { s32 w0; s32 w1; } lbl_8048897C_entry;
struct lbl_8048897C_t { lbl_8048897C_entry* ptr; s32 count; s32 unk_08; s32 unk_0C; };
extern struct lbl_8048897C_t gNumberedTextureList;
extern s32 sShadowMapTexture;
extern s32 sEnvMapSlot;
extern s32 sEnvMapTexture;
extern s32 sImapSlot;
extern u8 sShadowMapEnabled;
extern u8 sShadowMapReady;
extern int __cntlzw(unsigned int);
extern f32 lbl_80563134, lbl_80563138, lbl_8056313C;
extern void Texture_BindRenderTarget(s32);
extern void selectViewTexture(s32, s32);
extern void DrawList_loadMatrix(f32 *, f32, f32, f32);
extern void DrawList_setViewport(s32, s32, s32, s32);
extern void setCameraProjection(f32, f32, f32);
extern void setSavedFadeColor(s32);
extern void HomeMenu_applySavedFade(s32);
extern s32 sShadowMapModeState;
#pragma use_lmw_stmw off
#pragma dont_inline on
extern s8 sTexturesLoaded;
extern s32 sDrawListMaterial;
extern f32 lbl_80563130;
/* A 12-float (3x4) view matrix, the form this unit keeps the camera in: the
 * camera's 3x3 rotation as w[0..8] (each w[i] is a float) and its world position
 * in w[9..11].  initDefaultViewMatrix fills in the identity and -365.0, and
 * drawMapMeshQuads projects each mesh quad through the copy in sCurrentViewMatrix. */
typedef struct { s32 w[12]; } ViewMatrix;
extern ViewMatrix sCurrentViewMatrix;
extern void drawShadowMapPasses(s32);
extern void fn_80203380(void*);
extern void drawMapMeshQuads(s32, u8*, s32, s32, f32, f32);
extern u16 sRequestedBlendMode;
extern f32 lbl_80563124, lbl_8056312C;
extern void setRequestedBlendMode802D3ECC(u16);
extern void queryNearbyMapMeshes(void *, float (*)(int, int, int, short, float, float, float));
extern s32 DrawList_ResetAndBeginMode2(s32);
extern void DrawList_RestoreNormalMode(void);
extern void gxSetAlphaUpdateEnable(s32);
extern void gxEnableDstAlpha(s32);
/* Same 48-byte layout as ViewMatrix; drawShadowMapOverlayMeshes fills only the position words x/y/z (+0x24). */
typedef struct { u8 pad[0x24]; f32 x; f32 y; f32 z; } unk_80203A88_dest;
void drawNearbyMapMeshQuads(s32 camera, const ViewMatrix* viewMatrix);
extern s32 beginDrawListPass(s32, ...);
extern void selectMapTextureByPitch();
extern void DrawList_beginMode2Draw(s32, s32);
extern f32 PSVECMag(const void *);
extern float __fabsf(float);
extern double __fabs(double);
extern double mslSqrt(f32, f32);
extern double atan2Thunk(f32, f32);
extern void *DrawList_getGlobalDrawDirection(void);
extern void PSVECCrossProduct(f32 *, f32 *, f32 *);
extern void updateDrawListActiveFlag(s32, s32, f32, f32, f32, f32, f32);
extern void DrawList_endMeshPass(void);
extern double cos(double);
extern double sin(double);
extern f32 lbl_805630D8, lbl_805630F0, lbl_805630F4, lbl_805630F8, lbl_805630FC;
extern f32 lbl_80563100, lbl_80563104, lbl_80563110;
extern f64 lbl_80563108, lbl_80563118;

/* Branchless test: returns 1 when the shadow-map scene state (sShadowMapModeState) is not 2, 0 when it is 2.
   For x != 2, (2 - x) | (x - 2) has its sign bit set, so >>31 yields the boolean. */
u32 isNotShadowMapMode(void) {
    return (u32)((2 - sShadowMapModeState) | (sShadowMapModeState - 2)) >> 0x1FU;
}

extern s32 kNoTexSlot, kBlackColor, kWhiteColor;
extern f32 kShadowQuadMin, lbl_805630CC, kShadowQuadMax, lbl_805630D4;
extern u16 kShadowQuadIndices[];
extern void DrawList_beginOrthoProjection(s32);
extern void DrawList_SubmitTriangles(f32*, s32, u16*, s32);
#pragma push
#pragma paired_single off
#pragma processor 750
#pragma scheduling invalid_target
/* Draw the shadow/SWL map in two passes: pass 0 renders a black quad with no
   texture slot selected, pass 1 renders the same quad in white into the map's
   own texture slot. Each pass sets up an orthographic 2D draw list
   (DrawList_beginOrthoProjection), submits a 256x256 quad at (50,50) spanning the full S/T range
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
        DrawList_beginOrthoProjection(*texSlotPtr);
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
/* Choose the numbered map texture ("imap%d.tex") that matches the camera's pitch, blending
 * it with its neighbour: normalize the view direction in place, take its elevation angle in
 * degrees (180 * asin(clamped y) / pi), walk gNumberedTextureList — which holds a
 * (texture, angle) pair per registered imap — to the first entry whose angle is above that,
 * and blend that texture with the previous one by where the angle falls between the two. The
 * blended texture becomes the bump/environment map; past the last entry the last texture is
 * used alone. */
#pragma scheduling invalid_target
void selectMapTextureByPitch(f32 *direction) {
    f32 y, mag, inv, ny, lo, blend, pitchDegrees;
    register lbl_8048897C_entry *e;
    s32 i, n, texSlot;
    lbl_8048897C_entry *above;
    lbl_8048897C_entry *below;
    s32 aboveTexSlot;
    s32 belowTexSlot;
    f32 temp;
    f32 temp2;

    mag = PSVECMag(direction);
    mag = (mag > lbl_805630D8) ? mag : lbl_805630D8;
    inv = lbl_805630D4 / mag;
    temp = direction[0] * inv;
    lo = lbl_805630CC;
    y = direction[1] * inv;
    direction[0] = temp;
    temp2 = -y;
    ny = temp2;
    direction[1] = y;
    direction[2] = direction[2] * inv;
    ny = (lo > ny) ? lo : ny;
    pitchDegrees = (lbl_805630DC * (f32)asinThunk(ny)) / lbl_805630E0;
    texSlot = 0;
    for (i = 1, e = gNumberedTextureList.ptr + 1; i < gNumberedTextureList.count; e++, i++) {
  f32 temp3;
        temp3 = (f32)e->w1;
        if (temp3 > pitchDegrees) {
            register f32 u = lbl_805630D4;
            f32 fa, fb;
            above = gNumberedTextureList.ptr + i;
            below = gNumberedTextureList.ptr + (i - 1);
            fa = (f32)above->w1;
            fb = (f32)below->w1;
            blend = (pitchDegrees - fb) / (fa - fb);
            u = (u < blend) ? u : blend;
            u = (u > lbl_805630CC) ? u : lbl_805630CC;
            blend = lbl_805630CC + u * lbl_805630D4;
            aboveTexSlot = ((s32 (*)(s32))getTextureSlotTexObj)(above->w0);
            belowTexSlot = ((s32 (*)(s32))getTextureSlotTexObj)(below->w0);
            ((void (*)(s32, s32, s32, f32))drBlendTextures)(
                ((s32 (*)(s32))getTextureSlotTexObj)(sImapSlot), belowTexSlot, aboveTexSlot, blend);
            texSlot = ((s32 (*)(s32))getTextureSlotTexObj)(sImapSlot);
            break;
        }
    }
    if (texSlot == 0) {
        s32 idx = gNumberedTextureList.count - 1;
        texSlot = ((s32 (*)(s32))getTextureSlotTexObj)(gNumberedTextureList.ptr[idx].w0);
    }
    gxSetBumpMapGfxState(texSlot);
}

/* Prepare the shadow/SWL map's environment view and draw its direction arrows. If the
 * camera's forward component (+0x1C) is within 0.999 of level it builds the env-map 3x4 from
 * the camera-to-effect direction (effect position minus the camera position at +0x24..+0x2C),
 * picks the numbered map texture by pitch (selectMapTextureByPitch), opens the mode-2 draw
 * with the env map and copies that matrix into *arg2; otherwise it selects the texture for a
 * straight-up direction and writes the identity matrix. It then draws four arrow quads from
 * the camera's global draw direction (rotated by the fixed angles in .sdata2) through
 * updateDrawListActiveFlag and restores the normal draw mode. */
#pragma push
#pragma processor 750
void drawShadowMapEnvViewAndArrows(const void *arg0, const void *arg1, void *arg2) {
    struct { f32 qx, qy, dx, dy; } pt;
    union { f32 f; u32 u; } work[24];
    f32 var_f1, var_f2;
    f32 temp_f0, temp_f0_2, temp_f0_3;
    f32 temp_f1, temp_f1_2, temp_f1_3, temp_f1_4;
    f32 temp_f2, temp_f2_2, temp_f2_3;
    f32 temp_f30, temp_f30_2, temp_f30_3;
    f32 temp_f3, temp_f3_2, temp_f3_3, temp_f3_4;
    f32 temp_f4, temp_f4_3, temp_f5, temp_f5_2, temp_f6;
    f32 oldX;
    register void *temp_r3;
    f64 temp_f29;
    f32 zero, one;

    if ((f32)__fabs((double)(*(const f32 *)((const u8 *)arg1 + 0x1C))) < 0.999f) {
        f32 temp;
        temp = (*(const f32 *)((const u8 *)arg0 + 0)) - (*(const f32 *)((const u8 *)arg1 + 0x24));
        temp_f6 = temp;
        temp_f3 = (*(const f32 *)((const u8 *)arg0 + 8)) - (*(const f32 *)((const u8 *)arg1 + 0x2C));
        temp_f5 = (*(const f32 *)((const u8 *)arg0 + 4));
        temp_f1 = temp_f6 * lbl_805630F4;
        work[9].f = temp_f6;
        temp_f4 = temp_f5 - (*(const f32 *)((const u8 *)arg1 + 0x28));
        temp_f0 = temp_f3 * lbl_805630F4;
        work[11].f = temp_f3;
        work[10].f = temp_f4;
        work[21].f = lbl_805630CC;
        work[22].f = lbl_805630CC;
        work[23].f = lbl_805630CC;
        work[18].f = temp_f1;
        work[20].f = temp_f0;
        work[19].f = lbl_805630CC;
        temp_f1_2 = PSVECMag((const void *)&work[18].f);
        var_f2 = lbl_805630D8;
        var_f2 = var_f2 > temp_f1_2 ? var_f2 : temp_f1_2;
        temp_f3_2 = work[18].f * (lbl_805630D4 / var_f2);
        temp_f2 = work[19].f * (lbl_805630D4 / var_f2);
        temp_f1_3 = work[20].f * (lbl_805630D4 / var_f2);
        work[18].f = temp_f3_2;
        work[19].f = temp_f2;
        work[20].f = temp_f1_3;
        work[15].f = lbl_805630CC;
        work[16].f = lbl_805630D4;
        work[17].f = lbl_805630CC;
        work[6].u = work[9].u;
        work[7].u = work[10].u;
        work[8].u = work[11].u;
        selectMapTextureByPitch((void *)&work[6].f);
        PSVECCrossProduct((f32 *)&work[15].f, (f32 *)&work[18].f, (f32 *)&work[12].f);
        DrawList_beginMode2Draw(sEnvMapSlot, (s32)&work[12].f);
        {
            typedef struct { u32 w[9]; } Mtx33W;
            typedef struct { u32 w[3]; } Vec3W;
            *(Mtx33W *)arg2 = *(Mtx33W *)&work[12].f;
            *(Vec3W *)((u8 *)arg2 + 0x24) = *(Vec3W *)&work[21].f;
        }
        (*(f32 *)((u8 *)arg2 + 0)) *= -1.0f;
        (*(f32 *)((u8 *)arg2 + 4)) *= -1.0f;
        (*(f32 *)((u8 *)arg2 + 8)) *= -1.0f;
    } else {
        work[0].f = lbl_805630CC;
        work[1].f = lbl_805630CC;
        work[2].f = lbl_805630D4;
        work[3].u = work[0].u;
        work[4].u = work[1].u;
        work[5].u = work[2].u;
        selectMapTextureByPitch((void *)&work[3].f);
        DrawList_ResetAndBeginMode2(sEnvMapSlot);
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
        temp_f0 = (*(const f32 *)((const u8 *)temp_r3 + 0));
        temp_f2_2 = (*(const f32 *)((const u8 *)temp_r3 + 8));
        pt.dx = temp_f0;
        pt.dy = temp_f2_2;
        temp_f0_2 = (f32)((double (*)(f32))mslSqrt)((temp_f0 * temp_f0) + (temp_f2_2 * temp_f2_2));
        var_f1 = lbl_805630F8;
        var_f1 = var_f1 > temp_f0_2 ? var_f1 : temp_f0_2;
        temp_f4_3 = lbl_805630D4 / var_f1;
        temp_f3_3 = pt.dx * temp_f4_3;
        temp_f2_3 = pt.dy * temp_f4_3;
        temp_f0_3 = temp_f3_3 * lbl_805630F4;
        temp_f2_3 = temp_f2_3 * lbl_805630F4;
        pt.dx = temp_f0_3;
        pt.dy = temp_f2_3;
        temp_f1_4 = (f32)atan2Thunk(-temp_f0_3, temp_f2_3);
        pt.qx = lbl_805630FC;
        temp_f29 = -temp_f1_4;
        pt.qy = lbl_80563100;
        oldX = pt.qx;
        temp_f30 = (f32)cos(temp_f29);
        temp_f3_4 = (f32)sin(temp_f29);
        pt.qx = (pt.qx * temp_f30) - (pt.qy * temp_f3_4);
        pt.qy = (oldX * temp_f3_4) + (pt.qy * temp_f30);
        updateDrawListActiveFlag(-1, 0, pt.qx, lbl_805630CC, pt.qy, lbl_80563104, lbl_80563104);
        oldX = pt.qx;
        temp_f30_2 = (f32)cos(lbl_80563108);
        temp_f5_2 = (f32)sin(lbl_80563108);
        pt.qx = (pt.qx * temp_f30_2) - (pt.qy * temp_f5_2);
        pt.qy = (oldX * temp_f5_2) + (pt.qy * temp_f30_2);
        updateDrawListActiveFlag(-1, 0, pt.qx, lbl_805630CC, pt.qy, lbl_80563110, lbl_80563104);
        pt.qx *= lbl_805630F4;
        pt.qy *= lbl_805630F4;
        updateDrawListActiveFlag(-1, 1, pt.qx, lbl_805630CC, pt.qy, lbl_80563104, lbl_80563110);
        oldX = pt.qx;
        temp_f30_3 = (f32)cos(lbl_80563118);
        temp_f3_4 = (f32)sin(lbl_80563118);
        pt.qx = (pt.qx * temp_f30_3) - (pt.qy * temp_f3_4);
        pt.qy = (oldX * temp_f3_4) + (pt.qy * temp_f30_3);
        updateDrawListActiveFlag(-1, 1, pt.qx, lbl_805630CC, pt.qy, lbl_80563110, lbl_80563110);
        DrawList_endMeshPass();
    }
    DrawList_RestoreNormalMode();
}
#pragma pop
extern s32 beginDrawListPass(s32, ...);
extern void updateDrawListActiveFlag(s32, s32, f32, f32, f32, f32, f32);
extern void DrawList_endMeshPass(void);
extern double getGroundHeightAndNormal(s32, f32, f32);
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
#pragma push
#pragma scheduling 603
#pragma processor 750
void fn_80203380(void *argp) {
    f32 *arg0 = (f32 *)argp;
    u32 heights[4];
    f32 pos[3];
    f32 vec1[3];
    f32 vec2[3];
    f32 p[2];
    u32 *data;
    f32 *height;
    s32 angle;
    u32 row;
    s32 count;
    u32 first, second, third, fourth;

    DrawList_ResetAndBeginMode2(-1);
    data = lbl_802F9D58;
    first = *data++;
    second = data[0];
    third = data[1];
    fourth = data[2];
    heights[0] = first;
    heights[1] = second;
    heights[2] = third;
    heights[3] = fourth;
    ((s32 (*)(s32, u32, u32, u32))beginDrawListPass)(0xA0, third, second, first);

    height = (f32 *)heights;

    for (row = 0; row < 4; row++, height++) {
        f32 h = *height;
        for (count = 0, angle = 0; count < 0x14; count++, angle += 2) {
            f32 c, theta, s, x, z, y, mag, scale;
            f32 r0, r1, r2;
            float temp;

            temp = (3.1415927f * (f32)angle) / 20.0f;
            theta = temp;
            p[0] = 0.0f;
            p[1] = h;
            c = (f32)cos((double)theta);
            s = (f32)sin((double)theta);
            z = ((p[0] * s) + (p[1] * c)) + arg0[11];
            x = ((p[0] * c) - (p[1] * s)) + arg0[9];
            p[1] = z;
            p[0] = x;
            pos[1] = getGroundHeightAndNormal(0, p[0], z);
            pos[0] = p[0];
            pos[2] = z;

            vec1[0] = pos[0] - arg0[9];
            vec1[1] = pos[1] - arg0[10];
            vec1[2] = pos[2] - arg0[11];
            {
                f32 m10 = arg0[1], m00 = arg0[0], m11 = arg0[4], m01 = arg0[3];
                f32 m12 = arg0[7], m02 = arg0[6], m20 = arg0[2], m21 = arg0[5], m22 = arg0[8];
                r0 = (vec1[2] * m20) + ((vec1[0] * m00) + (vec1[1] * m10));
                r1 = (vec1[2] * m21) + ((vec1[0] * m01) + (vec1[1] * m11));
                r2 = (vec1[2] * m22) + ((vec1[0] * m02) + (vec1[1] * m12));
            }
            vec1[0] = r0;
            vec1[1] = r1;
            vec1[2] = r2;
            mag = PSVECMag((const void *)vec1);
            if (0.01f > mag) {
                mag = 0.01f;
            }
            scale = 1.0f / mag;
            vec1[0] *= scale;
            vec1[1] *= scale;
            vec1[2] *= scale;
            updateDrawListActiveFlag((s32)0xFF000000, 1,
                (73.98844f * vec1[0]) / (1.0f + vec1[1]), lbl_805630CC,
                (73.98844f * vec1[2]) / (1.0f + vec1[1]), lbl_805630CC, lbl_805630CC);

            pos[1] = -200.0f;
            vec2[0] = pos[0] - arg0[9];
            vec2[1] = pos[1] - arg0[10];
            vec2[2] = pos[2] - arg0[11];
            {
                f32 m10 = arg0[1], m00 = arg0[0], m11 = arg0[4], m01 = arg0[3];
                f32 m12 = arg0[7], m02 = arg0[6], m20 = arg0[2], m21 = arg0[5], m22 = arg0[8];
                r0 = (vec2[2] * m20) + ((vec2[0] * m00) + (vec2[1] * m10));
                r1 = (vec2[2] * m21) + ((vec2[0] * m01) + (vec2[1] * m11));
                r2 = (vec2[2] * m22) + ((vec2[0] * m02) + (vec2[1] * m12));
            }
            vec2[0] = r0;
            vec2[1] = r1;
            vec2[2] = r2;
            mag = PSVECMag((const void *)vec2);
            if (0.01f > mag) {
                mag = 0.01f;
            }
            scale = 1.0f / mag;
            vec2[0] *= scale;
            vec2[1] *= scale;
            vec2[2] *= scale;
            updateDrawListActiveFlag((s32)0xFF000000, 1,
                (73.98844f * vec2[0]) / (1.0f + vec2[1]), lbl_805630CC,
                (73.98844f * vec2[2]) / (1.0f + vec2[1]), lbl_805630CC, lbl_805630CC);
        }
    }
    DrawList_endMeshPass();
    DrawList_RestoreNormalMode();
}
#pragma push
#pragma opt_strength_reduction off
/* Draw one billboarded, textured quad per nearby map mesh: for each of the meshCount
 * entries in meshList (stride bytes apart) it builds a quad halfWidth wide and height
 * tall that faces the camera, turns each of the 4 corners into view space through the
 * camera matrix in sCurrentViewMatrix, projects it into S/T texture coordinates and hands
 * the finished vertex to updateDrawListActiveFlag. Meshes with no horizontal offset from
 * the camera (mag <= 0.1, i.e. straight above/below) are skipped. The first call also
 * sets the material and resets the draw list to mode 2. */
void drawMapMeshQuads(s32 material, u8* meshList, s32 stride, s32 meshCount, f32 halfWidth, f32 height) {
    struct { f32 n[2]; f32 d[3]; f32 v[3]; f32 p[3]; } quad;
    f32* view;
    s32 j;
    s32 topEdge, rightEdge;
    s32 i;
    register u8* mesh;
    f32 mag;
    f32 dx, dz, dy;
    f32 inv;
    f32 den;
    f32 a, b, c;

    if (material != sDrawListMaterial) {
        sDrawListMaterial = material;
        DrawList_RestoreNormalMode();
        DrawList_ResetAndBeginMode2(sDrawListMaterial);
        setRequestedBlendMode802D3ECC(sRequestedBlendMode);
    }
    if (((s32 (*)(s32))beginDrawListPass)(meshCount * 8) != 0) {
        view = (f32*)&sCurrentViewMatrix;
        for (i = 0; i < meshCount; i++) {
            mesh = meshList + i * stride;
            dx = ((f32*)mesh)[0] - view[9];
            dz = ((f32*)mesh)[2] - view[11];
            dy = ((f32*)mesh)[1] - view[10];
            quad.v[0] = dx;
            quad.v[1] = dy;
            quad.v[2] = dz;
            quad.n[0] = dz;
            quad.n[1] = -dx;
            mag = (f32)((double (*)(f32))mslSqrt)(quad.n[0] * quad.n[0] + quad.n[1] * quad.n[1]);
            if (mag > 0.1f) {
                inv = 1.0f / mag;
                quad.n[0] *= inv;
                quad.n[1] *= inv;
                for (j = 0; j < 4; j++) {
                    {
                        f32 p0 = ((f32*)mesh)[0];
                        f32 p1 = ((f32*)mesh)[1];
                        f32 p2 = ((f32*)mesh)[2];
                        quad.p[0] = p0;
                        quad.p[1] = p1;
                        quad.p[2] = p2;
                    }
                    rightEdge = j & 1;
                    if (rightEdge) {
                        quad.p[0] = quad.p[0] + quad.n[0] * halfWidth;
                        quad.p[2] = quad.p[2] + quad.n[1] * halfWidth;
                    } else {
                        quad.p[0] = quad.p[0] - quad.n[0] * halfWidth;
                        quad.p[2] = quad.p[2] - quad.n[1] * halfWidth;
                    }
                    topEdge = j & 2;
                    if (topEdge) {
                        quad.p[1] += height;
                    }
                    {
                        f32 t0, t1, t2;
                        a = quad.p[0] - view[9];
                        b = quad.p[1] - view[10];
                        t0 = a * view[0] + b * view[1];
                        t1 = a * view[3] + b * view[4];
                        t2 = a * view[6] + b * view[7];
                        quad.d[1] = t1 + (quad.p[2] - view[11]) * view[5];
                        quad.d[0] = t0 + (quad.p[2] - view[11]) * view[2];
                        quad.d[2] = t2 + (quad.p[2] - view[11]) * view[8];
                    }
                    mag = PSVECMag(quad.d);
                    if (0.01f > mag) {
                        mag = 0.01f;
                    }
                    inv = 1.0f / mag;
                    {
                        f32 d0 = quad.d[0] * inv;
                        f32 d1 = quad.d[1] * inv;
                        f32 d2 = quad.d[2] * inv;
                        f32 u0, u2, v4;
                        quad.d[0] = d0;
                        den = 1.0f + d1;
                        quad.d[2] = d2;
                        u0 = (73.98844f * d0) / den;
                        quad.d[1] = d1;
                        u2 = (73.98844f * d2) / den;
                        v4 = topEdge != 0 ? 1.0f : 0.0f;
                        updateDrawListActiveFlag(0xFF404040, j >= 2, u0, 0.0f, u2,
                                    v4, rightEdge != 0 ? 1.0f : 0.0f);
                    }
                }
            }
        }
        DrawList_endMeshPass();
    }
}
#pragma push
#pragma scheduling reset
#pragma processor reset
/* Draw the map meshes around the camera as a draw-list pass of their own: force the
 * default material (-1) and reset the draw list to mode 2, install viewMatrix as the
 * matrix drawMapMeshQuads projects through (sCurrentViewMatrix), walk the 3x3 grid of
 * map cells around the camera's world position (stored at camera + 0x24) handing each
 * mesh to drawMapMeshQuads, then restore the normal draw mode. */
void drawNearbyMapMeshQuads(s32 camera, const ViewMatrix *viewMatrix) {
    sDrawListMaterial = -1;
    DrawList_ResetAndBeginMode2(-1);
    sCurrentViewMatrix = *viewMatrix;
    queryNearbyMapMeshes((void *)(camera + 0x24), (float (*)(int, int, int, short, float, float, float))drawMapMeshQuads);
    DrawList_RestoreNormalMode();
}
#pragma pop
/* Shadow-map overlay pass: when the shadow/SWL map scene is the current mode, turn on
 * destination alpha and draw the nearby map meshes from a view matrix whose position is
 * the effect position (*srcPos, passed also as the camera object) lifted by the constant
 * in lbl_80563130, then hand that view matrix to fn_80203380 and clear the alpha setting. */
void drawShadowMapOverlayMeshes(const void* arg0, s32 arg1, unk_80203A88_dest* arg2) {
    f32 viewY;
    f32 srcZ;
    f32 srcY;
    f32 srcX;

    if (isNotShadowMapMode() == 0) {
        gxSetAlphaUpdateEnable(1);
        gxEnableDstAlpha(0x5A);
        srcY = ((f32*)arg0)[1];
        viewY = srcY + lbl_80563130;
        srcX = ((f32*)arg0)[0];
        srcZ = ((f32*)arg0)[2];
        arg2->x = srcX;
        arg2->z = srcZ;
        arg2->y = viewY;
        drawNearbyMapMeshQuads(arg1, (ViewMatrix*)arg2);
        fn_80203380(arg2);
        gxEnableDstAlpha(0);
    }
}
#pragma push
#pragma scheduling 750
#pragma processor 750
/* Render the shadow/SWL map for the current scene: bind its render target, install the
 * 256x256 ortho viewport and projection, draw the map scenery into it (drawShadowMapEnvViewAndArrows) and,
 * when arg2 is set and the shadow-map mode is current, the nearby-map-mesh overlay
 * (drawShadowMapOverlayMeshes) on top, then drop the view texture and toggle sShadowMapReady. Does
 * nothing until loadShadowMapTextures has created the render target. */
void renderShadowMapFrame(s32 arg0, s32 arg1, s32 arg2)
{
  u8 scratch[0x60];
  Texture_BindRenderTarget(sShadowMapTexture);
  if (sShadowMapReady == 0)
    return;
  {
    selectViewTexture(sShadowMapTexture, 0);
    ((f32 *) (scratch + 0x30))[9] = lbl_805630CC;
    ((f32 *) (scratch + 0x30))[10] = lbl_80563134;
    ((f32 *) (scratch + 0x30))[11] = lbl_805630CC;
    ((f32 *) (scratch + 0x30))[0] = lbl_805630D4;
    ((f32 *) (scratch + 0x30))[1] = lbl_805630CC;
    ((f32 *) (scratch + 0x30))[2] = lbl_805630CC;
    ((f32 *) (scratch + 0x30))[3] = lbl_805630CC;
    ((f32 *) (scratch + 0x30))[4] = lbl_805630CC;
    ((f32 *) (scratch + 0x30))[5] = lbl_805630D4;
    ((f32 *) (scratch + 0x30))[6] = lbl_805630CC;
    ((f32 *) (scratch + 0x30))[7] = lbl_805630F4;
    ((f32 *) (scratch + 0x30))[8] = lbl_805630CC;
    DrawList_loadMatrix((f32 *) (scratch + 0x30), lbl_805630D4, lbl_80563134, lbl_805630CC);
    DrawList_setViewport(0, 0, 0x100, 0x100);
    setCameraProjection(lbl_805630D4, lbl_80563138, lbl_8056313C);
    setSavedFadeColor(0xFF00FF00);
    HomeMenu_applySavedFade(-1);
    drawShadowMapEnvViewAndArrows((void *) arg1, (void *) arg0, (s32 *) scratch);
    if ((isNotShadowMapMode() == 0) && (arg2 != 0))
    {
      drawShadowMapOverlayMeshes((void *) arg1, arg0, (unk_80203A88_dest *) scratch);
    }
    selectViewTexture(-1, 0);
    sShadowMapReady = (short) (sShadowMapReady == 0);
  }
}
#pragma pop
extern s32 isResourceRegistered(char *);
extern void boundedSprintf(char *, s32, const char *, ...);
extern s32 RegisterTextureByName(const char *, s32);
extern s32 setTextureSlotName(s32, const char *);
extern s32 TextureSlot_setModes(s32, s32, s32);
extern s32 createRenderTargetTexture(s32, s32, s32, s32);
extern const char lbl_8033BA88[];
extern u8 sShadowMapReady;
#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
/* Load the shadow-map scene's textures: register the env map (cenvmap/shwenv by mode), ambmap and imap, add every registered imap%d.tex to the numbered list, then create the 0x100 shadow-map render target and mark the set ready. */ void loadShadowMapTextures(int mode)
{
  char name[0x20];
  const char *envName = "cenvmap.tex";
  const char *texName;
  s32 i;
  s32 count;
  lbl_8048897C_entry *entries;
  s32 resource;
  sShadowMapModeState = mode;
  sTexturesLoaded = 1;
  texName = envName;
  if (mode == 1)
  {
    texName = "shwenv.tex";
  }
  sEnvMapSlot = RegisterTextureByName(texName, 0);
  sEnvMapTexture = RegisterTextureByName("ambmap.tex", 0);
  sImapSlot = RegisterTextureByName("imap.tex", 0);
  for (i = 0; i < 0x5A; i++)
  {
    boundedSprintf(name, 0x20, "imap%d.tex", i);
    if (isResourceRegistered(name) != 0)
    {
      resource = RegisterTextureByName(name, 0);
      count = gNumberedTextureList.count;
      entries = gNumberedTextureList.ptr;
      gNumberedTextureList.count = count + 1;
      entries[count].w0 = resource;
      entries[count].w1 = i;
    }
  }

  resource = createRenderTargetTexture(0x100, 0x100, 0, 1);
  sShadowMapTexture = resource;
  setTextureSlotName(resource, envName);
  setTextureSlotName(sEnvMapSlot, "bad*name.tex");
  TextureSlot_setModes(sShadowMapTexture, 6, 0x50);
  isNotShadowMapMode();
  sShadowMapReady = 1;
}
#pragma pop
/* Release a resource handle slot if it is valid and mark it as unused (-2). */
/* If the texture ref slot *textureRefSlot holds a loaded texture, release it via releaseTextureRef and reset it to unused (-2). */ void releaseTextureHandle(s32* textureRefSlot) {
    s32 textureRefId;

    textureRefId = *textureRefSlot;
    if (textureRefId != -2) {
        releaseTextureRef(textureRefId);
        *textureRefSlot = -2;
    }
}
#pragma dont_inline off

#pragma scheduling invalid_target
/* Free all cached texture resources: the shadow-map render target, the three registered texture slots, the draw/bump-map state, and every entry in the numbered-texture list. */ void releaseCachedResources(void) {
    /* Release global texture/resource handles, reset cached resources, and clear all entries in the global resource list. */
    struct lbl_8048897C_t *resourceListUnused;
    struct lbl_8048897C_t *numberedTextures;
    s32 byteOffset;
    s32 index;
    s32 shadowMapSlot;

    shadowMapSlot = sShadowMapTexture;
    *(volatile u8 *)&sTexturesLoaded = 0;
    if (shadowMapSlot != -2) {
        freeTextureSlot();
        sShadowMapTexture = -2;
    }
    releaseTextureHandle(&sEnvMapSlot);
    releaseTextureHandle(&sEnvMapTexture);
    releaseTextureHandle(&sImapSlot);
    ((void (*)(void *))gxSetDrawState)(0);
    gxSetBumpMapGfxState(0);
    resourceListUnused = (struct lbl_8048897C_t *)((s32)&gNumberedTextureList - 0x8000);
    numberedTextures = (struct lbl_8048897C_t *)((s32)resourceListUnused + 0x8000);
    index = 0;
    byteOffset = 0;
    while (index < numberedTextures->count) {
        releaseTextureHandle((s32 *)((u8 *)gNumberedTextureList.ptr + byteOffset));
        byteOffset += 8;
        index += 1;
    }
    numberedTextures->count = 0;
}
extern void gxSetDrawState(void*);
/* Set up the screen for a UI car preview: draw the shadow/SWL-map overlay, bind the environment texture into GX, then restore the normal draw mode. Caller arguments are ignored. */ void setupCarPreviewScreen(void) {
    /* Set up the screen before drawing a UI car preview: draw the shadow/SWL map
     * for this view, bind its environment texture into GX, then restore the
     * normal draw mode. Arguments the callers pass are intentionally ignored. */
    #define DrawShadowMap   renderShadowMapFrame   /* renders the shadow/SWL-map overlay; uses the caller's live registers */
    #define GetTexSlotField getTextureSlotTexObj   /* reads field +0x28 of the texture-slot record at the given index */
    #define LoadEnvTexture  setEnvMapTexture   /* loads the environment texture object into GX */
    #define SetDrawMode     gxSetDrawState   /* stores the current draw mode (0 = normal) */
    #define ShadowMapSlot   sShadowMapTexture  /* texture-slot index of the shadow/SWL map */
    #define EnvMapSlot      sEnvMapTexture  /* texture-slot index of the environment map */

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
/* Empty no-op hook called during the scene draw sequence in drawPlayerScene. */ void noopSceneDrawHook(void) {

}

/* When scene state (sShadowMapModeState) equals 2 -- isNotShadowMapMode is false for that value
 * -- resolve the shadow/SWL map's texture-slot record via Texture_BindShadowMap.
 * sShadowMapTexture is that map's texture-slot index. */
/* In the shadow-map scene state, bind the shadow/SWL map's render-target texture slot. */ void bindShadowMapTexture(void) {
    if (isNotShadowMapMode() == 0) {
        Texture_BindShadowMap(sShadowMapTexture);
    }
}

/* Draw the shadow/SWL map passes when sShadowMapEnabled is set; nothing happens otherwise. */ void drawShadowMapIfEnabled(void) {
    /* If the shadow-map enable flag is set, run the shadow/SWL map work for the current map slot. */
    if (sShadowMapEnabled == 0) {
        return;
    }
    drawShadowMapPasses(sShadowMapTexture);
}

/* Empty hook closing the scene draw group, right after the shadow/SWL-map pass
 * drawShadowMapIfEnabled: the shipped game leaves it a bare `blr`. */
/* Empty hook closing the scene draw group after drawShadowMapIfEnabled. */ void endSceneDrawGroupHook(void) {

}

