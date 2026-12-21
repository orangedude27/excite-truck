// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
// DIAGNOSTIC: build probe.

typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
extern s32 LoadBoolOptionValue(s32, const u8 *, u8 *, u8 *);
extern const u8 forceFeedbackOptionKey[];
extern const u8 lbl_80346048[];
extern s32 activeMenuPage;
extern s32 gMenuPageMax;
extern f32 gUiGroupTimeoutSeconds;
extern s32 updateUiAnimationClock(s32);
extern f32 getActiveTimeSeconds(void);
extern s32 showActiveWindowGroup(s32);
extern s32 fn_80128668(void);
extern s32 getLocalizedText(const u8 *name); /* resource/text lookup by name */
extern void drawTextIntArgs(s32 style, s32 x, s32 y, s32 w, s32 h, s32 param5, s32 text, s32 index, s32 flags, f32 scale);
extern s32 releaseFontBlock(s32);
extern const u8 keyDecide[];
extern const u8 baseMenuWidgetVtable[];
extern f32 oneFloat;
/* Deleting-destructor helper: free the object with the mode-3 ring allocator when deleteFlag is set, then return it (also registered as a global-object destructor). */ s32 safeDeleteObject15(s32 object, s32 deleteFlag) {
    /* Free ptr via the mode-3 pool allocator when it is non-null and count is positive; return ptr unchanged. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Restart the timed UI group: store the current time as its start time, clear the expired flag, and hide window group 0x1D. */ void resetTimedUiGroup(void *controller) {
    /* Initialize this object's timer field at 0x18, clear the flag at 0x1C, and hide UI group 0x1D. */
    *(f32 *)((u8 *)controller + 0x18) = getActiveTimeSeconds();
    *((u8 *)controller + 0x1C) = 0;
    hideActiveWindowGroup(0x1D);
}

/* If the current time is before the stored start time or more than gUiGroupTimeoutSeconds
 * seconds after it, marks this object expired (+0x1C) and signals event 0x1D. */
/* Expiry tick of the timed UI-group controller: mark the group expired (+0x1C) once the start time at +0x18 is older than gUiGroupTimeoutSeconds, then show window group 0x1D while expired. */ void tickTimedUiGroup(void *controller) {
    f32 startTime;
    f32 now;
    now = getActiveTimeSeconds();
    startTime = *(f32 *)((u8 *)controller + 0x18);
    if ((now < startTime) || ((now - startTime) > gUiGroupTimeoutSeconds)) {
        *((u8 *)controller + 0x1C) = 1;
    }
    if (*((u8 *)controller + 0x1C) != 0) {
        showActiveWindowGroup(0x1D);
    }
}

/* Return nonzero while this timed object's flag at +0x1C is clear (it has not expired); tickTimedUiGroup sets that flag when the timer at +0x18 runs out. */
/* Return nonzero while this timed UI group's expired flag (+0x1C) is clear (it has not expired); tickTimedUiGroup sets that flag when the start time at +0x18 runs out. */ s32 isTimedUiGroupRunning(void *group) {
    return *((u8 *)group + 0x1C) == 0;
}

s32 previousMenuPage(void) {
    /* Decrement the menu page index, clamping at 0, then refresh the menu state. */
    s32 newPageIndex;
    newPageIndex = activeMenuPage - 1;
    activeMenuPage = newPageIndex;
    if (newPageIndex < 0) {
        activeMenuPage = 0;
    }
    updateUiAnimationClock(0);
    return 0;
}

/* Menu "next page" action: increment the menu page index, clamp it at gMenuPageMax, refresh the UI state, return 0. */ s32 advanceMenuPage(void) {
    /* Advances the menu page index by one, clamping it to the maximum, then refreshes menu state. */
#define menuPageIndex activeMenuPage
#define menuPageMax gMenuPageMax
#define Menu_RefreshState updateUiAnimationClock
    s32 page = menuPageIndex;
    s32 maxPage = menuPageMax;
    page++;
    menuPageIndex = page;
    if (page > maxPage) {
        menuPageIndex = maxPage;
    }
    Menu_RefreshState(0);
#undef menuPageIndex
#undef menuPageMax
#undef Menu_RefreshState
    return 0;
}

extern int isMenuOnLastPage(void);
/* Return 1 when the menu is on its last page (page index equals gMenuPageMax). */
int isMenuOnLastPage(void) {
    return activeMenuPage == gMenuPageMax;
}

typedef struct {
    s32 sp8; s32 *spC; s32 sp10; s32 sp14; s32 sp18; s32 *sp1C;
    u8 pad18[0x10];
    s32 sp30; s32 sp34; s32 *sp38;
    u8 pad34[0x10];
    s32 sp4C; s32 sp50; s32 sp54; s32 sp58; s32 sp5C;
    s8 sp60, sp61, sp62; u8 pad5B;
    s32 sp64; s32 *sp68; s32 *sp6C;
    u8 pad68[0x10];
    s32 sp80; s32 sp84; s32 sp88; u8 pad8C[8];
    s8 sp94, sp95, sp96; u8 pad8F;
    s32 sp98; s32 *sp9C; s32 *spA0; u8 padA4[0x10];
    s32 spB4; s32 spB8; s32 spBC; s32 spC0; s32 spC4;
    s8 spC8, spC9; u8 padCA[2]; f32 spCC; s32 *spD0; u8 padD4[0x10];
    s32 spE4; s32 spE8; s32 spEC; u8 padF0[8];
    s8 spF8, spF9; u8 padFA[2]; f32 spFC;
    s32 *sp100; s32 sp104; s32 **sp108; s32 sp10C; s32 sp110;
    s32 *sp114; s32 sp118; s32 **sp11C; s32 sp120; s32 sp124;
    s32 *sp128; s32 sp12C; s32 **sp130; s32 sp134; s32 sp138;
    s32 *sp13C; s32 sp140; s32 **sp144; s32 sp148; s32 sp14C;
    s32 *sp150; s32 sp154; s32 **sp158; s32 sp15C; s32 sp160;
    s32 sp164; s32 sp168; s32 *sp16C; s32 sp170; s32 sp174;
    s32 *sp178; s32 sp17C; s32 *sp180; s32 sp184; s32 sp188;
    s32 *sp18C; s32 sp190; s32 *sp194; s32 sp198; s32 sp19C;
    s32 *sp1A0; s32 sp1A4; s32 sp1A8; s32 sp1AC; s32 sp1B0;
    s32 sp1B4; s32 sp1B8; s32 sp1BC; s32 sp1C0; s32 sp1C4;
} Fn8026311CFrame;

void fn_8026311C(void) {
#pragma scheduling invalid_target
    extern s32 countConnectedPads(void);
    extern s32 setBoolOption(s32, const u8 *, u8, s32);
    extern void *createSoundObject(void *, s32);
    extern s32 runDescriptorUiFlow(s32 *, s32, s32, s32, s32, s32, s32, s32);
    extern void *loadFontTexture(void *);
    extern s32 Abend_Panic(void *, ...);
    extern void writeMemCardSaveImage(void);
    extern void centerControllerSteering(s32);
    extern s32 nandDeviceIsPresent(void);
    extern const u8 lbl_802FA6E8[];
    extern const u8 lbl_80345FD0[];
    extern const u8 lbl_803460B4[];
    extern const u8 decideOptionRowVtable[];
    extern const u8 lbl_80346248[];
    extern const u8 lbl_80346270[];
    extern const u8 controllerSpeakerOptionName[];
    extern const u8 controllerSpeakerSaveOptionName[];
    extern const u8 lbl_803462B8[];
    extern const u8 lbl_803462C8[];
    extern const u8 lbl_80498F40[];
    extern const u8 sEmptyItemLabel[];
    extern const u8 lbl_8055C444[];
    extern f32 lbl_80563BD0;
    Fn8026311CFrame s;
    char *v22, *v24, *v30, *v29b;
    char *base45;
    void *p;
    s32 i, r, k;

    base45 = (char *)lbl_80345FD0;
    s.spB4 = 0;
    s.spA0 = (s32 *)baseMenuWidgetVtable;
    s.spBC = 0;
    s.spC8 = 1;
    s.spC9 = 0;
    s.spB8 = (s32)loadFontTexture((void *)lbl_803462C8);
    s.spA0 = (s32 *)lbl_803460B4;
    s.spCC = lbl_80563BD0;
    s.spE4 = 0;
    s.spD0 = (s32 *)baseMenuWidgetVtable;
    s.spEC = 0;
    s.spF8 = 1;
    s.spF9 = 0;
    s.spE8 = (s32)loadFontTexture((void *)lbl_803462C8);
    s.spD0 = (s32 *)lbl_803460B4;
    s.spFC = lbl_80563BD0;
    s.sp4C = 0;
    s.sp38 = (s32 *)baseMenuWidgetVtable;
    s.sp54 = 0;
    s.sp60 = 1;
    s.sp61 = 0;
    s.sp50 = (s32)loadFontTexture((void *)lbl_803462C8);
    s.sp38 = (s32 *)lbl_80346048;
    s.sp62 = 0;
    s.sp64 = 0;
    p = createSoundObject((void *)lbl_80346270, 0);
    s.sp68 = (s32 *)p;
    if (p != 0) {
        f32 vf = oneFloat;
        if (vf != *(f32 *)((char *)p + 8)) {
            *((s8 *)p + 0x4D) = 1;
            *(f32 *)((char *)p + 8) = vf;
        }
    } else {
        Abend_Panic((void *)lbl_80346248);
    }

    s.sp80 = 0;
    s.sp6C = (s32 *)baseMenuWidgetVtable;
    s.sp88 = 0;
    s.sp94 = 1;
    s.sp95 = 0;
    s.sp84 = (s32)loadFontTexture((void *)lbl_803462C8);
    s.sp6C = (s32 *)lbl_80346048;
    s.sp96 = 0;
    s.sp98 = 0;
    p = createSoundObject((void *)lbl_80346270, 0);
    s.sp9C = (s32 *)p;
    if (p != 0) {
        f32 vf = oneFloat;
        if (vf != *(f32 *)((char *)p + 8)) {
            *((s8 *)p + 0x4D) = 1;
            *(f32 *)((char *)p + 8) = vf;
        }
    } else {
        Abend_Panic((void *)lbl_80346248);
    }

    v22 = (char *)&s.spA0;
    v24 = (char *)&s.sp38;
    i = 0;
    r = 0;
    do {
        *(s32 *)(v22 + 0x24) = i;
        *(s32 *)(v22 + 0x20) = r;
        ((void (*)(s32, s32, u8 *))LoadBoolOptionValue)(i + 8, (s32)&forceFeedbackOptionKey, (u8 *)(v22 + 0x28));
        *(s32 *)(v24 + 0x24) = i;
        *(s32 *)(v24 + 0x20) = r + 1;
        ((void (*)(s32, s32, u8 *))LoadBoolOptionValue)(i + 8, (s32)&controllerSpeakerOptionName, (u8 *)(v24 + 0x28));
        i += 1;
        *(s32 *)(v24 + 0x2C) |= 1 << *(s32 *)(v24 + 0x24);
        v22 += 0x30;
        r += 2;
        v24 += 0x34;
    } while (i < 2);

    s.sp1C = (s32 *)&decideOptionRowVtable;
    s.sp30 = 0;
    s.sp34 = 0;
    s.sp104 = 5;
    s.sp100 = (s32 *)(base45 + 0x10);
    v30 = (char *)&s.spA0;
    v29b = (char *)&s.sp38;
    s.sp114 = (s32 *)(base45 + 0x1C);
    s.sp10C = 0;
    s.sp108 = (s32 **)v30;
    s.sp110 = 0;
    s.sp118 = 5;
    s.sp11C = (s32 **)v29b;
    s.sp120 = 0;
    s.sp124 = 0;
    s.sp12C = 5;
    s.sp128 = (s32 *)(base45 + 0x28);
    s.sp130 = (s32 **)&s.spD0;
    s.sp134 = 0;
    s.sp138 = 0;
    s.sp140 = 5;
    s.sp13C = (s32 *)(base45 + 0x34);
    s.sp144 = (s32 **)&s.sp6C;
    s.sp148 = 0;
    s.sp14C = 0;
    s.sp154 = 5;
    s.sp150 = (s32 *)lbl_8055C444;
    s.sp158 = (s32 **)&s.sp1C;
    s.sp15C = 0;
    s.sp160 = 0;
    s.sp168 = 6;
    s.sp164 = (s32)sEmptyItemLabel;
    s.sp16C = (s32 *)&previousMenuPage;
    s.sp170 = 0;
    s.sp174 = 0x126;
    s.sp17C = 6;
    s.sp178 = (s32 *)sEmptyItemLabel;
    s.sp180 = (s32 *)&advanceMenuPage;
    s.sp184 = 0;
    s.sp188 = 0x128;
    s.sp190 = 6;
    s.sp18C = (s32 *)sEmptyItemLabel;
    s.sp194 = (s32 *)&isMenuOnLastPage;
    s.sp198 = -2;
    s.sp19C = 0xD;
    s.sp1A4 = 6;
    s.sp1A0 = (s32 *)sEmptyItemLabel;
    s.sp1A8 = 0;
    s.sp1AC = -1;

    s.spC = (s32 *)*(s32 **)((char *)lbl_802FA6E8 + 4);
    s.sp1B0 = 0x1B;
    s.sp1B4 = *(s32 *)((char *)lbl_80498F40 + 0);
    s.sp1B8 = *(s32 *)((char *)lbl_80498F40 + 4);
    s.sp1BC = *(s32 *)((char *)lbl_80498F40 + 8);
    s.sp1C0 = *(s32 *)((char *)lbl_80498F40 + 0xC);
    s.sp1C4 = *(s32 *)((char *)lbl_80498F40 + 0x10);
    s.sp8 = *(s32 *)((char *)lbl_802FA6E8 + 0);
    s.sp10 = *(s32 *)((char *)lbl_802FA6E8 + 8);
    s.sp14 = *(s32 *)((char *)lbl_802FA6E8 + 0xC);
    s.sp18 = *(s32 *)((char *)lbl_802FA6E8 + 0x10);
    s.spC = (s32 *)&s.sp100;

    r = runDescriptorUiFlow(&s.sp8, -0x3E7, -0x3E7, 1,
                    *(s32 *)((char *)lbl_802FA6E8 + 0x10),
                    *(s32 *)((char *)lbl_802FA6E8 + 0xC),
                    *(s32 *)((char *)lbl_802FA6E8 + 8),
                    *(s32 *)((char *)lbl_802FA6E8 + 0));
    switch (r) {
    case -2:
        k = 0;
        do {
            ((void (*)(s32, const u8 *, u8))setBoolOption)(
                *(s32 *)(v30 + 0x24) + 8, lbl_803462B8, *(u8 *)(v30 + 0x28));
            ((void (*)(s32, const u8 *, u8))setBoolOption)(
                *(s32 *)(v29b + 0x24) + 8, controllerSpeakerSaveOptionName, *(u8 *)(v29b + 0x28));
            k += 1;
            v30 += 0x30;
            v29b += 0x34;
        } while (k < 2);
        if (nandDeviceIsPresent() != 0) {
            writeMemCardSaveImage();
        }
        i = 0;
        while (i < countConnectedPads()) {
            centerControllerSteering(i);
            i += 1;
        }
        activeMenuPage = 0;
        break;
    case -1:
        activeMenuPage = 0;
        break;
    default:
        Abend_Panic((void *)(base45 + 0x40));
        break;
    }

    s.sp6C = (s32 *)lbl_80346048;
    if (s.sp9C != 0) {
        if (s.sp9C != 0) {
            ((void (**)(s32))(*(void **)s.sp9C))[2](1);
        }
    }
    s.sp6C = (s32 *)baseMenuWidgetVtable;
    releaseFontBlock(s.sp84);
    s.sp84 = 0;
    s.sp38 = (s32 *)lbl_80346048;
    if (s.sp68 != 0) {
        if (s.sp68 != 0) {
            ((void (**)(s32))(*(void **)s.sp68))[2](1);
        }
    }
    s.sp38 = (s32 *)baseMenuWidgetVtable;
    releaseFontBlock(s.sp50);
    s.spD0 = (s32 *)baseMenuWidgetVtable;
    s.sp50 = 0;
    releaseFontBlock(s.spE8);
    s.spE8 = 0;
    s.spA0 = (s32 *)baseMenuWidgetVtable;
    releaseFontBlock(s.spB8);
    s.spB8 = 0;
}

/* CodeWarrior deleting-destructor helper: free object via Mem_freeObject (fn_80128668)
   when deleteFlag > 0, then return object. */
/* Deleting-destructor helper: free the object with the ring allocator when deleteFlag is set, then return it. */ s32 safeDeleteObject14(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

#pragma cplusplus on
#pragma scheduling invalid_target
/* Deleting destructor of the controller-speaker-toggle menu widget (its vtable is
 * lbl_80346048): destroy the child widget at +0x30, then run the base menu-widget
 * destructor body (vtable baseMenuWidgetVtable: release the font block at +0x18 and clear
 * it), and free `self` when `shouldDelete` is set; return `self`. */
extern "C" void *destroySpeakerToggleWidget(void *self, s32 shouldDelete) {
    struct WidgetVTable {
        virtual void destroy(s32);
    };
    if (self != 0) {
        void *childWidget = *(void **)((char *)self + 0x30);
        *(void **)self = (void *)lbl_80346048;
        if (childWidget == 0)
            goto cleanup;
        if (childWidget == 0)
            goto cleanup;
        ((WidgetVTable *)childWidget)->destroy(1);
    cleanup:
        if (self != 0) {
            *(void **)self = (void *)baseMenuWidgetVtable;
            ((s32 (*)(s32, const u8 *))releaseFontBlock)(*(s32 *)((char *)self + 0x18), baseMenuWidgetVtable);
            *(s32 *)((char *)self + 0x18) = 0;
        }
        if (shouldDelete > 0)
            ((void (*)(void *))fn_80128668)(self);
    }
    return self;
}
#pragma scheduling on
#pragma cplusplus off
extern const u8 lbl_80346048[];
extern f32 millisecondsPerSecond;
extern f32 halfFloat;
extern f32 zeroPointZero;
extern s32 KERNEL_GetTimeMs(void);
extern s32 RjoySetRumbleLevel(s32, f32, f32);
/* Destroys this object: installs its vtable, releases the owned resource at +0x18,
 * clears it, and optionally deletes the object; returns this. */
/* Full deleting destructor of the base menu widget: re-install the base vtable, release and clear the owned font block at +0x18, optionally free the object, and return it (the duplicated null check mirrors the target's two branches). */ void *destroyBaseMenuWidget(void *this, s32 deleting) {
    if (this != 0) {
        if (this != 0) {
            *(const u8 **)this = baseMenuWidgetVtable;
            releaseFontBlock(*(s32 *)((u8 *)this + 0x18));
            *(s32 *)((u8 *)this + 0x18) = 0;
        }
        if (deleting > 0) ((s32 (*)(void *))fn_80128668)(this);
    }
    return this;
}

/* Destroying destructor: reset vtable, release owned resource at +0x18, and optionally delete. */
/* Deleting destructor of the base menu widget: re-install the base vtable, release and clear the owned font block at +0x18, free the object when deleting, return it. */ void *deleteBaseMenuWidget(void *self, s32 doDelete) {
    if (self != 0) {
        *(const u8 **)self = baseMenuWidgetVtable;
        releaseFontBlock(*(s32 *)((u8 *)self + 0x18));
        *(s32 *)((u8 *)self + 0x18) = 0;
        if (doDelete > 0) ((s32 (*)(void *))fn_80128668)(self);
    }
    return self;
}

/* Virtual slot 0x10 of the unified-control menu widget's vtable decideOptionRowVtable:
 * this widget overrides that method with a no-op, so it has an empty body. */
/* No-op virtual slot 0x10 of the DECIDE option row's vtable decideOptionRowVtable; the row gives this method an empty body. */ void decideOptionRowSlot0x10Stub(void) {}

/* Set the widget's +0x18 flag to 1 when the current menu page is the last page, else 0. */ void flagWidgetOnLastMenuPage(void *widget) {
#define menuPageIndex activeMenuPage
#define menuPageMax gMenuPageMax
    /* Sets this widget's flag at +0x18 to 1 when the current menu page is the last page, else 0. */
    if (menuPageIndex == menuPageMax)
        *(s32 *)((u8 *)widget + 0x18) = 1;
    else
        *(s32 *)((u8 *)widget + 0x18) = 0;
#undef menuPageIndex
#undef menuPageMax
}

#pragma push
#pragma scheduling invalid_target
/* Draws this options-menu row's caption: looks up the localized string
 * "UIOptions:DECIDE" by name and draws it with the text renderer (style 0x12)
 * at the row's rectangle (+0x04 x, +0x08 y, +0x0C/+0x10 size), page index +0x18. */
/* Draws this options-menu row's "UIOptions:DECIDE" caption via the text renderer (style 0x12) at the row's rectangle (+0x04..+0x10) with page index +0x18. */ void drawDecideOptionCaption(void *widget, s32 unused) {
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
    labelText = getLocalizedText(keyDecide);
    drawTextIntArgs(0x12, x, y, 0, height, width, labelText, *(s32 *)((char *)p + 0x18), 0, 1.0f);
}
#pragma pop
/* No-op virtual slot 0x64 of the menu-widget vtable baseMenuWidgetVtable: this widget
 * leaves this method as an empty stub. */
/* No-op virtual slot 0x64 of the menu-widget vtable baseMenuWidgetVtable; this widget leaves this method as an empty stub. */ void menuWidgetSlot0x64NoopStub(void) {}

/* Input codes the menu widgets handle: Windows virtual-key codes with a 0x100 base,
 * as in the other menu files (text_80243460_.c, text_80218E98.cpp). */
enum {
    MENU_KEY_LEFT = 0x125,
    MENU_KEY_UP = 0x126,
    MENU_KEY_RIGHT = 0x127,
    MENU_KEY_DOWN = 0x128
};

#pragma scheduling on
/* Options-menu item key handler: while the item is active (+0x29), LEFT sets the
 * option flag (+0x28) to 1 when it is clear and RIGHT clears it when set; UP and
 * all other keys are ignored. Always returns 0. */
s32 optionItemOnKey(void *item, s32 key) {
    if (*((u8 *)item + 0x29) == 0) goto done;
    if (key == MENU_KEY_UP) goto done;
    if (key < MENU_KEY_UP) {
        if (key < MENU_KEY_LEFT) goto done;
        goto set_flag;
    }
    if (key < MENU_KEY_DOWN) goto clear_flag;
    goto done;
set_flag:
    if (*((u8 *)item + 0x28) != 0) goto done;
    *((u8 *)item + 0x28) = 1;
    goto done;
clear_flag:
    if (*((u8 *)item + 0x28) == 0) goto done;
    *((u8 *)item + 0x28) = 0;
done:
    return 0;
}

/* Mirror the current menu page selection into a menu item's two flags: set the
 * s32 at +0x1C and the byte at +0x29 when the item's page id (+0x20) matches
 * activeMenuPage (the current page index), clear them otherwise. */
/* Mark a settings-menu item selected (highlight value at +0x1C, active byte at +0x29) while its page id (+0x20) is the active menu page. */ void updateItemActiveState(void *item) {
    s32 currentPage;
    currentPage = activeMenuPage;
    if (currentPage == *(s32 *)((u8 *)item + 0x20)) {
        *(s32 *)((u8 *)item + 0x1C) = 1;
        *((u8 *)item + 0x29) = 1;
    } else {
        *(s32 *)((u8 *)item + 0x1C) = 0;
        *((u8 *)item + 0x29) = 0;
    }
}

#pragma push
#pragma scheduling invalid_target
/* Initialize the "force_feedback" options-menu item: store its option handle and page id, then load the option's boolean value. */ s32 initForceFeedbackOptionItem(void *settingItem, s32 optionIndex) {
    /* Initialize this options-menu item for the "force_feedback" setting: store the
       handle at +0x24 and page id (index*2) at +0x20, then load the option's boolean
       value into +0x28. */
    *(s32 *)((u8 *)settingItem + 0x24) = optionIndex;
    *(s32 *)((u8 *)settingItem + 0x20) = optionIndex * 2;
    return LoadBoolOptionValue(optionIndex + 8, forceFeedbackOptionKey, (u8 *)settingItem + 0x28, (u8 *)settingItem);
}
#pragma pop
extern s32 setBoolOption(s32, const u8 *, u8, s32);
extern s32 LoadBoolOptionValue(s32, const u8 *, u8 *, u8 *);
extern const u8 lbl_803462B8[];
extern const u8 forceFeedbackOptionKey[];
extern const u8 controllerSpeakerOptionName[];
/* Writes this options-menu item's "force_feedback" bool back through setBoolOption (section index+8, value byte at +0x28, index). */ void saveForceFeedbackOption(void *item) {
    /* Write this setting's "force_feedback" option: section index + 8, its
     * current byte value at +0x28, and the index itself. */
    s32 index = *(s32 *)((u8 *)item + 0x24);
    setBoolOption(index + 8, lbl_803462B8, *((u8 *)item + 0x28), index);
}

extern double lbl_80563BE0;
/* D-pad input for an options-menu toggle item (enabled flag at +0x29):
 * up (0x125) latches the on-state at +0x28 and stamps the switch-on time
 * in seconds at +0x2C (ms / 1000); down (0x127) clears it; left (0x126)
 * does nothing. The dispatch runs twice, the second pass latching without
 * re-stamping the time. */
s32 handleToggleSwitchInput(void *item, s32 inputCode) {
    u8 *itemBytes = (u8 *)item;

    if (itemBytes[0x29] != 0) {
        switch (inputCode) {
        case 0x125:
            if (itemBytes[0x28] == 0) {
                itemBytes[0x28] = 1;
                *(f32 *)(itemBytes + 0x2C) = (f32)KERNEL_GetTimeMs() / millisecondsPerSecond;
            }
            break;
        case 0x126:
            break;
        case 0x127:
            if (itemBytes[0x28] != 0)
                itemBytes[0x28] = 0;
            break;
        }
    }

    if (itemBytes[0x29] != 0) {
        switch (inputCode) {
        case 0x125:
            if (itemBytes[0x28] == 0)
                itemBytes[0x28] = 1;
            break;
        case 0x126:
            break;
        case 0x127:
            if (itemBytes[0x28] != 0)
                itemBytes[0x28] = 0;
            break;
        }
    }

    return 0;
}

#pragma push
#pragma scheduling invalid_target
#pragma fp_contract on
void updateControllerSpeakerMenuItem(void *self) {
    /* Per-frame update of a controller/speaker option item: for the first 0.5s after
       the start time at +0x2C it drives the selected controller's rumble at full
       level (1.0), then silence (0.0); mirrors whether this item's page (id at +0x20)
       is the active menu page into the selected flags at +0x1C/+0x29. */
    f32 nowMs = (f32)KERNEL_GetTimeMs();
    f32 rumbleLevelA;
    f32 rumbleLevelB;
    s32 controllerIndex;

    if (nowMs / millisecondsPerSecond - *(f32 *)((u8 *)self + 0x2C) < halfFloat) {
        rumbleLevelA = oneFloat;
        rumbleLevelB = zeroPointZero;
        controllerIndex = *(s32 *)((u8 *)self + 0x24);
        ((s32 (*)(s32, f32, f32))RjoySetRumbleLevel)(controllerIndex, rumbleLevelA, rumbleLevelB);
    } else {
        ((s32 (*)(s32, f32, f32))RjoySetRumbleLevel)(
            *(s32 *)((u8 *)self + 0x24), zeroPointZero, zeroPointZero);
    }

    if (activeMenuPage == *(s32 *)((u8 *)self + 0x20)) {
        *(s32 *)((u8 *)self + 0x1C) = 1;
        *((u8 *)self + 0x29) = 1;
    } else {
        *(s32 *)((u8 *)self + 0x1C) = 0;
        *((u8 *)self + 0x29) = 0;
    }
}
#pragma pop
extern const u8 controllerSpeakerOptionName[];
#pragma push
#pragma scheduling invalid_target
/* Points a controller/speaker menu entry at controller `channel`: stores the channel at +0x24, its menu page id 2*channel+1 at +0x20, loads that controller's saved "controller_speaker" option into +0x28, and adds the channel to the enabled-channels bitmask at +0x2C. */ void selectControllerSpeakerChannel(void *item, s32 channel) {
    /* Stores controller/speaker selection index and updates related fields/bitmask. */
    s32 storedChannel;
    *(s32 *)((u8 *)item + 0x24) = channel;
    *(s32 *)((u8 *)item + 0x20) = (channel * 2) + 1;
    ((void (*)(s32, const u8 *, u8 *))LoadBoolOptionValue)(channel + 8, controllerSpeakerOptionName, (u8 *)item + 0x28);
    storedChannel = *(s32 *)((u8 *)item + 0x24);
    *(s32 *)((u8 *)item + 0x2C) |= 1 << storedChannel;
}
#pragma pop
extern const u8 controllerSpeakerSaveOptionName[];
/* Write this setting's "controller_speaker" bool option: section index + 8, the byte value at +0x28, and the index itself. */
void writeControllerSpeakerOption(void *setting) {
    s32 index = *(s32 *)((u8 *)setting + 0x24);
    setBoolOption(index + 8, controllerSpeakerSaveOptionName, *((u8 *)setting + 0x28), index);
}

#pragma scheduling invalid_target
/* Handles UI/state events 0x125-0x127 using flags at +0x28, +0x29, and +0x2A. */
/* D-pad input for the controller_speaker options toggle: up (0x125) latches +0x28 and sets the +0x2A pending-sync flag, down (0x127) clears +0x28; dispatch runs twice, second pass latches without re-setting the flag. */ s32 handleControllerSpeakerToggleInput(void *item, s32 inputCode) {
    u8 *itemBytes = (u8 *)item;

    if (itemBytes[0x29] != 0) {
        switch (inputCode) {
        case 0x125:
            if (itemBytes[0x28] == 0) {
                itemBytes[0x28] = 1;
                itemBytes[0x2A] = 1;
            }
            break;
        case 0x126:
            break;
        case 0x127:
            if (itemBytes[0x28] != 0) {
                itemBytes[0x28] = 0;
            }
            break;
        }
    }

    if (itemBytes[0x29] != 0) {
        switch (inputCode) {
        case 0x125:
            if (itemBytes[0x28] == 0) {
                itemBytes[0x28] = 1;
            }
            break;
        case 0x126:
            break;
        case 0x127:
            if (itemBytes[0x28] != 0) {
                itemBytes[0x28] = 0;
            }
            break;
        }
    }

    return 0;
}
#pragma scheduling on
/* Per-frame update of the controller/speaker toggle item: when its pending-sync
 * flag (+0x2A) is set, push the controller bitmask (+0x2C) into the child display
 * widget at +0x30 (value at +0x14, state bytes at +0x49/+0x4A/+0x4B) and clear the
 * flag; then mirror the active menu page (item page id at +0x20) into this item's
 * selected flags at +0x1C/+0x29. */
void updateControllerSpeakerMenuItemSelection(void *item) {
    if (*((u8 *)item + 0x2A) != 0) {
        void *display = *(void **)((u8 *)item + 0x30);
        *((u8 *)item + 0x2A) = 0;
        *(s32 *)((u8 *)display + 0x14) = *(s32 *)((u8 *)item + 0x2C);
        *((u8 *)display + 0x4F) = 1;
        display = *(void **)((u8 *)item + 0x30);
        *((u8 *)display + 0x49) = 1;
        *((u8 *)display + 0x4B) = 0;
        *((u8 *)display + 0x4A) = 0;
    }
    if (activeMenuPage == *(s32 *)((u8 *)item + 0x20)) {
        *(s32 *)((u8 *)item + 0x1C) = 1;
        *((u8 *)item + 0x29) = 1;
    } else {
        *(s32 *)((u8 *)item + 0x1C) = 0;
        *((u8 *)item + 0x29) = 0;
    }
}

/* No-op virtual slot 0x60 of the menu-widget vtables lbl_80346048 / baseMenuWidgetVtable:
 * those widgets leave this method as an empty stub. */
/* No-op virtual slot 0x64 of the menu-widget vtable baseMenuWidgetVtable; this widget leaves this method as an empty stub. */ void menuWidgetSlot0x60NoopStub(void) {}

/* No-op virtual slot 0x10 of the menu-widget vtables lbl_80346048 / baseMenuWidgetVtable:
 * those widgets leave this method as an empty stub. */
/* No-op virtual slot 0x64 of the menu-widget vtable baseMenuWidgetVtable; this widget leaves this method as an empty stub. */ void menuWidgetSlot0x10NoopStub(void) {}

extern const u8 lbl_80346310[], lbl_803462FC[], lbl_803462E8[], lbl_803462D4[];
#pragma push
#pragma scheduling invalid_target
void fn_80263D18(void *arg0, int arg_sp0)
{
  struct Object
  {
    int unk0;
    int field4;
    int field8;
    int fieldC;
    int field10;
    int unk14;
    int unk18;
    int field1C;
    int field20;
    int unk24;
    unsigned char field28;
    unsigned char field29;
  };
  struct Object *obj = (struct Object *) arg0;
  int var_r31;
  int var_r30;
  int a;
  int __repair_phase_a;
  int d;
  int c;
  int b;
  int __repair_phase_b;
  int __repair_phase_c;
  int __repair_phase_d;
  int e;
  int __repair_phase_e;
  if (obj->field29)
  {
    if (obj->field28)
    {
      var_r31 = 3; var_r30 = 0;
    }
    else
    {
      var_r31 = 0; var_r30 = 3;
    }
  }
  else
    if (obj->field28)
  {
    var_r31 = 2; var_r30 = 0;
  }
  else
  {
    var_r31 = 0; var_r30 = 2;
  }
  {
    int value = obj->field20;
    int sign = (int) (((unsigned int) value) >> 31);
    int low = value & 1;
    if (((low ^ sign) - sign) != 0)
    {
      c = obj->field8;
      b = obj->fieldC;
      a = obj->field10;
      d = obj->field4;
      e = ((int (*)(const u8 *)) getLocalizedText)(lbl_80346310);
      ((void (*)(s32, s32, s32, s32, s32, s32, s32, s32, s32, f32)) drawTextIntArgs)(0xC9, d, c, 0, b, a, e, obj->field1C, 0, 1.0f);
    }
    else
    {
      a = obj->field10;
      b = obj->fieldC;
      c = obj->field8;
      d = (0, obj->field4);
      e = ((int (*)(const u8 *)) getLocalizedText)(lbl_803462FC);
      ((void (*)(s32, s32, s32, s32, s32, s32, s32, s32, s32, f32)) drawTextIntArgs)(0xC9, d, c, 0, b, a, e, obj->field1C, 0, 1.0f);
    }
  }
  a = obj->field10;
  b = obj->fieldC;
  c = obj->field8;
  d = obj->field4;
  e = ((int (*)(const u8 *)) getLocalizedText)(lbl_803462E8);
  ((void (*)(s32, s32, s32, s32, s32, s32, s32, s32, s32, f32)) drawTextIntArgs)(0xCA, d + 0x159, c + 2, 0, b, a, e, var_r31, 0, 1.0f);
  __repair_phase_a = obj->field10; __repair_phase_b = obj->fieldC; __repair_phase_c = obj->field8; __repair_phase_d = obj->field4;
  __repair_phase_e = ((int (*)(const u8 *)) getLocalizedText)(lbl_803462D4);
  ((void (*)(s32, s32, s32, s32, s32, s32, s32, s32, s32, f32)) drawTextIntArgs)(0xCA, __repair_phase_d + 0x1BD, __repair_phase_c + 2, 0, __repair_phase_b, __repair_phase_a, __repair_phase_e, var_r30, 0, 1.0f);
}
#pragma pop
