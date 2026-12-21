// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *operatorNew(int, void *);
extern void *initGenericDrawList(void *, int);
extern void drawFifoTriangles(int, int, int, int);
extern void freeNewArrayBlock(void *);
extern void fn_80128668(void *);
#pragma small_data off
extern char lbl_80339B90[];
typedef struct { void *verts; int vertCount; int vertCapacity; void *idxs; int idxCount; int idxCapacity; } DrawList;
void drawGenericDrawList();
void addDrawListVertex(void *, int, int, float, float, float, float, float);
#pragma dont_inline on
extern void *operatorNewArray(int, void *);
extern char lbl_80339B70[]; /* "DrawList verts" */
extern char lbl_80339B80[]; /* "DrawList idxs" */
#define sDrawListVertsTag lbl_80339B70
#define sDrawListIdxsTag lbl_80339B80
void *initGenericDrawList(void *drawList, int vertexCapacity) {
    #pragma scheduling invalid_target
    /* Initialize a GenericDrawList: allocate the vertex buffer (0x18-byte
     * vertices) and the triangle-strip index buffer ((capacity-2)*3 u16 indices),
     * store their capacities, and reset both write cursors.
     * The invalid_target pragma is required to reproduce the original scheduling. */
    int triangleCount;
    int indexCount;
    *(void **)drawList = operatorNewArray(vertexCapacity * 0x18, sDrawListVertsTag);
    triangleCount = vertexCapacity - 2;
    *(int *)((char *)drawList + 8) = vertexCapacity;
    indexCount = (triangleCount * 4) - triangleCount;
    *(int *)((char *)drawList + 4) = 0;
    *(void **)((char *)drawList + 0xC) = operatorNewArray(indexCount * 2, sDrawListIdxsTag);
    *(int *)((char *)drawList + 0x10) = 0;
    *(int *)((char *)drawList + 0x14) = indexCount;
    return drawList;
}

/* Destroy a PhysicsWorld-like object by releasing owned buffers at offsets 0xC
 * and 0x0, then optionally freeing the object storage. */
void *__dt__12PhysicsWorldFv_801E7730(void *object, int shouldDelete) {
    if (object != 0) {
        freeNewArrayBlock(*(void **)((char *)object + 0xC));
        freeNewArrayBlock(*(void **)((char *)object + 0));
        if (shouldDelete > 0) fn_80128668(object);
    }
    return object;
}

/* Append one vertex (position xyz, id, texcoords uv) to a GenericDrawList; when emit is set, also output the triangle indices of the three newest vertices. */
void addDrawListVertex(void *drawList, int id, int emit, float x, float y, float z, float u, float v) {
    DrawList *list = (DrawList *)drawList;
    float *vert;
    vert = (float *)((char *)list->verts + list->vertCount * 0x18);
    vert[0] = x;
    vert[1] = y;
    vert[2] = z;
    ((int *)vert)[3] = id;
    vert[4] = u;
    vert[5] = v;
    list->vertCount++;
    if (emit == 0) return;
    if (list->vertCount <= 1) return;
    ((short *)list->idxs)[list->idxCount++] = (short)(list->vertCount - 3);
    ((short *)list->idxs)[list->idxCount++] = (short)(list->vertCount - 2);
    ((short *)list->idxs)[list->idxCount++] = (short)(list->vertCount - 1);
}
/* GenericDrawList draw: unpacks the descriptor (vertices, vertexCount, cap, indices, indexCount) and forwards it to the immediate-mode triangle renderer. */
/* GenericDrawList draw: unpack vertices/vertexCount/indices/indexCount and forward to drawFifoTriangles */ void drawGenericDrawList(drawList)
    void *drawList;
{
    int *fields = (int *)drawList;
    drawFifoTriangles(fields[0], fields[1], fields[3], fields[4]);
}

#pragma dont_inline off

/* RealName: GenericDrawList_Create
 * Allocates a 0x18-byte object tagged "GenericDrawList" and initializes it
 * with initGenericDrawList when allocation succeeds.
 */
/* Allocate a 0x18-byte GenericDrawList and initialize it with initGenericDrawList for vertexCapacity vertices. */ void createGenericDrawList(void *vertexCapacity) {
#define sGenericDrawListTag lbl_80339B90
#define GenericDrawList_Alloc operatorNew
#define GenericDrawList_Init initGenericDrawList
    void *drawList;

    drawList = GenericDrawList_Alloc(0x18, sGenericDrawListTag);
    if (drawList != 0) {
        GenericDrawList_Init(drawList, (int)vertexCapacity);
    }
#undef sGenericDrawListTag
#undef GenericDrawList_Alloc
#undef GenericDrawList_Init
}

extern void *__dt__12PhysicsWorldFv_801E7730(void *object, int shouldDelete);
/* Deleting-destructor thunk: destroy this PhysicsWorld and free it (shouldDelete = 1). */
void *deletePhysicsWorldThunk(void *world) {
    return __dt__12PhysicsWorldFv_801E7730(world, 1);
}

/* Tail-call thunk forwarding to addDrawListVertex. */ void addDrawListVertexThunk(void *buf, int id, int emit, float x, float y, float z, float u, float v) {
    /* Tail-call thunk forwarding to addDrawListVertex. */
    addDrawListVertex(buf, id, emit, x, y, z, u, v);
}

/* Tail-call wrapper for GenericDrawList draw. */
/* Tail-call thunk for drawGenericDrawList. */ void drawGenericDrawListThunk(void) {
    drawGenericDrawList();
}

