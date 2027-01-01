// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned char arenaEventSlots[];
extern float PSVECDotProduct(const void *, const void *);
extern void Camera_InitBlock(void *);
extern void Camera_InitSplineCursor(void *);
/* Initialize a 0x228-byte camera object's two embedded state blocks - the one at
   +0x160 and the spline cursor at +0x178 - through their init helpers. */
/* Initialize a 0x228-byte camera object's two embedded state blocks (+0x160 and the spline cursor at +0x178) through their init helpers, returning the object. */ void *initCameraObject(void *camera) {
#define InitCameraBlock_160 Camera_InitBlock /* zeroes the 0x18-byte block at camera+0x160 */
#define InitCameraSplineCursor Camera_InitSplineCursor /* zeroes the spline cursor at camera+0x178 */
    InitCameraBlock_160((char *)camera + 0x160);
    InitCameraSplineCursor((char *)camera + 0x178);
    return camera;
#undef InitCameraBlock_160
#undef InitCameraSplineCursor
}

#pragma scheduling invalid_target
#pragma dont_inline on
/* How far `point` lies along `direction` measured from `origin`:
 * dot(point - origin, direction).  The difference is built on the stack as a
 * plain 3-float vector before PSVECDotProduct; the camera code calls it with a
 * terrain ray hit, the ray's start and the ray's (normalised) direction to get
 * the distance the ray travelled (fn_8026A698). */
float pointDistanceAlongDirection(const float *point, const float *origin, const float *direction) {
    float diff[3];
    float xOffset = point[0];
    xOffset -= origin[0];
    diff[0] = xOffset;
    diff[1] = point[1] - origin[1];
    diff[2] = point[2] - origin[2];
    return PSVECDotProduct(diff, direction);
}
#pragma dont_inline off

__declspec(section ".data") extern float s_floatEpsilon;
extern int gFrameCount;
extern const float lbl_80563D18;
extern const float lbl_80563D10;
extern const float lbl_80563D14;
extern const float lbl_80563D20;
extern const float lbl_80563D24;
extern const float lbl_80563D28;
extern const float lbl_80563D2C;
extern const float lbl_80563D1C;
extern int isReplayPlayback(void);
extern void setGameFlowState(int);
extern int getActiveRacerCount(void);
extern int isArenaSlotAvailable(int);
extern int isReplaySpinActive(void);
extern void *getRaceStateBlock(void);
extern const float lbl_80563D08;
extern const float lbl_80563D30;
extern const float lbl_80563D34;
extern const float lbl_80563D38;
extern const float lbl_80563D3C;
extern const float lbl_80563D40;
extern const float lbl_80563D44;
extern const float lbl_80563D48;
extern const float lbl_80563D4C;
extern const float lbl_80563D50;
extern const float lbl_80563D54;
extern const float lbl_80563D58;
extern const float lbl_80563D5C;
extern const double lbl_80563D60;
extern void buildEulerRotationMatrix(void *, void *);
extern void mat33Mul(void *, void *, void *);
extern double atan2Thunk(float, float);
extern int collisionRaycast(void *, void *, void *, void *, void *, void *, int);
extern int fn_801EA03C(void *, void *);
extern void setGlobalTimeScale(float);
extern void fn_8026E22C(void *, void *, void *, float);
extern double atan();
extern double fabs(double);
extern double __fabs(double);

typedef struct Vec3_8026A698 {
    float x, y, z;
} Vec3_8026A698;

typedef struct Mat33_8026A698 {
    float m[9];
} Mat33_8026A698;

typedef struct Transform_8026A698 {
    float m[9];
    Vec3_8026A698 pos;
} Transform_8026A698;

static inline void Mtx3MultVec_8026A698(const float *m, const float *v, float *out) {
    if (out == v) {
        float x, y, z;
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = m[3]; m11 = m[4]; m12 = m[5]; m00 = m[0]; m01 = m[1]; m02 = m[2]; m20 = m[6]; m21 = m[7]; m22 = m[8];
        x = v[0]; y = v[1]; z = v[2];
        out[0] = z * m20 + (x * m00 + y * m10);
        out[1] = z * m21 + (x * m01 + y * m11);
        out[2] = z * m22 + (x * m02 + y * m12);
    } else {
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        float y;
        m10 = m[3]; m00 = m[0]; m20 = m[6]; m11 = m[4]; m01 = m[1]; m21 = m[7]; m12 = m[5]; m02 = m[2]; m22 = m[8];
        out[0] = v[2] * m20 + (v[0] * m00 + v[1] * m10);
        y = v[1];
        out[1] = v[2] * m21 + (v[0] * m01 + y * m11);
        y = v[1];
        out[2] = v[2] * m22 + (v[0] * m02 + y * m12);
    }
}
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
int fn_8026A698(void *arg0, int arg1) {
    char *p = (char *)arg0;
    char *o = *(char **)(p + 0x140);
    char *e = (char *)arenaEventSlots + arg1 * 0x6C;
    int flag = 1;
    int isMultiplayer;
    int use;

    if (*(unsigned int *)(o + 0x10) == 0x50434152U) {
        char *q = *(char **)(o + 0x270C);
        if ((*(int (**)(void *))(*(char **)q + 0x14))(q) & 0x20) {
            flag = 0;
        }
    }

    if (isReplayPlayback() != 0 || *(int *)(p + 0x10) == 0x11 || *(int *)(p + 0x10) == 0x15 ||
        (*(int *)((char *)getRaceStateBlock() + 4) & 0x4000) || flag != 0) {
        if (*(unsigned char *)e != 0) {
            setGameFlowState(1);
        }
        *(float *)(e + 0x60) = lbl_80563D18;
        *(unsigned char *)e = 0;
        return 0;
    }

    isMultiplayer = (getActiveRacerCount() > 1);
    use = 0;
    if (!((float)__fabs(*(float *)(*(char **)(p + 0x140) + 0x2690)) <= s_floatEpsilon)) {
        if (isArenaSlotAvailable(*(int *)(*(char **)(p + 0x140) + 0x1EC)) != 0) {
            use = 1;
        }
    }

    if (use == 0) {
        *(float *)(e + 0x60) = lbl_80563D18;
        if (*(unsigned char *)e != 0) {
            *(unsigned char *)e = 0;
            if (isMultiplayer == 0) {
                *(unsigned char *)(p + 0x138) = 1;
            }
            setGameFlowState(1);
        }
        return 0;
    }

    if (isMultiplayer != 0) {
        *(unsigned char *)e = 1;
        return 0;
    }

    if (isReplaySpinActive() != 0) {
        *(unsigned char *)e = 0;
        setGameFlowState(1);
        return 0;
    }

    if (*(unsigned char *)e == 0) {
        float dists[2];
        int i;
        float f29;
        *(int *)&dists[0] = *(const int *)&lbl_80563D10;
        *(int *)&dists[1] = *(const int *)&lbl_80563D14;

        for (i = 0; i < 2; i++) {
            Vec3_8026A698 rayStart;
            Vec3_8026A698 localDir;
            Vec3_8026A698 rayDir;
            Vec3_8026A698 rayNormal;
            Vec3_8026A698 rayEnd;
            Vec3_8026A698 rayHit;
            float spC_;
            float sp8_;

            rayStart = *(Vec3_8026A698 *)(p + 0xE4);
            localDir.x = (i != 0) ? lbl_80563D1C : lbl_80563D20;
            localDir.y = lbl_80563D18;
            localDir.z = lbl_80563D18;

            Mtx3MultVec_8026A698((const float *)(p + 0xC0), &localDir.x, &rayDir.x);

            rayStart.x += rayDir.x * lbl_80563D24;
            rayStart.y += rayDir.y * lbl_80563D24;
            rayStart.z += rayDir.z * lbl_80563D24;
            rayEnd.x = rayStart.x + rayDir.x * lbl_80563D28;
            rayEnd.y = rayStart.y + rayDir.y * lbl_80563D28;
            rayEnd.z = rayStart.z + rayDir.z * lbl_80563D28;

            if (collisionRaycast(&rayStart, &rayEnd, &rayHit, &rayNormal, &spC_, &sp8_, 0) != 0) {
                dists[i] = pointDistanceAlongDirection(&rayHit.x, &rayStart.x, &rayDir.x);
            }
        }

        *(unsigned char *)(p + 0x138) = 1;
        *(unsigned char *)e = 1;
        *(Mat33_8026A698 *)(e + 4) = *(Mat33_8026A698 *)(p + 0x88);
        *(Vec3_8026A698 *)(e + 0x28) = *(Vec3_8026A698 *)(p + 0xAC);
        *(float *)(e + 0x34) = *(float *)(p + 0x194);
        {
            float a = *(float *)(e + 0x24);
            *(float *)(e + 0x38) = (float)atan2Thunk(*(float *)(e + 0x1C), a);
        }

        f29 = lbl_80563D2C;
        f29 = (PSVECDotProduct((char *)(*(void **)(p + 0x140)) + 0x118, p + 0xC0) > lbl_80563D18) ? f29 : -f29;
        *(float *)(e + 0x64) = f29;

        {
            float maxDist = (dists[0] < dists[1]) ? dists[1] : dists[0];
            if (maxDist < lbl_80563D30) {
                if (dists[0] > dists[1]) {
                    *(float *)(e + 0x64) = -(float)__fabs(*(float *)(e + 0x64));
                } else {
                    *(float *)(e + 0x64) = (float)__fabs(*(float *)(e + 0x64));
                }
            }
        }

        {
            float step = lbl_80563D2C;
            if (*(float *)(e + 0x64) > lbl_80563D18) {
                *(float *)(e + 0x38) += step;
            } else {
                *(float *)(e + 0x38) -= step;
            }
        }

        *(float *)(e + 0x64) *= lbl_80563D34;
        {
            float pz, py, px;
            px = *(float *)(p + 0xE4);
            *(float *)(e + 0x3C) = px;
            py = *(float *)(p + 0xE8);
            *(float *)(e + 0x40) = py;
            pz = *(float *)(p + 0xEC);
            *(float *)(e + 0x44) = pz;
            *(float *)(e + 0x48) = px;
            *(float *)(e + 0x4C) = py;
            *(float *)(e + 0x50) = pz;
        }
        *(float *)(e + 0x54) = lbl_80563D18;
        *(float *)(e + 0x58) = lbl_80563D18;
        *(float *)(e + 0x5C) = lbl_80563D18;
        *(int *)(e + 0x68) = gFrameCount;
    } else {
        *(unsigned char *)(p + 0x138) = 0;
    }

    *(float *)(e + 0x60) += lbl_80563D38 * (float)(gFrameCount - *(int *)(e + 0x68));

    {
        Transform_8026A698 xform;
        float mtx114[9];
        float mtxF0[9];
        float mtxCC[9];
        Vec3_8026A698 targetPos;
        Vec3_8026A698 delta;
        Vec3_8026A698 groundPos;
        Vec3_8026A698 vel;
        Vec3_8026A698 ang1;
        Vec3_8026A698 ang2;
        Vec3_8026A698 offsetIn;
        Vec3_8026A698 ang3;
        Vec3_8026A698 offsetOut;
        float u, s, f29;

        if (gFrameCount != *(int *)(e + 0x68)) {
            targetPos = *(Vec3_8026A698 *)(p + 0xE4);
            targetPos.x += *(float *)(p + 0xCC) * lbl_80563D3C;
            targetPos.y += *(float *)(p + 0xD0) * lbl_80563D3C;
            targetPos.z += *(float *)(p + 0xD4) * lbl_80563D3C;

            *(float *)(e + 0x3C) = targetPos.x;
            delta.x = targetPos.x - *(float *)(e + 0x48);
            *(float *)(e + 0x40) = targetPos.y;
            delta.y = targetPos.y - *(float *)(e + 0x4C);
            *(float *)(e + 0x44) = targetPos.z;
            delta.z = targetPos.z - *(float *)(e + 0x50);

            vel.x = *(float *)(e + 0x54) + lbl_80563D40 * (delta.x - *(float *)(e + 0x54));
            vel.y = *(float *)(e + 0x58) + lbl_80563D40 * (delta.y - *(float *)(e + 0x58));
            vel.z = *(float *)(e + 0x5C) + lbl_80563D40 * (delta.z - *(float *)(e + 0x5C));

            *(float *)(e + 0x54) = vel.x;
            *(float *)(e + 0x58) = vel.y;
            *(float *)(e + 0x5C) = vel.z;

            *(float *)(e + 0x48) += vel.x * lbl_80563D20;
            *(float *)(e + 0x4C) += vel.y * lbl_80563D20;
            *(float *)(e + 0x50) += vel.z * lbl_80563D20;
        }

        xform.pos.x = *(float *)(e + 0x48);
        xform.pos.y = *(float *)(e + 0x4C);
        xform.pos.z = *(float *)(e + 0x50);
        xform.m[0] = lbl_80563D20; xform.m[1] = lbl_80563D18; xform.m[2] = lbl_80563D18;
        xform.m[3] = lbl_80563D18; xform.m[4] = lbl_80563D20; xform.m[5] = lbl_80563D18;
        xform.m[6] = lbl_80563D18; xform.m[7] = lbl_80563D18; xform.m[8] = lbl_80563D20;

        ang1.x = lbl_80563D18;
        ang1.y = *(float *)(e + 0x38) + *(float *)(e + 0x60) * *(float *)(e + 0x64);
        ang1.z = lbl_80563D18;
        buildEulerRotationMatrix(mtx114, &ang1);
        mat33Mul(xform.m, mtx114, xform.m);

        ang2.x = lbl_80563D44;
        ang2.y = lbl_80563D18;
        ang2.z = lbl_80563D18;
        buildEulerRotationMatrix(mtxF0, &ang2);
        mat33Mul(xform.m, mtxF0, xform.m);

        offsetIn.x = lbl_80563D18;
        offsetIn.y = lbl_80563D18;
        offsetIn.z = lbl_80563D48;
        Mtx3MultVec_8026A698(xform.m, &offsetIn.x, &offsetOut.x);

        xform.pos.x += offsetOut.x;
        xform.pos.y += offsetOut.y;
        xform.pos.z += offsetOut.z;

        groundPos = xform.pos;
        if (fn_801EA03C((char *)(*(void **)(p + 0x140)) + 0x6C, &groundPos) != 0) {
            float diff, lift;
            groundPos.y += lbl_80563D20;
            diff = groundPos.y - xform.pos.y;
            lift = (lbl_80563D18 > diff) ? lbl_80563D18 : diff;
            xform.pos.y += lift;
            ang3.x = (float)atan((double)(lift / lbl_80563D4C));
            ang3.y = lbl_80563D18;
            ang3.z = lbl_80563D18;
            buildEulerRotationMatrix(mtxCC, &ang3);
            mat33Mul(xform.m, mtxCC, xform.m);
        }

        setGlobalTimeScale(lbl_80563D08);
        setGameFlowState(2);

        s = lbl_80563D50 * (lbl_80563D54 * *(float *)(e + 0x60));
        u = (lbl_80563D20 < s) ? lbl_80563D20 : s;
        if (u < lbl_80563D1C) {
            f29 = lbl_80563D1C;
        } else if (u > lbl_80563D20) {
            f29 = lbl_80563D20;
        } else if (u > lbl_80563D18) {
            float a = lbl_80563D58 * u;
            float b = lbl_80563D54 * u;
            a *= u;
            f29 = u * a + b * u;
        } else {
            float a = lbl_80563D58 * u;
            float b = lbl_80563D54 * u;
            a *= u;
            f29 = u * a - b * u;
        }

        fn_8026E22C((char *)p + 0x58, e + 4, &xform, f29);
        *(float *)(p + 0xBC) = *(float *)(e + 0x34) + f29 * (lbl_80563D5C - *(float *)(e + 0x34));
        *(int *)(p + 0x10) = 5;
        *(int *)(e + 0x68) = gFrameCount;
    }

    return 1;
}
 #pragma pop
 #pragma scheduling on
/* Returns the in-use flag of the given player's arena-event entry in the
   4-slot pool at arenaEventSlots; each entry is 0x6C bytes, flag at offset 0. */
/* Return the in-use flag (offset 0) of the player's 0x6C-byte entry in the 4-slot arenaEventSlots pool. */ unsigned char isArenaEventSlotInUse(int playerIndex) {
#define ARENA_EVENT_SLOT_SIZE 0x6C
    extern unsigned char arenaEventSlots[];
    return arenaEventSlots[playerIndex * ARENA_EVENT_SLOT_SIZE];
#undef ARENA_EVENT_SLOT_SIZE
}

