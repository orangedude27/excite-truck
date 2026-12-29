// soundmgr.cpp — game sound manager (SoundManager, soundclass table).
// Recovered TU window 0x80207960..0x80208A18 (see docs/attribution_analysis.md):
// assert string "soundmgr.cpp", "SoundManager::*". Static-init thunk registerStaticDtorRecord55ED98
// (+ .ctors slot 0x802ED37C) remains in auto/text_80208A10_.c pending promotion.
extern void *operatorNewArray(signed long, const char *);
extern void SoundMgr_setSlotData(void *, void *, signed long);
extern void addBgObject(void *, const char *, signed long);
extern void *memset(void *, int, unsigned long);
extern char lbl_8033BEE8[];
extern char lbl_8033BDD8[];
extern char lbl_8033BDF0[];
extern float lbl_804891F8[];
extern float lbl_80489228[];
extern float lbl_80563228;
extern float lbl_8056322C;
extern unsigned long lbl_802F9E4C[];
// split_file divides it into the game's real files (file_status shows its range).
typedef struct { int a, b, c; } W3;

extern void SoundMgr_insertSoundIntoClassList(void *, void *);
extern void SoundMgr_playSound(void *, signed long, signed long);
extern signed long fn_80128668(void);
extern void* getSoundQuality(void);
extern signed long Abend_Panic(const char*, ...);
extern signed long getCameraSubject(signed long);
extern signed long getSoundClassName(signed long);
extern signed long SoundMgr_sortPositionalClasses(void *);
extern signed long fn_8020815C(void *);
extern int __cntlzw(unsigned int);

// Removed struct Data3 - it's causing register allocation issues

typedef struct SoundMgrObj {
    char pad0[0x10];
    signed long ownerIndex; /* owning object index (Camera.subject = player truck) */
    char pad14[0x30];
    signed long sndClass;   /* sound class (SndClass) */
    char pad48[0x20];
    float priorityScore;    /* priority score; higher ranks first in the class list */
} SoundMgrObj;

typedef struct SoundMgr {
    char pad0[0x8];
    signed long lastUpdateMs; /* ms of the last update pass (SoundMgr_readyForUpdate) */
    void** list;              /* +0x0C items the manager tracks */
    char pad10[0x4];
    signed long count;        /* +0x14 */
} SoundMgr;

/* The nine sound classes the manager keeps a list of, plus their count; the
 * names are the ones in its assert table (sSoundClassNames).  SoundMgr_isPositionalClass calls
 * ENGINE, TIRESQUEAL, CRASH, ENGINE_START and WIND the positional ones, and
 * SoundMgr_isUiClass singles out UI. */
enum SndClass {
    SNDCLASS_UI = 0,
    SNDCLASS_COUNTDOWN = 1,
    SNDCLASS_ENGINE_2D = 2,
    SNDCLASS_ENGINE = 3,
    SNDCLASS_TIRESQUEAL = 4,
    SNDCLASS_CRASH = 5,
    SNDCLASS_ENGINE_START = 6,
    SNDCLASS_GEARCHANGE = 7,
    SNDCLASS_WIND = 8,
    SNDCLASS_COUNT = 9
};

#pragma dont_inline on
/* SoundManager construction hook, called by the constructor between clearing the
 * manager's nine soundclass lists and allocating its "SoundManager::snd_tab" array;
 * no body in the shipped build. */
void SoundMgr_noopConstructionHook(void) {
}
#pragma dont_inline reset

/* Return nonzero only for the UI sound class; SoundMgr_playSound uses this to flag
   UI voices separately from the positional sound classes. */
/* Return 1 for the UI sound class, 0 for every other class; callers use this as the sound's UI flag. */ signed long SoundMgr_isUiClass(signed long sndClass) {
    switch (sndClass) {
    case SNDCLASS_UI:
        return 1;
    default:
        return 0;
    }
}

#pragma dont_inline on
/* Clear a sound-manager slot by zeroing both its pointer and its value word. */ void SoundMgr_clearSlot(void* slot) {
    /* Clear a two-word slot (a pointer plus a word) by zeroing both of its 32-bit halves. */
    *(signed long*)slot = 0;
    *((signed long*)slot + 1) = 0;
}
#pragma dont_inline reset

#pragma push
#pragma scheduling 603
#pragma cplusplus on
extern "C" void *fn_80207990(void *arg0, void *arg1) {
    struct Slot {
        void * volatile ptr;
        signed long value;
    };
    struct SoundObject {
        void *vtable;
        char field4;
        volatile char field5;
        char pad6[2];
        volatile signed long field8;
        void * volatile fieldC;
        signed long count;
        struct Slot slots[9];
        char cleared5C[0x30];
        signed long flag8C;
        void *callback;
        char tail94[0x84];
    };
    struct Callback {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual int f4();
    };
    struct SoundObject *object;
    struct Slot *end;
    struct Slot *slot;
    signed long i;
    signed long values[3];
    unsigned long *source;
    float *vector1;
    float *vector2;
    float zero;
    float one;
    object = (struct SoundObject *)arg0;
    object->vtable = lbl_8033BEE8;
    SoundMgr_clearSlot((void *)&object->fieldC);
    slot = &object->slots[0];
    end = &object->slots[9];
    do {
        SoundMgr_clearSlot(slot);
        slot++;
    } while (slot < end);
    SoundMgr_noopConstructionHook();
    object->fieldC = operatorNewArray(0x3C0, lbl_8033BDD8);
    object->count = 0;
    object->callback = arg1;
    memset(object->cleared5C, 0, 0x30);
    object->field5 = 0;
    vector2 = lbl_80489228;
    zero = 0.0f;
    one = 1.0f;
    (vector1 = lbl_804891F8)[1] = zero;
    vector1[0] = one;
    vector1[2] = zero;
    vector1[3] = zero;
    vector1[4] = one;
    vector1[5] = zero;
    vector1[6] = zero;
    vector1[7] = zero;
    vector1[8] = one;
    vector1[9] = zero;
    vector1[10] = zero;
    vector1[11] = zero;
    vector2[0] = zero;
    vector2[1] = zero;
    vector2[2] = zero;
    object->flag8C = 1;
    source = lbl_802F9E4C;
    values[0] = *source++;
    values[1] = *source++;
    values[2] = *source++;
    i = 0;
    do {
        SoundMgr_setSlotData(object, values, i);
        i += 1;
    } while (i < 4);
    memset(object->tail94, 0, 0x84);
    object->slots[0].ptr = object->fieldC;
    object->slots[1].ptr = object->fieldC;
    object->slots[2].ptr = object->fieldC;
    object->slots[3].ptr = object->fieldC;
    object->slots[4].ptr = object->fieldC;
    object->slots[5].ptr = object->fieldC;
    object->slots[6].ptr = object->fieldC;
    object->slots[7].ptr = object->fieldC;
    object->slots[8].ptr = object->fieldC;
    object->field8 = 0;
    ((void (*)(void *, const char *))addBgObject)(object, lbl_8033BDF0);
    object->field4 = ((struct Callback *)arg1)->f4();
    return arg0;
}
#pragma cplusplus reset
#pragma pop

extern void SoundMgr_clearLoopItems(void*);
extern void Abend_Log(const char*, ...);
extern void freeNewArrayBlock(void);
extern void removeBgObject(void*);
extern char lbl_8033BE08[];
extern char lbl_8033BEE8[];
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
/* SoundManager destructor: reset the vtable, destroy tracked items and log every leftover sound id, free the sound-id array at +0xC, call the callback's f7, deregister the object task, clear the active flag, and free the manager itself when shouldFree > 0. */ extern "C" void* SoundMgr_destroy(void* soundMgr, signed long shouldFree) {
    struct Callback {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7(); /* teardown callback stored at soundMgr + 0x90 */
    };
    signed long soundIdOffset;
    signed long index;
    void* soundIds;
    void* callback;
    if (soundMgr != 0) {
        *(void**)soundMgr = lbl_8033BEE8;
        SoundMgr_clearLoopItems(soundMgr);
        index = 0;
        soundIdOffset = 0;
        while (index < *(signed long*)((char*)soundMgr + 0x10)) {
            Abend_Log(lbl_8033BE08, *(signed long*)((char*)*(void***)((char*)soundMgr + 0xC) + soundIdOffset) + 0x37);
            soundIdOffset += 4;
            index++;
        }
        soundIds = *(void**)((char*)soundMgr + 0xC);
        if (soundIds != 0) {
            ((void (*)(void*))freeNewArrayBlock)(soundIds);
            *(void**)((char*)soundMgr + 0xC) = 0;
        }
        callback = *(void**)((char*)soundMgr + 0x90);
        *(signed long*)((char*)soundMgr + 0x10) = 0;
        if (callback != 0) ((Callback*)callback)->f7();
        removeBgObject(soundMgr);
        *(char*)((char*)soundMgr + 4) = 0;
        if (shouldFree > 0) ((void (*)(void*))fn_80128668)(soundMgr);
    }
    return soundMgr;
}
#pragma cplusplus reset
#pragma pop
/* No-op member of soundmgr.cpp.  It sits between the SoundManager destructor
 * (SoundMgr_destroy) and the small accessors of a sound object (SoundMgr_setSlotData seeds an
 * emitter slot, setSoundObjectFlag8C sets the +0x8C flag), next to two other empty stubs,
 * nullMixerDeviceNoopSlot44 and SoundMgr_unusedEmptyStub: the shipped build compiled their bodies away, so
 * each is just a return.  Nothing in the recovered code calls this one. */
/* Empty Null Mixer device method: the Null Mixer device answers voice-backend vtable slot +0x40 with this return-only stub, like the SPU layer's empty routine; nothing in this build does anything there. */ void nullMixerDeviceMethodStub(void) {
	return;
}

/* Null Mixer device method, vtable slot +0x44 (the Voice Mixer answers it with
 * voiceMixerDeviceNoopSlot44): the shipped build compiled the body away, leaving a bare return;
 * nothing in the recovered code calls it directly. */
void nullMixerDeviceNoopSlot44(void) {
}

#pragma scheduling invalid_target
#pragma push
#pragma opt_propagation off
/* Seed one 12-byte slot (at +0x5C + slot*12) of a sound object with the three words at src; the SoundManager constructor calls this for all four slots. */ void SoundMgr_setSlotData(void* object, void* src, signed long slot) {
    /* Seed one 0xC-byte slot of a sound-manager object (slots start at +0x5C)
     * with the three-word value at src; init calls this for all four slots. */
    signed long w2, w1, w0;
    signed long slotOffset = slot * 0xC;
    volatile signed long *srcWords = (volatile signed long *)src;
    w0 = srcWords[0];
    w1 = srcWords[1];
    w2 = srcWords[2];
    object = (char*)object + slotOffset;
    *(signed long*)((char*)object + 0x5C) = w0;
    *(signed long*)((char*)object + 0x60) = w1;
    *(signed long*)((char*)object + 0x64) = w2;
}
#pragma pop
/* Sets the flag at offset 0x8C of a sound object; setSoundManagerFlag8C passes the global sound manager here. */ void setSoundObjectFlag8C(void *soundObject, signed long flag) {
    struct SoundObject {
        char pad[0x8C];
        signed long flag8C;
    };
    ((struct SoundObject *)soundObject)->flag8C = flag;
}

/* The last of the three empty members of this stretch of soundmgr.cpp (see the note
 * on nullMixerDeviceMethodStub): the shipped build kept no body for it.  It sits right after the
 * setter of a sound object's +0x8C flag (setSoundObjectFlag8C) and just before the manager's
 * per-frame pass SoundMgr_refreshSounds, and nothing in the recovered code calls it. */
/* Empty Null Mixer device method: the Null Mixer device answers voice-backend vtable slot +0x40 with this return-only stub, like the SPU layer's empty routine; nothing in this build does anything there. */ void SoundMgr_unusedEmptyStub(void) {
	return;
}

void SoundMgr_removeFinishedSounds(void* arg0);
void SoundMgr_applyVoiceBudget(void *arg0);
typedef struct SlotLimits { signed long total; signed long lim[9]; signed long pad; } SlotLimits;

/* SoundManager per-frame update: run the audibility pass (refreshSingleSound) over
 * every tracked sound, flush the queued mix values (SoundMgr_sortPositionalClasses/
 * SoundMgr_applyVoiceBudget), run each sound's own update (Sound3D_update), then finish with
 * fn_8020815C/SoundMgr_removeFinishedSounds. */
void SoundMgr_refreshSounds(void *soundMgr) {
    /* The manager's view of its tracked sounds (the full object is laid out in
     * fn_80207990): +0x0C is the array of sound ids, +0x10 its count, +0x5C the
     * emitter context handed to each sound, +0x8C a flag passed through to the
     * sound's update callback. */
    struct TrackedSounds {
        char pad0[0xC];
        int *soundIds;
        signed long soundCount;
        char pad14[0x48];
        char context[0x30];
        signed long updateArg;
    };
    struct TrackedSounds *mgr = (struct TrackedSounds *)soundMgr;
    signed long index;
    signed long byteOffset;
    byteOffset = 0;
    index = 0;
    while (index < mgr->soundCount) {
        refreshSingleSound(*(int *)((char *)mgr->soundIds + byteOffset), (void *)mgr->context, mgr->updateArg);
        byteOffset += 4;
        ++index;
    }
    SoundMgr_sortPositionalClasses(soundMgr);
    SoundMgr_applyVoiceBudget(soundMgr);
    index = 0;
    byteOffset = 0;
    while (index < mgr->soundCount) {
        Sound3D_update(*(int *)((char *)mgr->soundIds + byteOffset), (void *)mgr->context, mgr->updateArg);
        byteOffset += 4;
        ++index;
    }
    fn_8020815C(soundMgr);
    SoundMgr_removeFinishedSounds(soundMgr);
}

#pragma dont_inline on
/* Whether the SoundManager may run its update this frame: only once more than 16
 * ms have gone by since its last pass.  KERNEL_GetTimeMs counts the ms since boot, and
 * the pass started here is stamped into the manager at +0x08. */
signed long SoundMgr_readyForUpdate(SoundMgr* soundMgr) {
    signed long now;

    now = KERNEL_GetTimeMs();
    if ((signed long)(now - soundMgr->lastUpdateMs) <= 0x10) {
        return 0;
    }
    soundMgr->lastUpdateMs = now;
    return 1;
}

#pragma cplusplus on
/* Per-frame SoundManager update (its first virtual method): at most once every
 * 16 ms, refresh every tracked sound and tick the mixer device at +0x90 with
 * the manager's emitter context at +0x5C. */
extern "C" void SoundMgr_update(SoundMgr *soundMgr) {
    /* The mixer device of src/game/mixer.c (its vtable is documented there and
     * in SoundMgr_playSound); only the slots this file reaches through are declared. */
    struct SoundDevice {
        virtual void close(signed long);                                   /* +0x08 */
        virtual const char *name();                                        /* +0x0C */
        virtual void *resetState();                                        /* +0x10 */
        virtual void slot14();                                             /* +0x14 */
        virtual signed long enabled();                                     /* +0x18 */
        virtual signed long createSound(signed long, signed long, signed long); /* +0x1C */
        virtual void update(void *soundContext);                           /* +0x20 */
    };
    if (SoundMgr_readyForUpdate(soundMgr) != 0) {
        SoundMgr_refreshSounds(soundMgr);
        ((struct SoundDevice *)*(void **)((char *)soundMgr + 0x90))->update((char *)soundMgr + 0x5C);
    }
}
#pragma cplusplus reset
extern void SoundMgr_refreshSounds(void*);
extern void* lbl_802F9DC8[];
extern char lbl_8033BE20[];
#pragma cplusplus on
/* SoundManager teardown helper: destroy each tracked loop item at +0x94 (count at +0x114) through its virtual f2(1), then clear every item slot and reset the count to zero. */ extern "C" void SoundMgr_clearLoopItems(void* soundMgr) {
    /* Clear/destroy all tracked item pointers at +0x94 (count at +0x114) via virtual f2(1). */
    class Item {
    public:
        virtual void f2(signed long);
    };
    void* manager; void* itemCursor; signed long itemIndex; signed long nullValue;
    nullValue = 0; itemIndex = 0; manager = soundMgr; itemCursor = manager;
    while (itemIndex < *(signed long*)(((signed char*)manager) + 0x114)) {
        void** itemSlot = (void**)((signed char*)itemCursor + 0x94);
        if (*itemSlot != 0) {
            Item* obj = (Item*)*itemSlot;
            obj->f2(1);
        }
        *itemSlot = (void*)nullValue;
        itemCursor = (void*)(((signed char*)itemCursor) + 4);
        itemIndex += 1;
    }
    *(signed long*)(((signed char*)manager) + 0x114) = 0;
}
#pragma cplusplus reset
extern void* memmove(void*, const void*, unsigned long);
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
/* Remove finished sounds from the manager's tracked-item list at +0x94
 * (count at +0x114).  Each item holds its sound object at +0xC; the object's
 * getState() reports its state, and state 3 means done, so the item is
 * deleted via release(1), the count is decremented and the remaining
 * pointers are shifted down with memmove. */
extern "C" void SoundMgr_removeFinishedSounds(void *soundMgr) {
    /* A tracked sound item: vtable slot +0x08 releases it (called with flag 1),
     * slot +0x24 reports its state, where 3 means finished. */
    struct LoopItem {
        virtual int release(int);
        virtual int f1();
        virtual int f2();
        virtual int f3();
        virtual int f4();
        virtual int f5();
        virtual int f6();
        virtual int getState();
    };
    void *mgr = soundMgr;
    void *slotCursor = mgr;
    void *nextSlot = (char *)mgr + 0x98;
    void *holeSlot = (char *)mgr + 0x94;
    signed long index = 0;
    void *item;
    void *sound;
    signed long newCount;
    while (index < *(signed long *)((char *)mgr + 0x114)) {
        item = *(void **)((char *)slotCursor + 0x94);
        sound = *(void **)((char *)item + 0xC);
        if (((LoopItem *)sound)->getState() == 3) {
            item = *(void **)((char *)slotCursor + 0x94);
            if (item != 0)
                ((LoopItem *)item)->release(1);
            newCount = *(signed long *)((char *)mgr + 0x114) - 1;
            *(signed long *)((char *)mgr + 0x114) = newCount;
            memmove(holeSlot, nextSlot, (unsigned long)(newCount - index) * 4);
        } else {
            slotCursor = (char *)slotCursor + 4;
            nextSlot = (char *)nextSlot + 4;
            holeSlot = (char *)holeSlot + 4;
            index++;
        }
    }
}

#pragma push
#pragma opt_common_subs off
/* Apply the current sound-quality tier's voice budget: for the manager's nine positional
 * slot groups (obj+0x14, nine {items,count} arrays whose items carry an active flag at
 * +0x18) count the playing items per group (only while the tier's total budget is
 * positive, and only for group 0 or when the manager's +5 flag is clear), then iteratively
 * hand the remaining budget to over-budget groups up to each group's per-group limit
 * (SlotLimits.lim in the getSoundQuality-indexed lbl_802F9DC8 table).  Finally walk the
 * groups again: the first sel[row] playing items of each group stay on (+0x48 = 0), the
 * surplus and every already-inactive item are marked for stop (+0x48 = 1). */
void SoundMgr_applyVoiceBudget(void *arg0)
{
  signed long idx = (signed long) getSoundQuality();
  signed long off = idx * 0x2c;
  signed long rem = *((signed long *) (((char *) lbl_802F9DC8) + off));
  register char *obj = (char *) arg0;
  signed long counts[9];
  memset(counts, 0, 0x24);
  signed long sel[9];
  register char *rp;
  signed long row;
  signed long j;
  signed long take;
  signed long done;
  if (0 < rem)
  {
    rp = obj;
    for (row = 0; row < 9; row++)
    {
      counts[row] = 0;
      if (((*((unsigned char *) (obj + 5))) == 0) || (row == 0))
      {
        signed long n = *((signed long *) (obj + row * 8 + 0x18));
        for (j = 0; j < n; j++)
        {
          if ((*((unsigned char *) ((*((char **) ((*((char **) (obj + row * 8 + 0x14))) + (j * 4)))) + 0x18))) != 0)
          {
            counts[row]++;
          }
        }

      }
    }

  }
  memset(sel, 0, 0x24);
  {
    do
    {
      done = 1;
      row = 0;
      while ((rem > 0) && (row < 9))
      {
        signed long c = counts[row];
        if (c)
        {
          SlotLimits *entry = (SlotLimits *) (((char *) lbl_802F9DC8) + off);
          signed long lim = entry->lim[row];
          take = (lim < rem) ? lim : rem;
          if (c > take)
          {
            done = 0;
            rem -= take;
            sel[row] += ((unsigned)take);
            counts[row] = counts[row] - sel[row];
          }
          else
          {
            sel[row] += c;
            rem -= counts[row];
            counts[row] = 0;
          }
        }
        ++row;
      }

    }
    while ((done == 0) && (rem > 0));
  }
  {
    typedef struct { char **items; signed long count; } SlotArr;
    SlotArr *slots = (SlotArr *)(obj + 0x14);
    for (row = 0; row < 9; row++)
    {
      register signed long n = slots[row].count;
      for (j = 0; ((int) j) < n; j++)
      {
        char *item = slots[row].items[j];
        if ((*((unsigned char *) (item + 0x18))) != 0)
        {
          if (sel[row] == 0)
          {
            item[0x48] = 1;
          }
          else
          {
            sel[row]--;
            item[0x48] = 0;
          }
        }
        else
        {
          item[0x48] = 1;
        }
      }

    }

  }
}
#pragma push
#pragma opt_lifetimes off
extern "C" signed long fn_8020815C(void *arg0) {
    struct Obj {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual signed long check();
    };
    register signed long offset;
    register signed long limit;
    register signed long matches;
    register signed long i;
    void *entry;
    void *owner;

    int off = (int)getSoundQuality() * 0x2C;
    limit = *(signed long *)(off + (unsigned long)lbl_802F9DC8);
    matches = 0;
    i = 0;
    offset = 0;
    while (i < *(signed long *)((char *)arg0 + 0x10)) {
        entry = *(void **)((char *)*(void ***)((char *)arg0 + 0xC) + offset);
        owner = *(void **)((char *)entry + 0xC);
        if (((Obj *)owner)->check() == 1) {
            matches++;
        }
        offset += 4;
        i++;
    }
    if (matches > limit) {
        Abend_Panic(lbl_8033BE20, matches, limit);
    }
}
#pragma pop
/* Insertion-sort comparator: ranks a positional sound ahead of another when its priorityScore is higher; same-class ENGINE/TIRESQUEAL voices owned by the camera subject (player truck) rank first. */ /* Comparator for insertion-sorting positional sounds: returns nonzero when lhs ranks ahead of rhs by priority score (priorityScore). ENGINE/TIRESQUEAL voices of the same class owned by the camera's subject (the player's truck) are ranked first. */ extern "C" signed long SoundMgr_comparePriority(SoundMgrObj* lhsObj, SoundMgrObj* rhsObj) {
    float rhsScore = rhsObj->priorityScore;
    float lhsScore = lhsObj->priorityScore;
    unsigned long lhsHigherScore = lhsScore > rhsScore;
    signed long sndClass = lhsObj->sndClass;

    if (sndClass == rhsObj->sndClass && (unsigned long)(sndClass - 3) <= 1) {
        signed long subjectIdx = getCameraSubject(0);
        signed long rhsOwnedBySubject = subjectIdx == rhsObj->ownerIndex;
        return subjectIdx == lhsObj->ownerIndex || (!rhsOwnedBySubject && lhsHigherScore);
    }
    return lhsHigherScore;
}

#pragma push
#pragma inline_depth(0)
/* Insertion-sort one sound class's object list (items at +0, count at +4) in place by SoundMgr_comparePriority; soundMgr is unused here. */ extern "C" void SoundMgr_sortClassList(void *soundMgr, void *classList) {
    register signed long slotByteOffset;
    register signed long *nextItemPtr;
    register signed long *insertSlot;
    register signed long itemCount;
    register signed long *items;
    register signed long itemIndex;
    register signed long itemValue;
    register signed long shiftIndex;

    /* Insertion-sort a sound class's object list (classList: items pointer at +0,
     * count at +4) in place, ranking each item with SoundMgr_comparePriority.  soundMgr is
     * passed by the caller but unused here. */
    items = *(signed long **)classList;
    itemIndex = 1;
    itemCount = *(signed long *)((char *)classList + 4);
    slotByteOffset = 4;
    nextItemPtr = (signed long *)((char *)items + 4);

    goto outer_check;
outer:
    itemValue = *nextItemPtr;
    shiftIndex = itemIndex;
    insertSlot = (signed long *)((unsigned long)items + (unsigned long)slotByteOffset);
    while (shiftIndex > 0 && SoundMgr_comparePriority((SoundMgrObj *)itemValue, (SoundMgrObj *)insertSlot[-1]) != 0) {
        *insertSlot = insertSlot[-1];
        shiftIndex--;
        insertSlot--;
    }
    items[shiftIndex] = itemValue;
    nextItemPtr++;
    itemIndex++;
    slotByteOffset += 4;
outer_check:
    if (itemIndex < itemCount)
        goto outer;
}
#pragma pop
extern char lbl_8033BE50[];
extern char lbl_8033BE70[];

/* One sound class in the manager's list table: nine of these at +0x14, one per
 * SndClass, all pointing into the single array at +0x0C whose size is +0x10
 * (SoundMgr_insertSoundIntoClassList inserts into them and shifts the later ones, SoundMgr_removeSound removes). */
typedef struct SndClassList {
    SoundMgrObj *items;     /* the class's objects, in the shared array */
    signed long count;
} SndClassList;

/* Abend_Panic (abend.c) reports through the format and then ends the program. */
#define SNDMGR_INVALID_SOUNDCLASS_FMT lbl_8033BE50   /* "%s/%d: Invalid soundclass! (%s)" */
#define SNDMGR_FILE                   lbl_8033BE70   /* "soundmgr.cpp" */
#define SNDMGR_LINE_INVALID_SOUNDCLASS 0x265         /* its line in soundmgr.cpp */

#pragma cplusplus reset
#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline on
/* Re-sort the five positional soundclass lists in place by priority; 2D classes keep their order and an invalid class panics. */ /* Re-sort the five positional soundclass lists in place by priority (engine, tyre squeal, crash, engine start, wind); the 2D classes are left alone and an out-of-range class aborts with a fatal report. */ signed long SoundMgr_sortPositionalClasses(void *soundMgr) {
    /* Re-sort the object list of every positional sound class - engine, tyre
     * squeal, crash, engine start and wind, the ones SoundMgr_isPositionalClass says may be
     * voiced in 3D - so the ones the comparator ranks highest come first; the
     * 2D classes (UI, countdown, 2D engine, gear change) keep their order.  A
     * class outside the manager's nine is fatal: its name, the file and this
     * line are reported and the program ends. */
    register SndClassList *classList;
    register signed long sndClass;

    sndClass = 0;
    classList = (SndClassList *)((char *)soundMgr + 0x14);
    do {
        switch (sndClass) {
        case SNDCLASS_UI:
        case SNDCLASS_COUNTDOWN:
        case SNDCLASS_ENGINE_2D:
        case SNDCLASS_GEARCHANGE:
            break;
        case SNDCLASS_ENGINE:
        case SNDCLASS_TIRESQUEAL:
        case SNDCLASS_CRASH:
        case SNDCLASS_ENGINE_START:
        case SNDCLASS_WIND:
            SoundMgr_sortClassList(soundMgr, classList);
            break;
        default:
            Abend_Panic(SNDMGR_INVALID_SOUNDCLASS_FMT, SNDMGR_FILE,
                        SNDMGR_LINE_INVALID_SOUNDCLASS, getSoundClassName(sndClass));
            break;
        }
        sndClass++;
        classList++;
    } while (sndClass < SNDCLASS_COUNT);
}
#pragma pop

#pragma pop
/* SoundManager list-change hook.  SoundMgr_insertSoundIntoClassList calls this right after inserting a
 * sound object into its soundclass list, alongside bumping the list count; the
 * constructor hook SoundMgr_noopConstructionHook is the same kind of callback.  The shipped build
 * has no body for either: whatever they did was compiled out, leaving an empty
 * function the call still reaches. */
#pragma dont_inline on
/* No-op sound-object insert hook: SoundMgr_insertSoundIntoClassList calls this after adding an object to its class list; the body was compiled out. */ extern "C" void SoundMgr_noopInsertHook(void) {
	return;
}
#pragma dont_inline reset

#pragma push
#pragma opt_common_subs off
void SoundMgr_insertSoundIntoClassList(void *arg0, void *arg1)
{
    typedef struct { int *ptr; int count; } Ent;
    typedef struct { char pad0[0xc]; int *base; int total; Ent ents[9]; } Hdr;
    int idx = *(int *)((char *)arg1 + 0x44);
    Hdr *h = (Hdr *)arg0;
    Ent *ent = &h->ents[idx];
    int off = idx * 8;
    int *p = ent->ptr;
    int i;
    memmove(p + 1, p, (h->total - (p - h->base)) * 4);
    for (i = idx + 1; i < 9; i++) {
        h->ents[i].ptr++;
    }
    *(void **)ent->ptr = arg1;
    ((signed long *)((char *)h + off))[6]++;
    h->total++;
    ((void (*)(void *))SoundMgr_noopInsertHook)(h);
}
#pragma pop

/* Trampoline for the sound-object insert helper: tail-calls SoundMgr_insertSoundIntoClassList
 * (which inserts a sound object into its class list) with no adaptation. */
#pragma force_active on
/* Trampoline used by initSoundObject: tail-calls SoundMgr_insertSoundIntoClassList with no adaptation. */ extern "C" void SoundMgr_insertSoundStub(void) {
	((void (*)(void))SoundMgr_insertSoundIntoClassList)();
}
#pragma force_active reset
/* Trampoline for the sound-play helper: tail-calls SoundMgr_playSound (which plays a
 * sound on the manager's device) with no adaptation. */
/* Trampoline used by initSoundObject: tail-calls SoundMgr_playSound with no adaptation. */ extern "C" void SoundMgr_playSoundStub2(void) {
	((void (*)(void))SoundMgr_playSound)();
}

/* Second trampoline for the sound-play helper SoundMgr_playSound (plays a sound on the
 * manager's device and hands back the created sound): tail-calls it with no
 * adaptation.  The sound-object initializer initSound3D in text_802062E8.cpp
 * calls this stub and keeps the returned handle at object+0xC; SoundMgr_playSoundStub2 is
 * the identical stub the other initializer uses. */
/* Trampoline used by initSoundObject: tail-calls SoundMgr_playSound with no adaptation. */ extern "C" void SoundMgr_playSoundStub(void) {
	((void (*)(void))SoundMgr_playSound)();
}

#pragma push
#pragma cplusplus on
/* Releases the sound voice in arg1 via virtual slot 1; the sound-manager pointer in arg0 is unused. */ extern "C" void Sound_releaseVoice(void* soundMgr, void* sound) {
    /* Release a sound voice during cleanup: invoke virtual slot 1 (+0xC) on the
       voice object in arg1; the sound-manager pointer in arg0 is unused. */
    struct Obj {
        virtual void v0();
        virtual void v1();
    };
    ((Obj*)sound)->v1();
}
#pragma cplusplus reset
#pragma pop
#pragma push
#pragma cplusplus on
extern "C" void SoundMgr_deleteObject(void* self) {
    class SoundObj {
    public:
        virtual void destroy(int);
    };
    /* Null-safe deleting destructor: if a sound object exists, call its virtual
       destroy with flag 1 (tear it down and free its storage). */
    if (self == 0) {
        return;
    }
    ((SoundObj*)self)->destroy(1);
}
/* CodeWarrior deleting-destructor helper: frees the object with operator delete (fn_80128668) when deleteFlag > 0, then returns it. */ /* CodeWarrior deleting-destructor helper: when deleteFlag > 0, free a non-null object via operator delete (fn_80128668), then return the object. */ extern "C" signed long freeObjectIfMarkedForDeletion(signed long object, signed long deleteFlag) {
    if ((object != 0) && (deleteFlag > 0)) {
        fn_80128668();
    }
    return object;
}
#pragma pop
/* Trampoline for the sound-object registration helper: forwards the manager and the
 * sound object to SoundMgr_insertSoundIntoClassList unchanged. */
extern "C" void SoundMgr_registerSoundStub(void *soundMgr, void *soundObject) {
    SoundMgr_insertSoundIntoClassList(soundMgr, soundObject);
}

/* Return nonzero for the sound classes that may be voiced in 3D: engine,
   tyre squeal, crash, engine start and wind. */
extern "C" signed long SoundMgr_isPositionalClass(void* soundMgr, signed long sndClass) {
    switch (sndClass) {
        case SNDCLASS_ENGINE:
        case SNDCLASS_TIRESQUEAL:
        case SNDCLASS_CRASH:
        case SNDCLASS_ENGINE_START:
        case SNDCLASS_WIND:
            return 1;
        default:
            return 0;
    }
}

extern char sSoundMgrRemoveNotFoundMsg[];
#pragma push
#pragma opt_common_subs off
/* Remove one sound from the manager: find its pointer in its class list
   (panic if it is not there), compact the flat entry array after it and
   shift every later class list's start down by one entry. */
extern "C" void SoundMgr_removeSound(void* soundMgr, void* sound) {
    typedef struct { int *ptr; int count; } ClassList;
    typedef struct { char pad0[0xc]; int *base; int total; ClassList lists[9]; } Header;
    Header *header = (Header*)soundMgr;
    int classIndex = *(int*)((char*)sound + 0x44);
    int listOff = classIndex * 8;
    int *found = 0;
    int i;
    int j;
    for (i = 0; i < header->lists[classIndex].count; i++) {
        if ((void*)header->lists[classIndex].ptr[i] == sound) {
            found = &((ClassList*)((char*)&header->lists[0] + listOff))->ptr[i];
            break;
        }
    }
    if (found != 0) {
        ClassList *slot = (ClassList*)((char*)&header->lists[0] + listOff);
        header->total -= 1;
        slot->count -= 1;
        memmove(found, found + 1, (header->total - (found - header->base)) * 4);
        for (j = classIndex + 1; j < 9; j++) {
            header->lists[j].ptr--;
        }
    } else {
        Abend_Panic(sSoundMgrRemoveNotFoundMsg, (char*)sound + 0x37);
    }
}
#pragma pop
/* The sound device (mixer) this manager plays on lives at +0x90: it is the
 * object fn_80207990 was handed, one of the devices of the mixer list
 * (src/game/mixer.c).  Its vtable is +0x08 destroy, +0x0C getName,
 * +0x10 resetState, +0x14 slot14, +0x18 isEnabled, +0x1C createSound.
 * resetState clears the device's shared sound state and hands it back;
 * SoundMgr_playSound reads it to decide how the new sound is to be voiced: */
struct SoundDevState {
    unsigned char active; /* +0x00 device already holds a live sound */
    signed long allow3D;  /* +0x04 positional classes may ask for a 3D voice */
    signed long allow2D;  /* +0x08 otherwise a 2D voice, else the plain one */
};

/* 3rd argument of the device's createSound: 0 asks for a 3D voice (the
 * manager's own message says so), 1 is what it retries with when that
 * fails, 2 is the voice used for sounds that need no positioning. */
enum SoundVoice { SOUND_VOICE_3D = 0, SOUND_VOICE_2D = 1, SOUND_VOICE_PLAIN = 2 };

extern char lbl_8033BEB0[];
#define STR_CREATE_3D_FAILED lbl_8033BEB0 /* "Creating 3d sound failed.  Supposed to be impossible." */

#pragma push
#pragma cplusplus on
#pragma inline_depth(0)
/* Play a sound on the manager's device: prefer a 3D voice for positional classes
 * the device allows, a 2D voice where supported, else a plain voice; retry as 2D
 * if 3D creation fails, and fall back to plain when the device is already active
 * and the class is not positional. */
extern "C" void SoundMgr_playSound(void *soundMgr, signed long soundName, signed long sndClass) {
    struct SoundDevice {
        virtual void destroy();
        virtual void getName();
        virtual struct SoundDevState *resetState();
        virtual void slot14();
        virtual void isEnabled();
        virtual signed long createSound(signed long, signed long, signed long);
    };
    /* Ask the device that resetState() returns how the new sound may be voiced:
       a positional class gets a 3D voice where the device allows it, else a 2D
       voice where supported, else the plain voice; a device that already holds a
       sound only takes a non-positional one, on the plain voice.  A failed 3D
       create is logged and retried as 2D. */
    signed long positional = SoundMgr_isPositionalClass(soundMgr, sndClass);
    signed long uiFlag = SoundMgr_isUiClass(sndClass);
    struct SoundDevState *state = (*(struct SoundDevice **)((char *)soundMgr + 0x90))->resetState();
    unsigned char active = state->active;
    signed long voice;
    signed long sound;
    if (active == 0 || positional != 0) {
        if (state->allow3D != 0 && positional != 0) {
            voice = SOUND_VOICE_3D;
        } else {
            voice = SOUND_VOICE_PLAIN;
            if (state->allow2D != 0) {
                voice = SOUND_VOICE_2D;
            }
        }
        sound = (*(struct SoundDevice **)((char *)soundMgr + 0x90))->createSound(soundName, voice, uiFlag);
        if (voice == SOUND_VOICE_3D && sound == 0) {
            Abend_Log(STR_CREATE_3D_FAILED);
            (*(struct SoundDevice **)((char *)soundMgr + 0x90))->createSound(soundName, SOUND_VOICE_2D, uiFlag);
        }
    } else {
        (*(struct SoundDevice **)((char *)soundMgr + 0x90))->createSound(soundName, SOUND_VOICE_PLAIN, uiFlag);
    }
}
#pragma pop
