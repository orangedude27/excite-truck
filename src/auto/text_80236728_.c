// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern char sValFileNameBuffer[];

__declspec(section ".sdata") extern char lbl_8055BA18[], lbl_8055BA1C[], lbl_8055BA24[], lbl_8055BA2C[];
__declspec(section ".sdata") extern char lbl_8055BA38[], lbl_8055BA40[], lbl_8055BA48[], lbl_8055BA50[];
__declspec(section ".sdata") extern char lbl_8055BA58[], lbl_8055BA60[], lbl_8055BA68[], lbl_8055BA70[];
__declspec(section ".sdata") extern char lbl_8055BA78[], lbl_8055BA80[], lbl_8055BA88[], lbl_8055BA90[];
__declspec(section ".sdata") extern char lbl_8055BA98[], lbl_8055BAA0[], lbl_8055BAA4[], lbl_8055BAAC[];
__declspec(section ".sdata") extern char lbl_8055F0C6;
__declspec(section ".sdata") extern int lbl_8055F0B0, lbl_8055F0B4, lbl_8055F0B8;

typedef struct {
    float time;
    float f4;
    float f8;
    float fc;
    float f10;
} TrailKey;

// One "special" record of an "anim" group in a ui_anim file (parsed by loadUiAnimLayoutFile).
// "Trail" is this decomp's shorthand for those records; the file's allocation label
// string is "ui_anim" and the node names are "anim" / "special".
typedef struct {
    char name[0x20];        // trail ("special") name, matched case-insensitively (stricmp)
    int field20;            // group value taken from the parsed group; entries sharing it are mutually exclusive
    TrailKey *keys;
    int keyCount;
    unsigned char flag2C;
    unsigned char active;   // selected: set by selectTrail, cleared by selectTrail's siblings/deselectTrail
    float field30;          // time the trail was selected (getActiveTimeSeconds)
} TrailEntry;

typedef struct {
    unsigned char pad[4];
    TrailEntry *entries;
    int count;
} TrailMgr;

typedef struct {
    void *object;
    TrailKey *keys;
    int keyCount;
} AnimEntry;

typedef struct {
    void *vtable;
    AnimEntry *entries;
    int count;
    float duration;
} AnimMgr;
extern int stricmp(const char *, const char *);
extern char lbl_8034094C[];
extern void *operatorNew(int, char *);
extern float s_zeroTime;
extern void freeArrayWithCallback(void *, void (*)(void));
extern void fn_80128668(void *);
extern void *destroyTrailEntry(void *, int);
extern void *destroyUiAnimeEntry(void *, int);
extern char sTrailMgrVtable[];
extern char lbl_80340970[];

extern int lbl_8055F0B0;
extern int lbl_8055F0B4;
extern int lbl_8055F0B8;
extern char *uiAnimeQueueHead;
extern char *uiAnimeQueueTail;
extern char uiAnimeStarted;
extern char uiAnimeForceActive;
extern char lbl_8055F0C6;
extern char lbl_8055F0C7;
typedef struct QueueNode_80236848 {
    unsigned char pad[0x24];
    struct QueueNode_80236848 *next;
} QueueNode_80236848;
extern void Abend_Panic(const char *);
extern char uiAnimeStartedTwiceMsg[];
#pragma scheduling invalid_target
/* Initialize the uiAnime system, panicking if it was already started. */
void initUiAnime(void) {
    if ((unsigned char)uiAnimeStarted != 0) {
        ((void (*)(const char *, ...))Abend_Panic)(uiAnimeStartedTwiceMsg);
    }
    uiAnimeQueueHead = 0;
    uiAnimeQueueTail = 0;
    uiAnimeStarted = 1;
}
/* Stop the uiAnime system by clearing uiAnimeStarted so it can be restarted. */ void stopUiAnime(void) {
#define sUiAnimeStarted uiAnimeStarted
    /* Mark the uiAnime system as stopped so it can be started again. */
    sUiAnimeStarted = 0;
#undef sUiAnimeStarted
}

extern char *constructUiAnimeNode(void);
#pragma scheduling priority
/* Append a fresh AnimeSetStack node to the uiAnime queue: link it at the tail, snapshot the pending animation managers and force-active/mode flags into it, then reset those pending globals for the next node. */ void appendUiAnimeNode(void) {
#define sUiAnimeHead        uiAnimeQueueHead
#define sUiAnimeTail        uiAnimeQueueTail
#define sUiAnimeManager0    lbl_8055F0B0
#define sUiAnimeManager1    lbl_8055F0B4
#define sUiAnimeManager2    lbl_8055F0B8
#define sUiAnimeForceActive uiAnimeForceActive
#define sUiAnimeMode        lbl_8055F0C6
#define sUiAnimeClearVal0   lbl_8055F0C7
    char *newNode;
    signed char isActive;

    /* Append a fresh AnimeSetStack node to the uiAnime queue: link it at the
     * tail, snapshot the pending animation managers and flags into it, then
     * reset those pending globals for the next node. */
    if (sUiAnimeHead == 0) {
        newNode = constructUiAnimeNode();
        sUiAnimeHead = newNode;
        sUiAnimeTail = newNode;
    } else {
        newNode = constructUiAnimeNode();
        *(char **)(sUiAnimeTail + 0x24) = newNode;
        sUiAnimeTail = *(char **)(sUiAnimeTail + 0x24);
    }
    isActive = 0;
    sUiAnimeTail[0x1F] = sUiAnimeClearVal0;
    sUiAnimeTail[0x20] = 0;
    if ((unsigned char)sUiAnimeForceActive != 0 || (unsigned char)sUiAnimeMode == 0)
        isActive = 1;
    sUiAnimeTail[0x21] = isActive;
    *(int *)(sUiAnimeTail + 0x28) = sUiAnimeManager0;
    *(int *)(sUiAnimeTail + 0x2C) = sUiAnimeManager1;
    *(int *)(sUiAnimeTail + 0x30) = sUiAnimeManager2;
    sUiAnimeForceActive = 0;
    sUiAnimeMode = 0;
    sUiAnimeClearVal0 = 0;
    sUiAnimeManager0 = 0;
    sUiAnimeManager1 = 0;
    sUiAnimeManager2 = 0;
#undef sUiAnimeClearVal0
#undef sUiAnimeMode
#undef sUiAnimeForceActive
#undef sUiAnimeManager2
#undef sUiAnimeManager1
#undef sUiAnimeManager0
#undef sUiAnimeTail
#undef sUiAnimeHead
}
extern void destroyUiAnimeNode(void *);
/* Remove and destroy the tail node of the uiAnime queue (or the only node), updating head/tail links. */ void removeUiAnimeTailNode(void) {
    QueueNode_80236848 *end = (QueueNode_80236848 *)uiAnimeQueueTail;
    QueueNode_80236848 *node = (QueueNode_80236848 *)uiAnimeQueueHead;

    /* Remove and destroy the queue's tail node (or the only node), updating head/tail links. */
    if (node == end) {
        destroyUiAnimeNode(end);
        uiAnimeQueueHead = 0;
        uiAnimeQueueTail = 0;
        return;
    }
    while (node->next != end) {
        node = node->next;
    }
    destroyUiAnimeNode(end);
    uiAnimeQueueTail = (char *)node;
    node->next = 0;
}

/* Set the indexed flag byte on the uiAnimeQueueTail node if it is clear. */ void markUiAnimeFlag(int flagIndex) {
    /* Set the indexed flag byte on the current uiAnime tail node if it is clear. */
#define sUiAnimeTail uiAnimeQueueTail
    if (((unsigned char *)sUiAnimeTail)[flagIndex] == 0) {
        sUiAnimeTail[flagIndex] = 1;
    }
#undef sUiAnimeTail
}

/* Set the +0x21 direction flag on the current uiAnime tail node. */ void setUiAnimeDirectionFlag(void) {
    /* Set the +0x21 direction flag on the current uiAnime tail node. */
#define sUiAnimeTail uiAnimeQueueTail
    sUiAnimeTail[0x21] = 1;
#undef sUiAnimeTail
}

extern char uiAnimeForceActive;
/* Request that the next anime node queued by appendUiAnimeNode be marked active
 * (+0x21) even when a mode is selected; appendUiAnimeNode consumes and clears it. */
void setUiAnimeForceActiveFlag(void) {
    uiAnimeForceActive = 1;
}

/* Return whether the current uiAnime node's +0x21 direction flag is clear. */
int isUiAnimeDirectionClear(void) {
    return (unsigned char)uiAnimeQueueTail[0x21] == 0;
}

extern int getLastLayoutName(void);
extern void loadUiAnimLayoutFile(void*, int);
extern void setUiAnimeValFileName();
extern char *uiAnimeQueueTail;
void clearUiAnimeDirectionFlag(void) {
    /* Clear the +0x21 direction flag on the current uiAnime tail node. */
    uiAnimeQueueTail[0x21] = 0;
}

/* Point the UI anime value-file loader at a .val file (credits page passes "a_credits.val"). */ void setCreditsValFileName(char *valFileName) {
    /* Forward a .val file name to ValFileAnimList_SetFileName (setUiAnimeValFileName). */
    setUiAnimeValFileName(valFileName);
}

/* uiAnime script callback registered with two extra args: forwards (channel, valuesOut, valueIn) to the animation get/set handler. */ void uiAnimeScriptGetSetValue(int channel, float *valuesOut, float valueIn) {
    extern void uiAnime_scriptGetSetValue(int, float *, float);
    /* uiAnime script callback: forward all three args to the animation-value get/set handler. */
    uiAnime_scriptGetSetValue(channel, valuesOut, valueIn);
}

/* Alarm callback: reload the animation/trail layout from the name recorded as the last layout (a "__OOPS_NO_LAST_LAYOUT__" sentinel if none). */ void alarmReloadLastLayout(void *alarm) {
    loadUiAnimLayoutFile(alarm, getLastLayoutName());
}

extern void noopTrailHook(void);
extern void selectTrail(char *, void *);
extern int getTrailStatus();
/* No-op UI-anime hook at UI-flow teardown (runDescriptorUiFlow calls it before
   destroyWidgetWindow): forwards to the empty uiAnimeNoopImpl; does nothing here. */
void uiAnimeNoopHook(void) { uiAnimeNoopImpl(); }

/* Thunk for the trail/anim "activate by name" hook: forwards the name to
 * selectTrail, which selects the named entry and clears the others in its group. */
/* Thunk forwarding a trail name to selectTrail, which activates it and clears its group mates. */ void activateTrailByName(char *trailName, void *unused) { selectTrail(trailName, unused); }

extern void deselectTrail(char *, int);
/* Thunk for the trail/anim "deactivate by name" hook: forwards the name to
 * deselectTrail, which clears the active flag of every trail entry with that name. */
/* Trail/anim "deactivate by name" hook: forwards the name to deselectTrail, which clears the active flag of every trail entry with that name. */ void deactivateTrailByName(char *name, int unused) { deselectTrail(name, unused); }

/* Thunk for the trail/anim "status by name" hook: forwards the name to
 * getTrailStatus and passes through its 0/1/2 active status. */
/* Thunk: forwards a trail name to getTrailStatus and passes through its 0/1/2 status. */ int getTrailStatusByName(char *trailName) { return getTrailStatus(trailName); }

#pragma scheduling invalid_target
/* Picks the .val file the UI anime value-file loader (loadUiAnimLayoutFile) opens: copies
 * the name into the 100-byte global buffer sValFileNameBuffer, truncating it to fit
 * (always NUL-terminated).  A null name is ignored; the buffer keeps whatever
 * name was set last.  loadUiAnimLayoutFile only builds its default "a_<name>.val"
 * name (via buildDefaultValFileName) when this buffer is still empty, and clears it again when it is done,
 * so a caller such as the credits screen (setCreditsValFileName("a_credits.val")) can
 * point the loader at another file. */
/* Copy a .val file name into the global buffer the UI anime loader opens, truncated to 100 bytes and always NUL-terminated; a null name is ignored. */ void setUiAnimeValFileName(char *fileName) {
#define VAL_FILE_NAME_SIZE 0x64 /* size of the name buffer sValFileNameBuffer */
    int remaining;
    char *buffer;
    if (fileName == 0)
        return;
    buffer = sValFileNameBuffer;
    remaining = VAL_FILE_NAME_SIZE;
    while ((*buffer++ = *fileName++) != '\0') {
        if (--remaining > 0)
            continue;
        buffer[-1] = '\0';
        return;
    }
#undef VAL_FILE_NAME_SIZE
}
#pragma scheduling on
void buildDefaultValFileName(char *dst, int size, const char *name) {
    extern char sDefaultValNameFmt[8], sValFileSuffix[8];
    extern int boundedSprintf(void *, int, const char *, ...);
    extern char *gameStrrchr(char *, int);
    char *dot;
    const char *suffix;

    /* Build the default value-file name "a_<name>.val" into dst: format the "a_%s"
       prefix, strip any extension from the result, then append ".val" (truncating to fit). */
    boundedSprintf(dst, size, sDefaultValNameFmt, name);
    dot = gameStrrchr(dst, '.');
    if (dot) *dot = 0;
    suffix = sValFileSuffix;
    while ((signed char)*dst) { --size; ++dst; }
    if (size > 0) {
        while ((signed char)(*dst++ = *suffix++) != 0) {
            if (--size <= 0) { dst[-1] = 0; break; }
        }
    }
}

#pragma push
#pragma scheduling invalid_target
extern void *memset(void *, int, unsigned long);
extern char *strcpy(char *, const char *);
      #pragma scheduling invalid_target
void loadUiAnimLayoutFile(void *arg0, int arg1) {
    extern char sValFileNameBuffer[];
    extern char lbl_8055BA18[], lbl_8055BA1C[], lbl_8055BA24[], lbl_8055BA2C[];
    extern char lbl_8055BA38[], lbl_8055BA70[], lbl_8055BA78[], lbl_8055BA80[], lbl_8055BAAC[];
    extern char lbl_8055BAA4[], lbl_8055BAA0[], lbl_8055BA98[], lbl_8055BA90[], lbl_8055BA88[];
    extern char lbl_8055BA68[], lbl_8055BA60[], lbl_8055BA50[], lbl_8055BA48[], lbl_8055BA40[], lbl_8055BA58[];
    extern char lbl_80340930[], lbl_80340940[], sTrailMgrVtable[], lbl_80340970[], lbl_803409DC[], lbl_803409E8[], lbl_80340A44[], lbl_80340A50[], lbl_80340A74[], lbl_80340AA4[], lbl_80340A18[], lbl_803409F4[], lbl_803409A8[], lbl_80340984[];
    extern char lbl_8055F0C6;
    extern float s_zeroTime, s_one;
    extern void *getQuietValueFile(char *);
    extern int strcollThunk(const char *, const char *, int);
    extern void *operatorNew(int, char *);
    extern void *operatorNewArray(int, char *);
    extern void *constructNewArray(void *, void (*)(void *), void *, int, int);
    extern void initUiAnimeEntry(void *);
    extern void noopTrailKeyInit(void);
    extern void constructTrailEntry(void *);
    extern void *destroyTrailEntry(void *, int);
    extern void releaseValueFile(void *);
    extern void Abend_Log(const char *, ...);
    register int mode;
    register void *parser;
    register void *list;
    register int index;
    register char *filename = (char *)arg1;
    register float defaultZero, defaultOne;
    char *elementName;
    char *elementText;
    AnimMgr *manager;
    void *node;
    AnimEntry *entry;
    void *detailList;
    void *child;
    void *keyOut;
    void *previous;
    char *(*get_name)(void *);
    int count;
    int childIndex;
    int keyCount;
    float defaults1[13];
    float defaults2[5];
    float value;
    unsigned long long pairBits1, pairBits2, pairBits3;
    float pairDefaults1[2], pairDefaults2[2], pairDefaults3[2];
    TrailMgr *trailMgr;
    void *group;
    void *trail;
    TrailEntry *trailEntry;
    void *trailKey;
    char *trailText;
    int groupIndex;
    int trailIndex;
    int trailCount;
    int trailKeyCount;
    int stringIndex;
    int checkResult;
    float trailDefaults[5];

    if (sValFileNameBuffer[0] == 0)
        buildDefaultValFileName(sValFileNameBuffer, 0x64, (char *)arg0);
    parser = getQuietValueFile(sValFileNameBuffer);
    if (parser == 0)
        return;
    mode = 1;
    if (stricmp(filename, lbl_8055BA18) == 0) {
        mode = 0;
        goto mode_done;
    }
    if (mode != 0) {
        if (((int (*)(void *, const char *))(*(void * volatile **)parser)[4])(parser, lbl_8055BA1C) != 0) {
            list = ((void *(*)(void *, const char *))(*(void * volatile **)parser)[2])(parser, lbl_8055BA1C);
            index = 0;
            while (((int (*)(void *, int, char **, char **))(*(void * volatile **)list)[4])(list, index, &elementName, &elementText) != 0) {
                if (strcollThunk(elementName, lbl_8055BA24, 6) == 0) {
                    if ((stricmp(elementText, lbl_8055BA2C) == 0) ||
                        (stricmp(elementText, filename) == 0)) {
                        mode = 0;
                        goto mode_done;
                    }
                }
                index++;
            }
        }
    }
mode_done:
    if (mode != 0)
        lbl_8055F0C6 = 1;
    manager = operatorNew(0x10, lbl_80340930);
    if (manager != 0) {
        manager->vtable = lbl_80340970;
        manager->entries = 0;
        manager->count = 0;
        manager->duration = s_zeroTime;
        if (parser != 0) {
            index = 0;
            while ((node = ((void *(*)(void *, int))(*(void * volatile **)parser)[3])(parser, index)) != 0) {
                if (stricmp(((char *(*)(void *))(*(void * volatile **)node)[2])(node), lbl_8055BA80) == 0)
                    manager->count++;
                index++;
            }
        count = manager->count;
        if (count > 0) {
            manager->entries = (AnimEntry *)constructNewArray(
                operatorNewArray(count * 0xC + 0x10, lbl_8055BA78),
                initUiAnimeEntry, destroyUiAnimeEntry, 0xC, count);
            manager->count = 0;
            index = 0;
            while ((node = ((void *(*)(void *, int))(*(void * volatile **)parser)[3])(parser, index)) != 0) {
                if (stricmp(((char *(*)(void *))(*(void * volatile **)node)[2])(node), lbl_8055BA70) == 0) {
                    checkResult = (int)((void *(*)(void *, const char *))(*(void * volatile **)node)[0x5C / 4])(node, lbl_8055BA38);
                    if (((unsigned)((-checkResult) | checkResult) >> 31) != 0) {
                        detailList = ((void *(*)(void *, const char *))(*(void * volatile **)node)[0x5C / 4])(node, lbl_8055BA38);
                        entry = &manager->entries[manager->count];
                        entry->object = ((void *(*)(void *, const char *))(*(void * volatile **)node)[0x1C / 4])(node, lbl_80340A44);
                        entry->keyCount = 0;
                        if (detailList != 0) {
                            childIndex = 0;
                            while ((child = ((void *(*)(void *, int))(*(void * volatile **)detailList)[0x60 / 4])(detailList, childIndex)) != 0) {
                                if (stricmp(((char *(*)(void *))(*(void * volatile **)child)[2])(child), lbl_8055BAAC) == 0)
                                    (entry->keyCount)++;
                                childIndex++;
                            }
                            keyCount = entry->keyCount;
                            if (keyCount > 0) {
                                entry->keys = constructNewArray(
                                    operatorNewArray(keyCount * 0x14 + 0x10, lbl_80340AA4),
                                    (void (*)(void *))noopTrailKeyInit, 0, 0x14, keyCount);
                                entry->keyCount = 0;
                                defaultZero = 0.0f;
                                defaultOne = 1.0f;
                                defaults1[0] = defaultZero;
                                defaults1[2] = defaultOne;
                                defaults1[1] = defaultOne;
                                defaults1[3] = defaultZero;
                                defaults1[4] = defaultZero;
                                childIndex = 0;
                                while ((child = ((void *(*)(void *, int))(*(void * volatile **)detailList)[0x60 / 4])(detailList, childIndex)) != 0) {
                                    if (stricmp(((char *(*)(void *))(*(void * volatile **)child)[2])(child), lbl_8055BAA4) == 0) {
                                        count = entry->keyCount;
                                        if (count > 0)
                                            previous = (char *)entry->keys + (count - 1) * 0x14;
                                        else
                                            previous = defaults1;
                                        keyOut = (char *)entry->keys + count * 0x14;
                                        (entry->keyCount)++;
                                        value = ((float (*)(void *, const char *))(*(void * volatile **)child)[0x24 / 4])(child, lbl_8055BAA0);
                                        *(float *)keyOut = value;
                                        *(float *)((char *)keyOut + 8) = ((float (*)(void *, const char *, float))(*(void * volatile **)child)[0x28 / 4])(child, lbl_8055BA98, *(float *)((char *)previous + 8));
                                        *(float *)((char *)keyOut + 4) = ((float (*)(void *, const char *, float))(*(void * volatile **)child)[0x28 / 4])(child, lbl_8055BA90, *(float *)((char *)previous + 4));
                                        pairDefaults1[0] = *(float *)((char *)previous + 0xC);
                                        pairDefaults1[1] = *(float *)((char *)previous + 0x10);
                                        pairBits1 = ((unsigned long long (*)(void *, const char *, float *))(*(void * volatile **)child)[0x40 / 4])(child, lbl_8055BA88, pairDefaults1);
                                        *(float *)((char *)keyOut + 0xC) = *(float *)&pairBits1;
                                        *(float *)((char *)keyOut + 0x10) = *((float *)&pairBits1 + 1);
                                    }
                                    childIndex++;
                                }
                            } else {
                                Abend_Log(lbl_80340A74, entry->object);
                            }
                        } else {
                            Abend_Log(lbl_80340A50, entry->object);
                        }
                        count = entry->keyCount;
                        if (count > 0)
                            value = *(float *)((char *)entry->keys + count * 0x14 - 0x14);
                        else
                            value = s_zeroTime;
                        manager->duration = (value > manager->duration) ? value : manager->duration;
                        manager->count++;
                    }
                }
                index++;
            }
        } else {
            Abend_Log(lbl_803409F4, sValFileNameBuffer);
        }
        } else {
            Abend_Log(lbl_80340A18, sValFileNameBuffer);
        }
    }
    lbl_8055F0B0 = (int)manager;
    manager = operatorNew(0x10, lbl_80340930);
    if (manager != 0) {
        manager->vtable = lbl_80340970;
        manager->entries = 0;
        manager->count = 0;
        manager->duration = s_zeroTime;
        if (parser != 0) {
            index = 0;
        while ((node = ((void *(*)(void *, int))(*(void * volatile **)parser)[3])(parser, index)) != 0) {
            if (stricmp(((char *(*)(void *))(*(void * volatile **)node)[2])(node), lbl_8055BA80) == 0)
                manager->count++;
            index++;
        }
        count = manager->count;
        if (count > 0) {
            manager->entries = (AnimEntry *)constructNewArray(
                operatorNewArray(count * 0xC + 0x10, lbl_8055BA78),
                initUiAnimeEntry, destroyUiAnimeEntry, 0xC, count);
            manager->count = 0;
            index = 0;
            while ((node = ((void *(*)(void *, int))(*(void * volatile **)parser)[3])(parser, index)) != 0) {
                if (stricmp(((char *(*)(void *))(*(void * volatile **)node)[2])(node), lbl_8055BA70) == 0) {
                    checkResult = (int)((void *(*)(void *, const char *))(*(void * volatile **)node)[0x5C / 4])(node, lbl_80340940);
                    if (((unsigned)((-checkResult) | checkResult) >> 31) != 0) {
                        detailList = ((void *(*)(void *, const char *))(*(void * volatile **)node)[0x5C / 4])(node, lbl_80340940);
                        entry = &manager->entries[manager->count];
                        entry->object = ((void *(*)(void *, const char *))(*(void * volatile **)node)[0x1C / 4])(node, lbl_80340A44);
                        entry->keyCount = 0;
                        if (detailList != 0) {
                            childIndex = 0;
                            while ((child = ((void *(*)(void *, int))(*(void * volatile **)detailList)[0x60 / 4])(detailList, childIndex)) != 0) {
                                if (stricmp(((char *(*)(void *))(*(void * volatile **)child)[2])(child), lbl_8055BAAC) == 0)
                                    (entry->keyCount)++;
                                childIndex++;
                            }
                            keyCount = entry->keyCount;
                            if (keyCount > 0) {
                                entry->keys = constructNewArray(
                                    operatorNewArray(keyCount * 0x14 + 0x10, lbl_80340AA4),
                                    (void (*)(void *))noopTrailKeyInit, 0, 0x14, keyCount);
                                entry->keyCount = 0;
                                defaultZero = 0.0f;
                                defaultOne = 1.0f;
                                defaults2[0] = defaultZero;
                                defaults2[2] = defaultOne;
                                defaults2[1] = defaultOne;
                                defaults2[3] = defaultZero;
                                defaults2[4] = defaultZero;
                                childIndex = 0;
                                while ((child = ((void *(*)(void *, int))(*(void * volatile **)detailList)[0x60 / 4])(detailList, childIndex)) != 0) {
                                    if (stricmp(((char *(*)(void *))(*(void * volatile **)child)[2])(child), lbl_8055BAA4) == 0) {
                                        count = entry->keyCount;
                                        if (count > 0)
                                            previous = (char *)entry->keys + (count - 1) * 0x14;
                                        else
                                            previous = defaults2;
                                        keyOut = (char *)entry->keys + count * 0x14;
                                        (entry->keyCount)++;
                                        *(float *)keyOut = ((float (*)(void *, const char *))(*(void * volatile **)child)[0x24 / 4])(child, lbl_8055BAA0);
                                        *(float *)((char *)keyOut + 8) = ((float (*)(void *, const char *, float))(*(void * volatile **)child)[0x28 / 4])(child, lbl_8055BA98, *(float *)((char *)previous + 8));
                                        *(float *)((char *)keyOut + 4) = ((float (*)(void *, const char *, float))(*(void * volatile **)child)[0x28 / 4])(child, lbl_8055BA90, *(float *)((char *)previous + 4));
                                        pairDefaults2[0] = *(float *)((char *)previous + 0xC);
                                        pairDefaults2[1] = *(float *)((char *)previous + 0x10);
                                        pairBits2 = ((unsigned long long (*)(void *, const char *, float *))(*(void * volatile **)child)[0x40 / 4])(child, lbl_8055BA88, pairDefaults2);
                                        *(float *)((char *)keyOut + 0xC) = *(float *)&pairBits2;
                                        *(float *)((char *)keyOut + 0x10) = *((float *)&pairBits2 + 1);
                                    }
                                    childIndex++;
                                }
                            } else {
                                Abend_Log(lbl_80340A74, entry->object);
                            }
                        } else {
                            Abend_Log(lbl_80340A50, entry->object);
                        }
                        count = entry->keyCount;
                        if (count > 0)
                            value = *(float *)((char *)entry->keys + count * 0x14 - 0x14);
                        else
                            value = s_zeroTime;
                        manager->duration = (value > manager->duration) ? value : manager->duration;
                        manager->count++;
                    }
                }
                index++;
            }
            } else {
                Abend_Log(lbl_80340A18, sValFileNameBuffer);
            }
        } else {
            Abend_Log(lbl_803409F4, sValFileNameBuffer);
        }
    }
    lbl_8055F0B4 = (int)manager;

    trailMgr = operatorNew(0xC, lbl_80340930);
    if (trailMgr != 0) {
        *(void **)trailMgr = sTrailMgrVtable;
        trailMgr->entries = 0;
        trailMgr->count = 0;
        if (parser != 0) {
            groupIndex = 0;
        while ((group = ((void *(*)(void *, int))(*(void * volatile **)parser)[3])(parser, groupIndex)) != 0) {
            if (stricmp(((char *(*)(void *))(*(void * volatile **)group)[2])(group), lbl_8055BA68) == 0) {
                trailIndex = 0;
                while ((trail = ((void *(*)(void *, int))(*(void * volatile **)group)[0x60 / 4])(group, trailIndex)) != 0) {
                    if (stricmp(((char *(*)(void *))(*(void * volatile **)trail)[2])(trail), lbl_8055BA60) == 0)
                        trailMgr->count++;
                    trailIndex++;
                }
            }
            groupIndex++;
        }
        trailCount = trailMgr->count;
        if (trailCount > 0) {
            trailMgr->entries = (TrailEntry *)constructNewArray(
                operatorNewArray(trailCount * 0x34 + 0x10, lbl_8055BA58),
                constructTrailEntry, (void (*)(void))destroyTrailEntry, 0x34, trailCount);
            trailMgr->count = 0;
            groupIndex = 0;
            while ((group = ((void *(*)(void *, int))(*(void * volatile **)parser)[3])(parser, groupIndex)) != 0) {
                if (stricmp(((char *(*)(void *))(*(void * volatile **)group)[2])(group), lbl_8055BA50) == 0) {
                    trailIndex = 0;
                    while ((trail = ((void *(*)(void *, int))(*(void * volatile **)trail)[0x60 / 4])(trail, trailIndex)) != 0) {
                        if (stricmp(((char *(*)(void *))(*(void * volatile **)trail)[2])(trail), lbl_8055BA48) == 0) {
                            trailEntry = &trailMgr->entries[trailMgr->count];
                            trailEntry->flag2C =
                                ((unsigned char (*)(void *, const char *, int))(*(void * volatile **)trail)[0x30 / 4])(trail, lbl_803409E8, 0);
                            trailText = ((char *(*)(void *, const char *))(*(void * volatile **)trail)[0x14 / 4])(trail, lbl_8055BA40);
                            {
                                char *copyDest = (char *)trailEntry;
                                char *copySrc = trailText;
                                char ch;
                                int remaining = 0x1E;
                                do {
                                    ch = *copySrc++;
                                    *copyDest++ = ch;
                                    if (ch != 0) {
                                        if (--remaining <= 0) {
                                            copyDest[-1] = 0;
                                            break;
                                        }
                                    }
                                } while (ch != 0);
                            }
                            trailEntry->active = 0;
                            trailEntry->field20 = (int)
                                ((void *(*)(void *, const char *))(*(void * volatile **)group)[0x1C / 4])(group, lbl_803409DC);
                            trailEntry->keyCount = 0;
                            trailIndex = trailIndex;
                            if (trail != 0) {
                                trailKeyCount = 0;
                                keyCount = 0;
                                while ((trailKey = ((void *(*)(void *, int))(*(void * volatile **)trail)[0x60 / 4])(trail, keyCount)) != 0) {
                                    if (stricmp(((char *(*)(void *))(*(void * volatile **)trailKey)[2])(trailKey), lbl_8055BAAC) == 0)
                                        trailKeyCount++;
                                    keyCount++;
                                }
                                trailEntry->keyCount = trailKeyCount;
                                if (trailKeyCount > 0) {
                                    trailEntry->keys = constructNewArray(
                                        operatorNewArray(trailKeyCount * 0x14 + 0x10, lbl_80340AA4),
                                        (void (*)(void *))noopTrailKeyInit, 0, 0x14, trailKeyCount);
                                    trailEntry->keyCount = 0;
                                    defaultZero = 0.0f;
                                    defaultOne = 1.0f;
                                    trailDefaults[0] = defaultZero;
                                    trailDefaults[2] = defaultOne;
                                    trailDefaults[1] = defaultOne;
                                    trailDefaults[3] = defaultZero;
                                    trailDefaults[4] = defaultZero;
                                    keyCount = 0;
                                    while ((trailKey = ((void *(*)(void *, int))(*(void * volatile **)trail)[0x60 / 4])(trail, keyCount)) != 0) {
                                        if (stricmp(((char *(*)(void *))(*(void * volatile **)trailKey)[2])(trailKey), lbl_8055BAA4) == 0) {
                                            count = trailEntry->keyCount;
                                            if (count > 0)
                                                previous = (char *)trailEntry->keys + (count - 1) * 0x14;
                                            else
                                                previous = trailDefaults;
                                            keyOut = (char *)trailEntry->keys + count * 0x14;
                                            (trailEntry->keyCount)++;
                                            *(float *)keyOut = ((float (*)(void *, const char *))(*(void * volatile **)trailKey)[0x24 / 4])(trailKey, lbl_8055BAA0);
                                            *(float *)((char *)keyOut + 8) = ((float (*)(void *, const char *, float))(*(void * volatile **)trailKey)[0x28 / 4])(trailKey, lbl_8055BA98, *(float *)((char *)previous + 8));
                                            *(float *)((char *)keyOut + 4) = ((float (*)(void *, const char *, float))(*(void * volatile **)trailKey)[0x28 / 4])(trailKey, lbl_8055BA90, *(float *)((char *)previous + 4));
                                            pairDefaults3[0] = *(float *)((char *)previous + 0xC);
                                            pairDefaults3[1] = *(float *)((char *)previous + 0x10);
                                            pairBits3 = ((unsigned long long (*)(void *, const char *, float *))(*(void * volatile **)trailKey)[0x40 / 4])(trailKey, lbl_8055BA88, pairDefaults3);
                                            *(float *)((char *)keyOut + 0xC) = *(float *)&pairBits3;
                                            *(float *)((char *)keyOut + 0x10) = *((float *)&pairBits3 + 1);
                                        }
                                        keyCount++;
                                    }
                                } else {
                                    Abend_Log(lbl_80340A74, trailEntry->field20);
                                }
                            } else {
                                Abend_Log(lbl_80340A50, trailEntry->field20);
                            }
                            trailMgr->count++;
                        }
                        trailIndex++;
                    }
                }
                groupIndex++;
            }
        }
        } else {
            Abend_Log(lbl_803409A8, sValFileNameBuffer);
            Abend_Log(lbl_80340984, sValFileNameBuffer);
        }
    }
    lbl_8055F0B8 = (int)trailMgr;
    releaseValueFile(parser);
    sValFileNameBuffer[0] = 0;
}
 
 extern void freeNewArrayBlock(int);
/* Element destructor for the ui_anim trail arrays (constructNewArray callback):
   frees the entry's owned TrailKey block, resets its group value / key array /
   key count, and frees the entry itself when freeFlag > 0. */
void *destroyTrailEntry(void *self, int freeFlag) {
    TrailEntry *entry = (TrailEntry *)self;
    if (self != 0) {
        if ((char *)self + 0x20 != 0) {
            TrailKey *ownedKeys = entry->keys;
            if (ownedKeys == 0) goto reset;
            if (ownedKeys == 0) goto reset;
            freeNewArrayBlock((int)ownedKeys - 0x10);
        reset:
            entry->field20 = -1;
            entry->keyCount = 0;
            entry->keys = 0;
        }
        if (freeFlag > 0) {
            fn_80128668(self);
        }
    }
    return self;
}

#pragma scheduling on
/* TrailEntry array-element constructor: group value -1, no keys, key count 0. */ void constructTrailEntry(void *entryStorage) {
    /* Array-element constructor: set a TrailEntry's group value to -1 and clear its key array and count. */
    TrailEntry *entry = (TrailEntry *)entryStorage;
    entry->field20 = -1;
    entry->keyCount = 0;
    entry->keys = 0;
}

/* No-op element-initializer callback passed to constructNewArray when it allocates
   arrays of 0x14-byte key records; the caller fills the elements itself. */
/* No-op per-element initializer for constructNewArray's 0x14-byte TrailKey arrays; the caller fills keys itself. */ void noopTrailKeyInit(void) {
}

/* Destructor for an AnimEntry (0xC bytes): frees its keyframe array allocation
   (at keys - 0x10) if allocated, resets its fields, and optionally frees the
   entry itself. */
/* Destroy an AnimEntry (0xC bytes): free its keyframe array block (keys - 0x10) when allocated, reset its fields, and free the entry itself when freeFlag > 0. */ void *destroyUiAnimeEntry(void *thisPtr, int freeFlag) {
    struct AnimEntryRaw { int object; int keys; int keyCount; };
    struct AnimEntryRaw *entry = (struct AnimEntryRaw *)thisPtr;
    if (thisPtr != 0) {
        int keys = entry->keys;
        if (keys == 0) goto reset;
        if (keys == 0) goto reset;
        freeNewArrayBlock(keys - 0x10);
    reset:
        entry->object = -1;
        entry->keyCount = 0;
        entry->keys = 0;
        if (freeFlag > 0) {
            fn_80128668(thisPtr);
        }
    }
    return thisPtr;
}

/* Initializes a 12-byte allocator record: handle word to -1, the two bookkeeping words at +4 and +8 to 0. */
/* Initialize a 12-byte UI anim entry: handle word to -1, bookkeeping words at +4 and +8 to 0. */ void initUiAnimeEntry(void *entry) {
    *(int *)entry = -1;
    *(int *)((char *)entry + 8) = 0;
    *(int *)((char *)entry + 4) = 0;
}

extern char sDefaultValNameFmt[];
extern char sValFileSuffix[];
extern char sValFileNameBuffer[];
extern char *gameStrrchr(char *, int);
/* No-op trail/anim hook: uiAnimeNoopHook forwards here alongside the trail
 * activate/deactivate/status hooks (selectTrail / deselectTrail / getTrailStatus). */
/* Empty hook alongside the trail activate/deactivate/status thunks; does nothing in this build. */ void noopTrailHook(void) {
}

extern float s_one;
#pragma push
#pragma cplusplus on
class AnimeValueIface { public: virtual void _d0(); virtual float get(); virtual void set(float); };
static inline float call_get_37AA0(void *p) { return ((AnimeValueIface *)p)->get(); }
static inline void call_set_37AA0(void *p, float f) { ((AnimeValueIface *)p)->set(f); }
#pragma pop
typedef struct SVT { void *pad[3]; float (*get)(void *); void (*set)(void *, float); } SVT;
typedef struct SObj { SVT *vt; } SObj;
#pragma push
#pragma processor 750
static unsigned char pass_flag_37AA0(int dummy, unsigned char flag, char *base) { return flag; }

#pragma push
#pragma processor 750
void uiAnime_scriptGetSetValue(int channel, float *valuesOut, float valueIn)
{
    /* uiAnime script callback (uiAnimeScriptGetSetValue, registered with 2 args): with no
     * channel it reads the two animated values of the current uiAnime node
     * (the managers at +0x28/+0x2C) into valuesOut -- swapping them when the
     * node's +0x21 direction flag is clear, and zeroing either when its +0x1F/+0x20
     * flag is set -- otherwise it writes valueIn (complemented to 1.0f when the
     * channel/direction pair calls for it) to the matching manager and always
     * to the third manager at +0x30. */
    float value = valueIn;
    float firstValue, secondValue;
    void *manager;
    if (channel == 0) {
        manager = *(void **)(uiAnimeQueueTail + 0x28);
        if (manager) firstValue = call_get_37AA0(manager);
        else firstValue = s_zeroTime;
        valuesOut[0] = firstValue;
        manager = *(void **)(uiAnimeQueueTail + 0x2C);
        if (manager) secondValue = call_get_37AA0(manager);
        else secondValue = s_zeroTime;
        valuesOut[1] = secondValue;
        if ((unsigned char)uiAnimeQueueTail[0x21] == 0) {
            double swapTemp = secondValue;
            valuesOut[1] = valuesOut[0];
            valuesOut[0] = swapTemp;
        }
        if ((unsigned char)uiAnimeQueueTail[0x1F] != 0) valuesOut[0] = s_zeroTime;
        if ((unsigned char)uiAnimeQueueTail[0x20] != 0) valuesOut[1] = s_zeroTime;
    } else {
        if (channel == 3) {
            if ((unsigned char)uiAnimeQueueTail[0x21] != 0) value = s_one - valueIn;
        } else {
            if ((unsigned char)uiAnimeQueueTail[0x21] == 0) value = s_one - valueIn;
        }
        if ((unsigned int)(channel == 3) == (unsigned char)uiAnimeQueueTail[0x21]) {
            manager = *(void **)(uiAnimeQueueTail + 0x2C);
            if (manager) call_set_37AA0(manager, value);
        } else {
            manager = *(void **)(uiAnimeQueueTail + 0x28);
            if (manager) call_set_37AA0(manager, value);
        }
        manager = *(void **)(uiAnimeQueueTail + 0x30);
        if (manager) call_set_37AA0(manager, value);
    }
}
#pragma pop
extern int stricmp(const char *, const char *);
extern char lbl_8034094C[];
extern void *operatorNew(int, char *);
/* Allocate and zero-clear a 0x34-byte uiAnime queue node (the AnimeSetStack link at +0x24 and manager slots start empty); appendUiAnimeNode links these into the queue. */ char *constructUiAnimeNode(void) {
    /* Allocate and initialize a 0x34-byte AnimeSetStack node. */
    char *node = operatorNew(0x34, lbl_8034094C);
    int *next;
    int i;

    for (i = 0; i < 0x21; i++) {
        node[i] = 0;
    }

    *((int *)(node + 0x28)) = 0;
    *((int *)(node + 0x2c)) = 0;
    next = (int *)(node + 0x24);
    *next = 0;
    return node;
}
  
  void fn_80128668(void*);
#pragma push
#pragma cplusplus on
/* Destroys owned subobjects at +0x28/+0x2C/+0x30 when present, then finalizes the object. */
void destroyUiAnimeNode(void *node) {
    class Deletable {
    public:
        virtual void destroy(int);
    };
    void *subObject = *(void **)((char *)node + 0x28);
    if (subObject != 0) {
        volatile void *subObjectCheck = subObject;
        if (subObjectCheck != 0) {
            ((Deletable *)subObject)->destroy(1);
        }
    }
    subObject = *(void **)((char *)node + 0x2c);
    if (subObject != 0) {
        volatile void *subObjectCheck = subObject;
        if (subObjectCheck != 0) {
            ((Deletable *)subObject)->destroy(1);
        }
    }
    subObject = *(void **)((char *)node + 0x30);
    if (subObject != 0) {
        volatile void *subObjectCheck = subObject;
        if (subObjectCheck != 0) {
            ((Deletable *)subObject)->destroy(1);
        }
    }
    fn_80128668(node);
}
#pragma pop
extern float getActiveTimeSeconds();
#pragma use_lmw_stmw off
/* Trail activation hook: marks the named ui_anim trail entry active (recording the
 * selection time) and clears the active flag of the other entries in its group. */
void selectTrail(char *name, void *unused) {
    char *context = uiAnimeQueueTail;
    register unsigned char zero = 0;
    register unsigned char one = 1;
    register TrailMgr *trailManager;
    register int entryIndex;
    register int entryOffset;
    entryIndex = 0;
    trailManager = *(TrailMgr **)(context + 0x30);
    entryOffset = 0;
    while (entryIndex < trailManager->count) {
        if (stricmp((char *)trailManager->entries + entryOffset, name) == 0) {
            register int scanIndex;
            register int scanOffset;
            float value;
            ((TrailEntry *)((char *)trailManager->entries + entryOffset))->active = one;
            value = getActiveTimeSeconds();
            scanIndex = 0;
            scanOffset = 0;
            ((TrailEntry *)((char *)trailManager->entries + entryOffset))->field30 = value;
            while (scanIndex < trailManager->count) {
                if (scanIndex != entryIndex) {
                    char *entries = (char *)trailManager->entries;
                    TrailEntry *other = (TrailEntry *)(entries + scanOffset);
                    TrailEntry *record = (TrailEntry *)(entryOffset + (int)entries);
                    if (other->field20 == record->field20)
                        other->active = zero;
                }
                scanOffset += sizeof(TrailEntry);
                scanIndex++;
            }
        }
        entryOffset += sizeof(TrailEntry);
        entryIndex++;
    }
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw off
/* Deselect a trail: clear the active flag of every entry in the current uiAnime
 * node's trail table (its +0x30 pointer) whose name matches (case-insensitively). */
void deselectTrail(char *trailName, int unused) {
    char *animeNode = uiAnimeQueueTail; /* sUiAnimeTail: tail of the uiAnime node queue */
    TrailMgr *trailManager = *(TrailMgr **)(animeNode + 0x30);
    int index = 0;
    int entryOffset = 0;
    while (index < trailManager->count) {
        if (stricmp((char *)trailManager->entries + entryOffset, trailName) == 0)
            ((TrailEntry *)((char *)trailManager->entries + entryOffset))->active = 0;
        entryOffset += sizeof(TrailEntry);
        index++;
    }
}
#pragma push
#pragma processor 750
#pragma opt_propagation off
/* Returns trail state for the named trail: 0 = not found, 1 = active/recent, 2 = found but inactive/expired. */
/* Return the status of the trail named trailName: 0 = not found, 1 = active/recent (last key time still within its fade window), 2 = found but inactive/expired. */ int getTrailStatus(char *trailName) {
    register TrailMgr *trailManager;
    register int index;
    register int isActive;
    register int found;
    register int entryOffset;
    float currentTime;
    found = 0;
    trailManager = *(TrailMgr **)((char *)uiAnimeQueueTail + 0x30);
    isActive = 0;
    currentTime = getActiveTimeSeconds();
    index = 0;
    entryOffset = 0;
    while (index < trailManager->count) {
        if (stricmp((char *)trailManager->entries + entryOffset, trailName) == 0) {
            if (((TrailEntry *)((char *)trailManager->entries + entryOffset))->active != 0) {
                TrailEntry *entry = (TrailEntry *)((char *)trailManager->entries + entryOffset);
                float lastKeyTime;
                found = 1;
                if (entry->keyCount > 0)
                    lastKeyTime = entry->keys[entry->keyCount - 1].time;
                else
                    lastKeyTime = s_zeroTime;
                if (lastKeyTime > currentTime - entry->field30)
                    isActive = 1;
            }
        }
        entryOffset += 0x34;
        index++;
    }
    if (found != 0) {
        switch (isActive) {
        default:
            return 1;
        case 0:
            return 2;
        }
    }
    return 0;
}
#pragma pop
/* Destructor of the UI animation manager: restore its vtable, release the cached AnimEntry array, reset the entry list/count/duration, and optionally free the manager itself. */ void *destroyUiAnimeManager(void *manager, int freeFlag) {
    /* Destructor/reset for this object: restore its vtable, release the cached resource, clear fields, and optionally free the object. */
    int entryArray;
    if (manager != 0) {
        entryArray = *(int *)((char *)manager + 4);
        *(void **)manager = lbl_80340970;
        if (entryArray != 0) freeArrayWithCallback((void *)entryArray, (void (*)(void))destroyUiAnimeEntry);
        {
            float zeroTime = s_zeroTime;
            *(int *)((char *)manager + 4) = 0;
            *(int *)((char *)manager + 8) = 0;
            *(float *)((char *)manager + 0xC) = zeroTime;
        }
        if (freeFlag > 0) fn_80128668(manager);
    }
    return manager;
}

/* Total duration of the UI animation manager's entry list (AnimMgr +0xC). */ float getUiAnimeDuration(void *mgr) {
    /* Return the UI animation manager's total duration (field +0xC). */
    return ((AnimMgr *)mgr)->duration;
}

extern float s_minKeyDelta;
extern void *uiContextNewFromTransform(float *, float);
extern void *pushIdentityUIContext(void);
extern void uiContextRelease(void *);
extern void uiNodeSetContext(void *, void *);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Sample a UI anime track set at normalized progress (clamped to [0,1]) and write each
 * track's interpolated position/scale/z into the UI window's per-node context slot. */
void applyUiAnimeTracks(void *animSet, float progress) {
    struct Pos {float x,y;};
    union Pair { double d; struct Pos p; };
    struct Key { float time, scale, z; struct Pos pos; };
    struct Track {void *object; struct Key *keys; int count;};
    struct Anim {void *vtable; struct Track *tracks; int count; float duration;};
    register struct Track *track;
    register float *ap, *bp, *cp;
    register int offset;
    register int i;
    register struct Anim *anim = animSet;
    register void *result;
    float a[12], b[12], c[12];
    union Pair ipos;
    struct Pos pos2, pos1;
    union Pair interpolated;
    register float one, zero, time, epsilon;
    progress = s_one < progress ? s_one : progress;
    progress = progress > s_zeroTime ? progress : s_zeroTime;
    time = anim->duration * progress;
    ap=a; bp=b; cp=c;
    zero=s_zeroTime; one=s_one; epsilon=s_minKeyDelta;
    i=0; offset=0;
    for(;i<anim->count;i++) {
        int index, j, keyoffset, n;
        track=(struct Track *)((char *)anim->tracks + offset);
        n=track->count;
        if(n>0) {
            index=-1; j=0; keyoffset=0;
            for(;j<n;keyoffset+=20,j++) if(time >= ((struct Key *)((char *)track->keys+keyoffset))->time) index=j;
            if(index==-1) {
                struct Key *key=track->keys;
                float scale=key->scale, z=key->z;
                pos1=key->pos;
                ap[10]=pos1.y; ap[9]=pos1.x; ap[11]=zero; ap[0]=one; ap[1]=zero; ap[2]=zero; ap[3]=zero; ap[4]=one; ap[5]=zero; ap[6]=zero; ap[7]=zero; ap[8]=one;
                result=uiContextNewFromTransform(ap,scale); ((float*)result)[14]=z;
            } else if(index==n-1) {
                struct Key *key=&track->keys[n];
                float scale=key[-1].scale, z=key[-1].z;
                pos2=key[-1].pos;
                bp[10]=pos2.y; bp[9]=pos2.x; bp[11]=zero; bp[0]=one; bp[1]=zero; bp[2]=zero; bp[3]=zero; bp[4]=one; bp[5]=zero; bp[6]=zero; bp[7]=zero; bp[8]=one;
                result=uiContextNewFromTransform(bp,scale); ((float*)result)[14]=z;
            } else {
                struct Key *first=&track->keys[index], *next=&track->keys[index+1];
                float delta=next->time-first->time;
                float t,z0,z1,s1,ds,s0,x0,x1,y0,y1,y,z,scale;

                delta=delta>epsilon?delta:epsilon;
                t=(time-first->time)/delta;
                y1=next->pos.y; y0=first->pos.y;
                x1=next->pos.x; x0=first->pos.x;
                z1=next->z; z0=first->z;
                y=y0+t*(y1-y0);
                interpolated.p.y=y;
                s1=next->scale; s0=first->scale;
                ds=s1-s0;
                scale=s0+t*ds;
                interpolated.p.x=x0+t*(x1-x0);
                z=z0+t*(z1-z0);
                ipos.d=interpolated.d;
                cp[10]=ipos.p.y; cp[9]=ipos.p.x; cp[11]=zero; cp[0]=one; cp[1]=zero; cp[2]=zero; cp[3]=zero; cp[4]=one; cp[5]=zero; cp[6]=zero; cp[7]=zero; cp[8]=one;
                result=uiContextNewFromTransform(cp,scale); ((float*)result)[14]=z;
            }
        } else result=pushIdentityUIContext();
        uiNodeSetContext(track->object,result);
        uiContextRelease(result);
        offset += 12;
    }
}
#pragma pop

/* Destructor-like cleanup: installs vtable, destroys owned array at +4, clears fields, optionally frees self. */
/* Trail manager destructor: install the class vtable, free the owned trail-entry array through its element destructor, clear the array fields, and free the object itself when requested. */ void *destroyTrailMgr(void *trailMgr, int freeFlag) {
    int trailEntries;
    if (trailMgr != 0) {
        trailEntries = *(int *)((char *)trailMgr + 4);
        *(void **)trailMgr = sTrailMgrVtable;
        if (trailEntries != 0) freeArrayWithCallback((void *)trailEntries, (void (*)(void))destroyTrailEntry);
        *(int *)((char *)trailMgr + 4) = 0;
        *(int *)((char *)trailMgr + 8) = 0;
        if (freeFlag > 0) fn_80128668(trailMgr);
    }
    return trailMgr;
}

/* Constant getter: returns 0.0f (s_zeroTime), a zero value used by the
 * TrailMgr code (e.g. updateTrailContexts) as an initial/reset amount. */
/* Returns the shared 0.0f constant (s_zeroTime) used as an initial/reset time by TrailMgr code. */ float getZeroTimeConstant(void) { return s_zeroTime; }

#pragma push
#pragma processor 750
void updateTrailContexts(TrailMgr *mgr) {
    struct Pos { float x, y; };
    union Pair { double d; struct Pos p; };
    struct Key { float time, scale, z; struct Pos pos; };
    register float *scratchA, *scratchB, *scratchC;
    register int entryOffset;
    register TrailEntry *trail;
    register int i;
    register void *context;
    float a[12], b[12], c[12];
    union Pair iPos;
    struct Pos pos2, pos1;
    union Pair interpolated;
    register float currentTime, t;
    register int zero;

    currentTime = getActiveTimeSeconds();
    scratchA = a;
    scratchB = b;
    scratchC = c;
    i = 0;
    entryOffset = 0;
    zero = 0;
    for (; i < mgr->count; entryOffset += 0x34, i++) {
        trail = (TrailEntry *)((char *)mgr->entries + entryOffset);
        if (trail->active != 0) {
            int index, j, keyOffset, n;
            t = currentTime - trail->field30;
            n = trail->keyCount;
            if (n > 0) {
                index = -1;
                j = 0;
                keyOffset = 0;
                for (; j < n; keyOffset += 20, j++) {
                    if (t >= ((struct Key *)((char *)trail->keys + keyOffset))->time) {
                        index = j;
                    }
                }
                if (index == -1) {
                    struct Key *key = (struct Key *)trail->keys;
                    float scale = key->scale, z = key->z;
                    pos1 = key->pos;
                    scratchA[10] = pos1.y; scratchA[9] = pos1.x; scratchA[11] = 0.0f;
                    scratchA[0] = 1.0f; scratchA[1] = 0.0f; scratchA[2] = 0.0f; scratchA[3] = 0.0f;
                    scratchA[4] = 1.0f; scratchA[5] = 0.0f; scratchA[6] = 0.0f; scratchA[7] = 0.0f; scratchA[8] = 1.0f;
                    context = uiContextNewFromTransform(scratchA, scale);
                    ((float *)context)[14] = z;
                } else if (index == n - 1) {
                    struct Key *key = &((struct Key *)trail->keys)[n];
                    float scale = key[-1].scale, z = key[-1].z;
                    pos2 = key[-1].pos;
                    scratchB[10] = pos2.y; scratchB[9] = pos2.x; scratchB[11] = 0.0f;
                    scratchB[0] = 1.0f; scratchB[1] = 0.0f; scratchB[2] = 0.0f; scratchB[3] = 0.0f;
                    scratchB[4] = 1.0f; scratchB[5] = 0.0f; scratchB[6] = 0.0f; scratchB[7] = 0.0f; scratchB[8] = 1.0f;
                    context = uiContextNewFromTransform(scratchB, scale);
                    ((float *)context)[14] = z;
                } else {
                    struct Key *first = &((struct Key *)trail->keys)[index];
                    struct Key *next = &((struct Key *)trail->keys)[index + 1];
                    float delta = next->time - first->time;
                    float tt, z0, z1, s1, ds, s0, x0, x1, y0, y1, y, z, scale;

                    delta = delta > 0.0001f ? delta : 0.0001f;
                    tt = (t - first->time) / delta;
                    y1 = next->pos.y; y0 = first->pos.y;
                    x1 = next->pos.x; x0 = first->pos.x;
                    z1 = next->z; z0 = first->z;
                    y = y0 + tt * (y1 - y0);
                    interpolated.p.y = y;
                    s1 = next->scale; s0 = first->scale;
                    ds = s1 - s0;
                    scale = s0 + tt * ds;
                    interpolated.p.x = x0 + tt * (x1 - x0);
                    z = z0 + tt * (z1 - z0);
                    iPos.d = interpolated.d;
                    scratchC[10] = iPos.p.y; scratchC[9] = iPos.p.x; scratchC[11] = 0.0f;
                    scratchC[0] = 1.0f; scratchC[1] = 0.0f; scratchC[2] = 0.0f; scratchC[3] = 0.0f;
                    scratchC[4] = 1.0f; scratchC[5] = 0.0f; scratchC[6] = 0.0f; scratchC[7] = 0.0f; scratchC[8] = 1.0f;
                    context = uiContextNewFromTransform(scratchC, scale);
                    ((float *)context)[14] = z;
                }
            } else {
                context = pushIdentityUIContext();
            }
            uiNodeSetContext((void *)trail->field20, context);
            uiContextRelease(context);
            {
                TrailEntry *trail2 = (TrailEntry *)((char *)mgr->entries + entryOffset);
                if (trail2->flag2C != 0) {
                    float limit;
                    if (trail2->keyCount > 0) {
                        limit = trail2->keys[trail2->keyCount - 1].time;
                    } else {
                        limit = s_zeroTime;
                    }
                    if (t > limit) {
                        trail2->active = zero;
                    }
                }
            }
        }
    }
}
#pragma pop
extern void setUiAnimeValFileName();
extern float s_zeroTime;
extern void freeArrayWithCallback(void *, void (*)(void));
extern void fn_80128668(void *);
extern void *destroyTrailEntry(void *, int);
extern char sTrailMgrVtable[];
extern char lbl_80340970[];
