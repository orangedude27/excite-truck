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
void initEffectDataBlock(int *effectData) {
    /* Initialize the effect's 5-entry data block to -1 (no-entry sentinel). */
    effectData[0] = -1;
    effectData[1] = -1;
    effectData[2] = -1;
    effectData[3] = -1;
    effectData[4] = -1;
}

/* Fill an info array from a handle via fn_8001D8B4 and return the array pointer. */
/* Fill the grade-info block (current grade index and per-grade rank thresholds) from a grade record and return the block. */ /* Fill an 11-int grade info block from a looked-up grade record (via fn_8001D8B4) and return the block. */ int *readGradeInfo(int *info, void *gradeRecord) {
    extern void fn_8001D8B4();
    fn_8001D8B4(info, gradeRecord);
    return info;
}

typedef struct { int (*f0)(); int (*f1)(); int (*f2)(); int (*f3)(); int (*f4)(); int (*f5)(); int (*f6)(); int (*f7)(); int (*f8)(); } Vtbl;
typedef struct { Vtbl *vtable; } Obj;
int stricmp(const char *, const char *);
#pragma opt_unroll_loops off
void fn_8001D8B4(int *arg0, void *arg1, int arg2) {
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
    struct Obj { void **vtable; };
    extern char *gradeNames[];
    extern char lbl_802FDB44[];
    extern char lbl_802FDB54[];
    struct Obj *obj = (struct Obj *)arg1;
    int i;
    char *name;

    arg0[5] = -1;
    name = ((char *(*)(void *, char *, char *))obj->vtable[6])(
        arg1, lbl_802FDB44, lbl_802FDB54);
    for (i = 0; i < 5; i++) {
        if (stricmp(gradeNames[i], name) == 0)
            arg0[5] = i;
    }
    if (arg0[5] == -1)
        arg0[5] = 2;
    {
        int *dst = &arg0[5];
        char **src = &gradeNames[5];
        while (i-- > 0) {
            *dst = ((int (*)(void *, char *, int))obj->vtable[8])(
                arg1, *src, -1);
            dst--;
            src--;
        }
    }
    arg0[4] = 0;
}
#pragma opt_unroll_loops reset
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

int getArrayElement(int *values, int index) {
    /* Return the element at index of an int array (e.g. the 5-entry effect data block). */
    return values[index];
}

