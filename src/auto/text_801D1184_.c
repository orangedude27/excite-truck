// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#pragma small_data off
extern char carelmgrNameStr[];
extern char carelmgrVtable[];
#pragma small_data on
extern void *gCarTable[];
extern const float lbl_80562A48;
extern void fn_801819A0(void *, void *, void *, float, float, float);

#pragma scheduling invalid_target
/* Allocate a 4-byte "carelmgr" object and install its vtable on success. */
void createCarelmgr(void) {
    extern void *operatorNew(int, const char *);
    extern void constructAudioListener(void);
    void *object;
    object = operatorNew(4, (const char *)&carelmgrNameStr[0]);
    if (object != 0) {
        constructAudioListener();
        *(void **)object = &carelmgrVtable[0];
    }
}
/* Tail-call trampoline into fillCarEntry. */
/* Tail-call trampoline into fillCarEntry. */ void fillCarEntryThunk(void) {
    fillCarEntry();
}

#pragma scheduling on
/* Fill one 0x34-byte entry from gCarTable[carIndex]: scaled 6-float bundle via fn_801819A0 plus the source float at +0x390. */ int fillCarEntry(void *entry, int carIndex) {
    /* Fill one 0x34-byte entry of carEntryArray from the object pointed to by
     * gCarTable[index]: build the entry's embedded 6-float bundle with
     * fn_801819A0 using a 1.25x-scaled value (lbl_80562A48) and two more floats
     * from the source, then copy the float at source+0x390 into the entry's +0x30. */
    char *source = (char *)gCarTable[carIndex];
    char *fields = source + 0x32c;
    fn_801819A0((char *)entry + 4, fields, source, lbl_80562A48 * *(float *)(source + 0x2dc), *(float *)(source + 0x2e4), *(float *)(source + 0x2e8));
    *(float *)((char *)entry + 0x30) = *(float *)(fields + 0x64);
}
extern void *operatorNew(int, const char *);
extern void constructAudioListener(void);
extern void *gCarTable[];
extern void fn_801819A0(void *, void *, void *, float, float, float);
extern float sZeroFloatValue;
/* Sets the first float field of an entry to sZeroFloatValue (0.0f). */
/* Reset a car entry's first float field to the shared zero constant (0.0f). */ void zeroCarEntryValue(float *entry) {
    *entry = sZeroFloatValue;
}

#pragma scheduling invalid_target
/* Evaluate one car's engine-sound curve for its live speed factor and store the result
 * in entry[0].  entry is the 0x34-byte per-car curve table filled by fillCarEntry and
 * read by initCarEngineSound: above the entry[11] threshold the value is
 * entry[3] + entry[2]*f + entry[1]*f^2, with entry[8] the start of the excess-speed
 * range, entry[9] its gain and entry[10] the floor; below it the value is
 * entry[6] + entry[5]*f + entry[4]*f^2.  entry[7]*f is subtracted from either and the
 * car's gain (gCarTable[carIndex]+0x25f4) scales the result. */
void updateCarEngineSoundEntry(float *entry, int carIndex) {
    char *car = (char *)gCarTable[carIndex];
    float speedFactor = *(float *)(car + 0x25d0);
    float volumeScale = *(float *)(car + 0x25f4);
    float level;
    if (speedFactor > entry[11]) {
        float low = sZeroFloatValue;
        float speedOffset = speedFactor - entry[8];
        if (low > speedOffset) {
            low = low;
        } else {
            low = speedOffset;
        }
        {
            float speedFactorSq = speedFactor * speedFactor;
            float curveValue = (entry[3] + ((entry[2] * speedFactor) + (entry[1] * speedFactorSq))) - (entry[9] * low);
            level = entry[10];
            if (level > curveValue) {
                level = level;
            } else {
                level = curveValue;
            }
        }
    } else {
        float speedFactorSq = speedFactor * speedFactor;
        level = entry[6] + ((entry[5] * speedFactor) + (entry[4] * speedFactorSq));
    }
    entry[0] = volumeScale * level - speedFactor * entry[7];
}
#pragma scheduling on
void destroyAudioListener(void*, unsigned int);
void fn_80128668(void*);
/* Destructor for nw4hbm::snd::MemorySoundArchive: runs base destruction with
 * shouldDelete=0, then if requested frees this object. Returns this. */
long __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_801D130C(long self, long shouldDelete) {
    if (self != 0) {
        destroyAudioListener((void *)self, 0);
        if (shouldDelete > 0) {
            fn_80128668((void *)self);
        }
    }
    return self;
}

extern int carEntryArray;
extern int freeNewArrayBlock(int);
/* Frees the carEntryArray array buffer (allocated with 0x10-byte header) and clears the pointer. */
/* Free the carEntryArray block (skipping its 0x10-byte header) and clear the pointer. */ void freeCarEntries(void) {
    if (carEntryArray != 0) {
        freeNewArrayBlock(carEntryArray - 0x10);
    }
    carEntryArray = 0;
}

/* No-op stub. */
/* Empty placeholder in the car-entries module; no callers found. */ void noopCarEntriesStub(void) {

}

extern int activeCarCount;
extern char lbl_8055ABD0;
void updateCarEngineSoundEntry(float*, int);
void *operatorNewArray(int, void*);
void* constructNewArray(void (*)(void*), int, int, int);
void initCarEntry(void*);
extern void *operatorNewArray();
extern void *constructNewArray();
#pragma inline_depth(0)
/* Call updateCarEngineSoundEntry for each 0x34-byte entry in the carEntryArray array
 * (count activeCarCount). */
/* Run updateCarEngineSoundEntry over every active car's 0x34-byte engine-sound entry (carEntryArray, count activeCarCount). */ /* Call updateCarEngineSoundEntry for each 0x34-byte car sound entry (count activeCarCount). */ void updateEngineSoundEntries(void) {
    int entryOffset = 0;
    int index = 0;
    while (index < activeCarCount) {
        updateCarEngineSoundEntry((float *)(carEntryArray + entryOffset), index);
        entryOffset += 0x34;
        index++;
    }
}
/* Iterates over the array at carEntryArray (0x34 bytes per element, count activeCarCount)
 * and calls zeroCarEntryValue to reset each element's first float. */
/* Zero the first float of every per-car entry in carEntryArray (activeCarCount entries). */ void resetCarEntries(void) {
    int entryOffset = 0;
    int index = 0;
    while (index < activeCarCount) {
        ((void (*)(float *, int))zeroCarEntryValue)((float *)(carEntryArray + entryOffset), index);
        entryOffset += 0x34;
        index++;
    }
}
/* Iterator callback: fill the carEntryArray entry for carIndex via the fillCarEntryThunk trampoline. */ void fillCarEntryCallback(void *unused, int entryIndex) {
#define sEntries carEntryArray
#define processEntry fillCarEntryThunk
    /* Process the 0x34-byte entry at entryIndex in the entry array through the
       per-entry trampoline (which tail-calls into fillCarEntry). */
    ((void (*)(int))processEntry)(sEntries + entryIndex * 0x34);
#undef processEntry
#undef sEntries
}

/* Allocates and initializes the carEntryArray array with activeCarCount entries of 0x34 bytes,
 * using initCarEntry to initialize each element. */
/* Allocates activeCarCount 0x34-byte car entries and initializes each via initCarEntry. */ void allocateCarEntryArray(void) {
    int count = activeCarCount;
    int buffer = (int)operatorNewArray(count * 0x34 + 0x10, &lbl_8055ABD0);
    carEntryArray = ((int (*)(int, void *, int, int, int))constructNewArray)(buffer, initCarEntry, 0, 0x34, count);
}

// Zeroes the eight float fields of one 0x34-byte entry (element-init callback).
/* Zero the eight float fields (0x8..0x20) of one 0x34-byte car entry; element-init callback for allocateCarEntryArray. */ void initCarEntry(void* entry) {
    float zero = sZeroFloatValue;
    *(float*)((char*)entry+0x18)=zero; *(float*)((char*)entry+0x14)=zero;
    *(float*)((char*)entry+0x10)=zero; *(float*)((char*)entry+0xc)=zero;
    *(float*)((char*)entry+8)=zero; *(float*)((char*)entry+4)=zero;
    *(float*)((char*)entry+0x1c)=zero; *(float*)((char*)entry+0x20)=zero;
}

extern void *gCarTable[];
extern float sZeroFloatValue;
extern void fn_801819A0(void *, void *, void *, float, float, float);
