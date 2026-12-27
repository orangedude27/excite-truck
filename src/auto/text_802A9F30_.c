#include "revolution/MTX/mtxtypes.h"
#include "math.h"
extern char s_floatEpsilon[];
extern float sEffectHalf, sWaveAngleMax, sWavePhaseStep, sWaveScaleMax, sWaveScaleMin, sFixedWaveAngle, sWaveAmplitude, sWaveScaleFactor;
extern const double lbl_80564A40;
extern double sWaveAnglePeriod;
extern unsigned char gUseFixedWaveAngle;
extern unsigned char randomIntInRange(int, int, int);
extern float randFloatBetween(float, float);
extern double fmodThunk(float, double);
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct UnkAA9D4 { unsigned char pad[0xDC]; unsigned char active; unsigned char padDD[3]; float amount; unsigned char padE4[0x14]; float width, depth, height; } UnkAA9D4;
typedef union UnkAAF04Conversion { unsigned int words[2]; double value; } UnkAAF04Conversion;
typedef struct InitStruct {
    int field_00;
    int field_04;
    float field_08;
    float field_0C;
    Vec vA;
    Vec vB;
    Vec vC;
    float field_34;
    float pad38[3];
    int field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float pad80[3];
} InitStruct;

/* The handle block the UI stun-part effect keeps: an 8-byte block allocated
 * under the name "uistuntpart", holding the two "partman" particle systems
 * createParticleEffect made for it (global gUiStunParts). */
typedef struct {
    int spark;     /* "invcblespark", drawn with spark.tex */
    int entryPuff; /* the entry puff, drawn with entrypuff.tex */
} UiStunParts;

extern const char lbl_80349DC8[];
extern const char lbl_80349DFC[], lbl_80349E24[], lbl_80349E18[], lbl_80349E08[];
extern float lbl_8055CC80;
extern int lbl_8055CC60, lbl_8055CC64;
extern float sFloatZero, sEffectHalf, sUnity, sWaveAngleMax, lbl_80564A04, lbl_80564A58, sWaveScaleMax, lbl_80564A6C, lbl_80564A70, lbl_80564A74, lbl_80564A78, lbl_80564A7C, lbl_80564A80, lbl_80564A84, lbl_80564A88, sWaveScaleMin, lbl_80564A90, lbl_80564A94;
extern void *operatorNewArray(int, const char *);
extern void *operatorNew(int, const char *);
extern void clearEffectArgs(void *);
extern void *constructNewArray(void *, void (*)(void), void *, int, int);
extern int RegisterTextureByName(const char *, int);
extern void noopCarEffectEntryCtor(void);
extern void initCarEffectEntries(void);
extern void Event_RegisterHandler(void *, int);
extern void *getSceneState(void);
extern int createParticleEffect(void *, const void *, const void *, ...);

void drawEmittersByTexture(int);
int setViewRangeEnabled(int);
int setModelColor(int);
void getViewScaleRange(int *, int *, int *);
void setViewScaleRange(float, float, float);
extern int gSavedTintDrawState[4];
extern unsigned char gSavedScaleOnFlag;
extern float sUnity;
extern float sTintScaleRange;
void destroyEffect(int);
void fn_80128668(void *);
extern void *gUiStunParts;
extern int gCarEffectEntries;
void endParticleUpdatePass(void);
__declspec(section ".sdata") extern float sFloatZero;
s32 fn_802A9F30(void *arg0)
{
  extern double lbl_805649E8;
  UnkAAF04Conversion conversion;
  s32 offset = (*((s32 *) arg0)) * 0x108;
  if (gCarEffectEntries || conversion.value)
  {
    conversion.words[1] = *((u8 *) (((u8 *) arg0) + 8));
    *((u8 *) (((u8 *) (gCarEffectEntries + ((*((s32 *) arg0)) * 0x108))) + 0xC4)) = 1;
    *((f32 *) (((u8 *) (gCarEffectEntries + offset)) + 0xD8)) = (f32) (conversion.value - lbl_805649E8);
    *((f32 *) (((u8 *) (gCarEffectEntries + offset)) + 0xD4)) = *((f32 *) (((u8 *) arg0) + 4));
    conversion.words[0] = 0x43300000;
    return 0xC;
  }
  else
  {
    conversion.words[1] = *((u8 *) (((u8 *) arg0) + 8));
    *((u8 *) (((u8 *) (gCarEffectEntries + offset)) + 0xC4)) = 1;
    *((f32 *) (((u8 *) (gCarEffectEntries + offset)) + 0xD8)) = (f32) (conversion.value - lbl_805649E8);
    *((f32 *) (((u8 *) (gCarEffectEntries + offset)) + 0xD4)) = *((f32 *) (((u8 *) arg0) + 4));
    conversion.words[0] = 0x43300000;
    return 0xC;
  }
}

s32 activateTrailEventHandler(s32 *args) {
    extern int gCarEffectEntries;
    /* Event handler (id 0x10, 4 payload bytes): mark the trail-state record of
       car-effect entry args[0] active (byte 0xDC of its 0x108-byte entry). */
    ((UnkAA9D4 *)(gCarEffectEntries + (*args * 0x108)))->active = 1;
    return 4;
}

#pragma opt_propagation off
/* Trail-state callback (registered with id 0x11): args[0] selects a 0x108-byte
 * per-entry record in gCarEffectEntries; set that record's flag byte at 0xEC and copy
 * the low byte of args[1] into its byte at 0xF4. Returns 8 bytes of args consumed. */
/* Event handler (id 0x11) for the stunt-car effect state: for the entry named by payload[0], set the stun-spark trigger flag (+0xEC) and store payload[1]'s low byte (+0xF4); reports 8 payload bytes consumed. */ s32 stunSparkEventHandler(void *payload) {
    extern int gCarEffectEntries;
    unsigned char partValue = *((unsigned char *)payload + 4);
    int entryOffset = *(int *)payload * 0x108;
    register unsigned char triggerFlag = 1;
    *(unsigned char *)(gCarEffectEntries + entryOffset + (s32)0xEC) = triggerFlag;
    *(unsigned char *)(gCarEffectEntries + entryOffset + (unsigned)0xF4) = partValue;
    return 8;
}
#pragma opt_propagation reset
/* Clears the per-entry state block (0x00..0xD8) to the default float zero value. */
/* Clears one per-object effect state record: zeroes the floats at 0x00..0xD8 and the active byte at 0xC4 of the 0x108-byte entry. */ void clearEffectEntryState(void *stateEntry) {
    float zeroValue = sFloatZero;
    int byteOffset;
    for (byteOffset = 0; byteOffset <= 0xC0; byteOffset += 4) *(float *)((char *)stateEntry + byteOffset) = zeroValue;
    *(unsigned char *)((char *)stateEntry + 0xC4) = 0;
    *(float *)((char *)stateEntry + 0xCC) = zeroValue;
    *(float *)((char *)stateEntry + 0xC8) = zeroValue;
    *(float *)((char *)stateEntry + 0xD0) = zeroValue;
    *(float *)((char *)stateEntry + 0xD4) = zeroValue;
    *(float *)((char *)stateEntry + 0xD8) = zeroValue;
}

#pragma scheduling invalid_target
/* Reset the trail-state block (0xDC..0xE8) of a per-object effect entry: clear
 * the active byte at 0xDC, zero the amount at 0xE0, seed the phase at 0xE4 with
 * 0.5, and set the color word at 0xE8 to -1. */
/* Reset a car-effect entry's trail state (0xDC..0xE8): clear the active byte, zero the amount, seed the phase at 0.5 and set the color word to -1. */ void resetEffectTrailState(void *effectEntry) {
    extern float sFloatZero;
    extern float sEffectHalf;
    float initialPhase;
    float initialAmount;
    initialAmount = sFloatZero;
    initialPhase = sEffectHalf;
    *(unsigned char *)((char *)effectEntry + 0xDC) = 0;
    *(float *)((char *)effectEntry + 0xE0) = initialAmount;
    *(float *)((char *)effectEntry + 0xE4) = initialPhase;
    *(int *)((char *)effectEntry + 0xE8) = -1;
}
#pragma scheduling on
/* Clear the stun-part entry's active flag (+0xEC) and zero its accumulated value (+0xF0). */ void resetStunEntryState(void *entry) {
    extern float sFloatZero;
    float value = sFloatZero;
    /* Reset the stun-part entry: clear the flag at +0xEC and zero its
     * accumulated value at +0xF0 (sFloatZero is 0.0f). */
    *(unsigned char *)((char *)entry + 0xEC) = 0;
    *(float *)((char *)entry + 0xF0) = value;
}

extern float PSVECDotProduct(const void *, const void *);
#pragma push
#pragma processor 750
#pragma opt_propagation off
/* Reconstruct a vector from its projections onto two basis vectors: out = basis0*(vec·basis0) + basis1*(vec·basis1). */ void reconstructVectorFromProjections(Vec *out, Vec *vec, Vec *basis0, Vec *basis1) {
    float term0[3];
    float term1[3];
    float dot0;
    float dot1;

    dot0 = PSVECDotProduct(vec, basis0);
    dot1 = PSVECDotProduct(vec, basis1);
    term0[0] = basis0->x * dot0;
    term0[1] = basis0->y * dot0;
    term0[2] = basis0->z * dot0;
    term1[0] = basis1->x * dot1;
    term1[1] = basis1->y * dot1;
    term1[2] = basis1->z * dot1;
    out->x = term0[0] + term1[0];
    out->y = term0[1] + term1[1];
    out->z = term0[2] + term1[2];
}
#pragma opt_propagation reset
#pragma pop
void updateCarEffectExtents(unsigned int index) {
    /* Compute and store the X/Y/Z extents (max minus min) of the car effect
       entry for this index, using the bounding box of its source model. */
    extern int gCarEffectEntries;
    extern int gCarEffectIdTable[];
    extern int getRenderObjectModel(int);
    extern void MRModel_GetBoundingBoxArray(int, float *);
    float boundingBox[8];
    int *effectEntry = (int *)(gCarEffectEntries + index * 0x108);
    int sourceObject = getRenderObjectModel(index < 8 ? gCarEffectIdTable[index] : 0);
    MRModel_GetBoundingBoxArray(sourceObject, boundingBox);
    *(float *)((char *)effectEntry + 0xF8) = boundingBox[1] - boundingBox[0];
    *(float *)((char *)effectEntry + 0x100) = boundingBox[3] - boundingBox[2];
    *(float *)((char *)effectEntry + 0xFC) = boundingBox[5] - boundingBox[4];
}

extern void PSVECNormalize(void *, void *);
extern void PSVECCrossProduct(void *, void *, void *);
extern float PSVECMag(float *);
extern void emitEffectEntryFullSpread(long, void *, void *, float, float, long, long, long, float, float, float, float, float, float, float, float);
extern float lbl_805649F8;
extern float lbl_80564A04;
extern float lbl_80564A08;
extern double lbl_80564A10;
extern float lbl_80564A18;
extern float lbl_80564A1C;
extern float lbl_80564A20;
extern float lbl_80564A24;
extern float lbl_80564A28;
extern float lbl_80564A2C;
extern float lbl_80564A30;
extern float sWavePhaseStep;
extern float lbl_80564A38;
extern float lbl_8055CC68;
static inline void transform_802AA25C(float *m, float *src, float *dst) {
    if (src == dst) {
        float x = dst[0], y = dst[1], z = dst[2];
        dst[0] = z * m[6] + (x * m[0] + y * m[3]);
        dst[1] = z * m[7] + (x * m[1] + y * m[4]);
        dst[2] = z * m[8] + (x * m[2] + y * m[5]);
    } else {
        dst[0] = src[2] * m[6] + (src[0] * m[0] + src[1] * m[3]);
        dst[1] = src[2] * m[7] + (src[0] * m[1] + src[1] * m[4]);
        dst[2] = src[2] * m[8] + (src[0] * m[2] + src[1] * m[5]);
    }
}
#pragma processor 750
#pragma use_lmw_stmw off
#pragma opt_common_subs off
void fn_802AA25C(void *arg0, void *arg1, float farg0) {
    Vec arr[2];
    Vec best[2];
    Vec v5C;
    Vec v50;
    Vec c;
    Vec a;
    Vec b;
    Vec mid;
    Vec callpos;
    Vec calldir;
    float absDelta;
    float f29;
    int i;
    unsigned int ui;
    float *temp;

    temp = (float *)((char *)arg0 + 0xC0);
    *temp = (float)fmodThunk(*temp + lbl_80564A08 * farg0, lbl_80564A10);
    if (*(float *)((char *)arg0 + 0xD4) >= lbl_80564A18 && *(float *)((char *)arg0 + 0xD8) == 0.0f && *(unsigned char *)((char *)arg0 + 0xC4) != 0) {
        float var_f4;
        float var_f3;
        float temp2;
        temp2 = *(float *)((char *)arg0 + 0xC8) + lbl_80564A04 * farg0;
        var_f4 = temp2;
        *(unsigned char *)((char *)arg0 + 0xC4) = 0;
        var_f4 = (var_f4 < 1.0f) ? var_f4 : 1.0f;
        *(float *)((char *)arg0 + 0xC8) = var_f4;
        var_f3 = (*(float *)((char *)arg0 + 0xD4) - lbl_80564A18) / lbl_80564A1C;
        var_f3 = (1.0f < var_f3) ? 1.0f : var_f3;
        var_f3 = (var_f3 > 0.0f) ? var_f3 : 0.0f;
        *(float *)((char *)arg0 + 0xCC) = sFloatZero + var_f3 * (var_f4 - sFloatZero);
    } else {
        float var_f3_2;
        float var_f1;
        var_f3_2 = *(float *)((char *)arg0 + 0xC8) - lbl_80564A20 * farg0;
        var_f3_2 = (var_f3_2 > 0.0f) ? var_f3_2 : 0.0f;
        *(float *)((char *)arg0 + 0xC8) = var_f3_2;
        var_f1 = *(float *)((char *)arg0 + 0xCC) - lbl_80564A20 * farg0;
        var_f1 = (var_f1 > 0.0f) ? var_f1 : 0.0f;
        *(float *)((char *)arg0 + 0xCC) = var_f1;
    }
    if (*(unsigned char *)((char *)arg1 + 0x118) != 0) {
        *(float *)((char *)arg0 + 0xCC) = 0.0f;
    }
    if (*(long *)((char *)arg1 + 0x68) & 8) {
        *(float *)((char *)arg0 + 0xCC) = 0.0f;
    }
    if (*(float *)((char *)arg0 + 0xCC) >= lbl_80564A24) {
        arr[0].y = 0.0f;
        arr[0].x = *(float *)((char *)arg1 + 0xAC);
        arr[1].x = *(float *)((char *)arg1 + 0x124);
        arr[0].z = *(float *)((char *)arg1 + 0xB4);
        arr[1].y = 0.0f;
        arr[1].z = *(float *)((char *)arg1 + 0x12C);
        {
            float *m = (float *)arg1;
            float *src = (float *)arr;
            float *dst = (float *)&arr[0];
            if (src == dst) {
                float x = dst[0], y = dst[1], z = dst[2];
                float tx = z * m[6] + (x * m[0] + y * m[3]);
                float ty = z * m[7] + (x * m[1] + y * m[4]);
                float tz = z * m[8] + (x * m[2] + y * m[5]);
                dst[0] = tx;
                dst[1] = ty;
                dst[2] = tz;
            } else {
                float tx = src[2] * m[6] + (src[0] * m[0] + src[1] * m[3]);
                float ty = src[2] * m[7] + (src[0] * m[1] + src[1] * m[4]);
                float tz = src[2] * m[8] + (src[0] * m[2] + src[1] * m[5]);
                dst[0] = tx;
                dst[1] = ty;
                dst[2] = tz;
            }
        }
        {
            float *m = (float *)arg1;
            float *src = (float *)(arr + 1);
            float *dst = (float *)&arr[1];
            if (src == dst) {
                float x = dst[0], y = dst[1], z = dst[2];
                float tx = z * m[6] + (x * m[0] + y * m[3]);
                float ty = z * m[7] + (x * m[1] + y * m[4]);
                float tz = z * m[8] + (x * m[2] + y * m[5]);
                dst[0] = tx;
                dst[1] = ty;
                dst[2] = tz;
            } else {
                float tx = src[2] * m[6] + (src[0] * m[0] + src[1] * m[3]);
                float ty = src[2] * m[7] + (src[0] * m[1] + src[1] * m[4]);
                float tz = src[2] * m[8] + (src[0] * m[2] + src[1] * m[5]);
                dst[0] = tx;
                dst[1] = ty;
                dst[2] = tz;
            }
        }
        ((void (*)(void *, void *, void *, void *))reconstructVectorFromProjections)(&v5C, (char *)arg1 + 0x40, arg1, (char *)arg1 + 0x18);
        if (PSVECDotProduct(&v5C, &v5C) > lbl_80564A28) {
            float dot;
            PSVECNormalize(&v5C, &v5C);
            dot = PSVECDotProduct(&v5C, (char *)arg1 + 0x18);
            *(float *)((char *)arg0 + 0xD0) = (0.0f > dot) ? 0.0f : dot;
            f29 = lbl_80564A2C;
            PSVECCrossProduct(&v5C, (char *)arg1 + 0xC, &v50);
            for (ui = 0; ui < 2; ui++) {
                float mag = PSVECMag((float *)&arr[ui]);
                float cosv = (float)fabs(PSVECDotProduct(&v50, &arr[ui]) / mag);
                if (cosv > f29) {
                    f29 = cosv;
                    best[0].x = arr[ui].x;
                    best[0].y = arr[ui].y;
                    best[0].z = arr[ui].z;
                    best[1].x = arr[ui].x * -1.0f;
                    best[1].y = arr[ui].y * -1.0f;
                    best[1].z = arr[ui].z * -1.0f;
                }
            }
            *(float *)((char *)arg0 + 0) = best[0].x + *(float *)((char *)arg1 + 0x24);
            *(float *)((char *)arg0 + 4) = best[0].y + *(float *)((char *)arg1 + 0x28);
            *(float *)((char *)arg0 + 8) = best[0].z + *(float *)((char *)arg1 + 0x2C);
            *(float *)((char *)arg0 + 0xC) = best[1].x + *(float *)((char *)arg1 + 0x24);
            *(float *)((char *)arg0 + 0x10) = best[1].y + *(float *)((char *)arg1 + 0x28);
            *(float *)((char *)arg0 + 0x14) = best[1].z + *(float *)((char *)arg1 + 0x2C);
            absDelta = (float)fabs(farg0);
            {
                int offset = 0x18;
                for (i = 1; i < 8; i++) {
                    float t28 = (float)i / 8.0f;
                    float *dst = (float *)((char *)arg0 + offset);
                    float magNeg;
                    float p10;
                    float p11;
                    a = *(Vec *)((char *)arg1 + 0x40);
                    b = v5C;
                    magNeg = -PSVECMag((float *)((char *)arg1 + 0x34)) * lbl_8055CC68;
                    p11 = 1.0f * ((1.0f - t28) * magNeg);
                    p10 = 1.0f * (t28 * magNeg);
                    a.x *= p10; a.y *= p10; a.z *= p10;
                    b.x *= p11; b.y *= p11; b.z *= p11;
                    c.x = b.x + a.x; c.y = b.y + a.y; c.z = b.z + a.z;
                    *(float *)((char *)arg0 + offset) = dst[-6] + c.x / 8.0f;
                    dst[1] = dst[-5] + c.y / 8.0f;
                    dst[2] = dst[-4] + c.z / 8.0f;
                    dst[3] = dst[-3] + c.x / 8.0f;
                    dst[4] = dst[-2] + c.y / 8.0f;
                    dst[5] = dst[-1] + c.z / 8.0f;
                    if (absDelta > *(float *)s_floatEpsilon) {
                        if (randFloatBetween(0.0f, 1.0f) < *(float *)((char *)arg0 + 0xCC) * *(float *)((char *)arg0 + 0xD0) && randFloatBetween(0.0f, 1.0f) > t28) {
                            float f18 = randFloatBetween(sWavePhaseStep, lbl_80564A38);
                            mid.x = dst[0] + f18 * (dst[3] - dst[0]);
                            mid.y = dst[1] + f18 * (dst[4] - dst[1]);
                            mid.z = dst[2] + f18 * (dst[5] - dst[2]);
                            mid.x += *(float *)((char *)arg1 + 0xC) * -1.0f;
                            mid.y += *(float *)((char *)arg1 + 0x10) * -1.0f;
                            mid.z += *(float *)((char *)arg1 + 0x14) * -1.0f;
                            calldir = *(Vec *)((char *)arg1 + 0x34);
                            callpos = mid;
                            ((void (*)(int, Vec *, Vec *))emitEffectEntryFullSpread)(*(int *)((char *)gUiStunParts + 4), &callpos, &calldir);
                        }
                    }
                    offset += 0x18;
                }
            }
            return;
        }
        *(float *)((char *)arg0 + 0xD0) = 0.0f;
    }
}

#pragma push
#pragma processor 750
/* Per-frame update for the stun spark emitter: ramp the emission amount toward 0 or 1, then place the emitter in the object's local space and dispatch a particle emission when the amount clears a random threshold. */ void updateStunSparkEmitter(UnkAA9D4 *arg0, void *arg1, float delta) {
    extern float sEffectHalf, lbl_80564A08, lbl_80564A04, lbl_80564A48, lbl_80564A4C, lbl_80564A50;
    extern float randFloatBetween(float, float);
    extern void emitEffectEntryJittered(int, Vec *, Vec *, float);
    /* Per-frame emitter update: ramp the emission amount toward 0 or 1 at
     * 8.0/sec (clamped), then, while the amount is above a random threshold,
     * place the emitter in the object's local space (forward*halfWidth,
     * side*halfDepth, up*randomHeight) and dispatch an emission at that point. */
    Vec pos, dir, callpos, calldir, side, forward;
    float width = sEffectHalf * arg0->width;
    float depth = sEffectHalf * arg0->depth;
    float height = sEffectHalf * arg0->height;
    float v, angle, scale;

    if (arg0->active) {
        float stp;
        v = arg0->amount;
        stp = lbl_80564A08 * delta;
        arg0->active = 0;
        arg0->amount = (v += stp) < 1.0f ? v : 1.0f;
    } else {
        v = arg0->amount - lbl_80564A08 * delta;
        arg0->amount = v > sFloatZero ? v : sFloatZero;
    }

    if ((float)fabs(delta) <= *(float *)s_floatEpsilon) return;
    if (!(randFloatBetween(sFloatZero, sUnity) < arg0->amount)) return;

    angle = randFloatBetween(lbl_80564A48, lbl_80564A4C);
    forward = *(Vec *)arg1;
    side = *(Vec *)((char *)arg1 + 0x18);
    pos = *(Vec *)((char *)arg1 + 0x24);

    scale = width * (float)cos(angle);
    pos.x += forward.x * scale;
    pos.y += forward.y * scale;
    pos.z += forward.z * scale;

    scale = depth * (float)sin(angle);
    pos.x += side.x * scale;
    pos.y += side.y * scale;
    pos.z += side.z * scale;

    scale = randFloatBetween(sFloatZero, lbl_80564A04 * height);
    pos.x += *(float *)((char *)arg1 + 0xC) * scale;
    pos.y += *(float *)((char *)arg1 + 0x10) * scale;
    pos.z += *(float *)((char *)arg1 + 0x14) * scale;

    dir = *(Vec *)((char *)arg1 + 0x34);
    if (*(float *)((char *)arg1 + 0x4C) >= lbl_80564A50 - *(float *)s_floatEpsilon) {
        calldir = dir;
        callpos = pos;
        emitEffectEntryJittered(*(int *)gUiStunParts, &callpos, &calldir, sUnity);
    }
}
#pragma pop

#pragma push
#pragma processor 750
void updateEffectEntryFade(void *effectEntry, void *truck, float frameTime) {
    /* Fade ramp for one per-object effect entry: while the entry's trigger flag
       (+0xEC) is set, ramp its fade amount (+0xF0) up toward 1.0 (sUnity)
       at 2.0/sec (lbl_80564A04) and clear the flag; otherwise ramp it down toward
       0.0 (sFloatZero) while the truck's state byte (+0x118) is clear, or snap it
       to 0.0 when that byte is set or the truck's flags (+0x68) have bit 3. */
    struct EffectEntry {
        unsigned char pad0[0xEC];
        unsigned char m_triggerFlag;   /* +0xEC: ramp up when set; cleared here */
        unsigned char pad1[3];
        float m_fadeAmount;            /* +0xF0: clamped to [0.0, 1.0] */
    };
    struct TruckState {
        unsigned char pad0[0x68];
        unsigned int m_flags;          /* +0x68: bit 3 forces the fade to 0 */
        unsigned char pad1[0xAC];
        unsigned char m_state;         /* +0x118: set forces the fade to 0 */
    };
    extern void getPlayerConfigLong(int);
    extern float sFloatZero, sUnity, lbl_80564A04;  /* 0.0, 1.0, 2.0 */
    struct EffectEntry *entry = (struct EffectEntry *)effectEntry;
    struct TruckState *truckState = (struct TruckState *)truck;
    volatile unsigned char *triggerFlag = &entry->m_triggerFlag;
    volatile float *fadeAmount = &entry->m_fadeAmount;
    getPlayerConfigLong(0);            /* result unused (present in the original) */
    if (*triggerFlag) {
        float limit, current, delta, step;
        step = *(volatile float *)&lbl_80564A04;
        current = *fadeAmount;
        delta = step * frameTime;
        limit = *(volatile float *)&sUnity;
        *triggerFlag = 0;
        current += delta;
        entry->m_fadeAmount = current < limit ? current : limit;
    } else if (truckState->m_state) {
        entry->m_fadeAmount = sFloatZero;
    } else {
        float limit, current, delta, step;
        step = *(volatile float *)&lbl_80564A04;
        current = *fadeAmount;
        delta = step * frameTime;
        limit = *(volatile float *)&sFloatZero;
        current -= delta;
        entry->m_fadeAmount = current > limit ? current : limit;
    }
    if (truckState->m_flags & 8)
        entry->m_fadeAmount = sFloatZero;
}
#pragma push
#pragma cplusplus on
#pragma fp_relaxed off
extern "C" void GetPlayerCarIndex(int);
extern "C" void DrawList_ResetAndBeginMode2(int);
extern "C" void beginDrawListPass(int);
extern "C" void updateDrawListActiveFlag(unsigned int, int, float, float, float, float, float);
extern "C" void DrawList_endMeshPass(void);
extern "C" void DrawList_RestoreNormalMode(void);
extern "C" int lbl_8055CC60, lbl_8055CC70, lbl_8055CC74, lbl_8055CC78;
extern "C" float lbl_8055CC6C;
extern "C" void fn_802AAD5C(int arg0, int arg1, int arg2) {
    f32 __repair_pin_1 = 255.0f; f32 __repair_pin_0 = 0.125f;
    struct LocalHelper {
        static inline int roundInt(float x) {
            return (int)(x < 0.0f ? x - 0.5f : 0.5f + x);
        }
        static inline unsigned int packColor(int a, int r, int g, int b) {
            return ((((unsigned int)(g & 0xFF)) << 8) | ((unsigned int)(b & 0xFF))) | ((((unsigned int)(a & 0xFF)) << 24) | (((unsigned int)(r & 0xFF)) << 16));
        }
    };
    float *arg;
    volatile float sp10, spC, sp8;
    int i;
    DrawList_ResetAndBeginMode2(lbl_8055CC60);
    GetPlayerCarIndex(-1);
    if (*(float *)((char *)arg1 + 0xCC) > 0.01f) {
        float baseV;
        beginDrawListPass(0x10);
        baseV = *(float *)((char *)arg1 + 0xC0);
        arg = (float *)arg1;
        for (i = 0; i < 0x10; i++, arg += 3) {
            int n = 0;
            float t, falpha;
            int alpha;
            unsigned char r, g, b;
            unsigned int color;
            float px = arg[0];
            float pz = arg[2];
            float py = arg[1];
            sp8 = px;
            spC = py;
            sp10 = pz;
            if (i > 1) {
                n = (0x10 - (i + 1)) / 2;
            }
    unsigned int lo, hi;
            r = lbl_8055CC70;
            g = lbl_8055CC78;
            b = lbl_8055CC74;
            t = (float)n * (__repair_pin_0 = 0.125f);
            falpha = lbl_8055CC6C * (t * ((__repair_pin_1 = 255.0f) * (*(float *)((char *)arg1 + 0xCC) * *(float *)((char *)arg1 + 0xD0))));
            alpha = LocalHelper::roundInt(falpha);
            color = LocalHelper::packColor(alpha, r, g, b);
            updateDrawListActiveFlag(color, 1, sp8, spC, sp10, (i % 2) ? 0.0f : 1.0f, baseV - t);
        }
        DrawList_endMeshPass();
    }
    DrawList_RestoreNormalMode();
}
#pragma pop
/* Reserved draw step in the stunt-car effect pass: receives the draw list, a
   per-object effect entry and the source object, but does nothing in this build. */
/* Reserved per-object draw step in the stunt-car effect pass: drawCarEffects calls it between the air-stream trail (fn_802AAD5C) and the entry-puff quads (fn_802AAF04) for every object, but it draws nothing in this build. */ void reservedCarEffectDrawStep(int drawList, int entry, int object) {}

extern int lbl_8055CC64;
extern float sFloatZero, sEffectHalf, lbl_805649F8, sUnity;
extern float lbl_80564A20, sWavePhaseStep, lbl_80564A4C, lbl_80564A54;
extern float lbl_80564A58, lbl_80564A5C, lbl_80564A60, lbl_80564A64;
extern __declspec(section ".sdata2") const double lbl_80564A40;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void fn_802AAF04(int arg0, int arg1, int arg2)
{
  extern void DrawList_ResetAndBeginMode2(int);
  extern void beginDrawListPass(int);
  extern void updateDrawListActiveFlag(unsigned int, int, float, float, float, float, float);
  double sp68;
  extern void DrawList_endMeshPass(void);
  extern void DrawList_RestoreNormalMode(void);
  extern int lbl_8055CC64;
  extern float sFloatZero;
  extern float sEffectHalf;
  extern float lbl_805649F8;
  extern float sUnity;
  extern float lbl_80564A20;
  extern float sWavePhaseStep;
  extern float lbl_80564A4C;
  extern float lbl_80564A54;
  extern float lbl_80564A58;
  extern float lbl_80564A5C;
  extern float lbl_80564A60;
  extern float lbl_80564A64;
  extern const double lbl_80564A40;
  register char *obj = (char *) arg1;
  char *data = (char *) arg2;
  struct 
  {
    float sp8[6];
    unsigned int words[12];
    UnkAAF04Conversion conv;
  } frame;
  double sp98;
  double sp90;
  double sp88;
  double sp80;
  double sp78;
  double sp70;
  double sp60;
  double sp58;
  double temp_f15;
  float *var_r29;
  float temp_f14;
  float temp_f16;
  float temp_f17;
  float temp_f18;
  float temp_f19;
  float temp_f20;
  float temp_f26;
  float temp_f27;
  float temp_f28;
  float temp_f21;
  float temp_f21_2;
  float temp_f22;
  float temp_f23;
  float temp_f24;
  float temp_f25;
  float temp_f29;
  float temp_f2;
  float temp_f30;
  float temp_f31;
  float temp_f4;
  float temp_f6;
  float var_f0;
  float var_f1;
  float var_f1_2;
  float var_f21;
  float var_f4;
  unsigned int color;
  int var_r28;
  int var_r27;
  int var_r26;
  frame.words[0] = *((unsigned int *) (data + 0));
  frame.words[1] = *((unsigned int *) (data + 4));
  frame.words[2] = *((unsigned int *) (data + 8));
  frame.words[3] = *((unsigned int *) (data + 0xC));
  frame.words[4] = *((unsigned int *) (data + 0x10));
  frame.words[5] = *((unsigned int *) (data + 0x14));
  frame.words[6] = *((unsigned int *) (data + 0x18));
  frame.words[7] = *((unsigned int *) (data + 0x1C));
  frame.words[8] = *((unsigned int *) (data + 0x20));
  frame.words[9] = *((unsigned int *) (data + 0x24));
  frame.words[10] = *((unsigned int *) (data + 0x28));
  frame.words[11] = *((unsigned int *) (data + 0x2C));
  if ((*((float *) (obj + 0xF0))) > lbl_80564A58)
  {
    DrawList_ResetAndBeginMode2(lbl_8055CC64);
    var_r28 = 0;
    sp58 = (double) (*((float *) (&frame.words[9])));
    temp_f20 = *((float *) (&frame.words[0]));
    temp_f24 = sEffectHalf;
    sp60 = (double) (*((float *) (&frame.words[1])));
    temp_f25 = lbl_80564A64;
    temp_f26 = *((float *) (&frame.words[3]));
    temp_f27 = *((float *) (&frame.words[4]));
    temp_f28 = *((float *) (&frame.words[5]));
    sp68 = (double) (*((float *) (&frame.words[10])));
    sp70 = (double) (*((float *) (&frame.words[2])));
    sp78 = (double) (*((float *) (&frame.words[11])));
    sp80 = (double) (*((float *) (&frame.words[6])));
    temp_f29 = lbl_80564A54;
    sp88 = (double) (*((float *) (&frame.words[7])));
    temp_f30 = sFloatZero;
    sp90 = (double) (*((float *) (&frame.words[8])));
    temp_f31 = sUnity;
    sp98 = (double) sWavePhaseStep;
    temp_f19 = lbl_805649F8;
    temp_f16 = lbl_80564A20;
    temp_f17 = lbl_80564A60;
    temp_f18 = lbl_80564A5C;
    temp_f15 = lbl_80564A40;
    do
    {
      beginDrawListPass(0xA);
      var_r27 = 0;
      loop_3:
      frame.conv.words[0] = 0x43300000;

      frame.conv.words[1] = ((unsigned int) var_r27) ^ 0x80000000;
      temp_f14 = (float) (frame.conv.value - temp_f15);
      if (var_r28 == 0)
      {
        var_f1 = sFloatZero;
      }
      else
      {
        var_f1 = lbl_80564A4C;
      }
      var_f21 = (temp_f18 + (temp_f17 * ((temp_f14 - temp_f31) / temp_f16))) + var_f1;
      if ((*((unsigned char *) (obj + 0xF4))) != 0)
      {
        var_f21 *= temp_f19;
      }
      temp_f2 = (float) cos(var_f21);
      temp_f21 = ((*((float *) (obj + 0xFC))) * temp_f2) * temp_f24;
      temp_f6 = ((*((float *) (obj + 0xFC))) * ((float) sin(var_f21))) * temp_f24;
      var_r29 = frame.sp8;
      temp_f21_2 = (((float) sp58) + (temp_f20 * temp_f21)) + (((float) sp80) * temp_f6);
      temp_f22 = (((float) sp68) + (((float) sp60) * temp_f21)) + (((float) sp88) * temp_f6);
      temp_f23 = (((float) sp78) + (((float) sp70) * temp_f21)) + (((float) sp90) * temp_f6);
      temp_f14 *= (float) sp98;
      var_r26 = 0;
      do
      {
        var_r29[0] = temp_f21_2;
        var_r29[1] = temp_f22;
        var_r29[2] = temp_f23;
        if (var_r26 != 0)
        {
          var_f1_2 = ((*((float *) (obj + 0x100))) * temp_f24) - temp_f25;
        }
        else
        {
          var_f1_2 = temp_f25 + ((*((float *) (obj + 0x100))) * temp_f24);
        }
        var_r29[0] = var_r29[0] + (temp_f26 * var_f1_2);
        temp_f4 = temp_f29 * (*((float *) (obj + 0xF0)));
        var_r29[1] = var_r29[1] + (temp_f27 * var_f1_2);
        var_r29[2] = var_r29[2] + (temp_f28 * var_f1_2);
        if (temp_f4 < temp_f30)
        {
          var_f0 = temp_f4 - temp_f24;
        }
        else
        {
          var_f0 = temp_f24 + temp_f4;
        }
        color = ((((int) var_f0) << 0x18) | 0xFF0000) | 0xFFFF;
        if (var_r26 != 0)
        {
          var_f4 = sUnity;
        }
        else
        {
          var_f4 = sFloatZero;
        }
        updateDrawListActiveFlag(color, 1, var_r29[0], var_r29[1], var_r29[2], var_f4, temp_f31 - temp_f14);
        var_r26 += 1;
        var_r29 += 3;
      }
      while (var_r26 < 2);
      var_r27 += 1;
      if (var_r27 < 5)
      {
        goto loop_3;
      }
      DrawList_endMeshPass();
      ++var_r28;
    }
    while (var_r28 < 2);
    DrawList_RestoreNormalMode();
  }
}

#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
/* Sets up the stunt-car effects: builds the "efxstuntcar" entry array, creates the two stun-part particle effects, registers the airstrm/entrypuff textures and the effect/trail/spark event handlers. */ void initStuntCarEffects(void) {
    struct {
        Vec v[4];
        InitStruct s2;
        InitStruct s1;
    } frame;
    void *entriesBuffer;
    int *stunPartEntries;
    register int two;
    register int five;
    float tempA;
    float tempB;
    entriesBuffer = operatorNewArray(0x850, "efxstuntcar");
    gCarEffectEntries = (int)constructNewArray(entriesBuffer, noopCarEffectEntryCtor, 0, 0x108, 8);
    stunPartEntries = (int *)operatorNew(8, "stuntpart");
    if (stunPartEntries != NULL) {
        clearEffectArgs(&frame.s1);
        two = 2;
        five = 5;
        frame.s1.field_04 = 0x12C;
        frame.s1.field_08 = sWaveScaleMax;
        frame.s1.field_0C = sUnity;
        frame.s1.field_00 = two;
        frame.s1.field_48 = sEffectHalf;
        frame.s1.field_44 = five;
        frame.v[2].x = sFloatZero;
        frame.v[2].y = sUnity;
        frame.v[2].z = sFloatZero;
        frame.s1.vA.x = sFloatZero;
        frame.s1.vA.y = sUnity;
        frame.s1.vA.z = sFloatZero;
        frame.v[3].x = lbl_80564A6C;
        frame.v[3].y = sUnity;
        frame.v[3].z = lbl_80564A6C;
        frame.s1.vB.x = lbl_80564A6C;
        frame.s1.vB.y = sUnity;
        frame.s1.vB.z = lbl_80564A6C;
        frame.s1.vC.x = sFloatZero;
        frame.s1.vC.y = lbl_80564A70;
        frame.s1.vC.z = sFloatZero;
        frame.s1.field_34 = lbl_80564A74;
        frame.s1.field_60 = lbl_80564A78;
        frame.s1.field_68 = lbl_80564A78;
        frame.s1.field_70 = lbl_80564A78;
        frame.s1.field_64 = sUnity;
        frame.s1.field_6C = sUnity;
        frame.s1.field_74 = sUnity;
        frame.s1.field_58 = sFloatZero;
        frame.s1.field_5C = lbl_80564A7C;
        tempB = frame.s1.field_08 * frame.s1.field_08;
        tempA = lbl_80564A80 * (frame.s1.vC.y / tempB);
        frame.s1.field_4C = tempA;
        tempA = frame.s1.field_48 * tempA;
        frame.s1.field_50 = (lbl_80564A84 - tempA * tempB) / frame.s1.field_08;
        frame.s1.field_54 = lbl_80564A58;
        frame.s1.field_78 = sFloatZero;
        frame.s1.field_7C = lbl_80564A04;
        stunPartEntries[0] = ((int (*)(void *, const void *, const void *))createParticleEffect)(&frame.s1, lbl_80349E24, lbl_80349E18);
        clearEffectArgs(&frame.s2);
        frame.s2.field_04 = 0x60;
        frame.s2.field_08 = sEffectHalf;
        frame.s2.field_0C = sUnity;
        frame.s2.field_00 = two;
        frame.s2.field_48 = sEffectHalf;
        frame.s2.field_44 = five;
        frame.v[0].x = sFloatZero;
        frame.v[0].y = sFloatZero;
        frame.v[0].z = sFloatZero;
        frame.s2.vA.x = sFloatZero;
        frame.s2.vA.y = sFloatZero;
        frame.s2.vA.z = sFloatZero;
        frame.v[1].x = sUnity;
        frame.v[1].y = sUnity;
        frame.v[1].z = sUnity;
        frame.s2.vB.x = sUnity;
        frame.s2.vB.y = sUnity;
        frame.s2.vB.z = sUnity;
        frame.s2.vC.x = sFloatZero;
        frame.s2.vC.y = sWaveAngleMax;
        frame.s2.vC.z = sFloatZero;
        frame.s2.field_34 = lbl_80564A74;
        frame.s2.field_70 = lbl_80564A78;
        frame.s2.field_68 = lbl_80564A78;
        frame.s2.field_60 = lbl_80564A78;
        frame.s2.field_74 = lbl_80564A88;
        frame.s2.field_6C = lbl_80564A88;
        frame.s2.field_64 = lbl_80564A88;
        frame.s2.field_58 = lbl_80564A78;
        frame.s2.field_5C = sWaveScaleMin;
        frame.s2.field_50 = sWaveScaleMin;
        frame.s2.field_54 = lbl_80564A90;
        frame.s2.field_78 = lbl_80564A94;
        frame.s2.field_7C = sUnity;
        stunPartEntries[1] = ((int (*)(void *, const void *, const void *))createParticleEffect)(&frame.s2, &lbl_8055CC80, lbl_80349E08);
    }
    gUiStunParts = stunPartEntries;
    initCarEffectEntries();
    lbl_8055CC60 = RegisterTextureByName("airstrm.tex", 0);
    lbl_8055CC64 = RegisterTextureByName("entrypuff.tex", 0);
    Event_RegisterHandler(fn_802A9F30, 0xF);
    Event_RegisterHandler(activateTrailEventHandler, 0x10);
    Event_RegisterHandler(stunSparkEventHandler, 0x11);
    *(char *)&gUseFixedWaveAngle = (*(int *)((char *)getSceneState() + 4) == 0x180304);
}
#pragma pop

#pragma scheduling on
#pragma pop
/* No-op element constructor passed to constructNewArray when building the array of 8
 * per-object effect-state entries (0x108 bytes each). */
void noopCarEffectEntryCtor(void) {}

/* Shutdown: unregister callbacks, destroy owned objects/buffers, and reset handles. */
/* Tear down the stunt-car effects: clear the active flag, unregister the three trail event handlers, destroy the two particle-effect objects and the per-object state array, and release the airstrm/entrypuff textures. */ void shutdownStuntCarEffects(void) {
    extern void EventUnInstallHandler(void (*)(void));
    extern void freeNewArrayBlock(void *);
    extern void releaseTextureRef(int);
    extern s32 fn_802A9F30(void *), activateTrailEventHandler(s32 *);
    extern s32 stunSparkEventHandler(void *);
    extern unsigned char gUseFixedWaveAngle;
    extern void *gUiStunParts;
    extern int gCarEffectEntries, lbl_8055CC60, lbl_8055CC64;
    int *object;
    int *buffer;

    gUseFixedWaveAngle = 0;
    EventUnInstallHandler((void (*)(void))fn_802A9F30);
    EventUnInstallHandler((void (*)(void))activateTrailEventHandler);
    EventUnInstallHandler((void (*)(void))stunSparkEventHandler);

    object = (int *)gUiStunParts;
    if (object) {
        destroyEffect(object[0]);
        destroyEffect(object[1]);
        fn_80128668(object);
    }
    gUiStunParts = 0;

    buffer = (int *)gCarEffectEntries;
    if (buffer) {
        freeNewArrayBlock((char *)buffer - 0x10);
    }
    gCarEffectEntries = 0;

    releaseTextureRef(lbl_8055CC60);
    lbl_8055CC60 = -2;
    releaseTextureRef(lbl_8055CC64);
    lbl_8055CC64 = -2;
}

#pragma dont_inline on
/* Initialize all 8 entries in the per-object effect state table (0x108 bytes each). */
/* Initialize all 8 entries of the gCarEffectEntries state table (0x108 bytes each): record the index, clear the state, and reset the trail and stun blocks. */ void initCarEffectEntries(void) {
    extern int gCarEffectEntries;
    int offset = 0;
    int index = 0;
    do {
        char *entry = (char *)gCarEffectEntries + offset;
        *(int *)(entry + 0x104) = index;
        clearEffectEntryState(entry);
        resetEffectTrailState(entry);
        resetStunEntryState(entry);
        index++;
        offset += 0x108;
    } while (index < 8);
}

#pragma push
#pragma use_lmw_stmw off
void updateStuntCarEffects(float deltaTime) {
    /* Per-frame update pass for the stunt-car effect system: for each active object,
       run the per-index setup (updateCarEffectExtents), then update that object's effect entry
       (fade amount, stun-spark emitter, entry-fade) using the object's snapshot from
       GetCarSnapshot. Per-object state lives at gCarEffectEntries + i*0x108. */
    extern int getTrackCount(void);              /* object count */
    extern int GetCarSnapshot(int);               /* object pointer/data by index */
    extern void updateCarEffectExtents(unsigned int);     /* per-index setup using gCarEffectIdTable */
    extern void fn_802AA25C(void *, void *, float);
    extern void updateStunSparkEmitter(UnkAA9D4 *, void *, float);
    extern void updateEffectEntryFade(void *, void *, float);
    extern int gCarEffectEntries;                   /* base of per-object state entries (stride 0x108) */
    int count = getTrackCount();
    int entryOffset;
    int index;
    int object;
    int entryBase;

    index = 0;
    entryOffset = index;
    goto check;
loop:
    object = GetCarSnapshot(index);
    entryBase = gCarEffectEntries + entryOffset;
    updateCarEffectExtents(index);
    fn_802AA25C((void *)entryBase, (void *)object, deltaTime);
    updateStunSparkEmitter((UnkAA9D4 *)entryBase, (void *)object, deltaTime);
    updateEffectEntryFade((void *)entryBase, (void *)object, deltaTime);
    entryOffset += 0x108;
    index += 1;
check:
    if (index < count)
        goto loop;
}
#pragma pop
/* Empty reset callback in the stunt-car effect system; does no work. */ void stuntCarEffectResetStub(void) {
    /* Intentionally empty reset callback in the stunt-car effect system: does no work. */
}

#pragma push
#pragma use_lmw_stmw off
/* Draw pass for the stunt-car effect system: per active object, render air-stream trail, reserved step, and entry-puff quads. */ void drawCarEffects(void) {
    /* Draw pass for the stunt-car effect system: for each active object, render its
       air-stream trail and entry-puff quads into the current draw list. Each object's
       per-frame effect state lives in the entry at gCarEffectEntries + i*0x108. */
    extern int getTrackCount(void);              /* number of active objects */
    extern int GetCarSnapshot(int);               /* object pointer by index (stride 0x160) */
    extern int DrawList_getCurrentMatrix(void);              /* current draw list */
    extern void fn_802AAD5C(int, int, int);    /* draw the air-stream trail (airstrm.tex) */
    extern void reservedCarEffectDrawStep(int, int, int);    /* reserved draw step (empty) */
    extern void fn_802AAF04(int, int, int);    /* draw the entry-puff quads (entrypuff.tex) */
    extern int gCarEffectEntries;                   /* base of per-object effect entries (stride 0x108) */
    int count = getTrackCount();
    int drawList = DrawList_getCurrentMatrix();
    int i;
    for (i = 0; i < count; i++) {
        int object = GetCarSnapshot(i);
        int entry = gCarEffectEntries + i * 0x108;
        fn_802AAD5C(drawList, entry, object);
        reservedCarEffectDrawStep(drawList, entry, object);
        fn_802AAF04(drawList, entry, object);
    }
}

#pragma opt_lifetimes off
void beginCarWaveDraw(int carIndex) {
    extern int gCarEffectEntries;
    extern unsigned char gUseFixedWaveAngle, gSavedScaleOnFlag;
    extern float sFloatZero, sEffectHalf, sUnity;
    extern float sWaveAngleMax, sWavePhaseStep, sWaveScaleMax, sWaveScaleMin, sFixedWaveAngle, sWaveAmplitude;
    extern float sWaveScaleFactor, sTintScaleRange;
    extern double sWaveAnglePeriod;
    extern int gSavedTintDrawState[4];
    extern double __fabs(double);
    extern float readFrameTime(void);
    extern float randFloatBetween(float, float);
    extern double fmodThunk(float, double);
    extern int setViewRangeEnabled(int);
    extern int setModelColor(int);
    extern void getViewScaleRange(int *, int *, int *);
    extern void setViewScaleRange(float, float, float);
    int carOrTint;
    unsigned char green;
    unsigned char red;
    unsigned char blue;
    float frameDelta;
    float waveAngle;
    float waveOffset;
    float wrappedAngle;
    float waveScale;
    int angleUnderMax;
    int anglePastPhase;
    int waveActive;
    char *entry;
    /* Begin one car's wave draw: randomize the effect entry's tint color when the frame
       delta is meaningful, advance the wave phase, compute the wave scale from the car's
       angle, then save the model color, view scale range and scale-on flag (gSavedTintDrawState,
       gSavedScaleOnFlag) and apply the wave's view scale range. endWaveDraw restores the saved state. */
    entry = (char *)(gCarEffectEntries + carIndex * 0x108);
    carOrTint = GetCarSnapshot(carIndex);
    frameDelta = readFrameTime();
    if (!((float)__fabs(frameDelta) <= *(float *)(void *)&s_floatEpsilon)) {
        red = (unsigned char)((int (*)(int, int, int))randomIntInRange)(0, 0x8C, 0xFF);
        green = (unsigned char)((int (*)(int, int, int))randomIntInRange)(0, 0xFA, 0xFF);
        blue = (unsigned char)((int (*)(int, int, int))randomIntInRange)(0, 0xF0, 0xFF);
        *(int *)(entry + 0xE8) = (int)(0xFF000000u | ((unsigned int)blue << 16) | ((unsigned int)green << 8) | (unsigned int)red);
    }
    waveAngle = *(float *)((char *)carOrTint + 0x4C);
    if (gUseFixedWaveAngle != 0) waveAngle = sFixedWaveAngle;
    if (*(float *)(entry + 0xE4) > sEffectHalf)
        *(float *)(entry + 0xE4) = randFloatBetween(sWaveScaleMin, sWaveScaleMax);
    else
        *(float *)(entry + 0xE4) += sWavePhaseStep * frameDelta;
    waveOffset = sFloatZero;
    if (!((float)__fabs(frameDelta) <= *(float *)(void *)&s_floatEpsilon))
        waveOffset = sWaveAmplitude * (float)(int)randFloatBetween(waveOffset, sUnity);
    angleUnderMax = waveAngle < sWaveAngleMax;
    waveActive = 1;
    if (angleUnderMax != 0) {
        wrappedAngle = (float)fmodThunk(waveAngle, sWaveAnglePeriod);
        anglePastPhase = wrappedAngle > sWavePhaseStep;
        if (anglePastPhase == 0)
            waveActive = 0;
    }
    waveScale = sFloatZero;
    if (waveActive != 0) waveScale = sWaveScaleFactor * *(float *)(entry + 0xE4) - waveOffset;
    carOrTint = *(int *)(entry + 0xE8);
    gSavedScaleOnFlag = setViewRangeEnabled(1);
    gSavedTintDrawState[0] = setModelColor(carOrTint);
    getViewScaleRange(&gSavedTintDrawState[1], &gSavedTintDrawState[2], &gSavedTintDrawState[3]);
    setViewScaleRange(waveScale, sTintScaleRange + waveScale, sUnity);
}
#pragma opt_lifetimes reset
// Restore the draw state saved by beginCarWaveDraw: model colour,
// global scale parameters, and the global-scale-on flag.
/* Restore the wave-draw state saved by beginCarWaveDraw: model colour, global scale range (start/end/rate), and the scale-on flag. */ void endWaveDraw(void) {
    setModelColor(gSavedTintDrawState[0]);
    ((void (*)(void *, float, float, float))setViewScaleRange)((void *)gSavedTintDrawState, *(float *)&gSavedTintDrawState[1], *(float *)&gSavedTintDrawState[2], *(float *)&gSavedTintDrawState[3]);
    setViewRangeEnabled(gSavedScaleOnFlag);
}

/* Thunk alias of setParticleFrameTimeAndAllowAdds: record the given particle frame
   time in gParticleFrameTime and set the particle-add flag gAllowParticleAdds. */
void setParticleFrameTimeAndAllowAddsThunk(float time) { setParticleFrameTimeAndAllowAdds(time); }

/* End a particle/effect update pass: advance every effect in the primary list
 * by the frame time and disallow further adds (delegates to endParticleUpdatePass). */
/* Tail-call alias of endParticleUpdatePass: ends the particle update pass, advancing every effect in the primary emitter list by the frame time and clearing gAllowParticleAdds. */ void endParticleUpdatePassAlias(void) { endParticleUpdatePass(); }

extern void initEffectsSystem(void);
extern void *operatorNew(int, const char *);
extern void clearEffectArgs(void *);
extern void commitPrimaryEmitter(void);
extern int createParticleEffect(void *, const void *, const void *, ...);
extern const char lbl_80349DFC[], lbl_80349E24[], lbl_80349E18[], lbl_80349E08[];
extern float sFloatZero, sEffectHalf, sUnity, sWaveAngleMax, lbl_80564A04, lbl_80564A58, sWaveScaleMax, lbl_80564A6C, lbl_80564A70, lbl_80564A74, lbl_80564A78, lbl_80564A7C, lbl_80564A80, lbl_80564A84, lbl_80564A88, sWaveScaleMin, lbl_80564A90, lbl_80564A94;
extern float lbl_8055CC80;
#pragma push
#pragma processor 750
/* Build the two "partman" particle emitters for the UI stun-part effect (the invincible-car
 * spark and the entry puff) from their tuning constants, register each with createParticleEffect,
 * and store the resulting handle pair in gUiStunParts. */
/* Builds the invincible-car spark and entry-puff particle emitters for the UI stun effect and stores their handles. */ void initUiStunParts(void) {
    struct {
        Vec v[4];
        InitStruct puffDef;
        InitStruct sparkDef;
    } defs;
    UiStunParts *parts;
    register int two;
    register int five;
    float t13;
    register float t31;
    float t3, t2;
    extern void initEffectsSystem(void);
    extern void *operatorNew(int, const char *);
    extern void clearEffectArgs(void *);
    extern void commitPrimaryEmitter(void);
    extern int createParticleEffect(void *, const void *, const void *, ...);
    extern const char lbl_80349DFC[], lbl_80349E24[], lbl_80349E18[], lbl_80349E08[];
    extern float lbl_8055CC80;
    extern float sFloatZero, sEffectHalf, sUnity, sWaveAngleMax, lbl_80564A04, lbl_80564A58, sWaveScaleMax, lbl_80564A6C, lbl_80564A70, lbl_80564A74, lbl_80564A78, lbl_80564A7C, lbl_80564A80, lbl_80564A84, lbl_80564A88, sWaveScaleMin, lbl_80564A90, lbl_80564A94;
    extern void *gUiStunParts;
    initEffectsSystem();
    parts = (UiStunParts *)operatorNew(8, lbl_80349DFC);
    if (parts != NULL) {
        clearEffectArgs(&defs.sparkDef);
        two = 2;
        five = 5;
        defs.sparkDef.field_04 = 0x12C;
        defs.sparkDef.field_08 = sWaveScaleMax;
        defs.sparkDef.field_0C = sUnity;
        defs.sparkDef.field_00 = two;
        defs.sparkDef.field_48 = sEffectHalf;
        defs.sparkDef.field_44 = five;
        defs.v[2].x = sFloatZero;
        defs.v[2].y = sUnity;
        defs.v[2].z = sFloatZero;
        defs.sparkDef.vA.x = sFloatZero;
        defs.sparkDef.vA.y = sUnity;
        defs.sparkDef.vA.z = sFloatZero;
        defs.v[3].x = lbl_80564A6C;
        defs.v[3].y = sUnity;
        defs.v[3].z = lbl_80564A6C;
        defs.sparkDef.vB.x = lbl_80564A6C;
        defs.sparkDef.vB.y = sUnity;
        defs.sparkDef.vB.z = lbl_80564A6C;
        defs.sparkDef.vC.x = sFloatZero;
        defs.sparkDef.vC.y = lbl_80564A70;
        defs.sparkDef.vC.z = sFloatZero;
        defs.sparkDef.field_34 = lbl_80564A74;
        defs.sparkDef.field_60 = lbl_80564A78;
        defs.sparkDef.field_68 = lbl_80564A78;
        defs.sparkDef.field_70 = lbl_80564A78;
        defs.sparkDef.field_64 = sUnity;
        defs.sparkDef.field_6C = sUnity;
        defs.sparkDef.field_74 = sUnity;
        defs.sparkDef.field_58 = sFloatZero;
        defs.sparkDef.field_5C = lbl_80564A7C;
        t31 = sWaveScaleMax * sWaveScaleMax;
        t13 = lbl_80564A80 * (lbl_80564A70 / t31);
        t3 = sEffectHalf * t13 * (sWaveScaleMax * sWaveScaleMax);
        t2 = lbl_80564A84 - t3;
        t2 = t2 / sWaveScaleMax;
        defs.sparkDef.field_4C = t13;
        defs.sparkDef.field_50 = t2;
        defs.sparkDef.field_54 = lbl_80564A58;
        defs.sparkDef.field_78 = sFloatZero;
        defs.sparkDef.field_7C = lbl_80564A04;
        parts->spark = ((int (*)(void *, const void *, const void *))createParticleEffect)(&defs.sparkDef, lbl_80349E24, lbl_80349E18);
        clearEffectArgs(&defs.puffDef);
        defs.puffDef.field_04 = 0x60;
        defs.puffDef.field_08 = sEffectHalf;
        defs.puffDef.field_0C = sUnity;
        defs.puffDef.field_00 = two;
        defs.puffDef.field_48 = sEffectHalf;
        defs.puffDef.field_44 = five;
        defs.v[0].x = sFloatZero;
        defs.v[0].y = sFloatZero;
        defs.v[0].z = sFloatZero;
        defs.puffDef.vA.x = sFloatZero;
        defs.puffDef.vA.y = sFloatZero;
        defs.puffDef.vA.z = sFloatZero;
        defs.v[1].x = sUnity;
        defs.v[1].y = sUnity;
        defs.v[1].z = sUnity;
        defs.puffDef.vB.x = sUnity;
        defs.puffDef.vB.y = sUnity;
        defs.puffDef.vB.z = sUnity;
        defs.puffDef.vC.x = sFloatZero;
        defs.puffDef.vC.y = sWaveAngleMax;
        defs.puffDef.vC.z = sFloatZero;
        defs.puffDef.field_34 = lbl_80564A74;
        defs.puffDef.field_70 = lbl_80564A78;
        defs.puffDef.field_68 = lbl_80564A78;
        defs.puffDef.field_60 = lbl_80564A78;
        defs.puffDef.field_74 = lbl_80564A88;
        defs.puffDef.field_6C = lbl_80564A88;
        defs.puffDef.field_64 = lbl_80564A88;
        defs.puffDef.field_58 = lbl_80564A78;
        defs.puffDef.field_5C = sWaveScaleMin;
        defs.puffDef.field_50 = sWaveScaleMin;
        defs.puffDef.field_54 = lbl_80564A90;
        defs.puffDef.field_78 = lbl_80564A94;
        defs.puffDef.field_7C = sUnity;
        parts->entryPuff = ((int (*)(void *, const void *, const void *))createParticleEffect)(&defs.puffDef, &lbl_8055CC80, lbl_80349E08);
    }
    gUiStunParts = parts;
    commitPrimaryEmitter();
}
#pragma pop
/* Shutdown of the UI stun-part effect: destroy the two particle systems this
 * module created -- the invisible spark and the entry puff -- take them out of
 * the partman registries (destroyEffect), free the handle block they were kept in
 * (fn_80128668) and clear the global.  The original tests the handle twice, so
 * both null checks stay. */
void shutdownUiStunPartEffect(void) {
    UiStunParts *stunParts = (UiStunParts *)gUiStunParts;
    if (stunParts == 0) return;
    if (stunParts != 0) {
        destroyEffect(stunParts->spark);
        destroyEffect(stunParts->entryPuff);
        fn_80128668(stunParts);
    }
    gUiStunParts = 0;
}

#pragma processor 750
void emitStunParticleInBox(const void *object, const void *direction, float halfWidth, float halfDepth, float halfHeight) {
    extern float randFloatBetween(float, float);
    extern void emitEffectEntryJittered(int, Vec *, Vec *, float);
    extern float lbl_80564A04, lbl_80564A48, lbl_80564A4C, sFloatZero, sUnity;
    extern void *gUiStunParts;
    extern double cos(double), sin(double);
    Vec pos, emitPos, dirVec, sideAxis, forwardAxis;
    float angle, scale;
    /* Emit one stun particle at a random point in the object's local box
     * (forward*halfWidth, side*halfDepth, up*halfHeight), in the given direction. */
    angle = randFloatBetween(lbl_80564A48, lbl_80564A4C);
    forwardAxis = *(Vec *)object;
    sideAxis = *(Vec *)((char *)object + 0x18);
    pos = *(Vec *)((char *)object + 0x24);
    scale = halfWidth * (float)cos(angle);
    pos.x += forwardAxis.x * scale;
    pos.y += forwardAxis.y * scale;
    pos.z += forwardAxis.z * scale;
    scale = halfDepth * (float)sin(angle);
    pos.x += sideAxis.x * scale;
    pos.y += sideAxis.y * scale;
    pos.z += sideAxis.z * scale;
    scale = randFloatBetween(sFloatZero, lbl_80564A04 * halfHeight);
    pos.x += ((float *)((char *)object + 0xC))[0] * scale;
    pos.y += ((float *)((char *)object + 0xC))[1] * scale;
    pos.z += ((float *)((char *)object + 0xC))[2] * scale;
    dirVec = *(Vec *)direction;
    emitPos = pos;
    emitEffectEntryJittered(*(int *)gUiStunParts, &emitPos, &dirVec, sUnity);
}

/* Draw the primary particle-emitter list (mode 0) via the particle draw routine. */
/* Draw the primary particle-emitter list (mode 0) via the particle draw routine. */ void drawPrimaryEmitterList(void) { drawEmittersByTexture(0); }

#pragma push
#pragma scheduling on
/* Advance the car-preview wave level (re-randomizing when it passes sEffectHalf), pick a random wave jitter and tint, and write the wave scale and 0xAARRGGBB colour for the preview draw. */ void updateCarPreviewWave(volatile float *level, float *waveScale, int *waveColor, float delta) {
    unsigned char green;
    unsigned char red;
    unsigned char blue;
    unsigned int color;
    unsigned int low;
    float angle;
    float current;
    float magnitude;
    float wave;
    float angleValue;
    float result;
    int withinTolerance;
    int angleBelowLimit;
    int angleWithinLimit;
    int active;

    red = (unsigned char)((int (*)(int, int, int))randomIntInRange)(0, 0x8C, 0xFF);
    green = (unsigned char)((int (*)(int, int, int))randomIntInRange)(0, 0xFA, 0xFF);
    blue = (unsigned char)((int (*)(int, int, int))randomIntInRange)(0, 0xF0, 0xFF);
    color = ((unsigned int)blue << 16) | 0xFF000000;
    angle = sFixedWaveAngle;
    low = (unsigned int)red | ((unsigned int)green << 8);
    *waveColor = low | color;

    {
        float dummy;
        if (*(volatile unsigned char *)&gUseFixedWaveAngle == 0)
            dummy = angle;
    }
    current = *level;
    if (current > sEffectHalf)
        *level = randFloatBetween(sWaveScaleMin, sWaveScaleMax);
    else
        *level = current + sWavePhaseStep * delta;

    magnitude = (float)fabs(delta);
    wave = sFloatZero;
    withinTolerance = magnitude <= *(float *)(void *)&s_floatEpsilon;
    if (withinTolerance == 0)
        wave = sWaveAmplitude * (float)(int)randFloatBetween(sFloatZero, sUnity);

    angleBelowLimit = angle < sWaveAngleMax;
    active = 1;
    if (angleBelowLimit != 0) {
        angleValue = (float)fmodThunk(angle, sWaveAnglePeriod);
        angleWithinLimit = angleValue > sWavePhaseStep;
        if (angleWithinLimit == 0)
            active = 0;
    }

    result = sFloatZero;
    if (active != 0)
        result = sWaveScaleFactor * *level - wave;
    *waveScale = result;
}
/* Begin a tinted draw of the vehicle: stash the state endCarTintDraw has to put
 * back, then tint the model with `tint` (0xRRGGBB) and switch the global scale
 * on, ramping it from `scale` up to `scale` + 1000.0 at rate 1.0.
 *   savedDrawState[0]    model colour that was in effect
 *   savedDrawState[1..3] global scale (start, end, rate) in effect
 * The same slot is used by beginCarWaveDraw (the wave draw) and restored by
 * endCarTintDraw, so only one tinted draw may be open at a time. */
/* Begin a tinted draw of the vehicle: stash the state endCarTintDraw restores, tint the model with `tint` (0xRRGGBB), and ramp the global scale from `scale` to `scale` + 1000.0 at rate 1.0. */ void beginCarTintDraw(int tint, float scale) {
#define savedDrawState gSavedTintDrawState   /* the single restore slot, see endCarTintDraw */
#define savedScaleOn gSavedScaleOnFlag     /* global-scale on/off flag that was set */
#define Scale_SetOn setViewRangeEnabled       /* turn the global scale on/off, old state */
#define Color_Set setModelColor         /* model colour, old colour */
#define Scale_Get getViewScaleRange         /* reads back (start, end, rate) */
#define Scale_Set setViewScaleRange         /* sets (start, end, rate) */
#define TINT_SCALE_RANGE sTintScaleRange /* 1000.0f: how far above scale it ramps */
#define TINT_SCALE_RATE sUnity  /* 1.0f */

    savedScaleOn = Scale_SetOn(1);
    savedDrawState[0] = Color_Set(tint);
    Scale_Get(&savedDrawState[1], &savedDrawState[2], &savedDrawState[3]);
    Scale_Set(scale, TINT_SCALE_RANGE + scale, TINT_SCALE_RATE);

#undef savedDrawState
#undef savedScaleOn
#undef Scale_SetOn
#undef Color_Set
#undef Scale_Get
#undef Scale_Set
#undef TINT_SCALE_RANGE
#undef TINT_SCALE_RATE
}

/* Restore the draw state saved by beginCarTintDraw/beginCarWaveDraw: model colour,
 * global scale parameters, and the global-scale-on flag. */
/* Undo beginCarTintDraw: restore the saved model color, global view scale range and the scale-enabled flag. */ void endCarTintDraw(void) {
    setModelColor(gSavedTintDrawState[0]);
    ((void (*)(void *, float, float, float))setViewScaleRange)((void *)gSavedTintDrawState, *(float *)&gSavedTintDrawState[1], *(float *)&gSavedTintDrawState[2], *(float *)&gSavedTintDrawState[3]);
    setViewRangeEnabled(gSavedScaleOnFlag);
}
struct Obj802AAC80 { char pad[0xEC]; unsigned char flag; float value; };
struct Ctrl802AAC80 { char pad[0x68]; unsigned int flags; char pad2[0xAC]; unsigned char flag; };
extern float sEffectHalf, sWavePhaseStep, sWaveScaleMax, sWaveScaleMin, sFixedWaveAngle, sWaveAmplitude, sWaveScaleFactor;
extern double sWaveAnglePeriod;
extern unsigned char gUseFixedWaveAngle;
unsigned char randomIntInRange(int, int, int);
float randFloatBetween(float, float);
double fmodThunk(float, double);
