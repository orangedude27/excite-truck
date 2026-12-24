#include "types.h"

extern "C" void GetSelectedMixerDevice(void);
extern "C" void *GetMixerDevice(void);
extern "C" void shutdownMixer(int);
extern "C" int operatorNew(int, void *);
extern "C" void initSoundMixer(int);
extern int gSoundManager;
extern unsigned char lbl_8055ED84;
extern "C" void *fn_80207990(void *, void *);
extern "C" void initMusicSystem(void);
extern "C" void Abend_Log(const char *, ...);
extern char lbl_8033BC50[];
extern char lbl_8033BC68[];
extern int s_optionFlags;

static inline bool IsDebugFlagSet_802062E8(int mask) {
    return (s_optionFlags & 1) && (s_optionFlags & mask);
}

struct Rec80207490 { void *v; int pad[2]; };
struct Obj80207490 {
    char pad0[0x10]; void *key; char pad1[4]; bool flag18; char pad2[0x55]; bool flag6e;
};

class Obj80206518 {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14();
};
class Dispatch80206B14 {
public:
    virtual void pad0(); virtual void pad1(); virtual void pad2(); virtual void pad3();
    virtual void pad4(); virtual void pad5(); virtual void pad6(); virtual void pad7();
    virtual void pad8(); virtual void pad9();
    virtual void f12(float); virtual void f13(float);
    virtual void pad14(); virtual void pad15(); virtual void pad16(); virtual void pad17();
    virtual void pad18(); virtual void pad19(); virtual void f19(int);
};
class Dispatch4_80206B14 {
public:
    virtual void pad0(); virtual void pad1();
    virtual void f4(int, int);
};
/* The sound voice handle returned by SoundMgr_playSound: 22 dummy slots, then
 * get() (vtable slot 0x60) returns the voice's current mix value. */
class SoundVoiceIface {
public:
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
    virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
    virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
    virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15();
    virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19();
    virtual void m20(); virtual void m21();
    virtual float get();
};
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char soundBaseVtable;
__declspec(section ".rodata") extern char soundBaseVtable;
extern int gSoundManager;
extern "C" void SoundMgr_removeSound(int, void *);
extern "C" void Sound_releaseVoice(int, int);
extern "C" int fn_80128668(void *);
extern "C" void SoundDash_update(void*, int, int);
extern int gSound3DUseCount;
extern void *gSound3DPool;
extern char gSound3DPoolTag[];
extern char soundDashTag[];
extern char lbl_8055B4C0[8];
extern char lbl_8055B4C8[8];
extern "C" void *allocSound3DPoolObject(int, void*);
extern int gSoundManager;
extern float lbl_805631F8;
extern "C" void *SoundMgr_playSoundStub2(int, int, int, float);
extern "C" void SoundMgr_insertSoundStub(int, void *);
__declspec(section ".rodata") extern char soundVtable;
extern float lbl_805631FC;
extern float lbl_80563200;
extern float lbl_80563204;
extern "C" int objectPoolFree(void*, void*);
extern "C" int operatorNew(int, void*);
extern "C" void *objectPoolConstruct(void *, void *, int, int);
extern "C" int objectPoolAlloc(void*);
extern "C" float PSVECMag(void*);

/* How many entries the sound-group table below is searched through; the scene
 * setup hands it its object count (setSoundGroupCount). */
extern long gSoundGroupCount;
extern "C" void shutdownMusic(void);
extern "C" void shutdownMixer(int);
extern unsigned char lbl_8055ED84;
#pragma scheduling invalid_target
/* Bring up the sound system: initialize the audio mixer, log the name of the
 * selected mixer device, allocate the "SoundManager" and construct it with that
 * mixer, then start the music system. Returns 1 when the manager came up and 0
 * after tearing the mixer down again. */
extern "C" int initSoundSystem(void) {
    /* The mixer device: only its name is read. */
    struct MixerDevice {
        virtual void f0();
        virtual const char *name();
    };
    /* Only the manager's dispose slot is used, to destroy a manager that failed to start. */
    struct Dispose {
        virtual void dispose(int freeMemory);
    };
    /* Start of the manager the constructor fills in: byte 4 reports success. */
    struct SoundManagerHeader {
        void *vtable;
        unsigned char ok;
    };
#define sRegisterBackends   (lbl_8055ED84 == 0) /* mixer backends are registered/freed unless another system owns them */
#define SOUND_MANAGER_SIZE  0x118
#define SOUND_MANAGER_TAG   lbl_8033BC68 /* "SoundManager" */
#define STR_MIXER_IN_USE    lbl_8033BC50 /* "using sound mixer %s" */
    const char *mixerName;
    void *manager;

    initSoundMixer(sRegisterBackends);
    GetSelectedMixerDevice();
    mixerName = ((MixerDevice *)GetMixerDevice())->name();
    Abend_Log(STR_MIXER_IN_USE, mixerName);
    manager = (void *)operatorNew(SOUND_MANAGER_SIZE, SOUND_MANAGER_TAG);
    if (manager != 0) {
        GetSelectedMixerDevice();
        manager = fn_80207990(manager, GetMixerDevice()); /* construct on this mixer */
    }
    gSoundManager = (int)manager;
    if (manager != 0) {
        if (((SoundManagerHeader *)manager)->ok != 0) {
            initMusicSystem();
            return 1;
        }
        if (manager != 0)
            ((Dispose *)manager)->dispose(1);
        gSoundManager = 0;
    }
    shutdownMixer(sRegisterBackends);
    return 0;
#undef STR_MIXER_IN_USE
#undef SOUND_MANAGER_TAG
#undef SOUND_MANAGER_SIZE
#undef sRegisterBackends
}
#pragma scheduling on
/* Shuts the sound system down: flush pending music, let the live manager dispose itself with the delete flag, clear gSoundManager and shut the mixer down (freeing the mixer backends unless another system owns them). */ extern "C" void shutdownMusicManager(void) {
    extern int gSoundManager;
    struct Callback { virtual void slot0(int); };
    /* Flush sound work, notify the active manager if present, then clear and shut it down. */
    shutdownMusic();
    if (gSoundManager)
        ((Callback *)gSoundManager)->slot0(1);
    int freeBackends = lbl_8055ED84 == 0;
    gSoundManager = 0;
    shutdownMixer(freeBackends);
}

extern "C" int hasSoundManager(void) {
    /* Returns 1 if the global sound-manager status flag is set, 0 otherwise. */
    return gSoundManager != 0;
}

/* Set the SoundManager's byte-5 status flag to 1 (resumeSoundManager clears it). */
extern "C" void pauseSoundManager(void) {
    extern int gSoundManager;
    struct SoundManagerFlags { u8 pad[5]; u8 statusFlag; };
    ((struct SoundManagerFlags *)gSoundManager)->statusFlag = 1;
}

/* Clear the SoundManager's "paused" flag (byte +5), resuming sound. */ extern "C" void resumeSoundManager(void) {
    extern int gSoundManager;
    /* Clear the SoundManager's "paused" flag (byte +5), resuming sound. */
    struct SoundManagerFlags { char pad[5]; u8 paused; };
    ((struct SoundManagerFlags *)gSoundManager)->paused = 0;
}

/* Set the number of scene sound-group table entries searched by Sound3D_setAuxGroup. */ extern "C" void setSoundGroupCount(long entryCount) {
    /* Set the number of scene sound-group table entries searched by Sound3D_setAuxGroup. */
    gSoundGroupCount = entryCount;
}

extern "C" void setSoundGroupTableEntry(long, long);
/* The scene's sound-group table: four slots, and the scene setup (buildSceneSoundGroupTable)
 * stores in the slot its group id picks the index of that group's scene object. */
extern long gSoundGroupTable[];
/* Stores a sound-group scene-object index into its slot of the scene's sound-group table. */ extern "C" void setSoundGroupTableEntry(long slot, long value) {
    /* Set a slot of the scene's sound-group table to the index of that group's scene object. */
    gSoundGroupTable[slot] = value;
}

/* No-op virtual callback stub in the audio mixer's default (null) sound device:
 * the voice-mixer backend's matching slot (voiceMixerDeviceUnimplementedMethod) is empty too, so neither
 * sound device implements this method in this build.  Compiles to a bare 'blr'. */
/* No-op mixer-device virtual method: the voice backend's matching slot (voiceMixerDeviceUnimplementedMethod) is empty too, so neither device implements it. */ extern "C" void noopMixerDeviceUnimplementedMethod(void) {
}

extern "C" void GetSelectedMixerDevice(void);
extern "C" void *GetMixerDevice(void);
extern "C" int hasSoundManager(void);
/* Dispatch an event notification to the current mixer through its callback interface. */
/* Selects the current mixer device and calls its notify(value) virtual, e.g. to report track-load progress. */ extern "C" void notifyMixerOfEvent(int value) {
    struct MixerCallback {
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
        virtual void f8();
        virtual void notify(int);
    };
    GetSelectedMixerDevice();
    ((MixerCallback *)GetMixerDevice())->notify(value);
}

/* No-op virtual callback stub in the audio mixer's default (null) sound device. */
extern "C" void noopNullSoundDeviceVirtual(void) {
}

/* No-op virtual callback stub in the audio mixer's device callback group, next
 * to noopMixerDeviceUnimplementedMethod/noopNullSoundDeviceVirtual.  Calling it does nothing; compiles to a bare 'blr'. */
/* No-op virtual callback in the audio mixer's device callback group (next to noopMixerDeviceUnimplementedMethod/noopNullSoundDeviceVirtual): calling it does nothing; compiles to a bare 'blr'. */ extern "C" void noopMixerDeviceCallbackStub(void) {
}

extern "C" void notifyMixerOfResource(int resource) {
    struct MixerResourceCallback {
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
        virtual void f8(); virtual void f9(); virtual void f10();
        virtual void notifyResource(int);
    };
    /* Select the current mixer device, then call its resource-notify virtual (vtable slot 13) with the resource handle, e.g. a pre-race song name. */
    GetSelectedMixerDevice();
    ((MixerResourceCallback *)GetMixerDevice())->notifyResource(resource);
}

/* No-op virtual callback in the audio mixer's device callback group;
 * calling it does nothing; compiles to a bare 'blr'. */
extern "C" void noopMixerDeviceCallbackStub3(void) {
}

/* Select the current mixer device and invoke its reset virtual callback (slot 12). */ extern "C" void resetSelectedMixer(void) {
    extern void GetSelectedMixerDevice(void);
    extern void *GetMixerDevice(void);
    /* Select the current mixer, then invoke its f12 virtual callback. */
    GetSelectedMixerDevice();
    ((Obj80206518 *)GetMixerDevice())->f12();
}

/* No-op virtual callback in the audio mixer's device callback group (class
 * Obj80206518), alongside noopMixerDeviceCallbackStub/noopMixerDeviceCallbackStub3.  Calling it does nothing;
 * compiles to a bare 'blr'. */
/* No-op virtual callback in the audio mixer's device callback group (class Obj80206518), alongside noopMixerDeviceCallbackStub/noopMixerDeviceCallbackStub3: calling it does nothing; compiles to a bare 'blr'. */ extern "C" void noopMixerDeviceCallbackStub2(void) {
}

/* Stores value into the +0x8C field of the global sound manager (via setSoundObjectFlag8C). */ extern "C" void setSoundManagerFlag8C(unsigned int value) {
    /* Set the sound manager's field at +0x8C to value. */
    extern int gSoundManager; extern void* setSoundObjectFlag8C(int, unsigned int);
    setSoundObjectFlag8C(gSoundManager, value);
}

extern int gSoundManager;
extern "C" int SoundMgr_setSlotData(int,int,int);
/* Store a 12-byte sound-data block into the sound manager's record for this slot. */ extern "C" void setSoundManagerSlotData(int soundData, int soundIndex) {
    // Store a 12-byte sound-data block into the sound manager's record for this slot.
    SoundMgr_setSlotData(gSoundManager, soundData, soundIndex);
}

extern void* setSoundObjectFlag8C(int, unsigned int);
extern int sSoundClassNames[10];
extern void* GetMixerDevice(void);
extern void GetSelectedMixerDevice(void);
extern char sInvalidSoundClassName[];
/* Returns the name for the given sound class index, or "<invalid>" if out of range. */
/* Return the name of sound class `soundClass` from the 10-entry sound class name table, or "<invalid>" when the index is out of range. */ extern "C" void *getSoundClassName(int soundClassIndex) {
    struct SoundClassNameTable {
        int name[10];
    };
    struct SoundClassNameTable table = *(struct SoundClassNameTable *)&sSoundClassNames;
    if (soundClassIndex < 10)
        return (void *)table.name[soundClassIndex];
    return sInvalidSoundClassName;
}

extern "C" char *strncpy(char *, const char *, unsigned int);
/* Base constructor shared by the "Sound3D" (initSound3D) and "Sound"
 * (initSoundObject) objects, which call it before installing their own vtable:
 * set the base vtable, copy up to 12 characters of the sound's name (`name`,
 * a char * passed as an int per this unit's style) into +0x37 and NUL-terminate,
 * remember the handle the sound was made with at +0x44, and give every field
 * its default -- unit rate/volume, no sound yet, -100 in the placement slot,
 * no aux flags, nothing audible or playing, zero mix values, and the
 * release/rate/volume/aux dirty flags raised so the first update hands them
 * to the sound. */
extern "C" void *initSoundBase(void *object, int name, int handle) {
    /* The Sound3D fields written here (the class is laid out below). */
    #define vtable         (*(void **)object)
    #define rate           (*(float *)((char *)object + 0x04))
    #define volume         (*(float *)((char *)object + 0x08))
    #define sound          (*(int *)((char *)object + 0x0C))
    #define slot10         (*(int *)((char *)object + 0x10))
    #define auxFlags       (*(int *)((char *)object + 0x14))
    #define audible        (*(unsigned char *)((char *)object + 0x18))
    #define playing        (*(unsigned char *)((char *)object + 0x19))
    #define field1C        (*(float *)((char *)object + 0x1C))
    #define field20        (*(float *)((char *)object + 0x20))
    #define cachedValue    (*(float *)((char *)object + 0x24))
    #define unused2c       (*(float *)((char *)object + 0x28))
    #define unused30       (*(float *)((char *)object + 0x2C))
    #define unused34       (*(float *)((char *)object + 0x30))
    #define unused2cDirty  (*(unsigned char *)((char *)object + 0x34))
    #define unused30Dirty  (*(unsigned char *)((char *)object + 0x35))
    #define unused34Dirty  (*(unsigned char *)((char *)object + 0x36))
    #define nameBuf        ((char *)object + 0x37)
    #define handle44       (*(int *)((char *)object + 0x44))
    #define muted          (*(unsigned char *)((char *)object + 0x48))
    #define playPending    (*(unsigned char *)((char *)object + 0x49))
    #define releasePending (*(unsigned char *)((char *)object + 0x4A))
    #define loop           (*(unsigned char *)((char *)object + 0x4B))
    #define releaseOnce    (*(unsigned char *)((char *)object + 0x4C))
    #define volumeDirty    (*(unsigned char *)((char *)object + 0x4D))
    #define rateDirty      (*(unsigned char *)((char *)object + 0x4E))
    #define auxFlagsDirty  (*(unsigned char *)((char *)object + 0x4F))
    #define queuedParam    (*(int *)((char *)object + 0x50))

    vtable = &soundBaseVtable;
    strncpy(nameBuf, (const char *)name, 0xC);
    nameBuf[12] = 0;
    sound = 0;
    handle44 = handle;
    rate = 1.0f;
    volume = 1.0f;
    playPending = 0;
    muted = 0;
    releasePending = 1;
    releaseOnce = 0;
    loop = 0;
    rateDirty = 1;
    volumeDirty = 1;
    auxFlagsDirty = 1;
    slot10 = -100;
    auxFlags = 0;
    audible = 0;
    playing = 0;
    field20 = 0.0f;
    field1C = 1.0f;
    cachedValue = 0.0f;
    queuedParam = 0;
    unused2c = 0.0f;
    unused2cDirty = 1;
    unused30 = 0.0f;
    unused30Dirty = 1;
    unused34 = 0.0f;
    unused34Dirty = 1;

    #undef vtable
    #undef rate
    #undef volume
    #undef sound
    #undef slot10
    #undef auxFlags
    #undef audible
    #undef playing
    #undef field1C
    #undef field20
    #undef cachedValue
    #undef unused2c
    #undef unused30
    #undef unused34
    #undef unused2cDirty
    #undef unused30Dirty
    #undef unused34Dirty
    #undef nameBuf
    #undef handle44
    #undef muted
    #undef playPending
    #undef releasePending
    #undef loop
    #undef releaseOnce
    #undef volumeDirty
    #undef rateDirty
    #undef auxFlagsDirty
    #undef queuedParam
    return object;
}

#pragma dont_inline on
/* Deleting destructor of the sound base object: restores soundBaseVtable,
 * detaches the voice handle at +0xC from the sound manager and releases the
 * voice, then frees the object when deleteFlag is set. */
/* Sound base object destructor: restore soundBaseVtable, detach and release the voice at +0xC, free if deleteFlag > 0. */ extern "C" void *destroySoundObject(void *soundObject, u32 deleteFlag) {
    if (soundObject != 0) {
        int voiceHandle = *(int *)((char *)soundObject + 0xC);
        *(void **)soundObject = (void *)&soundBaseVtable;
        if (voiceHandle != 0) {
            SoundMgr_removeSound(gSoundManager, soundObject);
            Sound_releaseVoice(gSoundManager, *(int *)((char *)soundObject + 0xC));
            *(int *)((char *)soundObject + 0xC) = 0;
        }
        if ((int)deleteFlag > 0)
            fn_80128668(soundObject);
    }
    return soundObject;
}
#pragma dont_inline reset

/* Sound3D::setAuxGroup -- set the effect-send (aux) flags of a Sound3D from the
 * scene object it belongs to.  The scene setup (buildSceneSoundGroupTable) fills the four
 * group slots with the index of each group's scene object, so the slot holding
 * `soundIndex` -- the index the sound was made for, which initSoundDash keeps at
 * +0x10 -- is the group the sound plays in, and that slot's bit becomes its aux
 * flags.  A sound in no group, or one with `enable` 0, gets its flags cleared.
 * Either way the dirty flag goes up, so the next update (Sound3D_flushQueuedMix) hands the
 * flags to the VoiceSnd, which passes them to the mixer.
 */
/* Sets a Sound3D's aux-send flags from the sound-group table slot holding its scene index; clears them when ungrouped or disabled, and marks the flags dirty either way. */ extern "C" void Sound3D_setAuxGroup(void *sound, int soundIndex, int enable) {
    /* The two Sound3D fields written here; the class is laid out below. */
    #define auxFlags (*(int *)((char *)sound + 0x14))
    #define auxFlagsDirty (*(unsigned char *)((char *)sound + 0x4F))
    #define soundGroupTable gSoundGroupTable
    #define soundGroupCount gSoundGroupCount
    int count = (int)(long)soundGroupCount;
    int group = -1;
    int i = 0;
    for (; i < count; i++) {
        if (soundIndex == soundGroupTable[i]) {
            group = i;
            break;
        }
    }
    if (group >= 0 && enable) {
        auxFlagsDirty = 1;
        auxFlags = 1 << group;
    } else {
        auxFlags = 0;
        auxFlagsDirty = 1;
    }
    #undef auxFlags
    #undef auxFlagsDirty
    #undef soundGroupTable
    #undef soundGroupCount
}

#pragma scheduling invalid_target
/* Re-activates a tracked sound whose enable flag is set and whose +0x08 value exceeds 0.05 (or whose list slot is free), then dispatches its slot-3 update handler. */ extern "C" void refreshSingleSound(void *sound, void *context, int updateArg) {
    struct Obj { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(void *, int); };
    /* If enabled and either active (field_08 > 0.0f) or its list slot is empty,
     * mark this object active and dispatch virtual slot f3. */
    int slotEmpty = !*(int *)((u8 *)sound + 0x44);
    if ((*(u8 *)((u8 *)sound + 0x18) = (*(u8 *)((u8 *)sound + 0x19) != 0 &&
        (*(float *)((u8 *)sound + 8) > lbl_80563200 || slotEmpty)))) {
        ((Obj *)sound)->f3(context, updateArg);
    }
}
#pragma scheduling on
/* Base-class no-op for Sound3D's per-frame update virtual (vtable soundBaseVtable
 * at +0x14), called every frame by Sound3D::update; derived sounds override it.
 * The base implementation does nothing, so it compiles to a bare 'blr'. */
/* Base-class no-op for Sound3D's per-frame update virtual (soundBaseVtable slot +0x14), called every frame by Sound3D::update; derived sounds override it. Compiles to a bare 'blr'. */ extern "C" void noopSoundBaseUpdateVirtual(void) {
}

/* The sound a Sound3D plays: voicesnd.c's VoiceSnd (its vtable is
 * lbl_8033C3F4, the one the mixer's createSound hands back).  Only the slots
 * this unit calls through are declared; the mix-value setters at +0x30..+0x4C
 * and the effect flags at +0x50 just store into the sound, and
 * VoiceSnd_playOnce/VoiceSnd_playLooping push them into the voice when it starts. */
class VoiceSnd {
public:
    virtual void destroy();               /* +0x08 */
    virtual void dispose();               /* +0x0C */
    virtual int hasSound();               /* +0x10 */
    virtual void loadSound();             /* +0x14 */
    virtual void play();                  /* +0x18 */
    virtual void playLooping();           /* +0x1C */
    virtual void releaseVoices();         /* +0x20 */
    virtual int state();                  /* +0x24, one of VoiceSndState below */
    virtual void mute();                  /* +0x28 */
    virtual void unmute();                /* +0x2C */
    virtual void setRate(float);          /* +0x30 sound+0x24 */
    virtual void setVolume(float);        /* +0x34 sound+0x1C */
    virtual int slot38();                 /* +0x38 always 0 */
    virtual void setPan(float);           /* +0x3C sound+0x20 */
    virtual void setSurroundPan(float);   /* +0x40 sound+0x28 */
    virtual void setUnused2c(float);      /* +0x44 sound+0x2C */
    virtual void setUnused30(float);      /* +0x48 sound+0x30 */
    virtual void setUnused34(float);      /* +0x4C sound+0x34 */
    virtual void setAuxFlags(int);        /* +0x50 Sound3D.auxFlags */
    virtual void set3d();                 /* +0x54 unimplemented: SndVoice only reports "SndVoice::Set3D" */
    virtual void slot58();                /* +0x58 empty in both backends; nothing calls it */
    virtual void setParam(void *);        /* +0x5C the block queued at Sound3D+0x50 */
};

/* What VoiceSnd::state() answers; Sound3D_update runs its play/mute bookkeeping
 * off these. */
enum VoiceSndState {
    VOICE_STATE_PLAYING = 1,
    VOICE_STATE_MUTED   = 2,
    VOICE_STATE_STOPPED = 3
};

/* One of the game's 3D sounds -- "Sound3D" is the name its pool allocation
 * uses (gSound3DPoolTag), with "SoundDash" (soundDashTag) beside it.  The base
 * vtable is soundBaseVtable: +0x08 destructor, +0x0C update, +0x10 the mix-value
 * flush below (shared by every derived class), +0x14 the per-frame work.
 * Mix values are queued here with a dirty flag each (the setters set both);
 * the update virtuals push the flagged ones to the VoiceSnd and clear them.
 * The flags at +0x48.. are requests queued on the sound by the game, which
 * Sound3D_update carries out on the VoiceSnd on the next pass. */
struct Sound3D {
    void *vtable;                /* at 0x00 */
    float rate;                  /* at 0x04 -> VoiceSnd::setRate, flag at 0x4E */
    float volume;                /* at 0x08 -> VoiceSnd::setVolume, flag at 0x4D */
    VoiceSnd *sound;             /* at 0x0C the sound played, 0 when none */
    int slot10;                  /* at 0x10 -100 until the sound is placed */
    int auxFlags;                /* at 0x14 -> VoiceSnd slot +0x50, flag 0x4F */
    unsigned char audible;       /* at 0x18 refreshSingleSound: playing, and audible this pass */
    unsigned char playing;       /* at 0x19 Sound3D_update keeps it up while the sound runs */
    char pad1A[2];
    float field1C;               /* at 0x1C 1.0f at construction (initSoundBase) */
    float field20;               /* at 0x20 0.0f at construction */
    float cachedValue;           /* at 0x24 the sound's initial parameter value, cached by the constructors */
    float unused2c;              /* at 0x28 -> VoiceSnd::setUnused2c */
    float unused30;              /* at 0x2C -> VoiceSnd::setUnused30 */
    float unused34;              /* at 0x30 -> VoiceSnd::setUnused34 */
    unsigned char unused2cDirty; /* at 0x34 */
    unsigned char unused30Dirty; /* at 0x35 */
    unsigned char unused34Dirty; /* at 0x36 */
    char name[13];               /* at 0x37 up to 12 characters of the sound's name, NUL at 0x43 */
    int handle44;                /* at 0x44 what the sound was made with; 0 = no slot */
    unsigned char muted;         /* at 0x48 the sound is to be muted */
    unsigned char playPending;   /* at 0x49 start it on the next update */
    unsigned char releasePending;/* at 0x4A give its voices back on the next update */
    unsigned char loop;          /* at 0x4B play it looping rather than once */
    unsigned char releaseOnce;   /* at 0x4C give its voices back once */
    unsigned char volumeDirty;   /* at 0x4D hand `volume` to the sound */
    unsigned char rateDirty;     /* at 0x4E hand `rate` to the sound */
    unsigned char auxFlagsDirty; /* at 0x4F set with auxFlags, flushed by Sound3D_flushQueuedMix */
    int queuedParam;             /* at 0x50 block handed to VoiceSnd::setParam, then cleared */
};

/* Sound3D::update -- the pass the SoundManager runs over every sound it owns
 * (SoundMgr_refreshSounds, right after refreshSingleSound worked out whether each is audible).
 * The game queues its wishes as the flags at Sound3D+0x48; here they are
 * carried out on the VoiceSnd being played, in step with the state that sound
 * reports: a playing sound gets its voices back or is muted, a stopped one
 * starts the pending play (looping or once) unless nothing is pending, which
 * takes the sound out of play, and a muted sound is unmuted once the mute is
 * lifted.  Whatever was queued at +0x50 then goes to the sound, and a sound
 * that is not muted runs its own virtual update. */
/* Apply Sound3D's queued play/mute/release requests to its VoiceSnd based on the sound's reported state, flush a queued parameter block, then run the sound's own virtual update when not muted. */ extern "C" void Sound3D_update(void *soundObj, int context, int arg) {
    /* The sound's own update: vtable slot +0x0C, Sound3D_flushQueuedMix in the base class. */
    struct SoundBase { virtual void dispose(); virtual void update(int, int); };
    Sound3D *self = (Sound3D *)soundObj;
    int state = self->sound->state(); /* VOICE_STATE_* below */
    self->playing = 1;                /* stays down only if the sound is out of play */
    switch (state) {
    case VOICE_STATE_PLAYING:
        if (self->releasePending) {
            self->sound->releaseVoices();
        } else if (self->muted) {
            self->sound->mute();
        } else if (self->releaseOnce) { /* a one-shot release waits for the next pass */
            self->releaseOnce = 0;
            self->sound->releaseVoices();
        }
        break;
    case VOICE_STATE_STOPPED:
        if (self->playPending) {
            /* debug flag 0x200: a sound placed on something keeps its slot empty */
            if (IsDebugFlagSet_802062E8(0x200) && self->handle44 != 0)
                goto skip;
            self->playPending = 0;
            if (self->loop)
                self->sound->playLooping();
            else
                self->sound->play();
        } else {
skip:
            self->playing = 0;
        }
        if (self->muted)
            self->sound->mute();
        break;
    case VOICE_STATE_MUTED:
        if (!self->muted) {
            if (self->releasePending)
                self->sound->releaseVoices();
            else
                self->sound->unmute();
        }
        break;
    }
    if (self->queuedParam) { /* a parameter block queued for the sound */
        self->sound->setParam(&self->queuedParam);
        self->queuedParam = 0;
    }
    if (!self->muted) { /* a muted sound does not run its own update */
        ((SoundBase *)soundObj)->update(context, arg);
    }
}

extern "C" void Sound3D_flushMixValues(void* sound3d) {
    /* Sound3D::flushMixValues -- vtable slot +0x10, the one every sound class
     * of this unit shares: hand each queued mix value whose dirty flag is set
     * to the VoiceSnd being played and clear the flag.  These three are the
     * mix values voicesnd.c calls unused2c/30/34: this build's sound library
     * ignores them, so storing them is all the send amounts to. */
    Sound3D* self = (Sound3D*)sound3d;
    if (self->unused2cDirty) {
        self->unused2cDirty = 0;
        self->sound->setUnused2c(((Sound3D*)sound3d)->unused2c);
    }
    if (self->unused30Dirty) {
        VoiceSnd* sound = self->sound;
        self->unused30Dirty = 0;
        sound->setUnused30(self->unused30);
    }
    if (self->unused34Dirty) {
        VoiceSnd* sound = self->sound;
        self->unused34Dirty = 0;
        sound->setUnused34(self->unused34);
    }
}

/* Sound module: empty entry point, the first of three adjacent no-op stubs
 * (with Sound3D_unusedHookB0C and Sound3D_unusedHook) between the Sound3D mix-value flush
 * Sound3D_flushMixValues and the base Sound3D::update Sound3D_flushQueuedMix.  Calling it does
 * nothing and no decompiled code or sound vtable references it. */
/* Empty entry point of the sound module: first of three adjacent no-op stubs between Sound3D_flushMixValues and Sound3D_flushQueuedMix; no decompiled code or sound vtable references it, so it does nothing. */ extern "C" void noopSound3DMixStub(void) {
	return;
}

/* Sound module: an entry point whose implementation is empty in this build --
 * calling it does nothing.  It is one of three adjacent no-op stubs (with
 * noopSound3DMixStub and Sound3D_unusedHook) sitting between the Sound3D mix-value flush
 * Sound3D_flushMixValues and the base Sound3D::update Sound3D_flushQueuedMix; no decompiled code
 * calls them and none of this module's sound vtables (soundDashVtable,
 * soundVtable, sound3DVtable, soundBaseVtable -- four slots each) points at them,
 * so they are hooks the original source left without a body. */
/* Empty entry point of the sound module: first of three adjacent no-op stubs between Sound3D_flushMixValues and Sound3D_flushQueuedMix; no decompiled code or sound vtable references it, so it does nothing. */ extern "C" void Sound3D_unusedHookB0C(void) {
	return;
}

/* Sound module: an entry point whose implementation is empty in this build --
 * calling it does nothing.  Third of the three adjacent no-op stubs
 * (noopSound3DMixStub, Sound3D_unusedHookB0C, this one) between the Sound3D mix-value flush
 * Sound3D_flushMixValues and the base Sound3D::update Sound3D_flushQueuedMix; nothing calls them and
 * none of this module's sound vtables (soundDashVtable, soundVtable,
 * sound3DVtable, soundBaseVtable) has a slot for them. */
/* Empty entry point of the sound module: first of three adjacent no-op stubs between Sound3D_flushMixValues and Sound3D_flushQueuedMix; no decompiled code or sound vtable references it, so it does nothing. */ extern "C" void Sound3D_unusedHook(void) {
	return;
}

#pragma scheduling invalid_target
#pragma dont_inline on
extern "C" void Sound3D_flushQueuedMix(void *arg0, int arg1, int arg2) {
    /* Base-class Sound3D::update (vtable soundBaseVtable slot +0x0C): flush this
     * pass's queued mix values -- volume, rate and the effect-send flags -- to
     * the VoiceSnd being played and clear their dirty flags, then chain on to
     * the mix-value flush every sound class shares (slot +0x10, Sound3D_flushMixValues). */
    struct MixFlush { virtual void f0(); virtual void f1(); virtual void flushMixValues(int, int); };
    Sound3D *self = (Sound3D *)arg0;
    if (self->volumeDirty) { /* 0x4D: hand `volume` to the sound */
        self->volumeDirty = 0;
        self->sound->setVolume(self->volume);
    }
    if (self->rateDirty) {   /* 0x4E: hand `rate` to the sound */
        VoiceSnd *sound = self->sound;
        self->rateDirty = 0;
        sound->setRate(self->rate);
    }
    if (self->auxFlagsDirty) { /* 0x4F: hand the effect-send flags to the sound */
        VoiceSnd *sound = self->sound;
        self->auxFlagsDirty = 0;
        sound->setAuxFlags(self->auxFlags);
    }
    ((MixFlush *)arg0)->flushMixValues(arg1, arg2);
}
#pragma scheduling on
#pragma dont_inline reset
/* Sound module's pool-interface init/reserve slot, just ahead of the Sound3D
 * pool helpers allocSound3DPoolObject/freeSound3DPoolObject: no body in this
 * build, and no decompiled code calls it. */
extern "C" void noopSound3DPoolInitHook(void) {
}

#pragma dont_inline on
/* Lazily allocates/initializes the Sound3D pool (gSound3DPool, tag gSound3DPoolTag
   "Sound3D::pool") on first use, then takes an object from it via objectPoolAlloc
   and increments the use count gSound3DUseCount on success. */
/* Lazily allocate the 0xC0-element Sound3D pool on first use, then take an object from it and bump the use count on success. */ extern "C" void *allocSound3DPoolObject(int size, void *tag) {
    void *pool;
    (void)size;
    (void)tag;
    if (gSound3DUseCount == 0) {
        pool = (void *)operatorNew(0x20, gSound3DPoolTag);
        if (pool != 0) {
            pool = objectPoolConstruct(pool, gSound3DPoolTag, 0xC0, 0x78);
        }
        gSound3DPool = pool;
    }
    if (objectPoolAlloc(gSound3DPool) != 0) {
        gSound3DUseCount += 1;
    }
}
#pragma dont_inline off

extern float lbl_8056320C;
extern float lbl_80563210;
extern float lbl_80563214;
extern float lbl_80563218;
extern float lbl_8056321C;
extern float lbl_80563200;
extern char soundBaseVtable;
__declspec(section ".rodata") extern char soundBaseVtable;
extern "C" void SoundMgr_removeSound(int, void *);
extern "C" void Sound_releaseVoice(int, int);
extern "C" int fn_80128668(void *);
/* Returns an object to the Sound3D pool and destroys the pool when its use count reaches zero. */
/* Return an object to the Sound3D pool (counterpart of allocSound3DPoolObject); when the use count reaches zero, destroy the pool via its first virtual and clear gSound3DPool. */ extern "C" void freeSound3DPoolObject(void *object) {
    /* The pool's first virtual (vtable slot 0x8) releases the pool itself. */
    struct PoolOwner {
        virtual void destroy(int deleting);
        virtual void unused();
    };
    objectPoolFree(gSound3DPool, object);
    if (--gSound3DUseCount == 0) {
        if (gSound3DPool)
            ((PoolOwner *)gSound3DPool)->destroy(1);
        gSound3DPool = 0;
    }
}

#pragma push
#pragma processor 750
/* Distance-attenuation scale: returns scale / max(scale, |vec| - max(0, 0.75 * vec.z)). */ extern "C" float Sound3D_distanceScale(void* vec, float scale) {
    /* Returns arg1 clamped by (vector magnitude minus max(0, 0.75*z)): computes
     * arg1 / max(arg1, |arg0| - max(0, 0.75 * arg0.z)). */
    float minOffset = lbl_805631FC;
    float zTerm = lbl_80563204 * *(float*)((char*)vec + 8);
    minOffset = (minOffset > zTerm) ? minOffset : zTerm;
    float dist = PSVECMag(vec) - minOffset;
    dist = (dist > scale) ? dist : scale;
    return scale / dist;
}
#pragma pop
extern "C" float PSVECDotProduct(const void*, const void*);
extern float lbl_805631F8, lbl_805631FC, lbl_80563208;
#pragma scheduling invalid_target
#pragma dont_inline on
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void fn_80206D3C(void *self, void *list, int count)
{
  register unsigned char *p = (unsigned char *) self;
  float vec[3];
  register unsigned char *it;
  register int i;
  ((unsigned char *) self)[0x64] = 0;
  *((float *) (((unsigned char *) self) + 0x68)) = 0.0f;
  if (p[0x18] != 0)
  {
    register float threshold = 1.0f;
    register float margin = 200.0f;
    it = (unsigned char *) list;
    for (i = 0; i < count; it += 0xC, ++i)
    {
      float *pos = *((float **) (p + 0x74));
      unsigned char *item = *((unsigned char **) (it + 4));
      float dx = pos[0] - (*((float *) (item + 0x24)));
      vec[0] = dx;
      float dy = pos[1] - (*((float *) (item + 0x28)));
      vec[1] = dy;
      float dz = pos[2] - (*((float *) (item + 0x2C)));
      vec[2] = dz;
      float m01 = *((float *) (item + 4));
      float m00 = *((float *) item);
      float m11 = *((float *) (item + 0x10));
      float m10 = *((float *) (item + 0xC));
      float m21 = *((float *) (item + 0x1C));
      float m20 = *((float *) (item + 0x18));
      float m02 = *((float *) (item + 8));
      float m12 = *((float *) (item + 0x14));
      float m22 = *((float *) (item + 0x20));
      float outX = (dz * m02) + ((dx * m00) + (dy * m01));
      float outY = (dz * m12) + ((dx * m10) + (dy * m11));
      float outZ = (dz * m22) + ((dx * m20) + (dy * m21));
      vec[0] = outX;
      vec[1] = outY;
      vec[2] = outZ;
      float dot = PSVECDotProduct(vec, vec);
      float radius = margin + (*((float *) (p + 0x6C)));
      if (dot < (radius * radius))
      {
        float value = *((float *) (p + 8));
        p[0x64] = 1;
        value = (value < threshold) ? (value) : (threshold);
        float scaled = value * Sound3D_distanceScale(vec, *((float *) (p + 0x6C)));
        float cur = *((float *) (p + 0x68));
        *((float *) (p + 0x68)) = (cur > scaled) ? cur : scaled;
      }
    }

    if (!p[0x64])
    {
      p[0x18] = 0;
    }
  }
}

/* Sound3D_zoneUpdate: per-frame mix update of a Sound3D object.  Returns immediately when the
 * object is silent (no active emitter) or when 3D output is off.  When the object is audible it walks
 * the listener list and averages, weighted by 1/distance, three per-emitter
 * gains: the projection of the emitter onto its first axis (volume), onto its
 * second axis (high-frequency damping), and a 340 m/s Doppler ratio built from
 * the relative velocity.  The weighted averages, scaled by the summed inverse
 * distance and clamped to [-1, 1], go to slots 0x30/0x3C/0x40 of the inner
 * voice handle; a busy handle is flushed first and handed the position pointers. */
extern "C" void Sound3D_zoneUpdate(void *self, void *list, int count) {
    struct Hnd {
        virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3();
        virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7();
        virtual void p8(); virtual void p9();
        virtual void s30(float); virtual void s34(float); virtual int r38();
        virtual void s3c(float); virtual void s40(float);
        virtual void q15(); virtual void q16(); virtual void q17(); virtual void q18();
        virtual void f54(int, int);
    };
    struct Obj {
        virtual void p0(); virtual void p1();
        virtual void upd(void*, int);
    };
    unsigned char *obj = (unsigned char *)self;
    if (obj[0x64] == 0) return;
    unsigned char *entry = (unsigned char *)list;
    int entryCount = count;
    if ((*(Hnd **)(obj + 0xC))->r38() != 0) {
        Sound3D_flushQueuedMix(self, (int)list, count);
        (*(Hnd **)(obj + 0xC))->f54(*(int *)(obj + 0x70), *(int *)(obj + 0x74));
        return;
    }
    ((Obj *)self)->upd(list, count);
    (*(Hnd **)(obj + 0xC))->s34(*(float *)(obj + 0x68));
    if (obj[0x19] == 0) return;
    float nearDist, one, minDist, invDistSum, volumeSum, dampingSum, dopplerSum, invDistance, soundSpeed;
    invDistSum = lbl_805631FC;
    one = lbl_805631F8;
    nearDist = lbl_80563210;
    soundSpeed = lbl_80563214;
    minDist = lbl_8056320C;
    volumeSum = invDistSum; dampingSum = invDistSum; dopplerSum = invDistSum;
    int entryIndex = 0;
    while (entryIndex < entryCount) {
        int emitterPos[3];
        float listenerPos[3];
        float toEmitter[3];
        float listenerVel[3];
        float *objVelocity = *(float **)(obj + 0x74);
        emitterPos[0] = (*(int **)(entry + 4))[9];
        emitterPos[1] = (*(int **)(entry + 4))[10];
        emitterPos[2] = (*(int **)(entry + 4))[11];
        ((int*)listenerPos)[0] = (*(int **)(entry + 8))[0];
        ((int*)listenerPos)[1] = (*(int **)(entry + 8))[1];
        ((int*)listenerPos)[2] = (*(int **)(entry + 8))[2];
        toEmitter[0] = objVelocity[0] - *(float*)&emitterPos[0];
        toEmitter[1] = objVelocity[1] - *(float*)&emitterPos[1];
        toEmitter[2] = objVelocity[2] - *(float*)&emitterPos[2];
        float distance = PSVECMag(toEmitter);
        if (distance > minDist) {
            invDistance = one / distance;
            float *dotp = *(float **)(entry + 4);
            toEmitter[0] *= invDistance;
            toEmitter[1] *= invDistance; toEmitter[2] *= invDistance;
            invDistSum += invDistance;
            float axis1Dot = PSVECDotProduct(toEmitter, dotp);
            if (distance < nearDist) axis1Dot *= distance / nearDist;
            volumeSum += axis1Dot * invDistance;
            float axis2Dot = PSVECDotProduct(toEmitter, (void *)((char *)*(int **)(entry + 4) + 0x18));
            if (distance < nearDist) axis2Dot = one + ((distance / nearDist) * (axis2Dot - one));
            dampingSum += (axis2Dot * invDistance);
            float *objPosition = *(float **)(obj + 0x70);
            listenerVel[0] = objPosition[0] - listenerPos[0];
            listenerVel[1] = objPosition[1] - listenerPos[1];
            listenerVel[2] = objPosition[2] - listenerPos[2];
            float closingSpeed = PSVECDotProduct(listenerVel, toEmitter);
            float dopplerRatio = soundSpeed / (soundSpeed + closingSpeed);
            dopplerSum += dopplerRatio * invDistance;
        }
        entry += 12;
        entryIndex++;
    }
    invDistSum = (invDistSum > lbl_80563218) ? invDistSum : lbl_80563218;
    float weightScale = lbl_805631F8 / invDistSum;
    (*(Hnd **)(obj + 0xC))->s30(*(float *)(obj + 4) * (dopplerSum * weightScale));
    float volume = volumeSum * weightScale;
    float vol = lbl_805631F8;
    vol = (vol < volume) ? vol : volume;
    vol = (vol > lbl_8056321C) ? vol : lbl_8056321C;
    (*(Hnd **)(obj + 0xC))->s3c(vol);
    float damping = dampingSum * weightScale;
    float dampGain = lbl_805631F8;
    dampGain = (dampGain < damping) ? dampGain : damping;
    dampGain = (dampGain > lbl_8056321C) ? dampGain : lbl_8056321C;
    (*(Hnd **)(obj + 0xC))->s40(dampGain);
}

#pragma processor gekko
#pragma use_lmw_stmw reset
#pragma scheduling on
#pragma dont_inline reset
extern "C" void *initSoundBase(void *, int, int);
extern "C" void *SoundMgr_playSoundStub(int, int, int, float);
extern "C" void SoundMgr_registerSoundStub(int, void *);
extern float sound3DDefaultRadius;
extern char sound3DVtable;
__declspec(section ".rodata") extern char sound3DVtable;
#pragma scheduling invalid_target
extern "C" void *initSound3D(void *object, int soundName, int soundClass, int position, int velocity) {
    /* Sound3D constructor: run the shared sound-base init, install the Sound3D
     * vtable and defaults (radius, position/velocity pointers), ask the sound
     * manager for a voice, register the object with the manager, and cache the
     * voice's initial value. */
    SoundVoiceIface *voice;
    float cachedValue;
    float radius;
    void *vtable;

    initSoundBase(object, soundName, soundClass);
    cachedValue = *(volatile float *)&lbl_805631FC;
    vtable = &sound3DVtable;
    radius = *(volatile float *)&sound3DDefaultRadius;
    *(volatile void **)object = vtable;
    *(float *)((char *)object + 0x68) = cachedValue;
    *(float *)((char *)object + 0x6C) = radius;
    *(char *)((char *)object + 0x64) = 1;
    *(int *)((char *)object + 0x70) = position;
    *(int *)((char *)object + 0x74) = velocity;
    voice = (SoundVoiceIface *)SoundMgr_playSoundStub(gSoundManager, soundName, soundClass, cachedValue);
    *(SoundVoiceIface **)((char *)object + 0xC) = voice;
    if (voice != 0)
        SoundMgr_registerSoundStub(gSoundManager, object);
    voice = *(SoundVoiceIface **)((char *)object + 0xC);
    if (voice != 0)
        cachedValue = voice->get();
    else
        cachedValue = lbl_805631FC;
    *(float *)((char *)object + 0x24) = cachedValue;
    return object;
}
#pragma scheduling on
/* initSoundObject writes its first three arguments through this macro. */
#define initSoundBase() initSoundBase(object, soundName, soundClass)
#define SOUND_DEFAULT_VALUE lbl_805631FC  /* .sdata2: pooled 0.0f, default for sound parameters */
/* Returns the shared default sound-parameter value (0.0f); sound objects cache it as their initial parameter when no voice is available. */ extern "C" f32 getDefaultSoundParamValue(void) {
    return SOUND_DEFAULT_VALUE;
}

#pragma push
#pragma processor 750
/* Initialize a sound object: set its vtable and default fields, acquire a
 * VoiceSnd handle from the sound manager, register it, and cache the sound's
 * initial parameter value. */
/* Plain "Sound" object constructor: base sound init, install the Sound vtable and default fields, get a voice from the sound manager, register, cache its initial parameter value at +0x24. */ extern "C" void *initSoundObject(void *object, int soundName, int soundClass) {
    void *vtable;
    float cachedValue;
    void *voiceSnd;
    initSoundBase();
    vtable = &soundVtable;
    *(volatile void **)object = vtable;
    *(float *)((char *)object + 0x64) = 0.0f;
    *(char *)((char *)object + 0x6C) = 1;
    *(float *)((char *)object + 0x68) = 1.0f;
    *(char *)((char *)object + 0x6D) = 1;
    voiceSnd = SoundMgr_playSoundStub2(gSoundManager, soundName, soundClass, 0.0f);
    *(void **)((char *)object + 0xC) = voiceSnd;
    if (voiceSnd != 0)
        SoundMgr_insertSoundStub(gSoundManager, object);
    voiceSnd = *(void **)((char *)object + 0xC);
    if (voiceSnd != 0) {
        struct Cb {
            virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
            virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
            virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
            virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15();
            virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19();
            virtual void m20(); virtual void m21();
            virtual float get();
        };
        cachedValue = ((Cb *)voiceSnd)->get();
    } else {
        cachedValue = 0.0f;
    }
    *(float *)((char *)object + 0x24) = cachedValue;
    return object;
}
#pragma pop
/* SoundDash::update -- the sound's own update virtual (vtable slot +0x0C,
 * called by Sound3D_update): run the Sound3D base update that flushes the
 * queued volume/rate/aux values, then hand the pan and surround-pan values
 * this class adds (dirty flags at 0x6C/0x6D) to the VoiceSnd being played. */
extern "C" void SoundDash_update(void *soundObj, int context, int arg) {
    struct PanValues {
        float pan;                    /* +0x64 -> VoiceSnd::setPan */
        float surroundPan;            /* +0x68 -> VoiceSnd::setSurroundPan */
        unsigned char panDirty;       /* +0x6C */
        unsigned char surroundPanDirty; /* +0x6D */
    };
    Sound3D *self = (Sound3D *)soundObj;
    PanValues *pan = (PanValues *)((char *)soundObj + 0x64);

    Sound3D_flushQueuedMix(soundObj, context, arg);
    if (pan->panDirty != 0) {
        VoiceSnd *sound = self->sound;
        pan->panDirty = 0;
        sound->setPan(pan->pan);
    }
    if (pan->surroundPanDirty != 0) {
        VoiceSnd *sound = self->sound;
        pan->surroundPanDirty = 0;
        sound->setSurroundPan(pan->surroundPan);
    }
}

extern "C" void *initSoundObject(void *, int, int);
#undef initSoundBase
extern void SoundMgr_insertSoundStub(int, void *);
extern void *SoundMgr_playSoundStub2(int, int, int, float);
extern float lbl_805631F8;
__declspec(section ".rodata") extern char soundVtable;
extern char soundDashVtable;
#pragma dont_inline on
__declspec(section ".rodata") extern char soundDashVtable;
extern "C" void *initSoundDash(void *object, int soundName, int soundClass, int soundIndex, int enableAux) {
    void *self = object;
    initSoundObject(self, soundName, soundClass);
    *(int *)((char *)self + 0x10) = soundIndex;
    *(void **)self = &soundDashVtable;
    Sound3D_setAuxGroup(self, soundIndex, enableAux);
    return self;
}

#pragma scheduling invalid_target
/* Check whether a sound's key appears in a record list and update its flags:
 * set flag6e when any record's value matches the key, then clear flag18 unless
 * flag6e is set. */
/* Set the sound's key-found flag when any record's value equals its key, then clear the dependent flag unless the key was found. */ extern "C" void checkSoundKeyInRecords(Obj80207490 *sound, const Rec80207490 *entries, int count) {
    sound->flag6e = false;
    int index = 0;
    if (count > 0) {
        for (; index < count; index++) {
            sound->flag6e = (sound->flag6e | (sound->key == entries[index].v)) != 0;
        }
    }
    sound->flag18 = (sound->flag18 & sound->flag6e) != 0;
}
/* SoundDash update thunk: tail-calls SoundDash_update, which flushes this sound object's queued/dirty mix values to its VoiceSnd. */ extern "C" void soundDashUpdateThunk(void *sound, int context, int arg) {
    /* Tail-call forward to SoundDash_update, which flushes this sound object's dirty
     * mix values. */
    SoundDash_update(sound, context, arg);
}

/* Create a "SoundDash" sound object (0x70 bytes, pool tag soundDashTag),
 * initialize it with initSoundDash, and return it only if construction got a
 * valid inner voice handle at +0xC; otherwise destroy it and return NULL. */
extern "C" void *createSoundDash(int soundName, int soundClass, int soundIndex, int enableAux) {
    struct Callback {
        virtual ~Callback();
    };
    void *soundObj = (void *)operatorNew(0x70, soundDashTag);
    if (soundObj != 0)
        soundObj = initSoundDash(soundObj, soundName, soundClass, soundIndex, enableAux);
    if (soundObj != 0 && ((Sound3D *)soundObj)->sound == 0) {
        delete (Callback *)soundObj;
        soundObj = 0;
    }
    return soundObj;
}

#pragma dont_inline reset

extern "C" void *destroySoundObject(void*, u32);
/* nw4hbm::snd::detail::DisposeCallbackManager scalar deleting destructor.
 * Destroys the subobject via destroySoundObject when non-null, then frees storage
 * with fn_80128668 (operator delete, mode 3) if deletingFlag > 0. */
extern "C" void* __dt__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv_80207748(
    void* thisPtr, s32 deletingFlag) {
    if (thisPtr) {
        if (thisPtr != NULL) {
            destroySoundObject(thisPtr, 0);
        }

        if (deletingFlag > 0) {
            fn_80128668(thisPtr);
        }
    }
    return thisPtr;
}

#pragma scheduling on
extern "C" void *createSound3D(int soundName, int soundClass, int position, int velocity) {
    /* Allocate and initialize a Sound3D object (0x78 bytes, pool tag
     * lbl_8055B4C0 "Sound3D"); if initialization yields no inner handle at
     * +0xC, destroy and return NULL. */
    struct Callback { virtual ~Callback(); };
    void *obj = allocSound3DPoolObject(0x78, lbl_8055B4C0);
    if (obj != 0)
        obj = initSound3D(obj, soundName, soundClass, position, velocity);
    if (obj != 0 && *(int *)((char *)obj + 0xC) == 0) {
        delete (Callback *)obj;
        obj = 0;
    }
    return obj;
}

/* Allocate and initialize a sound object; delete and return NULL if initialization produced no handle. */
/* Allocates a 0x70-byte Sound object (pool tag lbl_8055B4C8), initializes it with initSoundObject; if the object has no inner voice handle at +0xC it is destroyed and NULL returned. */ extern "C" void *createSoundObject(int soundId, int flags) {
    struct Callback { virtual ~Callback(); };
    void *sound = (void *)operatorNew(0x70, lbl_8055B4C8);
    if (sound != 0)
        sound = initSoundObject(sound, soundId, flags);
    if (sound != 0 && *(int *)((char *)sound + 0xC) == 0) {
        delete (Callback *)sound;
        sound = 0;
    }
    return sound;
}

#pragma scheduling invalid_target
/* Initializes the caller-allocated Sound object (soundName/soundClass) via initSoundObject and returns it only if it got a voice handle at +0xC; returns NULL otherwise so the caller knows init failed. */ extern "C" void *initSoundObjectChecked(int soundName, int soundClass, void *sound) {
    /* Resolve object through initSoundObject when non-null, returning it only if its
     * handle at +0xC is set. */
    void *result = sound;
    if (sound != 0) {
        result = initSoundObject(sound, soundName, soundClass);
    }
    return (*(int *)((u8 *)result + 0xC) != 0) ? result : 0;
}
#pragma scheduling on
/* Stops the music sound object by dispatching its vtable slot 0x8 method with -1. */ extern "C" void stopMusicSound(void *sound) {
    /* Dispatch the virtual at vtable slot 0x8 on the sound object, passing -1. */
    struct SoundObj { virtual void v0(int); };
    ((SoundObj *)sound)->v0(-1);
}

extern int sSoundGrabFailCount;
extern char lbl_8033BD58[];
extern "C" void Sound3D_flushQueuedMix(void *, int, int);
extern "C" void Sound3D_zoneUpdate(void *, void *, int);
extern "C" void *initSoundObject(void *, int, int);
extern "C" void Abend_Log(const char *, ...);
extern int sSoundGrabFailCount;
extern "C" void Abend_Log(const char *, ...);
// Reports a sound "grab failed" error, logging the sound name with an incrementing counter.
// Keep the format label array-typed so MWCC emits the original lis/addi address load.
/* Log a sound "grab failed" error: "sound: %08d: grab failed (%s)" with the incrementing sSoundGrabFailCount and the sound name (keep the format label array-typed for the original address load). */ extern "C" void logSoundGrabFailure(int soundName) {
    Abend_Log(lbl_8033BD58, ++sSoundGrabFailCount, soundName);
}

