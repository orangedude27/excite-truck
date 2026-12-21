// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char gAlternateModeFlag;
extern int fn_80128668(void);
int deleteObjectIfFlagged(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Return the alternate gameplay/display mode flag (gAlternateModeFlag): gates the close-score scan, car-marker team display, AI stage-skill scaling and driver mode setup. */ char isAlternateModeEnabled(void) {
    return gAlternateModeFlag;
}

extern int lookupRegistryEntry(int);
extern int findRegistryEntryById(int, int);
extern void onClosestScoringPair(int, int);
extern int lbl_8055F638;
extern char lbl_804A3EE0[];
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
/* For each registry entry, find the other entry whose id is closest to its own and notify the closest-scoring pair when the score gap still exceeds the threshold. */ void notifyClosestScoringEntries(int unused) {
    /* Scans entries for close scores and notifies for pairs whose score distance exceeds a threshold. */
    char *entry;
    char *candidate;
    int i;
    int currentId;
    int closestId;
    int closestIndex;
    int j;
    int candidateId;
    int previousDistance;

    if ((unsigned char)gAlternateModeFlag != 0) {
        entry = lbl_804A3EE0;
        i = 0;
        while (i < *(int *)(lbl_804A3EE0 + 0x3EC)) {
            currentId = lookupRegistryEntry(*(int *)(entry + 0x94));
            candidate = lbl_804A3EE0;
            closestId = -1;
            closestIndex = -1;
            j = 0;
            while (j < *(int *)(lbl_804A3EE0 + 0x3EC)) {
                if (j != i) {
                    candidateId = *(int *)(candidate + 0x94);
                    if (closestId == -1 ||
                        ((previousDistance = findRegistryEntryById(currentId, closestId)),
                         findRegistryEntryById(currentId, candidateId) < previousDistance)) {
                        closestId = candidateId;
                        closestIndex = j;
                    }
                }
                candidate += 0x78;
                j++;
            }
            if (closestId != -1 && findRegistryEntryById(currentId, closestId) > lbl_8055F638)
                onClosestScoringPair(closestIndex, i);
            entry += 0x78;
            i++;
        }
    }
}
