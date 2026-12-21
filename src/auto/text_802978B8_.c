extern int gShadowListenerCount;
extern void *lbl_8055F7A8;
extern int lbl_8055F7AC;
extern const char lbl_803493F8[];
extern void noopStaticShadowRecordInit(void);
extern void *operatorNewArray(int, const char *);
extern void *constructNewArray(void (*)(void), int, int, int);
extern int lbl_804B4F10[];
void clearShadowListeners(void);
extern unsigned char shadowVolumeFailLogged;
extern void *s_logFormatString;
extern const char s_shadowVolumesFailedMessage[];
extern int DrawList_BeginAlphaOverlay(void *);
extern void drForwardCullModeSwap(int);
extern void *getSceneState(void);
extern void notifySceneListeners(void);
extern void drawShadowVolumeRecords(void);
extern void DrawList_EndAlphaOverlay(void);
extern void Abend_Log(void *, ...);

#define gStaticShadowRecords lbl_8055F7A8 /* the "static shadows" heap block */
#define gStaticShadowCount   lbl_8055F7AC /* entries in use, of the 0x80 allocated */
#define Model_releaseInstance MRModel_ReleaseModel /* mrmodel: drop one model instance */
#define Mem_freeArray        freeNewArrayBlock  /* free a block operatorNewArray allocated */

/* One entry of the static-shadow list (addStaticShadow appends, drawShadowVolumeRecords draws,
 * destroyStaticShadows releases): the mrmodel instance made from the caller's model, the
 * group mask and 4x3 matrix (3x3 rotation, then the world position at +0x2C)
 * it is drawn with, and the two floats of the per-frame cull. */
typedef struct StaticShadow {
    void *model;       /* +0x00 mrmodel instance; MRModel_ReleaseModel releases it */
    int groupMask;     /* +0x04 which of the instance's groups to draw */
    float matrix[12];  /* +0x08 rotation at +0x00, position at +0x2C */
    float fade;        /* +0x38 value used when the camera is out of range */
    float range;       /* +0x3C cull radius, stretched by the truck's speed */
} StaticShadow;

typedef struct Obj Obj;
typedef void (*ObjMethod)(Obj *);
typedef struct {
    ObjMethod slots[8];
} ObjVtable;
struct Obj {
    ObjVtable *vtable;
};

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sShadowVolumeHandle;
void destroyStaticShadows(void);
extern void allocStaticShadowRecords(void);
/* Initialize the static-shadow module: clear the listener list, allocate the shadow record array, and seed the shadow-volume handle with its sentinel. */
void initStaticShadows(void) {
    clearShadowListeners();
    allocStaticShadowRecords();
    sShadowVolumeHandle = (void *)0x50000000;
}

#define gListenerCount gShadowListenerCount /* number of registered shadow listeners */
/* Shut down the static-shadow module: release its shadows and clear the listener count. */ void teardownStaticShadows(void) {
    /* Shut down the static-shadow module: release its shadows and clear the listener count. */
    destroyStaticShadows();
    gListenerCount = 0;
}
#undef gListenerCount

#pragma push
#pragma scheduling 603
/* If the shadow volume handle is ready, apply the current camera flag, draw the shadow volume records and notify listeners, then finish the alpha overlay; otherwise log the failure once. */
void drawShadowVolumes(void) {
    if (DrawList_BeginAlphaOverlay(sShadowVolumeHandle)) {
        drForwardCullModeSwap((*(unsigned int *)((char *)getSceneState() + 0x10) >> 1) & 1);
        drawShadowVolumeRecords();
        notifySceneListeners();
        DrawList_EndAlphaOverlay();
    } else if (shadowVolumeFailLogged == 0) {
        shadowVolumeFailLogged = 1;
        Abend_Log(&s_logFormatString, s_shadowVolumesFailedMessage);
    }
}
#pragma pop
/* Intentionally empty no-op; placeholder hook in the static-shadow lifecycle sequence. */
/* Intentionally empty init hook in the static-shadow lifecycle sequence; does nothing in this build. */ void noopStaticShadowInit(void) {
}

/* Empty no-op hook called by the per-frame shutdown pass (resetFrameSubsystems);
 * the static-shadow module has no per-frame teardown work to do. */
/* Intentionally empty init hook in the static-shadow lifecycle sequence; does nothing in this build. */ void staticShadowFrameTeardown(void) {
}

void addShadowListener();
void addStaticShadow(void *, void *, int, float, float);
/* Public entry point for registering a static-shadow listener: tail-calls the
 * internal list-appender (addShadowListener), passing the caller's object pointer through. */
/* Public entry point for registering a static-shadow listener: tail-calls addShadowListener, passing the caller's object pointer through. */ void registerShadowListener(void) {
    addShadowListener();
}

/* Thin wrapper that forwards a static-shadow registration to addStaticShadow:
 * the model instance, its 3x3 matrix, group mask, fade and cull radius. */
/* Thin wrapper forwarding a static-shadow registration to addStaticShadow (model source, matrix, group mask, fade, cull range). */ void addStaticShadowRecord(void *modelSource, void *sourceMatrix, int groupMask, float fade, float cullRange) {
    addStaticShadow(modelSource, sourceMatrix, groupMask, fade, cullRange);
}

/* Set the static-shadow module's shadow-volume handle (0x50000000 sentinel at init, 0 to clear). */
/* Store the static-shadow module's shadow-volume handle in sShadowVolumeHandle (0x50000000 sentinel at init, 0 to clear). */ void setShadowVolumeHandle(void* shadowVolumeHandle) {
    sShadowVolumeHandle = shadowVolumeHandle;
}


    
/* Empty the static-shadow listener list by resetting the count of registered
 * listeners to zero (the list itself is addShadowListener's array). */
void clearShadowListeners(void) {
    gShadowListenerCount = 0;
}

#pragma cplusplus on
/* Calls virtual method 5 on each registered shadow-listener object in the listener list. */
extern "C" void notifySceneListeners(void) {
    class ShadowListener {
    public:
        virtual void m0();
        virtual void m1();
        virtual void m2();
        virtual void m3();
        virtual void m4();
        virtual void m5();
    };
    int index;

#define gListenerCount gShadowListenerCount /* number of registered shadow listeners */
#define gListenerList  lbl_804B4F10 /* array of registered listener pointers */
    for (index = 0; index < gListenerCount; index++) {
        ShadowListener *listener = ((ShadowListener **)(void *)gListenerList)[index];
        listener->m5();
    }
#undef gListenerCount
#undef gListenerList
}
#pragma cplusplus off
#define gListenerCount gShadowListenerCount /* number of registered shadow listeners */
#define gListenerList  lbl_804B4F10 /* array of registered listener pointers */
/* Register a shadow listener: append its pointer to the bounded listener list (max 0x40 entries). */
/* Register a shadow listener: append its pointer to the bounded listener list (max 0x40 entries). */ void addShadowListener(int listener) {
    int index = gListenerCount;
    if (index >= 0x40) return;
    gListenerList[index] = listener;
    gListenerCount = index + 1;
}

#pragma scheduling invalid_target
/* Allocate the static-shadow record array (0x80 StaticShadow entries of 0x40 bytes) and clear the count. */
void allocStaticShadowRecords(void) {
    gStaticShadowRecords = ((void *(*)(void *, void (*)(void), int, int, int))constructNewArray)(operatorNewArray(0x2010, lbl_803493F8), noopStaticShadowRecordInit, 0, 0x40, 0x80);
    gStaticShadowCount = 0;
}
#pragma scheduling on
extern void *lbl_8055F7A8;
extern int lbl_8055F7AC;
extern const char lbl_803493F8[];
extern void freeNewArrayBlock(void *);
extern void MRModel_ReleaseModel(void *);
extern void *operatorNewArray(int, const char *);
extern void *constructNewArray(void (*)(void), int, int, int);
/* No-op element-initializer callback for the static-shadow record array: passed
 * to constructNewArray when that table is created; records need no per-element setup. */
/* Intentionally empty init hook in the static-shadow lifecycle sequence; does nothing in this build. */ void noopStaticShadowRecordInit(void) {}

/* Release every static shadow's model instance, hand the "static shadows" block
   back to the heap and leave the list empty. */
/* Release every static shadow's model instance, free the list block and clear the list. */ void destroyStaticShadows(void) {
    int entryOffset = 0;
    int index = 0;
    goto test;
loop:
    Model_releaseInstance(((StaticShadow *)((char *)gStaticShadowRecords + entryOffset))->model);
    entryOffset += sizeof(StaticShadow);
    index++;
test:
    if (index < gStaticShadowCount)
        goto loop;
    if (gStaticShadowRecords != 0)
        Mem_freeArray((char *)gStaticShadowRecords - 0x10);
    gStaticShadowRecords = 0;
    gStaticShadowCount = 0;
}

extern void *DrawList_getCurrentMatrix(void);
extern float GetPlayerSpeed(int);
extern double mslSqrt(void);
extern float PSVECSquareDistance(void *, void *);
extern void mrModelDrawIfVisible(int, void *, int);
extern const float lbl_80564580;
extern const float lbl_80564584;
extern const float lbl_80564588;
extern char s_floatEpsilon[];
#pragma paired_single off
extern double __fabs(double);
#pragma push
#pragma processor 750
void drawShadowVolumeRecords(void) {
    typedef struct { int x, y, z; } TmpVec;
    TmpVec cameraPosition;
    void *camera;
    int offset;
    int i;
    char *record;
    float zero;
    float one;
    float five;
    float speed;
    float value;

    camera = DrawList_getCurrentMatrix();
    cameraPosition = *(TmpVec *)((char *)camera + 0x24);
    i = 0;
    offset = 0;
    zero = lbl_80564584;
    one = lbl_80564580;
    five = lbl_80564588;

    for (; i < lbl_8055F7AC; offset += 0x40, i++) {
        float cur;
        float tmp;
        float t;
        record = (char *)lbl_8055F7A8 + offset;
        speed = GetPlayerSpeed(-1);
        speed = speed * speed;
        if (speed * PSVECSquareDistance(&cameraPosition, record + 0x2C) >
            *(float *)(record + 0x3C) * *(float *)(record + 0x3C)) {
            tmp = (float)mslSqrt();
            cur = *(float *)(record + 0x38);
            t = ((tmp - *(float *)(record + 0x3C)) - zero) / five;
            if (one < t) {
                t = one;
            }
            t = (t > zero) ? t : zero;
            cur += t * (zero - cur);
            value = cur;
        } else {
            value = *(float *)(record + 0x38);
        }

        if (!((float)__fabs((double)value) <= *(float *)s_floatEpsilon)) {
            mrModelDrawIfVisible(*(int *)record, record + 8, *(int *)(record + 4));
        }
    }
}
#pragma pop
extern void *mrModelCreateFromPath(void *, int, int);
/* Append a static-shadow record (model instance, group mask, 4x3 transform, fade
 * and cull range) to the global list, copying the transform words from
 * sourceMatrix; does nothing once the 0x80-entry list is full. */
void addStaticShadow(void *modelSource, void *sourceMatrix, int groupMask, float fade, float cullRange) {
    unsigned int nextWord = 0;
    int count;
    unsigned int *record;
    unsigned int *source;
    unsigned int word;

    count = gStaticShadowCount;
    if (0x80 <= count)
        return;

    record = (unsigned int *)gStaticShadowRecords + count * 0x10;
    source = (unsigned int *)sourceMatrix;
    record[0] = (unsigned int)mrModelCreateFromPath(modelSource, 0, 0);
    word = source[0];
    record[1] = (unsigned int)groupMask;
    nextWord = source[1];
    record[2] = word;
    word = source[2];
    record[3] = nextWord;
    nextWord = source[3];
    record[4] = word;
    word = source[4];
    record[5] = nextWord;
    nextWord = source[5];
    record[6] = word;
    word = source[6];
    record[7] = nextWord;
    nextWord = source[7];
    record[8] = word;
    word = source[8];
    record[9] = nextWord;
    nextWord = source[9];
    record[10] = word;
    word = source[10];
    record[11] = nextWord;
    nextWord = source[11];
    record[12] = word;
    record[13] = nextWord;
    *(float *)&record[14] = fade;
    *(float *)&record[15] = cullRange;
    gStaticShadowCount += 1;
}

