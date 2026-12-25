// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int hideActiveWindowGroup(int);
extern int showActiveWindowGroup(int);
extern void *timesScreenCtx;
extern float sTimeInvalidSentinel[];
extern void *memset(void *, int, int);
extern char *getCurrentIdentSlot(void *);
extern void initRecordValue(void *, void *, void *, void *, int);
extern int recordSortsBefore(void *, void *);
extern int statValueIsSet(void *);
extern void formatRecordEntry(void *, void *, int);
extern void formatTenthsTime(void *, int, float);
extern void decodeRecordEntryRef(void *, void *);
extern void *getVehicleByIndex(int);
extern int stricmp(const char *, const char *);
/* One line of a debug menu passed to runDescriptorUiFlow: label, kind (2 int, 3 string, 5 object,
   6 action, 8 callback), the value/callback it edits and two kind-specific words. */
typedef struct DbgMenuItem {
    void *name;
    int type;
    void *data;
    int a;
    int b;
} DbgMenuItem;
static inline void DbgMenuItemSet(DbgMenuItem *item, void *name, int type, void *data, int a, int b) {
    item->name = name;
    item->type = type;
    item->data = data;
    item->a = a;
    item->b = b;
}
#pragma cplusplus on
struct SeqObj {
    virtual int v8();
    virtual int vC();
    virtual SeqObj *get(int);
    virtual int v14();
    virtual int cnt2();
    virtual SeqObj *get2(int);
    virtual int v20();
    virtual int test();
};
static inline int SeqNextHasItem(void) {
    int i, off, n;
    n = *(int *)((char *)timesScreenCtx + 0x10) + 1;
    for (i = 0, off = 0; i < 3; i++, off += 4) {
        SeqObj *o = *(SeqObj **)((char *)timesScreenCtx + off + 4);
        if (n < o->vC()) {
            o = *(SeqObj **)((char *)timesScreenCtx + off + 4);
            if (o->get(n)->test() != 0) return 1;
        }
    }
    return 0;
}
#pragma cplusplus reset
extern char lbl_80345A30[];
extern char lbl_80345A1C[];
extern void* ArtSetGet(const char*);
extern void releaseArtSet(void*, void*);
extern void fn_80128668(void*);
extern void *operatorNew(int, const char *);
extern void *gCarIconManager;
extern int gCarIconManagerRefCount;
extern int getGameMode(void);
extern void unloadModeResources(void);
extern void loadModeResourcesThunk(int);
extern void *getPlayerGroupSlot(int);
extern int runDescriptorUiFlow(void *, int, int, int);
extern void releaseTextureRef(int);
extern void freeNewArrayBlock(void *);
extern void *acquireCarIconManager(void);
extern void populateTimesScreen(void *);
extern void *initTimesRowObject(void *);
extern void setTimesRowCarIconManager(void *, int);
extern int nextTimesScreenEvent(void);
extern int updateTimesScreenCountdown(void);
extern void refreshTimesScreenPanes(void);
extern char lbl_80345828[];
extern char sEmptyLabel[];
extern char sEmptyItemLabel[];
extern int lbl_802FA690[5];
extern int sDbgTimesEndMenuItem[5];
__declspec(section ".sdata") extern char sEmptyLabel[];
__declspec(section ".sdata") extern char sEmptyItemLabel[];
#pragma push
#pragma scheduling 603
void fn_8025E034(void)
{
#pragma use_lmw_stmw off
#pragma scheduling on
    extern void *operatorNew(int, const char *);
    extern void *gCarIconManager;
    extern int gCarIconManagerRefCount;
    struct DbgMenu { int w0; DbgMenuItem *items; int w2; int w3; int w4; };
    struct DbgCtx {
        void *list;
        void *seq[3];
        int cur;
        void *heap;
        struct { char name[0x20]; int state; } rows[6];
        struct { char a[0x20]; char b[0x20]; char c[0x18]; } sub[6];
        void *objs[6];
    };
    struct DbgCtx ctx;
    DbgMenuItem items[35];
    struct DbgMenu menu;
    char *str = lbl_80345828;
    int old = getGameMode();
    if (old != 0x130) {
        unloadModeResources();
        loadModeResourcesThunk(0x130);
    }
    timesScreenCtx = &ctx;
    {
        int i;
        for (i = 0; i < 3; i++)
            ctx.seq[i] = getPlayerGroupSlot(i);
    }
    ctx.heap = acquireCarIconManager();
    {
        int i;
        for (i = 0; i < 6; i++) {
            void *obj = operatorNew(0x30, str + 0xC);
            if (obj != 0)
                obj = initTimesRowObject(obj);
            ctx.objs[i] = obj;
            setTimesRowCarIconManager(obj, (int)ctx.heap);
        }
    }
    ctx.cur = 0;
    ctx.list = ctx.seq[2];
    populateTimesScreen(&ctx);

    DbgMenuItemSet(&items[0], sEmptyLabel, 8, (void *)refreshTimesScreenPanes, 0, 0);
    DbgMenuItemSet(&items[1], lbl_80345828 + 0x18, 3, ctx.rows[0].name, 0, 0);
    DbgMenuItemSet(&items[2], lbl_80345828 + 0x24, 2, &ctx.rows[0].state, 0, 0);
    DbgMenuItemSet(&items[3], lbl_80345828 + 0x34, 3, ctx.rows[1].name, 0, 0);
    DbgMenuItemSet(&items[4], lbl_80345828 + 0x40, 2, &ctx.rows[1].state, 0, 0);
    DbgMenuItemSet(&items[5], lbl_80345828 + 0x50, 3, ctx.rows[2].name, 0, 0);
    DbgMenuItemSet(&items[6], lbl_80345828 + 0x5C, 2, &ctx.rows[2].state, 0, 0);
    DbgMenuItemSet(&items[7], lbl_80345828 + 0x6C, 3, ctx.rows[3].name, 0, 0);
    DbgMenuItemSet(&items[8], lbl_80345828 + 0x78, 2, &ctx.rows[3].state, 0, 0);
    DbgMenuItemSet(&items[9], lbl_80345828 + 0x88, 3, ctx.rows[4].name, 0, 0);
    DbgMenuItemSet(&items[10], lbl_80345828 + 0x94, 2, &ctx.rows[4].state, 0, 0);
    DbgMenuItemSet(&items[11], lbl_80345828 + 0xA4, 3, ctx.sub[0].a, 0, 0);
    DbgMenuItemSet(&items[12], lbl_80345828 + 0xB8, 3, ctx.sub[0].b, 0, 0);
    DbgMenuItemSet(&items[13], lbl_80345828 + 0xC8, 3, ctx.sub[0].c, 0, 0);
    DbgMenuItemSet(&items[14], lbl_80345828 + 0xD8, 3, ctx.sub[1].a, 0, 0);
    DbgMenuItemSet(&items[15], lbl_80345828 + 0xF0, 3, ctx.sub[1].b, 0, 0);
    DbgMenuItemSet(&items[16], lbl_80345828 + 0x100, 3, ctx.sub[1].c, 0, 0);
    DbgMenuItemSet(&items[17], lbl_80345828 + 0x110, 3, ctx.sub[2].a, 0, 0);
    DbgMenuItemSet(&items[18], lbl_80345828 + 0x128, 3, ctx.sub[2].b, 0, 0);
    DbgMenuItemSet(&items[19], lbl_80345828 + 0x138, 3, ctx.sub[2].c, 0, 0);
    DbgMenuItemSet(&items[20], lbl_80345828 + 0x148, 3, ctx.sub[3].a, 0, 0);
    DbgMenuItemSet(&items[21], lbl_80345828 + 0x160, 3, ctx.sub[3].b, 0, 0);
    DbgMenuItemSet(&items[22], lbl_80345828 + 0x170, 3, ctx.sub[3].c, 0, 0);
    DbgMenuItemSet(&items[23], lbl_80345828 + 0x180, 3, ctx.sub[4].a, 0, 0);
    DbgMenuItemSet(&items[24], lbl_80345828 + 0x198, 3, ctx.sub[4].b, 0, 0);
    DbgMenuItemSet(&items[25], lbl_80345828 + 0x1A8, 3, ctx.sub[4].c, 0, 0);
    DbgMenuItemSet(&items[26], lbl_80345828 + 0x1B8, 5, ctx.objs[0], 0, 0);
    DbgMenuItemSet(&items[27], lbl_80345828 + 0x1C4, 5, ctx.objs[1], 0, 0);
    DbgMenuItemSet(&items[28], lbl_80345828 + 0x1D0, 5, ctx.objs[2], 0, 0);
    DbgMenuItemSet(&items[29], lbl_80345828 + 0x1DC, 5, ctx.objs[3], 0, 0);
    DbgMenuItemSet(&items[30], lbl_80345828 + 0x1E8, 5, ctx.objs[4], 0, 0);
    DbgMenuItemSet(&items[31], sEmptyItemLabel, 6, (void *)updateTimesScreenCountdown, 0, 0x125);
    DbgMenuItemSet(&items[32], sEmptyItemLabel, 6, (void *)nextTimesScreenEvent, 0, 0x127);
    DbgMenuItemSet(&items[33], sEmptyItemLabel, 6, 0, -1, 0x1B);
    items[34] = *(DbgMenuItem *)sDbgTimesEndMenuItem;
    menu = *(struct DbgMenu *)lbl_802FA690;
    menu.items = items;
    runDescriptorUiFlow(&menu, -999, -999, 1);

    if (old != 0x130) {
        unloadModeResources();
        loadModeResourcesThunk(old);
    }
    timesScreenCtx = 0;
    {
        int i;
        for (i = 0; i < 6; i++) {
            void *obj = ctx.objs[i];
            if (obj != 0)
                ((void (*)(void *, int))(*(void ***)obj)[2])(obj, 1);
        }
    }
    if (--gCarIconManagerRefCount == 0) {
        struct { char *recs; int count; } *heap = gCarIconManager;
        if (heap != 0) {
            int i, off;
            for (i = 0, off = 0; i < heap->count; off += 0x38, i++) {
                char *rec = heap->recs + off;
                releaseTextureRef(*(int *)(rec + 0x20));
                releaseTextureRef(*(int *)(rec + 0x24));
            }
            freeNewArrayBlock(heap->recs);
            fn_80128668(heap);
        }
        gCarIconManager = 0;
    }
}
#pragma pop
void* __dt__Q28PSSystem7SeqHeapFv_8025E614(void* arg0, int arg1) {
    /* Destroy a PSSystem::SeqHeap: reset its vtable, tear down the owned
       object at +0x2C, and optionally free the storage when arg1 > 0. */
    if (arg0 != 0) {
        *(void**)arg0 = lbl_80345A30;
        releaseArtSet(*(void**)((char*)arg0 + 0x2C), lbl_80345A30);
        if (arg1 > 0) {
            fn_80128668(arg0);
        }
    }
    return arg0;
}

#pragma cplusplus on
#pragma push
#pragma scheduling 603
/* Advance the times screen to the next event: bump the current-event index, refill row/pane text via the populate helper, then show or hide each event pane group. */ extern "C" int nextTimesScreenEvent(void) {
    typedef SeqObj Obj;
    struct SeqObjPlain {
        virtual int v8();
        virtual int vC();
        virtual int v10();
        virtual int v18();
        virtual int v14();
        virtual char *get2Plain();
    };
    struct NameEntry { char name[0x38]; };
    struct NameTable {
        NameEntry *entries;
        int count;
        int find(const char *s) {
            for (int idx = 0; idx < count; idx++) {
                if (stricmp(entries[idx].name, s) == 0) {
                    return idx;
                }
            }
            return -1;
        }
    };
    struct Obj300 {
        char pad0[0x18];
        NameTable *table;
        int foundIdx;
        int field20;
        unsigned char field24;
        unsigned char flag25;
        unsigned char pad26[2];
        int field28;
        void set(const int *info) {
            field20 = info[1];
            field24 = *(unsigned char *)&info[2];
            char *key = (char *)getVehicleByIndex(info[0]);
            foundIdx = table->find(key + 0x2C);
            field28 = *(int *)(key + field20 * 4 + 0x64);
        }
    };
    struct DbgCtx {
        Obj *list;
        Obj *seq[3];
        int cur;
        void *heap;
        struct { char name[0x20]; int state; } rows[6];
        struct { char a[0x20]; char b[0x20]; char c[0x14]; int sel; } sub[6];
        Obj300 *objs[6];

        static void populate(void *arg0) {
            char buf0[0x24];
            char buf1[0x24];
            char buf2[0x24];
            int tmpArr[3];
            int outArr[3];
            int cnt;
            int found;
            char c;

            memset((char *)arg0 + 0x18, 0, 0xD8);
            memset((char *)arg0 + 0xF0, 0, 0x210);

            for (int i = 0; i < (((cnt = ((DbgCtx *)arg0)->list->vC()) >= 6) ? 6 : cnt); i++) {
                char *src = (char *)((DbgCtx *)arg0)->list->get(i)->vC();
                char *q = ((DbgCtx *)arg0)->rows[i].name;
                int temp = 0x20;
                while ((*q++ = *src++) != 0) {
                    if (--temp <= 0) {
                        q[-1] = 0;
                        break;
                    }
                }
                ((DbgCtx *)arg0)->rows[i].state = (i == ((DbgCtx *)arg0)->cur) ? 6 : 7;
            }

            found = 0;
            for (int s = 0; (int)s < 3; s++) {
                if (((DbgCtx *)arg0)->seq[s]->vC() > ((DbgCtx *)arg0)->cur) {
                    if (((DbgCtx *)arg0)->seq[s]->get(((DbgCtx *)arg0)->cur)->test() != 0) {
                        found = 1;
                    }
                }
            }

            for (int j = 0; (unsigned)j < 6; j++) {
                ((DbgCtx *)arg0)->objs[j]->flag25 = 0;
            }

            if (!found) return;

            Obj *item = ((DbgCtx *)arg0)->list->get(((DbgCtx *)arg0)->cur);
            for (int i = 0; i < (((cnt = item->cnt2()) >= 6) ? 6 : cnt); i++) {
                Obj *o1 = item->get2(i);
                char *src = (char *)o1->vC();
                char *q = ((DbgCtx *)arg0)->sub[i].a;
                int n = 0x20;
                while ((*q++ = *src++) != 0) {
                    if (--n <= 0) {
                        q[-1] = 0;
                        break;
                    }
                }

                {
                    char *src2 = ((SeqObjPlain *)o1)->get2Plain();
                    char *q2 = ((DbgCtx *)arg0)->sub[i].b;
                    int n2 = 0x20;
                    while ((*q2++ = *src2++) != 0) {
                        if (--n2 <= 0) {
                            q2[-1] = 0;
                            break;
                        }
                    }
                }

                int t;
                t = o1->v20();
                initRecordValue(buf0, getCurrentIdentSlot((void *)t), (void *)0x20507, (void *)t, 0);
                t = o1->v20();
                initRecordValue(buf1, getCurrentIdentSlot((void *)t), (void *)0x20507, (void *)t, 1);
                t = o1->v20();
                initRecordValue(buf2, getCurrentIdentSlot((void *)t), (void *)0x20507, (void *)t, 2);

                ((DbgCtx *)arg0)->objs[i]->flag25 = 1;
                if (recordSortsBefore(buf0, buf1) != 0) {
                    if (recordSortsBefore(buf0, buf2) != 0) {
                        formatRecordEntry(buf0, ((DbgCtx *)arg0)->sub[i].c, 0x14);
                        ((DbgCtx *)arg0)->sub[i].sel = 0;
                    } else if (statValueIsSet(buf2) != 0) {
                        formatRecordEntry(buf2, ((DbgCtx *)arg0)->sub[i].c, 0x14);
                        ((DbgCtx *)arg0)->sub[i].sel = 2;
                    }
                } else if (recordSortsBefore(buf1, buf2) != 0) {
                    formatRecordEntry(buf1, ((DbgCtx *)arg0)->sub[i].c, 0x14);
                    ((DbgCtx *)arg0)->sub[i].sel = 1;
                } else if (statValueIsSet(buf2) != 0) {
                    formatRecordEntry(buf2, ((DbgCtx *)arg0)->sub[i].c, 0x14);
                    ((DbgCtx *)arg0)->sub[i].sel = 2;
                } else {
                    formatTenthsTime(((DbgCtx *)arg0)->sub[i].c, 0x14, -sTimeInvalidSentinel[0]);
                    ((DbgCtx *)arg0)->sub[i].sel = 0;
                    ((DbgCtx *)arg0)->objs[i]->flag25 = 0;
                }

                if (((DbgCtx *)arg0)->objs[i]->flag25 != 0) {
                    char *chosen = 0;
                    int sel = ((DbgCtx *)arg0)->sub[i].sel;
                    if (sel == 0) {
                        chosen = buf0;
                    } else if (sel == 1) {
                        chosen = buf1;
                    } else if (sel == 2) {
                        chosen = buf2;
                    }
                    decodeRecordEntryRef(outArr, chosen);
                    tmpArr[0] = outArr[0];
                    tmpArr[1] = outArr[1];
                    tmpArr[2] = outArr[2];
                    ((DbgCtx *)arg0)->objs[i]->set(tmpArr);
                }
            }
        }
        static int seqNextHasItem(void) {
            int off, i, n;
            n = *(int *)((char *)timesScreenCtx + 0x10) + 1;
            for (i = 0, off = 0; i < 3; i++, off += 4) {
                SeqObj *o = *(SeqObj **)((char *)timesScreenCtx + off + 4);
                if (n < o->vC()) {
                    o = *(SeqObj **)((char *)timesScreenCtx + off + 4);
                    if (o->get(n)->test() != 0) return 1;
                }
            }
            return 0;
        }
    };

    if (DbgCtx::seqNextHasItem()) {
        *(int *)((char *)timesScreenCtx + 0x10) = *(int *)((char *)timesScreenCtx + 0x10) + 1;
        DbgCtx::populate(timesScreenCtx);
        {
            int e, g;
            char *r17 = (char *)timesScreenCtx;
            int a;
            for (g = 0; g < 5; g++) {
                a = g + 1;
                for (e = 0; e < 3; e++) {
                    if (e == *(int *)(r17 + 0x144)) showActiveWindowGroup(a);
                    else hideActiveWindowGroup(a);
                    a += 0xA;
                }
                r17 += 0x58;
            }
        }
    }
    return 0;
}
#pragma cplusplus on
#pragma push
#pragma scheduling 603
/* Per-frame "times" screen tick: while the countdown at timesScreenCtx+0x10 is positive, decrement it, refill the event rows from the record lists (DbgCtx::populate) and leave only the selected time pane visible per event row. */ extern "C" int updateTimesScreenCountdown(void) {
    typedef SeqObj Obj;
    struct SeqObjPlain {
        virtual int v8();
        virtual int vC();
        virtual int v10();
        virtual int v18();
        virtual int v14();
        virtual char *get2Plain();
    };
    struct NameEntry { char name[0x38]; };
    struct NameTable {
        NameEntry *entries;
        int count;
        int find(const char *s) {
            for (int idx = 0; idx < count; idx++) {
                if (stricmp(entries[idx].name, s) == 0) {
                    return idx;
                }
            }
            return -1;
        }
    };
    struct Obj300 {
        char pad0[0x18];
        NameTable *table;
        int foundIdx;
        int field20;
        unsigned char field24;
        unsigned char flag25;
        unsigned char pad26[2];
        int field28;
        void set(const int *info) {
            field20 = info[1];
            field24 = *(unsigned char *)&info[2];
            char *key = (char *)getVehicleByIndex(info[0]);
            foundIdx = table->find(key + 0x2C);
            field28 = *(int *)(key + field20 * 4 + 0x64);
        }
    };
    struct DbgCtx {
        Obj *list;
        Obj *seq[3];
        int cur;
        void *heap;
        struct { char name[0x20]; int state; } rows[6];
        struct { char a[0x20]; char b[0x20]; char c[0x14]; int sel; } sub[6];
        Obj300 *objs[6];

        static void populate(void *arg0) {
            char buf0[0x24];
            char buf1[0x24];
            char buf2[0x24];
            int tmpArr[3];
            int outArr[3];
            int cnt;
            int found;
            char c;

            memset((char *)arg0 + 0x18, 0, 0xD8);
            memset((char *)arg0 + 0xF0, 0, 0x210);

            for (int i = 0; i < (((cnt = ((DbgCtx *)arg0)->list->vC()) >= 6) ? 6 : cnt); i++) {
                char *src = (char *)((DbgCtx *)arg0)->list->get(i)->vC();
                char *q = ((DbgCtx *)arg0)->rows[i].name;
                int temp = 0x20;
                while ((*q++ = *src++) != 0) {
                    if (--temp <= 0) {
                        q[-1] = 0;
                        break;
                    }
                }
                ((DbgCtx *)arg0)->rows[i].state = (i == ((DbgCtx *)arg0)->cur) ? 6 : 7;
            }

            found = 0;
            for (int s = 0; (int)s < 3; s++) {
                if (((DbgCtx *)arg0)->seq[s]->vC() > ((DbgCtx *)arg0)->cur) {
                    if (((DbgCtx *)arg0)->seq[s]->get(((DbgCtx *)arg0)->cur)->test() != 0) {
                        found = 1;
                    }
                }
            }

            for (int j = 0; (unsigned)j < 6; j++) {
                ((DbgCtx *)arg0)->objs[j]->flag25 = 0;
            }

            if (!found) return;

            Obj *item = ((DbgCtx *)arg0)->list->get(((DbgCtx *)arg0)->cur);
            for (int i = 0; i < (((cnt = item->cnt2()) >= 6) ? 6 : cnt); i++) {
                Obj *o1 = item->get2(i);
                char *src = (char *)o1->vC();
                char *q = ((DbgCtx *)arg0)->sub[i].a;
                int n = 0x20;
                while ((*q++ = *src++) != 0) {
                    if (--n <= 0) {
                        q[-1] = 0;
                        break;
                    }
                }

                {
                    char *src2 = ((SeqObjPlain *)o1)->get2Plain();
                    char *q2 = ((DbgCtx *)arg0)->sub[i].b;
                    int n2 = 0x20;
                    while ((*q2++ = *src2++) != 0) {
                        if (--n2 <= 0) {
                            q2[-1] = 0;
                            break;
                        }
                    }
                }

                int t;
                t = o1->v20();
                initRecordValue(buf0, getCurrentIdentSlot((void *)t), (void *)0x20507, (void *)t, 0);
                t = o1->v20();
                initRecordValue(buf1, getCurrentIdentSlot((void *)t), (void *)0x20507, (void *)t, 1);
                t = o1->v20();
                initRecordValue(buf2, getCurrentIdentSlot((void *)t), (void *)0x20507, (void *)t, 2);

                ((DbgCtx *)arg0)->objs[i]->flag25 = 1;
                if (recordSortsBefore(buf0, buf1) != 0) {
                    if (recordSortsBefore(buf0, buf2) != 0) {
                        formatRecordEntry(buf0, ((DbgCtx *)arg0)->sub[i].c, 0x14);
                        ((DbgCtx *)arg0)->sub[i].sel = 0;
                    } else if (statValueIsSet(buf2) != 0) {
                        formatRecordEntry(buf2, ((DbgCtx *)arg0)->sub[i].c, 0x14);
                        ((DbgCtx *)arg0)->sub[i].sel = 2;
                    }
                } else if (recordSortsBefore(buf1, buf2) != 0) {
                    formatRecordEntry(buf1, ((DbgCtx *)arg0)->sub[i].c, 0x14);
                    ((DbgCtx *)arg0)->sub[i].sel = 1;
                } else if (statValueIsSet(buf2) != 0) {
                    formatRecordEntry(buf2, ((DbgCtx *)arg0)->sub[i].c, 0x14);
                    ((DbgCtx *)arg0)->sub[i].sel = 2;
                } else {
                    formatTenthsTime(((DbgCtx *)arg0)->sub[i].c, 0x14, -sTimeInvalidSentinel[0]);
                    ((DbgCtx *)arg0)->sub[i].sel = 0;
                    ((DbgCtx *)arg0)->objs[i]->flag25 = 0;
                }

                if (((DbgCtx *)arg0)->objs[i]->flag25 != 0) {
                    char *chosen = 0;
                    int sel = ((DbgCtx *)arg0)->sub[i].sel;
                    if (sel == 0) {
                        chosen = buf0;
                    } else if (sel == 1) {
                        chosen = buf1;
                    } else if (sel == 2) {
                        chosen = buf2;
                    }
                    decodeRecordEntryRef(outArr, chosen);
                    tmpArr[0] = outArr[0];
                    tmpArr[1] = outArr[1];
                    tmpArr[2] = outArr[2];
                    ((DbgCtx *)arg0)->objs[i]->set(tmpArr);
                }
            }
        }
    };

    if (*(int *)((char *)timesScreenCtx + 0x10) > 0) {
        *(int *)((char *)timesScreenCtx + 0x10) -= 1;
        DbgCtx::populate(timesScreenCtx);
        {
            int e, g;
            char *r17 = (char *)timesScreenCtx;
            int a;
            for (g = 0; g < 5; g++) {
                a = g + 1;
                for (e = 0; e < 3; e++) {
                    if (e == *(int *)(r17 + 0x144)) showActiveWindowGroup(a);
                    else hideActiveWindowGroup(a);
                    a += 0xA;
                }
                r17 += 0x58;
            }
        }
    }
    return 0;
}
#pragma pop
extern int hideActiveWindowGroup(int);
extern int showActiveWindowGroup(int);
extern void *timesScreenCtx;
typedef int (*CountFn)(void *);
typedef void *(*GetFn)(void *, int);
typedef int (*TestFn)(void *);
#pragma scheduling invalid_target
#pragma cplusplus on
/* Menu callback for the "times" screen (times.lyt): refreshes which UI pane
   groups are on screen.  For every row of the event list it hides the row's
   "name" pane group unless one of the three sequence containers (DbgCtx::seq)
   still holds a usable entry for that row, and hides its "select" pane group
   unless one of them holds an in-use entry.  It then leaves visible only the
   pane holding the time variant selected for each of the five event rows. */
/* Refreshes the times screen, hiding row groups without usable sequence entries and showing only the selected time pane per event row. */ extern "C" void refreshTimesScreenPanes(void) {
#define UIHideGroup hideActiveWindowGroup
#define UIShowGroup showActiveWindowGroup
#define dbgCtx timesScreenCtx
#define SEQ_LIST_COUNT 3
#define UI_GROUP_ROW_NAME 0x10
#define UI_GROUP_ROW_SELECT 0x1A
#define UI_GROUP_EVENT_BASE 1
#define UI_GROUP_EVENT_STRIDE 10
#define EVENT_ROW_COUNT 5
#define EVENT_PANE_COUNT 3
#define EVENT_ROW_STRIDE 0x58
#define EVENT_ROW_SEL 0x144
    struct SeqList {
        virtual int v8();
        virtual int count();
        virtual void *get(int);
    };
    struct SeqEntry {
        virtual int v0();
        virtual int v4();
        virtual void *v8(int);
        virtual int vC();
        virtual int v10();
        virtual int v14();
        virtual int v18();
        virtual int inUse();
        virtual int v20();
        virtual int v24();
    };
    register int row;
    struct { int seqIndex; } loop;
    int &seqIndex = loop.seqIndex;
    struct { void *entry; } entryBox;
    void *&entry = entryBox.entry;
    register int found;
    register int seqOffset;
    int secondSeqOffset;
    row = 0;
    goto check_row;
check_row_body:
    seqIndex = 0;
    seqOffset = 0;
    do {
        if (row >= ((SeqList *)(*(void **)((char *)dbgCtx + seqOffset + 4)))->count())
            goto name_retry;
        entry = ((SeqList *)(*(void **)((char *)dbgCtx + seqOffset + 4)))->get(row);
        if (((SeqEntry *)entry)->inUse() != 0)
            goto name_found;
        if (((SeqEntry *)entry)->v24() != 0)
            goto name_retry;
    name_found:
        found = 1;
        goto name_done;
    name_retry:
        seqIndex++;
        seqOffset += 4;
    } while (seqIndex < SEQ_LIST_COUNT);
    found = 0;
name_done:
    if (found == 0)
        UIHideGroup(row + UI_GROUP_ROW_NAME);
    seqIndex = 0;
    secondSeqOffset = 0;
    do {
        if (row >= ((SeqList *)(*(void **)((char *)dbgCtx + secondSeqOffset + 4)))->count())
            goto select_retry;
        entry = ((SeqList *)(*(void **)((char *)dbgCtx + secondSeqOffset + 4)))->get(row);
        if (((SeqEntry *)entry)->inUse() == 0)
            goto select_retry;
        found = 1;
        goto select_done;
    select_retry:
        seqIndex++;
        secondSeqOffset += 4;
    } while (seqIndex < SEQ_LIST_COUNT);
    found = 0;
select_done:
    if (found == 0)
        UIHideGroup(row + UI_GROUP_ROW_SELECT);
    row++;
check_row:
    if (row < ((SeqList *)(*(void **)dbgCtx))->count())
        goto check_row_body;
    {
        register int groupId;
        register char *rowBase;
        register int pane;
        register int eventRow;
        rowBase = (char *)dbgCtx;
        eventRow = 0;
        do {
            groupId = eventRow + UI_GROUP_EVENT_BASE;
            pane = 0;
            do {
                if (pane == *(int *)(rowBase + EVENT_ROW_SEL))
                    UIShowGroup(groupId);
                else
                    UIHideGroup(groupId);
                pane++;
                groupId += UI_GROUP_EVENT_STRIDE;
            } while (pane < EVENT_PANE_COUNT);
            eventRow++;
            rowBase += EVENT_ROW_STRIDE;
        } while (eventRow < EVENT_ROW_COUNT);
    }
#undef EVENT_ROW_SEL
#undef EVENT_ROW_STRIDE
#undef EVENT_ROW_COUNT
#undef EVENT_PANE_COUNT
#undef UI_GROUP_EVENT_STRIDE
#undef UI_GROUP_EVENT_BASE
#undef UI_GROUP_ROW_SELECT
#undef UI_GROUP_ROW_NAME
#undef SEQ_LIST_COUNT
#undef dbgCtx
#undef UIShowGroup
#undef UIHideGroup
}
extern float sTimeInvalidSentinel[];
extern void *memset(void *, int, int);
extern char *getCurrentIdentSlot(void *);
extern void initRecordValue(void *, void *, void *, void *, int);
extern int recordSortsBefore(void *, void *);
extern int statValueIsSet(void *);
extern void formatRecordEntry(void *, void *, int);
extern void formatTenthsTime(void *, int, float);
extern void decodeRecordEntryRef(void *, void *);
extern void *getVehicleByIndex(int);
extern int stricmp(const char *, const char *);
extern "C" void populateTimesScreen(void *arg0)
{
    // Fill the times-screen context: copy up to 6 event names into the row list and mark the
    // selected row, then for the selected event build three candidate time strings per sub-event,
    // pick the best one and record the pick in the row's time-pick object.
    typedef SeqObj Obj;
    struct SeqObjPlain {
        virtual int v8();
        virtual int vC();
        virtual int v10();
        virtual int v18();
        virtual int v14();
        virtual char *get2Plain();
    };
    struct NameEntry { char name[0x38]; };
    struct NameTable {
        NameEntry *entries;
        int count;
        int find(const char *s) {
            for (int idx = 0; idx < count; idx++) {
                if (stricmp(entries[idx].name, s) == 0) {
                    return idx;
                }
            }
            return -1;
        }
    };
    struct Obj300 {
        char pad0[0x18];
        NameTable *table;
        int foundIdx;
        int field20;
        unsigned char field24;
        unsigned char flag25;
        unsigned char pad26[2];
        int field28;
        void set(const int *info) {
            field20 = info[1];
            field24 = *(unsigned char *)&info[2];
            char *key = (char *)getVehicleByIndex(info[0]);
            foundIdx = table->find(key + 0x2C);
            field28 = *(int *)(key + field20 * 4 + 0x64);
        }
    };
    struct DbgCtx {
        Obj *list;
        Obj *seq[3];
        int cur;
        void *heap;
        struct { char name[0x20]; int state; } rows[6];
        struct { char a[0x20]; char b[0x20]; char c[0x14]; int sel; } sub[6];
        Obj300 *objs[6];
    };
    char buf0[0x24];
    char buf1[0x24];
    char buf2[0x24];
    int tmpArr[3];
    int outArr[3];
    int cnt;
    int found;
    char c;

    memset((char *)arg0 + 0x18, 0, 0xD8);
    memset((char *)arg0 + 0xF0, 0, 0x210);

    for (int i = 0; i < (((cnt = ((DbgCtx *)arg0)->list->vC()) >= 6) ? 6 : cnt); i++) {
        char *src = (char *)((DbgCtx *)arg0)->list->get(i)->vC();
        int temp = 0x20;
        char *q = ((DbgCtx *)arg0)->rows[i].name;
        goto copyNameByte;
        do {
            if (--temp <= 0) {
                q[-1] = 0;
                break;
            }
        copyNameByte:
            c = *src++;
            *q++ = c;
        } while (c != 0);
        ((DbgCtx *)arg0)->rows[i].state = (i == ((DbgCtx *)arg0)->cur) ? 6 : 7;
    }

    found = 0;
    for (int s = 0; (int)s < 3; s++) {
        if (((DbgCtx *)arg0)->seq[s]->vC() > ((DbgCtx *)arg0)->cur) {
            if (((DbgCtx *)arg0)->seq[s]->get(((DbgCtx *)arg0)->cur)->test() != 0) {
                found = 1;
            }
        }
    }

    for (int j = 0; (unsigned)j < 6; j++) {
        ((DbgCtx *)arg0)->objs[j]->flag25 = 0;
    }

    if (!found) return;

    Obj *item = ((DbgCtx *)arg0)->list->get(((DbgCtx *)arg0)->cur);
    for (int i = 0; i < (((cnt = item->cnt2()) >= 6) ? 6 : cnt); i++) {
        Obj *o1 = item->get2(i);
        char *src = (char *)o1->vC();
        int n = 0x20;
        char *q = ((DbgCtx *)arg0)->sub[i].a;
        goto copyFirstDetailByte;
        do {
            if (--n <= 0) {
                q[-1] = 0;
                break;
            }
        copyFirstDetailByte:
            c = *src++;
            *q++ = c;
        } while (c != 0);

        src = ((SeqObjPlain *)o1)->get2Plain();
        n = 0x20;
        q = ((DbgCtx *)arg0)->sub[i].b;
        goto copySecondDetailByte;
        do {
            if (--n <= 0) {
                q[-1] = 0;
                break;
            }
        copySecondDetailByte:
            c = *src++;
            *q++ = c;
        } while (c != 0);

        int t;
        t = o1->v20();
        initRecordValue(buf0, getCurrentIdentSlot((void *)t), (void *)0x20507, (void *)t, 0);
        t = o1->v20();
        initRecordValue(buf1, getCurrentIdentSlot((void *)t), (void *)0x20507, (void *)t, 1);
        t = o1->v20();
        initRecordValue(buf2, getCurrentIdentSlot((void *)t), (void *)0x20507, (void *)t, 2);

        ((DbgCtx *)arg0)->objs[i]->flag25 = 1;
        if (recordSortsBefore(buf0, buf1) != 0) {
            if (recordSortsBefore(buf0, buf2) != 0) {
                formatRecordEntry(buf0, ((DbgCtx *)arg0)->sub[i].c, 0x14);
                ((DbgCtx *)arg0)->sub[i].sel = 0;
            } else if (statValueIsSet(buf2) != 0) {
                formatRecordEntry(buf2, ((DbgCtx *)arg0)->sub[i].c, 0x14);
                ((DbgCtx *)arg0)->sub[i].sel = 2;
            }
        } else if (recordSortsBefore(buf1, buf2) != 0) {
            formatRecordEntry(buf1, ((DbgCtx *)arg0)->sub[i].c, 0x14);
            ((DbgCtx *)arg0)->sub[i].sel = 1;
        } else if (statValueIsSet(buf2) != 0) {
            formatRecordEntry(buf2, ((DbgCtx *)arg0)->sub[i].c, 0x14);
            ((DbgCtx *)arg0)->sub[i].sel = 2;
        } else {
            formatTenthsTime(((DbgCtx *)arg0)->sub[i].c, 0x14, -sTimeInvalidSentinel[0]);
            ((DbgCtx *)arg0)->sub[i].sel = 0;
            ((DbgCtx *)arg0)->objs[i]->flag25 = 0;
        }

        if (((DbgCtx *)arg0)->objs[i]->flag25 != 0) {
            char *chosen = 0;
            int sel = ((DbgCtx *)arg0)->sub[i].sel;
            if (sel == 0) {
                chosen = buf0;
            } else if (sel == 1) {
                chosen = buf1;
            } else if (sel == 2) {
                chosen = buf2;
            }
            decodeRecordEntryRef(outArr, chosen);
            tmpArr[0] = outArr[0];
            tmpArr[1] = outArr[1];
            tmpArr[2] = outArr[2];
            ((DbgCtx *)arg0)->objs[i]->set(tmpArr);
        }
    }
}
/* Stores the car-icon manager handle (acquireCarIconManager) in a times-screen row object's +0x18 field, its car-name lookup table. */ void setTimesRowCarIconManager(void* row, int carIconManager) {
    // Store the sound sequence heap handle in the object's field at +0x18.
    *(int*)((char*)row + 0x18) = carIconManager;
}

/* Constructor for a times-screen row object: installs its vtable lbl_80345A30, clears the counters at +0x14/+0x18 and the flag at +0x25, and opens the "caricona.art" art set into +0x2C. */ void* initTimesRowObject(void* row) {
    /* Initialize this object: clear fields, install vtable lbl_80345A30, and open the resource named by lbl_80345A1C. */
    *(int*)((char*)row + 0x14) = 0;
    *(void**)row = lbl_80345A30;
    *(int*)((char*)row + 0x18) = 0;
    *((char*)row + 0x25) = 0;
    *(void**)((char*)row + 0x2C) = ArtSetGet(lbl_80345A1C);
    return row;
}

#pragma cplusplus on
struct ParamItem_8025FA18 {
    virtual char *getName();
    virtual void *v1();
    virtual void *v2();
    virtual char *getParam(const char *);
    virtual void *v4();
    virtual void *v5();
    virtual void *v6();
    virtual float getFloat(const char *);
};
struct ParamDir_8025FA18 {
    virtual void *v0();
    virtual ParamItem_8025FA18 *getAt(int);
};
#pragma cplusplus reset
extern void *operatorNew(int, const char *);
extern "C" void *operatorNewArray(int, const char *);
extern void *getValueFile(const char *);
extern void releaseValueFile(void *);
extern int RegisterTextureByName(const char *, int);
extern int strcmp(const char *, const char *);
extern char lbl_80344720[], lbl_80344730[], lbl_80344740[], lbl_80344750[], lbl_80344760[];
__declspec(section ".sdata") extern char lbl_8055C0EC[];
__declspec(section ".sdata") extern char lbl_8055C0F0[];
__declspec(section ".sdata") extern char lbl_8055C0F4[];
__declspec(section ".sdata") extern char lbl_8055C0F8[];
__declspec(section ".sdata") extern char lbl_8055C0FC[];
__declspec(section ".sdata") extern char lbl_8055C100[];
__declspec(section ".sdata") extern char lbl_8055C108[];
__declspec(section ".sdata") extern char lbl_8055C10C[];
__declspec(section ".sdata") extern char lbl_8055C114[];
extern void *gCarIconManager;
extern int gCarIconManagerRefCount;
static inline void setRecordIds_8025FA18(char *dst, int index) {
    *(int *)(dst + 0x20) = RegisterTextureByName(index ? lbl_80344750 : lbl_80344740, 0);
    *(int *)(dst + 0x24) = RegisterTextureByName(index ? lbl_80344730 : lbl_80344720, 0);
}
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Retain and lazily build the car-icon manager: on first use load caricons.val, keep the "Car" entry's chassis name (appending "_e" for the enemy variant) and register the caricons0/1(.e).tex textures with u1/v1/u2/v2 UVs, then return the cached manager. */ extern "C" void *acquireCarIconManager(void)
{
  int index;
  int count;
  void *heap;
  ParamItem_8025FA18 *entry;
  ParamDir_8025FA18 *set;
  char *dst;
  char *src;
  char c;
  int n;
  char *q;
  int *record;
  if (gCarIconManagerRefCount == 0)
  {
    heap = operatorNew(8, lbl_8055C114);
    if (heap != 0)
    {
      set = (ParamDir_8025FA18 *) getValueFile(lbl_80344760);
      *((int *) (((char *) heap) + 4)) = 0;
      *((void **) heap) = operatorNewArray(0xAF0, lbl_8055C10C);
      for (count = 0; entry = set->getAt(count); count++)
      {
        if (strcmp(entry->getName(), lbl_8055C108) == 0)
        {
          index = 0;
          do
          {
            int nn = *((int *) (((char *) heap) + 4));
            record = (0, (int *) (((char *) (*((void **) heap))) + (nn * 0x38)));
            *((int *) (((char *) heap) + 4)) = (*((int *) (((char *) heap) + 4))) + 1;
            src = entry->getParam(lbl_8055C100);
            dst = (char *) record;
            q = dst;
            n = 0x20;
            goto copy1_check;
            copy1_dec:
            if ((--n) <= 0)
            {
              q[-1] = 0;
              goto copy1_done;
            }

            copy1_check:
            c = *(src++);

            *(q++) = c;
            if (c != 0)
            {
              goto copy1_dec;
            }
            copy1_done:
            if (index != 0)
            {
              int n_loc;
              char *q_loc;
              n_loc = 0x20;
              q_loc = (char *) record;
              goto scan_check;
              scan_dec:
              n_loc--;

              q_loc++;
              scan_check:
              c = *q_loc;

              if (c != 0)
              {
                goto scan_dec;
              }
              if (n_loc > 0)
              {
                char c_a1;
                src = lbl_8055C0FC;
                goto copy2_check;
                copy2_dec:
                if ((--n_loc) <= 0)
                {
                  q_loc[-1] = 0;
                  goto copy2_done;
                }

                copy2_check:
                c_a1 = (0, *(src++));

                *(q_loc++) = c_a1;
                if (c_a1 != 0)
                {
                  goto copy2_dec;
                }
                copy2_done:
                ;

                ;
                ;
                ;
                ;
              }
            }

            record[8] = RegisterTextureByName((index) ? (lbl_80344750) : (lbl_80344740), 0);
            record[9] = RegisterTextureByName((index) ? (lbl_80344730) : (lbl_80344720), 0);
            *((float *) (((char *) record) + 0x28)) = entry->getFloat(lbl_8055C0F8);
            *((float *) (((char *) record) + 0x2C)) = entry->getFloat(lbl_8055C0F4);
            *((float *) (((char *) record) + 0x30)) = entry->getFloat(lbl_8055C0F0);
            *((float *) (((char *) record) + 0x34)) = entry->getFloat(lbl_8055C0EC);
            index++;
          }
          while (index < 2);
        }
      }

      releaseValueFile(set);
    }
    gCarIconManager = heap;
  }
  gCarIconManagerRefCount++;
  return gCarIconManager;
}
extern float lbl_80563B70;
extern float lbl_80563B74;
extern float lbl_80563B78;
extern double lbl_80563B80;
extern "C" void screenToCentered(float *, float *, int, int);
extern "C" void drawPictureScaled(int, unsigned char, int, float, float, float, float, float);
extern "C" void drawTexturedQuad(int, int, float, float, float, float, float, float, float, float);
extern float lbl_80563B70, lbl_80563B74, lbl_80563B78;
#pragma processor 750
#pragma paired_single off
extern "C" void fn_8025FC8C(const void* p, int arg1) {
    float spC, sp8, outC, out8, f29, f28, f27, f26, f25, f24;
    float tmpA, tmpB;
    unsigned int color, packed;
    int blue, green, red;
    char* item;
    if (*(unsigned char*)((char*)p + 0x25) == 0)
        return;
    screenToCentered(&spC, &sp8, *(int*)((char*)p + 4), *(int*)((char*)p + 8));
    f25 = (float)*(int*)((char*)p + 0xC);
    tmpB = 3.0f + sp8;
    f24 = (float)*(int*)((char*)p + 0x10);
    tmpA = spC - 3.0f;
    drawPictureScaled(*(int*)((char*)p + 0x2C), *(unsigned char*)((char*)p + 0x24), -1,
        tmpA, tmpB, 0.0f,
        6.0f + f25, 6.0f + f24);
    item = (char*)**(void***)((char*)p + 0x18) + *(int*)((char*)p + 0x1C) * 0x38;
    out8 = sp8;
    outC = spC;
    f26 = *(float*)(item + 0x28);
    f27 = *(float*)(item + 0x2C);
    f28 = *(float*)(item + 0x30);
    f29 = *(float*)(item + 0x34);
    color = *(unsigned int*)((char*)p + 0x28);
    drawTexturedQuad(*(int*)(item + 0x20), -1, outC, out8, f25, f24, f26, f27, f28, f29);
    blue = 65025 * (int)(unsigned char)color;
    blue = (blue / 256) / 256;
    green = 65025 * (int)(unsigned char)(color >> 8);
    green = (green / 256) / 256;
    red = 65025 * (int)(unsigned char)(color >> 16);
    red = (red / 256) / 256;
    packed = (red & 255) << 16;
    packed |= 0xFF000000;
    packed = (packed & 0xFFFF00FF) | ((green & 255) << 8);
    packed = (packed & 0xFFFFFF00) | (blue & 255);
    drawTexturedQuad(*(int*)(item + 0x24), packed,
        outC, out8, f25, f24, f26, f27, f28, f29);
}
