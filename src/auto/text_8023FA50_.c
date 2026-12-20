// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_80342278[];
typedef struct { unsigned int w[5]; } W5;
extern unsigned int lbl_802FA2E8[];
extern unsigned int lbl_804987F8[];
__declspec(section ".sdata") extern char sUnderscore[];
__declspec(section ".sdata") extern char lbl_8055BD40[];
__declspec(section ".sdata") extern char sEmptyLabel[];
__declspec(section ".sdata") extern char dbgEmptyLabel[];
__declspec(section ".sdata") extern char sEmptyItemLabel[];
__declspec(section ".sdata") extern char sBlankName[];
extern void gameStrcat(void *);
extern void *operatorNew(int, void *);
extern void *initMenuList(void *, char *, int);
extern void stringListInit(void *, int, int);
extern void stringListAppend(void *, void *, int);
extern void stringListDestroy(void *, int);
extern int runDescriptorUiFlow(void *, int, int, int);
extern void refreshWirelessWarningCallback(void);
extern void uiAnimeScriptGetSetValue(void);
extern int hideActiveWindowGroup(int);
extern int showActiveWindowGroup(int);
extern int warnIfWirelessController(void);

/* The active UI window's group visibility helpers, and the wireless-controller
 * warning check (shows a warning when a Wiimote is detected). */
#define UIWindow_HideGroup          hideActiveWindowGroup
#define UIWindow_ShowGroup          showActiveWindowGroup
#define checkAndShowWirelessWarning warnIfWirelessController

/* UI groups toggled around the wireless warning. */
#define UI_GROUP_MAIN_MENU 0xC
#define UI_GROUP_WARNING   0x1F
extern int menuListGetEdited(int);
extern int gNameListMenu;
#pragma scheduling invalid_target
/* Reports the name-entry dialog's value as changed (-2) when its MenuList (gNameListMenu) was edited; returns 1 then, else 0. */ int checkNameListEdited(int *status) {
    /* If gNameListMenu indicates an unavailable/invalid state (menuListGetEdited),
       set *outStatus to -2 and return 1; otherwise return 0. */
    if (menuListGetEdited(gNameListMenu) != 0) {
        *status = -2;
        return 1;
    }
    return 0;
}
#pragma scheduling on
/* Menu callback: hide the main menu, raise the wireless-controller warning,
 * then hide the warning group and restore the main menu. */
/* Menu callback: hide the main menu, raise the wireless-controller warning, then hide the warning group and restore the main menu. */ void refreshWirelessWarningCallback(void) {
    UIWindow_HideGroup(UI_GROUP_MAIN_MENU);
    checkAndShowWirelessWarning();
    UIWindow_HideGroup(UI_GROUP_WARNING);
    UIWindow_ShowGroup(UI_GROUP_MAIN_MENU);
}

int showNameEnterDialog(char *arg0, int arg1) {
    #pragma use_lmw_stmw off
    struct Header {
        int v[5];
    };
    struct MenuEntry {
        void *label;
        int type;
        void *value;
        int flags;
        int id;
    };
    struct Menu {
        struct MenuEntry entries[6];
        struct Header footer;
    };
    struct Menu menu;
    char buf[0x14];
    struct Header header;
    void *obj;
    int r;
    int i;
    char *s = lbl_80342278;

    ((void (*)(char *, char *))gameStrcat)(arg0, sUnderscore);
    obj = operatorNew(0x38, s + 0x10);
    if (obj != 0) {
        obj = initMenuList(obj, arg0, arg1);
    }
    *(void **)&gNameListMenu = obj;
    stringListInit(buf, 10, 0x20);
    i = 0;
    do {
        stringListAppend(buf, s + 0x20, 0);
        i++;
    } while (i < 10);
    menu.entries[0].type = 8;
    menu.entries[0].label = &sEmptyLabel;
    menu.entries[0].value = (void *)refreshWirelessWarningCallback;
    menu.entries[0].flags = 0;
    menu.entries[0].id = 0;
    menu.entries[1].type = 3;
    menu.entries[1].label = &lbl_8055BD40;
    menu.entries[1].value = &sBlankName;
    menu.entries[1].flags = 4;
    menu.entries[1].id = 0;
    menu.entries[2].type = 5;
    menu.entries[2].label = s + 0x2c;
    menu.entries[2].value = (void *)gNameListMenu;
    menu.entries[2].flags = 0;
    menu.entries[2].id = 0;
    menu.entries[3].type = 10;
    menu.entries[3].label = s + 0x38;
    menu.entries[3].value = buf;
    menu.entries[3].flags = 0;
    menu.entries[3].id = 0;
    menu.entries[4].type = 8;
    menu.entries[4].label = &dbgEmptyLabel;
    menu.entries[4].value = (void *)uiAnimeScriptGetSetValue;
    menu.entries[4].flags = 2;
    menu.entries[4].id = 0;
    menu.entries[5].type = 6;
    menu.entries[5].label = &sEmptyItemLabel;
    menu.entries[5].value = 0;
    menu.entries[5].flags = -1;
    menu.entries[5].id = 0x1b;
    menu.footer.v[0] = lbl_804987F8[0];
    menu.footer.v[1] = lbl_804987F8[1];
    menu.footer.v[2] = lbl_804987F8[2];
    menu.footer.v[3] = lbl_804987F8[3];
    menu.footer.v[4] = lbl_804987F8[4];
    header = *(struct Header *)lbl_802FA2E8;
    header.v[1] = (int)&menu;
    r = runDescriptorUiFlow(header.v, -999, -999, 1) != -1;
    if (*(void **)&gNameListMenu != 0) {
        void *o = *(void **)&gNameListMenu;
        (*(void (**)(void *, int))(*(char **)o + 8))(o, 1);
    }
    *(void **)&gNameListMenu = 0;
    stringListDestroy(buf, -1);
    return r;
}

extern char *getIdentName(int);
extern void setIdentName(char *, int);
extern int showNameEnterDialog(char *, int);
extern char *strcpy(char *, const char *);
extern char *strstr(const char *, const char *);
extern int strcmp(const char *, const char *);
__declspec(section ".sdata") extern char sBlankName[];
__declspec(section ".sdata") extern char sPlayerNamePrefix[];
__declspec(section ".sdata") extern char sGuestName[];
__declspec(section ".sdata") extern char sDriverNamePrefix[];
/* Sanitize a player/driver name for the given slot: copy the current name
 * (getIdentName), replace it with an empty string (sBlankName) if it contains
 * "Player-", "Guest", or "Driver-" (sPlayerNamePrefix/50/58), then if validation
 * (showNameEnterDialog, 0x13) passes and the name changed to a non-empty value, apply it
 * back with setIdentName. */
/* Sanitize a driver slot name: blank defaults (Player-/Guest/Driver-), prompt the name-enter dialog, and store the new name if it changed and is non-empty. */ void sanitizeIdentName(int slot) {
    char name[0x20];

    strcpy(name, getIdentName(slot));
    if (strstr(name, sPlayerNamePrefix) != 0 ||
        strstr(name, sGuestName) != 0 ||
        strstr(name, sDriverNamePrefix) != 0) {
        strcpy(name, sBlankName);
    }
    if (showNameEnterDialog(name, 0x13) != 0 &&
        strcmp(getIdentName(slot), name) != 0 &&
        strcmp(name, sBlankName) != 0) {
        setIdentName(name, slot);
    }
}

