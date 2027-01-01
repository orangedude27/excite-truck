// Code of main that had no source file yet: decomp.wtf gave it this one.
 // split_file divides it into the game's real files (file_status shows its range).
 
 extern char gEventPathGroups[];
extern long loadModeResourcesThunk(long);
extern long unloadModeResources(void);
extern long getGameMode(void);
extern void loadCareerEventEntry(long, long, long, long);
extern void loadChallengeEventEntry(long, long, long, long);
__declspec(section ".rodata") extern long sEpCareerVal;
__declspec(section ".rodata") extern long sEpChalVal;
long selectIdentSlot(long);
/* 8-byte member pair copied as a unit in loadBracketRecord's entry assignment. */
typedef struct EntryWordPair {
    long a;
    long b;
} EntryWordPair;
/* 0x64-byte tail block copied between adjacent item records. */
typedef struct TailBlock {
    char b[0x64];
} TailBlock;
long isPlayerGroupValid(void *, long);
void *getPlayerGroupSlot(void *);
long isPlayerSecondaryListValid(void *, long);
long areAllGroupEntriesValid(void *);
long areAllListEntriesValid(void *);
void resetEffectEntry(void *);
void resetContainerEntries(void *);
long releaseValueFile(long);
long getContestContextValue(void);
extern int findDifficultyByName(const char *);
extern long isEventPathBracketCleared(long);
extern long isEventPathBracketReached(long);
extern void getEventPathStatusText(long, char *, long);
long getCurrentIdentSlot(void);
void *getContestRecordEntry(long, long, long, long);
long operatorNew(long, char *);
void *initEventPathRegistry(void *, long);
long destroyEventPathOracle(long, long);
extern long gEventPathOracleUsers;
extern char sGradeTableProp[];
long readGradeInfo(void *, long);
long getArrayElement(void *, long);
long getDifficultyProperty(char *, long, long);
extern char lbl_80347B68[];
extern char lbl_80347BD0[];

extern char msgEventPathCompleted[];
extern char msgEventPathChallengeUnlockedPath[];
extern char sUnknownEventPathTypeMsg[];
extern char sUnknownBracketPathTypeMsg[];
extern char *getLocalizedText(char *);
long isEventPathCleared(void *);
extern long gEventPathOracle;
long findEventPathRecordByName(void *, const char *);
void *getEventPathRecordByIndex(void *, long);
long *getEventPathRecord(void *, const char *);
long isCareerPathCleared(void *);
long *findContestEvent(long, long);
long careerEventPathHandler(void);
void Abend_Panic(char *, long);
extern unsigned char gEventPathInitialized;
long isDirectToTrackOptionSet(void);
extern char lbl_80347A5C[];
extern char lbl_8055C758;
extern char lbl_8055C770;
long getContestSlotCount(void);
void *getContestSlotEntry(long);
int stricmp(const char *, const char *);
extern void Abend_Log(const char *, ...);
extern void readGradeInfoFromRecord(void *, long);
extern long isContestGradeRequirementMet(long);
extern long hasContestRecord(long);
extern long dispatchContestEventByName(long);
extern long getContestGrade(long);

extern char gEventPathGroups[];
/* Attribute names the game queries the scene-graph objects with. */
#define ATTR_CONTEST_NAME ((const char *)&lbl_80347A5C) /* "contest_name" */
#define ATTR_NAME ((const char *)&lbl_8055C758)         /* "name" */
#define ATTR_NAME_DEFAULT ((const char *)&lbl_8055C770) /* "" */
#define ATTR_PASSING_GRADE ((char *)&lbl_80347BD0)     /* "passing_grade" */

#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Load one "event_goal" scene object into a goal entry (stride 0x3C in the goal list):
 * verify the object's type name, then search the contest table for the slot whose scene
 * object's "name" attribute equals the object's "contest_name" attribute. Fill the entry
 * with that contest's id, its grade-info block, the contest grade, the grade-requirement /
 * dispatch / record flags and the player's saved record value. Returns the entry's valid
 * flag: 0 unless the type name matched and a contest was found. */
extern "C" unsigned char loadEventGoalEntry(char *goal, void *eventObj) {
#pragma scheduling 603
#pragma pool_data on
    static char s0[] = "event_goal";
    static char s1[] = "contest_name";
    static char s2[] = "..................................................................";
    static char s3[] = "..........";
    static char s4[] = "..........................................";
    static char s5[] = "............";
    class EventObject {
    public:
        virtual char *getTypeName();
        virtual void m1();
        virtual void m2();
        virtual char *getString(const char *name);
    };
    /* The contest's scene object at +0x20 of a contest-table entry: hasAttribute tests an
     * attribute, getString reads it, lookup(id) finds the grade's info record. */
    class ContestObject {
    public:
        virtual void m0();
        virtual long hasAttribute(const char *name);
        virtual void m2();
        virtual char *getString(const char *name);
        virtual void m4();
        virtual void m5();
        virtual void m6();
        virtual void m7();
        virtual void m8();
        virtual void m9();
        virtual void m10();
        virtual void m11();
        virtual void m12();
        virtual void m13();
        virtual void m14();
        virtual void m15();
        virtual void m16();
        virtual void m17();
        virtual void m18();
        virtual void m19();
        virtual void m20();
        virtual long lookup(long gradeId);
    };
    char *contestName;
    int found, slotIndex;
    void *record;

    *(void **)(goal + 8) = eventObj;
    *(unsigned char *)(goal + 4) = 1;
    if (stricmp(((EventObject *)eventObj)->getTypeName(), s0) == 0) {
        contestName = ((EventObject *)eventObj)->getString(s1);
        *(long *)(goal + 0x30) = getContestContextValue();
        found = 0;
        for (slotIndex = 0; slotIndex < getContestSlotCount(); slotIndex++) {
            /* Contest-table entry: +0x00 is the contest id, +0x20 the scene object. */
            char *contestEntry = (char *)getContestSlotEntry(slotIndex);
            if ((*(ContestObject **)(contestEntry + 0x20))->hasAttribute((const char *)ATTR_NAME) != 0) {
                if (stricmp((*(ContestObject **)(contestEntry + 0x20))->getString((const char *)ATTR_NAME), contestName) == 0) {
                    if (found != 0) {
                        Abend_Log(s2, contestName);
                    } else {
                        long gradeId, gradeInfo, contestId;
                        contestId = *(long *)contestEntry;
                        found = 1;
                        *(long *)(goal + 0xC) = contestId;
                        gradeId = getDifficultyProperty(s3, *(long *)(goal + 0x30), contestId);
                        gradeInfo = (*(ContestObject **)(contestEntry + 0x20))->lookup(gradeId);
                        if ((((unsigned long)(-gradeInfo | gradeInfo)) >> 31) != 0) {
                            readGradeInfoFromRecord(goal + 0x14, (*(ContestObject **)(contestEntry + 0x20))->lookup(gradeId));
                        } else {
                            Abend_Log(s4, contestName, gradeId);
                        }
                    }
                }
            }
        }
        if (found == 0) {
            ((void (*)(char *, ...))Abend_Panic)(s5, contestName);
            return 0;
        }
        *(long *)(goal + 0x2C) = getContestGrade((long)contestName);
        *(char *)(goal + 0x10) = isContestGradeRequirementMet((long)contestName);
        *(char *)(goal + 0x11) = dispatchContestEventByName((long)contestName);
        *(char *)(goal + 0x12) = hasContestRecord((long)contestName);
        record = getContestRecordEntry(getCurrentIdentSlot(), *(long *)(goal + 0xC), *(long *)(goal + 0x30), 0);
        if (record != 0) {
            *(long *)(goal + 0x34) = *(long *)((char *)record + 4);
            *(unsigned char *)(goal + 0x38) = 1;
        } else {
            *(long *)(goal + 0x34) = 0;
            *(unsigned char *)(goal + 0x38) = 0;
        }
    } else {
        *(unsigned char *)(goal + 4) = 0;
    }
    return *(unsigned char *)(goal + 4);
}
#pragma cplusplus reset
#pragma pop
/* Return the "event_goal" entry's +0x11 flag, which loadEventGoalEntry filled from the
 * contest name via dispatchContestEventByName (the event-path query result). */
/* Returns the "event_goal" entry's +0x11 flag (event-path query result filled by loadEventGoalEntry). */ unsigned char isEventGoalEntryFlagSet(void *goalEntry) {
    return *((unsigned char *)goalEntry + 0x11);
}

#pragma dont_inline on
/* Return the event_goal entry's +0x10 byte, which loadEventGoalEntry filled from
 * isContestGradeRequirementMet(contest name): nonzero when the contest's save
 * record has already reached its passing grade. */
unsigned char isEventGoalGradeRequirementMet(void *goalEntry) {
    return *((unsigned char *)goalEntry + 0x10);
}
/* Deactivate an effect entry by clearing the active/valid flag byte at offset 4. */
void resetEffectEntry(void *entry) { ((unsigned char *)entry)[4] = 0; }

#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Layout of a bracket value-file record (stride 0x1F4). */
#define BRACKET_OFF_ITEM 8            /* value-file item the record was built from */
#define BRACKET_OFF_VALID 4           /* nonzero while the record may be used */
#define BRACKET_OFF_IDENTIFIER 0xC    /* "identifier" string id */
#define BRACKET_OFF_NAME 0x10         /* "bracket_name" string id */
#define BRACKET_OFF_CONTEXT 0x14      /* contest context value at load time */
#define BRACKET_OFF_GOAL_LIST 0x18    /* array of GOAL_ENTRY_SIZE-byte "event_goal" entries */
#define BRACKET_OFF_GOAL_COUNT 0x1C   /* live entries in that array */
#define BRACKET_OFF_STATUS_TEXT 0x18C /* 0x64-byte formatted status text */
#define BRACKET_OFF_CLEARED 0x1F0     /* bracket already cleared */
#define BRACKET_OFF_REACHED 0x1F1     /* bracket reached */
#define BRACKET_OFF_ALL_GOALS_MET 0x1F2
#define BRACKET_OFF_UNLOCKED 0x1F3    /* player meets the bracket's difficulty */
#define BRACKET_STATUS_TEXT_LEN 0x64
#define GOAL_ENTRY_SIZE 0x3C /* stride of one "event_goal" entry */

/* Layout of one "event_goal" goal entry, as filled by loadEventGoalEntry.  The vptr lives at +0
 * and is never copied between entries; +0x14..+0x2B is a 0x18-byte grade-info block, whose last
 * two words are copied separately from the pairs for matching reasons. */
#define GOAL_OFF_VALID 4            /* nonzero while the entry may be used */
#define GOAL_OFF_SCENE 8            /* the "event_goal" scene object */
#define GOAL_OFF_CONTEST_ID 0xC     /* contest table id the goal resolved to */
#define GOAL_OFF_GRADE_MET 0x10     /* contest's grade requirement already met */
#define GOAL_OFF_DISPATCHED 0x11    /* contest event already dispatched */
#define GOAL_OFF_RECORDED 0x12      /* player already has a contest record */
#define GOAL_OFF_GRADE_BLOCK0 0x14
#define GOAL_OFF_GRADE_BLOCK1 0x1C
#define GOAL_OFF_GRADE_BLOCK2 0x24
#define GOAL_OFF_GRADE_BLOCK3 0x28
#define GOAL_OFF_GRADE 0x2C         /* contest grade the goal asks for */
#define GOAL_OFF_CONTEXT 0x30       /* contest context value at load time */
#define GOAL_OFF_SAVED_RECORD 0x34  /* the player's saved record value */
#define GOAL_OFF_RECORD_PRESENT 0x38

/* Offsets of the attribute names inside gEventPathStringPool. */
#define ATTR_OFF_DIFFICULTY 0xCC
#define ATTR_OFF_BRACKET_NAME 0xE0
#define ATTR_OFF_IDENTIFIER 0xF0

/**
 * Fill one "bracket" value-file record (stride 0x1F4) from a value-file item: store the item,
 * its "identifier" and "bracket_name" values and the current contest context value, load every
 * "event_goal" child into the record's 0x3C-stride goal list (a goal loadEventGoalEntry rejects
 * is dropped by copying the last goal over it), then derive the bracket cleared/reached,
 * all-goals-met and unlock-grade flags and the status text.  Returns the record's valid flag;
 * loadValueFileIntoTable drops the record when it is 0.
 *
 * The record's +0x18 field is a pointer to a separately allocated array of 0x3C-byte goal
 * entries (count at +0x1C), so the number of goals is limited by whoever allocates that array,
 * not by the record stride.  bracketBase is the base of the caller's 0x1F4-stride record array:
 * loadValueFileIntoTable uses it to place the record, this routine does not touch it.
 */
extern "C" long loadBracketRecord(void *recordPtr, void *valueItem, void *bracketBase) {
#pragma scheduling 603
    extern char gEventPathStringPool[];
    /* The bracket's "event_goal" children; check() is the entry's own "still valid" query. */
    class Entry {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual long check();
    };
    /* The value-file item being read.  The game's vtables carry two hidden entries, so declared
     * virtual N sits at slot 4 + 4*N: has = 0xC, get = 0x14, at = 0x54. */
    class ValueFileItem {
    public:
        virtual void v0();
        virtual long has(const char *);
        virtual void v2();
        virtual long get(const char *);
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21();
        virtual Entry *at(long);
    };
    char *record = (char *)recordPtr;
    /* Attribute-name pool, read as fixed-offset substrings: "difficulty", "bracket_name",
     * "identifier". */
    char *attributeNames = gEventPathStringPool;
    long unlockGrade;
    long goalIndex;
    long cursor; /* child index in the first loop, byte offset into the goal list in the second */
    Entry *goalObject;

    *(void **)(record + BRACKET_OFF_ITEM) = valueItem;
    *(unsigned char *)(record + BRACKET_OFF_VALID) = 1;
    if (valueItem) {
        unlockGrade = 0;
        if (((ValueFileItem *)valueItem)->has(attributeNames + ATTR_OFF_DIFFICULTY) != 0) {
            /* The bracket is only usable when the player's difficulty reaches the bracket's. */
            unlockGrade = findDifficultyByName(
                (const char *)((ValueFileItem *)valueItem)->get(attributeNames + ATTR_OFF_DIFFICULTY));
            if (getContestContextValue() < unlockGrade) {
                *(unsigned char *)(record + BRACKET_OFF_VALID) = 0;
            }
        }
        if (*(unsigned char *)(record + BRACKET_OFF_VALID) != 0) {
            *(long *)(record + BRACKET_OFF_NAME) = ((ValueFileItem *)valueItem)->get(attributeNames + ATTR_OFF_BRACKET_NAME);
            *(long *)(record + BRACKET_OFF_IDENTIFIER) = ((ValueFileItem *)valueItem)->get(attributeNames + ATTR_OFF_IDENTIFIER);
            *(long *)(record + BRACKET_OFF_CONTEXT) = getContestContextValue();
            cursor = 0;
            while ((goalObject = ((ValueFileItem *)valueItem)->at(cursor)) != 0) {
                /* Append the goal, then drop it again if loadEventGoalEntry rejected it. */
                long goalCount = *(volatile long *)(record + BRACKET_OFF_GOAL_COUNT);
                char *goalList = *(char **)(record + BRACKET_OFF_GOAL_LIST);
                *(volatile long *)(record + BRACKET_OFF_GOAL_COUNT) = goalCount + 1;
                if (((long (*)(char *, void *))loadEventGoalEntry)(goalList + goalCount * GOAL_ENTRY_SIZE, goalObject) == 0) {
                    /* Unusable goal: drop it by copying the last goal over it. */
                    register long dropIndex = *(volatile long *)(record + BRACKET_OFF_GOAL_COUNT) - 1;
                    if (dropIndex >= 0) {
                        long count = *(volatile long *)(record + BRACKET_OFF_GOAL_COUNT);
                        if (dropIndex < count) {
                            long lastIndex = count - 1;
                            if (dropIndex != lastIndex) {
                                /* Field copy of one goal entry (the vptr at +0 is left alone).  The entry, as filled
                             * by loadEventGoalEntry: +4 valid, +8 the "event_goal" scene object, +0xC contest id,
                             * +0x10 grade requirement met, +0x11 dispatched, +0x12 contest recorded, +0x14 the
                             * 0x18-byte grade-info block, +0x2C contest grade, +0x30 context at load time,
                             * +0x34 the player's saved record value, +0x38 record present. */
                                register char *dst = *(char **)(record + BRACKET_OFF_GOAL_LIST);
                                char *src = dst + lastIndex * GOAL_ENTRY_SIZE;
                                dst = dst + dropIndex * GOAL_ENTRY_SIZE;
                                dst[GOAL_OFF_VALID] = src[GOAL_OFF_VALID];
                                *(long *)(dst + GOAL_OFF_SCENE) = *(long *)(src + GOAL_OFF_SCENE);
                                *(long *)(dst + GOAL_OFF_CONTEST_ID) = *(long *)(src + GOAL_OFF_CONTEST_ID);
                                dst[GOAL_OFF_GRADE_MET] = src[GOAL_OFF_GRADE_MET];
                                dst[GOAL_OFF_DISPATCHED] = src[GOAL_OFF_DISPATCHED];
                                dst[GOAL_OFF_RECORDED] = src[GOAL_OFF_RECORDED];
                                *(EntryWordPair *)(dst + GOAL_OFF_GRADE_BLOCK0) = *(EntryWordPair *)(src + GOAL_OFF_GRADE_BLOCK0);
                                *(EntryWordPair *)(dst + GOAL_OFF_GRADE_BLOCK1) = *(EntryWordPair *)(src + GOAL_OFF_GRADE_BLOCK1);
                                *(long *)(dst + GOAL_OFF_GRADE_BLOCK2) = *(long *)(src + GOAL_OFF_GRADE_BLOCK2);
                                *(long *)(dst + GOAL_OFF_GRADE_BLOCK3) = *(long *)(src + GOAL_OFF_GRADE_BLOCK3);
                                *(long *)(dst + GOAL_OFF_GRADE) = *(long *)(src + GOAL_OFF_GRADE);
                                *(long *)(dst + GOAL_OFF_CONTEXT) = *(long *)(src + GOAL_OFF_CONTEXT);
                                *(long *)(dst + GOAL_OFF_SAVED_RECORD) = *(long *)(src + GOAL_OFF_SAVED_RECORD);
                                dst[GOAL_OFF_RECORD_PRESENT] = src[GOAL_OFF_RECORD_PRESENT];
                            }
                            *(volatile long *)(record + BRACKET_OFF_GOAL_COUNT) =
                                *(volatile long *)(record + BRACKET_OFF_GOAL_COUNT) - 1;
                        }
                    }
                }
                cursor += 1;
            }
            if (*(long *)(record + BRACKET_OFF_GOAL_COUNT) > 0) {
                /* Derive the bracket's progress flags from its goal list. */
                *(char *)(record + BRACKET_OFF_CLEARED) = isEventPathBracketCleared(*(long *)(record + BRACKET_OFF_NAME));
                *(char *)(record + BRACKET_OFF_REACHED) = isEventPathBracketReached(*(long *)(record + BRACKET_OFF_NAME));
                goalIndex = 0;
                *(unsigned char *)(record + BRACKET_OFF_ALL_GOALS_MET) = 1;
                if (*(long *)(record + BRACKET_OFF_GOAL_COUNT) > 0) {
                    cursor = 0;
                    while (goalIndex < *(volatile long *)(record + BRACKET_OFF_GOAL_COUNT)) {
                        /* Every goal must still report itself valid. */
                        *(unsigned char *)(record + BRACKET_OFF_ALL_GOALS_MET) =
                            (*(unsigned char *)(record + BRACKET_OFF_ALL_GOALS_MET)
                             & ((Entry *)(*(char **)(record + BRACKET_OFF_GOAL_LIST) + cursor))->check()) != 0;
                        cursor += GOAL_ENTRY_SIZE;
                        goalIndex++;
                    }
                }
                getEventPathStatusText(*(long *)(record + BRACKET_OFF_NAME), record + BRACKET_OFF_STATUS_TEXT,
                                       BRACKET_STATUS_TEXT_LEN);
                *(char *)(record + BRACKET_OFF_UNLOCKED) = unlockGrade > 0;
            } else {
                *(unsigned char *)(record + BRACKET_OFF_VALID) = 0;
            }
        }
    } else {
        *(unsigned char *)(record + BRACKET_OFF_VALID) = 0;
    }
    return *(unsigned char *)(record + BRACKET_OFF_VALID);
}
#pragma cplusplus reset
#pragma pop

/* Return the event_goal entry's +0x12 "contest recorded" flag, which loadEventGoalEntry
 * filled from hasContestRecord(contestName). */
unsigned char isEventGoalContestRecorded(void *goalEntry) {
    return *((unsigned char *)goalEntry + 0x12);
}

/* Reset every entry in the container's object array (clearing each entry's active
 * flag via resetEffectEntry) and clear its count and state fields. */
void resetContainerEntries(void *container) {
    long entryOffset = 0;
    long entryIndex = 0;

    goto test;
body:
    resetEffectEntry((char *)*(void **)((char *)container + 0x18) + entryOffset);
    entryOffset += 0x3C;
    entryIndex++;
test:
    if (entryIndex < *(long *)((char *)container + 0x1C)) goto body;
    *(long *)((char *)container + 0x1C) = 0;
    *(long *)((char *)container + 0x10) = 0;
}

#pragma cplusplus on
struct NameObject {
    virtual char *name();
};
/* The stage-props object hung at +0x20 of a contest slot entry; virtual slot 21
 * looks up a grade's info record by id (used by getContestGrade). */
class ContestStageProps {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual long lookup(long);
};
class Fn8027BA24Item {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual long valid();
};
class Fn8027BAB8Item {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual long valid();
};
class Fn8027BA24List {
public:
      virtual void v0();
      virtual long count();
      virtual Fn8027BA24Item *item(long);
  };
  class Fn8027C8B8Formatter {
  public:
      virtual void v0();
      virtual void v1();
      virtual void v2();
      virtual long format(const char *);
  };
  #pragma cplusplus reset
extern long getQuietValueFile(long *);
extern long loadBracketRecord(void *, void *, void *);
extern int strcmp(const char *, const char *);
extern int lbl_8055C760;
#pragma cplusplus on
extern "C" void loadValueFileIntoTable(long arg0, long *arg1, signed char arg2)
{
  class Item {
  public:
    virtual const char *name();
  };
  class ValueFile {
  public:
    virtual void v0();
    virtual Item *at(long);
  };
  register char *self = (char *) arg0;
  long i;
  Item *item;
  ((char *) arg0)[0xBCC] = arg2;
  *((ValueFile **) (self + 4)) = (ValueFile *) getQuietValueFile(arg1);
  if ((*((ValueFile **) (self + 4))) == 0)
  {
    return;
  }
  i = 0;
  goto next_item;
  process_item:
  if (strcmp(item->name(), (const char *) (&lbl_8055C760)) == 0)
  {
    long count = *((volatile long *) (self + 0xC));
    char *base = *((char **) (self + 8));
    char *record = base + (count * 0x1F4);
    *((volatile long *) (self + 0xC)) = count + 1;
    if (loadBracketRecord(record, item, base) == 0)
    {
      long index = (*((volatile long *) (self + 0xC))) - 1;
      if (index >= 0)
      {
        long count2 = *((volatile long *) (self + 0xC));
        if (index < count2)
        {
          long last = count2 - 1;
          if (index != last)
          {
            char *base2 = *((char **) (self + 8));
            char *dst = base2 + (index * 0x1F4);
            char *src = base2 + (last * 0x1F4);
            long offset;
            long j;
            dst[4] = src[4];
            *((long *) (dst + 8)) = *((long *) (src + 8));
            *((long *) (dst + 0xC)) = *((long *) (src + 0xC));
            *((long *) (dst + 0x10)) = *((long *) (src + 0x10));
            *((long *) (dst + 0x14)) = *((long *) (src + 0x14));
            if ((src + 0x18) != (dst + 0x18))
            {
              long len = *((long *) (src + 0x1C));
              long cap = *((long *) (dst + 0x20));
              long n;
              if (cap < len)
              {
                n = cap;
              }
              else
              {
                n = len;
              }
              *((long *) (dst + 0x1C)) = n;
              for (j = 0; j < (*((long *) (dst + 0x1C))); j++)
              {
                char *d = *((char **) (dst + 0x18)) + j * 0x3C;
                char *s = *((char **) (src + 0x18)) + j * 0x3C;
                d[4] = s[4];
                *((long *) (d + 8)) = *((long *) (s + 8));
                *((long *) (d + 0xC)) = *((long *) (s + 0xC));
                d[0x10] = s[0x10];
                d[0x11] = s[0x11];
                d[0x12] = s[0x12];
                *((EntryWordPair *) (d + 0x14)) = *((EntryWordPair *) (s + 0x14));
                *((EntryWordPair *) (d + 0x1C)) = *((EntryWordPair *) (s + 0x1C));
                *((long *) (d + 0x24)) = *((long *) (s + 0x24));
                *((long *) (d + 0x28)) = *((long *) (s + 0x28));
                *((long *) (d + 0x2C)) = *((long *) (s + 0x2C));
                *((long *) (d + 0x30)) = *((long *) (s + 0x30));
                *((long *) (d + 0x34)) = *((long *) (s + 0x34));
                d[0x38] = s[0x38];
              }
            }
            {
              char *s = src + 0x24;
              char *d = dst + 0x24;
              do
              {
                d[4] = s[4];
                *((long *) (d + 8)) = *((long *) (s + 8));
                *((long *) (d + 0xC)) = *((long *) (s + 0xC));
                d[0x10] = s[0x10];
                d[0x11] = s[0x11];
                d[0x12] = s[0x12];
                *((EntryWordPair *) (d + 0x14)) = *((EntryWordPair *) (s + 0x14));
                *((EntryWordPair *) (d + 0x1C)) = *((EntryWordPair *) (s + 0x1C));
                *((long *) (d + 0x24)) = *((long *) (s + 0x24));
                *((long *) (d + 0x28)) = *((long *) (s + 0x28));
                *((long *) (d + 0x2C)) = *((long *) (s + 0x2C));
                *((long *) (d + 0x30)) = *((long *) (s + 0x30));
                *((long *) (d + 0x34)) = *((long *) (s + 0x34));
                d[0x38] = s[0x38];
                d += 0x3C;
                s += 0x3C;
              }
              while (d < (dst + 0x18C));
            }
            *((TailBlock *) (dst + 0x18C)) = *((TailBlock *) (src + 0x18C));
            dst[0x1F0] = src[0x1F0];
            dst[0x1F1] = src[0x1F1];
            dst[0x1F2] = src[0x1F2];
            dst[0x1F3] = src[0x1F3];
          }
          *((volatile long *) (self + 0xC)) = (*((volatile long *) (self + 0xC))) - 1;
        }
      }
    }
  }

  i++;

  next_item:
  item = (*((ValueFile **) (self + 4)))->at(i);

  if (item != 0)
  {
    goto process_item;
  }
  if ((*((volatile long *) (self + 0xC))) > 0)
  {
    return;
  }
  releaseValueFile(*((long *) (self + 4)));
  *((void **) (self + 4)) = 0;
}
#pragma cplusplus reset

#pragma push
#pragma scheduling invalid_target
/* Destroy all elements in the container, free its storage handle, and reset it. */
/* Destroy a value-file table: reset each of its 0x1F4-byte records, release the parsed value file, and clear the table. */ void destroyValueFileTable(void *container) {
    int recordOffset;
    int recordIndex;
    if (*(int *)((char *)container + 4) != 0) {
        for (recordIndex = 0, recordOffset = 0; recordIndex < *(int *)((char *)container + 0xC); recordOffset += 0x1F4, recordIndex++) {
            resetContainerEntries((char *)*(void **)((char *)container + 8) + recordOffset);
        }
        recordOffset = 0;
        *(int *)((char *)container + 0xC) = 0;
        releaseValueFile(*(int *)((char *)container + 4));
        *(int *)((char *)container + 4) = 0;
    }
}

#pragma use_lmw_stmw off
/* Initialize the event-entry containers for every player group: for each of the 4
 * groups in the global table (gEventPathGroups), load its 3 career entries (from
 * "ep_career.val") and its 2 challenge entries (from "ep_chal.val") -- loadCareerEventEntry
 * and loadChallengeEventEntry each temporarily switch the game to mode 0x130 -- then set the
 * "table is loaded" flag gEventPathInitialized and restore the previous game mode. */
void initPlayerGroupEventEntries(void) {
#define PLAYER_GROUP_COUNT 4      /* the groups the table holds */
#define PLAYER_GROUP_SIZE  0x3B10 /* one group: five 0xBD0 slots */
#define GROUP_SLOT_SIZE    0xBD0  /* one event-entry slot container */
#define CAREER_SLOT_COUNT  3      /* the slots at the head of a group */
#define CHALLENGE_SLOTS    0x2370 /* where a group's challenge slots start */
#define CHALLENGE_COUNT    2      /* the slots there */
    long savedMode;
    char *groupBase;
    char *slot;
    char *challengeSlot;
    long groupIndex;
    unsigned long careerIndex;
    unsigned long challengeIndex;
    long currentMode;

    savedMode = getGameMode();
    if (savedMode != 0x130) {
        if (savedMode != 0x134)
            unloadModeResources();
        loadModeResourcesThunk(0x130);
    }
    groupBase = gEventPathGroups;
    groupIndex = 0;
    do {
        slot = groupBase;
        careerIndex = 0;
        do {
            ((void (*)(long, long, long))loadCareerEventEntry)((long)slot, groupIndex, careerIndex);
            slot += GROUP_SLOT_SIZE;
            careerIndex++;
        } while (careerIndex < CAREER_SLOT_COUNT);
        challengeSlot = groupBase + CHALLENGE_SLOTS;
        challengeIndex = 0;
        do {
            ((void (*)(long, long, long))loadChallengeEventEntry)((long)challengeSlot, groupIndex, challengeIndex);
            challengeSlot += GROUP_SLOT_SIZE;
            challengeIndex++;
        } while (challengeIndex < CHALLENGE_COUNT);
        groupIndex++;
        groupBase += PLAYER_GROUP_SIZE;
    } while (groupIndex < PLAYER_GROUP_COUNT);
    gEventPathInitialized = 1;
    currentMode = getGameMode();
    if (savedMode != currentMode) {
        if (currentMode != 0x134)
            unloadModeResources();
        if (savedMode != 0x134)
            loadModeResourcesThunk(savedMode);
    }
#undef PLAYER_GROUP_COUNT
#undef PLAYER_GROUP_SIZE
#undef GROUP_SLOT_SIZE
#undef CAREER_SLOT_COUNT
#undef CHALLENGE_SLOTS
#undef CHALLENGE_COUNT
}
/* FreePlayerGroupEventEntries: the reverse of initPlayerGroupEventEntries -- destroy the
 * event-entry container of every slot of every player group in the global table
 * gEventPathGroups (the three career slots at the head of a group and the two
 * challenge slots 0x2370 into it) and clear the "table is loaded" flag the
 * initializer set.  Runs whenever the game is not in direct-to-track mode
 * (isDirectToTrackOptionSet, bit 0 of gBootOptionMask) or the table was initialized. */
void clearEventPathGroups(void) {
#define PLAYER_GROUP_COUNT 4      /* the groups the table holds */
#define PLAYER_GROUP_SIZE  0x3B10 /* one group: five 0xBD0 slots */
#define GROUP_SLOT_SIZE    0xBD0  /* one event-entry slot (destroyValueFileTable's container) */
#define CAREER_SLOT_COUNT  3      /* the slots at the head of a group */
#define CHALLENGE_SLOTS    0x2370 /* where a group's challenge slots start */
#define CHALLENGE_COUNT    2      /* the slots there */
    char *groupBase;
    char *slot;
    unsigned int groupIndex;
    unsigned int slotIndex;
    if (isDirectToTrackOptionSet() == 0 || gEventPathInitialized != 0) {
        groupBase = gEventPathGroups;
        groupIndex = 0;
        do {
            slot = groupBase;
            slotIndex = 0;
            do {
                destroyValueFileTable(slot); /* the group's career slots */
                slotIndex++;
                slot += GROUP_SLOT_SIZE;
            } while (slotIndex < CAREER_SLOT_COUNT);
            {
                unsigned int challengeIndex;
                char *challengeSlot;
                challengeSlot = groupBase + CHALLENGE_SLOTS;
                challengeIndex = 0;
                do {
                    destroyValueFileTable(challengeSlot); /* and its challenge slots */
                    challengeIndex++;
                    challengeSlot += GROUP_SLOT_SIZE;
                } while (challengeIndex < CHALLENGE_COUNT);
            }
            groupIndex++;
            groupBase += PLAYER_GROUP_SIZE;
        } while (groupIndex < PLAYER_GROUP_COUNT);
        gEventPathInitialized = 0;
    }
#undef PLAYER_GROUP_COUNT
#undef PLAYER_GROUP_SIZE
#undef GROUP_SLOT_SIZE
#undef CAREER_SLOT_COUNT
#undef CHALLENGE_SLOTS
#undef CHALLENGE_COUNT
}

/* RealName: GetPlayerGroupSlot_8027B834 */
/* Return the event-path group block (0xBD0 bytes) at index groupIndex within the current player's 5-group set (0x3B10 bytes). */ void *getPlayerGroupSlot(void *groupIndex) {
    /* Return the slot at the given index within the current player's group block. */
    return gEventPathGroups + getCurrentIdentSlot() * 0x3B10 + (long)groupIndex * 0xBD0;
}

#pragma scheduling on
#pragma pop

#pragma scheduling invalid_target
/* Returns the slot at index `slotIndex` within the current player's 0x3B10-byte block in gEventPathGroups, offset by 0x2370. */
/* Returns the slot at slotIndex (0xBD0 bytes each, +0x2370 base) within the current player's 0x3B10-byte block of gEventPathGroups. */ void *getPlayerSecondaryListSlot(long slotIndex) {
    long playerOffset = getCurrentIdentSlot() * 0x3B10;
    char *playerBase = gEventPathGroups + playerOffset;
    long slotOffset = slotIndex * 0xBD0;
    playerBase += slotOffset;
    playerBase += 0x2370;
    return playerBase;
}
#pragma scheduling on
/* Hand the current player's group-list slot at groupIndex to areAllGroupEntriesValid,
 * which validates every entry in it (its result is left in r3). */
/* Validate all entries of the current player's event-path group block at index via areAllGroupEntriesValid. */ void validatePlayerGroupSlot(void* index) {
    areAllGroupEntriesValid(getPlayerGroupSlot(index));
}

#pragma dont_inline on
/* Returns 1 when every entry of player `player`'s primary group list
 * `groupIndex` (0-2) reports valid, else 0. The list address is resolved
 * against the *current* player, so this temporarily makes `player` current,
 * runs the check, and then restores the previously current player. */
/* Return 1 when every entry of player's event-path group list (0-2) reports valid, restoring the previously current player afterwards. */ long isPlayerGroupValid(void *groupIndex, long player) {
#define CurrentPlayer getCurrentIdentSlot
#define SetCurrentPlayer selectIdentSlot
#define CurrentPlayerGroupList getPlayerGroupSlot
#define AreAllEntriesValid areAllListEntriesValid
    long savedPlayer;
    long allValid;
    savedPlayer = CurrentPlayer();
    SetCurrentPlayer(player);
    allValid = AreAllEntriesValid(CurrentPlayerGroupList(groupIndex));
    SetCurrentPlayer(savedPlayer);
#undef CurrentPlayer
#undef SetCurrentPlayer
#undef CurrentPlayerGroupList
#undef AreAllEntriesValid
    return allValid;
}
#pragma dont_inline reset

/* Validate every entry of the current player's primary group list (0-2). Declared void
 * because the long result just stays in r3 for the caller to read. */
void isCurrentPlayerGroupListValid(void *groupIndex) {
    isPlayerGroupValid(groupIndex, getCurrentIdentSlot());
}

#pragma dont_inline on
// Returns 1 if every entry of player `player`'s secondary list `listIndex`
// (the sub-table at +0x2370 within that player's block) is valid, else 0.
// Temporarily makes `player` the current player so the list pointer resolves
// against it, runs the validity check, then restores the previously current player.
/* Returns 1 when every entry of player's secondary event list at slot `listIndex` (the +0x2370 sub-table) reports valid, restoring the previously current player afterwards. */ long isPlayerSecondaryListValid(void *listIndex, long player) {
    long savedPlayer;
    long allValid;
    savedPlayer = getCurrentIdentSlot();
    selectIdentSlot(player);
    allValid = areAllListEntriesValid(getPlayerSecondaryListSlot((long)listIndex));
    selectIdentSlot(savedPlayer);
    return allValid;
}
#pragma dont_inline reset

/* Returns 1 when every entry of the current player's secondary event list at slot listIndex reports valid, else 0. */ void isCurrentPlayerSecondaryListValid(void *listIndex) {
#define CurrentPlayer getCurrentIdentSlot
#define AreAllPlayerEntriesValid isPlayerSecondaryListValid
    /* Validate every entry of the current player's secondary list at listIndex (result passes through r3 to callers). */
    AreAllPlayerEntriesValid(listIndex, CurrentPlayer());
#undef AreAllPlayerEntriesValid
#undef CurrentPlayer
}

#pragma cplusplus on
/* Return 1 if every item in the group list reports valid, otherwise 0. */ extern "C" long areAllGroupEntriesValid(void *list) {
    /* Return 1 if every item in the list reports valid, otherwise 0. */
    long index = 0;
    while (index < ((Fn8027BA24List *)list)->count()) {
        if (((Fn8027BA24List *)list)->item(index)->valid() == 0)
            return 0;
        index++;
    }
    return 1;
}
#pragma cplusplus reset
#pragma cplusplus on
/* Returns 1 when every entry of an event-entry list reports valid(), else 0. */
extern "C" long areAllListEntriesValid(void *list) {
    long index = 0;
    while (index < ((Fn8027BA24List *)list)->count()) {
        if (((Fn8027BAB8Item *)((Fn8027BA24List *)list)->item(index))->valid() == 0)
            return 0;
        index++;
    }
    return 1;
}
#pragma cplusplus reset

#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Sum loaded resource sizes for a player group's items, optionally clamping each to its declared size; write the sum and total to outSum/outTotal. */ extern "C" long sumPlayerGroupResourceSizes(long slotIndex, long outSum, long outTotal, long clampToSize) {
    /* Sum resource sizes for items in a two-level list: arg3 clamps each to loaded size (+4),
     * outputs accumulated sum to *arg1 and total item size to *arg2 when non-null. */
    class OuterList {
    public:
        virtual void v0();
        virtual long count();
        virtual void *item(long);
    };
    class InnerList {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual long count();
        virtual void *item(long);
    };
    class Item {
    public:
        virtual void v0(); virtual void v1(); virtual void v2();
        virtual void v3(); virtual void v4(); virtual void v5();
        virtual long id();
    };
    class SizedItem {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16();
        virtual long size();
    };
    long sum;
    long total;
    OuterList *outer;
    long outerIndex;
    InnerList *inner;
    long innerIndex;
    Item *item;
    long key;
    long size;
    long limit;
    void *resource;

    sum = 0;
    total = 0;
    outer = (OuterList *)getPlayerGroupSlot((void *)slotIndex);
    outerIndex = 0;
    while (outerIndex < outer->count()) {
        inner = (InnerList *)outer->item(outerIndex);
        innerIndex = 0;
        while (innerIndex < inner->count()) {
            item = (Item *)inner->item(innerIndex);
            key = item->id();
            resource = getContestRecordEntry(getCurrentIdentSlot(), key, slotIndex, 0);
            if (resource != 0) {
                if (clampToSize != 0) {
                    size = ((SizedItem *)item)->size();
                    limit = *(long *)((char *)resource + 4);
                    if (size < limit) limit = size;
                    sum += limit;
                } else {
                    sum += *(long *)((char *)resource + 4);
                }
            }
            total += ((SizedItem *)item)->size();
            innerIndex++;
        }
        outerIndex++;
    }
    if (outSum != 0) *(long *)outSum = sum;
    if (outTotal != 0) *(long *)outTotal = total;
}
#pragma cplusplus reset
#pragma use_lmw_stmw on
#pragma pop

long sumPlayerGroupResourceSizes(long, long, long, long);
/* Sums each item's full loaded resource size in the player group's two-level list; writes sum/total to outSum/outTotal (either may be null). */ void sumPlayerGroupFullResourceSizes(long groupIndex, long outSum, long outTotal) {
    /* Sum each item's full loaded resource size in the two-level list rooted at root;
     * write the accumulated sum to *outSum and total item size to *outTotal (either may be null). */
    sumPlayerGroupResourceSizes(groupIndex, outSum, outTotal, 0);
}

/* Sums each item's loaded-resource size (clamped) in the player group's two-level list; writes sum/total to outSum/outTotal (either may be null). */ void sumPlayerGroupLoadedResourceSizes(long groupIndex, long outSum, long outTotal) {
    /* As sumPlayerGroupFullResourceSizes, but counting each item only up to the size its loaded resource
     * actually has (sumPlayerGroupResourceSizes's clamp flag), so unloaded parts are not charged. */
    sumPlayerGroupResourceSizes(groupIndex, outSum, outTotal, 1);
}

#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void collectEventPathObjectRecords(void *outTable, long unusedArg1) {
    /* Collect one 0x18-byte record per event object in the current player's three career
       groups (gEventPathGroups slots 0-2) into the caller's keyed table ({ char *data;
       long count; }, stride 0x18): a record for a new object id is appended, and a record
       whose id is already in the table has its +0x14 flag byte OR'd with the flag pair
       entry->m7() && obj->m15(). */
    class EventPathObject {
    public:
        virtual void m0();
        virtual long m1();
        virtual void m2();
        virtual void m3();
        virtual void m4();
        virtual long m5();
        virtual long m6();
        virtual void m7();
        virtual void m8();
        virtual void m9();
        virtual void m10();
        virtual void m12();
        virtual void m11();
        virtual void m13();
        virtual void m14();
        virtual long m15();
    };
    class EventPathEntry {
    public:
        virtual void m0();
        virtual long m1();
        virtual void m2();
        virtual void m3();
        virtual long m4();
        virtual EventPathObject *m5(long);
        virtual void m6();
        virtual long m7();
        virtual void m8();
        virtual long m9();
    };
    class EventPathGroup {
    public:
        virtual void m0();
        virtual long m1();
        virtual EventPathEntry *m2(long);
    };
    char *table = (char *)outTable;
    register long groupIndex;
    groupIndex = 0;
    do {
        EventPathGroup *group = (EventPathGroup *)getPlayerGroupSlot((void *)groupIndex);
        long entryIndex;
        for (entryIndex = 0; entryIndex < group->m1(); entryIndex++) {
            EventPathEntry *entry = group->m2(entryIndex);
            long objectIndex;
            for (objectIndex = 0; objectIndex < entry->m4(); objectIndex++) {
                EventPathObject *obj = entry->m5(objectIndex);
                long objectId = obj->m6();
                long idx;
                long foundIdx;
                long off;
                char *record;
                long flag;
                for (idx = 0, off = 0; idx < *(long *)((int)table + 4); off += 0x18, idx++) {
                    long elem = *(long *)(*(char **)table + off);
                    if (elem == objectId) {
                        foundIdx = idx;
                        goto found;
                    }
                }
                foundIdx = -1;
            found:
                if (foundIdx == -1) {
                    record = *(char **)table + (*(long *)(table + 4))++ * 0x18;
                    *(long *)(record + 0) = obj->m6();
                    *(long *)(record + 4) = entry->m1();
                    *(long *)(record + 8) = entryIndex;
                    *(long *)(record + 0xC) = obj->m1();
                    *(long *)(record + 0x10) = obj->m5();
                    flag = 0;
                    if (entry->m7() != 0) {
                        if (obj->m15() != 0)
                            flag = 1;
                    }
                    *(unsigned char *)(record + 0x14) = flag;
                    *(unsigned char *)(record + 0x15) = entry->m9();
                } else {
                    record = *(char **)table + foundIdx * 0x18;
                    flag = 0;
                    if (entry->m7() != 0) {
                        if (obj->m15() != 0)
                            flag = 1;
                    }
                    *(unsigned char *)(record + 0x14) = ((*(unsigned char *)(record + 0x14) | flag) != 0);
                }
            }
        }
        groupIndex++;
    } while (groupIndex < 3);
}
#pragma cplusplus reset
#pragma pop
extern long loadModeResourcesThunk(long);
extern long unloadModeResources(void);
extern long getGameMode(void);
extern long setupPlayerDriver(long, long);
extern long resetPlayerDriver(long);
extern long recordContestResult(long, long, long, const char *, long, long, float);
extern long getContestSlotCount(void);
extern float f32SeedContestScore;
extern char STR_SNEAKER;

/* Game-mode ids used with loadModeResourcesThunk / unloadModeResources. */
#define MODE_CAREER 0x130 /* career mode */
#define MODE_NONE   0x134 /* nothing loaded; set by unloadModeResources */

/* Force career mode loaded, install driver 0 in player slot 0, seed the contest
 * rankings (score f32SeedContestScore, name "SNEAKER", sort key 500) for every
 * contest slot over 3 rows, reset player slot 0, then restore the original mode. */
#pragma scheduling invalid_target
void recordSeedContestResults(void) {
    long savedMode, row, col, currentMode;
    savedMode = getGameMode();
    if (savedMode != MODE_CAREER) {
        if (savedMode != MODE_NONE)
            unloadModeResources();
        loadModeResourcesThunk(MODE_CAREER);
    }
    setupPlayerDriver(0, 0);
    row = 0;
    while (row < 3) {
        col = 0;
        while (col < getContestSlotCount()) {
            /* Cast reorders the call so the float score is set up in f1 ahead of the
             * integer arguments (recordContestResult takes score as its last param). */
            ((long (*)(float, long, long, long, long, long, long))recordContestResult)(
                f32SeedContestScore, getCurrentIdentSlot(), col, row, (long)&STR_SNEAKER, 0x1F4, 0);
            col++;
        }
        row++;
    }
    resetPlayerDriver(0);
    currentMode = getGameMode();
    if (savedMode != currentMode) {
        if (currentMode != MODE_NONE)
            unloadModeResources();
        if (savedMode != MODE_NONE)
            loadModeResourcesThunk(savedMode);
    }
}
extern char gEventPathStringPool[];
/* Type name of the goal nodes inside an "event_path" object. */
#define OBJ_TYPE_EVENT_GOAL ((const char *)&gEventPathStringPool) /* "event_goal" */

/* One contest event in the arrays registerEventPathFile builds (stride 0x14);
 * findContestEvent searches them by contestName. */
struct ContestEvent {
    /* 0x00 */ long eventId;    /* the "event-path type" the queries below switch on; registerEventPathFile
                                 * stores the same value EventPathRecord::goalType holds:
                                 * 0 = career (ep_career.val), 1 = challenge (ep_chal.val) */
    /* 0x04 */ long contestId;    /* index in the contest table, from its name */
    /* 0x08 */ long parentField;
    /* 0x0C */ char *contestName; /* the object's "contest_name" attribute */
    /* 0x10 */ void *object;      /* the scene object the event was read from */
};

/* One entry of the global contest table (contestEntryTable, count contestEntryCount,
 * indexed by getContestSlotEntry / counted by getContestSlotCount; stride 0x28). */
struct ContestEntry {
    /* 0x00 */ long id;
    char pad04[0x1C];
    /* 0x20 */ void *child; /* the contest's scene object, holds its "name" */
    char pad24[4];
};

/* One entry of the goal table the manager keeps at +0xAF0C (count +0xAF10, stride 0xC):
 * registerEventPathFile fills it from an "event_path" object of the "ep_career.val" (type 0) or
 * "ep_chal.val" (type 1) list, getEventPathRecord finds it again by name. */
struct EventPathRecord {
    /* 0x00 */ long goalType;    /* 0 = career, 1 = challenge: which checks to run */
    /* 0x04 */ long bracketId;   /* the path object's "bracket_name" attribute */
    /* 0x08 */ void *pathObject; /* the "event_path" scene object holding its goals */
};

#pragma cplusplus on
/* Fills one contest-event record: keeps the event id, the parent record's field and
 * the scene object it was read from, reads that object's "contest_name" attribute,
 * then looks the name up in the global contest table to store the contest's id. */
extern "C" void fillContestEvent(void *recordPtr, long eventId, long parentField, void *object) {
    /* The object the event was read from: slot 0x14 reads a string attribute. */
    class EventObject {
    public:
        virtual void m0();
        virtual void m1();
        virtual void m2();
        virtual char *getString(const char *name);
    };
    /* A contest's scene object in the table: slot 0x18 reads a string attribute. */
    class ContestObject {
    public:
        virtual void m0();
        virtual void m1();
        virtual void m2();
        virtual void m3();
        virtual char *getString(const char *name, const char *def);
    };
    long contestIndex;
    struct ContestEntry *entry;
    struct ContestEvent *event = (struct ContestEvent *)recordPtr;

    event->eventId = eventId;
    event->parentField = parentField;
    event->object = object;
    event->contestName = ((EventObject *)object)->getString(ATTR_CONTEST_NAME);
    contestIndex = 0;
    goto check;
loop:
    entry = (struct ContestEntry *)getContestSlotEntry(contestIndex);
    if (stricmp(((ContestObject *)entry->child)->getString(ATTR_NAME, ATTR_NAME_DEFAULT),
                event->contestName) == 0)
        event->contestId = entry->id;
    contestIndex++;
check:
    if (contestIndex < getContestSlotCount())
        goto loop;
}
#pragma cplusplus reset
extern char lbl_80347B30[];
#pragma dont_inline on
#pragma cplusplus on
/* Fill one event-path table record (stride 0xC) from a value-file item: store the event id
 * at +0, resolve the item's "bracket_name" string field via its vtable and store the pointer
 * at +4, and keep the source item pointer at +8. */
extern "C" void initEventPathRecord(void *record, long id, void *obj) {
#define sBracketName lbl_80347B30  /* "bracket_name" */
    /* Value-file item vtable; the game's vtables carry 2 hidden entries, so the 4th declared
     * virtual (index 3) lives at slot 0x14, which is the get-string-field-by-key call. */
    struct EventPathItem {
        virtual long queryField0(char **);
        virtual long queryField1(char **);
        virtual long queryField2(char **);
        virtual long getBracketName(char **);  /* slot 0x14 */
    };
    *(long *)record = id;
    *(long *)((char *)record + 8) = (long)obj;
    *(long *)((char *)record + 4) = ((EventPathItem *)obj)->getBracketName((char **)&sBracketName);
#undef sBracketName
}
#pragma cplusplus reset
/* Look up a contest event by contest name in the EventPathOracle's contest-event array
 * (base pointer at +0x0, count at +0x4, stride 0x14); returns the record's address, or 0 if none matches. */
long *findContestEvent(long oracleValue, long nameValue) {
    long index = 0;
    long offset = 0;
    long len;
    goto check;
loop:
    len = stricmp((char *)nameValue,
                  ((struct ContestEvent *)((char *)(*(long *)oracleValue) + offset))->contestName);
    switch (((unsigned int)__cntlzw(len) >> 5)) {
    case 0:
        goto advance;
    default:
        goto found;
    }
advance:
    offset += 0x14;
    index++;
check:
    if (index < *(volatile long *)(oracleValue + 4))
        goto loop;
    index = -1;
found:
    if (index < 0)
        return 0;
    return (long *)((char *)(*(long *)oracleValue) + index * 0x14);
}

#pragma push
#pragma scheduling invalid_target
extern int __cntlzw(unsigned int);
/* Find the event-path record named entryName in the registry's goal table at +0xAF0C (count at +0xAF10); returns its index or -1. */ long findEventPathRecordByName(void *registry, const char *entryName) {
    /* Returns the index of the named entry in container's 0xC-byte event-path
       table (base at +0xAF0C, count at +0xAF10), or -1 if no name matches. */
    struct EventPathTable {
        char padding[0xAF0C];
        char *entries;
        long count;
    };
    struct EventPathTable *pathTable = (struct EventPathTable *)registry;
    long recordIndex = 0;
    long recordOffset = 0;
    while (recordIndex < pathTable->count) {
        unsigned int nameMatched = (unsigned int)__cntlzw((unsigned int)stricmp(entryName, *(char **)(pathTable->entries + recordOffset + 4))) >> 5;
        switch (nameMatched) {
        case 0:
            recordOffset += 0xC;
            recordIndex++;
            break;
        default:
            goto found;
        }
    }
    recordIndex = -1;
found:
    return recordIndex;
}
#pragma pop
/* Return a pointer to the index'th 0xC-byte EventPathRecord in the registry's goal table (base at +0xAF0C). */ void *getEventPathRecordByIndex(void *registry, long index) {
    // Return the 0xC-byte record at index in the container's table (base pointer at +0xAF0C).
    return (char *)*(void **)((char *)registry + 0xAF0C) + index * 0xC;
}

/* Look up a named entry in the object's table and return a pointer to that 0xC-byte record, or 0 if not found. */
/* Looks up a named entry in the registry's event-path table (+0xAF0C) and returns a pointer to its 0xC-byte record, or 0 if not found. */ long *getEventPathRecord(void *container, const char *name) {
    long index = findEventPathRecordByName(container, name);
    if (index < 0)
        return 0;
    return (long *)((char *)*(void **)((char *)container + 0xAF0C) + index * 0xC);
}

#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
struct ItemIface8027C2B8 {
    virtual char *getName();
};
struct ListIface8027C2B8 {
    virtual void f0();
    virtual void *fetch(long index);
};
struct SubIface8027C2B8 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void *fetchSub(long index);
};
#pragma cplusplus reset
/* The career/challenge event-path registry initEventPathRegistry sets up:
 * the contest-event table (tableArray/itemCount), the goal table
 * (innerArray/tableCount, stride 0xC) and the value-file list
 * (outerArray/outerCount), each growing down from registry + 0x10000. */
struct EventPathRegistry {
    void **tableArray;
    int itemCount;
    char pad8[0xAF04];
    void **innerArray;
    int tableCount;
    char padAF14[0xF4];
    void **outerArray;
    int outerCount;
};
#pragma cplusplus on
extern "C" void registerEventPathFile(void *arg0, long arg1, void *arg2) {
    extern char gEventPathStringPool[];
    extern void *getValueFile(void *);
    struct EventPathRegistry *ctx = (struct EventPathRegistry *)arg0;
    void *outerList;
    char *record;
    void *outerItem;
    void *innerItem;
    int innerIndex;
    int outerIndex;

    outerList = getValueFile(arg2);
    if (outerList == 0)
        return;

    {
        int outerCount = ctx->outerCount++;
        ctx->outerArray[outerCount] = outerList;
    }
    outerIndex = 0;
    while ((outerItem = ((ListIface8027C2B8 *)outerList)->fetch(outerIndex)) != 0) {
        if (stricmp(((ItemIface8027C2B8 *)outerItem)->getName(), (const char *)&lbl_8055C760) == 0) {
            record = (char *)ctx->innerArray + ctx->tableCount++ * 0xC;
            initEventPathRecord(record, arg1, outerItem);
            innerIndex = 0;
            while ((innerItem = ((SubIface8027C2B8 *)outerItem)->fetchSub(innerIndex)) != 0) {
                if (stricmp(((ItemIface8027C2B8 *)innerItem)->getName(), gEventPathStringPool) == 0) {
                    fillContestEvent((char *)ctx->tableArray + ctx->itemCount++ * 0x14, arg1, *(long *)(record + 4), innerItem);
                }
                innerIndex++;
            }
        }
        outerIndex++;
    }
}
#pragma cplusplus reset
extern void registerEventPathFile();
#pragma scheduling on
void *initEventPathRegistry(void *registry, long context) {
    /* Set up the career/challenge event-path registry inside its 0x10000-byte
     * block: embed the contest-event table at +0xC, point the goal table and
     * value-file list near the end of the block, then register "ep_career.val"
     * (type 0) and "ep_chal.val" (type 1) with registerEventPathFile. */
    char *end = (char *)registry + 0x10000;
    char *goalTable = end - 0x50E8; /* registry + 0xAF18: EventPathRecord array */
    char *fileList = end - 0x4FEC;  /* registry + 0xB014: value-file list array */
    *(long *)(end - 0x4FE4) = context;           /* registry + 0xB01C */
    *(void **)registry = (char *)registry + 0xC; /* contest-event table at +0xC */
    *(long *)((char *)registry + 8) = 0x8C0;    /* its capacity */
    *(long *)(end - 0x50EC) = 0x14;             /* registry + 0xAF14: event stride */
    *(long *)((char *)registry + 4) = 0;        /* contest-event count */
    *(void **)(end - 0x50F4) = goalTable;       /* goal table pointer */
    *(long *)(end - 0x50F0) = 0;                /* goal table count */
    *(void **)(end - 0x4FF8) = fileList;        /* value-file list pointer */
    *(long *)(end - 0x4FF0) = 2;                /* registry + 0xB010 */
    *(long *)(end - 0x4FF4) = 0;                /* value-file count */
    /* The callee reads only the first three arguments; the array pointers are
     * passed along as the original signature's trailing parameters. */
    registerEventPathFile(registry, 0, &sEpCareerVal, fileList, goalTable);
    registerEventPathFile(registry, 1, &sEpChalVal);
    return registry;
}

#pragma push
#pragma scheduling generic
long destroyEventPathOracle(long arg0, long arg1) {
    long i;
    if (arg0 != 0) {
        *(long *)(arg0 + 4) = 0;
        *(long *)(arg0 + 0xAF10) = 0;
        for (i = 0; i < *(long *)(arg0 + 0xB00C); i++) {
            releaseValueFile((*(long **)(arg0 + 0xB008))[i]);
        }
        *(long *)(arg0 + 0xB00C) = 0;
        if ((void *)(arg0 + 0xB008) != 0) {
            if ((void *)(arg0 + 0xB008) != 0) {
                *(long *)(arg0 + 0xB008) = 0;
                *(long *)(arg0 + 0xB00C) = 0;
                *(long *)(arg0 + 0xB010) = 0;
            }
        }
        if ((void *)(arg0 + 0xAF0C) != 0) {
            if ((void *)(arg0 + 0xAF0C) != 0) {
                *(long *)(arg0 + 0xAF0C) = 0;
                *(long *)(arg0 + 0xAF10) = 0;
                *(long *)(arg0 + 0xAF14) = 0;
            }
        }
        if (arg0 != 0) {
            if (arg0 != 0) {
                *(long *)arg0 = 0;
                *(long *)(arg0 + 4) = 0;
                *(long *)(arg0 + 8) = 0;
            }
        }
        if (arg1 > 0) fn_80128668((void *)arg0);
    }
    return arg0;
}
/* Acquire the shared EventPathOracle (the career/challenge event path table):
 * build and initialize it on first use, otherwise just add a user. */
void acquireEventPathOracle(long contestContext) {
    long oracle;

    if (gEventPathOracle == 0) {
        oracle = operatorNew(0xB020, lbl_80347B68);
        if (oracle != 0)
            oracle = ((long (*)(long, long))initEventPathRegistry)(oracle, contestContext);
        gEventPathOracle = oracle;
        gEventPathOracleUsers = 1;
    } else {
        gEventPathOracleUsers += 1;
    }
}

// Releases one user of the shared EventPathOracle: decrement the refcount and,
// on the last release, destroy the oracle and clear the shared pointer.
void releaseEventPathOracle(void) {
    long remaining = gEventPathOracleUsers - 1;
    gEventPathOracleUsers = remaining;
    if (remaining == 0) {
        destroyEventPathOracle(gEventPathOracle, 1);
        gEventPathOracle = 0;
    }
}

#pragma cplusplus on
/* Check whether the player's saved grade for a contest meets the contest's grade-table requirement (1 = passed). */ extern "C" long checkContestGradeRequirement(void *contest) {
    class GradeTableList {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20();
        virtual long lookup(long);
    };
    long contextValue = getContestContextValue();
    void *gradeRecord;
    long gradeId;
    void *courseManager;
    GradeTableList *gradeTable;
    long requiredGrade;
    long currentGrade;
    char gradeInfo[0x18];

    /* Check whether the contest's current grade meets the grade-table requirement. */
    gradeRecord = getContestRecordEntry(getCurrentIdentSlot(), *(long *)((char *)contest + 4), contextValue, 0);
    if (gradeRecord != 0) {
        gradeId = getDifficultyProperty(sGradeTableProp,
                              *(long *)((char *)(long)gEventPathOracle + 0xB01C), -1);
        courseManager = getContestSlotEntry(*(long *)((char *)contest + 4));
        gradeTable = *(GradeTableList **)((char *)courseManager + 0x20);
        readGradeInfo(gradeInfo, gradeTable->lookup(gradeId));
        requiredGrade = *(volatile long *)(gradeInfo + 0x14);
        currentGrade = *(volatile long *)((char *)gradeRecord + 8);
        return requiredGrade >= currentGrade;
    }
    return 0;
}
#pragma cplusplus reset
/* Return 1 if the looked-up event record exists and its status field at +8 is zero, otherwise 0. */
/* Return 1 if the current racer's contest record for this event exists and its status at +8 is zero, otherwise 0. */ long hasCareerContestRecord(void *event) {
    long contextValue;
    void *result;
    long flag;

    contextValue = getContestContextValue();
    result = getContestRecordEntry(getCurrentIdentSlot(), *(long *)((char *)event + 4), contextValue, 0);
    flag = 0;
    if (result != 0 && *(long *)((char *)result + 8) == 0) {
        flag = 1;
    }
    return flag;
}

long checkContestGradeRequirement(void *);
extern char gEventPathStringPool[];
#pragma dont_inline on
#pragma cplusplus on
extern "C" long isCareerPathCleared(void *pathRecord) {
    /* Career-mode goal check for one event_path: walks the path's child nodes and,
       for every event_goal, asks checkContestGradeRequirement whether the contest named by its
       contest_name attribute has a passing saved grade. Returns 0 at the first
       still-open goal, 1 once the whole path is cleared. */
    struct GoalObject {
        virtual char *getTypeName();
        virtual void m1();
        virtual void m2();
        virtual char *getString(const char *name);
    };
    struct PathObject {
        virtual void m0(); virtual void m1(); virtual void m2();
        virtual void m3(); virtual void m4(); virtual void m5();
        virtual void m6(); virtual void m7(); virtual void m8();
        virtual void m9(); virtual void m10(); virtual void m11();
        virtual void m12(); virtual void m13(); virtual void m14();
        virtual void m15(); virtual void m16(); virtual void m17();
        virtual void m18(); virtual void m19(); virtual void m20();
        virtual void m21();
        virtual GoalObject *getChild(long index);
    };
    struct EventPathRecord *record = (struct EventPathRecord *)pathRecord;
    GoalObject *goal;
    long index = 0;
    while ((goal = ((PathObject *)record->pathObject)->getChild(index)) != 0) {
        if (stricmp(goal->getTypeName(), OBJ_TYPE_EVENT_GOAL) == 0) {
            if (checkContestGradeRequirement(findContestEvent(gEventPathOracle,
                                        (long)goal->getString(ATTR_CONTEST_NAME))) == 0) {
                return 0;
            }
        }
        index++;
    }
    return 1;
}
#pragma cplusplus reset

long careerBracketReachedHandler(void *arg0) {
    char *name;
    long index;
    name = *(char *volatile *)((char *)arg0 + 4);
    index = findEventPathRecordByName((void *)*(volatile long *)&gEventPathOracle, name);
    if (index == 0)
        return 1;
    return isCareerPathCleared(getEventPathRecord((void *)gEventPathOracle,
        *(char **)((char *)getEventPathRecordByIndex((void *)gEventPathOracle, index - 1) + 4)));
}
/* Career-path branch handler for dispatchContestEventByName: a constant "return true" predicate
 * (the challenge-path handler challengeEventPathHandler behaves the same). */
long careerEventPathHandler(void) { return 1; }

extern void boundedSprintf(void *, int, const char *, ...);
#pragma cplusplus on
/* Write a contest's event-goal status text into outText (at most maxLen bytes):
 * the all-goals-cleared string when its path is complete, the previous-bracket
 * string when that bracket is cleared, otherwise the formatter's formatted
 * progress string from the event-goal locale table. */
extern "C" void formatEventGoalStatus(void *record, unsigned char *outText, int maxLen) {
    char formatBuffer[0x64];
    Fn8027C8B8Formatter *formatter;
    register char *eventGoalBase = gEventPathStringPool;
    register int remaining = maxLen;
    char *dest = (char *)outText;
    register void *object = record;
    char *source;

    if (isCareerPathCleared(object) != 0) {
        source = getLocalizedText(eventGoalBase + 0x128);
        dest = (char *)outText;
        goto copy_first;
count_first:
        remaining--;
        if (remaining > 0) goto copy_first;
        dest[-1] = 0;
        goto clear_first;
copy_first:
        if ((*dest++ = *source++) != 0) goto count_first;
clear_first:
        outText[0] = 0;
        goto done;
    }

    if (careerBracketReachedHandler(object) != 0) {
        source = getLocalizedText(eventGoalBase + 0x13C);
        dest = (char *)outText;
        goto copy_second;
count_second:
        remaining--;
        if (remaining > 0) goto copy_second;
        dest[-1] = 0;
        goto clear_second;
copy_second:
        if ((*dest++ = *source++) != 0) goto count_second;
clear_second:
        outText[0] = 0;
        goto done;
    }

    formatter = *(Fn8027C8B8Formatter **)((char *)object + 8);
    boundedSprintf(formatBuffer, 0x64, eventGoalBase + 0x160,
                formatter->format(eventGoalBase + 0xF0));
    source = getLocalizedText(formatBuffer);
    dest = (char *)outText;
    goto copy_third;
count_third:
    remaining--;
    if (remaining > 0) goto copy_third;
    dest[-1] = 0;
    goto done;
copy_third:
    if ((*dest++ = *source++) != 0) goto count_third;

done:
    return;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" long getContestContextValue(void);
extern "C" long getCurrentIdentSlot(void);
extern "C" void *getContestRecordEntry(long, long, long, long);
extern "C" long getGradeIndex(void);
#pragma cplusplus on
/* Challenge goal check: the contest's saved grade must reach the goal's "passing_grade". */ extern "C" long isContestGradePassing(void *contestEvent) {
    /* Challenge-mode event-path goal check: returns 1 when the contest's saved grade
     * (record +8) is at least as good as the grade named by the goal object's
     * "passing_grade" attribute, otherwise 0. */
    struct Iface {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual long getString(char *attrName);
    };
    struct FlagHolder { long value; } flagHolder;
    long &gradeMet = flagHolder.value;
    long contextValue;
    void *contestRecord;

    contextValue = getContestContextValue();
    contestRecord = getContestRecordEntry(getCurrentIdentSlot(), *(long *)((char *)contestEvent + 4),
                                contextValue, 0);
    gradeMet = 0;
    if (contestRecord != 0) {
        ((struct Iface *)(*(void **)((char *)contestEvent + 0x10)))->getString(ATTR_PASSING_GRADE);
        if (*(long *)((char *)contestRecord + 8) <= getGradeIndex())
            gradeMet = 1;
    }
    return gradeMet;
}
#pragma cplusplus off
/* Return 1 if the looked-up challenge contest record exists and its grade field (+8) is still zero. */
long hasChallengeContestRecord(struct ContestEvent *contestEvent) {
    long contextValue;
    void *contestRecord;
    long gradeMet;

    contextValue = getContestContextValue();
    contestRecord = getContestRecordEntry(getCurrentIdentSlot(), contestEvent->contestId, contextValue, 0);
    gradeMet = 0;
    if (contestRecord != 0 && *(long *)((char *)contestRecord + 8) == 0) {
        gradeMet = 1;
    }
    return gradeMet;
}

/* Event-path handler for contests whose path type is 1 (challenge): the branch
 * body was compiled out in this build, so it only reports the event as handled.
 * dispatchContestEventByName calls it for path type 1 and treats 1 as passed;
 * its career counterpart is careerEventPathHandler (path type 0). */
long challengeEventPathHandler(void) { return 1; }

#pragma cplusplus on
extern "C" long isContestGradePassing(void *arg0);
/* Challenge-mode goal check for one "event_path" (the record getEventPathRecord finds by name):
 * walks the path object's child nodes and, for every "event_goal" among them, looks the
 * contest named by its "contest_name" attribute up in the contest-event table (gEventPathOracle)
 * and asks isContestGradePassing whether the saved grade for that contest reaches the goal's
 * "passing_grade". Returns 0 as soon as one goal is still open, 1 once the whole path is
 * cleared. */
/* Check every "event_goal" child of an event_path object: return 0 as soon as one contest's saved grade misses its passing_grade, 1 once the whole path is cleared. */ extern "C" long isEventPathCleared(void *recordPtr) {
    /* A goal node: slot 0x8 gives its type name, slot 0x14 reads a string attribute. */
    struct GoalObject {
        virtual char *getTypeName();
        virtual void m1();
        virtual void m2();
        virtual char *getString(const char *name);
    };
    /* The "event_path" object: slot 0x60 returns its index-th child, 0 past the last. */
    struct PathObject {
        virtual void m0();
        virtual void m1();
        virtual void m2();
        virtual void m3();
        virtual void m4();
        virtual void m5();
        virtual void m6();
        virtual void m7();
        virtual void m8();
        virtual void m9();
        virtual void m10();
        virtual void m11();
        virtual void m12();
        virtual void m13();
        virtual void m14();
        virtual void m15();
        virtual void m16();
        virtual void m17();
        virtual void m18();
        virtual void m19();
        virtual void m20();
        virtual void m21();
        virtual GoalObject *getChild(long index);
    };
    struct EventPathRecord *record = (struct EventPathRecord *)recordPtr;
    GoalObject *goal;
    long index = 0;
    while ((goal = ((PathObject *)record->pathObject)->getChild(index)) != 0) {
        if (stricmp(goal->getTypeName(), OBJ_TYPE_EVENT_GOAL) == 0) {
            if (isContestGradePassing(findContestEvent(gEventPathOracle,
                                        (long)goal->getString(ATTR_CONTEST_NAME))) == 0) {
                return 0;
            }
        }
        index++;
    }
    return 1;
}
#pragma cplusplus reset

/* Challenge-path bracket-reached handler for isEventPathBracketReached: a constant "return true"
 * predicate -- challenge brackets are open from the start, paired with the career
 * handler careerBracketReachedHandler which checks the preceding bracket. */
/* Challenge-path bracket-reached handler for isEventPathBracketReached: always returns true (challenge brackets are open from the start), paired with careerBracketReachedHandler which checks the preceding bracket. */ long challengeBracketReachedHandler(void) { return 1; }

#pragma push
#pragma scheduling invalid_target
void formatChallengeEventPathStatus(long record, char *dst, long maxLen) {
    char *src;
    char ch;
    /* Writes the status text for a challenge event path into dst, truncated to maxLen bytes:
       "EventPath:COMPLETED" when the path is cleared, else "EventPath:CHALLENGE_UNLOCKED_PATH".
       `record` reaches isEventPathCleared in r3 through the no-argument cast call; keep that shape. */
    if (((long (*)(void))isEventPathCleared)()) {
        src = getLocalizedText(msgEventPathCompleted);
        goto copy_a;
    check_a:
        if (--maxLen > 0)
            goto copy_a;
        dst[-1] = 0;
        goto done;
    copy_a:
        ch = *src++;
        *dst++ = ch;
        if ((signed char)ch == 0)
            goto done;
        goto check_a;
    } else {
        src = getLocalizedText(msgEventPathChallengeUnlockedPath);
        goto copy_b;
    check_b:
        if (--maxLen > 0)
            goto copy_b;
        dst[-1] = 0;
        goto done;
    copy_b:
        ch = *src++;
        *dst++ = ch;
        if ((signed char)ch == 0)
            goto done;
        goto check_b;
    }
done:
    ;
}
#pragma scheduling on
#pragma pop

extern long sEpCareerVal;
#pragma use_lmw_stmw off
__declspec(section ".rodata") extern long sEpCareerVal;
#pragma use_lmw_stmw off
/* Load one career event entry: switch to mode 0x130, select the player group's ident slot, load the entry from "ep_career.val" into slot, then restore slot and game mode. */ void loadCareerEventEntry(long slot, long playerGroup, long entryIndex, long unused) {
    long savedMode;
    long savedIdentSlot;
    long restoredMode;
    savedMode = getGameMode();
    if (savedMode != 0x130) {
        if (savedMode != 0x134) unloadModeResources();
        loadModeResourcesThunk(0x130);
    }
    savedIdentSlot = getCurrentIdentSlot();
    if (savedIdentSlot != playerGroup) selectIdentSlot(playerGroup);
    acquireEventPathOracle(entryIndex);
    loadValueFileIntoTable(slot, &sEpCareerVal, 1);
    if (savedIdentSlot != playerGroup) selectIdentSlot(savedIdentSlot);
    releaseEventPathOracle();
    restoredMode = getGameMode();
    if (savedMode != restoredMode) {
        if (restoredMode != 0x134) unloadModeResources();
        if (savedMode != 0x134) loadModeResourcesThunk(savedMode);
    }
}

extern long sEpChalVal;
#pragma use_lmw_stmw off
__declspec(section ".rodata") extern long sEpChalVal;
#pragma use_lmw_stmw off
/* Temporarily switch mode/context, apply settings, run action on "ep_chal.val", then restore state. */
/* Temporarily switch to mode 0x130 and the given ident slot, load "ep_chal.val" into the table and run the challenge action, then restore the saved state. */ void loadChallengeEventEntry(long valueTable, long identSlot, long context, long arg3) {
    long savedMode;
    long savedIdentSlot;
    long currentMode;
    savedMode = getGameMode();
    if (savedMode != 0x130) {
        if (savedMode != 0x134) unloadModeResources();
        loadModeResourcesThunk(0x130);
    }
    savedIdentSlot = getCurrentIdentSlot();
    if (savedIdentSlot != identSlot) selectIdentSlot(identSlot);
    acquireEventPathOracle(context);
    loadValueFileIntoTable(valueTable, &sEpChalVal, 1);
    if (savedIdentSlot != identSlot) selectIdentSlot(savedIdentSlot);
    releaseEventPathOracle();
    currentMode = getGameMode();
    if (savedMode != currentMode) {
        if (currentMode != 0x134) unloadModeResources();
        if (savedMode != 0x134) loadModeResourcesThunk(savedMode);
    }
}

#pragma scheduling invalid_target
/* Look up contestName in the event-path table and dispatch by its path type:
 * 0 -> career handler, 1 -> challenge handler; unknown types are reported and treated as handled. */
long dispatchContestEventByName(long contestName) {
    long pathType = *findContestEvent(gEventPathOracle, contestName);
    switch (pathType) {
    case 0:
        return ((long (*)(void))careerEventPathHandler)();
    case 1:
        return ((long (*)(void))challengeEventPathHandler)();
    default:
        ((void (*)(const char *, ...))Abend_Panic)(sUnknownEventPathTypeMsg, contestName, pathType);
        return 1;
    }
}
/* Whether the contest named by contestName has reached its event-path grade requirement:
 * find its contest event and dispatch on the event-path type (0 = career, 1 = challenge) --
 * the career handler compares the saved grade with the one the grade table demands, the
 * challenge handler with the "passing_grade" attribute; an unknown type is reported and
 * counted as passed.  The record pointer is still in r3 when the handler is called, which
 * is why the call is written as taking no argument. */
long isContestGradeRequirementMet(long contestName) {
    struct ContestEvent *event = (struct ContestEvent *)findContestEvent(gEventPathOracle, contestName);
    long pathType = event->eventId;
    switch (pathType) {
    case 0:
        return ((long (*)(void))checkContestGradeRequirement)();
    case 1:
        return ((long (*)(void))isContestGradePassing)();
    default:
        /* "eventpath: contest %s has unknown event-path type %d" */
        ((void (*)(const char *, ...))Abend_Panic)(sUnknownEventPathTypeMsg, contestName, pathType);
        return 1;
    }
}

/* EventPath query for a contest name: looks the contest up in the manager's contest-event
 * array and asks the handler for its event-path type (0 = career, 1 = challenge) whether
 * the contest has a save record whose grade is still zero.  loadEventGoalEntry stores the answer
 * at +0x12 of the "event_goal" object it is reading. */
/* EventPath query for a contest name: looks the contest up in the manager's contest-event array and asks the career/challenge handler (hasCareerContestRecord / hasChallengeContestRecord) whether it has a save record whose grade is still zero; loadEventGoalEntry stores the answer at +0x12 of the "event_goal" object. */ long hasContestRecord(long contestName) {
    struct ContestEvent *event = (struct ContestEvent *)findContestEvent(gEventPathOracle, contestName);
    long pathType = event->eventId;
    switch (pathType) {
    case 0:
        return hasCareerContestRecord(event);
    case 1:
        return hasChallengeContestRecord(event);
    default:
        ((void (*)(const char *, ...))Abend_Panic)(sUnknownEventPathTypeMsg, contestName, pathType);
        return 1;
    }
}

#pragma cplusplus on
/* EventPath query for a contest name: looks the contest up in the oracle's
 * contest-event array, reads the "grade_table" difficulty property for the
 * current context (stageIndex -1), then follows that grade's info record
 * through the contest slot's stage-props object (virtual slot 21).  Returns
 * the first non-negative grade value (0..4) from the record, or 0 when the
 * record holds none.  loadEventGoalEntry stores the answer at +0x2C of the
 * "event_goal" object it is reading. */
extern "C" long getContestGrade(long contestName) {
    long *entry = findContestEvent(gEventPathOracle, contestName);
    long gradeId = getDifficultyProperty(sGradeTableProp,
                               *(long *)((char *)(long)gEventPathOracle + 0xB01C), -1);
    void *slot = getContestSlotEntry(*(long *)((char *)entry + 4));
    ContestStageProps *gradeTable = *(ContestStageProps **)((char *)slot + 0x20);
    char gradeInfo[0x18];
    long i;
    readGradeInfo(gradeInfo, gradeTable->lookup(gradeId));
    i = 0;
    do {
        long grade = getArrayElement(gradeInfo, i);
        if (grade >= 0)
            return grade;
        i++;
    } while (i < 5);
    return 0;
}

/* EventPath query for a bracket: finds the bracket's record in the manager's goal
 * table (gEventPathOracle + 0xAF0C, through findEventPathRecord) and asks the handler for that
 * record's event-path type (0 = career, 1 = challenge) whether the bracket has been
 * *reached*, that is whether the bracket ahead of it in the path is through.  The
 * career handler (careerBracketReachedHandler) looks this bracket up in the goal table, takes the
 * record before it and runs that path's goal check (isCareerPathCleared) on it -- a first
 * bracket of a path has nothing to clear -- while the challenge handler
 * (challengeBracketReachedHandler) is always reached, its brackets being open from the start.
 * loadEventGoalEntry stores the answer at +0x1F1 of the "event_path" object it is reading,
 * next to the "every goal cleared" answer of isEventPathBracketCleared; an unknown type is
 * reported and counted as reached.  The record pointer is still in r3 when the
 * handler is called, which is why the call is written as taking no argument. */
extern "C" long isEventPathBracketReached(long bracketName) {
    struct EventPathRecord *record =
        (struct EventPathRecord *)getEventPathRecord((void *)gEventPathOracle, (const char *)bracketName);
    long pathType = record->goalType;
    switch (pathType) {
    case 0:
        return ((long (*)(void))careerBracketReachedHandler)();
    case 1:
        return ((long (*)(void))challengeBracketReachedHandler)();
    default:
        ((void (*)(const char *, ...))Abend_Panic)(sUnknownBracketPathTypeMsg, bracketName, pathType);
        return 1;
    }
}

/* EventPath query for a bracket: finds the bracket's record in the manager's goal
 * table (gEventPathOracle + 0xAF0C) and asks the handler for that record's event-path
 * type (0 = career, 1 = challenge) whether every "event_goal" contest of the
 * bracket passes that mode's unlock check (checkContestGradeRequirement / isContestGradePassing compare the
 * contest's save record with what it takes to clear it).  Returns 0 as soon as one
 * goal fails, 1 when the bracket is through; an unknown type is reported and
 * counted as passed.  The record pointer is still in r3 when the handler is
 * called, which is why the call is written as taking no argument. */
/* EventPath query for a bracket: finds the bracket's record in the manager's goal table and asks the career/challenge handler (isCareerPathCleared / isEventPathCleared) whether every "event_goal" contest of the bracket passes that mode's unlock check; 0 as soon as one goal fails, 1 when the bracket is through, unknown type panics and counts as passed. */ extern "C" long isEventPathBracketCleared(long bracketName) {
    struct EventPathRecord *record =
        (struct EventPathRecord *)getEventPathRecord((void *)gEventPathOracle, (const char *)bracketName);
    long pathType = record->goalType;
    switch (pathType) {
    case 0:
        return ((long (*)(void))isCareerPathCleared)();
    case 1:
        return ((long (*)(void))isEventPathCleared)();
    default:
        ((void (*)(const char *, ...))Abend_Panic)(sUnknownBracketPathTypeMsg, bracketName, pathType);
        return 1;
    }
}
#pragma opt_propagation off
/* Look up the named event/contest path entry and copy its display text into outText.
 * Dispatches on the entry's type (0: formatted goal status, 1: completion/challenge string);
 * panics on an unknown type. */
/* Look up the named event-path entry in gEventPathOracle and copy its display text into outText: dispatches on the entry's goal type (0: formatted goal status, 1: completion/challenge string) and panics on an unknown type. */ extern "C" void getEventPathStatusText(long contestName, char *outText, long maxLen) {
    long *entry = getEventPathRecord((void *)gEventPathOracle, (const char *)contestName);
    long pathType = *entry;
    switch (pathType) {
    case 0:
        formatEventGoalStatus(entry, (unsigned char *)outText, maxLen);
        break;
    case 1:
        formatChallengeEventPathStatus((long)entry, outText, maxLen);
        break;
    default:
        ((void (*)(char *, ...))Abend_Panic)(sUnknownEventPathTypeMsg, contestName, pathType);
        break;
    }
}
/* Returns the current contest/event context value at +0xB01C of the shared EventPathOracle state. */ long getContestContextValue(void) {
#define oracle gEventPathOracle
    /* Returns the current contest/event context value stored at +0xB01C of the shared EventPathOracle. */
    return *(long *)((char *)oracle + 0xB01C);
#undef oracle
}

