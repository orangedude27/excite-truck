// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed long s32;

/* No operation. */
/* No-op stub; called from createHybrid when the hybrid feature is disabled. */ void noopHybridDisabledHook(void) {}

/* No-op racer hook: callers hand it the Hybrid's attached racer object while
 * rebinding the active driver, but this build leaves the hook empty. */
void noopRacerRebindHook(int racerObject) {
    (void)racerObject;
}

/* Stubbed notification hook.  destroyHybrid (the hybridVtable object's destructor)
 * calls it while tearing the object down, but only when the query isHybridFeatureEnabled
 * reports the feature enabled -- which it never does in this build, so this
 * no-op is dead. */
/* No-op teardown hook; called by destroyHybrid only when the hybrid feature is enabled (dead in this build). */ void noopHybridTeardownHook(void) {}

/* No operation. */
/* No-op reset hook; called from resetHybridDriver. */ void noopHybridResetHook(void) {}

/* No operation. */
/* No-op hook; called at the end of notifyChild after the child's virtual notification. */ void noopChildNotifiedHook(void) {}

/* No operation. */
/* No-op hook at the end of queryHybridOffset's child offset query. */ void noopHybridOffsetQueryHook(void) {}

/* No-op body of the hybrid vtable slot +0x40, reached through the tail-call alias
 * noopHybridSlot40Alias; the slot does nothing in this build. */
void noopHybridSlot40Hook(void) {}

/* Default/stub query hook: always reports false (zero) to the callers that gate optional callbacks on it. */
/* Stub query hook (hybrid vtable slot): always reports the feature disabled. */ s32 isHybridFeatureEnabled(void) {
    return 0;
}

