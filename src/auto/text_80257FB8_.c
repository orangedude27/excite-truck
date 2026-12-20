// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int getTutorialLevel(void);
extern int countTutorialContests(void);
extern void findTutorialContest(int);
extern int countChallengeElements(void);
#pragma push
#pragma scheduling invalid_target
#pragma dont_inline on
/* Return the tutorial contest index at which the running total of "challenge" elements reaches the configured tutorial level, or 0 if it never does. */ int findTutorialContestIndex(void) {
    /* Return the tutorial contest index at which the running total of "challenge"
     * elements reaches the configured tutorial level, or 0 if it never does. */
    int tutorialLevel = getTutorialLevel();
    int contestCount = countTutorialContests();
    int challengeTotal = 0;
    int contestIndex = 0;
    while (contestIndex < contestCount) {
        findTutorialContest(contestIndex);
        challengeTotal += countChallengeElements();
        if (tutorialLevel <= challengeTotal) return contestIndex;
        contestIndex++;
    }
    return 0;
}
#pragma pop

__declspec(section ".sdata") extern int gSavedMenuIndex;
extern void setActiveWindowMenuIndex(int);
extern void hideActiveWindowGroup(int);
extern void disableActiveWindowGroup(int);
extern void showActiveWindowGroup(int);
#pragma push
#pragma use_lmw_stmw off
void updateChallengeProgressUI(void) {
    /* Challenge-progress menu callback: for each tutorial level, select its contest,
       hide the row's three UI groups, then show the completed/current/locked group
       depending on the running challenge total vs the tutorial level, and disable
       rows beyond the level. */
    int tutorialLevel;
    int contestCount;
    int challengeTotal;
    int level;
    int challengeCount;
    setActiveWindowMenuIndex(gSavedMenuIndex);
    tutorialLevel = getTutorialLevel();
    contestCount = countTutorialContests();
    challengeTotal = 0;
    for (level = 0; level < contestCount; level++) {
        findTutorialContest(level);
        challengeCount = countChallengeElements();
        hideActiveWindowGroup(level + 10);
        hideActiveWindowGroup(level + 14);
        hideActiveWindowGroup(level + 18);
        if (tutorialLevel <= challengeTotal) {
            disableActiveWindowGroup(level + 1);
            showActiveWindowGroup(level + 18);
        } else if (tutorialLevel > challengeTotal + challengeCount) {
            showActiveWindowGroup(level + 10);
        } else {
            showActiveWindowGroup(level + 14);
        }
        challengeTotal += challengeCount;
    }
}
#pragma pop
extern int getActiveWindowMenuIndex(void);
extern int gSavedMenuIndex;
/* Cache the active UI window's menu index (getActiveWindowMenuIndex) into the global at gSavedMenuIndex. */
/* UI callback: cache the active window's menu index into gSavedMenuIndex and return 0. */ int saveActiveWindowMenuIndex(void) {
    gSavedMenuIndex = getActiveWindowMenuIndex();
    return 0;
}

typedef struct {
    int v[5];
} MenuHeader;

typedef struct {
    void *label;
    int type;
    void *value;
    int flags;
    int id;
} MenuEntry;

typedef struct {
    MenuHeader header;
    int pad;
    MenuEntry entries[7];
    MenuHeader footer;
} MenuArgs;

extern int getCurrentIdentSlot(void);
extern int startTutorialChallenge(int);
extern int runDescriptorUiFlow(void *, int, int, int);
extern int lbl_8055F368;
extern MenuHeader gChallengeMenuHeader;
extern MenuHeader lbl_802FA610;
extern int sEmptyItemLabel, dbgEmptyLabel, sEmptyLabel;
extern int lbl_8055C238, lbl_8055C240, lbl_8055C248, lbl_8055C250;
extern void uiAnimeScriptGetSetValue(void);
extern void updateChallengeProgressUI(void);
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma dont_inline findTutorialContestIndex
void fn_8025812C(void) {
    MenuArgs args;
    int result, previous, current;
    MenuHeader hdr, ftr;

    lbl_8055F368 = findTutorialContestIndex();
    current = getCurrentIdentSlot();
    if (((int *)&gSavedMenuIndex)[1] != current) {
        int old = *(volatile int *)&lbl_8055F368;
        ((volatile int *)&gSavedMenuIndex)[1] = current;
        *(volatile int *)&gSavedMenuIndex = old;
    }

    args.entries[0].value = (void *)updateChallengeProgressUI;
    args.entries[0].label = &sEmptyLabel;
    args.entries[0].type = 8;
    args.entries[0].flags = 0;
    args.entries[0].id = 0;

    args.entries[1].type = 0;
    args.entries[1].label = &lbl_8055C238;
    args.entries[1].value = 0;
    args.entries[1].flags = 0;
    args.entries[1].id = 0;

    args.entries[2].type = 0;
    args.entries[2].label = &lbl_8055C240;
    args.entries[2].value = 0;
    args.entries[2].flags = 1;
    args.entries[2].id = 0;

    args.entries[3].label = &lbl_8055C248;
    args.entries[3].type = 0;
    args.entries[3].value = 0;
    args.entries[4].label = &lbl_8055C250;
    args.entries[3].id = 0;

    args.entries[4].type = 0;
    args.entries[3].flags = 2;
    args.entries[4].value = 0;
    args.entries[4].flags = 3;
    args.entries[4].id = 0;

    args.entries[5].type = 6;
    args.entries[5].label = &sEmptyItemLabel;
    args.entries[5].value = 0;
    args.entries[5].flags = -1;
    args.entries[5].id = 0x1b;

    args.entries[6].type = 8;
    args.entries[6].label = &dbgEmptyLabel;
    args.entries[6].value = (void *)uiAnimeScriptGetSetValue;
    args.entries[6].flags = 2;
    args.entries[6].id = 0;

    ftr = gChallengeMenuHeader;
    hdr = lbl_802FA610;
    args.footer = ftr;
    args.header = hdr;
    args.header.v[1] = (int)args.entries;

    do {
        result = runDescriptorUiFlow(&args.header, -999, -999, 1);
        previous = findTutorialContestIndex();
        if (result != -1) {
            startTutorialChallenge(result);
            current = findTutorialContestIndex();
            if (current != previous) gSavedMenuIndex = current;
        }
    } while (result != -1);
}
#pragma scheduling on
#pragma pop

