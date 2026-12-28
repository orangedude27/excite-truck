#include <types.h>
#include <revolution/MTX/mtxtypes.h> /* Vec, Vec2 */

#pragma cplusplus on
struct VObj_8017D93C { virtual void d0(int); };
#pragma cplusplus reset

#pragma small_data off
__declspec(section ".data") extern float s_floatEpsilon;
#pragma small_data on

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma small_data off
extern char sBallBodyVtable[];
#pragma small_data on
extern void *operatorNew(int, void *);
extern void initPhobBody(void);
extern void updateNodeTransform(void *);
extern void addOffsetVector(void *, void *);
extern void appendMeasuredChild(void *, void *);
extern void addEntry(void *, int, int);
extern int createSound3D(void *, int, void *, void *);
extern float lbl_80561BE0;
extern float lbl_80561C04;
extern float lbl_80561C08;
extern char lbl_80331DB4[];
extern char sSphrShapeVtable[];
extern char lbl_80331DA4[];
extern char lbl_80331D98[];
extern char lbl_80331D8C[];
#pragma cplusplus on
struct VObj_8017D6E0 {
    virtual void f8(); virtual void fC(); virtual void f10(); virtual void f14();
    virtual void f18(); virtual void f1C(); virtual void f20(); virtual void f24();
    virtual void f28(); virtual void f2C(); virtual void f30(); virtual void f34();
    virtual void f38(); virtual void f3C(); virtual void f40(int);
};
#pragma cplusplus reset
#pragma cplusplus on
/* The object getDeitySlot gives for a target id; slot 0x10 returns the state whose +0x24
   says whether the target can still have a body dropped next to it. */
struct VT8017DCB4 { virtual void f0(); virtual void f1(); virtual void* f2(); virtual void f3(); virtual void* f4(); };
#pragma cplusplus reset

/* Scene object tag (object+0x10) of the AI trucks; see FOURCC_* in text_801D21C0_.c. */
#define FOURCC_ACAR 0x41434152 /* 'ACAR' */

/* A rigid-body ball that follows the scene object in targetId.  Its class vtable is
   sBallBodyVtable; fn_8017B81C steps the simulation and fn_8017DEE0 moves the body to a
   transform.  Only the fields used by this file are named. */
typedef struct BallBody {
    /* 0x00 */ void *vt;
    /* 0x04 */ u8 pad04[0x38];
    /* 0x3C */ f32 rotation[9]; /* body space -> world */
    /* 0x60 */ Vec position;
    /* 0x6C */ s16 groundId;    /* what the body stands on, -1 for nothing */
    /* 0x6E */ u8 pad6E[0xAA];
    /* 0x118 */ Vec velocity;
    /* 0x124 */ u8 pad124[0xC4];
    /* 0x1E8 */ u8 flag1E8;
    /* 0x1E9 */ u8 moved;       /* set by fn_8017DEE0, cleared once the body is refreshed */
    /* 0x1EA */ u8 pad1EA[0x06];
    /* 0x1F0 */ s32 followMode; /* 0 = undecided, 1 = anything else, 2 = an 'ACAR' truck */
    /* 0x1F4 */ f32 decideTime; /* when followMode gets decided, against getCurrentGameTimeSeconds() */
    /* 0x1F8 */ s32 targetId;   /* the scene object this body follows */
    /* 0x1FC */ u8 needsReposition;
    /* 0x1FD */ u8 enabled;
    /* 0x1FE */ u8 placed;
    /* 0x1FF */ u8 pad1FF;
    /* 0x200 */ Vec spawnPosA;    /* position copy handed to a sound emitter */
    /* 0x20C */ Vec spawnPosB;    /* second position copy handed to a sound emitter */
    /* 0x218 */ s32 sound0;       /* owned sound emitter handles; destroyBallBody deletes these */
    /* 0x21C */ s32 sound1;
    /* 0x220 */ s32 sound2;
    /* 0x224 */ f32 field224[3];  /* copied from the spawn params at setup */
} BallBody;

/* Spawn configuration handed to setupBallBody: which object to follow, the
 * ball's physical sizes, and three floats copied onto the body. Only fields
 * this file uses are named. */
typedef struct BallSpawnParams {
    u8  pad00[0x18];
    s32 targetId;    /* 0x18 */
    f32 scale0x20;   /* 0x20 */
    f32 scale0x24;   /* 0x24 */
    f32 radius0x28;  /* 0x28 */
    f32 height0x2C;  /* 0x2C */
    u8  enabled;     /* 0x30 */
    u8  pad31[0x03];
    f32 field34[3];  /* 0x34 */
} BallSpawnParams;

/* A Vec handed to the ground query probeGroundSurface as the three words it reads. */
typedef struct WordVec3 { s32 x, y, z; } WordVec3;
void destroySoundObject(void*, unsigned int);
void freeSound3DPoolObject(void*);
#pragma push
#pragma dont_inline on
/* Returns the shared game clock (seconds since start), used as the time base
   for the AI-truck bodies' timers and decision deadlines. */
/* Return the shared game clock sCurrentGameTime (seconds since start), the time base for body timers and deadlines. */ float getCurrentGameTimeSeconds(void) {
    extern float sCurrentGameTime; /* current game time */
    return sCurrentGameTime;
}

#pragma scheduling invalid_target
/* Write the spawn position of target `targetId` into out: X/Z come from the target
   spawn table (owner->sub->table), and Y stacks spawn lanes at -1000 + 2*targetId. */
void getTargetSpawnPosition(float *out, int targetId) {
    extern void *getSessionOwner(void);
    void *owner = getSessionOwner();
    void *section = *(void **)((char *)owner + 0x2C);
    float *spawnTable = *(float **)((char *)section + 0x1C);

    out[0] = spawnTable[0];
    out[1] = 0.0f;
    out[2] = spawnTable[1];
    out[1] = -1000.0f + (float)(targetId * 2);
}

extern void *getRegisteredObject(int ownerIndex);
extern void gatherPhobLists(void *outLists, int *inoutCount, float *pos);
extern float PSVECDotProduct(float *a, float *b);
extern void PSVECNormalize(float *src, float *dst);
extern double mslSqrt(float x);
extern float randFloatInRange(int rngSlot, float minValue, float maxValue);
/* Records an external impulse in the body's 16-entry impulse table (merged at
   the per-frame flow step) and applies it now; direction is scaled by magnitude.
   contactOverride may be null; owner is the registered object, or null. */
extern void applyExternalImpulse(void *phob, int sourceId, int mergeKey, float *direction, float *contact, int tag, int contactOverride, void *owner, float magnitude);
/* The blast's tunables: 1.0f, the minimum squared distance that still reacts,
   the contact-point jitter range, and how far the push is biased downwards. */
extern float floatMinDistSq, floatOnePointZero, floatJitterMin, floatJitterMax, floatBlastDownBias;
#pragma cplusplus on
/* A physics object (phob) as the blast sees it: only the "can this be pushed?"
   query, which is vtable slot 15, is called. */
struct PhysObject { virtual int a0(); virtual int a1(); virtual int a2(); virtual int a3(); virtual int a4(); virtual int a5(); virtual int a6(); virtual int a7(); virtual int a8(); virtual int a9(); virtual int a10(); virtual int a11(); virtual int a12(); virtual int a13(); virtual int isBlastable(); };
#pragma cplusplus reset
/* The prefix of a physics object (phob) that a blast reads: the body-to-world
   rotation matrix rows used to spin the push, and the body position. */
typedef struct Phob {
    /* 0x00 */ void *vt;
    /* 0x04 */ u8 pad04[0x38];
    /* 0x3C */ f32 rotation[9]; /* body space -> world; row 0 = right, row 2 = up */
    /* 0x60 */ Vec position;
} Phob; 
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
/**
 * Radial blast: pushes every physics object in the phob grid cells around
 * `origin`, within `blastRadius`, away from that point at a distance-scaled
 * part of `blastStrength`; the phob whose address matches `sourceObject`
 * (compared as a pointer) always takes the full push. Contact points are
 * jittered randomly on the object's footprint so the impulse spins it, and each
 * push is submitted as external impulse 1001 on `impulseTarget` (the registered
 * owner, or NULL). Called by handleBallBodyImpact with a 5-unit, 17500-strength
 * blast.
 */
extern "C" void applyRadialBlastAtPoint(float *origin, int sourceObject, float blastRadius, float blastStrength, int ownerIndex) {
    void **phobLists[5];
    float pushDir[3], contactPoint[3], impulseVec[3];
    int listCount;
    register char *phob;
    register void **listNode;
    register void ***listIter;
    register void *impulseTarget = getRegisteredObject(ownerIndex);
    register int listIndex;
    float distSq, jitter, originX, originY, originZ;
    register float fullFactor;
    register float minDistSq;
    /* The original loads the down bias into a stack slot and reads it back for the
       one subtract per phob; the volatile-free local copy reproduces that. */
    struct { float value; } downBiasStorage;
    float &downBias = downBiasStorage.value;
    register float falloff;
    listCount = 5;
    gatherPhobLists(phobLists, &listCount, origin);
    fullFactor = floatOnePointZero;
    downBias = floatBlastDownBias;
    minDistSq = floatMinDistSq;
    listIter = phobLists;
    for (listIndex=0; listIndex<listCount; ) {
        listNode = (void **)**listIter;
        while (listNode) {
            /* listNode[0] is re-read after the virtual query, as the original does */
            phob = (char *)listNode[0];
            if (((PhysObject *)phob)->isBlastable()) phob = (char *)listNode[0];
            else phob = 0;
            if (phob) {
                originX = origin[0]; originY = origin[1]; originZ = origin[2];
                pushDir[0] = originX - ((Phob *)phob)->position.x;
                pushDir[1] = originY - ((Phob *)phob)->position.y;
                pushDir[2] = originZ - ((Phob *)phob)->position.z;
                distSq = PSVECDotProduct(pushDir, pushDir);
                if (distSq < blastRadius*blastRadius && distSq > minDistSq) {
                    /* the body that caused the blast takes the full push, every
                       other one a strength that falls off linearly with distance */
                    if ((unsigned int)phob == (unsigned int)sourceObject) falloff = floatOnePointZero;
                    else {
                        falloff = fullFactor;
                        falloff -= (float)mslSqrt(distSq)/blastRadius;
                    }
                    PSVECNormalize(pushDir, pushDir);
                    contactPoint[0] = ((Phob *)phob)->position.x + pushDir[0];
                    contactPoint[1] = ((Phob *)phob)->position.y + pushDir[1];
                    contactPoint[2] = ((Phob *)phob)->position.z + pushDir[2];
                    jitter = randFloatInRange(3, floatJitterMin, floatJitterMax);
                    /* spin the push by shoving the contact point along the body's
                       right axis, then along its up axis */
                    contactPoint[0] += ((Phob *)phob)->rotation[0]*jitter;
                    contactPoint[1] += ((Phob *)phob)->rotation[1]*jitter;
                    contactPoint[2] += ((Phob *)phob)->rotation[2]*jitter;
                    jitter = randFloatInRange(3, floatJitterMin, floatJitterMax);
                    contactPoint[0] += ((Phob *)phob)->rotation[6]*jitter;
                    contactPoint[1] += ((Phob *)phob)->rotation[7]*jitter;
                    contactPoint[2] += ((Phob *)phob)->rotation[8]*jitter;
                    pushDir[1] -= downBias;
                    impulseVec[0] = pushDir[0]*(-falloff * blastStrength);
                    impulseVec[1] = pushDir[1]*(-falloff * blastStrength);
                    impulseVec[2] = pushDir[2]*(-falloff * blastStrength);
                    /* 1001 is the "external impulse" that pushes a body around */
                    applyExternalImpulse(phob, 0, 0, impulseVec, contactPoint, 1001, 0, impulseTarget, floatOnePointZero);
                }
            }
            listNode = (void **)listNode[1];
        }
        listIter++;
        listIndex++;
    }
}
#pragma pop

#pragma scheduling on
/* Allocate and initialize a 0x230-byte Ball body (vtable sBallBodyVtable),
 * returning it with the primary and secondary (+0x1EC) vtable pointers set. */
/* Factory: allocates a 0x230-byte Ball body, runs the base constructor, then installs sBallBodyVtable (and its +0x54 secondary vtable at +0x1EC); returns NULL if allocation failed. */ void *createBallBody(void) {
    extern void *operatorNew(int, void *);
    extern void constructPhob(void);
    extern int lbl_8055A310;
    void *obj = operatorNew(0x230, &lbl_8055A310);
    if (obj != 0) {
        constructPhob();
        *(void **)obj = sBallBodyVtable;
        *(void **)((char *)obj + 0x1EC) = sBallBodyVtable + 0x54;
    }
    return obj;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma ppc_psq_save off
/* Set up a BallBody to follow params->targetId: place it at the target's spawn position, attach a fresh 'SPHR' sphere shape sized from the params, register three sound emitters, and flag it enabled and needing reposition. */ extern "C" void setupBallBody(void *body, void *params) {
    char *a = (char *)body;
    char *b = (char *)params;
    float v[3];
    float pos[3];
    float f31, f30, f29, f5, sq;
    char *obj;
    void *sub;
    float temp;
    initPhobBody();
    sq = *(float *)(b + 0x28) * *(float *)(b + 0x28); f30 = 0.0254f * *(float *)(b + 0x20); f31 = *(float *)(b + 0x2C); temp = 4.45f * *(float *)(b + 0x24) / 0.0254f; f5 = temp;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    *(int *)(a + 0x1F8) = *(int *)(b + 0x18);
    f29 = f5 * sq;
    getTargetSpawnPosition(pos, *(int *)(a + 0x1F8));
    *(float *)(a + 0x60) = pos[0];
    *(float *)(a + 0x64) = pos[1];
    *(float *)(a + 0x68) = pos[2];
    updateNodeTransform(body);
    *(unsigned char *)(a + 0x1FD) = *(unsigned char *)(b + 0x30);
    *(float *)(a + 0x224) = *(float *)(b + 0x34);
    *(float *)(a + 0x228) = *(float *)(b + 0x38);
    *(float *)(a + 0x22C) = *(float *)(b + 0x3C);
    obj = (char *)operatorNew(0x54, lbl_80331DB4);
    if (obj != 0) {
        float vz = v[2];
        float vy = v[1];
        float vx = v[0];
        *(void **)(obj + 0xC) = a + 0x3C;
        *(void **)(obj + 4) = body;
        *(int *)(obj + 8) = 0;
        *(int *)(obj + 0x18) = 0x53504852;
        *(float *)(obj + 0x10) = f29;
        *(float *)(obj + 0x14) = f31;
        *(int *)(obj + 0x20) = 0x64;
        *(int *)(obj + 0x1C) = 0;
        *(void **)obj = sSphrShapeVtable;
        *(float *)(obj + 0x24) = f30;
        *(float *)(obj + 0x34) = 0.0f;
        *(float *)(obj + 0x38) = 0.0f;
        *(float *)(obj + 0x3C) = 0.0f;
        *(float *)(obj + 0x40) = 0.0f;
        *(float *)(obj + 0x44) = 0.0f;
        *(float *)(obj + 0x48) = 0.0f;
        *(char *)(obj + 0x4C) = 0;
        *(float *)(obj + 0x50) = 0.0f;
        *(float *)(obj + 0x28) = vx;
        *(float *)(obj + 0x2C) = vy;
        *(float *)(obj + 0x30) = vz;
        if (body != 0) addOffsetVector(body, obj + 0x28);
    }
    ((VObj_8017D6E0 *)obj)->f40(0x3E9);
    appendMeasuredChild(body, obj);
    *(char *)(a + 0x1E8) = 1;
    *(char *)(a + 0x1E9) = 0;
    sub = body;
    *(char *)(a + 0x1FC) = 1;
    *(char *)(a + 0x1FE) = 0;
    if (body != 0) sub = a + 0x1EC;
    addEntry(sub, *(int *)(a + 0x1F8), 0);
    {
        *(float *)(a + 0x200) = *(float *)(a + 0x60);
        *(float *)(a + 0x204) = *(float *)(a + 0x64);
        *(float *)(a + 0x208) = *(float *)(a + 0x68);
        *(float *)(a + 0x20C) = *(float *)(a + 0x60);
        *(float *)(a + 0x210) = *(float *)(a + 0x64);
        *(float *)(a + 0x214) = *(float *)(a + 0x68);
    }
    *(int *)(a + 0x218) = createSound3D(lbl_80331DA4, 5, a + 0x118, a + 0x200);
    *(int *)(a + 0x21C) = createSound3D(lbl_80331D98, 8, a + 0x118, a + 0x60);
    *(int *)(a + 0x220) = createSound3D(lbl_80331D8C, 5, a + 0x118, a + 0x20C);
}
#pragma opt_propagation reset
#pragma pop
#pragma cplusplus reset
#pragma scheduling on

#pragma cplusplus on
#pragma scheduling invalid_target
/* BallBody scalar deleting destructor: restores the primary and secondary vtables, tears down the embedded base object and the three owned subobjects (each via vtable slot 2 with flag 1), runs the base destructor, and frees the body when deleteFlags > 0. */ extern "C" void *destroyBallBody(void *body, int deleteFlags) {
    /* Scalar deleting destructor: resets vtables, tears down the secondary base
       and three owned subobjects (deleting them via vtable slot 2 with flag 1),
       runs the base destructor, and optionally frees this object. */
    extern char sBallBodyVtable[];
    extern void removeEntryByValue(void *);
    extern void fn_80179EE8(void *, int);
    extern void fn_80128668(void *);
    class Base0 {
    public:
        virtual void v0() {}
        char pad[0x1E8];
    };
    class Base1 {
    public:
        virtual void v1() {}
    };
    class Derived : public Base0, public Base1 {
    };
    void *subobject;
    if (body != 0) {
        *(void **)body = sBallBodyVtable;
        *(void **)((char *)body + 0x1EC) = sBallBodyVtable + 0x54;
        removeEntryByValue((Base1 *)(Derived *)body);
        subobject = *(void **)((char *)body + 0x220);
        if (subobject != 0) {
            if (subobject != 0) ((VObj_8017D93C *)subobject)->d0(1);
        }
        subobject = *(void **)((char *)body + 0x21C);
        if (subobject != 0) {
            if (subobject != 0) ((VObj_8017D93C *)subobject)->d0(1);
        }
        subobject = *(void **)((char *)body + 0x218);
        if (subobject != 0) {
            if (subobject != 0) ((VObj_8017D93C *)subobject)->d0(1);
        }
        if (body != 0) fn_80179EE8(body, 0);
        if (deleteFlags > 0) fn_80128668(body);
    }
    return body;
}
#pragma scheduling on
#pragma cplusplus reset
/* nw4hbm::snd::MemorySoundArchive scalar-deleting destructor: runs the base
 * destructor (destroySoundObject with shouldFree=0) and, if deleteFlags > 0, frees
 * the object storage (freeSound3DPoolObject). Returns this. */
long __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_8017DA34(long this_, long deleteFlags) {
    if (this_ != 0) {
        destroySoundObject((void*)this_, 0);
        if (deleteFlags > 0) {
            freeSound3DPoolObject((void*)this_);
        }
    }
    return this_;
}

extern float sCurrentGameTime;
extern void *getSessionOwner(void);
extern float lbl_80561BE0;
extern float lbl_80561BE4;
extern double lbl_80561BE8;
extern void *operatorNew(int, void *);
extern void constructPhob(void);
extern int lbl_8055A310;
extern char sBallBodyVtable[];
extern void resetObjectFully(void);
extern void updateNodeTransform(void *);
extern void getTargetSpawnPosition(float *, int);
extern float getCurrentGameTimeSeconds(void);
extern int s_optionFlags;
extern float floatOnePointFive;
long getTriggerParamField6C(long);
long getTriggerParamField118(long);
long getTriggerParamField70(long);
typedef const float *fn_8017DEE0_ptr;
void fn_8017DEE0(void *, fn_8017DEE0_ptr, fn_8017DEE0_ptr, short, float);
/* Reset a ball body (vtable slot 0x10 of sBallBodyVtable): fully reset the object, snap it back to the spawn point of the object it follows, and clear moved/placed/needsReposition. When the game flags allow simulation (option bits 1 and 8), the follow-mode decision timer is also restarted 1.5 seconds into the future. */
void resetBallBody(BallBody *body) {
    float spawnPos[3];
    int enabled;
    resetObjectFully();
    getTargetSpawnPosition(spawnPos, body->targetId);
    body->position.x = spawnPos[0];
    body->position.y = spawnPos[1];
    body->position.z = spawnPos[2];
    updateNodeTransform(body);
    body->moved = 0;
    enabled = (s_optionFlags & 1) && (s_optionFlags & 8);
    if (enabled != 0) {
        body->followMode = 0;
        body->decideTime = floatOnePointFive + getCurrentGameTimeSeconds();
    }
    body->needsReposition = 0;
    body->placed = 0;
}

extern void applyRadialBlastAtPoint(float *, int, float, float, int);
/* On a ball-body impact, validate placement/enabled state and game flags, record the body's position and velocity in an EFX event, apply a radial blast near the body, update the attached effect objects, then detach the body for repositioning and forward the event to the base handler. */ void handleBallBodyImpact(void *body, int arg1, int arg2, int impactType, int sourceId) {
    extern int s_optionFlags;
    extern float floatOnePointZero, floatBlastRadius, floatBlastStrength;
    extern void appendObjectEventRecord(int, void *, int);
    extern void applyForceAtPointWrapper(void *, int, int, int, int);
    float savedState[6];
    float z, x, y;
    int allowed;
    int gameFlags;
    void *effect;
    void *effectAgain;
    volatile float *position;
    unsigned char *bodyBytes = (unsigned char *)body;

    /* If active, optionally update position-related state based on global flags/arg3, sync linked nodes, then always forward to applyForceAtPointWrapper. */
    if (bodyBytes[0x1FE] == 0)
        goto done;
    if (bodyBytes[0x1FD] == 0)
        goto done;
    if (impactType < 100) {
        gameFlags = s_optionFlags;
        allowed = 0;
        if (gameFlags & 1) {
            if (gameFlags & 0x90)
                allowed = 1;
        }
        if (allowed == 0)
            goto done;
    }
    if (impactType >= 1000)
        goto done;

    savedState[0] = *(float *)(bodyBytes + 0x60);
    savedState[1] = *(float *)(bodyBytes + 0x64);
    savedState[2] = *(float *)(bodyBytes + 0x68);
    savedState[3] = *(float *)(bodyBytes + 0x118);
    savedState[4] = *(float *)(bodyBytes + 0x11C);
    savedState[5] = *(float *)(bodyBytes + 0x120);
    appendObjectEventRecord(8, savedState, 0x18);
    applyRadialBlastAtPoint((float *)(bodyBytes + 0x60), sourceId,
                floatBlastRadius, floatBlastStrength, *(int *)(bodyBytes + 0x1F8));

    effect = *(void **)(bodyBytes + 0x21C);
    if (effect != 0) {
        *((unsigned char *)effect + 0x4A) = 1;
        *((unsigned char *)effect + 0x4C) = 0;
    }
    effect = *(void **)(bodyBytes + 0x220);
    if (effect != 0) {
        position = (volatile float *)(bodyBytes + 0x60);
        x = position[0];
        y = position[1];
        z = position[2];
        *(volatile float *)(bodyBytes + 0x20C) = x;
        x = floatOnePointZero;
        *(volatile float *)(bodyBytes + 0x210) = y;
        *(volatile float *)(bodyBytes + 0x214) = z;
        if (x != *(float *)((char *)effect + 8)) {
            *((unsigned char *)effect + 0x4D) = 1;
            *(float *)((char *)effect + 8) = x;
        }
        effectAgain = *(void * volatile *)(bodyBytes + 0x220);
        *((unsigned char *)effectAgain + 0x49) = 1;
        *((unsigned char *)effectAgain + 0x4B) = 0;
        *((unsigned char *)effectAgain + 0x4A) = 0;
    }
    bodyBytes[0x1FE] = 0;
    bodyBytes[0x1FC] = 1;
done:
    applyForceAtPointWrapper(body, arg1, arg2, impactType, sourceId);
}

#pragma push
#pragma processor 750
#pragma ppc_psq_save off
/* One step of the ball body (vtable slot 0x1C of sBallBodyVtable).  While the game flags keep
   the simulation off the body is kept glued to the object it follows; when it has not been
   placed yet it is dropped on a random spot beside a live target, upright and lifted off
   that target's height.  Afterwards the ground under it is looked up: with none below the
   body asks to be repositioned, and the rigid-body step runs. */
/* One simulation step of a ball body: reposition it when asked, keep it glued to its target while simulation is off, drop it beside the target when first placed, then query ground and step the rigid body. */ void stepBallBody(void *arg0) {
    BallBody *body = (BallBody *)arg0;
    struct BodyTransform { f32 rotation[9]; f32 translation[3]; } xf; /* one 12-float transform */
    f32 idlePos[3], spawnPos[3];
    WordVec3 posWords;
    f32 attn[3];
    Vec2 spot;
    unsigned targetTag;
    int mode;
    int allowed;
    int flags;
    float zero;

    extern void resetObjectFully(void);                  /* drops the body's contacts; object in r3 */
    extern void getTargetSpawnPosition(float *, int);          /* the spawn point of a target id */
    extern void updateNodeTransform(void *);                /* refreshes the body's world transform */
    extern float getCurrentGameTimeSeconds(void);                 /* the clock the body's timers run on */
    extern void *getRegisteredObject(int);                  /* scene object by id; its tag is at +0x10 */
    extern void *getDeitySlot(int);                  /* the target's vehicle by id */
    extern void sharedNoopStub(void *);                /* no-op */
    extern void fn_8017E3C4(void *, void *, short *); /* a random spot beside the target */
    extern void noopMatrixElementInit(void *);                /* no-op */
    extern void setIdentityTransform(void *);                /* identity transform, all 12 floats */
    extern void expandVec2ToVec3(void *, void *);        /* (x, const, z) from an (x, z) pair */
    extern float getBodyFloatHeight();                     /* the height the body floats at */
    extern void *field3CAddr(void);                 /* object+0x3C; r3 comes from getRegisteredObject */
    extern void GXInitLightAttnA_80144B44(float *, float, float, float); /* writes three floats */
    extern void fn_8017DEE0(void *, fn_8017DEE0_ptr, fn_8017DEE0_ptr, short, float); /* move the body to a transform */
    extern int probeGroundSurface(void *, void *);         /* the ground under a point */
    extern void fn_8017B81C(void *);                /* the rigid-body step */

    if (body->needsReposition) {
        resetObjectFully();
        getTargetSpawnPosition(spawnPos, body->targetId);
        body->position.x = spawnPos[0];
        body->position.y = spawnPos[1];
        body->position.z = spawnPos[2];
        updateNodeTransform(arg0);
        body->moved = 0;
        body->needsReposition = 0;
    }
    if (body->followMode == 0 && body->decideTime < getCurrentGameTimeSeconds()) {
        targetTag = *(unsigned *)((char *)getRegisteredObject(body->targetId) + 0x10);
        mode = 1;
        if (targetTag == FOURCC_ACAR) mode = 2;
        body->followMode = mode;
    }
    flags = s_optionFlags;
    allowed = 0;
    if ((flags & 1) && (flags & 0x88)) allowed = 1;
    if (allowed == 0) { /* not being simulated: stay on top of the target */
        getTargetSpawnPosition(idlePos, body->targetId);
        body->position.x = idlePos[0];
        body->position.y = idlePos[1];
        body->position.z = idlePos[2];
        updateNodeTransform(arg0);
        zero = lbl_80561BE0;
        body->velocity.x = zero;
        body->velocity.y = zero;
        body->velocity.z = zero;
    }
    if (!body->placed) {
        flags = s_optionFlags;
        allowed = 0;
        if ((flags & 1) && (flags & 0x80)) allowed = 1;
        if (allowed != 0) {
            void *vehicle = getDeitySlot(body->targetId);
            void *state = ((struct VT8017DCB4 *)vehicle)->f2();
            if (*(int *)((char *)state + 0x24) == 0) { /* the target is still in play */
                short groundId;
                float lift;
                float targetY;
                sharedNoopStub(&spot);
                fn_8017E3C4(arg0, &spot, &groundId);
                noopMatrixElementInit(xf.rotation);
                setIdentityTransform(xf.rotation);
                expandVec2ToVec3(xf.translation, &spot); /* upright, on that spot */
                lift = getBodyFloatHeight(arg0);
                getRegisteredObject(body->targetId);
                targetY = *(float *)((char *)field3CAddr() + 0x28); /* the target's height */
                xf.translation[1] = targetY + lift;
                GXInitLightAttnA_80144B44(attn, lbl_80561BE0, lbl_80561BE0, lbl_80561BE0);
                fn_8017DEE0(arg0, (fn_8017DEE0_ptr)xf.rotation, (fn_8017DEE0_ptr)attn, groundId, lbl_80561BE0);
            }
        }
    }
    posWords = *(const WordVec3 *)&body->position;
    if (probeGroundSurface(&body->groundId, &posWords) == 0) body->needsReposition = 1;
    fn_8017B81C(arg0);
}
#pragma pop

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling on
#pragma dont_inline on
#pragma ppc_psq_save off
void fn_8017DEE0(void *arg0, fn_8017DEE0_ptr arg1, fn_8017DEE0_ptr arg2, short arg3, float farg0)
{
    extern int s_optionFlags;
    typedef struct Mtx12 {
        float m[12];
    } Mtx12;
    float point[3];
    float tmp[3];
    Mtx12 m;
    unsigned int flags;
    int var_r3;
    int var_r3_2;
    int var_r3_3;
    void *sub;

    getCurrentGameTimeSeconds();
    *(float *)((char *)arg0 + 0x124) = 0.0f;
    *(float *)((char *)arg0 + 0x128) = 0.0f;
    *(float *)((char *)arg0 + 0x12C) = 0.0f;
    ((BallBody *)arg0)->groundId = arg3;
    ((BallBody *)arg0)->moved = 1;
    m = *(const Mtx12 *)arg1;

    if (point == ((BallBody *)arg0)->field224) {
        float vx, vy, vz;
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = m.m[3]; m11 = m.m[4]; m12 = m.m[5];
        m00 = m.m[0]; m01 = m.m[1]; m02 = m.m[2];
        m20 = m.m[6]; m21 = m.m[7]; m22 = m.m[8];
        vy = ((BallBody *)arg0)->field224[1];
        vx = ((BallBody *)arg0)->field224[0];
        vz = ((BallBody *)arg0)->field224[2];
        point[0] = (vz * m20) + ((vx * m00) + (vy * m10));
        point[1] = (vz * m21) + ((vx * m01) + (vy * m11));
        point[2] = (vz * m22) + ((vx * m02) + (vy * m12));
    } else {
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = m.m[3]; m00 = m.m[0]; m20 = m.m[6];
        point[0] = (((BallBody *)arg0)->field224[2] * m20) + ((((BallBody *)arg0)->field224[0] * m00) + (((BallBody *)arg0)->field224[1] * m10));
        m11 = m.m[4]; m01 = m.m[1]; m21 = m.m[7];
        point[1] = (((BallBody *)arg0)->field224[2] * m21) + ((((BallBody *)arg0)->field224[0] * m01) + (((BallBody *)arg0)->field224[1] * m11));
        m12 = m.m[5]; m02 = m.m[2]; m22 = m.m[8];
        point[2] = (((BallBody *)arg0)->field224[2] * m22) + ((((BallBody *)arg0)->field224[0] * m02) + (((BallBody *)arg0)->field224[1] * m12));
    }
    point[0] = point[0] + m.m[9];
    point[1] = point[1] + m.m[10];
    point[2] = point[2] + m.m[11];
    m.m[9] = point[0];
    m.m[10] = point[1];
    m.m[11] = point[2];
    *(Mtx12 *)&((BallBody *)arg0)->rotation[0] = m;
    updateNodeTransform(arg0);

    flags = s_optionFlags;
    var_r3 = ((flags & 1) && (flags & 0x80)) ? 1 : 0;
    if (var_r3 != 0) {
        ((BallBody *)arg0)->velocity.x = 0.0f;
        ((BallBody *)arg0)->velocity.y = -19.62f;
        ((BallBody *)arg0)->velocity.z = 0.0f;
    } else {
        var_r3_2 = ((s_optionFlags & 1) && (flags & 0x10)) ? 1 : 0;
        if (var_r3_2 != 0) {
            float scale;
            float ax, ay, az;
            float zx, zy, zz;
            float yx, yy, yz;
            zx = m.m[6] * 0.707f;
            zy = m.m[7] * 0.707f;
            zz = m.m[8] * 0.707f;
            yx = m.m[3] * 0.4949f;
            yy = m.m[4] * 0.4949f;
            yz = m.m[5] * 0.4949f;
            tmp[0] = zx + yx;
            tmp[1] = zy + yy;
            tmp[2] = zz + yz;
            scale = (320.0f / 9.0f) * farg0;
            ((BallBody *)arg0)->velocity.x = tmp[0] * scale;
            ((BallBody *)arg0)->velocity.y = tmp[1] * scale;
            ((BallBody *)arg0)->velocity.z = tmp[2] * scale;
            ax = ((BallBody *)arg0)->velocity.x + arg2[0];
            ay = ((BallBody *)arg0)->velocity.y + arg2[1];
            az = ((BallBody *)arg0)->velocity.z + arg2[2];
            ((BallBody *)arg0)->velocity.x = ax;
            ((BallBody *)arg0)->velocity.y = ay;
            ((BallBody *)arg0)->velocity.z = az;
        } else {
            float scale = 40.0f * farg0;
            float ax = arg2[0] + (((BallBody *)arg0)->rotation[6] * scale);
            float ay = arg2[1] + (((BallBody *)arg0)->rotation[7] * scale);
            float az = arg2[2] + (((BallBody *)arg0)->rotation[8] * scale);
            ((BallBody *)arg0)->velocity.x = ax;
            ((BallBody *)arg0)->velocity.y = ay;
            ((BallBody *)arg0)->velocity.z = az;
            var_r3_3 = ((s_optionFlags & 1) && (s_optionFlags & 8)) ? 1 : 0;
            if (var_r3_3 != 0) {
                ((BallBody *)arg0)->followMode = 0;
                ((BallBody *)arg0)->decideTime = 1.5f + getCurrentGameTimeSeconds();
            }
        }
    }

    sub = (void *)((BallBody *)arg0)->sound0;
    ((BallBody *)arg0)->placed = 1;
    ((BallBody *)arg0)->needsReposition = 0;
    if (sub != 0) {
        ((BallBody *)arg0)->spawnPosA.x = point[0];
        ((BallBody *)arg0)->spawnPosA.y = point[1];
        ((BallBody *)arg0)->spawnPosA.z = point[2];
        if (1.0f != *(float *)((char *)sub + 8)) {
            *((unsigned char *)sub + 0x4D) = 1;
            *(float *)((char *)sub + 8) = 1.0f;
        }
        sub = (void *)((BallBody *)arg0)->sound0;
        *((unsigned char *)sub + 0x49) = 1;
        *((unsigned char *)sub + 0x4B) = 0;
        *((unsigned char *)sub + 0x4A) = 0;
    }
    sub = (void *)((BallBody *)arg0)->sound1;
    if (sub != 0) {
        if (1.0f != *(float *)((char *)sub + 8)) {
            *((unsigned char *)sub + 0x4D) = 1;
            *(float *)((char *)sub + 8) = 1.0f;
        }
        sub = (void *)((BallBody *)arg0)->sound1;
        *((unsigned char *)sub + 0x4A) = 0;
        *((unsigned char *)sub + 0x4B) = 1;
        *((unsigned char *)sub + 0x49) = 1;
    }
}
#pragma ppc_psq_save reset
#pragma dont_inline reset
#pragma scheduling on
#pragma pop
/* Fixed 60.0f height a body floats above its target; added to the target's height in stepBallBody. */
float getBodyFloatHeight(void) { extern float sBodyFloatHeight; return sBodyFloatHeight; }

/* Initialize a 3x4 transform matrix (12 floats) to the identity: 1.0f on the
 * diagonal, 0.0f everywhere else (lbl_80561BE0=0.0f, floatOnePointZero=1.0f). */
/* Initialize a 3x4 transform (12 floats) to the identity: 1.0f on the diagonal, 0.0f everywhere else (lbl_80561BE0=0.0f, floatOnePointZero=1.0f). */ void setIdentityTransform(void *mtx) {
    extern float lbl_80561BE0;
    extern float floatOnePointZero;
    float zero = lbl_80561BE0, one = floatOnePointZero;
    float *m = (float *)mtx;
    m[1] = zero; m[0] = one; m[2] = zero; m[3] = zero;
    m[4] = one; m[5] = zero; m[6] = zero; m[7] = zero;
    m[8] = one; m[9] = zero; m[10] = zero; m[11] = zero;
}

#pragma processor 750
#pragma paired_single off
void fn_8017E3C4(void *arg0, void *arg1, short *arg2)
{
  extern void *__AXFXGetLfoSinTable_801769CC();
  extern void *getDeitySlot(int);
  extern int probeGroundSurface(void *, void *);
  extern void invalidateIndex(void *);
  extern double mslSqrt(float);
  extern float lbl_80561C30;
  extern float lbl_80561C34;
  extern float lbl_80561C38;
  extern float lbl_80561C3C;
  extern float lbl_80561C40;
  float sp3C[3];
  struct KeyCtx
  {
    float *q;
    float t;
    int unk;
  } kc;
  float query[3];
  float jr[3];
  float bd[2];
  float bd2[2];
  float a;
  float e;
  float jitter;
  float amp10;
  double r1;
  void *veh;
  void **ftbl;
  char *p;
  float t;
  float *out = (float *) arg1;
  if ((*((int *) (((char *) __AXFXGetLfoSinTable_801769CC()) + 4))) & 0x10000)
  {
    float *q = (float *) getRegisteredObject(*((int *) (((char *) arg0) + 0x1F8)));
    sp3C[0] = q[24] + (q[70] * lbl_80561C30);
    sp3C[1] = q[25] + (q[71] * lbl_80561C30);
    sp3C[2] = q[26] + (q[72] * lbl_80561C30);
    amp10 = lbl_80561C34;
    {
      float j2 = randFloatInRange(4, -amp10, amp10);
      float j0 = randFloatInRange(4, -amp10, amp10);
      double r3 = j0;
      double r1 = j2;
      jr[0] = j0;
      jr[1] = lbl_80561BE0;
      jr[2] = j2;
      sp3C[0] = (float) r3 + sp3C[0];
      sp3C[1] += jr[1];
      sp3C[2] = (float) r1 + sp3C[2];
    }
    out[0] = sp3C[0];
    out[1] = sp3C[2];
    invalidateIndex(arg2);
    return;
  }
  veh = getDeitySlot(*((int *) (((char *) arg0) + 0x1F8)));
  p = (char *) ((struct VT8017DCB4 *) veh)->f4();
  t = randFloatInRange(4, lbl_80561C38, lbl_80561C3C);
  kc.q = *((float **) (p + 4));
  kc.t = *((float *) (p + 8));
  kc.unk = *((int *) (p + 0xc));
  {
    struct KeyCtx *pkc = &kc;
    while (t > kc.q[6])
    {
      t -= pkc->q[6];
      pkc->q = *((float **) (((char *) pkc->q) + 0x14));
    }
  }

  a = kc.q[10] + (((*((float **) (((char *) kc.q) + 0x14)))[10] - kc.q[10]) * kc.t);
  jitter = randFloatInRange(4, (-a) * lbl_80561C40, a * lbl_80561C40);
  ((float *) arg1)[0] = kc.q[0] + (kc.t * ((*((float **) (((char *) kc.q) + 0x14)))[0] - kc.q[0]));
  ((float *) arg1)[1] = kc.q[1] + (kc.t * ((*((float **) (((char *) kc.q) + 0x14)))[1] - kc.q[1]));
  bd[0] = kc.q[2] + (kc.t * ((*((float **) (((char *) kc.q) + 0x14)))[2] - kc.q[2]));
  bd[1] = kc.q[3] + (kc.t * ((*((float **) (((char *) kc.q) + 0x14)))[3] - ((0, kc.q[3]))));
  e = floatOnePointZero / ((float) mslSqrt((bd[0] * bd[0]) + (bd[1] * bd[1])));
  {
    float z = (0, bd[0]);
    bd[0] = bd[1] * e;
    bd[1] = -(z * e);
  }
  {
    float zq = lbl_80561BE0;
    ((float *) arg1)[0] += bd[0] * jitter;
    ((float *) arg1)[1] += bd[1] * jitter;
    query[0] = ((float *) arg1)[0];
    query[1] = zq;
    query[2] = out[1];
  }
  invalidateIndex(arg2);
  if (probeGroundSurface(arg2, query) == 0)
  {
    float z0 = lbl_80561BE0;
    out[0] = kc.q[0] + (kc.t * ((*((float **) (((char *) kc.q) + 0x14)))[0] - kc.q[0]));
    out[1] = kc.q[1] + (kc.t * ((*((float **) (((char *) kc.q) + 0x14)))[1] - kc.q[1]));
    bd2[0] = kc.q[2] + (kc.t * ((*((float **) (((char *) kc.q) + 0x14)))[2] - kc.q[2]));
    bd2[1] = kc.q[3] + (kc.t * ((*((float **) (((char *) kc.q) + 0x14)))[3] - kc.q[3]));
    e = floatOnePointZero / ((float) mslSqrt((bd2[0] * bd2[0]) + (bd2[1] * bd2[1])));
    {
      float z2 = bd2[0];
      bd2[0] = bd2[1] * e;
      bd2[1] = -(z2 * e);
    }
    {
      float z0b = lbl_80561BE0;
      out[0] += bd2[0] * z0b;
      out[1] += bd2[1] * z0b;
    }
    invalidateIndex(arg2);
  }
}
void fn_8017E764(void *arg0, int arg1)
{
  extern float animLerpFraction;
  extern float floatOnePointZero;
  unsigned char *src = (unsigned char *) arg0;
  unsigned char *dst = ((unsigned char *) arg1) + (*((unsigned int *) (src + 8)));
  float delta = animLerpFraction - ((0, floatOnePointZero));
  if (((float) __fabs((0, (double) delta))) <= s_floatEpsilon)
  {
    struct Rot { float m[9]; };
    struct Pos { float p[3]; };
    *(struct Rot *)dst = *(struct Rot *)(src + 0x70);
    *(struct Pos *)(dst + 0x24) = *(struct Pos *)(src + 0x94);
  }
  else
  {
    float tmp[12];
    float *a = (float *) (src + 0x70);
    float *b = (float *) (src + 0xA0);
    int i;
    for (i = 0; i < 2; i++)
    {
      float a0 = a[0];
      float b0 = b[0];
      float a1 = a[1];
      float b1 = b[1];
      float a2 = a[2];
      float b2 = b[2];
      float a3 = a[3];
      float b3 = b[3];
      float a4 = a[4];
      float b4 = b[4];
      float a5 = a[5];
      float b5 = b[5];
      tmp[(i * 6) + (0 & 0xFFFFFFFFu)] = (0, b0 + (animLerpFraction * (a0 - b0)));
      tmp[(i * 6) + 1] = b1 + (animLerpFraction * (a1 - b1));
      tmp[(i * 6) + 2] = b2 + (animLerpFraction * (a2 - b2));
      tmp[(i * 6) + 3] = b3 + (animLerpFraction * (a3 - b3));
      tmp[(i * 6) + 4] = b4 + (animLerpFraction * (a4 - b4));
      tmp[(i * 6) + 5] = b5 + (animLerpFraction * (a5 - b5));
      a += 6;
      b += 6;
    }

    *((unsigned int *) (dst + 0x00)) = *((unsigned int *) (&tmp[0]));
    *((unsigned int *) (dst + 0x04)) = *((unsigned int *) (&tmp[1]));
    *((unsigned int *) (dst + 0x08)) = *((unsigned int *) (&tmp[2]));
    *((unsigned int *) (dst + 0x0C)) = *((unsigned int *) (&tmp[3]));
    *((unsigned int *) (dst + 0x10)) = *((unsigned int *) (&tmp[4]));
    *((unsigned int *) (dst + 0x14)) = *((unsigned int *) (&tmp[5]));
    *((unsigned int *) (dst + 0x18)) = *((unsigned int *) (&tmp[6]));
    *((unsigned int *) (dst + 0x1C)) = *((unsigned int *) (&tmp[7]));
    *((unsigned int *) (dst + 0x20)) = *((unsigned int *) (&tmp[8]));
    *((unsigned int *) (dst + 0x24)) = *((unsigned int *) (&tmp[9]));
    *((unsigned int *) (dst + 0x28)) = *((unsigned int *) (&tmp[10]));
    *((unsigned int *) (dst + 0x2C)) = *((unsigned int *) (&tmp[11]));
  }
  *((short *) (dst + 0x30)) = *((short *) (src + 0x6C));
  *((unsigned char *) ((((unsigned char *) arg1) + (*((unsigned int *) (src + 8)))) + 0x32)) = src[0x1FE];
}
#pragma small_data on
/* BallBody vtable method: if the ball is placed (field +0x1FE), report its horizontal x/z position and velocity as 2D vectors, keeping the vertical component out; returns 1 when reported, 0 when the ball is not in play. */ int getBallHorizontalMotion(void *body, void *outXZPosition, void *outXZVelocity) {
    /* If the ball is placed, return its horizontal (x,z) position and velocity. */
    if (((BallBody *)body)->placed) {
        ((Vec2 *)outXZPosition)->x = ((BallBody *)body)->position.x;
        ((Vec2 *)outXZPosition)->y = ((BallBody *)body)->position.z;
        ((Vec2 *)outXZVelocity)->x = ((BallBody *)body)->velocity.x;
        ((Vec2 *)outXZVelocity)->y = ((BallBody *)body)->velocity.z;
        return 1;
    }
    return 0;
}

extern char lbl_80331DC0[]; /* "Exploded" */
extern int lbl_8055A318;   /* "UNK" */
extern int lbl_8055A320;   /* "Press  " */
extern int lbl_8055A328;   /* "Arming" */
/* Report the ball's status label and prompt flag from its state field at +0x1F0:
   0 = "Arming", 1 = no label, 2 = "Press  " with the flag set, 3 = "Exploded", else "UNK". */
void getBallStatusText(void *object, int **outText, signed char *outFlag) {
    int state = ((BallBody *)object)->followMode;
    switch (state) {
    case 0:
        *outText = &lbl_8055A328; /* "Arming" */
        *outFlag = 0;
        return;
    case 3:
        *outText = (int *)lbl_80331DC0; /* "Exploded" */
        *outFlag = 0;
        return;
    case 1:
        *outText = 0;
        *outFlag = 0;
        return;
    case 2:
        *outText = &lbl_8055A320; /* "Press  " */
        *outFlag = 1;
        return;
    default:
        *outText = &lbl_8055A318; /* "UNK" */
        *outFlag = 0;
        return;
    }
}

extern float floatOnePointZero;
#pragma dont_inline on
#pragma scheduling invalid_target
// Updates this object's sound/trigger state based on the current state and input flag.
/* Advance the object's trigger state machine at +0x1F0: state 1 disarms when triggerFlag clears; state 2 spawns the launch effect/sound when triggerFlag is set, then resets to state 0 with a 1.5 s timer at +0x1F4 when the option flags allow. */ void updateTriggerState(void *obj, long param, unsigned char *triggerFlag) {
    long shortData;
    short soundId;
    long flags;
    long isEnabled;
    long state = *(long *)((char *)obj + 0x1F0);
    switch (state) {
    case 1:
        if (*triggerFlag == 0) *(long *)((char *)obj + 0x1F0) = 2;
        break;
    case 2:
        if (*triggerFlag != 0) {
            soundId = *(short *)getTriggerParamField6C(param);
            shortData = getTriggerParamField118(param);
            fn_8017DEE0(obj, (fn_8017DEE0_ptr)getTriggerParamField70(param), (fn_8017DEE0_ptr)shortData, soundId, floatOnePointZero);
            flags = s_optionFlags;
            isEnabled = 0;
            if ((flags & 1) && (flags & 8)) isEnabled = 1;
            if (isEnabled != 0) {
                *(long *)((char *)obj + 0x1F0) = 0;
                *(float *)((char *)obj + 0x1F4) = floatOnePointFive + getCurrentGameTimeSeconds();
            }
        }
        break;
    }
}
#pragma scheduling on
#pragma dont_inline reset

/* Return the address of the embedded field at offset 0x6C of base. */
/* Return the address of the sound-id field at +0x6C of the trigger param block. */ long getTriggerParamField6C(long paramBase) { return paramBase + 0x6C; }

/* Return the address of the embedded transform data at offset 0x118 of a trigger param block.
 * Companion accessors return the fields at +0x6C (getTriggerParamField6C) and +0x70
 * (getTriggerParamField70); updateTriggerState passes all three to fn_8017DEE0. */
long getTriggerParamField118(long base) { return base + 0x118; }

/* Return the address of the embedded field at offset 0x70 of base. */
/* Return the address of the effect field at +0x70 of the trigger param block. */ long getTriggerParamField70(long paramBase) { return paramBase + 0x70; }
