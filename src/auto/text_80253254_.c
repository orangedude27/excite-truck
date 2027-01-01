// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
typedef double f64;
typedef int M2C_UNK;
#define M2C_FIELD(expr, type, off) (*(type)((unsigned char *)(expr) + (off)))
__declspec(section ".sdata") extern char lbl_8055C178[];
__declspec(section ".sdata") extern char lbl_8055C180[];
__declspec(section ".sdata") extern char lbl_8055C188[];
__declspec(section ".sdata") extern char lbl_8055C198[];
__declspec(section ".sdata") extern char lbl_8055C1A0[];
__declspec(section ".sdata") extern char lbl_8055C1A8[];
__declspec(section ".sdata") extern char lbl_8055C1B0[];
__declspec(section ".sdata") extern char lbl_8055C1B8[];
__declspec(section ".sdata") extern u8 sCurrentUiView;
extern void destroyUiCarObject(void *);
extern s32 fn_80128668(void);
extern char lbl_80344B98[];
extern char lbl_80344BC0[];
extern void setupUICarObject(void *, s32);
extern void buildEulerRotationMatrix(void *, void *);
extern void mat33Mul(void *, void *, void *);
extern float getActiveTimeSeconds(void);

extern void *gCarStreamRecords[];
extern float lbl_80498E18[3];
extern s32 gCarStreamRecordCount;
extern s32 getLoadState(s32);
extern void destroyResourceHandle(s32);
extern int __cntlzw(unsigned int);
extern void Abend_Panic(const char *, ...);
extern void *memmove(void *, const void *, unsigned long);
extern char lbl_803449D4[];

#pragma always_inline on
static inline void removeDeadEntry(void) {
    s32 index;
    for (index = 0; index < gCarStreamRecordCount; index++) {
        if (((unsigned int)__cntlzw((unsigned int)getLoadState(*(s32 *)((u8 *)gCarStreamRecords[index] + 0x20))) >> 5)) {
            void **slot = &gCarStreamRecords[index];
            void *obj = *slot;
            if (obj) {
                destroyResourceHandle(*(s32 *)((u8 *)obj + 0x20));
                ((s32 (*)(void *))fn_80128668)(obj);
            }
            gCarStreamRecordCount--;
            memmove(slot, slot + 1, (gCarStreamRecordCount - index) * 4);
            return;
        }
    }
    Abend_Panic(lbl_803449D4);
}
#pragma always_inline reset

static inline void mtx33_mult_vec(const float *m, const float *v, float *d) {
    if (d == v) {
        float m3 = m[3], y = v[1], m4 = m[4], m5 = m[5];
        float m0 = m[0], x = v[0], m1 = m[1], m2 = m[2];
        float m6 = m[6], z = v[2], m7 = m[7], m8 = m[8];
        float outX = (z * m6) + ((x * m0) + (y * m3));
        float outY = (z * m7) + ((x * m1) + (y * m4));
        float outZ = (z * m8) + ((x * m2) + (y * m5));
        d[0] = outX;
        d[1] = outY;
        d[2] = outZ;
    } else {
        { float m3 = m[3], y = v[1], m0 = m[0], x = v[0], m6 = m[6], z = v[2]; d[0] = (z * m6) + ((x * m0) + (y * m3)); }
        { float m4 = m[4], y = v[1], m1 = m[1], x = v[0], m7 = m[7], z = v[2]; d[1] = (z * m7) + ((x * m1) + (y * m4)); }
        { float m5 = m[5], y = v[1], m2 = m[2], x = v[0], m8 = m[8], z = v[2]; d[2] = (z * m8) + ((x * m2) + (y * m5)); }
    }
}

extern float dotProduct3(float, float, float, float, float, float);
static inline void mtx33_mult(f32 *dst, const f32 *left, const f32 *right) {
    if (dst == right || dst == left) {
        f32 t0 = dotProduct3(left[0], right[0], left[3], right[1], left[6], right[2]);
        f32 t3 = dotProduct3(left[0], right[3], left[3], right[4], left[6], right[5]);
        f32 t6 = dotProduct3(left[0], right[6], left[3], right[7], left[6], right[8]);
        f32 t1 = dotProduct3(left[1], right[0], left[4], right[1], left[7], right[2]);
        f32 t4 = dotProduct3(left[1], right[3], left[4], right[4], left[7], right[5]);
        f32 t7 = dotProduct3(left[1], right[6], left[4], right[7], left[7], right[8]);
        f32 t2 = dotProduct3(left[2], right[0], left[5], right[1], left[8], right[2]);
        f32 t5 = dotProduct3(left[2], right[3], left[5], right[4], left[8], right[5]);
        f32 t8 = dotProduct3(left[2], right[6], left[5], right[7], left[8], right[8]);
        dst[0] = t0;
        dst[3] = t3;
        dst[6] = t6;
        dst[1] = t1;
        dst[4] = t4;
        dst[7] = t7;
        dst[2] = t2;
        dst[5] = t5;
        dst[8] = t8;
    } else {
        dst[0] = dotProduct3(left[0], right[0], left[3], right[1], left[6], right[2]);
        dst[3] = dotProduct3(left[0], right[3], left[3], right[4], left[6], right[5]);
        dst[6] = dotProduct3(left[0], right[6], left[3], right[7], left[6], right[8]);
        dst[1] = dotProduct3(left[1], right[0], left[4], right[1], left[7], right[2]);
        dst[4] = dotProduct3(left[1], right[3], left[4], right[4], left[7], right[5]);
        dst[7] = dotProduct3(left[1], right[6], left[4], right[7], left[7], right[8]);
        dst[2] = dotProduct3(left[2], right[0], left[5], right[1], left[8], right[2]);
        dst[5] = dotProduct3(left[2], right[3], left[5], right[4], left[8], right[5]);
        dst[8] = dotProduct3(left[2], right[6], left[5], right[7], left[8], right[8]);
    }
}

#define AO(T, o) (*(T *)((char *)arg0 + (o)))
/* No-op element-constructor callback for fn_8002F53C: initUiCameraTable passes it
 * when constructing the two 0x78-byte objects of the array at gUiCameraTable,
 * which need no per-element initialization. */
/* No-op element constructor passed by fn_8002F53C when building the gUiCameraTable array. */ void uiCameraEntryCtor(void) {}

#pragma scheduling on
void fn_80253258(void)
{
  extern void PSVECNormalize(float *, float *);
  extern void DrawList_setGlobalDirection(float *);
  float v2[3];
  float v1[3];
  v1[0] = 0.0f;
  v1[1] = 250.0f;
  v1[2] = -150.0f;
  v2[0] = (-1.0f) * ((0, v1[0]));
  v2[1] = v1[1] * ((0, -1.0f));
  v2[2] = v1[2] * ((0, -1.0f));
  PSVECNormalize(v2, v2);
  DrawList_setGlobalDirection(v2);
}
#pragma scheduling 603
/* Reset a UI car object to its initial state: clear its flag and handles, zero its scratch area, and reinitialize its (1,0,0,0) quaternion slots. */ void resetUiCarObject(void *object) {
    struct Struct_802532BC_Offset28 {
        char pad[0x28];
        int val;
    };
    extern void *memset(void *, int, unsigned long);

    *(unsigned char *)((char *)object + 0x0) = 0;
    *(int *)((char *)object + 0x14) = -1;
    *(int *)((char *)object + 0x10) = -1;
    *(int *)((char *)object + 0x1C) = 0;
    *(int *)((char *)object + 0x18) = 0;
    *(unsigned char *)((char *)object + 0x400) = 0;
    memset((char *)object + 0x28, 0, 0x3D8);

    ((struct Struct_802532BC_Offset28 *)object)->val = -1;

    *(float *)((char *)object + 0x598) = 1.0f;
    *(float *)((char *)object + 0x59C) = 0.0f;
    *(float *)((char *)object + 0x5A0) = 0.0f;
    *(float *)((char *)object + 0x5A4) = 0.0f;

    *(float *)((char *)object + 0x5A8) = 1.0f;
    *(float *)((char *)object + 0x5AC) = 0.0f;
    *(float *)((char *)object + 0x5B0) = 0.0f;
    *(float *)((char *)object + 0x5B4) = 0.0f;

    *(float *)((char *)object + 0x5B8) = 1.0f;
    *(float *)((char *)object + 0x5BC) = 0.0f;
    *(float *)((char *)object + 0x5C0) = 0.0f;
    *(float *)((char *)object + 0x5C4) = 0.0f;

    *(float *)((char *)object + 0x5D8) = 1.0f;
    *(float *)((char *)object + 0x5DC) = 0.0f;
    *(float *)((char *)object + 0x5E0) = 0.0f;
    *(float *)((char *)object + 0x5E4) = 0.0f;

    *(float *)((char *)object + 0x5E8) = 1.0f;
    *(float *)((char *)object + 0x5EC) = 0.0f;
    *(float *)((char *)object + 0x5F0) = 0.0f;
    *(float *)((char *)object + 0x5F4) = 0.0f;

    *(float *)((char *)object + 0x5F8) = 1.0f;
    *(float *)((char *)object + 0x5FC) = 0.0f;
    *(float *)((char *)object + 0x600) = 0.0f;
    *(float *)((char *)object + 0x604) = 0.0f;

    *(float *)((char *)object + 0x608) = 1.0f;
    *(float *)((char *)object + 0x60C) = 0.0f;
    *(float *)((char *)object + 0x610) = 0.0f;
    *(float *)((char *)object + 0x614) = 0.0f;

    *(float *)((char *)object + 0x618) = 1.0f;
    *(float *)((char *)object + 0x61C) = 0.0f;
    *(float *)((char *)object + 0x620) = 0.0f;
    *(float *)((char *)object + 0x624) = 0.0f;

    *(float *)((char *)object + 0x628) = 1.0f;
    *(float *)((char *)object + 0x62C) = 0.0f;
    *(float *)((char *)object + 0x630) = 0.0f;
    *(float *)((char *)object + 0x634) = 0.0f;

    *(float *)((char *)object + 0x638) = 1.0f;
    *(float *)((char *)object + 0x63C) = 0.0f;
    *(float *)((char *)object + 0x640) = 0.0f;
    *(float *)((char *)object + 0x644) = 0.0f;

    *(float *)((char *)object + 0x648) = 1.0f;
    *(float *)((char *)object + 0x64C) = 0.0f;
    *(float *)((char *)object + 0x650) = 0.0f;
    *(float *)((char *)object + 0x654) = 0.0f;

    *(float *)((char *)object + 0x658) = 1.0f;
    *(float *)((char *)object + 0x65C) = 0.0f;
    *(float *)((char *)object + 0x660) = 0.0f;
    *(float *)((char *)object + 0x664) = 0.0f;

    *(float *)((char *)object + 0x668) = 1.0f;
    *(float *)((char *)object + 0x66C) = 0.0f;
    *(float *)((char *)object + 0x670) = 0.0f;
    *(float *)((char *)object + 0x674) = 0.0f;

    *(float *)((char *)object + 0x678) = 1.0f;
    *(float *)((char *)object + 0x67C) = 0.0f;
    *(float *)((char *)object + 0x680) = 0.0f;
    *(float *)((char *)object + 0x684) = 0.0f;

    *(float *)((char *)object + 0x688) = 1.0f;
    *(float *)((char *)object + 0x68C) = 0.0f;
    *(float *)((char *)object + 0x690) = 0.0f;
    *(float *)((char *)object + 0x694) = 0.0f;

    *(float *)((char *)object + 0x420) = 0.0f;
    *(float *)((char *)object + 0x424) = 0.0f;
    *(float *)((char *)object + 0x428) = 0.0f;

    memset((char *)object + 0x45C, 0, 0x138);

    *(float *)((char *)object + 0x594) = 0.0f;
}
#pragma scheduling invalid_target
/* Initializes a wheel buffer object: sets up base state, captures a timing value, and creates front/rear wheel buffers. */
/* Initialize the car wheel-buffer object: set base state, capture the active time, and allocate its front/rear wheel-buffer blocks. */ void *initCarWheelBufferObject(void *obj) {
    extern void resetUiCarObject(void *);
    extern float getActiveTimeSeconds(void);
    extern int getWheelObjectSize(void);
    extern int taggedMemAlloc(char *, int);
    extern char gStringPool[], lbl_803447CC[];
    resetUiCarObject(obj);
    *(float *)((u8 *)obj + 4) = getActiveTimeSeconds();
    *(s32 *)((u8 *)obj + 0xC) = 0;
    *(s32 *)((u8 *)obj + 8) = 0;
    *(s32 *)((u8 *)obj + 0x20) = taggedMemAlloc(gStringPool, getWheelObjectSize());
    *(s32 *)((u8 *)obj + 0x24) = taggedMemAlloc(lbl_803447CC, getWheelObjectSize());
    return obj;
}

/* Destructor for JASDrumSet::TPerc: free the front/rear wheel buffers and, when deleteFlag > 0, the object itself. */ void *__dt__Q210JASDrumSet5TPercFv_802534B0(void *this_, s32 deleteFlag) {
    extern void freeRingAllocBlock(s32);
    if (this_ != 0) {
        freeRingAllocBlock(*(s32 *)((u8 *)this_ + 0x20));
        freeRingAllocBlock(*(s32 *)((u8 *)this_ + 0x24));
        if (deleteFlag > 0) ((s32 (*)(void *))fn_80128668)(this_);
    }
    return this_;
}

#pragma cplusplus on
extern "C" void boundedSprintf(void *, int, const char *, ...);
extern "C" int mrModelCreateFromPath(void *, int, int);
extern "C" void *getValueFile(void *);
extern "C" int initWheelInstanceIfPresent(int, int);
extern "C" float GetWheelTireRadius(int);
extern "C" void releaseValueFile(void *, float, float, float);
extern "C" void loadCarPhysics(void *, void *);
extern "C" void fn_80253890(void *, void *);
extern "C" char gStringPool[];
extern "C" {
__declspec(section ".sdata") extern char lbl_8055C128[];
__declspec(section ".sdata") extern char lbl_8055C130[];
__declspec(section ".sdata") extern char lbl_8055C138[];
}
extern "C" float lbl_80563A10, lbl_80563A14, lbl_80563A18;
#pragma push
#pragma processor 750
#pragma scheduling 603
extern "C" void fn_80253510(void *arg0, unsigned char *arg1) {
    struct Stack {
        float sp8;
        float spC;
        float sp10;
        long pad14;
        unsigned char sp18[0x20];
        unsigned char sp38[0x100];
    } stack;
    struct Dummy {
		virtual Dummy *lookup(const char *);
        virtual void v3();
		virtual void v4();
        virtual int load(const char *);
    };
    register unsigned char temp_r3;
    register unsigned char *var_r4;
    register int var_r5;
    register unsigned char *var_r6;
    register char *labels;
    register char *format;
    register void *manager;
    register void *resource;
    register void *var_r30;
    register int var_r28;
    register int var_r0;
    register int var_r0_2;
    register int var_r3;
    register void *var_r4_2;
    register void *var_r5_2;
    register int var_r6_2;
    register int var_ctr;
    float temp_f1;
    float temp_f1_2;
    register float temp_f2;
    register float var_f2;
    register float temp_f3;
    float half;
    register float var_f4;
    register float temp_f29;
    register float temp_f30;
    register float temp_f31;
    float var_f0;
    float var_f0_2;
    float var_f1;
    register float sp8;
    register float spC;

    labels = gStringPool;
    format = lbl_8055C128;
    boundedSprintf(stack.sp38, 0x100, format, arg1);
    var_r4 = arg1;
    var_r6 = (unsigned char *)arg0 + 0x400;
    var_r5 = 0x20;
    goto copy_body;
copy_limit:
    var_r5 -= 1;
    if (var_r5 > 0) goto copy_body;
    var_r6[-1] = 0;
    goto copy_done;
copy_body:
    temp_r3 = *var_r4;
    var_r4 += 1;
    *var_r6 = temp_r3;
    var_r6 += 1;
    if ((signed char)temp_r3 != 0) goto copy_limit;
copy_done:
    boundedSprintf(stack.sp18, 0x20, labels + 0x18, stack.sp38);
    *(int *)((unsigned char *)arg0 + 0x10) = mrModelCreateFromPath(stack.sp18, 0, (int)stack.sp38);
    boundedSprintf(stack.sp18, 0x20, labels + 0x24, stack.sp38);
    *(int *)((unsigned char *)arg0 + 0x14) = mrModelCreateFromPath(stack.sp18, 0, (int)stack.sp38);
    boundedSprintf(stack.sp18, 0x20, labels + 0x34, stack.sp38);
    manager = getValueFile(stack.sp18);
    resource = ((Dummy *)manager)->lookup(lbl_8055C130);
    *(int *)((unsigned char *)arg0 + 0x18) =
        initWheelInstanceIfPresent(((Dummy *)resource)->load(labels + 0x44),
                    *(int *)((unsigned char *)arg0 + 0x20));
    resource = ((Dummy *)manager)->lookup(lbl_8055C138);
    *(int *)((unsigned char *)arg0 + 0x1C) =
        initWheelInstanceIfPresent(((Dummy *)resource)->load(labels + 0x44),
                    *(int *)((unsigned char *)arg0 + 0x24));
    loadCarPhysics((unsigned char *)arg0 + 0x45C, arg1);

    var_r30 = arg0;
    var_r28 = 0;
    do {
        var_r0 = 0;
        if (var_r28 == 0) goto first_true;
        if (var_r28 != 1) goto first_done;
      first_true:
        var_r0 = 1;
      first_done:
        if (var_r0 != 0) var_f1 = GetWheelTireRadius(*(int *)((unsigned char *)arg0 + 0x18));
        else var_f1 = GetWheelTireRadius(*(int *)((unsigned char *)arg0 + 0x1C));
        var_r28 += 1;
        *(float *)((unsigned char *)var_r30 + 0x4F4) = var_f1;
        var_r30 = (unsigned char *)var_r30 + 0x24;
    } while (var_r28 < 4);

    temp_f3 = *(float *)((unsigned char *)arg0 + 0x588);
    temp_f2 = *(float *)((unsigned char *)arg0 + 0x58C);
    temp_f1 = *(float *)((unsigned char *)arg0 + 0x590);
    *(float *)((unsigned char *)arg0 + 0x420) = temp_f3;
    temp_f29 = *(float *)((unsigned char *)arg0 + 0x474);
    *(float *)((unsigned char *)arg0 + 0x424) = temp_f2;
    temp_f30 = *(float *)((unsigned char *)arg0 + 0x46C);
    *(float *)((unsigned char *)arg0 + 0x428) = temp_f1;
    temp_f31 = *(float *)((unsigned char *)arg0 + 0x470);
    *(float *)((unsigned char *)arg0 + 0x594) = *(float *)((unsigned char *)arg0 + 0x548);
    releaseValueFile(manager, temp_f1, temp_f2, temp_f3);
    half = lbl_80563A18;

    var_r4_2 = arg0;
    var_r5_2 = arg0;
    for (var_r6_2 = 0; var_r6_2 < 4; var_r5_2 = (unsigned char *)var_r5_2 + 0xC) {
        var_r3 = 1;
        if (var_r6_2 == 0) goto axis_true;
        if (var_r6_2 != 2) var_r3 = 0;
      axis_true:
        var_r0_2 = 0;
        if (var_r6_2 == 0) goto side_true;
        if (var_r6_2 != 1) goto side_done;
      side_true:
        var_r0_2 = 1;
      side_done:
        if (var_r0_2 != 0) var_f4 = temp_f30;
        else var_f4 = temp_f31;
        if (var_r3 != 0) var_f0 = lbl_80563A10;
        else var_f0 = lbl_80563A14;
        var_f2 = half * var_f0;
        var_f2 *= var_f4;
        stack.spC = *(float *)((unsigned char *)var_r4_2 + 0x4F4) -
                    *(float *)((unsigned char *)var_r4_2 + 0x4DC);
        stack.sp8 = var_f2;
        if (var_r0_2) var_f0_2 = lbl_80563A14;
        else var_f0_2 = lbl_80563A10;
        sp8 = half * (float)var_f0_2;
        var_f2 = stack.sp8;
        var_f0 = stack.spC;
        var_r4_2 = (unsigned char *)var_r4_2 + 0x24;
        *(float *)((unsigned char *)var_r5_2 + 0x42C) = var_f2;
        temp_f1_2 = temp_f29 * sp8;
        *(float *)((unsigned char *)var_r5_2 + 0x430) = var_f0;
        *(float *)((unsigned char *)var_r5_2 + 0x434) = temp_f1_2;
        var_r6_2 += 1;
        stack.sp10 = temp_f1_2;
    }
    fn_80253890(arg0, stack.sp38);
    *(signed char *)arg0 = 1;
}
#pragma pop
extern "C" void MRModel_ReleaseModel(s32);
extern "C" void destroyWheelInstanceKeepAllocated(s32);
extern "C" void releaseUiCarObjectHandles(void *);
extern "C" void resetUiCarObject(void *);
#pragma dont_inline on
/* If active, clear the object and release its resources/handles, then run teardown helpers. */
/* Deactivate a UI car object and release its models, wheel instances and resources, then reset it. */ extern "C" void destroyUiCarObject(void *object) {
    if (*(u8 *)object != 0) {
        *(u8 *)object = 0;
        MRModel_ReleaseModel(*(s32 *)((u8 *)object + 0x10));
        MRModel_ReleaseModel(*(s32 *)((u8 *)object + 0x14));
        destroyWheelInstanceKeepAllocated(*(s32 *)((u8 *)object + 0x18));
        destroyWheelInstanceKeepAllocated(*(s32 *)((u8 *)object + 0x1C));
        releaseUiCarObjectHandles(object);
        resetUiCarObject(object);
    }
}
#pragma dont_inline reset

extern "C" void *getQuietValueFile(void *);
extern "C" int parseHexString(void);
extern "C" int loadCarMesh(char *);
extern "C" int sprintf(char *, const char *, ...);
extern "C" void *memset(void *, int, unsigned long);
extern "C" void Abend_Panic(const char *, ...);
__declspec(section ".sdata") extern char lbl_8055C150[], lbl_8055C158[], lbl_8055C160[], lbl_8055C168[], lbl_8055C16C[];
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void fn_80253890(void *arg0, void *arg1) {
    struct Keys { int v[4]; };
    extern float lbl_80563A04;
    extern struct Keys lbl_802FA5A8;
    struct Vec3 { float x, y, z; };
    struct Obj { char pad[0x3C]; Vec3 points[80]; };
    struct Res {
        virtual Res *get(const char *);
        virtual int has(const char *);
        virtual int exists(const char *);
        virtual const char *getString(const char *);
        virtual void v18();
        virtual int getInt(const char *);
        virtual void setKey(int, int);
        virtual void v24();
        virtual void v28();
        virtual void v2C();
        virtual void v30();
        virtual void v34();
        virtual Vec3 getVec(const char *, const Vec3 &);
    };
    char cfgPath[0x100];
    Res *manager;
    const char *labels;
    Res *res;
    labels = gStringPool;
    if (*(int *)((char *)arg0 + 0x28) != -1) return;
    boundedSprintf(cfgPath, 0x100, labels + 0x50, arg1);
    manager = (Res *)getQuietValueFile(cfgPath);
    if (manager == 0) {
        *(int *)((char *)arg0 + 0x28) = -1;
        *(int *)((char *)arg0 + 0x34) = 0;
        *(int *)((char *)arg0 + 0x3FC) = 0;
        return;
    }
    {
    char path[0x100] = {0};
    char buf[0x100];
    if (manager->exists(lbl_8055C150)) {
        res = manager->get(lbl_8055C150);
        sprintf(path, lbl_8055C158, arg1, res->getString(labels + 0x60));
        boundedSprintf(buf, 0x100, lbl_8055C158, arg1, res->getString(labels + 0x6C));
        *(int *)((char *)arg0 + 0x28) = mrModelCreateFromPath(buf, 0, (int)arg1);
        *(int *)((char *)arg0 + 0x2C) = res->getInt(labels + 0x78);
        *(int *)((char *)arg0 + 0x30) = res->getInt(labels + 0x84);
        *(int *)((char *)arg0 + 0x34) = res->getInt(labels + 0x90);
        if (res->has(labels + 0x9C)) {
            res->getString(labels + 0x9C);
            *(int *)((char *)arg0 + 0x38) = parseHexString();
        } else {
            *(int *)((char *)arg0 + 0x38) = -1;
        }
    } else {
        Abend_Panic(labels + 0xA8, cfgPath);
    }
    if (manager->exists(lbl_8055C160)) {
        Vec3 def;
        char name[0x20];
        int i;
        float zero = lbl_80563A04;
        def.x = zero;
        def.y = zero;
        def.z = zero;
        res = manager->get(lbl_8055C160);
        for (i = 0; i < *(int *)((char *)arg0 + 0x34); i++) {
            boundedSprintf(name, 0x20, lbl_8055C168, i);
            ((Obj *)arg0)->points[i] = res->getVec(name, Vec3(def));
        }
    } else {
        memset((char *)arg0 + 0x3C, 0x3C0, 0);
    }
    {
        Keys keys = lbl_802FA5A8;
        if (manager->exists(lbl_8055C16C)) {
            Res *keyRes = manager->get(lbl_8055C16C);
            int i;
            for (i = 0; i < 4; i++)
                keyRes->setKey(keys.v[i], -1);
        }
    }
    ((void (*)(void *))releaseValueFile)(manager);
    if (path[0] != 0) *(int *)((char *)arg0 + 0x3FC) = loadCarMesh(path);
    else *(int *)((char *)arg0 + 0x3FC) = 0;
    }
}
#pragma pop
#pragma cplusplus off

/* Release handles/resources owned by this object (audio/model handle at +0x28, resource at +0x3FC). */
/* Release the UI car object's model instance (+0x28) and mesh resource (+0x3FC) handles, clearing both. */ void releaseUiCarObjectHandles(void *object) {
    s32 modelHandle = *(s32 *)((u8 *)object + 0x28);

    if (modelHandle != -1) {
        MRModel_ReleaseModel(modelHandle);
        *(s32 *)((u8 *)object + 0x28) = -1;
    }
    if (*(s32 *)((u8 *)object + 0x3FC) != 0) {
        releaseCarMeshResource(*(s32 *)((u8 *)object + 0x3FC));
        *(s32 *)((u8 *)object + 0x3FC) = 0;
    }
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_80253CA4(void *arg0, void *arg1, float *arg2, void *arg3)
{
  extern float lbl_80563A04;
  extern float lbl_80563A10;
  extern float lbl_80563A14;
  extern float lbl_80563A1C;
  struct Mtx33 {
    float m[9];
  };
  struct Vec3 {
    float x, y, z;
  };
  struct Transform {
    struct Mtx33 rot;
    struct Vec3 pos;
  };
  struct CarObj {
    u8 pad0[0x420];
    struct Vec3 bodyOffset;
    struct Vec3 wheelOffsets[4];
    u8 pad1[0x598 - 0x45C];
    struct Transform bodyTransform;
    float wheelScalars[4];
    struct Transform wheelTransforms[4];
  };
  struct Transform buf;
  float rot1[9];
  float rot2[9];
  float pin2[3];
  float pin1[3];
  float t1[3];
  float res[3];
  int r30;
  struct CarObj *obj = (struct CarObj *)arg0;
  float *p3 = (float *)arg3;
  float pi;
  float zero;
  int i;

  {
    int *srcp = (int *)arg1;
    int *dstp = (int *)&obj->bodyTransform;
    int v0 = srcp[0], v1 = srcp[1], v2 = srcp[2], v3 = srcp[3];
    int v4 = srcp[4], v5 = srcp[5], v6 = srcp[6], v7 = srcp[7];
    int v8 = srcp[8], v9 = srcp[9], v10 = srcp[10], v11 = srcp[11];
    dstp[0] = v0; dstp[1] = v1; dstp[2] = v2; dstp[3] = v3;
    dstp[4] = v4; dstp[5] = v5; dstp[6] = v6; dstp[7] = v7;
    dstp[8] = v8; dstp[9] = v9; dstp[10] = v10; dstp[11] = v11;
  }
  mtx33_mult_vec(obj->bodyTransform.rot.m, &obj->bodyOffset.x, t1);
  zero = 0.0f;
  pi = 3.1415927f;
  obj->bodyTransform.pos.x += t1[0];
  obj->bodyTransform.pos.y += t1[1];
  obj->bodyTransform.pos.z += t1[2];

  for (i = 0; i < 4; i++) {
    obj->wheelScalars[i] = arg2[i];
    r30 = (i == 0 || i == 2);
    {
      int *srcp = (int *)arg1;
      int *bd = (int *)&buf;
      int v0 = srcp[0], v1 = srcp[1], v2 = srcp[2], v3 = srcp[3];
      int v4 = srcp[4], v5 = srcp[5], v6 = srcp[6], v7 = srcp[7];
      int v8 = srcp[8], v9 = srcp[9], v10 = srcp[10], v11 = srcp[11];
      bd[0] = v0; bd[1] = v1; bd[2] = v2; bd[3] = v3;
      bd[4] = v4; bd[5] = v5; bd[6] = v6; bd[7] = v7;
      bd[8] = v8; bd[9] = v9; bd[10] = v10; bd[11] = v11;
    }
    mtx33_mult_vec(buf.rot.m, &obj->wheelOffsets[i].x, res);
    {
      f32 tx = buf.pos.x + res[0];
      f32 ty = buf.pos.y + res[1];
      f32 tz = buf.pos.z + res[2];
      f32 s = arg2[i];
      buf.pos.x = tx + (buf.rot.m[3] * s);
      buf.pos.y = ty + (buf.rot.m[4] * s);
      buf.pos.z = tz + (buf.rot.m[5] * s);
    }
    if (!r30) {
      pin2[0] = zero;
      pin2[1] = pi;
      pin2[2] = zero;
      buildEulerRotationMatrix(rot1, pin2);
      mat33Mul(&buf, rot1, &buf);
    }
    pin1[0] = p3[i] * (r30 ? lbl_80563A14 : lbl_80563A10);
    pin1[1] = zero;
    pin1[2] = zero;
    buildEulerRotationMatrix(rot2, pin1);
    mat33Mul(&buf, rot2, &buf);
    obj->wheelTransforms[i].rot = buf.rot;
    obj->wheelTransforms[i].pos = buf.pos;
  }
}
#pragma pop
#pragma opt_lifetimes off
void UpdateMenuPreviewDrawState(void *arg0) {
    extern float getActiveTimeSeconds(void);
    extern s32 lerpPackedColor(s32, s32, float);
    extern void initDefaultModelDrawFlags(s32 *);
    extern void submitSelectedWheelModel(s32, void *);
    extern void MRModel_SubmitInstanceAt(s32, void *, s32, s32);
    extern s32 newPartKeyThunk(s32, void *, s32, s32, s32 *, s32);
    extern void *memset(void *, int, unsigned long);
    extern void fn_802543FC(void *);
    extern float lbl_80563A04, lbl_80563A10, lbl_80563A14, lbl_80563A20, lbl_80563A24, lbl_80563A28;
    unsigned char sp10[0x3C0];
    s32 spC;
    s32 sp8;
    float clampedT;
    float currentTime;
    float scaledT;
    float easedT;
    s32 previewHandle;
    s32 slotIndex;
    s32 drawFlags;
    s32 useFirstPreview;

    /* Update menu preview interpolation, submit preview draw data, and refresh preview slots. */
    memset(sp10, 0, 0x3C0);
    currentTime = getActiveTimeSeconds();
    clampedT = lbl_80563A14;
    currentTime = ((currentTime - *(float *)((u8 *)arg0 + 4)) - lbl_80563A04) / lbl_80563A20;
    clampedT = clampedT < currentTime ? clampedT : currentTime;
    clampedT = clampedT > lbl_80563A04 ? clampedT : lbl_80563A04;
    scaledT = lbl_80563A04 + (clampedT * lbl_80563A14);
    if (scaledT < lbl_80563A10) {
        easedT = lbl_80563A10;
    } else if (scaledT > lbl_80563A14) {
        easedT = lbl_80563A14;
    } else if (scaledT > lbl_80563A04) {
        easedT = lbl_80563A24 * scaledT;
        currentTime = lbl_80563A28 * scaledT;
        easedT = easedT * scaledT;
        currentTime = currentTime * scaledT;
        easedT = scaledT * easedT;
        easedT = easedT + currentTime;
    } else {
        easedT = lbl_80563A24 * scaledT;
        currentTime = lbl_80563A28 * scaledT;
        easedT = easedT * scaledT;
        currentTime = currentTime * scaledT;
        easedT = scaledT * easedT;
        easedT = easedT - currentTime;
    }
    spC = lerpPackedColor(*(s32 *)((u8 *)arg0 + 0xC), *(s32 *)((u8 *)arg0 + 8), easedT);
    previewHandle = newPartKeyThunk(1, sp10, 0x50, 1, &spC, 1);
    initDefaultModelDrawFlags(&sp8);
    drawFlags = sp8 | 0x10000000;
    sp8 = drawFlags;
    MRModel_SubmitInstanceAt(*(s32 *)((u8 *)arg0 + 0x10), (u8 *)arg0 + 0x598, previewHandle, drawFlags);
    previewHandle = (s32)((u8 *)arg0 + 0x5D8);
    slotIndex = 0;
    do {
        useFirstPreview = slotIndex == 0 || slotIndex == 1;
        if (useFirstPreview) {
            submitSelectedWheelModel(*(s32 *)((u8 *)arg0 + 0x18), (void *)previewHandle);
        } else {
            submitSelectedWheelModel(*(s32 *)((u8 *)arg0 + 0x1C), (void *)previewHandle);
        }
        slotIndex++;
        previewHandle += 0x30;
    } while (slotIndex < 4);
    fn_802543FC(arg0);
}
#pragma opt_lifetimes reset
extern void mrModelDrawIfVisible(s32, void *, s32, float);
#define kTransformParam lbl_80563A2C
#pragma scheduling invalid_target
/* Applies a transform to the vehicle's shared buffer, then binds one of two model
   handles to each of four 0x30-byte part slots (first two use +0x18, last two +0x1C). */
/* Draw the car-preview vehicle: submit the body model at +0x14, then bind the first-preview model (+0x18) to part slots 0-1 and the second (+0x1C) to slots 2-3 of the four 0x30-byte slots at +0x5D8, each via drawPartModelIfVisible. */ void drawCarPreviewVehicle(void *vehicle) {
    extern const float kTransformParam;
    u8 *partSlot;
    s32 index;
    s32 useFirstModel;
    mrModelDrawIfVisible(*(s32 *)((u8 *)vehicle + 0x14), (u8 *)vehicle + 0x598, -1, kTransformParam);
    partSlot = (u8 *)vehicle + 0x5D8;
    index = 0;
    do {
        useFirstModel = 0;
        if (index == 0) goto set_result;
        if (index != 1) goto result_done;
      set_result:
        useFirstModel = 1;
      result_done:
        if (useFirstModel != 0)
            drawPartModelIfVisible(*(s32 *)((u8 *)vehicle + 0x18), partSlot, kTransformParam);
        else
            drawPartModelIfVisible(*(s32 *)((u8 *)vehicle + 0x1C), partSlot, kTransformParam);
        index++;
        partSlot += 0x30;
    } while (index < 4);
}
#pragma scheduling on
void fn_802543FC(void *arg0)
{
  extern void *DrawList_getCurrentMatrix(void);
  extern s32 queueVec3Thunk(s32, void *, s32);
  extern void MRModel_SubmitInstanceAt(s32, void *, s32, s32);
  struct Vec3 {
    float x;
    float y;
    float z;
  };
  u8 *base = (u8 *) arg0;
  u8 *vertices = base + 0x598;
  struct Vec3 v;
  void *p;
  s32 index;
  struct Vec3 *point;
  float difference;
  u8 *temp;
  if ((*((s32 *) (base + 0x28))) != (-1))
  {
    v = *(struct Vec3 *) DrawList_getCurrentMatrix();
    temp = base + 0x3C;
    point = (struct Vec3 *) (temp + ((*((s32 *) (base + 0x2C))) * 12));
    point->x = v.x;
    point->y = v.y;
    point->z = v.z;
    point = (struct Vec3 *) (base + ((*((s32 *) (base + 0x30))) * 12) + 0x3C);
    point->x = -1.0f * v.x;
    point->y = -1.0f * v.y;
    point->z = -1.0f * v.z;
    p = *((void **) (base + 0x3FC));
    if (p != 0)
    {
      float zero = 0.0f;
      index = *((s32 *) (((u8 *) p) + 0xCC));
      difference = *((float *) (base + 0x5C8)) - *((float *) (base + 0x424));
      point = (struct Vec3 *) (base + (index * 12) + 0x3C);
      point->x = zero;
      point->y = difference;
      point->z = zero;
      index = *((s32 *) (((u8 *) p) + 0xD0));
      difference = *((float *) (base + 0x5CC)) - *((float *) (base + 0x424));
      point = (struct Vec3 *) (base + (index * 12) + 0x3C);
      point->x = zero;
      point->y = difference;
      point->z = zero;
      index = *((s32 *) (((u8 *) p) + 0xD4));
      difference = *((float *) (base + 0x5D0)) - *((float *) (base + 0x424));
      point = (struct Vec3 *) (base + (index * 12) + 0x3C);
      point->x = zero;
      point->y = difference;
      point->z = zero;
      index = *((s32 *) (((u8 *) p) + 0xD8));
      difference = *((float *) (base + 0x5D4)) - *((float *) (base + 0x424));
      point = (struct Vec3 *) (base + (index * 12) + 0x3C);
      point->x = zero;
      point->y = difference;
      point->z = zero;
    }
    index = queueVec3Thunk(1, base + 0x48, *((s32 *) (base + 0x34)));
    MRModel_SubmitInstanceAt(*((s32 *) (base + 0x28)), vertices, index, *((s32 *) (base + 0x38)));
  }
}
#pragma scheduling on

/* Copies a 3-word value (e.g. a position) stored at offset 0x24 of the named MRJT archive entry (lbl_8055C178/180/188 "front_r"/"front_l"/"rear_c"). */
void getMRJTItemPosition(void *outValue, s32 archiveCtx, const char *entryName) {
    /* Copy the 3-float position stored at +0x24 of the named MRJT archive item's
     * value (e.g. "front_r", "front_l", "rear_c") into outValue. */
    struct Vec3 {
        float x;
        float y;
        float z;
    };
    void *entry = 0;
    struct Vec3 *position;
    findMRJTItemValue(archiveCtx, entryName, &entry);
    position = (struct Vec3 *)((u8 *)entry + 0x24);
    *(struct Vec3 *)outValue = *position;
}

#pragma dont_inline on
struct View545C4 {
    float v0, v4, v8, vC, v10, v14, v18, v1C, v20, v24, v28, v2C;
    u8 flag30;
    char pad31[0xF];
    float v40, v44, v48, v4C;
};
struct Info545C4 {
    u8 flag0;
    char pad1[0x17];
    s32 id18;
    char pad1C[0x420];
    float f43C, f440;
    char pad444[0x148];
    float f58C;
};
void buildUiViewFromVehicle(void *arg0, s32 arg1, s32 arg2)
{
    f32 __repair_pin_0 = 0.2032f;
  extern void *memset(void *, int, unsigned long);
  extern void PSVECCrossProduct(float *, float *, float *);
  extern float GetWheelTireRadius(s32);
  extern void PSVECNormalize(float *, float *);
  extern float lbl_80563A04;
  extern float lbl_80563A14;
  extern float lbl_80563A18;
  extern float lbl_80498E18[3];
  extern char lbl_8055C178[];
  extern char lbl_8055C180[];
  extern char lbl_8055C188[];
  extern float lbl_80563A30;
  extern float lbl_80563A34;
  extern float lbl_80563A38;
  extern float lbl_80563A3C;
  extern void getMRJTItemPosition(void *, s32, const char *);
  struct Stack
  {
    float sp8[3];
    float sp14[3];
    float sp20[3];
    float sp2c[3];
  } stack;
  struct View545C4 *v = (struct View545C4 *) arg0;
  struct Info545C4 *inf = (struct Info545C4 *) arg2;
  memset((struct View545C4 *) arg0, 0, 0x78);
  ((struct View545C4 *) arg0)->flag30 = 1;
  if (inf->flag0 != 0)
  {
    int i;
    for (i = 0; i < 4; i++)
    {
      (&v->v40)[i] = inf->f58C;
      if (arg1 != (-1))
      {
        (&v->v40)[i] -= (__repair_pin_0 = 0.2032f);
      }
    }
  }
  if (arg1 != (-1))
  {
    float temp;
    float temp2;
    getMRJTItemPosition(stack.sp2c, arg1, lbl_8055C178);
    getMRJTItemPosition(stack.sp20, arg1, lbl_8055C180);
    getMRJTItemPosition(stack.sp14, arg1, lbl_8055C188);
    {
      float m2 = stack.sp20[2] + (0.5f * (stack.sp2c[2] - stack.sp20[2]));
      float m1 = stack.sp20[1] + (0.5f * (stack.sp2c[1] - stack.sp20[1]));
      float m0 = stack.sp20[0] + (0.5f * (stack.sp2c[0] - stack.sp20[0]));
      v->v18 = m0 - stack.sp14[0];
      stack.sp8[1] = m1;
      stack.sp8[0] = m0;
      v->v1C = m1 - stack.sp14[1];
      stack.sp8[2] = m2;
      v->v20 = m2 - stack.sp14[2];
    }
    v->v0 = stack.sp2c[0] - stack.sp20[0];
    v->v4 = stack.sp2c[1] - stack.sp20[1];
    v->v8 = stack.sp2c[2] - stack.sp20[2];
    PSVECCrossProduct(&v->v18, &v->v0, &v->vC);
    PSVECCrossProduct(&v->vC, &v->v18, &v->v0);
    PSVECNormalize(&v->v0, &v->v0);
    PSVECNormalize(&v->vC, &v->vC);
    PSVECNormalize(&v->v18, &v->v18);
    lbl_80498E18[0] = stack.sp8[0] + (v->v18 * lbl_80563A34);
    lbl_80498E18[1] = stack.sp8[1] + (v->v1C * lbl_80563A34);
    lbl_80498E18[2] = stack.sp8[2] + (v->v20 * lbl_80563A34);
    lbl_80498E18[0] += v->vC * lbl_80563A38;
    lbl_80498E18[1] += v->v10 * lbl_80563A38;
    lbl_80498E18[2] += v->v14 * lbl_80563A38;
    if (inf->flag0 != 0)
    {
      float distance = GetWheelTireRadius(inf->id18);
      float scale = -(0.1524f + inf->f440);
      float zero = 0.0f;
      float lateral;
      float v24 = stack.sp8[0] + (v->v18 * scale);
      float v28 = stack.sp8[1] + (v->v1C * scale);
      float v2C = stack.sp8[2] + (v->v20 * scale);
      v->v28 = v28;
      v->v2C = v2C;
      v->v24 = v24;
      lateral = zero + ((-v->v44) + ((-inf->f43C) + distance));
      v->v24 = v24 + (v->vC * lateral);
      v->v28 = v28 + (v->v10 * lateral);
      v->v2C = v2C + (v->v14 * lateral);
    }
    else
    {
      v->v24 = lbl_80498E18[0];
      v->v28 = lbl_80498E18[1];
      v->v2C = lbl_80498E18[2];
    }
  }
  else
  {
    v->v0 = 1.0f;
    v->v4 = 0.0f;
    v->v8 = 0.0f;
    v->vC = 0.0f;
    v->v10 = 1.0f;
    v->v14 = 0.0f;
    v->v18 = 0.0f;
    v->v1C = 0.0f;
    v->v20 = 1.0f;
    v->v24 = 0.0f;
    v->v28 = 0.0f;
    v->v2C = 0.0f;
  }
}

#pragma push
#pragma processor 750
#pragma dont_inline off
void fn_80254938(void *arg0v, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 farg0, f32 farg1) {
    extern double atan(double), ceil(double), cos(double), sin(double);
    extern float dotProduct3(float, float, float, float, float, float);
    extern float getGroundHeightAndNormal(s32);
    extern void getUiCameraView(s32, void *);
    extern void buildUiViewFromVehicle(void *, int, int);
    extern void DrawList_getViewParams(void *, void *, void *, void *);
    extern float getDisplayAspectScale(void);

    u8 *arg0 = (u8 *)arg0v;
    u8 uiView[0x78];
    f32 matX[9];
    f32 rotY[9];
    f32 rotX[9];
    f32 eulerY[3];
    f32 eulerX[3];
    f32 fovTan;
    f32 dummy;
    f32 pitch = farg1;

    if (sCurrentUiView != 0 || *(s32 *)(arg0 + 0x120) == 0) {
        f32 offX = 0.0f;
        f32 dist = *(f32 *)(arg0 + 0xEC);
        f32 offY = 0.0f;
        s32 scaledW = (s32)(f32)ceil((f32)arg3 / getDisplayAspectScale());
        f32 halfH;
        f32 centerY;
        f32 halfW;
        f32 centerX;
        f32 fovY;
        f32 *m;
        s32 iter;

        arg1 -= (scaledW - arg3) / 2;
        halfH = 0.5f * (f32)arg4;
        centerY = (f32)arg2 + halfH;
        halfW = 0.5f * (f32)scaledW;
        centerX = (f32)arg1 + halfW;

        DrawList_getViewParams(&fovTan, &dummy, &dummy, &dummy);
        fovY = (fovTan * halfH) / halfW;
        if (fovY > fovTan) {
            pitch *= 3.0f;
        }
        if (*(u8 *)(arg0 + 0x114) != 0) {
            f32 left = (f32)*(s32 *)(arg0 + 0x100) - centerX;
            f32 top = (f32)*(s32 *)(arg0 + 0x104) - centerY;
            f32 right = left + (f32)*(s32 *)(arg0 + 0x108);
            f32 bottom = top + (f32)*(s32 *)(arg0 + 0x10C);
            f32 denom = 0.01f > fovTan ? 0.01f : fovTan;
            f32 focal = halfW / denom;
            f32 a0 = (f32)__fabs((f32)atan(left / focal));
            f32 a1 = (f32)__fabs((f32)atan(right / focal));
            f32 angX = (left < 0.0f && right > 0.0f) ? (a0 + a1) : (f32)__fabs(a1 - a0);
            f32 b0 = (f32)__fabs((f32)atan(top / focal));
            f32 b1 = (f32)__fabs((f32)atan(bottom / focal));
            f32 angY = (top < 0.0f && bottom > 0.0f) ? (b0 + b1) : (f32)__fabs(b1 - b0);
            f32 minAng = angX < angY ? angX : angY;
            f32 s = (f32)sin(0.5f * minAng);
            f32 clampedSin = 0.01f > s ? 0.01f : s;
            dist = 3.1902959f / clampedSin;
            offX = (0.5f * (left + right) * (fovTan * dist)) / halfW;
            offY = (0.5f * (top + bottom) * (-fovY * dist)) / halfH;
        }
        if (sCurrentUiView != 0) {
            getUiCameraView(*(s32 *)(arg0 + 4), uiView);
        } else {
            buildUiViewFromVehicle(uiView, *(s32 *)(arg0 + 0xE4), (int)*(void **)(arg0 + 8));
        }

        m = (f32 *)(arg0 + 0xA8);
        for (iter = 0; iter < 400; iter++) {
            f32 cx = (f32)cos(pitch);
            f32 sx = (f32)sin(pitch);
            f32 cy, sy;

            matX[0] = 1.0f;
            matX[1] = 0.0f;
            matX[2] = 0.0f;
            matX[3] = 0.0f;
            matX[4] = cx;
            matX[5] = sx;
            matX[6] = 0.0f;
            matX[7] = -sx;
            matX[8] = cx;

            cy = (f32)cos(farg0);
            sy = (f32)sin(farg0);
            m[0] = cy;
            m[1] = 0.0f;
            m[2] = -sy;
            m[3] = 0.0f;
            m[4] = 1.0f;
            m[5] = 0.0f;
            m[6] = sy;
            m[7] = 0.0f;
            m[8] = cy;

            if (m == matX || m == m) {
                f32 t0 = dotProduct3(m[0], matX[0], m[3], matX[1], m[6], matX[2]);
                f32 t3 = dotProduct3(m[0], matX[3], m[3], matX[4], m[6], matX[5]);
                f32 t6 = dotProduct3(m[0], matX[6], m[3], matX[7], m[6], matX[8]);
                f32 t1 = dotProduct3(m[1], matX[0], m[4], matX[1], m[7], matX[2]);
                f32 t4 = dotProduct3(m[1], matX[3], m[4], matX[4], m[7], matX[5]);
                f32 t7 = dotProduct3(m[1], matX[6], m[4], matX[7], m[7], matX[8]);
                f32 t2 = dotProduct3(m[2], matX[0], m[5], matX[1], m[8], matX[2]);
                f32 t5 = dotProduct3(m[2], matX[3], m[5], matX[4], m[8], matX[5]);
                f32 t8 = dotProduct3(m[2], matX[6], m[5], matX[7], m[8], matX[8]);
                m[0] = t0;
                m[3] = t3;
                m[6] = t6;
                m[1] = t1;
                m[4] = t4;
                m[7] = t7;
                m[2] = t2;
                m[5] = t5;
                m[8] = t8;
            } else {
                m[0] = dotProduct3(m[0], matX[0], m[3], matX[1], m[6], matX[2]);
                m[3] = dotProduct3(m[0], matX[3], m[3], matX[4], m[6], matX[5]);
                m[6] = dotProduct3(m[0], matX[6], m[3], matX[7], m[6], matX[8]);
                m[1] = dotProduct3(m[1], matX[0], m[4], matX[1], m[7], matX[2]);
                m[4] = dotProduct3(m[1], matX[3], m[4], matX[4], m[7], matX[5]);
                m[7] = dotProduct3(m[1], matX[6], m[4], matX[7], m[7], matX[8]);
                m[2] = dotProduct3(m[2], matX[0], m[5], matX[1], m[8], matX[2]);
                m[5] = dotProduct3(m[2], matX[3], m[5], matX[4], m[8], matX[5]);
                m[8] = dotProduct3(m[2], matX[6], m[5], matX[7], m[8], matX[8]);
            }

            *(f32 *)(arg0 + 0xCC) = lbl_80498E18[0] + *(f32 *)(arg0 + 0xC0) * -dist;
            *(f32 *)(arg0 + 0xD0) = lbl_80498E18[1] + *(f32 *)(arg0 + 0xC4) * -dist;
            *(f32 *)(arg0 + 0xD4) = lbl_80498E18[2] + *(f32 *)(arg0 + 0xC8) * -dist;
            *(f32 *)(arg0 + 0xCC) += *(f32 *)(arg0 + 0xA8) * -offX + *(f32 *)(arg0 + 0xB4) * -offY;
            *(f32 *)(arg0 + 0xD0) += *(f32 *)(arg0 + 0xAC) * -offX + *(f32 *)(arg0 + 0xB8) * -offY;
            *(f32 *)(arg0 + 0xD4) += *(f32 *)(arg0 + 0xB0) * -offX + *(f32 *)(arg0 + 0xBC) * -offY;

            if (sCurrentUiView == 0 || (getGroundHeightAndNormal(0) + 2.0f * fovY) < *(f32 *)(arg0 + 0xD0)) {
                break;
            }
            pitch += 0.0019634955f;
        }
    } else {
        *(f32 *)(arg0 + 0xAC) = 0.0f;
        *(f32 *)(arg0 + 0xA8) = 1.0f;
        *(f32 *)(arg0 + 0xB0) = 0.0f;
        *(f32 *)(arg0 + 0xB4) = 0.0f;
        *(f32 *)(arg0 + 0xB8) = 1.0f;
        *(f32 *)(arg0 + 0xBC) = 0.0f;
        *(f32 *)(arg0 + 0xC0) = 0.0f;
        *(f32 *)(arg0 + 0xC4) = 0.0f;
        *(f32 *)(arg0 + 0xC8) = 1.0f;
        *(f32 *)(arg0 + 0xCC) = 0.0f;
        *(f32 *)(arg0 + 0xD0) = 0.0f;
        *(f32 *)(arg0 + 0xD4) = 0.0f;

        eulerY[0] = 0.0f;
        eulerY[1] = farg0;
        eulerY[2] = 0.0f;
        buildEulerRotationMatrix(rotY, eulerY);
        mat33Mul(arg0 + 0xA8, rotY, arg0 + 0xA8);

        eulerX[0] = pitch;
        eulerX[1] = 0.0f;
        eulerX[2] = 0.0f;
        buildEulerRotationMatrix(rotX, eulerX);
        mat33Mul(arg0 + 0xA8, rotX, arg0 + 0xA8);

        *(f32 *)(arg0 + 0xD0) = (*(f32 *)(arg0 + 0xD0) - *(f32 *)(*(u8 **)(arg0 + 8) + 0x594)) + *(f32 *)(arg0 + 0xF4);
        *(f32 *)(arg0 + 0xD4) = (*(f32 *)(arg0 + 0xD4) - *(f32 *)(arg0 + 0xEC)) + *(f32 *)(arg0 + 0xF8);
        *(f32 *)(arg0 + 0xCC) = *(f32 *)(arg0 + 0xCC) + *(f32 *)(arg0 + 0xF0);
        mtx33_mult_vec((f32 *)(arg0 + 0xA8), (f32 *)(arg0 + 0xCC), (f32 *)(arg0 + 0xCC));
    }
}
#pragma pop
/* Second-stage setup of a UI car object (its constructor CarUIModel_construct calls it
 * with reloadParams 0).  Clears the object's state and installs its defaults:
 * opaque black at +0xC, the 1.5 wheel scale at +0x98, an identity rotation
 * with a zero translation at +0xA8 and no linked part (+0xD8 = -1), the 6.0
 * parameter at +0xEC with its +0xF0..+0xF8 vector zeroed, and the per-wheel
 * and effect flags (+0x10, +0x30, +0x38, +0x58, +0x78, +0xDC, +0xDD, +0x118)
 * cleared.  With reloadParams set it (re)reads the tuned values from the
 * parameter file through fn_8025539C.  It then registers the car's texture
 * name with the texture manager, creates the two 0x28-byte stream records this
 * car uses - each owns a 1500000-byte stream buffer and is listed in
 * gStreamRecords - allocates and constructs the 0x698-byte front/rear wheel
 * buffer object ("CarUISM") at +8, and finally registers the car itself with
 * registerUICarModel. */
/* Second-stage setup of a UI car object: clears state, installs defaults, then (optionally) reloads params, registers per-car stream records and the wheel-buffer object. */ void setupUICarObject(void *car, s32 reloadParams) {
    extern char gStringPool[]; /* this file's string pool, "fwheelbuf" ... */
    extern void *gCarStreamRecords[]; /* live stream records, by gStreamRecordCount */
    extern long lbl_8055C190; /* "CarUISM", the wheel buffer object's heap name */
    extern s32 gCarStreamRecordCount; /* number of live stream records */
    extern void fn_8025539C(void);
    extern void *RegisterTextureByName(void *, s32); /* register a named texture */
    extern void *operatorNew(s32, void *); /* allocate, tagged with a name */
    extern void *createStreamBuffer(s32, void *); /* stream buffer of a size and name */
    extern void registerUICarModel(void *);
    float six, one, oneHalf, zero;
    s32 zeroInt, minusOne;
    u8 *base = (u8 *)car;
    char *strings = gStringPool;
    void *record;
    s32 count;

    zero = 0.0f;
    one = 1.0f;
    oneHalf = 1.5f;
    six = 6.0f;
    zeroInt = 0;
    minusOne = -1;
    *(u8 *)(base + 0x118) = zeroInt;
    *(float *)(base + 0x11C) = zero;
    *(u8 *)(base + 0xDD) = zeroInt;
    *(u8 *)(base + 0xDC) = zeroInt;
    *(u8 *)(base + 0x30) = zeroInt;
    *(float *)(base + 0x98) = oneHalf; /* wheel scale */
    *(float *)(base + 0xA8) = one; /* identity rotation */
    *(float *)(base + 0xAC) = zero;
    *(float *)(base + 0xB0) = zero;
    *(float *)(base + 0xB4) = zero;
    *(float *)(base + 0xB8) = one;
    *(float *)(base + 0xBC) = zero;
    *(float *)(base + 0xC0) = zero;
    *(float *)(base + 0xC4) = zero;
    *(float *)(base + 0xC8) = one;
    *(float *)(base + 0xCC) = zero; /* translation */
    *(float *)(base + 0xD0) = zero;
    *(float *)(base + 0xD4) = zero;
    *(s32 *)(base + 0xD8) = minusOne; /* no linked part */
    *(float *)(base + 0xEC) = six; /* tuned parameter, replaced by fn_8025539C */
    *(float *)(base + 0xF0) = zero;
    *(float *)(base + 0xF4) = zero;
    *(float *)(base + 0xF8) = zero;
    *(u8 *)(base + 0x10) = zeroInt;
    *(u8 *)(base + 0x38) = zeroInt;
    *(u8 *)(base + 0x58) = zeroInt;
    *(u8 *)(base + 0x78) = zeroInt;
    *(unsigned int *)(base + 0xC) = 0xFF000000; /* opaque black */
    if (reloadParams) fn_8025539C();
    *(void **)(base + 0xE8) = RegisterTextureByName(strings + 0x100, 0);
    record = operatorNew(0x28, strings + 0x110);
    if (record) *(void **)((u8 *)record + 0x20) = createStreamBuffer(0x16E360, strings + 0x11C);
    count = gCarStreamRecordCount;
    gCarStreamRecords[count] = record;
    gCarStreamRecordCount = count + 1;
    record = operatorNew(0x28, strings + 0x110);
    if (record) *(void **)((u8 *)record + 0x20) = createStreamBuffer(0x16E360, strings + 0x11C);
    count = gCarStreamRecordCount;
    gCarStreamRecords[count] = record;
    gCarStreamRecordCount = count + 1;
    record = operatorNew(0x698, &lbl_8055C190);
    if (record) record = initCarWheelBufferObject(record); /* the front/rear wheel buffers */
    *(void **)(base + 8) = record;
    registerUICarModel(car);
}

#pragma cplusplus on
extern "C" int isResourceRegistered(void *);
extern "C" void Abend_Log(void *, ...);
extern "C" void fn_8025539C(void *, s32);
void fn_8025539C(void *arg0, s32 arg1) {
    extern float lbl_80563A04;
    extern float lbl_80563A5C;
    struct Factory {
        virtual void *get(s32);
        virtual void pad();
        virtual int test(s32);
    };
    struct Query {
        virtual void *pad08();
        virtual void *pad0C();
        virtual void *pad10();
        virtual void *pad14();
        virtual void *pad18();
        virtual void *pad1C();
        virtual void *pad20();
        virtual void *pad24();
        virtual float value(const char *, float);
        virtual void *pad2C();
        virtual void *pad30();
        virtual void *pad34();
        virtual void fill();
        virtual void *pad3C();
        virtual void *pad40();
        virtual void *pad44();
        virtual void *pad48();
        virtual void *pad4C();
        virtual void *pad50();
        virtual void *pad54();
        virtual void *pad58();
        virtual void *find(const char *);
    };
    struct Vec3 { float x, y, z; };
    void *manager;
    char *strings;
    void *obj;
    void *result;
    float value;
    register float *stats;
    register float *inputPtr;
    float output[3];
    struct Vec3 input, initial;
    char *temp;

    strings = gStringPool;
    temp = strings + 0x128;
    manager = temp;
    if (isResourceRegistered(manager) != 0) {
        obj = getValueFile(manager);
        if (((Factory *)obj)->test(arg1) != 0) {
            result = ((Factory *)obj)->get(arg1);
            lbl_80563A5C = ((Query *)result)->value(strings + 0x134, lbl_80563A5C);
            initial.x = lbl_80563A04;
            initial.y = lbl_80563A04;
            initial.z = lbl_80563A04;
            inputPtr = &input.x;
            *(float *)((char *)arg0 + 0xEC) = lbl_80563A5C;
            ((int *)&input)[0] = ((int *)&initial)[0];
            ((int *)&input)[1] = ((int *)&initial)[1];
            ((int *)&input)[2] = ((int *)&initial)[2];
            ((void (*)(float *, void *, const char *, float *, unsigned int, unsigned int))(*(void ***)result)[14])
                (output, result, strings + 0x140, inputPtr,
                 *(unsigned int *)&initial.y, *(unsigned int *)&initial.x);
            *(float *)((char *)arg0 + 0xF0) = output[0];
            *(float *)((char *)arg0 + 0xF4) = output[1];
            *(float *)((char *)arg0 + 0xF8) = output[2];
            arg1 = (s32)((Query *)result)->find(lbl_8055C198);
            if (arg1 != 0) {
                stats = (float *)(gStringPool + 0xD0);
                stats[1] = ((Query *)(void *)arg1)->value(lbl_8055C1A0, lbl_80563A04);
                stats[2] = ((Query *)(void *)arg1)->value(strings + 0x150, lbl_80563A04);
                stats[4] = ((Query *)(void *)arg1)->value(lbl_8055C1A8, lbl_80563A04);
                stats[5] = ((Query *)(void *)arg1)->value(strings + 0x15C, lbl_80563A04);
                stats[7] = ((Query *)(void *)arg1)->value(lbl_8055C1B0, lbl_80563A04);
                stats[8] = ((Query *)(void *)arg1)->value(strings + 0x168, lbl_80563A04);
                stats[10] = ((Query *)(void *)arg1)->value(lbl_8055C1B8, lbl_80563A04);
                stats[11] = ((Query *)(void *)arg1)->value(strings + 0x174, lbl_80563A04);
            }
        } else {
            Abend_Log(strings + 0x180, arg1, manager);
        }
        ((void (*)(void *))releaseValueFile)(obj);
    } else {
        Abend_Log(strings + 0x1B8, manager);
    }
}
#pragma cplusplus off
/* One-time setup the UI car does on the screen's first frame: waits for the
 * three resources whose names sit in this file's string pool (gStringPool) to
 * finish loading and makes sure a fourth one is loaded, builds the
 * environment/ambient/illumination map textures - the shadow environment map
 * (shwenv.tex) instead of cenvmap.tex when mode is set -, resets the wheelmod
 * class table, marks that no UI view is being drawn and creates the two UI
 * cameras. */
/* One-time UI car setup on the first frame: waits for its resources, builds the environment/shadow map textures, resets the wheelmod table, clears the UI view and creates the UI cameras. */ void initUiCarScene(s32 mode) {
    extern char gStringPool[]; /* this file's string pool, "fwheelbuf" ... */
    extern u8 sCurrentUiView;     /* which UI view is being drawn (0 = none) */
    WaitForNamedResource(gStringPool + 0x1E0); /* wait for this resource to load */
    WaitForNamedResource(gStringPool + 0x1F0);
    WaitForNamedResource(gStringPool + 0x1FC);
    ensureResourceLoaded(gStringPool + 0x208); /* make sure this one is loaded */
    loadShadowMapTextures(mode != 0);            /* env/ambient/illumination map textures */
    resetWheelSubsystem();                     /* wheelmod class table */
    sCurrentUiView = 0;
    initUiStunParts();                     /* the two UI cameras */
}

/* Tear down the shared UI/resource state once the last user of the screen's
 * named-string table is gone: shut down the active UI view (if there is one),
 * then free the stun-part effect, the alarm object, the cached texture
 * resources and the model name-override table. */
void shutdownUiResources(void) {
    extern u8 sCurrentUiView;
    extern void runUIFallbackCleanup(void);
    extern void shutdownUiCameras(void);
    extern void shutdownUiStunPartEffect(void);
    extern void shutdownWheelMods(void);
    extern void releaseCachedResources(void);
    extern void mrModelClearNameOverrides(void);
    if (sCurrentUiView != 0) {
        runUIFallbackCleanup();
        shutdownUiCameras();
    }
    shutdownUiStunPartEffect();
    shutdownWheelMods();
    releaseCachedResources();
    mrModelClearNameOverrides();
}

/* Initialize a UI car-model object: store param at +0x120, install vtables, clear state, and run base init. */
void *CarUIModel_construct(void *model, s32 screenMode) {
    *(s32 *)((u8 *)model + 0x120) = screenMode;
    *(void **)model = lbl_80344B98;
    *(void **)((u8 *)model + 0xFC) = lbl_80344BC0;
    *(s32 *)((u8 *)model + 0x110) = 0;
    *(u8 *)((u8 *)model + 0x114) = 0;
    setupUICarObject(model, 0);
    return model;
}

/* Deleting-destructor helper: free the object with the mode-3 ring allocator when deleting, then return it. */ s32 safeDeleteObject9(s32 ptr, s32 count) {
    extern s32 fn_80128668(void);
    /* Free ptr via the mode-3 pool allocator when it is non-null and count is positive; return ptr unchanged. */
    if (ptr != 0 && count > 0) fn_80128668();
    return ptr;
}

#pragma use_lmw_stmw off
void *fn_80255758(void *arg0, s32 arg1, s32 arg2) {
    extern char lbl_80344B98[]; extern char lbl_803449D4[];
    extern void *gCarStreamRecords[]; extern s32 gCarStreamRecordCount;
    extern void fn_80255B5C(void *);
    extern void releaseTextureRef(s32);
    extern s32 getLoadState(s32); extern void destroyResourceHandle(s32);
    extern int __cntlzw(unsigned int);
    extern void *memmove(void *, const void *, unsigned long);
    extern void Abend_Panic(const char *, ...);
    s32 index2;
    (void)arg2;
    if (arg0 != 0) {
        *(void **)arg0 = lbl_80344B98;
        fn_80255B5C(arg0);
        ((void *(*)(void *, s32))__dt__Q210JASDrumSet5TPercFv_802534B0)(*(void **)((u8 *)arg0 + 8), 1);
        releaseTextureRef(*(s32 *)((u8 *)arg0 + 0xE8));

        {
            s32 index;
            void **cursor;
            cursor = gCarStreamRecords;
            index = 0;
            while (index < gCarStreamRecordCount) {
                if (((unsigned int)__cntlzw((unsigned int)getLoadState(*(s32 *)((u8 *)*cursor + 0x20))) >> 5)) {
                    void *obj;
                    void **slot = &gCarStreamRecords[index];
                    obj = *slot;
                    if (obj) {
                        destroyResourceHandle(*(s32 *)((u8 *)obj + 0x20));
                        ((s32 (*)(void *))fn_80128668)(obj);
                    }
                    gCarStreamRecordCount--;
                    memmove(slot, slot + 1, (gCarStreamRecordCount - index) * 4);
                    goto second_pass;
                }
                cursor++;
                index++;
            }
            Abend_Panic(lbl_803449D4);
        }

    second_pass:
        {
            s32 index2;
            void **cursor2;
            cursor2 = gCarStreamRecords;
            index2 = 0;
            while (index2 < gCarStreamRecordCount) {
                if (((unsigned int)__cntlzw((unsigned int)getLoadState(*(s32 *)((u8 *)*cursor2 + 0x20))) >> 5)) {
                    void *obj2;
                    void **slot2 = &gCarStreamRecords[index2];
                    obj2 = *slot2;
                    if (obj2) {
                        destroyResourceHandle(*(s32 *)((u8 *)obj2 + 0x20));
                        ((s32 (*)(void *))fn_80128668)(obj2);
                    }
                    gCarStreamRecordCount--;
                    memmove(slot2, slot2 + 1, (gCarStreamRecordCount - index2) * 4);
                    goto finish;
                }
                cursor2++;
                index2++;
            }
            Abend_Panic(lbl_803449D4);
        }

    finish:
        if (0 < arg1) {
            ((s32 (*)(void *))fn_80128668)(arg0);
        }
    }
    return arg0;
}
#pragma use_lmw_stmw reset

/* Run the cleanup routine on the object stored at holder+8, releasing its
   resources and clearing its active flag. */
/* Destroy the UI car object stored in the holder's slot at +8 (no-op if it is already inactive). */ void destroyHeldUiCarObject(void *holder) {
    extern void destroyUiCarObject(void *);
    destroyUiCarObject(*(void **)((u8 *)holder + 8));
}

/* Return the active flag (byte 0) of the UI car object held at holder+8. */ u8 isUiCarObjectActive(void *holder) {
    /* Read the active flag (byte 0) of the object referenced by holder+8, the same byte destroyHeldUiCarObject clears. */
    return **(u8 **)((u8 *)holder + 8);
}

/* Write `value` into the 32-bit field at offset 0xC of `object` — a shared
   setter reused across the scene/UI objects for that field. */
/* Writes the selected value into the +0xC field of the menu entry's icon object (held at +0x4C); shared by the menu-entry update handlers. */ void setMenuIconSelectionValue(void *iconObject, s32 selectedValue) {
    *(s32 *)((u8 *)iconObject + 0xC) = selectedValue;
}

/* Set whether the UI car model is drawn tinted and scaled to the level's colour. */
void setUiCarModelTinted(void *model, s8 tintedFlag) {
    typedef struct { char pad[0x118]; s8 tinted; } CarUIModelTintedField;
    ((CarUIModelTintedField *)model)->tinted = tintedFlag;
}

__declspec(section ".sdata") extern char sEmptyString[];
__declspec(section ".sdata") extern float sExpiredTime;
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* UI-car vtable method: drop the stream record claimed under the car's current
 * resource name (+0x58), queue newName in the +0x10 field, and (re)start the
 * 0.45 s rename timer at +0x34 (expired immediately when no name is active). */
void CarUIModel_setResourceName(void *model, char *newName) {
    /* Car-record fields used here, see struct CarUIModelRec further down. */
    typedef struct {
        char pad0[0x58];
        char pendingName[1];   /* +0x58: resource name currently claimed */
    } CarRec;
    extern void *gCarStreamRecords[];
    extern s32 gCarStreamRecordCount;
    extern void releaseStreamObject(s32);
    extern int stricmp(const char *, const char *);
    char *dst;
    CarRec *rec;
    register void *record;
    register s32 i;
    register void **entries;

    rec = (CarRec *)model;
    if (rec->pendingName[0] != 0) {
        entries = gCarStreamRecords;
        i = 0;
        goto scan_test;
    scan:
        if (stricmp((char *)*entries, rec->pendingName) == 0) {
            record = gCarStreamRecords[i];
            {
                char ch;
                char *src;
                s32 count;
                dst = (char *)record;
                if (--*(s32 *)((u8 *)record + 0x24) == 0) { /* refCount +0x24 */
                    releaseStreamObject(*(s32 *)((u8 *)record + 0x20)); /* stream id +0x20 */
                    src = sEmptyString;
                    count = 0x20;
                    goto name_copy;
                name_check:
                    if (--count > 0) goto name_copy;
                    dst[-1] = 0;
                    goto name_end;
                name_copy:
                    ch = *src++;
                    *dst++ = ch;
                    if ((s8)ch == 0) goto name_end;
                    goto name_check;
                name_end:
                    ;
                }
            }
        } else {
            entries++;
            i++;
        scan_test:
            if (i < gCarStreamRecordCount) goto scan;
        }
        rec->pendingName[0] = 0;
    }
    {
        char *src;
        char ch;
        s32 count;
        char *dst;
        dst = (char *)rec + 0x10; /* bounded copy of newName into the +0x10 name field */
        src = newName;
        count = 0x20;
        goto arg_copy;
    arg_check:
        if (--count > 0) goto arg_copy;
        dst[-1] = 0;
        goto arg_end;
    arg_copy:
        ch = *src++;
        *dst++ = ch;
        if (ch != 0) goto arg_check;
    arg_end:
        ;
    }
    *((u8 *)rec + 0x30) = 1; /* rename pending */
    if (*((s8 *)rec + 0x78) != 0) {
        *(float *)((u8 *)rec + 0x34) = getActiveTimeSeconds(); /* wait 0.45 s from now */
    } else {
        *(float *)((u8 *)rec + 0x34) = sExpiredTime; /* no active name: apply at once */
    }
}
#pragma scheduling on
#pragma use_lmw_stmw reset

/* Unused no-op stub in this car-UI (CarUISM) module; this build leaves it empty. */
/* Unused no-op stub in the car-UI (CarUISM) module; this build leaves it as a bare return. */ void carUiNoopStub(void) {
}

/* Unused no-op stub in this car-UI (CarUISM) module; this build leaves it empty. */
/* Empty no-op stub in the car-UI (CarUISM) module; no callers or table references in this build. */ void carUiNoopStub80255A80(void) {
}

__declspec(section ".sdata") extern s32 gActiveModelCount;
__declspec(section ".sdata") extern u8 sCurrentUiView;
__declspec(section ".sdata") extern float kUiSmoothFactor, lbl_80563A68, lbl_80563A6C, lbl_80563A70;
__declspec(section ".sdata") extern char kSkyModName[];
extern char kCcBackModName[];
__declspec(section ".data") extern void *gActiveModelTable[];
extern void initUiCarScene(s32);
extern void createUiCameraView(void);
extern void stepVehicleSimulation(float);
extern s32 mrModelCreateFromPath(void *, s32, s32);
#pragma dont_inline on
#pragma scheduling invalid_target
/* Register a UI car model for drawing: on the first one, load the wheel
 * resources and build the shared view/environment state; load the sky model
 * when a UI view is up, or the rear model when the model is screen-facing
 * without one; then file the model under the next index of the active-model
 * table and seed its three starting position floats. */
void registerUICarModel(void *model) {
    if (gActiveModelCount == 0) {
        initUiCarScene(*(s32 *)((char *)model + 0x120));
    }
    if (sCurrentUiView != 0) {
        createUiCameraView();
        stepVehicleSimulation(kUiSmoothFactor);
        *(s32 *)((char *)model + 0xE4) = mrModelCreateFromPath(kSkyModName, 0, 0);
    } else {
        *(s32 *)((char *)model + 0xE4) = -1;
        if (*(s32 *)((char *)model + 0x120) == 0) {
            *(s32 *)((char *)model + 0xE4) = mrModelCreateFromPath(kCcBackModName, 0, 0);
        }
    }
    *(s32 *)((char *)model + 4) = gActiveModelCount;
    {
        float posZ, posY, posX;
        gActiveModelCount++;
        gActiveModelTable[*(s32 *)((char *)model + 4)] = model;
        posX = 0.197f;
        posY = 2.452f;
        posZ = 0.059f;
        *(float *)((char *)model + 0x9C) = posX;
        *(float *)((char *)model + 0xA0) = posY;
        *(float *)((char *)model + 0xA4) = posZ;
    }
}
void fn_80255B5C(void *arg0) {
    typedef struct {
        char name[0x20];
        s32 id;
        s32 refCount;
    } StringEntry;
    typedef struct {
        char pad0[0x78];
        char name78[1];
    } Obj78;
    typedef struct {
        char pad0[0x58];
        char name58[1];
    } Obj58;
    extern s32 gCarStreamRecordCount;
    extern void *gCarStreamRecords[];
    extern void releaseStreamObject(s32);
    Obj78 *obj78 = (Obj78 *)arg0;
    extern void releaseLastUiCameraSlot(void);
    extern int stricmp(const char *, const char *);
    Obj58 *obj58 = (Obj58 *)arg0;
    register StringEntry **entries;
    register long i;

    destroyUiCarObject(*(void **)((char *)arg0 + 8));
    if (obj78->name78[0] != 0) {
        i = 0;
        entries = (StringEntry **)gCarStreamRecords;
        goto scan78_test;
scan78:
        if (stricmp((*entries)->name, obj78->name78) == 0) {
            i = (long)gCarStreamRecords[i];
            if (--((StringEntry *)i)->refCount == 0) {
                char ch;
                char *src;
                s32 count;
                char *dst;
                releaseStreamObject(((StringEntry *)i)->id);
                src = sEmptyString;
                count = 0x20;
                dst = (char *)i;
                goto copy78;
copy78_check:
                if (--count > 0) goto copy78;
                dst[-1] = 0;
                goto copy78_end;
copy78:
                ch = *src++;
                *dst++ = ch;
                if ((s8)ch == 0) goto copy78_end;
                goto copy78_check;
copy78_end:
                ;
            }
        } else {
            entries++;
            i++;
scan78_test:
            if (gCarStreamRecordCount > i) goto scan78;
        }
    }
    if (obj58->name58[0] != 0) {
        i = 0;
        entries = (StringEntry **)gCarStreamRecords;
        goto scan58_test;
scan58:
        if (stricmp((*entries)->name, obj58->name58) == 0) {
            i = (long)gCarStreamRecords[i];
            if (--((StringEntry *)i)->refCount == 0) {
                char ch;
                char *src;
                s32 count;
                char *dst;
                releaseStreamObject(((StringEntry *)i)->id);
                src = sEmptyString;
                count = 0x20;
                dst = (char *)i;
                goto copy58;
copy58_check:
                if (--count > 0) goto copy58;
                dst[-1] = 0;
                goto copy58_end;
copy58:
                ch = *src++;
                *dst++ = ch;
                if ((s8)ch == 0) goto copy58_end;
                goto copy58_check;
copy58_end:
                ;
            }
        } else {
            entries++;
            i++;
scan58_test:
            if (i < gCarStreamRecordCount) goto scan58;
        }
    }
    if (sCurrentUiView)
        releaseLastUiCameraSlot();
    if (*(s32 *)((char *)arg0 + 0xE4) != -1) {
        MRModel_ReleaseModel(*(s32 *)((char *)arg0 + 0xE4));
        *(s32 *)((char *)arg0 + 0xE4) = -1;
    }
    *(u8 *)((char *)arg0 + 0x78) = 0;
    *(u8 *)((char *)arg0 + 0x58) = 0;
    *(u8 *)((char *)arg0 + 0x38) = 0;
    *(u8 *)((char *)arg0 + 0x10) = 0;
    {
        unsigned temp = gActiveModelCount - 1;
        gActiveModelCount = temp;
        if (temp == 0)
            shutdownUiResources();
    }
}
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_80255D3C(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, float farg0) {
    typedef struct {
        char name[0x20];
        s32 id;
        s32 refCount;
    } StringEntry;
    typedef struct {
        float x, y, z;
    } Vec3;
    typedef struct {
        char pad0[0x10];
        char n10[0x20];
        u8 f30;
        char pad31[7];
        char n38[0x20];
        char n58[0x20];
        char n78[0x20];
    } Obj;
    extern void *gCarStreamRecords[];
    extern s32 gCarStreamRecordCount;
    extern float lbl_8055F334, lbl_8055F338;
    extern float lbl_80563A04, lbl_80563A10, lbl_80563A14, lbl_80563A20, lbl_80563A24, lbl_80563A28;
    extern float lbl_80563A48, lbl_80563A74, lbl_80563A78, lbl_80563A88, lbl_80563A8C;
    extern double lbl_80563A80;
    extern char gStringPool[];
    extern s32 isTileCaptureActive(void);
    extern float getActiveTimeSeconds(void);
    extern void stepVehicleSimulation(float);
    extern void boundedSprintf(void *, int, const char *, ...);
    extern s32 getLoadState(s32);
    extern s32 advanceResourceSetLoadThunk(s32, void *);
    extern void releaseStreamObject(s32);
    extern int stricmp(const char *, const char *);
    extern void Abend_Log(void *, ...);
    extern void fn_80253510(void *, unsigned char *);
    extern void *findRecordByName(void *, int);
    extern void fn_80253104(s32, void *);
    extern s32 lerpPackedColor(s32, s32, float);
    extern void MRModel_GetBoundingBoxArray(s32, float *);
    extern void getModelInstanceTolerance(s32);
    extern void mslSqrt();
    extern void setParticleFrameTimeAndAllowAddsThunk(float);
    extern void endParticleUpdatePassAlias(void);
    extern void emitStunParticleInBox(void *, float *, float, float, float);
    extern void getUiCameraView(s32, void *);
    extern void buildUiViewFromVehicle(void *, int, int);
    extern void DrawList_getViewParams(void *, void *, void *, void *);
    extern void fn_80254938(void *, s32, s32, s32, s32, float, float);

    char *msg = gStringPool;
    Obj *o = (Obj *)arg0;
    s32 cond;
    unsigned char *obj;
    float dt;
    float sp40[30];
    float sp28[6];
    Vec3 sp18;
    s32 sp14, sp10, spC, sp8;
    float temp_f0, temp_f2, var_f1, var_f4;
    unsigned int target;
    float a0, a9c;

    dt = farg0;
    lbl_8055F334 = dt;
    if (isTileCaptureActive() != 0) {
        dt = lbl_80563A04;
        lbl_8055F334 = dt;
    }
    if (*(s32 *)((u8 *)arg0 + 4) == 0) {
        lbl_8055F338 = lbl_8055F338 + dt;
    }
    if (sCurrentUiView != 0 && *(s32 *)((u8 *)arg0 + 4) == 0) {
        stepVehicleSimulation(dt);
    }
    cond = 0;
    if (o->f30 != 0 && getActiveTimeSeconds() - *(float *)((u8 *)arg0 + 0x34) > lbl_80563A74) {
        cond = 1;
    }
    if (cond != 0 && (s8)o->n58[0] == 0) {
        char *src;
        char *dst;
        char ch;
        s32 count;
        s32 i;
        s32 found;
        s32 freeIdx;
        StringEntry **entries;
        StringEntry *entry;

        o->f30 = 0;
        boundedSprintf(o->n58, 0x20, lbl_8055C128, o->n10);
        src = o->n10;
        dst = o->n38;
        count = 0x20;
        goto copyA;
    checkA:
        if (--count > 0) goto copyA;
        dst[-1] = 0;
        goto endA;
    copyA:
        ch = *src++;
        *dst++ = ch;
        if ((s8)ch != 0) goto checkA;
    endA:
        entries = (StringEntry **)gCarStreamRecords;
        freeIdx = -1;
        i = 0;
        goto scanTest;
    scanBody:
        if (((unsigned int)__cntlzw((unsigned int)getLoadState((*entries)->id)) >> 5)) {
            freeIdx = i;
            goto scanNext;
        }
        if (stricmp((*entries)->name, o->n58) == 0) {
            entry = ((StringEntry **)gCarStreamRecords)[i];
            entry->refCount = entry->refCount + 1;
            found = 1;
            goto scanDone;
        }
    scanNext:
        entries++;
        i++;
    scanTest:
        if (i < gCarStreamRecordCount) goto scanBody;
        entry = ((StringEntry **)gCarStreamRecords)[freeIdx];
        src = o->n58;
        count = 0x20;
        dst = entry->name;
        goto copyB;
    checkB:
        if (--count > 0) goto copyB;
        dst[-1] = 0;
        goto endB;
    copyB:
        ch = *src++;
        *dst++ = ch;
        if ((s8)ch != 0) goto checkB;
    endB:
        if (advanceResourceSetLoadThunk(entry->id, entry) != 0) {
            entry->refCount = 1;
            found = 1;
        } else {
            Abend_Log(msg + 0x294, entry);
            dst = entry->name;
            src = sEmptyString;
            count = 0x20;
            goto copyC;
        checkC:
            if (--count > 0) goto copyC;
            dst[-1] = 0;
            goto endC;
        copyC:
            ch = *src++;
            *dst++ = ch;
            if ((s8)ch != 0) goto checkC;
        endC:
            entry->refCount = 0;
            found = 0;
        }
    scanDone:
        if (found == 0) {
            Abend_Log(msg + 0x2BC, o->n58);
            o->n58[0] = 0;
        }
    } else if ((s8)o->n58[0] != 0) {
        s32 isLive;
        if ((s8)o->n58[0] == 0) {
            Abend_Log(msg + 0x2D8);
            isLive = 0;
        } else {
            StringEntry **entries = (StringEntry **)gCarStreamRecords;
            s32 i = 0;
            goto liveTest;
        liveBody:
            if (stricmp((*entries)->name, o->n58) == 0) {
                isLive = (getLoadState(((StringEntry **)gCarStreamRecords)[i]->id) - 2) == 0;
                goto liveDone;
            }
            entries++;
            i++;
        liveTest:
            if (i < gCarStreamRecordCount) goto liveBody;
            isLive = 0;
        }
    liveDone:
        if (isLive != 0) {
            char *src;
            char *dst;
            char ch;
            s32 count;
            if ((s8)o->n78[0] != 0) {
                StringEntry **entries;
                s32 i;
                destroyUiCarObject(*(void **)((u8 *)arg0 + 8));
                entries = (StringEntry **)gCarStreamRecords;
                i = 0;
                goto relTest;
            relBody:
                if (stricmp((*entries)->name, o->n78) == 0) {
                    StringEntry *entry = ((StringEntry **)gCarStreamRecords)[i];
                    if (--entry->refCount == 0) {
                        releaseStreamObject(entry->id);
                        src = sEmptyString;
                        count = 0x20;
                        dst = entry->name;
                        goto copyD;
                    checkD:
                        if (--count > 0) goto copyD;
                        dst[-1] = 0;
                        goto endD;
                    copyD:
                        ch = *src++;
                        *dst++ = ch;
                        if ((s8)ch == 0) goto relDone;
                        goto checkD;
                    endD:
                        ;
                    }
                    goto relDone;
                }
                entries++;
                i++;
            relTest:
                if (i < gCarStreamRecordCount) goto relBody;
            }
        relDone:
            fn_80253510(*(void **)((u8 *)arg0 + 8), (unsigned char *)o->n38);
            ((void (*)(void *, int))setUiCarModelTinted)(arg0, (*(unsigned int *)((char *)findRecordByName(o->n38, 0) + 0xA0) >> 2) & 1);
            if (sCurrentUiView != 0) {
                fn_80253104(*(s32 *)((u8 *)arg0 + 4), (char *)*(void **)((u8 *)arg0 + 8) + 0x45C);
            }
            src = o->n58;
            dst = o->n78;
            count = 0x20;
            goto copyE;
        checkE:
            if (--count > 0) goto copyE;
            dst[-1] = 0;
            goto endE;
        copyE:
            ch = *src++;
            *dst++ = ch;
            if ((s8)ch != 0) goto checkE;
        endE:
            obj = *(unsigned char **)((u8 *)arg0 + 8);
            o->n58[0] = 0;
            target = *(unsigned int *)((u8 *)arg0 + 0xC);
            o->n38[0] = 0;
            *(unsigned int *)(obj + 8) = target;
            *(unsigned int *)(obj + 0xC) = target;
            *(u8 *)((u8 *)arg0 + 0xDC) = *(u8 *)((u8 *)arg0 + 0xDD);
        }
    }
    if ((s8)o->n58[0] == 0) {
        obj = *(unsigned char **)((u8 *)arg0 + 8);
        if (obj[0] != 0 && o->f30 == 0) {
            target = *(unsigned int *)((u8 *)arg0 + 0xC);
            if (*(unsigned int *)(obj + 8) != target) {
                if (*(s32 *)(obj + 8) != 0) {
                    temp_f0 = getActiveTimeSeconds();
                    var_f4 = lbl_80563A14;
                    temp_f0 = ((temp_f0 - *(float *)(obj + 4)) - lbl_80563A04) / lbl_80563A20;
                    var_f4 = (var_f4 < temp_f0) ? var_f4 : temp_f0;
                    var_f4 = (var_f4 > lbl_80563A04) ? var_f4 : lbl_80563A04;
                    var_f1 = lbl_80563A10;
                    temp_f2 = lbl_80563A04 + (var_f4 * lbl_80563A14);
                    if (temp_f2 < var_f1) {
                        var_f1 = lbl_80563A10;
                    } else if (temp_f2 > lbl_80563A14) {
                        var_f1 = lbl_80563A14;
                    } else if (temp_f2 > lbl_80563A04) {
                        var_f1 = lbl_80563A24 * temp_f2;
                        temp_f0 = lbl_80563A28 * temp_f2;
                        var_f1 = var_f1 * temp_f2;
                        temp_f0 = temp_f0 * temp_f2;
                        var_f1 = temp_f2 * var_f1;
                        var_f1 = var_f1 + temp_f0;
                    } else {
                        var_f1 = lbl_80563A24 * temp_f2;
                        temp_f0 = lbl_80563A28 * temp_f2;
                        var_f1 = var_f1 * temp_f2;
                        temp_f0 = temp_f0 * temp_f2;
                        var_f1 = temp_f2 * var_f1;
                        var_f1 = var_f1 - temp_f0;
                    }
                    *(s32 *)(obj + 0xC) = lerpPackedColor(*(s32 *)(obj + 0xC), *(s32 *)(obj + 8), var_f1);
                } else {
                    *(unsigned int *)(obj + 0xC) = target;
                }
                *(unsigned int *)(obj + 8) = target;
                *(float *)(obj + 4) = getActiveTimeSeconds();
            }
        }
    }
    obj = *(unsigned char **)((u8 *)arg0 + 8);
    temp_f0 = *(float *)((u8 *)arg0 + 0x98) + dt;
    *(float *)((u8 *)arg0 + 0x98) = temp_f0;
    if (obj[0] == 0) {
        if (temp_f0 > lbl_80563A48) {
            float t = *(float *)((u8 *)arg0 + 0x9C);
            a0 = *(float *)((u8 *)arg0 + 0xA0) + lbl_80563A78 * dt;
            a9c = t + kUiSmoothFactor * (lbl_80563A68 - t);
            *(float *)((u8 *)arg0 + 0xA0) = a0;
            *(float *)((u8 *)arg0 + 0x9C) = a9c;
        }
        fn_80254938(arg0, arg1, arg2, arg3, arg4, *(float *)((u8 *)arg0 + 0xA0), *(float *)((u8 *)arg0 + 0x9C));
        return;
    }
    MRModel_GetBoundingBoxArray(*(s32 *)(obj + 0x10), sp28);
    getModelInstanceTolerance(*(s32 *)((char *)*(void **)((u8 *)arg0 + 8) + 0x10));
    {
        float dx = sp28[1] - sp28[0];
        float dy = sp28[3] - sp28[2];
        float dz = sp28[5] - sp28[4];
        mslSqrt(dz * dz + (dx * dx + dy * dy));
    }
    mslSqrt(lbl_80563A80);
    if (*(s32 *)((u8 *)arg0 + 4) == 0) {
        void **list;
        float k;
        float zero;
        s32 i;
        setParticleFrameTimeAndAllowAddsThunk(lbl_8055F338);
        k = lbl_80563A88;
        zero = lbl_80563A04;
        list = gActiveModelTable;
        i = 0;
        while (i < gActiveModelCount) {
            if (*(u8 *)((char *)*list + 0x118) != 0) {
                sp18.x = zero;
                sp18.y = zero;
                sp18.z = zero;
                if (*(s32 *)((u8 *)arg0 + 0x120) == 0) {
                    if (sCurrentUiView != 0) {
                        getUiCameraView(i, sp40);
                    } else {
                        buildUiViewFromVehicle(sp40, *(s32 *)((u8 *)arg0 + 0xE4), (int)*(void **)((u8 *)arg0 + 8));
                        sp40[24] = sp40[6] * k;
                        sp40[25] = sp40[7] * k;
                        sp40[26] = sp40[8] * k;
                    }
                    sp18.x = sp40[24];
                    sp18.y = sp40[25];
                    sp18.z = sp40[26];
                }
                emitStunParticleInBox((char *)*(void **)((char *)*list + 8) + 0x598, &sp18.x, lbl_80563A14, lbl_80563A8C, lbl_80563A14);
            }
            list++;
            i++;
        }
        endParticleUpdatePassAlias();
    }
    DrawList_getViewParams(&spC, &sp14, &sp10, &sp8);
    if (*(float *)((u8 *)arg0 + 0x98) > lbl_80563A48) {
        float t = *(float *)((u8 *)arg0 + 0x9C);
        a0 = *(float *)((u8 *)arg0 + 0xA0) + lbl_80563A78 * dt;
        a9c = t + kUiSmoothFactor * (lbl_80563A68 - t);
        *(float *)((u8 *)arg0 + 0xA0) = a0;
        *(float *)((u8 *)arg0 + 0x9C) = a9c;
    }
    fn_80254938(arg0, arg1, arg2, arg3, arg4, *(float *)((u8 *)arg0 + 0xA0), *(float *)((u8 *)arg0 + 0x9C));
}
#pragma pop

#pragma dont_inline reset

/* The car shown in the UI ("caruimod"; CarUIModel_construct builds it, its methods
 * run from the two tables below lbl_80344B98 and lbl_80344BC0). */
struct CarUIModelRec {
    void *vtable;          /* 0x00: lbl_80344B98 */
    s32 cameraIndex;       /* 0x04: entry of the camera table (stride 0x78) */
    void *vehicle;         /* 0x08: vehicle object; its byte 0 says "ready" */
    s32 unkC;              /* 0x0C */
    u8 pad10[0x48];        /* 0x10 */
    char name[1];          /* 0x58: resource name, compared case-insensitively */
    u8 pad59[0x4F];        /* 0x59 */
    float modelMtx[4][3];  /* 0xA8: world matrix; row 3 is the position */
    u8 padD8[4];           /* 0xD8 */
    u8 stretch;            /* 0xDC: draw stretched (1,1.01,1) and un-tinted */
    u8 padDD[3];           /* 0xDD */
    s32 unkE0;             /* 0xE0 */
    s32 modelIndex;        /* 0xE4: "cc_back.mod" handle, -1 while unloaded */
    s32 resId;             /* 0xE8 */
    u8 padEC[0x10];        /* 0xEC */
    void *vtable2;         /* 0xFC: lbl_80344BC0 */
    u8 pad100[0x10];       /* 0x100 */
    s32 unk110;            /* 0x110 */
    u8 unk114;             /* 0x114 */
    u8 pad115[3];          /* 0x115 */
    u8 tinted;             /* 0x118: draw in the level's colour and scale */
    u8 pad119[3];          /* 0x119 */
    float level;           /* 0x11C: grows with time; drives that scale/colour */
    s32 mode;              /* 0x120: 0 = to the screen, 1 = drawCarPreviewMode1 path */
};

/* The 0x78-byte view setup getUiCameraView copies out of the camera table
 * (gUiCameraTable, 0x78 bytes per camera) or buildUiViewFromVehicle builds from a vehicle. */
struct UiViewSetup {
    char pad[0x24];
    float pos[3];          /* 0x24: where the model is drawn */
    char pad2[0x48];
};
/* Place the UI car at the current view's position and set the full-screen viewport plus saved fade for drawing it. */ void CarUIModel_setupScreen(struct CarUIModelRec *model) {
    /* Put the UI car where the current view wants it and set up the whole
     * screen to draw it on.
     *
     * When the model is the one drawn to the screen (mode == 0) its position is
     * taken from the 0x78-byte view setup: the camera table entry of
     * cameraIndex while a UI view is being drawn (sCurrentUiView), or one built
     * from the vehicle and the loaded model otherwise.  The position at +0x24
     * of that record is handed to setupCarPreviewScreen together with the model's world
     * matrix.  Then the four "GC: CarUIModel is clearing screen ..." debug
     * reports, each printed only the first time through, and the full-screen
     * viewport (0, 0, screen width, screen height) the car is drawn into. */
    extern unsigned char sCurrentUiView, sClearScreenMsgPrinted, sNoBackgroundMsgPrinted, sEnvmapMsgPrinted, sBackbufferMsgPrinted;
    extern char gStringPool[], sCarUIFormatString;
    extern int sScreenWidth, sScreenHeight;
    extern void getUiCameraView(s32, void *);
    extern void buildUiViewFromVehicle(void *, int, int);
    extern void setupCarPreviewScreen(void *, float *, int);
    extern void Abend_Log(void *, ...);
    extern void setSavedFadeColor(int);
    extern void DrawList_setViewport(int, int, int, int);
    extern void HomeMenu_applySavedFade(int);
    struct {
        float pos[3];
        unsigned int pad;
        struct UiViewSetup view;
    } frame;
    char *stringPoolBase = gStringPool;
    frame.pos[0] = 0.0f;
    frame.pos[1] = 0.0f;
    frame.pos[2] = 0.0f;
    if (model->mode == 0) {
        if (sCurrentUiView != 0) {
            getUiCameraView(model->cameraIndex, &frame.view);
        } else {
            buildUiViewFromVehicle(&frame.view, model->modelIndex, (int)model->vehicle);
        }
        frame.pos[0] = frame.view.pos[0];
        frame.pos[1] = frame.view.pos[1];
        frame.pos[2] = frame.view.pos[2];
    }
    setupCarPreviewScreen((void *)model->modelMtx, frame.pos, 0); /* the callee takes no arguments */
    /* printf("%s", ...), once per message: the car preview is what clears the
     * screen here, as the text below kCcBackModName explains. */
    if (!sClearScreenMsgPrinted) { sClearScreenMsgPrinted = 1; Abend_Log(&sCarUIFormatString, stringPoolBase + 0x314 /* "GC: CarUIModel is clearing screen" */); }
    if (!sNoBackgroundMsgPrinted) { sNoBackgroundMsgPrinted = 1; Abend_Log(&sCarUIFormatString, stringPoolBase + 0x338 /* "GC: because this screen has no background right now." */); }
    if (!sEnvmapMsgPrinted) { sEnvmapMsgPrinted = 1; Abend_Log(&sCarUIFormatString, stringPoolBase + 0x36C /* "GC: and the GC envmap stomps the backbuffer." */); }
    if (!sBackbufferMsgPrinted) { sBackbufferMsgPrinted = 1; Abend_Log(&sCarUIFormatString, stringPoolBase + 0x398 /* "GC: so no one is actually clearing the backbuffer besides me" */); }
    setSavedFadeColor(0);
    DrawList_setViewport(0, 0, sScreenWidth, sScreenHeight); /* the whole screen */
    HomeMenu_applySavedFade(-1);
}

#pragma push
#pragma processor 750
#pragma cplusplus off
/* For a mode-1 preview, draw the vehicle four times, each time under a different
   global light direction (straight up, then three table directions) rotated by the
   current matrix's yaw-only basis, in an alpha-only overlay pass. */
void drawCarPreviewFourLightPasses(struct CarUIModelRec *model)
{
    extern void *DrawList_getCurrentMatrix(void);
    extern void PSVECCrossProduct(float *, float *, float *);
    extern void PSVECNormalize(float *, float *);
    extern void DrawList_setGlobalDirection(float *);
    extern int DrawList_BeginAlphaOverlay(int);   /* begin an alpha-only overlay pass; 0 = setup failed */
    extern void DrawList_EndAlphaOverlay(void); /* end the overlay pass and reset GX state */
    extern unsigned int kCarPreviewLightDirs[9];

    struct Vec3 {
        float x, y, z;
    };
    struct Mtx43 {
        float value[12];
    };
    struct LightDirs {
        unsigned int w[9];
    };

    struct LightDirs lightDirs;
    struct Mtx43 basis;
    struct Vec3 worldDir;
    struct Vec3 up;
    struct Vec3 w;
    struct Vec3 v;
    struct Vec3 u;
    int pass;
    float *dir;

    lightDirs = *(struct LightDirs *)kCarPreviewLightDirs;

    for (pass = 0; pass < 4U; pass++) {
        basis = *(struct Mtx43 *)DrawList_getCurrentMatrix();
        basis.value[4] = 1.0f;
        basis.value[1] = 0.0f;
        basis.value[7] = 0.0f;

        {
            float ux, uz, wx, wz;
            uz = basis.value[2];
            ux = basis.value[0];
            wz = basis.value[8];
            wx = basis.value[6];
            u.x = ux;
            u.y = 0.0f;
            u.z = uz;
            w.x = wx;
            w.y = 0.0f;
            w.z = wz;
        }

        PSVECCrossProduct(&w.x, &u.x, &v.x);
        PSVECNormalize(&u.x, &u.x);
        PSVECNormalize(&v.x, &v.x);
        PSVECCrossProduct(&u.x, &v.x, &w.x);

        basis.value[0] = u.x;
        basis.value[1] = u.y;
        basis.value[2] = u.z;
        basis.value[3] = v.x;
        basis.value[4] = v.y;
        basis.value[5] = v.z;
        basis.value[6] = w.x;
        basis.value[7] = w.y;
        basis.value[8] = w.z;

        if (pass > 0) {
            dir = &((struct Vec3 *)&lightDirs)[pass - 1].x;
        } else {
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
            dir = &up.x;
        }

        if (&worldDir.x == dir) {
            float x, y, z;
            float m00, m10, m20, m01, m11, m21, m02, m12, m22;
            m10 = basis.value[3]; m11 = basis.value[4]; m12 = basis.value[5];
            m00 = basis.value[0]; m01 = basis.value[1]; m02 = basis.value[2];
            m20 = basis.value[6]; m21 = basis.value[7]; m22 = basis.value[8];
            x = dir[0]; y = dir[1]; z = dir[2];
            worldDir.x = z * m20 + (x * m00 + y * m10);
            worldDir.y = z * m21 + (x * m01 + y * m11);
            worldDir.z = z * m22 + (x * m02 + y * m12);
        } else {
            float m00, m10, m20, m01, m11, m21, m02, m12, m22;
            m10 = basis.value[3]; m00 = basis.value[0]; m20 = basis.value[6];
            worldDir.x = dir[2] * m20 + (dir[0] * m00 + dir[1] * m10);
            m11 = basis.value[4]; m01 = basis.value[1]; m21 = basis.value[7];
            {
                float y = dir[1];
                float x = dir[0];
                worldDir.y = dir[2] * m21 + (x * m01 + y * m11);
            }
            m12 = basis.value[5]; m02 = basis.value[2]; m22 = basis.value[8];
            {
                float y = dir[1];
                float x = dir[0];
                worldDir.z = dir[2] * m22 + (x * m02 + y * m12);
            }
        }

        DrawList_setGlobalDirection(&worldDir.x);
        if (DrawList_BeginAlphaOverlay(0x14000000) != 0) {
            void *vehicle = model->vehicle;
            if (*(unsigned char *)vehicle != 0) {
                drawCarPreviewVehicle(vehicle);
            }
            DrawList_EndAlphaOverlay();
        }
    }
}

#pragma push
#pragma use_lmw_stmw off
void drawCarPreviewMode1(void *arg0, int tint, float scale) {
    /* The car preview's mode==1 path: draw the vehicle mirrored (Y-flipped matrix,
     * dropped onto the ground) with the level's tint, then draw a 150-segment
     * two-ring ground disc (fan from a centre vertex) at the vehicle's ground
     * height, fading from 0x20ffffff inside to transparent outside. */
    struct Matrix {
        struct { float m[9]; } rot;
        struct { float v[3]; } pos;
    };
    struct Vertex { float x, y, z; unsigned int color; float u, v; };
    extern void *DrawList_getCurrentMatrix(void);
    extern void drawFullscreenQuad(int);
    extern void DrawList_loadMatrix(void *);
    extern float GetWheelTireRadius(int);
    extern void beginCarTintDraw(int, float);
    extern void drawPrimaryEmitterList(void);
    extern void endCarTintDraw(void);
    extern void DrawList_ResetAndBeginMode2(int);
    extern void DrawList_SubmitTriangles(void *, int, void *, int);
    extern void DrawList_RestoreNormalMode(void);
    extern void UpdateMenuPreviewDrawState(void *);
    extern double cos(double), sin(double);
    struct CarUIModelRec *model = (struct CarUIModelRec *)arg0;
    struct Matrix original, adjusted;
    struct Vertex vertices[301];
    unsigned short indices[1350];
    char *vehicle;
    float groundY;
    int i, j;
    drawFullscreenQuad(-1);
    {
        struct Matrix *src = (struct Matrix *)DrawList_getCurrentMatrix();
        original.rot = src->rot;
        original.pos = src->pos;
    }
    ((double *)&adjusted)[0] = ((double *)&original)[0];
    ((double *)&adjusted)[1] = ((double *)&original)[1];
    ((double *)&adjusted)[2] = ((double *)&original)[2];
    ((double *)&adjusted)[3] = ((double *)&original)[3];
    ((unsigned int *)&adjusted)[8] = ((unsigned int *)&original)[8];
    ((double *)((char *)&adjusted + 0x24))[0] = ((double *)((char *)&original + 0x24))[0];
    ((unsigned int *)&adjusted)[11] = ((unsigned int *)&original)[11];
    adjusted.pos.v[1] *= -1.0f;
    vehicle = *(char **)((char *)model + 8);
    if (*(unsigned char *)vehicle) {
        float old = *(float *)(vehicle + 0x594);
        float tireRadius = GetWheelTireRadius(*(int *)(vehicle + 0x18));
        adjusted.pos.v[1] += (*(float *)(vehicle + 0x600) + (*(float *)(vehicle + 0x5c0) - old)) - tireRadius - 0.03f;
    }
    adjusted.rot.m[1] *= -1.0f;
    adjusted.rot.m[4] *= -1.0f;
    adjusted.rot.m[7] *= -1.0f;
    DrawList_loadMatrix(&adjusted);
    if (**(unsigned char **)((char *)model + 8)) {
        if (model->tinted) beginCarTintDraw(tint, scale);
        UpdateMenuPreviewDrawState(model->vehicle);
        if (model->tinted) { endCarTintDraw(); drawPrimaryEmitterList(); }
    }
    DrawList_loadMatrix(&original);
    drawFullscreenQuad(0x40ffffff);
    vehicle = *(char **)((char *)model + 8);
    if (*(unsigned char *)vehicle) groundY = *(float *)(vehicle + 0x600) - GetWheelTireRadius(*(int *)(vehicle + 0x18));
    else groundY = 0.0f;
    vertices[0].y = groundY;
    vertices[0].x = 0.0f;
    vertices[0].z = 0.0f;
    vertices[0].u = 0.0f;
    vertices[0].v = 0.0f;
    vertices[0].color = 0x20ffffff;
    {
        float step = 0.041887902f;
        for (i = 0; i < 150; i++) {
            float fi = (float)i;
            float x = 1.333f * (float)cos(fi * step);
            float z = 1.333f * (float)sin(fi * step);
            vertices[1 + i * 2].x = 2.5f * x;
            vertices[1 + i * 2].y = groundY;
            vertices[1 + i * 2].z = 2.5f * z;
            vertices[1 + i * 2].u = 1.333f * (2.5f * x);
            vertices[1 + i * 2].v = 1.333f * (2.5f * z);
            vertices[1 + i * 2].color = 0x20ffffff;
            vertices[2 + i * 2].x = 5.0f * x;
            vertices[2 + i * 2].y = groundY;
            vertices[2 + i * 2].z = 5.0f * z;
            vertices[2 + i * 2].u = 1.333f * (5.0f * x);
            vertices[2 + i * 2].v = 1.333f * (5.0f * z);
            vertices[2 + i * 2].color = 0x00ffffff;
        }
    }
    for (i = 0; i < 150; i++) {
        int idx = i * 9;
        indices[idx + 0] = 0;
        indices[idx + 1] = i * 2 + 1;
        indices[idx + 2] = i * 2 + 3;
        indices[idx + 3] = i * 2 + 1;
        indices[idx + 4] = i * 2 + 2;
        indices[idx + 5] = i * 2 + 3;
        indices[idx + 6] = i * 2 + 3;
        indices[idx + 7] = i * 2 + 2;
        indices[idx + 8] = i * 2 + 4;
        for (j = 0; j < 9; j++) {
            if (indices[idx + j] > 300) indices[idx + j] -= 300;
        }
    }
    DrawList_ResetAndBeginMode2(model->resId);
    DrawList_SubmitTriangles(vertices, 301, indices, 1350);
    DrawList_RestoreNormalMode();
}
#pragma pop

/* Light colours (packed RGB, alpha ignored) drawCarPreview gives the car
 * preview's light: the diffuse colour depends on the view mode (field
 * mode), the ambient colour is always the same warm white. */
#define UI_LIGHT_DIFFUSE_MODE1 0x00AAAAC8
#define UI_LIGHT_DIFFUSE_MODE0 0x00555766
#define UI_LIGHT_AMBIENT 0x00FFF5D9

/* Draw the car preview (caruimod) for one frame.
 *
 * Keeps the renderer's current 4x3 model matrix, picks up the view setup for
 * this model (the camera record of cameraIndex, or one built from the
 * vehicle), sets the projection, the light direction, intensity and colours
 * and a camera-relative basis, then places the loaded model (modelIndex,
 * "cc_back.mod") at the position of modelMtx.  It is drawn tinted and scaled
 * from level, or stretched 1% in Y, and every piece of renderer state is put
 * back before returning.
 */
/* Draw the car preview (caruimod) for one frame: save renderer state, set up the camera, projection and lights, place the model and wheels, apply tint/stretch, then restore all state. */ void drawCarPreview(struct CarUIModelRec *model) {

extern void *DrawList_getCurrentMatrix(void);          /* the current 4x3 model matrix */
extern void getUiCameraView(s32, void *);    /* copy a camera record by index */
extern void buildUiViewFromVehicle(void *, s32, s32); /* build the view setup instead */
extern float getFov(void);          /* current field of view */
extern void setCameraProjection(float, float, float); /* projection: near, far, fov */
extern void DrawList_loadMatrix(void *);         /* make a 4x3 matrix the current one */
extern void setGlobalDrawScalar(float);          /* light intensity */
extern void setDrawListColor(s32);            /* light diffuse colour */
extern void setLightAmbientColor(s32);            /* light ambient colour */
extern void buildCameraBasis(void *);         /* camera-relative orthonormal basis */
extern void applyViewBasisToRenderState(void *);
extern void updateCarPreviewWave(void *, float *, s32 *, float); /* level -> scale + colour */
extern void fn_80253CA4(void *, void *, float *, void *); /* the four wheels */
extern void drawCarPreviewMode1(void *, s32, float);
extern void MRModel_SetInstanceTransform(s32, void *);    /* set a model's transform */
extern void MRModel_SubmitInstanceAt(s32, void *, s32, s32); /* set a model's transform */
extern void fn_802AEB3C(void *);
extern void drawBracketedMaterialSetScene(void);
extern s32 DrawList_BeginAlphaOverlay(s32);             /* start drawing to the screen */
extern void DrawList_EndAlphaOverlay(void);           /* and show it */
extern u8 setViewRangeEnabled(u8);               /* global scale on/off, returns old */
extern s32 setModelColor(s32);             /* model colour, returns old */
extern void getViewScaleRange(float *, float *, float *); /* get global scale */
extern void setViewScaleRange(float, float, float);       /* set global scale */
extern void beginCarTintDraw(s32, float);     /* draw tinted and scaled */
extern void endCarTintDraw(void);           /* undo beginCarTintDraw */
extern void drawPrimaryEmitterList(void);
extern void *memset(void *, int, unsigned long);
extern u8 sCurrentUiView;      /* which view is being drawn (0 = plain UI) */
extern float lbl_80563AA0;   /* -0.3048f: how far a wheel offset may sink */
extern float lbl_80563A00, lbl_80563A04, lbl_80563A14, lbl_80563AA4, lbl_8055F334;
    u8 frame[0x160];
    s32 *currentMtx;
    s32 wheel;
    float fov;
    float scale;
    void *mtx;

    struct MtxWords9 { s32 v[9]; };
    struct MtxWords3 { s32 v[3]; };
    currentMtx = (s32 *)DrawList_getCurrentMatrix();
    *(struct MtxWords9 *)(frame + 0xB0) = *(struct MtxWords9 *)currentMtx;
    *(struct MtxWords3 *)(frame + 0xD4) = *(struct MtxWords3 *)(currentMtx + 9);

    if (sCurrentUiView != 0) {
        float *wheelOffsets = (float *)(frame + 0x120);
        getUiCameraView(model->cameraIndex, frame + 0xe0);
        for (wheel = 0; wheel < 4; wheel++) {
            wheelOffsets[wheel] = wheelOffsets[wheel] < lbl_80563AA0 ? wheelOffsets[wheel] : lbl_80563AA0;
        }
    } else {
        buildUiViewFromVehicle(frame + 0xe0, model->modelIndex, (s32)model->vehicle);
    }

    fov = getFov();
    setCameraProjection(lbl_80563A14 /* 1.0f */, lbl_80563A00 /* 2250.0f */, fov);
    DrawList_loadMatrix(model->modelMtx);
    fn_80253258();
    setGlobalDrawScalar(lbl_80563A14);
    if (model->mode == 1)
        setDrawListColor(UI_LIGHT_DIFFUSE_MODE1);
    else
        setDrawListColor(UI_LIGHT_DIFFUSE_MODE0);
    setLightAmbientColor(UI_LIGHT_AMBIENT);
    buildCameraBasis(frame + 0x80);
    applyViewBasisToRenderState(frame + 0x80);
    updateCarPreviewWave(&model->level, (float *)(frame + 0x4),
                (s32 *)frame, lbl_8055F334);

    if (*(u8 *)model->vehicle != 0)
        fn_80253CA4(model->vehicle, frame + 0xe0,
                    (float *)(frame + 0x120), frame + 0x130);

    if (model->mode == 1) {
        scale = *(float *)(frame + 0x4);
        drawCarPreviewMode1(model, *(s32 *)frame, scale);
    }

    if (model->modelIndex != -1) {
        mtx = frame + 0x50;
        *(float *)(frame + 0x50) = lbl_80563A14;
        *(float *)(frame + 0x54) = lbl_80563A04;
        *(float *)(frame + 0x58) = lbl_80563A04;
        *(float *)(frame + 0x5c) = lbl_80563A04;
        *(float *)(frame + 0x60) = lbl_80563A14;
        *(float *)(frame + 0x64) = lbl_80563A04;
        *(float *)(frame + 0x68) = lbl_80563A04;
        *(float *)(frame + 0x6c) = lbl_80563A04;
        *(float *)(frame + 0x70) = lbl_80563A14;
        *(float *)(frame + 0x74) = lbl_80563A04;
        *(float *)(frame + 0x78) = lbl_80563A04;
        *(float *)(frame + 0x7c) = lbl_80563A04;
        if (sCurrentUiView != 0) {
            *(float *)(frame + 0x74) = model->modelMtx[3][0];
            *(float *)(frame + 0x78) = model->modelMtx[3][1];
            *(float *)(frame + 0x7c) = model->modelMtx[3][2];
            MRModel_SetInstanceTransform(model->modelIndex, mtx);
        } else {
            MRModel_SubmitInstanceAt(model->modelIndex, mtx, 0, 1);
        }
    }

    if (sCurrentUiView != 0) {
        fn_802AEB3C(model->modelMtx);
        drawBracketedMaterialSetScene();
    }

    if (model->mode == 0 &&
        DrawList_BeginAlphaOverlay(0x50000000) != 0) {
        void *vehicle = model->vehicle;
        if (*(u8 *)vehicle != 0) drawCarPreviewVehicle(vehicle);
        DrawList_EndAlphaOverlay();
    }

    if (model->mode == 1)
        drawCarPreviewFourLightPasses(model);

    if (model->stretch != 0) {
        *(u8 *)(frame + 0x18) = setViewRangeEnabled(1);
        *(s32 *)(frame + 0x8) = setModelColor(0xFF000000);
        getViewScaleRange((float *)(frame + 0xc), (float *)(frame + 0x10),
                    (float *)(frame + 0x14));
        setViewScaleRange(lbl_80563A14, lbl_80563AA4 /* 1.01f */, lbl_80563A14);
    } else {
        memset(frame + 0x8, 0, 0x14);
    }

    if (model->tinted != 0 &&
        model->stretch == 0) {
        scale = *(float *)(frame + 0x4);
        beginCarTintDraw(*(s32 *)frame, scale);
    }

    {
        void *vehicle = model->vehicle;
        if (*(u8 *)vehicle != 0) UpdateMenuPreviewDrawState(vehicle);
    }

    if (model->tinted != 0 &&
        model->stretch == 0)
        endCarTintDraw();

    if (model->stretch != 0) {
        setModelColor(*(s32 *)(frame + 0x8));
        setViewScaleRange(*(float *)(frame + 0xc), *(float *)(frame + 0x10),
                    *(float *)(frame + 0x14));
        setViewRangeEnabled(*(u8 *)(frame + 0x18));
    }

    if (model->modelIndex != -1) {
        *(float *)(frame + 0x20) = lbl_80563A14;
        *(float *)(frame + 0x24) = lbl_80563A04;
        *(float *)(frame + 0x28) = lbl_80563A04;
        *(float *)(frame + 0x2c) = lbl_80563A04;
        *(float *)(frame + 0x30) = lbl_80563A14;
        *(float *)(frame + 0x34) = lbl_80563A04;
        *(float *)(frame + 0x38) = lbl_80563A04;
        *(float *)(frame + 0x3c) = lbl_80563A04;
        *(float *)(frame + 0x40) = lbl_80563A14;
        *(float *)(frame + 0x44) = lbl_80563A04;
        *(float *)(frame + 0x48) = lbl_80563A04;
        *(float *)(frame + 0x4c) = lbl_80563A04;
        MRModel_SubmitInstanceAt(model->modelIndex, frame + 0x20, 0, 2);
    }

    if (model->tinted != 0)
        drawPrimaryEmitterList();
    DrawList_loadMatrix(frame + 0xb0);
}
#pragma scheduling on


#pragma scheduling on
/* Stub getter: reports zero in this build, paired with the flag setters at 0x802571F8/0x80257204. */
/* Flag query that always reports false in this build (the ROM body is a bare `return 0`); pairs with setFlagEnabled/clearFlagEnabled, which write the flag byte at object+0x18. */ s32 enabledFlagQueryStub(void) { return 0; }

/* Set the object's boolean flag at offset 0x18 to true; clearFlagEnabled clears it. */
void setFlagEnabled(void *obj) { *(u8 *)((u8 *)obj + 0x18) = 1; }

/* Clear the boolean flag at offset 0x18 of the object to false (pairs with setFlagEnabled). */
void clearFlagEnabled(void *obj) { *(u8 *)((u8 *)obj + 0x18) = 0; }

/* No-op default callback, paired with the boolean-flag getter/setters at
 * 0x802571F0 (reports false), 0x802571F8 (set true) and 0x80257204 (set false);
 * intentionally does nothing in this build. */
/* No-op default callback paired with the flag getter/setters (enabledFlagQueryStub reports false; setFlagEnabled/clearFlagEnabled write obj+0x18); does nothing in this build. */ void noopUiFlagCallback(void) {}
/* fn_80255D3C (still open, 91.8%): the target addresses the two globals as small data
 * (`lbz r0, sCurrentUiView@sda21` and `li r4, sEmptyString@sda21`) while this source
 * declares them as plain `lbl_8055F330` / `lbl_8055C1C0` externs, so it emits
 * lis/addi pairs. lbl_8055F330 is a u8 (sCurrentUiView). Remaining diff after that:
 * prologue saves f29/f30/f31 with stfd+psq_st (frame 0x110) vs target stfd only
 * (frame 0x100), and the five GPR args land one register low (r25-r29 vs r26-r30). */
