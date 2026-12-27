#include <revolution/MTX/mtxtypes.h>
#include "types.h"
extern f32 lbl_805639DC, lbl_805639E4, lbl_805639E0;
extern f32 s_floatEpsilon[];
extern f32 mslSqrt(f32);
extern f32 PSVECDotProduct(void *, void *);
typedef struct { f32 x, y, z, w; } Vec4_80252;
extern f32 lbl_805639C8, lbl_805639D0, lbl_805639D4, lbl_805639D8;
extern f32 randFloatInRange(s32, f32, f32);
extern f64 cos();
extern f64 sin(f64);
extern void PSVECCrossProduct(void *, void *, void *);
extern f32 getGroundHeightAndNormal(void *, f32, f32);
extern s8 gUiCamerasDirty;
extern u8 gUiCameraTable[];
extern f32 lbl_8055F30C, lbl_805639CC, lbl_805639E0, lbl_805639F8, lbl_805639E8;
extern u8 lbl_8055F310;
extern const char lbl_803447A8[];
void initVehicleSlot(void);
void initVehicleParamsDefaults(void *);
void initVehicleMassRecords(s32, void *);
void initUiCameraSlot(s32);
void fn_802526E0(void *);
void fn_801BE400(s32, void *, f32);
void runVehicleSimStep(void);
void Abend_Log(const char *, const char *);

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern s32 batchVertexCount, batchIndexCount, gNextUiCameraSlot;
void destroyVehiclePools(void);
#pragma push
#pragma processor 750
void fn_802526E0(void *arg0) {
    volatile f32 spC;
    volatile f32 sp8;
    volatile f32 *out = (volatile f32 *)arg0;
    f32 a = 0.0f, b = 6.2831854820251465f;
    f32 x, c, angle, s, c0, y, c325, rx, ry, py, px, pz, h, z0, oy, oz;
    f64 nx;
    angle = randFloatInRange(0, a, b);
    x = lbl_805639D4;
    sp8 = x;
    spC = lbl_805639CC;
    c = (f32)cos();
    s = (f32)sin(angle);
    c0 = lbl_805639CC;
    y = spC;
    c325 = lbl_805639C8;
    out[10] = c0;
    rx = ((f32)(f64)x * c);
    rx -= (y * s);
    ry = (x * s) + (y * c);
    py = c0 * c325;
    px = rx * c325;
    out[9] = rx;
    sp8 = x;
    sp8 = rx;
    pz = ry * c325;
    out[11] = ry;
    spC = ry;
    out[9] = px;
    out[10] = py;
    out[11] = pz;
    h = lbl_805639D8 + getGroundHeightAndNormal(0, px, pz);
    nx = -spC;
    z0 = lbl_805639CC;
    oy = sp8;
    oz = spC;
    out[10] = h;
    out[0] = sp8;
    out[1] = z0;
    out[2] = oz;
    sp8 = nx;
    spC = oy;
    out[6] = (f32)nx;
    out[7] = z0;
    out[8] = oy;
    PSVECCrossProduct((void *)(out + 6), (void *)out, (void *)(out + 3));
}

#pragma push
#pragma processor 750
void fn_8025280C(void *arg0, f32 amount) {
    Vec position, lateral, velocity, forward, up, right, normal;
    Quaternion temp, lateralTemp, result;
    Vec dummy1, dummy2;
    Vec2 direction, unit, perpendicular, forward2d;
    f32 scale, height, a, b, a3, b3;
    f32 len;
    f32 *self = arg0;
    f32 temp2;
    f32 temp3;
    temp2 = self[2];
    position.y = self[1];
    position.x = self[0];
    position.z = temp2;
    direction.x = position.x;
    direction.y = position.z;
    if (direction.x * direction.x + direction.y * direction.y < 1.0f) {
        direction.x = 1.0f;
        direction.y = 0.0f;
    }
    {
        f32 dy = direction.y;
        f32 dx = direction.x;
        len = (f32)((f64 (*)(f64))mslSqrt)(dx * dx + dy * dy);
    }
    if (!((f32)__fabs(len) <= s_floatEpsilon[0])) {
        scale = 325.0f / len;
        direction.x *= scale;
        direction.y *= scale;
    }
    position.x = direction.x;
    position.z = direction.y;
    temp.x = position.x;
    temp.y = position.y;
    temp.z = position.z;
    self[0] = temp.x;
    self[1] = temp.y;
    self[2] = temp.z;
    self[3] = temp.w;
    unit.x = direction.x;
    unit.y = direction.y;
    len = (f32)((f64 (*)(f64))mslSqrt)(unit.x * unit.x + unit.y * unit.y);
    temp3 = len;
    scale = 1.0f / temp3;
    unit.x *= scale;
    unit.y *= scale;
    *(f64 *)&perpendicular = *(f64 *)&unit;
    {
        f32 tmp = perpendicular.x;
        perpendicular.x = -perpendicular.y;
        perpendicular.y = tmp;
    }
    len = (f32)((f64 (*)(f64))mslSqrt)(perpendicular.x * perpendicular.x + perpendicular.y * perpendicular.y);
    if (!((f32)__fabs(len) <= s_floatEpsilon[0])) {
        scale = amount / len;
        perpendicular.x *= scale;
        perpendicular.y *= scale;
    }
    lateral.y = self[21];
    lateral.x = perpendicular.x;
    lateral.z = perpendicular.y;
    lateralTemp.x = lateral.x;
    lateralTemp.y = lateral.y;
    lateralTemp.z = lateral.z;
    self[20] = lateralTemp.x;
    self[21] = lateralTemp.y;
    self[22] = lateralTemp.z;
    self[23] = lateralTemp.w;
    {
        f32 fz = self[14], fy = self[13], fx = self[12];
        forward.x = fx;
        forward.y = fy;
        forward.z = fz;
    }
    {
        f32 vz = self[26], vy = self[25], vx = self[24];
        velocity.x = vx;
        velocity.y = vy;
        velocity.z = vz;
    }
    {
        f32 uz = self[10], uy = self[9], ux = self[8];
        up.x = ux;
        dummy2.y = uy;
        dummy1.z = uz;
    }
    {
        f32 rx = self[4], ry = self[5], rz = self[6];
        right.x = rx;
        right.y = ry;
        right.z = rz;
    }
    forward2d.x = forward.x;
    forward2d.y = forward.z;
    velocity.y = -2.5f * (forward2d.x * unit.x + forward2d.y * unit.y);
    height = position.y - getGroundHeightAndNormal(&normal, position.x, position.z);
    height = 0.0f > height ? 0.0f : height;
    if (height > 1.5f) {
        a = PSVECDotProduct(&normal, &forward);
        b = -PSVECDotProduct(&normal, &right);
        a3 = a * a * a;
        velocity.x += right.x * a3;
        velocity.y += right.y * a3;
        velocity.z += right.z * a3;
        b3 = b * b * b;
        velocity.x += forward.x * b3;
        velocity.y += forward.y * b3;
        velocity.z += forward.z * b3;
        velocity.x *= 0.98f;
        velocity.y *= 0.98f;
        velocity.z *= 0.98f;
    }
    result.x = velocity.x;
    result.y = velocity.y;
    result.z = velocity.z;
    self[24] = result.x;
    self[25] = result.y;
    self[26] = result.z;
    self[27] = result.w;
}
#pragma pop

#pragma pop
/* Initialize a UI camera slot: build the default orientation basis (fn_802526E0) and apply it via fn_801BE400 at 30.0 scale (lbl_805639E8). */ void initUiCameraSlot(s32 slotIndex) {
    u8 basis[0x28];
    /* Builds a camera slot's orientation basis and initializes its render
     * state: fills a 3x4 transform with fn_802526E0, then passes it and the
     * 30.0 scale (lbl_805639E8) to fn_801BE400 for the given slot. */
    fn_802526E0(basis);
    fn_801BE400(slotIndex, basis, lbl_805639E8);
}

/* Reset the camera system: release the camera state pools and rewind the next
 * camera slot index to zero. */
void shutdownUiCameras(void) {
    /* Tear down the UI cameras: release the camera state pools and rewind the
     * next camera slot index to zero. */
    destroyVehiclePools();
    gNextUiCameraSlot = 0;
}

#pragma scheduling invalid_target
#pragma dont_inline on
/* Allocate the next UI camera view slot, build its default view state and
 * orientation basis, zero its 0x78-byte record in the camera table and mark it
 * active. */
void createUiCameraView(void) {
    u8 scratch[0x138];
    s32 slotIndex = gNextUiCameraSlot;
    gNextUiCameraSlot = slotIndex + 1;
    initVehicleSlot();
    initVehicleParamsDefaults(scratch);
    initVehicleMassRecords(slotIndex, scratch);
    memset(gUiCameraTable + slotIndex * 0x78, 0, 0x78);
    initUiCameraSlot(slotIndex);
    gUiCameraTable[slotIndex * 0x78 + 0x30] = 1;
}
#pragma scheduling on
#pragma dont_inline reset

/* Release the most recently allocated UI camera slot: flag the camera state dirty and rewind the next-slot index by one. */
void releaseLastUiCameraSlot(void) {
    gUiCamerasDirty = 1;
    gNextUiCameraSlot -= 1;
}

extern void getVehicleRecordArrays(int *, int *, int *, int *, int *);
extern void carPostUpdate(void);
extern void noopVehicleSimStepHook(void);
extern void fn_8025280C(void *, float);
extern double fmodThunk(float, double);
extern unsigned char lbl_8055F300;
extern double lbl_805639F0;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void runVehicleSimStep(void)
{
  struct F1 { float v; };
  int a;
  int b;
  int c;
  int d;
  int count;
  struct F1 pw2;
  struct F1 cw2;
  struct F1 pw1;
  struct F1 cw1;
  float prev[4];
  float w[3];
  Vec4_80252 previous;
  Vec4_80252 current;
  float tmp[4];
  float p3[3];
  float c3[3];
  int i;
  float phase;

  getVehicleRecordArrays(&a, &b, &c, &d, &count);
  for (i = 0; i < count; i++)
  {
    fn_8025280C((void *) (a + (i * 0xb0)), *((float *) ((&lbl_8055F300) + 4)));
  }

  carPostUpdate();
  phase = lbl_805639D0;
  for (i = 0; i < count; i++)
  {
    struct Cam78 { float f[30]; };
    float *out = ((struct Cam78 *) gUiCameraTable)[i].f;
    float *src = (float *) (a + (i * 0xb0));
    float *angles = (float *) (b + (i * 0x1f0));
    Vec4_80252 *wheel = (Vec4_80252 *) (c + (i * 0x190));
    int j;
    {
      float x, y, z;
      z = src[2]; y = src[1]; x = src[0];
      out[9] = x; out[10] = y; out[11] = z;
    }
    {
      float x, y, z;
      z = src[6]; y = src[5]; x = src[4];
      out[0] = x; out[1] = y; out[2] = z;
    }
    {
      float x, y, z;
      z = src[10]; y = src[9]; x = src[8];
      out[3] = x; out[4] = y; out[5] = z;
    }
    {
      float x, y, z;
      z = src[14]; y = src[13]; x = src[12];
      out[6] = x; out[7] = y; out[8] = z;
    }
    {
      float x, y, z;
      z = src[22]; y = src[21]; x = src[20];
      out[24] = x; out[25] = y; out[26] = z;
    }
    {
      float x, y, z;
      z = src[26]; y = src[25]; x = src[24];
      out[27] = x; out[28] = y; out[29] = z;
    }
    previous = *((Vec4_80252 *) angles);
    current = *((Vec4_80252 *) (angles + 4));
    cw1.v = current.w;
    cw2 = cw1;
    pw1.v = previous.w;
    pw2 = pw1;
    p3[0] = previous.x; p3[1] = previous.y; p3[2] = previous.z;
    prev[0] = p3[0]; prev[1] = p3[1]; prev[2] = p3[2]; prev[3] = pw2.v;
    c3[0] = current.x; c3[1] = current.y; c3[2] = current.z;
    out[20] = c3[0]; out[21] = c3[1]; out[22] = c3[2]; out[23] = cw2.v;
    for (j = 0; j < 4; j++)
    {
      float wx, wy, wz;
      out[20 + j] = (float) fmodThunk(phase + out[20 + j], lbl_805639F0);
      wz = wheel[j].z; wy = wheel[j].y; wx = wheel[j].x;
      w[0] = wx; w[1] = wy; w[2] = wz;
      out[16 + j] = w[1] + prev[j];
    }

    {
      float tx, ty, tz, tw;
      tw = out[23]; tz = out[22]; ty = out[21]; tx = out[20];
      tmp[0] = tx; tmp[1] = ty; tmp[2] = tz; tmp[3] = tw;
      angles[4] = tmp[0]; angles[5] = tmp[1]; angles[6] = tmp[2]; angles[7] = tmp[3];
    }
    ((u8 *) out)[0x30] = 1;
  }

  noopVehicleSimStepHook();
}
#pragma pop

extern s8 gUiCamerasDirty;
extern void initVehicleSlot(void);
extern void initVehicleParamsDefaults(void *);
extern void initVehicleMassRecords(s32, void *);
extern void initUiCameraSlot(s32);

extern u8 gUiCameraTable[];
extern void fn_802526E0(void *);
extern void fn_801BE400(s32, void *, f32);
extern f32 lbl_805639E8;
extern f32 lbl_8055F30C, lbl_805639CC, lbl_805639E0, lbl_805639F8;
extern u8 lbl_8055F310;
extern void runVehicleSimStep(void);
extern void Abend_Log(const char *, const char *);
extern const char lbl_803447A8[];
extern const char lbl_8055C120;
/* Fixed-timestep vehicle simulation state, run by stepVehicleSimulation. */
#define gSimTimeOwed      lbl_8055F30C /* banked simulation time still to run, in seconds */
#define gSimTimeoutWarned lbl_8055F310 /* the loop-timeout warning has been logged */
#define kSimStep          0.0192f      /* one simulation step, in seconds */
#define kSimTimeScale     1.5f         /* simulation time banked per unit of frame time */
#define kSimMaxSteps      10           /* steps in one call before the backlog is dropped */
#define kLogFormat        lbl_8055C120 /* "%s": the shared log-line format */
#define kSimTimeoutMsg    lbl_803447A8 /* "minworld: loop timeout!" */
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Run the vehicle simulation in fixed steps.  The frame time, scaled by
 * kSimTimeScale, is banked in gSimTimeOwed and one step (runVehicleSimStep, which
 * advances every vehicle and refreshes the camera table from it) is run for
 * every kSimStep still owed.  Should that come to more than kSimMaxSteps, the
 * game is running too slowly to keep up: the "minworld: loop timeout!" warning
 * is logged once and the backlog is dropped instead of spiralling further
 * behind.  Called from the minworld update with the frame delta (or a fixed
 * 0.02 s while a replay-style mode is active). */
void stepVehicleSimulation(f32 frameDelta) {
    f32 threshold = 0.0f;
    f32 step = kSimStep;
    s32 steps = 0;
    gSimTimeOwed += kSimTimeScale * frameDelta;
    while (gSimTimeOwed > threshold) {
        runVehicleSimStep();
        steps++;
        gSimTimeOwed -= step;
        if (steps > kSimMaxSteps) {
            if (!gSimTimeoutWarned) {
                gSimTimeoutWarned = 1;
                ((void (*)(const char *, const char *, ...))Abend_Log)((const char *)&kLogFormat, kSimTimeoutMsg);
            }
            gSimTimeOwed = 0.0f;
            break;
        }
    }
}
#pragma pop
/* Copy one 0x78-byte camera view record from the UI camera table (gUiCameraTable,
   indexed by camera id) into `view`.  The copy is word by word; some words are read
   and written through a volatile view. */
void getUiCameraView(s32 cameraIndex, void *view) {
    u8 *src = gUiCameraTable + cameraIndex * 0x78;
    u8 *dst = view;
    u32 word1, word0;
    word0 = *(u32 *)(src + 0); word1 = *(u32 *)(src + 4); *(u32 *)(dst + 0) = word0; *(u32 *)(dst + 4) = word1;
    word1 = *(u32 *)(src + 8); word0 = *(u32 *)(src + 12); *(u32 *)(dst + 8) = word1; *(u32 *)(dst + 12) = word0;
    word1 = *(u32 *)(src + 16); word0 = *(u32 *)(src + 20); *(u32 *)(dst + 16) = word1; *(u32 *)(dst + 20) = word0;
    word1 = *(u32 *)(src + 24); word0 = *(u32 *)(src + 28); *(u32 *)(dst + 24) = word1; *(u32 *)(dst + 28) = word0;
    word1 = *(u32 *)(src + 32); word0 = *(u32 *)(src + 36); *(u32 *)(dst + 32) = word1; *(u32 *)(dst + 36) = word0;
    word1 = *(u32 *)(src + 40); word0 = *(u32 *)(src + 44); *(u32 *)(dst + 40) = word1; *(u32 *)(dst + 44) = word0;
    dst[48] = src[48];
    word1 = *(u32 *)(src + 52); word0 = *(u32 *)(src + 56); *(u32 *)(dst + 52) = word1; *(u32 *)(dst + 56) = word0;
    *(u32 *)(dst + 60) = *(u32 *)(src + 60);
    {
        volatile u32 *vsrc = (volatile u32 *)(src + 64);
        volatile u32 *vdst = (volatile u32 *)(dst + 64);
        word1 = vsrc[0]; word0 = vsrc[1]; vdst[0] = word1; vdst[1] = word0;
    }
    word1 = *(u32 *)(src + 72); word0 = *(u32 *)(src + 76); *(u32 *)(dst + 72) = word1; *(u32 *)(dst + 76) = word0;
    word1 = *(u32 *)(src + 80); word0 = *(u32 *)(src + 84); *(u32 *)(dst + 80) = word1; *(u32 *)(dst + 84) = word0;
    word1 = *(u32 *)(src + 88); word0 = *(u32 *)(src + 92); *(u32 *)(dst + 88) = word1; *(u32 *)(dst + 92) = word0;
    {
        volatile u32 *vsrc = (volatile u32 *)(src + 96);
        volatile u32 *vdst = (volatile u32 *)(dst + 96);
        word1 = vsrc[0]; word0 = vsrc[1]; vdst[0] = word1; vdst[1] = word0;
    }
    *(u32 *)(dst + 104) = *(u32 *)(src + 104);
    {
        volatile u32 *vsrc = (volatile u32 *)(src + 108);
        volatile u32 *vdst = (volatile u32 *)(dst + 108);
        word1 = vsrc[0]; word0 = vsrc[1]; vdst[0] = word1; vdst[1] = word0;
    }
    *(u32 *)(dst + 116) = *(u32 *)(src + 116);
}

extern f32 lbl_805639FC;
typedef struct {
    f32 m[12];
} CamBasis80253104;
typedef struct {
    CamBasis80253104 basis;
    u8 flag30;
    u8 pad31[3];
    Vec pos;
    u8 rest[0x38];
} CamEntry80253104;
#pragma scheduling on
#pragma inline_depth(0)
#pragma scheduling 603
void fn_80253104(s32 arg0, void *arg1) {
    f32 z, y, x;
    CamEntry80253104 *cam;
    CamBasis80253104 basis;
    x = *(f32 *)((u8 *)arg1 + 0x12C);
    y = *(f32 *)((u8 *)arg1 + 0x130);
    z = *(f32 *)((u8 *)arg1 + 0x134);
    ((CamEntry80253104 *)gUiCameraTable)[arg0].pos.x = x;
    ((CamEntry80253104 *)gUiCameraTable)[arg0].pos.y = y;
    ((CamEntry80253104 *)gUiCameraTable)[arg0].pos.z = z;
    cam = (CamEntry80253104 *)gUiCameraTable;
    initVehicleMassRecords(arg0, arg1);
    if (cam[arg0].flag30 == 0) {
        initUiCameraSlot(arg0);
    } else {
        basis = cam[arg0].basis;
        basis.m[10] = lbl_805639FC + getGroundHeightAndNormal(0, basis.m[9], basis.m[11]);
        fn_801BE400(arg0, &basis, lbl_805639E8);
    }
}
extern s8 gUiCamerasDirty;
extern u8 gUiCameraTable[];
extern f32 lbl_8055F30C, lbl_805639CC, lbl_805639E0, lbl_805639F8, lbl_805639E8;
extern u8 lbl_8055F310;
extern const char lbl_803447A8[];
void initVehicleSlot(void);
void initVehicleParamsDefaults(void *);
void initVehicleMassRecords(s32, void *);
void initUiCameraSlot(s32);
void fn_802526E0(void *);
void fn_801BE400(s32, void *, f32);
void runVehicleSimStep(void);
void Abend_Log(const char *, const char *);
