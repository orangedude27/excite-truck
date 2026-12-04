#include <types.h>
#include <revolution/MTX/mtxtypes.h> /* Vec, Vec2 */

#pragma cplusplus on
struct VObj_8017D93C { virtual void d0(int); };
#pragma cplusplus reset

#pragma small_data off
__declspec(section ".data") extern float lbl_80558DC4;
#pragma small_data on

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma small_data off
extern char lbl_80331D18[];
#pragma small_data on
extern void *operatorNew(int, void *);
extern void fn_8017B0F8(void);
extern void fn_8017A580(void *);
extern void fn_8019EECC(void *, void *);
extern void fn_80179F94(void *, void *);
extern void fn_801D0C58(void *, int, int);
extern int fn_802077A4(void *, int, void *, void *);
extern float lbl_80561BE0;
extern float lbl_80561C04;
extern float lbl_80561C08;
extern char lbl_80331DB4[];
extern char lbl_80333B48[];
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
   lbl_80331D18; fn_8017B81C steps the simulation and fn_8017DEE0 moves the body to a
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
    /* 0x1F4 */ f32 decideTime; /* when followMode gets decided, against fn_8017D378() */
    /* 0x1F8 */ s32 targetId;   /* the scene object this body follows */
    /* 0x1FC */ u8 needsReposition;
    /* 0x1FD */ u8 enabled;
    /* 0x1FE */ u8 placed;
} BallBody;

/* A Vec handed to the ground query fn_801E9E30 as the three words it reads. */
typedef struct WordVec3 { s32 x, y, z; } WordVec3;
void fn_802066C8(void*, unsigned int);
void fn_80206C70(void*);
#pragma push
#pragma dont_inline on
/* Returns the shared game clock (seconds since start), used as the time base
   for the AI-truck bodies' timers and decision deadlines. */
float fn_8017D378(void) {
    extern float sCurrentGameTime; /* current game time */
    return sCurrentGameTime;
}

#pragma scheduling invalid_target
void fn_8017D380(float *arg0, int arg1) {
    extern void *fn_80178C9C();
    extern float lbl_80561BE0;
    extern float lbl_80561BE4;
    extern double lbl_80561BE8;
    void *root = fn_80178C9C();
    void *sub = *(void **)((char *)root + 0x2C);
    int scaled = arg1 * 2;
    volatile float *values = *(volatile float **)((char *)sub + 0x1C);
    float temp;

    temp = (float)scaled + lbl_80561BE4;
    arg0[0] = values[0];
    arg0[1] = lbl_80561BE0;
    arg0[1] = temp;
    arg0[2] = values[1];
}

extern void *getRegisteredObject(int);
extern void gatherPhobLists(void *, int *, float *);
extern float PSVECDotProduct(float *, float *);
extern void PSVECNormalize(float *, float *);
extern double fn_8002F234(float);
extern float randFloatInRange(int, float, float);
extern void fn_8017B5D4(void *, int, int, float *, float *, int, int, void *, float);
extern float lbl_80561BF0, lbl_80561BF4, lbl_80561BF8, lbl_80561BFC, lbl_80561C00;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void fn_8017D404(float *pos, int target, float radius, float strength, int arg2) {
    struct V { virtual int a0(); virtual int a1(); virtual int a2(); virtual int a3(); virtual int a4(); virtual int a5(); virtual int a6(); virtual int a7(); virtual int a8(); virtual int a9(); virtual int a10(); virtual int a11(); virtual int a12(); virtual int a13(); virtual int test(); };
    void **lists[5];
    float diff[3], contact[3], impulse[3];
    int count;
    register char *obj;
    register void **node;
    register void ***iter;
    register void *result = getRegisteredObject(arg2);
    register int i;
    float dist, rand, px, py, pz;
    register float zero;
    register float one;
    struct { float value; } offsetStorage;
    float &offset = offsetStorage.value;
    register float factor;
    count = 5;
    gatherPhobLists(lists, &count, pos);
    one = lbl_80561BF4;
    offset = lbl_80561C00;
    zero = lbl_80561BF0;
    iter = lists;
    for (i=0; i<count; ) {
        node = (void **)**iter;
        while (node) {
            obj = (char *)node[0];
            if (((V *)obj)->test()) obj = (char *)node[0];
            else obj = 0;
            if (obj) {
                px = pos[0]; py = pos[1]; pz = pos[2];
                diff[0] = px - *(float *)(obj+0x60);
                diff[1] = py - *(float *)(obj+0x64);
                diff[2] = pz - *(float *)(obj+0x68);
                dist = PSVECDotProduct(diff, diff);
                if (dist < radius*radius && dist > zero) {
                    if ((unsigned int)obj == (unsigned int)target) factor = lbl_80561BF4;
                    else factor = one - (float)fn_8002F234(dist)/radius;
                    PSVECNormalize(diff, diff);
                    contact[0] = *(float *)(obj+0x60) + diff[0];
                    contact[1] = *(float *)(obj+0x64) + diff[1];
                    contact[2] = *(float *)(obj+0x68) + diff[2];
                    rand = randFloatInRange(3, lbl_80561BF8, lbl_80561BFC);
                    contact[0] += *(float *)(obj+0x3c)*rand;
                    contact[1] += *(float *)(obj+0x40)*rand;
                    contact[2] += *(float *)(obj+0x44)*rand;
                    rand = randFloatInRange(3, lbl_80561BF8, lbl_80561BFC);
                    contact[0] += *(float *)(obj+0x54)*rand;
                    contact[1] += *(float *)(obj+0x58)*rand;
                    contact[2] += *(float *)(obj+0x5c)*rand;
                    diff[1] -= offset;
                    impulse[0] = diff[0]*(-factor * strength);
                    impulse[1] = diff[1]*(-factor * strength);
                    impulse[2] = diff[2]*(-factor * strength);
                    fn_8017B5D4(obj, 0, 0, impulse, contact, 1001, 0, result, lbl_80561BF4);
                }
            }
            node = (void **)node[1];
        }
        iter++;
        i++;
    }
}
#pragma pop

#pragma scheduling on
/* Allocate and initialize a 0x230-byte Ball body (vtable lbl_80331D18),
 * returning it with the primary and secondary (+0x1EC) vtable pointers set. */
void *fn_8017D688(void) {
    extern void *operatorNew(int, void *);
    extern void fn_8017B0B0(void);
    extern int lbl_8055A310;
    void *obj = operatorNew(0x230, &lbl_8055A310);
    if (obj != 0) {
        fn_8017B0B0();
        *(void **)obj = lbl_80331D18;
        *(void **)((char *)obj + 0x1EC) = lbl_80331D18 + 0x54;
    }
    return obj;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
#pragma ppc_psq_save off
#pragma opt_propagation off
extern "C" void fn_8017D6E0(void *arg0, void *arg1) {
    char *a = (char *)arg0;
    char *b = (char *)arg1;
    float v[3];
    float pos[3];
    float f31, f30, f29, f5, sq;
    char *obj;
    void *sub;
    fn_8017B0F8();
    f5 = 4.45f * *(float *)(b + 0x24) / 0.0254f;
    f31 = *(float *)(b + 0x2C);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    sq = *(float *)(b + 0x28) * *(float *)(b + 0x28);
    f30 = 0.0254f * *(float *)(b + 0x20);
    *(int *)(a + 0x1F8) = *(int *)(b + 0x18);
    f29 = f5 * sq;
    fn_8017D380(pos, *(int *)(a + 0x1F8));
    *(float *)(a + 0x60) = pos[0];
    *(float *)(a + 0x64) = pos[1];
    *(float *)(a + 0x68) = pos[2];
    fn_8017A580(arg0);
    *(unsigned char *)(a + 0x1FD) = *(unsigned char *)(b + 0x30);
    *(float *)(a + 0x224) = *(float *)(b + 0x34);
    *(float *)(a + 0x228) = *(float *)(b + 0x38);
    *(float *)(a + 0x22C) = *(float *)(b + 0x3C);
    obj = (char *)operatorNew(0x54, lbl_80331DB4);
    if (obj != 0) {
        f32 zero = 0.0f;
        *(void **)(obj + 0xC) = a + 0x3C;
        *(void **)(obj + 4) = arg0;
        *(int *)(obj + 8) = 0;
        *(int *)(obj + 0x18) = 0x53504852;
        *(float *)(obj + 0x10) = f29;
        *(float *)(obj + 0x14) = f31;
        *(int *)(obj + 0x20) = 0x64;
        *(int *)(obj + 0x1C) = 0;
        *(void **)obj = lbl_80333B48;
        *(float *)(obj + 0x24) = f30;
        *(float *)(obj + 0x34) = zero;
        *(float *)(obj + 0x38) = zero;
        *(float *)(obj + 0x3C) = zero;
        *(float *)(obj + 0x40) = zero;
        *(float *)(obj + 0x44) = zero;
        *(float *)(obj + 0x48) = zero;
        *(char *)(obj + 0x4C) = 0;
        *(float *)(obj + 0x28) = v[0];
        *(float *)(obj + 0x50) = zero;
        *(float *)(obj + 0x2C) = v[1];
        *(float *)(obj + 0x30) = v[2];
        if (arg0 != 0) fn_8019EECC(arg0, obj + 0x28);
    }
    ((VObj_8017D6E0 *)obj)->f40(0x3E9);
    fn_80179F94(arg0, obj);
    *(char *)(a + 0x1E8) = 1;
    *(char *)(a + 0x1E9) = 0;
    sub = arg0;
    *(char *)(a + 0x1FC) = 1;
    *(char *)(a + 0x1FE) = 0;
    if (arg0 != 0) sub = a + 0x1EC;
    fn_801D0C58(sub, *(int *)(a + 0x1F8), 0);
    {
        float x = *(float *)(a + 0x60);
        float y = *(float *)(a + 0x64);
        float z = *(float *)(a + 0x68);
        *(float *)(a + 0x200) = x;
        *(float *)(a + 0x204) = y;
        *(float *)(a + 0x208) = z;
        *(float *)(a + 0x20C) = x;
        *(float *)(a + 0x210) = y;
        *(float *)(a + 0x214) = z;
    }
    *(int *)(a + 0x218) = fn_802077A4(lbl_80331DA4, 5, a + 0x118, a + 0x200);
    *(int *)(a + 0x21C) = fn_802077A4(lbl_80331D98, 8, a + 0x118, a + 0x60);
    *(int *)(a + 0x220) = fn_802077A4(lbl_80331D8C, 5, a + 0x118, a + 0x20C);
}
#pragma opt_propagation reset
#pragma pop
#pragma cplusplus reset
#pragma scheduling on

#pragma cplusplus on
#pragma scheduling invalid_target
extern "C" void *fn_8017D93C(void *obj, int deleteFlag) {
    /* Scalar deleting destructor: resets vtables, tears down the secondary base
       and three owned subobjects (deleting them via vtable slot 2 with flag 1),
       runs the base destructor, and optionally frees this object. */
    extern char lbl_80331D18[];
    extern void fn_801D0C84(void *);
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
    void *child;
    if (obj != 0) {
        *(void **)obj = lbl_80331D18;
        *(void **)((char *)obj + 0x1EC) = lbl_80331D18 + 0x54;
        fn_801D0C84((Base1 *)(Derived *)obj);
        child = *(void **)((char *)obj + 0x220);
        if (child != 0) {
            if (child != 0) ((VObj_8017D93C *)child)->d0(1);
        }
        child = *(void **)((char *)obj + 0x21C);
        if (child != 0) {
            if (child != 0) ((VObj_8017D93C *)child)->d0(1);
        }
        child = *(void **)((char *)obj + 0x218);
        if (child != 0) {
            if (child != 0) ((VObj_8017D93C *)child)->d0(1);
        }
        if (obj != 0) fn_80179EE8(obj, 0);
        if (deleteFlag > 0) fn_80128668(obj);
    }
    return obj;
}
#pragma scheduling on
#pragma cplusplus reset
/* nw4hbm::snd::MemorySoundArchive scalar-deleting destructor: runs the base
 * destructor (fn_802066C8 with shouldFree=0) and, if deleteFlags > 0, frees
 * the object storage (fn_80206C70). Returns this. */
long __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_8017DA34(long this_, long deleteFlags) {
    if (this_ != 0) {
        fn_802066C8((void*)this_, 0);
        if (deleteFlags > 0) {
            fn_80206C70((void*)this_);
        }
    }
    return this_;
}

extern float sCurrentGameTime;
extern void *fn_80178C9C(void);
extern float lbl_80561BE0;
extern float lbl_80561BE4;
extern double lbl_80561BE8;
extern void *operatorNew(int, void *);
extern void fn_8017B0B0(void);
extern int lbl_8055A310;
extern char lbl_80331D18[];
extern void fn_8017B164(void);
extern void fn_8017A580(void *);
extern void fn_8017D380(float *, int);
extern float fn_8017D378(void);
extern int lbl_8055D430;
extern float lbl_80561C0C;
long fn_8017EAF4(long);
long fn_8017EAFC(long);
long fn_8017EB04(long);
void fn_8017DEE0(void *, long, long, short, float);
void fn_8017DA8C(void *body) {
    /* Reset the ball body to its target's spawn position and clear movement/placement state. */
    float spawnPos[3];
    int enabled;
    fn_8017B164();
    fn_8017D380(spawnPos, *(int *)((char *)body + 0x1F8));
    *(float *)((char *)body + 0x60) = spawnPos[0];
    *(float *)((char *)body + 0x64) = spawnPos[1];
    *(float *)((char *)body + 0x68) = spawnPos[2];
    fn_8017A580(body);
    *((char *)body + 0x1E9) = 0;
    enabled = (lbl_8055D430 & 1) && (lbl_8055D430 & 8);
    if (enabled != 0) {
        *(int *)((char *)body + 0x1F0) = 0;
        *(float *)((char *)body + 0x1F4) = lbl_80561C0C + fn_8017D378();
    }
    *((char *)body + 0x1FC) = 0;
    *((char *)body + 0x1FE) = 0;
}

extern void fn_8017D404(float *, int, float, float, int);
/* On a ball-body impact, validate placement/enabled state and game flags, record the body's position and velocity in an EFX event, apply a radial blast near the body, update the attached effect objects, then detach the body for repositioning and forward the event to the base handler. */ void handleBallBodyImpact(void *body, int arg1, int arg2, int impactType, int sourceId) {
    extern int lbl_8055D430;
    extern float lbl_80561BF4, lbl_80561C10, lbl_80561C14;
    extern void fn_801796EC(int, void *, int);
    extern void fn_8017D2C8(void *, int, int, int, int);
    float savedState[6];
    float z, x, y;
    int allowed;
    int gameFlags;
    void *effect;
    void *effectAgain;
    volatile float *position;
    unsigned char *bodyBytes = (unsigned char *)body;

    /* If active, optionally update position-related state based on global flags/arg3, sync linked nodes, then always forward to fn_8017D2C8. */
    if (bodyBytes[0x1FE] == 0)
        goto done;
    if (bodyBytes[0x1FD] == 0)
        goto done;
    if (impactType < 100) {
        gameFlags = lbl_8055D430;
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
    fn_801796EC(8, savedState, 0x18);
    fn_8017D404((float *)(bodyBytes + 0x60), sourceId,
                lbl_80561C10, lbl_80561C14, *(int *)(bodyBytes + 0x1F8));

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
        x = lbl_80561BF4;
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
    fn_8017D2C8(body, arg1, arg2, impactType, sourceId);
}

#pragma push
#pragma processor 750
#pragma ppc_psq_save off
/* One step of the ball body (vtable slot 0x1C of lbl_80331D18).  While the game flags keep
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

    extern void fn_8017B164(void);                  /* drops the body's contacts; object in r3 */
    extern void fn_8017D380(float *, int);          /* the spawn point of a target id */
    extern void fn_8017A580(void *);                /* refreshes the body's world transform */
    extern float fn_8017D378(void);                 /* the clock the body's timers run on */
    extern void *getRegisteredObject(int);                  /* scene object by id; its tag is at +0x10 */
    extern void *getDeitySlot(int);                  /* the target's vehicle by id */
    extern void fn_801602B0(void *);                /* no-op */
    extern void fn_8017E3C4(void *, void *, short *); /* a random spot beside the target */
    extern void fn_80144DC8(void *);                /* no-op */
    extern void fn_8017E388(void *);                /* identity transform, all 12 floats */
    extern void fn_80160230(void *, void *);        /* (x, const, z) from an (x, z) pair */
    extern float fn_8017E380();                     /* the height the body floats at */
    extern void *fn_801602B4(void);                 /* object+0x3C; r3 comes from getRegisteredObject */
    extern void GXInitLightAttnA_80144B44(float *, float, float, float); /* writes three floats */
    extern void fn_8017DEE0(void *, long, long, short, float); /* move the body to a transform */
    extern int fn_801E9E30(void *, void *);         /* the ground under a point */
    extern void fn_8017B81C(void *);                /* the rigid-body step */

    if (body->needsReposition) {
        fn_8017B164();
        fn_8017D380(spawnPos, body->targetId);
        body->position.x = spawnPos[0];
        body->position.y = spawnPos[1];
        body->position.z = spawnPos[2];
        fn_8017A580(arg0);
        body->moved = 0;
        body->needsReposition = 0;
    }
    if (body->followMode == 0 && body->decideTime < fn_8017D378()) {
        targetTag = *(unsigned *)((char *)getRegisteredObject(body->targetId) + 0x10);
        mode = 1;
        if (targetTag == FOURCC_ACAR) mode = 2;
        body->followMode = mode;
    }
    flags = lbl_8055D430;
    allowed = 0;
    if ((flags & 1) && (flags & 0x88)) allowed = 1;
    if (allowed == 0) { /* not being simulated: stay on top of the target */
        fn_8017D380(idlePos, body->targetId);
        body->position.x = idlePos[0];
        body->position.y = idlePos[1];
        body->position.z = idlePos[2];
        fn_8017A580(arg0);
        zero = lbl_80561BE0;
        body->velocity.x = zero;
        body->velocity.y = zero;
        body->velocity.z = zero;
    }
    if (!body->placed) {
        flags = lbl_8055D430;
        allowed = 0;
        if ((flags & 1) && (flags & 0x80)) allowed = 1;
        if (allowed != 0) {
            void *vehicle = getDeitySlot(body->targetId);
            void *state = ((struct VT8017DCB4 *)vehicle)->f2();
            if (*(int *)((char *)state + 0x24) == 0) { /* the target is still in play */
                short groundId;
                float lift;
                float targetY;
                fn_801602B0(&spot);
                fn_8017E3C4(arg0, &spot, &groundId);
                fn_80144DC8(xf.rotation);
                fn_8017E388(xf.rotation);
                fn_80160230(xf.translation, &spot); /* upright, on that spot */
                lift = fn_8017E380(arg0);
                getRegisteredObject(body->targetId);
                targetY = *(float *)((char *)fn_801602B4() + 0x28); /* the target's height */
                xf.translation[1] = targetY + lift;
                GXInitLightAttnA_80144B44(attn, lbl_80561BE0, lbl_80561BE0, lbl_80561BE0);
                fn_8017DEE0(arg0, (long)xf.rotation, (long)attn, groundId, lbl_80561BE0);
            }
        }
    }
    posWords = *(const WordVec3 *)&body->position;
    if (fn_801E9E30(&body->groundId, &posWords) == 0) body->needsReposition = 1;
    fn_8017B81C(arg0);
}
#pragma pop

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling on
#pragma dont_inline on
#pragma ppc_psq_save off
void fn_8017DEE0(void *arg0, long arg1, long arg2, short arg3, float farg0)
{
  extern int lbl_8055D430;
  float point[3];
  float tmp[3];
  float m[12];
  float vx;
  float vy;
  float vz;
  float *src = (float *) (((char *) arg0) + 0x224);
  int flags;
  int var_r3;
  int var_r3_2;
  int var_r3_3;
  void *sub;
  fn_8017D378();
  *((float *) (((char *) arg0) + 0x124)) = 0.0f;
  *((float *) (((char *) arg0) + 0x128)) = 0.0f;
  *((float *) (((char *) arg0) + 0x12C)) = 0.0f;
  *((short *) (((char *) arg0) + 0x6C)) = arg3;
  *(((unsigned char *) arg0) + 0x1E9) = 1;
  ((int *) m)[0] = ((int *) arg1)[0];
  ((int *) m)[1] = ((int *) arg1)[1];
  ((int *) m)[2] = ((int *) arg1)[2];
  ((int *) m)[3] = ((int *) arg1)[3];
  ((int *) m)[4] = ((int *) arg1)[4];
  ((int *) m)[5] = ((int *) arg1)[5];
  ((int *) m)[6] = ((int *) arg1)[6];
  ((int *) m)[7] = ((int *) arg1)[7];
  ((int *) m)[8] = ((int *) arg1)[8];
  ((int *) m)[9] = ((int *) arg1)[9];
  ((int *) m)[10] = ((int *) arg1)[10];
  ((int *) m)[11] = ((int *) arg1)[11];
  if (src == point)
  {
    vx = src[0];
    vy = src[1];
    vz = src[2];
    point[0] = ((vy * m[3]) + (vz * m[6])) + (vx * m[0]);
    point[1] = ((vx * m[1]) + (vy * m[4])) + (vz * ((0, m[7])));
    point[2] = ((vx * m[2]) + (vy * m[5])) + (vz * m[8]);
  }
  else
  {
    point[0] = ((m[0] * src[0]) + (src[1] * m[3])) + (m[6] * src[2]);
    point[1] = ((src[0] * m[1]) + (src[0, 1] * m[4])) + (src[2] * m[7]);
    point[2] = ((m[5] * src[1]) + (m[2] * src[0])) + (m[8] * src[2]);
  }
  point[0] = point[0] + m[9];
  point[1] = point[1] + m[10];
  point[2] = point[2] + m[11];
  m[9] = point[0];
  m[10] = point[1];
  m[11] = point[2];
  *((int *) (((char *) arg0) + 0x3C)) = ((int *) m)[0];
  *((int *) (((char *) arg0) + 0x40)) = ((int *) m)[1];
  *((int *) (((char *) arg0) + 0x44)) = ((int *) m)[2];
  *((int *) (((char *) arg0) + 0x48)) = ((int *) m)[3];
  *((int *) (((char *) arg0) + 0x4C)) = ((int *) m)[4];
  *((int *) (((char *) arg0) + 0x50)) = ((int *) m)[5];
  *((int *) (((char *) arg0) + 0x54)) = ((int *) m)[6];
  *((int *) (((char *) arg0) + 0x58)) = ((int *) m)[7];
  *((int *) (((char *) arg0) + 0x5C)) = ((int *) m)[8];
  *((int *) (((char *) arg0) + 0x60)) = ((int *) m)[9];
  *((int *) (((char *) arg0) + 0x64)) = ((int *) m)[10 & 0xFFFFu];
  *((int *) (((char *) arg0) + 0x68)) = ((int *) m)[11];
  fn_8017A580(arg0);
  flags = lbl_8055D430;
  var_r3 = 0;
  if ((flags & 1) && (flags & 0x80))
  {
    var_r3 = 1;
  }
  if (var_r3 != 0)
  {
    *((float *) (((char *) arg0) + 0x118)) = 0.0f;
    if (1)
    {
      *((float *) (((char *) arg0) + 0x11C)) = -19.62f;
    }
    *((float *) (((char *) arg0) + 0x120)) = 0.0f;
  }
  else
  {
    var_r3_2 = 0;
    if ((lbl_8055D430 & 1) && (flags & 0x10))
    {
      var_r3_2 = 1;
    }
    if (var_r3_2 != 0)
    {
      tmp[0] = (m[6] * 0.707f) + (m[3] * 0.4949f);
      tmp[1] = (m[7] * 0.707f) + (m[4] * 0.4949f);
      tmp[2] = (m[8] * 0.707f) + (m[5] * .4949f);
      *((float *) (((char *) arg0) + 0x118)) = tmp[0] * (35.5556f * farg0);
      *((float *) (((char *) arg0) + 0x11C)) = tmp[1] * (35.5556f * farg0);
      *((float *) (((char *) arg0) + 0x120)) = tmp[2] * (35.5556f * farg0);
      *((float *) (((char *) arg0) + 0x118)) += ((float *) arg2)[0];
      *((float *) (((char *) arg0) - (-0x11C))) += ((float *) arg2)[1];
      *((float *) (((char *) arg0) + 0x120)) += ((float *) arg2)[2];
    }
    else
    {
      *((float *) (((char *) arg0) + 0x118)) = ((float *) arg2)[0] + ((*((float *) (((char *) arg0) + 0x54))) * (40.0f * farg0));
      *((float *) (((char *) arg0) + 0x11C)) = ((float *) arg2)[1] + ((*((float *) (((char *) arg0) + 0x58))) * (40.0f * farg0));
      *((float *) (((char *) arg0) + 0x120)) = ((float *) arg2)[2] + ((*((float *) (((char *) arg0) + 0x5C))) * (40.0f * farg0));
      var_r3_3 = 11 * 0;
      if ((lbl_8055D430 & 1) && (flags & 8))
      {
        var_r3_3 = 1;
      }
      if (var_r3_3 != 0)
      {
        *((int *) (((char *) arg0) + 0x1F0)) = 0;
        *((float *) (((char *) arg0) + 0x1F4)) = 1.5f + fn_8017D378();
      }
    }
  }
  *(((unsigned char *) arg0) + 0x1FE) = 1;
  *(((unsigned char *) arg0) + 0x1FC) = 0;
  sub = *((void **) (((char *) arg0) + 0x218));
  if (sub != 0)
  {
    *((float *) (((char *) arg0) + 0x200)) = point[0];
    *((float *) (((char *) arg0) + 0x204)) = point[1];
    *((float *) (((char *) arg0) + 0x208)) = point[2];
    if (1.0f != (*((float *) (((char *) sub) + 8))))
    {
      *(((unsigned char *) sub) + 0x4D) = 1;
      *((float *) (((char *) sub) + 8)) = 1.0f;
    }
    sub = *((void **) (((char *) arg0) + 0x218));
    *(((unsigned char *) sub) + 0x49) = 1;
    *(((unsigned char *) sub) + 0x4B) = 0;
    *(((unsigned char *) sub) + 0x4A) = 0;
  }
  sub = *((void **) (((char *) arg0) + 0x21C));
  if (sub != 0)
  {
    if (1.0f != (*((float *) (((char *) sub) + 8))))
    {
      *(((unsigned char *) sub) + 0x4D) = 1;
      *((float *) (((char *) sub) + 8)) = 1.0f;
    }
    sub = *((void **) (((char *) arg0) + 0x21C));
    *(((unsigned char *) sub) + 0x4A) = 0;
    *(((unsigned char *) sub) + 0x4B) = 1;
    *(((unsigned char *) sub) + 0x49) = 1;
  }
}
#pragma ppc_psq_save reset
#pragma dont_inline reset
#pragma scheduling on
#pragma pop
/* Returns the constant 60.0f in lbl_80561C2C, the fixed height a body floats
 * above its target (added to the target's height in stepBallBody). */
float fn_8017E380(void) { extern float lbl_80561C2C; return lbl_80561C2C; }

/* Initialize a 3x4 transform matrix (12 floats) to the identity: 1.0f on the
 * diagonal, 0.0f everywhere else (lbl_80561BE0=0.0f, lbl_80561BF4=1.0f). */
void fn_8017E388(void *out) {
    extern float lbl_80561BE0;
    extern float lbl_80561BF4;
    float zero = lbl_80561BE0, one = lbl_80561BF4;
    float *m = (float *)out;
    m[1] = zero; m[0] = one; m[2] = zero; m[3] = zero;
    m[4] = one; m[5] = zero; m[6] = zero; m[7] = zero;
    m[8] = one; m[9] = zero; m[10] = zero; m[11] = zero;
}

#pragma processor 750
#pragma paired_single off
void fn_8017E3C4(void *arg0, void *arg1, short *arg2) {
    extern void *__AXFXGetLfoSinTable_801769CC(void);
    extern void *getDeitySlot(int);
    extern int fn_801E9E30(void *, void *);
    extern void fn_801E9DC4(void *, float, float, float, float, float);
    extern float lbl_80561C30, lbl_80561C34, lbl_80561C38, lbl_80561C3C, lbl_80561C40;
    float sp3C[3];
    struct KeyCtx { float *q; float t; int unk; } kc;
    float query[3], jr[3], bd[2], bd2[2];
    float a, e, jitter;
    float amp10;
    double r1;
    void *veh;
    void **ftbl;
    char *p;
    float t;
    float *out = (float *)arg1;
    if (*(int *)((char *)__AXFXGetLfoSinTable_801769CC() + 4) & 0x10000) {
        float *q = (float *)getRegisteredObject(*(int *)((char *)arg0 + 0x1F8));
        sp3C[0] = q[24] + q[70] * lbl_80561C30;
        sp3C[1] = q[25] + q[71] * lbl_80561C30;
        sp3C[2] = q[26] + q[72] * lbl_80561C30;
        amp10 = lbl_80561C34;
        r1 = randFloatInRange(4, -amp10, amp10);
        {
            double r3 = randFloatInRange(4, -amp10, amp10);
            jr[0] = (float)r3; jr[1] = lbl_80561BE0; jr[2] = (float)r1;
        }
        {
            float orig2 = sp3C[2];
            sp3C[0] += jr[0]; sp3C[1] += jr[1]; sp3C[2] += jr[2];
            out[0] = sp3C[0]; out[1] = sp3C[2];
            fn_801E9DC4(arg2, jr[0], orig2, sp3C[1], sp3C[0], jr[1]);
        }
        return;
    }
    veh = getDeitySlot(*(int *)((char *)arg0 + 0x1F8));
    ftbl = *(void ***)veh;
    p = (char *)((void *(*)(void))ftbl[6])();
    t = randFloatInRange(4, lbl_80561C38, lbl_80561C3C);
    kc.q = *(float **)(p + 4);
    kc.t = *(float *)(p + 8);
    kc.unk = *(int *)(p + 0xc);
    while (t > kc.q[6]) { t -= kc.q[6]; kc.q = *(float **)((char *)kc.q + 0x14); }
    a = kc.q[10] + kc.t * ((*(float **)((char *)kc.q + 0x14))[10] - kc.q[10]);
    jitter = randFloatInRange(4, -a * lbl_80561C40, a * lbl_80561C40);
    out[0] = kc.q[0] + kc.t * ((*(float **)((char *)kc.q + 0x14))[0] - kc.q[0]);
    out[1] = kc.q[1] + kc.t * ((*(float **)((char *)kc.q + 0x14))[1] - kc.q[1]);
    bd[1] = kc.q[3] + kc.t * ((*(float **)((char *)kc.q + 0x14))[3] - kc.q[3]);
    bd[0] = kc.q[2] + kc.t * ((*(float **)((char *)kc.q + 0x14))[2] - kc.q[2]);
    e = lbl_80561BF4 / (float)((double (*)(void *, void *, float, float, float, float, float))fn_8002F234)(*(float **)((char *)kc.q + 0x14), kc.q, bd[0] * bd[0] + bd[1] * bd[1], bd[1], bd[0], kc.q[3], (*(float **)((char *)kc.q + 0x14))[3]);
    {
        float z = bd[0];
        bd[0] = bd[1] * e;
        bd[1] = -(z * e);
    }
    out[0] += bd[0] * jitter;
    out[1] += bd[1] * jitter;
    query[0] = out[0]; query[1] = lbl_80561BE0; query[2] = out[1];
    fn_801E9DC4(arg2, out[1], bd[1] * jitter, out[0], bd[0] * jitter, bd[1]);
    if (fn_801E9E30(arg2, query) == 0) {
        float z0 = lbl_80561BE0;
        out[0] = kc.q[0] + kc.t * ((*(float **)((char *)kc.q + 0x14))[0] - kc.q[0]);
        out[1] = kc.q[1] + kc.t * ((*(float **)((char *)kc.q + 0x14))[1] - kc.q[1]);
        bd2[1] = kc.q[3] + kc.t * ((*(float **)((char *)kc.q + 0x14))[3] - kc.q[3]);
        bd2[0] = kc.q[2] + kc.t * ((*(float **)((char *)kc.q + 0x14))[2] - kc.q[2]);
        e = lbl_80561BF4 / (float)((double (*)(void *, void *, float, float, float, float, float))fn_8002F234)(*(float **)((char *)kc.q + 0x14), kc.q, bd2[0] * bd2[0] + bd2[1] * bd2[1], bd2[1], bd2[0], kc.q[3], (*(float **)((char *)kc.q + 0x14))[3]);
        {
            float z2 = bd2[0];
            bd2[0] = bd2[1] * e;
            bd2[1] = -(z2 * e);
        }
        out[0] += bd2[0] * z0;
        out[1] += bd2[1] * z0;
        fn_801E9DC4(arg2, out[1], bd2[1] * z0, out[0], bd2[0] * z0, bd2[1]);
    }
}
void fn_8017E764(void *arg0, int arg1)
{
  extern float lbl_8055E460;
  extern float lbl_80561BF4;
  unsigned char *src = (unsigned char *) arg0;
  unsigned char *dst = ((unsigned char *) arg1) + (*((unsigned int *) (((unsigned char *) arg0) + 8)));
  float delta = lbl_8055E460 - lbl_80561BF4;
  if (((float) __fabs((0, (double) delta))) <= lbl_80558DC4)
  {
    unsigned int t1;
    unsigned int t0;
    t1 = *((unsigned int *) (src + 0x74));
    t0 = *((unsigned int *) (src + 0x70));
    *((unsigned int *) (dst + 0x00)) = t0;
    *((unsigned int *) (dst + 0x04)) = t1;
    t0 = *((unsigned int *) (src + 0x78));
    t1 = *((unsigned int *) (src + 0x7C));
    *((unsigned int *) (dst + 0x08)) = t0;
    *((unsigned int *) (dst + 0x0C)) = t1;
    t0 = *((unsigned int *) (src + 0x80));
    t1 = *((unsigned int *) (src + 0x84));
    *((unsigned int *) (dst + 0x10)) = t0;
    *((unsigned int *) (dst + 0x14)) = t1;
    t0 = *((unsigned int *) (src + 0x88));
    t1 = *((unsigned int *) (src + 0x8C));
    *((unsigned int *) (dst + 0x18)) = t0;
    *((unsigned int *) (dst + 0x1C)) = t1;
    *((unsigned int *) (dst + 0x20)) = *((unsigned int *) (src + 0x90));
    {
      unsigned int u0 = *((unsigned int *) (src + 0x94));
      unsigned int u1 = *((unsigned int *) (src + 0x98));
      *((unsigned int *) (dst + 0x24)) = u0;
      *((unsigned int *) (dst + 0x28)) = u1;
    }
    *((unsigned int *) (dst + 0x2C)) = *((unsigned int *) (src + 0x9C));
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
      tmp[(i * 6) + (0 & 0xFFFFFFFFu)] = b0 + (lbl_8055E460 * (a0 - b0));
      tmp[(i * 6) + 1] = b1 + (lbl_8055E460 * (a1 - b1));
      tmp[(i * 6) + 2] = b2 + (lbl_8055E460 * (a2 - b2));
      tmp[(i * 6) + 3] = b3 + (lbl_8055E460 * (a3 - b3));
      tmp[(i * 6) + 4] = b4 + (lbl_8055E460 * (a4 - b4));
      tmp[(i * 6) + 5] = b5 + (lbl_8055E460 * (a5 - b5));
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
#define BallGetXZIfPlaced fn_8017E930 /* report a placed ball's horizontal position and velocity */
int fn_8017E930(void *body, void *outPosition, void *outVelocity) {
    /* If the ball is placed, return its horizontal (x,z) position and velocity. */
    if (((BallBody *)body)->placed) {
        ((Vec2 *)outPosition)->x = ((BallBody *)body)->position.x;
        ((Vec2 *)outPosition)->y = ((BallBody *)body)->position.z;
        ((Vec2 *)outVelocity)->x = ((BallBody *)body)->velocity.x;
        ((Vec2 *)outVelocity)->y = ((BallBody *)body)->velocity.z;
        return 1;
    }
    return 0;
}

extern char lbl_80331DC0[]; /* "Exploded" */
extern int lbl_8055A318;   /* "UNK" */
extern int lbl_8055A320;   /* "Press  " */
extern int lbl_8055A328;   /* "Arming" */
void fn_8017E96C(void *object, int **outText, signed char *outFlag) {
    int state = *(int *)((char *)object + 0x1F0);
    switch (state) {
    case 0:
        *outText = &lbl_8055A328;
        *outFlag = 0;
        return;
    case 3:
        *outText = (int *)lbl_80331DC0;
        *outFlag = 0;
        return;
    case 1:
        *outText = 0;
        *outFlag = 0;
        return;
    case 2:
        *outText = &lbl_8055A320;
        *outFlag = 1;
        return;
    default:
        *outText = &lbl_8055A318;
        *outFlag = 0;
        return;
    }
}

extern float lbl_80561BF4;
#pragma dont_inline on
#pragma scheduling invalid_target
// Updates this object's sound/trigger state based on the current state and input flag.
void fn_8017E9FC(void *obj, long param, unsigned char *triggerFlag) {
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
            soundId = *(short *)fn_8017EAF4(param);
            shortData = fn_8017EAFC(param);
            fn_8017DEE0(obj, fn_8017EB04(param), shortData, soundId, lbl_80561BF4);
            flags = lbl_8055D430;
            isEnabled = 0;
            if ((flags & 1) && (flags & 8)) isEnabled = 1;
            if (isEnabled != 0) {
                *(long *)((char *)obj + 0x1F0) = 0;
                *(float *)((char *)obj + 0x1F4) = lbl_80561C0C + fn_8017D378();
            }
        }
        break;
    }
}
#pragma scheduling on
#pragma dont_inline reset

/* Return the address of the embedded field at offset 0x6C of base. */
long fn_8017EAF4(long base) { return base + 0x6C; }

/* Return the address of the embedded data at offset 0x118 of an object.
 * Companion accessors return the fields at +0x6C (fn_8017EAF4) and +0x70
 * (fn_8017EB04); fn_8017E9FC passes all three to fn_8017DEE0. */
long fn_8017EAFC(long base) { return base + 0x118; }

/* Return the address of the embedded field at offset 0x70 of base. */
long fn_8017EB04(long base) { return base + 0x70; }
