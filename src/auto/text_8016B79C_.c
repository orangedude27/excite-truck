#include "types.h"
#include "revolution/BTE/stack/include/btm_api.h"
#include "revolution/BTE/stack/btm/btm_int.h"
#pragma cplusplus on
extern "C" f32 readCurrentGameTime(void);
extern "C" void copyUiDrawRecord(void *,void *);
extern "C" void updateStopwatchDisplay(const f32 *,void *);

extern "C" s32 isSoundObjectPlaying(void);
extern "C" void invalidateWidget(s32);
extern "C" f32 smoothStepSigned(f32);
extern "C" f32 lerpFloat(f32, f32, f32);
extern "C" void hudSetEntryText(void *, const void *, ...);
extern "C" void drawEntryText(void *);
extern "C" void hudDrawWidgetArt(void *, void *, const void *, s32);
extern "C" void showPaneText(void *, const void *);
extern "C" f32 remapRange(f32, f32, f32, f32, f32);
extern "C" void CopyTextEntry(void *, void *);

extern "C" s32 isWidescreenMode(void);
extern "C" char lbl_8055A264;
extern "C" f32 lbl_805619B0,lbl_805619B4,lbl_805619C8,lbl_805619CC,lbl_805619D0,lbl_805619D4,lbl_805619D8,lbl_805619DC,lbl_805619E0,lbl_805619E4,lbl_805619E8,lbl_805619EC,lbl_805619F0,lbl_805619F4,lbl_805619F8,lbl_805619FC,lbl_80561A00,lbl_80561A04,lbl_80561A08;

#pragma cplusplus reset
#pragma ppc_psq_save off
#pragma cplusplus on
extern "C" char gRingChallengeControllerVtbl[];
extern "C" void freeNewArrayBlock(s32);
extern "C" void releaseValueFile(s32);
extern "C" void releaseArtSet(void *, char *);
extern "C" void unlinkAndFreeNode(void *, s32);
extern "C" void *getTrackRootObject(void);
extern "C" void *getQuietValueFile(void);
extern "C" s32 countAvailableRingSets(void);
extern "C" void appendRingSetEntry(void *, void *);
extern "C" void *initRingSetEntryArray(void *, int, int);
extern "C" s8 fn_8016C768(void *, void *, void *);
extern "C" s32 nextObjectFileEntry(void *);
extern "C" void *initObjectFileList(void *, s32, s32);
extern "C" s32 countObjectFileEntries(void *, void *);
extern "C" void setRingChallengeTimeLimit(void *, f32);
extern "C" int getObjectFileListCount(void *);
extern "C" void Abend_Log(const char *, ...);
extern "C" f32 lbl_8056199C;
#pragma cplusplus reset
typedef struct PtrVec { void **data; s32 count; } PtrVec;
extern s32 operatorNew(s32, const char *);
extern char gRingChallengeControllerVtbl[];
extern void installBaseVtable(void **);
extern void *initPlayerdataEntry(void *, s32);
extern void resetPtrVecCount(void *);
extern void *initRingChallengeRoundState(void *);
extern void *constructRingSetController(void *);
extern void initInlineItemList(void *);
extern void **appendToPtrVec(void *, void **);
extern void registerSceneObjects(void);
extern void loadRingSetConfig(void *);
extern s32 createSoundObject(void *, s32);
extern char gRingChallengeMasterVtbl[];
extern s32 gRingChallengeMaster;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(expr) + (offset)))
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern s32 isChallengeTaskActive(void);
extern s32 isArenaEventActive(void);
extern u8 *getLocalizedText(const char *);
extern s32 getGradeRank(s32);
int operatorNewArray(int, int);
extern char stopWatchArtName[];
extern char stopWatchArtSetName[];
extern char timerElementName;
extern char sPercentSFormat;
extern void formatTenthsTime(void *, s32, f32);
extern void hudDrawWidgetPair(void *, const char *, const char *, s32);
extern void setUiTextRaw(void *, const char *, const char *, ...);
extern void drawFadingRecordEntries(void);
extern char sObjectFileName[];
extern char sObjectFileNumberedName[];
extern f32 sZeroScale;
extern f32 lbl_80561998;
extern f32 sDefaultRadius;
extern f32 lbl_805619A4;
extern void resetAnimPlayer(s32);
extern char lbl_80330AEC[];
/* Label-key table for the Crush-mode results overlay: HUD text nodes and
   info panels are looked up by the scene manager using offsets into this. */
extern char gRingChallengeStrings[];
extern void boundedSprintf(void *, s32, const char *, ...);
extern void Abend_Panic(const char *, ...);
extern void releaseMapMarkerSlot(s32);
typedef struct { f32 first; f32 second; } FloatPair8016A6B0;
extern FloatPair8016A6B0 findMapMarkerPosition(const char *, s32);
extern s32 reserveMapMarkerSlot(void *, s32, s32);
extern void activateModelEntry(char *);
extern void setPooledObjectFlag(void *, s8);
void *fn_80128668(void *);
void MRModel_ReleaseModel(int);
extern s32 freeArrayWithCallback(void *);
extern void *fn_80128668(void *);
extern s32 constructNewArray(void *, void *, s32, s32);
extern void releaseModelEntryElement(void *);
extern s32 fn_802BAA68(s32, void *);
extern void initObjectFileEntry(void *);
extern void *destroyObjectWithChildren(void *, s32);
extern void *destroyObjectWithHandle(void *, int);
extern int destroyObjectSimple(int, int);
extern f32 lbl_80561984;
extern int getCurrentIdentSlot();
typedef struct { s32 w[12]; } Blk8016C768;
// A fixed array of same-sized entries, built by initObjectFileList/fn_8016C768: the
// entries come from operatorNewArray(count * entrySize + 0x10) and the runtime's
// array constructor constructNewArray, which returns the first entry (0x10 past the
// array header it keeps there).  data/data2 both hold that pointer, count is
// how many entries there are and index is the next entry to hand out;
// nextObjectFileEntry/appendRingSetEntry return entry index and advance it, getObjectFileListCount reads
// the index back as how many entries were filled in.
typedef struct { s32 data; s32 index; s32 count; s32 data2; } List8016C768;
#pragma cplusplus on
class UiLayout8016 { public: virtual void d0(); virtual void *lookup(const void *); virtual void d4(); virtual void *lookupDraw(const void *); };
#pragma cplusplus reset
typedef struct UiDraw8016 { u32 unk; f32 x, y, z, width, height; u32 color; } UiDraw8016;
typedef struct UiText8016 { u32 unk; f32 x, y, z, width, height; u32 color; u32 extra; } UiText8016;
#define VT(obj, off) (*(void ***)(obj))[(off) / 4]
#define VFN(obj, off, ret, args) ((ret (*) args)VT(obj, off))
extern int stricmp(const char *, const char *);
extern int strcmp(const char *, const char *);
extern char lbl_8055A228, lbl_8055A230, lbl_8055A238, lbl_8055A240;
extern s32 mrModelCreateFromPath();
/* Bring one of the controller's sound effects back to full scale: the 1.0f at
 * +8 (one of the two scales initSoundBase initialises a sound object with) and
 * the "changed" byte at +0x4D that makes the sound library pick it up. */
static inline void SetNodeF8(void *node) {
    if (node != 0) {
        f32 value = lbl_80561984;
        if (value != *(f32 *)((u8 *)node + 8)) {
            *(u8 *)((u8 *)node + 0x4D) = 1;
            *(f32 *)((u8 *)node + 8) = value;
        }
    }
}
#pragma cplusplus on
extern "C" void releaseValueFile(s32);
class TObj4C {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual int d7();
          virtual int d8(); virtual int d9(); virtual void d10(); virtual void d11();
    virtual f32 d12(); virtual void d13(); virtual f32 d14(); virtual void d15();
    virtual void d16();
    virtual void v4C();
};
#pragma cplusplus reset
/* fn_80128668 frees a C++ "new" object through MemFreeRing(ptr, 3).  It is used
   by hundreds of units, too many to rename, so it is aliased here. */
#define freeNewObject fn_80128668
/* Registered deleting destructor of the global model-entry container at
   sModelGlobalState+0x60 (its sibling destroyModelRecordContainer does the same for the model-record
   container at +0x38): release the owned array of 0x2C-byte entries through its
   element destructor releaseModelEntryElement, clear the container fields, and
   free the container itself when deleteFlag > 0. */
void *destroyModelEntryContainer(void *container, s32 deleteFlag) {
    if (container != 0) {
        s32 entryArray = *(s32 *)((u8 *)container + 0x10);
        if (entryArray != 0) {
            ((s32 (*)(s32, void *))freeArrayWithCallback)(entryArray, releaseModelEntryElement);
            *(s32 *)((u8 *)container + 0x10) = 0;
            *(s32 *)((u8 *)container + 0x14) = 0;
            *(s32 *)container = 0;
            *((s32 *)container + 1) = 0;
            *((s32 *)container + 2) = 0;
        }
        if (container != 0) {
            *(s32 *)container = 0;
            *((s32 *)container + 1) = 0;
            *((s32 *)container + 2) = 0;
        }
        if (deleteFlag > 0) freeNewObject(container);
    }
    return container;
}

extern void releaseModelRecordElement(void *);
// Global container object (sModelGlobalState+0x28): owns a dynamic array of elements.
typedef struct {
    void *data;   // 0x0
    s32 count;    // 0x4
    s32 limit;    // 0x8
    s32 pad0c;    // 0xc
    void *array;  // 0x10 owned array of elements
    s32 cap;      // 0x14
} ObjArray;
/* Registered deleting destructor for the global model-record container at
   sModelGlobalState+0x28: release its owned array through releaseModelRecordElement via
   the runtime array-delete freeArrayWithCallback, clear the container fields, and
   free the container itself when deleteFlag > 0. */
void *destroyModelRecordContainer(void *container, s32 deleteFlag) {
    if (container != 0) {
        ObjArray *obj = (ObjArray *)container;
        s32 ownedArray = (s32)obj->array;
        if (ownedArray != 0) {
            ((s32 (*)(s32, void *))freeArrayWithCallback)(ownedArray, releaseModelRecordElement);
            obj->array = 0;
            obj->cap = 0;
            obj->data = 0;
            obj->count = 0;
            obj->limit = 0;
        }
        if (container != 0) {
            obj->data = 0;
            obj->count = 0;
            obj->limit = 0;
        }
        if (deleteFlag > 0) freeNewObject(container);
    }
    return container;
}

extern void destroyModelInstanceElement(void *);
/* Registered global-object destructor for the model-instance pool at sModelGlobalState+0x10
   (gModelEntryPool): release its owned array of 0x28-byte entries through the element
   destructor destroyModelInstanceElement, clear the pool fields, and free the pool
   itself when deleteFlag > 0. */
void *destroyModelInstancePool(void *arg0, s32 deleteFlag) {
    if (arg0 != 0) {
        ObjArray *pool = (ObjArray *)arg0;
        s32 entryArray = (s32)pool->array;
        if (entryArray != 0) {
            ((s32 (*)(s32, void *))freeArrayWithCallback)(entryArray, destroyModelInstanceElement);
            pool->array = 0;
            pool->cap = 0;
            pool->data = 0;
            pool->count = 0;
            pool->limit = 0;
        }
        if (arg0 != 0) {
            pool->data = 0;
            pool->count = 0;
            pool->limit = 0;
        }
        if (deleteFlag > 0) fn_80128668(arg0);
    }
    return arg0;
}

#pragma cplusplus on
extern "C" s32 strlen(const char *);
extern "C" void formatGroupedInt(void *, s32, s32);
extern "C" void formatTime(void *, s32, s32, f32);
extern "C" void initLocalizedMessage(void *, void *);
extern "C" void resolveLocalizedMessage();
extern "C" void startArtAnim(s32, s32);
extern "C" void pauseArtAnim(s32, s32);
extern "C" void resumeArtAnim(s32, s32);
extern "C" void advanceAnimPlayer(s32);
extern "C" u8 *__AXGetStackHead(void);
extern "C" u8 lbl_8055A208;               /* "%d" */
extern "C" u8 lbl_8055A20C, lbl_8055A210; /* "" and "-" */
extern "C" u32 cacheGeneration;              /* message table stamp */
extern "C" u8 lbl_8055E374;               /* the time-bonus caption key has been cached */
extern "C" f32 sCurrentGameTime, lbl_80561984, lbl_80561988; /* game time, 1.0f (count-up length), 0.5f */
extern "C" f64 lbl_80561990;              /* 4503599627370496.0: float->int conversion bias */
extern "C" u8 lbl_8043036C[];             /* the CachedMessage8016B964 holding the caption */

/* A Sound object (created by createSoundObject). Its update (Sound3D_update) acts on the
   request flags below and keeps +0x19 set while the sound is running, so callers
   ask for a sound by testing +0x19 and then setting +0x49. */
typedef struct Sound8016B964 {
    char pad19[0x19];
    unsigned char active;     /* +0x19: kept set while the sound is running */
    char pad1A[0x49 - 0x1A];
    unsigned char play;       /* +0x49: play request, cleared by the update */
    unsigned char stop;       /* +0x4A: stop request */
    unsigned char loop;       /* +0x4B: play mode: loop rather than play once */
    unsigned char stopOnce;   /* +0x4C: stop when the current play ends */
} Sound8016B964;

/* A message key with the text it resolved to, cached until the message table
   changes (cacheGeneration): initLocalizedMessage stores the key, resolveLocalizedMessage resolves it
   and stamps the current table, getLocalizedText looks a key up. */
typedef struct CachedMessage8016B964 {
    const char *key;          /* +0x00 */
    char *text;               /* +0x04 */
    unsigned int tag;         /* +0x08: the table stamp, ~it while unresolved */
} CachedMessage8016B964;

/* One round's results state, carried at +0xAC of the "ringchalmaster" object and
   laid out exactly like the crush-mode CrushRoundState (updateCrushRoundResults).  The ten
   text cells are the results overlay's fields; updateRingChallengeResults refills them. */
typedef struct CrushRoundState8016B964 {
    int state;                    /* +0x00: 0 idle, 1 running, 2 ended, 4 scored */
    float time;                   /* +0x04: game time the round began */
    unsigned char active;         /* +0x08 */
    unsigned char flag9;          /* +0x09: resume the results animation */
    char padA[2];
    void **animPlayer;            /* +0x0C: DSA player holding the round's cues */
    unsigned char flag10;         /* +0x10: hide the time-bonus text */
    char pad11[3];
    Sound8016B964 *sound14; Sound8016B964 *sound18; Sound8016B964 *sound1C;
    unsigned char flag20;         /* +0x20: the +0x1C sound has been asked for */
    char pad21[3];
    Sound8016B964 *sound24; Sound8016B964 *sound28; Sound8016B964 *sound2C;
    char bonusText[0x14];         /* +0x30: bonus score, comma grouped */
    char countText[0x14];         /* +0x44: time bonus counting up, "%d" */
    char captionText[0x14];       /* +0x58: ResultsOverlay:TIME_BONUS_CAPS */
    char totalText[0x14];         /* +0x6C: total score, comma grouped */
    char rankText[0xA];           /* +0x80: grade letter, "-" when unranked */
    char scoreText[0x14];         /* +0x8A: score without the time bonus */
    char timeText[0x14];          /* +0x9E: time bonus left, as a clock */
    char textB2[0x14];            /* +0xB2 */
    char textC6[0x14];            /* +0xC6 */
    char textDA[0x14];            /* +0xDA: non-empty picks sound2C over sound28 */
    char padEE[6];
    int animIndex;                /* +0xF4: the round's cue in the animation player */
    int counters[4];              /* +0xF8: cue flags: abort, step, pause, finish */
} CrushRoundState8016B964;
#pragma scheduling invalid_target
/* Refill the ring-challenge results overlay's text cells (bonus, counting time bonus, caption, totals and grade) and step the round's animation/sound state machine. */ extern "C" void updateRingChallengeResults(CrushRoundState8016B964 *round, s32 totalScore, s32 bonusScore, s32 timeBonus) {
    /* Refills the results overlay's text cells (bonus, the time bonus counting up,
       its caption, total, score without the time bonus, time left and the grade)
       and steps the round's animation and sound state machine.  Same shape as the
       crush-mode twin updateCrushRoundResults, for the round state carried at +0xAC here. */
    f32 startTime, gameTime, sinceStart, elapsed, progress;
    s32 left, counted, state;
    u8 byte;
    /* the five text copies below each walk their own cursor */
    u8 *emptySrc;
    int timeRoom;
    u8 *timeDst;
    u8 *emptySrc2;
    int captionRoom;
    u8 *captionDst;
    u8 *captionMsg;
    int captionRoom2;
    u8 *captionDst2;
    u8 *rankText;
    int rankRoom;
    u8 *rankDst;
    u8 *dashSrc;
    int dashRoom;
    u8 *dashDst;

    if (round->animPlayer == 0) return;
    ((void (*)(void *, s32))formatGroupedInt)(round->bonusText, 0x14);
    /* Count the time bonus up from zero over the second after the round began;
       what is still to be added shows as a clock beside it. */
    left = timeBonus;
    counted = 0;
    if (timeBonus != 0) {
        startTime = round->time;
        if (startTime > sZeroScale) {
            gameTime = sCurrentGameTime;
            progress = lbl_80561984;
            sinceStart = gameTime - startTime;
            elapsed = sinceStart - sZeroScale;
            elapsed = elapsed / progress;
            progress = (progress < elapsed) ? progress : elapsed;
            progress = (progress > sZeroScale) ? progress : sZeroScale;
            counted = (s32)(sZeroScale + (progress * ((lbl_80561988 + (f32)timeBonus) - sZeroScale)));
            left = timeBonus - counted;
        }
    }
    ((void (*)(void *, s32, const void *, ...))boundedSprintf)(round->countText, 0x14, &lbl_8055A208, counted);
    if ((s8)lbl_8055E374 == 0) {
        initLocalizedMessage(lbl_8043036C, gRingChallengeStrings);
        lbl_8055E374 = 1;
    }
    if (round->flag10 != 0) {
        /* time bonus hidden: blank the clock and the caption */
        timeDst = (u8 *)round->timeText; emptySrc = &lbl_8055A20C; timeRoom = 0x14;
        goto clearTime;
        for (;;) {
            if (--timeRoom <= 0) { timeDst[-1] = 0; break; }
        clearTime:
            byte = *emptySrc++;
            *timeDst++ = byte;
            if ((s8)byte == 0) break;
        }
        captionDst = (u8 *)round->captionText; emptySrc2 = &lbl_8055A20C; captionRoom = 0x14;
        goto clearCaption;
        for (;;) {
            if (--captionRoom <= 0) { captionDst[-1] = 0; break; }
        clearCaption:
            byte = *emptySrc2++;
            *captionDst++ = byte;
            if ((s8)byte == 0) break;
        }
    } else {
        formatTime(round->timeText, 0x14, 2, (f32)left);
        /* the caption is the text a message key resolved to, re-resolved when the
           message table changed under the cache */
        if (((CachedMessage8016B964 *)lbl_8043036C)->tag != cacheGeneration) ((void (*)(void *))resolveLocalizedMessage)(lbl_8043036C);
        captionMsg = (u8 *)((CachedMessage8016B964 *)lbl_8043036C)->text;
        captionDst2 = (u8 *)round->captionText; captionRoom2 = 0x14;
        goto copyCaption;
        for (;;) {
            if (--captionRoom2 <= 0) { captionDst2[-1] = 0; break; }
        copyCaption:
            byte = *captionMsg++;
            *captionDst2++ = byte;
            if ((s8)byte == 0) break;
        }
    }
    formatGroupedInt(round->totalText, 0x14, totalScore);
    formatGroupedInt(round->scoreText, 0x14, totalScore - timeBonus);
    if (getGradeRank(totalScore) != -1) {
        /* the grade for this score, as the ranking helper left it */
        rankText = __AXGetStackHead();
        rankDst = (u8 *)round->rankText; rankRoom = 0xA;
        goto copyRank;
        for (;;) {
            if (--rankRoom <= 0) { rankDst[-1] = 0; break; }
        copyRank:
            byte = *rankText++;
            *rankDst++ = byte;
            if ((s8)byte == 0) break;
        }
    } else {
        dashDst = (u8 *)round->rankText; dashSrc = &lbl_8055A210; dashRoom = 0xA;
        goto noRank;
        for (;;) {
            if (--dashRoom <= 0) { dashDst[-1] = 0; break; }
        noRank:
            byte = *dashSrc++;
            *dashDst++ = byte;
            if ((s8)byte == 0) break;
        }
    }
    if (round->counters[0] != 0) round->active = 0;
    state = round->state;
    switch (state) {
    case 4:
        break;
    case 0:
        /* start the round's cue, ask for the jingle that fits the result, and
           for the time-bonus jingle only when there was one to count up */
        startArtAnim((s32)round->animPlayer, round->animIndex);
        if (strlen(round->textDA) != 0) {
            Sound8016B964 *sound = round->sound2C;
            if (sound != 0 && sound->active == 0) {
                sound->play = 1; sound->loop = 0; sound->stop = 0;
            }
        } else {
            Sound8016B964 *sound = round->sound28;
            if (sound != 0 && sound->active == 0) {
                sound->play = 1; sound->loop = 0; sound->stop = 0;
            }
        }
        if (timeBonus > 0) {
            Sound8016B964 *sound = round->sound14;
            if (sound != 0) { sound->play = 1; sound->loop = 0; sound->stop = 0; }
        } else {
            Sound8016B964 *sound = round->sound18;
            if (sound != 0) { sound->play = 1; sound->loop = 0; sound->stop = 0; }
        }
        round->state = 1;
        break;
    case 1:
        if (round->counters[1] != 0 && round->time < sZeroScale)
            round->time = sCurrentGameTime;
        if (round->counters[1] == 2 && round->flag20 == 0) {
            Sound8016B964 *sound = round->sound1C; round->flag20 = 1;
            if (sound != 0) { sound->play = 1; sound->loop = 0; sound->stop = 0; }
        }
        if (round->counters[2] != 0) {
            pauseArtAnim((s32)round->animPlayer, round->animIndex); round->state = 2;
        }
        break;
    case 2:
        if (round->flag9 != 0) {
            resumeArtAnim((s32)round->animPlayer, round->animIndex);
            Sound8016B964 *sound = round->sound24;
            if (sound != 0) { sound->play = 1; sound->loop = 0; sound->stop = 0; }
            round->state = 3;
        }
        break;
    case 3:
        if (round->counters[3] != 0) {
            pauseArtAnim((s32)round->animPlayer, round->animIndex); round->state = 4;
        }
        break;
    }
    advanceAnimPlayer((s32)round->animPlayer);
}
#pragma scheduling on

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
extern "C" void *createRingChallengeMaster(void *setup) {
    /* Build the 0x1B4-byte RingChallengeMaster singleton (gRingChallengeMaster): allocate
     * it, install its vtable and sub-objects, add one "playerdata" entry per slot
     * in setup's count, then initialize the region/difficulty fields and the
     * "chal_prerace.sfx" sound. */
    u8 *master = (u8 *)operatorNew(0x1B4, gRingChallengeStrings + 0x20); /* "ringchalmaster" */
    char *strings = gRingChallengeStrings;
    if (master != 0) {
        installBaseVtable((void **)master);
        *(void **)master = gRingChallengeMasterVtbl;  /* the master class's own vtable */
        initInlineItemList(master + 4);   /* playerdata list, inline storage at +0x10 */
        constructRingSetController(master + 0x30);
        initRingChallengeRoundState(master + 0xAC);
        gRingChallengeMaster = (s32)master;
        resetPtrVecCount(master + 4);
        for (s32 entryIndex = 0; entryIndex < *(s32 *)((u8 *)setup + 0x3E0); entryIndex++) {
            void *newEntry = (void *)operatorNew(0x10, strings + 0x30); /* "playerdata" */
            if (newEntry != 0) newEntry = initPlayerdataEntry(newEntry, entryIndex);
            void *entry = newEntry;
            appendToPtrVec(master + 4, &entry);
        }
        registerSceneObjects();
        loadRingSetConfig(master + 0x30);
        *(s32 *)(master + 0x98) = 0;
        *(u8 *)(master + 0x9C) = 1;
        *(f32 *)(master + 0xA0) = -100.0f;
        *(s32 *)(master + 0xA4) = createSoundObject(strings + 0x3C, 1); /* "chal_prerace.sfx" */
        *(u8 *)(master + 0xA8) = 0;
    }
    return master;
}

#pragma cplusplus on
#pragma cplusplus reset
#pragma scheduling on
#pragma cplusplus on
/* Destroys the ring-challenge controller, releasing its sounds, lists, art set and obstacle table, then unlinking and optionally freeing it. */ extern "C" void *destroyRingChallengeController(void *controller, s32 shouldFree) {
    /* The seven sounds the controller owns all answer to this: destroy(flag),
     * their vtable's first slot (+8), frees the sound when flag > 0. */
    class Sound { public: virtual void destroy(int); };
    /* The ring-challenge controller constructRingSetController builds at +0x30 of the
     * RingChallengeMaster (gRingChallengeMaster); only the fields used here. */
    struct Controller {
        /* 0x00 */ void *unk_00;
        /* 0x04 */ void *vtable;         /* gRingChallengeControllerVtbl */
        /* 0x08 */ u8 pad_08[0x0C];
        /* 0x14 */ void *obstacleTable;  /* "race.res/obstacle.val" */
        /* 0x18 */ void *ringSetList;    /* { entries, count, flag, objects } */
        /* 0x1C */ void *gemList;        /* the same shape */
        /* 0x20 */ void *gemArtSet;      /* "mapgems.art" */
        /* 0x24 */ u8 pad_24[0x28];
        /* 0x4C */ Sound *sfxRingHit;    /* "ringhit.sfx" */
        /* 0x50 */ Sound *sfxCheerHit;   /* "cheerhit.sfx" */
        /* 0x54 */ Sound *sfxLongCheer;  /* "longcheer.sfx" */
        /* 0x58 */ Sound *sfxRingTally;  /* "rctally.sfx" */
        /* 0x5C */ Sound *sfxMissFlag;   /* "missflag.sfx" */
        /* 0x60 */ Sound *sfxLevelUp;    /* "levelup.sfx" */
        /* 0x64 */ Sound *sfxFail;       /* "rcfail.sfx" */
    };
    Sound *sound;
    void *list;
    register void *object = controller;
    register s32 freeFlag = shouldFree;
    Controller *self = (Controller *)object;

    /* Destructor of the ring-challenge controller (vtable gRingChallengeControllerVtbl, third
     * slot): gives back the "mapgems.art" set, destroys the seven sound effects,
     * frees the ring-set and gem lists -- the ring-set list's per-set objects
     * first running their destructor destroyObjectWithChildren -- releases the obstacle table,
     * unlinks the object from the dispatch list and, with freeFlag > 0, frees
     * the object itself. */
    if (object != 0) {
        self->vtable = gRingChallengeControllerVtbl; /* back to this class's own vtable */
        /* releaseArtSet only reads the set; the vtable rides along in r4. */
        releaseArtSet(self->gemArtSet, gRingChallengeControllerVtbl);
        sound = self->sfxRingHit;
        if (sound != 0) { if (sound != 0) sound->destroy(1); }
        sound = self->sfxLongCheer;
        if (sound != 0) { if (sound != 0) sound->destroy(1); }
        sound = self->sfxRingTally;
        if (sound != 0) { if (sound != 0) sound->destroy(1); }
        sound = self->sfxCheerHit;
        if (sound != 0) { if (sound != 0) sound->destroy(1); }
        sound = self->sfxMissFlag;
        if (sound != 0) { if (sound != 0) sound->destroy(1); }
        sound = self->sfxLevelUp;
        if (sound != 0) { if (sound != 0) sound->destroy(1); }
        sound = self->sfxFail;
        if (sound != 0) { if (sound != 0) sound->destroy(1); }
        /* the ring-set list: destroy its per-set objects, then the record */
        list = self->ringSetList;
        if (list != 0) {
            ((s32 (*)(s32, void *))freeArrayWithCallback)(*(s32 *)((u8 *)list + 0xC), destroyObjectWithChildren);
            if (list != 0) { /* entries, count and flag of the record */
                *(s32 *)list = 0;
                *((s32 *)list + 1) = 0;
                *((s32 *)list + 2) = 0;
            }
            fn_80128668(list);
        }
        /* the gem list, whose array is freed without element destructors */
        list = self->gemList;
        if (list != 0) {
            freeNewArrayBlock(*(s32 *)((u8 *)list + 0xC));
            if (list != 0) {
                *(s32 *)list = 0;
                *((s32 *)list + 1) = 0;
                *((s32 *)list + 2) = 0;
            }
            fn_80128668(list);
        }
        /* the original tests the field's address, which is never null */
        if ((u32)object + 0x14 != 0) releaseValueFile((s32)self->obstacleTable);
        unlinkAndFreeNode(object, 0); /* unlink from the dispatch list, keep the memory */
        if (freeFlag > 0) fn_80128668(object);
    }
    return object;
}
#pragma cplusplus reset
#pragma scheduling on

#pragma scheduling on
#pragma pop

#pragma cplusplus reset

void *destroyObjectWithChildren(void *object, s32 freeSelf) {
    void *firstChild;
    void *secondChild;

    /* Destroy this object and its two owned children when initialized, optionally freeing itself. */
    if (object != 0) {
        if (*((u8 *)object + 8) != 0) {
            firstChild = *(void **)object;
            *((u8 *)object + 8) = 0;
            if (firstChild != 0) {
                ((s32 (*)(s32, void *))freeArrayWithCallback)(*(s32 *)((u8 *)firstChild + 0xC), destroyObjectWithHandle);
                if (firstChild != 0) {
                    *(s32 *)firstChild = 0;
                    *((s32 *)firstChild + 1) = 0;
                    *((s32 *)firstChild + 2) = 0;
                }
                fn_80128668(firstChild);
            }
            secondChild = *((void **)object + 1);
            *(void **)object = 0;
            if (secondChild != 0) {
                ((s32 (*)(s32, void *))freeArrayWithCallback)(*(s32 *)((u8 *)secondChild + 0xC), destroyObjectSimple);
                if (secondChild != 0) {
                    *(s32 *)secondChild = 0;
                    *((s32 *)secondChild + 1) = 0;
                    *((s32 *)secondChild + 2) = 0;
                }
                fn_80128668(secondChild);
            }
            *((void **)object + 1) = 0;
        }
        if (freeSelf > 0) fn_80128668(object);
    }
    return object;
}

/* CodeWarrior deleting-destructor helper: free object via Mem_freeObject (fn_80128668)
   when deleteFlag > 0, then return object. */
/* CodeWarrior deleting-destructor helper: free the object via the C++ deallocator (MemFreeRing source 3) when the delete flag is positive, then return it. */ int destroyObjectSimple(int object, int deleteFlag) {
    if (object != 0 && deleteFlag > 0) { fn_80128668((void *)object); }
    return object;
}

/* Destroys the object: if active, releases its handle and resets fields, then optionally frees it. */
void *destroyObjectWithHandle(void *object, int deleteFlag) {
    if (object != 0) {
        if (*((unsigned char *)object + 16) != 0) {
            int modelHandle = *(int *)object;
            *((unsigned char *)object + 16) = 0;
            if (modelHandle != -1) {
                MRModel_ReleaseModel(modelHandle);
                *(int *)object = -1;
            }
            ((int *)object)[1] = 0;
            ((int *)object)[2] = 0;
        }
        if (deleteFlag > 0) fn_80128668(object);
    }
    return object;
}

#pragma push
#pragma cplusplus on
#pragma processor 750
#pragma use_lmw_stmw off
/* Load the ring challenge's ring-set config from the track's config: the time limit,
   the object file list, each ring set's value file, then an empty ring-set entry array. */
extern "C" void loadRingSetConfig(void *master) {
    class Config {
    public:
        virtual void s8();
        virtual int has(const char *);
        virtual void s10();
        virtual void enter(const char *);
        virtual void s18();
        virtual void s1C();
        virtual void s20();
        virtual f32 getF(const char *);
    };
    class ValueFile {
    public:
        virtual void s8();
        virtual void *get(s32);
    };
    struct RingSetDefaults { u8 used; s32 index; f32 valueA; f32 valueC; };
    s32 setIndex;
    const char *strings = gRingChallengeStrings;
    char dataName[0x28];
    void *value;
    ValueFile *valueFile;
    void *object;
    Config *config;
    config = *(Config **)((u8 *)getTrackRootObject() + 0x20);
    if (config->has(strings + 0x50)) { /* "time_limit" */
        setRingChallengeTimeLimit((u8 *)master + 8, config->getF(strings + 0x50));
    } else {
        setRingChallengeTimeLimit((u8 *)master + 8, 120.0f);
    }
    boundedSprintf(dataName, 0x1E, strings + 0x5C);
    object = (void *)operatorNew(0x10, strings + 0x6C);
    if (object) {
        object = initObjectFileList(object, countObjectFileEntries(master, config), (s32)(strings + 0x80));
    }
    *(void **)((u8 *)master + 0x18) = object; /* the master's object file list */
    while (config->has(dataName)) {
        config->enter(dataName);
        valueFile = (ValueFile *)getQuietValueFile();
        if (valueFile) {
            setIndex = 0;
            goto get;
            do {
                register u8 *temp;
                temp = (u8 *)master;
                fn_8016C768((void *)nextObjectFileEntry(*(void **)(temp + 0x18)), value, temp + 0x14);
                setIndex++;
get:
                value = valueFile->get(setIndex);
            } while (value);
            releaseValueFile((s32)valueFile);
        } else {
            Abend_Log(strings + 0x90, dataName);
            return;
        }
        *(s32 *)((u8 *)master + 0x3C) = *(s32 *)((u8 *)master + 0x3C) + 1;
        boundedSprintf(dataName, 0x1E, strings + 0xD8, *(s32 *)((u8 *)master + 0x3C));
    }
    *(s32 *)((u8 *)master + 0x3C) = getObjectFileListCount(*(void **)((u8 *)master + 0x18));
    *(s32 *)((u8 *)master + 0x38) = ((s32 (*)(void *))countAvailableRingSets)(master);
    object = (void *)operatorNew(0x10, strings + 0xE8);
    if (object) {
        object = initRingSetEntryArray(object, *(s32 *)((u8 *)master + 0x38), (int)(strings + 0xE8));
    }
    *(void **)((u8 *)master + 0x1C) = object; /* the master's ring-set entry array */
    {
        for (setIndex = 0; setIndex < *(s32 *)((u8 *)master + 0x38); setIndex++) {
            register RingSetDefaults entry;
            entry.used = 0;
            entry.index = -1;
            entry.valueA = -100.0f;
            entry.valueC = -100.0f;
            appendRingSetEntry(*(void **)((u8 *)master + 0x1C), &entry);
        }
    }
}
#pragma pop

#pragma ppc_psq_save on
void appendRingSetEntry(void *entries, void * __restrict entry) {
    struct RingSetEntry {
        u8 used;
        s32 index;
        f32 valueA;
        f32 valueC;
    };
    struct RingSetEntryArray {
        struct RingSetEntry *data;
        s32 count;
    };
    struct RingSetEntryArray *array = (struct RingSetEntryArray *)entries;
    struct RingSetEntry *dst = &array->data[array->count++];
    dst->used = ((struct RingSetEntry *)entry)->used;
    dst->index = ((struct RingSetEntry *)entry)->index;
    dst->valueA = ((struct RingSetEntry *)entry)->valueA;
    dst->valueC = ((struct RingSetEntry *)entry)->valueC;
}
/* Initializes a 16-byte-entry array container: allocates storage for entryCount
 * entries, sets the buffer/capacity pointers and count, clears the size, and
 * returns the container. */
/* Allocates and sets up a ring-set entry array container holding entryCount 16-byte entries. */ void *initRingSetEntryArray(void *container, int entryCount, int allocTag) {
    int buffer = operatorNewArray(entryCount * 16, allocTag);
    ((int *)container)[0] = buffer;
    ((int *)container)[3] = buffer;
    ((int *)container)[2] = entryCount;
    ((int *)container)[1] = 0;
    return container;
}

#pragma cplusplus on
extern "C" void *getTrackRootObject(void);
extern "C" void *getDifficultySettingString(const char *);
extern "C" void *getQuietValueFile(void);
extern "C" void boundedSprintf(void *, s32, const char *, ...);
extern "C" int strcmp(const char *, const char *);
extern "C" char *strstr(const char *, const char *);
extern "C" char lbl_803307C8[];
extern "C" char lbl_803307D8[];
extern "C" __declspec(section ".sdata") char lbl_8055A218[];
extern "C" __declspec(section ".sdata") char lbl_8055A220[];
extern "C" s32 countAvailableRingSets(void) {
    #pragma use_lmw_stmw off
    #pragma scheduling invalid_target
    struct Manager {
        virtual void m0();
        virtual void *probe(void *);
        virtual void m2();
        virtual void release(void *);
    };
    struct SourceList {
        virtual void m0();
        virtual void *at(s32);
    };
    struct Entry {
        virtual const char *name();
        virtual void m1();
        virtual void m2();
        virtual const char *search(const char *);
    };
    /* Count consecutive ring sets (set_0_, set_1_, ...) whose "name" field appears in a parsed ring_set source.
     * Walk set indices from zero, stopping at the first one with no matching entry. */
    Manager *manager = *(Manager **)((char *)getTrackRootObject() + 0x20);
    void *difficultyValue = getDifficultySettingString(lbl_803307C8);
    s32 ringSetCount = 0;
    char setPrefix[0x1E];
    if (manager->probe(difficultyValue) != 0) {
        s32 found;
        SourceList *sourceList;
        manager->release(difficultyValue);
        sourceList = (SourceList *)getQuietValueFile();
        if (sourceList != 0) {
            for (;;) {
                s32 entryIndex;
                found = 0;
                boundedSprintf(setPrefix, 0x1E, lbl_8055A218, ringSetCount);
                for (entryIndex = 0; sourceList->at(entryIndex) != 0; entryIndex++) {
                    if (strcmp(((Entry *)sourceList->at(entryIndex))->name(), lbl_803307D8) == 0 &&
                        strstr(((Entry *)sourceList->at(entryIndex))->search(lbl_8055A220), setPrefix) != 0) {
                        found = 1;
                        ringSetCount++;
                        break;
                    }
                }
                if (found == 0) {
                    break;
                }
            }
            releaseValueFile((s32)sourceList);
        }
    }
    return ringSetCount;
}
#pragma cplusplus reset

/* Return a List8016C768's filled-entry count: `index`, the s32 at +0x4. */
/* Return an object-file list's filled-entry count: the index at +0x4. */ int getObjectFileListCount(void *list) { return ((int *)list)[1]; }

void constructMarkerEntryDefaults(void *);
void constructObjectEntryDefaults(void *);
#pragma cplusplus off
#pragma cplusplus on
extern "C" void constructMarkerEntryDefaults(void *);
extern "C" void constructObjectEntryDefaults(void *);
extern "C" s8 fn_8016C768(void *arg0, void *arg1, void *arg2) {
    struct Blk { struct { s32 m[9]; } a; struct { s32 v[3]; } b; };
    struct Item {
        virtual const char *name();
        virtual void m1();
        virtual void m2();
        virtual const char *search(const char *);
        virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
        virtual f32 getf(const char *, f32);
        virtual void m9(); virtual void m10(); virtual void m11(); virtual void m12(); virtual void m13(); virtual void m14();
        virtual Blk getblk(const char *);
        virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19(); virtual void m20();
        virtual s32 check(const char *);
    };
    struct Doc {
        virtual const char *name();
        virtual Item *byIndex(s32);
        virtual void m2(); virtual void m3(); virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
        virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11(); virtual void m12(); virtual void m13();
        virtual void m14(); virtual void m15(); virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19();
        virtual void m20(); virtual void m21();
        virtual Item *at(s32);
    };
    char *str = gRingChallengeStrings;
    List8016C768 *list;
    list = (List8016C768 *)operatorNew(0x10, str + 0x114);
    if (list != 0) {
        s32 i;
        s32 count = 0;
        Item *obj;
        i = 0;
        while ((obj = ((Doc *)arg1)->at(i)) != 0) {
            if (stricmp(obj->name(), &lbl_8055A228) == 0) {
                if (stricmp(obj->search(&lbl_8055A230), str + 0x120) != 0) count++;
            }
            i++;
        }
        {
            s32 sz = count * 0x44;
            s32 mem = ((s32 (*)(s32, char *))operatorNewArray)(sz + 0x10, str + 0x12C);
            s32 r = ((s32 (*)(s32, void *, void *, s32, s32))constructNewArray)(mem, (void *)constructObjectEntryDefaults, (void *)destroyObjectWithHandle, 0x44, count);
            list->data = r;
            list->count = count;
            list->index = 0;
            list->data2 = r;
        }
    }
    ((List8016C768 **)arg0)[0] = list;
    list = (List8016C768 *)operatorNew(0x10, str + 0x13C);
    if (list != 0) {
        s32 i;
        s32 count = 0;
        Item *obj;
        i = 0;
        while ((obj = ((Doc *)arg1)->at(i)) != 0) {
            if (stricmp(obj->name(), &lbl_8055A228) == 0) {
                if (stricmp(obj->search(&lbl_8055A230), str + 0x120) == 0) count++;
            }
            i++;
        }
        {
            s32 sz = count * 0x38;
            s32 mem = ((s32 (*)(s32, char *))operatorNewArray)(sz + 0x10, str + 0x14C);
            s32 r = ((s32 (*)(s32, void *, void *, s32, s32))constructNewArray)(mem, (void *)constructMarkerEntryDefaults, (void *)destroyObjectSimple, 0x38, count);
            list->data = r;
            list->count = count;
            list->index = 0;
            list->data2 = r;
        }
    }
    ((List8016C768 **)arg0)[1] = list;
    u8 *e1;
    u8 *e2;
    Item *obj;
    s32 ok = 1;
    s32 idx = 0;
    while ((obj = ((Doc *)arg1)->at(idx)) != 0) {
        if (strcmp(obj->name(), &lbl_8055A228) == 0) {
            if (strcmp(obj->search(&lbl_8055A230), str + 0x120) != 0) {
                List8016C768 *l = ((List8016C768 **)arg0)[0];
                e1 = (u8 *)l->data + l->index++ * 0x44;
                const char *nm = obj->search(&lbl_8055A230);
                s32 j = 0;
                Item *c;
                s32 t;
                while ((c = (*(Doc **)arg2)->byIndex(j)) != 0) {
                    if (strcmp(c->name(), &lbl_8055A230) == 0 &&
                        strcmp(c->search(lbl_8055A220), nm) == 0) break;
                    j++;
                }
                if (c == 0) Abend_Panic(str + 0x160, nm);
                t = c->check(str + 0x180);
                if ((u32)(-t | t) >> 31) {
                    *(s32 *)(e1 + 0xC) = 0;
                    *(s32 *)(e1 + 8) = c->check(str + 0x180);
                } else if (strcmp(nm, str + 0x120) == 0) {
                    *(s32 *)(e1 + 0xC) = 2;
                } else {
                    *(s32 *)(e1 + 0xC) = 1;
                    *(s32 *)e1 = mrModelCreateFromPath((s32)c->search(&lbl_8055A238), 0, 0);
                }
                *(Blk *)(e1 + 0x14) = obj->getblk(str + 0x190);
                *(u8 *)(e1 + 0x10) = 1;
                if (*(u8 *)(e1 + 0x10) == 0) ok = 0;
            } else {
                if (strcmp(obj->search(&lbl_8055A230), str + 0x120) == 0) {
                    List8016C768 *l = ((List8016C768 **)arg0)[1];
                    e2 = (u8 *)l->data + l->index++ * 0x38;
                    if (strcmp(obj->search(&lbl_8055A230), str + 0x120) != 0)
                        Abend_Panic(str + 0x1A0);
                    *(Blk *)e2 = obj->getblk(str + 0x190);
                    *(f32 *)(e2 + 0x34) = obj->getf(&lbl_8055A240, 80.0f);
                    *(u8 *)(e2 + 0x31) = 1;
                    if (*(u8 *)(e2 + 0x31) == 0) ok = 0;
                }
            }
        }
        idx++;
    }
    *((u8 *)arg0 + 8) = ok;
    return ok;
}
#pragma cplusplus off
extern f32 sDefaultRadius;
#pragma scheduling invalid_target
/* Construct a 0x38-byte marker entry: clear the flags at +0x30/+0x31 and set the radius at +0x34 to the shared default (80.0). */ void constructMarkerEntryDefaults(void *entry) {
    /* Array-element constructor: clear the two flag bytes at +0x30/+0x31 and
       set the float at +0x34 to the shared default value (80.0). */
    f32 radius = sDefaultRadius;
    *(u8 *)((u8 *)entry + 0x30) = 0;
    *(u8 *)((u8 *)entry + 0x31) = 0;
    *(f32 *)((u8 *)entry + 0x34) = radius;
}
#pragma scheduling on
/* Construct defaults for a 0x44-byte ring-challenge object entry: id -1, zero counters, type field 3, loaded flag at +0x10 cleared (the loader in fn_8016C768 sets it to 1). */ void constructObjectEntryDefaults(void *entry) {
    // Array-element constructor: init a 0x44-byte record header -- id -1, two zero counters, a field of 3, and a cleared flag at +0x10.
    int zero = 0;
    int minusOne = -1;
    *((u8 *)entry + 0x10) = zero;
    ((int *)entry)[0] = minusOne;
    ((int *)entry)[1] = zero;
    ((int *)entry)[2] = zero;
    ((int *)entry)[3] = 3;
}

s32 nextObjectFileEntry(void *list) {
    /* Return the address of the next 0x14-byte "rc_object_files" array entry,
       advancing this fixed-array allocator's hand-out index. */
    s32 *base = (s32 *)((List8016C768 *)list)->data;
    s32 index = ((List8016C768 *)list)->index;
    ((List8016C768 *)list)->index = index + 1;
    return (s32)base + index * 0x14;
}

/* Builds an "rc_object_files" set: allocates count entries of 0x14 bytes behind
 * the runtime's 0x10-byte array header and has the array constructor
 * constructNewArray build each one with initObjectFileEntry (destroyObjectWithChildren is what takes an
 * entry apart again), then points the 0x10-byte container operatorNew just
 * allocated at them: data/data2 the entries, count how many there are and
 * index the next one nextObjectFileEntry hands out. */
/* Builds the fixed "object file" entry array: allocates count 0x14-byte entries behind the runtime's 0x10-byte array header, constructs each with initObjectFileEntry, and points the operatorNew container at them. */ void *initObjectFileList(void *container, s32 count, s32 allocName) {
    List8016C768 *list = (List8016C768 *)container;
    s32 entries;
    s32 size = count * 0x14;
    void *buffer = (void *)operatorNewArray(size + 0x10, allocName);
    entries = ((s32 (*)(void *, void *, void *, s32, s32))constructNewArray)(
        buffer, initObjectFileEntry, destroyObjectWithChildren, 0x14, count);
    list->data = entries;
    list->data2 = entries;
    list->count = count;
    list->index = 0;
    return container;
}

/* Initializes one 0x14-byte rc_object_files entry: clears the in-use flag at +0x8 and the three pointer/word fields so it owns no children. */ void initObjectFileEntry(void *entry) {
    /* Initialize a 0x14-byte "rc_object_files" entry: clear the in-use flag and the three pointer/word fields so it owns no children. */
    *(u8 *)((u8 *)entry + 8) = 0;
    *(s32 *)((u8 *)entry) = 0;
    *(s32 *)((u8 *)entry + 4) = 0;
    *(s32 *)((u8 *)entry + 0x10) = 0;
}

#pragma cplusplus on
extern "C" s32 countObjectFileEntries(void *unused, void *config) {
    /* Count the consecutive "object_file_N" entries (N = 0, 1, ...) the ring-set
       config object holds; loadRingSetConfig sizes its rc_object_files array with
       the result. Stops at the first number the config does not have. */
    struct Config {
        virtual void v0();
        virtual int has(const char *name);  /* vtable slot 0xC */
    };
    char nameBuffer[0x1E];
    s32 nameCount = 0;
    boundedSprintf(nameBuffer, 0x1E, sObjectFileName);
    while (((Config *)config)->has(nameBuffer) != 0) {
        nameCount++;
        boundedSprintf(nameBuffer, 0x1E, sObjectFileNumberedName, nameCount);
    }
    return nameCount;
}
#pragma cplusplus reset
/* Store a float field at +4 of the given object; callers use it to record the
 * "time_limit" read from the results config (see loadRingSetConfig). */
/* Stores the time-limit float at +4 of the ring challenge object (set from the results config in loadRingSetConfig, default 120s). */ void setRingChallengeTimeLimit(void *challenge, f32 timeLimit) {
    *(f32 *)((u8 *)challenge + 4) = timeLimit;
}

extern f32 sZeroScale;
extern char sObjectFileName[];
extern char sObjectFileNumberedName[];
/* Initialize one 16-byte ring-set entry: store its index, run the allocator
 * bookkeeping hook, reset its float value (sZeroScale is 0.0f) at +0xC,
 * then return the entry. */
/* Initialize one ring-set entry: store its index, run the allocator bookkeeping hook, reset its float value (sZeroScale, 0.0f) at +0xC, then return the entry. */ void *initPlayerdataEntry(void *entry, s32 index) {
    *(s32 *)((u8 *)entry + 4) = index;
    getCurrentIdentSlot();
    *(f32 *)((u8 *)entry + 0xC) = sZeroScale;
    return entry;
}

/* Clear a PtrVec: reset its element count to 0, keeping the backing storage. */
/* Clears a PtrVec's element count to 0, keeping its backing storage. */ void resetPtrVecCount(void *vec) {
    ((PtrVec *)vec)->count = 0;
}

/* Init the ring-challenge round results state: clear the anim/sound pointers and preset the ten overlay text cells to "000". */ void *initRingChallengeRoundState(void *round) {
    // Initialize/clear fields and several fixed-size byte regions of this object.
    register s32 fillChar = 0x30;
    register s32 charCount = 3;
    s32 zero = 0;
    *(s32 *)((u8 *)round + 0xC) = zero;
    *(s32 *)((u8 *)round + 0x14) = zero;
    *(s32 *)((u8 *)round + 0x18) = zero;
    *(s32 *)((u8 *)round + 0x1C) = zero;
    *(s32 *)((u8 *)round + 0x24) = zero;
    *(s32 *)((u8 *)round + 0x28) = zero;
    *(s32 *)((u8 *)round + 0x2C) = zero;
    memset((u8 *)round + 0x30, fillChar, charCount);
    *((u8 *)round + 0x33) = 0;
    memset((u8 *)round + 0x44, fillChar, charCount);
    *((u8 *)round + 0x47) = 0;
    memset((u8 *)round + 0x58, fillChar, charCount);
    *((u8 *)round + 0x5B) = 0;
    memset((u8 *)round + 0x6C, fillChar, charCount);
    *((u8 *)round + 0x6F) = 0;
    memset((u8 *)round + 0x80, fillChar, charCount);
    *((u8 *)round + 0x83) = 0;
    memset((u8 *)round + 0x8A, fillChar, charCount);
    *((u8 *)round + 0x8D) = 0;
    memset((u8 *)round + 0x9E, fillChar, charCount);
    *((u8 *)round + 0xA1) = 0;
    memset((u8 *)round + 0xB2, fillChar, charCount);
    *((u8 *)round + 0xB5) = 0;
    memset((u8 *)round + 0xC6, fillChar, charCount);
    *((u8 *)round + 0xC9) = 0;
    memset((u8 *)round + 0xDA, fillChar, charCount);
    *((u8 *)round + 0xDD) = 0;
    return round;
}

extern char gRingChallengeControllerVtbl[];
extern f32 lbl_80561984;
extern void pushTreeShadowNode(void *);
extern void *getValueFile(void *);
extern void *ArtSetGet(void *);
extern void *createSoundDash(void *, s32, s32, s32);
extern s32 getDifficultySceneType(void);
#pragma push
#pragma optimization_level 4
/* Construct the ring-set controller: install its vtable, load the obstacle table, gem art and challenge sounds, and initialise its ring/marker/difficulty state. */ void *constructRingSetController(void *controller) {
    /* Construct the ring-set controller the RingChallengeMaster (gRingChallengeMaster)
       carries at +0x30: link it as the current object of its kind, install its
       vtable, load the obstacle table, the gem art set and the seven sound
       effects the challenge plays, and start it with no ring sets, no pending
       map marker and the difficulty the game is currently on. */
    char *const base = gRingChallengeStrings; /* this module's strings */
    f32 zero;
    void *failSound;
    void *ringHitSound;
    pushTreeShadowNode(controller);                                  /* links it as the current one */
    *(void **)((u8 *)controller + 4) = gRingChallengeControllerVtbl;          /* the controller's vtable */
    *(void **)((u8 *)controller + 0x14) = getValueFile(base + 0x1E0);      /* "race.res/obstacle.val" */
    *(void **)((u8 *)controller + 0x20) = ArtSetGet(base + 0x1F8);      /* the "mapgems.art" set */
    *(void **)((u8 *)controller + 0x4C) = createSoundDash(base + 0x204, 1, 0, 0); /* "ringhit.sfx" */
    *(void **)((u8 *)controller + 0x50) = createSoundDash(base + 0x210, 1, 0, 0); /* "cheerhit.sfx" */
    *(void **)((u8 *)controller + 0x58) = createSoundDash(base + 0x220, 1, 0, 0); /* "rctally.sfx" */
    *(void **)((u8 *)controller + 0x54) = createSoundDash(base + 0x22C, 1, 0, 0); /* "longcheer.sfx" */
    *(void **)((u8 *)controller + 0x5C) = createSoundDash(base + 0x23C, 1, 0, 0); /* "missflag.sfx" */
    *(void **)((u8 *)controller + 0x60) = createSoundDash(base + 0x24C, 1, 0, 0); /* "levelup.sfx" */
    failSound = createSoundDash(base + 0x258, 1, 0, 0);              /* "rcfail.sfx" */
    ringHitSound = *(void **)((u8 *)controller + 0x4C);
    zero = 0.0f;
    *(void **)((u8 *)controller + 0x64) = failSound;
    *(s32 *)((u8 *)controller + 0x24) = -1;                    /* no map marker queued */
    *(u8 *)((u8 *)controller + 0x48) = 0;
    *(u8 *)((u8 *)controller + 0x49) = 0;
    *(u8 *)((u8 *)controller + 0x4A) = 1;
    *(f32 *)((u8 *)controller + 0x28) = zero;
    *(s32 *)((u8 *)controller + 0x38) = 0;
    *(s32 *)((u8 *)controller + 0x3C) = 0;                     /* no ring sets yet */
    SetNodeF8(ringHitSound);                                     /* the seven sounds start at full scale */
    SetNodeF8(*(void **)((u8 *)controller + 0x50));
    SetNodeF8(*(void **)((u8 *)controller + 0x58));
    SetNodeF8(*(void **)((u8 *)controller + 0x54));
    SetNodeF8(*(void **)((u8 *)controller + 0x5C));
    SetNodeF8(*(void **)((u8 *)controller + 0x60));
    SetNodeF8(*(void **)((u8 *)controller + 0x64));
    *(s32 *)((u8 *)controller + 0x40) = getDifficultySceneType();         /* the difficulty in use */
    return controller;
}
#pragma pop
/* Initialize an inline item list: items point at the +0xC storage, count (+0x4) = 0, capacity (+0x8) = 8. */ void initInlineItemList(void *inlineList) {
    /* Initialize a collection: point its items at the inline storage at +0xC,
     * set the element count (+0x4) to 0 and its capacity (+0x8) to 8. */
    *(u32 *)inlineList = (u32)inlineList + 0xC;
    *(u32 *)((u8 *)inlineList + 8) = 8;
    *(u32 *)((u8 *)inlineList + 4) = 0;
}

/* --- RingChallengeMaster (gRingChallengeMaster) -------------------------------------
 * 0x1B4-byte singleton built by createRingChallengeMaster under the heap name "ringchalmaster"
 * (gRingChallengeStrings + 0x20).  Its ring-set controller sub-object starts at +0x30
 * (constructed by constructRingSetController), so the fields below are that sub-object's
 * +0x18 .. +0x44; the same sub-object is what refreshRingSetMapMarker / resetRingSetModels /
 * activateSelectedRingSet / resetChallengeSetEntry are handed directly.
 *   +0x48  ring-set list: pointer to the array of 0x14-byte ring-set entries
 *   +0x50  map "mapgems.art" object the marker is drawn on
 *   +0x54  queue slot of the pending map marker, -1 when none (reserveMapMarkerSlot /
 *          releaseMapMarkerSlot reserve and release it)
 *   +0x5C  index of the selected ring set
 *   +0x6C  number of ring sets
 *   +0x74  difficulty selector: 0 = 5 rings, 1 = 10 rings, 2 = 15 rings
 * A ring-set entry (0x14 bytes) is { list of its 0x44-byte gems (+0), active
 * flag (+9), timer (+0xC, sCurrentGameTime == 0.0f), counter (+0x10, volatile) }.
 * The three name formats build the set's name, e.g. "set_3_10"; the last
 * string is the error for an out-of-range difficulty.
 */
#define RCM_SET_LIST(o)   (**(u8 ***)((u8 *)(o) + 0x48))
#define RCM_MAP_ART(o)    (*(s32 *)((u8 *)(o) + 0x50))
#define RCM_MAP_MARKER(o) (*(s32 *)((u8 *)(o) + 0x54))
#define RCM_SET_INDEX(o)  (*(s32 *)((u8 *)(o) + 0x5C))
#define RCM_SET_COUNT(o)  (*(s32 *)((u8 *)(o) + 0x6C))
#define RCM_DIFFICULTY(o) (*(s32 *)((u8 *)(o) + 0x74))
#define SET_FMT_5         (strings + 0x264) /* "set_%i_5" */
#define SET_FMT_10        (strings + 0x270) /* "set_%i_10" */
#define SET_FMT_15        (strings + 0x27C) /* "set_%i_15" */
#define SET_BAD_DIFFICULTY (strings + 0x288) /* "Unknown difficulty specification in Ring Challenge mode." */

/* The ring-set controller's gem lists.  Its +0x18 holds the ring-set list
 * { array of 0x14-byte ring-set entries (+0), number of sets (+4) }; each
 * entry's +0 is its gem list { array of 0x44-byte gems (+0), gem count (+4) }.
 * A gem record holds the object fn_802BAA68 built for it (+4), the handle that
 * object is built from (+8), a built flag (+0xC, 0 = not built yet) and the
 * transform data fn_802BAA68 reads (+0x14). */
#define RING_SETS(o)     (*(u8 **)((u8 *)(o) + 0x18))
#define LIST_DATA(l)     (*(u8 **)(l))
#define LIST_COUNT(l)    (*(s32 *)((u8 *)(l) + 4))
#define GEM_OBJECT(g)    (*(s32 *)((u8 *)(g) + 4))
#define GEM_HANDLE(g)    (*(s32 *)((u8 *)(g) + 8))
#define GEM_BUILT(g)     (*(s32 *)((u8 *)(g) + 0xC))
#define GEM_TRANSFORM(g) ((u8 *)(g) + 0x14)

/*
 * Select ring set `setIndex` for the Ring Challenge master (gRingChallengeMaster).
 * Marks the set active, zeroes its timer and releases every gem object it still
 * holds, resets the gems of its "set_<index>_<5|10|15>" set (activateModelEntry), then
 * drops the pending map marker and queues a new one for the set: reserveMapMarkerSlot
 * reserves a slot in the shared 16-entry marker queue and that slot is kept at
 * +0x54 so it can be released again.  Kind 0 is the only request the master
 * handles; any other kind does nothing.
 */
/* Select a ring set for the Ring Challenge master: mark it active, clear its timer and gems, reset its configured gem set, then release the old map marker and queue a new one. Only kind 0 is handled. */ void RingChallengeMaster_SelectSet(s32 unused, s32 kind, s32 setIndex) {
    char setName[0x20];   /* "set_%i_5" &c., for the gem-set reset */
    char markerName[0x20]; /* the same name, for the marker position lookup */
    register u8 *master = (u8 *)gRingChallengeMaster;
    register char *strings = gRingChallengeStrings;
    FloatPair8016A6B0 pos15, pos10, pos5;
    s32 difficulty;

    if (master != 0) {
        switch (kind) {
        case 0:
        RCM_SET_INDEX(master) = setIndex;
        if (setIndex < RCM_SET_COUNT(master)) {
            s32 gemIndex;
            u8 *ringSet;
            s32 gemByteOffset;
            ringSet = RCM_SET_LIST(master) + setIndex * 0x14; /* 0x14-byte set entry */
            ringSet[9] = 1;                    /* set is active */
            gemIndex = 0;
            *(f32 *)(ringSet + 0xC) = sCurrentGameTime; /* its timer back to 0.0f */
            gemByteOffset = 0;
            *(volatile s32 *)(ringSet + 0x10) = 0;  /* and its counter to 0 */
            while (gemIndex < *(s32 *)(*(u8 **)ringSet + 4)) { /* its gems */
                u8 *gemList = (u8 *)**(void ***)ringSet;
                void *gemRecord = *(void **)(gemList + gemByteOffset + 4);
                if (gemRecord != 0) {
                    setPooledObjectFlag(gemRecord, 1);       /* release the gem object */
                }
                gemByteOffset += 0x44;             /* 0x44 bytes per gem */
                gemIndex += 1;
            }
        }
        difficulty = RCM_DIFFICULTY(master);
        switch (difficulty) {
        case 0:
            boundedSprintf(setName, 0x1E, SET_FMT_5, RCM_SET_INDEX(master));
            break;
        case 1:
            boundedSprintf(setName, 0x1E, SET_FMT_10, RCM_SET_INDEX(master));
            break;
        case 2:
            boundedSprintf(setName, 0x1E, SET_FMT_15, RCM_SET_INDEX(master));
            break;
        default:
            Abend_Panic(SET_BAD_DIFFICULTY);
            break;
        }
        activateModelEntry(setName);                  /* reset that set's gems */
        if (RCM_MAP_MARKER(master) != -1) {
            if (RCM_MAP_MARKER(master) != -1) {
                releaseMapMarkerSlot(RCM_MAP_MARKER(master)); /* release the old marker */
                RCM_MAP_MARKER(master) = -1;
            }
        }
        difficulty = RCM_DIFFICULTY(master);
        switch (difficulty) {
        case 0:
            boundedSprintf(markerName, 0x1E, SET_FMT_5, RCM_SET_INDEX(master));
            break;
        case 1:
            boundedSprintf(markerName, 0x1E, SET_FMT_10, RCM_SET_INDEX(master));
            break;
        case 2:
            boundedSprintf(markerName, 0x1E, SET_FMT_15, RCM_SET_INDEX(master));
            break;
        default:
            Abend_Panic(SET_BAD_DIFFICULTY);
            break;
        }
        difficulty = RCM_DIFFICULTY(master);
        switch (difficulty) {
        case 0:
            pos5 = findMapMarkerPosition(markerName, 0xC); /* marker position, 5-ring set */
            RCM_MAP_MARKER(master) = reserveMapMarkerSlot(&pos5, RCM_MAP_ART(master), 2);
            break;
        case 1:
            pos10 = findMapMarkerPosition(markerName, 9);  /* 10-ring set */
            RCM_MAP_MARKER(master) = reserveMapMarkerSlot(&pos10, RCM_MAP_ART(master), 2);
            break;
        case 2:
            pos15 = findMapMarkerPosition(markerName, 6);  /* 15-ring set */
            RCM_MAP_MARKER(master) = reserveMapMarkerSlot(&pos15, RCM_MAP_ART(master), 2);
            break;
        default:
            Abend_Panic(SET_BAD_DIFFICULTY);
            break;
        }
        break;
        default:
            break;
        }
    }
}

/* Count gem records in all ring sets that are not yet built (record+0xC == 0). */
s32 countUnbuiltGemRecords(void *ringSets) {
    void **setEntries;
    s32 unbuiltCount;
    s32 setCount;
    s32 setOffset;
    s32 gemOffset;
    s32 *setList;
    s32 setIndex;
    s32 total;
    s32 gemCount;
    s32 gemIndex;
    setList = *(s32 **)((u8 *)ringSets + 0x18);
    total = 0;
    setIndex = 0;
    setCount = *(s32 *)((u8 *)setList + 4);
    setOffset = 0;
    goto outerTest;
outerBody:
    setEntries = *(void ***)setList;
    unbuiltCount = 0;
    gemOffset = 0;
    {
        void *setEntry = *(void **)((u8 *)setEntries + setOffset);
        gemCount = *(s32 *)((u8 *)setEntry + 4);
    }
    for (gemIndex = 0; gemIndex < gemCount; gemIndex++, gemOffset += 0x44) {
        volatile void *setEntrySlot = *(volatile void **)((u8 *)setEntries + setOffset);
        void *gemData = *(void **)(void *)setEntrySlot;
        if (*(s32 *)((u8 *)gemData + gemOffset + 0xC) == 0) unbuiltCount++;
    }
    total += unbuiltCount;
    setOffset += 0x14;
    setIndex++;
outerTest:
    if (setIndex < setCount) goto outerBody;
    return total;
}

s32 fn_802BAA68(s32, void *);
#pragma use_lmw_stmw off
/* Walk every ring set of the controller and build the render object of each gem that lacks one (0x44-byte gem records, 0x14-byte set entries). */ void buildRingGemRenderObjects(void *controller) {
    u8 *ctrl = (u8 *)controller;
    u8 *setList;
    u8 *setEntries;
    s32 gemIndex;
    u8 *gem;
    s32 setOffset;
    s32 gemOffset;
    s32 setIndex;
    u8 *gemList;

    /* For every ring set, build the render object of each gem that lacks one. */
    setIndex = 0;
    setOffset = 0;
    goto outer_check;

outer_setup:
    setEntries = LIST_DATA(setList);
    gemIndex = 0;
    gemOffset = 0;
    goto inner_check;

inner_body:
    gem = LIST_DATA(gemList) + gemOffset;
    if (GEM_BUILT(gem) == 0) {
        GEM_OBJECT(gem) =
            fn_802BAA68(GEM_HANDLE(gem), GEM_TRANSFORM(gem));
    }
    gemOffset += 0x44;
    gemIndex++;

inner_check:
    gemList = *(u8 **)(setEntries + setOffset);
    if (gemIndex < LIST_COUNT(gemList)) goto inner_body;
    setOffset += 0x14;
    setIndex++;

outer_check:
    setList = RING_SETS(ctrl);
    if (setIndex < LIST_COUNT(setList)) goto outer_setup;
}
#pragma use_lmw_stmw on
int getCurrentIdentSlot();
#pragma cplusplus on
extern "C" char gRingChallengeMasterVtbl[];
extern "C" char gRingChallengeControllerVtbl[];
extern "C" s32 gRingChallengeMaster;
extern "C" void shutdownModelSubsystem(void);
extern "C" void freeNewArrayBlock(s32);
extern "C" void releaseValueFile(s32);
extern "C" void releaseArtSet(void *, char *);
extern "C" void unlinkAndFreeNode(void *, s32);
extern "C" void destroyEntrySetHolder(s32, s32);
#pragma cplusplus on
#pragma scheduling 603
#pragma use_lmw_stmw off
#pragma opt_common_subs off
/* Destroy the ring challenge master object: release its models, entries and
   resources, then free it when shouldDelete > 0. Returns the object.
   The "+0xAC/+0x30/+4 != 0" guards compare embedded-member addresses against
   zero (always true in the original code); they are kept for matching. */
extern "C" void *destroyRingChallengeMaster(void *master, s32 shouldDelete) {
 class VObj { public: virtual void destroy(int); };
 struct List { void *vtable; VObj **items; s32 count; };
 VObj *oldModel; VObj *object; s32 itemOffset, itemIndex;
 if (master != 0) {
  /* Revert the master vtable and destroy the old model object. */
  oldModel = *(VObj **)((u8 *)master + 0xA4); *(char **)master = gRingChallengeMasterVtbl;
  if (oldModel != 0) { if (oldModel != 0) oldModel->destroy(1); }
  /* Free every ident-slot entry held in the master's list. */
  itemIndex = 0; itemOffset = 0;
  while (itemIndex < ((List *)master)->count) {
   object = *(VObj **)((u8 *)((List *)master)->items + itemOffset);
   if (object != 0) { getCurrentIdentSlot(); fn_80128668(object); }
   itemOffset += 4; itemIndex += 1;
  }
  gRingChallengeMaster = 0; shutdownModelSubsystem();
  if ((u8 *)master + 0xAC != 0) { /* +0xAC: embedded challenge-state sub-object */
   s32 entrySetHolder = *(s32 *)((u8 *)master + 0xB8);
   if (entrySetHolder != 0) { destroyEntrySetHolder(entrySetHolder, 1); *(s32 *)((u8 *)master + 0xB8) = 0; }
   object = *(VObj **)((u8 *)master + 0xC0); if (object != 0) { if (object != 0) object->destroy(1); *(VObj **)((u8 *)master + 0xC0) = 0; }
   object = *(VObj **)((u8 *)master + 0xC4); if (object != 0) { if (object != 0) object->destroy(1); *(VObj **)((u8 *)master + 0xC4) = 0; }
   object = *(VObj **)((u8 *)master + 0xC8); if (object != 0) { if (object != 0) object->destroy(1); *(VObj **)((u8 *)master + 0xC8) = 0; }
   object = *(VObj **)((u8 *)master + 0xD0); if (object != 0) { if (object != 0) object->destroy(1); *(VObj **)((u8 *)master + 0xD0) = 0; }
   object = *(VObj **)((u8 *)master + 0xD4); if (object != 0) { if (object != 0) object->destroy(1); *(VObj **)((u8 *)master + 0xD4) = 0; }
   object = *(VObj **)((u8 *)master + 0xD8); if (object != 0) { if (object != 0) object->destroy(1); *(VObj **)((u8 *)master + 0xD8) = 0; }
  }
  if ((u8 *)master + 0x30 != 0) { /* +0x30: embedded ring-challenge controller */
   /* Restore the controller vtable, release its art set, then destroy its owned sub-objects. */
   *(char **)((u8 *)master + 0x34) = gRingChallengeControllerVtbl;
   releaseArtSet(*(void **)((u8 *)master + 0x50), gRingChallengeControllerVtbl);
   object = *(VObj **)((u8 *)master + 0x7C); if (object != 0) { if (object != 0) object->destroy(1); }
   object = *(VObj **)((u8 *)master + 0x84); if (object != 0) { if (object != 0) object->destroy(1); }
   object = *(VObj **)((u8 *)master + 0x88); if (object != 0) { if (object != 0) object->destroy(1); }
   object = *(VObj **)((u8 *)master + 0x80); if (object != 0) { if (object != 0) object->destroy(1); }
   object = *(VObj **)((u8 *)master + 0x8C); if (object != 0) { if (object != 0) object->destroy(1); }
   object = *(VObj **)((u8 *)master + 0x90); if (object != 0) { if (object != 0) object->destroy(1); }
   object = *(VObj **)((u8 *)master + 0x94); if (object != 0) { if (object != 0) object->destroy(1); }
   object = *(VObj **)((u8 *)master + 0x48);
   if (object != 0) { ((s32 (*)(s32, void *))freeArrayWithCallback)(*(s32 *)((u8 *)object + 0xC), destroyObjectWithChildren); if (object != 0) { *(s32 *)object = 0; *(s32 *)((u8 *)object + 4) = 0; *(s32 *)((u8 *)object + 8) = 0; } fn_80128668(object); }
   object = *(VObj **)((u8 *)master + 0x4C);
   if (object != 0) { freeNewArrayBlock(*(s32 *)((u8 *)object + 0xC)); if (object != 0) { *(s32 *)object = 0; *(s32 *)((u8 *)object + 4) = 0; *(s32 *)((u8 *)object + 8) = 0; } fn_80128668(object); }
   if ((u8 *)master + 0x44 != 0) releaseValueFile(*(s32 *)((u8 *)master + 0x44));
   unlinkAndFreeNode((u8 *)master + 0x30, 0);
  }
  /* Clear the master's name/handle fields, then optionally free the master itself. */
  if ((u8 *)master + 4 != 0) { if ((u8 *)master + 4 != 0) { *(s32 *)((u8 *)master + 4) = 0; *(s32 *)((u8 *)master + 8) = 0; *(s32 *)((u8 *)master + 0xC) = 0; } }
  if (shouldDelete > 0) fn_80128668(master);
 }
 return master;
}
#pragma opt_common_subs on
 #pragma scheduling on
 #pragma cplusplus off


extern s32 ringChallengePointValue(void *);
extern s32 ringChallengeRecordCount(void *);
extern s32 ringChallengeRecordAddr(s32 *, s32);
extern void activateSelectedRingSet(void *);
extern void resetRingSetModels(void *);
extern void refreshRingSetMapMarker(void *);
extern void releaseSetMapMarkerHandle(void *);
extern void deactivateRingSet(void *);
extern s32 getRingSetEntry(s32 *, s32);
extern void resetChallengeSetEntry(void *, s32);
extern void resetChallengeCountdown(void *);
extern void resetVoiceState(s32);
extern void deactivateAllModelEntries(void);
extern void Abend_Log(const char *, ...);
extern char lbl_80330AA4[];
#pragma scheduling invalid_target
extern void deactivateRingSet();
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma ppc_psq_save off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma scheduling invalid_target
/* Reset a challenge-mode state object: clear its ring/set entries and 16-byte status records, reinitialize the active set, then reset its UI/sound handles, flags and timers to their initial values. */ void resetChallengeState(void *obj) {
    /* Reset this object's ring/set collections, sub-state and UI/sound handles to
       their initial values (clear per-entry fields, rebuild/reinit the active set,
       clear the 0x10-byte status entries, reset flags/timers and release/prime the
       handle slots). */
    s32 entryIdx, j, n;
    void *p;

    for (entryIdx = 0; entryIdx < M2C_FIELD(obj, s32 *, 8); entryIdx++) {
        p = ((void **) M2C_FIELD(obj, void **, 4))[entryIdx];
        M2C_FIELD(p, s32 *, 0) = 0;
        M2C_FIELD(p, s8 *, 8) = 0;
        M2C_FIELD(p, f32 *, 0xC) = 0.0f;
    }
    deactivateAllModelEntries();
    if (M2C_FIELD(obj, s32 *, 0x70) == 0) {
        M2C_FIELD(obj, s32 *, 0x74) = 0;
    } else {
        M2C_FIELD(obj, s32 *, 0x74) = 2;
    }
    M2C_FIELD(obj, s32 *, 0x5C) = 0;
    M2C_FIELD(obj, s32 *, 0x64) = 0;
    M2C_FIELD(obj, s32 *, 0x60) = 0;
    M2C_FIELD(obj, s8 *, 0x78) = 0;
    M2C_FIELD(obj, s8 *, 0x79) = 0;
    M2C_FIELD(obj, s8 *, 0x7A) = 1;
    M2C_FIELD(obj, f32 *, 0x58) = 0.0f;
    if (M2C_FIELD(obj, s32 *, 0x6C) < M2C_FIELD(obj, s32 *, 0x68))
        Abend_Log(lbl_80330AA4);
    resetChallengeCountdown((u8 *) obj + 0x38);
    for (j = 0; j < M2C_FIELD(obj, s32 *, 0x68); j++)
        resetChallengeSetEntry((u8 *) obj + 0x30, j);
    for (j = 0; j < M2C_FIELD(obj, s32 *, 0x6C); j++)
        deactivateRingSet((void *) getRingSetEntry((s32 *) M2C_FIELD(obj, s32 *, 0x48), j));
    releaseSetMapMarkerHandle((u8 *) obj + 0x30);
    entryIdx = M2C_FIELD(obj, s32 *, 0x5C);
    if (entryIdx >= 0 && entryIdx < M2C_FIELD(obj, s32 *, 0x68)) {
        activateSelectedRingSet((u8 *) obj + 0x30);
        resetRingSetModels((u8 *) obj + 0x30);
        refreshRingSetMapMarker((u8 *) obj + 0x30);
    }
    for (j = 0; j < ringChallengeRecordCount(M2C_FIELD(obj, void **, 0x4C)); j++) {
        *(s8 *) ringChallengeRecordAddr((s32 *) M2C_FIELD(obj, void **, 0x4C), j) = 0;
        M2C_FIELD((void *) ringChallengeRecordAddr((s32 *) M2C_FIELD(obj, void **, 0x4C), j), s32 *, 4) = -1;
        M2C_FIELD((void *) ringChallengeRecordAddr((s32 *) M2C_FIELD(obj, void **, 0x4C), j), f32 *, 8) = -100.0f;
        M2C_FIELD((void *) ringChallengeRecordAddr((s32 *) M2C_FIELD(obj, void **, 0x4C), j), f32 *, 0xC) = -100.0f;
    }
    n = ringChallengePointValue((u8 *) obj + 0x30);
    M2C_FIELD((void *) ringChallengeRecordAddr((s32 *) M2C_FIELD(obj, void **, 0x4C), M2C_FIELD(obj, s32 *, 0x5C)), s32 *, 4) = n;
    if (M2C_FIELD(obj, s32 *, 0x7C)) resetVoiceState(M2C_FIELD(obj, s32 *, 0x7C));
    if (M2C_FIELD(obj, s32 *, 0x84)) resetVoiceState(M2C_FIELD(obj, s32 *, 0x84));
    if (M2C_FIELD(obj, s32 *, 0x88)) resetVoiceState(M2C_FIELD(obj, s32 *, 0x88));
    if (M2C_FIELD(obj, s32 *, 0x80)) resetVoiceState(M2C_FIELD(obj, s32 *, 0x80));
    if (M2C_FIELD(obj, s32 *, 0x8C)) resetVoiceState(M2C_FIELD(obj, s32 *, 0x8C));
    if (M2C_FIELD(obj, s32 *, 0x90)) resetVoiceState(M2C_FIELD(obj, s32 *, 0x90));
    if (M2C_FIELD(obj, s32 *, 0x94)) resetVoiceState(M2C_FIELD(obj, s32 *, 0x94));
    M2C_FIELD(obj, s8 *, 0x9C) = 1;
    M2C_FIELD(obj, f32 *, 0xA0) = -100.0f;
    M2C_FIELD(obj, s32 *, 0xAC) = 0;
    M2C_FIELD(obj, f32 *, 0xB0) = -1.0f;
    M2C_FIELD(obj, s8 *, 0xB4) = 1;
    M2C_FIELD(obj, s8 *, 0xB5) = 0;
    M2C_FIELD(obj, s8 *, 0xBC) = 0;
    M2C_FIELD(obj, s32 *, 0x1A4) = 0;
    M2C_FIELD(obj, s32 *, 0x1A8) = 0;
    M2C_FIELD(obj, s32 *, 0x1AC) = 0;
    M2C_FIELD(obj, s32 *, 0x1B0) = 0;
    if (M2C_FIELD(obj, s32 *, 0xB8)) resetAnimPlayer(M2C_FIELD(obj, s32 *, 0xB8));
    p = M2C_FIELD(obj, void **, 0xC0);
    if (p) { M2C_FIELD(p, s8 *, 0x4A) = 1; M2C_FIELD(p, s8 *, 0x4C) = 0; }
    p = M2C_FIELD(obj, void **, 0xC4);
    if (p) { M2C_FIELD(p, s8 *, 0x4A) = 1; M2C_FIELD(p, s8 *, 0x4C) = 0; }
    p = M2C_FIELD(obj, void **, 0xC8);
    if (p) { M2C_FIELD(p, s8 *, 0x4A) = 1; M2C_FIELD(p, s8 *, 0x4C) = 0; }
    p = M2C_FIELD(obj, void **, 0xD0);
    M2C_FIELD(obj, s8 *, 0xCC) = 0;
    if (p) { M2C_FIELD(p, s8 *, 0x4A) = 1; M2C_FIELD(p, s8 *, 0x4C) = 0; }
    p = M2C_FIELD(obj, void **, 0xD4);
    if (p) { M2C_FIELD(p, s8 *, 0x4A) = 1; M2C_FIELD(p, s8 *, 0x4C) = 0; }
    p = M2C_FIELD(obj, void **, 0xD8);
    if (p) { M2C_FIELD(p, s8 *, 0x4A) = 1; M2C_FIELD(p, s8 *, 0x4C) = 0; }
    p = M2C_FIELD(obj, void **, 0xA4);
    if (p) { M2C_FIELD(p, s8 *, 0x4A) = 1; M2C_FIELD(p, s8 *, 0x4C) = 0; }
    M2C_FIELD(obj, s8 *, 0xA8) = 0;
}
#pragma scheduling on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma pop
/* Returns the point value for a ring challenge spec (0->5, 1->10, 2->15); panics on unknown. */
/* Point value for a ring challenge spec (0->5, 1->10, 2->15); panics on unknown. */ s32 ringChallengePointValue(void *spec) {
    s32 value = *(s32 *)((u8 *)spec + 0x44);
    switch (value) {
        case 0: return 5;
        case 1: return 0xA;
        case 2: return 0xF;
        default: {
            void (*report)(const char *, ...) = Abend_Panic;
            report(lbl_80330AEC);
            return 0;
        }
    }
}

/* Return a PtrVec's record count: `count`, the s32 at +0x4. Pairs with ringChallengeRecordAddr, which indexes the vec's data. */
/* Returns the record count (the s32 at +0x4) of a ring challenge PtrVec; pairs with ringChallengeRecordAddr. */ s32 ringChallengeRecordCount(void *records) { return ((s32 *)records)[1]; }

/* Compute the address of the index-th 16-byte record in the array whose base pointer is stored at *arg0 (record layout: +0 flag byte, +4 int, +8/+0xC floats). */
/* Address of the index-th 16-byte ring-challenge record in the array whose header (base pointer at +0, count at +4) is passed in. */ s32 ringChallengeRecordAddr(s32 *header, s32 index) {
    return *header + (index * 0x10);
}

/* Refreshes an object's display text/resource handle based on its mode/index.
 * Frees any existing handle, formats mode-specific label text, resolves display
 * metrics for that label, then allocates/updates the active handle; logs an
 * error for unknown modes. */
void refreshRingSetMapMarker(void *controller)
{
    /* Release the old marker slot, build the ring-set name for the current
       difficulty, measure its text and reserve a fresh map marker. */
    char labelText[0x20];
    register char *strings = gRingChallengeStrings;
    register void *ctrl = controller;
    s32 oldMarkerSlot;
    s32 difficulty;

    oldMarkerSlot = *(s32 *)((u8 *)ctrl + 0x24);
    if (oldMarkerSlot != -1) {
        if (oldMarkerSlot != -1) {
            releaseMapMarkerSlot(oldMarkerSlot);
            *(s32 *)((u8 *)ctrl + 0x24) = -1;
        }
    }

    difficulty = *(s32 *)((u8 *)ctrl + 0x44);
    switch (difficulty) {
    case 0:
        boundedSprintf(labelText, 0x1E, strings + 0x264, *(s32 *)((u8 *)ctrl + 0x2C));
        break;
    case 1:
        boundedSprintf(labelText, 0x1E, strings + 0x270, *(s32 *)((u8 *)ctrl + 0x2C));
        break;
    case 2:
        boundedSprintf(labelText, 0x1E, strings + 0x27C, *(s32 *)((u8 *)ctrl + 0x2C));
        break;
    default:
        Abend_Panic(strings + 0x288);
        break;
    }

    difficulty = *(s32 *)((u8 *)ctrl + 0x44);
    switch (difficulty) {
    case 0: {
        FloatPair8016A6B0 labelMetrics = findMapMarkerPosition(labelText, 0xC);
        *(s32 *)((u8 *)ctrl + 0x24) =
            reserveMapMarkerSlot(&labelMetrics, *(s32 *)((u8 *)ctrl + 0x20), 2);
        break;
    }
    case 1: {
        FloatPair8016A6B0 labelMetrics = findMapMarkerPosition(labelText, 9);
        *(s32 *)((u8 *)ctrl + 0x24) =
            reserveMapMarkerSlot(&labelMetrics, *(s32 *)((u8 *)ctrl + 0x20), 2);
        break;
    }
    case 2: {
        FloatPair8016A6B0 labelMetrics = findMapMarkerPosition(labelText, 6);
        *(s32 *)((u8 *)ctrl + 0x24) =
            reserveMapMarkerSlot(&labelMetrics, *(s32 *)((u8 *)ctrl + 0x20), 2);
        break;
    }
    default:
        Abend_Panic(strings + 0x288);
        break;
    }
}

extern f32 sCurrentGameTime;
extern f32 lbl_80561998;
extern void releaseMapMarkerSlot(s32);
extern void setPooledObjectFlag(void *, s8);
void resetRingSetModels(void *controller) {
    /* Format the controller's selected ring set's "set_<index>_<5|10|15>" name for
       its difficulty (+0x44) and reset that set's gems via activateModelEntry. */
    char textBuffer[0x1E];
    register char *strings = gRingChallengeStrings;
    switch (*(s32 *)((u8 *)controller + 0x44)) {
    case 0:
        boundedSprintf(textBuffer, 0x1E, SET_FMT_5, *(s32 *)((u8 *)controller + 0x2C));
        break;
    case 1:
        boundedSprintf(textBuffer, 0x1E, SET_FMT_10, *(s32 *)((u8 *)controller + 0x2C));
        break;
    case 2:
        boundedSprintf(textBuffer, 0x1E, SET_FMT_15, *(s32 *)((u8 *)controller + 0x2C));
        break;
    default:
        Abend_Panic(SET_BAD_DIFFICULTY);
        break;
    }
    activateModelEntry(textBuffer);
}

#pragma scheduling invalid_target
/* Activate the ring-set controller's selected ring set: mark the 0x14-byte entry active, reset its timer and counter, then enable each of its gem objects. */ void activateSelectedRingSet(void *controller) {
    /* Activate the selected 0x14-byte item entry and enable each of its sub-handles. */
    u8 **setListRef;
    s32 setIndex = *(s32 *)((u8 *)controller + 0x2c);
    if (setIndex < *(s32 *)((u8 *)controller + 0x3c)) {
        s32 gemIndex = 0;
        u8 *ringSet;
        s32 gemByteOffset;
        setListRef = *(u8 ***)((u8 *)controller + 0x18);
        ringSet = *setListRef + setIndex * 0x14;
        ringSet[9] = 1;
        gemIndex = 0;
        *(f32 *)(ringSet + 0xc) = sCurrentGameTime;
        gemByteOffset = 0;
        *(volatile s32 *)(ringSet + 0x10) = 0;
        while (gemIndex < *(s32 *)(*(u8 **)ringSet + 4)) {
            s32 gemRecord = *(s32 *)(*(u8 **)*(u8 **)ringSet + gemByteOffset + 4);
            if (gemRecord != 0) {
                setPooledObjectFlag((void *)gemRecord, 1);
            }
            gemByteOffset += 0x44;
            gemIndex += 1;
        }
    }
}
#pragma scheduling on
/* Release the stored entry handle at offset 0x24 (if set) and clear it to -1. */
/* Release the stored map-marker record handle at offset 0x24 of a ring-set entry, if any. */ void releaseSetMapMarkerHandle(void *entry)
{
    s32 value = *(s32 *)((u8 *)entry + 0x24);
    if (value != -1) {
        releaseMapMarkerSlot(value);
        *(s32 *)((u8 *)entry + 0x24) = -1;
    }
}

/* Deactivate a ring-challenge set entry (0x14 bytes): clear its active flag,
 * reset its timer to the -100 "unset" sentinel and its collected count to 0, then
 * clear the collected flag (byte +0x30) of every 0x38-byte ring record in the
 * set's ring list. */
void deactivateRingSet(void *setEntry)
{
    u32 ringOffset;
    s32 ringIndex;

    *(u8 *)((u8 *)setEntry + 9) = 0;
    ringIndex = 0;
    ringOffset = 0;
    *(f32 *)((u8 *)setEntry + 0xC) = -100.0f;
    *(s32 *)((u8 *)setEntry + 0x10) = 0;
    while (ringIndex < *(s32 *)(*(u8 **)((u8 *)setEntry + 4) + 4)) {
        *(u8 *)(*(u8 **)*(u8 **)((u8 *)setEntry + 4) + ringOffset + 0x30) = 0;
        ringOffset += 0x38;
        ringIndex += 1;
    }
}
/* Address of the index-th 0x14-byte ring-set record (the layout deactivateRingSet
 * works on) in the array whose base pointer is stored at *setArrayPtr. */
s32 getRingSetEntry(s32 *setArrayPtr, s32 setIndex) {
    return *setArrayPtr + (setIndex * 0x14);
}

extern void deactivateModelEntry(void *);

// Build the HUD label for this ring-challenge set from its state, deactivate the
// matching object group, reset the indexed entry's runtime fields and child
// handles, and release the set's marker handle when one is active.
void resetChallengeSetEntry(void *set, s32 setIndex) {
    char label[0x28];
    register char *labelTable = gRingChallengeStrings;
    s32 state = *(s32 *)((u8 *)set + 0x44);
    switch (state) {
    case 0:
        boundedSprintf(label, 0x1e, labelTable + 0x264, *(s32 *)((u8 *)set + 0x2c));
        break;
    case 1:
        boundedSprintf(label, 0x1e, labelTable + 0x270, *(s32 *)((u8 *)set + 0x2c));
        break;
    case 2:
        boundedSprintf(label, 0x1e, labelTable + 0x27c, *(s32 *)((u8 *)set + 0x2c));
        break;
    default:
        Abend_Panic(labelTable + 0x288);
        break;
    }
    deactivateModelEntry(label);
    if (setIndex < *(s32 *)((u8 *)set + 0x3c)) {
        register s32 i;
        register void **list = *(void ***)((u8 *)set + 0x18);
        s32 delta = setIndex * 0x14;
        register u8 *base = (u8 *)*list;
        register u8 *entry = base + delta;
        s32 offset;
        *(u8 *)(entry + 9) = 0;
        i = 0;
        offset = 0;
        *(f32 *)(entry + 0xc) = sCurrentGameTime;
        while (i < *(s32 *)((u8 *)*(void **)entry + 4)) {
            u8 *children = (u8 *)*(void **)*(void **)entry;
            void *handle = *(void **)(children + offset + 4);
            if (handle != 0) {
                setPooledObjectFlag(handle, 0);
            }
            offset += 0x44;
            i += 1;
        }
    }
    if (*(s32 *)((u8 *)set + 0x24) != -1) {
        releaseMapMarkerSlot(*(s32 *)((u8 *)set + 0x24));
        *(s32 *)((u8 *)set + 0x24) = -1;
    }
}

#pragma dont_inline on
/* Reset the challenge countdown: copy the timer pair's total time (+4) into its remaining-time float (+0). */
void resetChallengeCountdown(void *timerPair) {
    *(f32 *)((u8 *)timerPair + 0) = *(f32 *)((u8 *)timerPair + 4);
}
#pragma dont_inline reset

/* Read the enable flag byte at +0x9C of the TObj4C object (set to 1 on creation,
 * cleared on reset, gates its +0xA0 timer/countdown logic). */
/* Return the TObj4C object's enable flag at +0x9C, which gates its timer/countdown logic. */ u8 getObjectEnabledFlag(void *object) {
    return *(u8 *)((u8 *)object + 0x9c);
}

#pragma cplusplus on
extern "C" float lbl_80561988, lbl_805619A8, lbl_805619AC, lbl_805619B0, lbl_805619B4, lbl_805619B8, lbl_805619BC;
extern "C" void *getGameStateSub(void);
extern "C" int GetPlayerCarIndex(int);
extern "C" int getStatTableValue(void);
extern "C" void drawCountdownTimer(void), getStatHandlerRank(void);
extern "C" void notifyScoreOverlayUpdate(int,int);
extern "C" unsigned char *getLocalizedText(const char *);
extern "C" float measureStyledTextWidth(void *, void *);
extern "C" void hudPrintFormatted(void *, void *, void *, ...);
static inline float HudEase(float t) {
    if (t < lbl_805619A4) return lbl_805619A4;
    if (t > lbl_80561984) return lbl_80561984;
    if (t > sZeroScale) return t * (-2.0f * t * t) + 3.0f * t * t;
    return t * (-2.0f * t * t) - 3.0f * t * t;
}
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Draws the timed results panels on the Crush-mode results overlay: the
   "ring challenge master" and "player data" info boxes fade in and out on a
   fixed timeline relative to the round's start.  Skipped entirely while a
   challenge sub-task is still active. */
extern "C" int drawCrushHudInfoPanels(void *master, int playerIndex) {
#define getRoundClock getGameStateSub
#define showCountdown drawCountdownTimer
#define challengeSubtaskActive isChallengeTaskActive
#define notifyScoreGrade notifyScoreOverlayUpdate
#define formatScore formatGroupedInt
#define formatSeconds formatTenthsTime
#define lookupMessage getLocalizedText
#define measureTextWidth measureStyledTextWidth
#define setupUiElement hudDrawWidgetPair
#define drawPanelText hudPrintFormatted
#define getPlayerNumber GetPlayerCarIndex
#define getScore getStatTableValue
#define resultsLabels gRingChallengeStrings
#define fadeMax lbl_80561984
#define fadeMin sZeroScale
#define textWidthScale lbl_80561988
#define timelineEnd lbl_805619A8
#define fadeOut1Dur lbl_805619AC
#define fadeIn1Dur lbl_805619B0
#define fadeOut2Dur lbl_805619B4
#define dataLabel timerElementName
 struct Rect { int a; float b; int c,d; float e; int f,g,h; };
 struct Manager { virtual void *unused(); virtual void *get(const char *); };
 struct Frame { Rect rect2; char text2[24]; Rect rect1; char text1[20]; } frame;
   const char *base = resultsLabels;
  struct Manager *scene; void *backgroundHandle, *foregroundHandle;
  float totalTime, tFadeOut1, elapsedTime, tFadeIn1, tFadeOut2, tFadeIn2, tFadeStart, progress, fadeAmount;
  elapsedTime = *(float *)((char *)getRoundClock()+0x10);
  totalTime=timelineEnd; tFadeOut1=totalTime-fadeOut1Dur; tFadeIn1=tFadeOut1-fadeIn1Dur;
  tFadeOut2=tFadeIn1-fadeOut2Dur; tFadeIn2=tFadeOut2-fadeOut1Dur; tFadeStart=tFadeIn2-fadeIn1Dur;
  scene=*(struct Manager **)((char *)master+0x98);
  backgroundHandle=scene->get(base+0x458);
  scene=*(struct Manager **)((char *)master+0x98);
  foregroundHandle=scene->get(base+0x468);
  if (elapsedTime < tFadeStart) showCountdown();
  if (!challengeSubtaskActive()) {
    if (elapsedTime < totalTime) {
      void *panelHandle, *detailHandle;
      progress=(elapsedTime-tFadeOut1)/(tFadeIn1-tFadeOut1); fadeAmount=fadeMax;
      fadeAmount = fadeAmount < progress ? fadeAmount : progress;
      fadeAmount = fadeAmount > fadeMin ? fadeAmount : fadeMin;
      fadeAmount=fadeMin+fadeAmount*fadeMax;
      scene=*(struct Manager **)((char *)master+0x98);
      panelHandle=scene->get(base+0x478);
      scene=*(struct Manager **)((char *)master+0x98);
      detailHandle=scene->get(base+0x484);
      notifyScoreGrade(getPlayerNumber(playerIndex),0);
      if (backgroundHandle && foregroundHandle && panelHandle && detailHandle) {
        drawPanelText(backgroundHandle,foregroundHandle,lookupMessage(base+0x490),HudEase(fadeAmount));
        getStatHandlerRank(); ((void (*)(void *,int,int))formatScore)(frame.text1,0x14,getScore());
        frame.rect1.a=*(int *)panelHandle;
        { int cword; int bword; bword=*(volatile int *)((char *)panelHandle+4); cword=*(volatile int *)((char *)panelHandle+8); *(int *)&frame.rect1.b=bword; frame.rect1.c=cword; } frame.rect1.d=*(int *)((char *)panelHandle+12); frame.rect1.e=*(float *)((char *)panelHandle+16); frame.rect1.f=*(int *)((char *)panelHandle+20); frame.rect1.g=*(int *)((char *)panelHandle+24); frame.rect1.h=*(int *)((char *)panelHandle+28);
        frame.rect1.b-=textWidthScale*measureTextWidth(&frame.rect1,frame.text1);
        drawPanelText(&frame.rect1,detailHandle,frame.text1,HudEase(fadeAmount));
      }
    }
    if (elapsedTime < tFadeOut2) {
      void *panelHandle, *detailHandle;
      setupUiElement(*(void **)((char *)master+0x98),base+0x4ac,base+0x4bc,0);
      progress=(elapsedTime-tFadeIn2)/(tFadeStart-tFadeIn2); fadeAmount=fadeMax;
      fadeAmount = fadeAmount < progress ? fadeAmount : progress;
      fadeAmount = fadeAmount > fadeMin ? fadeAmount : fadeMin;
      fadeAmount=fadeMin+fadeAmount*fadeMax;
      scene=*(struct Manager **)((char *)master+0x98);
      panelHandle=scene->get(base+0x4d0);
      scene=*(struct Manager **)((char *)master+0x98);
      detailHandle=scene->get(&dataLabel);
      if (backgroundHandle && foregroundHandle && panelHandle && detailHandle) {
        drawPanelText(backgroundHandle,foregroundHandle,lookupMessage(base+0x4dc),HudEase(fadeAmount));
        formatSeconds(frame.text2,0x14,*(float *)((char *)master+0x38));
        frame.rect2.a=*(int *)panelHandle;
        { int cword; int bword; bword=*(volatile int *)((char *)panelHandle+4); cword=*(volatile int *)((char *)panelHandle+8); *(int *)&frame.rect2.b=bword; frame.rect2.c=cword; } frame.rect2.d=*(int *)((char *)panelHandle+12); frame.rect2.e=*(float *)((char *)panelHandle+16); frame.rect2.f=*(int *)((char *)panelHandle+20); frame.rect2.g=*(int *)((char *)panelHandle+24); frame.rect2.h=*(int *)((char *)panelHandle+28);
        frame.rect2.b+=textWidthScale*measureTextWidth(&frame.rect2,frame.text2);
        drawPanelText(&frame.rect2,detailHandle,frame.text2,HudEase(fadeAmount));
      }
    }
  }
#undef getRoundClock
#undef showCountdown
#undef challengeSubtaskActive
#undef notifyScoreGrade
#undef formatScore
#undef formatSeconds
#undef lookupMessage
#undef measureTextWidth
#undef setupUiElement
#undef drawPanelText
#undef getPlayerNumber
#undef getScore
#undef resultsLabels
#undef fadeMax
#undef fadeMin
#undef textWidthScale
#undef timelineEnd
#undef fadeOut1Dur
#undef fadeIn1Dur
#undef fadeOut2Dur
#undef dataLabel
  return 1;
}
#pragma pop
#pragma cplusplus reset

extern f32 lbl_805619C0;
extern f32 getSevenPointSevenFiveConstant(void);
/* Getter returning a fixed read-only tuning constant (7.75) shared by the HUD/gauge code. */
/* Getter returning the fixed read-only tuning constant 7.75 from .sdata2. */ f32 getSevenPointSevenFiveConstant(void) {
    return lbl_805619C0;
}

extern char gFreestyleValName[];
extern char gArtAnimManagerTag[];
extern void *createSaveObject(const char *);
extern s32 operatorNew(s32, const char *);
extern void *createAnimList(s32);
extern void fn_8016EA9C(void *);
extern void resetRingChallengeRound(void *);
extern s32 getRecordPlayerCount(void);
#pragma scheduling invalid_target
/* Fill a player-record block from a race descriptor: header gets the entry count (descriptor+8) and the registered-record count, then each descriptor item (list at +4) yields one 0x14-byte entry holding its index, a state word of 1 and the item's first word; the block's active bytes at +0xC/+0xD are set. */ void initPlayerRecordList(void *descriptor, void *block) {
    /* Initializes an output record from an input descriptor: copies count, stores current context, sets flags, and expands each input item into a 0x14-byte entry. */
    u8 *source = (u8 *)descriptor;
    u8 *out = (u8 *)block;
    u8 *cur;
    s32 itemOffset;
    s32 i;
    *(s32 *)out = *(s32 *)(source + 8);
    *(s32 *)(out + 4) = getRecordPlayerCount();
    *(u8 *)(out + 0xD) = 1;
    *(u8 *)(out + 0xE) = 0;
    i = 0;
    itemOffset = 0;
    cur = out;
    goto check;
loop:
    *(s32 *)(cur + 0x10) = i;
    i++;
    *(u8 *)(cur + 0x20) = 0;
    *(s32 *)(cur + 0x18) = **(s32 **)(*(u32 *)(source + 4) + itemOffset);
    itemOffset += 4;
    *(s32 *)(cur + 0x14) = 1;
    *(u8 *)(out + 0xC) = 1;
    cur += 0x14;
check:
    if (i < *(s32 *)(source + 8)) goto loop;
}
#pragma scheduling on
// Initializes the freestyle system on `owner`: load its "freestyle.val" config
// into +0x98, construct an ArtAnim manager into +0xB8, and initialize/reset the
// embedded subobject at +0xAC.
/* Create the freestyle system on `owner`: load its "freestyle.val" config into +0x98, construct the ArtAnim manager into +0xB8, and initialize/reset the embedded round state at +0xAC. */ void createFreestyleSystem(void *owner) {
#define freestyleConfig gFreestyleValName
#define managerTag      gArtAnimManagerTag

    void *artAnimManager;
    *(void **)((u8 *)owner + 0x98) = createSaveObject(freestyleConfig);
    artAnimManager = (void *)operatorNew(8, managerTag);
    if (artAnimManager != 0) {
        artAnimManager = ((void *(*)(void *, s32))createAnimList)(artAnimManager, 1);
    }
    *(void **)((u8 *)owner + 0xB8) = artAnimManager;
    {
        volatile u8 *p = (volatile u8 *)owner;
        fn_8016EA9C((void *)(p + 0xAC));
        resetRingChallengeRound((void *)(p + 0xAC));
    }

#undef freestyleConfig
#undef managerTag
}

extern f32 lbl_805619A4;
#pragma scheduling on
/* Resets a ring-challenge round to idle: clears its state, timer and counters, resets the animation cues, and stops all six of its sounds. */ void resetRingChallengeRound(void *roundState) {
    /* Reset a ring-challenge round to idle: clear its state/timer/counters,
       deactivate the animation cues, and stop all six of its sounds. */
    CrushRoundState8016B964 *round = (CrushRoundState8016B964 *)roundState;
    Sound8016B964 *sound;

    round->state = 0;
    round->time = -1.0f;
    round->active = 1;
    round->flag9 = 0;
    round->flag10 = 0;
    round->counters[0] = 0;
    round->counters[1] = 0;
    round->counters[2] = 0;
    round->counters[3] = 0;
    if (round->animPlayer != 0)
        ((void (*)(void **))resetAnimPlayer)(round->animPlayer);
    sound = round->sound14;
    if (sound != 0) { sound->stop = 1; sound->stopOnce = 0; }
    sound = round->sound18;
    if (sound != 0) { sound->stop = 1; sound->stopOnce = 0; }
    sound = round->sound1C;
    if (sound != 0) { sound->stop = 1; sound->stopOnce = 0; }
    sound = round->sound24;
    round->flag20 = 0;
    if (sound != 0) { sound->stop = 1; sound->stopOnce = 0; }
    sound = round->sound28;
    if (sound != 0) { sound->stop = 1; sound->stopOnce = 0; }
    sound = round->sound2C;
    if (sound != 0) { sound->stop = 1; sound->stopOnce = 0; }
}
#pragma scheduling off
extern void formatTime(void *, s32, s32, f32);
extern s32 createSoundObject(void *, s32);
extern s32 addAnimByName(void *, char *, s32 *);
extern s32 lbl_802FAA40[3];
extern u8 lbl_8055A250;
extern u8 lbl_8055A258;
extern u8 lbl_8055A25C;
extern u8 lbl_8055A260;
extern f32 lbl_805619C4;
#pragma scheduling on
#pragma optimize_for_size off
void fn_8016EA9C(void *arg0)
{
  struct Obj
  {
    u8 pad0[0xC];
    void *f0C;
    u8 pad10[4];
    s32 f14;
    s32 f18;
    s32 f1C;
    u8 pad20[4];
    s32 f24;
    s32 f28;
    s32 f2C;
    u8 f30[0x14];
    char f44[0x14];
    u8 f58[0x14];
    char f6C[0x14];
    u8 f80[0xA];
    char f8A[0x14];
    char f9E[0x14];
    u8 fB2[0x14];
    u8 fC6[0x14];
    u8 fDA[0x16];
    s32 fF0;
    s32 fF4;
    s32 fF8;
    s32 fFC;
    s32 f100;
    s32 f104;
  };
  struct ParamEntry
  {
    s32 kind;
    const char *name;
    void *ptr;
  };
  struct Obj *obj = (struct Obj *)arg0;
  char *const base = gRingChallengeStrings;
  union
  {
    struct ParamEntry table[16];
    double _align;
  } u = { 0 };
  struct ParamEntry e0, e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14;
  char *dst;
  const char *src;
  s32 n;

  e0.kind = 3; e0.name = base + 0x518; e0.ptr = &obj->fF8;
  u.table[0] = e0;
  e1.kind = 3; e1.ptr = &obj->fFC; e1.name = base + 0x524;
  e2.kind = 3;
  u.table[1] = e1; e2.ptr = &obj->f100; e2.name = "grade";
  u.table[2] = e2;
  e3.kind = 3; e3.name = base + 0x530; e3.ptr = &obj->f104;
  u.table[3] = e3;
  e4.kind = 1; e4.name = base + 0x53C; e4.ptr = obj->f30;
  u.table[4] = e4;
  e5.kind = 1; e5.name = base + 0x524; e5.ptr = obj->f44;
  u.table[5] = e5;
  e6.kind = 1; e6.name = base + 0x548; e6.ptr = obj->f58;
  u.table[6] = e6;
  e7.kind = 1; e7.name = base + 0x530; e7.ptr = obj->f6C;
  u.table[7] = e7;
  e8.kind = 1; e8.name = "grade"; e8.ptr = obj->f80;
  u.table[8] = e8;
  e9.kind = 1; e9.name = base + 0x560; e9.ptr = obj->f8A;
  u.table[9] = e9;
  e10.kind = 1; e10.name = base + 0x518; e10.ptr = obj->f9E;
  u.table[10] = e10;
  e11.kind = 1; e11.name = base + 0x57C; e11.ptr = obj->fB2;
  u.table[11] = e11;
  e12.kind = 1; e12.name = base + 0x594; e12.ptr = obj->fC6;
  u.table[12] = e12;
  e13.kind = 1; e13.name = base + 0x5AC; e13.ptr = obj->fDA;
  u.table[13] = e13;
  e14.kind = 2; e14.name = base + 0x5C0; e14.ptr = &obj->fF0;
  u.table[14] = e14;
  u.table[15] = *(const struct ParamEntry *)lbl_802FAA40;

  src = (const char *)&lbl_8055A258;
  n = 0x14;
  dst = obj->f8A;
  while ((*dst++ = *src++) != 0)
  {
    if (--n <= 0)
    {
      dst[-1] = 0;
      break;
    }
  }

  dst = obj->f44;
  src = (const char *)&lbl_8055A25C;
  n = 0x14;
  while ((*dst++ = *src++) != 0)
  {
    if (--n <= 0)
    {
      dst[-1] = 0;
      break;
    }
  }

  dst = obj->f6C;
  src = (const char *)&lbl_8055A260;
  n = 0x14;
  while ((*dst++ = *src++) != 0)
  {
    if (--n <= 0)
    {
      dst[-1] = 0;
      break;
    }
  }

  formatTime(obj->f9E, 0x14, 2, lbl_805619C4);
  obj->fF0 = getDifficultySceneType() + 1;
  obj->fF4 = addAnimByName(obj->f0C, base + 0x5D4, (s32 *)u.table);
  obj->f14 = createSoundObject(base + 0x5E8, 1);
  obj->f18 = createSoundObject(base + 0x5FC, 1);
  obj->f1C = createSoundObject(base + 0x618, 1);
  obj->f24 = createSoundObject(base + 0x62C, 1);
  obj->f28 = createSoundObject(base + 0x24C, 1);
  obj->f2C = createSoundObject(base + 0x640, 1);
}
extern void destroyEntrySetHolder(s32, s32);
#pragma cplusplus on
/* Destroy the freestyle system: release the ArtAnim manager at +0xB8, destroy the six virtual subobjects at +0xC0..+0xD8 and clear their slots, then destroy the loaded config at +0x98. */ extern "C" void destroyFreestyleSystem(void *owner) {
    /* Release owned resources and virtual subobjects held by this object. */
    class VObj { public: virtual void destroy(int); };
    VObj *resource;
    s32 artAnimManager;

    artAnimManager = *(s32 *)((u8 *)owner + 0xB8);
    if (artAnimManager != 0) {
        destroyEntrySetHolder(artAnimManager, 1);
        *(s32 *)((u8 *)owner + 0xB8) = 0;
    }
    resource = *(VObj **)((u8 *)owner + 0xC0);
    if (resource != 0) { if (resource != 0) resource->destroy(1); *(VObj **)((u8 *)owner + 0xC0) = 0; }
    resource = *(VObj **)((u8 *)owner + 0xC4);
    if (resource != 0) { if (resource != 0) resource->destroy(1); *(VObj **)((u8 *)owner + 0xC4) = 0; }
    resource = *(VObj **)((u8 *)owner + 0xC8);
    if (resource != 0) { if (resource != 0) resource->destroy(1); *(VObj **)((u8 *)owner + 0xC8) = 0; }
    resource = *(VObj **)((u8 *)owner + 0xD0);
    if (resource != 0) { if (resource != 0) resource->destroy(1); *(VObj **)((u8 *)owner + 0xD0) = 0; }
    resource = *(VObj **)((u8 *)owner + 0xD4);
    if (resource != 0) { if (resource != 0) resource->destroy(1); *(VObj **)((u8 *)owner + 0xD4) = 0; }
    resource = *(VObj **)((u8 *)owner + 0xD8);
    if (resource != 0) { if (resource != 0) resource->destroy(1); *(VObj **)((u8 *)owner + 0xD8) = 0; }
    resource = *(VObj **)((u8 *)owner + 0x98);
    if (resource != 0) resource->destroy(1);
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma dont_inline on
#pragma scheduling on
#pragma ppc_psq_save off
#pragma cplusplus on
extern "C" void fn_8016EFA4(void *arg0, s32 arg1) {
    char *base = gRingChallengeStrings;
    void **temp_r28;
    void *temp_r27;
    s32 var_r27, var_r26, var_r25;
    void *temp_r24, *temp_r23, *temp_r22, *temp_r21;
    s32 var_r20;
    f64 sp158;
    f64 sp150;
    f64 sp148;
    f64 sp140;
    f64 sp138;
    f64 sp130;
    UiDraw8016 sF8, sDC, sC0;
    UiText8016 sA0, s80;
    UiDraw8016 s64, s48;
    UiText8016 s28;
    UiDraw8016 s8;
    void *var_r21;
    void *temp_r22_2;
    f32 temp_f31, temp_f30, temp_f29, temp_f28, startY, startX;
    f32 temp_f25, temp_f24, temp_f23, temp_f22, temp_f21, temp_f20;
    f32 temp_f18, temp_f17, temp_f16, temp_f19, temp_f15_2, temp_f15, temp_f14;
    f32 temp_f1, temp_f1_2, temp_f1_3, temp_f1_5, temp_f1_6, temp_f1_7, temp_f1_8;
    f32 temp_f2, temp_f2_2, temp_f2_3, temp_f2_4, temp_f2_5, temp_f3;
    s32 temp_cr0_eq;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r20;
    s32 temp_r3;
    s32 temp_r4_2;
    s32 temp_r7;
    void *temp_r4;
    void *var_r3;

    temp_r4 = M2C_FIELD(arg0, void ***, 4)[GetPlayerCarIndex(arg1)];
    if (temp_r4 != NULL) {
        notifyScoreOverlayUpdate(M2C_FIELD(temp_r4, s32 *, 4), M2C_FIELD(temp_r4, s32 *, 0));
    }
    temp_r28 = M2C_FIELD(arg0, void ***, 0x98);
    updateStopwatchDisplay((f32 *)((u8 *)arg0 + 0x38), temp_r28);
    temp_r21 = ((UiLayout8016 *)temp_r28)->lookup(base + 0x64C);
    temp_r22 = ((UiLayout8016 *)temp_r28)->lookupDraw(base + 0x65C);
    temp_r23 = ((UiLayout8016 *)temp_r28)->lookupDraw(base + 0x66C);
    temp_r24 = ((UiLayout8016 *)temp_r28)->lookupDraw(base + 0x678);
    temp_f17 = lbl_805619CC;
    var_r25 = 0;
    sp150 = (f64) lbl_805619F0;
    var_r20 = 0;
    sp138 = (f64) lbl_80561988;
    temp_f16 = lbl_805619C8;
    sp130 = (f64) lbl_805619D0;
    temp_f18 = lbl_805619B0;
    sp148 = (f64) lbl_805619E8;
    temp_f21 = lbl_805619D4;
    temp_f20 = lbl_80561984;
    sp158 = (f64) lbl_805619F8;
    temp_f22 = lbl_805619E0;
    sp140 = (f64) lbl_805619E4;
    for (; var_r25 < M2C_FIELD(arg0, s32 *, 0x68); var_r25++) {
        copyUiDrawRecord(&s8, temp_r22);
        CopyTextEntry(&s28, temp_r21);
        temp_f14 = M2C_FIELD(ringChallengeRecordAddr(M2C_FIELD(arg0, s32 **, 0x4C), var_r25), f32 *, 8);
        temp_f23 = readCurrentGameTime() - temp_f14;
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x5C);
        s8.y += (f32) var_r20;
        s28.y += (f32) var_r20;
        if (var_r25 > temp_r0) {
            s8.color = 0x66FFFFFF;
        }
        hudDrawWidgetArt(temp_r28, &s8, base + 0x684, 0);
        if (var_r25 < M2C_FIELD(arg0, s32 *, 0x5C) || M2C_FIELD(arg0, u8 *, 0x78) != 0) {
            var_r26 = 0;
            if ((s32) *(u8 *)ringChallengeRecordAddr(M2C_FIELD(arg0, s32 **, 0x4C), var_r25) != 0) {
                var_r26 = (s32) (temp_f23 / temp_f16);
                if (var_r26 > (s32) M2C_FIELD(ringChallengeRecordAddr(M2C_FIELD(arg0, s32 **, 0x4C), var_r25), s32 *, 4)) {
                    var_r26 = M2C_FIELD(ringChallengeRecordAddr(M2C_FIELD(arg0, s32 **, 0x4C), var_r25), s32 *, 4);
                }
                temp_f24 = temp_f17 + (temp_f16 * (f32) M2C_FIELD(ringChallengeRecordAddr(M2C_FIELD(arg0, s32 **, 0x4C), var_r25), s32 *, 4));
                temp_f25 = (f32) sp130 + (temp_f16 * (f32) M2C_FIELD(ringChallengeRecordAddr(M2C_FIELD(arg0, s32 **, 0x4C), var_r25), s32 *, 4));
                if (temp_f23 < (temp_f25 + (temp_f18 + temp_f24))) {
                    startX = s8.x;
                    startY = s8.y;
                    temp_f3 = (f32) M2C_FIELD(ringChallengeRecordAddr(M2C_FIELD(arg0, s32 **, 0x4C), var_r25), s32 *, 4);
                    temp_f1 = M2C_FIELD(temp_r24, f32 *, 4);
                    temp_f29 = M2C_FIELD(temp_r24, f32 *, 8);
                    temp_f28 = temp_f1 - (s8.width * (temp_f3 * (f32) sp138));
                    temp_f30 = M2C_FIELD(((UiLayout8016 *)temp_r28)->lookup(base + 0x690), f32 *, 4);
                    temp_f31 = M2C_FIELD(((UiLayout8016 *)temp_r28)->lookup(base + 0x690), f32 *, 8);
                    var_r27 = 0;
                    for (; var_r27 < M2C_FIELD(ringChallengeRecordAddr(M2C_FIELD(arg0, s32 **, 0x4C), var_r25), s32 *, 4); var_r27++) {
                        copyUiDrawRecord(&s48, temp_r24);
                        if (temp_f23 < temp_f24) {
                            temp_f14 = remapRange(temp_f16 * (f32) var_r27, temp_f17 + (temp_f16 * (f32) var_r27), sZeroScale, lbl_80561984, temp_f23);
                            s48.x = lerpFloat(startX, temp_f28 + ((f32) var_r27 * s48.width), smoothStepSigned(temp_f14));
                            s48.y = lerpFloat(startY, temp_f29, smoothStepSigned(temp_f14));
                            s48.color &= 0xFFFFFF;
s48.color |= ((s32) (temp_f21 * temp_f14) << 0x18);
                        } else {
                            temp_f1_2 = temp_f18 + temp_f24;
                            if ((temp_f23 > (temp_f1_2 + (temp_f16 * (f32) var_r27))) && ((temp_f23 - temp_f1_2) < temp_f25)) {
                                temp_f19 = (temp_f23 - temp_f24) - temp_f18;
                                if (temp_f19 > (temp_f16 * (f32) var_r27)) {
                                    temp_f14 = remapRange(sZeroScale, lbl_805619D0, sZeroScale, lbl_80561984, temp_f19 - (temp_f16 * (f32) var_r27));
                                    temp_f19 = remapRange(sZeroScale, lbl_805619CC, sZeroScale, lbl_80561984, temp_f19 - (temp_f16 * (f32) var_r27));
                                    s48.x = lerpFloat(temp_f28 + ((f32) var_r27 * s48.width), temp_f30, temp_f14);
                                    s48.y = lerpFloat(temp_f29, temp_f31, temp_f14);
                                    s48.color &= 0xFFFFFF;
s48.color |= ((s32) (temp_f21 * (temp_f20 - temp_f19)) << 0x18);
                                }
                            } else {
                                s48.color = -1;
                                s48.y = temp_f29;
                                s48.x = temp_f28 + ((f32) var_r27 * s48.width);
                            }
                        }
                        hudDrawWidgetArt(temp_r28, &s48, base + 0x684, 0);
                    }
                }
                if (temp_f23 < temp_f17) {
                    temp_f1_3 = remapRange(sZeroScale, temp_f17, sZeroScale, lbl_80561984, temp_f23);
                    s28.width = lerpFloat(lbl_805619D8, s28.width, temp_f1_3);
                    s28.color &= 0xFFFFFF;
s28.color |= ((s32) (temp_f21 * temp_f1_3) << 0x18);
                }
            }
            hudSetEntryText(&s28, &lbl_8055A264, var_r26);
        } else if ((var_r25 == M2C_FIELD(arg0, s32 *, 0x5C)) && ((s32) M2C_FIELD(arg0, u8 *, 0x79) == 0)) {
            copyUiDrawRecord(&s64, &s8);
            temp_f19 = remapRange(sZeroScale, lbl_805619DC, sZeroScale, lbl_80561984, M2C_FIELD(arg0, f32 *, 0x58));
            s64.width = lerpFloat(s8.width, temp_f22 * s8.width, temp_f19);
            s64.height = lerpFloat(s8.height, temp_f22 * s8.height, temp_f19);
            s64.x = lerpFloat(s8.x, s8.x - (((temp_f22 * s8.width) - s8.width) * (f32) sp138), temp_f19);
            s64.y = lerpFloat(s8.y, s8.y - (((temp_f22 * s8.height) - s8.height) * (f32) sp138), temp_f19);
            temp_r7 = (s32) (temp_f21 * (temp_f20 - temp_f19));
            s64.color &= 0xFFFFFF;
s64.color |= (temp_r7 << 0x18);
            hudDrawWidgetArt(temp_r28, &s64, base + 0x684, 0);
        }
        if (temp_f23 < (f32) sp140) {
            temp_r27 = ((UiLayout8016 *)temp_r28)->lookup(base + 0x6A0);
            if ((s32) *(u8 *)ringChallengeRecordAddr(M2C_FIELD(arg0, s32 **, 0x4C), var_r25) != 0) {
                var_r3 = ((UiLayout8016 *)temp_r28)->lookup(base + 0x6AC);
            } else {
                var_r3 = ((UiLayout8016 *)temp_r28)->lookup(base + 0x6B8);
            }
            if (var_r3 != NULL) {
                CopyTextEntry(&s80, var_r3);
                if (temp_f23 < (f32) sp148) {
                    if (((s32 (*)(s32))isSoundObjectPlaying)(M2C_FIELD(arg0, s32 *, 0x8C)) == 0) {
                        invalidateWidget(M2C_FIELD(arg0, s32 *, 0x8C));
                    }
                    temp_f1_5 = remapRange(sZeroScale, lbl_805619E8, sZeroScale, lbl_80561984, temp_f23);
                    s80.width = lerpFloat(lbl_805619EC, s80.width, temp_f1_5);
                    s80.color &= 0xFFFFFF;
s80.color |= ((s32) (temp_f21 * temp_f1_5) << 0x18);
                } else if (temp_f23 > (f32) sp150) {
                    temp_f1 = remapRange(lbl_805619F4, (f32)sp150, sZeroScale, lbl_80561984, temp_f23);
                    s80.color &= 0xFFFFFF;
                    s80.color |= (s32)(temp_f21 * (temp_f20 - temp_f1)) << 24;
                }
                drawEntryText(&s80);
            }
            if ((temp_f23 > (f32) sp158) && (temp_r27 != NULL) && ((s32) M2C_FIELD(arg0, u8 *, 0x79) == 0)) {
                CopyTextEntry(&sA0, temp_r27);
                temp_f14 = temp_f23 - (f32) sp158;
                if (temp_f14 < (f32) sp148) {
                    if (((s32 (*)(s32))isSoundObjectPlaying)(M2C_FIELD(arg0, s32 *, 0x8C)) == 0) {
                        invalidateWidget(M2C_FIELD(arg0, s32 *, 0x8C));
                    }
                    temp_f1_6 = remapRange(sZeroScale, lbl_805619E8, sZeroScale, lbl_80561984, temp_f14);
                    sA0.width = lerpFloat(lbl_805619EC, sA0.width, temp_f1_6);
                    sA0.color &= 0xFFFFFF;
sA0.color |= ((s32) (temp_f21 * temp_f1_6) << 0x18);
                } else if (temp_f14 > (f32) sp150) {
                    temp_f1_7 = remapRange((f32) sp150, (f32) sp158, sZeroScale, lbl_80561984, temp_f14);
                    sA0.width = lerpFloat(sA0.width, lbl_805619EC, temp_f1_7);
                    sA0.color &= 0xFFFFFF;
sA0.color |= ((s32) (temp_f21 * (temp_f20 - temp_f1_7)) << 0x18);
                }
                drawEntryText(&sA0);
            }
        }
        var_r20 += 0x28;
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 0x79) == 0) {
        copyUiDrawRecord(&sC0, temp_r23);
        temp_r4_2 = M2C_FIELD(arg0, s32 *, 0x5C);
        if (temp_r4_2 > 0) {
            temp_f14 = M2C_FIELD(ringChallengeRecordAddr(M2C_FIELD(arg0, s32 **, 0x4C), temp_r4_2 - 1), f32 *, 8);
            temp_f1 = remapRange(sZeroScale, lbl_805619E8, sZeroScale, lbl_80561984, readCurrentGameTime() - temp_f14);
            temp_r20 = M2C_FIELD(arg0, s32 *, 0x5C);
            temp_f2 = M2C_FIELD(temp_r23, f32 *, 8);
            sC0.y = lerpFloat(temp_f2 + (f32) ((temp_r20 - 1) * 0x28), temp_f2 + (f32) (temp_r20 * 0x28), smoothStepSigned(temp_f1));
        }
        hudDrawWidgetArt(temp_r28, &sC0, base + 0x6CC, 0);
    }
    if (isWidescreenMode() != 0) {
        var_r21 = ((UiLayout8016 *)temp_r28)->lookupDraw(base + 0x6D8);
    } else {
        var_r21 = ((UiLayout8016 *)temp_r28)->lookupDraw(base + 0x6E8);
    }
    temp_r22_2 = ((UiLayout8016 *)temp_r28)->lookupDraw(base + 0x6A0);
    copyUiDrawRecord(&sDC, var_r21);
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x5C);
    if ((temp_r3 > 0) && ((s32) M2C_FIELD(arg0, u8 *, 0x79) == 0)) {
        temp_f15 = lbl_805619FC;
        temp_f14 = M2C_FIELD(ringChallengeRecordAddr(M2C_FIELD(arg0, s32 **, 0x4C), temp_r3 - 1), f32 *, 8);
        temp_f15_2 = (readCurrentGameTime() - temp_f14) - temp_f15;
        temp_f14 = M2C_FIELD(ringChallengeRecordAddr(M2C_FIELD(arg0, s32 **, 0x4C), temp_r3 - 1), f32 *, 8);
        if ((readCurrentGameTime() - temp_f14) > sZeroScale) {
                if (temp_f15_2 <= lbl_80561A00) {
                var_r20 -= 1;
            }
        }
        if (temp_f15_2 >= sZeroScale) {
            copyUiDrawRecord(&sF8, temp_r22_2);
                if (temp_f15_2 <= lbl_805619B4) {
                if ((s32) *(u8 *)ringChallengeRecordAddr(M2C_FIELD(arg0, s32 **, 0x4C), M2C_FIELD(arg0, s32 *, 0x5C) - 1) != 0) {
                    if (((s32 (*)(s32))isSoundObjectPlaying)(M2C_FIELD(arg0, s32 *, 0x90)) == 0) {
                        invalidateWidget(M2C_FIELD(arg0, s32 *, 0x90));
                    }
                } else if (((s32 (*)(s32))isSoundObjectPlaying)(M2C_FIELD(arg0, s32 *, 0x94)) == 0) {
                    invalidateWidget(M2C_FIELD(arg0, s32 *, 0x94));
                }
                temp_f1_8 = remapRange(sZeroScale, lbl_805619B4, sZeroScale, lbl_80561984, temp_f15_2);
                temp_r3 = (s32) (lbl_805619D4 * temp_f1_8);
                sF8.color &= 0xFFFFFF;
sF8.color |= (temp_r3 << 0x18);
                temp_f2_2 = M2C_FIELD(temp_r22_2, f32 *, 0x10);
                sF8.width = lerpFloat(lbl_805619EC * temp_f2_2, temp_f2_2, temp_f1_8);
                temp_f2_3 = M2C_FIELD(temp_r22_2, f32 *, 0x14);
                sF8.height = lerpFloat(lbl_805619EC * temp_f2_3, temp_f2_3, temp_f1_8);
                temp_f2_4 = M2C_FIELD(temp_r22_2, f32 *, 4);
                sF8.x = lerpFloat(temp_f2_4 - (lbl_805619EC * M2C_FIELD(temp_r22_2, f32 *, 0x10) * lbl_80561988), temp_f2_4, temp_f1_8);
                temp_f2_5 = M2C_FIELD(temp_r22_2, f32 *, 8);
                sF8.y = lerpFloat(temp_f2_5 - (lbl_805619EC * M2C_FIELD(temp_r22_2, f32 *, 0x14) * lbl_80561988), temp_f2_5, temp_f1_8);
            }
            if (temp_f15_2 > lbl_80561A04) {
                temp_f14 = remapRange(lbl_80561A04, lbl_805619FC, sZeroScale, lbl_80561984, temp_f15_2);
                sF8.x = lerpFloat(M2C_FIELD(temp_r22_2, f32 *, 4), M2C_FIELD(var_r21, f32 *, 4), smoothStepSigned(temp_f14));
                sF8.y = lerpFloat(M2C_FIELD(temp_r22_2, f32 *, 8), M2C_FIELD(var_r21, f32 *, 8), smoothStepSigned(temp_f14));
                temp_f1 = remapRange(lbl_805619F4,lbl_80561A08,sZeroScale,lbl_80561984,temp_f15_2);
                sDC.color &= 0xFFFFFF;
                sDC.color |= (s32)(lbl_805619D4 * (lbl_80561984 - temp_f1)) << 24;
            }
            temp_r0 = M2C_FIELD(ringChallengeRecordAddr(M2C_FIELD(arg0, s32 **, 0x4C), M2C_FIELD(arg0, s32 *, 0x5C)), s32 *, 4);
            switch (temp_r0) {                      /* switch 1; irregular */
            case 15:                                /* switch 1 */
                hudDrawWidgetArt(temp_r28, &sF8, base + 0x6F4, 0);
                break;
            case 10:                                /* switch 1 */
                hudDrawWidgetArt(temp_r28, &sF8, base + 0x700, 0);
                break;
            case 5:                                 /* switch 1 */
                hudDrawWidgetArt(temp_r28, &sF8, base + 0x70C, 0);
                break;
            }
        }
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 0x79) == 0) {
        temp_r0_2 = M2C_FIELD(ringChallengeRecordAddr(M2C_FIELD(arg0, s32 **, 0x4C), var_r20), s32 *, 4);
        switch (temp_r0_2) {                        /* switch 2; irregular */
        case 15:                                    /* switch 2 */
            hudDrawWidgetArt(temp_r28, &sDC, base + 0x6F4, 0);
            break;
        case 10:                                    /* switch 2 */
            hudDrawWidgetArt(temp_r28, &sDC, base + 0x700, 0);
            break;
        case 5:                                     /* switch 2 */
            hudDrawWidgetArt(temp_r28, &sDC, base + 0x70C, 0);
            break;
        }
        showPaneText(temp_r28, base + 0x718);
    }
}
#pragma pop
#pragma cplusplus reset

#pragma cplusplus reset

#pragma scheduling on
extern f32 readCurrentGameTime(void);
/* Getter for the current game time in seconds (sCurrentGameTime). */
/* Returns the current game time in seconds (sCurrentGameTime); duplicate getter used by the ring-challenge timer. */ f32 readCurrentGameTime(void) {
    return sCurrentGameTime;
}

/* Copy a 0x1C-byte UI draw record (4 ints, 2 floats, 1 int) from src to dst,
   reading the source words through volatile pointers. */
/* Copy a 0x1C-byte UI draw record (4 ints, 2 floats, 1 int) from srcRecord to dst, reading the source words through volatile pointers. */ void copyUiDrawRecord(void *dst, void *srcRecord) {
    s32 word6;
    s32 word3, word2, word1, word0;
    f32 float1, float0;
    volatile s32 *srcWords = (volatile s32 *)srcRecord;
    volatile f32 *srcFloats = (volatile f32 *)((u8 *)srcRecord + 0x10);
    word0 = srcWords[0]; word1 = srcWords[1]; word2 = srcWords[2]; word3 = srcWords[3];
    float0 = srcFloats[0]; float1 = srcFloats[1]; word6 = srcWords[6];
    *(s32 *)dst = word0;
    *((s32 *)dst + 1) = word1;
    *((s32 *)dst + 2) = word2;
    *((s32 *)dst + 3) = word3;
    *(f32 *)((u8 *)dst + 0x10) = float0;
    *(f32 *)((u8 *)dst + 0x14) = float1;
    *((s32 *)dst + 6) = word6;
}

/* Clamp the stopwatch time at *timeSeconds to >= 0, format it to tenths of a second,
 * bind "stop_watch_art" to "stop_watch_artset", and update the "timer" UI text element. */
/* Refresh the stopwatch HUD: clamp the elapsed time to >= 0, format it to tenths of a second, draw the "stop_watch_art"/"stop_watch_artset" widget pair, and push the text into the "timer" UI element with the "%s" format. */ void updateStopwatchDisplay(const f32 *timeSeconds, void *uiElement) {
    char timeText[0x20];
    f32 rawTime = *timeSeconds;
    f32 clampedTime = (0.0f > rawTime) ? 0.0f : rawTime;
    formatTenthsTime(timeText, 0x20, clampedTime);
    hudDrawWidgetPair(uiElement, stopWatchArtName, stopWatchArtSetName, 0);
    setUiTextRaw(uiElement, (const char *)&timerElementName, (const char *)&sPercentSFormat, timeText);
}
#pragma cplusplus on
/* C-linkage thunk: forward the call to virtual slot 0x4C (TObj4C::v4C) of obj, so the virtual can be used as a plain C callback. */ extern "C" void callObjectSlot4C(void *obj) {
    /* C-linkage adapter: dispatch virtual slot v4C() at vtable offset 0x4C on a TObj4C object. */
    ((TObj4C *)obj)->v4C();
}

extern f32 sZeroScale, lbl_80561984, lbl_805619A4, lbl_80561A0C, lbl_805619D0, sCurrentGameTime;
extern "C" void MRModel_SetInstanceTransform(s32, void *);
extern "C" void DrawList_setAlpha(float);
extern "C" void DrawList_resetAlpha(void);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void fn_8016FE2C(void *arg0, s32 arg1) {
    extern float sZeroScale;
    extern float lbl_80561984;
    extern float lbl_805619A4;
    extern float lbl_805619D0;
    extern float lbl_80561A0C;
    extern float sCurrentGameTime;
    extern void MRModel_SetInstanceTransform(s32, void *);
    extern void DrawList_setAlpha(float);
    extern void DrawList_resetAlpha(void);
    f32 v3;
    f32 v2;
    f32 v0;
    f32 v1;
    f32 v4;
    struct { void *p; } selfH; void *&self = selfH.p;
    struct { s32 v; } iH; s32 &i = iH.v;
    struct { s32 v; } jH; s32 &j = jH.v;
    struct { s32 v; } suboffH; s32 &suboff = suboffH.v;
    struct { u8 *p; } entryH; u8 *&entry = entryH.p;
    struct { long v; } offsetH; long &offset = offsetH.v;
    f32 v;
    f32 t;
    register u8 *item;
    self = arg0;
    i = 0;
    j = 0;
    suboff = 0;
    entry = 0;
    offset = 0;
    v0 = sZeroScale;
    v1 = lbl_80561984;
    v2 = lbl_805619A4;
    v3 = lbl_80561A0C;
    v4 = lbl_805619D0;
    goto outer_check;
outer_body:
    entry = *(u8 **)*(void **)((u8 *)self + 0x48) + offset;
    if (*(u8 *)(entry + 9) != 0) {
        j = 0;
        suboff = 0;
        goto first_check;
first_body:
        item = *(u8 **)*(void **)entry + suboff;
        if (*(s32 *)(item + 0xC) == 1) {
            MRModel_SetInstanceTransform(*(s32 *)item, item + 0x14);
        }
        suboff = suboff + 0x44;
        j += 1;
first_check:
        if (j < *(s32 *)((u8 *)*(void **)entry + 4)) {
            goto first_body;
        }
        goto outer_inc;
    }
    if (*(u8 *)(entry + 9) != 0) {
        goto outer_inc;
    }
    t = sCurrentGameTime - *(f32 *)(entry + 0xC);
    if (t < v4) {
        v = (t - v0) / v4;
        if (v1 < v) {
            v = v1;
        }
        v = v > v0 ? v : v0;
        t = v1 + v * v2;
        if (t > v3) {
            DrawList_setAlpha(t);
            j = 0;
            suboff = 0;
            goto second_check;
second_body:
            item = *(u8 **)*(void **)entry + suboff;
            if (*(s32 *)(item + 0xC) == 1) {
                MRModel_SetInstanceTransform(*(s32 *)item, item + 0x14);
            }
            suboff += 0x44;
            j += 1;
second_check:
            if (j < *(s32 *)((u8 *)*(void **)entry + 4)) {
                goto second_body;
            }
            DrawList_resetAlpha();
        }
    }
outer_inc:
    offset += (unsigned)0x14;
    ++i;
outer_check:
    if (i < *(s32 *)((u8 *)self + 0x6C)) {
        goto outer_body;
    }
}
#pragma pop

#pragma cplusplus reset
void updateModelEntriesIfNoneActive(void *container) {
    /* If none of the container's items has its in-use flag (byte at +8) set, run the model-entry update drawFadingRecordEntries. */
    s32 itemOffset;
    s32 foundActiveItem;
    s32 itemCount = *(s32 *)((u8 *)container + 8);
    s32 index;
    foundActiveItem = 0;
    itemOffset = 0;
    for (index = 0; index < itemCount; index++, itemOffset += 4) {
        void **items = *(void ***)((u8 *)container + 4);
        void *item = *(void **)((u8 *)items + itemOffset);
        if (*(u8 *)((u8 *)item + 8) != 0) {
            foundActiveItem = 1;
            break;
        }
    }
    if (foundActiveItem == 0) {
        drawFadingRecordEntries();
    }
}

/* Returns the fixed constant 0x1408 (5128); no direct callers, reached via a callback table. */ s32 getFixedConstant5128(void) { return 0x1408; /* fixed constant 0x1408 (5128) */ }

extern void *getTrackRootObject(void);
extern char fmt_start_pos[];
__declspec(section ".sdata") extern char fmt_bound[];
__declspec(section ".sdata") extern char str_speed[];
extern float sZeroScale;
#pragma push
#pragma processor 750
#pragma ppc_psq_save off
#pragma scheduling invalid_target
struct Frame_8016FFEC {
    float f8, fC, f10, f14, f18, f1C;
    float ret[2];
    float d28[2];
    float f30, f34, f38, f3C;
    char sp40[16];
    char stk50[16];
    char sp60[16];
    float pts[6];
    char query[56];
};
#pragma cplusplus on
extern "C" double mslSqrt(float, float, float, float, float);
extern "C" void constructPathFollower(void *);
extern "C" void destroySubobject(void *, int, float, float, float);
extern "C" void fn_801355C0(void *, void *, int, void *, int);
extern "C" int setPathFollowerResource(void *, int);
extern "C" void *getSceneCallbackSingleton(void);
extern "C" void setupGroundCameraFrame(void *, float *, float *);
extern "C" char str_on_racingline[];
struct Vec2_FFEC { float x; float y; };
struct MathVec2_FFEC {
    float x;
    float y;
    MathVec2_FFEC() {}
    MathVec2_FFEC(float x_, float y_) : x(x_), y(y_) {}
    MathVec2_FFEC &operator=(const MathVec2_FFEC &o) {
        *(double *)this = *(const double *)&o;
        return *this;
    }
    float LengthSq() const {
        return x * x + y * y;
    }
    static float LerpF(float a, float b, float t) {
        return a + t * (b - a);
    }
    static s32 FindLongest(const MathVec2_FFEC *pts) {
        s32 best = 2;
        float bestLen = MathVec2_FFEC(pts[2].x - pts[0].x, pts[2].y - pts[0].y).LengthSq();
        for (s32 i = 0; i < 2; i++) {
            float d = MathVec2_FFEC(pts[i].x - pts[i + 1].x, pts[i].y - pts[i + 1].y).LengthSq();
            if (d > bestLen) {
                bestLen = d;
                best = i;
            }
        }
        return best;
    }
    static s32 FindLongestLoop(const MathVec2_FFEC *pts, float bestLen) {
        s32 best = 2;
        for (s32 i = 0; i < 2; i++) {
            float d = MathVec2_FFEC(pts[i].x - pts[i + 1].x, pts[i].y - pts[i + 1].y).LengthSq();
            if (d > bestLen) {
                bestLen = d;
                best = i;
            }
        }
        return best;
    }
    static MathVec2_FFEC MakeMid(const MathVec2_FFEC *pts, s32 best) {
        return MathVec2_FFEC(
            LerpF(pts[best].x, pts[(best + 1) % 3].x, 0.5f),
            LerpF(pts[best].y, pts[(best + 1) % 3].y, 0.5f)
        );
    }
    static s32 PassIdx(s32 best) {
        return best;
    }
    static void CalcMidDir(const MathVec2_FFEC *pts, s32 best, MathVec2_FFEC &pos, MathVec2_FFEC &dir) {
        MathVec2_FFEC copy;
        copy = MathVec2_FFEC(
            LerpF(pts[best].x, pts[(best + 1) % 3].x, 0.5f),
            LerpF(pts[best].y, pts[(best + 1) % 3].y, 0.5f)
        );
        pos.x = copy.x;
        pos.y = copy.y;
        dir.x = pts[(best + 2) % 3].x - copy.x;
        dir.y = pts[(best + 2) % 3].y - copy.y;
    }
};
struct ObjInner_FFEC {
    virtual void i0(); virtual void i1(); virtual void i2(); virtual void i3();
    virtual void i4(); virtual void i5(); virtual void i6(); virtual void i7();
    virtual void i8(); virtual void i9(); virtual void i10(); virtual void i11();
    virtual void i12(); virtual void i13(); virtual void i14(); virtual void i15();
    virtual void i16(); virtual void i17(); virtual void i18(); virtual void i19();
    virtual void i20(); virtual void *i21(char *);
};
struct Obj2_FFEC {
    virtual void o0(); virtual void o1(); virtual void o2(); virtual void o3();
    virtual void o4(); virtual void o5(); virtual void o6(); virtual void o7();
    virtual float o8(char *, float); virtual void o9(); virtual s32 o10(char *, s32);
    virtual void o11(); virtual void o12(); virtual Vec2_FFEC o13(char *);
};
struct Mgr_FFEC {
    virtual void m0(); virtual s32 m1(s32);
};
extern "C" float lbl_80561A10;
#pragma push
#pragma opt_dead_assignments off
extern "C" s32 setupStartPosCamera(void *unusedRoot, void *camFrame, s32 startPosIndex)
{
  struct State
  {
    void *node;
    float frac;
    s32 id;
  };
  struct H
  {
    static float EdgeLenSq(const MathVec2_FFEC *pts, s32 i)
    {
      return MathVec2_FFEC(pts[i].x - pts[i + 1].x, pts[i].y - pts[i + 1].y).LengthSq();
    }
    static s32 FindLongest(const MathVec2_FFEC *pts)
    {
      s32 best = 2;
      float bestLen = MathVec2_FFEC(pts[2].x - pts[0].x, pts[2].y - pts[0].y).LengthSq();
      for (s32 i = 0; i < 2; i++)
      {
        float d = EdgeLenSq(pts, i);
        if (d > bestLen)
        {
          bestLen = d;
          best = i;
        }
      }
      return best;
    }
    static void AssignMid(MathVec2_FFEC &dst, float x, float y)
    {
      dst = MathVec2_FFEC(x, y);
    }
    static void AssignMidWrap(MathVec2_FFEC &dst, float x, float y)
    {
      AssignMid(dst, x, y);
    }
  };
  char followerObj[0x38];
  MathVec2_FFEC pts[3];
  char placeName[0x10];
  State state;
  char boundName[0x10];
  MathVec2_FFEC pos;
  MathVec2_FFEC dir;
  MathVec2_FFEC copy;
  void *startPosObj;
  s32 boundIdx;
  MathVec2_FFEC *pt;
  void *manager;
  s32 best;
  float bestLen;
  float len;
  float inv;
  void *node;
  float speed;
  float scale;
  manager = *((void **) (((char *) getTrackRootObject()) + 0x20));
  if (manager != 0)
  {
    ((void (*)(char *, s32, const char *, ...)) boundedSprintf)(placeName, 0x10, fmt_start_pos, startPosIndex);
    startPosObj = ((ObjInner_FFEC *) manager)->i21(placeName);
    if (startPosObj != 0)
    {
      pos.x = sZeroScale;
      pos.y = sZeroScale;
      dir.x = sZeroScale;
      dir.y = sZeroScale;
      pt = pts;
      boundIdx = 0;
      do
      {
        ((void (*)(char *, s32, const char *, ...)) boundedSprintf)(boundName, 0x10, fmt_bound, boundIdx);
        Vec2_FFEC ret = ((Obj2_FFEC *) startPosObj)->o13(boundName);
        pt->x = ret.x;
        pt->y = ret.y;
        pt++;
        boundIdx++;
      }
      while (boundIdx < 3);
      best = H::FindLongest(pts);
      {
        s32 i1 = (best + 1) % 3;
        H::AssignMidWrap(
          copy,
          MathVec2_FFEC::LerpF(pts[best].x, pts[i1].x, 0.5f),
          MathVec2_FFEC::LerpF(pts[best].y, pts[i1].y, 0.5f)
        );
        pos.x = copy.x;
        pos.y = copy.y;
        dir.x = pts[(best + 2) % 3].x - copy.x;
        dir.y = pts[(best + 2) % 3].y - copy.y;
      }
      len = (float) ((double (*)(float)) mslSqrt)((dir.x * dir.x) + (dir.y * dir.y));
      inv = lbl_80561984 / len;
      dir.x = dir.x * inv;
      dir.y = dir.y * inv;
      if (((Obj2_FFEC *) startPosObj)->o10(str_on_racingline, 1) != 0)
      {
        constructPathFollower(followerObj);
        setPathFollowerResource(followerObj, ((Mgr_FFEC *) getSceneCallbackSingleton())->m1(0));
        state.node = 0;
        state.id = 0x2710;
        state.frac = sZeroScale;
        fn_801355C0(followerObj, &pos, 0, &state, 0);
        node = state.node;
        pos.x = MathVec2_FFEC::LerpF(*((float *) node), *((float *) (*((void **) (((char *) node) + 0x14)))), state.frac);
        pos.y = MathVec2_FFEC::LerpF(*((float *) (((char *) node) + 4)), *((float *) (((char *) (*((void **) (((char *) node) + 0x14)))) + 4)), state.frac);
        dir.x = MathVec2_FFEC::LerpF(*((float *) (((char *) node) + 8)), *((float *) (((char *) (*((void **) (((char *) node) + 0x14)))) + 8)), state.frac);
        dir.y = MathVec2_FFEC::LerpF(*((float *) (((char *) node) + 0xC)), *((float *) (((char *) (*((void **) (((char *) node) + 0x14)))) + 0xC)), state.frac);
        len = (float) ((double (*)(float)) mslSqrt)((dir.x * dir.x) + (dir.y * dir.y));
        inv = lbl_80561984 / len;
        dir.x = dir.x * inv;
        dir.y = dir.y * inv;
        ((void (*)(void *, s32)) destroySubobject)(followerObj, -1);
      }
      setupGroundCameraFrame(camFrame, &pos.x, &dir.x);
      speed = ((Obj2_FFEC *) startPosObj)->o8(str_speed, sZeroScale);
      scale = lbl_80561A10 * speed;
      *((float *) (((char *) camFrame) + 0x30)) = (*((float *) (((char *) camFrame) + 0x18))) * scale;
      *((float *) (((char *) camFrame) + 0x34)) = (*((float *) (((char *) camFrame) + 0x1C))) * scale;
      *((float *) (((char *) camFrame) + 0x38)) = (*((float *) (((char *) camFrame) + 0x20))) * scale;
      return 1;
    }
  }
  return 0;
}
#pragma pop
extern "C" s32 isSceneActive(void);
extern "C" u8 *getLocalizedText(const char *);
extern "C" s32 isSoundObjectPlaying(void);
extern "C" void invalidateWidget(s32);
extern "C" void resetVoiceState(s32);
extern "C" s32 getCarStateCounter(s32);
extern "C" s32 getGradeRank(s32);
extern "C" s32 isChallengeTaskActive(void);
extern "C" s32 activateNearbyRecords(void);
extern "C" s32 countGroupEntriesPassed(void *, s32);
extern "C" s32 countMatchingModelEntries(void *);
extern "C" void refreshRingSetMapMarker(void *);
extern "C" void resetChallengeSetEntry(void *, s32);
extern "C" f32 readCurrentGameTime(void);
extern "C" void formatRingSetStatusText(void *, void *, s32);
extern "C" s32 getRecordPlayerCount(void);
extern "C" f32 getGreenFlagTimeRemaining(void);
extern "C" void pushAwardIfEnabled(s32, s32, s32);
extern "C" void pushAwardsRaceTimeIfEnabled(s32, s32, f32);
extern "C" u8 isRingEntryPassed(void *);
extern "C" s32 getRingEntryObject(void *);
extern "C" f32 readFloatValue(f32 *);
extern "C" s32 getCarSlotIndex(void *);
extern "C" void advanceRouteWaypoint(void *, void *);
extern "C" void fn_8016DE20(void *);
extern "C" void fn_802E317C(const char *);
extern "C" void fn_8016B964(void *, s32, s32, s32);
extern "C" void fn_8016E1B4(void *, s32);
extern "C" char gRingChallengeStrings[];
extern "C" u8 lbl_8055A20C;
extern "C" f32 sCurrentGameTime;
extern "C" f32 sZeroScale;
extern "C" f32 lbl_80561984;
extern "C" f32 lbl_805619A8;
extern "C" f32 lbl_805619AC;
extern "C" f32 lbl_805619B0;
extern "C" f32 lbl_805619C8;
extern "C" f32 lbl_805619CC;
extern "C" f32 lbl_805619D0;
extern "C" f32 lbl_805619E0;
extern "C" f32 lbl_80561A14;
extern "C" f32 lbl_80561A18;
extern "C" f32 lbl_80561A1C;
#pragma cplusplus on
#pragma dont_inline on
extern "C" __declspec(section ".data") f32 s_floatEpsilon;
extern "C" void fn_80170414(void *arg0) {
    void *p;
    s32 * __repair_hoisted;

    u32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    register f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 var_f29;
    f32 var_f30;
    f32 var_f4;
    f32 var_f7;
    s32 temp_r0;
    s32 *temp_r3_4;
    s32 temp_r0_2;
    register s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r22;
    s32 temp_r22_2;
    s32 temp_r23;
    s32 temp_r23_2;
    s32 temp_r23_3;
    s32 temp_r24;
    s32 temp_r3_10;
    s32 temp_r3_3;
    register s32 temp_r3_8;
    s32 temp_r3_9;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_6;
    s32 temp_r5;
    int temp_r5_2;
    s32 temp_r6;
    register s32 temp_r6_2;
    s32 temp_r8;
    s32 var_r0;
    s32 var_r26;
    s32 var_r27;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r5_3;
    s32 var_r5_4;
    s32 var_r5_5;
    s32 var_r5_6;
    s32 var_r5_7;
    u8 *var_r3;
    u8 *var_r3_2;
    u8 *var_r3_3;
    u8 *var_r4;
    u8 *var_r4_2;
    u8 *var_r4_3;
    u8 *var_r6;
    u8 *var_r6_2;
    u8 *var_r6_3;
    u8 *var_r6_4;
    u8 *var_r6_5;
    u8 *var_r6_6;
    u8 temp_r3_5;
    u8 temp_r3_6;
    u8 temp_r3_7;
    u8 temp_r4_4;
    u8 temp_r4_5;
    void *temp_r3;
    void *temp_r3_12;
    void *temp_r3_13;
    void *temp_r3_2;
    void *temp_r4_7;

    temp_f1 = getGreenFlagTimeRemaining();
    if (((s32) (*(u8 *)((char *)(arg0) + 0xA8)) == 0) && (temp_f1 < lbl_805619A8)) {
        (*(u8 *)((char *)(arg0) + 0xA8)) = 1U;
        if (((void *) (*(void **)((char *)(arg0) + 0xA4)) != 0) && (isChallengeTaskActive() == 0) && (getRecordPlayerCount() == 1) && (isSceneActive() == 0)) {
            temp_r3 = (*(void **)((char *)(arg0) + 0xA4));
            (*(s8 *)((char *)(temp_r3) + 0x49)) = 1;
            (*(s8 *)((char *)(temp_r3) + 0x4B)) = 0;
            (*(s8 *)((char *)(temp_r3) + 0x4A)) = 0;
        }
    }
    temp_f29 = sCurrentGameTime;
    __repair_hoisted = (*(s32 **)((char *)(arg0) + 0x4C));
    if ((temp_f29 > ((TObj4C *)arg0)->d12()) && ((s32) (*(s32 *)((char *)(arg0) + 0x68)) > 0)) {
        var_r26 = 0;
        temp_f29_2 = lbl_80561A14;
        temp_f29 = sZeroScale;
        var_r27 = 0;
        while (var_r26 < (s32) (*(s32 *)((char *)(arg0) + 8))) {
            if (((TObj4C *)arg0)->d7() == 0) {
                temp_r3_2 = *(void **)(*(u8 **)((u8 *)arg0 + 4) + var_r27);
                if ((s32) (*(u8 *)((char *)(temp_r3_2) + 8)) != 0) {
                    (*(f32 *)((char *)(temp_r3_2) + 0xC)) = (f32) ((*(f32 *)((char *)(temp_r3_2) + 0xC)) + temp_f29_2);
                }
                temp_r23 = *(s32 *)(*(u8 **)((u8 *)arg0 + 4) + (u32)var_r27);
                formatRingSetStatusText((u8 *)arg0 + 0x30, &sp8, 0x1E);
                if ((isRingEntryPassed((void *)temp_r23) == 0) && ((s32) (*(u8 *)((char *)(arg0) + 0x79)) == 0)) {
                    temp_r22 = getRingEntryObject((void *)temp_r23);
                    temp_f30 = readFloatValue((f32 *)((u8 *)arg0 + 0x38));
                    *(f32 *)(ringChallengeRecordAddr(__repair_hoisted, (*(s32 *)((char *)(arg0) + 0x5C))) + 3) = temp_f30;
                    getCarSlotIndex((void *)temp_r22);
                    temp_r23_2 = activateNearbyRecords();
                    temp_r3_3 = countGroupEntriesPassed(&sp8, getCarSlotIndex((void *)temp_r22));
                    if ((temp_r3_3 == 0) && ((s32) (*(u8 *)((char *)(arg0) + 0x7A)) == 0)) {
                        (*(u8 *)((char *)(arg0) + 0x7A)) = 1U;
                        resetRingSetModels((u8 *)arg0 + 0x30);
                    }
                    if (((s32) (*(u8 *)((char *)(arg0) + 0x7A)) != 0) && ((s32) (*(s32 *)((char *)(arg0) + 0x54)) == -1)) {
                        refreshRingSetMapMarker((u8 *)arg0 + 0x30);
                    }
                    if (((0 < temp_r23_2) || (temp_r3_3 == countMatchingModelEntries(&sp8)) || ((temp_r3_3 > 0) && (getCarStateCounter(temp_r22) > 1))) && ((s32) (*(u8 *)((char *)(arg0) + 0x7A)) != 0)) {
                        temp_f30_2 = readCurrentGameTime();
                        *(f32 *)(ringChallengeRecordAddr((*(s32 **)((char *)(arg0) + 0x4C)), (*(s32 *)((char *)(arg0) + 0x5C))) + 2) = temp_f30_2;
                        resetChallengeSetEntry((u8 *)arg0 + 0x30, (*(s32 *)((char *)(arg0) + 0x5C)));
                        if (temp_r23_2 > 0) {
                            *(s8 *)ringChallengeRecordAddr((*(s32 **)((char *)(arg0) + 0x4C)), (*(s32 *)((char *)(arg0) + 0x5C))) = 1;
                            (*(s32 *)((char *)(arg0) + 0x64)) = (s32) (*(s32 *)((char *)(arg0) + 0x60));
                            temp_r5 = *(s32 *)(ringChallengeRecordAddr((*(s32 **)((char *)(arg0) + 0x4C)), (*(s32 *)((char *)(arg0) + 0x5C))) + 1);
                            temp_r0 = (*(s32 *)((char *)(arg0) + 0x74)) + 1;
                            (*(s32 *)((char *)(arg0) + 0x74)) = temp_r0;
                            (*(s32 *)((char *)(arg0) + 0x60)) = (s32) ((*(s32 *)((char *)(arg0) + 0x60)) + temp_r5);
                            if (temp_r0 > 2) {
                                (*(s32 *)((char *)(arg0) + 0x74)) = 2;
                            }
                            if ((s32) (*(s32 *)((char *)(arg0) + 0x7C)) != 0) {
                                if (isSoundObjectPlaying() != 0) {
                                    resetVoiceState((*(s32 *)((char *)(arg0) + 0x7C)));
                                }
                                invalidateWidget((*(s32 *)((char *)(arg0) + 0x7C)));
                            }
                            if ((s32) (*(s32 *)((char *)(arg0) + 0x80)) != 0) {
                                if (isSoundObjectPlaying() != 0) {
                                    resetVoiceState((*(s32 *)((char *)(arg0) + 0x80)));
                                }
                                invalidateWidget((*(s32 *)((char *)(arg0) + 0x80)));
                            }
                            if (((*(s32 *)(ringChallengeRecordAddr((*(s32 **)((char *)(arg0) + 0x4C)), (*(s32 *)((char *)(arg0) + 0x5C))) + 1) == 0xA) || (*(s32 *)(ringChallengeRecordAddr((*(s32 **)((char *)(arg0) + 0x4C)), (*(s32 *)((char *)(arg0) + 0x5C))) + 1) == 0xF)) && ((void *) (*(void **)((char *)(arg0) + 0x84)) != 0)) {
                                invalidateWidget((*(s32 *)((char *)(arg0) + 0x84)));
                            }
                        } else {
                            temp_r0_2 = (*(s32 *)((char *)(arg0) + 0x74)) - 1;
                            (*(s32 *)((char *)(arg0) + 0x74)) = temp_r0_2;
                            if (0 > temp_r0_2) {
                                (*(s32 *)((char *)(arg0) + 0x74)) = 0;
                            }
                        }
                        temp_r4 = (*(s32 *)((char *)(arg0) + 0x5C));
                        if (temp_r4 < (s32) ((*(s32 *)((char *)(arg0) + 0x68)) - 1)) {
                            (*(u8 *)((char *)(arg0) + 0x7A)) = 0U;
                            (*(s32 *)((char *)(arg0) + 0x5C)) = (s32) (temp_r4 + 1);
                            temp_r24 = ringChallengePointValue((u8 *)arg0 + 0x30);
                            *(s32 *)(ringChallengeRecordAddr((*(s32 **)((char *)(arg0) + 0x4C)), (*(s32 *)((char *)(arg0) + 0x5C))) + 1) = temp_r24;
                            activateSelectedRingSet((u8 *)arg0 + 0x30);
                        } else {
                            (*(u8 *)((char *)(arg0) + 0x78)) = 1U;
                            (*(u8 *)((char *)(arg0) + 0x79)) = 1U;
                        }
                    } else {
                        advanceRouteWaypoint((void *)getRingSetEntry((s32 *)*(void **)((u8 *)arg0 + 0x48), *(s32 *)((u8 *)arg0 + 0x5C)), (void *)temp_r22);
                    }
                } else if ((s32) (*(s32 *)((char *)(arg0) + 0x54)) != -1) {
                    releaseSetMapMarkerHandle((u8 *)arg0 + 0x30);
                }
            }
            temp_r4_2 = (*(s32 *)((char *)(arg0) + 0x64));
            temp_r3_4 = *(s32 **)(*(u8 **)((u8 *)arg0 + 4) + var_r27);
            if ((s32) *temp_r3_4 != temp_r4_2) {
                *temp_r3_4 = temp_r4_2;
            }
            if (((s32) (*(u8 *)((char *)(arg0) + 0x9C)) != 0) && ((s32) (*(u8 *)((char *)(arg0) + 0x79)) != 0)) {
                if ((*(f32 *)((char *)(arg0) + 0xA0)) < temp_f29) {
                    (*(f32 *)((char *)(arg0) + 0xA0)) = (f32) sCurrentGameTime;
                }
                if ((s32) (*(u8 *)((char *)(arg0) + 0x78)) != 0) {
        p = arg0;
                    var_r5 = 0x14;
                    var_r3 = getLocalizedText(gRingChallengeStrings + 0x744);
                    var_r6 = (u8 *)p + 0x15E;
loop_59:
                    var_r5_2 = *var_r3;
                    ++var_r3;
                    *var_r6 = var_r5_2;
                    var_r6 += 1;
                    if ((s8) var_r5_2 != 0) {
                        var_r5 -= 1;
                        if (var_r5 <= 0) {
                            (*(s8 *)((char *)(var_r6) + -1)) = 0;
                        } else {
                            goto loop_59;
                        }
                    }
                    var_r3_2 = getLocalizedText(gRingChallengeStrings + 0x768);
                    var_r5_2 = 0x14;
                    var_r6_2 = (u8 *)p + 0x172;
loop_63:
                    temp_r4_4 = *var_r3_2;
                    var_r3_2 += 1;
                    *var_r6_2 = temp_r4_4;
                    var_r6_2 += 1;
                    if ((s8) temp_r4_4 != 0) {
                        var_r5_2 -= 1;
                        if (var_r5_2 <= 0) {
                            (*(s8 *)((char *)(var_r6_2) + -1)) = 0;
                        } else {
                            goto loop_63;
                        }
                    }
                    var_r6_3 = (u8 *)p + 0x186;
                    var_r4 = (u8 *)&lbl_8055A20C;
                    var_r5_3 = 0x14;
loop_67:
                    temp_r3_5 = *var_r4;
                    var_r4 += 1;
                    *var_r6_3 = temp_r3_5;
                    var_r6_3 += 1;
                    if ((s8) temp_r3_5 != 0) {
                        var_r5_3 -= 1;
                        if (var_r5_3 <= 0) {
                            (*(s8 *)((char *)(var_r6_3) + -1)) = 0;
                        } else {
                            goto loop_67;
                        }
                    }
                } else {
        p = arg0;
                    var_r3_3 = getLocalizedText(gRingChallengeStrings + 0x78C);
                    var_r5_4 = 0x14;
                    var_r6_4 = (u8 *)p + 0x186;
loop_72:
                    temp_r4_5 = *var_r3_3;
                    var_r3_3 += 1;
                    *var_r6_4 = temp_r4_5;
                    var_r6_4 += 1;
                    if ((s8) temp_r4_5 != 0) {
                        var_r5_4 -= 1;
                        if (var_r5_4 <= 0) {
                            (*(s8 *)((char *)(var_r6_4) + -1)) = 0;
                        } else {
                            goto loop_72;
                        }
                    }
                    var_r6_5 = (u8 *)p + 0x15E;
                    var_r4_2 = (u8 *)&lbl_8055A20C;
                    var_r5_5 = 0x14;
loop_76:
                    temp_r3_6 = *var_r4_2;
                    var_r4_2 += 1;
                    *var_r6_5 = temp_r3_6;
                    var_r6_5 += 1;
                    if ((s8) temp_r3_6 != 0) {
                        var_r5_5 -= 1;
                        if (var_r5_5 <= 0) {
                            (*(s8 *)((char *)(var_r6_5) + -1)) = 0;
                        } else {
                            goto loop_76;
                        }
                    }
                    var_r6_6 = (u8 *)p + 0x172;
                    var_r4_3 = (u8 *)&lbl_8055A20C;
                    var_r5_6 = 0x14;
loop_80:
                    temp_r3_7 = *var_r4_3;
                    var_r4_3 += 1;
                    *var_r6_6 = temp_r3_7;
                    var_r6_6 += 1;
                    if ((s8) temp_r3_7 != 0) {
                        var_r5_6 -= 1;
                        if (var_r5_6 <= 0) {
                            (*(s8 *)((char *)(var_r6_6) + -1)) = 0;
                        } else {
                            goto loop_80;
                        }
                    }
                }
                temp_f0 = (*(f32 *)((char *)(p) + 0x38));
                temp_r23_3 = (*(s32 *)((char *)(p) + 0x60));
                pushAwardIfEnabled(var_r26, temp_r23_3 + (s32) temp_f0, getGradeRank(temp_r23_3 + (s32) temp_f0));
                pushAwardsRaceTimeIfEnabled(var_r26, 1, (*(f32 *)((char *)(p) + 0x38)));
                (*(u8 *)((char *)(p) + 0x9C)) = 0U;
            }
            var_r27 += 4;
            var_r26 += 1;
        }
        if ((s32) (*(u8 *)((char *)(arg0) + 0x79)) == 0) {
            temp_f1_2 = (*(f32 *)((char *)(arg0) + 0x58)) + lbl_80561A14;
            (*(f32 *)((char *)(arg0) + 0x58)) = temp_f1_2;
            if (temp_f1_2 > lbl_80561A18) {
                (*(f32 *)((char *)(arg0) + 0x58)) = (f32) sZeroScale;
            }
            if (*(f32 *)((u8 *)arg0 + 0x38) <= sZeroScale) {
                *(u8 *)((u8 *)arg0 + 0x79) = 1;
            } else if (!(getGreenFlagTimeRemaining() <= sZeroScale)) {
                *(f32 *)((u8 *)arg0 + 0x38) -= lbl_80561A14;
            }
        }
        temp_r3_8 = (*(s32 *)((char *)(arg0) + 0x5C));
        if (0 < temp_r3_8) {
            var_r5_7 = temp_r3_8 - 1;
            if ((s32) (*(u8 *)((char *)(arg0) + 0x78)) != 0) {
                var_r5_7 = temp_r3_8;
            }
            temp_r6 = (*(s32 *)((char *)(arg0) + 0x60));
            temp_r4_6 = (*(s32 *)((char *)(arg0) + 0x64));
            if (temp_r6 > temp_r4_6) {
                temp_r0_3 = var_r5_7 * 0x10;
                temp_r3_9 = *(*(s32 **)((char *)(arg0) + 0x4C));
                if ((s32) *(s32 *)((u8 *)temp_r3_9 + temp_r0_3) != 0) {
                    temp_r8 = ((s32 (*)[0x4]) (s32)temp_r3_9)[var_r5_7][0x1];
                    var_f7 = lbl_80561984;
                    temp_f2 = lbl_805619B0 + (lbl_805619CC + (lbl_805619C8 * (f32) temp_r8)) + (lbl_805619C8 * (f32) (temp_r8 - (temp_r6 - temp_r4_6)));
                    temp_f0_2 = ((sCurrentGameTime - ((f32 (*)[0x4]) temp_r3_9)[var_r5_7][0x2]) - temp_f2) / ((lbl_805619D0 + temp_f2) - temp_f2);
                    if (var_f7 < temp_f0_2) {
                        var_f7 = temp_f0_2;
                        temp_f0_2 = var_f7;
                    }
                    if (var_f7 > sZeroScale) {
                        var_f7 = sZeroScale;
                    }
                    temp_r3_10 = (s32) (sZeroScale + (var_f7 * lbl_80561984));
                    if (temp_r3_10 != 0) {
                        temp_r4_7 = (*(void **)((char *)(arg0) + 0x88));
                        temp_r3_10 = (*(s32 *)((char *)(arg0) + 0x64)) + temp_r3_10;
                        (*(s32 *)((char *)(arg0) + 0x64)) = temp_r3_10;
                        if ((temp_r4_7 != 0) && ((s32) (*(u8 *)((char *)(temp_r4_7) + 0x19)) == 0) && (temp_r3_10 != (s32) (*(s32 *)((char *)(arg0) + 0x60)))) {
                            (*(s8 *)((char *)(temp_r4_7) + 0x4A)) = 0;
                            (*(s8 *)((char *)(temp_r4_7) + 0x4B)) = 1;
                            (*(s8 *)((char *)(temp_r4_7) + 0x49)) = 1;
                        }
                        if ((s32) (*(s32 *)((char *)(arg0) + 0x64)) == (s32) (*(s32 *)((char *)(arg0) + 0x60))) {
                            temp_r3_12 = (*(void **)((char *)(arg0) + 0x88));
                            if ((temp_r3_12 != 0) && ((s32) (*(u8 *)((char *)(temp_r3_12) + 0x19)) != 0)) {
                                (*(s8 *)((char *)(temp_r3_12) + 0x4A)) = 1;
                                (*(s8 *)((char *)(temp_r3_12) + 0x4C)) = 0;
                            }
                        }
                    }
                }
            }
            if ((void *) (*(void **)((char *)(arg0) + 0x84)) != 0) {
                var_r5_7 = var_r5_7 * 0x10;
                temp_r0_4 = *(*(s32 **)((char *)(arg0) + 0x4C));
                if ((s32) *(s32 *)((u8 *)temp_r0_4 + var_r5_7) != 0) {
                    var_f30 = sZeroScale;
                    temp_r0_5 = (*(s32 *)((char *)(((u8 *)temp_r0_4 + var_r5_7)) + 4));
                    var_f29 = var_f30;
                    switch (temp_r0_5) {
                    case 5:
                        var_r0 = 0;
                        break;
                    case 10:
                        var_r0 = 1;
                        break;
                    case 15:
                        var_r0 = 2;
                        break;
                    default:
                        Abend_Panic(gRingChallengeStrings + 0x7A8);
                        var_r0 = 0;
                        break;
                    }
                    switch (var_r0) {
                    case 1:
                        var_f30 = lbl_805619AC;
                        var_f29 = lbl_80561984;
                        break;
                    case 2:
                        var_f30 = lbl_80561984;
                        var_f29 = lbl_805619E0;
                        break;
                    }
                    if (var_f30 != sZeroScale) {
                        var_f4 = lbl_80561984;
                        temp_f0_3 = ((sCurrentGameTime - *(f32 *)((u8 *)*(*(s32 **)((char *)(arg0) + 0x4C)) + var_r5_7 + 8)) - sZeroScale) / (var_f29 - sZeroScale);
                        if (var_f4 < temp_f0_3) {
                            var_f4 = temp_f0_3;
                        }
                        if (var_f4 > sZeroScale) {
                            var_f4 = sZeroScale;
                        }
                        temp_r3_13 = (*(void **)((char *)(arg0) + 0x84));
                        temp_f1_3 = var_f30 + (var_f4 * (sZeroScale - var_f30));
                        if (temp_f1_3 != (*(f32 *)((char *)(temp_r3_13) + 8))) {
                            (*(s8 *)((char *)(temp_r3_13) + 0x4D)) = 1;
                            (*(f32 *)((char *)(temp_r3_13) + 8)) = temp_f1_3;
                        }
                    }
                }
            }
        }
    }
    if ((((TObj4C *)arg0)->d7() != 0) && !((sCurrentGameTime - (*(f32 *)((char *)(arg0) + 0xA0))) < lbl_80561A1C)) {
        temp_r5_2 = (*(s32 *)((char *)(arg0) + 0x60));
        temp_r6_2 = (s32) (*(f32 *)((char *)(arg0) + 0x38));
        updateRingChallengeResults((CrushRoundState8016B964 *)((u8 *)arg0 + 0xAC), temp_r5_2 + temp_r6_2, temp_r5_2, temp_r6_2);
    }
}
#pragma dont_inline reset
#pragma cplusplus off

extern f64 mslSqrt(f32, f32, f32, f32, f32);
#pragma use_lmw_stmw off
/* Advance the route's waypoint index when the vehicle enters the next waypoint's
 * radius: compare the waypoint XZ (+0x24/+0x2C) to the vehicle XZ (+0x60/+0x68),
 * and if within the waypoint's radius (+0x34) clear the old waypoint's active flag
 * (+0x30), bump the index and set the new waypoint's flag. */
void advanceRouteWaypoint(void *route, void *vehicle) {
    u8 *waypoints;
    u8 *nextPoint;
    s32 index;
    s32 next;
    struct { f32 x, z; } nextPos, vehiclePos, delta;
    f32 distance;
    f32 radius;
    index = *(s32 *)((u8 *)route + 0x10);
    next = index + 1;
    if (next < *(s32 *)(*(u8 **)((u8 *)route + 4) + 4)) {
        waypoints = *(u8 **)*(void **)((u8 *)route + 4);
        nextPoint = waypoints + (index + 1) * 0x38;
        nextPos.x = *(f32 *)(nextPoint + 0x24);
        nextPos.z = *(f32 *)(nextPoint + 0x2C);
        vehiclePos.x = *(f32 *)((u8 *)vehicle + 0x60);
        vehiclePos.z = *(f32 *)((u8 *)vehicle + 0x68);
        delta.x = nextPos.x - vehiclePos.x;
        delta.z = nextPos.z - vehiclePos.z;
        distance = (f32)mslSqrt(delta.x * delta.x + delta.z * delta.z, vehiclePos.z, vehiclePos.x, delta.x, delta.z);
        radius = *(f32 *)(nextPoint + 0x34);
        if (distance < radius) {
            *(u8 *)(waypoints + index * 0x38 + 0x30) = 0;
            *(s32 *)((u8 *)route + 0x10) = next;
            *(u8 *)(*(u8 **)*(void **)((u8 *)route + 4) + next * 0x38 + 0x30) = 1;
        }
    }
}
#pragma use_lmw_stmw on
/* Read the car index/id at +0x1EC of the given vehicle object (sibling getter
 * of the TObj4C accessor family readFloatValue/88/90). */
/* Return the car's slot/element index stored at +0x1EC of the vehicle object. */ s32 getCarSlotIndex(void *vehicle) { return *(s32 *)((u8 *)vehicle + 0x1ec); }

/* Return the float stored at *valuePtr (simple accessor used on the ring-set object's +0x38 float field). */ f32 readFloatValue(f32 *ptr) {
    /* Return the float value pointed to by ptr (identity accessor kept as a separate function). */
    return *ptr;
}

extern s32 getRegisteredObject(s32);
/* Resolve a list entry to the object it names: take the object-table index stored at
 * +4 of the entry and look it up in the 8-entry global object table (getRegisteredObject),
 * which holds the vehicle/player registered at each index (0 if out of range). */
/* Resolve a ring-set entry to its vehicle object via the entry's object-table index at +4. */ s32 getRingEntryObject(void *entry) {
    return getRegisteredObject(*(s32 *)((u8 *)entry + 4));
}

/* Read the byte flag at +8 of an item/entry object handled by the TObj4C
 * accessor family (getCarSlotIndex/80/88 are its sibling field getters). */
/* Return the passed/collected flag byte at +8 of a ring-set entry. */ u8 isRingEntryPassed(void *entry) { return *(u8 *)((u8 *)entry + 8); }

extern char gRingChallengeStrings[];
extern char lbl_80330AEC[];
extern char sObjectFileName[];
extern char sObjectFileNumberedName[];
extern f32 sZeroScale;
extern void Abend_Panic(const char *, ...);
/* Format a status label for the ring set's difficulty kind (field 0x44) and ring
 * count (field 0x2C) into buffer: "set_%i_5" / "set_%i_10" / "set_%i_15";
 * panics on an unknown kind with the "Unknown difficulty specification" message. */
void formatRingSetStatusText(void *ringSet, void *buffer, s32 bufferSize) {
    register const char *strings = gRingChallengeStrings;
    s32 kind = *(s32 *)((u8 *)ringSet + 0x44);

    switch (kind) {
    case 0:
        ((void (*)(void *, s32, const char *, ...))boundedSprintf)(
            buffer, bufferSize, SET_FMT_5, *(s32 *)((u8 *)ringSet + 0x2c));
        break;
    case 1:
        ((void (*)(void *, s32, const char *, ...))boundedSprintf)(
            buffer, bufferSize, SET_FMT_10, *(s32 *)((u8 *)ringSet + 0x2c));
        break;
    case 2:
        ((void (*)(void *, s32, const char *, ...))boundedSprintf)(
            buffer, bufferSize, SET_FMT_15, *(s32 *)((u8 *)ringSet + 0x2c));
        break;
    default:
        Abend_Panic(SET_BAD_DIFFICULTY);
        break;
    }
}

/* Return whether the global scene flag is set and the object is active but not in its disabled state. */
/* True when the arena event is active and the master's countdown-done flag (+0x79) is set while its enabled flag (+0x9C) is cleared: the round has fully ended */ s32 isRingChallengeRoundOver(void *obj) {
    s32 result = 0;
    if (isArenaEventActive() != 0 && *((u8 *)obj + 0x79) != 0 && *((u8 *)obj + 0x9C) == 0) {
        result = 1;
    }
    return result;
}

#pragma cplusplus on
extern "C" s32 isRingChallengeRoundEnded(void *object) {
    /* Returns nonzero if the ring-challenge object is active and its round state
       at +0xAC (CrushRoundState8016B964) has ended (state == 2). */
    if (((TObj4C *)object)->d7() != 0) {
        return ((CrushRoundState8016B964 *)((u8 *)object + 0xAC))->state == 2;
    }
    return 0;
}
#pragma cplusplus off
/* Constant predicate stub: always returns 1 (true), reached through a dispatch table. */ u32 alwaysTrueStubF(void) {
    /* Constant predicate (returns 1 / true); likely a virtual getter reached through a dispatch table. */
    return 1;
}

extern f32 lbl_80561A1C;
extern s32 applyEffectTimeline(s32, s32);
extern s32 showContinueMenu(void);
#pragma cplusplus on
class CountdownObject {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
    virtual void f16(); virtual void callback(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23();
    virtual s32 isActive();
};
/* Deadline hook: when the countdown deadline (+0xA0) is less than 2.25s away, fire the
 * virtual callback; otherwise fire it only when the flag at +0xB4 is set, and evaluate
 * the effect timeline stored at +0xB8 when one is assigned. Show the continue menu while
 * the object is still active, then return 1 unless its state at +0xAC equals 4. */
/* Fire the countdown object's virtual callback when its deadline (+0xA0) is under 2.25s away (else only if the +0xB4 flag is set, plus its +0xB8 effect timeline), show the continue menu while active, and return 1 unless its +0xAC state equals 4. */ extern "C" u32 updateDeadlineCallbackState(const void *self) {
    s32 stateValue;
    const u8 *objBytes = (const u8 *)self;
    if ((sCurrentGameTime - *(const f32 *)(objBytes + 0xA0)) < 2.25f) {
        ((CountdownObject *)(void *)self)->callback();
    } else {
        if (*(const u8 *)(objBytes + 0xB4) != 0)
            ((CountdownObject *)(void *)self)->callback();
        if (*(const s32 *)(objBytes + 0xB8) != 0)
            applyEffectTimeline(*(const s32 *)(objBytes + 0xB8), 0);
    }
    if (((CountdownObject *)(void *)self)->isActive() != 0)
        showContinueMenu();
    stateValue = *(const s32 *)(objBytes + 0xAC);
    return (u32)((4 - stateValue) | (stateValue - 4)) >> 31;
}
#pragma cplusplus reset

extern s32 syncArtAnimTimes(void);
#pragma cplusplus on
extern "C" s32 handleTimedAction(void *obj, s32 unused, s32 actionId) {
    /* Handles action 0x58 or advances the object's timed state: when a countdown in
     * state 1 is near its end, fire the timer callback, activate four child objects
     * and rewind the start time; reports whether the action was handled. */
    struct Query {
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
        virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
        virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
        virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
        virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23();
        virtual s32 query();
    };
    s32 timerState;
    f32 startTime;
    f32 gameTime;

    if (((Query *)obj)->query() != 0 && actionId == 0x58) {
        if (*(volatile s32 *)((u8 *)obj + 0xAC) == 2)
            *(u8 *)((u8 *)obj + 0xB5) = 1;
        return 1;
    }
    if (*(volatile s32 *)((u8 *)obj + 0xAC) != 0) {
        gameTime = sCurrentGameTime;
        timerState = *(volatile s32 *)((u8 *)obj + 0xAC);
        if (timerState == 1 && *(u8 *)((u8 *)obj + 0xBC) == 0) {
            startTime = *(f32 *)((u8 *)obj + 0xB0);
            if (startTime > sZeroScale && gameTime - startTime < lbl_80561984) {
                register void *timerHandle;
                void *child;
                timerHandle = *(void **)((u8 *)obj + 0xB8);
                *(u8 *)((u8 *)obj + 0xBC) = 1;
                if (timerHandle != 0)
                    syncArtAnimTimes();
                child = *(void **)((u8 *)obj + 0xC0);
                if (child != 0) {
                    *(u8 *)((u8 *)child + 0x4A) = 1;
                    *(u8 *)((u8 *)child + 0x4C) = 0;
                }
                child = *(void **)((u8 *)obj + 0xC4);
                if (child != 0) {
                    *(u8 *)((u8 *)child + 0x4A) = 1;
                    *(u8 *)((u8 *)child + 0x4C) = 0;
                }
                child = *(void **)((u8 *)obj + 0xD4);
                if (child != 0) {
                    *(u8 *)((u8 *)child + 0x4A) = 1;
                    *(u8 *)((u8 *)child + 0x4C) = 0;
                }
                child = *(void **)((u8 *)obj + 0xD8);
                if (child != 0) {
                    *(u8 *)((u8 *)child + 0x4A) = 1;
                    *(u8 *)((u8 *)child + 0x4C) = 0;
                }
                {
                    f32 windowLength;
                    f32 now;
                    s32 zero;
                    now = sCurrentGameTime;
                    zero = 0;
                    windowLength = lbl_80561984;
                    if ((*(volatile u8 *)((u8 *)obj + 0xB4) = zero) == 0)
                        *(f32 *)((u8 *)obj + 0xB0) = now - windowLength;
                }
            }
        }
        return 1;
    }
    return 0;
}
#pragma cplusplus reset
/* Nonzero while the challenge master's countdown is still running: the
   finished flag at +0x79 stays clear until the timer at +0x38 runs out. */
s32 isChallengeCountdownActive(void *challenge) {
    typedef struct {
        u8 _pad[0x79];
        u8 countdownFinished;
    } ChallengeCountdown;
    return ((ChallengeCountdown *)challenge)->countdownFinished == 0;
}

/* Member callback: ignores the object and forwards the slot index to the per-slot request builder. */
/* Member callback that ignores the object and forwards the slot index to Deity_submitSlotRequest. */ void requestDeitySlotThunk(void *self, s32 slotIndex) {
    Deity_submitSlotRequest((void *)slotIndex);
}

extern void setupWaypointCameraFrame(void *, void *);
extern f32 lbl_80561A20;
extern f32 lbl_80561A24;
#pragma push
#pragma opt_common_subs off
/* Compute/update output transform (arg2) from this object's active sub-record:
   clear the selected item's flags, validate the current entry/record, copy base
   transform via setupWaypointCameraFrame, scale its position (x/y/z by 26.666666) and adjust
   Y offset (+7.625); returns 1 on success, 0 if no valid record. */
/* Clear the given player's waypoint progress (state +8 = 0, timer +0xC = 0) and, when its current route entry still has an active waypoint, build the transform outTransform of the following waypoint: base transform from the waypoint record, facing direction scaled by 26.666666 into +0x30..+0x38, and +7.625 added to Y. Returns 1 when a waypoint was used, 0 otherwise. */ s32 computeNextWaypointTransform(void *self, s32 playerIndex, void *outTransform) {
    s32 setIndex;
    register void *playerState;
    register void *waypointSet;
    register void *waypoint;
    s32 currentWaypoint;
    void *list;
    f32 dirX;
    f32 scaledDirX;
    f32 waypointScale;

    playerState = ((void **)M2C_FIELD(self, void **, 4))[playerIndex];
    M2C_FIELD(playerState, u8 *, 8) = 0;
    M2C_FIELD(playerState, f32 *, 0xC) = 0.0f;
    setIndex = M2C_FIELD(self, s32 *, 0x5C);
    if (setIndex < M2C_FIELD(self, s32 *, 0x6C)) {
        list = M2C_FIELD(self, void **, 0x48);
        waypointSet = (u8 *)M2C_FIELD(list, void **, 0) + setIndex * 0x14;
        list = M2C_FIELD(waypointSet, void **, 4);
        if (list != 0 && M2C_FIELD(list, s32 *, 4) > 0 &&
            *((u8 *)M2C_FIELD(list, void **, 0) +
              *(volatile s32 *)((u8 *)waypointSet + 0x10) * 0x38 + 0x30) != 0) {
            void *waypointList = *(void * volatile *)((u8 *)waypointSet + 4);
            currentWaypoint = *(volatile s32 *)((u8 *)waypointSet + 0x10);
            if (currentWaypoint + 1 < M2C_FIELD(waypointList, s32 *, 4))
                waypoint = (u8 *)M2C_FIELD(waypointList, void * volatile *, 0) + (currentWaypoint + 1) * 0x38;
            else
                waypoint = (u8 *)M2C_FIELD(waypointList, void * volatile *, 0) + currentWaypoint * 0x38;
            setupWaypointCameraFrame(outTransform, waypoint);
            dirX = *(volatile f32 *)((u8 *)waypoint + 0x18);
            waypointScale = 26.666666f;
            scaledDirX = dirX * waypointScale;
            *(f32 *)((u8 *)outTransform + 0x30) = scaledDirX;
            *(f32 *)((u8 *)outTransform + 0x34) = *(f32 *)((u8 *)waypoint + 0x1C) * waypointScale;
            *(f32 *)((u8 *)outTransform + 0x38) = *(f32 *)((u8 *)waypoint + 0x20) * waypointScale;
            *(f32 *)((u8 *)outTransform + 0x28) += 7.625f;
            return 1;
        }
        return 0;
    }
    return 0;
}
#pragma pop
extern f32 s_floatEpsilon;
extern f32 lbl_80561A28;
extern f32 PSVECDotProduct(const void *, const void *, f32);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
__declspec(section ".data") extern f32 s_floatEpsilon;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" s32 fn_8017133C(void *arg0, s32 arg1, s8 *arg2) {
    class Base {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual f32 f12();
    };
    class Pcr {
    public:
        virtual void p0(); virtual void p1(); virtual void p2();
        virtual s32 m3();
    };
    register s8 *outFlag = arg2;
    register void *obj;
    register void *holder;
    u32 result;
    register s32 index;
    s32 d;
    register void *data;
    register void *item;
    u32 r25;
    s32 r4v;
    s32 cond;
    void *info;
    void *ent;
    volatile f32 sp1C, sp18, sp14, sp10, spC, sp8;
    f32 x, y, dx, dy;
    f32 v;
    result = 0;
    v = sCurrentGameTime;
    if (v > ((Base *)arg0)->f12() && *(u8 *)((u8 *)arg0 + 0x78) == 0) {
        index = arg1 * 4;
        data = (void *)getRegisteredObject(*(s32 *)((u8 *)(*(void **)((u8 *)*(void **)((u8 *)arg0 + 4) + index)) + 4));
        cond = ((f32)__fabs((f64)*(f32 *)((u8 *)data + 0x2690)) <= s_floatEpsilon);
        if (cond) {
            obj = *(void **)((u8 *)*(void **)((u8 *)arg0 + 4) + index);
            r4v = *(s32 *)((u8 *)arg0 + 0x5C);
            if (r4v < *(s32 *)((u8 *)arg0 + 0x6C)) {
                holder = (u8 *)(**(s32 ***)((u8 *)arg0 + 0x48)) + r4v * 0x14;
                if (*(void **)((u8 *)holder + 4) != 0 &&
                    *(s32 *)((u8 *)*(void **)((u8 *)holder + 4) + 4) > 0 &&
                    *(u8 *)((u8 *)(*(s32 **)*(void **)((u8 *)holder + 4)) + *(s32 *)((u8 *)holder + 0x10) * 0x38 + 0x30) != 0) {
                    data = (void *)getRegisteredObject(*(s32 *)((u8 *)obj + 4));
                    item = (u8 *)(*(s32 **)*(void **)((u8 *)holder + 4)) + *(s32 *)((u8 *)holder + 0x10) * 0x38;
                    x = *(f32 *)((u8 *)data + 0x60);
                    y = *(f32 *)((u8 *)data + 0x68);
                    dx = *(f32 *)((u8 *)item + 0x24) - x;
                    dy = *(f32 *)((u8 *)item + 0x2C) - y;
                    sp10 = *(f32 *)((u8 *)item + 0x24);
                    sp14 = *(f32 *)((u8 *)item + 0x2C);
                    sp18 = x;
                    sp1C = y;
                    sp8 = dx;
                    spC = dy;
                    r25 = ((f32)mslSqrt(dx * dx + dy * dy, y, x, dx, dy) > *(f32 *)((u8 *)item + 0x34)) ? 1 : 0;
                    d = (PSVECDotProduct((u8 *)item + 0x18, (u8 *)data + 0x54, *(f32 *)((u8 *)item + 0x34)) < 0.0f);
                    if (*(s32 *)((u8 *)holder + 0x10) == *(s32 *)((u8 *)*(void **)((u8 *)holder + 4) + 4) - 1 && r25) {
                        *(u8 *)((u8 *)(*(s32 **)*(void **)((u8 *)holder + 4)) + *(s32 *)((u8 *)holder + 0x10) * 0x38 + 0x30) = 0;
                    } else {
                        if (r25 || d) {
                            if (*(u8 *)((u8 *)obj + 8) == 0) {
                                *(u8 *)((u8 *)obj + 8) = 1;
                                *(f32 *)((u8 *)obj + 0xC) = 0.0f;
                            }
                            if (*(f32 *)((u8 *)obj + 0xC) > lbl_80561A28) {
                                *outFlag = 1;
                            } else {
                                *outFlag = 0;
                            }
                        } else {
                            *(u8 *)((u8 *)obj + 8) = 0;
                            *(f32 *)((u8 *)obj + 0xC) = 0.0f;
                            *outFlag = 0;
                        }
                        result = 1;
                        goto done;
                    }
                }
                result = 0;
            } else {
                result = 0;
            }
        done:
            if (result == 0 &&
                *(s32 *)((u8 *)(void *)getRegisteredObject(*(s32 *)((u8 *)(*(void **)((u8 *)*(void **)((u8 *)arg0 + 4) + index)) + 4)) + 0x10) == 0x50434152) {
                info = (void *)getRegisteredObject(*(s32 *)((u8 *)(*(void **)((u8 *)*(void **)((u8 *)arg0 + 4) + index)) + 4));
                if ((((Pcr *)*(void **)((u8 *)info + 0x270C))->m3() & 0x10) &&
                    *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)arg0 + 4) + index) + 8) == 0) {
                    ent = *(void **)((u8 *)*(void **)((u8 *)arg0 + 4) + index);
                    *(u8 *)((u8 *)ent + 8) = 1;
                    *(f32 *)((u8 *)ent + 0xC) = 0.0f;
                } else if (!(((Pcr *)*(void **)((u8 *)info + 0x270C))->m3() & 0x10) &&
                           *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)arg0 + 4) + index) + 8) != 0) {
                    ent = *(void **)((u8 *)*(void **)((u8 *)arg0 + 4) + index);
                    *(u8 *)((u8 *)ent + 8) = 0;
                    *(f32 *)((u8 *)ent + 0xC) = 0.0f;
                }
            }
        }
    }
    return result;
}
extern char gFreestyleValName[];
extern char gArtAnimManagerTag[];
extern void *createSaveObject(const char *);
extern s32 operatorNew(s32, const char *);
extern void *createAnimList(s32);
extern void fn_8016EA9C(void *);
extern void resetRingChallengeRound(void *);
extern s32 getRecordPlayerCount(void);

/* Append one pointer, returning the slot that received it. */
#pragma push
#pragma dont_inline on
#pragma cplusplus on
/* Append *pValue to the PtrVec's data array, advance its count, and return the filled slot. */ void **appendToPtrVec(void *vec, void **__restrict pValue) {
    int index;
    void **data;
    int newIndex;
    /* Append *pValue to the vector's data array, advance its count, and return the filled slot. */
    index = ((PtrVec *)vec)->count;
    data = ((PtrVec *)vec)->data;
    newIndex = index + 1;
    ((PtrVec *)vec)->count = newIndex;
    data[index] = *pValue;
    return &data[index];
}
#pragma pop

#pragma cplusplus reset
