// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "types.h"
#include "revolution/MTX/mtxtypes.h"

#pragma small_data off
__declspec(section ".sdata") extern char strTrueKeyword[], strYesKeyword[];
__declspec(section ".sdata") extern char strFormatFloatPair[7];
extern char strBadScaleValue[], strValueTableNotFound[];
extern int sscanf(const char*, ...);

extern s32 fn_80128668(void);
extern int stricmp(const char*, const char*);
extern s32 findValueTableEntry(void *, const char *);
extern int sprintf(char *, const char *, ...);
__declspec(section ".sdata") extern char s_symbolNameFormat[4];
typedef struct {
    void *vtable;
    void *pad0;
    void *pad4;
    void *pad8;
    s32 (*vf3)(void *, char *);
    s32 (*vf4)(void *, char *);
    void *pad18;
} Unk801328D4;

/* A string-named value table: `count` entries, each a 0x1C-byte Unk131588Elem. */
typedef struct Unk131588Elem {
    void **vtable;
    char *name;
    char *str;
    void *pad0C;
    void *pad10;
    void *link;
    void *parent;
} Unk131588Elem;

typedef struct Unk131588 {
    void *vtable;
    s32 count;
    s32 pad8;
    Unk131588Elem *elems;
} Unk131588;

extern Unk131588 *fn_80131588(void *, s32);
extern Unk131588 *getResourceData();
typedef void *fn_80131960_ret;
#define fn_80131960_RETURN(x) return (fn_80131960_ret)(x)
extern fn_80131960_ret fn_80131960(void *, void *);
extern char lbl_8032B4D0[], lbl_8032B4F8[], lbl_8032B558[], lbl_8032B6B8[], lbl_8032B6E4[], lbl_8032B714[];
extern void Abend_Panic(const char*, ...);

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling 603
#pragma cplusplus on
extern "C" Unk131588 *fn_80131588(void *arg0, s32 arg1) {
    struct ElemObj {
        virtual const char *getName();
    };
    u32 type;
    u8 flag;
    char *s;
    s32 i;
    Unk131588 *r;
    u8 t;
    u8 *b;

    r = ((Unk131588 *(*)(void *, u32, u32 *, s32, s32, u8 *))getResourceData)(arg0, 0x56414C54, &type, 0, 0, &flag);
    if (r != NULL) {
        if (type == 0xB) {
            if (flag != 0 && r != NULL) {
                r->vtable = lbl_8032B558;
                r->elems = (Unk131588Elem *)((char *)r + 0x10);
                b = (u8 *)r;
                t = b[4]; b[4] = b[7]; b[7] = t;
                t = b[5]; b[5] = b[6]; b[6] = t;
                t = b[8]; b[8] = b[0xB]; b[0xB] = t;
                t = b[9]; b[9] = b[0xA]; b[0xA] = t;
                for (s32 k = 0; k < r->count; k++) {
                    Unk131588Elem *e = &r->elems[k];
                    if (e != NULL) fn_80131960(e, r);
                    r->elems[k].parent = r;
                }
                for (i = 0; i < r->count; i++) {
                    s = r->elems[i].str;
                    if (s != NULL && *s != 0) {
                        bool found = false;
                        for (s32 j = 0; j < r->count; j++) {
                            char *nm = r->elems[j].name;
                            if (stricmp(s, nm) == 0) {
                                if (i == j) Abend_Panic(lbl_8032B714, s);
                                if (found) {
                                    Abend_Panic(lbl_8032B6E4, ((ElemObj *)&r->elems[i])->getName(), s);
                                }
                                found = true;
                                r->elems[i].link = &r->elems[j];
                            }
                        }
                        if (!found) {
                            Abend_Panic(lbl_8032B6B8, ((ElemObj *)&r->elems[i])->getName(), s);
                        }
                    }
                }
            }
        } else {
            Abend_Panic(lbl_8032B4D0, arg0);
        }
    } else if (arg1 == 0) {
        Abend_Panic(lbl_8032B4F8, arg0);
    }
    return r;
}
#pragma pop
/* Return a value node's string (node +0x04), skipping the 6-byte '$' reference prefix when present. */ unsigned char* valueNodeGetString(void* node) {
    /* Value-file lookup: return the string held at +0x04 of a value node; when it
     * begins with a '$' reference marker, skip that 6-byte prefix. */
    unsigned char* nodeText = *(unsigned char**)((char*)node + 4);
    if ((int)*nodeText == 0x24) return nodeText + 6;
    return nodeText;
}

/* Open the named value file ("*.val") and return its parsed VALT table
 * (Unk131588), or 0 if it cannot be fetched.  fn_80131588's second argument is
 * the quiet flag, so this variant reports "Can't get value file %s" when the
 * file is missing; getQuietValueFile is the silent one.  The caller releases the
 * table with releaseValueFile. */
Unk131588 *getValueFile(const char *fileName) { return fn_80131588((void *)fileName, 0); }

/* Load the named value data with failure reports suppressed (silent flag 1): parses the
 * block via the shared value-file loader and returns nothing if the data is absent. */
void getQuietValueFile(s32 data) {
    fn_80131588((void *)data, 1);
}

/* Release the parsed value-file table in `table` (loaded by fn_80131588 /
 * getValueFile) by forwarding it to the resource decref/release path. */
void releaseValueFile(void *table) {
    releaseResource(table);
}

extern void Abend_Log(const char*, ...);
extern const char lbl_8032B510[];
extern char lbl_8032B64C[], lbl_8032B574[], lbl_8042F530[];
extern int lbl_80559B08, lbl_80559B0C;
extern signed char lbl_8055E060;
extern void* lbl_8042F53C[];
extern s32 freeRing3CppObjectOnDelete(s32, s32);
extern void __register_global_object(void*, void (*)(void*), void*);
extern void Abend_Panic(const char*, ...);
extern s32 decodeBase64(void*, s32, const char*);
__declspec(section ".sdata") extern char vecParseFormat[7]; /* "%f, %f" */
__declspec(section ".sdata") extern char lbl_80559B2C[], lbl_80559B38[], lbl_80559B40[], lbl_80559B48[];
extern char badVecValueFormat[]; /* "Bad vector value \"%s\" for \"%s\" i" */
extern char strBadReal64Value[]; /* "Bad real64 value \"%s\" for \"%s\" i" */
#pragma push
#pragma scheduling invalid_target
/* Non-PC stub: logs "Attempt to call ValueFileLoadHumanReadable() from
   non-PC platform" (lbl_8032B510) via Abend_Log, then returns 0. */
/* Non-PC stub: logs that ValueFileLoadHumanReadable() is unavailable and returns 0. */ s32 valueFileLoadHumanReadable(void) {
    Abend_Log(lbl_8032B510);
    return 0;
}
#pragma scheduling invalid_target
void *fn_8013184C(void)
{
  if (lbl_8055E060 == 0)
  {
    void *tmp = (void *) lbl_8032B64C;
    ((void * volatile *) lbl_8042F53C)[0] = tmp;
    tmp = (void *) lbl_8032B574;
    ((void * volatile *) lbl_8042F53C)[5] = 0; ((void * volatile *) lbl_8042F53C)[0] = tmp;
    tmp = (void *) (&lbl_80559B0C);
    ((void * volatile *) lbl_8042F53C)[1] = tmp;
    ((void * volatile *) lbl_8042F53C)[2] = &lbl_80559B08;
    ((void * volatile *) lbl_8042F53C)[3] = 0;
    ((void * volatile *) lbl_8042F53C)[4] = 0;
    ((void * volatile *) lbl_8042F53C)[5] = 0;
    ((void * volatile *) lbl_8042F53C)[6] = 0;
    tmp = (void *) freeRing3CppObjectOnDelete;
    __register_global_object(lbl_8042F53C, (void (*)(void *)) ((0, tmp)), lbl_8042F530);
    lbl_8055E060 = 1;
  }
  return lbl_8042F53C;
}
#pragma scheduling on
/* CodeWarrior deleting-destructor helper: free the object with operator delete (fn_80128668, MemFreeRing mode 3)
 * when deleteFlag > 0, then return the object pointer. */
s32 freeCppObjectIfDeleting(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* CodeWarrior deleting-destructor helper for the registered global object: free it with MemFree when deleting (flag > 0), then return the object pointer. */
/* CodeWarrior deleting-destructor helper copy: free the ring-3 C++ object (fn_80128668) when deleteFlag > 0, then return it. */ s32 freeRing3CppObjectOnDelete(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

extern char lbl_8032B5E0[];
extern s32 getLocalizedText(char *);
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void *fn_80131960(void *arg0, void *arg1)
{
  u8 *obj = (u8 *) arg0;
  u32 new_var3;
  u8 *base = (u8 *) arg1;
  u8 t8;
  u8 t10;
  long long new_var;
  u8 t29;
  u8 t25;
  u8 t26;
  u8 t31;
  u8 t30;
  u8 t24;
  u8 t7;
  u8 t;
  u32 v4;
  u32 v8;
  u32 off;
  s32 i;
  u8 *new_var2;
  u8 one = 1;
  t8 = obj[0x10];
  t10 = obj[0x11];
  obj[0x10] = obj[0x13];
  t29 = obj[4];
  obj[0x13] = t8;
  t25 = obj[5];
  obj[0x11] = obj[0x12];
  new_var = obj[9];
  t26 = obj[0xC];
  obj[0x12] = t10;
  t31 = obj[0xD];
  t7 = obj[7];
  obj[4] = t7;
  new_var2 = obj;
  obj[7] = t29;
  *((u32 *) (obj + 0x10)) += (u32) base;
  t30 = new_var2[8];
  obj[5] = new_var2[6];
  t24 = new_var;
  obj[6] = t25;
  v4 = *((u32 *) (obj + 4));
  *((void **) new_var2) = lbl_8032B5E0;
  *((u32 *) (new_var2 + 0x14)) = 0;
  obj[0xC] = new_var2[0xF];
  obj[0xD] = new_var2[0xE];
  obj[0xE] = t31;
  obj[0xF] = t26;
  obj[8] = new_var2[0xB];
  obj[9] = new_var2[0xA];
  obj[0xA] = t24;
  obj[0xB] = t30;
  if (v4 != 0)
  {
    *((u32 *) (new_var2 + 4)) = v4 + ((u32) base);
  }
  v8 = *((u32 *) (new_var2 + 8));
  if (v8 != 0)
  {
    *((u32 *) (new_var2 + 8)) = v8 + ((u32) base);
  }
  for (i = 0, off = 0; i < (*((s32 *) (new_var2 + 0xC))); off += 8, i++)
  {
    u8 *entry = (u8 *) ((*((u32 *) (new_var2 + 0x10))) + off);
    t = entry[0];
    entry[0] = entry[3];
    entry[3] = t;
    t = entry[1];
    entry[1] = entry[2];
    entry[2] = t;
    t = entry[4];
    entry[4] = entry[7];
    entry[7] = t;
    t = entry[5];
    entry[5] = entry[6];
    entry[6] = t;
    *((u32 *) entry) += (u32) base;
    new_var3 = *((u32 *) (entry + 4));
    *((u32 *) (entry + 4)) += (u32) base;
    if (((s8) (*((u8 *) (base + new_var3)))) == 0x7C)
    {
      *((u32 *) (entry + 4)) = (u32) getLocalizedText(((char *) (base + new_var3)) + 1);
    }
    else if (((s8) (*((u8 *) (base + new_var3)))) == 0x7E)
    {
      *((u8 *) (base + new_var3)) = one;
    }
  }
  return arg0;
}
#pragma pop
/* CodeWarrior deleting-destructor helper copy: free the ring-3 C++ object (fn_80128668) when deleteFlag > 0, then return it. */ s32 freeRing3CppObjectWhenDeleting(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* RealName: ValueTable_Hash. Hash every {name, value} string pair in the table:
   start at 0xBABBA, add each signed char of the name plus 0xBAF, then each
   signed char of the value plus 0xFAC0000 minus 0x5355. */
/* Hash every {name, value} string pair in the value table: seed 0xBABBA, then add each signed char of the name plus 0xBAF and each signed char of the value plus 0xFAC0000 - 0x5355. */ s32 valueTableHash(void *table)
{
  s32 entryCount = *((s32 *) (((char *) table) + 0xC));
  s32 hash;
  s32 walk[2];
  hash = 0xBABBA;
  walk[0] = 0;
  for (walk[1] = 0; walk[1] < entryCount; walk[1]++)
  {
    char *entryBase = *((char * volatile *) (((char *) table) + 0x10));
    char *entryRecord = entryBase + walk[0];
    char *cursor = *((char **) entryRecord);
    while (*cursor)
    {
      hash += ((s8) (*cursor));
      hash += 0xBAF;
      cursor++;
    }

    cursor = *((char **) (entryRecord + 4));
    while ((*cursor) != 0)
    {
      hash += (s8) (*cursor);
      hash += (s32) 0xFAC0000;
      hash -= 0x5355;
      cursor++;
      if (((!entryCount) && (!entryCount)) && (!entryCount))
      {
      }
    }

    walk[0] += 8;
  }

  return hash;
}

#pragma push
#pragma use_lmw_stmw off
extern s32 findValueTableEntry(void*, const char*);
/* Return nonzero if `name` exists in this table's entries or, if not found, in its child table. */
/* Return nonzero if `name` exists in this table's entries or, if not found, in its child table. */ s32 hasValueTableEntry(void* table, const char* name) {
    volatile struct { const char *n; s32 v; } key;
    s32 index;
    char *found;
    s32 offset;
    key.n = name;
    key.v = 0;
    found = 0;
    index = 0;
    offset = 0;
    while (index < *(s32*)((char*)table + 0xC)) {
        if (stricmp(name, *(char**)(*(char**)((char*)table + 0x10) + offset)) == 0) {
            found = *(char**)((char*)table + 0x10) + index * 8;
            break;
        }
        offset += 8;
        index++;
    }
    if (found == 0 && *(void**)((char*)table + 0x14) != 0) {
        found = (char*)findValueTableEntry(*(void**)((char*)table + 0x14), name);
    }
    return found != 0;
}

#pragma push
#pragma scheduling invalid_target
// Search a chain of value tables for the entry whose name matches (case-insensitive).
// Each table holds {name, value} pairs (8 bytes each) and links to a child table at +0x14.
// Returns a pointer to the matching entry, or NULL if no table in the chain has it.
/* Find the {name, value} entry whose name matches case-insensitively, searching this table and then each linked child table; returns the entry pointer or NULL. */ s32 findValueTableEntry(void *table, const char *name) {
    char *found;
    s32 index;
    s32 offset;
    void *child;
    volatile struct { const char *name; s32 value; } key;
        key.name = name;
        key.value = 0;
        found = 0;
        index = 0;
        offset = 0;
        while (index < *(s32 *)((char *)table + 0xC)) {
            if (stricmp(name, *(char **)(*(char **)((char *)table + 0x10) + offset)) == 0) {
                found = (char *)*(char **)((char *)table + 0x10) + index * 8;
                break;
            }
            offset += 8;
            index++;
        }
    if (found == 0) {
        child = *(void **)((char *)table + 0x14);
        if (child != 0) {
            volatile struct { const char *name; s32 value; } key;
        key.name = name;
        found = 0;
        key.value = 0;
        index = 0;
        offset = 0;
        while (index < *(s32 *)((char *)child + 0xC)) {
            if (stricmp(name, *(char **)(*(char **)((char *)child + 0x10) + offset)) == 0) {
                found = (char *)*(char **)((char *)child + 0x10) + index * 8;
                break;
            }
            offset += 8;
            index++;
        }
            if (found == 0) {
                child = *(void **)((char *)child + 0x14);
                if (child != 0) {
                    volatile struct { const char *name; s32 value; } key;
        key.name = name;
        found = 0;
        key.value = 0;
        index = 0;
        offset = 0;
        while (index < *(s32 *)((char *)child + 0xC)) {
            if (stricmp(name, *(char **)(*(char **)((char *)child + 0x10) + offset)) == 0) {
                found = (char *)*(char **)((char *)child + 0x10) + index * 8;
                break;
            }
            offset += 8;
            index++;
        }
            if (found == 0) {
                child = *(void **)((char *)child + 0x14);
                if (child != 0) {
                    volatile struct { const char *name; s32 value; } key;
        key.name = name;
        found = 0;
        key.value = 0;
        index = 0;
        offset = 0;
        while (index < *(s32 *)((char *)child + 0xC)) {
            if (stricmp(name, *(char **)(*(char **)((char *)child + 0x10) + offset)) == 0) {
                found = (char *)*(char **)((char *)child + 0x10) + index * 8;
                break;
            }
            offset += 8;
            index++;
        }
            if (found == 0) {
                child = *(void **)((char *)child + 0x14);
                if (child != 0) {
                    volatile struct { const char *name; s32 value; } key;
        key.name = name;
        found = 0;
        key.value = 0;
        index = 0;
        offset = 0;
        while (index < *(s32 *)((char *)child + 0xC)) {
            if (stricmp(name, *(char **)(*(char **)((char *)child + 0x10) + offset)) == 0) {
                found = (char *)*(char **)((char *)child + 0x10) + index * 8;
                break;
            }
            offset += 8;
            index++;
        }
            if (found == 0) {
                child = *(void **)((char *)child + 0x14);
                if (child != 0) {
                    volatile struct { const char *name; s32 value; } key;
        key.name = name;
        found = 0;
        key.value = 0;
        index = 0;
        offset = 0;
        while (index < *(s32 *)((char *)child + 0xC)) {
            if (stricmp(name, *(char **)(*(char **)((char *)child + 0x10) + offset)) == 0) {
                found = (char *)*(char **)((char *)child + 0x10) + index * 8;
                break;
            }
            offset += 8;
            index++;
        }
            if (found == 0) {
                child = *(void **)((char *)child + 0x14);
                if (child != 0) {
                    volatile struct { const char *name; s32 value; } key;
        key.name = name;
        found = 0;
        key.value = 0;
        index = 0;
        offset = 0;
        while (index < *(s32 *)((char *)child + 0xC)) {
            if (stricmp(name, *(char **)(*(char **)((char *)child + 0x10) + offset)) == 0) {
                found = (char *)*(char **)((char *)child + 0x10) + index * 8;
                break;
            }
            offset += 8;
            index++;
        }
            if (found == 0) {
                child = *(void **)((char *)child + 0x14);
                if (child != 0) {
                    volatile struct { const char *name; s32 value; } key;
        key.name = name;
        found = 0;
        key.value = 0;
        index = 0;
        offset = 0;
        while (index < *(s32 *)((char *)child + 0xC)) {
            if (stricmp(name, *(char **)(*(char **)((char *)child + 0x10) + offset)) == 0) {
                found = (char *)*(char **)((char *)child + 0x10) + index * 8;
                break;
            }
            offset += 8;
            index++;
        }
            if (found == 0) {
                child = *(void **)((char *)child + 0x14);
                if (child != 0) {
                    volatile struct { const char *name; s32 value; } key;
        key.name = name;
        found = 0;
        key.value = 0;
        index = 0;
        offset = 0;
        while (index < *(s32 *)((char *)child + 0xC)) {
            if (stricmp(name, *(char **)(*(char **)((char *)child + 0x10) + offset)) == 0) {
                found = (char *)*(char **)((char *)child + 0x10) + index * 8;
                break;
            }
            offset += 8;
            index++;
        }
            if (found == 0) {
                child = *(void **)((char *)child + 0x14);
                if (child != 0)
                    found = (char *)findValueTableEntry(child, name);
            }
                }
            }
                }
            }
                }
            }
                }
            }
                }
            }
                }
            }
                }
            }
        }
    }
    return (s32)found;
}
#pragma pop
/* Looks up entry `index` of a named-value table (RealName: ValueTable_GetByIndex):
   writes the entry's name word and value word to outName/outValue, returning 1;
   returns 0 when the index is out of range. */
/* ValueTable_GetByIndex: write entry `index`'s name and value words to outName/outValue, returning 1; 0 if index is out of range. */ s32 valueTableGetByIndex(void* valueTable, s32 index, void* outName, void* outValue) {
    u32 (*entries)[2];
    if (index >= 0 && index < *(s32*)((char*)valueTable + 0xC)) {
        entries = (u32 (*)[2])*(u32*)((char*)valueTable + 0x10);
        *(u32*)outName = entries[index][0];
        *(u32*)outValue = entries[index][1];
        return 1;
    }
    return 0;
}

extern char strValueTableCantFindEntry[];
#pragma cplusplus on
/* Finds the {name,value} entry whose name matches case-insensitively in this value table (count +0xC, entry array +0x10), else in the linked child table via findValueTableEntry; panics with "ValueTable: Can't find entry" if absent, and returns the found entry's value word (+4). */ extern "C" s32 getValueFromValueTable(void *table, const char *name) {
    /* Looks up a named entry in a value table and its parent chain, aborts with an error if missing, and returns the entry's value. */
    class Dummy {
    public:
        virtual char *v0(void);
    };
    volatile struct {
        const char *name;
        s32 value;
    } key;
    s32 index;
    char *found;
    s32 offset;

    key.name = name;
    key.value = 0;
    found = NULL;
    index = 0;
    offset = 0;
    while (index < *(s32 *)((char *)table + 0xC)) {
        if (stricmp(name, *(char **)(*(char **)((char *)table + 0x10) + offset)) == 0) {
            found = *(char **)((char *)table + 0x10) + index * 8;
            break;
        }
        offset += 8;
        index++;
    }
    if (found == NULL && *(void **)((char *)table + 0x14) != NULL)
        found = ((char *(*)(void *, const char *))findValueTableEntry)(*(void **)((char *)table + 0x14), name);
    if (found == NULL)
        Abend_Panic(strValueTableCantFindEntry, name, ((Dummy *)table)->v0());
    return *(s32 *)(found + 4);
}
#pragma cplusplus reset
extern int atoi(const char*);
extern int atoi();
#pragma cplusplus on
/* Read this value node's string via its virtual getString and convert it to an integer with atoi. */ extern "C" s32 valueNodeStringToInt(void **valueNode) {
    /* Read this value node's string and convert it to an integer. */
    class ValueNode {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual char *getString();
    };
    return atoi(((ValueNode *)valueNode)->getString());
}
#pragma cplusplus reset
extern double atof(const char*);
extern double atof(const char *);
#pragma cplusplus on
/* Read this value node's string via its virtual getString and convert it to a float with atof. */ extern "C" f32 valueNodeStringToFloat(void **valueNode) {
    /* Read this value node's string and convert it to a float. */
    class ValueNode {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual char *getString();
    };
    return (f32) atof(((ValueNode *)valueNode)->getString());
}
#pragma cplusplus on
extern "C" s32 valueNodeGetBool(void **node) {
    /* Read this value node's string and return 1 when it is "yes" or "true"
     * (case-insensitive), else 0. */
    class ValueNode {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual char *getValue();
    };
    s32 isTrue;
    char *text = ((ValueNode *)node)->getValue();
    isTrue = 0;
    if (stricmp(text, strYesKeyword) == 0 || stricmp(text, strTrueKeyword) == 0)
        isTrue = 1;
    return isTrue;
}
#pragma cplusplus reset
extern unsigned long strlen(const char*);
extern char lbl_8032B790[];
#pragma push
#pragma scheduling invalid_target
/* Returns the index of a value string in a NUL-terminated enum string list, or logs an error and returns -1 if not found. */
/* Find the index of a value's string in a NUL-terminated enum string list; on no match, panic "Can't find enum value" and return -1. */ extern "C" s32 findEnumValueIndex(void* valueNode, const char* fieldName, const char* enumStrings) {
    class ValueNode {
    public:
        virtual char *GetContextName();
        virtual void v1();
        virtual void v2();
        virtual char *GetStringValue();
    };
    const char *value = ((ValueNode *)valueNode)->GetStringValue();
    s32 index = 0;
    while ((s8)*enumStrings != 0) {
        if (stricmp(enumStrings, value) == 0) return index;
        enumStrings += strlen(enumStrings) + 1;
        index++;
    }
    Abend_Panic(lbl_8032B790, value, fieldName, ((ValueNode *)valueNode)->GetContextName());
    return -1;
}
#pragma processor 750
#pragma small_data on
#pragma cplusplus on
/* Parse a "min, max" range from the node's string value (vtable f3) and return
 * min + factor * (max - min); on parse failure panic "Bad scale value" with the
 * node's name (f0). */
extern "C" f32 getRangeLerpFromNode(void *node, s32 index, f32 factor) {
    class ValueNode {
    public:
        virtual char *GetContextName(); /* +0x08: the node's name, for the panic */
        virtual void v1();
        virtual void v2();
        virtual char *GetStringValue(); /* +0x14: the node's raw text value */
    };
    f32 minVal;
    f32 maxVal;
    char *text = ((ValueNode *)node)->GetStringValue();
    if (sscanf(text, strFormatFloatPair, &minVal, &maxVal) != 2) {
        Abend_Panic(strBadScaleValue, text, index, ((ValueNode *)node)->GetContextName());
    }
    return minVal + factor * (maxVal - minVal);
}
#pragma cplusplus off
#pragma small_data off
#pragma processor reset
extern char lbl_8032B80C[], lbl_8032B7E4[];
#pragma push
#pragma scheduling invalid_target
#pragma cplusplus on
/* Parse a 3-component vector ("x, y, z") from this node's string value (vtable slot f3); on parse failure report the bad value via Abend_Panic with the node name (f0), then store the vector through out. */ extern "C" void parseVector3FromNode(void *out, void *node, const char *key) {
    /* Parse a Vec3 ("x, y, z" floats) from this node's string value (vtable slot f3);
     * on failure, report the bad value via Abend_Panic with the node name (f0). */
    class A {
    public:
        virtual char *f0(); virtual void f1(); virtual void f2(); virtual char *f3(const char *);
    };
    typedef struct { s32 x, y; } Vec2;
    typedef struct { Vec2 a; s32 z; } Vec3;
    Vec3 values;
    char *value = ((A *)node)->f3(key);
    if (sscanf(value, lbl_8032B80C, &values.a.x, &values.a.y, &values.z) != 3) {
        Abend_Panic(lbl_8032B7E4, value, key, ((A *)node)->f0());
    }
    *(Vec3 *)out = values;
}
#pragma small_data on
#pragma cplusplus on
extern "C" Vec2 parseVec2Value(void *node, s32 index) {
    /* Parse a Vec2 ("x, y") from this value node's string field (virtual slot f3);
       on parse failure, panic with the node name (slot f0) and field index. */
    class ValueNode {
    public:
        virtual char *name();
        virtual void f1();
        virtual void f2();
        virtual char *valueString();
    };
    Vec2 result;
    char *value = ((ValueNode *)node)->valueString();
    if (sscanf(value, vecParseFormat, &result.x, &result.y) != 2) {
        Abend_Panic(badVecValueFormat, value, index, ((ValueNode *)node)->name());
    }
    return result;
}
#pragma small_data off
#pragma cplusplus on
extern "C" void fn_80132584(void *arg0, void *arg1, const char *arg2)
{
  typedef struct
  {
    float x;
    float y;
    float z;
  } Vec3;
  class A {
  public:
    virtual char *f0(); virtual void f1(); virtual void f2(); virtual const char *f3(const char *);
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual Vec3 f11(const char *);
  };
  const char *value;
  float *out;

  value = ((A *)arg1)->f3(arg2);
  if (decodeBase64(arg0, 0x30, value) != 0)
  {
    u8 *p = (u8 *) arg0;
    int i;
    for (i = 0; i < 2; i++, p += 0x18)
    {
      u8 t;
      t = p[0]; p[0] = p[3]; p[3] = t;
      t = p[1]; p[1] = p[2]; p[2] = t;
      t = p[4]; p[4] = p[7]; p[7] = t;
      t = p[5]; p[5] = p[6]; p[6] = t;
      t = p[8]; p[8] = p[0xB]; p[0xB] = t;
      t = p[9]; p[9] = p[0xA]; p[0xA] = t;
      t = p[0xC]; p[0xC] = p[0xF]; p[0xF] = t;
      t = p[0xD]; p[0xD] = p[0xE]; p[0xE] = t;
      t = p[0x10]; p[0x10] = p[0x13]; p[0x13] = t;
      t = p[0x11]; p[0x11] = p[0x12]; p[0x12] = t;
      t = p[0x14]; p[0x14] = p[0x17]; p[0x17] = t;
      t = p[0x15]; p[0x15] = p[0x16]; p[0x16] = t;
    }
    if (arg1) return; else return;
  }
  out = (float *) arg0;
  {
  const Vec3 &v1 = ((A *)arg1)->f11(lbl_80559B48);
  out[0] = v1.x;
  out[1] = v1.y;
  out[2] = v1.z;
  }
  {
  const Vec3 &v2 = ((A *)arg1)->f11(lbl_80559B40);
  out[3] = v2.x;
  out[4] = v2.y;
  out[5] = v2.z;
  }
  {
  const Vec3 &v3 = ((A *)arg1)->f11(lbl_80559B38);
  out[6] = v3.x;
  out[7] = v3.y;
  out[8] = v3.z;
  }
  {
  const Vec3 &v4 = ((A *)arg1)->f11(lbl_80559B2C);
  out[9] = v4.x;
  out[10] = v4.y;
  out[11] = v4.z;
  }
}
#pragma cplusplus on
extern "C" float getFloatProperty(void *node, s32 index) {
    /* Value-table node: virtual slot f0() returns the node's name (used in the
     * panic message), slot f3() returns the property's raw text value. */
    class Node {
    public:
        virtual char *f0();
        virtual void f1();
        virtual void f2();
        virtual char *f3();
    };
    /* Decode the node's 4-byte base64 text into a float and byte-swap it
     * (big-endian source); panic with the node name if the text is malformed. */
    float value;
    char *text = ((Node *)node)->f3();
    if (decodeBase64(&value, 4, (const char *)text) != 0) {
        unsigned char *p = (unsigned char *)&value;
        unsigned char t0 = p[0];
        unsigned char t1 = p[1];
        p[0] = p[3]; p[3] = t0;
        p[1] = p[2]; p[2] = t1;
    } else {
        Abend_Panic(strBadReal64Value, (long)text, index, ((Node *)node)->f0());
    }
    return value;
}
#pragma cplusplus off

#pragma cplusplus on
extern "C" s32 invokeSymbolByIndex(void *table, s32 symbolIndex) {
    /* Value-table symbol dispatch: take the symbolIndex-th entry whose name starts
     * with '@' and hand that entry's value to the table's symbol handler at +0x18.
     * When the table holds no such symbol, defer to the linked table at +0x14
     * (virtual slot 0x60), or return 0 when there is none. */
    class LinkedTable {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
        virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
        virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual s32 fallbackValue();
    };
    class SymbolHandler {
    public:
        virtual s32 invoke(void *value);
    };
    s32 entryCount = *(s32*)((char*)table + 0xC);
    s32 entryOffset;
    s32 entryIndex;
    entryIndex = 0;
    entryOffset = 0;
    while (entryIndex < entryCount) {
        char *entryName = *(char**)(*(char**)((char*)table + 0x10) + entryOffset);
        if (*entryName == '@') {
            if (symbolIndex-- == 0) {
                void *handler = *(void**)((char*)table + 0x18);
                return ((SymbolHandler*)handler)->invoke(*(void**)(*(char**)((char*)table + 0x10) + entryIndex * 8 + 4));
            }
        }
        entryOffset += 8;
        entryIndex++;
    }
    {
        void *linkedTable = *(void**)((char*)table + 0x14);
        if (linkedTable != 0) {
            return ((LinkedTable*)linkedTable)->fallbackValue();
        }
    }
    return 0;
}
#pragma small_data on
#pragma cplusplus on
/* Build the symbol name "@<symbolIndex>", and when the container has it, pass its value to the handler at +0x18; otherwise return 0. */ extern "C" s32 invokeSymbolByName(void *container, s32 symbolIndex) {
    /* Look up "@<arg1>" in arg0: if present, fetch its value and resolve it through arg0->+0x18's virtual method; otherwise return 0. */
    class A {
    public:
        virtual void f0(); virtual s32 f1(char *); virtual void f2(); virtual s32 f3(char *);
    };
    class B {
    public:
        virtual s32 g0(s32);
    };
    char nameBuf[0x40];
    sprintf(nameBuf, s_symbolNameFormat, symbolIndex);
    if (((A *)container)->f1(nameBuf) != 0) {
        s32 value = ((A *)container)->f3(nameBuf);
        void *handler = *(void **)((char *)container + 0x18);
        return ((B *)handler)->g0(value);
    }
    return 0;
}
#pragma cplusplus off
#pragma small_data off
struct Vec3i { s32 x, y, z; };
#pragma cplusplus on
/* ValueTable integer-vector accessor: returns the table's Vec3i for `key`, or
 * the caller's default vector when the table has no such entry. ValueTable's
 * vtable is dispatched through here: hasEntry at +0x0C, getVector at +0x34. */
extern "C" struct Vec3i getValueTableVector(void *table, s32 key, struct Vec3i *defaultVector) {
    class ValueTable {
    public:
        virtual void v0();
        virtual s32 hasEntry(s32 key);
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual struct Vec3i getVector(s32 key);
    };
    struct Vec3i foundVector;
    struct Vec3i tableVector;
    struct Vec3i returnVector;
    if (((ValueTable *)table)->hasEntry(key)) {
        tableVector = ((ValueTable *)table)->getVector(key);
        foundVector = tableVector;
    } else {
        foundVector = *defaultVector;
    }
    returnVector = foundVector;
    return *(struct Vec3i *)&returnVector;
}
#pragma cplusplus off

struct Unk80132AE4Value {
    struct { s32 a[9]; } matrix;
    struct Vec3i vector;
};

#pragma cplusplus on
/* ValueTable 64-bit accessor: return the value the table holds for `key`, or copy
 * the caller's default when the table has no such entry. ValueTable's vtable is
 * dispatched through here: hasEntry at +0x0C, getInt64 at +0x3C. */
extern "C" unsigned long long getValueTableValue64(void *table, s32 key, void *defaultValue) {
    class ValueTable {
    public:
        virtual void unknown0x08();
        virtual s32 hasEntry(s32 key);
        virtual void unknown0x10(); virtual void unknown0x14(); virtual void unknown0x18();
        virtual void unknown0x1C(); virtual void unknown0x20(); virtual void unknown0x24();
        virtual void unknown0x28(); virtual void unknown0x2C(); virtual void unknown0x30();
        virtual void unknown0x34(); virtual void unknown0x38();
        virtual unsigned long long getInt64(s32 key);
    };
    unsigned long long value;
    double result;
    if (((ValueTable *)table)->hasEntry(key) != 0) {
        value = ((ValueTable *)table)->getInt64(key);
    } else {
        ((unsigned *)&value)[0] = ((unsigned *)defaultValue)[0];
        ((unsigned *)&value)[1] = ((unsigned *)defaultValue)[1];
    }
    result = *(double *)&value;
    return *(unsigned long long *)&result;
}
#pragma cplusplus on
/* Copies a value table's matrix+vector transform for `key` into `out`, or the
 * caller's default transform when the table has no such entry. */
extern "C" void getValueTableTransform(void *out, void *table, s32 key, void *defaultValue) {
    typedef struct { s32 a[9]; } Matrix;
    typedef struct { Matrix matrix; struct Vec3i vector; } Transform;
    class ValueTable {
    public:
        virtual void unknown0(); virtual s32 hasEntry(s32);
        virtual void unknown2(); virtual void unknown3(); virtual void unknown4(); virtual void unknown5();
        virtual void unknown6(); virtual void unknown7(); virtual void unknown8(); virtual void unknown9();
        virtual void unknown10(); virtual void unknown11(); virtual void unknown12(); virtual void unknown13();
        virtual void unknown14(); virtual Transform getTransform(s32);
    };
    const Transform *source = (Transform *)defaultValue;
    if (((ValueTable *)table)->hasEntry(key)) {
        const Transform &value = ((ValueTable *)table)->getTransform(key);
        source = &value;
    }
    ((Transform *)out)->matrix = source->matrix;
    ((Transform *)out)->vector = source->vector;
}
#pragma cplusplus off
typedef float f32;
typedef signed long s32;
#pragma cplusplus on
/* ValueTable real32 accessor: returns the float value the table holds for `key`,
 * or the caller's default when the table has no such entry.
 * ValueTable's vtable is dispatched through here: hasEntry at +0x0C, getReal32 at +0x4C. */
/* ValueTable real32 accessor: returns the float value the table holds for `key`, or the caller's default when the table has no such entry. */ extern "C" f32 getValueTableReal32(void *table, s32 key, f32 defaultValue) {
    class ValueTable {
    public:
        virtual void unknown0x08();
        virtual s32 hasEntry(s32 key);
        virtual void unknown0x10();
        virtual void unknown0x14();
        virtual void unknown0x18();
        virtual void unknown0x1C();
        virtual void unknown0x20();
        virtual void unknown0x24();
        virtual void unknown0x28();
        virtual void unknown0x2C();
        virtual void unknown0x30();
        virtual void unknown0x34();
        virtual void unknown0x38();
        virtual void unknown0x3C();
        virtual void unknown0x40();
        virtual void unknown0x44();
        virtual void unknown0x48();
        virtual f32 getReal32(s32 key);
    };
    if (((ValueTable *)table)->hasEntry(key) != 0) {
        return ((ValueTable *)table)->getReal32(key);
    }
    return defaultValue;
}
#pragma cplusplus reset

/* ValueTable integer accessor: a virtual hook that simply yields the default
 * integer value 0 (it ignores any dispatch arguments). */
s32 valueTableGetDefaultInt(void) { return 0; }

// Returns a pointer (as s32) to the 0x1C-byte record at `index` in the table,
// or 0 if it is past the end (count at +8, record array at +0xC).
/* ValueTable accessor: returns a pointer to the 0x1C-byte record at `index`, or 0 past the end (count at +8, record array at +0xC). */ s32 getValueTableRecord(void* table, s32 index) {
    if (index < *(s32*)((char*)table + 8))
        return (s32)(*(char**)((char*)table + 0xC) + index * 0x1C);
    return 0;
}

#pragma push
#pragma scheduling invalid_target
s32 requireValueTableEntry(void *table, char *name) {
    /* Find the entry in this value table whose name matches case-insensitively and
     * return a pointer to its 0x1C-byte record; panic with strValueTableNotFound
     * ("ValueTable "%s" not found in %d tables") if no entry matches. */
    Unk131588 *valueTable = (Unk131588 *)table;
    s32 byteOffset = 0;
    s32 index = 0;
    while (index < valueTable->count) {
        Unk131588Elem *entry = (Unk131588Elem *)((char *)valueTable->elems + byteOffset);
        if (stricmp(entry->name, name) == 0)
            return (s32)((char *)valueTable->elems + index * 0x1C);
        byteOffset += 0x1C;
        index++;
    }
    Abend_Panic(strValueTableNotFound, name, valueTable->count);
    return 0;
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
s32 valueTableHasEntry(void *table, char *name) {
    /* Return 1 if the string-named value table has an entry called `name`
     * (compared case-insensitively), else 0. */
    Unk131588 *valueTable = (Unk131588 *)table;
    s32 byteOffset = 0;
    s32 index = 0;
    while (index < valueTable->count) {
        Unk131588Elem *entry = (Unk131588Elem *)((char *)valueTable->elems + byteOffset);
        if (stricmp(entry->name, name) == 0)
            return 1;
        byteOffset += 0x1C;
        index++;
    }
    return 0;
}
#pragma cplusplus on
extern "C" s32 computeValueTableChecksum(void *valueTable) {
    /* Compute a checksum over container items by summing each item's virtual hash result with a per-item salt. */
    class Item {
    public:
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
        virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
        virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
        virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
        virtual void f20(); virtual void f21(); virtual void f22(); virtual s32 f23();
    };
    s32 entryOffset = 0;
    s32 checksum = 0xFEEDFACE;
    s32 entryIndex = 0;
    while (entryIndex < *(s32 *)((u8 *)valueTable + 4)) {
        char *entry = (char *)*(void **)((u8 *)valueTable + 0xC) + entryOffset;
        checksum += ((Item *)entry)->f23();
        checksum += 0x123B;
        entryOffset += 0x1C;
        entryIndex++;
    }
    return checksum;
}
#pragma cplusplus off
/* CodeWarrior deleting-destructor helper: free the object with operator delete (fn_80128668, MemFreeRing mode 3)
 * when deleteFlag > 0, then return the object pointer. */
s32 freeCppObjectOnDeleteFlag(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

extern void Abend_Panic(const char*, ...);
extern char vecParseFormat[];
extern char badVecValueFormat[], strBadReal64Value[];
typedef struct { void** vtable; } Unk80132BD0;

