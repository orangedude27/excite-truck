// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern float lbl_80561BA8;
extern void *memset(void *, int, unsigned int);
extern void removeFromPhobList(unsigned int, void *);
extern void resetPhobAcceleration(void *);
extern int gExtImpTabPool;
extern int gExtImpTabCount;
extern int gExtImpTabCapacity;

#define freeHeapBlock     freeNewArrayBlock
extern void freeNewArrayBlock(void*);
extern void operatorNewArray(void*, void*);
extern int constructNewArray(void*, int, int, int);
extern char lbl_80331CB8[16];
extern void noopPoolEntryCallback(void);
extern void updateStreamObject(void*);
extern void resetPhobState(void*);
extern void initBodyStateBlock(void);
extern void fn_8017B2D0(void*, float, float, float, float);
extern void initStreamObject(void);
extern char lbl_80331CC4[];
extern void PSVECCrossProduct();
extern float PSVECDotProduct(const void *, const void *);
extern float s_floatEpsilon[];
typedef struct Vec { float x, y, z; } Vec;

/* Initialize a Phob object: run stream-object setup, clear the state fields at +0x184/+0x1E8, install its vtable. */ void *constructPhob(void *phob) {
    /* Initialize the object: run base setup, clear state fields, and set its vtable. */
#define vtable lbl_80331CC4
    initStreamObject();
    *(int *)((char *)phob + 0x184) = 0;
    *(char **)phob = vtable;
    *((char *)phob + 0x1E8) = 0;
    return phob;
#undef vtable
}

#pragma scheduling invalid_target
/* Initializes this object: runs base init, clears state fields, applies config values at offsets +8/+C/+10/+14, then resets runtime data. */
/* Initialize a phob body: base state-block init, clear the node list head, build the scale matrix from config[2..5], clear the phob list link, then reset simulation state. */ void initPhobBody(void *phob, float *scale) {
    initBodyStateBlock();
    *(int *)((char *)phob + 0xD0) = 0;
    fn_8017B2D0(phob, scale[2], scale[3], scale[4], scale[5]);
    *(int *)((char *)phob + 0x184) = 0;
    resetPhobState(phob);
}
#pragma scheduling on
/* Fully reset a phob: refresh its per-frame stream state and child transforms, then restore its default motion and matrix state. */ void resetObjectFully(void *object) {
    /* Fully reset the object: refresh per-frame state/child transforms, then restore its default motion and matrix state. */
    updateStreamObject(object);
    resetPhobState(object);
}

#pragma scheduling on
/* Reset an object's simulation state: clear its motion/force floats and a 0x40-byte
 * scratch block, restore the default nine-word transform block from +0xF4 to +0x148,
 * unlink the object from its old list (+0x184) and zero the vector of every node in
 * the linked list headed at +0xD0. */
/* Reset a MutablePhob's simulation state: clear its motion/force floats and 0x40-byte scratch block, restore the default nine-word transform from +0xF4, unlink it from its old phoblist (+0x184), and zero the acceleration of every node in the +0xD0 list. */ void resetPhobState(void *phob) {
    struct Block { unsigned int value[9]; };
    float zero;
    int oldPhobList;
    void *node;

    zero = 0.0f;
    *(int *)((char *)phob + 0x1E4) = 0;
    *(float *)((char *)phob + 0x118) = zero;
    *(float *)((char *)phob + 0x11C) = zero;
    *(float *)((char *)phob + 0x120) = zero;
    *(float *)((char *)phob + 0x124) = zero;
    *(float *)((char *)phob + 0x128) = zero;
    *(float *)((char *)phob + 0x12C) = zero;
    *(float *)((char *)phob + 0x130) = zero;
    *(float *)((char *)phob + 0x134) = zero;
    *(float *)((char *)phob + 0x138) = zero;
    *(float *)((char *)phob + 0x13C) = zero;
    *(float *)((char *)phob + 0x140) = zero;
    *(float *)((char *)phob + 0x144) = zero;
    *(float *)((char *)phob + 0x16C) = zero;
    *(float *)((char *)phob + 0x170) = zero;
    *(float *)((char *)phob + 0x174) = zero;
    *(float *)((char *)phob + 0x178) = zero;
    *(float *)((char *)phob + 0x17C) = zero;
    *(float *)((char *)phob + 0x180) = zero;
    *(float *)((char *)phob + 0x188) = zero;
    *(float *)((char *)phob + 0x18C) = zero;
    *(float *)((char *)phob + 0x190) = zero;
    *(float *)((char *)phob + 0x194) = zero;
    *(float *)((char *)phob + 0x198) = zero;
    *(float *)((char *)phob + 0x19C) = zero;
    *(float *)((char *)phob + 0x1A0) = zero;
    *((unsigned char *)phob + 0x1E9) = 1;
    memset((char *)phob + 0x1A4, 0, 0x40);

    oldPhobList = *(int *)((char *)phob + 0x184);
    *(struct Block *)((char *)phob + 0x148) =
        *(struct Block *)((char *)phob + 0xF4);

    if (oldPhobList != 0)
        removeFromPhobList((unsigned int)oldPhobList, phob);

    node = *(void **)((char *)phob + 0xD0);
    *(int *)((char *)phob + 0x184) = 0;
    while (node != 0) {
        resetPhobAcceleration(node);
        node = *(void **)node;
    }
}
extern float lbl_80561BA8, lbl_80561BAC, lbl_80561BB0, lbl_80561BB4;
void fn_8017B2D0(void *arg0, float a, float b, float c, float d) {
    union MatrixData {
        float f[106];
        unsigned int u[106];
    };
    union MatrixData *matrix = (union MatrixData *)arg0;
    float base;
    float zero;
    float x;
    float factor;
    float y;
    float z;
    float inverse_scale;
    float iy;
    float iz;
    float sa;
    float ix;
    float ia;

    base = *(volatile float *)&lbl_80561BAC;
    zero = *(volatile float *)&lbl_80561BA8;
    x = base * b;
    factor = *(volatile float *)&lbl_80561BB0;
    y = base * c;
    z = base * d;
    x = factor * x;
    matrix->f[0xf8 / 4] = zero;
    y = factor * y;
    z = factor * z;
    matrix->f[0xfc / 4] = zero;
    inverse_scale = *(volatile float *)&lbl_80561BB4;
    y = factor * y;
    z = factor * z;
    matrix->f[0x100 / 4] = zero;
    iy = inverse_scale / y;
    matrix->f[0x108 / 4] = zero;
    iz = inverse_scale / z;
    x = factor * x;
    matrix->f[0x10c / 4] = zero;
    matrix->f[0x110 / 4] = zero;
    matrix->f[0x104 / 4] = iy;
    matrix->f[0x114 / 4] = iz;
    sa = base * a;
    ix = inverse_scale / x;
    ia = inverse_scale / sa;
    matrix->f[0xd4 / 4] = sa;
    matrix->f[0xd8 / 4] = x;
    matrix->f[0xdc / 4] = y;
    matrix->f[0xe0 / 4] = z;
    matrix->f[0xe4 / 4] = ia;
    matrix->f[0xe8 / 4] = ix;
    matrix->f[0xec / 4] = iy;
    matrix->f[0xf0 / 4] = iz;
    matrix->f[0xf4 / 4] = ix;
    /* Copy the completed matrix values into the object's cached integer block. */
    matrix->u[0x148 / 4] = matrix->u[0xf4 / 4];
    matrix->u[0x14c / 4] = matrix->u[0xf8 / 4];
    matrix->u[0x150 / 4] = matrix->u[0xfc / 4];
    matrix->u[0x154 / 4] = matrix->u[0x100 / 4];
    matrix->u[0x158 / 4] = matrix->u[0x104 / 4];
    matrix->u[0x15c / 4] = matrix->u[0x108 / 4];
    matrix->u[0x160 / 4] = matrix->u[0x10c / 4];
    matrix->u[0x164 / 4] = matrix->u[0x110 / 4];
    matrix->u[0x168 / 4] = matrix->u[0x114 / 4];
}

#pragma opt_propagation off
/* Accumulate a force applied at a world point on a rigid body: ignore near-zero
 * forces, turn the world point into a lever arm from the body's center, add the
 * force to the linear accumulator and its cross-product torque to the angular
 * accumulator. */
void applyForceAtPoint(void *body, const float *force, const float *point) {
    float delta[3];
    float torque[3];

    if (!((float)__fabs(PSVECDotProduct(force, force)) <= s_floatEpsilon[0])) {
        float pointX, pointY, pointZ, dx;
        float x, y, z;

        pointX = point[0];
        pointY = point[1];
        dx = pointX - *(float *)((char *)body + 0x60);
        pointZ = point[2];
        delta[0] = dx;
        delta[1] = pointY - *(float *)((char *)body + 0x64);
        delta[2] = pointZ - *(float *)((char *)body + 0x68);
        PSVECCrossProduct(delta, force, torque);
        x = *(float *)((char *)body + 0x130) + force[0];
        y = *(float *)((char *)body + 0x134) + force[1];
        z = *(float *)((char *)body + 0x138) + force[2];
        *(float *)((char *)body + 0x130) = x;
        *(float *)((char *)body + 0x134) = y;
        *(float *)((char *)body + 0x138) = z;
        *(float *)((char *)body + 0x13C) += torque[0];
        *(float *)((char *)body + 0x140) += torque[1];
        *(float *)((char *)body + 0x144) += torque[2];
    }
}
#pragma opt_propagation reset
void applySpinImpulse(float * __restrict body, float * __restrict impulse) {
    /* Add the spin impulse vector to the phob body's angular-velocity accumulator at offset 0x13C (in-place vec3 add). */
    float x = body[0x13C / 4] + impulse[0];
    float y = body[0x140 / 4] + impulse[1];
    float z = body[0x144 / 4] + impulse[2];
    body[0x13C / 4] = x;
    body[0x140 / 4] = y;
    body[0x144 / 4] = z;
}

#pragma push
#pragma processor 750
void applyPhysicsImpulse(void *arg0, float * __restrict arg1, float * __restrict arg2, float arg3) {
#pragma scheduling 750
    float *state = (float *)arg0;
    float delta[3];
    float output[3];
    float temp_f1;
    float temp_f2;
    float temp_f3;
    float temp_f4;
    float temp_f5;
    float temp_f6;
    float temp_f7;
    temp_f3 = arg1[2] * arg3;
    temp_f4 = arg1[1] * arg3;
    temp_f7 = state[0x1A0 / 4] + arg3;
    temp_f6 = arg1[0] * arg3;
    temp_f5 = state[0x188 / 4] + temp_f6;
    temp_f4 = state[0x18C / 4] + temp_f4;
    temp_f3 = state[0x190 / 4] + temp_f3;
    state[0x1A0 / 4] = temp_f7;
    state[0x188 / 4] = temp_f5;
    temp_f2 = arg2[1];
    state[0x18C / 4] = temp_f4;
    temp_f1 = arg2[2];
    state[0x190 / 4] = temp_f3;
    delta[0] = arg2[0] - state[0x60 / 4];
    delta[1] = temp_f2 - state[0x64 / 4];
    delta[2] = temp_f1 - state[0x68 / 4];
    PSVECCrossProduct(delta, arg1, output);
    state[0x194 / 4] += output[0] * arg3;
    state[0x198 / 4] += output[1] * arg3;
    state[0x19C / 4] += output[2] * arg3;
}
#pragma pop
extern void applyPhysicsImpulse(void *, float *, float *, float);
#pragma scheduling on
void applyExternalImpulse(void *phob, int sourceId, int mergeKey, const Vec *direction, const Vec *contact, int tag, const Vec *contactOverride, int owner, float magnitude) {
    /* Record an impulse in the body's external-impulse table (up to 16 entries,
     * taken from the global ext_imp_tab pool) and apply it immediately. The
     * stored entry keeps the direction scaled by magnitude plus the contact
     * point (the override vector when given), which the per-frame flow
     * simulation merges by mergeKey and consumes. */
    int count;
    struct ExtImpEntry {
        int sourceId;
        int mergeKey;
        Vec impulse;
        Vec contact;
        int tag;
        int owner;
    } *entry;
    if (*(int *)((char *)phob + 0x1E4) < 16) {
        if (gExtImpTabCount < gExtImpTabCapacity) {
            entry = (void *)((char *)gExtImpTabPool + (gExtImpTabCount++ * 0x28));
        } else {
            entry = 0;
        }
        if (entry != 0) {
            entry->sourceId = sourceId;
            entry->mergeKey = mergeKey;
            entry->impulse.x = direction->x * magnitude;
            entry->impulse.y = direction->y * magnitude;
            entry->impulse.z = direction->z * magnitude;
            if (contactOverride != 0) {
                entry->contact.x = contactOverride->x;
                entry->contact.y = contactOverride->y;
                entry->contact.z = contactOverride->z;
            } else {
                entry->contact.x = contact->x;
                entry->contact.y = contact->y;
                entry->contact.z = contact->z;
            }
            entry->tag = tag;
            entry->owner = owner;
            count = *(int *)((char *)phob + 0x1E4);
            *(void **)((char *)phob + 0x1A4 + count * 4) = entry;
            *(int *)((char *)phob + 0x1E4) = count + 1;
        }
    }
    applyPhysicsImpulse(phob, (float *)direction, (float *)contact, magnitude);
}
extern float lbl_80561BA8;
#pragma scheduling off
/* Reset an object's accumulated motion/force fields (+0x188..+0x1A0) and the flag at +0x1E4 to zero; a subset of resetPhobState's full reset. */
/* Zeroes a phob body's accumulated impulse/torque fields (+0x188..+0x1A0) and its external-impulse entry count (+0x1E4); a subset of resetPhobState's full reset. */ void clearPhobImpulseState(void *phob) {
    float zero = lbl_80561BA8;
    *(int *)((char *)phob + 0x1E4) = 0;
    *(float *)((char *)phob + 0x188) = zero;
    *(float *)((char *)phob + 0x18C) = zero;
    *(float *)((char *)phob + 0x190) = zero;
    *(float *)((char *)phob + 0x194) = zero;
    *(float *)((char *)phob + 0x198) = zero;
    *(float *)((char *)phob + 0x19C) = zero;
    *(float *)((char *)phob + 0x1A0) = zero;
}

extern float PSVECDotProduct(const void *, const void *);
extern void PSVECCrossProduct();

/* Moving body these accessors work on: a column-major 3x3 rotation at 0x3C and
   world position at 0x60 (see transformPointToWorld), the linear velocity at 0x118 and
   angular velocity at 0x124, and a second pair of the same at 0x16C / 0x178. */
typedef struct RigidBody {
    /* 0x00 */ void *vtable;
    char pad_04[0x5C];
    Vec position;             /* 0x60 */
    char pad_6C[0xAC];
    Vec velocity;             /* 0x118 */
    Vec angularVelocity;      /* 0x124 */
    char pad_130[0x3C];
    Vec velocity2;            /* 0x16C */
    Vec angularVelocity2;     /* 0x178 */
} RigidBody;

#pragma scheduling on
/* Velocity of a rigid body at a world point: linear velocity plus angular velocity cross the lever arm from the body's position to the point. */ void velocityAtPoint(RigidBody * __restrict body, Vec * __restrict pointVel, const Vec * __restrict worldPoint) {
    Vec lever;
    float px = worldPoint->x;
    float py = worldPoint->y;
    float pz = worldPoint->z;
    lever.x = px - body->position.x;
    lever.y = py - body->position.y;
    lever.z = pz - body->position.z;
    PSVECCrossProduct(&body->angularVelocity, &lever, pointVel);
    pointVel->x += body->velocity.x;
    pointVel->y += body->velocity.y;
    pointVel->z += body->velocity.z;
}
extern void PSVECCrossProduct(const float *, const float *, float *);
#pragma scheduling on
/* Velocity of a world point on a moving rigid body: cross the body's angular
   velocity with the lever from its position to the point, then add its linear
   velocity. Uses the body's second velocity/angular-velocity pair. */
/* Velocity of a world point using the body's second velocity pair (velocity2/angularVelocity2 at 0x16C/0x178): angularVelocity2 cross lever from position to the point, plus velocity2. */ void velocityAtPointSecondary(RigidBody * __restrict body, Vec * __restrict pointVel, const Vec * __restrict worldPoint) {
    Vec lever;
    float px = worldPoint->x;
    float py = worldPoint->y;
    float pz = worldPoint->z;
    lever.x = px - body->position.x;
    lever.y = py - body->position.y;
    lever.z = pz - body->position.z;
    PSVECCrossProduct((const float *)&body->angularVelocity2, (const float *)&lever, (float *)pointVel);
    pointVel->x += body->velocity2.x;
    pointVel->y += body->velocity2.y;
    pointVel->z += body->velocity2.z;
}
extern float lbl_80561BB8, lbl_80561BBC, lbl_80561BC0, lbl_80561BC4, lbl_80561BC8, lbl_80561BCC, lbl_80561BD0, lbl_80561BD4, lbl_80561BD8;
extern void relinkPhobList(void *);
extern void refreshNodeWorldTransform(void *);
extern float dotProduct3(float, float, float, float, float, float);
extern float PSVECMag(const void *);
extern void PSVECNormalize(const void *, void *);
extern double sin(double);
extern double cos(double);
extern void updateVehicleNodeForces(void *, void *);
#pragma push
#pragma processor 750
#pragma scheduling 750
#pragma use_lmw_stmw off
#pragma ppc_psq_save off
void fn_8017B81C(void *arg0) {
    union { float rotation[9]; float product[9]; } matrixScratch;
    float transpose[9], gravity[3], angle[3], midpoint[3];
    void **var_r29;
    float temp_f0; float temp_f0_2; float temp_f0_3; float temp_f0_4;
    float temp_f0_5; float temp_f0_6; float temp_f10; float temp_f11;
    float temp_f12; float temp_f13; float temp_f1; float temp_f1_10;
    float temp_f1_2; float temp_f1_3; float temp_f1_4; float temp_f1_5;
    float temp_f1_6; float temp_f1_7; float temp_f1_8; float temp_f1_9;
    float temp_f24; float temp_f24_2; float temp_f24_3; float temp_f24_4;
    float temp_f24_5; float temp_f24_6; float temp_f25; float temp_f25_2;
    float temp_f25_3; float temp_f25_4; float temp_f25_5; float temp_f26;
    float temp_f26_2; float temp_f26_3; float temp_f27; float temp_f27_2;
    float temp_f27_3; float temp_f28; float temp_f28_2; float temp_f28_3;
    float temp_f29; float temp_f29_2; float temp_f29_3; float temp_f2;
float __repair_temp_f2_1;
    float temp_f2_2; float temp_f2_3; float temp_f2_4; float temp_f30;
    float temp_f30_2; float temp_f30_3; float temp_f30_4; float temp_f31;
    float temp_f31_2; float temp_f31_3; float temp_f31_4; float temp_f3;
float __repair_temp_f3_1;
    float temp_f3_2; float temp_f3_3; float temp_f3_4; float temp_f3_5;
    float temp_f3_6; float temp_f4; float temp_f4_2; float temp_f4_3;
    float temp_f4_4; float temp_f4_5; float temp_f4_6; float temp_f4_7;
    float temp_f4_8; float temp_f5; float temp_f5_2; float temp_f5_3;
    float temp_f6; float temp_f6_2; float temp_f6_3; float temp_f6_4;
    float temp_f6_5; float temp_f6_6; float temp_f6_7; float temp_f7;
    float temp_f7_2; float temp_f8; float temp_f9; int temp_r3;
    int temp_r3_2; int var_r30; int var_r6; int var_r8;
    void **temp_r3_3; void **var_r0; void **var_r3; void *temp_r29;
    void *temp_r30; void *temp_r30_2; void *temp_r30_3; void *temp_r3_4;
    void *temp_r3_5; void *temp_r3_6; void *temp_r3_7; void *temp_r7;
    void *temp_r8; void *temp_r9; void *var_r4;
    void *var_r5;
    float scale;

    temp_f0 = (*(float *)((char *)(arg0) + 0xD4));
    temp_f1 = (*(float *)((char *)(arg0) + 0x130));
    temp_f2 = (*(float *)((char *)(arg0) + 0x134));
    temp_f3 = (*(float *)((char *)(arg0) + 0x138));
    gravity[0] = lbl_80561BA8;
    temp_f4 = lbl_80561BB8 * -temp_f0;
    gravity[1] = temp_f4;
    gravity[2] = lbl_80561BA8;
    temp_f1 += gravity[0];
    temp_f2 += gravity[1];
    temp_f3 += gravity[2];
    (*(float *)((char *)(arg0) + 0x130)) = temp_f1;
    (*(float *)((char *)(arg0) + 0x134)) = temp_f2;
    (*(float *)((char *)(arg0) + 0x138)) = temp_f3;
    var_r29 = (*(void **)((char *)(arg0) + 0xD0));
    while (var_r29 != 0) {
        updateVehicleNodeForces(var_r29, arg0);
        var_r29 = *var_r29;
    }
    temp_r3 = (*(int *)((char *)(arg0) + 0x24));
    if (temp_r3 > 0) {
        var_r0 = (*(void ***)((char *)(arg0) + 0x14));
    } else {
        var_r0 = 0;
    }
    if ((var_r0 != 0) && ((int) (*(unsigned char *)((char *)(arg0) + 0x1E9)) != 0) && ((int) (*(unsigned char *)((char *)(arg0) + 0x1E8)) != 0)) {
        if (temp_r3 > 0) {
            var_r3 = (*(void ***)((char *)(arg0) + 0x14));
        } else {
            var_r3 = 0;
        }
        (*(void (**)(void *))((char *)(*var_r3) + 0x14))(var_r3);
    }
    temp_f1 = (*(float *)((char *)(arg0) + 0x1A0));
    if (!((float) __fabs(temp_f1) <= ((float *)&s_floatEpsilon)[0])) {
        var_r4 = arg0;
        var_r6 = 0;
        scale = lbl_80561BBC;
        temp_f6 = lbl_80561BB4 / temp_f1;
        temp_f25 = (*(float *)((char *)(arg0) + 0x188)) * temp_f6;
        temp_f24 = (*(float *)((char *)(arg0) + 0x18C)) * temp_f6;
        temp_f13 = (*(float *)((char *)(arg0) + 0x190)) * temp_f6;
        temp_f11 = (*(float *)((char *)(arg0) + 0x198)) * temp_f6;
        temp_f12 = (*(float *)((char *)(arg0) + 0x194)) * temp_f6;
        temp_f10 = (*(float *)((char *)(arg0) + 0x19C)) * temp_f6;
        (*(float *)((char *)(arg0) + 0x188)) = temp_f25;
        (*(float *)((char *)(arg0) + 0x18C)) = temp_f24;
        (*(float *)((char *)(arg0) + 0x190)) = temp_f13;
        (*(float *)((char *)(arg0) + 0x194)) = temp_f12;
        (*(float *)((char *)(arg0) + 0x198)) = temp_f11;
        (*(float *)((char *)(arg0) + 0x19C)) = temp_f10;
        (*(float *)((char *)(arg0) + 0x130)) = (float) ((*(float *)((char *)(arg0) + 0x130)) + (temp_f25 * scale));
        (*(float *)((char *)(arg0) + 0x134)) = (float) ((*(float *)((char *)(arg0) + 0x134)) + (temp_f24 * scale));
        (*(float *)((char *)(arg0) + 0x138)) = (float) ((*(float *)((char *)(arg0) + 0x138)) + (temp_f13 * scale));
        (*(float *)((char *)(arg0) + 0x13C)) = (float) ((*(float *)((char *)(arg0) + 0x13C)) + (temp_f12 * scale));
        (*(float *)((char *)(arg0) + 0x140)) = (float) ((*(float *)((char *)(arg0) + 0x140)) + (temp_f11 * scale));
        (*(float *)((char *)(arg0) + 0x144)) = (float) ((*(float *)((char *)(arg0) + 0x144)) + (temp_f10 * scale));
        while (var_r6 < (int) (*(int *)((char *)(arg0) + 0x1E4))) {
            temp_r7 = (*(void **)((char *)(var_r4) + 0x1A4));
            if ((int) (*(int *)((char *)(temp_r7) + 4)) != 0) {
                var_r8 = var_r6 + 1;
                var_r5 = (char *)arg0 + (var_r8 * 4);
                while (var_r8 < (int) (*(int *)((char *)(arg0) + 0x1E4))) {
                    temp_r9 = (*(void **)((char *)(var_r5) + 0x1A4));
                    if ((unsigned int) (*(int *)((char *)(temp_r7) + 4)) == (unsigned int) (*(unsigned int *)((char *)(temp_r9) + 4))) {
                        (*(float *)((char *)(temp_r7) + 8)) = (float) ((*(float *)((char *)(temp_r7) + 8)) + (*(float *)((char *)(temp_r9) + 8)));
                        (*(float *)((char *)(temp_r7) + 0xC)) = (float) ((*(float *)((char *)(temp_r7) + 0xC)) + (*(float *)((char *)(temp_r9) + 0xC)));
                        (*(float *)((char *)(temp_r7) + 0x10)) = (float) ((*(float *)((char *)(temp_r7) + 0x10)) + (*(float *)((char *)(temp_r9) + 0x10)));
                        temp_f4_2 = (*(float *)((char *)(temp_r7) + 0x14));
                        temp_f5 = (*(float *)((char *)(temp_r7) + 0x18));
                        temp_f6_2 = (*(float *)((char *)(temp_r7) + 0x1C));
                        temp_f4_3 = temp_f4_2 + (lbl_80561BC0 * ((*(float *)((char *)(temp_r9) + 0x14)) - temp_f4_2));
                        temp_f1_2 = temp_f5 + (lbl_80561BC0 * ((*(float *)((char *)(temp_r9) + 0x18)) - temp_f5));
                        (*(float *)((char *)(temp_r7) + 0x14)) = temp_f4_3;
                        temp_f0 = temp_f6_2 + (lbl_80561BC0 * ((*(float *)((char *)(temp_r9) + 0x1C)) - temp_f6_2));
                        (*(float *)((char *)(temp_r7) + 0x18)) = temp_f1_2;
                        midpoint[0] = temp_f4_3;
                        (*(float *)((char *)(temp_r7) + 0x1C)) = temp_f0;
                        midpoint[1] = temp_f1_2;
                        temp_r3_2 = (*(int *)((char *)(arg0) + 0x1E4)) - 1;
                        (*(int *)((char *)(arg0) + 0x1E4)) = temp_r3_2;
                        midpoint[2] = temp_f0;
                        (*(void **)((char *)(var_r5) + 0x1A4)) = (void *) (*(void **)((char *)(((char *)arg0 + (temp_r3_2 * 4))) + 0x1A4));
                    }
                    var_r5 = (char *)var_r5 + 4;
                    var_r8 += 1;
                }
            }
            var_r4 = (char *)var_r4 + 4;
            var_r6 += 1;
        }
        temp_f24_2 = lbl_80561BB4;
        var_r29 = (void **)arg0;
        var_r30 = 0;
        while (var_r30 < (int) (*(int *)((char *)(arg0) + 0x1E4))) {
            temp_r8 = (*(void **)((char *)(var_r29) + 0x1A4));
            temp_f1_3 = temp_f24_2 / (*(float *)((char *)(arg0) + 0x1A0));
            (*(float *)((char *)(temp_r8) + 8)) = (float) ((*(float *)((char *)(temp_r8) + 8)) * temp_f1_3);
            (*(float *)((char *)(temp_r8) + 0xC)) = (float) ((*(float *)((char *)(temp_r8) + 0xC)) * temp_f1_3);
            (*(float *)((char *)(temp_r8) + 0x10)) = (float) ((*(float *)((char *)(temp_r8) + 0x10)) * temp_f1_3);
            temp_r3_3 = (*(void ***)((char *)(temp_r8) + 0));
            if (temp_r3_3 != 0) {
                (*(void (**)(void *, void *, void *, int, int, int))((char *)(*temp_r3_3) + 0x24))(temp_r3_3, (char *)temp_r8 + 8, (char *)temp_r8 + 0x14, (*(int *)((char *)(temp_r8) + 0x20)), (*(int *)((char *)(temp_r8) + 0x24)), (*(int *)((char *)(temp_r8) + 4)));
            } else {
                (*(void (**)(void *, void *, void *, int, int, int))((char *)((*(void **)((char *)(arg0) + 0))) + 0x4C))(arg0, (char *)temp_r8 + 8, (char *)temp_r8 + 0x14, (*(int *)((char *)(temp_r8) + 0x20)), (*(int *)((char *)(temp_r8) + 0x24)), (*(int *)((char *)(temp_r8) + 4)));
            }
            var_r29 = (void **)((char *)var_r29 + 4);
            var_r30 += 1;
        }
        (*(void (**)(void *, void *, void *))((char *)((*(void **)((char *)(arg0) + 0))) + 0x50))(arg0, (char *)arg0 + 0x188, (char *)arg0 + 0x194);
        (*(float *)((char *)(arg0) + 0x188)) = (float) lbl_80561BA8;
        (*(float *)((char *)(arg0) + 0x18C)) = (float) lbl_80561BA8;
        (*(float *)((char *)(arg0) + 0x190)) = (float) lbl_80561BA8;
        (*(float *)((char *)(arg0) + 0x194)) = (float) lbl_80561BA8;
        (*(float *)((char *)(arg0) + 0x198)) = (float) lbl_80561BA8;
        (*(float *)((char *)(arg0) + 0x19C)) = (float) lbl_80561BA8;
    }
    __repair_temp_f3_1 = (*(float *)((char *)(arg0) + 0xE4));
    temp_r3_4 = (char *)arg0 + 0x118;
    temp_f0_2 = (*(float *)((char *)(arg0) + 0x130));
    temp_f8 = lbl_80561BC4 * __repair_temp_f3_1;
    temp_f5_2 = (*(float *)((char *)(arg0) + 0x134));
    temp_f4_4 = (*(float *)((char *)(arg0) + 0x138));
    __repair_temp_f2_1 = temp_f0_2 * __repair_temp_f3_1;
    temp_f1_4 = temp_f5_2 * __repair_temp_f3_1;
    temp_f6_3 = (*(float *)((char *)(arg0) + 0x118)) + (temp_f0_2 * temp_f8);
    temp_f5_3 = (*(float *)((char *)(arg0) + 0x11C)) + (temp_f5_2 * temp_f8);
    temp_f4_5 = temp_f4_4 * temp_f8;
    (*(float *)((char *)(arg0) + 0x1A0)) = (float) lbl_80561BA8;
    temp_f3_2 = (*(float *)((char *)(arg0) + 0x120)) + temp_f4_5;
    (*(int *)((char *)(arg0) + 0x1E4)) = 0;
    (*(float *)((char *)(arg0) + 0x118)) = temp_f6_3;
    (*(float *)((char *)(arg0) + 0x11C)) = temp_f5_3;
    (*(float *)((char *)(arg0) + 0x120)) = temp_f3_2;
    (*(float *)((char *)(arg0) + 0x16C)) = __repair_temp_f2_1;
    (*(float *)((char *)(arg0) + 0x170)) = temp_f1_4;
    (*(float *)((char *)(arg0) + 0x174)) = (float) (temp_f4_4 * __repair_temp_f3_1);
    if (PSVECDotProduct(temp_r3_4, temp_r3_4) > lbl_80561BC8) {
        temp_r3_5 = (char *)arg0 + 0x118;
        PSVECNormalize(temp_r3_5, temp_r3_5);
        (*(float *)((char *)(arg0) + 0x118)) = (float) ((*(float *)((char *)(arg0) + 0x118)) * lbl_80561BCC);
        (*(float *)((char *)(arg0) + 0x11C)) = (float) ((*(float *)((char *)(arg0) + 0x11C)) * lbl_80561BCC);
        (*(float *)((char *)(arg0) + 0x120)) = (float) ((*(float *)((char *)(arg0) + 0x120)) * lbl_80561BCC);
    }
    (*(float *)((char *)(arg0) + 0x60)) = (float) ((*(float *)((char *)(arg0) + 0x60)) + ((*(float *)((char *)(arg0) + 0x118)) * lbl_80561BC4));
    (*(float *)((char *)(arg0) + 0x64)) = (float) ((*(float *)((char *)(arg0) + 0x64)) + ((*(float *)((char *)(arg0) + 0x11C)) * lbl_80561BC4));
    (*(float *)((char *)(arg0) + 0x68)) = (float) ((*(float *)((char *)(arg0) + 0x68)) + ((*(float *)((char *)(arg0) + 0x120)) * lbl_80561BC4));
    if ((void *) ((char *)arg0 + 0x178) == (void *) ((char *)arg0 + 0x13C)) {
        temp_f6_4 = (*(float *)((char *)(arg0) + 0x140));
        temp_f0_3 = (*(float *)((char *)(arg0) + 0x13C));
        temp_f7 = (*(float *)((char *)(arg0) + 0x144));
        (*(float *)((char *)(arg0) + 0x178)) = (float) ((temp_f7 * (*(float *)((char *)(arg0) + 0x160))) + ((temp_f0_3 * (*(float *)((char *)(arg0) + 0x148))) + (temp_f6_4 * (*(float *)((char *)(arg0) + 0x154)))));
        (*(float *)((char *)(arg0) + 0x17C)) = (float) ((temp_f7 * (*(float *)((char *)(arg0) + 0x164))) + ((temp_f0_4 * (*(float *)((char *)(arg0) + 0x14C))) + (temp_f6_4 * (*(float *)((char *)(arg0) + 0x158)))));
        (*(float *)((char *)(arg0) + 0x180)) = (float) ((temp_f7 * (*(float *)((char *)(arg0) + 0x168))) + ((temp_f0_3 * (*(float *)((char *)(arg0) + 0x150))) + (temp_f6_4 * (*(float *)((char *)(arg0) + 0x15C)))));
    } else {
        temp_f6_5 = (*(float *)((char *)(arg0) + 0x140));
        temp_f0_4 = (*(float *)((char *)(arg0) + 0x13C));
        temp_f7_2 = (*(float *)((char *)(arg0) + 0x144));
        (*(float *)((char *)(arg0) + 0x178)) = (float) ((temp_f7_2 * (*(float *)((char *)(arg0) + 0x160))) + ((temp_f0_4 * (*(float *)((char *)(arg0) + 0x148))) + (temp_f6_5 * (*(float *)((char *)(arg0) + 0x154)))));
        (*(float *)((char *)(arg0) + 0x17C)) = (float) ((temp_f7_2 * (*(float *)((char *)(arg0) + 0x164))) + ((temp_f0_4 * (*(float *)((char *)(arg0) + 0x14C))) + (temp_f6_5 * (*(float *)((char *)(arg0) + 0x158)))));
        (*(float *)((char *)(arg0) + 0x180)) = (float) ((temp_f7_2 * (*(float *)((char *)(arg0) + 0x168))) + ((temp_f0_4 * (*(float *)((char *)(arg0) + 0x150))) + (temp_f6_5 * (*(float *)((char *)(arg0) + 0x15C)))));
    }
    temp_r3_6 = (char *)arg0 + 0x124;
    temp_f4_6 = (*(float *)((char *)(arg0) + 0x178)) * lbl_80561BC4;
    temp_f1_5 = (*(float *)((char *)(arg0) + 0x180)) * lbl_80561BC4;
    temp_f3_3 = (*(float *)((char *)(arg0) + 0x124)) + temp_f4_6;
    temp_f2_2 = (*(float *)((char *)(arg0) + 0x128)) + ((*(float *)((char *)(arg0) + 0x17C)) * lbl_80561BC4);
    (*(float *)((char *)(arg0) + 0x124)) = temp_f3_3;
    (*(float *)((char *)(arg0) + 0x128)) = temp_f2_2;
    (*(float *)((char *)(arg0) + 0x12C)) = (float) ((*(float *)((char *)(arg0) + 0x12C)) + temp_f1_5);
    if (PSVECDotProduct(temp_r3_6, temp_r3_6) > lbl_80561BD0) {
        temp_r3_7 = (char *)arg0 + 0x124;
        PSVECNormalize(temp_r3_7, temp_r3_7);
        (*(float *)((char *)(arg0) + 0x124)) = (float) ((*(float *)((char *)(arg0) + 0x124)) * lbl_80561BD4);
        (*(float *)((char *)(arg0) + 0x128)) = (float) ((*(float *)((char *)(arg0) + 0x128)) * lbl_80561BD4);
        (*(float *)((char *)(arg0) + 0x12C)) = (float) ((*(float *)((char *)(arg0) + 0x12C)) * lbl_80561BD4);
    }
    angle[0] = (*(float *)((char *)(arg0) + 0x124)) * lbl_80561BC4;
    angle[1] = (*(float *)((char *)(arg0) + 0x128)) * lbl_80561BC4;
    angle[2] = (*(float *)((char *)(arg0) + 0x12C)) * lbl_80561BC4;
    temp_f1_6 = PSVECMag(&angle[0]);
    if (temp_f1_6 > lbl_80561BD8) {
        temp_f4_7 = lbl_80561BB4 / temp_f1_6;
        temp_f31 = temp_f4_7 * angle[0];
        temp_f25_2 = temp_f4_7 * angle[1];
        temp_f24_3 = temp_f4_7 * angle[2];
        temp_f30 = (float) sin(temp_f1_6);
        temp_f9 = (float) cos(temp_f1_6);
        temp_f0_5 = lbl_80561BB4 - temp_f9;
        temp_f3_4 = temp_f30 * temp_f24_3;
        temp_f6_6 = temp_f0_5 * temp_f31;
        temp_f4_8 = temp_f25_2 * temp_f6_6;
        matrixScratch.rotation[0] = temp_f9 + (temp_f0_5 * (temp_f31 * temp_f31));
        temp_f6_7 = temp_f24_3 * temp_f6_6;
        temp_f2_3 = temp_f30 * temp_f25_2;
        matrixScratch.rotation[1] = temp_f4_8 + temp_f3_4;
        temp_f3_5 = temp_f24_3 * (temp_f0_5 * temp_f25_2);
        temp_f0_6 = temp_f30 * temp_f31;
        matrixScratch.rotation[3] = temp_f4_8 - temp_f3_4;
        matrixScratch.rotation[2] = temp_f6_7 - temp_f2_3;
        matrixScratch.rotation[4] = temp_f9 + (temp_f0_5 * (temp_f25_2 * temp_f25_2));
        matrixScratch.rotation[5] = temp_f3_5 + temp_f0_6;
        matrixScratch.rotation[6] = temp_f6_7 + temp_f2_3;
        matrixScratch.rotation[7] = temp_f3_5 - temp_f0_6;
        matrixScratch.rotation[8] = temp_f9 + (temp_f0_5 * (temp_f24_3 * temp_f24_3));
    } else {
        matrixScratch.rotation[1] = lbl_80561BA8;
        matrixScratch.rotation[0] = lbl_80561BB4;
        matrixScratch.rotation[2] = lbl_80561BA8;
        matrixScratch.rotation[3] = lbl_80561BA8;
        matrixScratch.rotation[4] = lbl_80561BB4;
        matrixScratch.rotation[5] = lbl_80561BA8;
        matrixScratch.rotation[6] = lbl_80561BA8;
        matrixScratch.rotation[7] = lbl_80561BA8;
        matrixScratch.rotation[8] = lbl_80561BB4;
    }
    temp_r30 = (char *)arg0 + 0x3C;
    if ((temp_r30 == temp_r30) || (temp_r30 == &matrixScratch.rotation[0])) {
        temp_f31_2 = dotProduct3(matrixScratch.rotation[0], (*(float *)((char *)(arg0) + 0x3C)), matrixScratch.rotation[3], (*(float *)((char *)(temp_r30) + 4)), matrixScratch.rotation[6], (*(float *)((char *)(temp_r30) + 8)));
        temp_f30_2 = dotProduct3(matrixScratch.rotation[0], (*(float *)((char *)(temp_r30) + 0xC)), matrixScratch.rotation[3], (*(float *)((char *)(temp_r30) + 0x10)), matrixScratch.rotation[6], (*(float *)((char *)(temp_r30) + 0x14)));
        temp_f29 = dotProduct3(matrixScratch.rotation[0], (*(float *)((char *)(temp_r30) + 0x18)), matrixScratch.rotation[3], (*(float *)((char *)(temp_r30) + 0x1C)), matrixScratch.rotation[6], (*(float *)((char *)(temp_r30) + 0x20)));
        temp_f28 = dotProduct3(matrixScratch.rotation[1], (*(float *)((char *)(arg0) + 0x3C)), matrixScratch.rotation[4], (*(float *)((char *)(temp_r30) + 4)), matrixScratch.rotation[7], (*(float *)((char *)(temp_r30) + 8)));
        temp_f27 = dotProduct3(matrixScratch.rotation[1], (*(float *)((char *)(temp_r30) + 0xC)), matrixScratch.rotation[4], (*(float *)((char *)(temp_r30) + 0x10)), matrixScratch.rotation[7], (*(float *)((char *)(temp_r30) + 0x14)));
        temp_f26 = dotProduct3(matrixScratch.rotation[1], (*(float *)((char *)(temp_r30) + 0x18)), matrixScratch.rotation[4], (*(float *)((char *)(temp_r30) + 0x1C)), matrixScratch.rotation[7], (*(float *)((char *)(temp_r30) + 0x20)));
        temp_f25_3 = dotProduct3(matrixScratch.rotation[2], (*(float *)((char *)(arg0) + 0x3C)), matrixScratch.rotation[5], (*(float *)((char *)(temp_r30) + 4)), matrixScratch.rotation[8], (*(float *)((char *)(temp_r30) + 8)));
        temp_f24_4 = dotProduct3(matrixScratch.rotation[2], (*(float *)((char *)(temp_r30) + 0xC)), matrixScratch.rotation[5], (*(float *)((char *)(temp_r30) + 0x10)), matrixScratch.rotation[8], (*(float *)((char *)(temp_r30) + 0x14)));
        temp_f1_7 = dotProduct3(matrixScratch.rotation[2], (*(float *)((char *)(temp_r30) + 0x18)), matrixScratch.rotation[5], (*(float *)((char *)(temp_r30) + 0x1C)), matrixScratch.rotation[8], (*(float *)((char *)(temp_r30) + 0x20)));
        (*(float *)((char *)(arg0) + 0x3C)) = temp_f31_2;
        (*(float *)((char *)(temp_r30) + 0xC)) = temp_f30_2;
        (*(float *)((char *)(temp_r30) + 0x18)) = temp_f29;
        (*(float *)((char *)(temp_r30) + 4)) = temp_f28;
        (*(float *)((char *)(temp_r30) + 0x10)) = temp_f27;
        (*(float *)((char *)(temp_r30) + 0x1C)) = temp_f26;
        (*(float *)((char *)(temp_r30) + 8)) = temp_f25_3;
        (*(float *)((char *)(temp_r30) + 0x14)) = temp_f24_4;
        (*(float *)((char *)(temp_r30) + 0x20)) = temp_f1_7;
    } else {
        (*(float *)((char *)(arg0) + 0x3C)) = dotProduct3(matrixScratch.rotation[0], (*(float *)((char *)(arg0) + 0x3C)), matrixScratch.rotation[3], (*(float *)((char *)(temp_r30) + 4)), matrixScratch.rotation[6], (*(float *)((char *)(temp_r30) + 8)));
        (*(float *)((char *)(temp_r30) + 0xC)) = dotProduct3(matrixScratch.rotation[0], (*(float *)((char *)(temp_r30) + 0xC)), matrixScratch.rotation[3], (*(float *)((char *)(temp_r30) + 0x10)), matrixScratch.rotation[6], (*(float *)((char *)(temp_r30) + 0x14)));
        (*(float *)((char *)(temp_r30) + 0x18)) = dotProduct3(matrixScratch.rotation[0], (*(float *)((char *)(temp_r30) + 0x18)), matrixScratch.rotation[3], (*(float *)((char *)(temp_r30) + 0x1C)), matrixScratch.rotation[6], (*(float *)((char *)(temp_r30) + 0x20)));
        (*(float *)((char *)(temp_r30) + 4)) = dotProduct3(matrixScratch.rotation[1], (*(float *)((char *)(arg0) + 0x3C)), matrixScratch.rotation[4], (*(float *)((char *)(temp_r30) + 4)), matrixScratch.rotation[7], (*(float *)((char *)(temp_r30) + 8)));
        (*(float *)((char *)(temp_r30) + 0x10)) = dotProduct3(matrixScratch.rotation[1], (*(float *)((char *)(temp_r30) + 0xC)), matrixScratch.rotation[4], (*(float *)((char *)(temp_r30) + 0x10)), matrixScratch.rotation[7], (*(float *)((char *)(temp_r30) + 0x14)));
        (*(float *)((char *)(temp_r30) + 0x1C)) = dotProduct3(matrixScratch.rotation[1], (*(float *)((char *)(temp_r30) + 0x18)), matrixScratch.rotation[4], (*(float *)((char *)(temp_r30) + 0x1C)), matrixScratch.rotation[7], (*(float *)((char *)(temp_r30) + 0x20)));
        (*(float *)((char *)(temp_r30) + 8)) = dotProduct3(matrixScratch.rotation[2], (*(float *)((char *)(arg0) + 0x3C)), matrixScratch.rotation[5], (*(float *)((char *)(temp_r30) + 4)), matrixScratch.rotation[8], (*(float *)((char *)(temp_r30) + 8)));
        (*(float *)((char *)(temp_r30) + 0x14)) = dotProduct3(matrixScratch.rotation[2], (*(float *)((char *)(temp_r30) + 0xC)), matrixScratch.rotation[5], (*(float *)((char *)(temp_r30) + 0x10)), matrixScratch.rotation[8], (*(float *)((char *)(temp_r30) + 0x14)));
        (*(float *)((char *)(temp_r30) + 0x20)) = dotProduct3(matrixScratch.rotation[2], (*(float *)((char *)(temp_r30) + 0x18)), matrixScratch.rotation[5], (*(float *)((char *)(temp_r30) + 0x1C)), matrixScratch.rotation[8], (*(float *)((char *)(temp_r30) + 0x20)));
    }
    transpose[1] = (*(float *)((char *)(arg0) + 0x40));
    temp_r30_2 = (char *)arg0 + 0xF4;
    transpose[0] = (*(float *)((char *)(arg0) + 0x3C));
    temp_f1_8 = transpose[1];
    transpose[2] = (*(float *)((char *)(arg0) + 0x44));
    temp_f3_6 = transpose[2];
    transpose[3] = (*(float *)((char *)(arg0) + 0x48));
    transpose[4] = (*(float *)((char *)(arg0) + 0x4C));
    transpose[5] = (*(float *)((char *)(arg0) + 0x50));
    temp_f2_4 = transpose[5];
    transpose[6] = (*(float *)((char *)(arg0) + 0x54));
    transpose[7] = (*(float *)((char *)(arg0) + 0x58));
    transpose[8] = (*(float *)((char *)(arg0) + 0x5C));
    transpose[1] = transpose[3];
    transpose[3] = temp_f1_8;
    transpose[2] = transpose[6];
    transpose[6] = temp_f3_6;
    transpose[5] = transpose[7];
    transpose[7] = temp_f2_4;
    if ((&matrixScratch.product[0] == &transpose[0]) || (&matrixScratch.product[0] == temp_r30_2)) {
        temp_f31_3 = dotProduct3((*(float *)((char *)(arg0) + 0xF4)), transpose[0], (*(float *)((char *)(temp_r30_2) + 0xC)), transpose[1], (*(float *)((char *)(temp_r30_2) + 0x18)), transpose[2]);
        temp_f30_3 = dotProduct3((*(float *)((char *)(arg0) + 0xF4)), transpose[3], (*(float *)((char *)(temp_r30_2) + 0xC)), transpose[4], (*(float *)((char *)(temp_r30_2) + 0x18)), transpose[5]);
        temp_f29_2 = dotProduct3((*(float *)((char *)(arg0) + 0xF4)), transpose[6], (*(float *)((char *)(temp_r30_2) + 0xC)), transpose[7], (*(float *)((char *)(temp_r30_2) + 0x18)), transpose[8]);
        temp_f28_2 = dotProduct3((*(float *)((char *)(temp_r30_2) + 4)), transpose[0], (*(float *)((char *)(temp_r30_2) + 0x10)), transpose[1], (*(float *)((char *)(temp_r30_2) + 0x1C)), transpose[2]);
        temp_f27_2 = dotProduct3((*(float *)((char *)(temp_r30_2) + 4)), transpose[3], (*(float *)((char *)(temp_r30_2) + 0x10)), transpose[4], (*(float *)((char *)(temp_r30_2) + 0x1C)), transpose[5]);
        temp_f26_2 = dotProduct3((*(float *)((char *)(temp_r30_2) + 4)), transpose[6], (*(float *)((char *)(temp_r30_2) + 0x10)), transpose[7], (*(float *)((char *)(temp_r30_2) + 0x1C)), transpose[8]);
        temp_f25_4 = dotProduct3((*(float *)((char *)(temp_r30_2) + 8)), transpose[0], (*(float *)((char *)(temp_r30_2) + 0x14)), transpose[1], (*(float *)((char *)(temp_r30_2) + 0x20)), transpose[2]);
        temp_f24_5 = dotProduct3((*(float *)((char *)(temp_r30_2) + 8)), transpose[3], (*(float *)((char *)(temp_r30_2) + 0x14)), transpose[4], (*(float *)((char *)(temp_r30_2) + 0x20)), transpose[5]);
        temp_f1_9 = dotProduct3((*(float *)((char *)(temp_r30_2) + 8)), transpose[6], (*(float *)((char *)(temp_r30_2) + 0x14)), transpose[7], (*(float *)((char *)(temp_r30_2) + 0x20)), transpose[8]);
        matrixScratch.product[0] = temp_f31_3;
        matrixScratch.product[3] = temp_f30_3;
        matrixScratch.product[6] = temp_f29_2;
        matrixScratch.product[1] = temp_f28_2;
        matrixScratch.product[4] = temp_f27_2;
        matrixScratch.product[7] = temp_f26_2;
        matrixScratch.product[2] = temp_f25_4;
        matrixScratch.product[5] = temp_f24_5;
        matrixScratch.product[8] = temp_f1_9;
    } else {
        matrixScratch.product[0] = dotProduct3((*(float *)((char *)(arg0) + 0xF4)), transpose[0], (*(float *)((char *)(temp_r30_2) + 0xC)), transpose[1], (*(float *)((char *)(temp_r30_2) + 0x18)), transpose[2]);
        matrixScratch.product[3] = dotProduct3((*(float *)((char *)(arg0) + 0xF4)), transpose[3], (*(float *)((char *)(temp_r30_2) + 0xC)), transpose[4], (*(float *)((char *)(temp_r30_2) + 0x18)), transpose[5]);
        matrixScratch.product[6] = dotProduct3((*(float *)((char *)(arg0) + 0xF4)), transpose[6], (*(float *)((char *)(temp_r30_2) + 0xC)), transpose[7], (*(float *)((char *)(temp_r30_2) + 0x18)), transpose[8]);
        matrixScratch.product[1] = dotProduct3((*(float *)((char *)(temp_r30_2) + 4)), transpose[0], (*(float *)((char *)(temp_r30_2) + 0x10)), transpose[1], (*(float *)((char *)(temp_r30_2) + 0x1C)), transpose[2]);
        matrixScratch.product[4] = dotProduct3((*(float *)((char *)(temp_r30_2) + 4)), transpose[3], (*(float *)((char *)(temp_r30_2) + 0x10)), transpose[4], (*(float *)((char *)(temp_r30_2) + 0x1C)), transpose[5]);
        matrixScratch.product[7] = dotProduct3((*(float *)((char *)(temp_r30_2) + 4)), transpose[6], (*(float *)((char *)(temp_r30_2) + 0x10)), transpose[7], (*(float *)((char *)(temp_r30_2) + 0x1C)), transpose[8]);
        matrixScratch.product[2] = dotProduct3((*(float *)((char *)(temp_r30_2) + 8)), transpose[0], (*(float *)((char *)(temp_r30_2) + 0x14)), transpose[1], (*(float *)((char *)(temp_r30_2) + 0x20)), transpose[2]);
        matrixScratch.product[5] = dotProduct3((*(float *)((char *)(temp_r30_2) + 8)), transpose[3], (*(float *)((char *)(temp_r30_2) + 0x14)), transpose[4], (*(float *)((char *)(temp_r30_2) + 0x20)), transpose[5]);
        matrixScratch.product[8] = dotProduct3((*(float *)((char *)(temp_r30_2) + 8)), transpose[6], (*(float *)((char *)(temp_r30_2) + 0x14)), transpose[7], (*(float *)((char *)(temp_r30_2) + 0x20)), transpose[8]);
    }
    temp_r29 = (char *)arg0 + 0x148;
    temp_r30_3 = (char *)arg0 + 0x3C;
    if ((temp_r29 == &matrixScratch.product[0]) || (temp_r29 == temp_r30_3)) {
        temp_f24_6 = dotProduct3((*(float *)((char *)(arg0) + 0x3C)), matrixScratch.product[0], (*(float *)((char *)(temp_r30_3) + 0xC)), matrixScratch.product[1], (*(float *)((char *)(temp_r30_3) + 0x18)), matrixScratch.product[2]);
        temp_f25_5 = dotProduct3((*(float *)((char *)(arg0) + 0x3C)), matrixScratch.product[3], (*(float *)((char *)(temp_r30_3) + 0xC)), matrixScratch.product[4], (*(float *)((char *)(temp_r30_3) + 0x18)), matrixScratch.product[5]);
        temp_f26_3 = dotProduct3((*(float *)((char *)(arg0) + 0x3C)), matrixScratch.product[6], (*(float *)((char *)(temp_r30_3) + 0xC)), matrixScratch.product[7], (*(float *)((char *)(temp_r30_3) + 0x18)), matrixScratch.product[8]);
        temp_f27_3 = dotProduct3((*(float *)((char *)(temp_r30_3) + 4)), matrixScratch.product[0], (*(float *)((char *)(temp_r30_3) + 0x10)), matrixScratch.product[1], (*(float *)((char *)(temp_r30_3) + 0x1C)), matrixScratch.product[2]);
        temp_f28_3 = dotProduct3((*(float *)((char *)(temp_r30_3) + 4)), matrixScratch.product[3], (*(float *)((char *)(temp_r30_3) + 0x10)), matrixScratch.product[4], (*(float *)((char *)(temp_r30_3) + 0x1C)), matrixScratch.product[5]);
        temp_f29_3 = dotProduct3((*(float *)((char *)(temp_r30_3) + 4)), matrixScratch.product[6], (*(float *)((char *)(temp_r30_3) + 0x10)), matrixScratch.product[7], (*(float *)((char *)(temp_r30_3) + 0x1C)), matrixScratch.product[8]);
        temp_f31_4 = dotProduct3((*(float *)((char *)(temp_r30_3) + 8)), matrixScratch.product[0], (*(float *)((char *)(temp_r30_3) + 0x14)), matrixScratch.product[1], (*(float *)((char *)(temp_r30_3) + 0x20)), matrixScratch.product[2]);
        temp_f30_4 = dotProduct3((*(float *)((char *)(temp_r30_3) + 8)), matrixScratch.product[3], (*(float *)((char *)(temp_r30_3) + 0x14)), matrixScratch.product[4], (*(float *)((char *)(temp_r30_3) + 0x20)), matrixScratch.product[5]);
        temp_f1_10 = dotProduct3((*(float *)((char *)(temp_r30_3) + 8)), matrixScratch.product[6], (*(float *)((char *)(temp_r30_3) + 0x14)), matrixScratch.product[7], (*(float *)((char *)(temp_r30_3) + 0x20)), matrixScratch.product[8]);
        (*(float *)((char *)(arg0) + 0x148)) = temp_f24_6;
        (*(float *)((char *)(temp_r29) + 0xC)) = temp_f25_5;
        (*(float *)((char *)(temp_r29) + 0x18)) = temp_f26_3;
        (*(float *)((char *)(temp_r29) + 4)) = temp_f27_3;
        (*(float *)((char *)(temp_r29) + 0x10)) = temp_f28_3;
        (*(float *)((char *)(temp_r29) + 0x1C)) = temp_f29_3;
        (*(float *)((char *)(temp_r29) + 8)) = temp_f31_4;
        (*(float *)((char *)(temp_r29) + 0x14)) = temp_f30_4;
        (*(float *)((char *)(temp_r29) + 0x20)) = temp_f1_10;
    } else {
        (*(float *)((char *)(arg0) + 0x148)) = dotProduct3((*(float *)((char *)(arg0) + 0x3C)), matrixScratch.product[0], (*(float *)((char *)(temp_r30_3) + 0xC)), matrixScratch.product[1], (*(float *)((char *)(temp_r30_3) + 0x18)), matrixScratch.product[2]);
        (*(float *)((char *)(temp_r29) + 0xC)) = dotProduct3((*(float *)((char *)(arg0) + 0x3C)), matrixScratch.product[3], (*(float *)((char *)(temp_r30_3) + 0xC)), matrixScratch.product[4], (*(float *)((char *)(temp_r30_3) + 0x18)), matrixScratch.product[5]);
        (*(float *)((char *)(temp_r29) + 0x18)) = dotProduct3((*(float *)((char *)(arg0) + 0x3C)), matrixScratch.product[6], (*(float *)((char *)(temp_r30_3) + 0xC)), matrixScratch.product[7], (*(float *)((char *)(temp_r30_3) + 0x18)), matrixScratch.product[8]);
        (*(float *)((char *)(temp_r29) + 4)) = dotProduct3((*(float *)((char *)(temp_r30_3) + 4)), matrixScratch.product[0], (*(float *)((char *)(temp_r30_3) + 0x10)), matrixScratch.product[1], (*(float *)((char *)(temp_r30_3) + 0x1C)), matrixScratch.product[2]);
        (*(float *)((char *)(temp_r29) + 0x10)) = dotProduct3((*(float *)((char *)(temp_r30_3) + 4)), matrixScratch.product[3], (*(float *)((char *)(temp_r30_3) + 0x10)), matrixScratch.product[4], (*(float *)((char *)(temp_r30_3) + 0x1C)), matrixScratch.product[5]);
        (*(float *)((char *)(temp_r29) + 0x1C)) = dotProduct3((*(float *)((char *)(temp_r30_3) + 4)), matrixScratch.product[6], (*(float *)((char *)(temp_r30_3) + 0x10)), matrixScratch.product[7], (*(float *)((char *)(temp_r30_3) + 0x1C)), matrixScratch.product[8]);
        (*(float *)((char *)(temp_r29) + 8)) = dotProduct3((*(float *)((char *)(temp_r30_3) + 8)), matrixScratch.product[0], (*(float *)((char *)(temp_r30_3) + 0x14)), matrixScratch.product[1], (*(float *)((char *)(temp_r30_3) + 0x20)), matrixScratch.product[2]);
        (*(float *)((char *)(temp_r29) + 0x14)) = dotProduct3((*(float *)((char *)(temp_r30_3) + 8)), matrixScratch.product[3], (*(float *)((char *)(temp_r30_3) + 0x14)), matrixScratch.product[4], (*(float *)((char *)(temp_r30_3) + 0x20)), matrixScratch.product[5]);
        (*(float *)((char *)(temp_r29) + 0x20)) = dotProduct3((*(float *)((char *)(temp_r30_3) + 8)), matrixScratch.product[6], (*(float *)((char *)(temp_r30_3) + 0x14)), matrixScratch.product[7], (*(float *)((char *)(temp_r30_3) + 0x20)), matrixScratch.product[8]);
    }
    (*(float *)((char *)(arg0) + 0x130)) = (float) lbl_80561BA8;
    (*(float *)((char *)(arg0) + 0x134)) = (float) lbl_80561BA8;
    (*(float *)((char *)(arg0) + 0x138)) = (float) lbl_80561BA8;
    (*(float *)((char *)(arg0) + 0x13C)) = (float) lbl_80561BA8;
    (*(float *)((char *)(arg0) + 0x140)) = (float) lbl_80561BA8;
    (*(float *)((char *)(arg0) + 0x144)) = (float) lbl_80561BA8;
    refreshNodeWorldTransform(arg0);
    relinkPhobList(arg0);
}
#pragma pop
#pragma ppc_psq_save reset
/* Empty stub. */
/* Empty no-op stub in the phob/physics module; no callers found in this build. */ void noopPhysicsModuleStub(void) {

}

/* No-op callback (empty stub). */
/* Unreferenced empty stub (single blr) in the phob/physics unit, between noopPhysicsModuleStub and noopStub8017C7C4. */ void noopStub8017C7C0(void) {

}

/* Empty stub. */
/* Unreferenced empty stub (single blr) in the phob/physics unit. */ void noopStub8017C7C4(void) {

}

#pragma push
#pragma processor 750
#pragma scheduling 750
#pragma use_lmw_stmw off
#pragma ppc_psq_save off
void fn_8017C7C8(void *arg0, void *arg1, void *arg2) {
    volatile float sp4C;
    volatile float sp48;
    volatile float sp44;
    volatile float sp40;
    volatile float sp3C;
    volatile float sp38;
    volatile float sp34;
    volatile float sp30;
    volatile float sp2C;
    volatile float sp28;
    volatile float sp24;
    volatile float sp20;
    volatile float sp1C;
    volatile float sp18;
    volatile float sp14;
    volatile float sp10;
    volatile float spC;
    volatile float sp8;
    float temp_f11;
    float temp_f10;
    float temp_f12;
    float temp_f13;
    float temp_f1;
    float temp_f2;
    float temp_f3;
    float temp_f6;
    float temp_f24;
    float temp_f25;
    float temp_f31;
    float temp_f31_2;
    float temp_f30;
    float temp_f29;
    float temp_f28;
    float temp_f27;
    float temp_f26;
    float temp_f25_2;
    float temp_f24_2;
    float temp_f1_4;
    float temp_f24_3;
    float temp_f25_3;
    float temp_f26_2;
    float temp_f27_2;
    float temp_f28_2;
    float temp_f29_2;
    float temp_f30_2;
    float temp_f31_3;
    float temp_f1_5;
    float scale;
    int temp_r6;
    int var_r30;
    void *temp_r29;
    void *temp_r30;
    void *temp_r30_2;
    void *temp_r8;
    void *var_r29;
    void **var_r0;
    void **var_r3;
    temp_r6 = *(int *)((char *)arg0 + 0x24);
    if (temp_r6 > 0) {
        var_r0 = *(void ***)((char *)arg0 + 0x14);
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0 && *(unsigned char *)((char *)arg0 + 0x1E9) != 0 && *(unsigned char *)((char *)arg0 + 0x1E8) != 0) {
        if (temp_r6 > 0) {
            var_r3 = *(void ***)((char *)arg0 + 0x14);
        } else {
            var_r3 = 0;
        }
        (*(void (**)(void *))((char *)(*var_r3) + 0x14))(var_r3);
    }
    temp_f1 = *(float *)((char *)arg0 + 0x1A0);
    if (!((float) __fabs(temp_f1) <= ((float *)&s_floatEpsilon)[0])) {
        temp_f31 = lbl_80561BB4;
        scale = lbl_80561BBC;
        var_r29 = arg0;
        var_r30 = 0;
        temp_f6 = temp_f31 / temp_f1;
        temp_f25 = *(float *)((char *)arg0 + 0x188) * temp_f6;
        temp_f24 = *(float *)((char *)arg0 + 0x18C) * temp_f6;
        temp_f13 = *(float *)((char *)arg0 + 0x190) * temp_f6;
        temp_f11 = *(float *)((char *)arg0 + 0x198) * temp_f6;
        temp_f12 = *(float *)((char *)arg0 + 0x194) * temp_f6;
        temp_f10 = *(float *)((char *)arg0 + 0x19C) * temp_f6;
        *(float *)((char *)arg0 + 0x188) = temp_f25;
        *(float *)((char *)arg0 + 0x18C) = temp_f24;
        *(float *)((char *)arg0 + 0x190) = temp_f13;
        *(float *)((char *)arg0 + 0x194) = temp_f12;
        *(float *)((char *)arg0 + 0x198) = temp_f11;
        *(float *)((char *)arg0 + 0x19C) = temp_f10;
        *(float *)((char *)arg0 + 0x130) = *(float *)((char *)arg0 + 0x130) + temp_f25 * scale;
        *(float *)((char *)arg0 + 0x134) = *(float *)((char *)arg0 + 0x134) + temp_f24 * scale;
        *(float *)((char *)arg0 + 0x138) = *(float *)((char *)arg0 + 0x138) + temp_f13 * scale;
        *(float *)((char *)arg0 + 0x13C) = *(float *)((char *)arg0 + 0x13C) + temp_f12 * scale;
        *(float *)((char *)arg0 + 0x140) = *(float *)((char *)arg0 + 0x140) + temp_f11 * scale;
        *(float *)((char *)arg0 + 0x144) = *(float *)((char *)arg0 + 0x144) + temp_f10 * scale;
        while (var_r30 < *(int *)((char *)arg0 + 0x1E4)) {
            temp_r8 = *(void **)((char *)var_r29 + 0x1A4);
            temp_f1 = temp_f31 / *(float *)((char *)arg0 + 0x1A0);
            *(float *)((char *)temp_r8 + 8) = *(float *)((char *)temp_r8 + 8) * temp_f1;
            *(float *)((char *)temp_r8 + 0xC) = *(float *)((char *)temp_r8 + 0xC) * temp_f1;
            *(float *)((char *)temp_r8 + 0x10) = *(float *)((char *)temp_r8 + 0x10) * temp_f1;
            if (*(void ***)temp_r8 != 0) {
                (*(void (**)(void *, void *, void *, int, int, int))((char *)(*(void ***)temp_r8) + 0x24))(temp_r8, (char *)temp_r8 + 8, (char *)temp_r8 + 0x14, *(int *)((char *)temp_r8 + 0x20), *(int *)((char *)temp_r8 + 0x24), *(int *)((char *)temp_r8 + 4));
            } else {
                (*(void (**)(void *, void *, void *, int, int, int))((char *)(*(void **)arg0) + 0x4C))(arg0, (char *)temp_r8 + 8, (char *)temp_r8 + 0x14, *(int *)((char *)temp_r8 + 0x20), *(int *)((char *)temp_r8 + 0x24), *(int *)((char *)temp_r8 + 4));
            }
            var_r29 = (char *)var_r29 + 4;
            var_r30++;
        }
        (*(void (**)(void *, void *, void *))((char *)(*(void **)arg0) + 0x50))(arg0, (char *)arg0 + 0x188, (char *)arg0 + 0x194);
        *(float *)((char *)arg0 + 0x188) = lbl_80561BA8;
        *(float *)((char *)arg0 + 0x18C) = lbl_80561BA8;
        *(float *)((char *)arg0 + 0x190) = lbl_80561BA8;
        *(float *)((char *)arg0 + 0x194) = lbl_80561BA8;
        *(float *)((char *)arg0 + 0x198) = lbl_80561BA8;
        *(float *)((char *)arg0 + 0x19C) = lbl_80561BA8;
    }
    *(int *)((char *)arg0 + 0x1E4) = 0;
    *(float *)((char *)arg0 + 0x1A0) = lbl_80561BA8;
    *(float *)arg1 = *(float *)((char *)arg0 + 0x130);
    temp_r30 = (char *)arg0 + 0xF4;
    *(float *)((char *)arg1 + 4) = *(float *)((char *)arg0 + 0x134);
    *(float *)((char *)arg1 + 8) = *(float *)((char *)arg0 + 0x138);
    *(float *)arg2 = *(float *)((char *)arg0 + 0x13C);
    *(float *)((char *)arg2 + 4) = *(float *)((char *)arg0 + 0x140);
    *(float *)((char *)arg2 + 8) = *(float *)((char *)arg0 + 0x144);
    *(float *)((char *)arg0 + 0x130) = lbl_80561BA8;
    *(float *)((char *)arg0 + 0x134) = lbl_80561BA8;
    *(float *)((char *)arg0 + 0x138) = lbl_80561BA8;
    *(float *)((char *)arg0 + 0x13C) = lbl_80561BA8;
    *(float *)((char *)arg0 + 0x140) = lbl_80561BA8;
    *(float *)((char *)arg0 + 0x144) = lbl_80561BA8;
    *(volatile int *)&spC = *(int *)((char *)arg0 + 0x40);
    *(volatile int *)&sp8 = *(int *)((char *)arg0 + 0x3C);
    temp_f1 = spC;
    *(volatile int *)&sp10 = *(int *)((char *)arg0 + 0x44);
    temp_f3 = sp10;
    *(volatile int *)&sp14 = *(int *)((char *)arg0 + 0x48);
    *(volatile int *)&sp18 = *(int *)((char *)arg0 + 0x4C);
    *(volatile int *)&sp1C = *(int *)((char *)arg0 + 0x50);
    temp_f2 = sp1C;
    *(volatile int *)&sp20 = *(int *)((char *)arg0 + 0x54);
    *(volatile int *)&sp24 = *(int *)((char *)arg0 + 0x58);
    *(volatile int *)&sp28 = *(int *)((char *)arg0 + 0x5C);
    spC = sp14;
    sp14 = temp_f1;
    sp10 = sp20;
    sp20 = temp_f3;
    sp1C = sp24;
    sp24 = temp_f2;
    if ((&sp2C == &sp8) || (&sp2C == temp_r30)) {
        temp_f31_2 = dotProduct3(*(float *)((char *)arg0 + 0xF4), sp8, *(float *)((char *)temp_r30 + 0xC), spC, *(float *)((char *)temp_r30 + 0x18), sp10);
        temp_f30 = dotProduct3(*(float *)((char *)arg0 + 0xF4), sp14, *(float *)((char *)temp_r30 + 0xC), sp18, *(float *)((char *)temp_r30 + 0x18), sp1C);
        temp_f29 = dotProduct3(*(float *)((char *)arg0 + 0xF4), sp20, *(float *)((char *)temp_r30 + 0xC), sp24, *(float *)((char *)temp_r30 + 0x18), sp28);
        temp_f28 = dotProduct3(*(float *)((char *)temp_r30 + 4), sp8, *(float *)((char *)temp_r30 + 0x10), spC, *(float *)((char *)temp_r30 + 0x1C), sp10);
        temp_f27 = dotProduct3(*(float *)((char *)temp_r30 + 4), sp14, *(float *)((char *)temp_r30 + 0x10), sp18, *(float *)((char *)temp_r30 + 0x1C), sp1C);
        temp_f26 = dotProduct3(*(float *)((char *)temp_r30 + 4), sp20, *(float *)((char *)temp_r30 + 0x10), sp24, *(float *)((char *)temp_r30 + 0x1C), sp28);
        temp_f25_2 = dotProduct3(*(float *)((char *)temp_r30 + 8), sp8, *(float *)((char *)temp_r30 + 0x14), spC, *(float *)((char *)temp_r30 + 0x20), sp10);
        temp_f24_2 = dotProduct3(*(float *)((char *)temp_r30 + 8), sp14, *(float *)((char *)temp_r30 + 0x14), sp18, *(float *)((char *)temp_r30 + 0x20), sp1C);
        temp_f1_4 = dotProduct3(*(float *)((char *)temp_r30 + 8), sp20, *(float *)((char *)temp_r30 + 0x14), sp24, *(float *)((char *)temp_r30 + 0x20), sp28);
        sp2C = temp_f31_2;
        sp38 = temp_f30;
        sp44 = temp_f29;
        sp30 = temp_f28;
        sp3C = temp_f27;
        sp48 = temp_f26;
        sp34 = temp_f25_2;
        sp40 = temp_f24_2;
        sp4C = temp_f1_4;
    } else {
        sp2C = dotProduct3(*(float *)((char *)arg0 + 0xF4), sp8, *(float *)((char *)temp_r30 + 0xC), spC, *(float *)((char *)temp_r30 + 0x18), sp10);
        sp38 = dotProduct3(*(float *)((char *)arg0 + 0xF4), sp14, *(float *)((char *)temp_r30 + 0xC), sp18, *(float *)((char *)temp_r30 + 0x18), sp1C);
        sp44 = dotProduct3(*(float *)((char *)arg0 + 0xF4), sp20, *(float *)((char *)temp_r30 + 0xC), sp24, *(float *)((char *)temp_r30 + 0x18), sp28);
        sp30 = dotProduct3(*(float *)((char *)temp_r30 + 4), sp8, *(float *)((char *)temp_r30 + 0x10), spC, *(float *)((char *)temp_r30 + 0x1C), sp10);
        sp3C = dotProduct3(*(float *)((char *)temp_r30 + 4), sp14, *(float *)((char *)temp_r30 + 0x10), sp18, *(float *)((char *)temp_r30 + 0x1C), sp1C);
        sp48 = dotProduct3(*(float *)((char *)temp_r30 + 4), sp20, *(float *)((char *)temp_r30 + 0x10), sp24, *(float *)((char *)temp_r30 + 0x1C), sp28);
        sp34 = dotProduct3(*(float *)((char *)temp_r30 + 8), sp8, *(float *)((char *)temp_r30 + 0x14), spC, *(float *)((char *)temp_r30 + 0x20), sp10);
        sp40 = dotProduct3(*(float *)((char *)temp_r30 + 8), sp14, *(float *)((char *)temp_r30 + 0x14), sp18, *(float *)((char *)temp_r30 + 0x20), sp1C);
        sp4C = dotProduct3(*(float *)((char *)temp_r30 + 8), sp20, *(float *)((char *)temp_r30 + 0x14), sp24, *(float *)((char *)temp_r30 + 0x20), sp28);
    }
    temp_r29 = (char *)arg0 + 0x148;
    temp_r30_2 = (char *)arg0 + 0x3C;
    if ((temp_r29 == &sp2C) || (temp_r29 == temp_r30_2)) {
        temp_f24_3 = dotProduct3(*(float *)((char *)arg0 + 0x3C), sp2C, *(float *)((char *)temp_r30_2 + 0xC), sp30, *(float *)((char *)temp_r30_2 + 0x18), sp34);
        temp_f25_3 = dotProduct3(*(float *)((char *)arg0 + 0x3C), sp38, *(float *)((char *)temp_r30_2 + 0xC), sp3C, *(float *)((char *)temp_r30_2 + 0x18), sp40);
        temp_f26_2 = dotProduct3(*(float *)((char *)arg0 + 0x3C), sp44, *(float *)((char *)temp_r30_2 + 0xC), sp48, *(float *)((char *)temp_r30_2 + 0x18), sp4C);
        temp_f27_2 = dotProduct3(*(float *)((char *)temp_r30_2 + 4), sp2C, *(float *)((char *)temp_r30_2 + 0x10), sp30, *(float *)((char *)temp_r30_2 + 0x1C), sp34);
        temp_f28_2 = dotProduct3(*(float *)((char *)temp_r30_2 + 4), sp38, *(float *)((char *)temp_r30_2 + 0x10), sp3C, *(float *)((char *)temp_r30_2 + 0x1C), sp40);
        temp_f29_2 = dotProduct3(*(float *)((char *)temp_r30_2 + 4), sp44, *(float *)((char *)temp_r30_2 + 0x10), sp48, *(float *)((char *)temp_r30_2 + 0x1C), sp4C);
        temp_f30_2 = dotProduct3(*(float *)((char *)temp_r30_2 + 8), sp2C, *(float *)((char *)temp_r30_2 + 0x14), sp30, *(float *)((char *)temp_r30_2 + 0x20), sp34);
        temp_f31_3 = dotProduct3(*(float *)((char *)temp_r30_2 + 8), sp38, *(float *)((char *)temp_r30_2 + 0x14), sp3C, *(float *)((char *)temp_r30_2 + 0x20), sp40);
        temp_f1_5 = dotProduct3(*(float *)((char *)temp_r30_2 + 8), sp44, *(float *)((char *)temp_r30_2 + 0x14), sp48, *(float *)((char *)temp_r30_2 + 0x20), sp4C);
        *(float *)((char *)arg0 + 0x148) = temp_f24_3;
        *(float *)((char *)temp_r29 + 0xC) = temp_f25_3;
        *(float *)((char *)temp_r29 + 0x18) = temp_f26_2;
        *(float *)((char *)temp_r29 + 4) = temp_f27_2;
        *(float *)((char *)temp_r29 + 0x10) = temp_f28_2;
        *(float *)((char *)temp_r29 + 0x1C) = temp_f29_2;
        *(float *)((char *)temp_r29 + 8) = temp_f30_2;
        *(float *)((char *)temp_r29 + 0x14) = temp_f31_3;
        *(float *)((char *)temp_r29 + 0x20) = temp_f1_5;
    } else {
        *(float *)((char *)arg0 + 0x148) = dotProduct3(*(float *)((char *)arg0 + 0x3C), sp2C, *(float *)((char *)temp_r30_2 + 0xC), sp30, *(float *)((char *)temp_r30_2 + 0x18), sp34);
        *(float *)((char *)temp_r29 + 0xC) = dotProduct3(*(float *)((char *)arg0 + 0x3C), sp38, *(float *)((char *)temp_r30_2 + 0xC), sp3C, *(float *)((char *)temp_r30_2 + 0x18), sp40);
        *(float *)((char *)temp_r29 + 0x18) = dotProduct3(*(float *)((char *)arg0 + 0x3C), sp44, *(float *)((char *)temp_r30_2 + 0xC), sp48, *(float *)((char *)temp_r30_2 + 0x18), sp4C);
        *(float *)((char *)temp_r29 + 4) = dotProduct3(*(float *)((char *)temp_r30_2 + 4), sp2C, *(float *)((char *)temp_r30_2 + 0x10), sp30, *(float *)((char *)temp_r30_2 + 0x1C), sp34);
        *(float *)((char *)temp_r29 + 0x10) = dotProduct3(*(float *)((char *)temp_r30_2 + 4), sp38, *(float *)((char *)temp_r30_2 + 0x10), sp3C, *(float *)((char *)temp_r30_2 + 0x1C), sp40);
        *(float *)((char *)temp_r29 + 0x1C) = dotProduct3(*(float *)((char *)temp_r30_2 + 4), sp44, *(float *)((char *)temp_r30_2 + 0x10), sp48, *(float *)((char *)temp_r30_2 + 0x1C), sp4C);
        *(float *)((char *)temp_r29 + 8) = dotProduct3(*(float *)((char *)temp_r30_2 + 8), sp2C, *(float *)((char *)temp_r30_2 + 0x14), sp30, *(float *)((char *)temp_r30_2 + 0x20), sp34);
        *(float *)((char *)temp_r29 + 0x14) = dotProduct3(*(float *)((char *)temp_r30_2 + 8), sp38, *(float *)((char *)temp_r30_2 + 0x14), sp3C, *(float *)((char *)temp_r30_2 + 0x20), sp40);
        *(float *)((char *)temp_r29 + 0x20) = dotProduct3(*(float *)((char *)temp_r30_2 + 8), sp44, *(float *)((char *)temp_r30_2 + 0x14), sp48, *(float *)((char *)temp_r30_2 + 0x20), sp4C);
    }
    refreshNodeWorldTransform(arg0);
    relinkPhobList(arg0);
}
#pragma scheduling on
#pragma use_lmw_stmw reset
#pragma pop
#pragma ppc_psq_save reset

typedef unsigned int u32;
typedef float f32;
extern void updateNodeTransform(u32, u32, u32, u32, u32, u32);
/* Copy a 3x4 transform matrix (12 words) into the object at +0x3C, rebuild its
 * derived state via updateNodeTransform, then copy two 3-float vectors into +0x118 and
 * +0x124. The final argument is unused. */
void setNodeTransformAndVectors(void *obj, u32 *matrix, f32 *vecA, f32 *vecB, u32 unused) {
    /* Copy a 12-word transform matrix into the node's +0x3C block, rebuild its
     * world transform via updateNodeTransform, then store two 3-float vectors
     * at +0x118 and +0x124. The final argument is unused. */
    volatile u32 *src = (volatile u32 *)matrix;
    f32 *v1 = vecA;
    f32 *v2 = vecB;
    u32 m11, m10, m9, m8, m7, m6, m5, m4, m3, m2, m1, m0;
    f32 b2, b1, b0, a2, a1, a0;

    m0 = src[0];
    m1 = src[1];
    m2 = src[2];
    m3 = src[3];
    m4 = src[4];
    m5 = src[5];
    m6 = src[6];
    m7 = src[7];
    m8 = src[8];
    m9 = src[9];
    m10 = src[10];
    m11 = src[11];

    *(u32*)((char*)obj + 0x3C) = m0;
    *(u32*)((char*)obj + 0x40) = m1;
    *(u32*)((char*)obj + 0x44) = m2;
    *(u32*)((char*)obj + 0x48) = m3;
    *(u32*)((char*)obj + 0x4C) = m4;
    *(u32*)((char*)obj + 0x50) = m5;
    *(u32*)((char*)obj + 0x54) = m6;
    *(u32*)((char*)obj + 0x58) = m7;
    *(u32*)((char*)obj + 0x5C) = m8;
    *(u32*)((char*)obj + 0x60) = m9;
    *(u32*)((char*)obj + 0x64) = m10;
    *(u32*)((char*)obj + 0x68) = m11;

    ((void (*)(void *))updateNodeTransform)(obj);

    a0 = v1[0];
    a1 = v1[1];
    a2 = v1[2];
    b0 = v2[0];
    b1 = v2[1];
    b2 = v2[2];

    *(f32*)((char*)obj + 0x118) = a0;
    *(f32*)((char*)obj + 0x11C) = a1;
    *(f32*)((char*)obj + 0x120) = a2;
    *(f32*)((char*)obj + 0x124) = b0;
    *(f32*)((char*)obj + 0x128) = b1;
    *(f32*)((char*)obj + 0x12C) = b2;
}

extern unsigned int getPhobList(void *, float);
extern void removeFromPhobList(unsigned int, void *);
extern void pushOntoPhobList(unsigned int, void *);
/* Relinks this phob (physics object) in the world's phoblist grid: asks which
 * list covers it now - the 100x100 grid of 20-unit XZ cells for its world
 * position (+0x60) and bounding radius (+0x2C), or the single bigphoblist for
 * a phob too big for a cell - and, if that is not the list it is already in
 * (+0x184), unlinks it from the old list and pushes it onto the new one. */
/* Move a phob between phoblists: unlink it from the list recorded at +0x184 if it no longer belongs there, then push it onto getPhobList's list for its position/radius. */ void relinkPhobList(void *phob) {
    struct MutablePhob {
        float _0x0[11];
        float boundRadius;    /* at 0x2C: bounding radius */
        float _0x30[12];
        float position[3];    /* at 0x60: world X, Y, Z (matrix translation) */
        char _0x6C[0x118];
        unsigned int phobList; /* at 0x184: phoblist head this phob is in */
    };
    struct MutablePhob *self = (struct MutablePhob *)phob;
    unsigned int list = getPhobList(self->position, self->boundRadius);
    unsigned int oldList = self->phobList;
    if (list != oldList) {
        if (oldList != 0) removeFromPhobList(oldList, phob);
        self->phobList = list;
        if (list != 0) pushOntoPhobList(list, phob);
    }
}

#pragma dont_inline on
/* Byte-by-byte copy of count bytes from src to dst; the goto form keeps the original do/while codegen. */ void copyPhysicsBytes(unsigned char *dst, unsigned char *src, int count) {
    // Byte-by-byte copy of 'count' bytes from src to dst; the goto form keeps the original do/while codegen.
    goto check;
loop:
    *dst++ = *src++;
check:
    if (--count >= 0) goto loop;
}
#pragma dont_inline reset

extern void fn_8017A028(void);
extern float lbl_80561BDC;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_8017D160(void *arg0, unsigned char *arg1, unsigned char *arg2, int *arg3, int *arg4, float farg0) {
    float first[3];
    float second[3];
    float scale;
    float dz;
    float dy;
    float sz;
    float dx;
    float sy;
    float out2;
    float sx;
    float out1;
    float out0;
    float dz2;
    float dy2;
    float dx2;
    float dys;
    float dxs;
    float sx2;
    float sx1;
    float sx0;
    float fx2;
    float fx1;
    float fx0;
    *(int *)((char *)arg0 + 0x1E4) = 0;
    fn_8017A028();
    copyPhysicsBytes((unsigned char *)first, arg1 + 0x14, 0xC);
    copyPhysicsBytes((unsigned char *)second, arg2 + 0x14, 0xC);
    sx0 = second[2];
    fx0 = first[2];
    sx1 = second[1];
    fx1 = first[1];
    sx2 = second[0];
    fx2 = first[0];
    dz = sx2 - fx2;
    dy = sx1 - fx1;
    sz = farg0 * dz;
    dx = sx0 - fx0;
    scale = lbl_80561BDC;
    sy = farg0 * dy;
    out2 = fx2 + sz;
    sx = farg0 * dx;
    out1 = fx1 + sy;
    *(float *)((char *)arg0 + 0x118) = out2;
    out0 = fx0 + sx;
    *(float *)((char *)arg0 + 0x11C) = out1;
    *(float *)((char *)arg0 + 0x120) = out0;
    dx2 = second[0] - first[0];
    *(float *)((char *)arg0 + 0x16C) = dx2;
    dxs = dx2 * scale;
    dy2 = second[1] - first[1];
    *(float *)((char *)arg0 + 0x170) = dy2;
    dys = dy2 * scale;
    dz2 = second[2] - first[2];
    *(float *)((char *)arg0 + 0x170) = dys;
    *(float *)((char *)arg0 + 0x16C) = dxs;
    *(float *)((char *)arg0 + 0x174) = dz2 * scale;
    *arg4 = 0x20;
    *arg3 = 0x20;
}
#pragma pop
/* Stores an object's rotation as three s16 angles at record+0x00 and its
   position (self+0x60) at record+0x08; returns the bytes written (0x14). */
extern void fn_8017A804();
/* Writes this object's transform into a 0x20-byte key record and returns that
   size: fn_8017A804 stores the rotation as three s16 angles at record+0x00 and
   the object position (self+0x60) at +0x08, and the object's current position
   (self+0x118, the vector fn_8017D160 interpolates) goes in at +0x14. */
int writeTransformKeyRecord(void *object, void *record) {
    fn_8017A804(object, record);
    *(float *)((char *)record + 0x14) = *(float *)((char *)object + 0x118);
    *(float *)((char *)record + 0x18) = *(float *)((char *)object + 0x11C);
    *(float *)((char *)record + 0x1C) = *(float *)((char *)object + 0x120);
    return 0x20;
}

#pragma dont_inline on
/* Non-inlined wrapper that applies a force at a world point to a body. */
/* Out-of-line wrapper: hands a body's world-space force and application point straight to applyForceAtPoint (kept separate so the physics helper is not inlined at each impact site). */ void applyForceAtPointWrapper(void *body, float *force, float *point) {
    applyForceAtPoint(body, force, point);
}
#pragma dont_inline reset

void initExtImpTabPool(int count) {
    /* Allocate storage for `count` ext_imp_tab entries (0x28 bytes each, named
       "ext_imp_tab") and construct the pool: capacity = count, used count = 0,
       entries built by constructNewArray with the no-op entry callback. */
    int (*create)(void *, void *, int, int, int) =
        (int (*)(void *, void *, int, int, int))constructNewArray;
    void *(*prepare)(void *, void *) = (void *(*)(void *, void *))operatorNewArray;
    gExtImpTabCapacity = count;
    gExtImpTabCount = 0;
    gExtImpTabPool = create(prepare((char *)(count * 0x28 + 0x10), lbl_80331CB8),
                            noopPoolEntryCallback, 0, 0x28, count);
}

/* No-op pool object destructor/constructor callback (empty). */
/* Empty no-op stub in the phob/physics module; no callers found in this build. */ void noopPoolEntryCallback(void) {
}

/**
 * Destroys the ext_imp_tab pool created by initExtImpTabPool: reset its allocation
 * count and capacity, then free the backing storage (pointing one 0x10-byte
 * heap header before the entry array).
 */
/* Destroy the ext_imp_tab pool created by initExtImpTabPool: reset count/capacity and free the backing storage (0x10 bytes of heap header before the entry array). */ void destroyExtImpTabPool(void) {
    int storage = gExtImpTabPool;
    gExtImpTabCount = 0;
    gExtImpTabCapacity = 0;
    if (storage != 0) freeHeapBlock((char*)storage - 0x10);
}

/* Unreferenced empty stub (single blr) in the phob/physics unit, between destroyExtImpTabPool and getTransformKeyRecordSize. */ void noopStub8017D358(void) {

}

/* Vtable accessor: returns the fixed 0x20-byte size of the transform key record
 * written by the sibling fn_8017D160/writeTransformKeyRecord record writers. */
/* Vtable accessor returning the fixed 0x20-byte size of the transform key record written by the record writers. */ int getTransformKeyRecordSize(void) {
    return 0x20;
}

/* Vtable query stub: always answers 1 (true/enabled) in this build. */
/* Vtable query stub that always answers 1 (enabled/true) in this build. */ unsigned int alwaysEnabledQueryStub(void) {
    return 1;
}

/* Empty no-op stub (no operation). */
/* Unreferenced empty stub (single blr) in the phob/physics unit. */ void noopStub8017D36C(void) {

}

