#include "revolution/BTE/stack/include/btm_api.h"
#include "revolution/BTE/stack/btm/btm_int.h"
#include "revolution/BTE/gki/common/gki.h"
extern "C" void emitEffectEntryFullSpread(void*, void*);
extern "C" void PSVECCrossProduct(const f32 *, const f32 *, f32 *);
extern "C" double cos(double);
extern "C" double sin(double);
extern "C" f32 dotProduct3(f32, f32, f32, f32, f32, f32);
static inline void mulMat33_802A2434(f32 *dst, const f32 *left, const f32 *right) {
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
extern "C" void createMudTrailEffect(void *arg0, s32 arg1);
static inline void MtxMultVecLocal(const unsigned char *m, const f32 *src, f32 *dst) {
    if (src == dst) {
        f32 m10 = *(f32 *)(m + 0xC);
        f32 m00 = *(f32 *)m;
        f32 m11 = *(f32 *)(m + 0x10);
        f32 m01 = *(f32 *)(m + 4);
        f32 m12 = *(f32 *)(m + 0x14);
        f32 m02 = *(f32 *)(m + 8);
        f32 m20 = *(f32 *)(m + 0x18);
        f32 m21 = *(f32 *)(m + 0x1C);
        f32 m22 = *(f32 *)(m + 0x20);
        f32 t0 = src[2] * m20 + (src[0] * m00 + src[1] * m10);
        f32 t1 = src[2] * m21 + (src[0] * m01 + src[1] * m11);
        f32 t2 = src[2] * m22 + (src[0] * m02 + src[1] * m12);
        dst[0] = t0;
        dst[1] = t1;
        dst[2] = t2;
    } else {
        f32 m10 = *(f32 *)(m + 0xC);
        f32 m00 = *(f32 *)m;
        f32 m20 = *(f32 *)(m + 0x18);
        dst[0] = src[2] * m20 + (src[0] * m00 + src[1] * m10);
        f32 m11 = *(f32 *)(m + 0x10);
        f32 m01 = *(f32 *)(m + 4);
        f32 m21 = *(f32 *)(m + 0x1C);
        dst[1] = src[2] * m21 + (src[0] * m01 + src[1] * m11);
        f32 m12 = *(f32 *)(m + 0x14);
        f32 m02 = *(f32 *)(m + 8);
        f32 m22 = *(f32 *)(m + 0x20);
        dst[2] = src[2] * m22 + (src[0] * m02 + src[1] * m12);
    }
}
static inline void MtxMultVecLocal2(const f32 *pose, const f32 *src, f32 *dst) {
    if (dst == src) {
        f32 m10 = pose[3];
        f32 m11 = pose[4];
        f32 m12 = pose[5];
        f32 m00 = pose[0];
        f32 m01 = pose[1];
        f32 m02 = pose[2];
        f32 m20 = pose[6];
        f32 m21 = pose[7];
        f32 m22 = pose[8];
        f32 x = src[0];
        f32 y = src[1];
        f32 z = src[2];
        dst[0] = (z * m20) + ((x * m00) + (y * m10));
        dst[1] = (z * m21) + ((x * m01) + (y * m11));
        dst[2] = (z * m22) + ((x * m02) + (y * m12));
    } else {
        f32 m10 = pose[3];
        f32 m00 = pose[0];
        f32 m20 = pose[6];
        dst[0] = (src[2] * m20) + ((src[0] * m00) + (src[1] * m10));
        f32 m11 = pose[4];
        f32 m01 = pose[1];
        f32 m21 = pose[7];
        dst[1] = (src[2] * m21) + ((dst[0] * m01) + (src[1] * m11));
        f32 m12 = pose[5];
        f32 m02 = pose[2];
        f32 m22 = pose[8];
        dst[2] = (src[2] * m22) + ((dst[0] * m02) + (dst[1] * m12));
    }
}
static inline void MtxMultVecAdd_802A3E58(const f32 *m, const f32 *src, f32 *dst) {
    if (src == dst) {
        f32 m10 = m[3], m11 = m[4], m12 = m[5];
        f32 m00 = m[0], m01 = m[1], m02 = m[2];
        f32 m20 = m[6], m21 = m[7], m22 = m[8];
        f32 x = src[0], y = src[1], z = src[2];
        dst[0] = (z * m20) + ((x * m00) + (y * m10));
        dst[1] = (z * m21) + ((x * m01) + (y * m11));
        dst[2] = (z * m22) + ((x * m02) + (y * m12));
    } else {
        f32 m10 = m[3], m00 = m[0], m20 = m[6];
        dst[0] = (src[2] * m20) + ((src[0] * m00) + (src[1] * m10));
        f32 m11 = m[4], m01 = m[1], m21 = m[7];
        dst[1] = (src[2] * m21) + ((src[0] * m01) + (src[1] * m11));
        f32 m12 = m[5], m02 = m[2], m22 = m[8];
        dst[2] = (src[2] * m22) + ((src[0] * m02) + (src[1] * m12));
    }
    dst[0] += m[9];
    dst[1] += m[10];
    dst[2] += m[11];
}
extern "C" f32 setFloatStateStub(f32);
extern "C" void DrawList_ResetAndBeginMode2(void*);
extern "C" void DrawList_RestoreNormalMode(void);
extern "C" int beginParticleMeshPass(void*);
extern "C" void endParticleDraw(void);
extern "C" void drawBillboardParticle(unsigned int, int, f32, f32, f32, f32);
extern "C" f32 lbl_8056483C;
extern "C" void emitEffectEntryJittered(int, f32 *, f32 *, f32);
extern "C" f32 randFloatInRange(s32, f32, f32);
extern "C" f32 lbl_80564750, lbl_8056476C, lbl_805647C4, lbl_805647DC, lbl_80564804;
extern "C" f32 lbl_805647D4, lbl_805647F4, lbl_80564798, lbl_8056479C, lbl_80564760, lbl_805647BC, lbl_805647EC, lbl_805647AC, lbl_805647F8, lbl_805647FC, lbl_80564800, lbl_805647B4;
extern "C" char lbl_80349A54[];
extern "C" s32 createParticleEffect(void *, void *, s32, s32);

extern "C" void createWaterTrailEffect(void* arg0, s32 arg1);

extern "C" int s_sandTrailHandlerVtable[];

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern "C" s32 fn_80128668(void);
extern "C" void destroyEffect(void*);
extern "C" int lbl_80349B28[];
extern "C" void* s_terrainTrailHandlers[];
extern "C" int EventUnInstallHandler(void*);
extern "C" s32 terrainTrailEventHandler(void*);
extern "C" void destroyCachedTrailEffect(void);
extern "C" f32 s_terrainTrailSpeedThreshold; extern "C" f32 lbl_8056472C, lbl_80564750, lbl_80564788, lbl_805647E8, lbl_805647EC, lbl_805647F0, lbl_805647C4; extern "C" char lbl_80349A40[]; 
extern "C" const char lbl_80349A28[];
extern "C" const char trailGrassEffectName[];
extern "C" f32 lbl_80564808, lbl_8056480C, lbl_80564810, lbl_80564814;
extern "C" f32 lbl_80564798, lbl_8056479C, lbl_805647A8, lbl_805647B4, lbl_805647B8, lbl_805647BC;
extern "C" f32 lbl_80564730, lbl_80564734, lbl_80564740, zeroFloatConstant, lbl_8056475C, lbl_80564760, lbl_80564764, lbl_805647A0, lbl_805647A4;
extern "C" int lbl_80349A00[], mediumTrailDustEffectName[];
extern "C" f32 lbl_805647AC, lbl_805647B0;
extern "C" int lbl_80349B50[];
extern "C" int s_waterTrailHandlerVtable[];
class DummyReceiver_802A3314 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual s32 v3(const void*);
    virtual void v4();
    virtual s32 v5(const void*);
};
extern "C" int s_textureKey;
extern "C" void createTrailGrassEffect(void*, s32);
extern "C" void createSmallTrailSmokeEffect(void*, s32);
extern "C" void createLargeTrailSmokeEffect(void*, s32);
extern "C" s32 drawParticleSystem(void*);
extern "C" void createSmallTrailDustEffect(void*, s32);
extern "C" void createMediumTrailDustEffect(void*, s32);
extern "C" void spawnEventDustEffect(void*, s32);
extern "C" void createLargeDustEffect(void*, s32);
extern "C" void *destroyDustRamp(void*, s32);
extern "C" int s_dustTrailHandlerVtable[];
extern "C" int gTrailEffectHandle;
extern "C" float lbl_80564734;
extern "C" float zeroFloatConstant;
extern "C" void resetParticleEmitter(void*);
extern "C" s32 getTrackCount(void*);

namespace ebi {
namespace title {
class TPlaneSub {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
          virtual void v5();
              virtual void v6(); // 0x20
        virtual void v7(); // 0x24
};

class LocalCall {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual s32 call(void*);
};

class TBlackPlane {
public:
    TBlackPlane() {}
    void* m_pad; // 0x0
    TPlaneSub* m_a; // 0x4
    TPlaneSub* m_b; // 0x8
    void updateAfterCamera();
};
} // namespace title
} // namespace ebi

extern "C" u8 getSmokeTrailHandlerType(void);
extern "C" void *memset(void *, int, unsigned long);
extern "C" char s_terrainNameFormat[];
extern "C" char lbl_80349BA0[];
extern "C" char lbl_8055CBA4;
class Receiver802A194C { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(void*); };
class Item802A194C { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual unsigned int getType(); };
extern "C" char s_trailKey;
extern "C" void *findParamObject(void *);
extern "C" void boundedSprintf(void *, s32, const char *, s32);
extern "C" void *createTerrainTrailHandler(void *);
extern "C" void *operatorNew(u32, void *);
extern "C" void *initDustTrailHandler(void *, DummyReceiver_802A3314 *);
extern "C" void *initTrailSmokeEffectGroup(void *, DummyReceiver_802A3314 *);
extern "C" void *constructTrailGrassHandler(void *, DummyReceiver_802A3314 *);
extern "C" void *constructSandTrailHandler(void *, DummyReceiver_802A3314 *);
extern "C" void *constructWaterTrailHandler(void *, DummyReceiver_802A3314 *);
extern "C" void *constructMudTrailHandler(void *, DummyReceiver_802A3314 *);
extern "C" void registerCarCallback(void *);
extern "C" f32 readFrameTime(void);
extern "C" int isSplashSystemActive(void);
extern "C" f32 getWaterSurfaceY(void);
extern "C" float __fabsf(float);
__declspec(section ".data") extern f32 s_floatEpsilon;
extern "C" void emitWheelTrailEffectsPerFrame(void*, s32);
extern "C" void createTerrainTrailEffect(void);
extern "C" void clearEffectArgs(void*);
extern "C" void Event_RegisterHandler(void *, s32);
#pragma scheduling invalid_target
extern "C" void initTerrainTrailHandlers(void) {
    /* Terrain object: virtual slot 21 (byte 0x54) returns the sub-object registered under a key. */
    class Item {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual s32 getSubItem(void *);
    };
    register void **handlerSlot;
    register s32 terrainIndex;
    char terrainName[0x20];
    /* Initialize the 8 terrain handler slots: for each "terrain_%d", look up the
       object, fetch its "trail" sub-object, create/cache a handler via
       createTerrainTrailHandler, then register the per-frame wheel-trail callback,
       the skid particle effect and the terrain-trail event handler (type 5). */
    memset(s_terrainTrailHandlers, 0, 0x20);
    handlerSlot = s_terrainTrailHandlers;
    terrainIndex = 0;
loop:
    ((void (*)(void *, s32, const char *, ...))boundedSprintf)(terrainName, 0x20, s_terrainNameFormat, terrainIndex);
    {
        void *obj = findParamObject(terrainName);
        if (obj != 0)
            obj = (void *)((Item *)obj)->getSubItem(&s_trailKey);
        if (obj != 0)
            *handlerSlot = createTerrainTrailHandler(obj);
    }
    terrainIndex++;
    handlerSlot++;
    if (terrainIndex < 8)
        goto loop;
    registerCarCallback((void *)emitWheelTrailEffectsPerFrame);
    createTerrainTrailEffect();
    {
        register void *callback = (void *)terrainTrailEventHandler;
        Event_RegisterHandler(callback, 5);
    }
}
#pragma scheduling on
/* Uninstall the terrain-trail event handler and destroy the cached trail effect, then reset every live handler slot via its virtual reset(1) and clear all 8 slots. */
extern "C" void shutdownTerrainTrailHandlers(void) {
    class Dummy {
    public:
        virtual void reset(int);
    };
    register void **handlerSlot;
    register int terrainIndex;
    register int nullValue = 0;
    EventUnInstallHandler((void *)terrainTrailEventHandler);
    destroyCachedTrailEffect();
    handlerSlot = s_terrainTrailHandlers;
    terrainIndex = 0;
    goto loop;
loop:
    {
        void *handler = *handlerSlot;
        if (handler == 0)
            goto next;
        if (handler == 0)
            goto clear;
        ((Dummy *)handler)->reset(1);
clear:
        *handlerSlot = (void *)nullValue;
next:
        terrainIndex++;
        handlerSlot++;
        if (terrainIndex < 8)
            goto loop;
    }
}
#pragma scheduling on
/* CodeWarrior deleting-destructor helper: free the object with MemFree when
 * deleting (flag > 0), then return the object pointer. */
/* Deleting-destructor helper: free the object with the ring allocator when deleteFlag is set, then return it. */ extern "C" s32 safeDeleteObject21(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Call virtual slot 2 (reset/init) on each non-null handler in the 8-entry terrain-trail table. */ extern "C" void resetTerrainTrailHandlers(void) {
    /* Call the vtable slot 2 method on each non-null object in the 8-entry global object table. */
    void ***entry = (void ***)&s_terrainTrailHandlers;
    s32 terrainIndex = 0;
    struct Dispatch {
        virtual void f0();
        virtual void f1();
        virtual void call();
    };
    do {
        void **obj = *entry;
        if (obj != 0) ((Dispatch *)obj)->call();
        terrainIndex++;
        entry++;
    } while (terrainIndex < 8);
}

/* Empty no-op hook in the C++ dispatch table build; has no effect when called. */
/* Empty no-op hook among the C++ dispatch-table helpers (s_terrainTrailHandlers region); does nothing, compiles to a bare blr. */ extern "C" void noopDispatchHook(void) {}

/* Per-frame update: call virtual update() (vtable slot 0x14) on each non-null handler in the 8-entry terrain-trail table. */ extern "C" void updateTerrainTrailHandlers(void) {
    struct Dispatch {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void call();
    };
    void **handlerSlot = s_terrainTrailHandlers;
    s32 terrainIndex = 0;

    /* Calls virtual method slot 0x14 on each non-null object in the 8-entry
     * table at s_terrainTrailHandlers. */
    do {
        void *obj = *handlerSlot;
        if (obj != 0) {
            ((Dispatch *)obj)->call();
        }
        terrainIndex++;
        handlerSlot++;
    } while (terrainIndex < 8);
}

/* No-op method stub among the dispatch helpers that fan virtual calls out over
 * the global 8-entry handler table s_terrainTrailHandlers; this one does nothing, so it
 * compiles to a bare 'blr'. */
/* No-op stub among the terrain-trail handler dispatch helpers (s_terrainTrailHandlers); does nothing, compiles to a bare blr. */ extern "C" void noopTerrainTrailStub(void) {
}

extern "C" void drawTerrainTrailHandlers(void) {
    /* Draws every non-null terrain trail handler in the 8-slot table via its draw virtual (slot 0x18). */
    class TrailHandler {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void draw();
    };
    void ***entry = (void ***)&s_terrainTrailHandlers;
    s32 slotIndex = 0;
    do {
        void **handler = *entry;
        if (handler != 0) ((TrailHandler *)handler)->draw();
        slotIndex++;
        entry++;
    } while (slotIndex < 8);
}

/* Intentionally empty placeholder callback: does nothing and returns immediately. */
/* Empty draw virtual (vtable slot +0x18) installed by the grass and smoke terrain-trail handler vtables lbl_80349B28/lbl_80349B50: drawTerrainTrailHandlers calls it for those handlers, and they have nothing to draw, so it is a bare blr. */ extern "C" void noopTrailHandlerDraw(void) {}

extern "C" char* sTrailSystemTable[];
extern "C" char sTrailInvalidTypeMsg[];
extern "C" int stricmp(const char*, const char*);
extern "C" void Abend_Panic(const char*, const char*);
#pragma use_lmw_stmw off
/* Look up a trail system type ID by name from a static name/ID table. */
/* Maps a terrain surface name ("dust", "asphalt", "grass", "sand", "water", "mud") to its trail system type id 1-6 via the sTrailSystemTable copy; panics on an unknown name. */ extern "C" s32 getTrailSystemType(const char *name) {
    register s32 typeTable[12];
    register s32 *srcTable = (s32 *)sTrailSystemTable;
    register s32 *copy = typeTable;
    register s32 *pair = typeTable;
    register unsigned int i = 0;
    *copy++ = *srcTable++; *copy++ = *srcTable++; *copy++ = *srcTable++; *copy++ = *srcTable++;
    *copy++ = *srcTable++; *copy++ = *srcTable++; *copy++ = *srcTable++; *copy++ = *srcTable++;
    *copy++ = *srcTable++; *copy++ = *srcTable++; *copy++ = *srcTable++; *copy = *srcTable;
    do {
        if (stricmp(name, (const char *)pair[0]) == 0)
            return ((s32 *)((char *)typeTable + 4))[i * 2];
        ++i;
        pair += 2;
    } while (i < 6);
    ((void (*)(const char *, ...))Abend_Panic)(sTrailInvalidTypeMsg, name);
    return 0;
}

extern "C" void *createTerrainTrailHandler(void *terrainObj) {
    // Find the "type" id, reuse a cached terrain slot of the same type, else allocate the handler for ids 1-6.
    class Receiver {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual s32 findType(const char *);
    };
    class Item {
    public:
        virtual void v0();
        virtual u32 getType();
    };
    struct Entry {
        void *vtable;
        void *item;
    };
    Receiver *receiver = (Receiver *)terrainObj;
    char *nameStrings = s_terrainNameFormat;
    void **handlerSlots;
    s32 trailType;
    s32 i;
    void *result;

    receiver->findType((const char *)&lbl_8055CBA4);
    trailType = ((s32 (*)())getTrailSystemType)();
    handlerSlots = s_terrainTrailHandlers;
    i = 0;

    while (i < 8) {
        void *slotItem = *handlerSlots;
        if (slotItem != 0 && ((Item *)slotItem)->getType() == (u32)trailType) {
            result = operatorNew(8, nameStrings + 0x2C);
            if (result != 0) {
                void *matchedItem = ((void **)s_terrainTrailHandlers)[i];
                ((Entry *)result)->vtable = lbl_80349BA0;
                ((Entry *)result)->item = matchedItem;
            }
            return result;
        }
        i++;
        handlerSlots++;
    }

    switch (trailType) {
    case 1:
        result = operatorNew(0x94, nameStrings + 0x40);
        if (result != 0)
            return initDustTrailHandler(result, (DummyReceiver_802A3314 *)terrainObj);
        return result;
    case 2:
        result = operatorNew(0x0C, nameStrings + 0x50);
        if (result != 0)
            return initTrailSmokeEffectGroup(result, (DummyReceiver_802A3314 *)terrainObj);
        return result;
    case 3:
        result = operatorNew(8, nameStrings + 0x68);
        if (result != 0)
            return constructTrailGrassHandler(result, (DummyReceiver_802A3314 *)terrainObj);
        return result;
    case 4:
        result = operatorNew(8, nameStrings + 0x78);
        if (result != 0)
            return constructSandTrailHandler(result, (DummyReceiver_802A3314 *)terrainObj);
        return result;
    case 5:
        result = operatorNew(8, nameStrings + 0x88);
        if (result != 0)
            return constructWaterTrailHandler(result, (DummyReceiver_802A3314 *)terrainObj);
        return result;
    case 6:
        result = operatorNew(0x28, nameStrings + 0x98);
        if (result != 0)
            return constructMudTrailHandler(result, (DummyReceiver_802A3314 *)terrainObj);
        return result;
    default:
        ((void (*)(const char *, ...))Abend_Panic)(nameStrings + 0xA8, trailType);
        return 0;
    }
}

#pragma use_lmw_stmw on
/* Per frame, for every active car entry, ask each enabled wheel's terrain handler to spawn a trail splash effect when the wheel rides above the water. */ extern "C" void emitWheelTrailEffectsPerFrame(void* carEntries, s32 carCount) {
    /* Per frame (skipped while paused), for every active car entry (0x10 stride, active flag
       at +0xC) step the four wheel trails (0x3C stride, enabled flag at +0xA0) of that car:
       the wheel's terrain handler (terrain index at +0xA8 selects one of the 8 handlers in
       s_terrainTrailHandlers) is asked to spawn a trail effect when the wheel rides above the water
       surface. */
    struct TrailHandler {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void emit(void*, s32);
    };
    f32 frameDelta;
    void* wheelTrail;
    s32 wheelOffset;
    s32 carIndex;
    s32 wheelIndex;
    frameDelta = __fabs(readFrameTime());
    if (!(frameDelta <= s_floatEpsilon)) {
        carIndex = 0;
        while (carIndex < carCount) {
            if (*(u8*)((char*)carEntries + 0xC) != 0) {
                wheelIndex = 0;
                wheelOffset = 0;
                do {
                    wheelTrail = (char*)*(void**)carEntries + wheelOffset;
                    if (*(u8*)((char*)wheelTrail + 0xA0) != 0) {
                        s32 terrainIndex = *(s32*)((char*)wheelTrail + 0xA8);
                        if (terrainIndex >= 0 && terrainIndex < 8 &&
                            ((void**)&s_terrainTrailHandlers)[terrainIndex] != 0 &&
                            (isSplashSystemActive() == 0 || *(f32*)((char*)wheelTrail + 0x80) > getWaterSurfaceY())) {
                            ((TrailHandler*)((void**)&s_terrainTrailHandlers)[*(s32*)((char*)wheelTrail + 0xA8)])->emit(carEntries, wheelIndex);
                        }
                    }
                    wheelIndex++;
                    wheelOffset += 0x3C;
                } while (wheelIndex < 4);
            }
            carEntries = (char*)carEntries + 0x10;
            carIndex++;
        }
    }
}

/* Terrain-trail event handler (registered for event type 5): looks up the terrain handler by event->terrainIndex and calls its fast/slow trail update depending on event->speed vs the 200.0 threshold; returns 0x30. */ extern "C" s32 terrainTrailEventHandler(void* event) {
    /* Dispatch to a plane-sub handler selected by arg0+0x2C; call slot 6 or 7 based on
       whether the value at arg0+0x24 exceeds the threshold, then return 0x30. */
    struct TPlaneSubHandler {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6(void*);
        virtual void v7(void*);
    };
    s32 handlerIndex = *(s32*)((char*)event + 0x2C);
    if (handlerIndex >= 0 && handlerIndex < 8) {
        TPlaneSubHandler* handler = (TPlaneSubHandler*)s_terrainTrailHandlers[handlerIndex];
        if (handler != 0) {
            if (*(f32*)((char*)event + 0x24) > s_terrainTrailSpeedThreshold) handler->v6(event);
            else handler->v7(event);
        }
    }
    return 0x30;
}

/* No-op virtual slot +0x24 of the effect-group vtable lbl_80349B50
 * (installed on trail smoke effect groups); pairs with noopEffectGroupSlot20Hook. */
extern "C" void noopEffectGroupSlot24Hook(void) {}

/* No-op virtual method at slot +0x20 of the effect-group vtable lbl_80349B50 (paired with noopEffectGroupSlot24Hook at +0x24); does nothing. */ extern "C" void noopEffectGroupSlot20Hook(void) {
    /* Empty no-op: the next virtual slot of the effect-group vtable, paired
     * with noopEffectGroupSlot24Hook; this method does nothing. */
}

struct EfSettings {
    s32 type;
    s32 maxEntries;
    f32 life;
    f32 phaseStep;
    f32 spawnRadiusX;
    f32 spawnHeight;
    f32 spawnRadiusZ;
    f32 spreadX;
    f32 spreadY;
    f32 spreadZ;
    f32 spawnScale;
    f32 f2C;
    f32 gravity;
    f32 drag;
    u8 randomColor;
    u8 pad38[3];
    f32 f3C;
    f32 f40;
    s32 priority;
    f32 shading;
    f32 sizeAccel;
    f32 sizeSpeed;
    f32 size;
    f32 alphaFade;
    f32 alpha;
    f32 blueFade;
    f32 blue;
    f32 greenFade;
    f32 green;
    f32 redFade;
    f32 red;
    f32 f78;
    f32 f7C;
    u8 pad80[0x10];
};
extern "C" int lbl_803499E8[];
extern "C" int lbl_803499F4[];
extern "C" s32 s_optionFlags;
extern "C" f32 lbl_80564738, lbl_8056473C;
/* Creates the terrain trail particle effect ("paint trail" on the "splash.tex" texture)
   when the option flags enable it, and stores its handle in gTrailEffectHandle. */
extern "C" void createTerrainTrailEffect(void) {
    struct EfSettings args;
    void *textureName = lbl_803499E8; /* "splash.tex" */
    s32 trailEnabled = ((s_optionFlags & 1) && (s_optionFlags & 8)) ? 1 : 0;
    if (trailEnabled != 0) {
        clearEffectArgs(&args);
        args.maxEntries = 0x80;
        args.life = lbl_8056472C;
        args.phaseStep = lbl_80564730;
        args.type = 0;
        args.spawnRadiusX = lbl_80564730;
        args.spawnHeight = lbl_80564730;
        args.spawnRadiusZ = lbl_80564730;
        args.spreadX = lbl_80564730;
        args.spreadY = lbl_80564730;
        args.spreadZ = lbl_80564730;
        args.gravity = lbl_80564734;
        args.priority = 5;
        args.sizeSpeed = lbl_80564730;
        args.size = lbl_80564738;
        args.alphaFade = lbl_8056473C;
        args.alpha = lbl_80564740;
        args.redFade = zeroFloatConstant;
        args.greenFade = zeroFloatConstant;
        args.blueFade = zeroFloatConstant;
        args.green = lbl_80564730;
        args.blue = lbl_80564730;
        args.red = zeroFloatConstant;
        gTrailEffectHandle = ((s32 (*)(void *, void *, void *))createParticleEffect)(&args, lbl_803499F4, textureName);
    } else {
        gTrailEffectHandle = 0;
    }
}
/* Destroy the effect emitter cached in gTrailEffectHandle (created earlier by
 * createParticleEffect) if one is live, then clear the global so it is not freed twice. */
/* Destroy the particle emitter cached in gTrailEffectHandle (created by the trail spawner) if one is live, then clear the handle so it is not freed twice. */ extern "C" void destroyCachedTrailEffect(void) {
    if (gTrailEffectHandle != 0) {
        destroyEffect((void *)gTrailEffectHandle);
        gTrailEffectHandle = 0;
    }
}

#pragma scheduling invalid_target
/* Trail-type-1 constructor: install the dust-handler vtable, look up the "texture" resource
   on the terrain receiver, and build the small/medium/event/large trail dust effects. */
extern "C" void *initDustTrailHandler(void *trailObj, DummyReceiver_802A3314 *receiver) {
    register void *self = trailObj;
    *(void **)self = s_dustTrailHandlerVtable;
    s32 textureRes = receiver->v3(&s_textureKey);
    createSmallTrailDustEffect(self, textureRes);
    createMediumTrailDustEffect(self, textureRes);
    spawnEventDustEffect(self, textureRes);
    createLargeDustEffect(self, textureRes);
    return self;
}
#pragma scheduling on
/* Deleting destructor: restore the vtable, destroy the owned dust ramp (+0x10) and remove-and-delete the three registered effects (+0xC/+0x8/+0x4), then operator-delete self when shouldFree > 0. */ extern "C" void* destroyDustTrailHandler(void* self, s32 shouldFree) {
    /* Destructor: reset vtable, tear down owned resources (+0x10, +0xC, +0x8, +0x4), and optionally free. */
    if (self != 0) {
        *(volatile void**)self = &s_dustTrailHandlerVtable;
        destroyDustRamp(*(void**)((char*)self + 0x10), 1);
        destroyEffect(*(void**)((char*)self + 0xC));
        destroyEffect(*(void**)((char*)self + 8));
        destroyEffect(*(void**)((char*)self + 4));
        if (shouldFree > 0) ((s32 (*)(void*))fn_80128668)(self);
    }
    return self;
}

#pragma processor 750
/* Initializes per-entry transform values and resets the associated subobject state. */
/* Seed every per-car dust entry's four accumulators (0.0, 0.5, 0.0, 0.0, stride 0x10) and reset the particle emitter owned at +0x10. */ extern "C" void initDustTrailEntries(void *dustTrail) {
    register float f31 = 0.5f;
    register float f30 = 0.0f;
    register void *entryPtr = dustTrail;
    register int carIndex = 0;
    while (carIndex < ((int (*)(void))getTrackCount)()) {
        *(float *)((char *)entryPtr + 0x14) = f30;
        carIndex++;
        *(float *)((char *)entryPtr + 0x18) = f31;
        *(float *)((char *)entryPtr + 0x1C) = f30;
        *(float *)((char *)entryPtr + 0x20) = f30;
        entryPtr = (char *)entryPtr + 0x10;
    }
    resetParticleEmitter(*(void **)((char *)dustTrail + 0x10));
}
#pragma processor reset
extern "C" void* GetCarSnapshot(s32);
extern "C" void advanceParticleSystem(s32);
extern "C" f32 lbl_80564730, lbl_80564748, lbl_8056474C, lbl_80564750;
#pragma cplusplus on
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling on
/* Per frame, advance every car's two trail scroll phases (at handler +0x14 /
   +0x18, 0x10 per car) by the speed the car moved at, clamped to lbl_80564750 and
   wrapped around at a full turn; a car whose four wheel trails (0x3C apart at
   car +0x70) are all submerged or disabled keeps its phases. Steps the handler's
   particle system (pointer at +0x10) once for the frame. */
extern "C" void updateCarTrailScroll(void *trailHandler) {
    register f32 step;
    register f32 bound;
    register f32 max;
    register f32 scale;
    register void *carPhase;
    register char *wheel;
    f32 frameTime;
    register s32 carIndex;
    f32 stepPerSecond;

    frameTime = readFrameTime();
    stepPerSecond = lbl_80564748;
    carPhase = trailHandler;
    scale = lbl_8056474C;
    carIndex = 0;
    step = stepPerSecond * frameTime;
    max = lbl_80564750;
    bound = lbl_80564730;

    goto loop_test;
loop_body:
    {
        void *car = GetCarSnapshot(carIndex);
        if (isSplashSystemActive() != 0) {
            register s32 dryWheels;
            register s32 wheelIndex;
            wheel = (char *)car + 0x70;
            dryWheels = 4;
            wheelIndex = 0;
            do {
                if (*(f32 *)(wheel + 0x10) < getWaterSurfaceY() || *(u8 *)(wheel + 0x30) == 0) {
                    --dryWheels;
                }
                wheelIndex++;
                wheel += 0x3C;
            } while (4 > wheelIndex);
            if (dryWheels == 0) goto skip;
        }
        {
            f32 slipB = *(f32 *)((char *)car + 0x14C);
            f32 slipA = *(f32 *)((char *)car + 0x110);
            f32 minSpeed = scale * ((slipA > slipB) ? slipA : slipB);
            f32 speed = *(f32 *)((char *)car + 0x50) * step;
            speed = (speed > minSpeed) ? speed : minSpeed;
            if (max < speed) speed = max;
            {
                f32 limit = bound - s_floatEpsilon;
                f32 val = *(f32 *)((char *)carPhase + 0x14);
                if (val > limit)
                    *(f32 *)((char *)carPhase + 0x14) = val - bound;
                *(f32 *)((char *)carPhase + 0x14) += speed;
            }
            {
                f32 limit = bound - s_floatEpsilon;
                f32 val = *(f32 *)((char *)carPhase + 0x18);
                if (val > limit)
                    *(f32 *)((char *)carPhase + 0x18) = val - bound;
                *(f32 *)((char *)carPhase + (unsigned)0x18) += speed;
            }
        }
skip:
        carPhase = (char *)carPhase + 0x10;
        carIndex++;
loop_test:
        if (carIndex < ((s32 (*)(void))getTrackCount)()) goto loop_body;
    }

    {
        f32 frameDelta = __fabs(readFrameTime());
        if (!(frameDelta <= s_floatEpsilon)) {
            advanceParticleSystem(*(s32 *)((char *)trailHandler + 0x10));
        }
    }
}
#pragma pop
/* Terrain-trail handler draw virtual: render the handler's particle system (pointer at +0x10) via drawParticleSystem. */ extern "C" void drawTrailHandlerParticles(void *owner) {
    // Render the particle system held at offset 0x10 of the owner object (tail call).
    drawParticleSystem((void*)*(void**)((char*)owner + 0x10));
}

extern "C" float lbl_80564730;
extern "C" float lbl_80564738;
extern "C" float lbl_80564740;
extern "C" float lbl_80564754;
extern "C" float lbl_80564758;
extern "C" float lbl_8056475C;
extern "C" float lbl_80564760;
extern "C" float lbl_80564764;
extern "C" float lbl_80564768;
extern "C" float lbl_8056476C;
extern "C" float lbl_80564770;
extern "C" void emitFixedRotationEffectThunk(void*, void*, void*, f32);
extern "C" void spawnTrailParticle(void*, void*, void*, f32);
#pragma push
#pragma processor 750
extern "C" void fn_802A2120(const void* arg0, const void* arg1, s32 arg2) {
#pragma use_lmw_stmw off
    unsigned char* p;
    f32 vec[4];
    f32 var_f1;
    f32 f31;
    f32 fa, fb, r;
    f32 x, y, z;
    s32 flag;
    s32 take;

    p = *(unsigned char**)arg1 + arg2 * 0x3c;
    if (*(f32*)((char*)arg1 + 8) > lbl_80564754) return;
    if (!(*(f32*)(p + 0x94) * *(f32*)(p + 0x94) < lbl_80564758)) {
        if (!(*(f32*)(p + 0x94) * *(f32*)(p + 0x94) < lbl_80564758)) {
        } else {
            return;
        }
        flag = 1;
        if (arg2 != 2 && arg2 != 3) flag = 0;
        var_f1 = lbl_8056475C;
        if (*(f32*)(p + 0x70) > zeroFloatConstant) var_f1 = lbl_80564730;
        if (*(f32*)(p + 0x94) > zeroFloatConstant) var_f1 = lbl_80564730;
        else var_f1 = lbl_8056475C;
        z = *(f32*)(p + 0x78) - lbl_80564760 * var_f1;
        x = *(f32*)(p + 0x70);
        y = lbl_80564764 + *(f32*)(p + 0x74);
        vec[0] = x; vec[1] = y; vec[2] = z;
        MtxMultVecLocal(*(unsigned char**)arg1, vec, vec);
        {
            unsigned char* base = *(unsigned char**)arg1;
            vec[0] += *(f32*)(base + 0x24);
            vec[1] += *(f32*)(base + 0x28);
            vec[2] += *(f32*)(base + 0x2c);
            fb = *(f32*)(*(unsigned char**)arg1 + 0x14c);
            fa = *(f32*)(*(unsigned char**)arg1 + 0x110);
            fa = (fa > fb) ? fa : fb;
            r = (fa - zeroFloatConstant) / lbl_80564768;
            r = (lbl_80564730 < r) ? lbl_80564730 : r;
            r = (r > zeroFloatConstant) ? r : zeroFloatConstant;
            f31 = lbl_80564740 + r * lbl_80564738;

            if (*(f32*)((char*)arg1 + 8) < lbl_8056476C) {
                emitFixedRotationEffectThunk((void*)*(s32*)((char*)arg0 + 4), (void*)vec, (void*)(*(unsigned char**)arg1 + 0x34), f31);
                if (flag != 0) {
                    emitFixedRotationEffectThunk((void*)*(s32*)((char*)arg0 + 8), (void*)vec, (void*)(*(unsigned char**)arg1 + 0x34), f31);
                }
            }
        }
        if (flag != 0) {
            if (*(f32*)(p + 0x94) * *(f32*)(p + 0x94) > lbl_80564770) {
                f32 lim = lbl_80564730 - s_floatEpsilon;
                unsigned char* addr = (unsigned char*)arg0 + (*(s32*)((char*)arg1 + 4) << 4) + (arg2 - 2) * 4 + 0x14;
                take = *(f32*)addr > lim;
                if (take) {
                    spawnTrailParticle((void*)*(s32*)((char*)arg0 + 0x10), (void*)vec, (void*)(*(unsigned char**)arg1 + 0x34), f31);
                }
            }
        }
    }
}

extern "C" float getGameTimeSeconds(void);
extern "C" void emitRadialDustRing(void *arg0, void *arg1);
extern "C" f32 lbl_8056472C;
extern "C" f32 lbl_80564730;
extern "C" f32 lbl_80564734;
extern "C" f32 zeroFloatConstant;
extern "C" f32 lbl_80564774;
extern "C" f32 lbl_80564778;
extern "C" f32 lbl_8056477C;
extern "C" f32 lbl_80564780;
extern "C" f32 lbl_80564784;
extern "C" f32 lbl_80564788;
#pragma push
#pragma cplusplus off
/* Emits a rotating fan of dust puffs around an effect config's position (cfg +0),
   gated per car index (cfg +0x28) by the last-emit time kept in the particle
   system (system + idx*0x10 + 0x1C). Up to 4 rotation steps, scaled by the
   density at cfg +0x24; each step emits four particles at +/-0.15 and +/-0.5
   along the rotated axis, with velocity from cfg +0xC/+0x14 and lateral spread
   from cfg +0x10. */
void emitRadialDustRing(void *system, void *cfg) {
    struct Vec3 { f32 x, y, z; };
    f32 now;
    s32 count;
    s32 c;
    s32 idx;
    now = getGameTimeSeconds();
    count = 4;
    c = (s32)(0.0125f * *(f32 *)((char *)cfg + 0x24));
    if (c < count) count = c;
    idx = *(s32 *)((char *)cfg + 0x28);
    if (idx >= 0 && count > 0 && 0.01f + *(f32 *)((char *)system + (idx << 4) + 0x1C) < now) {
        f32 mat[9];
        f32 rot[9];
        f32 vel[3];
        struct Vec3 pos;
        f32 v1[3];
        f32 v2[3];
        f32 p[3];
        f32 up[3];
        f32 spread;
        f32 m3, m4, m5, z, o;
        f32 cs, sn;
        f32 *pRot;
        s32 i;

        GetCarSnapshot(idx);

        spread = 0.5f * (f32)__fabs(*(f32 *)((char *)cfg + 0x10));
        m3 = *(f32 *)((char *)cfg + 0x18);
        m4 = *(f32 *)((char *)cfg + 0x1C);
        m5 = *(f32 *)((char *)cfg + 0x20);
        z = 0.0f;
        o = 1.0f;
        mat[3] = m3;
        mat[4] = m4;
        mat[5] = m5;
        up[0] = z;
        up[1] = z;
        up[2] = o;
        PSVECCrossProduct(&mat[3], up, &mat[0]);
        PSVECCrossProduct(&mat[0], &mat[3], &mat[6]);

        pRot = rot;
        cs = (f32)cos(3.1415927f / (f32)count);
        sn = (f32)sin(3.1415927f / (f32)count);
        {
            f32 vz = 0.5f * *(f32 *)((char *)cfg + 0x14);
            f32 vx = 0.5f * *(f32 *)((char *)cfg + 0xC);
            f32 z0 = 0.0f;
            f32 o1 = 1.0f;
            f32 nsn = -sn;
            pos = *(struct Vec3 *)cfg;
            rot[0] = cs; rot[1] = z0; rot[2] = nsn;
            rot[3] = z0; rot[4] = o1; rot[5] = z0;
            rot[6] = sn; rot[7] = z0; rot[8] = cs;
            vel[0] = vx; vel[1] = z0; vel[2] = vz;
            pos.y += 0.35f;
        }

        i = 0;
        if (i < count)
        for (; i < count; i++) {
            v1[0] = vel[0] + mat[0] * spread;
            v1[1] = vel[1] + mat[1] * spread;
            v1[2] = vel[2] + mat[2] * spread;
            v2[0] = vel[0] + mat[0] * (-spread);
            v2[1] = vel[1] + mat[1] * (-spread);
            v2[2] = vel[2] + mat[2] * (-spread);
            p[0] = pos.x + mat[0] * 0.15f;
            p[1] = pos.y + mat[1] * 0.15f;
            p[2] = pos.z + mat[2] * 0.15f;
            ((void (*)(void *, f32 *, f32 *))emitEffectEntryFullSpread)(*(void **)((char *)system + 0xC), p, v1);

            p[0] = pos.x + mat[0] * 0.5f;
            p[1] = pos.y + mat[1] * 0.5f;
            p[2] = pos.z + mat[2] * 0.5f;
            ((void (*)(void *, f32 *, f32 *))emitEffectEntryFullSpread)(*(void **)((char *)system + 0xC), p, v1);

            p[0] = pos.x + mat[0] * (-0.15f);
            p[1] = pos.y + mat[1] * (-0.15f);
            p[2] = pos.z + mat[2] * (-0.15f);
            ((void (*)(void *, f32 *, f32 *))emitEffectEntryFullSpread)(*(void **)((char *)system + 0xC), p, v2);

            p[0] = pos.x + mat[0] * (-0.5f);
            p[1] = pos.y + mat[1] * (-0.5f);
            p[2] = pos.z + mat[2] * (-0.5f);
            ((void (*)(void *, f32 *, f32 *))emitEffectEntryFullSpread)(*(void **)((char *)system + 0xC), p, v2);

            mulMat33_802A2434(mat, mat, pRot);
        }
        *(f32 *)((char *)system + (*(s32 *)((char *)cfg + 0x28) << 4) + 0x1C) = now;
    }
}
#pragma pop
extern "C" f32 s_floatEpsilon;
extern "C" f32 lbl_80564730;
extern "C" f32 lbl_80564750;
extern "C" f32 zeroFloatConstant;
extern "C" int lbl_80349AB0[];
extern "C" void emitEffectEntryFullSpread(void*, void*);
extern "C" s32 getTrackCount(void*);
/* Advance a trail emitter's looping 0..1 phase by 0.1, spawning particles via the emission callback when the phase nears the cycle end, then wrap and advance again. */ extern "C" void updateTrailEmitterPhase(void* particleSystem, const void* emitter) {
    /* Advance an emitter's looping 0..1 phase, firing the emission callback and
     * wrapping the phase when it reaches the end of the cycle. */
    f32 wrapPoint = 1.0f;
    s32 trackIndex = *(const s32*)((const char*)emitter + 0x28);
    f32* phase = (f32*)((char*)particleSystem + (trackIndex << 4) + 0x20);
    f32 wrapThreshold = wrapPoint - s_floatEpsilon;
    f32 phaseValue = *phase;
    int emitNow = phaseValue > wrapThreshold;
    if (emitNow) {
        ((void (*)(void*, void*, void*))emitEffectEntryFullSpread)(
            *(void**)((char*)particleSystem + 0xC), (void*)emitter, (char*)emitter + 0xC);
    }
    trackIndex = *(const s32*)((const char*)emitter + 0x28);
    phase = (f32*)((char*)particleSystem + (trackIndex << 4) + 0x20);
    f32 wrapThreshold2 = 1.0f - s_floatEpsilon;
    f32 phaseValue2 = *phase;
    if (phaseValue2 > wrapThreshold2) {
        *phase = phaseValue2 - 1.0f;
    }
    *phase += 0.1f;
}
extern "C" void createSmallTrailDustEffect(void* effectGroup, s32 effectRes) {
    /* Builds the "small trail dust" effect config in a 0xA8-byte stack buffer,
       initializes it via clearEffectArgs, fills its fields from the lbl_805647xx
       tuning constants, then creates the effect (name lbl_80349A00) and stores
       its handle in the effect group at +4. */
    u8 space[0xA8];
    u8* cfg = space;
    clearEffectArgs(cfg + 0x18);
    *(s32*)(cfg + 0x1C) = 0x200;
    *(f32*)(cfg + 0x20) = lbl_80564740;
    *(f32*)(cfg + 0x24) = lbl_80564730;
    *(s32*)(cfg + 0x18) = 0;
    *(f32*)(cfg + 0x60) = lbl_80564798;
    *(s32*)(cfg + 0x5C) = 4;
    *(f32*)(cfg + 0x0C) = lbl_8056479C;
    *(f32*)(cfg + 0x10) = lbl_80564760;
    *(f32*)(cfg + 0x14) = lbl_8056479C;
    *(f32*)(cfg + 0x28) = lbl_8056479C;
    *(f32*)(cfg + 0x2C) = lbl_80564760;
    *(f32*)(cfg + 0x30) = lbl_8056479C;
    *(f32*)(cfg + 0x00) = lbl_80564798;
    *(f32*)(cfg + 0x04) = lbl_80564734;
    *(f32*)(cfg + 0x08) = lbl_80564798;
    *(f32*)(cfg + 0x34) = lbl_80564798;
    *(f32*)(cfg + 0x38) = lbl_80564734;
    *(f32*)(cfg + 0x3C) = lbl_80564798;
    *(f32*)(cfg + 0x40) = lbl_80564730;
    *(f32*)(cfg + 0x44) = lbl_805647A0;
    *(f32*)(cfg + 0x48) = zeroFloatConstant;
    *(f32*)(cfg + 0x4C) = lbl_80564740;
    *(f32*)(cfg + 0x8C) = lbl_80564730;
    *(f32*)(cfg + 0x84) = lbl_80564730;
    *(f32*)(cfg + 0x7C) = lbl_80564730;
    *(f32*)(cfg + 0x70) = lbl_8056475C;
    *(f32*)(cfg + 0x74) = lbl_80564730;
    *(f32*)(cfg + 0x68) = lbl_805647A4;
    *(f32*)(cfg + 0x6C) = lbl_80564734;
    *(f32*)(cfg + 0x90) = lbl_805647A8;
    *(f32*)(cfg + 0x94) = lbl_80564764;
    *(s32*)((char*)effectGroup + 4) = ((s32 (*)(void*, void*, s32))createParticleEffect)(cfg + 0x18, lbl_80349A00, effectRes);
}

// Effect creation descriptor for the effect builder createParticleEffect.  clearEffectArgs
// clears the 0x8C bytes that start at `mode`, and initEffectFromArgs copies them into
// the new effect object verbatim (there at 0x00-0x89, i.e. 0x18 lower than
// here); the six words before `mode` are not read by the builder.
struct EffectDesc {
    /* 0x00 */ f32 f00, f04, f08;  // left behind by the builder (0.6, 0.6, 0.6)
    /* 0x0c */ f32 f0c, f10, f14;  // left behind by the builder (0.9, 0.4, 0.9)
    /* 0x18 */ s32 mode;           // effect kind; 2 = looping emitter group
    /* 0x1c */ s32 emitterCount;   // emitters of 0x28 bytes allocated for the effect
    /* 0x20 */ f32 emitRate;       // effect+0xa0 = 1.0f / emitRate
    /* 0x24 */ f32 phaseStep;      // effect+0x0c, added to the effect phase every frame
    /* 0x28 */ f32 f28, f2c, f30, f34, f38, f3c;
    /* 0x40 */ f32 f40, f44, f48, f4c, f50, f54, f58;
    /* 0x5c */ s32 f5c;
    /* 0x60 */ f32 f60, f64, f68, f6c, f70, f74, f78, f7c;
    /* 0x80 */ f32 f80, f84, f88, f8c, f90, f94, f98, f9c, fa0, fa4;
};

/* Configures and creates the "medium trail dust" particle effect, storing its handle at self+8. */
/* Configures and creates the "medium trail dust" particle effect, storing its handle at effectGroup+8. */ extern "C" void createMediumTrailDustEffect(void* effectGroup, s32 effectRes) {
    EffectDesc desc;
    clearEffectArgs(&desc.mode);
    desc.emitterCount = 0x200;
    desc.emitRate = 1.0f;
    desc.phaseStep = 0.25f;
    desc.mode = 0;
    desc.f60 = 0.9f;
    desc.f5c = 4;
    desc.f0c = 0.6f;
    desc.f10 = 0.4f;
    desc.f14 = 0.6f;
    desc.f28 = 0.6f;
    desc.f2c = 0.4f;
    desc.f30 = 0.6f;
    desc.f00 = 0.9f;
    desc.f04 = 0.5f;
    desc.f08 = 0.9f;
    desc.f34 = 0.9f;
    desc.f38 = 0.5f;
    desc.f3c = 0.9f;
    desc.f40 = 2.0f;
    desc.f44 = 4.25f;
    desc.f48 = 0.0f;
    desc.f4c = 0.5f;
    desc.f8c = 1.0f;
    desc.f84 = 1.0f;
    desc.f7c = 1.0f;
    desc.f70 = -1.0f;
    desc.f74 = 1.0f;
    desc.f68 = 6.0f;
    desc.f6c = 0.5f;
    desc.f90 = -0.2f;
    desc.f94 = 0.2f;
    *(s32*)((char*)effectGroup + 8) = ((s32 (*)(void*, void*, s32))createParticleEffect)(&desc.mode, mediumTrailDustEffectName, effectRes);
}

/* Fill the "event dust" effect descriptor and store the created effect at self+0xC. */
/* Fill the event-dust effect descriptor with the dust emitter settings and store the created effect at self+0xC. */ void spawnEventDustEffect(void *self, s32 effectSeed) {
    EffectDesc desc;

    clearEffectArgs(&desc.mode);
    desc.emitterCount = 0x100;
    desc.emitRate = lbl_80564730;
    desc.phaseStep = lbl_80564730;
    desc.mode = 0;
    desc.f60 = lbl_80564798;
    desc.f5c = 4;
    desc.f0c = lbl_8056479C;
    desc.f10 = lbl_80564760;
    desc.f14 = lbl_8056479C;
    desc.f28 = lbl_8056479C;
    desc.f2c = lbl_80564760;
    desc.f30 = lbl_8056479C;
    desc.f00 = lbl_80564730;
    desc.f04 = lbl_80564730;
    desc.f08 = lbl_80564730;
    desc.f34 = lbl_80564730;
    desc.f38 = lbl_80564730;
    desc.f3c = lbl_80564730;
    desc.f40 = lbl_805647B4;
    desc.f48 = zeroFloatConstant;
    desc.f4c = lbl_80564738;
    desc.f8c = lbl_80564730;
    desc.f84 = lbl_80564730;
    desc.f7c = lbl_80564730;
    desc.f70 = lbl_805647B8;
    desc.f74 = lbl_80564738;
    desc.f68 = lbl_805647BC;
    desc.f6c = lbl_80564738;
    desc.f90 = lbl_805647A8;
    desc.f94 = lbl_80564764;
    *(s32 *)((char *)self + 0xC) = ((s32 (*)(void *, void *, s32))createParticleEffect)(&desc.mode, (void *)lbl_80349A28, effectSeed);
}

extern "C" void noopParticleEntryInit(void);
extern "C" void *operatorNew(u32, void *);
extern "C" void *fn_802A42C8(void *, void *, s32);
extern "C" int lbl_80349A34[];
extern "C" f32 lbl_80564730, lbl_80564734, lbl_80564740, zeroFloatConstant, lbl_80564780, lbl_805647AC, lbl_805647C0, lbl_805647C4, lbl_805647C8, lbl_805647CC, lbl_805647D0, lbl_805647D4, lbl_805647D8;
extern "C" char lbl_80349A98[];
extern "C" f32 lbl_80564838;
extern "C" void *operatorNewArray(u32, void *);
extern "C" void *constructNewArray(void *, void (*)(void), s32, s32, s32);
extern "C" void *RegisterTextureByName(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" f64 mslLog2(f32, f32, f32);
/* Build the "large dust" effect slot of a terrain-object instance: pack the
 * effect's curve tuning constants into a parameter block, allocate a 0x68
 * object under the "large dust" tag, let fn_802A42C8 turn the block into a
 * ramp, and store the result in the instance at +0x10. */
extern "C" void createLargeDustEffect(void *self, s32 value) {
    struct DustCurve {
        s32 pointCount;
        f32 base, weight;
        f32 w0, w1, w2;
        f32 rate0, rate1, rate2;
        f32 far, near, zero0;
        f32 lo, mid, hi;
        f32 fade, band, peak, zero1, tail;
    } params;
    register float peak;
    register float fade;
    register float hi;
    register float mid;
    register float lo;
    register float far;
    register float zero;
    register float near;
    register float quarter;
    register float one;
    register float third;
    register float weight;
    register float base;
    third = 0.3f;
    one = 1.0f;
    quarter = 0.25f;
    zero = 0.0f;
    base = *(volatile float *)&lbl_805647C0;
    weight = *(volatile float *)&lbl_805647C4;
    near = *(volatile float *)&lbl_805647CC;
    far = *(volatile float *)&lbl_805647AC;
    lo = *(volatile float *)&lbl_80564734;
    mid = *(volatile float *)&lbl_805647D0;
    hi = *(volatile float *)&lbl_805647D4;
    fade = *(volatile float *)&lbl_80564780;
    peak = *(volatile float *)&lbl_805647D8;
    params.pointCount = 0x834;
    params.base = base;
    params.weight = weight;
    params.w0 = third;
    params.w1 = third;
    params.w2 = third;
    params.rate0 = one;
    params.rate1 = quarter;
    params.rate2 = one;
    params.near = near;
    params.zero0 = zero;
    params.far = far;
    params.lo = lo;
    params.mid = mid;
    params.hi = hi;
    params.fade = fade;
    params.band = quarter;
    params.peak = peak;
    params.zero1 = zero;
    params.tail = third;
    void *obj = operatorNew(0x68, (void *)lbl_80349A34);
    if (obj != 0) {
        obj = ((void *(*)(void *, DustCurve *, s32))fn_802A42C8)(obj, &params, value);
    }
    *(void **)((u8 *)self + 0x10) = obj;
}

#pragma push
#pragma scheduling invalid_target
/* Initialize a trail-smoke effect group: set its vtable, resolve the shared trail texture through the receiver, then create the small and large trail smoke effects. */ extern "C" void *initTrailSmokeEffectGroup(void *effectGroup, DummyReceiver_802A3314 *receiver) {
    /* Initialize effect group vtable then create small/large trail smoke effects using receiver-provided resource. */
    *(void **)effectGroup = lbl_80349B50;
    s32 effectRes = receiver->v3(&s_textureKey);
    createSmallTrailSmokeEffect(effectGroup, effectRes);
    createLargeTrailSmokeEffect(effectGroup, effectRes);
    return effectGroup;
}
#pragma pop
/* Destroys the object, releasing two owned subobjects and optionally deleting storage. */
extern "C" void* __dt__8JUTVideoFv(void* thisPtr, s32 shouldDelete) {
    if (thisPtr != 0) {
        *(void**)thisPtr = lbl_80349B50;
        destroyEffect(*(void**)((char*)thisPtr + 8));
        destroyEffect(*(void**)((char*)thisPtr + 4));
        if (shouldDelete > 0) {
            ((s32 (*)(void*))fn_80128668)(thisPtr);
        }
    }
    return thisPtr;
}

extern "C" f32 lbl_805647E0, lbl_805647E4;
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
extern "C" void fn_802A2FCC(const void *arg0, const void *arg1, s32 arg2) {
    struct Vec { u32 x; f32 y; u32 z; } vec;
    unsigned char *base = *(unsigned char **)arg1;
    unsigned char *entry = base + arg2 * 0x3C;
    u32 vx, vy;
    s32 lt, sign;
    f32 factor, adjustment;
    f32 *third;
    if (*(f32 *)((char *)arg1 + 8) > 2500.0f || *(f32 *)(entry + 0x98) < 5.0f)
        return;
    lt = *(f32 *)(entry + 0x70) < 0.0f;
    vy = *(u32 *)(entry + 0x80);
    vx = *(u32 *)(entry + 0x7C);
    *(u32 *)&vec.y = vy;
    vec.x = vx;
    vec.z = *(u32 *)(entry + 0x84);
    vec.y = vec.y + lbl_80564740;
    third = (f32 *)(base + 0x34);
    factor = lbl_805647E0 * *(f32 *)(entry + 0x94);
    sign = lt ? 1 : -1;
    adjustment = factor * (f32)sign;
    if (*(f32 *)(entry + 0x98) > lbl_805647E4)
        emitEffectEntryJittered(*(s32 *)((char *)arg0 + 8), (f32 *)&vec, third, adjustment);
    else
        emitEffectEntryJittered(*(s32 *)((char *)arg0 + 4), (f32 *)&vec, third, adjustment);
}
#pragma pop

extern "C" void createSmallTrailSmokeEffect(void *effectGroup, s32 effectRes) {
    // "small trail smoke" (lbl_80349A40): fill this effect's creation descriptor,
    // hand it to the effect builder createParticleEffect (which allocates the
    // effect, copies the descriptor in, resolves effectRes and registers the
    // effect under this name) and keep the new effect handle in the group
    // object at +4.  Float literals are the same .sdata2 pool constants the
    // lbl_805647xx symbols name.
    EffectDesc desc;
    clearEffectArgs(&desc.mode);
    desc.emitterCount = 0x80;
    desc.emitRate = 1.0f;
    desc.phaseStep = 0.5f;
    desc.mode = 2;
    desc.f60 = 0.5f;
    desc.f5c = 4;
    desc.f0c = 0.9f;
    desc.f10 = 0.4f;
    desc.f14 = 0.9f;
    desc.f28 = 0.9f;
    desc.f2c = 0.4f;
    desc.f30 = 0.9f;
    desc.f00 = 0.6f;
    desc.f04 = 0.6f;
    desc.f08 = 0.6f;
    desc.f34 = 0.6f;
    desc.f38 = 0.6f;
    desc.f3c = 0.6f;
    desc.f40 = 0.35f;
    desc.f44 = 4.5f;
    desc.f48 = -0.05f;
    desc.f4c = 2.0f;
    desc.f88 = 0.1f;
    desc.f80 = 0.1f;
    desc.f78 = 0.1f;
    desc.f8c = 0.9f;
    desc.f84 = 0.9f;
    desc.f7c = 0.9f;
    desc.f70 = -0.8f;
    desc.f74 = 0.8f;
    desc.f68 = 2.5f;
    desc.f6c = 0.5f;
    desc.f90 = -0.5f;
    desc.f94 = 1.0f;
    *(s32 *)((char *)effectGroup + 4) =
        ((s32 (*)(void *, void *, s32))createParticleEffect)(
            &desc.mode, lbl_80349A40, effectRes);
}

#pragma push
#pragma processor 750
#pragma paired off
#pragma paired_single off
#pragma scheduling invalid_target

/* "large trail smoke": fill this effect's creation descriptor, hand it to the
 * particle-effect builder (which allocates the effect, copies the descriptor
 * in, resolves effectRes in the texture table and registers the effect) and
 * keep the new effect handle in the owner's second effect slot (+8). */
extern "C" void createLargeTrailSmokeEffect(void *effectGroup, s32 effectRes) {
    EffectDesc desc;
    clearEffectArgs(&desc.mode);
    desc.emitterCount = 0x40;
    desc.emitRate = lbl_805647D4;
    desc.phaseStep = lbl_805647F4;
    desc.mode = 2;
    desc.f60 = lbl_80564734;
    desc.f0c = lbl_80564798;
    desc.f10 = lbl_80564760;
    desc.f14 = lbl_80564798;
    desc.f28 = lbl_80564798;
    desc.f2c = lbl_80564760;
    desc.f30 = lbl_80564798;
    desc.f00 = lbl_8056479C;
    desc.f04 = lbl_8056479C;
    desc.f08 = lbl_8056479C;
    desc.f34 = lbl_8056479C;
    desc.f38 = lbl_8056479C;
    desc.f3c = lbl_8056479C;
    desc.f40 = lbl_8056479C;
    desc.f44 = lbl_805647BC;
    desc.f48 = lbl_805647EC;
    desc.f4c = lbl_805647AC;
    desc.f5c = 4;
    desc.f88 = lbl_80564750;
    desc.f80 = lbl_80564750;
    desc.f78 = lbl_80564750;
    desc.f8c = lbl_80564798;
    desc.f84 = lbl_80564798;
    desc.f7c = lbl_80564798;
    desc.f70 = lbl_805647F8;
    desc.f74 = lbl_805647FC;
    desc.f68 = lbl_80564800;
    desc.f6c = lbl_805647B4;
    desc.f90 = lbl_8056475C;
    desc.f94 = lbl_80564730;
    *(s32 *)((char *)effectGroup + 8) =
        ((s32 (*)(void *, void *, s32))createParticleEffect)(
            &desc.mode, lbl_80349A54, effectRes);
}
#pragma paired_single reset
#pragma paired reset
#pragma scheduling on

#pragma scheduling invalid_target
/* Constructs a trail-grass handler: installs its vtable, looks up the terrain texture resource through the terrain object, and creates the trail-grass particle effect. */ extern "C" void* constructTrailGrassHandler(void* object, DummyReceiver_802A3314* terrainObject) {
    /* Initializes an object with vtable lbl_80349B28: queries the terrain object's
     * resource via s_textureKey, sets up its effect, and returns the object. */
    *(void**)object = lbl_80349B28;
    s32 result = terrainObject->v3(&s_textureKey);
    createTrailGrassEffect(object, result);
    return object;
}
#pragma scheduling on
extern "C" void destroyEffect(void*);
extern "C" int lbl_80349B28[];
/* CollisionSpace destructor: restore vtable lbl_80349B28, release the owned
 * resource at +4, and optionally delete storage. */
extern "C" void* __dt__14CollisionSpaceFv_802A3370(void* self, s32 shouldDelete) {
    if (self != 0) {
        *(void**)self = &lbl_80349B28;
        destroyEffect(((void**)self)[1]);
        if (shouldDelete > 0) {
            ((s32 (*)(void*))fn_80128668)(self);
        }
    }
    return self;
}

extern "C" void fn_802A33D4(void *arg0, const void *arg1, s32 arg2)
{
  f32 limit;
  f32 value;
  s32 offset;
  unsigned char *base;
  unsigned char *item;
  s32 a[3];
  f32 p[3];
  f32 angle;
  limit = 2500.0f;
  value = *((f32 *) (((char *) arg1) + 8));
  offset = arg2 * 0x3C;
  base = *((unsigned char **) arg1);
  item = base + offset;
  if (value > limit)
  {
    goto done;
  }
  if ((*((f32 *) (item + 0x98))) < 5.0f)
  {
    if (base)
    {
      goto done;
    }
    else
    {
      goto done;
    }
  }
  {
    s32 a0 = *((s32 *) (item + 0x7C));
    s32 a1 = *((s32 *) (item + 0x80));
    a[0] = a0;
    a[1] = a1;
    a[2] = *((s32 *) (item + 0x84));
  }
  p[0] = (*((f32 *) (base + 0x0C))) * lbl_80564804;
  p[1] = (*((f32 *) (base + 0x10))) * lbl_80564804;
  p[2] = (*((f32 *) (base + 0x14))) * lbl_80564804;
  p[0] = p[0] + ((*((f32 *) (base + 0x34))) * lbl_805647C4);
  p[1] = p[1] + ((*((f32 *) (base + 0x38))) * lbl_805647C4);
  p[2] = p[2] + ((*((f32 *) (base + 0x3C))) * lbl_805647C4);
  angle = lbl_80564750 * (*((f32 *) (base + 0x50)));
  p[0] = p[0] + randFloatInRange(0, -angle, angle);
  p[2] = p[2] + randFloatInRange(0, -angle, angle);
  emitEffectEntryJittered(*((s32 *) (((char *) arg0) + 4)), (f32 *) a, p, 5.0f);
  done:
  ;

  ;
}

extern "C" void createTrailGrassEffect(void *effectGroup, s32 textureResource) {
    // "trail grass": fill this effect's creation descriptor, hand it to the
    // effect builder (which allocates the effect, copies the descriptor in,
    // binds the texture resource looked up by name and registers the effect
    // under trailGrassEffectName) and keep the new effect handle in the group object at +4.
    EffectDesc desc;
    clearEffectArgs(&desc.mode);
    desc.emitterCount = 300;
    desc.emitRate = 0.8f;
    desc.phaseStep = 0.5f;
    desc.mode = 2;
    desc.f60 = 0.6f;
    desc.f5c = 4;
    desc.f0c = 2.5f;
    desc.f10 = 1.7f;
    desc.f14 = 2.5f;
    desc.f28 = 2.5f;
    desc.f2c = 1.7f;
    desc.f30 = 2.5f;
    desc.f00 = 1.0f;
    desc.f04 = 0.65f;
    desc.f08 = 1.0f;
    desc.f34 = 1.0f;
    desc.f38 = 0.65f;
    desc.f3c = 1.0f;
    desc.f40 = 1.0f;
    desc.f44 = 8.0f;
    desc.f48 = 0.7f;
    desc.f4c = 1.0f;
    desc.f8c = 1.0f;
    desc.f84 = 1.0f;
    desc.f7c = 1.0f;
    desc.f70 = -1.5f;
    desc.f74 = 1.5f;
    desc.f68 = 0.6f;
    desc.f6c = 0.4f;
    desc.f90 = 0.0f;
    desc.f94 = 1.0f;
    *(s32 *)((char *)effectGroup + 4) =
        ((s32 (*)(void *, void *, s32))createParticleEffect)(&desc.mode, (void *)trailGrassEffectName, textureResource);
}

extern "C" { extern f32 lbl_80564730, lbl_80564734, lbl_80564738, lbl_8056479C, lbl_805647A0, lbl_805647B8, lbl_805647C4, lbl_805647F0; extern f32 lbl_80564820, lbl_80564824, lbl_80564828; extern int lbl_80349A74[]; void createSandTrailEffect(void*, s32); }
/* Construct a sand-track trail handler: install the sand handler vtable, resolve the
 * terrain's sand texture resource through the terrain object, build its trail-sand
 * effect with that resource, and return the handler. */
extern "C" void* constructSandTrailHandler(void* handler, DummyReceiver_802A3314* terrainObject) {
    *(void**)handler = s_sandTrailHandlerVtable;
    s32 textureResource = terrainObject->v3(&s_textureKey);
    createSandTrailEffect(handler, textureResource);
    return handler;
}

extern "C" int s_sandTrailHandlerVtable[];
extern "C" void* __dt__14CollisionSpaceFv_802A366C(void* object, s32 deleting) {
    /* CollisionSpace destructor: install vtable, release owned resource, and optionally delete the object. */
    if (object != 0) {
        *(void**)object = &s_sandTrailHandlerVtable;
        destroyEffect(((void**)object)[1]);
        if (deleting > 0) {
            ((s32 (*)(void*))fn_80128668)(object);
        }
    }
    return object;
}

extern "C" f32 lbl_80564730, zeroFloatConstant, lbl_8056475C, lbl_8056476C, lbl_805647C4, lbl_805647DC, lbl_80564818, lbl_8056481C;
extern "C" void emitEffectEntryJittered(int, f32*, f32*, f32);
/* Emit one jittered dust particle from a 0x3C-byte terrain entry when the
 * emitter is in range and the entry's density/height thresholds pass; the
 * entry's +0x7C position is jittered by a base offset scaled by its size. */
extern "C" void fn_802A36D0(void *effectGroup, const void *terrain, s32 entryIndex) {
    unsigned char *car = *(unsigned char **)terrain;
    unsigned char *wheel = car + entryIndex * 0x3C;
    if (*(const f32 *)((const char *)terrain + 8) > 2500.0f) {
        return;
    }
    if (*(f32 *)(wheel + 0x98) < 5.0f && *(f32 *)(wheel + 0x94) < 10.0f) {
        if (0) {
            emitEffectEntryJittered(0, 0, 0, 0.0f);
        }
        return;
    }
    f32 sign = (*(f32 *)(wheel + 0x70) > 0.0f) ? 1.0f : -1.0f;
    f32 vel[3];
    f32 vx = *(f32 *)(car + 0x34);
    f32 k = 0.8f;
    vel[0] = vx * k;
    vel[1] = *(f32 *)(car + 0x38) * k;
    vel[2] = *(f32 *)(car + 0x3C) * k;
    unsigned char *car2 = *(unsigned char **)terrain;
    f32 scale = 0.05f * (sign * *(f32 *)(car2 + 0x50));
    vel[0] += *(f32 *)(car2 + 0x00) * scale;
    vel[1] += *(f32 *)(car2 + 0x04) * scale;
    vel[2] += *(f32 *)(car2 + 0x08) * scale;
    emitEffectEntryJittered(*(s32 *)((char *)effectGroup + 4), (f32 *)(wheel + 0x7C), vel, 5.0f);
}
/* Fills the sand-trail particle-effect descriptor (looping emitter group, 0xC0 emitters) and stores the created effect at self+4. */ extern "C" void createSandTrailEffect(void* self, s32 effectSeed) {
    /* Fill the "trail sand" effect descriptor and store the created effect at self+4. */
    EffectDesc desc;

    clearEffectArgs(&desc.mode);
    desc.emitterCount = 0xC0;
    desc.emitRate = lbl_80564820;
    desc.phaseStep = lbl_8056479C;
    desc.mode = 2;
    desc.f60 = lbl_80564734;
    desc.f5c = 4;
    desc.f0c = lbl_80564824;
    desc.f10 = lbl_80564738;
    desc.f14 = lbl_80564824;
    desc.f28 = lbl_80564824;
    desc.f2c = lbl_80564738;
    desc.f30 = lbl_80564824;
    desc.f00 = lbl_80564730;
    desc.f04 = lbl_80564730;
    desc.f08 = lbl_80564730;
    desc.f34 = lbl_80564730;
    desc.f38 = lbl_80564730;
    desc.f3c = lbl_80564730;
    desc.f40 = lbl_80564828;
    desc.f44 = lbl_805647A0;
    desc.f48 = lbl_80564734;
    desc.f4c = lbl_80564734;
    desc.f8c = lbl_80564730;
    desc.f84 = lbl_80564730;
    desc.f7c = lbl_80564730;
    desc.f70 = lbl_805647F0;
    desc.f74 = lbl_805647C4;
    desc.f68 = lbl_80564828;
    desc.f6c = lbl_80564730;
    desc.f90 = lbl_805647B8;
    desc.f94 = lbl_80564730;

    *(s32*)((char*)self + 4) = ((s32 (*)(void*, void*, s32))createParticleEffect)(&desc.mode, (void *)lbl_80349A74, effectSeed);
}

/* Terrain trail type 5 (water): sets the water-trail vtable, fetches the water texture resource from the terrain object, and creates the water trail effect; returns the handler. */ extern "C" void* constructWaterTrailHandler(void* self, DummyReceiver_802A3314* receiver) {
    /* Initialize self with vtable s_waterTrailHandlerVtable, query receiver for the value at s_textureKey, and set up via createWaterTrailEffect. */
    *(void**)self = s_waterTrailHandlerVtable;
    s32 textureResource = receiver->v3(&s_textureKey);
    createWaterTrailEffect(self, textureResource);
    return self;
}

extern "C" int lbl_80349B50[];
extern "C" int s_waterTrailHandlerVtable[];
extern "C" void createTrailGrassEffect(void*, s32);
extern "C" void createSmallTrailSmokeEffect(void*, s32);
extern "C" void createLargeTrailSmokeEffect(void*, s32);
extern "C" void* __dt__14CollisionSpaceFv_802A392C(void* object, s32 shouldDelete) {
    /* Destructor: restore vtable, release owned resource at +4, and optionally delete. */
    if (object != 0) {
        *(void**)object = s_waterTrailHandlerVtable;
        destroyEffect(((void**)object)[1]);
        if (shouldDelete > 0) {
            ((s32 (*)(void*))fn_80128668)(object);
        }
    }
    return object;
}

extern "C" float randFloatBetween(float, float);
extern "C" void emitEffectEntryJittered(int, float *, float *, float);
extern "C" float lbl_80564730, lbl_80564740, zeroFloatConstant, lbl_80564758, lbl_8056475C, lbl_80564760, lbl_80564764, lbl_8056476C, lbl_8056477C, lbl_805647A4, lbl_8056481C, lbl_8056482C;
#pragma push
#pragma scheduling on
extern "C" void fn_802A3990(const void *arg0, const void *arg1, int arg2)
{
  f32 v[3];
  f32 w[3];
  f32 s;
  f32 t;
  f32 k;
  unsigned char *obj = *((unsigned char **) arg1);
  unsigned char *p = obj + (arg2 * 0x3C);
  if ((*((f32 *) (((char *) arg1) + 8))) > 2500.0f || ((*((f32 *) (p + 0x94))) * (*((f32 *) (p + 0x94)))) < 100.0f)
  {
    return;
  }
  {
    f32 sx = ((*((f32 *) (p + 0x70))) > 0.0f) ? 1.0f : -1.0f;
    f32 sz = ((*((f32 *) (p + 0x94))) > 0.0f) ? 1.0f : -1.0f;
    f32 z = (*((f32 *) (p + 0x78))) - (0.4f * sz);
    f32 y = 0.25f + (*((f32 *) (p + 0x74)));
    f32 x = *((f32 *) (p + 0x70));
    v[0] = x;
    v[1] = y;
    v[2] = z;
    {
      p = *((unsigned char **) arg1);
      MtxMultVecLocal(p, v, v);
      v[0] += *((f32 *) (p + 0x24));
      v[1] += *((f32 *) (p + 0x28));
      v[2] += *((f32 *) (p + 0x2C));
    }
    obj = *((unsigned char **) arg1);
    k = 2.5f;
    s = 0.2f + (0.05f * (sx * (*((f32 *) (obj + 0x50)))));
    w[0] = (*((f32 *) (obj + 0x34))) + ((*((f32 *) obj)) * s);
    w[1] = (*((f32 *) (obj + 0x38))) + ((*((f32 *) (obj + 4))) * s);
    w[2] = (*((f32 *) (obj + 0x3C))) + ((*((f32 *) (obj + 8))) * s);
    t = 0.2f + (0.09f * (*((f32 *) (obj + 0x50))));
    k = (k < t) ? (k) : (t);
    w[0] += (*((f32 *) (obj + 0xC))) * k;
    w[1] += (*((f32 *) (obj + 0x10))) * k;
    w[2] += (*((f32 *) (obj + 0x14))) * k;
    emitEffectEntryJittered(*((int *) (((char *) arg0) + 4)), v, w, (-sx) * randFloatBetween(0.0f, 3.1415927f));
  }
}
#pragma pop
extern "C" s32 createParticleEffect(void*, void*, s32, s32);
extern "C" void clearEffectArgs(void*);
extern "C" int lbl_80349A80[];
extern "C" f32 lbl_8056472C, lbl_80564730, lbl_80564734, lbl_80564738, lbl_8056475C, lbl_80564764, lbl_80564830;
#pragma scheduling invalid_target
extern "C" void createWaterTrailEffect(void *effectGroup, s32 textureResource) {
    /* Configures and creates the "trail water" particle effect, storing its handle at effectGroup+4. */
    EffectDesc desc;
    clearEffectArgs(&desc.mode);
    desc.mode = 2;
    desc.emitterCount = 0x100;
    desc.emitRate = lbl_80564734;
    desc.phaseStep = lbl_80564830;
    desc.f0c = lbl_80564730;
    desc.f10 = lbl_80564730;
    desc.f14 = lbl_80564730;
    desc.f28 = lbl_80564730;
    desc.f2c = lbl_80564730;
    desc.f30 = lbl_80564730;
    desc.f00 = lbl_80564730;
    desc.f04 = lbl_80564730;
    desc.f08 = lbl_80564730;
    desc.f34 = lbl_80564730;
    desc.f38 = lbl_80564730;
    desc.f3c = lbl_80564730;
    desc.f48 = lbl_80564738;
    desc.f4c = lbl_8056472C;
    desc.f5c = 5;
    desc.f60 = lbl_80564738;
    desc.f6c = lbl_80564734;
    desc.f68 = lbl_80564764;
    desc.f74 = lbl_80564730;
    desc.f70 = lbl_8056475C;
    desc.f8c = lbl_80564730;
    desc.f84 = lbl_80564730;
    desc.f7c = lbl_80564730;
    desc.f94 = lbl_80564730;
    *(s32 *)((char *)effectGroup + 4) = ((s32 (*)(void *, void *, s32))createParticleEffect)(&desc.mode, lbl_80349A80, textureResource);
}
#pragma scheduling on
/* Construct a terrain effect object: set its vtable, read its texture resource
 * key, and initialize the effect using that resource. */
/* Constructs a mud-trail effect handler: sets its vtable, fetches the mud texture resource via the receiver, and initializes the effect from it. */ extern "C" void *constructMudTrailHandler(void *handler, DummyReceiver_802A3314 *receiver) {
    *(void **)handler = lbl_80349AB0;
    s32 textureResource = receiver->v3(&s_textureKey);
    createMudTrailEffect(handler, textureResource);
    return handler;
}

/* Destructor for CollisionSpace: restores its vtable, releases the owned
 * resource at offset +4, and deletes the object when shouldDelete > 0. */
extern "C" void* __dt__14CollisionSpaceFv_802A3D98(void* self, s32 shouldDelete) {
    if (self != 0) {
        *(void**)self = &lbl_80349AB0;
        destroyEffect(*(void**)((char*)self + 4));
        if (shouldDelete > 0) {
            ((s32 (*)(void*))fn_80128668)(self);
        }
    }
    return self;
}

/* Clears the field at offset 8 for each active entry, advancing by 4 bytes per entry. */
/* Reset virtual: zero one word per track (global track count) starting at handler+8. */ extern "C" void resetTrailHandler(void *handler) {
    register f32 zero = 0.0f;
    u8 *slot = (u8 *)handler;
    s32 trackIndex = 0;
    while (trackIndex < ((s32 (*)(void))getTrackCount)()) {
        *(f32 *)(slot + 8) = zero;
        slot += 4;
        ++trackIndex;
    }
}

extern "C" void fn_802A3E58(const void *arg0, const void *arg1, int arg2)
{
  f32 v[3];
  f32 w[3];
  f32 s;
  f32 t;
  f32 k;
  f32 dist = *((f32 *) (((char *) arg1) + 8));
  int off = arg2 * 0x3C;
  unsigned char *p = *((unsigned char **) arg1) + off;
  unsigned char *obj;
  f32 tmp;
  if (dist > 2500.0f)
  {
    return;
  }
  tmp = *((f32 *) (p + 0x94));
  if ((tmp * tmp) < 100.0f)
  {
    tmp = tmp;
  }
  else
  {
    f32 sx;
    f32 sz;
    if ((*((f32 *) (p + 0x70))) > 0.0f)
    {
      sx = 1.0f;
    }
    else
    {
      sx = -1.0f;
    }
    if ((*((f32 *) (p + 0x94))) > 0.0f)
    {
      sz = 1.0f;
    }
    else
    {
      sz = -1.0f;
    }
    f32 z = (*((f32 *) (p + 0x78))) - (0.4f * sz);
    f32 y = 0.25f + (*((f32 *) (p + 0x74)));
    f32 x = *((f32 *) (p + 0x70));
    v[0] = x;
    v[1] = y;
    v[2] = z;
    {
      p = *((unsigned char **) arg1);
      MtxMultVecLocal(p, v, v);
      v[0] += *((f32 *) (p + 0x24));
      v[1] += *((f32 *) (p + 0x28));
      v[2] += *((f32 *) (p + 0x2C));
    }
    obj = *((unsigned char **) arg1);
    k = 2.5f;
    s = 0.2f + (0.05f * (sx * (*((f32 *) (obj + 0x50)))));
    w[0] = (*((f32 *) (obj + 0x34))) + ((*((f32 *) obj)) * s);
    w[1] = (*((f32 *) (obj + 0x38))) + ((*((f32 *) (obj + 4))) * s);
    w[2] = (*((f32 *) (obj + 0x3C))) + ((*((f32 *) (obj + 8))) * s);
    t = 0.2f + (0.09f * (*((f32 *) (obj + 0x50))));
    k = (k < t) ? (k) : (t);
    w[0] += (*((f32 *) (obj + 0xC))) * k;
    w[1] += (*((f32 *) (obj + 0x10))) * k;
    w[2] += (*((f32 *) (obj + 0x14))) * k;
    emitEffectEntryJittered(*((int *) (((char *) arg0) + 4)), v, w, (-sx) * randFloatBetween(0.0f, 3.1415927f));
  }
}

extern "C" f32 lbl_80564834;
#pragma scheduling invalid_target
extern "C" void updateEmitterPhaseJittered(const void *particleSystem, const void *emitter)
{
    /* Advance an emitter's looping 0..1 phase, firing the particle emitter with a
     * random angle offset when the phase passes the wrap point, then wrapping and
     * incrementing it. */
    s32 trackIndex = *((const s32 *) (((const char *) emitter) + 0x28));
    f32 *phase = (f32 *) (((char *) particleSystem) + (trackIndex << 2));
    s32 shouldEmit = phase[2] > (1.0f - s_floatEpsilon);
    if (shouldEmit)
    {
        f32 angleOffset = randFloatBetween(-3.14159274f, 3.14159274f);
        emitEffectEntryJittered(*((const s32 *) (((const char *) particleSystem) + 4)), (f32 *) emitter, (f32 *) (((const char *) emitter) + 0xC), angleOffset);
    }
    trackIndex = *((const s32 *) (((const char *) emitter) + 0x28));
    phase = (f32 *) (((char *) particleSystem) + (trackIndex << 2));
    if (phase[2] > (1.0f - s_floatEpsilon))
    {
        if (phase || s_floatEpsilon)
        {
            phase[2] = phase[2] - 1.0f;
        }
        else
        {
            phase[2] = phase[2] - 1.0f;
        }
    }
    phase[2] += 0.1f;
}
#pragma scheduling on
extern "C" void clearEffectArgs(void *);
extern "C" f32 lbl_8056472C, lbl_80564730, lbl_80564734, lbl_80564738;
extern "C" f32 lbl_8056475C, lbl_80564760, lbl_805647C8, lbl_80564830;
extern "C" u8 lbl_80349A8C[];
/* Fills the "trail mud" particle-effect descriptor and stores the created effect handle at owner+4. */
extern "C" void createMudTrailEffect(void *owner, s32 textureResource) {
    EffectDesc desc;
    clearEffectArgs(&desc.mode);
    desc.mode = 2;
    desc.emitterCount = 0x100;
    desc.emitRate = lbl_80564734;
    desc.phaseStep = lbl_80564830;
    desc.f0c = lbl_80564730;
    desc.f10 = lbl_80564730;
    desc.f14 = lbl_80564730;
    desc.f28 = lbl_80564730;
    desc.f2c = lbl_80564730;
    desc.f30 = lbl_80564730;
    desc.f00 = lbl_80564730;
    desc.f04 = lbl_80564730;
    desc.f08 = lbl_80564730;
    desc.f34 = lbl_80564730;
    desc.f38 = lbl_80564730;
    desc.f3c = lbl_80564730;
    desc.f48 = lbl_80564738;
    desc.f4c = lbl_8056472C;
    desc.f5c = 5;
    desc.f60 = lbl_80564738;
    desc.f6c = lbl_805647C8;
    desc.f68 = lbl_80564760;
    desc.f74 = lbl_80564730;
    desc.f70 = lbl_8056475C;
    desc.f8c = lbl_80564730;
    desc.f84 = lbl_80564730;
    desc.f7c = lbl_80564730;
    desc.f94 = lbl_80564730;
    *(s32 *)((char *)owner + 4) =
        ((s32 (*)(void *, void *, s32))createParticleEffect)(&desc.mode, lbl_80349A8C, textureResource);
}

#pragma use_lmw_stmw off
extern "C" void *fn_802A42C8(void *arg0, void *arg1, s32 arg2)
{
    struct RampParams {
        f32 start;
        f32 mid;
        f32 end;
        f32 midTime;
    };
    struct Params {
        s32 count;
        f32 lifetime;
        f32 f08;
        f32 f0c;
        f32 f10;
        f32 f14;
        f32 f18;
        f32 f1c;
        f32 f20;
        f32 f24;
        f32 f28;
        f32 f2c;
        RampParams ramp1;
        RampParams ramp2;
    };
    struct Ramp {
        f32 start;
        f32 slope1;
        f32 slope2;
        f32 midTime;
    };
    struct PartSys {
        void *entries;
        s32 activeCount;
        s32 maxCount;
        f32 lifetime;
        f32 invLifetime;
        f32 f14;
        f32 f18;
        f32 f1c;
        f32 f20;
        f32 f24;
        f32 f28;
        f32 f2c;
        f32 f30;
        f32 f34;
        f32 f38;
        f32 f3c;
        Ramp ramp1;
        Ramp ramp2;
        void *texture;
        f32 f64;
    };

    f32 r2Slope2;
    f32 r2Slope1;
    f32 r2MidTime;
    f32 r2Mid;
    f32 r2Start;
    f32 r1Slope2;
    f32 r1Slope1;
    f32 r1MidTime;
    f32 r1Start;
    f32 p28;
    f32 gravity;
    f32 p24;
    f32 p20;
    register f32 p1c;
    register f32 p18;
    register f32 p14;
    register f32 p10;
    register f32 p0c;
    register f32 p08;
    register f32 invLifetime;
    register f32 one;
    register f32 p04;

    s32 count = ((const Params *)arg1)->count;
    void *entries = operatorNewArray((count << 5) + 0x10, lbl_80349A98);
    entries = constructNewArray(entries, noopParticleEntryInit, 0, 0x20, count);

    one = lbl_80564730;
    p04 = ((const Params *)arg1)->lifetime;
    invLifetime = one / p04;
    p08 = ((const Params *)arg1)->f08;
    p0c = ((const Params *)arg1)->f0c;
    p10 = ((const Params *)arg1)->f10;
    p14 = ((const Params *)arg1)->f14;
    p18 = ((const Params *)arg1)->f18;
    p1c = ((const Params *)arg1)->f1c;
    p20 = ((const Params *)arg1)->f20;
    p24 = ((const Params *)arg1)->f24;
    gravity = lbl_80564838;
    gravity *= ((const Params *)arg1)->f2c;
    p28 = ((const Params *)arg1)->f28;
    r1Start = ((const Params *)arg1)->ramp1.start;
    f32 r1Mid = ((const Params *)arg1)->ramp1.mid;
    r1MidTime = ((const Params *)arg1)->ramp1.midTime;
    r1Slope1 = (r1Mid - r1Start) / r1MidTime;
    r1Slope2 = (((const Params *)arg1)->ramp1.end - r1Mid) / (one - r1MidTime);
    r2Start = ((const Params *)arg1)->ramp2.start;
    r2Mid = ((const Params *)arg1)->ramp2.mid;
    r2MidTime = ((const Params *)arg1)->ramp2.midTime;
    r2Slope1 = (r2Mid - r2Start) / r2MidTime;
    r2Slope2 = (((const Params *)arg1)->ramp2.end - r2Mid) / (one - r2MidTime);

    ((PartSys *)arg0)->entries = entries;
    ((PartSys *)arg0)->maxCount = count;
    ((PartSys *)arg0)->lifetime = p04;
    ((PartSys *)arg0)->invLifetime = invLifetime;
    ((PartSys *)arg0)->f14 = p08;
    ((PartSys *)arg0)->f1c = p0c;
    ((PartSys *)arg0)->f20 = p10;
    ((PartSys *)arg0)->f24 = p14;
    ((PartSys *)arg0)->f28 = p18;
    ((PartSys *)arg0)->f2c = p1c;
    ((PartSys *)arg0)->f30 = p20;
    ((PartSys *)arg0)->f34 = p24;
    ((PartSys *)arg0)->f38 = gravity;
    ((PartSys *)arg0)->f3c = p28;
    ((PartSys *)arg0)->ramp1.start = r1Start;
    ((PartSys *)arg0)->ramp1.slope1 = r1Slope1;
    ((PartSys *)arg0)->ramp1.slope2 = r1Slope2;
    ((PartSys *)arg0)->ramp1.midTime = r1MidTime;
    ((PartSys *)arg0)->ramp2.start = r2Start;
    ((PartSys *)arg0)->ramp2.slope1 = r2Slope1;
    ((PartSys *)arg0)->ramp2.slope2 = r2Slope2;
    ((PartSys *)arg0)->ramp2.midTime = r2MidTime;

    ((PartSys *)arg0)->texture = ((void *(*)(s32, s32))RegisterTextureByName)(arg2, 0);

    f32 upper = 0.5f - ((PartSys *)arg0)->ramp1.midTime;
    f32 clampUpper = 0.0f > upper ? 0.0f : upper;
    f32 clampLower = ((PartSys *)arg0)->ramp1.midTime < 0.5f ? ((PartSys *)arg0)->ramp1.midTime : 0.5f;
    f32 val = ((PartSys *)arg0)->ramp1.start + ((PartSys *)arg0)->ramp1.slope1 * clampLower + ((PartSys *)arg0)->ramp1.slope2 * clampUpper;
    ((PartSys *)arg0)->f64 = (f32)((f64 (*)(f32))mslLog2)(2.0f / val);

    resetParticleEmitter(arg0);
    return arg0;
}
/* No-op per-element initializer for the 0x20-byte particle entry array built in fn_802A42C8; compiles to a bare blr. */ extern "C" void noopParticleEntryInit(void) {
    /* Empty per-element initializer callback passed to constructNewArray when it
       builds the dynamic array of 0x20-byte entries in fn_802A42C8.  Invoked
       once per entry, it does nothing; compiles to a bare 'blr'. */
}

extern "C" void releaseTextureRef(s32);
extern "C" void freeNewArrayBlock(s32);
#pragma scheduling on
/* Destroys the particle/emitter owner at arg0: releases the texture handle at +0x60, frees the owned buffer stored at +0 (allocated with 0x10-byte header, so freed at pointer-0x10), and deletes the object itself when shouldDelete > 0. */
/* Destroy a dust-ramp object: release its texture ref at +0x60, free the owned buffer (header at -0x10), and delete the object when destroyObject > 0. */ extern "C" void *destroyDustRamp(void *ramp, s32 destroyObject) {
    s32 buffer;
    if (ramp != 0) {
        ((void (*)(s32))releaseTextureRef)(*(s32 *)((u8 *)ramp + 0x60));
        buffer = *(s32 *)ramp;
        if (buffer != 0) {
            ((void (*)(s32))freeNewArrayBlock)(buffer - 0x10);
        }
        if (destroyObject > 0) {
            ((void (*)(void *))fn_80128668)(ramp);
        }
    }
    return ramp;
}
/* Reset a particle emitter: clear the count at +0x4 and zero the activity accumulator at +0x18. */ extern "C" void resetParticleEmitter(void *emitter) {
    f32 zero = zeroFloatConstant;
    /* Reset the particle emitter: clear the count at +0x4 and zero the
     * accumulator at +0x18 (zeroFloatConstant is 0.0f). */
    *(volatile s32 *)((char *)emitter + 0x4) = 0;
    *(volatile f32 *)((char *)emitter + 0x18) = zero;
}

extern "C" f32 randFloatBetween(f32, f32);
extern "C" f32 getGameTimeSeconds(void);
#pragma scheduling invalid_target
extern "C" void spawnTrailParticle(void* pool, void* pos, void* vel, f32 weight) {
    /* Append a 32-byte trail-particle record (position, velocity scaled by the
     * emitter's per-axis factors plus random jitter from randFloatBetween, current
     * game time from getGameTimeSeconds, and the passed weight) at the pool's write
     * index, but only when the pool has free capacity and the emitter's
     * activity value at +0x18 exceeds the 1.0 - s_floatEpsilon threshold. */
    f32 savedWeight = weight;
    long writeIndex = *(s32*)((char*)pool + 4);
    if (writeIndex >= *(s32*)((char*)pool + 8))
        return;
    s32 isActive = *(f32*)((char*)pool + 0x18) >
        lbl_80564730 - s_floatEpsilon;
    if (!isActive)
        return;
    f32 posX = *(f32*)pos;
    f32 posY = *(f32*)((char*)pos + 4);
    f32* dst = (f32*)(*(s32*)pool + (writeIndex << 5));
    dst[0] = posX;
    f32 posZ = *(f32*)((char*)pos + 8);
    dst[1] = posY;
    dst[2] = posZ;
    dst[3] = *(f32*)vel * *(f32*)((char*)pool + 0x1c) +
        randFloatBetween(-*(f32*)((char*)pool + 0x28), *(f32*)((char*)pool + 0x28));
    dst[4] = *(f32*)((char*)pool + 0x34) +
        (*(f32*)((char*)vel + 4) * *(f32*)((char*)pool + 0x20) +
         randFloatBetween(-*(f32*)((char*)pool + 0x2c), *(f32*)((char*)pool + 0x2c)));
    dst[5] = *(f32*)((char*)vel + 8) * *(f32*)((char*)pool + 0x24) +
        randFloatBetween(-*(f32*)((char*)pool + 0x30), *(f32*)((char*)pool + 0x30));
    dst[6] = ((f32 (*)(void))getGameTimeSeconds)();
    dst[7] = savedWeight;
    *(s32*)((char*)pool + 4) = *(s32*)((char*)pool + 4) + 1;
}

/* Advance a particle system by one frame: integrate each live particle
 * (velocity damped by the system drag, gravity on Y, position by
 * velocity * step), compact the expired ones out of the list, then wrap
 * and advance the phase accumulator. */
extern "C" void advanceParticleSystem(s32 systemPtr) {
    struct Vec3 { f32 x, y, z; };
    struct Particle { Vec3 pos; Vec3 vel; f32 age, pad; };
    struct ParticleSystem {
        struct Particle *particles;
        s32 liveCount;
        f32 unk8, elapsedTime, unk10, phaseStep, phase;
        f32 reserved[7];
        f32 gravityScale, drag;
    };
    struct ParticleSystem *sys = (struct ParticleSystem *)systemPtr;
    struct Particle *dst;
    s32 i;
    f32 elapsed;
    f32 step;
    f32 gravity;
    f32 damping;

    elapsed = getGameTimeSeconds() - sys->elapsedTime;
    step = readFrameTime();
    gravity = step * sys->gravityScale;
    damping = lbl_80564730 - (sys->drag * step);
    dst = sys->particles;
    for (i = 0; i < sys->liveCount; i++) {
        struct Particle *src = &sys->particles[i];
        if (src->age > elapsed) {
            Vec3 vel;
            vel.x = src->vel.x * damping;
            vel.y = src->vel.y * damping;
            vel.z = src->vel.z * damping;
            vel.y -= gravity;
            dst->pos.x = src->pos.x + vel.x * step;
            dst->pos.y = src->pos.y + vel.y * step;
            dst->pos.z = src->pos.z + vel.z * step;
            dst->vel = vel;
            dst->age = src->age;
            dst->pad = src->pad;
            dst++;
        }
    }
    f32 one = lbl_80564730;
    f32 phase = sys->phase;
    f32 advance = sys->phaseStep;
    sys->liveCount = dst - sys->particles;
    if (phase > one - s_floatEpsilon)
        sys->phase = phase - one;
    sys->phase = sys->phase + advance;
}

/* Draw a particle system's live particles: set the draw state, then for each
 * 0x20-byte particle turn its age into two ramped factors that drive its alpha
 * and size, and submit it to the billboard renderer. */
extern "C" s32 drawParticleSystem(void *arg0) {
    char *system = (char *)arg0;
    s32 offset, i, rawAlpha, clampedAlpha;
    struct { f32 value; } limitStorage;
    f32 &minValue = limitStorage.value;
    f32 now;
    f32 savedState, alphaScale, rampHigh, age, rampLow;

    if (*(s32 *)(system + 4) >= 1) {
        savedState = setFloatStateStub(*(f32 *)(system + 0x64));
        DrawList_ResetAndBeginMode2((void *)*(s32 *)(system + 0x60));
        if (beginParticleMeshPass((void *)*(s32 *)(system + 4))) {
            now = ((f32 (*)())getGameTimeSeconds)();
            minValue = zeroFloatConstant;
            alphaScale = lbl_8056483C;
            for (i = 0, offset = 0; i < *(s32 *)(system + 4); offset += 0x20, i++) {
                char *p = *(char **)system + offset;
                age = *(f32 *)(system + 0x10) * (now - *(f32 *)(p + 0x18));
                rampHigh = age - *(f32 *)(system + 0x5C);
                if (minValue > rampHigh)
                    rampHigh = minValue;
                rampLow = *(f32 *)(system + 0x5C);
                rampLow = rampLow < age ? rampLow : age;
                rawAlpha = (s32)(alphaScale * (*(f32 *)(p + 0x1C) *
                    (*(f32 *)(system + 0x50) + *(f32 *)(system + 0x54) * rampLow +
                     *(f32 *)(system + 0x58) * rampHigh)));
                clampedAlpha = rawAlpha & ((-rawAlpha & ~rawAlpha) >> 31);
                if (clampedAlpha < 0xFF)
                    rawAlpha = clampedAlpha;
                else
                    rawAlpha = 0xFF;
                unsigned int color = (rawAlpha << 24) | 0xFFFFFF;
                rampHigh = age - *(f32 *)(system + 0x4C);
                if (minValue > rampHigh)
                    rampHigh = minValue;
                rampLow = *(f32 *)(system + 0x4C);
                rampLow = rampLow < age ? rampLow : age;
                drawBillboardParticle(color, 0,
                    *(f32 *)(system + 0x40) + *(f32 *)(system + 0x44) * rampLow +
                    *(f32 *)(system + 0x48) * rampHigh,
                    *(f32 *)p, *(f32 *)(p + 4), *(f32 *)(p + 8));
            }
            endParticleDraw();
        }
        DrawList_RestoreNormalMode();
        setFloatStateStub(savedState);
    }
}

#pragma scheduling on
/* CodeWarrior deleting-destructor helper: free object via Mem_freeObject (fn_80128668)
   when deleteFlag > 0, then return object. */
/* Deleting-destructor helper: free the object with the ring allocator when deleteFlag is set, then return it. */ extern "C" s32 deleteObjectWhenFlaggedAndReturn(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

// Trivial virtual getter on the title-screen plane object: always returns 0.
/* Trivial virtual getter on the title-screen plane object: always returns 0. */ extern "C" u8 titlePlaneAlwaysZeroGetter(void) {
    return 0;
}

// Forwards the virtual v2() call to the TPlaneSub member (m_a) of the given TBlackPlane.
/* Forward virtual v2() to the front-plane child (m_a at +4) of the given TBlackPlane. */ extern "C" void forwardV2ToFrontPlane(void* blackPlane) {
    ((ebi::title::TBlackPlane*)blackPlane)->m_a->v2();
}

// Forwards the virtual v3() call to the TPlaneSub member (m_a) of the given TBlackPlane.
/* Forwards the virtual v3() call to the m_a (front-plane) child of the TBlackPlane. */ extern "C" void forwardV3ToFrontPlane(void* blackPlane) {
    ((ebi::title::TBlackPlane*)blackPlane)->m_a->v3();
}

// Forwards the virtual v4() call to the TPlaneSub member (m_a) of the given TBlackPlane.
/* Forwards the virtual v4() call to the m_a (front-plane) child of the TBlackPlane. */ extern "C" void forwardV4ToFrontPlane(void* blackPlane) {
    ((ebi::title::TBlackPlane*)blackPlane)->m_a->v4();
}

// Forwards the virtual v5() call to the TPlaneSub member (m_a) of the given TBlackPlane.
/* Forwards the virtual v5() call to the m_a (front-plane) child of the TBlackPlane. */ extern "C" void forwardV5ToFrontPlane(void* blackPlane) {
    ((ebi::title::TBlackPlane*)blackPlane)->m_a->v5();
}

// Forwards the virtual v6() call to the TPlaneSub member (m_a) of the given TBlackPlane.
/* Forwards the virtual v6() call to the m_a (front-plane) child of the TBlackPlane. */ extern "C" void forwardTBlackPlaneSubV6(void* blackPlane) {
    ((ebi::title::TBlackPlane*)blackPlane)->m_a->v6();
}

// Forwards the virtual v7() call to the TPlaneSub member (m_a) of the given TBlackPlane.
/* Forward virtual v7() to the front-plane child (m_a at +4) of the given TBlackPlane. */ extern "C" void forwardV7ToFrontPlane(void* blackPlane) {
    ((ebi::title::TBlackPlane*)blackPlane)->m_a->v7();
}

/* getType() implementation for the type-1 terrain item handler: returns its fixed type id, 1
 * (one of the ids 1-6 the createTerrainTrailHandler cache keys on; id 1 selects the initDustTrailHandler handler). */
/* getType() virtual for the dust trail handler: returns its fixed type id 1, the key createTerrainTrailHandler's cache uses to pick initDustTrailHandler. */ extern "C" u32 getDustTrailHandlerType(void) { return 1; }

// getType() implementation for the type-2 terrain item handler (vtable lbl_80349B50):
// returns its fixed type id, 2 (one of the ids 1-6 the createTerrainTrailHandler cache keys on;
// id 2 selects the initTrailSmokeEffectGroup handler).
/* getType() for the type-2 terrain item handler (vtable lbl_80349B50): returns fixed id 2, selecting the smoke trail effect group. */ extern "C" u8 getSmokeTrailHandlerType(void) {
    return 2;
}

// getType() implementation for a terrain item handler: returns its fixed type id, 3
// (one of the ids 1-6 the createTerrainTrailHandler cache keys on; id 3 selects the constructTrailGrassHandler handler).
/* getType() virtual for the grass trail handler: returns its fixed type id 3, the key createTerrainTrailHandler's cache uses to pick constructTrailGrassHandler. */ extern "C" u32 getGrassTrailHandlerType(void) { return 3; }

// getType() implementation for a terrain item handler: returns its fixed type id, 4
// (one of the ids 1-6 the createTerrainTrailHandler cache keys on; id 4 selects the constructSandTrailHandler handler).
/* getType() virtual for the sand trail handler: returns its fixed type id 4, the key createTerrainTrailHandler's cache uses to pick constructSandTrailHandler. */ extern "C" u32 getSandTrailHandlerType(void) { return 4; }

// getType() implementation for a terrain item handler: returns its fixed type id, 5
// (one of the ids 1-6 the createTerrainTrailHandler cache keys on).
/* getType() for the type-5 terrain item handler: returns fixed id 5, selecting the water trail handler. */ extern "C" u32 getWaterTrailHandlerType(void) { return 5; }

/* getType() virtual for the mud trail handler: returns its fixed type id 6, the key createTerrainTrailHandler's cache uses to pick constructMudTrailHandler. */ extern "C" u32 getMudTrailHandlerType(void) {
    /* Return this ebi::title class's unique type identifier (6) in the 1-based sequence. */
    return 6;
}
