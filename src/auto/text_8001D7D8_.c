// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

int __AXGetStackHead(int index) {
    /* Return the AX stack-head pointer registered at the given context index (a 5-entry table filled at runtime). */
    extern int lbl_802ED82C[];
    return lbl_802ED82C[index];
}

int strcmp(const char *, const char *);
/* Look up a grade name ("S", "A", "B", "C", "D") in gradeNames and return its
   0-based index, or -1 when the name is not one of the five grades. */
int getGradeIndex(char *gradeName) {
#pragma scheduling invalid_target
    extern char *gradeNames[];
    char **gradeNameEntry = gradeNames;
    int gradeIndex = 0;
    do {
        if ((*gradeNameEntry != 0) && (strcmp(*gradeNameEntry, gradeName) == 0)) return gradeIndex;
        ++gradeIndex;
        ++gradeNameEntry;
    } while (gradeIndex < 5);
    return -1;
}
/* Initialize an effect's 5-entry data block to -1 (no-entry sentinel). */ void initEffectDataBlock(int *effectData) {
    /* Initialize the effect's 5-entry data block to -1 (no-entry sentinel). */
    effectData[0] = -1;
    effectData[1] = -1;
    effectData[2] = -1;
    effectData[3] = -1;
    effectData[4] = -1;
}

/* Fill the grade-info block (current grade index and per-grade rank thresholds) from a grade record and return the block. */
int *readGradeInfo(int *info, void *gradeRecord) {
    extern void readGradeInfoFromRecord(int *, void *);
    readGradeInfoFromRecord(info, gradeRecord);
    return info;
}

typedef struct { int (*f0)(); int (*f1)(); int (*f2)(); int (*f3)(); int (*f4)(); int (*f5)(); int (*f6)(); int (*f7)(); int (*f8)(); } Vtbl;
typedef struct { Vtbl *vtable; } Obj;
int stricmp(const char *, const char *);
#pragma push
#pragma opt_unroll_loops off
#pragma cplusplus on
#pragma use_lmw_stmw off
/* Fill a grade-info block from a contest grade record: slot 5 gets the record's
   grade name index (default 2), slots 0-4 the per-grade thresholds read by key,
   and slot 4 is then cleared to 0. */
extern "C" void readGradeInfoFromRecord(int *gradeInfo, void *gradeRecord) {
    struct GradeRecord {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual char *getString(char *key, char *fallback);
        virtual void v5();
        virtual int getInt(char *key, int fallback);
    };
    extern char *gradeNames[];   /* {"S", "A", "B", "C", "D"} */
    extern char lbl_802FDB44[]; /* ROM string key for the grade name lookup */
    extern char lbl_802FDB54[]; /* ROM string key for the grade name fallback */
    int gradeIndex;
    char *recordName;

    gradeInfo[5] = -1;
    recordName = ((GradeRecord *)gradeRecord)->getString(lbl_802FDB44, lbl_802FDB54);
    for (gradeIndex = 0; gradeIndex < 5; gradeIndex++) {
        if (stricmp(gradeNames[gradeIndex], recordName) == 0)
            gradeInfo[5] = gradeIndex;
    }
    if (gradeInfo[5] == -1)
        gradeInfo[5] = 2;
    {
        int j = 5;
        while (j-- > 0) {
            gradeInfo[j] = ((GradeRecord *)gradeRecord)->getInt(gradeNames[j], -1);
        }
    }
    gradeInfo[4] = 0;
}
#pragma pop
/* Return index of first element in 5-value array within [0, maxValue], or -1 if none. */
/* Return the index (0-4) of the first of five values within [0, limit], or -1 if none qualifies. */ int findIndexWithinLimit(int *entries, int limit) {
    int entryValue;

    entryValue = entries[0];
    if (entryValue >= 0 && entryValue <= limit) {
        return 0;
    }
    entryValue = entries[1];
    if (entryValue >= 0 && entryValue <= limit) {
        return 1;
    }
    entryValue = entries[2];
    if (entryValue >= 0 && entryValue <= limit) {
        return 2;
    }
    entryValue = entries[3];
    if (entryValue >= 0 && entryValue <= limit) {
        return 3;
    }
    entryValue = entries[4];
    if (entryValue >= 0 && entryValue <= limit) {
        return 4;
    }
    return -1;
}

/* Return the element at `index` of the int array `values`. */ int getArrayElement(int *values, int index) {
    /* Return the element at index of an int array (e.g. the 5-entry effect data block). */
    return values[index];
}

