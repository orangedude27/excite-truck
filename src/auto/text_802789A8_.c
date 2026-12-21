/* Empty subsystem hooks from code that had no original source file: two no-op
 * slots in the main game/menu init sequence and one in its shutdown sequence. */

/* No-op subsystem init hook: called once in the main game/menu init sequence
 * (InitGameMenuSubsystems); this build leaves it empty. */
/* Empty game/menu subsystem init hook called from InitGameMenuSubsystems. */ void noopGameMenuInitHook(void) {}

/* No-op subsystem hook: called near the end of the main game/menu init
 * sequence (InitGameMenuSubsystems), after the scene handlers are registered. */
void noopSceneCallbackInitHook(void) {}

/* No-op subsystem hook: called during the game/menu shutdown sequence
 * (ShutdownGameMenuSubsystems), between the road-sound and scene-handler teardown steps. */
/* No-op subsystem hook called during the game/menu shutdown sequence, between the road-sound and scene-handler teardown steps; empty in this build. */ void menuShutdownEmptyHook(void) {}

