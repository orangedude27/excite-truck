

      __declspec(section ".rodata") extern char sAseStringPool;
    extern char lbl_803385D0[];
        
    extern char lbl_803387C8[];
  
  #include <types.h>
#include <math.h>

/* One loaded action sequence: a table of the "action_sequence_file" value
 * file (actseq.val), built by initActionSequence/ActionSequence_load and updated every frame
 * by updateActionSequence.  Its *_ASE elements are the events it hands out. */
enum ActionSequenceState {
    ACTION_SEQ_UNLOADED = 0, /* no table loaded yet */
    ACTION_SEQ_READY = 1,    /* idle, may be started */
    ACTION_SEQ_PLAYING = 2,  /* its elements are ticking */
    ACTION_SEQ_FINISHED = 3, /* nothing left to run and auto_reset is off */
    ACTION_SEQ_LAP_GAP = 4   /* leader's lap outside first/last_active_lap */
};
struct ActionSequence {
    void *vtable;                /* 0x00 */
    int state;                   /* 0x04, enum ActionSequenceState */
    char name[0x14];             /* 0x08 the sequence's "name" */
    float resetTime;             /* 0x1C "reset_time" */
    unsigned char autoReset;     /* 0x20 "auto_reset" */
    unsigned char triggerResets; /* 0x21 "trigger_resets" */
    unsigned char hasRumble;     /* 0x22 "has_rumble" */
    int firstActiveLap;          /* 0x24 "first_active_lap", -1: no lower bound */
    int lastActiveLap;           /* 0x28 "last_active_lap", -1: no upper bound */
    unsigned char startFlag;     /* 0x2C how startActionSequence started the sequence */
    char pad2d[3];               /* 0x2D */
    void **elements;             /* 0x30 the *_ASE elements, &inlineElements */
    int elementCount;            /* 0x34 */
    int elementCapacity;         /* 0x38 bytes; 0x40 = 16 elements */
    void *inlineElements[16];    /* 0x3C what elements points at */
};
/* The AI truck (racer) table: getDeitySlot gives the 0x80-byte slot of a racer
 * and getDeitySlotCount the number of racers.  vtable+0x10 of a slot hands back the
 * racer state block that starts at slot+4. */
struct RacerState {
    char pad0[0x10];
    int laps;                    /* 0x10 laps this racer has completed */
};
/* The player/vehicle object of getRegisteredObject. */
struct RacerObject {
    char pad0[0x1F0];
    int competitorId;            /* 0x1F0, the competitor id of the race table */
};
#define COMPETITOR_SETS_LAPS 0x50 /* the competitor id that runs laps */

/* One timed cue an action sequence starts (startTimedEffect) and steps every frame
 * (stepTimedEffect): it waits "delay" seconds from startTime, runs for "length"
 * seconds and then finishes.  The two leading virtual slots are the destructor
 * pair, so the first declared method sits at 0x8; the last three are the steps
 * stepTimedEffect drives from the frame update. */
/* TimedEffect.state: how far a cue has got. */
enum TimedEffectState {
    TIMED_EFFECT_UNSET = 0,  /* its parameters have not been read yet */
    TIMED_EFFECT_READY = 1,  /* may be started (startTimedEffect) */
    TIMED_EFFECT_RUNNING = 2,/* stepTimedEffect steps it every frame */
    TIMED_EFFECT_FINISHED = 3/* its length ran out */
};
#pragma cplusplus on
struct TimedEffect {
    virtual void v0();   virtual void v1();   virtual void v2();
    virtual void v3();   virtual void v4();   virtual void v5();
    virtual void v6();   virtual void v7();   virtual void v8();
    virtual void v9();   virtual void v10();  virtual void v11();
    virtual void onStart();       /* 0x38: run when the cue is started */
    virtual void onWaiting();     /* 0x3C: the delay has not run out yet */
    virtual void onRunning(float);/* 0x40: seconds since the delay ran out */
    virtual void onFinished();    /* 0x44: the length ran out */
    int   state;                  /* 0x04: enum TimedEffectState */
    float delay;                  /* 0x08, the value file's "delay" */
    float length;                 /* 0x0C, the value file's "length" */
    float startTime;              /* 0x10: sCurrentGameTime when it was started */
    float interval;               /* 0x14, the value file's "interval" */
    int   index;                  /* 0x18: last (elapsed / interval) step */
};
#pragma cplusplus reset

/* The element initRingMasterASE constructs and readRingMasterASEParams reads parameters for is
 * the "RingMaster_ASE" (its name comes back from getRingMasterAseName) and its vtable
 * is ringMasterASEVtable: +0x8 deleteRingMasterASE (delete), +0xC readRingMasterASEParams (read
 * parameters), +0x10 releaseRingSound (free the sound), +0x14 getRingMasterAseName (class
 * name), +0x18 getRingMasterASEState, +0x1C isRingMasterLengthNegative.  What is known of its fields:
 * +0x04 state (1 once read), +0x08 the "name" string (0x1E bytes), +0x28
 * "delay", +0x2C a float kept at 0, +0x30 "length", +0x34 a flag byte and
 * +0x38 the "ringon.sfx" Sound createSoundObject made. */

  extern void updateActionSequence(int);

extern int getRegisteredObject(int);
extern void *getDeitySlot(int);
extern int getDeitySlotCount(void);
  extern char gCameraShakeASEVtable[];
extern char soundEffectASEVtable[];
/* The game's C++ operator delete: hands the object to MemFreeRing(object, 3), which
 * picks the ring heap that owns the address and frees the block.  Its name cannot be
 * renamed project-wide (250+ units reference it), so units alias it locally under
 * whatever name reads best.  Declared as int(void) because most call sites either
 * tail-call it with the pointer already in r3 or reach it through an explicit cast,
 * e.g. ((int (*)(void *))fn_80128668)(object). */
extern int fn_80128668(void);
extern void freeRingAllocBlock(int);
/* The header every *_ASE action-sequence element shares: the type/vtable table its
 * constructor installs at +0 and the state its state()/start()/update() methods step
 * through (0 unset, 1 ready, 2 running, 3 finished - see enum TimedEffectState). */
typedef struct { char *typeInfo; int state; } AseElementHeader;
/* One "SoundEffect_ASE" element (vtable soundEffectASEVtable): a timed cue whose
 * update() drives the Sound object held at +0x30 -- it waits "delay" frames from
 * startTime, plays for "length" frames, then finishes. */
typedef struct {
    AseElementHeader header;      /* 0x00 typeInfo + state (enum TimedEffectState) */
    int length;                   /* 0x08 how long to play, in frames */
    int startTime;                /* 0x0C global frame tick stamped by startSoundEffectAse */
    int delay;                    /* 0x10 frames to wait before driving the sound */
    char pad14;                   /* 0x14 unused here */
    unsigned char waitForLength;  /* 0x15 nonzero: keep running until length frames pass */
    unsigned char forceVolume;    /* 0x16 nonzero: snap the sound's volume to 1.0 while playing */
    char pad17[0x19];             /* 0x17-0x2F unused here */
    void *sound;                  /* 0x30 the Sound object driven (volume float at +8,
                                     playback flags at +0x49-+0x4D) */
} SoundEffectAseElement;
/* One "Text_ASE" subtitle cue: initTextASE constructs it, readTextASEParams reads its
 * parameters from the value file and triggerTextASE copies it into the on-screen
 * display buffer gTextDisplayBuffer when it is triggered. */
struct TextAseElement {
    void *typeInfo;    /* 0x00 the class's type/vtable table textASEVtable */
    int state;         /* 0x04, enum TimedEffectState; 1 once read */
    float length;      /* 0x08 the value file's "length", seconds on screen */
    char title[0x40];  /* 0x0C the value file's "title" */
    char text[0x40];   /* 0x4C the value file's "text" */
};
extern char lbl_80339038[];
extern char kSurfaceChangeASEName[];
extern char lbl_8033907C[];
extern float sCurrentGameTime;
extern char lbl_803388D4[];
extern char kObstacleASEName[];
extern char kTriggerASENameTable[];
extern char sWorldMorphASEName[];
extern void deactivateModelEntry(const char *arg0);
extern int gFrameCount;
extern double lbl_80562B18;
extern float f32One;
extern void applyMorphGroupWeight(void *, float);
extern void setMorphAudioWeight(int, float);
extern char gActionSequenceEffect[];
  extern float f32Zero;
  __declspec(section ".rodata") extern float s_floatEpsilon;
extern int resetAllActionSequences(void*);
    extern float PSVECDotProduct(void *, void *);
    extern void PSVECNormalize(void *, void *);
    extern float randFloatInRange(int, float, float);
extern void startActionSequence(int, int);
extern void isActionSequencePlaying(int);
extern void isActionSequenceReady(int);
extern int isActionSequenceInState(int, int);
extern char ActionSequenceVtable[];
extern float getRegisteredSequenceResetTime();
extern unsigned char getSequenceTriggerResets();
extern void *lookupActionSequence();
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
#pragma opt_strength_reduction off
/* Starts the action-sequence effect: activates it, creates the "rumble.sfx" 3D sound at full volume, loads "actseq.val", and loads the contest manager's "action_sequence_file" override when present. */ extern "C" void initActionSequenceEffect(void) {
#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
    struct ValueNode { virtual void v0(); virtual int has(char *); virtual void v2(); virtual char *get(char *); };
    extern char gActionSequenceEffect[];
    extern signed char gActionSequenceEffectActive;
    extern void *createSound3D(void *, int, void *, void *);
    extern void loadActionSequences(char *);
    extern void *getContestSlotEntry(void *);
    extern void **getRaceStateBlock(void);
    static char rumbleFile[] = "rumble.sfx";
    static char actSeqVal[] = "actseq.val";
    static char aseFileKey[] = "action_sequence_file";
    void *rumbleSound;
    void *slotEntry;
    ValueNode *node;
    gActionSequenceEffectActive = 1;
    rumbleSound = createSound3D(rumbleFile, 5, gActionSequenceEffect + 8, gActionSequenceEffect + 0x14);
    *(void **)gActionSequenceEffect = rumbleSound;
    if (rumbleSound != 0) {
        *(float *)((char *)rumbleSound + 0x6C) = 100.0f;
    }
    loadActionSequences(actSeqVal);
    slotEntry = getContestSlotEntry(*getRaceStateBlock());
    node = *(ValueNode **)((char *)slotEntry + 0x20);
    if (node->has(aseFileKey) != 0) {
        char *aseFile = node->get(aseFileKey);
        loadActionSequences(aseFile);
    }
#pragma pop
}
#pragma pop

/* Thunk: forwards to resolveAllAseElementLinks, which invokes resolveAseElementLinks on every action
 * sequence registered in the global list at actionSequenceList. */
/* Race-start thunk: resolves cross-element ASE links for every action sequence via resolveAllAseElementLinks. */ void raceStartResolveAseLinks(void) {
    resolveAllAseElementLinks();
}

void tickGlobalEffectTimer(void);
/* Periodic tick callback: advance all action sequences, then update the global effect timer. */
/* Alarm callback: ticks every action sequence, then the global effect timer. */ void onActionSequenceAlarm(void *unusedAlarm) {
    updateAllActionSequences();
    tickGlobalEffectTimer();
}

/* Zero the global effect manager's position (+0x14..0x1C) and timer (+0x4),
 * then flush every entry in the global action list via resetAllActionSequences. */
/* Zero the global effect's position (+0x14..0x1C) and timer (+0x4), then reset every entry in the global action-sequence list. */ int resetActionSequenceEffect(void) {
    char* effect = gActionSequenceEffect;
    float zeroed = f32Zero;
    *(float*)(effect + 0x14) = zeroed;
    *(float*)(effect + 0x18) = zeroed;
    *(float*)(effect + 0x1C) = zeroed;
    *(float*)(effect + 0x4) = zeroed;
    return resetAllActionSequences(effect);
}

#pragma cplusplus on
extern "C" signed char gActionSequenceEffectActive;
extern "C" char gActionSequenceEffect[];
extern "C" void destroyAllActionSequences(void);
extern "C" void shutdownActionSequenceEffect(void) {
    /* Clears the active flag, releases the global effect object (virtual slot 2, arg 1) if present, and destroys all action sequences. */
    struct TObjD1Arg { virtual void d0(int); };
    gActionSequenceEffectActive = 0;
    TObjD1Arg *obj = *(TObjD1Arg **)gActionSequenceEffect;
    if (obj != 0) {
        obj->d0(1);
    }
    destroyAllActionSequences();
}
#pragma cplusplus reset

/* Return the action sequence whose name matches, by forwarding (as a tail call)
 * to the global action-sequence list lookup lookupActionSequence; 0 if none is found. */
/* Tail-call wrapper forwarding to lookupActionSequence; returns the matching ActionSequence or 0. */ void *findActionSequenceByName(const char *name) {
    return lookupActionSequence(name);
}

void updateActionSequenceEffectPosition(void *, void *);
void startOrStopActionSequence(void *, int);
int actionSequenceHasRumble(void *);
#pragma push
#pragma scheduling invalid_target
/* Applies a state change to a registered handle and, when requested and active, updates its position. */
/* Apply a state change to a registered action sequence and, when requested and it has rumble, update the effect position. */ void applyActionSequenceState(int handle, int state, int updatePosition, float *position) {
    startOrStopActionSequence((void *)handle, state);
    if (updatePosition != 0 && actionSequenceHasRumble((void *)handle) != 0) {
        updateActionSequenceEffectPosition((void *)handle, (void *)position);
    }
}
#pragma pop
/* Forwards to the action-sequence reset-time lookup (called with no sequence,
 * so it just returns the default value) and discards the result. */
/* Void adapter in the action-sequence API block: forwards to getRegisteredSequenceResetTime (the reset_time/default 10.0f lookup) and drops the returned float. */ void querySequenceResetTime(void) {
    getRegisteredSequenceResetTime();
}

/* Forwards to the action-sequence lookup getSequenceTriggerResets (called with no sequence,
 * so it just returns the default value) and discards the result. */
/* Tail-call thunk forwarding to getSequenceTriggerResets. */ void getSequenceTriggerResetsThunk(void) {
    getSequenceTriggerResets();
}

/* Passes the action-sequence handle through to isActionSequencePlaying, which switches the
 * registered sequence's state to PLAYING (2). */
/* Forward a sequence handle to isActionSequencePlaying (switches its state to PLAYING). */ void playActionSequence(int sequence) {
    isActionSequencePlaying(sequence);
}

/* Passes the action-sequence handle through to isActionSequenceReady, which checks whether the
 * registered sequence is in the READY (1) state. */
/* Forward a sequence handle to isActionSequenceReady (idle/READY-state check). */ void isActionSequenceIdle(int sequence) {
    isActionSequenceReady(sequence);
}

/* Tail-call predicate: forwards to isActionSequenceLapGap, which tests whether the
 * registered action sequence's field at +4 equals 4. */
/* Returns nonzero when the registered action sequence (by pointer/handle) is in the LAP_GAP state (4); 0 when it is not registered. */ int isActionSequenceInLapGap(int sequence) {
    return isActionSequenceLapGap(sequence);
}

/* Action-sequence test wrapper: forwards to testRegisteredActionSequence, which looks the
 * sequence up in the registered list and runs its test. */
/* Tail-call thunk forwarding to testRegisteredActionSequence. */ void testRegisteredActionSequenceThunk(void) {
    testRegisteredActionSequence();
}

extern void drawScaledText(int, int, const char *, float, float, float, ...);
extern char gTextDisplayBuffer[];
extern char sLinePercentS[3], sTitlePercentS[3];
extern float sCurrentGameTime, sHudMessageStartY, f32Zero, f32One, sHalfFloat, sHudMessageFadeTime, sMinusOne, sAlphaMax, sTitleTextScale, sTitleTextY, sMessageLineStep;
extern char *strchr(char *, int);
#pragma push
#pragma processor 750
#pragma scheduling 603
/* Draws the race-HUD text box: fades its title color in over the first 0.25s and out near the end of the display window, copies up to 0x40 bytes of the message, then draws it line by line (split on '^') downward from y=100. */ void drawRaceHudMessage(void) {
    float width, right, x, t, edge, dy, y;
    float limit = sCurrentGameTime;
    char c;
    char *src;
    int n;
    char *dst;
    char text[0x40], *part, *caret;
    int color;
    x = *(float *)gTextDisplayBuffer;
    width = *(float *)(gTextDisplayBuffer + 4);
    right = x + width;
    if (limit < right) {
        float alpha = f32One;
        if (width > sHalfFloat) {
            t = limit - x;
            if (t < sHudMessageFadeTime) {
                t = t / ((sHudMessageFadeTime + x) - x);
                t = alpha < t ? alpha : t;
                t = t > f32Zero ? t : f32Zero;
                alpha = f32Zero + t * f32One;
            } else {
                edge = right - sHudMessageFadeTime;
                if (limit > edge) {
                    t = (limit - edge) / (right - edge);
                    t = alpha < t ? alpha : t;
                    t = t > f32Zero ? t : f32Zero;
                    alpha = f32One + t * sMinusOne;
                }
            }
        }
        color = (((unsigned int)(int)(sAlphaMax * alpha) << 24) | 0x00ffffff) & 0xffffff00;
        drawScaledText(color, 0xC, sTitlePercentS, sTitleTextScale, f32Zero, sTitleTextY, gTextDisplayBuffer + 0x48);
        src = gTextDisplayBuffer + 8; dst = text; n = 0x40;
        goto copy;
    limit_lbl:
        if (--n > 0) goto copy;
        dst[-1] = 0;
        goto done;
    copy:
        c = *src++; *dst++ = c; if ((signed char)c) goto limit_lbl;
    done:
        y = sHudMessageStartY;
        dy = sMessageLineStep;
        part = text;
        while (part && (signed char)*part) {
            caret = strchr(part, 0x5e);
            if (caret) *caret = 0;
            drawScaledText(color, 0xC, sLinePercentS, f32One, f32Zero, y, part);
            if (caret) part = caret + 1; else part = 0;
            y -= dy;
        }
    }
}
#pragma pop

#pragma dont_inline on
#pragma push
#pragma scheduling invalid_target
struct ActionSequence *initActionSequence(struct ActionSequence *sequence) {
    /* Initialize a freshly allocated ActionSequence: vtable, unloaded state and the
     * inline element storage that holds up to 16 (0x40 bytes of) elements. */
    sequence->vtable = ActionSequenceVtable;
    sequence->state = ACTION_SEQ_UNLOADED;
    sequence->elements = sequence->inlineElements;
    sequence->elementCapacity = 0x40;
    sequence->elementCount = 0;
    return sequence;
}
#pragma pop
#pragma dont_inline reset

#pragma push
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void *destroyActionSequence(void *sequence, int deleteFlag) {
    extern char ActionSequenceVtable[], sUnloadSequenceName[];
    struct AseElement { virtual void destroy(int); };
    struct SequenceFields { char pad[0x30]; void **elements; int elementCount; int elementCapacity; };
    char *src;
    int i;
    char *dst;
    int count;
    int offset;
    void **items;
    AseElement *entry;

    /* ActionSequence destructor (vtable slot +0x8): unload the sequence - release
       its elements, reset state and name to "UNLOADED_SEQUENCE", clear the element
       storage, and delete the object when deleteFlag is set. */
    if (sequence) {
        *(void **)sequence = ActionSequenceVtable;
        if (*(int *)((char *)sequence + 4)) {
            count = *(int *)((char *)sequence + 0x34);
            *(int *)((char *)sequence + 4) = 0;
            offset = count * 4;
            goto cleanup_check;
cleanup_body:
            items = *(void ***)((char *)sequence + 0x30);
            entry = (AseElement *)items[count];
            if (count >= 0 && count < *(int *)((char *)sequence + 0x34)) {
                if (count != *(int *)((char *)sequence + 0x34) - 1) {
                    items[count] = items[*(int *)((char *)sequence + 0x34) - 1];
                }
                *(int *)((char *)sequence + 0x34) = *(int *)((char *)sequence + 0x34) - 1;
            }
            if (entry) {
                entry->destroy(1);
            }
cleanup_check:
            if (count-- > 0) {
                offset -= 4;
                goto cleanup_body;
            }
        }
        src = sUnloadSequenceName;
        dst = (char *)sequence + 8;
        i = 0x14;
        goto copy_body;
copy_check:
        i--;
        if (i > 0) {
            goto copy_body;
        }
        dst[-1] = 0;
        goto copied;
copy_body:
        *dst++ = *src++;
        if ((signed char)dst[-1] != 0) {
            goto copy_check;
        }
copied:
        if ((int)sequence + 0x30) {
            if ((int)sequence + 0x30) {
                ((SequenceFields *)sequence)->elements = 0;
                ((SequenceFields *)sequence)->elementCount = 0;
                ((SequenceFields *)sequence)->elementCapacity = 0;
            }
        }
        if (deleteFlag > 0) {
            ((void (*)(void *))fn_80128668)(sequence);
        }
    }
    return sequence;
}
#pragma cplusplus reset
#pragma pop
/* CodeWarrior deleting-destructor helper: free the object with MemFree when deleteFlag > 0, then return it. */ int freeActionSeqObjectIfDeleting(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

#pragma push
#pragma scheduling invalid_target
#pragma cplusplus on
/* Load an ActionSequence from a value-file node: copy its name, collect its "element" children, and read its reset/lap/rumble attributes. */ extern "C" int ActionSequence_load(void *arg0, void *arg1) {
    /* Fills an ActionSequence (arg0) from a value-file node (arg1): reads the
     * "name" attribute, walks the node's children collecting the ones named
     * "element" (building each via createASEElement and appending to elements), and
     * reads the auto_reset / reset_time / trigger_resets / has_rumble /
     * first_active_lap / last_active_lap attributes.  Returns 1 on success,
     * 0 if the node has no "name". */
    struct Node {
        virtual const char *name();
    };
    struct Dummy {
        virtual void v0();
        virtual int has(char *);
        virtual void v2();
        virtual char *get(char *);
        virtual void v4();
        virtual void v5();
        virtual int getInt(char *, int);
        virtual void v7();
        virtual float value(float, char *);
        virtual void v9();
        virtual unsigned char flag(char *, int);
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
        virtual void v21();
        virtual Node *child(int);
    };
    struct Out {
        int pad0;
        int state;
        char name[0x14];
        float f1c;
        unsigned char b20;
        unsigned char b21;
        unsigned char b22;
        int i24;
        int i28;
        int pad2c;
        void **items;
        int count;
    };
    extern char sAseNameKey;
    extern char lbl_8055AC88;
    extern void *createASEElement(void *);
    extern void Abend_Log(const char *, const char *);
    extern int stricmp(const char *, const char *);
    char *base = &sAseStringPool;
    Node *node;
    int i;
    Dummy *obj = (Dummy *)arg1;
    Out *out = (Out *)arg0;
    char *src;
    int remaining;
    char *dst;
    if (obj->has(&sAseNameKey) == 0x0) {
        ((void (*)(const char *, ...))Abend_Log)(base + 0x44);
        return 0;
    }
    src = obj->get(&sAseNameKey);
    dst = out->name;
    remaining = 0x14;
    goto copy_body;
copy_limit:
    if (--remaining > 0)
        goto copy_body;
    dst[-1] = 0;
    goto copy_done;
copy_body:
    if ((signed char)(*dst++ = *src++) != 0)
        goto copy_limit;
copy_done:
    i = 0;
    goto loop_test;
loop_body:
    if (stricmp(node->name(), &lbl_8055AC88) == 0) {
        void *r = createASEElement(node);
        if (r != 0) {
            int n = out->count;
            void **items = out->items;
            out->count = n + 1;
            items[n] = r;
        }
    } else {
        ((void (*)(const char *, ...))Abend_Log)(base + 0x88, out->name, node->name());
    }
    i++;
loop_test:
    node = obj->child(i);
    if (node != 0) goto loop_body;
    out->b20 = obj->flag(base + 0xC8, 0);
    out->f1c = obj->value(10.0f, base + 0xD4);
    out->b21 = obj->flag(base + 0xE0, 1);
    out->b22 = obj->flag(base + 0xF0, 1);
    out->i24 = obj->getInt(base + 0xFC, -1);
    out->i28 = obj->getInt(base + 0x110, -1);
    out->state = 1;
    return 1;
}
#pragma cplusplus reset
#pragma pop

/* Do-nothing default hook in the action-sequence unit; no callers in this build. */ void noopActionSequenceDefaultHook(void) {
}

#pragma push
#pragma dont_inline on
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void resolveAseElementLinks(void *seq) {
    /* At race start (raceStartResolveAseLinks -> resolveAllAseElementLinks) run every element of one action
     * sequence's vtable+0x28 "resolve link" hook: most element types do nothing,
     * PhysPath_ASE caches its resolved path pointer there (PhysPathAse_resolveLink). */
    struct Element {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void resolveLink(); /* vtable +0x28 */
    };
    s32 offset;
    s32 i;
    Element *elem;
    i = 0;
    offset = 0;
    while (i < *(s32 *)((u8 *)seq + 0x34)) {
        elem = *(Element **)((u8 *)*(void **)((u8 *)seq + 0x30) + offset);
        elem->resolveLink();
        offset += 4;
        i += 1;
    }
}
#pragma pop
#pragma cplusplus reset

/* Intentional no-op (compiles to a bare 'blr'): a do-nothing default hook in
 * the action-sequence unit, like its neighbour noopActionSequenceDefaultHook. */
/* Do-nothing default hook in the action-sequence unit. */ void noopActionSequenceHook(void) {
}

#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Return nonzero if any element of the object's pointer array (+0x30, count at +0x34)
 * accepts the two test arguments through its Test hook (vtable +0x20); 0 if none does. */
extern "C" int testActionSequenceElements(void *elementList, int testArg1, int testArg2) {
    struct ASElement {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual int test(int testArg1, int testArg2);
    };
    int offset;
    int index;
    ASElement *element;

    index = 0;
    offset = 0;
    while (index < *(int *)((char *)elementList + 0x34)) {
        element = *(ASElement **)(*(char **)((char *)elementList + 0x30) + offset);
        if (element->test(testArg1, testArg2) != 0) {
            return 1;
        }
        offset += 4;
        index += 1;
    }
    return 0;
}
#pragma cplusplus reset
#pragma pop

/* ActionSequence virtual at vtable slot +0x30 (ActionSequenceVtable): a base-class stub
 * that always reports 0, like the zero-report stub at slot +0x2C. */
/* ActionSequence virtual at vtable slot +0x30: base-class stub that always reports 0. */ int actionSequenceZeroResultStub(void) {
    return 0;
}

#pragma dont_inline on
/* Start the given registered action sequence right away: same call as its
 * startFlag-0 twin stopActionSequenceNow, but with startFlag 1 (the "start" branch of
 * startOrStopActionSequence). */
void startActionSequenceNow(int sequence) {
    startActionSequence(sequence, 1);
}
/* Twin of startActionSequenceNow: call startActionSequence with startFlag 0, the
 * "stop" branch of startOrStopActionSequence (startActionSequence turns flag 0 into
 * element mode 1, flag 1 into mode 0). */
void stopActionSequenceNow(int sequence) {
    startActionSequence(sequence, 0);
}

  #pragma push
  #pragma use_lmw_stmw off
      #pragma cplusplus on

/* ActionSequence::Update - per-frame update of one loaded action sequence.
 * While the sequence plays it ticks its *_ASE elements, and once none of them
 * is waiting any more it either resets them all and goes ready again
 * (auto_reset) or ends.  In every other state it follows the lap of the race
 * leader and keeps the sequence ready only while that lap lies between
 * first_active_lap and last_active_lap. */
void updateActionSequence(int sequence) {
    /* One *_ASE element: state() is vtable+0x18, update() +0x2C and reset()
     * +0x30; the two leading slots are this ABI's destructor pair. */
    struct Element {
        virtual void destroy();
        virtual void destroyDeleting();
        virtual void v2();
        virtual void v3();
        virtual int state();
        virtual void v5();
        virtual void v6();
        virtual void apply(int mode);
        virtual void v8();
        virtual void update();
        virtual void reset();
    };
    /* One racer slot of the AI truck table (getDeitySlot). */
    struct RacerSlot {
        virtual void v0();
        virtual void v1();
        virtual struct RacerState *state();
    };
    extern int getRegisteredObject(int);
    extern void *getDeitySlot(int);
    extern int getDeitySlotCount(void);
    ActionSequence *seq = (ActionSequence *)sequence;
    if (seq->state == ACTION_SEQ_PLAYING) {
        int offset;
        int waiting;
        int i;
        waiting = 0;
        i = 0;
        offset = 0;
        goto test1;
loop1:
        {
            Element *elem = *(Element **)((char *)seq->elements + offset);
            int elemState = elem->state();
            if (elemState == 2) {
                waiting = 1;
                elem->update();
                elem->state();
            }
        }
        offset += 4;
        i++;
test1:
        if (i < seq->elementCount) goto loop1;
        if (waiting == 0) {
            unsigned char autoReset = seq->autoReset;
            if (autoReset != 0) {
                int j = 0;
                offset = 0;
                goto test2;
loop2:
                {
                    Element *nextElem = *(Element **)((char *)seq->elements + offset);
                    nextElem->reset();
                }
                offset += 4;
                j++;
test2:
                if (j < seq->elementCount) goto loop2;
                seq->state = ACTION_SEQ_READY;
                return;
            }
            seq->state = ACTION_SEQ_FINISHED;
        }
        return;
    }
    {
        int leaderLap = -1;
        int racer = 0;
        goto test3;
loop3:
        {
            RacerObject *player = (RacerObject *)getRegisteredObject(racer);
            if (player->competitorId == COMPETITOR_SETS_LAPS) {
                RacerSlot *slot = (RacerSlot *)getDeitySlot(racer);
                RacerState *racerState = slot->state();
                int lap = racerState->laps;
                if (lap > leaderLap) leaderLap = lap;
            }
            racer++;
        }
test3:
        if (racer < getDeitySlotCount()) goto loop3;
        if (leaderLap >= 0) {
            if (seq->state == ACTION_SEQ_READY) {
                if ((seq->firstActiveLap >= 0 && leaderLap < seq->firstActiveLap) ||
                    (seq->lastActiveLap >= 0 && leaderLap > seq->lastActiveLap)) {
                    seq->state = ACTION_SEQ_LAP_GAP;
                    return;
                }
            } else if (seq->state == ACTION_SEQ_LAP_GAP) {
                if ((seq->firstActiveLap < 0 || leaderLap >= seq->firstActiveLap) &&
                    (seq->lastActiveLap < 0 || leaderLap <= seq->lastActiveLap)) {
                    seq->state = ACTION_SEQ_READY;
                }
            }
        }
    }
}

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
/* Run every action in a sequence's element list, then mark the sequence ready.
 * The elements are polymorphic actions; run is vtable slot 0x34. */
extern "C" void resetActionSequence(struct ActionSequence *seq) {
    struct ActionElement {
        virtual void slot0();
        virtual void slot1();
        virtual void slot2();
        virtual void slot3();
        virtual void slot4();
        virtual void slot5();
        virtual void slot6();
        virtual void slot7();
        virtual void slot8();
        virtual void slot9();
        virtual void slot10();
        virtual void run();
    };
    int elementOffset;
    int index;
    void *element;
    if (seq->state != ACTION_SEQ_UNLOADED) {
        index = 0;
        elementOffset = 0;
        while (index < seq->elementCount) {
            element = *(void **)((char *)seq->elements + elementOffset);
            ((ActionElement *)element)->run();
            elementOffset += 4;
            index += 1;
        }
        seq->state = ACTION_SEQ_READY;
    }
}
#pragma cplusplus reset
#pragma pop
#pragma use_lmw_stmw reset

#pragma cplusplus reset
#pragma pop

#pragma dont_inline reset

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
void startActionSequence(int sequence, int startFlag) {
    /* Start/stop this action sequence's elements when it is ready (state 1):
       store startFlag, try applying mode (1 when startFlag is 0, else 0) to
       idle elements, and if any changed apply to the rest, then set state to 2. */
    struct AseElement {
        virtual void v0(); virtual void v1(); virtual void v2();
        virtual void v3(); virtual void v4();
        virtual int state();
        virtual void v6();
        virtual int apply(int);
    };
    struct ActionSequence *seq = (struct ActionSequence *)sequence;
    int offset;
    int mode;
    int changed;
    int i;
    if (seq->state != ACTION_SEQ_READY) return;
    seq->startFlag = startFlag;
    mode = ((unsigned char)startFlag == 0);
    changed = 0;
    i = 0;
    offset = 0;
    goto test1;
loop1:
    {
        AseElement *element = *(AseElement **)((int)seq->elements + offset);
        if (element->state() == 0 && element->apply(mode) != 0) changed = 1;
    }
    offset += 4;
    i++;
test1:
    if (i < seq->elementCount) goto loop1;
    if (changed == 0) goto done;
    {
        int j = 0;
        offset = 0;
        goto test2;
loop2:
        {
            AseElement *element = *(AseElement **)((int)seq->elements + offset);
            if (element->state() != 0) element->apply(mode);
        }
        offset += 4;
        j++;
test2:
        if (j < seq->elementCount) goto loop2;
    }
done:
    seq->state = ACTION_SEQ_PLAYING;
}
#pragma cplusplus reset
#pragma pop

/* ActionSequence base-class virtual at vtable slot +0x2C (ActionSequenceVtable):
 * a stub that always reports 0, like its neighbour actionSequenceZeroResultStub at +0x30. */
/* ActionSequence virtual at vtable slot +0x30: base-class stub that always reports 0. */ int actionSequenceZeroReportStub(void) {
    return 0;
}

extern float lbl_80562B04;
/* Update the global effect manager's target position from the given vector and
 * add 3.0 (lbl_80562B04) to its timer at gActionSequenceEffect+4; self is unused. */
/* Set the action-sequence 3D-sound effect position from the given vector and advance its timer by 3.0. */ void updateActionSequenceEffectPosition(void *self, void *position) {
    float oldTimer;
    float posY;
    float posX;
    float posZ;
    posX = *(float *)position;
    oldTimer = *(float *)(gActionSequenceEffect + 4);
    posY = *(float *)((unsigned char *)position + 4);
    posZ = *(float *)((unsigned char *)position + 8);
    *(float *)(gActionSequenceEffect + 0x14) = posX;
    *(float *)(gActionSequenceEffect + 0x18) = posY;
    *(float *)(gActionSequenceEffect + 0x1C) = posZ;
    *(float *)(gActionSequenceEffect + 4) = oldTimer + lbl_80562B04;
}

extern float f32One;
extern float sEffectDecayPerTick;
#pragma push
#pragma scheduling invalid_target
void tickGlobalEffectTimer(void) {
    /* Ticks the global action-sequence effect: decrements its timer by one tick's decay; while still positive, feeds min(1.0, timer) to the attached sound as its volume and re-arms its flags, otherwise marks the sound inactive. */
    extern char gActionSequenceEffect[];
    extern float f32Zero;
    extern float f32One;
    extern float sEffectDecayPerTick;
    char *manager;
    char *sound = *(char **)gActionSequenceEffect;
    if (sound == 0) return;
    manager = gActionSequenceEffect;
    if (*(float *)(manager + 4) > f32Zero) {
        float clamped = f32One;
        float remaining = *(float *)(manager + 4) - sEffectDecayPerTick;
        *(float *)(manager + 4) = remaining;
        clamped = (clamped < remaining) ? clamped : remaining;
        sound = *(char **)gActionSequenceEffect;
        if (clamped != *(float *)(sound + 8)) {
            sound[0x4d] = 1;
            *(float *)(sound + 8) = clamped;
        }
        sound = *(char **)gActionSequenceEffect;
        sound[0x4a] = 0;
        sound[0x4b] = 1;
        sound[0x49] = 1;
        return;
    }
    sound[0x4a] = 1;
    sound[0x4c] = 0;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void loadActionSequences(char *valueFile) {
    /* Load the "action_sequence" table of a value file: for its top-level node named
     * "action_sequence", allocate an ActionSequence, fill it from that node, append it to
     * the global actionSequenceList, and release the parsed table afterwards (an
     * ActionSequence whose load fails is released instead). */
    struct Manager { virtual void v0(); virtual void *get(int); };
    struct Node { virtual const char *name(); };
    struct Releasable { virtual void release(int); };
    extern void *getQuietValueFile(void);
    extern void releaseValueFile(void *);
    extern void *initActionSequence(void *);
    extern int ActionSequence_load(void *, void *);
    extern void *operatorNew(int, void *);
    extern void Abend_Log(const char *, const char *);
    extern int stricmp(const char *, const char *);
    extern char sAseStringPool;
    extern int actionSequenceList[];
    char *strings = (char *)&sAseStringPool;
    void *sequence;
    Manager *manager = (Manager *)getQuietValueFile();
    Node *node;
    const char *name;
    int index;
    if (!manager) { ((void (*)(const char *, ...))Abend_Log)(strings + 0x120 /* "ActionSequence: can't load value file %s" */, valueFile); return; }
    index = 0;
    goto fetch;
body:
    name = node->name();
    if (stricmp(name, strings + 0x150 /* "action_sequence" */) == 0) {
        sequence = operatorNew(0x13c, strings + 0x160 /* "ActionSequence" */);
        if (sequence) sequence = initActionSequence(sequence);
        if (ActionSequence_load(sequence, node)) {
            int count = actionSequenceList[1];
            void **items = (void **)actionSequenceList[0];
            actionSequenceList[1] = count + 1;
            items[count] = sequence;
        } else if (sequence) ((Releasable *)sequence)->release(1);
    }
    index++;
fetch:
    node = (Node *)manager->get(index);
    if (node) goto body;
    releaseValueFile(manager);
}
#pragma cplusplus reset
#pragma pop

              extern int actionSequenceList[];
#pragma scheduling invalid_target
/* Tick every action sequence in the global list (actionSequenceList). */                 int updateAllActionSequences(void *unused) {
    /* Tick every action sequence in the global list (actionSequenceList). */
    int offset;
    int i;

    offset = 0;
    i = 0;
    while (i < actionSequenceList[1]) {
        updateActionSequence(*(int *)((char *)actionSequenceList[0] + offset));
        offset += 4;
        i += 1;
    }
}
extern void resetActionSequence();
/* Calls resetActionSequence for each element in the global list at actionSequenceList. */
/* Reset every action sequence in the global list (actionSequenceList), the reset-side twin of updateAllActionSequences. */ int resetAllActionSequences(void *alarm) {
    int byteOffset;
    int sequenceIndex;
    byteOffset = 0;
    sequenceIndex = 0;
    while (sequenceIndex < actionSequenceList[1]) {
        resetActionSequence(*(int *)((char *)actionSequenceList[0] + byteOffset));
        byteOffset += 4;
        sequenceIndex += 1;
    }
}

#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline on
#pragma cplusplus on
/* Iterates the container's entry list (items at +0x30, count at +0x34) and invokes virtual slot v4 on each entry. */
/* Call each ActionSequence element's resource-release hook (vtable slot 0x10) for every entry in the sequence's element array. */ extern "C" void releaseActionSequenceElementResources(void *container) {
    struct Entry {
        virtual void v0();
        virtual void v1();
        virtual void v4();
    };
    int byteOffset = 0;
    int entryIndex = 0;
    while (entryIndex < *(int *)((char *)container + 0x34)) {
        Entry *entry = *(Entry **)((char *)*(void **)((char *)container + 0x30) + byteOffset);
        entry->v4();
        byteOffset += 4;
        entryIndex += 1;
    }
}
#pragma cplusplus reset
#pragma pop
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Destroy every ActionSequence in the global actionSequenceList: tick each one's elements, remove it from the list (swap-with-last), then release it. */ extern "C" void destroyAllActionSequences(void) {
    /* Destroy all entries in the global object list: clean up each, remove from list (swap-with-last), and release. */
    struct Entry { virtual void release(int); };
    int sequenceCount;
    void *sequence;
    sequenceCount = actionSequenceList[1];
    goto check;
loop:
    sequence = ((void **)actionSequenceList[0])[sequenceCount];
    releaseActionSequenceElementResources(sequence);
    if (sequenceCount >= 0 && sequenceCount < actionSequenceList[1]) {
        if (sequenceCount != actionSequenceList[1] - 1) {
            ((void **)actionSequenceList[0])[sequenceCount] = ((void **)actionSequenceList[0])[actionSequenceList[1] - 1];
        }
        actionSequenceList[1] = actionSequenceList[1] - 1;
    }
    if (sequence != 0) {
        ((Entry *)sequence)->release(1);
    }
check:
    if (sequenceCount-- > 0) {
        goto loop;
    }
}
#pragma cplusplus reset
#pragma pop

#pragma cplusplus on
extern "C" void resolveAseElementLinks(void *);
#pragma cplusplus reset
/* Resolve the cross-element links of every action sequence in the global list (actionSequenceList). */ int resolveAllAseElementLinks(void *alarm) {
    /* Call resolveAseElementLinks for each entry in the global object list at actionSequenceList. */
    int byteOffset;
    int index;
    byteOffset = 0;
    index = 0;
    while (index < actionSequenceList[1]) {
        resolveAseElementLinks(*(void **)((char *)actionSequenceList[0] + byteOffset));
        byteOffset += 4;
        index += 1;
    }
}

extern int strcmp(const char *, const char *);
#pragma push
#pragma use_lmw_stmw off
/* Searches the global ActionSequence list (actionSequenceList) for an entry whose name field (+0x08) matches name, returning the ActionSequence or 0 if not found. */
void *lookupActionSequence(const char *name) {
    void **sequences;
    int count;
    int i;
    char *seq;
    sequences = (void **)actionSequenceList[0];
    count = actionSequenceList[1];
    i = 0;
    while (i < count) {
        seq = (char *)*sequences;
        if (strcmp(seq + 8, name) == 0) {
            return seq;
        }
        sequences++;
        i++;
    }
    return 0;
}
#pragma pop
extern float lbl_80562B00;
/* Returns the reset time (resetTime, +0x1C) of an action sequence registered in
 * actionSequenceList, or the default 10.0f (lbl_80562B00) if it is not registered. */
float getRegisteredSequenceResetTime(void *seq) {
    void **entries;
    int count;
    if (seq == 0) {
        return lbl_80562B00;
    }
    entries = (void **)actionSequenceList[0];
    count = actionSequenceList[1];
    while (count > 0) {
        if (entries[0] == seq) {
            return ((struct ActionSequence *)seq)->resetTime;
        }
        entries++;
        count--;
    }
    return lbl_80562B00;
}

/* Return the "trigger_resets" flag (+0x21) of an action sequence if it is
 * registered in the global ActionSequence list (actionSequenceList), else 0. */
unsigned char getSequenceTriggerResets(void *sequence) {
    void **entries;
    int count;
    if (sequence == 0) {
        return 0;
    }
    entries = (void **)actionSequenceList[0];
    count = actionSequenceList[1];
    while (count > 0) {
        if (entries[0] == sequence) {
            return ((struct ActionSequence *)sequence)->triggerResets;
        }
        entries++;
        count--;
    }
    return 0;
}

/* Find sequence in the loaded actionSequenceList and start (flag 1) or stop (flag 0) it via its start twins. */ void startOrStopActionSequence(void *sequence, int start) {
    /* Run a registered action sequence now, either starting or stopping it. */
    void **entries;
    int count;
    int i;
    if (sequence == 0) {
        return;
    }
    entries = (void **)actionSequenceList[0];
    count = actionSequenceList[1];
    for (i = 0; i < count; i++) {
        if (entries[i] == sequence) {
            if (start != 0) {
                startActionSequenceNow((int)sequence);
            } else {
                stopActionSequenceNow((int)sequence);
            }
            return;
        }
    }
}

#pragma dont_inline on
/* Return nonzero if the registered action sequence `sequence` is in
 * actionSequenceList and its state field (+0x4) equals `state`
 * (see ACTION_SEQ_*); 0 when the sequence is not in the list. */
int isActionSequenceInState(int sequence, int state) {
    void **entries;
    int count;
    entries = (void **)actionSequenceList[0];
    count = actionSequenceList[1];
    while (count > 0) {
        if (entries[0] == (void *)sequence) {
            return state == *(int *)((char *)sequence + 4);
        }
        entries++;
        count--;
    }
    return 0;
}
#pragma dont_inline off

#pragma scheduling reset
/* Predicate: tests whether the registered action sequence is in the PLAYING (2)
 * state by tail-calling isActionSequenceInState (the READY / LAP_GAP siblings do the
 * same); the answer is discarded because the outer wrapper ignores it. */
void isActionSequencePlaying(int sequence) {
    (void)isActionSequenceInState(sequence, ACTION_SEQ_PLAYING);
}
/* Tail-call wrapper: report whether the registered action sequence is idle (state
 * ACTION_SEQ_READY); the answer is deliberately discarded. */
void isActionSequenceReady(int sequence) {
    (void)isActionSequenceInState(sequence, ACTION_SEQ_READY);
}

/* Return nonzero when the registered action sequence's state field (+0x4) equals 4 (ACTION_SEQ_LAP_GAP), or 0
 * when the sequence is not registered in the global action sequence list. */
int isActionSequenceLapGap(int sequence) {
    return isActionSequenceInState(sequence, 4);
}

#pragma scheduling invalid_target
#pragma dont_inline on
/* If the sequence is registered in the global action sequence list, test its guard
 * against testArg1/testArg2 and return that result; return 0 when it is not registered. */
int testRegisteredActionSequence(void *sequence, int testArg1, int testArg2) {
#define gActionSequenceList actionSequenceList
#define ActionSequence_test testActionSequenceElements
    void **entries = (void **)gActionSequenceList[0];
    int count = gActionSequenceList[1];
    int i;
    for (i = 0; i < count; i++) {
        if (entries[i] == sequence) {
            return ((int (*)(void *, int, int))ActionSequence_test)(sequence, testArg1, testArg2);
        }
    }
    return 0;
#undef ActionSequence_test
#undef gActionSequenceList
}

/* Return the "has_rumble" flag (+0x22) of an action sequence if it is registered
 * in the global ActionSequence list (actionSequenceList), else 0. */
int actionSequenceHasRumble(void *actionSeq) {
    void **entries = (void **)actionSequenceList[0];
    int count = actionSequenceList[1];
    int i;
    for (i = 0; i < count; i++) {
        if (entries[i] == actionSeq) {
            return *((u8 *)actionSeq + 0x22);
        }
    }
    return 0;
}

extern char vtable_Obstacle_ASE[];
/* Obstacle_ASE constructor: install the class vtable at +0 and the dispatch
 * sub-object's vtable (vtable+0x38) at +4, clear the dispatch-list word at +8, and
 * set up the two inline fixed lists -- one headed at +0x10 (storage +0x1C, capacity
 * 4) and one headed at +0x70 (storage +0x7C, capacity 0x40). */
void initObstacleASE(void *object) {
    char *self;
    char *obstacleVtable;
    char *list1Storage;
    char *list2Storage;
    int zero;
    int list1Size;
    int list2Size;
    self = object;
    obstacleVtable = vtable_Obstacle_ASE;
    *(void **)self = obstacleVtable;
    zero = 0;
    list1Storage = self + 0x1C;
    *(void **)(self + 4) = obstacleVtable + 0x38;
    list2Storage = self + 0x7C;
    list1Size = 4;
    *(int *)(self + 8) = zero;
    list2Size = 0x40;
    *(void **)(self + 0x10) = list1Storage;
    *(int *)(self + 0x18) = list1Size;
    *(int *)(self + 0x14) = zero;
    *(void **)(self + 0x70) = list2Storage;
    *(int *)(self + 0x78) = list2Size;
    *(int *)(self + 0x74) = zero;
}

extern void removeFromSecondDispatchList(void *);
/** Scalar deleting destructor of an Obstacle_ASE element (the CodeWarrior
 *  deleting-destructor shape): reinstall the element's own vtable and its dispatch
 *  sub-object's vtable, unlink the element from the second dispatch list, clear the
 *  two inline list headers, and free the element when shouldFree > 0.
 *  Returns the element. */
void *destroyObstacleASE(void *element, int shouldFree) {
    char *listNode;
    void *dispatchVtable;
    void *elementVtable;
    if (element != 0) {
        /* Reinstall the element's own vtable and the vtable of the dispatch
         * sub-object embedded at +4 (so the virtuals called below dispatch here). */
        elementVtable = vtable_Obstacle_ASE;
        dispatchVtable = (char *)elementVtable + 0x38;
        *(void **)element = elementVtable;
        *(void **)((char *)element + 4) = dispatchVtable;
        /* +8 is nonzero while the element sits in the second dispatch list; the
         * node handed to the list is the sub-object at +4. */
        if (*(int *)((char *)element + 8) != 0) {
            *(int *)((char *)element + 8) = 0;
            listNode = (char *)element;
            if (element != 0) listNode += 4;
            removeFromSecondDispatchList(listNode);
            *(int *)((char *)element + 0xC) = -1;
        }
        /* Inline list 2 header at +0x70: storage pointer at +0x7C, capacity 0x40.
         * The doubled "(unsigned int)element + 0x70 != 0" test is the inlined
         * clear helper's null check on the embedded list address: always true, and
         * kept because it is what the compiler emitted. */
        if ((unsigned int)element + 0x70 != 0) {
            if ((unsigned int)element + 0x70 != 0) {
                *(int *)((char *)element + 0x70) = 0;
                *(int *)((char *)element + 0x74) = 0;
                *(int *)((char *)element + 0x78) = 0;
            }
        }
        /* Inline list 1 header at +0x10: storage +0x1C, capacity 4. */
        if ((unsigned int)element + 0x10 != 0) {
            if ((unsigned int)element + 0x10 != 0) {
                *(int *)((char *)element + 0x10) = 0;
                *(int *)((char *)element + 0x14) = 0;
                *(int *)((char *)element + 0x18) = 0;
            }
        }
        /* shouldFree > 0 means the element itself is owned by the caller: hand it to
         * the game's operator delete, fn_80128668, i.e. MemFreeRing(element, 3). */
        if (shouldFree > 0) {
            ((int (*)(void *))fn_80128668)(element);
        }
    }
    return element;
}

#pragma push
#pragma scheduling invalid_target
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" int fn_801D5BBC(void *out, void *object) {
    extern char sAseStringPool;
    extern char lbl_8055AC90;
    extern char lbl_8055AC98;
    extern char lbl_8055ACA0;
    extern char lbl_8055ACA8;
    extern float sMinusOne;
    extern float sFramesPerSecond;
    extern void boundedSprintf(char *, int, char *, ...);
    extern void addToSecondDispatchList(s32);
    extern void Abend_Log(const char *, const char *);
    struct Vec3 {
        float x;
        float y;
        float z;
    };
    struct Dummy {
        virtual void v0();
        virtual int has(char *);
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual int get(char *);
        virtual int count(char *, int);
        virtual void v7();
        virtual float value(char *, float);
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual Vec3 vector2(char *, Vec3);
    };
    char *base = &sAseStringPool;
    int result = 0;
    int i;
    char name[20];

    *(int *)((char *)out + 0xC) = ((Dummy *)object)->count(base + 0x170, -1);
    if (*(int *)((char *)out + 0xC) >= 0) {
        for (i = 0; i < 4; i++) {
            int *entry;
            float f;
            int n;
            boundedSprintf(name, 0x14, base + 0x17C, i);
            if (((Dummy *)object)->has(name) != 0) {
                n = *(int *)((char *)out + 0x14);
                *(int *)((char *)out + 0x14) = n + 1;
                entry = (int *)(*(int *)((char *)out + 0x10) + n * 8);
                entry[0] = ((Dummy *)object)->get(name);
                boundedSprintf(name, 0x14, base + 0x190, i);
                f = ((Dummy *)object)->value(name, 0.0f);
                ((float *)entry)[1] = f * f;
            }
        }
        {
            *(float *)((char *)out + 0x60) = ((Dummy *)object)->value(&lbl_8055AC90, 0.0f);
            *(float *)((char *)out + 0x64) = ((Dummy *)object)->value(&lbl_8055AC98, *(float *)((char *)out + 0x60));
        }
        {
            Vec3 v;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            const Vec3 &r = ((Dummy *)object)->vector2(&lbl_8055ACA0, v);
            *(float *)((char *)out + 0x3C) = r.x;
            *(float *)((char *)out + 0x40) = r.y;
            *(float *)((char *)out + 0x44) = r.z;
        }
        {
            const Vec3 &r = ((Dummy *)object)->vector2(&lbl_8055ACA8, *(Vec3 *)((char *)out + 0x3C));
            *(float *)((char *)out + 0x48) = r.x;
            *(float *)((char *)out + 0x50) = r.z;
            *(float *)((char *)out + 0x4C) = r.y;
        }
        {
            Vec3 v;
            v.y = 0.0f;
            v.x = 0.0f;
            v.z = 0.0f;
            const Vec3 &r = ((Dummy *)object)->vector2(base + 0x1A0, v);
            *(float *)((char *)out + 0x54) = r.x;
            *(float *)((char *)out + 0x58) = r.y;
            *(float *)((char *)out + 0x5C) = r.z;
        }
        *(int *)((char *)out + 0x68) = (int)(59.94f * ((Dummy *)object)->value(base + 0x1AC, -1.0f));
        if (out != 0) {
            addToSecondDispatchList((s32)((char *)out + 4));
            *(int *)((char *)out + 0x8) = 1;
        }
        result = 1;
    } else {
        ((void (*)(const char *, ...))Abend_Log)(base + 0x1BC);
    }
    return result;
}

/* Starts an obstacle action sequence event, giving each obstacle in its group a random throw and entering a timed wait before release. */ extern "C" s32 startObstacleActionSequenceEvent(void *event) {
    /* ObstacleActionSequenceEvent's start step: hand every obstacle of the
     * event's group a random throw.
     *
     * While the event is ready (state 1), each obstacle collected in its list
     * (+0x70, count +0x74 -- addCollectableToEvent appends the nodes whose "group_id"
     * matches the event's own, read into +0x0C by fn_801D5BBC) gets a direction
     * drawn at random between "dir1" (+0x3C) and "dir2" (+0x48) and a speed
     * drawn between "speed1" (+0x60) and "speed2" (+0x64); both draws come from
     * RNG slot 4 through randFloatInRange().  A degenerate draw -- a direction of
     * (almost) zero length, or a zero speed -- only tells the obstacle to stop
     * (vtable +0x20); otherwise the direction is normalised, scaled to that
     * speed and handed to the obstacle's throw method (vtable +0x24) together
     * with the event's "throw_pt" (+0x54).
     *
     * The event then waits "reset_timeout" (+0x68, seconds already scaled to
     * frames) in state 2 with its start tick in +0x6C -- resetObstacleActionSequenceEvent() releases
     * the obstacles once that is up -- or, with no timeout, goes straight to
     * state 3.  Returns 1 when it ran and 0 when the event was not ready. */
    struct Vec { f32 x, y, z; };
    struct Obstacle {
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5();
        virtual void stop(s32);                /* vtable +0x20 */
        virtual void setThrow(void *, void *); /* vtable +0x24 */
    };
#define kState          0x08  /* 1 ready, 2 waiting for the reset, 3 done */
#define kDir1           0x3C  /* "dir1": one end of the random direction */
#define kDir2           0x48  /* "dir2": the other end */
#define kThrowPoint     0x54  /* "throw_pt", handed to the obstacle as-is */
#define kSpeed1         0x60  /* "speed1": slowest throw */
#define kSpeed2         0x64  /* "speed2": fastest throw */
#define kResetTimeout   0x68  /* frames to wait before releasing, <=0: none */
#define kStartTick      0x6C  /* frame tick the wait began */
#define kObstacles      0x70  /* the group's obstacles; count at +0x74 */
#define kObstacleCount  0x74
#define kRandomSlot     4     /* the RNG slot randFloatInRange() draws from */
#define kNearZero       s_floatEpsilon /* 2.35e-38: bound under which it is zero */
#define kBlendMin       f32Zero /* 0.0f */
#define kBlendMax       f32One /* 1.0f */
#define gFrameTick      gFrameCount /* global frame-tick counter */

    char *self = (char *)event;
    Vec dir, velocity;
    f32 d1x, d2x, d1y, d1z, d2z, d2y;
    f32 dirX, dirY, dirZ;
    f32 speed, blend;
    s32 byteOffset, i;

    if (*(s32 *)(self + kState) == 1) {
        f32 zero = kBlendMin;
        i = 0;
        byteOffset = 0;
        while (i < *(s32 *)(self + kObstacleCount)) {
            f32 mag;
            speed = randFloatInRange(kRandomSlot, kBlendMin, kBlendMax);
            blend = randFloatInRange(kRandomSlot, kBlendMin, kBlendMax);
            d2z = *(f32 *)(self + kDir2 + 8);
            d1z = *(f32 *)(self + kDir1 + 8);
            d2y = *(f32 *)(self + kDir2 + 4);
            d1y = *(f32 *)(self + kDir1 + 4);
            d2x = *(f32 *)(self + kDir2);
            d1x = *(f32 *)(self + kDir1);
            dirZ = d1z + blend * (d2z - d1z);
            dirY = d1y + blend * (d2y - d1y);
            dirX = d1x + blend * (d2x - d1x);
            dir.x = dirX; dir.y = dirY; dir.z = dirZ;
            speed = *(f32 *)(self + kSpeed1) + speed * (*(f32 *)(self + kSpeed2) - *(f32 *)(self + kSpeed1));
            velocity.x = zero; velocity.y = zero; velocity.z = zero;
            mag = PSVECDotProduct(&dir, &dir);
            mag = (float)__fabs(mag);
            if (mag <= kNearZero || (mag = (float)__fabs(speed)) <= kNearZero) {
                Obstacle *obstacle = *(Obstacle **)(*(char **)(self + kObstacles) + byteOffset);
                obstacle->stop(1);
            } else {
                Obstacle *obstacle;
                PSVECNormalize(&dir, &dir);
                velocity.x = dir.x * speed; velocity.y = dir.y * speed; velocity.z = dir.z * speed;
                obstacle = *(Obstacle **)(*(char **)(self + kObstacles) + byteOffset);
                obstacle->setThrow(&velocity, self + kThrowPoint);
            }
            byteOffset += 4;
            i += 1;
        }
        if (*(s32 *)(self + kResetTimeout) > 0) {
            *(s32 *)(self + kState) = 2;
            *(s32 *)(self + kStartTick) = gFrameTick;
        } else {
            *(s32 *)(self + kState) = 3;
        }
        return 1;
    }
    return 0;
#undef kState
#undef kDir1
#undef kDir2
#undef kThrowPoint
#undef kSpeed1
#undef kSpeed2
#undef kResetTimeout
#undef kStartTick
#undef kObstacles
#undef kObstacleCount
#undef kRandomSlot
#undef kNearZero
#undef kBlendMin
#undef kBlendMax
#undef gFrameTick
}

#pragma cplusplus reset
#pragma scheduling reset
#pragma pop

#pragma dont_inline reset
#pragma scheduling reset

#pragma cplusplus on
#pragma push
#pragma scheduling invalid_target
/* Reset step of an ObstacleActionSequenceEvent: when the state is waiting (2) and the frame timeout has elapsed, call release() on every obstacle in the group's list, then mark the event done (3). */ extern "C" void resetObstacleActionSequenceEvent(void *event) {
    int *fields = (int *)event;
    int offset;
    int obstacleIndex;
    void *obstacle;
    struct Obstacle {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
        virtual void release(); /* vtable +0x24 */
    };
    /* ObstacleActionSequenceEvent's reset step: fields[2] is the state (2 = waiting
     * for the reset); fields[0x1B] is the tick the wait began and fields[0x1A] the
     * timeout in frames (gFrameCount is the global frame tick). Once the timeout
     * has elapsed, call release() (vtable +0x24) on every obstacle in the group's
     * list at fields[0x1C] (count at fields[0x1D]), then mark the event done (3). */
    if (fields[2] == 2 && gFrameCount - fields[0x1B] >= fields[0x1A]) {
        obstacleIndex = 0;
        offset = 0;
        while (obstacleIndex < fields[0x1D]) {
            obstacle = *(void **)((char *)fields[0x1C] + offset);
            ((Obstacle *)obstacle)->release();
            offset += 4;
            obstacleIndex++;
        }
        fields[2] = 3;
    }
}
#pragma pop
#pragma cplusplus reset

// One value of an action-sequence group and how strong the object's vector has
// to be (its squared length) for the value to fire; the table is in step order.
struct ActionThreshold {
    int value;                  // +0x00 what the group sends when this step is reached
    float limit;                // +0x04 least squared length that reaches it
};

// An action-sequence group: the id its objects must carry and the values it can
// send, in the order their thresholds have to be passed.
struct ActionGroup {
    unsigned char pad[0xC];     // +0x00 the group's own state
    int groupId;                // +0x0C id the object's "group_id" must equal
    struct ActionThreshold *thresholds;  // +0x10 the value/threshold table
    int count;                  // +0x14 entries in it
};

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma cplusplus on
/* Fire an action-sequence group at an object: only if the object carries the group's id, send one 32-byte record per squared-length threshold its transformed vector reaches. */ extern "C" void fireActionSequenceGroup(void *group, void *object, void *inputVector) {
    // Fire an action-sequence group at an object: unless the object's "group_id"
    // parameter is this group's, do nothing; otherwise send one record for every
    // threshold the object's transformed vector is long enough to pass, stopping
    // at the first threshold it does not reach.
    struct ActionObject {               // the object the group is fired at
        virtual void *get();            // +0x8  its parameter set
        virtual void v1();
        virtual void v2();
        virtual void *transform();      // +0x14 the vector in the object's own space
        virtual short index();          // +0x18 which of the object's slots this is
        virtual void v5();
    };
    struct ParameterSet {               // an object's values, looked up by name
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual int find(char *, int);  // +0x20 the id of a name, -1 when absent
    };
    struct GroupRecord {                // the 32 bytes sent per threshold reached
        float input[3];                 // the vector handed to the group
        float output[3];                // that vector as the object sees it
        short index;                    // the object's slot
        short pad;
        int value;                      // what this threshold is worth
    };
    extern float PSVECDotProduct(float *, float *);
    extern void appendEventRecord(int, void *, int);
    struct GroupRecord record;
    float inZ;
    float inY;
    float inX;
    float length;   // squared length of the transformed vector
    int offset;
    int sent;
    int valid;
    int groupId;
    void *params;
    float *transformed;

    if (((struct ActionGroup *)group)->count <= 0) return;
    params = ((struct ActionObject *)object)->get();
    if (((struct ActionGroup *)group)->groupId < 0) goto is_invalid;
    if (params == 0) goto is_invalid;
    groupId = ((struct ParameterSet *)params)->find(lbl_803385D0, -1);
    if (groupId != ((struct ActionGroup *)group)->groupId) goto is_invalid;
    valid = 1;
    goto check_valid;
is_invalid:
    valid = 0;
check_valid:
    if (valid == 0) return;
    inX = ((float *)inputVector)[0];
    inY = ((float *)inputVector)[1];
    inZ = ((float *)inputVector)[2];
    record.input[0] = inX;
    record.input[1] = inY;
    record.input[2] = inZ;
    transformed = (float *)((struct ActionObject *)object)->transform();
    record.output[0] = transformed[0];
    record.output[1] = transformed[1];
    record.output[2] = transformed[2];
    record.index = ((struct ActionObject *)object)->index();
    length = PSVECDotProduct(record.output, record.output);
    sent = 0;
    offset = 0;
    goto threshold_test;
threshold_loop:
    {
        struct ActionThreshold *step = (struct ActionThreshold *)
            ((char *)((struct ActionGroup *)group)->thresholds + offset);
        if (length < step->limit) return;  // the object is not moving fast enough
        record.value = step->value;
        appendEventRecord(10, &record, 32);
    }
    offset += 8;
    sent += 1;
threshold_test:
    if (sent < ((struct ActionGroup *)group)->count) goto threshold_loop;
}
#pragma pop

/* CameraShake_ASE constructor: install the vtable at +0 and clear the fields at +4 and +0x14. */ void initCameraShakeASE(void *self) {
    /* CameraShake_ASE constructor: install the vtable at +0 and clear the fields at +4 and +0x14. */
    *(int *)((char *)self + 4) = 0;
    *(char **)((char *)self + 0) = gCameraShakeASEVtable;
    *(int *)((char *)self + 0x14) = 0;
}

/* Aliases for the shared heap free entry points (project-wide renames are blocked). */
#define freeOwnedHeapBlock    freeRingAllocBlock
#define deleteCppObjectObj    fn_80128668

#pragma push
#pragma scheduling invalid_target
/* CameraShake_ASE destructor: restore the vtable, clear the field at +4,
 * free the owned block at +0x14 and optionally delete the object. */
void *destroyCameraShakeASE(void *object, int shouldDelete) {
    s32 ownedBlock;
    if (object != 0) {
        ownedBlock = *(s32 *)((char *)object + 0x14);
        *(char **)object = gCameraShakeASEVtable;
        *(s32 *)((char *)object + 4) = 0;
        if (ownedBlock != 0) freeRingAllocBlock(ownedBlock);
        if (shouldDelete > 0) ((void (*)(void *))fn_80128668)(object);
    }
    return object;
}
#pragma pop
#pragma cplusplus on
struct Dummy6320 {
    virtual void v0();
    virtual int getBool(const char *);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual float getFloat(const char *);
    virtual float getFloatArg(const char *, float);
    virtual void v9();
    virtual signed char getS8(const char *, int);
    virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual int getBool2(const char *);
};
#pragma push
#pragma scheduling 603
/* Parse length/delay/amount/bound/run_solo from the config into a timed effect record
   (times to frames at 59.94 fps); returns 0 if a key is missing or negative. */
extern "C" int initTimedEffectFromConfig(void *effectRecord, void *object) {
    extern char sAseStringPool;
    extern char sLengthKey, sDelayKey, sAmountKey, sBoundKey;
    extern float f32Zero, sHalfFloat, sFramesPerSecond;
    extern int readNumberedIntPairs(void);
    extern void Abend_Log(const char *, const char *);
    char *logMessages = &sAseStringPool;
    float lengthSeconds;
    Dummy6320 *config = (Dummy6320 *)object;
    #define LOG ((void (*)(const char *, ...))Abend_Log)
    if (config->getBool(&sLengthKey) == 0) { LOG(logMessages + 0x210); return 0; }
    lengthSeconds = config->getFloat(&sLengthKey);
    if (lengthSeconds < f32Zero) { LOG(logMessages + 0x254, lengthSeconds); return 0; }
    {
        float delayDefault = f32Zero;
        *(int *)((char *)effectRecord + 0xC) = (int)(sFramesPerSecond * lengthSeconds);
        *(int *)((char *)effectRecord + 8) = (int)(sFramesPerSecond * config->getFloatArg(&sDelayKey, delayDefault));
    }
    if (config->getBool(&sAmountKey) == 0) { LOG(logMessages + 0x2A4); return 0; }
    *(float *)((char *)effectRecord + 0x10) = config->getFloatArg(&sAmountKey, sHalfFloat);
    if (*(float *)((char *)effectRecord + 0x10) < 0.0f) { LOG(logMessages + 0x2E8, *(float *)((char *)effectRecord + 0x10)); return 0; }
    *(int *)((char *)effectRecord + 0x14) = 0;
    if (config->getBool2(&sBoundKey)) *(int *)((char *)effectRecord + 0x14) = readNumberedIntPairs();
    *(signed char *)((char *)effectRecord + 0x18) = config->getS8(logMessages + 0x338, 0);
    *(int *)((char *)effectRecord + 4) = 1;
    return 1;
}
#pragma pop
#pragma cplusplus reset

/* AX effect helper: return the address of the LFO sine table used by the FX. */
int *__AXFXGetLfoSinTable_801D64F4(void) {
    extern char lbl_803387A8[];
    return (int *)lbl_803387A8;
}

/* Return the state (enum TimedEffectState) of a timed effect cue at +0x4. */ int getTimedEffectState(int effect) {
    /* Return the state (enum TimedEffectState) of a timed effect cue. */
    return ((int *)effect)[1];
}

/* Start a ready timed effect cue: when its state is READY (1), record the current frame tick as its start tick (+0x1C), move it to RUNNING (2) and report success (1). A cue that is not ready is left alone and reports failure (0). */
int startReadyTimedEffect(int effect) {
    if (((int *)effect)[1] == TIMED_EFFECT_READY) {
        ((int *)effect)[7] = gFrameCount;
        ((int *)effect)[1] = TIMED_EFFECT_RUNNING;
        return 1;
    }
    return 0;
}

#pragma push
#pragma scheduling invalid_target
/* While active (state 2), after start delay iterate objects from getRegisteredObject
 * and apply updateCameraSoundLevel to those passing optional filter isPointInsideBound; advance
 * to state 3 once start+duration has elapsed. */
/* Step a timed effect cue: while RUNNING and past the frame delay, report each registered object's value (through the optional polygon filter) to the value tracker, then finish once delay+length frames elapsed. */ void updateTimedEffectCue(void *self) {
    extern int isPointInsideBound(int, int);
    extern int getRegisteredObject(int);
    extern void updateCameraSoundLevel(int, float);
    int obj;
    int index;
    int filterId;
    if (*(int *)((char *)self + 4) != 2) return;
    if (gFrameCount - *(int *)((char *)self + 0x1C) < *(int *)((char *)self + 8))
        goto finish;
    index = 0;
    goto fetch;
process:
    filterId = *(int *)((char *)self + 0x14);
    if (filterId == 0 || isPointInsideBound(obj, filterId) != 0)
        updateCameraSoundLevel(obj, *(float *)((char *)self + 0x10));
    index++;
fetch:
    obj = getRegisteredObject(index);
    if (obj != 0) goto process;
finish:
    if (gFrameCount - *(int *)((char *)self + 0x1C) >= *(int *)((char *)self + 8) + *(int *)((char *)self + 0xC))
        *(int *)((char *)self + 4) = 3;
}
#pragma scheduling reset
#pragma pop
/* Clamps an action-sequence element's state to READY(1): any nonzero state becomes 1, state 0 (unset) is left alone. */
void clampAseStateToReady(AseElementHeader *element) {
    if (element->state != 0) {
        element->state = 1;
    }
}

#pragma scheduling invalid_target
/* Constructor for a TrackEffect action-sequence element: installs its vtable (trackEffectASEVtable) and resets its state to 0. */ void initTrackEffectASE(AseElementHeader *effect) {
    extern char trackEffectASEVtable[];
    effect->typeInfo = trackEffectASEVtable;
    effect->state = 0;
}
#pragma scheduling reset

/* Scalar deleting destructor for an action-sequence element (name table at +0,
 * state at +4): clear the element's state and, when deleteFlag > 0, free it
 * (see fn_80128668). */
AseElementHeader *destroyActionSequenceElement(AseElementHeader *element, int deleteFlag) {
    if (element != 0) {
        element->state = 0;
        if (deleteFlag > 0) fn_80128668();
    }
    return element;
}

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma cplusplus on
/* Reads effect length/delay/location/velocity/id/run_solo from a config object and initializes a 0x34-byte effect record (times converted to frames at 59.94 fps). */
extern "C" int initEffectRecordFromConfig(void *effectRecord, void *config) {
    extern char lbl_80338798[];  /* "run_solo" */
    extern char lbl_803387B8[];  /* "effect_id" */
    extern char sLengthKey;    /* "length" */
    extern char sDelayKey;    /* "delay" */
    extern char lbl_8055ACD0;    /* "loc" */
    extern char lbl_8055ACD4;    /* "v" */
    extern float sFramesPerSecond;   /* 59.94 frames per second */
    struct Vec3 {
        float x;
        float y;
        float z;
    };
    struct Dummy {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual int id(char *);
        virtual void v6();
        virtual void v7();
        virtual float value(char *, float);
        virtual void v9();
        virtual unsigned char flag(char *, int);
        virtual Vec3 vector(char *);
    };
    Dummy *configObj = (Dummy *)config;
    float lengthSeconds;
    float delaySeconds;
    float framesPerSecond;
    lengthSeconds = configObj->value(&sLengthKey, 0.0f);
    delaySeconds = configObj->value(&sDelayKey, 0.0f);
    framesPerSecond = sFramesPerSecond;
    *(int *)((char *)effectRecord + 8) = (int)(framesPerSecond * lengthSeconds);
    *(int *)((char *)effectRecord + 0xC) = (int)(framesPerSecond * delaySeconds);
    {
        const Vec3 &location = configObj->vector(&lbl_8055ACD0);
        *(float *)((char *)effectRecord + 0x14) = location.x;
        *(float *)((char *)effectRecord + 0x18) = location.y;
        *(float *)((char *)effectRecord + 0x1C) = location.z;
    }
    {
        const Vec3 &velocity = configObj->vector(&lbl_8055ACD4);
        *(float *)((char *)effectRecord + 0x20) = velocity.x;
        *(float *)((char *)effectRecord + 0x24) = velocity.y;
        *(float *)((char *)effectRecord + 0x28) = velocity.z;
    }
    *(int *)((char *)effectRecord + 0x2C) = configObj->id(lbl_803387B8);
    *(unsigned char *)((char *)effectRecord + 0x30) = configObj->flag(lbl_80338798, 0);
    *(int *)((char *)effectRecord + 4) = 1;
    return 1;
}
#pragma pop

/* Name accessor: returns this effect system's identifier string, "TrackEffect_ASE". */
void *getTrackEffectAseName(void) {
#define STR_TRACK_EFFECT_ASE lbl_803387C8
    return STR_TRACK_EFFECT_ASE;
#undef STR_TRACK_EFFECT_ASE
}

/* Return the current state field (+0x4) of the effect object. */
/* Return the state (enum TimedEffectState) of a TrackEffect_ASE element at +0x4. */ int getTrackEffectAseState(int element) {
    return ((AseElementHeader *)element)->state;
}

/* Start a ready TrackEffect_ASE element: stamp the start time from the frame clock and mark it running; answers whether the cue started. */ int startTrackEffectASE(int element) {
    /* If a timed effect is ready, record the current global tick as its start and mark it running. */
    if (((int *)element)[1] == TIMED_EFFECT_READY) {
        ((int *)element)[4] = gFrameCount;
        ((int *)element)[1] = TIMED_EFFECT_RUNNING;
        return 1;
    }
    return 0;
}

#pragma push
#pragma scheduling invalid_target
/* Per-frame step of the TrackEffect_ASE element: while the cue is RUNNING and its
   delay has elapsed, post a type-10 event record carrying the effect's position,
   velocity and effect id (sender index left invalid); move to FINISHED once the
   duration has run out. */
void updateTrackEffectASE(void *effect) {
    extern int gFrameCount;
    extern void invalidateIndex(void *);
    extern void appendEventRecord(int, void *, int);
    /* Payload of the type-10 event record: six data floats (position + velocity),
       then the sender's slot index and the event's value. */
    struct EventRecord {
        float data[6];
        s16 index;   /* +0x18: reset to -1 (invalid) before sending */
        s16 pad;
        s32 value;   /* +0x1C: the effect's id */
    };
    struct EventRecord record;
    int state = *(int *)((char *)effect + 4);
    int startTick = *(int *)((char *)effect + 0x10);
    int delayTicks = *(int *)((char *)effect + 0x0C);
    int elapsedTicks = gFrameCount - (startTick + delayTicks);

    if (state == TIMED_EFFECT_RUNNING && elapsedTicks > 0) {
        record.data[0] = *(float *)((char *)effect + 0x14);
        record.data[1] = *(float *)((char *)effect + 0x18);
        record.data[2] = *(float *)((char *)effect + 0x1C);
        record.data[3] = *(float *)((char *)effect + 0x20);
        record.data[4] = *(float *)((char *)effect + 0x24);
        record.data[5] = *(float *)((char *)effect + 0x28);
        invalidateIndex((char *)&record + 0x18);
        record.value = *(int *)((char *)effect + 0x2C);
        appendEventRecord(10, record.data, 0x20);
        if (elapsedTicks >= *(int *)((char *)effect + 8)) {
            *(int *)((char *)effect + 4) = TIMED_EFFECT_FINISHED;
        }
    }
}
#pragma pop

/* Normalizes the object's +0x4 state/active flag: any non-zero value becomes 1. */
/* Re-arm an action-sequence element: if its state field (+4) is nonzero, force it back to 1. */ void rearmActionSequenceElement(int element) {
    if (((int *)element)[1] != 0) {
        ((int *)element)[1] = 1;
    }
}

#pragma scheduling invalid_target
/* SoundEffect ASE ctor: install its vtable at +0 and clear state. */ void initSoundEffectASE(AseElementHeader *soundEffect) {
    soundEffect->typeInfo = soundEffectASEVtable;
    soundEffect->state = 0;
}
#pragma scheduling reset
/* ActionSequence teardown: clear the active flag at +0x4 and delete the object when deleteFlag is set; returns the sequence. */ int unloadActionSequence(int sequence, int deleteFlag) {
    /* Clear the object's field at +0x4; optionally free the object. */
    if (sequence != 0) {
        ((int *)sequence)[1] = 0;
        if (deleteFlag > 0) fn_80128668();
    }
    return sequence;
}

#pragma push
#pragma processor 750
#pragma scheduling 603
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" int fn_801D6948(void *out, void *object) {
    extern char sAseStringPool;
    extern char sLengthKey;
    extern char sDelayKey;
    extern char lbl_8055ACD0;
    extern char lbl_8055ACD4;
    extern char lbl_8055ACD8;
    extern char lbl_8055ACE0;
    extern float sFramesPerSecond;
    extern float sDefaultSoundVolume;
    extern void *createSound3D(int, int, void *, void *);
    extern int createSoundObject(char *, int);
    extern void Abend_Log(char *);
    struct Vec3 {
        float x;
        float y;
        float z;
        Vec3() {}
        Vec3(float a, float b, float c) : x(a), y(b), z(c) {}
    };
    struct Dummy {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual int find(char *, int);
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual float value(char *, float);
        virtual void v9();
        virtual int flag(char *, int);
        virtual Vec3 vector(char *);
        virtual Vec3 vector2(const char *, const Vec3);
    };
    char *base = &sAseStringPool;
    int id;
    Dummy *obj = (Dummy *)object;
    float first;
    float second;
    float scale;

    first = obj->value(&sLengthKey, f32Zero);
    second = obj->value(&sDelayKey, f32Zero);
    scale = sFramesPerSecond;
    *(int *)((char *)out + 8) = (int)(scale * first);
    *(int *)((char *)out + 0xC) = (int)(scale * second);
    {
        const Vec3 &v = obj->vector(&lbl_8055ACD0);
        ((float *)out)[6] = v.x;
        ((float *)out)[7] = v.y;
        ((float *)out)[8] = v.z;
    }
    *(unsigned char *)((char *)out + 0x14) = obj->flag(base + 0x338, 0);
    *(unsigned char *)((char *)out + 0x15) = obj->flag(&lbl_8055ACD8, 1);
    *(unsigned char *)((char *)out + 0x16) = obj->flag(base + 0x378, 1);
    id = obj->find(base + 0x388, 0);
    if (id == 0) {
        ((void (*)(const char *, ...))Abend_Log)(base + 0x394);
        return 0;
    }
    {
        const Vec3 &v = obj->vector2(&lbl_8055ACD4, Vec3(f32Zero, f32Zero, f32Zero));
        ((float *)out)[9] = v.x;
        ((float *)out)[10] = v.y;
        ((float *)out)[11] = v.z;
    }
    if (obj->flag(&lbl_8055ACE0, 0) != 0) {
        void *p = createSound3D(id, 5, &((float *)out)[9], &((float *)out)[6]);
        ((void **)out)[12] = p;
        if (p != 0) {
            *(float *)((char *)p + 0x6C) = obj->value(base + 0x3C8, sDefaultSoundVolume);
        }
    } else {
        ((volatile int *)out)[12] = createSoundObject((char *)id, 1);
    }
    if (((volatile int *)out)[12] == 0) {
        ((void (*)(const char *, ...))Abend_Log)(base + 0x3D8, id);
        return 0;
    }
    *(int *)((char *)out + 4) = 1;
    return 1;
}
#pragma push
#pragma cplusplus on
#pragma scheduling invalid_target
/* Destroy the thread object stored at +0x30, if any, and clear the slot. */
/* Destroy the virtual thread object at owner+0x30 (delete flag 1), if any, and clear the slot. */ extern "C" void destroyThreadObject(void *owner) {
    class ThreadObject {
    public:
        virtual void destroy(int);
    };
    ThreadObject *thread = *(ThreadObject **)((u8 *)owner + 0x30);
    if (thread) {
        if (thread)
            thread->destroy(1);
    }
    *(ThreadObject **)((u8 *)owner + 0x30) = 0;
}
#pragma pop
#pragma cplusplus reset

#pragma cplusplus reset
#pragma scheduling reset
#pragma pop

/* Returns the "SoundEffect_ASE" string used as the action-sequence element class name. */ int getSoundEffectASEClassName(void) {
    extern char kSoundEffectASEName[];
    /* Return the address of the "SoundEffect_ASE" name string, used to register and identify that action-sequence element class. */
    return (int)kSoundEffectASEName;
}

/* state() of a SoundEffect_ASE action-sequence element (vtable slot +0x18): report the
 * element's state field (+0x04), which its start/update methods step through. */
/* state() of a SoundEffect_ASE action-sequence element (vtable slot +0x18): returns the element's state field. */ int soundEffectAseState(int element) {
    return ((AseElementHeader *)element)->state;
}

/* SoundEffect_ASE element start() (vtable slot +0x1C): if the element is ready
 * (state 1), stamp the current global tick as its start time, mark it running
 * (state 2) and report success; otherwise do nothing. */
int startSoundEffectAse(int element) {
    if (((AseElementHeader *)element)->state == TIMED_EFFECT_READY) {
        ((int *)element)[4] = gFrameCount;
        ((AseElementHeader *)element)->state = TIMED_EFFECT_RUNNING;
        return 1;
    }
    return 0;
}

#pragma push
#pragma scheduling 603
/* update() of a SoundEffect_ASE element (vtable +0x2C): while running (state 2) and
   past its delay, drive the Sound at +0x30 -- set its volume to 1.0 when the
   +0x16 flag asks, mark it playing (0x49/0x4B) and finish the element (state 3,
   0x4A=1/0x4C=0) once remaining time passes its +8 length; the +0x15 flag clear
   path finishes the element immediately after one playing frame. */
void updateSoundEffectASE(void *soundEffect) {
    SoundEffectAseElement *ase = (SoundEffectAseElement *)soundEffect;
    s32 framesRemaining;
    void *sound;
    f32 targetVolume;
    framesRemaining = gFrameCount - (ase->delay + ase->startTime);
    if (ase->header.state != TIMED_EFFECT_RUNNING) return;
    if (framesRemaining <= 0) return;
    if (ase->forceVolume != 0) {
        sound = ase->sound;
        targetVolume = f32One;
        if (targetVolume != *(f32 *)((u8 *)sound + 8)) {  /* Sound volume */
            *(u8 *)((u8 *)sound + 0x4D) = 1;              /* volume-snap request */
            *(f32 *)((u8 *)sound + 8) = targetVolume;
        }
    }
    if (ase->waitForLength != 0) {
        sound = ase->sound;
        *(u8 *)((u8 *)sound + 0x4A) = 0;   /* clear finished */
        *(u8 *)((u8 *)sound + 0x4B) = 1;
        *(u8 *)((u8 *)sound + 0x49) = 1;   /* mark playing */
        if (framesRemaining >= ase->length) {
            sound = ase->sound;
            ase->header.state = TIMED_EFFECT_FINISHED;
            *(u8 *)((u8 *)sound + 0x4A) = 1;  /* finished */
            *(u8 *)((u8 *)sound + 0x4C) = 0;
        }
    } else {
        sound = ase->sound;
        *(u8 *)((u8 *)sound + 0x49) = 1;   /* mark playing */
        *(u8 *)((u8 *)sound + 0x4B) = 0;
        *(u8 *)((u8 *)sound + 0x4A) = 0;
        ase->header.state = TIMED_EFFECT_FINISHED;
    }
}
#pragma pop

#pragma scheduling invalid_target
/* SoundEffect_ASE reset: stop its Sound (held at +0x30) if that Sound is still active (byte 0x19), then put the element back in the ready state (1). */ void resetSoundEffectASE(void* soundEffect) {
    /* If the effect held at +0x30 is active (byte 0x19 set), mark it finished (0x4A=1, 0x4C=0); then reset the cue's state at +4 to ready (1) if it was set. */
    unsigned char* sound = *(unsigned char**)((char*)soundEffect + 0x30);
    if (sound != 0 && sound[0x19] != 0) {
        sound[0x4A] = 1;
        sound[0x4C] = 0;
    }
    if (*(int*)((char*)soundEffect + 4) == 0) {
        return;
    }
    *(int*)((char*)soundEffect + 4) = 1;
}
#pragma scheduling on
/* Text ASE ctor: install its vtable at +0 and clear state. */ void initTextASE(AseElementHeader *textASE) {
    extern char textASEVtable[];
    textASE->typeInfo = textASEVtable;
    textASE->state = 0;
}
#pragma scheduling reset
/* Scalar deleting destructor for a text action-sequence element (the type built by
 * initTextASE): clear its state at +4 and, when shouldFree > 0, free the element
 * (see fn_80128668). */
AseElementHeader *destroyTextASE(AseElementHeader *element, int shouldFree) {
    if (element != 0) {
        element->state = 0;
        if (shouldFree > 0) fn_80128668();
    }
    return element;
}

#pragma cplusplus on
#pragma push
#pragma scheduling invalid_target
extern "C" int readTextASEParams(void *textElem, void *valueNode) {
    /* Text_ASE parameter reader (vtable+0xC of the cue's class): pull this
       subtitle cue's parameters out of the value-file node -- its "length" in
       seconds (default 5.0) into +8, its "title" into the 64-byte field at
       +0xC and its body "text" into the 64-byte field at +0x4C (both default
       to the empty string and are truncated to 63 characters plus a NUL) --
       then mark the cue ready to be triggered (state = 1). */
    struct ValueNode {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual char *getString(char *, char *);   /* 0x10 */
        virtual void v5(); virtual void v6(); virtual void v7();
        virtual float getFloat(char *, float);     /* 0x20 */
    };
    extern char sLengthKey; /* "length" */
    extern char lbl_8055ACE8; /* "title" */
    extern char lbl_8055ACF0; /* "" - the default string */
    extern char lbl_8055ACF4; /* "text" */
    ValueNode *node = (ValueNode *)valueNode;
    TextAseElement *cue = (TextAseElement *)textElem;
    char *src;
    int titleRemaining;
    char *titleDst;
    int textRemaining;
    char *textDst;

    cue->length = node->getFloat(&sLengthKey, 5.0f);
    src = node->getString(&lbl_8055ACE8, &lbl_8055ACF0);
    titleDst = cue->title;
    titleRemaining = 0x40;
    goto copy_title;
count_title:
    if (--titleRemaining > 0) goto copy_title;
    titleDst[-1] = 0;
    goto done_title;
copy_title:
    if ((signed char)(*titleDst++ = *src++) != 0) goto count_title;
done_title:
    src = node->getString(&lbl_8055ACF4, &lbl_8055ACF0);
    textDst = cue->text;
    textRemaining = 0x40;
    goto copy_text;
count_text:
    if (--textRemaining > 0) goto copy_text;
    textDst[-1] = 0;
    goto done_text;
copy_text:
    if ((signed char)(*textDst++ = *src++) != 0) goto count_text;
done_text:
    cue->state = 1;
    return 1;
}
#pragma pop
#pragma scheduling reset
#pragma cplusplus reset

extern char kSoundEffectASEName[];
extern char textASEVtable[];
extern char kTextASEName[];
/* Return the address of the kTextASEName "Text_ASE" string, the class name used
   to register and identify the Text_ASE action-sequence element. */
int getTextASEClassName(void) {
    return (int)kTextASEName;
}

/* Text_ASE_GetState: return the state word (+4) of a Text_ASE action-sequence
 * element -- the value its trigger triggerTextASE checks before showing the text. */
/* Return the state (enum TimedEffectState) of a timed effect cue at +0x4. */ int getTextAseState(int effect) {
    return ((int *)effect)[1];
}

#pragma scheduling invalid_target
/* triggerTextASE: when the cue is ready (state == 1), copy its length, start time,
   title and body text into the global on-screen display buffer (start time +0,
   duration +4, text +8, title +0x48) and mark the cue finished (state 3);
   returns 1 if it triggered, 0 otherwise. */
int triggerTextASE(void *textElem) {
    extern char gTextDisplayBuffer[];
    extern float sCurrentGameTime;
    struct TextAseElement *cue = (struct TextAseElement *)textElem;
    register unsigned char c1;
    register unsigned char *src1;
    register unsigned char *dst1;
    register int count1;
    register unsigned char c2;
    register unsigned char *src2;
    register int count2;
    register unsigned char *dst2;
    register char *displayBuf;
    float duration;
    float startTime;
    if (cue->state != 1) {
        goto fail;
    }
    displayBuf = gTextDisplayBuffer;
    duration = cue->length;
    startTime = sCurrentGameTime;
    *(float *)(displayBuf + 4) = duration;
    *(float *)displayBuf = startTime;
    src1 = (unsigned char *)cue->title;
    dst1 = (unsigned char *)displayBuf + 0x48;
    count1 = 0x40;
    goto copy_first;
first_count:
    if (--count1 > 0) {
        goto copy_first;
    }
    dst1[-1] = 0;
    goto first_done;
copy_first:
    c1 = *src1++;
    *dst1++ = c1;
    if ((signed char)c1 != 0) {
        goto first_count;
    }
first_done:
    src2 = (unsigned char *)cue->text;
    dst2 = (unsigned char *)gTextDisplayBuffer + 8;
    count2 = 0x40;
    goto copy_second;
second_count:
    if (--count2 > 0) {
        goto copy_second;
    }
    dst2[-1] = 0;
    goto second_done;
copy_second:
    c2 = *src2++;
    *dst2++ = c2;
    if ((signed char)c2 != 0) {
        goto second_count;
    }
second_done:
    cue->state = 3;
    return 1;
fail:
    return 0;
}
#pragma scheduling reset

/* Re-arm an action-sequence element: if its state field (+4) is active (nonzero), force it back to 1 (ready). */
/* Reset a Text ASE element: if its state field (+4) is nonzero, force it back to 1 (ready). */ void resetTextASE(int textASE) {
    if (((int *)textASE)[1] != 0) {
        ((int *)textASE)[1] = 1;
    }
}

/* If this element has not yet triggered, looks up the named object (+8) via
 * activateModelEntry and, on success, sets flags 0x49=1, 0x4B=0, 0x4A=0 on the
 * target object stored at +0x38, then marks the element as triggered (+0x34). */
/* One-shot trigger for a ring-master ASE element: activate its named model entry and flag the linked target object, then latch as triggered. */ void triggerRingMasterASE(int element) {
    if (*(unsigned char *)(element + 0x34) == 0) {
        if (activateModelEntry((char *)element + 8) != 0) {
            int targetObject = ((int *)element)[0x38 / 4];
            *(char *)(targetObject + 0x49) = 1;
            *(char *)(targetObject + 0x4B) = 0;
            *(char *)(targetObject + 0x4A) = 0;
        }
        *(char *)(element + 0x34) = 1;
    }
}

#pragma scheduling invalid_target
/* Constructor for a RingMaster_ASE action-sequence element: install its
 * vtable (ringMasterASEVtable) at +0 and clear its state word at +4. */
/* Constructor for a RingMaster_ASE action-sequence element: install its vtable at +0 and clear its state word at +4. */ void initRingMasterASE(AseElementHeader *element) {
    extern char ringMasterASEVtable[];
    element->typeInfo = ringMasterASEVtable;
    element->state = 0;
}
#pragma scheduling reset
/* RingMaster_ASE vtable delete slot: clear the element's state field at +0x4 and, if freeFlag > 0, free it via MemFreeRing; return the element. */ int deleteRingMasterASE(int element, int freeFlag) {
    /* Clear the object's field at +0x4; optionally free the object. */
    if (element != 0) {
        ((int *)element)[1] = 0;
        if (freeFlag > 0) fn_80128668();
    }
    return element;
}

#pragma cplusplus on
extern "C" int readRingMasterASEParams(void *element, void *config) {
#pragma push
#pragma scheduling generic
    /* vtable +0xC method of a RingMaster_ASE element (built by initRingMasterASE): copy the
     * "name" string from the ASE config into the element's name field (at most 0x1E bytes,
     * NUL-terminated), read the "delay" and "length" floats (defaults 0.0 and -1.0), mark the
     * element ready (state 1) and create its "ringon.sfx" Sound. Returns 1, or 0 after an
     * error log when the config has no "name" key. */
    struct AseConfig {
        virtual void v0();
        virtual int has(char *);
        virtual void v1();
        virtual char *name(char *);
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual float value(char *, float);
    };
    extern char sRingMasterNameMissingMsg[];
    extern char sRingOnSfxName[];
    extern char sAseNameKey;    /* "name" */
    extern char sLengthKey;     /* "length" */
    extern char sDelayKey;      /* "delay" */
    extern int createSoundObject(char *, int);
    extern void Abend_Log(const char *, ...);
    struct RingMasterAse {
        void *vtbl;
        int state;
        char name[0x20];
        float delay;
        float startTime;   /* +0x2C: stamped with sCurrentGameTime by startRingMasterASE */
        float length;
        unsigned char triggered;
        char pad[3];
        int sound;
    };
    AseConfig *cfg;
    RingMasterAse *self;
    char *src;
    int remaining;
    char *dst;

    cfg = (AseConfig *)config;
    if (cfg->has(&sAseNameKey) == 0) {
        Abend_Log(sRingMasterNameMissingMsg);
        return 0;
    }
    src = cfg->name(&sAseNameKey);
    dst = (char *)element + 8;
    remaining = 0x1E;
    goto copy_body;
copy_limit:
    if (--remaining > 0)
        goto copy_body;
    dst[-1] = 0;
    goto copy_done;
copy_body:
    if ((signed char)(*dst++ = *src++) != 0)
        goto copy_limit;
copy_done:
    self = (RingMasterAse *)element;
    self->delay = cfg->value(&sDelayKey, 0.0f);
    self->length = cfg->value(&sLengthKey, -1.0f);
    self->state = 1;
    self->startTime = 0.0f;
    self->triggered = 0;
    self->sound = createSoundObject(sRingOnSfxName, 1);
    return 1;
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
#pragma cplusplus on
/* RingMaster_ASE (vtable ringMasterASEVtable, class name returned by getRingMasterAseName):
 * frees the "ringon.sfx" Sound that readRingMasterASEParams created with createSoundObject and
 * kept at +0x38, then clears the field.  destroy(1) is the deleting destructor
 * call -- vtable +0x8 with the delete flag, as in createSoundObject's cleanup.
 * The original tests the pointer twice (both branches are in the code), so the
 * null check is written twice. */
/* Free the element's "ringon.sfx" Sound (+0x38) with the deleting destructor and clear the field. */ extern "C" void releaseRingSound(void *element) {
    struct Sound {
        virtual void destroy(int); /* the deleting destructor, vtable +0x8 */
    };
    Sound *sound = *(Sound **)((char *)element + 0x38);
    if (sound != 0 && sound != 0) {
        sound->destroy(1);
    }
    *(Sound **)((char *)element + 0x38) = 0;
}
#pragma pop
#pragma cplusplus reset

#pragma cplusplus reset

/* Return the "RingMaster_ASE" resource name string. */
/* Returns the "RingMaster_ASE" resource name string. */ void *getRingMasterAseName(void) {
#define STR_RING_MASTER_ASE lbl_803388D4
    return STR_RING_MASTER_ASE;
#undef STR_RING_MASTER_ASE
}

/* State getter of a RingMaster_ASE action-sequence element (vtable +0x18):
 * returns its +0x04 state word (1 ready, 2 running), as set by startRingMasterASE. */
/* State getter of a RingMaster_ASE action-sequence element (vtable +0x18): returns its +0x04 state word (1 ready, 2 running). */ int getRingMasterASEState(int element) {
    return ((int *)element)[1];
}

int startRingMasterASE(int element) {
    /* Start method of a RingMaster_ASE action-sequence element: if it is ready,
     * stamp its +0x2C start-time field with the current global tick
     * sCurrentGameTime, switch it to running and report success; else fail. */
    if (((int *)element)[1] == TIMED_EFFECT_READY) {
        ((int *)element)[1] = TIMED_EFFECT_RUNNING;
        *(float *)((char *)element + 0x2C) = sCurrentGameTime;
        return 1;
    }
    return 0;
}

#pragma dont_inline on
/* Advances this action-sequence element from running (state 2): finishes when its remaining time reaches zero or the accumulated time reaches the limit, or triggers the end action when the running time is below the limit. */
/* RingMaster_ASE update: while running (state 2), finish when the remaining time goes below zero or the accumulated time reaches the limit, else trigger the end action once the running time passes the limit. */ void updateRingMasterASE(void *element) {
    extern float f32Zero;
    extern float sCurrentGameTime;
    float runningTime;
    float remainingTime;
    float timeLimit;

    if (*(int *)((char *)element + 4) == 2) {
        remainingTime = *(float *)((char *)element + 0x30);
        if (remainingTime < f32Zero) {
            triggerRingMasterASE((int)element);
            *(int *)((char *)element + 4) = 3;
        } else {
            runningTime = *(float *)((char *)element + 0x2C);
            runningTime += *(float *)((char *)element + 0x28);
            timeLimit = sCurrentGameTime;
            if (remainingTime + runningTime < timeLimit) {
                deactivateModelEntry((char *)element + 8);
                *(int *)((char *)element + 4) = 3;
            } else if (runningTime < timeLimit) {
                triggerRingMasterASE((int)element);
            }
        }
    }
}
#pragma dont_inline reset

/* Reset this object's state: clear its timer data, mark it idle, clear the linked
   object's active flags if present, and clear the running flag. */
/* Reset a RingMaster_ASE element: deactivate its model entry, return it to idle (state 1), clear its linked target's flags when active, and unlatch the trigger. */ void resetRingMasterASE(void *element) {
    char *targetObject;
    deactivateModelEntry((char *)element + 8);
    targetObject = *(char **)((char *)element + 0x38);
    *(volatile int *)((char *)element + 4) = 1;
    if (targetObject != 0 && *(unsigned char *)(targetObject + 0x19) != 0) {
        *(unsigned char *)(targetObject + 0x4A) = 1;
        *(unsigned char *)(targetObject + 0x4C) = 0;
    }
    *(unsigned char *)((char *)element + 0x34) = 0;
}

extern void *operatorNew(int, void *);
extern void initObstacleASE(void *);
extern int stricmp(const char *, const char *);
extern char lbl_80338A40[];
extern char lbl_80338A78[];
extern char lbl_80338B40[];
extern char lbl_80338C08[];
extern char lbl_80338CB0[];
extern char lbl_80338CE8[];
extern char lbl_8055ACFC;
extern char lbl_8055AD08;
/* The factory below is driven entirely by strings.  The request's "type"
 * field is matched against a type name and the product is allocated under
 * its class name; both are entries of the action-sequence string pool at
 * sAseStringPool (.data), which cannot be given real symbols yet, so they are
 * reached as offsets and aliased here (and #undef'd after the function). */
#define type_obstacle        (strings + 0x484) /* "obstacle" */
#define alloc_Obstacle_ASE   (strings + 0x490) /* "Obstacle_ASE" */
#define type_world_morph     (strings + 0x4A0) /* "world_morph" */
#define alloc_WorldMorph_ASE (strings + 0x4AC) /* "WorldMorph_ASE" */
#define type_phys_path       (strings + 0x4BC) /* "phys_path" */
#define alloc_PhysPath_ASE   (strings + 0x4C8) /* "PhysPath_ASE" */
#define type_camera_shake    (strings + 0x4D8) /* "camera_shake" */
#define alloc_CameraShake_ASE (strings + 0x348) /* "CameraShake_ASE" */
#define type_track_effect    (strings + 0x4E8) /* "track_effect" */
#define alloc_TrackEffect_ASE (strings + 0x368) /* "TrackEffect_ASE" */
#define type_sound_effect    (strings + 0x4F8) /* "sound_effect" */
#define alloc_SoundEffect_ASE (strings + 0x408) /* "SoundEffect_ASE" */
#define alloc_Text_ASE       (strings + 0x418) /* "Text_ASE" */
#define type_surfchange      (strings + 0x508) /* "surfchange" */
#define alloc_SurfChange_ASE (strings + 0x514) /* "SurfChange_ASE" */
#define type_embedded_effect (strings + 0x528) /* "embedded_effect" */
#define alloc_EmbeddedEffect_ASE (strings + 0x538) /* "EmbeddedEffect_ASE" */
#define type_ring_set        (strings + 0x54C) /* "ring_set" */
#define alloc_RingMaster_ASE (strings + 0x474) /* "RingMaster_ASE" */
#define alloc_Trigger_ASE    (strings + 0x558) /* "Trigger_ASE" */
#define type_lightning       (strings + 0x564) /* "lightning" */
#define alloc_Lightning_ASE  (strings + 0x570) /* "Lightning_ASE" */
/* the three names the linker pooled in .sdata instead */
#define field_type           ((const char *)&lbl_8055ACFC) /* "type" */
#define type_text            ((const char *)&lbl_8055ACF4) /* "text" */
#define type_trigger         ((const char *)&lbl_8055AD08) /* "trigger" */
/* vtables of the elements whose constructor is open-coded here */
#define vtable_WorldMorph_ASE     lbl_80338CE8
#define vtable_PhysPath_ASE       lbl_80338CB0
#define vtable_SurfChange_ASE     lbl_80338B40 /* +0x38: vtable of the 2nd base */
#define vtable_EmbeddedEffect_ASE lbl_80338C08
#define vtable_Trigger_ASE        lbl_80338A40
#define vtable_Lightning_ASE      lbl_80338A78
#pragma dont_inline on
#pragma scheduling invalid_target
#pragma cplusplus on
/*
 * The *_ASE element factory.  Reads the request's "type" string and builds
 * the action-sequence element it names -- obstacle, world_morph, phys_path,
 * camera_shake, track_effect, sound_effect, text, surfchange,
 * embedded_effect, ring_set, trigger or lightning -- allocating it under its
 * class name and either calling its constructor or setting its vtable here.
 * The element is then handed the request with accept(); an element that
 * refuses the request is destroyed and nothing is returned.
 */
extern "C" void *createASEElement(void *requestObject) {
    extern char sAseStringPool;
    extern char lbl_8055ACF4;
    struct Request {
        virtual void v0();
        virtual int has(const char *);
        virtual void v2();
        virtual const char *getString(const char *); /* slot 3: a named string field */
    };
    struct WorldMorph_ASE { void *vtable; char pad[0x24]; int value; }; /* 0x2C bytes */
    struct PhysPath_ASE { void *vtable; char pad[0x3C]; int value; };   /* 0x44 bytes */
    struct Element {
        virtual void destroy(int);
        virtual int accept(void *);
    };
    char *strings = (char *)&sAseStringPool;
    Request *request = (Request *)requestObject;
    const char *typeName = request->getString(field_type);
    void *element = 0;
    register void *object;

    if (stricmp(typeName, type_obstacle) == 0) {
        object = operatorNew(0x17C, alloc_Obstacle_ASE);
        if (object != 0) {
            object = ((void *(*)(void *))initObstacleASE)(object); /* Obstacle_ASE ctor */
        }
        element = object;
        goto done;
    }
    if (stricmp(typeName, type_world_morph) == 0) {
        object = operatorNew(0x2C, alloc_WorldMorph_ASE);
        if (object != 0) {
            ((WorldMorph_ASE *)object)->vtable = vtable_WorldMorph_ASE;
            ((WorldMorph_ASE *)object)->value = 0;
        }
        element = object;
        goto done;
    }
    if (stricmp(typeName, type_phys_path) == 0) {
        object = operatorNew(0x44, alloc_PhysPath_ASE);
        if (object != 0) {
            ((PhysPath_ASE *)object)->vtable = vtable_PhysPath_ASE;
            ((PhysPath_ASE *)object)->value = 0;
        }
        element = object;
        goto done;
    }
    if (stricmp(typeName, type_camera_shake) == 0) {
        object = operatorNew(0x20, alloc_CameraShake_ASE);
        if (object != 0) {
            object = ((void *(*)(void *))initCameraShakeASE)(object); /* CameraShake_ASE ctor */
        }
        element = object;
        goto done;
    }
    if (stricmp(typeName, type_track_effect) == 0) {
        object = operatorNew(0x34, alloc_TrackEffect_ASE);
        if (object != 0) {
            object = ((void *(*)(void *))initTrackEffectASE)(object); /* TrackEffect_ASE ctor */
        }
        element = object;
        goto done;
    }
    if (stricmp(typeName, type_sound_effect) == 0) {
        object = operatorNew(0x34, alloc_SoundEffect_ASE);
        if (object != 0) {
            object = ((void *(*)(void *))initSoundEffectASE)(object); /* SoundEffect_ASE ctor */
        }
        element = object;
        goto done;
    }
    if (stricmp(typeName, type_text) == 0) {
        object = operatorNew(0x8C, alloc_Text_ASE);
        if (object != 0) {
            object = ((void *(*)(void *))initTextASE)(object); /* Text_ASE ctor */
        }
        element = object;
        goto done;
    }
    if (stricmp(typeName, type_surfchange) == 0) {
        object = operatorNew(0x1B0, alloc_SurfChange_ASE);
        if (object != 0) {
            *(void **)object = vtable_SurfChange_ASE;
            *(void **)((char *)object + 4) = (char *)vtable_SurfChange_ASE + 0x38; /* 2nd base */
            *(void **)((char *)object + 0x24) = (char *)object + 0x30; /* empty list: end = head */
            *(int *)((char *)object + 0x2C) = 0x20;  /* capacity */
            *(int *)((char *)object + 0x28) = 0;     /* count */
        }
        element = object;
        goto done;
    }
    if (stricmp(typeName, type_embedded_effect) == 0) {
        object = operatorNew(0x18, alloc_EmbeddedEffect_ASE);
        if (object != 0) {
            *(void **)object = vtable_EmbeddedEffect_ASE;
            *(int *)((char *)object + 4) = 0;
        }
        element = object;
        goto done;
    }
    if (stricmp(typeName, type_ring_set) == 0) {
        object = operatorNew(0x3C, alloc_RingMaster_ASE);
        if (object != 0) {
            object = ((void *(*)(void *))initRingMasterASE)(object); /* RingMaster_ASE ctor */
        }
        element = object;
        goto done;
    }
    if (stricmp(typeName, type_trigger) == 0) {
        object = operatorNew(0x24, alloc_Trigger_ASE);
        if (object != 0) {
            *(void **)object = vtable_Trigger_ASE;
            *(int *)((char *)object + 4) = 0;
        }
        element = object;
        goto done;
    }
    if (stricmp(typeName, type_lightning) == 0) {
        object = operatorNew(0x1C, alloc_Lightning_ASE);
        if (object != 0) {
            *(int *)((char *)object + 4) = 0;
            *(void **)object = vtable_Lightning_ASE;
        }
        element = object;
    }
done:
    if (!element) goto fail;
    if (((Element *)element)->accept(requestObject) != 0) return element;
    if (element != 0) ((Element *)element)->destroy(1);
fail:
    return 0;
}
#pragma cplusplus reset
#pragma scheduling reset
#pragma dont_inline reset
#undef type_obstacle
#undef alloc_Obstacle_ASE
#undef type_world_morph
#undef alloc_WorldMorph_ASE
#undef type_phys_path
#undef alloc_PhysPath_ASE
#undef type_camera_shake
#undef alloc_CameraShake_ASE
#undef type_track_effect
#undef alloc_TrackEffect_ASE
#undef type_sound_effect
#undef alloc_SoundEffect_ASE
#undef alloc_Text_ASE
#undef type_surfchange
#undef alloc_SurfChange_ASE
#undef type_embedded_effect
#undef alloc_EmbeddedEffect_ASE
#undef type_ring_set
#undef alloc_RingMaster_ASE
#undef alloc_Trigger_ASE
#undef type_lightning
#undef alloc_Lightning_ASE
#undef field_type
#undef type_text
#undef type_trigger
#undef vtable_WorldMorph_ASE
#undef vtable_PhysPath_ASE
#undef vtable_SurfChange_ASE
#undef vtable_EmbeddedEffect_ASE
#undef vtable_Trigger_ASE
#undef vtable_Lightning_ASE

/* Lightning_ASE's deleting destructor -- the slot +0x8 of the second interface
 * of its vtable (lbl_80338A78 + 0x48).  The class holds nothing that needs
 * cleaning up, so this only hands the object to the delete entry point when it
 * is being deleted rather than destroyed in place, and returns it. */
/* LightningASE deleting destructor: hands the object to MemFree when deleting (shouldDelete > 0), then returns it. */ int destroyLightningASE(int self, int shouldDelete) {
    if (self != 0 && shouldDelete > 0) {
        fn_80128668(); /* MemFree; `object` is still in the argument register */
    }
    return self;
}

/* CodeWarrior deleting-destructor helper: free the object with MemFree when deleteFlag > 0, then return it. */ int deleteObjectWhenDeleting(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Destructor-like helper: clear embedded state at offsets +0x24, +0x28, +0x2C, then optionally free the object. */
/* Element destructor helper: zeroes the embedded ints at +0x24/+0x28/+0x2C, then frees the object via the delete entry point when shouldDelete > 0; returns the object. */ void *clearFieldsAndFreeObject(void *object, int shouldDelete) {
    if (object != 0) {
        if (((int)object + 0x24) != 0) {
            if (((int)object + 0x24) != 0) {
                *(int *)((char *)object + 0x24) = 0;
                *(int *)((char *)object + 0x28) = 0;
                *(int *)((char *)object + 0x2C) = 0;
            }
        }
        if (shouldDelete > 0)
            ((void (*)(void *))fn_80128668)(object);
    }
    return object;
}

/* Name accessor: returns the "Obstacle_ASE" identifier string for this effect system. */
/* Returns the "Obstacle_ASE" effect class-name string. */ char *getObstacleASEClassName(void) {
    return kObstacleASEName;
}

/* Getter for the word at +0x8 of an Obstacle_ASE effect object: the flag/count
 * that destroyObstacleASE tests (and clears) before freeing the child at +0x4 and that
 * clampObstacleAseFlagToReady clamps to 0/1. */
/* Return the +0x8 flag word of an Obstacle_ASE effect object (clamped to 0/1 by clampObstacleAseFlagToReady). */ int getObstacleAseFlag(int obstacle) {
    return ((int *)obstacle)[2];
}

/* Clamps the Obstacle_ASE object's +0x8 flag to 1 when nonzero (leaves 0 alone), then returns the object. */
int clampObstacleAseFlagToReady(int obstacle) {
    if (((int *)obstacle)[2] == 0) {
        return obstacle;
    }
    ((int *)obstacle)[2] = 1;
    return obstacle;
}

#pragma cplusplus on
/* Virtual-dispatch thunk in vtable_Obstacle_ASE slot +0x30: jumps to the slot-13 method at vtable +0x34 (clampObstacleAseFlagToReady next door). */ extern "C" void dispatchVirtual0x34OnObstacleASE(void *obstacle) {
    struct Dummy {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
        virtual void f9();
        virtual void f10();
        virtual void f11();
    };
    /* Virtual-dispatch thunk: invoke the 12th virtual method (vtable +0x34). */
    ((Dummy *)obstacle)->f11();
}
#pragma cplusplus reset
/* Empty action-group operation: returns immediately without doing anything. */ void emptyActionGroupOp(void) {
    /* Empty action-group operation: returns immediately without doing anything. */
}

#pragma push
#pragma scheduling invalid_target
#pragma peephole off
static inline int findEventItemIndex(void *event, unsigned int item) {
    int itemCount;
    unsigned int itemOffset;
    int index;
    void **items;

    itemCount = *(int volatile *)((char *)event + 0x74);
    index = 0;
    itemOffset = 0;
    for (; index < itemCount; index += 1) {
        items = *(void **)((char *)event + 0x70);
        if (*(void **)((char *)items + itemOffset) == (void *)item)
            return index;
        itemOffset += 4;
    }
    return -1;
}

/* Remove item from the event's dynamic pointer array (+0x70, count at +0x74): find its slot, move the last entry into it, then shrink the count. */ void removeEventItem(void *event, unsigned int item) {
    int itemCount;
    int lastIndex;
    unsigned int *items;
    /* Remove `item` from the list's pointer array (+0x70, length at +0x74):
     * find its slot, move the last element into it, then shrink the count. */
    int index = findEventItemIndex(event, item);

    if (index == -1)
        return;
    if (index < 0)
        return;
    itemCount = *(int volatile *)((char *)event + 0x74);
    if (index >= itemCount)
        return;
    lastIndex = itemCount - 1;
    if (index != lastIndex) {
        items = *(unsigned int **)((char *)event + 0x70);
        items[index] = items[lastIndex];
    }
    itemCount = *(int volatile *)((char *)event + 0x74);
    *(int *)((char *)event + 0x74) = itemCount - 1;
}

#pragma peephole on
#pragma cplusplus on
extern "C" char lbl_803385D0[];
#pragma cplusplus on
/* Adds a collectable node to an event's item list when its obstacle's "group_id" attribute matches the event's group. */ extern "C" void addCollectableToEvent(void *event, void *collectable) {
#define kGroupIdKey lbl_803385D0
    struct Collectable {
        virtual void *getObstacle();
    };
    struct Obstacle {
        virtual void d0();
        virtual void d1();
        virtual void d2();
        virtual void d3();
        virtual void d4();
        virtual void d5();
        virtual int getIntAttr(char *, int);
    };

    /* Add a collectable node to the event's obstacle list when the obstacle it
     * resolves to belongs to the group id this event is configured for. */
    Collectable *item = (Collectable *)collectable;
    void *obstacle = item->getObstacle();
    int matchesGroup;
    int obstacleGroup;
    int targetGroup;
    if (*(int *)((char *)event + 0xc) >= 0 && obstacle != 0 && (obstacleGroup = ((Obstacle *)obstacle)->getIntAttr(kGroupIdKey, -1), targetGroup = *(int *)((char *)event + 0xc), obstacleGroup == targetGroup)) {
        matchesGroup = 1;
    } else {
        matchesGroup = 0;
    }
    if (matchesGroup) {
        int itemCount = *(int *)((char *)event + 0x74);
        void **items = *(void ***)((char *)event + 0x70);
        *(int *)((char *)event + 0x74) = itemCount + 1;
        items[itemCount] = item;
    }
#undef kGroupIdKey
}

#pragma pop

/* Deleting-destructor helper for an action-sequence element: reset its state word at +0x28, then free it through the C++ delete entry point (fn_80128668) when deleteFlag > 0; returns the element. */ int destroyObjectElement(int object, int deleteFlag) {
#define DestroyObject fn_80128668
    if (object != 0) {
        ((int *)object)[10] = 0;
        if (deleteFlag > 0) DestroyObject();
    }
    return object;
#undef DestroyObject
}

#pragma push
#pragma scheduling invalid_target
/* Return 1 if arg0 matches any id in arg1[0..arg2): if arg0[1] is set use morphGroupHasRegion(container, id) lookup, else compare arg0[2] directly. */
/* Return 1 if the terrain-morph target (a morph group, or else its single region id) covers any of regionIds[0..count). */ int morphTargetCoversAnyRegion(void *morphTarget, int *regionIds, int count) {
    int *regionIdPtr;
    int i;

    regionIdPtr = regionIds;
    for (i = 0; i < count; regionIdPtr++, i++) {
        if (((int *)morphTarget)[1] != 0) {
            if (morphGroupHasRegion(((int *)morphTarget)[1], *regionIdPtr) != 0) {
                return 1;
            }
        } else if (((int *)morphTarget)[2] == *regionIdPtr) {
            return 1;
        }
    }
    return 0;
}

extern void *findMorphGroupByName(const char *);
extern char sLengthKey, sDelayKey, sStartTKey, sEndTKey;
extern float sMinusOne, sFramesPerSecond;
#pragma cplusplus on
/* Initialize a WorldMorph_ASE action-sequence element: resolve its target by the "mgroup_name"
 * morph-group name or the "morph_index" source-table index, read the "length"/"delay" keys
 * (seconds, scaled by the 59.94 fps constant) and the "start_t"/"end_t" blend values, mark it
 * active and finish it. Returns 1 on success, 0 (with an Abend_Log message) on bad config. */
extern "C" int initWorldMorphAse(void *element, void *config) {
    extern void Abend_Log(char *);
    struct AseConfig { virtual void v0(); virtual int has(char *); virtual void v2(); virtual const char *name(char *); virtual void v4(); virtual int number(char *); virtual void v6(); virtual void v7(); virtual float value(char *, float); };
    struct AseConfigAlt { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual float value(char *); };
    struct ElementBase { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void finish(); };
    struct WorldMorphAseInit : ElementBase {
        void *morphGroup;   /* resolved by mgroup_name, else 0 */
        int index;          /* morph_index into the source table, else -1 */
        int length;         /* blend length in ticks */
        int delay;          /* ticks before the blend starts */
        float startVal;     /* "start_t" blend value */
        float endVal;       /* "end_t" blend value */
        int pad[3];
        int active;
    };
    char *aseStrings = &sAseStringPool; /* ASE string pool: key names and log messages */
#define K_MGROUP_NAME (aseStrings + 0x994) /* "mgroup_name" */
#define K_MORPH_INDEX (aseStrings + 0x9E0) /* "morph_index" */
#define K_POSITION_1  (aseStrings + 0xAD8) /* "position_1" */
#define K_POSITION_2  (aseStrings + 0xAE4) /* "position_2" */
    const char *groupName;
    int morphIndex;
    float seconds;
    ((WorldMorphAseInit *)element)->morphGroup = 0;
    ((WorldMorphAseInit *)element)->index = -1;
    if (((AseConfig *)config)->has(K_MGROUP_NAME)) {
        groupName = ((AseConfig *)config)->name(K_MGROUP_NAME);
        ((WorldMorphAseInit *)element)->morphGroup = findMorphGroupByName(groupName);
        if (((WorldMorphAseInit *)element)->morphGroup == 0) {
            ((void (*)(const char *, ...))Abend_Log)(aseStrings + 0x9A0, groupName); /* unknown morph group */
            return 0;
        }
    } else {
        if (!((AseConfig *)config)->has(K_MORPH_INDEX)) {
            ((void (*)(const char *, ...))Abend_Log)(aseStrings + 0x9EC); /* missing target key */
            return 0;
        }
        morphIndex = ((AseConfig *)config)->number(K_MORPH_INDEX);
        ((WorldMorphAseInit *)element)->index = morphIndex;
        if (morphIndex < 0) {
            ((void (*)(const char *, ...))Abend_Log)(aseStrings + 0xA40, morphIndex); /* negative index */
            return 0;
        }
        if (morphIndex >= 0x4B) {
            ((void (*)(const char *, ...))Abend_Log)(aseStrings + 0xA90, morphIndex, 0x4B); /* index out of range */
            return 0;
        }
    }
    seconds = ((AseConfig *)config)->value(&sLengthKey, sMinusOne);
    if (seconds < 0.0f) return 0;
    ((WorldMorphAseInit *)element)->length = (int)(sFramesPerSecond * seconds);
    seconds = ((AseConfig *)config)->value(&sDelayKey, 0.0f);
    ((WorldMorphAseInit *)element)->delay = (int)(sFramesPerSecond * seconds);
    ((AseConfig *)config)->value(K_POSITION_1, 0.0f); /* read, unused */
    ((WorldMorphAseInit *)element)->startVal = ((AseConfigAlt *)config)->value(&sStartTKey);
    ((AseConfig *)config)->value(K_POSITION_2, 1.0f); /* read, unused */
    ((WorldMorphAseInit *)element)->endVal = ((AseConfigAlt *)config)->value(&sEndTKey);
    ((WorldMorphAseInit *)element)->active = 1;
    ((WorldMorphAseInit *)element)->finish();
    return 1;
}
#pragma cplusplus reset

#pragma pop

/* Return the "WorldMorph_ASE" resource name string. */
/* Returns the "WorldMorph_ASE" resource name string. */ void *getWorldMorphASEName(void) {
#define STR_WORLD_MORPH_ASE sWorldMorphASEName
    return STR_WORLD_MORPH_ASE;
#undef STR_WORLD_MORPH_ASE
}

/* A WorldMorph_ASE action-sequence element.  startWorldMorphAse starts the blend by
 * stamping startTime and copying fromValue/toValue; stepWorldMorphAse steps it;
 * restoreWorldMorphAse restores it.  Values blend from fromValue to toValue over
 * duration ticks after a delay, and go to a terrain morph group or an
 * indexed audio parameter. */
struct WorldMorphAse {
    void *vtable;       /* 0x00 */
    void *morphGroup;   /* 0x04 target terrain-morph group (else audio param) */
    int audioParam;     /* 0x08 index passed to SetAudioParam */
    int duration;       /* 0x0C blend length in ticks */
    int delay;          /* 0x10 ticks to wait before the blend starts */
    float baseValue;    /* 0x14 weight restored by restoreWorldMorphAse */
    float secondValue;  /* 0x18 second blend value (swapped with baseValue when direction is 1) */
    int startTime;      /* 0x1C frame tick the blend was started at */
    float fromValue;    /* 0x20 blend start value */
    float toValue;      /* 0x24 blend end value */
    int state;          /* 0x28 1 = idle/ready, 2 = running, 3 = finished */
};

/* Return the current state of a WorldMorph_ASE action-sequence element (the
 * state() slot at vtable+0x18); startWorldMorphAse starts it and stepWorldMorphAse steps it. */
/* Return the state slot (0x28) of a WorldMorph_ASE element: 1 = idle/ready, 2 = running, 3 = finished. */ int getWorldMorphAseState(struct WorldMorphAse *element) {
    return element->state;
}

extern int Abend_Panic(const char *, ...);
extern char lbl_80338F50[];
#pragma push
#pragma scheduling invalid_target
int startWorldMorphAse(void *object, int direction) {
    struct WorldMorphAse *element = (struct WorldMorphAse *)object;

    /* If the element is idle (state 1), record the start frame, copy the two
     * blend values into fromValue/toValue (swapped when direction is 1), and
     * advance to state 2; otherwise do nothing. Returns 1 if started. */
    if (element->state == 1) {
        element->startTime = gFrameCount;
        switch (direction) {
        case 0:
            element->fromValue = element->baseValue;
            element->toValue = element->secondValue;
            break;
        case 1:
            element->fromValue = element->secondValue;
            element->toValue = element->baseValue;
            break;
        default:
            Abend_Panic(lbl_80338F50, direction);
            break;
        }
        element->state = 2;
        return 1;
    }
    return 0;
}

void stepWorldMorphAse(void *element) {
    /* Advance a running WorldMorph_ASE element: blend its saved start value
     * toward its end value over the element's duration, apply the result to
     * the chosen morph group or audio parameter, then mark it finished. */
    struct WorldMorphAse *binding = (struct WorldMorphAse *)element;
    int elapsed;
    void *group;
    register float duration;
    float fromValue;
    float toValue;
    float fraction;
    float value;

    if (binding->state == 2) {
        elapsed = (gFrameCount - binding->startTime) - binding->delay;
        if (elapsed >= 0) {
            fraction = f32One;
            duration = (float)binding->duration;
            toValue = binding->toValue;
            fromValue = binding->fromValue;
            fraction = fraction < (((float)elapsed - f32Zero) / (duration - f32Zero))
                           ? fraction
                           : (((float)elapsed - f32Zero) / (duration - f32Zero));
            fraction = fraction > f32Zero ? fraction : f32Zero;
            value = fromValue + fraction * (toValue - fromValue);
            group = binding->morphGroup;
            if (group != 0) {
                applyMorphGroupWeight(group, value);
            } else {
                setMorphAudioWeight(binding->audioParam, value);
            }
        }
        if (elapsed >= binding->duration) {
            binding->state = 3;
        }
    }
}

#pragma pop

/* Reset a WorldMorph ASE element: if its state is nonzero, force it back to 1 (ready). */ void resetWorldMorphAse(int element) {
    /* Mark an active audio/parameter binding as applied: set its state field at +0x28 to 1 when it is nonzero. */
    if (((int *)element)[10] != 0) {
        ((int *)element)[10] = 1;
    }
}

extern void applyMorphGroupWeight(void *, float);
extern void setMorphAudioWeight(int, float);
/* Restores an audio/parameter binding to its saved base value if the slot is active,
 * not already applied, and has a value to restore. */
void restoreWorldMorphAse(struct WorldMorphAse *element) {
    /* If the element's state is nonzero and its delay is 0, restore its saved base
     * value to its morph group or audio parameter, then mark it idle (state 1). */
    void *group;
    float baseValue;
    if (element->state != 0) {
        if (element->delay == 0) {
            group = element->morphGroup;
            baseValue = element->baseValue;
            if (group != 0) applyMorphGroupWeight(group, baseValue);
            else setMorphAudioWeight(element->audioParam, baseValue);
        }
        element->state = 1;
    }
}

#pragma cplusplus on
extern "C" void freeRingAllocBlock(int);
#pragma push
#pragma scheduling 603
/* Destructor for a PhysPathAse element: install the class vtable, clear its state, destroy the resolved target child, free the kill_bound value list, and free the object itself when the delete flag is set. */ extern "C" void *destroyPhysPathAse(void *self, s32 deleteFlag) {
    struct Entry_801D7EC0 {
        virtual void destroy(s32);
    };
    void *target;
    int killBound;

    if (self != 0) {
        target = *(void **)((u8 *)self + 0x2C);
        *(void **)self = (void *)lbl_80338CB0;
        *(s32 *)((u8 *)self + 0x40) = 0;
        if (target != 0) {
            if (target != 0)
                ((Entry_801D7EC0 *)target)->destroy(1);
        }
        killBound = *(int *)((u8 *)self + 0x3C);
        if (killBound != 0)
            freeRingAllocBlock(killBound);
        if (deleteFlag > 0)
            ((void (*)(void *))fn_80128668)(self);
    }
    return self;
}
#pragma pop
#pragma cplusplus reset
/* Free obj with MemFreeRing when deleting, then return it. */ int freeIfDeleting(int obj, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (obj != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return obj;
}

/* One "PhysPath_ASE" action-sequence element (its name table is kPhysPathASENameTable and
 * its vtable lbl_80338CB0): PhysPathAse_initFromTable reads its parameters out of the
 * action-sequence value table, PhysPathAse_resolveLink resolves its two names to the object
 * it drives, startPhysPathCue starts it and updatePhysPathAse fires the target once its
 * delay has run out. */
struct PhysPathAse {
    void *typeInfo;        /* 0x00 the class's type/vtable table lbl_80338CB0 */
    char objectName[0x14]; /* 0x04 the value table's "object" ("*": none) */
    char pathName[0x14];   /* 0x18 the value table's "path" */
    void *target;          /* 0x2C the object PhysPathAse_resolveLink resolved the names to */
    int delay;             /* 0x30 the "delay" in ticks: seconds * 59.94 */
    int startTime;         /* 0x34 the tick startPhysPathCue started the element at */
    int direction;         /* 0x38 0: drive the target with +1.0, 1: with -1.0 */
    void *killBound;       /* 0x3C the "kill_bound" value list, 0 when unset */
    int state;             /* 0x40, enum TimedEffectState */
};

/* The "PhysPath_ASE" element's read method (vtable+0xC): take this cue's
 * parameters out of the action-sequence value table -- its "path" (the cue is
 * refused, with a diagnostic, when the table has none) and its "object" (the
 * name "*" when the table names none) into the two 20-byte name fields, the
 * "kill_bound" flag as the parsed value list readNumberedIntPairs builds, and its
 * "delay" in seconds as a tick count at 59.94 ticks per second -- then mark the
 * cue ready (state 1) and report what it was bound to.  Returns 0 when the table
 * has no "path", else 1. */
#pragma push
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" int PhysPathAse_initFromTable(void *arg0, void *arg1) {
    /* The action-sequence value table (actseq.val) an element reads itself
     * from; the two leading vtable entries are the destructor pair, so the
     * first method declared here sits at +0x8. */
    struct ValueTable {
        virtual void v0();                         /* 0x08 */
        virtual char *find(char *);                /* 0x0C: a key's entry, 0 if absent */
        virtual void v2();                         /* 0x10 */
        virtual char *getString(char *);           /* 0x14 */
        virtual char *getStringOr(char *, char *); /* 0x18 */
        virtual void v5();   virtual void v6();   virtual void v7();
        virtual float getFloat(float, char *);     /* 0x28: default in f1, key in r4 */
        virtual void v9();   virtual void v10();  virtual void v11();
        virtual void v12();  virtual void v13();  virtual void v14();
        virtual void v15();  virtual void v16();  virtual void v17();
        virtual void v18();  virtual void v19();  virtual void v20();
        virtual int getInt(char *);                /* 0x5C */
    };
    extern void Abend_Log(const char *, ...);
    extern int readNumberedIntPairs(void);
    extern char sAseStringPool;
    extern char lbl_8055AD20; /* "path" */
    extern char lbl_8055AD28; /* "object" */
    extern char lbl_8055AD30; /* "*" - the object name when the table names none */
    extern char sDelayKey; /* "delay" */
#define MSG_NO_PATH (base + 0xB24) /* "PhysPathActionSequenceEvent: no \"path\" was found in the table!" */
#define KEY_KILL_BOUND (base + 0xB64) /* "kill_bound" */
#define MSG_INITIALIZED (base + 0xB70) /* "PhysPathActionSequenceEvent: initialized with object \"%s\", path \"%s\"" */
#define TICKS_PER_SECOND 59.94f /* the value files' seconds-to-ticks scale */
    char *base = &sAseStringPool;
    ValueTable *table = (ValueTable *)arg1;
    PhysPathAse *effect = (PhysPathAse *)arg0;
    char *path;
    char *pathSrc;
    int pathRemaining;
    char *pathDst;
    char *objectSrc;
    int objectRemaining;
    char *objectDst;
    int killBound;
    float delaySeconds;
    float ticksPerSecond;
    float ticks;
    path = table->find(&lbl_8055AD20);
    if (path == 0) {
        ((void (*)(const char *, ...))Abend_Log)(MSG_NO_PATH);
        return 0;
    }
    pathSrc = table->getString(&lbl_8055AD20);
    pathDst = effect->pathName;
    pathRemaining = 0x14;
    goto copy_path_body;
copy_path_limit:
    if (--pathRemaining > 0)
        goto copy_path_body;
    pathDst[-1] = 0;
    goto copy_path_done;
copy_path_body:
    if ((signed char)(*pathDst++ = *pathSrc++) != 0)
        goto copy_path_limit;
copy_path_done:
    objectSrc = table->getStringOr(&lbl_8055AD28, &lbl_8055AD30);
    objectDst = effect->objectName;
    objectRemaining = 0x14;
    goto copy_object_body;
copy_object_limit:
    if (--objectRemaining > 0)
        goto copy_object_body;
    objectDst[-1] = 0;
    goto copy_object_done;
copy_object_body:
    if ((signed char)(*objectDst++ = *objectSrc++) != 0)
        goto copy_object_limit;
copy_object_done:
    killBound = table->getInt(KEY_KILL_BOUND);
    effect->killBound = killBound == 0 ? 0 : (void *)readNumberedIntPairs();
    delaySeconds = table->getFloat(0.0f, &sDelayKey);
    ticksPerSecond = TICKS_PER_SECOND;
    effect->direction = 0;
    ticks = ticksPerSecond * delaySeconds;
    effect->target = 0;
    effect->state = TIMED_EFFECT_READY;
    effect->delay = (int)ticks;
    ((void (*)(const char *, ...))Abend_Log)(MSG_INITIALIZED, effect->objectName, effect->pathName);
    return 1;
#undef MSG_NO_PATH
#undef KEY_KILL_BOUND
#undef MSG_INITIALIZED
#undef TICKS_PER_SECOND
}
#pragma cplusplus reset
#pragma pop
extern char kPhysPathASENameTable[];
/* Return the PhysPath_ASE name table: the class name "PhysPath_ASE" followed by
   its effect/parameter names (camera_shake, track_effect, sound_effect, ...). */
void *getPhysPathASENameTable(void) {
    return kPhysPathASENameTable;
}

/* Return the state machine value at +0x40 of a PhysPath_ASE cue (0 unused, 1 ready, 2 running, 3 finished). */ int getPhysPathCueState(void *cue) {
    /* Return the state machine value at +0x40 of a track/camera effect (0 unused, 1 ready, 2 running, 3 finished). */
    return *(int *)((char *)cue + 0x40);
}

#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" int startPhysPathCue(PhysPathAse *cue, int direction) {
    /* Start the "PhysPath_ASE" cue: stamp the tick and direction, switch to
     * running, then for each racer inside the kill-bound polygon fire the
     * arena-event callback and log whether the car was inside or outside. */
    #define gFrameTick gFrameCount
    #define MSG_CAR_KILL_BOUND lbl_80339018
    #define STR_INSIDE &lbl_8055AD34
    #define STR_OUTSIDE &lbl_8055AD40
    extern int getVehicleSlotIndex(int);
    extern int getRegisteredObject(int);
    extern int getRecordPlayerCount(void);
    extern int isPointInsideBound(int, int);
    extern void *getDeitySlot(int);
    extern void *getArenaMaster(void);
    extern char lbl_80339018[];
    extern char lbl_8055AD34;
    extern char lbl_8055AD40;
    extern void Abend_Log();
    /* The 0x80-byte per-racer slot getDeitySlot returns: get() (vtable +0x8) hands
     * out the racer's property record, whose +0x4 int is the racer property. */
    struct DeitySlot { virtual void *v0(); virtual void *v1(); virtual void *get(); };
    /* The arena-event master object getArenaMaster returns; run() (vtable +0xA8)
     * tells it that a racer is inside the kill bound. */
    struct ArenaEventMaster {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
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
        virtual void v21();
        virtual void v22();
        virtual void v23();
        virtual void v24();
        virtual void v25();
        virtual void v26();
        virtual void v27();
        virtual void v28();
        virtual void v29();
        virtual void v30();
        virtual void v31();
        virtual void v32();
        virtual void v33();
        virtual void v34();
        virtual void v35();
        virtual void v36();
        virtual void v37();
        virtual void v38();
        virtual void v39();
        virtual void run(int, int);
    };
    register PhysPathAse *ase = cue;
    register int racerProperty;
    register int objectIndex;
    register int playerSlot;
    register int insideKillBound;
    DeitySlot *deitySlot;
    ArenaEventMaster *arenaMaster;

    if (ase->state == TIMED_EFFECT_READY) {
        ase->startTime = gFrameTick;
        ase->direction = direction;
        ase->state = TIMED_EFFECT_RUNNING;
        if (ase->killBound != 0) {
            playerSlot = 0;
            while (playerSlot < getRecordPlayerCount()) {
                objectIndex = getVehicleSlotIndex(playerSlot);
                insideKillBound = isPointInsideBound(getRegisteredObject(objectIndex), (int)ase->killBound);
                if (insideKillBound != 0) {
                    deitySlot = (DeitySlot *)getDeitySlot(objectIndex);
                    racerProperty = *(int *)((char *)deitySlot->get() + 4);
                    arenaMaster = (ArenaEventMaster *)getArenaMaster();
                    arenaMaster->run(objectIndex, racerProperty);
                }
                ((void (*)(const char *, ...))Abend_Log)(
                    MSG_CAR_KILL_BOUND, objectIndex,
                    insideKillBound != 0 ? STR_INSIDE : STR_OUTSIDE);
                playerSlot++;
            }
        }
        return 1;
    }
    #undef gFrameTick
    #undef MSG_CAR_KILL_BOUND
    #undef STR_INSIDE
    #undef STR_OUTSIDE
    return 0;
}
#pragma cplusplus reset
#pragma pop

void *pathmanFindPaths(const char *, const char *);
/* PhysPathAse_resolveLink: the element's vtable+0x28 "resolve link" hook; when the "kill_bound"-style link flag (state 0x40) is set, resolve its object/path names into the target pointer at 0x2C. */
void PhysPathAse_resolveLink(struct PhysPathAse *ase) {
    if (ase->state != 0) {
        ase->target = pathmanFindPaths(ase->objectName, ase->pathName);
    }
}

#pragma cplusplus on
/* PhysPathAse update: once the element is running (state 2) and its delay has elapsed, fire the resolved target's vtable+0x14 callback with +1.0 (or -1.0 when the direction flag is set) and move to finished state (3). */ extern "C" void updatePhysPathAse(void *element) {
    /* If this object is in running state and its scheduled time has elapsed, invoke the target callback with +1.0 or -1.0 based on a direction flag, then advance to finished state. */
    struct Dummy {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3(float);
    };
    extern int gFrameCount;
    extern float f32One;
    extern float sMinusOne;
    register void *effect = element;
    int state = *(int *)((char *)effect + 0x40);
    int baseTime = *(int *)((char *)effect + 0x34);
    int delay = *(int *)((char *)effect + 0x30);
    int elapsed = gFrameCount - (baseTime + delay);
    Dummy *target;
    float value;
    if (state == 2 && elapsed >= 0) {
        target = *(Dummy **)((char *)effect + 0x2C);
        if (target != 0) {
            if (*(int *)((char *)effect + 0x38) == 0) {
                value = f32One;
            } else {
                value = sMinusOne;
            }
            target->v3(value);
        }
        *(int *)((char *)effect + 0x40) = 3;
    }
}
#pragma cplusplus reset

/* Resets a PhysPathAse element's state to READY(1) when it is set (nonzero), leaving the unset (0) state alone; unlike resetPhysPathAse it does not call the target's reset hook. */
void resetPhysPathAseState(struct PhysPathAse *ase) {
    if (ase->state != 0) {
        ase->state = 1;
    }
}

#pragma cplusplus on
/* Resets to state 1 and, if a target object at +0x2C is present, invokes its virtual method v5. */
extern "C" void resetPhysPathAse(void *element) {
    struct Dummy {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
    };
    if (*(int *)((char *)element + 0x40) != 0) {
        Dummy *target = *(Dummy **)((char *)element + 0x2C);
        if (target != 0) {
            target->v5();
        }
        *(int *)((char *)element + 0x40) = 1;
    }
}
#pragma cplusplus reset

/* Returns nonzero while this object's flag byte at +0x18 is clear (zero). */ int isFlag0x18Clear(void *obj) {
    /* Returns nonzero while this object's flag byte at +0x18 is clear (zero). */
    typedef struct {
        unsigned char _pad[0x18];
        unsigned char flag;
    } FlagObj;
    return ((FlagObj *)obj)->flag == 0;
}

#pragma cplusplus on
/* Virtual-dispatch thunk: invoke the cue object's virtual method at vtable +0x34 (slot 13), same shape as dispatchVirtual0x34. */ extern "C" void dispatchVirtual0x34OnCue(void *effect) {
    /* Virtual dispatch on an action-sequence TimedEffect cue: jump to the
       vtable entry at offset 0x34 (vtable slot 13) on effect. */
    struct TimedEffectVtbl {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
    };
    ((TimedEffectVtbl *)effect)->v11();
}
#pragma cplusplus reset

/* Returns nonzero while this object's flag byte at +0x30 is clear (zero). */ int isFlag0x30Clear(void *obj) {
    /* Returns nonzero while this object's flag byte at +0x30 is clear (zero). */
    typedef struct {
        unsigned char _pad[0x30];
        unsigned char flag;
    } FlagObj;
    return ((FlagObj *)obj)->flag == 0;
}

#pragma cplusplus on
/* Virtual-dispatch thunk: invoke the 12th virtual method (vtable +0x34) on obj. */ extern "C" void dispatchVirtual0x34(void *obj) {
    struct Dummy {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
        virtual void f9();
        virtual void f10();
        virtual void f11();
    };
    /* Virtual-dispatch thunk: invoke the 12th virtual method (vtable +0x34). */
    ((Dummy *)obj)->f11();
}
#pragma cplusplus reset

/* Destructor-like reset: clear the stored object pointer at +4 and, if requested, free this object. */
/* Delete slot for an action-sequence cue: clear the element's state at +0x4 and free it via MemFreeRing when freeFlag > 0; return the element. */ int deleteActionSequenceElement(int element, int freeFlag) {
    if (element != 0) {
        ((int *)element)[1] = 0;
        if (freeFlag > 0) fn_80128668();
    }
    return element;
}

/* One "EmbeddedTrackEffect_ASE" action-sequence cue (its name comes back from
 * getEmbeddedTrackEffectAseName): readEmbeddedTrackEffectAse reads its parameters out of the action-sequence
 * value table, startEmbeddedTrackEffectAse starts it and updateEmbeddedTrackEffectAse fires the effect id once
 * its delay has run out, until its length does. */
struct EmbeddedTrackEffectAse {
    void *typeInfo; /* 0x00 the class's type/vtable table */
    int state;      /* 0x04, enum TimedEffectState; 1 once read */
    int length;     /* 0x08 the value file's "length" in ticks: seconds * 59.94 */
    int delay;      /* 0x0C the value file's "delay" in ticks */
    int startTime;  /* 0x10 the tick startEmbeddedTrackEffectAse started the cue at */
    int effectId;   /* 0x14 the id of the value file's "effect" name */
};

#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma cplusplus on
/* EmbeddedTrackEffectAse::Read -- the "EmbeddedTrackEffect_ASE" cue's read method
   (vtable +0xC): take its "length" and "delay" in seconds out of the
   action-sequence value table and keep them as tick counts at 59.94 ticks per
   second, then ask that table for the effect its "effect" key names (with the
   length in ticks) and look the name up in the sound system's emitter name table
   -- an unknown name (-1) refuses the cue.  The cue is left ready (state 1):
   startEmbeddedTrackEffectAse starts it and updateEmbeddedTrackEffectAse fires
   that emitter id every frame from the delay until the length ends. */
extern "C" int readEmbeddedTrackEffectAse(void *arg0, void *arg1) {
    /* The action-sequence value table (actseq.val) an element reads itself
     * from; the two leading vtable entries are the destructor pair, so the
     * first method declared here sits at +0x8. */
    struct ValueTable {
        virtual void v0();                        /* 0x08 */
        virtual void v1();                        /* 0x0C */
        virtual void v2();                        /* 0x10 */
        virtual char *getEffectName(char *, int); /* 0x14: the name the key holds,
                                                   * asked with the length in ticks */
        virtual void v4();   virtual void v5();
        virtual void v6();   virtual void v7();
        virtual float getFloat(float, char *);    /* 0x28: default in f1, key in r4 */
    };
    extern char sLengthKey; /* "length" */
    extern char sDelayKey; /* "delay" */
    extern char lbl_8055AD48; /* "effect" */
    extern int findEmitterIdByName(char *); /* an emitter name's id, -1 when the table has none */
#define TICKS_PER_SECOND 59.94f /* the value files' seconds-to-ticks scale */
    EmbeddedTrackEffectAse *effect = (EmbeddedTrackEffectAse *)arg0;
    ValueTable *table = (ValueTable *)arg1;
    float lengthSeconds = table->getFloat(0.0f, &sLengthKey);
    float delaySeconds = table->getFloat(0.0f, &sDelayKey);
    float lengthTicks = TICKS_PER_SECOND * lengthSeconds;
    float delayTicks = TICKS_PER_SECOND * delaySeconds;
    int lengthFrames = (int)lengthTicks;
    int delayFrames = (int)delayTicks;
    effect->length = lengthFrames;
    effect->delay = delayFrames;
    int effectId = findEmitterIdByName(table->getEffectName(&lbl_8055AD48, lengthFrames));
    effect->effectId = effectId;
    if (effectId < 0) return 0;
    effect->state = TIMED_EFFECT_READY;
    return 1;
#undef TICKS_PER_SECOND
}
#pragma pop

/* Name accessor: returns the "EmbeddedTrackEffect_ASE" identifier string for this effect system. */
/* Returns the "EmbeddedTrackEffect_ASE" resource name string. */ void *getEmbeddedTrackEffectAseName(void) {
    return lbl_80339038;
}

/* state() of an EmbeddedTrackEffect_ASE action-sequence element (vtable slot +0x18):
 * report the element's state field (+0x04), which its start/update methods step through. */
int getEmbeddedTrackAseState(AseElementHeader *element) {
    return element->state;
}

/* EmbeddedTrackEffectAse::Start: if the cue is ready, stamp its start with the
 * current frame tick (gFrameCount), mark it running and answer that it started;
 * otherwise leave it alone and answer 0. */
int startEmbeddedTrackEffectAse(struct EmbeddedTrackEffectAse *effect) {
    if (effect->state == TIMED_EFFECT_READY) {
        effect->startTime = gFrameCount;
        effect->state = TIMED_EFFECT_RUNNING;
        return 1;
    }
    return 0;
}

#pragma cplusplus on
extern "C" void appendEventRecord(int, void *, int);
#pragma push
#pragma scheduling invalid_target
#pragma cplusplus on
/* EmbeddedTrackEffectAse::Update: once the cue is running and its delay has
 * elapsed, fire its emitter event every frame; when its length has run out
 * too, mark it finished. */
extern "C" void updateEmbeddedTrackEffectAse(EmbeddedTrackEffectAse *effect) {
    int effectId;
    int remaining;

    remaining = gFrameCount - (effect->startTime + effect->delay);
    if (effect->state == TIMED_EFFECT_RUNNING && remaining > 0) {
        effectId = effect->effectId;
        appendEventRecord(0xB, &effectId, 4);
        if (remaining >= effect->length) {
            effect->state = TIMED_EFFECT_FINISHED;
        }
    }
}
#pragma pop
#pragma cplusplus reset
/* Virtual dispatch on an action-sequence TimedEffect cue: jump to vtable entry 0x34 (slot 13) on effect. */ extern "C" void callTimedEffectVirtual34(void *effect) {
    /* Virtual dispatch on an action-sequence TimedEffect cue: jump to the
       vtable entry at offset 0x34 (vtable slot 13) on effect. */
    struct TimedEffectVtbl {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
    };
    ((TimedEffectVtbl *)effect)->v11();
}
#pragma cplusplus reset

/* Clamp a TimedEffect's state (+0x4) to TIMED_EFFECT_READY: any nonzero state becomes 1, 0 is left alone. */ void resetTimedEffectToReady(int effect) {
    /* Normalizes the object's +0x4 state/active flag: any non-zero value becomes 1. */
    if (((int *)effect)[1] != 0) {
        ((int *)effect)[1] = 1;
    }
}

/* Returns nonzero while this object's flag byte at +0x14 is clear (zero), matching the isFlag0x18Clear/isFlag0x30Clear predicates. */ int isFlag0x14Clear(void *arg0) {
    /* Returns nonzero while this object's flag byte at +0x14 is clear (zero). */
    typedef struct {
        unsigned char _pad[0x14];
        unsigned char flag;
    } FlagObj;
    return ((FlagObj *)arg0)->flag == 0;
}

/* If the object's state is set (nonzero), clamp it to 1; leave state 0 alone. */
/* Clamp a SoundEffect ASE element's state to 1 (ready) when nonzero; leave state 0 alone. */
void clampSoundEffectASEState(AseElementHeader *soundEffectASE) {
    if (soundEffectASE->state != 0) {
        soundEffectASE->state = 1;
    }
}

/* No-op query stub in an ASE vtable: always reports 0 (no extra result), like its neighbour surfaceChangeAseZeroResultStub. */ int soundEffectAseZeroResultStub(void) {
    /* No-op query stub: always reports 0 (false / no result). */
    return 0;
}

/* Empty virtual slot of the sound-effect ASE element (no update/draw work): returns immediately. */ void noopSoundEffectAseCallback(void) {
    /* No-op: returns immediately without doing anything. */
}

#pragma cplusplus on
/* Virtual-dispatch thunk: invoke the 12th virtual method (vtable +0x34) on obj. */ extern "C" void callVirtual0x34(void *obj) {
    struct Dummy {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
        virtual void f9();
        virtual void f10();
        virtual void f11();
    };
    /* Virtual-dispatch thunk: invoke the 12th virtual method (vtable +0x34). */
    ((Dummy *)obj)->f11();
}

#pragma peephole on
extern "C" int fn_801D8634(void *out, void *obj) {
    extern char sDelayKey;
    extern char sLengthKey;
    extern char lbl_803385D0[];
    extern char lbl_80339050[];
    extern int surfaceTypeFromName(void);
    extern void addToDispatchList(void *);
    struct Dummy {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3(void *);
        virtual void v4();
        virtual int v5(void *);
        virtual void v6();
        virtual float v7(void *);
        virtual float v8(void *, float);
    };
    Dummy *thing = (Dummy *)obj;
    int result;
    *(float *)((char *)out + 0xC) = thing->v8(&sDelayKey, 0.0f);
    *(float *)((char *)out + 0x14) = thing->v7(&sLengthKey);
    *(int *)((char *)out + 8) = thing->v5(lbl_803385D0);
    thing->v3(lbl_80339050);
    *(int *)((char *)out + 0x1C) = surfaceTypeFromName();
    result = (int)out;
    if (out != 0) {
        addToDispatchList((char *)out + 4);
        *(float *)((char *)out + 0x10) = 0.0f;
        *(int *)((char *)out + 0x18) = 1;
        result = 1;
    }
    return result;
}

#pragma cplusplus reset

extern void removeFromDispatchList(int);
/* Unregister a created listener object from the dispatch list: the list stores
 * object+4 (past the vtable), so advance a non-null object by 4 before asking
 * removeFromDispatchList to find and remove it; a null object is passed through unchanged. */
/* Unregister a listener object: the dispatch list stores object+4, so advance a non-null object by 4, then remove it via removeFromDispatchList; null passes through. */ void removeListenerFromDispatchList(int object) {
    if (object != 0) {
        object += 4;
    }
    removeFromDispatchList(object);
}

void *getSurfaceChangeASEClassName(void) {
    /* Return the "SurfaceChange_ASE" name string. */
    return kSurfaceChangeASEName;
}

/* One "SurfaceChange_ASE" action: fn_801D8634 builds it from the *_ASE element's
 * parameters, updateSurfaceChangeAse steps it every frame -- after "delay" seconds it hands
 * its surface type to every target of the +0x24 list, holds it for "holdTime"
 * seconds and then gives each target its old override (-1) back -- and
 * clearSurfaceChangeOverrides resets it. */
struct SurfaceChangeAse {
    void *vtable;      /* 0x00 */
    int pad04;         /* 0x04 */
    int groupId;       /* 0x08 the element's "group_id" */
    float delay;       /* 0x0C seconds from start until the change is applied */
    float startTime;   /* 0x10 game time (sCurrentGameTime) when it was started */
    float holdTime;    /* 0x14 seconds the change stays on */
    int state;         /* 0x18 1 = idle, 2 = running */
    int surfaceType;   /* 0x1C surfaceTypeFromName() of the element's "surftype" */
    int applied;       /* 0x20 0 before the change is applied, 1 after */
    void *targets;     /* 0x24 12-byte {target, its surface type, its override} records (addSurfaceChangeAseTarget appends) */
    int targetCount;   /* 0x28 */
};

/* State getter of a SurfaceChange_ASE action: 1 = idle, 2 = running
 * (startSurfaceChangeAse starts it, clearSurfaceChangeOverrides resets it, updateSurfaceChangeAse steps it while 2). */
/* State getter of a SurfaceChange_ASE action: 1 = idle, 2 = running. */ int getSurfaceChangeAseState(struct SurfaceChangeAse *action) {
    return action->state;
}

/* SurfaceChange_ASE virtual hook at vtable +0x1C (the slot between state() and
 * apply()).  The shared ActionSequenceEvent default for this slot returns 0,
 * returns 0, and this effect keeps that default: it reports no extra result. */
/* ActionSequence virtual at vtable slot +0x30: base-class stub that always reports 0. */ int surfaceChangeAseZeroResultStub(void) {
    return 0;
}

int startSurfaceChangeAse(struct SurfaceChangeAse *action) {
    /* Start the SurfaceChange_ASE action: state -> running (2), applied -> 0,
       startTime = current game time; updateSurfaceChangeAse steps it from here. */
    action->state = TIMED_EFFECT_RUNNING;
    action->applied = 0;
    action->startTime = sCurrentGameTime;
    return 0;
}

#pragma cplusplus on
#pragma push
#pragma scheduling invalid_target
extern "C" void updateSurfaceChangeAse(void *actionArg) {
    /* A target of the action; the two leading virtual slots are the destructor
     * pair, so the effect's two entries are the 6th (surface type) and the 9th
     * (surface override, -1 for none) declared method. */
    struct SurfaceTarget {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void setSurfaceType(int type); virtual void v6();
        virtual void v7(); virtual void setOverride(int value);
    };
    /* One 12-byte record of the +0x24 list (addSurfaceChangeAseTarget appends it): a target
     * and the surface type / override it had before the action took it over. */
    struct SurfaceTargetEntry {
        SurfaceTarget *target;
        int savedSurfaceType;
        int savedOverride;
        void apply(int type) { target->setSurfaceType(type); target->setOverride(savedOverride); }
        void revert() { target->setSurfaceType(savedSurfaceType); target->setOverride(-1); }
    };
    /* Frame update of a SurfaceChange_ASE action (startSurfaceChangeAse puts it into state 2):
     * once "delay" seconds have gone by since it started, hand its surface type to
     * every target of the +0x24 list - each target gets the override its record
     * holds with it - and mark the action applied; once "holdTime" seconds more have
     * gone by, give every target the surface type its record saved with the
     * override cleared again and put the action back to idle. */
    SurfaceChangeAse *action = (SurfaceChangeAse *)actionArg;
    int i;
    float time;
    if (action->state != TIMED_EFFECT_RUNNING) return;
    time = sCurrentGameTime;
    if (action->applied == 0) {
        if (time - action->startTime > action->delay) {
            for (i = 0; i < action->targetCount; i++) {
                ((SurfaceTargetEntry *)action->targets)[i].apply(action->surfaceType);
            }
            action->applied = 1;
        }
    } else {
        if (time - action->startTime - action->delay > action->holdTime) {
            for (i = 0; i < action->targetCount; i++) {
                ((SurfaceTargetEntry *)action->targets)[i].revert();
            }
            action->state = TIMED_EFFECT_READY;
        }
    }
}
#pragma pop
#pragma cplusplus reset

#pragma cplusplus on
/* Virtual-dispatch thunk: invoke the 12th virtual method (vtable +0x34) on obj. */ extern "C" void invokeVirtual0x34(void *obj) {
    struct Dummy {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
    };
    /* Virtual-dispatch thunk: invoke the 12th virtual method (vtable +0x34). */
    ((Dummy *)obj)->v11();
}

#pragma push
#pragma scheduling invalid_target
#pragma cplusplus on
/* Resets a SurfaceChange_ASE action (state +0x18 = 1) and clears the override (-1) on each registered target in +0x24. */
/* Reset a SurfaceChange_ASE action (state +0x18 = 1) and clear the override (-1) on each registered target. */ extern "C" void clearSurfaceChangeOverrides(void *surfaceChange) {
    struct SurfaceTarget {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void setOverride(int value);
    };
    int i;
    *(int *)((char *)surfaceChange + 0x18) = 1;
    for (i = 0; i < *(int *)((char *)surfaceChange + 0x28); i++) {
        SurfaceTarget *target = *(SurfaceTarget **)((char *)*(void **)((char *)surfaceChange + 0x24) + i * 0xC);
        target->setOverride(-1);
    }
}
#pragma pop
#pragma cplusplus reset

#pragma cplusplus reset

/* No-op action-group operation: the noopActionGroupOpCallback callback wrapper calls this
 * with the group pointer (userData backed up by 4), but the game left this
 * operation slot empty, so it returns immediately without doing anything. */
/* Empty action-group operation: returns immediately without doing anything. */ void noopActionGroupOp(void) {

}

#pragma push
#pragma scheduling invalid_target
#pragma cplusplus on
/* Removes the 12-byte SurfaceTargetEntry whose target field matches targetId from a SurfaceChange_ASE action's +0x24 target list (+0x28 count), swapping in the last entry (sibling of addSurfaceChangeAseTarget). */ extern "C" void removeSurfaceChangeAseTarget(void *action, unsigned int targetId) {
    int recordCount;
    int byteOffset;
    unsigned char *entry;
    unsigned char *entries;
    int index;

    /* Remove the 12-byte entry whose first word matches id from the list at +0x24/+0x28 by swapping in the last entry. */
    index = 0;
    byteOffset = 0;
    goto test;
loop:
    entries = *(unsigned char **)((unsigned char *)action + 0x24);
    entry = entries + byteOffset;
    if (*(unsigned int *)entry == targetId) {
        if (index >= 0) {
            recordCount = *(volatile int *)((unsigned char *)action + 0x28);
            if (index < recordCount) {
                int lastIndex = recordCount - 1;
                if (index != lastIndex) {
                    *(unsigned int *)entry = *(unsigned int *)(entries + lastIndex * 0xC);
                    *(unsigned int *)(entry + 4) = *(unsigned int *)(entries + lastIndex * 0xC + 4);
                    *(unsigned int *)(entry + 8) = *(unsigned int *)(entries + lastIndex * 0xC + 8);
                }
                *(int *)((unsigned char *)action + 0x28) = *(int *)((unsigned char *)action + 0x28) - 1;
            }
        }
    }
    byteOffset += 0xC;
    index++;
test:
    if (index < *(int *)((unsigned char *)action + 0x28)) {
        goto loop;
    }
}
#pragma pop
#pragma cplusplus reset

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
/* Appends a target request to a SurfaceChange_ASE when its object matches the action's group id. */
/* Append a target request to a SurfaceChange_ASE action's record list when the request's object group_id matches the action's group id; finish the request with the record pointer. */ extern "C" void addSurfaceChangeAseTarget(void *arg0, void *arg1) {
    extern char lbl_803385D0[]; /* "group_id" */
    struct NameObject {
        virtual void *v0();
        virtual void *v1();
        virtual void *v2();
        virtual void *v3();
        virtual void *v4();
        virtual void *v5();
        virtual int find(char *name, int index);
    };
    struct Request {
        virtual void *getObject();
        virtual void *v1();
        virtual void *v2();
        virtual void *v3();
        virtual void *v4();
        virtual void *v5();
        virtual int getFirst();
        virtual int getSecond();
        virtual void finish(int status, int recordPtr, int count, int recordsPtr);
    };
    struct Record { void *object; int first; int second; };
    struct Tmp { int pad; volatile int first; int second; };
    Request *request = (Request *)arg1;
    int *action = (int *)arg0;
    NameObject *groupObject = (NameObject *)request->getObject();
    if (groupObject == 0) return;
    int foundGroupId = groupObject->find(lbl_803385D0, -1);
    int actionGroupId = action[2];
    if (foundGroupId != actionGroupId) return;
    Tmp values;
    values.first = request->getFirst();
    values.second = request->getSecond();
    int count = action[0x28 / 4];
    Record *records = (Record *)action[0x24 / 4];
    action[0x28 / 4] = count + 1;
    records[count].object = request;
    records[count].first = values.first;
    records[count].second = values.second;
    request->finish(-1, (int)&records[count], count + 1, (int)records);
}
#pragma cplusplus reset
#pragma pop
/* ringMasterASEVtable +0x1C: 1 when the RingMaster_ASE's length (+0x30) is negative */ int isRingMasterLengthNegative(void *ringMaster) {
    /* Return 1 if this RingMaster_ASE's "length" field (+0x30) is negative;
       f32Zero is the shared 0.0f constant. */
    extern float f32Zero;
    return *(float *)((char *)ringMaster + 0x30) < f32Zero;
}

#pragma cplusplus on
/* Virtual-dispatch thunk: invoke the 12th virtual method (vtable +0x34) on obj. */ extern "C" void dispatchVtable34(void *obj) {
    struct Dummy {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
        virtual void f9();
        virtual void f10();
        virtual void f11();
    };
    /* Virtual-dispatch thunk: invoke the 12th virtual method (vtable +0x34). */
    ((Dummy *)obj)->f11();
}

#pragma push
#pragma cplusplus on
/* Initializes a timed effect from the cue value reader: mark it ready, clear its start time, read "delay" (default 0) and "length" (default 5). Always returns 1. */ extern "C" s32 initTimedEffectFromValues(void *effectPtr, void *valueReader) {
    extern char sDelayKey;
    extern char sLengthKey;
    struct ValueReader {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual float readFloat(char *, float);
    };
    ValueReader *reader = (ValueReader *)valueReader;
    TimedEffect *effect = (TimedEffect *)effectPtr;
    float zero = 0.0f;

    /* Initialize a timed effect from the value reader: mark it ready, clear its
       start time, and read the "delay" (default 0) and "length" (default 5). */
    effect->state = 1;
    effect->startTime = zero;
    effect->delay = reader->readFloat(&sDelayKey, zero);
    effect->length = reader->readFloat(&sLengthKey, 5.0f);
    return 1;
}
#pragma pop
#pragma cplusplus reset

#pragma cplusplus reset

/* No-op stub: the first of a run of four empty callbacks (noopTimedEffectCallback1,
 * noopStub801D8B54, noopTimedEffectCallback3, noopTimedEffectCallback4) between the timed-effect
 * initializers initTimedEffectFromValues and initTimedEffectWithInterval; does nothing in this build. */
/* First of four empty callbacks between the timed-effect initializers; no-op in this build. */ void noopTimedEffectCallback1(void) {
}

/* Unreferenced empty no-op stub. */ void noopStub801D8B54(void) {
    /* No-op: returns immediately without doing anything. */
}

/* Third of four empty callbacks between the timed-effect initializers; no-op in this build. */ void noopTimedEffectCallback3(void) {
    /* No-op: returns immediately without doing anything. */
}

/* No-op stub: the last of the run of four empty callbacks (noopTimedEffectCallback1,
 * noopStub801D8B54, noopTimedEffectCallback3, noopTimedEffectCallback4) between the timed-effect
 * initializers initTimedEffectFromValues and initTimedEffectWithInterval; does nothing in this build. */
/* Fourth (last) of the four empty timed-effect callbacks between initTimedEffectFromValues and initTimedEffectWithInterval. */ void noopTimedEffectCallback4(void) {
}

#pragma push
#pragma scheduling invalid_target
#pragma cplusplus on
/* Initialize a timed cue from the named-value reader (vtable+0x28 reads a float by name
 * with a default): "interval" (default 999), "delay" (default 0) and "length" (default 5)
 * fill the effect's fields, state 1 marks it READY, and its start time is zeroed. */
extern "C" int initTimedEffectWithInterval(void *effectPtr, void *valueReader) {
    extern char sIntervalKey[];
    extern char sDelayKey;
    extern char sLengthKey;
    struct ValueReader {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual float readFloat(char *, float);
    };
    ValueReader *reader = (ValueReader *)valueReader;
    TimedEffect *effect = (TimedEffect *)effectPtr;
    float zero;

    effect->interval = reader->readFloat(sIntervalKey, 999.0f);
    effect->state = 1;
    zero = 0.0f;
    effect->startTime = zero;
    effect->delay = reader->readFloat(&sDelayKey, zero);
    effect->length = reader->readFloat(&sLengthKey, 5.0f);
    return 1;
}
#pragma cplusplus reset
#pragma pop

/* Invalidate the cached index at +0x18 (set it to -1) so the next check in
   updateLightningLevel sees a change and forces a refresh via gForceWeather. */
/* Reset the Lightning_ASE state's cached level (+0x18) to -1 so the next updateLightningLevel sees a change and forces a weather refresh. */ void invalidateLightningLevelCache(void *state) {
    *(int *)((char *)state + 0x18) = -1;
}

/* Empty no-op hook in the timed-effect module. */ void noopTimedEffectHook(void) {
    /* No-op: returns immediately without doing anything. */
}

extern float sHalfFloat;
extern void forceWeatherRefresh(void);
extern float sHalfFloat; /* 0.5f: the round-to-nearest offset */
extern void forceWeatherRefresh(void); /* sets gForceWeather */
#pragma scheduling invalid_target
/* Lightning_ASE level watcher: divide value by the step size kept at +0x14,
 * round the quotient to the nearest integer (add 0.5f, or subtract it when
 * negative, then truncate) and compare it with the level cached at +0x18.
 * When the level changed, ask for an immediate weather refresh
 * (gForceWeather = 1) and store the new level. */
/* Lightning_ASE level watcher: quantize value by the +0x14 step, round to nearest, and force a weather refresh (gForceWeather) when the +0x18 cached level changes. */ void updateLightningLevel(void *lightning, float value) {
    float quotient = value / *(float *)((char *)lightning + 0x14); /* step size */
    float rounded;
    int level;
    if (quotient < 0.0f) {
        rounded = quotient - sHalfFloat;
    } else {
        rounded = sHalfFloat + quotient;
    }
    level = (int)rounded;
    if (level != *(int *)((char *)lightning + 0x18)) { /* cached level */
        forceWeatherRefresh(); /* gForceWeather = 1 */
        *(int *)((char *)lightning + 0x18) = level;
    }
}
#pragma scheduling on
/* No-op method of the LightningASE effect system (whose name accessor is
 * getLightningAseName); its body is empty. */
/* Empty virtual slot of the LightningASE effect system (the "LightningASE" element): no work to do, returns immediately. */ void noopLightningAseCallback(void) {
}

/* Name accessor: returns the "LightningASE" identifier string for this effect system. */
/* Returns the "LightningASE" resource name string. */ void *getLightningAseName(void) {
    return lbl_8033907C;
}

/* state() of an *_ASE action-sequence element: report the element's state field (+0x04),
 * which its start()/update() methods step through (see enum TimedEffectState). */
int getAseElementState(AseElementHeader *element) {
    return element->state;
}

#pragma cplusplus on
/* Start one timed cue of an action sequence (a TimedEffect element): move a
 * ready cue to its running state, stamp its start time from the frame clock
 * sCurrentGameTime -- stepTimedEffect subtracts it from the clock every frame to
 * pick the step to run -- and run its start step (the virtual at vtable+0x38)
 * just before the waiting, running and finished steps.  Answering whether the
 * cue started makes a trigger that fires the same cue twice start it only once. */
extern "C" s32 startTimedEffect(void *effectPtr) {
    TimedEffect *effect = (TimedEffect *)effectPtr;
    if (effect->state == TIMED_EFFECT_READY) {
        effect->state = TIMED_EFFECT_RUNNING;
        effect->startTime = sCurrentGameTime;
        effect->onStart();
        return 1;
    }
    return 0;
}
extern "C" void stepTimedEffect(void *effectPtr) {
    /* Frame update of a running timed cue: dispatch to the waiting step while the
     * delay has not run out, to the running step (given the seconds past the delay)
     * inside its length, and to the finished step otherwise. */
    TimedEffect *effect = (TimedEffect *)effectPtr;
    float delay;
    float elapsed;
    if (effect->state == TIMED_EFFECT_RUNNING) {
        delay = effect->delay;
        elapsed = sCurrentGameTime - effect->startTime;
        if (elapsed < delay) {
            effect->onWaiting();
            return;
        }
        if (elapsed < delay + effect->length) {
            effect->onRunning(elapsed - delay);
            return;
        }
        effect->onFinished();
        effect->state = TIMED_EFFECT_FINISHED;
    }
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset

#pragma cplusplus on
/* Virtual-dispatch thunk: invoke the effect object's virtual method at vtable +0x34 (slot 13), same shape as dispatchVirtual0x34OnCue. */ extern "C" void dispatchVirtual0x34OnEffect(void *effect) {
    /* Virtual dispatch on an action-sequence TimedEffect cue: jump to the
       vtable entry at offset 0x34 (vtable slot 13) on effect. */
    struct TimedEffectVtbl {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
    };
    ((TimedEffectVtbl *)effect)->v11();
}
#pragma cplusplus reset

/* Resets a Trigger_ASE element to READY(1): clamps its +0x4 state from any nonzero value to 1 and leaves the unset (0) state alone. */
void resetTriggerAseState(AseElementHeader *trigger) {
    if (trigger->state != 0) {
        trigger->state = 1;
    }
}

/* Destroy/teardown helper: clear the object's state field at +4 and optionally delete it when deleteFlag > 0. */
/* Trigger_ASE destructor: clear the state flag at +4 and delete the element when shouldDelete > 0. */ int deleteTriggerASE(int trigger, int shouldDelete) {
    if (trigger != 0) {
        ((int *)trigger)[1] = 0;
        if (shouldDelete > 0) fn_80128668();
    }
    return trigger;
}

#pragma cplusplus on
extern "C" int readTriggerASEParams(void *arg0, void *arg1);
extern "C" int readTriggerASEParams(void *trigger, void *valueNode) {
    /* Trigger_ASE parameter reader (the factory's accept step): copy the name of the
       "actseq" value to trigger (default "") into the 20-byte field at +0x8, truncated
       to 19 characters plus a NUL; an empty name logs "TriggerActionSequenceEvent: no
       actseq value found" and refuses the element.  Otherwise read "delay" (default 0)
       into +0x1C, zero +0x20 and mark the element ready (state = 1). */
    /* The value-file node: its two leading vtable entries are the destructor pair, so
     * getString sits at +0x10 (string key with a default string) and getFloat at +0x20
     * (float key with a default value). */
    struct ValueNode {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual char *getString(char *, char *);   /* 0x10 */
        virtual void v5(); virtual void v6(); virtual void v7();
        virtual float getFloat(char *, float);     /* 0x20 */
    };
    struct TriggerAse {
        void *typeInfo;       /* 0x00 the class's type/vtable table */
        int state;            /* 0x04: 1 once the parameters are read */
        char name[0x14];      /* 0x08 the "actseq" value name to trigger */
        float delay;          /* 0x1C the "delay" in seconds */
        float field20;        /* 0x20 zeroed here */
    };
    extern char lbl_8055AD50;    /* "actseq" */
    extern char sDelayKey;    /* "delay" */
    extern char lbl_8055ACF0;    /* "" - the default string */
    extern char lbl_8033908C[];  /* "TriggerActionSequenceEvent: no actseq value found" */
    extern void Abend_Log();
    TriggerAse *triggerCue = (TriggerAse *)trigger;
    ValueNode *node = (ValueNode *)valueNode;
    char *src;
    int count;
    char *dst;

    src = node->getString(&lbl_8055AD50, &lbl_8055ACF0);
    dst = triggerCue->name;
    count = 0x14;
    goto copy;
count_check:
    count--;
    if (count > 0)
        goto copy;
    dst[-1] = 0;
    goto copied;
copy:
    *dst++ = *src++;
    if ((signed char)dst[-1] != 0)
        goto count_check;
copied:
    if ((signed char)triggerCue->name[0] == 0) {
        ((void (*)(const char *, ...))Abend_Log)(lbl_8033908C);
        return 0;
    }
    float val = node->getFloat(&sDelayKey, 0.0f);
    float def = 0.0f;
    triggerCue->delay = val;
    triggerCue->field20 = def;
    triggerCue->state = 1;
    return 1;
}
#pragma cplusplus reset

/* Return the Trigger_ASE name table: the class name "Trigger_ASE" followed by
   its parameter names (lightning, ...). */
char *getTriggerASENameTable(void) {
    return kTriggerASENameTable;
}

/* Trigger_ASE state(): report the cue's state field (+0x04), which its
 * start()/update() methods step through (see enum TimedEffectState). */
int getTriggerAseState(AseElementHeader *trigger) {
    return trigger->state;
}

/* Starts a ready Trigger_ASE cue: switches its state from READY to RUNNING and stamps
 * the current game time (sCurrentGameTime) at +0x20, the delay reference time that
 * stepTriggerActionSequence waits out. Returns 1 if it started, 0 otherwise. */
int startTriggerCue(void *cue) {
    if (*(int *)((char *)cue + 4) == TIMED_EFFECT_READY) {
        *(int *)((char *)cue + 4) = TIMED_EFFECT_RUNNING;
        *(float *)((char *)cue + 0x20) = sCurrentGameTime;
        return 1;
    }
    return 0;
}

extern char lbl_803390C0[];
extern void Abend_Log();
extern void applyActionSequenceState(int, int, int, float *);
void stepTriggerActionSequence(void *eventPtr) {
    /* Trigger_ASE update: while the element is waiting (state 2) and its "delay" at
       +0x1C has elapsed since +0x20, look up the action sequence named at +0x08 and
       start it at the origin (state 1, position 0,0,0); an unknown name is logged.
       Either way the element then advances to state 3 (finished). */
    struct TriggerAse {
        void *typeInfo;    /* 0x00 */
        int state;         /* 0x04: 1 ready, 2 waiting out the delay, 3 finished */
        char name[0x14];   /* 0x08 the "actseq" value name to trigger */
        float delay;       /* 0x1C the "delay" in seconds */
        float startTime;   /* 0x20 when the element started waiting */
    };
    struct TriggerAse *cue = (struct TriggerAse *)eventPtr;
    float position[3];
    int sequence;
    if (cue->state == 2 && sCurrentGameTime - cue->startTime >= cue->delay) {
        sequence = ((int (*)(void *))findActionSequenceByName)(cue->name);
        if (sequence == 0) {
            ((void (*)(const char *, ...))Abend_Log)(lbl_803390C0, cue->name);
        } else {
            position[0] = f32Zero;
            position[1] = f32Zero;
            position[2] = f32Zero;
            ((void (*)(int, int, int, float *))applyActionSequenceState)(sequence, 1, 0, position);
        }
        cue->state = 3;
    }
}

#pragma cplusplus on
/* Virtual-dispatch thunk in vtable_Trigger_ASE slot +0x30: jumps to slot 13 at vtable +0x34 (rearmTimedEffectToReady next door). */ extern "C" void dispatchVirtual0x34OnTriggerASE(void *trigger) {
    struct Dummy {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
        virtual void f9();
        virtual void f10();
        virtual void f11();
    };
    /* Virtual-dispatch thunk: invoke the 12th virtual method (vtable +0x34). */
    ((Dummy *)trigger)->f11();
}
#pragma cplusplus reset

/* Normalizes the object's +0x4 state/active flag: any non-zero value becomes 1. */
/* Clamp a TimedEffect's state (+0x4) to TIMED_EFFECT_READY: any nonzero state becomes 1, 0 is left alone. */ void rearmTimedEffectToReady(int effect) {
    if (((int *)effect)[1] != 0) {
        ((int *)effect)[1] = 1;
    }
}


