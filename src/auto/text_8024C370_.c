// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int runIdentSlotSelectDialog(void *, void *, int);
extern unsigned int runProfileSelectMenu(void);
extern signed char gProfileDialogOpen;
int confirmProfileOverwrite(void);
extern int selectIdentSlot(int);
extern void clearIdentSlots(void);
extern char *getIdentName(int); /* per-slot display name, 0x12 bytes */
extern void nameCurrentIdentSlot(void *);
extern int nandDeviceIsPresent(void);
extern void saveGameNow(void);
void releaseFontBlock(void *);
void fn_80128668(void *);
/* fn_80128668 = freeNewedObject: releases an object allocated by C++ new (MemFreeRing(object, 3)).
 * rename_symbol is blocked because 265 units still reference the generated name. */
#define freeNewedObject fn_80128668
int getCurrentIdentSlot(void);
int getIdentSlotName(int);
int isIdentSlotActive(int);
int isIdentSlotEmpty(int);
void boundedSprintf(void *, int, const char *, ...);
char sModuleStateBlock_804989E8[0x18] = {0};
char gIdentSlotNames[0x48] = {0};
int gIdentSlotStates[4] = {0};
extern char fmt_percent_s[];
/* Intentionally empty handler for the corresponding menu/dialog selection (case 13):
 * selecting it has no side effects. */
/* Intentionally empty options-menu selection handler (case 13): choosing it has no side effects. */ void noopMenuSelectionHandler(void) {}

int sprintf(char *, const char *, ...);
extern unsigned int strlen(const char *);
extern void drawTextLine(char *, int, int, int, float, float, float, float, float);
extern char lbl_8055C08C;
extern float lbl_80563930, lbl_80563940;
extern float getTextWidth();
extern void drawSolidRect(void *, float, float, float, float, float);
extern void screenToCentered(float *, float *, int, int);
extern double lbl_80563938;

#pragma push
#pragma use_lmw_stmw off
void *destroyFontObject(void *self, int freeSelf) {
    /* Deleting destructor: release the owned font blocks at +0x78 and +0x4C (clearing
       them), then free this object through the C++ delete path when freeSelf > 0. */
    struct FontObject {
        char pad0[0x18];
        char field_18;
        char pad1[0x4C - 0x19];
        void *fontBlockA;
        char pad2[0x78 - 0x50];
        void *fontBlockB;
    } *fontObject = self;

    if (self != 0) {
        if (&fontObject->fontBlockB != 0) {
            releaseFontBlock(fontObject->fontBlockB);
            fontObject->fontBlockB = 0;
        }
        if (&fontObject->field_18 != 0 && &fontObject->fontBlockA != 0) {
            releaseFontBlock(fontObject->fontBlockA);
            fontObject->fontBlockA = 0;
        }
        if (freeSelf > 0) {
            freeNewedObject(self);
        }
    }
    return self;
}
#pragma pop
void *destroyMessageWidget(void *self, int freeSelf) {
    /* Deleting destructor of a message widget: release the owned font block at
       +0x34 (clearing it), then free the object through the C++ delete path
       when freeSelf > 0, and return the object. */
    struct MessageWidgetHolder { char pad[0x34]; void *font; } *widget = self;
    if (self != 0) {
        if (&widget->font != 0) {
            releaseFontBlock(widget->font);
            widget->font = 0;
        }
        if (freeSelf > 0)
            freeNewedObject(self);
    }
    return self;
}

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling 603
__declspec(section ".sdata") extern char fmt_percent_s[];
/* Rebuild the driver menu's ident-slot display: copy the 4 IdentInfo slot names and set each state to 2 (active), 1 (available) for the selected slot, else 0. */ void refreshIdentSlotDisplay(void) {
    /* Rebuild the menu's slot display: copy each of the 4 IdentInfo slot names into
     * gIdentSlotNames, and set gIdentSlotStates to 2 for the selected slot when it is
     * active, 1 for the selected slot otherwise, and 0 for every other slot. */
    char *slotName = gIdentSlotNames;
    int *slotState = gIdentSlotStates;
    int slot = 0;
    int STATE_NONE = 0;
    int STATE_AVAILABLE = 1;
    int STATE_ACTIVE = 2;
    do {
        boundedSprintf(slotName, 0x12, fmt_percent_s, getIdentSlotName(slot));
        if (isIdentSlotEmpty(slot) == 0 && slot == getCurrentIdentSlot()) {
            if (isIdentSlotActive(slot) != 0)
                *slotState = STATE_ACTIVE;
            else
                *slotState = STATE_AVAILABLE;
        } else {
            *slotState = STATE_NONE;
        }
        slot++;
        slotName += 0x12;
        slotState++;
    } while (slot < 4);
}
#pragma pop

#pragma dont_inline on
/* Menu "load" action: reload the save image from the memory card, then rebuild
 * the per-slot name/state arrays displayed in the menu. */
/* Menu "load" action: reload the save image from the memory card, then rebuild the ident-slot name/state arrays shown in the driver menu. */ int reloadSaveDataAndRefreshMenu(void) {
    memCardPreReadHook();
    loadMemCardSaveData();
    refreshIdentSlotDisplay();
    return 0;
}
#pragma dont_inline reset
void writeMemCardSaveImage(void);
void clearIdentSlots(void);
int showNameEnterDialog(void *, int);
extern int gSelectedIdentSlotName;
extern char profileConfirmCreateKey[];
extern char profileTitleKey[];
int getLocalizedText(const char *);
int showConfirmBox(void *, void *, int);
#pragma dont_inline on
/* Menu "save" action: write the save image to the memory card, then rebuild the ident-slot name/state arrays shown in the driver menu. */ int storeSaveDataAndRefreshMenu(void) {
    /* Menu "save" action: write the save image to the memory card, then rebuild the per-slot name/state arrays shown in the menu. */
    writeMemCardSaveImage();
    refreshIdentSlotDisplay();
    return 0;
}
#pragma scheduling 603
/* Selects a memory-card slot for use. If the slot is empty, shows the name-entry flow and creates/saves a new slot entry; otherwise selects the existing slot. */
/* Select a memory-card ident slot for use: if the slot is empty, run the name-entry dialog, create and save the slot (nameCurrentIdentSlot + clearIdentSlots + writeMemCardSaveImage), refresh the display; otherwise just select the existing slot. */ int selectIdentSlotForUse(int slotIndex) {
    int ok;
    if (((int (*)(void))isIdentSlotEmpty)() != 0) {
        /* Temporary 0x12-byte slot name/state buffer (matches slot record layout). */
        struct S { int w[4]; short h; } s;
        s.w[0] = 0;
        s.w[1] = 0;
        s.w[2] = 0;
        s.w[3] = 0;
        s.h = 0;
        if (showNameEnterDialog(&s, 0x12) != 0) {
            selectIdentSlot(slotIndex);
            clearIdentSlots();
            nameCurrentIdentSlot(&s);
            writeMemCardSaveImage();
            refreshIdentSlotDisplay();
            ok = 1;
        } else {
            ok = 0;
        }
    } else {
        /* gSelectedIdentSlotName: pointer to the selected slot's name within gIdentSlotNames (0x12 bytes per slot). */
        gSelectedIdentSlotName = (int)(gIdentSlotNames + slotIndex * 0x12);
        selectIdentSlot(slotIndex);
        refreshIdentSlotDisplay();
        ok = 1;
    }
    return ok;
}
#pragma scheduling reset

#pragma push
#pragma use_lmw_stmw off
int isPlayerGroupValid(int, int);
int isPlayerSecondaryListValid(int, int);
int hideActiveWindowGroup(int);
extern int setActiveWindowMenuIndex();
#pragma scheduling 603
#pragma use_lmw_stmw off
/* For each of 4 players, check whether all event-path primary groups and secondary lists are complete, hide the matching UI group, and focus the current player's menu entry. */ void updateEventPathMenuStates(void) {
    int menuOffset;
    int playerIndex;
    int allComplete;
    int currentPlayer;
    int activeIndex;

    /* Update menu item states for 4 players based on completion, and select the active one. */
    currentPlayer = getCurrentIdentSlot();
    playerIndex = 0;
    menuOffset = 0;
    for (; playerIndex < 4; ++playerIndex) {
        allComplete = 1;
        {
            int groupIndex;
            for (groupIndex = 0; groupIndex < 3; ++groupIndex)
                if (isPlayerGroupValid(groupIndex, playerIndex) == 0)
                    allComplete = 0;
        }
        {
            int groupIndex;
            for (groupIndex = 0; groupIndex < 2; ++groupIndex)
                if (isPlayerSecondaryListValid(groupIndex, playerIndex) == 0)
                    allComplete = 0;
        }
        if (allComplete)
            hideActiveWindowGroup(playerIndex + 1);
        else
            hideActiveWindowGroup(playerIndex + 0xB);
        if (playerIndex == currentPlayer) {
            activeIndex = menuOffset + allComplete;
            setActiveWindowMenuIndex(activeIndex);
        }
        menuOffset += 2;
    }
}
#pragma scheduling on
/* Returns 1 if no slot is active or the user confirms profile creation (Profile:TITLE with Profile:CONFIRM_CREATE), 0 otherwise. */
/* Returns 1 if no slot is active or the user confirms profile creation (Profile:TITLE with Profile:CONFIRM_CREATE), 0 otherwise. */ int confirmProfileCreate(void) {
    int confirmId;
    int needsCreate = 0;
    if (((int (*)())isIdentSlotEmpty)() == 0 || ((int (*)(int, int, int))showConfirmBox)(getLocalizedText(profileTitleKey), (confirmId = getLocalizedText(profileConfirmCreateKey)), 0) != 0) {
        needsCreate = 1;
    }
    return needsCreate;
}

extern int runDescriptorUiFlow(int *, int, int, int);
extern void loadEnterTransition(int);
extern void loadTransitionOut(int);
extern int reloadSaveDataAndRefreshMenu(void);
extern int selectIdentSlotForUse(int);
extern int lbl_802FA538[];
extern int lbl_802FA54C[];
extern char sModuleStateBlock_804989E8[];
extern char sEmptyItemLabel[];
extern char sEmptyLabel[], lbl_8055C01C[], lbl_8055C024[], lbl_8055C02C[];
extern char lbl_8055C034[], lbl_8055C03C[], lbl_8055C044[], lbl_8055C04C[];
extern char lbl_8055C054[], lbl_8055C05C[], lbl_8055C064[];
extern char lbl_8055C06C[], lbl_8055C074[], lbl_8055C07C[], lbl_8055C084[];
extern unsigned char lbl_8055F2C9, lbl_8055F2CA, lbl_8055F2CC;
__declspec(section ".sdata") extern char sEmptyItemLabel[];
__declspec(section ".sdata") extern char sEmptyLabel[], lbl_8055C01C[], lbl_8055C024[], lbl_8055C02C[];
__declspec(section ".sdata") extern char lbl_8055C034[], lbl_8055C03C[], lbl_8055C044[], lbl_8055C04C[];
__declspec(section ".sdata") extern char lbl_8055C054[], lbl_8055C05C[], lbl_8055C064[];
__declspec(section ".sdata") extern char lbl_8055C06C[], lbl_8055C074[], lbl_8055C07C[], lbl_8055C084[];
unsigned int runProfileSelectMenu(void)
{
  int args[90];
  int var_r16;
  int var_r16_entry;
  int var_r15;
  register char *base;
  base = sModuleStateBlock_804989E8;
  args[12] = (int) (base + 0x18);
  args[8] = 0;
  args[9] = 0;
  args[6] = 8;
  args[11] = 3;
  args[7] = (int) ((char *) (&updateEventPathMenuStates));
  args[5] = (int) sEmptyLabel;
  args[10] = (int) lbl_8055C01C;
  args[13] = 0;
  args[14] = 0;
  args[15] = (int) lbl_8055C01C;
  args[16] = 0;
  args[17] = (int) ((char *) (&confirmProfileCreate));
  args[18] = 0;
  args[19] = 0;
  args[21] = 2;
  args[20] = (int) lbl_8055C024;
  args[22] = (int) (base + 0x60);
  args[23] = 0;
  args[24] = 0;
  args[25] = (int) lbl_8055C02C;
  args[26] = 3;
  args[27] = (int) ((base + 0x18) + 0x12);
  args[28] = 0;
  args[29] = 0;
  args[31] = 0;
  args[30] = (int) lbl_8055C02C;
  args[32] = (int) ((char *) (&confirmProfileCreate));
  args[33] = 1;
  args[34] = 0;
  args[36] = 2;
  args[35] = (int) lbl_8055C034;
  args[37] = (int) ((base + 0x60) + 4);
  args[38] = 0;
  args[39] = (0, 0);
  args[41] = 3;
  args[40] = (int) lbl_8055C03C;
  args[42] = (int) ((base + 0x18) + 0x24);
  args[43] = 0;
  args[44] = 0;
  args[46] = 0;
  args[45] = (int) lbl_8055C03C;
  args[47] = (int) ((char *) (&confirmProfileCreate));
  args[50] = (int) lbl_8055C044;
  args[52] = (int) ((base + 0x60) + 8);
  args[(unsigned short) 48] = 2;
  args[51] = 2;
  args[53] = 0;
  args[49] = 0;
  args[54] = 0;
  args[56] = 3;
  args[55] = (int) lbl_8055C04C;
  args[57] = (int) ((base + 0x18) + 0x36);
  args[58] = 0;
  args[59] = 0;
  args[61] = 0;
  args[60] = (int) lbl_8055C04C;
  args[62] = (int) ((char *) (&confirmProfileCreate));
  args[63] = 3;
  args[64] = 0;
  args[66] = 2;
  args[65] = (int) lbl_8055C054;
  args[67] = (int) ((base + 0x60) + 0xC);
  args[68] = 0;
  args[69] = 0;
  args[71] = 0;
  args[70] = (int) lbl_8055C05C;
  args[72] = 0;
  args[73] = 4;
  args[74] = 0;
  args[76] = 0;
  args[75] = (int) lbl_8055C064;
  args[77] = 0;
  args[78] = 5;
  args[79] = 0;
  args[81] = 6;
  args[80] = (int) sEmptyItemLabel;
  args[82] = 0;
  args[83] = -1;
  args[84] = 0x1B;
  args[85] = *((int *) (base + 0));
  args[86] = *((int *) (base + 4));
  args[87] = *((int *) (base + 8));
  args[88] = *((int *) (base + 0xC));
  args[89] = *((int *) (base + 0x10));
  args[0] = *((int *) (((char *) lbl_802FA538) + 0));
  args[2] = *((int *) (((char *) lbl_802FA538) + 8));
  args[3] = *((volatile int *) (((char *) lbl_802FA538) + 0xC));
  args[4] = *((volatile int *) (((char *) lbl_802FA538) + 0x10));
  args[1] = (int) (&args[5]);
  ((void (*)(char *, int, int, int, char *, char *, int, int)) refreshIdentSlotDisplay)(sEmptyItemLabel, 6, 5, 4, (base + 0x60) + 0xC, (base + 0x18) + 0x36, 0x1B, 2);
  if (((signed char) lbl_8055F2CA) == 0)
  {
    lbl_8055F2CC = 1;
    lbl_8055F2CA = 1;
  }
  var_r15 = 0;
  loop_19:
  if (var_r15 == 0)
  {
    if ((((int) lbl_8055F2CC) != 0) && (((int) lbl_8055F2C9) != 0))
    {
      do { loadEnterTransition(args[0]); } while (0);
    }
    var_r16 = runDescriptorUiFlow(&args[0], -0x3E7, -0x3E7, 1);
    if (var_r16 == (-1))
    {
      lbl_8055F2CC = 1;
      loadTransitionOut(args[0]);
    }
    else
    {
      lbl_8055F2CC = 0;
    }
    switch (var_r16)
    {
      case -1:
        var_r15 = 1;
        break;

      case 4:
        reloadSaveDataAndRefreshMenu();
        break;

      case 5:
        storeSaveDataAndRefreshMenu();
        break;

      default:
        var_r15 = selectIdentSlotForUse(var_r16);
        break;

    }

    goto loop_19;
  }

  return ((unsigned int) (((-1) - (var_r16 & 0xFFFF)) | (var_r16 + 1))) >> 0x1FU;
}
/* Initialize the 4 player/slot display entries: for each slot copy a localized resource name (max 0x12 bytes) and either clear its data or format a score string, setting the per-slot flag. */ void initPlayerSlotNames(int arg0) {
    /* Initialize 4 player/slot entries: copy a resource name (0x12 bytes) into lbl_80498A58, fill/clear per-slot data in lbl_80498AA0, and set the per-slot flag in gPlayerSlotInUseFlags. */
    extern char lbl_80498A58[];
    extern char lbl_80498AA0[];
    extern const char lbl_80343FA0[];
    extern const char lbl_80343FB4[];
    extern unsigned char gPlayerSlotInUseFlags;
    extern int getProfileAchievementCounterValue(int, int);
    extern void formatGroupedInt(void *, int, int);
    extern void *memset(void *, int, unsigned int);

    char nameFormatBuf[0x64];
    char *nameDest = lbl_80498A58;
    char *dataDest = lbl_80498AA0;
    unsigned char *flagDest;
    int slotIndex;

    slotIndex = 0;
    flagDest = &gPlayerSlotInUseFlags;

    do {
        if (isIdentSlotEmpty(slotIndex) != 0) {
            const char *src = (const char *)getLocalizedText(lbl_80343FA0);
            int count = 0x12;
            char *dst = nameDest;
            goto copy_char1;
        count_more1:
            count--;
            if (count > 0)
                goto copy_char1;
            dst[-1] = 0;
            goto copy_done1;
        copy_char1:
            if ((signed char)(*dst++ = *src++) != 0)
                goto count_more1;
        copy_done1:
            memset(dataDest, 0, 0x64);
            *flagDest = arg0;
        } else {
            const char *src;
            int count;
            char *dst;
            boundedSprintf(nameFormatBuf, 0x64, lbl_80343FB4, slotIndex + 1);
            src = (const char *)getLocalizedText(nameFormatBuf);
            count = 0x12;
            dst = nameDest;
            goto copy_char2;
        count_more2:
            count--;
            if (count > 0)
                goto copy_char2;
            dst[-1] = 0;
            goto copy_done2;
        copy_char2:
            if ((signed char)(*dst++ = *src++) != 0)
                goto count_more2;
        copy_done2:
            formatGroupedInt(dataDest, 0x64, ((int (*)(int, int))getProfileAchievementCounterValue)(0, slotIndex));
            *flagDest = 1;
        }
        slotIndex++;
        nameDest += 0x12;
        dataDest += 0x64;
        flagDest++;
    } while (slotIndex < 4);
}

#pragma dont_inline reset
#pragma scheduling on
extern unsigned char gPlayerSlotInUseFlags;
int disableActiveWindowGroup(int);
int setActiveWindowMenuIndex(void);
/* Menu callback: hide the window group (slot + 1) of every player slot whose
 * gPlayerSlotInUseFlags byte is clear, then point the active window's menu index
 * at the current ident slot (getCurrentIdentSlot leaves it in the argument
 * register that setActiveWindowMenuIndex reads). */
void updatePlayerSlotGroups(void) {
    unsigned char *flag = &gPlayerSlotInUseFlags;
    int slot = 0;
    do {
        if (*flag == 0)
            disableActiveWindowGroup(slot + 1);
        slot++;
        flag++;
    } while (slot < 4);
    getCurrentIdentSlot();
    setActiveWindowMenuIndex();
}

#pragma scheduling invalid_target
#pragma dont_inline on
int runIdentSlotSelectDialog(void *out, void *arg1, int arg2)
{
    int ret;
  typedef struct 
  {
    int v[5];
  } Hdr;
  typedef struct 
  {
    int l;
    int t;
    int v;
    int f;
    int i;
  } Ent;
  typedef struct 
  {
    Hdr h;
    Ent e[17];
  } Frame;
  Frame fr;
  char *base = sModuleStateBlock_804989E8;
  char *temp_r11;
  char *temp_r10 = base - (-0xB8);
  int temp_r3;
  int *args = (int *) (&fr);
  args[22] = (int) arg1;
  args[37] = (int) arg1;
  args[8] = 0;
  args[9] = 0;
  args[7] = (int) ((char *) (&updatePlayerSlotGroups));
  args[5] = (int) sEmptyLabel;
  args[6] = 8;
  args[10] = (int) lbl_8055C01C;
  args[13] = 0;
  args[11] = 3;
  args[14] = 0;
  args[12] = (int) (base + 0x70);
  args[16] = 3;
  args[15] = (int) lbl_8055C06C;
  args[17] = (int) (base - (-0xB8));
  args[18] = 0;
  args[19] = 0;
  args[21] = 0;
  args[20] = (int) lbl_8055C01C;
  args[23] = 0;
  args[24] = 0;
  args[26] = 3;
  args[25] = (int) lbl_8055C02C;
  args[27] = (int) ((base + 0x70) + 0x12);
  args[28] = 0;
  args[29] = 0;
  args[32] = (int) ((base - (-0xB8)) + 0x64);
  args[30] = (int) lbl_8055C074;
  args[31] = 3;
  args[33] = 0;
  args[34] = 0;
  args[36] = 0;
  args[35] = (int) lbl_8055C02C;
  args[38] = 1;
  args[39] = 0;
  args[41] = 3;
  args[40] = (int) lbl_8055C03C;
  args[42] = (int) ((base + 0x70) + 0x24);
  args[43] = 0;
  args[44] = 0;
  args[45] = (int) lbl_8055C07C;
  args[47] = (int) ((base - (-0xB8)) + 0xC8);
  args[55] = (int) lbl_8055C04C;
  args[50] = (int) lbl_8055C03C;
  args[46] = 3;
  args[48] = 0;
  args[51] = 0;
  args[49] = 0;
  args[52] = (int) arg1;
  args[53] = 2;
  args[54] = 0;
  args[56] = 3;
  args[57] = (int) ((base + 0x70) + 0x36);
  args[58] = 0;
  args[59] = 0;
  args[61] = 3;
  args[63] = 0;
  args[62] = (int) (temp_r10 + 0x12C);
  args[60] = (int) lbl_8055C084;
  args[64] = 0;
  args[66] = 0;
  args[65] = (int) lbl_8055C04C;
  args[67] = (int) arg1;
  args[69] = 0;
  args[71] = 0;
  args[68] = 3;
  args[70] = (int) lbl_8055C05C;
  args[72] = 0;
  args[73] = 4;
  args[74] = 0;
  args[75] = (int) lbl_8055C064;
  args[77] = 0;
  args[76] = 0;
  args[78] = 5;
  args[79] = 0;
  args[80] = (int) sEmptyItemLabel;
  args[82] = 0;
  args[81] = 6;
  args[83] = -1;
  args[84] = 0x1B;
  args[85] = *((int *) (base + 0));
  args[86] = *((int *) (base + 4));
  args[87] = *((int *) (base + 8));
  args[88] = *((int *) (base + 0xC));
  args[89] = *((int *) (base + 0x10));
  args[0] = *((int *) (((char *) lbl_802FA54C) + 0));
  args[2] = *((int *) (((char *) lbl_802FA54C) + 8));
  args[3] = *((int *) (((char *) lbl_802FA54C) + 0xC));
  args[4] = *((int *) (((char *) lbl_802FA54C) + 0x10));
  args[1] = (int) (&args[5]);
  initPlayerSlotNames(arg2);
  temp_r3 = runDescriptorUiFlow(&args[0], -0x3E7, -0x3E7, 1);
  if (temp_r3 == (-1))
  {
    return 0;
  }
  if (out != 0) {
        if (1)
        {
        }
        *((int *) out) = temp_r3;
        ret = 1;
    } else {
        ret = 1;
    }
    return ret;
}
extern char sOverwriteProfileQuestion[];
extern char sCreateProfileTitle[];
/* Confirmation callback for the new-profile slot dialog (passed to
 * pickNewProfileSlot's slot-select runner): return 1 and skip the prompt when
 * the chosen IdentInfo slot is empty, otherwise show the "Create Profile" /
 * "Do you really want overwrite this profile?" confirm box and return its
 * Yes/No result. */
#pragma push
#pragma opt_propagation off
int confirmProfileOverwrite(void) {
    void *overwritePrompt;
    void *createProfileTitle;
    if (((int (*)(void))isIdentSlotEmpty)() != 0)
        return 1;
    overwritePrompt = sOverwriteProfileQuestion;
    createProfileTitle = sCreateProfileTitle;
    return ((int (*)(void *, void *, int))showConfirmBox)(createProfileTitle, overwritePrompt, 0);
}
#pragma pop
/* "New profile" action: run the slot-select dialog with the overwrite prompt (confirmProfileOverwrite) and store the chosen slot in *selectedSlot (0 = cancelled). */ int pickNewProfileSlot(int *selectedSlot) {
    /* "New profile" action of the player-select menu: run the slot-select
     * dialog with the overwrite-confirmation prompt (confirmProfileOverwrite, "Do you
     * really want overwrite this profile?") and store the chosen slot in
     * *selectedSlot (0 = cancelled). */
    runIdentSlotSelectDialog(selectedSlot, confirmProfileOverwrite, 1);
}
#pragma pop
/* Open the save-slot select dialog (no confirmation callback) for the "Use existing profile" action and write the chosen slot to *selectedSlot (0 = cancelled). */
int selectSaveSlotForExistingProfile(int *selectedSlot) {
    runIdentSlotSelectDialog(selectedSlot, 0, 0);
}

// Set the gProfileDialogOpen flag, then invoke the runProfileSelectMenu menu dialog (its result becomes the tail-call return).
/* Open the profile-select dialog: raise gProfileDialogOpen, then run the profile-select menu and return its result as a tail call. */ void runProfileSelectDialog(void) {
    gProfileDialogOpen = 1;
    runProfileSelectMenu();
}

// Keep pickNewProfileSlot as a call; inlining it substitutes runIdentSlotSelectDialog and changes the target sequence.
#pragma dont_inline on
/* "New profile" action of the player-select menu (runAttractMenu, code -1): ask
 * which slot to use (pickNewProfileSlot confirms first if the slot already holds a
 * profile), make that slot the current identity, reset the save blocks registered
 * for it, name it after the slot's default name and write the memory-card save. */
void createNewProfile(void) {
    int slot;

    if (pickNewProfileSlot(&slot) != 0) {
        selectIdentSlot(slot);
        clearIdentSlots();
        nameCurrentIdentSlot(getIdentName(slot));
        if (nandDeviceIsPresent() != 0)
            saveGameNow();
    }
}
#pragma dont_inline reset
/* "Use existing profile" action: show the save-slot select dialog and, if the player chose a slot, make that ident slot the current identity. */ void useExistingProfile(void) {
    /* "Use existing profile": ask which slot to use, then make that slot the current identity. */
    int selectedSlot;
    if (((int (*)(int *))selectSaveSlotForExistingProfile)(&selectedSlot) != 0) selectIdentSlot(selectedSlot);
}

extern double lbl_80563938;
int fontGlyphHeight(int);
#pragma scheduling invalid_target
/* Set the widget's horizontal text scale to its box height divided by its font's glyph height. */ void updateMessageWidgetScale(void *widget) {
    /* Computes and stores a scale ratio at +0x40 from the count at +0x10 and the size from the object at +0x34. */
    int glyphHeight = fontGlyphHeight(*(int *)((char *)widget + 0x34));
    int height = *(int *)((char *)widget + 0x10);
    *(float *)((char *)widget + 0x40) = (float)height / (float)glyphHeight;
}
#pragma scheduling on
/* One on-screen message widget, drawn by drawMessageWidget.
 * Its screen position is turned into overlay coordinates (origin at the
 * screen centre) by screenToCentered; height is the text box height and the
 * numerator of the horizontal scale updateMessageWidgetScale works out for the font. */
struct MessageWidget {
    int pad0;
    int screenX;           /* raw screen position, from the UI layout */
    int screenY;
    int padC;
    int height;            /* box height, in pixels */
    int pad14;
    char text[0x14];       /* short text drawn at the origin */
    char *message;         /* message the bar and cursor run along */
    int shown;             /* characters of message revealed so far */
    int font;              /* font handle, see getTextWidth */
    unsigned int color;    /* text colour, picked again every frame */
    int unk3C;             /* draw style, passed on to drawTextLine */
    float scale;           /* horizontal text scale (height / font width) */
    float extra;           /* extra spacing handed to the width measure */
    unsigned char full;    /* whole message shown: white text, no bar */
};

/* Handle a message-widget control code: 0x6f reveals one more character of the
 * message (up to its full length), 0x20 rewinds one character (never below zero);
 * both set the widget's "active" byte at +0x48. Returns 1 if the code was handled. */
int handleMessageControlCode(struct MessageWidget *widget, int code) {
    int len;
    int count;
    switch (code) {
    case 0x6f:
        len = (int)strlen(widget->message);
        count = widget->shown + 1;
        if (len < count)
            count = len;
        widget->shown = count;
        widget->full = 1;
        break;
    case 0x20:
        widget->full = 1;
        count = widget->shown - 1;
        widget->shown = count & ~(count >> 31);
        break;
    default:
        return 0;
    }
    return 1;
}

#pragma scheduling invalid_target
/* Draws one message widget: its text at the widget's position, a bar along the
 * whole message and a cursor after the characters revealed so far. */
void drawMessageWidget(struct MessageWidget *widget) {
    float x, y;
    char buf[0x18];
    int count;
    int height;
    float textWidth;
    float barWidth;
    float cursorX;
    float drawX, drawY;
    screenToCentered(&x, &y, widget->screenX, widget->screenY);
    if (widget->full != 0) {
        widget->color = -1;
    } else {
        height = widget->height;
        widget->color = 0xFF000000;
        textWidth = getTextWidth(widget->font, widget->message, widget->extra);
        barWidth = widget->scale * textWidth;
        drawSolidRect((void *)-1, x, y, x + barWidth, y - (float)height, lbl_80563940);
    }
    drawY = y;
    drawX = x;
    drawTextLine(widget->text, widget->font, widget->color, widget->unk3C, drawX, drawY, widget->scale, lbl_80563930, widget->extra);
    count = widget->shown;
    sprintf(buf, &lbl_8055C08C, count, count, widget->message); /* "%*.*s" */
    textWidth = getTextWidth(widget->font, buf, widget->extra);
    cursorX = x + widget->scale * textWidth;
    drawSolidRect((void *)-0x2FC1, cursorX - lbl_80563930, y, lbl_80563930 + cursorX, y - (float)widget->height, lbl_80563940);
}
#pragma scheduling on
extern float lbl_80563948, lbl_80563944, fTextPad;
extern char strBackspace;
extern char msgKeyShiftLower[], msgKeyShiftUpper[];
/* On-screen keyboard widget: the shift flag and the 10-byte key label live at
 * +0x6C, the font handle at +0x78, the text scale and its extra spacing at
 * +0x84/+0x88; keyboardRefreshText recomputes the scale from the measured
 * width of "BS" and the font's glyph height. */
struct KeyboardWidget {
    int pad0;
    int pad4;
    int pad8;
    int countWidth;          /* +0xC: measured width, divided by 10 */
    int height;              /* +0x10: box height */
    char pad14[0x6C - 0x14];
    char shiftUpper;         /* +0x6C: set to 1 when refreshing */
    char keyText[10];        /* +0x6D: localized key label, NUL-terminated */
    char pad77;              /* +0x77 */
    int font;                /* +0x78: font handle, see getTextWidth */
    char pad7C[8];           /* +0x7C */
    float scale;             /* +0x84: text scale, min of the two measures */
    float extra;             /* +0x88: extra spacing for the width measure */
};
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
void keyboardRefreshText(struct KeyboardWidget *kb) {
    /* On-screen keyboard: recompute the text scale at +0x84 from the measured
       width of "BS" and the font's glyph height, then reset SHIFT to uppercase
       and copy its localized label into the 10-byte buffer at +0x6D. */
    extern float fTextPad;
    extern char strBackspace;
    extern char msgKeyShiftLower[], msgKeyShiftUpper[];
    extern int fontGlyphHeight(int);
    extern int __cntlzw(unsigned int);

    float countScale;
    float heightTerm;
    float scale;
    float heightScaled;
    float fontHeightF;
    register float quarter = 0.25f;
    int fontHeight;
    int shiftUpper;
    int count;
    char *dst;
    const char *src;

    countScale = (float)kb->countWidth / 10.0f;
    heightTerm = (float)kb->height * quarter;

    countScale = (countScale - fTextPad) /
          (kb->scale *
           ((float (*)(int, const char *, float, float))getTextWidth)(
               kb->font, &strBackspace, kb->extra, quarter));

    fontHeight = fontGlyphHeight(kb->font);
    heightScaled = heightTerm - fTextPad;
    fontHeightF = (float)fontHeight;
    scale = heightScaled / fontHeightF;

    scale = (scale < countScale) ? scale : countScale;

    kb->scale = scale;
    src = msgKeyShiftLower;
    shiftUpper = (unsigned int)__cntlzw(0) >> 5; /* the constant 1, as matched */
    kb->shiftUpper = shiftUpper;
    if (shiftUpper) {
        src = msgKeyShiftUpper;
    }
    src = (const char *)getLocalizedText(src);

    count = 10;
    dst = kb->keyText;
    goto copy_char;
count_more:
    count--;
    if (count > 0)
        goto copy_char;
    dst[-1] = 0;
    goto copy_done;
copy_char:
    if ((signed char)(*dst++ = *src++) != 0)
        goto count_more;
copy_done:
    ;
}
#pragma pop
extern char lbl_80343F00[];
extern void *memset(void *, int, unsigned int);
extern void *memmove(void *, const void *, unsigned int);
extern int __cntlzw(unsigned int);
#pragma push
#pragma cplusplus on
extern "C" int handleNameEntryGridInput(void *arg0, int arg1) {
    char *base = lbl_80343F00;

    switch (arg1) {
    case 0x113: {
        char *text;
        int count;
        char *dst;
        bool on = !*(bool *)((char *)arg0 + 0x6C);
        *(bool *)((char *)arg0 + 0x6C) = on;
        text = base + 0x38;
        if (on)
            text = base + 0x20;
        text = (char *)getLocalizedText(text);
        dst = (char *)arg0 + 0x6D;
        count = 0xA;
        while ((*dst++ = *text++) != 0) {
            if (--count <= 0) {
                dst[-1] = 0;
                break;
            }
        }
        goto handled;
    }
    case 0x126:
        *(int *)((char *)arg0 + 0x68) = (*(int *)((char *)arg0 + 0x68) + 3) % 4;
        goto handled;
    case 0x128:
        *(int *)((char *)arg0 + 0x68) = (*(int *)((char *)arg0 + 0x68) + 1) % 4;
        goto handled;
    case 0x125:
        *(int *)((char *)arg0 + 0x64) = (*(int *)((char *)arg0 + 0x64) + 9) % 10;
        goto handled;
    case 0x127:
        *(int *)((char *)arg0 + 0x64) = (*(int *)((char *)arg0 + 0x64) + 1) % 10;
        goto handled;
    case 0xD: {
        char *table;
        int column;
        int row = *(int *)((char *)arg0 + 0x64);
        int i;
        int length;
        if (row == 9 && *(int *)((char *)arg0 + 0x68) == 3)
            return 0;
        if (row == 8 && *(int *)((char *)arg0 + 0x68) == 3) {
            i = *(int *)((char *)arg0 + 0x48);
            if (i != 0) {
                length = strlen(*(char **)((char *)arg0 + 0x44));
                if (length != 0) {
                    for (; i <= length; ++i)
                        ((char **)((char *)arg0 + 0x44))[0][i - 1] = ((char **)((char *)arg0 + 0x44))[0][i];
                    *(int *)((char *)arg0 + 0x48) = *(int *)((char *)arg0 + 0x48) - 1;
                    ((char **)((char *)arg0 + 0x44))[0][length - 1] = 0;
                    *(unsigned char *)((char *)arg0 + 0x60) = 1;
                }
            }
        } else {
            char value;
            column = *(int *)((char *)arg0 + 0x68);
            table = base + 0x248;
            if (*(unsigned char *)((char *)arg0 + 0x6C) != 0)
                table = base + 0x220;
            value = (signed char)table[column * 10 + row];
            if (*(unsigned char *)((char *)arg0 + 0x60) == 0) {
                memset(*(char **)((char *)arg0 + 0x44), 0, 0x11);
                *(int *)((char *)arg0 + 0x48) = 0;
            }
            length = strlen(*(char **)((char *)arg0 + 0x44));
            if (length != 0x10) {
                while (length > *(int *)((char *)arg0 + 0x48)) {
                    ((char **)((char *)arg0 + 0x44))[0][length] = ((char **)((char *)arg0 + 0x44))[0][length - 1];
                    --length;
                }
                ((char **)((char *)arg0 + 0x44))[0][*(int *)((char *)arg0 + 0x48)] = value;
                *(unsigned char *)((char *)arg0 + 0x60) = 1;
                *(int *)((char *)arg0 + 0x48) = *(int *)((char *)arg0 + 0x48) + 1;
            }
        }
        goto handled;
    }
    default:
        return 0;
    }
handled:
    return 1;
}
#pragma pop
extern void drawTextStyled(void *, const char *, float, float, ...);
extern float lbl_80563940, lbl_80563944, lbl_80563948, lbl_80563950, lbl_80563954;
extern double lbl_80563938;
extern signed char lbl_80344120[], lbl_80344148[];
extern char lbl_8055C098[1], lbl_8055C0A0[1], lbl_8055C0A8[1];
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void drawNameEntryGridKeypad(void *arg0)
{
  float x;
  float y;
  float dy;
  float dx;
  float e;
  float cx;
  float cy;
  int row;
  int col;
  int base;
  int w;
  int col0;
  unsigned char h;
  unsigned long row0;
  screenToCentered(&x, &y, *((int *) (((char *) arg0) + 4)), *((int *) (((char *) arg0) + 8)));
  w = *((int *) (((char *) arg0) + 0xC));
  col0 = *((int *) (((char *) arg0) + 0x64));
  h = *((int *) (((char *) arg0) + 0x10));
  row0 = *((int *) (((char *) arg0) + 0x68));
  dx = ((float) w) / lbl_80563948;
  cx = x + (dx * ((float) (col0 + 1)));
  dy = (float) h;
  dy = dy * lbl_80563944;
  cy = y - (dy * ((float) (row0 + 1)));
  e = lbl_80563950;
  drawSolidRect((void *) 0xFFAF7F00, cx, cy, cx + dx, (0, cy - e), lbl_80563940);
  drawSolidRect((void *) 0xFFAF7F00, cx, cy - dy, cx + dx, e + (cy - dy), lbl_80563940);
  drawSolidRect((void *) 0xFFAF7F00, cx, cy, cx + e, cy - dy, lbl_80563940);
  drawSolidRect((void *) 0xFFAF7F00, cx + dx, cy, (cx + dx) - e, cy - dy, lbl_80563940);
  y -= dy * lbl_80563954;
  x += dx * lbl_80563954;
  for (row = 0, base = 0; row < 4; row++, base += 10, y -= dy)
  {
    for (col = 0; col < 10; col++, x += dx)
    {
      if ((row == 3) && (col == 9))
      {
        drawTextStyled(((char *) arg0) + 0x78, lbl_8055C098, x, y, 1);
      }
      else
        if ((row == 3) && (col == 8))
      {
        drawTextStyled(((char *) arg0) + 0x78, lbl_8055C0A0, x, y, 1);
      }
      else
      {
        signed char *letters = (*((unsigned char *) (((char *) arg0) + 0x6C))) ? (lbl_80344120) : (lbl_80344148);
        drawTextStyled(((char *) arg0) + 0x78, lbl_8055C0A8, x, y, 1, letters[base + col]);
      }
    }

  }

}
#pragma pop

