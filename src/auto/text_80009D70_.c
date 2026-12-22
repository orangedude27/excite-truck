#include <types.h>
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern void queueTrackEffectSetLoads(void);
extern void checkWeatherMatch(void) DECOMP_DONT_INLINE;
extern void releaseTrackEffectResources(void);
extern void fn_80128668(void*);
extern void buildRaceEntryList(void*);
extern char *findCarDefById(s32);
extern char *getVehicleByNumber(s32);
extern s32 *findVehicleByFlags(s32, s32);
extern s32 isBaseDriverId(s32, s32);
extern s32 getPlayerEntryCount(void);
extern char kTrailerLabel[8];
extern char kEmptyString[1];
extern f32 kF32Zero;

typedef struct ListEntry_80009DC8 {
    s32 kind;
    char name[0x40];
    char label[0x20];
    f32 f64;
    s32 key;
    s32 key2;
    union {
        u8 raw;
        struct {
            u8 hi : 6;
            u8 lo : 2;
        };
    } bits;
    s32 f74;
} ListEntry_80009DC8;

static inline void StoreEntry_80009DC8(ListEntry_80009DC8 *dst, ListEntry_80009DC8 src) {
    *dst = src;
}

static inline void CopyStr_80009DC8(char *dst, const char *src, s32 n) {
    u8 c;
    goto body;
decr:
    if (--n <= 0) {
        dst[-1] = 0;
        return;
    }
body:
    c = *src++;
    *dst++ = c;
    if ((s8)c != 0) goto decr;
}
extern void boundedSprintf(void*, s32, void*, s32);
extern u8 kCarPathFormat;
extern void queueResourceSetTocLoad(void*);
extern void releaseResourceSet(void*);
extern void noopTrackEffectQueueHook(void);
extern void shutdownGround(void);
extern u8 hasResourceVariant;
extern u8 hasWeatherVariant;
extern char gTrackEffectNames[];
extern void WaitForNamedResource(void*);
extern void unloadStreamBank(s32);
extern void resetSelectedMixer(void);
extern u32 speechBankId;
extern u32 sTrackRoot;
extern u8 sOverlaysResName[];
extern void loadTrackResources();
extern void musicPreRaceSetup(void*);
extern void trackMusicMarkAllLoadedThunk(void*);
void copyRaceEntryKeys(void* arg0, void* arg1) DECOMP_DONT_INLINE;
void queueTrackEffectResources(void* arg0) DECOMP_DONT_INLINE;
void leaveTrack(void* arg0) DECOMP_DONT_INLINE;
void teardownTrackResources(void* arg0) DECOMP_DONT_INLINE;
void loadCarEffectSet(void* arg0) DECOMP_DONT_INLINE;
void releaseCarEffectSet(void* arg0) DECOMP_DONT_INLINE;
void releaseTrackCarEffectSets(void* arg0) DECOMP_DONT_INLINE;
void setupRaceEntryState(void* arg0, s32 arg1);
void unloadTrackResources(void* arg0);
u32 getTrackRootObject(void);

#pragma push
#pragma processor 750
/* Deleting-destructor style helper: clears three 32-bit fields and optionally frees the object. */
/* Global-object destructor registered by initGlobalBufferStatic: zeroes the object's three header words and, when shouldDelete > 0, frees the block. */ void* destroyRegisteredGlobalObject(void* globalObject, s32 shouldDelete) {
    if (globalObject != 0) {
        if (globalObject != 0) {
            *(s32 *)globalObject = 0;
            *((s32 *)globalObject + 1) = 0;
            *((s32 *)globalObject + 2) = 0;
        }
        if (shouldDelete > 0)
            fn_80128668(globalObject);
    }
    return globalObject;
}

#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma opt_lifetimes on
#pragma scheduling 603
/* Build the race entry list at raceState+0x20: fill each entry's name/driver/vehicle fields from the car and vehicle tables, mark second-half entries as spectators when flag 0x1000 is set, and append per-vehicle "Trailer" entries when flag 0x400 is set. */ extern "C" void buildRaceEntryList(void *arg0) {
    struct Bits {
        u8 raw;
        Bits &operator=(const Bits &o) {
            raw = o.raw;
            return *this;
        }
    };
    struct StrHelper {
        static inline void copy(const char *src, s32 n, char *dst) {
            u8 c;
            goto body;
        decr:
            if (--n <= 0) {
                dst[-1] = 0;
                return;
            }
        body:
            c = *src++;
            *dst++ = c;
            if ((s8)c != 0) goto decr;
        }
    };
#define COPY_STR(dst_expr, src_expr, len_expr) \
    do { \
        const char *_s; \
        s32 _n; \
        char *_d; \
        _s = (src_expr); \
        _d = (dst_expr); \
        _n = (len_expr); \
        while ((*_d++ = *_s++) != 0) { \
            if (--_n <= 0) { \
                _d[-1] = 0; \
                break; \
            } \
        } \
    } while (0)
    struct ListEntry_Cpp {
        s32 kind;
        char name[0x40];
        char label[0x20];
        union {
            f32 f;
            u32 u;
        } f64;
        s32 key;
        s32 key2;
        Bits bits;
        s32 f74;
        void setLabel(const char *src) {
            char *_d;
            s32 _n;
            _d = label;
            _n = 0x20;
            while ((*_d++ = *src++) != 0) {
                if (--_n <= 0) {
                    _d[-1] = 0;
                    break;
                }
            }
        }
    };
    struct ListContainer_Cpp {
        ListEntry_Cpp items[8];
        s32 count;
    };

    ListContainer_Cpp *list = (ListContainer_Cpp *)((u8 *)arg0 + 0x20);
    f32 zero = kF32Zero;
    s32 count = list->count;
    ListEntry_Cpp *p = list->items;
    s32 i;
    for (i = 0; i < count; p++, i++) {
        char *a = findCarDefById(p->key);
        char *b = getVehicleByNumber(p->key2);
        s32 n;
        p->bits.raw = 0;
        p->f74 = *(s32 *)(b + 0xA4);
        p->f64.f = zero;
        p->setLabel(b + 0x2C);
        p->kind = 0x51;
        for (n = 0; n < getPlayerEntryCount(); n++) {
            if (isBaseDriverId(p->key, n) != 0) {
                p->kind = 0x50;
                p->bits.raw = (p->bits.raw & 0xFC) | (n & 3);
            }
        }
        COPY_STR(p->name, a + 8, 0x40);
    }

    if ((*(u32 *)((u8 *)arg0 + 0x3E8)) & 0x1000) {
        for (s32 k = list->count / 2; k < list->count; k++) {
            list->items[k].kind = 0x54;
        }
    }

    if ((*(u32 *)((u8 *)arg0 + 0x3E8)) & 0x400) {
        ListEntry_Cpp tmp;
        s32 j;
        tmp.kind = 0x54;
        COPY_STR(tmp.name, kTrailerLabel, 0x40);
        COPY_STR(tmp.label, kEmptyString, 0x20);
        tmp.key = -0x1F;
        tmp.key2 = -0x1F;
        tmp.bits.raw = 0;
        tmp.f74 = 0;
        for (j = 0; j < count; j++) {
            ListEntry_Cpp *e = &list->items[list->count++];
            s32 r = findVehicleByFlags(1, j)[1];
            *e = tmp;
            e->key2 = r;
            char *b2 = getVehicleByNumber(r);
            COPY_STR(e->label, b2 + 0x2C, 0x20);
        }
    }
#undef COPY_STR
}
#pragma pop

#pragma pop

#pragma push
#pragma scheduling invalid_target
/* Copy key pairs from data into the list's 0x78-byte entries at owner+0x20, take the entry count from data+0x24, then finalize the list. */
/* Copy key pairs from entryData into the race entry list at raceState+0x20, set the entry count from entryData+0x24, then build the list via buildRaceEntryList. */ void copyRaceEntryKeys(void* raceState, void* entryData) {
    s32 vehicleKey;
    s32 entryKey;
    s32* entry;
    s32* list;
    s32 count;
    u8* src = (u8*)entryData;
    list = (s32*)((u8*)raceState + 0x20);
    entry = list;
    count = 0;
    ((s32*)raceState)[0x3E0 / 4] = *(s32*)(src + 0x24);
    while (count < list[0x3C0 / 4]) {
        entryKey = *(s32*)(src + 4);
        vehicleKey = *(s32*)(src + 0x28);
        src += 4;
        entry[0x68 / 4] = entryKey;
        entry[0x6C / 4] = vehicleKey;
        entry += 0x78 / 4;
        count++;
    }
    buildRaceEntryList(raceState);
}
#pragma push
#pragma scheduling invalid_target
/* Build a "<carName>.car" resource path in a stack buffer, then pass it to
 * the resource callback (queueResourceSetTocLoad on load, releaseResourceSet
 * on release).  `carName` is a string pointer the callers pass as s32. */
void formatCarPathAndCallback(void (*resourceCallback)(void *), s32 carName) DECOMP_DONT_INLINE {
#define CAR_PATH_FMT kCarPathFormat /* "%s.car" */
    char pathBuffer[0x20];
    ((void (*)(void *, s32, void *, s32, ...))boundedSprintf)(pathBuffer, 0x20, &CAR_PATH_FMT, carName);
    resourceCallback(pathBuffer);
#undef CAR_PATH_FMT
}
#pragma pop
extern void *getQuietValueFile(const char *);
extern void releaseValueFile(void *);
extern void Abend_Panic(const char *, ...);
extern int stricmp(const char *, const char *);
extern char sWeatherValFile[];
extern char sWeatherMismatchMsg[];
extern int sWeatherKey;
extern int sWeatherNone;
extern int sResKey;
#pragma cplusplus on
extern "C" void *getQuietValueFile(const char *);
extern "C" void releaseValueFile(void *);
extern "C" void Abend_Panic(const char *, ...);
extern "C" int stricmp(const char *, const char *);
extern "C" char sWeatherValFile[];
extern "C" char sWeatherMismatchMsg[];
extern "C" int sWeatherKey;
extern "C" int sWeatherNone;
extern "C" int sResKey;
#pragma push
#pragma scheduling invalid_target
/* Compare the contest's active weather name (from the track root's weather manager) with the "weather" entry of weather.val, defaulting to "none", and panic on mismatch. */
extern "C" void checkWeatherMatch(void) {
    class WeatherManagerView {
    public:
        virtual void unused0() = 0;
        virtual void unused1() = 0;
        virtual void unused2() = 0;
        virtual const char *getWeatherName(const char *) = 0;
    };
    class ValueFileItemView {
    public:
        virtual void *getItem(const char *) = 0;
        virtual void unused1() = 0;
        virtual void unused2() = 0;
        virtual const char *getItemName(const char *) = 0;
    };
    const char *contestWeather;
    const char *resourceWeather;
    void *resource;
    void *manager;
    void *item;
    manager = *(void **)((u8 *)(void *)sTrackRoot + 0x20);
    contestWeather = ((WeatherManagerView *)manager)->getWeatherName((const char *)&sWeatherKey);
    resourceWeather = (const char *)&sWeatherNone;
    resource = getQuietValueFile(sWeatherValFile);
    if (resource != 0) {
        item = ((ValueFileItemView *)resource)->getItem((const char *)&sWeatherKey);
        resourceWeather = ((ValueFileItemView *)item)->getItemName((const char *)&sResKey);
        releaseValueFile(resource);
    }
    if (stricmp(resourceWeather, contestWeather) != 0) {
        Abend_Panic(sWeatherMismatchMsg, contestWeather, resourceWeather);
    }
}
#pragma pop
#pragma cplusplus reset

/* No-op hook: this build's effect queueing is handled elsewhere, so the function returns immediately. */ void queueTrackEffectResources(void* arg0) {
    /* Tail-call thunk: queue this session's track effect resource sets for loading via queueTrackEffectSetLoads. */
    queueTrackEffectSetLoads();
}

/* Tail-call thunk: leaves the track, releasing the queued effect sets (releaseTrackEffectResources does the work). */ void leaveTrack(void* unusedArg) {
    /* Tail-call thunk: leave the track, releasing the effect sets that queueTrackEffectResources's
     * load pass queued (releaseTrackEffectResources does the work; the object pointer is unused). */
    releaseTrackEffectResources();
}

#pragma push
#pragma scheduling invalid_target
/* Call releaseCarEffectSet for each 0x78-byte entry in the container (count at +0x3E0). */
/* Release each track entry's car effect set: 0x78-byte entries at +0x64, count at +0x3E0. */ void releaseTrackCarEffectSets(void* track) {
    s8* entry = (s8*)track + 0x64;
    s32 i;
    for (i = 0; i < ((s32*)track)[0x3E0 / 4]; i++) {
        releaseCarEffectSet(entry);
        entry += 0x78;
    }
}
#pragma pop
/* Tail-call thunk: run the track's weather consistency check (checkWeatherMatch),
 * which warns when the active weather differs from the one in weather.val. */
void verifyWeatherMatchesTrack(void) {
    checkWeatherMatch();
}

#pragma push
#pragma scheduling invalid_target
void setupRaceEntryState(void* track, s32 entryData) {
    /* Sets up per-entry UI/resource state from entryData, runs per-slot init callbacks, then loads overlays and initializes pre-race/track music for track. */
    char* p;
    s32 i;
    loadTrackResources();
    queueTrackEffectResources(track);
    copyRaceEntryKeys(track, (void*)entryData);
    p = (char*)track + 0x64;  /* first car-name entry */
    for (i = 0; i < ((s32*)track)[0x3E0 / 4]; i++) {
        loadCarEffectSet(p);
        p += 0x78;
    }
    queueResourceSetTocLoad(sOverlaysResName);
    musicPreRaceSetup(track);
    trackMusicMarkAllLoadedThunk(track);
}
#pragma pop
void unloadTrackResources(void *track) {
    /* Unload the overlays resource and tear down the object's state. */
#define sOverlaysResource sOverlaysResName

    releaseResourceSet(&sOverlaysResource);
    releaseTrackCarEffectSets(track);
    leaveTrack(track);
    teardownTrackResources(track);

#undef sOverlaysResource
}

extern u8 sAXStudioState[];
/* Returns the game's AX studio state block: a 0x80-byte .bss buffer holding
 * the mixer/studio state that the AX sound library updates each frame. */
void *__AXGetStudio_8000AC2C(void) {
#define sAxStudio sAXStudioState /* 0x80-byte AX studio state block */
    return sAxStudio;
#undef sAxStudio
}

/* Hand out the global root-object pointer; callers read the manager at +0x20 of it. */
u32 getTrackRootObject(void) {
#define sGlobalRoot sTrackRoot
    return sGlobalRoot;
#undef sGlobalRoot
}

/* Track entry: queue for loading the track effect resource sets whose names
 * loadTrackResources built in gTrackEffectNames (always the track set, plus the
 * resource and weather variants when they apply), then run the post-queue hook. */
void queueTrackEffectSetLoads(void) {
    typedef struct TrackEffectNames {
        char unused_00[0x18];
        char trackName[0x40];    /* 0x18 "%s.trk" of the track name */
        char resourceName[0x40]; /* 0x58 "%s_%s.trk", set while hasResourceVariant */
        char weatherName[0x40];  /* 0x98 "%s_%s.trk", set while hasWeatherVariant */
    } TrackEffectNames;
    TrackEffectNames* names = (TrackEffectNames*)&gTrackEffectNames;

    if (hasResourceVariant != 0) {
        queueResourceSetTocLoad(names->resourceName);
    }
    queueResourceSetTocLoad(names->trackName);
    if (hasWeatherVariant != 0) {
        queueResourceSetTocLoad(names->weatherName);
    }
    noopTrackEffectQueueHook();
}

// Leaves a track: shuts the ground down and releases the three track effect
// sets whose names loadTrackResources built in the block at gTrackEffectNames.
/* Leave-a-track cleanup: shutdownGround, then release the track/resource/weather effect sets whose names loadTrackResources built at gTrackEffectNames. */ void releaseTrackEffectResources(void) {
    /* shutdownGround frees the ground heightmap block gFlatHeightmap and clears the
     * ground update callback; releaseResourceSet releases one effect set by name and
     * frees its resource once nothing uses it any more. */
    typedef struct TrackEffectNames {
        char unused_00[0x18];
        char trackName[0x40];    /* 0x18 "%s.trk" of the track name */
        char resourceName[0x40]; /* 0x58 "%s_%s.trk", set while hasResourceVariant */
        char weatherName[0x40];  /* 0x98 "%s_%s.trk", set while hasWeatherVariant */
    } TrackEffectNames;
    TrackEffectNames* names = (TrackEffectNames*)&gTrackEffectNames;

    shutdownGround();
    releaseResourceSet(names->trackName);
    if (hasResourceVariant != 0) {
        releaseResourceSet(names->resourceName);
    }
    if (hasWeatherVariant != 0) {
        releaseResourceSet(names->weatherName);
    }
}

/* Block until the three track effect sets loadTrackResources queued (track name, resource variant, weather variant) have finished loading. */ void waitForTrackEffectResources(void) {
    typedef struct TrackEffectNames {
        char unused_00[0x18];
        char trackName[0x40];    /* 0x18 */
        char resourceName[0x40]; /* 0x58 */
        char weatherName[0x40];  /* 0x98 */
    } TrackEffectNames;
    TrackEffectNames* names = (TrackEffectNames*)&gTrackEffectNames;

    WaitForNamedResource(names->trackName);
    if (hasResourceVariant != 0) {
        WaitForNamedResource(names->resourceName);
    }
    if (hasWeatherVariant != 0) {
        WaitForNamedResource(names->weatherName);
    }
}

#pragma push
#pragma scheduling invalid_target
/* Load/setup track-related resources for `track`: build paths/names, query resource
 * items and weather name, set flags/strings, init subsystems, and cache the speech id. */
void loadTrackResources(void* track)
{
    extern void fileNoopSceneTransitionHook(void);
    extern void* getContestSlotEntry(void*);
    extern void PostProgressMessage(void*, s32, s32, f32);
    extern void advanceProgressMessage(void);
    extern void notifyMixerOfEvent(void*);
    extern s32 loadStreamBankById(const char*);
    extern f32 lbl_805601F4;
    extern u8 kTrackPathFormat;
    extern u8 kSpeechBankName;

    char* base = gTrackEffectNames;
    char* db = sWeatherValFile;
    void* resource;
    void* manager;
    void* item;
    char* weatherName;
    s32 compareResult;
    u32 differs;

    fileNoopSceneTransitionHook();
    ((void (*)(void*, s32, void*, ...))boundedSprintf)(base + 0x18, 0x40, &kTrackPathFormat, track);
    resource = getContestSlotEntry(*(void**)((u8*)track + 0x3E4));
    sTrackRoot = (u32)resource;
    manager = *(void**)((u8*)resource + 0x20);
#pragma cplusplus on
    struct ResourceView {
        virtual void unused0();
        virtual void unused1();
        virtual void unused2();
        virtual void unused3();
        virtual void* getItem(const char*, s32);
    };
    item = ((ResourceView*)manager)->getItem(db + 0x40, 0);
#pragma cplusplus reset
    if (item != 0) {
        hasResourceVariant = 1;
        ((void (*)(void*, s32, void*, ...))boundedSprintf)(base + 0x58, 0x40, db + 0x4C, track, (s32)item);
    } else {
        hasResourceVariant = 0;
        ((void (*)(void*, s32, void*, ...))boundedSprintf)(base + 0x58, 0x40, &kTrackPathFormat, track);
    }
    manager = *(void**)((u8*)sTrackRoot + 0x20);
#pragma cplusplus on
    struct ManagerView {
        virtual void unused0();
        virtual void unused1();
        virtual void unused2();
        virtual const char* getName(const char*);
    };
    weatherName = (char*)((ManagerView*)manager)->getName((const char*)&sWeatherKey);
#pragma cplusplus reset
    compareResult = stricmp(weatherName, (const char*)&sWeatherNone);
    differs = (u32)(-compareResult | compareResult) >> 31;
    hasWeatherVariant = (u8)differs;
    if (differs != 0) {
        ((void (*)(void*, s32, void*, ...))boundedSprintf)(base + 0x98, 0x40, db + 0x4C, track, (s32)weatherName);
    } else {
        base[0x98] = 0;
    }
    PostProgressMessage(db + 0x58, 1, 1, lbl_805601F4);
    notifyMixerOfEvent(db + 0x68);
    speechBankId = (u32)loadStreamBankById((const char*)&kSpeechBankName);
    advanceProgressMessage();
}
#pragma pop

/* Release and clear the sound/UI state block and its three string slots. */ void teardownTrackResources(void* arg0) {
    /* Release and clear the sound/UI state block and its three string slots. */
    char* base = (char*)&gTrackEffectNames;
    unloadStreamBank(speechBankId);
    speechBankId = 0;
    resetSelectedMixer();
    shutdownRoadSounds();
    sTrackRoot = 0;
    hasResourceVariant = 0;
    hasWeatherVariant = 0;
    base[0x18] = 0;
    base[0x98] = 0;
    base[0x58] = 0;
}

/* If carName is a non-empty car-name string, queue-load the effect set named "<carName>.car" (twin of releaseCarEffectSet). */ void loadCarEffectSet(void* carName) {
    /* If carName is a non-empty car-name string, load the effect set named by
     * it with ".car" appended (the load twin of releaseCarEffectSet). */
    s8 firstChar = ((u8*)carName)[0];
    if (firstChar == 0) {
        return;
    }
    formatCarPathAndCallback(queueResourceSetTocLoad, (s32)carName);
}

/* If carName is a non-empty car-name string, release the effect loaded under
 * that name with ".car" appended (the unload twin of loadCarEffectSet). */
/* If carName is a non-empty car-name string, release the effect loaded under "<carName>.car" (unload twin of loadCarEffectSet). */ void releaseCarEffectSet(void* carName) {
    s8 firstChar = ((u8*)carName)[0];
    if (firstChar == 0) {
        return;
    }
    formatCarPathAndCallback((void (*)(void*))releaseResourceSet, (s32)carName);
}

