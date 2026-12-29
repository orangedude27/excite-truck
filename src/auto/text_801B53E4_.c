// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>
#include <stddef.h>
#include <revolution/MTX/mtxtypes.h>

typedef struct QuadNode {
    s32 count;
    s32 p;
    s32 e6ec;
    s32 q;
    s32 tail;
    s32 callback;
} QuadNode;

/* One link of the object list serializeStaticObjects packs into a quad tree; the same
 * list countObjectLinks counts and collectObjectLinks turns into an array. */
struct ObjectLink {
    u8 pad[0x3C];
    void *object;              /* +0x3C: the BPX object this link stands for */
    u8 pad_40[4];
    struct ObjectLink *next;   /* +0x44: the next link, NULL at the list's end */
};

/* A BPX scene object, as far as this unit reads it.  Its transform is twelve
 * floats in four rows of three: row 2 ([6..8]) is a direction and row 3
 * ([9..11]) the position.  computeBpxGroundSegmentEnds walks the position by +-length along
 * that direction, with the height forced to zero, to get the two ends of the
 * straight segment the object stands for - so ends are matched on the ground. */
struct BpxObject {
    u8 pad[0x0C];
    f32 *matrix;  /* +0x0C */
    u8 pad_10[8];
    u32 magic;    /* +0x18: 'BPX ' */
    u8 pad_1C[4];
    u32 kind;     /* +0x20: what the object is; isBpxBoxObjectLinkable filters on it */
    u8 pad_24[8];
    f32 length;   /* +0x2C: how far each end sits from the position */
    u8 pad_30[4];
    s32 links;    /* +0x34: bit 0 / bit 1 - the first / second end has a neighbour */
};

extern f32 lbl_80562690;
extern f32 sObjectBoxMargin;
extern f32 sWorldBoxMin;
extern f32 sWorldBoxMax;
extern f32 gObjectBox[4];
extern void quadTreeAddObject(void *, s32, void *, s32, f32, f32, f32, f32, f32, f32);
extern f32 lbl_80562698, lbl_8056269C;
extern s32 gQuadTreeLeafTotal;
extern s32 lbl_8055E6F0;
extern void *lbl_8055E6F4;
extern char lbl_80335E88[], lbl_80335EB4[];
extern void *operatorNewArray(s32, void *);
extern void *constructNewArray(void *, void *, void *, s32, s32);
extern void Abend_Panic(const char *, ...);
extern void *initQuadSquare(void *);
extern void *destroyQuadSquare(void *, s32);
extern void freeArrayWithCallback(void *(*)(void *, s32));
extern void fn_80128668(void *);

/* Returns 1 for a linkable scene resource: its +0x18 fourCC equals 0x424F5820 ("BOX ",
 * written here as the add-and-compare the compiler produced) and its +0x20 kind is 0x6E. */
/* Return 1 when obj is a linkable BPX scene resource: fourCC at +0x18 is "BOX " and kind at +0x20 is 0x6E. */ s32 isBpxBoxObjectLinkable(void *obj) {
    s32 linkable;

    linkable = 0;
    if (((u32)(*(s32 *)((u8 *)obj + 0x18) + 0xBDB10000) == 0x5820U) &&
        (*(s32 *)((u8 *)obj + 0x20) == 0x6E)) {
        linkable = 1;
    }
    return linkable;
}

/* Write the two ground-plane ends of a BPX object's segment into plusEnd/minusEnd: position (matrix [9..11]) offset by +-length along direction (matrix [6..8]), Y forced to zero. */ void computeBpxGroundSegmentEnds(void *object, Vec *plusEnd, Vec *minusEnd) {
    f32 *transform;
    f32 extent;
    f32 step;
    f32 value;
    f32 dirX;
    struct BpxObject *bpx = (struct BpxObject *)object;

    /* Compute the two ends of a linkable BPX object's ground segment: its
     * position (matrix [9..11]) offset by +-length along its direction
     * (matrix [6..8]), with the Y component forced to zero. */
    transform = bpx->matrix;
    extent = bpx->length;
    dirX = transform[6];
    step = dirX * extent;
    value = transform[9] + step;
    plusEnd->x = value;
    step = transform[7] * extent;
    value = transform[10] + step;
    plusEnd->y = value;
    step = transform[8] * extent;
    value = transform[11] + step;
    plusEnd->z = value;
    extent = -bpx->length;
    step = transform[6] * extent;
    value = transform[9] + step;
    minusEnd->x = value;
    step = transform[7] * extent;
    value = transform[10] + step;
    minusEnd->y = value;
    step = transform[8] * extent;
    value = transform[11] + step;
    minusEnd->y = 0.0f;
    minusEnd->z = value;
    plusEnd->y = 0.0f;
}

/* Return the BPX object pointer that this ObjectLink (at +0x3C) stands for. */
s32 getObjectFromObjectLink(void *link) {
    return (s32)((struct ObjectLink *)link)->object;
}

extern float lbl_80562694;
/* lbl_80562694: 0.01f - the squared distance two segment ends may be apart and
 * still count as touching, i.e. 0.1 world units. */
#define LINK_SQ_DISTANCE lbl_80562694
/* takes the two Vecs as void * so this unit's s32[3] temporaries pass too */
extern float PSVECSquareDistance(void *, void *);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma dont_inline on
void linkNearbyBpxObjects(s32 listHead) {
    Vec start;
    Vec end;
    Vec otherStart;
    Vec otherEnd;
    f32 threshold;
    struct ObjectLink *link;
    struct ObjectLink *otherLink;
    struct BpxObject *a;
    struct BpxObject *b;

    /* Every pair of linkable BPX objects in the list: computeBpxGroundSegmentEnds gives the two
     * ends of the straight segment each object stands for (on the ground, at
     * +-BpxObject.length from its position), and whenever any end of one lands
     * within LINK_SQ_DISTANCE of an end of the other both objects are told they
     * join there - bit 0 of BpxObject.links for a segment's first end, bit 1
     * for its second. */
    threshold = LINK_SQ_DISTANCE;
    link = (struct ObjectLink *)listHead;
    while (link != NULL) {
        if (isBpxBoxObjectLinkable(link->object) != 0) {
            a = (struct BpxObject *)getObjectFromObjectLink(link);
            computeBpxGroundSegmentEnds(link->object, &start, &end);
            otherLink = (struct ObjectLink *)listHead;
            while (otherLink != NULL) {
                if (isBpxBoxObjectLinkable(otherLink->object) != 0) {
                    b = (struct BpxObject *)getObjectFromObjectLink(otherLink);
                    computeBpxGroundSegmentEnds(otherLink->object, &otherStart, &otherEnd);
                    if (PSVECSquareDistance(&start, &otherStart) < threshold) {
                        a->links |= 1;
                        b->links |= 1;
                    }
                    if (PSVECSquareDistance(&start, &otherEnd) < threshold) {
                        a->links |= 1;
                        b->links |= 2;
                    }
                    if (PSVECSquareDistance(&end, &otherStart) < threshold) {
                        a->links |= 2;
                        b->links |= 1;
                    }
                    if (PSVECSquareDistance(&end, &otherEnd) < threshold) {
                        a->links |= 2;
                        b->links |= 2;
                    }
                }
                otherLink = otherLink->next;
            }
        }
        link = link->next;
    }
}
#pragma pop

#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* sol: hang one object on the quad tree.  `square` is the node covering
 * x0,y0 - x1,y1 (quadTreeAddObjectLinks starts every object at the whole world box) and
 * `object`/`index` are the ObjectLink being added and its place in the array
 * that function walks.  The square is cut into four at its middle and the
 * quadrants overlapping the object's box (ObjectBox) are kept.  If none is
 * left the object lies outside the tree and is only reported.  If exactly one
 * is, the object goes straight down into it.  Otherwise, once the square is
 * too small to cut again (its longer side under MIN_SQUARE) the object is hung
 * on the square's object list and counted; else it goes into every kept
 * quadrant, so an object sitting on a border ends up in each square touching
 * it.  The last two floats are handed over by quadTreeAddObjectLinks but never read, and
 * the recursion drops them. */
void quadTreeAddObject(void *object, s32 index, void *node, s32 depth, f32 x0, f32 y0, f32 x1, f32 y1, f32 unused1, f32 unused2) {
    #define QUARTER        lbl_80562698 /* 0.5f: where a square is cut into four */
    #define MIN_SQUARE     lbl_8056269C /* 50.0f: a square this small is not cut again */
    #define ObjectBox      gObjectBox /* the object's box: minX, minY, maxX, maxY */
    #define NOT_IN_ANY     lbl_80335E88 /* "sol:add_object(): Object not in any square" */
    #define CHILDREN_TAG   lbl_80335EB4 /* "QuadTree::children": what a child array is called */
    #define LeafPool       lbl_8055E6F4 /* the records hung on squares come from here */
    #define LeafUsed       lbl_8055E6F0 /* how many of them have been handed out */
    #define LeafTotal      gQuadTreeLeafTotal /* how many objects the tree holds */
    #define NewArray       constructNewArray  /* an array of items with init/destroy callbacks */
    #define AllocBlock     operatorNewArray  /* the block an array is carved from */
    #define Square_Init    initQuadSquare  /* a fresh square: no objects, no children */
    #define Square_Destroy destroyQuadSquare  /* a square, its children and its objects */

    typedef void (*AddObject)(void *, s32, void *, s32, f32, f32, f32, f32);
    /* One object hung on a square: the ObjectLink it stands for, its place in
     * the array being added, and the square's next object after it. */
    typedef struct QuadObject { void *object; s32 index; struct QuadObject *next; } QuadObject;
    /* One square of the tree: the objects it holds, how many there are, and its
     * four child squares once it has been cut. */
    typedef struct QuadSquare { QuadObject *objects; s32 count; struct QuadSquare *children; } QuadSquare;
    typedef struct { f32 x0, y0, x1, y1; } Rect;
    Rect r[4];
    u8 hit[4];
    s32 count;
    s32 lastHit;
    s32 i;
    s32 j;
    f32 mx, my, w, h;
    QuadObject *leaf;
    QuadSquare *square = (QuadSquare *)node;

    mx = QUARTER * (x0 + x1);
    my = QUARTER * (y0 + y1);
    count = 0;
    r[0].x0 = x0; r[0].y0 = y0; r[0].x1 = mx; r[0].y1 = my;
    r[1].x0 = mx; r[1].y0 = y0; r[1].x1 = x1; r[1].y1 = my;
    r[2].x0 = x0; r[2].y0 = my; r[2].x1 = mx; r[2].y1 = y1;
    r[3].x0 = mx; r[3].y0 = my; r[3].x1 = x1; r[3].y1 = y1;
    lastHit = -1;
    *(s32 *)hit = 0;
    for (i = 0; i < 4; i++) {
        if (ObjectBox[0] < r[i].x1 && ObjectBox[2] > r[i].x0
            && ObjectBox[1] < r[i].y1 && ObjectBox[3] > r[i].y0) {
            hit[i] = 1;
            lastHit = i;
            count++;
        }
    }
    if (count == 0) {
        Abend_Panic(NOT_IN_ANY);
        return;
    }
    if (count == 1) {
        if (square->children == 0) {
            square->children = (QuadSquare *)NewArray(AllocBlock(0x40, CHILDREN_TAG), Square_Init, Square_Destroy, 0xC, 4);
        }
        ((AddObject)quadTreeAddObject)(object, index, (char *)square->children + lastHit * 0xC, depth + 1,
                           r[lastHit].x0, r[lastHit].y0, r[lastHit].x1, r[lastHit].y1);
        return;
    }
    w = x1 - x0;
    h = y1 - y0;
    w = w > h ? w : h;
    if (w < MIN_SQUARE) {
        leaf = &((QuadObject *)LeafPool)[LeafUsed++];
        leaf->object = object;
        leaf->index = index;
        leaf->next = square->objects;
        square->objects = leaf;
        square->count++;
        LeafTotal++;
        return;
    }
    if (square->children == 0) {
        square->children = (QuadSquare *)NewArray(AllocBlock(0x40, CHILDREN_TAG), Square_Init, Square_Destroy, 0xC, 4);
    }
    for (j = 0; j < 4; j++) {
        if (hit[j] != 0) {
            ((AddObject)quadTreeAddObject)(object, index, (char *)square->children + j * 0xC, depth + 1,
                               r[j].x0, r[j].y0, r[j].x1, r[j].y1);
        }
    }
    #undef QUARTER
    #undef MIN_SQUARE
    #undef ObjectBox
    #undef NOT_IN_ANY
    #undef CHILDREN_TAG
    #undef LeafPool
    #undef LeafUsed
    #undef LeafTotal
    #undef NewArray
    #undef AllocBlock
    #undef Square_Init
    #undef Square_Destroy
}
#pragma scheduling on
/* QuadSquare array destroy callback: recursively destroys every child square in the array at offset 8, then frees this square's block when the array asks for it (deleteFlag &gt; 0). */ void *destroyQuadSquare(void *square, s32 deleteFlag) {
    /* Recursively destroy the child array stored at offset 8, then optionally free this node. */
    if (square != NULL) {
        s32 child = *(s32 *)((u8 *)square + 8);
        if (child != 0) {
            ((void (*)(void *, void *(*)(void *, s32)))freeArrayWithCallback)((void *)child, destroyQuadSquare);
        }
        if (deleteFlag > 0) {
            fn_80128668(square);
        }
    }
    return square;
}

extern s32 sQuadNodeCount;
extern s32 gQuadTreeLeafTotal;
extern u8 gBpxBuildWorkspace[];
extern void notifySolid(void *);
extern void freeRingAllocBlock(void *);
/* Init callback for constructNewArray: zero a quad-tree node's three words (nodes,
   count, children), bump the live-node counter sQuadNodeCount, and return the node. */
/* Init callback for constructNewArray: zero a fresh quad square's objects/count/children, bump the node counter sQuadNodeCount, and return the square. */ void *initQuadSquare(void *square) {
    register s32 *fields = (s32 *)square;
    fields[1] = 0; fields[2] = 0; fields[0] = 0;
    sQuadNodeCount = sQuadNodeCount + 1;
    return square;
}

/* Records one square of the BPX quad tree into the build workspace
   (gBpxBuildWorkspace): a 4-u16 record {object-index range start, end, child
   record slot or 0, 0} at `recordIndex`, the square's object indices appended
   to the workspace's u16 index array, and the running object total advanced by
   the square's count; then recurses into the square's four children. */
void serializeQuadSquares(void *squarePtr, s32 depth, s32 recordIndex) {
    extern u8 gBpxBuildWorkspace[];
    /* One square of the tree: the objects hung on it, how many there are, and
       its four children once it has been cut. */
    struct QuadSquare { struct QuadObject *objects; s32 count; struct QuadSquare *children; };
    /* One object hung on a square: the object, its index, and the next one. */
    struct QuadObject { void *object; s32 index; struct QuadObject *next; };
    struct SlotHolder { s32 slot; };
    struct QuadSquare *square = (struct QuadSquare *)squarePtr;
    struct SlotHolder slotHolder;
    s32 *slot = &slotHolder.slot;
    struct QuadObject *leaf;
    u16 *recordArray; u16 *rec; u16 index;
    s32 childOffset; s32 childRecord; s32 childCount;
    s32 topIndex = *(s32 *)(gBpxBuildWorkspace + 4);
    if (recordIndex >= topIndex) { *(s32 *)(gBpxBuildWorkspace + 4) = recordIndex + 1; }
    recordArray = *(u16 **)(gBpxBuildWorkspace + 0xC);
    recordArray[recordIndex * 4] = *(s32 *)gBpxBuildWorkspace;
    rec = recordArray + recordIndex * 4;
    rec[1] = *(s32 *)gBpxBuildWorkspace + (u16)square->count;
    rec[3] = 0;
    if (square->children != NULL) { rec[2] = *(s32 *)(gBpxBuildWorkspace + 4); } else { rec[2] = 0; }
    leaf = square->objects;
    while (leaf != NULL) {
        index = (u16)leaf->index;
        *slot = *(s32 *)(gBpxBuildWorkspace + 0x10);
        (*(u16 **)(gBpxBuildWorkspace + 0x18))[(*slot)++] = index;
        *(s32 *)(gBpxBuildWorkspace + 0x10) = *slot;
        leaf = leaf->next;
    }
    *(s32 *)gBpxBuildWorkspace = *(s32 *)gBpxBuildWorkspace + square->count;
    if (square->children != NULL) {
        childRecord = rec[2];
        *(s32 *)(gBpxBuildWorkspace + 4) += 4;
        childCount = 0; childOffset = 0;
        do {
            serializeQuadSquares((u8 *)square->children + childOffset, depth + 1, childRecord++);
            childCount++; childOffset += 0xC;
        } while (childCount < 4);
    }
}
#pragma dont_inline on
/* Reset the BPX quad-tree allocator: zero the node and leaf counters and clear the 0x1C-byte build workspace. */ void resetBpxQuadTreeAllocator(void) {
    /* Reset the BPX quad-tree linking allocator: zero both node counters and clear its 0x1C-byte state block. */
    u8 *workspace;
    sQuadNodeCount = 0;
    workspace = gBpxBuildWorkspace;
    gQuadTreeLeafTotal = 0;
    memset(workspace, 0, 0x1C);
}
#pragma dont_inline reset

#pragma push
#pragma processor 750
#pragma cplusplus on
/* Insert every ObjectLink of `links` into the quad tree rooted at `root`: take the world
 * box of the link's box component (obj+0x3C), expand it by 4.0f into gObjectBox (minX,
 * minZ, maxX, maxZ), then add the link to the tree, which covers +/-4000000 units. */
extern "C" void quadTreeAddObjectLinks(void *root, void **links, s32 count) {
    class V {
    public:
        virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
        virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
        virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
        virtual void getBounds(float *min, float *max);
    };
    f32 boxMin[3];
    f32 boxMax[3];
    f32 margin;
    void **link;
    s32 index;
    void *boxComponent;

    margin = sObjectBoxMargin;
    link = links;
    for (index = 0; index < count; index++) {
        boxComponent = *link;
        boxComponent = *(void **)((u8 *)boxComponent + 0x3C);
        ((V *)boxComponent)->getBounds(boxMin, boxMax);
        gObjectBox[0] = boxMin[0] - margin;
        gObjectBox[1] = boxMin[2] - margin;
        gObjectBox[2] = margin + boxMax[0];
        gObjectBox[3] = margin + boxMax[2];
        ((void (*)(void *, s32, void *, s32, f32, f32, f32, f32))quadTreeAddObject)(*link, index, root, 0, sWorldBoxMin, sWorldBoxMin, sWorldBoxMax, sWorldBoxMax);
        link++;
    }
}
#pragma pop
/* Copies the first `count` links of an object list, starting at `link`,
 * into the array `out` (the list countObjectLinks counts). */
/* Copies the first count links of the ObjectLink list into an array. */ void collectObjectLinks(void **out, s32 count, void *link) {
    void **dst = out;
    struct ObjectLink *node = link;
    for (; count > 0; count--) {
        *dst++ = node;
        node = node->next;
    }
}
#pragma push
#pragma cplusplus on
extern "C" void destroyQuadNode(void *node) {
    /* QuadNode destroy callback (serializeStaticObjects stores this in node->callback): for
     * each ObjectLink in the node's entry array at *(node + 4), release the link's
     * notify interface, destroy the BPX object the link stands for (vtable slot 0,
     * argument 1), then destroy the link itself (vtable slot 0x2C, argument 1);
     * finally free the node's heap block. */
    class EntryVTable {
    public:
        virtual void destroy(int);  /* slot 0x00: on the BPX object at link+0x3C */
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
        virtual void release(int); /* slot 0x2C: on the ObjectLink itself */
    };
    s32 offset = 0;
    s32 i = 0;
    void *link;
    void *bpxObject;

    while (i < *(s32 *)node) {
        link = *(void **)((unsigned char *)node + 4);
        link = *(void **)((unsigned char *)link + offset);
        notifySolid(link);
        link = *(void **)((unsigned char *)node + 4);
        link = *(void **)((unsigned char *)link + offset);
        bpxObject = *(void **)((unsigned char *)link + 0x3C);
        if (bpxObject != 0) {
            ((EntryVTable *)bpxObject)->destroy(1);
        }
        link = *(void **)((unsigned char *)node + 4);
        link = *(void **)((unsigned char *)link + offset);
        if (link != 0) {
            ((EntryVTable *)link)->release(1);
        }
        offset += 4;
        i++;
    }
    freeRingAllocBlock(node);
}
#pragma pop
/* Count the links in the object list headed by `link`, following each
 * ObjectLink.next at +0x44 until the NULL terminator. */
/* Count the links in the object list headed by `link`, following each ObjectLink.next at +0x44 until the NULL terminator. */ s32 countObjectLinks(struct ObjectLink *link) {
    s32 count = 0;
    goto check;
loop:
    link = link->next;
    count++;
check:
    if (link != NULL) goto loop;
    return count;
}

extern s32 lbl_8055E6F0;
extern void *lbl_8055E6F4;
extern u8 lbl_80335EC8[];
extern u8 lbl_80335ED4[];
extern u8 lbl_8055A8C8[1];
extern void *operatorNewArray(s32, void *);
extern void *taggedMemAlloc(void *, s32);
extern void freeNewArrayBlock(void *);
#pragma dont_inline on
/* Serializes the static-object list into a BPX quad tree: resets the tree
   allocator, links nearby objects, collects every link, builds a throwaway
   quad tree, then allocates one packed blob (count, index and leaf arrays)
   with a destroy callback, rebuilds the tree into it and serializes the quad
   squares; *arg0 is cleared and the blob returned. */
void *serializeStaticObjects(s32 *arg0)
{
  s32 tmp1[3];
  s32 tmp2[3];
  s32 size;
  s32 ec;
  void *buf;
  QuadNode *obj;
  void *p;
  s32 count;
  void *q;
  resetBpxQuadTreeAllocator();
  linkNearbyBpxObjects(*arg0);
  count = countObjectLinks((void *) (*arg0));
  size = count * 4;
  buf = operatorNewArray(size, lbl_80335EC8);
  collectObjectLinks(buf, count, (void *) (*arg0));
  tmp1[1] = 0;
  tmp1[2] = 0;
  tmp1[0] = 0;
  sQuadNodeCount++;
  lbl_8055E6F0 = 0;
  lbl_8055E6F4 = operatorNewArray(0x60000, lbl_80335ED4);
  quadTreeAddObjectLinks(tmp1, buf, count);
  freeNewArrayBlock(buf);
  freeNewArrayBlock(lbl_8055E6F4);
  lbl_8055E6F4 = NULL;
  if (tmp1[2] != 0)
  {
    ((void (*)(void *, void *(*)(void *, s32))) freeArrayWithCallback)((void *) tmp1[2], destroyQuadSquare);
  }
  obj = (QuadNode *) taggedMemAlloc(lbl_8055A8C8, (size + (sQuadNodeCount * 8)) + (gQuadTreeLeafTotal * 2) + 0x18);
  obj->count = count;
  p = ((u8 *) obj) + 0x18;
  ;
  ec = gQuadTreeLeafTotal;
  obj->e6ec = ec;
  obj->p = (s32) (((u8 *) obj) + 0x18);
  obj->q = (s32) (((u8 *) (((u8 *) obj) + 0x18)) + (count * 4U));
  obj->tail = (s32) (((u8 *) (((u8 *) (((u8 *) obj) + 0x18)) + (count * 4U))) + (ec * 2));
  obj->callback = (s32) destroyQuadNode;
  collectObjectLinks(p, count, (void *) (*arg0));
  tmp2[1] = 0;
  tmp2[2] = 0;
  tmp2[0] = 0;
  sQuadNodeCount++;
  lbl_8055E6F0 = 0;
  lbl_8055E6F4 = operatorNewArray(0x60000, lbl_80335ED4);
  quadTreeAddObjectLinks(tmp2, (void **) obj->p, obj->count);
  memset(gBpxBuildWorkspace, 0, 0x1C);
  *((s32 *) gBpxBuildWorkspace) = 0;
  *((s32 *) (gBpxBuildWorkspace + 8)) = sQuadNodeCount;
  *((s32 *) (gBpxBuildWorkspace + 0xC)) = obj->tail;
  *((s32 *) (gBpxBuildWorkspace + 0x14)) = obj->e6ec;
  *((s32 *) (gBpxBuildWorkspace + 0x18)) = obj->q;
  serializeQuadSquares(tmp2, 0, 0);
  freeNewArrayBlock(lbl_8055E6F4);
  lbl_8055E6F4 = NULL;
  *arg0 = 0;
  if (tmp2[2] != 0)
  {
    ((void (*)(void *, void *(*)(void *, s32))) freeArrayWithCallback)((void *) tmp2[2], destroyQuadSquare);
  }
  return obj;
}
#pragma dont_inline off
