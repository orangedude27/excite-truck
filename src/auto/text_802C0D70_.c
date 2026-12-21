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

extern void MRModel_ReleaseModel(int);

extern char gSkyModelResourceId[4];
extern void releaseModelHandleSlot(int *queue);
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
    /* Update the cached sun direction (gSunDirection) for the given resource id:
       read the direction at +0x24 from the "sun" item's value in that resource, or
       fall back to the defaults (0, 250, -150) when the resource is -1 or the
       lookup fails; then scale by -1, normalize, clamp the elevation to the sun's
       minimum angle and hand the vector to the draw list as the global light
       direction. Skipped while the cached id already matches. */
    extern char gSunResourceId[4];
    extern char sSunItemName[4];
    extern float gSunDirection[3];
    extern float lbl_80564E38;   /* default sun direction x: 0.0f */
    extern float lbl_80564E3C;   /* default sun direction y: 250.0f */
    extern float lbl_80564E40;   /* default sun direction z: -150.0f */
    extern float lbl_80564E44;   /* direction scale: -1.0f */
    extern int findMRJTItemValue(char *, void **);
    extern void PSVECNormalize(float *, float *);
    extern void clampSunDirectionElevation(float *);
    extern void DrawList_setGlobalDirection(float *);
    void *itemValue;
    float vector[3];

    if (*(int *)gSunResourceId != resourceId) {
        *(int *)gSunResourceId = resourceId;
        itemValue = 0;
        if (resourceId == -1) {
            goto default_values;
        }
        if (((int (*)(int, char *, void **))findMRJTItemValue)(resourceId, sSunItemName, &itemValue) == 0) {
            goto default_values;
        }
        gSunDirection[0] = *(float *)((char *)itemValue + 0x24);
        gSunDirection[1] = *(float *)((char *)itemValue + 0x28);
        gSunDirection[2] = *(float *)((char *)itemValue + 0x2C);
        goto values_ready;

    default_values:
        gSunDirection[0] = lbl_80564E38;
        gSunDirection[1] = lbl_80564E3C;
        gSunDirection[2] = lbl_80564E40;

    values_ready:
        vector[0] = gSunDirection[0] * lbl_80564E44;
        vector[1] = gSunDirection[1] * lbl_80564E44;
        vector[2] = gSunDirection[2] * lbl_80564E44;
        PSVECNormalize(vector, vector);
        clampSunDirectionElevation(vector);
        DrawList_setGlobalDirection(vector);
    }
}
#pragma scheduling on
/* Load the "sky.mod" model resource (if registered), register it and cache its id in the sun resource handle, then apply its sun direction (or the defaults on failure). */ void loadSkyModelSunDirection(void) {
    /* Load the "sky.mod" resource and apply its sun direction (or defaults on failure). */
    extern char gSkyModelResourceId[4];
    extern char lbl_8055CF98[4];
    extern int isResourceRegistered(char (*)[4]);
    extern int callCallback(void *, char (*)[4]);
    extern int mrModelCreateInstance(char (*)[4], int, int);
    extern void updateSunDirection(int);
    extern void MRModel_LoadModel(void);
    void *modelPath;
    s32 modelResourceId = -1;

    *(s32 *)gSkyModelResourceId = -1;
    if (isResourceRegistered(&lbl_8055CF98) != 0) {
        modelPath = &lbl_8055CF98;
        modelResourceId = callCallback((void *)MRModel_LoadModel, (char (*)[4])modelPath);
        if (modelResourceId != 0) {
            modelResourceId = ((int (*)(char (*)[4], int, int, int))mrModelCreateInstance)((char (*)[4])modelPath, modelResourceId, 0, 0);
        } else {
            modelResourceId = -1;
        }
        *(s32 *)gSkyModelResourceId = modelResourceId;
    }
    updateSunDirection(*(s32 *)gSkyModelResourceId);
}
#pragma scheduling on
/* Release a handle slot if it holds a valid handle, then mark the slot empty. */
void releaseModelHandleSlot(int *slot) {
    s32 handle;
    handle = *slot;
    if (handle != -1) {
        MRModel_ReleaseModel(handle);
        *slot = -1;
    }
}

/* Release the loaded "sky.mod" resource handle held in gSkyModelResourceId, if any. */
/* Release the loaded "sky.mod" model resource handle cached in gSkyModelResourceId. */ void releaseSkyModelResourceHandle(void) {
    releaseModelHandleSlot((int *)&gSkyModelResourceId);
}
#pragma pop

extern float *DrawList_getCurrentMatrix(float);
extern void MRModel_SetInstanceTransform(int, float *);
extern void drawSnowWeather(void);
extern void updateSunFlarePosition(char *);
extern int isResourceRegistered(char (*)[4]);
extern int callCallback(void *, char (*)[4]);
extern int mrModelCreateInstance(char (*)[4], int, int);
extern char gSunResourceId[4];
extern char lbl_8055CF98[4];
extern float gSunDirection[3];
extern float lbl_80564E38;
extern void updateSunDirection(int);
extern float lbl_80564E3C;
extern float lbl_80564E40;
extern float lbl_80564E44;
extern int findMRJTItemValue(char *, void **);
extern void PSVECNormalize(float *, float *);
extern void clampSunDirectionElevation(float *);
extern void DrawList_setGlobalDirection(float *);
extern void loadSkyModelSunDirection(void);
extern void MRModel_LoadModel(void);
extern float lbl_80564E48;
#pragma push
#pragma opt_propagation off
/* If a sun/light resource handle is set, build an identity matrix with translation
 * copied from the drawlist base and apply it to that resource; then run the per-frame
 * tick and advance the sun position using the global sun direction vector. */
/* Per-frame sun pass: apply an identity-rotation, drawlist-translated instance transform to the sun light resource, draw the snow weather, then advance the sun flare position. */ void updateSunLightEffects(void) {
    float matrix[12];
    float *drawlistBase;
    if (*(int *)gSunResourceId != -1) {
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
        MRModel_SetInstanceTransform(*(int *)gSunResourceId, matrixPtr);
    }
    drawSnowWeather();
    updateSunFlarePosition((char *)gSunDirection);
}
#pragma pop
/* Invalidate the cached sun resource id, then reload the sky resource and reapply its sun direction. */
void reloadSunDirection(void) {
    *(s32 *)gSunResourceId = -1;
    loadSkyModelSunDirection();
}

#pragma inline off(releaseSkyModelResourceHandle)
/* Forward to releaseSkyModelResourceHandle, which releases the loaded "sky.mod" resource handle. */
/* Thin wrapper: forwards to releaseSkyModelResourceHandle, releasing the cached "sky.mod" model handle. */ void releaseSkyModelHandle(void) {
    releaseSkyModelResourceHandle();
}
/* Thin wrapper: forwards to the per-frame sun/light update, updateSunLightEffects. */ void updateSunLightEffectsThunk(void) {
    /* Forward to the sun/light per-frame tick (updateSunLightEffects). */
    updateSunLightEffects();
}

/* Selects the sun/light resource, resolving -1 to the default id held in gSkyModelResourceId. */
/* Apply the given sun resource id, falling back to the cached sky model resource id when it is -1. */ void updateSunDirectionOrDefault(int resourceId) {
    if (resourceId == -1) {
        updateSunDirection(*(s32 *)gSkyModelResourceId);
    } else {
        updateSunDirection(resourceId);
    }
}

