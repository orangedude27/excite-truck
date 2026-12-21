// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

f32 getGroundHeightAt(void *, f32, f32);

void resetPendingEntryCount(void);

/* Empty no-op step called by initCarPreviewSubsystem. */ void noopCarPreviewHook(void) {
    /* Empty stub (returns immediately). */
}

extern s32 resolveGroundSurface(void *, void *, s32, s32, s32, s32);
extern f32 PSVECDotProduct(const void *, const void *);
extern f32 __fabsf(f32);
extern double __fabs(double);
#pragma push
#pragma processor 750
s32 probeContact(f32 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0) {
    s32 original[3];
    f32 normal[3];
    f32 delta[3];
    f32 diffX;
    f32 diffY;
    f32 diffZ;
    f32 dot;
    original[0] = ((s32 *)arg0)[0];
    original[1] = ((s32 *)arg0)[1];
    original[2] = ((s32 *)arg0)[2];
    if (resolveGroundSurface((void *)arg4, arg0, (s32)original, (s32)normal, arg5, arg5) == 0)
        return 0;
    diffX = ((f32 *)arg1)[0] - ((f32 *)original)[0];
    diffY = ((f32 *)arg1)[1] - ((f32 *)original)[1];
    diffZ = ((f32 *)arg1)[2] - ((f32 *)original)[2];
    delta[0] = diffX;
    delta[1] = diffY;
    delta[2] = diffZ;
    dot = PSVECDotProduct(normal, delta);
    if ((f32)__fabs((double)dot) < farg0) {
        f32 valueZ = ((f32 *)arg1)[2];
        f32 valueY = ((f32 *)arg1)[1];
        f32 valueX = ((f32 *)arg1)[0];
        f32 ndot = -dot;
        ((f32 *)arg2)[0] = valueX + normal[0] * ndot;
        ((f32 *)arg2)[1] = valueY + normal[1] * ndot;
        ((f32 *)arg2)[2] = valueZ + normal[2] * ndot;
        ((f32 *)arg3)[0] = normal[0];
        ((f32 *)arg3)[1] = normal[1];
        ((f32 *)arg3)[2] = normal[2];
        return 1;
    }
    return 0;
}
#pragma pop
s32 resolveGroundSurface(void *, void *, s32, s32, s32, s32);
extern f32 lbl_80562E2C;
/* Reset a 16-bit index/value to -1 (the invalid-index sentinel). */
/* Resets a 16-bit index/value to -1, the invalid-index sentinel. */ void invalidateIndex(s16 *index) { *index = -1; }

/* Alternate tail-call entry point for the ground-height query: branches straight
 * to getGroundHeightAt with the caller's registers untouched, so callers pass the same
 * outGroundIndex / x / z arguments as the real query. */
/* Tail-call alias of getGroundHeightAt (alternate entry point, registers untouched). */ f32 getGroundHeightAtAlias(void) {
    return ((f32 (*)(void))getGroundHeightAt)();
}

/* No-op stub. */
/* Empty stub called by the terrain-chunk updaters with scale values; does nothing. */ void noopTerrainChunkScaleHook(void) {

}

/* Empty no-op step called by updateTerrainChunks. */ void noopTerrainChunkHook(void) {
    /* Empty stub (returns immediately). */
}

#pragma scheduling invalid_target
/* Ground height at world (x, z): builds the query point (x, 0, z), runs it through
   the ground lookup resolveGroundSurface (which resolves the tile under the point and
   interpolates its height) and returns the resulting Y; 0.0f when the query fails.
   outGroundIndex is the caller's optional 16-bit ground-info field, which the
   lookup clears before sampling (invalidateIndex resets the same field to -1);
   queryGroundHeight is this query with no field to clear. */
/* Return ground height (Y) at world (x,z) via resolveGroundSurface, clearing the caller's ground-index field; 0.0f on failure. */ f32 getGroundHeightAt(void *outGroundIndex, f32 x, f32 z) {
    f32 queryPos[3];
    f32 resultPos[3];
    queryPos[0] = x;
    queryPos[1] = 0.0f;
    queryPos[2] = z;
    if (((s32 (*)(void *, f32 *, f32 *, s32, s32))resolveGroundSurface)(outGroundIndex, queryPos, resultPos, 0, 0) != 0)
        return resultPos[1];
    return 0.0f;
}
/* Copy a 3-word vector and query resolveGroundSurface against it, passing the original pointer as context. */
/* Copy the 3-word query point so the callee cannot see the caller's original, then resolve the ground surface under it (context first, the untouched source point as the third argument). */ void probeGroundSurface(void *context, void *point) {
    struct Vec3 { s32 x, y, z; };
    struct Vec3 pointCopy = *(struct Vec3 *)point;
    ((s32 (*)(void *, void *, s32, s32, s32))resolveGroundSurface)(context, &pointCopy, (s32)point, 0, 0);
}
/* RealName: QueryRaycastFromPoint (tentative). Copies the 3-s32/vec point from srcPoint into a temp, then forwards to resolveGroundSurface with casted srcPoint and copied first component as extra arg. */
/* Ground probe: copy the point at srcPoint, then resolve the ground surface under it via resolveGroundSurface. */ void queryGroundFromPoint(void *context, void *srcPoint, s32 outPos, s32 outInfo) {
    struct { s32 a, b, c; } pointCopy;
    s32 x = *(s32 *)srcPoint;
    s32 y = *((s32 *)srcPoint + 1);
    pointCopy.a = x;
    pointCopy.b = y;
    pointCopy.c = *((s32 *)srcPoint + 2);
    resolveGroundSurface(context, &pointCopy, (s32)srcPoint, outPos, outInfo, x);
}
#pragma scheduling on
/* Query the ground at (worldX, hitPoint.Y, worldZ); resolveGroundSurface writes the hit position to hitPoint, the surface normal to normalOut and the type to typeOut. */ void raycastQuery(void *context, void *hitPoint, s32 normalOut, s32 typeOut, f32 worldX, f32 worldZ) {
    /* Query using point's Y with the given X/Z, forwarding to resolveGroundSurface. */
    f32 hitY = *(f32 *)((char *)hitPoint + 4);
    f32 queryPos[3];
    queryPos[0] = worldX;
    queryPos[1] = hitY;
    queryPos[2] = worldZ;
    ((s32 (*)(void *, void *, s32, s32, s32, f32))resolveGroundSurface)(context, queryPos, (s32)hitPoint, normalOut, typeOut, worldX);
}

s32 probeContact(f32 *, void *, void *, s32, s32, s32, f32);
extern f32 lbl_80562E30;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Two-stage contact probe: first test a shifted copy of the input position, then,
 * if that hits, test again from the resulting contact point. Returns 1 only when
 * both probes succeed, filling contactPoint and normalOut; handle identifies the
 * object for the second probe. */
s32 probeContactTwice(void *context, void *position, void *contactPoint, f32 *normalOut, s32 handle, f32 threshold) {
    f32 candidate[4];
    f32 candZ, candY, candX;
    volatile f32 *positionFloats = (volatile f32 *)position;
    candX = positionFloats[0];
    candY = positionFloats[1];
    candZ = positionFloats[2];
    candidate[0] = candX;
    candidate[2] = candZ;
    candidate[1] = candY - (lbl_80562E30 + threshold);
    if (probeContact(candidate, position, contactPoint, (s32)normalOut, (s32)context, 0, threshold) != 0) {
        candidate[0] = *(f32 *)contactPoint;
        candidate[1] = *((f32 *)contactPoint + 1);
        candidate[2] = *((f32 *)contactPoint + 2);
        if (probeContact(candidate, position, contactPoint, (s32)normalOut, (s32)context, handle, threshold) != 0) {
            return 1;
        }
    }
    return 0;
}
#pragma scheduling on
/* Return the ground height at world (x, z) for the given ground index, or 0.0f when the ground lookup fails. */
f32 QueryGroundHeightAtXZ(const s16 *groundIndexPtr, f32 worldX, f32 worldZ) {
    s16 groundIndex = *groundIndexPtr;
    f32 queryPos[3];
    f32 resultPos[3];
    queryPos[0] = worldX;
    queryPos[1] = 0.0f;
    queryPos[2] = worldZ;
    if (((s32 (*)(void *, void *, void *, s32, s32))resolveGroundSurface)(&groundIndex, queryPos, resultPos, 0, 0) != 0)
        return resultPos[1];
    return 0.0f;
}
#pragma push
#pragma scheduling on
void fn_801EA03C(s16 *arg0, void *arg1) {
    s16 index = *arg0;
    struct V { s32 a, b, c; } data = *(struct V *)arg1;
    register f32 v = 0.0f;
    *(f32 *)((char *)arg1 + 4) = v;
    ((s32 (*)(s16 *, struct V *, void *, s32, s32))resolveGroundSurface)(&index, &data, arg1, 0, 0);
}
/* QueryGroundPosAtXZ: Builds an XZ query position using the caller's X/Z and the input
 * position's Y (+4), copies the ground index from *indexPtr, and queries ground/height
 * info via resolveGroundSurface. */
void queryGroundPosAtXZ(s16 *indexPtr, void *position, s32 outPosition, s32 outIndex, f32 queryX, f32 queryZ) {
    s16 index = *indexPtr;
    f32 posY = *(f32 *)((char *)position + 4);
    f32 queryPos[3];
    queryPos[0] = queryX;
    queryPos[1] = posY;
    queryPos[2] = queryZ;
    ((s32 (*)(s16 *, f32 *, void *, s32, s32))resolveGroundSurface)(&index, queryPos, position, outPosition, outIndex);
}
/* Ground height at world X/Z: query point (x, 0, z) through resolveGroundSurface and return the resolved Y, or 0.0f if the query fails. */ f32 queryGroundHeight(f32 x, f32 z) {
    /* Query the ground height at world X/Z: build a 3D query point (x, 0, z), run it
     * through the ground-height lookup resolveGroundSurface and return the resolved Y coordinate;
     * returns 0.0f when the query fails. */
    f32 queryPos[3];
    f32 resultPos[3];
    queryPos[0] = x;
    queryPos[1] = 0.0f;
    queryPos[2] = z;
    if (((s32 (*)(void *, f32 *, f32 *, s32, s32))resolveGroundSurface)(0, queryPos, resultPos, 0, 0) != 0)
        return resultPos[1];
    return 0.0f;
}
#pragma scheduling on
/* Snap a 3-word world point to the ground: query the ground surface at a stack
 * copy of the point (so the input is not clobbered by the write-back) and store
 * the resolved (x, ground height, z) through the original point. */
void snapPointToGround(void *point) {
    struct Vec3i {
        s32 x;
        s32 y;
        s32 z;
    };
    struct Vec3i pointCopy = *(struct Vec3i *)point;

    ((s32 (*)(void *, void *, s32, s32, s32))resolveGroundSurface)(0, &pointCopy, (s32)point, 0, 0);
}

#pragma scheduling invalid_target
/* Copies a 3-word point and passes it with the original pointer to resolveGroundSurface (query id 0). */
/* Ground probe with no query context: copy the point, then resolve the ground surface under it via resolveGroundSurface. */ void queryGroundFromPointNoContext(void *point, s32 outPos, s32 outInfo) {
    struct { s32 a, b, c; } pointCopy;
    s32 firstWord = *(s32 *)point;
    s32 secondWord = *((s32 *)point + 1);
    pointCopy.a = firstWord;
    pointCopy.b = secondWord;
    pointCopy.c = *((s32 *)point + 2);
    resolveGroundSurface(0, &pointCopy, (s32)point, outPos, outInfo, firstWord);
}
#pragma scheduling on
/* Thunk: reset the active-entry count via resetPendingEntryCount, emptying the pending
 * value-accumulation queue (sActiveEntryCount / pendingEntryCount). */
/* Thunk: tail-call resetPendingEntryCount to empty the pending entry queue. */ void resetPendingEntryCountThunk(void) {
    resetPendingEntryCount();
}

/* Thunk: reset the ground-query active-entry count, emptying the pending value-accumulation queue. */
/* Tail-call thunk of clearPendingGroundEntries. */ void clearPendingGroundEntriesThunk(void) {
    clearPendingGroundEntries();
}

s32 queueGroundLayerInfluence(s32);
/* Thunk: normalize `flag` to a boolean and tail-call queueGroundLayerInfluence; the caller's x/z stay in f1/f2. */
/* Thunk: normalize `groundValue` to a boolean and tail-call queueGroundLayerInfluence; the caller's x stays in f1. */ void queueGroundInfluenceBool(s32 x, s32 groundValue) { ((void (*)(s32, s32))queueGroundLayerInfluence)(x, groundValue != 0); }

/* Thunk: apply pending accumulated values to all active entries. */
/* Thunk: tail-call flushPendingGroundEntries to apply pending ground values. */ void flushPendingGroundEntriesThunk(void) {
    flushPendingGroundEntries();
}

