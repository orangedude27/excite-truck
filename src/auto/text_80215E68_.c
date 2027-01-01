extern void UIWindow_HideGroupImpl(void);

#include <types.h>
static inline void drawUiWindowGroups_rotate(const f32 *m, f32 *out, const f32 *v) {
    if (out == v) {
        f32 x = v[2]*m[6] + (v[0]*m[0] + v[1]*m[3]);
        f32 y = v[2]*m[7] + (v[0]*m[1] + v[1]*m[4]);
        f32 z = v[2]*m[8] + (v[0]*m[2] + v[1]*m[5]);
        out[0] = x; out[1] = y; out[2] = z;
    } else {
        out[0] = v[2]*m[6] + (v[0]*m[0] + v[1]*m[3]);
        out[1] = v[2]*m[7] + (v[0]*m[1] + v[1]*m[4]);
        out[2] = v[2]*m[8] + (v[0]*m[2] + v[1]*m[5]);
    }
}

extern void *sPrimaryUiGroup;
extern s32 sUiFrameState;
extern u32 sPointerPictureArt;
extern u32 sUiDrawCallback;
extern void (*sUiFrameCallback)(void);
extern u8 sUiFadeActive;
extern u8 sUiFrameHookFlag;
extern u32 sWindowGroupTable[16];
extern s32 DrawList_beginFrame(void);
extern s32 drawUiWindowGroups(void);
extern s32 sScreenWidth, sScreenHeight;
extern void updateActiveUiWidgets(void);
extern void UiMenu_RenderChildren(void *);
extern void initDefaultViewMatrix(void *);
extern void setUiAnimEnabled(s32);
extern void DrawList_loadMatrix(void *);
extern void setSavedFadeColor(u32);
extern void DrawList_setViewport(s32, s32, s32, s32);
extern void HomeMenu_applySavedFade(s32);
extern void setCameraProjection(f32, f32, f32);
extern s32 isUiModeInactive(void);
extern s32 isE3DemoOptionSet(void);
extern s32 uiFrameNoopHook(void);
extern s32 DrawList_shutdown(void);
extern s32 endFrameFlush(void);
extern s32 updateFrameDeltaTime(void);
extern s32 processUiInput(void);
extern s32 initPadStates(void);
extern void updateUiGroupWidgets(void *);
extern s32 fn_802E97B4(void);
extern void renderUiFrame(void);
/* Vtable for the 0x18-byte objects in the 16-element pool at base+0x200:
 * deletePooledUiObjectWhenDeleting (delete) and the fn_80215Cxx methods. */
extern char sPooledUiRectVtable[];

/* One such 0x18-byte pooled object: +0x00 is the vtable pointer, +0x14 a cleared state word. */
typedef struct {
    /* 0x00 */ char *vtable;
    /* 0x04 */ char pad04[0x10];
    /* 0x14 */ s32 state;
} VtblObject;

extern s32 deletePooledUiObjectWhenDeleting(s32, s32);
extern char sPooledUiObjectArray[];
extern void __array_delete(void *, void *, s32, s32);
extern f32 sScreenFadeFactor;
extern s32 sUiFadeResult;
extern s32 destroyUiGroup(s32);
extern s32 Abend_Panic(const char *, ...);
extern char sDeletingUnmanagedWindowMsg[];
extern void updateUiGroup();
extern u32 gUiModeFlag;
extern char sSkipSpeakerRefreshFlag;
__declspec(section ".data") extern f32 s_floatEpsilon;
extern u32 sPointerScreenX;
extern u32 sPointerScreenY;


// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern s32 fn_80128668(void);
/* Scalar deleting destructor for a 0x18-byte pooled UI object: when deleteFlag is positive, free the object (fn_80128668, MemFreeRing source 3) and return it. */ s32 deletePooledObjectWhenDeleting(s32 object, s32 deleteFlag) {
    /* Return value unchanged; if non-zero and count is positive, call fn_80128668 as a side effect. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

#pragma scheduling invalid_target
/* Delete the array at sPooledUiObjectArray: 16 elements of 24 bytes each, using the deleting destructor deletePooledUiObjectWhenDeleting. */
/* Global destructor: deletes the 16-entry pooled UI object array with deletePooledUiObjectWhenDeleting. */ void deletePooledUiObjectArray(void) {
    __array_delete(sPooledUiObjectArray, deletePooledUiObjectWhenDeleting, 0x18, 0x10);
}
#pragma scheduling on
/* Deleting destructor for a pooled UI object: frees the object via the mode-3 pool allocator (fn_80128668) when it is non-null; returns it unchanged. */ s32 deletePooledUiObjectWhenDeleting(s32 object, s32 count) {
    /* Return value unchanged; if non-zero and count is positive, call fn_80128668 as a side effect. */
    if (object != 0 && count > 0) {
        fn_80128668();
    }
    return object;
}

#pragma scheduling invalid_target
/* Constructor for one pooled UI rect element (16 x 0x18 pool): install its vtable and clear the state word at +0x14. */ void initPooledUiRect(VtblObject *obj) {
    /* Pool element constructor: install the vtable pointer and clear the state word. */
    obj->vtable = sPooledUiRectVtable;
    obj->state = 0;
}
#pragma scheduling on
/* Return value if non-zero and count > 0 (side effect via Notify/Trigger); otherwise just return value. */
/* CodeWarrior deleting-destructor thunk for a global object: free the C++ object through the ring free helper (fn_80128668) when the delete flag is positive, then return it. */ s32 freeGlobalCppObjectOnDeleteFlag(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* If value is non-zero and count is positive, perform a side-effect callback; return value unchanged. */
/* At-exit destructor of the option screen's float-gauge object (the bss_160 object that fn_80215CF4 fills with initFloatGauge): the gauge owns no heap storage, so it only frees the block when a positive delete flag asks for it and always returns the pointer. */ s32 destroyFloatGauge(s32 gauge, s32 shouldDelete) {
    if (gauge != 0 && shouldDelete > 0) {
        fn_80128668();
    }
    return gauge;
}

extern s32 gxCanvasSwitch(s32);
extern s32 gxCanvasFillRect(s32, s32, s32, s32, s32);
extern s32 gxDefaultFillColor;
extern s32 getInputNibble(void);
extern char lbl_8033D768[];
extern char lbl_8033D774[];
#define OptionOneLabel lbl_8033D768 /* "OPTION 1" */
#define OptionTwoLabel lbl_8033D774 /* "OPTION 2" */
char *getOptionLabel(void *option) {
    // Return "OPTION 2" when the selector flag at +0x10 is set, otherwise "OPTION 1".
    if (*(s32 *)((u8 *)option + 0x10) != 0) return (char *)OptionTwoLabel;
    return (char *)OptionOneLabel;
}

/* Toggle the selector flag at +0x10 that getOptionLabel reads to choose between "OPTION 1" and "OPTION 2". */ void toggleOptionSelector(void *option) {
    /* Toggle the selector flag at +0x10 that getOptionLabel reads to choose
     * between "OPTION 1" and "OPTION 2". */
    *(u32 *)((u8 *)option + 0x10) ^= 1;
}

/* Toggle the option selector at +0x10: flip its low bit so getOptionLabel reports the other label (OPTION 1 <-> OPTION 2). */
/* Duplicate of toggleOptionSelector: flip the selector flag at +0x10 so getOptionLabel reports the other label (OPTION 1 <-> OPTION 2). */ void toggleOptionSelector2(void *option) {
    *(u32 *)((u8 *)option + 0x10) ^= 1;
}

/* Query stub in the option UI: always answers 1 (true) in this build. */
/* Query stub in the option UI: always answers 1 (true) in this build. */ u32 alwaysTrueOptionQueryStub(void) {
    return 1;
}

/* Query stub in the option UI: always answers 1 (true) in this build. */
/* Query stub in the option UI: always answers 1 (true) in this build. */ u32 optionQueryAlwaysTrueStub(void) {
    return 1;
}

/* Return the byte field at offset 0x08 of the option object. */ u8 getOptionByteFieldAt8(void *option) {
    /* Return the byte field at offset 0x08 of the option object. */
    return *(u8 *)((u8 *)option + 8);
}

/* Read and return the byte at the given pointer. */
/* Read and return the byte at the given pointer. */ u8 getOptionByteValue(u8 *value) {
    return *value;
}

#define getCurrentInputNibble getInputNibble
#pragma scheduling invalid_target
/* Returns 1 when the option entry is active (byte +0) and its input-type id (s32 +4) equals the high nibble of the current input word. */ s32 isOptionActiveForCurrentInput(const void *option) {
    /* True when the option entry is active (byte +0) and its input-type id (s32 +4)
     * equals the high nibble of the current input word. */
    s32 active = 0;
    if (*(const u8 *)option != 0 && *(const s32 *)((const u8 *)option + 4) == getCurrentInputNibble()) active = 1;
    return active;
}
#pragma scheduling on
#undef getCurrentInputNibble
/* Query stub in the option UI: always answers 1 (true) in this build. */
/* Query stub in the option UI: always answers 1 (true) in this build. */ u32 optionQueryAlwaysTrueStub2(void) {
    return 1;
}

/* Switch the current canvas to the given canvas state, then fill the rectangle
 * (x at +4, y at +8, width at +0xC, height at +0x10) with the default fill colour. */
void fillRectOnCanvas(void *rect, s32 canvasState) {
    s32 top;
    s32 left;

    gxCanvasSwitch(canvasState);
    top = *(s32 *)((u8 *)rect + 8);
    left = *(s32 *)((u8 *)rect + 4);
    gxCanvasFillRect(left, top, left + *(s32 *)((u8 *)rect + 0xC), top + *(s32 *)((u8 *)rect + 0x10), gxDefaultFillColor);
}

extern s32 UiMenuGroup_QueryPressedOrHovered();
extern void initDefaultViewMatrix(void *);
extern void DrawList_loadMatrix(void *);
extern void setCameraProjection(f32, f32, f32);
extern void gxDrawPictureAt(s32, s32, f32, f32, f32);
extern u32 sPointerScreenX;
extern u32 sPointerScreenY;
extern f32 sUiZeroAlpha;
extern f64 lbl_80563460;
extern f32 sUiProjNear;
extern f32 sUiProjFar;
extern f32 sUiProjFov;
extern f32 sViewCenterX;
extern f32 sViewCenterY;
#pragma push
#pragma scheduling invalid_target
#pragma fp_contract on
/* Draws the UI pointer picture at the pointer's screen position, centered to view coordinates, when a widget is pressed/hovered or the pointer art id is set. */ void drawUiPointerPicture(void)
{
  u8 viewMatrix[0x30];
  s32 widgetHandle;
  f32 x;
  f32 *xPtr;
  f32 y;
  if (sPrimaryUiGroup != 0)
  {
    widgetHandle = UiMenuGroup_QueryPressedOrHovered(sPrimaryUiGroup);
  }
  else
  {
    widgetHandle = 0;
  }
  if ((widgetHandle == 0) && (sPointerPictureArt == 0))
  {
    goto done;
  }
  setCameraProjection(sUiProjNear, sUiProjFar, sUiProjFov);
  initDefaultViewMatrix(viewMatrix);
  DrawList_loadMatrix(viewMatrix);
  x = (f32)(sPointerScreenX ^ 0x80000000u);
  x -= sViewCenterX;
  y = (f32)(sPointerScreenY ^ 0x80000000u);
  xPtr = &x;
  y = sViewCenterY - y;
  if (widgetHandle != 0)
  {
    gxDrawPictureAt(widgetHandle, 0, x, y, sUiZeroAlpha);
  }
  else
  {
    gxDrawPictureAt(sPointerPictureArt, 0, *xPtr, y, sUiZeroAlpha);
  }
  done:
  ;
}
#pragma pop
/* Run the shared renderUiFrame update/draw pass three times. */ void renderThreeUiFrames(void) {
    s32 passCount = 1;
    /* Run the shared update/draw pass three times. */
    do {
        renderUiFrame();
    } while (passCount++ < 3);
}

#define sPrimaryGroup     sPrimaryUiGroup
#define updateGroup       updateUiGroup
#pragma dont_inline on
/* Run the per-group update on every registered window group, skipping the primary group unless includePrimary is set and skipping empty slots. */ void updateAllUiGroups(s32 includePrimary) {
    /* Run the per-group update on every registered window group, skipping the
     * primary group unless includePrimary is set and skipping empty slots. */
    s32 slot;
    for (slot = 0; slot < 16; slot++) {
        void *group = ((void **)sWindowGroupTable)[slot];
        if (group != 0 && (includePrimary != 0 || group != sPrimaryGroup)) {
            updateGroup(group);
        }
    }
}
#undef sPrimaryGroup
#undef updateGroup

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma dont_inline reset
s32 drawUiWindowGroups(void)
{
  s32 i;
  u32 *p;
  u8 *obj;
  f32 matrix[12];
  f32 vec[3];
  f32 pos[3];
  f32 x;
  f32 y;
  f64 d;
  u32 raw;
  void (*callback)(void);
  p = sWindowGroupTable;
  for (i = 0; i < 16; i++, p++)
  {
    if ((*p) != 0)
    {
      if (1)
      {
        ((void (*)(void *)) updateActiveUiWidgets)((void *) (*p));
      }
    }
  }

  callback = (void (*)(void)) sUiDrawCallback;
  if (callback != 0)
  {
    callback();
  }
  setSavedFadeColor(0xFF0000FF);
  DrawList_setViewport(0, 0, sScreenWidth, sScreenHeight);
  HomeMenu_applySavedFade(2);
  p = sWindowGroupTable;
  for (i = 0; i < 16; i++, p++)
  {
    if ((*p) != 0)
    {
      obj = (u8 *) (*p);
      DrawList_setViewport(0, 0, sScreenWidth, sScreenHeight);
      initDefaultViewMatrix(matrix);
      setCameraProjection(sUiProjNear, sUiProjFar, sUiProjFov);
      raw = *((u32 *) (obj + 0x454));
      x = -((f32) ((s32) raw));
      raw = *((u32 *) (obj + 0x458));
      ;
      vec[0] = x;
      vec[1] = (f32) (((((unsigned long long) ((s32) raw)) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFu);
      vec[2] = 0.0f;
      drawUiWindowGroups_rotate(matrix, pos, vec);
      matrix[9] += pos[0];
      matrix[10] += pos[1];
      matrix[11] += pos[2];
      DrawList_loadMatrix(matrix);
      setUiAnimEnabled(obj == sPrimaryUiGroup);
      UiMenu_RenderChildren(obj);
    }
  }

  setUiAnimEnabled(1);
}
#pragma pop
extern s32 PumpAndPopPointerEvent(void *);
extern s32 sScreenWidth, sScreenHeight;
extern f32 sPointerScaleWidth, sPointerScaleHeight;
extern void UiGroup_PointerUp(void *,s32,s32), UiGroup_PointerUpAlt(void *,s32,s32), UiGroup_PointerDown(void *,s32,s32), UiGroup_PointerPress(void *,s32,s32), UiGroup_PointerMove(void *,s32,s32);
extern void UiGroup_NotifyHovered(void *), UiGroup_NotifyHoveredAlt(void *);
extern s32 isInputPending(void), readLatestKey(void);
extern void UiGroup_ProcessKey(void *,u16);
/* Poll pointer events, scale to screen coords, dispatch to the primary UI group's widgets, then route key input to it. */ s32 processUiInput(void) {
    s32 event[6];

    /* Poll pointer events, scale to screen coords, dispatch to active UI object, then handle key input. */
    if (PumpAndPopPointerEvent(event)) {
        s32 x = (s32)((sPointerScaleWidth * (f32)event[1]) / (f32)sScreenWidth);
        s32 y = (s32)((sPointerScaleHeight * (f32)event[2]) / (f32)sScreenHeight);
        sPointerScreenX = x;
        sPointerScreenY = y;
        if (sPrimaryUiGroup) {
            switch (event[0]) {
            case 0: UiGroup_PointerUp(sPrimaryUiGroup, x, y); break;
            case 1: UiGroup_PointerUpAlt(sPrimaryUiGroup, x, y); break;
            case 2: UiGroup_PointerDown(sPrimaryUiGroup, x, y); break;
            case 3: UiGroup_PointerPress(sPrimaryUiGroup, x, y); break;
            case 4: UiGroup_PointerMove(sPrimaryUiGroup, x, y); break;
            case 7: UiGroup_NotifyHovered(sPrimaryUiGroup); break;
            case 8: UiGroup_NotifyHoveredAlt(sPrimaryUiGroup); break;
            }
        }
    }
    if (isInputPending()) {
        s32 key = readLatestKey();
        if (sPrimaryUiGroup) UiGroup_ProcessKey(sPrimaryUiGroup, key);
    }
}

#pragma dont_inline reset

/* Runs one UI frame: advance delta time, run the frame callback, poll input, update all UI groups, then render if the UI frame state was unchanged and no fade is active. */ void runUiFrame(void) {
    /* Run one UI frame: process input, update active UI, and render if the frame state is unchanged. */
    s32 savedFrameState = sUiFrameState;
    updateFrameDeltaTime();
    if (sUiFrameCallback != NULL) sUiFrameCallback();
    processUiInput();
    if (sPrimaryUiGroup != 0) initPadStates();
    updateAllUiGroups(0);
    if (sPrimaryUiGroup != 0) {
        updateUiGroupWidgets(sPrimaryUiGroup);
    }
    if (savedFrameState == (s32)sUiFrameState) {
        if ((s32)sUiFadeActive == 0) renderUiFrame();
        fn_802E97B4_PLACEHOLDER();
    }
}

// Renders one UI frame: run render/update steps, optionally the frame callback and extra update pass.
/* Render one UI frame: draw window groups and pointer, run the optional frame hook, then flush. */ void renderUiFrame(void) {
    DrawList_beginFrame();
    drawUiWindowGroups();
    drawUiPointerPicture();
    if (isUiModeInactive() == 0) {
        isE3DemoOptionSet();
    }
    if (sUiFrameHookFlag != 0) {
        uiFrameNoopHook();
    }
    DrawList_shutdown();
    endFrameFlush();
}

extern u32 gUiModeFlag;
/* Getter for the UI mode flag byte: callers read *(u8 *)returned (0 or nonzero) to tell which UI mode is active. */
/* Getter for the UI mode flag byte: callers read *(u8 *)returned (0 or nonzero) to tell which UI mode is active. */ u32 *getUiModeFlag(void) {
#define kUiModeFlag gUiModeFlag
    return &kUiModeFlag;
#undef kUiModeFlag
}

#pragma scheduling invalid_target
/* Clears a 16-entry state array and related counters/flags to zero. */
/* Clear the UI window-group state: zero the 16-entry group table, primary group, pending counters and frame callback. */ void resetUiWindowGroupState(void) {
    int index;
    sPrimaryUiGroup = 0;
    for (index = 0; index < 16; index++) {
        sWindowGroupTable[index] = 0;
    }
    sPointerPictureArt = 0;
    sUiDrawCallback = 0;
    sUiFrameCallback = 0;
}
/* Empty teardown hook for the UI window-group subsystem; shutdownUISubsystem calls it to back down what resetUiWindowGroupState set up. */ void shutdownUiWindowGroupSubsystem(void) {
}

extern char sWidgetWindowAllocName[];
extern char sWindowTableFullMsg[];
extern void *operatorNew(s32, const char *);
extern void *UiGroup_Init(void *, s32, s32, s32, s32, s32, s32);
#pragma push
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
/* Allocate and initialize a 0xDE8-byte widget/window object, register it in
 * the 16-entry window table (sWindowGroupTable), or report if the table is full. */
/* Allocate a 0xDE8-byte "WidgetWindow" object, initialize it via UiGroup_Init, and register it in the 16-entry sWindowGroupTable; panic if the table is full. */ void *createWidgetWindow(s32 backgroundPath, s32 originX, s32 originY, s32 width, s32 height, s32 extra) {
    const char *allocName = (const char *)sWidgetWindowAllocName;
    void *group = operatorNew(0xDE8, allocName);
    s32 slot;
    if (group != 0)
        group = UiGroup_Init(group, backgroundPath, originX, originY, width, height, extra);
    for (slot = 0; slot < 16; slot++) {
        if (sWindowGroupTable[slot] == 0) {
            sWindowGroupTable[slot] = (u32)group;
            return group;
        }
    }
    Abend_Panic((const char *)&sWindowTableFullMsg);
    return 0;
}
#pragma small_data off
/* Remove a window pointer from the managed window table and destroy it, or log an error if it is not found. */
/* Removes a window from the 16-entry window table and destroys it; panics when the window is not registered. */ void destroyWidgetWindow(u32 window) {
    s32 slot;
    for (slot = 0; slot < 16; slot++) {
        u32 entry = sWindowGroupTable[slot];
        if (entry == window) {
            ((void (*)(u32, s32))destroyUiGroup)(window, 1);
            sWindowGroupTable[slot] = 0;
            return;
        }
    }
    Abend_Panic((const char *)(void *)&sDeletingUnmanagedWindowMsg);
}
#pragma small_data on
/* Request a fade/transition: store the requested result and signal the fade loop to proceed. */
/* Request a fade/transition: store the requested result and signal the fade loop to proceed. */ void requestFade(s32 result) {
    sUiFadeResult = result;
    sUiFadeActive = 1;
}

/* Thunk for UIWindow_HideGroup: tail-forwards (window, groupId, fadeTime) unchanged to the hide-group implementation UIWindow_HideGroupImpl. */
/* Hide-group method entry: tail-forwards (window, groupId, fadeTime) unchanged to UIWindow_HideGroupImpl. */ void uiWindowHideGroupThunk(void) {
    UIWindow_HideGroupImpl();
}

/* Show-group method entry: forwards (window, groupId, fadeTime) straight through to UIWindow_ShowGroupImpl. */ void uiWindowShowGroup(void) {
    /* Callback trampoline: forward to the sound-manager notification handler. */
    UIWindow_ShowGroupImpl();
}

/* UIWindow_IsGroupVisible: forward (window, groupId) to the window's hidden-group
 * test; returns nonzero when the group's bit is clear in the +0x464 mask. */
/* UIWindow_IsGroupVisible: forward (window, groupId) to the window's hidden-group test; returns nonzero when the group's bit is clear in the +0x464 mask. */ s32 uiWindowIsGroupVisible(s32 window, s32 groupId) {
    #define UIWindow_TestGroupVisibility testUiGroupVisibility
    return UIWindow_TestGroupVisibility((void *)window, groupId);
    #undef UIWindow_TestGroupVisibility
}

/* UIWindow_EnableGroup: forward to the group-enable method (UiGroup_EnableSoundGroup), which
 * clears the group's disabled bit and re-marks its child widgets as active. */
/* UIWindow_EnableGroup: forward to UiGroup_EnableSoundGroup, which clears the group's disabled bit and re-marks its child widgets as active. */ void uiWindowEnableGroup(void) {
    UiGroup_EnableSoundGroup();
}

/* UIWindow_DisableGroup: forward to the group-disable method (UiGroup_DisableSoundGroup), which
 * sets the group's disabled bit and clears its child widgets' active flags. */
/* Disable-group method entry: forwards (window, groupId) straight through to UiGroup_DisableSoundGroup. */ void uiWindowDisableGroup(void) {
    UiGroup_DisableSoundGroup();
}

/* UIWindow_DispatchToGroup: forward (window, groupId, arg1, arg2) unchanged to
 * dispatchUiGroupSound, which picks the child widgets of that group by the
 * group's bit in their sound mask and invokes their virtual sound handler. */
void uiWindowDispatchToGroup(void) {
    dispatchUiGroupSound();
}

extern void *sPrimaryUiGroup;
/* UIGetActiveWindow: return the currently active UI window (NULL when none). */
/* UIGetActiveWindow: returns the currently active UI window group (NULL when none). */ void* getPrimaryUiGroup(void) {
    return sPrimaryUiGroup;
}

/* uiGroup_AddWidgetThunk - register a child widget under a menu group: forward (parent, child, id) to the add-child implementation. */ void uiGroup_AddWidgetThunk(void *parent, void *child, int id) {
    #define UIWindow_AddChild UiGroup_AddWidget
    /* UIWindow_AddChild: register a child widget under this parent window;
     * forward (parent, child, id) to the add-child implementation. */
    UIWindow_AddChild(parent, (void **)child, id);
    #undef UIWindow_AddChild
}

extern s32 getModeExitRequest(void);
extern void playUiSound(s32);
extern void resumeTimer(void);
extern void gxResetFrameCopyState(s32);
extern void getPointerPosition(void *, void *, void *);
extern void heapFrameCheckpoint(void);
extern void appendUiAnimeNode(void);
extern void updateUiGroupWidgetsAndNotify(void *);
extern void UiGroup_Notify(void *, s32, f32 *, f32);
extern void updateTimerState(void);
extern void updateUiAnimationClock(s32);
extern f32 getFrameDeltaTime(void);
extern void clearUiAnimeDirectionFlag(void);
extern void setUiAnimeDirectionFlag(void);
extern void exitUiGroup(void *);
extern void emptyUiGroupPostCloseHook(void *);
extern void removeUiAnimeTailNode(void);
extern void pauseTimer(void);
extern f32 sFadeMinDuration, sFadeInputCutoff;
extern f32 s_floatEpsilon;
extern double __fabs(double);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma dont_inline on
/* Drive a UI menu group's whole screen: fade it in over fadeDurations[0], pump the UI
 * loop (widgets, input, draw) until the mode-exit flag is set, then fade it out over
 * fadeDurations[1] and restore the previous primary group.
 * Returns the fade result: 0, or -1 if a mode exit interrupted the screen. */
s32 runUiGroupScreen(void *menuGroup) {
    f32 fadeDurations[2];
    s32 pointerStateFlags;   /* pointer button/state flags from getPointerPosition */
    void *previousGroup;
    f32 fadeOut;
    f32 __repair_phase_f29;   /* 1 / fadeInDuration: fade-in progress per second */
    f32 fadeIn;
    f32 __repair_phase_f28;   /* 1 / fadeOutDuration: fade-out decay per second */
    f32 reservedF31;
    f32 reservedF30;
    f32 duration;
    s32 animeNotified;
    s32 belowZero;
    s32 previousState = sUiFrameState;
    sUiFrameState = previousState + 1;
    if (getModeExitRequest() != 0) return -1;
    /* 0xDE4: group's sound-only flag - when set, play the UI start sound instead of resuming the game timer (and later skip pauseTimer). */
    if (*(u8 *)((u8 *)menuGroup + 0xDE4) != 0) playUiSound(5);
    else resumeTimer();
    gxResetFrameCopyState(0);
    *(u8 *)&gUiModeFlag = 1;
    getPointerPosition(&sPointerScreenX, &sPointerScreenY, &pointerStateFlags);
    previousGroup = sPrimaryUiGroup;
    fadeDurations[0] = sUiZeroAlpha;
    sPrimaryUiGroup = menuGroup;
    fadeDurations[1] = sUiZeroAlpha;
    appendUiAnimeNode();
    updateUiGroupWidgetsAndNotify(menuGroup);
    UiGroup_Notify(menuGroup, 0, fadeDurations, sUiZeroAlpha);
    heapFrameCheckpoint();
    sUiFadeActive = 0;
    if (previousGroup != 0) sUiFadeResult = 0;
    UiGroup_PointerMove(sPrimaryUiGroup, sPointerScreenX, sPointerScreenY);
    updateFrameDeltaTime();
    updateFrameDeltaTime();
    duration = fadeDurations[0] > 0.01f ? fadeDurations[0] : 0.01f;
    __repair_phase_f29 = 1.0f / duration;
    fadeIn = (f32)__fabs(fadeDurations[0]) <= s_floatEpsilon ? 1.0f : 0.0f;
    animeNotified = 0;
    sScreenFadeFactor = fadeIn;
    while (sUiFadeActive == 0) {
        updateTimerState();
        if (sPrimaryUiGroup != 0) {
            void (*cb)(void *) = *(void (**)(void *))((u8 *)sPrimaryUiGroup + 0x434);
            if (cb != 0) cb(sPrimaryUiGroup);
            if (fadeIn < 1.0f) {
                UiGroup_Notify(sPrimaryUiGroup, 1, fadeDurations, fadeIn);
            } else {
                if (animeNotified == 0) {
                    animeNotified = 1;
                    updateUiAnimationClock(0);
                }
                UiGroup_Notify(sPrimaryUiGroup, 2, fadeDurations, 1.0f);
            }
        }
        if (fadeIn < 0.65f) {
            while (isInputPending() != 0) readLatestKey();
        }
        runUiFrame();
        fadeIn += __repair_phase_f29 * getFrameDeltaTime();
        sScreenFadeFactor = fadeIn < 1.0f ? fadeIn : 1.0f;
        if (getModeExitRequest() != 0) {
            sUiFadeResult = -1;
            break;
        }
    }
    getModeExitRequest();
    if (sUiFadeResult == -1) clearUiAnimeDirectionFlag();
    else setUiAnimeDirectionFlag();
    UiGroup_Notify(menuGroup, 0, fadeDurations, 0.0f);
    duration = fadeDurations[1] > 0.01f ? fadeDurations[1] : 0.01f;
    __repair_phase_f28 = 1.0f / duration;
    fadeOut = (f32)__fabs(fadeDurations[1]) <= s_floatEpsilon ? 0.0f : 1.0f;
    sScreenFadeFactor = fadeOut;
    if (*(u8 *)&sSkipSpeakerRefreshFlag == 0) playUiSound(4);
    else *(u8 *)&sSkipSpeakerRefreshFlag = 0;
    for (;;) {
        belowZero = 0.0f > fadeOut;
        fadeOut = belowZero ? 0.0f : fadeOut;
        sScreenFadeFactor = fadeOut;
        if (getModeExitRequest() != 0) {
            sUiFadeResult = -1;
            break;
        }
        if (fadeDurations[1] > 0.0f) {
            updateTimerState();
            if (sPrimaryUiGroup != 0) UiGroup_Notify(sPrimaryUiGroup, 3, fadeDurations, fadeOut);
        }
        updateAllUiGroups(1);
        renderUiFrame();
        if (0.0f == fadeOut) break;
        fadeOut -= __repair_phase_f28 * getFrameDeltaTime();
        updateFrameDeltaTime();
    }
    renderThreeUiFrames();
    sUiFadeActive = 0;
    exitUiGroup(menuGroup);
    sPrimaryUiGroup = previousGroup;
    if (previousGroup != 0) {
        UiGroup_PointerMove(previousGroup, sPointerScreenX, sPointerScreenY);
        if (*(u8 *)((u8 *)menuGroup + 0xDE4) == 0) emptyUiGroupPostCloseHook(sPrimaryUiGroup);
    }
    removeUiAnimeTailNode();
    if (*(u8 *)((u8 *)menuGroup + 0xDE4) == 0) pauseTimer();
    return sUiFadeResult;
}
#pragma pop

extern char sSkipSpeakerRefreshFlag;
/* Raise the one-shot flag that suppresses the next playUiSound(4) speaker-volume
   refresh during the screen update; the update clears the flag once consumed. */
void requestSpeakerRefreshSkip(void) {
#define sSkipSpeakerRefresh sSkipSpeakerRefreshFlag
    sSkipSpeakerRefresh = 1;
#undef sSkipSpeakerRefresh
}

/* Return the current screen-transition fade/progress factor, ramped by the transition update and read elsewhere (e.g. as "time") to scale fade and animation alpha. */ f32 getScreenFadeFactor(void) { return sScreenFadeFactor; }

