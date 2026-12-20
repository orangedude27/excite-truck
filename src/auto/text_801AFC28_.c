// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <stddef.h>
#include <math.h>

typedef struct { f32 v[12]; } Blend12;
extern f32 animLerpFraction, s_floatEpsilon[];
extern f32 PSVECDotProduct(void *, void *);

extern void *sEffectCount;
extern void *sEffectCursor;
extern u8 lbl_80335A00[];
extern void constructPhob(void);
extern void noopStub(void *);
extern void fn_80179EE8(void *, u32);
extern void fn_80128668(void *);
extern f32 lbl_80562578;
extern f32 sCurrentGameTime;
extern f32 sEffectActiveWindow;
extern f32 lbl_80562590;
extern f32 sEffectSelectDelay;
extern f32 lbl_80562598;
extern f32 lbl_80562588;
extern void resetObjectFully(void);
extern void updateNodeTransform(void *, f32);
extern s32 writeTransformKeyRecord(u8 *);
extern f32 lbl_8056257C, lbl_80562580, lbl_80562584;
extern char lbl_803359F0[], sSphrShapeVtable[];
extern void *operatorNew(s32, char *);
extern void addOffsetVector(void *, void *);
extern void appendMeasuredChild(void *, void *);
extern void *sEffectObjects[];

/* Registry of active sound/effect objects: sEffectObjects holds the pointers,
 * EffectCount how many are registered, EffectCursor the current round-robin
 * slot that updateCurrentEffectSlot advances through. */

void fn_801AFC28(void) {
    // Clear the sound/effect object registry: reset both the entry count and the round-robin cursor.
    sEffectCount = 0;
    sEffectCursor = 0;
}

#pragma scheduling 603
/* WheelPhob constructor: runs the base Phob constructor, installs the WheelPhob
 * vtable, then clears the callback/time fields at +0x1EC..+0x1F4. */
void *constructWheelPhob(void *self) {
    f32 initValue;
    void *vtable;

    constructPhob();
    initValue = lbl_80562578;
    vtable = lbl_80335A00;
    *(s32 *)((u8 *)self + 0x1F4) = 0;
    *(void **)self = vtable;
    *(s32 *)((u8 *)self + 0x1F0) = 0;
    *(f32 *)((u8 *)self + 0x1EC) = initValue;
    return self;
}
#pragma scheduling on
/* nw4hbm::snd::detail::DisposeCallbackManager destructor helper:
 * destroys the base/subobject when non-null, then optionally frees storage. */
void *__dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_801AFD70(void *this_, s32 flag) {
    if (this_ != NULL) {
        if (this_ != NULL) {
            fn_80179EE8(this_, 0);
        }

        if (flag > 0) {
            fn_80128668(this_);
        }
    }
    return this_;
}

#pragma push
#pragma processor 750
#pragma scheduling 603
void fn_801AFDCC(void *arg0, void *arg1)
{
  struct Object
  {
    void *vtable;
    void *owner;
    s32 field8;
    void *fieldC;
    f32 field10;
    f32 field14;
    s32 field18;
    s32 field1C;
    s32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    u8 field4C;
    u8 pad4D[3];
    f32 field50;
  };
  volatile f32 stack1C;
  volatile f32 stack18;
  volatile f32 stack14;
  volatile f32 stack10;
  volatile f32 stackC;
  volatile f32 stack8;
  f32 temp_f31;
  f32 temp_f30;
  f32 temp_f29;
  f32 temp_f0;
  f32 temp_f2;
  f32 temp_f3;
  f32 temp_f4;
  f32 temp_f5;
  f32 zero;
  struct Object *allocated;
  initPhobBody();
  temp_f2 = *((volatile f32 *) (&lbl_80562580));
  temp_f0 = *((volatile f32 *) (((u8 *) arg1) + 0x1C));
  zero = *((volatile f32 *) (&lbl_80562578));
  temp_f0 = temp_f2 * temp_f0;
  temp_f3 = lbl_8056257C;
  temp_f4 = *((volatile f32 *) (((u8 *) arg1) + 0x20));
  temp_f2 = *((volatile f32 *) (((u8 *) arg1) + 0x18));
  temp_f5 = temp_f0 / temp_f3;
  temp_f29 = *((volatile f32 *) (((u8 *) arg1) + 0x24));
  temp_f0 = *((volatile f32 *) (&lbl_80562584));
  stack14 = zero;
  stack18 = zero;
  stack1C = zero;
  stack8 = zero;
  stackC = temp_f0;
  stack10 = zero;
  temp_f4 = temp_f4 * temp_f4;
  temp_f31 = temp_f3 * temp_f2;
  temp_f30 = temp_f5 * temp_f4;
  *((f32 *) (((u8 *) arg0) + 0x60)) = zero;
  *((f32 *) (((u8 *) arg0) + 0x64)) = temp_f0;
  *((f32 *) (((u8 *) arg0) + 0x68)) = zero;
  ((void (*)(void *, f32, f32, f32, f32, f32)) updateNodeTransform)(arg0, zero, temp_f2, temp_f3, temp_f4, temp_f5);
  allocated = (struct Object *) fn_801284F8(0x54, lbl_803359F0);
  if (allocated != NULL)
  {
    f32 v2;
    f32 v1;
    f32 v0;
    v1 = stack18;
    v0 = stack14;
    allocated->fieldC = ((u8 *) arg0) + 0x3C;
    v2 = stack1C;
    allocated->owner = arg0;
    allocated->field8 = 0;
    allocated->field18 = 0x53504852;
    allocated->field10 = temp_f30;
    allocated->field14 = temp_f29;
    allocated->field20 = 0x64;
    allocated->field1C = 0;
    allocated->vtable = sSphrShapeVtable;
    allocated->field24 = temp_f31;
    allocated->field34 = 0.0f;
    allocated->field38 = 0.0f;
    allocated->field3C = 0.0f;
    allocated->field40 = 0.0f;
    allocated->field44 = 0.0f;
    allocated->field48 = 0.0f;
    allocated->field4C = 0;
    allocated->field50 = 0.0f;
    allocated->field28 = v0;
    allocated->field2C = v1;
    allocated->field30 = v2;
    if (arg0 != NULL)
    {
      addOffsetVector(arg0, &allocated->field28);
      appendMeasuredChild(arg0, allocated);
      temp_f0 = *((volatile f32 *) (&lbl_80562578));
      *((u8 *) (((u8 *) arg0) + 0x1E8)) = 1;
      *((f32 *) (((u8 *) arg0) + 0x1EC)) = temp_f0;
      ((void **) sEffectObjects)[(*((s32 *) ((void *) (&sEffectCount))))++] = arg0;
    }
  }
}

#pragma processor gekko
void fn_801AFF64(void *arg0, int arg1) {
    struct WordPair { unsigned int a, b; };
    unsigned char *src = (unsigned char *)arg0;
    unsigned char *dst = (unsigned char *)arg1 + *(unsigned int *)(src + 8);
    float t = animLerpFraction;
    if ((float)fabs(t - 1.0f) <= s_floatEpsilon[0]) {
        struct WordPair *s = (struct WordPair *)(src + 0x70);
        struct WordPair *d = (struct WordPair *)dst;
        d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
        ((unsigned int *)dst)[8] = ((unsigned int *)(src + 0x70))[8];
        ((struct WordPair *)(dst + 0x24))[0] = ((struct WordPair *)(src + 0x94))[0];
        ((unsigned int *)dst)[11] = ((unsigned int *)(src + 0x70))[11];
    } else {
        float temp[12];
        float *a, *b, *out;
        int i;
        out = temp;
        b = (float *)(src + 0xA0);
        a = (float *)(src + 0x70);
        for (i = 0; i < 2; i++) {
            float a0 = a[0], b0 = b[0];
            float a1 = a[1], b1 = b[1];
            float a2 = a[2], b2 = b[2];
            float a3 = a[3], b3 = b[3];
            float a4 = a[4], b4 = b[4];
            float a5 = a[5], b5 = b[5];
            out[0] = b0 + t * (a0 - b0);
            out[1] = b1 + t * (a1 - b1);
            out[2] = b2 + t * (a2 - b2);
            out[3] = b3 + t * (a3 - b3);
            out[4] = b4 + t * (a4 - b4);
            out[5] = b5 + t * (a5 - b5);
            a += 6; b += 6; out += 6;
        }
        {
            unsigned int *s = (unsigned int *)temp;
            unsigned int *d = (unsigned int *)dst;
            d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
            d[4] = s[4]; d[5] = s[5]; d[6] = s[6]; d[7] = s[7];
            d[8] = s[8]; d[9] = s[9]; d[10] = s[10]; d[11] = s[11];
        }
    }
    *(short *)(dst + 0x30) = *(short *)(src + 0x6C);
    dst = (unsigned char *)arg1 + *(unsigned int *)(src + 8);
    *(unsigned int *)(dst + 0x34) = *(unsigned int *)(src + 0x1F0);
    *(unsigned int *)(dst + 0x38) = *(unsigned int *)(src + 0x1F4);
    *(float *)(dst + 0x3C) = PSVECDotProduct(src + 0x124, src + 0x3C);
    *(unsigned char *)(dst + 0x40) = *(unsigned char *)(src + 0x1F8);
}

/* Per-frame update for a registered effect object: sets the active/payload flag at +0x1F8
 * while the game clock is inside the effect's sEffectActiveWindow-second window measured
 * from the trigger time at +0x1EC, clears it when the object's Y (+0x64) has sunk to
 * -499.5 or below, and once the flag is set and sEffectSelectDelay seconds have passed,
 * copies the selected slot (+0x28) into the current slot (+0x24) (otherwise clears it). */
void updateEffectActivation(void *effect) {
    f32 now;
    f32 triggerTime;
    f32 cullY;
    f32 yPos;
    u8 inWindow;
    u8 active;
    long armed;
    s32 slot;

    noopStub(effect);
    now = sCurrentGameTime;
    inWindow = 0;
    triggerTime = *(f32 *)((u8 *)effect + 0x1EC);
    if (now > triggerTime && now < sEffectActiveWindow + triggerTime) {
        inWindow = 1;
    }
    yPos = *(f32 *)((u8 *)effect + 0x64);
    cullY = -499.5f;
    *(u8 *)((u8 *)effect + 0x1F8) = inWindow;
    if (yPos <= cullY) {
        *(u8 *)((u8 *)effect + 0x1F8) = 0;
    }
    active = *(u8 *)((u8 *)effect + 0x1F8);
    armed = 0;
    if (active != 0 && now >= sEffectSelectDelay + *(f32 *)((u8 *)effect + 0x1EC)) {
        armed = 1;
    }
    if (armed) {
        slot = *(s32 *)((u8 *)effect + 0x28);
    } else {
        slot = 0;
    }
    *(s32 *)((u8 *)effect + 0x24) = slot;
}

extern s32 writeTransformKeyRecord(u8 *);
extern void resetObjectFully(void);
extern void updateNodeTransform(void *, f32);
extern f32 lbl_80562598;
extern f32 lbl_80562588;
#pragma cplusplus on
extern "C" void resetEffectObject(void *effect) {
    /* Reset an effect object to its hidden state: clear its trigger time (+0x1EC)
       and active flag (+0x1F8), sink its Y (+0x64) to -500 so updateEffectActivation
       keeps it inactive, refresh the world transform, re-select slot +0x28 into the
       current slot +0x24 and fire the selected child's f8 callback (resetting its
       +0x24 to 1.0f); finally clear the global effect cursor and the current slot.
       resetObjectFully runs with the object already in r3. */
    class Callback {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
    };
    s32 selectedSlot;
    void *child;
    f32 neg500;
    f32 zero;
    volatile f32 stackPos[3];

    resetObjectFully();
    zero = lbl_80562578;    /* 0.0f */
    neg500 = lbl_80562598;  /* -500.0f */
    *(volatile f32 *)((u8 *)effect + 0x1EC) = zero;
    *(volatile u8 *)((u8 *)effect + 0x1F8) = 0;
    stackPos[0] = zero;
    stackPos[1] = neg500;
    stackPos[2] = zero;
    *(volatile f32 *)((u8 *)effect + 0x60) = zero;
    *(volatile f32 *)((u8 *)effect + 0x64) = neg500;
    *(volatile f32 *)((u8 *)effect + 0x68) = zero;
    ((void (*)(void *))updateNodeTransform)(effect);
    selectedSlot = *(s32 *)((u8 *)effect + 0x28);
    *(s32 *)((u8 *)effect + 0x24) = selectedSlot;
    if (selectedSlot > 0) {
        child = *(void **)((u8 *)effect + 0x14);
    } else {
        child = NULL;
    }
    if (child != NULL) {
        ((Callback *)child)->f8();
        *(f32 *)((u8 *)child + 0x24) = lbl_80562588; /* 1.0f */
    }
    sEffectCursor = 0;
    *(s32 *)((u8 *)effect + 0x24) = 0;
}
#pragma cplusplus reset
extern f32 PSVECMag(void *);
extern void PSVECCrossProduct(void *, void *, void *);
extern f32 PSVECDotProduct(void *, void *);
extern void fn_8017B81C(void);
extern void applySpinImpulse(void *, void *);
extern s32 probeGroundSurface(void *, void *);
extern f32 lbl_80562578, lbl_80562588, lbl_80562598, lbl_8056259C;
extern f32 lbl_805625A0, lbl_805625A4, lbl_805625A8, lbl_805625AC;
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
void fn_801B02E0(void *arg0)
{
  u8 *self = (u8 *) arg0;
  f32 velocityMag;
  f32 speed;
  f32 scale;
  f32 factor;
  f32 vec[3];
  s32 result[3];
  f32 crossAxis[3];
  f32 v118;
  f32 axis[3];
  f32 v120;
  f32 v128;
  f32 v124;
  f32 v11c;
  f32 out120;
  f32 out11c;
  f32 out124;
  f32 out118;
  f32 out12c;
  f32 out128;
  s32 active;
  if ((*((u8 *) (self + 0x1F8))) != 0)
  {
    f32 v12c;
    fn_8017B81C();
    if ((*((f32 *) (self + 0x64))) < lbl_80562598)
    {
      *((f32 *) (self + 0x64)) = lbl_80562598;
    }
    v124 = *((f32 *) (self + 0x124));
    v12c = *((f32 *) (self + 0x12C));
    v128 = *((f32 *) (self + 0x128));
    v118 = *((f32 *) (self + 0x118));
    v11c = *((f32 *) (self + 0x11C));
    v120 = *((f32 *) (self + 0x120));
    out11c = v11c * 0.9996674f;
    out124 = v124 * 0.99996662f;
    out128 = v128 * ((0, 0.99996662f));
    out12c = v12c * 0.99996662f;
    out118 = v118 * 0.9996674f;
    out120 = v120 * 0.9996674f;
    *((f32 *) (self + 0x124)) = out124;
    *((f32 *) (self + 0x128)) = out128;
    *((f32 *) (self + 0x12C)) = out12c;
    *((f32 *) (self + 0x118)) = out118;
    *((f32 *) (self + 0x11C)) = out11c;
    *((f32 *) (self + 0x120)) = out120;
    velocityMag = PSVECMag(self + 0x124);
    active = 1;
    if (velocityMag > lbl_805625A4)
    {
      speed = *((f32 *) (self + 0x40));
      crossAxis[0] = lbl_80562578;
      crossAxis[1] = lbl_80562588;
      crossAxis[2] = lbl_80562578;
      PSVECCrossProduct(self + 0x3C, crossAxis, vec);
      scale = lbl_805625A8 * speed;
      speed = PSVECMag(vec);
      {
        f32 denominator = (lbl_80562588 > speed) ? (lbl_80562588) : (speed);
        factor = scale / denominator;
      }
      vec[0] *= factor;
      vec[1] *= factor;
      vec[2] *= factor;
      applySpinImpulse(arg0, vec);
      scale = PSVECDotProduct(self + 0x3C, self + 0x118) / velocityMag;
      axis[1] = lbl_805625AC * scale;
      axis[0] = lbl_80562578;
      axis[2] = lbl_80562578;
      applySpinImpulse(arg0, axis);
      {
        s32 x;
        s32 y;
        y = *((volatile s32 *) (self + 0x60));
        x = *((volatile s32 *) (self + 0x64));
        result[0] = y;
        result[1] = x;
        result[2] = *((volatile s32 *) (self + 0x68));
      }
      if (probeGroundSurface(self + 0x6C, result) != 0)
      {
        active = 0;
      }
    }
    if (active != 0)
    {
      *((f32 *) (self + 0x64)) = lbl_80562598;
    }
  }
  else
  {
    *((s32 *) (self + 0x1E4)) = 0;
  }
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
/* Initializes an object from a 12-word matrix block, applies updateNodeTransform, then copies
   two 3-float vectors and a 16-bit id into the object's fields. */
/* Initialize an effect object from a 12-word matrix block, two 3-float vectors and a 16-bit id, then run updateNodeTransform. */ void initEffectObject(void *effect, s32 matrixSrc, s32 vecASrc, s32 vecBSrc, void *idSource) {
    volatile s32 *matrixWords = (volatile s32 *)matrixSrc;
    f32 *vecA = (f32 *)vecASrc;
    f32 *vecB = (f32 *)vecBSrc;
    s16 *idSrc = (s16 *)idSource;
    s32 w11, w10, w9, w8, w7, w6, w5, w4, w3, w2, w1, w0;
    f32 vB2, vB1, vB0, vA2, vA1, vA0;
    s16 idValue;
    w0 = matrixWords[0];
    w1 = matrixWords[1];
    w2 = matrixWords[2];
    w3 = matrixWords[3];
    w4 = matrixWords[4];
    w5 = matrixWords[5];
    w6 = matrixWords[6];
    w7 = matrixWords[7];
    w8 = matrixWords[8];
    w9 = matrixWords[9];
    w10 = matrixWords[10];
    w11 = matrixWords[11];

    *(s32 *)((u8 *)effect + 0x3C) = w0;
    *(s32 *)((u8 *)effect + 0x40) = w1;
    *(s32 *)((u8 *)effect + 0x44) = w2;
    *(s32 *)((u8 *)effect + 0x48) = w3;
    *(s32 *)((u8 *)effect + 0x4C) = w4;
    *(s32 *)((u8 *)effect + 0x50) = w5;
    *(s32 *)((u8 *)effect + 0x54) = w6;
    *(s32 *)((u8 *)effect + 0x58) = w7;
    *(s32 *)((u8 *)effect + 0x5C) = w8;
    *(s32 *)((u8 *)effect + 0x60) = w9;
    *(s32 *)((u8 *)effect + 0x64) = w10;
    *(s32 *)((u8 *)effect + 0x68) = w11;
    ((void (*)(void *))updateNodeTransform)(effect);
    vA0 = vecA[0];
    vA1 = vecA[1];
    vA2 = vecA[2];
    vB0 = vecB[0];
    vB1 = vecB[1];
    vB2 = vecB[2];
    idValue = *idSrc;
    *(f32 *)((u8 *)effect + 0x118) = vA0;
    *(f32 *)((u8 *)effect + 0x11C) = vA1;
    *(f32 *)((u8 *)effect + 0x120) = vA2;
    *(f32 *)((u8 *)effect + 0x124) = vB0;
    *(f32 *)((u8 *)effect + 0x128) = vB1;
    *(f32 *)((u8 *)effect + 0x12C) = vB2;
    *(s16 *)((u8 *)effect + 0x6C) = idValue;
}
#pragma pop
/* Returns the serialized byte count: 0x21 when the caller's flag says the
 * extra payload follows the flag byte, otherwise just the single flag byte (1).
 * The object pointer is unused. */
/* Virtual size getter for the transform key field: 0x21 bytes when the payload flag byte is set, else 1. */ s32 getTransformKeyFieldSize(void *self, u8 *flagByte) {
    if (*flagByte != 0) return 0x21;
    return 1;
}

/* Serialize the optional extra payload: write the presence flag at +0x1F8 and, if set, append writeTransformKeyRecord's data. Returns bytes written. */
/* Writes the serialization field: presence flag at +0x1F8, then (if set) the transform key record after it; returns bytes written (pairs with size getter getTransformKeyFieldSize). */ s32 writeTransformKeyField(void *object, u8 *outBuffer) {
    *outBuffer = *(u8 *)((u8 *)object + 0x1F8);
    if (*(u8 *)((u8 *)object + 0x1F8) != 0)
        return (s32)(((u8 *(*)(void *, u8 *))writeTransformKeyRecord)(object, outBuffer + 1) + 1);
    return 1;
}

extern void fn_8017D160(void *, u8 *, u8 *, s32 *, s32 *, f32);
extern f32 lbl_805625B0;
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma processor 750
#pragma scheduling on
extern "C" void updateEffectFromParamBlocks(void *effect, bool * __restrict paramA, bool * __restrict paramB, s32 *sizeA, s32 * __restrict sizeB, f32 blend) {
    /* Query each parameter block's size via get(), then apply the blocks with fn_8017D160 when both
       validity flags are set (payload flag at +0x1F8 = 1); otherwise clear the flag and reset fields. */
    class Callback {
    public:
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
        virtual void f8();
        virtual s32 get(bool *);
    };
    s32 outSizeC;
    s32 outSize8;
    f32 zero;
    f32 reset;
    *sizeA = ((Callback *)effect)->get(paramA);
    *sizeB = ((Callback *)effect)->get(paramB);
    if (*paramA && *paramB) {
        *(u8 *)((u8 *)effect + 0x1F8) = 1;
        fn_8017D160(effect, (u8 *)(paramA + 1), (u8 *)(paramB + 1), &outSizeC, &outSize8, blend);
    } else {
        zero = lbl_80562578;
        reset = lbl_805625B0;
        *(u8 *)((u8 *)effect + 0x1F8) = 0;
        *(f32 *)((u8 *)effect + 0x64) = reset;
        *(f32 *)((u8 *)effect + 0x118) = zero;
        *(f32 *)((u8 *)effect + 0x11C) = zero;
        *(f32 *)((u8 *)effect + 0x120) = zero;
    }
}
#pragma pop
void __AXDSPInitCallback_801AFC38(void) {
    /* AX DSP init callback: reset the count of registered sound/effect objects. */
    sEffectCount = 0;
}

extern void *sEffectObjects[];
extern void *getRegisteredObject(void *);
extern void initEffectObject(void *, s32, s32, s32, void *);
#pragma scheduling invalid_target
/* Update the current round-robin effect object slot for objectId/soundId, then advance the cursor with wraparound. */ void updateCurrentEffectSlot(s32 objectId, s32 soundId, s32 matrix, s32 vecA, s32 vecB) {
    /* Update the current sEffectObjects effect object for arg0/arg1 with params from base+0x6C,
       copy a per-arg1 float from base into its selected subobject, and advance/wrap sEffectCursor. */
    void *effectObject;
    void *baseData;
    s32 count;
    void *subObject;
    f32 value;

    if ((s32)sEffectCount < 1) return;
    effectObject = sEffectObjects[(s32)sEffectCursor];
    baseData = getRegisteredObject((void *)objectId);
    initEffectObject(effectObject, matrix, vecA, vecB, (u8 *)baseData + 0x6C);
    value = sCurrentGameTime;
    *(s32 *)((u8 *)effectObject + 0x1F0) = objectId;
    *(s32 *)((u8 *)effectObject + 0x1F4) = soundId;
    *(f32 *)((u8 *)effectObject + 0x1EC) = value;
    count = *(s32 *)((u8 *)effectObject + 0x28);
    *(s32 *)((u8 *)effectObject + 0x24) = count;
    if (count > 0) subObject = *(void **)((u8 *)effectObject + 0x14);
    else subObject = 0;
    value = *(f32 *)((u8 *)baseData + soundId * 0x74 + 0x23E8);
    *(f32 *)((u8 *)subObject + 0x24) = value;
    count = (s32)sEffectCursor + 1;
    sEffectCursor = (void *)count;
    if (count < (s32)sEffectCount) return;
    sEffectCursor = 0;
}
#pragma scheduling on
