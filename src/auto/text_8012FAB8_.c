// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

/* One entry of the Locale module's language table (localeLanguages), one per
 * supported language: "usenglish.res"/"English (US)"/"flag_usa.art" and
 * "japanese.res"/"Japanese"/"flag_jp.art". */
typedef struct {
    /* 0x00 */ char *resName;     /* archive holding the messages */
    /* 0x04 */ char *displayName; /* name shown in the language menu */
    /* 0x08 */ char *flagArt;     /* flag icon art */
} LocaleLanguage;

/* The Locale module's data block (sLocaleDataBlock): which language's resource is
 * loaded and the message table copied out of it. */
typedef struct {
    /* 0x00 */ s32 language;     /* loaded language index, -1 = none loaded */
    /* 0x04 */ char *msgTable;   /* message table, 0 until one is loaded */
    /* 0x08 */ u8 table[0xC350]; /* the table, copied in from the resource */
} LocaleData;

extern char lbl_80423040[];
extern char messageStrings[];
__declspec(section ".sdata") extern char lbl_80559A5C[];
__declspec(section ".sdata") extern char lbl_80559A64[];
__declspec(section ".sdata") extern char lbl_80559A6C[];
__declspec(section ".sdata") extern char lbl_80559A74[];
__declspec(section ".sdata") extern char lbl_80559A7C[];
__declspec(section ".sdata") extern char lbl_80559A84[];
__declspec(section ".sdata") extern char lbl_80559A8C[];
__declspec(section ".sdata") extern char lbl_80559A94[];
extern int cacheGeneration;
typedef struct {
    char *key;
    char *value;
    int tick;
} CacheEntry;
typedef struct {
    char *f0;
    char *f1;
    float f2;
    int f3;
} Rec10;
typedef struct {
    char pad[0xC3E8];
    CacheEntry entries[12];
    Rec10 records[7];
} LargeStruct;
typedef struct ObjVTable ObjVTable;
struct ObjVTable {
    void *slot0;
    void *slot1;
    char *(*getName)(void *self);
    void *(*getChild)(void *self, int index);
    void *slot4;
    void *slot5;
    char *(*getString)(void *self, const char *key, char *def);
    void *slot7;
    int (*getInt)(void *self, const char *key, int def);
    void *slot9;
    float (*getFloat)(void *self, const char *key, float def);
};
typedef struct {
    ObjVTable *vt;
} Obj;
extern Obj *getValueFile(void *arg);
extern void releaseValueFile(Obj *arg);
extern void resolveLocalizedMessage(int *arg);
extern void *getLocalizedText();
extern void formatIntWithCommas(char *, int, int);
#pragma inline off(findLocaleMessageText)
#pragma inline off(fn_801305C4)
extern int findLocaleMessageText(void *);

__declspec(section ".sdata") extern char ordinalFormatString;
extern char localeKeyOutOfBoundsScore[];
__declspec(section ".sdata") extern char lbl_80559B00[];

extern int sLocaleDataBlock;
extern char lbl_80423054[];
extern char lbl_8042F4B8[];
extern char sLocaleInitialized;
extern void loadLanguageResource();

typedef struct {
    int f[26];
    char pad[12];
    char f2;
} MsgCopy;

extern int localeLanguages[];
extern int currentLanguageIndex;
extern char *gLocaleInfo;
extern int releaseResourceSetStub(void *);
extern int stricmp(const char *, const char *);
#pragma push
#pragma cplusplus on
#pragma pool_data on
struct CacheEntryCpp {
    char *key;
    char *value;
    unsigned int tick;
    inline char *get() {
        if (tick != (unsigned int)cacheGeneration) {
            resolveLocalizedMessage((int *)this);
        }
        return value;
    }
};
struct DestEntry {
    char *text;
    int pad[3];
};
struct DestGroup {
    DestEntry e[6];
};
struct Str10 { char s[0x10]; };
struct Str0C { char s[0x0C]; };
static char sMsgBssPad[0xC3E8] = {0};
static CacheEntryCpp sMsgEntry0 = {0};
static CacheEntryCpp sMsgEntry1 = {0};
static CacheEntryCpp sMsgEntry2 = {0};
static CacheEntryCpp sMsgEntry3 = {0};
static CacheEntryCpp sMsgEntry4 = {0};
static CacheEntryCpp sMsgEntry5 = {0};
static CacheEntryCpp sMsgEntry6 = {0};
static CacheEntryCpp sMsgEntry7 = {0};
static CacheEntryCpp sMsgEntry8 = {0};
static CacheEntryCpp sMsgEntry9 = {0};
static CacheEntryCpp sMsgEntry10 = {0};
static CacheEntryCpp sMsgEntry11 = {0};
static Rec10 sMsgRecords[7] = {0};
static int sMsgDataPad0[0x28] = {1};
static DestGroup sMsgGroupA = {{{(char *)1, {0, 0, 0}}}};
static int sMsgDataPad1[9] = {1};
static DestGroup sMsgGroupB = {{{(char *)1, {0, 0, 0}}}};
static int sMsgDataPad2[5] = {1};
static Str10 sMsgName3 = {"a"};
static Str0C sMsgName4 = {"b"};
static Str10 sMsgName6 = {"c"};
#pragma cplusplus reset
#pragma pop
void refreshMessageCache(void *arg0)
{
  char *srcBase;
  char *dstBase;
  srcBase = lbl_80423040 + 0x10000;
  dstBase = messageStrings;
  {
    int *e = (int *) ((lbl_80423040 + 0x10000) - 0x3C18);
    if (((unsigned int) e[2]) != ((unsigned int) cacheGeneration))
    {
      resolveLocalizedMessage(e);
    }
    *((char **) (dstBase + 0xA0)) = (char *) e[1];
  }
  {
    int *e = (int *) (srcBase - 0x3C0C);
    if (((unsigned int) cacheGeneration) != ((unsigned int) e[2]))
    {
      resolveLocalizedMessage(e);
    }
    *((char **) (dstBase + 0xB0)) = (char *) ((int *) (srcBase - 0x3C0C))[1];
  }
  {
    int *e = (int *) (srcBase - 0x3C00);
    if (((unsigned int) cacheGeneration) != ((unsigned int) e[2]))
    {
      resolveLocalizedMessage(e);
    }
    *((char **) (dstBase + 0xC0)) = (char *) e[1];
  }
  {
    int *e = (int *) (srcBase - 0x3BF4);
    if (((unsigned int) cacheGeneration) != ((unsigned int) e[2]))
    {
      resolveLocalizedMessage(e);
    }
    *((char **) (dstBase + 0xD0)) = (char *) e[1];
  }
  {
    int *e = (int *) (srcBase - 0x3BE8);
    if (((unsigned int) cacheGeneration) != ((unsigned int) e[2]))
    {
      resolveLocalizedMessage(e);
    }
    *((char **) (dstBase + 0xE0)) = (char *) e[1];
  }
  {
    int *e = (int *) (srcBase - 0x3BDC);
    if (((unsigned int) e[2]) != ((unsigned int) cacheGeneration))
    {
      resolveLocalizedMessage(e);
    }
    *((char **) (dstBase + 0xF0)) = (char *) e[1];
  }
  {
    int *e = (int *) (srcBase - 0x3BD0);
    if (((unsigned int) cacheGeneration) != ((unsigned int) e[2]))
    {
      resolveLocalizedMessage(e);
    }
    *((char **) (dstBase + 0x124)) = (char *) e[1];
  }
  {
    int *e = (int *) (srcBase - 0x3BC4);
    if (((unsigned int) cacheGeneration) != ((unsigned int) e[2]))
    {
      resolveLocalizedMessage(e);
    }
    *((char **) (dstBase + 0x134)) = (char *) e[1];
  }
  {
    int *e = (int *) (srcBase - 0x3BB8);
    if (((unsigned int) cacheGeneration) != ((unsigned int) e[2]))
    {
      resolveLocalizedMessage(e);
    }
    *((char **) (dstBase + 0x144)) = (char *) e[1];
  }
  {
    int *e = (int *) (srcBase - 0x3BAC);
    if (((unsigned int) cacheGeneration) != ((unsigned int) e[2]))
    {
      resolveLocalizedMessage(e);
    }
    *((char **) (dstBase + 0x154)) = (char *) e[1];
  }
  {
    int *e = (int *) (srcBase - 0x3BA0);
    if (((unsigned int) e[2]) != ((unsigned int) cacheGeneration))
    {
      resolveLocalizedMessage(e);
    }
    *((char **) (dstBase + 0x164)) = (char *) e[1];
  }
  {
    int *e = (int *) (srcBase - 0x3B94);
    if (((unsigned int) cacheGeneration) != ((unsigned int) e[2]))
    {
      resolveLocalizedMessage(e);
    }
    *((char **) (dstBase + 0x174)) = (char *) e[1];
  }
  if (arg0 != 0)
  {
    Obj *child;
    Obj *parent;
    Rec10 *records;
    records = (Rec10 *) (srcBase - 0x3B88);
    parent = getValueFile(arg0);
    if (parent != 0)
    {
      long index;
      index = 1;
      child = (Obj *) parent->vt->getChild(parent, 0);
      while (child != 0)
      {
        if (stricmp(lbl_80559A5C, child->vt->getName(child)) == 0)
        {
          records[0].f0 = child->vt->getString(child, lbl_80559A64, records[0].f0);
          records[0].f1 = child->vt->getString(child, lbl_80559A6C, records[0].f0);
          records[0].f2 = child->vt->getFloat(child, lbl_80559A74, records[0].f2);
          records[0].f3 = child->vt->getInt(child, lbl_80559A7C, records[0].f3);
        }
        if (stricmp(lbl_80559A84, child->vt->getName(child)) == 0)
        {
          records[1].f0 = child->vt->getString(child, lbl_80559A64, records[1].f0);
          records[1].f1 = child->vt->getString(child, lbl_80559A6C, records[1].f0);
          records[1].f2 = child->vt->getFloat(child, lbl_80559A74, records[1].f2);
          records[1].f3 = child->vt->getInt(child, lbl_80559A7C, records[1].f3);
        }
        if (stricmp(lbl_80559A8C, child->vt->getName(child)) == 0)
        {
          records[2].f0 = child->vt->getString(child, lbl_80559A64, records[2].f0);
          records[2].f1 = child->vt->getString(child, lbl_80559A6C, records[2].f0);
          records[2].f2 = child->vt->getFloat(child, lbl_80559A74, records[2].f2);
          records[2].f3 = child->vt->getInt(child, lbl_80559A7C, records[2].f3);
        }
        if (stricmp(dstBase + 0x198, child->vt->getName(child)) == 0)
        {
          records[3].f0 = child->vt->getString(child, lbl_80559A64, records[3].f0);
          records[3].f1 = child->vt->getString(child, lbl_80559A6C, records[3].f0);
          records[3].f2 = child->vt->getFloat(child, lbl_80559A74, records[3].f2);
          records[3].f3 = child->vt->getInt(child, lbl_80559A7C, records[3].f3);
        }
        if (stricmp(dstBase + 0x1A8, child->vt->getName(child)) == 0)
        {
          records[4].f0 = child->vt->getString(child, lbl_80559A64, records[4].f0);
          records[4].f1 = child->vt->getString(child, lbl_80559A6C, records[4].f0);
          records[4].f2 = child->vt->getFloat(child, lbl_80559A74, records[4].f2);
          records[4].f3 = child->vt->getInt(child, lbl_80559A7C, records[4].f3);
        }
        if (stricmp(lbl_80559A94, child->vt->getName(child)) == 0)
        {
          records[5].f0 = child->vt->getString(child, lbl_80559A64, records[5].f0);
          records[5].f1 = child->vt->getString(child, lbl_80559A6C, records[5].f0);
          records[5].f2 = child->vt->getFloat(child, lbl_80559A74, records[5].f2);
          records[5].f3 = child->vt->getInt(child, lbl_80559A7C, records[5].f3);
        }
        if (stricmp(dstBase - (-0x1B4), child->vt->getName(child)) == 0)
        {
          records[6].f0 = child->vt->getString(child, lbl_80559A64, records[6].f0);
          records[6].f1 = child->vt->getString(child, lbl_80559A6C, records[6].f0);
          records[6].f2 = child->vt->getFloat(child, lbl_80559A74, records[6].f2);
          records[6].f3 = child->vt->getInt(child, lbl_80559A7C, records[6].f3);
        }
        child = (Obj *) parent->vt->getChild(parent, (0, index++));
      }

      releaseValueFile(parent);
    }
  }
}

/* Byte-swap a loaded big-endian LANG table in place: the 32-bit entry count at
   +0x40 is swapped first, then every 8-byte entry from +0x44 on has its two
   32-bit offsets byte-reversed and turned into absolute pointers by adding
   the table base address. */
void byteSwapMessageTable(unsigned char *table) {
    #pragma scheduling invalid_target
    unsigned char b3, b1, b0;
    unsigned char *offsetA;
    unsigned char *offsetB;
    unsigned char *entry;
    unsigned char b2;
    int n;

    b0 = table[0x40];
    entry = table;
    b1 = table[0x42];
    offsetA = table + 0x44;
    b2 = table[0x41];
    b3 = table[0x43];
    offsetB = table + 0x48;
    table[0x40] = table[0x43];
    n = 0;
    table[0x43] = b0;
    table[0x41] = table[0x42];
    table[0x42] = b2;
    for (; n < *(int *)(table + 0x40); n++) {
        b1 = offsetA[0]; b3 = offsetA[3]; offsetA[0] = b3; offsetA[3] = b1;
        b3 = offsetA[1]; b1 = offsetA[2]; offsetA[1] = b1; offsetA[2] = b3;
        offsetA += 8;
        b3 = offsetB[0]; b1 = offsetB[3]; offsetB[0] = b1; offsetB[3] = b3;
        b3 = offsetB[1]; b1 = offsetB[2]; offsetB[1] = b1; offsetB[2] = b3;
        offsetB += 8;
        *(unsigned int *)(entry + 0x44) += (unsigned int)table;
        *(unsigned int *)(entry + 0x48) += (unsigned int)table;
        entry += 8;
    }
}

__declspec(section ".data") extern int sLocaleDataBlock;
#pragma dont_inline on
/* Release the language resource archive the Locale module has loaded, if any,
 * and mark that no language is loaded any more.  releaseResourceSetStub releases a
 * resource by name; the archive of language n is named by entry n of the
 * Locale language table (localeLanguages). */
void releaseCurrentLocale(void) {
#define sLocaleData (*(LocaleData *)&sLocaleDataBlock)
#define sLocaleLanguages ((LocaleLanguage *)localeLanguages)
    int languageIndex = sLocaleData.language;
    if (languageIndex >= 0 && (unsigned int)languageIndex < 2) {
        releaseResourceSetStub(sLocaleLanguages[languageIndex].resName);
    }
    sLocaleData.language = -1;
#undef sLocaleData
#undef sLocaleLanguages
}

int findLocaleMessageText(void *arg0) {
    #pragma scheduling 603
    #pragma opt_lifetimes on
    char *base = (char *)&sLocaleDataBlock;
    int offset, index;
    if (*(void **)(base + 4) != 0) {
        index = 0;
        offset = 0;
        while (index < *(int *)(*(char **)(base + 4) + 0x40)) {
            if (stricmp((const char *)arg0, *(const char **)(*(char **)(base + 4) + offset + 0x44)) == 0)
                return *(int *)(*(char **)((char *)&sLocaleDataBlock + 4) + index * 8 + 0x48);
            offset += 8;
            index++;
        }
    }
    return 0;
}

#pragma dont_inline reset

/* Returns the resource-archive name (word 0 of the 12-byte LocaleLanguage entry) for the currently selected language. */
/* Returns the resource-archive name (word 0 of the 12-byte LocaleLanguage entry) for the currently selected language. */ int getLocaleNameForCurrentLanguage(void) {
    int index = currentLanguageIndex;
    return *(int *)((char *)localeLanguages + index * 12);
}

extern char lbl_80423054[];
extern char lbl_8042F4B8[];
extern char sLocaleInitialized;
extern void loadLanguageResource();
#pragma scheduling on
#pragma use_lmw_stmw off
/* Locale module initialiser: mark the locale ready, load the current language's
 * resource, then copy its seven number-format records (and the comma-decimal
 * flag) into the runtime format block and set the decimal separator to ',' or
 * '.' accordingly. */
void initializeLocaleFormat(void)
{
  typedef struct {
    Rec10 records[7];
    unsigned char commaDecimal;
  } LocaleFmtSrc;
  typedef struct {
    char decimalSep;
    char pad[7];
    Rec10 records[7];
    unsigned char commaDecimal;
  } LocaleFmtDst;
  LocaleFmtSrc *loadedFormat;
  LocaleFmtDst *runtimeFormat;
  int recordIndex;
  sLocaleInitialized = 1;
  sLocaleDataBlock = -1;
  loadLanguageResource(currentLanguageIndex);
  loadedFormat = (LocaleFmtSrc *)lbl_8042F4B8;
  runtimeFormat = (LocaleFmtDst *)lbl_80423054;
  for (recordIndex = 0; recordIndex < 7; recordIndex++) {
    runtimeFormat->records[recordIndex] = loadedFormat->records[recordIndex];
  }
  runtimeFormat->commaDecimal = loadedFormat->commaDecimal;
  lbl_80423054[0] = loadedFormat->commaDecimal ? ',' : '.';
}
/* Shut the Locale module down: release the language resource archive, forget the
 * message table and wipe every cached message string. */
void shutdownLocaleData(void) {
#define sLocaleData (*(LocaleData *)&sLocaleDataBlock)
    releaseCurrentLocale();
    sLocaleData.msgTable = 0;
    memset(sLocaleData.table, 0, sizeof(sLocaleData.table));
    sLocaleInitialized = 0;
#undef sLocaleData
}

extern void *sNumberFormat;
extern void *lbl_80559AA8;
extern void boundedSprintf(void *, ...);
static inline void format_append(char *dstp, int sizep, char *str) {
    char *dst = dstp;
    int size = sizep;
    char *src;
    char c;
    while (*dst != 0) {
        size--;
        dst++;
    }
    if (size > 0) {
        src = str;
        goto copy;
    count_check:
        if (--size > 0)
            goto copy;
        dst[-1] = 0;
        goto done;
    copy:
        c = *src++;
        *dst++ = c;
        if (c != 0)
            goto count_check;
    done:;
    }
}

extern char *strchr(const char *, int);
#pragma opt_propagation off
#pragma opt_common_subs off
/* Localize decimal points: replace every '.' in text with the active locale's decimal-separator character (gLocaleInfo[0]); no-op when that separator is '.'. */
/* Replace every '.' in `text` with the active locale's decimal-separator character (byte 0 of the locale record at gLocaleInfo); a no-op when that separator is '.' itself. */ void localizeDecimalSeparator(char *text) {
    char *scanStart = text;
    if (*(char *)gLocaleInfo != '.') {
        while ((text = strchr(scanStart, '.')) != 0) {
            *text = *(char *)gLocaleInfo;
        }
    }
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
void fn_801305C4(char *arg0, int arg1, Rec10 *arg2, int arg3, float farg0)
{
  if (farg0 == 0)
  {
    boundedSprintf(arg0, arg1, &sNumberFormat, 1, (int) (farg0 * arg2->f2));
  }
  else
  {
    boundedSprintf(arg0, arg1, &lbl_80559AA8, 1, farg0, farg0 * arg2->f2);
  }
  switch (arg3)
  {
    case 0:
      break;

    case 1:
      format_append(arg0, arg1, arg2->f1 + 1);
      break;

    case 2:
      format_append(arg0, arg1, arg2->f0 + 1);
      break;

  }

}
#pragma scheduling on

#pragma push
#pragma opt_lifetimes on
/* Writes `value` as comma-grouped decimal text into `dst` (capacity `size`): the digits are
 * laid out backwards from one past the end of the field, with a comma every three digits and
 * a leading '-' when negative; the field is marked with a NUL byte at offset 1 and a control
 * byte 1 at its first position. Used for on-screen integers via formatGroupedInt and
 * formatScoreText. */
void formatIntWithCommas(char *dst, int size, int value) {
    int sign = value >> 31;
    int magnitude = (sign ^ value) - sign;
    unsigned int negative = (unsigned int)value >> 31;
    register int digits;
    int groups;
    int topGroup;
    int quotient;
    char *p;
    int remaining;

    topGroup = magnitude;
    quotient = magnitude / 1000;
    groups = 0;
    while (quotient > 0) {
        topGroup = quotient;
        quotient /= 1000;
        groups++;
    }
    if (topGroup < 10)
        digits = 1;
    else if (topGroup < 100)
        digits = 2;
    else
        digits = 3;
    /* Text length: 4 bytes per comma group, the top group's digits, and a sign. */
    topGroup = groups * 4;
    topGroup += digits;
    topGroup += negative;
    p = (char *)((int)topGroup + (int)dst);
    p[1] = 0;
    if (value == 0) {
        p[0] = '0';
        p--;
    } else {
        remaining = value < 0 ? -value : value;
        while (remaining > 0) {
            if (remaining >= 1000) {
                p[0] = (char)(remaining % 10 + '0');
                remaining /= 10;
                p[-1] = (char)(remaining % 10 + '0');
                remaining /= 10;
                p[-2] = (char)(remaining % 10 + '0');
                p[-3] = ',';
                remaining /= 10;
                p -= 4;
            } else {
                int q;
                q = remaining / 10;
                p[0] = (char)(remaining % 10 + '0');
                remaining = q;
                p--;
            }
        }
        if (negative != 0) {
            p[0] = '-';
            p--;
        }
    }
    *p = 1;
}
void fn_801305C4(char *arg0, int arg1, Rec10 *arg2, int arg3, float farg0);
#pragma dont_inline on
/* Format `value` into `dst` (a buffer of `size` bytes) using the current
 * language's number-format record at gLocaleInfo+8: the value is scaled by the
 * record's factor and `suffixKind` selects which unit suffix is appended
 * (1 = the record's short suffix, 2 = its long one, 0 = none). */
void formatLocaleNumber(void *dst, int size, int suffixKind, float value) {
    fn_801305C4(dst, size, (Rec10 *)((char *)gLocaleInfo + 8), suffixKind, value);
}
#pragma dont_inline reset

/* Tail-call thunk: hand straight to formatIntWithCommas to format an integer as
   comma-grouped decimal text into dst for on-screen display (size is the buffer capacity). */
void formatGroupedInt(char *dst, int size, int value) {
    formatIntWithCommas(dst, size, value);
}

/* Write a score into a text buffer: comma-grouped digits when below 1000, otherwise the localized "Locale:OUT_OF_BOUNDS_SCORE" text, truncated with a NUL if the buffer is too small. */ void formatScoreText(char *cursor, int remaining, int score) {
    char *source;
    unsigned char ch;
    if (score < 1000)
        goto formatNumber;
    source = (char *)getLocalizedText(localeKeyOutOfBoundsScore);
    goto copy;
size_check:
    if (--remaining > 0)
        goto copy;
    cursor[-1] = 0;
    goto done;
copy:
    ch = *source++;
    *cursor++ = ch;
    if ((signed char)ch != 0)
        goto size_check;
    goto done;
formatNumber:
    formatIntWithCommas(cursor, remaining, score);
done:
    ;
}

extern void boundedSprintf(void *, ...);
__declspec(section ".sdata") extern char sFmtPlainDec[];
__declspec(section ".sdata") extern char sFmtSepPad[];
__declspec(section ".sdata") extern char sTimeColonSep[];
__declspec(section ".sdata") extern char sFmtChar[];
__declspec(section ".sdata") extern char sEmptySep[];
extern char sEmptyTimeStringKey[];
typedef struct {
    char c;
    char *s;
} TimeSepEnt;
typedef struct {
    TimeSepEnt e[13];
} TimeSepTab;
extern TimeSepTab sTimeSepTable;
__declspec(section ".data") extern float sTimeInvalidSentinel;
extern float sTimeScale100;
extern float sTimeScale10;

static inline void time_append(char *dstp, int sizep, char *str) {
    char *dst = dstp;
    int size = sizep;
    char *src;
    char c;
    while (*dst != 0) {
        size--;
        dst++;
    }
    if (size > 0) {
        src = str;
        goto copy;
    count_check:
        if (--size > 0)
            goto copy;
        dst[-1] = 0;
        goto done;
    copy:
        c = *src++;
        *dst++ = c;
        if (c != 0)
            goto count_check;
    done:;
    }
}

static inline void time_append_sizefirst(char *dstp, int sizep, char *str) {
    char *dst;
    int size;
    char *src;
    size = sizep;
    dst = dstp;
    while (*dst != 0) {
        size--;
        dst++;
    }
    if (size > 0) {
        src = str;
        goto copy;
    count_check:
        if (--size > 0)
            goto copy;
        dst[-1] = 0;
        goto done;
    copy:
        if ((*dst++ = *src++) != 0)
            goto count_check;
    done:;
    }
}

static inline void time_append2(char *dstp, int sizep, char *str) {
    int size = sizep;
    char *dst = dstp;
    char *src;
    char c;
    while (*dst != 0) {
        size--;
        dst++;
    }
    if (size > 0) {
        src = str;
        goto copy;
    count_check:
        if (--size > 0)
            goto copy;
        dst[-1] = 0;
        goto done;
    copy:
        c = *src++;
        *dst++ = c;
        if (c != 0)
            goto count_check;
    done:;
    }
}

void formatTime(char *out, int size, int level, float t);
/* Format `seconds` into `out` (capacity `size`) at tenths-of-a-second precision:
 * convenience wrapper over formatTime's general precision levels (level 3). */
void formatTenthsTime(char *out, int size, float seconds) { formatTime(out, size, 3, seconds); }

/* Format `seconds` into `out` at precision `level` (0=hours..4=hundredths), localizing separators via sTimeSepTable; the invalid-time sentinel prints the localized empty string. */ void formatTime(char *out, int size, int level, float seconds) {
    char buf[100];
    char hoursStr[12];
    char minsStr[12];
    char secsStr[12];
    char tenthsStr[12];
    char hundredthsStr[12];
    char tenthsSep[8];
    TimeSepTab sepTable;
    int mins, hundredths, tenths, secs, hours;
    int hasPrev;
    int found;
    char *src;
    char *p;
    char c;
    unsigned int i;

    /* Format a time in seconds into `out` at precision `level` (0=hours ..
     * 4=hundredths), localizing digits/separators via the separator table;
     * the negative-time sentinel instead prints the localized empty string. */
    if (seconds == -sTimeInvalidSentinel) {
        src = getLocalizedText(sEmptyTimeStringKey);
        goto copy;
    count_check:
        if (--size > 0)
            goto copy;
        out[-1] = 0;
        return;
    copy:
        c = *src++;
        *out++ = c;
        if (c != 0)
            goto count_check;
        return;
    }
    hundredths = (int)(sTimeScale100 * seconds) % 10;
    tenths = (int)(sTimeScale10 * seconds) % 10;
    secs = (int)seconds % 60;
    mins = ((int)seconds / 60) % 60;
    hours = (int)seconds / 3600;
    buf[0] = 0;
    hasPrev = 0;
    if (level >= 0 && hours > 0) {
        boundedSprintf(hoursStr, 10, sFmtPlainDec, hours);
        time_append(buf, 100, hoursStr);
        hasPrev = 1;
    }
    if (level >= 1 && (mins > 0 || hasPrev)) {
        if (hasPrev)
            boundedSprintf(minsStr, 10, sFmtSepPad, sTimeColonSep, 2, mins);
        else
            boundedSprintf(minsStr, 10, sFmtPlainDec, mins);
        time_append(buf, 100, minsStr);
        hasPrev = 1;
    }
    if (level >= 2) {
        if (hasPrev)
            boundedSprintf(secsStr, 10, sFmtSepPad, sTimeColonSep, 2, secs);
        else
            boundedSprintf(secsStr, 10, sFmtPlainDec, secs);
        time_append(buf, 100, secsStr);
        hasPrev = 1;
    }
    if (level >= 3) {
        boundedSprintf(tenthsSep, 8, sFmtChar, *gLocaleInfo);
        if (hasPrev)
            boundedSprintf(tenthsStr, 10, sFmtSepPad, tenthsSep, 1, tenths);
        else
            boundedSprintf(tenthsStr, 10, sFmtPlainDec, tenths);
        time_append(buf, 100, tenthsStr);
        hasPrev = 1;
    }
    if (level >= 4) {
        if (hasPrev)
            boundedSprintf(hundredthsStr, 10, sFmtSepPad, sEmptySep, 1, hundredths);
        else
            boundedSprintf(hundredthsStr, 10, sFmtPlainDec, hundredths);
        time_append(buf, 100, hundredthsStr);
    }
    boundedSprintf(out, size, sFmtChar, 1);
    sepTable = sTimeSepTable;
    for (p = buf; *p != 0; p++) {
        found = 0;
        for (i = 0; found == 0 && i < 13; i++) {
            if (*p == sepTable.e[i].c) {
                time_append_sizefirst(out, size, sepTable.e[i].s);
                found = 1;
            }
        }
        if (!found) {
            char tmp[2] = {0};
            tmp[0] = *p;
            time_append_sizefirst(out, size, tmp);
        }
    }
}

extern void *sNumberFormat;
#pragma scheduling invalid_target
/* Write the `\x01` control code followed by the decimal `value` into the
 * game-text buffer `dst` (`size` bytes); `\x01` makes the game's text renderer
 * display the number that follows. */
/* Append control code 0x01 plus decimal value to text buffer via "%c%d". */ void writeTextNumber(char *text, int size, int value) {
    boundedSprintf(text, size, &sNumberFormat, 1, value);
}
#pragma scheduling on
extern int sOrdinalMessageKeys[];
extern char sOrdinalTenthKey[];
#pragma scheduling invalid_target
int getOrdinalText(int value) {
    /* Localized ordinal string for `value`: values 10-19 use the "Ordinal:TENTH"
     * key, all others the "Ordinal:ZEROTH".."Ordinal:NINTH" key of the last digit.
     * The result stays in r3 (no return needed for the tail call). */
    int ordinalKeys[10];
    int *keyPtr;
    int tens;
    int ones;

    keyPtr = &sOrdinalMessageKeys[0];
    ordinalKeys[0] = *keyPtr++;
    ordinalKeys[1] = *keyPtr++;
    ordinalKeys[2] = *keyPtr++;
    ordinalKeys[3] = *keyPtr++;
    ordinalKeys[4] = *keyPtr++;
    ordinalKeys[5] = *keyPtr++;
    ordinalKeys[6] = *keyPtr++;
    ordinalKeys[7] = *keyPtr++;
    ordinalKeys[8] = *keyPtr++;
    ordinalKeys[9] = *keyPtr++;
    tens = value / 10;
    if (tens == 1) {
        getLocalizedText(sOrdinalTenthKey);
    } else {
        ones = value % 10;
        getLocalizedText((void *)ordinalKeys[ones]);
    }
}
#pragma scheduling on
/* Format an ordinal ("21st", "3rd", ...) into buffer: "%d%s" of the number and
   the localized ordinal suffix getOrdinalText gives for it.  That function's
   strings carry the digit first ("21st"), so +1 skips down to the suffix. */
/* Format an ordinal ("21st", "3rd", ...) into buffer: "%d%s" of the number and the localized suffix from getOrdinalText (skipping its leading digit). */ void formatOrdinalText(char *buffer, int bufferSize, int number) {
#define ordinalFormat (&ordinalFormatString)
    char *suffix = (char *)getOrdinalText(number);
    boundedSprintf(buffer, bufferSize, ordinalFormat, number, suffix + 1);
#undef ordinalFormat
}

extern void *getResourceData(const char *, unsigned int, unsigned int *, int *, int, void **);
extern void releaseResource(void *);
extern void queueAndWaitForResourceSet(void *);
extern void Abend_Log(const char *, ...);
extern void refreshMessageCache(void *);
extern void bumpCacheGeneration(void);
extern void *memcpy(void *, const void *, unsigned int);
extern char messageStrings[];
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
/* Load language resource for the specified language index (0 or 1). */
/* Load the LANG resource table for `langIndex` (0=English, 1=Japanese) into the locale data block, byte-swapping it if it arrived big-endian. */ void loadLanguageResource(int langIndex) {
    int size;
    unsigned int status;
    void *extraOut;
    char *localeBlock;
    char *stringPool = messageStrings;
    char *path;
    void *langBuffer;
    if (langIndex < 0)
        return;
    if ((unsigned int)langIndex >= 2)
        return;
    releaseCurrentLocale();
    bumpCacheGeneration();
    queueAndWaitForResourceSet(*(void **)((char *)localeLanguages + langIndex * 0xC));
    path = stringPool + 0x2E8;
    size = 0;
    langBuffer = getResourceData(path, 0x4C414E47, &status, &size, 0, &extraOut);
    if (langBuffer != 0) {
        localeBlock = (char *)&sLocaleDataBlock;
        memcpy(localeBlock + 8, langBuffer, size);
        releaseResource(langBuffer);
        if (status == 1) {
            byteSwapMessageTable((unsigned char *)(localeBlock + 8));
        } else {
            Abend_Log(stringPool + 0x1C0, path);
        }
        *(char **)((char *)&sLocaleDataBlock + 4) = (char *)&sLocaleDataBlock + 8;
    } else {
        Abend_Log(stringPool + 0x1D4, path);
    }
    refreshMessageCache(stringPool + 0x2F4);
    sLocaleDataBlock = langIndex;
}
#pragma scheduling on
#pragma use_lmw_stmw on
/* Locale string lookup: return the localized message registered for `key` in
   the loaded message table, or the literal "???" (lbl_80559B00) if not found. */
/* Return the localized text registered for a locale key, or the literal "???" when the key is not in the loaded message table. */ void *getLocalizedText(void *key) {
    int text = findLocaleMessageText(key);
    switch (text) {
    case 0:
        return lbl_80559B00;
    default:
        return (void *)text;
    }
}
#pragma scheduling on
/* Return the message id registered for a locale key (0 when the key is absent
 * from the loaded message table); callers use it to test key existence. */
/* Returns the message id registered for a locale key (0 when absent); forwards to findLocaleMessageText. */ int lookupMessageId(void *key) {
    return findLocaleMessageText(key);
}

/* Tail-call wrapper: resolve a message key to its localized text via getLocalizedText. */
/* Tail-call thunk: resolve a message key to its localized text via getLocalizedText. */ void getLocalizedTextThunk(void *messageKey) {
    getLocalizedText(messageKey);
}

extern int cacheGeneration;
/* Invalidate every lazily cached message string by advancing the generation stamp that cache entries are validated against. */ void bumpCacheGeneration(void) {
    /* Advance the message-table generation stamp used to invalidate lazy cache entries. */
    cacheGeneration += 1;
}

/* Start a lazy message-cache entry: remember the table key, clear the resolved text, and mark it unresolved with ~cacheGeneration. */ void initLocalizedMessage(int *msg, int key) {
    /* Start a lazy message-cache entry: remember the table key, clear the
     * resolved text, and mark it unresolved with ~the message-table stamp
     * (cacheGeneration); resolveLocalizedMessage fills in the text and stamp on resolution. */
    msg[0] = key;
    msg[1] = 0;
    msg[2] = ~cacheGeneration;
}

/* Resolve a lazy message-cache entry (see initLocalizedMessage): look the key up in the
 * loaded message table; on a hit store the resolved text and stamp the entry with the
 * current message-table generation, on a miss fall back to the raw key as text. */
void resolveLocalizedMessage(int *msg) {
    int resolved;
    resolved = findLocaleMessageText((void *)msg[0]);
    msg[1] = resolved;
    if (resolved == 0) {
        msg[1] = msg[0];
        return;
    }
    msg[2] = cacheGeneration;
}

__declspec(section ".data") extern int __current_locale;
extern int atoi(const char *);
extern int strlen(const char *);
extern int strcollThunk(const char *, const char *, int);
#pragma scheduling on
/* Set the current language: numeric strings become the index via atoi, otherwise match name against the localeLanguages resNames. */ void setLanguage(const char *name)
{
    int firstChar = *name;
    int numeric = (firstChar < 0 || firstChar >= 0x100) ? 0 :
        ((*(unsigned short **)(*(char **)((char *)&__current_locale + 0x38) + 8))[firstChar] & 8);
    unsigned int index;
    if (numeric) {
        currentLanguageIndex = atoi(name);
        return;
    }
    index = 0;
    do {
        if (strcollThunk(name, ((LocaleLanguage *)localeLanguages)[index].resName, strlen(name)) == 0) {
            currentLanguageIndex = index;
            return;
        }
        index++;
    } while (index < 2);
}
extern int cacheGeneration;
/* "LocaleUnXlator - really shouldn't use this in non-DEBUG mode" */
extern char lbl_8032B328[];
/* panic(): prints "PANIC: " + fmt (writeAbendLogMessage), reports "PANIC" and exit(-1);
 * matched in src/game/abend.c as Abend_Panic. */
int Abend_Panic(const char *, ...);

/* LocaleUnXlator: copy the string src into dst and return dst, copying at most
 * 0x12C bytes -- when the limit runs out the last byte written is replaced by
 * the terminator.  The copy is dead code in this build: the function first
 * panics with "LocaleUnXlator - really shouldn't use this in non-DEBUG mode"
 * (Abend_Panic prints and exits), so reverse translation only exists in DEBUG. */
/* nw4hbm's LocaleUnXlator, only reached in DEBUG builds: panic, then copy src into dst (at most 0x12C bytes, terminating early when the limit runs out) and return dst. In this non-DEBUG build the panic ends the process, so the copy is dead code. */ char *localeUnXlator(char *dst, const char *src) {
    const unsigned char *srcCursor = (const unsigned char *)src;
    int remaining;
    char *dstCursor;
    unsigned char ch;

    Abend_Panic(lbl_8032B328);
    dstCursor = dst;
    remaining = 0x12c;
    goto copy;
count_check:
    if (--remaining > 0)
        goto copy;
    dstCursor[-1] = 0;
    goto done;
copy:
    ch = *srcCursor++;
    *dstCursor++ = ch;
    if ((signed char)ch != 0)
        goto count_check;
done:
    return dst;
}
extern char lbl_80559B00[];
extern char localeKeyOutOfBoundsScore[];
