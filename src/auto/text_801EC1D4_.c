// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
//
// READABILITY PASS (2026-06-27c), done with the only tools that work under the
// long-standing harness bug (polish_function / make_readable / compile_and_diff /
// release_function strip their target_function argument): edit_file (guard-verified
// "every matched function still matches" after each edit) + rename_symbol.
//  - data labels named: lbl_8033A060 -> gVehicleUiStringPool (this unit's .data
//    format/entry-name pool), lbl_8033A0B0 -> gVehicleStringPool (vehicle loader
//    pool: "draw_player_wheel", "%s.car/lod.val", "%s.car/%s%d.mod", ...),
//    lbl_8055AFCC -> sScanfFloatPairFormat ("%f, %f"), lbl_8055AFD4 ->
//    sNumberedNameFormat ("%s%d"), lbl_8055AFDC/FE4 -> sPropertyVal1Label/
//    sPropertyVal2Label ("val1"/"val2"), lbl_8055AFEC -> sCarExtension (".car"),
//    lbl_8055AFF4 -> sCarPathFormat ("%s.car"), lbl_8055B080 -> sBonesetSectionName
//    ("boneset"), lbl_8055B088 -> sTwelvePointThree (12.3f, address used as the
//    first gauge id), lbl_8055B090 -> sChassisPropertyLabel ("Chassis").
//  - .sdata2 constants named: lbl_80562E88 -> sZeroPointZero (0.0f), lbl_80562E90 ->
//    sUnitFloatOne (1.0f), lbl_80562E8C -> sInchToMeter (0.0254f), lbl_80562E98 ->
//    sMirrorScale (-1.0f), lbl_80562ECC -> sGaugeRangeFraction (0.444444f),
//    lbl_80562ED0/ED4 -> sTempGaugeRangeHigh/Low (254.778/254.222).
//  - fn_801EC59C_parent_get/_property_get/_getv -> getPartChild /
//    setVectorFromProperty / getPropertyVector (+ call sites), duplicate comment
//    lines above getSavedRenderState / getSavedAmbientLightSlot removed, and
//    purpose comments refreshed on setupVehicleDashboard and setupSlopeFromPoints.
//  - readable FLAGS could not be recorded for any function (tools broken); source is
//    named and commented, which is what a porter reads.
// NEXT (needs a working judge): file_status still shows this object emitting its own
// "%f, %f" / "%s%d" / 0.0f / -1.0f / 1.0f (.sdata/.sdata2 "> only yours") instead of
// referencing the shared pool entries; pointing setupGaugeFromConfig's sscanf/sprintf
// format arguments and the 0.0f/-1.0f/1.0f uses at the extern labels
// (sScanfFloatPairFormat, sNumberedNameFormat, sZeroPointZero, sMirrorScale,
// sUnitFloatOne) should drop those duplicates — verify the codegen, since the extern
// form adds a lis/addi.

/* A model part's pose as the part draw calls take it: a 3x3 rotation and scale
 * followed by the translation, twelve floats in all.  Mirroring a part (the
 * other side of a vehicle) negates its first axis, the first three floats. */
typedef struct { float values[12]; } PartPose;
typedef struct { float rot[9]; } PartPoseRot;
typedef struct { float pos[3]; } PartPosePos;
extern void fn_802E317C(const char *, ...);
extern void MRModel_SubmitInstanceAt(int, void *, int, int);
extern int queueVec3Thunk(int, void *, int, float);
extern float *DrawList_getCurrentMatrix();
extern float sMirrorScale;
extern float sUnitFloatOne;
void updateVehicleModel(void *);
void drawVehicleParts(void *);
void drawVehicleWheels(void *);
void drawPlayerVehicle(void *);
#pragma cplusplus on
/* A parsed value-file config section (chassis/resource tables from a *.val file). */
struct ConfigSection {
    virtual ConfigSection *getSection(char *);
    virtual int hasEntry(char *);
    virtual int hasSection(char *);
    virtual int getValue(char *);
    virtual int unused4(char *);
    virtual int getInt(char *);
};
#pragma cplusplus reset
extern long gCarEffectIdTable[]; /* up to 8 live vehicle render objects, by render slot */
extern char sVehicleRenderVtable[];
extern char gVehicleStringPool[];
__declspec(section ".sdata") extern char sCarExtension[];
__declspec(section ".sdata") extern char sCarPathFormat[];
void initVehicleWheels(void *, void *);
void loadResourceConfig(void *, void *, int, int);
void *getSceneState(void);
void refreshVehicleEffectState(void *, long);
long getRacerStateBlock(void);
void setupVehicleDashboard(long, long);
void MRModel_ReleaseModel(long);

#pragma push
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
void fn_80128668(void*);
void destroyModelHandle(void);
void drawVehiclesForPass(long, long);
long GetPlayerCarIndex(long);
long isInteriorViewEnabled(long);
float setGlobalDrawScalar(void *, float);
void drawVehicleInteriorView(void *);
void applyOwnerDrawScaleToRender(void *);
float GetWheelTireRadius(long);
long fn_80201018(long, void *, long);
long isVehicleOwnerEffectPending();
extern unsigned int gPlayerCarRender;
void drawWheelInstanceIfVisible(void *, long, void *, float);
void fn_801EFC90(long, long, void *);
extern float sSavedRenderState[3]; /* saved render state; [2] = draw scale */
extern unsigned int gPlayerCarRender;
long isVehicleOwnerEffectPending();
extern float s_floatEpsilon[];
/* UI default light colours (packed RGB): muted blue-gray diffuse and warm
 * cream ambient, used as the saved render state for the vehicle effect pass. */
#define UI_LIGHT_DIFFUSE_MODE0 0x00555766
#define UI_LIGHT_AMBIENT 0x00FFF5D9
void initSavedRenderStateLights(void) {
    /* Seed the saved render state with the UI's default light colours: a muted
     * blue-gray diffuse and a warm cream ambient, applied (and later restored)
     * around the vehicle-render effect pass in drawVehiclesForPass. */
    ((unsigned int *)sSavedRenderState)[0] = UI_LIGHT_DIFFUSE_MODE0;
    ((unsigned int *)sSavedRenderState)[1] = UI_LIGHT_AMBIENT;
}

/* Returns the saved UI render-state block ([0]/[1] packed diffuse/ambient
 * light colours, [2] the draw scale). */ void *getSavedRenderState(void) {
    return sSavedRenderState;
}

/* Returns a pointer to the saved ambient-light colour slot
 * (sSavedRenderState[1]) of the UI render state. */ void *getSavedAmbientLightSlot(void) {
    return &sSavedRenderState[1];
}

extern double atan2Thunk(float,float);
extern void boundedSprintf(void *,int,const char *,...);
extern int createModelHandle(int,const char *,int);
extern void Abend_Panic(const char *,...);
extern float sZeroPointZero;
extern char gVehicleUiStringPool[];
__declspec(section ".sdata") extern char sScanfFloatPairFormat[];
__declspec(section ".sdata") extern char sNumberedNameFormat[];
extern int sscanf(const char *,...);
/* One parsed gauge point: a needle position and its needle angle. */
typedef struct {
    float pos;
    float angle;
} GaugePoint;
/* A parsed gauge: model handle, cached first/last needle positions, up to 8 points. */
typedef struct {
    int handle;
    float first;
    float last;
    GaugePoint points[8];
    int count;
    int id;
} Gauge;
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
#pragma cplusplus on
#pragma processor 750
/* Reads a gauge's config entry and up to 8 points from a value-file config
 * section: the entry's two floats are reference values, each "pos v1,v2"
 * point gives the needle angle atan2(v1 - ref1, -(v2 - ref2)) and the gauge
 * position scaled into [rangeLow, rangeHigh]; first/last positions are cached
 * and the model handle is 0 when the entry is missing. */
extern "C" void setupGaugeFromConfig(void *gauge, void *config, int modelPool, char *entryName, int gaugeId, float rangeHigh, float rangeLow) {
    Gauge *out = (Gauge *)gauge;
    float ref1, ref2, cur1, cur2;
    char nameBuf[0x20];
    GaugePoint *point;
    float rangeSpan;
    float zero;
    float negDelta;
    float scaled;
    out->id = gaugeId;
    if (!((ConfigSection *)config)->hasEntry(entryName)) {
        out->handle = 0;
        return;
    }
    ref1 = 0.0f;
    ref2 = 0.0f;
    if (sscanf((char *)((ConfigSection *)config)->getValue(entryName), "%f, %f", &ref1, &ref2) != 2)
        Abend_Panic("%s: bad format", entryName);
    out->handle = createModelHandle(modelPool, entryName, -1);
    rangeSpan = rangeHigh - rangeLow;
    zero = 0.0f;
    for (out->count = 0; out->count < 8; out->count++) {
        boundedSprintf(nameBuf, 0x20, "%s%d", entryName, out->count + 1);
        if (!((ConfigSection *)config)->hasEntry(nameBuf))
            break;
        point = &out->points[out->count];
        cur1 = zero;
        cur2 = zero;
        if (sscanf((char *)((ConfigSection *)config)->getValue(nameBuf), "%f %f,%f", &point->pos, &cur1, &cur2) != 3)
            Abend_Panic("gauge %s: bad format", nameBuf);
        negDelta = -(cur2 - ref2);
        point->angle = (float)atan2Thunk(cur1 - ref1, negDelta);
        scaled = point->pos * rangeSpan;
        point->pos = scaled + rangeLow;
    }
    if (out->count < 2)
        Abend_Panic("gauge %s: pair_count < 2", entryName);
    out->first = out->points[0].pos;
    out->last = out->points[out->count - 1].pos;
}
#pragma cplusplus reset
#pragma pool_data reset
#pragma pool_strings reset
#pragma readonly_strings reset

#pragma push
#pragma scheduling invalid_target
#pragma dont_inline __dt__24J3DUMtxAnmCacheTableBaseFv_801EC448
/* Destructor for J3DUMtxAnmCacheTableBase: if it holds a cache object pointer,
 * free it via destroyModelHandle, then delete this object when shouldDelete > 0. */
long __dt__24J3DUMtxAnmCacheTableBaseFv_801EC448(long this_, long shouldDelete) {
    if (this_ != 0) {
        long cache = *(long *)this_;
        if (cache != 0) {
            ((void (*)(long))destroyModelHandle)(cache);
        }
        if (shouldDelete > 0) fn_80128668((void *)this_);
    }
    return this_;
}
#pragma pop
void setTransformZRotation(long, float);
void setInstanceWorldTransform(void *, long);
#pragma push
#pragma scheduling invalid_target
/* Interpolate the curve's point table at the clamped input, apply the result as a negated Z-rotation to the curve's transform object, and update that instance's world transform from baseTransform. */ void applyRotationCurve(void *curve, long baseTransform) {
    /* Clamp curve->input between the curve's min and max, locate its segment in
     * the point table, linearly interpolate the output, apply it as a negated
     * Z-rotation to the target object, and update the object with param. */
    char *cursor;
    long target;
    long index, remaining;
    char *point;
    char *nextPoint;
    float minValue, inputValue, maxValue;
    float x0, y0, y1;
    target = *(long *)curve;
    if (target != 0) {
        inputValue = *(float *)((char *)curve + 8);
        maxValue = **(float **)((char *)curve + 0x50);
        minValue = *(float *)((char *)curve + 4);
        inputValue = inputValue < maxValue ? inputValue : maxValue;
        inputValue = inputValue > minValue ? inputValue : minValue;
        cursor = curve;
        index = 0;
        remaining = *(long *)((char *)curve + 0x4C) - 2;
        for (; remaining > 0; remaining--) {
            if (*(float *)(cursor + 0x14) > inputValue) break;
            cursor += 8;
            index++;
        }
        point = (char *)curve + index * 8;
        nextPoint = (char *)curve + (index + 1) * 8;
        x0 = *(float *)(point + 0xC);
        y0 = *(float *)(point + 0x10);
        y1 = *(float *)(nextPoint + 0x10);
        setTransformZRotation(target, -(y0 + (y1 - y0) * ((inputValue - x0) / (*(float *)(nextPoint + 0xC) - x0))));
        setInstanceWorldTransform(*(void **)curve, baseTransform);
    }
}

typedef union {
    struct { float x, y, z; } f;
    unsigned int u[3];
} Vec3;
#pragma cplusplus on
struct Parent {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20();
    virtual void *get(int);
};
struct Property {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10();
    virtual Vec3 getVector(char *);
};
extern "C" {
/* Thunks onto the car part property objects: Parent::get(index) returns a child
 * part, Property::getVector(label) reads one of its named 3-float vectors. */
static inline void *getPartChild(void *parent, int index) {
    return ((Parent *)parent)->get(index);
}
static inline void setVectorFromProperty(void *out, void *property, char *label) {
    *(Vec3 *)out = ((Property *)property)->getVector(label);
}
static inline Vec3 getPropertyVector(void *property, char *label) {
    return ((Property *)property)->getVector(label);
}
}
#pragma cplusplus reset
/* Builds the slope record (+0x00 value, +0x04/+0x0C slopes, +0x08/+0x10
 * intercepts) for one car part from the part's "val1" and "val2" vectors
 * (x scaled and biased, y/z converted inch -> metre); zeroes it when the part
 * returned by Parent::get(index) is absent. */
void setupSlopeFromPoints(void *out, void *parent, int index, int value, float scale, float bias) {
    extern char sPropertyVal1Label, sPropertyVal2Label;
    extern float sInchToMeter;
    register void *result;
    Vec3 first, second;
    float dx, dy, slopeX, slopeY;
    float temp2;
    float temp3;
    float temp4;
    float temp5;

    *(volatile int *)out = value;
    result = getPartChild(parent, index);
    if (result != 0) {
        float temp;
        float temp6;
        first = getPropertyVector(result, &sPropertyVal1Label);
        second = getPropertyVector(result, &sPropertyVal2Label);
        temp6 = first.f.x * scale - bias;
        temp = temp6;
        first.f.x = temp;
        temp3 = second.f.x * scale - bias;
        second.f.x = temp3;
        temp4 = first.f.y;
        first.f.y = temp4 * sInchToMeter;
        second.f.y = second.f.y * sInchToMeter;
        first.f.z = first.f.z * sInchToMeter;
        second.f.z = second.f.z * sInchToMeter;
        temp2 = second.f.x - first.f.x;
        dx = temp2;
        dy = second.f.z - first.f.z;
        temp5 = (second.f.y - first.f.y) / dx;
        slopeX = temp5;
        slopeY = dy / dx;
        *(float *)((char *)out + 4) = slopeX;
        *(float *)((char *)out + 0xC) = slopeY;
        *(float *)((char *)out + 8) = first.f.y - slopeX * first.f.x;
        *(float *)((char *)out + 0x10) = first.f.z - slopeY * first.f.x;
    } else {
        *(float *)((char *)out + 0x10) = 0.0f;
        *(float *)((char *)out + 0xC) = 0.0f;
        *(float *)((char *)out + 8) = 0.0f;
        *(float *)((char *)out + 4) = 0.0f;
    }
}
#pragma pop
#define EvalLinearCurve2D evalLinearCurve2D /* evaluate a 2D slope/intercept curve at an input value */
/* Evaluate a 2D linear curve: each output is its intercept plus the input value times its slope. */
void evalLinearCurve2D(void *curveData, float *outX, float *outY) {
    typedef struct {
        float *input;     /* 0x00 pointer to the input value */
        float slopeX;     /* 0x04 */
        float interceptX; /* 0x08 */
        float slopeY;     /* 0x0C */
        float interceptY; /* 0x10 */
    } LinearCurve2D;
    LinearCurve2D *curve = (LinearCurve2D *)curveData;
    *outX = curve->interceptX + (*curve->input * curve->slopeX);
    *outY = curve->interceptY + (*curve->input * curve->slopeY);
}

extern void *initBaseObject(void);
extern void WaitForNamedResource(char *);
extern int getCarResource(char *);
extern void installCarRecord(int, int, void *);
extern void appendInitRecord(void *, void *);
extern void *findCarDefById(int, long *);
extern void LoadBoolOptionValue(int, void *, void *);
extern void initVehicleRenderConfig(void *, char *, int, int, char *);
#pragma push
#pragma dont_inline on
void *constructVehicleRenderObject(char *a0, char *a1, char *a2)
{
  char sp48[0x40];
  char sp8[0x40];
  char c;
  char *src;
  int n;
  char *dst;
  char c2;
  char *src2;
  int n2;
  char *dst2;
  int var;
  int t;
  int idx;
  initBaseObject();
  *((int *) (a0 + 0x18C)) = 0;
  *((void **) a0) = sVehicleRenderVtable;
  *((int *) (a0 + 0x1DC)) = 0;
  *((int *) (a0 + 0x1E0)) = 0;
  *((int *) (a0 + 0x230)) = 0;
  *((int *) (a0 + 0x234)) = 0;
  *((int *) (a0 + 0x284)) = 0;
  *((int *) (a0 + 0x288)) = 0;
  *((int *) (a0 + 0x2D8)) = 0;
  *((int *) (a0 + 0x2DC)) = 0;
  *((int *) (a0 + 0x32C)) = 0;
  *((int *) (a0 + 0x330)) = 0;
  *((int *) (a0 + 0x380)) = 0;
  *((int *) (a0 + 0x384)) = 0;
  *((int *) (a0 + 0x3D4)) = 0;
  *((int *) (a0 + 0x3C)) = 0;
  t = *((int *) (a1 + 0xE0));
  *((int *) (a0 + 0x40)) = t;
  if (t == 0)
  {
    initSavedRenderStateLights();
  }
  src = a2 + 0x44;
  dst = sp48;
  n = 0x40;
  goto body1;
  test1:
  if ((--n) > 0)
  {
    goto body1;
  }

  dst[-1] = 0;
  goto done1;
  body1:
  c = *(src++);

  *(dst++) = c;
  if (c != 0)
  {
    goto test1;
  }
  done1:
  dst2 = sp48;

  n2 = 0x40;
  src2 = sCarExtension;
  while ((*dst2) != 0)
  {
    n2--;
    dst2++;
  }

  if (n2 > 0)
  {
    goto body2;
    test2:
    if ((--n2) > 0)
    {
      goto body2;
    }

    dst2[-1] = 0;
    goto done2;
    body2:
    c2 = *(src2++);

    *(dst2++) = c2;
    if (c2 != 0)
    {
      goto test2;
    }
  }
  done2:
  WaitForNamedResource(sp48);

  *((int *) (a0 + 0x188)) = getCarResource(a2 + 0x44);
  installCarRecord(*((int *) (a1 + 0xE0)), 0, a2);
  idx = *((int *) (a2 + 0x68));
  *((void **) (a0 + 0x16C)) = a0 + 0x84;
  *((void **) (a0 + 0x170)) = a0 + 0xC8;
  *((void **) (a0 + 0x174)) = a0 + 0x148;
  if ((idx + 1) > ((0 + 1) - 1))
  {
    var = *((int *) (a1 + 0xE0));
  }
  else
  {
    var = 0;
  }
  boundedSprintf(sp8, 0x40, sCarPathFormat, a2 + 0x44);
  initVehicleRenderConfig(a0, a2 + 0x44, *((int *) (a2 + 0x6C)), var, sp8);
  initVehicleWheels(a0, a1);
  loadResourceConfig(a0, a1, (int) (a2 + 0x44), (int) sp8);
  gCarEffectIdTable[*((int *) (a0 + 0x40))] = (long) a0;
  *((int *) (a1 + 0xE4)) = *((int *) (a0 + 0x48));
  t = *((int *) (((char *) findCarDefById(*((int *) (a2 + 0x68)), gCarEffectIdTable)) + 0x50));
  *((int *) (a0 + 0x3EC)) = t;
  *((int *) (a1 + 0xE8)) = t;
  appendInitRecord(a0, a1);
  *((char *) (a0 + 0x3F4)) = 1;
  if (((unsigned) ((*((int *) a1)) - 0x50430000)) == 0x4152)
  {
    LoadBoolOptionValue(1, gVehicleStringPool, a0 + 0x3F4);
  }
  if ((((unsigned) ((*((int *) a1)) - 0x50430000)) == 0x4152) && (((unsigned) ((*((int *) (((char *) getSceneState()) + 4))) - 0x180000)) == 0x304))
  {
    gPlayerCarRender = (unsigned int) a0;
  }
  return a0;
}
extern char sVehicleRenderVtable[];
extern void releaseVehicleRenderModel(void *);
extern void destroyWheelInstanceAndFree(long);
extern void destroyXrayContext(long, long);
extern void destroyDriverObject(long);
extern void releaseCarResource(long);
extern long __dt__24J3DUMtxAnmCacheTableBaseFv_801EC448(long, long);
#pragma dont_inline on
/* Destroy a vehicle render object: release its owned handles and subobjects, clear it from the global slot table, and free the object itself when shouldDelete > 0. */
void *destroyVehicleRenderObject(void *renderObject, int shouldDelete) {
    int index;
    char *cursor;
    long wheelHandle;

    if (renderObject != 0) {
        *(void **)renderObject = sVehicleRenderVtable;
        releaseVehicleRenderModel(renderObject);

        cursor = renderObject;
        for (index = 0; index < *(int *)((char *)renderObject + 0x148); index++) {
            *(int *)(cursor + 0x84) = -1;
            MRModel_ReleaseModel(*(long *)(cursor + 0x44));
            cursor += 4;
        }

        cursor = renderObject;
        for (index = 0; index < *(int *)((char *)renderObject + 0x480); index++) {
            MRModel_ReleaseModel(*(long *)(cursor + 0x400));
            cursor += 8;
        }

        MRModel_ReleaseModel(*(long *)((char *)renderObject + 0x178));
        ((void (*)(long))destroyModelHandle)(*(long *)((char *)renderObject + 0x17C));
        ((void (*)(long))destroyModelHandle)(*(long *)((char *)renderObject + 0x180));
        destroyDriverObject(*(long *)((char *)renderObject + 0x184));

        cursor = renderObject;
        for (index = 0; index < 4; index++) {
            wheelHandle = *(long *)(cursor + 0x4D4);
            destroyWheelInstanceAndFree(wheelHandle);
            *(long *)(cursor + 0x4D4) = 0;
            cursor += 4;
        }

        gCarEffectIdTable[*(long *)((char *)renderObject + 0x40)] = 0;
        destroyXrayContext(*(long *)((char *)renderObject + 0x3F0), 1);
        releaseCarResource(*(long *)((char *)renderObject + 0x188));
        *(long *)((char *)renderObject + 0x188) = 0;
        if (gPlayerCarRender == (unsigned int)renderObject) gPlayerCarRender = 0;

        __dt__24J3DUMtxAnmCacheTableBaseFv_801EC448((long)((char *)renderObject + 0x384), -1);
        __dt__24J3DUMtxAnmCacheTableBaseFv_801EC448((long)((char *)renderObject + 0x330), -1);
        __dt__24J3DUMtxAnmCacheTableBaseFv_801EC448((long)((char *)renderObject + 0x2DC), -1);
        __dt__24J3DUMtxAnmCacheTableBaseFv_801EC448((long)((char *)renderObject + 0x288), -1);
        __dt__24J3DUMtxAnmCacheTableBaseFv_801EC448((long)((char *)renderObject + 0x234), -1);
        __dt__24J3DUMtxAnmCacheTableBaseFv_801EC448((long)((char *)renderObject + 0x1E0), -1);
        __dt__24J3DUMtxAnmCacheTableBaseFv_801EC448((long)((char *)renderObject + 0x18C), -1);

        if (shouldDelete > 0) fn_80128668(renderObject);
    }
    return renderObject;
}

/* 1 when the vehicle render object's owner data (+0x3C) still has its +0x2D4
 * float above the global threshold s_floatEpsilon (0x34 in .sdata, so any
 * positive value passes). */
/* Return 1 when the vehicle render object's owner data (+0x3C) has its +0x2D4 float above the tiny epsilon s_floatEpsilon. */ long isVehicleOwnerEffectPending(void *vehicleRender) {
    return *(float *)(*(char **)((char *)vehicleRender + 0x3C) + 0x2D4) > *(float *)&s_floatEpsilon;
}

#pragma pop
float DrawList_distanceToCamera(void *);
float GetPlayerSpeed(long);
#pragma scheduling on
/* Pick an index for a vehicle render object: scale the value derived from its +0x28
 * quaternion, find the first +0x170 threshold above it, and store the clamped index
 * at +0x3F8 (respecting the minimum at +0x3FC and the table count at +0x174). */
void updateVehicleLodIndex(void *vehicleRender) {
    float scaledDistance;
    long *lodCountPtr;
    long entryOffset;
    long lodIndex;
    scaledDistance = DrawList_distanceToCamera((char *)vehicleRender + 0x28);
    scaledDistance *= GetPlayerSpeed(-1);
    lodCountPtr = *(long **)((char *)vehicleRender + 0x174);
    lodIndex = 0;
    entryOffset = 0;
    *(long *)((char *)vehicleRender + 0x3F8) = *lodCountPtr - 1;
    for (; lodIndex < *lodCountPtr; entryOffset += 8, lodIndex++) {
        if (scaledDistance < *(float *)(*(char **)((char *)vehicleRender + 0x170) + entryOffset)) {
            *(long *)((char *)vehicleRender + 0x3F8) = lodIndex;
            break;
        }
    }
    if (*(long *)((char *)vehicleRender + 0x3F8) < *(long *)((char *)vehicleRender + 0x3FC))
        *(long *)((char *)vehicleRender + 0x3F8) = *(long *)((char *)vehicleRender + 0x3FC);
    if (*(long *)((char *)vehicleRender + 0x3F8) >= **(long **)((char *)vehicleRender + 0x174))
        *(long *)((char *)vehicleRender + 0x3F8) = **(long **)((char *)vehicleRender + 0x174) - 1;
    if (*(long *)((char *)vehicleRender + 0x40) == GetPlayerCarIndex(-1)) {
        long chosen = *(long *)((char *)vehicleRender + 0x3F8);
        *(long *)((char *)vehicleRender + 0x3F8) = chosen > 1 ? 1 : chosen;
    }
}
/* Apply the vehicle owner's draw scale, scaled by the saved global draw scale,
 * through setGlobalDrawScalar; vehicleRender+0x3C points to that owner. */
/* Apply the vehicle owner's draw scale, scaled by the saved global draw scale, through setGlobalDrawScalar; render+0x3C points to that owner. */ void applyOwnerDrawScaleToRender(void *render) {
    void *owner = *(void **)((char *)render + 0x3C);
    setGlobalDrawScalar(owner, sSavedRenderState[2] * *(float *)((char *)owner + 0x2CC));
}
#pragma dont_inline reset

#pragma pop

#pragma scheduling invalid_target
/* Return the update group (1/0) a vehicle render object belongs to: the player's own car or one with a pending owner effect uses the per-player effect pass. */ long getVehicleEffectPassGroup(unsigned int vehicleRender) {
    /* Which update group a vehicle render object (the pointers kept in the
     * gCarEffectIdTable[] table) belongs to: 1 for the ones that take the
     * per-player effect pass of drawVehiclesForPass (called there with key 0) - the
     * player's own car, remembered in gPlayerCarRender when the 'PCAR' object is
     * created, plus any vehicle whose owner data (+0x3C) still has the float
     * at +0x2D4 above the global threshold s_floatEpsilon - and 0 for the plain
     * ones (key 1). */
    long usesEffect = 0;
    if (isVehicleOwnerEffectPending((void *)vehicleRender) != 0 || vehicleRender == gPlayerCarRender)
        usesEffect = 1;
    return usesEffect;
}

#pragma dont_inline on
/* Draw every live vehicle for one render pass, then the current player's vehicle
 * on its own.  Vehicles belonging to the other pass first get their level-of-detail
 * index chosen; the light and draw-list state changed for the pass is restored on exit. */
void drawVehiclesForPass(long renderObj, long pass) {
    void *otherVehicles[8];
    void *playerVehicle;
    unsigned playerVehicleIndex;
    int i, count;
    int savedDrawColor, savedAmbientColor;
    unsigned vehicleGroup;
    if (*(int *)(renderObj + 0x40) != 0) return;
    for (i = 0; gCarEffectIdTable[i] != 0 && i < 8; i++) {
        if ((unsigned)pass != getVehicleEffectPassGroup(gCarEffectIdTable[i])) updateVehicleLodIndex((void *)gCarEffectIdTable[i]);
    }
    playerVehicleIndex = GetPlayerCarIndex(-1);
    playerVehicle = playerVehicleIndex < 8 ? (void *)gCarEffectIdTable[playerVehicleIndex] : 0;
    count = 0;
    for (i = 0; gCarEffectIdTable[i] != 0 && i < 8; i++) {
        if ((void *)gCarEffectIdTable[i] != playerVehicle) {
            otherVehicles[count] = (void *)gCarEffectIdTable[i];
            count++;
        }
    }
    sSavedRenderState[2] = ((float (*)(float))setGlobalDrawScalar)(sUnitFloatOne);
    savedDrawColor = setDrawListColor(((int *)sSavedRenderState)[0]);
    savedAmbientColor = setLightAmbientColor(((int *)sSavedRenderState)[1]);
    /* Attached effect objects of the other vehicles. */
    {
        int k;
        for (k = 0; k < count; k++) {
            void *vehicle = otherVehicles[k];
            vehicleGroup = getVehicleEffectPassGroup((long)vehicle);
            if (vehicleGroup != (unsigned)pass) {
                if (vehicleGroup != 0) beginCarWaveDraw(*(int *)((char *)vehicle + 0x40));
                updateVehicleModel(vehicle);
                if (vehicleGroup != 0) endWaveDraw();
            }
        }
    }
    /* The model parts of the other vehicles. */
    {
        int k;
        for (k = 0; k < count; k++) {
            void *vehicle = otherVehicles[k];
            vehicleGroup = getVehicleEffectPassGroup((long)vehicle);
            if (vehicleGroup != (unsigned)pass) {
                if (vehicleGroup != 0) beginCarWaveDraw(*(int *)((char *)vehicle + 0x40));
                drawVehicleParts(vehicle);
                if (vehicleGroup != 0) endWaveDraw();
            }
        }
    }
    /* The wheels of the other vehicles. */
    {
        int k;
        for (k = 0; k < count; k++) {
            void *vehicle = otherVehicles[k];
            vehicleGroup = getVehicleEffectPassGroup((long)vehicle);
            if (vehicleGroup != (unsigned)pass) {
                if (vehicleGroup != 0) beginCarWaveDraw(*(int *)((char *)vehicle + 0x40));
                drawVehicleWheels(vehicle);
                if (vehicleGroup != 0) endWaveDraw();
            }
        }
    }
    /* The player's vehicle: parts and wheels together. */
    vehicleGroup = getVehicleEffectPassGroup((long)playerVehicle);
    if (vehicleGroup != (unsigned)pass) {
        if (vehicleGroup != 0) beginCarWaveDraw(*(int *)((char *)playerVehicle + 0x40));
        drawPlayerVehicle(playerVehicle);
        if (vehicleGroup != 0) endWaveDraw();
    }
    ((float (*)(float))setGlobalDrawScalar)(sSavedRenderState[2]);
    setLightAmbientColor(savedAmbientColor);
    setDrawListColor(savedDrawColor);
}
/* Refresh one vehicle's model when the instance at +0x184 exists: derive the update flag from the current entry (byte +5) and the owner state (+0x2C0 bit 0x100), apply the owner draw scale (applyOwnerDrawScaleToRender), then rebuild the model transform (fn_80201018). */ /* Refresh one vehicle's model when it has an instance: derive the alternate-draw flag from the current part entry and the owner state, apply the draw scale, and rebuild the model transform. */ void updateVehicleModel(void *vehicleRender) {
    long updateEnabled;
    char *entryTable;
    long owner;
    long entryIndex;
    char *entry;
    /* If object+0x184 is set, compute a flag from the indexed entry (+0x170/+0x3F8) and owner
       state (+0x3C, bit 0x100 at +0x2C0 clear => flag 1), run applyOwnerDrawScaleToRender, then call fn_80201018. */
    if (*(long *)((char *)vehicleRender + 0x184) != 0) {
        updateEnabled = 0;
        entryIndex = *(long *)((char *)vehicleRender + 0x3F8);
        entryTable = *(char **)((char *)vehicleRender + 0x170);
        entry = entryTable + entryIndex * 8;
        if (*(unsigned char *)(entry + 5) != 0) {
            owner = *(long *)((char *)vehicleRender + 0x3C);
            if ((*(long *)(owner + 0x2C0) & 0x100) == 0)
                updateEnabled = 1;
        }
        applyOwnerDrawScaleToRender(vehicleRender);
        fn_80201018(*(long *)((char *)vehicleRender + 0x184), *(void **)((char *)vehicleRender + 0x3C), updateEnabled);
    }
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void drawVehicleParts(void *vehicleRender) {
    /* Draw the parts of one vehicle.  Nothing is drawn while the model this
     * object renders (vehicleRender+0x3C) is scaled below ModelDrawMin.  The
     * object keeps a list of part entries at +0x154, *(+0x150) of them, three
     * words each: the first and the last of the 12-byte names the part is built
     * from in the model's name table, and the part bits the entry covers.  For
     * each entry a part key is made from that name plus the two words of
     * keyParams, and every group of the model whose bits still meet what is to
     * be drawn is submitted with the group's own pose - mirrored, that is with
     * its first axis negated, when the render state says this vehicle is drawn
     * the other way round.  The bits a group drew come off the list as it goes,
     * and whatever is left once all the groups have had their say is submitted
     * again with the vehicle's own pose (+0x4A0) unless SkipRestOfParts is set.
     * applyOwnerDrawScaleToRender sets the model's draw scale for the pass and drawLeftoverVehicleParts
     * submits what it leaves over. */
    extern void *getSceneState(void);   /* the render state's flags block */
    extern void drawLeftoverVehicleParts(void *);
    extern void BoneHandleAlloc_markInitialized(void);
    extern int newPartKeyThunk(int, void *, int, int, void *, int);
    extern void MRModel_SubmitInstanceAt(int, void *, int, int);
    extern float lbl_80562E94, sMirrorScale;
    extern unsigned char lbl_8055E614;
    extern long lbl_8055EBC0;

    #define Model           (*(char **)(self + 0x3C)) /* the model being drawn */
    #define ModelDrawMin    lbl_80562E94    /* 0.01f: a model below this is skipped */
    #define MirrorScale     sMirrorScale    /* -1.0f: what flips a mirrored pose */
    #define ZeroEps         *(float *)&s_floatEpsilon /* 1.19e-7: near enough to zero */
    #define SkipRestOfParts lbl_8055E614    /* set: leave the bits no group drew */
    #define PartKeyParam    lbl_8055EBC0    /* the second word of every part key */
    #define SetDrawScale    applyOwnerDrawScaleToRender     /* this model's scale for the pass */
    #define ResetPartKeys   BoneHandleAlloc_markInitialized     /* start the part-key arena over */
    #define NewPartKey      newPartKeyThunk     /* a key: a part name and two words */
    #define DrawPart        MRModel_SubmitInstanceAt     /* a part, with its pose and its bits */
    #define DrawLeftOver    drawLeftoverVehicleParts     /* what the pass leaves over */

    struct PartName { char name[12]; };
    /* the model's part-name table, twelve-byte names from +0x2E0 on */
    struct PartNames { char pad[0x2E0]; struct PartName name[1]; };
    PartPose partPose, ownPose;
    long keyParams[2];
    float mirrorScale;
    long *entry;
    long keyParam, groupOffset, mirrored, entryIndex, partsMask, partKey, groupIndex;
    char *group;
    char *scan;
    char *self = vehicleRender;
    if (!(*(float *)(Model+0x22C) < ModelDrawMin)) {
        SetDrawScale(self);
        mirrored = (*(unsigned long *)((char *)getSceneState()+0x10) >> 1) & 1;
        entry = (long *)(self+0x154);
        keyParam = PartKeyParam;
        mirrorScale = MirrorScale;
        for (entryIndex=0; entryIndex<*(long *)(self+0x150); entry+=3, entryIndex++) {
            partsMask = *(long *)(Model+0x29C) & entry[2];
            keyParams[0] = *(long *)(self+0x3EC);
            keyParams[1] = keyParam;
            if ((float)__fabs((double)*(float *)(Model+0x28C)) <= ZeroEps)
                ResetPartKeys();
            partKey = NewPartKey(1, (void *)&((struct PartNames *)Model)->name[entry[0] + 1], entry[1]-entry[0], 1, keyParams, 2);
            for (groupIndex=0, groupOffset=0; groupIndex<*(long *)(Model+0xA78); groupOffset+=0x34, groupIndex++) {
                scan = Model+groupOffset;
                group = scan+0xA7C;
                if (*(long *)(scan+0xAAC) & partsMask) {
                    if (mirrored) {
                        *(PartPoseRot *)&partPose = *(PartPoseRot *)group;
                        *(PartPosePos *)((char *)&partPose+0x24) = *(PartPosePos *)(group+0x24);
                        partPose.values[0] *= mirrorScale;
                        partPose.values[1] *= mirrorScale;
                        partPose.values[2] *= mirrorScale;
                        DrawPart((*(int **)(self+0x16C))[*(long *)(self+0x3F8)], &partPose, partKey, *(long *)(group+0x30));
                    } else {
                        DrawPart((*(int **)(self+0x16C))[*(long *)(self+0x3F8)], group, partKey, *(long *)(scan+0xAAC));
                    }
                    partsMask &= ~*(long *)(group+0x30);
                }
            }
            if (!SkipRestOfParts) {
                if (mirrored) {
                    *(PartPoseRot *)&ownPose = *(PartPoseRot *)(self+0x4A0);
                    *(PartPosePos *)((char *)&ownPose+0x24) = *(PartPosePos *)(self+0x4A0+0x24);
                    ownPose.values[0] *= mirrorScale;
                    ownPose.values[1] *= mirrorScale;
                    ownPose.values[2] *= mirrorScale;
                    DrawPart((*(int **)(self+0x16C))[*(long *)(self+0x3F8)], &ownPose, partKey, partsMask);
                } else {
                    DrawPart((*(int **)(self+0x16C))[*(long *)(self+0x3F8)], self+0x4A0, partKey, partsMask);
                }
            }
        }
        DrawLeftOver(self);
    }
    #undef Model
    #undef ModelDrawMin
    #undef MirrorScale
    #undef ZeroEps
    #undef SkipRestOfParts
    #undef PartKeyParam
    #undef SetDrawScale
    #undef ResetPartKeys
    #undef NewPartKey
    #undef DrawPart
    #undef DrawLeftOver
}
#pragma pop

/* Updates 4 per-slot records for this object when the owner's selected entry matches the current one. */
/* Draw this vehicle's four wheels: apply the owner's draw scale (applyOwnerDrawScaleToRender), then for each of the 4 wheel handles at +0x4D4 submit the detached-wheel instance from the record at *(vehicle+0x3C) + i*0x6C, flagged with whether the vehicle is the player's car. */ void drawVehicleWheels(void *vehicle) {
    long recordOffset;
    char *wheelHandlePtr;
    long isPlayerCar;
    long i;
    char *record;

    ((void (*)(void))applyOwnerDrawScaleToRender)();
    isPlayerCar = *(long *)((char *)vehicle + 0x40) == GetPlayerCarIndex(-1);
    i = 0;
    wheelHandlePtr = (char *)vehicle;
    recordOffset = 0;
    do {
        record = (char *)*(void **)((char *)vehicle + 0x3C) + recordOffset;
        drawWheelInstanceIfVisible(*(void **)(wheelHandlePtr + 0x4D4), isPlayerCar, record,
                    *(float *)(record + 0xB0));
        i++;
        recordOffset += 0x6C;
        wheelHandlePtr += 4;
    } while (i < 4);
}

extern long GetPlayerEntryFlag(long);
extern long GetPlayerEntryFlag1(long);
extern void drawDetachedWheel(void *, void *, float);
extern void updateVehicleEffectTransforms(void *);
extern unsigned char lbl_8055EBC4;
#pragma push
#pragma dont_inline on
/* Draw pass of the vehicle this object renders, for the player that was picked
 * out of the four: the two player mode flags (GetPlayerEntryFlag / GetPlayerEntryFlag1, bits 0
 * and 1 of the player entry's flag word) decide between submitting the
 * vehicle's parts, or dropping them and rebuilding the four wheel instances.
 * In both cases the wheels are pinned to a fixed level of detail here rather
 * than having theirs chosen by distance. */
/* Draws the vehicle of the picked player: submits its parts, or rebuilds the four detached wheel instances, pinning the wheels to the nearest level of detail. */ void drawPlayerVehicle(void *vehicleRender) {
    if (GetPlayerEntryFlag(-1) != 0) {
        /* The player's vehicle: hand its parts in, then submit them. */
        updateVehicleModel(vehicleRender);
        drawVehicleParts(vehicleRender);
        /* Byte 4 of the player's 8-byte entry (table +0x170, index +0x3F8): the
         * wheels are to stay on the nearest level of detail. */
        if (*(unsigned char *)((char *)*(void **)((char *)vehicleRender + 0x170) + *(int *)((char *)vehicleRender + 0x3F8) * 8 + 4) != 0) {
            char *slotBase;
            long recordOffset;
            int wheel;
            char *record;
            slotBase = (char *)vehicleRender;
            wheel = 0;
            recordOffset = 0;
            do {
                record = (char *)*(void **)((char *)vehicleRender + 0x3C) + recordOffset;
                drawWheelInstanceIfVisible(*(void **)(slotBase + 0x4D4), 1, record, *(float *)(record + 0xB0));
                wheel++;
                recordOffset += 0x6C;
                slotBase += 4;
            } while (wheel < 4);
        }
    } else if (GetPlayerEntryFlag1(-1) != 0 || lbl_8055EBC4 != 0) {
        /* The vehicle is only being shown, not driven: reset the level-of-detail
         * scale, force every wheel to its first (nearest) model, and rebuild the
         * wheel instances from the vehicle's own data. */
        applyOwnerDrawScaleToRender(vehicleRender);
        {
            long wheel;
            char *slotBase;
            long recordOffset;
            char *record;
            slotBase = (char *)vehicleRender;
            wheel = 0;
            recordOffset = 0;
            do {
                record = (char *)*(void **)((char *)vehicleRender + 0x3C) + recordOffset;
                drawDetachedWheel(*(void **)(slotBase + 0x4D4), record, *(float *)(record + 0xB0));
                wheel++;
                recordOffset += 0x6C;
                slotBase += 4;
            } while (wheel < 4);
        }
        updateVehicleEffectTransforms(vehicleRender);
    }
}

#pragma push
#pragma scheduling invalid_target
/* Rotate the current draw matrix's translation vector by this object's 3x3 matrix
 * at +0x3C, write the result and its negation into two indexed vec3 slots, then
 * dispatch the leftover part draw with the handle from queueVec3Thunk. */
void drawLeftoverVehicleParts(void *self) {
    float outVec[3];
    float *currentMatrix;
    float *rot;
    char *slot;
    if (*(int *)((char *)self + 0x488) != -1 && *(int *)((char *)self + 0x3F8) <= 2) {
        rot = *(float **)((char *)self + 0x3C);
        currentMatrix = DrawList_getCurrentMatrix();
        if (outVec == currentMatrix) {
            float x, y, z;
            float m00, m10, m20, m01, m11, m21, m02, m12, m22;
            m10 = rot[1];
            y = currentMatrix[1];
            m11 = rot[4]; m12 = rot[7];
            m00 = rot[0];
            x = currentMatrix[0];
            m01 = rot[3]; m02 = rot[6];
            m20 = rot[2];
            z = currentMatrix[2];
            m21 = rot[5]; m22 = rot[8];
            outVec[0] = z * m20 + (x * m00 + y * m10);
            outVec[1] = z * m21 + (x * m01 + y * m11);
            outVec[2] = z * m22 + (x * m02 + y * m12);
        } else {
            float m00, m10, m20, m01, m11, m21, m02, m12, m22;
            m10 = rot[1]; m00 = rot[0]; m20 = rot[2];
            outVec[0] = currentMatrix[2] * m20 + (currentMatrix[0] * m00 + currentMatrix[1] * m10);
            m11 = rot[4]; m01 = rot[3]; m21 = rot[5];
            outVec[1] = currentMatrix[2] * m21 + (currentMatrix[0] * m01 + currentMatrix[1] * m11);
            m12 = rot[7]; m02 = rot[6]; m22 = rot[8];
            outVec[2] = currentMatrix[2] * m22 + (currentMatrix[0] * m02 + currentMatrix[1] * m12);
        }
        slot = *(char **)((char *)self + 0x3C) + *(int *)((char *)self + 0x48C) * 0xC;
        *(float *)(slot + 0xE24) = outVec[0];
        *(float *)(slot + 0xE28) = outVec[1];
        *(float *)(slot + 0xE2C) = outVec[2];
        slot = *(char **)((char *)self + 0x3C) + *(int *)((char *)self + 0x490) * 0xC;
        {
            float scale = -1.0f;
            *(float *)(slot + 0xE24) = outVec[0] * scale;
            *(float *)(slot + 0xE28) = outVec[1] * scale;
            *(float *)(slot + 0xE2C) = outVec[2] * scale;
            {
                int handle = queueVec3Thunk(1, *(char **)((char *)self + 0x3C) + 0xE30, *(int *)((char *)self + 0x494), scale);
                if (*(int *)((char *)self + 0x3F8) <= 1 && !(*(unsigned short *)(*(char **)((char *)self + 0x3C) + 0x6E) & 0x20)) {
                    MRModel_SubmitInstanceAt(*(int *)((char *)self + 0x488), (char *)self + 0x4A0, handle, *(int *)((char *)self + 0x498));
                    return;
                }
                MRModel_SubmitInstanceAt(*(int *)((char *)self + 0x488), (char *)self + 4, handle, *(int *)((char *)self + 0x49C));
            }
        }
    }
}
#pragma pop

/* Wrapper: run the plain/class-0 vehicle render pass (drawVehiclesForPass with group key 1). */
/* Vehicle draw pass entry for the plain (non-effect) vehicles: calls drawVehiclesForPass with pass key 1, which draws every vehicle whose effect group is not 1. */ void drawVehiclesPlainPass(long vehicleRender) {
    drawVehiclesForPass(vehicleRender, 1);
}

/* Wrapper: run the effect/class-1 vehicle render pass (drawVehiclesForPass with group key 0). */
/* Effect-group vehicle draw pass entry: draws every live vehicle in the per-player effect pass via drawVehiclesForPass with pass key 0. */ void drawVehiclesEffectPass(long vehicleRender) {
    drawVehiclesForPass(vehicleRender, 0);
}

/* If this vehicle is the active camera target and the interior view flag is set,
   applies the vehicle's draw scale (+0x2CC), renders the interior parts via
   drawVehicleInteriorView, and restores the previous draw scale. */
/* Third draw pass: when this is the active camera target and the interior view is on, draws it with the vehicle's own draw scale (saved render scale at sSavedRenderState[2] is swapped in and restored). */ void drawPlayerInteriorView(void *vehicleRender) {
    void *vehicleModel;
    if (*(long *)((char *)vehicleRender + 0x40) == GetPlayerCarIndex(-1) &&
        isInteriorViewEnabled(-1) != 0) {
        vehicleModel = *(void **)((char *)vehicleRender + 0x3C);
        sSavedRenderState[2] = setGlobalDrawScalar(vehicleModel, *(float *)((char *)vehicleModel + 0x2CC));
        setGlobalDrawScalar(((void *(*)(void *))drawVehicleInteriorView)(vehicleRender), sSavedRenderState[2]);
    }
}

extern float getPlayerProgress(int);
extern void setCameraProjection(float, float, float);
extern void HomeMenu_applySavedFade(int);
extern int getNoSlotSentinel(void);
extern void DrawList_beginMode2Draw(void *, void *, void *, void *, void *);
extern void DrawList_SubmitTriangles(void *, int, void *, int);
extern void DrawList_RestoreNormalMode(void);
extern unsigned short lbl_802F9AD0[];
extern unsigned char lbl_8055AFC8;
extern float lbl_8055EBBC, sInchToMeter, lbl_80562E9C, lbl_80562EA0;
extern float lbl_80562EA4, lbl_80562EA8, lbl_80562EAC, lbl_80562EB0, lbl_80562EB4;
extern float lbl_80562EB8, lbl_80562EBC, lbl_80562EC0, lbl_80562EC4;
#pragma cplusplus on
struct Vec3_1ED718 {
    float x, y, z;
};
struct DPair_1ED718 {
    int a, b;
    DPair_1ED718() { a = 0; b = 0; }
};
#pragma cplusplus reset
struct PartPoseSplit_1ED718 {
    PartPoseRot rot;
    PartPosePos pos;
};
#pragma always_inline on
static inline void xf_mtx_1ED718(float *out, float *in, const float *m) {
    if (out == in) {
        float m8, m5, m2, m7, m4, m1, m6, m3, m0;
        float z, y, x;
        m3 = m[3]; m4 = m[4]; m5 = m[5];
        m0 = m[0]; m1 = m[1]; m2 = m[2];
        m6 = m[6]; m7 = m[7]; m8 = m[8];
        x = in[0]; y = in[1]; z = in[2];
        out[0] = z * m6 + (x * m0 + y * m3);
        out[1] = z * m7 + (x * m1 + y * m4);
        out[2] = z * m8 + (x * m2 + y * m5);
    } else {
        {
            float m3 = m[3];
            float m0 = m[0];
            float m6 = m[6];
            out[0] = in[2] * m6 + (in[0] * m0 + in[1] * m3);
        }
        {
            float m4 = m[4];
            float m1 = m[1];
            float m7 = m[7];
            out[1] = in[2] * m7 + (in[0] * m1 + in[1] * m4);
        }
        {
            float m5 = m[5];
            float m2 = m[2];
            float m8 = m[8];
            out[2] = in[2] * m8 + (in[0] * m2 + in[1] * m5);
        }
    }
}
#pragma always_inline reset
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void drawVehicleInteriorView(void *arg0)
{
  char *o = (char *) arg0;
  struct Vec3_1ED718 big[23];
  double dv[12];
  PartPose m;
  struct { float x, y, z; int col; float u, v; } v0, v1, v2, v3;
  struct Idx6_1ED718 { unsigned short v[6]; } idx;
  struct Vec3_1ED718 dir2;
  struct Vec3_1ED718 dir;
  struct Vec3_1ED718 t;
  int i;
  int slot;
  int res;
  setCameraProjection(lbl_80562E9C, lbl_80562EA0, getPlayerProgress(-1));
  HomeMenu_applySavedFade(2);
  slot = getNoSlotSentinel();
  if (slot != -1)
  {
    for (i = 0; i < 12; i++)
    {
      ((int *)&dv[i])[0] = 0;
      ((int *)&dv[i])[1] = 0;
    }
    v0.x = lbl_80562EA4; v0.y = lbl_80562EA8; v0.z = sZeroPointZero; v0.col = -1; v0.u = sZeroPointZero; v0.v = lbl_80562EAC;
    v1.x = lbl_80562EB0; v1.y = lbl_80562EA8; v1.z = sZeroPointZero; v1.col = -1; v1.u = sUnitFloatOne; v1.v = lbl_80562EAC;
    v2.x = lbl_80562EB0; v2.y = lbl_80562EB4; v2.z = sZeroPointZero; v2.col = -1; v2.u = sUnitFloatOne; v2.v = sZeroPointZero;
    v3.x = lbl_80562EA4; v3.y = lbl_80562EB4; v3.z = sZeroPointZero; v3.col = -1; v3.u = sZeroPointZero; v3.v = sZeroPointZero;
    dv[0] = ((double *)&v0)[0]; dv[1] = ((double *)&v0)[1]; dv[2] = ((double *)&v0)[2];
    dv[3] = ((double *)&v1)[0]; dv[4] = ((double *)&v1)[1]; dv[5] = ((double *)&v1)[2];
    dv[6] = ((double *)&v2)[0]; dv[7] = ((double *)&v2)[1]; dv[8] = ((double *)&v2)[2];
    dv[9] = ((double *)&v3)[0]; dv[10] = ((double *)&v3)[1]; dv[11] = ((double *)&v3)[2];

    idx = *(struct Idx6_1ED718 *)lbl_802F9AD0;
    m = *(PartPose *)(o + 4);

    dir.x = lbl_80562EB8; dir.y = lbl_80562EBC; dir.z = lbl_80562EC0;
    {
      struct Vec3_1ED718 *pOut = &t;
      struct Vec3_1ED718 *pIn = &dir;
      if (pOut == pIn) {
        t.x = ((dir.x * m.values[0]) + (dir.y * m.values[3])) + (dir.z * m.values[6]);
        t.y = ((dir.x * m.values[1]) + (dir.y * m.values[4])) + (dir.z * m.values[7]);
        t.z = ((dir.x * m.values[2]) + (dir.y * m.values[5])) + (dir.z * m.values[8]);
      } else {
        t.x = ((dir.x * m.values[0]) + (dir.y * m.values[3])) + (dir.z * m.values[6]);
        t.y = ((dir.x * m.values[1]) + (dir.y * m.values[4])) + (dir.z * m.values[7]);
        t.z = ((dir.x * m.values[2]) + (dir.y * m.values[5])) + (dir.z * m.values[8]);
      }
    }
    m.values[9] += t.x; m.values[10] += t.y; m.values[11] += t.z;
    ((void (*)(int, void *))DrawList_beginMode2Draw)(slot, &m);
    DrawList_SubmitTriangles(dv, 4, idx.v, 6);
    DrawList_RestoreNormalMode();
  }
  if (lbl_8055AFC8 == 0)
  {
    MRModel_SubmitInstanceAt(*((int *) (o + 0x178)), o + 4, 0, 5);
  }
  else
  {
    for (i = 0; i < 23; i++)
    {
      big[i].x = sZeroPointZero;
      big[i].y = sZeroPointZero;
      big[i].z = sZeroPointZero;
    }
    dir2.x = sZeroPointZero;
    dir2.y = sInchToMeter;
    dir2.z = lbl_80562EC4;
    {
      float s1 = *(float *)(*(char **)(o + 0x3C) + 0x38);
      big[1].x = dir2.x * s1;
      big[1].y = dir2.y * s1;
      big[1].z = dir2.z * s1;
    }
    {
      float s2 = *(float *)(*(char **)(o + 0x3C) + 0x40);
      big[2].x = dir2.x * s2;
      big[2].y = dir2.y * s2;
      big[2].z = dir2.z * s2;
    }
    {
      float s3 = sUnitFloatOne - *(float *)(*(char **)(o + 0x3C) + 0x44);
      big[3].x = dir2.x * s3;
      big[3].y = dir2.y * s3;
      big[3].z = dir2.z * s3;
    }
    big[20].x = big[1].x;
    big[20].y = big[1].y;
    big[20].z = big[1].z;
    big[21].x = big[21].x;
    big[21].y = big[21].y;
    big[21].z = big[21].z;
    big[22].x = big[22].x;
    big[22].y = big[22].y;
    big[22].z = big[22].z;
    evalLinearCurve2D(o + 0x3D8, &big[4].x, &big[5].x);
    res = ((int (*)(int, void *, int))queueVec3Thunk)(1, &big[1], 0x16);
    MRModel_SubmitInstanceAt(*((int *) (o + 0x178)), o + 4, res, -1);
    MRModel_SubmitInstanceAt(*((int *) (*((char **) (o + 0x16C)) + 4)), o + 4, 0, *((int *) (*((char **) (o + 0x3C)) + 0x29C)) & ~0x20060);
  }
  applyRotationCurve(o + 0x18C, (long) (o + 4));
  applyRotationCurve(o + 0x1E0, (long) (o + 4));
  applyRotationCurve(o + 0x234, (long) (o + 4));
  applyRotationCurve(o + 0x288, (long) (o + 4));
  applyRotationCurve(o + 0x2DC, (long) (o + 4));
  applyRotationCurve(o + 0x330, (long) (o + 4));
  applyRotationCurve(o + 0x384, (long) (o + 4));
  if ((*((unsigned short *) ((*((char **) (o + 0x3C))) + 0x6E))) & 2)
  {
    setInstanceWorldTransform(*((void **) (o + 0x180)), (long) (o + 4));
  }
  if ((*((unsigned char *) (o + 0x3F4))) != 0)
  {
    ((void (*)(int, void *, float)) setTransformZRotation)(*((int *) (o + 0x17C)), *((void **) (o + 0x3C)), (-lbl_8055EBBC) * (*((float *) ((*((char **) (o + 0x3C))) + 0x3C))));
    setInstanceWorldTransform(*((void **) (o + 0x17C)), (long) (o + 4));
  }
}
#pragma pop

/* Build a vehicle effect's left/right offset transforms from its owner matrix:
   pass its effect-data list, the owner transform, and its four transform slots. */
/* Build a vehicle effect's left/right offset transforms from its owner matrix and effect-data list. */ void updateVehicleEffectTransforms(void *vehicleRender) {
    fn_801EFC90(*(long *)((char *)vehicleRender + 0x3F0),
                *(long *)((char *)vehicleRender + 0x3C), (char *)vehicleRender + 0x4D4);
}

extern void copyTransformFields(void *, void *);
extern void updateWheelEffectTransform(long, long, void *, float);
extern float sUnitFloatOne;
extern float __fabsf(float);
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma scheduling invalid_target
/* Refresh a vehicle effect's render state from its owner: copy the base
 * transform from the effect-data block, cache the vehicle's scale (or unit
 * scale within epsilon), build a scaled copy of the 12-word transform into
 * the effect's cached slot, then re-submit each of its four effect entries.
 * The second parameter is reused as the loop counter once its scale is read. */
/* Refresh a vehicle effect's render state from its owner: copy the base transform from the effect-data block, cache the vehicle's scale (or unit scale within epsilon), build a scaled copy of the 12-word transform into the effect's cached slot, then re-submit each of its four effect entries. The second parameter is reused as the loop counter once its scale is read. */ void refreshVehicleEffectState(void *renderState, long data) {
    void *effect = renderState;
    long dataOffset;
    char *entrySlot;
    float scaled3, scaled2, scaled1, scaled0;
    float scale;
    float scaled4, scaled5, scaled6, scaled7, scaled8, copied1, copied0, copied2;

    copyTransformFields(effect, *(void **)((char *)effect + 0x3C));
    scale = *(float *)((char *)data + 0x2D0);
    *(float *)((char *)effect + 0x4D0) = scale;
    if ((float)__fabs((double)(scale - 1.0f)) <= s_floatEpsilon[0]) {
        *(unsigned int *)((char *)effect + 0x4A0) = *(unsigned int *)((char *)effect + 4);
        *(unsigned int *)((char *)effect + 0x4A4) = *(unsigned int *)((char *)effect + 8);
        *(unsigned int *)((char *)effect + 0x4A8) = *(unsigned int *)((char *)effect + 0xC);
        *(unsigned int *)((char *)effect + 0x4AC) = *(unsigned int *)((char *)effect + 0x10);
        *(unsigned int *)((char *)effect + 0x4B0) = *(unsigned int *)((char *)effect + 0x14);
        *(unsigned int *)((char *)effect + 0x4B4) = *(unsigned int *)((char *)effect + 0x18);
        *(unsigned int *)((char *)effect + 0x4B8) = *(unsigned int *)((char *)effect + 0x1C);
        *(unsigned int *)((char *)effect + 0x4BC) = *(unsigned int *)((char *)effect + 0x20);
        *(unsigned int *)((char *)effect + 0x4C0) = *(unsigned int *)((char *)effect + 0x24);
        *(unsigned int *)((char *)effect + 0x4C4) = *(unsigned int *)((char *)effect + 0x28);
        *(unsigned int *)((char *)effect + 0x4C8) = *(unsigned int *)((char *)effect + 0x2C);
        *(unsigned int *)((char *)effect + 0x4CC) = *(unsigned int *)((char *)effect + 0x30);
    } else {
        scaled0 = *(float *)((char *)effect + 4) * scale;
        scaled1 = *(float *)((char *)effect + 8) * scale;
        scaled2 = *(float *)((char *)effect + 0xC) * scale;
        scaled3 = *(float *)((char *)effect + 0x10) * scale;
        scaled4 = *(float *)((char *)effect + 0x14) * scale;
        scaled5 = *(float *)((char *)effect + 0x18) * scale;
        scaled6 = *(float *)((char *)effect + 0x1C) * scale;
        scaled7 = *(float *)((char *)effect + 0x20) * scale;
        scaled8 = *(float *)((char *)effect + 0x24) * scale;
        copied0 = *(float *)((char *)effect + 0x28);
        copied1 = *(float *)((char *)effect + 0x2C);
        copied2 = *(float *)((char *)effect + 0x30);
        *(float *)((char *)effect + 0x4C4) = copied0;
        *(float *)((char *)effect + 0x4C8) = copied1;
        *(float *)((char *)effect + 0x4CC) = copied2;
        *(float *)((char *)effect + 0x4A0) = scaled0;
        *(float *)((char *)effect + 0x4A4) = scaled1;
        *(float *)((char *)effect + 0x4A8) = scaled2;
        *(float *)((char *)effect + 0x4AC) = scaled3;
        *(float *)((char *)effect + 0x4B0) = scaled4;
        *(float *)((char *)effect + 0x4B4) = scaled5;
        *(float *)((char *)effect + 0x4B8) = scaled6;
        *(float *)((char *)effect + 0x4BC) = scaled7;
        *(float *)((char *)effect + 0x4C0) = scaled8;
    }
    entrySlot = effect;
    data = 0;
    dataOffset = 0;
    do {
        updateWheelEffectTransform(*(long *)(entrySlot + 0x4D4),
                    (long)(*(char **)((char *)effect + 0x3C) + dataOffset + 0x7C),
                    (char *)effect + 4,
                    *(float *)((char *)effect + 0x4D0));
        data++;
        dataOffset += 0x6C;
        entrySlot += 4;
    } while (data < 4);
}
#pragma opt_loop_invariants reset
#pragma scheduling on

extern float sZeroPointZero, sUnitFloatOne, lbl_80562E9C, lbl_80562EC8;
float DrawList_squaredDistanceToCamera(void*);
long GetPlayerConfigFlag2(long);
short getGroundIndex(void*, long);
long queryGroundFromPoint(void*, void*, float*, long*, float);
float PSVECDotProduct(float*, void*);
void* DrawList_getGlobalDrawDirection(void);
void mrModelDrawIfVisible(long, void*, long, float);
void drawWheelDetailModelIfVisible(long, float, float);
#pragma push
#pragma processor 750
#pragma optimization_level 3
#pragma scheduling invalid_target
void fn_801EDF18(void* arg0) {
    struct Settings { long first; union { long bits; float value; } second; long third; } settings;
    float temp_f31, var_f30, var_f29, limit, dot, factor;
    float vector[3];
    long index, result, firstValue, secondValue;
    short entry;
    int i;
    temp_f31 = GetPlayerSpeed(-1);
    temp_f31 *= temp_f31;
    factor = DrawList_squaredDistanceToCamera((void*)((long)arg0 + 0x28));
    temp_f31 = factor * temp_f31;
    index = *(long*)((char*)arg0 + 0x480) - 1;
    while (index >= 0 && temp_f31 < (*(float*)((char*)arg0 + index * 8 + 0x404) * *(float*)((char*)arg0 + index * 8 + 0x404))) index--;
    if (index < 0) return;
    if (*(long*)((char*)arg0 + 0x40) != GetPlayerCarIndex(-1)) goto process;
    if (GetPlayerConfigFlag2(-1) != 0) goto process;
    return;
process:
    firstValue = *(volatile long*)((char*)arg0 + 0x28);
    secondValue = *(volatile long*)((char*)arg0 + 0x2C);
    settings.first = firstValue;
    settings.second.bits = secondValue;
    settings.third = *(volatile long*)((char*)arg0 + 0x30);
    entry = getGroundIndex(arg0, settings.first);
    vector[0] = sZeroPointZero;
    vector[1] = sUnitFloatOne;
    vector[2] = sZeroPointZero;
    result = 0;
    if (queryGroundFromPoint(&entry, &settings, vector, &result, sZeroPointZero) != 0) {
        dot = -PSVECDotProduct(vector, DrawList_getGlobalDrawDirection());
        limit = lbl_80562E9C;
        var_f29 = *(float*)((char*)arg0 + 0x2C) - settings.second.value;
        limit = limit > dot ? limit : dot;
        var_f30 = sUnitFloatOne / limit;
    } else {
        var_f29 = sZeroPointZero;
        var_f30 = lbl_80562EC8;
    }
    mrModelDrawIfVisible(*(long*)((char*)arg0 + index * 8 + 0x400),
                (char*)arg0 + 0x4A0, -1,
                var_f30 * (var_f29 + *(float*)((char*)arg0 + 0x484)));
    i = 0;
    do {
        drawWheelDetailModelIfVisible(*(long*)((char*)arg0 + 0x4D4),
                    temp_f31, var_f29 * var_f30);
        i++;
        arg0 = (char*)arg0 + 4;
    } while (i < 4);
}
#pragma pop

/* Return the model/effect handle (long) stored at +0x48 of the given per-car object. */
/* Return the model/effect handle (long) stored at +0x48 of the given per-car render object. */ long getRenderObjectModel(void *renderObject) {
    return *(long *)((char *)renderObject + 0x48);
}

/* Passes the object pointer held in the +0x4D4 pointer array of `table` at
   `index` to GetWheelTireRadius (effectively reading that object's +0x18 float). */
/* Return the tire radius of the render object's wheel `index`, via its pointer array at +0x4D4 and GetWheelTireRadius. */ void getRenderObjectWheelTireRadius(long table, long index) {
    GetWheelTireRadius(*(long *)(table + index * 4 + 0x4D4));
}

extern void *getValueFile(void *);
__declspec(section ".sdata") extern char lbl_8055AFFC[], lbl_8055B000[], lbl_8055B004[], lbl_8055B00C[];
extern int isResourceRegistered(void *);
extern void releaseValueFile(void *);
extern int hasMRJTItem(int, int);
extern void *mrModelGetInstanceGroupList(int);
extern void registerShadowListener(void *);
extern int fn_802002D4(int, int, int);
extern int createXrayContext(int);
extern float PSVECMag(void *);
extern char *strchr(const char *, int);
extern int mrModelCreateFromPath(void *, int, int);
extern int parseHexString(void);
extern int operatorNew(int, void *);
#pragma cplusplus on
struct VObj_801EE0E0 {
    virtual VObj_801EE0E0 *m8(const char *);
    virtual int mC(const char *);
    virtual int m10(const char *);
    virtual char *m14(const char *);
    virtual void *m18(const char *, const char *);
    virtual int m1C(const char *);
    virtual void m20();
    virtual float m24(const char *);
};
#pragma cplusplus reset
extern unsigned char lbl_802F9AE0[]; __declspec(section ".sdata") extern char lbl_8055B018[], lbl_8055B020[], lbl_8055B028[], lbl_8055B030[], lbl_8055B038[], lbl_8055B040[], lbl_8055B048[], lbl_8055B050[], lbl_8055B058[], lbl_8055B060[], lbl_8055B068[];
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Load the car's .val value file and initialize the vehicle object's render config: driver/vehicle entries, per-entry models and handles, and the X-ray context. */ extern "C" void initVehicleRenderConfig(void *arg0, char *arg1, int arg2, int arg3, char *arg4) {
    VObj_801EE0E0 *table;
    char nameBuf[0x100];
    char big3A0[0x100];
    char big2A0[0x100];
    char big1A0[0x100];
    char small[0x40];
    char buf120[0x40];
    char bufE0[0x40];
    char bufA0[0x40];
    char buf60[0x40];
    char buf10[0x10];
    float val;
    volatile int idx;
    float fmag;
    register char *base = gVehicleUiStringPool;
    VObj_801EE0E0 *p29, *p3_6, *p15, *p3_10, *found;
    void *node, *obj;
    int i, v, h;
    register int j, k;
    char *have;
    register float *out;
    char *cp;
    idx = arg3;
    boundedSprintf(nameBuf, 0x100, base + 0x64, arg1);
    table = (VObj_801EE0E0 *)getValueFile(nameBuf);
    i = 4;
loop1:
    boundedSprintf(small, 0x40, base + 0x74, i + 1);
    found = table->m8(small);
    i -= 1;
    if (found == 0 && i >= 0) goto loop1;
    if (!found) Abend_Panic(base + 0x80, arg1);
    node = found->m14(lbl_8055AFFC);
    p29 = table->m8((const char *)node);
    *(int *)((char *)arg0 + 0x3FC) = found->m1C(lbl_8055B000);
    found->m24(lbl_8055B004);
    v = found->m1C(lbl_8055B00C);
    *(int *)((char *)arg0 + 0x14C) = v;
    if (v < *(int *)((char *)arg0 + 0x3FC)) *(int *)((char *)arg0 + 0x3FC) = (int)v;
    *(int *)((char *)arg0 + 0x148) = 0;
    boundedSprintf(big3A0, 0x100, lbl_8055B018, arg1);
    p29->m18(base + 0xA0, big3A0);
    p29->m18(base + 0xAC, 0);
    boundedSprintf(buf120, 0x40, lbl_8055B020, arg4, p29->m14(lbl_8055B028));
loop8:
    boundedSprintf(bufE0, 0x40, lbl_8055B030, *(int *)((char *)arg0 + 0x148));
    if (p29->mC(bufE0) != 0) {
        val = 0.0f;
        {
        char text[0x20] = "n";
        if (sscanf(p29->m14(bufE0), lbl_8055B038, &val, text) != 2) {
            Abend_Panic(base + 0xB8, arg1, p29->m14(bufE0));
        }
        cp = strchr(text, 'y');
        }
        h = *(int *)((char *)arg0 + 0x148) * 8;
        out = (float *)(*(int *)((char *)arg0 + 0x170) + h);
        *out = val;
        *((char *)out + 4) = (cp != 0);
        *(int *)((char *)arg0 + 0x148) = *(int *)((char *)arg0 + 0x148) + 1;
        goto loop8;
    }
    v = *(int *)((char *)arg0 + 0x148);
    if (*(int *)((char *)arg0 + 0x14C) >= v) *(int *)((char *)arg0 + 0x14C) = v - 1;
    if (table->m10(lbl_8055B040) != 0) {
        int j2;
        p3_6 = table->m8(lbl_8055B040);
        have = p3_6->m14(lbl_8055B028);
        node = arg0;
        j2 = 0;
loop16:
        boundedSprintf(buf10, 0x10, lbl_8055B030, j2);
        boundedSprintf(bufA0, 0x40, base + 0xD8, arg1, have, j2 + 1);
        if (p3_6->mC(buf10) != 0 && isResourceRegistered(bufA0) != 0) {
            *(void **)((char *)node + 0x400) = (void *)mrModelCreateFromPath(bufA0, 0, (int)arg4);
            *(float *)((char *)node + 0x404) = p3_6->m24(buf10);
            j2++;
            node = (char *)node + 8;
            if (0x10 > j2) goto loop16;
        }
        *(int *)((char *)arg0 + 0x480) = j2;
        if (j2 > 0) {
            obj = mrModelGetInstanceGroupList(*(int *)((char *)arg0 + 0x400));
            fmag = PSVECMag((char *)obj + 0x20);
            *(float *)((char *)arg0 + 0x484) = *(float *)((char *)obj + 0x1C) + fmag;
            ((void (*)(void *))registerShadowListener)(arg0);
        } else {
            *(float *)((char *)arg0 + 0x484) = sZeroPointZero;
        }
    } else {
        *(int *)((char *)arg0 + 0x480) = 0;
    }
    releaseValueFile(table);
    {
        char buf20[0x20];
        int v3;
        void *node3;
        int k3, j3;
        boundedSprintf(buf20, 0x20, lbl_8055B048, (int)buf120);
        if (isResourceRegistered(buf20) == 0) boundedSprintf(buf20, 0x20, lbl_8055B050, buf120);
        node3 = arg0;
        j3 = 0;
        k3 = 0;
        while (j3 < *(int *)((char *)arg0 + 0x148)) {
            boundedSprintf(buf60, 0x40, base + 0xE8, (int)buf120, j3);
            *(void **)((char *)node3 + 0x44) = (void *)mrModelCreateFromPath(buf60, idx, (int)arg4);
            v3 = 0;
            *(void **)((char *)node3 + 0x84) = *(void **)((char *)node3 + 0x44);
            if (hasMRJTItem(*(int *)((char *)node3 + 0x44), (int)lbl_8055B058) != 0 || hasMRJTItem(*(int *)((char *)node3 + 0x44), (int)lbl_8055B060) != 0) v3 = 1;
            ((char *)*(int *)((char *)arg0 + 0x170) + k3)[5] = v3;
            v3 = hasMRJTItem(*(int *)((char *)node3 + 0x44), (int)lbl_8055B068);
            node3 = (char *)node3 + 4;
            ++j3;
            ((char *)*(int *)((char *)arg0 + 0x170) + k3)[6] = v3;
            k3 += 8;
        }
        h = *(int *)((char *)arg0 + 0x48);
        *(void **)((char *)arg0 + 0x178) = (void *)mrModelCreateFromPath(buf20, idx, (int)arg4);
    }
    *(int *)((char *)arg0 + 0x17C) = createModelHandle(*(int *)((char *)arg0 + 0x178), lbl_8055B068, -1);
    *(int *)((char *)arg0 + 0x180) = createModelHandle(*(int *)((char *)arg0 + 0x178), base + 0xF4, -1);
    *(int *)((char *)arg0 + 0x184) = fn_802002D4((int)arg1, h, idx);
    node = p29->m18(base + 0x100, base + 0x10C);
    h = operatorNew(4, base + 0x100);
    if (h) h = ((int (*)(int, int))createXrayContext)(h, (int)node);
    *(int *)((char *)arg0 + 0x3F0) = h;
    boundedSprintf(big2A0, 0x100, base + 0x118, arg1);
    if (isResourceRegistered(big2A0) == 0) boundedSprintf(big2A0, 0x100, base + 0x128, arg1);
    {
        void *node4;
        VObj_801EE0E0 *p15_4;
        int k4, j4;
        VObj_801EE0E0 *p3_10_4;
        *(int *)((char *)arg0 + 0x150) = 0;
        p15_4 = (VObj_801EE0E0 *)getValueFile(big2A0);
        node4 = (char *)arg0 + 0x154;
        k4 = 0;
        j4 = 0;
loop36:
        boundedSprintf(big1A0, 0x100, base + 0x138, j4 + 1);
        if (p15_4->m10(big1A0) != 0) {
            p3_10_4 = p15_4->m8(big1A0);
            *(int *)((char *)arg0 + 0x150) = j4 + 1;
            *(int *)node4 = p3_10_4->m1C(base + 0x144);
            *(int *)((char *)node4 + 4) = p3_10_4->m1C(base + 0x150);
            p3_10_4->m14(base + 0x15C);
            h = parseHexString();
            *(int *)((char *)node4 + 8) = h;
            k4 |= h;
            node4 = (char *)node4 + 0xC;
            j4++;
            goto loop36;
        }
        *(int *)((char *)arg0 + 0x15C) = *(int *)((char *)arg0 + 0x15C) | (~(k4 | k4) & 1);
        if (*(int *)((char *)arg0 + 0x150) == 0) {
            *(int *)((char *)arg0 + 0x150) = 1;
            *(int *)((char *)arg0 + 0x15C) = -1;
            *(int *)((char *)arg0 + 0x154) = 0;
            *(int *)((char *)arg0 + 0x158) = **(int **)((char *)arg0 + 0x188);
        }
        releaseValueFile(p15_4);
    }
}
#pragma pop
extern char kWheelClassKey[];
extern char kParamGroupFront[8];
extern char kParamGroupRear[8];
long createWheelObject(void *, long, long);
#define CAR_PARAM_SET(car) (*(void **)(*(char **)((char *)(car) + 0x188) + 0x2134)) /* the car's parameter record */
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Attaches a wheel to each of a car's four wheel slots (+0x4D4): the front axle's
 * two wheels read their "wheel_class" out of the car's "Front" parameter group and
 * the rear axle's two out of "Rear", allocate a wheel of that class for this car,
 * and the wheel's tire radius goes to the vehicle's radius array at +0x10C. */
extern "C" void initVehicleWheels(void *car, void *vehicle) {
    /* A car's parameter record: virtual 0 picks a named group ("Front"/"Rear"),
     * virtual 3 reads a key ("wheel_class") out of that group. */
    class ParamNode {
    public:
        virtual void *getGroup(void *);
        virtual void *m1(void *);
        virtual void *m2(void *);
        virtual void *getKey(void *);
    };
    char *carIter;
    char *radiusIter;
    long wheelIndex;
    long isFrontAxle;
    ParamNode *paramSet;
    ParamNode *wheelClass;
    radiusIter = (char *)vehicle;
    carIter = (char *)car;
    wheelIndex = 0;
    do {
        isFrontAxle = 0;
        if (wheelIndex == 0) goto front;
        if (wheelIndex != 1) goto checked;
    front:
        isFrontAxle = 1;
    checked:
        if (isFrontAxle) {
            paramSet = (ParamNode *)CAR_PARAM_SET(car);
            wheelClass = (ParamNode *)paramSet->getGroup(kParamGroupFront);
            wheelClass = (ParamNode *)wheelClass->getKey(kWheelClassKey);
        } else {
            paramSet = (ParamNode *)CAR_PARAM_SET(car);
            wheelClass = (ParamNode *)paramSet->getGroup(kParamGroupRear);
            wheelClass = (ParamNode *)wheelClass->getKey(kWheelClassKey);
        }
        *(long *)(carIter + 0x4D4) = createWheelObject(wheelClass, *(long *)((char *)car + 0x40), wheelIndex);
        *(float *)(radiusIter + 0x10C) = GetWheelTireRadius(*(long *)(carIter + 0x4D4));
        wheelIndex++;
        carIter += 4;
        radiusIter += 4;
    } while (wheelIndex < 4);
}
#pragma cplusplus reset
extern void boundedSprintf(void *, int, const char *, ...);
extern void *getQuietValueFile(void *);
extern void releaseValueFile(void *);
extern int mrModelCreateFromPath(void *, int, int);
extern int parseHexString(void);
extern char gVehicleUiStringPool[];
extern char sBonesetSectionName;
#pragma cplusplus on
/* Loads UI/string configuration for the given index from a named resource and fills output fields in output (model handle at +0x488, flags at +0x48C/+0x490/+0x494, hex string at +0x498, 1<<shift at +0x49C) and a name at nameOut+0xEC. */ extern "C" void loadResourceConfig(void *arg0, void *arg1, int arg2, int arg3) {
 /* Loads UI/string configuration for the given index from a named resource and fills output fields. */
 char *base = gVehicleUiStringPool;
   char pathBuffer[0x100]; char nameBuf[0x100]; ConfigSection *resource; ConfigSection *obj; int objId; int value, shift;
  boundedSprintf(pathBuffer,0x100,base+0x174,arg2);
  resource=(ConfigSection *)getQuietValueFile(pathBuffer);
  if(resource != 0 && resource->hasSection(&sBonesetSectionName) != 0) {
   obj=resource->getSection(&sBonesetSectionName);
   objId=obj->getValue(base+0x194);
   boundedSprintf(nameBuf,0x100,base+0x188,arg2,objId);
   *(int *)((char *)arg0+0x488)=mrModelCreateFromPath(nameBuf,0,arg3);
   *(int *)((char *)arg0+0x48C)=obj->getInt(base+0x1A0);
   *(int *)((char *)arg0+0x490)=obj->getInt(base+0x1AC);
   *(int *)((char *)arg0+0x494)=obj->getInt(base+0x1B8);
   if(obj->hasEntry(base+0x15C)!=0) {
    obj->getValue(base+0x15C);
    *(int *)((char *)arg0+0x498)=parseHexString();
   } else *(int *)((char *)arg0+0x498)=-1;
   shift=obj->getInt(base+0x1C4);
   *(int *)((char *)arg0+0x49C)=1<<shift;
   value=obj->getValue(base+0x1D8);
  boundedSprintf((char *)arg1+0xEC,0x20,base+0x188,arg2,value);
  releaseValueFile(resource); return;
 }
 *(int *)((char *)arg0+0x488)=-1; *(int *)((char *)arg0+0x494)=0; *((char *)arg1+0xEC)=0;
}
#pragma cplusplus reset
void refreshVehicleEffectState(void *, long);
long getRacerStateBlock(void);
void setupVehicleDashboard(long, long);
void MRModel_ReleaseModel(long);
/* Release the model handle stored at offset 0x488 of the given object. */
/* Release the vehicle render object's model handle at +0x488 and reset it to MODEL_INVALID (-1). */ void releaseVehicleRenderModel(void *renderObject) {
    long handle;
    handle = *(long *)((char *)renderObject + 0x488);
    if (handle != -1) {
        MRModel_ReleaseModel(handle);
        *(long *)((char *)renderObject + 0x488) = -1;
    }
}

#pragma push
#pragma opt_propagation off
#pragma cplusplus on
/* Sets up one vehicle's instrument block: derives the car's value from the
 * racer state block, registers it with the car manager, then fetches the
 * "Chassis" config section through the vehicle's property object and builds
 * the seven gauge records (0x54 bytes each, from +0x18C) and the slope record
 * at +0x3D8 from the pooled entry-name strings. */ extern "C" void setupVehicleDashboard(long vehicle, long baseValue) {
    extern void setCarMgrEntryValue(int, int);
    extern char sTwelvePointThree;
    extern char sChassisPropertyLabel;
    extern float sUnitFloatOne;
    extern float sZeroPointZero;
    extern float sGaugeRangeFraction;
    extern float sTempGaugeRangeHigh;
    extern float sTempGaugeRangeLow;
    struct Property {
        virtual int get(int);
    };
    char *gaugeNames = gVehicleUiStringPool;
    int chassisId;
    void *chassisProps;
    long carValue;

    carValue = baseValue + *(long *)((char *)vehicle + 0x34);
    *(long *)((char *)vehicle + 0x3C) = carValue;
    setCarMgrEntryValue(*(int *)((char *)vehicle + 0x40), carValue);

    chassisProps = *(void **)((char *)*(void **)((char *)vehicle + 0x188) + 0x2134);
    chassisId = ((Property *)chassisProps)->get((int)&sChassisPropertyLabel);

    /* Gauge records, 0x54 bytes apart from +0x18C: this first call fills the
     * last one (+0x384); ids are offsets into the car value, except the first
     * gauge whose id is the address of sTwelvePointThree. */
    setupGaugeFromConfig((void *)(vehicle + 0x384), (void *)chassisId,
                *(int *)((char *)vehicle + 0x178), gaugeNames + 0x1E4,
                (int)&sTwelvePointThree, sUnitFloatOne, sZeroPointZero);
    setupGaugeFromConfig((void *)(vehicle + 0x18C), (void *)chassisId,
                *(int *)((char *)vehicle + 0x178), gaugeNames + 0x1F0,
                *(int *)((char *)vehicle + 0x3C) + 0x4C, sGaugeRangeFraction, sZeroPointZero);
    /* Slope record (+0x3D8, 0x14 bytes) fitted from the chassis part's val1/val2
     * vectors, scaled by sGaugeRangeFraction. */
    setupSlopeFromPoints((void *)(vehicle + 0x3D8), (void *)chassisId,
                (int)(gaugeNames + 0x1FC),
                *(int *)((char *)vehicle + 0x3C) + 0x4C,
                sGaugeRangeFraction, sZeroPointZero);
    setupGaugeFromConfig((void *)(vehicle + 0x1E0), (void *)chassisId,
                *(int *)((char *)vehicle + 0x178), gaugeNames + 0x20C,
                *(int *)((char *)vehicle + 0x3C) + 0x34, sUnitFloatOne, sZeroPointZero);
    setupGaugeFromConfig((void *)(vehicle + 0x234), (void *)chassisId,
                *(int *)((char *)vehicle + 0x178), gaugeNames + 0x218,
                *(int *)((char *)vehicle + 0x3C) + 0x2B0, sUnitFloatOne, sZeroPointZero);
    setupGaugeFromConfig((void *)(vehicle + 0x288), (void *)chassisId,
                *(int *)((char *)vehicle + 0x178), gaugeNames + 0x22C,
                *(int *)((char *)vehicle + 0x3C) + 0x2AC, sTempGaugeRangeHigh, sTempGaugeRangeLow);
    setupGaugeFromConfig((void *)(vehicle + 0x2DC), (void *)chassisId,
                *(int *)((char *)vehicle + 0x178), gaugeNames + 0x23C,
                *(int *)((char *)vehicle + 0x3C) + 0x2A0, sTempGaugeRangeHigh, sTempGaugeRangeLow);
    setupGaugeFromConfig((void *)(vehicle + 0x330), (void *)chassisId,
                *(int *)((char *)vehicle + 0x178), gaugeNames + 0x250,
                *(int *)((char *)vehicle + 0x3C) + 0x2B8, sUnitFloatOne, sZeroPointZero);
}
#pragma cplusplus reset
#pragma pop

#pragma push
#pragma scheduling 603
/** Builds the dashboard of every live vehicle render object.
 *
 *  Walks the first 8 slots of gCarEffectIdTable and, for each present car,
 *  sets up its dashboard from the current racer's state block; the walk stops
 *  at the first empty slot. Returns the table entry that ended the walk
 *  (0 when all slots are in use).
 */
long setupAllVehicleDashboards(void)
{
  long *entry;
  long racerState;
  unsigned long slot;
  long effectId;
  racerState = getRacerStateBlock();
  entry = gCarEffectIdTable;
  slot = 0;
  while ((effectId = (slot < 8u) ? *entry : 0) != 0)
  {
    setupVehicleDashboard(effectId, racerState);
    entry++;
    slot++;
  }
  return effectId;
}
#pragma pop
extern void *constructVehicleRenderObject();
extern int sHeapVehicleRenderVtable[64];
#pragma scheduling off
void **constructHeapVehicleRenderObject(void **object) {
    /* Construct a heap-owned vehicle render object (world tag 0x53): run the shared
       vehicle constructor, then swap in the vtable whose destructor frees the object. */
    constructVehicleRenderObject(object);
    *object = &sHeapVehicleRenderVtable;
    return object;
}
#pragma scheduling on

/* Deleting destructor for the heap-owned vehicle render object (sHeapVehicleRenderVtable slot 0): run vehicle destruction, then free the object from the memory ring if requested. */
long __dt__HeapVehicleRenderObject(long self, long shouldDelete) {
    if (self != 0) {
        destroyVehicleRenderObject((void*)self, 0);
        if (shouldDelete > 0) {
            fn_80128668((void*)self);
        }
    }
    return self;
}

/* Look up the vehicle's render object by its render slot and point the effect render state's three sub-block fields (0x16C/0x170/0x174) at that object's parts (+0x44/+0xC8/+0x148), then refresh the effect state from the vehicle. */ void bindVehicleRenderObjects(void *renderState, void *vehicle) {
    unsigned int slot;
    unsigned int renderObject;
    /* Look up the vehicle's render-object slot in the per-slot table, store three
       data-block pointers from that object into renderState, then finish the setup. */
    slot = *(unsigned int *)((char *)vehicle + 0xFA8);
    renderObject = *(unsigned int *)((char *)gCarEffectIdTable + slot * 4);
    *(unsigned int *)((char *)renderState + 0x16C) = renderObject + 0x44;
    *(unsigned int *)((char *)renderState + 0x170) = renderObject + 0xC8;
    *(unsigned int *)((char *)renderState + 0x174) = renderObject + 0x148;
    refreshVehicleEffectState(renderState, (long)vehicle);
}

/* Constant-true vehicle-render predicate: always returns 1 so callers take the enabled path; no direct C callers, reached only through a registered callback/vtable slot. */ unsigned int alwaysTrueVehicleQuery(void) {
#define ALWAYS_TRUE 1
    /* Constant predicate: always reports true so callers take the enabled path. */
    unsigned int enabled = ALWAYS_TRUE;
    return enabled;
}

