// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern void drawModelInstanceTreeUnrolled(int);

struct BillboardIndices { unsigned short a[6]; };
extern void *DrawList_getCurrentMatrix(void);
extern float getGameTimeSeconds(void);
extern float PSVECDotProduct(float *, float *);
extern double atan2Thunk();
extern void updateSunFlarePosition();
extern void PSVECNormalize(void *, void *);
extern void *operatorNew(int, void *);
__declspec(section ".data") extern int scrollingAllocTag[2];
__declspec(section ".data") extern int scrollingVtable[2];
#pragma push
#pragma small_data off
#pragma pop
extern int sAmbientColorClassName, vtbl_AmbientColor;
__declspec(section ".data") extern int pointFacingAllocTag, pinkTriangleAllocTag;
extern const char pointFacingVtable[];
extern const char axisFacingAllocTag[], axisFacingVtable[];
extern const char pinkTriangleVtable[];
#pragma push
#pragma small_data off
__declspec(section ".data") extern int sunVtable;
#pragma pop
__declspec(section ".data") extern int sunIntensityNameStr, sunIntensityVtable, skyVtable;
#pragma push
#pragma small_data off
__declspec(section ".data") extern int spinListVtable;
#pragma pop
extern int sunAllocTag, skyAllocTag;
extern float lbl_80562F40, lbl_80562F44;
extern const char lbl_8033ABA0[];
extern const char lbl_8033AB3C[];
extern const char sLocalFlareSourceUnsupportedMsg[];
extern const char sShadowColorPanic[];
extern int Abend_Panic(const void *, ...);
extern int *getTMHParamValueField(int);
extern const char genericVtable[];
extern int genericAllocTag;
extern const char waterVtable[];
extern int waterAllocTag;
#pragma dont_inline getTMHParamValueField
#pragma push
#pragma small_data off
#pragma pop
#pragma scheduling invalid_target
#pragma dont_inline on
extern void PSVECCrossProduct(float *, float *, float *);
int buildCameraBasis(void *frame) {
    /* Build a camera-facing orthonormal basis (right, up, forward) from the view matrix direction;
       falls back to an axis-aligned right vector when the cross product is degenerate. */
    extern float lbl_80562F48;
    extern float lbl_80562F4C;
    struct Vec { float x, y, z; };
    struct Frame { struct Vec right, up, forward; };
    struct Frame *basis = (struct Frame *)frame;
    char *camera;
    /* Declaration order fixes float register allocation: negOne->f1, one->f0, zero->f2. */
    float negOne, one, zero, cameraX;

    camera = (char *)DrawList_getCurrentMatrix();
    zero = lbl_80562F40;
    one = lbl_80562F44;
    *(volatile float *)&basis->up.x = zero;
    negOne = lbl_80562F48;
    *(volatile float *)&basis->up.y = one;
    basis->up.z = zero;
    cameraX = *(float *)(camera + 0x18);
    basis->forward.x = cameraX * negOne;
    basis->forward.y = *(float *)(camera + 0x1C) * negOne;
    basis->forward.z = *(float *)(camera + 0x20) * negOne;
    PSVECCrossProduct((float *)&basis->up, (float *)&basis->forward, (float *)&basis->right);
    if (PSVECDotProduct((float *)&basis->right, (float *)&basis->right) > lbl_80562F4C) {
        PSVECNormalize((float *)&basis->right, (float *)&basis->right);
    } else {
        zero = lbl_80562F40;
        negOne = lbl_80562F44;
        basis->right.y = zero;
        basis->right.x = negOne;
        basis->right.z = zero;
    }
    PSVECCrossProduct((float *)&basis->forward, (float *)&basis->right, (float *)&basis->up);
}

/* Return the address of the raw 16-byte value field (+0x2C) of a TMH render parameter block. */ int *getTMHParamValueField(int renderParams) {
    /* Return the address of the raw 16-byte value field (+0x2C) of a TMH render parameter block. */
    return (int *)(renderParams + 0x2C);
}

/* Return 1 when the camera-to-object vector (object +0x24) points against the object's direction (+0x18): dot &lt; 0.0f. */ int isObjectFacingAwayFromCamera(int object) {
    /* Return whether the vector from the camera to this object (+0x24) points against the object's direction (+0x18). */
    float delta[3];
    void *camera;
    float cz, cy, cx, z, y, x;
    char *base = (char *)object;

    camera = DrawList_getCurrentMatrix();
    x = *(float *)(base + 0x24);
    y = *(float *)(base + 0x28);
    cx = *(float *)((char *)camera + 0x24);
    z = *(float *)(base + 0x2C);
    delta[0] = x - cx;
    cy = *(float *)((char *)camera + 0x28);
    delta[1] = y - cy;
    cz = *(float *)((char *)camera + 0x2C);
    delta[2] = z - cz;
    return PSVECDotProduct(delta, (float *)(base + 0x18)) < lbl_80562F40;
}

#pragma dont_inline on
#pragma scheduling invalid_target
/* Allocate the 4-byte "Generic" scene object (tag genericAllocTag) and point it at genericVtable. */
void createGenericObject(void) {
    void **object = (void **)operatorNew(4, (void *)&genericAllocTag);
    if (object != 0) {
        *object = (void *)&genericVtable;
    }
}

void *createPointFacing(void) {
    /* Allocate a 4-byte PointFacing tagged "PointFacing" and install its vtable. */
    void **pointFacing = (void **)operatorNew(4, (void *)&pointFacingAllocTag);
    if (pointFacing != 0) {
        *pointFacing = (void *)pointFacingVtable;
    }
    return (void *)pointFacing;
}

#pragma scheduling invalid_target
void *createAxisFacing(void) {
    /* Allocate a 4-byte AxisFacing tagged "AxisFacing" and install its vtable. */
    void **axisFacing = (void **)operatorNew(4, (void *)&axisFacingAllocTag);
    if (axisFacing != 0) {
        *axisFacing = (void *)axisFacingVtable;
    }
    return (void *)axisFacing;
}
#pragma scheduling on
  /* Allocates and initializes the 0x40-byte Sky object (vtable skyVtable, alloc tag skyAllocTag "Sky") with a 3x3 identity matrix at +0x0C, flags 1/0 at +0x08/+0x3C. */ void createSky(void) {
    void *object = operatorNew(0x40, &skyAllocTag);
    if (object != 0) {
        float zero;
        float one;
        one = 1.0f;
        *(void **)object = &skyVtable;
        zero = 0.0f;
        *(int *)((char *)object + 0x3C) = 0;
        *(float *)((char *)object + 0xC) = one;
        *(float *)((char *)object + 0x10) = zero;
        *(float *)((char *)object + 0x14) = zero;
        *(float *)((char *)object + 0x18) = zero;
        *(float *)((char *)object + 0x1C) = one;
        *(float *)((char *)object + 0x20) = zero;
        *(float *)((char *)object + 0x24) = zero;
        *(float *)((char *)object + 0x28) = zero;
        *(float *)((char *)object + 0x2C) = one;
        *(float *)((char *)object + 0x30) = zero;
        *(float *)((char *)object + 0x34) = zero;
        *(float *)((char *)object + 0x38) = zero;
        *(int *)((char *)object + 8) = 1;
    }
}
#pragma push
#pragma small_data off
/* Allocate the 0x14-byte Sun object (alloc tag sunAllocTag), install its vtable and clear the field at +0x10. */ void createSun(void) {
    /* Allocate and initialize a Sun object (0x14 bytes, vtable sunVtable). */
    #define kSunAllocTag   sunAllocTag
    #define vtbl_Sun       sunVtable

    void *p = operatorNew(0x14, &kSunAllocTag);
    if (p != 0) {
        *(void **)p = &vtbl_Sun;
        *(int *)((char *)p + 0x10) = 0;
    }

    #undef kSunAllocTag
    #undef vtbl_Sun
}
#pragma pop
extern int RegisterTextureByName(void *, int);
extern void *DrawList_getCurrentMatrix(void);
extern int sAmbientColorClassName, vtbl_AmbientColor, sMultiFacingClassName, sTurnTextureName;
__declspec(section ".data") extern int sMultiFacingClassName;
__declspec(section ".data") extern int sTurnTextureName;
extern char rotatorVtable[];
__declspec(section ".data") extern int gCollisionSpaceVtable;
extern int rotatorAllocTag;
extern float lbl_80562F40;
#pragma push
#pragma small_data off
extern int sAmbientColorClassName;
extern int vtbl_AmbientColor;
#pragma pop
__declspec(section ".data") extern int sAmbientColorClassName;
__declspec(section ".data") extern int vtbl_AmbientColor;
/* Allocate and construct a 12-byte AmbientColor object: install its vtable and clear the two data fields. */
void createAmbientColor(void) {
    void *object = operatorNew(12, &sAmbientColorClassName);
    if (object != 0) {
        *(void **)object = &vtbl_AmbientColor;
        *(int *)((char *)object + 8) = 0;
        *(char *)((char *)object + 4) = 0;
    }
}

__declspec(section ".data") extern int shadowColorNameStr;
__declspec(section ".data") extern int shadowColorVtable;
// Allocate and initialize a 12-byte object: install shadowColorVtable at +0,
// clear the byte flag at +4 and the field at +8.
/* Allocate a 12-byte ShadowColor object (shadowColorNameStr tag) with shadowColorVtable and its fields cleared; twin of createSunIntensity. */ void createShadowColor(void) {
    void *object = operatorNew(12, &shadowColorNameStr);
    if (object != 0) {
        *(void **)object = &shadowColorVtable;
        *(int *)((char *)object + 8) = 0;
        *(char *)((char *)object + 4) = 0;
    }
}

/* Allocate and initialize a 12-byte SunIntensity object with vtable sunIntensityVtable. */
void createSunIntensity(void) {
    void *obj = operatorNew(0xC, &sunIntensityNameStr);
    if (obj != 0) {
        float zero = lbl_80562F40;
        *(void **)obj = &sunIntensityVtable;
        *(float *)((char *)obj + 8) = zero;
        *(char *)((char *)obj + 4) = 0;
    }
}

__declspec(section ".data") extern int fogColorNameStr;
__declspec(section ".data") extern int fogColorVtable;
/* Allocate a 12-byte FogColor object (fogColorNameStr tag) with fogColorVtable and its fields cleared; twin of createShadowColor. */
void createFogColor(void) {
    void *object = operatorNew(12, &fogColorNameStr);
    if (object != 0) {
        *(void **)object = &fogColorVtable;
        *(int *)((char *)object + 8) = 0;
        *(char *)((char *)object + 4) = 0;
    }
}

#pragma push
#pragma small_data off
/* Allocate an 8-byte "Rotator" object (tag rotatorAllocTag) and initialize its vtable/data fields. */
/* Allocate the 8-byte Rotator object (class tag "Rotator") and install its vtable and cleared int field. */ void createRotator(void) {
    void *rotator = operatorNew(8, &rotatorAllocTag);
    if (rotator != 0) {
        *(void **)rotator = rotatorVtable;
        *(int *)((char *)rotator + 4) = 0;
    }
}
#pragma push
#pragma scheduling invalid_target
/* Allocate an 8-byte CollisionSpace tagged "MultiFacing" and register its turn.tex texture slot. */ void *createTurnSignalSpace(void) {
    /* Allocate an 8-byte CollisionSpace object: set its vtable and load "turn.tex". */
    void *space = operatorNew(8, &sMultiFacingClassName);
    if (space) { *(void **)space = &gCollisionSpaceVtable; *(int *)((char *)space + 4) = RegisterTextureByName(&sTurnTextureName, 0); }
    return space;
}
#pragma pop
extern const char optTerrainAllocTag[];
extern const char optTerrainVtable[];
#pragma scheduling invalid_target
/* Allocate an "OptTerrain" object (4 bytes, heap tag "OptTerrain") and install its vtable; null when out of memory. */
void *createOptTerrain(void) {
    void **object = (void **)operatorNew(4, (void *)optTerrainAllocTag);
    if (object != 0) {
        *object = (void *)optTerrainVtable;
    }
    return object;
}
#pragma scheduling on

#pragma push
#pragma small_data off
/* Construct an XFader object (12 bytes): allocate it with tag "XFader", set its vtable, and clear two fields. */
/* Allocate the 12-byte XFader, install its vtable and clear its two int fields. */ void constructXFader(void) {
    extern int xFaderAllocTag;
    extern int xFaderVtable[];
#define XFader_name xFaderAllocTag
#define XFader_vtable xFaderVtable
    void *fader = operatorNew(0xC, &XFader_name);
    if (fader != 0) {
        *(void **)fader = &XFader_vtable;
        *(int *)((char *)fader + 4) = 0;
        *(int *)((char *)fader + 8) = 0;
    }
#undef XFader_name
#undef XFader_vtable
}

extern const char flareSourceAllocTag[];
extern const char flareSourceVtable[];
#pragma scheduling invalid_target
void *createFlareSource(void) {
    /* Allocate a 4-byte FlareSource tagged "FlareSource" and install its vtable. */
    void **flareSource = (void **)operatorNew(4, (void *)flareSourceAllocTag);
    if (flareSource != 0) {
        *flareSource = (void *)flareSourceVtable;
    }
    return flareSource;
}
void createWater(void) {
    /* Register the "Water" class: look up its 4-byte slot in the class
       registry and install its vtable there. */
    void **slot = (void **)operatorNew(4, (void *)&waterAllocTag);
    if (slot != 0) {
        *slot = (void *)&waterVtable;
    }
}
#pragma scheduling on
#pragma dont_inline off

/* Allocate a PinkTriangle instance (4 bytes, heap tag "PinkTriangle") and install its vtable; null when out of memory. */ void *createPinkTriangle(void) {
    /* Allocate a PinkTriangle instance (tag "PinkTriangle", 4 bytes) and point it at its vtable, pinkTriangleVtable. */
    void **object = (void **)operatorNew(4, (void *)&pinkTriangleAllocTag);
    if (object != 0) {
        *object = (void *)pinkTriangleVtable;
    }
    return (void *)object;
}

#pragma scheduling invalid_target
/* Allocate a FacingTest instance (4 bytes, heap tag "FacingTest") and install its vtable; null when out of memory. */ void *createFacingTest(void) {
    extern const char facingTestAllocTag[], facingTestVtable[];
    void **object = (void **)operatorNew(4, (void *)facingTestAllocTag);
    /* Allocate a FacingTest instance and point it at its vtable. */
    if (object != 0) {
        *object = (void *)facingTestVtable;
    }
    return (void *)object;
}
#pragma scheduling on

#pragma scheduling on

#pragma push
#pragma small_data off
/* Allocate an 8-byte "Scrolling" object and, if successful, set its vtable
 * pointer (scrollingVtable) and clear its field at offset +4. */
/* Create the Scrolling overlay object: allocate 8 bytes with the "Scrolling" resource tag, install the Scrolling vtable and clear its state word at +4. */ void createScrollingObject(void) {
#define kScrollingTag scrollingAllocTag
#define kScrollingVTable scrollingVtable
    void *scrolling;
    if ((scrolling = operatorNew(8, &kScrollingTag)) != 0) {
        *(void **)scrolling = &kScrollingVTable;
        *(int *)((char *)scrolling + 4) = 0;
    }
#undef kScrollingTag
#undef kScrollingVTable
}
#pragma pop
/* CodeWarrior scalar deleting destructor of one of this unit's small stateless effects: hands it to operator delete (fn_80128668 = MemFreeRing source 3) when the delete flag is positive, then returns it. */ int deleteObjectIfDeleting39(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* CodeWarrior deleting-destructor helper: free the object with the ring free helper when the delete flag is set, then return the object. */ int freeObjectOnDeleteFlag(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Water's scalar deleting destructor: hand the object to operator delete when the delete flag is set, then return it. */ int freeWaterObjectOnDeleteFlag(int water, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (water != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return water;
}

#pragma push
#pragma small_data off
/* CodeWarrior deleting-destructor helper: free the object with the ring free helper when the delete flag is set, then return the object. */ int freeObjectOnDeleteFlag2(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

#pragma push
#pragma small_data off
/* CodeWarrior deleting-destructor helper: free the object with the ring free helper when the delete flag is set, then return the object. */ int freeObjectOnDeleteFlag3(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) fn_80128668();
    return object;
}

/* CodeWarrior deleting-destructor helper: free the object with the ring free helper when the delete flag is set, then return the object. */ int freeObjectOnDeleteFlag4(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) fn_80128668();
    return object;
}

/* CodeWarrior deleting-destructor helper: free the object with the ring free helper when the delete flag is set, then return the object. */ int freeObjectOnDeleteFlag5(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* CodeWarrior deleting-destructor helper: free the object with the ring free helper when the delete flag is set, then return the object. */ int freeObjectOnDeleteFlag6(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* CodeWarrior deleting-destructor helper: free the object with the ring free helper when the delete flag is set, then return the object. */ int freeObjectOnDeleteFlag7(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Walks a linked list of model-instance nodes, updating each one's visibility/distance via DrawModelInstance. Node layout: +4 instance id, +0xC next. */ void drawModelInstanceList(void *unused, void *headNode) {
    /* Walks a linked list of model-instance nodes, updating each one's visibility/distance via DrawModelInstance. Node layout: +4 instance id, +0xC next. */
    void *curNode = headNode;
    while (curNode != 0) {
        DrawModelInstance(*(int *)((char *)curNode + 4));
        curNode = *(void **)((char *)curNode + 0xC);
    }
}

/* Draw the model instances of a cached model-instance tree: build the camera
 * basis and load the view volume from it (buildCameraBasis + applyViewBasisToRenderState), then
 * walk the node's left subtree, the node's own instance and its right subtree.
 * Tree node layout: +0 model handle (its +4 is the instance id), +4 left child,
 * +8 right child. */
void drawModelInstanceTree(void *arg0, void *root) {
    int basis[12];
    buildCameraBasis(&basis[0]);
    applyViewBasisToRenderState(&basis[0]);
    if (root != 0) {
        drawModelInstanceTreeUnrolled(*(int *)((char *)root + 4));
        DrawModelInstance(*(int *)((char *)*(void **)root + 4));
        drawModelInstanceTreeUnrolled(*(int *)((char *)root + 8));
    }
}

#pragma push
#pragma use_lmw_stmw off
/* In-order draw of the model-instance tree rooted at node, unrolled five levels deep (beyond that it recurses via itself). */ void drawModelInstanceTreeUnrolled(int node) {
    void *nL;
    void *nR;
    void *nLL;
    void *nLR;
    void *nRL;
    void *nRR;
    void *nLLL;
    void *nLLR;
    void *nLRL;
    void *nLRR;
    void *nRLL;
    void *nRLR;
    void *nRRL;
    void *nRRR;
    void *nLLLL;
    void *nLLLR;
    void *nLLRL;
    void *nLLRR;
    void *nLRLL;
    void *nLRLR;
    void *nLRRL;
    void *nLRRR;
    void *nRLLL;
    void *nRLLR;
    void *nRLRL;
    void *nRLRR;
    void *nRRLL;
    void *nRRLR;
    void *nRRRL;
    void *nRRRR;
    void *nLLLLL;
    void *nLLLLR;
    void *nLLLRL;
    void *nLLLRR;
    void *nLLRLL;
    void *nLLRLR;
    void *nLLRRL;
    void *nLLRRR;
    void *nLRLLL;
    void *nLRLLR;
    void *nLRLRL;
    void *nLRLRR;
    void *nLRRLL;
    void *nLRRLR;
    void *nLRRRL;
    void *nLRRRR;
    void *nRLLLL;
    void *nRLLLR;
    void *nRLLRL;
    void *nRLLRR;
    void *nRLRLL;
    void *nRLRLR;
    void *nRLRRL;
    void *nRLRRR;
    void *nRRLLL;
    void *nRRLLR;
    void *nRRLRL;
    void *nRRLRR;
    void *nRRRLL;
    void *nRRRLR;
    void *nRRRRL;
    void *nRRRRR;
    /* In-order walk of the model-instance tree rooted at `node`, unrolled five
 * levels deep: for each node recurse into its left child (+4), draw the
 * node's model instance (DrawModelInstance), then recurse into its right child
     * (+8); beyond five levels the walk restarts via drawModelInstanceTreeUnrolled. Local names
     * nL/nR/nLL/... encode the left/right path from this root. */
    if ((void *)node != 0) {
        nL = *(void **)((char *)(void *)node + 4);
        if (nL != 0) {
            nLL = *(void **)((char *)nL + 4);
            if (nLL != 0) {
                nLLL = *(void **)((char *)nLL + 4);
                if (nLLL != 0) {
                    nLLLL = *(void **)((char *)nLLL + 4);
                    if (nLLLL != 0) {
                        nLLLLL = *(void **)((char *)nLLLL + 4);
                        if (nLLLLL != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLLLLL + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nLLLLL) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLLLLL + 8));
                        }
                        DrawModelInstance(*(int *)((char *)(*(void **)nLLLL) + 4));
                        nLLLLR = *(void **)((char *)nLLLL + 8);
                        if (nLLLLR != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLLLLR + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nLLLLR) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLLLLR + 8));
                        }
                    }
                    DrawModelInstance(*(int *)((char *)(*(void **)nLLL) + 4));
                    nLLLR = *(void **)((char *)nLLL + 8);
                    if (nLLLR != 0) {
                        nLLLRL = *(void **)((char *)nLLLR + 4);
                        if (nLLLRL != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLLLRL + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nLLLRL) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLLLRL + 8));
                        }
                        DrawModelInstance(*(int *)((char *)(*(void **)nLLLR) + 4));
                        nLLLRR = *(void **)((char *)nLLLR + 8);
                        if (nLLLRR != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLLLRR + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nLLLRR) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLLLRR + 8));
                        }
                    }
                }
                DrawModelInstance(*(int *)((char *)(*(void **)nLL) + 4));
                nLLR = *(void **)((char *)nLL + 8);
                if (nLLR != 0) {
                    nLLRL = *(void **)((char *)nLLR + 4);
                    if (nLLRL != 0) {
                        nLLRLL = *(void **)((char *)nLLRL + 4);
                        if (nLLRLL != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLLRLL + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nLLRLL) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLLRLL + 8));
                        }
                        DrawModelInstance(*(int *)((char *)(*(void **)nLLRL) + 4));
                        nLLRLR = *(void **)((char *)nLLRL + 8);
                        if (nLLRLR != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLLRLR + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nLLRLR) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLLRLR + 8));
                        }
                    }
                    DrawModelInstance(*(int *)((char *)(*(void **)nLLR) + 4));
                    nLLRR = *(void **)((char *)nLLR + 8);
                    if (nLLRR != 0) {
                        nLLRRL = *(void **)((char *)nLLRR + 4);
                        if (nLLRRL != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLLRRL + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nLLRRL) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLLRRL + 8));
                        }
                        DrawModelInstance(*(int *)((char *)(*(void **)nLLRR) + 4));
                        nLLRRR = *(void **)((char *)nLLRR + 8);
                        if (nLLRRR != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLLRRR + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nLLRRR) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLLRRR + 8));
                        }
                    }
                }
            }
            DrawModelInstance(*(int *)((char *)(*(void **)nL) + 4));
            nLR = *(void **)((char *)nL + 8);
            if (nLR != 0) {
                nLRL = *(void **)((char *)nLR + 4);
                if (nLRL != 0) {
                    nLRLL = *(void **)((char *)nLRL + 4);
                    if (nLRLL != 0) {
                        nLRLLL = *(void **)((char *)nLRLL + 4);
                        if (nLRLLL != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLRLLL + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nLRLLL) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLRLLL + 8));
                        }
                        DrawModelInstance(*(int *)((char *)(*(void **)nLRLL) + 4));
                        nLRLLR = *(void **)((char *)nLRLL + 8);
                        if (nLRLLR != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLRLLR + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nLRLLR) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLRLLR + 8));
                        }
                    }
                    DrawModelInstance(*(int *)((char *)(*(void **)nLRL) + 4));
                    nLRLR = *(void **)((char *)nLRL + 8);
                    if (nLRLR != 0) {
                        nLRLRL = *(void **)((char *)nLRLR + 4);
                        if (nLRLRL != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLRLRL + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nLRLRL) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLRLRL + 8));
                        }
                        DrawModelInstance(*(int *)((char *)(*(void **)nLRLR) + 4));
                        nLRLRR = *(void **)((char *)nLRLR + 8);
                        if (nLRLRR != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLRLRR + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nLRLRR) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLRLRR + 8));
                        }
                    }
                }
                DrawModelInstance(*(int *)((char *)(*(void **)nLR) + 4));
                nLRR = *(void **)((char *)nLR + 8);
                if (nLRR != 0) {
                    nLRRL = *(void **)((char *)nLRR + 4);
                    if (nLRRL != 0) {
                        nLRRLL = *(void **)((char *)nLRRL + 4);
                        if (nLRRLL != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLRRLL + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nLRRLL) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLRRLL + 8));
                        }
                        DrawModelInstance(*(int *)((char *)(*(void **)nLRRL) + 4));
                        nLRRLR = *(void **)((char *)nLRRL + 8);
                        if (nLRRLR != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLRRLR + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nLRRLR) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLRRLR + 8));
                        }
                    }
                    DrawModelInstance(*(int *)((char *)(*(void **)nLRR) + 4));
                    nLRRR = *(void **)((char *)nLRR + 8);
                    if (nLRRR != 0) {
                        nLRRRL = *(void **)((char *)nLRRR + 4);
                        if (nLRRRL != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLRRRL + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nLRRRL) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLRRRL + 8));
                        }
                        DrawModelInstance(*(int *)((char *)(*(void **)nLRRR) + 4));
                        nLRRRR = *(void **)((char *)nLRRR + 8);
                        if (nLRRRR != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLRRRR + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nLRRRR) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nLRRRR + 8));
                        }
                    }
                }
            }
        }
        DrawModelInstance(*(int *)((char *)(*(void **)(void *)node) + 4));
        nR = *(void **)((char *)(void *)node + 8);
        if (nR != 0) {
            nRL = *(void **)((char *)nR + 4);
            if (nRL != 0) {
                nRLL = *(void **)((char *)nRL + 4);
                if (nRLL != 0) {
                    nRLLL = *(void **)((char *)nRLL + 4);
                    if (nRLLL != 0) {
                        nRLLLL = *(void **)((char *)nRLLL + 4);
                        if (nRLLLL != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRLLLL + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nRLLLL) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRLLLL + 8));
                        }
                        DrawModelInstance(*(int *)((char *)(*(void **)nRLLL) + 4));
                        nRLLLR = *(void **)((char *)nRLLL + 8);
                        if (nRLLLR != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRLLLR + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nRLLLR) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRLLLR + 8));
                        }
                    }
                    DrawModelInstance(*(int *)((char *)(*(void **)nRLL) + 4));
                    nRLLR = *(void **)((char *)nRLL + 8);
                    if (nRLLR != 0) {
                        nRLLRL = *(void **)((char *)nRLLR + 4);
                        if (nRLLRL != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRLLRL + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nRLLRL) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRLLRL + 8));
                        }
                        DrawModelInstance(*(int *)((char *)(*(void **)nRLLR) + 4));
                        nRLLRR = *(void **)((char *)nRLLR + 8);
                        if (nRLLRR != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRLLRR + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nRLLRR) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRLLRR + 8));
                        }
                    }
                }
                DrawModelInstance(*(int *)((char *)(*(void **)nRL) + 4));
                nRLR = *(void **)((char *)nRL + 8);
                if (nRLR != 0) {
                    nRLRL = *(void **)((char *)nRLR + 4);
                    if (nRLRL != 0) {
                        nRLRLL = *(void **)((char *)nRLRL + 4);
                        if (nRLRLL != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRLRLL + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nRLRLL) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRLRLL + 8));
                        }
                        DrawModelInstance(*(int *)((char *)(*(void **)nRLRL) + 4));
                        nRLRLR = *(void **)((char *)nRLRL + 8);
                        if (nRLRLR != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRLRLR + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nRLRLR) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRLRLR + 8));
                        }
                    }
                    DrawModelInstance(*(int *)((char *)(*(void **)nRLR) + 4));
                    nRLRR = *(void **)((char *)nRLR + 8);
                    if (nRLRR != 0) {
                        nRLRRL = *(void **)((char *)nRLRR + 4);
                        if (nRLRRL != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRLRRL + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nRLRRL) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRLRRL + 8));
                        }
                        DrawModelInstance(*(int *)((char *)(*(void **)nRLRR) + 4));
                        nRLRRR = *(void **)((char *)nRLRR + 8);
                        if (nRLRRR != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRLRRR + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nRLRRR) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRLRRR + 8));
                        }
                    }
                }
            }
            DrawModelInstance(*(int *)((char *)(*(void **)nR) + 4));
            nRR = *(void **)((char *)nR + 8);
            if (nRR != 0) {
                nRRL = *(void **)((char *)nRR + 4);
                if (nRRL != 0) {
                    nRRLL = *(void **)((char *)nRRL + 4);
                    if (nRRLL != 0) {
                        nRRLLL = *(void **)((char *)nRRLL + 4);
                        if (nRRLLL != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRRLLL + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nRRLLL) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRRLLL + 8));
                        }
                        DrawModelInstance(*(int *)((char *)(*(void **)nRRLL) + 4));
                        nRRLLR = *(void **)((char *)nRRLL + 8);
                        if (nRRLLR != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRRLLR + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nRRLLR) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRRLLR + 8));
                        }
                    }
                    DrawModelInstance(*(int *)((char *)(*(void **)nRRL) + 4));
                    nRRLR = *(void **)((char *)nRRL + 8);
                    if (nRRLR != 0) {
                        nRRLRL = *(void **)((char *)nRRLR + 4);
                        if (nRRLRL != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRRLRL + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nRRLRL) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRRLRL + 8));
                        }
                        DrawModelInstance(*(int *)((char *)(*(void **)nRRLR) + 4));
                        nRRLRR = *(void **)((char *)nRRLR + 8);
                        if (nRRLRR != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRRLRR + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nRRLRR) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRRLRR + 8));
                        }
                    }
                }
                DrawModelInstance(*(int *)((char *)(*(void **)nRR) + 4));
                nRRR = *(void **)((char *)nRR + 8);
                if (nRRR != 0) {
                    nRRRL = *(void **)((char *)nRRR + 4);
                    if (nRRRL != 0) {
                        nRRRLL = *(void **)((char *)nRRRL + 4);
                        if (nRRRLL != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRRRLL + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nRRRLL) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRRRLL + 8));
                        }
                        DrawModelInstance(*(int *)((char *)(*(void **)nRRRL) + 4));
                        nRRRLR = *(void **)((char *)nRRRL + 8);
                        if (nRRRLR != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRRRLR + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nRRRLR) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRRRLR + 8));
                        }
                    }
                    DrawModelInstance(*(int *)((char *)(*(void **)nRRR) + 4));
                    nRRRR = *(void **)((char *)nRRR + 8);
                    if (nRRRR != 0) {
                        nRRRRL = *(void **)((char *)nRRRR + 4);
                        if (nRRRRL != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRRRRL + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nRRRRL) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRRRRL + 8));
                        }
                        DrawModelInstance(*(int *)((char *)(*(void **)nRRRR) + 4));
                        nRRRRR = *(void **)((char *)nRRRR + 8);
                        if (nRRRRR != 0) {
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRRRRR + 4));
                            DrawModelInstance(*(int *)((char *)(*(void **)nRRRRR) + 4));
                            drawModelInstanceTreeUnrolled(*(int *)((char *)nRRRRR + 8));
                        }
                    }
                }
            }
        }
    }
}
#pragma use_lmw_stmw reset
#pragma pop

/* AxisFacing's Draw method (vtable axisFacingVtable slot +0x20): builds a camera-facing
 * basis, applies it to the render state via applyViewBasisToRenderState, then draws every draw node
 * in the list rooted at node (model instance id at +4, next node at +0xC). */
void drawAxisFacing(void *unused, void *node) {
    extern int buildCameraBasis(void *);
    extern int applyViewBasisToRenderState(void *);
    int stack[12];
    void *p = node;

    buildCameraBasis(&stack[0]);
    applyViewBasisToRenderState(&stack[0]);
    goto check;

body:
    DrawModelInstance(*(int *)((char *)p + 4));
    p = *(void **)((char *)p + 0xC);

check:
    if (p != 0) {
        goto body;
    }
}

/* PointFacing's Draw method (vtable pointFacingVtable slot +0x20): builds a camera-facing
 * basis, applies it to the render state via applyViewBasisToRenderState, then draws
 * every draw node in the list rooted at node (model instance id at +4, next at +0xC). */
void drawPointFacing(void *unused, void *node) {
    extern int buildCameraBasis(void *);
    extern int applyViewBasisToRenderState(void *);
    int stack[12];
    void *p = node;

    buildCameraBasis(&stack[0]);
    applyViewBasisToRenderState(&stack[0]);
    goto check;

body:
    DrawModelInstance(*(int *)((char *)p + 4));
    p = *(void **)((char *)p + 0xC);

check:
    if (p != 0) {
        goto body;
    }
}

#pragma push
#pragma small_data off
#pragma processor 750
#pragma use_lmw_stmw off
void *__dt__14CollisionSpaceFv_801F2E24(void *arg0, int arg1) {
    /* Scalar-deleting destructor for CollisionSpace: reset vtable, destroy owned subobject, and optionally free. */
    if (arg0 != 0) {
        *(void **)arg0 = &gCollisionSpaceVtable;
        releaseTextureRef(*(void **)((char *)arg0 + 4));
        if (arg1 > 0)
            fn_80128668(arg0);
    }
    return arg0;
}
/* Draw a linked list of camera-facing billboard quads: pick one of 32 sprite frames (8x4 atlas) by the camera-to-position angle, build a camera-aligned quad and submit it as two triangles. */ void drawCameraFacingBillboards(void *drawState, void *entryHead) {
    extern float floatAtan2(void);
    extern void normalizeVectorInPlace(void *);
    extern void vec3Assign(float *,float *);
    extern void copyBillboardVertex(unsigned int *,unsigned int *);
    extern float lbl_80562F48, lbl_80562F50, lbl_80562F54, lbl_80562F58, lbl_80562F5C, lbl_80562F60, lbl_80562F64;
    extern unsigned short billboardQuadIndices[6];
    extern float *setLightAttenuation(void *, float, float, float);
    extern unsigned int packRGBAColor(int,int,int,int);
    extern void noopVec3ElementInit(void *);
    extern void vec3_sub(void *,void *,void *);
    extern void mat3x4Copy(void *,void *);
    extern int vec3Copy();
    extern void transformPoint(void *,void *,void *);
    extern void DrawList_ResetAndBeginMode2(int);
    extern void DrawList_SubmitTriangles(void *,int,void *,int);
    extern void DrawList_RestoreNormalMode(void);
    unsigned int vertices[4][6];
    float matrix[12];
    unsigned int base[6];
    float t4[3],t3[3],t2[3],t1[3],t0[3];
    unsigned short indices[6];
    float dirToPos[3];
    float scale2 = lbl_80562F58, scale3 = lbl_80562F5C, scale0 = lbl_80562F50, scale1 = lbl_80562F54;
    register void *position;
    void *entry = entryHead;
    while (entry != 0) {
        void *camera = DrawList_getCurrentMatrix();
        int spriteFrame;
        float v1,v,u1,u;
        noopVec3ElementInit(dirToPos);
        position = (char *)entry + 0x20;
        vec3_sub(dirToPos,position,(char *)camera + 0x24);
        normalizeVectorInPlace(dirToPos);
        spriteFrame = (int)(32.0f * (-((float (*)(float,float))floatAtan2)(dirToPos[0],dirToPos[2]) / 6.2831855f));
        if (spriteFrame < 0) spriteFrame += 32;
        u = 0.125f * (float)(spriteFrame % 8);
        v = 0.25f * (float)(spriteFrame / 8);
        u1 = 0.125f + u;
        v1 = 0.25f + v;
        vec3Assign((float *)base,setLightAttenuation(t0,lbl_80562F40,lbl_80562F40,lbl_80562F40));
        ((float *)base)[4]=u;
        ((float *)base)[5]=v;
        base[3]=packRGBAColor(255,255,255,255);
        copyBillboardVertex(vertices[0],base);
        copyBillboardVertex(vertices[1],base);
        copyBillboardVertex(vertices[2],base);
        copyBillboardVertex(vertices[3],base);
        *(struct BillboardIndices *)indices = *(struct BillboardIndices *)billboardQuadIndices;
        ((float *)vertices[3])[4]=u1;
        ((float *)vertices[1])[4]=u1;
        ((float *)vertices[3])[5]=v1;
        ((float *)vertices[2])[5]=v1;
        mat3x4Copy(matrix,camera);
        vec3Copy(matrix+9,position);
        transformPoint(vertices[0],setLightAttenuation(t1,lbl_80562F60,lbl_80562F44,lbl_80562F40),matrix);
        transformPoint(vertices[1],setLightAttenuation(t2,lbl_80562F64,lbl_80562F44,lbl_80562F40),matrix);
        transformPoint(vertices[2],setLightAttenuation(t3,lbl_80562F60,lbl_80562F48,lbl_80562F40),matrix);
        transformPoint(vertices[3],setLightAttenuation(t4,lbl_80562F64,lbl_80562F48,lbl_80562F40),matrix);
        DrawList_ResetAndBeginMode2(*(int *)((char *)drawState+4));
        DrawList_SubmitTriangles(vertices,4,indices,6);
        DrawList_RestoreNormalMode();
        entry=*(void **)((char *)entry+12);
    }
}
#pragma pop

#pragma pop
/* Copy one 24-byte billboard vertex template (four attribute words followed by two UV
   floats) from the source record into the destination vertex. */
/* Copy one 24-byte billboard vertex template (four attribute words, then two UV floats) from srcRecord into dst. */ void copyBillboardVertex(unsigned int *dst, unsigned int *srcRecord) {
    unsigned int word3, word2, word1, word0;
    float float1, float0;
    volatile unsigned int *srcWords = (volatile unsigned int *)srcRecord;
    volatile float *srcFloats = (volatile float *)((char *)srcRecord + 16);
    word0 = srcWords[0];
    word1 = srcWords[1];
    word2 = srcWords[2];
    word3 = srcWords[3];
    float0 = srcFloats[0];
    float1 = srcFloats[1];
    dst[0] = word0;
    dst[1] = word1;
    dst[2] = word2;
    dst[3] = word3;
    ((float *)dst)[4] = float0;
    ((float *)dst)[5] = float1;
}

/* Copy a 3-component (12-byte) float vector from src into dst. */ void vec3Assign(float *dst, float *src) {
    /* Copy a 3-component (12-byte) float vector from src into dst. */
    float z, y, x;
    x = src[0];
    y = src[1];
    z = src[2];
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}

/* atan2 wrapper: callers cast this to float(float,float); the two floats stay in
 * f1/f2 and pass straight to atan2Thunk, whose double result is rounded here. */
float floatAtan2(void) {
    return atan2Thunk();
}

// Normalize a 3D vector in place.
/* Normalize a 3D vector in place via PSVECNormalize(v, v). */ void normalizeVectorInPlace(void *v) {
    PSVECNormalize(v, v);
}

/* Destroy a Sky object: clear its +0x3C flag and free it through the heap helper when shouldFree is set; returns the object. */ void *destroySky(void *obj, int shouldFree) {
    /* Clear the object's field at +0x3C; optionally free the object. */
    if (obj != 0) {
        *(int *)((char *)obj + 0x3C) = 0;
        if (shouldFree > 0) fn_80128668();
    }
    return obj;
}

#pragma optimize_for_size on
/* Byte-swap every float word in the 32-plane table at offset 0x2C of a SkyResource (big-endian to host order). */ void byteSwapSkyPlanes(int unused, unsigned char *data) {
    /* Byte-swap each 4-byte word in the 0x200-byte table at offset 0x2C of data (32 blocks of 16 bytes). */
    unsigned char *plane = data + 0x2C;
    int planeIndex;
    for (planeIndex = 0; planeIndex < 0x20; planeIndex++) {
        unsigned char temp;
        temp = plane[0]; plane[0] = plane[3]; plane[3] = temp;
        temp = plane[1]; plane[1] = plane[2]; plane[2] = temp;
        temp = plane[4]; plane[4] = plane[7]; plane[7] = temp;
        temp = plane[5]; plane[5] = plane[6]; plane[6] = temp;
        temp = plane[8]; plane[8] = plane[0xB]; plane[0xB] = temp;
        temp = plane[9]; plane[9] = plane[0xA]; plane[0xA] = temp;
        temp = plane[0xC]; plane[0xC] = plane[0xF]; plane[0xF] = temp;
        temp = plane[0xD]; plane[0xD] = plane[0xE]; plane[0xE] = temp;
        plane += 0x10;
    }
}
#pragma optimize_for_size reset
/* Set a Sky object's alive flag at +0x3C (the one destroySky clears) to flag. */ void setSkyFlag(void *sky, int flag) {
    /* Set the object's field at +0x3C (the one destroySky clears) to value. */
    *(int *)((char *)sky + 0x3C) = flag;
}

extern float lbl_80562F64, lbl_80562F70;
extern double cos(double);
extern float getPlayerProgress(int);
extern void MRModel_SubmitInstanceAt(int, void *, int, int);

/* One of the 32 direction planes of the sky dome: the normal and the angle
 * around it the plane covers. */
struct SkyPlane {
    float normal[3];
    float angle;
};

/* The resource a Sky draws: the model to draw (+0x04) and the 32 direction
 * planes at +0x2C, which byteSwapSkyPlanes byte-swaps after loading. */
struct SkyResource {
    int unk_00;
    int model;
    int pad_08[9];
    struct SkyPlane planes[32];
};

/* The sky: a 3x4 matrix (rotation at +0x0C, position at +0x30, which is kept on
 * the camera) and the resource to draw. */
struct Sky {
    void *vtable;
    int planeCount;               /* planes the camera looks along */
    int mode;                     /* 1 tests every plane, anything else takes all */
    float matrix[12];
    struct SkyResource *resource;
};

/* The 3x4 camera matrix of DrawList_getCurrentMatrix: three basis columns, then the position. */
struct Camera {
    float basis[6];
    float viewAxis[3];            /* the axis the camera looks along */
    float position[3];
};

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma opt_loop_invariants off
void updateSkyPlaneMask(struct Sky *sky) {
    /* Works out which of the sky dome's 32 direction planes the camera looks
     * along: a plane counts when the camera's view axis lies nearer to its
     * normal than the plane's own angle, widened by the scene's sky parameter.
     * The sky's matrix keeps its position on the camera, and the matrix goes to
     * the sky model together with the mask of the planes that counted. */
    float baseAngle, dot;
    struct SkyPlane *plane;
    struct SkyPlane *anglePlane;
    struct Camera *camera;
    int mask;
    unsigned int i;
    sky->planeCount = 0;
    if (sky->resource != 0 && sky->mode != 0) {
        camera = (struct Camera *)DrawList_getCurrentMatrix();
        sky->matrix[9] = camera->position[0];
        anglePlane = (struct SkyPlane *)sky->resource;   /* the resource; its planes start at +0x2C */
        sky->matrix[10] = camera->position[1];
        plane = (struct SkyPlane *)((char *)anglePlane + 0x2C);
        sky->matrix[11] = camera->position[2];
        if (sky->mode == 1) {
            mask = 1;
            baseAngle = lbl_80562F64 * (lbl_80562F70 * getPlayerProgress(-1));
            i = 0;
            anglePlane = plane;
            do {
                dot = PSVECDotProduct(camera->viewAxis, plane->normal);
                if (dot > (float)cos(baseAngle + anglePlane->angle)) {
                    mask |= 1 << i;
                    sky->planeCount = sky->planeCount + 1;
                }
                i++;
                plane = plane + 1;
                anglePlane = anglePlane + 1;
            } while (i < 0x20);
        } else {
            sky->planeCount = 0x20;
            mask = -1;
        }
        MRModel_SubmitInstanceAt(sky->resource->model, sky->matrix, -1, mask);
    }
}
#pragma pop
/* Sun's byte-swap virtual: reverse each of the four words of the serialized param block's raw 16-byte value field (at +0x2C via getTMHParamValueField), big-endian resource to little-endian. */
void sunByteSwap(void *self, int source) {
    extern int *getTMHParamValueField(int);
    unsigned char *bytes = (unsigned char *)getTMHParamValueField(source);
    unsigned char tmp;
    tmp = bytes[0]; bytes[0] = bytes[3]; bytes[3] = tmp;
    tmp = bytes[1]; bytes[1] = bytes[2]; bytes[2] = tmp;
    tmp = bytes[4]; bytes[4] = bytes[7]; bytes[7] = tmp;
    tmp = bytes[5]; bytes[5] = bytes[6]; bytes[6] = tmp;
    tmp = bytes[8]; bytes[8] = bytes[11]; bytes[11] = tmp;
    tmp = bytes[9]; bytes[9] = bytes[10]; bytes[10] = tmp;
    tmp = bytes[12]; bytes[12] = bytes[15]; bytes[15] = tmp;
    tmp = bytes[13]; bytes[13] = bytes[14]; bytes[14] = tmp;
}

#pragma small_data off
__declspec(section ".data") extern int sunVtable;
/* Scalar-deleting destructor for PSSystem::SeqHeap: restores the vtable, tears down
 * associated state, and optionally frees the object storage. */
void *__dt__Q28PSSystem7SeqHeapFv_801F3460(void *this_, int shouldDelete) {
    if (this_ != 0) {
        *(void **)this_ = &sunVtable;
        setLightAmbientColor(-1, &sunVtable);
        if (shouldDelete > 0) fn_80128668(this_);
    }
    return this_;
}
#pragma small_data on
/* Copies a transform record's id and x/y/z values from the indexed source data. */
void copyTransformFromParam(void *destRecord, int paramIndex) {
    extern int *getTMHParamValueField(int);
    int *source = getTMHParamValueField(paramIndex);
    *(int *)((char *)destRecord + 0x10) = source[0];
    *(float *)((char *)destRecord + 4) = ((float *)source)[1];
    *(float *)((char *)destRecord + 8) = ((float *)source)[2];
    *(float *)((char *)destRecord + 0xC) = ((float *)source)[3];
}

#pragma push
#pragma processor 750
void fn_801F3514(void *arg0)
{
  extern float lbl_80562F44;
  extern float lbl_80562F48;
  extern float lbl_80562F8C;
  extern float lbl_8055EC04;
  extern char lbl_8033ABC4[];
  extern char lbl_8033ABF0[];
  extern char lbl_8033AC18[];
  extern int *getWeatherState();
  extern int setLightAmbientColor();
  extern int setSunFlareColor();
  extern int DrawList_setGlobalDirection();
  extern void Abend_Log(const char *, ...);
  extern double mslSqrt(float);
  extern double atan(double);
  extern double sin(double);
  extern double cos(double);
  float v[3];
  register float f30;
  float f31;
  char *p = (char *) arg0;
  if ((*((int *) (p + 0x10))) == 0)
  {
    *((int *) (p + 0x10)) = 0xFDFEE7;
    *((float *) (p + 4)) = 0.0f;
    *((float *) (p + 8)) = 250.0f;
    *((float *) (p + 0xC)) = -150.0f;
    Abend_Log(lbl_8033ABC4);
  }
  if ((*getWeatherState()) == 1)
  {
    *((int *) (p + 0x10)) = 0x75889B;
    *((float *) (p + 4)) = 0.0f;
    *((float *) (p + 8)) = 100.0f;
    *((float *) (p + 0xC)) = 30.0f;
  }
  setLightAmbientColor(*((int *) (p + 0x10)));
  setSunFlareColor(*((int *) (p + 0x10)));
  v[0] = (*((float *) (p + 4))) * lbl_80562F48;
  v[1] = (*((float *) (p + 8))) * lbl_80562F48;
  v[2] = (*((float *) (p + 0xC))) * lbl_80562F48;
  PSVECNormalize(v, v);
  {
    float z2 = v[2] * v[2];
    float x2 = v[0] * v[0];
    f30 = (float) mslSqrt(x2 + z2);
  }
  f31 = -v[1];
  if (((float) atan(f31 / f30)) < lbl_8055EC04)
  {
    Abend_Log(lbl_8033AC18, (180.0f * ((float) atan(f31 / f30))) / 3.1415927f, (180.0f * lbl_8055EC04) / 3.1415927f);
    v[0] = v[0] * (((float) cos(lbl_8055EC04)) / f30);
    v[1] = -((float) sin(lbl_8055EC04));
    v[2] = v[2] * (((float) cos(lbl_8055EC04)) / f30);
  }
  Abend_Log(lbl_8033ABF0, 0.5f + ((lbl_80562F8C * (-v[0])) / (lbl_80562F44 + ((0, -v[1])))), 0.5f + ((lbl_80562F8C * (-v[2])) / (lbl_80562F44 + (-v[1]))));
  DrawList_setGlobalDirection(v);
}
#pragma pop
/* Advance the sun/flare position by the velocity vector stored at +4 of the object (tail-call into updateSunFlarePosition). */
/* Sun object update: hands the object's direction vector (+0x4) to the shared sun/lens-flare updater. */ void updateSunFlareDirection(int sunObject) {
    updateSunFlarePosition(sunObject + 4);
}

/* CodeWarrior deleting-destructor helper: free the object with the ring free helper when the delete flag is set, then return the object. */ int freeObjectOnDeleteFlag8(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree
     * when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) fn_80128668();
    return object;
}

extern int *getTMHParamValueField(int);
extern int fn_80128668(void);
extern int *getWeatherState(void);
extern int setDrawListColor(int);
/* Load method for a 4-byte TMH render parameter: copy the raw value word from the source parameter block into this parameter's value field and mark it loaded. */ void loadTmhValueParam(void *self, int params) {
    /* Load method for a 4-byte TMH render parameter: copy the raw value word
     * from the source parameter block (offset 0x2C, via getTMHParamValueField) into this
     * parameter's value field and mark it loaded, so a later accessor uses the
     * value instead of a default. */
    struct TmhValueParam {
        void *vtable;         /* 0x00 */
        unsigned char loaded; /* 0x04: the value below is set */
        int value;            /* 0x08 */
    } *param = (struct TmhValueParam *)self;

    param->value = *getTMHParamValueField(params);
    param->loaded = 1;
}

/* Set the draw/text color: a dim gray when the current state is 1, otherwise a lighter gray. */
/* Set the draw-list color from the weather: a dim gray (0xFF646464) while it is raining (WeatherState.precipType == PRECIP_RAIN), otherwise a lighter gray (0xFF909090). */ void setWeatherDrawColor(void) {
    if (*getWeatherState() == 1) {
        setDrawListColor(0xFF646464);
        return;
    }
    setDrawListColor(0xFF909090);
}

#pragma scheduling invalid_target
/* Fatal abort: panics with "AmbientColorTMH: shouldn't draw!" when an ambient-color TMH is drawn unexpectedly. */ void panicAmbientColorDrawn(void) {
#define kAmbientColorPanic lbl_8033ABA0 /* "AmbientColorTMH: shouldn't draw!" */
    /* Fatal abort: an AmbientColorTMH was drawn when it shouldn't have been. */
    Abend_Panic(kAmbientColorPanic);
#undef kAmbientColorPanic
}
/* CodeWarrior deleting-destructor helper: when the delete flag is set, free the object through the ring free helper (allocation source 3), then return it. */ int freeObjectOnDeleteFlag9(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Load method for a 4-byte TMH render parameter: copy the raw value word from the source parameter block into this parameter's value field and mark it loaded. */ void loadTmhIntParam(void *self, int params) {
    /* Copy the 4-byte value at offset 0x2C of src into dst+8 and mark dst as initialized. */
    *(int *)((char *)self + 8) = *getTMHParamValueField(params);
    *(char *)((char *)self + 4) = 1;
}

/* One 4-byte word of a render parameter block's raw 16-byte value field (the
   field at +0x2C that getTMHParamValueField returns), addressed byte by byte so its byte
   order can be flipped. */
struct ValueWordBytes { unsigned char b[4]; };

/* ShadowColorTMH's byte-swap method: reverse the byte order of each of the
   four words of the source parameter block's raw value field at +0x2C. */
void shadowColorByteSwap(void *self, int source) {
    extern int *getTMHParamValueField(int);
    struct ValueWordBytes *words = (struct ValueWordBytes *)getTMHParamValueField(source);
    unsigned char tmp;
    tmp = words[0].b[0]; words[0].b[0] = words[0].b[3]; words[0].b[3] = tmp;
    tmp = words[0].b[1]; words[0].b[1] = words[0].b[2]; words[0].b[2] = tmp;
    tmp = words[1].b[0]; words[1].b[0] = words[1].b[3]; words[1].b[3] = tmp;
    tmp = words[1].b[1]; words[1].b[1] = words[1].b[2]; words[1].b[2] = tmp;
    tmp = words[2].b[0]; words[2].b[0] = words[2].b[3]; words[2].b[3] = tmp;
    tmp = words[2].b[1]; words[2].b[1] = words[2].b[2]; words[2].b[2] = tmp;
    tmp = words[3].b[0]; words[3].b[0] = words[3].b[3]; words[3].b[3] = tmp;
    tmp = words[3].b[1]; words[3].b[1] = words[3].b[2]; words[3].b[2] = tmp;
}

/* Installs the shadow-volume handle from the param block (+8) when its loaded flag (+4) is set, otherwise resets it to the invalid-handle sentinel. */ void applyShadowVolumeHandle(void *params) {
    extern int setShadowVolumeHandle(int);
    /* Install the shadow-volume handle from the parameter block (+8) when its
     * flag byte (+4) is set, otherwise reset it to the invalid-handle sentinel. */
    if (*(unsigned char *)((char *)params + 4) != 0) {
        setShadowVolumeHandle(*(int *)((char *)params + 8));
    } else {
        setShadowVolumeHandle(0x80000000);
    }
}

#pragma scheduling invalid_target
/* Panics ("ShadowColorTMH: shouldn't draw!") if the shadow-color TMH is drawn when it shouldn't be. */ void shadowColorTMHPanic(void) {
    /* Panics ("ShadowColorTMH: shouldn't draw!") if the shadow-color TMH is drawn when it shouldn't be. */
    Abend_Panic(sShadowColorPanic);
}

/* CodeWarrior scalar deleting destructor of the ShadowColorTMH render parameter: hands it to operator delete (fn_80128668 = MemFreeRing source 3) when the delete flag is positive, then returns it. */ int deleteShadowColorTmh(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

void sunIntensityByteSwap(void *self, int params) {
    /* Byte-swap four 4-byte words at offset 0x2C of the given object. */
    extern int *getTMHParamValueField(int);
    unsigned char *data = (unsigned char *)getTMHParamValueField(params);
    unsigned char tmp;
    tmp = data[0]; data[0] = data[3]; data[3] = tmp;
    tmp = data[1]; data[1] = data[2]; data[2] = tmp;
    tmp = data[4]; data[4] = data[7]; data[7] = tmp;
    tmp = data[5]; data[5] = data[6]; data[6] = tmp;
    tmp = data[8]; data[8] = data[11]; data[11] = tmp;
    tmp = data[9]; data[9] = data[10]; data[10] = tmp;
    tmp = data[12]; data[12] = data[15]; data[15] = tmp;
    tmp = data[13]; data[13] = data[14]; data[14] = tmp;
}

/* SunIntensityTMH load method: take the intensity byte from the source param block's raw value field, normalize to 0..1 at +8, and mark the value loaded for applySunFlareIntensity. */ void loadSunFlareIntensity(void *self, int source) {
    extern int *getTMHParamValueField(int);
    unsigned char byte;
    float value;
    byte = (unsigned char)*getTMHParamValueField(source);
    value = (float)byte;
    *(unsigned char *)((char *)self + 4) = 1;
    *(float *)((char *)self + 8) = value / 255.0f;
}

/* SunIntensityTMH apply method: feed setSunFlareIntensity the param's loaded intensity (+8) when its flag (+4) is set, otherwise the default 1.0f. */ float applySunFlareIntensity(void *intensityParam) {
    extern float setSunFlareIntensity(float);
    /* Apply the value from params (+8) when its override flag (+4) is set, otherwise the default 1.0. */
    if (*(unsigned char *)((char *)intensityParam + 4) != 0) {
        return setSunFlareIntensity(*(float *)((char *)intensityParam + 8));
    }
    return setSunFlareIntensity(lbl_80562F44);
}

#pragma scheduling invalid_target
extern const char lbl_8033AB5C[];
/* Panic with "SunIntensityTMH: shouldn't draw!" when this TMH entry is drawn. */ int panicSunIntensityTMHDrawn(void) {
    /* Log the "SunIntensityTMH: shouldn't draw!" warning. */
    return Abend_Panic(lbl_8033AB5C);
}

int deleteAndReturnObject(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: when object is non-null and deleteFlag is positive,
       release it via the C++ deallocator fn_80128668 (MemFreeRing(object, 3)); always return object. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* FogColorTMH load method: copy the raw value word from the source param block's +0x2C field into the colour at +8, mark loaded so applyFogColor uses it instead of the default. */ void fogColorLoad(void *self, int source) {
    /* FogColorTMH's load method: take the colour word out of the source
     * parameter block's raw 16-byte value field (the one at +0x2C that
     * getTMHParamValueField points at), keep it as this parameter's colour and mark the
     * value as loaded, so applyFogColor will hand it to the fog colour setter
     * instead of the default. */
    struct FogColorTmh {
        void *vtable;         /* 0x00 */
        unsigned char loaded; /* 0x04: the colour below is set */
        int color;            /* 0x08 */
    } *fog = (struct FogColorTmh *)self;

    fog->color = *getTMHParamValueField(source);
    fog->loaded = 1;
}

/* FogColorTMH's byte-swap method: reverse the byte order of each of the four
   32-bit words of the source parameter block's raw value field at +0x2C. */
void fogColorByteSwap(void *self, int source) {
    extern int *getTMHParamValueField(int);
    unsigned char *bytes = (unsigned char *)getTMHParamValueField(source);
    unsigned char temp;
    temp = bytes[0]; bytes[0] = bytes[3]; bytes[3] = temp;
    temp = bytes[1]; bytes[1] = bytes[2]; bytes[2] = temp;
    temp = bytes[4]; bytes[4] = bytes[7]; bytes[7] = temp;
    temp = bytes[5]; bytes[5] = bytes[6]; bytes[6] = temp;
    temp = bytes[8]; bytes[8] = bytes[11]; bytes[11] = temp;
    temp = bytes[9]; bytes[9] = bytes[10]; bytes[10] = temp;
    temp = bytes[12]; bytes[12] = bytes[15]; bytes[15] = temp;
    temp = bytes[13]; bytes[13] = bytes[14]; bytes[14] = temp;
}

/* FogColorTmh's apply method: hand the stored colour word (+8) to the fog
 * colour setter when one was loaded (flag at +4), otherwise use the default
 * fog colour 0x00C9C9EB. */
/* FogColorTmh's apply method: set the fog colour to the stored word (+8) when its flag (+4) is set, else to the default 0x00C9C9EB. */ void applyFogColor(void *fog) {
    extern void setModelColor(int);
    if (*(unsigned char *)((char *)fog + 4) != 0) {
        setModelColor(*(int *)((char *)fog + 8));
    } else {
        setModelColor(0x00C9C9EB);
    }
}

#pragma scheduling invalid_target
/* Report a fatal panic: a FogColorTMH parameter must never be drawn. */ void panicFogColorTMHDraw(void) {
    #define sFogColorNoDrawMsg lbl_8033AB3C /* "FogColorTMH: shouldn't draw!" */
    /* Report a fatal panic: a FogColorTMH parameter must never be drawn. */
    Abend_Panic(sFogColorNoDrawMsg);
    #undef sFogColorNoDrawMsg
}

/* Byte-swap the parameter block's float words: the word at +0x14 and the three 12-byte rows of the 3x3 float group at +0x18 (big-endian resource to host order). */ void floatMatrixByteSwap(int unused, unsigned char *data) {
    /* Byte-swap three 12-byte blocks at offset 0x18 and reverse the 4-byte value at offset 0x14. */
    unsigned char *block = data + 0x18;
    int blockIndex;
    for (blockIndex = 0; blockIndex < 3; blockIndex++, block += 0xC) {
        unsigned char temp;
        temp = block[0]; block[0] = block[3]; block[3] = temp;
        temp = block[1]; block[1] = block[2]; block[2] = temp;
        temp = block[4]; block[4] = block[7]; block[7] = temp;
        temp = block[5]; block[5] = block[6]; block[6] = temp;
        temp = block[8]; block[8] = block[0xB]; block[0xB] = temp;
        temp = block[9]; block[9] = block[0xA]; block[0xA] = temp;
    }
    {
        unsigned char firstByte = data[0x14];
        unsigned char secondByte = data[0x15];
        data[0x14] = data[0x17]; data[0x17] = firstByte;
        data[0x15] = data[0x16]; data[0x16] = secondByte;
    }
}

#pragma push
#pragma processor 750
void updateSpinningInstances(void *param, void *list) {
    extern float getGameTimeSeconds(void);
    extern void noopMatrixElementInit(void *);
    extern void mat33SetRotationY(void *, float);
    extern void mat33Mul(void *, void *, void *);
    extern void MRModel_SetInstanceTransform(int, void *);
    struct InstanceTransform {
        float rotation[9];  /* 0x00: the node's 3x3 orientation for this frame */
        float offset[3];    /* 0x24: the node's offset vector (a 3x4 matrix) */
    } transform;
    void *node;
    float angle;

    /* Spin every rotating MR model instance of this linked list: turn the node's
     * spin rate (+0x30) into an angle for the current game time, compose it with
     * the node's base orientation (+0x34) and submit the transform for the
     * node's instance id (+0x04). */
    node = list;
    while (node != 0) {
        angle = *(float *)((char *)node + 0x30) * getGameTimeSeconds();
        noopMatrixElementInit(transform.rotation);
        mat33SetRotationY(transform.rotation, angle);
        mat33Mul(transform.rotation, transform.rotation, (char *)node + 0x34);
        vec3Copy(transform.offset, (float *)((char *)node + 0x20));
        MRModel_SetInstanceTransform(*(int *)((char *)node + 4), transform.rotation);
        node = *(void **)((char *)node + 0xC);
    }
}
#pragma pop
extern int spinListVtable, spinEntryArrayAllocTag, spinListFullPanic;
extern void noopArrayElementConstructor(void);
#pragma pop
extern int spinListAllocTag;
extern void *operatorNewArray(int, void *);
extern void *constructNewArray(void *, void *, int, int, int);
#pragma push
#pragma small_data off
__declspec(section ".data") extern int spinListVtable, spinEntryArrayAllocTag, spinListFullPanic;
#pragma processor 750
void fn_801F3D34(void *arg0, int arg1, void *arg2) {
char *__repair_addr;

    float temp_f31;
    void *temp_r31;
    int temp_r30;
    void *temp_r3;
    float temp_f0;
    float temp_f1;
    float temp_f2;
    if (*(void **)((char *)arg0 + 4) == 0) {
        temp_r31 = operatorNew(0xC, &spinListAllocTag);
        if (temp_r31 != 0) {
            *(void **)temp_r31 = &spinListVtable;
            temp_r3 = operatorNewArray(0x190, &spinEntryArrayAllocTag);
            *(void **)((char *)temp_r31 + 4) =
                constructNewArray(temp_r3, noopArrayElementConstructor, 0, 0x18, 0x10);
__repair_addr = (char *)((char *)temp_r31 + 8);

            *(int *)(__repair_addr) = 0;
        }
        *(void **)((char *)arg0 + 4) = temp_r31;
        MlistAddDrawEntry(arg1, temp_r31);
    }
    temp_r31 = *(void **)((char *)arg0 + 4);
    temp_f31 = *(float *)((char *)arg2 + 0x30);
    temp_r30 = *(int *)((char *)arg2 + 0x2C);
    if (*(int *)((char *)temp_r31 + 8) >= 0x10) {
        Abend_Panic((const void *)&spinListFullPanic);
    }
    temp_r3 = *(void **)((char *)temp_r31 + 4);
    temp_r3 = (char *)temp_r3 + *(int *)((char *)temp_r31 + 8) * 0x18;
    temp_f2 = *(float *)((char *)arg2 + 0x20);
    *(int *)temp_r3 = temp_r30;
    temp_f1 = *(float *)((char *)arg2 + 0x24);
    *(float *)((char *)temp_r3 + 4) = temp_f2;
    temp_f0 = *(float *)((char *)arg2 + 0x28);
    *(float *)((char *)temp_r3 + 8) = temp_f1;
    *(float *)((char *)temp_r3 + 0xC) = temp_f0;
    *(void **)((char *)temp_r3 + 0x10) = (char *)arg2 + 0x34;
    *(float *)((char *)temp_r3 + 0x14) = temp_f31;
    (*(int *)((char *)temp_r31 + 8))++;
}
#pragma pop
/* Empty stub. */
/* Empty per-element constructor for the 0x18-byte record array built in fn_801F3D34 (does nothing). */ void noopArrayElementConstructor(void) {

}

/* No-op stub. */
/* Unreferenced empty stub (blr only); second of a pair of no-ops before indexToBitMask. */ void noopStub801F3E64(void) {

}

#pragma push
#pragma small_data off
#pragma pop
/* Byte-swap the big-endian 32-bit index at +0x2C in place, then replace it with its single-bit mask 1 << (index - 1). */ void indexToBitMask(int unused, unsigned char *record) {
    unsigned char byte0 = record[0x2C];
    unsigned char byte1 = record[0x2D];
    /* Byte-swap the 4-byte field at +0x2C in place, then turn the resulting
     * index into a single-bit mask (1 << (index - 1)). */
    record[0x2C] = record[0x2F];
    record[0x2F] = byte0;
    record[0x2D] = record[0x2E];
    record[0x2E] = byte1;
    *(unsigned int *)(record + 0x2C) = 1 << (*(unsigned int *)(record + 0x2C) - 1);
}
/* No-op stub. */
/* Empty placeholder in the camera/object-creation module; no callers found. */ void noopCameraStub(void) {

}

#pragma push
#pragma small_data off
#pragma pop
/* Turns on the 0x40 flag on two material-list entries. */ void enableMaterialEntryFlag(int arg0, int arg1, void *listA, int entryA, void *listB, int entryB) {
    /* Turn on the 0x40 flag of two material-list (mlist) entries.
     * Each list keeps an array of 32-byte entries at +0x24; mlistSetEntryFlag(list, index, 0)
     * sets bit 0x40 of the entry's u16 flags at +0x12.  arg0/arg1 arrive in r3/r4
     * and are ignored. */
    mlistSetEntryFlag(listA, entryA, 0);
    mlistSetEntryFlag(listB, entryB, 0);
}
extern int mlistSetEntryFlag(int, int, int);
extern int lbl_8033A7A0_arr[];
void *destroyXFader(void *fader, int deleteFlag) {
    extern int xFaderVtable[];
#define XFader_vtable xFaderVtable
#define DeleteObject fn_80128668
    /* XFader virtual destructor: reinstall the XFader vtable, release the object
     * when the deleting flag is positive, and return the object either way. */
    if (fader != 0) {
        *(void * volatile *)fader = (void *)&XFader_vtable[0];
        if (deleteFlag > 0) {
            DeleteObject();
        }
    }
    return fader;
#undef XFader_vtable
#undef DeleteObject
}
/* RealName: SwapTwoDwordByteOrder_801F3F44 */
/* Byte-reverse the two 4-byte fields at offsets 0x2C and 0x30 of a record buffer in place. */ void swapTwoDwordByteOrder(int unused, volatile unsigned char *record) {
    /* Reverse the byte order of two 4-byte fields at offsets 0x2C and 0x30. */
    unsigned char swapByte;
    swapByte = record[0x2C]; record[0x2C] = record[0x2F]; record[0x2F] = swapByte;
    swapByte = record[0x2D]; record[0x2D] = record[0x2E]; record[0x2E] = swapByte;
    swapByte = record[0x30]; record[0x30] = record[0x33]; record[0x33] = swapByte;
    swapByte = record[0x31]; record[0x31] = record[0x32]; record[0x32] = swapByte;
}
/* Empty stub. */
/* Empty no-op stub in the instance-drawing unit; no callers found. */ void noopInstanceDrawStub(void) {

}

extern float DrawList_distanceToCamera(void *);
extern int DrawList_setAlpha(float);
extern int DrawList_resetAlpha(void);
#pragma push
#pragma processor 750
void drawInstancesWithDistanceFade(void *instanceTable, void *node) {
    /* Walk the linked list of instance nodes (+0xC next, +0x14 record index).  Each
       record in the array at instanceTable+4 (0x18 bytes, at most 0x30) holds the
       instance point (+0x0), model id (+0xC), alpha scale (+0x10) and distance
       threshold (+0x14).  When the camera metric (DrawList_distanceToCamera) passes
       the threshold, draw the model instance with alpha = scale * (metric - threshold)
       clamped to [0, 1], then reset the draw-list alpha state. */
    float minAlpha = 0.0f;
    float maxAlpha = 1.0f;
    while (node != 0) {
        int entryIndex = *(int *)((char *)node + 0x14);
        if (entryIndex >= 0 && entryIndex < 0x30) {
            char *entry = *(char **)((char *)instanceTable + 4) + entryIndex * 0x18;
            float metric = DrawList_distanceToCamera(entry);
            float threshold = *(float *)(entry + 0x14);
            if (metric > threshold) {
                float alpha = *(float *)(entry + 0x10) * (metric - threshold);
                if (maxAlpha < alpha) alpha = maxAlpha;
                if (alpha > minAlpha) alpha = alpha; else alpha = minAlpha;
                DrawList_setAlpha(alpha);
                DrawModelInstance(*(int *)(entry + 0xC));
                DrawList_resetAlpha();
            }
        }
        node = *(void **)((char *)node + 0xC);
    }
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_801F405C(void *arg0, void *arg1, void *arg2, int arg3) {
    extern void *operatorNew(int, void *);
    extern int Abend_Panic(const void *, ...);
    extern void MRModel_GetBoundingBoxArray(int, float *);
    extern const char lbl_8033AB0C[], lbl_8033AB18[];
    extern char lbl_8033AA78[];
    extern float lbl_80562F44, lbl_80562F64;
    struct Pool { char pad[0x544]; int count; };
    struct Owner { char pad[8]; struct Pool *pool; };
    struct Config { int unused; int kind; char pad0[0x18]; float x, y, z; float start, end; };
    struct Record { int unused; float x, y, z; int kind; float rate, end; int id; };
    struct Owner *owner = (struct Owner *)arg0;
    struct Config *config = (struct Config *)arg2;
    struct Record *entry;
    struct Pool *pool;
    float v[6];
    float rate, end, bz, by, bx, factor, midX;
    int count, kind;
    if (owner->pool == 0) {
        register void *allocated = operatorNew(0x548, (void *)lbl_8033AB0C);
        if (allocated) {
            *(char **)allocated = lbl_8033AA78;
            *(int *)((char *)allocated + 0x544) = 0;
        }
        owner->pool = (struct Pool *)allocated;
        MlistAddDrawEntry(arg1, allocated);
    }
    pool = owner->pool;
    count = pool->count;
    if (0x30 <= count) Abend_Panic(lbl_8033AB18);
    count = pool->count;
    entry = (struct Record *)((char *)pool + count * 0x1C);
    MRModel_GetBoundingBoxArray(config->kind, (float *)v);
    factor = lbl_80562F64;
    bx = config->x;
    midX = v[0] + (v[1] - v[0]) * factor;
    end = config->end;
    rate = lbl_80562F44 / (config->start - end);
    by = config->y;
    bz = config->z;
    kind = config->kind;
    entry->x = bx + midX;
    entry->y = by + (v[2] + (v[3] - v[2]) * factor);
    entry->z = bz + (v[4] + (v[5] - v[4]) * factor);
    entry->kind = kind;
    entry->rate = rate;
    entry->end = end;
    ((volatile int *)((char *)pool + pool->count * 0x1C))[7] = arg3;
    pool->count = pool->count + 1;
}
/* FlareSource's byte-swap method (vtable slot +0xC): reverse the byte order of
   five contiguous 4-byte fields at offsets 0x2C-0x3F of the source param block in place. */
void flareSourceByteSwap(void *self, volatile unsigned char *params) {
    unsigned char tmp;
    tmp = params[0x2c]; params[0x2c] = params[0x2f]; params[0x2f] = tmp;
    tmp = params[0x2d]; params[0x2d] = params[0x2e]; params[0x2e] = tmp;
    tmp = params[0x30]; params[0x30] = params[0x33]; params[0x33] = tmp;
    tmp = params[0x31]; params[0x31] = params[0x32]; params[0x32] = tmp;
    tmp = params[0x34]; params[0x34] = params[0x37]; params[0x37] = tmp;
    tmp = params[0x35]; params[0x35] = params[0x36]; params[0x36] = tmp;
    tmp = params[0x38]; params[0x38] = params[0x3b]; params[0x3b] = tmp;
    tmp = params[0x39]; params[0x39] = params[0x3a]; params[0x3a] = tmp;
    tmp = params[0x3c]; params[0x3c] = params[0x3f]; params[0x3f] = tmp;
    tmp = params[0x3d]; params[0x3d] = params[0x3e]; params[0x3e] = tmp;
}

#pragma scheduling invalid_target
/* FlareSource vtable slot +0x10: trackmod does not support local flare sources, so abort. */
void panicLocalFlareSourceUnsupported(void) {
    Abend_Panic(sLocalFlareSourceUnsupportedMsg);
}
/* FlareSource::Draw -- slot +0x20 of the FlareSource vtable (flareSourceVtable), the
 * per-frame draw method the other scene objects implement (Sky's is
 * updateSkyPlaneMask, PointFacing's drawPointFacing).  Flares draw nothing at all:
 * trackmod has no support for local flare sources, which the class's
 * +0x10 method (panicLocalFlareSourceUnsupported) reports by panicking. */
/* FlareSource vtable draw slot (+0x20 of flareSourceVtable): flares draw nothing. */ void drawFlareSourceNoop(void) {

}

/* Water class vtable (waterVtable) slot +0xC method.  Water objects were
 * never supported, so this always panics; the byte-swap loop below (nine
 * 4-byte fields at offset 0x2C of the water object, mirroring FlareSource's
 * flareSourceByteSwap) is unreachable but kept because the original binary has it. */
void panicWaterObjectUnsupported(void *unused, void *water) {
    extern unsigned char waterUnsupportedMsg[]; /* "Water objects not currently supported" */
    volatile unsigned char *p;
    int i;
    /* Report unsupported water objects, then byte-swap three 12-byte blocks at offset 0x2C. */
    Abend_Panic(waterUnsupportedMsg);
    p = (volatile unsigned char *)water + 0x2C;
    for (i = 0; i < 3; i++, p += 12) {
        unsigned char tmp;
        tmp = p[0]; p[0] = p[3]; p[3] = tmp;
        tmp = p[1]; p[1] = p[2]; p[2] = tmp;
        tmp = p[4]; p[4] = p[7]; p[7] = tmp;
        tmp = p[5]; p[5] = p[6]; p[6] = tmp;
        tmp = p[8]; p[8] = p[11]; p[11] = tmp;
        tmp = p[9]; p[9] = p[10]; p[10] = tmp;
    }
}

/* Empty stub. */
/* Empty no-op stub among the Water object helpers; no callers found. */ void noopWaterObjectStub(void) {

}

extern int DrawModelInstance(int);
extern int MlistAddDrawEntry(int, void *);
extern unsigned char waterUnsupportedMsg[];
extern unsigned char gFacingDrawEntryVTable[];
extern unsigned char gDrawEntryPoolTag[];
/* CodeWarrior scalar deleting destructor of the (unsupported) Water object: hands it to operator delete (fn_80128668 = MemFreeRing source 3) when the delete flag is positive, then returns it. Class inferred from the neighbouring Water methods. */ int deleteWaterObject(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* No-op stub. */
/* Empty stub among the unsupported Water object's methods; likely an empty vtable slot (no source callers). */ void noopWaterObjectVirtualStub(void) {

}

extern void *findParamObject(void *);
/* The wave-entry collection's class data and allocation-source label live in
 * .data (absolute addressing); the two parameter keys are small data. */
#pragma push
#pragma small_data off
__declspec(section ".data") extern int gWaveCollectionAllocLabel, gWaveEntryCollectionVTable;
#pragma pop
#pragma push
#pragma small_data on
extern int gWaveSpeedKeyU, gWaveSpeedKeyV;
#pragma pop
#pragma cplusplus on
/* Appends one wave-animation draw entry to the owner's wave-entry collection: the
 * 0x108-byte object at owner+4 (vtable gWaveEntryCollectionVTable, entry count at
 * +0x104), created on first use and registered with the material list. Each 16-byte
 * entry holds the model instance id (modelSpec+4), the draw object id (objectID),
 * and two wave speeds -- 0 by default, or the "u_speed"/"v_speed" floats of the
 * effect-parameter object named at modelSpec+0x2C, found via findParamObject.
 * drawFlaggedWaveModels later draws the flagged entries with those wave values. */
extern "C" void addWaveDrawEntry(void *owner, int materialList, void *modelSpec, int objectID, int unusedFifth) {
    /* The effect-parameter object findParamObject hands out.  This ABI keeps the
     * two destructor slots first, so the first method declared here is the one at
     * vtable+0x8 and the named-float getter is the slot at vtable+0x4C. */
    struct EffectParamObject {
        virtual void method_0x8() = 0;
        virtual void method_0xC() = 0;
        virtual void method_0x10() = 0;
        virtual void method_0x14() = 0;
        virtual void method_0x18() = 0;
        virtual void method_0x1C() = 0;
        virtual void method_0x20() = 0;
        virtual void method_0x24() = 0;
        virtual void method_0x28() = 0;
        virtual void method_0x2C() = 0;
        virtual void method_0x30() = 0;
        virtual void method_0x34() = 0;
        virtual void method_0x38() = 0;
        virtual void method_0x3C() = 0;
        virtual void method_0x40() = 0;
        virtual void method_0x44() = 0;
        virtual void method_0x48() = 0;
        virtual float get(int) = 0;   /* vtable+0x4C: read a named float parameter */
    };
    register void *entry;
    unsigned instanceID;
    int count;
    void *collection;
    register void *fresh;
    void *paramObject;
    void *paramName;

    collection = *(void **)((char *)owner + 4);
    paramName = (char *)modelSpec + 0x2C;
    if (!collection) {
        fresh = operatorNew(0x108, (void *)&gWaveCollectionAllocLabel);
        if (fresh) {
            *(void **)fresh = (void *)&gWaveEntryCollectionVTable;
            *(int *)((char *)fresh + 0x104) = 0;
        }
        *(void **)((char *)owner + 4) = fresh;
        MlistAddDrawEntry(materialList, fresh);
    }
    collection = *(void **)((char *)owner + 4);
    instanceID = *(int *)((char *)modelSpec + 4);
    count = *(int *)((char *)collection + 0x104);
    entry = (char *)collection + (count << 4);
    *(int *)((char *)entry + 4) = instanceID;      /* model instance id */
    *(int *)((char *)entry + 8) = objectID;        /* draw object id */
    *(float *)((char *)entry + 0xC) = 0.0f;        /* wave low */
    *(float *)((char *)entry + 0x10) = 0.0f;       /* wave high */
    paramObject = findParamObject(paramName);
    if (paramObject) {
        *(float *)((char *)entry + 0xC) = ((EffectParamObject *)paramObject)->get((int)&gWaveSpeedKeyU);
        *(float *)((char *)entry + 0x10) = ((EffectParamObject *)paramObject)->get((int)&gWaveSpeedKeyV);
    }
    count = *(int *)((char *)collection + 0x104);
    *(int *)((char *)collection + 0x104) = count + 1;
}
#pragma cplusplus reset
/* No-op stub. */
/* Empty placeholder in the sky/sun object-creation module; no callers found. */ void noopSunStub(void) {

}

/* For each node in a linked list starting at head: if the object at node+0x2C passes
 * isObjectFacingAwayFromCamera (camera-facing / dot-product test), call DrawModelInstance on the node's
 * value at +4. Node layout used: +4 value, +0xC next, +0x2C test object. */
/* Walks a linked list; draws each node's model instance when the object at node+0x2C faces away from the camera. */ void drawNodesFacingAwayFromCamera(int unused, void *firstNode)
{
    int instanceId;
    void *node;

    node = firstNode;
    goto check;
loop:
    instanceId = *(int *)((char *)node + 4);
    if (isObjectFacingAwayFromCamera((int)((char *)node + 0x2C))) {
        DrawModelInstance(instanceId);
    }
    node = *(void **)((char *)node + 0xC);
check:
    if (node != 0) {
        goto loop;
    }
}

#pragma scheduling invalid_target
__declspec(section ".sdata") extern unsigned char gDrawEntryPoolTag[];
/* Allocate a small camera-facing draw-toggle entry (fields: +4 facing-test
 * pointer, +8 flag id), initialize it, and append it to the material list. */
void addFacingDrawEntry(void *unused, int target, int baseValue, int param) {
    int testPointer = baseValue + 0x2C;
    void *object = operatorNew(0xC, gDrawEntryPoolTag);
    if (object != 0) {
        *(void **)object = (void *)gFacingDrawEntryVTable;
        *(int *)((char *)object + 4) = testPointer;
        *(int *)((char *)object + 8) = param;
    }
    MlistAddDrawEntry(target, object);
}
/* Empty stub. */
/* Unreferenced empty stub (blr only) between addFacingDrawEntry and freeObjectWhenDeletingAndReturn. */ void noopStub801F4550(void) {

}

/* Deleting-destructor helper: free the object with MemFree when the delete flag is set, then return the object. */ int freeObjectWhenDeletingAndReturn(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Deleting-destructor helper: free the object with MemFree when the delete flag is set, then return the object. */ int freeObjectOnDeleteAndReturn(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Deleting-destructor helper: free the object with MemFree when the delete flag is set, then return the object. */ int freeObjectAndReturnIfDeleting(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

#pragma push
#pragma small_data off
/* Deleting destructor of the spin list: restore the base vtable, free the owned entries buffer if present, and optionally delete the object. */ void *destroySpinList(void *object, int shouldDelete) {
    /* Destructor-like cleanup: restore the base vtable, free the owned buffer if present, and optionally delete the object. */
    extern int freeNewArrayBlock(int);
#define vtable spinListVtable
#define FreeArray freeNewArrayBlock
#define DeleteObject fn_80128668
    int entriesBuffer;
    if (object != 0) {
        entriesBuffer = *(int *)((char *)object + 4);
        *(void **)object = &vtable;
        if (entriesBuffer != 0) FreeArray(entriesBuffer - 0x10);
        if (shouldDelete > 0) ((int (*)(void *))DeleteObject)(object);
    }
    return object;
#undef vtable
#undef FreeArray
#undef DeleteObject
}

extern double sin(double);
extern float dotProduct3(float, float, float, float, float, float);
/* In-place 3x3 matrix product dst = right * left; when dst aliases either
 * input the nine dot products are buffered first so nothing is overwritten. */
static inline void CombineMtx_801F4684(float *dst, const float *left, const float *right) {
    float v0, v1, v2, v3, v4, v5, v6, v7, v8;
    if (dst == left || dst == right) {
        v0 = dotProduct3(right[0], left[0], right[3], left[1], right[6], left[2]);
        v1 = dotProduct3(right[0], left[3], right[3], left[4], right[6], left[5]);
        v2 = dotProduct3(right[0], left[6], right[3], left[7], right[6], left[8]);
        v3 = dotProduct3(right[1], left[0], right[4], left[1], right[7], left[2]);
        v4 = dotProduct3(right[1], left[3], right[4], left[4], right[7], left[5]);
        v5 = dotProduct3(right[1], left[6], right[4], left[7], right[7], left[8]);
        v6 = dotProduct3(right[2], left[0], right[5], left[1], right[8], left[2]);
        v7 = dotProduct3(right[2], left[3], right[5], left[4], right[8], left[5]);
        v8 = dotProduct3(right[2], left[6], right[5], left[7], right[8], left[8]);
        dst[0] = v0; dst[3] = v1; dst[6] = v2;
        dst[1] = v3; dst[4] = v4; dst[7] = v5;
        dst[2] = v6; dst[5] = v7; dst[8] = v8;
    } else {
        dst[0] = dotProduct3(right[0], left[0], right[3], left[1], right[6], left[2]);
        dst[3] = dotProduct3(right[0], left[3], right[3], left[4], right[6], left[5]);
        dst[6] = dotProduct3(right[0], left[6], right[3], left[7], right[6], left[8]);
        dst[1] = dotProduct3(right[1], left[0], right[4], left[1], right[7], left[2]);
        dst[4] = dotProduct3(right[1], left[3], right[4], left[4], right[7], left[5]);
        dst[7] = dotProduct3(right[1], left[6], right[4], left[7], right[7], left[8]);
        dst[2] = dotProduct3(right[2], left[0], right[5], left[1], right[8], left[2]);
        dst[5] = dotProduct3(right[2], left[3], right[5], left[4], right[8], left[5]);
        dst[8] = dotProduct3(right[2], left[6], right[5], left[7], right[8], left[8]);
    }
}
extern void MlistSetObjectDraw(int, int, float *);
/* Virtual method (slot +0xC of the vtable spinListVtable this class is constructed
 * with; its deleting destructor is destroySpinList).  For every entry of the spin
 * list -- {vtable, entries, count} with 0x18-byte entries -- build a rotation
 * about Y by spinRate * game-time, combine it with the entry's own 3x3 matrix,
 * append the entry's position and submit the 3x4 transform as that object's
 * draw transform (MlistSetObjectDraw -> gxAllocTransformRecord). */
#pragma scheduling invalid_target
/* For each spin-list entry, build a Y-axis rotation by spinRate * game-time, combine it with the entry's base matrix and position, and submit the 3x4 transform as that object's draw transform. */ void submitSpinTransforms(register void *spinList, register int drawContext) {
    struct SpinEntry {
        int objectIndex;      /* object the finished transform is submitted for */
        float x, y, z;        /* position */
        float *baseMtx;       /* the entry's own 3x3 matrix */
        float spinRate;       /* spin speed about Y, radians per second */
    };
    struct SpinList {
        void *vtable;
        struct SpinEntry *entries;
        int count;
    };
    register float *baseMtx;
    register int byteOffset;
    register int index = 0;
    if (((struct SpinList *)spinList)->count > 0) {
        register float one;
        register float zero;
        zero = lbl_80562F40;
        one = lbl_80562F44;
        byteOffset = 0;
        while (index < ((struct SpinList *)spinList)->count) {
            register struct SpinEntry *entry;
            register float c;
            register float angle;
            register float s;
            float transform[12];
            entry = (struct SpinEntry *)((char *)((struct SpinList *)spinList)->entries + byteOffset);
            angle = entry->spinRate * getGameTimeSeconds();
            c = (float)cos(angle);
            s = (float)sin(angle);
            transform[0] = c; transform[1] = zero; transform[2] = -s;
            transform[3] = zero; transform[4] = one; transform[5] = zero;
            transform[6] = s; transform[7] = zero; transform[8] = c;
            baseMtx = entry->baseMtx;
            CombineMtx_801F4684(transform, transform, baseMtx);
            transform[9] = entry->x;
            transform[10] = entry->y;
            transform[11] = entry->z;
            MlistSetObjectDraw(drawContext, entry->objectIndex, transform);
            byteOffset += sizeof(struct SpinEntry);
            index += 1;
        }
    }
}
#pragma scheduling on
/* Empty stub. */
/* Empty no-op stub in the mlist model-draw helpers; no callers found. */ void noopSpinDrawStub(void) {

}

void drawMlistModelsWithDistanceFade(void *modelList, int drawContext) {
    /* Collect records whose id passes the draw-context flag test, then for each selected item draw its model with an alpha clamped to [0,1] when its metric exceeds the threshold. */
    void *selectedItems[0x30];
    void *item;
    void **cursor;
    char *record;
    char *itemData;
    int selectedIndex;
    int selectedCount;
    int recordIndex;
    float minAlpha;
    float maxAlpha;
    float value;
    record = (char *)modelList;
    itemData = (char *)modelList + 4;
    selectedCount = 0;
    recordIndex = 0;
    while (recordIndex < *(int *)((char *)modelList + 0x544)) {
        if (MlistIsObjectFlagged(drawContext, *(int *)((char *)record + 0x1C)) != 0) {
            selectedItems[selectedCount++] = itemData;
        }
        record += 0x1C;
        itemData += 0x1C;
        recordIndex++;
    }
    maxAlpha = lbl_80562F44;
    cursor = selectedItems;
    minAlpha = lbl_80562F40;
    selectedIndex = 0;
    while (selectedIndex < selectedCount) {
        item = *cursor;
        value = DrawList_distanceToCamera(item);
        if (value > *(float *)((char *)item + 0x14)) {
            value = *(float *)((char *)item + 0x10) * (value - *(float *)((char *)item + 0x14));
            value = (maxAlpha < value) ? maxAlpha : value;
            value = (value > minAlpha) ? value : minAlpha;
            DrawList_setAlpha(value);
            DrawModelInstance(*(int *)((char *)item + 0xC));
            DrawList_resetAlpha();
        }
        cursor++;
        selectedIndex++;
    }
}

/* Stub: always returns the fixed value 4 (count/version for its interface). */
/* Constant-4 interface stub (li r3,4; blr); no direct C callers, so it is only reachable through a registered callback/table. */ int alwaysFourInterfaceStub(void) { return 4; }

/* Stub: always returns the fixed value 3 (count/version for its interface). */
/* Stub: always returns the fixed value 3; no callers found in the project. */ int returnConstant3(void) { return 3; }

/* Empty stub. */
/* Empty interface method among the callback/table stubs; no direct C callers. */ void noopInterfaceMethod(void) {

}

#pragma push
#pragma paired_single off
#pragma paired off
extern double fmodThunk(float, double);
extern int queueBoneVec3Thunk(float, float, float);
extern double lbl_80562FA0;
extern float lbl_80562FA8;
/* For every entry whose object flag is set in drawContext, draw its model
 * instance (entry[1]) with an identity 3x4 matrix; the entry's two floats are
 * scaled by the game time, wrapped to their fractions (fmod 1.0) and queued as
 * wave parameters through queueBoneVec3Thunk, which becomes the instance's entry id. */
void drawFlaggedWaveModels(void *collection, int drawContext) {
    struct LocalValues {
        float scaledLow;
        float scaledHigh;
        float values[12];
    } local;
    float timeScale;
    float zeroVal;
    float oneVal;
    float highPhase;
    float highValue;
    float lowValue;
    int waveHandle;
    int *entry;
    int index;

    timeScale = getGameTimeSeconds();
    zeroVal = lbl_80562F40;
    oneVal = lbl_80562F44;
    local.values[1] = zeroVal;
    local.values[0] = oneVal;
    local.values[2] = zeroVal;
    local.values[3] = zeroVal;
    local.values[4] = oneVal;
    local.values[5] = zeroVal;
    local.values[6] = zeroVal;
    local.values[7] = zeroVal;
    local.values[8] = oneVal;
    local.values[9] = zeroVal;
    local.values[10] = zeroVal;
    local.values[11] = zeroVal;

    entry = (int *)collection;
    index = 0;
    while (index < *(int *)((char *)collection + 0x104)) {
        if (MlistIsObjectFlagged(drawContext, entry[2]) != 0) {
            highValue = ((float *)entry)[4];
            lowValue = ((float *)entry)[3];
            local.scaledHigh = highValue * timeScale;
            local.scaledLow = lowValue * timeScale;
            highPhase = (float)fmodThunk(local.scaledHigh, lbl_80562FA0);
            waveHandle = queueBoneVec3Thunk((float)fmodThunk(local.scaledLow, lbl_80562FA0),
                                     highPhase, lbl_80562FA8);
            MRModel_SubmitInstanceAt(entry[1], local.values, waveHandle, -1);
        }
        entry += 4;
        index++;
    }
}
#pragma pop

extern int isObjectFacingAwayFromCamera(int);
extern int MlistClearObjectFlag(int, int);
extern int MlistIsObjectFlagged(int, int);
/* Clear the object's draw flag when it is flagged and no longer facing away from the camera. */ void clearDrawFlagIfFacingCamera(void *object, int drawContext) {
    /* Clear an object's per-object draw flag when it is no longer facing the camera. */
    int *entry = (int *)object;
    if (MlistIsObjectFlagged(drawContext, entry[2]) != 0 && isObjectFacingAwayFromCamera(entry[1]) == 0) {
        MlistClearObjectFlag(drawContext, entry[2]);
    }
}

/* Stub: always returns -1 (the "none / invalid index" sentinel). */
/* Stub: always returns -1 (the "none / invalid index" sentinel). */ int returnInvalidIndexStub(void) { return -1; }

/* No-op stub. */
/* Empty no-op stub at the end of the mlist draw-helpers file; no callers found. */ void noopMlistDrawStub(void) {

}
#define M2C_FIELD(expr, type, offset) (*(type)((char *)(expr) + (offset)))
extern int DrawModelInstance(int);
