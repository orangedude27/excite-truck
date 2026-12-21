#include <types.h>

extern s32 cnodeLiveCount;  /* cnodes handed out */
extern void **cnodePool; /* the "cnode::pool" ObjectPool */
extern s32 lbl_8055EFFC;  /* UIContexts handed out */
extern void **lbl_8055F000; /* the "UIContext::pool" ObjectPool */
extern s32 uiContextList;  /* head/tail record of the UI-context list */
extern s32 lbl_8055B980;  /* "cnode" heap tag */
extern char lbl_80340280[]; /* "cnode::pool" */
extern char lbl_80340290[]; /* "UIContext::pool" */
extern char lbl_803402A0[]; /* "UIContextBegin called twice! UIC" */
extern char lbl_803402F4[]; /* "UIContextTracker" */
extern char lbl_80340308[]; /* "UIcontext: Some contexts not pop..." */
extern char lbl_80340344[]; /* "UIContext" */
extern f32 lbl_805635E0;  /* 1.0f */
extern f32 lbl_805635E4;
extern void *operatorNew(u32, void *); /* named-heap allocation */
extern void *objectPoolConstruct(void *, void *, u32, u32); /* build an ObjectPool */
extern void *objectPoolAlloc(void **);     /* pop an element from a pool */
extern void objectPoolFree(void **, void *); /* push an element back onto a pool */
extern void allocAsyncResource(u32, void *);
extern void releaseAsyncResource(void *);
extern void Abend_Panic(const char *);
extern void Abend_Log(char *);
extern void removeTailNode(s32);
extern f32 dotProduct3(f32, f32, f32, f32, f32, f32); /* matrix multiply-accumulate */
extern void fn_80128668(void *);  /* free */
extern void *getTailPredecessorNode(void);
extern void *allocateUIContextNode(s32);

/* One entry of the UI draw-context stack (pushed by pushUIContext, popped by
 * popUIContext, current one from getCurrentUIContext); the game names the 0x3c-byte
 * object "UIContext" (lbl_80340344) and allocates it from "UIContext::pool".
 * The matrix is 3x3 row-major; composing two contexts (UIContext_combine) multiplies
 * them (left * right), adds the offsets and multiplies the three factors. */
typedef struct UIContext {
    f32 mtx[3][3];    /* 0x00 rotation/scale */
    f32 pos[3];       /* 0x24 x, y, z offset added to what is drawn */
    f32 brightness;   /* 0x30 scales the colour's top byte (applyGlobalBrightness) */
    f32 scale;        /* 0x34 scales the drawn size */
    f32 rate;         /* 0x38 line/text width rate */
} UIContext;          /* 0x3c bytes */

#define STR_CNODE_POOL      lbl_80340280 /* "cnode::pool" */
#define STR_UICONTEXT_POOL  lbl_80340290 /* "UIContext::pool" */
#define sCNodePool          cnodePool /* ObjectPool of 8-byte cnodes */
#define sCNodeLiveCount     cnodeLiveCount /* cnodes handed out */
#define sUIContextPool      lbl_8055F000 /* ObjectPool of 0x3c-byte UIContexts */
#define sUIContextLiveCount lbl_8055EFFC /* UIContexts handed out */
#define sUIContextList      uiContextList /* UI-context stack record: {head, tail} node links */
#define STR_UICONTEXT       lbl_80340344 /* "UIContext": the heap tag its contexts are allocated under */
#define STR_UICONTEXT_NOT_POPPED lbl_80340308 /* warning logged when shutdownUIContexts finds contexts left on the stack */

/* operator new(0x3c, "UIContext"): take one UIContext off "UIContext::pool"
 * (acquireUIContext, defined below without its two arguments). */
#define UIContext_New() ((void *(*)(int, void *))acquireUIContext)(0x3C, (void *)&STR_UICONTEXT)

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma scheduling invalid_target
/* Lazily builds the 8-entry cnode pool and pops one element, bumping the live count on success. */ void *acquireCNode(int size, void *heapTag) {
    /* Lazily allocate/initialize the "cnode::pool" (0x20 bytes, 8 entries) and
       bump its live-use count when pool acquisition succeeds. */
    void *pool;
    (void)size;
    (void)heapTag;
    if (cnodeLiveCount == 0) {
        pool = operatorNew(0x20, lbl_80340280);
        if (pool != 0) {
            pool = objectPoolConstruct(pool, lbl_80340280, 0x20, 8);
        }
        cnodePool = pool;
    }
    if (objectPoolAlloc(cnodePool) != 0) {
        cnodeLiveCount += 1;
    }
}
#pragma scheduling reset
#pragma cplusplus on
/* Return a cnode to the "cnode::pool" object pool and, once the pool's live count drops to 0, destroy the pool itself and clear the pointer. */ extern "C" void releaseCNode(void *node) {
    /* Return a context to its object pool and destroy the pool when the live count reaches zero. */
    class PoolObject { public: virtual ~PoolObject(); };
    objectPoolFree(cnodePool, node);
    if (--cnodeLiveCount == 0) {
        delete (PoolObject *)cnodePool;
        cnodePool = 0;
    }
}
#pragma cplusplus reset
#pragma push
#pragma scheduling invalid_target
/* Lazily create the "UIContext::pool" of 0x3c-byte UIContexts, then pop one and count it live. */ int acquireUIContext(int unused, void *unusedTag) {
    /* Lazily create the "UIContext::pool" of 0x3c-byte UIContexts, then bump the
     * live-use count when a context is successfully taken from it. */
    void *uiPool;
    int slot;
    (void)unused;
    (void)unusedTag;
    if (sUIContextLiveCount == 0) {
        uiPool = operatorNew(0x20, STR_UICONTEXT_POOL);
        if (uiPool != 0) {
            uiPool = objectPoolConstruct(uiPool, STR_UICONTEXT_POOL, 0x20, 0x3c);
        }
        sUIContextPool = uiPool;
    }
    slot = (int)objectPoolAlloc(sUIContextPool);
    if (slot != 0) {
        sUIContextLiveCount += 1;
    }
    return slot;
}
#pragma pop

#pragma dont_inline on
#pragma cplusplus on
// Releases one UIContext: pushes it back onto the "UIContext::pool" free list
// (objectPoolFree) and, once the last context handed out is back, deletes the pool
// itself through its virtual destructor and forgets it.
/* Release one UIContext: push it back onto the "UIContext::pool" free list and, once the last context handed out is back, delete the pool itself through its virtual destructor and forget it. */ extern "C" void releaseUIContext(void *uiContext) {
    class PoolObject { public: virtual ~PoolObject(); };
    objectPoolFree(sUIContextPool, uiContext);
    if (--sUIContextLiveCount == 0) {
        delete (PoolObject *)sUIContextPool;
        sUIContextPool = 0;
    }
}
#pragma cplusplus reset
#pragma push
#pragma scheduling invalid_target
/* Create the global UI-context list record once: panic ("UIContextBegin called twice!") if it already exists, otherwise allocate the 8-byte {head, tail} record under the "UIContextTracker" heap tag and start it empty. */ void initUIListRecord(void) {
    /* Initialize the global list record: warn if one already exists, allocate an 8-byte {head, tail} block, and clear both links. */
    if (uiContextList != 0) ((void (*)(const char *, ...))Abend_Panic)(lbl_803402A0);
    uiContextList = (s32)operatorNew(8, lbl_803402F4);
    *(s32 *)uiContextList = 0;
    ((s32 *)uiContextList)[1] = *(s32 *)uiContextList;
}
#pragma push
#pragma scheduling invalid_target
#pragma dont_inline on
void shutdownUIContexts(void) {
    /* Shut down the UI-context list: if nodes remain, log the warning, drain every
       node back to the cnode pool, clear the list record, then free the record itself. */
    void *node;

    if (((s32 *)sUIContextList)[1] != 0) {
        ((void (*)(char *, ...))Abend_Log)(STR_UICONTEXT_NOT_POPPED);
        node = getTailPredecessorNode();
        goto test;
loop:
        removeTailNode(((s32 *)sUIContextList)[1]);
        node = getTailPredecessorNode();
test:
        if (node != 0)
            goto loop;
        releaseCNode((void *)((s32 *)sUIContextList)[1]);
        ((s32 *)sUIContextList)[1] = 0;
        ((s32 *)sUIContextList)[0] = 0;
    }
    fn_80128668((void *)sUIContextList);
    sUIContextList = 0;
}
#pragma dont_inline off
#pragma pop
/* Return the node whose next link is the list tail, or 0 if the list is empty or has a single node. */ void *getTailPredecessorNode(void) {
    /* Return the node whose next link is the list tail, or 0 if the list is empty. */
    u32 *list = (u32 *)uiContextList;
    u32 *node = (u32 *)list[0];
    u32 tail;
    if (!node) return 0;
    tail = list[1];
    if ((u32)node == tail) return 0;
    while (node[1] != tail) node = (u32 *)node[1];
    return node;
}

/* Allocate a cnode for the UI context list, storing the value with a null next link. */ void *allocateUIContextNode(s32 initialValue) {
    /* Allocate a cnode for the UI context list, storing value with a null next link. */
    void *node = ((void *(*)(s32, void *))acquireCNode)(8, &lbl_8055B980);
    ((s32 *)node)[0] = initialValue;
    ((s32 *)node)[1] = 0;
    return node;
}

/* Push a UI context onto the global UI-context stack: allocate a cnode whose
 * value is the caller's context pointer (forwarded through r4) and append it
 * to the {head, tail} list record in uiContextList. */
void pushUIContext(void *context) {
    s32 *node = (s32 *)((void *(*)(void))allocateUIContextNode)();
    if (((s32 *)uiContextList)[1] == 0) {
        ((s32 *)uiContextList)[0] = (s32)node;
        ((s32 *)uiContextList)[1] = ((s32 *)uiContextList)[0];
    } else {
        ((s32 *)((s32 *)uiContextList)[1])[1] = (s32)node;
        ((s32 *)uiContextList)[1] = (s32)node;
    }
}

#pragma dont_inline on
/* Detach the tail node's predecessor from the UI-context list (clearing the list if empty), then release the node to its pool. */ void removeTailNode(s32 node) {
    /* Detach the tail node's predecessor from the list in uiContextList, then release arg0. */
    void *prevNode;

    prevNode = getTailPredecessorNode();
    if (prevNode == 0) {
        ((s32 *)uiContextList)[1] = 0;
        ((s32 *)uiContextList)[0] = ((s32 *)uiContextList)[1];
    } else {
        ((s32 *)prevNode)[1] = 0;
        ((s32 *)uiContextList)[1] = (s32)prevNode;
    }
    releaseCNode((void *)node);
}
#pragma dont_inline reset

/* Pop the top UI context off the stack by releasing the tail node of the
   global UI-context list. */
void popUIContext(void) {
    removeTailNode(((s32 *)sUIContextList)[1]);
}

s32 getCurrentUIContext(void) {
    /* Return the value stored in the tail node of the UI-context stack (the current UIContext), or 0 when the stack is empty. */
    s32 *currentNode = (s32 *)((s32 *)uiContextList)[1];
    if (currentNode) return *currentNode;
    return 0;
}

#pragma push
#pragma processor 750
#pragma scheduling on
void *uiContextNewFromTransform(f32 *templateCtx, f32 brightness) {
    /* Take a fresh UIContext off the "UIContext::pool" pool and start it as a copy
     * of the draw transform `proto` -- its 3x3 matrix and the three offsets, the
     * first 0x30 bytes of a UIContext, word by word through two temporaries --
     * with the given brightness and scale and rate both 1.0.  Callers push the
     * result (pushUIContext) to draw a widget in this new context. */
    s32 tempA = 0;
    s32 *dstWords = (s32 *)UIContext_New();
    s32 *srcWords = (s32 *)templateCtx;
    s32 tempB;
    f32 oneF;
    tempB = srcWords[0];
    tempA = srcWords[1];
    dstWords[0] = tempB;
    tempB = srcWords[2];
    dstWords[1] = tempA;
    tempA = srcWords[3];
    dstWords[2] = tempB;
    tempB = srcWords[4];
    dstWords[3] = tempA;
    tempA = srcWords[5];
    dstWords[4] = tempB;
    tempB = srcWords[6];
    dstWords[5] = tempA;
    tempA = srcWords[7];
    dstWords[6] = tempB;
    tempB = srcWords[8];
    dstWords[7] = tempA;
    tempA = srcWords[9];
    dstWords[8] = tempB;
    tempB = srcWords[10];
    dstWords[9] = tempA;
    tempA = srcWords[11];
    dstWords[10] = tempB;
    oneF = lbl_805635E0; /* 1.0f */
    dstWords[11] = tempA;
    ((UIContext *)dstWords)->brightness = brightness;
    ((UIContext *)dstWords)->scale = oneF;
    ((UIContext *)dstWords)->rate = oneF;
    return dstWords;
}
#pragma pop

/* Tail-call wrapper: release the given UIContext back to the shared pool via releaseUIContext. */
/* Tail-call wrapper that releases one UIContext back to the shared pool via releaseUIContext. */ void uiContextRelease(void *context) {
    releaseUIContext(context);
}

/* Push a new UI draw context: build the 12-float template of an identity 3x3 matrix followed by a zero translation and hand it to uiContextNewFromTransform with full brightness. */ void pushIdentityUIContext(void) {
    /* Build an identity 3x3 rotation/translation matrix and install it as the current UI context. */
    f32 identityTemplate[12];
    identityTemplate[0] = 1.0f;
    identityTemplate[1] = 0.0f;
    identityTemplate[2] = 0.0f;
    identityTemplate[3] = 0.0f;
    identityTemplate[4] = 1.0f;
    identityTemplate[5] = 0.0f;
    identityTemplate[6] = 0.0f;
    identityTemplate[7] = 0.0f;
    identityTemplate[8] = 1.0f;
    identityTemplate[9] = 0.0f;
    identityTemplate[10] = 0.0f;
    identityTemplate[11] = 0.0f;
    uiContextNewFromTransform(identityTemplate, 1.0f);
}

#pragma push
#pragma processor 750
/* Combines two UI draw-contexts into `dst`: the 3x3 matrices multiply
 * (dst->mtx = left->mtx * right->mtx), the draw offsets add and the three
 * factors (brightness, scale, rate) multiply.  Callers build a widget's own
 * context, combine it with the current one (getCurrentUIContext) and push the result
 * (pushUIContext) for the widget to draw in.  When `dst` is one of the inputs
 * every product goes through a temporary first, so nothing is overwritten
 * before the last row that reads it. */
/* Combine two UI draw-contexts into dst: multiply the 3x3 matrices (dst = left * right), add the position offsets and multiply the brightness/scale/rate factors. Aliasing dst with an input is handled by staging every matrix product in a temporary before storing. */ void UIContext_combine(UIContext *dst, const UIContext *left, const UIContext *right) {
    f32 m00, m10, m20, m01, m11, m21, m02, m12, m22;

    dst->brightness = left->brightness * right->brightness;
    dst->scale = left->scale * right->scale;
    dst->rate = left->rate * right->rate;
    if (dst == left || dst == right) {
        m00 = dotProduct3(right->mtx[0][0], left->mtx[0][0], right->mtx[1][0], left->mtx[0][1], right->mtx[2][0], left->mtx[0][2]);
        m10 = dotProduct3(right->mtx[0][0], left->mtx[1][0], right->mtx[1][0], left->mtx[1][1], right->mtx[2][0], left->mtx[1][2]);
        m20 = dotProduct3(right->mtx[0][0], left->mtx[2][0], right->mtx[1][0], left->mtx[2][1], right->mtx[2][0], left->mtx[2][2]);
        m01 = dotProduct3(right->mtx[0][1], left->mtx[0][0], right->mtx[1][1], left->mtx[0][1], right->mtx[2][1], left->mtx[0][2]);
        m11 = dotProduct3(right->mtx[0][1], left->mtx[1][0], right->mtx[1][1], left->mtx[1][1], right->mtx[2][1], left->mtx[1][2]);
        m21 = dotProduct3(right->mtx[0][1], left->mtx[2][0], right->mtx[1][1], left->mtx[2][1], right->mtx[2][1], left->mtx[2][2]);
        m02 = dotProduct3(right->mtx[0][2], left->mtx[0][0], right->mtx[1][2], left->mtx[0][1], right->mtx[2][2], left->mtx[0][2]);
        m12 = dotProduct3(right->mtx[0][2], left->mtx[1][0], right->mtx[1][2], left->mtx[1][1], right->mtx[2][2], left->mtx[1][2]);
        m22 = dotProduct3(right->mtx[0][2], left->mtx[2][0], right->mtx[1][2], left->mtx[2][1], right->mtx[2][2], left->mtx[2][2]);
        dst->mtx[0][0] = m00; dst->mtx[1][0] = m10; dst->mtx[2][0] = m20;
        dst->mtx[0][1] = m01; dst->mtx[1][1] = m11; dst->mtx[2][1] = m21;
        dst->mtx[0][2] = m02; dst->mtx[1][2] = m12; dst->mtx[2][2] = m22;
    } else {
        dst->mtx[0][0] = dotProduct3(right->mtx[0][0], left->mtx[0][0], right->mtx[1][0], left->mtx[0][1], right->mtx[2][0], left->mtx[0][2]);
        dst->mtx[1][0] = dotProduct3(right->mtx[0][0], left->mtx[1][0], right->mtx[1][0], left->mtx[1][1], right->mtx[2][0], left->mtx[1][2]);
        dst->mtx[2][0] = dotProduct3(right->mtx[0][0], left->mtx[2][0], right->mtx[1][0], left->mtx[2][1], right->mtx[2][0], left->mtx[2][2]);
        dst->mtx[0][1] = dotProduct3(right->mtx[0][1], left->mtx[0][0], right->mtx[1][1], left->mtx[0][1], right->mtx[2][1], left->mtx[0][2]);
        dst->mtx[1][1] = dotProduct3(right->mtx[0][1], left->mtx[1][0], right->mtx[1][1], left->mtx[1][1], right->mtx[2][1], left->mtx[1][2]);
        dst->mtx[2][1] = dotProduct3(right->mtx[0][1], left->mtx[2][0], right->mtx[1][1], left->mtx[2][1], right->mtx[2][1], left->mtx[2][2]);
        dst->mtx[0][2] = dotProduct3(right->mtx[0][2], left->mtx[0][0], right->mtx[1][2], left->mtx[0][1], right->mtx[2][2], left->mtx[0][2]);
        dst->mtx[1][2] = dotProduct3(right->mtx[0][2], left->mtx[1][0], right->mtx[1][2], left->mtx[1][1], right->mtx[2][2], left->mtx[1][2]);
        dst->mtx[2][2] = dotProduct3(right->mtx[0][2], left->mtx[2][0], right->mtx[1][2], left->mtx[2][1], right->mtx[2][2], left->mtx[2][2]);
    }
    dst->pos[0] = left->pos[0] + right->pos[0];
    dst->pos[1] = left->pos[1] + right->pos[1];
    dst->pos[2] = left->pos[2] + right->pos[2];
}
#pragma pop
