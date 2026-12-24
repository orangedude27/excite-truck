// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct { float x, y, z; } Vec801BD;
static inline void Vec801BD_Copy(Vec801BD *dst, const Vec801BD *src) {
    float x = src->x, y = src->y, z = src->z;
    dst->x = x; dst->y = y; dst->z = z;
}
typedef struct { float x, y, z, w; } Vec4;
typedef Vec4 V4_801BDA74;
extern float massPosBound;
__declspec(section ".sdata") extern char csListTag[];
__declspec(section ".sdata") extern char ccListTag[];
__declspec(section ".sdata") extern char cxListTag[];
__declspec(section ".sdata") extern char aListTag[];
extern float massPosBoundHi;
extern int csRecords;
extern int ccRecords;
extern int massRecords, vehicleSlotIndex, vehicleSlotCapacity, vehicleSlotFlags, cxBuffer;
extern int freeNewArrayBlock(int);

/* The per-vehicle simulation pools built by initializeVehiclePools (8 vehicles): one block
 * per list from the ring-buffer allocator, every list indexed by slot.  The
 * names are the game's own allocation tags ("masslist", "cslist", ...). */
/* Returns 1 when all three components of a mass position lie within +/-100000, else 0; carPostUpdate uses it to detect illegal mass positions. */ int isMassPositionValid(float *pos) {
    /* Return 1 if all three components are within the finite bounds
       [-100000, 100000], else 0. */
    int result = 0;
    if (pos[0] >= massPosBound && pos[0] <= massPosBoundHi &&
        pos[1] >= massPosBound && pos[1] <= massPosBoundHi &&
        pos[2] >= massPosBound && pos[2] <= massPosBoundHi) {
        result = 1;
    }
    return result;
}

#pragma push
#pragma scheduling invalid_target
/* Allocates the five per-vehicle simulation pools (mass, cs, cc, cx and a lists)
 * for vehicleCount slots, records the slot capacity, resets the slot index and
 * marks the vehicle system ready. */
void initializeVehiclePools(int vehicleCount) {
    extern signed char vehiclePoolsReady;
    extern char massListTag[], csListTag[], ccListTag[], cxListTag[], aListTag[];
    extern void massListElementCtor(void), csListElementCtor(void), ccListElementCtor(void);
    extern void *operatorNewArray(int, const char *);
    extern void *constructNewArray(void *, void (*)(void), int, int, int);
    int slotCount;
    void *block;

    vehicleSlotCapacity = vehicleCount; /* poolCapacity */
    vehicleSlotIndex = 0; /* poolIndex */
    /* The mass/cs/cc records are built element by element inside a raw block; the
     * allocator header sits 0x10 below the data the pool points at. */
    block = operatorNewArray(vehicleCount * 0xB0 + 0x10, massListTag);
    massRecords = (int)constructNewArray(block, massListElementCtor, 0, 0xB0, vehicleCount); /* massList */
    slotCount = vehicleSlotCapacity;
    block = operatorNewArray(slotCount * 0x1F0 + 0x10, csListTag);
    csRecords = (int)constructNewArray(block, csListElementCtor, 0, 0x1F0, slotCount); /* csList */
    slotCount = vehicleSlotCapacity;
    block = operatorNewArray(slotCount * 0x190 + 0x10, ccListTag);
    ccRecords = (int)constructNewArray(block, ccListElementCtor, 0, 0x190, slotCount); /* ccList */
    /* The cx and a lists are plain buffers, no per-element construction. */
    cxBuffer = (int)operatorNewArray(vehicleSlotCapacity * 0x14, cxListTag); /* cxList */
    vehicleSlotFlags = (int)operatorNewArray(vehicleSlotCapacity, aListTag); /* aList */
    vehiclePoolsReady = 1;
}
#pragma pop
/* Per-element constructor callback of the ccList pool (0x190-byte wheel/collision
 * records): constructNewArray calls it for each element and it does nothing. */
void ccListElementCtor(void) {
}

/* Per-element constructor callback of the csList pool (0x1F0-byte orientation
 * records): constructNewArray calls it for each element and it does nothing. */
void csListElementCtor(void) {
}

/* Per-element constructor callback of the massList pool (0xB0-byte body records):
 * constructNewArray calls it for each element and it does nothing. */
void massListElementCtor(void) {
}

/* Releases the per-vehicle simulation pools initializeVehiclePools allocated: the mass, cs
 * and cc lists were carved out of allocator blocks whose header sits 0x10 below
 * the data, while the cx and a lists are plain buffers.  Clears the mass list
 * pointer, the slot index and the pool capacity. */
/* Frees the five per-vehicle simulation pools (mass/cs/cc allocator blocks, cx/a buffers) and resets the slot index and capacity. */ void destroyVehiclePools(void) {
    if (massRecords != 0) { /* massList */
        freeNewArrayBlock(massRecords - 0x10);
    }
    if (csRecords != 0) { /* csList */
        freeNewArrayBlock(csRecords - 0x10);
    }
    if (ccRecords != 0) { /* ccList */
        freeNewArrayBlock(ccRecords - 0x10);
    }
    freeNewArrayBlock(cxBuffer); /* cxList */
    freeNewArrayBlock(vehicleSlotFlags); /* aList */
    massRecords = 0; /* massList */
    vehicleSlotIndex = 0; /* poolIndex */
    vehicleSlotCapacity = 0; /* poolCapacity */
}

extern void *memset(void *, int, unsigned long);
extern double cos(double);
extern double sin(double);
extern void invalidateIndex(void *);
extern void initVehicleParamsDefaults(void *);
extern void initVehicleMassRecords(int, float *);
extern int vehicleSlotIndex, massRecords, csRecords, ccRecords, cxBuffer;
extern float lbl_80562838, lbl_8056283C, lbl_8056284C, lbl_80562850, lbl_80562854;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling 603
/* Take the next vehicle slot, clear its mass/cs/cc/cx records, write default
 * spawn position/orientation, and init the mass records from default params. */
void initVehicleSlot(void) {
    int idx = vehicleSlotIndex;
    float *massRec;
    float *csRec;
    void *ccRec;
    void *cxRec;
    Vec4 pos, vel, angVel, acc;
    Vec4 quat, matRowX, matRowY, matRowZ, zeroVec, zeroVec2, zeroVec3;
    float params[78];
    float angle;
    float cosHalf;
    float sinHalf;

    vehicleSlotIndex = idx + 1;
    massRec = (float *)(massRecords + (idx * 0xB0));
    csRec = (float *)(csRecords + (idx * 0x1F0));
    ccRec = (void *)(ccRecords + (idx * 0x190));
    cxRec = (void *)(cxBuffer + (idx * 0x14));
    memset(massRec, 0, 0xB0);
    memset(csRec, 0, 0x1F0);
    memset(ccRec, 0, 0x190);
    memset(cxRec, 0, 0x14);
    invalidateIndex(cxRec);

    pos.x = 0.0f; pos.y = 2.0f; pos.z = 0.0f;
    massRec[0] = pos.x; massRec[1] = pos.y; massRec[2] = pos.z; massRec[3] = pos.w;
    vel.x = 0.0f; vel.y = 0.0f; vel.z = 0.0f;
    massRec[0x14] = vel.x; massRec[0x15] = vel.y; massRec[0x16] = vel.z; massRec[0x17] = vel.w;
    angVel.x = 0.0f; angVel.y = 0.0f; angVel.z = 0.0001f;
    massRec[0x18] = angVel.x; massRec[0x19] = angVel.y; massRec[0x1a] = angVel.z; massRec[0x1b] = angVel.w;
    acc.x = 0.0f; acc.y = 0.0f; acc.z = 0.0f;
    massRec[0x28] = acc.x; massRec[0x29] = acc.y; massRec[0x2a] = acc.z; massRec[0x2b] = acc.w;

    angle = 0.0f;
    cosHalf = (float)cos(0.5f * angle);
    sinHalf = (float)sin(0.5f * angle);
    quat.x = 0.0f; quat.y = 0.0f; quat.z = sinHalf; quat.w = cosHalf;
    massRec[0x10] = quat.x; massRec[0x11] = quat.y; massRec[0x12] = quat.z; massRec[0x13] = quat.w;

    matRowX.x = 1.0f; matRowX.y = 0.0f; matRowX.z = 0.0f;
    massRec[4] = matRowX.x; massRec[5] = matRowX.y; massRec[6] = matRowX.z; massRec[7] = matRowX.w;
    matRowY.x = 0.0f; matRowY.y = 1.0f; matRowY.z = 0.0f;
    massRec[8] = matRowY.x; massRec[9] = matRowY.y; massRec[10] = matRowY.z; massRec[11] = matRowY.w;
    matRowZ.x = 0.0f; matRowZ.y = 0.0f; matRowZ.z = 1.0f;
    massRec[12] = matRowZ.x; massRec[13] = matRowZ.y; massRec[14] = matRowZ.z; massRec[15] = matRowZ.w;

    zeroVec.x = 0.0f; zeroVec.y = 0.0f; zeroVec.z = 0.0f; zeroVec.w = 0.0f;
    csRec[0x64] = zeroVec.x; csRec[0x65] = zeroVec.y; csRec[0x66] = zeroVec.z; csRec[0x67] = zeroVec.w;
    zeroVec2.x = 0.0f; zeroVec2.y = 0.0f; zeroVec2.z = 0.0f; zeroVec2.w = 0.0f;
    csRec[0x68] = zeroVec2.x; csRec[0x69] = zeroVec2.y; csRec[0x6a] = zeroVec2.z; csRec[0x6b] = zeroVec2.w;
    zeroVec3.x = 0.0f; zeroVec3.y = 0.0f; zeroVec3.z = 0.0f; zeroVec3.w = 0.0f;
    csRec[0xC] = zeroVec3.x; csRec[0xD] = zeroVec3.y; csRec[0xE] = zeroVec3.z; csRec[0xF] = zeroVec3.w;

    initVehicleParamsDefaults(params);
    initVehicleMassRecords(idx, params);
}
#pragma pop
/* Alias of fn_80279D40: fill the 0x138-byte vehicle parameter block `params`
 * with its default values.  MWCC tail-calls the shared filler, so the block
 * pointer is handed straight over in r3 (the filler's second argument is
 * unused). */
void initVehicleParamsDefaults(void *params) {
    fn_80279D40(params);
}

extern const float lbl_80562840, lbl_80562858, lbl_8056285C, lbl_80562860, lbl_80562864, lbl_80562868, lbl_8056286C, lbl_80562870, lbl_80562874, lbl_80562878, lbl_8056287C, lbl_80562880, lbl_80562884, lbl_80562888, lbl_8056288C, lbl_80562890, lbl_80562894, lbl_80562898, lbl_8056289C, lbl_805628A0;
extern char lbl_8055E7A0_c[];
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling 603
void initVehicleMassRecords(int idx, float *p)
{
int __repair_literal;

  float *o30 = (float *) (massRecords + (idx * 0xB0));
  float *o28 = (float *) (ccRecords + (idx * 0x190));
  float stk[96];
  float f1;
  float f2;
  float __repair_f2_2;
  float f4;
  float f5;
  float f6;
  float f7;
  float f8;
  float f9;
  float f10;
  float f11;
  float f19;
  float f12;
  float *s = stk;
  float f13;
  float f20;
  int i;
  ((char *) vehicleSlotFlags)[idx] = 0;
  f2 = p[1]; f6 = p[2]; f7 = p[3]; f8 = p[0];
  f9 = 1.0f / f2; f10 = 1.0f / f6; f11 = 1.0f / f7; f1 = 1.0f / f8;
  o30[28] = f2; o30[29] = f6; o30[30] = f7; o30[31] = f8;
  o30[32] = f9; o30[33] = f10; o28[16] = lbl_8056285C; o30[34] = f11;
  o30[35] = f1; o28[17] = lbl_8056285C; o28[18] = lbl_8056285C; o28[19] = lbl_8056285C;
  o28[20] = lbl_80562858; o28[21] = lbl_80562858; o28[22] = lbl_80562858;
  s[92] = f2; s[93] = f6; s[94] = f7; s[95] = f8;
  s[88] = f9; s[89] = f10; s[90] = f11; s[91] = f1;
  s[84] = lbl_8056285C; s[85] = lbl_8056285C; s[86] = lbl_8056285C; s[87] = lbl_8056285C;
  s[80] = lbl_80562858; s[81] = lbl_80562858; s[82] = lbl_80562858; s[83] = lbl_80562858;
  o28[23] = lbl_80562858;
  for (i = 0; i < 4; i += 2)
  {
    s[76] = lbl_80562860 * ((i & 1) ? (1.0f) : (-1.0f));
    s[78] = lbl_80562868 * ((i & 2) ? (-1.0f) : (1.0f));
    s[77] = lbl_80562864 - 0.0f;
__repair_literal = 4;

    o28[(i * __repair_literal) + 0] = s[76];
    o28[(i * 4) + 1] = s[77];
    o28[((i & 0xFFFF) * 4) + 2] = s[78];
    o28[(i * 4) + 3] = s[79];
    s[76] = lbl_80562860 * (((i + 1) & 1) ? (1.0f) : (-1.0f));
    s[77] = lbl_80562864 - 0.0f;
    s[78] = lbl_80562868 * (((i + 1) & 2) ? (-1.0f) : (1.0f));
    o28[(i * 4) + 4] = s[76];
    o28[(i * 4) + 5] = s[77];
    o28[(i * 4) + 6] = s[78];
    o28[(i * 4) + 7] = s[79];
  }

  f10 = (float) sin(p[74]);
  f12 = lbl_8056286C; f13 = lbl_80562870;
  f7 = -f12; f6 = -f13;
  f19 = lbl_80562874 * (0.5f * p[10]);
  o28[72] = f10; o28[73] = f10; o28[74] = 0.0f; o28[75] = 0.0f;
  o28[76] = f12; o28[77] = f7; o28[78] = f13; o28[79] = f6;
  f4 = p[71]; f2 = p[72];
  f9 = f4 * f2; f11 = f2 * (1.0f - f4);
  __repair_f2_2 = p[8] - p[9];
  o28[80] = 0.0f;
  o28[81] = 0.0f;
  o28[82] = 0.0f; o28[83] = 0.0f;
  o28[84] = 0.0f; o28[85] = 0.0f; o28[86] = 0.5f; o28[87] = 0.5f;
  o28[24] = f19; o28[25] = 0.0f; o28[26] = 0.0f;
  s[72] = f10; s[73] = f10; s[74] = 0.0f; s[75] = 0.0f;
  s[68] = f12; s[69] = f7; s[70] = f13; s[71] = -f13;
  s[64] = 0.0f; s[65] = 0.0f; s[66] = 0.0f; s[67] = 0.0f;
  s[60] = 0.0f; s[61] = 0.0f; s[62] = 0.5f; s[63] = 0.5f;
  s[56] = f19; s[57] = 0.0f; s[58] = 0.0f; s[59] = __repair_f2_2;
  o28[27] = __repair_f2_2;
  o28[88] = f9;
  f8 = lbl_80562878 * p[68];
  f13 = lbl_80562884 * f8;
  f10 = p[70];
  f12 = f10 * lbl_80562880;
  f6 = lbl_8056287C * p[69];
  o28[89] = f9;
  f4 = (lbl_80562888 * f10) - f12;
  f7 = (lbl_80562890 * f8) * f6;
  o28[90] = f11;
  f5 = ((lbl_8056288C * f8) - f13) / f4;
  o28[91] = f11;
  s[52] = f9; s[53] = f9; s[54] = f11; s[55] = f11;
  f4 = (((lbl_80562894 * f8) * f6) - f7) / f4;
  s[49] = f5;
  f6 = f13 - (f5 * f12);
  s[51] = f4;
  o28[40] = f6;
  f2 = f7 - (f4 * f12);
  o28[41] = f5; o28[42] = f2; o28[43] = f4; o28[44] = f6; o28[45] = f5; o28[46] = f2;
  s[48] = f6; s[50] = f2;
  o28[47] = f4;
  {
    float *q = p + 32;
    float *dst = o28;
    {
      int i_1;
      i_1 = 0;
      loop_goto_1:
      if ((i_1 + 1) <= 4)
      {
        int lo = (i_1 & 2) == 0;
        int ev = (i_1 & 1) == 0;
        f4 = (lo) ? (p[7]) : (1.0f - p[7]);
        f5 = lbl_80562898 * ((0.5f * f4) * p[0]);
        f2 = (lo) ? (p[4]) : (p[5]);
        f12 = (0.5f * f2) * ((ev) ? (-1.0f) : (1.0f));
        f11 = (lo) ? (1.0f) : (-1.0f);
        f9 = 1.0f - f4;
        dst[0] = f12;
        s[44] = f12;
        s[46] = (p[6] * f9) * f11;
        s[45] = (((q[6] - q[0]) - p[8]) - (f5 / q[1])) - (f5 / q[7]);
        dst[1] = s[45];
        dst[2] = s[46];
        dst[3] = s[47];
        dst += 4;
        q += 9;
          i_1++;
          goto loop_goto_1;
      }

    }
  }
  o28[48] = p[33]; o28[49] = p[42]; o28[50] = p[51]; o28[51] = p[60];
  o28[52] = p[34]; o28[53] = p[43]; o28[54] = p[52]; o28[55] = p[61];
  o28[56] = p[35]; o28[57] = p[44]; o28[58] = p[53]; o28[59] = p[62];
  o28[60] = p[30]; o28[61] = 0.0f; o28[62] = p[31]; o28[63] = 0.0f;
  o28[64] = p[36]; o28[65] = p[45]; o28[66] = p[54]; o28[67] = p[63];
  o28[68] = p[37]; o28[69] = p[46]; o28[70] = p[55]; o28[71] = p[64];
  o28[32] = p[39]; o28[33] = p[48]; o28[34] = p[57]; o28[35] = p[66];
  o28[36] = p[40]; o28[37] = p[49]; o28[38] = p[58]; o28[39] = p[67];
  o28[28] = p[38]; o28[29] = p[47]; o28[30] = p[56]; o28[31] = p[65];
  f6 = p[11];
  f20 = 0.5f * f6;
  f4 = 0.5f * (1.0f - f6);
  f1 = lbl_8056289C; f2 = lbl_805628A0;
  o28[84] = f4; o28[85] = f4; o28[86] = f20; o28[87] = f20;
  o28[92] = f1; o28[93] = 0.0f; o28[94] = 0.0f; o28[95] = f2;
  s[40] = p[33]; s[41] = p[42]; s[42] = p[51]; s[43] = p[60];
  s[36] = p[34]; s[37] = p[43]; s[38] = p[52]; s[39] = p[61];
  s[32] = p[35]; s[33] = p[44]; s[34] = p[53]; s[35] = p[62];
  s[28] = p[30]; s[29] = 0.0f; s[30] = p[31]; s[31] = 0.0f;
  s[24] = p[36]; s[25] = p[45]; s[26] = p[54]; s[27] = p[63];
  s[20] = p[37]; s[21] = p[46]; s[22] = p[55]; s[23] = p[64];
  s[16] = p[39]; s[17] = p[48]; s[18] = p[57]; s[19] = p[66];
  s[12] = p[40]; s[13] = p[49]; s[14] = p[58]; s[15] = p[67];
  s[8] = p[38]; s[9] = p[47]; s[10] = p[56]; s[11] = p[65];
  s[4] = f4; s[5] = f4; s[6] = f20; s[7] = f20;
  s[0] = f1; s[1] = 0.0f; s[2] = 0.0f; s[3] = f2;
}
#pragma pop
extern float lbl_80562838, lbl_8056283C, lbl_80562854;
extern double mslSqrt(float);
extern signed char vehiclePoolsReady;
#pragma scheduling invalid_target
void fn_801BE168(int index, float (*m)[3], const float *a, const float *b) {
    extern int massRecords;
    struct V4 { float x, y, z, w; };
    float t, out[4], q, inv;
    struct V4 pos, quat, la, lb;
    int j, k, i;
    float *o, *dst;
    float m00 = m[0][0], m11 = m[1][1], m22 = m[2][2];
    float *temp;
    float temp2;
    temp2 = *(float *)&m[3][0];
    temp = (float *)(massRecords + index * 0xB0);
    dst = temp;
    pos.x = temp2; pos.y = *(float *)&m[3][1]; pos.z = *(float *)&m[3][2];
    t = m11;
    t += m00;
    t = t + (m22);
    dst[1] = pos.y; dst[2] = pos.z; dst[0] = pos.x; dst[3] = pos.w;
    if (t > 0.0f) {
        q = mslSqrt(1.0f + t);
        inv = 0.5f / q;
        out[3] = 0.5f * q;
        out[0] = inv * (m[1][2] - m[2][1]);
        out[1] = inv * (m[2][0] - m[0][2]);
        out[2] = inv * (m[0][1] - m[1][0]);
    } else {
        o = out;
        i = 0; if (m[1][1] > m[0][0]) i = 1; if (m[2][2] > m[i][i]) i = 2;
        j = (i + 1) % 3; k = (j + 1) % 3;
        q = mslSqrt(1.0f + (m[i][i] - (m[j][j] + m[k][k])));
        inv = 0.5f / q;
        o[i] = 0.5f * q;
        o[3] = inv * (m[j][k] - m[k][j]);
        o[j] = inv * (m[i][j] + m[j][i]);
        o[k] = inv * (m[i][k] + m[k][i]);
    }
    lb.z = b[2]; lb.y = b[1]; lb.x = b[0];
    la.z = a[2]; la.y = a[1]; la.x = a[0];
    quat.w = out[3]; quat.z = -out[2]; quat.y = -out[1]; quat.x = -out[0];
    dst[16] = quat.x; dst[17] = quat.y; dst[18] = quat.z; dst[19] = quat.w;
    dst[20] = la.x; dst[21] = la.y; dst[22] = la.z; dst[23] = la.w;
    dst[24] = lb.x; dst[25] = lb.y; dst[26] = lb.z; dst[27] = lb.w;
}
extern float lbl_805628A4;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_801BE400(int index, float *m, float scale)
{
  float __stage_cmp_float;
  float s[0x70];
  float z = lbl_80562838;
  float *dst = (float *) (massRecords + (index * 0xB0));
  float *p2 = (float *) (csRecords + (index * 0x1F0));
  void *p4 = (void *) (cxBuffer + (2 * ((long) (index * 10))));
  float *p3 = (float *) (ccRecords + (4 * (index * 100)));
  float t;
  float q;
  float inv;
  float f5;
  float f4_2;
  float f3_2;
  float f7_3;
  float f8_3;
  float f9;
  int i;
  int j;
  short k;
  int ctr;
  float *vout;
  float m3;
  float *vin;
  float m1;
  float m2;
  float m0;
  float m4;
  float m6;
  float m7;
  float m5;
  float m8;
  t = m[8] + (m[4] + m[0]);
  dst[2] = m[11]; s[90] = m[9]; dst[0] = m[9];
  s[91] = m[10]; dst[1] = m[10]; s[92] = m[11];
  dst[3] = s[93];
  __stage_cmp_float = z + 1;
  if (t >= __stage_cmp_float)
  {
    q = (float) mslSqrt(lbl_8056283C + t);
    inv = lbl_80562854 / q;
    s[111] = lbl_80562854 * q;
    s[108] = inv * (m[5] - m[7]);
    s[109] = inv * (m[6] - m[2]);
    s[110] = (double) (inv * (m[1] - m[3]));
  }
  else
  {
    float *pi;
    float *pj;
    float *pk;
    float fsum;
    i = 0;
    if ((m[4] - 1) > (m[0] - 1))
    {
      i = 1;
    }
    if (0, m[8] > m[i * 4])
    {
      i = 2;
    }
    j = (i + 1) % 3;
    k = (j + 1) % 3;
    pi = m + (((unsigned long long) i) * 3);
    ;
    pk = m + (k * 3);
    fsum = pj[j] + pk[k];
    q = (float) mslSqrt(lbl_8056283C + (pi[i] - fsum));
    inv = lbl_80562854 / q;
    s[108 + i] = lbl_80562854 * q;
    s[111] = inv * ((m + (((i + 1) % 3) * 3))[k] - ((double) pk[j]));
    s[108 + j] = inv * (pi[j] + (m + (j * 3))[i]);
    s[108 + k] = inv * (pi[k] + pk[i]);
  }
  f7_3 = -s[108]; m6 = m[6]; f8_3 = -s[109]; f9 = -s[110]; m7 = m[7]; m8 = m[8];
  dst[0x11] = f8_3; dst[0x10] = f7_3;
  f5 = m6 * scale; m0 = m[0];
  dst[0x12] = f9;
  ;
  m1 = m[1];
  dst[0x13] = s[111];
  f3_2 = m8 * scale; m2 = m[2];
  dst[0x04] = m0; m3 = m[3];
  dst[0x06] = m2; dst[0x05] = m1; m4 = m[4];
  dst[0x07] = s[25]; m5 = m[5];
  dst[0x08] = m3; dst[0x09] = m4; dst[0x0A] = m5;
  dst[0x0B] = s[21];
  dst[0x0C] = m6; dst[0x0D] = m7; dst[0x0E] = m8; dst[0x0F] = s[17];
  dst[0x28] = z; dst[0x29] = z; dst[0x2A] = z; dst[0x2B] = s[85];
  dst[0x24] = z; dst[0x25] = z; dst[0x26] = z;
  s[86] = f7_3; s[87] = f8_3; s[88] = f9; s[89] = s[111];
  s[84] = z;
  s[83] = z;
  s[82] = z;
  s[80] = z;
  s[79] = z;
  s[78] = z;
  s[24] = m2;
  s[23] = m1;
  s[22] = m0;
  s[20] = m5;
  s[19] = m4;
  s[18] = m3;
  s[16] = m8;
  s[15] = m7;
  s[14] = m6;
  dst[0x27] = s[81];
  s[104] = f5; s[105] = m7 * scale; s[106] = f3_2;
  dst[0x14] = f5; dst[0x15] = m7 * scale; dst[0x16] = m8 * scale; dst[0x17] = s[13];
  dst[0x18] = z; dst[0x19] = z; dst[0x1A] = z; dst[0x1B] = s[77];
  s[70] = p3[0x1C];
  p2[0] = z; p2[1] = z; p2[2] = z; p2[3] = z;
  s[73] = p3[0x1F];
  p2[8] = z; p2[9] = z; p2[10] = z; p2[11] = z;
  s[1] = s[73];
  s[71] = p3[0x1D]; s[72] = p3[0x1E];
  s[0] = s[1];
  p2[4] = z; p2[5] = z;
  s[10] = f5; s[11] = m7 * scale; s[12] = m8 * scale;
  s[74] = z; s[75] = z; s[76] = z;
  s[6] = s[70]; s[7] = s[71]; s[8] = s[72];
  s[100] = s[70]; s[101] = s[71]; s[102] = s[72]; s[103] = s[0];
  s[66] = z; s[67] = z; s[68] = z; s[69] = z;
  s[62] = z; s[63] = z; s[64] = z; s[65] = z;
  s[58] = z; s[59] = z; s[60] = z; s[61] = z;
  p2[6] = z; p2[7] = z;
  p2[0x0C] = scale / s[70];
  s[54] = p2[0x0C];
  p2[0x0D] = scale / s[71];
  s[55] = p2[0x0D];
  s[50] = z; s[51] = z; s[52] = z; s[53] = z;
  p2[0x0E] = scale / s[72];
  s[56] = p2[0x0E];
  p2[0x0F] = scale / s[0];
  p2[0x6B] = z;
  p2[0x6A] = z;
  p2[0x69] = z;
  p2[0x68] = z;
  p2[0x67] = z;
  p2[0x66] = z;
  p2[0x65] = z;
  p2[0x64] = z;
  p2[0x23] = z;
  p2[0x22] = z;
  p2[0x21] = z;
  p2[0x20] = z;
  s[57] = p2[0x0F];
  s[46] = z; s[47] = z; s[48] = z; s[49] = z;
  s[42] = z; s[43] = z; s[44] = z; s[45] = z;
  ctr = 4;
  do
  {
    p2[0x44] = z; p2[0x45] = lbl_8056283C; p2[0x46] = z; p2[0x47] = lbl_805628A4;
    p2[0x54] = z; p2[0x55] = lbl_805628A4; p2[0x56] = z; p2[0x57] = s[37];
    p2[0x34] = z; p2[0x35] = z; p2[0x36] = z; p2[0x37] = s[33];
    p2[0x24] = z; p2[0x25] = z; p2[0x26] = z; p2[0x27] = z;
    s[38] = z; s[39] = lbl_8056283C; s[40] = z; s[41] = lbl_805628A4;
    s[34] = z; s[35] = lbl_805628A4; s[36] = z;
    s[30] = z; s[31] = z; s[32] = z;
    s[26] = z; s[27] = z; s[28] = z; s[29] = z;
    s[97] = p3[0]; s[98] = p3[1]; s[99] = p3[2];
    vout = &s[94]; vin = &s[97];
    if (vout == vin)
    {
      s[94] = (s[99] * m6) + ((s[97] * m0) + (s[98] * m3));
      s[95] = (s[99] * m7) + ((s[97] * m1) + (s[98] * m4));
      s[96] = (s[99] * m8) + ((s[98] * m5) + (s[97] * m2));
    }
    else
    {
      s[94] = (s[99] * m6) + ((s[97] * m0) + (s[98] * m3));
      s[95] = (s[99] * m7) + ((s[97] * m1) + (s[98] * m4));
      s[96] = (s[99] * m8) + ((s[97] * m2) + (s[98] * m5));
    }
    p3 += 4;
    s[94] = s[94] + m[9]; s[95] = s[95] + m[10]; s[96] = s[96] + m[11];
    p2[0x10] = s[94]; p2[0x11] = s[95]; p2[0x12] = s[96]; p2[0x13] = s[5];
    p2 += 4;
    s[2] = s[94]; s[3] = s[95]; s[4] = s[96];
    ctr -= 1;
  }
  while (ctr != 0);
  memset(p4, 0, 0x14);
  invalidateIndex(p4);
  vehiclePoolsReady = 1;
}
#pragma pop

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Copy the current position of wheel/corner `corner` (0..3) of the given vehicle
 * slot's csList record (corner xyz at +0x40, 0x10 bytes per corner) into out. */
void getCornerPosition(int slot, int corner, float *out) {
    float *p;
    float x, y, z;
    p = (float *)(slot * 0x1F0 + csRecords); /* csList */
    p = (float *)((char *)p + corner * 0x10);
    z = p[18];
    y = p[17];
    x = p[16];
    out[0] = x;
    out[1] = y;
    out[2] = z;
}
#pragma opt_propagation on
#pragma scheduling on
#pragma pop
/* Write the base address of the given slot's 0x1F0-byte orientation (cs) record. */ void getCSRecordBase(int slot, int *outRecord) {
    /* Write the base address of the given slot's 0x1F0-byte orientation (cs) record. */
    *outRecord = csRecords + slot * 0x1F0; /* csList */
}

/* Write the base address of the given slot's 0x190-byte wheel (cc) record. */ void getCCRecordBase(int slot, int *outRecord) {
    /* Write the base address of the given slot's 0x190-byte wheel (cc) record. */
    *outRecord = ccRecords + (slot * 0x190); /* ccList */
}

extern float lbl_80562838, lbl_8056283C, lbl_805628A8, lbl_805628AC, lbl_805628B0;
extern float PSVECDotProduct(const void *, const void *);
extern void PSVECNormalize(const void *, void *);
#pragma paired off
#pragma paired_single off
void fn_801BEB44(int i, int j, const float *target, const float *velocity)
{
  unsigned char *base = ((unsigned char *) csRecords) + (62 * (i * 8));
  int off = j * 16;
  unsigned char *p = (((unsigned char *) csRecords) + (i * 0x1F0)) + (j * 16);
  Vec801BD a;
  Vec801BD b;
  Vec801BD diff;
  Vec801BD tmp;
  Vec801BD lerp;
  Vec801BD dead1;
  Vec801BD dead2;
  Vec801BD dead3;
  Vec801BD *tg = (Vec801BD *) target;
  Vec801BD *vel = (Vec801BD *) velocity;
  float d1;
  float d0;
  Vec801BD n;
  float t;
  Vec801BD_Copy(&a, (Vec801BD *) (p + 0x40));
  Vec801BD_Copy(&b, (Vec801BD *) (p + 0x150));
  diff.z = a.z - b.z; diff.y = a.y - b.y; diff.x = a.x - b.x;
  Vec801BD_Copy(&n, (Vec801BD *) (p + 0x110));
  d0 = PSVECDotProduct(&diff, &n);
  tmp.x = a.x - tg->x; tmp.y = a.y - ((Vec801BD *) target)->y; tmp.z = a.z - ((Vec801BD *) target)->z;
  d1 = PSVECDotProduct(&tmp, vel) - d0;
  if (d1 > lbl_805628A8)
  {
    return;
    if (1)
    {
      if (1)
      {
      }
    }
  }
  if (PSVECDotProduct(vel, &n) < lbl_805628AC)
  {
    return;
  }
  t = lbl_805628B0 * (lbl_805628A8 + d1);
  t = (lbl_8056283C < t) ? (lbl_8056283C) : (t);
  t = (t > lbl_80562838) ? (t) : (lbl_80562838);
  lerp.x = ((Vec801BD *) velocity)->x + (t * (n.x - ((Vec801BD *) velocity)->x));
  lerp.y = ((Vec801BD *) velocity)->y + (t * (((0, n.y)) - ((Vec801BD *) velocity)->y));
  lerp.z = ((Vec801BD *) velocity)->z + (t * (n.z - vel->z));
  Vec801BD_Copy(&n, &lerp);
  PSVECNormalize(&n, &n);
  Vec801BD_Copy(&dead1, &b);
  lerp.x = (0, ((Vec801BD *) target)->x + (t * (b.x - ((Vec801BD *) target)->x)));
  lerp.y = ((Vec801BD *) target)->y + (t * (b.y - ((Vec801BD *) target)->y));
  lerp.z = ((Vec801BD *) target)->z + (t * (b.z - ((Vec801BD *) target)->z));
  Vec801BD_Copy(&dead2, &lerp);
  Vec801BD_Copy(&dead3, &b);
  p = base - (-(j * 16));
  Vec801BD_Copy((Vec801BD *) ((base - (-(j * 16))) + 0x150), &lerp);
  *((float *) ((base - (-(j * 16))) + 0x15C)) = *((float *) ((base + off) + (0x24 & 0xFFu)));
  Vec801BD_Copy((Vec801BD *) (p + 0x110), &n);
  *((float *) (p + 0x11C)) = *((float *) (p + 0x14));
}
extern float lbl_80562838;
extern float lbl_8056283C;
extern float lbl_805628A4;
extern int queryGroundFromPoint(int, void *, void *);
extern int massRecords;
extern int csRecords;
extern int ccRecords;
extern int cxBuffer;
extern int vehicleSlotIndex;
void getVehicleRecordArrays(int *outMassRecords, int *outCsRecords, int *outCcRecords, int *outCxBuffer, int *outCount) {
    /* Copy the four global parallel-array base pointers and their element count into the caller's outputs. */
    *outMassRecords = massRecords;
    *outCsRecords = csRecords;
    *outCcRecords = ccRecords;
    *outCxBuffer = cxBuffer;
    *outCount = vehicleSlotIndex;
}

extern char vehicleWorkBuf[];
extern char lbl_80336A60[];
extern int lbl_8055A920;
extern float lbl_805628B4;
extern void *memcpy(void *, const void *, unsigned long);
extern void noopVec3ElementInit(void *);
extern void fn_801BA088(void *, int, int, int);
extern void Abend_Log(const char *, ...);
extern void GXInitLightAttnA_80144B44(void *, float, float, float);
void copyFloatVector4(float *arg0, float *arg1);
void setFloatVector4(void *arg0, float farg0, float farg1, float farg2, float farg3);
void copyVector4(float *arg0, float *arg1);
void GXInitLightAttnA_801BF188(void *arg0, float farg0, float farg1, float farg2);
void copyFloatVector3(void *arg0, void *arg1);
void queryWheelGroundContact(void *arg0, void *arg1, int arg2);
/* CarPostUpdate: for each active car slot, copy its simulation records into a
 * scratch area and run the physics post-step, write the mass/orientation data
 * back unless the slot is flagged, then validate the mass position (logging and
 * resetting the light fields when it is illegal) and refresh the four wheels'
 * ground-contact status, normal and position records. */
void carPostUpdate(void) {
#define workBuf       vehicleWorkBuf  /* scratch copy of one car's mass/cs/cc records */
#define simSlot       lbl_8055A920  /* slot currently handed to the physics step */
#define illegalPosFmt lbl_80336A60  /* "CarPostUpdate: illegal mass position (%f %f %f)" */
#define zeroF         lbl_80562838  /* 0.0f */
#define oneF          lbl_8056283C  /* 1.0f */
    int carSlot;
    char wheelPos4[16], normal4[16], cs4[16], attn2[16], pos4[16], attn1[16];
    float normal[3], wheelPos[3], localAxis[3], massPos[3];
    int groundInfo;
    for (carSlot = 0; carSlot < vehicleSlotIndex; carSlot++) { /* poolIndex */
        char *mass, *cs, *cx;
        memcpy(workBuf, (char *)massRecords + carSlot * 0xB0, 0xB0); /* massList */
        memcpy(workBuf + 0xB0, (char *)csRecords + carSlot * 0x1F0, 0x1F0); /* csList */
        memcpy(workBuf + 0x2A0, (char *)ccRecords + carSlot * 0x190, 0x190); /* ccList */
        simSlot = carSlot;
        fn_801BA088(workBuf, 0, 0xB, 0x2A);
        simSlot = -1;
        if (((unsigned char *)vehicleSlotFlags)[carSlot] == 0) { /* aList */
            memcpy((char *)massRecords + carSlot * 0xB0, workBuf, 0xB0); /* massList */
            memcpy((char *)csRecords + carSlot * 0x1F0, workBuf + 0xB0, 0x1F0); /* csList */
        }
        cx = (char *)cxBuffer + carSlot * 0x14; /* cxList */
        cs = (char *)csRecords + carSlot * 0x1F0; /* csList */
        mass = (char *)massRecords + carSlot * 0xB0; /* massList */
        noopVec3ElementInit(massPos);
        copyFloatVector3(massPos, mass);
        if (((int (*)(float *))isMassPositionValid)(massPos) == 0) {
            Abend_Log(illegalPosFmt, massPos[0], massPos[1], massPos[2]);
            ((void *(*)(void *, void *))copyVector4)(mass, ((void *(*)(void *, float, float, float))GXInitLightAttnA_801BF188)(attn1, zeroF, lbl_805628B4, zeroF));
            ((void *(*)(void *, void *))copyFloatVector4)(mass + 0x40, ((void *(*)(void *, float, float, float, float))setFloatVector4)(pos4, zeroF, zeroF, zeroF, oneF));
            ((void *(*)(void *, void *))copyVector4)(mass + 0x50, ((void *(*)(void *, void *))copyVector4)(mass + 0x60, ((void *(*)(void *, float, float, float))GXInitLightAttnA_801BF188)(attn2, zeroF, zeroF, zeroF)));
            ((void *(*)(void *, void *))copyFloatVector4)(cs, ((void *(*)(void *, void *))copyFloatVector4)(cs + 0x10, ((void *(*)(void *, void *))copyFloatVector4)(cs + 0x20, ((void *(*)(void *, void *))copyFloatVector4)(cs + 0x30, ((void *(*)(void *, float, float, float, float))setFloatVector4)(cs4, zeroF, zeroF, zeroF, zeroF)))));
            copyFloatVector3(massPos, mass);
        }
        noopVec3ElementInit(localAxis);
        copyFloatVector3(localAxis, mass + 0x30);
        {
            char *wheelSrc = cs + 0x40;
            char *infoDst = cx;
            char *normalDst = cs + 0x110;
            int wheel = 0;
            char *posDst = cs + 0x150;
            do {
                noopVec3ElementInit(wheelPos);
                copyFloatVector3(wheelPos, wheelSrc);
                groundInfo = 0xFF;
                GXInitLightAttnA_80144B44(normal, zeroF, oneF, zeroF);
                ((void (*)(void *, void *, void *, void *))queryWheelGroundContact)(wheelPos, normal, cx, &groundInfo);
                ((int *)infoDst)[1] = groundInfo;
                ((void *(*)(void *, void *))copyFloatVector4)(normalDst, ((void *(*)(void *, float, float, float, float))setFloatVector4)(normal4, normal[0], normal[1], normal[2], wheelPos[1]));
                ((void *(*)(void *, void *))copyVector4)(posDst, ((void *(*)(void *, float, float, float))GXInitLightAttnA_801BF188)(wheelPos4, wheelPos[0], wheelPos[1], wheelPos[2]));
                wheel++; wheelSrc += 0x10; infoDst += 4; normalDst += 0x10; posDst += 0x10;
            } while (wheel < 4);
        }
    }
#undef oneF
#undef zeroF
#undef illegalPosFmt
#undef simSlot
#undef workBuf
}

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Query the ground under a wheel; if the raycast fails, default the normal to (0,1,0) and drop the wheel to y = -100. */ void queryWheelGroundContact(void *wheelPos, void *normal, int groundContext) {
    /* If queryGroundFromPoint fails for arg2, output default vector (0,1,0) and set arg0 Y to -100. */
    float d;
    float b;
    float a;

    if (queryGroundFromPoint(groundContext, wheelPos, normal) == 0) {
        a = lbl_80562838;
        b = lbl_8056283C;
        *(float *)normal = a;
        d = lbl_805628A4;
        *(float *)((char *)normal + 4) = b;
        *(float *)((char *)normal + 8) = a;
        *(float *)((char *)wheelPos + 4) = d;
    }
}
#pragma scheduling on
#pragma pop
/* Copy a 4-component float vector from src to dst. */
/* Copy the four float components of src into dst (Vec4 / 16-byte block copy). */ void copyFloatVector4(float *dst, float *src) {
    float w;
    float z;
    float y;
    float x;
    x = src[0];
    y = src[1];
    z = src[2];
    w = src[3];
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
    dst[3] = w;
}

/* Set the four components of a 4-component float vector. */
/* Store the four components x, y, z, w into a 4-component float vector at dst. */ void setFloatVector4(void *dst, float x, float y, float z, float w) {
    ((float *)dst)[0] = x;
    ((float *)dst)[1] = y;
    ((float *)dst)[2] = z;
    ((float *)dst)[3] = w;
}

/* Copy a 4-component float vector from src to dst. */
/* Copy the four float components of src into dst (Vec4 / 16-byte block copy). */ void copyVector4(float *dst, float *src) {
    float w;
    float z;
    float y;
    float x;
    x = src[0];
    y = src[1];
    z = src[2];
    w = src[3];
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
    dst[3] = w;
}

/* Set the three angle-attenuation coefficients a/b/c at the start of the light object. */
void GXInitLightAttnA_801BF188(void *light, float a, float b, float c) {
    ((float *)light)[0] = a;
    ((float *)light)[1] = b;
    ((float *)light)[2] = c;
}

/* Copy a 3-component (12-byte) float vector from src into dst. */
/* Copy a 3-component (12-byte) float vector from src into dst. */ void copyFloatVector3(void *dst, void *src) {
    float x, y, z;
    z = ((float *)src)[2];
    y = ((float *)src)[1];
    x = ((float *)src)[0];
    ((float *)dst)[1] = y;
    ((float *)dst)[0] = x;
    ((float *)dst)[2] = z;
}

/* Empty hook called once at the end of runVehicleSimStep, after the per-car
 * physics and angle write-back. */
void noopVehicleSimStepHook(void) {
}

/* Set the pending flag byte of vehicle-pool slot `slot` in the pool's
   per-slot aList flags (nonzero makes carPostUpdate skip the physics
   write-back for that car). */
void setVehicleSlotPendingFlag(int slot, char flag) {
    extern int vehicleSlotFlags;
    ((char *)vehicleSlotFlags)[slot] = flag; /* aList */
}

extern float lbl_80562838;
extern float lbl_8056283C;
extern float lbl_805628A4;
extern int queryGroundFromPoint(int, void *, void *);
extern int massRecords;
extern int csRecords;
extern int ccRecords;
extern int cxBuffer;
extern int vehicleSlotIndex;
extern int vehicleSlotIndex;
extern int vehicleSlotCapacity;
extern int massRecords;
extern int csRecords;
extern int ccRecords;
extern int vehicleSlotFlags;
extern int cxBuffer;
extern signed char vehiclePoolsReady;
extern char massListTag[];
extern char csListTag[];
extern char ccListTag[];
extern char cxListTag[];
extern char aListTag[];
