// musprerace — pre-race music (mus_prerace.sng, goalline.sfx).
// Recovered TU window 0x8020C140..0x8020CA28+thunk (see docs/attribution_analysis.md).
// Static-init thunk registerStaticDtorRecord55EE30 (+ .ctors slot 0x802ED398) remains in
// auto/text_8020CA28_.c pending a promotion pass.
#include <types.h>
#pragma paired_single off

__declspec(section ".data") extern s32 sPreRaceTrackTable;
__declspec(section ".data") extern s32 sPreRaceSongName;
extern s32 *sPreRaceSngName;
extern s32 *sPostRaceSngName;
extern s8 gSelectedSongReady;
extern s8 gPreRaceSngReady;
extern s8 gPostRaceSngReady;
extern f32 lbl_805632DC;
extern void WaitForNamedResource(s32 *);
extern s32 isResourceSetRegistered(s32 *);
extern s32 isSaveStateClear(void);
extern void clearHeapVerboseFlag(void);
extern void setHeapVerboseFlag(void);
extern void notifyMixerOfResource(s32 *);

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;
typedef double f64;

extern f32 getMusicVolumeSetting(void);
extern void stopTrackMusic(void);
extern void reapplyPreRaceTrackVolumes(void);

extern s32 lbl_8055EE3C;
extern s8 lbl_8055EE40;
extern s8 lbl_8055EE44;
extern s8 gTrackSelectionIndex;
extern s8 gTrackSelectionLock;
extern f32 lbl_8055EE48;
extern f32 lbl_8055EE4C;
extern f32 lbl_8055EE50;
extern f32 lbl_8055EE54;
extern f32 lbl_805632F0;
extern s8 lbl_8055EE58;
extern f32 lbl_805632D8;
extern f32 lbl_805632E0;
extern f64 lbl_805632E8;
extern void trackMusicSetMasterVolumeThunk(f32);
extern s32 getOverlayFadeValue(void);

extern void initTrackMusic(void);
extern s32 createSoundObject(const char *, s32);
extern const char lbl_8033C5FC[];
extern s32 gGoallineSound;
#pragma scheduling invalid_target
#pragma push
#pragma processor 750
/* Reapply the music volume state to the track-music master and the three pre-race track
 * sound objects (the +0x20 handles of the sPreRaceTrackTable entries).  The level is the
 * music-volume setting (lbl_8055EE48) times the master fade (lbl_8055EE4C); with the EE58
 * audio-mode flag set the objects are written to lbl_805632DC, otherwise the per-frame
 * ramp (lbl_8055EE54, further faded by the overlay while the track selection is locked)
 * scales it and the result is written to each object's +8 with the +0x4D changed flag,
 * additionally scaled by lbl_805632D8 while the audio-active flag (lbl_8055EE40) is set. */
void reapplyPreRaceTrackVolumes(void) {
    f32 factor;
    f32 masterVol;
    f32 objVol;
    f32 rampVol;
    f32 muteVol;
    s32 *base;
    s32 ctr;
    void *obj;
    int k;
    masterVol = lbl_8055EE48 * lbl_8055EE4C;
    if ((u8)lbl_8055EE58 != 0) {
        if ((u8)lbl_8055EE40 != 0)
            masterVol = lbl_805632D8 * masterVol;
        trackMusicSetMasterVolumeThunk(masterVol);
        muteVol = lbl_805632DC;
        for (k = 0; k < 3; k++) {
            obj = *(void **)((char *)&sPreRaceTrackTable + 0x20 + k * 0x24);
            if (obj != 0 && muteVol != *(f32 *)((char *)obj + 8)) {
                *(char *)((char *)obj + 0x4D) = 1;
                *(f32 *)((char *)obj + 8) = muteVol;
            }
        }
    } else {
        rampVol = masterVol * lbl_8055EE54;
        if ((u8)gTrackSelectionLock != 0)
            rampVol *= (f32)(0xFF - getOverlayFadeValue()) / lbl_805632E0;
        trackMusicSetMasterVolumeThunk(lbl_805632DC);
        factor = lbl_805632D8;
        base = &sPreRaceTrackTable;
        {
            s32 *end = base + 27;
            do {
                void * __restrict sound = *(void **)((char *)base + 0x20);
                if (sound != 0) {
                    if ((u8)lbl_8055EE40 != 0)
                        objVol = factor * rampVol;
                    else
                        objVol = rampVol;
                    if (objVol != *(f32 *)((char *)sound + 8)) {
                        *(char *)((char *)sound + 0x4D) = 1;
                        *(f32 *)((char *)sound + 8) = objVol;
                    }
                }
                base += 9;
            } while (base < end);
        }
    }
}
#pragma pop

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Load the three pre-race/post-race song sounds: reset the audio-active flag and the fade
 * state (master volume = saved setting, fade = 1.0), then for each of the three track-table
 * slots whose song resource set is registered but not yet ready, wait for the named resource,
 * notify the mixer, create the slot's sound object (when the slot names one) and stamp the
 * initial volume (lbl_805632DC) into its +0x64/+0x68 fields with the +0x6C/+0x6D changed
 * flags, mark the slot ready, and finally reapply the track volumes. */
void loadPreRaceSongSounds(void) {
    s32 *sel;
    s32 *base;
    s32 idx;
    u8 *flag;
    s32 one;
    f32 f31val;
    char tmp;
    void *o1;
    void *o2;

    lbl_8055EE40 = 0;
    lbl_8055EE48 = getMusicVolumeSetting();
    base = (s32 *)&sPreRaceTrackTable;
    f31val = lbl_805632DC;
    lbl_8055EE4C = lbl_805632F0;
    idx = 0;
    one = 1;
    lbl_8055EE50 = lbl_805632F0;
    lbl_8055EE54 = lbl_805632F0;
    do {
        sel = 0;
        flag = 0;
        switch (idx) {
        case 0:
            sel = (s32 *)&sPreRaceSongName;
            flag = (u8 *)&gSelectedSongReady;
            break;
        case 1:
            sel = sPreRaceSngName;
            flag = (u8 *)&gPreRaceSngReady;
            break;
        case 2:
            sel = sPostRaceSngName;
            flag = (u8 *)&gPostRaceSngReady;
            break;
        }
        if (*flag == 0 && isResourceSetRegistered(sel) != 0) {
            WaitForNamedResource(sel);
            tmp = isSaveStateClear();
            if ((u8)tmp == 0) {
                clearHeapVerboseFlag();
            }
            notifyMixerOfResource((s32 *)&sPreRaceSongName);
            if (*(s8 *)base != 0) {
                *(void **)((char *)base + 0x20) = (void *)createSoundObject((const char *)base, 0);
            }
            o1 = *(void **)((char *)base + 0x20);
            if (o1 != 0) {
                if (f31val != *(f32 *)((char *)o1 + 0x64)) {
                    *(s8 *)((char *)o1 + 0x6C) = one;
                    *(f32 *)((char *)o1 + 0x64) = f31val;
                }
                o2 = *(void **)((char *)base + 0x20);
                if (f31val != *(f32 *)((char *)o2 + 0x68)) {
                    *(s8 *)((char *)o2 + 0x6D) = one;
                    *(f32 *)((char *)o2 + 0x68) = f31val;
                }
            }
            *flag = one;
            if ((u8)tmp == 0) {
                setHeapVerboseFlag();
            }
        }
        idx++;
        base = (s32 *)((char *)base + 0x24);
    } while (idx < 3);
    reapplyPreRaceTrackVolumes();
}
#pragma pop
/* Begin pre-race music: initialize the track music, create the goalline SFX sound, and clear the track-selection index and lock. */ /* Pre-race music setup: initialize the track music, create the goalline SFX, and reset track-selection state. */ void beginPreRaceMusic(void) {
#define InitTrackMusic initTrackMusic
#define CreateSound createSoundObject
#define kGoallineSfx lbl_8033C5FC
#define gTrackSelection gTrackSelectionIndex
#define gTrackSelectionLocked gTrackSelectionLock
    /* Initializes pre-race music: sets up the track sounds and creates the goalline SFX, then resets track-selection state. */
    InitTrackMusic();
    gGoallineSound = CreateSound(kGoallineSfx, 1);
    gTrackSelection = 0;
    gTrackSelectionLocked = 0;
#undef gTrackSelectionLocked
#undef gTrackSelection
#undef kGoallineSfx
#undef CreateSound
#undef InitTrackMusic
}
#pragma scheduling on
extern s32 releaseResourceSet(s32 *);
extern s32 trackMusicShutdown(void);
__declspec(section ".data") extern s32 sPreRaceTrackTable;
__declspec(section ".data") extern s32 sPreRaceSongName;
extern s32 *sPreRaceSngName;
extern s32 *sPostRaceSngName;
__declspec(section ".data") extern s32 sPreRaceTrackTable;
__declspec(section ".data") extern s32 sPreRaceSongName;
extern s8 gSelectedSongReady;
extern s8 gPreRaceSngReady;
extern s8 gPostRaceSngReady;
extern f32 lbl_805632DC;
extern void WaitForNamedResource(s32 *);
extern s32 isResourceSetRegistered(s32 *);
extern s32 isSaveStateClear(void);
extern void clearHeapVerboseFlag(void);
extern void setHeapVerboseFlag(void);
extern void notifyMixerOfResource(s32 *);
extern s8 gSelectedSongReady;
extern s8 gPreRaceSngReady;
extern s8 gPostRaceSngReady;
#pragma push
#pragma cplusplus on
/* Pre-race music shutdown: release the goalline SFX and each of the three
   track sounds, release the loaded song resource sets, then clear the
   per-track setup flags. */
extern "C" void musicPreRaceShutdown(void) {
    /* Sound object: only the refcounted release(slot) method is needed here. */
    class Releasable {
    public:
        virtual void release(s32);
    };
    Releasable *sound;
    Releasable *trackSound;
    sound = (Releasable *)gGoallineSound;
    if (sound != 0 && sound != 0) {
        sound->release(1);
    }
    gGoallineSound = 0;
    trackMusicShutdown();
    {
        /* Three track entries of 0x24 bytes each in sPreRaceTrackTable;
           the track's sound object lives at +0x20. */
        s32 *track = &sPreRaceTrackTable;
        s32 trackIndex = 0;
        do {
            sound = *(Releasable **)((char *)track + 0x20);
            if (sound != 0) {
                /* Mark the track for fade-out (0x4A) and clear its loop flag (0x4C). */
                *(char *)((char *)sound + 0x4A) = 1;
                *(char *)((char *)sound + 0x4C) = 0;
                trackSound = *(Releasable **)((char *)track + 0x20);
                if (trackSound != 0) {
                    trackSound->release(1);
                }
                *(Releasable **)((char *)track + 0x20) = 0;
            }
            trackIndex += 1;
            track += 9;
        } while (trackIndex < 3);
    }
    releaseResourceSet(&sPreRaceSongName);
    releaseResourceSet(sPostRaceSngName);
    releaseResourceSet(sPreRaceSngName);
    gPostRaceSngReady = 0;
    gPreRaceSngReady = 0;
    gSelectedSongReady = 0;
}
#pragma pop
/* Reset pre-race music: stop track music, restore full fade and race-start
   volume, reload the master volume from the Music setting and clear all
   track-selection and timing state. */
/* Reset pre-race music: stop track music, restore full fade and race-start volume, reload the master volume from the Music setting, and clear all track-selection and timing state. */ void musicPreRaceInit(void) {
    #define kFullVolume lbl_805632F0
    #define gMasterFade lbl_8055EE4C
    #define gFadeTarget lbl_8055EE50
    #define gStartVolume lbl_8055EE54
    #define gMusicVolume lbl_8055EE48
    #define gAudioActive lbl_8055EE40
    #define gFeaturedTrackActive lbl_8055EE44
    #define gTrackStartFrame lbl_8055EE3C
    #define gTrackSelection gTrackSelectionIndex
    #define gTrackSelectionLocked gTrackSelectionLock
    stopTrackMusic();
    gMasterFade = kFullVolume;
    gFadeTarget = kFullVolume;
    gStartVolume = kFullVolume;
    gMusicVolume = getMusicVolumeSetting();
    gAudioActive = 0;
    gFeaturedTrackActive = 0;
    gTrackStartFrame = 0;
    gTrackSelection = 0;
    gTrackSelectionLocked = 0;
    #undef gTrackSelectionLocked
    #undef gTrackSelection
    #undef gTrackStartFrame
    #undef gFeaturedTrackActive
    #undef gAudioActive
    #undef gMusicVolume
    #undef gStartVolume
    #undef gFadeTarget
    #undef gMasterFade
    #undef kFullVolume
}

extern void loadPreRaceSongSounds(void);
extern s8 hasSelectedTrackMusicSong(void);
extern s8 Sound_isActive(void);
extern s32 isTipsOverlayShown(void);
extern s32 isSceneActive(void);
extern s32 isArenaEventOver(void);
extern s32 isTipsOverlayFadePending(void);
extern s32 KERNEL_GetTimeMs(void);
extern void trackMusicUpdate(s32);
extern s8 lbl_8055EE58;
extern f32 lbl_805632D8;
extern f64 lbl_805632E8;
extern f32 lbl_805632F4;
extern f32 lbl_805632F8;
extern f32 lbl_805632FC;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Per-frame pre-race music update: pick which of the three music tracks is
 * featured (start countdown/race state), advance the master fade toward its
 * target volume, and tell every track object whether to keep playing. */
void musicPreRaceUpdate(void) {
           register f64 fullVolume;
           f32 temp_f0, temp_f1, temp_f2, temp_f4;
           s32 featuredTrack, selection, active, cached, i, skip;
    s32 elapsed, now, track;
           void *musicObj;
           /* The three track tables start at gSelectedSongReady and must be set up. */
           if ((u8)gSelectedSongReady == 0 || (u8)gPostRaceSngReady == 0 || (u8)gPreRaceSngReady == 0) loadPreRaceSongSounds();
           lbl_8055EE58 = hasSelectedTrackMusicSong();
           lbl_8055EE40 = Sound_isActive();
           active = 0;
           if (isTipsOverlayShown() != 0 && isSceneActive() == 0) active = 1;
           selection = active;
           cached = 1;
           if (isArenaEventOver() == 0 && isSceneActive() == 0) cached = 0;
           if ((u8)gTrackSelectionIndex == 0) gTrackSelectionIndex = active;
           else { gTrackSelectionLock = 1; selection = (u8)gTrackSelectionIndex; }
           featuredTrack = 0;
           if (selection != 0) featuredTrack = 1;
           else if (cached != 0) featuredTrack = 2;
           if (active != 0 && isTipsOverlayFadePending() != 0) featuredTrack = -1;
           lbl_8055EE54 = lbl_805632F0;
           if (cached != 0 && (u8)lbl_8055EE44 == 0) {
               active = 1;
               lbl_8055EE44 = active;
               if (isSceneActive() == 0) {
                   /* Remember when the featured track started; fade it in. */
                   lbl_8055EE3C = KERNEL_GetTimeMs();
                   musicObj = (void *)gGoallineSound;
                   if (musicObj != 0) {
                       *(u8 *)((u8 *)musicObj + 0x49) = active;
                       *(u8 *)((u8 *)musicObj + 0x4B) = 0;
                       *(u8 *)((u8 *)musicObj + 0x4A) = 0;
                   }
               }
           } else if (cached == 0) {
               now = gGoallineSound;
               if (now != 0) {
                   /* No music wanted: fade the current track out. */
                   *(u8 *)(now + 0x4A) = 1;
                   *(u8 *)(now + 0x4C) = 0;
               }
           } else if (isSceneActive() == 0) {
               now = KERNEL_GetTimeMs();
               if (now >= lbl_8055EE3C && now < lbl_8055EE3C + 0xFA0) {
                   /* Race starts 0xFA0 frames after the track: ramp the
                    * "start" volume from 0 to 1 over 1000 frames. */
                   elapsed = now - lbl_8055EE3C;
                   temp_f0 = ((f32)elapsed - lbl_805632DC) / lbl_805632F4;
                   featuredTrack = 0;
                   temp_f4 = lbl_805632F0;
                   temp_f4 = temp_f4 < temp_f0 ? temp_f4 : temp_f0;
                   temp_f4 = temp_f4 > lbl_805632DC ? temp_f4 : lbl_805632DC;
                   lbl_8055EE54 = lbl_805632F0 + temp_f4 * lbl_805632F8;
               }
           }
           /* Move the master fade toward lbl_8055EE50 by at most 0.2/frame,
            * clamped to 0..1. */
           temp_f2 = lbl_805632D8;
           temp_f0 = lbl_8055EE50 - lbl_8055EE4C;
           temp_f2 = temp_f2 < temp_f0 ? temp_f2 : temp_f0;
           temp_f2 = temp_f2 > lbl_805632FC ? temp_f2 : lbl_805632FC;
           temp_f1 = lbl_805632F0;
           temp_f0 = lbl_8055EE4C + temp_f2;
           temp_f1 = temp_f1 < temp_f0 ? temp_f1 : temp_f0;
           temp_f1 = temp_f1 > lbl_805632DC ? temp_f1 : lbl_805632DC;
           lbl_8055EE4C = temp_f1;
                       reapplyPreRaceTrackVolumes();
            fullVolume = lbl_805632F0;
           selection = (s32)&sPreRaceTrackTable;
           i = 0;
           active = 1;
           cached = 0;
           do {
               if (i == featuredTrack) {
                   skip = 0;
                   /* While the race-start ramp runs, keep the third featured
                    * track silent so the ramp track is the one heard. */
                   if ((u8)lbl_8055EE44 != 0 && featuredTrack == 2 && isSceneActive() == 0) {
                       now = KERNEL_GetTimeMs();
                       if (now >= lbl_8055EE3C && now < lbl_8055EE3C + 0xFA0) skip = 1;
                   }
                   track = *(s32 *)((u8 *)selection + 0x20);
                   if (track != 0 && skip == 0) {
                       *(u8 *)(track + 0x4A) = cached;
                       *(u8 *)(track + 0x4B) = active;
                       *(u8 *)(track + 0x49) = active;
                       track = *(s32 *)((u8 *)selection + 0x20);
                       if (fullVolume != *(f32 *)(track + 4)) {
                           *(u8 *)(track + 0x4E) = active;
                           *(f32 *)(track + 4) = fullVolume;
                       }
                   }
               } else {
                   /* Tracks that are not featured only fade out. */
                   track = *(s32 *)((u8 *)selection + 0x20);
                   if (track != 0) {
                       *(u8 *)(track + 0x4A) = active;
                       *(u8 *)(track + 0x4C) = cached;
                   }
               }
               i += 1;
               selection += 0x24;
           } while (i < 3);
           trackMusicUpdate(0);
       }
#pragma pop
/* Pre-race music module entry point, empty in this build.  The debug action
 * timeline's "sound" command (fn_801C4CE8) calls it when the record names one
 * sound (rec+0xC != -1) and its sibling musicPreRaceAllTracksStub when the record names all
 * of them (-1), so this is the "act on the named pre-race track" hook; the
 * retail timeline leaves it a no-op, like musicPreRaceAllTracksStub, musicPreRaceSoundCommandStub,
 * musicPreRaceMuteStub and musicPreRaceSelectSongStub.  The module's live entry points are
 * setAudioActive (audio-active flag), setMusicMixerVolume (master volume) and
 * setMusicFadeTarget (fade target). */
/* Act-on-the-named-pre-race-track hook: empty in this build (the debug timeline's sound command calls it). */ void musicPreRaceNamedTrackStub(void) {

}

/* Pre-race music module entry point, empty in this build.  The debug action
 * timeline's "sound" command (fn_801C4CE8) calls it when the record's sound id
 * (rec+0xC) is -1, i.e. aimed at every pre-race track at once, where
 * musicPreRaceNamedTrackStub handles a single named track.  Both hooks do nothing here, like
 * musicPreRaceSoundCommandStub, musicPreRaceMuteStub and musicPreRaceSelectSongStub; the module's live entry points are
 * setAudioActive (audio-active flag), setMusicMixerVolume (master volume) and
 * setMusicFadeTarget (fade target). */
/* Empty pre-race music hook called by the debug timeline's sound command when the record names all tracks (sound id -1); the retail build does nothing here. */ /* Act-on-the-named-pre-race-track hook: empty in this build (the debug timeline's sound command calls it). */ void musicPreRaceAllTracksStub(void) {

}

/* Pre-race music module entry point, empty in this build.  The debug action
 * timeline's "sound" command (fn_801C4CE8) calls it before musicPreRaceAllTracksStub /
 * musicPreRaceNamedTrackStub when the record's second flag byte (rec+0x15) is set; the flag
 * also picks whether the timeline marks itself waiting for the music
 * (lbl_8055E7E9, cleared again by initDebugActionTimeline).  Like
 * musicPreRaceNamedTrackStub, musicPreRaceAllTracksStub, musicPreRaceMuteStub and musicPreRaceSelectSongStub it does
 * nothing in this build; the module's live entry points are setAudioActive
 * (audio-active flag), setMusicMixerVolume (master volume) and
 * setMusicFadeTarget (fade target). */
void musicPreRaceSoundCommandStub(void) {

}

/* Set the cached audio-active flag used to scale pre-race music volume. */ void setAudioActive(s8 audioActive) {
#define gAudioActive lbl_8055EE40
    /* Set the cached audio-active flag used to scale pre-race music volume. */
    gAudioActive = audioActive;
#undef gAudioActive
}

/* Store the music master volume and reapply it to the active sound objects. */ void setMusicMixerVolume(f32 musicVolume) {
    /* Set the music mixer's master volume (lbl_8055EE48) and reapply it to the sound objects. */
    lbl_8055EE48 = musicVolume;
    reapplyPreRaceTrackVolumes();
}

/* Set the master music fade target the mixer lerps toward each frame. */ void setMusicFadeTarget(f32 fadeTarget) {
    /* Set the master fade target that lbl_8055EE4C lerps toward each frame (clamped to 0..1). */
    lbl_8055EE50 = fadeTarget;
}

/* Pre-race music module entry point, empty in this build.  The only call in
 * the recovered game is the secret key-code handler checkSecretKeyCodes: after it has
 * silenced the music with setMusicVolumeScaledBySaved(0.0f) (which scales the saved demo
 * volume into setMusicVolumeSetting) it asks this module to mute its own tracks too by
 * calling it with 1; the retail build ignores the request, like the debug
 * timeline hooks musicPreRaceNamedTrackStub, musicPreRaceAllTracksStub and musicPreRaceSoundCommandStub.  The module's live
 * entry points are setAudioActive (audio-active flag), setMusicMixerVolume (master
 * volume), setMusicFadeTarget (fade target) and musicPreRaceSelectSongStub (song id picked by the
 * kiosk/demo selection). */
/* Pre-race music mute hook: empty in this build; checkSecretKeyCodes calls it with 1 after silencing demo music, the retail build ignores the request. */ void musicPreRaceMuteStub(s32 muteRequested) {

}

/* Pre-race music module entry point, empty in this build.  The kiosk/demo
 * selection runKioskDemoSelection calls it with the "song_id" resource index of the
 * demo it picked (found through the demo node's find(), see songIdParamName),
 * just before stopping the global music with stopMusic and entering that
 * demo, and again with the -1 "no song" sentinel once the demo is running.
 * The retail module ignores both calls, like musicPreRaceNamedTrackStub, musicPreRaceAllTracksStub,
 * musicPreRaceSoundCommandStub and musicPreRaceMuteStub; its live entry points are setAudioActive
 * (audio-active flag), setMusicMixerVolume (master volume) and setMusicFadeTarget (fade
 * target). */
/* Pre-race music song-select hook: runKioskDemoSelection passes the picked demo's song_id resource (and -1 for none); empty in this build. */ void musicPreRaceSelectSongStub(s32 songId) {

}

extern void queueResourceSetTocLoad(s32 *);
extern void boundedSprintf(char *, s32, const char *, ...);
extern const char sPreRaceMusicStrings[];
extern s32 sPreRaceTrackTable;
extern s32 sPreRaceSongName;
extern s32 lbl_8055B5D8;
extern s32 lbl_8055B5DC;
#pragma push
#pragma use_lmw_stmw off
#pragma opt_propagation off
/* Pre-race music setup: format the pre-race song resource name from songId, queue its TOC plus the two fixed selector TOCs for loading, then fill the three per-track name buffers in sPreRaceTrackTable. */ void musicPreRaceSetup(s32 songId) {
    const char *base = sPreRaceMusicStrings;
    char *dst;
    register s32 songIdCopy;
    register s32 i;
    register s32 variant;
    songIdCopy = songId;
    boundedSprintf((char *)&sPreRaceSongName, 0x20, base + 0x34, songId);
    queueResourceSetTocLoad(&sPreRaceSongName);
    queueResourceSetTocLoad(sPreRaceSngName);
    queueResourceSetTocLoad(sPostRaceSngName);
    dst = (char *)&sPreRaceTrackTable;
    i = 0;
    variant = 0;
    do {
        switch (i) {
        case 0:
            boundedSprintf(dst, 0x20, base + 0x40, songIdCopy, variant == 1 ? &lbl_8055B5D8 : &lbl_8055B5DC);
            break;
        case 1:
            boundedSprintf(dst, 0x20, base + 0x50);
            break;
        case 2:
            boundedSprintf(dst, 0x20, base + 0x60);
            break;
        default:
            break;
        }
        i++;
        dst += 0x24;
    } while (i < 3);
}
#pragma pop
