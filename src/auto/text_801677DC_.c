#include <types.h>
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_80128668(void *); /* free(): release an allocation back to the heap */
/* Reset the object's three 32-bit fields to 0, then free it when
 * shouldDelete > 0 (deleting-destructor style helper). */
/* Global-destructor stub for roleEntryTable: zeroes its three int fields, then frees it via free() when shouldDelete > 0. */ void *destroyRoleEntryTable(void *object, s32 shouldDelete) {
    if (object != 0) {
        if (object != 0) {
            *(s32 *)object = 0;
            *((s32 *)object + 1) = 0;
            *((s32 *)object + 2) = 0;
        }
        if (shouldDelete > 0)
            fn_80128668(object);
    }
    return object;
}

/* Empty stub. */
/* No-op startup hook of the betarace manager: createBetamaster calls it at the end of construction (right before registerSceneObjects) to run whatever per-manager setup the original build needed; this build has nothing to do here. Its teardown counterpart is betamasterNoopTeardown, called by destroyBetaMaster. */ void noopBetamasterSetupHook(void) {}

/* No-op teardown hook of the betarace manager.  destroyBetaMaster calls it, together
 * with shutdownModelSubsystem, once the manager object is released; its counterpart on the
 * create side is noopBetamasterSetupHook (called by createBetamaster).  This build has nothing
 * to undo here. */
/* No-op teardown hook of the betamaster manager, called by destroyBetaMaster; create-side counterpart is noopBetamasterSetupHook. */ void betamasterNoopTeardown(void) {}

/* Empty stub. */
/* No-op reset hook of the betamaster manager: resetBetaMaster calls it first with the manager object; create/destroy counterparts are noopBetamasterSetupHook and betamasterNoopTeardown. */ void noopBetamasterResetHook(void) {}

/* Empty stub. */
/* No-op hook called by the race-finish update right after getRegisteredObject(car) when getRecordEntryCount() == 1; this build has nothing to do here. */ void noopSingleRecordFinishHook(void) {}

/* Empty stub. */
/* Empty no-op stub called at the end of updatePlayerLightColors; nothing to do in this build. */ void noopLightUpdateHook(void) {}

