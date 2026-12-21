// music — music playback ("music: play!", player_music_vol).
// Recovered TU window 0x80209FFC..0x8020A6A4+thunk (see docs/attribution_analysis.md).
// Static-init thunk registerStaticDtorRecord55EDC8 (+ .ctors slot 0x802ED38C) remains in
// auto/text_8020A6A4_.c pending a promotion pass.
#pragma use_lmw_stmw off

extern char musicPlayFlag;
extern const char lbl_8033C308[];
extern void Abend_Log(const char*, ...);
#pragma dont_inline on
/* Stop music playback by clearing the global music-play flag (set by startMusic). */
void stopMusic(void) {
    musicPlayFlag = 0;
}
#pragma dont_inline off

/* Return the global music-play enabled flag (set by startMusic, cleared by stopMusic). */
/* Return the global music-play enabled flag (set by startMusic, cleared by stopMusic). */ char getMusicPlayFlag(void) {
    return musicPlayFlag;
}

extern void *gActiveSongId;
/* Get the index of the music track now playing (compared against the requested track gRequestedSongIdx). */
/* Get the index of the music track now playing (compared against the requested track gRequestedSongIdx). */ int getActiveSongId(void) {
    return (int)gActiveSongId;
}

#include "types.h"

extern f32 gMusicVolumeSetting;
/* Set the global music playback volume (the "Music" setting), read back by getMusicVolumeSetting. */
/* Set the global music playback volume (the "Music" setting), read back by getMusicVolumeSetting. */ void setMusicVolumeSetting(f32 volume) {
    gMusicVolumeSetting = volume;
}

#pragma scheduling invalid_target
/* Music-playback enable: log "music: play!" and set the music-enabled flag. */
/* Enable music playback: log "music: play!" and set the global music-play flag. */ /* Music_Play: log "music: play!" and set the global music-play flag (musicPlayFlag) to 1; paired with stopMusic (stop) and getMusicPlayFlag (status). */ void startMusic(void) {
    Abend_Log(lbl_8033C308);
    musicPlayFlag = 1;
}
#pragma scheduling on

s32 KERNEL_GetTimeMs(void);            /* milliseconds since boot */
extern const char gSetSongIdxFmt[]; /* "music: setting song idx to %d" */
extern s32 gRequestedSongIdx;          /* song index last requested (-1 = no music) */
extern s32 gSongChangeTimeMs;          /* ms stamp of that request; updateMusicPlayback ramps the crossfade from it */

#pragma scheduling invalid_target
/* Requests a song change. When the index differs from the one already pending,
 * log it, make it the pending index (-1 stops the music) and stamp the moment of
 * the switch; updateMusicPlayback crossfades the two music slots over the time elapsed
 * since that stamp. */
/* Request a song change: if the new index differs from the pending one, log it, set the pending song index (-1 stops music), and stamp the change time for the crossfade. */ void musicRequestSong(s32 songIdx) {
    if (songIdx != gRequestedSongIdx) {
        Abend_Log(gSetSongIdxFmt, songIdx);
        gRequestedSongIdx = songIdx;
        gSongChangeTimeMs = KERNEL_GetTimeMs();
    }
}
#pragma scheduling on
s32 removeBgCallback(void*);
s32 releaseResourceSet(void*);
void stopMusicSound();
int sprintf(char*, const char*, ...);
void updateMusicPlayback(void);
extern void WaitForNamedResource(void*);
extern void *initSoundObjectChecked(char*, s32, s32, s32);
extern s32 isResourceSetRegistered(char*);
extern char lbl_8055B570;
extern char lbl_8055B574;
extern const char lbl_8033C2A8[];
extern const char lbl_8033C2B4[];
extern f32 lbl_80563294;
extern f32 lbl_80563298;
extern f32 lbl_8056329C;
extern f32 lbl_805632A0;
extern f32 sMusicDefaultVolume;
extern u8 gMusicEnabled;
extern s8 gMusicSlotLoaded;
extern s32 gMusicSlots[];
extern s32 gSongNames;
extern char gSongPathFormat;

/* Music shutdown: unregister the crossfade callback, stop and release both music slots, free their ".sng" resource sets and clear the slot flags. */ /* Music shutdown: unregister the crossfade callback, release both music slots, reload their audio paths and clear slot flags. */ void shutdownMusicSystem(void) {
    /* Unregister the music callback, release two music slots, reload their paths, and clear related flags. */
    char pathBuffer[64];
    s32 zero;
    s32 *slot;
    s32 *name;
    s8 *flag;
    s32 i;

    removeBgCallback(updateMusicPlayback);
    zero = 0;
    gMusicEnabled = zero;
    slot = gMusicSlots;
    i = 0;
    name = &gSongNames;
    flag = &gMusicSlotLoaded;
    do {
        if (*slot != 0) {
            stopMusicSound((void *)*slot);
            *slot = zero;
        }
        sprintf(pathBuffer, (char *)&gSongPathFormat, *name);
        releaseResourceSet(pathBuffer);
        i += 1;
        *flag = zero;
        slot = (s32 *)((s32)slot + 8);
        name = (s32 *)((s32)name + 4);
        flag = (s8 *)((s32)flag + 1);
    } while (i < 2);
}

/* Return the global music playback volume (the "Music" setting), set by setMusicVolumeSetting and used as the level music plays at. */
/* Return the global music playback volume (the "Music" setting), set by setMusicVolumeSetting and used as the level music plays at. */ f32 getMusicVolumeSetting(void) {
    return gMusicVolumeSetting;
}

s32 freeNewArrayBlock(s32);               /* free an allocation made by operatorNewArray */
s32 releaseCallbackSlot(s32, void*);        /* unregister callback arg1 under handle arg0 */
void stopMusic(void);             /* clear the "music: play!" flag */
void reloadMusicVolumeOption(void);             /* "Music" volume callback */
extern s32 sMusicVolumeCallbackHandle;            /* handle of the volume callback, -1 when none */

/* One of the two music channels of gMusicSlots: the Sound object playing
 * from buffer, a 0x70-byte allocation tagged "mus_buf". */
typedef struct MusicSlot {
    s32 sound;   /* +0x00 Sound object, 0 while nothing is loaded */
    s32 buffer;  /* +0x04 stream buffer the sound plays from */
} MusicSlot;

extern char sMusicBufferTag;
extern char sMusicCallbackName;
extern const char sMusicVolumeKey[];
extern f32 sMusicDefaultVolume;
s32 operatorNewArray(s32, void*);
s32 setFloatOption(s32, void*, f32);
s32 registerReloadCallback(void*, void*);
s32 registerIdentCallback(void*);
extern void handleMusicVolumeEvent(s32, s32);
extern void LoadFloatOption(int, void *, f32 *);
#pragma dont_inline on
/* Registered "Music" volume-change callback: reload the saved music_volume option
 * (defaulting to the current volume) and apply it as the new music volume. */
void reloadMusicVolumeOption(void) {
    f32 newVolume;

    newVolume = getMusicVolumeSetting();
    LoadFloatOption(4, (void *)sMusicVolumeKey, &newVolume);
    setMusicVolumeSetting(newVolume);
}

#pragma push
#pragma scheduling 603
#pragma processor 750
#pragma opt_propagation off
void updateMusicPlayback(void) {
    char buf[0x40];
    s32 *slot;
    u8 *flag;
    s32 *name;
    s32 i;
    s32 diff;
    u8 *obj;
    f32 one;
    f32 scale;
    f32 t;
    s32 zero;
    if (gMusicEnabled != 0) {
        scale = lbl_80563294;
        diff = KERNEL_GetTimeMs() - gSongChangeTimeMs;
        if ((s32)gActiveSongId != gRequestedSongIdx) {
            if (diff >= 0x190 || diff < 0 || (s32)gActiveSongId == -1) {
                gActiveSongId = (void *)(s32)*(volatile s32 *)&gRequestedSongIdx;
            } else {
                t = lbl_80563294 < ((f32)diff / lbl_80563298 - lbl_8056329C) / sMusicDefaultVolume ? lbl_80563294 : ((f32)diff / lbl_80563298 - lbl_8056329C) / sMusicDefaultVolume;
                t = t > lbl_8056329C ? t : lbl_8056329C;
                scale = lbl_80563294 + t * lbl_805632A0;
            }
        }
        slot = gMusicSlots;
        one = lbl_8056329C;
        i = 0;
        flag = (u8 *)&gMusicSlotLoaded;
        name = &gSongNames;
        zero = 0;
        do {
            if (*flag == 0) {
                sprintf(buf, &gSongPathFormat, *name);
                if (isResourceSetRegistered(buf) != 0) {
                    WaitForNamedResource(buf);
                    sprintf(buf, lbl_8033C2A8, *name, zero == 1 ? &lbl_8055B570 : &lbl_8055B574);
                    slot[0] = (s32)initSoundObjectChecked(buf, 0, slot[1], 0x70);
                    Abend_Log(lbl_8033C2B4, i, 0, buf, slot[0]);
                    *flag = 1;
                }
            }
            obj = (u8 *)slot[0];
            if (obj != 0) {
                f32 v = gMusicVolumeSetting * scale;
                if (v != *(f32 *)(obj + 8)) {
                    obj[0x4D] = 1;
                    *(f32 *)(obj + 8) = v;
                }
                if (one != *(f32 *)(obj + 0x64)) {
                    obj[0x6C] = 1;
                    *(f32 *)(obj + 0x64) = one;
                }
                if (one != *(f32 *)(obj + 0x68)) {
                    obj[0x6D] = 1;
                    *(f32 *)(obj + 0x68) = one;
                }
                if (i == (s32)gActiveSongId && (u8)musicPlayFlag != 0) {
                    obj[0x4A] = 0;
                    obj[0x4B] = 1;
                    obj[0x49] = 1;
                } else {
                    obj[0x4A] = 1;
                    obj[0x4C] = 0;
                }
            }
            i++;
            slot += 2;
            flag++;
            name++;
        } while (i < 2);
    }
}
#pragma pop
void initMusicSystem(void) {
    /* Initialize the music system: allocate the two "mus_buf" stream buffers of
       gMusicSlots, clear the play flag and set the default 0.7 music volume,
       register the "music_volume" option and the "Music" volume callback, then
       hook the music volume event handler. */
    MusicSlot *musicSlot;
    s32 slotIndex;
    f32 defaultVolume;
    void *volumeCallback;

    musicSlot = (MusicSlot *)gMusicSlots;
    slotIndex = 0;
    do {
        musicSlot->buffer = operatorNewArray(0x70, (void *)&sMusicBufferTag);
        slotIndex += 1;
        musicSlot++;
    } while (slotIndex < 2);
    defaultVolume = sMusicDefaultVolume;
    musicPlayFlag = 0;
    gMusicVolumeSetting = defaultVolume;
    setFloatOption(4, (void *)sMusicVolumeKey, defaultVolume);
    volumeCallback = (void *)reloadMusicVolumeOption;
    sMusicVolumeCallbackHandle = registerReloadCallback((void *)&sMusicCallbackName, volumeCallback);
    registerIdentCallback((void *)handleMusicVolumeEvent);
}

/* Shut the music system down: clear the "music: play!" flag, unregister the
 * "Music" volume callback and free both "mus_buf" stream buffers, leaving the
 * slots empty for initMusicSystem to fill again. */
void shutdownMusic(void) {
    MusicSlot* musicSlot;
    s32 slotIndex;

    stopMusic();
    releaseCallbackSlot(sMusicVolumeCallbackHandle, reloadMusicVolumeOption);
    sMusicVolumeCallbackHandle = -1;
    musicSlot = (MusicSlot*)gMusicSlots;
    slotIndex = 0;
    do {
        freeNewArrayBlock(musicSlot->buffer);
        slotIndex += 1;
        musicSlot->buffer = 0;
        musicSlot = (MusicSlot*)((s32)musicSlot + 8);
    } while (slotIndex < 2);
}

extern int sprintf(char*, const char*, ...);
extern void queueResourceSetTocLoad(void*);
extern void WaitForNamedResource(void*);
extern void addBgCallback(void*, const char*);
extern const char lbl_8033C2DC[];
extern const char lbl_8033C2F0[];
extern const char lbl_8055B588;
/* Begin UI music playback: reset the active-track and song-request state, preload both .sng tracks, register the crossfade callback under the "music" name, then start the first track. */
void startUIMusic(void) {
#define SONG_PATH_FMT   gSongPathFormat  /* "%s.sng" */
#define SONG_IDS        gSongNames  /* the two song ids, walked as an array */
#define LOADED_FLAGS    gMusicSlotLoaded  /* per-track "toc loaded" byte, walked as an array */
#define PLAYBACK_ON     gMusicEnabled  /* u8: UI music playback enabled */
#define ACTIVE_SONG_ID  gActiveSongId  /* id of the track now playing (0 = none) */
#define SONG_CB_NAME    lbl_8055B588  /* "music": name of the update callback */
#define MSG_BEGIN_UI    lbl_8033C2DC  /* "music: begin UI!" */
#define MSG_LOADING     lbl_8033C2F0  /* "music: loading %s..." */
    struct {
        char songNameBuf[8];
        char pad[0x38];
        char songPathBuf[0x38];
    } local;
    s32 *songIdPtr;
    s8 *loadedFlagPtr;
    s32 trackIdx;
    s32 zero;

    Abend_Log(MSG_BEGIN_UI);
    zero = 0;
    ACTIVE_SONG_ID = (void *)zero;
    trackIdx = zero;
    PLAYBACK_ON = 1;
    songIdPtr = &SONG_IDS;
    loadedFlagPtr = &LOADED_FLAGS;
    gRequestedSongIdx = zero;
    gSongChangeTimeMs = zero;
    do {
        sprintf(local.songPathBuf, &SONG_PATH_FMT, *songIdPtr);
        *loadedFlagPtr = zero;
        Abend_Log(MSG_LOADING, local.songPathBuf);
        queueResourceSetTocLoad(local.songPathBuf);
        trackIdx += 1;
        songIdPtr++;
        loadedFlagPtr++;
    } while (trackIdx < 2);
    addBgCallback(updateMusicPlayback, &SONG_CB_NAME);
    sprintf(local.songNameBuf, &SONG_PATH_FMT, SONG_IDS);
    WaitForNamedResource(local.songNameBuf);
#undef SONG_CB_NAME
#undef MSG_LOADING
#undef MSG_BEGIN_UI
#undef ACTIVE_SONG_ID
#undef PLAYBACK_ON
#undef LOADED_FLAGS
#undef SONG_IDS
#undef SONG_PATH_FMT
}


extern const char lbl_8033C288[];
/* Music event 3 exports the local volume, 1/2 import it, and 0 applies default. */
#pragma cplusplus on
/* Handles music volume events by syncing the global and per-player music volume settings. */
/* Music-volume event handler: event 3 exports the per-player player_music_vol to the global music_volume, events 1/2 import it, event 0 applies the 0.7f default. */ extern "C" void handleMusicVolumeEvent(s32 playerSlot, s32 event) {
#define CONFIG_KEY_MUSIC_VOLUME     sMusicVolumeKey
#define CONFIG_KEY_PLAYER_MUSIC_VOL lbl_8033C288
#define OPTIONS_SECTION_SOUND       4
    f32 volume = 0.7f;
    switch (event) {
    case 3:
        LoadFloatOption(playerSlot + 0xC, (void *)CONFIG_KEY_PLAYER_MUSIC_VOL, &volume);
        setFloatOption(OPTIONS_SECTION_SOUND, (void *)CONFIG_KEY_MUSIC_VOLUME, volume);
        setMusicVolumeSetting(volume);
        break;
    case 1:
    case 2:
        LoadFloatOption(OPTIONS_SECTION_SOUND, (void *)CONFIG_KEY_MUSIC_VOLUME, &volume);
        setFloatOption(playerSlot + 0xC, (void *)CONFIG_KEY_PLAYER_MUSIC_VOL, volume);
        break;
    case 0:
        setFloatOption(OPTIONS_SECTION_SOUND, (void *)CONFIG_KEY_MUSIC_VOLUME, volume);
        setMusicVolumeSetting(volume);
        break;
    }
#undef CONFIG_KEY_MUSIC_VOLUME
#undef CONFIG_KEY_PLAYER_MUSIC_VOL
#undef OPTIONS_SECTION_SOUND
}
#pragma cplusplus reset

#pragma cplusplus reset
