// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef unsigned char u8;
#pragma ppc_psq_save off

#pragma cplusplus on
class EB000Context {
public:
    virtual void dispatch(s32 *, s32, s32);
};
class EBF00Widget {
public:
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3();
    virtual void p4(); virtual void p5(); virtual void setVisible(s32);
};
#pragma cplusplus reset
extern char gModelNodeReleaseVtable[];
extern char gEBStrings[];
extern s32 *gEBSceneContext;
extern s32 gParamModelHandle;
extern s32 gSoundModelHandle;
extern f32 gEBDefaultScale;
extern f32 sEBDefaultScale;
extern void *getResourceData(s32, u32 *, void *, void *, u8 *);
extern s32 isResourceRegistered(void *);
extern s32 findMRJTItemValue(void *, f32 **);
extern void initDisplayList(s32);
extern void fn_802CDDC8(void *, s32);
extern void Abend_Panic(const char *, ...);
extern void initWorldGridWaterFallback(void);
extern void loadEBResourceFallback(void);
extern s32 mrModelCreateFromPath(void *, s32, s32);
extern s32 gEBGetterTable[];
extern s32 gEBCachedValues[];
extern f32 scaleOne;
extern f32 gRenderScaleFactors[2];
extern void destroyCachedSubsystem(s32 *);
extern void resolveStoredPointer(void *, s32);
#pragma dont_inline on
/* Returns the type-specific field of a scene-graph node: field 7 for a type-0x103
 * node, field 3 for a type-0x101 node, and 0 for any other type. */
/* Return a scene node's type-specific field: word 7 for type 0x103, word 3 for 0x101, else 0. */ s32 getSceneNodeField(void *node) {
    s32 type = *(s32 *)node;
    if (type == 0x103) {
        return ((s32 *)node)[7];
    }
    if (type == 0x101) {
        return ((s32 *)node)[3];
    }
    return 0;
}
#pragma dont_inline off

#pragma cplusplus on
#pragma scheduling 603
extern "C" void visitSceneNodes(s32 *firstNode, void *context) {
    /* Depth-first walk of the EB scene node linked list: a node with bit 0x100
       recurses into its child list at +8 (after probing its type-specific field),
       a type-0 node iterates its stride-2 item array (count at +0x14, items at
       +0x1C) and dispatches each, and a type-4 node hands its child at +8 to the
       context's virtual callback with that child's +8 and +4 fields. */
    s32 *item;
    s32 *node;
    s32 *child;
    s32 count;
    node = firstNode;
    while (node != 0) {
        if (node[0] & 0x100) {
            getSceneNodeField(node);
            visitSceneNodes((s32 *)node[2], context);
        } else {
            switch (node[0]) {
            case 0:
                item = node;
                count = 0;
                while (count < node[5]) {
                    visitSceneNodes((s32 *)item[7], context);
                    item += 2;
                    count += 1;
                }
                break;
            case 4:
                child = (s32 *)node[2];
                if (child != 0) {
                    ((EB000Context *)context)->dispatch(child, child[2], child[1]);
                }
                break;
            }
        }
        node = (s32 *)node[1];
    }
}
#pragma scheduling reset
#pragma cplusplus reset
/* Stub: reports 0 (no result / success). Unused placeholder in this graphics-model utility unit. */
/* Stub that always returns 0 (no result); unused placeholder in the graphics-model utility unit next to the model-type validity check. */ s32 zeroResultStub(void) { return 0; }

#pragma dont_inline on
// Returns nonzero when modelType is a recognized graphics model type (0..0x17);
// used before indexing the model-type table and reporting unknown types.
/* Returns nonzero when modelType is a recognized graphics model type (0..0x17); used before indexing the model-type table. */ s32 isKnownModelType(s32 modelType) {
    s32 isKnown = 0;
    if ((modelType >= 0) && (modelType < 0x18)) isKnown = 1;
    return isKnown;
}
#pragma dont_inline off

#pragma dont_inline on
/* Returns the cached EB subsystem object for the model-type id (word 4) of a model node, indexing the 24-entry gEBCachedValues table. */ s32 getCachedModelSystem(void *modelNode) {
    return gEBCachedValues[((u32 *)modelNode)[4]];
}
#pragma dont_inline off

#pragma dont_inline on
/* Reset the pair of global float scale factors (passed to the scene render call) to 1.0. */
/* Reset the pair of global float scale factors passed to the scene render call to 1.0. */ void resetRenderScaleFactors(void) {
    gRenderScaleFactors[0] = scaleOne;
    gRenderScaleFactors[1] = scaleOne;
}
#pragma dont_inline off

extern void mrModelFixupResource(void *, void *, u8, u8, u8, u8, u8, u8);
extern char sSimpleModelName[];
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void fixupSimpleModelResource(void *modelData, s32 unused) {
#define SWAP32(p, a, b) { a = (p)[0]; (p)[0] = (p)[3]; (p)[3] = a; b = (p)[1]; (p)[1] = (p)[2]; (p)[2] = b; }
    /* Byte-swap a type-1 model resource's header, relocate its child
       display list against the model base, and fix it up as "simple_model". */
    u8 *model = (u8 *)modelData;
    u8 a0, a1, a2, a3, b0, b1, b2, b3;
    u32 childOffset, childList;
    int i;
    (void)unused;

    SWAP32(model + 8, a0, b1);
    SWAP32(model + 4, a1, b0);
    SWAP32(model + 12, a2, b2);
    childOffset = *(u32 *)(model + 8);
    childList = (u32)model + childOffset;
    *(u32 *)(model + 8) = childList;
    ((void (*)(void *, char *))mrModelFixupResource)((void *)childList, sSimpleModelName);
    if (*(s32 *)model == 1) {
        SWAP32(model + 0x10, a0, a2);
        SWAP32(model + 0x14, b1, b2);
        SWAP32(model + 0x18, a1, a3);
        SWAP32(model + 0x1C, b0, b3);
        for (i = 0; i < 3; i++) {
            SWAP32(model + 0x20 + i * 4, a0, b0);
        }
    }
#undef SWAP32
}
#pragma scheduling on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void applyWordRelocation(void *, s32);
extern "C" void applyFieldRelocation(void *, s32);
extern "C" void fixupSimpleModelResource(void *, s32);
extern "C" s32 isKnownModelType(s32);
extern "C" s32 getCachedModelSystem(void *);
extern "C" void Abend_Panic(const char *, ...);
extern "C" void Abend_Log(const char *, ...);
extern "C" char sGrafUnrecognizedModelType[];
extern "C" char sFixupDisplayListUnrecognizedNodeType[];
#pragma cplusplus on
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
extern "C" void fixupDisplayList(s32 firstNode, register s32 resourceBase) {
    /* Convert a loaded Graf display-list resource in place: byte-swap the
       big-endian node fields, resolve stored offsets against the resource
       base, recurse into child lists, and bind type-4 model nodes to their
       cached model systems. */
    struct GrafNode {
        u8 type[4];       /* +0x00 node type word */
        u8 next[4];       /* +0x04 offset to the next node */
        u8 data[4];       /* +0x08 payload offset (model or child list) */
        u8 field0C[4];    /* +0x0C */
        u8 field10[4];    /* +0x10 */
        u8 field14[4];    /* +0x14 child count for a type-0 node */
        u8 field18[4];    /* +0x18 first value word of a type-0 record */
        u8 field1C[4];    /* +0x1C first child-offset word of a type-0 record */
    };
    struct GrafModel {
        char pad00[0x10];
        s32 type;         /* +0x10 model type id */
    };
#define NODE ((struct GrafNode *)node)
    u8 *dataWord;
    u8 *childField;
    u8 *childEntry;
    u8 *node = (u8 *)firstNode;
    s32 childIndex;
    s32 zero = 0;
    s32 defaultModelType = 8;
    u8 swapByte;
    u8 swapByte2;
    u8 *frameFiller;
    u8 *modelNode;
    void *modelSystem;
    u8 *modelData;
    u8 byteA;
    u8 byteB;
    register s32 nodeType;
    while (node != 0) {
        u8 savedByte;
        savedByte = node[0];
        swapByte = savedByte;
        node[0] = node[3];
        node[3] = swapByte;
        swapByte = node[1];
        node[1] = node[2];
        node[2] = swapByte;
        applyWordRelocation(node + 4, (s32)resourceBase);
        nodeType = *(s32 *)node;
        switch (nodeType) {
        case 0:
            swapByte = NODE->data[0];
            swapByte2 = NODE->data[3];
            childEntry = node;
            dataWord = NODE->field18;
            childField = NODE->field1C;
            NODE->data[0] = swapByte2;
            NODE->data[3] = swapByte;
            childIndex = 0;
            swapByte = NODE->data[1];
            NODE->data[1] = NODE->data[2];
            NODE->data[2] = swapByte;
            swapByte = NODE->field0C[0];
            NODE->field0C[0] = NODE->field0C[3];
            NODE->field0C[3] = swapByte;
            swapByte = NODE->field0C[1];
            NODE->field0C[1] = NODE->field0C[2];
            NODE->field0C[2] = swapByte;
            swapByte = NODE->field10[0];
            NODE->field10[0] = NODE->field10[3];
            NODE->field10[3] = swapByte;
            swapByte = NODE->field10[1];
            NODE->field10[1] = NODE->field10[2];
            NODE->field10[2] = swapByte;
            swapByte = NODE->field14[0];
            NODE->field14[0] = NODE->field14[3];
            NODE->field14[3] = swapByte;
            swapByte = NODE->field14[1];
            NODE->field14[1] = NODE->field14[2];
            NODE->field14[2] = swapByte;
            for (; childIndex < *(s32 *)NODE->field14; childIndex++) {
                swapByte = dataWord[0];
                dataWord[0] = dataWord[3];
                dataWord[3] = swapByte;
                swapByte = dataWord[1];
                dataWord[1] = dataWord[2];
                dataWord[2] = swapByte;
                applyWordRelocation(childField, (s32)resourceBase);
                fixupDisplayList((s32)*(s32 *)(childEntry + 0x1C), resourceBase);
                dataWord += 8;
                childField += 8;
                childEntry += 8;
            }
            break;
        case 0x101:
            swapByte = NODE->field0C[0];
            NODE->field0C[0] = NODE->field0C[3];
            NODE->field0C[3] = swapByte;
            swapByte = NODE->field0C[1];
            NODE->field0C[1] = NODE->field0C[2];
            NODE->field0C[2] = swapByte;
            applyWordRelocation(node + 8, (s32)resourceBase);
            fixupDisplayList(*(s32 *)(node + 8), resourceBase);
            break;
        case 0x102:
        case 0x103:
            swapByte = NODE->field0C[0];
            NODE->field0C[0] = NODE->field0C[3];
            NODE->field0C[3] = swapByte;
            swapByte = NODE->field0C[1];
            NODE->field0C[1] = NODE->field0C[2];
            NODE->field0C[2] = swapByte;
            swapByte = NODE->field10[0];
            NODE->field10[0] = NODE->field10[3];
            NODE->field10[3] = swapByte;
            swapByte = NODE->field10[1];
            NODE->field10[1] = NODE->field10[2];
            NODE->field10[2] = swapByte;
            swapByte = NODE->field14[0];
            NODE->field14[0] = NODE->field14[3];
            NODE->field14[3] = swapByte;
            swapByte = NODE->field14[1];
            NODE->field14[1] = NODE->field14[2];
            NODE->field14[2] = swapByte;
            swapByte = NODE->field18[0];
            NODE->field18[0] = NODE->field18[3];
            NODE->field18[3] = swapByte;
            swapByte = NODE->field18[1];
            NODE->field18[1] = NODE->field18[2];
            NODE->field18[2] = swapByte;
            applyWordRelocation(node + 8, (s32)resourceBase);
            fixupDisplayList(*(s32 *)(node + 8), resourceBase);
            if (*(s32 *)node == 0x103) {
                swapByte = NODE->field1C[0];
                NODE->field1C[0] = NODE->field1C[3];
                NODE->field1C[3] = swapByte;
                swapByte = NODE->field1C[1];
                NODE->field1C[1] = NODE->field1C[2];
                NODE->field1C[2] = swapByte;
            }
            break;
        case 4:
            applyFieldRelocation(node + 8, (s32)resourceBase);
            modelData = (u8 *)*(u32 *)NODE->data;
            byteA = modelData[0];
            byteB = modelData[3];
            modelData[0] = byteB;
            modelData[3] = byteA;
            byteA = modelData[1];
            byteB = modelData[2];
            modelData[1] = byteB;
            modelData[2] = byteA;
            fixupSimpleModelResource((void *)*(u32 *)NODE->data, byteA);
            if (*(s32 *)(*(s32 *)((u8 *)*(volatile s32 *)NODE->data + 8)) <= 0) {
                *(s32 *)NODE->data = zero;
            }
            modelNode = (u8 *)*(u32 *)NODE->data;
            if (modelNode != 0 && *(s32 *)modelNode == 1) {
                if (isKnownModelType(((struct GrafModel *)modelNode)->type) != 0) {
                    modelSystem = (void *)getCachedModelSystem(modelNode);
                    struct ModelSystem { virtual void f0(); virtual void f1(void *); };
                    ((ModelSystem *)modelSystem)->f1(modelNode);
                } else {
                    Abend_Log(sGrafUnrecognizedModelType, ((struct GrafModel *)modelNode)->type);
                    ((struct GrafModel *)modelNode)->type = defaultModelType;
                }
            }
            break;
        default:
            Abend_Panic(sFixupDisplayListUnrecognizedNodeType, nodeType);
            break;
        }
        node = (u8 *)*(u32 *)(node + 4);
    }
#undef NODE
}
#pragma use_lmw_stmw on
#pragma scheduling on
#pragma cplusplus off
#pragma dont_inline on
/* Byte-swap the stored big-endian 32-bit offset in place, then add the load base to make it a pointer (skip if zero). */ void applyWordRelocation(void *word, s32 loadBase) {
    u8 b0, b1, b2, b3;
    /* Byte-swap the stored 32-bit word in place, then add the base address to
     * turn the stored (big-endian) offset into a pointer, unless it is zero. */
    b0 = ((u8 *)word)[0];
    b3 = ((u8 *)word)[3];
    ((u8 *)word)[0] = b3;
    ((u8 *)word)[3] = b0;
    b1 = ((u8 *)word)[1];
    b2 = ((u8 *)word)[2];
    ((u8 *)word)[1] = b2;
    ((u8 *)word)[2] = b1;
    if (*(s32 *)word) *(s32 *)word += loadBase;
}
#pragma dont_inline off

extern void applyFieldRelocation(void *, s32);
/* Byte-swaps the 32-bit field at *field (on-disk big-endian to native) and,
 * when the result is nonzero, adds base to turn the stored offset into a pointer. */
/* Byte-swap the stored big-endian 32-bit field in place, then add the load base to make it a pointer (skip if zero). */ void applyFieldRelocation(void *field, s32 loadBase) {
    u8 byte0, byte1, byte2, byte3;
    byte0 = ((u8 *)field)[0];
    byte3 = ((u8 *)field)[3];
    ((u8 *)field)[0] = byte3;
    ((u8 *)field)[3] = byte0;
    byte1 = ((u8 *)field)[1];
    byte2 = ((u8 *)field)[2];
    ((u8 *)field)[1] = byte2;
    ((u8 *)field)[2] = byte1;
    if (*(s32 *)field) *(s32 *)field += loadBase;
}

/* Empty stub in the Graf display-list fixup unit; no source callers, likely a vtable/callback slot. */ void noopGrafDisplayListStub(void) {
    /* Empty stub (returns immediately). */
}

#pragma dont_inline on
#pragma cplusplus on
#pragma scheduling invalid_target
extern "C" s32 mrModelCreateInstance(const char *, s32, s32, s32);
extern "C" void mrModelRegisterTextures(s32);
extern "C" char sUnexpectedDisplayNodeType[];
extern "C" s32 sGrafResName;
/* Recursively initialize the display list: type-0 nodes walk their stride-2 child array, 0x101/0x103 nodes probe their type field then recurse, type-4 nodes create a "graf" model instance and run the model-system/scene-context dispatches; anything else panics. */ extern "C" void initDisplayList(s32 firstNode) {
    struct FirstDispatch {
        virtual void unused0();
        virtual void unused1();
        virtual void dispatch(s32 *);
    };
    struct SecondDispatch {
        virtual void unused0();
        virtual void unused1();
        virtual void unused2();
        virtual void unused3();
        virtual void unused4();
        virtual void unused5();
        virtual void unused6();
        virtual void unused7();
        virtual void unused8();
        virtual void dispatch(s32 *, s32, s32, s32, s32);
    };
    register s32 *item;
    register s32 *node;
    register s32 *context;
    register s32 *child;
    s32 type;
    register s32 i;

    node = (s32 *)firstNode;
    while (node != 0) {
        type = node[0];
        if (type == 4) goto state4;
        if (type >= 4) goto high;
        switch (type) {
        case 0:
            goto state0;
        default:
            goto error;
        }
high:
        if (type >= 0x104) goto error;
        if (type < 0x101) goto error;
        goto state_special;
state0:
        item = node;
        i = 0;
        while (i < node[5]) {
            initDisplayList(item[7]);
            item += 2;
            i++;
        }
        goto next;
state_special:
        getSceneNodeField(node);
        initDisplayList(node[2]);
        goto next;
state4:
        child = (s32 *)node[2];
        if (child != 0) {
            child[1] = mrModelCreateInstance((const char *)&sGrafResName, child[2], 0, 0);
            mrModelRegisterTextures(child[2]);
            if (child[0] == 1) {
                FirstDispatch *first = (FirstDispatch *)getCachedModelSystem(child);
                first->dispatch(child);
                context = gEBSceneContext;
                SecondDispatch *second = (SecondDispatch *)getCachedModelSystem(child);
                second->dispatch(child, context[1], child[7], context[2], child[6]);
            }
        }
        goto next;
error:
        Abend_Panic(sUnexpectedDisplayNodeType, type);
next:
        node = (s32 *)node[1];
    }
}
#pragma cplusplus reset
#pragma scheduling on
#pragma dont_inline off

#pragma cplusplus on
/* C-callable thunk: invoke the virtual method at vtable slot 0x28 on object, passing (argB, argA). */ extern "C" void invokeSlot28Thunk(void *object, s32 argA, s32 argB) {
    /* C-callable thunk: invoke the virtual method at vtable slot 0x28 on object, passing (argB, argA). */
    struct Dispatch {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void dispatch(s32, s32);
    };
    ((Dispatch *)object)->dispatch(argB, argA);
}
#pragma cplusplus reset
/* Empty stub. */
/* Empty placeholder in the scene-node/model-system module; no callers found. */ void noopModelSystemStub(void) {

}

/* No-op stub. */
/* Empty no-op stub in the EB scene-context unit; no callers found. */ void noopSceneContextStub2(void) {

}

#pragma dont_inline on
/* Walk the node tree rooted at node using a dispatch context whose vtable is gModelNodeReleaseVtable. */
/* Walk the scene node tree rooted at node with a temporary visitor context whose virtual callback releases each model node (releaseEBModelNode). */ void dispatchSceneNodes(s32 node) {
    s32 dispatchContext;
    dispatchContext = (s32)gModelNodeReleaseVtable;
    ((s32 (*)(s32, s32 *))visitSceneNodes)(node, &dispatchContext);
}

extern s32 cacheGetterResult(s32 *, s32);
/* Initialize 24 cached values by calling each getter in the descriptor table and storing its result in the corresponding slot. */
/* Call each of the 24 getters in gEBGetterTable and store the results in the gEBCachedValues slots. */ void cacheEBValues(void) {
#define descriptorTable gEBGetterTable
#define cachedValues gEBCachedValues
    s32 *descriptor = descriptorTable;
    s32 *cacheSlot = cachedValues;
    u32 index = 0;
    for (; index < 0x18; index++, descriptor += 2, cacheSlot++) {
        cacheGetterResult(cacheSlot, descriptor[1]);
    }
#undef descriptorTable
#undef cachedValues
}

/* Destroy all cached subsystem objects stored in the table. */
void destroyCachedSubsystems(void) {
    s32 *entry = gEBCachedValues;
    u32 index;
    for (index = 0; index < 0x18; index++, entry++) {
        destroyCachedSubsystem(entry);
    }
}
#pragma dont_inline off

#pragma cplusplus on
/* Run the setup hook (vtable slot 4) of each of the 24 cached EB subsystem
 * objects; loadEBResource calls this once the EB scene resource is loaded. */
extern "C" void initCachedSubsystems(void) {
    class Entry {
    public:
        virtual void p0();
        virtual void p1();
        virtual void p2();
        virtual void p3();
        virtual void init();
    };
    void **entryPtr = (void **)gEBCachedValues;
    u32 index;
    for (index = 0; index < 0x18; index++, entryPtr++) {
        ((Entry *)*entryPtr)->init();
    }
}
#pragma cplusplus reset

/* No-op stub. */
/* Empty placeholder in the scene-node/model-system module; no callers found. */ void noopSceneNodeStub(void) {

}

/* Call a zero-arg getter, store its result in the cache slot, and return that value. */ s32 cacheGetterResult(s32 *cacheSlot, s32 getter) {
    /* Calls a zero-argument getter, stores its result in a cache slot, and returns that value. */
    register s32 (*get)(void) = (s32 (*)(void))getter;
    register s32 *slot = cacheSlot;
    *slot = get();
    return *slot;
}

#pragma push
#pragma cplusplus on
#pragma scheduling invalid_target
/* Destroy the cached subsystem object in this slot with the virtual deleting destructor, then clear the slot. */ extern "C" void destroyCachedSubsystem(s32 *slot) {
    /* Destroy the cached subsystem object stored in this slot, if any, and clear the slot. */
    class ThreadObject {
    public:
        virtual void destroy(int);
    };
    ThreadObject *object = *(ThreadObject **)slot;
    if (object) {
        if (object)
            object->destroy(1);
    }
    *(ThreadObject **)slot = 0;
}
/* Load the Simple Model EB (FRAG) resource through the resource manager, build its object/material lists and optional extra setup, then open its parameter and sound archives and record their handles and default scale. */ extern "C" s32 loadEBResource(void *resourceMgr) {
    /* Load the "Simple Model" EB resource (FARG, version 0x15), build its object
       and material lists, then open its parameter/sound archives and record their handles. */
    u8 hasExtraSetup;
    u8 spare8;
    u32 spareSize;
    u32 version;
    f32 *valueOut;
    char *strings = gEBStrings;
    char *archivePath;
    s32 handle;

#define gEBContext gEBSceneContext
#define gEBDefaultValue gEBDefaultScale
#define gParamHandle gParamModelHandle
#define gSoundHandle gSoundModelHandle

    gEBContext = (s32 *)((void *(*)(void *, s32, u32 *, u32 *, u8 *, u8 *))getResourceData)(
        resourceMgr, 0x47524146, &version, &spareSize, &spare8, &hasExtraSetup);
    if (gEBContext == 0)
        goto no_resource;
    if (version != 0x15)
        goto bad_resource;

    resetRenderScaleFactors();
    cacheEBValues();
    if (hasExtraSetup != 0) {
        applyWordRelocation(gEBContext, (s32)gEBContext);
        fixupDisplayList(*gEBContext, (s32)gEBContext);
        resolveStoredPointer((char *)gEBContext + 4, (s32)gEBContext);
        resolveStoredPointer((char *)gEBContext + 8, (s32)gEBContext);
        fn_802CDDC8((void *)gEBContext[1], gEBContext[1]);
        fn_802CDDC8((void *)gEBContext[2], gEBContext[2]);
    }
    initDisplayList(*gEBContext);
    ((void (*)(void))initCachedSubsystems)();
    goto common;

bad_resource:
    Abend_Panic(strings + 0x180, version, 0x15);
    goto common;

no_resource:
    initWorldGridWaterFallback();

common:
    gEBDefaultValue = sEBDefaultScale;
    archivePath = strings + 0x194;
    if (isResourceRegistered(archivePath) != 0) {
        handle = mrModelCreateFromPath(archivePath, 0, 0);
        gParamHandle = handle;
        valueOut = 0;
        if (((s32 (*)(s32, void *, f32 **))findMRJTItemValue)(handle, strings + 0x1A0, &valueOut) != 0)
            gEBDefaultValue = *valueOut;
    } else {
        gParamHandle = -1;
    }
    gSoundHandle = mrModelCreateFromPath(strings + 0x1B0, 0, 0);
    return gEBContext != 0;

#undef gSoundHandle
#undef gParamHandle
#undef gEBDefaultValue
#undef gEBContext
}

#pragma pop
#pragma cplusplus reset
extern void resolveStoredPointer(void *, s32);
void resolveStoredPointer(void *stored, s32 contextBase) {
    u8 b0, b1, b2, b3;
    /* Byte-swap the stored 32-bit word in place, then add the base address to
     * turn the stored (big-endian) offset into a pointer, unless it is zero. */
    b0 = ((u8 *)stored)[0];
    b3 = ((u8 *)stored)[3];
    ((u8 *)stored)[0] = b3;
    ((u8 *)stored)[3] = b0;
    b1 = ((u8 *)stored)[1];
    b2 = ((u8 *)stored)[2];
    ((u8 *)stored)[1] = b2;
    ((u8 *)stored)[2] = b1;
    if (*(s32 *)stored) *(s32 *)stored += contextBase;
}

extern s32 gParamModelHandle;
extern s32 gSoundModelHandle;
extern s32 *gEBSceneContext;
extern s32 releaseResource(s32);
extern void runUIFallbackCleanup(void);
extern void initEnvironmentSystems(void);
extern void MRModel_ReleaseModel(s32);
extern void MlistSort(s32);
/* Shut down the EB context: stop its sound handles, tear down and free the active object if present, otherwise run fallback cleanup. */
/* Shut down the EB scene context: release its sound/param model handles, then destroy the active context (dispatch, cached subsystems, resource release) or run the UI fallback cleanup. */ void shutdownEBSceneContext(void) {
    MRModel_ReleaseModel(gSoundModelHandle);
    gSoundModelHandle = -1;
    if (gParamModelHandle != -1) {
        MRModel_ReleaseModel(gParamModelHandle);
        gParamModelHandle = -1;
    }
    if (gEBSceneContext != 0) {
        dispatchSceneNodes(*gEBSceneContext);
        destroyCachedSubsystems();
        releaseResource((s32)gEBSceneContext);
        gEBSceneContext = 0;
        return;
    }
    runUIFallbackCleanup();
}
/* Scene-init step of WorldBeginCommon: sort the EB scene context's two material lists so their draw order is built; with no EB scene active, initialize the environment systems instead. */ void initSceneMaterials(void) {
    /* If an EB context is active, prepare its two subordinate resource lists; otherwise run the fallback cleanup. */
    if (gEBSceneContext != 0) {
        MlistSort(((s32 *)gEBSceneContext)[1]);
        MlistSort(((s32 *)gEBSceneContext)[2]);
        return;
    }
    initEnvironmentSystems();
}

typedef struct {
    void **vt;
} Obj;

#define gEBContext gEBSceneContext
#define MLIST_Clear MlistClear

typedef struct {
    s32 root;
    s32 materialListA;
    s32 materialListB;
} EBContext;

extern void MlistClear(s32);
extern void getPlayerDrawListSlot(s32);
extern f32 getPlayerProgress(s32);
extern void renderWaterReflection(f32);
extern s32 GetRacerCount(void);
extern void refreshWaveGridFromActiveEntry(void);
/* Clear both material lists of the EB scene context, if one is loaded. */
void clearSceneMaterialLists(void) {
    if (gEBSceneContext != 0) {
        MlistClear(((EBContext *)gEBSceneContext)->materialListA);
        MlistClear(((EBContext *)gEBSceneContext)->materialListB);
    }
}

#pragma cplusplus on
/* If the global subsystem object exists, invoke virtual method v5() on each of the 24 entries in gEBCachedValues. */
/* When the EB scene context is loaded, call the per-frame update (slot 5) on each of the 24 cached subsystem entries. */ extern "C" void frameCachedSubsystems(void) {
    class Entry {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
    };
    if (gEBSceneContext != 0) {
        s32 *entryPtr = gEBCachedValues;
        u32 index = 0;
        for (; index < 0x18; index++, entryPtr++) {
            Entry *entry = (Entry *)*entryPtr;
            entry->v5();
        }
    }
}
#pragma cplusplus reset
/* Empty stub. */
/* Empty no-op stub in the EB water/effects unit; no callers found. */ void noopEBEffectsStub(void) {

}

/* In multiplayer (racer count > 1), read the player's config value and refresh the water-surface reflection for it. */ void updatePlayerWaterReflection(s32 playerIndex) {
    f32 waterValue;
    /* In multiplayer, notify the player's race slot of its current value. */
    if (GetRacerCount() > 1) {
        waterValue = getPlayerProgress(playerIndex);
        getPlayerDrawListSlot(playerIndex);
        renderWaterReflection(waterValue);
    }
}

/* When no active context exists and there is exactly one player, reset state
 * and apply the default player's stored value to the current slot object. */
/* Step the EB effect when no scene context is active: rebuild state and, for a single player, apply the player's stored water-reflection value. */ void stepEBWithoutScene(void) {
    f32 reflectionValue;
    if (gEBSceneContext == 0) {
        refreshWaveGridFromActiveEntry();
        if (GetRacerCount() == 1) {
            reflectionValue = getPlayerProgress(-1);
            getPlayerDrawListSlot(-1);
            renderWaterReflection(reflectionValue);
        }
    }
}

extern s32 isFixedViewMode(void);
extern void buildCameraBasis(void *);
extern void drawClothEntries(void);
extern void submitStaticGobModels(void);
extern void fn_80202718(void);
extern void drawWorldGeometryPass(s32);
extern void resetRaceSubsystems(s32);
extern void drawShadowVolumes(s32);
extern void drawFallbackScene(void);
extern void applyViewBasisToRenderState(void *);
extern void beginModelBatch(void);
extern void submitModelBatch(void);
extern void mrModelSubmitDisplayGroup(s32);
extern void mrModelFlushDisplayEntries(void);
extern void scaleClipPlanes(f32);
extern void DrawList_reapplyProjection(void);
extern void fn_802CD37C(s32, s32, s32, s32, f32, f32);
extern void MlistClearCurrentContext(void);
extern void fn_802CDB5C(s32);
extern f32 gClipPlaneScale;
/* Step the EB scene: build the camera basis, cull and draw the material lists, run the model/race/cloth passes and submit the model batches; fall back when no EB context is loaded. */ void stepEBScene(void) {
    /* Run the render/scene update sequence when a scene context exists; fallback otherwise. */
    s32 cameraBasis[10];
    s32 isFixedView;
    s32 materialList;

    if (gEBSceneContext != 0) {
        beginModelBatch();
        fn_80202718();
        buildCameraBasis(&cameraBasis[0]);
        applyViewBasisToRenderState(&cameraBasis[0]);
        isFixedView = isFixedViewMode();
        if (isFixedView) {
            materialList = gEBSceneContext[2];
        } else {
            materialList = gEBSceneContext[1];
        }
        fn_802CD37C(materialList, 0, 0, 0, gRenderScaleFactors[0], gRenderScaleFactors[1]);
        fn_802CDB5C(0);
        mrModelSubmitDisplayGroup(1);
        if (!isFixedView) {
            scaleClipPlanes(gClipPlaneScale);
            fn_802CDB5C(1);
            mrModelSubmitDisplayGroup(2);
            mrModelSubmitDisplayGroup(3);
            resetRaceSubsystems(0);
            DrawList_reapplyProjection();
            fn_802CDB5C(2);
            drawWorldGeometryPass(0);
            mrModelSubmitDisplayGroup(4);
        }
        submitStaticGobModels();
        applyViewBasisToRenderState(&cameraBasis[0]);
        fn_802CDB5C(3);
        submitModelBatch();
        if (!isFixedView) {
            drawShadowVolumes(0);
            drawClothEntries();
            fn_802CDB5C(4);
        }
        mrModelFlushDisplayEntries();
        MlistClearCurrentContext();
    } else {
        drawFallbackScene();
    }
}

extern void refreshWaveGridFromActiveEntry(void);
void fn_801EB634_keep(void);
/* Squares `scale` and stores it as the first of the two global render scale factors. */
void setRenderScaleXSquared(f32 scale) {
    gRenderScaleFactors[0] = scale * scale;
}

extern f32 s_floatEpsilon[];
extern f32 lbl_80562E74;
extern f32 lbl_80562E78;
extern f32 lbl_80562E7C;
extern double cos(double);
extern double sin(double);
extern double fabs(double);
extern void DrawList_copyCurrentMatrix(f32 *);
extern void MRModel_SetInstanceTransform(s32, f32 *);
extern void DrawList_warnFullscreenAddUnsupported(u32);
extern f32 *DrawList_getCurrentMatrix(void);
extern void DrawList_setAlpha(f32);
extern void DrawList_resetAlpha(void);
extern void sunLightTickFallback(void);
extern s32 getCurrentPlayerIndex(void);
extern char *getPlayerFrameData(void);
#pragma ppc_psq_save off
extern double __fabs(double);
#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
#pragma cplusplus on
/* Draw the active weather layer while EB effects are enabled: hide the UI markers, draw the scaled view-space model and the yawed, fade-tinted model; run the sun/light fallback when disabled. */ extern "C" void drawWeatherLayer(void) {
    /* Draw the active weather layer while the EB effect is enabled: hide the two
     * UI markers, draw model gParamModelHandle with the view matrix scaled by
     * (1 - gEBDefaultScale), then draw model gSoundModelHandle yawed by the entry's +0xE0
     * angle and tinted/brightened by its +0xD8 fade. If disabled, run the fallback sunLightTickFallback. */
    struct Locals {
        f32 rotMtx[9];           /* yaw-rotation matrix for gSoundModelHandle */
        volatile f32 viewPos[3]; /* camera translation, stored but never read */
        f32 modelMtx[12];        /* view matrix with scaled translation for gParamModelHandle */
    } l;
    char *entry;                 /* current 0xE0-byte weather entry */
    f32 *viewMtx;
    f32 scale, sine, tmp, fade, magnitude, cosine;
    s32 scaled, intensity;
    if (gEBSceneContext != 0) {
        ((EBF00Widget *)gEBCachedValues[3])->setVisible(0);
        if (gParamModelHandle != -1) {
            DrawList_copyCurrentMatrix(l.modelMtx);
            scale = scaleOne - gEBDefaultScale;
            l.modelMtx[9] = l.modelMtx[9] * scale;
            l.modelMtx[10] = l.modelMtx[10] * scale;
            l.modelMtx[11] = l.modelMtx[11] * scale;
            l.modelMtx[0] = scaleOne;
            l.modelMtx[1] = lbl_80562E74;
            l.modelMtx[2] = lbl_80562E74;
            l.modelMtx[3] = lbl_80562E74;
            l.modelMtx[4] = scaleOne;
            l.modelMtx[5] = lbl_80562E74;
            l.modelMtx[6] = lbl_80562E74;
            l.modelMtx[7] = lbl_80562E74;
            l.modelMtx[8] = scaleOne;
            MRModel_SetInstanceTransform(gParamModelHandle, l.modelMtx);
        }
        ((EBF00Widget *)gEBCachedValues[6])->setVisible(0);
        entry = getPlayerFrameData() + getCurrentPlayerIndex() * 0xE0;
        fade = *(f32 *)(entry + 0xD8);
        magnitude = (f32)__fabs((double)fade);
        if (!(magnitude <= s_floatEpsilon[0])) {
            scaled = (s32)(lbl_80562E78 * fade);
            scaled = scaled > 0 ? scaled : 0;
            intensity = 0xFF;
            if (scaled < 0xFF) intensity = scaled;
            DrawList_warnFullscreenAddUnsupported(0xFF000000 | ((intensity & 0xff) << 16) | ((intensity & 0xff) << 8) | (intensity & 0xff));
            viewMtx = DrawList_getCurrentMatrix();
            l.viewPos[0] = viewMtx[9];
            l.viewPos[1] = viewMtx[10];
            l.viewPos[2] = viewMtx[11];
            tmp = *(f32 *)(entry + 0xE0);
            cosine = (f32)cos(tmp);
            sine = (f32)sin(tmp);
            l.rotMtx[0] = cosine;
            l.rotMtx[1] = lbl_80562E74;
            l.rotMtx[2] = -sine;
            l.rotMtx[3] = lbl_80562E74;
            l.rotMtx[4] = scaleOne;
            l.rotMtx[5] = lbl_80562E74;
            l.rotMtx[6] = sine;
            l.rotMtx[7] = lbl_80562E74;
            l.rotMtx[8] = cosine;
            tmp = lbl_80562E7C * *(f32 *)(entry + 0xD8);
            DrawList_setAlpha(scaleOne < tmp ? scaleOne : tmp);
            MRModel_SetInstanceTransform(gSoundModelHandle, l.rotMtx);
            DrawList_resetAlpha();
        }
    } else {
        sunLightTickFallback();
    }
}
#pragma cplusplus reset
#pragma pop
extern f32 gEBDefaultScale;
extern f32 getEBScaleFactor(void);
#define gEBDefaultValue gEBDefaultScale
/* Returns the EB ("Simple Model") scale parameter (default 0.5, overridable from the loaded resource archive). */ f32 getEBScaleFactor(void) {
    return gEBDefaultValue;
}
#undef gEBDefaultValue

/* Run the EB ("Simple Model") resource fallback if the scene context was never loaded. */ void ensureEBSceneContextLoaded(void) {
    // If the EB resource context was never loaded, run its fallback path.
    if (*(s32 *)&gEBSceneContext == 0) {
        loadEBResourceFallback();
    }
}

#pragma push
#pragma cplusplus on
extern "C" void mrModelUnregisterTextures(s32);
extern "C" void releaseModelInstance(s32);
extern "C" void releaseEBModelNode(s32 unused, void *node, s32 textureId) {
    /* Release side of the EB scene loader: when the model node has a valid
       instance id (word 4 != -1) unregister its textures (textureId) and
       release the model instance; when the node's type (word 0) is 1, notify
       the cached model system (virtual slot 3) that the node is going away. */
    if (((s32 *)node)[1] != -1) {
        mrModelUnregisterTextures(textureId);
        releaseModelInstance(((s32 *)node)[1]);
    }
    if (*(s32 *)node == 1) {
        s32 (*lookup)(void *) = getCachedModelSystem;
        void *modelSystem = (void *)lookup(node);
        struct Dummy {
            virtual void f0();
            virtual void f1();
            virtual void f2();
            virtual void f3(void *);
            virtual void f4();
            virtual void f5(void *);
        };
        ((Dummy *)modelSystem)->f3(node);
    }
}
#pragma cplusplus reset
#pragma pop
/* Empty stub. */
/* Unreferenced empty stub (blr only) at the end of the model-system unit. */ void noopStub801EC19C(void) {

}
extern s32 gEBGetterTable[];
extern s32 cacheGetterResult(s32 *, s32);
extern void applyWordRelocation(void *, s32);
#pragma dont_inline on
