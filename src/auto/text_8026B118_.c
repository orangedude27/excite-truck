#include "types.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *createSoundObject(int, int);
extern float sFeedbackSfxVolume;
extern void loadJumpCamCircles(void);
extern void LoadFloatOption(int, void *, float *);
extern void createFeedbackSound(void **, void *);
extern unsigned char lbl_80346988[];
/* JumpCam config table at lbl_80346988: a = UI/format strings; b = "effects_volume" key; c = "heart.sfx" key; d = "whosh.sfx" key. */
typedef struct { unsigned char a[0xA0]; unsigned char b[0x10]; unsigned char c[0xC]; unsigned char d[1]; } T8026B644;
extern int lbl_8055F4D0, lbl_8055F4CC, jumpCamCircleCount;
extern float lbl_80563D68;
extern float lbl_80563D6C, lbl_80563D70, lbl_80563D74, sCurrentGameTime;
extern unsigned char jumpCamSlotStates[];
extern void *getRegisteredObject(void);
extern int getActiveRacerCount(void);
extern void setAudioActive(int);
extern void pauseSoundManager(void);
extern void resumeSoundManager(void);
extern void splitScreenNoop(int, int);
extern void setGameFlowState(int);
extern float QueryGroundHeightAtXZ(void *, float, float);
extern int sKeyCirclePoint, sKeyCircleRadius;
extern unsigned char jumpCamCircles[];
extern void requestCameraMode(int, int, int);
/* No-op per-entry constructor callback for the fixed-size object pool built by initArenaEventPool. */
/* No-op per-entry constructor callback for the fixed-size object pool built by initArenaEventPool; this build leaves each slot empty. */ void arenaEventSlotCtor(void) {}

extern int lbl_8055F4D0, lbl_8055F4CC;
#pragma dont_inline on
/* Get a sound object by id (via createSoundObject) into *outObj and, if found, set
 * its float at +0x8 to sFeedbackSfxVolume (marking +0x4D when it changes). */
/* Create the feedback SFX with this id via createSoundObject into *outObj; if its volume field (+8 float) differs from sFeedbackSfxVolume, raise the changed flag (+0x4D) and update the field. */ void createFeedbackSound(void **outObj, void *soundId) {
    void *obj = createSoundObject((int)soundId, 0);
    float value;
    *outObj = obj;
    if (obj != 0) {
        value = sFeedbackSfxVolume;
        if (value != *(float *)((unsigned char *)obj + 8)) {
            *((unsigned char *)obj + 0x4D) = 1;
            *(float *)((unsigned char *)obj + 8) = value;
        }
    }
}
#pragma push
#pragma cplusplus on
#pragma scheduling invalid_target
/* System::deleteThreads helper: deletes the owned thread object stored in the given slot (virtual destroy with deleting flag 1) and clears the slot. (rename_symbol unavailable for mangled symbol) */
extern "C" void deleteThreads__6SystemFv_8026B178(void *threadSlot) {
    class ThreadObject {
    public:
        virtual void destroy(int);
    };
    ThreadObject *thread = *(ThreadObject **)threadSlot;
    if (thread) {
        if (thread)
            thread->destroy(1);
        *(ThreadObject **)threadSlot = 0;
    }
}
#pragma cplusplus reset
#pragma pop

#pragma cplusplus on
#pragma scheduling invalid_target
/* Append one JumpCam trigger circle to the table (12-byte entries: a 2-float centre
 * point then the radius) from the value-file entry's "pt" and "rad" values. */
extern "C" void addJumpCamCircle(void *entryObject) {
    class Entry {
    public:
        virtual void v00();
        virtual void v04();
        virtual void v08();
        virtual void v0C();
        virtual void v10();
        virtual void v14();
        virtual void v18();
        virtual void v1C();
        virtual float getFloat(unsigned int key, float defaultValue);
        virtual void v2C();
        virtual void v30();
        virtual void v34();
        virtual void v38();
        virtual unsigned long long getPair(unsigned int key);
    };
    union Pair {
        unsigned long long bits;
        float values[2];
    } point;
    float *circle = (float *)(jumpCamCircles + jumpCamCircleCount * 0xC);
    Entry *entry = (Entry *)entryObject;

    point.bits = entry->getPair((unsigned int)&sKeyCirclePoint);
    circle[0] = point.values[0];
    circle[1] = point.values[1];
    circle[2] = entry->getFloat((unsigned int)&sKeyCircleRadius, lbl_80563D68);
}
#pragma scheduling on
#pragma cplusplus reset
extern int *getRaceStateBlock(void);
extern void *getContestSlotEntry(int);
extern void *gameStrcat(char *, const char *);
extern int isResourceRegistered(char *);
extern void *getValueFile(char *);
extern void releaseValueFile(void *);
extern int Abend_Log(const char *, ...);
extern char *strchr(const char *, int);
extern char *strncpy(char *, const char *, unsigned int);
extern int stricmp(const char *, const char *);
extern char s_valExtension, s_jumpEntryName;
#pragma push
#pragma cplusplus on
extern "C" void loadJumpCamCircles(void) {
/* Load the JumpCam trigger circles listed in the "jump_file" value file for the current contest slot. */
#pragma pool_data on
    static char sJumpFile[] = "jump_file";
    static char sErrOpen[] = "JumpCam: Could not open jump file %s!";
    static char sLoaded[] = "JumpCam: Loaded %d jumps from file %s";
    static char sNoFile[] = "JumpCam: no jumps file";
    class FileName {
    public:
        virtual void v00();
        virtual void v04();
        virtual void v08();
        virtual void v0C();
        virtual char *getFileName(const char *, int);
    };
    class Iterator {
    public:
        virtual void v00();
        virtual void *next(int);
    };
    class Entry {
    public:
        virtual const char *getName();
    };
    char name[12];
    register int zeroOrHandle = 0;
    void *slot;
    FileName *nameObj;
    register Iterator *it;
    register int index;
    register Entry *entry;
    char *dot;
    jumpCamCircleCount = zeroOrHandle;
    slot = getContestSlotEntry(*getRaceStateBlock());
    nameObj = *(FileName **)((char *)slot + 0x20);
    dot = nameObj->getFileName(sJumpFile, 0);
    if (dot != 0) {
        strncpy(name, dot, 11);
        dot = strchr(name, '.');
        if (dot) *dot = zeroOrHandle;
        gameStrcat(name, (const char *)&s_valExtension);
        if (!isResourceRegistered(name)) {
            Abend_Log(sErrOpen, name);
            return;
        }
        zeroOrHandle = (int)getValueFile(name);
        it = (Iterator *)zeroOrHandle;
        index = 0;
        do {
            entry = (Entry *)it->next(index++);
            if (entry && stricmp(entry->getName(), (const char *)&s_jumpEntryName) == 0) {
                addJumpCamCircle(entry);
                jumpCamCircleCount++;
            }
        } while (entry);
        releaseValueFile(it);
        Abend_Log(sLoaded, jumpCamCircleCount, name);
        return;
    }
    Abend_Log(sNoFile);
#pragma pool_data reset
}

#pragma cplusplus reset
#pragma processor 750
#pragma push
#pragma opt_common_subs off
/* Update one JumpCam slot: toggle or refresh it from the shared per-player table when JumpCam mode is active, otherwise detect the player's circle and enable the slot when close enough to the centre. */ void updateJumpCamSlot(int arg0) {
    /* JumpCam per-slot update.  When the JumpCam mode is active (getActiveRacerCount()==1)
     * and the local player is in JumpCam state (truck +0x1F0 == 0x50), refresh
     * this slot's state from the shared per-player table jumpCamSlotStates (eight
     * 16-byte entries).  If the slot is already on, either turn it off when the
     * truck has changed state enough or the slot's timer has expired, or refresh
     * its sound/visual state; if it is off, look up the player's current position
     * in the circle table jumpCamCircles to record which circle they are in, and
     * turn the slot on when the player is in a valid circle and close enough to
     * the centre to trigger the "whosh" sound. */
    struct Ent { unsigned char on; unsigned char pad[3]; float t; float v; int idx; };
    float t = sCurrentGameTime;
    unsigned char *p = (unsigned char *)getRegisteredObject();
    if (getActiveRacerCount() == 1 && *(int *)(p + 0x1F0) == 0x50) {
        int off = arg0 << 4;
        struct Ent *e = (struct Ent *)((char *)jumpCamSlotStates + off);
        if (e->on != 0) {
            if ((*(int *)(p + 0x2620) >= 2 && t - e->t > lbl_80563D68) ||
                t - ((struct Ent *)((char *)jumpCamSlotStates + off))->t > lbl_80563D6C) {
                unsigned char *o;
                e->on = 0;
                o = (unsigned char *)lbl_8055F4D0;
                if (o != 0) {
                    o[0x4A] = 1;
                    o[0x4C] = 0;
                }
            } else {
                unsigned char *o;
                setAudioActive(1);
                pauseSoundManager();
                o = (unsigned char *)lbl_8055F4D0;
                if (o != 0) {
                    o[0x4A] = 0;
                    o[0x4B] = 1;
                    o[0x49] = 1;
                }
                splitScreenNoop(0, 1);
                setGameFlowState(2);
                ((struct Ent *)((char *)jumpCamSlotStates + off))->v = lbl_80563D70;
            }
        } else {
            float pos[2];
            float d[2];
            float *tab = (float *)jumpCamCircles;
            int found = 0;
            int j = 0;
            pos[0] = *(float *)(p + 0x60);
            pos[1] = *(float *)(p + 0x68);
            while (j < jumpCamCircleCount && found == 0) {
                float dx;
                float dz;
                float r;
                float r2;
                dz = pos[1] - tab[1];
                r = tab[2];
                dx = pos[0] - tab[0];
                d[0] = dx;
                d[1] = dz;
                r2 = r * r;
                if (d[0] * d[0] + d[1] * d[1] < r2) {
                    e->idx = j;
                    found = 1;
                    e->t = t;
                }
                tab += 3;
                j++;
            }
            if (t - ((struct Ent *)((char *)jumpCamSlotStates + off))->t < lbl_80563D68 && *(int *)(p + 0x2620) == 0) {
                if (*(float *)(p + 0x64) - QueryGroundHeightAtXZ(p + 0x6C, *(float *)(p + 0x60), *(float *)(p + 0x68)) > lbl_80563D68) {
                    unsigned char *o;
                    e->on = 1;
                    o = (unsigned char *)lbl_8055F4CC;
                    if (o != 0) {
                        o[0x49] = 1;
                        o[0x4B] = 0;
                        o[0x4A] = 0;
                    }
                }
            } else {
                splitScreenNoop(-1, 0);
                resumeSoundManager();
                setGameFlowState(1);
                setAudioActive(0);
                ((struct Ent *)((char *)jumpCamSlotStates + off))->v = lbl_80563D74;
            }
        }
    }
}
#pragma pop

#pragma cplusplus reset
#pragma pop

/* Load the feedback-SFX value file, read the effects-volume option and create the two feedback sounds. */ void loadFeedbackSfx(void) {
#define heartSfx lbl_8055F4D0
#define whoshSfx lbl_8055F4CC
    /* Load the feedback-SFX value file, read the effects-volume option and load the two feedback SFX. */
    T8026B644 *cfg = (T8026B644 *)lbl_80346988;
    loadJumpCamCircles();
    LoadFloatOption(4, cfg->b, &sFeedbackSfxVolume);
    createFeedbackSound((void **)&heartSfx, cfg->c);
    createFeedbackSound((void **)&whoshSfx, cfg->d);
#undef heartSfx
#undef whoshSfx
}
/* Tear down the feedback SFX loaded by loadFeedbackSfx: reset the jump-cam circle count and destroy the whosh/heart sound objects. */ void shutdownFeedbackSfx(void) {
    /* Tear down the thread lists: reset the active slot count and delete both thread groups. */
    jumpCamCircleCount = 0;
    deleteThreads__6SystemFv_8026B178(&lbl_8055F4CC);
    deleteThreads__6SystemFv_8026B178(&lbl_8055F4D0);
}

extern unsigned char jumpCamSlotStates[];
extern int jumpCamCircleCount;
extern int lbl_8055F4CC, lbl_8055F4D0;
extern void *memset(void *, int, unsigned int);
extern int getDeitySlotCount(void);
extern void updateJumpCamSlot(int);
extern void deleteThreads__6SystemFv_8026B178(void *);
#pragma scheduling invalid_target
/* Clear the per-player jump-cam slot state table (eight 16-byte entries in jumpCamSlotStates). */ void resetAllJumpCamSlots(void) {
    /* Clear the per-player state table (jumpCamSlotStates): eight 16-byte entries. */
    void *table = jumpCamSlotStates;
    memset(table, 0, 0x80);
}
#pragma scheduling on
/* Refresh every JumpCam slot for the current player count when the circle table is non-empty. */
void updateAllJumpCamSlots(void) {
    int slot;
    if (jumpCamCircleCount > 0) {
        for (slot = 0; slot < getDeitySlotCount(); slot++) {
            updateJumpCamSlot(slot);
        }
    }
}

/* If slot slotIndex is active (its 'on' byte set), copy that slot's float value
 * (Ent.v at +8) into *outValue and return 1; otherwise return 0. */
/* If jump-cam slot slotIndex is active, copy its float value (slot+8) into *outValue and return 1; else return 0. */ int getJumpCamSlotValue(int slotIndex, float *outValue) {
    int offset = slotIndex << 4;
    volatile unsigned char *table = jumpCamSlotStates;
    if (table[offset] != 0) {
        *outValue = *(float *)(table + offset + 8);
        return 1;
    }
    return 0;
}

/* If the given JumpCam slot is active (its 'on' byte set in jumpCamSlotStates),
 * request camera mode 0xB for the object and return 1; otherwise return 0. */
int requestJumpCamCameraMode(int slotIndex, int objectIndex) {
    if (jumpCamSlotStates[slotIndex * 0x10] != 0) {
        requestCameraMode(0xB, objectIndex, 0);
        return 1;
    }
    return 0;
}

/* Return the active ('on') flag at the start of the slot's 16-byte record in jumpCamSlotStates. */ unsigned char isJumpCamSlotActive(int slot) {
    // Nonzero if this slot's per-frame state record has its 'on' (active) flag set.
    return jumpCamSlotStates[slot * 0x10];
}

