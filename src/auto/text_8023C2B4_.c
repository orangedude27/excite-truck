#include "revolution/BTE/stack/include/btm_api.h"
#include "revolution/BTE/stack/btm/btm_int.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <stdarg.h>

__declspec(section ".data") extern s32 gStringMultiAllocTag;

typedef signed long s32;

int isAlternateModeEnabled(void); /* extern */
void hideActiveWindowGroup(s32); /* extern */

typedef struct { s32 w[5]; } Fn8023C55C_Rec;

/* Menu callback: hide UI group 0x1F when the nearby-racer score flag
 * (isAlternateModeEnabled) is off, so that overlay is not left on screen. */
/* Settings-menu row callback: hide UI window group 0x1F unless the alternate gameplay/display mode flag is on. */ void hideDetailPanelUnlessAlternateMode(void) {
    if (isAlternateModeEnabled() == 0) {
        hideActiveWindowGroup(0x1F);
    }
}

/* Sequence-event callback: clear the active display flag via clearUiAnimeDirectionFlag, then report the event handled. */
/* Menu callback: clear the uiAnime direction flag, then report the event handled. */ s32 clearUiAnimeDirectionMenuCallback(void *menuContext) {
    clearUiAnimeDirectionFlag(menuContext);
    return 1;
}

s32 getActiveWindowMenuIndex(void);
s32 UIMoveGroup(s32, s32);
void Abend_Log(void *);
void setDisplayMode(s32);
void NullMixerSetSoundMode(void);
extern s32 pendingSoundMode, pendingDisplayMode, appliedSoundMode, appliedDisplayMode, settingsAdjustValue;
extern char lbl_8055BB48[];
__declspec(section ".sdata") extern char lbl_8055BB48[];
#pragma scheduling invalid_target
/* Settings-menu tick: nudges settingsAdjustValue by 5 when allowed and propagates pending display/sound mode changes. */ s32 settingsMenuTick(s32 allowAdjust) {
    /* Settings-menu tick: when allowed, nudge the 0..70 value settingsAdjustValue up/down
       by 5 (down when the active menu index is 2), clamping to 0..70 and notifying
       the UI on change; then propagate changed display-mode (pendingDisplayMode/appliedDisplayMode)
       and sound-mode (pendingSoundMode/appliedSoundMode) settings to their handlers. */
    s32 newValue, currentValue, delta, decrease;
    if (allowAdjust) {
        decrease = (u32)(getActiveWindowMenuIndex() - 2) == 0;
        currentValue = settingsAdjustValue;
        if (decrease) {
            newValue = currentValue - 5;
            newValue = newValue & ~(newValue >> 31);
        } else {
            s32 raised = currentValue + 5;
            if (raised > 0x46)
                newValue = 0x46;
            else
                newValue = raised;
        }
        delta = newValue - currentValue;
        settingsAdjustValue = settingsAdjustValue + delta;
        if (delta) ((void (*)(s32, s32, s32))UIMoveGroup)(7, 0, delta);
    }
    {
        s32 displayMode = pendingDisplayMode;
        if (displayMode != appliedDisplayMode) {
            appliedDisplayMode = displayMode;
            ((void (*)(void *, s32, ...))Abend_Log)(lbl_8055BB48, displayMode);
            setDisplayMode(pendingDisplayMode);
        }
    }
    if (pendingSoundMode != appliedSoundMode) {
        appliedSoundMode = pendingSoundMode;
        NullMixerSetSoundMode();
    }
    return 0;
}
#pragma scheduling on
s32 uiAnimeScriptGetSetValue(void*); /* extern */
void fn_8023C55C(void*); /* extern */
int isAlternateModeEnabled(void); /* extern */
void hideActiveWindowGroup(s32); /* extern */
extern char lbl_80341430[16];
extern char lbl_8034143C[16];
/* Default callback for settings-adjust menu rows with no handler: reports 0 (event not handled). */ s32 settingsAdjustDefaultCallback(void) {
    /* Default callback registered in the runSettingsAdjustMenu table: a no-op that always reports 0 (event not handled). */
    return 0;
}

extern s32 lbl_802FA068[];
extern s32 lbl_802FA07C[];
extern char lbl_803413C0[];
extern char lbl_8055BB50[4];
extern char lbl_8055BB58[4];
extern char lbl_8055BB60[4];
extern s32 lbl_80341448;
__declspec(section ".data") extern s32 lbl_80341448;
extern s32 getDisplayType(void);
extern s32 freeNewArrayBlock(s32);
extern s32 getSoundMode(void);
extern s32 getLocalizedText(char *);
extern void *constructStringMultiSequence(register void *arg0, register s32 arg1, register s32 arg2, ...);
extern s32 gSettingsSavedValues[];
extern s32 sEmptyItemLabel;
extern s32 dbgEmptyLabel;
extern s32 sEmptyLabel;
extern s32 clearUiAnimeDirectionMenuCallback(void *);
extern s32 uiAnimeScriptGetSetValue(void *);
extern void hideDetailPanelUnlessAlternateMode(void);
extern s32 settingsAdjustDefaultCallback(void);
extern void runDescriptorUiFlow(s32 *, s32, s32, s32, s32, s32, s32, s32);
#pragma push
#pragma use_lmw_stmw off
/* Settings sub-menu: build the descriptor list with the four adjustment entries (-10/+10, -1/+1) and the two buttons (apply, hide), then run the UI flow over it. */ /* Build the settings-adjust menu (five adjustment rows plus two action rows), append the saved adjustment values to the descriptor header with a pointer to the menu, and run the descriptor UI flow. */ void runSettingsAdjustMenu(void) {
    struct Header {
        s32 v[5];
    };
    struct MenuEntry {
        void *label;
        s32 type;
        void *value;
        s32 flags;
        s32 id;
    };
    struct Menu {
        struct MenuEntry entries[7];
        struct Header footer;
    };
    struct Menu menu;
    struct Header header;
    register s32 f0 = gSettingsSavedValues[0];
    register s32 f1 = gSettingsSavedValues[1];
    register s32 f2 = gSettingsSavedValues[2];
    register s32 f3 = gSettingsSavedValues[3];
    register s32 f4 = gSettingsSavedValues[4];

    menu.entries[0].type = 6;
    menu.entries[0].label = &sEmptyItemLabel;
    menu.entries[0].value = (void *)clearUiAnimeDirectionMenuCallback;
    menu.entries[0].flags = -1;
    menu.entries[0].id = 0x1B;

    menu.entries[1].type = 6;
    menu.entries[1].label = &sEmptyItemLabel;
    menu.entries[1].value = (void *)settingsAdjustDefaultCallback;
    menu.entries[1].flags = -10;
    menu.entries[1].id = 0x126;

    menu.entries[2].type = 6;
    menu.entries[2].label = &sEmptyItemLabel;
    menu.entries[2].value = (void *)settingsAdjustDefaultCallback;
    menu.entries[2].flags = 10;
    menu.entries[2].id = 0x128;

    menu.entries[3].type = 6;
    menu.entries[3].label = &sEmptyItemLabel;
    menu.entries[3].value = (void *)settingsAdjustDefaultCallback;
    menu.entries[3].flags = -1;
    menu.entries[3].id = 0x125;

    menu.entries[4].type = 6;
    menu.entries[4].label = &sEmptyItemLabel;
    menu.entries[4].value = (void *)settingsAdjustDefaultCallback;
    menu.entries[4].flags = 1;
    menu.entries[4].id = 0x127;

    menu.entries[5].type = 8;
    menu.entries[5].label = &dbgEmptyLabel;
    menu.entries[5].value = (void *)uiAnimeScriptGetSetValue;
    menu.entries[5].flags = 2;
    menu.entries[5].id = 0;

    menu.entries[6].type = 8;
    menu.entries[6].label = &sEmptyLabel;
    menu.entries[6].value = (void *)hideDetailPanelUnlessAlternateMode;
    menu.entries[6].flags = 0;
    menu.entries[6].id = 0;

    menu.footer.v[0] = f0;
    menu.footer.v[1] = f1;
    menu.footer.v[2] = f2;
    menu.footer.v[3] = f3;
    menu.footer.v[4] = f4;
    header = *(struct Header *)lbl_802FA068;
    header.v[1] = (s32)&menu;
    ((void (*)(s32 *, s32, s32, s32))runDescriptorUiFlow)(header.v, -999, -999, 1);
}
#pragma pop
void fn_8023C55C(void *arg0) {
    register char *base = lbl_803413C0;
    char obj1[0x1C];
    char obj2[0x1C];
    s32 hdr[5];
    s32 data[35];
    s32 *s = gSettingsSavedValues;
    register s32 *v = lbl_802FA07C;

    pendingDisplayMode = getDisplayType();
    appliedDisplayMode = pendingDisplayMode;
    constructStringMultiSequence(obj1, (s32)&pendingDisplayMode, getLocalizedText(base + 0x10), getLocalizedText(base + 0x24), 0);
    pendingSoundMode = getSoundMode();
    appliedSoundMode = pendingSoundMode;
    constructStringMultiSequence(obj2, (s32)&pendingSoundMode, getLocalizedText(base + 0x38), getLocalizedText(base + 0x44), getLocalizedText(base + 0x54), 0);

    data[0] = (s32)lbl_8055BB50;
    data[1] = 0x10;
    data[6] = 0x10;
    data[3] = (s32)obj1;
    data[2] = 0;
    data[4] = 0x10;
    data[7] = 0;
    data[5] = (s32)lbl_8055BB58;
    data[8] = (s32)obj2;
    data[9] = 0;
    data[11] = 6;
    data[10] = (s32)&sEmptyItemLabel;
    data[12] = (s32)clearUiAnimeDirectionMenuCallback;
    data[13] = -1;
    data[14] = 0x1B;
    data[16] = 0;
    data[24] = 0;
    data[17] = 0;
    data[15] = (s32)lbl_8055BB60;
    data[19] = 0;
    data[21] = 8;
    data[18] = 3;
    data[22] = (s32)uiAnimeScriptGetSetValue;
    data[20] = (s32)&dbgEmptyLabel;
    data[23] = 2;
    data[26] = 8;
    data[25] = (s32)&sEmptyLabel;
    data[27] = (s32)hideDetailPanelUnlessAlternateMode;
    data[28] = 0;
    data[29] = 0;
    data[30] = s[0];
    data[31] = s[1];
    data[32] = s[2];
    *(Fn8023C55C_Rec *)hdr = *(Fn8023C55C_Rec *)v;
    data[33] = s[3];
    data[34] = s[4];
    hdr[0] = (s32)arg0;
    hdr[1] = (s32)data;
    settingsAdjustValue = 0;
    while (1) {
        if (((s32 (*)(s32 *, s32, s32, s32))runDescriptorUiFlow)(hdr, -0x3E7, -0x3E7, 1) == 3)
            runSettingsAdjustMenu();
        else
            break;
    }
    settingsMenuTick(0);
    *(s32 **)(obj2 + 0xC) = &lbl_80341448;
    freeNewArrayBlock(*(s32 *)(obj2 + 0x10));
    *(s32 **)(obj1 + 0xC) = &lbl_80341448;
    freeNewArrayBlock(*(s32 *)(obj1 + 0x10));
}
extern s32 fn_80128668();
extern s32 freeNewArrayBlock(s32);
extern s32 lbl_80341448;
__declspec(section ".data") extern s32 lbl_80341448;
void *__dt__Q28PSSystem7SeqHeapFv_8023C79C(void *object, s32 deleting) {
    /* PSSystem::SeqHeap destructor: install vtable, release the owned heap buffer, and optionally delete the object. */
    if (object != 0) {
        *(s32 **)((char *)object + 0xC) = &lbl_80341448;
        freeNewArrayBlock(*(s32 *)((char *)object + 0x10));
        if (deleting > 0) {
            fn_80128668(object);
        }
    }
    return object;
}

extern void *operatorNewArray(s32, s32 *);
#pragma push
#pragma scheduling invalid_target
/* Construct a StringMulti option-list sequence: SeqHeap vtable, a 0-terminated variadic table of entry ids allocated as "StringMulti", the entry count at +0x14, and the cursor variable pointer at +0x18. */ void *constructStringMultiSequence(register void *sequence, register s32 cursorVar, register s32 firstItem, ...) {
  va_list ap;
  s32 byteOffset;
  /* Initialize a variadic item-list object: set vtable, count items until 0 sentinel, allocate and copy them, and store value. */
  *(unsigned char *)sequence = 0;
  *(s32 *)((char *)sequence + 4) = -1;
  *(unsigned char *)((char *)sequence + 8) = 0;
  *(s32 **)((char *)sequence + 0xC) = &lbl_80341448;
  va_start(ap, firstItem);
  *(s32 *)((char *)sequence + 0x14) = 0;
  do {
    (*(s32 *)((char *)sequence + 0x14))++;
  } while (va_arg(ap, s32) != 0);
  va_end(ap);
  *(s32 **)((char *)sequence + 0x10) = operatorNewArray(*(s32 *)((char *)sequence + 0x14) * 4, &gStringMultiAllocTag);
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

/* Open the options UI for the "audio.lyt" layout (the audio/display options menu flow). */
void openAudioOptionsMenu(void) {
    fn_8023C55C(lbl_80341430);
}

/* Initialise the sound-sequence heap/layout from the "display.lyt" layout resource. */
/* Open the display settings menu (fn_8023C55C) with the "display.lyt" message key. */ void openDisplaySettingsMenu(void) {
    fn_8023C55C(lbl_8034143C);
}

// Steps a sound-sequence's first cursor back by one entry, wrapping around:
// +0x14 is the entry count and +0x18 points at the cursor variable.
/* Step this StringMulti option sequence's cursor (+0x18) back one entry, wrapping around (count at +0x14). */ void stepStringMultiCursorBack(void *sequence) {
    s32 count = *(s32 *)((char *)sequence + 0x14);
    s32 *index = *(s32 **)((char *)sequence + 0x18);
    *index = (count + *index - 1) % count;
}

// Steps a sound-sequence's first cursor forward by one entry, wrapping around:
// +0x14 is the entry count and +0x18 points at the cursor variable.
/* Advances the sound sequence's cursor by one entry, wrapping with the entry count. */ void advanceSoundSequenceCursor(void *sequence) {
    s32 *cursor = *(s32 **)((char *)sequence + 0x18);
    s32 entryCount = *(s32 *)((char *)sequence + 0x14);
    *cursor = (*cursor + 1) % entryCount;
}

// Return the item in the sequence's +0x10 table at its current cursor index (+0x18).
/* Return the item at the sequence's current cursor (+0x18) in its entry table (+0x10). */ s32 getCurrentSequenceItem(void *sequence) {
    return ((s32 *)*(char **)((char *)sequence + 0x10))[*(s32 *)(*(char **)((char *)sequence + 0x18))];
}

