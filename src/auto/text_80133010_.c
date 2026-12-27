// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

// Options files: readOptionsFile parses a text file ("default.opt", written back
// out as "options.dat") into the table optionsTable, which optionsInit
// allocates here.  findOrAddOption looks an option up by section + key and adds it
// when it is missing; LoadIntOptionValue/setIntOption/setFloatOption/setBoolOption/
// setStringOption read and write the typed values it keeps.

// Fourcc the resource manager (getResourceData) looks an options file up by.
#define OPTIONS_TAG 0x424F5054  // 'BOPT'
#define OPTIONS_FILE_VERSION 2  // the "version 2" line a file starts with
#define OPTIONS_MAX_ENTRIES 500 // options the table holds (0x1F4)
#define OPTIONS_LINE_SIZE 0x100 // line buffer readOptionsFile reads into

// The "[SECTION]" an option was written under.  optionSectionFromName turns a section
// name into one of these (the 17 names are in sOptionSectionNames) and answers
// OPTIONS_SECTION_NONE for a name it doesn't know; readOptionsFile takes
// OPTIONS_SECTION_NONE for its section argument to mean "every section".
typedef enum OptionSection {
    OPTIONS_SECTION_GLOBAL = 0,
    OPTIONS_SECTION_GX = 1,
    OPTIONS_SECTION_AI = 2,
    OPTIONS_SECTION_MULTI = 3,
    OPTIONS_SECTION_SOUND = 4,
    OPTIONS_SECTION_GAME = 5,
    OPTIONS_SECTION_PHYSICS = 6,
    OPTIONS_SECTION_TRKEDIT = 7,
    OPTIONS_SECTION_CONTROL = 8,
    OPTIONS_SECTION_CONTROL1 = 9,
    OPTIONS_SECTION_CONTROL2 = 10,
    OPTIONS_SECTION_CONTROL3 = 11,
    OPTIONS_SECTION_PLAYER0 = 12,
    OPTIONS_SECTION_PLAYER1 = 13,
    OPTIONS_SECTION_PLAYER2 = 14,
    OPTIONS_SECTION_PLAYER3 = 15,
    OPTIONS_SECTION_PLAYER_CAREER = 16,

    OPTIONS_SECTION_COUNT = 17, // names in sOptionSectionNames
    OPTIONS_SECTION_NONE = 18   // unknown section / "any section"
} OptionSection;

// How an option's value was last written; the parser leaves 0 on the values it
// read straight out of the file.
typedef enum OptionValueType {
    OPTIONS_VALUE_FILE = 0,
    OPTIONS_VALUE_BOOL = 1,   // setBoolOption
    OPTIONS_VALUE_INT = 2,    // setIntOption
    OPTIONS_VALUE_STRING = 3, // setStringOption
    OPTIONS_VALUE_FLOAT = 4   // setFloatOption
} OptionValueType;

// Why the save system (src/game/memcard.c) calls a save record's call-back
// around the memcpy of the record's bytes; the options record ('OPTS') uses
// optionsRecordCallback as its call-back.
typedef enum SaveRecordStage {
    SAVE_RECORD_BEFORE_LOAD = 0, // the record's bytes are about to be replaced
    SAVE_RECORD_AFTER_LOAD = 1,  // they have just been copied over it
    SAVE_RECORD_LOAD_FAILED = 2, // no usable save data was found
    SAVE_RECORD_BEFORE_SAVE = 3, // the record is about to be written out
    SAVE_RECORD_AFTER_SAVE = 4   // it has been written out
} SaveRecordStage;

// One option: the value as written plus its int, float and true/false
// readings, so a reader can ask for whichever type it wants.
typedef struct OptionEntry {
    /* 0x00 */ int valueType;           // OptionValueType
    /* 0x04 */ int section;             // OptionSection it belongs to
    /* 0x08 */ unsigned char boolValue; // value read as true/false
    /* 0x0C */ int intValue;            // value read as a number
    /* 0x10 */ float floatValue;        // value read as a decimal
    /* 0x14 */ char text[0x10];         // value as written in the file
    /* 0x24 */ char name[0x14];         // key, as written
} OptionEntry;                          // 0x38 bytes

// The block optionsTable points at: a count and then the options themselves.
typedef struct OptionTable {
    /* 0x00 */ int unused_00; // nothing here reads it
    /* 0x04 */ int count;     // options in use
    /* 0x08 */ OptionEntry entries[OPTIONS_MAX_ENTRIES];
} OptionTable;

// What the save/load call-back optionsRecordCallback keeps beside the table:
//   lbl_8042F558 - up to 8 OptionEntry values held back from the save file and
//                  copied back over the table after the card's data is loaded
//   stagedEntryCount - how many of those entries there are (optionsInit zeroes it)
//   reloadCallbackSlots - 8 {name, call-back} slots (registerReloadCallback adds one,
//                  releaseCallbackSlot clears one, shutdownOptionsTable complains about the ones
//                  still set at shutdown); each call-back is run after the
//                  options have been reloaded so its module reads them again

extern void *getResourceData(int, int, int *, int *, int, int);
extern void releaseResource(void *);
extern int optionSectionFromName(char *);
extern char *strchr(const char *, int);
extern char *strcpy(char *, const char *);
extern int sscanf(const char *, const char *, ...);
extern char lbl_8032B868[];
extern int Abend_Log(const char *, ...);
extern int optionStringToInt(const char *);
extern float optionStringToFloat(const char *);
extern int optionStringToBool(const char *);
extern unsigned long strlen(const char *);
extern const char lbl_8032B8F8[];
extern const char lbl_8032BA90[];

extern int optionsTable;
extern int defaultOptionsPath;
extern int readOptionsFile(int, int, int);
extern int optionSectionName(int);
extern int Abend_Panic(const char *, ...);
extern const char sOptionsDefaultCantLoadFmt[];
extern int reloadCallbackSlots[];
extern const char optCallbackNeverRemovedMsg[];
extern int fn_80128668(int);
extern int findOrAddOption(void **, int, int);
extern int setFloatOption(int, int, float);
extern const char strTooManyCallbacks[];
/* Return nonzero once the options table (optionsTable) has been allocated. */ int optionsTableAllocated(void) {
    /* Return nonzero once the options table (optionsTable) has been allocated. */
    int table = optionsTable;
    unsigned int bits = (unsigned int)(-table) | (unsigned int)table;
    return bits >> 31;
}
extern const char sUnknownOptionSectionMsg[];

extern int optionsInited, stagedEntryCount;
extern const char strOptionsFile[], strCantLoad[];
extern void* operatorNew(int, const char*);
extern void optionsRecordCallback(long, long);
extern void identClearedCallback(int, int);
extern void MemcardRegisterChunk(int, int, int, int, void (*)(void));
extern void registerIdentCallback(void (*)(int, int));
extern void *memmove(void *, const void *, unsigned int);
#pragma scheduling invalid_target
/* Allocate the OptionTable, reset its count / staged entries / reload-callback slots, load "default.opt", register the 'OPTs' memcard record and the identity-cleared callback. */ void optionsInit(void) {
    /* Initialize the options table, load default options, and register save/load callbacks. */
    void *table;
    optionsInited = 1;
    table = operatorNew(0x6D68, strOptionsFile);
    optionsTable = (int)table;
    *(int *)((char *)table + 4) = 0;
    stagedEntryCount = 0;
    reloadCallbackSlots[1] = 0;
    reloadCallbackSlots[3] = 0;
    reloadCallbackSlots[5] = 0;
    reloadCallbackSlots[7] = 0;
    reloadCallbackSlots[9] = 0;
    reloadCallbackSlots[11] = 0;
    reloadCallbackSlots[13] = 0;
    reloadCallbackSlots[15] = 0;
    if (readOptionsFile(defaultOptionsPath, 0, 0x12) == 0)
        Abend_Panic(strCantLoad, defaultOptionsPath);
    MemcardRegisterChunk(0x4F505473, 6, optionsTable, 0x6D68, (void (*)(void))optionsRecordCallback);
    registerIdentCallback(identClearedCallback);
}
#pragma scheduling on
/* Load default options for a section, or report failure with the section name. */
/* Re-read the default options file, keeping only `section`, and panic with that section's name when it cannot be loaded. */ void loadDefaultOptionsForSection(int section) {
    if (!readOptionsFile(defaultOptionsPath, 0, section)) {
        const char *fmt = sOptionsDefaultCantLoadFmt;
        int sectionName = optionSectionName(section);
        Abend_Panic(fmt, sectionName);
    }
}

/* Shut down the options table: panic on any of the 8 reload-callback slots that were never removed, then free and clear the options table. */ void shutdownOptionsTable(void) {
    /* Shut down the options table: warn about any of the 8 reload-callback
     * slots in reloadCallbackSlots ({name, callback}) that were never removed
     * ("opt: callback %s (%x) was never removed", optCallbackNeverRemovedMsg), then free and
     * clear the OptionTable at optionsTable. */
    int *slot = &reloadCallbackSlots[0];
    int index;
    for (index = 0; index < 8; index++) {
        if (slot[1] != 0)
            Abend_Panic(optCallbackNeverRemovedMsg, slot[0], slot[1]);
        slot += 2;
    }
    fn_80128668(optionsTable);
    optionsTable = 0;
}

/* Get a float option value by section/key; on miss, write the provided default via setFloatOption. */
void LoadFloatOption(int arg0,int arg1,float *arg2) {
 void *sp8;
 int ok;
 ok=findOrAddOption(&sp8,arg0,arg1);
 if(ok) *arg2=*(float *)((char *)sp8+0x10);
 else setFloatOption(arg0,arg1,*arg2);
}

__declspec(section ".sdata") extern const char sFloatFormat[];
#pragma push
#pragma processor 750
int setFloatOption(int section, int key, float value) {
    /* Set an option's value as a decimal, updating its cached typed fields and its text form. */
    extern int sprintf(char *, const char *, ...);
    OptionEntry *entry;
    OptionEntry *result;
    findOrAddOption((void **)&entry, section, key);
    entry->floatValue = value;
    entry->intValue = (int)value;
    entry->boolValue = 0.0f != value;
    sprintf(entry->text, sFloatFormat, value);
    result = entry;
    result->valueType = OPTIONS_VALUE_FLOAT;
    return (int)result;
}
#pragma pop
extern int setIntOption(int, int, int);
extern int setBoolOption(int, int, unsigned char);
extern const char strRemovingNonExistentCallback[];
extern const char strCallbackMismatch[];
extern int sprintf(char *, const char *, ...);
extern const char sIntFormat[];
extern const char sFloatFormat[];
extern double lbl_805612D8;
extern float lbl_805612D0;
extern double lbl_805612E0;
extern const char sOptionYes[];
extern const char sOptionNo[];
int setIntOption(int, int, int);
int setBoolOption(int, int, unsigned char);
int sprintf(char *, const char *, ...);
#pragma scheduling invalid_target
/* Reads an option (section, key) as an integer: findOrAddOption looks the option up
 * and adds it when it is missing, so an option that is not in the table yet
 * takes the caller's *value as its default (through setIntOption, which also
 * writes its bool/float/text readings) instead of reading back 0. */
void LoadIntOptionValue(int section, int key, int *value) {
    OptionEntry *entry;
    if (findOrAddOption((void **)&entry, section, key) != 0) {
        *value = entry->intValue;
    } else {
        setIntOption(section, key, *value);
    }
}
#pragma scheduling on
__declspec(section ".sdata") extern const char sIntFormat[];
/* Set an option's value as an integer, updating its cached typed fields and text form. */
int setIntOption(int section, int key, int value) {
    OptionEntry *entry;
    OptionEntry *result;
    findOrAddOption((void **)&entry, section, key);
    entry->intValue = value;
    entry->floatValue = (float)value;
    entry->boolValue = value != 0;
    sprintf(entry->text, sIntFormat, value);
    result = entry;
    result->valueType = OPTIONS_VALUE_INT;
    return (int)result;
}

#pragma scheduling invalid_target
/* Reads an option (section, key) as a true/false value: findOrAddOption looks the
 * option up and adds it when it is missing, so an option that is not in the
 * table yet takes the caller's *value as its default (through setBoolOption,
 * which also writes its int/float/text readings) instead of reading back 0. */
void LoadBoolOptionValue(int section, int key, unsigned char *value) {
    OptionEntry *option;
    if (findOrAddOption((void **)&option, section, key) != 0) {
        *value = option->boolValue;
    } else {
        setBoolOption(section, key, *value);
    }
}

__declspec(section ".sdata") extern const char sOptionYes[];
__declspec(section ".sdata") extern const char sOptionNo[];
#pragma scheduling invalid_target
/* Store a boolean setting in its (section,key) record: type 1, numeric/float value and a "yes"/"no" string. */
int setBoolOption(int section, int key, unsigned char value) {
    OptionEntry *entry;
    char *result;
    findOrAddOption((void **)&entry, section, key);
    entry->boolValue = value;
    entry->intValue = value;
    entry->floatValue = (float)value;
    strcpy(entry->text, value ? sOptionYes : sOptionNo);
    result = (char *)entry;
    *(int *)result = 1;
    return (int)result;
}
#pragma scheduling on
/* Copy a value's string (offset 0x14) for (groupId, valueId) into outBuf, or initialize it via setStringOption. */
/* Read an option (section, key) as a string into the caller's buffer; on a miss, seed the option with the buffer's default via setStringOption (same Load*Option pattern as the int/float/bool loaders). */ void LoadStringOption(int section, int key, char *value, int valueSize) {
    void *entry;
    if (findOrAddOption(&entry, section, key) != 0) {
        strncpy(value, (char *)entry + 0x14, valueSize);
        value[valueSize - 1] = 0;
    } else {
        setStringOption(section, key, value);
    }
}

#pragma push
#pragma peephole on
/* Set an options entry (section, key) to a string value: copy up to 0x10 bytes
 * into the entry's text buffer (+0x14, null-terminated at +0x23), refresh its
 * int/float/bool readings, mark its type as OPTIONS_VALUE_STRING (3), and warn
 * via lbl_8032B8F8 if the input was truncated (longer than 15 chars). */
int setStringOption(int section, int key, char *valueStr) {
    /* Set an options entry (section, key) to a string value: copy up to 0x10 bytes
     * into the entry's text buffer (null-terminated), refresh its int/float/bool
     * readings, mark its type as OPTIONS_VALUE_STRING, and warn if the input was
     * truncated (longer than 15 chars). */
    OptionEntry *entry;
    int savedSection = section;
    int savedKey = key;
    findOrAddOption((void **)&entry, savedSection, savedKey);
    strncpy(entry->text, valueStr, 0x10);
    entry->text[0xF] = 0;
    entry->intValue = optionStringToInt(entry->text);
    entry->floatValue = optionStringToFloat(entry->text);
    entry->boolValue = optionStringToBool(entry->text);
    entry->valueType = OPTIONS_VALUE_STRING;
    if (strlen(valueStr) > 15) {
        Abend_Log(lbl_8032B8F8, valueStr, entry->text);
    }
}

#pragma scheduling invalid_target
/* Claim the first free entry of the 8-slot reloadCallbackSlots table, storing
   {name, callback} there and returning its index; panics with strTooManyCallbacks
   when the table is full (return -1 unreachable). */ int registerReloadCallback(int nameString, int callbackFn) {
    typedef struct { int a; int b; } Pair;
    int *slotCursor = reloadCallbackSlots;
    int slotIndex = 0;
    int slotsLeft;
    for (slotsLeft = 8; slotsLeft != 0; slotsLeft--) {
        if (slotCursor[1] == 0) {
            ((Pair *)reloadCallbackSlots)[slotIndex].b = callbackFn;
            ((Pair *)reloadCallbackSlots)[slotIndex].a = nameString;
            return slotIndex;
        }
        slotCursor += 2;
        slotIndex++;
    }
    Abend_Panic(strTooManyCallbacks, nameString);
    return -1;
}

#pragma scheduling invalid_target
/* Release callback-table slot slotIndex: panic if the slot is empty or its callback differs from the given one, then clear it. */ void releaseCallbackSlot(int slotIndex, int callback)
{
  int offset = slotIndex * 8;
  int *entry = (0, &reloadCallbackSlots[slotIndex * 2]);
  if (entry[1] == 0)
  {
    Abend_Panic(strRemovingNonExistentCallback, slotIndex);
  }
  if (((unsigned) entry[1]) != ((unsigned) callback))
  {
    Abend_Panic(strCallbackMismatch, *((int *) (((char *) reloadCallbackSlots) + offset)), entry[1], callback);
  }
  entry[1] = 0;
}
#pragma push
#pragma scheduling 603
/* qsort comparator for the options table: order entries by section number, and entries of the same section by their key name (locale collation), so the saved file lists one section at a time. */ int compareOptionEntries(const void *leftPtr, const void *rightPtr) {
    const OptionEntry *a = (const OptionEntry *)leftPtr;
    const OptionEntry *b = (const OptionEntry *)rightPtr;
    int result = a->section - b->section;
    switch (result) {
        case 0:
            result = strcollThunk((char *)a->name, (char *)b->name, 0x13);
            break;
        default:
            break;
    }
    return result;
}
#pragma pop
extern void qsort(void *, int, int, int (*)(const void *, const void *));
int compareOptionEntries(const void *, const void *);
#pragma scheduling invalid_target
/* Sort the options table's entries in place by section, then by key. */ void sortOptionTable(void) {
    /* Sort the options table's entries in place by section, then by key. */
    OptionTable *table = (OptionTable *)optionsTable;
    qsort(table->entries, table->count, sizeof(OptionEntry), compareOptionEntries);
}
#pragma scheduling on
__declspec(section ".data") extern int __current_locale;
static inline int is_line_space(int c) {
    int table = *(int *)((char *)&__current_locale + 0x38);
    return (c < 0 || c >= 256) ? 0 :
        (*(unsigned short *)(*(int *)(table + 8) + c * 2) & 0x100);
}
typedef struct OptionCtypeCmpt {
    char CmptName[8];
    const unsigned short *ctype_map_ptr;
} OptionCtypeCmpt;
static inline int opt_isdigit(int c) {
    return (c < 0 || c >= 256)
        ? 0
        : ((OptionCtypeCmpt *)(*(int *)((char *)&__current_locale + 0x38)))->ctype_map_ptr[c] & 8;
}
extern int sOptionSectionNames[];
extern int Abend_Log(const char *, ...);
extern double atof(const char *);
extern int strcollThunk(void *, void *, int);
extern int atoi(const char *);
extern int stricmp(const char *, const char *);
#pragma peephole on
#pragma push
#pragma dont_inline on
char *skipLeadingWhitespace(char *str) {
    /* Skip leading whitespace: advance past each character that the active
     * locale's ctype map flags as space (mask 0x100), stopping at NUL or the
     * first non-space character, and return that position. */
    char *p = str;
    unsigned char byte;
    int c;
    int ctypeMap = *(int *)((char *)&__current_locale + 0x38);
    while ((byte = *p, c = (signed char)byte) && ((c < 0 || c >= 0x100) ? 0 : (*(unsigned short *)(*(int *)(ctypeMap + 8) + c * 2) & 0x100)))
        p++;
    return p;
}
#pragma pop
#pragma dont_inline on
int optionStringToBool(const char *str) {
    /* Return nonzero if the whitespace-trimmed string is a nonzero integer or "yes". */
    char *trimmed = skipLeadingWhitespace((char *)str);
    int badChar = 0;
    int ch = (signed char)*trimmed;
    int ctypeRow;
    int digitFlag;

    if (ch < 0)
        goto set_invalid;
    if (ch < 0x100)
        goto check_invalid;
set_invalid:
    badChar = 1;
check_invalid:
    if (badChar != 0)
        digitFlag = 0;
    else {
        ctypeRow = *(int *)((char *)&__current_locale + 0x38);
        digitFlag = (*(unsigned short *)(*(int *)(ctypeRow + 8) + (ch * 2)) & 8);
    }
    if (digitFlag != 0)
        return atoi(trimmed) != 0;
    return stricmp(trimmed, sOptionYes) == 0;
}
#pragma dont_inline reset

#pragma dont_inline on
int optionStringToInt(const char *arg0) {
    char *p = skipLeadingWhitespace((char *)arg0);
    int isnum = 0;
    int isDigit;
    int c = (signed char)*p;
    int ctypeTable;

    if (c < 0) goto set_invalid;
    if (c < 0x100) goto check_invalid;
set_invalid:
    isnum = 1;
check_invalid:
    if (isnum != 0)
        isDigit = 0;
    else {
        isDigit = *(unsigned short *)(*(int *)((ctypeTable = *(int *)((char *)&__current_locale + 0x38)) + 8) + (c << 1)) & 8;
    }
    if (isDigit != 0 || *p == '-')
        return atoi(p);
    return optionStringToBool(p);
}

extern int Abend_Log(const char *, ...);
extern double atof(const char *);
#pragma push
#pragma opt_lifetimes off
float optionStringToFloat(const char *arg0) {
    char *p = skipLeadingWhitespace((char *)arg0);
    int badChar = 0;
    int ch = (signed char)*p;
    unsigned int digitFlag;
    int ctypeRow;

    if (ch < 0)
        goto set_invalid;
    if (ch < 0x100)
        goto check_invalid;
set_invalid:
    badChar = 1;
check_invalid:
    if (badChar != 0)
        digitFlag = 0;
    else {
        digitFlag = *(unsigned short *)(*(int *)((ctypeRow = *(int *)((char *)&__current_locale + 0x38)) + 8) + (ch << 1)) & 8;
    }
    if (digitFlag != 0 || *p == '-' || *p == '.')
        return (float)atof(p);
    return (float)((unsigned int)optionStringToBool(p));
}
#pragma pop
/* Read one line from the text at *srcPtr into dst for readOptionsFile's BOPT parser: skip leading whitespace (ctype table bit 0x100), copy up to dstCapacity-1 bytes until CR/LF, NUL-terminate, advance the source cursor, and return whether any bytes were copied. */
/* Skip leading whitespace in the text at *srcPtr, copy up to dstCapacity-1 bytes until CR/LF into dst (NUL-terminated), advance the source cursor, and return whether any bytes were copied. */ int readOptionLine(char **srcPtr, int srcRemaining, char *dst, int dstCapacity) {
    char *src;
    int ch, outOfRange, isSpace;
    int ctypeTable;
    char *dstStart;
    char *srcEnd;
    char *dstLimit;
    src = *srcPtr;
    dstLimit = dst + dstCapacity - 1;
    ctypeTable = *(int *)((char *)&__current_locale + 0x38);
    dstStart = dst;
    srcEnd = src + srcRemaining;
    while (src < srcEnd && ((ch = (signed char)*src, outOfRange = (ch < 0 || ch >= 256), isSpace = outOfRange ? 0 : (*(unsigned short *)(*(int *)(ctypeTable + 8) + ch * 2) & 0x100), isSpace)))
        src++;
    while (src < srcEnd && dst < dstLimit && (signed char)*src != 13 && (signed char)*src != 10)
        *dst++ = *src++;
    *dst = 0;
    *srcPtr = src;
    return dst != dstStart;
}
#pragma opt_propagation reset
extern void *memcpy(void *, const void *, unsigned long);
#pragma push
#pragma optimize_for_size on
/* Copy the 17-entry sOptionSectionNames table to a local buffer and return the section-name string (address) at sectionIndex. */ int optionSectionName(int sectionIndex) {
    /* Returns the section name string at sectionIndex from the 17-entry options
       name table sOptionSectionNames, copied to a local buffer before indexing. */
    int sectionNames[17];
    int *src;
    int *dst;
    int i;

    dst = sectionNames - 1;
    src = sOptionSectionNames - 1;
    for (i = 8; i > 0; --i) {
        dst[1] = src[1];
        dst[2] = src[2];
        src += 2;
        dst += 2;
    }
    dst[1] = src[1];
    return sectionNames[sectionIndex];
}

#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma dont_inline on
/* Looks up an options section name (case-insensitively) among the 17 known section names (0..16),
 * or logs "Can't get section for %s" (sUnknownOptionSectionMsg) and returns 0x12 if not found. */
/* Case-insensitive lookup of an options-file section name; returns 0..16, or 0x12 after logging "Can't get section for %s" when the name is unknown. */ int optionSectionFromName(char *sectionName) {
    int sectionIndex = 0;

    do {
        if (stricmp(sectionName, (char *)optionSectionName(sectionIndex)) == 0) {
            return sectionIndex;
        }
        sectionIndex++;
    } while (sectionIndex < 0x11);
    Abend_Log(sUnknownOptionSectionMsg, sectionName);
    return 0x12;
}
#pragma dont_inline reset
#pragma scheduling on
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw off
/*
 * readOptionsFile - read a BOPT options file into the option table.
 *
 * Asks the resource manager for the "BOPT" file called `path` and reads it
 * line by line.  "[SECTION]" lines pick the section (optionSectionFromName
 * knows the 17 names), ';' '#' and empty lines are skipped, and any other
 * line inside the file is "key value": the text after the first space is
 * stored under that section and key, together with its int, float and
 * true/false readings (findOrAddOption finds the option and adds it when it
 * isn't there yet).  The file has to start with "version 2" unless
 * ignoreVersion is set, and only options of wantSection are stored -
 * OPTIONS_SECTION_NONE takes them all.  Returns 0 when the file can't be
 * read or has the wrong version.
 */
int readOptionsFile(int path, int ignoreVersion, int wantSection) {
    int size;
    int loadStatus;
    int fileVersion;
    char *pos;
    void *entry;
    union { char c[OPTIONS_LINE_SIZE]; double align; } bufu;
    char *strings = lbl_8032B868;
    void *data;
    int ok;
    int section;
    int inSection;
    char *sep;
    int newSection;
    int c;
#define buf bufu.c

    size = 0;
    data = getResourceData(path, OPTIONS_TAG, &loadStatus, &size, 0, 0);
    ok = 0;
    if (data != 0) {
        pos = (char *)data;
        inSection = 0;
        ok = 1;
        section = 0;
        while (ok != 0 &&
               readOptionLine(&pos, size - (pos - (char *)data), buf,
                           OPTIONS_LINE_SIZE) != 0) {
            c = (signed char)buf[0];
            if (c == '[') {  // "[SECTION]" header
                sep = strchr(buf, ']');
                newSection = OPTIONS_SECTION_NONE;
                if (sep != 0) {
                    *sep = 0;
                    newSection = optionSectionFromName(buf + 1);
                }
                if (newSection != OPTIONS_SECTION_NONE) {
                    section = newSection;
                } else {
                    // "opt: bad section on line %d"
                    Abend_Log(strings + 0x1B0, pos);
                }
            } else if (c == ';' || c == 0 || c == '#') {  // comment or blank
            } else {
                if (inSection != 0) {
                    if (((OptionTable *)optionsTable)->count <
                        OPTIONS_MAX_ENTRIES) {
                        sep = strchr(buf, ' ');
                        if (sep != 0 && (signed char)*sep != 0) {
                            *sep = 0;  // "key value": cut the key off
                            if (wantSection == OPTIONS_SECTION_NONE ||
                                wantSection == section) {
                                findOrAddOption(&entry, section, (int)buf);
                                strcpy(((OptionEntry *)entry)->text, sep + 1);
                                ((OptionEntry *)entry)->intValue =
                                    optionStringToInt(((OptionEntry *)entry)->text);
                                ((OptionEntry *)entry)->floatValue =
                                    optionStringToFloat(((OptionEntry *)entry)->text);
                                ((OptionEntry *)entry)->boolValue =
                                    optionStringToBool(((OptionEntry *)entry)->text);
                                ((OptionEntry *)entry)->valueType =
                                    OPTIONS_VALUE_FILE;
                            }
                        } else {
                            // "Item %s:%s has no value"
                            Abend_Log(strings + 0x1D0,
                                        optionSectionName(section), buf);
                        }
                    }
                } else if ((sscanf(buf, strings + 0x1E8, &fileVersion) == 1 &&
                            fileVersion == OPTIONS_FILE_VERSION) ||
                           ignoreVersion != 0) {
                    inSection = 1;  // "version 2" (or told not to care)
                } else {
                    Abend_Log(strings + 0x1F4, path);  // "Wrong version"
                    ok = 0;
                }
            }
        }
        releaseResource(data);
    } else {
        // "Couldn't open options file: %s"
        Abend_Log(strings + 0x208, path);
    }
    return ok;
}
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
int findOrAddOption(void **outEntry, int section, int key) {
    /* Options_FindOrAdd: find the option with this section and key in the options
     * table. Returns 1 with its OptionEntry in *outEntry, or appends a new
     * zero-initialized entry and returns 0 when it is missing. */
    register int entryOffset;
    register int entryIndex;
    register OptionTable *options;
    register char *candidate;
    register char *newEntry;
    register int usedCount;

    entryIndex = 0;
    entryOffset = 0;
    goto check;

loop:
    candidate = (char *)options + entryOffset;
    if (section == *(int *)(candidate + 0xC) &&
        strcollThunk((void *)key, candidate + 0x2C, 0x13) == 0) {
        *outEntry = (void *)((char *)optionsTable + entryIndex * 0x38 + 8);
        return 1;
    }
    entryOffset += 0x38;
    entryIndex++;

check:
    options = (OptionTable *)optionsTable;
    if (entryIndex < options->count)
        goto loop;

    usedCount = options->count;
    if (usedCount < OPTIONS_MAX_ENTRIES) {
        candidate = (char *)options + usedCount * 0x38;
        options->count = usedCount + 1;
        newEntry = candidate + 8;
        *(int *)(candidate + 0xC) = section;
        strncpy(newEntry + 0x24, (char *)key, 0x14);
        newEntry[0x37] = 0;
        if (strlen((char *)key) >= 0x14)
            Abend_Log(lbl_8032BA90, (char *)key, newEntry + 0x24);
        {
            register int zero = 0;
            register float initial = 0.0f;
            newEntry[0x14] = zero;
            newEntry[8] = zero;
            *(int *)(newEntry + 0xC) = zero;
            *(float *)(newEntry + 0x10) = initial;
        }
        *outEntry = newEntry;
    } else {
        *outEntry = (char *)options + 8;
    }
    return 0;
}
#pragma push
#pragma opt_lifetimes on
#pragma opt_propagation on
#pragma scheduling on
#pragma use_lmw_stmw off
int removeOptionEntry(int value) {
    int i = 0;
    while (i < ((OptionTable *)optionsTable)->count) {
        int offset = i * sizeof(OptionEntry);
        if (value == ((OptionTable *)optionsTable)->entries[i].section) {
            ((OptionTable *)optionsTable)->count--;
            memmove((char *)optionsTable + offset + 8,
                    (char *)optionsTable + offset + 8 + sizeof(OptionEntry),
                    (((OptionTable *)optionsTable)->count - i) * sizeof(OptionEntry));
            i--;
        }
        i++;
    }
}
#pragma pop
extern char lbl_8042F558[], lbl_8032BAC8[];
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
#pragma dont_inline on
void optionsRecordCallback(long stage, long unused) {
    /* Memory-card call-back for the options record ('OPTS' = 0x4F505473), which
     * optionsInit registers with the save system.  src/game/memcard.c calls it
     * with a SaveRecordStage around the memcpy of the record's bytes: after a
     * load the card's block has just replaced the whole option table, so the
     * entries held back in lbl_8042F558 are copied over the table entries of the
     * same section and key and every module that registered a call-back in
     * reloadCallbackSlots is told to read its options again; a load that failed only
     * gets a message; before a save the table is sorted so the record is written
     * out in a fixed order. */
    typedef struct { long a, b; } Pair;
    char *slot;    /* a table slot; the OptionEntry it holds starts 8 later */
    char *staged;  /* an entry of lbl_8042F558, then a slot of reloadCallbackSlots */
    long slotOffset;
    long i, j;
    unsigned char key0, key1, key2, key3, key4, key5, key6, key7;
    unsigned char key8, key9, key10, key11, key12, key13, key14, key15;
    void (*callback)(void);
    if (stage == SAVE_RECORD_AFTER_LOAD) {
        staged = lbl_8042F558;
        for (i = 0; i < stagedEntryCount; staged += sizeof(OptionEntry), i++) {
            for (j = 0, slotOffset = 0; j < *(long *)((char *)optionsTable + 4); /* the table's entry count */
                 slotOffset += sizeof(OptionEntry), j++) {
                slot = (char *)optionsTable + slotOffset;
                if (*(long *)(staged + 4) == *(long *)(slot + 0xC) && /* section */
                    stricmp(staged + 0x24, slot + 0x2C) == 0) {       /* key */
                    /* the staged entry over the slot's whole entry: its value
                     * words first, then its key one byte at a time. */
                    *(long *)(slot + 0x08) = *(long *)(staged + 0x00);  // valueType
                    *(long *)(slot + 0x0C) = *(long *)(staged + 0x04);  // section
                    *(Pair *)(slot + 0x10) = *(Pair *)(staged + 0x08);  // boolValue, intValue
                    *(Pair *)(slot + 0x18) = *(Pair *)(staged + 0x10);  // floatValue, text[0..3]
                    *(Pair *)(slot + 0x20) = *(Pair *)(staged + 0x18);  // text[4..11]
                    *(long *)(slot + 0x28) = *(long *)(staged + 0x20);  // text[12..15]
                    key0 = *(volatile unsigned char *)(staged + 0x24); key1 = *(volatile unsigned char *)(staged + 0x25);
                    *(volatile unsigned char *)(slot + 0x2C) = key0; *(volatile unsigned char *)(slot + 0x2D) = key1;
                    key2 = *(volatile unsigned char *)(staged + 0x26); key3 = *(volatile unsigned char *)(staged + 0x27);
                    *(volatile unsigned char *)(slot + 0x2E) = key2; *(volatile unsigned char *)(slot + 0x2F) = key3;
                    key4 = *(volatile unsigned char *)(staged + 0x28); key5 = *(volatile unsigned char *)(staged + 0x29);
                    *(volatile unsigned char *)(slot + 0x30) = key4; *(volatile unsigned char *)(slot + 0x31) = key5;
                    key6 = *(volatile unsigned char *)(staged + 0x2A); key7 = *(volatile unsigned char *)(staged + 0x2B);
                    *(volatile unsigned char *)(slot + 0x32) = key6; *(volatile unsigned char *)(slot + 0x33) = key7;
                    key8 = *(volatile unsigned char *)(staged + 0x2C); key9 = *(volatile unsigned char *)(staged + 0x2D);
                    *(volatile unsigned char *)(slot + 0x34) = key8; *(volatile unsigned char *)(slot + 0x35) = key9;
                    key10 = *(volatile unsigned char *)(staged + 0x2E); key11 = *(volatile unsigned char *)(staged + 0x2F);
                    *(volatile unsigned char *)(slot + 0x36) = key10; *(volatile unsigned char *)(slot + 0x37) = key11;
                    key12 = *(volatile unsigned char *)(staged + 0x30); key13 = *(volatile unsigned char *)(staged + 0x31);
                    *(volatile unsigned char *)(slot + 0x38) = key12; *(volatile unsigned char *)(slot + 0x39) = key13;
                    key14 = *(volatile unsigned char *)(staged + 0x32); key15 = *(volatile unsigned char *)(staged + 0x33);
                    *(volatile unsigned char *)(slot + 0x3A) = key14; *(volatile unsigned char *)(slot + 0x3B) = key15;
                    slot[0x3C] = staged[0x34]; slot[0x3D] = staged[0x35];  // the key's
                    slot[0x3E] = staged[0x36]; slot[0x3F] = staged[0x37];  // last 4 bytes
                }
            }
        }
        staged = (char *)reloadCallbackSlots;  // the {name, call-back} slots
        for (i = 0; i < 8; i++, staged += 8) {
            callback = *(void (**)(void))(staged + 4);
            if (callback) callback();
        }
    } else if (stage == SAVE_RECORD_LOAD_FAILED) {
        Abend_Log(lbl_8032BAC8);  // "opt: loading error not handled!"
    }
    if (stage == SAVE_RECORD_BEFORE_SAVE) sortOptionTable();  // sort the table
}
#pragma dont_inline reset
#pragma use_lmw_stmw reset
#pragma scheduling on
extern const char sOptIdentClearedMsg[];
extern const char strRemovingNonExistentCallback[];
extern const char strCallbackMismatch[];
extern const char strTooManyCallbacks[];
extern int removeOptionEntry(int);
extern void *memmove(void *, const void *, unsigned int);
/* Callback invoked when an option identity is cleared; logs the cleared value and
 * removes the matching entry from the options table. */
void identClearedCallback(int value, int eventType) {
    switch (eventType) {
    case 0:
        Abend_Log(sOptIdentClearedMsg, value);
        removeOptionEntry(value + 0xC);
        break;
    default:
        break;
    }
}

extern int optionsTable;
extern int defaultOptionsPath;
extern int readOptionsFile(int, int, int);
extern int optionSectionName(int);
extern int Abend_Panic(const char *, ...);
extern const char sOptionsDefaultCantLoadFmt[];
extern int reloadCallbackSlots[];
extern const char optCallbackNeverRemovedMsg[];
extern int fn_80128668(int);
extern int findOrAddOption(void **, int, int);
extern int setFloatOption(int, int, float);
