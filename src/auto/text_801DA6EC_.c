// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#pragma use_lmw_stmw off
#include <revolution/MTX/mtxtypes.h>

extern float f32Zero2;
void seekPathCursor(int, float);
#pragma cplusplus on
/* Virtual interface of a pathman client object. */
struct PathManClient {
    virtual float f0();
    virtual float get();
};
/* Data layout of a pathman client: a list of path entries plus the client's name. */
struct PathManClientData {
    void *vtable;
    void **items;
    int count;
    char padC[4];
    char name[16];
};
#pragma cplusplus reset
extern void *fn_80128668(void *);
extern void freeNewArrayBlock(void *);
extern int sPathManClientVTable[];
extern float getPathEndTime(int);
extern void *operatorNew(int, void *);
extern void registerManager(void *);
extern int sNw4rEffectVTable[];
extern int sPathManVTable[];
extern void *sPathmanHeapTag;
extern void *gPathManInstance;

#pragma push
#pragma scheduling invalid_target
/* Allocates and initializes the global PathMan instance (0x580C bytes, "pathman" tag),
 * sets up nw4r effect/PathMan vtables, registers it, and clears its entry count. */
/* Allocate the global PathMan singleton (0x580C bytes, heap tag "pathman"), install its effect and PathMan vtables, register it as a manager and clear its path count. */ void pathmanCreate(void) {
    void *pathMan;
    void **vtable;
    pathMan = operatorNew(0x580C, &sPathmanHeapTag);
    if (pathMan != 0) {
        *(void **)pathMan = sNw4rEffectVTable;
        registerManager(pathMan);
        vtable = (void **)sPathManVTable;
        *(void **)pathMan = vtable;
        vtable = (void **)((char *)vtable + 0x1C);
        *(void **)((char *)pathMan + 4) = vtable;
        gPathManInstance = pathMan;
        *(int *)((char *)pathMan + 0x5808) = 0;
    }
}
#pragma pop
extern void *initPathCursor(void);
extern int loadPathTableResource(int);
extern void initTableCatalog(int, int);
extern char *catalogEntryName(int, int);
extern float sampleBaseGroundHeight(int, int, int);
extern int attachObjectToNamedEmitters(unsigned char *, int);
extern char sPathNodeHeapTag;
extern char sLoopMarker;
extern float sPlaybackSpeedOne;
#pragma push
#pragma scheduling invalid_target
/* Create a path-group entry in the global PathMan instance: take the next 0x2C slot (count at +0x5808),
 * copy the group name into it, store the object at +0x20, allocate and init a "node"-tagged path cursor at +0x28,
 * load the group's path-table resource into +0x24 and catalog it, set the loop flag (+0x18/+0x19) when any catalog
 * entry name contains "loop" (loop groups also get +0x1C = 1.0), and attach the object to every emitter sharing the name. */
void pathmanCreateGroup(int self, unsigned char *pathName, int tableResource) {
    register unsigned char *name = pathName;
    register int object = self;
    register int tableRes = tableResource;
    register char *group;
    register unsigned char *srcName;
    unsigned char ch;
    int copyCount;
    register unsigned char *dstName;
    char *pathMan;
    unsigned int zeroBits[3];
    int i;
    int slot;
    char *entryName;
    unsigned char isLoop;
    float groundHeight;
    void *cursor;

    pathMan = (char *)gPathManInstance;
    i = *(int *)(pathMan + 0x5808);
    slot = (int)pathMan + i * 0x2C;
    *(int *)(pathMan + 0x5808) = i + 1;
    group = (char *)(slot + 8);

    copyCount = 0x10;
    srcName = name;
    dstName = (unsigned char *)group;
    goto copy_body;
copy_check:
    copyCount--;
    if (copyCount > 0) goto copy_body;
    dstName[-1] = 0;
    goto copied;
copy_body:
    ch = *srcName++;
    *dstName++ = ch;
    if ((signed char)ch != 0) goto copy_check;
copied:

    *(int *)(group + 0x20) = object;
    cursor = operatorNew(0x10, &sPathNodeHeapTag);
    if (cursor != 0)
        cursor = initPathCursor();
    *(int *)(group + 0x28) = (int)cursor;
    *(int *)(group + 0x24) = loadPathTableResource(tableRes);
    initTableCatalog(*(int *)(group + 0x28), *(int *)(group + 0x24));

    group[0x19] = 0;
    i = 0;
    for (;;) {
        entryName = catalogEntryName(*(int *)(group + 0x28), i++);
        if (entryName == 0)
            break;
        if (strstr(entryName, &sLoopMarker) != 0) {
            group[0x19] = 1;
            break;
        }
    }
    group[0x18] = group[0x19];
    isLoop = group[0x19];
    if (isLoop != 0) {
        *(float *)(group + 0x1C) = 1.0f;
    }
    group[0x10] = 0;
    if ((unsigned char)group[0x10] != 0) {
        zeroBits[0] = 0;
        zeroBits[2] = 0;
        zeroBits[1] = 0;
        groundHeight = ((float (*)(void))sampleBaseGroundHeight)();
        *(float *)(group + 0x14) = (*(float *)&zeroBits[1]) - groundHeight;
    } else {
        *(float *)(group + 0x14) = 0.0f;
    }
    attachObjectToNamedEmitters(name, object);
}
#pragma pop
extern int catalogContainsName(char **, const char *);
extern void *operatorNewArray(int, void *);
extern int strcmp(const char *, const char *);
__declspec(section ".sdata") extern char sPathWildcard[];
extern char sPathmanDebugStrings[];
extern char sPathClientTag[];
/** Find pathman entries by group name and item name: pathName selects a path group
 * (the sPathWildcard "*" matches every group) and itemName must be present in the group's
 * catalog. Allocates and returns a new PathManClientData group (0x20 bytes, vtable
 * sPathManClientVTable, name = itemName, items[] = matching entries), or NULL when nothing
 * matches or the allocation fails. */
void *pathmanFindPaths(const char *pathName, const char *itemName) {
#pragma push
#pragma scheduling 603
    char *matches[512];
    int idx;
    int matchAll;
    char *groupEntry;
    void *pathMan;
    int matchCount;
    char *result;

    pathMan = gPathManInstance;
    matchCount = 0;
    matchAll = strcmp(pathName, sPathWildcard) == 0;
    groupEntry = (char *)pathMan + 8;  /* first path-group entry; +0x5808 holds the entry count */
    for (idx = 0; idx < *(int *)((char *)pathMan + 0x5808); idx++) {
        if (matchAll == 0) {
            if (strcmp(groupEntry, pathName) != 0) goto next;  /* entry's group name must equal pathName */
        }
        if (catalogContainsName((char **)*(void **)((char *)groupEntry + 0x28), itemName) != 0) {
            matches[matchCount++] = groupEntry;  /* +0x28: the group's catalog table */
        }
    next:
        groupEntry += 0x2C;  /* next 0x28-byte entry + 4-byte link word */
    }
    result = 0;
    if (matchCount > 0) {
        unsigned char ch;
        int nameLen;
        unsigned char *dstName;
        unsigned char *itemNameCopy;
        result = operatorNew(0x20, sPathmanDebugStrings);
        if (result != 0) {
            *(void **)result = sPathManClientVTable;
            dstName = (unsigned char *)result + 0x10;
            itemNameCopy = (unsigned char *)itemName;
            nameLen = 0x10;
            *(int *)((char *)result + 0xC) = matchCount;
            goto copy_body;
        copy_check:
            nameLen--;
            if (nameLen > 0) goto copy_body;
            dstName[-1] = 0;
            goto copied;
        copy_body:
            ch = *itemNameCopy++;
            *dstName++ = ch;
            if ((signed char)ch != 0) goto copy_check;
        copied:
            *(int *)((char *)result + 8) = 0;
            *(void **)((char *)result + 4) = (void *)operatorNewArray(*(int *)((char *)result + 0xC) * 4, sPathClientTag);
        }
        {
            /* Scoped counter: a fresh block-scope variable gets its own register
               from MWCC's allocator, matching the original's loop register. */
            struct { int k; } counter;
            for (counter.k = 0; counter.k < matchCount; counter.k++) {
                (*(void ***)((char *)result + 4))[(*(int *)((char *)result + 8))++] = matches[counter.k];
            }
        }
    }
    return result;
}

#pragma scheduling on
#pragma push
#pragma use_lmw_stmw off
#pragma pop
/* CollisionSpace::~CollisionSpace (scalars deleting): restore vtable, free owned buffer, and optionally delete. */
void *__dt__14CollisionSpaceFv_801DAB70(void *this_, int flag) {
    if (this_ != 0) {
        *(void **)this_ = sPathManClientVTable;
        freeNewArrayBlock(*(void **)((char *)this_ + 4));
        if (flag > 0)
            fn_80128668(this_);
    }
    return this_;
}

#pragma push
#pragma processor 750
/* Return the longest path end time among this path group's entries, i.e. the
 * time at which the whole group's paths have finished (0.0 for an empty group). */
float pathmanGetMaxPathEndTime(struct PathManClientData *group) {
    float maxEndTime = 0.0f;
    int i;

    for (i = 0; i < group->count; i++) {
        float endTime = getPathEndTime(*(int *)((char *)group->items[i] + 0x28));
        maxEndTime = (maxEndTime > endTime) ? maxEndTime : endTime;
    }
    return maxEndTime;
}
#pragma pop
/* Return the latest path-follower cursor time (cursor +0xC) among this path group's
 * entries, i.e. how far along the group's paths have run (0.0 for an empty group). */
float pathmanGetMaxCursorTime(struct PathManClientData *group) {
    int itemCount = group->count;
    int itemIndex;
    float maxCursorTime = f32Zero2;

    for (itemIndex = 0; itemIndex < itemCount; itemIndex++) {
        void **items = group->items;
        void *cursor = *(void **)((char *)items[itemIndex] + 0x28);
        float cursorTime = *(float *)((char *)cursor + 0xC);

        maxCursorTime = (maxCursorTime > cursorTime) ? maxCursorTime : cursorTime;
    }

    return maxCursorTime;
}
#pragma scheduling on
extern void catalogSelectEntry(int, void *);
extern void seekPathCursor(int, float);
extern void Abend_Log(char *, int, void *);
extern char sPathmanAlreadyActiveMsg[];
#pragma scheduling invalid_target
#pragma push
#pragma processor 750
/* Activate all path entries for a client at the given time, warning if already active. */
void pathmanActivateClient(void *client, float pathTime) {
    float seekTime;
    int entryOffset;
    int index;
    void *entry;
    struct PathManClientData *data;

    seekTime = f32Zero2;
    seekTime = (pathTime >= seekTime) ? seekTime : ((struct PathManClient *)client)->get();
    data = (struct PathManClientData *)client;

    index = 0;
    entryOffset = 0;
    while (index < data->count) {
        entry = *(void **)((char *)data->items + entryOffset);
        if (*((unsigned char *)entry + 0x18) != 0)
            ((void (*)(char *, ...))Abend_Log)((char *)sPathmanAlreadyActiveMsg, index, data->name);
        *((unsigned char *)entry + 0x18) = 1;
        *((float *)((char *)entry + 0x1C)) = pathTime;
        catalogSelectEntry(*(int *)((char *)entry + 0x28), data->name);
        seekPathCursor(*(int *)((char *)entry + 0x28), seekTime);
        entryOffset += 4;
        index += 1;
    }
}
#pragma scheduling on
/* Return 1 only if none of the client's path entries have the active flag (+0x18) set. */
int pathmanAllEntriesInactive(struct PathManClientData *client) {
    int itemCount = client->count;
    int itemIndex;
    for (itemIndex = 0; itemIndex < itemCount; itemIndex++) {
        void **items = client->items;
        if (*((unsigned char *)items[itemIndex] + 0x18) != 0) {
            return 0;
        }
    }
    return 1;
}
#pragma scheduling on
/* Reset each entry's path-follower cursor in the collection to time 0. */
/* For every entry in the pathman collection, seek its follower cursor (entry+0x28) back to time 0. */ void pathmanResetCursors(void *collection) {
    register int *list = (int *)collection;
    register int entryOffset = 0;
    register int index = 0;
    goto check;
loop:
    seekPathCursor(*(int *)(*(int *)((unsigned char *)list[1] + entryOffset) + 0x28), f32Zero2);
    entryOffset += 4;
    index++;
check:
    if (index < list[2]) goto loop;
}
#pragma scheduling reset
extern void freeObjectIfDeleting(void *, int);
extern void releaseResourceThunk(void *);
extern void unregisterManager(void *);
#pragma scheduling off
/* PathMan destructor: releases every path slot's follower and resource, unregisters from the boot manager list, and optionally frees the instance. */
void *pathmanDestroy(void *instance, int freeFlag) {
    #pragma scheduling invalid_target
    unsigned char *slot;
    int index;
    if (instance != 0) {
        void *vtableBase = sPathManVTable;
        *(void **)instance = vtableBase;
        *(void **)((char *)instance + 4) = (char *)vtableBase + 0x1C;
        gPathManInstance = (void *)0;
        slot = (unsigned char *)instance + 8;
        for (index = 0; index < *(int *)((char *)instance + 0x5808); index++) {
            freeObjectIfDeleting(*(void **)(slot + 0x28), 1);
            releaseResourceThunk(*(void **)(slot + 0x24));
            slot += 0x2C;
        }
        if (instance != 0) {
            *(void **)instance = sNw4rEffectVTable;
            unregisterManager(instance);
        }
        if (freeFlag > 0)
            fn_80128668(instance);
    }
    return instance;
}
#pragma scheduling on
/* Empty placeholder in the pathman module; no callers found. */ void noopPathmanStub(void) {
    /* Empty stub (returns immediately). */
}

/* Unreferenced empty stub in the pathman unit; returns immediately. */ void noopPathmanStub2(void) {
    /* No-op placeholder (returns immediately). */
}

/* Copies each entry's pending flag to its active flag and resets its timer. */
/* For every path entry, copy its pending flag (+0x19) to the active flag (+0x18) and seek its cursor back to time 0. */ void pathmanSyncPendingFlags(void *container) {
    unsigned char *entry = (unsigned char *)container + 8;
    int index;
    for (index = 0; index < *(int *)((char *)container + 0x5808); index++) {
        unsigned char flag = *(volatile unsigned char *)(entry + 0x19);
        float value = *(volatile float *)&f32Zero2;
        *(volatile unsigned char *)(entry + 0x18) = flag;
        seekPathCursor(*(int *)(entry + 0x28), value);
        entry += 0x2C;
    }
}

extern float sPathTimeStep, sPathBoundsScale;
extern unsigned char sPathmanUninitWarned;
extern char sSscanfFormatOneString;
extern char sPathmanUninitMessage[];
extern void advancePathCursor(int, float);
extern int samplePathNodeTransform(int, void *, float *, float *);
extern void setNodeTransformAndVectors(int, void *, float *, float *);
extern float queryGroundHeight(float, float);
extern int hasReachedPathEnd(int);
extern int isAtPathStart(int);
#pragma push
#pragma scheduling invalid_target
/* Advance each active pathman slot: step its timer, sample and scale its bounds, write them back, and retire finished slots. */ void updatePathmanSlots(void *space) {
    // Advance each active pathman slot: step its timer, sample/scale its bounds, write back, retire finished slots.
    register void *base;
    register unsigned char *slot;
    register int i;
    register f32 step;
    register f32 limit;
    register f32 extent;
    Mtx transform;
    Vec first;
    Vec second;

    extent = sPathBoundsScale;
    base = space;
    step = sPathTimeStep;
    slot = (unsigned char *)base + 8;
    limit = f32Zero2;
    i = 0;
    for (; i < *(int *)((char *)base + 0x5808); slot += 0x2C, i++) {
        if (slot[0x18] == 0 && slot[0x10] == 0)
            continue;
        if (slot[0x18] != 0)
            advancePathCursor(*(int *)(slot + 0x28), step * *(float *)(slot + 0x1C));
        if (samplePathNodeTransform(*(int *)(slot + 0x28), transform, &first.x, &second.x) != 0) {
            first.x *= extent;
            first.y *= extent;
            first.z *= extent;
            second.x *= extent;
            second.y *= extent;
            second.z *= extent;
            if (slot[0x10] != 0)
                transform[2][2] = *(float *)(slot + 0x14) + queryGroundHeight(transform[2][1], transform[2][3]);
            setNodeTransformAndVectors(*(int *)(slot + 0x20), transform, &first.x, &second.x);
        } else if (sPathmanUninitWarned == 0) {
            sPathmanUninitWarned = 1;
            ((void (*)(char *, ...))Abend_Log)(&sSscanfFormatOneString, sPathmanUninitMessage);
        }
        if (*(float *)(slot + 0x1C) >= limit) {
            if (hasReachedPathEnd(*(int *)(slot + 0x28)) != 0) {
                if (slot[0x19] != 0)
                    seekPathCursor(*(int *)(slot + 0x28), f32Zero2);
                else
                    slot[0x18] = 0;
            }
        } else if (isAtPathStart(*(int *)(slot + 0x28)) != 0 && slot[0x19] == 0) {
            slot[0x18] = 0;
        }
    }
}

extern int sscanf(const char *, const char *, ...);
extern void DBPrintf_8013B490(const char *, ...);
extern char sSscanfFormatTwoStrings;
#pragma opt_lifetimes off
int runPathConsoleCommand(void *arg0, const char *arg1) {
    char key[64];
    char text[64];
    char *messageBase;

    messageBase = sPathmanDebugStrings;
    if (sscanf(arg1, &sSscanfFormatTwoStrings, key, text) == 2) {
        int i;
        int found;
        int matchAll;
        int one;
        float value;
        char *entry;
        matchAll = strcmp(key, sPathWildcard) == 0;
        value = sPlaybackSpeedOne;
        entry = (char *)arg0 + 8;
        found = 0;
        i = 0;
        one = 1;
        while (i < *(int *)((char *)arg0 + 0x5808)) {
            if ((matchAll != 0 || strcmp(entry, key) == 0) &&
                ((int (*)(int, void *))catalogSelectEntry)(*(int *)(entry + 0x28), text) != 0) {
                seekPathCursor(*(int *)(entry + 0x28), f32Zero2);
                *(unsigned char *)(entry + 0x18) = (unsigned char)one;
                found = 1;
                *(float *)(entry + 0x1C) = value;
            }
            entry += 0x2C;
            i++;
        }
        if (found != 0)
            DBPrintf_8013B490(messageBase + 0x110, key, text);
        else
            DBPrintf_8013B490(messageBase + 0x12C, key, text);
    } else if (sscanf(arg1, &sSscanfFormatOneString, text) == 1) {
        int matchAll;
        const char *empty;
        int i;
        int found;
        int one;
        float value;
        char *entry;
        matchAll = strcmp((empty = sPathWildcard), sPathWildcard) == 0;
        value = sPlaybackSpeedOne;
        entry = (char *)arg0 + 8;
        found = 0;
        i = 0;
        one = 1;
        while (i < *(int *)((char *)arg0 + 0x5808)) {
            if ((matchAll != 0 || strcmp(entry, empty) == 0) &&
                ((int (*)(int, void *))catalogSelectEntry)(*(int *)(entry + 0x28), text) != 0) {
                seekPathCursor(*(int *)(entry + 0x28), f32Zero2);
                *(unsigned char *)(entry + 0x18) = (unsigned char)one;
                found = 1;
                *(float *)(entry + 0x1C) = value;
            }
            entry += 0x2C;
            i++;
        }
        if (found != 0)
            DBPrintf_8013B490(messageBase + 0x148, text);
        else
            DBPrintf_8013B490(messageBase + 0x160, text);
    }
    return 1;
}
