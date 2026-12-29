#include "revolution/BTE/stack/include/btm_api.h"
#include "revolution/BTE/stack/btm/btm_int.h"
extern char lbl_803415CC[0xC0];
extern s32 sSoundMenuState;
extern char gSoundOptionsVTable[];
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Sound-menu callback: while the menu state is 0 (loading), hide UI group 0x1F; then always hide UI group 1 (the main sound-menu group). */ void soundMenuHidePanelsCallback(void) {
#define SOUND_MENU_STATE sSoundMenuState  /* s32 menu state: 0 = loading, 2 = ready */
#define UIHideGroup hideActiveWindowGroup
    /* Sound-menu callback: while the menu state is 0 (loading), hide UI group
     * 0x1F; then always hide UI group 1 (the main sound-menu group). */
    if (SOUND_MENU_STATE == 0) {
        UIHideGroup(0x1F);
    }
    UIHideGroup(1);
#undef UIHideGroup
#undef SOUND_MENU_STATE
}

/* No-op UI callback: installed as the handler of a no-op element (empty label,
   param 1) in the sound-options frame built by fn_8023CC84; does nothing. */
void soundMenuNoopCallback(void) {}

extern char lbl_803414D0[];
extern u8 optMusicEnabled;
extern f32 optMusicVolume;
extern f32 gSpotterVolume;
extern f32 optEffectsVolume;
extern f32 gTireVolume;
extern f32 gVideoVolume;
extern s32 gRaceMusicEnabled;
extern s32 optSoundQuality;
extern s32 lbl_8055BB70;
extern f32 sDefaultVolume;
extern void LoadBoolOptionValue(s32, s32 *, u8 *);
extern void LoadFloatOption(s32, void *, f32 *);
extern void LoadIntOptionValue(s32, void *, s32 *);
extern void SetEffectsVolume(f32);
extern void SetSoundQuality(s32);
#pragma push
#pragma scheduling 603
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
/* Loads every [SOUND] (section 4) option with its default — volumes default to
 * 1.0f, music flags to 0 (race music to 1) — then applies the effects volume
 * and sound quality; the race-music flag is only read here. */
void initSoundOptions(void) {
#define OPTIONS_SECTION_SOUND 4
    s32 zero = 0;
    optMusicEnabled = zero;
    LoadBoolOptionValue(OPTIONS_SECTION_SOUND, (s32 *)"music_enabled", &optMusicEnabled);
    optMusicVolume = sDefaultVolume;
    LoadFloatOption(OPTIONS_SECTION_SOUND, "music_volume", &optMusicVolume);
    gSpotterVolume = sDefaultVolume;
    LoadFloatOption(OPTIONS_SECTION_SOUND, "spotter_volume", &gSpotterVolume);
    optEffectsVolume = sDefaultVolume;
    LoadFloatOption(OPTIONS_SECTION_SOUND, "effects_volume", &optEffectsVolume);
    SetEffectsVolume(optEffectsVolume);
    optSoundQuality = zero;
    LoadIntOptionValue(OPTIONS_SECTION_SOUND, "quality", &optSoundQuality);
    SetSoundQuality(optSoundQuality);
    gTireVolume = sDefaultVolume;
    LoadFloatOption(OPTIONS_SECTION_SOUND, "tire_volume", &gTireVolume);
    gVideoVolume = sDefaultVolume;
    LoadFloatOption(OPTIONS_SECTION_SOUND, "video_volume", &gVideoVolume);
    gRaceMusicEnabled = 1;
    LoadIntOptionValue(OPTIONS_SECTION_SOUND, "race_music_enabled", &gRaceMusicEnabled);
#undef OPTIONS_SECTION_SOUND
}
#pragma pop
/* Sound-options init handler: fills the defaults of the [SOUND] (section 4) options block, then loads every sound option into its global. */ s32 loadSoundOptions(void) {
    // Initializes sound options: parses the [SOUND] (section 4) block of the BOPT options file
    // (warning if it fails), then registers the sound debug variables.
#define OPTIONS_SECTION_SOUND 4
    loadDefaultOptionsForSection(OPTIONS_SECTION_SOUND);
#undef OPTIONS_SECTION_SOUND
    initSoundOptions();
    return 0;
}

/* UI descriptor callback: clear the uiAnime tail direction flag (clearUiAnimeDirectionFlag) and report success. */ s32 clearUiAnimFlagCallback(void *menu) {
    /* Debug-option callback: reset the UI-animation state flag (clearUiAnimeDirectionFlag) and report success. */
    clearUiAnimeDirectionFlag(menu);
    return 1;
}

extern s32 sModuleState3[5];
extern s32 lbl_802FA090[5];
extern f32 lbl_8056373C;
extern f32 lbl_80563740;
extern s32 lbl_8055BB78;
extern s32 lbl_8055BB80;
extern s32 lbl_8055BB88;
extern s32 lbl_8055BB90;
extern s32 dbgEmptyLabel;
extern s32 lbl_8055BABC;
extern s32 sEmptyLabel;
extern s32 GetSelectedMixerDevice(void);
extern void stringListInit(void *, s32, s32);
extern void stringListAppend(void *, void *, s32);
extern void stringListDestroy(void *, s32);
extern void setFloatOption(s32, void *, f32);
extern void setBoolOption(s32, void *, u8);
extern void setIntOption(s32, void *, s32);
extern void uiAnimeScriptGetSetValue(void);
extern void initSoundOptions(void);
extern void fn_8023CBA4(void);
struct A48Obj { s32 a48[5]; s32 a5c; s32 pad[4]; s32 a70[10]; s32 a98[64]; };
struct Frame8023 { f32 fl[10]; s32 result; s32 argStruct[5]; struct A48Obj obj; s32 big[90]; };
extern s32 sEmptyItemLabel;
extern char lbl_80341540[];
extern s32 runDescriptorUiFlow();
#pragma push
#pragma use_lmw_stmw off
void fn_8023CBA4(void)
{
  s32 data[20];
  s32 c6 = 6;
  s32 csda = (s32) (&sEmptyItemLabel);
  s32 c0 = 0;
  s32 cm1 = -1;
  s32 c1b = 0x1B;
  s32 cm2 = -2;
  s32 cd = 0xD;
  s32 *v = lbl_802FA090;
  s32 temp;
  data[5] = csda;
  data[6] = c6;
  data[7] = c0;
  data[8] = cm1;
  data[9] = c1b;
  data[11] = c6;
  data[12] = c0;
  data[10] = csda;
  data[13] = cm2;
  data[14] = cd;
  data[15] = sModuleState3[0];
  data[16] = sModuleState3[1];
  data[17] = sModuleState3[2];
  data[18] = sModuleState3[3];
  data[19] = sModuleState3[4];
  data[0] = v[0];
  data[2] = v[2];
  data[3] = v[3];
  data[4] = v[4];
  data[1] = (s32) (&data[5]);
  fn_802146BC(data, -999, -999, 1);
}
#pragma pop
void fn_8023CC84(char *arg0) {
    struct Frame8023 fr;
    s32 i;
    char *p7c, *p90;
    char *p4c, *pb8, *pc4, *p10, *p40, *pd8, *pe4, *pf0;
    char *base = lbl_803414D0;
    fr.argStruct[0] = (s32)arg0;
    initSoundOptions();
    if (optMusicEnabled == 0) {
        optMusicVolume = lbl_8056373C;
    }
    p7c = base + 0x7C;
    p90 = base + 0x90;
    fr.result = GetSelectedMixerDevice();
    fr.obj.a5c = (s32)gSoundOptionsVTable;
    fr.obj.a70[3] = fr.result;
    fr.obj.a70[1] = (s32)&optEffectsVolume;
    fr.obj.a70[0] = 0;
    fr.obj.a70[2] = (s32)&optSoundQuality;
    fr.obj.a70[4] = (s32)&optMusicVolume;
    fr.obj.a70[5] = (s32)fr.obj.a98;
    fr.obj.a70[6] = (s32)&gSpotterVolume;
    fr.obj.a70[7] = (s32)&gTireVolume;
    fr.obj.a70[8] = (s32)&gVideoVolume;
    fr.obj.a70[9] = 0;
    if (fr.obj.a70[9] != 0) {
        *(u8 *)((char *)fr.obj.a70[9] + 0x34) = 1;
        *(f32 *)((char *)fr.obj.a70[9] + 0x28) = lbl_8056373C;
    }
    {
        f32 v = gSpotterVolume;
        if (v != *(f32 *)((char *)fr.obj.a70[9] + 8)) {
            *(u8 *)((char *)fr.obj.a70[9] + 0x4D) = 1;
            *(f32 *)((char *)fr.obj.a70[9] + 8) = v;
        }
    }
    stringListInit(fr.obj.a48, 0x11, 0x20);
    i = 0;
    do {
        stringListAppend(fr.obj.a48, &lbl_8055BB78, 0);
        i++;
    } while (i < 0x11);
    fr.fl[0] = sDefaultVolume;
    fr.fl[1] = lbl_8056373C;
    fr.fl[2] = sDefaultVolume;
    fr.fl[3] = lbl_8056373C;
    fr.fl[4] = sDefaultVolume;
    fr.fl[5] = lbl_8056373C;
    fr.fl[6] = sDefaultVolume;
    fr.fl[7] = lbl_8056373C;
    fr.fl[8] = sDefaultVolume;
    fr.fl[9] = lbl_8056373C;
    p4c = base + 0x4C;
    pb8 = base + 0xB8;
    pc4 = base + 0xC4;
    p10 = base + 0x10;
    p40 = base + 0x40;
    pd8 = base + 0xD8;
    pe4 = base + 0xE4;
    pf0 = base + 0xF0;
    fr.big[0] = (s32)&sEmptyLabel;
    fr.big[1] = 8;
    fr.big[2] = (s32)soundMenuHidePanelsCallback;
    fr.big[3] = 0;
    fr.big[4] = 0;
    fr.big[5] = 0;
    fr.big[6] = 5;
    fr.big[7] = (s32)fr.obj.a48;
    fr.big[8] = 0;
    fr.big[9] = 0;
    fr.big[10] = (s32)&lbl_8055BB80;
    fr.big[11] = 0;
    fr.big[12] = (s32)loadSoundOptions;
    fr.big[13] = 0;
    fr.big[14] = 0;
    fr.big[15] = (s32)p4c;
    fr.big[16] = 9;
    fr.big[17] = (s32)&gVideoVolume;
    fr.big[18] = *(s32 *)&fr.fl[9];
    fr.big[19] = *(s32 *)&fr.fl[8];
    fr.big[20] = (s32)pb8;
    fr.big[21] = 9;
    fr.big[22] = (s32)&optEffectsVolume;
    fr.big[23] = *(s32 *)&fr.fl[7];
    fr.big[24] = *(s32 *)&fr.fl[6];
    fr.big[25] = (s32)pc4;
    fr.big[26] = 9;
    fr.big[27] = (s32)&gSpotterVolume;
    fr.big[28] = *(s32 *)&fr.fl[5];
    fr.big[29] = *(s32 *)&fr.fl[4];
    fr.big[30] = (s32)p10;
    fr.big[31] = 9;
    fr.big[32] = (s32)&optMusicVolume;
    fr.big[33] = *(s32 *)&fr.fl[3];
    fr.big[34] = *(s32 *)&fr.fl[2];
    fr.big[35] = (s32)p40;
    fr.big[36] = 9;
    fr.big[37] = (s32)&gTireVolume;
    fr.big[38] = *(s32 *)&fr.fl[1];
    fr.big[39] = *(s32 *)&fr.fl[0];
    fr.big[40] = (s32)&lbl_8055BB88;
    fr.big[41] = 0;
    fr.big[42] = 0;
    fr.big[43] = -1;
    fr.big[44] = 0;
    fr.big[45] = (s32)&lbl_8055BB70;
    fr.big[46] = 7;
    fr.big[47] = (s32)&optSoundQuality;
    fr.big[48] = (s32)p7c;
    fr.big[49] = 0;
    fr.big[50] = (s32)pd8;
    fr.big[51] = 7;
    fr.big[52] = (s32)&gRaceMusicEnabled;
    fr.big[53] = (s32)p90;
    fr.big[54] = 0;
    fr.big[55] = (s32)&lbl_8055BB90;
    fr.big[56] = 2;
    fr.big[57] = (s32)&fr.result;
    fr.big[58] = 0;
    fr.big[59] = 0;
    fr.big[60] = (s32)pe4;
    fr.big[61] = 3;
    fr.big[62] = (s32)fr.obj.a98;
    fr.big[63] = 0x100;
    fr.big[64] = 0;
    fr.big[65] = (s32)pf0;
    fr.big[66] = 0xA;
    fr.big[67] = (s32)fr.obj.a48;
    fr.big[68] = 0;
    fr.big[69] = 0;
    fr.big[70] = (s32)&sEmptyItemLabel;
    fr.big[71] = 6;
    fr.big[72] = (s32)clearUiAnimFlagCallback;
    fr.big[73] = -1;
    fr.big[74] = 0x1B;
    fr.big[75] = (s32)&lbl_8055BABC;
    fr.big[76] = 8;
    fr.big[77] = (s32)soundMenuNoopCallback;
    fr.big[78] = 1;
    fr.big[79] = 0;
    fr.big[80] = (s32)&dbgEmptyLabel;
    fr.big[81] = 8;
    fr.big[82] = (s32)uiAnimeScriptGetSetValue;
    fr.big[83] = 2;
    fr.big[84] = 0;
    fr.big[85] = sModuleState3[0];
    fr.big[86] = sModuleState3[1];
    fr.big[87] = sModuleState3[2];
    fr.big[88] = sModuleState3[3];
    fr.big[89] = sModuleState3[4];
    fr.argStruct[1] = (s32)fr.big;
    fr.argStruct[2] = 0;
    fr.argStruct[3] = 0;
    fr.argStruct[4] = 0;
    if (runDescriptorUiFlow(fr.argStruct, -999, -999, 1, 0, sModuleState3[4], 8, 0x100) == -2) {
        fn_8023CBA4();
    }
    optMusicEnabled = (optMusicVolume > lbl_80563740) ? 1 : 0;
    setFloatOption(4, lbl_803414D0 + 0x10, optMusicVolume);
    setBoolOption(4, lbl_803414D0, optMusicEnabled);
    setFloatOption(4, lbl_803414D0 + 0x20, gSpotterVolume);
    setFloatOption(4, lbl_803414D0 + 0x40, gTireVolume);
    setFloatOption(4, lbl_803414D0 + 0x4C, gVideoVolume);
    setIntOption(4, lbl_803414D0 + 0x5C, gRaceMusicEnabled);
    stringListDestroy(fr.obj.a48, -1);
    fr.obj.a5c = (s32)gSoundOptionsVTable;
    if (fr.obj.a70[9] != 0) {
        ((void (*)(void *, s32))((void ***)fr.obj.a70[9])[0][2])((void *)fr.obj.a70[9], 1);
        fr.obj.a70[9] = 0;
    }
}

#pragma cplusplus on
#pragma scheduling invalid_target
extern "C" void fn_80128668(void *);
#define freeCppObject fn_80128668   /* release a C++ "new" object (operator delete) via MemFreeRing */
/* Deleting destructor for the sound-options panel: install the panel vtable, destroy the owned widget via its virtual destroy(1), clear its pointer, and free the panel when shouldDelete > 0. */
/* Deleting destructor for the sound-options panel: install the panel vtable, destroy the owned widget via its virtual destroy(1), clear its pointer, and free the panel when freeFlag > 0. */ extern "C" void *deleteSoundOptionsPanel(void *panel, s32 freeFlag) {
    struct WidgetVTable {
        virtual void destroy(s32);
    };
    if (panel != NULL) {
        void *ownedWidget = *(void **)((u8 *)panel + 0x38);
        *(void **)panel = (void *)gSoundOptionsVTable;
        if (ownedWidget != NULL) {
            if (ownedWidget != NULL)
                ((WidgetVTable *)ownedWidget)->destroy(1);
            *(void **)((u8 *)panel + 0x38) = NULL;
        }
        if (freeFlag > 0)
            freeCppObject(panel);
    }
    return panel;
}
#undef freeCppObject
#pragma scheduling on
#pragma cplusplus off
/* Open the sound settings menu: flag it as loading, build the "sound.lyt" layout, then flag it as ready. */ void openSoundOptionsMenu(void) {
    /* Open the sound settings menu: flag it as loading, build the "sound.lyt"
     * layout, then flag it as ready. */
    #define SOUND_MENU_STATE  sSoundMenuState  /* s32 menu state: 0 = loading, 2 = ready */
    #define SOUND_LAYOUT_NAME lbl_803415CC  /* "sound.lyt" */
    #define CreateSoundMenu   fn_8023CC84   /* builds the sound settings layout/menu */
    SOUND_MENU_STATE = 0;
    CreateSoundMenu(SOUND_LAYOUT_NAME);
    SOUND_MENU_STATE = 2;
    #undef SOUND_MENU_STATE
    #undef SOUND_LAYOUT_NAME
    #undef CreateSoundMenu
}

/* Empty no-op method in the SoundOptions panel vtable (gSoundOptionsVTable slot +0x24):
 * this slot has no behaviour for the sound-options panel. */
/* Empty no-op slot +0x24 of the SoundOptions panel vtable (gSoundOptionsVTable). */ void soundOptionsPanelNoopSlot(void) {}

extern void registerPanelField(void *, s32, s32, s32);
extern s32 GetMixerDeviceCount(void);
extern void *GetMixerDevice(s32);
extern char *strcpy(char *, const char *);
extern u8 lbl_8055BB98;
/* Sound-options panel (vtable gSoundOptionsVTable: deleting destructor deleteSoundOptionsPanel,
 * refresh refreshSoundOptionPanel, apply-field applySoundOptionField).  Its fields 0..6 are the value
 * pointers refreshSoundOptionPanel registers with registerPanelField; applySoundOptionField pushes the field
 * the player changed into the sound code. */
typedef struct SoundOptions {
    u8 pad00[0x14];
    void *fieldList;     /* 0x14 field list registerPanelField passes on */
    f32 *effectsVolume;  /* 0x18 field 0: "effects_volume" */
    f32 *musicVolume;    /* 0x1C field 3: music volume */
    s32 *speakerMode;    /* 0x20 field 1: 0..2 */
    s32 *deviceIndex;    /* 0x24 field 2: chosen sound device */
    char *deviceName;    /* 0x28 its name, STR_N_A when there is none */
    f32 *level;          /* 0x2C field 4: level handed to `widget` */
    s32 f30;             /* 0x30 field 5 */
    s32 f34;             /* 0x34 field 6 */
    void *widget;        /* 0x38 level (+0x8) and dirty flags (+0x49..+0x4D) */
} SoundOptions;

/* Refreshes the panel's registered field pointers and copies the selected sound device's
   name (or "N/A") into the panel's name buffer. */
void refreshSoundOptionPanel(SoundOptions *panel) {
    s32 deviceIndex;
    void *device;
    registerPanelField(panel, 2, (s32)panel->deviceIndex, 4);
    registerPanelField(panel, 0, (s32)panel->effectsVolume, 4);
    registerPanelField(panel, 1, (s32)panel->speakerMode, 4);
    registerPanelField(panel, 3, (s32)panel->musicVolume, 4);
    registerPanelField(panel, 4, (s32)panel->level, 4);
    registerPanelField(panel, 5, panel->f30, 4);
    registerPanelField(panel, 6, panel->f34, 4);
    deviceIndex = *panel->deviceIndex;
    if (deviceIndex >= 0 && deviceIndex < GetMixerDeviceCount()) {
        device = GetMixerDevice(deviceIndex);
#pragma cplusplus on
        struct DeviceView {
            virtual void unused();
            virtual const char* getName();
        };
        strcpy(panel->deviceName, ((DeviceView*)device)->getName());
#pragma cplusplus reset
    } else {
        strcpy(panel->deviceName, (const char*)&lbl_8055BB98);
    }
}

extern void SetSelectedMixerDevice(int);
extern void setMusicVolumeSetting(float *, float);

#define sound_device_count  GetMixerDeviceCount /* size of the sound device list */
#define sound_device_get    GetMixerDevice /* index -> device (getName at vtable +0xC) */
#define sound_device_select SetSelectedMixerDevice /* index -> current device */
#define effects_volume_set  SetEffectsVolume /* clamped, saved as "effects_volume" */
#define speaker_mode_set    SetSoundQuality /* 0..2, else 0 */
#define music_volume_set    setMusicVolumeSetting /* f32 music volume */
#define STR_N_A             lbl_8055BB98 /* "N/A" */
/* Sound-options panel's "field changed" method (vtable gSoundOptionsVTable slot 0x18):
 * pushes the value of the field the player moved into the sound code.  Field 2
 * is the sound device: its index is clamped to the device list, selected, and
 * the device's name (or "N/A") is copied into the panel's name buffer. */
void applySoundOptionField(SoundOptions *panel, s32 field) {
    f32 *value;
    f32 level;
    s32 idx;
    void *device;
    void *widget;
    switch (field) {
    case 2:
        if (*panel->deviceIndex >= sound_device_count()) {
            *panel->deviceIndex = sound_device_count() - 1;
        }
        sound_device_select(*panel->deviceIndex);
        idx = *panel->deviceIndex;
        if (idx >= 0 && idx < sound_device_count()) {
#pragma cplusplus on
            struct DeviceView { virtual void u0(); virtual const char *getName(); };
            device = sound_device_get(idx);
            strcpy(panel->deviceName, ((struct DeviceView *)device)->getName());
#pragma cplusplus reset
            return;
        }
        strcpy(panel->deviceName, (const char *)&STR_N_A);
        return;
    case 3:
        value = panel->musicVolume;
        music_volume_set(value, *value);
        return;
    case 0:
        value = panel->effectsVolume;
        ((void (*)(f32 *, f32))effects_volume_set)(value, *value);
        return;
    case 1:
        speaker_mode_set(*panel->speakerMode);
        return;
    case 4:
        widget = panel->widget;
        if (widget != 0) {
            level = *panel->level;
            if (level != *(f32 *)((char *)widget + 8)) {
                *(char *)((char *)widget + 0x4D) = 1;
                *(f32 *)((char *)widget + 8) = level;
            }
            widget = panel->widget;
            *(char *)((char *)widget + 0x4A) = 1;
            *(char *)((char *)widget + 0x4C) = 0;
            widget = panel->widget;
            *(char *)((char *)widget + 0x49) = 1;
            *(char *)((char *)widget + 0x4B) = 0;
            *(char *)((char *)widget + 0x4A) = 0;
        }
        return;
    case 5:
    case 6:
        return;
    default:
        return;
    }
}

extern s32 sSoundMenuState;

