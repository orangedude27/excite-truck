// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct { float x, y, z; } Vec;
extern void initCameraTypeRecord(void);
extern void __array_delete(void *, void *, int, int);
extern void mat33Mul(void *, void *, void *);
extern void transformPoint(void *, void *, void *);
extern float PSVECMag(float *);
extern double sin(double);
extern double cos(double);
extern float lbl_80564024, lbl_80564020, lbl_80563FAC, lbl_80563FA8;
extern const float lbl_80563FB0;
extern float lbl_80564010, lbl_80564014, lbl_80564018, lbl_8056401C;
extern double lbl_80563FB8;
extern float lbl_80563FC0, lbl_80563FC4, lbl_80563FC8, lbl_80563FCC, lbl_80563FD0, lbl_80563FD4, lbl_80563FD8, lbl_80563FDC, lbl_80563FE0;
extern float lbl_8055F578;
extern unsigned char lbl_8055F57C;
extern int queryGroundPosAtXZ(void *, void *, float *, int *, float, float);
extern float PSVECDotProduct(float *, float *);
extern float getDefaultOffsetX(void *), returnConstantZero_8018AE44(void *), getDefaultOffsetZ(void *);
extern void buildEulerRotationMatrix(void *, float *, float, float);
extern void PSVECCrossProduct(void *, void *, void *);
extern void PSVECNormalize(void *, void *);
extern float lbl_802FA788[];
/* Callback table for the 32-record pool: safeDeleteObject16 (delete), scoreCameraRegion, computeCameraSlotAim. */
extern char cameraSlotRecordCallbacks[];
extern char sCameraDefs[];
extern char cameraSlotTable[];
extern int safeDeleteObject17(int, int);
extern void safeDeleteObject16(void);

/* Camera-like object built by fn_80275938 and driven by fn_80275B00:
 * +0x58 holds the 3x3 view matrix (three basis Vecs, built with PSVECCrossProduct /
 * PSVECNormalize), +0x88 the eye offset from the target, +0xC0 the field of view in
 * degrees (fn_80275B00 turns it into radians with lbl_80563FC0), +0x1B8/+0x1BC the
 * orbit distance and azimuth the eye offset is rebuilt from, and +0x35C/+0x360 a
 * saved field of view and view matrix that applyCameraViewMatrix copies back over the live ones. */
typedef struct CamState {
    /* 0x00 */ char pad000[0x58];
    /* 0x58 */ float viewMatrix[12];
    /* 0x88 */ char pad088[0x38];
    /* 0xC0 */ float fov;
    /* 0xC4 */ char pad0C4[0x298];
    /* 0x35C */ float savedFov;
    /* 0x360 */ float savedMatrix[12];
} CamState;

/* One 0x1C-byte record in the 32-element pool that fn_802739B8 allocates at
 * base+0x5780: +0x00 is a cleared state word, +0x18 points at the callback
 * table cameraSlotRecordCallbacks. */
typedef struct {
    /* 0x00 */ int state;
    /* 0x04 */ char pad04[0x14];
    /* 0x18 */ char *callbacks;
} PoolRecord;

#pragma scheduling invalid_target
/* Tear down the 32-entry camera slot table (0x1C-byte records) with the MSL array_delete runtime destructor safeDeleteObject16. */ void destroyCameraSlotTable(void) {
    /* Tear down the array at cameraSlotTable: 32 records of 0x1C bytes each, run through the per-element deleting destructor safeDeleteObject16 (MSL runtime array_delete). */
    __array_delete(cameraSlotTable, safeDeleteObject16, 0x1C, 0x20);
}
#pragma scheduling on
/* Constructor for one camera-slot pool record: installs the callback table and clears the state word. */ void initCameraSlotRecord(PoolRecord *record) {
    /* Per-element constructor: install the callback table and clear the state word. */
    record->callbacks = cameraSlotRecordCallbacks;
    record->state = 0;
}
#pragma scheduling on
/* Pool constructor for the 32-entry camera type record pool: run the record's default initializer in place and return the record address. */ int newCameraTypeRecord(int recordAddress) {
    /* Pool constructor callback: initialize the object in place via initCameraTypeRecord, then return it. */
    initCameraTypeRecord();
    return recordAddress;
}

/* Tear down the camera-definition table: 200 records of 0x60 bytes, each released by the deleting-destructor helper. */ void deleteCameraDefs(void) {
    /* Tear down the array at sCameraDefs: 200 records of 0x60 bytes each, run through the per-element deleting destructor safeDeleteObject17 (MSL runtime array_delete). */
    __array_delete(sCameraDefs, safeDeleteObject17, 0x60, 0xC8);
}

/* Deleting-destructor helper: free the object with the mode-3 ring allocator when deleteFlag is set, then return it. */ int safeDeleteObject17(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        extern int fn_80128668(void);
        fn_80128668();
    }
    return object;
}

/* Per-element constructor callback for the 200-record, 0x60-byte camera-definition pool at
   gRegionGroups+0x70 (registered by fn_802739B8 through fn_8002F53C, freed by safeDeleteObject17):
   the records start out valid as-is, so nothing has to be initialized. */
void initCameraDefRecord(void) {
}

#pragma scheduling invalid_target
/* Applies a conditional Y-axis rotation to this object's local transform when it has a linked object. */
#pragma dont_inline on
/* Rebuild the local rotation from the Euler angles (yaw sign comes from the linked object's mirror flag at +0x260C) and multiply it into the transform at +0x58. */ void applyLinkedYawRotation(void *arg0) {
    extern void buildEulerRotationMatrix(void *, float *, float, float);
    extern void mat33Mul(void *, void *, void *);
    extern float lbl_80563FA8, lbl_80563FAC, lbl_80563FB4;
    void *linkedObj = *(void **)((char *)arg0 + 0x140);
    char rotationMatrix[0x24];
    float angles[3];
    float yAngle;
    float scaledZero;
    void *transform;

    if (linkedObj != 0) {
        if (*(unsigned char *)((char *)linkedObj + 0x260C) != 0) yAngle = lbl_80563FA8;
        else yAngle = lbl_80563FAC;
        angles[0] = lbl_80563FB0;
        scaledZero = lbl_80563FB0 * lbl_80563FB4;
        angles[1] = scaledZero * yAngle;
        angles[2] = lbl_80563FB0;
        buildEulerRotationMatrix(rotationMatrix, angles, yAngle, lbl_80563FB0);
        transform = (char *)arg0 + 0x58;
        mat33Mul(transform, rotationMatrix, transform);
    }
}
#pragma dont_inline reset

#pragma push
#pragma processor 750
/* Camera mode 0 (chase camera): restores the saved transform, offsets the camera by the followed
 * object's local offset rotated into its basis, blends the desired point over the ground toward the
 * camera, rebuilds the orthonormal basis from the current angles and applies the object's yaw. */
void placeCameraMode0(void *arg0) {
#pragma opt_common_subs off
    struct MtxWords { unsigned int word[12]; };
    struct TransformObj {
        unsigned char pad0[0x58];
        struct MtxWords mtx;
        unsigned char pad1[0x38];
        struct MtxWords srcMtx;
    };
    struct {
        int sp8;
        float spC[3];
        float sp18[3];
        float sp24[3];
        float sp30[3];
        float sp3C[3];
        float sp48[3];
        float sp54[3];
        float sp60[3];
        float sp6C[3];
        float sp78[9];
        float sp9C[9];
    } local;
    char *cam;
    float *r4;
    float f, g, h, var_f5, var_f3, temp_f0_3;
    float f30, f31, f1;

    if (*(unsigned char *)((char *)arg0 + 0x138) != 0) {
        *(float *)((char *)arg0 + 0x28) = 0.0f;
        *(float *)((char *)arg0 + 0x2C) = 1.0f;
        *(float *)((char *)arg0 + 0x30) = 0.0f;
        *(float *)((char *)arg0 + 0x34) = 0.0f;
        *(float *)((char *)arg0 + 0x38) = 0.0f;
        *(float *)((char *)arg0 + 0x3C) = 0.0f;
    }

    ((struct TransformObj *)arg0)->mtx = ((struct TransformObj *)arg0)->srcMtx;

    cam = *(char **)((char *)arg0 + 0x140);
    if (*(unsigned char *)(cam + 0x260C) != 0) r4 = (float *)(cam + 0x5D0);
    else r4 = (float *)(cam + 0x5C4);
    {
        float *result = &local.sp30[0];
        float *vector = r4;
        if (result == vector) {
            float m00, m01, m02, m10, m11, m20, m21, m12, m22;
            float o0, o1, o2;
            m10 = *(float *)((char *)arg0 + 0x64);
            m00 = *(float *)((char *)arg0 + 0x58);
            m11 = *(float *)((char *)arg0 + 0x68);
            m01 = *(float *)((char *)arg0 + 0x5C);
            m12 = *(float *)((char *)arg0 + 0x6C);
            m02 = *(float *)((char *)arg0 + 0x60);
            m20 = *(float *)((char *)arg0 + 0x70);
            m21 = *(float *)((char *)arg0 + 0x74);
            m22 = *(float *)((char *)arg0 + 0x78);
            o0 = vector[2] * m20 + (vector[0] * m00 + vector[1] * m10);
            o1 = vector[2] * m21 + (vector[0] * m01 + vector[1] * m11);
            o2 = vector[2] * m22 + (vector[0] * m02 + vector[1] * m12);
            result[0] = o0;
            result[1] = o1;
            result[2] = o2;
        } else {
            float m00, m01, m02, m10, m11, m12, m20, m21, m22;
            m10 = *(float *)((char *)arg0 + 0x64);
            m00 = *(float *)((char *)arg0 + 0x58);
            m20 = *(float *)((char *)arg0 + 0x70);
            result[0] = vector[2] * m20 + (vector[0] * m00 + vector[1] * m10);
            m11 = *(float *)((char *)arg0 + 0x68);
            m01 = *(float *)((char *)arg0 + 0x5C);
            m21 = *(float *)((char *)arg0 + 0x74);
            result[1] = vector[2] * m21 + (vector[0] * m01 + vector[1] * m11);
            m12 = *(float *)((char *)arg0 + 0x6C);
            m02 = *(float *)((char *)arg0 + 0x60);
            m22 = *(float *)((char *)arg0 + 0x78);
            result[2] = vector[2] * m22 + (vector[0] * m02 + vector[1] * m12);
        }
    }

    *(float *)((char *)arg0 + 0x7C) += local.sp30[0];
    *(float *)((char *)arg0 + 0x80) += local.sp30[1];
    *(float *)((char *)arg0 + 0x84) += local.sp30[2];

    local.sp8 = 0;
    if ((signed char)lbl_8055F57C == 0) {
        f = (float)cos(lbl_80563FB8);
        lbl_8055F57C = 1;
        lbl_8055F578 = f;
    }

    if (queryGroundPosAtXZ(*(char **)((char *)arg0 + 0x140) + 0x6C, local.sp60, local.sp6C, &local.sp8, *(float *)((char *)arg0 + 0xE4), *(float *)((char *)arg0 + 0xEC)) == 0) {
        local.sp6C[0] = *(float *)((char *)arg0 + 0xCC);
        local.sp6C[1] = *(float *)((char *)arg0 + 0xD0);
        local.sp6C[2] = *(float *)((char *)arg0 + 0xD4);
    } else {
        float t1;
        temp_f0_3 = (PSVECDotProduct(local.sp6C, (float *)((char *)arg0 + 0xCC)) - lbl_8055F578) / (1.0f - lbl_8055F578);
        var_f5 = 0.0f;
        if (temp_f0_3 > var_f5) var_f5 = temp_f0_3;
        f = local.sp6C[0] * var_f5;
        g = local.sp6C[1] * var_f5;
        h = local.sp6C[2] * var_f5;
        local.sp6C[0] = f;
        t1 = 1.0f - var_f5;
        local.sp6C[1] = g;
        local.sp6C[2] = h;
        local.sp6C[0] = f + (*(float *)((char *)arg0 + 0xCC) * t1);
        local.sp6C[1] = g + (*(float *)((char *)arg0 + 0xD0) * t1);
        local.sp6C[2] = h + (*(float *)((char *)arg0 + 0xD4) * t1);
    }

    if (*(unsigned char *)((char *)arg0 + 0x138) != 0) {
        var_f3 = 0.0f;
    } else {
        var_f3 = 0.95f;
    }
    {
        float a = *(float *)((char *)arg0 + 0x28) * var_f3;
        float b = *(float *)((char *)arg0 + 0x2C) * var_f3;
        float c = *(float *)((char *)arg0 + 0x30) * var_f3;
        *(float *)((char *)arg0 + 0x28) = a;
        var_f3 = 1.0f - var_f3;
        *(float *)((char *)arg0 + 0x2C) = b;
        *(float *)((char *)arg0 + 0x30) = c;
        a = a + (local.sp6C[0] * var_f3);
        *(float *)((char *)arg0 + 0x28) = a;
        b = b + (local.sp6C[1] * var_f3);
        *(float *)((char *)arg0 + 0x2C) = b;
        {
            float c_add = local.sp6C[2] * var_f3;
            *(float *)((char *)arg0 + 0x64) = (a / 2.0f) + (*(float *)((char *)arg0 + 0xCC) / 2.0f);
            *(float *)((char *)arg0 + 0x68) = (b / 2.0f) + (*(float *)((char *)arg0 + 0xD0) / 2.0f);
            c = c + c_add;
            *(float *)((char *)arg0 + 0x30) = c;
            *(float *)((char *)arg0 + 0x6C) = (c / 2.0f) + (*(float *)((char *)arg0 + 0xD4) / 2.0f);
        }
    }

    PSVECCrossProduct((char *)arg0 + 0x64, (char *)arg0 + 0x70, (char *)arg0 + 0x58);
    PSVECCrossProduct((char *)arg0 + 0x58, (char *)arg0 + 0x64, (char *)arg0 + 0x70);

    {
        float x, y, z;
        z = *(float *)((char *)arg0 + 0x60);
        y = *(float *)((char *)arg0 + 0x5C);
        x = *(float *)((char *)arg0 + 0x58);
        local.spC[0] = x;
        local.spC[1] = y;
        local.spC[2] = z;
    }
    {
        float x2, y2, z2;
        z2 = *(float *)((char *)arg0 + 0x78);
        y2 = *(float *)((char *)arg0 + 0x74);
        x2 = *(float *)((char *)arg0 + 0x70);
        local.sp24[0] = x2;
        local.sp24[1] = y2;
        local.sp24[2] = z2;
    }

    PSVECCrossProduct(local.sp24, local.spC, local.sp18);
    PSVECNormalize(local.spC, local.spC);
    PSVECNormalize(local.sp18, local.sp18);
    PSVECCrossProduct(local.spC, local.sp18, local.sp24);

    *(float *)((char *)arg0 + 0x58) = local.spC[0];
    *(float *)((char *)arg0 + 0x5C) = local.spC[1];
    *(float *)((char *)arg0 + 0x60) = local.spC[2];
    *(float *)((char *)arg0 + 0x64) = local.sp18[0];
    *(float *)((char *)arg0 + 0x68) = local.sp18[1];
    *(float *)((char *)arg0 + 0x6C) = local.sp18[2];
    *(float *)((char *)arg0 + 0x70) = local.sp24[0];
    *(float *)((char *)arg0 + 0x74) = local.sp24[1];
    *(float *)((char *)arg0 + 0x78) = local.sp24[2];

    if (*(unsigned char *)((char *)arg0 + 0x138) == 0) {
        *(float *)((char *)arg0 + 0x34) *= 0.96f;
        *(float *)((char *)arg0 + 0x38) *= 0.96f;
        *(float *)((char *)arg0 + 0x3C) *= 0.96f;
        f30 = getDefaultOffsetZ(*(void **)((char *)arg0 + 0x140));
        f31 = returnConstantZero_8018AE44(*(void **)((char *)arg0 + 0x140));
        f1 = getDefaultOffsetX(*(void **)((char *)arg0 + 0x140));
        {
            float k = 1.0f - 0.96f;
            float a0 = *(float *)((char *)arg0 + 0x34) + (float)(double)f1 * k;
            float a1 = *(float *)((char *)arg0 + 0x38) + (float)(double)f31 * k;
            float a2 = *(float *)((char *)arg0 + 0x3C) + (float)(double)f30 * k;
            local.sp54[0] = f1;
            local.sp54[1] = f31;
            local.sp54[2] = f30;
            *(float *)((char *)arg0 + 0x34) = a0;
            *(float *)((char *)arg0 + 0x38) = a1;
            *(float *)((char *)arg0 + 0x3C) = a2;
        }
        {
            float f6 = 5.0f * (-0.005f * getDefaultOffsetZ(*(void **)((char *)arg0 + 0x140)));
            *(float *)((char *)arg0 + 0x7C) += *(float *)((char *)arg0 + 0xD8) * f6;
            *(float *)((char *)arg0 + 0x80) += *(float *)((char *)arg0 + 0xDC) * f6;
            *(float *)((char *)arg0 + 0x84) += *(float *)((char *)arg0 + 0xE0) * f6;
        }
        {
            float f8 = -0.005f * (returnConstantZero_8018AE44(*(void **)((char *)arg0 + 0x140)) - 0.9f * *(float *)((char *)arg0 + 0x38));
            float f7 = 2.0f * (5.0f * f8);
            *(float *)((char *)arg0 + 0x7C) += *(float *)((char *)arg0 + 0xCC) * f7;
            *(float *)((char *)arg0 + 0x80) += *(float *)((char *)arg0 + 0xD0) * f7;
            *(float *)((char *)arg0 + 0x84) += *(float *)((char *)arg0 + 0xD4) * f7;
        }
    }

    applyLinkedYawRotation(arg0);
    local.sp48[0] = *(float *)(*(char **)((char *)arg0 + 0x140) + 0x5C0);
    local.sp48[1] = 0.0f;
    local.sp48[2] = 0.0f;
    ((void (*)(void *, float *))buildEulerRotationMatrix)(local.sp9C, local.sp48);
    mat33Mul((char *)arg0 + 0x58, local.sp9C, (char *)arg0 + 0x58);
    if (*(unsigned char *)(*(char **)((char *)arg0 + 0x140) + 0x260C) != 0) {
        local.sp3C[0] = 0.0f;
        local.sp3C[1] = 3.14159265f;
        local.sp3C[2] = 0.0f;
        ((void (*)(void *, float *))buildEulerRotationMatrix)(local.sp78, local.sp3C);
        mat33Mul((char *)arg0 + 0x58, local.sp78, (char *)arg0 + 0x58);
    }
}
#pragma pop

#pragma dont_inline applyLinkedYawRotation
/* Mode-2 camera placement: restore the saved rotation, offset the camera by a fixed local vector rotated into its basis, then rebuild the rotation from the current angles (or defer to mode 3 when flagged). */ void placeCameraMode2(void *cam) {
    extern void applyFlippedTransform(void *);
    extern void applyLinkedYawRotation(void *);
    extern const float lbl_80563FE8, lbl_80563FE4, lbl_80563FEC;
    struct MtxWords { unsigned int word[12]; };
    struct TransformObj {
        unsigned char pad0[0x58];
        struct MtxWords mtx;
        unsigned char pad1[0x20];
        unsigned char pad2[0x18];
        struct MtxWords srcMtx;
    };
    float y, z, x;
    struct { Vec result; Vec offset; } work;
    // Camera placement (mode 2): restore the saved rotation matrix, rotate a
    // fixed local offset (0, 0.8, -0.1 + (state-1.397)) by that rotation and
    // add it to the camera position, then recompute the rotation from the
    // current angles. If the state flag is set, defer to the mode-3 placement.
    char *state = *(char **)((char *)cam + 0x140);
    if (*(unsigned char *)(state + 0x260C) != 0) {
        applyFlippedTransform(cam);
        return;
    }
    ((struct TransformObj *)cam)->mtx = ((struct TransformObj *)cam)->srcMtx;
    x = lbl_80563FB0;
    y = lbl_80563FE8;
    z = lbl_80563FEC + (*(float *)(state + 0x2458) - lbl_80563FE4);
    work.offset.x = x;
    work.offset.y = y;
    work.offset.z = z;
    {
        float *vector;
        float *result;
        result = &work.result.x;
        vector = &work.offset.x;
        if (result == vector) {
            float m00, m01, m02, m10, m11, m20, m21, m12, m22;
            float o0, o1, o2;
            m10 = *(float *)((char *)cam + 0x64);
            m00 = *(float *)((char *)cam + 0x58);
            m11 = *(float *)((char *)cam + 0x68);
            m01 = *(float *)((char *)cam + 0x5C);
            m12 = *(float *)((char *)cam + 0x6C);
            m02 = *(float *)((char *)cam + 0x60);
            m20 = *(float *)((char *)cam + 0x70);
            m21 = *(float *)((char *)cam + 0x74);
            m22 = *(float *)((char *)cam + 0x78);
            o0 = z * m20 + (x * m00 + y * m10);
            o1 = z * m21 + (x * m01 + y * m11);
            o2 = z * m22 + (x * m02 + y * m12);
            result[0] = o0;
            result[1] = o1;
            result[2] = o2;
        } else {
            float m00, m01, m02, m10, m11, m12, m20, m21, m22;
            m10 = *(float *)((char *)cam + 0x64);
            m00 = *(float *)((char *)cam + 0x58);
            m20 = *(float *)((char *)cam + 0x70);
            result[0] = vector[2] * m20 + (vector[0] * m00 + vector[1] * m10);
            m11 = *(float *)((char *)cam + 0x68);
            m01 = *(float *)((char *)cam + 0x5C);
            m21 = *(float *)((char *)cam + 0x74);
            result[1] = vector[2] * m21 + (vector[0] * m01 + vector[1] * m11);
            m12 = *(float *)((char *)cam + 0x6C);
            m02 = *(float *)((char *)cam + 0x60);
            m22 = *(float *)((char *)cam + 0x78);
            result[2] = vector[2] * m22 + (vector[0] * m02 + vector[1] * m12);
        }
    }
    *(float *)((char *)cam + 0x7C) += work.result.x;
    *(float *)((char *)cam + 0x80) += work.result.y;
    *(float *)((char *)cam + 0x84) += work.result.z;
    applyLinkedYawRotation(cam);
}
/* Thunk forwarding to the mode-2 camera placement helper. */ void placeCameraMode2Thunk(void) {
    extern void placeCameraMode2();
    /* Vtable thunk: tail-forward to the camera placement (mode 2) helper. */
    placeCameraMode2();
}

#pragma push
#pragma processor 750
void applyFlippedTransform(void *obj) {
#pragma opt_common_subs off
#pragma scheduling on
    /* Mode-3 placement: copy the source 3x4 transform at +0xC0 over the live one at +0x58,
     * compose a half-turn about Y into it (buildEulerRotationMatrix builds the Euler (0, pi, 0) matrix,
     * mat33Mul the 3x3 product), then add the (0, 0.8, 0) offset rotated into the flipped
     * basis to the translation column at +0x7C. */
    struct MtxWords { unsigned int word[12]; };
    struct TransformObj {
        unsigned char pad0[0x58];
        struct MtxWords mtx;    /* +0x58 live 3x4 transform; translation at +0x7C */
        unsigned char pad1[0x20];
        unsigned char pad2[0x18];
        struct MtxWords srcMtx; /* +0xC0 source transform copied from the linked object */
    };
    float x, y, z;
    struct {
        Vec result;
        Vec offset;
        float angles[3];
        float rotMtx[9];
    } work;
    ((struct TransformObj *)obj)->mtx = ((struct TransformObj *)obj)->srcMtx;
    work.angles[0] = 0.0f;
    work.angles[1] = 3.1415927f;
    work.angles[2] = 0.0f;
    ((void (*)(void *, float *))buildEulerRotationMatrix)(work.rotMtx, work.angles);
    mat33Mul((char *)obj + 0x58, work.rotMtx, (char *)obj + 0x58);
    x = 0.0f;
    y = 0.8f;
    z = 0.0f;
    work.offset.x = x;
    work.offset.y = y;
    work.offset.z = z;
    {
        float *vector;
        float *result;
        result = &work.result.x;
        vector = &work.offset.x;
        if (result == vector) {
            float m00, m01, m02, m10, m11, m20, m21, m12, m22;
            float o0, o1, o2;
            m10 = *(float *)((char *)obj + 0x64);
            m00 = *(float *)((char *)obj + 0x58);
            m11 = *(float *)((char *)obj + 0x68);
            m01 = *(float *)((char *)obj + 0x5C);
            m12 = *(float *)((char *)obj + 0x6C);
            m02 = *(float *)((char *)obj + 0x60);
            m20 = *(float *)((char *)obj + 0x70);
            m21 = *(float *)((char *)obj + 0x74);
            m22 = *(float *)((char *)obj + 0x78);
            o0 = z * m20 + (x * m00 + y * m10);
            o1 = z * m21 + (x * m01 + y * m11);
            o2 = z * m22 + (x * m02 + y * m12);
            result[0] = o0;
            result[1] = o1;
            result[2] = o2;
        } else {
            float m00, m01, m02, m10, m11, m12, m20, m21, m22;
            m10 = *(float *)((char *)obj + 0x64);
            m00 = *(float *)((char *)obj + 0x58);
            m20 = *(float *)((char *)obj + 0x70);
            result[0] = vector[2] * m20 + (vector[0] * m00 + vector[1] * m10);
            m11 = *(float *)((char *)obj + 0x68);
            m01 = *(float *)((char *)obj + 0x5C);
            m21 = *(float *)((char *)obj + 0x74);
            result[1] = vector[2] * m21 + (vector[0] * m01 + vector[1] * m11);
            m12 = *(float *)((char *)obj + 0x6C);
            m02 = *(float *)((char *)obj + 0x60);
            m22 = *(float *)((char *)obj + 0x78);
            result[2] = vector[2] * m22 + (vector[0] * m02 + vector[1] * m12);
        }
    }
    *(float *)((char *)obj + 0x7C) += work.result.x;
    *(float *)((char *)obj + 0x80) += work.result.y;
    *(float *)((char *)obj + 0x84) += work.result.z;
}
#pragma pop

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Reset this object's 3x4 transform at +0x58 to identity, compose a +90-degree X rotation, set its translation from the position at +0xE4/E8/EC, add a mode-dependent height offset (10.1 for mode 10, else 50) to Y, and clear +0x124. */
void placeCameraMode10And16(void *mode, void *cam) {
    /* Camera placement for modes 10 and 16: reset the camera's 3x4 basis at +0x58
       to identity, compose a +90-degree X rotation (looking straight down), set its
       translation to the position at +0xE4/E8/EC, raise Y by 10.1 in mode 10 or 50
       otherwise, and clear +0x124.  The caller's `mode` argument is ignored; the
       mode is re-read from cam+0x10. */
    extern void buildEulerRotationMatrix(void *, float *, float, float);
    extern float camHeightMode10, camHeightMode16;
    float matrix[9];
    float angles[3];
    float height;
    char *p = (char *)cam;
    *(float *)(p + 0x5C) = 0.0f;
    *(float *)(p + 0x58) = 1.0f;
    *(float *)(p + 0x60) = 0.0f;
    *(float *)(p + 0x64) = 0.0f;
    *(float *)(p + 0x68) = 1.0f;
    *(float *)(p + 0x6C) = 0.0f;
    *(float *)(p + 0x70) = 0.0f;
    *(float *)(p + 0x74) = 0.0f;
    *(float *)(p + 0x78) = 1.0f;
    *(float *)(p + 0x7C) = 0.0f;
    *(float *)(p + 0x80) = 0.0f;
    *(float *)(p + 0x84) = 0.0f;
    angles[0] = 1.5707964f;
    angles[1] = 0.0f;
    angles[2] = 0.0f;
    buildEulerRotationMatrix(matrix, angles, 0.0f, 1.0f);
    mat33Mul(p + 0x58, matrix, p + 0x58);
    *(float *)(p + 0x7C) = *(float *)(p + 0xE4);
    *(float *)(p + 0x80) = *(float *)(p + 0xE8);
    *(float *)(p + 0x84) = *(float *)(p + 0xEC);
    if (*(int *)(p + 0x10) == 10) {
        height = camHeightMode10;
    } else {
        height = camHeightMode16;
    }
    {
        float y = *(float *)(p + 0x80) + height;
        *(float *)(p + 0x124) = 0.0f;
        *(float *)(p + 0x80) = y;
    }
}
#pragma scheduling on
#pragma pop
extern float PSQUATMultiply(void *, void *);
extern void PSVECCrossProduct(void *, void *, void *);
extern void PSVECNormalize(void *, void *);
extern double atan(double), __ieee754_tan(float), fabs(double);
extern float s_floatEpsilon[];
extern float  lbl_80563FC4, lbl_80563FD8, lbl_80563FFC, lbl_80564000, lbl_80564004, lbl_80564008, lbl_8056400C;
extern float s_floatEpsilon[];
extern float  lbl_80563FC4, lbl_80563FD8, lbl_80563FFC, lbl_80564000, lbl_80564004, lbl_80564008, lbl_8056400C;
#pragma push
#pragma processor 750
int fn_80274730(void *arg0, float arg1, float arg2, float arg3, float arg4) {
    float up[3], forward[3], side[3], right[3];
    char *p=arg0;
    float x,y,z,d,scale,dist,lower,angle,ratio,speed,v;
    x=(*(float *)(p+0x4c))-(*(float *)(p+0x7c)); y=(*(float *)(p+0x50))-(*(float *)(p+0x80)); z=(*(float *)(p+0x54))-(*(float *)(p+0x84));
    (*(float *)(p+0x70))=x; (*(float *)(p+0x74))=y; (*(float *)(p+0x78))=z;
    {
        float th=s_floatEpsilon[0];
        y=(float)__fabs(x);
        if (y<=th && (float)__fabs(z)<=th) {
            (*(float *)(p+0x70))=(*(float *)(p+0xd8)); (*(float *)(p+0x78))=(*(float *)(p+0xe0));
        }
    }
    up[0]=lbl_80563FB0; up[1]=lbl_80563FAC; up[2]=lbl_80563FB0;
    PSVECCrossProduct(up,p+0x70,p+0x58);
    PSVECCrossProduct(p+0x70,p+0x58,p+0x64);
    z=(*(float *)(p+0x60)); y=(*(float *)(p+0x5c)); x=(*(float *)(p+0x58)); right[0]=x; right[1]=y; right[2]=z;
    z=(*(float *)(p+0x78)); y=(*(float *)(p+0x74)); x=(*(float *)(p+0x70)); forward[0]=x; forward[1]=y; forward[2]=z;
    PSVECCrossProduct(forward,right,side);
    PSVECNormalize(right,right); PSVECNormalize(side,side);
    PSVECCrossProduct(right,side,forward);
    (*(float *)(p+0x58))=right[0]; (*(float *)(p+0x5c))=right[1]; (*(float *)(p+0x60))=right[2];
    (*(float *)(p+0x64))=side[0]; (*(float *)(p+0x68))=side[1]; (*(float *)(p+0x6c))=side[2];
    (*(float *)(p+0x70))=forward[0]; (*(float *)(p+0x74))=forward[1]; (*(float *)(p+0x78))=forward[2];
    d=PSQUATMultiply(p+0x7c,p+0x4c);
    if (arg2>lbl_80563FB0) {
        scale=(lbl_80563FAC-arg4)*(d-arg2);
        x=(*(float *)(p+0x7c))+(*(float *)(p+0x70))*scale; y=(*(float *)(p+0x80))+(*(float *)(p+0x74))*scale; z=(*(float *)(p+0x84))+(*(float *)(p+0x78))*scale;
        (*(float *)(p+0x7c))=x; (*(float *)(p+0x80))=y; (*(float *)(p+0x84))=z;
    }
    dist=PSQUATMultiply(p+0x7c,p+0x4c);
    lower=lbl_80563FFC; angle=lbl_80564000; v=lbl_80564004;
    if (arg3>lbl_80564008) ratio=lbl_80563FAC/arg3; else ratio=lbl_80563FAC;
    speed=lbl_8056400C*ratio;
    v=lbl_80563FD8*(float)atan((speed/dist)*(float)__ieee754_tan(v*lbl_80563FC4));
    angle=angle<v?angle:v;
    angle=angle>lower?angle:lower;
    if(arg1>lbl_80563FB0) { (*(float *)(p+0xbc))=arg1; (*(float *)(p+0x194))=arg1; }
    else { v=(*(float *)(p+0x194)); v=v+lbl_80563FAC*(angle-v); (*(float *)(p+0xbc))=v; (*(float *)(p+0x194))=v; }
    v=lbl_80563FB0; (*(float *)(p+0x120))=v; (*(float *)(p+0x124))=v; (*(float *)(p+0x128))=v;
}

extern int queryGroundPosAtXZ(void *, void *, float *, int *, float, float);
extern float lbl_8055F580;
extern float lbl_80563FDC;
extern unsigned char lbl_8055F584;
extern double lbl_80563FB8;
#pragma push
#pragma processor 750
void fn_802749FC(void *arg0, void *arg1)
{
#pragma opt_common_subs off
  extern float PSVECDotProduct(float *, float *);
  struct MtxWords { unsigned int word[12]; };
  struct TransformObj {
    unsigned char pad0[0x58];
    struct MtxWords mtx;
    unsigned char pad1[0x38];
    struct MtxWords srcMtx;
  };
  struct 
  {
    int sp8;
    float spC[3];
    float sp18[3];
    float sp24[3];
    float sp30[3];
    float sp3C;
    float pad[2];
    float sp48[3];
  } local;
  float temp_f0_2;
  float temp_f0_3;
  float temp_f1;
  float temp_f1_2;
  float temp_f2;
  float temp_f2_2;
  float temp_f3;
  float temp_f3_3;
  float temp_f3_4;
  float temp_f4;
  float temp_f5;
  float temp_f3_2;
  float temp_f7_2;
  float temp_f8;
  float var_f3;
  float var_f5;

  if (*(unsigned char *)((char *)arg0 + 0x138) != 0)
  {
    *(float *)((char *)arg0 + 0x28) = 0.0f;
    *(float *)((char *)arg0 + 0x2C) = 1.0f;
    *(float *)((char *)arg0 + 0x30) = 0.0f;
    *(float *)((char *)arg0 + 0x34) = 0.0f;
    *(float *)((char *)arg0 + 0x38) = 0.0f;
    *(float *)((char *)arg0 + 0x3C) = 0.0f;
  }

  ((struct TransformObj *)arg0)->mtx = ((struct TransformObj *)arg0)->srcMtx;

  {
    float *result = &local.sp30[0];
    float *vector = (float *)arg1;
    if (result == vector)
    {
      float m00, m01, m02, m10, m11, m20, m21, m12, m22;
      float o0, o1, o2;
      float x = vector[0], y = vector[1], z = vector[2];
      m10 = *(float *)((char *)arg0 + 0x64);
      m00 = *(float *)((char *)arg0 + 0x58);
      m11 = *(float *)((char *)arg0 + 0x68);
      m01 = *(float *)((char *)arg0 + 0x5C);
      m12 = *(float *)((char *)arg0 + 0x6C);
      m02 = *(float *)((char *)arg0 + 0x60);
      m20 = *(float *)((char *)arg0 + 0x70);
      m21 = *(float *)((char *)arg0 + 0x74);
      m22 = *(float *)((char *)arg0 + 0x78);
      o0 = z * m20 + (x * m00 + y * m10);
      o1 = z * m21 + (x * m01 + y * m11);
      o2 = z * m22 + (x * m02 + y * m12);
      result[0] = o0;
      result[1] = o1;
      result[2] = o2;
    }
    else
    {
      float m00, m01, m02, m10, m11, m12, m20, m21, m22;
      m10 = *(float *)((char *)arg0 + 0x64);
      m00 = *(float *)((char *)arg0 + 0x58);
      m20 = *(float *)((char *)arg0 + 0x70);
      result[0] = vector[2] * m20 + (vector[0] * m00 + vector[1] * m10);
      m11 = *(float *)((char *)arg0 + 0x68);
      m01 = *(float *)((char *)arg0 + 0x5C);
      m21 = *(float *)((char *)arg0 + 0x74);
      result[1] = vector[2] * m21 + (vector[0] * m01 + vector[1] * m11);
      m12 = *(float *)((char *)arg0 + 0x6C);
      m02 = *(float *)((char *)arg0 + 0x60);
      m22 = *(float *)((char *)arg0 + 0x78);
      result[2] = vector[2] * m22 + (vector[0] * m02 + vector[1] * m12);
    }
  }

  *(float *)((char *)arg0 + 0x7C) += local.sp30[0];
  *(float *)((char *)arg0 + 0x80) += local.sp30[1];
  *(float *)((char *)arg0 + 0x84) += local.sp30[2];

  local.sp8 = 0;
  if ((signed char)lbl_8055F584 == 0)
  {
    temp_f0_2 = (float)cos(lbl_80563FB8);
    lbl_8055F584 = 1;
    lbl_8055F580 = temp_f0_2;
  }

  if (queryGroundPosAtXZ(*(char **)((char *)arg0 + 0x140) + 0x6C, &local.sp3C, &local.sp48[0], &local.sp8, *(float *)((char *)arg0 + 0xE4), *(float *)((char *)arg0 + 0xEC)) == 0)
  {
    local.sp48[0] = *(float *)((char *)arg0 + 0xCC);
    local.sp48[1] = *(float *)((char *)arg0 + 0xD0);
    local.sp48[2] = *(float *)((char *)arg0 + 0xD4);
  }
  else
  {
    temp_f0_3 = (PSVECDotProduct(&local.sp48[0], (float *)((char *)arg0 + 0xCC)) - lbl_8055F580) / (1.0f - lbl_8055F580);
    var_f5 = ((var_f5 = 0.0f) > temp_f0_3) ? var_f5 : temp_f0_3;
    temp_f4 = local.sp48[0] * var_f5;
    temp_f3 = local.sp48[1] * var_f5;
    temp_f2 = local.sp48[2] * var_f5;
    local.sp48[0] = temp_f4;
    temp_f1 = 1.0f - var_f5;
    local.sp48[1] = temp_f3;
    local.sp48[2] = temp_f2;
    local.sp48[0] = temp_f4 + (*(float *)((char *)arg0 + 0xCC) * temp_f1);
    local.sp48[1] = temp_f3 + (*(float *)((char *)arg0 + 0xD0) * temp_f1);
    local.sp48[2] = temp_f2 + (*(float *)((char *)arg0 + 0xD4) * temp_f1);
  }

  if (*(unsigned char *)((char *)arg0 + 0x138) != 0)
  {
    var_f3 = 0.0f;
  }
  else
  {
    var_f3 = 0.9f;
  }
  temp_f5 = *(float *)((char *)arg0 + 0x28) * var_f3;
  temp_f8 = *(float *)((char *)arg0 + 0x2C) * var_f3;
  temp_f7_2 = *(float *)((char *)arg0 + 0x30) * var_f3;
  *(float *)((char *)arg0 + 0x28) = temp_f5;
  var_f3 = 1.0f - var_f3;
  *(float *)((char *)arg0 + 0x2C) = temp_f8;
  *(float *)((char *)arg0 + 0x30) = temp_f7_2;
  temp_f3_2 = temp_f5 + (local.sp48[0] * var_f3);
  *(float *)((char *)arg0 + 0x28) = temp_f3_2;
  temp_f3_3 = temp_f8 + (local.sp48[1] * var_f3);
  *(float *)((char *)arg0 + 0x2C) = temp_f3_3;
  temp_f3_4 = local.sp48[2] * var_f3;
  *(float *)((char *)arg0 + 0x64) = (temp_f3_2 / 2.0f) + (*(float *)((char *)arg0 + 0xCC) / 2.0f);
  *(float *)((char *)arg0 + 0x68) = (temp_f3_3 / 2.0f) + (*(float *)((char *)arg0 + 0xD0) / 2.0f);
  temp_f2_2 = temp_f7_2 + temp_f3_4;
  temp_f1_2 = temp_f2_2 / 2.0f;
  *(float *)((char *)arg0 + 0x30) = temp_f2_2;
  *(float *)((char *)arg0 + 0x6C) = temp_f1_2 + (*(float *)((char *)arg0 + 0xD4) / 2.0f);

  PSVECCrossProduct((char *)arg0 + 0x64, (char *)arg0 + 0x70, (char *)arg0 + 0x58);
  PSVECCrossProduct((char *)arg0 + 0x58, (char *)arg0 + 0x64, (char *)arg0 + 0x70);

  {
    float x, y, z;
    z = *(float *)((char *)arg0 + 0x60);
    y = *(float *)((char *)arg0 + 0x5C);
    x = *(float *)((char *)arg0 + 0x58);
    local.spC[0] = x;
    local.spC[1] = y;
    local.spC[2] = z;
  }
  {
    float x2, y2, z2;
    z2 = *(float *)((char *)arg0 + 0x78);
    y2 = *(float *)((char *)arg0 + 0x74);
    x2 = *(float *)((char *)arg0 + 0x70);
    local.sp24[0] = x2;
    local.sp24[1] = y2;
    local.sp24[2] = z2;
  }

  PSVECCrossProduct(&local.sp24[0], &local.spC[0], &local.sp18[0]);
  PSVECNormalize(&local.spC[0], &local.spC[0]);
  PSVECNormalize(&local.sp18[0], &local.sp18[0]);
  PSVECCrossProduct(&local.spC[0], &local.sp18[0], &local.sp24[0]);

  *(float *)((char *)arg0 + 0x58) = local.spC[0];
  *(float *)((char *)arg0 + 0x5C) = local.spC[1];
  *(float *)((char *)arg0 + 0x60) = local.spC[2];
  *(float *)((char *)arg0 + 0x64) = local.sp18[0];
  *(float *)((char *)arg0 + 0x68) = local.sp18[1];
  *(float *)((char *)arg0 + 0x6C) = local.sp18[2];
  *(float *)((char *)arg0 + 0x70) = local.sp24[0];
  *(float *)((char *)arg0 + 0x74) = local.sp24[1];
  *(float *)((char *)arg0 + 0x78) = local.sp24[2];
}
#pragma pop
extern float lbl_80563FA8;
/* Run the shared camera/orientation update with inactive (-1.0f) inputs and 0.0f scale. */ void updateCameraIdle(void *camera) {
    /* Update the object's camera/orientation state with inactive (-1.0f) inputs and 0.0f scale. */
    fn_80274730(camera, lbl_80563FA8, lbl_80563FA8, lbl_80563FA8, lbl_80563FB0);
}

/* Clamp the object's position to a max radius from a reference point, then update its camera/orientation state. */
/* Camera mode-3 placement: clamp the camera position to a max radius (183) from its look-at point, then run the shared camera update. */ void placeCameraMode3(void *cam) {
    float offset[3];
    float distance;
    float correctionScale;
    char *camBytes = (char *)cam;

    offset[0] = *(float *)(camBytes + 0x7C) - *(float *)(camBytes + 0xE4);
    offset[1] = *(float *)(camBytes + 0x80) - *(float *)(camBytes + 0xE8);
    offset[2] = *(float *)(camBytes + 0x84) - *(float *)(camBytes + 0xEC);
    distance = PSVECMag(offset);
    if (distance > lbl_80564010) {
        correctionScale = -(distance - lbl_80564010) / distance;
        *(float *)(camBytes + 0x7C) += offset[0] * correctionScale;
        *(float *)(camBytes + 0x80) += offset[1] * correctionScale;
        *(float *)(camBytes + 0x84) += offset[2] * correctionScale;
    }
    fn_80274730(cam, lbl_80563FA8, lbl_80564014, lbl_80564018, lbl_8056401C);
}

static inline void helper_80274F74(void *arg0, void *arg1) {
    float magnitude;
    float scale;
    float cosine;
    float y;
    float z;
    float sine;
    float x;

    magnitude = PSVECMag(arg1);
    if (magnitude > lbl_80564020) {
        scale = lbl_80563FAC / magnitude;
        x = scale * *(float *)arg1;
        y = scale * *(float *)((char *)arg1 + 4);
        z = scale * *(float *)((char *)arg1 + 8);
        sine = (float)sin(magnitude);
        cosine = (float)cos(magnitude);
        {
            float xx = x * x;
            float yy = y * y;
            float t = lbl_80563FAC - cosine;
            float zz = z * z;
            float sz = sine * z;
            float tx = t * x;
            float txx = t * xx;
            float tyy = t * yy;
            float ty = t * y;
            float txy = y * tx;
            float m00 = cosine + txx;
            float tzz = t * zz;
            float txz = z * tx;
            float sy = sine * y;
            *(float *)((char *)arg0 + 0x58) = m00;
            *(float *)((char *)arg0 + 0x5C) = txy + sz;
            {
                float tyz = z * ty;
                float sx = sine * x;
                *(float *)((char *)arg0 + 0x64) = txy - sz;
                *(float *)((char *)arg0 + 0x60) = txz - sy;
                *(float *)((char *)arg0 + 0x68) = cosine + tyy;
                *(float *)((char *)arg0 + 0x6C) = tyz + sx;
                *(float *)((char *)arg0 + 0x70) = txz + sy;
                *(float *)((char *)arg0 + 0x74) = tyz - sx;
                *(float *)((char *)arg0 + 0x78) = cosine + tzz;
            }
        }
    } else {
        float f0 = lbl_80563FB0;
        float f1 = lbl_80563FAC;
        *(float *)((char *)arg0 + 0x5C) = f0;
        *(float *)((char *)arg0 + 0x58) = f1;
        *(float *)((char *)arg0 + 0x60) = f0;
        *(float *)((char *)arg0 + 0x64) = f0;
        *(float *)((char *)arg0 + 0x68) = f1;
        *(float *)((char *)arg0 + 0x6C) = f0;
        *(float *)((char *)arg0 + 0x70) = f0;
        *(float *)((char *)arg0 + 0x74) = f0;
        *(float *)((char *)arg0 + 0x78) = f1;
    }
}

#pragma push
#pragma scheduling 603
void fn_80274F74(void *arg0, void *arg1, float angle) {
    float x;
    float s;
    float z;
    float y;
    float magnitude;
    float scale;
    float c;
    float t;
    float tx;
    float ty;
    float xx;
    float yy;
    float zz;

    magnitude = PSVECMag(arg1);
    if (magnitude > 0.0001f) {
        scale = 1.0f / magnitude;
        x = scale * *(float *)arg1;
        y = scale * *(float *)((char *)arg1 + 4);
        z = scale * *(float *)((char *)arg1 + 8);
        s = (float)sin(magnitude);
        c = (float)cos(magnitude);
        t = 1.0f - c;
        xx = x * x;
        yy = y * y;
        zz = z * z;
        tx = t * x;
        ty = t * y;
        *(float *)((char *)arg0 + 0x58) = c + t * xx;
        *(float *)((char *)arg0 + 0x5C) = (y * tx) + (s * z);
        *(float *)((char *)arg0 + 0x60) = (z * tx) - (s * y);
        *(float *)((char *)arg0 + 0x64) = (y * tx) - (s * z);
        *(float *)((char *)arg0 + 0x68) = c + t * yy;
        *(float *)((char *)arg0 + 0x6C) = (z * ty) + (s * x);
        *(float *)((char *)arg0 + 0x70) = (z * tx) + (s * y);
        *(float *)((char *)arg0 + 0x74) = (z * ty) - (s * x);
        *(float *)((char *)arg0 + 0x78) = c + t * zz;
    } else {
        *(float *)((char *)arg0 + 0x58) = 1.0f;
        *(float *)((char *)arg0 + 0x5C) = 0.0f;
        *(float *)((char *)arg0 + 0x60) = 0.0f;
        *(float *)((char *)arg0 + 0x64) = 0.0f;
        *(float *)((char *)arg0 + 0x68) = 1.0f;
        *(float *)((char *)arg0 + 0x6C) = 0.0f;
        *(float *)((char *)arg0 + 0x70) = 0.0f;
        *(float *)((char *)arg0 + 0x74) = 0.0f;
        *(float *)((char *)arg0 + 0x78) = 1.0f;
    }
    *(float *)((char *)arg0 + 0xBC) = angle;
}
#pragma pop
extern float PSVECDotProduct(float *, float *);
extern void buildLookAtMatrix(float *, float *, void *, float *);
#pragma processor 7400
/* Aim the object at its look-at target (+0xE4) using a +Y up vector, then slide its position (+0x7C) along the direction at +0x70 to correct the distance. */
/* Look-at distance correction: aim the object at its look-at target (+0xE4) with a +Y up vector, then slide its position (+0x7C) along the facing direction (+0x70) so the projected distance changes toward `desired` by `gain`. */ void updateLookAtDistance(void *object, float gain, float desired) {
    float toTarget[3];
    float up[3];
    float dot;
    float delta;
    float step;
    char *obj = (char *)object;
    up[0] = 0.0f;
    up[1] = 1.0f;
    up[2] = 0.0f;
    buildLookAtMatrix((float *)(obj + 0x7C), (float *)(obj + 0xE4), object, up);
    toTarget[0] = *(float *)(obj + 0xE4) - *(float *)(obj + 0x7C);
    toTarget[1] = *(float *)(obj + 0xE8) - *(float *)(obj + 0x80);
    toTarget[2] = *(float *)(obj + 0xEC) - *(float *)(obj + 0x84);
    dot = PSVECDotProduct((float *)(obj + 0x70), toTarget);
    delta = dot - desired;
    step = delta * gain;
    *(float *)(obj + 0x7C) += *(float *)(obj + 0x70) * step;
    *(float *)(obj + 0x80) += *(float *)(obj + 0x74) * step;
    *(float *)(obj + 0x84) += *(float *)(obj + 0x78) * step;
}
#pragma processor 750
void fn_802751AC(void *arg0) {
    struct Vec3 {
        float x, y, z;
    };
    struct Mtx34 {
        float m[9];
        float pos[3];
    };
    struct Preset {
        struct Vec3 pos;
        struct Vec3 rot;
        int fovBits;
    };
    struct CamObj {
        char pad00[0x58];
        struct Mtx34 cur;
        char pad88[0x34];
        float fov;
        struct Mtx34 base;
    };
    struct CamObj *self = (struct CamObj *)arg0;
    struct Mtx34 localMtx;
    struct Preset preset;
    float rotRad[3];
    float scale;
    float mag;
    float x;
    float s;
    float c;
    float t;
    struct Preset *src = (struct Preset *)lbl_802FA788;
    float z;
    float y;

    float rx, ry, rz;
    float temp;

    preset.rot = src->rot;
    temp = preset.rot.x;
    rx = lbl_80564024 * temp;
    ry = lbl_80564024 * preset.rot.y;
    rz = lbl_80564024 * preset.rot.z;
    preset.pos = src->pos;
    preset.fovBits = src->fovBits;
    self->cur = self->base;
    localMtx.pos[0] = preset.pos.x;
    localMtx.pos[1] = preset.pos.y;
    localMtx.pos[2] = preset.pos.z;
    rotRad[2] = rz;
    rotRad[1] = ry;
    rotRad[0] = rx;

    mag = PSVECMag(rotRad);
    if (mag > lbl_80564020) {
        scale = lbl_80563FAC / mag;
        x = scale * rotRad[0];
        y = scale * rotRad[1];
        z = scale * rotRad[2];
        s = (float)sin(mag);
        c = (float)cos(mag);
        t = lbl_80563FAC - c;
        localMtx.m[0] = c + (t * (x * x));
        localMtx.m[1] = (y * (t * x)) + (s * z);
        localMtx.m[2] = (z * (t * x)) - (s * y);
        localMtx.m[3] = (y * (t * x)) - (s * z);
        localMtx.m[4] = c + (t * (y * y));
        localMtx.m[5] = (z * (t * y)) + (s * x);
        localMtx.m[6] = (z * (t * x)) + (s * y);
        localMtx.m[7] = (z * (t * y)) - (s * x);
        localMtx.m[8] = c + (t * (z * z));
    } else {
        float f0 = lbl_80563FB0;
        float f1 = lbl_80563FAC;
        localMtx.m[1] = f0;
        localMtx.m[0] = f1;
        localMtx.m[2] = f0;
        localMtx.m[3] = f0;
        localMtx.m[4] = f1;
        localMtx.m[5] = f0;
        localMtx.m[6] = f0;
        localMtx.m[7] = f0;
        localMtx.m[8] = f1;
    }

    transformPoint(self->cur.pos, localMtx.pos, &self->base);
    mat33Mul(self->cur.m, localMtx.m, &self->base);
    self->fov = *(float *)&preset.fovBits * lbl_80564024;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_80275410(const void *arg0)
{
  extern float lbl_802FA7A4[];
  extern float lbl_80564028;
  extern float lbl_8056402C;
  extern const float lbl_80563FE8;
  struct Matrix
  {
    int v[12];
  };
  struct Params
  {
    float a[7];
  };
  struct Work
  {
    float input[3];
    float ofs[3];
    Vec dir;
    struct Params params;
    float matrix[9];
    float axis[3];
  };
  char *self = (char *) arg0;
  char *state = *((char **) (((char *) arg0) + 0x140));
  struct Work w;
  float scale;
  float x;
  float s;
  float z;
  float mag;
  float y;
  float c;
  float t;
  struct Params *temp;
  w.dir = *((Vec *) (state + 0x2450));
  temp = (struct Params *) lbl_802FA7A4;
  *((struct Matrix *) (self + 0x58)) = *((struct Matrix *) (self + 0xC0));
  w.params = *temp;
  {
  float *temp2; __typeof__(w.input[0]) __reread38 = w.params.a[3] * lbl_80564024;
  temp2 = w.ofs;
  temp2[0] = lbl_80563FE8;
  w.ofs[1] = lbl_80564028;
  w.ofs[2] = lbl_8056402C;
  w.axis[0] = w.dir.x + w.ofs[0];
  w.axis[1] = w.dir.y + w.ofs[1];
  w.axis[2] = w.dir.z + w.ofs[2];
  w.input[0] = __reread38; }
  w.input[1] = lbl_80564024 * w.params.a[4];
  w.input[2] = (&w.params)->a[5 & 0xFF] * lbl_80564024;
  mag = PSVECMag(w.input);
  if (mag > lbl_80564020)
  {
    scale = lbl_80563FAC / mag;
    x = scale * w.input[0]; y = scale * w.input[1]; z = scale * w.input[2];
    s = (float) sin(mag); c = (float) cos(mag); t = lbl_80563FAC - c;
    w.matrix[0] = c + (t * (x * x));
    w.matrix[1] = (y * (t * x)) + (s * z);
    w.matrix[2] = (z * (t * x)) - (y * s);
    w.matrix[6] = (z * (t * x)) + (s * y);
    w.matrix[3] = (y * (t * x)) - (s * z);
    w.matrix[4] = c + (t * (y * y));
    w.matrix[5] = (s * x) + (z * (y * t));
    w.matrix[7] = (z * (t * y)) - (s * x);
    w.matrix[8] = c + (t * ((0, z * z)));
  }
  else
  {
    w.matrix[0] = lbl_80563FAC; w.matrix[1] = lbl_80563FB0; w.matrix[2] = lbl_80563FB0;
    w.matrix[3] = lbl_80563FB0; w.matrix[4] = lbl_80563FAC; w.matrix[5] = lbl_80563FB0;
    w.matrix[6] = lbl_80563FB0; w.matrix[7] = lbl_80563FB0; w.matrix[8] = lbl_80563FAC;
  }
  transformPoint(self + 0x7C, w.axis, self + 0xC0);
  mat33Mul(self + 0x58, w.matrix, self + 0xC0);
  *((float *) (self + 0xBC)) = w.params.a[6] * lbl_80564024;
}
#pragma pop

extern float lbl_80564030, lbl_80563FDC, lbl_80563FD8, lbl_80564024, lbl_80564020, lbl_80563FAC;
extern float lbl_802FA7C0[];
extern double sin(double), cos(double);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_802756A4(const void *arg0)
{
  extern float lbl_802FA7C0[];
  extern float lbl_80564030;
  extern float lbl_80563FDC;
  extern float lbl_80563FD8;
  struct Matrix
  {
    int v[12];
  };
  struct Params
  {
    float a[7];
  };
  struct Work
  {
    float input[3];
    float ofs[3];
    Vec dir;
    struct Params params;
    float matrix[9];
    float axis[3];
  };
  char *self = (char *) arg0;
  char *state = *((char **) (((char *) arg0) + 0x140));
  struct Work w;
  float mag;
  float scale;
  float x;
  float y;
  float z;
  float s;
  float c;
  float t;
  struct Params *temp;
  struct Params *temp2;
  w.dir = *((Vec *) (state + 0x2538));
  temp2 = (struct Params *) lbl_802FA7C0;
  temp = temp2;
  *((struct Matrix *) (self + 0x58)) = *((struct Matrix *) (self + 0xC0));
  w.params = *temp;
  { __typeof__(w.input[0]) __reread38 = w.params.a[3] * lbl_80564024;
  w.ofs[0] = lbl_80564030;
  w.ofs[1] = lbl_80563FDC;
  w.ofs[2] = lbl_80563FD8;
  w.axis[0] = w.dir.x + w.ofs[0];
  w.axis[1] = w.dir.y + w.ofs[1];
  w.axis[2] = w.dir.z + w.ofs[2];
  w.input[0] = __reread38; }
  w.input[1] = lbl_80564024 * w.params.a[4];
  w.input[2] = w.params.a[5] * lbl_80564024;
  mag = PSVECMag(w.input);
  if (mag > lbl_80564020)
  {
    scale = lbl_80563FAC / mag;
    x = scale * w.input[0];
    y = scale * w.input[1];
    z = scale * w.input[2];
    s = (float) sin(mag);
    c = (float) cos(mag);
    t = lbl_80563FAC - c;
    w.matrix[0] = c + (t * (x * x));
    w.matrix[1] = (s * z) + (y * (t * x));
    w.matrix[2] = (z * (t * x)) - (y * s);
    w.matrix[3] = (y * (t * x)) - (s * z);
    w.matrix[4] = c + (t * (y * y));
    w.matrix[6] = (z * (t * x)) + (s * y);
    w.matrix[5] = (s * x) + (z * (t * y));
    w.matrix[7] = (z * (t * y)) - (s * x);
    w.matrix[8] = c + (t * (z * z));
  }
  else
  {
    w.matrix[0] = lbl_80563FAC;
    w.matrix[1] = lbl_80563FB0;
    w.matrix[2] = lbl_80563FB0;
    w.matrix[3] = lbl_80563FB0;
    w.matrix[4] = lbl_80563FAC;
    w.matrix[5] = lbl_80563FB0;
    w.matrix[6] = lbl_80563FB0;
    w.matrix[7] = lbl_80563FB0;
    w.matrix[8] = lbl_80563FAC;
  }
  transformPoint(self + 0x7C, w.axis, self + 0xC0);
  mat33Mul(self + 0x58, w.matrix, self + 0xC0);
  *((float *) (self + 0xBC)) = w.params.a[6] * lbl_80564024;
}

extern float lbl_802FA7DC[];
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_80275938(void *arg0) {
    struct Vec3 {
        float x, y, z;
    };
    struct Mtx34 {
        float m[9];
        float pos[3];
    };
    struct Preset {
        struct Vec3 pos;
        struct Vec3 rot;
        int fovBits;
    };
    struct CamObj {
        char pad00[0x58];
        struct Mtx34 cur;
        char pad88[0x34];
        float fov;
        struct Mtx34 base;
    };
    struct CamObj *self = (struct CamObj *)arg0;
    struct Mtx34 localMtx;
    struct Preset preset;
    float rotRad[3];
    float mag;
    float scale;
    float x;
    float s;
    float c;
    float t;
    struct Preset *src = (struct Preset *)lbl_802FA7DC;
    float z;
    float y;

    float rx, ry, rz;
    float temp;

    preset.rot = src->rot;
    temp = preset.rot.x;
    rx = lbl_80564024 * temp;
    ry = lbl_80564024 * preset.rot.y;
    rz = lbl_80564024 * preset.rot.z;
    preset.pos = src->pos;
    preset.fovBits = src->fovBits;
    self->cur = self->base;
    localMtx.pos[2] = preset.pos.z;
    localMtx.pos[1] = preset.pos.y;
    localMtx.pos[0] = preset.pos.x;
    rotRad[0] = rx;
    rotRad[1] = ry;
    rotRad[2] = rz;

    mag = PSVECMag(rotRad);
    if (mag > lbl_80564020) {
        scale = lbl_80563FAC / mag;
        x = scale * rotRad[0];
        y = scale * rotRad[1];
        z = scale * rotRad[2];
        s = (float)sin(mag);
        c = (float)cos(mag);
        t = lbl_80563FAC - c;
        localMtx.m[0] = c + (t * (x * x));
        localMtx.m[4] = c + (t * (y * y));
        localMtx.m[8] = c + (t * (z * z));
        localMtx.m[1] = (y * (t * x)) + (s * z);
        localMtx.m[3] = (y * (t * x)) - (s * z);
        localMtx.m[2] = (z * (t * x)) - (s * y);
        localMtx.m[6] = (z * (t * x)) + (s * y);
        localMtx.m[5] = (z * (t * y)) + (s * x);
        localMtx.m[7] = (z * (t * y)) - (s * x);
    } else {
        float f0 = lbl_80563FB0;
        float f1 = lbl_80563FAC;
        localMtx.m[1] = f0;
        localMtx.m[0] = f1;
        localMtx.m[2] = f0;
        localMtx.m[3] = f0;
        localMtx.m[4] = f1;
        localMtx.m[5] = f0;
        localMtx.m[6] = f0;
        localMtx.m[7] = f0;
        localMtx.m[8] = f1;
    }

    transformPoint(self->cur.pos, localMtx.pos, &self->base);
    mat33Mul(self->cur.m, localMtx.m, &self->base);
    self->fov = *(float *)&preset.fovBits * lbl_80564024;
}
#pragma pop

#pragma pop
extern float sCurrentGameTime, lbl_8055F588, lbl_80563FC4, lbl_80563FD8, lbl_80564040;
extern double lbl_80564038;
extern double fmodThunk(float, double);
extern int probeGroundSurface(void *, float *);
#pragma processor 750
/* Orbit camera used by modes 27/28/30: puts the camera on a circle of the given radius around the
 * followed object's position, spinning at the given rate (angle = rate * game time, kept at +0x15C),
 * probes the ground for the height (keeping the last good height when the probe fails), adds the given
 * height, and builds the look-at matrix toward the object with a fixed FOV. */
void placeOrbitCamera(void *arg0, float farg0, float farg1, float farg2)
{
  struct Vec3
  {
    float x;
    float y;
    float z;
  };
  struct Vec3 pos;
  struct Vec3 offset;
  struct Vec3 temp;
  struct Vec3 up;
  char *p = (char *) arg0;
  float angle;
  float s;
  float c;
  float py;
  float factor;
  angle = (float) fmodThunk(farg2 * sCurrentGameTime, 6.2831854820251465);
  *((float *) (p + 0x15C)) = angle;
  s = farg0 * ((float) sin(angle));
  c = farg0 * ((float) cos(*((float *) (p + 0x15C))));
  offset.y = lbl_80563FB0;
  offset.z = s;
  offset.x = c;
  pos.x = (*((float *) (p + 0xE4))) + offset.x;
  pos.y = (*((float *) (p + 0xE8))) + offset.y;
  pos.z = (*((float *) (p + 0xEC))) + offset.z;
  if (probeGroundSurface(p + 0x1EC, (float *) (&pos)) == 0)
  {
    float temp2;
    factor = lbl_80563FC4;
    py = lbl_80563FD8 + lbl_8055F588;
    pos.y = py;
    temp2 = pos.z;
    temp.z = temp2 + (factor * ((*((float *) (p + 0xEC))) - temp2));
    temp.y = pos.y + (factor * ((*((float *) (p + 0xE8))) - pos.y));
    temp.x = pos.x + (factor * ((*((float *) (p + 0xE4))) - ((0, pos.x))));
    pos.x = temp.x;
    pos.y = temp.y;
    pos.z = temp.z;
  }
  else
  {
    lbl_8055F588 = pos.y;
  }
  pos.y += farg1;
  up.x = lbl_80563FB0;
  up.y = lbl_80563FAC;
  up.z = lbl_80563FB0;
  __repair_rows: { buildLookAtMatrix((float *) (&pos), (float *) (p + 0xE4), arg0, (float *) (&up)); }
if (0) goto __repair_rows;
  *((float *) (p + 0xBC)) = lbl_80564040;
}
#pragma push
#pragma use_lmw_stmw off
void fn_80275D0C(void *arg0, void *arg1) {
    struct Mtx34 {
        float m[9];
        float pos[3];
    };
    struct Basis {
        float right[3];
        float up[3];
        float fwd[3];
        float pos[3];
    };
    struct Preset {
        float pos[3];
        float rot[3];
        float fov;
    };
    struct CamObj {
        char pad00[0x58];
        struct Mtx34 cur;
        char pad88[0x34];
        float fov;
        struct Basis base;
    };
    extern struct Preset lbl_802FA7F8;
    struct CamObj *self = (struct CamObj *)arg0;
    struct Mtx34 localMtx;
    struct Basis basis;
    struct Preset preset;
    float rotRad[3];
    float mag;
    float x, s, z, y;
    float c, t;

    preset = lbl_802FA7F8;
    self->cur = *(struct Mtx34 *)&self->base;
    basis.pos[0] = self->base.pos[0];
    basis.pos[1] = self->base.pos[1];
    basis.pos[2] = self->base.pos[2];
    basis.fwd[0] = self->base.fwd[0];
    basis.fwd[1] = self->base.fwd[1];
    basis.fwd[2] = self->base.fwd[2];
    basis.up[0] = 0.0f;
    basis.up[1] = 1.0f;
    basis.up[2] = 0.0f;

    PSVECCrossProduct(basis.up, basis.fwd, basis.right);
    PSVECCrossProduct(basis.fwd, basis.right, basis.up);

    localMtx.pos[1] = preset.pos[1];
    localMtx.pos[0] = preset.pos[0];
    localMtx.pos[2] = preset.pos[2];
    rotRad[0] = preset.rot[0] * lbl_80564024;
    rotRad[1] = preset.rot[1] * lbl_80564024;
    rotRad[2] = preset.rot[2] * lbl_80564024;

    mag = PSVECMag(rotRad);
    if (mag > 0.0001f) {
        float invMag = 1.0f / mag;
        x = invMag * rotRad[0];
        y = invMag * rotRad[1];
        z = invMag * rotRad[2];
        s = (float)sin(mag);
        c = (float)cos(mag);
        localMtx.m[0] = c + (1.0f - c) * (x * x);
        localMtx.m[4] = c + (1.0f - c) * (y * y);
        localMtx.m[8] = c + (1.0f - c) * (z * z);
        localMtx.m[1] = y * ((1.0f - c) * x) + s * z;
        localMtx.m[3] = y * ((1.0f - c) * x) - s * z;
        localMtx.m[2] = z * ((1.0f - c) * x) - s * y;
        localMtx.m[6] = z * ((1.0f - c) * x) + s * y;
        localMtx.m[5] = z * ((1.0f - c) * y) + s * x;
        localMtx.m[7] = z * ((1.0f - c) * y) - s * x;
    } else {
        localMtx.m[0] = 1.0f;
        localMtx.m[1] = 0.0f;
        localMtx.m[2] = 0.0f;
        localMtx.m[3] = 0.0f;
        localMtx.m[4] = 1.0f;
        localMtx.m[5] = 0.0f;
        localMtx.m[6] = 0.0f;
        localMtx.m[7] = 0.0f;
        localMtx.m[8] = 1.0f;
    }

    transformPoint(self->cur.pos, localMtx.pos, &basis);
    mat33Mul(self->cur.m, localMtx.m, &basis);
    self->fov = preset.fov * 0.017453292f;
}
#pragma pop
#pragma pop
/* Camera mode 21: make the view transform (0x1A4) and angle (0x1D4) an outside system stored for this camera the ones in use (0x058/0x0BC), for applyCameraBlendTransform to hand to the renderer. */ void applyCameraViewMatrix(void *camera) {
    /* Camera mode 21: make the view transform and angle an outside system stored
     * for this camera (0x1A4/0x1D4) the ones in use (0x058/0x0BC), for applyCameraBlendTransform
     * to hand to the renderer.  See the Camera struct in src/auto/text_80265DD8_.c. */
    *(int *)((char *)camera + 0x58) = *(int *)((char *)camera + 0x1A4);
    *(int *)((char *)camera + 0x5C) = *(int *)((char *)camera + 0x1A8);
    *(int *)((char *)camera + 0x60) = *(int *)((char *)camera + 0x1AC);
    *(int *)((char *)camera + 0x64) = *(int *)((char *)camera + 0x1B0);
    *(int *)((char *)camera + 0x68) = *(int *)((char *)camera + 0x1B4);
    *(int *)((char *)camera + 0x6C) = *(int *)((char *)camera + 0x1B8);
    *(int *)((char *)camera + 0x70) = *(int *)((char *)camera + 0x1BC);
    *(int *)((char *)camera + 0x74) = *(int *)((char *)camera + 0x1C0);
    *(int *)((char *)camera + 0x78) = *(int *)((char *)camera + 0x1C4);
    *(int *)((char *)camera + 0x7C) = *(int *)((char *)camera + 0x1C8);
    *(int *)((char *)camera + 0x80) = *(int *)((char *)camera + 0x1CC);
    *(int *)((char *)camera + 0x84) = *(int *)((char *)camera + 0x1D0);
    *(float *)((char *)camera + 0xBC) = *(float *)((char *)camera + 0x1D4);
}

/* Camera mode 25: refresh the camera from the running blend record and copy its view matrix into +0x58 and FOV into +0xBC. */ void applyCameraBlendTransform(CamState *camera) {
    /* Camera mode 25: copy the shared default-camera record's view matrix, translation
     * vector and trailing FOV float into this camera at +0x58 and +0xBC. */
    getCurrentCameraTransform((int)&camera->viewMatrix, (int)camera + 0xBC);
}

int setupCameraForMode(int, int);
int getCurrentCameraTransform(int, int);
int fn_80274730(void *, float, float, float, float);
void setCameraMode22Preset(int camera) {
    /* Handle camera mode 22 by routing through preset/mode 4 (setupCameraForMode), the same transform path as modes 4-8/23. */
    setupCameraForMode(4, camera);
}
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
