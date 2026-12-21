// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
extern f32 getPlayerProgress(s32);
extern void stepSceneWithoutEBContext(void);
extern void drawWeatherLayer(void);
extern void stepSceneWithEBContext(s32);
extern void setModelColor(s32);
extern void setSavedFadeColor(s32);
extern void setViewScaleRange(f32, f32, f32);
extern f32 gCachedFovRadians;
extern f32 defaultFovDegrees;
extern f32 degToRadFactor;
extern f32 fixedNearPlane;
extern f32 fixedFarPlane;
extern f32 distantFarPlane;
extern f32 distantFovRadians;
extern f32 getPlayerNearPlane(void);
extern f32 getPlayerFarPlane(s32);
extern int setCameraProjection(f32, f32, f32);
extern f32 lbl_80562E58;
extern f32 lbl_80562E5C;
extern u8 gViewActive;
extern u8 gViewSettings[5];
extern char gFixedViewMode;

#pragma dont_inline on
/* Convert the stored field-of-view angle (defaultFovDegrees, 61.5 degrees) to radians and cache it in gCachedFovRadians for the camera projection setup. */
/* Convert defaultFovDegrees (61.5) to radians and cache the result in gCachedFovRadians for camera projection. */ void cacheDefaultFovRadians(void) {
    f32 angleRadians = defaultFovDegrees;
    angleRadians = degToRadFactor * angleRadians;
    gCachedFovRadians = angleRadians;
}

#pragma processor 750
void refreshCameraProjection(s32 playerIndex, f32 fov) {
    #pragma scheduling 603
    /* Refresh the projection/view parameters: when the camera/scene mode flag is
     * clear, use this player's stored near/far planes and the supplied FOV; when
     * set, fall back to the fixed near/far constants and the cached FOV. */
    f32 nearPlane;
    if ((u8)gFixedViewMode == 0) {
        nearPlane = getPlayerNearPlane();
        setCameraProjection(nearPlane, getPlayerFarPlane(playerIndex), fov);
        return;
    }
    setCameraProjection(fixedNearPlane, fixedFarPlane, gCachedFovRadians);
}
void refreshCameraProjectionForPlayer(s32 playerIndex, f32 fov) {
    #pragma scheduling invalid_target
    /* Refresh the camera projection from the player's stored near/far planes
     * (config +0x4C/+0x50) and the supplied FOV. */
    f32 nearPlane = getPlayerNearPlane();
    f32 farPlane = getPlayerFarPlane(playerIndex);
    setCameraProjection(nearPlane, farPlane, fov);
}
#pragma dont_inline off

#pragma dont_inline reset
/* Recompute the derived scale, then refresh the projection/FOV view parameters with the fixed near/far/fov constants. */
/* Scene-init camera setup: refresh the cached default FOV, then apply the wide projection (near 1.0, far 1000.0, FOV 67.5 deg). */ void setupSceneCameraProjection(void) {
    cacheDefaultFovRadians();
    setCameraProjection(fixedNearPlane, distantFarPlane, distantFovRadians);
}
/* Empty no-op step called by endWorldCommon. */ void noopWorldEndHook(void) {
    /* Empty stub (returns immediately). */
}

extern s32 classifyCurrentEventValue(s32);
extern void setCameraScaleMultiplier(f32);
extern f32 fixedFovRadians;
#pragma push
#pragma processor 750
#pragma scheduling on
/* Reset the view to defaults on reinit: store the 2250.0 default camera scale (into both the view-settings float and the camera-scale multiplier), derive the mode flag from the event-id query, apply the fixed near/far/fov projection, clear the fixed-view flag and mark the view active. */ void resetViewToDefaults(s32 *eventIdPtr) {
    /* Initialize the EB scene context when the view is reset: store the default
     * 2250.0 scale, derive a mode flag from the event-id query, configure the
     * projection (near/far/fov) and set the camera-mode/active flags. */
    f32 defaultScale = 2250.0f;
    f32 nearPlane, farPlane, fovAngle;
    s32 modeFlag;
    *(f32 *)gViewSettings = defaultScale;
    setCameraScaleMultiplier(defaultScale);
    modeFlag = (unsigned int)__cntlzw(classifyCurrentEventValue(*eventIdPtr) - 2) >> 5;
    nearPlane = fixedNearPlane;
    farPlane = *(f32 *)gViewSettings;
    fovAngle = fixedFovRadians;
    ((signed char *)gViewSettings)[4] = (signed char)modeFlag;
    setCameraProjection(nearPlane, farPlane, fovAngle);
    gFixedViewMode = 0;
    gViewActive = 1;
}
#pragma pop
/* Prepare the EB context subordinate resource lists, or run the fallback cleanup. */
/* Thunk: tail-call initSceneMaterials, the scene-init material-list step of beginWorldCommon. */ void initSceneMaterialsThunk(void) {
    initSceneMaterials();
}

/* Thunk: tail-calls clearSceneMaterialLists during world-end shutdown. */ void clearSceneMaterialsThunk(void) {
    /* Tail-call thunk that clears the EB context material lists. */
    clearSceneMaterialLists();
}

/* Set the saved fade color: opaque black when the view-mode flag at gViewSettings+4 is set, otherwise opaque light lavender (0xFFC9C9EA). */ void setFadeColorByViewMode(void) {
    /* Set the UI fill color: opaque black when the flag at gViewSettings+4 is set, otherwise opaque light lavender (0xFFC9C9EA). */
    if (gViewSettings[4] != 0)
        setSavedFadeColor(0xFF000000);
    else
        setSavedFadeColor(0xFFC9C9EA);
}

/* Deactivate the view (endWorldCommon): restore the lavender model color and black fade color, set the view scale range to [0, 100] with current 0, and clear gViewActive. */ void deactivateView(void) {
    /* Set a UI draw color/alpha and scale, and clear the active flag. */
#define uiScaleZero lbl_80562E58
#define uiScaleDefault lbl_80562E5C
#define uiActive gViewActive
    setModelColor(0xC9C9EB);
    setSavedFadeColor(0xFF000000);
    setViewScaleRange(uiScaleZero, uiScaleDefault, uiScaleZero);
    uiActive = 0;
#undef uiScaleZero
#undef uiScaleDefault
#undef uiActive
}

/* Thunk: update all active scene objects in the context. */
/* Tail-call thunk of frameCachedSubsystems. */ void frameCachedSubsystemsThunk(void) {
    frameCachedSubsystems();
}

/* Per-frame scene step: save the player's view value (config +0x34), refresh the camera projection, step the UI-only scene case (stepSceneWithoutEBContext), refresh projection again, draw the weather layer, refresh projection, then step the EB scene (stepSceneWithEBContext) with param. */ void stepSceneFrame(s32 drawList, s32 param) {
    /* Save the current entity's progress, reset/update scene state, then
       restore progress and advance the scene with the given parameter. */
    f32 savedProgress = getPlayerProgress(-1);
    refreshCameraProjection(-1, savedProgress);
    stepSceneWithoutEBContext();
    refreshCameraProjectionForPlayer(-1, savedProgress);
    drawWeatherLayer();
    refreshCameraProjection(-1, savedProgress);
    stepSceneWithEBContext(param);
}

/* Return the camera/scene fixed-view-mode flag gFixedViewMode: when set, callers use fixed projection constants and scene context 2; cleared by resetViewToDefaults. */ char isFixedViewMode(void) {
    /* Returns the camera/scene mode flag byte gFixedViewMode. When set, callers
     * pick the fixed projection constants and scene context [2] instead of the
     * player-driven FOV and scene context [1]; cleared by resetViewToDefaults when the
     * view is reinitialized. */
    return gFixedViewMode;
}

/* Refresh this player's camera projection using their current progress value. */ void updateCameraProjectionFromProgress(s32 playerIndex) {
    /* Reads this player's current progress value (left in f1) and updates the scene state with it. */
    f32 progress = getPlayerProgress(playerIndex);
    refreshCameraProjection(playerIndex, progress);
}

