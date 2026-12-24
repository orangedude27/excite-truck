// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;
typedef struct Vec {
    f32 x, y, z;
} Vec;
typedef struct Mat3x3 {
    Vec a, b, c;
} Mat3x3;
typedef struct Transform {
    Vec a, b, c, d;
} Transform;
typedef struct Car {
    char pad0[4];
    s32 state;
    char pad8[0x74];
    Vec v7C;
    char pad88[0x34];
    f32 unkBC;
    s32 mC0[6];
    Vec vD8;
    Vec vE4;
    s32 mF0[6];
    Vec v108;
    Vec v114;
    char pad120[0xC];
    Vec v12C;
    char pad138[4];
    f32 unk13C;
    void *sub;
    char pad144[0x54];
    f32 unk198;
    f32 unk19C;
} Car;
extern f32 floatZeroConst;
extern f32 lbl_80563E8C;
extern f32 lbl_80563E90;
extern f32 lbl_80563E94;
extern f32 lbl_80563E98;
extern f32 lbl_80563E9C;
extern f32 lbl_80563EA0;
extern double lbl_80563EB0;
extern s32 gCameraShakeProfile[];
extern s32 isGroundItemTypeAllowed(s32);
extern f32 QueryGroundHeightAtXZ(void *, f32, f32);
extern s32 raycastGroundDown(Vec *, f32 *, s32, s32, s32, f32, f32);
extern f32 Camera_GetTimer(s32);
extern f32 cameraPitchCurveTable[];
extern f32 cameraPitchLimit;
extern f32 pitchCosScaleQuarter;
extern f32 floatOneConst;
extern f32 sCameraScaleType6;
extern f32 sCameraScaleTypeDefault;
extern f32 lbl_80563E50;
extern f32 lbl_80563E54;
extern f32 lbl_80563E58;
extern f32 sCurrentGameTime;
extern f32 lbl_80563E4C;
extern f32 lbl_80563E6C;
extern f32 lbl_80563E70;
extern f32 lbl_80563E74;
extern f32 lbl_80563E84;
extern f32 lbl_80563E88;
extern f32 lbl_80563EA8;
extern f32 lbl_80563EB8;
extern f32 lbl_80563EBC;
extern f32 lbl_80563EC0;
extern f32 lbl_80563EC4;
extern f32 lbl_80563EC8;
extern f32 lbl_80563ECC;
extern f32 lbl_80563ED0;
extern f32 lbl_80563ED4;
extern f32 lbl_80563ED8;
extern f32 lbl_80563EDC;
extern f32 lbl_80563EE0;
extern f32 lbl_80563EE4;
extern f32 lbl_80563EE8;
f32 PSVECDotProduct(const Vec *, const Vec *);
f32 PSVECMag(const Vec *);
s32 fn_801EA03C(void *, void *);
void fn_8026E870(Vec *, Vec *, void *, Vec *);
void fn_8026EF48(void *, void *, void *, f32);
extern f32 selectCameraPitch(void *);
extern s32 getActiveRacerCount(void);
extern double cos(double);
extern double atan(double);
extern double __ieee754_tan(f32);
extern void updateCarChaseCamera();
extern f32 getCameraPitchForMode(s32, void *, f32);

#pragma push
#pragma dont_inline on
extern f32 lbl_80563E34;
extern void PSVECCrossProduct(const Vec *, const Vec *, Vec *);
extern void PSVECNormalize(const Vec *, Vec *);
#pragma push
#pragma dont_inline on
#pragma processor 750
void fn_8026E870(Vec *__restrict arg0, Vec *__restrict arg1, void *arg2, Vec *arg3) {
    struct Output {
        unsigned char pad[0x58];
        Vec side;
        Vec up;
        Vec forward;
        Vec position;
    };
    Vec delta;
    struct Output *out = (struct Output *)arg2;
    Vec up;
    Vec forward;
    Vec side;
    f32 dot;
    f32 px, py, pz;
    f32 qx, qy, qz;
    f32 dx;
    f32 sideX, sideY, sideZ;
    f32 upX, upY, upZ;

    f32 eps;

    out->position.x = arg0->x;
    out->position.y = arg0->y;
    out->position.z = arg0->z;
    delta.x = arg1->x - out->position.x;
    delta.y = arg1->y - out->position.y;
    delta.z = arg1->z - out->position.z;
    dot = PSVECDotProduct(&delta, &delta);
    if (dot < 1.0f) return;
    eps = lbl_80563E34;
    if (eps > (f32)__fabs((double)delta.x)) {
        if (eps > (f32)__fabs((double)delta.z)) {
            return;
        }
    }
    out->forward.x = delta.x;
    out->forward.y = delta.y;
    out->forward.z = delta.z;
    PSVECCrossProduct(arg3, &out->forward, &out->side);
    PSVECCrossProduct(&out->forward, &out->side, &out->up);
    sideZ = out->side.z;
    sideY = out->side.y;
    sideX = out->side.x;
    side.x = sideX;
    side.y = sideY;
    side.z = sideZ;
    upZ = out->forward.z;
    upY = out->forward.y;
    upX = out->forward.x;
    up.x = upX;
    up.y = upY;
    up.z = upZ;
    PSVECCrossProduct(&up, &side, &forward);
    PSVECNormalize(&side, &side);
    PSVECNormalize(&forward, &forward);
    PSVECCrossProduct(&side, &forward, &up);
    out->side.x = side.x;
    out->side.y = side.y;
    out->side.z = side.z;
    out->up.x = forward.x;
    out->up.y = forward.y;
    out->up.z = forward.z;
    out->forward.x = up.x;
    out->forward.y = up.y;
    out->forward.z = up.z;
}
#pragma processor reset
#pragma scheduling invalid_target
/* Return 1 when cameraMode is one of the supported camera modes {4, 5, 6, 8, 23}, else 0. */ int isSupportedCameraMode(int cameraMode) {
    /* Nonzero if mode is one of the supported values {4, 5, 6, 8, 23}:
       the bit at index mode-4 is set in the mask 0x80017. */
    unsigned int bitIndex = cameraMode - 4;
    int isSupported = 0;
    if (bitIndex > 0x13)
        goto done;
    if (!((1U << bitIndex) & 0x80017))
        goto done;
    isSupported = 1;
done:
    return isSupported;
}
#pragma scheduling on

#pragma push
#pragma dont_inline on
/* Returns a factor for the given type id: 3.7 for type 6, 1.0 for type 7, and 1.9 for types 4, 8, or any other type. */
/* Camera scale factor per mode: 3.7 for mode 6, 1.0 for mode 7, 1.9 for modes 4/8 and any other mode. */ f32 getCameraScaleForMode(s32 cameraMode) {
    switch (cameraMode) {
    case 6:
        return sCameraScaleType6;
    case 8:
    case 4:
        return sCameraScaleTypeDefault;
    case 7:
        return floatOneConst;
    default:
        return sCameraScaleTypeDefault;
    }
}

extern f32 lbl_80563E40, lbl_80563E44, lbl_80563E48, lbl_80563E4C;
#pragma push
#pragma optimize_for_size on
f32 getCameraPitchForMode(s32 arg0, void *arg1, f32 farg0) {
    f32 value;
    switch (arg0) {
    case 4:
        return lbl_80563E40;
    case 5:
        return lbl_80563E44;
    case 6:
        return lbl_80563E48;
    case 7:
        return lbl_80563E44;
    case 8:
        return lbl_80563E40;
    case 9:
        return lbl_80563E40;
    case 10:
        return lbl_80563E40;
    case 11:
        return lbl_80563E40;
    case 12:
        return lbl_80563E40;
    case 13:
        return lbl_80563E40;
    case 14:
        return lbl_80563E40;
    case 15:
        return lbl_80563E40;
    case 16:
        return lbl_80563E40;
    case 17:
        return lbl_80563E40;
    case 18:
        return lbl_80563E40;
    case 19:
        return lbl_80563E40;
    case 20:
        return lbl_80563E40;
    case 21:
        return lbl_80563E40;
    case 22:
        return lbl_80563E40;
    case 23:
        value = lbl_80563E48 + lbl_80563E4C * farg0;
        if (value < lbl_80563E40) {
            return value;
        }
        return lbl_80563E40;
    default:
        return lbl_80563E40;
    }
}
#pragma pop

#pragma pop

#pragma push
#pragma processor 750
/* Camera pitch remap: while more than one racer is active (split-screen) the
 * stored pitch angle is warped through tan/atan so each player keeps a fair
 * view - 2 * atan(0.4 * tan(0.5 * angle)); with a single racer the angle is
 * returned unchanged. */
f32 adjustCameraPitchForSplitScreen(f32 angle) {
    f32 pitch;
    if (getActiveRacerCount() > 1) {
        pitch = lbl_80563E58 * (f32)atan(lbl_80563E54 * (f32)__ieee754_tan(angle * lbl_80563E50));
    } else {
        pitch = angle;
    }
    return pitch;
}
#pragma pop
extern f32 lbl_80563E5C;
extern f32 cameraPitchAngleB;
extern f32 cameraPitchAngleA;
extern f32 cameraPitchBlendBase;
extern f32 lbl_80563E60;
extern f32 lbl_80563E64;
extern f32 adjustCameraPitchForSplitScreen(f32);
extern int isPhysicsReady(void);
extern int isTipsOverlayShown(void);
extern void *getDeitySlotThunk(s32);
#pragma push
#pragma processor 750
#pragma cplusplus on
extern "C" f32 selectCameraPitch(void *__restrict camera) {
    /* Pick the camera pitch to use now: when the attached object's sub-object
     * angle (sub+0x258C) is insignificant use the stored angle A (cameraPitchAngleA),
     * otherwise angle B (cameraPitchAngleB), and map it through adjustCameraPitchForSplitScreen.  Also map
     * the interpolated angle cameraPitchBlendBase + t*(cameraPitchLimit-cameraPitchBlendBase) at
     * camera+0x13C.  A sub-object angle beyond half (0.5) sets an "elevated"
     * flag that biases the result back toward the stored value
     * (0.05/0.02-blended with the target at camera+0x194) or falls through to
     * the element-lookup path; state changes, mode flags or a missing element
     * take the plain stored value instead. */
    class Obj {
    public:
        virtual void dummy0();
        virtual void dummy1();
        virtual void *getMethod();
    };

    f32 interpolatedPitch;
    f32 pitch;
    f32 storedAngle;
    f32 blendBase;
    f32 angleDelta;
    f32 blend;
    int elevationAllowed;
    int elevated;

    char *attachedObj = *(char **)((char *)camera + 0x140);
    storedAngle = !(*(f32 *)(attachedObj + 0x258C) > 0.001f) ? cameraPitchAngleA : cameraPitchAngleB;
    pitch = adjustCameraPitchForSplitScreen(storedAngle);

    blendBase = cameraPitchBlendBase;
    angleDelta = cameraPitchLimit - blendBase;
    blend = *(f32 *)((char *)camera + 0x13C);
    interpolatedPitch = adjustCameraPitchForSplitScreen(blendBase + blend * angleDelta);

    attachedObj = *(char **)((char *)camera + 0x140);
    elevated = 0;
    elevationAllowed = 1;
    int angleSignificant = *(f32 *)(attachedObj + 0x258C) > 0.001f;
    if (!angleSignificant && *(u8 *)(attachedObj + 0x259C) == 0) {
        elevationAllowed = 0;
    }
    if (elevationAllowed != 0) {
        int aboveHalf = *(f32 *)(attachedObj + 0x25E0) > lbl_80563E50;
        if (aboveHalf != 0) {
            elevated = 1;
        }
    }

    if (*(s32 *)((char *)camera + 4) != *(s32 *)((char *)camera + 0x10)) {
        pitch = elevated ? pitch : interpolatedPitch;
    } else if (isPhysicsReady() != 0 || isTipsOverlayShown() != 0 || *(s32 *)(*(char **)((char *)camera + 0x140) + 0x2620) < 1) {
        pitch = *(f32 *)((char *)camera + 0x194);
    } else {
        if (elevated) {
            void *obj = getDeitySlotThunk(*(s32 *)(*(char **)((char *)camera + 0x140) + 0x1EC));
            void *res = ((Obj *)obj)->getMethod();
            if (*(s32 *)((char *)res + 0x24) != 1) {
                blendBase = *(f32 *)((char *)camera + 0x194);
                pitch = blendBase + lbl_80563E60 * (pitch - blendBase);
                goto end;
            }
        }
        blendBase = *(f32 *)((char *)camera + 0x194);
        pitch = blendBase + lbl_80563E64 * (interpolatedPitch - blendBase);
    }

end:
    return pitch;
}
#pragma cplusplus reset
#pragma pop

#pragma processor 750
/* Compute the value from selectCameraPitch for the given object and, when it exceeds
   the threshold, scale the in/out scalar by the cosine ratio of the two values. */
/* Return selectCameraPitch(object); if it exceeds cameraPitchLimit, scale *scalar by cos(pitch*0.25)/cos(limit*0.25). */ f32 scaleScalarByCameraPitch(void *object, f32 *scalar) {
    f32 denom;
    f32 value;

    value = selectCameraPitch(object);
    if (value > cameraPitchLimit) {
        denom = (f32)cos((double)(cameraPitchLimit * pitchCosScaleQuarter));
        *scalar *= (f32)cos((double)(value * pitchCosScaleQuarter)) / denom;
    }
    return value;
}
#pragma processor reset
extern f32 lbl_80563E7C;
extern f32 lbl_80563E80;
#pragma scheduling invalid_target
void fn_8026ED64(s32 *arg0, Vec *arg1, Vec *arg2, f32 farg0) {
    f32 *entry = cameraPitchCurveTable + (*arg0 * 4);
    f32 curve, curve2, t, blend, factor, a, b;
    volatile Vec delta;
    f32 temp;
    f32 temp2;
    curve = entry[3];
    if (curve < -1.0f) curve = -1.0f;
    else if (curve > floatOneConst) curve = floatOneConst;
    else if (curve > floatZeroConst) {
        a = lbl_80563E70 * curve; b = lbl_80563E74 * curve;
        a *= curve; b *= curve; a *= curve; curve = a + b;
    } else {
        a = lbl_80563E70 * curve; b = lbl_80563E74 * curve;
        a *= curve; b *= curve; a *= curve; curve = a - b;
    }
    t = (entry[1] - floatZeroConst) / lbl_80563E7C;
    if (floatOneConst < t) t = floatOneConst;
    else t = t;
    if (t > floatZeroConst) t = t;
    else t = floatZeroConst;
    temp = t * floatOneConst;
    factor = temp + floatZeroConst;
    factor = factor * curve;
    factor = lbl_80563E80 * factor;
    factor = farg0 * factor;
    arg1->y = arg1->y + factor;
    delta.x = (arg2->x - arg1->x); delta.y = (arg2->y - arg1->y); delta.z = (arg2->z - arg1->z);
    curve2 = entry[3];
    if (curve2 < -1.0f) curve2 = -1.0f;
    else if (curve2 > floatOneConst) curve2 = floatOneConst;
    else if (curve2 > floatZeroConst) {
        a = lbl_80563E70 * curve2; b = lbl_80563E74 * curve2;
        a *= curve2; b *= curve2; a *= curve2; temp2 = a + b; curve2 = temp2;
    } else {
        a = lbl_80563E70 * curve2; b = lbl_80563E74 * curve2;
        a *= curve2; b *= curve2; a *= curve2; curve2 = a - b;
    }
    blend = lbl_80563E6C - lbl_80563E50 * curve2;
    arg1->x = arg2->x + delta.x * blend;
    arg1->y = arg2->y + delta.y * blend;
    arg1->z = arg2->z + delta.z * blend;
}
#pragma push
#pragma use_lmw_stmw off
void fn_8026EF48(void *arg0, void *arg1, void *arg2, f32 farg0) {
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    Vec sp48;
    Vec sp3C;
    Vec sp30;
    Vec sp24;
    Vec sp18;
    f32 f31;
    f32 f30;
    f32 f29;
    f32 f28;
    f32 f27;
    f32 f26;
    f32 f4_1;
    f32 f4_2;
    f32 f4_3;
    f32 f4_4;
    f32 f4_5;
    f32 f3;
    f32 f2;
    f32 f1_1;
    f32 f1_2;
    f32 f1_3;
    f32 f1_4;
    f32 f1_5;
    f32 f1_6;
    f32 f0;
    void *sub;
    s32 flag;
    void *rec;
    f32 *entry;
    sub = *(void **)((char *)arg0 + 0x140);
    entry = cameraPitchCurveTable + (*(s32 *)arg0 * 4);
    if (isPhysicsReady() == 0) {
        flag = *(s32 *)((char *)sub + 0x2620) > 0;
        sp48 = *(Vec *)((char *)sub + 0x60);
        f30 = sp48.z;
        f31 = sp48.y;
        rec = (char *)sub + 0x6C;
        f29 = QueryGroundHeightAtXZ(rec, lbl_80563E84 + sp48.x, lbl_80563E84 + f30);
        sp3C.x = lbl_80563E84 + sp48.x;
        sp3C.y = f31;
        sp3C.z = lbl_80563E84 + f30;
        if (raycastGroundDown(&sp3C, &sp14, 0, 0, (s32)isGroundItemTypeAllowed, lbl_80563E84 + sp48.x, lbl_80563E84) != 0) {
            f29 = f29 > sp14 ? f29 : sp14;
        }
        f28 = QueryGroundHeightAtXZ(rec, sp48.x - lbl_80563E84, lbl_80563E84 + f30);
        sp30.x = sp48.x - lbl_80563E84;
        sp30.y = f31;
        sp30.z = lbl_80563E84 + f30;
        if (raycastGroundDown(&sp30, &sp10, 0, 0, (s32)isGroundItemTypeAllowed, sp48.x - lbl_80563E84, lbl_80563E84) != 0) {
            f28 = f28 > sp10 ? f28 : sp10;
        }
        f27 = QueryGroundHeightAtXZ(rec, sp48.x - lbl_80563E84, f30 - lbl_80563E84);
        sp24.x = sp48.x - lbl_80563E84;
        sp24.y = f31;
        sp24.z = f30 - lbl_80563E84;
        if (raycastGroundDown(&sp24, &spC, 0, 0, (s32)isGroundItemTypeAllowed, sp48.x - lbl_80563E84, lbl_80563E84) != 0) {
            f27 = f27 > spC ? f27 : spC;
        }
        f26 = QueryGroundHeightAtXZ(rec, lbl_80563E84 + sp48.x, f30 - lbl_80563E84);
        sp18.x = lbl_80563E84 + sp48.x;
        sp18.y = f31;
        sp18.z = f30 - lbl_80563E84;
        if (raycastGroundDown(&sp18, &sp8, 0, 0, (s32)isGroundItemTypeAllowed, lbl_80563E84 + sp48.x, lbl_80563E84) != 0) {
            f26 = f26 > sp8 ? f26 : sp8;
        }
        f2 = pitchCosScaleQuarter * ((f27 + f26) + f28 + f29);
        if (flag != 0) {
            entry[0] = f2 - sp48.y;
            entry[2] = floatZeroConst;
        } else {
            entry[2] = entry[2] + lbl_80563E88;
        }
        f4_1 = entry[0] + (sp48.y - f2);
        f0 = (entry[2] - floatZeroConst) / floatOneConst;
        f3 = floatOneConst;
        f3 = f3 < f0 ? f3 : f0;
        f3 = f3 > floatZeroConst ? f3 : floatZeroConst;
        f1_1 = lbl_80563E88 * (lbl_80563E8C + f3 * lbl_80563E90);
        if (flag) {
            f2 = lbl_80563E94;
        } else {
            f2 = lbl_80563E98;
        }
        if (f4_1 < entry[1]) {
            f0 = entry[1] - f2;
            f4_1 = f4_1 > f0 ? f4_1 : f0;
            entry[1] = f4_1;
        } else {
            f0 = entry[1] + f1_1;
            f4_1 = f4_1 < f0 ? f4_1 : f0;
            entry[1] = f4_1;
        }
        if ((f32)(unsigned int)(Camera_GetTimer(*(s32 *)((char *)sub + 0x1EC)) > floatZeroConst) != floatZeroConst) {
            f1_2 = lbl_80563E9C + entry[3];
            f1_3 = f1_2 < floatOneConst ? f1_2 : floatOneConst;
            entry[3] = f1_3;
        } else {
            f0 = entry[3] - lbl_80563EA0;
            f0 = f0 > floatZeroConst ? f0 : floatZeroConst;
            entry[3] = f0;
        }
    }
    f0 = entry[1];
    f2 = floatZeroConst;
    f2 = f2 > f0 ? f2 : f0;
    f3 = ((f32 *)gCameraShakeProfile)[3];
    f0 = lbl_80563EA8 + ((f32 *)gCameraShakeProfile)[2];
    f3 = f3 > f0 ? f3 : f0;
    f4_2 = floatOneConst;
    f1_4 = (f2 - ((f32 *)gCameraShakeProfile)[2]) / (f3 - ((f32 *)gCameraShakeProfile)[2]);
    f4_3 = f4_2 < f1_4 ? f4_2 : f1_4;
    f4_4 = f4_3 > floatZeroConst ? f4_3 : floatZeroConst;
    f4_5 = floatZeroConst + f4_4 * floatOneConst;
    f0 = lbl_80563E4C * f4_5;
    ((Vec *)arg1)->y = ((Vec *)arg1)->y + ((f32 *)gCameraShakeProfile)[0] * f4_5;
    ((Vec *)arg2)->y = ((Vec *)arg2)->y + ((f32 *)gCameraShakeProfile)[1] * f4_5;
    f1_5 = f1_4 < f0 ? f1_4 : f0;
    f1_6 = floatOneConst;
    fn_8026ED64((s32 *)arg0, (Vec *)arg1, (Vec *)arg2, f1_6);
}
#pragma pop

#pragma scheduling off
/* Collision-raycast filter callback: accept a hit only when the candidate object's
   type/id value (item field at +0x20) is at most 8. */
/* Ground-raycast item filter: accept a candidate item only when its +0x20 type/value is at most 8. */ s32 isGroundItemTypeAllowed(s32 itemTypeValue) { return itemTypeValue <= 8; }
#pragma scheduling reset

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void fn_8026F420(s32 arg0, s32 arg1, void *arg2) {
f32 temp;
#pragma scheduling invalid_target
#pragma dont_inline on
#pragma opt_common_subs off
#pragma opt_loop_invariants off
    int cond;
    Vec sp48;
    Vec sp3C;
    f32 f1;
    register Vec sp30;
    register f32 f31;
    Vec sp24;
    f32 scale;
    f32 f30;
    Vec sp18;
    f32 f28;
    f32 f27;
    int cond24;
    f32 f1_poly;
    f32 f0;
    f32 f6;
    register f32 f5;
    f32 f2;
    register Vec spC;
    f32 f29;
    register f32 sign;
    f32 inv_mag;
    register f32 limit;
    f32 f0_poly;
    int is_seven;
    f32 sp8;
    s32 flag;
    cond = getActiveRacerCount() > 1;
    switch (arg0) {
    case 8:
        f1 = cond ? lbl_80563EB8 : lbl_80563EBC;
        break;
    default:
        f1 = cond ? lbl_80563EC0 : floatZeroConst;
        break;
    }
    is_seven = (arg0 == 7);
    temp = f1 + *(f32 *)(*(char **)((char *)arg2 + 0x140) + 0x5B4);
    sp8 = temp;
    f1 = *(f32 *)(*(char **)((char *)arg2 + 0x140) + 0x2688);
    f31 = *(f32 *)(*(char **)((char *)arg2 + 0x140) + 0x5B8);
    cond24 = f1 > floatZeroConst;
    if (*(u8 *)((char *)arg2 + 0x138) != 0 || cond24) {
        *(f32 *)((char *)arg2 + 0xC) = floatZeroConst;
        if (isSupportedCameraMode(arg1) == 0 && arg0 != 0x17) {
            *(s32 *)((char *)arg2 + 0x18) = 4;
            *(f32 *)((char *)arg2 + 0x8) = floatZeroConst;
        } else {
            *(s32 *)((char *)arg2 + 0x18) = arg1;
        }
        if ((*(s32 *)((char *)arg2 + 0x18) != 0x17 && arg0 != 0x17) || *(u8 *)((char *)arg2 + 0x139) != 0) {
            *(f32 *)((char *)arg2 + 0x8) = floatZeroConst;
        }
        if (isSupportedCameraMode(arg1) == 0 || *(u8 *)((char *)arg2 + 0x139) != 0 || cond24) {
            *(s32 *)((char *)arg2 + 0x114) = *(s32 *)((char *)arg2 + 0xE4);
            f5 = lbl_80563EC4;
            *(f32 *)((char *)arg2 + 0x114) += *(f32 *)((char *)arg2 + 0xD8) * f5;
            *(s32 *)((char *)arg2 + 0x118) = *(s32 *)((char *)arg2 + 0xE8);
            *(s32 *)((char *)arg2 + 0x11C) = *(s32 *)((char *)arg2 + 0xEC);
            *(f32 *)((char *)arg2 + 0x118) += *(f32 *)((char *)arg2 + 0xDC) * f5;
            *(f32 *)((char *)arg2 + 0x11C) += *(f32 *)((char *)arg2 + 0xE0) * f5;
            *(s32 *)((char *)arg2 + 0xF0) = *(s32 *)((char *)arg2 + 0xC0);
            *(s32 *)((char *)arg2 + 0xF4) = *(s32 *)((char *)arg2 + 0xC4);
            *(s32 *)((char *)arg2 + 0xF8) = *(s32 *)((char *)arg2 + 0xC8);
            *(s32 *)((char *)arg2 + 0xFC) = *(s32 *)((char *)arg2 + 0xCC);
            *(s32 *)((char *)arg2 + 0x100) = *(s32 *)((char *)arg2 + 0xD0);
            *(s32 *)((char *)arg2 + 0x104) = *(s32 *)((char *)arg2 + 0xD4);
            *(s32 *)((char *)arg2 + 0x108) = *(s32 *)((char *)arg2 + 0xD8);
            *(s32 *)((char *)arg2 + 0x10C) = *(s32 *)((char *)arg2 + 0xDC);
            *(s32 *)((char *)arg2 + 0x110) = *(s32 *)((char *)arg2 + 0xE0);
            if (is_seven) {
                *(f32 *)((char *)arg2 + 0x118) -= lbl_80563E84;
            } else {
                *(f32 *)((char *)arg2 + 0x118) += lbl_80563E84;
            }
            *(f32 *)((char *)arg2 + 0x8) = floatZeroConst;
        }
    }
    f2 = floatOneConst;
    f0 = lbl_80563EC8 * *(f32 *)((char *)arg2 + 0xC);
    f2 = (f2 >= f0) ? f0 : f2;
    f2 = (floatZeroConst >= f2) ? floatZeroConst : f2;
    f30 = lbl_80563E6C;
    if (f2 >= lbl_80563E6C) {
        f30 = floatOneConst;
        if (f2 <= floatOneConst) {
            f1_poly = lbl_80563E70 * f2;
            f0_poly = lbl_80563E74 * f2;
            f1_poly *= f2;
            f0_poly *= f2;
            f1_poly = f2 * f1_poly;
            if (floatZeroConst < f2) {
                f30 = f1_poly + f0_poly;
            } else {
                f30 = f1_poly - (unsigned)f0_poly;
            }
        }
    }
    if (arg0 == 0x17) {
        if (isPhysicsReady() == 0) {
            *(f32 *)((char *)arg2 + 0x8) += lbl_80563E88;
        }
        f30 = floatOneConst;
    }
    sp48.x = *(f32 *)((char *)arg2 + 0xE4);
    sp48.y = *(f32 *)((char *)arg2 + 0xE8);
    sp48.z = *(f32 *)((char *)arg2 + 0xEC);
    *(f32 *)((char *)arg2 + 0xBC) = scaleScalarByCameraPitch(arg2, &sp8);
    f29 = getCameraScaleForMode(arg0);
    f1 = getCameraScaleForMode(*(s32 *)((char *)arg2 + 0x18));
    f0 = f29 - f1;
    sp48.y += *(f32 *)(*(char **)((char *)arg2 + 0x140) + 0x5E4) * (f31 + (f1 + f30 * f0));
    *(s32 *)((char *)arg2 + 0x58) = *(s32 *)((char *)arg2 + 0xF0);
    *(s32 *)((char *)arg2 + 0x5C) = *(s32 *)((char *)arg2 + 0xF4);
    *(s32 *)((char *)arg2 + 0x60) = *(s32 *)((char *)arg2 + 0xF8);
    *(s32 *)((char *)arg2 + 0x64) = *(s32 *)((char *)arg2 + 0xFC);
    *(s32 *)((char *)arg2 + 0x68) = *(s32 *)((char *)arg2 + 0x100);
    *(s32 *)((char *)arg2 + 0x6C) = *(s32 *)((char *)arg2 + 0x104);
    *(s32 *)((char *)arg2 + 0x70) = *(s32 *)((char *)arg2 + 0x108);
    *(s32 *)((char *)arg2 + 0x74) = *(s32 *)((char *)arg2 + 0x10C);
    *(s32 *)((char *)arg2 + 0x78) = *(s32 *)((char *)arg2 + 0x110);
    *(s32 *)((char *)arg2 + 0x7C) = *(s32 *)((char *)arg2 + 0x114);
    *(s32 *)((char *)arg2 + 0x80) = *(s32 *)((char *)arg2 + 0x118);
    *(s32 *)((char *)arg2 + 0x84) = *(s32 *)((char *)arg2 + 0x11C);
    sp30.x = floatZeroConst;
    sp30.y = floatOneConst;
    sp30.z = floatZeroConst;
    fn_8026E870((Vec *)((char *)arg2 + 0x7C), &sp48, arg2, &sp30);
    flag = 0;
    sp3C.x = floatZeroConst;
    sp3C.y = floatZeroConst;
    sp3C.z = floatZeroConst;
    if (PSVECDotProduct((Vec *)((char *)arg2 + 0x120), (Vec *)((char *)arg2 + 0x120)) < floatOneConst) {
        flag = 1;
        sp3C.x = ((Vec *)((char *)arg2 + 0x120))->x;
        sp3C.y = ((Vec *)((char *)arg2 + 0x120))->y;
        sp3C.z = ((Vec *)((char *)arg2 + 0x120))->z;
    } else {
        inv_mag = floatOneConst / PSVECMag((Vec *)((char *)arg2 + 0x120));
        sp3C.x = ((Vec *)((char *)arg2 + 0x120))->x * inv_mag;
        sp3C.y = ((Vec *)((char *)arg2 + 0x120))->y * inv_mag;
        sp3C.z = ((Vec *)((char *)arg2 + 0x120))->z * inv_mag;
    }
    if (isPhysicsReady() == 0) {
        if (flag != 0 || PSVECDotProduct(&sp3C, (Vec *)((char *)arg2 + 0x70)) >= floatZeroConst) {
            scale = (s32)lbl_80563ECC * PSVECDotProduct(&sp3C, (Vec *)((char *)arg2 + 0x58));
            *(f32 *)((char *)arg2 + 0x7C) += *(f32 *)((char *)arg2 + 0x58) * scale;
            *(f32 *)((char *)arg2 + 0x80) += *(f32 *)((char *)arg2 + 0x5C) * scale;
            *(f32 *)((char *)arg2 + 0x84) += *(f32 *)((char *)arg2 + 0x60) * scale;
        } else {
            sign = PSVECDotProduct(&sp3C, (Vec *)((char *)arg2 + 0x58)) > floatZeroConst ? floatOneConst : lbl_80563E6C;
            scale = lbl_80563ECC * sign;
            *(f32 *)((char *)arg2 + 0x7C) += *(f32 *)((char *)arg2 + 0x58) * scale;
            *(f32 *)((char *)arg2 + 0x80) += *(f32 *)((char *)arg2 + 0x5C) * scale;
            *(f32 *)((char *)arg2 + 0x84) += *(f32 *)((char *)arg2 + 0x60) * scale;
        }
    }
    sp24.x = floatZeroConst;
    sp24.y = floatOneConst;
    sp24.z = floatZeroConst;
    fn_8026E870((Vec *)((char *)arg2 + 0x7C), &sp48, arg2, &sp24);
    if (arg0 == 8) {
        f28 = floatOneConst - pitchCosScaleQuarter * *(f32 *)((char *)arg2 + 0x13C);
    } else {
        f28 = floatOneConst - lbl_80563ED0 * *(f32 *)((char *)arg2 + 0x13C);
    }
    f27 = *(f32 *)(*(char **)((char *)arg2 + 0x140) + 0x5E4);
    f29 = getCameraPitchForMode(arg0, *(void **)((char *)arg2 + 0x140), *(f32 *)((char *)arg2 + 0x8));
    f1 = getCameraPitchForMode(*(s32 *)((char *)arg2 + 0x18), *(void **)((char *)arg2 + 0x140), *(f32 *)((char *)arg2 + 0x8));
    f0 = f29 - f1;
    f6 = ((f1 + f30 * f0) * (f28 * f27)) - sp8;
    *(f32 *)((char *)arg2 + 0x7C) = sp48.x + *(f32 *)((char *)arg2 + 0x70) * f6;
    f1 = sp48.y + *(f32 *)((char *)arg2 + 0x74) * f6;
    *(f32 *)((char *)arg2 + 0x80) = f1;
    *(f32 *)((char *)arg2 + 0x84) = sp48.z + *(f32 *)((char *)arg2 + 0x78) * f6;
    *(s32 *)((char *)arg2 + 0xF0) = *(s32 *)((char *)arg2 + 0x58);
    *(s32 *)((char *)arg2 + 0xF4) = *(s32 *)((char *)arg2 + 0x5C);
    *(s32 *)((char *)arg2 + 0xF8) = *(s32 *)((char *)arg2 + 0x60);
    *(s32 *)((char *)arg2 + 0xFC) = *(s32 *)((char *)arg2 + 0x64);
    *(s32 *)((char *)arg2 + 0x100) = *(s32 *)((char *)arg2 + 0x68);
    *(s32 *)((char *)arg2 + 0x104) = *(s32 *)((char *)arg2 + 0x6C);
    *(s32 *)((char *)arg2 + 0x108) = *(s32 *)((char *)arg2 + 0x70);
    *(s32 *)((char *)arg2 + 0x10C) = *(s32 *)((char *)arg2 + 0x74);
    *(s32 *)((char *)arg2 + 0x110) = *(s32 *)((char *)arg2 + 0x78);
    *(s32 *)((char *)arg2 + 0x114) = *(s32 *)((char *)arg2 + 0x7C);
    *(s32 *)((char *)arg2 + 0x118) = *(s32 *)((char *)arg2 + 0x80);
    *(s32 *)((char *)arg2 + 0x11C) = *(s32 *)((char *)arg2 + 0x84);
    *(f32 *)((char *)arg2 + 0x80) = f1 - lbl_80563EA8;
    if (is_seven != 0 || *(u8 *)(*(char **)((char *)arg2 + 0x140) + 0x260C) != 0) {
        f5 = lbl_80563E4C;
        *(f32 *)((char *)arg2 + 0x7C) = *(f32 *)((char *)arg2 + 0xE4) * lbl_80563E58 - *(f32 *)((char *)arg2 + 0x114);
        *(f32 *)((char *)arg2 + 0x80) = *(f32 *)((char *)arg2 + 0xE8) * lbl_80563E58 - *(f32 *)((char *)arg2 + 0x118);
        *(f32 *)((char *)arg2 + 0x84) = *(f32 *)((char *)arg2 + 0xEC) * lbl_80563E58 - *(f32 *)((char *)arg2 + 0x11C);
        switch (arg0) {
        case 4:
            f5 = lbl_80563ED4;
            break;
        case 6:
            f5 = lbl_80563ED8;
            break;
        }
        limit = *(f32 *)((char *)arg2 + 0xE8) + floatOneConst;
        f1 = *(f32 *)((char *)arg2 + 0x80) + (f5 + lbl_80563E58 * f31) * *(f32 *)(*(char **)((char *)arg2 + 0x140) + 0x5E4);
        *(f32 *)((char *)arg2 + 0x80) = f1;
        if (f1 > limit) {
            *(f32 *)((char *)arg2 + 0x80) = limit;
        }
        sp18.x = floatZeroConst;
        sp18.y = floatOneConst;
        sp18.z = floatZeroConst;
        fn_8026E870((Vec *)((char *)arg2 + 0x7C), &sp48, arg2, &sp18);
    }
    f27 = is_seven ? lbl_80563EDC : lbl_80563E50;
    *(f32 *)((char *)arg2 + 0x190) = sCurrentGameTime;
    f28 = *(f32 *)((char *)arg2 + 0x80);
    if (fn_801EA03C(*(char **)((char *)arg2 + 0x140) + 0x6C, (Vec *)((char *)arg2 + 0x7C)) == 0) {
        *(f32 *)((char *)arg2 + 0x18C) = lbl_80563EE0 - lbl_80563EE4 * (lbl_80563EE0 - *(f32 *)((char *)arg2 + 0x18C));
        *(f32 *)((char *)arg2 + 0x80) = f28;
    } else {
        f0 = *(f32 *)((char *)arg2 + 0x80) + f27;
        *(f32 *)((char *)arg2 + 0x80) = f0;
        if (f0 < f28) {
            *(f32 *)((char *)arg2 + 0x80) = f28;
        }
        *(f32 *)((char *)arg2 + 0x18C) = *(f32 *)((char *)arg2 + 0x18C) * lbl_80563EE4;
    }
    f2 = *(f32 *)((char *)arg2 + 0x18C);
    if (f2 > lbl_80563EE0) {
        f2 = lbl_80563EE0;
    }
    if (floatZeroConst > f2) {
        f2 = floatZeroConst;
    }
    f1 = *(f32 *)((char *)arg2 + 0x80);
    *(f32 *)((char *)arg2 + 0x18C) = f2;
    *(f32 *)((char *)arg2 + 0x80) = f1 + f2;
    fn_8026EF48(arg2, (Vec *)((char *)arg2 + 0x7C), &sp48, f1);
    spC.x = floatZeroConst;
    spC.y = floatOneConst;
    spC.z = floatZeroConst;
    fn_8026E870((Vec *)((char *)arg2 + 0x7C), &sp48, arg2, &spC);
    if (isPhysicsReady() == 0) {
        f1 = *(f32 *)((char *)arg2 + 0xC) + lbl_80563E88;
        if (f1 > lbl_80563EE8) {
            f1 = lbl_80563EE8;
        }
        *(f32 *)((char *)arg2 + 0xC) = f1;
    }
}
#pragma cplusplus reset
#pragma pop
/* Quadratic blend between value and its square: (1-weight)*value + weight*value^2. */
f32 quadraticLerp(f32 value, f32 weight) {
    f32 linearPart = floatOneConst - weight;
    f32 squared = value * value;
    return (linearPart * value) + (weight * squared);
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void updateCarChaseCamera(arg0, arg1, arg2)
s32 arg1;
s32 arg0;
void *arg2;
{
    extern void *__AXFXGetLfoSinTable_801769CC(void);
    extern f32 scaleScalarByCameraPitch(void *, f32 *);
    extern void Abend_Log(char *, ...);
    extern s32 getCarIndex(void *);
    extern char lbl_80346AE0[];
    Vec sp6C;
    Vec sp60;
    Vec sp54;
    Vec sp48;
    Vec sp3C;
    Vec sp30;
    Vec sp24;
    Vec sp18;
    Vec spC;
    f32 sp8;
    f32 f31;
    f32 f30;
    s32 bit;
    void *lfo;
    Car *car = (Car *)arg2;
    unsigned long cond30;
    long cond29;

    lfo = __AXFXGetLfoSinTable_801769CC();
    bit = ((*(unsigned int *)((char *)lfo + 4) >> 0x11U) & 1);
    if (!((getActiveRacerCount() > 4 || bit != 0) && arg0 == 4)) {
        fn_8026F420(arg0, arg1, car);
        return;
    }

    {
        f32 c = car->unk13C;
        f32 v;
        switch (arg0) {
        case 8:
            v = 1.0f - 0.25f * c;
            break;
        default:
            v = 1.0f - 0.35f * c;
            break;
        }
        sp8 = 7.0f + (*(f32 *)((char *)car->sub + 0x5B4) * v);
    }
    f30 = 2.7f + *(f32 *)((char *)car->sub + 0x5B8);
    car->unkBC = scaleScalarByCameraPitch(car, &sp8);

    sp6C = car->vE4;
    sp6C.y += 1.5f;

    if (arg1 != arg0) {
        if (arg1 <= 0xB) {
            f32 x, y, z;
            Abend_Log(lbl_80346AE0, arg1, arg0, 0xB);
            car->v114 = car->vE4;
            x = car->v114.x + car->vD8.x * -10.0f;
            y = car->v114.y + car->vD8.y * -10.0f;
            z = car->v114.z + car->vD8.z * -10.0f;
            *(Mat3x3 *)car->mF0 = *(Mat3x3 *)car->mC0;
            car->v114.x = x;
            car->v114.y = y;
            car->v114.z = z;
        }
    }

    {
        f32 dot = PSVECDotProduct(&car->vD8, &car->v12C);
        f32 unused = 0.0f;
        if (dot > (32.0f / 9.0f) || dot < (-16.0f / 3.0f)) {
            unused = (dot < 0.0f) ? -1.0f : 1.0f;
        }
    }

    {
        f32 f2;
        if (getCarIndex(car->sub) < 0) {
            f2 = -1.0f;
        } else {
            f2 = 1.0f;
        }
        if (*(u8 *)((char *)car->sub + 0x260C) != 0) {
            f2 *= -1.0f;
        }
        {
            f32 f1 = car->unk19C + 0.1f * (f2 - car->unk19C);
            car->unk19C = f1;
            cond30 = (f1 < 0.0f);
        }
    }

    {
        register f32 dot = PSVECDotProduct(&car->v108, &car->v12C);
        cond29 = (dot < 0.0f);
    }
    {
        f32 dot = PSVECDotProduct(&car->v108, &car->vD8);
        if (dot < 0.0f) {
            cond29 = (!cond29);
        }
    }

    if (!cond29) {
        sp60.x = sp6C.x - car->v114.x;
        sp60.y = sp6C.y - car->v114.y;
        sp60.z = sp6C.z - car->v114.z;
    } else {
        f32 d;
        sp60.x = sp6C.x - car->v114.x;
        sp60.y = sp6C.y - car->v114.y;
        sp60.z = sp6C.z - car->v114.z;
        d = PSVECDotProduct(&sp60, &car->v108);
        {
            f32 f6 = 2.0f * d;
            sp54.x = car->v114.x + car->v108.x * f6;
            sp54.y = car->v114.y + car->v108.y * f6;
            sp54.z = car->v114.z + car->v108.z * f6;
            sp60.x = sp54.x - sp6C.x;
            sp60.y = sp54.y - sp6C.y;
            sp60.z = sp54.z - sp6C.z;
        }
    }

    {
        f32 mag = PSVECMag(&sp60);
        f32 inv;
        mag = mag > 0.1f ? mag : 0.1f;
        inv = 1.0f / mag;
        car->v108.x = sp60.x * inv;
        car->v108.y = sp60.y * inv;
        car->v108.z = sp60.z * inv;
    }

    {
        f32 mag = PSVECMag(&car->v12C);
        f32 t = (mag - (4.0f / 3.0f)) / (80.0f / 3.0f);
        f32 f1 = 1.0f;
        f1 = f1 < t ? f1 : t;
        f1 = f1 > 0.0f ? f1 : 0.0f;
        f31 = quadraticLerp(f1, -0.5f);
        car->unk198 = f31 + 0.9f * (car->unk198 - f31);
        f31 = car->unk198;
    }

    sp48 = car->vD8;
    if (cond30 != 0) {
        sp48.x *= -1.0f;
        sp48.y *= -1.0f;
        sp48.z *= -1.0f;
    }
    sp48.y *= 0.2f;
    {
        f32 mag = PSVECMag(&sp48);
        f32 m = 0.05f;
        register f32 inv;
        m = m > mag ? m : mag;
        inv = 1.0f / m;
        sp48.x *= inv;
        sp48.y *= inv;
        sp48.z *= inv;
    }

    {
        f32 dot = PSVECDotProduct(&sp48, &car->v108);
        if (dot > -0.95f) {
            register f32 s = f31 + 0.7f * (1.0f - f31);
            sp18.z = sp48.z + s * (car->v108.z - sp48.z);
            sp18.y = sp48.y + s * (car->v108.y - sp48.y);
            sp18.x = sp48.x + s * (car->v108.x - sp48.x);
            car->v108.x = sp18.x;
            car->v108.z = sp18.z;
            car->v108.y = sp18.y;
        } else {
            f32 x = car->v108.x;
            f32 y = car->v108.y;
            f32 z = car->v108.z;
            f32 sgn;
            sp3C.x = z;
            sp3C.y = y;
            sp3C.z = -x;
            sgn = (PSVECDotProduct(&sp3C, &sp48) > 0.0f) ? 1.0f : -1.0f;
            {
                f32 f4 = 0.1f * sgn;
                car->v108.x += sp3C.x * f4;
                car->v108.y += sp3C.y * f4;
                car->v108.z += sp3C.z * f4;
            }
        }
    }

    {
        Vec *d = &car->v108;
        f32 mag = PSVECMag(d);
        f32 m = 0.05f;
        f32 inv;
        m = m > mag ? m : mag;
        inv = 1.0f / m;
        d->x *= inv;
        d->y *= inv;
        d->z *= inv;
    }

    {
        car->v114.x = sp6C.x + car->v108.x * -13.0f;
        car->v114.y = sp6C.y + car->v108.y * -13.0f;
        car->v114.z = sp6C.z + car->v108.z * -13.0f;
    }

    sp30 = car->v108;
    {
        f32 f6 = -sp8;
        car->v7C.x = car->vE4.x + sp30.x * f6;
        car->v7C.z = car->vE4.z + sp30.z * f6;
        car->v7C.y = car->vE4.y + sp30.y * f6;
        car->v7C.y += f30;
        sp24 = car->v7C;
    }

    if (fn_801EA03C((char *)car->sub + 0x6C, &sp24) != 0) {
        register f32 lim = 0.5f + sp24.y;
        f32 cur = car->v7C.y;
        cur = cur > lim ? cur : lim;
        sp24.y = cur;
    } else {
        sp24.x = car->v7C.x;
        sp24.y = car->v7C.y;
        sp24.z = car->v7C.z;
    }

    spC.x = 0.0f;
    spC.y = 1.0f;
    spC.z = 0.0f;
    fn_8026E870(&sp24, &sp6C, car, &spC);
}
#pragma pop
extern f32 lbl_80563ED8;
extern f32 lbl_80563F1C;
extern f32 lbl_80563E40;
extern f32 lbl_80563E44;
extern f32 lbl_80563E48;
extern f32 lbl_80563E4C;
extern f32 sCameraScaleType6;
extern f32 sCameraScaleTypeDefault;
extern f32 sCameraScaleType6;
extern f32 sCameraScaleType6;
extern s32 gCameraShakeProfile[];
/* Initialize the global 4-float response/shake profile to (8, 0, 0, 80): two Y amplitudes and a range. */
/* Reset the global camera shake profile to (8, 0, 0, 80): two amplitudes and a range. */ void initCameraShakeProfile(void) {
    ((f32 *)&gCameraShakeProfile)[0] = lbl_80563ED8;
    ((f32 *)&gCameraShakeProfile)[1] = floatZeroConst;
    ((f32 *)&gCameraShakeProfile)[2] = floatZeroConst;
    ((f32 *)&gCameraShakeProfile)[3] = lbl_80563F1C;
}

/* Reset the 16-float cameraPitchCurveTable array (4 entries x 4 floats) to zero (floatZeroConst). */
/* Clears the 16-float cameraPitchCurveTable to zero (Camera_ResetSlots calls it); stores are paired so MWCC keeps the target's schedule. */ void zeroCameraPitchCurveTable(void) {
    f32 zeroValue = floatZeroConst;
    f32 *p = cameraPitchCurveTable - 1;
    *++p = zeroValue;
    p[1] = zeroValue;
    p[3] = zeroValue;
    p[2] = zeroValue;
    p[4] = zeroValue;
    p[5] = zeroValue;
    p[7] = zeroValue;
    p[6] = zeroValue;
    p[8] = zeroValue;
    p[9] = zeroValue;
    p[11] = zeroValue;
    p[10] = zeroValue;
    p[12] = zeroValue;
    p[13] = zeroValue;
    p[15] = zeroValue;
    p[14] = zeroValue;
}

/* Tail-call thunk: forwards its arguments unchanged to updateCarChaseCamera, the car
 * camera/physics update, giving callers a separate entry point to that routine. */
/* Tail-call thunk: forwards its arguments unchanged to updateCarChaseCamera, giving camera-mode setup a separate entry point to the car chase-camera update. */ void updateCarChaseCameraThunk(void) { updateCarChaseCamera(); }

void setupCameraForMode(void *mode, void *camera) {
    /* Configure the car camera for the given mode, reading the previous mode from the camera object at +4. */
    ((void (*)(void *, s32, void *))updateCarChaseCameraThunk)(mode, *(s32 *)((u8 *)camera + 4), camera);
}

/* Tail-call thunk: forwards its arguments unchanged to getCameraPitchForMode, the camera
 * type-id factor lookup, giving callers a separate entry point to that routine. */
/* Tail-call thunk: forwards cameraMode, context and speed value unchanged to getCameraPitchForMode, giving callers a second entry point to the per-mode camera pitch lookup. */ f32 getCameraPitchForModeThunk(s32 cameraMode, void *context, f32 speedValue) {
    return getCameraPitchForMode(cameraMode, context, speedValue);
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern f32 s_floatEpsilon[];
extern f32 lbl_80563EA4;
extern f32 lbl_80563F00;
extern f32 lbl_80563F04;
extern f32 lbl_80563F08;
extern f32 lbl_80563F0C;
extern f32 lbl_80563F14;
extern f32 lbl_80563F18;
extern f32 lbl_80563F20;
extern f32 lbl_80563F24;
extern f32 lbl_80563F28;
#pragma push
#pragma processor 750
void fn_802704E4(Car *car) {
    f32 f0;
    register f32 f7;
    Vec spC;
    Vec sp18;
    Vec sp48;
    f32 f30;
    Vec sp3C;
    unsigned int cond;
    Vec sp30;
    f32 f29;
    f32 sp8;
    f32 f1;
    unsigned cond29;
    Vec sp24;
    f32 f6;
    f32 f31;
    f32 f2;
    cond = getActiveRacerCount() > 1;
    f0 = floatOneConst - car->unk13C * lbl_80563ED0;
    f1 = *(f32 *)((char *)car->sub + 0x5B4);
    f2 = cond ? lbl_80563ED8 : lbl_80563EC0;
    f1 = f2 + f1 * f0;
    sp8 = f1;
    f29 = (*(f32 *)((char *)car->sub + 0x5B8)) + (lbl_80563F20);
    if (car->state != 9) {
        *(s32 *)&car->v114.x = *(s32 *)&car->vE4.x;
        *(s32 *)&car->v114.y = *(s32 *)&car->vE4.y;
        f7 = car->v114.x + car->vD8.x * lbl_80563E44;
        f6 = car->v114.y + car->vD8.y * lbl_80563E44;
        f2 = car->v114.z + car->vD8.z * lbl_80563E44;
        *(s32 *)&car->v114.z = *(s32 *)&car->vE4.z;
        car->mF0[0] = car->mC0[0];
        car->mF0[1] = car->mC0[1];
        car->mF0[2] = car->mC0[2];
        car->mF0[3] = car->mC0[3];
        car->mF0[4] = car->mC0[4];
        car->mF0[5] = car->mC0[5];
        *(s32 *)&car->v108.x = *(s32 *)&car->vD8.x;
        *(s32 *)&car->v108.y = *(s32 *)&car->vD8.y;
        *(s32 *)&car->v108.z = *(s32 *)&car->vD8.z;
        car->v114.x = f7;
        car->v114.y = f6;
        car->v114.z = f2;
    }
    f31 = (*(u8 *)((char *)car->sub + 0x260C) != 0) ? floatOneConst : floatZeroConst;
    car->unkBC = scaleScalarByCameraPitch(car, &sp8);
    sp48 = car->vE4;
    f0 = *(f32 *)((char *)car->sub + 0x5E4);
    f1 = cond ? lbl_80563F24 : lbl_80563E58;
    sp48.y += f0 * f1;
    if ((f32)__fabs(f31 - car->unk19C) <= s_floatEpsilon[0]) {
        cond29 = *(f32 *)((char *)car->sub + 0x25D8) < lbl_80563F28;
        cond = !((f32)__fabs(f31) <= s_floatEpsilon[0]);
        sp3C.x = sp48.x - car->v114.x;
        sp3C.y = sp48.y - car->v114.y;
        sp3C.z = sp48.z - car->v114.z;
        f1 = PSVECMag(&sp3C);
        f1 = f1 > lbl_80563EA8 ? f1 : lbl_80563EA8;
        f1 = floatOneConst / f1;
        car->v108.x = sp3C.x * f1;
        car->v108.y = sp3C.y * f1;
        car->v108.z = sp3C.z * f1;
        f1 = PSVECMag(&car->v12C);
        f0 = (f1 - lbl_80563F00) / lbl_80563F04;
        f1 = floatOneConst;
        f1 = f1 < f0 ? f1 : f0;
        f1 = f1 > floatZeroConst ? f1 : floatZeroConst;
        if (((cond) && (!cond29)) || ((cond29) && (!cond))) {
            f1 *= lbl_80563EA8;
        } else {
            f1 = quadraticLerp(f1, lbl_80563F08);
        }
        f30 = f1 + lbl_80563F0C * (car->unk198 - f1);
        car->unk198 = f30;
        sp30 = car->vD8;
        if (cond) {
            sp30.x *= lbl_80563E6C;
            sp30.y *= lbl_80563E6C;
            sp30.z *= lbl_80563E6C;
        }
        sp30.y *= lbl_80563EA4;
        f1 = PSVECMag(&sp30);
        f0 = lbl_80563E60;
        f0 = f0 > f1 ? f0 : f1;
        f7 = floatOneConst / f0;
        sp30.x *= f7;
        sp30.y *= f7;
        sp30.z *= f7;
        f6 = f30 + lbl_80563F14 * (floatOneConst - f30);
        f2 = sp30.z + f6 * (car->v108.z - sp30.z);
        f1 = sp30.y + f6 * (car->v108.y - sp30.y);
        f0 = sp30.x + f6 * (car->v108.x - sp30.x);
        sp18.z = f2;
        sp18.x = f0;
        sp18.y = f1;
        car->v108.x = f0;
        car->v108.y = f1;
        car->v108.z = f2;
    } else {
        f2 = lbl_80563E6C;
        f0 = car->v108.x * f2;
        f1 = car->v108.y * f2;
        f2 = car->v108.z * f2;
        car->v108.y = f1;
        car->v108.x = f0;
        car->v108.z = f2;
    }
    f2 = *(f32 *)((char *)car->sub + 0x5E4) * lbl_80563F18;
    car->v114.x = sp48.x + car->v108.x * f2;
    car->v114.y = sp48.y + car->v108.y * f2;
    car->v114.z = sp48.z + car->v108.z * f2;
    f1 = *(f32 *)((char *)car->sub + 0x5E4) * -sp8;
    car->v7C.x = car->vE4.x + car->v108.x * f1;
    car->v7C.y = car->vE4.y + car->v108.y * f1;
    car->v7C.z = car->vE4.z + car->v108.z * f1;
    car->v7C.y += f29 * *(f32 *)((char *)car->sub + 0x5E4);
    sp24 = car->v7C;
    if (fn_801EA03C((char *)car->sub + 0x6C, &sp24) != 0) {
        f0 = (lbl_80563E50 + sp24.y) * *(f32 *)((char *)car->sub + 0x5E4);
        f2 = car->v7C.y;
        f2 = f2 > f0 ? f2 : f0;
        sp24.y = f2;
    } else {
        sp24.x = car->v7C.x;
        sp24.y = car->v7C.y;
        sp24.z = car->v7C.z;
    }
    ((void (*)(void *, Vec *, Vec *))fn_8026EF48)(car, &sp24, &sp48);
    spC.x = floatZeroConst;
    spC.y = floatOneConst;
    spC.z = floatZeroConst;
    fn_8026E870(&sp24, &sp48, car, &spC);
    car->unk19C = f31;
}
#pragma pop

