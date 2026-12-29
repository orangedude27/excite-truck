#include <stdarg.h>
typedef signed long s32;
typedef s32 (*UnkFunc)(s32);
extern s32 sOptionsState[];
/* Options-screen state words shared by the audio/video options page: the pending
 * value of each setting followed by the value last applied to the hardware. */
typedef struct OptionsState {
    s32 displayMode;         /* +0x00 pending display mode */
    s32 appliedDisplayMode;  /* +0x04 display mode in effect */
    s32 soundMode;           /* +0x08 pending sound mode */
    s32 appliedSoundMode;    /* +0x0C sound mode in effect */
    float musicVolume;       /* +0x10 music volume 0..1 */
    float effectsVolume;     /* +0x14 sound-effects volume 0..1 */
} OptionsState;
extern s32 SetEffectsVolume(float);
extern s32 NullMixerSetSoundMode(s32);
extern s32 setMusicVolumeSetting(float);
extern s32 setDisplayMode(s32);
extern s32 Abend_Log(s32, ...);
/* fn_80128668 = freeNewedObject: releases an object allocated by C++ new (MemFreeRing(object, 3)). */
#define freeNewedObject fn_80128668

extern s32 fn_80128668();
extern s32 freeNewArrayBlock(s32);
#pragma push
#pragma small_data off
extern char sUIOptionsMessages[];
#pragma pop
extern s32 isCurrentPlayerSecondaryListValid(s32);
extern s32 setActiveWindowMenuIndex(void *);
extern s32 UIIsGroupVisible(s32);
extern s32 hideActiveWindowGroup(s32);
extern s32 showActiveWindowGroup(s32);
extern s32 getLocalizedText(void *);
extern s32 getCurrentIdentSlot(void);
extern char *getIdentSlotName(s32);
extern s32 showConfirmDialog(s32, s32, s32);
#pragma push
#pragma small_data off
__declspec(section ".data") extern s32 lbl_8034109C;
#pragma pop
extern s32 sDisplayModeLogFormat;
extern s32 gOptionsMenuWidget;
extern void *sEraseDataWidget;
extern s32 lbl_802FA040[];
extern s32 sModuleStateBlock_8023B590_[];
extern s32 runDescriptorUiFlow(void *, s32, s32, s32);
__declspec(section ".sdata") extern char sEmptyLabel[];
__declspec(section ".sdata") extern char lbl_8055BABC[];
__declspec(section ".sdata") extern char sEmptyItemLabel[];
__declspec(section ".sdata") extern char lbl_8055BACC[];
__declspec(section ".sdata") extern char lbl_8055BAD4[];
__declspec(section ".sdata") extern char lbl_8055BADC[];
__declspec(section ".sdata") extern char lbl_8055BAE8[];
__declspec(section ".sdata") extern char lbl_8055BAF0[];
__declspec(section ".sdata") extern char lbl_8055BAF8[];
__declspec(section ".sdata") extern char dbgEmptyLabel[];
extern s32 sanitizeIdentName(void);
extern s32 openSoundOptionsMenu(void);
extern s32 openDisplaySettingsMenu(void);
extern s32 clearIdentSlots(void);
extern s32 openAudioOptionsMenu(void);
extern s32 getInputNibble(void);
extern s32 fn_8023D4B8(void);
extern s32 runSettingsAdjustMenu(void);
extern s32 noopUiCommandHandler(void);
extern s32 fn_802449A0(void);
extern s32 fn_8024C070(void);
extern s32 noopMenuSelectionHandler(void);
extern s32 fn_80257284(void);
extern s32 confirmEraseData(s32);
extern void uiAnimeScriptGetSetValue(void);
extern s32 Abend_Panic(const char *, ...);

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern s32 lbl_8034127C[];
extern float lbl_80563730;
extern s32 drawTextIntArgs(s32, s32, s32, s32, s32, s32, s32, s32, s32, float);

extern void* savedWindowMenuIndex;
s32 getActiveWindowMenuIndex(void);
/* Return nonzero when the current player's secondary list (index 1) is valid. */
/* Nonzero when the current player's secondary event list (slot 1) validates, i.e. every entry in it is valid. */ s32 isSecondaryEventListValid(void) {
    return isCurrentPlayerSecondaryListValid(1) != 0;
}

/* Menu action: capture the active window's current menu index (getActiveWindowMenuIndex)
   into the saved selection savedWindowMenuIndex, so the companion action restoreWindowMenuIndex
   can later restore it via setActiveWindowMenuIndex. */
/* Capture the active window's current menu index into the saved selection for later restore. */ void captureWindowMenuIndex(void) {
    savedWindowMenuIndex = (void*)getActiveWindowMenuIndex();
}

extern s32 setActiveWindowMenuIndex(void *);
extern s32 UIIsGroupVisible(s32);
extern s32 hideActiveWindowGroup(s32);
extern s32 showActiveWindowGroup(s32);
extern s32 getLocalizedText(void *);
extern s32 getCurrentIdentSlot(void);
extern s32 showConfirmDialog(s32, s32, s32);
extern s32 isCurrentPlayerSecondaryListValid(s32);
extern s32 hasTrackMusicSongs(void);
extern s32 disableActiveWindowGroup(s32);
extern s32 enableActiveWindowGroup(s32);
extern void *savedWindowMenuIndex;
#pragma push
#pragma small_data off
#pragma pop
extern char lbl_80340C44[];
extern char lbl_80340C24[];
extern s32 sOptionsState[];
/* Restores the active UI window's menu index from the value saved by captureWindowMenuIndex. */ void restoreWindowMenuIndex(void) {
#define sSavedMenuIndex savedWindowMenuIndex
#define SetMenuIndex    setActiveWindowMenuIndex
    /* Restore the active UI window's menu index from the value saved by captureWindowMenuIndex. */
    SetMenuIndex(sSavedMenuIndex);
#undef sSavedMenuIndex
#undef SetMenuIndex
}

#pragma push
#pragma use_lmw_stmw off
void fn_80239AC0(void)
{
#pragma opt_common_subs off
    typedef struct {
        s32 a;
        s32 b;
        s32 c;
        s32 d;
        s32 e;
    } UiItem;

    s32 done = 0;
    while (1) {
        s32 vals[80];
        UiItem args;
        s32 r;

        vals[0] = (s32)&sEmptyLabel; vals[1] = 8; vals[2] = (s32)restoreWindowMenuIndex; vals[3] = 0; vals[4] = 0;
        vals[5] = (s32)&lbl_8055BABC; vals[6] = 8; vals[7] = (s32)captureWindowMenuIndex; vals[8] = 1; vals[9] = 0;
        vals[10] = (s32)&sEmptyItemLabel; vals[11] = 6; vals[12] = 0; vals[13] = -1; vals[14] = 0x1b;
        vals[15] = (s32)&lbl_8055BACC; vals[16] = 0; vals[17] = 0; vals[18] = 0; vals[19] = 0;
        vals[20] = (s32)&lbl_8055BAD4; vals[21] = 0; vals[22] = 0; vals[23] = 8; vals[24] = 0;
        vals[25] = (s32)(sUIOptionsMessages + 0x2c); vals[26] = 0; vals[27] = 0; vals[28] = 3; vals[29] = 0;
        vals[30] = (s32)&lbl_8055BADC; vals[31] = 0; vals[32] = 0; vals[33] = 0xa; vals[34] = 0;
        vals[35] = (s32)(sUIOptionsMessages + 0x38); vals[36] = 0; vals[37] = 0; vals[38] = 0xb; vals[39] = 0;
        vals[40] = (s32)&lbl_8055BAE8; vals[41] = 0; vals[42] = 0; vals[43] = 0x10; vals[44] = 0;
        vals[45] = (s32)(sUIOptionsMessages + 0x44); vals[46] = 0; vals[47] = 0; vals[48] = 4; vals[49] = 0;
        vals[50] = (s32)(sUIOptionsMessages + 0x50); vals[51] = 0; vals[52] = 0; vals[53] = 5; vals[54] = 0;
        vals[55] = (s32)(sUIOptionsMessages + 0x60); vals[56] = 0; vals[57] = (s32)confirmEraseData; vals[58] = 6; vals[59] = 0;
        vals[60] = (s32)&lbl_8055BAF0; vals[61] = 0; vals[62] = 0; vals[63] = 0xc; vals[64] = 0;
        vals[65] = (s32)&lbl_8055BAF8; vals[66] = 0; vals[67] = 0; vals[68] = 0xd; vals[69] = 0;
        vals[70] = (s32)&dbgEmptyLabel; vals[71] = 8; vals[72] = (s32)uiAnimeScriptGetSetValue; vals[73] = 2; vals[74] = 0;
        vals[75] = sModuleStateBlock_8023B590_[0];
        vals[76] = sModuleStateBlock_8023B590_[1];
        vals[77] = sModuleStateBlock_8023B590_[2];
        vals[78] = sModuleStateBlock_8023B590_[3];
        vals[79] = sModuleStateBlock_8023B590_[4];
        args = *(UiItem *)&lbl_802FA040;
        args.b = (s32)vals;

        r = runDescriptorUiFlow(&args, -999, -999, 1);
        switch (r + 2) {
        case 17:
            getCurrentIdentSlot();
            sanitizeIdentName();
            break;
        case 2:
            openSoundOptionsMenu();
            break;
        case 6:
            openDisplaySettingsMenu();
            break;
        case 8:
            clearIdentSlots();
            done = 1;
            break;
        case 7:
            openAudioOptionsMenu();
            break;
        case 5:
            getInputNibble();
            fn_8023D4B8();
            break;
        case 10:
            runSettingsAdjustMenu();
            break;
        case 18:
            noopUiCommandHandler();
            break;
        case 11:
            fn_802449A0();
            break;
        case 14:
            fn_8024C070();
            break;
        case 13:
            noopMenuSelectionHandler();
            break;
        case 15:
            fn_80257284();
            break;
        case 0:
        case 1:
            done = 1;
            break;
        case 3:
        case 4:
        case 9:
        case 12:
        case 16:
            break;
        default:
            Abend_Panic(sUIOptionsMessages + 0x6c);
            break;
        }
        if (done) {
            break;
        }
    }
}

#pragma push
#pragma small_data off
/* Asks the player to confirm a change of the track-music setting.
 *
 * sOptionsState[6] is the music-slot state getTrackMusicMode() read for the settings
 * screen and [7] the copy taken with it (fn_80239F74); while they differ and at
 * least one song is available (hasTrackMusicSongs), the "confirm change" message box is
 * put up from its heading and body texts, and what it answers is returned.
 * Nothing to confirm: 1. */
s32 confirmTrackMusicChange(void) {
    s32 *state = (s32 *)sOptionsState;
    if (state[6] != state[7] && hasTrackMusicSongs()) {
        s32 bodyMsg = getLocalizedText(lbl_80340C44); /* TrackMusic:CONFIRM_CHANGE_BODY */
        s32 headMsg = getLocalizedText(lbl_80340C24); /* TrackMusic:CONFIRM_CHANGE_HEAD */
        return showConfirmDialog(headMsg, bodyMsg, 0);
    }
    return 1;
}
#pragma pop
#pragma push
#pragma scheduling 603
#pragma dont_inline on
/* Push the options state's volumes into the mixer, and apply/log the display mode and set the sound mode only when they changed (or forceApply is set). */ void applyAudioVideoOptions(void *__restrict statePtr, s32 forceApply) {
    OptionsState *state = (OptionsState *)statePtr;
    SetEffectsVolume(state->effectsVolume);
    setMusicVolumeSetting(state->musicVolume);
    if (forceApply != 0 || state->displayMode != state->appliedDisplayMode) {
        Abend_Log((s32)&sDisplayModeLogFormat, state->displayMode);
        setDisplayMode(state->displayMode);
    }
    if (forceApply != 0 || state->soundMode != state->appliedSoundMode) NullMixerSetSoundMode(state->soundMode);
}
#pragma dont_inline reset
#pragma pop
#pragma processor gekko

#pragma push
#pragma cplusplus on
/* Applies pending audio/video option changes, commits display and sound modes, and shows or hides UI group 0x1E based on the Erase Data widget state. */
extern "C" s32 applyOptionsAndToggleEraseDataGroup(void) {
    class UIOptionsWidget {
    public:
        virtual s32 f0(s32 *);
        virtual s32 f1(s32 *);
        virtual s32 f2(s32 *);
        virtual s32 f3(s32 *);
        virtual s32 f4(s32 *);
        virtual s32 f5(s32 *);
        virtual s32 f6(s32 *);
        virtual s32 f7(s32 *);
        virtual s32 f8(s32 *);
        virtual s32 f9(s32 *);
        virtual s32 f10(s32 *);
        virtual s32 f11(s32 *);
        virtual s32 f12(s32 *);
        virtual s32 f13(s32 *);
        virtual s32 f14(s32 *);
        virtual s32 f15(s32 *);
        virtual s32 f16(s32 *);
        virtual s32 f17(s32 *);
        virtual s32 f18(s32 *);
        virtual s32 f19(s32 *);
        virtual s32 f20(s32 *);
        virtual s32 f21(s32 *);
        virtual s32 isSelected(s32 *);
    };
    applyAudioVideoOptions(sOptionsState, 0);
    sOptionsState[1] = sOptionsState[0];
    sOptionsState[3] = sOptionsState[2];
    if (((UIOptionsWidget *)sEraseDataWidget)->isSelected(sOptionsState) != 0) {
        showActiveWindowGroup(0x1E);
    } else {
        hideActiveWindowGroup(0x1E);
    }
    return 0;
}
#pragma cplusplus reset
#pragma pop
/* Return this widget's byte field at offset 0x20. */
/* Erase-data widget vtable slot 22: returns the +0x20 page-selected flag (set by updateEraseDataPageFromMenu when menu index 4). */ unsigned char isEraseDataPageSelected(void *row) { return *(unsigned char *)((char *)row + 0x20); }

extern s32 getDisplayType(void);
extern s32 getSoundMode(void);
extern s32 getTrackMusicMode(void);
extern s32 runDescriptorUiFlow(void *, s32, s32, s32);
extern void *constructVideoListCustom(register void *arg0, register s32 arg1, register s32 arg2, ...);
extern void *constructStringMultiCustomSequence(register void *arg0, register s32 arg1, register s32 arg2, ...);
extern void *constructStringMultiCustom(register void *arg0, register s32 arg1, register s32 arg2, ...);
extern s32 sModuleStateBlock_8023B590_[];
extern void LoadFloatOption(s32, void *, void *);
extern void LoadIntOptionValue(s32, void *, void *);
extern void *constructVideoListCustom(register void *, register s32, register s32, ...);
extern void *constructStringMultiCustomSequence(register void *, register s32, register s32, ...);
extern void *constructStringMultiCustom(register void *, register s32, register s32, ...);
extern char lbl_80341038[];
#pragma opt_propagation off
__declspec(section ".data") extern s32 lbl_80340F78, lbl_80340F18, lbl_80340E58, lbl_80340EB8, lbl_80340DF8;
__declspec(section ".data") extern s32 lbl_802FA054[], jumptable_80340DAC[];
__declspec(section ".data") extern s32 lbl_803410D8, sVideoListCustomVTable;
void fn_80239F74(void) {
#pragma scheduling invalid_target
    typedef float f32;
    typedef unsigned char u8;
    typedef struct {
        f32 sp8, sC, s10, s14;
        s32 sp18; s32 *s1C; s32 sp20, s24, s28; s32 *s2C;
        u8 pad30[0x10];
        s32 sp40; u8 sp44; u8 pad45[3]; s32 *s48;
        u8 pad4C[0x10];
        s32 s5C, s60; u8 s64; u8 pad65[3]; s32 *s68;
        u8 pad6C[0x10];
        s32 s7C, s80; s32 *s84;
        u8 pad88[0x10];
        s32 s98, s9C;
        s32 sA0[8];
        s32 sC0[8];
        s32 sE0[8];
        s32 s100, s104, s108, s10C, s110;
        u8 pad114[4];
        s32 *s118; u8 s11C; u8 pad11D[3];
        s32 desc2[9];
        s32 buf0[11];
        s32 s170, s174; s32 *s178; s32 s17C, s180;
        s32 *s184; s32 s188; s32 *s18C; s32 s190, s194;
        s32 *s198; s32 s19C; s32 *s1A0; s32 s1A4, s1A8;
        s32 *s1AC; s32 s1B0; s32 *s1B4; s32 s1B8, s1BC;
        s32 *s1C0; s32 s1C4; s32 *s1C8; s32 s1CC, s1D0;
        s32 *s1D4; s32 s1D8; s32 *s1DC; s32 s1E0, s1E4;
        s32 *s1E8; s32 s1EC; s32 s1F0; s32 *s1F4; s32 s1F8;
        s32 *s1FC; s32 s200; s32 *s204; s32 s208, s20C;
        s32 *s210; s32 s214; s32 s218; s32 s21C, s220;
        s32 *s224; s32 s228; s32 *s22C; s32 s230, s234;
        s32 *s238; s32 s23C; s32 *s240; s32 s244, s248;
        s32 *s24C; s32 s250; s32 s254; s32 s258, s25C;
        s32 *s260; s32 s264; s32 *s268; s32 s26C; s32 *s270;
        s32 *s274; s32 s278; s32 *s27C; s32 s280, s284;
        s32 s288, s28C, s290, s294, s298;
    } Frame;
    extern s32 getDisplayType(void), getSoundMode(void), getTrackMusicMode(void);
    extern s32 getLocalizedText(void *);
    extern void *constructVideoListCustom(register void *, register s32, register s32, ...);
    extern void *constructStringMultiCustomSequence(register void *, register s32, register s32, ...);
    extern void *constructStringMultiCustom(register void *, register s32, register s32, ...);
    extern s32 lbl_8055BB08, lbl_8055BB10, lbl_8055BB18, lbl_8055BB20, lbl_8055BB28;
    extern s32 isOptionsMenuWidgetReady(void);
    extern void LoadFloatOption(s32, void *, void *);
    extern void LoadIntOptionValue(s32, void *, void *);
    extern void setFloatOption(s32, void *, f32);
    extern void setIntOption(s32, void *, s32);
    extern s32 validatePlayerGroupSlot(s32), hasTrackMusicSongs(void), trackMusicSetSlotStates(s32);
    extern s32 nandDeviceIsPresent(void), writeMemCardSaveImage(void);
    extern s32 clearEventPathGroups(void), clearIdentSlots(void), initPlayerGroupEventEntries(void);
    extern s32 fn_8026311C(void), startCredits(s32, s32, s32);
    extern s32 freeNewArrayBlock(s32), releaseFontBlock(s32);
    extern s32 lbl_803410D8, sVideoListCustomVTable;
    extern f32 lbl_80563734;
    Frame s;
    s32 *p;
    char * const base = sUIOptionsMessages;
    s32 * const g = sModuleStateBlock_8023B590_;
    s32 a, b, c, t, rv, r, flag;

    t = getDisplayType();
    p = g + 5;
    g[5] = t;
    p[1] = t;
    a = getLocalizedText(base + 0x134);
    b = getLocalizedText(base + 0x120);
    constructVideoListCustom((void *)s.buf0, (s32)p, b, a, 0);
    t = getSoundMode();
    p[2] = t;
    p[3] = t;
    {
        s32 d, e, f;
        d = getLocalizedText(base + 0x164);
        e = getLocalizedText(base + 0x154);
        f = getLocalizedText(base + 0x148);
        constructStringMultiCustomSequence((void *)s.sE0, (s32)(p + 2), f, e, d, 0);
    }
    t = getTrackMusicMode();
    p[6] = t;
    p[7] = t;
    {
        s32 d, e, f;
        d = getLocalizedText(base + 0x1B0);
        e = getLocalizedText(base + 0x198);
        f = getLocalizedText(base + 0x180);
        constructStringMultiCustom((void *)s.sC0, (s32)(p + 6), f, e, d, 0);
    }
    *(f32 *)(p + 4) = lbl_80563730;
    LoadFloatOption(4, base + 0x1C8, p + 4);
    *(f32 *)(p + 5) = lbl_80563730;
    LoadFloatOption(4, base + 0x1D8, p + 5);
    *(s32 *)((char *)s.desc2 + 0x14) = 0;
    *(s32 *)s.desc2 = (s32)lbl_80341038;
    *(s32 *)((char *)s.desc2 + 0x1c) = 0;
    *(u8 *)((char *)s.desc2 + 0x20) = 0;
    sEraseDataWidget = s.desc2;
    p[8] = 0;
    t = getCurrentIdentSlot();
    LoadIntOptionValue(t + 0xc, base + 0x1E8, p + 8);
    a = getLocalizedText(base + 0x204);
    b = getLocalizedText(base + 0x1F4);
    constructStringMultiCustomSequence((void *)s.sA0, (s32)(p + 8), b, a, 0);

    s.s98 = 0;
    s.s9C = 0;
    s.s7C = 0;
    s.s84 = (s32 *)&lbl_80340F78;
    s.sE0[7] = (s32)&lbl_80340E58;
    s.s80 = 0;
    s.s68 = (s32 *)&lbl_80340F18;
    s.s110 = 0;
    s.s118 = (s32 *)s.sC0;
    s.s11C = 1;
    s.s5C = 0;
    s.s60 = 0;
    s.s48 = (s32 *)&lbl_80340EB8;
    s.s64 = 0;
    s.sp40 = 0;
    s.s2C = (s32 *)&lbl_80340DF8;
    gOptionsMenuWidget = (s32)&s.s2C;
    rv = validatePlayerGroupSlot(1);
    *(f32 *)&s.s10 = lbl_80563730;
    *(f32 *)&s.s14 = lbl_80563734;
    *(f32 *)&s.sp8 = lbl_80563730;
    *(f32 *)&s.sC = lbl_80563734;
    s.sp44 = (u8)rv;
    s.s178 = (s32 *)&s.s2C;
    s.s174 = 5;
    s.s170 = 0;
    s.s17C = 0;
    s.s180 = 0;
    s.s188 = 5;
    s.s184 = (s32 *)&lbl_8055BB08;
    s.s18C = (s32 *)s.buf0;
    s.s190 = 0;
    s.s194 = 0;
    s.s19C = 9;
    s.s198 = (s32 *)(base + 0x1c8);
    s.s1A0 = p + 4;
    s.s1A4 = *(s32 *)&s.s14;
    s.s1A8 = *(s32 *)&s.s10;
    s.s1B0 = 5;
    s.s1AC = (s32 *)(base + 0x218);
    s.s1B4 = (s32 *)&s.s68;
    s.s1B8 = 0;
    s.s1BC = 0;
    s.s1C4 = 9;
    s.s1C0 = (s32 *)(base + 0x224);
    s.s1C8 = p + 5;
    s.s1CC = *(s32 *)&s.sC;
    s.s1D0 = *(s32 *)&s.sp8;
    s.s1D8 = 5;
    s.s1D4 = (s32 *)(base + 0x230);
    s.s1DC = (s32 *)&s.sE0[7];
    s.s1E0 = 0;
    s.s1E4 = 0;
    s.s1EC = 0x10;
    s.s1E8 = (s32 *)&lbl_8055BB10;
    s.s1F0 = 0;
    s.s1F4 = (s32 *)s.sC0;
    s.s1F8 = 0;
    s.s200 = 5;
    s.s1FC = (s32 *)(base + 0x23c);
    s.s204 = (s32 *)&s.sE0[7];
    s.s208 = 0;
    s.s20C = 0;
    s.s214 = 0x10;
    s.s210 = (s32 *)&lbl_8055BB18;
    s.s218 = 0;
    s.s21C = rv;
    s.s220 = 0;
    s.s228 = 5;
    s.s23C = 5;
    s.s238 = (s32 *)&lbl_8055BB20;
    s.s268 = (s32 *)confirmTrackMusicChange;
    s.s240 = (s32 *)s.desc2;
    s.s1C = (s32 *)*(s32 *)((char *)lbl_802FA054 + 4);
    s.s24C = (s32 *)&lbl_8055BB28;
    s.s26C = -1;
    s.s280 = 0x10;
    s.s258 = -2;
    s.s270 = (s32 *)0x1b;
    s.s284 = 0x121;
    s.s224 = (s32 *)(base + 0x248);
    s.s22C = (s32 *)&s.s48;
    s.s230 = 0;
    s.s234 = 0;
    s.s244 = 0;
    s.s248 = 0;
    s.s250 = 0;
    s.s254 = 0;
    s.s25C = 0;
    s.s264 = 6;
    s.s260 = (s32 *)&sEmptyItemLabel;
    s.s278 = 6;
    s.s274 = (s32 *)&sEmptyItemLabel;
    s.s27C = (s32 *)isOptionsMenuWidgetReady;
    s.s288 = g[0];
    s.s28C = g[1];
    s.s290 = g[2];
    s.s294 = g[3];
    s.s298 = g[4];
    s.sp18 = *(s32 *)lbl_802FA054;
    s.sp20 = *(s32 *)((char *)lbl_802FA054 + 8);
    s.s24 = *(s32 *)((char *)lbl_802FA054 + 0xc);
    s.s28 = *(s32 *)((char *)lbl_802FA054 + 0x10);
    s.s1C = (s32 *)&s.s170;
    g[14] = p[0];
    g[15] = p[1];
    g[16] = p[2];
    g[17] = p[3];
    *(f32 *)&g[18] = *(f32 *)(p + 4);
    *(f32 *)&g[19] = *(f32 *)(p + 5);
    g[20] = p[6];
    g[21] = p[7];
    g[22] = p[8];

    flag = 1;
    while (1) {
        r = runDescriptorUiFlow((void *)&s.sp18, -999, -999, 1);
        if (r + 2 > 0x12) continue;
        switch (r + 2) {
        case 0:
        case 1:
            setFloatOption(4, base + 0x1C8, *(f32 *)(p + 4));
            setFloatOption(4, base + 0x1D8, *(f32 *)(p + 5));
            t = getCurrentIdentSlot();
            setIntOption(t + 0xc, base + 0x1E8, p[8]);
            if (hasTrackMusicSongs() != 0) {
                trackMusicSetSlotStates(p[6]);
                if (nandDeviceIsPresent() != 0) writeMemCardSaveImage();
            }
            flag = 0;
            sEraseDataWidget = 0;
            continue;
        case 8:
            clearEventPathGroups();
            clearIdentSlots();
            initPlayerGroupEventEntries();
            flag = 0;
            continue;
        case 6:
            *(u8 *)((char *)s.buf0 + 0x28) = 1;
            {
                s32 *q = (s32 *)*(s32 *)((char *)s.buf0 + 0x20);
                *q = (*q + 1) % *(s32 *)((char *)s.buf0 + 0x1c);
            }
            continue;
        case 7:
            {
                s32 *q = (s32 *)*(s32 *)((char *)s.sE0 + 0x18);
                *q = (*q + 1) % *(s32 *)((char *)s.sE0 + 0x14);
            }
            continue;
        case 5:
            fn_8026311C();
            continue;
        case 18:
            startCredits(0, 1, 0);
            break;
        default:
            break;
        }
        break;
    }
    if (flag == 0 && &s.s2C != 0) {
        gOptionsMenuWidget = 0;
        s.sA0[3] = (s32)&lbl_803410D8;
        freeNewArrayBlock(s.sA0[4]);
        s.sC0[3] = (s32)&lbl_8034109C;
        freeNewArrayBlock(s.sC0[4]);
        s.sE0[3] = (s32)&lbl_803410D8;
        freeNewArrayBlock(s.sE0[4]);
        s.buf0[0] = (s32)&sVideoListCustomVTable;
        freeNewArrayBlock(s.buf0[6]);
        releaseFontBlock(s.buf0[9]);
        s.buf0[9] = 0;
    }
}
#pragma opt_propagation reset
extern s32 SetEffectsVolume(float);
extern s32 NullMixerSetSoundMode(s32);
extern s32 setMusicVolumeSetting(float);
extern s32 setDisplayMode(s32);
extern s32 sDisplayModeLogFormat;
extern void *sEraseDataWidget;
extern s32 fn_80128668();
extern s32 gOptionsMenuWidget;
s32 destroyOptionsMenuWidget(s32 widget, s32 deleteFlag) {
    /* Options-menu widget deleting destructor: unregister the widget from the
       current-widget global, and free it via operator delete when requested. */
    if (widget != 0) {
        gOptionsMenuWidget = 0;
        if (deleteFlag > 0) fn_80128668();
    }
    return widget;
}

/* Free object through the pool allocator when it is non-null and entryCount is positive; return object unchanged. */ s32 safeFreeObject(s32 object, s32 entryCount) {
    /* Free ptr via the mode-3 pool allocator when it is non-null and count is positive; return ptr unchanged. */
    if (object != 0 && entryCount > 0) {
        fn_80128668();
    }
    return object;
}

/* Free object through the pool allocator when it is non-null and entryCount is positive; return object unchanged. */ s32 releaseObjectIfFlagged(s32 object, s32 entryCount) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && entryCount > 0) {
        fn_80128668();
    }
    return object;
}

/* Deleting-destructor helper: free obj via the pool allocator when it is non-null and deleteIt is set, then return it. */ s32 safeDeleteObject(s32 obj, s32 deleteIt) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (obj != 0 && deleteIt > 0) fn_80128668();
    return obj;
}

/* CodeWarrior deleting-destructor helper: free the C++ object with MemFree when deleting, then return it. */ s32 deleteObjectAndReturnWhenDeleting(s32 object, s32 deleteFlag) {
    /* Deleting-destructor helper: free the C++ object when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        freeNewedObject();
    }
    return object;
}

/* Deleting-destructor helper: free obj via the pool allocator when it is non-null and deleteIt is set, then return it. */ s32 safeDeleteObject2(s32 obj, s32 deleteIt) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (obj != 0 && deleteIt > 0) {
        fn_80128668();
    }
    return obj;
}

/* Scalar-deleting-destructor helper: free the object through the pool allocator when it is non-null and deleteFlag is positive, then return it unchanged. */ s32 safeFreeObject2(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

extern s32 freeNewArrayBlock(s32);
__declspec(section ".data") extern s32 sVideoListCustomVTable;
extern s32 releaseFontBlock(s32);
#pragma small_data off
__declspec(section ".data") extern s32 lbl_8034109C;
void *__dt__Q28PSSystem7SeqHeapFv_8023A774(void *object, s32 shouldDelete) {
    /* Destroy a SeqHeap object: reset vtable, release owned heap storage, then optionally delete the object. */
    if (object != 0) {
        *(s32 **)((char *)object + 0xC) = &lbl_8034109C;
        freeNewArrayBlock(*(s32 *)((char *)object + 0x10));
        if (shouldDelete > 0) {
            fn_80128668(object);
        }
    }
    return object;
}

__declspec(section ".data") extern s32 lbl_803410D8;
/* PSSystem::SeqHeap scalar-deleting destructor variant: install this variant's vtable, free the owned heap buffer, then delete the object when requested. */
void *__dt__Q28PSSystem7SeqHeapFv_8023A7D8(void *this_, s32 shouldDelete) {
    if (this_ != 0) {
        *(s32 **)((char *)this_ + 0xC) = &lbl_803410D8;
        freeNewArrayBlock(*(s32 *)((char *)this_ + 0x10));
        if (shouldDelete > 0) {
            fn_80128668(this_);
        }
    }
    return this_;
}

#pragma push
#pragma small_data off
/* Destructor-like cleanup: installs vtable, releases owned resources, optionally deletes the object. */
/* Destructor-like cleanup: reinstall vtable, free owned array and font blocks, optionally delete the object. */ void *destroyVideoListCustomObject(void *obj, s32 deleteFlag) {
    if (obj != 0) {
        *(s32 **)obj = &sVideoListCustomVTable;
        freeNewArrayBlock(*(s32 *)((char *)obj + 0x18));
        releaseFontBlock(*(s32 *)((char *)obj + 0x24));
        *(s32 *)((char *)obj + 0x24) = 0;
        if (deleteFlag > 0) fn_80128668(obj);
    }
    return obj;
}
#pragma pop
/* True while the options-menu widget is the current widget (gOptionsMenuWidget) and its +0x18 validity flag — the all-player-group-entries-valid snapshot taken at menu build — is set. */ s32 isOptionsMenuWidgetReady(void) {
    /* PSSystem state query: true while the global system object exists and its
       active/ready flag (byte +0x18) is set. Cleared when the system is torn down. */
    register s32 *widget = (s32 *)gOptionsMenuWidget;
    if (widget != 0 && *((unsigned char *)widget + 0x18) != 0) return 1;
    return 0;
}

__declspec(section ".data") extern s32 gStringMultiCustomName;
extern void *operatorNewArray(s32,s32 *);
#pragma push
#pragma small_data off
#pragma push
#pragma small_data off
#pragma scheduling invalid_target
/* Construct an in-place StringMultiCustom option object: install the vtable, allocate and fill an s32 array from the 0-terminated variadic list of option values, and record the option slot and value count. */ void *constructStringMultiCustom(register void *obj, register s32 optionSlot, register s32 firstValue, ...) {
    va_list ap;
    s32 offset;

    /* Initialize an object with a vtable and a variadic 0-terminated list of s32 items. */
    *(unsigned char *)obj = 0;
    *(s32 *)((char *)obj + 4) = -1;
    *(unsigned char *)((char *)obj + 8) = 0;
    *(s32 **)((char *)obj + 0xC) = &lbl_8034109C;
    va_start(ap, firstValue);
    *(s32 *)((char *)obj + 0x14) = 0;
    do {
        (*(s32 *)((char *)obj + 0x14))++;
    } while (va_arg(ap, s32) != 0);
    va_end(ap);
    *(s32 **)((char *)obj + 0x10) = operatorNewArray(*(s32 *)((char *)obj + 0x14) * 4, &gStringMultiCustomName);
    va_start(ap, firstValue);
    offset = 0;
    do {
        *(s32 *)((char *)*(s32 **)((char *)obj + 0x10) + offset) = firstValue;
        offset += 4;
        firstValue = va_arg(ap, s32);
    } while (firstValue != 0);
    va_end(ap);
    *(s32 *)((char *)obj + 0x1C) = optionSlot;
    *(s32 *)((char *)obj + 0x18) = *(s32 *)((char *)obj + 0x14);
    return obj;
}
#pragma pop

__declspec(section ".data") extern s32 lbl_803410D8;
__declspec(section ".data") extern s32 sStringMultiCustomAllocTag;
extern void *operatorNewArray(s32, s32 *);
#pragma small_data off
#pragma push
#pragma scheduling invalid_target
/* Constructs a StringMultiCustom option sequence: installs the SeqHeap-variant vtable lbl_803410D8, counts and copies the 0-terminated variadic entry ids into a tagged allocation, and stores the cursor-variable pointer at +0x18. */ void *constructStringMultiCustomSequence(register void *sequence, register s32 cursorVar, register s32 firstItem, ...) {
  va_list ap;
  s32 byteOffset;
  /* Initialize a variadic item-list object: set vtable, count items until 0 sentinel, allocate and copy them, and store value. */
  *(unsigned char *)sequence = 0;
  *(s32 *)((char *)sequence + 4) = -1;
  *(unsigned char *)((char *)sequence + 8) = 0;
  *(s32 **)((char *)sequence + 0xC) = &lbl_803410D8;
  va_start(ap, firstItem);
  *(s32 *)((char *)sequence + 0x14) = 0;
  do {
    (*(s32 *)((char *)sequence + 0x14))++;
  } while (va_arg(ap, s32) != 0);
  va_end(ap);
  *(s32 **)((char *)sequence + 0x10) = operatorNewArray(*(s32 *)((char *)sequence + 0x14) * 4, &sStringMultiCustomAllocTag);
  va_start(ap, firstItem);
  byteOffset = 0;
  do {
    *(s32 *)((char *)*(s32 **)((char *)sequence + 0x10) + byteOffset) = firstItem;
    byteOffset += 4;
    firstItem = va_arg(ap, s32);
  } while (firstItem != 0);
  va_end(ap);
  *(s32 *)((char *)sequence + 0x18) = cursorVar;
  return sequence;
}
#pragma pop
__declspec(section ".data") extern s32 sVideoListCustomAllocTag;
__declspec(section ".data") extern s32 sUiFontTextureName;
extern s32 loadFontTexture(s32 *);
#pragma push
#pragma small_data off
extern s32 sVideoListCustomAllocTag;
extern s32 sUiFontTextureName;
#pragma push
#pragma small_data off
#pragma scheduling invalid_target
/* Construct a VideoListCustom widget: set its vtable, load the uifnt_o.gtx font texture, and copy the 0-terminated variadic list of s32 values into a freshly allocated array. */ void *constructVideoListCustom(register void *widget, register s32 arg1, register s32 firstValue, ...) {
    /* Variadic constructor: initializes fields/vtable, counts and copies trailing s32 args until 0 into an allocated array, then stores arg1 and returns arg0. */
    va_list ap;
    s32 offset;
    *(s32 *)((char *)widget + 0x14) = 0;
    *(s32 **)widget = &sVideoListCustomVTable;
    *(s32 *)((char *)widget + 0x24) = loadFontTexture(&sUiFontTextureName);
    *(unsigned char *)((char *)widget + 0x28) = 0;
    va_start(ap, firstValue);
    *(s32 *)((char *)widget + 0x1C) = 0;
    do {
        (*(s32 *)((char *)widget + 0x1C))++;
    } while (va_arg(ap, s32) != 0);
    va_end(ap);
    *(s32 **)((char *)widget + 0x18) = operatorNewArray(*(s32 *)((char *)widget + 0x1C) * 4, &sVideoListCustomAllocTag);
    va_start(ap, firstValue);
    offset = 0;
    do {
        *(s32 *)((char *)*(s32 **)((char *)widget + 0x18) + offset) = firstValue;
        offset += 4;
        firstValue = va_arg(ap, s32);
    } while (firstValue != 0);
    va_end(ap);
    *(s32 *)((char *)widget + 0x20) = arg1;
    return widget;
}
#pragma pop

#pragma small_data on
/* A UI selector widget driven by the callbacks below: the cursor index lives in
   the caller's variable pointed to at +0x20, and +0x28 flags a pending redraw. */
typedef struct UiSelector {
    unsigned char pad00[0x1C];
    s32 count;              /* 0x1C: number of selectable entries */
    s32 *index;             /* 0x20: pointer to the caller's active index */
    s32 pad24;              /* 0x24 */
    unsigned char changed;  /* 0x28: set when the selection moved */
} UiSelector;

/* sVideoListCustomVTable slot +0x28: no behaviour in this build (bare return). */ void videoListCustomSlot28Stub(void) {
    /* Intentionally empty callback in the UI selector code: does no work. */
}

/* Step the selector's current index back by one with wraparound and flag it changed. */
void stepSelectorBackward(UiSelector *selector) {
    /* Step the selector's active index back one entry, wrapping to the last, and flag it changed. */
    s32 count = selector->count;
    s32 *index = selector->index;
    selector->changed = 1;
    *index = (count + *index - 1) % count;
}

/* Advance the selector's current index by one with wraparound and flag it changed. */
void stepSelectorForward(UiSelector *selector) {
    s32 *index = selector->index;
    selector->changed = 1;
    *index = (*index + 1) % selector->count;
}

/* Return 1 when the selector's active index (+0x20) is above zero, so a backward step can move. */
s32 canStepSelectorBackward(UiSelector *selector) {
    return *selector->index > 0;
}

/* Return 1 when the selector's active index is below count - 1, so a forward step can advance. */
s32 canStepSelectorForward(UiSelector *selector) {
    return *selector->index < selector->count - 1;
}

/* Return the value in the selector's +0x18 table at its current +0x20 index. */
/* Return the entry at the selector's current index (+0x20) from its table (+0x18). */ s32 getCurrentSelectorEntry(void *selector) {
    return ((s32 *)*(char **)((char *)selector + 0x18))[*(s32 *)*(s32 **)((char *)selector + 0x20)];
}

/* Step the selector's +0x18 cyclic index one place backward, wrapping around. */
/* Step the selector's +0x18 cyclic index one place backward, wrapping around (no changed flag). */ void stepSelectorIndexBackward(void *selector) {
    s32 count = *(s32 *)((char *)selector + 0x14);
    s32 *index = *(s32 **)((char *)selector + 0x18);
    *index = (count + *index - 1) % count;
}

/* Step the selector's +0x18 cyclic index one place forward, wrapping around. */
/* Step the selector's +0x18 cyclic index one place forward, wrapping around. */ void stepSelectorIndexForward(void *selector) {
    s32 *index = *(s32 **)((char *)selector + 0x18);
    s32 count = *(s32 *)((char *)selector + 0x14);
    *index = (*index + 1) % count;
}

/* Return 1 when the selector's +0x18 index is above zero (it can step back). */
/* Return 1 when the sequence's cursor (+0x18 target) is above zero, so a backward step can move. */ s32 canStepSequenceBackward(void *sequence) {
    return *(s32 *)*(s32 **)((char *)sequence + 0x18) > 0;
}

/* Return 1 when the selector's +0x18 index can advance (is below count - 1). */
/* Return 1 when the sequence's cursor (the +0x18 pointer target) is below count - 1, so a forward step can advance. */ s32 canStepSequenceForward(void *sequence) {
    return *(s32 *)*(s32 **)((char *)sequence + 0x18) < (*(s32 *)((char *)sequence + 0x14) - 1);
}

/* Return the value in the selector's +0x10 table at its current +0x18 index. */
/* Returns the entry in the sequence's table (+0x10) at its cursor index (+0x18). */ s32 getCurrentSequenceEntry(void *sequence) {
    return ((s32 *)*(char **)((char *)sequence + 0x10))[*(s32 *)(*(char **)((char *)sequence + 0x18))];
}

/* Step the selector's +0x1C index back by one, wrapping to count-1 when it reaches zero. */
/* Step the selector's alternate +0x1C index back by one, wrapping to count-1 (+0x14) when it reaches zero. */ void stepSelectorAltIndexBackward(void *selector) {
    s32 count = *(s32 *)((char *)selector + 0x14);
    s32 *index = *(s32 **)((char *)selector + 0x1C);
    *index = (count + *index - 1) % count;
}

/* Step the selector's alternate +0x1C index one place forward, wrapping to 0 at count (+0x14). */ void stepSelectorAltIndexForward(void *selector) {
    /* Advance the selector's +0x1C index by one, wrapping back to 0 when it reaches count (+0x14). */
    s32 *index = *(s32 **)((char *)selector + 0x1C);
    s32 count = *(s32 *)((char *)selector + 0x14);
    *index = (*index + 1) % count;
}

/* Return 1 when the selector's +0x1C index is above zero (it can step back). */
/* Return 1 when the selector's alternate index (+0x1C) is above zero, so a backward step is possible. */ s32 canStepSelectorAltBackward(void *selector) {
    return *(s32 *)*(s32 **)((char *)selector + 0x1C) > 0;
}

/* Return whether the selector's current index (offset 0x1C) can be advanced: it is below count (offset 0x14) minus one. */
/* Return 1 when the selector's +0x1C index can advance (is below count at +0x14 minus one). */ s32 canAdvanceSelectorIndex(void *selector) {
    return *(s32 *)*(s32 **)((char *)selector + 0x1C) < (*(s32 *)((char *)selector + 0x14) - 1);
}

/* Return the entry in the selector's +0x10 table at the alternate index its +0x1C pointer targets. */
s32 getSelectorAltIndexEntry(void *selector) {
    return ((s32 *)*(char **)((char *)selector + 0x10))[*(s32 *)(*(char **)((char *)selector + 0x1C))];
}

/* Set the selector's item count (offset 0x14). */
/* Sets the UI selector's item count field (+0x14). */ void setSelectorItemCount(void *selector, s32 count) {
    (*(s32 *)((char *)selector + 0x14)) = count;
}

/* Set the selector's current index -- the s32 its +0x1C pointer targets -- to index. */
void setSelectorIndex(void *selector, s32 index) {
    *(s32 *)(*(char **)((char *)selector + 0x1C)) = index;
}

/* Return the selector's current index (held through its +0x1C pointer). */
/* Current index of a menu selector, read through its +0x1C pointer. */ s32 getSelectorIndex(void *selector) {
    return *(s32 *)(*(char **)((char *)selector + 0x1C));
}

/* Mark the selector as having no selection: write the invalid -1 sentinel into its
 * +0x18 selection field. */
void clearSelectorSelection(void *selector) {
    *(s32 *)((char *)selector + 0x18) = -1;
}

s32 updateUiAnimationClock(s32);
/* Show page 1 of the erase-data options row while that row is the selected menu
 * entry (menu index 4) and page 0 otherwise; restart the UI animation clock and
 * remember the state in +0x20 so this only runs when the state changes. */
void updateEraseDataPageFromMenu(void *row) {
    unsigned int selected;

    selected = getActiveWindowMenuIndex() == 4;
    if (*((unsigned char *)row + 0x20) != selected) {
        updateUiAnimationClock(0);
        if (selected != 0) {
            *(s32 *)((char *)row + 0x1C) = 1;
        } else {
            *(s32 *)((char *)row + 0x1C) = 0;
        }
        *((unsigned char *)row + 0x20) = selected;
    }
}

/* Menu command 0xD: if the erase-data context flag (offset 0x20) is set and confirmEraseData(0) returns yes, start a fade (6) and return 1; otherwise return 0. */ s32 handleEraseDataCommand(void *menuContext, s32 commandId) {
    /* Handles command 0xD by triggering an event action when context flag at
       offset 0x20 is set and confirmEraseData(0) allows it; returns 1 if handled. */
    switch (commandId) {
    case 0xD:
        if (*(unsigned char *)((char *)menuContext + 0x20) == 0)
            goto zero_a;
        if (confirmEraseData(0) == 0)
            goto zero_a;
        requestFade(6);
        goto success;
    default:
        goto zero_b;
    }
zero_a:
    return 0;
zero_b:
    return 0;
success:
    return 1;
}

#pragma push
#pragma scheduling invalid_target
/* Draws this options-menu row's erase-data caption: looks up the localized
 * string "UIOptions:ERASEDATA" by name and draws it with the text renderer
 * (style 0xCB) at the row's rectangle, with page index +0x1C. */
/* Draw the row's localized "UIOptions:ERASEDATA" caption with the styled-text renderer. */ void drawEraseDataCaption(void *widget) {
    s32 param5;
    s32 height;
    s32 y;
    s32 x;
    s32 labelText;
    void *row = widget;

    param5 = *(s32 *)((char *)row + 0x10);
    height = *(s32 *)((char *)row + 0xC);
    y = *(s32 *)((char *)row + 8);
    x = *(s32 *)((char *)row + 4);
    labelText = getLocalizedText(&lbl_8034127C[0]);
    drawTextIntArgs(0xCB, x, y, 0, height, param5, labelText, *(s32 *)((char *)row + 0x1C), 0, 1.0f);
}
#pragma pop

/* Empty no-op handler in the options-menu UI code; intentionally does nothing. */
/* sVideoListCustomVTable slot +0x28: no behaviour in this build (bare return). */ void emptyOptionsNoOpHandler(void) {}

/* No-op handler slot in the options-menu UI code; returns without touching any register. */ void noopOptionsHandler(void) {
    /* No-op hook slot: returns immediately without touching any register. */
}

#pragma push
#pragma cplusplus on
extern "C" s32 getActiveWindowMenuIndex(void);
/* Updates this object's mode flag from the current device state unless the global handler reports busy. */
/* Set this option row's selection flag from menu state 1, unless the erase-data widget is active. */ extern "C" void UIOptions_SetEnabledForMenuState1(void *widget) {
    struct Dummy {
        virtual s32 f0();
        virtual s32 f1();
        virtual s32 f2();
        virtual s32 f3();
        virtual s32 f4();
        virtual s32 f5();
        virtual s32 f6();
        virtual s32 f7();
        virtual s32 f8();
        virtual s32 f9();
        virtual s32 f10();
        virtual s32 f11();
        virtual s32 f12();
        virtual s32 f13();
        virtual s32 f14();
        virtual s32 f15();
        virtual s32 f16();
        virtual s32 f17();
        virtual s32 f18();
        virtual s32 f19();
        virtual s32 f20();
        virtual s32 f21();
        virtual s32 f22();
    };
    if (((Dummy *)sEraseDataWidget)->f22() == 0) {
        switch (getActiveWindowMenuIndex()) {
        case 1:
            *(s32 *)((char *)widget + 0x18) = 1;
            break;
        default:
            *(s32 *)((char *)widget + 0x18) = 0;
            break;
        }
    }
}
#pragma cplusplus reset
#pragma pop
extern s32 sSfxVolumeCaptionKey[];
#pragma pop
extern float lbl_80563730;
extern s32 drawTextIntArgs(s32, s32, s32, s32, s32, s32, s32, s32, s32, float);
#pragma push
#pragma scheduling invalid_target
/* Draws the localized "UIOptions:SFXVOLUME" option label using the widget's layout fields (+0x04..+0x10) and selection state (+0x18). */
/* Draws the localized UIOptions:SFXVOLUME caption from the widget's layout fields and selection state. */ void drawSfxVolumeCaption(void *widget) {
    s32 textColor;
    s32 height;
    s32 y;
    s32 x;
    s32 labelText;
    void *p = widget;

    textColor = *(s32 *)((char *)p + 0x10);
    height = *(s32 *)((char *)p + 0xC);
    y = *(s32 *)((char *)p + 8);
    x = *(s32 *)((char *)p + 4);
    labelText = getLocalizedText(&sSfxVolumeCaptionKey[0]);
    drawTextIntArgs(0xC9, x, y, 0, height, textColor, labelText, *(s32 *)((char *)p + 0x18), 0, 1.0f);
}
#pragma pop

#pragma push
#pragma cplusplus on
extern "C" s32 getActiveWindowMenuIndex(void);
extern "C" void UIOptions_SetEnabledForMenuState0(void *widget) {
    /* Set this option row's enabled flag from menu state 0, unless the erase-data widget is active. */
    struct EraseDataWidget {
        virtual s32 f0();
        virtual s32 f1();
        virtual s32 f2();
        virtual s32 f3();
        virtual s32 f4();
        virtual s32 f5();
        virtual s32 f6();
        virtual s32 f7();
        virtual s32 f8();
        virtual s32 f9();
        virtual s32 f10();
        virtual s32 f11();
        virtual s32 f12();
        virtual s32 f13();
        virtual s32 f14();
        virtual s32 f15();
        virtual s32 f16();
        virtual s32 f17();
        virtual s32 f18();
        virtual s32 f19();
        virtual s32 f20();
        virtual s32 f21();
        virtual s32 isActive();
    };
    if (((EraseDataWidget *)sEraseDataWidget)->isActive() == 0) {
        switch (getActiveWindowMenuIndex()) {
        case 0:
            *(s32 *)((char *)widget + 0x18) = 1;
            break;
        default:
            *(s32 *)((char *)widget + 0x18) = 0;
            break;
        }
    }
}
#pragma cplusplus reset
#pragma pop

#pragma push
#pragma small_data off
extern s32 keyMusicVolume[];
#pragma push
#pragma scheduling invalid_target
/* Draws the localized "UIOptions:MUSICVOLUME" option label using the widget's layout fields (+0x04..+0x10) and selection state (+0x18). */
/* Draw the widget row's localized "UIOptions:MUSICVOLUME" label with the styled-text renderer. */ void drawMusicVolumeCaption(void *widget) {
    s32 param5;
    s32 height;
    s32 y;
    s32 x;
    s32 labelText;
    void *p = widget;

    param5 = *(s32 *)((char *)p + 0x10);
    height = *(s32 *)((char *)p + 0xC);
    y = *(s32 *)((char *)p + 8);
    x = *(s32 *)((char *)p + 4);
    labelText = getLocalizedText(&keyMusicVolume[0]);
    drawTextIntArgs(0xC9, x, y, 0, height, param5, labelText, *(s32 *)((char *)p + 0x18), 0, 1.0f);
}
#pragma pop

/* Empty no-op callback in the UI options code; performs no action when invoked. */
/* Intentionally empty options-menu callback slot (bare return); does nothing when invoked. */ void emptyOptionsMenuCallback(void) {
}

#pragma scheduling invalid_target
#pragma dont_inline on
/* If isSecondaryEventListValid() is nonzero or this object's flag at +0x1C is set, disable UI slot 6; otherwise enable it. */
/* Show and enable window group 6 when the current player's secondary event list is valid or the widget's +0x1C flag is set; otherwise hide and disable it. */ void updateEventListWindowGroup(void *widget) {
    if ((isSecondaryEventListValid() != 0) || (*(unsigned char *)((char *)widget + 0x1C) != 0)) {
        enableActiveWindowGroup(6);
        showActiveWindowGroup(6);
        return;
    }
    disableActiveWindowGroup(6);
    hideActiveWindowGroup(6);
}
#pragma scheduling on
#pragma push
#pragma cplusplus on
/* If the global UI/controller object reports mode 22 inactive, set this widget's
   enabled flag from the current menu state (active only in state 3). */
/* When the erase-data widget's slot-22 query reports inactive, enable the widget only while the window menu index is 3; otherwise disable it. */ extern "C" void refreshEraseDataWidgetEnabled(void *widget) {
    struct Dummy {
        virtual s32 f0();
        virtual s32 f1();
        virtual s32 f2();
        virtual s32 f3();
        virtual s32 f4();
        virtual s32 f5();
        virtual s32 f6();
        virtual s32 f7();
        virtual s32 f8();
        virtual s32 f9();
        virtual s32 f10();
        virtual s32 f11();
        virtual s32 f12();
        virtual s32 f13();
        virtual s32 f14();
        virtual s32 f15();
        virtual s32 f16();
        virtual s32 f17();
        virtual s32 f18();
        virtual s32 f19();
        virtual s32 f20();
        virtual s32 f21();
        virtual s32 f22();
    };
    if (((Dummy *)sEraseDataWidget)->f22() == 0) {
        switch (getActiveWindowMenuIndex()) {
        case 3:
            *(s32 *)((char *)widget + 0x18) = 1;
            break;
        default:
            *(s32 *)((char *)widget + 0x18) = 0;
            break;
        }
    }
}
#pragma cplusplus reset
#pragma pop

#pragma push
#pragma small_data off
extern s32 keyOptionIcons[];
#pragma push
#pragma scheduling invalid_target
/* Draws the localized "UIOptions:ICONS" option label using the widget's layout fields (+0x04..+0x10) and selection state (+0x18). */
/* Draws the localized "UIOptions:ICONS" caption at the widget's layout position (+0x04..+0x10) with its selection state (+0x18). */ void drawOptionIconsCaption(void *widget) {
    s32 width;
    s32 height;
    s32 y;
    s32 x;
    s32 labelText;
    void *p = widget;

    width = *(s32 *)((char *)p + 0x10);
    height = *(s32 *)((char *)p + 0xC);
    y = *(s32 *)((char *)p + 8);
    x = *(s32 *)((char *)p + 4);
    labelText = getLocalizedText(&keyOptionIcons[0]);
    drawTextIntArgs(0xC9, x, y, 0, height, width, labelText, *(s32 *)((char *)p + 0x18), 0, 1.0f);
}
#pragma pop

/* No-op virtual method: an empty slot in the UI option widget's dispatch table. */
/* Empty slot in the UI options widget's dispatch table; no behaviour in this build. */ void emptyOptionsWidgetStub(void) {}

/* Constant predicate (returns 0 / false); likely a virtual getter reached through a dispatch table. */
/* Constant false (0) stub in a UI option widget's dispatch table, next to the empty stub emptyOptionsWidgetStub. */ s32 widgetStubReturnFalse(void) { return 0; }

#pragma push
#pragma cplusplus on
/* Reads the current track-music mode and syncs the race-music option child widget (field 7, +0x1C): its selection state becomes 3 for custom-track mode (2) and 2 otherwise, then the mode itself is stored. */ extern "C" void syncRaceMusicOptionChild(void *widget) {
    class Base { public: char pad[0xC]; };
    class Obj : public Base {
    public:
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
        virtual void setA(s32);
        virtual void setB(s32);
    };
    void **fields = (void **)widget;
    s32 musicMode = getTrackMusicMode();

    /* Sync the race-music option child (+0x1C) with the current track-music mode:
       select state 3 for custom track mode (2), otherwise 2, and store the mode. */
    if (musicMode == 2) {
        ((Obj *)fields[7])->setA(3);
    } else {
        ((Obj *)fields[7])->setA(2);
    }
    ((Obj *)fields[7])->setB(musicMode);
}
#pragma cplusplus reset
#pragma pop

/* No-op default virtual method (compiles to a bare return), paired with the
   constant-false getter defaultVirtualGetterReturnsFalse in the same dispatch table. */
/* No-op default virtual method (bare return) in the options dispatch table. */ void noOpDefaultVirtualMethod(void) {}

/* Constant predicate (returns 0 / false); a default virtual getter reached
 * through a dispatch table. */
/* Default no-op virtual getter that always returns 0 (false). */ s32 defaultVirtualGetterReturnsFalse(void) { return 0; }

#pragma cplusplus on
/* Update the race-music option state, toggling the related UI control and syncing the selected track when availability changes. */
extern "C" void updateRaceMusicOption(void *widget) {
    class Base { public: char pad[0xC]; };
    class Obj : public Base {
    public:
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
        virtual void setA(s32);
        virtual void setB(s32);
    };
    s32 hasSongs;
    void *optionControl;
    s32 currentTrack;
    hasSongs = hasTrackMusicSongs();
    if ((unsigned int)hasSongs == 1) {
        enableActiveWindowGroup(3);
    } else {
        optionControl = *(void **)((char *)widget + 0x1C);
        ((Obj *)optionControl)->setB(0);
        if (getActiveWindowMenuIndex() == 2) setActiveWindowMenuIndex((void *)1);
        disableActiveWindowGroup(3);
    }
    if (hasSongs == 0) {
        *(s32 *)((char *)widget + 0x18) = 4;
    } else {
        switch (getActiveWindowMenuIndex()) {
        case 2:
            *(s32 *)((char *)widget + 0x18) = 1;
            break;
        default:
            *(s32 *)((char *)widget + 0x18) = 0;
            break;
        }
    }
    if (*(unsigned char *)((char *)widget + 0x20) != (unsigned int)hasSongs && hasSongs != 0) {
        currentTrack = getTrackMusicMode();
        optionControl = *(void **)((char *)widget + 0x1C);
        ((Obj *)optionControl)->setB(currentTrack);
    }
    *(unsigned char *)((char *)widget + 0x20) = hasSongs;
}
#pragma cplusplus reset
extern s32 keyRaceMusic[];
#pragma pop
#pragma push
#pragma scheduling invalid_target
/* Draws the localized "UIOptions:RACE_MUSIC" option label using the widget's layout fields (+0x04..+0x10) and selection state (+0x18). */
/* Draws the localized "UIOptions:RACE_MUSIC" caption at the widget's layout position (+0x04..+0x10) with its selection state (+0x18). */ void drawRaceMusicOptionCaption(void *widget) {
    s32 width;
    s32 height;
    s32 y;
    s32 x;
    s32 labelText;
    void *p = widget;

    width = *(s32 *)((char *)p + 0x10);
    height = *(s32 *)((char *)p + 0xC);
    y = *(s32 *)((char *)p + 8);
    x = *(s32 *)((char *)p + 4);
    labelText = getLocalizedText(&keyRaceMusic[0]);
    drawTextIntArgs(0xC9, x, y, 0, height, width, labelText, *(s32 *)((char *)p + 0x18), 0, 1.0f);
}
#pragma pop

/* Show or hide the secondary erase-data widget group (0x1D) according to this option row's selection byte at +0x18. */ void updateSecondaryEraseGroupVisibility(void *optionRow) {
    /* Show or hide UI group 29 depending on this option's status byte at +0x18. */
    if (*(unsigned char *)((char *)optionRow + 0x18) != 0) {
        showActiveWindowGroup(0x1D);
    } else {
        hideActiveWindowGroup(0x1D);
    }
}
#pragma dont_inline on
/* Erase-data confirm action: hide the primary (0x1e) and secondary (0x1d)
 * erase-list widget groups while they are showing, pop up the "confirm erase"
 * message box naming the current ident slot, then re-show the groups that were
 * hidden. Returns the confirm dialog handle. */
s32 confirmEraseData(s32 unused) {
    s32 primaryVisible;
    s32 secondaryVisible;
    s32 dialog;

    primaryVisible = UIIsGroupVisible(0x1e);
    secondaryVisible = UIIsGroupVisible(0x1d);
    if (primaryVisible) {
        hideActiveWindowGroup(0x1e);
    }
    if (secondaryVisible) {
        hideActiveWindowGroup(0x1d);
    }
    dialog = showConfirmDialog((s32)getIdentSlotName(getCurrentIdentSlot()),
                               getLocalizedText(sUIOptionsMessages), 0);
    if (secondaryVisible) {
        showActiveWindowGroup(0x1d);
    }
    if (primaryVisible) {
        showActiveWindowGroup(0x1e);
    }
    return dialog;
}
#pragma dont_inline reset
