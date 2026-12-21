/* Fixed-size block pool ("Joint Pool"): construct/initialize, rebuild the free
 * list, pop/push elements and destroy the pool. */

typedef signed int s32;
typedef unsigned char u8;
extern char lbl_8032A5FC[]; /* "Panic: out of memory in pool(%s)" */
#define sPanicPoolEmpty lbl_8032A5FC
extern char lbl_8032A5D8[]; /* "Unable to allocate memory for pool" */
#define sPanicPoolAlloc lbl_8032A5D8
extern char objectPoolVtable[]; /* this class's vtable */
int Abend_Panic(int *, ...);
int freeRingAllocBlock(int);
int fn_80128668(void *);
#pragma scheduling 603
/* Construct a fixed-size block pool: install its vtable and initialize it with no caller-supplied buffer. */
void *objectPoolConstruct(void *self, int name, int count, int blockSize) {
    *(int **)self = (int *)objectPoolVtable;
    objectPoolInit(self, name, count, blockSize, 0);
    return self;
}
extern s32 taggedMemAlloc(s32, s32);
extern void objectPoolRebuildFreeList(void *);
s32 objectPoolInit(void *pool, s32 name, s32 count, s32 blockSize, s32 userBuffer) {
    #pragma scheduling 603
    u8 *base = (u8 *)pool;
    s32 blockBuffer;
    /* Initialize a fixed-size block pool: set the panic-when-empty/user-buffer flags, name, block size and count, take the caller's buffer or allocate count*blockSize, seed the free list, and panic if allocation fails. */
    *(u8 *)(base + 5) = (u8)(userBuffer != 0);
    *(u8 *)(base + 4) = 1;
    *(s32 *)(base + 0x14) = blockSize;
    *(s32 *)(base + 0x18) = count;
    *(s32 *)(base + 8) = name;
    if (userBuffer == 0) {
        *(s32 *)(base + 0xC) = taggedMemAlloc(name, count * blockSize);
    } else {
        *(s32 *)(base + 0xC) = userBuffer;
    }
    blockBuffer = *(s32 *)(base + 0xC);
    if (blockBuffer != 0) {
        *(s32 *)(base + 0x10) = blockBuffer;
        objectPoolRebuildFreeList(base);
        return;
    }
    Abend_Panic((int *)&sPanicPoolAlloc);
}

/* Fields of the fixed-size block pool (same layout objectPoolDestroy uses locally). */
struct Pool {
    void **vtable;      /* +0x00 */
    u8 panicWhenEmpty;  /* +0x04: panic instead of returning 0 when exhausted */
    u8 userBuffer;      /* +0x05: buffer came from the caller, so don't free it */
    const char *name;   /* +0x08 */
    void *buffer;       /* +0x0C: storage for the blocks */
    void *freeList;     /* +0x10: next free block */
    s32 blockSize;      /* +0x14 */
    s32 count;          /* +0x18 */
    s32 usedCount;      /* +0x1C */
};

#pragma push
#pragma scheduling 603
/* Rebuild the free list of a fixed-size block pool: thread every block to the
 * next one, terminate the last with a null pointer, and reset the used count. */
void objectPoolRebuildFreeList(void *pool) {
    struct Pool *p = (struct Pool *)pool;
    char *firstBlock = (char *)p->freeList;
    char *lastBlock = firstBlock + (p->count - 1) * *(volatile int *)&p->blockSize;
    char *block;
    for (block = firstBlock; block < lastBlock; block += *(volatile int *)&p->blockSize) {
        *(char **)block = block + *(volatile int *)&p->blockSize;
    }
    *(int *)lastBlock = 0;
    p->usedCount = 0;
}
#pragma pop
/* Destructor of the fixed-size block pool (built by objectPoolConstruct/objectPoolInit, which
 * allocate `count` blocks of `blockSize` bytes and thread them into a free list;
 * one instance is the "Joint Pool").  Restores this class's vtable, releases the
 * block buffer unless the caller supplied it, clears the pointer and, when
 * `deleteFlag` is set, releases the pool object itself. */
void *objectPoolDestroy(void *pool, s32 deleteFlag) {
    struct Pool {
        void **vtable;      /* +0x00 */
        u8 panicWhenEmpty;  /* +0x04: panic instead of returning 0 when exhausted */
        u8 userBuffer;      /* +0x05: buffer came from the caller, so don't free it */
        const char *name;   /* +0x08 */
        void *buffer;       /* +0x0C: storage for the blocks */
        void *freeList;     /* +0x10: next free block */
        s32 blockSize;      /* +0x14 */
        s32 count;          /* +0x18 */
        s32 usedCount;      /* +0x1C */
    };
    /* Callees still carry generated names (wide renames blocked):
     * freeRingAllocBlock frees a "MemAlloc" heap block (allocation source id 1),
     * fn_80128668 frees a C++ "new" object (allocation source id 3);
     * both tail-call MemFreeRing. */
#define freeAllocBlock freeRingAllocBlock
#define freeCppObject fn_80128668

    if (pool != 0) {
        struct Pool *fields = (struct Pool *)pool;
        fields->vtable = (void **)objectPoolVtable;
        if (fields->userBuffer == 0) {
            freeAllocBlock((s32)fields->buffer);
        }
        fields->buffer = 0;
        if (deleteFlag > 0) freeCppObject(pool);
    }

#undef freeAllocBlock
#undef freeCppObject
    return pool;
}
/* Pop and return the next free element from a fixed-size block pool; panic if it is empty and flagged to require elements, otherwise return null. */
int *objectPoolAlloc(void *pool) {
    int *element = *(int **)((char *)pool + 0x10);
    int *freeBlock;
    if (element == 0) {
        if (*((u8 *)pool + 4) != 0) {
            Abend_Panic((int *)&sPanicPoolEmpty, *(int *)((char *)pool + 8));
        } else {
            return 0;
        }
    }
    freeBlock = *(int **)((char *)pool + 0x10);
    if (freeBlock != 0) *(int **)((char *)pool + 0x10) = (int *)*freeBlock;
    *(int *)((char *)pool + 0x1c) += 1;
    return element;
}

/* Push element onto the ObjectPool free list (head at +0x10) and decrement the live count (+0x1C). */ void objectPoolFree(void *pool, int *element) {
    /* Push element onto the ObjectPool free list (head at +0x10) and decrement the live count (+0x1C). */
    *element = *(int *)((char *)pool + 0x10);
    *(int *)((char *)pool + 0x10) = (int)element;
    *(int *)((char *)pool + 0x1c) -= 1;
}
