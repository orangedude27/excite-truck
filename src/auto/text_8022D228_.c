// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#pragma use_lmw_stmw off
#pragma small_data off
extern int sprintf(char *, const char *, ...);
extern char gFloatGaugeFormat[8];
extern float gFloatGaugeRoundEps;
extern float sRoundingHalf;
extern double lbl_805635C8;
extern char floatGaugeVtable[];
extern float lbl_805635C0;
extern float lbl_805635C4;

extern char *strcpy(char *, const char *);
void fn_80128668(void);
extern char *UITable_GetCell(void *, int, int);
extern char *strncpy(char *, const char *, unsigned long);
extern double fabs(double);
extern float s_floatEpsilon[];
extern void *operatorNewArray(int, const char *);
extern char sAllocTagStrings[];
extern char lbl_80340114[];
/* A "UITB" text table: rows x columns of strings packed into one character buffer,
   each cell holding one tag byte and then its text. Cells are written by UITable_WriteCell
   and read back by UITable_ReadCellText. */
typedef struct UITable {
    char *text;        /* 0x00 "UITable:buf": every cell's string */
    int columns;       /* 0x04 */
    int rowsUsed;      /* 0x08 highest row written + 1 */
    int rows;          /* 0x0C capacity */
    int rowsInit;      /* 0x10 capacity the text buffer was sized for */
    int rowSize;       /* 0x14 bytes of text per row: sum of (column size + 1) */
    int *columnSizes;  /* 0x18 "column_wids": string capacity of each column */
    int *columnStarts; /* 0x1C "column_offs": where each column starts in a row */
    int cursor;        /* 0x20 field_2C shared over the row count, see fn_8022D924 */
    int updates;       /* 0x24 bumped by every change */
    int magic;         /* 0x28 'UITB' */
    int field_2C;      /* 0x2C -1 as built */
} UITable;

/* Allocation-tag strings held in the pool at sAllocTagStrings ("StringList"). */
#define UITAG_COLUMN_SIZES 0x38  /* "column_wids" */
#define UITAG_COLUMN_STARTS 0x44 /* "column_offs" */
#define UITAG_TEXT 0x50          /* "UITable:buf" */
#define UITABLE_MAGIC 0x55495442 /* 'UITB' */

/* A fixed-capacity string list built by stringListInit: `capacity` entry buffers of
 * entrySize+1 bytes each, referenced through the pointer table at +0x10. */
typedef struct StringList {
    int capacity;    /* 0x00 entries allocated at init */
    int entrySize;   /* 0x04 max text length per entry */
    int count;       /* 0x08 entries filled so far */
    int totalAdded;  /* 0x0C cumulative entries appended */
    char **entries;  /* 0x10 pointer table of `capacity` entry buffers */
} StringList;

/* fn_80128668 is the game's C++ operator delete (MemFreeRing(ptr, 3)); renaming it
 * project-wide exceeds the 15-unit rebuild limit (260 units reference it). */
#pragma scheduling invalid_target
/* Initialize a StringList: store capacity (+0), entry size (+4) and count 0 (+8), allocate the pointer table and one (entrySize+1)-byte buffer per entry. */ void *stringListInit(void *list, int capacity, int entrySize, int reserved) {
    /* Initialize a fixed-capacity string list: store capacity/count/maxLen and allocate
     * the pointer table plus one (maxLen+1)-byte buffer per entry. */
    int entryOffset;
    int index;
    void *listCopy;
    *(int *)list = capacity;
    *(int *)((char *)list + 4) = entrySize;
    listCopy = list;
    *(int *)((char *)list + 8) = 0;
    *(void **)((char *)list + 0x10) = operatorNewArray(capacity * 4, sAllocTagStrings);
    index = 0;
    entryOffset = 0;
    while (index < capacity) {
        *(void **)((char *)*(void **)((char *)listCopy + 0x10) + entryOffset) = operatorNewArray(entrySize + 1, lbl_80340114);
        index++;
        entryOffset += 4;
    }
    return listCopy;
}
#pragma scheduling on
void *stringListDestroy(StringList *list, int freeObject) {
    /* Free every entry buffer and the pointer table of a StringList; when freeObject > 0
     * also free the list object itself through operator delete. Returns the list. */
    int offset;
    int index;
    if (list != 0) {
        index = 0;
        offset = 0;
        while (index < list->capacity) {
            freeNewArrayBlock(*(void **)((char *)list->entries + offset));
            offset += 4;
            index++;
        }
        freeNewArrayBlock(list->entries);
        if (freeObject > 0) ((void (*)(void *))fn_80128668)(list);
    }
    return list;
}
#pragma scheduling on
/* Append a string entry into a fixed-capacity string table, storing a per-entry tag byte after the null terminator. */
/* Append a string entry to a fixed-capacity StringList, storing a per-entry tag byte after the null terminator. */ void stringListAppend(void *list, const char *text, char tag) {
    if (*(int *)((char *)list + 8) < *(int *)((char *)list)) {
        strncpy((*(char ***)((char *)list + 0x10))[*(int *)((char *)list + 8)],
                text, *(int *)((char *)list + 4));
        (*(char ***)((char *)list + 0x10))[*(int *)((char *)list + 8)]
            [*(int *)((char *)list + 4) - 1] = 0;
        (*(char ***)((char *)list + 0x10))[*(int *)((char *)list + 8)]
            [*(int *)((char *)list + 4)] = tag;
        (*(int *)((char *)list + 8))++;
        (*(int *)((char *)list + 0xC))++;
    }
}

/* Look up entry `index` of a StringList: return its text buffer and, when `tagOut` is
 * non-null, hand back the per-entry tag byte stringListAppend stored just past the text
 * (entry[entrySize]). Out-of-range indexes yield a null entry and a 0 tag. */
char *stringListGetEntry(StringList *list, int index, int *tagOut) {
    if (index >= 0 && index < list->count) {
        if (tagOut != 0) {
            *tagOut = ((signed char *)list->entries[index])[list->entrySize];
        }
        return list->entries[index];
    }
    if (tagOut != 0) *tagOut = 0;
    return 0;
}

extern void uiTableClear();
#pragma scheduling invalid_target
/* Build a "UITB" text table in the caller's record: `rows` rows of `columns` strings,
 * every cell one tag byte followed by its text, all packed into a single buffer of
 * rows * rowSize bytes. Allocates the column size and column offset tables and the
 * cell buffer (tags "column_wids", "column_offs" and "UITable:buf"), lays the columns
 * out back to back in a row, and clears the buffer. Returns the table. */
/* Build a UITB text table: allocate its column-size, column-offset and packed tag/text buffers and set its geometry. */ void *uiCreateTable(UITable *table, int rows, int columns, const int *__restrict columnWidths) {
    char *tagStrings;
    int tableBytes;
    int column;
    tagStrings = sAllocTagStrings;
    tableBytes = columns * 4;
    table->rows = rows;
    table->rowsUsed = 0;
    table->columns = columns;
    table->columnSizes = operatorNewArray(tableBytes, tagStrings + UITAG_COLUMN_SIZES);
    table->columnStarts = operatorNewArray(tableBytes, tagStrings + UITAG_COLUMN_STARTS);
    table->rowsInit = rows;
    table->field_2C = -1;
    table->updates = 0;
    table->magic = UITABLE_MAGIC;
    table->rowSize = 0;
    for (column = 0; column < columns; column++) {
        table->columnSizes[column] = columnWidths[column];
        table->columnStarts[column] = table->rowSize;
        table->rowSize += table->columnSizes[column] + 1;
    }
    table->text = operatorNewArray(rows * table->rowSize, tagStrings + UITAG_TEXT);
    uiTableClear(table);
    return table;
}
/* Clears a UITable's cell buffer and its used-row/cursor counters, then bumps its
 * update counter so readers refresh. */
void uiTableClear(UITable *table) {
    memset(table->text, 0, table->rows * table->rowSize);
    table->rowsUsed = 0;
    table->cursor = 0;
    table->updates += 1;
}

/* Destroy table buffers and optionally free the table object. */
/* Frees the UI table's buffers and, if shouldFree, destroys the table object; returns the pointer. */ void *uiTableDestroy(void *table, int shouldFree) {
    if (table != 0) {
        freeNewArrayBlock(*(int *)((char *)table + 0x18));
        freeNewArrayBlock(*(int *)((char *)table + 0x1C));
        freeNewArrayBlock(*(int *)table);
        if (shouldFree > 0) ((void (*)(void *))fn_80128668)(table);
    }
    return table;
}

#pragma push
#pragma dont_inline on
/* Returns a pointer to the text buffer cell at (row, column) of a UITable. */
/* Returns the text buffer cell at (row, column) of a UITable. */ char *UITable_GetCell(void *table, int row, int column) {
    return ((UITable *)table)->text +
           row * ((UITable *)table)->rowSize +
           ((UITable *)table)->columnStarts[column];
}
#pragma pop

/* RealName: UITable_ReadCell
 * Returns a pointer to the text of a UITable cell (after the tag byte) and,
 * if outTag is non-null, stores the cell's signed tag byte there.
 */
/* Returns a pointer to the text of a UITable cell (after its tag byte) and, if outTag is non-null, stores the cell's signed tag byte there. */ char *UITable_ReadCellText(void *table, int row, int column, int *outTag) {
    char *cell = UITable_GetCell(table, row, column);
    if (outTag != 0) *outTag = (signed char)*cell;
    return cell + 1;
}

#pragma scheduling reset
/* Write a string cell in a fixed-stride text table: store the tag byte, copy the
   text up to the column's capacity, grow the used row count, and bump the change
   counter so readers know the table was modified. */
void UITable_WriteCell(UITable *table, int row, int column, const char *text, signed char tag) {
    char *cell = UITable_GetCell(table, row, column);
    int nextRow = row + 1;
    int capacity;
    if (nextRow > table->rowsUsed) table->rowsUsed = nextRow;
    capacity = table->columnSizes[column];
    *cell = tag;
    strncpy(cell + 1, text, capacity);
    cell += capacity;
    *cell = 0;
    table->updates += 1;
}
#pragma scheduling on
void fn_8022D924(volatile int *p, int arg1) {
    int cnt = p[0x24 / 4];
    int v = p[0x2C / 4];
    p[0x10 / 4] = arg1;
    p[0x24 / 4] = cnt + 1;
    if (v < 0) return;
    if (v >= 0) { int t = v; arg1 = t; goto divide; }
    return;
store:
    cnt = p[0x24 / 4];
    p[0x20 / 4] = arg1;
    p[0x24 / 4] = cnt + 1;
    return;
divide:
    cnt = p[0x10 / 4];
    p[0x2C / 4] = arg1;
    arg1 = arg1 / cnt;
    p[0x24 / 4] = p[0x24 / 4] + 1;
    goto store;
}
/* Indexed accessor: returns the address of the index-th entry in a 40-byte-record array. */
/* Indexed accessor: returns the address of the index-th entry in a 40-byte-record array. */ int gridMenuEntryAt(int *basePtr, int index) {
    return *basePtr + index * 0x28;
}

#pragma scheduling on
/* Construct a FloatGauge: install floatGaugeVtable, remember where the current
 * value lives (+0x18), the display range (+0x04/+0x08) and the value clamp
 * range (+0x0C/+0x10); derive the snap step at +0x14 as tick/(displayMax -
 * displayMin) and count tick's decimal places (up to 4) into +0x1C, which
 * FloatGauge_FormatValue later uses for its "%1.*f" precision. */
void initFloatGauge(void *gauge, void *valuePtr, float displayMin, float displayMax,
                    float tick, float minValue, float maxValue) {
    float value = tick;
    *(void **)((char *)gauge + 0x18) = valuePtr;
    *(void **)gauge = floatGaugeVtable;
    *(float *)((char *)gauge + 4) = displayMin;
    *(float *)((char *)gauge + 8) = displayMax;
    *(float *)((char *)gauge + 0xC) = minValue;
    *(float *)((char *)gauge + 0x10) = maxValue;
    *(int *)((char *)gauge + 0x1C) = 0;
    while (value - (float)(int)value > 0.001f && *(int *)((char *)gauge + 0x1C) < 4) {
        value *= 10.0f;
        (*(int *)((char *)gauge + 0x1C))++;
    }
    *(float *)((char *)gauge + 0x14) = tick / (displayMax - displayMin);
}
/* FloatGauge scalar deleting destructor: free the gauge (fn_80128668, MemFreeRing source 3) when deleteFlag is positive, then return it. */ int deleteFloatGauge(int gauge, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (gauge != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return gauge;
}

/* RealName: FloatGauge_FormatValue. Constants used when printing a gauge value. */
#define GAUGE_FLOAT_FORMAT gFloatGaugeFormat   /* "%1.*f" */
#define GAUGE_ROUND_EPS gFloatGaugeRoundEps      /* 0.0004: nudges the printed value up */
#pragma push
#pragma scheduling invalid_target
/* Format a FloatGauge's value as a decimal string: the interpolated value
 * (min + value*(max-min)) is printed with the gauge's fixed decimal precision. */
/* Print a FloatGauge's current value as text: sprintf(out, "%1.*f", decimals, min + eps + value*(max-min)). */ void formatFloatGaugeValue(void *gauge, char *out) {
    register void *gaugeData = gauge;
    register float displayMax = *(volatile float *)((char *)gauge + 8);
    register float displayMin = *(volatile float *)((char *)gaugeData + 4);
    register float displayRange = displayMax - displayMin;
    register float value = **(float **)((char *)gaugeData + 0x18);
    register int decimalPlaces = *(int *)((char *)gaugeData + 0x1C);
    sprintf(out, GAUGE_FLOAT_FORMAT, decimalPlaces, GAUGE_ROUND_EPS + (displayMin + value * displayRange), displayRange, displayMin);
}
#pragma pop
/* Normalize a float gauge's current value into [0, 1] as (value - min)/(max - min):
 * min/max live at +0x0C/+0x10 and +0x18 points to the gauge's current value. */
float normalizeFloatGaugeValue(void *gauge) {
    /* Normalize a FloatGauge's current value into [0, 1] as (value - min)/(max - min):
       min/max live at +0x0C/+0x10 and +0x18 points to the gauge's current value. */
    float low = *(float *)((char *)gauge + 0xC);
    return (**(float **)((char *)gauge + 0x18) - low) / (*(float *)((char *)gauge + 0x10) - low);
}

/* FloatGauge value setter: interpolate minValue + t*(maxValue-minValue), snap to the gauge's step (0x14) with round-to-nearest, and store through the +0x18 value pointer. */ void setFloatGaugeValueQuantized(void *gauge, float t) {
    /* Quantize an interpolated value (low + t*(high-low)) to step increments and store it. */
    float high = *(float *)((char *)gauge + 0x10);
    float low = *(float *)((char *)gauge + 0x0C);
    float step = *(float *)((char *)gauge + 0x14);
    **(float **)((char *)gauge + 0x18) = step * (float)(int)(sRoundingHalf + ((low + t * (high - low)) / step));
}

#pragma push
#pragma scheduling invalid_target
/* Format an int gauge's current value into text using the gauge's printf format. */ void renderIntGaugeText(void *gauge, char *text) {
    /* Format an int gauge's current value into text using the gauge's printf format. */
    int value = **(int **)((char *)gauge + 4);
    sprintf(text, *(char **)((char *)gauge + 0x10), value, gauge);
}
#pragma pop
/* Initialize a repeating counter/timer object. */
/* Initialize a wide-tag-processor object: store its two text pointers, set the tab step and derive the counter as the first multiple of tabStep that is >= 5, then clear the trailing fields. */ void initTagProcessorFields(void *processor, int textA, int textB, int tabStep, int extra) {
    *(int *)processor = textA;
    *(int *)((char *)processor + 4) = textB;
    *(int *)((char *)processor + 0x10) = tabStep;
    *(int *)((char *)processor + 8) = tabStep;
    while (*(int *)((char *)processor + 8) < 5) {
        *(int *)((char *)processor + 8) += *(int *)((char *)processor + 0x10);
    }
    *(int *)((char *)processor + 0x14) = extra;
    *(int *)((char *)processor + 0xC) = 0;
    *(char *)((char *)processor + 0x18) = 0;
}

/* FloatGauge scalar deleting destructor: free the gauge (fn_80128668, MemFreeRing source 3) when deleteFlag is positive, then return it. */ int destroyIfFlagged(int gauge, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object when deleting, then return it. */
    if (gauge != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return gauge;
}

/* A circular index selector: `index` walks [0, count) over parallel element arrays. */
typedef struct IndexSelector {
    int *values;  /* 0x00 */
    int *tags;    /* 0x04 */
    int field8;   /* 0x08 */
    int index;    /* 0x0C current index */
    int count;    /* 0x10 number of elements */
} IndexSelector;

#pragma dont_inline on
/* Return the element of the selector's values array at its current index. */
/* Returns the values[] element of the IndexSelector at its current index. */ int selectorPeekElement(IndexSelector *selector) {
    int *values = selector->values;
    return values[selector->index];
}
#pragma dont_inline off

/* Return the IndexSelector's tags[] element at its current index. */
int selectorPeekTag(IndexSelector *selector) {
    return selector->tags[selector->index];
}

/* Advance the IndexSelector's index by one, wrapping back to 0 when it reaches the count. */
void advanceSelectorIndex(IndexSelector *selector) {
    int nextIndex = selector->index + 1;
    selector->index = nextIndex;
    if (nextIndex >= selector->count) selector->index = 0;
}

/* Step the IndexSelector index back one, wrapping to count-1 when below zero (inverse of advanceSelectorIndex). */ void decrementSelectorIndex(IndexSelector *selector) {
    /* Step the selector's index back by one, wrapping to count-1 when it falls below zero (the inverse of advanceSelectorIndex). */
    int index = selector->index - 1;
    selector->index = index;
    if (index < 0) selector->index = selector->count - 1;
}

#pragma dont_inline on
// Wraps the index at +0xC into [0, count) by subtracting the count at +0x10.
/* Set the IndexSelector's index to `index`, wrapping into [0, count) by repeated subtraction. */ void setSelectorIndexWrapped(void *selector, int index) {
    int count;
    *(int *)((char *)selector + 0xC) = index;
    goto check;
loop:
    *(int *)((char *)selector + 0xC) -= count;
check:
    count = *(int *)((char *)selector + 0x10);
    if (*(int *)((char *)selector + 0xC) >= count) goto loop;
}
#pragma dont_inline off

/* Read the IndexSelector's element at `index` without keeping the change: wrap the index in, fetch values[index], restore the saved index. */ int peekSelectorElementAt(void *selector, int index) {
    /* Temporarily set the index at +0xC to arg1 via setSelectorIndexWrapped, fetch the element
     * at that index with selectorPeekElement, then restore the saved index and return it. */
    int saved = *(int *)((char *)selector + 0xC);
    int value;
    setSelectorIndexWrapped(selector, index);
    value = selectorPeekElement(selector);
    setSelectorIndexWrapped(selector, saved);
    return value;
}

#pragma push
#pragma use_lmw_stmw off
/* Initializes a table of 0x10-byte string slots by copying `count` names from
 * `names`, then stores the count at +0x40 and `extra` at +0x44. Returns `dest`. */
/* Initialize a table of 0x10-byte string slots by copying count names, store the count at +0x40 and extra at +0x44, return dest. */ void *stringListInitNames(void *dest, char **names, int count, int extra) {
    char **namePtr = names;
    char *slot = (char *)dest;
    int index = 0;
    while (index < count) {
        strcpy(slot, *namePtr);
        namePtr++;
        slot += 0x10;
        index++;
    }
    *(int *)((char *)dest + 0x40) = count;
    *(int *)((char *)dest + 0x44) = extra;
    return dest;
}
#pragma pop
/* Deleting destructor of a name table (the fixed 0x10-byte-slot table that
 * stringListInitNames fills, count word at +0x40): clear the count, then hand the
 * table to the C++ delete entry point (fn_80128668) when deleteFlag > 0. */
void *destroyNameTable(void *table, int deleteFlag) {
#define mCount ((char *)table + 0x40)
#define DeleteObject fn_80128668
    if (table != 0) {
        *(int *)mCount = 0;
        if (deleteFlag > 0) DeleteObject();
    }
    return table;
#undef mCount
#undef DeleteObject
}

/* Return the number of entries stored in the 16-byte-slot string table (+0x40). */
/* Return the number of entries stored in the 16-byte-slot string table (+0x40). */ int stringListGetCount(void *table) { return *(int *)((char *)table + 0x40); }

/* Return the extra field (+0x44) of the 16-byte-slot string table. */
/* Returns the last entry field (+0x44) of the 16-byte-slot string table. */ int stringTableGetLastEntry(void *stringTable) {
    struct TableHeader { char pad[0x44]; int extra; };
    return ((struct TableHeader *)stringTable)->extra;
}

/* Return a pointer to the index-th 16-byte string entry of the entry string table. */
int stringTableGetEntry(int table, int index) { return table + index * 16; }

/* Return a float gauge's value pointer (the word at +0x18) in *valuePtrOut and write the type code 4 to *typeOut. */
/* Returns a float gauge's value pointer (word at +0x18) and its type code 4. */ void getFloatGaugeValue(void *gauge, int *valuePtrOut, int *typeOut) {
    *valuePtrOut = *(int *)((char *)gauge + 0x18);
    *typeOut = 4;
}

/* Round a float gauge value up to a multiple of its step, clamped to the gauge maximum. */ void snapGaugeValueUp(void *gauge) {
    /* Snap a float gauge's value up to a multiple of its step (rounding via
     * 0.5), then clamp it so it does not exceed the gauge's maximum at +0x10. */
    float *value = *(float **)((char *)gauge + 0x18);
    float step = *(float *)((char *)gauge + 0x14);
    float snapped = step * (float)(int)(0.5f + ((*value + step) / step));
    float maxValue = *(float *)((char *)gauge + 0x10);
    *value = (maxValue < snapped) ? maxValue : snapped;
}
#pragma push
#pragma opt_propagation off
#pragma scheduling invalid_target
/* Round a float gauge value down to a multiple of its step, clamped to the gauge minimum. */ void snapGaugeValueDown(void *gauge) {
    /* Snap a float gauge's value down to a multiple of its step (rounding via
     * 0.5), then clamp it so it does not fall below the gauge's minimum at +0x0C. */
    float *value = *(float **)((char *)gauge + 0x18);
    float step = *(float *)((char *)gauge + 0x14);
    float snapped = step * (float)(int)(0.5f + ((*value - step) / step));
    float minValue = *(float *)((char *)gauge + 0x0C);
    *value = (minValue > snapped) ? minValue : snapped;
}
/* Return 1 when the float gauge's value differs from its max (+0x10) beyond the zero epsilon. */ int floatGaugeNotAtMax(void *object) {
#define gZeroEpsilon s_floatEpsilon
    /* Return 0 when |the float at +0x10 minus the float pointed to by +0x18| is within the zero epsilon, else 1. */
    float current = *(float *)((char *)object + 0x10);
    float *value_ptr = *(float **)((char *)object + 0x18);
    float value = *value_ptr;
    float mag = (float)__fabs(current - value);
    if (mag <= *(float *)(void *)&gZeroEpsilon) return 0;
    if (mag > *(float *)(void *)&gZeroEpsilon) return 1;
    return 1;
#undef gZeroEpsilon
}
#pragma pop
extern double __fabs(double);
#pragma push
#pragma optimization_level 1
/* Return 1 when the float gauge's current value differs from its minimum (+0x0C)
 * by more than the zero epsilon, else 0 (mirrors floatGaugeNotAtMax for +0x10). */
int floatGaugeNotAtMin(void *gauge) {
    float min = *(float *)((char *)gauge + 0xC);
    float *value_ptr = *(float **)((char *)gauge + 0x18);
    float value = *value_ptr;
    float mag = (float)__fabs(min - value);
    if (mag <= *(float *)(void *)&s_floatEpsilon) return 0;
    if (mag > *(float *)(void *)&s_floatEpsilon) return 1;
    return 1;
}
#pragma pop
/* Return an int gauge's value pointer (the word at +0x04) in *valuePtrOut and write the type code 4 to *typeOut. */
/* Returns the int gauge's value pointer (the word at +0x04) in *valuePtrOut and writes type code 4 to *typeOut. */ void intGaugeGetFieldValuePtr(void *gauge, int *valuePtrOut, int *typeOut) {
    *valuePtrOut = *(int *)((char *)gauge + 4);
    *typeOut = 4;
}

/* An int gauge: +0x04 int *value it owns, +0x08 min, +0x0C max, +0x10 a printf
 * format for the value (renderIntGaugeText).  intGaugeStepUp / stepGaugeValueDown step it up and
 * down inside [min, max], intGaugeCanStepUp / intGaugeCanStepDown test value != max / min,
 * normalizeRangeValue normalizes it and interpolateGaugeValue interpolates into it.
 * (The float gauges next door keep their value pointer at +0x18 instead.) */
/* Step an int gauge's value up by one, clamped to its [min, max] range; stepGaugeValueDown is the opposite half. */ void intGaugeStepUp(void *gauge) {
    /* Step an int gauge's value up by one, held inside its [min, max] range. */
    int value;
    int max;
    int *valuePtr;
    int stepped;
    int min;
    valuePtr = *(int **)((char *)gauge + 4);
    max = *(int *)((char *)gauge + 0xC);
    value = *valuePtr;
    if (max < value + 1) {
        stepped = max;
    } else {
        stepped = value + 1;
    }
    min = *(int *)((char *)gauge + 8);
    if (stepped > min) {
        min = stepped;
    }
    *valuePtr = min;
}

/* Step an int gauge's value down by one, held inside its [min, max] range:
 * value = max(min, min(max, *valuePtr - 1)).  The gauge points at the value it
 * owns at +0x04 and keeps its low and high limits at +0x08 and +0x0C;
 * intGaugeStepUp is the step-up half of the pair, and intGaugeCanStepDown / intGaugeCanStepUp
 * say whether stepping down / up would change the value at all. */
/* Step an int gauge's value down by one, clamped to its [min, max] range; stepGaugeValueUp is the opposite half. */ void stepGaugeValueDown(void *gauge) {
    int value;
    int max;
    int *valuePtr;
    int stepped;
    int min;
    valuePtr = *(int **)((char *)gauge + 4);
    max = *(int *)((char *)gauge + 0xC);
    value = *valuePtr;
    if (max < value - 1) {
        stepped = max;
    } else {
        stepped = value - 1;
    }
    min = *(int *)((char *)gauge + 8);
    if (stepped > min) {
        min = stepped;
    }
    *valuePtr = min;
}

extern char *UITable_GetCell(void *, int, int);
extern char *strncpy(char *, const char *, unsigned long);
extern double fabs(double);
/* Returns nonzero while an int gauge's value has not reached its max (+0x0C),
 * i.e. stepping the gauge up would still change the value. */
/* Returns nonzero while an int gauge's value has not reached its max (+0x0C), i.e. stepping the gauge up would still change the value. */ int intGaugeCanStepUp(void *gauge) {
    int *valuePtr = *(int **)((char *)gauge + 4);
    return *(int *)((char *)gauge + 0xC) != *valuePtr;
}

/* Returns nonzero while an int gauge's value has not reached its min (+0x08),
 * i.e. stepping the gauge down would still change the value. */
/* Nonzero while the int gauge's value has not reached its min (+0x08), i.e. stepping the gauge down would still change the value. */ int intGaugeCanStepDown(void *gauge) {
    int *valuePtr = *(int **)((char *)gauge + 4);
    return *(int *)((char *)gauge + 8) != *valuePtr;
}

#pragma scheduling invalid_target
/* Returns the normalized progress (value - min) / (max - min) of the value pointed to by range->valuePtr over [range->minValue, range->maxValue]. */ float normalizeRangeValue(void *range) {
    /* Return normalized progress of *arg0->value within [arg0->min, arg0->max] as (value - min) / (max - min). */
    int minValue = *(int *)((char *)range + 8);
    int denominator = *(int *)((char *)range + 0xC) - minValue;
    int numerator = **(int **)((char *)range + 4) - minValue;
    float convertedNumerator = (float)numerator;
    float convertedDenominator = (float)denominator;
    return convertedNumerator / convertedDenominator;
}
#pragma scheduling on
/* Set the pointed-to value by interpolating from base (+8) toward max (+0xC) by t. */
void interpolateGaugeValue(void *gauge, float t) {
    int base = *(int *)((char *)gauge + 8);
    *(int *)*(int **)((char *)gauge + 4) = base + (int)(t * (float)(*(int *)((char *)gauge + 0xC) - base));
}

/* FloatGauge scalar deleting destructor: free the gauge (fn_80128668, MemFreeRing source 3) when deleteFlag is positive, then return it. */ int deleteIntGauge(int gauge, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (gauge != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return gauge;
}

