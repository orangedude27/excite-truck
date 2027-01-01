#include "types.h"
extern s32 rebuildLayerSpawnLists(s32);
extern s32 refreshSkagbagFieldCache(s32);
extern float gBrushRefreshWindow;
extern s32 boundedSprintf(char *, s32, const char *, s32);
extern s32 sscanf(const char *, const char *, ...);
__declspec(section ".sdata") extern const char tagScanfFormat[];

#pragma small_data on
__declspec(section ".sdata") extern const char tagObject[];
#pragma small_data off
typedef signed long s32;
typedef unsigned long u32;
typedef s32 (*UnkFunc)(s32);

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern s32 gDebugViewMode;
extern float gDebugTextureRefreshTimer;
extern s32 gSelectedBrush;
extern u8 gBrushActivePrevFrame;
extern s32 probeGroundFromScreenRay(void *, s32, s32, void *, s32, s32);
extern void *DrawList_getCurrentMatrix(void);
__declspec(section ".data") extern s32 gBrushList;
extern void **gDebugHandler;
__declspec(section ".sdata") extern const char lbl_8055CE68[], lbl_8055CEB8[], lbl_8055CEC0[];
extern void setUiText(void *, const char *, const char *, ...);
extern void drawEntryText(void *);
typedef struct MenuRenderRecord {
    void *name;
    s32 value;
    f32 y;
    s32 unkC;
    f32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} MenuRenderRecord;
#pragma pack(push, 4)
typedef struct MenuRenderCopy {
    void *name;
    f64 pair;
    s32 unkC;
    f32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} MenuRenderCopy;
#pragma pack(pop)

extern char lbl_8034A598[];
extern char strCurMaterialControl[];
extern char strMaterialFormat[];
__declspec(section ".sdata") extern const char lbl_8055CEA8[];
__declspec(section ".sdata") extern const char lbl_8055CE58[];
__declspec(section ".sdata") extern const char lbl_8055CE60[];
extern double lbl_80564C68;
extern const float lbl_80564C58;
extern float lbl_80564C60;
extern s32 FileOpenSecondary(void *);
extern void File_writef(s32, const char *, ...);
extern void closeFileHandle(void *);
extern float getGroundHeightAndNormal(float *, float, float);
extern char lbl_8034A8B0[];
extern float gTerrainRebuildInterval;
#define FRAME_STEP gTerrainRebuildInterval /* 0.05: step added per frame (max clamp is 10) */
extern void formatDebugTextEntry(void *, const char *, ...);
extern s32 isSoftWaterMapPresent(void);
extern s32 rebuildDebugWaterLayerList(void);

extern char gDebugViewerEnabled;
extern s32 debugMaterialSetIndex;
extern s32 debugSelectedObjectIndex;
extern s32 parseTaggedInt(const char *, s32);
__declspec(section ".sdata") extern const char tagScanfFormat[];
extern s32 getMaterialSetAt(s32);
extern s32 getTweakers(s32, void **, s32, s32);
extern s32 getContainerEntryCount(s32);
extern void fn_80128668(void*);
extern const char lbl_8055CE48[];
/* Resets the three 32-bit fields of a container to zero and, when shouldFree
 * is positive, frees the container itself. */
/* Global-object destructor: zero the 3-word object header and free the object when shouldFree is set. */ void *destroySecondDebugArray(void *object, s32 shouldFree) {
    if (object != 0) {
        if (object != 0) {
            *(s32 *)object = 0;
            *((s32 *)object + 1) = 0;
            *((s32 *)object + 2) = 0;
        }
        if (shouldFree > 0)
            fn_80128668(object);
    }
    return object;
}

/* Destroys a 3-word container: clears its first three fields and, if shouldDelete
 * is positive, frees the container itself (delete-mode 3). Returns the container. */
/* Global-object destructor for the first embedded debug array: zero its 3-word header and free it when shouldDelete is set. */ void *destroyFirstDebugArray(void *object, s32 shouldDelete) {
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

/* Display name of each debug view mode, indexed by mode: "Objects", "Advanced",
   "Material-Map", "Road-Opacity". */
__declspec(section ".data") extern const char *gDebugViewModeNames[4];
extern const char gUnknownLabel; /* "<unk>" -- what an out-of-range mode shows */
/* Display name of a debug view mode: the gDebugViewModeNames entry for `mode`
   (0 "Objects", 1 "Advanced", 2 "Material-Map", 3 "Road-Opacity"), or "<unk>"
   for anything else.  The string pointer comes back as a u32, which is how the
   callers pass it on. */
u32 getDebugViewModeName(s32 mode) {
    const char *names[4];
    const char **cursor = gDebugViewModeNames;
    names[0] = *cursor++;
    names[1] = *cursor++;
    names[2] = *cursor++;
    names[3] = *cursor;
    if (mode >= 0 && (u32)mode < 4) return (u32)names[mode];
    return (u32)&gUnknownLabel;
}

/* Return the material set the debug viewer is currently on: the UMatSet entry
 * at the global material-set index (callers use the tail-call's return value). */
/* Returns the material set the debug viewer is currently on: getMaterialSetAt() applied to the global material-set index debugMaterialSetIndex. */ void getCurrentMaterialSet(void) {
#define matSetIndex debugMaterialSetIndex /* which UMatSet (material set) the viewer is on */
    getMaterialSetAt(matSetIndex);
#undef matSetIndex
}

extern void *gDebugEntryIndex;
s32 getSelectedDebugEntry(void *arg0) {
    s32 index;
    u32 result;
    void *object;
    struct {
        s32 *data;
        s32 count;
        s32 capacity;
        s32 buf[48];
    } workspace;

    workspace.data = workspace.buf;
    workspace.capacity = 0x10;
    workspace.count = 0;
    object = ((void *(*)(void))getCurrentMaterialSet)();
    ((void (*)(void *, s32, s32, s32))getTweakers)(
        &workspace, 0, *(s32 *)((u8 *)object + 8), debugSelectedObjectIndex);

    result = 0;
    index = (s32)gDebugEntryIndex;
    if (index < 0) goto check;
    if (index >= workspace.count) goto check;
    result = 1;
check:
    if (result != 0) {
        s32 *entry = workspace.data + index * 3;
        ((s32 *)arg0)[0] = entry[0];
        ((s32 *)arg0)[1] = entry[1];
        ((s32 *)arg0)[2] = entry[2];
    }
    workspace.data = 0;
    workspace.count = 0;
    workspace.capacity = 0;
    return result;
#pragma opt_propagation off
}

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma dont_inline on
/* Advance the debug viewer's selected-object index (debugSelectedObjectIndex) by
 * `delta` modulo 7, skipping indices past the current material set's entry count
 * until the index is valid or reaches the index-6 "nothing selected" sentinel. */
void selectNextDebugObject(s32 delta) {
    s32 newIndex;
    s32 sum;
    s32 wrapped;
    void *materialSet;

    do {
        sum = delta + debugSelectedObjectIndex;
        wrapped = sum + 7;
        debugSelectedObjectIndex = wrapped % 7;
        newIndex = debugSelectedObjectIndex;
        materialSet = ((void *(*)(void))getCurrentMaterialSet)();
    } while (newIndex >= getContainerEntryCount(*(s32 *)((u8 *)materialSet + 8)) && newIndex != 6);
}
#pragma pop

/* Advance the debug viewer's selected-object index to the next object (delta +1). */
/* Advance the debug viewer's selected-object index by one (selectNextDebugObject(+1)). */ void advanceDebugObjectSelection(void) {
    selectNextDebugObject(1);
}

#pragma push
#pragma dont_inline on
/* Advance the "tedash.val" debug viewer's current material set by `delta`. */
/* Move the debug material viewer's selected material set by delta entries. */ void advanceMaterialSetSelection(s32 delta) {
#define matSetIndex debugMaterialSetIndex /* which UMatSet (material set) the viewer is on */
    matSetIndex += delta;
#undef matSetIndex
}
#pragma pop

/* Advance the "tedash.val" debug viewer's current material set to the next one (delta +1). */
/* Advances the debug material viewer's selected material set by one entry (delta +1 via advanceMaterialSetSelection). */ void selectNextMaterialSet(void) {
    advanceMaterialSetSelection(1);
}

extern int __cntlzw(unsigned int);
/* Refresh the debug viewer's selected material set: mark the selected layer empty/non-empty, rebuild its layers' spawn lists, then refresh the skagbag field cache. */ void refreshSelectedMaterialSet(void) {
    /* Refresh the debug viewer's selected object: gather its tweakers, flag an empty layer, then run per-tweaker updates and refresh cached fields. */
    #define objectIndex debugSelectedObjectIndex
    u8 *layerFlag;
    u8 *materialSet;

    materialSet = (u8 *)((void *(*)(void))getCurrentMaterialSet)();
    getTweakers(0, (void **)&layerFlag, *(s32 *)(materialSet + 8), objectIndex);
    *(signed char *)layerFlag = (unsigned int)__cntlzw(*layerFlag) >> 5;
    materialSet = (u8 *)((void *(*)(void))getCurrentMaterialSet)();
    rebuildLayerSpawnLists(*(s32 *)(materialSet + 8));
    materialSet = (u8 *)((void *(*)(void))getCurrentMaterialSet)();
    refreshSkagbagFieldCache(*(s32 *)(materialSet + 8));
    #undef objectIndex
}

#pragma push
#pragma dont_inline on
#pragma scheduling invalid_target
/* Formats a "%s:%%d" pattern for the given name and parses one integer from the input string, or -1 on failure. */
/* Builds "tag:%d" via boundedSprintf and sscanf-parses one int from text; returns -1 on failure. */ s32 parseTaggedInt(const char *tag, s32 text) {
    char formatBuf[0x40];
    s32 value;
    ((s32 (*)(char *, s32, const char *, ...))boundedSprintf)(formatBuf, 0x40, tagScanfFormat, tag);
    if (sscanf((const char *)text, formatBuf, &value) != 1) {
        value = -1;
    }
    return value;
}
#pragma pop

#pragma push
#pragma dont_inline on
/* Parse the "object:"-tagged integer from a text line via parseTaggedInt; returns -1 when absent. */
s32 parseObjectPropertyInt(s32 text) {
    return parseTaggedInt(tagObject, text);
}

u32 hasObjectProperty(s32 text) {
    /* Debug text parser predicate: 1 when the line's "object" property parses
       (parseObjectPropertyInt did not return -1), else 0. */
    s32 objectIndex = ((s32 (*)(s32))parseObjectPropertyInt)(text);
    return (u32)((-1 - objectIndex) | (objectIndex + 1)) >> 31;
}

#pragma pop

extern s32 boundedSprintf(char *, s32, const char *, s32);
extern s32 getWaterLayerMode(void);
extern s32 parseTaggedInt(const char *, s32);
__declspec(section ".sdata") extern const char tagScanfFormat[];
__declspec(section ".sdata") extern const char lbl_8055CE48[]; /* "layer" -- tag parsed by parseTaggedInt */
__declspec(section ".sdata") extern const char sBrushTag[];
typedef struct {
    s32 w[5];
} DebugViewerStateHead;

/* The debug viewer's UI/input state, i.e. gDebugInputState: unk0[0] = button-held flag,
 * unk0[1]/unk0[2] = cursor screen X/Y, unk0[3] = viewer button bits (bit 1: brush apply,
 * bit 2: suppress the marker preview), str1/str2: 32-byte text buffers (str2[0] doubles as
 * a busy/guard flag), unk54: space where action callbacks stash a copy of the state head. */
typedef struct {
    s32 unk0[5];
    char str1[32];
    char str2[32];
    s32 unk54[5];
} DebugViewerInputState;
extern s32 gDebugInputState[26];
extern void dispatchDebugDragAction(void);
extern s32 redrawBrushPreview(s32);
extern s32 PumpAndPopPointerEvent(void *);
extern s32 gSelectedLayer;
extern float sRefSeconds;
extern float kInvalidRefSeconds;
extern s32 rebuildLayerSpawnLists(s32);
extern s32 refreshSkagbagFieldCache(s32);
extern s32 sscanf(const char *, const char *, ...);
typedef s32 (*Fn802B83CCPredicate)(const char *);
typedef s32 (*Fn802B83CCAction)(s32, const char *);
typedef struct {
    const char *name;
    Fn802B83CCPredicate predicate;
    Fn802B83CCAction action;
} Fn802B83CCEntry;
extern Fn802B83CCEntry dragActionTable[];
#pragma push
#pragma scheduling invalid_target
#pragma scheduling on
/* Predicate for the "layer" tag: true when `text` (a string passed as a number,
 * the way these tag helpers take it) carries a "layer:<n>" value naming a water
 * layer other than the one in use.  parseTaggedInt parses the tag and answers -1
 * when it is absent; getWaterLayerMode returns the "water_layer" index taken from the
 * game config (gWaterLayerMode, -1 when there is none).
 * Proposed name: IsLayerChangeRequested */
/* Returns 1 when `tagText` carries a "layer:<n>" tag naming a water layer other than the configured gWaterLayerMode. */ s32 isLayerChangeRequested(s32 tagText) {
    s32 parsedLayer;
    s32 waterLayer;
    s32 result;
    parsedLayer = parseTaggedInt(lbl_8055CE48 /* "layer" */, tagText);
    waterLayer = getWaterLayerMode();
    result = 0;
    if ((parsedLayer != -1) && (parsedLayer != waterLayer)) {
        result = 1;
    }
    return result;
}
extern double lbl_80564C68;
extern float gMsPerSecond;
extern s32 KERNEL_GetTimeMs(void);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Parse the "layer" tag from `text` (a string passed as a number) into the
 * selected-layer global gSelectedLayer; parseTaggedInt returns -1 when absent.
 * Then reset the reference time sRefSeconds to -100.0f (kInvalidRefSeconds). */
/* Store the "layer" tag value into gSelectedLayer and reset sRefSeconds to -100.0f. */ void applyLayerTagAndResetRefTime(s32 input) {
    gSelectedLayer = parseTaggedInt(lbl_8055CE48, input);
    sRefSeconds = kInvalidRefSeconds;
}

/* Parses the "brush:<n>" tag from `text` into gSelectedBrush (parseTaggedInt
 * returns -1 when the tag is absent), then invalidates the brush refresh timer
 * by storing kInvalidRefSeconds (-100.0f) in gBrushRefreshWindow. */
void parseBrushTag(s32 text) {
    gSelectedBrush = parseTaggedInt(sBrushTag, text);
    gBrushRefreshWindow = kInvalidRefSeconds;
}

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Return nonzero if the "brush" value parses from text, else 0. */ u32 hasBrushValue(s32 text) {
    /* Returns a nonzero mask if the "brush" value in text parses (parseTaggedInt did not return -1), else 0. */
    s32 parsedValue = parseTaggedInt(sBrushTag, text);
    return (u32)((-1 - parsedValue) | (parsedValue + 1)) >> 31;
}
#pragma pop
extern void* gDebugEntryIndex;
extern s32 parseObjectPropertyInt();

/* Store the index parsed from the "object" property (parseObjectPropertyInt) into the
   current object index gDebugEntryIndex, later used to pick an entry from the
   parsed object list. */
/* Parse the "object:"-tagged index from the text line in r3 and store it as the selected debug-entry index (gDebugEntryIndex). */ void selectDebugEntryFromText(void) {
    gDebugEntryIndex = (void*)parseObjectPropertyInt();
}

#pragma scheduling on
void advanceDebugViewMode(void)
{
  register s32 v = gDebugViewMode + 1;
  gDebugTextureRefreshTimer = kInvalidRefSeconds;
  v %= 4;
  gDebugViewMode = v & 0xFFFF;
  *((s32 *) (((u8 *) (&gBrushList)) + 4)) = 0;
}
extern s32 gDebugViewMode;
extern float gDebugTextureRefreshTimer;
__declspec(section ".data") extern s32 gBrushList;
extern s32 setHeapVerboseFlag(void);
extern s32 clearHeapVerboseFlag(void);
extern void *getSceneCallbackSingleton(void);
extern s32 noopSceneEntryAdd(s32, s32);
extern void setupMaterialMapImages(void);
extern void reloadRoadOpacityTexture(void);
#pragma push
#pragma dont_inline on
#pragma cplusplus on
extern "C" void exportSceneCallbackEntries(s32 collection) {
    /* Append up to 10 non-null entries from the PSSystem scene-callback wrapper's vtable method to the export collection, suspending the heap flag around the loop. */
    class SceneCallback {
    public:
        virtual void unusedSlot();
        virtual s32 getEntry(s32 index);
    };
    s32 itemCount;
    s32 entry;
    SceneCallback *callback;

    clearHeapVerboseFlag();
    itemCount = 0;
    do {
        callback = (SceneCallback *)getSceneCallbackSingleton();
        entry = callback->getEntry(0);
        if (entry == 0)
            break;
        noopSceneEntryAdd(collection, entry);
        itemCount++;
    } while (itemCount < 10);
    setHeapVerboseFlag();
}
#pragma cplusplus reset
#pragma pop
#pragma push
#pragma use_lmw_stmw off
void exportGroundSurfaceFile(void) {
    register char *base = lbl_8034A598;
    s32 index, i, j;
    s32 handle;
    register float gridScale, uvScale;
    float height, x, z;
    float u, v;
    float points[3];

    handle = FileOpenSecondary(base + 0x2c);
    if (handle == -1) return;
    File_writef(handle, lbl_8055CE58);
    File_writef(handle, base + 0x3c);
    File_writef(handle, base + 0x50);

    uvScale = lbl_80564C60;
    gridScale = lbl_80564C58;
    index = 0;
    for (i = -0x200; i <= 0x200; i += 8) {
        for (j = -0x200; j <= 0x200; j += 8, index++) {
            x = 2.0f * (float)i;
            z = 2.0f * (float)j;
            height = getGroundHeightAndNormal(points, x, z);
            u = (float)(i + 0x200) / 1024.0f;
            v = (float)(j + 0x200) / 1024.0f;
            File_writef(handle, base + 0x60, x, height, z);
            File_writef(handle, base + 0x78, u, v);
            File_writef(handle, base + 0x8c, points[0], points[1], points[2]);
            if (i > -0x200 && j > -0x200) {
                File_writef(handle, base + 0xa4, index, index - 1, index - 0x81);
                File_writef(handle, base + 0xa4, index - 0x81, index - 1, index - 0x82);
            }
        }
    }
    File_writef(handle, lbl_8055CE60);
    exportSceneCallbackEntries(handle);
    File_writef(handle, lbl_8055CE60);
    closeFileHandle(&handle);
}
#pragma pop
#pragma pop
/* Re-selects the material set the "tedash.val" debug viewer is on, then toggles
 * the memory-allocation subsystem's disable flag (clears it, then sets it). */
/* Re-selects the "tedash.val" debug viewer's material set, bracketed by clearing then setting the heap verbose flag. */ void refreshTedashMaterialSet(void) {
#define matSetIndex debugMaterialSetIndex /* which UMatSet (material set) the viewer is on */
    getMaterialSetAt(matSetIndex);
    clearHeapVerboseFlag();
    setHeapVerboseFlag();
#undef matSetIndex
}

/* Debug viewer: run the setup for the current view mode. Road-Opacity (3) reloads the
 * road-opacity texture; Material-Map (2) rebuilds the matmap images; the rest need none. */
void setupCurrentDebugView(void) {
    if (gDebugViewMode == 3) {
        goto call_c;
    }
    if (gDebugViewMode >= 3) {
        goto done;
    }
    if (gDebugViewMode >= 2) {
        goto call_b;
    }
done:
    return;
call_b:
    setupMaterialMapImages();
    return;
call_c:
    reloadRoadOpacityTexture();
}

extern char lbl_8034A980[];
__declspec(section ".data") extern s32 gBrushList;
extern s32 gPrevCameraValidityCallback;
extern s32 gDebugModelHandle;
extern s32 createSaveObject(char *);
extern s32 setCameraValidityCallback(void *, void *);
extern void deleteThreads__6SystemFv(void *);
extern s32 MRModel_ReleaseModel(void);
extern char gDebugRecordList[];
#pragma push
#pragma processor 750
#pragma scheduling 750
__declspec(section ".sdata") extern double lbl_80564C68;
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Store the current kernel time, in seconds, as the reference stamp at sRefSeconds. */ void stampReferenceTime(void) {
    /* Store the current timer value in seconds at sRefSeconds. */
    s32 nowMs = KERNEL_GetTimeMs();
    sRefSeconds = (float)nowMs / gMsPerSecond;
}

void restartBrushRefreshTimer(void) {
    /* Brush drop-down action: re-open the brush list's refresh window by setting
       its reference time (in seconds) to the current kernel time. */
    s32 val = KERNEL_GetTimeMs();
    gBrushRefreshWindow = (float)val / gMsPerSecond;
}

#pragma pop
/* Return nonzero when the debug viewer's selected-object index is at its sentinel value 7. */
/* Returns 1 when the debug viewer's selected-object index is at the sentinel 7 (no valid object selected). */ s32 isNoDebugObjectSelected(void) {
#define objectIndex debugSelectedObjectIndex
    return objectIndex == 7;
#undef objectIndex
}

/* Toggle the debug viewer's selected-object index between the sentinel 7 and
   6 ("All Objects"): 6 becomes 7, 7 becomes 6, any other value becomes 7.
   (x-7)|(7-x) is zero only when x==7; complementing and >>31 folds that into
   -1 vs 0, added to 7 below. */
void toggleDebugAllObjectsIndex(void) {
    debugSelectedObjectIndex = ((s32) ~((debugSelectedObjectIndex - 7) | (7 - debugSelectedObjectIndex)) >> 31) + 7;
}

extern char lbl_8034A670[];
extern char lbl_8034A70C[];
extern int strcmp(const char *, const char *);
#pragma dont_inline on
#pragma scheduling invalid_target
/* Run the action of the track-editor debug view's dropdown control named *name.
 *
 * sDropdownTable is 4 ControlEntry records covering the two dropdowns:
 *   "layer_dropdown" (stampReferenceTime) and a nameless entry whose test isLayerChangeRequested
 *   accepts any "layer:<n>" text, then "brush_dropdown" (restartBrushRefreshTimer) and its
 *   nameless "brush:<n>" test hasBrushValue.  An entry matches when its own name
 *   equals *name, or when it has no name and its test function accepts *name;
 *   the entry found is called with the name and a pointer to itself, which
 *   restarts that dropdown's reference timer.  runEditorMenuControlAction walks the
 *   11-entry table of named controls the same way. */
/* Run the action of the track-editor debug dropdown control named *name: match it against the 4-entry layer/brush table by name or test function, then call the matched entry's action with a pointer to itself. */ void runDropdownControlAction(const char **name) {
    struct ControlEntry {
        const char *name;
        s32 (*test)(const char *);
        void (*action)(const char *, void *entry);
    };
#define sDropdownTable lbl_8034A670
    register struct ControlEntry *entry = (struct ControlEntry *)sDropdownTable;
    register u32 i = 0;

loop:
    if (entry->name != 0 && strcmp(entry->name, *name) == 0) {
        goto action;
    }
    if (entry->test != 0 && entry->test(*name) != 0) {
        goto action;
    }
    goto next;
action:
    {
        struct ControlEntry *actionEntry =
            (struct ControlEntry *)(sDropdownTable + i * sizeof(struct ControlEntry));
        actionEntry->action(*name, (void *)actionEntry);
        return;
    }
next:
    i++;
    entry += 1;
    if (i < 4) {
        goto loop;
    }
#undef sDropdownTable
}
/* Run the action of the editor-menu control whose name is *name.
 *
 * sControlTable is 11 ControlEntry records for the named controls of the
 * in-game track editor ("cur_material", "object_clump", "mode_button",
 * "generate_wmap", "save_matmap", "toggle_objects", "dump_world_model", ...).
 * An entry matches when its name equals *name, or when it has no name of its
 * own and its test function accepts *name; the entry found is called with the
 * name and a pointer to itself.  runDropdownControlAction walks the 4-entry dropdown table
 * (lbl_8034A670: "layer_dropdown", "brush_dropdown") the same way. */
/* Run the action of the track-editor menu control named *name: match it against the 11-entry control table by name or test function, then call the matched entry's action with a pointer to itself. */ void runEditorMenuControlAction(const char **name) {
    struct ControlEntry {
        const char *name;
        s32 (*test)(const char *);
        void (*action)(const char *, void *entry);
    };
#define sControlTable lbl_8034A70C
    register struct ControlEntry *entry = (struct ControlEntry *)sControlTable;
    register u32 i = 0;

loop:
    if (entry->name != 0 && strcmp(entry->name, *name) == 0) {
        goto action;
    }
    if (entry->test != 0 && entry->test(*name) != 0) {
        goto action;
    }
    goto next;
action:
    {
        struct ControlEntry *actionEntry =
            (struct ControlEntry *)(sControlTable + i * sizeof(struct ControlEntry));
        actionEntry->action(*name, (void *)actionEntry);
        return;
    }
next:
    i++;
    entry += 1;
    if (i < 11) {
        goto loop;
    }
#undef sControlTable
}
extern f32 scaledTextWidth(f32, s32); /* measured text width, scaled by the UI font + text scale */
extern f32 scaledTextHeight(f32);      /* a value scaled by the UI font's vertical metric */
extern float lbl_80564C74;        /* 0.0f: horizontal offset for left-aligned text */
extern float lbl_80564C78;        /* 0.5f: half-width factor for centered text */
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Hit test for a debug-menu text entry: returns 1 when the cursor held in the input
 * state (integer x/y at gDebugInputState+4/+8) lies inside the entry's text box. The text
 * width/height come from the UI font metrics; the entry's alignment flags shift the
 * box horizontally (left, right or centered). */
/* Hit test: 1 when the debug-menu cursor (gDebugInputState+4/+8) is inside the text entry's alignment-shifted box. */ s32 hitTestDebugTextEntry(const void *entryObj, s32 text) {
    const struct Entry {
        f32 unk0;
        f32 x;
        f32 y;
        f32 unkC;
        f32 scale;
        s32 flags;
    } *e = (const struct Entry *)entryObj;
    f32 textHeight, textWidth, alignOffset, entryX, rightEdge;
    s32 alignFlags, inside, withinX, withinY;
#define cursorX *(s32 *)((u8 *)&gDebugInputState + 4)
#define cursorY *(s32 *)((u8 *)&gDebugInputState + 8)
#define LEFT_ALIGN_OFFSET lbl_80564C74
#define CENTER_ALIGN_FACTOR lbl_80564C78

    textWidth = scaledTextWidth(e->scale, text);
    textHeight = scaledTextHeight(e->scale);
    alignFlags = e->flags;
    entryX = e->x;
    rightEdge = entryX + textWidth;
    if (alignFlags & 1)
        alignOffset = LEFT_ALIGN_OFFSET;
    else if (alignFlags & 2)
        alignOffset = -textWidth;
    else
        alignOffset = -textWidth * CENTER_ALIGN_FACTOR;
    inside = 0;
    withinY = 0;
    withinX = 0;
    if ((f32)cursorX >= entryX + alignOffset &&
        (f32)cursorX < rightEdge + alignOffset)
        withinX = 1;
    if (withinX && (f32)cursorY >= e->y)
        withinY = 1;
    if (withinY && (f32)cursorY < e->y + textHeight)
        inside = 1;
    return inside;
#undef cursorX
#undef cursorY
#undef LEFT_ALIGN_OFFSET
#undef CENTER_ALIGN_FACTOR
}
#pragma pop
__declspec(section ".sdata") extern const char lbl_8055CE70[];
extern int vsprintf(char *, const char *, va_list);
extern int stricmp(const char *, const char *);
extern void hudSetEntryText(void *, const char *, ...);
#pragma scheduling invalid_target
// Formats a UI/debug text entry, updates its highlight/state color and selection fields in
// the shared UI state (gDebugInputState) based on the formatted text/name, then forwards the
// formatted string for rendering.
/* Format a debug-menu text line, color it by the shared selection state, run the matched control's action, and forward the text for rendering. */ void formatDebugTextEntry(void *arg0, const char *fmt, ...) {
    char formattedText[256];
    va_list args;
    DebugViewerInputState *uiState;

    va_start(args, fmt);
    vsprintf(formattedText, fmt, args);

    uiState = (DebugViewerInputState *)&gDebugInputState;
    *(s32 *)((char *)arg0 + 0x18) = 0xFFD8D8D8;

    if (uiState->str1[0] != 0) {
        if (stricmp(uiState->str1, *(char **)arg0) == 0) {
            *(s32 *)((char *)arg0 + 0x18) = -0x100;
        }
    } else if (uiState->str2[0] != 0) {
        if (stricmp(uiState->str2, *(char **)arg0) == 0) {
            *(s32 *)((char *)arg0 + 0x18) = -1;
        }
    } else if (hitTestDebugTextEntry(arg0, (s32)formattedText) != 0) {
        {
            char *src = *(char **)arg0;
            s32 n = 32;
            char *dst = uiState->str2;
            while ((*dst++ = *src++) != 0) {
                if (--n <= 0) {
                    dst[-1] = 0;
                    break;
                }
            }
        }
        *(s32 *)((char *)arg0 + 0x18) = -1;
        runDropdownControlAction(arg0);
        if (*(s32 *)&gDebugInputState == 0) {
            runEditorMenuControlAction(arg0);
            {
                char *src = *(char **)arg0;
                s32 n = 32;
                char *dst = (char *)&gDebugInputState + 0x14;
                while ((*dst++ = *src++) != 0) {
                    if (--n <= 0) {
                        dst[-1] = 0;
                        break;
                    }
                }
            }
            *(s32 *)((char *)&gDebugInputState + 0x54) = *(s32 *)&gDebugInputState;
            *(s32 *)((char *)&gDebugInputState + 0x58) = *(s32 *)((char *)&gDebugInputState + 4);
            *(s32 *)((char *)&gDebugInputState + 0x5C) = *(s32 *)((char *)&gDebugInputState + 8);
            *(s32 *)((char *)&gDebugInputState + 0x60) = *(s32 *)((char *)&gDebugInputState + 0xC);
            *(s32 *)((char *)&gDebugInputState + 0x64) = *(s32 *)((char *)&gDebugInputState + 0x10);
        }
    }
    hudSetEntryText(arg0, lbl_8055CE70, formattedText);
}

#pragma cplusplus on
extern "C" void updateCurrentMaterialLabel(void) {
    /* Refresh the "cur_material" debug entry: find the control in the debug UI and show the current material set's name. */
    class UiFrame {
    public:
        virtual void v0();
        virtual void *getControl(const char *name);  /* +0x0C: the control's text object */
    };
    s32 *materialSet = ((s32 *(*)())getCurrentMaterialSet)();
    UiFrame *uiFrame = (UiFrame *)gDebugHandler;
    uiFrame = (UiFrame *)uiFrame->getControl(strCurMaterialControl);
    formatDebugTextEntry(uiFrame, strMaterialFormat, *materialSet);
}
#pragma cplusplus reset

#pragma scheduling on
__declspec(section ".sdata") extern const char lbl_8055CE78[], lbl_8055CE80[];
extern const char lbl_8034A808[], lbl_8034A814[];
extern s32 drawUiFrame(s32);
#pragma cplusplus on
/* Look up a draw-style object by index through the global System's virtual factory,
 * then draw its 9-slice frame using the color stored at offset 0x18. */
/* Fetch the UI style object for `index` from the global style factory's vtable and draw its 9-slice frame tinted with the style's colour at +0x18. */ extern "C" void drawUiStyleFrame(s32 index) {
    struct StyleFactory {
        virtual void v0(); virtual void v1(); virtual void v2();
        virtual void *getStyle(s32);
    };
    StyleFactory *system = (StyleFactory *)gDebugHandler;
    void *style = system->getStyle(index);
    ((void (*)(void *, s32))drawUiFrame)(style, *(s32 *)((char *)style + 0x18));
}
#pragma cplusplus reset
__declspec(section ".sdata") extern const char lbl_8055CE74[];
extern u8 lbl_8055FA30;
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void drawDebugRecordList(void) {
    class Dummy {
    public:
        virtual void v0();
        virtual void *call(const char *);
        virtual void v2();
        virtual void *get(const char *);
    };
    typedef struct {
        void *name;
        u32 timeBits;
        s32 value;
        s32 unkC;
        f32 time10;
        s32 unk14;
        s32 unk18;
        s32 unk1C;
    } Record;
    typedef struct {
        u8 pad[0x20];
        void **currentPtr;
        void *current;
    } Item;

    const char *strs = lbl_8034A598;
    void *recordB;
    void *recordA;
    f32 step;
    Item *item;
    s32 offset;
    s32 i;
    void *best;
    void *selected;
    volatile const u8 *source;
    Record first;
    Record second;

    {
        Dummy *obj = (Dummy *)gDebugHandler;
        void *timing;

        drawUiStyleFrame((s32)(strs + 0x208));
        obj = (Dummy *)gDebugHandler;
        recordA = obj->call(strs + 0x218);
        obj = (Dummy *)gDebugHandler;
        recordB = obj->call(strs + 0x228);
        obj = (Dummy *)gDebugHandler;
        timing = obj->get(strs + 0x238);
        step = *(f32 *)((u8 *)timing + 0x14);
    }

    for (i = 0, offset = 0; i < ((s32 *)&gDebugRecordList)[1]; offset += 0x28, i++) {
        item = (Item *)((u8 *)*(u32 *)&gDebugRecordList + offset);
        best = *item->currentPtr;
        if ((u32)item->current < (u32)best)
            item->current = best;

        source = (volatile const u8 *)recordA;
        first.name = *(void * volatile *)(source + 0);
        s32 bitsA;
        s32 valueA;
        valueA = *(volatile const s32 *)(source + 4);
        bitsA = *(volatile const s32 *)(source + 8);
        first.value = bitsA;
        first.timeBits = valueA;
        first.unkC = *(volatile const s32 *)(source + 0xC);
        f32 time10A = *(volatile const f32 *)(source + 0x10);
        first.time10 = time10A;
        first.unk14 = *(volatile const s32 *)(source + 0x14);
        first.unk18 = *(volatile const s32 *)(source + 0x18);
        first.unk1C = *(volatile const s32 *)(source + 0x1C);
        *(f32 *)((u8 *)&first + 8) += step * (f32)i;

        if (lbl_8055FA30)
            selected = item->current;
        else
            selected = *item->currentPtr;
        hudSetEntryText(&first, lbl_8055CE74, selected);

        source = (volatile const u8 *)recordB;
        second.name = *(void * volatile *)(source + 0);
        s32 bitsB;
        s32 valueB;
        valueB = *(volatile const s32 *)(source + 4);
        bitsB = *(volatile const s32 *)(source + 8);
        second.value = bitsB;
        second.timeBits = valueB;
        second.unkC = *(volatile const s32 *)(source + 0xC);
        f32 time10B = *(volatile const f32 *)(source + 0x10);
        second.time10 = time10B;
        second.unk14 = *(volatile const s32 *)(source + 0x14);
        second.unk18 = *(volatile const s32 *)(source + 0x18);
        second.unk1C = *(volatile const s32 *)(source + 0x1C);
        *(f32 *)((u8 *)&second + 8) += step * (f32)i;
        hudSetEntryText(&second, lbl_8055CE70, item);
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
/* Build the two text-entry widgets of the "Advanced" debug view: each is created by the debug manager's factory method from a label string, then filled in by formatDebugTextEntry from a format string. */ extern "C" void setupAdvancedDebugView(void) {
    /* Configure two UI elements via the global manager using offsets from a string/data base. */
    class Dummy_802B69FC {
    public:
        virtual void m0();
        virtual Dummy_802B69FC *m1(void *);
    };
    char *textBase = lbl_8034A598;
    Dummy_802B69FC *manager = (Dummy_802B69FC *)gDebugHandler;

    manager = manager->m1(textBase + 0x134);
    formatDebugTextEntry(manager, textBase + 0x244);
    manager = (Dummy_802B69FC *)gDebugHandler;
    manager = manager->m1(textBase + 0x160);
    formatDebugTextEntry(manager, textBase + 0x258);
}
#pragma cplusplus reset

#pragma push
#pragma small_data off
/* Returns the texture folder path prefix for a debug view mode:
 * 2="brush\", 3="roadbrush\", 5="excavate\", 4/default="" (used with "%s*.tga"). */
s32 getDebugTextureFolder(s32 viewMode) {
#define kBrushPath lbl_8055CE78
#define kRoadBrushPath lbl_8034A808
#define kExcavatePath lbl_8034A814
#define kEmptyPath lbl_8055CE80
    switch (viewMode) {
    case 2:
        return (s32)&kBrushPath;
    case 3:
        return (s32)&kRoadBrushPath;
    case 5:
        return (s32)&kExcavatePath;
    default:
    case 4:
        return (s32)&kEmptyPath;
    }
#undef kBrushPath
#undef kRoadBrushPath
#undef kExcavatePath
#undef kEmptyPath
}
#pragma pop
extern float gDebugTextureRefreshTimer;
extern s32 getDebugTextureFolder(s32);
extern void *loadSimpleTga(void *);
extern void freeSimpleTgaBuffer(void);
extern s32 FileFindFirst(void *, void *, s32);
extern s32 fileFindNext(s32, void *, s32);
extern void FileFind_Close(s32);
extern char *strchr(char *, int);
extern const char lbl_8055CE88[];
extern const char lbl_8055CE90[];
extern const char lbl_8055CE98[];
__declspec(section ".sdata") extern const char lbl_8055CE88[];
__declspec(section ".sdata") extern const char lbl_8055CE90[];
__declspec(section ".sdata") extern const char lbl_8055CE98[];
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma small_data off
#pragma use_lmw_stmw off
void rescanBrushFolder(void) {
    struct Texture { u32 width; u32 height; u32 *pixels; };
    struct Entry { char name[0x20]; u32 width; u32 height; u8 pixels[1]; };
    struct Scratch { char path[0x20]; char formatBuffer[0x40]; char imageBuffer[0x40]; } scratch;
    float seconds;
    s32 val;
    s32 below;
    s32 result;
    s32 folder;
    s32 index;
    u32 x;
    u32 column;
    u32 height;
    u32 width;
    u32 color;
    u32 component;
    u32 pixel;
    s32 exists;
    char *entryName;
    struct Entry *entry;
    struct Texture *texture;
    char c;
    char c2;

    val = KERNEL_GetTimeMs();
    seconds = (float)val / gMsPerSecond;
    below = seconds - *(float *)((u8 *)&gDebugTextureRefreshTimer + 4) < gDebugTextureRefreshTimer;
    if (below)
        return;

    val = KERNEL_GetTimeMs();
    seconds = (float)val / 1000.0f;
    ((s32 *)&gBrushList)[1] = 0;
    *(float *)((u8 *)&gDebugTextureRefreshTimer) = seconds;
    folder = getDebugTextureFolder(gDebugViewMode);
    ((s32 (*)(char *, s32, const char *, ...))boundedSprintf)(scratch.imageBuffer, 0x40, lbl_8055CE88, folder);
    result = FileFindFirst(scratch.imageBuffer, scratch.path, 0x20);
    if ((u32)result + 0x10000U != 0xFFFFU) {
        register const char *suffix = lbl_8055CE98;
        do {
            {
                s8 *__run_lbl_804BE7D8 = (s8 *) &gBrushList;
                index = ((s32 *)__run_lbl_804BE7D8)[1];
                entry = (struct Entry *)(*(u32 *)__run_lbl_804BE7D8 + index * 0x128);
                ((s32 *)__run_lbl_804BE7D8)[1] = index + 1;
            }
            {
                s32 remaining = 0x20;
                char *dst = entry->name;
                char *src = scratch.path;
                goto copy;
                dec:
                if (--remaining <= 0) {
                    dst[-1] = 0;
                    goto done;
                }
                copy:
                c = *src++;
                *dst++ = c;
                if ((signed char)c != 0)
                    goto dec;
                done:;
            }
            if (strchr(entry->name, '.') != 0)
                *strchr(entry->name, '.') = 0;
            entry->height = 0;
            entry->width = 0;
            exists = isSaveStateClear();
            if ((u8)exists == 0) clearHeapVerboseFlag();
            ((s32 (*)(char *, s32, const char *, ...))boundedSprintf)(scratch.formatBuffer, 0x40, lbl_8055CE90, folder, scratch.path);
            texture = (struct Texture *)loadSimpleTga(scratch.formatBuffer);
            if (texture != 0) {
                width = texture->width;
                entry->width = width;
                height = texture->height;
                entry->height = height;
                if ((u32)(width * height) > 0x100U) {
                    width = width > 0x10U ? 0x10 : width;
                    entry->width = width;
                    entry->height = entry->height > 0x10U ? 0x10 : entry->height;
                }
                {
                    u32 byteOffset;
                    for (x = 0, byteOffset = 0; x < entry->width; x++, byteOffset += 4) {
                        for (column = 0; column < entry->height; column++) {
                            pixel = *(u32 *)((u8 *)texture->pixels + byteOffset +
                                ((texture->height - 1 - column) * texture->width * 4));
                            color = (pixel >> 8) & 0xFF;
                            component = pixel & 0xFF;
                            if (component > color) color = component;
                            component = (pixel >> 16) & 0xFF;
                            if (component > color) color = component;
                            component = pixel >> 24;
                            if (component > color) color = component;
                            entry->pixels[x + column * entry->width] = (u8)color;
                        }
                    }
                }
                freeSimpleTgaBuffer();
            }
            if ((u8)exists == 0) setHeapVerboseFlag();
            if (entry->width == 0) {
                s32 remaining = 0x20;
                entryName = entry->name;
                while ((signed char)*entryName != 0) {
                    remaining--;
                    entryName++;
                }
                if (remaining > 0) {
                    const char *src = suffix;
                    goto copy2;
                    dec2:
                    if (--remaining <= 0) {
                        entryName[-1] = 0;
                        goto done2;
                    }
                    copy2:
                    c2 = *src++;
                    *entryName++ = c2;
                    if ((signed char)c2 != 0)
                        goto dec2;
                    done2:;
                }
            }
        } while ((((s32 *)&gBrushList)[1] + 1 <= ((s32 *)&gBrushList)[2]) &&
                 fileFindNext(result, scratch.path, 0x20) != 0);
        FileFind_Close(result);
    }
}
#pragma pop
__declspec(section ".sdata") extern s32 gDebugBlockScale;
/* Debug terrain viewer bounds check: 1 when either mapped coordinate lies outside [-0x200, 0x200], 0 when both are inside. */ s32 isDebugCoordOutOfRange(s32 xCoord, s32 yCoord) {
    /* Return 1 if either coordinate lies outside [-0x200, 0x200], else 0. */
    s32 outOfRange = 0;
    if ((xCoord < -0x200) || (xCoord > 0x200) || (yCoord < -0x200) || (yCoord > 0x200))
        outOfRange = 1;
    return outOfRange;
}

/* Return the debug-view cell step for the current view mode: 2->2, 3->4, 5->1, otherwise 0. */ s32 getDebugViewScale(void) {
    /* Return a scale/step value based on gDebugViewMode (view mode): 2->2, 3->4,
       5->1, 4 or any other value -> 0. */
    switch (gDebugViewMode) {
    case 2: return 2;
    case 3: return 4;
    case 5: return 1;
    default:
    case 4: return 0;
    }
}

s32 getDebugViewScale(void);
#pragma push
#pragma scheduling on
/* Maps cell `index` within `count` to a debug-view coordinate: base offset by (index - count/2) scaled by getDebugViewScale(). */ s16 cellIndexToDebugCoord(s32 base, s32 index, u32 count) {
    /* Compute a 16-bit position: offset `base` by (index - count/2) scaled by getDebugViewScale(). */
    return (s16)(base + ((index - (count >> 1)) * (s16)getDebugViewScale()));
}

/* Map cell `index` of `count` to a debug-view coordinate: `base` shifted by (index - count/2) * getDebugViewScale(), truncated to 16 bits. */ s16 cellIndexToDebugCoord2(s32 baseCoord, s32 cellIndex, u32 cellCount) {
    /* Compute a signed 16-bit offset position: center by half the count (>> 1),
     * scale the index delta by getDebugViewScale(), and add to base. */
    return (s16)(baseCoord + ((cellIndex - (cellCount >> 1)) * (s16)getDebugViewScale()));
}

extern void noopTerrainDebugViewerOpen();
extern void noopTerrainDebugViewerClose(void);
/* The terrain viewer's mode-5 overlay, drawn around each brush pass and empty
 * in this build (see applyBrushSample, which reports the sampled cells to it). */
#define beginSampleOverlay noopTerrainDebugViewerOpen /* open it on the area's world corners */
#define endSampleOverlay   noopTerrainDebugViewerClose /* flush it once the pass is done */
#pragma push
#pragma use_lmw_stmw off
void forEachBrushCell(void *arg0, void *arg1, void (*arg2)(s16, s16, u8))
{
  f32 sp[4];
  f32 x;
  f32 y;
  f32 adjusted;
  s32 rounded;
  s16 xBase;
  s16 yBase;
  u32 scale;
  u32 width;
  u32 height;
  register u32 row;
  register u32 column;
  if ((*((s32 *) (((u8 *) arg1) + 0x20))) != 0)
  {
    x = (*((f32 *) arg0)) / lbl_80564C58;
    if (x < lbl_80564C74)
    {
      adjusted = x - lbl_80564C78;
    }
    else
    {
      adjusted = lbl_80564C78 + x;
    }
    rounded = (s32) adjusted;
    scale = getDebugViewScale() - 1;
    xBase = ((s16) rounded) & (~scale);
    y = (*((f32 *) (((u8 *) arg0) + 8))) / lbl_80564C58;
    if (y < lbl_80564C74)
    {
      adjusted = y - lbl_80564C78;
    }
    else
    {
      adjusted = lbl_80564C78 + y;
    }
    rounded = (s32) adjusted;
    scale = getDebugViewScale() - 1;
    height = gDebugBlockScale * (*((u32 *) (((u8 *) arg1) + 0x24)));
    yBase = ((s16) rounded) & (~scale);
    width = gDebugBlockScale * (*((u32 *) (((u8 *) arg1) + 0x20)));
    if (gDebugViewMode == 5)
    {
      f32 temp = lbl_80564C58 * ((f32) cellIndexToDebugCoord2(yBase, 0, height));
      f32 raw = (f32) cellIndexToDebugCoord(xBase, 0, width);
      sp[2] = lbl_80564C58 * raw;
      sp[3] = temp;
      temp = lbl_80564C58 * ((f32) cellIndexToDebugCoord2(yBase, height - 1, height));
      raw = (f32) cellIndexToDebugCoord(xBase, width - 1, width);
      sp[1] = temp;
      sp[0] = lbl_80564C58 * raw;
      noopTerrainDebugViewerOpen(&sp[2], &sp[0], raw);
    }
    for (row = 0; row < width; row++)
    {
      for (column = 0; column < height; column++)
      {
        s16 xCoord = cellIndexToDebugCoord(xBase, row, width);
        s16 yCoord = cellIndexToDebugCoord(yBase, column, height);
        if (isDebugCoordOutOfRange(xCoord, yCoord) == 0)
        {
          u32 remX;
          u32 remY;
          u32 blockX;
          u32 blockY;
          s32 pixel;
          u32 scale = gDebugBlockScale;
          blockX = row / scale;
          blockY = column / scale;
          remY = column - (blockY * scale);
          remX = (row ^ 0) - (scale * blockX);
          if ((remX != 0) || (remY != 0))
          {
            u32 imageWidth = *((u32 *) (((u8 *) arg1) + 0x20));
            u32 nextX = imageWidth - 1;
            u32 x1 = blockX + 1;
            u32 nextY;
            u32 y1;
            u32 nextRowOffset;
            u32 rowOffset;
            if (x1 < nextX)
            {
              nextX = x1;
            }
            nextY = (*((u32 *) (((u8 *) arg1) + 0x24))) - 1;
            y1 = blockY + 1;
            if (y1 < nextY)
            {
              if (lbl_80564C58 || arg1)
              {
                nextY = y1;
              }
              else
              {
                nextY = y1;
              }
            }
            rowOffset = imageWidth * blockY;
            nextY = nextY * imageWidth;
            {
              f32 fx = ((f32) remX) / ((f32) scale);
              u32 c00 = *(((((u8 *) arg1) + 0x28) + blockX) + rowOffset);
              u32 c10 = (0, *(((((u8 *) arg1) + 0x28) + nextX) + rowOffset));
              int c01 = *(((((u8 *) arg1) + 0x28) + blockX) + nextY);
              u32 c11 = *(((((u8 *) arg1) + 0x28) + nextX) + nextY);
              f32 top = ((f32) c00) + (fx * (((f32) c10) - ((f32) c00)));
              f32 bottom = ((f32) c01) + (fx * (((f32) c11) - ((f32) c01)));
              pixel = (s32) (top + ((((f32) remY) / ((f32) scale)) * (bottom - top)));
            }
          }
          else
          {
            u32 imageWidth = *((u32 *) (((u8 *) arg1) + 0x20));
            pixel = *(((((u8 *) arg1) + 0x28) + blockX) + (blockY * imageWidth));
          }
          arg2(xCoord, yCoord, (u8) pixel);
        }
      }

    }

    if (gDebugViewMode == 5)
    {
      noopTerrainDebugViewerClose();
    }
  }
}
#undef beginSampleOverlay
#undef endSampleOverlay
#pragma scheduling invalid_target
s32 drawTerrainMarker(s16 gridX, s16 gridY, s32 alpha, s32 rgb, f32 heightOffset) {
    /* Draw the debug marker of grid cell (gridX, gridY): a beam standing on the
     * ground and reaching heightOffset world units above it. alpha/rgb pack the
     * beam colour (alpha 0 means "use the dim default"); the beam width follows
     * the current debug-view cell step, set by getDebugViewScale(). */
    extern const float lbl_80564C88;
    extern s32 drawSolidBeam(void *, void *, s32, f32);
    struct { f32 x, y, z; } tip, foot;
    f32 groundHeight;
    f32 beamWidth;
    s16 cellStep;

    tip.x = lbl_80564C88 + (f32)gridX * lbl_80564C58;
    tip.y = 0.0f;
    tip.z = lbl_80564C88 + (f32)gridY * lbl_80564C58;
    groundHeight = 0.5f + getGroundHeightAndNormal(0, tip.x, tip.z);
    tip.y = groundHeight;
    foot = tip;
    tip.y = groundHeight + heightOffset;

    cellStep = (s16)getDebugViewScale();
    beamWidth = lbl_80564C88 * (f32)cellStep;

    if (alpha == 0) {
        rgb = (s32)0xFF000000u;
        alpha = 0x20;
    }
    return drawSolidBeam(&tip, &foot, ((u32)rgb & 0xFFFFFFu) | ((u32)alpha << 24), beamWidth);
}
extern float lbl_80564C8C;
extern double lbl_80564C80;
extern float lbl_80564C90;
extern float lbl_80564C94;
extern s32 paintWaterLayer();
extern void drawDebugWorldPoint();
extern s32 plotRoadOpacityPixel();
extern s32 drawTerrainMarker(s16, s16, s32, s32, float);
/* Render callback: draw a terrain-debug marker at grid cell (x, y) with the default height offset (lbl_80564C8C). */ void drawTerrainMarkerCallback(s16 x, s16 y, s32 value) {
    /* Render callback: draw a terrain-debug marker at grid cell (x, y) with the default 0.2 scale. */
    drawTerrainMarker(x, y, value, -1, lbl_80564C8C);
}

extern s16 gTerrainDirtyBounds[4];
extern s32 updateGridCellLod(s16, s16, s16);
#pragma use_lmw_stmw off
/* Subdivide the world grid at increasing block sizes (4..64) and submit any
 * block overlapping the current bounds in gTerrainDirtyBounds for rebuild when the
 * debug view mode is 2. */
void rebuildDirtyTerrainBlocks(void) {
    s32 endX, endY, xMinusSize, start, step;
    s16 size, x, y;

    if (gDebugViewMode != 2)
        return;
    for (size = 4; size <= 0x40; size *= 2) {
        start = size - 0x200;
        x = (s16)start;
        endX = x + size;
        step = size * 2;
        while (x < 0x200) {
            y = (s16)start;
            endY = y + size;
            xMinusSize = x - size;
            while (y < 0x200) {
                if (xMinusSize <= gTerrainDirtyBounds[1] &&
                    endX >= gTerrainDirtyBounds[0] &&
                    y - size <= gTerrainDirtyBounds[3] &&
                    endY >= gTerrainDirtyBounds[2]) {
                    updateGridCellLod(x, y, size);
                }
                {
                    s32 nextY = y + step;
                    endY += step;
                    y = (s16)nextY;
                }
            }
            {
                s32 nextX = x + step;
                endX += step;
                x = (s16)nextX;
            }
        }
    }
}
#pragma push
#pragma scheduling invalid_target
/* "tedash.val" debug viewer: the brush callback handed to forEachBrushCell(), which
 * walks the terrain grid around the brush and reports each bilinearly sampled
 * byte.  What becomes of the sample depends on the view mode:
 *   2 Material-Map - paint the selected water layer at full strength, blended by
 *     sample/255.  A cell that accepts the paint widens the dirty rectangle the
 *     block rebuild of rebuildDirtyTerrainBlocks() scans; a cell that refuses it gets a red
 *     marker whose alpha is the sample instead.
 *   3 Road-Opacity - plot the sample as one pixel of the road-opacity image.
 *   5 (unnamed mode, grid step 1) - report the sample together with the cell's
 *     world position to a debug-draw hook, an empty stub in this build.
 * Every other mode ignores the sample. */
#define viewMode       gDebugViewMode /* 0 "Objects", 1 "Advanced", 2 "Material-Map", 3 "Road-Opacity" */
#define brushLayer     gSelectedLayer /* water layer the viewer paints, from its drop-down */
#define dirtyBounds    gTerrainDirtyBounds /* s16[4]: minX, maxX, minY, maxY painted since the last rebuild */
#define paintLayer     paintWaterLayer  /* blend a value into one cell of a water layer */
#define drawMarker     drawTerrainMarker  /* draw a terrain marker at a grid cell */
#define plotPixel      plotRoadOpacityPixel  /* write one pixel of the road-opacity image */
#define drawWorldPoint drawDebugWorldPoint  /* debug-draw hook: empty in this build */
#define kSampleFull    lbl_80564C90 /* 255.0f: the sample of a fully applied brush stroke */
#define kMarkerSize    lbl_80564C94 /* 3.0f: size of the marker for a refused cell */
#define kGridStep      lbl_80564C58 /* 2.0f: world units per grid cell */
/* Apply one sampled brush cell according to the current terrain debug-viewer mode. */ void applyBrushSample(s16 x, s16 y, s32 sample) {
    switch (viewMode) {
    case 2:
        if (sample != 0) {
            /* Paint at full strength, blended by how strong the sample is.
             * The cast keeps that blend a float: paintLayer is declared
             * without a prototype above. */
            if (((s32 (*)(s32, s32, s32, s32, f32))paintLayer)(
                    x, y, brushLayer, 0xFF,
                    (f32)(u32)sample / kSampleFull)) {
                dirtyBounds[0] = (dirtyBounds[0] < x) ? dirtyBounds[0] : x;
                dirtyBounds[1] = (dirtyBounds[1] > x) ? dirtyBounds[1] : x;
                dirtyBounds[2] = (dirtyBounds[2] < y) ? dirtyBounds[2] : y;
                dirtyBounds[3] = (dirtyBounds[3] > y) ? dirtyBounds[3] : y;
            } else {
                drawMarker(x, y, sample, (s32)0xFFFF0000, kMarkerSize);
            }
        }
        break;
    case 3:
        /* Called through a prototype-less declaration, so the pixel writer
         * reads x, y and the sample from the registers they arrived in. */
        plotPixel();
        break;
    case 5:
    {
        f32 worldX = (f32)x * kGridStep;
        f32 worldY = (f32)y * kGridStep;
        drawWorldPoint(sample, worldX, worldY);
    }
        break;
    }
}
#undef viewMode
#undef brushLayer
#undef dirtyBounds
#undef paintLayer
#undef drawMarker
#undef plotPixel
#undef drawWorldPoint
#undef kSampleFull
#undef kMarkerSize
#undef kGridStep
#pragma pop
extern float gTerrainRebuildTimer[];
#pragma small_data on
__declspec(section ".sdata") extern float gTerrainRebuildTimer[];
#pragma small_data on
#pragma small_data off
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Return 1 and update the stored timer once the elapsed seconds since the
 * previous timestamp exceeds the configured threshold; otherwise return 0. */
/* Return 1 and record the current time once at least gTerrainRebuildTimer[1] seconds passed since gTerrainRebuildTimer[0]; otherwise 0. Rate-limits the terrain dirty-rebuild. */ s32 terrainRebuildTimerExpired(void) {
    s32 triggered = 0;
    f32 nowSeconds = (f32)KERNEL_GetTimeMs() / gMsPerSecond;
    s32 intervalNotElapsed = nowSeconds - gTerrainRebuildTimer[1] < gTerrainRebuildTimer[0];

    if (!intervalNotElapsed) {
        f32 currentSeconds = (f32)KERNEL_GetTimeMs() / gMsPerSecond;
        triggered = 1;
        gTerrainRebuildTimer[0] = currentSeconds;
    }
    return triggered;
}

#pragma push
#pragma opt_propagation off
/* Per-frame terrain brush step of the "tedash.val" debug viewer (view modes 2/3, called from updateDebugViewer):
 * probes the ground under the cursor with a screen ray (probeGroundFromScreenRay), then -- when the apply button
 * (unk0[3] bit 1) is pressed on a fresh edge or held (gBrushActivePrevFrame tracks the previous frame) and the
 * rebuild timer has expired -- marks the whole world dirty, applies the selected brush through applyBrushSample
 * and rebuilds the dirty terrain blocks.  Otherwise, when button bit 2 is not set, it only previews the brush
 * with drawTerrainMarkerCallback. */
void updateTerrainBrush(void) {
    f32 cursorPos[3];
    s32 applyHeldPrevFrame = gBrushActivePrevFrame;

    gBrushActivePrevFrame = 0;
    if (((DebugViewerInputState *)&gDebugInputState)->str2[0] != 0)
        return;
    if (gSelectedBrush < 0)
        return;
    if (gSelectedBrush >= ((s32 *)&gBrushList)[1])
        return;
    if (probeGroundFromScreenRay(cursorPos, 0, 0, DrawList_getCurrentMatrix(),
                    ((DebugViewerInputState *)&gDebugInputState)->unk0[1],
                    ((DebugViewerInputState *)&gDebugInputState)->unk0[2]) == 0)
        return;

    if ((((DebugViewerInputState *)&gDebugInputState)->unk0[3] & 1) && (gDebugInputState[0] == 0 || applyHeldPrevFrame != 0)) {
        gBrushActivePrevFrame = 1;
        if (((s32 (*)(void *))terrainRebuildTimerExpired)(cursorPos) == 0)
            return;
        gTerrainDirtyBounds[0] = 0x400;
        gTerrainDirtyBounds[2] = 0x400;
        gTerrainDirtyBounds[3] = -0x400;
        gTerrainDirtyBounds[1] = -0x400;
        forEachBrushCell(cursorPos,
                    (u8 *)(gBrushList + gSelectedBrush * 0x128),
                    (void (*)(s16, s16, u8))applyBrushSample);
        rebuildDirtyTerrainBlocks();
    } else if ((((DebugViewerInputState *)&gDebugInputState)->unk0[3] & 2) == 0) {
        forEachBrushCell(cursorPos,
                    (u8 *)(gBrushList + gSelectedBrush * 0x128),
                    (void (*)(s16, s16, u8))drawTerrainMarkerCallback);
    }
}
#pragma pop
extern s32 isNoDebugObjectSelected(void);
#pragma cplusplus on
/* Build the two text entries of a Save debug panel: create a widget from the format at base+0x144 filled with the panel title, then one from base+0x150 filled with the object-mode status string (base+0x288 when the selected-object index is the sentinel, else base+0x294). */ extern "C" void buildSavePanelTextEntries(void *titleText) {
    class Dummy {
    public:
        virtual void v0();
        virtual void *call(const char *);
    };
    register void *saved = titleText;
    register char *base = lbl_8034A598;
    Dummy *obj = (Dummy *)gDebugHandler;
    void *result = obj->call(base + 0x144);
    formatDebugTextEntry(result, (const char *)saved);
    s32 flag = isNoDebugObjectSelected();
    char *selection = base + 0x294;
    if (flag) {
        selection = base + 0x288;
    }
    obj = (Dummy *)gDebugHandler;
    result = obj->call(base + 0x150);
    formatDebugTextEntry(result, selection);
}

#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void setupBrushColumn(void) {
    /* Refresh the brush column of the "tedash.val" debug panel.
     *
     * gDebugHandler is the panel root; virtual +0x04 looks a pane up by name and
     * +0x0C looks a data object up by name.  Used here:
     *   "matmap_col" - object whose +0x14 float is one row's vertical step
     *   kBrushColumn - the column whose own 0x20-byte row is the template that
     *                  formatDebugTextEntry()/hudSetEntryText() write each line into
     *   kBrushDropdown - the drop-down whose caption is set to "Brushes"
     * gBrushList is the brush list { entries; count; capacity }; every entry is
     * 0x128 bytes and starts with the file name rescanBrushFolder() read off disk.
     * gBrushRefreshWindow is a pair of seconds: [1] a base stamp and [0] the reference
     * time restartBrushRefreshTimer() stores.  While (now - [1]) is still under [0] the panel
     * rescans with rescanBrushFolder() and lists every brush of the current folder
     * ("kRowFormat" plus the entry name), each pushed down one more row step --
     * or the "none" text when the folder has none.  Past that window only the
     * brush the drop-down selected (gSelectedBrush) is shown. */
    class DebugUi {
    public:
        virtual void v0();
        virtual void *findPane(const char *name);   /* vtable +0x04 */
        virtual void v2();
        virtual void *findObject(const char *name); /* vtable +0x0C */
    };
    typedef struct {                /* a debug text row, copied from the column */
        void *name;                 /* +0x00 row name, matched by formatDebugTextEntry */
        s32 value;                  /* +0x04 */
        s32 unk8;                   /* +0x08 f32 row position */
        s32 unkC;                   /* +0x0C */
        f32 time;                   /* +0x10 */
        s32 unk14;                  /* +0x14 */
        s32 unk18;                  /* +0x18 text colour, set by formatDebugTextEntry */
        s32 unk1C;                  /* +0x1C */
    } DebugRow;

#define kMatmapCol      (base + 0x2A0) /* "matmap_col": +0x14 is one row's step */
#define kBrushColumn    (base + 0x2AC) /* column holding the row template */
#define kBrushDropdown  (base + 0xC8)  /* drop-down relabelled "Brushes" */
#define kRowFormat      (base + 0x2B8) /* "%d" label put on each row */
#define kNoBrushes      (base + 0x2C4) /* shown when the list is empty */
#define kNoSelection    (base + 0x2D0) /* shown when the index is out of range */
#define kBrushesCaption lbl_8055CEA8   /* "Brushes" */
#define kFormatS        lbl_8055CE70   /* "%s" */
#define kPanelRoot      gDebugHandler   /* the "tedash.val" debug panel */
#define kBrushList      gBrushList   /* { entries; count; capacity }, 0x128 each */
#define kSelectedBrush  gSelectedBrush   /* brush picked from the drop-down */
#define kRefSeconds     gBrushRefreshWindow   /* reference time, restartBrushRefreshTimer() */
#define kBaseSeconds    ((f32 *)&gBrushRefreshWindow)[1] /* base stamp */
#define kMsPerSecond    gMsPerSecond   /* 1000.0f */

    char *base = lbl_8034A598;
    s32 entryByteOffset;
    s32 brushIndex;
    s32 loadedBrushCount;
    DebugUi *uiRoot = (DebugUi *)kPanelRoot;
    void *object;
    volatile const u8 *sourceRowBytes;
    f32 rowStep;
    f32 elapsedSeconds;
    s32 withinRefreshWindow;
    s32 rowYBits;
    s32 rowValue;
    s32 selectedIndex;
    void *selectedEntry;
    DebugRow row;
    char rowLabel[0x20];

    object = uiRoot->findObject(kMatmapCol);
    rowStep = *(f32 *)((u8 *)object + 0x14);
    uiRoot = (DebugUi *)kPanelRoot;
    object = uiRoot->findPane(kBrushColumn);
    sourceRowBytes = (volatile const u8 *)object;
    row.name = *(void * volatile *)(sourceRowBytes + 0);
    rowValue = *(volatile const s32 *)(sourceRowBytes + 4);
    rowYBits = *(volatile const s32 *)(sourceRowBytes + 8);
    row.value = rowValue;
    row.unk8 = rowYBits;
    row.unkC = *(volatile const s32 *)(sourceRowBytes + 0xC);
    row.time = *(volatile const f32 *)(sourceRowBytes + 0x10);
    row.unk14 = *(volatile const s32 *)(sourceRowBytes + 0x14);
    row.unk18 = *(volatile const s32 *)(sourceRowBytes + 0x18);
    row.unk1C = *(volatile const s32 *)(sourceRowBytes + 0x1C);
    uiRoot = (DebugUi *)kPanelRoot;
    object = uiRoot->findPane(kBrushDropdown);
    formatDebugTextEntry(object, kBrushesCaption);
    elapsedSeconds = (f32)KERNEL_GetTimeMs() / kMsPerSecond -
              kBaseSeconds;
    withinRefreshWindow = elapsedSeconds < kRefSeconds;
    if (withinRefreshWindow != 0) {
        /* Still inside the window: rescan, then list every brush of the folder. */
        rescanBrushFolder();
        loadedBrushCount = ((s32 *)&kBrushList)[1];
        if (loadedBrushCount > 0) {
            brushIndex = 0;
            entryByteOffset = 0;
            while (brushIndex < ((s32 *)&kBrushList)[1]) {
                ((void (*)(char *, s32, const char *, ...))boundedSprintf)(
                    rowLabel, 0x20, kRowFormat, brushIndex);
                row.name = rowLabel;
                formatDebugTextEntry(&row, kFormatS,
                            (void *)(*(u32 *)&kBrushList + entryByteOffset));
                *(f32 *)((u8 *)&row + 8) += rowStep;
                entryByteOffset += 0x128;
                brushIndex++;
            }
        } else {
            hudSetEntryText(&row, kNoBrushes);
        }
    } else {
        /* Settled: only the brush the drop-down selected. */
        selectedIndex = kSelectedBrush;
        selectedEntry = kNoSelection;
        if (selectedIndex >= 0 && selectedIndex < *(s32 *)((u8 *)&kBrushList + 4)) {
            selectedEntry = (void *)(*(u32 *)&kBrushList + selectedIndex * 0x128);
        }
        hudSetEntryText(&row, kFormatS, selectedEntry);
    }

#undef kMatmapCol
#undef kBrushColumn
#undef kBrushDropdown
#undef kRowFormat
#undef kNoBrushes
#undef kNoSelection
#undef kBrushesCaption
#undef kFormatS
#undef kPanelRoot
#undef kBrushList
#undef kSelectedBrush
#undef kRefSeconds
#undef kBaseSeconds
#undef kMsPerSecond
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

extern "C" s32 getWaterLayerCount(s32);
extern "C" s32 getWaterLayerName(s32, s32);
__declspec(section ".sdata") extern const char lbl_8055CEB0[];
/* Debug overlay: rebuild the water-layer list in the "tedash.val" debug panel.
 *
 * gDebugHandler is the panel root; virtual +0x04 looks a pane up by name and
 * +0x0C looks a data object up by name.  Used here:
 *   "matmap_col"   - object whose +0x14 float is one row's vertical step
 *   "layer_dropdown" - the drop-down whose caption is set to "Layers"
 *   "layer_col"    - the column whose own 0x20-byte row is the template that
 *                    formatDebugTextEntry()/hudSetEntryText() write each line into
 * sRefSeconds is a pair of seconds: [1] a base stamp and [0] the reference
 * time stampReferenceTime() stores.  While (now - [1]) is still under [0] the panel
 * lists every water layer of the current entry ("layer:%d" plus the name
 * getWaterLayerName() answers), each pushed down one more row step -- or "No Layers"
 * when the entry has none.  Past that window only the selected layer
 * (gSelectedLayer) is shown. */
s32 rebuildDebugWaterLayerList(void) {
    class DebugUi {
    public:
        virtual void v0();
        virtual void *findPane(const char *name);   /* vtable +0x04 */
        virtual void v2();
        virtual void *findObject(const char *name); /* vtable +0x0C */
    };
    typedef struct {                /* a debug text row, copied from the column */
        void *name;                 /* +0x00 row name, matched by formatDebugTextEntry */
        s32 value;                  /* +0x04 */
        s32 unk8;                   /* +0x08 f32 row position */
        s32 unkC;                   /* +0x0C */
        f32 time;                   /* +0x10 */
        s32 unk14;                  /* +0x14 */
        s32 unk18;                  /* +0x18 text colour, set by formatDebugTextEntry */
        s32 unk1C;                  /* +0x1C */
    } DebugRow;

#define kLayerDropdown (base + 0xB8)   /* "layer_dropdown" */
#define kMatmapCol     (base + 0x2A0)  /* "matmap_col" */
#define kLayerCol      (base + 0x2DC)  /* "layer_col" */
#define kLayerFormat   (base + 0x2E8)  /* "layer:%d" */
#define kNoLayers      (base + 0x2F4)  /* "No Layers" */
#define kLayersCaption lbl_8055CEB0    /* "Layers" */
#define kFormatS       lbl_8055CE70    /* "%s" */
#define kPanelRoot     gDebugHandler    /* the "tedash.val" debug panel */
#define kSelectedLayer gSelectedLayer    /* layer picked from the drop-down */
#define kRefSeconds    sRefSeconds    /* reference time, stampReferenceTime() */
#define kBaseSeconds   ((f32 *)&sRefSeconds)[1] /* base stamp */
#define kMsPerSecond   gMsPerSecond    /* 1000.0f */

    char *base;
    DebugUi *uiRoot;
    void *object;
    const u8 *rowBytes;
    f32 rowStep;
    f32 elapsedSeconds;
    s32 inWindow;
    s32 layerSet;
    s32 layerCount;
    s32 i;
    s32 rowBits;
    s32 rowValue;
    DebugRow row;
    char label[0x20];

    base = lbl_8034A598;
    uiRoot = (DebugUi *)kPanelRoot;
    object = uiRoot->findObject(kMatmapCol);
    rowStep = *(f32 *)((u8 *)object + 0x14);
    uiRoot = (DebugUi *)kPanelRoot;
    object = uiRoot->findPane(kLayerDropdown);
    formatDebugTextEntry(object, kLayersCaption);
    uiRoot = (DebugUi *)kPanelRoot;
    object = uiRoot->findPane(kLayerCol);
    rowBytes = (const u8 *)object;
    row.name = *(void **)(rowBytes + 0);
    rowValue = *(volatile s32 *)(rowBytes + 4);
    rowBits = *(volatile s32 *)(rowBytes + 8);
    row.value = rowValue; row.unk8 = rowBits;
    row.unkC = *(s32 *)(rowBytes + 0xC);
    row.time = *(f32 *)(rowBytes + 0x10);
    row.unk14 = *(s32 *)(rowBytes + 0x14);
    row.unk18 = *(s32 *)(rowBytes + 0x18);
    row.unk1C = *(s32 *)(rowBytes + 0x1C);
    elapsedSeconds = (f32)KERNEL_GetTimeMs() / kMsPerSecond - kBaseSeconds;
    inWindow = elapsedSeconds < kRefSeconds;
    if (inWindow != 0) {
        /* Still inside the window: list every water layer of this entry. */
        void *entry = ((void *(*)(void))getCurrentMaterialSet)();
        layerSet = *(s32 *)((u8 *)entry + 4);
        layerCount = getWaterLayerCount(layerSet);
        if (layerCount > 0) {
            i = 0;
            while (i < getWaterLayerCount(layerSet)) {
                ((void (*)(void *, s32, const char *, ...))boundedSprintf)(label, 0x20, kLayerFormat, i);
                row.name = label;
                formatDebugTextEntry(&row, kFormatS, getWaterLayerName(layerSet, i));
                *(f32 *)((u8 *)&row + 8) += rowStep;
                i++;
            }
        } else { hudSetEntryText(&row, kNoLayers); }
    } else {
        /* Settled: only the layer the drop-down selected. */
        void *entry = ((void *(*)(void))getCurrentMaterialSet)();
        hudSetEntryText(&row, kFormatS, getWaterLayerName(*(s32 *)((u8 *)entry + 4), kSelectedLayer));
    }

#undef kLayerDropdown
#undef kMatmapCol
#undef kLayerCol
#undef kLayerFormat
#undef kNoLayers
#undef kLayersCaption
#undef kFormatS
#undef kPanelRoot
#undef kSelectedLayer
#undef kRefSeconds
#undef kBaseSeconds
#undef kMsPerSecond
}

#pragma cplusplus reset

extern void sSaveRoadOpacityPanelTitle(void);
void buildSavePanelTextEntries(void *);
void setupBrushColumn(void);
/* Build the debug viewer's mode-3 "Save Road-Opacity Map" panel each frame: wire the save control, then set up the brush column. */ void setupSaveRoadOpacityDebugPanel(void) {
    /* Build the "Save Road-Opacity Map" debug panel: wire the save control, then set up the record list. */
    buildSavePanelTextEntries(sSaveRoadOpacityPanelTitle);
    setupBrushColumn();
}

/* Builds the debug viewer's mode-2 "Material-Map" panel each frame: wire the Save-Material-Maps control, then set up the brush column and the water-layer list. */ void setupMaterialMapDebugPanel(void) {
    /* Build the "tedash.val" debug panel: wire the Save-Material-Maps control, then set up the brush and layer columns. */
    buildSavePanelTextEntries(lbl_8034A8B0);
    setupBrushColumn();
    rebuildDebugWaterLayerList();
}

#pragma cplusplus on
/* Build the debug viewer's mode-0 "tweakers" panel: layer status (Smooth/Clumpy), the two column headers, and the selected object's tweaker records with a per-row color step. */ extern "C" void setupTweakerDebugPanel(void) {
    class Dummy {
    public:
        virtual void v0();
        virtual void *call(const char *);
        virtual void v2();
        virtual void *get(const char *);
    };
    s32 tweakerWorkspace[51];
    s32 selected[3];
    u8 *state;
    MenuRenderCopy first, second;
    char name[32];
    MenuRenderCopy line, line2;
    register char *base = lbl_8034A598;
    void *object;
    void *(*lookup)(void *, const char *);
    void *(*get)(void *, const char *);
    const char *status;
    f32 step;
    s32 offset, i;
    s32 *entry;

    if (debugSelectedObjectIndex == 6) {

        formatDebugTextEntry(((Dummy *)gDebugHandler)->call(lbl_8055CE68), base + 0x32C);
        return;
    }
    object = ((void *(*)(void))getCurrentMaterialSet)();
    tweakerWorkspace[0] = (s32)&tweakerWorkspace[3]; tweakerWorkspace[2] = 16; tweakerWorkspace[1] = 0; state = 0;
    getTweakers((s32)tweakerWorkspace, (void **)&state, *(s32 *)((u8 *)object + 8), debugSelectedObjectIndex);
    status = base + 0x338;
    if (*state != 0) status = lbl_8055CEB8;

    formatDebugTextEntry(((Dummy *)gDebugHandler)->call(base + 0x118), lbl_8055CE70, status);

    object = ((Dummy *)gDebugHandler)->call(base + 0x344);
    first.name = *(void **)object;
    ((s32 *)&first)[1] = ((s32 *)object)[1];
    ((s32 *)&first)[2] = ((s32 *)object)[2];
    first.unkC = ((s32 *)object)[3];
    first.unk10 = ((f32 *)object)[4];
    first.unk14 = ((s32 *)object)[5];
    first.unk18 = ((s32 *)object)[6];
    first.unk1C = ((s32 *)object)[7];

    object = ((Dummy *)gDebugHandler)->call(base + 0x354);
    second.name = *(void **)object;
    ((s32 *)&second)[1] = ((s32 *)object)[1];
    ((s32 *)&second)[2] = ((s32 *)object)[2];
    second.unkC = ((s32 *)object)[3];
    second.unk10 = ((f32 *)object)[4];
    second.unk14 = ((s32 *)object)[5];
    second.unk18 = ((s32 *)object)[6];
    second.unk1C = ((s32 *)object)[7];

    step = *(f32 *)((u8 *)((Dummy *)gDebugHandler)->get(base + 0x238) + 0x14);
    i = 0;
    offset = 0;
    for (; i < tweakerWorkspace[1]; ++i) {
        entry = (s32 *)((u8 *)tweakerWorkspace[0] + offset);
        ((void (*)(char *, s32, const char *, ...))(s32 (*)(char *, s32, const char *, s32))boundedSprintf)(name, 32, base + 0x360, i);
        line.pair = first.pair;
        line.unkC = first.unkC;
        line.unk10 = first.unk10;
        line.unk14 = first.unk14;
        line.unk18 = first.unk18;
        line.unk1C = first.unk1C;
        line.name = name;
        *(f32 *)((u8 *)&line + 8) += step * (f32)i;
        formatDebugTextEntry(&line, lbl_8055CE74, **(void ***)(entry + 1));
        line2.pair = second.pair;
        line2.unkC = second.unkC;
        line2.unk10 = second.unk10;
        line2.unk14 = second.unk14;
        line2.unk18 = second.unk18;
        line2.unk1C = second.unk1C;
        line2.name = name;
        *(f32 *)((u8 *)&line2 + 8) += step * (f32)i;
        formatDebugTextEntry(&line2, lbl_8055CE70, (void *)entry[0]);
        offset += 12;
    }
    if (getSelectedDebugEntry(selected)) {
        drawUiStyleFrame((s32)(base + 0x36C));

        drawEntryText(((Dummy *)gDebugHandler)->call(base + 0x378));
        setUiText(gDebugHandler, base + 0x384, lbl_8055CE70, selected[0]);

        formatDebugTextEntry(((Dummy *)gDebugHandler)->call(base + 0x390), lbl_8055CEC0, ((f32 *)selected[2])[0]);

        formatDebugTextEntry(((Dummy *)gDebugHandler)->call(base + 0x3A0), lbl_8055CEC0, ((f32 *)selected[2])[1]);
    }

    formatDebugTextEntry(((Dummy *)gDebugHandler)->call(lbl_8055CE68), base + 0x3B0, debugSelectedObjectIndex + 1);
    tweakerWorkspace[0] = 0;
    tweakerWorkspace[1] = 0;
    tweakerWorkspace[2] = 0;
}
#pragma cplusplus reset
#pragma opt_common_subs off
/* Drag action for the debug viewer's "object:" tag: moves the tagged object's tweaker
 * value (record field +0) by dragDelta/2, clamped to 0..128 (0x80); when it changes,
 * rebuilds the material set's layer spawn lists and refreshes the skagbag field cache.
 * Returns 1 when the value changed. */
s32 adjustObjectTweakerValue(s32 dragDelta, s32 dragText) {
    /* getTweakers output workspace: list pointer, count, capacity, inline record buffer. */
    struct TweakerList {
        u8 *items;
        s32 count;
        s32 capacity;
        s32 entries[51];
    } list;
    s32 *materialSet;
    s32 changed = 0;
    
    s32 oldValue;
    s32 newValue;
    s32 *tweaker;
    s32 clamped;   /* first the tagged record index, then the value clamped to >= 0 */
    s32 storedValue;

    clamped = parseObjectPropertyInt(dragText);
    materialSet = ((s32 *(*)(void))getCurrentMaterialSet)();
    list.items = (u8 *)list.entries;
    list.capacity = 0x10;
    list.count = 0;
    ((void (*)(void *, s32, s32, s32))getTweakers)(&list.items, 0, materialSet[2], debugSelectedObjectIndex);

    tweaker = *(s32 **)(list.items + clamped * 0xC + 4);
    oldValue = *tweaker;
    newValue = oldValue + dragDelta / 2;
    clamped = newValue > 0 ? newValue : 0;
    if (oldValue != (clamped < 0x80 ? clamped : 0x80)) {
        storedValue = newValue > 0 ? newValue : 0;
        *tweaker = storedValue < 0x80 ? storedValue : 0x80;
        rebuildLayerSpawnLists(materialSet[2]);
        refreshSkagbagFieldCache(materialSet[2]);
        changed = 1;
    }

    list.items = 0;
    list.count = 0;
    list.capacity = 0;
    return changed;
}
#pragma opt_common_subs reset
#pragma scheduling on
/* Convert a frame count into a float step: FRAME_STEP (0.05 sec) per frame. */ f32 frameCountToStep(s32 frameCount) {
    // Convert a frame count into a float step, advancing FRAME_STEP (0.05) per frame.
    return FRAME_STEP * (f32)frameCount;
}

extern s32 getSelectedDebugEntry(void *);
extern f32 frameCountToStep(s32);
extern float lbl_80564C9C;
extern s32 sScreenWidth;
extern s32 sScreenHeight;
/* Raise the selected debug entry's lower value by the step for deltaIndex, clamped
 * to be at least the entry's upper value and at least FRAME_STEP (0.05f); store it
 * and mark the entry dirty if it changes, returning whether it changed. */
s32 adjustSelectedDebugLowerValue(s32 deltaIndex) {
    struct { s32 pad[2]; float *values; } result;
    float *values;
    float clampedValue;
    float adjustedValue;
    s32 changed = 0;
    if (getSelectedDebugEntry(&result) != 0) {
        values = result.values;
        clampedValue = values[1];
        adjustedValue = values[0] + frameCountToStep(deltaIndex);
        clampedValue = clampedValue < adjustedValue ? clampedValue : adjustedValue;
        clampedValue = clampedValue > FRAME_STEP ? clampedValue : FRAME_STEP;
        if (clampedValue != values[0]) {
            values[0] = clampedValue;
            changed = 1;
            *(volatile u8 *)((u8 *)result.values + 8) = 1;
        }
    }
    return changed;
}

#pragma processor 750
#pragma scheduling 750
/* Adjust the selected item's upper value by the step for deltaIndex, clamping it
 * between the item's lower value and 10.0f, and mark it dirty if it changes. */
/* Adjust the selected debug entry's value by the step for deltaIndex, clamped between its lower bound and 10.0f; store and mark dirty if it changes, returning whether it changed. */ s32 adjustSelectedDebugValue(s32 deltaIndex) {
    struct Result {
        s32 pad[2];
        float *values;
    } result;
    register f32 lowerBound;
    register f32 clampedValue = 10.0f;
    register float *values;
    register s32 changed;
    f32 adjustedValue;
    changed = 0;
    if (getSelectedDebugEntry(&result) != 0) {
        values = result.values;
        lowerBound = values[0];
        adjustedValue = values[1] + frameCountToStep(deltaIndex);
        clampedValue = (clampedValue < adjustedValue) ? clampedValue : adjustedValue;
        clampedValue = (clampedValue > lowerBound) ? clampedValue : lowerBound;
        if (clampedValue != values[1]) {
            values[1] = clampedValue;
            *(volatile u8 *)((u8 *)result.values + 8) = 1;
            changed = 1;
        }
    }
    return changed;
}
#pragma processor 750
#pragma scheduling reset
void dispatchDebugDragAction(void)
{
      DebugViewerInputState *callbackState;
  Fn802B83CCEntry *entry;
      DebugViewerInputState *state = (DebugViewerInputState *) (&gDebugInputState);
  Fn802B83CCEntry *actionEntry;
  u32 difference;
  u32 i;
  if (state->str1[0] == 0)
  {
    return;
  }
  difference = state->unk0[1] - state->unk54[1];
  if (difference == 0)
  {
    return;
  }
  entry = dragActionTable;
  for (i = 0; i < 3; i++, entry++)
  {
    if ((entry->name == 0) || (strcmp(entry->name, state->str1) != 0))
    {
      if ((entry->predicate == 0) || (entry->predicate(state->str1) == 0))
      {
        continue;
      }
    }
    actionEntry = (Fn802B83CCEntry *) ((volatile void *) (&dragActionTable[i]));
          callbackState = (DebugViewerInputState *) (&gDebugInputState);
          if (actionEntry->action(difference, ((DebugViewerInputState *) (&gDebugInputState))->str1) != 0)
    {
              *((DebugViewerStateHead *) (&callbackState->unk54)) = *((DebugViewerStateHead *) (&gDebugInputState));
    }
    return;
  }
}
/* Rescale the UI state's X and Y fields from the live framebuffer resolution to the fixed 640x480 reference grid. */
/* Rescale the input state's X/Y fields from the live framebuffer resolution to the fixed 640x480 reference grid. */ void scaleDebugInputToReferenceResolution(void *inputState) {
#define REF_WIDTH  0x280
#define REF_HEIGHT 0x1E0
#define CUR_FB_WIDTH  sScreenWidth
#define CUR_FB_HEIGHT sScreenHeight
    *(s32 *)((u8 *)inputState + 4) = (*(s32 *)((u8 *)inputState + 4) * REF_WIDTH) / CUR_FB_WIDTH;
    *(s32 *)((u8 *)inputState + 8) = (*(s32 *)((u8 *)inputState + 8) * REF_HEIGHT) / CUR_FB_HEIGHT;
#undef CUR_FB_HEIGHT
#undef CUR_FB_WIDTH
#undef REF_HEIGHT
#undef REF_WIDTH
}

#pragma scheduling invalid_target
s32 redrawBrushPreview(s32 arg0)
{
    struct Brush {
        u8 unk[0x20];
        u32 width;
        u32 height;
        u8 pixels[0x100];
    } copy;
    u8 *src;
    struct Brush *entry;
    s32 index;
    int x;
    int y;
    u32 a;
    u32 b;
    u32 oldHeight;
    u32 oldWidth;

    if ((u32)(arg0 - 6) > 1U) {
        return;
    }
    index = gSelectedBrush;
    if (index < 0) {
        return;
    }
    if (index >= *(s32 *)((u8 *)&gBrushList + 4)) {
        return;
    }
    entry = *(struct Brush **)&gBrushList + index;
    copy = *entry;
    oldHeight = copy.height;
    src = copy.pixels;
    entry->width = oldHeight;
    oldWidth = copy.width;
    entry->height = oldWidth;

    for (x = 0; x < entry->width; x++) {
        b = (oldHeight - x - 1) * oldWidth;
        a = oldWidth * (x + 1) - 1;
        for (y = 0; y < entry->height; y++) {
            if (arg0 == 6) {
                entry->pixels[x + y * entry->width] = src[a - y];
            } else {
                u32 idx = y + b;
                entry->pixels[x + y * entry->width] = src[idx];
            }
        }
    }
}
/* Copy a pointer event's 5 config words into the shared debug-UI state (default id 8), rescale its cursor fields, run pending text callbacks and refresh the brush preview. */
void applyUiEventConfig(void *config) {
    #pragma small_data off
    gDebugInputState[0] = 8;
    if (config != 0) {
        gDebugInputState[0] = *(s32 *)config;
        gDebugInputState[1] = ((s32 *)config)[1];
        gDebugInputState[2] = ((s32 *)config)[2];
        gDebugInputState[3] = ((s32 *)config)[3];
        gDebugInputState[4] = ((s32 *)config)[4];
        scaleDebugInputToReferenceResolution(gDebugInputState);
        dispatchDebugDragAction();
        redrawBrushPreview(gDebugInputState[0]);
    }
}
#pragma pop
extern void dispatchDebugDragAction(void);
extern void scaleDebugInputToReferenceResolution(void *);
extern s32 redrawBrushPreview(s32);
extern s32 PumpAndPopPointerEvent(void *);
#pragma cplusplus on
class Dummy_802B869C {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual int f8();
};
#pragma cplusplus on
/* Poll a pointer event and apply its UI config when the debug handler's f8 check passes. */ extern "C" void updateDebugUiInput(void) {
    /* Poll for an input event and apply its UI config when the active handler allows it. */
    s32 pointerEvent[6];
    if (((Dummy_802B869C *)gDebugHandler)->f8() == 0) {
        if (PumpAndPopPointerEvent(pointerEvent) != 0) {
            applyUiEventConfig(pointerEvent);
        } else {
            applyUiEventConfig(0);
        }
    }
}
#pragma cplusplus off

#pragma cplusplus off
#pragma small_data off
/* Per-frame reset of the debug viewer's text highlight: empty the hovered-name buffer, and the selected-name buffer too unless the UI is holding a selection (flag bit 0 at +0xC). */ void resetDebugHoverState(void) {
    /* Clear the shared UI state's secondary name filter (str2); clear its
     * primary filter (str1) too unless the flag bit at +0xC is set. */
    s8 emptyStringByte = 0;
    s8 selectedNameChar = (s8)((DebugViewerInputState *)&gDebugInputState)->str1[0];
    ((DebugViewerInputState *)&gDebugInputState)->str2[0] = emptyStringByte;
    if (selectedNameChar == 0)
        return;
    if (((DebugViewerInputState *)&gDebugInputState)->unk0[3] & 1)
        return;
    ((DebugViewerInputState *)&gDebugInputState)->str1[0] = emptyStringByte;
}
/* Camera validity callback installed by initDebugResources via setCameraValidityCallback:
 * reports the camera valid while the debug UI state's secondary name filter (str2 at +0x34) is empty. */
s32 debugCameraValidityCheck(void) {
    return (s8)((DebugViewerInputState *)&gDebugInputState)->str2[0] == 0;
}

#pragma push
#pragma scheduling on
void initDebugResources(void)
{
  gDebugHandler = (void **) (createSaveObject(lbl_8034A980) & 0xFFu);
  debugSelectedObjectIndex = 6;
 do { *((s32 *) (((u8 *) (&gBrushList)) + 4)) = 0; gPrevCameraValidityCallback = setCameraValidityCallback((void *) debugCameraValidityCheck, &gBrushList); } while (0);
  gDebugModelHandle = -1;
}
#pragma pop
/* Teardown of the debug viewer, paired with initDebugResources(): hands the
 * camera's validity callback back to whatever was installed before us
 * (gPrevCameraValidityCallback holds the one setCameraValidityCallback()
 * returned), destroys the UI handler object and its thread (gDebugHandler),
 * releases the model we still hold a handle to (gDebugModelHandle, -1 when
 * none) and empties the debug record list (gDebugRecordList) by zeroing its
 * entry count at +4. */
void destroyDebugResources(void) {
    ((s32 (*)(void *))setCameraValidityCallback)((void *)gPrevCameraValidityCallback);
    deleteThreads__6SystemFv((void *)&gDebugHandler);
    if (gDebugModelHandle != -1) {
        ((void (*)(s32))MRModel_ReleaseModel)(gDebugModelHandle);
        gDebugModelHandle = -1;
    }
    *(s32 *)((u8 *)&gDebugRecordList + 4) = 0;
}
#pragma push
#pragma dont_inline on
/* One frame of the "tedash.val" debug viewer while its UI object is up: polls the
 * UI's input events, makes the material set picked by debugMaterialSetIndex the active
 * one (setActiveMaterialSet reloads the skagbag field caches when the set changes) and,
 * in every view but "Advanced", narrows the skagbag tables to the object selected in
 * the viewer (skipped while it is on "All Objects"). */
void updateDebugViewerFrame(void) {
    extern void setActiveMaterialSet(void *matSet);
    extern void setSkagTableSelectionFilter(s32 object);

    if (gDebugHandler != 0) {
        updateDebugUiInput();
        setActiveMaterialSet((void *)getMaterialSetAt(debugMaterialSetIndex));
        if (gDebugViewMode != 1) {
            if (debugSelectedObjectIndex != 6) {
                setSkagTableSelectionFilter(debugSelectedObjectIndex);
            }
        }
    }
}
#pragma pop
extern char gDrawModelFlag;
extern float lbl_80564CA0, lbl_80564CA4;
extern char strModeButton[];
extern void updateTerrainBrush(void), DrawModelInstance(s32), initDefaultViewMatrix(void *), DrawList_loadMatrix(void *);
extern void setCameraProjection(float,float,float), resetDebugHoverState(void), updateCurrentMaterialLabel(void), drawDebugRecordList(void);
extern void setupTweakerDebugPanel(void), setupAdvancedDebugView(void), setupMaterialMapDebugPanel(void), setupSaveRoadOpacityDebugPanel(void);
extern void drawAllHudLists(s32), flushQueuedDrawing(void);
#pragma cplusplus on
extern "C" void updateDebugViewer(void) {
    // One per-frame update of the "tedash.val" debug viewer: mode input, panel refresh and the mode label.
#define uiFrame     gDebugHandler /* the "tedash.val" UI object initDebugResources() creates */
#define viewMode    gDebugViewMode /* 0 "Objects", 1 "Advanced", 2 "Material-Map", 3 "Road-Opacity" */
#define modelFlag   gDrawModelFlag   /* toggle for drawing the model overlay */
#define modelHandle gDebugModelHandle /* the viewer's model instance, -1 when none */
    class UiFrame {
    public:
        virtual void v0();
        virtual void *getControl(const char *name);  /* +0x0C: the control's text object */
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void finishFrame();                  /* +0x14: flush the frame */
    };
    s32 viewMatrix[12], modeName;
    if (uiFrame != 0) {
        if ((u32)(viewMode - 2) <= 1U) updateTerrainBrush();
        if ((u8)modelFlag != 0 && modelHandle != -1) DrawModelInstance(modelHandle);
        initDefaultViewMatrix(viewMatrix); DrawList_loadMatrix(viewMatrix);
        setCameraProjection(lbl_80564CA0, gMsPerSecond, lbl_80564CA4);
        resetDebugHoverState(); updateCurrentMaterialLabel();
        if (viewMode != 2 && viewMode != 3) drawDebugRecordList();
        switch (viewMode) { case 0: setupTweakerDebugPanel(); break; case 1: setupAdvancedDebugView(); break; case 2: setupMaterialMapDebugPanel(); break; case 3: setupSaveRoadOpacityDebugPanel(); break; }
        modeName = getDebugViewModeName(viewMode % 4);
        formatDebugTextEntry(((UiFrame *)uiFrame)->getControl(strModeButton), (const char *)modeName);
        ((UiFrame *)uiFrame)->finishFrame();
        drawAllHudLists(0); flushQueuedDrawing();
    }
#undef uiFrame
#undef viewMode
#undef modelFlag
#undef modelHandle
}
#pragma cplusplus reset
extern char gDebugAltDrawPath;
#pragma push
#pragma small_data off
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" s32 handleDebugViewerInput(s32 inputId) {
    /* Handler: the debug panel root object (gDebugHandler) with the panel
     * actions this input dispatcher calls on it. */
    struct Handler {
        virtual void method0();
        virtual void method2();
        virtual void method1();
        virtual void method3();
        virtual void method4();
        virtual void method5();
        virtual void method6();
        virtual void method7();
        virtual void method8();
    };
#define inputState gDebugInputState /* shared debug-UI input state: +4/+8 cursor x/y, +0xC flags, +0x14/+0x34 text buffers */
#define modelFlag  gDrawModelFlag   /* toggle for drawing the model overlay */
    /* One input event for the "tedash.val" debug viewer while its panel is up:
     * left/right steps the selected object (and restarts the input state), 0x5 and
     * 0x73 run the panel's actions, 0x65 redraws the brush preview, 0x6e and 0x77
     * flip display options.  Returns 1 when the event was consumed, 0 otherwise. */
    if (gDebugHandler) {
        switch (inputId) {
        case 0x125:
        case 0x127:
            if (gDebugViewMode == 0)
                selectNextDebugObject(inputId == 0x125U ? -1 : 1);
            *(s32 *)&inputState = 8;
            *(u8 *)((u8 *)&inputState + 0x34) = 0;
            *(s32 *)&gDebugEntryIndex = -1;
            *(u8 *)((u8 *)&inputState + 0x14) = 0;
            break;
        case 0x5:
            ((Handler *)(void *)gDebugHandler)->method6();
            break;
        case 0x65:
            redrawBrushPreview(6);
            break;
        case 0x6d:
            break;
        case 0x73:
            ((Handler *)(void *)gDebugHandler)->method8();
            break;
        case 0x6e:
            gDebugAltDrawPath = ((u8)gDebugAltDrawPath == 0);
            break;
        case 0x77:
            modelFlag = ((u8)modelFlag == 0);
            break;
        default:
            return 0;
        }
        return 1;
    }
    return 0;
#undef inputState
#undef modelFlag
}
#pragma cplusplus reset
#pragma pop
/* Register a debug counter: copy its name into a stack record and append {name, value, 0} to the global debug-record list, unless the soft-water map is present. */ void registerDebugCounter(const char *counterName, s32 counterValue) {
    struct DebugName {
        char s[32];
    };
    struct DebugRec {
        struct DebugName name;
        s32 value;
        s32 zero;
    } rec;
    struct DebugList {
        struct DebugRec *items;
        s32 count;
    };
    s32 n;
    const char *src;
    char *dst;
    struct DebugRec *out;

    if (isSoftWaterMapPresent() != 0) {
        return;
    }

    src = counterName;
    dst = rec.name.s;
    n = 32;
    while ((*dst++ = *src++) != 0) {
        if (--n <= 0) {
            dst[-1] = 0;
            break;
        }
    }

    out = &((struct DebugList *)&gDebugRecordList)->items[((struct DebugList *)&gDebugRecordList)->count++];
    out->name = rec.name;
    out->value = rec.value = counterValue;
    out->zero = rec.zero = 0;
}
#pragma small_data on
extern s32 gDebugBlockScale;
/* Enable the debug viewer: set its active flag and reset the block scale to 1. */
void enableDebugViewer(void) {
    gDebugViewerEnabled = 1;
    gDebugBlockScale = 1;
}

#pragma small_data on
/* Disable this menu renderer by clearing its active flag (counterpart of enableDebugViewer). */
void disableDebugViewer(void) {
    /* Clear the debug-viewer active flag; counterpart of enableDebugViewer. */
    gDebugViewerEnabled = 0;
}
struct Texture802B { s32 width; s32 height; u32 *pixels; };
struct Entry802B { char name[0x20]; s32 width; s32 height; char pixels[1]; };
struct Entries802B { s32 pad; s32 count; struct Entry802B *entries; };

