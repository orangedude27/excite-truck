// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void activateDashSoundSlot(void);
extern s32 isChallengeTaskActive(void);
extern s32 handleMenuInputAlternate(s32);

extern void fn_8000C964(void);
extern void fn_8000CD24(void);
extern u32 isMenuSlotSelectable(s32);
extern s32 fn_8000C840(void);
extern char lbl_80558A7C[];
extern void fn_80230B5C(void *);
extern void DrawList_loadMatrix(void *);
extern void setCameraProjection(f32, f32, f32);
extern void drawSolidQuad(s32, f32, f32, f32, f32);
extern void boundedSprintf(void *, s32, const char *, ...);
extern void hudSetEntryText(void *, const char *, ...);
extern void setUiText(void *, const char *, ...);
extern void hudDrawWidgetArt(void *, void *, const char *, s32, ...);
extern void computeHighlightPulse(u8 *, f32 *, u32 *, s32);
extern void DrawList_resetAlpha(void);
extern const char lbl_80558A74[];
extern s32 lbl_80560210, lbl_80560214;
extern f32 lbl_8056021C, lbl_80560220, lbl_80560224, lbl_80560228;
extern f32 lbl_8056022C, lbl_80560230, lbl_80560234, lbl_80560238;

extern const char lbl_80558A70[];
extern s32 getLocalizedText(s32);
extern void drawEntryText(void);
extern void flushQueuedDrawing(void);

extern s32 menuSelectedIndex;
extern u8 audioActiveFlag;
extern u8 audioFlagB;
extern u8 lbl_8055D406;
extern u8 audioFlagD;
extern s32 menuConfirmCallback;
extern s32 menuFrameCallback;
extern s32 menuAudioSlot;
extern void **menuSaveObject;
extern void **menuSoundObjectA;
extern void **menuSoundObjectB;
extern s32 menuVolumeHandle;

void destroySoundObject(void*, u32);
void fn_80128668(void*);
s32 findOpenPlayerIndex(void);
void releaseMixerVolumeHandle(s32);

// Externs for initPauseMenuUiResources
extern u8 lbl_802FC058[];
extern s32 allocMixerVolumeHandle(void*);
extern void setSoundGroupVolume(f32);
extern s32 createSaveObject(void*);
extern s32 createSoundObject(void*, s32);
extern f32 lbl_80560218;

// Externs for pauseMenuAudio, resumeMenuAudio
extern f32 getEffectiveMasterVolume(void);
extern s32 fn_80265D64(void);
extern void __AXDSPInitCallback_801769E0(void);
extern void pauseSoundManager(void);
extern void updateUiAnimationClock(s32);
extern f32 lbl_80560234;

// Externs for resumeMenuAudio
extern char lbl_802FC1CC[];
extern void resumeSoundManager(void);
extern void Abend_Log(const char*, ...);
extern void Sound_start(void);

// Externs for findOpenPlayerIndex
extern s32 isGameplayOverlayActive(s32);
extern u32 __AXGetStackHead_80137CFC(s32);
extern s32 RjoyIsPadConnected(void);
extern s32 getPlayerEntryCount(void);

/* Deleting-destructor wrapper for a sound object: destroys it (without freeing) and, when deleteFlag > 0, frees the block; returns the object pointer. */ s32 deleteSoundObject(s32 soundObject, s32 deleteFlag) {
    /* Destroys an object and optionally deletes it. */
    if (soundObject != 0) {
        destroySoundObject((void*)soundObject, 0);
        if (deleteFlag > 0) {
            fn_80128668((void*)soundObject);
        }
    }
    return soundObject;
}

#pragma scheduling invalid_target
void fn_8000D000(s32 paramA, s32 paramB, s32 paramC) {
    /* InitAudioState: store initial audio params, set active flags, and cache free audio slot. */
#define sAudioParamA menuConfirmCallback
#define sAudioActiveFlag audioActiveFlag
#define sAudioFlagB audioFlagB
#define sAudioFlagC lbl_8055D406
#define sAudioFlagD audioFlagD
#define sAudioParamB menuFrameCallback
#define sAudioParamC menuSelectedIndex
#define sAudioSlot menuAudioSlot
#define FindFreeAudioSlot findOpenPlayerIndex
    sAudioParamA = paramA;
    sAudioActiveFlag = 1;
    sAudioFlagB = 0;
    sAudioFlagC = 0;
    sAudioFlagD = 0;
    sAudioParamB = paramB;
    sAudioParamC = paramC;
    sAudioSlot = FindFreeAudioSlot();
#undef sAudioParamA
#undef sAudioActiveFlag
#undef sAudioFlagB
#undef sAudioFlagC
#undef sAudioFlagD
#undef sAudioParamB
#undef sAudioParamC
#undef sAudioSlot
#undef FindFreeAudioSlot
}
void fn_8000D000(s32, s32, s32);
#define sAudioFlagD audioFlagD
void fn_8000D048(void) {
    /* Initialize the audio state, then set audio flag D active. */
    ((void (*)(void))fn_8000D000)();
    sAudioFlagD = 1;
}
#undef sAudioFlagD

/* Reset the pause/menu audio state and create its resources: mixer volume handle, save object and the two menu sound objects (counterpart of releasePauseMenuUiResources). */ void initPauseMenuUiResources(void) {
    /* Initialize pause/menu UI state and create its mixer, layout and sound resources. */
    volatile u8 *audioFlagPtr = &audioActiveFlag;

    *audioFlagPtr = 0;
    audioFlagB = 0;
    audioFlagD = 0;
    menuSelectedIndex = 0;
    menuConfirmCallback = 0;
    menuFrameCallback = 0;
    menuVolumeHandle = allocMixerVolumeHandle((void*)(lbl_802FC058 + 0x140));
    setSoundGroupVolume(lbl_80560218);
    menuSaveObject = (void**)createSaveObject((void*)(lbl_802FC058 + 0x14C));
    menuSoundObjectA = (void**)createSoundObject((void*)(lbl_802FC058 + 0x158), 0);
    menuSoundObjectB = (void**)createSoundObject((void*)(lbl_802FC058 + 0x164), 0);
    menuAudioSlot = -1;
}

#pragma cplusplus on
extern "C" void releasePauseMenuUiResources(void) {
    /* Release the mixer volume handle, save object and sound objects created by the
     * pause/menu UI init (initPauseMenuUiResources), then clear the audio state flags. */
    class Object {
    public:
        virtual void release(s32);
    };
    Object *obj;

    obj = (Object *)menuSoundObjectA;
    if (obj != NULL) {
        if (obj != NULL)
            obj->release(1);
        menuSoundObjectA = NULL;
    }
    obj = (Object *)menuSoundObjectB;
    if (obj != NULL) {
        if (obj != NULL)
            obj->release(1);
        menuSoundObjectB = NULL;
    }
    obj = (Object *)menuSaveObject;
    if (obj != NULL) {
        if (obj != NULL)
            obj->release(1);
        menuSaveObject = NULL;
    }
    releaseMixerVolumeHandle((s32)&menuVolumeHandle);
    audioActiveFlag = 0;
    audioFlagB = 0;
    audioFlagD = 0;
}
#pragma cplusplus off
void pauseMenuAudio(void) {
    /* Pause the menu audio: refresh sound object A's volume/state, re-init the audio DSP,
       pause the sound manager, reset the selected menu index, mute the mixer group to 0.0,
       and tick the UI animation clock. Counterpart of resumeMenuAudio. */
    u8 *soundObj;

    if (menuSoundObjectA != NULL) {
        f32 volume = getEffectiveMasterVolume();
        f32 *volumePtr = (f32 *)((u8 *)menuSoundObjectA + 8);
        if (volume != *volumePtr) {
            *(u8 *)((u8 *)menuSoundObjectA + 0x4D) = 1;
            *volumePtr = volume;
        }
        soundObj = (u8 *)menuSoundObjectA;
        soundObj[0x49] = 1;
        soundObj[0x4B] = 0;
        soundObj[0x4A] = 0;
    }

    if (fn_80265D64() == 0) {
        __AXDSPInitCallback_801769E0();
    }

    pauseSoundManager();
    menuSelectedIndex = 0;
    ((void (*)(s32, f32))setSoundGroupVolume)(menuVolumeHandle, lbl_80560234);
    updateUiAnimationClock(1);
}

#pragma scheduling invalid_target
/* Resume menu audio: refresh sound object B's volume/state, set the group volume to full (1.0), unpause the sound manager, then log-and-clear the escape flag or start sound. */ void resumeMenuAudio(void) {
    /* Update the active UI/audio object, refresh mixer volume, then handle leave/escape flow. */
    u8 *soundObj;
    if (menuSoundObjectB != NULL) {
        f32 volume = getEffectiveMasterVolume();
        f32 *volumePtr = (f32*)((u8*)menuSoundObjectB + 8);
        if (volume != *volumePtr) {
            *(u8*)((u8*)menuSoundObjectB + 0x4D) = 1;
            *volumePtr = volume;
        }
        soundObj = (u8*)menuSoundObjectB;
        soundObj[0x49] = 1;
        soundObj[0x4B] = 0;
        soundObj[0x4A] = 0;
    }
    ((void (*)(s32, f32))setSoundGroupVolume)(menuVolumeHandle, lbl_80560218);
    resumeSoundManager();
    if (audioActiveFlag != 0) {
        Abend_Log(lbl_802FC1CC);
        audioActiveFlag = 0;
        return;
    }
    Sound_start();
}
void fn_8000D19C(void) {
    /* Update the cached audio slot while the audio flag is set; clear it if no slot is available. */
#define sAudioFlagD audioFlagD
#define sAudioSlot menuAudioSlot
#define FindFreeAudioSlot findOpenPlayerIndex
    if (sAudioFlagD != 0) {
        sAudioSlot = FindFreeAudioSlot();
        if (sAudioSlot == -1) {
            sAudioFlagD = 0;
        }
    }
#undef sAudioFlagD
#undef sAudioSlot
#undef FindFreeAudioSlot
}

#pragma cplusplus on
__declspec(section ".sdata") extern const char lbl_80558A70[];
__declspec(section ".sdata") extern const char lbl_80558A74[];
__declspec(section ".sdata") extern char lbl_80558A7C[];
#pragma processor 750
#pragma use_lmw_stmw off
#pragma opt_propagation on
#pragma opt_loop_invariants off
#pragma opt_common_subs off
extern "C" void fn_8000D1DC(void) {
    struct Dummy { public: virtual void *f2(); virtual s32 *get3(const char *); virtual void *f4(); virtual s32 *get5(const char *); };
    struct Info { u32 a, b, c, d; f32 e; u32 f, g, h; };
    struct Update { u32 value, x, y, flags; f32 z, w; u32 color; };
    f32 matrix[12];
    char name0[0x20], name1[0x20];
    struct Info item;
    struct Update out;
    u8 alpha;
    f32 baseVal, scale, factor, selectedVal;
    f32 temp_f0, temp_f1, temp_f1_2, temp_f2, temp_f3, temp_f4, temp_f5, temp_f7;
    s32 temp_r8;
    register s32 i, selected;
    register u8 *base = lbl_802FC058;
    register s32 *obj;
    if (audioFlagB != 0) {
        fn_8000C964();
        goto done;
    }
    if (menuFrameCallback != 0) {
        ((void (*)(void))(u32)menuFrameCallback)();
    }
    fn_80230B5C(matrix);
    DrawList_loadMatrix(matrix);
    setCameraProjection(lbl_80560218, lbl_8056021C, lbl_80560220);
    drawSolidQuad(0x7F000000, lbl_80560224, lbl_80560228, lbl_8056022C, lbl_80560230);
    if (audioFlagD != 0) {
        fn_8000CD24();
        goto done;
    }
    if (menuSaveObject != 0) {
        setUiText(menuSaveObject, lbl_80558A7C, lbl_80558A70, getLocalizedText((s32)(base + 0x198)));
        factor = lbl_80560234;
        scale = lbl_80560238;
        i = 0;
        baseVal = lbl_80560218;
        do {
            if (isMenuSlotSelectable(i) != 0) {
                boundedSprintf(name0, 0x20, (const char *)base + 0x94, i);
                boundedSprintf(name1, 0x20, lbl_80558A74, i);
                selected = (i == menuSelectedIndex);
                obj = ((Dummy *)menuSaveObject)->get3(name1);
                item = *(struct Info *)obj;
                alpha = 0xFF;
                selectedVal = factor;
                if (selected != 0) computeHighlightPulse(&alpha, &selectedVal, &item.g, 1);
                if (((s32 (*)(s32))fn_8000C840)(i) == 0) item.g = (item.g & 0xFFFFFF) | 0x80000000;
                obj = ((Dummy *)menuSaveObject)->get5(name0);
                if (obj != 0) {
                    if (((s32 (*)(s32))fn_8000C840)(i) == 0) obj[6] = (obj[6] & 0xFFFFFF) | 0x80000000;
                    ((void (*)(void *, void *, const char *, s32))hudDrawWidgetArt)(menuSaveObject, obj, (const char *)base + 0xA4, ((-selected | selected) >> 31) + 2);
                    if (selected != 0) {
                        out.value = obj[0]; out.x = obj[1]; out.y = obj[2]; out.flags = obj[3]; out.z = ((f32 *)obj)[4]; out.w = ((f32 *)obj)[5];
                        temp_f0 = baseVal + selectedVal;
                        temp_f2 = *(f32 *)&out.y;
                        temp_f1 = out.z;
                        temp_f7 = out.w;
                        temp_f5 = scale * temp_f1 * selectedVal;
                        temp_r8 = obj[6];
                        temp_f4 = *(f32 *)&out.x - temp_f5;
                        temp_f3 = scale * temp_f7 * selectedVal;
                        out.z = temp_f1 * temp_f0;
                        temp_f1_2 = temp_f2 - temp_f3;
                        *(f32 *)&out.x = temp_f4;
                        *(f32 *)&out.y = temp_f1_2;
                        out.w = temp_f7 * temp_f0;
                        out.color = (temp_r8 & 0x00FF0000) | ((u32)alpha << 24) | (temp_r8 & 0xFFFF);
                        ((void (*)(void *, void *, const char *, s32, u8, s32, f32, f32, f32, f32, f32, f32, f32))hudDrawWidgetArt)(
                            menuSaveObject, &out, (const char *)base + 0xA4, 1, alpha, temp_r8,
                            temp_f1_2, temp_f2, temp_f3, temp_f4, temp_f5, selectedVal, temp_f7);
                    }
                }
                hudSetEntryText(&item, lbl_80558A70, (const char *)getLocalizedText(*(s32 *)(base + 0x40 + i * 4)));
            }
            ++i;
        } while (i < 4);
        ((Dummy *)menuSaveObject)->get3((const char *)base + 0xB0);
        drawEntryText();
        ((Dummy *)menuSaveObject)->get3((const char *)base + 0xC0);
        drawEntryText();
    }
done:
    flushQueuedDrawing();
    DrawList_resetAlpha();
}
/* Handle menu/controller input: dispatch to the alternate handler when active, cycle/select the current slot for navigation keys, and run the confirm callback. */ extern "C" s32 handleMenuInput(s32 messageId) {
    /* Handle menu/controller input: dispatch to alternate handler when active,
       cycle/select the current slot for navigation keys, and run the confirm callback. */
    if (audioFlagB != 0) {
        return handleMenuInputAlternate(messageId);
    }
    if (audioFlagD != 0) {
        return 0;
    }
    switch (messageId) {
    case 0x1B:
        audioActiveFlag = 0;
        if (((s32 (*)(s32))menuConfirmCallback)(0) == 0) {
            audioActiveFlag = 1;
        }
        break;
    case 0x126:
        menuSelectedIndex = (menuSelectedIndex + 3) % 4;
        while (isMenuSlotSelectable(menuSelectedIndex) == 0 || ((s32 (*)(s32))fn_8000C840)(menuSelectedIndex) == 0) {
            menuSelectedIndex = (menuSelectedIndex + 3) % 4;
        }
        updateUiAnimationClock(1);
        break;
    case 0x128:
        menuSelectedIndex = (menuSelectedIndex + 1) % 4;
        while (isMenuSlotSelectable(menuSelectedIndex) == 0 || ((s32 (*)(s32))fn_8000C840)(menuSelectedIndex) == 0) {
            menuSelectedIndex = (menuSelectedIndex + 1) % 4;
        }
        updateUiAnimationClock(1);
        break;
    case 0x53:
        menuSelectedIndex = 0;
    case 0x58:
    case 0xD:
        if (menuSelectedIndex == 3 && isChallengeTaskActive() == 0) {
            audioFlagB = 1;
            lbl_8055D406 = 0;
        } else if (((s32 (*)(s32))fn_8000C840)(menuSelectedIndex) != 0) {
            audioActiveFlag = 0;
            if (((s32 (*)(s32))menuConfirmCallback)(menuSelectedIndex) == 0) {
                audioActiveFlag = 1;
            }
        }
        break;
    default:
        return 0;
    }
    activateDashSoundSlot();
    return 1;
}

#pragma cplusplus reset
u8 Sound_isActive(void) {
    /* Return the global audio-active flag (1 while audio is running). */
#define sAudioActiveFlag audioActiveFlag
    return sAudioActiveFlag;
#undef sAudioActiveFlag
}

s32 fn_8000D764(void) {
    /* Return a free audio slot index, or -1 when audio is already active. */
    if (audioActiveFlag != 0) {
        return -1;
    }
    return findOpenPlayerIndex();
}

extern s32 isBootOption400Set(void);
/* Return 1 when boot option bit 0x400 (lbl_8055D5A0 bit 10) is clear. */
s32 isBootOption400Clear(void) {
    return isBootOption400Set() == 0;
}

#pragma dont_inline on
#pragma scheduling invalid_target
u32 isMenuSlotSelectable(s32 slot) {
    /* Whether the menu may offer the queried slot (the four slots are drawn and
     * cycled through with this test, and fn_8000C840's own check).  With the
     * usual boot option -- bit 0x400 clear, which isBootOption400Clear reports as 1 --
     * every slot is offered.  With that option set, slot 2 is hidden: the
     * (2-slot)|(slot-2) pair is zero only for slot 2, so its sign bit shifted
     * down gives 0 there and 1 for every other slot. */
#define BootOptionOffersAllSlots isBootOption400Clear /* 1 when boot option bit 0x400 is clear */
#define HiddenSlot 2

    switch (BootOptionOffersAllSlots()) {
        case 0:
            break;
        default:
            return 1;
    }
    return (u32)((HiddenSlot - slot) | (slot - HiddenSlot)) >> 31;
#undef BootOptionOffersAllSlots
#undef HiddenSlot
}
#pragma scheduling on
#pragma dont_inline off
/* Slot-availability predicate for the menu: always reports the queried slot as enabled (nonzero). */
s32 fn_8000C840(void) {
    return 1;
}

/* Alternate menu input handler: runs while sAudioFlagB marks the four-entry
   game-loop menu as active.  0x126/0x128 toggle sAudioFlagC and refresh the UI
   animation clock; 0x1B/0x53 clear sAudioFlagC and fall through; 0x58/0xD (and
   the fall-through) confirm the highlighted slot sAudioParamC through the
   menu's confirm callback sAudioParamA -- sAudioActiveFlag is cleared and set
   from the callback's result -- or clear sAudioFlagB when sAudioFlagC is not
   set.  Returns 1 when the message was handled, 0 otherwise. */
s32 handleMenuInputAlternate(s32 messageId) {
#define sAudioActiveFlag audioActiveFlag
#define sAudioFlagB audioFlagB
#define sAudioFlagC lbl_8055D406
#define sAudioParamA menuConfirmCallback
#define sAudioParamC menuSelectedIndex
#define SlotIsEnabled fn_8000C840
    switch (messageId) {
    case 0x126:
        if (sAudioFlagC == 0) { sAudioFlagC = 1; updateUiAnimationClock(1); }
        goto done;
    case 0x128:
        if (sAudioFlagC != 0) { sAudioFlagC = 0; updateUiAnimationClock(1); }
        goto done;
    case 0x1B:
    case 0x53:
        sAudioFlagC = 0;
    case 0x58:
    case 0xD:
        if (sAudioFlagC != 0) {
            if (((s32 (*)(s32))SlotIsEnabled)(sAudioParamC) != 0) {
                sAudioActiveFlag = 0;
                if (((s32 (*)(s32))sAudioParamA)(sAudioParamC) == 0) sAudioActiveFlag = 1;
            }
        } else sAudioFlagB = 0;
        goto done;
    default:
        return 0;
    }
done:
    activateDashSoundSlot();
    return 1;
#undef sAudioActiveFlag
#undef sAudioFlagB
#undef sAudioFlagC
#undef sAudioParamA
#undef sAudioParamC
#undef SlotIsEnabled
}

extern void fn_80230B5C(void *);
extern void DrawList_loadMatrix(void *);
extern void setCameraProjection(f32, f32, f32);
extern void drawSolidQuad(s32, f32, f32, f32, f32);
extern void boundedSprintf(void *, s32, const char *, ...);
extern void hudSetEntryText(void *, const char *, ...);
extern void setUiText(void *, const char *, ...);
extern void hudDrawWidgetArt(void *, void *, const char *, s32, ...);
extern void computeHighlightPulse(u8 *, f32 *, u32 *, s32);
extern void DrawList_resetAlpha(void);
extern const char lbl_80558A74[];
extern s32 lbl_80560210, lbl_80560214;
extern f32 lbl_8056021C, lbl_80560220, lbl_80560224, lbl_80560228;
extern f32 lbl_8056022C, lbl_80560230, lbl_80560234, lbl_80560238;
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void fn_8000C964(void) {
class Dummy { public: virtual void *f2(); virtual s32 *get3(const char *); virtual void *f4(); virtual s32 *get5(const char *); };
struct Info { u32 a, b, c, d; f32 e; u32 f, g, h; };
struct Update { u32 value, x, y, flags; f32 z, w; u32 color; };
f32 matrix[12];
char name0[0x20], name1[0x20];
struct Info item;
struct Update out;
s32 labels[2];
u8 alpha;
f32 baseVal, scale, factor, selectedVal;
f32 temp_f0, temp_f1, temp_f1_2, temp_f2, temp_f3, temp_f4, temp_f5, temp_f7;
s32 temp_r8, drawMode;
register u8 *base = lbl_802FC058;
register s32 *labelp;
register s32 i, selected;
register s32 *obj;
fn_80230B5C(matrix);
DrawList_loadMatrix(matrix);
setCameraProjection(lbl_80560218, lbl_8056021C, lbl_80560220);
drawSolidQuad(0x7F000000, lbl_80560224, lbl_80560228, lbl_8056022C, lbl_80560230);
if (menuSaveObject != 0) {
labels[0] = lbl_80560210;
labels[1] = lbl_80560214;
setUiText(menuSaveObject, (const char *)base + 0x68, lbl_80558A70, getLocalizedText(((s32 *)(base + 0x40))[menuSelectedIndex]));
setUiText(menuSaveObject, (const char *)base + 0x78, lbl_80558A70, getLocalizedText((s32)(base + 0x84)));
factor = lbl_80560234;
labelp = labels;
scale = lbl_80560238;
i = 0;
baseVal = lbl_80560218;
do {
boundedSprintf(name0, 0x20, (char *)(base + 0x94), i + 1);
boundedSprintf(name1, 0x20, lbl_80558A74, i + 1);
obj = ((Dummy *)menuSaveObject)->get3(name1);
selected = 0;
item.a = obj[0]; item.b = obj[1]; item.c = obj[2]; item.d = obj[3];
item.e = ((f32 *)obj)[4];
item.f = obj[5]; item.g = obj[6]; item.h = obj[7];
alpha = 0xFF;
selectedVal = factor;
if ((i == 0 && lbl_8055D406 != 0) || (i == 1 && lbl_8055D406 == 0)) selected = 1;
if (selected != 0) computeHighlightPulse(&alpha, &selectedVal, &item.g, 1);
obj = ((Dummy *)menuSaveObject)->get5(name0);
if (obj != 0) {
if (((s32 (*)(s32))fn_8000C840)(i) == 0) obj[6] = (obj[6] & 0xFFFFFF) | 0x80000000;
drawMode = ((-selected | selected) >> 31) + 2;
((void (*)(void *, void *, const char *, s32))hudDrawWidgetArt)(menuSaveObject, obj, (char *)(base + 0xA4), drawMode);
if (selected != 0) {
out.value = obj[0]; out.x = obj[1]; out.y = obj[2]; out.flags = obj[3]; out.z = ((f32 *)obj)[4];
temp_f0 = baseVal + selectedVal;
temp_f4 = *(f32 *)&out.x;
temp_f2 = *(f32 *)&out.y;
temp_f1 = out.z;
temp_f5 = (scale * temp_f1) * selectedVal;
temp_f7 = ((f32 *)obj)[5];
out.w = temp_f7;
temp_r8 = obj[6];
temp_f3 = (scale * temp_f7) * selectedVal;
out.z = temp_f1 * temp_f0;
temp_f4 = temp_f4 - temp_f5;
temp_f1_2 = temp_f2 - temp_f3;
*(f32 *)&out.x = temp_f4;
*(f32 *)&out.y = temp_f1_2;
out.w = temp_f7 * temp_f0;
out.color = (temp_r8 & 0x00FF0000) | ((u32)alpha << 24) | (temp_r8 & 0xFFFF);
((void (*)(void *, void *, const char *, s32, u8, s32, f32, f32, f32, f32, f32, f32, f32))hudDrawWidgetArt)(menuSaveObject, &out, (char *)(base + 0xA4), 1, alpha, temp_r8, temp_f1_2, temp_f2, temp_f3, temp_f4, temp_f5, selectedVal, temp_f7);
}
}
hudSetEntryText(&item, lbl_80558A70, (const char *)getLocalizedText(*labelp));
++i; ++labelp;
} while (i < 2);
((Dummy *)menuSaveObject)->get3((const char *)base + 0xB0);
drawEntryText();
((Dummy *)menuSaveObject)->get3((const char *)base + 0xC0);
drawEntryText();
}
flushQueuedDrawing();
DrawList_resetAlpha();
}
#pragma cplusplus reset
/* Returns the index of the first active, unoccupied AX stack entry, or -1 if none is available. */
/* Returns the index of the first player whose active overlay is gameplay and whose controller pad is connected, or -1 if none. */ s32 findOpenPlayerIndex(void) {
    s32 playerSlot = 0;
    goto compare;
body:
    if (isGameplayOverlayActive(playerSlot) != 0) {
        __AXGetStackHead_80137CFC(playerSlot);
        if (RjoyIsPadConnected() == 0) {
            return playerSlot;
        }
    }
    playerSlot++;
compare:
    if (playerSlot < getPlayerEntryCount()) {
        goto body;
    }
    return -1;
}

extern void drawUiFrameArtSet(void *, s32, s32);
extern void gameToScreenPosition(f32 *, f32 *, s32, f32, f32);
extern s32 getLocalizedText(s32);
extern void drawEntryText(void);
extern void drawWordWrappedText(s32, s32, f32, f32, f32, f32, const char *, ...);
extern void flushQueuedDrawing(void);
extern f32 lbl_80560248;
extern s32 lbl_80560240;
extern s32 lbl_80560244;
extern const char lbl_80558A70[];
#pragma cplusplus on
#pragma scheduling on
extern "C" void gameToScreenPosition(f32 *, f32 *, s32, f32, f32);
struct ConfigService {
    virtual void slot0();
    virtual void *lookup(const char *);
    virtual void slot2();
    virtual void *open(const char *);
    virtual void *find(const char *);
};
#pragma push
#pragma scheduling 603
extern "C" void fn_8000CD24(void) {
    struct ConfigService {
        virtual void slot0();
        virtual void *lookup(const char *);
        virtual void slot2();
        virtual void *open(const char *);
        virtual void *find(const char *);
    };
    ConfigService *service;
    u8 *base = lbl_802FC058;
    void *object;
    void *temp;
    f32 out0;
    f32 out1;
    s32 names[2];

    service = (ConfigService *)menuSaveObject;
    if (service == 0) return;
    object = service->open((const char *)base + 0xFC);
    if (object != 0) {
        temp = ((ConfigService *)*(volatile void ***)&menuSaveObject)->find((const char *)base + 0x108);
        drawUiFrameArtSet(object, 0x96FFFFFF, (s32)temp);
    }
    ((ConfigService *)*(volatile void ***)&menuSaveObject)->lookup((const char *)base + 0x118);
    drawEntryText();
    temp = ((ConfigService *)*(volatile void ***)&menuSaveObject)->lookup((const char *)base + 0x12C);
    if (temp == 0) return;
    names[0] = lbl_80560240;
    names[1] = lbl_80560244;
    gameToScreenPosition(&out0, &out1, *(s32 *)((u8 *)temp + 0xC), *(f32 *)((u8 *)temp + 4), *(f32 *)((u8 *)temp + 8));
    s32 name = getLocalizedText(names[menuAudioSlot]);
    f32 t10 = *(f32 *)((u8 *)temp + 0x10);
    ((void (*)(s32, s32, f32, f32, f32, f32, const char *, ...))drawWordWrappedText)(
        *(s32 *)((u8 *)temp + 0x18),
        *(s32 *)((u8 *)temp + 0x14),
        t10,
        out0,
        out1,
        *(f32 *)((u8 *)object + 0x10) - lbl_80560248,
        lbl_80558A70,
        name);
    flushQueuedDrawing();
}
#pragma pop
