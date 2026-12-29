// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern volatile int rddefaultCameraEntry, houseCameraEntry, cameraEntryCount;
__declspec(section ".data") extern unsigned char cameraEntryTable;
extern int stricmp(const char *, const char *);
__declspec(section ".data") extern unsigned char cameraBlendRecords[];
extern float sCurrentGameTime, negativeOneF, lbl_80564060;
extern float lbl_8049FD58_float_dummy;
// Four 0x50-byte camera-blend records, and the blend elapsed-time / no-blend (-1.0f) result.
#define gCameraBlends cameraBlendRecords
#define gBlendTime    sCurrentGameTime
#define BLEND_NONE    negativeOneF
extern void *findCameraEntryByName();
extern void Camera_GetTransformAndFov(int, void *, float *);
extern void setupCameraBlendRecord(void *, void *, float, float, float, int, int);
extern void *memcpy(void *, const void *, unsigned int);
#pragma dont_inline isCameraModeWithSourceState
#pragma dont_inline getCameraBlendFactor
#pragma dont_inline setupCameraBlendRecord
#pragma scheduling invalid_target
/* Returns 1 when the camera mode is one of the chase/replay modes copyCameraSourceState
 * keeps as-is (4, 5, 6, 9 and 23); 0 for a mode that needs the default fallback. */
/* Return 1 when cameraMode is one of the camera modes {4, 5, 6, 9, 23} whose camera state is kept from the source record, else 0. */ int isCameraModeWithSourceState(int cameraMode) {
    unsigned int bitIndex = cameraMode - 4;
    int isSourceMode = 0;
    if (bitIndex > 0x13)
        goto done;
    if (!((1U << bitIndex) & 0x80027))
        goto done;
    isSourceMode = 1;
done:
    return isSourceMode;
}
#pragma scheduling on
extern float s_floatEpsilon[], lbl_80564048, lbl_8056404C, lbl_80564050;
extern double mslSqrt(float);
extern float PSVECSquareDistance(void *, void *);
extern float s_floatEpsilon[], lbl_80564048, lbl_8056404C, lbl_80564050, sCurrentGameTime;
extern float PSVECSquareDistance(void *, void *), fabsf(float);
extern float negativeOneF, lbl_80564058, lbl_8056405C;
extern char lbl_80347384[];
extern float getCameraBlendFactor(int);
extern void computeCameraTransformForModeThunk(int, int, float *, float *);
extern void slerpQuat(float *, float *, float *, float);
extern void Abend_Log(const char *, ...);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void setupCameraBlendRecord(void *arg0, void *arg1, float arg2, float arg3, float arg4, int arg5, int arg6)
{
    float az;
  float (*a)[3] = (float (*)[3]) arg0;
  float (*b)[3] = (float (*)[3]) arg1;
  float trace;
  float root;
  float inv;
  int i;
  int j;
  int k;
  int eq;
  int off;
  if (((float) __fabs(arg2 - arg3)) <= s_floatEpsilon[0])
  {
    eq = ((float) __fabs(PSVECSquareDistance(((char *) arg0) + 0x24, ((char *) arg1) + 0x24))) <= s_floatEpsilon[0];
    if (eq)
    {
      eq = ((float) __fabs(PSVECSquareDistance(arg0, arg1))) <= s_floatEpsilon[0];
    }
    if (eq)
    {
      eq = ((float) __fabs(PSVECSquareDistance(((char *) arg0) + 0xC, ((char *) arg1) + 0xC))) <= s_floatEpsilon[0];
    }
    if (eq)
    {
      eq = ((float) __fabs(PSVECSquareDistance(((char *) arg0) + 0x18, ((char *) arg1) + 0x18))) <= s_floatEpsilon[0];
    }
    if (eq)
    {
      return;
    }
  }
  off = arg5 * 0x50;
  trace = a[2][2];
  trace += (a[0][0] + a[1][1]);
  *((float *) (&cameraBlendRecords[off + 0x44])) = arg4;
  *((float *) (&cameraBlendRecords[off + 0x48])) = sCurrentGameTime;
  if (trace > 0.0f)
  {
    float d0;
    float d1;
    float d2;
    float w;
    float temp;
    root = mslSqrt(1.0f + trace);
    inv = 0.5f / root;
    d0 = a[1][2] - a[2][1]; temp = inv * d0; w = 0.5f * root;
    d1 = a[2][0] - a[0][2]; d2 = a[0][1] - a[1][0];
    *((float *) (&cameraBlendRecords[off + 0x10])) = w;
    *((float *) (&cameraBlendRecords[off + 0x4])) = temp;
    *((float *) (&cameraBlendRecords[off + 0x8])) = inv * d1;
    *((float *) (&cameraBlendRecords[off + 0xc])) = inv * d2;
  }
  else
  {
    float *o = (float *) (&cameraBlendRecords[off + 4]);
    float t0;
    float t1;
    float t2;
    float w;
    float temp2;
    i = 0;
    if (a[1][1] > a[0][0])
    {
      i = 1;
    }
    if (a[2][2] > a[i][i])
    {
      i = 2;
    }
    j = (i + 1) % 3;
    if (1)
    {
      k = (j + 1) % 3;
      root = mslSqrt(lbl_8056404C + (a[i][i] - (a[k][k] + a[j][j])));
      inv = lbl_80564050 / root;
      t0 = a[j][k] - a[k][j]; w = lbl_80564050 * root;
    }
    temp2 = inv * t0;
    t1 = a[i][j] + a[j][i]; t2 = a[k][i] + a[i][k];
    o[i] = w;
    o[3] = temp2;
    o[(i + 1) % 3] = inv * t1;
    o[k] = inv * t2;
  }
  {
    float ax = a[3][0];
    float ay = a[3][1];
    az = a[3][2];
    trace = b[2][2] + (b[0][0] + b[1][1]);
    *((float *) (&cameraBlendRecords[off + 0x24])) = ax;
    *((float *) (&cameraBlendRecords[off + 0x2C])) = az;
    *((float *) (&cameraBlendRecords[off + 0x28])) = ay;
  }
  *((float *) (&cameraBlendRecords[off + 0x3C])) = arg2;
  if (trace > lbl_80564048)
  {
    float d0;
    float d1;
    float d2;
    float w;
    float temp;
    root = mslSqrt(lbl_8056404C + trace);
    inv = lbl_80564050 / root;
    d0 = b[1][2] - b[2][1];
    temp = inv * d0;
    w = lbl_80564050 * root;
    d1 = b[2][0] - b[0][2]; d2 = b[0][1] - b[1][0];
    *((float *) (&cameraBlendRecords[off + 0x20])) = w;
    *((float *) (&cameraBlendRecords[off + 0x14])) = temp;
    *((float *) (&cameraBlendRecords[off + 0x18])) = inv * d1;
    *((float *) (&cameraBlendRecords[off + 0x1c])) = inv * d2;
  }
  else
  {
    float *o = (float *) (&cameraBlendRecords[off + 0x14]);
    float t0;
    float t1;
    float t2;
    float w;
    float temp2;
    i = 0;
    if (b[1][1] > b[0][0])
    {
      i = 1;
    }
    if (b[2][2] > b[i][i])
    {
      i = 2;
    }
    j = (i + 1) % 3;
    k = (j + 1) % 3;
    root = mslSqrt(lbl_8056404C + (b[i][i] - (b[j][j] + b[k][k])));
    inv = lbl_80564050 / root;
    t0 = b[j][k] - b[k][j]; w = lbl_80564050 * root;
    t1 = b[i][j] + b[j][i]; t2 = b[i][k] + b[k][i];
    temp2 = inv * t0;
    o[i] = w;
    o[3] = temp2;
    o[j] = inv * t1;
    o[k] = inv * t2;
  }
  {
    float bx = b[3][0];
    az = b[3][1];
    *((float *) (&cameraBlendRecords[off + 0x34])) = az;
    *((float *) (&cameraBlendRecords[off + 0x30])) = bx;
    *((float *) (&cameraBlendRecords[off + 0x38])) = b[3][2];
  }
  *((float *) (&cameraBlendRecords[off + 0x40])) = arg3;
  *((int *) (&cameraBlendRecords[off + 0x4C])) = arg6;
  cameraBlendRecords[off] = 1;
}
#pragma pop
extern float negativeOneF, lbl_80564058, lbl_8056405C;
extern char lbl_80347384[];
extern float getCameraBlendFactor(int);
extern void computeCameraTransformForModeThunk(int, int, float *, float *);
extern void slerpQuat(float *, float *, float *, float);
extern void Abend_Log(const char *, ...);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
unsigned int fn_8027656C(void *arg0, void *arg1, unsigned int arg2) {
    struct CameraBlendLocal {
        unsigned char active;
        float quatFrom[4];
        float quatTo[4];
        float posFrom[3];
        float posTo[3];
        float fovFrom;
        float fovTo;
        float duration;
        float startTime;
        int mode;
    };
    float mat[4][3];
    float quat[4];
    float tmp[3];
    float scalar;
    float t;
    float s;

    t = getCameraBlendFactor(arg2);
    if (((struct CameraBlendLocal *)cameraBlendRecords)[arg2].mode != 0x22) {
        float (*m)[3];
        float trace;
        computeCameraTransformForModeThunk(arg2, ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].mode, (float *)mat, &scalar);
        m = mat;
        trace = (m[0][0] + m[1][1]) + m[2][2];
        if (trace > 0.0f) {
            float root = (float)mslSqrt(1.0f + trace);
            float inv = 0.5f / root;
            ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].quatTo[3] = 0.5f * root;
            ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].quatTo[0] = inv * (m[1][2] - m[2][1]);
            ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].quatTo[1] = inv * (m[2][0] - m[0][2]);
            ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].quatTo[2] = inv * (m[0][1] - m[1][0]);
        } else {
            float *q = ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].quatTo;
            int i = 0;
            int j, k;
            float root, inv;
            if (m[1][1] > m[0][0]) {
                i = 1;
            }
            if (m[2][2] > m[i][i]) {
                i = 2;
            }
            j = (i + 1) % 3;
            k = (j + 1) % 3;
            root = (float)mslSqrt(1.0f + (m[i][i] - (m[j][j] + m[k][k])));
            inv = 0.5f / root;
            q[i] = 0.5f * root;
            q[3] = inv * (m[j][k] - m[k][j]);
            q[j] = inv * (m[i][j] + m[j][i]);
            q[k] = inv * (m[i][k] + m[k][i]);
        }
        ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].posTo[0] = m[3][0];
        ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].posTo[1] = m[3][1];
        ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].posTo[2] = m[3][2];
        ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].fovTo = scalar;
    }

    if (t >= 1.0f || t < 0.0f) {
        float *outm = (float *)arg0;
        float x, y, z, w;
        float x2, y2, z2;
        float xx, yy, zz, xy, xz, yz, wx, wy, wz;
        if (t < 0.0f) {
            Abend_Log(lbl_80347384);
        }
        x = ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].quatTo[0];
        y = ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].quatTo[1];
        z = ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].quatTo[2];
        w = ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].quatTo[3];
        x2 = x + x;
        y2 = y + y;
        z2 = z + z;
        xx = x * x2;
        yy = y * y2;
        zz = z * z2;
        wx = w * x2;
        yz = y * z2;
        outm[0] = 1.0f - (yy + zz);
        outm[4] = 1.0f - (xx + zz);
        outm[8] = 1.0f - (xx + yy);
        outm[7] = yz - wx;
        outm[5] = yz + wx;
        wy = w * y2;
        xz = x * z2;
        wz = w * z2;
        xy = x * y2;
        outm[6] = xz + wy;
        outm[2] = xz - wy;
        outm[3] = xy - wz;
        outm[1] = xy + wz;
        outm[9] = ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].posTo[0];
        outm[10] = ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].posTo[1];
        outm[11] = ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].posTo[2];
        *(float *)arg1 = ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].fovTo;
        ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].active = 0;
    } else {
        float *outm = (float *)arg0;
        float x, y, z, w;
        float x2, y2, z2;
        float xx, yy, zz, xy, xz, yz, wx, wy, wz;
        float lx, ly, lz;
        if (t < -1.0f) {
            s = -1.0f;
        } else if (t > 1.0f) {
            s = 1.0f;
        } else if (t > 0.0f) {
            s = t * ((-2.0f * t) * t) + (3.0f * t) * t;
        } else {
            s = t * ((-2.0f * t) * t) - (3.0f * t) * t;
        }
        slerpQuat(quat, ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].quatFrom, ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].quatTo, s);
        x = quat[0];
        y = quat[1];
        z = quat[2];
        w = quat[3];
        x2 = x + x;
        y2 = y + y;
        z2 = z + z;
        xx = x * x2;
        yy = y * y2;
        zz = z * z2;
        wx = w * x2;
        yz = y * z2;
        outm[0] = 1.0f - (yy + zz);
        outm[4] = 1.0f - (xx + zz);
        outm[8] = 1.0f - (xx + yy);
        outm[7] = yz - wx;
        outm[5] = yz + wx;
        wy = w * y2;
        xz = x * z2;
        wz = w * z2;
        xy = x * y2;
        outm[6] = xz + wy;
        outm[2] = xz - wy;
        outm[3] = xy - wz;
        outm[1] = xy + wz;
        lz = ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].posFrom[2] + s * (((struct CameraBlendLocal *)cameraBlendRecords)[arg2].posTo[2] - ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].posFrom[2]);
        ly = ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].posFrom[1] + s * (((struct CameraBlendLocal *)cameraBlendRecords)[arg2].posTo[1] - ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].posFrom[1]);
        lx = ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].posFrom[0] + s * (((struct CameraBlendLocal *)cameraBlendRecords)[arg2].posTo[0] - ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].posFrom[0]);
        tmp[0] = lx;
        tmp[1] = ly;
        tmp[2] = lz;
        outm[11] = tmp[2];
        outm[10] = tmp[1];
        outm[9] = tmp[0];
        *(float *)arg1 = ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].fovFrom + s * (((struct CameraBlendLocal *)cameraBlendRecords)[arg2].fovTo - ((struct CameraBlendLocal *)cameraBlendRecords)[arg2].fovFrom);
    }
}

#pragma dont_inline on
/* Find a camera/entry record by case-insensitively matching its name at offset
 * 0x38 in a table of 0x48-byte entries; return the matching entry or 0. */
/* Find the CameraEntry record whose name (at 0x38, see struct CameraEntry) case-insensitively equals `name` in the table at cameraEntryTable (0x48-byte records, cameraEntryCount of them); return the record or 0 when absent. */ void *findCameraEntryByName(void *name) {
    unsigned char *record = &cameraEntryTable;
    int index = 0;
    goto check;
loop:
    if (stricmp((const char *)record + 0x38, (const char *)name) == 0)
        return &cameraEntryTable + index * 0x48;
    record += 0x48;
    index++;
check:
    if (index < cameraEntryCount) goto loop;
    return 0;
}
#pragma dont_inline off

#pragma pop
__declspec(section ".data") extern unsigned char cameraEntryTable;
extern char rddefaultNamePtr, cameraNameKey, houseCameraName;
extern void initCameraEntryFromConfig(void *, void *, int);
extern int stricmp(const char *, const char *);
extern char *strncpy(char *, const char *, unsigned int);

/* One camera record of the table at cameraEntryTable (cameraEntryCount of them, each
 * filled from a camera object's named parameters by initCameraEntryFromConfig). The record
 * just before the table, at lbl_8049FE98, is the fallback all others blend from. */
struct CameraEntry {
    unsigned char inUse;   /* set once the record holds a camera */
    float rot[3][3];       /* camera rotation matrix */
    float pos[3];          /* camera position */
    float fov;             /* field of view, the "fov" parameter */
    char name[16];         /* findCameraEntryByName looks records up by this name */
};

/* One running blend between two cameras, of the four at cameraBlendRecords (0x50
 * bytes each, all cleared by clearCameraBlendRecords and started by setupCameraBlendRecord). The
 * camera setters here only ever use the first one. */
struct CameraBlend {
    unsigned char active;  /* setupCameraBlendRecord sets it; a snap-to-camera clears it */
    float quatFrom[4];     /* 0x04: rotation taken from the first camera */
    float quatTo[4];       /* 0x14: rotation taken from the second camera */
    float posFrom[3];      /* 0x24 */
    float posTo[3];        /* 0x30 */
    float fovFrom;         /* 0x3C */
    float fovTo;           /* 0x40 */
    float duration;         /* 0x44: setupCameraBlendRecord's arg4; getCameraBlendFactor divides by it */
    float startTime;        /* 0x48: sCurrentGameTime when the blend started */
    int mode;              /* 0x4C: 0x22 for the camera setters here */
};

#define currentCamera (*(struct CameraEntry *)&lbl_8049FE98) /* camera in use */
#define blendRecord0 (*(struct CameraBlend *)&cameraBlendRecords)  /* the one blend */
#define pDefaultCamera rddefaultCameraEntry /* the record of the camera "rddefault" */

#pragma cplusplus on
/* Adds a record for a camera object to the table of CameraEntry records at
 * cameraEntryTable (cameraEntryCount of them): takes the camera's "name" parameter,
 * defaultName when it has none, fills the next record from the camera's
 * parameters and remembers it as the house camera ("house") or the default
 * camera ("rddefault") one. */
/* Add a camera object's record to the cameraEntryTable: read its "name" parameter (fallbackName when absent), fill the next record via initCameraEntryFromConfig, and remember it as the house or rddefault camera by name. */ extern "C" void registerCameraEntry(void *camera, int fallbackName) {
    struct CameraParams {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        /* the object's parameter called key, or defaultValue when it has none */
        virtual char *getString(const char *key, int defaultValue);
    };
    char *name = ((CameraParams *)camera)->getString(&cameraNameKey /* "name" */, fallbackName);
    int entryIndex = cameraEntryCount;
    struct CameraEntry *entry = (struct CameraEntry *)&cameraEntryTable + entryIndex;
    cameraEntryCount = entryIndex + 1;
    initCameraEntryFromConfig(entry, camera, entryIndex + 1);
    strncpy(entry->name, name, 0x10);
    if (stricmp(name, &houseCameraName /* "house" */) == 0) {
        houseCameraEntry = (int)entry;
        return;
    }
    if (stricmp(name, *(char **)&rddefaultNamePtr /* "rddefault" */) == 0)
        rddefaultCameraEntry = (int)entry;
}
#pragma cplusplus reset
/* Clears all camera blend records (4 entries of 0x50 bytes at cameraBlendRecords). */
/* Zero the 4 camera blend records (0x50 bytes each). */ void clearCameraBlendRecords(void) {
    unsigned char *blend = cameraBlendRecords;
    int index = 0;
    do {
        memset(blend, 0, 0x50);
        index++;
        blend += 0x50;
    } while (index < 4);
}
#pragma scheduling on
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

struct TruckState {
    int unk_00;
    int unk_04;
    float unk_08;
    float unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    int unk_28[12];
    int unk_58[24];
    int unk_B8;
    float unk_BC;
    int unk_C0[27];
    int unk_12C[3];
    unsigned char unk_138;
    unsigned char unk_139;
    unsigned char pad_13A[2];
    float unk_13C;
    void *unk_140;
    int unk_144;
    int unk_148;
    int unk_14C;
    int unk_150;
    float unk_154;
    float unk_158;
    float unk_15C;
    int unk_160[10];
    unsigned char unk_188;
    unsigned char pad_189[3];
    float unk_18C[6];
    int unk_1A4[12];
    float unk_1D4;
    int unk_1D8[5];
    short unk_1EC;
    short pad_1EE;
    int unk_1F0[14];
};

typedef struct Vec {
    float x, y, z;
} Vec;

struct TruckStateArray {
    char pad[0xF08];
    struct TruckState states[1];
};

extern void *getCameraByIndex(int);
extern float getCameraPitchForModeThunk(int, float);
extern void PSVECCrossProduct(void *, void *, void *);
extern void PSVECNormalize(void *, void *);
extern void invalidateIndex(void *);
extern float PSVECMag(void *);
extern double sin(double);
extern double cos(double);
extern void transformPoint(void *, void *, void *);
extern void mat33Mul(void *, void *, void *);
extern void transpose3x3Matrix(void *);
extern void transformVecByMatrix(void *, void *, void *);
extern float lbl_802FA818[];
extern float lbl_80564064, lbl_80564068, lbl_8056406C;
  u32 fn_8027656C(void *, void *, u32);
  extern u8 lbl_8049FE98[];
/* Refresh the current camera from running blend record 0 if a blend is active,
 * then copy its 3x4 transform (rotation matrix + position, 0x30 bytes) into
 * outTransform and its field of view into outFov. */
void getCurrentCameraTransform(u32 *outTransform, f32 *outFov) {
    struct Pair2 { u32 x, y; };
    unsigned char *out = (unsigned char *)outTransform;
    if (blendRecord0.active != 0) {
        fn_8027656C((unsigned char *)&currentCamera + 4, (unsigned char *)&currentCamera + 0x34, 0);
    }
    *(struct Pair2 *)(out + 0x00) = *(struct Pair2 *)((unsigned char *)&currentCamera + 0x04);
    *(struct Pair2 *)(out + 0x08) = *(struct Pair2 *)((unsigned char *)&currentCamera + 0x0c);
    *(struct Pair2 *)(out + 0x10) = *(struct Pair2 *)((unsigned char *)&currentCamera + 0x14);
    *(struct Pair2 *)(out + 0x18) = *(struct Pair2 *)((unsigned char *)&currentCamera + 0x1c);
    *(u32 *)(out + 0x20) = *(u32 *)((unsigned char *)&currentCamera + 0x24);
    *(struct Pair2 *)(out + 0x24) = *(struct Pair2 *)((unsigned char *)&currentCamera + 0x28);
    *(u32 *)(out + 0x2c) = *(u32 *)((unsigned char *)&currentCamera + 0x30);
    *outFov = *(f32 *)((unsigned char *)&currentCamera + 0x34);
}

/* Make the camera record named `name` the current camera, falling back to the "rddefault"
 * record when the table has no such name. With `blend` it starts a blend from the current
 * camera into that record (blend record 0, mode 0x22, lbl_8056404C as the target scale);
 * without it, it copies the record over the current camera and cancels blend record 0. */
void setCurrentCameraByName(char *name, int blend) {
    struct CameraEntry *entry = (struct CameraEntry *)findCameraEntryByName(name);

    if (entry == 0)
        entry = (struct CameraEntry *)pDefaultCamera;
    if (blend != 0) {
        setupCameraBlendRecord(&currentCamera.rot[0][0], &entry->rot[0][0],
                               currentCamera.fov, entry->fov,
                               lbl_8056404C, 0, 0x22);
    } else {
        memcpy(&currentCamera, entry, sizeof(struct CameraEntry));
        blendRecord0.active = 0;
    }
}

/* Look up a camera entry by name: with blend set, start a blend from camera 0's transform/fov into the entry; otherwise copy the entry over the current camera and cancel blend record 0. */ void setCurrentCameraFromEntry(int cameraName, int blend) {
    /* Dispatch to either initialize/copy a 0x48-byte entry or apply a transformed setup. */
    unsigned char camera0Transform[0x38];
    float camera0Fov;
    unsigned char *entry = (unsigned char *)findCameraEntryByName((void *)cameraName);
    if (blend == 1) {
        Camera_GetTransformAndFov(0, camera0Transform, &camera0Fov);
        setupCameraBlendRecord(camera0Transform, entry + 4, camera0Fov, *(float *)(entry + 0x34), lbl_80564060, 0, 0x22);
    } else {
        memcpy(lbl_8049FE98, entry, 0x48);
        *(unsigned char *)&cameraBlendRecords = 0;
    }
}

#pragma opt_propagation off
void copyCameraSourceState(int arg0)
{
  struct TruckState *dst;
  struct TruckState *src;
  char *base;
  Vec v[4];
  Vec v_right;
  Vec v_up;
  Vec v_fwd;
  Vec v_pos;
  Vec input;
  Vec axis;
  float rot[3][3];
  float trans[3][3];
  void *target;
  float mag;
  volatile int *first;
  int temp;
  char *temp2;
  src = (struct TruckState *) getCameraByIndex(arg0);
  base = (char *) (&cameraBlendRecords);
  temp = arg0 * 0x228;
  temp2 = base + temp;
  dst = (struct TruckState *) (temp2 + 0xF08);
  first = (volatile int *) (base + 0xF08);
  first[arg0 * ((long) 0x8A)] = src->unk_00;
  dst->unk_04 = src->unk_04;
  dst->unk_08 = src->unk_08;
  dst->unk_0C = src->unk_0C;
  dst->unk_10 = src->unk_10;
  dst->unk_14 = src->unk_14;
  dst->unk_18 = src->unk_18;
  dst->unk_1C = src->unk_1C;
  dst->unk_20 = src->unk_20;
  dst->unk_24 = src->unk_24;
  dst->unk_28[0] = src->unk_28[0];
  dst->unk_28[1] = src->unk_28[1];
  dst->unk_28[3] = src->unk_28[3];
  dst->unk_28[2] = src->unk_28[2];
  dst->unk_28[5] = src->unk_28[5];
  dst->unk_28[4] = src->unk_28[4];
  dst->unk_28[6] = src->unk_28[6];
  dst->unk_28[8] = src->unk_28[8];
  dst->unk_28[7] = src->unk_28[7];
  dst->unk_28[10] = src->unk_28[10];
  dst->unk_28[11] = src->unk_28[11];
  dst->unk_28[9] = src->unk_28[9];
  dst->unk_58[1] = src->unk_58[1];
  dst->unk_58[0] = src->unk_58[0];
  dst->unk_58[3] = src->unk_58[3];
  dst->unk_58[4] = src->unk_58[4];
  dst->unk_58[5] = src->unk_58[5];
  dst->unk_58[2] = src->unk_58[2];
  dst->unk_58[6] = src->unk_58[6];
  dst->unk_58[7] = src->unk_58[7];
  dst->unk_58[8] = src->unk_58[8];
  dst->unk_58[9] = src->unk_58[9];
  dst->unk_58[10] = src->unk_58[10];
  dst->unk_58[11] = src->unk_58[11];
  dst->unk_58[12] = src->unk_58[12];
  dst->unk_58[13] = src->unk_58[13];
  dst->unk_58[14] = src->unk_58[14];
  dst->unk_58[15] = src->unk_58[15];
  dst->unk_58[16] = src->unk_58[16];
  dst->unk_58[17] = src->unk_58[17];
  dst->unk_58[18] = src->unk_58[18];
  dst->unk_58[19] = src->unk_58[19];
  dst->unk_58[20] = src->unk_58[20];
  dst->unk_58[21] = src->unk_58[21];
  dst->unk_58[22] = src->unk_58[22];
  dst->unk_58[23] = src->unk_58[23];
  dst->unk_B8 = src->unk_B8;
  dst->unk_BC = src->unk_BC;
  dst->unk_C0[0] = src->unk_C0[0];
  dst->unk_C0[1] = src->unk_C0[1];
  dst->unk_C0[2] = src->unk_C0[2];
  dst->unk_C0[3] = src->unk_C0[3];
  dst->unk_C0[4] = src->unk_C0[4];
  dst->unk_C0[5] = src->unk_C0[5];
  dst->unk_C0[6] = src->unk_C0[6];
  dst->unk_C0[7] = src->unk_C0[7];
  dst->unk_C0[8] = src->unk_C0[8];
  dst->unk_C0[9] = src->unk_C0[9];
  dst->unk_C0[10] = src->unk_C0[10];
  dst->unk_C0[11] = src->unk_C0[11];
  dst->unk_C0[12] = src->unk_C0[12];
  dst->unk_C0[13] = src->unk_C0[13];
  dst->unk_C0[14] = src->unk_C0[14];
  dst->unk_C0[15] = src->unk_C0[15];
  dst->unk_C0[16] = src->unk_C0[16];
  dst->unk_C0[17] = src->unk_C0[17];
  dst->unk_C0[18] = src->unk_C0[18];
  dst->unk_C0[19] = src->unk_C0[19];
  dst->unk_C0[20] = src->unk_C0[20];
  dst->unk_C0[21] = src->unk_C0[21];
  dst->unk_C0[22] = src->unk_C0[22];
  dst->unk_C0[23] = src->unk_C0[23];
  dst->unk_C0[24] = src->unk_C0[24];
  dst->unk_C0[25] = src->unk_C0[25];
  dst->unk_C0[26] = src->unk_C0[26];
  dst->unk_12C[0] = src->unk_12C[0];
  dst->unk_12C[1] = src->unk_12C[1];
  dst->unk_12C[2] = src->unk_12C[2];
  dst->unk_138 = src->unk_138;
  dst->unk_139 = src->unk_139;
  dst->unk_13C = src->unk_13C;
  dst->unk_140 = src->unk_140;
  dst->unk_144 = src->unk_144;
  dst->unk_148 = src->unk_148;
  dst->unk_14C = src->unk_14C;
  dst->unk_150 = src->unk_150;
  dst->unk_154 = src->unk_154;
  dst->unk_158 = src->unk_158;
  dst->unk_15C = src->unk_15C;
  dst->unk_160[0] = src->unk_160[0];
  dst->unk_160[1] = src->unk_160[1];
  dst->unk_160[2] = src->unk_160[2];
  dst->unk_160[3] = src->unk_160[3];
  dst->unk_160[4] = src->unk_160[4];
  dst->unk_160[5] = src->unk_160[5];
  dst->unk_160[6] = src->unk_160[6];
  dst->unk_160[7] = src->unk_160[7];
  dst->unk_160[8] = src->unk_160[8];
  dst->unk_160[9] = src->unk_160[9];
  dst->unk_188 = src->unk_188;
  dst->unk_18C[0] = src->unk_18C[0];
  dst->unk_18C[1] = src->unk_18C[1];
  dst->unk_18C[2] = src->unk_18C[2];
  dst->unk_18C[3] = src->unk_18C[3];
  dst->unk_18C[4] = src->unk_18C[4];
  dst->unk_18C[5] = src->unk_18C[5];
  dst->unk_1A4[0] = src->unk_1A4[0];
  dst->unk_1A4[1] = src->unk_1A4[1];
  dst->unk_1A4[2] = src->unk_1A4[2];
  dst->unk_1A4[3] = src->unk_1A4[3];
  dst->unk_1A4[4] = src->unk_1A4[4];
  dst->unk_1A4[5] = src->unk_1A4[5];
  dst->unk_1A4[6] = src->unk_1A4[6];
  dst->unk_1A4[7] = src->unk_1A4[7];
  dst->unk_1A4[8] = src->unk_1A4[8];
  dst->unk_1A4[9] = src->unk_1A4[9];
  dst->unk_1A4[10] = src->unk_1A4[10];
  dst->unk_1A4[11] = src->unk_1A4[11];
  dst->unk_1D4 = src->unk_1D4;
  dst->unk_1D8[0] = src->unk_1D8[0];
  dst->unk_1D8[1] = src->unk_1D8[1];
  dst->unk_1D8[2] = src->unk_1D8[2];
  dst->unk_1D8[3] = src->unk_1D8[3];
  dst->unk_1D8[4] = src->unk_1D8[4];
  dst->unk_1EC = src->unk_1EC;
  dst->unk_1F0[0] = src->unk_1F0[0];
  dst->unk_1F0[1] = src->unk_1F0[1];
  dst->unk_1F0[2] = src->unk_1F0[2];
  dst->unk_1F0[3] = src->unk_1F0[3];
  dst->unk_1F0[4] = src->unk_1F0[4];
  dst->unk_1F0[5] = src->unk_1F0[5];
  dst->unk_1F0[6] = src->unk_1F0[6];
  dst->unk_1F0[7] = src->unk_1F0[7];
  dst->unk_1F0[8] = src->unk_1F0[8];
  dst->unk_1F0[9] = src->unk_1F0[9];
  dst->unk_1F0[10] = src->unk_1F0[10];
  dst->unk_1F0[11] = src->unk_1F0[11];
  dst->unk_1F0[12] = src->unk_1F0[12];
  dst->unk_1F0[13] = src->unk_1F0[13];
  ((float *) (base + 0x1868))[arg0] = lbl_80564048;
  v[0] = *((Vec *) (((char *) dst) + 0x58));
  v[1] = *((Vec *) (((char *) dst) + 0x64));
  v[2] = *((Vec *) (((char *) dst) + 0x70));
  v[3] = *((Vec *) (((char *) dst) + 0x7C));
  if ((isCameraModeWithSourceState(dst->unk_14) == 0) || ((*((int *) (((char *) src->unk_140) + 0x24))) == 0))
  {
    float t;
    float *dir;
    float *pos;
    dst->unk_14 = 4;
    t = getCameraPitchForModeThunk(4, lbl_80564048);
    dir = (float *) (((char *) dst) + 0xD8);
    pos = (float *) (((char *) dst) + 0xE4);
    v[3].x = pos[0] + (dir[0] * t);
    v[3].y = pos[1] + (dir[1] * t);
    v[3].z = pos[2] + (dir[2] * t);
    v[2] = *((Vec *) dir);
    v[1].y = lbl_8056404C;
    v[1].x = lbl_80564048;
    v[1].z = lbl_80564048;
    PSVECCrossProduct(&v[1], &v[2], &v[0]);
    PSVECNormalize(&v[0], &v[0]);
    PSVECCrossProduct(&v[2], &v[0], &v[1]);
    PSVECNormalize(&v[1], &v[1]);
  }
  v_right = *((Vec *) (((char *) dst) + 0xC0));
  v_up.x = lbl_80564048;
  v_up.y = lbl_8056404C;
  v_up.z = lbl_80564048;
  v_fwd = *((Vec *) (((char *) dst) + 0xD8));
  v_pos = *((Vec *) (((char *) dst) + 0xE4));
  if (((lbl_8056404C - ((float *) (((char *) dst) + 0xD8))[1]) < lbl_80564064) != 0)
  {
    v_fwd.x = lbl_80564048;
    v_fwd.y = lbl_80564048;
    v_fwd.z = lbl_8056404C;
  }
  PSVECCrossProduct(&v_up, &v_fwd, &v_right);
  PSVECNormalize(&v_right, &v_right);
  PSVECCrossProduct(&v_right, &v_up, &v_fwd);
  PSVECNormalize(&v_fwd, &v_fwd);
  invalidateIndex((int *) (((char *) dst) + 0x1EC));
  input.x = lbl_80564068 * lbl_802FA818[3];
  input.y = lbl_80564068 * lbl_802FA818[4];
  input.z = lbl_80564068 * lbl_802FA818[5];
  axis.x = (*((float *) (((char *) src->unk_140) + 0x5E4))) * lbl_802FA818[0];
  axis.y = lbl_802FA818[1] * (*((float *) (((char *) src->unk_140) + 0x5E4)));
  axis.z = lbl_802FA818[2] * (*((float *) (((char *) src->unk_140) + 0x5E4)));
  mag = PSVECMag(&input);
  if (mag > lbl_8056406C)
  {
    float inv = lbl_8056404C / mag;
    float y = inv * input.y;
    float x = inv * input.x;
    float z = inv * input.z;
    float s = (float) sin(mag);
    float c = (float) cos(mag);
    float t = lbl_8056404C - c;
    rot[0][0] = c + ((t * x) * x);
    rot[0][1] = ((t * x) * y) + (s * z);
    rot[0][2] = ((t * x) * z) - (s * y);
    rot[1][0] = ((t * x) * y) - (s * z);
    rot[1][1] = c + ((t * y) * y);
    rot[1][2] = ((t * y) * z) + (s * x);
    rot[2][0] = ((t * x) * z) + (s * y);
    rot[2][1] = ((t * y) * z) - (s * x);
    rot[2][2] = c + ((t * z) * z);
  }
  else
  {
    rot[0][0] = lbl_8056404C; rot[0][1] = lbl_80564048; rot[0][2] = lbl_80564048;
    rot[1][0] = lbl_80564048; rot[1][1] = lbl_8056404C; rot[1][2] = lbl_80564048;
    rot[2][0] = lbl_80564048; rot[2][1] = lbl_80564048; rot[2][2] = lbl_8056404C;
  }
  target = (((char *) base) + 0x17A8) + (arg0 * 0x30);
  transformPoint(((char *) target) + 0x24, &axis, &v_right);
  mat33Mul(target, rot, &v_right);
  trans[0][0] = v[0].x; trans[0][1] = v[0].y; trans[0][2] = v[0].z;
  trans[1][0] = v[1].x; trans[1][1] = v[1].y; trans[1][2] = v[1].z;
  trans[2][0] = v[2].x; trans[2][1] = v[2].y; trans[2][2] = v[2].z;
  transpose3x3Matrix(trans);
  mat33Mul(target, target, trans);
  transformVecByMatrix(((char *) target) + 0x24, ((char *) target) + 0x24, &v[0]);
  setupCameraBlendRecord(((char *) src) + 0x58, rot, src->unk_BC, lbl_80564068 * lbl_802FA818[6], lbl_80564060, arg0, 0x22);
}
/* Return a camera blend's interpolation factor (elapsed / duration), or -1.0f if it is inactive. */
float getCameraBlendFactor(int blendIndex) {
    volatile unsigned char *blends = (volatile unsigned char *)&gCameraBlends;
    int byteOffset = blendIndex * 0x50;
    if (blends[byteOffset] != 0) {
        struct CameraBlend *blend = (struct CameraBlend *)((unsigned char *)blends + byteOffset);
        return (gBlendTime - blend->startTime) / blend->duration;
    }
    return BLEND_NONE;
}

/* Resets the camera table: record count (cameraEntryCount), the "rddefault" camera
   (rddefaultCameraEntry) and the "house" camera (houseCameraEntry) all back to zero. */
/* Resets the camera entry table: zeroes the record count (cameraEntryCount) and the special "rddefault" and "house" camera entry indices. */ void clearCameraEntryTable(void) {
    cameraEntryCount = 0;
    rddefaultCameraEntry = 0;
    houseCameraEntry = 0;
}

extern char racedayCameraName;
extern char namedcamCameraName[], defNameString[];
#pragma push
#pragma dont_inline on
#pragma cplusplus on
/* Special camera node handler for the value file: matches the node's name
 * against "raceday", "house" and "namedcam", registering a camera entry with
 * the matching default name. Returns 1 when recognized; the caller logs
 * unknown nodes when it returns 0. */
extern "C" int registerSpecialCameraNode(void *camera) {
    class NameGetter {
    public:
        virtual char *getName();
    };
    char *name;

    name = ((NameGetter *)camera)->getName();
    if (stricmp(name, &racedayCameraName) == 0) {
        registerCameraEntry(camera, *(int *)&rddefaultNamePtr);
        goto done;
    }
    name = ((NameGetter *)camera)->getName();
    if (stricmp(name, &houseCameraName) == 0) {
        registerCameraEntry(camera, (int)&houseCameraName);
        goto done;
    }
    name = ((NameGetter *)camera)->getName();
    if (stricmp(name, namedcamCameraName) == 0) {
        registerCameraEntry(camera, (int)defNameString);
        goto done;
    }
    return 0;
done:
    return 1;
}
#pragma cplusplus off
#pragma pop

extern float lbl_80564070, lbl_80564074;
extern int sprintf(char*, const char*, ...);
extern char *strcpy(char*, const char*);
#pragma push
#pragma scheduling 603
void fn_80277828(void)
{
  register struct CameraEntry *entry;
  register int i;
  register int one;
  register int zero;
  zero = 0;
  one = 1;
  ((struct CameraEntry *) lbl_8049FE98)->rot[0][0] = 1.0f;
  ((struct CameraEntry *) lbl_8049FE98)->rot[0][1] = 0.0f;
  ((struct CameraEntry *) lbl_8049FE98)->rot[0][2] = 0.0f;
  ((struct CameraEntry *) lbl_8049FE98)->rot[1][0] = 0.0f;
  ((struct CameraEntry *) lbl_8049FE98)->rot[1][1] = 1.0f;
  ((struct CameraEntry *) lbl_8049FE98)->rot[1][2] = 0.0f;
  ((struct CameraEntry *) lbl_8049FE98)->rot[2][0] = 0.0f;
  ((struct CameraEntry *) lbl_8049FE98)->rot[2][1] = 0.0f;
  ((struct CameraEntry *) lbl_8049FE98)->rot[2][2] = 1.0f;
  ((struct CameraEntry *) lbl_8049FE98)->pos[0] = 0.0f;
  ((struct CameraEntry *) lbl_8049FE98)->pos[1] = 0.0f;
  ((struct CameraEntry *) lbl_8049FE98)->pos[2] = 0.0f;
  ((struct CameraEntry *) lbl_8049FE98)->fov = 1.5707964f;
  ((struct CameraEntry *) lbl_8049FE98)->name[0] = zero;
  ((struct CameraEntry *) lbl_8049FE98)->inUse = one;
  if (rddefaultCameraEntry == 0)
  {
    char *fmt = *((char **) (&rddefaultNamePtr));
    i = cameraEntryCount;
    entry = ((struct CameraEntry *) (&cameraEntryTable)) + i;
    entry->rot[0][0] = 1.0f;
    entry->rot[0][1] = 0.0f;
    entry->rot[0][2] = 0.0f;
    entry->rot[1][0] = 0.0f;
    entry->rot[1][1] = 1.0f;
    entry->rot[1][2] = 0.0f;
    entry->rot[2][0] = 0.0f;
    entry->rot[2][1] = 0.0f;
    entry->rot[2][2] = 1.0f;
    entry->pos[0] = 0.0f;
    entry->pos[1] = 0.0f;
    entry->pos[2] = 0.0f;
    entry->fov = 1.5707964f;
    ((volatile char *) entry->name)[0] = zero;
    cameraEntryCount = i + 1;
    rddefaultCameraEntry = (int) entry;
    entry->inUse = one;
    sprintf(entry->name, fmt);
  }
  entry = (struct CameraEntry *) houseCameraEntry;
  if (entry == 0)
  {
    i = cameraEntryCount;
    entry = ((struct CameraEntry *) (&cameraEntryTable)) + i;
    houseCameraEntry = (int) entry;
    cameraEntryCount = i + 1;
    *(volatile unsigned char *)&entry->inUse = 1;
    *(volatile float *)&entry->fov = *(volatile float *)&lbl_80564074;
    strcpy(((struct CameraEntry *) houseCameraEntry)->name, &houseCameraName);
  }
}
#pragma pop
int getCameraEntryTransform(void *name, void *outCamera, float *outFov) {
    /* Look up the named camera record and copy its rotation matrix, position
     * vector and field of view into the caller's outputs; return whether it was found. */
    struct CameraRot { float m[3][3]; };
    struct CameraPos { float p[3]; };
    struct CameraEntry *entry = (struct CameraEntry *)findCameraEntryByName(name);
    if (entry != 0) {
        *(struct CameraRot *)outCamera = *(struct CameraRot *)((unsigned char *)entry + 4);
        *(struct CameraPos *)((unsigned char *)outCamera + 0x24) = *(struct CameraPos *)((unsigned char *)entry + 0x28);
        *outFov = entry->fov;
        return 1;
    }
    return 0;
}

#pragma use_lmw_stmw off
#pragma processor 750
void fn_80277A14(void *arg0, int arg1) {
    struct Mat3 { float m[9]; };
    struct Vec3 { float v[3]; };
    struct CamPose { struct Mat3 rot; struct Vec3 pos; };
    struct CamRec {
        unsigned char pad0[0x10];
        int f10;
        int f14;
        unsigned char pad18[0x8];
        int f20;
        int f24;
        unsigned char pad28[0x30];
        unsigned char f58[0x64];
        float fBC;
        unsigned char padC0[0x80];
        void *f140;
        unsigned char pad144[0xE4];
    };
    extern float lbl_804A15C0[];
    extern struct CamRec lbl_804A0C60[];
    extern float lbl_80564048;
    extern float lbl_80564078;
    extern float negativeOneF;
    extern float lbl_8056409C;
    extern float PSVECMag(void *);
    extern double atan(double);
    extern double cos(double);
    extern double sin(double);
    extern void buildEulerRotationMatrix(void *, const void *);
    extern void mat33Mul(void *, void *, void *);
    extern void buildTipsViewMatrix(void *, void *);
    extern double __ieee754_tan(double);
    extern double atan2Thunk(double, double);
    extern int getActiveRacerCount(void);
    extern void *getRegisteredObject(int);
    extern int modeTimerPastIntro(void);
    extern float queryGroundHeight(float, float);
    extern void updateCameraPerFrameThunk(void *, signed char *, int);
    extern void fn_8026E22C(void *, void *, void *, float);
    extern void buildLookAtMatrixCore(void *, void *, void *, void *, float);
    extern float getCameraBlendFactor(int);

    signed char sp8;
    struct CamPose spC0;
    struct CamPose camPose;
    float sp6C[9];
    float sp48[9];
    float sp3C[3];
    float sp30[3];
    float sp24[3];
    float sp18[3];
    float spC[3];
    #define sp90 camPose.rot.m
    #define spB4 camPose.pos.v

    float *cam = (float *)arg0;
    void *truck;
    float *vel;
    float f0, f1, f2, f3, f4, f5, f6, f7;
    float f29, f30, f31;

    lbl_804A0C60[arg1].f20 = lbl_804A0C60[arg1].f24;
    lbl_804A0C60[arg1].f10 = lbl_804A0C60[arg1].f14;
    lbl_804A0C60[arg1].f140 = getRegisteredObject(lbl_804A0C60[arg1].f20);
    sp8 = 0;
    updateCameraPerFrameThunk(&lbl_804A0C60[arg1], &sp8, arg1);
    if (modeTimerPastIntro() != 0) {
        buildTipsViewMatrix((char *)arg0 + 0x58, (char *)arg0 + 0xBC);
        return;
    }

    f1 = ((float (*)(int))getCameraBlendFactor)(arg1);
    f2 = 1.0f;
    f2 = (f2 < f1) ? f2 : f1;
    f2 = (f2 > 0.0f) ? f2 : 0.0f;
    if (f2 < -1.0f) {
        f31 = -1.0f;
    } else if (f2 > 1.0f) {
        f31 = 1.0f;
    } else if (f2 > 0.0f) {
        f31 = f2 * ((-2.0f * f2) * f2) + (3.0f * f2) * f2;
    } else {
        f31 = f2 * ((-2.0f * f2) * f2) - (3.0f * f2) * f2;
    }

    spB4[0] = cam[0x39];
    spB4[1] = cam[0x3A];
    spB4[2] = cam[0x3B];

    {
    float z = cam[0x38];
    float x = cam[0x36];
    f30 = (float)atan2Thunk(x, z);
    }
    {
    float *rot = sp90;
    float c = (float)cos(f30);
    f4 = (float)sin(f30);
    sp90[0] = c; sp90[1] = 0.0f; sp90[2] = -f4;
    sp90[3] = 0.0f; sp90[4] = 1.0f; sp90[5] = 0.0f;
    sp90[6] = f4; sp90[7] = 0.0f; sp90[8] = c;

    sp3C[0] = 0.0f;
    sp3C[1] = f31 * lbl_80564078;
    sp3C[2] = 0.0f;
    buildEulerRotationMatrix(sp6C, sp3C);
    mat33Mul(rot, sp6C, rot);

    sp30[0] = 0.2617994f;
    sp30[1] = 0.0f;
    sp30[2] = 0.0f;
    buildEulerRotationMatrix(sp48, sp30);
    mat33Mul(rot, sp48, rot);
    }

    sp24[0] = 0.0f;
    sp24[1] = 0.0f;
    sp24[2] = -8.0f;
    if (spC == sp24) {
        float m3 = sp90[3];
        float m0 = sp90[0];
        float m1 = sp90[1];
        float m4 = sp90[4];
        float m2 = sp90[2];
        float m5 = sp90[5];
        float m6 = sp90[6];
        float m7 = sp90[7];
        float m8 = sp90[8];
        float x = sp24[0];
        float y = sp24[1];
        float z = sp24[2];
        spC[0] = z * m6 + (x * m0 + y * m3);
        spC[1] = z * m7 + (x * m1 + y * m4);
        spC[2] = z * m8 + (x * m2 + y * m5);
    } else {
        float m3 = sp90[3];
        float m0 = sp90[0];
        float m1 = sp90[1];
        float m4 = sp90[4];
        float m2 = sp90[2];
        float m5 = sp90[5];
        float m6 = sp90[6];
        float m7 = sp90[7];
        float m8 = sp90[8];
        float x = sp24[0];
        float y = sp24[1];
        float z = sp24[2];
        spC[0] = z * m6 + (x * m0 + y * m3);
        spC[1] = z * m7 + (x * m1 + y * m4);
        spC[2] = z * m8 + (x * m2 + y * m5);
    }

    spB4[0] += spC[0];
    spB4[1] += spC[1];
    spB4[2] += spC[2];

    {
    float pitch;
    float fov;
    vel = (float *)((char *)*(void **)((char *)arg0 + 0x140) + 0x118);
    f1 = PSVECMag(vel);
    f0 = 1.0f;
    f0 = (f0 > f1) ? f0 : f1;
    pitch = vel[1] / f0;
    truck = *(void **)((char *)arg0 + 0x140);
    if (*(int *)((char *)truck + 0x2620) == 0 && vel[1] < 0.0f) {
        f0 = ((-(cam[0x3A] - queryGroundHeight(cam[0x39], cam[0x3B])) / vel[1]) - pitch) / (lbl_80564048 - pitch);
        f3 = 1.0f;
        f3 = (f3 < f0) ? f3 : f0;
        f3 = (f3 > 0.0f) ? f3 : 0.0f;
        pitch = 1.25f + f3 * negativeOneF;
    }

    f7 = lbl_804A15C0[arg1];
    f6 = pitch - f7;
    f5 = f7 + 0.1f * f6;
    f4 = 8.0f * f5;
    lbl_804A15C0[arg1] = f5;
    f3 = 0.65f * f4;
    spB4[1] += f3;
    f0 = 4.0f + queryGroundHeight(spB4[0], spB4[2]);
    spB4[1] = (spB4[1] > f0) ? spB4[1] : f0;

    sp18[0] = 0.0f;
    sp18[1] = 1.0f;
    sp18[2] = 0.0f;
    buildLookAtMatrixCore(sp90, spB4, (char *)arg0 + 0xE4, sp18, 0.0f);

    fov = 1.0471976f;
    fn_8026E22C(&spC0, lbl_804A0C60[arg1].f58, sp90, f31);
    f1 = lbl_804A0C60[arg1].fBC;
    fov = f1 + f31 * (fov - f1);
    if (getActiveRacerCount() == 2) {
        f3 = f31 * lbl_8056409C;
        f1 = fov / 2.0f;
        fov = 1.0f + f3;
        fov = 2.0f * (float)atan(fov * (float)__ieee754_tan(f1));
    }

    ((struct CamPose *)((char *)arg0 + 0x58))->rot = spC0.rot;
    ((struct CamPose *)((char *)arg0 + 0x58))->pos = spC0.pos;
    *(float *)((char *)arg0 + 0xBC) = fov;
    }
}

#pragma cplusplus on
/* Fills a CameraEntry record from a camera object's named float parameters and its name string. */ extern "C" void initCameraEntryFromConfig(void *entry, void *camera, int entryIndex) {
    /* Initialize a camera/entry record by reading named float fields and a name string from a config object. */
    class FloatDummy {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual float get(const char *);
    };
    class NameDummy {
    public:
        virtual void n0();
        virtual void n1();
        virtual void n2();
        virtual void n3();
        virtual char *getName(const char *, const char *);
    };
    extern unsigned char lbl_80347378[];
    extern unsigned char lbl_8055C658;
    extern char lbl_8055C65C;
    FloatDummy *config = (FloatDummy *)camera;
    char *entryName;

    *(float *)((char *)entry + 0x28) = config->get((char *)lbl_80347378 + 0x178);
    *(float *)((char *)entry + 0x2C) = config->get((char *)lbl_80347378 + 0x184);
    *(float *)((char *)entry + 0x30) = config->get((char *)lbl_80347378 + 0x190);
    *(float *)((char *)entry + 0x04) = config->get((char *)lbl_80347378 + 0x19C);
    *(float *)((char *)entry + 0x08) = config->get((char *)lbl_80347378 + 0x1A8);
    *(float *)((char *)entry + 0x0C) = config->get((char *)lbl_80347378 + 0x1B4);
    *(float *)((char *)entry + 0x10) = config->get((char *)lbl_80347378 + 0x1C0);
    *(float *)((char *)entry + 0x14) = config->get((char *)lbl_80347378 + 0x1CC);
    *(float *)((char *)entry + 0x18) = config->get((char *)lbl_80347378 + 0x1D8);
    *(float *)((char *)entry + 0x1C) = config->get((char *)lbl_80347378 + 0x1E4);
    *(float *)((char *)entry + 0x20) = config->get((char *)lbl_80347378 + 0x1F0);
    *(float *)((char *)entry + 0x24) = config->get((char *)lbl_80347378 + 0x1FC);
    *(float *)((char *)entry + 0x34) = config->get((char *)&lbl_8055C658);
    entryName = ((NameDummy *)camera)->getName(&cameraNameKey, &lbl_8055C65C);
    strncpy((char *)entry + 0x38, entryName, 0x10);
    *(unsigned char *)entry = 1;
}
#pragma cplusplus reset

#pragma cplusplus on
struct Fn80277F84Dummy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual char *v6(const char *, const char *); virtual void v7(); virtual void v8();
    virtual float v9(const char *);
};
#pragma cplusplus reset
