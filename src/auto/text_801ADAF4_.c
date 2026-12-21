// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern s32 operatorNew(s32, void *);
extern void fn_80128668(void *);
extern void *sNodeListHead;
extern char lbl_8033596C[];
extern void *lbl_8055A8B8;
extern const f32 floatZeroPointZero;
extern const f32 lbl_8056254C;
extern const f32 lbl_80562550;

extern s32 raycastQuery(void *, void *, void *, s32 *);
extern f32 PSVECDotProduct(const f32 *, const f32 *);
extern f32 PSVECMag(const f32 *);
extern void PSVECNormalize(const f32 *, f32 *);
extern void velocityAtPoint(void *, f32 *, f32 *);
extern f32 fn_8019DF88(void *, f32 *, void *, f32 *, f32 *, f32, f32);
extern void applyExternalImpulse(void *, s32, s32, f32 *, f32 *, s32, s32, s32, f32);
extern void Abend_Log(void *, s32, ...);
extern char s_hitCornerFmt[];
extern s32 gFrameCount;
extern const f32 s_floatEpsilon[];
extern const f32 floatZeroPointOneFive, floatNegativeOne, floatZeroPointTwo, s_nodeDragMix, s_nodeAccMax, s_floatOnePointZero, s_torqueMix, s_accMix, s_forceFloor, s_impulseFloor;
#define F(p, o) (*(f32 *)((u8 *)(p) + (o)))

/* Vehicle physics node and vehicle rigid body, used by updateVehicleNodeForces. */
typedef struct VehicleNode {
    void *next;       /* +0x00: next node in the vehicle's node list */
    f32 pos[3];       /* +0x04: node position offset in vehicle space */
    f32 forceScale;   /* +0x10: scales contact distance into normal force */
    f32 limitScale;   /* +0x14: scales force magnitude into the drag clamp limit */
    f32 spin;         /* +0x18: spin rate that biases the normal force */
    f32 acc[3];       /* +0x1C: acceleration accumulated across updates */
} VehicleNode;

typedef struct VehicleBody {
    void **vtbl;        /* +0x00 */
    u8 pad4[0xC];
    s32 id;             /* +0x10: 4-char type id; 0x50434152 = "PCAR" (player car) */
    s32 unk_0x14;       /* +0x14 */
    u8 pad18[0xC];
    s32 unk_0x24;       /* +0x24 */
    u8 pad28[0x14];
    f32 mtx[9];         /* +0x3C: orientation matrix */
    f32 org[3];         /* +0x60: world-space origin */
    u8 rayCtx[0x68];    /* +0x6C: raycast context for raycastQuery */
    f32 mass;           /* +0xD4: mass parameter (1/mass in the contact solver) */
    u8 padD8[0x70];
    u8 inertiaMtx[1];   /* +0x148: inertia matrix for the contact solver */
} VehicleBody;

static inline void xf_mtx(f32 *out, f32 *in, const f32 *m) {
    if (out == in) {
        f32 m8, m5, m2, m7, m4, m1, m6, m3, m0;
        f32 z, y, x;
        m3 = m[3]; m4 = m[4]; m5 = m[5];
        m0 = m[0]; m1 = m[1]; m2 = m[2];
        m6 = m[6]; m7 = m[7]; m8 = m[8];
        x = in[0]; y = in[1]; z = in[2];
        out[0] = z * m6 + (x * m0 + y * m3);
        out[1] = z * m7 + (x * m1 + y * m4);
        out[2] = z * m8 + (x * m2 + y * m5);
    } else {
        {
            f32 m3 = m[3];
            f32 m0 = m[0];
            f32 m6 = m[6];
            out[0] = in[2] * m6 + (in[0] * m0 + in[1] * m3);
        }
        {
            f32 m4 = m[4];
            f32 m1 = m[1];
            f32 m7 = m[7];
            out[1] = in[2] * m7 + (in[0] * m1 + in[1] * m4);
        }
        {
            f32 m5 = m[5];
            f32 m2 = m[2];
            f32 m8 = m[8];
            out[2] = in[2] * m8 + (in[0] * m2 + in[1] * m5);
        }
    }
}

static inline void xf(f32 *out, f32 *in, u8 *m) {
    if (out == in) {
        f32 y = in[1], x = in[0], z = in[2];
        f32 o0 = z * F(m, 0x54) + (x * F(m, 0x3C) + y * F(m, 0x48));
        f32 o1 = z * F(m, 0x58) + (x * F(m, 0x40) + y * F(m, 0x4C));
        f32 o2 = z * F(m, 0x5C) + (x * F(m, 0x44) + y * F(m, 0x50));
        out[0] = o0;
        out[1] = o1;
        out[2] = o2;
    } else {
        out[0] = in[2] * F(m, 0x54) + (in[0] * F(m, 0x3C) + in[1] * F(m, 0x48));
        out[1] = in[2] * F(m, 0x58) + (in[0] * F(m, 0x40) + in[1] * F(m, 0x4C));
        out[2] = in[2] * F(m, 0x5C) + (in[0] * F(m, 0x44) + in[1] * F(m, 0x50));
    }
}

extern void deactivateObstacle(void **);
/* Calls deactivateObstacle on the owning object, recovered from an embedded sub-object pointer by subtracting 0x23C;
 * deactivateObstacle invokes the virtual d2() method and clears the owner's active flag (+0x220). */
/* Recover the obstacle owner from its embedded sub-object pointer (-0x23C) and deactivate it. */ void deactivateObstacleThunk(void *embeddedSubObject) {
    deactivateObstacle((void **)((u8 *)embeddedSubObject - 0x23C));
}

extern void setObstacleTransformAndActivate(void **);
/* Notifier trampoline: recover the obstacle owner from its +0x23C sub-object pointer and
 * run setObstacleTransformAndActivate on it. */
void activateObstacleViaNotifier(void *subObject) {
    setObstacleTransformAndActivate((void **)((u8 *)subObject - 0x23C));
}

extern void postObstacleHitEvent(void **);
/* Calls postObstacleHitEvent on the owning object, recovered from an embedded sub-object pointer by subtracting 0x23C. */
/* Recover the obstacle owner from its embedded sub-object pointer (-0x23C) and post its hit event. */ void postObstacleHitEventThunk(void *embeddedSubObject) {
    postObstacleHitEvent((void **)((u8 *)embeddedSubObject - 0x23C));
}

extern void setObstacleActive(void **);
/* Notifier trampoline: recover the obstacle owner from its +0x23C sub-object and call
 * setObstacleActive on it (dispatches the default event table, or clears the +0x220 flag). */
void setObstacleActiveThunk(void *subObject) {
    setObstacleActive((void **)((u8 *)subObject - 0x23C));
}

extern void getObstacleActiveFlag(void **);
/* Forwards to getObstacleActiveFlag, which reads the owning object's active flag (+0x220); the owner is recovered from a sub-object pointer by subtracting 0x23C. */
/* Recover the obstacle owner from its embedded sub-object pointer (-0x23C) and read its active flag. */ void isObstacleActiveThunk(void *embeddedSubObject) {
    getObstacleActiveFlag((void **)((u8 *)embeddedSubObject - 0x23C));
}

extern void getObstacleShortAt6C(void **);
/* Notifier trampoline: recover the obstacle owner from its +0x23C sub-object and forward to
 * getObstacleShortAt6C (the signed 16-bit field at +0x6C). */
void getObstacleShortThunk(void *subObject) {
    getObstacleShortAt6C((void **)((u8 *)subObject - 0x23C));
}

extern void getObstacleVelocity(void **);
/* Notifier trampoline: recover the obstacle owner from its +0x23C sub-object and forward to
 * the getter for its +0x118 velocity vector (paired with the +0x124 vector). */
void getObstacleVelocityThunk(void *subObject) {
    getObstacleVelocity((void **)((u8 *)subObject - 0x23C));
}

extern void getObstaclePositionPtr(void **);
/* Returns a pointer to the owning object's position/origin vector at +0x60; the owner is recovered from an embedded sub-object pointer by subtracting 0x23C. */
void getObstaclePositionThunk(void *subObject) {
    getObstaclePositionPtr((void **)((u8 *)subObject - 0x23C));
}

extern void setDynoAttrUnknown(void **);
/* Forwards to setDynoAttrUnknown, which notifies the interface object held at +0x240; the owner is recovered from a sub-object pointer by subtracting 0x23C. */
/* Vtable thunk: recover the obstacle owner from the sub-object pointer (-0x23C) and set its dyno attribute to "unknown". */ void setDynoAttrUnknownThunk(void *obstacle) {
    setDynoAttrUnknown((void **)((u8 *)obstacle - 0x23C));
}

extern void getObstacleNotifier(void **);
/* Thunk for the obstacle notifier slot: recovers the owning obstacle from a sub-object
   pointer (minus 0x23C) and returns its notifier interface at +0x240. */
void getObstacleNotifierThunk(void *subObject) {
    getObstacleNotifier((void **)((u8 *)subObject - 0x23C));
}

#pragma processor 750
#pragma scheduling 603
#pragma cplusplus on
extern "C" void updateVehicleNodeForces(VehicleNode *node, VehicleBody *veh) {
    /* Per-frame contact/wake force between the vehicle and one attached node:
     * skip nodes above the vehicle's Y plane, raycast down from the node's
     * world position, mix the vehicle's point velocity into the node's
     * accumulated acceleration, push the resulting normal + drag force through
     * the vehicle's vtable, and apply the contact reaction impulse back to the
     * vehicle (logging "hit corner" for the player car). */
    struct ObjVtbl {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void applyForceAtPoint(f32 *, f32 *, s32, s32);
    };
    struct Vec { f32 x, y, z; };
    Vec hitPoint, normal, worldPos, delta, pointVel, tangentVel, force, dragForce, impulseVec;
    s32 hitFlag;
    s32 rayHit;
    f32 dist, velDotNormal, accMag, scale, forceLimit, rawForce;
    f32 *localPos = node->pos;
    {
        f32 x, m1, m7, y, m4;
        m4 = F(veh, 0x4C);
        m1 = F(veh, 0x40);
        m7 = F(veh, 0x58);
        y = localPos[1];
        x = localPos[0];
        if (localPos[2] * m7 + (x * m1 + y * m4) > floatZeroPointZero) {
            return;
        }
    }
    xf_mtx(&worldPos.x, node->pos, veh->mtx);
    worldPos.x += veh->org[0];
    worldPos.y += veh->org[1];
    worldPos.z += veh->org[2];
    dist = floatZeroPointZero;
    hitFlag = 0;
    rayHit = ((s32 (*)(void *, void *, void *, s32 *, f32, f32))raycastQuery)(veh->rayCtx, &hitPoint.x, &normal.x, &hitFlag, worldPos.x, worldPos.z);
    if (rayHit) {
        delta.x = hitPoint.x - worldPos.x;
        delta.y = hitPoint.y - worldPos.y;
        delta.z = hitPoint.z - worldPos.z;
        dist = PSVECDotProduct(&delta.x, &normal.x);
    }
    if (!rayHit || dist > floatZeroPointOneFive) {
        normal.x = worldPos.x - veh->org[0];
        normal.y = worldPos.y - veh->org[1];
        normal.z = worldPos.z - veh->org[2];
        PSVECNormalize(&normal.x, &normal.x);
        normal.x *= floatNegativeOne;
        normal.y *= floatNegativeOne;
        normal.z *= floatNegativeOne;
        dist = floatZeroPointTwo;
    }
    if (dist > floatZeroPointZero) {
        velocityAtPoint(veh, &pointVel.x, &worldPos.x);
        velDotNormal = PSVECDotProduct(&pointVel.x, &normal.x);
        {
            f32 ndot = -velDotNormal;
            tangentVel.x = pointVel.x + normal.x * ndot;
            tangentVel.y = pointVel.y + normal.y * ndot;
            tangentVel.z = pointVel.z + normal.z * ndot;
            node->acc[0] += tangentVel.x * s_nodeDragMix;
            node->acc[1] += tangentVel.y * s_nodeDragMix;
            node->acc[2] += tangentVel.z * s_nodeDragMix;
        }
        accMag = PSVECMag(node->acc);
        if (accMag > s_nodeAccMax) {
            scale = s_nodeAccMax / accMag;
            node->acc[0] *= scale;
            node->acc[1] *= scale;
            node->acc[2] *= scale;
        }
        if ((f32)__fabs(node->spin) <= s_floatEpsilon[0]) {
            f32 sg = (velDotNormal < floatZeroPointZero) ? s_floatOnePointZero : floatZeroPointTwo;
            rawForce = dist * node->forceScale;
            accMag = rawForce * sg;
        } else {
            rawForce = dist * node->forceScale - velDotNormal * node->spin;
            accMag = floatZeroPointZero;
            accMag = (accMag > rawForce) ? accMag : rawForce;
        }
        force.x = normal.x * accMag;
        force.y = normal.y * accMag;
        force.z = normal.z * accMag;
        {
            f32 s1 = veh->mass;
            s1 = s_torqueMix * s1;
            f32 s2 = s_accMix * ((dragForce.x = tangentVel.x * s1, dragForce.y = tangentVel.y * s1, dragForce.z = tangentVel.z * s1), veh->mass);
            dragForce.x += node->acc[0] * s2;
            dragForce.y += node->acc[1] * s2;
            dragForce.z += node->acc[2] * s2;
        }
        scale = PSVECMag(&dragForce.x);
        forceLimit = accMag * node->limitScale;
        forceLimit = (forceLimit > s_forceFloor) ? forceLimit : s_forceFloor;
        if (scale > forceLimit) {
            scale = forceLimit / scale;
            dragForce.x *= scale;
            dragForce.y *= scale;
            dragForce.z *= scale;
        }
        force.x += dragForce.x;
        force.y += dragForce.y;
        force.z += dragForce.z;
        ((ObjVtbl *)veh)->applyForceAtPoint(&force.x, &worldPos.x, hitFlag, 0);
        scale = fn_8019DF88(veh->org, &pointVel.x, veh->inertiaMtx, &worldPos.x, &normal.x, veh->mass, floatZeroPointZero);
        if (scale > floatZeroPointZero) {
            impulseVec.x = normal.x * scale;
            impulseVec.y = normal.y * scale;
            impulseVec.z = normal.z * scale;
            rayHit = veh->unk_0x24 > 0 ? veh->unk_0x14 : 0;
            scale = s_impulseFloor > dist ? s_impulseFloor : dist;
            applyExternalImpulse(veh, rayHit, 0, &impulseVec.x, &worldPos.x, hitFlag, 0, 0, scale);
            if (veh->id == 0x50434152) {
                Abend_Log(s_hitCornerFmt, gFrameCount, worldPos.x, worldPos.y, worldPos.z);
            }
        }
    } else {
        node->acc[0] = floatZeroPointZero;
        node->acc[1] = floatZeroPointZero;
        node->acc[2] = floatZeroPointZero;
    }
}
#pragma cplusplus off
/* Zero the 3-component acceleration (acc) vector at +0x1C..+0x24 of an entity. */
/* Zero the 3-component acceleration (acc) vector at +0x1C..+0x24 of a phob entity. */ void resetPhobAcceleration(void *obj) {
    struct { f32 x; f32 y; f32 z; } zeroVec;
    zeroVec.x = floatZeroPointZero;
    zeroVec.y = floatZeroPointZero;
    zeroVec.z = floatZeroPointZero;
    *(f32 *)((u8 *)obj + 0x1C) = zeroVec.x;
    *(f32 *)((u8 *)obj + 0x20) = zeroVec.y;
    *(f32 *)((u8 *)obj + 0x24) = zeroVec.z;
}

   #pragma scheduling invalid_target
 #pragma ctrloop on
void *fn_801AE180(void) {
    s32 temp_r12, temp_r3, temp_r8_2, temp_r9, var_r4, var_r5, var_r5_2, var_r8;
    u32 temp_r11;
    void **temp_r31;
    void *temp_r3_2, *temp_r5;
    u8 *temp_r3_3, *temp_r5_2, *temp_r7, *temp_r8, *var_r6;

    temp_r31 = sNodeListHead;
    temp_r3_2 = *temp_r31;
    if ((temp_r3_2 == 0) || (*(s32 *)((u8 *)temp_r3_2 + 4) == 0x40)) {
        temp_r3_3 = (u8 *)operatorNew(0xA08, *(void **)((u8 *)temp_r31 + 4));
        if (temp_r3_3 != 0) {
            var_r6 = temp_r3_3 + 0x30;
            temp_r5_2 = temp_r3_3 + 0xA08;
            F(temp_r3_3, 0xC) = floatZeroPointZero; F(temp_r3_3, 0x10) = floatZeroPointZero;
            F(temp_r3_3, 0x14) = floatZeroPointZero; F(temp_r3_3, 0x18) = lbl_8056254C;
            F(temp_r3_3, 0x1C) = lbl_80562550; F(temp_r3_3, 0x20) = floatZeroPointZero;
            F(temp_r3_3, 0x24) = floatZeroPointZero; F(temp_r3_3, 0x28) = floatZeroPointZero;
            F(temp_r3_3, 0x2C) = floatZeroPointZero; *(s32 *)(temp_r3_3 + 8) = 0;
            if (var_r6 < temp_r5_2) {
                temp_r8 = temp_r3_3 + 0x30;
                temp_r9 = temp_r5_2 - temp_r8;
                temp_r11 = (temp_r9 + 0x27) / 40;
                temp_r12 = temp_r11 + 1;
                temp_r7 = temp_r3_3 + 0x8C8;
                if (temp_r12 > 8) {
                    var_r4 = 0; var_r5 = 0;
                    if (temp_r7 <= temp_r5_2) {
                        var_r8 = 1;
                        if (!(temp_r9 & 0x80000000) && ((temp_r9 + 0x27) & 0x80000000)) var_r8 = 0;
                        if (var_r8 != 0) var_r5 = 1;
                    }
                    if (var_r5 != 0) {
                        temp_r8_2 = temp_r11 & 0x80000000;
                        var_r5_2 = 1;
                        if ((temp_r8_2 == 0) && (temp_r8_2 != (s32)(temp_r12 & 0x80000000))) var_r5_2 = 0;
                        if (var_r5_2 != 0) var_r4 = 1;
                    }
                    if (var_r4 != 0) {
                        for (; var_r6 < temp_r7; var_r6 += 0x140) {
                            F(var_r6,4)=floatZeroPointZero; F(var_r6,8)=floatZeroPointZero; F(var_r6,0xC)=floatZeroPointZero;
                            F(var_r6,0x10)=lbl_8056254C; F(var_r6,0x14)=lbl_80562550; F(var_r6,0x18)=floatZeroPointZero;
                            F(var_r6,0x1C)=floatZeroPointZero; F(var_r6,0x20)=floatZeroPointZero; F(var_r6,0x24)=floatZeroPointZero;
                            *(s32 *)(var_r6+0)=0;
                            F(var_r6,0x2C)=floatZeroPointZero; F(var_r6,0x30)=floatZeroPointZero; F(var_r6,0x34)=floatZeroPointZero;
                            F(var_r6,0x38)=lbl_8056254C; F(var_r6,0x3C)=lbl_80562550; F(var_r6,0x40)=floatZeroPointZero;
                            F(var_r6,0x44)=floatZeroPointZero; F(var_r6,0x48)=floatZeroPointZero; F(var_r6,0x4C)=floatZeroPointZero;
                            *(s32 *)(var_r6+0x28)=0;
                            F(var_r6,0x54)=floatZeroPointZero; F(var_r6,0x58)=floatZeroPointZero; F(var_r6,0x5C)=floatZeroPointZero;
                            F(var_r6,0x60)=lbl_8056254C; F(var_r6,0x64)=lbl_80562550; F(var_r6,0x68)=floatZeroPointZero;
                            F(var_r6,0x6C)=floatZeroPointZero; F(var_r6,0x70)=floatZeroPointZero; F(var_r6,0x74)=floatZeroPointZero;
                            *(s32 *)(var_r6+0x50)=0;
                            F(var_r6,0x7C)=floatZeroPointZero; F(var_r6,0x80)=floatZeroPointZero; F(var_r6,0x84)=floatZeroPointZero;
                            F(var_r6,0x88)=lbl_8056254C; F(var_r6,0x8C)=lbl_80562550; F(var_r6,0x90)=floatZeroPointZero;
                            F(var_r6,0x94)=floatZeroPointZero; F(var_r6,0x98)=floatZeroPointZero; F(var_r6,0x9C)=floatZeroPointZero;
                            *(s32 *)(var_r6+0x78)=0;
                            F(var_r6,0xA4)=floatZeroPointZero; F(var_r6,0xA8)=floatZeroPointZero; F(var_r6,0xAC)=floatZeroPointZero;
                            F(var_r6,0xB0)=lbl_8056254C; F(var_r6,0xB4)=lbl_80562550; F(var_r6,0xB8)=floatZeroPointZero;
                            F(var_r6,0xBC)=floatZeroPointZero; F(var_r6,0xC0)=floatZeroPointZero; F(var_r6,0xC4)=floatZeroPointZero;
                            *(s32 *)(var_r6+0xA0)=0;
                            F(var_r6,0xCC)=floatZeroPointZero; F(var_r6,0xD0)=floatZeroPointZero; F(var_r6,0xD4)=floatZeroPointZero;
                            F(var_r6,0xD8)=lbl_8056254C; F(var_r6,0xDC)=lbl_80562550; F(var_r6,0xE0)=floatZeroPointZero;
                            F(var_r6,0xE4)=floatZeroPointZero; F(var_r6,0xE8)=floatZeroPointZero; F(var_r6,0xEC)=floatZeroPointZero;
                            *(s32 *)(var_r6+0xC8)=0;
                            F(var_r6,0xF4)=floatZeroPointZero; F(var_r6,0xF8)=floatZeroPointZero; F(var_r6,0xFC)=floatZeroPointZero;
                            F(var_r6,0x100)=lbl_8056254C; F(var_r6,0x104)=lbl_80562550; F(var_r6,0x108)=floatZeroPointZero;
                            F(var_r6,0x10C)=floatZeroPointZero; F(var_r6,0x110)=floatZeroPointZero; F(var_r6,0x114)=floatZeroPointZero;
                            *(s32 *)(var_r6+0xF0)=0;
                            F(var_r6,0x11C)=floatZeroPointZero; F(var_r6,0x120)=floatZeroPointZero; F(var_r6,0x124)=floatZeroPointZero;
                            F(var_r6,0x128)=lbl_8056254C; F(var_r6,0x12C)=lbl_80562550; F(var_r6,0x130)=floatZeroPointZero;
                            F(var_r6,0x134)=floatZeroPointZero; F(var_r6,0x138)=floatZeroPointZero; F(var_r6,0x13C)=floatZeroPointZero;
                            *(s32 *)(var_r6+0x118)=0;
                        }
                    }
                }
                {
                    u32 n = ((u32)(temp_r5_2 - var_r6) + 0x27) / 0x28;
#pragma ctrloop on
                    do {
                        F(var_r6,4)=floatZeroPointZero; F(var_r6,8)=floatZeroPointZero; F(var_r6,0xC)=floatZeroPointZero;
                        F(var_r6,0x10)=lbl_8056254C; F(var_r6,0x14)=lbl_80562550; F(var_r6,0x18)=floatZeroPointZero;
                        F(var_r6,0x1C)=floatZeroPointZero; F(var_r6,0x20)=floatZeroPointZero; F(var_r6,0x24)=floatZeroPointZero;
                        *(s32 *)(var_r6+0)=0;
                        var_r6 += 0x28;
                    } while (--n != 0);
#pragma ctrloop reset
                }
            }
            *(s32 *)(temp_r3_3+4) = 0;
            *(void **)temp_r3_3 = 0;
        }
        *(void **)temp_r3_3 = *temp_r31;
        *temp_r31 = temp_r3_3;
    }
    temp_r5 = *temp_r31;
    temp_r3 = *(s32 *)((u8 *)temp_r5 + 4);
    *(s32 *)((u8 *)temp_r5 + 4) = temp_r3 + 1;
    return (u8 *)temp_r5 + temp_r3 * 0x28 + 8;
}
 #pragma ctrloop reset
 #pragma scheduling on
void fn_801AE4C4(void) {
    void *result = (void *)operatorNew(8, &lbl_8033596C);
    if (result != NULL) {
        *(s32 *)result = 0;
        *(void **)((u8 *)result + 4) = &lbl_8055A8B8;
        sNodeListHead = result;
    }
}

#pragma scheduling off
/* Frees all nodes in the singly linked list whose head is stored in sNodeListHead,
 * then frees the list head and clears the global pointer. */
/* Frees every node in the singly linked list headed by sNodeListHead, frees the head, and clears the global pointer. */ void freeNodeList(void) {
    struct { void *listHead; void *nextNode; void *node; } locals;
    locals.listHead = sNodeListHead;
    if (locals.listHead != 0) {
        while ((locals.node = *(void *volatile *)locals.listHead) != 0) {
            locals.nextNode = *(void **)locals.node;
            fn_80128668(locals.node);
            *(void *volatile *)locals.listHead = locals.nextNode;
        }
        fn_80128668(locals.listHead);
    }
    sNodeListHead = 0;
}
#pragma scheduling on
