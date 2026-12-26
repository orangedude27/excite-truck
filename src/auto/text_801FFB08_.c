// Code of main that had no source file yet: decomp.wtf gave it this one.
typedef struct { float x, y, z; } V802009CC;
typedef struct { float m[9]; float p[3]; } M802009CC;
extern float lbl_80563058, lbl_8056305C, lbl_8056306C, lbl_80563070, lbl_80563068;
extern float PSVECMag(float *);
extern void PSVECCrossProduct(const float *, const float *, float *);
extern double sin(double), cos(double);
extern float dotProduct3(float, float, float, float, float, float);
extern int findMRJTItemValue();
extern int Abend_Log(const char *, ...);
extern int gDrivmodName;
extern char gDrivmodMessages[];
extern char gEmptyHelper[];
// split_file divides it into the game's real files (file_status shows its range).

extern int hasMRJTItem(int, void *);
extern void *operatorNew(int, void *);
extern void *memset(void *, int, unsigned long);
extern int createModelHandle(int, void *, int);
extern int createLinkedModelHandle(int, void *, int);
extern int mrModelCreateFromPath(void *, int, int);
extern int findMRBNGroup(void);
extern void getNodeWorldTranslation(float *, int);
extern char lbl_8055B3E0, lbl_8055B3E8, lbl_8055B3F0, lbl_8055B3F8, lbl_8055B400;
extern float lbl_80563050, lbl_80563054;
extern void computeNodeWorldTransform(float *, int);
extern void fn_801E5998(void *, void *, void *);
extern int createParticleSim();
extern void fn_801C1CBC();
extern char lbl_802F9C60[], lbl_802F9CC0[];
extern int Abend_Panic(const char *, ...);
extern double atan2Thunk(float, float);
extern char lbl_802F9BC0[], lbl_802F9C20[];
typedef struct { float x, y, z; } Vec74;
typedef struct { Vec74 v; float p0, p1; } VecPad74;
typedef struct { float f[12]; } Blk12_74;
typedef struct { int w[24]; } Blk24_74;
typedef struct { int *p[15]; } Ptr15_74;
static inline void xformv(float *v, float *m, float *out) {
    if (out == v) {
        float x = v[0], y = v[1], z = v[2];
        float tx = z * m[6] + (x * m[0] + y * m[3]);
        float ty = z * m[7] + (x * m[1] + y * m[4]);
        float tz = z * m[8] + (x * m[2] + y * m[5]);
        out[0] = tx;
        out[1] = ty;
        out[2] = tz;
    } else {
        out[0] = v[2] * m[6] + (v[0] * m[0] + v[1] * m[3]);
        out[1] = v[2] * m[7] + (v[0] * m[1] + v[1] * m[4]);
        out[2] = v[2] * m[8] + (v[0] * m[2] + v[1] * m[5]);
    }
}

#pragma scheduling invalid_target
/* Look up a drivmod helper entry and return a pointer to its data, or a fallback buffer on failure. */
#pragma push
#pragma dont_inline on
char *getDrivmodHelper(int drivmod, int helperName) {
    char *entry;
    if (findMRJTItemValue(drivmod, helperName, &entry) == 0) {
        Abend_Log(gDrivmodMessages, helperName, gDrivmodName);
        return gEmptyHelper;
    }
    return entry + 0x24;
}
#pragma scheduling on
#pragma pop
/* No-op stub: called during scene initialization but does nothing (a single `blr`). */
/* Empty no-op step called by beginWorldCommon. */ void noopWorldStartHook(void) {

}

/* No-op stub: called during scene setup but does nothing (a single `blr`). */
/* No-op teardown hook: called from endWorldCommon (between deactivateView and shutdownWheelMods); does nothing. */ void noopWorldEndTeardownHook(void) {

}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void *fn_801FFB74(int arg0, int arg1, int arg2)
{
  float *o;
  float *sp8;
  float out[452];
  float vE[3];
  float vD[3];
  int spC;
  float vA[3];
  float vB[3];
  float vC[3];
  float vF[3];
  float vG[3];
  float vH[3];
  float v94[3];
  float v7C[3];
  float sp10[3];
  struct 
  {
    float v[3];
    float pad[2];
  } bufA[7];
  int bufB[24];
  int *bufC_[15];
  int *tc;
  unsigned int i;
  volatile short h;
  float a;
  float b;
  float c;
  char *base = gDrivmodMessages;
  gDrivmodName = arg0;
  if (hasMRJTItem(arg1, &lbl_8055B3E0) == 0)
  {
    Abend_Log(base + 0x24, arg0);
    return 0;
  }
  o = operatorNew(0xD0, base + 0x40);
  memset(o, 0, 0xD0);
  *((char *) (((char *) o) + 4)) = 1;
  if (1)
  {
    ((int *) o)[7] = createModelHandle(arg1, &lbl_8055B3E8, -1);
    ((int *) o)[8] = createLinkedModelHandle(((int *) o)[7], &lbl_8055B3F0, -1);
    ((int *) o)[9] = createLinkedModelHandle(((int *) o)[7], &lbl_8055B3F8, -1);
    ((int *) o)[10] = createModelHandle(arg1, &lbl_8055B400, -1);
    ((int *) o)[2] = mrModelCreateFromPath(base + 0x4C, 0, 0);
    ((int *) o)[3] = findMRBNGroup();
    getNodeWorldTranslation(v94, ((int *) o)[8]);
    vE[0] = v94[0]; vE[1] = v94[1]; vE[2] = v94[2];
    getNodeWorldTranslation(v7C, ((int *) o)[9]);
  }
  vG[0] = v7C[0]; vG[1] = v7C[1]; vG[2] = v7C[2];
  spC = 0x20;
  fn_801E5998((void *) ((int *) o)[3], out, &spC);
  if (!(((((((((findMRJTItemValue(arg1, &lbl_8055B3E0, &sp8) & 0xFFFFFFFFu) & 0xFFFFFFFFu) & 0xFFFFFFFFu) & 0xFFFFFFFFu) & 0xFFFFFFFFu) & 0xFFFFFFFFu) & 0xFFFFFFFFu) & 0xFFFFFFFFu) & 0xFFFFFFFFu))
  {
    Abend_Panic(base + 0x5C, arg0);
  }
  o[4] = sp8[9]; o[5] = sp8[10]; o[6] = sp8[11];
  o[12] = atan2Thunk(sp8[5], sp8[4]);
  { __typeof__(o[4]) t0 = o[4], t1 = out[9]; o[4] = t0 - t1; }
  o[5] = o[5] - out[10];
  { __typeof__(o[6]) t0 = o[6], t1 = out[11]; o[6] = (0, t0 - t1); }
  a = o[4]; b = o[5]; c = o[6];
  vA[0] = out[107] + a;
  vA[1] = out[108] + ((double) b);
  vA[2] = out[109] + c;
  vB[0] = ((0, out[65])) + a; vB[1] = out[66] + b; vB[2] = out[67] + c;
  vC[0] = out[121] + a; vC[1] = out[122] + b; vC[2] = out[123] + c;
  vD[0] = out[79] + a; vD[1] = out[80] + b; vD[2] = out[81] + c;
  vE[0] = out[135]; vE[1] = out[136]; vE[2] = out[137];
  o[13] = 1.0f; o[14] = 0.0f; o[15] = 0.0f;
  o[16] = 0; o[17] = 1.0f; o[18] = 0.0f;
  o[19] = 0.0f; o[20] = 0.0f; o[21] = 1.0f;
  o[22] = 0.0f; o[23] = 0.0f;
  vF[0] = vE[0] + (0.5f * (vC[0] - vE[0]));
  vF[1] = vE[1] + (0.5f * (vC[1] - vE[1]));
  vF[2] = vE[2] + (0.5f * (vC[2] - vE[2]));
  vE[0] = vF[0]; vE[1] = vF[1]; vE[2] = vF[2];
  vG[0] = out[93] + (0.5f * (vD[0] - out[93]));
  vG[1] = out[94] + (0.5f * ((0, vD[1] - out[94])));
  vG[2] = out[95] + (((char) 0.5f) * (vD[2] - out[95]));
  vH[0] = (vB[0] * 0.5f) + (vA[0] * 0.5f);
  vH[1] = ((vA[1] * 0.5f) + (vB[1] * 0.5f)) + (-1.27f);
  vH[2] = (vA[2] * 0.5f) + (vB[2] * 0.5f);
  o[24] = 0.0f;
  xformv(o + 4, o + 13, sp10);
  o[22] += sp10[0];
  o[23] += sp10[1];
  o[24] += sp10[2];
  for (i = 0; i < 12; i++)
  {
    ((int *) o)[37 + i] = ((int *) o)[13 + i];
  }

  computeNodeWorldTransform(o + 25, ((int *) o)[7]);
  bufA[0].v[0] = vA[0]; bufA[0].v[1] = vA[1]; bufA[0].v[2] = vA[2];
  bufA[1].v[0] = vC[0]; bufA[1].v[1] = vC[1]; bufA[1].v[2] = (0, vC[2]);
  bufA[2].v[0] = vE[0]; bufA[2].v[1] = vE[1]; bufA[2].v[2] = vE[2];
  bufA[3].v[0] = vB[0]; bufA[3].v[1] = vB[1]; bufA[3].v[2] = vB[2];
  bufA[4].v[0] = vD[0]; bufA[4].v[1] = vD[1]; bufA[4].v[2] = vD[2];
  bufA[5].v[0] = vG[0]; bufA[5].v[1] = vG[1]; bufA[5].v[2] = vG[2];
  bufA[6].v[0] = vH[0]; bufA[6].v[1] = vH[1]; bufA[6].v[2] = vH[2];
  bufA[0].pad[0] = 1.0f; bufA[0].pad[1] = 1.0f;
  bufA[1].pad[0] = 1.0f; bufA[1].pad[1] = 1.0f;
  bufA[2].pad[0] = 1.0f; bufA[2].pad[1] = 1.0f;
  bufA[3].pad[0] = 1.0f; bufA[3].pad[1] = 1.0f;
  bufA[4].pad[0] = 1.0f; bufA[4].pad[1] = 1.0f;
  bufA[5].pad[0] = 1.0f; bufA[5].pad[1] = 1.0f;
  bufA[6].pad[0] = 1.0f; bufA[6].pad[1] = 1.0;
  i = 0;
  loop_goto_1:
  if ((i + 1) < (24 + 1))
  {
    bufB[i] = ((int *) lbl_802F9BC0)[i];
      i++;
      goto loop_goto_1;
  }

  tc = (int *) lbl_802F9C20;
  bufC_[0] = (int *) ((int *) lbl_802F9C20)[0];
  bufC_[1] = (int *) (o + 37);
  bufC_[2] = (int *) (tc[2] & 0xFFFFFFFFu);
  bufC_[3] = (int *) tc[3];
  bufC_[4] = (int *) (o + 25);
  bufC_[5] = (int *) v94;
  bufC_[6] = (int *) tc[6];
  bufC_[7] = (int *) (o + 37);
  bufC_[8] = (int *) tc[8];
  bufC_[9] = (int *) tc[9];
  bufC_[10] = (int *) (o + 25);
  bufC_[11] = (int *) v7C;
  bufC_[12] = (int *) tc[12];
  bufC_[13] = (int *) (o + 13);
  bufC_[14] = (int *) tc[14];
  h = createParticleSim(7, 6, 5);
  fn_801C1CBC(h, 7, bufA, 6, bufB, 5, bufC_);
  ((int *) o)[0] = h;
  o[49] = 0.0f;
  o[51] = 0.0f;
  o[50] = 0.0f;
  return o;
}
#pragma pop
extern int hasMRJTItem(int, void *);
extern void *operatorNew(int, void *);
extern void *memset(void *, int, unsigned long);
extern int createModelHandle(int, void *, int);
extern int createLinkedModelHandle(int, void *, int);
extern int mrModelCreateFromPath(void *, int, int);
extern int findMRBNGroup(void);
extern void getNodeWorldTranslation(float *, int);
extern void *fn_801FFB74(int, int, int);
extern int Abend_Panic(const char *, ...);
extern double atan2Thunk(float, float);
extern char lbl_8055B408;
extern float lbl_80563060, lbl_80563064;
extern float lbl_80563050, lbl_80563060, lbl_80563054, lbl_80563064;
extern void computeNodeWorldTransform(float *, int);
extern void fn_801E5998(void *, void *, void *);
extern int createParticleSim();
extern void fn_801C1CBC();
extern char lbl_802F9C60[], lbl_802F9CC0[];
#pragma push
#pragma processor 750
void *fn_802002D4(int arg0, int arg1, int arg2) {
#pragma use_lmw_stmw off
    struct Vec3 { float x, y, z; };
    struct Mtx34 { int x[12]; };
    struct { int n; struct Vec3 r; struct Vec3 P; struct Vec3 Q; } sp8;
    struct Vec3 v60, v54, v48, v3C, v30;
    int *bufC_[15];
    struct Pair { int a, b; };
    struct Pair bufBPair[12];
    struct { struct Vec3 v; float pad[2]; } bufA[7];
    float out198[0x1c0];
    struct Pair *srcPair;
    float *o;
    char *p;
    char *base = gDrivmodMessages;
    int i;
    int h;

    gDrivmodName = arg0;
    if (hasMRJTItem(arg1, &lbl_8055B3E0)) return fn_801FFB74(arg0, arg1, arg2);
    if (!hasMRJTItem(arg1, &lbl_8055B408)) return 0;

    o = operatorNew(0xD0, (base + 0x40));
    memset(o, 0, 0xD0);
    ((int *)o)[7] = createModelHandle(arg1, &lbl_8055B3E8, -1);
    ((int *)o)[8] = createLinkedModelHandle(((int *)o)[7], &lbl_8055B3F0, -1);
    ((int *)o)[9] = createLinkedModelHandle(((int *)o)[7], &lbl_8055B3F8, -1);
    ((int *)o)[10] = createModelHandle(arg1, &lbl_8055B400, -1);
    ((int *)o)[2] = mrModelCreateFromPath(base + 0x4C, 0, 0);
    ((int *)o)[3] = findMRBNGroup();

    v60 = *(struct Vec3 *)getDrivmodHelper(arg1, (int)(base + 0x84));
    getNodeWorldTranslation((float *)&v54, ((int *)o)[8]);
    v48.x = v54.x / 2.0f + v60.x / 2.0f;
    v48.z = v54.z / 2.0f + v60.z / 2.0f;
    v48.y = v54.y / 2.0f + v60.y / 2.0f - 0.2032f;

    v3C = *(struct Vec3 *)getDrivmodHelper(arg1, (int)(base + 0x90));
    getNodeWorldTranslation((float *)&v30, ((int *)o)[9]);
    sp8.Q.x = v30.x / 2.0f + v3C.x / 2.0f;
    sp8.Q.z = v30.z / 2.0f + v3C.z / 2.0f;
    sp8.Q.y = v30.y / 2.0f + v3C.y / 2.0f - 0.2032f;
    sp8.P.x = v60.x / 2.0f + v3C.x / 2.0f;
    sp8.P.z = v60.z / 2.0f + v3C.z / 2.0f;
    sp8.P.y = v60.y / 2.0f + v3C.y / 2.0f - 1.27f;
    sp8.n = 0x20;
    fn_801E5998((void *)((int *)o)[3], out198, &sp8);

    o[4] = v3C.x - out198[0x104 / 4];
    o[5] = v3C.y - out198[0x108 / 4];
    o[6] = v3C.z - out198[0x10C / 4];
    o[5] += 0.0762f;
    o[13] = 1.0f; o[14] = 0.0f; o[15] = 0.0f;
    o[16] = 0.0f; o[17] = 1.0f; o[18] = 0.0f;
    o[19] = 0.0f; o[20] = 0.0f; o[21] = 1.0f;
    o[22] = 0.0f; o[23] = 0.0f; o[24] = 0.0f;
    xformv(o + 4, o + 13, (float *)&sp8.r);
    o[22] += sp8.r.x;
    o[23] += sp8.r.y;
    o[24] += sp8.r.z;

    *(struct Mtx34 *)(o + 37) = *(struct Mtx34 *)(o + 13);
    computeNodeWorldTransform(o + 25, ((int *)o)[7]);

    bufA[0].v = v60;
    bufA[0].pad[0] = 1.0f; bufA[0].pad[1] = 1.0f;
    bufA[1].v = v48;
    bufA[1].pad[0] = 1.0f; bufA[1].pad[1] = 1.0f;
    bufA[2].v = v54;
    bufA[2].pad[0] = 1.0f; bufA[2].pad[1] = 1.0f;
    bufA[3].v = v3C;
    bufA[3].pad[0] = 1.0f; bufA[3].pad[1] = 1.0f;
    bufA[4].v = sp8.Q;
    bufA[4].pad[0] = 1.0f; bufA[4].pad[1] = 1.0f;
    bufA[5].v = v30;
    bufA[5].pad[0] = 1.0f; bufA[5].pad[1] = 1.0f;
    bufA[6].v = sp8.P;
    bufA[6].pad[0] = 1.0f; bufA[6].pad[1] = 1.0f;

    srcPair = (void *)lbl_802F9C60;
    {
        struct Pair *dstPair = bufBPair;
        i = 12;
        do {
            *dstPair++ = *srcPair++;
        } while (--i > 0);
    }

    bufC_[0] = (int *)((int *)lbl_802F9CC0)[0];
    bufC_[1] = (int *)(o + 37);
    bufC_[2] = (int *)((int *)lbl_802F9CC0)[2];
    bufC_[3] = (int *)((int *)lbl_802F9CC0)[3];
    bufC_[4] = (int *)(o + 25);
    bufC_[5] = (int *)((int *)lbl_802F9CC0)[5];
    bufC_[6] = (int *)((int *)lbl_802F9CC0)[6];
    bufC_[7] = (int *)(o + 37);
    bufC_[8] = (int *)((int *)lbl_802F9CC0)[8];
    bufC_[9] = (int *)((int *)lbl_802F9CC0)[9];
    bufC_[10] = (int *)(o + 25);
    bufC_[11] = (int *)((int *)lbl_802F9CC0)[11];
    bufC_[12] = (int *)((int *)lbl_802F9CC0)[12];
    bufC_[13] = (int *)(o + 13);
    bufC_[14] = (int *)((int *)lbl_802F9CC0)[14];

    h = createParticleSim(7, 6, 5);
    fn_801C1CBC(h, 7, bufA, 6, bufBPair, 5, bufC_);
    ((int *)o)[0] = h;
    o[49] = 0.0f;
    o[51] = 0.0f;
    o[50] = 0.0f;
    return o;
}
#pragma pop
extern int destroyModelHandle(int);
extern int destroyTexPatternAnimation(int);
extern int noopReleaseMrbnResource(int);
extern int MRModel_ReleaseModel(int);
extern int fn_80128668(void *);
/* Destroys/releases the resources owned by an object and then frees the object itself. */
/* Destroys the driver visual's owned resources (helper handles, model, texture-pattern animation) and frees the object. */ void destroyDriverObject(int *driver) {
    if (driver != 0) {
        destroyModelHandle(driver[7]);
        destroyModelHandle(driver[8]);
        destroyModelHandle(driver[9]);
        destroyModelHandle(driver[10]);
        destroyTexPatternAnimation(driver[0]);
        noopReleaseMrbnResource(driver[3]);
        MRModel_ReleaseModel(driver[2]);
        fn_80128668(driver);
    }
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_802009CC(M802009CC *out, const float *verts, int *tri, int count, const unsigned char *arr, const float *M) {
    float res[9];
    float R[9];
    float p[3];
    float w[3];
    float d[3];
    float axis[3];
    int *tp;
    int i = 0;
    float temp;
    float temp3;
    if (count <= 0) return;
    {
        float kZero = lbl_8056305C, kOne = lbl_80563058, kMagA = lbl_80563070, kMagD = lbl_8056306C, kEps = lbl_80563068;
        tp = tri;
        for (; i < count; tp += 3, i++) {
            const float *vp = (const float *)((const unsigned char *)verts + tp[1] * 12);
            int i0 = tp[0], i2 = tp[2];
            M802009CC *o = (M802009CC *)((unsigned char *)out + i0 * 0x30);
            const float *B = (const float *)(arr + i0 * 0x38);
            temp3 = vp[0] - M[9];
            p[0] = temp3;
            p[1] = vp[1] - M[10];
            p[2] = vp[2] - M[11];
            {
                float vx = p[0], vy = p[1], vz = p[2];
                float px = vz * M[2] + (vx * M[0] + vy * M[1]);
                float py = vz * M[5] + (vx * M[3] + vy * M[4]);
                float pz = vz * M[8] + (M[6] * (&vx)[0] + vy * M[7]);
                o->p[0] = px;
                o->p[1] = py;
                p[0] = px; p[1] = py; p[2] = pz;
                o->p[2] = pz;
            }
            if (i2 >= 0) {
                const float *wp = (const float *)((const unsigned char *)verts + i2 * 12);
                float wx = wp[0] - M[9], wy = wp[1] - M[10], wz = wp[2] - M[11];
                float mag;
                float temp2;
                temp2 = wx * M[0];
                w[0] = wz * M[2] + (temp = temp2 + wy * M[1]);
                w[1] = wz * M[5] + (M[3] * (&wx)[0] + wy * M[4]);
                w[2] = wz * M[8] + (wx * M[6] + wy * M[7]);
                d[0] = w[0] - p[0];
                d[1] = w[1] - p[1];
                d[2] = w[2] - p[2];
                mag = PSVECMag(d);
                if (mag > kEps) {
                    float k = kMagD / mag;
                    res[0] = d[0] * k;
                    res[1] = d[1] * k;
                    res[2] = d[2] * k;
                    PSVECCrossProduct(B, res, axis);
                    mag = PSVECMag(axis);
                    if (mag > kMagA) {
                        float inv = kOne / mag;
                        float az = inv * axis[2], ay = inv * axis[1], ax = inv * axis[0];
                        float sn = (float)sin(mag);
                        float cs = (float)cos(mag);
                        float t = kOne - cs;
                        float xx = ax * ax, yy = ay * ay, zz = az * az;
                        R[0] = cs + t * xx;
                        R[4] = cs + t * yy;
                        R[8] = cs + t * zz;
                        R[1] = ay * (t * ax) + sn * az;
                        R[3] = ay * (t * ax) - sn * az;
                        R[5] = az * (t * ay) + sn * ax;
                        R[6] = az * (t * ax) + sn * ay;
                        R[7] = az * (t * ay) - sn * ax;
                        R[2] = az * (t * ax) - sn * ay;
                    } else {
                        R[0] = kOne; R[1] = kZero; R[2] = kZero;
                        R[3] = kZero; R[4] = kOne; R[5] = kZero;
                        R[6] = kZero; R[7] = kZero; R[8] = kOne;
                    }
                    if (res == R || res == B) {
                        float r0 = dotProduct3(B[0], R[0], B[3], R[1], B[6], R[2]);
                        float r3 = dotProduct3(B[0], R[3], B[3], R[4], B[6], R[5]);
                        float r6 = dotProduct3(B[0], R[6], B[3], R[7], B[6], R[8]);
                        float r1 = dotProduct3(B[1], R[0], B[4], R[1], B[7], R[2]);
                        float r4 = dotProduct3(B[1], R[3], B[4], R[4], B[7], R[5]);
                        float r7 = dotProduct3(B[1], R[6], B[4], R[7], B[7], R[8]);
                        float r2 = dotProduct3(B[2], R[0], B[5], R[1], B[8], R[2]);
                        float r5 = dotProduct3(B[2], R[3], B[5], R[4], B[8], R[5]);
                        float r8 = dotProduct3(B[2], R[6], B[5], R[7], B[8], R[8]);
                        res[0] = r0; res[3] = r3; res[6] = r6;
                        res[1] = r1; res[4] = r4; res[7] = r7;
                        res[2] = r2; res[5] = r5; res[8] = r8;
                    } else {
                        res[0] = dotProduct3(B[0], R[0], B[3], R[1], B[6], R[2]);
                        res[3] = dotProduct3(B[0], R[3], B[3], R[4], B[6], R[5]);
                        res[6] = dotProduct3(B[0], R[6], B[3], R[7], B[6], R[8]);
                        res[1] = dotProduct3(B[1], R[0], B[4], R[1], B[7], R[2]);
                        res[4] = dotProduct3(B[1], R[3], B[4], R[4], B[7], R[5]);
                        res[7] = dotProduct3(B[1], R[6], B[4], R[7], B[7], R[8]);
                        res[2] = dotProduct3(B[2], R[0], B[5], R[1], B[8], R[2]);
                        res[5] = dotProduct3(B[2], R[3], B[5], R[4], B[8], R[5]);
                        res[8] = dotProduct3(B[2], R[6], B[5], R[7], B[8], R[8]);
                    }
                } else {
                    res[0] = kOne; res[1] = kZero; res[2] = kZero;
                    res[3] = kZero; res[4] = kOne; res[5] = kZero;
                    res[6] = kZero; res[7] = kZero; res[8] = kOne;
                }
                ((V802009CC *)o)[0] = ((const V802009CC *)res)[0];
                ((V802009CC *)o)[1] = ((const V802009CC *)res)[1];
                ((V802009CC *)o)[2] = ((const V802009CC *)res)[2];
            } else {
                ((V802009CC *)o)[0] = ((const V802009CC *)B)[0];
                ((V802009CC *)o)[1] = ((const V802009CC *)B)[1];
                ((V802009CC *)o)[2] = ((const V802009CC *)B)[2];
            }
        }
    }
}
#pragma pop
extern float lbl_80563050, lbl_80563058, lbl_8056305C, lbl_8056306C;
extern float lbl_8056307C;
extern void setTransformZRotation(int, float);
extern void setInstanceWorldTransform(int, void *);
extern float lbl_80563070, lbl_80563074, lbl_80563078, lbl_80563080;
extern float lbl_80563074;
extern float PSVECMag(float *);
extern double sin(double), cos(double);
extern float dotProduct3(float, float, float, float, float, float);
extern float lbl_80563070, lbl_80563074, lbl_80563078, lbl_80563080, lbl_80563084;
extern void computeWorldTransform(void *, void *, int);
extern void updateFenceRopeSim(void *, int *, float *, float *, float *, float *, float *, float, float);
extern void fn_801E5998(void *, void *, void *);
#pragma scheduling invalid_target
extern double __fabs(double);
void fn_80201018(void *object, const float *input, int enabled)
{
  volatile unsigned char scratch[0x10F0];
  unsigned int *src = (unsigned int *) input;
  float *obj = (float *) object;
  float x;
  float y;
  float zero;
  int mode;
  float mag;
  float magnitude;
  float inverse;
  float nx;
  float ny;
  float nz;
  float sine;
  float cosine;
  float temp;
  float *position = (float *) (scratch + 0x14);
  float *axis = (float *) (scratch + 0x68);
  float *rotation = (float *) (scratch + 0x218);
  if (enabled == 0)
  {
    return;
  }
  if (object == 0)
  {
    return;
  }
  ((unsigned int *) (scratch + 0x240))[0] = src[0];
  ((unsigned int *) (scratch + 0x240))[1] = src[1];
  ((unsigned int *) (scratch + 0x240))[2] = src[2];
  ((unsigned int *) (scratch + 0x240))[3] = src[3];
  ((unsigned int *) (scratch + 0x240))[4] = src[4];
  ((unsigned int *) (scratch + 0x240))[5] = src[5];
  ((unsigned int *) (scratch + 0x240))[6] = src[6];
  ((unsigned int *) (scratch + 0x240))[7] = src[7];
  ((unsigned int *) (scratch + 0x240))[8] = src[8];
  ((unsigned int *) (scratch + 0x240))[9] = src[9];
  ((unsigned int *) (scratch + 0x240))[10] = src[10];
  ((unsigned int *) (scratch + 0x240))[11] = src[11];
  x = obj[0xC8 / 4];
  y = obj[0xCC / 4];
  zero = lbl_8056305C;
  obj[0xC8 / 4] = zero;
  obj[0xCC / 4] = zero;
  mode = ((int) src[0x48 / 4]) + 1;
  switch (mode)
  {
    case 0:
    {
      float b = lbl_8056306C;
      float a = lbl_80563058;
      obj[0xC8 / 4] = a;
      obj[0xCC / 4] = b;
      break;
    }

    case 1:
    {
      float a = x;
      float b = zero;
      obj[0xC8 / 4] = a;
      obj[0xCC / 4] = b;
      break;
    }

    case 2:
    {
      float b = lbl_80563058;
      float a = lbl_8056306C;
      obj[0xC8 / 4] = a;
      obj[0xCC / 4] = b;
      break;
    }

    case 3:
    {
      float a = lbl_8056306C;
      float b = lbl_8056306C;
      obj[0xC8 / 4] = a;
      obj[0xCC / 4] = b;
      break;
    }

    case 4:
    {
      float a = zero;
      float b = lbl_80563058;
      obj[0xC8 / 4] = a;
      obj[0xCC / 4] = b;
      break;
    }

    case 5:
    {
      float a = zero;
      float b = lbl_8056306C;
      obj[0xC8 / 4] = a;
      obj[0xCC / 4] = b;
      break;
    }

    case 6:
    {
      float a = lbl_80563058;
      float b = lbl_80563058;
      obj[0xC8 / 4] = a;
      obj[0xCC / 4] = b;
      break;
    }

    case 7:
    {
      float b = lbl_8056306C;
      float a = lbl_80563058;
      obj[0xC8 / 4] = a;
      obj[0xCC / 4] = b;
      break;
    }

  }

  {
    float value = obj[0xCC / 4];
    obj[0xCC / 4] = (lbl_80563050 * value) + (lbl_80563050 * y);
    mag = obj[0xCC / 4];
    mag = (float) __fabs((double) mag);
    if (((mag > (lbl_80563074 - 1)) && ((value * y) > lbl_8056305C)) && (src[0x48 / 4] == 0))
    {
      obj[0xC8 / 4] = lbl_80563078 * x;
    }
    setTransformZRotation(*((int *) (((unsigned char *) object) + 0x1C)), (-lbl_8056307C) * input[0x3C / 4]);
    setInstanceWorldTransform(*((int *) (((unsigned char *) object) + 0x1C)), (void *) ((unsigned int *) (scratch + 0x240)));
  }
  {
    unsigned int *dst = (unsigned int *) (((unsigned char *) object) + 0x34);
    dst[0] = ((unsigned int *) (scratch + 0x240))[0]; dst[1] = ((unsigned int *) (scratch + 0x240))[1]; dst[2] = ((unsigned int *) (scratch + 0x240))[2]; dst[3] = ((unsigned int *) (scratch + 0x240))[3];
    dst[4] = ((unsigned int *) (scratch + 0x240))[4]; dst[5] = ((unsigned int *) (scratch + 0x240))[5]; dst[6] = ((unsigned int *) (scratch + 0x240))[6]; dst[7] = ((unsigned int *) (scratch + 0x240))[7];
    dst[8] = ((unsigned int *) (scratch + 0x240))[8]; dst[9] = ((unsigned int *) (scratch + 0x240))[9]; dst[10] = ((unsigned int *) (scratch + 0x240))[10]; dst[11] = ((unsigned int *) (scratch + 0x240))[11];
  }
  if (position == ((float *) (((unsigned char *) object) + 0x10)))
  {
    position[0] = (obj[0x18 / 4] * obj[0x4C / 4]) + ((obj[0x10 / 4] * obj[0x34 / 4]) + (obj[0x14 / 4] * obj[0x40 / 4]));
    position[1] = (obj[0x18 / 4] * obj[0x50 / 4]) + ((obj[0x14 / 4] * obj[0x44 / 4]) + (obj[0x10 / 4] * obj[0x38 / 4]));
    position[2] = (obj[0x54 / (4 & 0xFFu)] * obj[0x18 / 4]) + ((obj[0x10 / 4] * obj[0x3C / 4]) + (obj[0x14 / 4] * obj[0x48 / 4]));
  }
  else
  {
    position[0] = (obj[0x18 / 4] * obj[0x4C / 4]) + ((obj[0x10 / 4] * obj[0x34 / 4]) + (obj[0x14 / 4] * obj[0x40 / 4]));
    position[1] = (obj[0x18 / 4] * obj[0x50 / 4]) + ((obj[0x10 / 4] * obj[0x38 / 4]) + (obj[0x14 / 4] * obj[0x44 / 4]));
    position[2] = (obj[0x18 / 4] * obj[0x54 / 4]) + ((obj[0x10 / 4] * obj[0x3C / 4]) + (obj[0x14 / 4] * obj[0x48 / 4]));
  }
  obj[0x58 / 4] += position[0];
  obj[0x5C / 4] += position[1];
  obj[0x60 / 4] += position[2];
  {
    float angle = -input[0x238 / 4];
    float limit = lbl_80563080;
    if (limit < angle)
    {
      angle = limit;
    }
    if (angle < (-limit))
    {
      angle = -limit;
    }
    axis[0] = obj[0x30 / 4] + input[0x240 / 4];
    axis[1] = lbl_8056305C;
    axis[2] = angle;
    magnitude = PSVECMag(axis);
    if (magnitude > lbl_80563070)
    {
      inverse = lbl_80563058 / magnitude;
      nx = inverse * axis[0]; ny = inverse * axis[1]; nz = inverse * axis[2];
      sine = (float) sin(magnitude);
      cosine = (float) cos(magnitude);
      temp = lbl_80563058 - cosine;
      rotation[0] = cosine + (temp * (nx * nx));
      rotation[1] = (ny * (temp * nx)) + (sine * nz);
      rotation[2] = (nz * (temp * nx)) - (sine * ny);
      rotation[3] = (ny * (temp * nx)) - (sine * nz);
      rotation[4] = cosine + (temp * (ny * ny));
      rotation[5] = (nz * (ny * temp)) + (sine * nx);
      rotation[6] = (nz * (temp * nx)) + (sine * ny);
      rotation[7] = (nz * (temp * ny)) - (sine * nx);
      rotation[8] = cosine + (temp * (nz * nz));
    }
    else
    {
      rotation[0] = lbl_80563058; rotation[1] = lbl_8056305C; rotation[2] = lbl_8056305C;
      rotation[3] = lbl_8056305C; rotation[4] = lbl_80563058; rotation[5] = lbl_8056305C;
      rotation[6] = lbl_8056305C; rotation[7] = lbl_8056305C; rotation[8] = lbl_80563058;
    }
  }
  if (((float *) (((unsigned char *) object) + 0x94)) != rotation)
  {
    if (((float *) (((unsigned char *) object) + 0x94)) != ((float *) (((unsigned char *) object) + 0x34)))
    {
      float a0 = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[0], rotation[0], ((float *) (((unsigned char *) object) + 0x34))[3], rotation[1], ((float *) (((unsigned char *) object) + 0x34))[6], rotation[2]);
      float a1 = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[0], rotation[3], ((float *) (((unsigned char *) object) + 0x34))[3], rotation[4], ((float *) (((unsigned char *) object) + 0x34))[6], rotation[5]);
      float a2 = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[0], rotation[6], ((float *) (((unsigned char *) object) + 0x34))[3], rotation[7], ((float *) (((unsigned char *) object) + 0x34))[6], rotation[8]);
      float b0 = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[1], rotation[0], ((float *) (((unsigned char *) object) + 0x34))[4], rotation[1], ((float *) (((unsigned char *) object) + 0x34))[7], rotation[2]);
      float b1 = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[1], rotation[3], ((float *) (((unsigned char *) object) + 0x34))[4], rotation[4], ((float *) (((unsigned char *) object) + 0x34))[7], rotation[5]);
      float b2 = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[1], rotation[6], ((float *) (((unsigned char *) object) + 0x34))[4], rotation[7], ((float *) (((unsigned char *) object) + 0x34))[7], rotation[8]);
      float c0 = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[2], rotation[0], ((float *) (((unsigned char *) object) + 0x34))[5], rotation[1], ((float *) (((unsigned char *) object) + 0x34))[8], rotation[2]);
      float c1 = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[2], rotation[3], ((float *) (((unsigned char *) object) + 0x34))[5], rotation[4], ((float *) (((unsigned char *) object) + 0x34))[8], rotation[5]);
      float c2 = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[2], rotation[6], ((float *) (((unsigned char *) object) + 0x34))[5], rotation[7], ((float *) (((unsigned char *) object) + 0x34))[8], rotation[8]);
      ((float *) (((unsigned char *) object) + 0x94))[0] = a0;
      ((float *) (((unsigned char *) object) + 0x94))[3] = a1;
      ((float *) (((unsigned char *) object) + 0x94))[6] = a2;
      ((float *) (((unsigned char *) object) + 0x94))[1] = b0;
      ((float *) (((unsigned char *) object) + 0x94))[4] = b1;
      ((float *) (((unsigned char *) object) + 0x94))[7] = b2;
      ((float *) (((unsigned char *) object) + 0x94))[2] = c0;
      ((float *) (((unsigned char *) object) + 0x94))[5] = c1;
      ((float *) (((unsigned char *) object) + 0x94))[8] = c2;
    }
    else
    {
      ((float *) (((unsigned char *) object) + 0x94))[0] = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[0], rotation[0], ((float *) (((unsigned char *) object) + 0x34))[3], rotation[1], ((float *) (((unsigned char *) object) + 0x34))[6], rotation[2]);
      ((float *) (((unsigned char *) object) + 0x94))[3] = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[0], rotation[3], ((float *) (((unsigned char *) object) + 0x34))[3], rotation[4], ((float *) (((unsigned char *) object) + 0x34))[6], rotation[5]);
      ((float *) (((unsigned char *) object) + 0x94))[6] = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[0], rotation[6], ((float *) (((unsigned char *) object) + 0x34))[3], rotation[7], ((float *) (((unsigned char *) object) + 0x34))[6], rotation[8]);
      ((float *) (((unsigned char *) object) + 0x94))[1] = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[1], rotation[0], ((float *) (((unsigned char *) object) + 0x34))[4], rotation[1], ((float *) (((unsigned char *) object) + 0x34))[7], rotation[2]);
      ((float *) (((unsigned char *) object) + 0x94))[4] = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[1], rotation[3], ((float *) (((unsigned char *) object) + 0x34))[4], rotation[4], ((float *) (((unsigned char *) object) + 0x34))[7], rotation[5]);
      ((float *) (((unsigned char *) object) + 0x94))[7] = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[1], rotation[6], ((float *) (((unsigned char *) object) + 0x34))[4], rotation[7], ((float *) (((unsigned char *) object) + 0x34))[7], rotation[8]);
      ((float *) (((unsigned char *) object) + 0x94))[2] = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[2], rotation[0], ((float *) (((unsigned char *) object) + 0x34))[5], rotation[1], ((float *) (((unsigned char *) object) + 0x34))[8], rotation[2]);
      ((float *) (((unsigned char *) object) + 0x94))[5] = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[2], rotation[3], ((float *) (((unsigned char *) object) + 0x34))[5], rotation[4], ((float *) (((unsigned char *) object) + 0x34))[8], rotation[5]);
      ((float *) (((unsigned char *) object) + 0x94))[8] = dotProduct3(((float *) (((unsigned char *) object) + 0x34))[2], rotation[6], ((float *) (((unsigned char *) object) + 0x34))[5], rotation[7], ((float *) (((unsigned char *) object) + 0x34))[8], rotation[8]);
    }
  }
  obj[0xB8 / 4] = obj[0x58 / 4];
  obj[0xBC / 4] = obj[0x5C / 4];
  obj[0xC0 / 4] = obj[0x60 / 4];
  computeWorldTransform(((unsigned char *) object) + 0x64, *((void **) (((unsigned char *) object) + 0x1C)), (int) ((unsigned int *) (scratch + 0x240)));
  {
    float *base = (float *) (scratch + 0x38);
    *((int *) (scratch + 4)) = 0x20;
    base[0] = lbl_8056305C; base[1] = lbl_8056305C; base[2] = lbl_8056305C;
    base[3] = lbl_8056305C; base[4] = lbl_8056305C; base[5] = lbl_8056305C;
    base[6] = lbl_8056305C; base[7] = lbl_80563058; base[8] = lbl_8056305C;
    base[9] = lbl_8056305C; base[10] = lbl_80563084; base[11] = lbl_8056305C;
    updateFenceRopeSim(*((void **) object), (int *) (scratch + 0x2B8), (float *) (scratch + 4), base + 9, base + 6, base + 3, base, lbl_80563058, lbl_8056305C);
  }
  *((int *) scratch) = 0x20;
  fn_801E5998(*((void **) (((unsigned char *) object) + 0x0C)), (void *) (scratch + 0x438), (void *) scratch);
}
#pragma scheduling on
