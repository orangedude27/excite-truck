#include "revolution/BTE/stack/include/btm_api.h"
#include "revolution/BTE/stack/btm/btm_int.h"
#include "revolution/BTE/stack/include/hcimsgs.h"
#include "revolution/BTE/gki/platform/gki_int.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void refreshSkagbagFieldCache(int);
extern float alwaysZeroVirtualGetter(void);
extern float getViewportAspect(void);
extern float getViewAngle(void);
extern double __ieee754_tan(double);
extern double atan(double);
extern double sin(double);
extern double fabs(double);
extern void *findGridCell();
extern void appendWaveCornerRecord(int *, short, short, short, short, int, int, int, float, int);
extern void reserveWaveCornerSlot(int *, short);
extern int allocWaveTableSlot(int);
extern int getTableEntryCount(void *);
extern int getSkagbagRecordAddress(int *, int);
extern void finalizeShortListLastIndex(void *);
extern void appendShortToList(void *, short);
extern void resetPointListAndAppend(void *, short);
extern unsigned short appendPointToGlobalState(int);
extern void getTerrainGridCellPosition(void *, int, int, int);
extern void fn_802B0114(void);
extern s32 mapPieceLayerIndex(void *);
extern s32 mapPieceItemFlag(void *);
extern s32 getTerrainGridCellCount(void *);
extern float getGroundHeightAndNormal(int, float, float);
extern void enableCpuLighting(void);
extern void updateAndDrawTreeVolumes(void);
extern void disableCpuLighting(void);
extern void drawMaterialSetGroups(int);
extern void resetSkagTableSelectionFilter(void);
extern char s_softWaterMapPresent;
extern char gWaveTableWorkspace[4];
extern int gWaveCellCornerOrder;
extern float lbl_80564B38;
extern int waveBucketOffsets[8];
extern int lbl_8055CD7C;
extern int operatorNewArray(int, void *);
extern double mslSqrt(float, float, float);
extern void *gWaterLayerMode;
extern void fn_80128668(void*);
extern char sCrystalMode;
extern int lbl_8055F97C;
extern const float gridCellSize;
extern float f32Half;
extern float playAreaHalfExtent;
extern float lbl_80564BB0;
extern float queryGroundHeight(float, float);
extern unsigned int fn_802BBD38(short, short);
struct ETConfigPaths;
static char lbl_8034A020[] = "swlmap.tex";
static char lbl_8034A02C[] = "water_layer";
static char lbl_8034A038[] = "crystal_mode";
extern float lbl_804BE090[];
extern float lbl_80564B40;
extern float lbl_80564B44;
extern float lbl_80564B68;
extern float lbl_80564B48;
extern float lbl_80564B4C;
extern float lbl_80564B50;
extern float lbl_80564B54;
extern float lbl_80564B58;
extern float lbl_80564B5C;
extern float lbl_80564B60;
extern float lbl_80564B64;
extern float f32Half;
extern double lbl_80564B70;
    extern unsigned char isResourceRegistered(void *);
    struct ETConfigPaths;
    struct ETConfigName {
    char text[0xC];
};
struct ETConfigPaths {
    struct ETConfigName name;
    char lookupKey[0xC];
    char statusKey[8];
};
extern void fn_802BE7F8(void);
extern void fn_802B40F8(void);
extern void initTrisDebugAndBlockPool(void);
extern void setupSwlMapLightmap(void);
extern void fn_802B1E28(void);
extern void initUMat(void);
extern void loadMatMapLayers(void);
extern void loadRoadOpacityTexture(void);
extern void fn_802B9B68(void);
extern void initTreeSystems(void);
extern void loadBoatModels(void);
extern void initWaterSystem(void);
extern void collectUMatSets(void);
extern void *getGlobalParameters(void);
extern void initDefaultFanGridCells(void);
#pragma cplusplus on
class ETConfigAccess {
public:
    virtual void unused00() = 0;
    virtual void unused04() = 0;
    virtual void unused08() = 0;
    virtual void unused0C() = 0;
    virtual void unused10() = 0;
    virtual void unused14() = 0;
    virtual void *lookup(char *, int) = 0;
    virtual void unused24() = 0;
    virtual void unused28() = 0;
    virtual void unused2C() = 0;
    virtual char status(char *, int) = 0;
};
#pragma cplusplus reset
/* Global-object destructor: zero the 3-word object-list header and free the list when shouldDelete is set. */ void* destroyValueFileObjectList(void* object, s32 shouldDelete) {
    /* Clears a 3-word object header and frees it when requested (global destructor). */
    if (object != 0) {
        if (object != 0) {
            *(s32 *)object = 0;
            *((s32 *)object + 1) = 0;
            *((s32 *)object + 2) = 0;
        }
        if (shouldDelete > 0)
            fn_80128668(object);
    }
    return object;
}

#pragma scheduling invalid_target
/* Fill waveBucketOffsets[1..] with per-level offsets for a gridSize pyramid and allocate the gWaveTableWorkspace buffer sized for it. */ void allocWaveTableWorkspace(int gridSize) {
    /* Build a bucket offset table and allocate a wave table buffer sized for it. */
    int *levelOffset = &waveBucketOffsets[1];
    int totalSize = 0;
    int levelSize = 2;
    while (levelSize <= gridSize) {
        *levelOffset = totalSize;
        totalSize += (levelSize + 1) * 4;
        levelOffset++;
        levelSize *= 2;
    }
    *(int *)gWaveTableWorkspace = operatorNewArray(totalSize * 2, &lbl_8055CD7C);
}
#pragma scheduling on
extern void releaseBufferPointer(void *);
extern void setDrawListColor(int);
extern void setLightAmbientColor(int);
extern void releaseSkyModelHandle(void);
extern char isSoftWaterMapPresent(void);
extern void shutdownWaterSystem(void);
extern void destroyBoatModels(void);
extern void shutdownTreeSystem(void);
extern void fn_802B9D08(void);
extern void resetTreeShadowListCommitFlag(void);
extern void shutdownUMat(void);
extern void releaseRoadOpacityTexture(void);
extern void destroyMaterialRegistry(void);
extern void releaseSwlMapTextureSlots(void);
extern void clearEntryList(void);
extern void freeSkagbagTables(void);
extern void releaseMatMapLayerTextures(void);
extern void freeAllFanGridCells(void);
extern void reloadSunDirection(void);
extern int KERNEL_GetTimeMs();
extern void initFanInfoVisibilityMasks(void);
extern int Abend_Log(char *, char *, ...);
extern void initWorldGrids(void);
extern int gActiveMaterialSet;
extern char s_fanInfoTaskName[];
extern char s_tookMsFormat[];
/* Release the wave-table workspace buffer: pass releaseBufferPointer the address of the
 * global slot gWaveTableWorkspace that holds the buffer base (allocated by
 * allocWaveTableWorkspace), so it frees the buffer and zeroes the slot.  Called from the
 * subsystem shutdown sequence in runUIFallbackCleanup. */
/* Release the wave-table workspace buffer held in the global slot gWaveTableWorkspace. */ void releaseWaveTableWorkspace(void) { releaseBufferPointer(gWaveTableWorkspace); }

/* If the object holds a buffer pointer at offset 0, free it and clear the field. */
/* Free the buffer pointer held at offset 0 of obj (if any) and clear the field to NULL. */ void releaseBufferPointer(void *obj) {
    void *buffer = *(void **)obj;
    if (buffer != NULL) {
        freeNewArrayBlock(buffer);
        *(void **)obj = NULL;
    }
}

/* Pick the order in which fn_802AEB3C emits the four corners of a wave grid cell,
 * from the X and Z components of row 2 of the view model matrix: the 2-bit code
 * (0..3) combines sign(row2.x) with whether row2.x and row2.z share a sign. */
void classifyWaveCellOrientation(void *modelMatrix) {
    float row2X = *(float *)((char *)modelMatrix + 0x18);
    int cornerOrder;
    if (row2X * *(float *)((char *)modelMatrix + 0x20) > lbl_80564B38) {
        if (row2X > lbl_80564B38) cornerOrder = 3;
        else cornerOrder = 0;
        gWaveCellCornerOrder = cornerOrder;
        return;
    }
    if (row2X > lbl_80564B38) cornerOrder = 1;
    else cornerOrder = 2;
    gWaveCellCornerOrder = cornerOrder;
}

#pragma scheduling invalid_target
/* 2D distance in the XZ plane between two points: sqrt(dx^2 + dz^2). */ float xzDistance(const void *pointA, const void *pointB) {
    /* Return the 2D distance between two points in the XZ plane (sqrt of dx^2 + dz^2). */
#define Sqrt mslSqrt
    const float *a = (const float *)pointA;
    const float *b = (const float *)pointB;
    float dz = a[2] - b[2];
    float dx = a[0] - b[0];
    float dz2 = dz * dz;
    float dx2 = dx * dx;
    return (float)((double (*)(double))Sqrt)(dx2 + dz2);
#undef Sqrt
}
extern void beginModelBatch(void);
extern float gPostRaceClipScale;
extern void scaleClipPlanes(float);
extern void resetRaceSubsystems(int);
extern void DrawList_reapplyProjection(void);
extern void drawWorldGeometryPass(int);
extern void submitStaticGobModels(void);
extern void submitModelBatch(void);
extern void DrawList_resetAlpha(void);
extern void drawBatchedStaticGobs(void);
/* Apply post-race/reset UI state: scale clip planes by 1.1 (with backup), reset race subsystems, and re-run the world draw passes. */ void applyPostRaceUiState(void) {
    /* Apply post-race/reset UI/view state: enable drawlist, scale camera by 1.1
       (gPostRaceClipScale), toggle HUD/input modes, and run finalizers. */
    beginModelBatch();
    scaleClipPlanes(gPostRaceClipScale);
    resetRaceSubsystems(0);
    DrawList_reapplyProjection();
    drawWorldGeometryPass(0);
    submitStaticGobModels();
    submitModelBatch();
    DrawList_resetAlpha();
    drawBatchedStaticGobs();
}

#pragma scheduling on
void resetRoadRecordCount(void);
void buildFallbackRoadObjectList(void);
void finalizeListNodePool(void);
void initObjectGridPool(void);
#pragma scheduling invalid_target
/* World-grid startup: reset the state flag (resetRoadRecordCount), build the fallback
 * grid-entry list when the "swlmap.tex" present flag (isSoftWaterMapPresent) is clear,
 * then finish node accounting (finalizeListNodePool) and build/sort the water list
 * (initObjectGridPool). */
/* World-grid startup: reset the road-record count, build the fallback road-object list when swlmap.tex is absent, then finish node accounting and build the object grid pool. */ void initWorldGrids(void) {
    resetRoadRecordCount();
    if (((int (*)(void))isSoftWaterMapPresent)() == 0) {
        buildFallbackRoadObjectList();
    }
    finalizeListNodePool();
    initObjectGridPool();
}
#pragma scheduling on
/* Nonzero when the wave-table workspace buffer has been allocated
   (gWaveTableWorkspace holds its base pointer). */
/* Nonzero when the wave-table workspace base pointer (gWaveTableWorkspace) is allocated. */ int isWaveTableWorkspaceReady(void) {
    return *(int *)gWaveTableWorkspace != 0;
}
  #pragma dont_inline reset
  
/* Set the fallback scene's draw-list and light-ambient packed RGB colors. */ void setFallbackSceneColors(void) {
    /* Set the two packed RGB colors in the GX draw state: a muted blue-gray (0x555766) and a cream white (0xFFF5D9). */
    setDrawListColor(0x555766);
    setLightAmbientColor(0xFFF5D9);
}
  
#pragma dont_inline on
#pragma cplusplus on
#pragma push
#pragma processor 750
/* Default start-up of the world grid / water subsystems, used when the 'FRAG'
 * resource is missing (see loadEBResource).  It remembers whether the "swlmap.tex"
 * texture is in the archive (s_softWaterMapPresent, read back by isSoftWaterMapPresent), builds the
 * grid pyramid's per-level offsets and allocates its buffer (allocWaveTableWorkspace),
 * starts the subsystems, then takes the "water_layer" handle from the game
 * config (gWaterLayerMode, -1 when there is none) and the "crystal_mode" flag
 * (sCrystalMode).  Last it lays out lbl_804BE090[1..7]: the running sum of the
 * eight tile footings below, i.e. where each level starts in the tile list.
 * The lbl_80564B40..f32Half globals are the .sdata2 copies of the
 * literals 10, 2, 4, 8, 16, 32, 3, 64, 128, 256, sqrt(2) and 0.5;
 * gridCellSize is 2.0f, the world units per grid cell. */
/* Default start-up of the world-grid/water subsystems when the FRAG resource is missing: record whether swlmap.tex is present, build/allocate the grid pyramid, start each subsystem, read the water_layer and crystal_mode config values, lay out the seven level start offsets, then finish initialization. */ extern "C" void initWorldGridWaterFallback(void) {
    float footing[8];
    float start;
    int i;
    s_softWaterMapPresent = isResourceRegistered(lbl_8034A020); /* "swlmap.tex" present? */
    allocWaveTableWorkspace(0x400); /* grid pyramid over the 1024-unit world */
    fn_802BE7F8();
    fn_802B40F8();
    initTrisDebugAndBlockPool();
    setupSwlMapLightmap();
    fn_802B1E28();
    initUMat();
    loadMatMapLayers();
    loadRoadOpacityTexture();
    fn_802B9B68();
    initTreeSystems();
    loadBoatModels();
    if ((unsigned char)s_softWaterMapPresent == 0)
        initWaterSystem(); /* no swlmap texture: fall back */
    collectUMatSets();
    {
        ETConfigAccess *config = (ETConfigAccess *)getGlobalParameters();
        gWaterLayerMode = config->lookup(lbl_8034A02C, -1); /* "water_layer" */
    }
    {
        ETConfigAccess *config = (ETConfigAccess *)getGlobalParameters();
        sCrystalMode = config->status(lbl_8034A038, 0); /* "crystal_mode" */
    }
    footing[0] = lbl_80564B40 * (lbl_80564B44 * gridCellSize);
    start = footing[0];
    footing[1] = lbl_80564B48 * (lbl_80564B48 * gridCellSize);
    footing[2] = lbl_80564B48 * (lbl_80564B4C * gridCellSize);
    footing[3] = lbl_80564B40 * (lbl_80564B50 * gridCellSize);
    footing[4] = lbl_80564B48 * (lbl_80564B54 * gridCellSize);
    footing[5] = lbl_80564B58 * (lbl_80564B5C * gridCellSize);
    footing[6] = lbl_80564B44 * (lbl_80564B60 * gridCellSize);
    footing[7] = lbl_80564B64 * gridCellSize;
    {
        int tile = 2;
        float *slot = &lbl_804BE090[1];
        float *next = &footing[1];
        for (i = 0; i < 7; i++) {
            float size = *next;
            float diagonal = (lbl_80564B68 * (f32Half * gridCellSize)) * (float)((tile << 1) + tile);
            *slot = start;
            start += (diagonal > size) ? diagonal : size;
            tile *= 2;
            slot++;
            next++;
        }
    }
    initDefaultFanGridCells();
    lbl_8055F97C = 0xFA;
}
#pragma pop
#pragma cplusplus reset

#pragma scheduling invalid_target
/* UI/world shutdown sequence: clear the water_layer config mode, release the sky model, shut down the water system (only when the soft-water map texture is absent), then the boat models, tree subsystem, shadow list, UMat/material registries, entry lists, skagbag tables, material-map layers, fan grid cells and the wave-table workspace, and finally drop the active material set. */ void runUIFallbackCleanup(void) {
    gWaterLayerMode = (void *)-1;
    releaseSkyModelHandle();
    if (((int (*)(void))isSoftWaterMapPresent)() == 0)
        shutdownWaterSystem();
    destroyBoatModels();
    shutdownTreeSystem();
    fn_802B9D08();
    resetTreeShadowListCommitFlag();
    shutdownUMat();
    releaseRoadOpacityTexture();
    destroyMaterialRegistry();
    releaseSwlMapTextureSlots();
    clearEntryList();
    freeSkagbagTables();
    releaseMatMapLayerTextures();
    freeAllFanGridCells();
    ((void (*)(void))releaseWaveTableWorkspace)();
    gActiveMaterialSet = 0;
}
#pragma scheduling invalid_target
void initEnvironmentSystems(void) {
    /* Startup: reload the sun/sky direction, build the fan-info visibility masks
       (logging the task name if they take >500ms), then build the world grids. */
    volatile int startTime;
    char *volatile taskName;
    int elapsedMs;

    reloadSunDirection();
    startTime = KERNEL_GetTimeMs(taskName = s_fanInfoTaskName);
    initFanInfoVisibilityMasks();
    elapsedMs = KERNEL_GetTimeMs() - startTime;
    if (elapsedMs > 0x1F4)
        Abend_Log(s_tookMsFormat, taskName, elapsedMs);
    initWorldGrids();
}
#pragma scheduling on
extern void initTreeVolumesAndClasses(void);
extern void getMaterialSetAt(int);
extern void setActiveMaterialSet();
extern void fn_802BB674(int, int);
extern void updateSunDirectionOrDefault(int);
extern int lbl_8055F974;
extern int lbl_8055F978;
/* Tail-call wrapper for initTreeVolumesAndClasses: runs the EB ("Simple Model") resource
 * fallback used by ensureEBSceneContextLoaded when the resource context was never loaded,
 * loading the "TLST" data and building the per-entry state. */
void loadEBResourceFallback(void) { initTreeVolumesAndClasses(); }

#pragma dont_inline applyActiveMaterialSet
/* Apply the active unified material set (struct UMatSet, 0x30 bytes): with no set
 * active yet, make set 0 the active one; then cache its texture list (+4) and the
 * id of its name (+8) for the draw passes, (re)load its four ground/road1..3
 * textures into their render slots and select the model built from them (+0x2C,
 * -1 meaning none). */
void applyActiveMaterialSet(void) {
#define activeMatSet      gActiveMaterialSet  /* struct UMatSet * currently applied */
#define matTexList        lbl_8055F974        /* activeMatSet +0x04: its texture list */
#define matNameId         lbl_8055F978        /* activeMatSet +0x08: id of its name */
#define bindRenderTexture fn_802BB674         /* cache a texture path in render slot N */
#define selectModel       updateSunDirectionOrDefault         /* -1 resolves to the default model id */
    int texByteOffset;
    int texSlot;
    if (activeMatSet == 0) {
        /* setActiveMaterialSet() consumes the set getMaterialSetAt() returns in r3. */
        getMaterialSetAt(0);
        setActiveMaterialSet();
    }
    texSlot = 0;
    texByteOffset = 0;
    matTexList = *(int *)(activeMatSet + 4);
    matNameId = *(int *)(activeMatSet + 8);
    while (texSlot < 4) {
        bindRenderTexture(*(int *)((char *)activeMatSet + texByteOffset + 0xC), texSlot);
        texSlot++;
        texByteOffset += 8;
    }
    selectModel(*(int *)(activeMatSet + 0x2C));
#undef selectModel
#undef bindRenderTexture
#undef matNameId
#undef matTexList
#undef activeMatSet
}

extern char lbl_804BD8E8[];
extern float lbl_8055F98C;
extern u16 lbl_80564AF8;
extern u16 lbl_80564AFA;
extern u16 lbl_80564AFC;
extern u16 lbl_80564AFE;
extern u16 lbl_80564B00;
extern u16 lbl_80564B02;
extern u16 lbl_80564B04;
extern u16 lbl_80564B06;
extern u16 lbl_80564B08;
extern u16 lbl_80564B0A;
extern u16 lbl_80564B0C;
extern u16 lbl_80564B0E;
extern u16 lbl_80564B10;
extern u16 lbl_80564B12;
extern u16 lbl_80564B14;
extern u16 lbl_80564B16;
extern u16 lbl_80564B18;
extern u16 lbl_80564B1A;
extern u16 lbl_80564B1C;
extern u16 lbl_80564B1E;
extern u16 lbl_80564B20;
extern u16 lbl_80564B22;
extern u16 lbl_80564B24;
extern u16 lbl_80564B26;
extern u16 lbl_80564B28;
extern u16 lbl_80564B2A;
extern u16 lbl_80564B2C;
extern u16 lbl_80564B2E;
extern u16 lbl_80564B30;
extern u16 lbl_80564B32;
extern u16 lbl_80564B34;
extern u16 lbl_80564B36;
extern float lbl_80564B44;
extern float lbl_80564B68;
extern float lbl_80564B78;
extern float lbl_80564B7C;
extern float lbl_80564B80;
extern float lbl_80564B88;
extern float lbl_80564B8C;
extern float lbl_80564B90;
extern float lbl_80564B94;
extern float lbl_80564B98;
extern float lbl_80564B9C;
extern float lbl_80564BA0;
#pragma scheduling on
#pragma dont_inline on
void fn_802AEB3C(volatile u8 *arg0) {
    s16 sp148;
    u8 *sp144;
    u8 *sp140;
    s32 sp120;
    s32 sp114;
    s32 sp108;
    s32 spFC;
    s32 spF0;
    u16 *spEC;
    u16 *spE8;
    u16 *spE4;
    u16 *spE0;
    f32 spDC;
    s16 spDA;
    s16 spD8;
    s16 spD6;
    s16 spD4;
    f32 spD0;
    f32 spCC;
    f32 spC8;
    f32 spC4;
    f32 spC0;
    f32 spBC;
    s32 spB0;
    s32 spA4;
    s32 sp98;
    s32 sp8C;
    s32 sp80;
    s32 sp74;
    s32 sp68;
    u16 sp66;
    u16 sp64;
    u16 sp62;
    u16 sp60;
    u16 sp5E;
    u16 sp5C;
    u16 sp5A;
    u16 sp58;
    u16 sp56;
    u16 sp54;
    u16 sp52;
    u16 sp50;
    u16 sp4E;
    u16 sp4C;
    u16 sp4A;
    u16 sp48;
    u16 sp46;
    u16 sp44;
    u16 sp42;
    u16 sp40;
    u16 sp3E;
    u16 sp3C;
    u16 sp3A;
    u16 sp38;
    u16 sp36;
    u16 sp34;
    u16 sp32;
    u16 sp30;
    u16 sp2E;
    u16 sp2C;
    u16 sp2A;
    u16 sp28;
    s32 sp20;
    s32 sp1C;
    f32 sp18;
    f32 sp14;
    s32 sp10;
    u16 *sp8;
    s32 *var_r20;
    s32 *var_r21;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f18;
    f32 temp_f18_2;
    f32 temp_f19;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    s32 temp_r4;
    s32 temp_r5;
    f32 var_f0;
    register f32 var_f17;
    f32 var_f17_2;
    register f32 var_f18;
    f32 var_f18_2;
    f32 var_f1;
    s16 temp_r0_2;
    s16 temp_r10_2;
    s16 temp_r14_10;
    s16 temp_r14_3;
    s16 temp_r14_5;
    s16 temp_r14_7;
    s16 temp_r14_8;
    s16 temp_r14_9;
    s16 temp_r21;
    s16 temp_r21_2;
    s16 temp_r21_3;
    s16 temp_r22;
    s16 temp_r22_2;
    s16 temp_r23;
    s16 temp_r24;
    s16 temp_r25;
    s16 temp_r25_2;
    s16 temp_r25_3;
    s16 temp_r27;
    s16 temp_r27_2;
    s16 temp_r30;
    s16 temp_r3_6;
    s16 temp_r3_7;
    s16 temp_r4_10;
    s16 temp_r4_5;
    s16 temp_r4_6;
    s16 temp_r4_7;
    s16 temp_r4_8;
    s16 temp_r4_9;
    s16 temp_r5_4;
    s16 temp_r5_5;
    s16 temp_r5_6;
    s16 temp_r6_4;
    s16 temp_r7_3;
    s16 temp_r7_4;
    s16 temp_r8_2;
    s16 temp_r9_2;
    s16 var_r0_4;
    s16 var_r14;
    s32 temp_r0;
    s32 temp_r10;
    s32 input0;
    s32 input4;
    s32 input8;
    s32 inputC;
    s32 input2C;
    s32 temp_r14_2;
    s32 temp_r14_4;
    s32 temp_r14_6;
    s32 temp_r15;
    s32 temp_r16;
    s32 temp_r31;
    s32 temp_r3_4;
    s32 temp_r3_8;
    s32 temp_r4_14;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r5_2;
    s32 temp_r5_8;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_6;
    s32 temp_r7;
    s32 temp_r8;
    s32 temp_r9;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r15_3;
    s32 var_r25_2;
    s32 var_r27;
    s32 var_r28;
    u16 *temp_r16_2;
    u16 *temp_r17_2;
    u16 *temp_r18;
    u16 *temp_r19;
    u16 *temp_r3_12;
    u16 *temp_r4_13;
    u16 *temp_r5_7;
    u16 *temp_r6_5;
    u16 *temp_r7_5;
    u16 *var_r15;
    u16 *var_r15_2;
    u16 *var_r16;
    u16 *var_r17;
    u16 *var_r18;
    u16 *var_r19;
    u16 *var_r22;
    u16 *var_r23;
    u16 *var_r24;
    u16 *var_r25;
    u16 temp_r4_11;
    u16 temp_r4_12;
    u16 var_r0_5;
    u16 var_r0_6;
    u16 var_r4;
    register u8 *temp_r14;
    u8 *temp_r17;
    register u8 *temp_r26;
    u8 *temp_r3;
    u8 *temp_r3_10;
    u8 *temp_r3_11;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_5;
    u8 *temp_r3_9;
    u8 *temp_r4_4;
    u8 *temp_r5_3;
    u8 *temp_r6_3;
    u8 *temp_r7_2;

    u8 *workspace = (u8 *)lbl_804BD8E8;
    applyActiveMaterialSet();
    initMaterialRenderState(lbl_8055F974);
    resetMaterialQueues(lbl_8055F978);
    temp_r14 = workspace + 0x7C8;
    input0 = *(volatile s32 *)arg0;
    input4 = *(volatile s32 *)((volatile u8 *)arg0 + 4);
    input8 = *(volatile s32 *)((volatile u8 *)arg0 + 8);
    inputC = *(volatile s32 *)((volatile u8 *)arg0 + 0xC);
    input2C = *(volatile s32 *)((volatile u8 *)arg0 + 0x2C);
    temp_r10 = *(volatile s32 *)((volatile u8 *)(arg0) + (0x10));
    temp_r9 = *(volatile s32 *)((volatile u8 *)(arg0) + (0x14));
    temp_r8 = *(volatile s32 *)((volatile u8 *)(arg0) + (0x18));
    temp_r7 = *(volatile s32 *)((volatile u8 *)(arg0) + (0x1C));
    temp_r6 = *(volatile s32 *)((volatile u8 *)(arg0) + (0x20));
    temp_r5 = *(volatile s32 *)((volatile u8 *)(arg0) + (0x24));
    temp_r4 = *(volatile s32 *)((volatile u8 *)(arg0) + (0x28));
    *(volatile s32 *)((u8 *)(workspace) + (0x7C8)) = input0;
    *(volatile s32 *)((u8 *)(temp_r14) + (4)) = input4;
    *(volatile s32 *)((u8 *)(temp_r14) + (8)) = input8;
    *(volatile s32 *)((u8 *)(temp_r14) + (0xC)) = inputC;
    *(volatile s32 *)((u8 *)(temp_r14) + (0x10)) = temp_r10;
    *(volatile s32 *)((u8 *)(temp_r14) + (0x14)) = temp_r9;
    *(volatile s32 *)((u8 *)(temp_r14) + (0x18)) = temp_r8;
    *(volatile s32 *)((u8 *)(temp_r14) + (0x1C)) = temp_r7;
    *(volatile s32 *)((u8 *)(temp_r14) + (0x20)) = temp_r6;
    *(volatile s32 *)((u8 *)(temp_r14) + (0x24)) = temp_r5;
    *(volatile s32 *)((u8 *)(temp_r14) + (0x28)) = temp_r4;
    *(volatile s32 *)((u8 *)(temp_r14) + (0x2C)) = input2C;
    classifyWaveCellOrientation(temp_r14);
    var_f17 = lbl_80564B38;
    temp_f0 = (lbl_80564B78 + *(f32 *)((u8 *)(temp_r14) + (0x28))) - queryGroundHeight(*(f32 *)((u8 *)(temp_r14) + (0x24)), *(f32 *)((u8 *)(temp_r14) + (0x2C)));
    if (var_f17 <= temp_f0) {
        var_f17 = temp_f0;
    }
    lbl_8055F98C = alwaysZeroVirtualGetter() + var_f17;
    temp_f18 = getViewportAspect();
    temp_f1 = getViewAngle();
    temp_f2 = (f32) atan((f32) __ieee754_tan(temp_f1 * f32Half) / temp_f18);
    temp_f18_2 = lbl_80564B44 * temp_f2;
    temp_f3 = (f32) __ieee754_tan(temp_f1 * f32Half);
    temp_r3 = workspace + 0x7C8;
    *(f32 *)((u8 *)(temp_r3) + (0x30)) = temp_f3;
    temp_r3_2 = workspace + 0x7C8;
    temp_f2_2 = lbl_80564B80 / (f32) sin(lbl_80564B7C - (temp_f1 * f32Half));
    *(f32 *)((u8 *)(temp_r3_2) + (0x34)) = temp_f2_2;
    temp_f3_2 = (f32) __ieee754_tan(temp_f18_2 * f32Half);
    temp_r3_3 = workspace + 0x7C8;
    *(f32 *)((u8 *)(temp_r3_3) + (0x38)) = temp_f3_2;
    temp_f1_2 = (f32) sin(lbl_80564B7C - (temp_f18_2 * f32Half));
    temp_r7_2 = workspace + 0x7C8;
    *(f32 *)((u8 *)(temp_r7_2) + (0x3C)) = (f32) (lbl_80564B80 / temp_f1_2);
    DrawList_getViewParams(&sp1C, workspace + 0x7C8 + 0x40, workspace + 0x7C8 + 0x44, &sp1C, temp_r7_2, temp_f1_2);
    sp18 = playAreaHalfExtent;
    temp_r6_2 = (*(u32 *)&(sp18) >> 0x17U) & 0x7F;
    temp_r14_2 = *(s32 *)gWaveTableWorkspace + (*(s32 *)(workspace + 0x708 + ((temp_r6_2 + 1) * 4)) * 2);
    memset((u8 *)temp_r14_2, -1, 0x2008);
    temp_f22 = lbl_80564B80;
    temp_r3_4 = *(s32 *)((u8 *)(workspace) + (0)) * 0x1C;
    temp_f27 = lbl_80564B38;
    temp_f31 = gridCellSize;
    *(s32 *)((u8 *)(workspace) + (0)) = (s32) (*(s32 *)((u8 *)(workspace) + (0)) + 1);
    temp_r6_3 = workspace + temp_r3_4;
    *(s16 *)((u8 *)(temp_r6_3) + (4)) = 0;
    temp_f24 = lbl_80564B8C;
    *(s16 *)((u8 *)(temp_r6_3) + (6)) = 0;
    temp_f25 = lbl_80564B90;
    *(s16 *)((u8 *)(temp_r6_3) + (8)) = 0x400;
    temp_f19 = lbl_80564B94;
    *(s16 *)((u8 *)(temp_r6_3) + (0xA)) = 0;
    temp_f20 = lbl_80564B98;
    *(f32 *)((u8 *)(temp_r6_3) + (0xC)) = temp_f22;
    temp_f28 = f32Half;
    *(s32 *)((u8 *)(temp_r6_3) + (0x10)) = temp_r14_2;
    temp_f29 = lbl_80564B68;
    *(s32 *)((u8 *)(temp_r6_3) + (0x14)) = (s32) (temp_r14_2 + 0x802);
    *(s32 *)((u8 *)(temp_r6_3) + (0x18)) = (s32) (temp_r14_2 + 0x1806);
    sp140 = NULL;
    *(s32 *)((u8 *)(temp_r6_3) + (0x1C)) = (s32) (temp_r14_2 + 0x1004);
    do {
        temp_r0 = *(s32 *)((u8 *)(workspace) + (0)) - 1;
        *(s32 *)((u8 *)(workspace) + (0)) = temp_r0;
        temp_r3_5 = workspace + (temp_r0 * 0x1C);
        temp_r26 = temp_r3_5 + 4;
        temp_r3_6 = *(s16 *)((u8 *)(temp_r3_5) + (8));
        if (temp_r3_6 >= 0) {
            temp_r5_2 = (s32) (((u32) temp_r3_6 >> 0x1FU) + temp_r3_6) >> 1;
            if ((temp_r5_2 >= 4) && (temp_r5_2 <= 0x40)) {
                sp140 = findGridCell(*(s16 *)((u8 *)temp_r3_5 + 4), *(s16 *)((u8 *)temp_r26 + 2));
            }
            temp_r3_7 = *(s16 *)((u8 *)(temp_r26) + (4));
            var_f17_2 = lbl_80564B38;
            temp_r4_2 = ((u32) temp_r3_7 >> 0x1FU) + temp_r3_7;
            temp_r3_8 = temp_r4_2 >> 1;
            if (temp_r3_8 > 0x40) {
                temp_f1_3 = (f32) *(s16 *)((u8 *)(temp_r3_5) + (4)) * temp_f31;
                temp_f2_3 = (f32) *(s16 *)((u8 *)(temp_r26) + (2)) * temp_f31;
                spC8 = temp_f1_3;
                spD0 = temp_f2_3;
                spCC = getGroundHeightAndNormal(0, temp_f1_3, temp_f2_3);
                var_f18 = lbl_80564B88;
            } else {
                temp_r4_3 = temp_r4_2 >> 1;
                spC8 = (f32) *(s16 *)((u8 *)(temp_r3_5) + (4)) * temp_f31;
                spD0 = (f32) *(s16 *)((u8 *)(temp_r26) + (2)) * temp_f31;
                spCC = temp_f24 + (f32) (((u32) *(u32 *)((u8 *)(sp140) + (8)) >> 0xEU) & 0x1FF);
                var_f18 = (f32) ((((u32) *(u32 *)((u8 *)(sp140) + (8)) >> 0xAU) & 0xF) + 1) * temp_f25;
                if (temp_r4_3 < 4) {
                    var_f18 *= (f32) (4 / temp_r4_3);
                }
            }
            temp_r4_4 = workspace + 0x7C8;
            temp_r5_3 = workspace + 0x7C8;
            temp_f4 = spC8 - *(f32 *)((u8 *)(temp_r4_4) + (0x24));
            temp_f2_4 = spCC - *(f32 *)((u8 *)(temp_r5_3) + (0x28));
            spBC = temp_f4;
            spC0 = temp_f2_4;
            spC4 = spD0 - *(f32 *)((u8 *)(temp_r5_3) + (0x2C));
            temp_f1_4 = PSVECDotProduct(&spBC, temp_r4_4 + 0x18, temp_r5_3, spD0, temp_f2_4, spCC, temp_f4);
            temp_f3_3 = temp_f31 * (f32) temp_r3_8 * var_f18;
            temp_r3_9 = workspace + 0x7C8;
            if (((temp_f1_4 + temp_f3_3) < *(f32 *)((u8 *)(temp_r3_9) + (0x40))) || ((temp_f1_4 - temp_f3_3) > *(f32 *)((u8 *)(temp_r3_9) + (0x44)))) {
                var_r0 = 0;
            } else {
                temp_f2_5 = (f32) fabs(PSVECDotProduct(&spBC, temp_r3_9));
                temp_f3 = temp_f1_4 * *(f32 *)((u8 *)((workspace + 0x7C8)) + (0x30));
                if (temp_f27 > temp_f3) temp_f3 = temp_f27;
                temp_f0 = temp_f3 + ((temp_f20 + temp_f21 * var_f18) * *(f32 *)((u8 *)((workspace + 0x7C8)) + (0x34)));
                var_r0 = (temp_f2_5 <= temp_f0);
                if (var_r0 != 0) {
                    temp_f2_6 = (f32) fabs(PSVECDotProduct(&spBC, workspace + 0x7C8 + 0xC));
                    temp_f3 = temp_f1_4 * *(f32 *)((u8 *)((workspace + 0x7C8)) + (0x38));
                    if (temp_f27 > temp_f3) temp_f3 = temp_f27;
                    temp_f0 = temp_f3 + ((temp_f19 + temp_f21 * var_f18) * *(f32 *)((u8 *)((workspace + 0x7C8)) + (0x3C)));
                    var_r0 = (temp_f2_6 <= temp_f0);
                    if (var_r0 != 0) {
                        var_f17_2 = xzDistance(&spC8, workspace + 0x7C8 + 0x24);
                        var_r0 = 1;
                    } else {
                        goto block_22;
                    }
                } else {
block_22:
                    var_r0 = 0;
                }
            }
            if (var_r0 != 0) {
                temp_r4_5 = *(s16 *)((u8 *)(temp_r26) + (4));
                var_f18_2 = lbl_80564B9C;
                if (temp_r4_5 > 0x80) {
                    var_f18_2 = lbl_80564B80;
                    var_r0_2 = 0;
                } else {
                    var_f1 = lbl_8055F98C + (var_f17_2 - (temp_f29 * ((f32) temp_r4_5 * temp_f31 * temp_f28)));
                    if (temp_f27 > var_f1) {
                        var_f1 = temp_f27;
                    }
                    if (temp_r4_5 >= 2) {
                        sp14 = (f32) temp_r4_5;
                        var_r0_3 = ((*(u32 *)&(sp14) >> 0x17U) & 0x7F) + 1;
                    } else {
                        var_r0_3 = 0;
                    }
                    temp_r3_10 = workspace + 0x7A8 + (var_r0_3 * 4);
                    temp_f0_2 = *(f32 *)((u8 *)(temp_r3_10) + (-4));
                    var_r0_3 = (var_f1 >= temp_f0_2);
                    if (var_r0_3 == 0) {
                        var_f0 = (var_f1 - temp_f0_2) / (*(f32 *)((u8 *)(temp_r3_10) + (-8)) - temp_f0_2);
                        if (temp_f22 < var_f0) {
                            var_f0 = temp_f22;
                            if (var_f0 > temp_f27) {
                            } else {
                                var_f0 = temp_f27;
                            }
                            var_f18_2 = temp_f27 + (var_f0 * temp_f22);
                        }
                    }
                }
                if (var_r0_2 != 0) {
                    if (reservePoolRecord(lbl_8055F974, &sp20, sp140, getTerrainGridCellCount(temp_r26)) != 0) {
                        sp28 = lbl_80564AF8;
                        sp2A = lbl_80564AFA;
                        sp2C = lbl_80564AFC;
                        sp2E = lbl_80564AFE;
                        sp30 = lbl_80564B00;
                        sp32 = lbl_80564B02;
                        sp34 = lbl_80564B04;
                        sp36 = lbl_80564B06;
                        sp38 = lbl_80564B08;
                        sp3A = lbl_80564B0A;
                        sp3C = lbl_80564B0C;
                        sp3E = lbl_80564B0E;
                        sp40 = lbl_80564B10;
                        sp42 = lbl_80564B12;
                        sp44 = lbl_80564B14;
                        sp46 = lbl_80564B16;
                        sp48 = lbl_80564B18;
                        sp4A = lbl_80564B1A;
                        sp4C = lbl_80564B1C;
                        sp4E = lbl_80564B1E;
                        sp50 = lbl_80564B20;
                        sp52 = lbl_80564B22;
                        sp54 = lbl_80564B24;
                        sp56 = lbl_80564B26;
                        temp_r30 = getTerrainGridCellCount(temp_r26);
                        if (getTerrainGridCellCount(temp_r26) >= 4) {
                            stampGridCellNodeWeights(sp140, getTerrainGridCellCount(temp_r26), *(f32 *)((u8 *)(temp_r26) + (8)));
                        }
                        sp10 = 0;
                        var_r27 = 0;
                        if (mapPieceItemFlag(sp140) == 0) {
                            temp_r4_6 = *(s16 *)((u8 *)(temp_r3_5) + (4)) - temp_r30;
                            temp_r14_3 = *(s16 *)((u8 *)(temp_r26) + (2)) - temp_r30;
                            var_r27 = getSkagbagCellItem(&sp10, temp_r4_6, temp_r14_3, (s16) (temp_r30 * 2), mapPieceLayerIndex(sp140));
                        }
                        temp_f21 = remapRange(lbl_80564B38, lbl_80564BA0, lbl_80564B38, lbl_80564B80, *(f32 *)((u8 *)(temp_r26) + (8)));
                        fn_802B0114();
                        fn_802B0114();
                        fn_802B0114();
                        fn_802B0114();
                        fn_802B0114();
                        temp_r14_4 = (s32) &sp120 & ((s32) (-var_r27 | var_r27) >> 0x1F);
                        noopVec3ElementInit(&sp68);
                        getTerrainGridCellPosition(&sp68, 0, (int)*(s16 *)((u8 *)(temp_r3_5) + 4), (int)*(s16 *)((u8 *)(temp_r26) + 2));
                        if (temp_r14_4 != 0) {
                            vec3Copy(temp_r14_4, &sp68);
                        }
                        if (temp_f22 != temp_f21) {
                            noopVec3ElementInit(&sp74);
                            temp_r4_7 = *(s16 *)((u8 *)(temp_r26) + (6));
                            if (temp_r4_7 < 2) {
                                var_r0_4 = 0;
                            } else {
                                var_r0_4 = *(s16 *)((u8 *)(temp_r26) + (4));
                            }
                            if ((u16) *(u16 *)((u8 *)(*(s32 *)((u8 *)(temp_r26 + (temp_r4_7 * 4)) + 0xC)) + ((var_r0_4 * 2) & 0x1FFFE)) > -3U) {
                                sp58 = lbl_80564B28;
                                sp5A = lbl_80564B2A;
                                sp5C = lbl_80564B2C;
                                sp5E = lbl_80564B2E;
                                sp60 = lbl_80564B30;
                                sp62 = lbl_80564B32;
                                sp64 = lbl_80564B34;
                                sp66 = lbl_80564B36;
                                temp_r4_8 = *(s16 *)((u8 *)(temp_r26) + (6));
                                temp_r4_9 = (s16) (&sp58)[temp_r4_8];
                                temp_r14_5 = *(s16 *)((u8 *)(temp_r3_5) + (4)) + (temp_r4_9 * getTerrainGridCellCount(temp_r26));
                                temp_r6_4 = *(s16 *)((u8 *)(temp_r26) + (6));
                                getTerrainGridCellPosition(&sp74, 0, temp_r14_5, (s16) (*(s16 *)((u8 *)(temp_r26) + (2)) + ((s16) (&sp60)[temp_r6_4] * getTerrainGridCellCount(temp_r26))));
                            } else {
                                copyPointFromBuffer(lbl_8055F974, &sp74);
                            }
                            lerpVector3(&sp80, &sp74, &sp68, temp_f21);
                            var_r0_5 = appendPointToGlobalState((int)&sp80);
                        } else {
                            var_r0_5 = appendPointToGlobalState((int)&sp68);
                        }
                        resetPointListAndAppend(&sp20, var_r0_5);
                        var_r21 = &spF0;
                        sp144 = temp_r26;
                        var_r20 = var_r21;
                        var_r4 = **(u16 **)((u8 *)(temp_r26) + (0x18));
                        var_r23 = &sp30;
                        var_r22 = &sp28;
                        var_r19 = &sp38;
                        var_r18 = &sp40;
                        var_r17 = &sp50;
                        var_r16 = &sp48;
                        var_r28 = 0;
                        do {
                            var_r15 = *(u16 **)((u8 *)(sp144) + (0xC));
                            if (var_r28 < 2) {
                                var_r25 = var_r15;
                            } else {
                                var_r25 = var_r15 + (*(s16 *)((u8 *)(temp_r26) + (4)) * 2);
                            }
                            if (var_r28 >= 2) {
                                var_r24 = var_r15;
                            } else {
                                var_r24 = var_r15 + (*(s16 *)((u8 *)(temp_r26) + (4)) * 2);
                            }
                            temp_r5_4 = *(s16 *)((u8 *)(temp_r26) + (4));
                            temp_r31 = (((u32) temp_r5_4 >> 0x1FU) + temp_r5_4) & 0xFFFFFFFE;
                            if ((u16) *var_r25 == -1U) {
                                if (var_r4 < -3U) {
                                    *var_r25 = var_r4;
                                } else {
                                    temp_r5_5 = *(s16 *)((u8 *)(temp_r3_5) + (4));
                                    *var_r25 = addTerrainGridPoint((s16) (temp_r5_5 + (temp_r30 * (s16) *var_r22)), (s16) (*(s16 *)((u8 *)(temp_r26) + (2)) + (temp_r30 * (s16) *var_r23)), temp_r5_5);
                                }
                            }
                            if (var_r27 != 0) {
                                if ((u16) *var_r25 == -2U) {
                                    var_r27 = 0;
                                } else {
                                    copyPointFromBuffer(lbl_8055F974, var_r21);
                                    temp_r7_3 = *(s16 *)((u8 *)(temp_r3_5) + (4));
                                    temp_f1_5 = temp_f31 * (f32) (temp_r7_3 + (temp_r30 * (s16) *var_r22));
                                    *(f32 *)((u8 *)(var_r21) + (0)) = temp_f1_5;
                                    *(f32 *)((u8 *)(var_r21) + (8)) = (f32) (temp_f31 * (f32) (*(s16 *)((u8 *)(temp_r26) + (2)) + (temp_r30 * (s16) *var_r23)));
                                    vec3_sub(var_r21, var_r20, &sp120, temp_r30, temp_r7_3, temp_f1_5);
                                }
                            }
                            if ((u16) *(var_r15 + temp_r31) == -1U) {
                                temp_r0_2 = *(s16 *)((u8 *)(temp_r26) + (2)) + (temp_r30 * (s16) *var_r18);
                                temp_r4_10 = *(s16 *)((u8 *)(temp_r3_5) + (4)) + (temp_r30 * (s16) *var_r19);
                                sp148 = temp_r0_2;
                                if (temp_f22 == temp_f21) {
                                    *(var_r15 + temp_r31) = addTerrainGridPoint(temp_r4_10, temp_r0_2);
                                } else {
                                    noopVec3ElementInit(&sp8C);
                                    if ((u16) *var_r25 > -3U) {
                                        copyPointFromBuffer(lbl_8055F974, &sp8C);
                                    } else {
                                        temp_r7_4 = *(s16 *)((u8 *)(temp_r3_5) + (4));
                                        getTerrainGridCellPosition(&sp8C, 0, (s16) (temp_r7_4 + (temp_r30 * (s16) *var_r22)), (s16) (*(s16 *)((u8 *)(temp_r26) + (2)) + (temp_r30 * (s16) *var_r23)));
                                    }
                                    noopVec3ElementInit(&sp98);
                                    getTerrainGridCellPosition(&sp98, 0, temp_r4_10, sp148);
                                    lerpVector3(&spA4, &sp8C, &sp98, temp_f21);
                                    *(var_r15 + temp_r31) = appendPointToGlobalState((int)&spA4);
                                }
                            }
                            if ((u16) *var_r24 == -1U) {
                                var_r0_6 = 0;
                                switch (var_r28) {  /* switch 1; irregular */
                                case 0:             /* switch 1 */
                                    var_r0_6 = **(u16 **)((u8 *)(temp_r26) + (0x10));
                                    break;
                                case 1:             /* switch 1 */
                                    var_r0_6 = *(*(u16 **)((u8 *)(temp_r26) + (0x14)) + (*(s16 *)((u8 *)(temp_r26) + (4)) * 2));
                                    break;
                                case 2:             /* switch 1 */
                                    var_r0_6 = *(*(u16 **)((u8 *)(temp_r26) + (0x18)) + (*(s16 *)((u8 *)(temp_r26) + (4)) * 2));
                                    break;
                                case 3:             /* switch 1 */
                                    var_r0_6 = **(u16 **)((u8 *)(temp_r26) + (0xC));
                                    break;
                                }
                                if (var_r0_6 < -3U) {
                                    *var_r24 = var_r0_6;
                                } else {
                                    temp_r5_6 = *(s16 *)((u8 *)(temp_r3_5) + (4));
                                    *var_r24 = addTerrainGridPoint((s16) (temp_r5_6 + (temp_r30 * (s16) *var_r16)), (s16) (*(s16 *)((u8 *)(temp_r26) + (2)) + (temp_r30 * (s16) *var_r17)), temp_r5_6);
                                }
                            }
                            if (var_r28 < 2) {
                                var_r25_2 = 0;
loop_99:
                                if (var_r25_2 < (s16) *(s16 *)((u8 *)(temp_r26) + (4))) {
                                    temp_r4_11 = *var_r15;
                                    if (temp_r4_11 == -1U) {
                                        *var_r15 = 0xFFFE;
                                    } else if (temp_r4_11 != -2U) {
                                        appendShortToList(&sp20, (short)temp_r4_11);
                                    }
                                    var_r15 += 2;
                                    var_r25_2 += 1;
                                    goto loop_99;
                                }
                            } else {
                                var_r14 = *(s16 *)((u8 *)(temp_r26) + (4));
                                var_r15_2 = var_r15 + (var_r14 * 2);
loop_107:
                                if (var_r14 > 0) {
                                    temp_r4_12 = *var_r15_2;
                                    if (temp_r4_12 == -1U) {
                                        *var_r15_2 = 0xFFFE;
                                    } else if (temp_r4_12 != -2U) {
                                        appendShortToList(&sp20, (short)temp_r4_12);
                                    }
                                    var_r15_2 -= 2;
                                    var_r14 -= 1;
                                    goto loop_107;
                                }
                            }
                            var_r28 += 1;
                            var_r4 = *var_r24;
                            sp144 += 4;
                            var_r23 += 2;
                            var_r22 += 2;
                            var_r21 += 0xC;
                            var_r20 += 0xC;
                            var_r19 += 2;
                            var_r18 += 2;
                            var_r17 += 2;
                            var_r16 += 2;
                        } while (var_r28 < 4);
                        appendShortToList(&sp20, 0);
                        finalizeShortListLastIndex(&sp20);
                        finalizePoolRecord(lbl_8055F974, sp140, &sp20, getTerrainGridCellCount(temp_r26), temp_f21);
                        if ((var_r27 != 0) && ((getTerrainGridCellCount(temp_r26) < 8) || ((getTerrainGridCellCount(temp_r26) == 8) && (*(f32 *)((u8 *)(temp_r26) + (8)) > temp_f28)))) {
                            temp_r16 = mapPieceLayerIndex(sp140) * 4;
                            var_r15_3 = 0;
loop_119:
                            if (var_r15_3 < getTableEntryCount((void *)var_r27)) {
                                temp_r3_11 = (u8 *)getSkagbagRecordAddress((int *)var_r27, var_r15_3);
                                temp_r17 = temp_r16 + temp_r3_11;
                                if ((s32) *(s32 *)((u8 *)(temp_r17) + (0xC)) != 0) {
                                    noopVec3ElementInit(&spB0);
                                    scaleAddVec3(&spB0, &sp120, &spF0 + (*(u16 *)((u8 *)(temp_r3_11) + (0xA)) * 0xC), *(f32 *)((u8 *)(temp_r3_11) + (0)));
                                    scaleAddVec3(&spB0, &spB0, &spF0 + (((*(u16 *)((u8 *)(temp_r3_11) + (0xA)) + 1) & 3) * 0xC), *(f32 *)((u8 *)(temp_r3_11) + (4)));
                                    if (var_r15_3 < sp10) {
                                        queueParticleRecord(*(s32 *)((u8 *)(temp_r17) + (0xC)), &spB0, *(u16 *)((u8 *)(temp_r3_11) + (8)), lbl_80564B80);
                                    } else {
                                        queueParticleRecord(*(s32 *)((u8 *)(temp_r17) + (0xC)), &spB0, *(u16 *)((u8 *)(temp_r3_11) + (8)), temp_f21);
                                    }
                                }
                                var_r15_3 += 1;
                                goto loop_119;
                            }
                        }
                    }
                } else {
                    if ((s32) ((s32) (((u32) temp_r4_5 >> 0x1FU) + temp_r4_5) >> 1) == 4) {
                        stampGridCellNodeWeights(sp140, *(s16 *)&(*(f32 *)((u8 *)(temp_r26) + (8))));
                    }
                    temp_r9_2 = *(s16 *)((u8 *)(temp_r26) + (4));
                    temp_r10_2 = *(s16 *)((u8 *)(temp_r26) + (2));
                    temp_r8_2 = *(s16 *)((u8 *)(temp_r26) + (6));
                    temp_r15 = (s32) (((u32) temp_r9_2 >> 0x1FU) + temp_r9_2) >> 1;
                    temp_r7_5 = *(u16 **)((u8 *)(temp_r26) + (0xC));
                    temp_r6_5 = *(u16 **)((u8 *)(temp_r26) + (0x10));
                    temp_r5_7 = *(u16 **)((u8 *)(temp_r26) + (0x14));
                    temp_r4_13 = *(u16 **)((u8 *)(temp_r26) + (0x18));
                    temp_r14_6 = (s32) (((u32) temp_r15 >> 0x1FU) + temp_r15) >> 1;
                    spD4 = *(s16 *)((u8 *)(temp_r3_5) + (4));
                    spD6 = temp_r10_2;
                    spD8 = temp_r9_2;
                    spDA = temp_r8_2;
                    spDC = *(f32 *)((u8 *)(temp_r26) + (8));
                    spE0 = temp_r7_5;
                    spE4 = temp_r6_5;
                    spE8 = temp_r5_7;
                    spEC = temp_r4_13;
                    temp_r3_12 = (u16 *)allocWaveTableSlot(temp_r15);
                    temp_r4_14 = temp_r15 + 1;
                    temp_r5_8 = temp_r4_14 * 4;
                    temp_r6_6 = temp_r4_14 * 2;
                    temp_r19 = temp_r3_12 + ((temp_r5_8 - temp_r4_14) * 2);
                    temp_r16_2 = temp_r3_12;
                    temp_r17_2 = temp_r3_12 + temp_r6_6;
                    temp_r18 = temp_r3_12 + temp_r5_8;
                    reserveWaveCornerSlot((int *)&sp10, (s16) -temp_r15);
                    switch ((s32) gWaveCellCornerOrder) {   /* switch 2; irregular */
                    case 3:                         /* switch 2 */
                        temp_r25 = spD4 - temp_r14_6;
                        temp_r23 = spD6 - temp_r14_6;
                        sp8 = &spE8[temp_r15];
                        appendWaveCornerRecord((int *)&sp10, temp_r25, temp_r23, temp_r15, 2, (int)(temp_r19), (int)(&spE4[temp_r15]), (int)(temp_r17_2), var_f18_2, (int)sp8);
                        temp_r27 = spD4 + temp_r14_6;
                        sp8 = spE8;
                        appendWaveCornerRecord((int *)&sp10, temp_r27, temp_r23, temp_r15, 3, (int)(temp_r18), (int)(temp_r17_2), (int)(&spEC[temp_r15]), var_f18_2, (int)sp8);
                        temp_r14_7 = spD6 + temp_r14_6;
                        sp8 = temp_r19;
                        appendWaveCornerRecord((int *)&sp10, temp_r25, temp_r14_7, temp_r15, 1, (int)(&spE0[temp_r15]), (int)(spE4), (int)(temp_r16_2), var_f18_2, (int)sp8);
                        sp8 = temp_r18;
                        appendWaveCornerRecord((int *)&sp10, temp_r27, temp_r14_7, temp_r15, 0, (int)(spE0), (int)(temp_r16_2), (int)(spEC), var_f18_2, (int)sp8);
                        break;
                    case 2:                         /* switch 2 */
                        temp_r25_2 = spD6 - temp_r14_6;
                        sp8 = spE8;
                        temp_r22 = spD4 + temp_r14_6;
                        appendWaveCornerRecord((int *)&sp10, temp_r22, temp_r25_2, temp_r15, 3, (int)(temp_r18), (int)(temp_r17_2), (int)(&spEC[temp_r15]), var_f18_2, (int)sp8);
                        temp_r21 = spD6 + temp_r14_6;
                        sp8 = temp_r18;
                        appendWaveCornerRecord((int *)&sp10, temp_r22, temp_r21, temp_r15, 0, (int)(spE0), (int)(temp_r16_2), (int)(spEC), var_f18_2, (int)sp8);
                        temp_r14_8 = spD4 - temp_r14_6;
                        sp8 = &spE8[temp_r15];
                        appendWaveCornerRecord((int *)&sp10, temp_r14_8, temp_r25_2, temp_r15, 2, (int)(temp_r19), (int)(&spE4[temp_r15]), (int)(temp_r17_2), var_f18_2, (int)sp8);
                        sp8 = temp_r19;
                        appendWaveCornerRecord((int *)&sp10, temp_r14_8, temp_r21, temp_r15, 1, (int)(&spE0[temp_r15]), (int)(spE4), (int)(temp_r16_2), var_f18_2, (int)sp8);
                        break;
                    case 1:                         /* switch 2 */
                        temp_r24 = spD6 + temp_r14_6;
                        sp8 = temp_r19;
                        temp_r27_2 = spD4 - temp_r14_6;
                        appendWaveCornerRecord((int *)&sp10, temp_r27_2, temp_r24, temp_r15, 1, (int)(&spE0[temp_r15]), (int)(spE4), (int)(temp_r16_2), var_f18_2, (int)sp8);
                        temp_r21_2 = spD4 + temp_r14_6;
                        sp8 = temp_r18;
                        appendWaveCornerRecord((int *)&sp10, temp_r21_2, temp_r24, temp_r15, 0, (int)(spE0), (int)(temp_r16_2), (int)(spEC), var_f18_2, (int)sp8);
                        temp_r14_9 = spD6 - temp_r14_6;
                        sp8 = &spE8[temp_r15];
                        appendWaveCornerRecord((int *)&sp10, temp_r27_2, temp_r14_9, temp_r15, 2, (int)(temp_r19), (int)(&spE4[temp_r15]), (int)(temp_r17_2), var_f18_2, (int)sp8);
                        sp8 = spE8;
                        appendWaveCornerRecord((int *)&sp10, temp_r21_2, temp_r14_9, temp_r15, 3, (int)(temp_r18), (int)(temp_r17_2), (int)(&spEC[temp_r15]), var_f18_2, (int)sp8);
                        break;
                    case 0:                         /* switch 2 */
                        temp_r25_3 = spD6 + temp_r14_6;
                        sp8 = temp_r18;
                        temp_r22_2 = spD4 + temp_r14_6;
                        appendWaveCornerRecord((int *)&sp10, temp_r22_2, temp_r25_3, temp_r15, 0, (int)(spE0), (int)(temp_r16_2), (int)(spEC), var_f18_2, (int)sp8);
                        temp_r21_3 = spD6 - temp_r14_6;
                        sp8 = spE8;
                        appendWaveCornerRecord((int *)&sp10, temp_r22_2, temp_r21_3, temp_r15, 3, (int)(temp_r18), (int)(temp_r17_2), (int)(&spEC[temp_r15]), var_f18_2, (int)sp8);
                        temp_r14_10 = spD4 - temp_r14_6;
                        sp8 = temp_r19;
                        appendWaveCornerRecord((int *)&sp10, temp_r14_10, temp_r25_3, temp_r15, 1, (int)(&spE0[temp_r15]), (int)(spE4), (int)(temp_r16_2), var_f18_2, (int)sp8);
                        sp8 = &spE8[temp_r15];
                        appendWaveCornerRecord((int *)&sp10, temp_r14_10, temp_r21_3, temp_r15, 2, (int)(temp_r19), (int)(&spE4[temp_r15]), (int)(temp_r17_2), var_f18_2, (int)sp8);
                        break;
                    }
                }
            }
        }
    } while (*(s32 *)((u8 *)(workspace) + (0)) != 0);
}
#pragma scheduling on
#pragma dont_inline reset
/* Append one 0x1C-byte corner record to the count-prefixed wave-corner array:
 * *list holds the append index (and the array's first 4 bytes), records begin at
 * list+0 and each is +4 x, +6 y, +8 size, +10 corner id, +12 value (float),
 * +16/+20/+24/+28 four per-corner attribute pointers. */
void appendWaveCornerRecord(int *list, short x, short y, short size, short corner, int attrA, int attrB, int attrD, float value, int attrC) {
    int index = *list;
    char *entry;
    *list = index + 1;
    entry = (char *)list + index * 0x1C;
    *(short *)(entry + 4) = x;
    *(short *)(entry + 6) = y;
    *(short *)(entry + 8) = size;
    *(short *)(entry + 10) = corner;
    *(float *)(entry + 12) = value;
    *(int *)(entry + 16) = attrA;
    *(int *)(entry + 20) = attrB;
    *(int *)(entry + 24) = attrC;
    *(int *)(entry + 28) = attrD;
}

/* Appends a new corner descriptor to the count-prefixed array in *list, setting only
   its size field (+8) and advancing the append index. */
/* Reserve the next slot of the count-prefixed wave-corner array (0x1C-byte stride, see appendWaveCornerRecord): set only its size field (+8) and advance the append index. */ void reserveWaveCornerSlot(int *cornerList, short recordSize) {
    int slotIndex = *cornerList;
    *cornerList = slotIndex + 1;
    *(short *)((char *)cornerList + slotIndex * 0x1C + 8) = recordSize;
}

/* Compute a bucketed slot from the count: uses the float exponent for counts >= 2
 * to index waveBucketOffsets, offsets from the base in gWaveTableWorkspace, fills (count+1)*8
 * bytes with 0xFF, and returns the slot pointer. */
int allocWaveTableSlot(int count) {
    /* Allocate a slot for `count` corners in the wave table workspace: pick the
     * bucket from the count's float exponent (bucket 0 below 2), offset by that
     * bucket's entry in waveBucketOffsets, fill the slot with 0xFF and return it. */
    float countAsFloat;
    int bucketIndex;
    int slot;
    if (count >= 2) {
        countAsFloat = (float)count;
        bucketIndex = (((*(unsigned int *)&countAsFloat) >> 23) & 0x7F) + 1;
    } else {
        bucketIndex = 0;
    }
    slot = *(int *)gWaveTableWorkspace + waveBucketOffsets[bucketIndex] * 2;
    memset((void *)slot, -1, (count + 1) * 8);
    return slot;
}

/* Return the entry count stored at +4 of a table descriptor (base pointer at +0). */
/* Return the entry count stored at +4 of a table descriptor (base pointer at +0; e.g. the skagbag item table). */ int getTableEntryCount(void *table) {
    return ((int *)table)[1];
}

/* Address of 0x24-byte element index in the table whose base pointer is stored at *basePtr. */
/* Address of the index-th 0x24-byte record in a skagbag item table (base pointer at +0, count getter getTableEntryCount reads +4). */ int getSkagbagRecordAddress(int *table, int index) { return *table + index * 0x24; }

/* Finalize the u16 list builder: write the stored entry count into its reserved first slot. */
/* Finalizes the appendShortToList builder: stores the last entry index (count-1) in the list's reserved first slot. */ void finalizeShortListLastIndex(void *shortList) {
    *(unsigned short *)*(void **)shortList = *(unsigned short *)((char *)shortList + 4) - 1;
}

#pragma opt_propagation off
/* Append value to a bounded short list: struct { short* items; u16 count; u16 capacity; }, ignoring writes past capacity. */
/* Append a short to the bounded list header {short* items; u16 count; u16 capacity}, ignoring writes past capacity. */ void appendShortToList(void *list, short value) {
    unsigned int count = *(unsigned short *)((char *)list + 4);
    u32 capacity = *(unsigned short *)((char *)list + 6);
    short *items;
    if (count < capacity) {
        items = *(short **)list;
        capacity = count << 1;
        items[capacity >> 1] = value;
        count = count + 1;
        *(unsigned short *)((char *)list + 4) = count;
    }
}
#pragma push
#pragma scheduling on
#pragma opt_propagation on
/* Sample the terrain height at grid cell (gridX, gridZ), scaled by gridCellSize
 * into world space, append the (x, height, z) point to the point buffer
 * lbl_8055F974, and return the point's u16 index. */
int addTerrainGridPoint(int gridX, int gridZ) {
    float point[3];
    float x = (float)gridX * gridCellSize;
    float z = (float)gridZ * gridCellSize;
    point[0] = x;
    point[2] = z;
    point[1] = getGroundHeightAndNormal(0, x, z);
    return (unsigned short)appendPointToBuffer(lbl_8055F974, (int)point);
}
#pragma pop
/* Reset a bounded short list { short* items; u16 count; u16 capacity; },
 * seed element 0 when capacity allows, then append value if space remains. */
/* Reset a bounded short-list record {short* items; u16 count; u16 capacity}, seed items[0]=0 when capacity allows, then append pointValue if space remains. */ void resetPointListAndAppend(void *pointList, short pointValue) {
    u32 count = 0;
    u32 temp;
    short *items;
    *(unsigned short *)((char *)pointList + 4) = count;
    if (count < *(unsigned short *)((char *)pointList + 6)) {
        *(short *)*(void **)pointList = count;
        *(unsigned short *)((char *)pointList + 4) = 1;
    }
    temp = *(unsigned short *)((char *)pointList + 4);
    if (temp < *(unsigned short *)((char *)pointList + 6)) {
        items = *(short **)pointList;
        items[temp] = pointValue;
        temp = temp + 1;
        *(unsigned short *)((char *)pointList + 4) = temp;
    }
}

extern int appendPointToBuffer(int, int);
extern float getGroundHeightAndNormal(int, float, float);
extern double lbl_80564B70;
typedef union { double d; u32 u[2]; } Cvt802B;
/* Append the 3-float point at `point` to the global point buffer owned by lbl_8055F974 and return the entry's u16 index. */ unsigned short appendPointToGlobalState(int point) {
    /* Append the 3-float point at `point` to the global object lbl_8055F974's
     * point array (appendPointToBuffer) and return the new entry's 16-bit index. */
    return appendPointToBuffer(lbl_8055F974, point);
}

#pragma push
#pragma scheduling on
#pragma opt_propagation on
/* Write the world-space point (x, height, z) of terrain grid cell (gridX, gridZ) to
 * out; the cell coordinates are scaled by gridCellSize and normalOut is handed to the
 * ground sampler (0 asks for the height only). */
void getTerrainGridCellPosition(void *out, int normalOut, int gridX, int gridZ) {
    float *point = (float *)out;
    float x = (float)gridX * gridCellSize;
    float z = (float)gridZ * gridCellSize;
    point[0] = x;
    point[2] = z;
    point[1] = getGroundHeightAndNormal(normalOut, x, z);
}
#pragma pop
/* No-op hook: callers pass the address of a Vec-like slot to be initialized
 * (five 12-byte slots at the call site), but this build leaves them untouched. */
void fn_802B0114(void) {
}

/* Return the 3-bit field at bits 6-8 of the packed flags word at +8 of a map
   piece; callers use it as a row/layer index into a spatial region grid. */
s32 mapPieceLayerIndex(void *piece) {
    /* Row/layer index (bits 6-8) of a map piece's packed flags word at +8, used to index the region grid. */
    return (*(u32 *)((u8 *)piece + 8) >> 6) & 7;
}

/* Read bit 23 (0x00800000) of a map piece's packed flags word at +8 -- the item
 * flag of the word whose bits 6-8 mapPieceLayerIndex returns. fn_802AEB3C only
 * places the cell's skagbag item when this bit is clear. */
s32 mapPieceItemFlag(void *piece) {
    return (*(u32 *)((u8 *)piece + 8) >> 23) & 1;
}

/* Returns the terrain-grid entry's cell count: the s16 field at +4 (stored doubled) shifted right by one. */ s32 getTerrainGridCellCount(void *entry) {
    /* Return the signed 16-bit field at +4 of the entry, halved (rounded toward zero). */
    s16 field = *(s16 *)((u8 *)entry + 4);
    return (s32)(((u32)field >> 31) + field) >> 1;
}

extern int getPlayerDrawListSlot(int);
extern void fn_802AEB3C();
/* getPlayerDrawListSlot(-1) returns the active entry's 0x38-byte transform snapshot;
 * fn_802AEB3C consumes that pointer (still in r3) to rebuild its state. */
#define getActiveState getPlayerDrawListSlot
#define rebuildState   fn_802AEB3C
/* Rebuild the active entry's state: fetch its transform snapshot, then run the
 * full state/geometry setup that consumes the returned pointer. */
/* Fetch the active entry's transform snapshot, then run the wave-grid state/geometry rebuild that consumes it. */ void refreshWaveGridFromActiveEntry(void) {
    getActiveState(-1);
    rebuildState();
}

/* Bracketed scene/state transition: set up GPU state, then load the active
 * material set's cached field data and caches around an intermediate update. */
/* Draws the UI/preview background scene between CPU-lighting enable and disable: lit billboard pass, tree-volume pass, material-set groups, then clears the skag-table selection filter. */ void drawBracketedMaterialSetScene(void) {
#define matFieldData lbl_8055F974 /* active material set +0x4 */
#define matCacheData lbl_8055F978 /* active material set +0x8 */
#define BeginScene   enableCpuLighting
#define EndScene     disableCpuLighting

    BeginScene();
    drawLitBillboardPass(matFieldData);
    fn_802BDD54();
    drawMaterialSetGroups(matCacheData);
    resetSkagTableSelectionFilter();
    EndScene();

#undef matFieldData
#undef matCacheData
#undef BeginScene
#undef EndScene
}

#pragma dont_inline on
/* Performs a timed/flagged scene/state transition sequence: brackets work with
 * begin/end helpers, chooses a mode from bit 1 of getSceneState()->+0x10, toggles
 * setCachedCullMode around drawLitBillboardPass, then runs finalization/update calls. */
/* stepEBScene's fallback when no EB scene context is loaded: draws a minimal scene with CPU lighting on, a cull mode picked from scene-state bit 1, then post-race UI state, mod-pool models, shadow volumes and GX colors. */ void drawFallbackScene(void) {
    long savedCullMode;
    long stateFlags;
    enableCpuLighting();
    stateFlags = *(unsigned long *)((char *)getSceneState() + 0x10);
    savedCullMode = 1;
    if ((stateFlags >> 1) & 1)
        savedCullMode = 2;
    savedCullMode = setCachedCullMode(savedCullMode);
    drawLitBillboardPass(lbl_8055F974);
    setCachedCullMode(savedCullMode);
    disableCpuLighting();
    applyPostRaceUiState();
    fn_80202718();
    drawShadowVolumes(0);
    setFallbackSceneColors();
}
#pragma dont_inline on
/* Debug draw pass: if the buffer for the debug overlay is allocated, save GX
 * state, walk the item container drawing each entry, clear the active light,
 * then restore GX state. */
/* Debug draw pass: if the debug-overlay buffer workspace is allocated, bracket the material-set debug drawing with CPU lighting and clear the active light afterwards. */ void drawDebugOverlayPass(void) {
#define isDebugDrawReady isWaveTableWorkspaceReady
#define beginDebugDraw enableCpuLighting
#define drawDebugItems drawMaterialSetGroups
#define clearActiveLight resetSkagTableSelectionFilter
#define endDebugDraw disableCpuLighting
#define gDebugItems lbl_8055F978
    if (isDebugDrawReady() != 0) {
        beginDebugDraw();
        drawDebugItems(gDebugItems);
        clearActiveLight();
        endDebugDraw();
    }
#undef gDebugItems
#undef endDebugDraw
#undef clearActiveLight
#undef drawDebugItems
#undef beginDebugDraw
#undef isDebugDrawReady
}
#pragma dont_inline reset
/* Per-frame debug-overlay pass: when the debug-draw workspace is allocated, bracket the effect/particle debug entries with the debug-draw begin/end calls. */ void drawEffectDebugOverlay(void) {
#define isDebugDrawReady isWaveTableWorkspaceReady
#define beginDebugDraw enableCpuLighting
#define endDebugDraw disableCpuLighting
    /* Debug overlay pass: when the debug-draw buffer is allocated, save GX state,
     * update and draw the effect/particle debug entries, then restore GX state. */
    if (isDebugDrawReady() != 0) {
        beginDebugDraw();
        updateAndDrawTreeVolumes();
        endDebugDraw();
    }
#undef endDebugDraw
#undef beginDebugDraw
#undef isDebugDrawReady
}
#pragma dont_inline reset
/* Switch the active material set; when it changes, reload the skagbag field caches for its data container (+8). */
void setActiveMaterialSet(void *matSet) {
    if ((void *)gActiveMaterialSet != matSet)
        refreshSkagbagFieldCache(*(int *)((char *)matSet + 8));
    gActiveMaterialSet = (int)matSet;
}

extern int isWaveTableWorkspaceReady(void);
extern void *findGridCell();
extern float f32Half;
extern float playAreaHalfExtent;
#pragma dont_inline on
extern int __cntlzw(unsigned int);
#pragma scheduling invalid_target
/* Return whether the map tile at a world position has its 0x01000000 flag clear
   (x/z must lie inside the play area, snapped to the 8-cell grid; out-of-range positions count as clear). */ s32 isTileClearAtPosition(void *position) {
    f32 coord;
    f32 z;
    f32 negPlayAreaBound;
    f32 playAreaBound;
    s32 inRange;
    f32 x;
    f32 zCoord;
    s32 cellX;
    s32 cellZ;
    s16 blockX;
    s16 blockZ;
    u32 tileFlags;

    if (isWaveTableWorkspaceReady() != 0) {
        inRange = 0;
        playAreaBound = playAreaHalfExtent;
        coord = gridCellSize;
        playAreaBound *= coord;
        negPlayAreaBound = f32Half;
        playAreaBound *= negPlayAreaBound;
        negPlayAreaBound = -playAreaBound;
        coord = *(f32 *)position;
        if ((coord > negPlayAreaBound) && (coord < playAreaBound)) {
            z = *(f32 *)((u8 *)position + 8);
            if ((z > negPlayAreaBound) && (z < playAreaBound))
                inRange = 1;
        }
        if (inRange != 0) {
            x = *(f32 *)position;
            coord = gridCellSize;
            zCoord = *(f32 *)((u8 *)position + 8);
            cellX = (s32)(x / coord);
            cellZ = (s32)(zCoord / coord);
            blockX = (s16)((s16)(cellX & ~7) + 4);
            blockZ = (s16)((s16)(cellZ & ~7) + 4);
            tileFlags = *(u32 *)((u8 *)findGridCell(blockX, blockZ, 4) + 8);
            return (u32)__cntlzw(tileFlags & 0x01000000) >> 5;
        }
        return 1;
    }
    return 0;
}
#pragma scheduling on
extern s32 getMaterialSurfaceId(s32, s32, s32);
/* Return the surface material id for a world position: bounds-check x/z against the 1024-unit play area, snap them to the 8-cell map block, then index the active material set's surface-row table with the block's tile flags. */ s32 getSurfaceMaterialAtPosition(void *position) {
    /* Look up the surface/material id at a world position: require the field to be
     * ready and the x/z coords inside the 1024-unit play area, snap them to the
     * 8-cell grid, then read the map tile flags and use them to index the active
     * material set's (gActiveMaterialSet) surface-row table. */
    f32 coord;
    f32 z;
    f32 negPlayAreaBound;
    f32 playAreaBound;
    s32 inRange;
    f32 x;
    f32 zCoord;
    s32 cellX;
    s32 cellZ;
    s16 blockX;
    s16 blockZ;
    u32 tileFlags;
    s32 result;

    result = 0;
    if ((isWaveTableWorkspaceReady() != 0) && (gActiveMaterialSet != 0)) {
        inRange = 0;
        playAreaBound = playAreaHalfExtent;
        coord = gridCellSize;
        playAreaBound *= coord;
        negPlayAreaBound = f32Half;
        playAreaBound *= negPlayAreaBound;
        negPlayAreaBound = -playAreaBound;
        coord = *(f32 *)position;
        if ((coord > negPlayAreaBound) && (coord < playAreaBound)) {
            z = *(f32 *)((u8 *)position + 8);
            if ((z > negPlayAreaBound) && (z < playAreaBound))
                inRange = 1;
        }
        if (inRange != 0) {
            x = *(f32 *)position;
            zCoord = *(f32 *)((u8 *)position + 8);
            cellX = (s32)(x / gridCellSize);
            cellZ = (s32)(zCoord / gridCellSize);
            blockX = (s16)((s16)(cellX & ~7) + 4);
            blockZ = (s16)((s16)(cellZ & ~7) + 4);
            tileFlags = *(u32 *)((u8 *)findGridCell(blockX, blockZ, 4) + 8);
            result = getMaterialSurfaceId(*(s32 *)((char *)gActiveMaterialSet + 4),
                                  (tileFlags >> 6) & 7,
                                  ((tileFlags >> 24) & 1) ^ 1);
        }
    }
    return result;
}
#pragma push
#pragma cplusplus on
extern "C" s32 fn_802B04D4(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f2;
    u32 var_r0;
    s32 mode;
    s16 intX;
    s16 intZ;

    if ((u8)sCrystalMode != 0) {
        return queryGroundHeight(*(f32 *)arg0, *(f32 *)((char *)arg0 + 8)) < lbl_80564BB0;
    }
    mode = (s32)gWaterLayerMode;
    if (mode >= 0) {
        var_r0 = 0;
        temp_f2 = playAreaHalfExtent;
        temp_f0 = gridCellSize;
        temp_f2 *= temp_f0;
        temp_f1 = f32Half;
        temp_f2 *= temp_f1;
        temp_f1 = -temp_f2;
        temp_f0 = *(f32 *)arg0;
        if ((temp_f0 > temp_f1) && (temp_f0 < temp_f2)) {
            temp_f0_2 = *(f32 *)((char *)arg0 + 8);
            if ((temp_f0_2 > temp_f1) && (temp_f0_2 < temp_f2)) {
                var_r0 = 1;
            }
        }
        if (var_r0 != 0) {
            intX = (s16)(*(f32 *)arg0 / gridCellSize);
            intZ = (s16)(*(f32 *)((char *)arg0 + 8) / gridCellSize);
            return (u8)lbl_8055F97C < fn_802BBD38(intX, intZ);
        }
        return 1;
    }
    return 0;
}
#pragma pop
extern void fn_802C10C8(void);
/* Fallback for the EB-disabled path of drawWeatherLayer (weather draw): tail-calls
 * fn_802C10C8 to run the sun/light per-frame tick (updateSunLightEffects) instead. */
void fn_802B05D8(void) { fn_802C10C8(); }

/* Get the "water_layer" handle from game config (gWaterLayerMode, -1 if none). */
/* Return the water-layer handle stored in gWaterLayerMode. */ void* getWaterLayerMode(void) {
    return gWaterLayerMode;
}

/* Returns s_softWaterMapPresent, the startup flag (isResourceRegistered on "swlmap.tex") recording whether the soft-water map texture is present; callers use it to pick the no-texture fallback when 0. */ char isSoftWaterMapPresent(void) {
    /* Returns s_softWaterMapPresent, the startup flag (set by isResourceRegistered on
     * "swlmap.tex") recording whether the soft-water map texture is present;
     * callers use it to pick the no-texture fallback when it is 0. */
    return s_softWaterMapPresent;
}

extern char sCrystalMode;
/* Returns sCrystalMode, the "crystal_mode" flag read from the game config at
 * startup: nonzero when crystal mode is enabled. */
/* Returns the "crystal_mode" config flag: nonzero when crystal mode is enabled. */ char getCrystalMode(void) {
    return sCrystalMode;
}

