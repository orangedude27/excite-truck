// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct Item8020D2D4Head {
    int a;
    float b;
    float c;
    int d;
} Item8020D2D4Head;

typedef struct Item8020D2D4 {
    Item8020D2D4Head h;
    float e;
    float f;
    unsigned int color;
} Item8020D2D4;

typedef struct Names8020D2D4 {
    char *s[3];
} Names8020D2D4;

#pragma cplusplus on
class Dummy_8020D2D4 {
public:
    virtual void m0(const char *);
    virtual void m1(const char *);
    virtual void m2(const char *);
    virtual Item8020D2D4 *m3(const char *);
};
#pragma cplusplus off

extern Names8020D2D4 lbl_802F9E58;
__declspec(section ".sdata") extern char lbl_8055B630[], lbl_8055B638[], lbl_8055B63C[];
extern float lbl_80563324, lbl_80563328, lbl_80563330, lbl_80563334, lbl_80563338, lbl_8056333C;
extern float lbl_80563340, lbl_80563344, lbl_80563348, lbl_8056334C, lbl_80563350, lbl_80563354, lbl_80563358, lbl_8056335C;
extern void fn_80230B5C(void *);
extern void DrawList_loadMatrix(void *);
extern void setCameraProjection(float, float, float);
extern void drawSolidQuad(int, float, float, float, float);
extern char *getLocalizedText(const char *);
extern void setUiText(int, const char *, const char *, const char *, ...);
extern void boundedSprintf(char *, int, const char *, ...);
extern char *fn_8000C69C(void);
extern void computeHighlightPulse(unsigned char *, float *, unsigned int *, int);
extern void hudDrawWidgetArt(int, Item8020D2D4 *, const char *, int, ...);
extern void hudSetEntryText(Item8020D2D4 *, const char *, const char *);
extern void drawEntryText(void);
extern void flushQueuedDrawing(void);
extern void DrawList_resetAlpha(void);
extern int sVolMenuHandle, sVolMenuSelection, sVolMenuLayout;
extern void *sVolMenuCallback, *sVolMenuDrawCallback;
extern char lbl_8055EE94;
extern float lbl_8055EE84, lbl_8055EE88, sMusicVolume, sEffectsVolume, lbl_8055EE98, lbl_8055EE9C;
extern float lbl_8056331C, lbl_80563320;
extern float lbl_8056332C;
__declspec(section ".data") extern float s_floatEpsilon;
__declspec(section ".sdata") extern double lbl_80563360;
extern int KERNEL_GetTimeMs(void);
extern void activateDashSoundSlot(void);
extern void fn_8020CF6C(int);
extern double fabs(double);
extern char lbl_8033C6B0[], lbl_8033C6BC[];
extern float lbl_80563318;
extern void setMusicMixerVolume(float);
extern void fn_8000C6E4(void);
extern void setSoundGroupVolume(int, float);
extern void resumeSoundManager(void);
extern void Sound_start(void);
extern void pauseSoundManager(void);
extern float getEffectiveMasterVolume(void);
extern float getMusicVolumeSetting(void);
extern int fn_80265D64(void);
extern void __AXDSPInitCallback_801769E0(void);
extern void updateUiAnimationClock(int);
extern void *allocMixerVolumeHandle(void *);
extern void *createSaveObject(void *);
extern void releaseMixerVolumeHandle(void *);
#pragma cplusplus on
class Dummy_8020D1C8 {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2(int);
};
#pragma cplusplus off

extern long hasTrackMusicSongs(void); /* trackmusic.c: true when at least one track-music song was found */

/* Menu wrapper for the track-music check hasTrackMusicSongs: nonzero once the dash has
 * found at least one song (its song count is > 0).  The options menu stepper
 * fn_8020D0CC calls it when the selection lands on entry 2 and steps past that
 * entry again when no song is available. */
int fn_8020CF68(void) {
    return hasTrackMusicSongs();
}

#pragma push
#pragma scheduling invalid_target
void fn_8020CF6C(int arg0) {
    if (arg0 == 1)
        goto case_one;
    if (arg0 < 1) {
        if (arg0 >= 0)
            goto case_zero;
        return;
    }
    if (arg0 == 4)
        goto case_four;
    return;

case_zero: {
        float value = lbl_80563318;
        value += sMusicVolume;
        if (value < lbl_8056331C)
            sMusicVolume = lbl_8056331C;
        else
            sMusicVolume = value;
        setMusicMixerVolume(sMusicVolume);
        return;
    }

case_one: {
        float value = lbl_80563318 + sEffectsVolume;
        if (value < lbl_8056331C)
            sEffectsVolume = lbl_8056331C;
        else
            sEffectsVolume = value;
        return;
    }

case_four:
    fn_8000C6E4();
    return;
}
#pragma pop
extern float lbl_80563318;
extern void setMusicVolumeSetting(float);
extern void setMusicMixerVolume(float);
extern void SetEffectsVolume(float);
extern void setFloatOption(int, char *, float);
extern void applyEffectsVolume(void);
extern void fn_8000C730(void);
extern void fn_8020D0CC(int);
extern int sVolMenuSelection;
extern float sMusicVolume, sEffectsVolume, lbl_8055EE98, lbl_8055EE9C;
extern float lbl_80563320;
extern char sMusicVolumeOptionKey[], sEffectsVolumeOptionKey[];
extern void fn_8000C6E4(void);
void fn_8020CFEC(int arg0) {
    float value;
    if (arg0 == 1)
        goto case_one;
    if (arg0 >= 1)
        goto check_four;
    if (arg0 >= 0)
        goto case_zero;
    return;
check_four:
    if (arg0 == 4)
        goto call_four;
    return;
case_zero:
    value = sMusicVolume;
    value -= lbl_80563318;
    if (value > lbl_80563320)
        sMusicVolume = lbl_80563320;
    else
        sMusicVolume = value;
    setMusicMixerVolume(sMusicVolume);
    return;
case_one:
    value = sEffectsVolume - lbl_80563318;
    if (value > lbl_80563320)
        sEffectsVolume = lbl_80563320;
    else
        sEffectsVolume = value;
    return;
call_four:
    fn_8000C730();
}

/* Apply the current music and effects volume settings: push them to the music mixer and effects engine, persist them under the "music_volume"/"effects_volume" option keys, and refresh the effect voices. */ void applyVolumeSettings(void) {
    /* Apply current music/effects volume settings and refresh/persist them. */
    setMusicVolumeSetting(sMusicVolume);
    setMusicMixerVolume(sMusicVolume);
    SetEffectsVolume(sEffectsVolume);
    setFloatOption(4, sMusicVolumeOptionKey, sMusicVolume);
    setFloatOption(4, sEffectsVolumeOptionKey, sEffectsVolume);
    applyEffectsVolume();
}

/* Options-menu stepper: advance the menu selection index (wrapped mod 3). */
void fn_8020D0CC(int arg0) {
    struct { int sum; int num; } t;
    int r;
    t.sum = arg0 + sVolMenuSelection;
    t.num = t.sum + 3;
    r = t.num % 3;
    sVolMenuSelection = r;
    if (r == 2 && (((int (*)(void))fn_8020CF68)() == 0)) {
        sVolMenuSelection = (arg0 + sVolMenuSelection + 3) % 3;
    }
    updateUiAnimationClock(1);
    lbl_8055EE9C = lbl_80563320;
    lbl_8055EE98 = lbl_80563320;
}

/* Initialize the volume options menu: allocate the "volume-dash" mixer
 * volume handle, set it to full volume, clear menu callbacks, and load the
 * "vollyt.val" layout object. */
void fn_8020D178(void) {
    #define s_volMenuHandle sVolMenuHandle
    #define s_volMenuCallback sVolMenuCallback
    #define s_volMenuDrawCallback sVolMenuDrawCallback
    #define s_volMenuLayout sVolMenuLayout
    #define VOLUME_FULL lbl_8056331C

    s_volMenuHandle = (int)allocMixerVolumeHandle(lbl_8033C6B0);
    setSoundGroupVolume(s_volMenuHandle, VOLUME_FULL);
    s_volMenuCallback = 0;
    s_volMenuDrawCallback = 0;
    s_volMenuLayout = (int)createSaveObject(lbl_8033C6BC);

    #undef s_volMenuHandle
    #undef s_volMenuCallback
    #undef s_volMenuDrawCallback
    #undef s_volMenuLayout
    #undef VOLUME_FULL
}

#pragma cplusplus on
/* Tear down the volume panel: destroy its object, release its mixer handle, and clear state. */
extern "C" void destroyVolumeOptionsPanel(void) {
    struct Dummy_8020D1C8_Local {
        virtual void d1(int);
    };
    Dummy_8020D1C8_Local *panelObject = (Dummy_8020D1C8_Local *)sVolMenuLayout;
    if (panelObject != 0) {
        if (panelObject != 0) {
            panelObject->d1(1);
        }
        sVolMenuLayout = 0;
    }
    releaseMixerVolumeHandle(&sVolMenuHandle);
    sVolMenuCallback = 0;
    sVolMenuDrawCallback = 0;
}
#pragma cplusplus off
/* Open the volume panel of the options menu (the "volume-dash" one set up by
 * fn_8020D178; fn_8020D29C closes it again).
 *
 * The panel edits the two volumes itself, so it first copies the values the
 * mixer and the music system are using into its editing slots and into a
 * saved pair, then mutes the game: the "volume-dash" mixer handle goes to the
 * minimum, the sound manager is paused and the sound system is asked to
 * rebuild its voices.  The selection returns to the first slider and the
 * "volume just changed" marks are cleared before the panel's transition
 * starts.
 */
/* Opens the options-menu volume panel: snapshots the current music/effects volumes into its editing and saved slots, mutes the game (volume-dash handle to minimum, sound manager paused, voices rebuilt), resets the selection to the first slider and starts the panel transition. */ void openVolumeOptionsPanel(void) {
    /* this panel's state, laid out in .sbss (see fn_8020D178/destroyVolumeOptionsPanel) */
#define volMenuHandle     sVolMenuHandle
#define volMenuSelection  sVolMenuSelection
#define volMusicSaved     lbl_8055EE84
#define volEffectsSaved   lbl_8055EE88
#define volMusic          sMusicVolume
#define volEffects        sEffectsVolume
#define volMenuActive     lbl_8055EE94
#define volTimeVolumeDn   lbl_8055EE98
#define volTimeVolumeUp   lbl_8055EE9C
#define VOLUME_MIN        lbl_80563320
    float value;

    volMenuActive = 1;
    value = getEffectiveMasterVolume(); /* mixer: the volume the effects play at */
    volEffects = value;
    volEffectsSaved = value;
    value = getMusicVolumeSetting(); /* music: the volume the music plays at */
    volMusic = value;
    volMusicSaved = value;
    if (fn_80265D64() == 0)
        __AXDSPInitCallback_801769E0(); /* ask the sound system to rebuild */
    pauseSoundManager();                      /* sound manager: pause */
    setSoundGroupVolume(volMenuHandle, VOLUME_MIN); /* mute through "volume-dash" */
    volMenuSelection = 0;
    volTimeVolumeUp = VOLUME_MIN;
    volTimeVolumeDn = VOLUME_MIN;
    updateUiAnimationClock(1); /* start the panel's transition (records the start time) */
#undef volMenuHandle
#undef volMenuSelection
#undef volMusicSaved
#undef volEffectsSaved
#undef volMusic
#undef volEffects
#undef volMenuActive
#undef volTimeVolumeDn
#undef volTimeVolumeUp
#undef VOLUME_MIN
}
void fn_8020D29C(void) {
    float volume = 1.0f;
    int id = sVolMenuHandle;
    lbl_8055EE94 = 0;
    setSoundGroupVolume(id, volume);
    resumeSoundManager();
    Sound_start();
}

#pragma push
#pragma processor 750
#pragma cplusplus on
#pragma use_lmw_stmw off
extern "C" void fn_8020D2D4(void)
{
  char buf130[0x30];
  char buf110[32];
  char bufF0[32];
  char bufD0[32];
  Item8020D2D4 spB0;
  Item8020D2D4 sp94;
  Item8020D2D4 sp78;
  char buf58[32];
  Item8020D2D4 sp38;
  Item8020D2D4 sp1C;
  unsigned char sp8;
  float spC;
  float f31;
  float f30;
  float f29;
  float f28;
  float f27;
  float f26;
  float f25;
  float f24;
  float f23;
  float f22;
  float f21;
  unsigned int i;
  char *fmt = sMusicVolumeOptionKey;
  if (sVolMenuDrawCallback != 0)
  {
    ((void (*)(void)) sVolMenuDrawCallback)();
  }
  fn_80230B5C(buf130);
  DrawList_loadMatrix(buf130);
  setCameraProjection(lbl_8056331C, lbl_80563324, lbl_80563328);
  f21 = lbl_8056332C * ((float) KERNEL_GetTimeMs());
  drawSolidQuad(0x7F000000 & 0xFFu, lbl_80563330, lbl_80563334, lbl_80563338, lbl_8056333C);
  if (sVolMenuLayout != 0)
  {
    setUiText(sVolMenuLayout, lbl_8055B630, lbl_8055B638, getLocalizedText(fmt + 0x68));
  }
  Names8020D2D4 names = lbl_802F9E58;
  if (sVolMenuLayout != 0)
  {
    f24 = lbl_80563320;
    f25 = lbl_8056331C;
    f22 = lbl_80563344;
    f23 = lbl_80563340;
    f26 = lbl_80563348;
    f29 = lbl_80563354;
    f27 = lbl_80563350;
    f28 = lbl_8056334C;
    f31 = lbl_8056335C;
    i = 0;
    if (i < 3) {
        f30 = lbl_80563358;
        do {
          int isSel;
          char *name;
          {
            unsigned long z;
            for (z = 0; z < 8; z++)
            {
              ((unsigned int *) buf110)[z] = 0;
            }

          }
          name = getLocalizedText(names.s[i]);
          switch (i)
          {
            case 0:
              boundedSprintf(buf110, 0x20, fmt + 0x78, name, (int) (f23 + (f22 * sMusicVolume)));
              break;

            case 1:
              boundedSprintf(buf110, 0x20, fmt + 0x78, name, (int) (f23 + (f22 * sEffectsVolume)));
              break;

            case 4:
              boundedSprintf(buf110, 0x20, fmt + 0x84, fn_8000C69C());
              break;

            default:
              if (1)
            {
            }
            {
              int n = 0x20;
              char *d = buf110;
              do
              {
                volatile char c = *(name++);
                *(d++) = c;
                do
                {
                  if (c == 0)
                  {
                    break;
                  }
                }
                while (0);
              }
              while ((--n) > 0);
              if (n <= 0)
              {
                d[-1] = 0;
              }
              break;
            }

          }

          boundedSprintf(bufF0, 0x20, fmt + 0x90, i & 0xFFFFu);
          boundedSprintf(bufD0, 0x20, lbl_8055B63C, i);
          isSel = i == sVolMenuSelection;
          {
            Item8020D2D4 *it = ((Dummy_8020D2D4 *) sVolMenuLayout)->m3(bufD0);
            spB0.h = it->h;
            spB0.e = it->e;
            spB0.f = it->f;
            spB0.color = it->color;
          }
          sp8 = 0xFF;
          spC = f24;
          if (isSel)
          {
            computeHighlightPulse(&sp8, &spC, &spB0.color, 1);
          }
          {
            Item8020D2D4 *it = ((Dummy_8020D2D4 *) (sVolMenuLayout & 0xFF))->m3(bufF0);
            if (it != 0)
            {
              sp94.h = it->h;
              sp94.e = it->e;
              sp94.f = it->f;
              sp94.color = it->color;
              if ((i == 2) && (fn_8020CF68() == 0))
              {
                sp94.color = ((sp94.color & 0x00FF0000) | (0x7F000000 & (sp94.color >> 1))) | (((((((((((sp94.color & 0xFFFF) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu);
              }
              hudDrawWidgetArt(sVolMenuLayout, &sp94, fmt + 0xA0, (((-isSel) | isSel) >> 31) + 2);
              if (isSel)
              {
                sp78.h = it->h;
                sp78.e = it->e;
                sp78.f = it->f;
                sp78.h.b = sp78.h.b - ((f23 * sp78.e) * spC);
                sp78.h.c = sp78.h.c - ((f23 * sp78.f) * spC);
                sp78.e = sp78.e * (f25 + spC);
                sp78.f = sp78.f * (f25 + spC);
                sp78.color = ((it->color & 0x00FF0000) | (sp8 << 24)) | (it->color & 0xFFFF);
                hudDrawWidgetArt(sVolMenuLayout, &sp78, fmt + 0xA0, 1, sp8);
              }
            }
          }
          if (isSel && ((i <= (5 - 1)) & 0xFFFFu))
          {
            int a = 1;
            int b = 1;
            unsigned int c30;
            unsigned int c24;
            switch (i)
            {
              case 0:
                if (((float) __fabs((double) sMusicVolume)) <= s_floatEpsilon)
              {
                a = 0;
              }
                if (f25 == sMusicVolume)
              {
                b = 0;
              }
                break;

              case 1:
                if (((float) __fabs((double) sEffectsVolume)) <= s_floatEpsilon)
              {
                a = 0;
              }
                if (f25 == sEffectsVolume)
              {
                b = 0;
              }
                break;

              case 2:
                b = 0;
                a = 0;
                break;

            }

            c30 = -1;
            c24 = -1;
            if (a == 0)
            {
              float f = ((f21 - lbl_8055EE98) - f24) / f26;
              if (f25 < f)
              {
                f = f25;
              }
              if (f <= f24)
              {
                f = f24;
              }
              c30 = (((int) (f28 + (f * f27))) << (24 & 0xFFFFFFFFFFFFFFFF)) | 0xFFFFFF;
            }
            if (b == 0)
            {
              float f = ((f21 - lbl_8055EE9C) - f24) / f26;
              if (f25 < f)
              {
                f = f25;
              }
              if (f <= f24)
              {
                f = f24;
              }
              c24 = (((int) (f28 + (f * f27))) << 24) | 0xFFFFFF;
            }
            boundedSprintf(buf58, 0x20, fmt - (-0xAC), bufD0);
            {
              Item8020D2D4 *it = ((Dummy_8020D2D4 *) sVolMenuLayout)->m3(buf58);
              if (it != 0)
              {
                float f;
                sp38.h = it->h;
                sp38.e = it->e;
                sp38.f = it->f;
                f = ((f21 - lbl_8055EE98) - f29) / f30;
                sp38.color = it->color;
                if (f25 < f)
                {
                  f = f25;
                }
                if (f <= f24)
                {
                  f = f24;
                }
                sp38.color = c30;
                sp38.h.b = sp38.h.b - (f24 + (f * f31));
                hudDrawWidgetArt(sVolMenuLayout, &sp38, fmt + 0xBC, 1);
              }
            }
            boundedSprintf(buf58, 0x20, fmt + 0xCC, bufD0);
            {
              Item8020D2D4 *it = ((Dummy_8020D2D4 *) sVolMenuLayout)->m3(buf58);
              if (it != 0)
              {
                float f;
                sp1C.h = it->h;
                sp1C.e = it->e;
                sp1C.f = it->f;
                f = ((f21 - lbl_8055EE9C) - f29) / f30;
                sp1C.color = it->color;
                if (f25 < f)
                {
                  f = f25;
                }
                if (f < (f24 + 1))
                {
                  f = f24;
                }
                sp1C.color = c24;
                sp1C.h.b = sp1C.h.b + (f24 + (f * f31));
                hudDrawWidgetArt(sVolMenuLayout, &sp1C, fmt + 0xE0, 1);
              }
            }
          }
          if ((i == (2 & 0xFFFFFFFFu)) && (fn_8020CF68() == 0))
          {
            spB0.color = ((spB0.color & 0x00FF0000) | ((spB0.color >> 1) & 0x7F000000)) | ((spB0.color & 0xFFFF) & 0xFFu);
          }
          hudSetEntryText(&spB0, lbl_8055B638, buf110);
            i++;
        } while (i < 3);
    }

    ((Dummy_8020D2D4 *) sVolMenuLayout)->m1(fmt + 0xF0);
    drawEntryText();
    if (sVolMenuSelection == 2)
    {
      ((Dummy_8020D2D4 *) sVolMenuLayout)->m1(fmt + 0x100);
      drawEntryText();
    }
  }
  flushQueuedDrawing();
  DrawList_resetAlpha();
}
#pragma cplusplus off
#pragma pop

#pragma dont_inline on
/* Update the volume options menu each frame: apply the current music and SFX volume settings, run the menu's per-frame logic, and if the "Reset/Default" option (index 2) is selected but unavailable, move the selection off it.
 * RealName: unknown (rename_symbol disabled). sVolMenuSelection = menu selection index, sMusicVolume = music volume, sEffectsVolume = SFX/effects volume.
 * Calls: setMusicMixerVolume set music mixer volume, SetEffectsVolume set SFX volume, applyEffectsVolume menu tick/commit, fn_8020CF68 reset-option-available check, fn_8020D0CC change selection. */
void fn_8020DABC(void) {
#define menuSelection sVolMenuSelection
#define musicVolume sMusicVolume
#define sfxVolume sEffectsVolume
    setMusicMixerVolume(musicVolume);
    SetEffectsVolume(sfxVolume);
    applyEffectsVolume();
    if (menuSelection == 2 && ((int (*)(void))fn_8020CF68)() == 0)
        fn_8020D0CC(-1);
#undef menuSelection
#undef musicVolume
#undef sfxVolume
}
#pragma scheduling invalid_target
/* Message handler for the volume options menu. Handles up/down navigation
   (0x126/0x128), volume decrease/increase with a short sound (0x125/0x127),
   exit/back (0x58/0xD), re-apply settings (0x53), and ignores unhandled
   messages. Returns 1 if the message was consumed, 0 otherwise. */
int volumeMenuHandleMessage(int msg) {
#define menuSelection   sVolMenuSelection
#define musicVolume     sMusicVolume
#define sfxVolume       sEffectsVolume
#define volTimeVolumeDn lbl_8055EE98
#define volTimeVolumeUp lbl_8055EE9C
#define menuCallback    sVolMenuCallback
#define volumeEps       s_floatEpsilon
#define volumeMax       lbl_8056331C
#define volumeRateMs    lbl_8056332C
    int consumed = 1;

    switch (msg) {
    case 0x126:
        fn_8020D0CC(-1);
        break;
    case 0x128:
        fn_8020D0CC(1);
        break;
    case 0x125:
        switch (menuSelection) {
        case 0:
            if (!((float)__fabs(musicVolume) <= volumeEps)) {
                volTimeVolumeDn = volumeRateMs * (float)KERNEL_GetTimeMs();
            } else {
                consumed = 0;
            }
            break;
        case 1:
            if (!((float)__fabs(sfxVolume) <= volumeEps)) {
                volTimeVolumeDn = volumeRateMs * (float)KERNEL_GetTimeMs();
            } else {
                consumed = 0;
            }
            break;
        case 4:
            volTimeVolumeDn = volumeRateMs * (float)KERNEL_GetTimeMs();
            break;
        default:
            consumed = 0;
            break;
        }
        fn_8020CFEC(menuSelection);
        break;
    case 0x127:
        switch (menuSelection) {
        case 0:
            if (musicVolume < volumeMax) {
                volTimeVolumeUp = volumeRateMs * (float)KERNEL_GetTimeMs();
            } else {
                consumed = 0;
            }
            break;
        case 1:
            if (sfxVolume < volumeMax) {
                volTimeVolumeUp = volumeRateMs * (float)KERNEL_GetTimeMs();
            } else {
                consumed = 0;
            }
            break;
        case 4:
            volTimeVolumeUp = volumeRateMs * (float)KERNEL_GetTimeMs();
            break;
        default:
            consumed = 0;
            break;
        }
        fn_8020CF6C(menuSelection);
        break;
    case 0x58:
    case 0xD:
        if (menuCallback != 0 && menuSelection == 2) {
            ((void (*)(int, int))menuCallback)(menuSelection, msg);
            applyVolumeSettings();
            break;
        }
        return 0;
    case 0x53:
        if (menuCallback != 0) {
            ((void (*)(int, int))menuCallback)(menuSelection, msg);
            applyVolumeSettings();
        }
        break;
    case 0x1B:
    case 0x113:
        consumed = 0;
        break;
    default:
        return 0;
    }
    if (consumed != 0) {
        activateDashSoundSlot();
    }
    return 1;
#undef menuSelection
#undef musicVolume
#undef sfxVolume
#undef volTimeVolumeDn
#undef volTimeVolumeUp
#undef menuCallback
#undef volumeEps
#undef volumeMax
#undef volumeRateMs
}
extern void *sVolMenuCallback;
extern void *sVolMenuDrawCallback;
void AXFXSetHooks_8020DE10(void *callback, void *drawCallback) {
#define s_volMenuCallback sVolMenuCallback
#define s_volMenuDrawCallback sVolMenuDrawCallback
    /* Install the volume-menu update and draw callbacks (state set up by fn_8020D178). */
    s_volMenuCallback = callback;
    s_volMenuDrawCallback = drawCallback;
#undef s_volMenuCallback
#undef s_volMenuDrawCallback
}

extern char lbl_8055EE94;
/* Returns lbl_8055EE94 (volMenuActive): nonzero while the volume-control menu
 * panel is open. Callers use this to suppress input prompts/updates while it is. */
char fn_8020DE1C(void) {
    return lbl_8055EE94;
}
