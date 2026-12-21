/* Empty/default subsystem hooks that this build does not use: pool-element
 * constructor, init/teardown callbacks and a zero-returning query stub. */

/* No-op per-entry constructor for the 8-entry, 0x184-byte pool that
 * initTruckLightPool sets up at truckLightQueue via fn_8002F53C; entries need no
 * initialisation in this build. */
/* No-op subsystem init hook called from initTransientWorldSystems's setup sequence; does nothing in this build. */ void truckLightEntryCtor(void) {
}

/* No-op subsystem init hook, called from initTransientWorldSystems's setup sequence
 * alongside the other subsystem initializers; does nothing in this build. */
/* No-op subsystem init hook called from initTransientWorldSystems's setup sequence; does nothing in this build. */ void emptySubsystemInit(void) {
}

/* No-op subsystem init hook, called during the global startup sequence
 * (resetAllEffectSystems); does nothing in this build. */
/* No-op reset hook called from resetAllEffectSystems between the truck-effects init hook and track-effects update; does nothing in this build. */ void noopTrackEffectsResetHook(void) {
}

/* No-op stub: subsystem hook called during the global teardown sequence; does nothing in this build. */
/* No-op subsystem shutdown hook called from shutdownGameSubsystems; does nothing in this build. */ void emptySubsystemShutdown(void) {
}

/* No-op stub callback that reports zero. */
/* No-op subsystem query hook that reports zero; part of this file's unused-subsystem-hook group. */ int queryZeroStub(void) {
    return 0;
}

/* No-op placeholder hook alongside the other subsystem stubs in this group; does nothing in this build. */
void noopSubsystemPlaceholderHook(void) {
}

