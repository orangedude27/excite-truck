#include "revolution/MTX/vec.h"
#pragma cplusplus on
class Dummy_801ADA9C {
public:
    virtual void d0(void *, void *);
    virtual void d1(void *, void *);
    virtual void d2(void *, void *);
    virtual void d3(void *, void *);
    virtual void v4(void *, void *);
};
/* Event sink notified once per obstacle peer in a group ring (see activateObstacleWithEvent). */
struct ObstacleEventSink {
    virtual void f0(void *peer);
};
#pragma cplusplus off
struct FnTable_801ADA9C { char pad[0x18]; void (*call)(void *, void *, void *); };
struct Obj_801ADA9C { struct FnTable_801ADA9C *vtable; };
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#pragma opt_tail_call on

extern void fn_8017A57C(void) __attribute__((noreturn));
extern void activateObstacle(void *);
extern void clearObstacleActiveFlag(void *);
extern void activateObstacleWithEvent(void *, int **);
extern char lbl_80335940[];
extern float lbl_805624D0;

extern void constructPhob(void *);
extern int lbl_8033585C[64];
extern float sCurrentGameTime;
extern void fn_80179EE8(void *, unsigned int);
extern void fn_80128668(void *);
extern void *getCurrentModeObject(void);
extern void *operatorNew(int, ...);
extern int sObstacleListHead;
extern int sFencePostCount;
extern int sFenceRope;
extern char sDynamicObstacleName[];
extern char sDynamicObstacleVtable[];
extern char sFencePostVtable[];
extern void *sFencePostTable[];
extern void Abend_Panic(const char *, ...);
extern void **constructObstacleBase(void **);
extern int gFrameCount;
extern int STR_OBST;
extern int jumptable_80335578[];
extern void *constructFencePost(void *);
extern void *createDynamicObstacle(void);
extern void transformPointToWorld(void *, Vec *, void *);
#pragma scheduling invalid_target
/* Create/return an obstacle object for the current mode (mode id at getCurrentModeObject()+0x50): selects constructor/path by (mode-6), logs fatal error for modes reserved to SOL, and returns NULL or the initialized object. */
void *createModeObstacle(void) {
    extern char STR_FENCEPOST[];
    extern char STR_OBSTACLE_SOL_ONLY[];
    unsigned int obstacleKind = *(unsigned int *)((char *)getCurrentModeObject() + 0x50) - 6;
    void *obstacle;

    switch (obstacleKind) {
    case 6:
        obstacle = ((void *(*)(int, const char *))operatorNew)(0x258, STR_FENCEPOST);
        if (obstacle != 0)
            return constructFencePost(obstacle);
        return obstacle;
    case 11:
    case 12:
    case 15:
        return createDynamicObstacle();
    case 0:
    case 3:
    case 8:
    case 9:
    case 13:
    case 16:
        Abend_Panic(STR_OBSTACLE_SOL_ONLY);
        return 0;
    default:
        obstacle = ((void *(*)(int, int *))operatorNew)(0x23c, &STR_OBST);
        if (obstacle != 0)
            return constructObstacleBase(obstacle);
        return obstacle;
    }
}
#pragma scheduling on
void** constructObstacleBase(void** object) {
    /* Construct the base obstacle: run shared base-object setup and install the obstacle vtable. */
    constructPhob(object);
    *object = &lbl_8033585C;
    return object;
}
#pragma scheduling on
/* Deleting destructor for nw4r::snd::detail::DisposeCallbackManager: destroy base
 * state, then optionally free the object. */
void *__dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_801A973C(void *self, int shouldDelete) {
    if (self) {
        if (self != 0) fn_80179EE8(self, 0);
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}

extern void *fn_801AE180(void);
extern f32 lbl_80562478, sZeroF32;

struct Node_801A9798 {
    struct Node_801A9798 *next;
    f32 values[9];
};

static inline void addCorner_801A9798(void *arg0, const Vec *v, f32 w) {
    struct Node_801A9798 *node = (struct Node_801A9798 *)fn_801AE180();
    f32 constB;
    node->values[0] = v->x;
    node->values[1] = v->y;
    node->values[2] = v->z;
    node->values[3] = w;
    node->values[4] = lbl_80562478;
    constB = sZeroF32;
    node->values[6] = constB;
    node->values[7] = constB;
    node->values[8] = constB;
    node->values[5] = constB;
    node->next = *(struct Node_801A9798 **)((u8 *)arg0 + 0xD0);
    *(struct Node_801A9798 **)((u8 *)arg0 + 0xD0) = node;
}
extern f32 lbl_80562478, sZeroF32;
#pragma push
#pragma processor 750
void fn_801A9798(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3)
{
  struct Node_801A9798
  {
    void *next;
    f32 values[9];
  };
  struct Node_801A9798 *node;
  volatile f32 sp64;
  volatile f32 sp60;
  volatile f32 sp5c;
  volatile f32 sp58;
  volatile f32 sp54;
  volatile f32 sp50;
  volatile f32 sp4c;
  volatile f32 sp48;
  volatile f32 sp44;
  volatile f32 sp3c;
  volatile f32 sp40;
  volatile f32 sp38;
  volatile f32 sp34;
  volatile f32 sp30;
  volatile f32 sp2c;
  volatile f32 sp28;
  volatile f32 sp20;
  volatile f32 sp24;
  volatile f32 sp1c;
  volatile f32 sp18;
  volatile f32 sp14;
  volatile f32 sp8;
  volatile f32 spC;
  volatile f32 sp10;
  f32 constA_1;
  f32 constA_2;
  f32 constA_3;
  f32 constA_4;
  f32 constA_5;
  f32 constA_6;
  f32 constA_7;
  f32 constA_8;
  f32 constB;
  sp5c = -farg0;
  sp60 = farg1;
  node = (struct Node_801A9798 *) fn_801AE180();
  node->values[3] = farg3;
  node->values[0] = sp5c;
  node->values[1] = sp60;
  node->values[2] = (sp64 = -farg2);
  constB = sZeroF32;
  node->values[7] = constB;
  node->values[6] = constB;
  node->values[4] = (constA_1 = lbl_80562478);
  node->values[8] = constB;
  node->values[5] = constB;
  node->next = *((void **) (((u8 *) arg0) + 0xD0));
  *((void **) (((u8 *) arg0) + 0xD0)) = node;
  sp58 = -((double) farg2);
  sp50 = farg0;
  sp54 = farg1;
  node = (struct Node_801A9798 *) fn_801AE180();
  node->values[3] = farg3;
  node->values[0] = sp50;
  node->values[1] = sp54;
  constB = sZeroF32;
  node->values[2] = sp58;
  constA_2 = lbl_80562478;
  node->values[7] = constB;
  node->values[6] = constB;
  node->values[4] = constA_2;
  node->values[8] = constB;
  node->values[5] = constB;
  node->next = *((void **) (((u8 *) arg0) + 0xD0));
  *((void **) (((u8 *) arg0) + 0xD0)) = node;
  sp48 = farg1;
  sp4c = farg2;
  sp44 = -farg0;
  node = (struct Node_801A9798 *) fn_801AE180();
  node->values[3] = farg3;
  node->values[0] = sp44;
  node->values[1] = sp48;
  constB = sZeroF32;
  node->values[2] = sp4c;
  constA_3 = lbl_80562478;
  node->values[7] = constB;
  node->values[6] = constB;
  node->values[4] = constA_3;
  node->values[8] = constB;
  node->values[5] = constB;
  node->next = *((void **) (((u8 *) arg0) + 0xD0));
  *((void **) (((u8 *) arg0) + 0xD0)) = node;
  sp38 = farg0;
  sp40 = farg2;
  sp3c = farg1;
  node = (struct Node_801A9798 *) fn_801AE180();
  node->values[3] = farg3;
  node->values[0] = sp38;
  node->values[1] = (0, sp3c);
  node->values[2] = sp40;
  constB = sZeroF32;
  constA_4 = lbl_80562478;
  node->values[7] = constB;
  node->values[6] = constB;
  node->values[4] = constA_4;
  node->values[8] = constB;
  node->values[5] = constB;
  node->next = *((void **) (((u8 *) arg0) + 0xD0));
  *((void **) (((u8 *) arg0) + 0xD0)) = node;
  sp2c = -farg0;
  sp30 = -farg1;
  sp34 = -farg2;
  node = (struct Node_801A9798 *) fn_801AE180();
  node->values[3] = farg3;
  node->values[0] = sp2c;
  node->values[1] = sp30;
  constB = sZeroF32;
  node->values[2] = sp34;
  constA_5 = lbl_80562478;
  node->values[7] = constB;
  node->values[6] = constB;
  node->values[4] = constA_5;
  node->values[8] = constB;
  node->values[5] = constB;
  node->next = *((void **) (((u8 *) arg0) + 0xD0));
  *((void **) (((u8 *) arg0) + 0xD0)) = node;
  sp20 = farg0;
  sp24 = -farg1;
  sp28 = -farg2;
  node = (struct Node_801A9798 *) fn_801AE180();
  node->values[3] = farg3;
  node->values[0] = sp20;
  node->values[1] = sp24;
  constB = sZeroF32;
  node->values[2] = sp28;
  constA_6 = lbl_80562478;
  node->values[7] = constB;
  node->values[6] = constB;
  node->values[4] = constA_6;
  node->values[8] = constB;
  node->values[5] = constB;
  node->next = *((void **) (((u8 *) arg0) + 0xD0));
  *((void **) (((u8 *) arg0) + 0xD0)) = node;
  sp1c = farg2;
  sp14 = -farg0;
  sp18 = -farg1;
  node = (struct Node_801A9798 *) fn_801AE180();
  node->values[3] = farg3;
  node->values[0] = sp14;
  node->values[1] = sp18;
  constB = sZeroF32;
  node->values[2] = sp1c;
  constA_7 = lbl_80562478;
  node->values[7] = constB;
  node->values[6] = constB;
  node->values[4] = constA_7;
  node->values[8] = constB;
  node->values[5] = constB;
  node->next = *((void **) (((u8 *) arg0) + 0xD0));
  *((void **) (((u8 *) arg0) + 0xD0)) = node;
  sp8 = farg0;
  spC = -farg1;
  sp10 = farg2;
  node = (struct Node_801A9798 *) fn_801AE180();
  node->values[3] = farg3;
  node->values[0] = sp8;
  node->values[1] = spC;
  constB = sZeroF32;
  node->values[2] = sp10;
  constA_8 = lbl_80562478;
  node->values[7] = constB;
  node->values[6] = constB;
  node->values[4] = constA_8;
  node->values[8] = constB;
  node->values[5] = constB;
  node->next = *((void **) (((u8 *) arg0) + 0xD0));
  *((void **) (((u8 *) arg0) + 0xD0)) = node;
}
#pragma pop
void fn_801A9AB0(void *self, void *cfg) {
    extern void initPhobBody(void *, void *);
    extern void updateNodeTransform(void *);
    extern void addOffsetVector(void *, void *);
    extern double mslSqrt(float);
    extern double lbl_805624B8;
    extern double cos(double), sin(double);
    extern void *MRModel_LoadModel(void *);
    extern void MRModel_ReleaseResource(void *);
    extern double __fabs(double);
    extern float lbl_80562488;
    extern void *initBoxShapeFromBounds(void *, void *, void *, void *, float, float, float, float, float);
    extern void *fn_801A3DAC(void *, void *, void *, void *);
    extern void *initCollisionGroup(void *, void *, void *);
    extern void fn_801A0258(void *, void *, void *);
    extern void fn_801A0444(void *, void *);
    extern void *getValueFile(void *);
    extern void *releaseValueFile(void *);
    extern int strcmp(const char *, const char *);
    extern void appendMeasuredChild(void *, void *);
    extern void *fn_801A3190(void *, void *, void *, int, void *, void *, float, float);
    extern char STR_FENCEPOST[];
    extern char sSphrShapeVtable[], sBoxShapeVtable[], sBaseShapeVtable[], sTubeShapeVtable[], lbl_80333AF8[];
    extern char lbl_8055A888[];
    extern float lbl_80562484;
    struct StackSpace {
        char pad[0x144];
        float v14c[3];
        char gap[0x60];
        float v1b8[3];
    };
    struct Mat3x3 { unsigned int w[9]; };
    struct Vec3u { unsigned int w[3]; };
    volatile struct StackSpace stack;
    float f28, f29, f30, f25, f26, f27;
    float x, y, z, scale, halfY;
    unsigned int cfgValue, type, temp0, temp1, mode = 1, i;
    void *object = 0, *object2, *scan;
    char *names = STR_FENCEPOST;
    unsigned char *p = (unsigned char *)self;
    unsigned char *c = (unsigned char *)cfg;

    initPhobBody(self, cfg);
    *(unsigned char *)(p + 0x221) = 0;
    *(unsigned char *)(p + 0x220) = 1;
    *(unsigned char *)(p + 0x222) = 0;
    *(float *)(p + 0x21C) = 0.0f;
    *(unsigned char *)(p + 0x223) = 1;
    *(unsigned int *)(p + 0x224) = 0;
    *(float *)(p + 0x228) = 0.0f;
    *(float *)(p + 0x22C) = 0.0f;
    *(float *)(p + 0x230) = 0.0f;
    *(unsigned char *)(p + 0x235) = 0;
    *(unsigned char *)(p + 0x234) = 0;
    *(float *)(p + 0x238) = 0.0f;
    activateObstacle(self);
    *(struct Mat3x3 *)(p + 0x3C) = *(struct Mat3x3 *)(c + 0x18);
    *(struct Vec3u *)(p + 0x60) = *(struct Vec3u *)(c + 0x3C);
    ((void (*)(void *))updateNodeTransform)(self);
    stack.v1b8[0] = 0.0f;
    stack.v1b8[1] = 0.0f;
    stack.v1b8[2] = 0.0f;
    *(float *)(p + 0x30) = 0.0f;
    *(float *)(p + 0x34) = 0.0f;
    *(float *)(p + 0x38) = 0.0f;
    ((void (*)(void *))fn_8017A57C)(self);

    scale = 9.81f * *(float *)(c + 8);
    scale = scale / lbl_80562488;
    f30 = 1.5f * scale;
    f29 = 0.4f * f30;
    f28 = *(float *)(c + 0x4C);
    cfgValue = *(unsigned int *)(c + 0x48);
    type = *(unsigned int *)(c + 0x50);
    stack.v1b8[0] = 0.0f;
    stack.v1b8[1] = 0.0f;
    stack.v1b8[2] = 0.0f;

    switch (type) {
    case 0:
    case 17:
        object = operatorNew(0x54, names + 0x94);
        if (object != 0) {
            unsigned char *o = (unsigned char *)object;
            x = *(float *)(c + 0x58);
            *(void **)(o + 0x0) = sSphrShapeVtable;
            *(void **)(o + 0x4) = self;
            *(void **)(o + 0x8) = 0;
            *(void **)(o + 0xC) = p + 0x3C;
            *(float *)(o + 0x10) = f30;
            *(float *)(o + 0x14) = f28;
            *(unsigned int *)(o + 0x18) = 0x53504852;
            *(unsigned int *)(o + 0x1C) = 0;
            *(unsigned int *)(o + 0x20) = 100;
            *(float *)(o + 0x24) = x;
            *(float *)(o + 0x28) = stack.v1b8[0];
            *(float *)(o + 0x2C) = stack.v1b8[1];
            *(float *)(o + 0x30) = stack.v1b8[2];
            *(float *)(o + 0x34) = 0.0f;
            *(float *)(o + 0x38) = 0.0f;
            *(float *)(o + 0x3C) = 0.0f;
            *(float *)(o + 0x40) = 0.0f;
            *(float *)(o + 0x44) = 0.0f;
            *(float *)(o + 0x48) = 0.0f;
            *(unsigned char *)(o + 0x4C) = 0;
            *(float *)(o + 0x50) = 0.0f;
            *(float *)(o + 0x28) = stack.v1b8[0];
            *(float *)(o + 0x2C) = stack.v1b8[1];
            *(float *)(o + 0x30) = stack.v1b8[2];
            if (self != 0) addOffsetVector(self, o + 0x28);
        }
        break;
    case 1:
    case 2:
        x = *(float *)(c + 0x58);
        y = *(float *)(c + 0x5C);
        z = *(float *)(c + 0x60);
        f25 = x * 0.5f;
        f26 = y * 0.5f;
        f27 = z * 0.5f;
        fn_801A9798(self, f25, f26, f27, f29);
        if (type == 1) {
            object = operatorNew(0x38, names + 0xA8);
            if (object != 0) {
                unsigned char *o = (unsigned char *)object;
                float xx2 = f25 * f25;
                float yy2 = f26 * f26;
                float zz2 = f27 * f27;
                float norm = (xx2 + yy2) + zz2;
                *(void **)(o + 0xC) = p + 0x3C;
                *(void **)(o + 0x4) = self;
                *(void **)(o + 0x8) = 0;
                *(unsigned int *)(o + 0x18) = 0x424F5820;
                *(float *)(o + 0x10) = f30;
                *(float *)(o + 0x14) = f28;
                *(unsigned int *)(o + 0x20) = 100;
                *(unsigned int *)(o + 0x1C) = 0;
                *(float *)(o + 0x24) = f25;
                *(float *)(o + 0x28) = f26;
                *(float *)(o + 0x2C) = f27;
                *(float *)(o + 0x30) = (float)mslSqrt(norm) + 0.2f;
                *(unsigned int *)(o + 0x34) = 0;
                *(void **)(o + 0x0) = sBoxShapeVtable;
            }
        } else {
            f25 = f26 + f25;
            f25 = f27 + f25;
            f25 = f25 / 3.0f;
            f25 = f25 * 0.5f;
            object = operatorNew(0x54, names + 0xB8);
            if (object != 0) {
                unsigned char *o = (unsigned char *)object;
                *(void **)(o + 0xC) = p + 0x3C;
                *(void **)(o + 0x4) = self;
                *(void **)(o + 0x8) = 0;
                *(unsigned int *)(o + 0x18) = 0x53504852;
                *(float *)(o + 0x10) = f30;
                *(float *)(o + 0x14) = f28;
                *(unsigned int *)(o + 0x20) = 100;
                *(unsigned int *)(o + 0x1C) = 0;
                *(float *)(o + 0x24) = f25;
                *(float *)(o + 0x28) = stack.v1b8[0];
                *(float *)(o + 0x2C) = stack.v1b8[1];
                *(float *)(o + 0x30) = stack.v1b8[2];
                *(float *)(o + 0x34) = 0.0f;
                *(float *)(o + 0x38) = 0.0f;
                *(float *)(o + 0x3C) = 0.0f;
                *(float *)(o + 0x40) = 0.0f;
                *(float *)(o + 0x44) = 0.0f;
                *(float *)(o + 0x48) = 0.0f;
                *(unsigned char *)(o + 0x4C) = 0;
                *(float *)(o + 0x50) = 0.0f;
                *(void **)(o + 0x0) = sSphrShapeVtable;
                if (self != 0) addOffsetVector(self, o + 0x28);
            }
        }
        break;
    case 3:
        x = *(float *)(c + 0x58);
        y = *(float *)(c + 0x5C);
        z = *(float *)(c + 0x60);
        {
            struct PushNode { void *next; float values[9]; };
            struct PushNode *node;
            float nx = -x * 0.5f;
            float ny = y * 0.5f;
            float nz = z * 0.5f;
            stack.v14c[0] = y * 0.5f;
            stack.v14c[1] = -x * 0.5f;
            stack.v14c[2] = z * 0.5f;
            stack.v1b8[0] = nx;
            stack.v1b8[1] = ny;
            stack.v1b8[2] = nz;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = nx; node->values[1] = ny; node->values[2] = nz; node->values[3] = f29;
            node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = -nx; node->values[1] = ny; node->values[2] = nz; node->values[3] = f29;
            node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = nx; node->values[1] = -ny; node->values[2] = nz; node->values[3] = f29;
            node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = nx; node->values[1] = ny; node->values[2] = -nz; node->values[3] = f29;
            node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = -nx; node->values[1] = -ny; node->values[2] = nz; node->values[3] = f29;
            node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = nx; node->values[1] = -ny; node->values[2] = -nz; node->values[3] = f29;
            node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = -nx; node->values[1] = -ny; node->values[2] = -nz; node->values[3] = f29;
            node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
        }
        break;
    case 4:
        {
            struct PushNode { void *next; float values[9]; };
            struct PushNode *node;
            float vx, vy, vz, c0, s0, q0;
            x = *(float *)(c + 0x58);
            y = *(float *)(c + 0x5C);
            z = *(float *)(c + 0x60);
            f25 = x * 0.5f;
            f26 = z;
            f27 = y;
            vx = x;
            vy = -z * 0.5f;
            vz = x;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = vx; node->values[1] = vy; node->values[2] = vz;
            node->values[3] = f29; node->values[4] = 0.5f;
            node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            c0 = (float)cos(lbl_805624B8);
            s0 = (float)sin(lbl_805624B8);
            q0 = vx * c0 + vz * s0;
            vy = vy * 1.0f;
            vz = -vx * s0 + vz * c0;
            vx = q0;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = vx; node->values[1] = vy; node->values[2] = vz;
            node->values[3] = f29; node->values[4] = 0.5f;
            node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            q0 = vx * c0 + vz * s0;
            vy = vy * 1.0f;
            vz = -vx * s0 + vz * c0;
            vx = q0;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = vx; node->values[1] = vy; node->values[2] = vz;
            node->values[3] = f29; node->values[4] = 0.5f;
            node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            q0 = vx * c0 + vz * s0;
            vy = vy * 1.0f;
            vz = -vx * s0 + vz * c0;
            vx = q0;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = vx; node->values[1] = vy; node->values[2] = vz;
            node->values[3] = f29; node->values[4] = 0.5f;
            node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            q0 = vx * c0 + vz * s0;
            vy = vy * 1.0f;
            vz = -vx * s0 + vz * c0;
            vx = q0;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = vx; node->values[1] = vy; node->values[2] = vz;
            node->values[3] = f29; node->values[4] = 0.5f;
            node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            q0 = vx * c0 + vz * s0;
            vy = vy * 1.0f;
            vz = -vx * s0 + vz * c0;
            vx = q0;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = vx; node->values[1] = vy; node->values[2] = vz;
            node->values[3] = f29; node->values[4] = 0.5f;
            node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            q0 = vx * c0 + vz * s0;
            vy = vy * 1.0f;
            vz = -vx * s0 + vz * c0;
            vx = q0;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = vx; node->values[1] = vy; node->values[2] = vz;
            node->values[3] = f29; node->values[4] = 0.5f;
            node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            q0 = vx * c0 + vz * s0;
            vy = vy * 1.0f;
            vz = -vx * s0 + vz * c0;
            vx = q0;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = vx; node->values[1] = vy; node->values[2] = vz;
            node->values[3] = f29; node->values[4] = 0.5f;
            node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
        }
        object = operatorNew(0x54, names + 0x110);
        if (object != 0) {
            unsigned char *o = (unsigned char *)object;
            *(void **)(o + 0xC) = p + 0x3C;
            *(void **)(o + 0x4) = self;
            *(void **)(o + 0x8) = 0;
            *(unsigned int *)(o + 0x18) = 0x53504852;
            *(float *)(o + 0x10) = f30;
            *(float *)(o + 0x14) = f28;
            *(unsigned int *)(o + 0x20) = 100;
            *(unsigned int *)(o + 0x1C) = 0;
            *(void **)(o + 0x0) = sSphrShapeVtable;
            *(float *)(o + 0x24) = f25;
            *(float *)(o + 0x28) = stack.v1b8[0];
            *(float *)(o + 0x2C) = stack.v1b8[1];
            *(float *)(o + 0x30) = stack.v1b8[2];
            *(float *)(o + 0x34) = 0.0f;
            *(float *)(o + 0x38) = 0.0f;
            *(float *)(o + 0x3C) = 0.0f;
            *(float *)(o + 0x40) = 0.0f;
            *(float *)(o + 0x44) = 0.0f;
            *(float *)(o + 0x48) = 0.0f;
            *(unsigned char *)(o + 0x4C) = 0;
            *(float *)(o + 0x50) = 0.0f;
            if (self != 0) addOffsetVector(self, o + 0x28);
        }
        mode = 0;
        break;
    case 5:
        x = *(float *)(c + 0x58);
        y = *(float *)(c + 0x5C);
        halfY = y * 0.5f;
        fn_801A9798(self, x, halfY, x, f29);
        object = operatorNew(0x5C, names + 0x124);
        if (object != 0) {
            unsigned char *o = (unsigned char *)object;
            float maximum = x > halfY ? x : halfY;
            *(void **)(o + 0xC) = p + 0x3C;
            *(void **)(o + 0x4) = self;
            *(void **)(o + 0x8) = 0;
            *(unsigned int *)(o + 0x18) = 0x53504852;
            *(float *)(o + 0x10) = f30;
            *(float *)(o + 0x14) = f28;
            *(unsigned int *)(o + 0x20) = 100;
            *(unsigned int *)(o + 0x1C) = 0;
            *(void **)(o + 0x0) = sSphrShapeVtable;
            *(float *)(o + 0x24) = maximum;
            *(float *)(o + 0x28) = 0.0f;
            *(float *)(o + 0x2C) = 0.0f;
            *(float *)(o + 0x30) = 0.0f;
            *(float *)(o + 0x34) = 0.0f;
            *(float *)(o + 0x38) = 0.0f;
            *(float *)(o + 0x3C) = 0.0f;
            *(float *)(o + 0x40) = 0.0f;
            *(float *)(o + 0x44) = 0.0f;
            *(float *)(o + 0x48) = 0.0f;
            *(unsigned char *)(o + 0x4C) = 0;
            *(float *)(o + 0x50) = 0.0f;
            if (self != 0) addOffsetVector(self, o + 0x28);
            *(void **)(o + 0x0) = lbl_80333AF8;
            *(float *)(o + 0x54) = x;
            *(float *)(o + 0x58) = halfY;
            *(unsigned int *)(o + 0x18) = 0x464C5352;
        }
        mode = 0;
        break;

    case 8:
        x = *(float *)(c + 0x58);
        y = *(float *)(c + 0x5C);
        z = *(float *)(c + 0x60);
        {
            struct PushNode { void *next; float values[9]; };
            struct PushNode *node;
            float nx = x * 0.5f;
            float ny = y * 0.5f;
            float nz = z * 0.5f;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = nx; node->values[1] = ny; node->values[2] = nz; node->values[3] = f29;
            node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = -nx; node->values[1] = ny; node->values[2] = nz; node->values[3] = f29;
            node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = nx; node->values[1] = -ny; node->values[2] = nz; node->values[3] = f29;
            node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = nx; node->values[1] = ny; node->values[2] = -nz; node->values[3] = f29;
            node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = -nx; node->values[1] = -ny; node->values[2] = nz; node->values[3] = f29;
            node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = nx; node->values[1] = -ny; node->values[2] = -nz; node->values[3] = f29;
            node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            node = (struct PushNode *)fn_801AE180();
            node->values[0] = -nx; node->values[1] = -ny; node->values[2] = -nz; node->values[3] = f29;
            node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
        }
        object = operatorNew(0x184, names + 0x110);
        if (object != 0) {
            object = initCollisionGroup(object, p + 0x3C, self);
            fn_801A0258(object, p + 0x3C, p);
            fn_801A0258(object, p + 0x3C, p);
            object = initBoxShapeFromBounds(object, p + 0x3C, (void *)stack.v14c, self, x, y, z, f30, f28);
            fn_801A0444(self, object);
        }
        break;
    case 7:
        object = operatorNew(0x2C, names + 0xCC);
        if (object != 0) {
            unsigned char *o = (unsigned char *)object;
            *(void **)(o + 0x0) = sTubeShapeVtable;
            *(void **)(o + 0x4) = self;
            *(void **)(o + 0xC) = p + 0x3C;
            *(unsigned int *)(o + 0x18) = 0x54554245;
            *(unsigned char *)(p + 0x221) = 1;
        }
        break;

    case 10:
        scan = getValueFile(c + 0x58);
        while (scan != 0 && strcmp((const char *)scan, "MRJT") != 0) {
            scan = releaseValueFile(scan);
        }
        object = operatorNew(0xE0, names + 0x104);
        if (object != 0) {
            object = fn_801A3190(object, p + 0x3C, (void *)stack.v14c,
                                 scan != 0, (void *)stack.v14c,
                                 (void *)stack.v14c, f30, f28);
            *(unsigned char *)(p + 0x221) = 1;
        }
        break;
    case 11:
        x = *(float *)(c + 0x58);
        y = *(float *)(c + 0x5C);
        z = *(float *)(c + 0x60);
        object = operatorNew(0x54, names + 0x124);
        if (object != 0) {
            appendMeasuredChild(self, object);
            object2 = operatorNew(0x74, names + 0x138);
            if (object2 != 0) {
                object2 = initBoxShapeFromBounds(object2, p + 0x3C,
                                      (void *)stack.v14c, self,
                                      x, y, z, f30, f28);
            }
            {
                struct PushNode { void *next; float values[9]; };
                struct PushNode *node = (struct PushNode *)fn_801AE180();
                node->values[0] = x; node->values[1] = y; node->values[2] = z; node->values[3] = f29;
                node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
                node->values[7] = 0.0f; node->values[8] = 0.0f;
                node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
                node = (struct PushNode *)fn_801AE180();
                node->values[0] = -x; node->values[1] = y; node->values[2] = z; node->values[3] = f29;
                node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
                node->values[7] = 0.0f; node->values[8] = 0.0f;
                node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
                node = (struct PushNode *)fn_801AE180();
                node->values[0] = x; node->values[1] = -y; node->values[2] = z; node->values[3] = f29;
                node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
                node->values[7] = 0.0f; node->values[8] = 0.0f;
                node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
            }
        }
        break;
    case 12:
        object = operatorNew(0x74, names + 0xE0);
        if (object != 0) {
            stack.v14c[0] = 0.0f;
            stack.v14c[1] = *(float *)(c + 0x5C) * 0.5f;
            stack.v14c[2] = 0.0f;
            x = *(float *)(c + 0x58);
            y = *(float *)(c + 0x5C);
            object = initBoxShapeFromBounds(object, p + 0x3C, (void *)stack.v14c, self,
                                 50000.0f, 0.2f, x, stack.v14c[1], x);
        }
        cfgValue = 0x6E;
        mode = 0;
        break;
    case 13:
    case 18:
        x = *(float *)(c + 0x58);
        y = *(float *)(c + 0x5C);
        z = *(float *)(c + 0x60);
        object = operatorNew(0x2C, names + 0xCC);
        if (object != 0) {
            unsigned char *o = (unsigned char *)object;
            *(void **)(o + 0x0) = sTubeShapeVtable;
            *(void **)(o + 0x4) = self;
            *(void **)(o + 0xC) = p + 0x3C;
            *(unsigned int *)(o + 0x18) = 0x54554245;
            *(float *)(p + 0x238) = f30;
        }
        {
            struct PushNode { void *next; float values[9]; };
            struct PushNode *node = (struct PushNode *)fn_801AE180();
            node->values[0] = x; node->values[1] = y; node->values[2] = z; node->values[3] = f29;
            node->values[4] = 0.5f; node->values[5] = 0.0f; node->values[6] = 0.0f;
            node->values[7] = 0.0f; node->values[8] = 0.0f;
            node->next = *(void **)(p + 0xD0); *(void **)(p + 0xD0) = node;
        }
        break;
    case 16:
        x = *(float *)(c + 0x58);
        y = *(float *)(c + 0x5C);
        z = *(float *)(c + 0x60);
        f25 = x * 0.5f;
        f26 = y * 0.5f;
        f27 = z * 0.5f;
        fn_801A9798(self, f25, f26, f27, f29);
        object = operatorNew(0x38, names + 0xA8);
        if (object != 0) {
            unsigned char *o = (unsigned char *)object;
            *(void **)(o + 0x0) = sBoxShapeVtable;
            *(void **)(o + 0x4) = self;
            *(void **)(o + 0xC) = p + 0x3C;
            *(unsigned int *)(o + 0x18) = 0x4F465350;
            *(float *)(p + 0x228) = f25;
            *(float *)(p + 0x22C) = f26;
            *(float *)(p + 0x230) = f27;
            *(unsigned char *)(p + 0x234) = 1;
            *(unsigned char *)(p + 0x235) = 1;
        }
        break;
    case 20:
        object = operatorNew(0x40, lbl_8055A888);
        if (object != 0) {
            fn_801A3DAC(object, p + 0x3C, c + 0x58, self);
            *(unsigned char *)(p + 0x221) = 1;
        }
        break;
    case 21:
        {
            struct Collection { unsigned char pad[0x10]; unsigned int count; void **items; };
            struct Record { unsigned int tag; unsigned int unk; unsigned int count; unsigned char pad[0x44]; float point[3]; };
            struct PushNode { void *next; float values[9]; };
            struct Collection *collection = (struct Collection *)MRModel_LoadModel(c + 0x6C);
            unsigned int outer = 0;
            mode = 0;
            while (outer < collection->count) {
                struct Record *record = (struct Record *)collection->items[outer];
                if (record->tag == 0x4D524A54) {
                    unsigned int inner = 0;
                    struct Record *point = record;
                    while (inner < record->count) {
                        struct PushNode *node = (struct PushNode *)fn_801AE180();
                        node->values[0] = point->point[0];
                        node->values[1] = point->point[1];
                        node->values[2] = point->point[2];
                        node->values[3] = f29;
                        node->values[4] = 0.5f;
                        node->values[5] = 0.0f;
                        node->values[6] = 0.0f;
                        node->values[7] = 0.0f;
                        node->values[8] = 0.0f;
                        node->next = *(void **)(p + 0xD0);
                        *(void **)(p + 0xD0) = node;
                        point = (struct Record *)((unsigned char *)point + 0x50);
                        inner++;
                    }
                }
                outer++;
            }
            MRModel_ReleaseResource(collection);
            x = *(float *)(c + 0x58);
            y = *(float *)(c + 0x5C);
            {
                float difference = y - x;
                difference = (float)__fabs((double)difference);
                if (difference > 1.19209290e-07f) {
                    float maximum = x > y ? x : y;
                    object = operatorNew(0x5C, names + 0x17C);
                    if (object != 0) {
                        unsigned char *o = (unsigned char *)object;
                        *(void **)(o + 0xC) = p + 0x3C;
                        *(void **)(o + 0x4) = self;
                        *(void **)(o + 0x8) = 0;
                        *(unsigned int *)(o + 0x18) = 0x53504852;
                        *(float *)(o + 0x10) = f30;
                        *(float *)(o + 0x14) = f28;
                        *(unsigned int *)(o + 0x20) = 100;
                        *(unsigned int *)(o + 0x1C) = 0;
                        *(void **)(o + 0x0) = sSphrShapeVtable;
                        *(float *)(o + 0x24) = maximum;
                        *(float *)(o + 0x28) = 0.0f;
                        *(float *)(o + 0x2C) = 0.0f;
                        *(float *)(o + 0x30) = 0.0f;
                        *(float *)(o + 0x34) = 0.0f;
                        *(float *)(o + 0x38) = 0.0f;
                        *(float *)(o + 0x3C) = 0.0f;
                        *(float *)(o + 0x40) = 0.0f;
                        *(float *)(o + 0x44) = 0.0f;
                        *(float *)(o + 0x48) = 0.0f;
                        *(unsigned char *)(o + 0x4C) = 0;
                        *(float *)(o + 0x50) = 0.0f;
                        if (self != 0) addOffsetVector(self, o + 0x28);
                        *(void **)(o + 0x0) = lbl_80333AF8;
                        *(float *)(o + 0x54) = x;
                        *(float *)(o + 0x58) = y;
                        *(unsigned int *)(o + 0x18) = 0x464C5352;
                    }
                } else {
                    object = operatorNew(0x54, names + 0x17C);
                    if (object != 0) {
                        unsigned char *o = (unsigned char *)object;
                        *(void **)(o + 0xC) = p + 0x3C;
                        *(void **)(o + 0x4) = self;
                        *(void **)(o + 0x8) = 0;
                        *(unsigned int *)(o + 0x18) = 0x53504852;
                        *(float *)(o + 0x10) = f30;
                        *(float *)(o + 0x14) = f28;
                        *(unsigned int *)(o + 0x20) = 100;
                        *(unsigned int *)(o + 0x1C) = 0;
                        *(void **)(o + 0x0) = sSphrShapeVtable;
                        *(float *)(o + 0x24) = x;
                        *(float *)(o + 0x28) = 0.0f;
                        *(float *)(o + 0x2C) = 0.0f;
                        *(float *)(o + 0x30) = 0.0f;
                        *(float *)(o + 0x34) = 0.0f;
                        *(float *)(o + 0x38) = 0.0f;
                        *(float *)(o + 0x3C) = 0.0f;
                        *(float *)(o + 0x40) = 0.0f;
                        *(float *)(o + 0x44) = 0.0f;
                        *(float *)(o + 0x48) = 0.0f;
                        *(unsigned char *)(o + 0x4C) = 0;
                        *(float *)(o + 0x50) = 0.0f;
                        if (self != 0) addOffsetVector(self, o + 0x28);
                    }
                }
            }
        }
        break;
    case 23:
        mode = 0;
        break;
    default:
        break;
    }
    {
        extern int lbl_8055E5E8;
        extern char lbl_8055A890[], lbl_8055A898[], lbl_8055A8A8[];
        extern unsigned char lbl_8055A8A0;
        extern void fn_801DA758(int, unsigned char *, int);
        struct ObjectVTable { unsigned int pad[16]; void (*method)(void *, int); };
        unsigned int flags = *(unsigned int *)(c + 0x54);
        void *node;
        if (flags & 4) mode = 1;
        if (flags & 8) mode = 0;
        if (object != 0) {
            ((struct ObjectVTable *)*(void **)object)->method(object, cfgValue);
            appendMeasuredChild(self, object);
            *(unsigned char *)(p + 0x1E8) = (unsigned char)mode;
        }
        node = *(void **)(p + 0xD0);
        while (node != 0) {
            *(float *)((unsigned char *)node + 0x14) = 2.0f;
            node = *(void **)node;
        }
        temp0 = *(unsigned int *)(p + 0x3C); temp1 = *(unsigned int *)(p + 0x40);
        *(unsigned int *)(p + 0x1EC) = temp0; *(unsigned int *)(p + 0x1F0) = temp1;
        temp0 = *(unsigned int *)(p + 0x44); temp1 = *(unsigned int *)(p + 0x48);
        *(unsigned int *)(p + 0x1F4) = temp0; *(unsigned int *)(p + 0x1F8) = temp1;
        temp0 = *(unsigned int *)(p + 0x4C); temp1 = *(unsigned int *)(p + 0x50);
        *(unsigned int *)(p + 0x1FC) = temp0; *(unsigned int *)(p + 0x200) = temp1;
        temp0 = *(unsigned int *)(p + 0x54); temp1 = *(unsigned int *)(p + 0x58);
        *(unsigned int *)(p + 0x204) = temp0; *(unsigned int *)(p + 0x208) = temp1;
        temp0 = *(unsigned int *)(p + 0x5C); temp1 = *(unsigned int *)(p + 0x60);
        *(unsigned int *)(p + 0x20C) = temp0; *(unsigned int *)(p + 0x210) = temp1;
        temp0 = *(unsigned int *)(p + 0x64); temp1 = *(unsigned int *)(p + 0x68);
        *(unsigned int *)(p + 0x214) = temp0; *(unsigned int *)(p + 0x218) = temp1;
        *(unsigned int *)(p + 0x224) = 0;
        if (flags & 1) {
            unsigned int bit = flags & 2;
            void *head = (void *)sObstacleListHead;
            if (head != 0 && bit == (unsigned int)lbl_8055E5E8) {
                *(void **)(p + 0x224) = head;
                node = head;
                while (*(void **)((unsigned char *)node + 0x224) != head)
                    node = *(void **)((unsigned char *)node + 0x224);
                *(void **)((unsigned char *)node + 0x224) = self;
            } else {
                *(void **)(p + 0x224) = self;
            }
            lbl_8055E5E8 = (int)bit;
            sObstacleListHead = (int)self;
        } else {
            sObstacleListHead = 0;
        }
        if (*(void **)(c + 0x80) != 0) {
            void *iface = *(void **)(c + 0x80);
            struct IfaceVTable {
                void *pad0[3];
                int (*has)(void *, const char *);
                void *pad1;
                void *(*get)(void *, const char *);
                void *(*get2)(void *, const char *, const char *);
            };
            struct IfaceVTable *vt = (struct IfaceVTable *)*(void **)iface;
            if (vt->has(iface, lbl_8055A890)) {
                void *a = vt->get(iface, lbl_8055A890);
                void *b = vt->get2(iface, (const char *)&lbl_8055A8A0, lbl_8055A8A8);
                void *d = vt->get2(iface, lbl_8055A898, (const char *)b);
                fn_801DA758((int)self, (unsigned char *)d, (int)a);
                *(unsigned char *)(p + 0x222) = 1;
                for (i = 0; i < *(unsigned int *)(p + 0x24); i++) {
                    void *entry = i < *(int *)(p + 0x24) ?
                        *(void **)((unsigned char *)self + 0x14 + i * 4) : 0;
                    struct EntryVTable { unsigned int pad[16]; void (*call)(void *, int); };
                    ((struct EntryVTable *)*(void **)entry)->call(entry, 0x72);
                }
            }
        }
    }
}
#pragma scheduling on
void clampObstacleAxisVelocity(void *obstacle) {
    /* Clamp the obstacle's velocity at +0x124 along its +0x54 axis to +/-limit
     * (+0x238): when |dot| exceeds the limit the component is pulled back to
     * exactly +/-limit, while a |dot| above 0.01 but within the limit gets only
     * a half-strength correction; otherwise the velocity is left alone. */
    extern float lbl_80562478, sZeroF32, lbl_805624A4, lbl_805624AC, lbl_805624D8;
    float dot, magnitude, sign, limit;
    double absolute;
    float x, y, z;
    float scale;
    char *p = obstacle;
    dot = PSVECDotProduct((Vec *)(p + 0x124), (Vec *)(p + 0x54));
    limit = *(float *)(p + 0x238);
    scale = sZeroF32;
    absolute = __fabs(dot);
    magnitude = (float)absolute;
    if (magnitude > limit) {
        limit = limit < magnitude ? limit : magnitude;
        if (dot > sZeroF32) sign = lbl_805624AC;
        else sign = lbl_805624A4;
        scale = -sign * limit;
    } else if (magnitude > lbl_805624D8) {
        scale = -dot * lbl_80562478;
    }
    x = *(float *)(p + 0x124) + *(float *)(p + 0x54) * scale;
    y = *(float *)(p + 0x128) + *(float *)(p + 0x58) * scale;
    z = *(float *)(p + 0x12C) + *(float *)(p + 0x5C) * scale;
    *(float *)(p + 0x124) = x;
    *(float *)(p + 0x128) = y;
    *(float *)(p + 0x12C) = z;
}

extern void fn_8017B81C(void *);
extern void fn_8017C7C8(void *, float *, float *);
extern float lbl_805624AC, lbl_805624DC, lbl_805624E0, lbl_805624E4;
#pragma cplusplus on
#pragma scheduling on
/* Advance one obstacle for this frame: restart it when it is thrown fast enough,
 * relax or freeze its motion while it is active (a static obstacle snaps back to
 * its initial matrix), emit a type-9 event record with the transformed local point,
 * and clear the collider counter used by the physics step. */
extern "C" void updateObstacle(void *obstacle) {
    extern void updateNodeTransform(void *, int, int, int, int, int, int, int);
    extern void appendEventRecord(int, void *, int);
    struct Mtx48 {
        s32 w[12];
    };
    struct Obstacle {
        virtual void d0();
        virtual void d1();
        virtual void d2();
        u8 pad_04[0x38];
        Mtx48 mtx;
        u8 pad_6c[0x04];
        f32 rot[9];
        Vec worldPos;
        u8 pad_a0[0x78];
        Vec vel;
        Vec angVel;
        u8 pad_130[0xb4];
        s32 colliderCount;
        u8 pad_1e8;
        u8 colliderEnabled;
        u8 pad_1ea[2];
        Mtx48 initMtx;
        f32 activateTime;
        u8 isActive;
        u8 useStaticTransform;
        u8 externalUpdate;
        u8 pad_223[5];
        Vec localPt;
        u8 eventActive;
        u8 sendEvents;
        u8 pad_236[2];
        f32 timer;
    };
    struct Work {
        float first[3];
        float second[3];
        Vec output;
        void *object;
        u8 flag;
    } work;
    Obstacle *obj = (Obstacle *)obstacle;
    char *p = (char *)obstacle;
    if (obj->externalUpdate != 0) {
        obj->colliderEnabled = 0;
        fn_8017C7C8(obstacle, work.second, work.first);
        return;
    }
    if (PSVECDotProduct(&obj->vel, &obj->vel) > lbl_805624DC ||
        PSVECDotProduct(&obj->angVel, &obj->angVel) > lbl_805624DC) {
        if (*(float *)(p + 0x64) > lbl_805624E0)
            activateObstacle(obstacle);
    }
    if (obj->isActive != 0) {
        if (gFrameCount == 1 ||
            sCurrentGameTime > lbl_805624AC + obj->activateTime) {
            clearObstacleActiveFlag(obstacle);
            obj->angVel.x = 0.0f;
            obj->angVel.y = 0.0f;
            obj->angVel.z = 0.0f;
            obj->vel.x = 0.0f;
            obj->vel.y = 0.0f;
            obj->vel.z = 0.0f;
        } else if (obj->useStaticTransform == 0) {
            fn_8017B81C(obstacle);
            obj->vel.x *= 0.99983317f;
            obj->vel.y *= 0.99983317f;
            obj->vel.z *= 0.99983317f;
            obj->angVel.x *= 0.99983317f;
            obj->angVel.y *= 0.99983317f;
            obj->angVel.z *= 0.99983317f;
            if (obj->timer > 0.0f)
                clampObstacleAxisVelocity(obstacle);
            obj->eventActive = (obj->eventActive != 0 && *(float *)(p + 0x4c) > lbl_80562478);
        } else {
            fn_8017B81C(obstacle);
            obj->angVel.x = 0.0f;
            obj->angVel.y = 0.0f;
            obj->angVel.z = 0.0f;
            obj->vel.x = 0.0f;
            obj->vel.y = 0.0f;
            obj->vel.z = 0.0f;
            obj->mtx = obj->initMtx;
            ((void (*)(void *))updateNodeTransform)(obstacle);
        }
        if (*(float *)(p + 0x64) < lbl_805624E0) {
            obj->d2();
        }
    }
    if (obj->sendEvents != 0) {
        if (&work.output == &obj->localPt) {
            f32 x, y, z;
            f32 m0, m3, m6, m1, m4, m7, m2, m5, m8;
            m3 = obj->rot[3];
            m4 = obj->rot[4];
            m5 = obj->rot[5];
            m0 = obj->rot[0];
            m1 = obj->rot[1];
            m2 = obj->rot[2];
            m6 = obj->rot[6];
            m7 = obj->rot[7];
            m8 = obj->rot[8];
            x = obj->localPt.x;
            y = obj->localPt.y;
            z = obj->localPt.z;
            work.output.x = z * m6 + (x * m0 + y * m3);
            work.output.y = z * m7 + (x * m1 + y * m4);
            work.output.z = z * m8 + (x * m2 + y * m5);
        } else {
            f32 m00, m10, m20, m01, m11, m21, m02, m12, m22;
            m10 = obj->rot[3];
            m00 = obj->rot[0];
            m20 = obj->rot[6];
            work.output.x = obj->localPt.z * m20 + (obj->localPt.x * m00 + obj->localPt.y * m10);
            m11 = obj->rot[4];
            m01 = obj->rot[1];
            m21 = obj->rot[7];
            work.output.y = obj->localPt.z * m21 + (obj->localPt.x * m01 + obj->localPt.y * m11);
            m12 = obj->rot[5];
            m02 = obj->rot[2];
            m22 = obj->rot[8];
            work.output.z = obj->localPt.z * m22 + (obj->localPt.x * m02 + obj->localPt.y * m12);
        }
        work.output.x += obj->worldPos.x;
        work.output.y += obj->worldPos.y;
        work.output.z += obj->worldPos.z;
        work.object = obstacle;
        work.flag = obj->eventActive;
        appendEventRecord(9, &work.output, 0x14);
    }
    obj->colliderCount = 0;
}
#pragma cplusplus reset

#pragma scheduling on
void fn_801ABFF4(void) {
    /* Tail-call wrapper for fn_8017A57C. */
    fn_8017A57C();
}

/* Activates the obstacle `self` and notifies its group ring. If `self` is linked in a
   circular peer ring (next peer at +0x224), propagation is enabled (flag at +0x223),
   and the frame counter is past 1, clears +0x223 on every peer and invokes the event
   sink's f0 handler for each peer in the ring, then activates `self` via activateObstacle. */
void activateObstacleWithEvent(void *self, int **eventSink) {
    void *peer;
    peer = *(void **)((char *)self + 0x224);
    if (peer != 0 &&
        *(unsigned char *)((char *)self + 0x223) != 0 &&
        gFrameCount > 1) {
        while (peer != self) {
            *(unsigned char *)((char *)peer + 0x223) = 0;
            ((struct ObstacleEventSink *)eventSink)->f0(peer);
            peer = *(void **)((char *)peer + 0x224);
        }
        *(unsigned char *)((char *)self + 0x223) = 0;
    }
    activateObstacle(self);
}

#pragma push
#pragma processor 750
#pragma scheduling 750
#pragma use_lmw_stmw off
void fn_801AC0A0(void *arg0, const float *arg1, const float *arg2, int arg3, int arg4)
{
  extern float lbl_805624E8;
  extern int lbl_803357F0[];
  extern void fn_8017D2C8(void *, void *, void *, int, int);
  struct 
  {
    void *v;
    float a[3];
    float b[3];
    int c;
    int d;
  } event;
  float value;
  float scale;
  float squared;
  float z2;
  float y2;
  register float x2;
  float z;
  float x;
  if ((arg3 >= 100) && ((*(((unsigned char *) arg0) + 0x220)) == 0))
  {
    value = *((float *) (((char *) arg0) + 0xD4));
    scale = lbl_805624E8 * value;
    squared = scale * scale;
    if (PSVECDotProduct((Vec *) arg1, (Vec *) arg1) > squared)
    {
      x = arg1[0];
      z = arg1[1];
      z = arg1[2];
      x2 = arg2[0];
      ;
      z2 = arg2[2];
      event.v = lbl_803357F0;
      event.a[1] = z;
      event.a[0] = x;
      event.b[0] = x2;
      event.b[2] = z2;
      event.a[2] = z;
      event.b[1] = arg2[1];
      event.c = arg3;
      event.d = arg4;
      ((void (*)(void *, void *)) activateObstacleWithEvent)(arg0, &event);
    }
  }
  fn_8017D2C8(arg0, (void *) arg1, (void *) arg2, arg3, 0);
}
#pragma pop

extern void updateNodeTransform(void *, int, int, int, int, int, int, int);
extern void resetObjectFully(void *);
void reinitFencePost(void *post) {
    int m11, m3, m2, m1, m0, m4, m5, m6, m7, m8, m9, m10;
    /* Reactivate a fence post: copy its 12-float matrix (+0x1EC) into the node local matrix (+0x3C), refresh the transform, reset stream state, re-arm the visible flag. */
    activateObstacle(post);
    m0 = *(volatile int *)((char *)post + 0x1EC);
    m1 = *(volatile int *)((char *)post + 0x1F0);
    m2 = *(volatile int *)((char *)post + 0x1F4);
    m3 = *(volatile int *)((char *)post + 0x1F8);
    m4 = *(volatile int *)((char *)post + 0x1FC);
    m5 = *(volatile int *)((char *)post + 0x200);
    m6 = *(volatile int *)((char *)post + 0x204);
    m7 = *(volatile int *)((char *)post + 0x208);
    m8 = *(volatile int *)((char *)post + 0x20C);
    m9 = *(volatile int *)((char *)post + 0x210);
    m10 = *(volatile int *)((char *)post + 0x214);
    m11 = *(volatile int *)((char *)post + 0x218);
    *(int *)((char *)post + 0x3C) = m0;
    *(int *)((char *)post + 0x40) = m1;
    *(int *)((char *)post + 0x44) = m2;
    *(int *)((char *)post + 0x48) = m3;
    *(int *)((char *)post + 0x4C) = m4;
    *(int *)((char *)post + 0x50) = m5;
    *(int *)((char *)post + 0x54) = m6;
    *(int *)((char *)post + 0x58) = m7;
    *(int *)((char *)post + 0x5C) = m8;
    *(int *)((char *)post + 0x60) = m9;
    *(int *)((char *)post + 0x64) = m10;
    *(int *)((char *)post + 0x68) = m11;
    updateNodeTransform(post, m10, m9, m8, m7, m6, m5, m4);
    resetObjectFully(post);
    *(unsigned char *)((char *)post + 0x223) = 1;
    *(unsigned char *)((char *)post + 0x234) = *(unsigned char *)((char *)post + 0x235);
}

#pragma dont_inline on
void activateObstacle(void *obj) {
    /* Set the object's active flag and seed its +0x21C field from the global float. */
    *(unsigned char *)((char *)obj + 0x220) = 1;
    *(float *)((char *)obj + 0x21C) = sCurrentGameTime;
}
#pragma dont_inline off

void clearObstacleActiveFlag(void *obj) {
    /* Clear this object's active flag at +0x220, if it is set. */
    if (*(unsigned char *)((char *)obj + 0x220) != 0) {
        *(unsigned char *)((char *)obj + 0x220) = 0;
    }
}

/* Allocate and construct a DynamicObstacle: run the shared obstacle base
 * constructor, then install the primary vtable at +0 and the secondary
 * (trailing) vtable at +0x23C. The allocation is tagged "DynamicObstacle". */
void *createDynamicObstacle(void) {
    const char *allocTag = sDynamicObstacleName;
    void *obj = ((void *(*)(int, const char *))operatorNew)(0x244, allocTag);
    if (obj != 0) {
        constructObstacleBase(obj);
        *(void **)obj = &sDynamicObstacleVtable;
        *(void **)((char *)obj + 0x23C) = (char *)&sDynamicObstacleVtable + 0x54;
    }
    return obj;
}

/* Obstacle deleting-destructor: clears the obstacle list head, runs the stream-object cleanup, and frees the obstacle when deleteFlag > 0. */ void *destroyObstacle(void *object, int deleteFlag) {
    /* Deleting-destructor-like helper: clears global state, runs cleanup on the object if present, frees when deleteFlag > 0, and returns the object. */
    if (object != 0) {
        sObstacleListHead = 0;
        if (object != 0 && object != 0) fn_80179EE8(object, 0);
        if (deleteFlag > 0) fn_80128668(object);
    }
    return object;
}

/* FencePost_construct - the "fencepst" fence post's constructor.  Builds the obstacle base it
 * shares with the other obstacles (constructObstacleBase), installs this class's vtable, takes the next
 * free slot in the level's post table and clears the post's rope point index; the first post
 * of a level also drops the rope solver the fence is built from (buildFenceRope makes it). */
void *constructFencePost(void *object) {
    /* A fence post past the obstacle base every obstacle starts with. */
    struct FencePost {
        void *vtable;   /* 0x000 this class's vtable, sFencePostVtable */
        u8 pad[0x24C];
        s32 index;      /* 0x250 this post's slot in the level's post table */
        s32 pointIndex; /* 0x254 the post's first rope point, -1 until the rope is built */
    };
    struct FencePost *post = (struct FencePost *)object;

    constructObstacleBase(object);
    post->vtable = &sFencePostVtable;
    if (*(volatile int *)&sFencePostCount == 0) {
        sFenceRope = 0;
    }
    {
        s32 count = *(volatile int *)&sFencePostCount;
        post->index = count;
        *(volatile int *)&sFencePostCount = count + 1;
    }
    sFencePostTable[post->index] = object;
    post->pointIndex = -1;
    return object;
}

extern void destroyTexPatternAnimation(void);
/* Fence post destructor: reset the vtable, decrement the shared post count and
 * release the fence rope when the last post goes, run the obstacle-base cleanup,
 * and free the post when shouldFree > 0. */
void **destroyFencePost(void **post, int shouldFree) {
    if (post != 0) {
        *post = sFencePostVtable;
        sFencePostCount = sFencePostCount - 1;
        if (sFencePostCount == 0) {
            int rope = sFenceRope;
            if (rope != 0) {
                ((void (*)(int))destroyTexPatternAnimation)(rope);
                sFenceRope = 0;
            }
        }
        if (post != 0) {
            sObstacleListHead = 0;
            if (post != 0 && post != 0) fn_80179EE8(post, 0);
        }
        if (shouldFree > 0) fn_80128668(post);
    }
    return post;
}

extern void Abend_Log(const char *, ...);
#pragma scheduling invalid_target
/* Initialize a fence pole: build the obstacle base from config, store the radius fields, and bind to the previous post in sFencePostTable if within fencePoleBindRangeSq. */ void initFencePole(void *post, void *config) {
    extern float fencePoleBindRangeSq;
    extern char sFencePoleBindLog[];
    int postIndex;
    int hasPreviousPost;
    float defaultRadius;
    float radius;
    void *previousPost;

    /* Initialize fence pole state, copy base fields from config, and bind to the previous pole if it is within range. */
    *(void **)((char *)post + 0x23C) = 0;
    *(void **)((char *)post + 0x240) = 0;
    fn_801A9AB0(post, config);
    postIndex = *(int *)((char *)post + 0x250);
    radius = *(float *)((char *)config + 0x5C);
    defaultRadius = sZeroF32;
    hasPreviousPost = postIndex > 0;
    *(float *)((char *)post + 0x248) = radius;
    *(float *)((char *)post + 0x244) = defaultRadius;
    *(float *)((char *)post + 0x24C) = defaultRadius;
    *(void **)((char *)post + 0x23C) = 0;
    if (hasPreviousPost) {
        previousPost = sFencePostTable[postIndex - 1];
        if (PSVECSquareDistance((const Vec *)((char *)previousPost + 0x60),
                                (const Vec *)((char *)post + 0x60)) < fencePoleBindRangeSq) {
            *(void **)((char *)post + 0x23C) = previousPost;
            Abend_Log(sFencePoleBindLog, previousPost);
        }
    }
}
extern int createParticleSim(int, int, int);
#define fencePostCount sFencePostCount  // number of fence posts placed in the level
#define fenceRope      sFenceRope  // shared rope ("ppsys") solver strung across them
#pragma dont_inline on
// Build the shared rope solver once fence posts exist: 5 rope points per post,
// 4 fewer links, kept for every fence post in the level to share.
/* Build the shared rope solver once fence posts exist: 5 rope points per post, 4 fewer links, shared by every post in the level. */ void buildFenceRope(void) {
    s32 postCount = fencePostCount;
    if (postCount > 0) {
        fenceRope = createParticleSim(postCount * 5, postCount * 5 - 1, postCount);
    }
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern float PSQUATMultiply(void *, void *);
extern void fn_801A2674(void *, int, int, float);
extern void fn_801C1CBC(int, int, void *, int, void *, int, void *);
extern float lbl_805624AC, lbl_805624F0, lbl_805624F4, lbl_805624F8;
#pragma push
#pragma opt_lifetimes off
void fn_801AC544(void *arg0)
{
    int record_index;
    int unused_choice;
  struct Point
  {
    float x;
    float y;
    float z;
    float a;
    float b;
  };
  struct Link
  {
    int a;
    int b;
    float distance;
    float value;
  };
  struct Anchor
  {
    int index;
    void *matrix;
    int unused;
  };
  struct Point points[320];
  struct Link links[320];
  struct Anchor anchors[64];
  Vec a;
  Vec b;
  int npoints;
  int nlinks;
  int nanchors;
  int i;
  int j;
  int temp;
  float temp2;
  float temp3;
  reinitFencePost(arg0);
  temp = *((int *) (((char *) arg0) + 0x250));
  if ((temp == (sFencePostCount - 1)) && (sFenceRope != 0))
  {
    float divisor = lbl_805624F4;
    float one = lbl_805624AC;
    float base = lbl_80562478;
    float factor = lbl_805624F0;
    float val = lbl_805624F8;
    float zero = sZeroF32;
    npoints = (nlinks = (nanchors = 0));
    {
      void **iter = sFencePostTable;
      for (i = 0; i < sFencePostCount; iter++, i++)
      {
        char *obj = *iter;
        float *m = (float *) (obj + 0x1ec);
        float *v = (float *) (obj + 0x244);
        char *parent;
        if ((&a) == ((Vec *) v))
        {
          float x = v[0];
          float y = v[1];
          float z = v[2];
          float r2 = z * m[8];
          float p0 = x * m[0];
          float p1 = y * m[3];
          float p2 = z * m[6];
          float xx = p2 + (p0 + p1);
          float q0 = x * m[1];
          float q1 = y * ((0, m[4]));
          float q2 = z * m[7];
          float yy = q2 + (q0 + q1);
          float r0 = x * m[2];
          float r1 = y * m[5];
          float zz = r2 + (r0 + r1);
          a.z = zz;
          a.y = yy;
          a.x = xx;
        }
        else
        {
          temp2 = m[6];
          temp3 = m[0];
          record_index = 2;
          unused_choice = arg0 ? 1 : 2;
          a.x = (v[record_index] * temp2) + ((v[1] * m[3]) + (v[0] * temp3));
          a.y = (m[7] * v[record_index]) + ((m[1] * v[0]) + (((0, v[1])) * m[4]));
          a.z = (m[8] * v[record_index]) + ((v[0] * m[record_index]) + (v[1] * m[5]));
        }
        a.x += m[9];
        a.y += m[10];
        a.z += m[11];
        parent = (0, *((char **) (obj + 0x23c)));
        if (parent)
        {
          float d = base + (factor * PSQUATMultiply(obj + 0x210, parent + 0x210));
          if (*((void **) (obj + 0x240)))
          {
            fn_801A2674(*((void **) (obj + 0x240)), npoints, npoints + 5, d);
          }
          parent = *((char **) (obj + 0x23c));
          m = (float *) (parent + 0x1ec);
          v = (float *) (parent + 0x244);
          if ((&b) == ((Vec *) v))
          {
            float x = v[0];
            float y = v[1];
            float z = v[2];
            float p0 = x * m[0];
            float p1 = y * m[3];
            float p2 = z * m[6];
            float xx = p2 + (p0 + p1);
            float q0 = x * m[1];
            float q1 = m[4] * y;
            float q2 = z * m[7];
            float yy = q2 + (q0 + q1);
            float r0 = x * m[2];
            float r1 = y * m[5];
            float r2 = z * m[8];
            float zz = r2 + (r1 + r0);
            b.x = xx;
            b.y = yy;
            b.z = zz;
          }
          else
          {
            b.x = (v[record_index] * ((0, m[6]))) + ((v[0] * ((float) m[0])) + (v[1] * m[3]));
            b.y = (v[record_index] * m[7]) + ((v[0, 0] * m[1]) + (v[1] * m[4]));
            b.z = (v[record_index] * m[8]) + ((v[0] * m[record_index]) + (v[1] * ((0, m[5]))));
          }
          b.x += m[9];
          b.y += m[10];
          b.z += m[11];
          for (j = 0; j < 5; j++)
          {
            if (j > 0)
            {
              float t = ((float) j) / divisor;
              float s = one - t;
              points[npoints].y = (b.y * s) + (a.y * t);
              points[npoints].x = (((0, b.x)) * s) + (a.x * t);
              points[npoints].z = (b.z * s) + (a.z * t);
              points[npoints].a = one;
              points[npoints].b = one;
              npoints++;
            }
            links[nlinks].b = npoints - 1;
            links[nlinks].distance = zero;
            links[nlinks].a = npoints;
            links[nlinks].value = val;
            nlinks++;
          }

        }
        anchors[nanchors].matrix = obj + 0x3c;
        anchors[nanchors].unused = 0;
        anchors[nanchors].index = npoints;
        nanchors++;
        *((int *) (obj + 0x254)) = npoints;
        points[npoints].x = a.x;
        points[npoints].y = a.y;
        points[npoints].z = a.z;
        points[npoints].a = one;
        points[npoints].b = one;
        npoints++;
      }

    }
    for (i = 0; i < nlinks; i++)
    {
      PSQUATMultiply(&points[links[i].a], &points[links[i].b]);
      links[i].distance = zero;
    }

    fn_801C1CBC(sFenceRope, npoints, points, nlinks, links, nanchors, anchors);
  }
}
#pragma pop

#pragma dont_inline reset

#pragma push
#pragma scheduling 603
void updateFencePost(void *post) {
    /* Fence post per-frame update (vtable slot +0x1C): run the base obstacle
       update, then while the post is active (+0x220) damp its sway vector at
       +0x124 by 0.9x, zero +0x118, twist the sway by 0.1 * cross(+0x48, +0x1F8)
       while the factor at +0x4C is below 0.92, and copy +0x210 to +0x60. */
    extern void updateObstacle(void *);
    extern float sZeroF32 /* 0.0 */, lbl_805624CC /* 0.9 */, lbl_80562508 /* 0.92 */, sTenthF32 /* 0.1 */;
    float dampedX, dampedY, dampedZ;
    float damping, zero, swayX;
    float posZ, posY, posX;
    char *postBytes = post;
    updateObstacle(post);
    if (*(unsigned char *)(postBytes + 0x220)) {
        Vec cross;
        swayX = *(float *)(postBytes + 0x124);
        damping = lbl_805624CC;
        dampedX = swayX * damping;
        dampedY = *(float *)(postBytes + 0x128) * damping;
        dampedZ = *(float *)(postBytes + 0x12C) * damping;
        zero = sZeroF32;
        *(float *)(postBytes + 0x118) = zero;
        *(float *)(postBytes + 0x11C) = zero;
        *(float *)(postBytes + 0x120) = zero;
        *(float *)(postBytes + 0x124) = dampedX;
        *(float *)(postBytes + 0x128) = dampedY;
        *(float *)(postBytes + 0x12C) = dampedZ;
        PSVECCrossProduct((Vec *)(postBytes + 0x48), (Vec *)(postBytes + 0x1F8), &cross);
        if (*(float *)(postBytes + 0x4C) < lbl_80562508) {
            float crossX = cross.x;
            float twist = sTenthF32;
            *(float *)(postBytes + 0x124) = *(float *)(postBytes + 0x124) + crossX * twist;
            *(float *)(postBytes + 0x128) = *(float *)(postBytes + 0x128) + cross.y * twist;
            *(float *)(postBytes + 0x12C) = *(float *)(postBytes + 0x12C) + cross.z * twist;
        }
        posX = *(float *)(postBytes + 0x210);
        posY = *(float *)(postBytes + 0x214);
        posZ = *(float *)(postBytes + 0x218);
        *(float *)(postBytes + 0x60) = posX;
        *(float *)(postBytes + 0x64) = posY;
        *(float *)(postBytes + 0x68) = posZ;
    }
}
#pragma pop
extern float s_floatEpsilon, animLerpFraction, lbl_805624AC;
struct Pair_801ACB30 { int a, b; };
static inline void transform_801ACB30(const float *m, const float *src, float *dst) {
    if (dst == src) {
        float m3 = m[3];
        float y = src[1];
        float m4 = m[4];
        float m5 = m[5];
        float m0 = m[0];
        float x = src[0];
        float m1 = m[1];
        float m2 = m[2];
        float m6 = m[6];
        float z = src[2];
        float m7 = m[7];
        float m8 = m[8];
        dst[0] = (z * m6) + ((x * m0) + (y * m3));
        dst[1] = (z * m7) + ((x * m1) + (y * m4));
        dst[2] = (z * m8) + ((x * m2) + (y * m5));
    } else {
        {
            float m3 = m[3];
            float y = src[1];
            float m0 = m[0];
            float x = src[0];
            float m6 = m[6];
            float z = src[2];
            dst[0] = (z * m6) + ((x * m0) + (y * m3));
        }
        {
            float m4 = m[4];
            float y = src[1];
            float m1 = m[1];
            float x = src[0];
            float m7 = m[7];
            float z = src[2];
            dst[1] = (z * m7) + ((x * m1) + (y * m4));
        }
        {
            float m5 = m[5];
            float y = src[1];
            float m2 = m[2];
            float x = src[0];
            float m8 = m[8];
            float z = src[2];
            dst[2] = (z * m8) + ((x * m2) + (y * m5));
        }
    }
    dst[0] += m[9]; dst[1] += m[10]; dst[2] += m[11];
}
__declspec(section ".data") extern float s_floatEpsilon;
void fn_801ACB30(void *arg0, int arg1) {
    struct Mat33 { float m[9]; };
    struct Vec3 { float v[3]; };
    char *p = (char *)arg0;
    float *out = (float *)(arg1 + *(int *)(p + 8));
    float one = lbl_805624AC;
    float tmp[12];
    float st[3];
    float st2[3];
    int i;

    if ((float)__fabs(animLerpFraction - one) <= s_floatEpsilon) {
        *(struct Mat33 *)out = *(struct Mat33 *)(p + 0x70);
        *(struct Vec3 *)(out + 9) = *(struct Vec3 *)(p + 0x94);
    } else {
        float t = animLerpFraction;
        float *a = (float *)(p + 0x70);
        float *b = (float *)(p + 0xA0);
        for (i = 0; i < 12; i++) {
            float va = a[i];
            float vb = b[i];
            tmp[i] = vb + t * (va - vb);
        }
        *(struct Mat33 *)out = *(struct Mat33 *)tmp;
        *(struct Vec3 *)(out + 9) = *(struct Vec3 *)(tmp + 9);
    }
    *(short *)(out + 12) = *(short *)(p + 0x6C);
    if (*(void **)(p + 0x23C) != 0) {
        char *q;
        transform_801ACB30((float *)(p + 0x3C), (float *)(p + 0x244), st);
        q = *(char **)(p + 0x23C);
        transform_801ACB30((float *)(q + 0x3C), (float *)(q + 0x244), st2);
    }
}

typedef struct { u8 pad[0x23C]; void *unk_0x23C; u8 pad2[0x14]; s32 unk_0x254; } Obj_801ACF94;
typedef struct { u8 pad[0x254]; s32 unk_0x254; } Mesh_801ACF94;
extern int sFencePostCount, sFenceRope;
extern float sZeroF32, lbl_805624AC, lbl_80562510;
extern void fn_801C2694(void *, int *, float *, float *, float *, float *, float *, float, float);
extern void appendEventRecord(int, void *, int);
#pragma scheduling invalid_target
/* Each frame: transform the shared fence rope's point cloud, then emit every post's slice of it (prevPost->pointIndex..pointIndex) as EFX event type 6. */ void emitFenceRopeMeshEvents(void)
{
  char paramTemplate[0x34];
  char event[0x54];
  float *src;
  char points[0xED0];
  void **postPtr;
  int n;
  int postIndex;
  int zero;
  int lastPoint;
  int pointCount;
  int byteOffset;
  void *rope;
  void *prevPost;
  void *post;
  float *srcBase;
  float *eventFloats;
  float fillValue;
  float markerValue;
  float tailValue;
  float px;
  float py;
  float pz;
  rope = (void *) sFenceRope;
  if (rope != 0)
  {
    fillValue = sZeroF32;
    markerValue = lbl_805624AC;
    tailValue = lbl_80562510;
    *((int *) paramTemplate) = 0x13C;
    ((float *) paramTemplate)[1] = fillValue;
    ((float *) paramTemplate)[2] = fillValue;
    ((float *) paramTemplate)[3] = fillValue;
    ((float *) paramTemplate)[4] = fillValue;
    ((float *) paramTemplate)[5] = fillValue;
    ((float *) paramTemplate)[6] = fillValue;
    ((float *) paramTemplate)[7] = fillValue;
    ((float *) paramTemplate)[8] = markerValue;
    ((float *) paramTemplate)[9] = fillValue;
    ((float *) paramTemplate)[10] = fillValue;
    ((float *) paramTemplate)[11] = tailValue;
    ((float *) paramTemplate)[12] = fillValue;
    fn_801C2694(rope, (int *) points, (float *) paramTemplate, (float *) (paramTemplate + 0x28), (float *) (paramTemplate - (-0x1C)), (float *) (paramTemplate + 0x10), (float *) (paramTemplate + 4), markerValue, fillValue);
    postPtr = (void **) sFencePostTable;
    postIndex = 0;
    zero = 0;
    while (postIndex < sFencePostCount)
    {
      post = *postPtr;
      prevPost = *((void **) (((char *) post) + 0x23C));
      if (prevPost != 0)
      {
    int first;
    int endPoint;
        endPoint = *((int *) (((char *) post) + 0x254));
        first = *((int *) (((char *) prevPost) + 0x254));
        srcBase = (float *) points;
        lastPoint = endPoint;
        eventFloats = (float *) event;
        byteOffset = first * 12;
        *((int *) eventFloats) = zero;
        pointCount = (lastPoint - first) + 1;
        *((int *) (((char *) ((float *) event)) + 4)) = postIndex;
        *((int *) (event + 8)) = pointCount;
        src = (float *) (((char *) srcBase) + byteOffset);
        n = 0;
        while (n < (*((int *) (event + 8))))
        {
          px = src[0];
          n++;
          py = src[1];
          eventFloats[3] = px;
          pz = src[2];
          src += 3;
          eventFloats[4] = py;
          eventFloats[5] = pz;
          eventFloats += 3;
        }

        appendEventRecord(6, event, 0x54);
      }
      postPtr++;
      postIndex++;
    }

  }
}
/* A spring between a point of a rigid body (+0x34) and a target point: a fixed
   world point (+0x00) when there is no second body (+0x0C == 0), or that body's
   world position of +0x00.  initSpring/fn_801AD148/fn_801AD28C set one up and
   applySpringForce measures it and feeds the force it produces into the bodies. */
typedef struct Spring {
    Vec target;                 /* +0x00: point to pull the anchor towards */
    void *other;                /* +0x0C: the body +0x00 is a point of, 0 for a fixed point */
    Vec anchor;                 /* +0x10: point on `body`, in its own frame */
    float strength;             /* +0x1C: force per unit of stretch */
    float damping;              /* +0x20: force per unit of closing speed */
    float range;                /* +0x24: how far past the rest length the spring still acts */
    float restLength;           /* +0x28 */
    float stretch;              /* +0x2C: out: how far past the rest length it is */
    float flatDistance;         /* +0x30: out: the target-anchor distance ignoring height */
    void *body;                 /* +0x34 */
} Spring;

#pragma scheduling 750

extern float sTenthF32;
extern float sSpringDampingBase;
extern float sZeroF32;
#pragma scheduling off
#pragma opt_propagation off
/* Initialize a spring: store the world target and the local anchor, the second
   body (or zero for a fixed point), strength and range; derive damping as a
   fixed fraction of strength; zero the rest length and stretch. */
/* Initialize a Spring: store world target, second body (0 for fixed point), local anchor, strength and range; damping = sTenthF32 * (sSpringDampingBase * strength); zero restLength and stretch. */ void initSpring(void *spring, void *target, void *other, void *anchor, float strength, float range) {
    float damping, scaledStrength, anchorZ, anchorY, anchorX, targetZ, targetY, targetX, zeroFloat;
    int zeroInt;
    damping = sSpringDampingBase;
    zeroInt = 0;
    zeroFloat = sZeroF32;
    scaledStrength = damping * strength;
    damping = sTenthF32;
    *(int *)&((Spring *)spring)->other = zeroInt;
    targetX = ((Vec *)target)->x;
    damping = damping * scaledStrength;
    targetY = ((Vec *)target)->y;
    targetZ = ((Vec *)target)->z;
    anchorX = ((Vec *)anchor)->x;
    anchorY = ((Vec *)anchor)->y;
    anchorZ = ((Vec *)anchor)->z;
    ((Spring *)spring)->restLength = zeroFloat;
    ((Spring *)spring)->stretch = zeroFloat;
    ((Spring *)spring)->target.x = targetX;
    ((Spring *)spring)->target.y = targetY;
    ((Spring *)spring)->target.z = targetZ;
    *(int *)&((Spring *)spring)->other = (int)other;
    ((Spring *)spring)->anchor.x = anchorX;
    ((Spring *)spring)->anchor.y = anchorY;
    ((Spring *)spring)->anchor.z = anchorZ;
    ((Spring *)spring)->strength = strength;
    ((Spring *)spring)->range = range;
    ((Spring *)spring)->damping = damping;
}
#pragma processor 750
#pragma scheduling invalid_target
void fn_801AD148(void *arg0, void *arg1, void *arg2, f32 farg0, f32 farg1) {
    Vec sp14;
    Vec sp8;
    f32 diffX, diffY, diffZ;
    f32 outX, outY, outZ;

    transformPointToWorld(*(void **)((char *)arg0 + 0x34), &sp14, arg1);
    if (arg2 != 0) {
        diffX = sp14.x - *(f32 *)((char *)arg2 + 0x60);
        sp8.x = diffX;
        diffY = sp14.y - *(f32 *)((char *)arg2 + 0x64);
        sp8.y = diffY;
        diffZ = sp14.z - *(f32 *)((char *)arg2 + 0x68);
        sp8.z = diffZ;

        outX = ((diffY * *(f32 *)((char *)arg2 + 0x40)) + (diffX * *(f32 *)((char *)arg2 + 0x3C))) + (diffZ * *(f32 *)((char *)arg2 + 0x44));
        outY = ((diffY * *(f32 *)((char *)arg2 + 0x4C)) + (diffX * *(f32 *)((char *)arg2 + 0x48))) + (diffZ * *(f32 *)((char *)arg2 + 0x50));
        outZ = ((diffY * *(f32 *)((char *)arg2 + 0x58)) + (diffX * *(f32 *)((char *)arg2 + 0x54))) + (diffZ * *(f32 *)((char *)arg2 + 0x5C));

        sp8.x = outX;
        sp8.y = outY;
        sp8.z = outZ;
    } else {
        sp8.x = sp14.x;
        sp8.y = sp14.y;
        sp8.z = sp14.z;
    }
    initSpring(arg0, &sp8, arg2, arg1, farg0, farg1);
}
extern void initSpring(void *, void *, void *, void *, f32, f32);
#pragma scheduling on
void fn_801AD28C(void *arg0, void *arg1, void *arg2, Vec *arg3, f32 farg1, f32 farg0) {
    Vec sp20;
    Vec sp14;
    Vec delta;
    f32 z, y, x;
    f32 distance;
    transformPointToWorld(*(void **)((char *)arg0 + 0x34), &sp20, arg1);
    if (arg2 != 0) {
        transformPointToWorld(arg2, &sp14, arg3);
    } else {
        x = arg3->x;
        y = arg3->y;
        z = arg3->z;
        sp14.x = x;
        sp14.y = y;
        sp14.z = z;
    }
    delta.x = sp14.x - sp20.x;
    delta.y = sp14.y - sp20.y;
    delta.z = sp14.z - sp20.z;
    distance = PSVECMag(&delta);
    *(f32 *)((char *)arg0 + 0x28) = distance;
    initSpring(arg0, arg3, arg2, arg1, farg1, farg0);
    *(f32 *)((char *)arg0 + 0x28) = distance;
}

/* Measure a spring and apply it.  Both ends are brought into the world: the
   anchor (+0x10) through the body at +0x34, the target (+0x00) through the
   second body at +0x0C when there is one.  Their separation is written back as
   the stretch past the rest length (+0x2C) and as the distance ignoring height
   (+0x30); while that stretch lies between the epsilon and the spring's range,
   the relative speed of the two ends and the spring's own pull are added into a
   force and pushed into the body at the anchor - and, for a spring between two
   bodies, into the other body the other way round. */
#pragma scheduling invalid_target
/* Measure a spring between a body anchor and its target, store its stretch/flat distance, and apply the damping plus stretch force to both connected bodies. */ void applySpringForce(Spring *spring) {
    extern double mslSqrt(float);              /* sqrt */
    extern float sZeroF32;                     /* 0.0f */
    extern float lbl_805624A4;                     /* -1.0f */
    extern float lbl_805624AC;                     /* 1.0f */
    extern float lbl_80562518;                     /* 0.001f */
    extern void velocityAtPoint(void *, Vec *, Vec *); /* velocity of a body at a world point */
    extern void applyForceAtPoint(void *, Vec *, Vec *); /* add a force at a world point */
    Vec anchorPos;
    Vec targetPos;
    Vec delta;
    Vec direction;
    Vec force;
    Vec anchorVel;
    Vec targetVel;
    Vec closingVel;
    float length;
    float minLength;
    float flatDistance;
    float factor;
    float dz2;
    float dx2;
    float restLength;
    float stretch;

    /* Where the two ends of the spring are in the world: the anchor goes
       through the body's frame, the target through the second body's when the
       spring hangs off another body rather than off a fixed point. */
    transformPointToWorld(spring->body, &anchorPos, &spring->anchor);
    if (spring->other != 0) {
        transformPointToWorld(spring->other, &targetPos, &spring->target);
    } else {
        targetPos.x = spring->target.x;
        targetPos.y = spring->target.y;
        targetPos.z = spring->target.z;
    }

    delta.x = targetPos.x - anchorPos.x;
    delta.y = targetPos.y - anchorPos.y;
    delta.z = targetPos.z - anchorPos.z;
    length = PSVECMag(&delta);
    dz2 = delta.z * delta.z;
    dx2 = delta.x * delta.x;
    flatDistance = (float) mslSqrt(dx2 + dz2);
    restLength = spring->restLength;
    minLength = lbl_80562518;
    stretch = length - restLength;
    spring->flatDistance = flatDistance;
    spring->stretch = stretch;

    if (length > minLength && length < restLength + spring->range) {
        float invLength;
        float zero;
        float damping;
        invLength = lbl_805624AC / length;
        zero = sZeroF32;
        force.x = zero;
        force.y = zero;
        force.z = zero;
        direction.x = delta.x * invLength;
        direction.y = delta.y * invLength;
        direction.z = delta.z * invLength;
        velocityAtPoint(spring->body, &anchorVel, &anchorPos);

        if (spring->other != 0) {
            velocityAtPoint(spring->other, &targetVel, &targetPos);
        } else {
            targetVel.x = sZeroF32;
            targetVel.y = sZeroF32;
            targetVel.z = sZeroF32;
        }

        /* Damping works against the speed the two ends approach each other at,
           the spring itself against the stretch past the rest length. */
        closingVel.x = targetVel.x - anchorVel.x;
        closingVel.y = targetVel.y - anchorVel.y;
        closingVel.z = targetVel.z - anchorVel.z;
        damping = spring->damping;
        force.x = closingVel.x * damping;
        force.y = closingVel.y * damping;
        force.z = closingVel.z * damping;

        if (length > spring->restLength) {
            factor = spring->strength * (length - spring->restLength);
            force.x += direction.x * factor;
            force.y += direction.y * factor;
            force.z += direction.z * factor;
        }

        applyForceAtPoint(spring->body, &force, &anchorPos);
        if (spring->other != 0) {
            /* the second body gets the same force the other way round */
            force.x *= lbl_805624A4;
            force.y *= lbl_805624A4;
            force.z *= lbl_805624A4;
            applyForceAtPoint(spring->other, &force, &anchorPos);
        }
    }
}
#pragma scheduling on
/* Thin forwarding thunk: game init calls this to build the fence rope via buildFenceRope. */
void fn_801AD5EC(void) {
    buildFenceRope();
}

/* Per-frame forwarding thunk: the effect-list update calls this, which (via emitFenceRopeMeshEvents)
   transforms a mesh from the root object and emits each object's vertex slice as an EFX event. */
void emitFenceRopeMeshEventsThunk(void) {
    emitFenceRopeMeshEvents();
}

extern float lbl_8056249C;
extern float lbl_805624F4;
#pragma push
#pragma cplusplus on
extern "C" void fn_801AD5F4(void *arg0, void *arg1) {
    class Obj {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16(float *, float *, int, int);
    };
    register float scale = 5.0f;
    register float factor = 0.8f;
    float sp14[3];
    float sp8[3];
    register float temp_f2;
    register float temp_f1;
    register float temp_f0;
    float temp;
    float temp2;
    float temp3;

    sp14[0] = *(float *)((char *)arg0 + 4) * scale;
    sp14[1] = *(float *)((char *)arg0 + 8) * scale;
    sp14[2] = *(float *)((char *)arg0 + 0xC) * scale;
    temp3 = *(float *)((char *)arg1 + 0x64);
    temp = *(float *)((char *)arg0 + 0x14);
    temp2 = *(float *)((char *)arg0 + 0x18) + (factor * (*(float *)((char *)arg1 + 0x68) - *(float *)((char *)arg0 + 0x18)));
    temp_f2 = temp2;
    temp_f1 = temp + (factor * (temp3 - temp));
    temp_f0 = *(float *)((char *)arg0 + 0x10) + (factor * (*(float *)((char *)arg1 + 0x60) - *(float *)((char *)arg0 + 0x10)));
    sp8[0] = temp_f0;
    sp8[1] = temp_f1;
    sp8[2] = temp_f2;
    ((Obj *)arg1)->v16(sp14, sp8,
                       *(int *)((char *)arg0 + 0x1C),
                       *(int *)((char *)arg0 + 0x20));
}
#pragma scheduling on
#pragma pop

extern void notifyEventListenersList2(void *, void *);
extern void fn_801AC0A0();
extern void notifySoeventListenersList2(void *, int);
extern void fn_801A9AB0(void *, void *);
extern void notifySecondDispatchListeners(void *);
extern void notifySolidListenersList2(void *);
#pragma push
#pragma opt_propagation off
/* Destructor for a "DynamicObstacle": reset the primary and +0x23C embedded notifier vtables,
 * notify the notifier's listeners, clear +0x240 and the obstacle list head sObstacleListHead, run the
 * obstacle-base cleanup, and free the object when shouldFree > 0. */
void *destroyDynamicObstacle(void *obstacle, int shouldFree) {
    void *notifier;
    if (obstacle != 0) {
        *(void **)obstacle = &sDynamicObstacleVtable;
        notifier = obstacle;
        *(void **)((u8 *)obstacle + 0x23C) = (char *)&sDynamicObstacleVtable + 0x54;
        if (notifier != 0) {
            notifier = (u8 *)notifier + 0x23C;
        }
        notifySolidListenersList2(notifier);
        *(int *)((u8 *)obstacle + 0x240) = 0;
        if (obstacle != 0) {
            sObstacleListHead = 0;
            if (obstacle != 0) {
                if (obstacle != 0) {
                    fn_80179EE8(obstacle, 0);
                }
            }
        }
        if (shouldFree > 0) {
            ((void (*)(void *))fn_80128668)(obstacle);
        }
    }
    return obstacle;
}
/* In-place constructor for a DynamicObstacle: runs the shared obstacle
 * construction from the mode config fn_801A9AB0, keeps the config's +0x80
 * interface in the object's +0x240 field, and notifies the second dispatch list
 * of the new object's notifier sub-object at +0x23C. Pairs with
 * destroyDynamicObstacle. */
void constructDynamicObstacle(void *obstacle, void *cfg) {
    fn_801A9AB0(obstacle, cfg);
    *(int *)((char *)obstacle + 0x240) = *(int *)((char *)cfg + 0x80);
    if (obstacle != 0) {
        obstacle = (unsigned char *)obstacle + 0x23C;
    }
    notifySecondDispatchListeners(obstacle);
}
#pragma pop
extern void notifyEventListenersList2(void *arg0, void *arg1);
void fn_801AD7A4(void *object, void *unused, void *eventData, int slotIndex) {
    /* Forward an event notification to listeners for slot indices below 8, using the object's subobject at +0x23C when present. */
    if (slotIndex >= 8) return;
    if (object != 0) object = (char *)object + 0x23C;
    notifyEventListenersList2(object, eventData);
}
/* Post an obstacle event for `obstacle` (two vectors and an event code, via the
 * obstacle-event dispatcher fn_801AC0A0); when `vehicle` is one of the four
 * soevent tags (CAR/PCAR/ACAR/NCAR at +0x10), also notify the second dispatch
 * list's slot-2 listeners (notifySoeventListenersList2) with the obstacle's notifier sub-object
 * at +0x23C and the vehicle's record index at +0x1EC. */
void postObstacleEventForVehicle(void *obstacle, float *vecA, float *vecB, int eventCode, void *vehicle) {
    fn_801AC0A0(obstacle, vecA, vecB, eventCode, (int)vehicle);
    if (vehicle != 0) {
        s32 isVehicle;
        s32 fourcc = *(s32 *)((char *)vehicle + 0x10);
        isVehicle = 0;
        if ((u32)(fourcc + 0xBCBF0000) == 0x5220U ||
            (u32)(fourcc + 0xAFBD0000) == 0x4152U ||
            (u32)(fourcc + 0xBEBD0000) == 0x4152U ||
            (u32)(fourcc + 0xB1BD0000) == 0x4152U) {
            isVehicle = 1;
        }
        if (isVehicle != 0) {
            s32 recordIndex = *(s32 *)((char *)vehicle + 0x1EC);
            if (obstacle != 0) obstacle = (char *)obstacle + 0x23C;
            notifySoeventListenersList2(obstacle, recordIndex);
        }
    }
}

#pragma peephole on
/* Return this object's active-flag byte at offset 0x220. */
unsigned char fn_801AD860(void *object) {
    return ((unsigned char *)object)[0x220];
}

/* Default callback stub: reports a zero result (nothing to return). */
long fn_801AD868(void) {
    return 0;
}

/* No-op/default handler: simply clears the two output values. */
void fn_801AD870(void *unused0, void *unused1, void *unused2, long *out0, long *out1) {
    *out1 = 0;
    *out0 = 0;
}

/* Virtual method at vtable slot +0x34 (sDynamicObstacleVtable): default stub that reports a zero result (nothing to return). */
long fn_801AD880(void) {
    return 0;
}

#pragma cplusplus on
struct Dummy_801AD888 {
    virtual void d0() {}
    virtual void d1() {}
    virtual void d2() {}
    virtual void d3() {}
    virtual void d4() {}
};
#pragma cplusplus on
extern "C" void deactivateObstacle(void *obstacle) {
    /* Run the obstacle's virtual deactivation hook (vtable slot 2), then
       clear its active flag at +0x220 via clearObstacleActiveFlag. */
    ((Dummy_801AD888 *)obstacle)->d2();
    ((void (*)(void *))clearObstacleActiveFlag)(obstacle);
}
#pragma cplusplus off

void setObstacleTransformAndActivate(void *obstacle, unsigned int *matrix, float *velocity, float *velocity2) {
    /* Copy the 12-word local matrix into the obstacle at +0x3C, recompute its
     * world transform, store the two velocity vectors at +0x118 and +0x124,
     * then activate the obstacle (active flag + start time). */
    volatile unsigned int *src = (volatile unsigned int *)matrix;
    float *vecA = velocity;
    float *vecB = velocity2;
    unsigned int t11, t10, t9, t8, t7, t6, t5, t4, t3, t2, t1, t0;
    float f0, f1, f2, f3, f4, f5;
    t0 = src[0];
    t1 = src[1];
    t2 = src[2];
    t3 = src[3];
    t4 = src[4];
    t5 = src[5];
    t6 = src[6];
    t7 = src[7];
    t8 = src[8];
    t9 = src[9];
    t10 = src[10];
    t11 = src[11];
    *(unsigned int *)((char *)obstacle + 0x3C) = t0;
    *(unsigned int *)((char *)obstacle + 0x40) = t1;
    *(unsigned int *)((char *)obstacle + 0x44) = t2;
    *(unsigned int *)((char *)obstacle + 0x48) = t3;
    *(unsigned int *)((char *)obstacle + 0x4C) = t4;
    *(unsigned int *)((char *)obstacle + 0x50) = t5;
    *(unsigned int *)((char *)obstacle + 0x54) = t6;
    *(unsigned int *)((char *)obstacle + 0x58) = t7;
    *(unsigned int *)((char *)obstacle + 0x5C) = t8;
    *(unsigned int *)((char *)obstacle + 0x60) = t9;
    *(unsigned int *)((char *)obstacle + 0x64) = t10;
    *(unsigned int *)((char *)obstacle + 0x68) = t11;
    ((void (*)(void *))updateNodeTransform)(obstacle);
    f5 = vecA[0];
    f4 = vecA[1];
    f3 = vecA[2];
    f2 = vecB[0];
    f1 = vecB[1];
    f0 = vecB[2];
    *(float *)((char *)obstacle + 0x118) = f5;
    *(float *)((char *)obstacle + 0x11C) = f4;
    *(float *)((char *)obstacle + 0x120) = f3;
    *(float *)((char *)obstacle + 0x124) = f2;
    *(float *)((char *)obstacle + 0x128) = f1;
    *(float *)((char *)obstacle + 0x12C) = f0;
    activateObstacle(obstacle);
}

#pragma push
#pragma cplusplus on
#pragma scheduling invalid_target
extern "C" void postObstacleHitEvent(void *obstacle, float *hitVelocity, float *contactOffset) {
    /* Notifier callback: scale the hit velocity by the obstacle's +0xD4 force
     * factor divided by one frame time (0.0166834 s), add the obstacle's +0x60
     * world position to the contact offset, and post obstacle event 100 at that
     * point through vtable slot 0x48 (postObstacleEventForVehicle). */
    class ObstacleVtbl {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void postEventForVehicle(float *, float *, int, void *);
    };
    float forceScale;
    float scaledVelocity[3];
    float contactPoint[3];
    forceScale = *(float *)((char *)obstacle + 0xD4) / 0.016683381f;
    scaledVelocity[0] = hitVelocity[0] * forceScale;
    scaledVelocity[1] = hitVelocity[1] * forceScale;
    scaledVelocity[2] = hitVelocity[2] * forceScale;
    contactPoint[0] = *(float *)((char *)obstacle + 0x60) + contactOffset[0];
    contactPoint[1] = *(float *)((char *)obstacle + 0x64) + contactOffset[1];
    contactPoint[2] = *(float *)((char *)obstacle + 0x68) + contactOffset[2];
    ((ObstacleVtbl *)obstacle)->postEventForVehicle(scaledVelocity, contactPoint, 100, 0);
}
#pragma pop
/* With enable, dispatches the default obstacle event table (lbl_80335940) via activateObstacleWithEvent; otherwise clears the obstacle's active flag at +0x220. */ void setObstacleActive(void *object, int enable) {
    /* If enabled, dispatch the default event table (lbl_80335940) to this object/its peers via activateObstacleWithEvent; otherwise clear the active flag at +0x220. */
    int *event;
    if (enable) {
        event = (int *)lbl_80335940;
        ((void (*)(void *, int **))activateObstacleWithEvent)(object, &event);
    } else {
        *((char *)object + 0x220) = 0;
    }
}

/* Return this object's active-flag byte at offset 0x220. */
unsigned char fn_801ADA7C(void *object) {
    return ((unsigned char *)object)[0x220];
}

/* Return the signed 16-bit field at offset 0x6C of this object. */
short fn_801ADA84(void *object) {
    return *(short *)((char *)object + 0x6C);
}

/* Return the address of the embedded field at offset 0x118 of base. */
long fn_801ADA8C(long base) { return base + 0x118; }

/* Return the address of the embedded field at offset 0x60 of base. */
long fn_801ADA94(long base) { return base + 0x60; }

extern float sCurrentGameTime;
typedef void (*Fn801ADA9C)(void *, void *, void *);
extern unsigned char lbl_8055A8A0;
extern unsigned char lbl_8055A8B0;
#pragma cplusplus on
extern "C" void fn_801ADA9C(void *owner) {
    /* Invoke the two-string virtual method v4 (vtable slot 0x18) on the interface object held at +0x240, passing "dyno" and "unknown". */
    Dummy_801ADA9C *iface = *(Dummy_801ADA9C **)((char *)owner + 0x240);
    iface->v4(&lbl_8055A8A0, &lbl_8055A8B0);
}
#pragma cplusplus off
/* Return this object's interface pointer (Dummy_801ADA9C *) at offset 0x240, as an integer. */
long fn_801ADAB8(void *owner) {
    return *(long *)((char *)owner + 0x240);
}

/* Activates the object whose handle is passed in arg1 via activateObstacle; arg0 is the unused interface owner. */
void fn_801ADAC0(void *owner, long obj) {
    activateObstacle((void *)obj);
}
