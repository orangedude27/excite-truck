// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma push
#pragma paired off
#pragma paired_single off
extern char lbl_8032BFA0[];
extern char lbl_8032BFAC[];
extern float lbl_805613E4;
extern float lbl_805613E8;
extern float lbl_805613EC;
extern void gameToScreenPosition(float *, float *, int, float, float);
extern void updateDrawListActiveFlag(int, int, float, float, float, float, float);
typedef struct VT390 { int pad[4]; char *(*fn)(void *, void *); } VT390;
typedef struct Obj390 { VT390 *vt; } Obj390;
static inline float ScaleF390(float v, float s) { return v * s; }
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void drawCarRadarBlip(void *arg0, float *arg1, float *arg2, int arg3, float farg0, float farg1) {
    struct Obj390 {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual char *v2(void *) = 0;
    };
    float d[4];
    float pos[2];
    char *obj;
    int color;
    float f1, f2, f3, f4;
    char *tbl = lbl_8032BFAC;
    float temp;
    if (arg3 != 0) tbl = lbl_8032BFA0;
    obj = ((Obj390 *)arg0)->v2(tbl);
    temp = farg0 * *(float *)(obj + 0x14);
    f3 = temp * lbl_805613E8;
    f4 = lbl_805613E8 * (farg0 * *(float *)(obj + 0x10));
    d[2] = arg2[0] * f3;
    d[3] = arg2[1] * f3;
    d[0] = arg2[1] * f4;
    d[1] = -(arg2[0] * f4);
    if (obj != 0) {
        color = ((int)(lbl_805613EC * farg1) << 24) | 0xFFFFFF;
        gameToScreenPosition(&pos[1], &pos[0], 0, d[2] + (arg1[0] - d[0]), d[3] + (arg1[1] - d[1]));
        updateDrawListActiveFlag(color, 0, pos[1], pos[0], lbl_805613E4, *(float *)(obj + 0x18), *(float *)(obj + 0x1C));
        gameToScreenPosition(&pos[1], &pos[0], 0, d[2] + (arg1[0] + d[0]), d[3] + (arg1[1] + d[1]));
        updateDrawListActiveFlag(color, 0, pos[1], pos[0], lbl_805613E4, *(float *)(obj + 0x20), *(float *)(obj + 0x1C));
        gameToScreenPosition(&pos[1], &pos[0], 0, (arg1[0] - d[0]) - d[2], (arg1[1] - d[1]) - d[3]);
        updateDrawListActiveFlag(color, 1, pos[1], pos[0], lbl_805613E4, *(float *)(obj + 0x18), *(float *)(obj + 0x24));
        gameToScreenPosition(&pos[1], &pos[0], 0, (arg1[0] + d[0]) - d[2], (arg1[1] + d[1]) - d[3]);
        updateDrawListActiveFlag(color, 1, pos[1], pos[0], lbl_805613E4, *(float *)(obj + 0x20), *(float *)(obj + 0x24));
    }
}
#pragma cplusplus reset
#pragma pop
/* Player slot of a racer vehicle: objects registered in the 8-entry object
 * table (registeredObjects, see getRegisteredObject/registerVehicleInObjectTable) carry their type at +0x1F0
 * and, for a player/racer vehicle (type 0x50), their split-screen player slot
 * in the low two bits of +0x260.  Anything that is not a racer vehicle reports
 * slot 0; the caller turns the slot into that player's 0x38-byte record
 * (getPlayerDrawListSlot). */
#pragma dont_inline on
/* Return the split-screen player slot (0-3) for a racer vehicle (type 0x50); non-racer vehicles report slot 0. */ int getRacerVehiclePlayerSlot(void *vehicle) {
    if (*(int *)((unsigned char *)vehicle + 0x1F0) == 0x50) {
        return *(unsigned char *)((unsigned char *)vehicle + 0x260) & 3;
    }
    return 0;
}
#pragma dont_inline reset

extern char lbl_8032BFB8[];
extern char lbl_8032BFC8[];
__declspec(section ".data") extern float s_floatEpsilon;
extern int gCarCount;
extern float lbl_805613E0;
extern float lbl_805613F0;
extern float lbl_805613F4;
extern float lbl_805613F8;
extern float lbl_805613FC;
extern float lbl_80561400;
extern float lbl_80561404;
extern float lbl_80561408;
extern void drawArtPanel(void *, int, int);
extern int getRegisteredObject(int);
extern int getRacerVehiclePlayerSlot(void *);
extern void *getPlayerDrawListSlot(long);
extern double mslSqrt(float x);
extern float PSVECMag(void *);
extern int isArenaSlotAvailable(int);
extern void DrawList_ResetAndBeginMode2(int);
extern int beginDrawListPass(int);
extern void DrawList_endMeshPass(void);
extern void DrawList_RestoreNormalMode(void);
extern void drawCarRadarBlip(void *, float *, float *, int, float, float);
extern double __fabs(double);
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling 603
#pragma cplusplus on
extern "C" void drawCarRadarPanel(void *arg0, int arg1, int arg2, float farg0) {
    struct Obj390 {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual char *v2(void *) = 0;
    };
    struct Vec2 {
        float x, y;
        Vec2() {}
        Vec2(float a, float b) : x(a), y(b) {}
    };
    struct Vec3 {
        float x, y, z;
    };
    struct Transform {
        float m[3][3];
        Vec3 origin;
        inline void transform(Vec3 *dst, const Vec3 *src) const {
            if (dst == src) {
                float x = m[0][2] * src->z + (m[0][0] * src->x + m[0][1] * src->y);
                float y = m[1][2] * src->z + (m[1][0] * src->x + m[1][1] * src->y);
                float z = m[2][2] * src->z + (m[2][0] * src->x + m[2][1] * src->y);
                dst->x = x;
                dst->y = y;
                dst->z = z;
            } else {
                dst->x = m[0][2] * src->z + (m[0][0] * src->x + m[0][1] * src->y);
                dst->y = m[1][2] * src->z + (m[1][0] * src->x + m[1][1] * src->y);
                dst->z = m[2][2] * src->z + (m[2][0] * src->x + m[2][1] * src->y);
            }
        }
        inline void transformInPlace(Vec3 *v) const {
            float x = v->z * m[0][2] + (v->x * m[0][0] + v->y * m[0][1]);
            float y = v->z * m[1][2] + (v->x * m[1][0] + v->y * m[1][1]);
            float z = v->z * m[2][2] + (v->x * m[2][0] + v->y * m[2][1]);
            v->x = x;
            v->y = y;
            v->z = z;
        }
    };
    struct Helper {
        static inline float remapClamp(float v, float inMin, float inMax, float outMin, float outMax) {
            float t = (v - inMin) / (inMax - inMin);
            if (1.0f < t) {
                t = 1.0f;
            }
            t = (t > 0.0f) ? t : 0.0f;
            return outMin + t * (outMax - outMin);
        }
    };

    char *o1 = ((Obj390 *)arg0)->v2(lbl_8032BFB8);
    drawArtPanel(o1, -1, arg1);
    char *o2 = ((Obj390 *)arg0)->v2(lbl_8032BFC8);

    Vec2 rectMin = *(Vec2 *)(o2 + 4);
    Vec2 rectMax;
    Vec2 fwd;
    Vec2 heading2D;
    Vec2 screenPos;
    Vec2 rectSize;
    rectSize.y = *(float *)(o2 + 0x14);
    rectSize.x = *(float *)(o2 + 0x10);
    rectMax.x = rectMin.x + rectSize.x;
    rectMax.y = rectMin.y + rectSize.y;

    char *ip = (char *)getPlayerDrawListSlot(getRacerVehiclePlayerSlot((void *)getRegisteredObject(arg2)));
    if (!((float)__fabs((double)*(float *)(ip + 0x18)) <= s_floatEpsilon) ||
        !((float)__fabs((double)*(float *)(ip + 0x20)) <= s_floatEpsilon)) {
        fwd.x = *(float *)(ip + 0x18);
        fwd.y = *(float *)(ip + 0x20);
        float inv = 1.0f / (float)mslSqrt(fwd.x * fwd.x + fwd.y * fwd.y);
        fwd.x *= inv;
        fwd.y *= inv;

        Transform xf;
        xf.m[2][0] = fwd.x;
        xf.m[2][1] = 0.0f;
        xf.m[2][2] = fwd.y;

        float fx = fwd.x;
        fwd.x = fwd.y;
        fwd.y = -fx;

        xf.m[0][0] = fwd.x;
        xf.m[0][1] = 0.0f;
        xf.m[0][2] = (float)fwd.y;
        xf.m[1][0] = 0.0f;
        xf.m[1][1] = 1.0f;
        xf.m[1][2] = 0.0f;

        xf.origin.x = *(float *)(ip + 0x24);
        xf.origin.y = *(float *)(ip + 0x28);
        xf.origin.z = *(float *)(ip + 0x2C);

        DrawList_ResetAndBeginMode2(arg1);
        if (beginDrawListPass(0x20) != 0) {
            for (int n = gCarCount - 1; n >= 0; n--) {
                char *cur = (char *)getRegisteredObject(n);
                if (isArenaSlotAvailable(n) != 0) {
                    Vec3 rotDir;
                    xf.transform(&rotDir, (const Vec3 *)(cur + 0x54));

                    heading2D.x = rotDir.x;
                    heading2D.y = rotDir.z * -1.0f;
                    float mag = (float)mslSqrt(heading2D.x * heading2D.x + heading2D.y * heading2D.y);
                    if (0.01f > mag) {
                        mag = 0.01f;
                    }
                    float k = 1.0f / mag;
                    heading2D.x *= k;
                    heading2D.y *= k;

                    Vec3 relPos;
                    relPos.x = *(float *)(cur + 0x60) - xf.origin.x;
                    relPos.y = *(float *)(cur + 0x64) - xf.origin.y;
                    relPos.z = *(float *)(cur + 0x68) - xf.origin.z;
                    xf.transformInPlace(&relPos);

                    float dist = PSVECMag(&relPos);
                    float scale = Helper::remapClamp(dist, 0.7f * farg0, 2.0f * farg0, 1.0f, 0.6f);
                    float alpha = Helper::remapClamp(dist, 2.0f * farg0, 6.0f * farg0, 1.0f, 0.3f);

                    if (dist > farg0) {
                        float len = PSVECMag(&relPos);
                        if (!((float)__fabs((double)len) <= s_floatEpsilon)) {
                            float s = farg0 / len;
                            relPos.x *= s;
                            relPos.y *= s;
                            relPos.z *= s;
                        }
                    }

                    screenPos.x = Helper::remapClamp(relPos.x, -farg0, farg0, rectMin.x, rectMax.x);
                    screenPos.y = Helper::remapClamp(relPos.z, farg0, -farg0, rectMin.y, rectMax.y);
                    drawCarRadarBlip(arg0, &screenPos.x, &heading2D.x, n == arg2, scale, alpha);
                }
            }
            DrawList_endMeshPass();
        }
        DrawList_RestoreNormalMode();
    }
}
#pragma cplusplus reset
