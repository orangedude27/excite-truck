// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include "types.h"

extern s32 gReputationSaveBuf[];
void MemcardRegisterChunk(s32, s32, void*, s32, void*);
void *fn_80128668(void *);
/* Resets three 32-bit fields of an object to zero and, when shouldFree is positive, frees it via fn_80128668. */
/* Static destructor of the second global object built by initStaticGlobalLists: clears its three header words and, when shouldFree > 0, returns the block to the ring heap. */ void *destroyStaticGlobalObject2(void *object, s32 shouldFree) {
    void *result = object;
    if (object != (void*)0) {
        if ((object != (void*)0) && (object != (void*)0)) {
            *(s32*)object = 0;
            *(s32*)((s8*)object + 4) = 0;
            *(s32*)((s8*)object + 8) = 0;
        }
        if (shouldFree > 0) {
            fn_80128668(result);
        }
    }
    return result;
}

/* Resets the three 32-bit fields of a container to zero and, when shouldFree
 * is positive, frees the container itself. */
/* Destructor of the first global object registered by initStaticGlobalLists: zeroes its three header words and, when shouldFree > 0, frees the block. */ void *destroyStaticGlobalObject1(void *globalObject, s32 shouldFree) {
    if (globalObject != 0) {
        if (globalObject != 0) {
            *(s32 *)globalObject = 0;
            *((s32 *)globalObject + 1) = 0;
            *((s32 *)globalObject + 2) = 0;
        }
        if (shouldFree > 0)
            fn_80128668(globalObject);
    }
    return globalObject;
}

#pragma scheduling on
typedef s32 (*InitFn)(s32, s32, void *, s32, s32);
#pragma scheduling invalid_target
#pragma scheduling on
/* Register the 12-byte "Rep0" memcard chunk (reputation save record) backed by gReputationSaveBuf, with no callback. */ void registerReputationRecord(void) {
    /* Register a 12-byte memcard record (cookie "Rep0" = 0x52657030, type 0)
     * backed by the zero-initialized buffer gReputationSaveBuf, with no callback. */
    MemcardRegisterChunk(0x52657030, 0, (void *)gReputationSaveBuf, 0xC, 0);
}
#pragma scheduling reset
/* Reserved no-op reputation-system shutdown hook called from ShutdownGameMenuSubsystems; does nothing in this build. */ void shutdownGameReputation(void) {
    return;
}

/* Return the player's Game Reputation Rating (always 0 in this build). */ s32 getReputationRating(void) {
    /* Return the player's Game Reputation Rating (0 = none earned yet). */
    return 0;
}

