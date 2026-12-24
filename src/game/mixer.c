// mixer — sound mixer incl. null backend ("Null Mixer", "mixer: ...").
// Recovered TU window 0x80208A18..0x80209410+thunk (see docs/attribution_analysis.md).
// Static-init thunk initNoSoundMessageModule (+ .ctors slot 0x802ED380) remains in
// auto/text_80209410_.c pending a promotion pass.
#include "revolution/SC/scapi.h" /* SCSoundMode: the console sound mode */
extern char sNullMixerName[];
extern char sNullMixerVtable[];
extern char sMixerName;
extern void *gSoundModeSetting;
extern int gMixerReloadSlotHandle;
extern char sMixerConfigKey;
extern void *operatorNew(int, void *);
extern void registerIdentCallback(void *);
extern int ConfigGetSCSoundMode(void); /* config.c: the cached SCSoundMode */
extern void createVoiceMixerDevice(void);
extern int registerReloadCallback(int, int);
extern void *memset(void *, int, unsigned int);

extern float baseEffectsVolume;
extern float effectiveMasterVolume;
extern float scaleByVolumeHandles(float);
extern char gMixerVolumeHandles[];

/* Mixer volume-handle table (bss gMixerVolumeHandles): up to 8 named volume handles.
 * A sound subsystem opens one with allocMixerVolumeHandle(name) to scale the master
 * volume, sets its value with setSoundGroupVolume and gives it back with
 * releaseMixerVolumeHandle; scaleByVolumeHandles multiplies the handles that have a name (an empty
 * name means the slot is free) and shutdownMixer dumps the ones still held at
 * shutdown ("mixer: "%s" never destroyed their volume handle").
 * The number of slots in use is the int at +0x40. */
struct MixerVolumeHandle {
    /* 0x0 */ float volume;
    /* 0x4 */ const char *name;
};
#define MIXER_VOLUME_HANDLES ((struct MixerVolumeHandle *)gMixerVolumeHandles)
#define MIXER_VOLUME_HANDLE_COUNT (*(int *)(gMixerVolumeHandles + 0x40))
#define MIXER_VOLUME_HANDLE_MAX 8

extern float maxMixerVolume;
extern float minMixerVolume;
extern void UpdateMasterVolume(float *);

extern void *gSoundQualitySlot;
/* Sound quality (config key "quality"): 0..2, kept in the void* slot gSoundQuality. */
enum SoundQuality {
    SOUND_QUALITY_LOW = 0,
    SOUND_QUALITY_MEDIUM = 1,
    SOUND_QUALITY_HIGH = 2
};
#define gSoundQuality gSoundQualitySlot
extern int gMixerDeviceRegistry[4];
extern char sEffectsVolumeConfigKey[];
/* Messages in the sEffectsVolumeConfigKey string block used by the mixer device registry. */
#define MIXER_BOGUS_NAME_OFF 0x60 /* "Dream 9407," */
#define MIXER_BOGUS_MSG_OFF 0x70  /* "tossing bogus mixer: %s" */
#define MIXER_FULL_MSG_OFF 0x88   /* "too many sound devices: %s" */
#define MIXER_DEVICE_MAX 6
#define MIXER_DEVICES gMixerDeviceRegistry
#define MIXER_DEVICE_COUNT gMixerDeviceRegistry[MIXER_DEVICE_MAX]
#define MIXER_SELECTED_DEVICE gMixerDeviceRegistry[7]
extern char sPlayerSfxVolConfigKey[];
extern char sQualityConfigKey;
extern void LoadFloatOption(int, void *, float *);
extern void setFloatOption(int, void *, float);
extern void LoadIntOptionValue(int, void *, void *);
extern void SetEffectsVolume(float);
extern void SetSoundQuality(int);
#pragma scheduling invalid_target
#pragma push
#pragma inline_depth(0)
/* Return the input volume scaled by the stored volume of every active mixer
 * volume handle: MIXER_VOLUME_HANDLE_COUNT slots are in use out of at most
 * MIXER_VOLUME_HANDLE_MAX, and a slot contributes only when its name pointer is set. */
/* Scale a volume by the stored volume of every in-use mixer volume handle (MIXER_VOLUME_HANDLE_COUNT slots; an unset name means the slot is free). */ float scaleByVolumeHandles(float baseVolume) {
    struct MixerVolumeHandle *handles = MIXER_VOLUME_HANDLES;
    int count = MIXER_VOLUME_HANDLE_COUNT;
    int i;

    for (i = 0; i < count; i++) {
        if (handles[i].name != 0) {
            baseVolume *= handles[i].volume;
        }
    }
    return baseVolume;
}

/* Recompute the effective master volume from the base effects volume and all active mixer volume handles; the pointer argument is unused. */ void UpdateMasterVolume(float *unusedVolume) {
    effectiveMasterVolume = scaleByVolumeHandles(baseEffectsVolume);
}

void ReloadMixerSettings(void) {
    /* Reload the saved [SOUND] "effects_volume" and "quality" options and apply them. */
#define CONFIG_KEY_EFFECTS_VOLUME sEffectsVolumeConfigKey
#define CONFIG_KEY_QUALITY sQualityConfigKey
#define OPTIONS_SECTION_SOUND 4
    LoadFloatOption(OPTIONS_SECTION_SOUND, CONFIG_KEY_EFFECTS_VOLUME, &baseEffectsVolume);
    SetEffectsVolume(baseEffectsVolume);
    LoadIntOptionValue(OPTIONS_SECTION_SOUND, &CONFIG_KEY_QUALITY, &gSoundQuality);
    SetSoundQuality((int)gSoundQuality);
#undef OPTIONS_SECTION_SOUND
#undef CONFIG_KEY_QUALITY
#undef CONFIG_KEY_EFFECTS_VOLUME
}

#pragma pop

/* Identity-event callback: keeps the player-specific "player_sfx_vol" setting in sync
 * with the global "effects_volume".  Event 0 resets effects volume to the default,
 * event 3 loads the player's value into effects, events 1/2 copy effects back to the player. */
/* Identity-event callback: keeps the player's "player_sfx_vol" setting in sync with the global "effects_volume" (0 resets, 3 loads player value, 1/2 copy effects back). */ void identEventCallback(int playerSlot, int event) {
#define CONFIG_KEY_EFFECTS_VOLUME sEffectsVolumeConfigKey
#define CONFIG_KEY_PLAYER_SFX_VOL sPlayerSfxVolConfigKey
#define OPTIONS_SECTION_SOUND     4
    float volume = 1.0f;
    switch (event) {
    case 3:
        LoadFloatOption(playerSlot + 12, CONFIG_KEY_PLAYER_SFX_VOL, &volume);
        setFloatOption(OPTIONS_SECTION_SOUND, CONFIG_KEY_EFFECTS_VOLUME, volume);
        SetEffectsVolume(volume);
        break;
    case 1:
    case 2:
        LoadFloatOption(OPTIONS_SECTION_SOUND, CONFIG_KEY_EFFECTS_VOLUME, &volume);
        setFloatOption(playerSlot + 12, CONFIG_KEY_PLAYER_SFX_VOL, volume);
        break;
    case 0:
        setFloatOption(OPTIONS_SECTION_SOUND, CONFIG_KEY_EFFECTS_VOLUME, volume);
        SetEffectsVolume(volume);
        break;
    }
#undef CONFIG_KEY_EFFECTS_VOLUME
#undef CONFIG_KEY_PLAYER_SFX_VOL
#undef OPTIONS_SECTION_SOUND
}

/* Names the mixer start-up works with.  The device registry (gMixerDeviceRegistry) is
 * MIXER_DEVICE_MAX device pointers, the number registered at +0x18 and the
 * selected device at +0x1C; the selected device doubles as the "mixer" option,
 * so the options module reads and writes that field directly. */
#define gSoundMode (*(int *)&gSoundModeSetting)     /* the sound mode the mixer runs in */
#define NULL_MIXER_NAME sNullMixerName           /* "Null Mixer": operator-new tag */
#define NULL_MIXER_VTABLE sNullMixerVtable         /* the null backend's vtable */
#define CONFIG_KEY_MIXER sMixerConfigKey          /* "mixer": the selected device */
#define CONFIG_KEY_EFFECTS_VOLUME sEffectsVolumeConfigKey /* "effects_volume" */
#define CONFIG_KEY_QUALITY sQualityConfigKey          /* "quality": the sound quality */
#define DEFAULT_EFFECTS_VOLUME maxMixerVolume    /* 1.0f */
#define MIXER_CALLBACK_NAME sMixerName       /* "Mixer": the reload hook's name */
#define gMixerReloadSlot gMixerReloadSlotHandle          /* that hook's slot, freed on shutdown */
#define MIXER_SELECTED_OFFSET 0x1C             /* registry field holding the index */
#define OPTIONS_SECTION_SOUND 4                /* the [SOUND] options section */

#pragma push
#pragma inline_depth(0)
/* Publish the configured sound mode, optionally register the null and voice
 * mixer backends, then load saved mixer settings and install the hooks. */
void initSoundMixer(int initBackends) {
    int soundMode = (int)ConfigGetSCSoundMode();
    switch (soundMode) {
    default:
    case SC_SND_STEREO:
        gSoundMode = SC_SND_STEREO;
        break;
    case SC_SND_SURROUND:
        gSoundMode = SC_SND_SURROUND;
        break;
    case SC_SND_MONO:
        gSoundMode = SC_SND_MONO;
        break;
    }
    MIXER_VOLUME_HANDLE_COUNT = 0;
    if (initBackends != 0) {
        void *nullMixer;
        int *registry;
        int count;

        memset((void *)MIXER_DEVICES, 0, 0x20);
        nullMixer = operatorNew(0x10, NULL_MIXER_NAME);
        if (nullMixer != 0) {
            *(void **)nullMixer = NULL_MIXER_VTABLE;
            memset((char *)nullMixer + 4, 0, 0xC);
        }
        registry = (int *)MIXER_DEVICES;
        registry[registry[MIXER_DEVICE_MAX]] = (int)nullMixer;
        count = registry[MIXER_DEVICE_MAX];
        registry[MIXER_DEVICE_MAX] = count + 1;
        createVoiceMixerDevice();
    }
    {
        int *registry = (int *)MIXER_DEVICES;
        int selected;

        LoadIntOptionValue(OPTIONS_SECTION_SOUND, &CONFIG_KEY_MIXER,
                    (char *)registry + MIXER_SELECTED_OFFSET);
        selected = registry[MIXER_DEVICE_MAX + 1];
        if (selected < 0 || selected >= registry[MIXER_DEVICE_MAX])
            *(int *)((char *)MIXER_DEVICES + MIXER_SELECTED_OFFSET) = 0;
    }
    setFloatOption(OPTIONS_SECTION_SOUND, CONFIG_KEY_EFFECTS_VOLUME, DEFAULT_EFFECTS_VOLUME);
    ReloadMixerSettings();
    gMixerReloadSlot = registerReloadCallback((int)&MIXER_CALLBACK_NAME, (int)ReloadMixerSettings);
    registerIdentCallback((void *)identEventCallback);
}
#pragma pop
/* Deleting-destructor helper: free the object through operator delete when deleteFlag is positive, then return it. */ /* Deleting-destructor helper: free the object through operator delete (fn_80128668) when deleteFlag is positive, then return it. */ int deleteMixerObjectAndReturn(int object, int deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Return the number of registered sound devices in the mixer registry. */
/* Return the number of registered sound devices in the mixer registry. */ int GetMixerDeviceCount(void) { return MIXER_DEVICE_COUNT; }

int GetMixerDevice(int index) {
    /* Return the sound-device handle registered at the given slot of the mixer
     * device registry; its vtable getName sits at +0xC. */
    return MIXER_DEVICES[index];
}

/* Set the index of the currently selected mixer device. */
/* Select the active mixer backend by its index in the device registry (0 = null mixer); this field doubles as the saved "mixer" config option. */ void SetSelectedMixerDevice(int deviceIndex) { MIXER_SELECTED_DEVICE = deviceIndex; }

/* Return the index of the currently selected mixer device. */
/* Return the index of the currently selected mixer device. */ int GetSelectedMixerDevice(void) { return MIXER_SELECTED_DEVICE; }

extern const char sMixerHandleLeakedMsg[];
extern char sMixerConfigKey;
extern int gMixerReloadSlotHandle;
extern void Abend_Panic(const char *, ...);
extern void setIntOption(int, void *, int);
extern void releaseCallbackSlot(int, void (*)(void));
#pragma scheduling default
#pragma cplusplus on
extern "C" const char sMixerHandleLeakedMsg[];
extern "C" char sMixerConfigKey;
extern "C" int gMixerReloadSlotHandle;
extern "C" void Abend_Panic(const char *, ...);
extern "C" void setIntOption(int, void *, int);
extern "C" void releaseCallbackSlot(int, void (*)(void));
#pragma cplusplus reset
#pragma scheduling default
#pragma cplusplus on
extern "C" void shutdownMixer(int closeDevices) {
    /* Mixer shutdown: report every volume handle still held by a sound group,
     * optionally close all registered sound devices, then persist the selected
     * device ("mixer"), the effects volume and the sound quality ("quality") to
     * config and give the settings-reload callback slot back. */
    void **deviceIt;
    void *device;
    struct MixerVolumeHandle *handleIt = MIXER_VOLUME_HANDLES;
    const char *handleName;
    int i = 0;
    int j;

    while (i < MIXER_VOLUME_HANDLE_COUNT) {
        handleName = handleIt->name;
        if (handleName != 0) {
            Abend_Panic(sMixerHandleLeakedMsg, handleName);
        }
        handleIt++;
        i++;
    }

    if (closeDevices != 0) {
        deviceIt = (void **)MIXER_DEVICES;
        j = 0;
        while (j < MIXER_DEVICE_COUNT) {
            device = *deviceIt;
            if (device != 0) {
                struct SoundDevice {
                    virtual void close(int);
                };
                ((struct SoundDevice *)device)->close(1);
            }
            deviceIt++;
            j++;
        }
    }

    setIntOption(OPTIONS_SECTION_SOUND, &CONFIG_KEY_MIXER, MIXER_SELECTED_DEVICE);
    setFloatOption(OPTIONS_SECTION_SOUND, CONFIG_KEY_EFFECTS_VOLUME, baseEffectsVolume);
    setIntOption(OPTIONS_SECTION_SOUND, &CONFIG_KEY_QUALITY, (int)gSoundQuality);
    releaseCallbackSlot(gMixerReloadSlot, ReloadMixerSettings);
}

#pragma cplusplus on
extern "C" int strncmp(const char *, const char *, unsigned int);
extern "C" void Abend_Log(const char *, ...);
/* Register one sound-mixer backend ("Null Mixer", "Voice Mixer", ...) in the
 * mixer's device registry (real name: Mixer_RegisterDevice). The registry holds
 * at most MIXER_DEVICE_MAX (6) device pointers at gMixerDeviceRegistry (+0x18 is the
 * count). A device whose name matches the hard-coded bogus name, and any device
 * past the 6th, is refused with a message and destroyed. mode 0 registers the
 * device as it stands; mode 1 registers it only if its startup method (+0x18)
 * succeeds, and immediately runs its shutdown method (+0x24) again. */
extern "C" void RegisterMixerDevice(void *devicePtr, int mode) {
    /* Sound-mixer backend interface.  CodeWarrior reserves the first two vtable
       slots for the deleting and complete destructors, so the first method
       declared here lands at +0x8; the two backends in the game implement this
       table ("Null Mixer" sNullMixerVtable, "Voice Mixer" gVoiceMixerVtable). */
    struct MixerDevice {
        virtual void close(int deleteObject);  /* 0x8 deleting destructor */
        virtual const char *name();            /* 0xC backend name */
        virtual void reset();                  /* 0x10 clear the backend's voice state */
        virtual int method14();                /* 0x14 */
        virtual int begin();                   /* 0x18 start the backend, 1 on success */
        virtual void *createSound();           /* 0x1C allocate a Sound from this backend */
        virtual void update();                 /* 0x20 per-frame tick */
        virtual void end();                    /* 0x24 shut the backend down */
    };
    MixerDevice *device = (MixerDevice *)devicePtr;
    const char *messages = sEffectsVolumeConfigKey; /* string pool; the registry messages sit past the config keys */
    int registerDevice;
    unsigned int count;

    if (strncmp(device->name(), messages + MIXER_BOGUS_NAME_OFF, 0xB) == 0) {
        Abend_Log(messages + MIXER_BOGUS_MSG_OFF, device->name());
        if (devicePtr != 0) {
            device->close(1);
        }
    } else {
        count = (unsigned int)MIXER_DEVICE_COUNT;
        if (count < MIXER_DEVICE_MAX) {
            registerDevice = mode == 0;
            if (mode == 1 && device->begin() != 0) {
                registerDevice = 1;
                device->end();
            }
            if (registerDevice != 0) {
                MIXER_DEVICES[MIXER_DEVICE_COUNT++] = (int)devicePtr;
            } else if (devicePtr != 0) {
                device->close(1);
            }
        } else {
            Abend_Log(messages + MIXER_FULL_MSG_OFF, device->name());
            if (devicePtr != 0) {
                device->close(1);
            }
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus reset
/* Return the effective master volume (relative to the configured effects volume), recomputed by UpdateMasterVolume from the active mixer volume handles. */
/* Returns the effective master volume (relative to the configured effects volume), recomputed by UpdateMasterVolume from the active mixer volume handles. */ float getEffectiveMasterVolume(void) {
    return effectiveMasterVolume;
}

#pragma cplusplus on
#define gEffectsVolume baseEffectsVolume
#define MIN_EFFECTS_VOLUME minMixerVolume
#define CONFIG_KEY_EFFECTS_VOLUME sEffectsVolumeConfigKey
void SetEffectsVolume(float volume) {
    /* Clamp the effects volume to [0,1], publish it to config under "effects_volume", then recompute the effective master volume. */
    float clamped = 1.0f < volume ? 1.0f : volume;
    clamped = clamped > MIN_EFFECTS_VOLUME ? clamped : MIN_EFFECTS_VOLUME;
    gEffectsVolume = clamped;
    setFloatOption(4, CONFIG_KEY_EFFECTS_VOLUME, (float)(double)clamped);
    ((void (*)(void))UpdateMasterVolume)();
}
#undef CONFIG_KEY_EFFECTS_VOLUME
#undef MIN_EFFECTS_VOLUME
#undef gEffectsVolume
#pragma cplusplus reset
/* Set the sound-quality setting (config "quality"): accept values 0..2, reset to low otherwise. */
/* Set the sound-quality setting (config "quality"): values 0..2 are accepted, anything else resets it to low. */ void SetSoundQuality(int quality) {
    if (quality >= SOUND_QUALITY_LOW && quality <= SOUND_QUALITY_HIGH) {
        gSoundQuality = (void *)quality;
        return;
    }
    gSoundQuality = 0;
}

/* Get the current sound-quality setting (config "quality", 0..2). */
/* Get the current sound-quality setting (config key "quality", value 0..2 as stored by SetSoundQuality); like getSoundMode it is kept in a void* slot. */ void* getSoundQuality(void) {
    return gSoundQuality;
}

extern void Abend_Log(const char *, ...);
extern const char sMixerSetSoundModeNoopMsg[];
#define MIXER_SET_SOUND_MODE_NOOP_MSG sMixerSetSoundModeNoopMsg /* "mixer: MixerSetSoundMode is a NOOP" */
#pragma scheduling invalid_target
/* Null mixer's sound-mode setter: does nothing but log that the requested sound mode is ignored. */
void NullMixerSetSoundMode(void) {
    Abend_Log(MIXER_SET_SOUND_MODE_NOOP_MSG);
}
#undef MIXER_SET_SOUND_MODE_NOOP_MSG
extern void *gSoundModeSetting;
/* Get the configured sound mode (0/1/2, set in initSoundMixer from config). */
/* Get the configured sound mode (0/1/2, set in initSoundMixer from config). */ int getSoundMode(void) {
    return gSoundMode;
}

/* Open a mixer volume handle for `soundName`, initialized to full volume (1.0f);
 * return the new handle, or NULL when all MIXER_VOLUME_HANDLE_MAX slots are in
 * use. */
void *allocMixerVolumeHandle(const char *soundName) {
    struct MixerVolumeHandle *table = MIXER_VOLUME_HANDLES;
    int slotIndex = MIXER_VOLUME_HANDLE_COUNT;
    void *handle;
    handle = 0;
    if (((unsigned int)MIXER_VOLUME_HANDLE_COUNT) < MIXER_VOLUME_HANDLE_MAX) {
        MIXER_VOLUME_HANDLE_COUNT = MIXER_VOLUME_HANDLE_COUNT + 1;
        handle = (char *)table + slotIndex * 8;
        *(const char **)((char *)handle + 4) = soundName;
        *(float *)((char *)table + slotIndex * 8) = maxMixerVolume;
    }
    return handle;
}

#pragma push
#pragma inline_depth(0)
#pragma scheduling invalid_target
/* Release a mixer volume handle: free its table slot, drop unused slots from the
 * end of the table, recompute the effective master volume, and null the caller's
 * pointer so releasing it twice does nothing. */
void releaseMixerVolumeHandle(void **handlePtr) {
    if (*handlePtr != 0) {
        ((struct MixerVolumeHandle *)*handlePtr)->name = 0;
        while (MIXER_VOLUME_HANDLE_COUNT > 0) {
            if (MIXER_VOLUME_HANDLES[MIXER_VOLUME_HANDLE_COUNT - 1].name != 0)
                break;
            MIXER_VOLUME_HANDLE_COUNT = MIXER_VOLUME_HANDLE_COUNT - 1;
        }
        ((void (*)(void))UpdateMasterVolume)();
        *handlePtr = 0;
    }
}
#pragma scheduling on
#pragma pop

#pragma push
#pragma inline_depth(0)
/* Clamp a mixer volume handle's level to [minMixerVolume, maxMixerVolume], store it and recompute the effective master volume. */ void setSoundGroupVolume(float *handleVolume, float volume) {
    /* Clamp a mixer volume handle's level to [minMixerVolume, maxMixerVolume]
     * (0.0f..1.0f), store it, and recompute the effective master volume. */
    if (handleVolume != 0) {
        float clampedVolume = maxMixerVolume < volume ? maxMixerVolume : volume;
        clampedVolume = clampedVolume > minMixerVolume ? clampedVolume : minMixerVolume;
        *handleVolume = clampedVolume;
        UpdateMasterVolume(handleVolume);
    }
}
#pragma pop

extern float maxMixerVolume;
extern float minMixerVolume;
extern float scaleByVolumeHandles(float);
extern void UpdateMasterVolume(float *);
extern int fn_80128668(void);
#pragma push
#pragma inline_depth(0)
/* Overall mixer gain for voices: scales the full-volume maxMixerVolume by every active mixer volume handle; VoiceMixerDevice_Update stores the result as gMasterVolume. */ float computeOverallMixerGain(void) {
    return scaleByVolumeHandles(maxMixerVolume);
}
#pragma pop

/* CodeWarrior deleting-destructor helper: free a non-null object via operator delete when deleting, then return the object. */
/* Deleting-destructor helper: frees the mixer object via operator delete (fn_80128668) when deleteFlag > 0, then returns it. */ int freeMixerObjectIfDeleting(int object, int deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Trivial mixer stub: always reports 0 (false); no source callers found, likely a backend option/callback placeholder. */ int alwaysFalseMixerStub(void) {
    // Trivial mixer helper stub; always reports 0 (false).
    return 0;
}

extern float baseEffectsVolume;
extern void LoadIntOptionValue(int, void *, void *);
#pragma scheduling on
/* Return the text of the "Sound:NoSound" message: resolve the lazy record when its
   generation is stale, then hand back its cached value. */
int getNoSoundMessageText(void) {
    struct MessageRecord { int pad; int value; unsigned int version; };
    extern struct MessageRecord gNoSoundMessageRecord;
    extern unsigned int cacheGeneration;
    extern void resolveLocalizedMessage(struct MessageRecord *);
    struct MessageRecord *record = &gNoSoundMessageRecord;
    if (record->version != cacheGeneration)
        resolveLocalizedMessage(record);
    return gNoSoundMessageRecord.value;
}
/* Trivial mixer helper: returns the supplied value advanced by 4. */
/* Null Mixer device method, slot +0x10 (reset) of the Null Mixer vtable (sNullMixerVtable); the Voice backend's slot is VoiceSound_ResetState. The null backend keeps no voice state, so this just returns its argument advanced 4 bytes (the state block's count-slot offset). */ int resetNullMixerVoiceState(int statePtr) { return statePtr + 4; }

/* Trivial mixer helper: always reports 1 (boolean true / success). Identical to alwaysTrueMixerStub2. */
/* Constant-true mixer slot stub: always reports 1 (success/true); its sibling slot method alwaysTrueMixerStub2 does the same. */ int alwaysTrueMixerStub(void) { return 1; }

/* Null-backend virtual stub: always reports true (1). */
/* Null-mixer vtable slot (0x80209270): always reports true, like alwaysTrueMixerStub before it. */ int alwaysTrueMixerStub2(void) { return 1; }

/* Null-mixer backend device method, slot +0x20 of the Null Mixer vtable
 * (sNullMixerVtable), just past its createSound (+0x1C, Sound_CreateNullSource
 * SoundCreateNullSource).  Slot +0x20 is the mixer's per-frame tick -- the voice backend
 * implements it as VoiceMixerDevice_Update, which walks its sound list and updates every
 * playing sound.  The null backend has no sounds and no hardware to act on, so
 * this method does nothing; nullMixerDeviceNoopSlot24 is the same no-op for slot +0x24
 * (the voice backend's shutdown/release-all, endVoiceMixer). */
/* Null Mixer's slot +0x20 method (the mixer per-frame tick): no sounds, no hardware, so it does nothing. */ void nullMixerDeviceNoopSlot20(void) {
	return;
}

/* Null Mixer device method, slot +0x24 of the "Null Mixer" vtable (sNullMixerVtable).
 * The voice backend's slot +0x24 (endVoiceMixer) reports every sound still left in
 * its 512-entry sound list at shutdown and frees that list; the null backend
 * allocates no list and has no hardware to stop, so there is nothing to release. */
/* Null Mixer's slot +0x24 method (the voice backend's shutdown/release-all): nothing to release. */ void nullMixerDeviceNoopSlot24(void) {

}

extern void *operatorNew(int, void *);
extern char sNullSoundName[];
extern char sNullSoundVtable[];
/* Allocate a 12-byte "Null Sound" object: on success install its vtable and set value 3. */
void SoundCreateNullSource(void) {
#define sNullSoundTag sNullSoundName
#define sNullSoundVTable sNullSoundVtable
    struct Obj { void *vtable; int pad; int value; };
    struct Obj *soundObj = (struct Obj *)operatorNew(12, sNullSoundTag);

    if (soundObj) {
        soundObj->vtable = sNullSoundVTable;
        soundObj->value = 3;
    }
#undef sNullSoundTag
#undef sNullSoundVTable
}

/* CodeWarrior deleting-destructor (D0) thunk: when the delete flag is positive,
 * free a non-null object through operator delete (fn_80128668), then return the
 * object pointer. */
/* Deleting-destructor (D0) thunk: when deleteFlag is positive, free the non-null object through the ring free helper (fn_80128668), then return it. */ int deleteMixerObjectAndReturn2(int object, int deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Trivial mixer helper: always reports 1 (boolean true / success). */
/* Constant-true mixer device slot stub: always reports 1 (true/success); no C caller, reached only through the device's method table. */ int alwaysTrueMixerDeviceStub(void) { return 1; }

extern int KERNEL_GetTimeMs(void);
/* Shared layout of the sound-timer objects manipulated by the helpers below. */
struct SoundTimer {
    /* 0x0 */ int unused;
    /* 0x4 */ int startTime; /* ms stamp, from KERNEL_GetTimeMs */
    /* 0x8 */ int state;     /* 1 = running, 2 = stopped/paused, 3 = expired */
};
enum SoundTimerState {
    SOUND_TIMER_RUNNING = 1,
    SOUND_TIMER_STOPPED = 2,
    SOUND_TIMER_EXPIRED = 3
};
/* RealName: SoundTimer_Start — begins/restarts a sound timer: record the current
 * millisecond count (kernel clock KERNEL_GetTimeMs) as its start time (+4) and set
 * the state to running (1) at +8. This layout is shared by the nearby timer helpers. */
/* Start a sound timer: stamp its start time (+4) with the kernel millisecond clock and set its state (+8) to running (1). */ /* SoundTimer_Start: begin/restart a sound timer by stamping its start time at +4 with the kernel millisecond clock (KERNEL_GetTimeMs) and setting its state to running (1) at +8. */ void soundTimerStart(void *timer) {
#define startTime ((int *)((char *)timer + 4))
#define state ((int *)((char *)timer + 8))
    *startTime = KERNEL_GetTimeMs();
    *state = 1;
#undef state
#undef startTime
}

/* Start/restart a sound timer: stamp the start time at +4 with KERNEL_GetTimeMs and set the state to running (1) at +8. Same layout as soundTimerStart and checkSoundTimer. */ void startSoundTimer(void *timer) {
#define startTime ((int *)((char *)timer + 4))
#define state ((int *)((char *)timer + 8))
    *startTime = KERNEL_GetTimeMs();
    *state = 1;
#undef startTime
#undef state
}

void SoundTimer_Expire(void *timer) {
    /* Expire a sound timer: mark its state word at +8 as expired (3). */
    *(int *)((char *)timer + 8) = 3;
}

void SoundTimer_Stop(void *timer) {
    /* Pause a sound timer by setting its state word (+8) to the stopped/paused state (2). */
    ((struct SoundTimer *)timer)->state = SOUND_TIMER_STOPPED;
}

void SoundTimer_SetRunning(void *timer) {
    /* Start a sound timer running: set its state word at +8 to 1 (running). */
    *(int *)((char *)timer + 8) = 1;
}

/* Expire the sound timer (state 3) if 2000 ms passed since its start; return its state. */ int checkSoundTimer(void *timer) {
    /* Sound-timer check: if 2000 ms have passed since its start time, expire it (state 3); return its state. */
#define startTime ((int *)((char *)timer + 4))
#define state ((int *)((char *)timer + 8))
    if (*startTime + 0x7D0 < KERNEL_GetTimeMs()) {
        *state = 3;
    }
    return *state;
#undef startTime
#undef state
}

/* The rest of the "Null Sound" vtable (sNullSoundVtable): the sound's control methods.
 * A null sound is bookkeeping only -- a state word and a timer -- so every control
 * the voice backend (vtable lbl_8033C3F4) implements on its VoiceSnd does nothing
 * here.  Each stub below is marked with its vtable slot and the voice backend's
 * method for that slot. */
/* Null Sound's slot +0x30 set-rate method (voice backend voiceSndSetRate): a null sound has no rate, so it does nothing. */ void nullSoundSetRateStub(void) { /* +0x30 set rate    (voice: voiceSndSetRate, VoiceSnd+0x24) */

}

/* +0x3C set pan: the voice backend (voiceSndSetPan) stores it in VoiceSnd+0x20, which
 * its mixer tick then splits between the two channels; a null sound has no
 * channels to place, so it ignores the value. */
/* Null Sound vtable slot +0x3C set-pan method: a null sound has no channels to place, so it ignores the value. */ void nullSoundSetPanStub(void) {

}

/* Null Sound method, slot +0x40 of the "Null Sound" vtable (sNullSoundVtable): set the
 * sound's surround pan.  The voice backend's slot +0x40 (voiceSndSetSurroundPan) stores it in
 * VoiceSnd+0x28, which its mixer tick hands to the voice's surround-pan setter; a
 * null sound has no voice to hand it to, so it ignores the value. */
/* Null Sound's slot +0x40 set-surround-pan method (voice backend: voiceSndSetSurroundPan): a null sound has no voice to place, so it does nothing. */ void nullSoundSetSurroundPanStub(void) {

}

/* Null Sound method, slot +0x34 of the "Null Sound" vtable (sNullSoundVtable): set the
 * sound's volume.  The voice backend's slot +0x34 (voiceSndSetVolume) stores it in
 * VoiceSnd+0x1C, which its mixer tick multiplies with the sound group's volume to
 * get the voice gain; a null sound plays nothing, so it ignores the value. */
/* Null Sound vtable slot +0x34 (set volume): a null sound plays nothing, so it ignores the value. */ void nullSoundSetVolumeStub(void) {

}

/* +0x38 a sound query the voice backend answers "no" to as well (voiceSndFalseQueryStub). */
/* Null Sound method, vtable slot +0x38 (sNullSoundVtable): a sound query that always answers 0; the voice backend's slot voiceSndFalseQueryStub answers 0 as well. */ int nullSoundFalseQueryStub(void) {
    return 0;
}

/* "Null Sound" (the null mixer backend's Sound object, vtable sNullSoundVtable),
 * vtable slot +0x54 Set3D: hand the sound its 3D placement.  A null sound is
 * bookkeeping only -- a vtable, a timer and a state word -- so there is no
 * position to store.  The voice backend never implemented the method either:
 * its SndVoice slot +0x54 (SndVoice_Set3D) only reports "SndVoice::Set3D", while
 * the null backend does not even report. */
/* Null Sound's slot +0x54 Set3D method: a null sound has no placement to store, so it does nothing. */ void nullSoundSet3DStub(void) {

}

/* "Null Sound" (the null mixer backend's Sound object, vtable sNullSoundVtable),
 * vtable slot +0x58: the Sound interface method between Set3D (+0x54) and
 * setParam (+0x5C).  No recovered game code calls it through a sound, and the
 * voice backend's SndVoice leaves the same slot empty as well (voiceSndSlot58Stub),
 * so the null sound has nothing to do here either. */
/* Null Sound's slot +0x58 method (between Set3D and setParam): nothing calls it; the voice backend leaves it empty too. */ void nullSoundSlot58Stub(void) {

}

/* "Null Sound" (the null mixer backend's Sound object, vtable sNullSoundVtable),
 * vtable slot +0x5C setParam: take the parameter block a Sound3D queued at
 * Sound3D+0x50.  Sound3D::update (Sound3D_update) hands it over once and clears
 * the queue.  A null sound has no mix parameters to receive, and the voice
 * backend's SndVoice slot +0x5C (voiceSndSetParamStub) ignores the block as well. */
/* Null Sound's slot +0x5C setParam: a null sound has no mix parameters, so it ignores the queued block. */ void nullSoundSetParamStub(void *paramBlock) {

}
extern void *operatorNew(int, void *);
extern char sNullSoundName[];
extern char sNullSoundVtable[];
