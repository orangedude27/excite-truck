#include "include/MSL/stddef.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
extern float uiMenuZero;
extern void Abend_Log(const char *, ...);
struct Rec80216 { int w[12]; float f[3]; };
struct Pair80216 { unsigned int a, b; };
#define CPYREC80216(DD, SS, SF) \
    *(struct Pair80216 *)(DD) = *(struct Pair80216 *)(SS); \
    *((struct Pair80216 *)(DD) + 1) = *((struct Pair80216 *)(SS) + 1); \
    *((struct Pair80216 *)(DD) + 2) = *((struct Pair80216 *)(SS) + 2); \
    *((struct Pair80216 *)(DD) + 3) = *((struct Pair80216 *)(SS) + 3); \
    *((struct Pair80216 *)(DD) + 4) = *((struct Pair80216 *)(SS) + 4); \
    *((struct Pair80216 *)(DD) + 5) = *((struct Pair80216 *)(SS) + 5); \
    ((float *)(DD))[12] = (SF)[12]; \
    ((float *)(DD))[13] = (SF)[13]; \
    ((float *)(DD))[14] = (SF)[14];
struct UiRenderMatrix { int w[12]; };
extern int findWidgetIndex(void *, void *);
extern int markUiAnimeFlag(int);
#pragma cplusplus on
struct Fn8021734CEntry {
    virtual void m0();
    virtual void update();
};
/* A widget (menu item) of the UI menu groups in this file.  This ABI keeps two
   destructor slots ahead of the first declared method, so declared method N sits
   at vtable + 0x8 + N * 4. */
struct UiWidget {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual void OnSelected();   /* 0x34: became the group's current widget */
    virtual void OnDeselected(); /* 0x38: no longer the group's current widget */
    virtual void v13(int, int); virtual void v14(); /* 0x3C/0x40: other pointer handlers */
    virtual void v15(int, int); /* 0x44: pointer handler of UiGroup_PointerPress, at group-local (x, y) */
    virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22();
    virtual int TakesKey(int);   /* 0x64: does this widget take this key code (UiGroup_ProcessKey) */
    virtual int IsSelectable();  /* 0x68: the menu can be moved onto this widget */
    virtual void v25();
    virtual int HitTest(int, int); /* 0x70: is this group-local (x, y) on the widget */
    unsigned char gap0[0x16];
    unsigned char shown;   /* 0x1A: on state; updateWidgetFadeTimers flips it as the timers run out */
    unsigned char enabled; /* 0x1B: cleared while the group holds this widget's mask bit */
    unsigned char gap1[4];
    float offTimer;        /* 0x20: runs down while `shown` is clear */
    unsigned char gap2[8];
    void *parent;          /* 0x2C: the window/group this widget was added to (UIWindow_AddChild) */
    unsigned char gap3[0x208];
    int soundMask;         /* 0x238: sound-group bits (UIGroupIdToMask); dispatchUiGroupSound dispatches on it */
};

/* One entry of a menu group's selection list.  insertSortedPair appends a pair and
   qsorts the list by `key`, so the entries walk in the order the widgets are
   laid out; +0x498 of the group names the selected one by its key. */
struct UiMenuEntry {
    int key;          /* 0x0: sort key, and the id the group's selection holds */
    UiWidget *widget; /* 0x4: the widget this entry selects */
};

/* The UI menu group most of this file's functions take as their first argument
   (built by UiGroup_Init).  Widgets are added to the array at +0x30. */
struct UiMenuGroup {
    unsigned char gap0[0x30];
    void *widgets[1];  /* 0x30: widgetCount widget pointers */
    unsigned char gap1[0x3FC];
    int widgetCount;   /* 0x430 */
    unsigned char gap2[4];
    void (*afterUpdateCb)(void);      /* 0x438: run by updateUiGroupWidgetsAndNotify after updating every widget */
    void (*beforeWidgetsCb)(void);    /* 0x43C: run by exitUiGroup before its widget walk */
    void (*notifyCb)(void *, void *); /* 0x440: UiGroup_Notify calls it with two arguments */
    unsigned char gap3[4];
    void *hovered;     /* 0x448: widget the pointer is over (UiGroup_PointerMove) */
    void *pressed;     /* 0x44C: widget the pointer went down on (UiGroup_PointerDown) */
    void *current;     /* 0x450: the widget the menu is on (UiGroup_SetCurrentWidget) */
    int originX;       /* 0x454: where the group is drawn; pointer coords are relative to it */
    int originY;       /* 0x458 */
    unsigned char gap4[0x38];
    int entryCount;    /* 0x494: entries in the selection list below */
    int selectedKey;   /* 0x498: key of the selected entry, -1 for none (clearMenuGroupSelection) */
    unsigned char gap5[4];
    struct UiMenuEntry entries[1]; /* 0x4A0: entryCount (key, widget) pairs, sorted by key */
};

struct Fn8021832CObj {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21();
    virtual int Query();
};
struct VObj2 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void f28();
    virtual void q0(); virtual void q1(); virtual void q2(); virtual void q3(); virtual void q4();
    virtual void q5(); virtual void q6(); virtual void q7(); virtual void q8(); virtual void q9();
    virtual void q10(); virtual void q11(); virtual void q12(); virtual void q13(); virtual void q14();
    virtual void q15(); virtual void q16(); virtual void q17(); virtual void q18();
    virtual int f78();
};
#pragma cplusplus reset
// split_file divides it into the game's real files (file_status shows its range).

/* UI key-sound suppression.  UiGroup_ProcessKey clears it at the head of every key and
   the game's screens set it when they take the key themselves; while it is set
   playUiKeySound plays no UI key sound. */
extern char gUiKeySoundSuppressed;
/* Convert a sound-group id (bit index) into a single-bit mask: 1 << soundId,
 * or 0 for a negative id. Used as SoundIdToMask by the sound-manager helpers. */
/* Converts a sound-group id (bit index) to its single-bit mask; negative ids give 0. */ int UIGroupIdToMask(int soundId) {
    return soundId < 0 ? 0 : 1 << soundId;
}

#pragma dont_inline suppressUiKeySound
void suppressUiKeySound(void) {
    /* Flags that the current screen consumed this key, so playUiKeySound stays silent. */
    gUiKeySoundSuppressed = 1;
}

#pragma noinline
/* Clear the UI key-sound suppression flag (gUiKeySoundSuppressed) so key sounds play again. */
void clearUiKeySoundSuppression(void) {
    gUiKeySoundSuppressed = 0;
}

extern char sImgExtSuffix[];
extern char sDialogBgName[];
extern char lbl_8033D808[];
extern int isResourceRegistered(char *);
extern int gxGetImageArt(char *);
extern void *pushIdentityUIContext();
extern void uiContextRelease();
extern void gxCanvasCreateDefault(void *, int, int);
extern int stricmp(char *, char *);
extern char *strstr(char *, char *);
__declspec(section ".sdata") extern char sImgExtSuffix[];
__declspec(section ".sdata") extern char sDialogBgName[];
#pragma push
#pragma cplusplus on
/* Constructs a UI menu group: stores its draw origin and the caller's options, makes a
 * default 4x4 canvas at +0xC, loads the background art named by backgroundPath (an
 * ".img" path, or "none" to mark the group as having no background) into +0x8, clears
 * the 32 sound-group bits at +0x46D and the selection list, then copies the identity UI
 * render matrix (from the shared UI context pushed here and released at the end) into
 * all 31 widget states at +0x6A0.
 *   +0x430 widget count        +0x454/+0x458 origin x/y
 *   +0x45C arg4, +0x460 arg5, +0x490 arg6 keep the caller's values
 *   +0x438/+0x43C/+0x440 after-update, before-widgets and notify callbacks
 *   +0x448/+0x44C/+0x450 hovered, pressed and current widget
 *   +0x464/+0x468 sound-group masks, +0x46C their dirty flag */
extern "C" void *UiGroup_Init(void *arg0, char *backgroundPath, int originX, int originY, int arg4, int arg5, int arg6) {
    struct State { struct UiRenderMatrix m; float a, b, c; };
#pragma scheduling 603
    struct MenuLayout {
        unsigned char pad[0x6A0];
        struct State states[31];
    };
    char *group = (char *)arg0;
    struct MenuLayout *layout = (struct MenuLayout *)arg0;
    int index;
    struct State *identityMatrix;
    *(int *)(group + 0x454) = originX;
    *(int *)(group + 0x490) = arg6;
    *(int *)(group + 0x458) = originY;
    *(int *)(group + 0x45C) = arg4;
    *(int *)(group + 0x460) = arg5;
    *(char *)(group + 0x46C) = 1;
    *(int *)(group + 0x430) = 0;
    *(int *)(group + 0x434) = 0;
    *(int *)(group + 0x438) = 0;
    *(int *)(group + 0x43C) = 0;
    *(int *)(group + 0x440) = 0;
    *(int *)(group + 0x444) = 0;
    *(int *)(group + 0x448) = 0;
    *(int *)(group + 0x44C) = 0;
    *(int *)(group + 0x450) = 0;
    *(int *)(group + 0x468) = 0;
    *(int *)(group + 0x464) = 0;
    gxCanvasCreateDefault(group + 0xC, 4, 4);
    *(char *)(group + 0xDE4) = 0;
    *(int *)(group + 0) = 0;
    *(int *)(group + 4) = 0;
    *(int *)(group + 8) = 0;
    if (backgroundPath != (char *)0 && (signed char)*backgroundPath != 0) {
        if (strstr(backgroundPath, sImgExtSuffix /* ".img" */) != (char *)0) {
            if (isResourceRegistered(backgroundPath) != 0) {
                *(int *)(group + 8) = gxGetImageArt(backgroundPath);
            } else {
                Abend_Log(lbl_8033D808 /* "UI: missing background %s" */, backgroundPath);
            }
        } else if (stricmp(backgroundPath, sDialogBgName /* "none" */) == 0) {
            *(char *)(group + 0xDE4) = 1;
        }
    }
    for (index = 0; index < 32; index++) {
        group[0x46D + index] = 0;
    }
    *(int *)(group + 0x494) = 0;
    *(int *)(group + 0x498) = -1;
    identityMatrix = (struct State *)pushIdentityUIContext();
    for (index = 0; index < 31; index++) {
        layout->states[index] = *identityMatrix;
    }
    uiContextRelease();
    return arg0;
}
#pragma pop
extern void freeGxCanvas(void *);
extern void releaseStamp(void *);
extern void releaseResourceHandleRef(void *);
extern void releaseImageArt(void *);
extern void fn_80128668(void *);

#pragma cplusplus on
/* Destroy a UI group/window: virtual-delete its child object slots, free its canvas, stamp and resources, then optionally free the block itself. */ extern "C" void *destroyUiGroup(void *container, int shouldFree) {
    class Obj {
    public:
        virtual void v0(int);
    };
    char *slotPtr;
    int index;
    /* Destructor-like cleanup: walk child object slots at +0x30 (count at +0x430)
     * and virtual-delete non-null entries, release embedded/owned substructures,
     * then optionally free the container itself. */
    if (container != 0) {
        index = *(int *)((char *)container + 0x430) - 1;
        slotPtr = (char *)container + index * 4;
        while (index >= 0) {
            void *child = *(void **)(slotPtr + 0x30);
            if (child != 0) {
                ((Obj *)child)->v0(1);
            }
            slotPtr -= 4;
            index--;
        }
        freeGxCanvas((char *)container + 0xC);
        if (*(void **)container != 0) releaseStamp(*(void **)container);
        if (*(void **)((char *)container + 4) != 0) releaseResourceHandleRef(*(void **)((char *)container + 4));
        if (*(void **)((char *)container + 8) != 0) releaseImageArt(*(void **)((char *)container + 8));
        if (shouldFree > 0) fn_80128668(container);
    }
    return container;
}
#pragma scheduling invalid_target
#pragma cplusplus on
/* Update every widget of the UI group; while the group's +0x440 flag is set, record each widget's value (through the pointer at +0x240, else the long at +0x23C) as a uiAnime flag, then run the +0x438 after-update callback. */ extern "C" void updateUiGroupWidgetsAndNotify(void *menuGroup) {
    register char *widgetSlot = (char *)menuGroup;
    register char *self = (char *)menuGroup;
    register int index = 0;
    Fn8021734CEntry *object;
    void *source;
    long flagIndex;
    void (*callback)(void);

    goto check;
loop:
    object = *(Fn8021734CEntry **)(widgetSlot + 0x30);
    object->update();
    if (*(int *)(self + 0x440) != 0) {
        object = *(Fn8021734CEntry **)(widgetSlot + 0x30);
        source = *(void **)((char *)object + 0x240);
        flagIndex = source ? *(long *)source : *(long *)((char *)object + 0x23C);
        markUiAnimeFlag(flagIndex);
    }
    widgetSlot += 4;
    index++;
check:
    if (index < *(int *)(self + 0x430))
        goto loop;
    callback = *(void (**)(void))(self + 0x438);
    if (callback != 0)
        callback();
}
#pragma cplusplus on
#pragma dont_inline on
/* Screen-exit pass for a UI menu group (the screen's UI menu loop calls it when the
 * menu loop ends): runs the group's 0x43C before-widgets callback, then walks the
 * widget array back-to-front calling each widget's v2 handler (its vtable slot +0x10),
 * and finally sets the UI key-sound suppression flag. */
extern "C" void exitUiGroup(void *menuGroup) {
    UiMenuGroup *group = (UiMenuGroup *)menuGroup;
    char *widgetSlot = (char *)menuGroup;
    int index;
    if (group->beforeWidgetsCb != 0) group->beforeWidgetsCb();
    index = group->widgetCount - 1;
    widgetSlot += index * 4;
    while (index >= 0) {
        UiWidget *widget = *(UiWidget **)(widgetSlot + 0x30);
        widget->v2();
        widgetSlot -= 4;
        index--;
    }
    suppressUiKeySound();
}
#pragma dont_inline reset
#pragma cplusplus off
/* No-op post-close hook: invoked with the previously active UI menu group after
 * a window finishes closing; intentionally does nothing in this build. */
/* No-op post-close hook: called with the previously active UI group after a window finishes closing; intentionally does nothing in this build. */ void emptyUiGroupPostCloseHook(void) {

}

extern int markUiAnimeFlag(int);
extern void suppressUiKeySound(void);
/* Invoke the menu group's notification callback (menuGroup+0x440) with two arguments, if set */ void UiGroup_Notify(void *menuGroup, void *arg0, void *arg1) {
    /* Invoke the menu group's notification callback (menuGroup+0x440) with two arguments, if set. */
    void (*notifyCb)(void *, void *) = ((struct UiMenuGroup *)menuGroup)->notifyCb;
    if (notifyCb != 0) {
        notifyCb(arg0, arg1);
    }
}

extern void UiGroup_SetCurrentWidget(void *, void **);
extern int findWidgetAt(void *, int, int);
#pragma cplusplus on
extern "C" void UiGroup_PointerDown(void *menuGroup, int screenX, int screenY) {
    UiMenuGroup *group = (UiMenuGroup *)menuGroup;
    int localX;
    int localY;
    int hitIndex;
    UiWidget *widget;

    /* On pointer press: while no widget is held, hit-test the group's widgets and
       hold the one under the pointer; move the menu onto it when it is selectable
       (otherwise clear the selection), then deliver the press to it at the
       group-local position. */
    if (group->pressed == 0) {
        localX = screenX - group->originX;
        localY = screenY - group->originY;
        hitIndex = findWidgetAt(menuGroup, localX, localY);
        widget = 0;
        if (hitIndex >= 0) widget = (UiWidget *)group->widgets[hitIndex];
        group->pressed = widget;
        if (widget != 0 && widget->IsSelectable() != 0) {
            if (group->current != widget)
                UiGroup_SetCurrentWidget(menuGroup, (void **)widget);
        } else {
            UiGroup_SetCurrentWidget(menuGroup, 0);
        }
        if (widget != 0) widget->v13(localX, localY);
    }
}
#pragma cplusplus off

#pragma cplusplus on
/* Delivers a pointer release at group-local coordinates to the widget the press was
   taken on, then forgets it. */
extern "C" void UiGroup_PointerUp(void *menuGroup, int screenX, int screenY) {
    class HeldWidget {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13();
        virtual void OnPointerUp(int, int); /* 0x40: handler at group-local (x, y) */
    };
    struct UiMenuGroup *group = (struct UiMenuGroup *)menuGroup;
    void *heldWidget = group->pressed;
    int localX = screenX - group->originX;
    int localY = screenY - group->originY;
    if (heldWidget != 0) {
        ((HeldWidget *)heldWidget)->OnPointerUp(localX, localY);
    }
    group->pressed = 0;
}
#pragma cplusplus off
void UiGroup_SetCurrentWidget(void *, void **);
int findWidgetAt(void *, int, int);
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void UiGroup_PointerPress(void *menuGroup, int screenX, int screenY) {
    /* While no widget is being held down, hit-test the group's widgets, hold the
       one under the pointer, move the menu onto it when it is selectable and not
       the current widget yet, and give it the press at the group-local position. */
    struct UiMenuGroup *group = (struct UiMenuGroup *)menuGroup;
    int localX;
    int localY;
    int hitIndex;
    struct UiWidget *widget;
    if (group->pressed == 0) {
        localX = screenX - group->originX;
        localY = screenY - group->originY;
        hitIndex = findWidgetAt(menuGroup, localX, localY);
        widget = 0;
        if (hitIndex >= 0) widget = (struct UiWidget *)group->widgets[hitIndex];
        group->pressed = widget;
        if (widget != 0 && group->current != widget) {
            if (widget->IsSelectable() != 0) {
                UiGroup_SetCurrentWidget(menuGroup, (void **)widget);
            }
        }
        if (widget != 0) {
            widget->v15(localX, localY);
        }
    }
}

/* Secondary pointer-release handler: delivers the release at group-local coordinates
   to the widget the press was taken on (a different handler slot than
   UiGroup_PointerUp), then forgets it. */
extern "C" void UiGroup_PointerUpAlt(void *menuGroup, int screenX, int screenY) {
    class HeldWidget {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void OnPointerUpAlt(int, int); /* 0x48: handler at group-local (x, y) */
    };
    struct UiMenuGroup *group = (struct UiMenuGroup *)menuGroup;
    void *heldWidget = group->pressed;
    int localX = screenX - group->originX;
    int localY = screenY - group->originY;
    if (heldWidget != 0) {
        ((HeldWidget *)heldWidget)->OnPointerUpAlt(localX, localY);
    }
    group->pressed = 0;
}

#pragma scheduling on
/* Forwards a pointer-release event to the held widget in group-local coordinates,
 * then clears the held-widget pointer. */
extern "C" void fn_802176D4(void *menuGroup, int screenX, int screenY) {
    class HeldWidget {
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
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16(int, int);
    };
    char *groupBase = (char *)menuGroup;
    void *heldWidget = *(void **)(groupBase + 0x44C);
    int localX = screenX - *(int *)(groupBase + 0x454);
    int localY = screenY - *(int *)(groupBase + 0x458);
    if (heldWidget != 0) {
        ((HeldWidget *)heldWidget)->v16(localX, localY);
    }
    *(void **)(groupBase + 0x44C) = 0;
}
#pragma push
#pragma cplusplus on
extern "C" void UiGroup_PointerMove(void *menuGroup, int screenX, int screenY) {
    /* Move the pointer into group-local coordinates, keep the group's hovered widget in
       sync with the widget under the pointer (running hover-leave/hover-enter when it
       changes), ignore hits on other widgets while one is pressed, and forward the move
       to the hovered widget or the pressed one. */
    class UiHoverWidget {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void OnPointerMove(int x, int y); virtual void v18();
        virtual void v19(); virtual void OnHoverEnter(); virtual void OnHoverLeave();
    };
    UiMenuGroup *group = (UiMenuGroup *)menuGroup;
    int localX = screenX - group->originX;
    int localY = screenY - group->originY;
    int hitIndex = findWidgetAt(menuGroup, localX, localY);
    UiHoverWidget *hitWidget = 0;
    UiHoverWidget *hoveredWidget;
    if (hitIndex >= 0) hitWidget = (UiHoverWidget *)group->widgets[hitIndex];
    if ((UiHoverWidget *)group->pressed != 0 && hitWidget != (UiHoverWidget *)group->pressed) hitWidget = 0;
    hoveredWidget = (UiHoverWidget *)group->hovered;
    if (hitWidget != hoveredWidget) {
        if (hoveredWidget != 0) hoveredWidget->OnHoverLeave();
        group->hovered = hitWidget;
        if (hitWidget != 0) hitWidget->OnHoverEnter();
    }
    if (hitWidget == 0) hitWidget = (UiHoverWidget *)group->pressed;
    if (hitWidget != 0) hitWidget->OnPointerMove(localX, localY);
}
#pragma pop
extern "C" void UiGroup_NotifyHovered(void *menuGroup) {
    class Dummy_80217834 {
    public:
        virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
        virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
        virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
        virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15();
        virtual void m16(); virtual void m17(); virtual void call();
    };
    // Invoke the +0x50 callback on the widget the pointer is over
    // (menuGroup+0x448), if there is one.
    Dummy_80217834 *hoveredWidget = *(Dummy_80217834 **)((char *)menuGroup + 0x448);
    if (hoveredWidget != 0) hoveredWidget->call();
}
#pragma cplusplus off

#pragma cplusplus on
extern "C" void UiGroup_NotifyHoveredAlt(void *menuGroup) {
    class Dummy_80217854 {
    public:
        virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
        virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
        virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
        virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15();
        virtual void m16(); virtual void m17(); virtual void m18(); virtual void call();
    };
    // Invoke the hover callback (vtable +0x54) on the widget the pointer is over
    // (menuGroup+0x448), if there is one.
    Dummy_80217854 *hoveredWidget = *(Dummy_80217854 **)((char *)menuGroup + 0x448);
    if (hoveredWidget != 0) hoveredWidget->call();
}
#pragma cplusplus off
void playUiKeySound(void *arg0, int arg1);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
/* Key input for a UI menu group: processUiInput hands this the code readLatestKey read
   from the keyboard.  It clears the UI key-sound flag, and while the pointer is
   not held down on a widget asks the widget the menu is on - then every other
   widget that is shown (or whose off timer has run down) and enabled - whether it
   takes this key (UiWidget::TakesKey).  The first widget that does gets the UI
   key sound for that key (playUiKeySound), and no other is asked. */
/* Key input for a UI menu group: clear the UI key-sound suppression flag, then -- while the pointer is not held down on a widget -- ask the current widget, then every other visible (or off-timer expired) and enabled widget whether it takes this key; the first one that does gets the UI key sound and no other is asked. */ extern "C" void UiGroup_ProcessKey(void *menuGroup, int key) {
    UiMenuGroup *group = (UiMenuGroup *)menuGroup;
    char *widgetSlot;
    int widgetIndex;
    UiWidget *widget;
    int visible;
    float zeroTime;
    void (*clearKeySoundFlag)(void) = clearUiKeySoundSuppression;
    clearKeySoundFlag();
    if (group->pressed == 0) {
        widget = (UiWidget *)group->current;
        if (widget != 0 && widget->TakesKey(key)) {
            playUiKeySound(menuGroup, key);
            return;
        }
        zeroTime = uiMenuZero; /* 0.0f */
        widgetSlot = (char *)group;
        widgetIndex = 0;
        while (widgetIndex < group->widgetCount) {
            widget = *(UiWidget **)(widgetSlot + 0x30);
            if (widget != (UiWidget *)group->current) {
                visible = (widget->shown != 0) || (widget->offTimer >= zeroTime);
                if (visible && widget->enabled != 0 && widget->TakesKey(key)) {
                    playUiKeySound(menuGroup, key);
                    return;
                }
            }
            widgetSlot += 4;
            widgetIndex++;
        }
    }
}
#pragma cplusplus off
#pragma pop

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma paired_single off
#pragma cplusplus on
/* Move the menu onto the next selectable widget after the current one, wrapping round
   the group's widget array.  A widget is passed over unless it is showing (its `shown`
   flag set, or its off-timer not run down yet -- see updateWidgetFadeTimers), answers yes to
   IsSelectable() and is enabled. */
extern "C" void focusNextSelectableWidget(void *menuGroup) {
    UiMenuGroup *group = (UiMenuGroup *)menuGroup;
    int widgetIndex;
    int stepsTried;
    float zeroTime;
    char *widgetSlot;
    UiWidget *widget;
    if (group->current != 0) widgetIndex = findWidgetIndex(menuGroup, group->current);
    else widgetIndex = 0;
    if (widgetIndex < 0) goto error;
    zeroTime = uiMenuZero; /* 0.0f */
    stepsTried = 0;
    goto check;
loop:
    widgetIndex++;
    widgetSlot = (char *)group + (widgetIndex % group->widgetCount) * 4;
    widget = (UiWidget *)*(void **)(widgetSlot + 0x30); /* group->widgets[] */
    {
        int visible = 0;
        if (widget->shown != 0) goto eligible_yes;
        if (widget->offTimer >= zeroTime) goto eligible_yes;
        goto eligible_check;
    eligible_yes:
        visible = 1;
    eligible_check:
        if (visible != 0 &&
            widget->IsSelectable() != 0 &&
            widget->enabled != 0) {
            UiGroup_SetCurrentWidget(menuGroup, (void **)widget);
            return;
        }
    }
    stepsTried++;
check:
    if (stepsTried < group->widgetCount - 1) goto loop;
    return;
error:
    {
        extern void Abend_Log(const char *, ...);
        extern char lbl_8033D824[];
        Abend_Log(lbl_8033D824); /* "Couldn't find widget." */
    }
}
#pragma cplusplus reset
#pragma paired_single reset
#pragma pop

#pragma push
#pragma processor 750
#pragma dont_inline on
#pragma scheduling on
#pragma cplusplus on
extern "C" void UiGroup_FocusPreviousWidget(void *menuGroup) {
    /* Move the menu onto the previous eligible widget, scanning backward from the current
       one and wrapping round the group's widget array.  A widget is passed over unless it is
       showing (its `shown` flag set, or its off-timer not run down yet -- see
       updateWidgetFadeTimers), answers yes to IsSelectable() and is enabled. */
    UiMenuGroup *group = (UiMenuGroup *)menuGroup;
    int scan;
    float zeroTime;
    int i;
    if (group->current != 0) scan = findWidgetIndex(menuGroup, group->current);
    else scan = 0;
    zeroTime = uiMenuZero; /* 0.0f */
    for (i = 0; i < group->widgetCount - 1; i++) {
        char *widgetSlot;
        UiWidget *widget;
        int visible;
        scan--;
        widgetSlot = (char *)group + (((scan + group->widgetCount) %
                        group->widgetCount) * 4);
        widget = (UiWidget *)*(void **)(widgetSlot + 0x30); /* group->widgets[] */
        visible = 0;
        if (widget->shown != 0) goto eligible_yes;
        if (widget->offTimer >= zeroTime) goto eligible_yes;
        goto eligible_check;
    eligible_yes:
        visible = 1;
    eligible_check:
        if (visible != 0) {
            if (widget->IsSelectable() != 0 &&
                widget->enabled != 0) {
                UiGroup_SetCurrentWidget(menuGroup, (void **)widget);
                return;
            }
        }
    }
}
#pragma cplusplus reset
#pragma scheduling reset
#pragma dont_inline reset
#pragma pop
/* Ascending qsort comparator over (key, value) int pairs, ordering by key. */
/* Ascending qsort comparator over (key, value) int pairs, ordering by key. */ int compareIntPairByKey(int *a, int *b) {
    return *a - *b;
}

#pragma scheduling invalid_target
/* Append a (key, value) pair to the sorted table at +0x4A0, keep it ordered by key, update the cached head at +0x498, and return &head. */ void *insertSortedPair(void *table, int key, int value) {
    /* Append a (key, value) pair to the sorted table at +0x4A0, keep it
       ordered by key, update the cached head at +0x498, and return &head. */
#define pairCount  0x494
#define headValue  0x498
#define pairArray  0x4A0
    char *base = (char *)table;
    int cnt;
    *(int *)(base + *(int *)(base + pairCount) * 8 + pairArray) = key;
    *(int *)(base + *(int *)(base + pairCount) * 8 + pairArray + 4) = value;
    cnt = *(int *)(base + pairCount) + 1;
    *(int *)(base + pairCount) = cnt;
    qsort(base + pairArray, cnt, 8, compareIntPairByKey);
    *(int *)(base + headValue) = *(int *)(base + pairArray);
    return base + headValue;
#undef pairCount
#undef headValue
#undef pairArray
}
#pragma scheduling on
#pragma push
#pragma processor 750
/* RealName: UiMenuGroup_SelectNextEntry. Step the menu group's selection (its entry
   list's selected key, +0x498) one place forward through the sorted entry list at +0x4A0.
   An entry can be selected while its widget is shown (`shown`, or its off-timer has not run
   down yet) and is offered only while `enabled`. The first pass walks the list from the first
   entry forward, noting the index of the selected entry and how many entries are offered;
   the second walks forward from it, wrapping round, to the next offered entry. That entry
   becomes the selection only when it really lies after the old one, or when more than three
   entries are offered (so a nearly-empty list keeps its selection across a wrap). */
/* RealName: UiMenuGroup_SelectNextEntry. Move the menu group's selected key one place forward through its sorted entry list (at +0x4A0) to the next offered entry (shown, or still fading in, and enabled), wrapping round the list. */ void selectNextMenuEntry(void *self) {
    char *groupBase = (char *)self;
    char *entryCursor;
    int count;
    float zero;
    int isEligible;
    struct UiWidget *widget;
    int selectedIndex;
    int eligibleCount;
    int i;
    count = *(int *)(groupBase + 0x494);
    if (1 > count) return;
    zero = uiMenuZero;
    entryCursor = groupBase;
    selectedIndex = -1;
    eligibleCount = 0;
    i = 0;
    for (; i < count; entryCursor += 8, i++) {
        float entryTimer;
        if (*(int *)(groupBase + 0x498) == *(int *)(entryCursor + 0x4A0)) selectedIndex = i;
        widget = *(struct UiWidget **)(entryCursor + 0x4A4);
        isEligible = 0;
        if (widget->shown != 0) goto first_yes;
        entryTimer = widget->offTimer;
        if (entryTimer >= zero) goto first_yes;
        goto first_check;
    first_yes:
        isEligible = 1;
    first_check:
        if (isEligible != 0 && widget->enabled != 0) eligibleCount += 1;
    }
    {
        int nextEntryIndex = -1;
        int forward;
        zero = uiMenuZero;
        for (forward = 1; forward < count; forward++) {
            int scanIndex = (selectedIndex + forward) % count;
            char *scan = groupBase + scanIndex * 8;
            struct UiWidget *candidate;
            float candidateTimer;
            candidate = *(struct UiWidget **)(scan + 0x4A4);
            isEligible = 0;
            if (candidate->shown != 0) goto second_yes;
            candidateTimer = candidate->offTimer;
            if (candidateTimer >= zero) goto second_yes;
            goto second_check;
        second_yes:
            isEligible = 1;
        second_check:
            if (isEligible != 0 && candidate->enabled != 0) {
                nextEntryIndex = scanIndex;
                break;
            }
        }
        if (nextEntryIndex >= 0 && (nextEntryIndex > selectedIndex || eligibleCount > 3)) {
            *(int *)(groupBase + 0x498) = *(int *)(groupBase + nextEntryIndex * 8 + 0x4A0);
        }
    }
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
/* Scans menu entries backward to locate the currently selected eligible entry and
 * count eligible enabled ones, then searches backward for another eligible enabled
 * entry; if found before the current selection or if more than three are eligible,
 * updates the selected key to that entry. */
/* RealName: UiMenuGroup_SelectPreviousEntry. Move the menu group's selected key one place back through its sorted entry list (at +0x4A0) to the nearest eligible enabled entry, wrapping round the list. */ void selectPreviousMenuEntry(void *self) {
    /* RealName: UiMenuGroup_SelectPreviousEntry.  Step the menu group's selection
       (its entry list's selected key, +0x498) one place back through the sorted
       entry list at +0x4A0.  An entry can be selected while its widget is shown
       (`shown`, or its off-timer has not run down yet) and is offered only while
       `enabled`.  The first pass walks the list from the last entry down to the
       first, noting the index of the selected entry and how many entries are
       offered; the second walks back from it, wrapping round, to the first offered
       entry.  That entry becomes the selection only when it really lies before the
       old one, or when more than three entries are offered (so a nearly-empty list
       keeps its selection across a wrap). */
    struct UiMenuGroup *group = (struct UiMenuGroup *)self;
    char *entryBase = (char *)self; /* entry cursor base: the list is at base + 0x4A0 */
    char *entryCursor;              /* base + index * 8, walked back from the last entry */
    int isEligible;
    struct UiWidget *widget;
    int count = group->entryCount;
    float zero;
    int selectedIndex;
    int eligibleCount;
    int i;
    float entryTimer;
    if (1 > count) return;
    zero = uiMenuZero; /* 0.0f */
    entryCursor = entryBase + count * 8;
    selectedIndex = -1;
    eligibleCount = 0;
    i = count;
    goto first_test;
first_body:
    if (group->selectedKey == *(int *)(entryCursor + 0x4A0)) selectedIndex = i;
    widget = *(struct UiWidget **)(entryCursor + 0x4A4);
    isEligible = 0;
    if (widget->shown != 0) goto first_yes;
    entryTimer = widget->offTimer;
    if (entryTimer >= zero) goto first_yes;
    goto first_check;
first_yes:
    isEligible = 1;
first_check:
    if (isEligible != 0 && widget->enabled != 0) eligibleCount += 1;
first_test:
    entryCursor -= 8;
    if (i-- > 0) goto first_body;
    {
        int previousIndex = -1;
        int step;
        zero = uiMenuZero; /* 0.0f */
        for (step = 1; step < count; step++) {
            int scanIndex = (selectedIndex + count - step) % count;
            char *scan = entryBase + scanIndex * 8;
            struct UiWidget *candidate;
            float candidateTimer;
            candidate = *(struct UiWidget **)(scan + 0x4A4);
            isEligible = 0;
            if (candidate->shown != 0) goto second_yes;
            candidateTimer = candidate->offTimer;
            if (candidateTimer >= zero) goto second_yes;
            goto second_check;
        second_yes:
            isEligible = 1;
        second_check:
            if (isEligible != 0 && candidate->enabled != 0) {
                previousIndex = scanIndex;
                break;
            }
        }
        if (previousIndex >= 0 && (previousIndex < selectedIndex || eligibleCount > 3)) {
            group->selectedKey = group->entries[previousIndex].key;
        }
    }
}

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
/* Move a menu screen's selection to the nearest eligible item in one direction
 * (the four arrow helpers moveMenuSelectionLeft..moveMenuSelectionUp call it with the axis and
 * direction: axis != 0 means horizontal, direction != 0 means backwards).  An
 * item is eligible when it is shown (byte +0x1A, or still fading in -- its fade
 * at +0x20 is at least uiMenuZero) and enabled (byte +0x1B); candidates closer
 * than 10 pixels along the axis are skipped and the rest score their distance
 * along the axis plus 300 per pixel off it, the lowest score winning.  Its key is
 * then written to the screen's selected key (+0x498). */
void moveMenuSelection(void *arg0, int arg1, int arg2) {
    register int currentX;
    register int currentY;
    register char *entry;
    register int count = *(int *)((char *)arg0 + 0x494);
    register int candidateIndex;
    register int last;
    register int bestIndex;
    register int best;
    register int deltaX;
    register int deltaY;
    char *scan;
    int keyIndex;
    char *item;
    int direction;
    int score;
    int eligible;
    float threshold;
    int temp;

    if (count < 1) return;
    last = -1;
    keyIndex = 0;
    scan = (char *)arg0;
    for (; keyIndex < count; scan += 8, keyIndex++) {
        temp = *(int *)((char *)arg0 + 0x498);
        if (temp == *(int *)(scan + 0x4A0))
            last = keyIndex;
    }
    threshold = uiMenuZero;
    item = *(char **)((char *)arg0 + last * 8 + 0x4A4);
    best = 100000;
    bestIndex = last;
    currentX = *(int *)(item + 4);
    entry = (char *)arg0;
    currentY = *(int *)(item + 8);
    candidateIndex = 0;
    goto loop_test;
loop:
    if (candidateIndex != last) {
        item = *(char **)(entry + 0x4A4);
        eligible = 0;
        if (*(unsigned char *)(item + 0x1A) != 0) goto eligible_yes;
        if (*(float *)(item + 0x20) >= threshold) goto eligible_yes;
        goto eligible_check;
eligible_yes:
        eligible = 1;
eligible_check:
        if (eligible != 0 && *(unsigned char *)(item + 0x1B) != 0) {
            deltaX = currentX - *(int *)(item + 4);
            deltaY = currentY - *(int *)(item + 8);
            if (arg1 != 0) {
                direction = arg2 != 0 ? -1 : 1;
                if (deltaX * direction <= 10) goto next_candidate;
            } else {
                direction = arg2 != 0 ? -1 : 1;
                if (deltaY * direction <= 10) goto next_candidate;
            }
            if (arg1 != 0) {
                int raw = getAbs(deltaY) - 10;
                int value = raw & ~(raw >> 31);
                int dist;
                direction = arg2 != 0 ? -1 : 1;
                dist = deltaX * direction;
                score = dist + value * 300;
            } else {
                int raw = getAbs(deltaX) - 10;
                int value = raw & ~(raw >> 31);
                int dist;
                direction = arg2 != 0 ? -1 : 1;
                dist = deltaY * direction;
                score = dist + value * 300;
            }
            if (score < best) {
                bestIndex = candidateIndex;
                best = score;
            }
        }
    }
next_candidate:
    entry += 8;
    candidateIndex++;
loop_test:
    if (candidateIndex < count) goto loop;
    if (bestIndex != -1)
        *(int *)((char *)arg0 + 0x498) =
            *(int *)((char *)arg0 + bestIndex * 8 + 0x4A0);
}
#pragma pop

#pragma pop
/* MoveSelectionLeft: ask moveMenuSelection to pick the nearest eligible item to the left
 * of the current one (X axis, forward direction). */
void moveMenuSelectionLeft(void *screen) { moveMenuSelection(screen, 1, 0); }

/* Move the menu selection to the neighbouring item on the right: ask
 * moveMenuSelection to pick the next X-axis candidate in that direction. */
void moveMenuSelectionRight(void *screen) { moveMenuSelection(screen, 1, 1); }

/* Up-arrow menu helper: move the selection to the nearest eligible item above the current one. */
void moveSelectionUp(void *screen) { moveMenuSelection(screen, 0, 0); }

/* Move the menu selection to the nearest eligible item directly above. */
void moveMenuSelectionUp(void *menu) { moveMenuSelection(menu, 0, 1); }

/* Sets the current menu selection to the key of the (key,value) pair at `index` in the sorted table at +0x4A0 (count at +0x494); logs and returns if the index is out of range. */ void setUiMenuIndex(void *menu, int index) {
    /* Sets the current menu selection to the key of the (key,value) pair at
     * `index` in the sorted table at +0x4A0 (count at +0x494); logs and returns
     * if the index is out of range. */
    extern void Abend_Log(const char *, ...);
    extern char setMenuIndexOutOfRangeMsg[];
    if (index < 0 || index >= *(int *)((char *)menu + 0x494)) {
        Abend_Log(setMenuIndexOutOfRangeMsg, index, *(int *)((char *)menu + 0x494));
        return;
    }
    *(int *)((char *)menu + 0x498) = *(int *)((char *)menu + 0x4A0 + index * 8);
}

/* Finds the index of the selected menu entry (+0x498) in the 8-byte entry table
 * starting at +0x4A0 (count at +0x494); logs and returns 0 if not found. */
/* Returns the index of the window's selected menu entry (+0x498) in its 8-byte entry table (+0x4A0, count at +0x494); logs and returns 0 if not found. */ int findWindowMenuIndex(void *window) {
    extern char getMenuIndexFailMsg[];
    extern void Abend_Log(const char *, ...);
    char *base = (char *)window;
    char *entry = (char *)window;
    int i;
    int count = *(int *)(base + 0x494);
    for (i = 0; i < count; entry += 8, i++) {
        if (*(int *)(base + 0x498) == *(int *)(entry + 0x4A0)) return i;
    }
    Abend_Log(getMenuIndexFailMsg);
    return 0;
}

/* Set the menu group's current selection index (field at 0x498) back to -1 (none). */
void clearMenuGroupSelection(void *group) {
    *(int *)((char *)group + 0x498) = -1;
}

#pragma cplusplus on
/* UiMenuGroup_setCurrentWidget: change the menu group's currently selected widget (+0x450), notifying the previous widget via OnDeselected (+0x38) and the new widget via OnSelected (+0x34). */
/* Change the menu group's current widget (+0x450), notifying the previous widget via OnDeselected and the new one via OnSelected. */ extern "C" void UiGroup_SetCurrentWidget(void *menuGroup, void **widget) {
    void *prevWidget = ((struct UiMenuGroup *)menuGroup)->current;
    if (widget != prevWidget) {
        if (prevWidget != 0) {
            ((struct UiWidget *)prevWidget)->OnDeselected();
        }
        ((struct UiMenuGroup *)menuGroup)->current = widget;
        if (widget != 0) {
            ((struct UiWidget *)widget)->OnSelected();
        }
    }
}
#pragma cplusplus off

#pragma push
#pragma processor 750
#pragma dont_inline on
#pragma cplusplus on
extern "C" int findWidgetAt(void *menuGroup, int x, int y) {
    /* Scan menu widgets from back to front and return the index of the last eligible widget whose hit-test (UiWidget::HitTest, vtable slot 0x70) accepts (x, y), or -1. */
    char *entry;
    int index = *(int *)((char *)menuGroup + 0x430) - 1;
    entry = (char *)menuGroup + index * 4;
    while (index >= 0) {
        struct UiWidget *widget = *(struct UiWidget **)(entry + 0x30);
        if (widget->enabled != 0) {
            int isEligible = 0;
            if (widget->shown != 0) goto eligible_yes;
            if (widget->offTimer >= 0.0f) goto eligible_yes;
            goto eligible_check;
        eligible_yes:
            isEligible = 1;
        eligible_check:
            if (isEligible != 0 && widget->HitTest(x, y) != 0)
                return index;
        }
        entry -= 4;
        index--;
    }
    return -1;
}
#pragma cplusplus reset
#pragma dont_inline reset
#pragma pop
/* Find the index of a widget in a UiMenuGroup's widget array (base at +0x30,
   count at +0x430), or -1 when it is not in the group. */
int findWidgetIndex(void *group, void *widget) {
    int i;
    int count = *(int *)((char *)group + 0x430);
    for (i = 0; i < count; i++) {
        if (*(void **)((char *)group + 0x30) == widget) return i;
        group = (char *)group + 4;
    }
    return -1;
}

/* Returns the query result from the pressed widget (0x44C), else the hovered widget (0x448), else 0. */
/* Query the pressed widget (+0x44C), else the hovered widget (+0x448), else return 0. */ int UiMenuGroup_QueryPressedOrHovered(void *group) {
    /* RealName suggests a UiMenuGroup query of pressed/hovered widget. */
    struct Fn8021832CObj *widget = *(struct Fn8021832CObj **)((char *)group + 0x44C);
    if (widget != 0) {
        return widget->Query();
    }
    widget = *(struct Fn8021832CObj **)((char *)group + 0x448);
    if (widget != 0) {
        return widget->Query();
    }
    return 0;
}

extern void selectPreviousMenuEntry(void *);
#pragma cplusplus on
extern "C" void updateUiGroupWidgets(void *menuGroup) {
    class Entry {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28();
        virtual void update();
    };
    register char *groupBase = (char *)menuGroup;
    register char *widgetCursor = groupBase;
    register int widgetIndex = 0;
    int entryCount;
    char *entryScan;
    UiWidget *entryObject;
    int foundActiveEntry;

    /* Update every widget of the menu group, then check that the selected entry
       still points at an active widget (enabled, and shown or still fading in);
       if none does, move the selection to the previous entry. */
    goto checkFirst;
firstLoop:
    ((Entry *)*(void **)(widgetCursor + 0x30))->update();
    widgetCursor += 4;
    widgetIndex++;
checkFirst:
    if (widgetIndex < ((UiMenuGroup *)groupBase)->widgetCount)
        goto firstLoop;

    entryCount = ((UiMenuGroup *)groupBase)->entryCount;
    entryScan = groupBase;
    foundActiveEntry = 0;
    for (widgetIndex = 0; widgetIndex < entryCount; widgetIndex++, entryScan += 8) {
        if (((UiMenuGroup *)groupBase)->selectedKey == *(int *)(entryScan + 0x4A0)) {
            entryObject = (UiWidget *)*(void **)(entryScan + 0x4A4);
            if (entryObject->enabled != 0) {
                int matched = (entryObject->shown != 0) ||
                              (entryObject->offTimer >= uiMenuZero);
                if (matched) {
                    foundActiveEntry = 1;
                    break;
                }
            }
        }
    }
    if (!foundActiveEntry)
        selectPreviousMenuEntry(menuGroup);
}
#pragma cplusplus on
struct Dummy80218464 {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
    virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23();
    virtual void f24(); virtual void f25(); virtual void f26(); virtual void f27();
    virtual void f28(); virtual void f29(); virtual void f30();
};
#pragma cplusplus reset
struct VTab80218464 { void *pad[32]; void (*f32)(void *); };
struct VObj80218464 { struct VTab80218464 *vt; };
#pragma cplusplus on
/* Run the group's update pass: call virtual slot 0x80 on every widget in the group's array (count at +0x430). */ extern "C" void updateUiGroup(void *group) {
    /* Calls virtual slot 0x80 on each object pointer in the array at offset 0x30
     * of the group (count stored at offset 0x430). */
    char *widget;
    int n = 0;
    char *grp;
    grp = (char *)group;
    widget = grp;
    while (n < *(int *)(grp + 0x430)) {
        Dummy80218464 *obj = *(Dummy80218464 **)(widget + 0x30);
        obj->f30();
        widget += 4;
        n++;
    }
}
#pragma cplusplus off
extern float uiMenuZero;
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma cplusplus on
/* Update every active widget in a UI menu group: a widget counts as active when
 * it is shown or its off timer has run out, and active widgets get their v9
 * callback. */
extern "C" void updateActiveUiWidgets(void *group) {
    float zero = 0.0f;
    char *widgetCursor;
    int widgetIndex;
    char *groupBase;
    groupBase = (char *)group;
    widgetCursor = groupBase;
    widgetIndex = 0;
    for (; widgetIndex < *(int *)(groupBase + 0x430); widgetCursor += 4, widgetIndex++) {
        UiWidget *widget = *(UiWidget **)(widgetCursor + 0x30);
        int active = 0;
        if (widget->shown != 0 || widget->offTimer >= zero) {
            active = 1;
        }
        if (active != 0) {
            widget->v9();
        }
    }
}
#pragma cplusplus off
#pragma scheduling on
#pragma pop
extern float lbl_80563494, lbl_80563498;
extern int isLastLayoutUnset(void);
extern void screenToCentered(float *,float *,int,int);
extern void gxDrawPictureAt(void *,int,float,float,float);
extern void setSavedFadeColor(unsigned int);
extern void HomeMenu_applySavedFade(int);
extern void popUIContext(void);
extern void pushUIContext(void *);
extern void *getCurrentUIContext(void);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Render the active child widgets of a menu, switching draw contexts and applying per-widget alpha. */ extern "C" void UiMenu_RenderChildren(void *arg0) {
    /* Render active child UI elements with the appropriate draw-context, alpha, and optional per-element callback. */
    struct State { struct UiRenderMatrix m; float a, b, c; };
    struct VObj;
    struct VTab { void *pad0[10]; void (*f28)(struct VObj *); void *pad1[19]; int (*f78)(struct VObj *); };
    struct VObj { struct VTab *vt; };
    struct State state;
    struct State *src;
    float x,y;
    void *entry;
    int current, i;
    float limit, one, zero;
    void *obj;
    void *base;
    int index;
    base=arg0;
    if (*(void **)((char*)base+8)) {
        screenToCentered(&x,&y,0,0);
        gxDrawPictureAt(*(void **)((char*)base+8),0,x,y,uiMenuZero);
    } else if(isLastLayoutUnset() && !*(unsigned char *)((char*)base+0xde4)) {
        setSavedFadeColor(0xff000000); HomeMenu_applySavedFade(3);
    }
    zero=uiMenuZero; one=lbl_80563494; limit=lbl_80563498;
    entry=base; current=-1;
    for(i=0;i<*(int *)((char*)base+0x430);entry=(void*)((char*)entry+4),i++) {
        int active=0;
        obj=*(void **)((char*)entry+0x30);
        if(*(unsigned char *)((char*)obj+0x1a) || *(float *)((char*)obj+0x20)>=zero) active=1;
        if(active) {
            int pushed;
            float alpha;
            int *p=*(int **)((char*)obj+0x240);
            if(p) index=*p; else index=*(int *)((char*)obj+0x23c);
            if(index!=current) {
                if(current!=-1) popUIContext();
                current=index;
                pushUIContext((char*)base+index*0x3c+0x6a0);
            }
            if (*(float *)((char*)obj+0x20)>=zero) alpha=one-*(float *)((char*)obj+0x20);
            else if (*(float *)((char*)obj+0x1c)>=zero) alpha=*(float *)((char*)obj+0x1c);
            else if (*(unsigned char *)((char*)obj+0x1a)) alpha=lbl_80563494;
            else alpha=zero;
            pushed=0;
            if(alpha<limit && *(void **)((char*)base+0x444)) {
                int b,a,c,result;
                float innerAlpha;
                pushed=1;
                src=(struct State *)getCurrentUIContext();
                state.m = src->m;
                state.a=src->a; state.b=src->b; state.c=src->c;
                if (*(float *)((char*)obj+0x20)>=zero) innerAlpha=one-*(float *)((char*)obj+0x20);
                else if (*(float *)((char*)obj+0x1c)>=zero) innerAlpha=*(float *)((char*)obj+0x1c);
                else if (*(unsigned char *)((char*)obj+0x1a)) innerAlpha=lbl_80563494;
                else innerAlpha=zero;
                c=*(int *)((char*)obj+8); b=*(int *)((char*)obj+4); a=*(int *)((char*)obj+0x238);
                result=((struct VObj2 *)obj)->f78();
                (*(void (**)(void *,int,int,int,int,int,int,float))((char*)base+0x444))(&state,a,b,c,result,*(int *)((char*)obj+0x10)-c,0,innerAlpha);
                pushUIContext(&state);
            }
            ((struct VObj2 *)obj)->f28();
            if(pushed) popUIContext();
        }
    }
    if(current!=-1) popUIContext();
}
#pragma cplusplus off
#pragma pop

#pragma dont_inline on
int testUiGroupVisibility(void *window, int groupId) {
/* Return nonzero when this group's bit is clear in the window's hidden-group
 * mask (+0x464), i.e. the group is currently visible. */
#define SoundIdToMask UIGroupIdToMask
    return (*(int *)((char *)window + 0x464) & SoundIdToMask(groupId)) == 0;
#undef SoundIdToMask
}

extern int UIGroupIdToMask(int);
extern void UIWindow_FadeOutSlot(float);
/* Hide one UI group: set its bit in the window's hidden-group mask (+0x464) and
 * fade out every slot whose group mask (+0x238) intersects it; set the
 * overflow flag at +0x46C when more than 8 slots are notified. */
void UIWindow_HideGroupImpl(void *window, int groupId, float fadeTime) {
    int mask = UIGroupIdToMask(groupId);
    if (*(int *)((char *)window + 0x464) & mask)
        return;
    {
        char *cursor;
        int called;
        int currentMask;
        int flags;
        int i;

        currentMask = UIGroupIdToMask(groupId);
        flags = *(int *)((char *)window + 0x464);
        cursor = (char *)window;
        called = 0;
        *(int *)((char *)window + 0x464) = flags | currentMask;
        i = 0;
        goto check;
    loop:
        if (*(int *)((char *)window + 0x464) &
            *(int *)((char *)*(void **)(cursor + 0x30) + 0x238)) {
            UIWindow_FadeOutSlot(fadeTime);
            called++;
        }
        cursor += 4;
        i++;
    check:
        if (i < *(int *)((char *)window + 0x430))
            goto loop;
        if (called > 8)
            *(char *)((char *)window + 0x46C) = 1;
    }
}

extern void UIWindow_FadeInSlot(float);
/* Show one UI group: clear its bit in the window's hidden-group mask (+0x464) and
 * fade in every slot whose group mask (+0x238) no longer intersects the mask;
 * set the overflow flag at +0x46C when 8 or more slots are notified. */
void UIWindow_ShowGroupImpl(void *window, int groupId, float fadeTime) {
    int bitMask = UIGroupIdToMask(groupId);
    if (*(int *)((char *)window + 0x464) & bitMask) {
        char *slotCursor;
        int notifiedCount;
        int currentMask;
        int flags;
        int i;

        notifiedCount = 0;
        currentMask = UIGroupIdToMask(groupId);
        flags = *(int *)((char *)window + 0x464);
        slotCursor = (char *)window;
        i = 0;
        *(int *)((char *)window + 0x464) = flags & ~currentMask;
        goto check;
    loop:
        if ((*(int *)((char *)window + 0x464) &
             *(int *)((char *)*(void **)(slotCursor + 0x30) + 0x238)) == 0) {
            UIWindow_FadeInSlot(fadeTime);
            notifiedCount++;
        }
        slotCursor += 4;
        i++;
    check:
        if (i < *(int *)((char *)window + 0x430))
            goto loop;
        if (notifiedCount >= 8)
            *(char *)((char *)window + 0x46C) = 1;
    }
}

#pragma dont_inline on
void UiGroup_EnableSoundGroup(void *group, int bitIndex) {
    /* Clear bitIndex in the group's disabled-sound mask (+0x468); if the bit was set,
     * re-enable every widget whose +0x238 sound mask no longer intersects it (setting
     * +0x1B enabled, and queueing a refresh at +0x234 when it is shown). */
    char *widgetSlot;
    void *widget;
    int index, one = 1;
    int mask = UIGroupIdToMask(bitIndex);

    if (*(int *)((char *)group + 0x468) & mask) {
        mask = UIGroupIdToMask(bitIndex);
        *(int *)((char *)group + 0x468) &= ~mask;
        widgetSlot = (char *)group;
        index = 0;
        for (; index < *(int *)((char *)group + 0x430); widgetSlot += 4, index++) {
            widget = *(void **)(widgetSlot + 0x30);
            if ((*(int *)((char *)group + 0x468) & *(int *)((char *)widget + 0x238)) == 0) {
                *(unsigned char *)((char *)widget + 0x1B) = one;
                if (*(unsigned char *)((char *)widget + 0x1A))
                    *(unsigned char *)((char *)widget + 0x234) = one;
            }
        }
    }
}
/* Sets a group disable-mask bit and disables/enqueues refresh for affected widgets. */
/* Add the sound-group bit to the group's disabled mask at +0x468; if the bit was new, disable every widget whose +0x238 soundMask intersects it (clearing +0x1B enabled, and setting +0x234 to queue a refresh when it is shown). */ void UiGroup_DisableSoundGroup(void *group, int bitIndex) {
    char *widgetSlot;
    void *widget;
    int index, one = 1, zero = 0;
    int mask = UIGroupIdToMask(bitIndex);
    if ((*(int *)((char *)group + 0x468) & mask) == 0) {
        mask = UIGroupIdToMask(bitIndex);
        *(int *)((char *)group + 0x468) |= mask;
        widgetSlot = (char *)group;
        index = 0;
        for (; index < *(int *)((char *)group + 0x430); widgetSlot += 4, index++) {
            widget = *(void **)(widgetSlot + 0x30);
            if (*(int *)((char *)group + 0x468) & *(int *)((char *)widget + 0x238)) {
                *(unsigned char *)((char *)widget + 0x1B) = zero;
                if (*(unsigned char *)((char *)widget + 0x1A))
                    *(unsigned char *)((char *)widget + 0x234) = one;
            }
        }
    }
}
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Send a sound event to every widget of a UI menu group whose sound mask has the
 * bit for the given group id: call the widget's sound method with (soundId, arg). */
extern "C" void dispatchUiGroupSound(void *group, int groupId, int soundId, int soundArg, int unused) {
    class SoundWidget {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5();
        virtual void playSound(int, int);
    };
    int mask = UIGroupIdToMask(groupId);
    void **cursor = (void **)group;
    int i = 0;
    for (; i < *(int *)((char *)group + 0x430); cursor++, i++) {
        void *widget = *(void **)((char *)cursor + 0x30);
        if (mask & *(int *)((char *)widget + 0x238)) {
            ((SoundWidget *)widget)->playSound(soundId, soundArg);
        }
    }
}
#pragma opt_lifetimes off
/* Copy a UI node's 15-word context block (12 ints + 3 floats) from src into the window's per-node slot at 0x6A0. */ extern "C" void uiWindowSetNodeContext(void *window, int nodeId, const void *src) {
    const unsigned int *srcWords = (const unsigned int *)src;
    const float *srcFloats = (const float *)src;
    char *nodeSlot = (char *)window + nodeId * 0x3C;
    *(unsigned int *)(nodeSlot + 0x6A0) = srcWords[0];
    *(unsigned int *)(nodeSlot + 0x6A4) = srcWords[1];
    *(unsigned int *)(nodeSlot + 0x6A8) = srcWords[2];
    *(unsigned int *)(nodeSlot + 0x6AC) = srcWords[3];
    *(unsigned int *)(nodeSlot + 0x6B0) = srcWords[4];
    *(unsigned int *)(nodeSlot + 0x6B4) = srcWords[5];
    *(unsigned int *)(nodeSlot + 0x6B8) = srcWords[6];
    *(unsigned int *)(nodeSlot + 0x6BC) = srcWords[7];
    *(unsigned int *)(nodeSlot + 0x6C0) = srcWords[8];
    *(unsigned int *)(nodeSlot + 0x6C4) = srcWords[9];
    *(unsigned int *)(nodeSlot + 0x6C8) = srcWords[10];
    *(unsigned int *)(nodeSlot + 0x6CC) = srcWords[11];
    *(float *)(nodeSlot + 0x6D0) = srcFloats[12];
    *(float *)(nodeSlot + 0x6D4) = srcFloats[13];
    *(float *)(nodeSlot + 0x6D8) = srcFloats[14];
}
#pragma opt_lifetimes reset
/* UiGroup_AddWidget - register a child widget under the menu group `parent`:
   append it to the widget array at +0x30, make it the group's current widget
   when it is selectable, the group has no current widget and the group was
   built without a background (+0xDE4), then give it its sound-group mask
   (from `soundId`), record its parent and run its attach hook (v3). */
extern "C" void UiGroup_AddWidget(void *parent, void **child, int soundId) {
    struct UiMenuGroup *group = (struct UiMenuGroup *)parent;
    struct UiWidget *widget = (struct UiWidget *)child;
    int count = group->widgetCount;
    group->widgets[count] = child;
    group->widgetCount = count + 1;
    if (widget->IsSelectable() != 0 &&
        group->current == 0 &&
        ((unsigned char *)((char *)group + 0xDE4))[0] != 0) { /* no-background flag from UiGroup_Init */
        UiGroup_SetCurrentWidget(parent, child);
    }
    widget->soundMask = UIGroupIdToMask(soundId);
    widget->parent = parent;
    widget->v3();
}
extern "C" void UiGroup_SelectWidgetById(void *menu, int widgetId) {
    /* Walk the menu group's widget array (+0x30, widgetCount at +0x430) and make
       the first selectable widget whose id (vtable slot 4) equals `widgetId` the
       group's current widget; do nothing when no widget matches. */
    class Obj {
    public:
        virtual int v0();
        virtual int v1();
        virtual int v2();
        virtual int v3();
        virtual int GetId();
        virtual int v5();
        virtual int v6();
        virtual int v7();
        virtual int v8();
        virtual int v9();
        virtual int v10();
        virtual int v11();
        virtual int v12();
        virtual int v13();
        virtual int v14();
        virtual int v15();
        virtual int v16();
        virtual int v17();
        virtual int v18();
        virtual int v19();
        virtual int v20();
        virtual int v21();
        virtual int v22();
        virtual int v23();
        virtual int IsSelectable();
    };
    char *base = (char *)menu;
    char *cursor = base;
    int i = 0;

    while (i < *(int *)(base + 0x430)) {
        Obj *child = *(Obj **)(cursor + 0x30);
        if (child->IsSelectable() != 0 &&
            (*(Obj **)(cursor + 0x30))->GetId() == widgetId) {
            UiGroup_SetCurrentWidget(menu, *(void ***)(base + i * 4 + 0x30));
            return;
        }
        cursor += 4;
        i++;
    }
}
#pragma cplusplus off
extern void playUiSound(int);
/* Play the UI key sound for a key UiGroup_ProcessKey just dispatched, unless a screen took the key itself (gUiKeySoundSuppressed): keys 0xD (plus) and 0x113 use sound group 2, 0x1B (minus) uses group 3, everything else group 0. menuGroup is unused here; the signature is shared with the widget key handler. */ void playUiKeySound(void *menuGroup, int keyCode) {
    /* Play the UI key sound for `key` unless the suppression flag is set: keys 0xD/0x113 use sound 2, 0x1B uses sound 3, the rest sound 0. */
    if ((unsigned char)gUiKeySoundSuppressed != 0) return;
    if (keyCode == 0xD || (unsigned int)keyCode == 0x113) playUiSound(2);
    else if ((unsigned int)keyCode == 0x1B) playUiSound(3);
    else playUiSound(0);
}

#pragma dont_inline reset
extern int qsort(void *, int, int, int (*)(const void *, const void *), void *);
int compareIntPairByKey(int *, int *);
typedef struct { unsigned int words[12]; float values[3]; } Fn80216D40Record;
