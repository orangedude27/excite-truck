// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef long s32;
extern void** operatorNew(s32, void*);
extern char sCSubtaskTmgrName[];
extern char CSubtaskTmgrVtable[];
extern s32 fn_80128668(void);

#pragma scheduling invalid_target
/* Allocate the 4-byte "csubtasktmgr" challenge sub-task manager and install its vtable;
   only when the construction selector is 0 (both callers pass 0). */
/* Allocate the 4-byte csubtasktmgr challenge sub-task manager and install its vtable (only when selector is 0; both callers pass 0). */ void constructSubtaskTmgr(s32 selector) {
    void **manager;

    if (selector == 0) {
        manager = operatorNew(4, sCSubtaskTmgrName);
        if (manager != (void **)0) {
            *manager = CSubtaskTmgrVtable;
        }
    }
}
#pragma scheduling on
/* Empty hook: the close-score scan notifyClosestScoringEntries calls it with the index of an entry
 * and of the rival closest to it in score, once that best score gap still exceeds
 * the threshold at lbl_8055F638; the shipped game does nothing here. */
/* Empty hook: notifyClosestScoringEntries calls it with an entry's index and its closest-in-score rival's index when the best score gap exceeds the threshold; the shipped game does nothing. */ void onClosestScoringPair(s32 closestIndex, s32 entryIndex) {

}

/* CodeWarrior deleting-destructor helper: free object via Mem_freeObject (fn_80128668)
   when deleteFlag > 0, then return object. */
s32 deleteObjectIfDeleting26(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Base-class default for slot +0x0C of the sub-task manager interface, shared by
 * the "csubtasktmgr" vtable (CSubtaskTmgrVtable): reports zero ("not over").
 * The derived "chalsubtaskmgr" vtable (lbl_8032F760) overrides it with
 * reportChallengeOver. */
s32 reportChallengeOverStub(void) {
    return 0;
}

/* Default vtable stub for the sub-task manager query slots: always reports true (1). */
s32 alwaysReturnOne(void) {
    return 1;
}

/* Base-class default for slot +0x1C of the sub-task manager interface (CSubtaskTmgrVtable):
 * reports zero; the "chalsubtaskmgr" vtable overrides it with alwaysFalseStubE, which also returns 0. */
s32 subtaskManagerSlot1CStub(void) {
    return 0;
}

/* Base-class default for slot +0x10 of the sub-task manager interface, used only by
 * the "csubtasktmgr" vtable (CSubtaskTmgrVtable); the derived "chalsubtaskmgr"
 * manager overrides it with getChallengeSlotValue.  Reports no value (zero). */
s32 getChallengeSlotValueStub(void) {
    return 0;
}

/* Base-class default for slot +0x18 of the sub-task manager interface, shared by
 * the "csubtasktmgr" vtable (CSubtaskTmgrVtable) and the "chalsubtaskmgr" vtable
 * (lbl_8032F760): a notification neither manager shipped in this game acts on. */
/* Empty base-class default for slot +0x18 of the sub-task manager interface, shared by the csubtasktmgr and chalsubtaskmgr vtables. */ void subtaskManagerSlot18Stub(void) {

}

/* Base-class default for slot +0x20 of the sub-task manager interface, shared by
 * the "csubtasktmgr" vtable (CSubtaskTmgrVtable) and the "chalsubtaskmgr" vtable
 * (lbl_8032F760).  applyPendingDeityUpdates calls it on the current manager (sSubtaskManager)
 * once every queued timed entry has been applied -- a "wave finished" notice the
 * two managers shipped in this game both ignore. */
/* Empty wave-end notice for the sub-task manager interface; both shipped managers ignore it. */ void subtaskManagerWaveEndStub(void) {

}

/* Base-class default for slot +0x24 of the sub-task manager interface, shared by
 * the "csubtasktmgr" vtable (CSubtaskTmgrVtable) and the "chalsubtaskmgr" vtable
 * (lbl_8032F760).  fn_801B2910 calls it on the current manager (sSubtaskManager)
 * after it has cleared the timed-entry state and rebuilt the entry order -- a
 * "round reset" notice both managers shipped in this game ignore. */
/* Empty base-class handler for sub-task manager vtable slot +0x24, shared by the csubtasktmgr and chalsubtaskmgr vtables; fn_801B2910 calls it as a "round reset" notice both managers ignore. */ void subtaskManagerSlot24Stub(void) {

}

/* Default stub for vtable slot +0x28, shared by the csubtasktmgr and chalsubtaskmgr
   managers: reports zero (false / no result) for the dispatched query. */
s32 returnZeroVtableStub(void) {
    return 0;
}

