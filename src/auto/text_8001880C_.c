// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef int s32;
typedef unsigned char u8;
s32 freeNewArrayBlock(s32);
s32 releaseValueFile(s32);
s32 Abend_Panic(const char *, ...);
extern void* operatorNewArray(s32, const char*);
extern void* getValueFile(const char*);
extern int boundedSprintf(char*, int, const char*, ...);
extern void* memset(void*, int, unsigned long);
extern char lbl_802FD1B0[];
struct Tbl8001880C {
    char f0[0x10];
    char f10[0xC];
    char f1C[0xC];
    char f28[0x10];
    char f38[0x10];
    char f48[0x34];
    char f7C[0x44];
};

extern const char lbl_80558C28[4];
typedef unsigned int u32;
#pragma cplusplus on
struct Item_8001880C {
    virtual const char* getName();
    virtual int hasKey(const char*);
    virtual void slot2();
    virtual int getA(const char*);
    virtual void slot4();
    virtual int getB(const char*);
};
struct Dir_8001880C {
    virtual void slot0();
    virtual Item_8001880C* getAt(int);
};
#pragma cplusplus reset
int stricmp(const char *, const char *);
extern u8 sCarStatsInUse;
extern s32 lbl_8055D574;
extern s32 sCarStatsRecords;
extern s32 sCarStatsCount;
extern const char sCarStatsNotFoundMsg[];
#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
extern "C" void fn_8001880C(void)
{
  char buf1[0x14];
  char buf2[0x14];
  unsigned int off;
  char *base = lbl_802FD1B0;
  int *p;
  int count;
  Item_8001880C *item1;
  Item_8001880C *item2;
  int idx;
  int *rec;
  u32 n;
  const int zero = 0;
  sCarStatsInUse = 1;
  lbl_8055D574 = (s32) getValueFile(base + zero);
  sCarStatsCount = 0;
  idx = 0;
  while ((item1 = ((Dir_8001880C *) lbl_8055D574)->getAt(idx)) != 0)
  {
    if ((stricmp(item1->getName(), base + 0x10) == 0) && (item1->hasKey(lbl_80558C28) != 0))
    {
      sCarStatsCount++;
    }
    idx++;
  }

  sCarStatsRecords = (s32) operatorNewArray(sCarStatsCount * 0x2C, base + 0x1C);
  off = 0;
  count = 0;
  while ((item2 = ((Dir_8001880C *) lbl_8055D574)->getAt(count)) != 0)
  {
    if ((stricmp(item2->getName(), base + 0x10) == 0) && (item2->hasKey(lbl_80558C28) != 0))
    {
      rec = (int *)(sCarStatsRecords + off);
      off += 0x2C;
      memset(rec, 0, 0x2C);
      rec[0] = item2->getA(lbl_80558C28);
      p = rec;
      n = 0;
      while (1)
      {
        boundedSprintf(buf1, 0x14, base + 0x28, n + 1);
        boundedSprintf(buf2, 0x14, base + 0x38, n + 1);
        if ((item2->hasKey(buf1) == 0) || (item2->hasKey(buf2) == 0))
        {
          break;
        }
        if (n >= 5)
        {
          Abend_Panic(base + 0x48, rec[0], 5);
        }
        p[1] = item2->getA(buf1);
        *(p += 2) = item2->getB(buf2);
        n++;
      }

      if (n == 0)
      {
        Abend_Panic(base + 0x7C, rec[0]);
      }
    }
    count++;
  }

}
#pragma pop

#pragma cplusplus reset
#pragma scheduling invalid_target
/* Look up a 0x2C-byte car-stats record by chassis name (stricmp) in sCarStatsRecords;
 * panic and return 0 if not found. */
s32 findCarStatsRecord(const char *chassisName) {
    s32 offset = 0;
    s32 index = 0;
    while (index < sCarStatsCount) {
        if (stricmp(*(char **)((char *)sCarStatsRecords + offset), chassisName) == 0)
            return (s32)((char *)sCarStatsRecords + index * 0x2C);
        offset += 0x2C;
        index++;
    }
    Abend_Panic(sCarStatsNotFoundMsg, chassisName);
    return 0;
}
/* RealName: CarStats_Shutdown (see the comment in the body). */
#pragma cplusplus reset

void carStatsShutdown(void) {
    /* RealName: CarStats_Shutdown
     * Tears down the car stats table that fn_8001880C built out of the
     * "car_stats.val" parameter file: marks the table unused, frees the
     * record array off the "car_stats" heap, clears the table pointer and
     * its count, and releases the parameter directory it was read from. */
    struct CarStat {
        char *chassisName; /* 0x00: value of the item's "chassis" key */
        struct {
            char *name;    /* 0x04: "stat_name_%d" */
            s32 value;     /* 0x08: "stat_value_%d" */
        } stat[5];         /* 0x04..0x2C: five stats per chassis */
    };                     /* sizeof == 0x2C, the table's record size */

#define carStatsInUse sCarStatsInUse /* cleared once the table is released */
#define carStatDir    lbl_8055D574 /* directory of "car_stats.val" */
#define carStatTable  sCarStatsRecords /* CarStat records, carStatCount of them */
#define carStatCount  sCarStatsCount /* records in carStatTable */
#define MemFree       freeNewArrayBlock  /* free off the heap the block came from */
#define ParamRelease  releaseValueFile  /* drop a loaded parameter directory */

    carStatsInUse = 0;
    MemFree(carStatTable);
    carStatTable = 0;
    carStatCount = 0;
    ParamRelease(carStatDir);

#undef carStatsInUse
#undef carStatDir
#undef carStatTable
#undef carStatCount
#undef MemFree
#undef ParamRelease
}
