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
extern int fn_802368B4(int);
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
    virtual void v13(); virtual void v14(); /* 0x3C/0x40: other pointer handlers */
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
};

/* One entry of a menu group's selection list.  fn_80217BD8 appends a pair and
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
    void (*afterUpdateCb)(void);      /* 0x438: run by fn_8021734C after updating every widget */
    void (*beforeWidgetsCb)(void);    /* 0x43C: run by fn_802173F8 before its widget walk */
    void (*notifyCb)(void *, void *); /* 0x440: fn_8021747C calls it with two arguments */
    unsigned char gap3[4];
    void *hovered;     /* 0x448: widget the pointer is over (UiGroup_PointerMove) */
    void *pressed;     /* 0x44C: widget the pointer went down on (UiGroup_PointerDown) */
    void *current;     /* 0x450: the widget the menu is on (UiGroup_SetCurrentWidget) */
    int originX;       /* 0x454: where the group is drawn; pointer coords are relative to it */
    int originY;       /* 0x458 */
    unsigned char gap4[0x38];
    int entryCount;    /* 0x494: entries in the selection list below */
    int selectedKey;   /* 0x498: key of the selected entry, -1 for none (fn_8021818C) */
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
int fn_80216D14(int soundId) {
    return soundId < 0 ? 0 : 1 << soundId;
}

#pragma dont_inline suppressUiKeySound
void suppressUiKeySound(void) {
    /* Suppress UI key sounds while a screen handles the key itself (see playUiKeySound). */
    gUiKeySoundSuppressed = 1;
}

#pragma noinline
void clearUiKeySoundSuppression(void) {
    /* Clear the UI key-sound suppression flag (gUiKeySoundSuppressed) so key sounds play again. */
    gUiKeySoundSuppressed = 0;
}

extern char lbl_8055B868[];
extern char lbl_8055B870[];
extern char lbl_8033D808[];
extern int fn_8012C33C(char *);
extern int gxGetImageArt(char *);
extern void *pushIdentityUIContext();
extern void fn_8022EE98();
extern void gxCanvasCreateDefault(void *, int, int);
extern int stricmp(char *, char *);
extern char *strstr(char *, char *);
__declspec(section ".sdata") extern char lbl_8055B868[];
__declspec(section ".sdata") extern char lbl_8055B870[];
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
        if (strstr(backgroundPath, lbl_8055B868 /* ".img" */) != (char *)0) {
            if (fn_8012C33C(backgroundPath) != 0) {
                *(int *)(group + 8) = gxGetImageArt(backgroundPath);
            } else {
                Abend_Log(lbl_8033D808 /* "UI: missing background %s" */, backgroundPath);
            }
        } else if (stricmp(backgroundPath, lbl_8055B870 /* "none" */) == 0) {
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
    fn_8022EE98();
    return arg0;
}
#pragma pop
extern void fn_802C2D94(void *);
extern void fn_802C4C80(void *);
extern void fn_802C2FC4(void *);
extern void fn_802C519C(void *);
extern void fn_80128668(void *);

#pragma cplusplus on
extern "C" void *fn_80217270(void *container, int shouldFree) {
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
        fn_802C2D94((char *)container + 0xC);
        if (*(void **)container != 0) fn_802C4C80(*(void **)container);
        if (*(void **)((char *)container + 4) != 0) fn_802C2FC4(*(void **)((char *)container + 4));
        if (*(void **)((char *)container + 8) != 0) fn_802C519C(*(void **)((char *)container + 8));
        if (shouldFree > 0) fn_80128668(container);
    }
    return container;
}
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void fn_8021734C(void *menuGroup) {
    register char *entry = (char *)menuGroup;
    register char *self = (char *)menuGroup;
    register int i = 0;
    Fn8021734CEntry *object;
    void *source;
    long value;
    void (*callback)(void);

    goto check;
loop:
    object = *(Fn8021734CEntry **)(entry + 0x30);
    object->update();
    if (*(int *)(self + 0x440) != 0) {
        object = *(Fn8021734CEntry **)(entry + 0x30);
        source = *(void **)((char *)object + 0x240);
        value = source ? *(long *)source : *(long *)((char *)object + 0x23C);
        fn_802368B4(value);
    }
    entry += 4;
    i++;
check:
    if (i < *(int *)(self + 0x430))
        goto loop;
    callback = *(void (**)(void))(self + 0x438);
    if (callback != 0)
        callback();
}
#pragma cplusplus on
#pragma dont_inline on
/* Screen-exit pass for a UI menu group (fn_802168F0 runs it when its menu loop ends):
 * runs the group's 0x43C callback, then walks the widgets back-to-front calling each
 * widget's vtable+0x10 handler, and finally sets the UI key-sound suppression flag. */
extern "C" void fn_802173F8(void *menuGroup) {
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
void fn_80217478(void) {

}

extern int fn_802368B4(int);
extern void suppressUiKeySound(void);
void fn_8021747C(void *menuGroup, void *callbackArg0, void *callbackArg1) {
    /* Invoke the menu group's notification callback (menuGroup+0x440) with two arguments, if set. */
    void (*notifyCb)(void *, void *) = ((struct UiMenuGroup *)menuGroup)->notifyCb;
    if (notifyCb != 0) {
        notifyCb(callbackArg0, callbackArg1);
    }
}

extern void UiGroup_SetCurrentWidget(void *, void **);
extern int fn_80218214(void *, int, int);
#pragma cplusplus on
extern "C" void UiGroup_PointerDown(void *menuGroup, int screenX, int screenY) {
    class Dummy {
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
        virtual void v13(int, int);
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual void v21();
        virtual void v22();
        virtual void v23();
        virtual int v24();
    };
    char *groupBase = (char *)menuGroup;
    int localX;
    int localY;
    int hitIndex;
    Dummy *widget;

    /* On pointer press, hit-test widgets to set the pressed widget, update selection, and notify it. */
    if (*(void **)(groupBase + 0x44C) == 0) {
        localX = screenX - *(int *)(groupBase + 0x454);
        localY = screenY - *(int *)(groupBase + 0x458);
        hitIndex = fn_80218214(menuGroup, localX, localY);
        widget = 0;
        if (hitIndex >= 0) widget = (Dummy *)*(void **)(groupBase + hitIndex * 4 + 0x30);
        *(void **)(groupBase + 0x44C) = widget;
        if (widget != 0 && widget->v24() != 0) {
            if (*(void **)(groupBase + 0x450) != widget)
                UiGroup_SetCurrentWidget(menuGroup, (void **)widget);
        } else {
            UiGroup_SetCurrentWidget(menuGroup, 0);
        }
        if (widget != 0) widget->v13(localX, localY);
    }
}
#pragma cplusplus off

#pragma cplusplus on
/* Delivers a pointer-release event (v14) to the held widget at group-local coordinates, then clears the held-widget slot. */
extern "C" void UiGroup_PointerUp(void *menuGroup, int screenX, int screenY) {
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
        virtual void v14(int, int);
    };
    char *groupBase = (char *)menuGroup;
    void *heldWidget = *(void **)(groupBase + 0x44C);
    int localX = screenX - *(int *)(groupBase + 0x454);
    int localY = screenY - *(int *)(groupBase + 0x458);
    if (heldWidget != 0) {
        ((HeldWidget *)heldWidget)->v14(localX, localY);
    }
    *(void **)(groupBase + 0x44C) = 0;
}
#pragma cplusplus off
void UiGroup_SetCurrentWidget(void *, void **);
int fn_80218214(void *, int, int);
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void UiGroup_PointerPress(void *menuGroup, int screenX, int screenY) {
    /* Second pointer-press handler: while no widget is being held, hit-test the
       group's widgets, hold the one under the pointer, move the menu onto it when it
       is selectable and not the current widget yet, and give it the press at the
       group-local position. */
    char *base = (char *)menuGroup;
    int localX;
    int localY;
    int hitIndex;
    UiWidget *widget;
    if (*(void **)(base + 0x44C) == 0) {
        localX = screenX - *(int *)(base + 0x454);
        localY = screenY - *(int *)(base + 0x458);
        hitIndex = fn_80218214(menuGroup, localX, localY);
        widget = 0;
        if (hitIndex >= 0) widget = (UiWidget *)*(void **)(base + hitIndex * 4 + 0x30);
        *(void **)(base + 0x44C) = widget;
        if (widget != 0 && *(void **)(base + 0x450) != widget) {
            if (widget->IsSelectable() != 0) {
                UiGroup_SetCurrentWidget(menuGroup, (void **)widget);
            }
        }
        if (widget != 0) {
            widget->v15(localX, localY);
        }
    }
}

extern "C" void UiGroup_PointerUpAlt(void *menuGroup, int screenX, int screenY) {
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
    /* Convert screen-space pointer position to group-local coordinates, track which
       widget the pointer is over (hovered, 0x448) with OnDeselected/OnSelected
       callbacks (v21/v20), constrained to the pressed widget (0x44C) while held, and
       deliver the move to that widget or the pressed one (v17). */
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
    int localX = screenX - *(int *)((char *)group + 0x454);
    int localY = screenY - *(int *)((char *)group + 0x458);
    int hitIndex = fn_80218214(menuGroup, localX, localY);
    UiHoverWidget *hitWidget = 0;
    UiHoverWidget *hoveredWidget;
    if (hitIndex >= 0) hitWidget = *(UiHoverWidget **)((char *)group + hitIndex * 4 + 0x30);
    if (*(UiHoverWidget **)((char *)group + 0x44C) != 0 && hitWidget != *(UiHoverWidget **)((char *)group + 0x44C)) hitWidget = 0;
    hoveredWidget = *(UiHoverWidget **)((char *)group + 0x448);
    if (hitWidget != hoveredWidget) {
        if (hoveredWidget != 0) hoveredWidget->OnHoverLeave();
        *(UiHoverWidget **)((char *)group + 0x448) = hitWidget;
        if (hitWidget != 0) hitWidget->OnHoverEnter();
    }
    if (hitWidget == 0) hitWidget = *(UiHoverWidget **)((char *)group + 0x44C);
    if (hitWidget != 0) hitWidget->OnPointerMove(localX, localY);
}
#pragma pop
extern "C" void UiGroup_NotifyHovered(void *menuGroup) {
    class Dummy_80217834 {
    public:
        virtual void m0();
        virtual void m1();
        virtual void m2();
        virtual void m3();
        virtual void m4();
        virtual void m5();
        virtual void m6();
        virtual void m7();
        virtual void m8();
        virtual void m9();
        virtual void m10();
        virtual void m11();
        virtual void m12();
        virtual void m13();
        virtual void m14();
        virtual void m15();
        virtual void m16();
        virtual void m17();
        virtual void call();
    };
    /* Invoke the +0x50 callback on the widget the pointer is over
     * (menuGroup+0x448), if there is one. */
    Dummy_80217834 *hoveredWidget = *(Dummy_80217834 **)((char *)menuGroup + 0x448);
    if (hoveredWidget != 0) hoveredWidget->call();
}
#pragma cplusplus off

#pragma cplusplus on
extern "C" void UiGroup_NotifyHoveredAlt(void *menuGroup) {
    class Dummy_80217854 {
    public:
        virtual void m0();
        virtual void m1();
        virtual void m2();
        virtual void m3();
        virtual void m4();
        virtual void m5();
        virtual void m6();
        virtual void m7();
        virtual void m8();
        virtual void m9();
        virtual void m10();
        virtual void m11();
        virtual void m12();
        virtual void m13();
        virtual void m14();
        virtual void m15();
        virtual void m16();
        virtual void m17();
        virtual void m18();
        virtual void call();
    };
    /* Invoke the hover callback (vtable +0x54) on the widget the pointer is over
     * (menuGroup+0x448), if there is one. */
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
extern "C" void fn_80217AC0(void *menuGroup) {
    /* Move menu selection to the previous eligible widget, scanning backward from the current one. */
    class Dummy {
    public:
        virtual int f0(); virtual int f1(); virtual int f2(); virtual int f3();
        virtual int f4(); virtual int f5(); virtual int f6(); virtual int f7();
        virtual int f8(); virtual int f9(); virtual int f10(); virtual int f11();
        virtual int f12(); virtual int f13(); virtual int f14(); virtual int f15();
        virtual int f16(); virtual int f17(); virtual int f18(); virtual int f19();
        virtual int f20(); virtual int f21(); virtual int f22(); virtual int f23();
        virtual int f24();
    };
    char *base = (char *)menuGroup;
    int scan;
    float threshold;
    int currentWidget;
    int i;
    currentWidget = *(int *)(base + 0x450);
    if (currentWidget != 0) scan = findWidgetIndex(menuGroup, (void *)currentWidget);
    else scan = 0;
    threshold = uiMenuZero;
    for (i = 0; i < *(int *)(base + 0x430) - 1; i++) {
        char *entry;
        void *widget;
        int eligible;
        scan--;
        entry = base + (((scan + *(int *)(base + 0x430)) %
                        *(int *)(base + 0x430)) * 4);
        widget = *(void **)(entry + 0x30);
        eligible = 0;
        if (*(unsigned char *)((char *)widget + 0x1A) != 0) goto eligible_yes;
        if (*(float *)((char *)widget + 0x20) >= threshold) goto eligible_yes;
        goto eligible_check;
    eligible_yes:
        eligible = 1;
    eligible_check:
        if (eligible != 0) {
            if (((Dummy *)widget)->f24() != 0 &&
                *(unsigned char *)((char *)widget + 0x1B) != 0) {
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
int fn_80217BC8(int *a, int *b) {
    return *a - *b;
}

#pragma scheduling invalid_target
void *fn_80217BD8(void *arg0, int key, int value) {
    /* Append a (key, value) pair to the sorted table at +0x4A0, keep it
       ordered by key, update the cached head at +0x498, and return &head. */
#define pairCount  0x494
#define headValue  0x498
#define pairArray  0x4A0
    char *base = (char *)arg0;
    int cnt;
    *(int *)(base + *(int *)(base + pairCount) * 8 + pairArray) = key;
    *(int *)(base + *(int *)(base + pairCount) * 8 + pairArray + 4) = value;
    cnt = *(int *)(base + pairCount) + 1;
    *(int *)(base + pairCount) = cnt;
    qsort(base + pairArray, cnt, 8, fn_80217BC8);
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
int fn_80217EC0(void *arg0, int arg1, int arg2) {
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

    if (count < 1) return;
    last = -1;
    keyIndex = 0;
    scan = (char *)arg0;
    for (; keyIndex < count; scan += 8, keyIndex++) {
        if (*(int *)((char *)arg0 + 0x498) == *(int *)(scan + 0x4A0))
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
            last = *(int *)(item + 8); deltaY = currentY - last;
            if (arg1 != 0) {
                direction = arg2 != 0 ? -1 : 1;
                if (deltaX * direction <= 10) goto next_candidate;
            } else {
                direction = arg2 != 0 ? -1 : 1;
                if (deltaY * direction <= 10) goto next_candidate;
            }
            if (arg1 != 0) {
                keyIndex = fn_800241CC(deltaY) - 10;
                keyIndex &= ~(keyIndex >> 31);
                direction = arg2 != 0 ? -1 : 1;
                score = deltaX * direction;
                score += keyIndex * 300;
            } else {
                keyIndex = fn_800241CC(deltaX) - 10;
                keyIndex &= ~(keyIndex >> 31);
                direction = arg2 != 0 ? -1 : 1;
                score = deltaY * direction;
                score += keyIndex * 300;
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
/* Move the menu selection to the neighbouring item on the left (MoveSelectionLeft):
 * ask fn_80217EC0 to pick the next X-axis candidate in that direction. */
void fn_802180B0(void *screen) { fn_80217EC0(screen, 1, 0); }

/* Move the menu selection to the neighbouring item on the right (MoveSelectionRight):
 * ask fn_80217EC0 to pick the next X-axis candidate in that direction. */
void fn_802180BC(void *screen) { fn_80217EC0(screen, 1, 1); }

extern int fn_80217EC0(void *, int, int);
/* MoveSelectionUp: ask fn_80217EC0 to pick the nearest eligible item above the
 * current one (Y axis, negative direction). */
void fn_802180C8(void *screen) { fn_80217EC0(screen, 0, 0); }

/* Move the menu selection to the nearest eligible item above the current one. */
void fn_802180D4(void *menu) { fn_80217EC0(menu, 0, 1); }

void fn_802180E0(void *menu, int index) {
    /* Sets the current menu selection to the key of the (key,value) pair at
     * `index` in the sorted table at +0x4A0 (count at +0x494); logs and returns
     * if the index is out of range. */
    extern void Abend_Log(const char *, ...);
    extern char lbl_8033D83C[];
    if (index < 0 || index >= *(int *)((char *)menu + 0x494)) {
        Abend_Log(lbl_8033D83C, index, *(int *)((char *)menu + 0x494));
        return;
    }
    *(int *)((char *)menu + 0x498) = *(int *)((char *)menu + 0x4A0 + index * 8);
}

/* Finds the index of the selected menu entry (+0x498) in the 8-byte entry table
 * starting at +0x4A0 (count at +0x494); logs and returns 0 if not found. */
int fn_80218120(void *arg0) {
    extern char lbl_8033D860[];
    extern void Abend_Log(const char *, ...);
    char *base = (char *)arg0;
    char *entry = (char *)arg0;
    int i;
    int count = *(int *)(base + 0x494);
    for (i = 0; i < count; entry += 8, i++) {
        if (*(int *)(base + 0x498) == *(int *)(entry + 0x4A0)) return i;
    }
    Abend_Log(lbl_8033D860);
    return 0;
}

/* Clear the menu group's current selection index (field at 0x498) to -1 (none). */
void fn_8021818C(void *group) {
    *(int *)((char *)group + 0x498) = -1;
}

#pragma cplusplus on
/* UiMenuGroup_setCurrentWidget: change the menu group's currently selected widget (+0x450), notifying the previous widget via OnDeselected (+0x38) and the new widget via OnSelected (+0x34). */
extern "C" void UiGroup_SetCurrentWidget(void *menuGroup, void **widget) {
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
extern "C" int fn_80218214(void *menuGroup, int x, int y) {
    struct Dummy {
        virtual int f0(); virtual int f1(); virtual int f2(); virtual int f3();
        virtual int f4(); virtual int f5(); virtual int f6(); virtual int f7();
        virtual int f8(); virtual int f9(); virtual int f10(); virtual int f11();
        virtual int f12(); virtual int f13(); virtual int f14(); virtual int f15();
        virtual int f16(); virtual int f17(); virtual int f18(); virtual int f19();
        virtual int f20(); virtual int f21(); virtual int f22(); virtual int f23();
        virtual int f24(); virtual int f25(); virtual int f26(int, int);
    };
    /* Scan menu widgets from back to front and return the index of the last eligible widget whose hit-test (slot 0x70) accepts (x, y), or -1. */
    char *entry;
    int index = *(int *)((char *)menuGroup + 0x430) - 1;
    entry = (char *)menuGroup + index * 4;
    while (index >= 0) {
        void *widget = *(void **)(entry + 0x30);
        if (*(unsigned char *)((char *)widget + 0x1B) != 0) {
            int isEligible = 0;
            if (*(unsigned char *)((char *)widget + 0x1A) != 0) goto eligible_yes;
            if (*(float *)((char *)widget + 0x20) >= 0.0f) goto eligible_yes;
            goto eligible_check;
        eligible_yes:
            isEligible = 1;
        eligible_check:
            if (isEligible != 0 && ((Dummy *)widget)->f26(x, y) != 0)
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
/* Find the index of a widget in a UiMenuGroup's widget array, or -1 if absent. */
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
int fn_8021832C(void *menuGroup) {
    /* RealName: UiMenuGroup_QueryPressedOrHovered */
    struct Fn8021832CObj *widget = *(struct Fn8021832CObj **)((char *)menuGroup + 0x44C);
    if (widget != 0) {
        return widget->Query();
    }
    widget = *(struct Fn8021832CObj **)((char *)menuGroup + 0x448);
    if (widget != 0) {
        return widget->Query();
    }
    return 0;
}

extern void selectPreviousMenuEntry(void *);
#pragma cplusplus on
extern "C" void fn_80218370(void *menuGroup) {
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
    void *entryObject;
    int foundActiveEntry;

    /* Update each menu widget, then ensure the selected entry still has an active/selectable object. */
    goto checkFirst;
firstLoop:
    ((Entry *)*(void **)(widgetCursor + 0x30))->update();
    widgetCursor += 4;
    widgetIndex++;
checkFirst:
    if (widgetIndex < *(int *)(groupBase + 0x430))
        goto firstLoop;

    entryCount = *(int *)(groupBase + 0x494);
    entryScan = groupBase;
    foundActiveEntry = 0;
    for (widgetIndex = 0; widgetIndex < entryCount; widgetIndex++, entryScan += 8) {
        if (*(int *)(groupBase + 0x498) == *(int *)(entryScan + 0x4A0)) {
            entryObject = *(void **)(entryScan + 0x4A4);
            if (*(unsigned char *)((char *)entryObject + 0x1B) != 0) {
                int matched = (*(unsigned char *)((char *)entryObject + 0x1A) != 0) ||
                              (*(float *)((char *)entryObject + 0x20) >= uiMenuZero);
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
extern "C" void fn_80218464(void *group) {
    /* Calls virtual slot 0x80 on each object pointer in the array at offset 0x30
     * of the group (count stored at offset 0x430). */
    char *cursor;
    int i = 0;
    char *base;
    base = (char *)group;
    cursor = base;
    while (i < *(int *)(base + 0x430)) {
        Dummy80218464 *obj = *(Dummy80218464 **)(cursor + 0x30);
        obj->f30();
        cursor += 4;
        i++;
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
extern "C" void fn_802184D0(void *group) {
    float threshold = 0.0f;
    char *cursor;
    int i;
    char *base;
    base = (char *)group;
    cursor = base;
    i = 0;
    for (; i < *(int *)(base + 0x430); cursor += 4, i++) {
        UiWidget *widget = *(UiWidget **)(cursor + 0x30);
        int call = 0;
        if (widget->shown != 0 || widget->offTimer >= threshold) {
            call = 1;
        }
        if (call != 0) {
            widget->v9();
        }
    }
}
#pragma cplusplus off
#pragma scheduling on
#pragma pop
extern float lbl_80563494, lbl_80563498;
extern int fn_80215228(void);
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
    } else if(fn_80215228() && !*(unsigned char *)((char*)base+0xde4)) {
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
int fn_8021885C(void *soundManager, int soundId) {
/* Return nonzero when this sound id's bit is clear in the manager's mute mask
 * (+0x464), i.e. the sound group is currently unmuted. */
#define SoundIdToMask fn_80216D14
    return (*(int *)((char *)soundManager + 0x464) & SoundIdToMask(soundId)) == 0;
#undef SoundIdToMask
}

extern int fn_80216D14(int);
extern void fn_802193C8(float);
/* Set the given sound-id bit on this sound manager and notify matching slots
 * (object at cursor+0x30 has mask at +0x238) via fn_802193C8; mark 0x46C if
 * more than 8 slots were notified. */
void fn_8021889C(void *arg0, int arg1, float arg2) {
    int mask = fn_80216D14(arg1);
    if (*(int *)((char *)arg0 + 0x464) & mask)
        return;
    {
        char *cursor;
        int called;
        int currentMask;
        int flags;
        int i;

        currentMask = fn_80216D14(arg1);
        flags = *(int *)((char *)arg0 + 0x464);
        cursor = (char *)arg0;
        called = 0;
        *(int *)((char *)arg0 + 0x464) = flags | currentMask;
        i = 0;
        goto check;
    loop:
        if (*(int *)((char *)arg0 + 0x464) &
            *(int *)((char *)*(void **)(cursor + 0x30) + 0x238)) {
            fn_802193C8(arg2);
            called++;
        }
        cursor += 4;
        i++;
    check:
        if (i < *(int *)((char *)arg0 + 0x430))
            goto loop;
        if (called > 8)
            *(char *)((char *)arg0 + 0x46C) = 1;
    }
}

extern void fn_80219358(float);
/* Unmute one sound id and notify each active sound slot when no other group still enables it. */
void fn_80218968(void *soundManager, int soundId, float fadeTime) {
    int bitMask = fn_80216D14(soundId);
    if (*(int *)((char *)soundManager + 0x464) & bitMask) {
        char *slotCursor;
        int notifiedCount;
        int currentMask;
        int flags;
        int i;

        notifiedCount = 0;
        currentMask = fn_80216D14(soundId);
        flags = *(int *)((char *)soundManager + 0x464);
        slotCursor = (char *)soundManager;
        i = 0;
        *(int *)((char *)soundManager + 0x464) = flags & ~currentMask;
        goto check;
    loop:
        if ((*(int *)((char *)soundManager + 0x464) &
             *(int *)((char *)*(void **)(slotCursor + 0x30) + 0x238)) == 0) {
            fn_80219358(fadeTime);
            notifiedCount++;
        }
        slotCursor += 4;
        i++;
    check:
        if (i < *(int *)((char *)soundManager + 0x430))
            goto loop;
        if (notifiedCount >= 8)
            *(char *)((char *)soundManager + 0x46C) = 1;
    }
}

#pragma dont_inline on
void fn_80218A34(void *group, int bitIndex) {
    /* Clear bitIndex in the group's mask and refresh child flags when no remaining mask bits overlap. */
    char *cursor;
    void *child;
    int i, one = 1;
    int mask = fn_80216D14(bitIndex);

    if (*(int *)((char *)group + 0x468) & mask) {
        mask = fn_80216D14(bitIndex);
        *(int *)((char *)group + 0x468) &= ~mask;
        cursor = (char *)group;
        i = 0;
        for (; i < *(int *)((char *)group + 0x430); cursor += 4, i++) {
            child = *(void **)(cursor + 0x30);
            if ((*(int *)((char *)group + 0x468) & *(int *)((char *)child + 0x238)) == 0) {
                *(unsigned char *)((char *)child + 0x1B) = one;
                if (*(unsigned char *)((char *)child + 0x1A))
                    *(unsigned char *)((char *)child + 0x234) = one;
            }
        }
    }
}
/* Sets a group disable-mask bit and disables/enqueues refresh for affected widgets. */
void fn_80218ADC(void *group, int bitIndex) {
    char *cursor;
    void *widget;
    int i, one = 1, zero = 0;
    int mask = fn_80216D14(bitIndex);
    if ((*(int *)((char *)group + 0x468) & mask) == 0) {
        mask = fn_80216D14(bitIndex);
        *(int *)((char *)group + 0x468) |= mask;
        cursor = (char *)group;
        i = 0;
        for (; i < *(int *)((char *)group + 0x430); cursor += 4, i++) {
            widget = *(void **)(cursor + 0x30);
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
/* Invoke a two-argument method (vslot 8) on each child object whose flag bits match the mask for the given index. */
extern "C" void fn_80218B88(void *container, int index, int arg2, int arg3, int arg4) {
    class Obj {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5();
        virtual void v8(int, int);
    };
    int mask = fn_80216D14(index);
    void **cursor = (void **)container;
    int i = 0;
    for (; i < *(int *)((char *)container + 0x430); cursor++, i++) {
        void *obj = *(void **)((char *)cursor + 0x30);
        if (mask & *(int *)((char *)obj + 0x238)) {
            ((Obj *)obj)->v8(arg2, arg3);
        }
    }
}
#pragma opt_lifetimes off
void fn_80218C14(void *arg0, int arg1, void *arg2) {
    const unsigned int *src = (const unsigned int *)arg2;
    unsigned int a;
    unsigned int b;
    unsigned int *dst = (unsigned int *)((char *)arg0 + arg1 * 0x3C + 0x6A0);
    unsigned int c;
    float z;
    float y;
    float x;
    float *fsrc = (float *)arg2;

    a = src[0];
    b = src[1];
    c = src[2];
    dst[0] = a;
    a = src[3];
    dst[1] = b;
    b = src[4];
    dst[2] = c;
    c = src[5];
    dst[3] = a;
    a = src[6];
    dst[4] = b;
    b = src[7];
    dst[5] = c;
    c = src[8];
    dst[6] = a;
    a = src[9];
    dst[7] = b;
    b = src[10];
    dst[8] = c;
    c = src[11];
    dst[9] = a;
    x = fsrc[12];
    dst[10] = b;
    y = fsrc[13];
    dst[11] = c;
    z = fsrc[14];
    ((float *)dst)[12] = x;
    ((float *)dst)[13] = y;
    ((float *)dst)[14] = z;
}
#pragma opt_lifetimes reset
/* Registers a child object in the parent's list and activates it if needed. */
extern "C" void fn_80218C98(void *parent, void **child, int arg2) {
    class Obj {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual int v3();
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
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual void v21();
        virtual void v22();
        virtual void v23();
        virtual int v24();
    };
    char *base = (char *)parent;
    Obj *obj = (Obj *)child;
    int count = *(int *)(base + 0x430);
    *(void **)(base + 0x30 + count * 4) = child;
    *(int *)(base + 0x430) = count + 1;
    if (obj->v24() != 0 &&
        *(int *)(base + 0x450) == 0 &&
        *(unsigned char *)(base + 0xDE4) != 0) {
        UiGroup_SetCurrentWidget(parent, child);
    }
    *(int *)((char *)obj + 0x238) = fn_80216D14(arg2);
    *(void **)((char *)obj + 0x2C) = parent;
    obj->v3();
}
extern "C" void fn_80218D54(void *menu, int widgetId) {
    class Obj {
    public:
        virtual int v0();
        virtual int v1();
        virtual int v2();
        virtual int v3();
        virtual int v4();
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
        virtual int v24();
    };
    char *base = (char *)menu;
    char *cursor = base;
    int i = 0;

    /* Find the first selectable child widget with matching id and set it as current. */
    while (i < *(int *)(base + 0x430)) {
        Obj *child = *(Obj **)(cursor + 0x30);
        if (child->v24() != 0 &&
            (*(Obj **)(cursor + 0x30))->v4() == widgetId) {
            UiGroup_SetCurrentWidget(menu, *(void ***)(base + i * 4 + 0x30));
            return;
        }
        cursor += 4;
        i++;
    }
}
#pragma cplusplus off
extern void fn_80214D50(int);
void playUiKeySound(void *menuGroup, int key) {
    /* Play the UI key sound for `key` unless the suppression flag is set: keys 0xD/0x113 use sound 2, 0x1B uses sound 3, the rest sound 0. */
    if ((unsigned char)gUiKeySoundSuppressed != 0) return;
    if (key == 0xD || (unsigned int)key == 0x113) fn_80214D50(2);
    else if ((unsigned int)key == 0x1B) fn_80214D50(3);
    else fn_80214D50(0);
}

#pragma dont_inline reset
extern int qsort(void *, int, int, int (*)(const void *, const void *), void *);
int fn_80217BC8(int *, int *);
typedef struct { unsigned int words[12]; float values[3]; } Fn80216D40Record;
