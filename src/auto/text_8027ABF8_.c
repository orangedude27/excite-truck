// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma push
#pragma small_data off
extern char gTeamRegistryBlock[];
#pragma pop
/* Global registry list of (key, value) entries, searched by key; its entries are
 * the TeamEntry records described in text_802A7BE8_.c. */
#define gTeamRegistry gTeamRegistryBlock
extern void *findRegistryEntryByKey(void *, void *);
#pragma push
#pragma small_data off
/* Look up item in the global registry table via findRegistryEntryByKey. */
/* Look up `item` by key in the global team registry (gTeamRegistry) via findRegistryEntryByKey. */ void lookupRegistryEntry(void *item) {
    findRegistryEntryByKey(gTeamRegistry, item);
}
#pragma scheduling invalid_target
/* Look an id up in the table of (id, value) pairs a global-registry entry (the
 * object lookupRegistryEntry hands back) carries: the pairs start at +0x30, eight bytes
 * apart, and their count sits at +0x88.  Returns the value stored with the id,
 * or 0 when the table holds no such id. */
/* Looks an id up in a registry entry's (id, value) pair table at +0x30 (count at +0x88); returns the value or 0. */ int findRegistryEntryById(void *table, int id) {
    int pairIndex;
    char *pair = (char *)table;
    for (pairIndex = 0; pairIndex < *(int *)((char *)table + 0x88); pair += 8, pairIndex++) {
        if (id == *(int *)(pair + 0x30))
            return *(int *)((char *)table + 0x34 + pairIndex * 8);
    }
    return 0;
}
/* Nonzero when the team entry's mode flag (TeamEntry +0xF0) is set. */
/* Return whether the team entry's mode flag (TeamEntry +0xF0) is set. */ int isTeamModeEnabled(void *entry) {
    return *(int *)((char *)entry + 0xF0) != 0;
}

/* Linked other-team id: TeamEntry.otherTeam (+0xF8) when TeamEntry.mode (+0xF0) is set, else -1. */ int getLinkedOtherTeamId(void *team) {
    /* Return the linked "other team" id (TeamEntry +0xF8) when the entry's mode
     * flag (+0xF0) is set, otherwise -1 for an inactive entry. */
    if (*(int *)((char *)team + 0xF0) == 0) {
        return -1;
    }
    return *(int *)((char *)team + 0xF8);
}

#pragma push
#pragma scheduling on
#pragma small_data off
int isLinkedTeamRegistered(const void *team) {
    /* Nonzero when this team entry's linked team id (TeamEntry +0xE8) is itself
       present as a key in the global registry list that lookupRegistryEntry searches. */
    return findRegistryEntryByKey((void *)gTeamRegistry, *(void **)((const char *)team + 0xE8)) != 0;
}
#pragma pop
/* Searches a global registry table (count at +0x30) for the entry whose first int equals key; returns it or NULL. */ void *findRegistryEntryByKey(void *table, void *key) {
    /* Search the global registry table (count at +0x30) for the entry whose first
       int field equals key; return that entry pointer, or NULL if not found. */
    void **cursor = (void **)table;
    int index;
    int count = *(int *)((char *)table + 0x30);
    for (index = 0; index < count; index++) {
        int *candidateKey = *(int **)cursor;
        if ((int)key == *candidateKey)
            return ((void **)table)[index];
        cursor++;
    }
    return (void *)0;
}

#pragma pop
