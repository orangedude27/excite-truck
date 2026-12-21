// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int lbl_8055CFA0, gTreeCount, gTreeList;
extern float gRecentTreeHits[16];
extern float lbl_8055FB38;
extern float lbl_80564E50, lbl_80564E54, lbl_80564E60, treeCutGroundY, lbl_80564E78, lbl_80564E7C, lbl_80564E80, lbl_80564E84, lbl_80564E88;
extern void *findTreeClass(int);
extern void *allocTreeHitRecord(void);
extern float randFloatInRange(int, float, float);
extern void *gRoadOpacityTexHandle;
extern char sRoadOpacityTexName[];
extern char sRoadOpacityTexFallbackName[];
extern char sRoadOpacityTgaName[];
extern int gRoadOpacityTexture;
int isResourceRegistered(void);
int RegisterTextureByName(int, int);
void saveSimpleTga(void *);
int getTextureSlotTexObj(void *, int, int, int, void *);
int writeTexelNibble(short, short, unsigned int);
/* No-op constructor for each 0x48-byte TreeHitRecord in the hit ring
 * (gTreeHitRecords): fn_8002F53C calls it once per element while fn_802C1BB4
 * builds the array, but the records need no per-element setup. */
/* Empty no-op constructor for each 0x48-byte TreeHitRecord in the gTreeHitRecords ring; the records need no per-element setup. */ void noOpTreeHitRecordCtor(void) {}

/* Intentionally empty no-op; one of a run of placeholder entry points kept in the table. */
/* Empty placeholder callback kept in the run of no-op entry points after noOpTreeHitRecordCtor. */ void noOpTreePlaceholder1C2C(void) {}

/* Intentionally empty no-op; one of a run of placeholder entry points kept in the table. */
/* Empty no-op callback slot (+0xC) in the tree-hit listener table lbl_8034AF48, between noOpTreePlaceholder1C2C and the tree-hit handler fn_802C1C34. */ void noOpTreePlaceholder1C30(void) {}

#pragma push
#pragma processor 750
#pragma ppc_psq_save off
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void fn_802C1C34(void *arg0, void *obj, int slot) {
#pragma scheduling 603
    class Obj {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(int);
        virtual void v5();
        virtual int v6();
        virtual int v7();
    };
    class Effect {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(float *, float *, float *);
    };
    struct Block9 { int v[9]; };
    struct Block3 { int v[3]; };
    struct Vec3 { float x, y, z; };
    struct Mat34 { float m[9]; float pos[3]; };
    struct Recent { int index; float time; };
    Mat34 mat;
    float vel[3], scale[3];
    int index, i;
    int *info, *data, *entry;
    int **list;
    Effect *effect;
    float x, y;
    register Obj *o = (Obj *)obj;
    index = o->v7() - lbl_8055CFA0;
    if (index < 0) return;
    if (index >= gTreeCount) return;
    info = (int *)findTreeClass(index);
    data = (list = (int **)gTreeList)[index];
    if (data == 0) return;
    if (o->v6() == 0x3eb) {
        if (((float *)data)[10] < treeCutGroundY)
            o->v4(0);
        return;
    }
    if (((float *)data)[10] < treeCutGroundY) return;
    Recent *recent = (Recent *)gRecentTreeHits;
    if (index != recent[slot].index || lbl_8055FB38 - recent[slot].time > lbl_80564E78) {
        if (*((unsigned char *)info + 0x28)) {
            Vec3 tmp;
            entry = (int *)allocTreeHitRecord();
            entry[1] = (int)data;
            list[index] = 0;
            entry[0] = index;
            tmp.y = lbl_80564E50;
            tmp.x = lbl_80564E54;
            tmp.z = lbl_80564E50;
            *(Block9 *)(entry + 2) = *(Block9 *)data;
            *(Block3 *)(entry + 11) = *(Block3 *)(data + 9);
            ((float *)entry)[17] = lbl_8055FB38;
            *(Vec3 *)(entry + 14) = tmp;
        }
        if (info[15] > 0) {
            unsigned j = 0;
            if (j < info[15]) {
                float bias = lbl_80564E80, zero = lbl_80564E50, one = lbl_80564E54;
                for (; j < info[15]; j++) {
                    effect = ((Effect **)info[13])[j];
                    mat.pos[0] = ((float *)data)[9]; mat.pos[1] = ((float *)data)[10]; mat.pos[2] = ((float *)data)[11];
                    mat.pos[0] += randFloatInRange(4, lbl_80564E7C, lbl_80564E60);
                    mat.pos[2] += randFloatInRange(4, lbl_80564E7C, lbl_80564E60);
                    mat.pos[1] += ((float *)info)[11];
                    mat.m[0] = one; mat.m[1] = zero; mat.m[2] = zero;
                    mat.m[3] = zero; mat.m[4] = one; mat.m[5] = zero;
                    mat.m[6] = zero; mat.m[7] = zero; mat.m[8] = one;
                    x = randFloatInRange(4, lbl_80564E7C, lbl_80564E60);
                    y = bias + randFloatInRange(4, lbl_80564E7C, lbl_80564E60);
                    vel[0] = randFloatInRange(4, lbl_80564E7C, lbl_80564E60);
                    vel[1] = y; vel[2] = x;
                    x = randFloatInRange(4, lbl_80564E84, lbl_80564E88);
                    y = randFloatInRange(4, lbl_80564E84, lbl_80564E88);
                    scale[0] = randFloatInRange(4, lbl_80564E84, lbl_80564E88);
                    scale[1] = y; scale[2] = x;
                    effect->v8(mat.m, vel, scale);
                }
            }
        }
    }
    recent[slot].index = index;
    recent[slot].time = lbl_8055FB38;
}
#pragma cplusplus off
#pragma pop
/* No-op finalizer: receives an allocation header (userData - 4) and does nothing. */ void noOpFinalizer1F80(int allocation) {
    /* No-op finalizer: receives an allocation header (userData - 4) but does nothing. */
}

#pragma dont_inline on
/* No-op finalizer: accepts an allocation-header pointer and intentionally does nothing (placeholder cleanup callback). */
/* No-op finalizer: receives an allocation header (userData - 4) and does nothing. */ void noOpFinalizer1F84(int allocation) {}

/* No-op finalizer: accepts an allocation-header pointer (passed on by the
 * noOpFinalizerThunk2064 release callback) and intentionally does nothing. */
/* No-op finalizer: receives an allocation header (userData - 4) and does nothing. */ void noOpFinalizer1F88(int allocation) {}

extern int gTreeClassCount;
extern char sNameParam[];
extern char sNameDefault[];
extern char gTreeClasses[];
extern int strcmp(const char *, const char *);
__declspec(section ".sdata") extern char sNameParam[];
__declspec(section ".sdata") extern char sNameDefault[];
#pragma push
#pragma cplusplus on
#pragma scheduling invalid_target
extern "C" void addDropModelToTreeClass(int unused, void *arg1) {
    /* Called when a level's drop model is created: resolve the model's
     * parameter interface, read its "name" parameter, and append the model
     * to the drops[] list of the TreeClass in gTreeClasses whose name
     * matches (gTreeClassCount classes are scanned). */
    class ModelRef {
    public:
        virtual void *resolve(); /* vtable slot 2; the class has two hidden entries */
    };
    class ModelParams {
    public:
        virtual void p0();
        virtual void p1();
        virtual void p2();
        virtual void p3();
        virtual char *getName(const char *name, const char *defaultValue);
    };
    /* The 0x60-byte TreeClass record in gTreeClasses (see text_802C110C_.c);
     * only its name and drop list are touched here. */
    struct TreeClass {
        int firstTree;       /* 0x00 */
        int lastTree;        /* 0x04 */
        char name[0x2C];     /* 0x08 the drop model's name, padded up to drops */
        void **drops;        /* 0x34 drop models added here */
        int dropCount;       /* 0x38 how many the model asks for */
        int dropsAdded;      /* 0x3C how many have been added */
        char eventIds[0x20]; /* 0x40 */
    };
    struct TreeClass *treeClass;
    char *modelName;
    int classIndex;
    ModelParams *model;
    ModelRef *dropModel;

    dropModel = (ModelRef *)arg1;
    model = (ModelParams *)dropModel->resolve();
    if (model != 0) {
        modelName = model->getName(sNameParam, sNameDefault);
        treeClass = (struct TreeClass *)gTreeClasses;
        classIndex = 0;
        while (classIndex < gTreeClassCount) {
            if (strcmp(modelName, treeClass->name) == 0) {
                volatile int *countPtr = (volatile int *)((char *)treeClass + 0x3C);
                void ** volatile *itemsPtr = (void ** volatile *)((char *)treeClass + 0x34);
                int count = *countPtr;
                void **items = *itemsPtr;
                items[count] = dropModel;
                *countPtr = count + 1;
            }
            treeClass++;
            classIndex++;
        }
    }
}
#pragma cplusplus off
#pragma pop

/* Release-callback thunk: rewinds userData to its enclosing allocation header (userData - 4) and tail-calls the no-op finalizer noOpFinalizer1F80. */
void releaseNoOpFinalizerThunk(int userData) { noOpFinalizer1F80(userData - 4); }

/* Release-callback wrapper: forward to the no-op finalizer noOpFinalizer1F84 with the pointer backed up to its enclosing allocation header (userData - 4). */
/* Release-callback thunk: pass the pointer backed up to its 4-byte allocation header (userData - 4) to the no-op finalizer noOpFinalizer1F84. */ void noOpFinalizerThunk205C(int userData) { noOpFinalizer1F84(userData - 4); }

/* Release-callback wrapper: forward to the no-op finalizer noOpFinalizer1F88 with the pointer backed up to its enclosing allocation header (userData - 4). */
/* Release-callback thunk: pass the pointer backed up to its 4-byte allocation header (userData - 4) to the no-op finalizer. */ void noOpFinalizerThunk2064(int userPointer) { noOpFinalizer1F88(userPointer - 4); }

void addDropModelToTreeClass();
/* Release-callback wrapper: forward to addDropModelToTreeClass with the pointer backed up to its enclosing allocation header (userData - 4). */
/* Release callback for a drop model: hand the allocation header (userPointer - 4) to the drop-model list remover. */ void releaseDropModelCallback(int userPointer) { addDropModelToTreeClass(userPointer - 4); }

/* Returns a handle for the given resource path if valid and initialized, or -2 on failure. */
/* Returns the texture slot handle for the named resource path when the path resolves to a registered entry (isResourceRegistered takes its path in r3), otherwise -2. */ int getTextureSlotForPath(void *path) {
    int valid = 0;
    if (path != 0 && isResourceRegistered() != 0) valid = 1;
    if (valid != 0) return RegisterTextureByName((int)path, 0);
    return -2;
}



/* Closes/releases the handle stored at *handleSlot if it is valid (not -2), then marks the slot empty (-2). */
/* Release the texture stored in *handleSlot (if the slot holds a live handle) and mark the slot empty with the -2 sentinel. */ void releaseTextureSlotIfValid(int *handleSlot) {
    int handle = *handleSlot;
    if (handle != -2) {
        releaseTextureRef(handle);
        *handleSlot = -2;
    }
}

/* Convert a world X/Y coordinate to a short road-opacity texture pixel index (coord/4 + 128). */
/* Convert a world X/Y coordinate to a short road-opacity texture pixel index ((coord/4)+128). */ short coordToRoadTexelIndex(int worldCoord) {
    return (short)(((worldCoord << 8) / 1024) + 0x80);
}

/* Load the road opacity texture, falling back to an alternate texture if the preferred one is unavailable. */
/* Load the road opacity texture, falling back to the alternate texture name if the preferred one is unavailable (handle -2). */ void loadRoadOpacityTexture(void) {
    int handle;
    handle = getTextureSlotForPath(sRoadOpacityTexName);
    gRoadOpacityTexHandle = (void *)handle;
    if (handle == -2) {
        gRoadOpacityTexHandle = (void *)getTextureSlotForPath(sRoadOpacityTexFallbackName);
    }
}

void freeSimpleTgaBuffer(void *);
#pragma dont_inline on
/* ReleaseRoadOpacity: closes the road opacity texture handle slot, then frees the road opacity TGA buffer (if loaded) and clears the pointer. */ void releaseRoadOpacityTexture(void) {
    /* RealName: ReleaseRoadOpacity - release the road opacity texture handle and
     * free the texture descriptor object, clearing the descriptor global. */
    releaseTextureSlotIfValid((int *)&gRoadOpacityTexHandle);
    if (gRoadOpacityTexture == 0) return;
    freeSimpleTgaBuffer((void *)gRoadOpacityTexture);
    gRoadOpacityTexture = 0;
}
#pragma dont_inline reset
/* Return the road-opacity texture handle currently in use. */ void* getRoadOpacityTexHandle(void) {
    /* RealName: GetRoadOpacityTexHandle - return the current road-opacity texture handle. */
    return gRoadOpacityTexHandle;
}

/* Re-save the road-opacity texture: if its descriptor is allocated, write "roadopac.tga" back out via saveSimpleTga. */ void reloadRoadOpacityTexture(void) {
    /* Reload the road-opacity texture from "roadopac.tga" if its descriptor is still allocated. */
    if (gRoadOpacityTexture != 0)
        ((int (*)(int, void *))saveSimpleTga)((int)sRoadOpacityTgaName, (void *)gRoadOpacityTexture);
}

/* Road-opacity image descriptor: width/height in texels plus the RGBA pixel buffer. */
typedef struct RoadOpacityTex { int width; int height; unsigned int *pixels; } RoadOpacityTex;

#pragma push
#pragma scheduling invalid_target
#pragma dont_inline on
/* Plot one pixel of the road-opacity image: replicate the color's low byte into a packed RGBA word, store it in the texture buffer, then pack its low nibble into the matching texel. */ void plotRoadOpacityPixel(int worldX, int worldY, unsigned int color) {
    /* Plot one pixel of the road-opacity image: replicate value's low byte into a
     * packed RGBA word, store it in the texture buffer, then pack its low nibble
     * into the matching texel of the uploaded texture. */
    unsigned int byteLow; unsigned int byteHigh; unsigned int packedColor;
    short texX;
    short texY;
    register unsigned int *pixels;
    short texYCoord;
    short texXCoord;
    int height;
    int width;
    RoadOpacityTex *texture;
    int pixelIndex;
    int texObj;
    if (gRoadOpacityTexture != 0) {
        byteLow = ((color & 0xFF) << 8) | (color & 0xFF);
        byteHigh = ((color & 0xFF) << 24) | ((color & 0xFF) << 16);
        packedColor = byteLow | byteHigh;
        texX = coordToRoadTexelIndex(worldX);
        texY = coordToRoadTexelIndex(worldY);
        texture = (RoadOpacityTex *)gRoadOpacityTexture;
        texYCoord = texY;
        height = texture->height;
        texXCoord = texX;
        width = texture->width;
        pixels = (unsigned int *)texture->pixels;
        height = height - 1 - texYCoord;
        pixelIndex = height * width + texXCoord;
        pixels[pixelIndex] = packedColor;
        texObj = ((int (*)(int))getTextureSlotTexObj)((int)gRoadOpacityTexHandle);
        ((void (*)(void *, int, int, unsigned int))writeTexelNibble)((void *)texObj, texX, texY, packedColor);
    }
}
#pragma pop
