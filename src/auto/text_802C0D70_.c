// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed long s32;
extern const float minSunElevationRadians;   /* minimum sun elevation angle, radians */
extern float halfTurnDegrees;         /* degrees-per-radian factor (180) */
extern float piRadians;
extern char lbl_8034AE98[];
extern double mslSqrt(double);
extern double atan(double);
extern double cos(double);
extern double sin(double);
extern void Abend_Log(char *, ...);

extern void fn_802C6CF8(int);

extern char lbl_8055FB18[4];
extern void fn_802C0FD4(int *queue);
#pragma push
#pragma dont_inline on
#pragma push
#pragma processor 750
/* Clamp a direction vector's elevation to the minimum sun angle: when the angle is too low, log it in degrees and rescale the vector to that angle. */
void clampSunDirectionElevation(float *direction) {
#pragma scheduling invalid_target
    struct Vec3 { float x, y, z; };
    struct Vec3 *dir = (struct Vec3 *)direction;
    float xzLength;
    float negativeY;
    float zSquared, xSquared;
    zSquared = dir->z * dir->z;
    xSquared = dir->x * dir->x;
    xzLength = (float)mslSqrt((double)(xSquared + zSquared));
    negativeY = -dir->y;
    if ((float)atan(negativeY / xzLength) < minSunElevationRadians) {
        Abend_Log(lbl_8034AE98, halfTurnDegrees * (float)atan(negativeY / xzLength) / piRadians,
                    halfTurnDegrees * minSunElevationRadians / piRadians, halfTurnDegrees);
        dir->x *= (float)cos(minSunElevationRadians) / xzLength;
        dir->y = -(float)sin(minSunElevationRadians);
        dir->z *= (float)cos(minSunElevationRadians) / xzLength;
    }
}
#pragma pop

#pragma scheduling invalid_target
void updateSunDirection(int resourceId) {
    /* Update the cached sun direction/light vector for the given resource id,
     * loading direction data from the resource when available or falling back
     * to defaults, then normalizing and applying it. */
    extern char lbl_8055FB14[4];
    extern char lbl_8055CF90[4];
    extern float lbl_804C0800[3];
    extern float lbl_80564E38;
    extern float lbl_80564E3C;
    extern float lbl_80564E40;
    extern float lbl_80564E44;
    extern int findMRJTItemValue(char *, void **);
    extern void PSVECNormalize(float *, float *);
    extern void clampSunDirectionElevation(float *);
    extern void DrawList_setGlobalDirection(float *);
    void *sp8;
    float vector[3];

    if (*(int *)lbl_8055FB14 != resourceId) {
        *(int *)lbl_8055FB14 = resourceId;
        sp8 = 0;
        if (resourceId == -1) {
            goto default_values;
        }
        if (((int (*)(int, char *, void **))findMRJTItemValue)(resourceId, lbl_8055CF90, &sp8) == 0) {
            goto default_values;
        }
        lbl_804C0800[0] = *(float *)((char *)sp8 + 0x24);
        lbl_804C0800[1] = *(float *)((char *)sp8 + 0x28);
        lbl_804C0800[2] = *(float *)((char *)sp8 + 0x2C);
        goto values_ready;

    default_values:
        lbl_804C0800[0] = lbl_80564E38;
        lbl_804C0800[1] = lbl_80564E3C;
        lbl_804C0800[2] = lbl_80564E40;

    values_ready:
        vector[0] = lbl_804C0800[0] * lbl_80564E44;
        vector[1] = lbl_804C0800[1] * lbl_80564E44;
        vector[2] = lbl_804C0800[2] * lbl_80564E44;
        PSVECNormalize(vector, vector);
        clampSunDirectionElevation(vector);
        DrawList_setGlobalDirection(vector);
    }
}
#pragma scheduling on
void fn_802C0F4C(void) {
    /* Load the "sky.mod" resource and apply its sun direction (or defaults on failure). */
    extern char lbl_8055FB18[4];
    extern char lbl_8055CF98[4];
    extern int fn_8012C33C(char (*)[4]);
    extern int fn_802B2C34(void *, char (*)[4]);
    extern int fn_802C6DC4(char (*)[4], int, int);
    extern void updateSunDirection(int);
    extern void MRModel_LoadModel(void);
    void *resourceName;
    s32 resourceId = -1;

    *(s32 *)lbl_8055FB18 = -1;
    if (fn_8012C33C(&lbl_8055CF98) != 0) {
        resourceName = &lbl_8055CF98;
        resourceId = fn_802B2C34((void *)MRModel_LoadModel, (char (*)[4])resourceName);
        if (resourceId != 0) {
            resourceId = ((int (*)(char (*)[4], int, int, int))fn_802C6DC4)((char (*)[4])resourceName, resourceId, 0, 0);
        } else {
            resourceId = -1;
        }
        *(s32 *)lbl_8055FB18 = resourceId;
    }
    updateSunDirection(*(s32 *)lbl_8055FB18);
}
#pragma scheduling on
/* Release a handle slot if it holds a valid handle, then mark the slot empty. */
void fn_802C0FD4(int *slot) {
    s32 handle;
    handle = *slot;
    if (handle != -1) {
        fn_802C6CF8(handle);
        *slot = -1;
    }
}

/* Release the loaded "sky.mod" resource handle held in lbl_8055FB18, if any. */
void fn_802C1018(void) {
    fn_802C0FD4((int *)&lbl_8055FB18);
}
#pragma pop

extern float *DrawList_getCurrentMatrix(float);
extern void MRModel_SetInstanceTransform(int, float *);
extern void drawSnowWeather(void);
extern void fn_8029231C(char *);
extern int fn_8012C33C(char (*)[4]);
extern int fn_802B2C34(void *, char (*)[4]);
extern int fn_802C6DC4(char (*)[4], int, int);
extern char lbl_8055FB14[4];
extern char lbl_8055CF98[4];
extern float lbl_804C0800[3];
extern float lbl_80564E38;
extern void updateSunDirection(int);
extern float lbl_80564E3C;
extern float lbl_80564E40;
extern float lbl_80564E44;
extern int findMRJTItemValue(char *, void **);
extern void PSVECNormalize(float *, float *);
extern void clampSunDirectionElevation(float *);
extern void DrawList_setGlobalDirection(float *);
extern void fn_802C0F4C(void);
extern void MRModel_LoadModel(void);
extern float lbl_80564E48;
#pragma push
#pragma opt_propagation off
/* If a sun/light resource handle is set, build an identity matrix with translation
 * copied from the drawlist base and apply it to that resource; then run the per-frame
 * tick and advance the sun position using the global sun direction vector. */
void fn_802C1020(void) {
    float matrix[12];
    float *drawlistBase;
    if (*(int *)lbl_8055FB14 != -1) {
        float *matrixPtr = matrix;
        matrix[1] = lbl_80564E38;
        matrix[0] = lbl_80564E48;
        matrix[2] = lbl_80564E38;
        matrix[3] = lbl_80564E38;
        matrix[4] = lbl_80564E48;
        matrix[5] = lbl_80564E38;
        matrix[6] = lbl_80564E38;
        matrix[7] = lbl_80564E38;
        matrix[8] = lbl_80564E48;
        drawlistBase = DrawList_getCurrentMatrix(lbl_80564E48);
        matrix[9] = drawlistBase[9];
        matrix[10] = drawlistBase[10];
        matrix[11] = drawlistBase[11];
        MRModel_SetInstanceTransform(*(int *)lbl_8055FB14, matrixPtr);
    }
    drawSnowWeather();
    fn_8029231C((char *)lbl_804C0800);
}
#pragma pop
/* Invalidate the cached sun/light resource id, then reload the sky resource and reapply its sun direction. */
void fn_802C10B8(void) {
#define gSunResourceId lbl_8055FB14
    *(s32 *)gSunResourceId = -1;
#undef gSunResourceId
    fn_802C0F4C();
}

#pragma inline off(fn_802C1018)
/* Forward to fn_802C1018, which releases the loaded "sky.mod" resource handle. */
void fn_802C10C4(void) {
    fn_802C1018();
}
void fn_802C10C8(void) {
    /* Forward to the sun/light per-frame tick (fn_802C1020). */
    fn_802C1020();
}

/* Selects the sun/light resource, resolving -1 to the default id held in lbl_8055FB18. */
void fn_802C10CC(int resourceId) {
    if (resourceId == -1) {
        updateSunDirection(*(s32 *)lbl_8055FB18);
    } else {
        updateSunDirection(resourceId);
    }
}

