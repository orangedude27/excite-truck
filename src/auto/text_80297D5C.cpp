extern "C" int operatorNew(int, const char*);
#include <types.h>
#include <math.h>
    /* forward declarations for functions used by fn_802988A4 */
    extern "C" void noopNoteTrackEntryCtor(void);
    extern "C" void* getNoteTrack(int);
    extern "C" void* fn_802988A4(void*);
    extern "C" void* constructBackfireMan(void*);
extern "C" int constructTorchFireMan(int);
extern "C" void* setupBoostFireEffects(void*);
extern "C" void* getSceneState(void);
extern "C" void registerCarCallback(void*);
extern "C" char lbl_80349408[];
extern "C" char lbl_803494A4[];
extern "C" char lbl_803494B8[];
extern "C" void clearTrackNoteFlags(void *);
extern "C" int resetBackfireMan(void *);
extern "C" void clearTorchFireCount(void *);
extern "C" void resetAnimationEntries(void *);
extern "C" void deactivateTexPatternSlots(void *);
extern "C" void noopRingFireUpdate(void);
extern "C" void initVehicleShadowState(void *);
extern "C" void resetBoostFireSlots(void *);

struct Fn80299A88Matrix { float v[9]; };
struct Fn8029A4B4Vec { float v[3]; };
struct Fn80299A88Frame { float temp[6]; Fn80299A88Matrix matrix, rotation; unsigned char config[0x90]; };

struct Entry {
    float f0, f4, f8, f12, f16, f20;
    char f24, f25;
    float f28;
};

struct XformData {
    float m[9];
    float t[3];
    char pad30[0xE8 - 0x30];
    float v0[3];
    char padF4[0x124 - 0xF4];
    float v1[3];
};

struct Locals {
    char pad0[0x58];  // sp8 at offset 0x58
    float sp8, spC, sp10, sp14, sp18, sp1C;
    float sp20, sp24, sp28, sp2C;
};
extern "C" void updateRaceEffectEntries(void*, int);
extern "C" u32 attrEngine;
extern "C" u32 lbl_8055CA98;
extern "C" u32 lbl_8055CA9C;
extern "C" float zeroConstantFloat;
extern "C" float minusOneConstant;
extern "C" void createEngineFireEffect(void*);
extern "C" void* createFXSequence(char*);
extern "C" int Event_RegisterHandler(void*, int);
extern "C" int clearExhaustTorchMan(void*);
extern "C" float lbl_805645C8;
extern "C" float lbl_805645E8;
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern "C" int torchFireManEventHandler(void*);

  extern "C" int getTrackCount(void);
  extern "C" void drawEffectSlotElements(void*, int);
  extern "C" void DrawList_ResetAndBeginMode2(int);
  extern "C" int beginDrawListPass(int);
  extern "C" void DrawList_endMeshPass(void);
  extern "C" void DrawList_RestoreNormalMode(void);
      extern "C" void* destroyRingFire(void*, void*);
    extern "C" unsigned int addRingFire(void*, unsigned int, float);
          extern "C" void emitEffectEntryFullSpread(void*, void*, float*, float);
      extern "C" void* getNoteTrack(int);
extern "C" void transformTwoPoints(int, int, void*);
  extern "C" void spawnMiscEffectSecondary(void*, float*);
      extern "C" void destroyEffect(void*);
    extern "C" void* destroyBoostFireEffects(void*, int);
    extern "C" int boostFireStartEventHandler(int*);
    extern "C" int sceneObjectMatchesName(void *, const char *);
    extern "C" void getModelEffectVector(void *, s32, const char *); // hidden sret buffer first; real signature: Vec3i getModelEffectVector(void **, s32, const char *) in text_802875B8_.c
    extern "C" void getModelFeatureVector(void *, s32, s32, void *); // hidden sret buffer first; real signature: Vec3i getModelFeatureVector(void **, s32, s32, const Vec3i &) in text_802875B8_.c
    extern "C" void* constructNewArray(void*, void(*)(), s32, s32, s32);
    extern "C" void* operatorNewArray(u32, void*);
  extern "C" int boostFireActivateEventHandler(int*);
  extern "C" int EventUnInstallHandler(void*);
  extern "C" void* destroyRingFireSet(void*, int);
  extern "C" void* destroyEffectDrawObject(void*, int);
  extern "C" void* destroyEffectSystem(void*, int);
  extern "C" void* destroyTorchFireMan(void*, int);
  extern "C" void* destroyBackfireMan(void*, int);
  extern "C" void* __dt__Q216J2DAnmTexPattern27J2DAnmTexPatternTIMGPointerFv_80298250(void*, int);
  extern "C" void fn_80128668(void*);
  extern "C" float readFrameTime(void);
    extern "C" void updateEffectSystemEntries(void*);
    extern "C" void destroyFlipBookHolder(void);
    extern "C" void freeNewArrayBlock(int);
  extern "C" void transformEffectEntryPosition(void*, void* = 0);
  extern "C" void releaseTextureRef(int);
  extern "C" void spawnTorchFireEffects(void*);
  extern "C" void updateEffectDrawFades(void* = 0);
    extern "C" void tickEmitterSlotPool(void *);
    extern "C" void updateRingFires(void*);
    extern "C" void animateRingFire(void *, void *, float);
    extern "C" void initRingFire(void *, void *, unsigned int, float);
    extern "C" char lbl_803494D0[];
    extern "C" void updateRingFires(void*);
    extern "C" void refreshVehicleShadow(void* = 0);
  extern void* gRingFireEffects;
  extern void* gTorchFireEffect;
  extern void* gEffectSystem;
  extern void* gTorchFireMan;
  extern void* gEffectDraw;
  extern void* gTexPatternSlots;
  extern void* gVehicleShadowState;
  extern void* gBackfireMan;
  extern void* gBoostFireEffects;
  extern "C" int drawExhaustTorchMan(int);
    extern "C" float getGameTimeSeconds(void);
  extern "C" int GetCarSnapshot(int);
  extern "C" int updateFXSequence(void*, float*, void*, float);
    extern "C" void updateEffectSystem(void*);
  extern "C" void tickBackfireManager(void*);
      extern "C" void drawEffectSlots(void*);
  extern "C" void updateEmitterSlot(void*, void*, float);
    extern "C" void retireEffectSlot(void*, int);
    extern "C" double mslSqrt(float);
  extern "C" float randFloatInRange(int, float, float);
    extern "C" void initEffectEntry(void*, unsigned int);
    extern "C" void addEffectEntry(void*, unsigned int, void*, void*, void*, short);
    extern float onePointZero;
    extern float minusOneConstant;
    extern float lbl_805645BC;
    extern float zeroConstantFloat;
    extern float lbl_80564594;
    extern float halfConstantFloat;
    extern float lbl_805645A0;
    extern float lbl_805645A4;
    extern float lbl_805645A8;
    extern float lbl_805645AC;
    extern float lbl_805645B0;
    extern float lbl_805645B4;
    extern float lbl_805645E0;
    __declspec(section ".data") extern float s_floatEpsilon;
    #pragma scheduling invalid_target
/* If square is the square of an integer 1..15, store its root through rootOut and return 1; otherwise return 0. */ extern "C" int integerSquareRoot(void *rootOut, int square) {
    /* If square is the square of an integer 1..15, store its root through rootOut and return 1; otherwise return 0. */
    int root;
    for (root = 1; root < 0x10; ++root) {
        if (root * root == square) {
            *(int *)rootOut = root;
            return 1;
        }
    }
    return 0;
}
    #pragma scheduling on
/* If value is a single set bit within bits 0-9, store its bit index through out and return 1; otherwise return 0. */
extern "C" int singleBitIndex(void *indexOut, int candidate) {
    int bit;
    for (bit = 0; bit < 10; bit++) {
        if ((1 << bit) == candidate) {
            *(int *)indexOut = bit;
            return 1;
        }
    }
    return 0;
}

/* Fill the spawn-argument block (emitter size 0xC0, colors, velocities, lifetimes) used to create the torch-fire particle effect. */ extern "C" void fillTorchFireEffectArgs(void *args) {
    struct Vec3 {
        float x, y, z;
        Vec3(float a, float b, float c) : x(a), y(b), z(c) {}
    };
    *(int *)((char *)args + 0x04) = 0xC0;
    *(float *)((char *)args + 0x08) = 1.0f;
    *(float *)((char *)args + 0x0C) = 0.25f;
    *(int *)((char *)args + 0x00) = 1;
    *(Vec3 *)((char *)args + 0x10) = Vec3(0.5f, 0.25f, 0.5f);
    *(Vec3 *)((char *)args + 0x1C) = Vec3(1.0f, 1.0f, 1.0f);
    *(float *)((char *)args + 0x28) = 0.0f;
    *(float *)((char *)args + 0x30) = -0.05f;
    *(float *)((char *)args + 0x50) = 1.0f;
    *(float *)((char *)args + 0x54) = 1.25f;
    *(float *)((char *)args + 0x58) = -3.0f;
    *(float *)((char *)args + 0x5C) = 3.0f;
    *(float *)((char *)args + 0x60) = *(float *)((char *)args + 0x68) = *(float *)((char *)args + 0x70) = -0.4f;
    *(float *)((char *)args + 0x64) = *(float *)((char *)args + 0x6C) = *(float *)((char *)args + 0x74) = 0.6f;
    *(float *)((char *)args + 0x80) = 1.0f;
    *(int *)((char *)args + 0x84) = 0x40;
    *(unsigned char *)((char *)args + 0x88) = 1;
    *(int *)((char *)args + 0x44) = 2;
    *(unsigned char *)((char *)args + 0x89) = 1;
}

    extern "C" void* clearEffectArgs(void*);
    extern "C" void fillTorchFireEffectArgs(void*);
    extern "C" void* createParticleEffect(void*, void*, void*);
    extern "C" char sTorchFireEffectName[];
    extern void* gEffectTextureRef;
/* Create the "torch fire" effect instance and store its handle. */
/* Create the singleton torch-fire particle effect and store its handle in gTorchFireEffect. */ extern "C" void createTorchFireEffectInstance(void) {
    char effectInitData[0x98];
    clearEffectArgs(effectInitData);
    fillTorchFireEffectArgs(effectInitData);
    gTorchFireEffect = createParticleEffect(effectInitData, sTorchFireEffectName, gEffectTextureRef);
}

/* Empty placeholder in the subsystem init sequence (initTransientWorldSystems); does nothing in this build. */ extern "C" void emptyInitStub(void) {
    /* Empty placeholder in the subsystem init sequence (initTransientWorldSystems); no work to do. */
}

#pragma dont_inline on
/* Initialize race visual/effect subsystems and register the per-frame callback. */
/* Create the race effect subsystems (track effect system, BackfireMan, torch-fire man, boost-fire effects), optionally the scene torch fire, and register the per-frame car callback. */ extern "C" void createRaceEffects(void) {
    char *effectNames = lbl_80349408;
    int obj;

    obj = operatorNew(0xC, effectNames + 0x54);
    if (obj != 0) {
        obj = (int)fn_802988A4((void *)obj);
    }
    gEffectSystem = (void *)obj;

    obj = operatorNew(0xA4, effectNames + 0x64);
    if (obj != 0) {
        obj = (int)constructBackfireMan((void *)obj);
    }
    gBackfireMan = (void *)obj;

    obj = operatorNew(0xA8, effectNames + 0x70);
    if (obj != 0) {
        obj = constructTorchFireMan(obj);
    }
    gTorchFireMan = (void *)obj;

    obj = operatorNew(0x164, effectNames + 0x80);
    if (obj != 0) {
        obj = (int)setupBoostFireEffects((void *)obj);
    }
    gBoostFireEffects = (void *)obj;

    if ((unsigned int)(*(unsigned int *)((char *)getSceneState() + 4) - 0x00180000) == 0x201) {
        createTorchFireEffectInstance();
    } else {
        gTorchFireEffect = 0;
    }

    registerCarCallback((void *)updateRaceEffectEntries);
}
#pragma dont_inline reset
extern "C" void destroyRaceEffects(void) {
    /* Destroy every race visual/effect subsystem object created by createRaceEffects
       and clear the global pointers. */
    if (gTorchFireEffect) { destroyEffect(gTorchFireEffect); gTorchFireEffect = 0; }
    if (gBoostFireEffects) { destroyBoostFireEffects(gBoostFireEffects, 1); gBoostFireEffects = 0; }
    if (gVehicleShadowState) { if (gVehicleShadowState) fn_80128668(gVehicleShadowState); gVehicleShadowState = 0; }
    if (gRingFireEffects) { destroyRingFireSet(gRingFireEffects, 1); gRingFireEffects = 0; }
    if (gEffectDraw) { destroyEffectDrawObject(gEffectDraw, 1); gEffectDraw = 0; }
    if (gTexPatternSlots) { __dt__Q216J2DAnmTexPattern27J2DAnmTexPatternTIMGPointerFv_80298250(gTexPatternSlots, 1); gTexPatternSlots = 0; }
    destroyTorchFireMan(gTorchFireMan, 1); gTorchFireMan = 0;
    destroyBackfireMan(gBackfireMan, 1); gBackfireMan = 0;
    destroyEffectSystem(gEffectSystem, 1); gEffectSystem = 0;
}

/* Tick/update several global subsystems (driving their per-frame handlers) and, if allocated, run cleanup handlers on the remaining subsystem objects. */
/* Per-frame tick of the race effect subsystems: update the effect/backfire/torch managers, then reset each optional effect object that has been allocated. */ extern "C" void updateEffectSubsystems(void) {
    clearTrackNoteFlags(gEffectSystem);
    resetBackfireMan(gBackfireMan);
    clearTorchFireCount(gTorchFireMan);
    if (gEffectDraw != 0) {
        resetAnimationEntries(gEffectDraw);
    }
    if (gTexPatternSlots != 0) {
        deactivateTexPatternSlots(gTexPatternSlots);
    }
    if (gRingFireEffects != 0) {
        ((void (*)(void *))noopRingFireUpdate)(gRingFireEffects);
    }
    if (gVehicleShadowState != 0) {
        initVehicleShadowState(gVehicleShadowState);
    }
    if (gBoostFireEffects != 0) {
        resetBoostFireSlots(gBoostFireEffects);
    }
}

// Per-frame tick of the race visual/effect and backfire systems, then draw the
// active effect slots when the effect draw-list object exists.
/* Per-frame tick of the race effect and backfire systems, then draw the active effect slots when the effect draw-list object exists. */ extern "C" void tickRaceEffects(void) {
    updateEffectSystem(gEffectSystem);
    tickBackfireManager(gBackfireMan);
    void* effects = gEffectDraw;
    if (effects != 0) {
        ((void (*)(void*))drawEffectSlots)(effects);
    }
}

/* Per-frame race effect update: only when the frame delta is non-negligible, tick the effect system entries, torch fires, effect draw fades, emitter slots, ring fires and vehicle shadows. */ /* Per-frame tick of the race effect subsystems (effect system, torch fire, effect draw list, tex-pattern slots, ring fires, vehicle shadow), skipped when the frame delta is ~0. */ extern "C" void updateRaceEffectSubsystems(void) {
    /* Run per-frame updates for several global subsystems when the global time delta is non-zero. */
    float timeDelta = readFrameTime();
    if (!((float)__fabs((double)timeDelta) <= s_floatEpsilon)) {
        updateEffectSystemEntries(gEffectSystem);
        spawnTorchFireEffects(gTorchFireMan);
        if (gEffectDraw != 0) updateEffectDrawFades(gEffectDraw);
        if (gTexPatternSlots != 0) tickEmitterSlotPool(gTexPatternSlots);
        if (gRingFireEffects != 0) updateRingFires(gRingFireEffects);
        if (gVehicleShadowState != 0) refreshVehicleShadow(gVehicleShadowState);
    }
}

/* Add a ring-fire effect to the global set: transform is a pointer to the source
 * orientation matrix, scale controls how many rings the effect emits. */
extern "C" void* addGlobalRingFire(unsigned int matrix, float scale) {
    /* Registers a ring-fire effect in the global set; matrix points to the source orientation matrix. */
    return (void*)addRingFire(gRingFireEffects, matrix, scale);
}

extern "C" void spawnTorchFireEffect(void* emitter) {
    /* Spawn the torch-fire effect (gTorchFireEffect) at the emitter around base
     * position {0,1,0}, and pass the same vector to the secondary effect emitter. */
    #pragma scheduling invalid_target
    float zero = 0.0f;
    float one = 1.0f;
    volatile float basePos[3];
    basePos[0] = zero;
    basePos[1] = one;
    basePos[2] = zero;
    emitEffectEntryFullSpread(gTorchFireEffect, emitter, (float *)basePos, 0.0f);
    spawnMiscEffectSecondary(emitter, (float *)basePos);
}

/* Destructor for J2DAnmTexPatternTIMGPointer: releases the owned resource at +0xB0
 * and, if shouldDelete is positive, frees this object. Returns this. */
void *__dt__Q216J2DAnmTexPattern27J2DAnmTexPatternTIMGPointerFv_80298250(void *self, int shouldDelete) {
    if (self != 0) {
        destroyEffect(*(void **)((char *)self + 0xB0));
        if (shouldDelete > 0) {
            fn_80128668(self);
        }
    }
    return self;
}

/* Clears the active flag of all four 0x2C-byte slots in this texture-pattern pool (+0x28 + i*0x2C). */ extern "C" void deactivateTexPatternSlots(void *texPattern) {
    /* Deactivate all four 0x2C-byte slots of this J2DAnmTexPatternTIMGPointer's
       pool by clearing each slot's active flag byte (at +0x28 + i*0x2C). */
    *(unsigned char *)((unsigned char *)texPattern + 0x28) = 0;
    *(unsigned char *)((unsigned char *)texPattern + 0x54) = 0;
    *(unsigned char *)((unsigned char *)texPattern + 0x80) = 0;
    *(unsigned char *)((unsigned char *)texPattern + 0xAC) = 0;
}

  extern "C" void updateEffectSystem(void*);
  extern "C" void tickBackfireManager(void*);
    extern "C" void drawEffectSlots(void*);
extern void* gBackfireMan;
extern "C" void updateEmitterSlot(void*, void*, float);
/* Updates each active (+0x28 != 0) 0x2C-byte slot in the 4-slot pool for the current frame delta time. */
extern "C" void tickEmitterSlotPool(void *slotPool) {
    float deltaTime = readFrameTime();
    void *slot = slotPool;
    int i = 0;
    do {
        if (*(unsigned char *)((char *)slot + 0x28) != 0) {
            updateEmitterSlot(slotPool, slot, deltaTime);
        }
        i += 1;
        slot = (char *)slot + 0x2c;
    } while (i < 4);
}

extern "C" void *findFreeShadowSlot(void *);
extern "C" int buildShadowQuad(void *, void *, void *, void *, void *, void *);
extern "C" void addEffectEntry(void *, unsigned int, void *, void *, void *, short);
extern void *gEffectDraw;
#pragma push
#pragma use_lmw_stmw off
extern "C" int allocateShadowSlot(void *slotPool, void *centre, void *xEdge, void *zEdge, short angle, float value) {
    /* Reserve a shadow slot for a vehicle's world-space quad (centre plus two edge
       vectors): find a free 0x2C-byte slot in the pool, build the quad in it
       (buildShadowQuad), store `value` at +0x24, mark the slot in use (+0x28), add
       the matching entry to the effect draw list and return the slot
       index, or -1 if no slot is free or the quad fails to build. */
    register int slotIndex;
    short localAngle = angle;
    void *slot = findFreeShadowSlot(slotPool);
    if (slot == 0 || buildShadowQuad(slotPool, slot, centre, xEdge, zEdge, &localAngle) == 0) {
        return -1;
    }
    *(float *)((char *)slot + 0x24) = value;
    *(char *)((char *)slot + 0x28) = 1;
    slotIndex = ((char *)slot - (char *)slotPool) / 44;
    addEffectEntry(gEffectDraw, slotIndex, slot, (char *)slot + 0xC, (char *)slot + 0x18, localAngle);
    return slotIndex;
}

/* Retires a 0x2C-byte pool slot: resets its gEffectDraw entry and clears the slot's in-use flag at +0x28. */ extern "C" void retireEffectSlot(void *slotPool, int slotIndex) {
    /* Clear the given indexed slot entry and reset its associated record in the shared state. */
    initEffectEntry(gEffectDraw, slotIndex);
    *(char *)((char *)slotPool + slotIndex * 0x2c + 0x28) = 0;
}

#pragma pop
extern "C" int buildShadowQuad(void*, void*, void*, void*, void*, void*);
extern "C" void initEffectEntry(void*, unsigned int);
extern "C" void addEffectEntry(void*, unsigned int, void*, void*, void*, short);
/* Build an item from the base entry at index and, if validation succeeds, register it. */
/* Build a shadow quad at outBase + index*0x2C and, if it validates, register an effect entry for it. */ extern "C" void createShadowEffect(int outBase, int index, void* basePoint, void* delta1, void* delta2, short angle) {
    short angleCopy = angle;
    int quad = outBase + index * 0x2c;
    if (buildShadowQuad((void*)outBase, (void*)quad, basePoint, delta1, delta2, &angleCopy) != 0) {
        initEffectEntry(gEffectDraw, index);
        addEffectEntry(gEffectDraw, index, (void*)quad, (void*)(quad + 0xc), (void*)(quad + 0x18), angleCopy);
    }
}

struct Vec3f { float x, y, z; };
extern "C" void noopTerrainChunkScaleHook(int, int);
extern "C" void noopTerrainChunkHook(void);
extern "C" int probeGroundSurface(void*, float*);
extern "C" float PSVECDotProduct(const float*, const float*);
extern "C" double fabs(double);
extern int lbl_8055CA70;
extern int lbl_8055CA7C;
#pragma push
#pragma processor 750
#pragma scheduling reset
extern "C" int buildShadowQuad(void* unused, void* arg1, void* arg2, void* arg3, void* arg4, void* ctx) {
    float* out = (float*)arg1;
    float* base = (float*)arg2;
    float* d1 = (float*)arg3;
    float* d2 = (float*)arg4;
    float p0[3];
    float p1[3];
    float p2[3];
    float e1[3];
    float e2[3];
    float l2;
    float a0, a1, a2, b0, b1, b2;

    int x = ((const int*)base)[0];
    int y = ((const int*)base)[1];
    int z = ((const int*)base)[2];
    ((int*)p0)[1] = y;
    ((int*)p0)[0] = x;
    a1 = p0[1] + d1[1];
    a0 = p0[0] + d1[0];
    b0 = p0[0] + d2[0];
    b1 = p0[1] + d2[1];
    ((int*)p0)[2] = z;
    a2 = p0[2] + d1[2];
    b2 = p0[2] + d2[2];
    p1[0] = a0; p1[1] = a1; p1[2] = a2;
    p2[0] = b0; p2[1] = b1; p2[2] = b2;
    noopTerrainChunkScaleHook(lbl_8055CA70, lbl_8055CA7C);
    if (probeGroundSurface(ctx, p0) == 0 || probeGroundSurface(ctx, p1) == 0 || probeGroundSurface(ctx, p2) == 0) {
        noopTerrainChunkHook();
        return 0;
    }
    noopTerrainChunkHook();
    e1[0] = p1[0] - p0[0]; e1[1] = p1[1] - p0[1]; e1[2] = p1[2] - p0[2];
    e2[0] = p2[0] - p0[0]; e2[1] = p2[1] - p0[1]; e2[2] = p2[2] - p0[2];
    if ((float)fabs(PSVECDotProduct(e1, e1)) <= s_floatEpsilon || (float)fabs(PSVECDotProduct(e2, e2)) <= s_floatEpsilon) {
        return 0;
    }
    out[0] = p0[0]; out[1] = p0[1]; out[2] = p0[2];
    l2 = PSVECDotProduct(e2, e2);
    if (PSVECDotProduct(e1, e1) > l2) {
        out[3] = e1[0]; out[4] = e1[1]; out[5] = e1[2];
        out[6] = e2[0]; out[7] = e2[1]; out[8] = e2[2];
    } else {
        out[3] = e2[0]; out[4] = e2[1]; out[5] = e2[2];
        out[6] = e1[0]; out[7] = e1[1]; out[8] = e1[2];
    }
    return 1;
}
#pragma pop

#pragma push
#pragma processor 750
/* Per-frame update of one active 0x2C-byte slot in the four-slot pool managed
 * by tickEmitterSlotPool: retire the slot once its remaining lifetime is shorter than
 * deltaTime, otherwise age it and emit a particle at a position scattered
 * randomly inside the disc spanned by the slot's two direction vectors. */
/* Advance one timed emitter slot: retire it when its remaining lifetime is under deltaTime, else age it and spawn a particle scattered inside the disc spanned by its two direction vectors. */ extern "C" void updateEmitterSlot(void *slotPool, void *slot, float deltaTime) {
    char *slotRec = (char *)slot;
    float timeLeft = *(float *)(slotRec + 0x24);
    if (deltaTime > timeLeft) {
        int slotIndex = ((int)slot - (int)slotPool) / 0x2C;
        ((void (*)(void *, int))retireEffectSlot)(slotPool, slotIndex);
        return;
    }
    *(float *)(slotRec + 0x24) = timeLeft - deltaTime;
    float dirA = randFloatInRange(0, -1.0f, 1.0f);
    float dirASq = dirA * dirA;
    float discRadius = (float)mslSqrt(1.0f - dirASq);
    float dirB = randFloatInRange(0, -discRadius, discRadius);
    volatile float zeroVec[3];
    volatile float spawnPos[3];
    float zero = 0.0f;
    zeroVec[0] = zero;
    zeroVec[1] = zero;
    zeroVec[2] = zero;
    float baseX = *(float *)(slotRec + 0x00) + *(float *)(slotRec + 0x0C) * dirA;
    spawnPos[0] = baseX;
    float baseY = *(float *)(slotRec + 0x04) + *(float *)(slotRec + 0x10) * dirA;
    spawnPos[1] = baseY;
    float baseZ = *(float *)(slotRec + 0x08) + *(float *)(slotRec + 0x14) * dirA;
    spawnPos[2] = baseZ;
    float finalX = baseX + *(float *)(slotRec + 0x18) * dirB;
    spawnPos[0] = finalX;
    float finalY = baseY + *(float *)(slotRec + 0x1C) * dirB;
    spawnPos[1] = finalY;
    float velBZ = *(float *)(slotRec + 0x20);
    float velBZScaled = velBZ * dirB;
    spawnPos[1] = finalY + lbl_805645BC;
    float finalZ = baseZ + velBZScaled;
    spawnPos[2] = finalZ;
    ((void (*)(void *, float *, float *, float, float, float, float, float))emitEffectEntryFullSpread)(
        *(void **)((char *)slotPool + 0xB0), (float *)spawnPos, (float *)zeroVec, velBZScaled, velBZ, baseZ, baseY, baseX);
    spawnMiscEffectSecondary((float *)spawnPos, (float *)zeroVec);
}
#pragma pop

#define SHADOW_SLOT_STRIDE 0x2C   /* bytes per shadow slot */
#define SHADOW_SLOT_COUNT  4      /* slots in the pool */
#define SHADOW_SLOT_IN_USE 0x28   /* byte offset of the in-use flag */
/* Find the first free slot in the fixed four-slot shadow pool; a slot is free when
   its in-use byte is clear. Returns the slot address, or NULL when all are in use. */
/* Find the first free slot in the fixed four-slot shadow pool; a slot is free when its in-use byte is clear. Returns the slot address, or NULL when all are in use. */ extern "C" void* findFreeShadowSlot(void* slotPool) {
    char* slot = (char*)slotPool;
    int slotIndex = 0;
    while (slotIndex < SHADOW_SLOT_COUNT) {
        if (*(unsigned char*)(slot + SHADOW_SLOT_IN_USE) == 0) {
            return (char*)slotPool + slotIndex * SHADOW_SLOT_STRIDE;
        }
        slot += SHADOW_SLOT_STRIDE;
        slotIndex++;
    }
    return 0;
}
#undef SHADOW_SLOT_STRIDE
#undef SHADOW_SLOT_COUNT
#undef SHADOW_SLOT_IN_USE

extern "C" void drawNoteSprites(void *);
extern "C" void fn_8029B824(void *);
extern "C" float setFloatStateStub(float);
extern float lbl_80564618;
/* No-op element callback passed to constructNewArray when fn_802988A4 builds its
   table of 0x20-byte entries; releasing an element needs no extra work. */
/* Empty per-element constructor: constructNewArray calls it for each 0x20-byte note-track effect entry built by fn_802988A4, but every field of an entry is filled in per track afterwards, so there is nothing to initialize. */ extern "C" void noopNoteTrackEntryCtor(void) {
}

extern "C" void* destroyEffectSystem(void* self, int shouldDelete) {
    /* Deleting destructor of the note-track effect system object: release the FX
       sequence at +8, the engine-fire particle effect at +4 and the per-track entry table at
       +0 (whose data sits 0x10 past the array-block header), then free the object itself. */
    if (self != 0) {
        void **owned = (void **)self;
        if (owned[2] != 0) {
            ((void (*)(void *))destroyFlipBookHolder)(owned[2]);
            owned[2] = 0;
        }
        destroyEffect(owned[1]);
        if (owned[0] != 0) freeNewArrayBlock((int)owned[0] - 0x10);
        owned[0] = 0;
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}

/* Clear the per-entry active flag (byte 0x19) of every track-note entry in the effect system's 0x20-byte entry table. */ extern "C" void clearTrackNoteFlags(void* system) {
    /* Clear byte 0x19 in each 0x20-byte entry of the table pointed to by *arg0. */
    int offset = 0;
    int i = 0;
    while (i < getTrackCount()) {
        i++;
        {
            char* base = (char*)*(void**)system;
            *(unsigned char*)(base + offset + 0x19) = 0;
            offset += 0x20;
        }
    }
}

#pragma scheduling invalid_target
/* Applies per-entry processing (transformEffectEntryPosition) to each 0x20-byte entry in the
 * container's array whose active flag at offset 0x19 is set. */
/* For each 0x20-byte entry in the effect container's array, apply transformEffectEntryPosition to entries whose active flag at offset 0x19 is set. */ extern "C" void updateEffectSystemEntries(void* container) {
    int byteOffset = 0;
    int entryIndex = 0;
    while (entryIndex < getTrackCount()) {
        char* entry = (char*)*(void**)container + byteOffset;
        if ((unsigned char)entry[0x19] != 0) {
            transformEffectEntryPosition(container, entry);
        }
        byteOffset += 0x20;
        entryIndex++;
    }
}
#pragma scheduling on
static inline void XformRot3(const float *m, const float *src, float *dst) {
    if (dst == src) {
        float x, y, z;
        float m10, m11, m12, m00, m01, m02, m20, m21, m22;
        m10 = m[3]; m11 = m[4]; m12 = m[5]; m00 = m[0]; m01 = m[1]; m02 = m[2]; m20 = m[6]; m21 = m[7]; m22 = m[8];
        x = src[0]; y = src[1]; z = src[2];
        dst[0] = z * m20 + (x * m00 + y * m10);
        dst[1] = z * m21 + (x * m01 + y * m11);
        dst[2] = z * m22 + (x * m02 + y * m12);
    } else {
        float m10, m00, m20, m01, m11, m21, m02, m12, m22;
        m10 = m[3]; m00 = m[0]; m20 = m[6];
        dst[0] = src[2] * m20 + (src[0] * m00 + src[1] * m10);
        m11 = m[4]; m01 = m[1]; m21 = m[7];
        dst[1] = src[2] * m21 + (src[0] * m01 + src[1] * m11);
        m12 = m[5]; m02 = m[2]; m22 = m[8];
        dst[2] = src[2] * m22 + (src[0] * m02 + src[1] * m12);
    }
}
typedef struct XformVec { float x, y, z; } XformVec;
static inline void XformPoint(const float *m, XformVec *dst, const XformVec *src) {
    if (dst == src) {
        float x, y, z;
        float m10, m11, m12, m00, m01, m02, m20, m21, m22;
        m10 = m[3]; m11 = m[4]; m12 = m[5]; m00 = m[0]; m01 = m[1]; m02 = m[2]; m20 = m[6]; m21 = m[7]; m22 = m[8];
        x = src->x; y = src->y; z = src->z;
        dst->x = z * m20 + (x * m00 + y * m10);
        dst->y = z * m21 + (x * m01 + y * m11);
        dst->z = z * m22 + (x * m02 + y * m12);
    } else {
        float m10, m00, m20, m01, m11, m21, m02, m12, m22;
        m10 = m[3]; m00 = m[0]; m20 = m[6];
        dst->x = src->z * m20 + (src->x * m00 + src->y * m10);
        m11 = m[4]; m01 = m[1]; m21 = m[7];
        dst->y = src->z * m21 + (src->x * m01 + src->y * m11);
        m12 = m[5]; m02 = m[2]; m22 = m[8];
        dst->z = src->z * m22 + (src->x * m02 + src->y * m12);
    }
    dst->x += m[9];
    dst->y += m[10];
    dst->z += m[11];
}
#pragma push
#pragma processor 750
extern "C" void updateEffectSystem(void *system) {
    /* For each car slot with a live effect (remaining time > 0), transform the slot's
       position by the car's snapshot matrix and advance the car's FX sequence; when the
       sequence has ended, mark the slot finished (-1). */
    float out[3];
    float time;
    int offset;
    int index;
    time = getGameTimeSeconds();
    index = 0;
    offset = 0;
    goto test;
    do {
        char *items = *(char **)system;
        if (*(float *)(items + offset + 0x1C) > 0.0f) {
            const float *matrix = (const float *)GetCarSnapshot(index);
            float *pos = (float *)(*(char **)system + offset);
            if (out == pos) {
                float x, y, z;
                float m00, m10, m20, m01, m11, m21, m02, m12, m22;
                m10 = matrix[3]; m11 = matrix[4]; m12 = matrix[5];
                m00 = matrix[0]; m01 = matrix[1]; m02 = matrix[2];
                m20 = matrix[6]; m21 = matrix[7]; m22 = matrix[8];
                x = pos[0]; y = pos[1]; z = pos[2];
                out[0] = z * m20 + (x * m00 + y * m10);
                out[1] = z * m21 + (x * m01 + y * m11);
                out[2] = z * m22 + (x * m02 + y * m12);
            } else {
                float m00, m01, m02, m10, m11, m12, m20, m21, m22;
                m10 = matrix[3]; m00 = matrix[0]; m20 = matrix[6];
                out[0] = pos[2] * m20 + (pos[0] * m00 + pos[1] * m10);
                m11 = matrix[4]; m01 = matrix[1]; m21 = matrix[7];
                out[1] = pos[2] * m21 + (pos[0] * m01 + pos[1] * m11);
                m12 = matrix[5]; m02 = matrix[2]; m22 = matrix[8];
                out[2] = pos[2] * m22 + (pos[0] * m02 + pos[1] * m12);
            }
            out[0] += matrix[9];
            out[1] += matrix[10];
            out[2] += matrix[11];
            pos = (float *)(*(char **)system + offset);
            if (updateFXSequence(*(void **)((char *)system + 8), out, pos, time - pos[7]) == 0) {
                *(float *)(*(char **)system + offset + 0x1C) = -1.0f;
            }
        }
        offset += 0x20;
        index++;
test:;
    } while (index < getTrackCount());
}
#pragma pop
/* Switch one entry of the race effect container on or off.  entryIndex picks the
 * 0x20-byte entry out of the container's array (the same index the object pool
 * uses), and nothing happens at all while `enabled` matches the entry's active
 * flag at +0x19.  Switching an entry off only clears that flag; switching it on
 * stamps the current time at +0x1C and works out where the entry's local position
 * sits in the world through its object's pose. */
extern "C" void setRaceEffectEntryEnabled(void *container, void *entryIndex, int enabled) {
#define kActiveFlag 0x19 /* entry is emitting while set */
#define kStartTime  0x1C /* when the entry was switched on */
    int byteOffset = (int)entryIndex << 5;
    char *entry = *(char **)container + byteOffset;
    if ((unsigned)enabled != (unsigned)(unsigned char)entry[kActiveFlag]) {
        if (enabled != 0) {
            float currentTime = getGameTimeSeconds();
            char *entryStamped = *(char **)container + byteOffset;
            *(float *)(entryStamped + kStartTime) = currentTime;
            float *objectPose = (float *)((void *(*)(int, void *))GetCarSnapshot)((int)entryIndex, (void *)entryStamped);
            float *local = (float *)(*(char **)container + byteOffset);
            float worldPos[3];
            /* The rotation below is the game's shared pose transform, which copes
             * with source and destination being the same buffer.  The destination
             * here is this scratch array, so the plain path is the one taken. */
            if (worldPos == local) {
                float x, y, z;
                float m00, m10, m20, m01, m11, m21, m02, m12, m22;
                m10 = objectPose[3]; m11 = objectPose[4]; m12 = objectPose[5];
                m00 = objectPose[0]; m01 = objectPose[1]; m02 = objectPose[2];
                m20 = objectPose[6]; m21 = objectPose[7]; m22 = objectPose[8];
                x = local[0]; y = local[1]; z = local[2];
                worldPos[0] = z * m20 + (x * m00 + y * m10);
                worldPos[1] = z * m21 + (x * m01 + y * m11);
                worldPos[2] = z * m22 + (x * m02 + y * m12);
            } else {
                float m00, m01, m02, m10, m11, m12, m20, m21, m22;
                m10 = objectPose[3]; m00 = objectPose[0]; m20 = objectPose[6];
                worldPos[0] = local[2] * m20 + (local[0] * m00 + local[1] * m10);
                m11 = objectPose[4]; m01 = objectPose[1]; m21 = objectPose[7];
                worldPos[1] = local[2] * m21 + (local[0] * m01 + local[1] * m11);
                m12 = objectPose[5]; m02 = objectPose[2]; m22 = objectPose[8];
                worldPos[2] = local[2] * m22 + (local[0] * m02 + local[1] * m12);
            }
            worldPos[0] += objectPose[9];
            worldPos[1] += objectPose[10];
            worldPos[2] += objectPose[11];
        }
        char *target = *(char **)container + byteOffset;
        target[kActiveFlag] = (char)enabled;
    }
#undef kActiveFlag
#undef kStartTime
}

#pragma push
#pragma processor 750
/* Transform an effect entry's local position by its object's pose and jitter, then emit the world position. */ void transformEffectEntryPosition(void *container, void *entry) {
    typedef void (*EmitPointFn)(void *emitter, float *position, float *basePosition);
    /* Transform an active effect entry's local position by its object's pose (column-major
     * 3x3 rotation, translation), add per-axis random jitter, then emit the world position. */
    float *pose = (float *)GetCarSnapshot(((char *)entry - *(char **)container) / 32);
    float *local = (float *)entry;
    float worldPos[3];

    if (worldPos == local) {
        float x, y, z;
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = pose[3];
        y = local[1];
        m11 = pose[4]; m12 = pose[5];
        m00 = pose[0];
        x = local[0];
        m01 = pose[1]; m02 = pose[2];
        m20 = pose[6];
        z = local[2];
        m21 = pose[7]; m22 = pose[8];
        worldPos[0] = z * m20 + (x * m00 + y * m10);
        worldPos[1] = z * m21 + (x * m01 + y * m11);
        worldPos[2] = z * m22 + (x * m02 + y * m12);
    } else {
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = pose[3]; m00 = pose[0]; m20 = pose[6];
        worldPos[0] = local[2] * m20 + (local[0] * m00 + local[1] * m10);
        m11 = pose[4]; m01 = pose[1]; m21 = pose[7];
        worldPos[1] = local[2] * m21 + (local[0] * m01 + local[1] * m11);
        m12 = pose[5]; m02 = pose[2]; m22 = pose[8];
        worldPos[2] = local[2] * m22 + (local[0] * m02 + local[1] * m12);
    }
    worldPos[0] += pose[9];
    worldPos[1] += pose[10];
    worldPos[2] += pose[11];
    worldPos[0] += randFloatInRange(0, -local[3], local[3]);
    worldPos[1] += randFloatInRange(0, -local[4], local[4]);
    worldPos[2] += randFloatInRange(0, -local[5], local[5]);
    ((EmitPointFn)emitEffectEntryFullSpread)(*(void **)((char *)container + 4), worldPos, pose + 13);
}
#pragma pop

extern "C" char lbl_803494C4[];
extern float lbl_805645D4;
extern float lbl_805645CC;
extern float lbl_805645D0;
extern "C" void createEngineFireEffect(void *effectGroup) {
    /* Build the "engine fire" particle-emitter settings and store the created effect
       handle in effectGroup.  clearEffectArgs zeroes the 0x8C bytes starting at `type`;
       the six words before it are scratch the builder leaves behind. */
    struct EffectDesc {
        float f00, f04, f08;   /* 0x00 */
        float f0C, f10, f14;   /* 0x0C */
        s32 type;             /* 0x18: effect kind */
        s32 maxEntries;       /* 0x1C */
        float life;           /* 0x20 */
        float phaseStep;      /* 0x24 */
        float spawnRadiusX;   /* 0x28 */
        float spawnHeight;    /* 0x2C */
        float spawnRadiusZ;   /* 0x30 */
        float spreadX;        /* 0x34 */
        float spreadY;        /* 0x38 */
        float spreadZ;        /* 0x3C */
        float spawnScale;     /* 0x40 */
        char pad44[4];
        float gravity;        /* 0x48 */
        float drag;           /* 0x4C */
        char pad50[12];
        s32 priority;         /* 0x5C */
        char pad60[8];
        float sizeSpeed;      /* 0x68 */
        float size;           /* 0x6C */
        float alphaFade;      /* 0x70 */
        float alpha;          /* 0x74 */
        float blueFade;       /* 0x78 */
        float blue;           /* 0x7C */
        float greenFade;      /* 0x80 */
        float green;          /* 0x84 */
        float redFade;        /* 0x88 */
        float red;            /* 0x8C */
        char pad90[8];
        float f80;            /* 0x98 */
        s32 frameCount;       /* 0x9C */
        unsigned char randomFrame; /* 0xA0 */
        unsigned char flagA1;      /* 0xA1 */
        char padA2[6];
    } effectDesc;

    clearEffectArgs(&effectDesc.type);
    effectDesc.maxEntries = 0x80;
    effectDesc.life = lbl_805645C8;
    effectDesc.phaseStep = halfConstantFloat;
    effectDesc.type = 1;
    effectDesc.priority = 2;
    effectDesc.f0C = lbl_805645C8;
    effectDesc.f10 = lbl_805645C8;
    effectDesc.f14 = lbl_805645C8;
    effectDesc.spawnRadiusX = lbl_805645C8;
    effectDesc.spawnHeight = lbl_805645C8;
    effectDesc.spawnRadiusZ = lbl_805645C8;
    effectDesc.f00 = onePointZero;
    effectDesc.f04 = onePointZero;
    effectDesc.f08 = onePointZero;
    effectDesc.spreadX = onePointZero;
    effectDesc.spreadY = onePointZero;
    effectDesc.spreadZ = onePointZero;
    effectDesc.spawnScale = lbl_805645CC;
    effectDesc.gravity = lbl_805645D0;
    effectDesc.drag = zeroConstantFloat;
    effectDesc.sizeSpeed = lbl_80564594;
    effectDesc.size = halfConstantFloat;
    effectDesc.alphaFade = minusOneConstant;
    effectDesc.alpha = onePointZero;
    effectDesc.redFade = lbl_805645B0;
    effectDesc.greenFade = lbl_805645B0;
    effectDesc.blueFade = lbl_805645B0;
    effectDesc.red = lbl_805645D4;
    effectDesc.green = lbl_805645D4;
    effectDesc.blue = lbl_805645D4;
    effectDesc.f80 = halfConstantFloat;
    effectDesc.frameCount = 0x40;
    effectDesc.randomFrame = 1;
    effectDesc.flagA1 = 1;
    *(void **)((char *)effectGroup + 4) = createParticleEffect(&effectDesc.type, lbl_803494C4, gEffectTextureRef);
}

/* Effect-draw destructor: clear the four effect slots at 0x34/0x74/0xB4/0xF4, release the texture ref at 0x100 (set to -1), and free the object via the ring heap when freeFlag is set. */ extern "C" void* destroyEffectDrawObject(void* obj, int freeFlag) {
    if (obj != 0) {
        /* Clear four effect/state slots, release tracked resource, then optionally free the object. */
        *(int*)((char*)obj + 0x34) = 0;
        *(int*)((char*)obj + 0x74) = 0;
        *(int*)((char*)obj + 0xB4) = 0;
        *(int*)((char*)obj + 0xF4) = 0;
        releaseTextureRef(*(int*)((char*)obj + 0x100));
        *(int*)((char*)obj + 0x100) = -1;
        if (freeFlag > 0) {
            fn_80128668(obj);
        }
    }
    return obj;
}

extern float getGameTimeSeconds(int);
extern void noopTerrainChunkScaleHook(int, int, float, float, float, float, float, float, float, float, float, float, float, float, float);
extern void noopTerrainChunkHook(void);
extern void probeGroundSurface(short *, float *);
extern int findReusableEffectSlot(int *);
extern int lbl_8055CA70, lbl_8055CA7C;
extern float zeroConstantFloat, lbl_805645D8, lbl_805645DC;
extern "C" int findReusableEffectSlot(void *, int *);
#pragma push
#pragma processor 750
#pragma paired_single off
#pragma use_lmw_stmw off
extern "C" void addEffectEntry(void *arg0, unsigned int arg1, void *arg2, void *arg3, void *arg4, short arg5)
{
  struct Work
  {
    short angle;
    char pad[2];
    int index;
    float points[12];
  } work;
  char *dst;
  float result;
  float x;
  float y;
  float z;
  float x3;
  float y3;
  float z3;
  float x4;
  float y4;
  float z4;
  float x34;
  float y34;
  float z34;
  float *src;
  float *out;
  int i;

  work.angle = arg5;
  if (findReusableEffectSlot(arg0, &work.index) == 0)
  {
    return;
  }
  dst = ((char *) arg0) + (work.index << 6);
  *((unsigned int *) dst) = arg1;
  *((int *) (dst + 0x34)) = 1;
  result = getGameTimeSeconds();
  {
    float a2x = ((float *) arg2)[0];
    float a3x = ((float *) arg3)[0];
    float s = lbl_805645D8;
    float t0 = a2x + a3x;
    float a4x = ((float *) arg4)[0];
    float a2y = ((float *) arg2)[1];
    float a3y = ((float *) arg3)[1];
    x = t0 + a4x;
    x4 = x + (a4x * s);
    *((float *) (dst + 0x38)) = result;
    {
      float t1 = a2y + a3y;
      float a4y = ((float *) arg4)[1];
      y = t1 + a4y;
      {
        float a3z = ((float *) arg3)[2];
        *((float *) (dst + 0x3C)) = zeroConstantFloat;
        y3 = y + (a3y * s);
        y4 = y + (a4y * s);
        {
          float a2z = ((float *) arg2)[2];
          float a4z = ((float *) arg4)[2];
          z = (a2z + a3z) + a4z;
          x3 = x + (a3x * s);
          x34 = x4 + (a3x * s);
          y34 = y4 + (a3y * s);
          z4 = z + (a4z * s);
          z3 = z + (a3z * s);
          z34 = z4 + (a3z * s);
        }
      }
    }
  }
  work.points[0] = x;
  work.points[1] = y;
  work.points[2] = z;
  work.points[3] = x3;
  work.points[4] = y3;
  work.points[5] = z3;
  work.points[6] = x4;
  work.points[7] = y4;
  work.points[8] = z4;
  work.points[9] = x34;
  work.points[10] = y34;
  work.points[11] = z34;
  noopTerrainChunkScaleHook(lbl_8055CA70, lbl_8055CA7C);
  {
    float step = lbl_805645DC;
    src = work.points;
    out = (float *) dst;
    i = 0;
    do
    {
      probeGroundSurface((void *) (&work.angle), src);
      src[1] = src[1] + step;
      out[1] = src[0];
      out[2] = src[1];
      out[3] = src[2];
      src += 3;
      out += 3;
      ++i;
    }
    while (i < 4);
  }
  noopTerrainChunkHook();
}
#pragma pop
  extern "C" float getGameTimeSeconds(void);
extern "C" void* findAnimationSlot(void*, int);
/* Initialize the animation slot with the given id in the container's slot pool: clear the id, set state 2, record the current time. */
extern "C" void initEffectEntry(void *slots, unsigned int id) {
    void *entry = findAnimationSlot(slots, id);
    *(int *)entry = -1;
    *(int *)((char *)entry + 0x34) = 2;
    *(float *)((char *)entry + 0x38) = getGameTimeSeconds();
}

/* Reset the four 0x40-byte animation entries to id = -1, state = 0 and start time 0.0f. */ extern "C" void resetAnimationEntries(void* manager) {
    /* RealName: ResetAnimationEntries (symbols can't be renamed yet).
     * Reset the four 0x40-byte animation entries to id = -1, state = 0
     * and a start time of 0.0f. */
    float value = zeroConstantFloat; /* 0.0f */
    *(int*)manager = -1;
    *(int*)((char*)manager + 0x34) = 0;
    *(float*)((char*)manager + 0x38) = value;
    *(int*)((char*)manager + 0x40) = -1;
    *(int*)((char*)manager + 0x74) = 0;
    *(float*)((char*)manager + 0x78) = value;
    *(int*)((char*)manager + 0x80) = -1;
    *(int*)((char*)manager + 0xB4) = 0;
    *(float*)((char*)manager + 0xB8) = value;
    *(int*)((char*)manager + 0xC0) = -1;
    *(int*)((char*)manager + 0xF4) = 0;
    *(float*)((char*)manager + 0xF8) = value;
}

extern "C" void updateEffectDrawFades(void *fades)
{
  /* Advance each of the four effect slots' fade value (+0x3C): state 1 fades it up,
     state 2 fades it down over 4 seconds and clears the slot (state 0) when the
     fade-out reaches zero. */
  float dt = readFrameTime();
  char *slot = (char *) fades;
  for (int i = 0; i < 4; i++, slot += 0x40)
  {
    int state = *((int *) (slot + 0x34));
    if (state == 1)
    {
      float val = (*((float *) (slot + 0x3C))) + (dt / 4.0f);
      val = (1.0f < val) ? (1.0f) : (val);
      val = (val > 0.0f) ? (val) : (0.0f);
      *((float *) (slot + 0x3C)) = val;
    }
    else
      if (state == 2)
    {
      float val = (*((float *) (slot + 0x3C))) + ((-dt) / 4.0f);
      val = (1.0f < val) ? (1.0f) : (val);
      val = (val > 0.0f) ? (val) : (0.0f);
      *((float *) (slot + 0x3C)) = val;
      if (((int) (255.0f * (float)(double)val)) < 1)
      {
        *((int *) (slot + 0x34)) = 0;
      }
    }
  }
}
#pragma scheduling on
/* Draw the effect-draw object's four 0x40-byte slots: bind its texture slot (+0x100), draw every slot whose state (+0x34) is set, then end the mesh pass and restore draw state. */ extern "C" void drawEffectSlots(void *effects) {
    /* Bind draw state for arg0+0x100, then (if draw-list mode 0x14 is active) draw each of the 4
       0x40-byte slots whose +0x34 value is set, finalize drawing, and tear down draw state. */
    DrawList_ResetAndBeginMode2(*(int *)((char *)effects + 0x100));
    if (beginDrawListPass(0x14) != 0) {
        void *slot = effects;
        int slotIndex = 0;
        do {
            if (*(int *)((char *)slot + 0x34) != 0) drawEffectSlotElements(effects, slotIndex);
            slot = (char *)slot + 0x40;
            slotIndex++;
        } while (slotIndex < 4);
        DrawList_endMeshPass();
    }
    DrawList_RestoreNormalMode();
}

#pragma opt_propagation off
/* Return the first free effect slot (state 0) of the four 0x40-byte slots, else the fading slot (state 2) with the oldest start time; store its index in *out and return 1, or 0 if none. */ extern "C" int findReusableEffectSlot(void *slots, int *out) {
    struct Elem { u8 pad[0x34]; int state; float val; u8 pad2[4]; };
    struct Elem *e = (struct Elem *)slots;
    int i, best = -1, found = 0;
    for (i = 0; i < 4; i++) {
        if (e[i].state == 0) {
            *out = i;
            return 1;
        }
        if (e[i].state == 2) {
            if (!found || e[i].val < e[best].val) {
                best = i;
                found = 1;
            }
        }
    }
    if (found) *out = best;
    return found;
}
#pragma opt_propagation reset

/* Scan the four 0x40-byte animation slots and return the one whose id (first word) matches, or NULL. */ extern "C" void *findAnimationSlot(void *slots, int id) {
    void *slot = slots;
    int slotIndex;
    /* RealName: FindAnimationSlot - scan the four 0x40-byte animation slots and
     * return the one whose id (its first word) matches id, or NULL if none. */
    for (slotIndex = 0; slotIndex < 4; slotIndex++) {
        if (id == *(int *)slot) {
            return (char *)slots + (slotIndex << 6);
        }
        slot = (char *)slot + 0x40;
    }
    return 0;
}

extern "C" void updateDrawListActiveFlag(int arg0, int arg1, float farg0, float farg1, float farg2, float farg3, float farg4);
extern float lbl_805645E0;
extern float onePointZero, zeroConstantFloat, lbl_805645E0;
/* Draw up to four 0xC-byte elements of one 0x40-byte effect slot when the slot's
 * +0x3C alpha scaled by 255 is >= 1: each element's three floats go to updateDrawListActiveFlag
 * with the slot color (alpha << 24), a mirror sign that is -1 for elements 2-3,
 * and two 1.0/0.0 flag floats (flagA = bit0, flagB = NOT bit1). */
extern "C" void drawEffectSlotElements(void *effects, int slotIndex) {
    char *elementPtr = (char *)effects + (slotIndex << 6);
    int alphaByte = (int)(255.0f * *(float *)(elementPtr + 0x3C));
    if (alphaByte >= 1) {
        int color = alphaByte << 24;
        int i = 0;
        do {
            float flagA;
            float flagB;
            if (i & 1) flagA = onePointZero;
            else flagA = zeroConstantFloat;
            if (i & 2) flagB = zeroConstantFloat;
            else flagB = onePointZero;
            int flip = i ^ 1;
            int flipHalf = flip >> 1;
            flip &= i;
            flip = flipHalf - flip;
            updateDrawListActiveFlag(color, (unsigned int)flip >> 31,
                *(float *)(elementPtr + 4), *(float *)(elementPtr + 8), *(float *)(elementPtr + 0xC), flagA, flagB);
            i++;
            elementPtr += 0xC;
        } while (i < 4);
    }
}

extern "C" void drawEffectSlotElements(void*, int);
extern "C" void DrawList_ResetAndBeginMode2(int);
extern "C" int beginDrawListPass(int);
extern "C" void DrawList_endMeshPass(void);
extern "C" void DrawList_RestoreNormalMode(void);
extern "C" void* destroyRingFire(void*, void*);
#pragma scheduling invalid_target
/* Destroys every ring fire in a ring-fire set (frees each slot's particle effect, clears the slot), resets the count at +0x138, and optionally frees the set's storage; returns the set pointer. */ extern "C" void *destroyRingFireSet(void *ringFireSet, int freeStorage) {
    /* Destroy each owned 0x9C-byte entry (count at +0x138), reset count, and optionally free storage. */
    if (ringFireSet != 0) {
        void *ring = ringFireSet;
        int i = 0;
        for (; i < *(int *)((char *)ringFireSet + 0x138); ring = (char *)ring + 0x9C, i++) {
            destroyRingFire(ringFireSet, ring);
        }
        *(int *)((char *)ringFireSet + 0x138) = 0;
        if (freeStorage > 0) fn_80128668(ringFireSet);
    }
    return ringFireSet;
}
#pragma scheduling on
/* No-op per-frame handler for the global subsystem at gRingFireEffects, called
   by updateEffectSubsystems alongside the other subsystem updates. */
/* Empty placeholder in the subsystem init sequence (initTransientWorldSystems); does nothing in this build. */ extern "C" void noopRingFireUpdate(void) {
}

/* UpdateRingFires: advance every ring fire of a set (the one at gRingFireEffects,
   built by addRingFire) with the current global time; animateRingFire animates one
   ring, growing its vertex ring until it times out. */
extern "C" void updateRingFires(void *ringFireSet) {
    /* A ring-fire set: up to 2 rings of 0x9C bytes each, with the number in use
       stored right behind them (addRingFire warns past 2). */
    struct RingFireSet {
        char ring[2][0x9C];
        s32 count; /* +0x138 */
    };
    float time = getGameTimeSeconds();
    void *currentRing = ringFireSet;
    int i = 0;
    RingFireSet *set = (RingFireSet *)ringFireSet;
    while (i < set->count) {
        animateRingFire(ringFireSet, currentRing, time);
        currentRing = (char *)currentRing + 0x9C;
        i++;
    }
}

extern "C" int Abend_Panic(const char *, ...);
/* Adds a ring-fire entry at slot index (count at +0x138, stride 0x9C), initializing it via initRingFire; warns and returns the previous count if the limit (2) is exceeded. */
/* Appends a ring-fire entry: aborts ("fire: exceeded ring fire limit") when the set already holds 2 entries, initializes the slot at count*0x9C via initRingFire, bumps the count and returns the old index. */ extern "C" unsigned int addRingFire(void *ringFires, unsigned int matrix, float scale) {
    if (*(int *)((char *)ringFires + 0x138) >= 2) {
        Abend_Panic(lbl_803494D0);
    }
    initRingFire(ringFires, (char *)ringFires + *(unsigned int *)((char *)ringFires + 0x138) * 0x9C, matrix, scale);
    unsigned int slot = *(unsigned int *)((char *)ringFires + 0x138);
    *(unsigned int *)((char *)ringFires + 0x138) = slot + 1;
    return slot;
}

extern "C" double cos(double);
extern "C" double sin(double);
extern "C" float dotProduct3(float, float, float, float, float, float);
static inline void MatrixMul801FD5E8(float* dst, const float* left, const float* right) {
    if (dst == right || dst == left) {
        float t0 = dotProduct3(left[0], right[0], left[3], right[1], left[6], right[2]);
        float t3 = dotProduct3(left[0], right[3], left[3], right[4], left[6], right[5]);
        float t6 = dotProduct3(left[0], right[6], left[3], right[7], left[6], right[8]);
        float t1 = dotProduct3(left[1], right[0], left[4], right[1], left[7], right[2]);
        float t4 = dotProduct3(left[1], right[3], left[4], right[4], left[7], right[5]);
        float t7 = dotProduct3(left[1], right[6], left[4], right[7], left[7], right[8]);
        float t2 = dotProduct3(left[2], right[0], left[5], right[1], left[8], right[2]);
        float t5 = dotProduct3(left[2], right[3], left[5], right[4], left[8], right[5]);
        float t8 = dotProduct3(left[2], right[6], left[5], right[7], left[8], right[8]);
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
extern "C" char lbl_803494F0[];
 extern float lbl_805645E4, lbl_805645E8, lbl_805645EC, lbl_805645F4;
 extern const float lbl_805645F0;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void initRingFire(void *arg0, void *out, unsigned int unused, float scale) {
    Fn80299A88Frame frame;
    float *q;
    float *init = (float *)((char *)&frame - 8);
    int count;
    char *cursor;
    int n;
    (void)arg0;
    clearEffectArgs(&init[0x68/4]);
    *(int *)&init[0x6c/4] = 0xA0; init[0x70/4] = onePointZero; init[0x74/4] = onePointZero;
    *(int *)&init[0x68/4] = 1;
    init[0x14/4] = lbl_805645E4; init[0x18/4] = lbl_805645E4; init[0x1c/4] = lbl_805645E4;
    init[0x78/4] = lbl_805645E4; init[0x7c/4] = lbl_805645E4; init[0x80/4] = lbl_805645E4;
    init[8/4] = onePointZero; init[0xc/4] = onePointZero; init[0x10/4] = onePointZero;
    init[0x84/4] = onePointZero; init[0x88/4] = onePointZero; init[0x8c/4] = onePointZero;
    init[0x90/4] = zeroConstantFloat; init[0x98/4] = lbl_805645A0;
    init[0xb8/4] = lbl_805645E8; init[0xbc/4] = lbl_805645EC;
    init[0xc0/4] = lbl_805645A8; init[0xc4/4] = lbl_805645AC;
    init[0xd8/4] = lbl_805645B0; init[0xd0/4] = lbl_805645B0; init[0xc8/4] = lbl_805645B0;
    init[0xdc/4] = lbl_805645B4; init[0xd4/4] = lbl_805645B4; init[0xcc/4] = lbl_805645B4;
    init[0xe8/4] = onePointZero; *(int *)&init[0xec/4] = 0x40; ((unsigned char*)init)[0xf0]=1;
    *(int *)&init[0xac/4] = 2; ((unsigned char*)init)[0xf1]=1;
    void *res = createParticleEffect(&init[0x68/4], lbl_803494F0, gEffectTextureRef);
    *(void**)out = res;
    count = (int)(lbl_805645F0 * scale) < 12 ? (int)(lbl_805645F0 * scale) : 12;
    count = count > 1 ? count : 1;
    q = frame.rotation.v;
    float c = (float)cos((double)(lbl_805645F4 / (float)count));
    float one, neg, zero, s;
    s = (float)sin((double)(lbl_805645F4 / (float)count));
    neg = -s;
    zero = zeroConstantFloat; one = onePointZero;
    float *p=(float*)unused;
    u32 *w = (u32 *)p;
    u32 w8,w7,w6,w5,w4,w3,w2,w1,w0;
    w0=w[0];w1=w[1];w2=w[2];w3=w[3];w4=w[4];w5=w[5];w6=w[6];w7=w[7];w8=w[8];
    n = 0;
    q[0]=c; q[1]=s; q[2]=zero; q[3]=neg; q[4]=c;
    q[5]=zero; q[6]=zero; q[7]=zero; q[8]=one;
    u32 *d=(u32 *)frame.matrix.v; d[0]=w0;d[1]=w1;d[2]=w2;d[3]=w3;d[4]=w4;d[5]=w5;d[6]=w6;d[7]=w7;d[8]=w8;
    if (count > 0) {
        cursor=(char*)out;
        for (; n<count; cursor+=0xc, n++) {
            float b=p[10], a=p[9], c=p[11];
            float product=frame.matrix.v[3]*scale;
            a += product;
            *(float *)(cursor+4)=a;
            b += frame.matrix.v[4]*scale;
            *(float *)(cursor+8)=b;
            c += frame.matrix.v[5]*scale;
            *(float *)(cursor+0xc)=c;
            MatrixMul801FD5E8(frame.matrix.v, frame.matrix.v, q);
        }
    }
    float endzero=zeroConstantFloat;
    *(int*)((char*)out+0x94)=count;
    *(float*)((char*)out+0x98)=endzero;
}
#pragma pop
extern "C" void* destroyRingFire(void* ringSet, void* emitterSlot) {
    /* Destroys the effect emitter held at the start of an owned entry and clears the slot. */
    destroyEffect(*(void**)emitterSlot);
    *(void**)emitterSlot = 0;
}

extern "C" float randFloatInRange(int, float, float);
extern "C" void spawnMiscEffect(void *, float *);
extern float lbl_80564600;
#pragma scheduling on
extern "C" void animateRingFire(void *ringFireSet, void *ring, float unusedTime) {
    /* Updates a point strip over time: once its timer is near 1.0, interpolate
       between consecutive points (wrapping around) and emit segments via
       emitEffectEntryFullSpread/spawnMiscEffect, then advance the cycle timer; otherwise step the timer. */
    float upper = 1.0f;
    float time = *(float *)((char *)ring + 0x98);
    if (time > upper - s_floatEpsilon) {
        register void *obj = ring;
        register char *entry = (char *)obj;
        register int i = 0;
        float previous[3];
        float interpolated[3];
        previous[0] = zeroConstantFloat;
        previous[1] = zeroConstantFloat;
        previous[2] = zeroConstantFloat;
        while (i < *(int *)((char *)obj + 0x94)) {
            float amount = randFloatInRange(0, zeroConstantFloat, onePointZero);
            int count = *(int *)((char *)obj + 0x94);
            int nextIndex = (i + 1) % count;
            char *next = (char *)obj + nextIndex * 0xC;
            float z = *(float *)(entry + 0xC);
            float y = *(float *)(entry + 8);
            float x = *(float *)(entry + 4);
            float deltaZ = *(float *)(next + 0xC) - z;
            float deltaY = *(float *)(next + 8) - y;
            float deltaX = *(float *)(next + 4) - x;
            float scaledZ = amount * deltaZ;
            float scaledY = amount * deltaY;
            float scaledX = amount * deltaX;
            float resultZ = z + scaledZ;
            float resultY = y + scaledY;
            float resultX = x + scaledX;
            interpolated[0] = resultX;
            interpolated[1] = resultY;
            interpolated[2] = resultZ;
            ((void (*)(int, float *, float *, float, float, float, float, float, float))emitEffectEntryFullSpread)(
                *(int *)obj, interpolated, previous, resultZ, resultY, scaledZ, x, y, z);
            spawnMiscEffect(interpolated, previous);
            entry += 0xC;
            i += 1;
        }
        *(float *)((char *)obj + 0x98) += lbl_80564600;
    } else {
        *(float *)((char *)ring + 0x98) = time + lbl_80564594;
    }
}
/* The 0x44-byte shadow record shared by the functions below (initVehicleShadowState,
 * refreshVehicleShadow, updateVehicleShadow, attachVehicleShadow, updateShadowFromCar):
 *   +0x00 9 floats  the vehicle's 3x3 orientation, copied from its object record
 *   +0x24 3 floats  the object record's translation (transformShadowAnchor's a[9..11])
 *   +0x30 3 floats  anchor point: the model's bounding-box min corner (a[12..14])
 *   +0x3C int       vehicle index this shadow follows, -1 when free
 *   +0x40 int       the shadow-pool (gTexPatternSlots) slot it holds, -1 when none
 * Initialize a 0x44-byte transform/state block to identity-like floats and invalid indices (-1). */
/* Reset a vehicle shadow record: identity orientation, zero translation and anchor point, and free-vehicle / no-pool-slot markers (-1). */ extern "C" void initVehicleShadowState(void* shadow) {
    float zero = zeroConstantFloat;
    float one = onePointZero;
    volatile float scratch[3];
    *(volatile float *)((char *)shadow + 4) = zero;
    *(volatile float *)((char *)shadow + 0) = one;
    *(volatile float *)((char *)shadow + 8) = zero;
    *(volatile float *)((char *)shadow + 0xC) = zero;
    *(volatile float *)((char *)shadow + 0x10) = one;
    *(volatile float *)((char *)shadow + 0x14) = zero;
    *(volatile float *)((char *)shadow + 0x18) = zero;
    *(volatile float *)((char *)shadow + 0x1C) = zero;
    *(volatile float *)((char *)shadow + 0x20) = one;
    *(volatile float *)((char *)shadow + 0x24) = zero;
    *(volatile float *)((char *)shadow + 0x28) = zero;
    *(volatile float *)((char *)shadow + 0x2C) = zero;
    scratch[0] = zero;
    scratch[1] = zero;
    scratch[2] = zero;
    *(volatile float *)((char *)shadow + 0x30) = zero;
    *(volatile float *)((char *)shadow + 0x34) = zero;
    *(volatile float *)((char *)shadow + 0x38) = zero;
    *(volatile int *)((char *)shadow + 0x3C) = -1;
    *(volatile int *)((char *)shadow + 0x40) = -1;
}

extern "C" int carPoseDiverged(void*, void*);
extern "C" void updateShadowFromCar(void*, void*);
/* If this object has a valid slot index, validate the slot is active and, when
 * it matches the target object for arg0+0x3C, apply/update via updateShadowFromCar;
 * otherwise clear the slot index to -1. */
extern "C" void refreshVehicleShadow(void *shadow) {
    /* Per-frame follow update of a vehicle shadow: while it still holds a shadow-pool
       slot, re-anchor it to the car it follows (snapshot index at +0x3C) whenever that
       car's pose has diverged; a slot that is no longer active is dropped (-1). */
    int slotIndex = *(int *)((char *)shadow + 0x40);
    if (slotIndex != -1) {
        if (*((unsigned char *)gTexPatternSlots + slotIndex * 0x2C + 0x28) != 0) {
            void *car = (void *)GetCarSnapshot(*(int *)((char *)shadow + 0x3C));
            if (carPoseDiverged(shadow, car) != 0)
                updateShadowFromCar(shadow, car);
        } else {
            *(int *)((char *)shadow + 0x40) = -1;
        }
    }
}

extern "C" void attachVehicleShadow(void*, int);
/* Attach the vehicle's shadow when requested and its pool slot is free, or release the active slot when the vehicle stops using it. */ extern "C" void updateVehicleShadow(void *vehicle, int vehicleIndex, int attach) {
    int index;
    unsigned char *entry;
    /* If arg2 is set and slot +0x40 is free (-1), assign via attachVehicleShadow(arg0,arg1).
       If arg2 is clear and arg1 matches +0x3C, release the active +0x40 slot in gTexPatternSlots. */
    if (attach != 0 && *(int *)((char *)vehicle + 0x40) == -1) {
        attachVehicleShadow(vehicle, vehicleIndex);
        return;
    }
    if (attach == 0 && vehicleIndex == *(int *)((char *)vehicle + 0x3C)) {
        register int activeSlot = *(int *)((char *)vehicle + 0x40);
        if (activeSlot != -1) {
            entry = (unsigned char *)gTexPatternSlots + activeSlot * 0x2C;
            if (entry[0x28] != 0)
                ((void (*)(void *, int))retireEffectSlot)(gTexPatternSlots, activeSlot);
            *(int *)((char *)vehicle + 0x40) = -1;
        }
    }
}

#pragma push
#pragma processor 750
/* Nonzero when car pose B has drifted from the pose A was captured at: the +0x24
   position vectors are more than 0.5 units apart (squared distance over 0.25) or
   their facing vectors differ by more than 15 degrees (dot product under
   minFacingDotProduct, 0.9659). */extern "C" int carPoseDiverged(void* objectA, void* objectB) {
    extern float PSVECSquareDistance(const void*, const void*);
    extern float PSVECDotProduct(const void*, const void*);
    extern float minFacingDotProduct;
    float maxSquaredDistance = 0.25f;
    int diverged = 1;
    if (PSVECSquareDistance((char*)objectA + 0x24, (char*)objectB + 0x24) > maxSquaredDistance) {
        goto done;
    }
    {
    int facingDiverged = PSVECDotProduct(objectA, objectB) < minFacingDotProduct;
    if (facingDiverged == 0) {
        diverged = 0;
    }
    }
done:
    return diverged;
}
#pragma pop
extern float lbl_805645C8;
extern float lbl_805645E8;
/* dst = src * scale, three components. */
static inline void ScaleVec3(const float *src, float *dst, float scale) {
    dst[0] = src[0] * scale;
    dst[1] = src[1] * scale;
    dst[2] = src[2] * scale;
}
#pragma scheduling invalid_target
/* Transform a shadow's anchor point by the 3x3 orientation in xform and add its
 * translation, writing the result to centre; the two branches differ only in
 * that the first handles centre aliasing the anchor at xform[12..14]. Also emit
 * 0.4x the first column into xEdge and 0.75x the third into zEdge. x/y/z are
 * vestigial: callers pass the anchor, which is read from xform instead. */
extern "C" void transformShadowAnchor(float *xform, float *centre, float *xEdge, float *zEdge, float x, float y, float z) {
    if ((unsigned char *)centre == (unsigned char *)xform + 0x30) {
        float ax, ay, az;
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = xform[3]; ay = xform[13];
        m11 = xform[4]; m12 = xform[5];
        m00 = xform[0]; ax = xform[12];
        m01 = xform[1]; m02 = xform[2];
        m20 = xform[6]; az = xform[14];
        m21 = xform[7]; m22 = xform[8];
        centre[0] = az * m20 + (ax * m00 + ay * m10);
        centre[1] = az * m21 + (ax * m01 + ay * m11);
        centre[2] = az * m22 + (ax * m02 + ay * m12);
    } else {
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = xform[3]; m00 = xform[0]; m20 = xform[6];
        centre[0] = xform[14] * m20 + (xform[12] * m00 + xform[13] * m10);
        m11 = xform[4]; m01 = xform[1]; m21 = xform[7];
        centre[1] = xform[14] * m21 + (xform[12] * m01 + xform[13] * m11);
        m12 = xform[5]; m02 = xform[2]; m22 = xform[8];
        centre[2] = xform[14] * m22 + (xform[12] * m02 + xform[13] * m12);
    }
    centre[0] += xform[9];
    centre[1] += xform[10];
    centre[2] += xform[11];
    ScaleVec3(&xform[0], xEdge, 0.4f);
    ScaleVec3(&xform[6], zEdge, 0.75f);
}
#pragma scheduling on
extern "C" int getRenderObjectModel(int);   /* render object -> its model (field +0x48) */
extern "C" void MRModel_GetBoundingBoxArray(int, float *); /* model -> 6 bounds: minX,maxX,minY,maxY,minZ,maxZ */
extern "C" int gCarEffectIdTable[];     /* up to 8 live vehicle render objects, by vehicle index */
extern "C" float lbl_80564608;     /* 20.0f: life a freshly reserved shadow slot is given */
#pragma dont_inline off
#pragma auto_inline off
/* Attach a shadow record to a vehicle: copy its 3x3 orientation and translation/anchor, replace the anchor with the model bbox min corner, remember the vehicle index, compute the world-space quad under the vehicle, and reserve a shadow-pool slot for it (index or -1 at +0x40). */ extern "C" void attachVehicleShadow(void *shadow, int vehicleIdx) {
    /* Attach the shadow record `shadow` to the vehicle with index `vehicleIdx`.
     * Copies the vehicle's 3x3 orientation and its translation/anchor pair, then
     * replaces the anchor with the model's bounding-box min corner (the point of
     * the model the shadow is hung from) and remembers the vehicle index. Finally
     * works out the world-space quad that lies under the vehicle - its centre plus
     * two edge vectors - and reserves a slot for it in the shadow pool
     * (gTexPatternSlots), keeping that slot number (or -1) at +0x40. */
    register void *dest = shadow;
    register int index = vehicleIdx;
    register void *vehicle;
    float centre[3], xEdge[3], zEdge[3], anchor[3], bounds[6];
    int renderObject, model;
    float minZ, minX;

    vehicle = (void *)GetCarSnapshot(index);
    if ((unsigned int)index < 8U)
        renderObject = gCarEffectIdTable[index];
    else
        renderObject = 0;
    model = getRenderObjectModel(renderObject);
    MRModel_GetBoundingBoxArray(model, bounds);

    *(Fn80299A88Matrix *)dest = *(Fn80299A88Matrix *)vehicle;
    *(Fn8029A4B4Vec *)((char *)dest + 0x24) = *(Fn8029A4B4Vec *)((char *)vehicle + 0x24);

    minZ = bounds[4];
    anchor[1] = bounds[2];
    minX = bounds[0];
    *(float *)((char *)dest + 0x30) = minX;
    *(float *)((char *)dest + 0x34) = anchor[1];
    *(float *)((char *)dest + 0x38) = minZ;
    *(unsigned int *)((char *)dest + 0x3C) = (unsigned int)index;
    anchor[0] = minX;
    anchor[2] = minZ;

    centre[0] = 0.0f; centre[1] = 0.0f; centre[2] = 0.0f;
    xEdge[0] = 0.0f; xEdge[1] = 0.0f; xEdge[2] = 0.0f;
    zEdge[0] = 0.0f; zEdge[1] = 0.0f; zEdge[2] = 0.0f;
    ((void (*)(void *, float *, float *, float *, float, float, float))transformShadowAnchor)
        (dest, centre, xEdge, zEdge, anchor[0], anchor[1], anchor[2]);
    *(int *)((char *)dest + 0x40) =
        ((int (*)(void *, void *, void *, void *, short, float))allocateShadowSlot)
        (gTexPatternSlots, centre, xEdge, zEdge, *(short *)((char *)vehicle + 0x30), lbl_80564608);
}
extern "C" void transformShadowAnchor(float*, float*, float*, float*, float, float, float);
#pragma dont_inline on
extern "C" void updateShadowFromCar(void *shadow, void *__restrict car) {
    /* Copy the 3x4 transform at car into shadow, compute three transformed anchor
       vectors with transformShadowAnchor, then register the shadow through createShadowEffect. */
    volatile float vectors[9];
    volatile unsigned int *words = (volatile unsigned int *)car;
    unsigned int m11, m10, m9, m8, m7, m6, m5, m4, m3, m2, m1, m0;
    float zero = zeroConstantFloat;

    m0 = words[0];
    vectors[6] = zero;
    m1 = words[1];
    vectors[7] = zero;
    m2 = words[2];
    vectors[8] = zero;
    m3 = words[3];
    vectors[3] = zero;
    m4 = words[4];
    vectors[4] = zero;
    m5 = words[5];
    vectors[5] = zero;
    m6 = words[6];
    vectors[0] = zero;
    m7 = words[7];
    vectors[1] = zero;
    m8 = words[8];
    vectors[2] = zero;
    m9 = words[9];
    m10 = words[10];
    m11 = words[11];

    *(unsigned int *)((char *)shadow + 0x00) = m0;
    *(unsigned int *)((char *)shadow + 0x04) = m1;
    *(unsigned int *)((char *)shadow + 0x08) = m2;
    *(unsigned int *)((char *)shadow + 0x0C) = m3;
    *(unsigned int *)((char *)shadow + 0x10) = m4;
    *(unsigned int *)((char *)shadow + 0x14) = m5;
    *(unsigned int *)((char *)shadow + 0x18) = m6;
    *(unsigned int *)((char *)shadow + 0x1C) = m7;
    *(unsigned int *)((char *)shadow + 0x20) = m8;
    *(unsigned int *)((char *)shadow + 0x24) = m9;
    *(unsigned int *)((char *)shadow + 0x28) = m10;
    *(unsigned int *)((char *)shadow + 0x2C) = m11;

    ((void (*)(void*, float*, float*, float*))transformShadowAnchor)(shadow, (float *)&vectors[6], (float *)&vectors[3], (float *)&vectors[0]);
    createShadowEffect((int)gTexPatternSlots, *(int *)((char *)shadow + 0x40), (void *)&vectors[6], (void *)&vectors[3], (void *)&vectors[0], *(short *)((char *)car + 0x30));
}

extern "C" void* memset(void*, int, unsigned long);
extern "C" void resetBoostFireSlots(void *);
extern "C" unsigned int lbl_8055CA8C; /* effect resource id */
extern "C" char lbl_803494FC[]; /* "boost fire" effect name */
extern float lbl_805645C0; /* 0.1f */
extern float lbl_8056460C; /* 2.0f */
#pragma scheduling invalid_target
/* Set up a player's boost-fire effect: initialize its seven state slots, fill a
 * 0x8C-byte "boost fire" creation descriptor (with a 24-byte scratch prefix),
 * store the created effect at +0x160 and register its two event handlers. */
/* Set up the boost-fire effect manager: reset its slots, create the "boost fire" effect and register its event handlers. */ extern "C" void *setupBoostFireEffects(void *manager) {
    struct EffectArgs {
        float scratch[6];
        unsigned char desc[0x8C];
    } args;

    resetBoostFireSlots(manager);
    clearEffectArgs(args.desc);
    memset(args.desc, 0, 0x8C);

    *(int *)args.desc = 1;
    *(int *)(args.desc + 0x04) = 0x1F4;
    *(float *)(args.desc + 0x08) = halfConstantFloat;
    *(float *)(args.desc + 0x0C) = onePointZero;
    args.scratch[3] = zeroConstantFloat;
    args.scratch[4] = zeroConstantFloat;
    args.scratch[5] = zeroConstantFloat;
    *(float *)(args.desc + 0x10) = zeroConstantFloat;
    *(float *)(args.desc + 0x14) = zeroConstantFloat;
    *(float *)(args.desc + 0x18) = zeroConstantFloat;
    args.scratch[0] = onePointZero;
    args.scratch[1] = onePointZero;
    args.scratch[2] = onePointZero;
    *(float *)(args.desc + 0x1C) = onePointZero;
    *(float *)(args.desc + 0x20) = onePointZero;
    *(float *)(args.desc + 0x24) = onePointZero;
    *(float *)(args.desc + 0x30) = minusOneConstant;
    *(float *)(args.desc + 0x34) = lbl_805645C0;
    *(int *)(args.desc + 0x44) = 2;
    *(float *)(args.desc + 0x50) = onePointZero;
    *(float *)(args.desc + 0x54) = onePointZero;
    *(float *)(args.desc + 0x58) = minusOneConstant;
    *(float *)(args.desc + 0x5C) = onePointZero;
    *(float *)(args.desc + 0x70) = minusOneConstant;
    *(float *)(args.desc + 0x68) = minusOneConstant;
    *(float *)(args.desc + 0x60) = minusOneConstant;
    *(float *)(args.desc + 0x74) = onePointZero;
    *(float *)(args.desc + 0x6C) = onePointZero;
    *(float *)(args.desc + 0x64) = onePointZero;
    *(float *)(args.desc + 0x80) = lbl_8056460C;
    *(int *)(args.desc + 0x84) = 0x40;
    args.desc[0x88] = 1;
    args.desc[0x89] = 1;

    *(void **)((char *)manager + 0x160) =
        ((void *(*)(void *, const char *, int))createParticleEffect)(
            args.desc, lbl_803494FC, lbl_8055CA8C);
    Event_RegisterHandler((void *)boostFireActivateEventHandler, 0xE);
    Event_RegisterHandler((void *)boostFireStartEventHandler, 0xD);
    return manager;
}
#pragma scheduling on
/* Destructor-like cleanup: unregisters handlers, releases owned subobject, and optionally frees the object. */
/* Destructor for the boost-fire effects object: uninstalls its 0xD/0xE event handlers, destroys the sub-effect at +0x160 and optionally frees it. */ extern "C" void* destroyBoostFireEffects(void *effects, int shouldFree) {
    if (effects != 0) {
        EventUnInstallHandler((void *)boostFireStartEventHandler);
        EventUnInstallHandler((void *)boostFireActivateEventHandler);
        destroyEffect(*(void **)((char *)effects + 0x160));
        if (shouldFree > 0) {
            fn_80128668(effects);
        }
    }
    return effects;
}

/* Reset the float field (+0x24) of one 0x2C-byte slot in the global animation
 * table to its default value (onePointZero, 1.0f). */
/* Reset the float field (+0x24) of one 0x2C-byte slot in the boost-fire animation table to 1.0f (onePointZero). */ extern "C" void setBoostFireSlotLifetime(void *slots, void *slotIndex) {
    *(float *)((char *)slots + (int)slotIndex * 0x2C + 0x24) = onePointZero;
}

/* Set the +0x28 active flag of one 0x2C-byte slot in the boost-fire animation slot table. */ extern "C" void markBoostFireSlotActive(void *slots, void *slotIndex) {
    /* Set the +0x28 active flag of one 0x2C-byte slot in the global animation table. */
    *(unsigned char *)((char *)slots + (int)slotIndex * 0x2C + 0x28) = 1u;
}

/* Resets eight 0x2C-byte slots (float at +0x24, flag byte at +0x28) to their default value and cleared state. */
/* Resets the boost-fire manager's eight 0x2C-byte slots: float at +0x24 back to the default -1.0f and its flag byte at +0x28 cleared. */ extern "C" void resetBoostFireSlots(void *manager) {
    float defaultValue = minusOneConstant;
    *(unsigned char *)((char *)manager + 0x28) = 0;
    *(float *)((char *)manager + 0x24) = defaultValue;
    *(float *)((char *)manager + 0x50) = defaultValue;
    *(unsigned char *)((char *)manager + 0x54) = 0;
    *(float *)((char *)manager + 0x7C) = defaultValue;
    *(unsigned char *)((char *)manager + 0x80) = 0;
    *(float *)((char *)manager + 0xA8) = defaultValue;
    *(unsigned char *)((char *)manager + 0xAC) = 0;
    *(float *)((char *)manager + 0xD4) = defaultValue;
    *(unsigned char *)((char *)manager + 0xD8) = 0;
    *(float *)((char *)manager + 0x100) = defaultValue;
    *(unsigned char *)((char *)manager + 0x104) = 0;
    *(float *)((char *)manager + 0x12C) = defaultValue;
    *(unsigned char *)((char *)manager + 0x130) = 0;
    *(float *)((char *)manager + 0x158) = defaultValue;
    *(unsigned char *)((char *)manager + 0x15C) = 0;
}

extern float s_floatEpsilon;
extern float sBoostTrailDistanceLimit;
extern float sBoostTrailGravity;
/* One 0x2C-byte boost-fire trail slot: trail lifetime float at +0x24 and
   active flag byte at +0x28 (the same fields setBoostFireSlotLifetime,
   markBoostFireSlotActive and resetBoostFireSlots touch above). */
typedef struct { char pad[0x24]; float lifetime; unsigned char active; } BoostFireSlot;
#pragma push
#pragma scheduling invalid_target
#pragma processor 750
#pragma use_lmw_stmw off
/* Per-car boost-fire trail update for one 0x2C-byte slot: deactivates the slot (lifetime to 0) when the racer record's +0x58 field is ~0, otherwise, while the slot is active or its lifetime is positive and the near-racer distance metric is under sBoostTrailDistanceLimit, transforms the racer's two anchor points into the slot and emits boost-fire particles back-extrapolated along its velocity (+0x34) over up to 4 time samples at both points, then clears the active flag and subtracts the frame time from the lifetime. */
extern "C" void updateBoostFireTrail(void* effectsManager, int slotIndex, void* racerRecord, float frameTime, float nearRacerDist) {
    int sampleLimit;
    float* point;
    BoostFireSlot* slot;
    float* velocity;
    int i;
    unsigned j;
    float stepTime;
    register float x, y, z;
    float delta[3];
    float pos[3];
    register float gravity;
    slot = (BoostFireSlot*)((char*)effectsManager + slotIndex * 0x2C);
    if (!((float)fabs(*(float*)((char*)racerRecord + 0x58)) <= s_floatEpsilon)) {
        slot->active = 0;
        *(float*)(((unsigned char*)effectsManager + slotIndex * 0x2C) + 0x24) = 0.0f;
    }
    if (slot->active != 0 || slot->lifetime > zeroConstantFloat) {
        if (nearRacerDist < sBoostTrailDistanceLimit) {
              transformTwoPoints((int)effectsManager, slotIndex, racerRecord);
              velocity = (float*)((char*)racerRecord + 0x34);
              int clampedSamples = 1;
              int requestedSamples = (int)(frameTime * *(float*)((char*)racerRecord + 0x50));
              if (requestedSamples > 1) clampedSamples = requestedSamples;
              sampleLimit = 4;
              if (clampedSamples < 4) sampleLimit = clampedSamples;
              stepTime = frameTime / (float)sampleLimit;
            gravity = sBoostTrailGravity;
            for (i = 0; i < sampleLimit; i++) {
                float timeSquared;
                float time = (float)-i * stepTime;
                z = velocity[2] * time;
                y = velocity[1] * time;
                x = velocity[0] * time;
                delta[2] = z;
                delta[0] = x;
                delta[1] = y + -0.5f * (timeSquared = time * time);
                point = (float*)slot;
                for (j = 0; j < 2; j++, point += 3) {
                    pos[0] = point[0] + delta[0];
                    pos[1] = point[1] + delta[1];
                    pos[2] = point[2] + delta[2];
                    ((void (*)(void*, float*, float*))emitEffectEntryFullSpread)(*(void**)((char*)effectsManager + 0x160), pos, velocity);
                }
            }
        }
        slot->active = 0;
        slot->lifetime -= frameTime;
    }
}
 #pragma pop
extern "C" void transformTwoPoints(int outBase, int slotIndex, void *xform)
{
  /* Transform the two 3D points of an XformData by its 3x3 matrix and translation,
     add a fixed Y offset to each, and store the six floats into the slot at
     outBase + slotIndex*0x2C.  The per-row temporaries and the source/destination
     aliasing checks are kept for the exact instruction order MWCC emits. */
  float *out = (float *) (((char *) outBase) + (slotIndex * 0x2C));
  float new_var2;
  float new_var;
  float nv6, nv8, nw6, nw8;
  XformData *d = (XformData *) xform;
  getNoteTrack(slotIndex);
  if (out == d->v0)
  {
    float m3 = d->m[3];
    float m0 = d->m[0];
    float x = d->v0[0];
    float y = d->v0[1];
    float m4 = d->m[4];
    float m1 = d->m[1];
    float m6 = d->m[6];
    float z = d->v0[2];
    float m7 = d->m[7];
    float m2, m5;
    m5 = d->m[5];
    m2 = d->m[2];
    float m8 = d->m[8];
    out[0] = (z * m6) + ((x * m0) + (y * m3));
    out[1] = (z * m7) + ((x * m1) + (y * m4));
    out[2] = (z * m8) + ((x * m2) + (y * m5));
  }
  else
  {
    nv6 = d->m[6];
    {
      float m6, m0, m3;
      m3 = d->m[3];
      m0 = d->m[0];
      m6 = nv6;
      out[0] = (d->v0[2] * m6) + ((d->v0[0] * m0) + (d->v0[1] * m3));
    }
    new_var2 = d->m[7];
    {
      float m7, m1, m4;
      m4 = d->m[4];
      m1 = d->m[1];
      m7 = new_var2;
      out[1] = (d->v0[2] * m7) + ((d->v0[0] * m1) + (d->v0[1] * m4));
      if (1)
      {
      }
    }
    nv8 = d->m[8];
    {
      float m8, m2, m5;
      m5 = d->m[5];
      m2 = d->m[2];
      m8 = nv8;
      out[2] = (d->v0[2] * m8) + ((d->v0[0] * m2) + (d->v0[1] * m5));
    }
  }
  {
    float k, y1, s2, s1, s0, t2, t1, t0, o2, o1, o0;
    o0 = out[0];
    t0 = d->t[0];
    k = halfConstantFloat;
    s0 = o0 + t0;
    out[0] = s0;
    o1 = out[1];
    t1 = d->t[1];
    s1 = o1 + t1;
    out[1] = s1;
    y1 = s1 + k;
    o2 = out[2];
    t2 = d->t[2];
    s2 = o2 + t2;
    out[2] = s2;
    out[1] = y1;
  }
  out += 3;
  if (out == d->v1)
  {
    float m3 = d->m[3];
    float m0 = d->m[0];
    float x = d->v1[0];
    float y = d->v1[1];
    float m4 = d->m[4];
    float m1 = d->m[1];
    float m6 = d->m[6];
    float z = d->v1[2];
    float m7 = d->m[7];
    float m2, m5;
    m5 = d->m[5];
    m2 = d->m[2];
    float m8 = d->m[8];
    out[0] = (z * m6) + ((x * m0) + (y * m3));
    out[1] = (z * m7) + ((x * m1) + (y * m4));
    out[2] = (z * m8) + ((x * m2) + (y * m5));
  }
  else
  {
    nw6 = d->m[6];
    {
      float m6, m0, m3;
      m3 = d->m[3];
      m0 = d->m[0];
      m6 = nw6;
      out[0] = (d->v1[2] * m6) + ((d->v1[0] * m0) + (d->v1[1] * m3));
    }
    new_var = d->m[7];
    {
      float m7, m1, m4;
      m4 = d->m[4];
      m1 = d->m[1];
      m7 = new_var;
      out[1] = (d->v1[2] * m7) + ((d->v1[0] * m1) + (d->v1[1] * m4));
    }
    nw8 = d->m[8];
    {
      float m8, m2, m5;
      m5 = d->m[5];
      m2 = d->m[2];
      m8 = nw8;
      out[2] = (d->v1[2] * m8) + ((d->v1[0] * m2) + (d->v1[1] * m5));
    }
  }
  {
    float k, y1, s2, s1, s0, t2, t1, t0, o2, o1, o0;
    o0 = out[0];
    t0 = d->t[0];
    k = halfConstantFloat;
    s0 = o0 + t0;
    out[0] = s0;
    o1 = out[1];
    t1 = d->t[1];
    s1 = o1 + t1;
    out[1] = s1;
    y1 = s1 + k;
    o2 = out[2];
    t2 = d->t[2];
    s2 = o2 + t2;
    out[2] = s2;
    out[1] = y1;
  }
}
extern "C" int ExhaustTorchMan_init(void *arg0);
extern "C" void initBackfireTextures(void *);
extern "C" void *getNoteTrack(int);
extern "C" int sceneObjectMatchesName(void *, const char *);
extern "C" void *getSceneObjectByName(void *, const char *);
extern "C" char attrExhaustTorchSize[];
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Initializes the "ExhaustTorchMan" object: loads the backfire textures (initBackfireTextures),
 * then sets each note track's exhaust/torch size slot (at +0x1C0, stride 4) to 1.0,
 * overriding it with the engine object's "exhaust_torch_size" when the track has an
 * "engine" property, and finally clears the object's base storage (clearExhaustTorchMan). */
extern "C" int ExhaustTorchMan_init(void *torches) {
    /* The engine property object: slot 0x20 applies a named float property. */
    class EngineObject {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual float apply(const char *name, float value);
    };
    int trackCount;
    void *sizeSlot;
    int trackIndex;
    void *trackObj;
    register float defaultSize;
    initBackfireTextures(torches);
    trackCount = getTrackCount();
    defaultSize = onePointZero; /* 1.0f */
    sizeSlot = torches;
    trackIndex = 0;
    while (trackIndex < trackCount) {
        trackObj = getNoteTrack(trackIndex);
        *(float *)((char *)sizeSlot + 0x1C0) = defaultSize;
        if (sceneObjectMatchesName(trackObj, (const char *)&attrEngine) != 0) {
            trackObj = getSceneObjectByName(trackObj, (const char *)&attrEngine);
            *(float *)((char *)sizeSlot + 0x1C0) = ((EngineObject *)trackObj)->apply(attrExhaustTorchSize, *(float *)((char *)sizeSlot + 0x1C0));
        }
        sizeSlot = (char *)sizeSlot + 4;
        trackIndex += 1;
    }
    clearExhaustTorchMan(torches);
    return (int)torches;
}
#pragma pop

/* Destroys this JASDrumSet::TPerc instance and optionally frees its storage. */
extern "C" void* __dt__Q210JASDrumSet5TPercFv_8029AE88(void* this_, int deleteFlag) {
    if (this_ != 0) {
        releaseTextureRef(*(int*)((char*)this_ + 0x1E4));
        releaseTextureRef(*(int*)((char*)this_ + 0x1E8));
        if (deleteFlag > 0) {
            fn_80128668(this_);
        }
    }
    return this_;
}

/* Clear an ExhaustTorchMan object: zero its per-slot storage (0x1C0 bytes) and its trailing count field at +0x1E0. */
/* Zero an ExhaustTorchMan's per-slot storage (0x1C0 bytes) and its trailing count field at +0x1E0. */ extern "C" int clearExhaustTorchMan(void *torches) {
    memset(torches, 0, 0x1C0);
    *(int *)((char *)torches + 0x1E0) = 0;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" int drawExhaustTorchMan(int managerPtr) {
    /* For a manager with at least one entry, sum the per-entry counts (from getNoteTrack) of
       entries flagged at +0x35, convert its +0x1EC value through setFloatStateStub, then reserve and
       build the two count-sized structures held at +0x1E8 and +0x1E4. */
    if (*(int *)((char *)managerPtr + 0x1E0) >= 1) {
        register void *manager = (void *)managerPtr;
        register void *entry = manager;
        register int totalCount = 0;
        register int entryIndex = 0;
        while (entryIndex < getTrackCount()) {
            if (*(unsigned char *)((char *)entry + 0x35) != 0) {
                void *info = getNoteTrack(entryIndex);
                totalCount += *(int *)((char *)info + 0x24);
            }
            entry = (char *)entry + 0x38;
            entryIndex += 1;
        }
        int rawValue = *(int *)((char *)manager + 0x1EC);
        float ratio = (float)(-rawValue) / lbl_80564618;
        float converted = ((float (*)(float))setFloatStateStub)(ratio);
        DrawList_ResetAndBeginMode2(*(int *)((char *)manager + 0x1E8));
        if (beginDrawListPass(totalCount * 4)) {
            drawNoteSprites(manager);
            DrawList_endMeshPass();
        }
        DrawList_RestoreNormalMode();
        DrawList_ResetAndBeginMode2(*(int *)((char *)manager + 0x1E4));
        if (beginDrawListPass(totalCount * 8)) {
            fn_8029B824(manager);
            DrawList_endMeshPass();
        }
        DrawList_RestoreNormalMode();
        ((float (*)(float))setFloatStateStub)(converted);
    }
}
#pragma pop
extern "C" int GetCarSnapshot(int);
extern "C" void transformPoint(void*, void*, int);
extern "C" void mat33Mul(void*, void*, int);
extern "C" float randFloatBetween(float, float);
extern "C" int randomIntBelow(int);
extern float lbl_80564620;
extern float lbl_805645EC;
extern float lbl_8056461C;
extern "C" void updateRaceEffectSlot(void* manager, int index, void* pose) {
    /* Set or clear one 0x38-byte race-effect slot of the exhaust-torch
     * manager: with a non-null pose, copy its transform into the slot, derive
     * the slot's flicker-scaled size and a random texture frame, and mark the
     * slot active (bumping the active count); with a null pose, clear the
     * slot's active flag and decrement the count. */
    int snapshot;
    char* slot;
    slot = (char*)manager + index * 0x38;
    if (pose != 0) {
        snapshot = GetCarSnapshot(index);
        transformPoint(slot + 0x24, (char*)pose + 0x24, snapshot);
        mat33Mul(slot, pose, snapshot);
        float flicker = onePointZero + randFloatBetween(lbl_80564620, lbl_805645EC);
        float sizeScale = lbl_8056461C * *(float*)((char*)manager + index * 4 + 0x1C0);
        *(float*)(slot + 0x30) = sizeScale * flicker;
        *(unsigned char*)(slot + 0x34) = (unsigned char)randomIntBelow(0x10);
        if (*(unsigned char*)(slot + 0x35) == 0) {
            *(unsigned char*)(slot + 0x35) = 1;
            *(int*)((char*)manager + 0x1E0) += 1;
        }
    } else if (*(unsigned char*)(slot + 0x35) != 0) {
        *(unsigned char*)(slot + 0x35) = 0;
        *(int*)((char*)manager + 0x1E0) -= 1;
    }
}

/* Tail of the ExhaustTorchMan object (0x1FC bytes) that the backfire sprite sheet
 * needs: filled in by initBackfireTextures just below and read by getBackfireTileUV. */
struct ExhaustTorchManSheet {
    char pad_0[0x1E4];
    int faceTexture;  /* +0x1E4: "bfface.tex" handle */
    int edgeTexture;  /* +0x1E8: "bfedge.tex" handle */
    int texGridSize;  /* +0x1EC: cells per side of the sheet, a power of two */
    int texGridShift; /* +0x1F0: log2 of texGridSize, to turn a tile into a row */
    int texRowSpan;   /* +0x1F4: 16 - 2*shift */
    float texStep;    /* +0x1F8: 1.0 / texGridSize, one cell in UV */
};

/* getBackfireTileUV - UV bounds of one cell of the backfire sprite sheet, for the quad
 * that draws tile `tile`: its column (tile & gridSize-1) gives the left U and the
 * right U one texStep further, its row (tile >> gridShift) gives the top V and the
 * bottom V one texStep back. The grid lives in the ExhaustTorchMan object that
 * initBackfireTextures filled in. */
extern "C" void getBackfireTileUV(void *torches, int tile, float *leftU, float *rightU, float *topV, float *bottomV) {
    struct ExhaustTorchManSheet *sheet = (struct ExhaustTorchManSheet *)torches;
    float columnU;
    float rowV;
    columnU = sheet->texStep * (float)(tile & (sheet->texGridSize - 1));
    *leftU = columnU;
    *rightU = columnU + sheet->texStep;
    rowV = sheet->texStep * (float)(tile >> sheet->texGridShift);
    *topV = rowV;
    *bottomV = rowV - sheet->texStep;
}

extern "C" int RegisterTextureByName(const char*, int);
extern "C" int integerSquareRoot(void*, int);
extern "C" int singleBitIndex(void*, int);
extern "C" int Abend_Panic(const char*, ...);
extern "C" int operatorNew(int, const char*);
extern "C" int ExhaustTorchMan_init(void*);
extern "C" int resetBackfireMan(void*);
extern "C" void* getNoteTrack(int);
extern "C" void* getTrackNote(void*, int);
extern "C" int EventUnInstallHandler(void*);
extern "C" int torchFireManEventHandler(void*);
extern "C" void* __dt__Q210JASDrumSet5TPercFv_8029AE88(void*, int);
extern "C" int backfireEventHandler(void*);
extern const char* sBffaceTexName;
extern const char* sBfedgeTexName;
extern const char sBackfirePanicText[];
extern const char lbl_80349550[];
extern double lbl_805645F8;
extern const char* sBffaceTexName, *sBfedgeTexName;
extern const char sBackfirePanicText[], lbl_80349550[];
#pragma dont_inline on
/* Registers the ExhaustTorchMan backfire textures ("bfface.tex"/"bfedge.tex"),
 * checks the texture dimension (0x10) has an integer root that is a power of two
 * (panics otherwise), and caches 1.0/dimension and 16 - 2*shift for the UV code. */
extern "C" void initBackfireTextures(void* torches) {
    char* self = (char*)torches;
    *(int*)(self + 0x1E4) = RegisterTextureByName(sBffaceTexName, 0); /* "bfface.tex" */
    *(int*)(self + 0x1E8) = RegisterTextureByName(sBfedgeTexName, 0); /* "bfedge.tex" */
    if (integerSquareRoot(self + 0x1EC, 0x10) == 0 || singleBitIndex(self + 0x1F0, *(int*)(self + 0x1EC)) == 0) {
        Abend_Panic(sBackfirePanicText); /* "fire: numerical error with backfire textures" */
    }
    int shift = *(int*)(self + 0x1F0);
    *(float*)(self + 0x1F8) = onePointZero / (float)*(int*)(self + 0x1EC);
    *(int*)(self + 0x1F4) = 0x10 - (shift << 1);
}

extern "C" void getBackfireTileUV(void* arg0, int arg1, float* arg2, float* arg3, float* arg4, float* arg5);
extern "C" void updateDrawListActiveFlag(int, int, float, float, float, float, float);
#pragma push
#pragma processor 750
extern "C" void fn_8029B274(void *arg0, float *c, unsigned char arg2, void *arg3, void *arg4, float f, float arg6)
{
  struct V3
  {
    float x;
    float y;
    float z;
  };
  V3 *a = (V3 *) arg3;
  V3 *b = (V3 *) arg4;
  V3 t;
  V3 s;
  V3 r;
  V3 q;
  float sp14;
  float sp10;
  float spC;
  float sp8;
  float neg;
  float h1;
  float h2;
  float px;
  V3 *qp = &q;
  float py;
  float pz;
  float cx;
  float temp;
  float temp2;
  float temp3;
  getBackfireTileUV(arg0, arg2, &sp14, &sp10, &spC, &sp8);
  temp = -f;
  neg = temp;
  cx = c[0];
  temp = c[2];
  temp3 = a->x;
  px = cx + (temp3 * neg);
  temp2 = a->y;
  py = c[1] + (temp2 * (&neg)[0]);
  qp->x = px;
  qp->y = py;
  h1 = lbl_8056460C * f;
  h2 = lbl_805645D8;
  h2 *= f;
  pz = temp + (a->z * neg);
  qp->x = px + (((V3 *) arg4)->x * f);
  qp->y = py + (((V3 *) arg4)->y * f);
  qp->z = pz + (b->z * f);
  r.x = q.x + (a->x * h1);
  r.y = (0, q.y + (a->y * h1));
  if (1)
  {
    r.z = q.z + (h1 * a->z);
    s.x = q.x + (b->x * h2);
    t.x = r.x + (b->x * h2); s.z = q.z + (b->z * h2); s.y = q.y + ((&h2)[0] * b->y);
    t.y = r.y + (((V3 *) arg4)->y * h2);
  }
  t.z = (0, r.z + (((V3 *) arg4)->z * h2));
  updateDrawListActiveFlag(0xC0FFFFFF, 0, q.x, q.y, q.z, sp14, spC);
  updateDrawListActiveFlag(0xC0FFFFFF, 0, r.x, r.y, r.z, sp10, spC);
  updateDrawListActiveFlag(0xC0FFFFFF, 1, s.x, s.y, s.z, (0, sp14), (0, sp8));
  updateDrawListActiveFlag(0xC0FFFFFF, 1, t.x, t.y, t.z, sp10, (0, sp8));
}
#pragma pop

#pragma push
#pragma processor 750
extern "C" void fn_8029B43C(void *arg0, void *entry, unsigned char arg2, float f, float, float, float, float)
{
  float h;
  float b;
  float *p = (float *) entry;
  float v[12];
  float sp14;
  float sp10;
  float spC;
  float sp8;
  float neg;
  float a;
  float h2;
  float b2;
  float c;
  float neg2;
  float a2;
  float c2;
  float temp;
  float temp2;
  getBackfireTileUV(arg0, arg2, &sp14, &sp10, &spC, &sp8);
  temp = -f;
  neg = temp;
  a = p[6];
  temp2 = p[9] + (a * neg);
  b = p[7];
  c = p[8];
  h = lbl_8056460C * f;
  v[1] = p[10] + (b * neg);
  v[0] = temp2;
  v[2] = p[11] + (c * neg);
  v[3] = v[0] + (p[3] * h);
  v[5] = v[2] + (p[5] * h);
  v[4] = v[1] + (p[4] * h);
  v[6] = v[0] + (a * h);
  v[7] = v[1] + (b * h);
  v[8] = v[2] + (c * h);
  v[9] = v[3] + (a * h);
  v[10] = v[4] + (b * h);
  v[11] = v[5] + (c * h);
  updateDrawListActiveFlag(0xC0FFFFFF, 0, v[0], v[1], v[2], sp14, spC);
  updateDrawListActiveFlag(0xC0FFFFFF, 0, v[3], v[4], v[5], (0, sp10), (0, spC));
  updateDrawListActiveFlag(0xC0FFFFFF, 1, v[6], v[7], v[8], (0, sp14), (0, sp8));
  updateDrawListActiveFlag(0xC0FFFFFF, 1, v[9], v[10], v[11], (0, sp10), (0, sp8));
  neg2 = -f;
  a2 = p[0];
  b2 = p[1];
  c2 = p[2];
  v[0] = p[9] + (a2 * neg2);
  h2 = lbl_8056460C * f;
  v[1] = p[10] + (b2 * neg2);
  v[2] = p[11] + (c2 * neg2);
  v[3] = v[0] + (p[3] * h2);
  v[5] = v[2] + (p[5] * h2);
  v[4] = v[1] + (p[4] * h2);
  v[6] = v[0] + (a2 * h2);
  v[7] = v[1] + (b2 * h2);
  v[8] = v[2] + (c2 * h2);
  v[9] = v[3] + (a2 * h2);
  v[10] = v[4] + (b2 * h2);
  v[11] = v[5] + (c2 * h2);
  updateDrawListActiveFlag(0xC0FFFFFF, 0, v[0], v[1], v[2], sp14, spC);
  updateDrawListActiveFlag(0xC0FFFFFF, 0, v[3], v[4], v[5], (0, sp10), (0, spC));
  updateDrawListActiveFlag(0xC0FFFFFF, 1, v[6], v[7], v[8], (0, sp14), (0, sp8));
  updateDrawListActiveFlag(0xC0FFFFFF, 1, v[9], v[10], v[11], (0, sp10), (0, sp8));
}
#pragma pop
/* One 0x38-byte drawing slot per track of the note renderer: the object the
 * drawNoteSprites / fn_8029B824 / resetBackfireMan family walks starts with an array
 * of these, getTrackCount() of them, one per track. */
struct NoteSlot {
    Vec3f xAxis;          /* 0x00 transform, the note's with the track's applied */
    Vec3f yAxis;          /* 0x0C */
    Vec3f zAxis;          /* 0x18 */
    Vec3f position;       /* 0x24 where the sprite is placed */
    volatile float scale; /* 0x30 sprite size; read again after the calls below */
    unsigned char cell;   /* 0x34 which cell of the sprite sheet to draw */
    unsigned char inUse;  /* 0x35 the track has something to draw */
    unsigned char pad_36[2];
};

/* getNoteTrack's track record; only the number of notes it holds is read here. */
struct Track {
    unsigned char pad_0[0x24];
    int noteCount; /* 0x24 */
};

/* getTrackNote's note: the transform the track's own matrix is applied to. */
struct Note {
    Vec3f xAxis;    /* 0x00 */
    Vec3f yAxis;    /* 0x0C */
    Vec3f zAxis;    /* 0x18 */
    Vec3f position; /* 0x24 */
};

/* One track's backfire.  The BackfireMan walks its slots with a 0x14 stride from
 * the start of the object, so a slot begins four bytes into that stride (where
 * the ExhaustTorchMan pointer sits for the first one). */
struct BackfireSlot {
    int state;      /* +0x00: 0 none, 1 waiting, 2 burning, 3 going out; bit 0x10 = do not repeat */
    float rate;     /* +0x04: how long this backfire burns */
    float timer;    /* +0x08: time left of it */
    int sequence;   /* +0x0C: which note of the track comes next */
    void *note;     /* +0x10: the note the backfire is lit on */
};

/* The "BackfireMan" object (gBackfireMan, 0xA4 bytes, built by constructBackfireMan): the
 * "ExhaustTorchMan" it drives is at +0 and getTrackCount() backfire slots follow
 * from +4. */
struct BackfireMan {
    void *torches;              /* +0x00: the ExhaustTorchMan object */
    struct BackfireSlot slot[1]; /* +0x04: one per track */
};

extern "C" void *DrawList_getCurrentMatrix(void);
extern "C" void fn_8029B274(void *arg0, float *arg1, unsigned char arg2, void *arg3, void *arg4, float farg0, float arg6);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
/* Draws one sprite per note now playing: for each switched-on track, place the sprite at the note's transformed position offset along the slot's up axis by its scale, and hand it to fn_8029B274 to emit the camera-facing quad. */ extern "C" void drawNoteSprites(void *manager) {
    float center[3];
    int trackMatrix;
    struct NoteSlot *entry;
    struct NoteSlot *slot;
    float *viewRight;
    float *viewUp;
    int trackIndex;
    struct Track *track;
    int noteCount;
    int noteIndex;
    struct Note *note;
    float sizeFactor;
    float scale;
    float finalScale;
    viewRight = (float *)DrawList_getCurrentMatrix();
    viewUp = (float *)((char *)DrawList_getCurrentMatrix() + 0xC);
    sizeFactor = lbl_805645C8;
    entry = (struct NoteSlot *)manager;
    slot = (struct NoteSlot *)manager;
    trackIndex = 0;
    while (trackIndex < getTrackCount()) {
        if (entry->inUse != 0) {
            track = (struct Track *)getNoteTrack(trackIndex);
            noteCount = track->noteCount;
            noteIndex = 0;
            while (noteIndex < noteCount) {
                note = (struct Note *)getTrackNote(track, noteIndex);
                trackMatrix = GetCarSnapshot(trackIndex);
                transformPoint(&slot->position, &note->position, trackMatrix);
                mat33Mul(slot, note, trackMatrix);
                scale = entry->scale;
                center[0] = slot->position.x + slot->yAxis.x * scale;
                center[1] = slot->position.y + slot->yAxis.y * scale;
                center[2] = slot->position.z + slot->yAxis.z * scale;
                finalScale = entry->scale;
                fn_8029B274(manager, center, entry->cell, viewRight, viewUp, sizeFactor * finalScale, scale);
                ++noteIndex;
            }
        }
        entry++;
        slot++;
        ++trackIndex;
    }
}
#pragma pop
extern "C" void* getTrackNote(void*, int);
extern "C" void fn_8029B43C(void*, void*, unsigned char, float, float, float, float, float);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
extern "C" void fn_8029B824(void *arg0)
{
  unsigned int value;
  char *item;
  int i;
  char *entry;
  void *info;
  int count;
  int j;
  void *object;
  float scale;
  float az;
  float x;
  float y;
  float z;
  float scratch[12];
  entry = (char *) arg0;
  item = (char *) arg0;
  i = 0;
  while (i < getTrackCount())
  {
    if ((*((unsigned char *) (entry + 0x35))) != 0)
    {
      info = getNoteTrack(i);
      count = *((int *) (((char *) info) + 0x24));
      j = 0;
      while (j < count)
      {
        object = getTrackNote(info, j);
        value = GetCarSnapshot(i);
        transformPoint(item + 0x24, ((char *) object) + 0x24, value);
        mat33Mul(item, object, value);
        scale = *((float *) (entry + 0x30));
        az = (*((float *) (item + 0x14))) * scale;
        x = (*((float *) (item + 0x24))) + ((*((float *) (item + 0x0C))) * scale);
        z = (*((float *) (item + 0x2C))) + az;
        y = (*((float *) (item + 0x28))) + ((*((float *) (item + 0x10))) * scale);
        scratch[6] = x;
        scratch[1] = y;
        scratch[5] = z;
        fn_8029B43C(arg0, entry, *((unsigned char *) (entry + 0x34)), scale, az, y, scratch[6], (*((float *) (item + 0x0C))) * scale);
        ++j;
      }

    }
    entry += 0x38;
    item += 0x38;
    ++i;
  }

}
#pragma pop
/* Allocates and constructs the BackfireMan (0x1FC bytes, tagged "ExhaustTorchMan"): initializes its ExhaustTorchMan, stores it, registers backfireEventHandler on event slot 4, resets per-track backfire state, and returns the BackfireMan. */
/* Construct a BackfireMan (0x1FC bytes, tagged "ExhaustTorchMan"): allocate and init it, store it at *self, register backfireEventHandler on event slot 4, reset per-track backfire state, return self. */ extern "C" void* constructBackfireMan(void* self) {
    int backfireMan = operatorNew(0x1FC, lbl_80349550);
    if (backfireMan != 0) {
        backfireMan = ExhaustTorchMan_init((void*)backfireMan);
    }
    *(int*)self = backfireMan;
    Event_RegisterHandler((void*)backfireEventHandler, 4);
    resetBackfireMan(self);
    return self;
}

extern "C" void createTorchFireEffect(void *);
extern "C" int torchFireManEventHandler(void*);
extern "C" int Event_RegisterHandler(void*, int);

/* Destroy the BackfireMan object: unregister the per-frame backfire callback,
   delete the owned ExhaustTorchMan at offset 0, then free this object when the
   deleting-destructor flag is set. */
void* destroyBackfireMan(void* backfireMan, int deletingFlag) {
    if (backfireMan != 0) {
        EventUnInstallHandler((void*)backfireEventHandler);
        ((void (*)(void*, int))__dt__Q210JASDrumSet5TPercFv_8029AE88)(*(void**)backfireMan, 1);
        if (deletingFlag > 0) {
            fn_80128668(backfireMan);
        }
    }
    return backfireMan;
}

extern "C" int clearExhaustTorchMan(void *);
#pragma use_lmw_stmw off
/* Start the BackfireMan over for a new race: a track only waits for a backfire
 * while it has notes to light one on (getNoteTrack's note count at +0x24), the
 * note each slot was holding is dropped, and the ExhaustTorchMan the BackfireMan
 * drives is wiped clean. */
extern "C" int resetBackfireMan(void *backfireMan) {
    char *entry = (char *)backfireMan;
    int trackIndex = 0;
    char *base = (char *)backfireMan;
    int none = 0;
    int waiting = 1;
    while (trackIndex < getTrackCount()) {
        struct Track *track = (struct Track *)getNoteTrack(trackIndex);
        if (track->noteCount > 0) {
            ((struct BackfireSlot *)(entry + 4))->state = waiting;
        } else {
            ((struct BackfireSlot *)(entry + 4))->state = none;
        }
        ((struct BackfireSlot *)(entry + 4))->note = (void *)none;
        entry += 0x14;
        trackIndex++;
    }
    return clearExhaustTorchMan(((struct BackfireMan *)base)->torches);
}
#pragma use_lmw_stmw reset
/* Tick the backfire system: pass the ExhaustTorchMan manager pointer stored at +0 to drawExhaustTorchMan for this frame. */ extern "C" void tickBackfireManager(void* backfireMan) {
    /* Tick the backfire system: load the ExhaustTorchMan pointer stored at +0 of
       the BackfireMan object and pass it on to be rebuilt for this frame. */
    drawExhaustTorchMan(*(int*)backfireMan);
}

extern "C" void *getTrackNote(void *, int);
extern "C" int lbl_802FA9F0[];
extern float lbl_805645C4;
#pragma push
#pragma opt_dead_code off
extern "C" void updateBackfireRecord(void *__restrict arg0, void *__restrict arg1) {
    struct Args {
        int index;
        float rate;
        int unused;
        int value;
    };
    int count;
    int index;
    char *record;
    int size;
    void *info;
    int value;
    u32 flag;

    if (((const Args *)arg1)->index < 0)
        return;
    count = getTrackCount();
    index = ((const Args *)arg1)->index;
    if (index >= count)
        return;
    record = (char *)arg0 + index * 0x14;
    flag = *(u32 *)(record + 4) & 0xF;
    if (flag == 1U || flag == 1U) {
        info = getNoteTrack(index);
        index = ((const Args *)arg1)->index;
        value = ((const Args *)arg1)->value;
        size = *(int *)((char *)info + 0x24);
        record = (char *)arg0 + index * 0x14;
        if (value < 0) {
            *(int *)(record + 4) = 2;
            *(float *)(record + 8) = ((const Args *)arg1)->rate;
            *(float *)(record + 0xC) = randFloatBetween(halfConstantFloat, onePointZero);
            value = randomIntBelow(size);
            *(int *)(record + 0x10) = value;
            value = ((int *)lbl_802FA9F0)[value] % size;
            *(int *)(record + 0x14) = (int)getTrackNote(info, value);
        } else {
            *(int *)(record + 4) = 0x12;
            *(float *)(record + 8) = ((const Args *)arg1)->rate;
            *(float *)(record + 0xC) = randFloatBetween(lbl_805645C4, lbl_805645C0);
            *(int *)(record + 0x10) = 0;
            value = ((const Args *)arg1)->value % size;
            *(int *)(record + 0x14) = (int)getTrackNote(info, value);
        }
    }
}
/* Advance one 0x14-byte behaviour record in 'mgr' (record 'recordIndex'). 'update' == 0
   resets the record's state and clears its item pointer; otherwise a state-3 record becomes 1
   and a state-2 record waits out its cooldown before picking a pseudo-random item from the
   table for this index. Always notifies the owner through updateRaceEffectSlot with the record's item. */
/* Advance one 0x14-byte race-effect record: update==0 resets its state and clears its item; otherwise state 3 becomes 1, and a state-2 record waits out its cooldown before picking a pseudo-random note item from the track's note table. Always reports the record's item to the owner via updateRaceEffectSlot. */ extern "C" void updateRaceEffectRecord(void *__restrict mgr, void *__restrict recordIndex, int update) {
    void *base = mgr;
    char *record = (char *)base + (int)recordIndex * 0x14;
    int idx = (int)recordIndex;
    unsigned int state;
    if (update == 0) {
        if (*(int *)(record + 4) != 0) *(int *)(record + 4) = 3;
        *(int *)(record + 0x14) = 0;
        goto done;
    }
    state = *(unsigned int *)(record + 4);
    if (state == 3) {
        *(int *)(record + 4) = 1;
        goto done;
    }
    if ((state & 0xF) != 2) goto done;
    float deltaTime = readFrameTime();
    float threshold = zeroConstantFloat;
    float currentTime = *(float *)(record + 0xC);
    float elapsed = currentTime - deltaTime;
    *(float *)(record + 0xC) = elapsed;
    if (elapsed < threshold) {
        *(int *)(record + 4) = 1;
        *(float *)(record + 0xC) = threshold;
        *(int *)(record + 0x14) = 0;
        goto done;
    }
    if ((*(unsigned int *)(record + 4) & 0x10) != 0) goto done;
    if (randomIntBelow(0x28) != 0) goto done;
    void *info = getNoteTrack(idx);
    int size = *(int *)((char *)info + 0x24);
    int sequence = *(int *)(record + 0x10) + 1;
    sequence %= 8;
    int seed = ((int *)lbl_802FA9F0)[sequence];
    *(int *)(record + 0x10) = sequence;
    int value = seed % size;
    *(void **)(record + 0x14) = getTrackNote(info, value);
done:
    updateRaceEffectSlot(*(void **)base, idx, *(void **)(record + 0x14));
}

#pragma scheduling on

#pragma scheduling off
/* Construct a TorchFireMan: create its torch fire effect, register the event-9 handler, return it. */ extern "C" int constructTorchFireMan(int torchFireMan) {
    /* Construct a TorchFireMan: build the "torch fire" effect it owns, register
       torchFireManEventHandler as the event-9 callback, and return the object. */
    createTorchFireEffect((void*)torchFireMan);
    Event_RegisterHandler((void*)torchFireManEventHandler, 9);
    return torchFireMan;
}
#pragma scheduling reset
/* Destructor for the TorchFireMan object: unregister its event handler, destroy its owned effect, and free the object when deleteSelf is set. */ extern "C" void* destroyTorchFireMan(void* torchFireMan, int deleteSelf) {
    /* Destructor-like cleanup: unregister callback torchFireManEventHandler, destroy the owned
       child object at offset 0, and optionally free this object. */
    if (torchFireMan != 0) {
        EventUnInstallHandler((void*)torchFireManEventHandler);
        destroyEffect(*(void**)torchFireMan);
        if (deleteSelf > 0) fn_80128668(torchFireMan);
    }
    return torchFireMan;
}

extern "C" void createTorchFireEffect(void *);
extern "C" int Event_RegisterHandler(void*, int);
extern "C" int torchFireManEventHandler(void*);
extern "C" void* getNoteTrack(int);
extern "C" int getTrackCount(void);
extern "C" int clearExhaustTorchMan(void*);
extern "C" int drawExhaustTorchMan(int);
/* Clear the TorchFireMan's active fire-effect count (+0xA4) at the start of a frame. */ extern "C" void clearTorchFireCount(void *torchFireMan) {
    /* Clear the TorchFireMan's active fire-effect count (+0xA4) at the start of a frame. */
    *(int *)((char *)torchFireMan + 0xA4) = 0;
}

extern "C" void spawnMiscEffect(void*, float*);
extern "C" void createTorchFireEffect(void *);
extern "C" int Event_RegisterHandler(void*, int);
extern "C" int torchFireManEventHandler(void*);
extern "C" void* getNoteTrack(int);
extern "C" int getTrackCount(void);
extern "C" int clearExhaustTorchMan(void*);
#pragma scheduling invalid_target
/* Spawn fire effects for every active record in the TorchFireMan's fire list. */
extern "C" void spawnTorchFireEffects(void* torchFireMan) {
    float basePos[3];
    char* fireRecord = (char*)torchFireMan + 4;
    int recordIndex = 0;
    basePos[0] = 0.0f;
    basePos[1] = 0.0f;
    basePos[2] = 0.0f;
    while (recordIndex < *(int*)((char*)torchFireMan + 0xA4)) {
        if (*(unsigned char*)(fireRecord + 0x10)) {
            spawnMiscEffect(fireRecord, basePos);
            ((void (*)(void *, void *, float *))emitEffectEntryFullSpread)(*(void**)torchFireMan, fireRecord, basePos);
        }
        fireRecord += 0x14;
        recordIndex++;
    }
}
#pragma scheduling on
extern "C" void releaseTextureRef(int);
extern float minusOneConstant;
extern "C" void setBoostFireSlotLifetime(void*, void*);
extern "C" void updateBackfireRecord(void*, void*);
extern "C" int boostFireStartEventHandler(int*);
extern "C" int boostFireActivateEventHandler(int*);
extern "C" void* createFXSequence(char*);
#pragma push
#pragma processor 750
#pragma scheduling on
#pragma dont_inline off
#pragma auto_inline on
struct TorchFireRecord {
    unsigned int f0;
    unsigned int f4;
    unsigned int f8;
    unsigned int key;
    unsigned char flag;
};
struct TorchFireMan {
    void *owner;
    TorchFireRecord recs[8];
    int count;
};
extern "C" void updateTorchFireRecord(void*, void*);
void updateTorchFireRecord(void *arg0, void *arg1)
{
  register char *scan = (char *) arg0;
  register int count = *((int *) (((char *) arg0) + 0xA4));
  register unsigned int key;
  register int i = 0;
  for (; i < count; ++i)
  {
    key = *((volatile unsigned int *) (((char *) arg1) + 0xC));
    if (key == (*((unsigned int *) (scan + 0x10))))
    {
      i *= 0x14;
      register unsigned int c;
      register unsigned int b;
      register unsigned int a;
      a = *((volatile unsigned int *) arg1);
      b = *((volatile unsigned int *) (((char *) arg1) + 4));
      c = *((volatile unsigned int *) (((char *) arg1) + 8));
      char *dst = (char *) arg0;
      dst += i;
      *((unsigned int *) (dst + 4)) = a;
      register unsigned char d = *((volatile unsigned char *) (((char *) arg1) + 0x10));
      *((unsigned int *) (dst + 8)) = b;
      *((unsigned int *) (dst + 0xC)) = c;
      *((unsigned int *) (dst + 0x10)) = key;
      *((unsigned char *) (dst + 0x14)) = d;
      return;
    }
    scan += 0x14;
  }

  key = count * 0x14;
  char *dst = (char *) arg0;
  dst += key;
  register unsigned int a = *((volatile unsigned int *) arg1);
  register unsigned int b = *((volatile unsigned int *) (((char *) arg1) + 4));
  register unsigned int c = (0, *((volatile unsigned int *) (((char *) arg1) + 8)));
  *((unsigned int *) (dst + 4)) = a;
  key = *((volatile unsigned int *) (((char *) arg1) + 0xC));
  *((unsigned int *) (dst + 8)) = b;
  register unsigned char d = *((volatile unsigned char *) (((char *) arg1) + 0x10));
  *((unsigned int *) (dst + 0xC)) = c;
  *((unsigned int *) (dst + 0x10)) = key;
  *((unsigned char *) (dst + 0x14)) = d;
  *((int *) (((char *) arg0) + 0xA4)) = (*((int *) (((char *) arg0) + 0xA4))) + 1;
}
#pragma pop
/* Build and create the "torch fire" effect (sTorchFireEffectName), storing the result in out. */
extern "C" void createTorchFireEffect(void *effectOut) {
    unsigned char argsBuffer[0xA8];
    float b4, b0, g, f, e, d, y, x, c;
    int one, size, size2, count;
    clearEffectArgs(argsBuffer + 0x18);
    x = onePointZero;
    one = 1;
    y = lbl_805645E4;
    size = 0xC0;
    b0 = lbl_805645B0;
    b4 = lbl_805645B4;
    size2 = 0x40;
    c = halfConstantFloat;
    count = 2;
    d = zeroConstantFloat;
    e = lbl_805645A0;
    f = lbl_805645A8;
    g = lbl_805645AC;
    *(int*)(argsBuffer + 0x18 + 0x04) = size;
    *(float*)(argsBuffer + 0x18 + 0x08) = c;
    *(float*)(argsBuffer + 0x18 + 0x0C) = x;
    *(int*)(argsBuffer + 0x18 + 0x00) = one;
    *(float*)(argsBuffer + 0x0C) = y;
    *(float*)(argsBuffer + 0x10) = y;
    *(float*)(argsBuffer + 0x14) = y;
    *(float*)(argsBuffer + 0x18 + 0x10) = y;
    *(float*)(argsBuffer + 0x18 + 0x14) = y;
    *(float*)(argsBuffer + 0x18 + 0x18) = y;
    *(float*)(argsBuffer + 0x00) = x;
    *(float*)(argsBuffer + 0x04) = x;
    *(float*)(argsBuffer + 0x08) = x;
    *(float*)(argsBuffer + 0x18 + 0x1C) = x;
    *(float*)(argsBuffer + 0x18 + 0x20) = x;
    *(float*)(argsBuffer + 0x18 + 0x24) = x;
    *(float*)(argsBuffer + 0x18 + 0x28) = d;
    *(float*)(argsBuffer + 0x18 + 0x30) = e;
    *(float*)(argsBuffer + 0x18 + 0x50) = c;
    *(float*)(argsBuffer + 0x18 + 0x54) = y;
    *(float*)(argsBuffer + 0x18 + 0x58) = f;
    *(float*)(argsBuffer + 0x18 + 0x5C) = g;
    *(float*)(argsBuffer + 0x18 + 0x70) = b0;
    *(float*)(argsBuffer + 0x18 + 0x68) = b0;
    *(float*)(argsBuffer + 0x18 + 0x60) = b0;
    *(float*)(argsBuffer + 0x18 + 0x74) = b4;
    *(float*)(argsBuffer + 0x18 + 0x6C) = b4;
    *(float*)(argsBuffer + 0x18 + 0x64) = b4;
    *(float*)(argsBuffer + 0x18 + 0x80) = x;
    *(int*)(argsBuffer + 0x18 + 0x84) = size2;
    argsBuffer[0x18 + 0x88] = one;
    *(int*)(argsBuffer + 0x18 + 0x44) = count;
    argsBuffer[0x18 + 0x89] = one;
    *(void**)effectOut = ((void* (*)(void*, void*, void*))createParticleEffect)(argsBuffer + 0x18, sTorchFireEffectName, gEffectTextureRef);
}
#pragma scheduling on
/* Per-frame backfire event handler: apply the payload backfire request to the global backfire table, then report the 16 payload bytes consumed. */ int backfireEventHandler(void* backfireRequest) {
    /* Per-frame backfire event handler registered for event type 4 by the
     * BackfireMan constructor: interpret the payload as a backfire request and
     * apply it to the matching record of the global backfire table, then report
     * the 16 payload bytes consumed. */
    updateBackfireRecord(gBackfireMan, backfireRequest);
    return 0x10;
}

extern void* gBoostFireEffects;
#pragma dont_inline on
/* Event 0xD handler of the boost-fire effect manager: read a slot index from
 * the 4-byte payload and reset that slot's lifetime to its 1.0s default. */
extern "C" int boostFireStartEventHandler(int *__restrict payload) {
    int slotIndex = *payload;
    setBoostFireSlotLifetime(gBoostFireEffects, (void *)slotIndex);
    return 4;
}
#pragma dont_inline reset
/* Event 0xE handler of the boost-fire effect manager: read a slot index from
 * the 4-byte payload, mark that slot active (+0x28) and report the payload bytes consumed. */
extern "C" int boostFireActivateEventHandler(int *__restrict payload) {
    int slotIndex = *payload;
    markBoostFireSlotActive(gBoostFireEffects, (void *)slotIndex);
    return 4;
}

  extern "C" void setRaceEffectEntryEnabled(void*, void*, int);
    extern "C" void updateRaceEffectRecord(void*, void*, int);
  extern "C" void updateVehicleShadow(void*, int, int);
extern "C" void updateBoostFireTrail(void* effectsManager, int slotIndex, void* racerRecord, float frameTime, float nearRacerDist);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
/* Updates per-entry animation/effect state for a batch of entries when delta time is non-zero. */
/* Updates per-entry animation/effect state for a batch of 0x10-byte entries when frame delta time is non-zero. */ extern "C" void updateRaceEffectEntries(void *entries, int count) {
    float temp_f31 = readFrameTime();
    if ((float)__fabs((double)temp_f31) <= s_floatEpsilon) {
        return;
    }
    int i = 0;
    while (i < count) {
        void *data = *(void **)entries;
        void *obj = *(void **)((char *)entries + 4);
        unsigned char flag = *(unsigned char *)((char *)entries + 0xC);
        void *ctx = gEffectSystem;
        int enabled = (flag != 0 && *(int *)((char *)data + 0x5C) == 0xB) ? 1 : 0;
        setRaceEffectEntryEnabled(ctx, obj, enabled);
        updateRaceEffectRecord(gBackfireMan, obj, flag);
        if (gVehicleShadowState != 0) {
            int enabled2 = (flag != 0 && *(int *)((char *)data + 0x5C) == 0xC) ? 1 : 0;
            ((void (*)(void *, void *, int))updateVehicleShadow)(gVehicleShadowState, obj, enabled2);
        }
        if (gBoostFireEffects != 0) {
            ((void (*)(void *, void *, void *, float, float))updateBoostFireTrail)(gBoostFireEffects, obj, data, temp_f31, *(float *)((char *)entries + 8));
        }
        entries = (char *)entries + 0x10;
        i += 1;
    }
}
#pragma pop
/* Event-9 handler: add or update the 0x14-byte record for eventEntry in the gTorchFireMan UI state table, then report the record size 0x14. */ int torchFireManEventHandler(void* eventEntry) {
    // Add or update a 0x14-byte record (keyed by entry+0xC) in the UI state table
    // gTorchFireMan via updateTorchFireRecord, then report that record size to the caller.
    updateTorchFireRecord(gTorchFireMan, eventEntry);
    return 0x14;
}
#include "types.h"
extern "C" float halfConstantFloat;
extern "C" float lbl_805645C8;
extern "C" float lbl_805645E8;
extern "C" void* setupBoostFireEffects(void*);
extern "C" void* getSceneState(void);

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void *fn_802988A4(void *arg0)
{
  struct Local
  {
    volatile float sp8;
    volatile float spC;
    volatile float sp10;
    volatile int sp14;
    volatile int sp18;
    volatile int sp1C;
    volatile float sp20;
    volatile float sp24;
    volatile float sp28;
    volatile float sp2C;
    volatile float sp30;
    volatile float sp34;
  } frame;
  int *srcPtr;
  int off;
  int count;
  int i;
  float f31v;
  float f30v;
  void *info;
  count = getTrackCount();
  {
    void *mem = operatorNewArray((count << 5) + 0x10, &lbl_803494A4);
    *((void **) arg0) = constructNewArray(mem, (void (*)()) (&noopNoteTrackEntryCtor), 0, 0x20, count);
  }
  f30v = 0.0f;
  f31v = -1.0f;
  srcPtr = (int *) ((void *) (&frame.sp14));
  for (i = 0, off = 0; i < count; i++, off += 0x20)
  {
    int tSp10;
    int tSpC;
    int tSp8;
    info = getNoteTrack(i);
    if (sceneObjectMatchesName(info, (const char *) (&attrEngine)) != 0)
    {
      float t2C;
      float t30;
      float t34;
      ((void (*)(void *, void *, int, int)) getModelEffectVector)((void *) (&frame.sp2C), info, (int) (&attrEngine), (int) (&lbl_8055CA98));
      {
        char *dest = ((char *) (*((void **) arg0))) + off;
        t2C = frame.sp2C;
        frame.sp8 = f30v;
        *((float *) dest) = t2C;
        tSp8 = *((volatile int *) ((volatile void *) (&frame.sp8)));
        t30 = frame.sp30;
        frame.spC = f30v;
        *((float *) (dest + 4)) = t30;
        tSpC = *((volatile int *) ((volatile void *) (&frame.spC)));
        t34 = frame.sp34;
        frame.sp10 = f30v;
        *((float *) (dest + 8)) = t34;
        tSp10 = *((volatile int *) ((volatile void *) (&frame.sp10)));
        frame.sp14 = tSp8;
        frame.sp18 = tSpC;
        frame.sp1C = tSp10;
      }
      ((void (*)(void *, void *, int, int, void *)) getModelFeatureVector)((void *) (&frame.sp20), info, (int) (&attrEngine), (int) (&lbl_8055CA9C), srcPtr);
      {
        char *d = ((char *) (*((void **) arg0))) + off;
        *((float *) ((((char *) (*((void **) arg0))) + off) + 0xC)) = frame.sp20;
        *((float *) (d + 0x10)) = frame.sp24;
        *((float *) (d + 0x14)) = frame.sp28;
      }
      *((char *) ((((char *) (*((void **) arg0))) + off) + 0x18)) = 1;
    }
    else
    {
      *((char *) ((((char *) (*((void **) arg0))) + off) + 0x18)) = 0;
    }
    *((char *) ((((char *) (*((void **) arg0))) + off) + 0x19)) = 0;
    *((float *) ((((char *) (*((void **) arg0))) + off) + 0x1C)) = f31v;
  }

  createEngineFireEffect(arg0);
  *((void **) (((char *) arg0) + 8)) = createFXSequence((char *) (&lbl_803494B8));
  return arg0;
}
#pragma pop
extern "C" void registerCarCallback(void*);
extern "C" char lbl_80349408[];

