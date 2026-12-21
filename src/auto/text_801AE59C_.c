// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed long s32;

/* Default hook stub: reports zero. */
s32 zeroResultHook(void) {
    return 0;
}

/* No-op stub: does nothing and leaves its s32 return value unset. */
/* Empty default-hook stub (blr only): leaves its s32 return value unset, unlike sibling zeroResultHook which reports zero. */ s32 unsetResultHook(void) {
}

/* No-op stub: empty default handler with nothing to do. */
/* No-op teardown step in shutdownPhysicsModule; nothing to do. */ void emptyPhysicsTeardownHandler(void) {
}

/* No-op stub (empty function). */
/* No-op hook stub called during physics-module setup between initDriverSystem and registerWorldEventDebugDrawHandler. */ void noopPhysicsInitHook(void) {
}

