#include "revolution/MTX/mtxtypes.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern float sWorldScale;
extern float lbl_80563144;

extern void fn_80128668(void*);
/* Free a texture-resource list: clear its three header words, then delete it when deleteFlag > 0 (deleting-destructor style helper). */ void* destroyTextureResourceList(void* texList, int deleteFlag) {
    /* Reset the object's three 32-bit fields to 0, then free it when
     * shouldDelete > 0 (deleting-destructor style helper). */
    if (texList != 0) {
        if (texList != 0) {
            *(int *)texList = 0;
            *((int *)texList + 1) = 0;
            *((int *)texList + 2) = 0;
        }
        if (deleteFlag > 0)
            fn_80128668(texList);
    }
    return texList;
}

/* Returns the constant 16.0f world scale factor; drawCourseModel divides the car height by it for the Y offset. */
float getWorldScaleFactor(void) { return sWorldScale; }

/* No-op virtual-method stub in this unit's run of empty defaults: called during the world/object reset sequence but does nothing. */
/* No-op terrain-module hook of the world-teardown sequence: endWorldCommon calls it after the sound reset and before shutdownModPool; empty in this build. */ void noopTerrainWorldEndHook(void) {

}

/* Empty end-of-pass hook: updateStageDistanceAnims calls this after walking the nearby-object
 * lists (switching each object's animation on/off by distance).  Like the other
 * stubs of this unit it is linked in but does nothing in this build. */
/* Empty end-of-pass hook called by updateStageDistanceAnims after the nearby-object walk. */ void endStageDistanceAnimHook(void) {

}

/* No-op virtual-method default in this unit's run of empty stubs: reached only
 * through its owner's method table, where it intentionally does nothing. */
/* Unreferenced empty stub (blr only): linked in but never called in this build. */ void noopStub80204000(void) {

}

/* No-op virtual-method default in this unit's run of empty stubs: reached only
 * through its owner's method table, where it intentionally does nothing. */
/* Unreferenced empty default of the terrain unit's stub run: nothing calls it and no method table points at it, so it does nothing in this build. */ void noopTerrainUnreferencedStub(void) {

}

/* One of this unit's run of trivial virtual-method stubs (the class whose global
 * instance initTextureResourceDefaults registers for destruction): always answers 0/false.  No
 * code in the decomp calls it directly, so it is only reached through the
 * object's table of methods. */
/* Trivial virtual-method stub of this unit's default run: always answers 0/false, reached only through its owner's method table. */ int alwaysZeroInterfaceStub(void) {
    return 0;
}

/* Notification sink that ignores everything it is handed.  The stage-object code
 * forwards a notification to it as (message code, the notified object's
 * resource-getter at +0x34, the sender's field at +0x19C, the sender itself)
 * when that notification has no effect in this build: forwardStageObjectNotification forwards
 * straight here, and forwardNotifyToSink calls it through a three-argument function
 * pointer with the global resource manager in place of the sender. */
/* Notification sink that ignores everything it is handed. */ void ignoreNotifySink(s32 code, s32 resourceGetter, s32 senderValue, void *sender) {

}

/* Stage-load half of the dynamic-object spawner, empty in this build.
 * fn_801F973C(typeDef, params, flags) walks a type definition's object list
 * (links at +0x24) and calls each entry's create method (vtable at +0x108, slot
 * index 4) with a parameter record built from the entry's +0x30 / +0x54
 * transforms plus the caller's params; when bit 0 of flags is set it then
 * forwards (typeDef, params) here as well.  Runtime spawns pass flags 2
 * (fn_801FA7F4), so only the stage load -- initObjectResources -> createDynoObjectsFromList(list, 3)
 * over a resource's "objects" child -> createDynoObject -> fn_801F973C -- reaches
 * this hook, where the per-type extra setup would happen. */
/* Stage-load half of the dynamic-object spawner (fn_801F973C forwards here with bit 0 of flags set); empty in this build. */ void noopStageObjectLoadHook(void *typeDef, void *params) {

}

/* Terrain/solid module's stage-init hook: empty in this build.  The
 * SolBuilder/StaticGOB subsystem init (initStaticGobSubsystem) calls it last, once its
 * "race.res/obstacle.val" / "%s.trk/obstacle.val" / "tree.class.val" resource
 * names are logged, its 4-byte "SolBuilder" handle is allocated and its
 * GOB-flag event handler (applyStaticGobActiveEvent, event 0xC) is registered, handing it the
 * stage context it was given.  shutdownTerrainSolids is the matching (also empty) hook of
 * the teardown path shutdownStaticGobSubsystem, so this is where the terrain solids of a stage
 * would be built if this build did anything with them. */
/* Empty stage-init hook of the StaticGOB/SolBuilder subsystem (initStaticGobSubsystem). */ void stageSolBuildHookNoop(void *stageContext) {

}

/* Terrain/solid module's stage-shutdown hook: empty in this build, and the
 * counterpart of the init hook stageSolBuildHookNoop.  The SolBuilder/StaticGOB subsystem
 * shutdown (shutdownStaticGobSubsystem) calls it first, right after unregistering the GOB-flag
 * event handler applyStaticGobActiveEvent and before it drops the "SolBuilder" handle, frees
 * the sorted "StaticGOB tab" (staticGobIdTable) and clears the two static-object
 * lists (staticGobList / staticGobListDrawLast) -- i.e. where the stage's terrain solids
 * would be released. */
/* Empty stage-shutdown hook (shutdownStaticGobSubsystem); counterpart of stageSolBuildHookNoop. */ void shutdownTerrainSolids(void) {

}

/* Virtual stub that always reports the game loop inactive (0), so callers like runGameLoop and MSingle_DoEvent never see it stop their loops. */ int isGameActive(void) {
    /* One of this unit's run of trivial virtual-method stubs: it answers 0/false
     * and callers use it as an "active/running" flag that never actually stops
     * the loop (e.g. the main-loop checks in text_8023B764_/text_8000AC98_). */
    return 0;
}

/* World-setup guard stub: always answers 0, so initObjectResourcesIfIdle's "setup already active" check never fires. */ int isObjectSetupActive(void) {
    return 0;
}

/* Empty entry point of the terrain/solid (SolBuilder/StaticGOB) module -- the unit
 * that owns the stage init/shutdown hooks stageSolBuildHookNoop/shutdownTerrainSolids, the "setup
 * already active" guard isObjectSetupActive and the screen-ray ground probe probeGroundFromScreenRay.
 * Unlike its neighbours stageSolBuildHookNoop/shutdownTerrainSolids/isObjectSetupActive, which the world setup
 * calls, nothing in the game calls this one or takes its address, so it is one of
 * the module's defaults that is linked in but never reached. */
/* Empty, uncalled default entry of the terrain/solid SolBuilder module; never reached in this build. */ void noopSolBuilderDefaultEntry(void) {

}

/* Empty default of the terrain/solid (SolBuilder/StaticGOB) module, the run of
 * stubs that also holds the stage hooks stageSolBuildHookNoop/shutdownTerrainSolids and the screen-ray
 * ground probe probeGroundFromScreenRay.  It sits between the two unreferenced stubs of that
 * run -- like noopSolBuilderDefaultEntry nothing calls it or takes its address -- just before the
 * always-true enable flag debugDrawEnabledFlag, so the entry point stays empty here. */
/* Unreferenced empty default of the terrain unit's stub run (just before debugDrawEnabledFlag): nothing calls it and nothing takes its address, so it does nothing in this build. */ void noopTerrainUnreferencedStub2(void) {

}

/* Enable flag of the debug tree-volume/CPU-light draw pass: a constant stub that always answers 1/true, so the pass always runs. */ int debugDrawEnabledFlag(void) {
    /* A stub from the same run of virtual-method defaults as isGameActive/2C, but
     * this one always answers 1/true.  Callers use it as an enable flag (the debug
     * draw pass in text_802BC334_), so that path is always taken. */
    return 1;
}

/* "tedash.val" terrain debug viewer, view mode 5: draw one sampled grid cell in
 * world space.  forEachBrushCell() walks the brush area and calls the viewer's brush
 * callback applyBrushSample() for every bilinearly sampled cell; in mode 5 that
 * callback reports the sample here with the cell's world position (its grid
 * coordinates scaled by 2.0), inside the overlay begun by noopTerrainDebugViewerOpen() and
 * closed by noopTerrainDebugViewerClose().  The overlay draws nothing in this build, so this
 * hook ignores all three arguments. */
/* Terrain debug viewer (tedash.val) mode-5 brush-sample callback: reports one sampled grid cell's world position; empty overlay in this build. */ void drawDebugWorldPoint(s32 sample, f32 worldX, f32 worldY) {

}

/* "tedash.val" terrain debug viewer, view mode 5: open the world-space overlay
 * that the sampled cells are reported to (drawDebugWorldPoint) and closed by
 * noopTerrainDebugViewerClose().  forEachBrushCell() hands it the two opposite corners of the brush
 * area in world units -- corner0 (x,y) at grid cell (0,0) and corner1 (x,y) at
 * (width-1,height-1), each a pair of floats -- plus the far corner's unscaled
 * grid x.  The overlay draws nothing in this build, so all three are ignored. */
/* "tedash.val" terrain debug viewer, view mode 5: opens the world-space overlay reported to by the sampled cells (drawn via drawDebugWorldPoint); the overlay draws nothing in this build, so the brush corners and far grid x are ignored. */ void noopTerrainDebugViewerOpen(f32 *corner0, f32 *corner1, f32 farGridX) {

}

/* "tedash.val" terrain debug viewer, view mode 5: close the world-space overlay
 * noopTerrainDebugViewerOpen() opened for one brush pass.  forEachBrushCell() calls it once every
 * sampled cell of the brush area has been reported to drawDebugWorldPoint(), so this is
 * where the overlay would be flushed to the screen -- and, like the other two
 * hooks of that pass, it draws nothing in this build. */
/* Closes the tedash.val debug viewer's mode-5 world overlay after one brush pass; draws nothing in this build. */ void noopTerrainDebugViewerClose(void) {

}

/* Terrain/solid (SolBuilder) hook called once the stage's "track.sol" resource has
 * been applied to the static-object table.  applyTrackSol (run at the end of the
 * world setup, from WorldBeginCommon's sequence) looks up "track.sol", copies each
 * of its entries onto the static object whose id matches, frees the resource, then
 * calls this before walking the two static-object lists (staticGobList /
 * staticGobListDrawLast) to register the objects that no entry claimed -- i.e. where the
 * track's solid geometry would be built from the freshly loaded data.  It does
 * nothing in this build. */
/* Empty hook called by applyTrackSol after track.sol is applied to the static-object table, before unclaimed objects are registered. */ void noopTrackSolBuiltHook(void) {

}

extern int sScreenWidth;
extern int sScreenHeight;
extern float lbl_8055FC88;
extern float lbl_80563148;
extern float lbl_8056314C;
extern float lbl_80563150;
extern float lbl_80563154;
extern float lbl_80563158;
extern char lbl_8033BAD8[];
extern void PSVECNormalize(void *, void *);
extern void invalidateIndex(short *);
extern int queryGroundFromPoint(void *, void *, int, int);
extern void Abend_Log(const char *, ...);
extern double __fabs(double);
extern double lbl_80563160;
#pragma push
#pragma fp_contract on
/* Unbiased-ray-coordinate helper of the screen-ray ground probe: rebuilds an f32 coordinate from its
 * sign-flipped u32 bits via the 2^55 double bias trick (value | 0x43300000 exponent, minus the bias). */
static inline f32 coordFromBiasedBits(u32 value, f64 bias) {
    union { f64 d; u32 w[2]; } cvt;
    cvt.w[0] = 0x43300000;
    cvt.w[1] = value ^ 0x80000000;
    return (f32)(cvt.d - bias);
}
#pragma pop
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
s32 probeGroundFromScreenRay(Vec *outPos, Vec *outNormal, s16 *context, const f32 *m, s32 screenX, s32 screenY)
{
  s32 noHit;
  Vec dir;
  Vec pos;
  Vec hit;
  Vec orig;
  s32 info;
  s16 localContext;
  f32 x;
  f32 y;
  f32 z;
  f32 p;
  f32 q;
  f32 r;
  f32 b;
  f32 c;
  f32 dy;
  f32 dy_1;
  f32 dx;
  f32 scale;
  register f32 step;
  register f32 dist;
  register f32 minStep;
  register f32 maxDist;
  register f32 mult;
  u16 flagB;
  register f32 tol;
  s32 found;
  f32 temp;
  f32 temp2;
  f32 temp3;
  scale = ((f32) (sScreenWidth / 2)) / lbl_8055FC88;
  dx = (f32) (screenX - (sScreenWidth / 2));
  dy = -(f32) (screenY - (sScreenHeight / 2));
  temp2 = m[6] * scale;
  b = m[7] * scale;
  c = m[8] * scale;
  dir.x = temp2 + m[0] * dx + m[3] * dy;
  dir.y = b + m[1] * dx + m[4] * dy;
  dir.z = c + m[2] * dx + m[5] * dy;
  PSVECNormalize(&dir, &dir);
  if (context == 0)
  {
    context = &localContext;
  }
  step = 10.0f;
  tol = 0.0254f;
  dist = step;
  mult = 0.5f;
  maxDist = 10000000.0f;
  minStep = 0.01f;
  flagB = 0;
  for (;;)
  {
    f32 px;
    f32 py;
    f32 pz;
    found = 0;
    px = m[9] + (dir.x * dist);
    py = m[10] + (dir.y * dist);
    pz = m[11] + (dir.z * dist);
    orig.x = px;
    orig.y = py;
    orig.z = pz;
    pos.x = px;
    pos.y = py;
    pos.z = pz;
    invalidateIndex(context);
    noHit = queryGroundFromPoint(context, &pos, (s32) (&hit), (s32) (&info)) == 0;
    if (noHit == 0)
    {
      if (pos.y > orig.y)
      {
        found = 1;
        goto block11;
      }
      if (((f32) __fabs((f64) (pos.y - orig.y))) > tol)
      {
        if (flagB != 0)
        {
          step *= mult;
        }
        dist += step;
        goto block11;
      }
    }
    else
    {
      found = 1;
      block11:
      if (found != 0)
      {
        step *= mult;
        flagB = 1;
        dist -= step;
      }

      if (dist > maxDist)
      {
        noHit = 1;
        Abend_Log(lbl_8033BAD8, orig.x, orig.z);
      }
      else
        if (step > minStep)
      {
        continue;
      }
    }
    if (noHit == 0)
    {
      outPos->x = pos.x;
      outPos->y = pos.y;
      outPos->z = pos.z;
      if (outNormal != 0)
      {
        outNormal->x = hit.x;
        outNormal->y = hit.y;
        outNormal->z = hit.z;
      }
    }
    return noHit == 0;
  }

}
/* Empty scratch hook of this unit -- the stage/terrain module that owns the
 * screen-ray ground probe probeGroundFromScreenRay.  Its neighbours here are the no-op
 * handlers this module supplies where a caller expects a function: ignoreNotifySink
 * (the scratch handler the resource loader forwards to), noopStageObjectLoadHook (empty
 * stage-object handler) and drawDebugWorldPoint (debug world-point draw, empty in this
 * build).  No function in the game calls noopTerrainScratchHook, so this one is never even
 * reached; it does nothing either way. */
/* Empty, uncalled scratch hook of the terrain module; does nothing in this build. */ void noopTerrainScratchHook(void) {

}

/* Terrain-system hook that does nothing in this build.  It belongs to the run of
 * empty terrain defaults in this unit -- noopTerrainWorldEndHook (called from the world
 * teardown sequence), noopTerrainResetHook (end of world setup) and endStageDistanceAnimHook (end of
 * the per-frame animation pass) -- next to the screen-ray ground probe
 * probeGroundFromScreenRay and its "TERRAIN SYSTEM IS LYING: no terrain is really at %.2f,
 * %.2f" warning.  No function in the game calls it, so the terrain subsystem
 * simply leaves this entry point empty. */
/* Empty, uncalled default of the terrain unit's hook run; does nothing in this build. */ void noopTerrainDefaultHook(void) {

}

/* No-op reset hook of the terrain/environment module (the unit that owns the
 * screen-ray ground probe probeGroundFromScreenRay and its "TERRAIN SYSTEM IS LYING: no
 * terrain is really at %.2f, %.2f" warning, and whose global imap resource list
 * gNumberedTextureList is torn down by destroyTextureResourceList).  WorldBeginCommon (beginWorldCommon)
 * calls it at the end of the race/world setup, between the other subsystem
 * resets and the boot-progress checkpoint PumpSystemTasks; like the other empty
 * defaults of this unit it does nothing in this build. */
/* Empty reset hook of the terrain/environment unit; beginWorldCommon calls it at the end of race setup, it does nothing in this build. */ void noopTerrainResetHook(void) {

}

/* Virtual-method getter: returns the constant 0.0f (held in lbl_80563144).
 * Callers add it as a zero base to a computed value, e.g.
 * lbl_8055F98C = alwaysZeroVirtualGetter() + var_f17 (text_802AE588_). */
/* Terrain-module virtual getter: returns the constant 0.0f (lbl_80563144); callers add it as a zero base to a computed value. */ float alwaysZeroVirtualGetter(void) { return lbl_80563144; }

extern float sWorldScale;
extern float lbl_80563144;
