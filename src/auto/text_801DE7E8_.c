// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

__declspec(section ".data") extern int lbl_80339570;
extern int getCurrentIdentSlot(void);
extern void LoadIntOptionValue(int, int*, int*);
extern int gPopupSoundIndex;
extern void *getQuietValueFile(void *);
extern void Abend_Log(const char *, ...);
extern int allocMixerVolumeHandle(void *);
extern void *createSoundObject(void *, int);
extern int stricmp(const char *, const char *);
__declspec(section ".sdata") extern char lbl_8055AE00[];
__declspec(section ".sdata") extern char lbl_8055AE08[];
__declspec(section ".sdata") extern char lbl_8055AE10[];
__declspec(section ".sdata") extern char lbl_8055AE18[];
__declspec(section ".sdata") extern char lbl_8055AE20[];
extern int setIntOption(int, int, int);
extern int gPopupsSeen;
extern int gPopupQueueIndex;
extern int gMixerVolumeHandle;
extern int lbl_8055E9E4;
extern int gPopupSounds[];
extern char gPopupQueue[];
extern char sEffectsVolumeKey[];
extern void *gPopupSound;
extern char gPopupTable[];
extern void releaseTextureRef(void);
extern void releaseMixerVolumeHandle(void *);
extern void releaseValueFile(void);
extern int gSoundStartTimeHi, gSoundStartTimeLo, gPopupId;
extern float gDefaultEffectsVolume;
extern void *memcpy(void *, const void *, unsigned int);
extern unsigned long long KERNEL_GetTimeUs(int);
extern void LoadFloatOption(int, int *, float *);

/* Popup ids: the nine rows of gPopupTable.  Id 8 is the run-time queue pushed by
   pushPopup (level-up and friends); showing it copies the next queued entry into
   row 8, so it repeats for as long as the queue holds entries. */
#define POPUP_QUEUED 8

/* One popup: a row of gPopupTable or an entry of the run-time queue. */
struct PopupEntry {
    unsigned char always;        /* 0x00: show again even when already seen */
    char *message;               /* 0x04: text drawn when there is no callback */
    int arg;                     /* 0x08: value handed to the callback */
    void *text;                  /* 0x0C: message object (drawPopupExtras, shutdownPopups) */
    void *object;                /* 0x10: object drawPopup draws with the popup */
    int state;                   /* 0x14: sound state, -1 once stopped */
    int (*callback)(int, int);   /* 0x18: replaces the default message */
};

/* Header of the run-time popup queue at gPopupQueue, filled by pushPopup. */
struct PopupQueue {
    struct PopupEntry *entries;
    int count;
};

/* The sound object createSoundObject builds (0x70 bytes, see src/auto/text_802062E8.cpp).
   Each flag below queues the matching call on the sound at +0xC when it is next
   updated; Sound3D_update is what starts, loops and stops it. */
struct SoundObject {
    void *vtable;                /* 0x00 */
    float volume2;               /* 0x04: second volume, queued by flag 0x4E */
    float volume;                /* 0x08 */
    void *sound;                 /* 0x0C */
    unsigned char gap10[0x39];
    unsigned char play;          /* 0x49: start playing on the next update */
    unsigned char loop;          /* 0x4A */
    unsigned char stopMode;      /* 0x4B */
    unsigned char gap4C;         /* 0x4C */
    unsigned char volumeChanged; /* 0x4D: hand `volume` to the sound */
};

#pragma scheduling invalid_target
/* Load popup resources into the popupId-th row (stride 0x1c) of gPopupTable:
 * load the "betalyt.val" message object into the PopupEntry text field (+0xC);
 * popup id 2 also registers "zonetex.tex" into the state field (+0x14). */
void loadPopupResources(int popupId) {
#pragma opt_common_subs off
    extern char gPopupTable[];
    extern char strBetalytVal[], strZonetexTex[];
    extern int createSaveObject(const char *);
    extern int RegisterTextureByName(const char *, int);
    int entryOffset;
    int resource;
    switch (popupId) {
    case 1:
        resource = createSaveObject(strBetalytVal);
        entryOffset = popupId * 0x1c;
        *(int *)(gPopupTable + entryOffset + 0xc) = resource;
        break;
    case 2:
        entryOffset = popupId * 0x1c;
        resource = createSaveObject(strBetalytVal);
        *(int *)(gPopupTable + entryOffset + 0xc) = resource;
        resource = RegisterTextureByName(strZonetexTex, 0);
        *(int *)(gPopupTable + entryOffset + 0x14) = resource;
        break;
    }
}
/* Per-row popup teardown hook (row index unused); no work in this build. */
void destroyPopupRow(unsigned int rowIndex) {
}

#pragma cplusplus off
extern void setUiText(void *, const char *, ...);
extern int KERNEL_GetTimeMs(void);
extern void drawArtPanel(int, int, int);
extern void drawScreenSpaceLines(int, int, int, float, float, float, float, float, float, float, float, float, float);
extern void noopPopupDrawStub(int, int, int);
extern int sScreenWidth;
extern float lbl_80562BE0, lbl_80562BE4, lbl_80562BE8, lbl_80562BEC, lbl_80562BF0, gDefaultEffectsVolume;
extern char strBetalytVal[], gPopupTable[];
#pragma cplusplus on
extern "C" void drawPopupExtras(int arg0) {
    struct Dummy {
        virtual void v0();
        virtual void v1();
        virtual void *call(const char *);
    };
    char *text = strBetalytVal;
    char *entry = gPopupTable + arg0 * 0x1C;
    switch (arg0) {
    case 1:
        setUiText(*(void **)(entry + 0xC), text + 0x18, text + 0x28);
        break;
    case 2:
        if ((KERNEL_GetTimeMs() / 500) % 2 != 0) {
            struct Dummy *object = *(struct Dummy **)(entry + 0xC);
            void *result = object->call(text + 0x38);
            if (result != 0) {
                float r14;
                float r10;
                float be4;
                float bf4;
                float r4v;
                float r8v;
                float be0;
                float t5;
                float t6;
                drawArtPanel((int)result, -1, *(int *)(entry + 0x14));
                r10 = *(float *)((char *)result + 0x10);
                r14 = *(float *)((char *)result + 0x14);
                t6 = (lbl_80562BE4) * r10;
                t5 = (lbl_80562BE4) * r14;
                r4v = *(float *)((char *)result + 4);
                r8v = *(float *)((char *)result + 8);
                bf4 = gDefaultEffectsVolume;
                be0 = lbl_80562BE0;
                drawScreenSpaceLines(0xFFC8C800, 0x3E8, -1, r4v + t6, r8v + t5, be0 * t6,
                    0.0f, 1.57079637f, -0.00628318544f, 0.0f, 0.0f,
                    bf4, bf4);
            }
        }
        break;
    case 3:
        noopPopupDrawStub(sScreenWidth / 2, 0x6E, 0x32);
        break;
    }
}
#pragma cplusplus reset

#pragma small_data off
/* Show popup `popupId`.  The queued popup (POPUP_QUEUED) first copies the next entry
   of the run-time queue into row 8 of the popup table and stops once the queue is
   empty.  The popup is remembered as seen in the saved popups_seen mask, its id and
   the time it was raised are kept for updatePopupSoundState/handlePopupEvent, and - when playSound
   is set - the level-up sound is given the effects_volume setting and started once
   without looping. */
/* Raise popup `popupId`: for POPUP_QUEUED, first copy the next run-time queue entry into popup-table row 8 (and stop once the queue is empty); then mark the popup as seen, remember its id and the time it was raised (the 64-bit starting-time pair read by updatePopupSoundState/handlePopupEvent), and when a popup sound exists and playSound is set, apply the effects_volume setting and start it once without looping. */ void showPopup(int popupId, int playSound) {
    float volume;
    register float newVolume;
    register struct SoundObject *sound;
    int seenBits;
    unsigned long long start;

    if (popupId != POPUP_QUEUED ||
        gPopupQueueIndex < ((struct PopupQueue *)gPopupQueue)->count) {
        if (popupId == POPUP_QUEUED) {
            int next = gPopupQueueIndex;
            struct PopupEntry *entries = ((struct PopupQueue *)gPopupQueue)->entries;
            memcpy(gPopupTable + POPUP_QUEUED * sizeof(struct PopupEntry),
                   (char *)entries + next * sizeof(struct PopupEntry),
                   sizeof(struct PopupEntry));
            gPopupQueueIndex = gPopupQueueIndex + 1;
        }
        seenBits = gPopupsSeen;
        gPopupId = popupId;
        gPopupsSeen = seenBits | (1 << popupId);
        start = KERNEL_GetTimeUs(seenBits); /* time in us; the argument is left over */
        gSoundStartTimeLo = (int)start;
        gSoundStartTimeHi = (int)(start >> 32);
        if (gPopupSound != 0 && playSound != 0) {
            volume = gDefaultEffectsVolume;
            LoadFloatOption(4, (int *)sEffectsVolumeKey, &volume); /* "effects_volume" */
            newVolume = volume;
            sound = (struct SoundObject *)gPopupSound;
            if (newVolume != sound->volume) {
                sound->volumeChanged = 1;
                sound->volume = newVolume;
            }
            sound = (struct SoundObject *)gPopupSound;
            sound->play = 1;
            sound->stopMode = 0;
            sound->loop = 0;
        }
    }
}

#pragma dont_inline on
/* Finalizes popup state 8: clears queued popup state, resets current popup to 0, sets seen-flag bit 0, and records the current time. */
/* Dismiss the on-screen popup: if the queued popup (row 8) is up, reset the queue index and count; clear the current popup, mark the seen bit, and record the close time in the sound start-time pair. */ void closePopup(void) {
    unsigned long long start;
    if (gPopupId == 8) {
        gPopupQueueIndex = 0;
        *(int *)(gPopupQueue + 4) = 0;
    }
    gPopupId = 0;
    gPopupsSeen |= 1;
    start = ((unsigned long long (*)(void))KERNEL_GetTimeUs)();
    gSoundStartTimeLo = (unsigned int)start;
    gSoundStartTimeHi = start >> 32;
}
#pragma dont_inline off

#pragma small_data on

/* Return the index of the given event/popup name ("none", "nice_landing",
 * "morph_enabled", "morph_activated", "excite_turbo", "excite_jump",
 * "excite_overheat") in the 7-entry sEventNameTable, or 0 if not found. */
unsigned int findEventNameIndex(const char *name) {
    extern const char *sEventNameTable[7];
    extern int stricmp(const char *, const char *);
    const char *nameTable[7];
    const char **src = sEventNameTable;
    const char **entry;
    unsigned int index;
    nameTable[0] = *src++;
    nameTable[1] = *src++;
    nameTable[2] = *src++;
    nameTable[3] = *src++;
    nameTable[4] = *src++;
    nameTable[5] = *src++;
    nameTable[6] = *src++;
    entry = nameTable;
    index = 0;
    do {
        if (stricmp(name, *entry) == 0) return index;
        ++index;
        ++entry;
    } while (index < 7);
    return 0;
}

#pragma push
#pragma cplusplus on
#pragma dont_inline on
extern "C" void fn_801DEC18(void) {
    class Node {
    public:
        virtual const char *m0();
        virtual void m1();
        virtual void m2();
        virtual int m3(const char *);
        virtual void m4();
        virtual void m5();
        virtual void m6();
        virtual void m7();
        virtual void m8();
        virtual void m9();
        virtual char m10(const char *, int);
    };
    class Handle {
    public:
        virtual void m0();
        virtual Node *get(int);
    };
    float sp8;
    char *base = strBetalytVal;
    char *name;
    Handle *h;
    int n;
    Node *node;
    unsigned int j;
    void *obj;

    LoadIntOptionValue(getCurrentIdentSlot() + 0xC, (int *)(base + 0xC0), &gPopupsSeen);
    name = base + 0xCC;
    h = (Handle *)getQuietValueFile(name);
    lbl_8055E9E4 = (int)h;
    if (h != 0) {
        n = 0;
        node = h->get(0);
        while (node != 0) {
            if (stricmp(node->m0(), lbl_8055AE00) == 0) {
                name = gPopupTable + findEventNameIndex((const char *)node->m3(lbl_8055AE08)) * 0x1C;
                *(int *)(name + 4) = node->m3(lbl_8055AE10);
                *(char *)name = node->m10(lbl_8055AE18, 0);
            }
            n++;
            node = ((Handle *)lbl_8055E9E4)->get(n);
        }
    } else {
        Abend_Log(base + 0xD8, name);
    }
    gMixerVolumeHandle = allocMixerVolumeHandle(lbl_8055AE20);
    gPopupSound = createSoundObject(base + 0xF8, 0);
    sp8 = gDefaultEffectsVolume;
    LoadFloatOption(4, (int *)(base + 0x4C), &sp8);
    obj = gPopupSound;
    if (obj != 0) {
        float v = sp8;
        if (v != *(float *)((char *)obj + 8)) {
            *((unsigned char *)obj + 0x4D) = 1;
            *(float *)((char *)obj + 8) = v;
        }
    }
    name = (char *)gPopupSounds;
    for (j = 0; j < 4; j++) {
        obj = createSoundObject(base + 0x104, 0);
        ((void **)gPopupSounds)[j] = obj;
        if (obj != 0) {
            float v = sp8;
            if (v != *(float *)((char *)obj + 8)) {
                *((unsigned char *)obj + 0x4D) = 1;
                *(float *)((char *)obj + 8) = v;
            }
        }
    }
    gPopupSoundIndex = 0;
    gPopupId = 0;
    gSoundStartTimeLo = -1;
    gSoundStartTimeHi = -1;
    for (unsigned int k = 0; k < 9; k++)
        loadPopupResources(k);
}
#pragma pop

#pragma cplusplus on
extern "C" void shutdownPopups(void) {
    struct PopupObject {
        virtual void destroy(int);
    };
    struct PopupRow {
        int field0;
        int field1;
        int field2;
        PopupObject *object;
        int field4;
        int state;
        int field6;
    };
    /* Shut down popup UI state: destroy per-row popup objects and active states,
       tear down shared popup resources, release the popup value file, and save
       then clear the persisted popups-seen flags. */
    register int clearValue = -1;
    register int zeroValue = 0;
    register char *rowPtr = gPopupTable;
    register unsigned int rowIndex = 0;
    PopupObject *popupObject;

    do {
        popupObject = ((struct PopupRow *)rowPtr)->object;
        if (popupObject != 0) {
            if (popupObject != 0)
                popupObject->destroy(1);
            ((struct PopupRow *)rowPtr)->object = (PopupObject *)zeroValue;
        }
        {
            int popupState = ((struct PopupRow *)rowPtr)->state;
            if (popupState != -1) {
                ((void (*)(int))releaseTextureRef)(popupState);
                ((struct PopupRow *)rowPtr)->state = clearValue;
            }
        }
        ((void (*)(unsigned int))destroyPopupRow)(rowIndex);
        ++rowIndex;
        rowPtr += 0x1C;
    } while (rowIndex < 9);

    releaseMixerVolumeHandle((void *)&gMixerVolumeHandle);
    popupObject = (PopupObject *)gPopupSound;
    if (popupObject != 0) {
        if (popupObject != 0)
            popupObject->destroy(1);
        gPopupSound = (void *)zeroValue;
    }

    {
        register unsigned int objIndex = 0;
        zeroValue = (int)gPopupSounds;
        clearValue = 0;
        do {
            popupObject = *(PopupObject **)zeroValue;
            if (popupObject != 0) {
                if (popupObject != 0)
                    popupObject->destroy(1);
                *(int *)zeroValue = clearValue;
            }
            ++objIndex;
            zeroValue += 4;
        } while (objIndex < 4);
    }

    if (lbl_8055E9E4 != 0) {
        ((void (*)(int))releaseValueFile)(lbl_8055E9E4);
        lbl_8055E9E4 = 0;
    }
    clearValue = 0;
    gPopupId = clearValue;
    setIntOption(getCurrentIdentSlot() + 0xC, (int)&lbl_80339570, gPopupsSeen);
    gPopupsSeen = clearValue;
}
#pragma cplusplus reset

#pragma scheduling invalid_target
/* Initialize popup system state: load the persisted popups-seen flags from save data and reset the popup queue. */ void initPopupState(void) {
    /* Load saved "popups_seen" flags, reset popup cursor and clear queued popup count. */
#define sPopupsSeenFlags gPopupsSeen
#define sPopupQueueIndex gPopupQueueIndex
#define sPopupQueue      gPopupQueue
#define GetSaveDataBase  getCurrentIdentSlot
#define LoadIntOption    LoadIntOptionValue
    extern char lbl_80339570_arr[];
    int *popupsSeenKey = (int *)lbl_80339570_arr;
    LoadIntOption(GetSaveDataBase() + 0xC, popupsSeenKey, &sPopupsSeenFlags);
    sPopupQueueIndex = 0;
    *(int *)((char *)&sPopupQueue + 4) = 0;
#undef sPopupsSeenFlags
#undef sPopupQueueIndex
#undef sPopupQueue
#undef GetSaveDataBase
#undef LoadIntOption
}
void updatePopupSoundState(void) {
    /* Per-frame popup sound service. While a popup is up, run the AX DSP init callback
       and mute the race mix (0.0f on the mixer volume group). Once it has closed, the
       recorded 64-bit start time (the Hi/Lo words, -1 when nothing is pending) restarts
       the sound, applies the default effects volume and clears the pending time. */
    extern int gPopupId;
    extern int gMixerVolumeHandle;
    extern int gSoundStartTimeHi;
    extern int gSoundStartTimeLo;
    extern float lbl_80562BE8;      /* 0.0f: silence the race mix while a popup is up */
    extern float gDefaultEffectsVolume;
    extern void __AXDSPInitCallback_801769E0(void);
    extern void Sound_start(void);
    extern int setSoundGroupVolume(int, float);

    if (gPopupId != 0) {
        __AXDSPInitCallback_801769E0();
        setSoundGroupVolume(gMixerVolumeHandle, lbl_80562BE8);
        return;
    }
    if (*(long long *)&gSoundStartTimeHi >= 0) {
        Sound_start();
        setSoundGroupVolume(gMixerVolumeHandle, gDefaultEffectsVolume);
        gSoundStartTimeLo = -1;
        gSoundStartTimeHi = -1;
    }
}

extern int gPopupId;
extern int gPopupsSeen;
extern int gMixerVolumeHandle;
extern int gSoundStartTimeHi;
extern int gSoundStartTimeLo;
extern int gPopupQueueIndex;
extern float lbl_80562BE8;
extern float gDefaultEffectsVolume;
extern char gPopupTable[];
extern char gPopupQueue[];
extern int GetRacerCount(void);
extern int setSoundGroupVolume(int, float);
extern void __AXDSPInitCallback_801769E0(void);
extern void Sound_start(void);
extern int getCurrentIdentSlot(void);
extern void LoadIntOptionValue(int, int*, int*);
/* Return nonzero while a popup is being shown (gPopupId holds the active popup id, 0 when none). */
/* Return nonzero while a popup is being shown (gPopupId holds the active popup id, 0 when none). */ int isPopupActive(void) {
    int popupId = gPopupId;
    unsigned int bits = (unsigned int)(-popupId) | (unsigned int)popupId;
    return (int)(bits >> 31);
}

/* Tries to show popup 7 or 8 when allowed (single player, no popup active, and either always-shown or not yet seen); delegates to showPopup and returns 1 on success, else 0. */ int tryShowPopup(int popupId, int playSound) {
    /* Attempts to show popup 7 or 8 when allowed; delegates to showPopup and returns 1 on success. */
    if ((unsigned int)(popupId - 7) <= 1U && GetRacerCount() == 1 && gPopupId == 0 && (((unsigned char *)gPopupTable)[popupId * 0x1C] != 0 || !(gPopupsSeen & (1 << popupId)))) {
        showPopup(popupId, playSound);
        return 1;
    }
    return 0;
}

extern float popupFrameX, popupFrameY, popupFrameWidth, popupFrameHeight, popupTextY, popupTextWidth, promptTextY;
extern int sPopupMessageFormat;
extern char pressAToContinue[];
extern int isPhysicsReady(void);
extern void drawUiFrameAlt(int, float, float, float, float);
extern void drawWordWrappedText(int, int, float, float, float, float, const char *, ...);
extern void drawScaledText(int, int, const char *, float, float, float, ...);
extern void drawPopupExtras(int);
extern void flushQueuedDrawing(void);
#pragma cplusplus on
extern "C" int drawPopup(void) {
    /* Draw the popup currently up (gPopupId, its row in the popup table gPopupTable)
       and return 1 so the caller skips the rest of the frame's UI.  A row with a
       callback runs it; otherwise the row's message is drawn word-wrapped in the
       left-hand text column, followed by the "Press A to continue" prompt, and
       drawPopupExtras adds whatever that popup needs.  The row's object, if any, is
       drawn too, and the queued drawing is flushed.  Nothing is drawn while the
       message system (isPhysicsReady) is off, though the frame is still taken.
       Returns 0 when no popup is up. */
    struct PopupObject {
        virtual void unused();  /* vtable +0x8 */
        virtual void draw();    /* vtable +0xC */
    };
    if (gPopupId != 0) {
        if (isPhysicsReady() == 0) {
            goto return_one;
        }

        char *base = gPopupTable;
        struct PopupEntry *entry = (struct PopupEntry *)(base + gPopupId * 0x1C);
        int (*callback)(int, int) = entry->callback;

        if (callback != 0) {
            callback(entry->arg, (int)entry->message);
        } else {
            drawUiFrameAlt(-1, popupFrameX, popupFrameY, popupFrameWidth, popupFrameHeight);
            entry = (struct PopupEntry *)(base + gPopupId * 0x1C);
            drawWordWrappedText(-1, 0xC, gDefaultEffectsVolume, 0.0f, popupTextY, popupTextWidth, (const char *)&sPopupMessageFormat, entry->message);
            drawScaledText(-1, 0xC, (const char *)pressAToContinue, gDefaultEffectsVolume, 0.0f, promptTextY);
            drawPopupExtras(gPopupId);
        }

        entry = (struct PopupEntry *)(gPopupTable + gPopupId * 0x1C);
        if (entry->object != 0)
            ((PopupObject *)entry->object)->draw();
        flushQueuedDrawing();
return_one:
        return 1;
    }
    return 0;
}
#pragma cplusplus reset

int handlePopupEvent(int eventId) {
    extern int isPhysicsReady(void);
    extern void playNextDashSound(void);
    extern void LoadFloatOption(int, int *, float *);
    extern int gPopupSounds[];
    extern int gPopupSoundIndex;
    extern float gDefaultEffectsVolume;
    /* The fields of a popup sound (a Sound3D, see text_802062E8.cpp) that this
       handler touches. */
    struct PopupSound {
        char pad00[8];
        float volume;                 /* 0x08 */
        char pad0C[0x19 - 0x0C];
        unsigned char playing;        /* 0x19 */
        char pad1A[0x49 - 0x1A];
        unsigned char playPending;    /* 0x49: start it on the next update */
        unsigned char releasePending; /* 0x4A: give its voices back on the next update */
        unsigned char loop;           /* 0x4B: 1 loops, 0 plays once */
        unsigned char pad4C;
        unsigned char volumeDirty;    /* 0x4D: hand `volume` to the sound */
    };
    /* Popup screen input: event 0x0D (confirm) or 0x58 (level-up notification) retires
       the popup on screen - the queued popup replays itself while its run-time queue
       still has entries, every other popup is dismissed - then gives the effects_volume
       option to the next of the four popup sounds, starts it once without looping, and
       rotates the sound index.  Returns 1 whenever a popup is up, so the caller swallows
       the event, and 0 when none is. */
    float volume;
    register float newVolume;
    struct PopupSound *sound;
    if (gPopupId != 0) {
        if (isPhysicsReady() != 0) {
            if (eventId == 0x58) {
                goto handle;
            } else if (eventId < 0x58) {
                switch (eventId) {
                case 0xD:
                    goto handle;
                default:
                    goto event_done;
                }
            } else {
                goto event_done;
            }
handle:
            if (gPopupId == 8 && gPopupQueueIndex < ((struct PopupQueue *)gPopupQueue)->count)
                showPopup(8, 0);
            else
                closePopup();
            sound = (struct PopupSound *)gPopupSounds[gPopupSoundIndex];
            if (sound != 0 && sound->playing == 0) {
                volume = gDefaultEffectsVolume;
                LoadFloatOption(4, (int *)sEffectsVolumeKey, &volume);
                newVolume = volume;
                sound = (struct PopupSound *)gPopupSounds[gPopupSoundIndex];
                if (newVolume != sound->volume) {
                    sound->volumeDirty = 1;
                    sound->volume = newVolume;
                }
                sound = (struct PopupSound *)gPopupSounds[gPopupSoundIndex];
                sound->playPending = 1;
                sound->loop = 0;
                sound->releasePending = 0;
            } else {
                playNextDashSound();
            }
            gPopupSoundIndex = (gPopupSoundIndex + 1) & 3;
event_done:
            ;
        }
        return 1;
    }
    return 0;
}

#pragma small_data off
/* Append a PopupEntry (arg, message, callback, object) to the popup queue and advance its count. */ void pushPopup(int argValue, int message, int callback, int object) {
#define sPopupQueue gPopupQueue
    char *queueEntries;
    int index;
    char *entry;
    /* RealName: PushPopup - append a PopupEntry (arg, message, callback, object)
     * to the run-time popup queue, advancing its count. */
    queueEntries = *(char **)sPopupQueue;
    index = *(int *)(sPopupQueue + 4);
    *(int *)(sPopupQueue + 4) = index + 1;
    entry = queueEntries + index * 0x1C;
    *(int *)(entry + 0x18) = callback;
    *(int *)(entry + 0x10) = object;
    *(int *)(entry + 0x8) = argValue;
    *(int *)(entry + 0x4) = message;
    *(unsigned char *)entry = 0;
#undef sPopupQueue
}
#pragma small_data on
extern void *memcpy(void *, const void *, unsigned int);
extern unsigned long long KERNEL_GetTimeUs(int);
extern void LoadFloatOption(int, int *, float *);
extern int lbl_80339570;
extern int getCurrentIdentSlot(void);
extern void LoadIntOptionValue(int, int*, int*);
extern int gPopupsSeen;
extern int gPopupQueueIndex;
extern char gPopupQueue[];
