// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
typedef unsigned char u8;
typedef signed int s32;
__declspec(section ".sdata") extern char kSeqNodeNameKey[];
__declspec(section ".sdata") extern char *gFlipBookFactoryPair[];
extern char kMsgUnrecognizedEfxType[];
extern int stricmp(const char *, const char *);
extern int Abend_Panic(char *, ...);
extern s32 FlipBook_releaseThunk(s32 flipBook); /* FlipBook_release: drop one reference */
extern s32 fn_80128668(void *);
extern s32 freeArrayWithCallback(s32, void *);
void *destroyFlipBookHolderEntry(void *, s32);
extern char lbl_803493C0[];
/* FlipBookElem -- the 8-byte element createFlipBookElem builds for a "FlipBookElem"
 * scene node (that string is its allocation tag).  Its vtable lbl_803493C0:
 *   0x08 destroyFlipBookElem destructor   0x0C isFlipBookElem isValid
 *   0x10 getFlipBookElemDuration duration     0x14 playFlipBookElem play(position, time)
 * Its only member is the named "FlipBook" keyframe collection FlipBook_create
 * hands out (refcount at +0x28, next link at +0x20, entries at +0x24). */
typedef struct {
    void *vtable; /* 0x00 lbl_803493C0 */
    s32 book;     /* 0x04 FlipBook *collection, from FlipBook_create */
} FlipBookElem;
#define FlipBookElem_vtable lbl_803493C0
#define FlipBook_release    FlipBook_releaseThunk
#define Mem_freeObject      fn_80128668
extern float lbl_80564578;

extern void *operatorNew(s32, const char *);
extern s32 FlipBook_create(s32, s32);
typedef struct { void *pad[5]; s32 (*method)(void *, char *); } Vtbl14;
typedef struct { void *pad[23]; s32 (*method)(void *, char *); } Vtbl5C;
typedef struct { void *pad[3]; s32 (*method)(void *); } VtblC;
typedef struct { void *pad[2]; void (*method)(void *, s32); } Vtbl8;
extern char lbl_80349368[];
extern char lbl_80349378[];
__declspec(section ".sdata") extern char lbl_8055CA30[];
#pragma scheduling invalid_target
#pragma cplusplus on
/* Allocates an 8-byte object for a "FlipBookElem", initializes its vtable and a computed field from the "resource" and "config" virtual queries, and deletes it (returns NULL) if its validity check fails. */
/* Create a FlipBookElem for a "FlipBookElem" scene node: its "resource" and "config" queries build the FlipBook collection, and the element is deleted (NULL returned) when it turns out not to be valid. */ extern "C" void *createFlipBookElem(void *node) {
    struct Dummy {
        virtual void v0(int);
        virtual int v1();
        virtual void v2();
        virtual int v3(char *);
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual int v21(char *);
    };
    s32 resource;
    void *element;
    element = operatorNew(8, lbl_80349368);
    if (element != 0) {
        *(void **)element = &lbl_803493C0;
        resource = ((Dummy *)node)->v3(lbl_80349378);
        *(s32 *)((char *)element + 4) = FlipBook_create(resource, ((Dummy *)node)->v21(lbl_8055CA30));
    }
    if (element != 0 && ((Dummy *)element)->v1() == 0) {
        if (element != 0)
            ((Dummy *)element)->v0(1);
        element = 0;
    }
    return element;
}

#pragma dont_inline on
/* Build the handler for an efx-seq value-file node: query the node's "name" property, dispatch to the matching factory (FlipBookElem via gFlipBookFactoryPair), or panic with the unrecognized type. */ extern "C" void *createSeqNodeElement(void *node) {
    struct Dummy {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual char *v3(char *);
    };
    s32 handled = 0;
    void *element = 0;
    char *typeName = ((Dummy *)node)->v3(kSeqNodeNameKey);

    /* Create the FlipBookElem handler when the node's "name" is "FlipBookElem" (gFlipBookFactoryPair factory/name pair); otherwise log the unrecognized type. */
    if (stricmp(gFlipBookFactoryPair[1], typeName) == 0) {
        element = ((void *(*)(void *))gFlipBookFactoryPair[0])(node);
        handled = 1;
    }
    if (handled == 0) {
        Abend_Panic(kMsgUnrecognizedEfxType, typeName);
    }
    return element;
}
#pragma dont_inline reset
#pragma cplusplus reset
#pragma scheduling on
__declspec(section ".sdata") extern char kSeqNodeNameKey[];
__declspec(section ".sdata") extern char *gFlipBookFactoryPair[];
extern char kMsgUnrecognizedEfxType[];
extern int stricmp(const char *, const char *);
extern int Abend_Panic(char *, ...);
extern void *createSeqNodeElement(void *);
__declspec(section ".sdata") extern char lbl_8055CA48[];
__declspec(section ".sdata") extern char lbl_8055CA50[];
#pragma scheduling invalid_target
struct Vec97354 { float x; float y; float z; };
#pragma cplusplus on
struct Arg1Dummy97354 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual float m24(char *);
    virtual void w28(); virtual void w2C(); virtual void w30(); virtual void w34();
    virtual Vec97354 m38(char *, Vec97354 *);
};
struct ObjDummy97354 {
    virtual void u0(); virtual void u1();
    virtual float get();
};
static inline float Arg1_get24_97354(void *p, char *k) { return ((Arg1Dummy97354 *)p)->m24(k); }
static inline Vec97354 Arg1_get38_97354(void *p, char *k, Vec97354 *in) { return ((Arg1Dummy97354 *)p)->m38(k, in); }
static inline float Obj_get10_97354(void *p) { return ((ObjDummy97354 *)p)->get(); }
#pragma cplusplus reset
s32 fn_80297354(void *arg0, void *arg1) {
    struct Vec3 { float x; float y; float z; };
    void *obj = createSeqNodeElement(arg1);
    if (obj != 0) {
        struct Vec3 value;
        struct Vec3 copy;
        struct Vec3 defaults;
        float initial;

        initial = Arg1_get24_97354(arg1, lbl_8055CA48);
        defaults.x = 0.0f;
        defaults.y = 0.0f;
        *(float *)arg0 = initial;
        defaults.z = 0.0f;
        copy = defaults;
        ((void (*)(struct Vec3 *, void *, char *, struct Vec3 *))(*(void **)((char *)*(void **)arg1 + 0x38)))(&value, arg1, lbl_8055CA50, &copy);
        *(float *)((char *)arg0 + 4) = value.x;
        *(float *)((char *)arg0 + 8) = value.y;
        *(float *)((char *)arg0 + 12) = value.z;
        *(void **)((char *)arg0 + 16) = obj;
        *(float *)((char *)arg0 + 20) = *(float *)arg0 + Obj_get10_97354(obj);
    }
    return obj != 0;
}
#pragma scheduling on
__declspec(section ".sdata") extern char sSeqNodeName[];
// True when a parsed list entry's virtual name is "seq" (case-insensitive).
#pragma push
#pragma cplusplus on
#pragma dont_inline
extern "C" s32 isSequenceNode(void *valueNode) {
    class NameNode {
    public:
        virtual char *getName();
    };
    return stricmp(((NameNode *)valueNode)->getName(), (const char *)sSeqNodeName) == 0;
}
#pragma cplusplus reset
#pragma pop
#pragma dont_inline
/* Returns the largest end time (entry +0x14) over the 0x18-byte entries of a
   FlipBookElem collection, or 0.0 when the collection has no entries. */
/* Largest end time (+0x14) over the 0x18-byte FlipBookElem entries, or 0.0 when empty. */ float getFlipBookMaxEndTime(void *collection) {
    s32 entryCount = *(s32 *)((u8 *)collection + 4);
    float maxEndTime = lbl_80564578;
    s32 entryOffset = 0;
    while (entryCount > 0) {
        float endTime = *(float *)(*(u8 **)collection + entryOffset + 0x14);
        maxEndTime = (maxEndTime > endTime) ? maxEndTime : endTime;
        entryOffset += 0x18;
        entryCount--;
    }
    return maxEndTime;
}

extern s32 isResourceRegistered(void);
extern void *getValueFile(void *);
extern void releaseValueFile(void *);
extern void *operatorNewArray(s32, const char *, s32);
extern void *constructNewArray(void *, void *, void *, s32, s32);
extern void initFlipBookHolderEntry(void *);
extern char lbl_803493A8[];
extern char lbl_803493B4[];
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
#pragma dont_inline on
#pragma cplusplus on
/* Builds an FXSequence from the "seq" nodes of a parsed value file: counts matching nodes, allocates the header and 0x18-byte node array, fills each entry, caches the maximum end time, and frees everything if any entry fails. */ /* Builds an FXSequence from the "seq" nodes of a parsed value file: counts matching nodes, allocates the header and 0x18-byte node array, fills each entry via fn_80297354, caches the maximum end time, and frees everything if an entry fails. */ extern "C" void *createFXSequence(void *path) {
    class Iterator {
    public:
        virtual void v0();
        virtual void *get(s32);
    };
    s32 seqCount;
    void *sequence;
    void *iterator;
    void *node;
    void *nodesStorage;
    s32 firstIndex;
    s32 nodesSize;
    sequence = 0;
    if (isResourceRegistered() != 0) {
        iterator = getValueFile(path);
        seqCount = 0;
        firstIndex = 0;
        for (;;) {
            node = ((Iterator *)iterator)->get(firstIndex);
            if (node == 0)
                break;
            firstIndex++;
            if (isSequenceNode(node) != 0)
                seqCount++;
        }
        if (seqCount != 0) {
            sequence = operatorNew(0xC, lbl_803493A8);
            *(s32 *)((u8 *)sequence + 4) = seqCount;
            nodesSize = seqCount * 0x18;
            nodesStorage = operatorNewArray(nodesSize + 0x10, lbl_803493B4, nodesSize);
            *(void **)sequence = constructNewArray(nodesStorage, (void *)initFlipBookHolderEntry, (void *)destroyFlipBookHolderEntry, 0x18, seqCount);
            {
                s32 writeOffset = 0;
                s32 allValid = 1;
                s32 srcIndex = 0;
                while (srcIndex < firstIndex) {
                    path = ((Iterator *)iterator)->get(srcIndex);
                    if (isSequenceNode(path) != 0) {
                        void *entry = (u8 *)*(void **)sequence + writeOffset;
                        writeOffset += 0x18;
                        if (fn_80297354(entry, path) == 0) {
                            allValid = 0;
                            break;
                        }
                    }
                    srcIndex++;
                }
                if (allValid != 0)
                    *(float *)((u8 *)sequence + 8) = getFlipBookMaxEndTime(sequence);
                else {
                    freeArrayWithCallback(*(s32 *)sequence, (void *)destroyFlipBookHolderEntry);
                    fn_80128668(sequence);
                    sequence = 0;
                }
            }
        }
        releaseValueFile(iterator);
    }
    return sequence;
}
#pragma cplusplus reset
#pragma dont_inline reset
#pragma scheduling on

#pragma push
#pragma cplusplus on
/* Deleting destructor for a flip-book entry: destroy its owned flip-book object
 * via virtual destroy(1), clear the pointer, and optionally free the entry. */
/* Deleting destructor for a flip-book holder entry: destroy its owned flip-book object via virtual destroy(1), clear the pointer, and optionally free the entry. */ extern "C" void *destroyFlipBookHolderEntry(void *entry, s32 shouldDelete) {
    struct FlipBookVTable {
        virtual void destroy(s32);
    };
    if (entry != 0) {
        void *flipBook = *(void **)((char *)entry + 0x10);
        if (flipBook != 0) {
            if (flipBook != 0)
                ((FlipBookVTable *)flipBook)->destroy(1);
            *(void **)((char *)entry + 0x10) = 0;
        }
        if (shouldDelete > 0)
            fn_80128668(entry);
    }
    return entry;
}
#pragma pop
/* Construct one flip-book holder entry: clear its owned flip-book pointer at +0x10 (paired with destroyFlipBookHolderEntry). */
void initFlipBookHolderEntry(void *entry) {
    *(s32 *)((u8 *)entry + 0x10) = 0;
}

/* Deleting destructor for the entry holder: destroy its array of entries, then free the holder. */
/* Deleting destructor: destroy the holder's entry array, then free the holder. */ void destroyFlipBookHolder(s32 *holder) {
#define destroyObjectArray freeArrayWithCallback
#define destroyFlipBookEntry destroyFlipBookHolderEntry
    destroyObjectArray(*holder, &destroyFlipBookEntry);
    Mem_freeObject(holder);
#undef destroyObjectArray
#undef destroyFlipBookEntry
}

#pragma push
#pragma processor 750
#pragma cplusplus on
extern "C" s32 updateFXSequence(void *sequence, void *position, float elapsed) {
    /* Plays an FXSequence at `elapsed`: for each entry whose [start, end] window
       contains the time, add the entry's offset to `position` and hand that to the
       entry's callback with the time since the entry started; returns whether the
       sequence is still running (elapsed < its duration at +8). */
    struct FXEntryCallback {
        virtual void v0(int);
        virtual int v1();
        virtual void v2();
        virtual void v3(float *, float);
    };
    register s32 entryOffset = 0;
    register s32 entryIndex = 0;
    u8 *entry;
    float entryPos[3];
    float posX, posY, posZ;
    void *callback;
    s32 running;
    while (entryIndex < *(s32 *)((u8 *)sequence + 4)) {
        entry = *(u8 **)sequence + entryOffset;
        if (elapsed >= *(float *)entry && elapsed <= *(float *)(entry + 0x14)) {
            posX = *(float *)position;
            posY = *(float *)((u8 *)position + 4);
            posZ = *(float *)((u8 *)position + 8);
            entryPos[0] = posX + *(float *)(entry + 4);
            entryPos[1] = posY + *(float *)(entry + 8);
            entryPos[2] = posZ + *(float *)(entry + 0xc);
            callback = *(void **)(entry + 0x10);
            ((FXEntryCallback *)callback)->v3(entryPos, elapsed - *(float *)entry);
        }
        entryOffset += 0x18;
        entryIndex++;
    }
    running = elapsed < *(float *)((u8 *)sequence + 8);
    return running;
}
#pragma pop
/* Deleting destructor of a FlipBookElem -- slot 0x8 of its vtable, which
 * createFlipBookElem calls as destroy(1) when the element fails its validity check.
 * It installs the destructor's vtable, releases the "FlipBook" keyframe
 * collection the element plays, and frees the element itself when the delete
 * flag says the caller allocated it. */
/* Deleting destructor of a FlipBookElem: installs the vtable, releases its "FlipBook" keyframe collection, and frees the element when deleteFlag > 0. */ void *destroyFlipBookElem(FlipBookElem *elem, s32 deleteFlag) {
    s32 bookHandle;

    if (elem != 0) {
        bookHandle = elem->book;
        elem->vtable = &FlipBookElem_vtable;
        if (bookHandle != 0) FlipBook_release(bookHandle);
        elem->book = 0;
        if (deleteFlag > 0) Mem_freeObject(elem);
    }
    return elem;
}

/* FlipBookElem::isValid -- nonzero when this element holds a FlipBook collection. */
/* Returns whether this FlipBookElem holds a non-NULL FlipBook collection. */ s32 isFlipBookElem(void *elem) {
    s32 book = *(s32 *)((u8 *)elem + 4);
    s32 neg = -book;
    return (neg | book) >> 31 & 1;
}

extern s32 evalFlipBookAtTime(s32);
extern s32 getFlipBookDuration(s32);
extern float lbl_80564578;
__declspec(section ".sdata") extern char kSeqNodeNameKey[];
__declspec(section ".sdata") extern char *gFlipBookFactoryPair[];
extern char kMsgUnrecognizedEfxType[];
extern int stricmp(const char *, const char *);
extern int Abend_Panic(char *, ...);
/* FlipBookElem::play (vtable slot 0x14) -- tail-calls the FlipBook keyframe
 * player evalFlipBookAtTime with this element's collection pointer (offset +4),
 * leaving the caller's remaining argument registers untouched for the player. */
/* FlipBookElem::play (vtable slot 0x14): eval the element's FlipBook collection at the caller's position/time. */ s32 playFlipBookElem(FlipBookElem *elem) {
    return evalFlipBookAtTime(elem->book);
}

/* FlipBookElem::duration (vtable slot 0x10) -- returns the total playback
 * duration of this element's FlipBook collection, computed by getFlipBookDuration. */
/* FlipBookElem::duration (vtable slot 0x10) -- total playback duration of this element's FlipBook collection via getFlipBookDuration. */ s32 getFlipBookElemDuration(FlipBookElem *self) {
    return getFlipBookDuration(self->book);
}

