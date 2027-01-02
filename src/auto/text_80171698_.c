#include <types.h>
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void drawPointBillboards(void *, int, const char *);
extern char drawInterludeBanner[];
extern void freeRingAllocBlock(void *);
extern void fn_80128668(void *);
extern void unregisterPhysicsListener(void *);
extern void __dt__Q210JASDrumSet5TPercFv(void *, int);
extern char lbl_80330ED8[];
#pragma push
#pragma cplusplus on
extern "C" void *operatorNew(int, void *);
extern "C" void loadZoneEffectTextures(void *);
extern "C" void registerPhysicsStateListenerThunk(void *);
extern "C" char lbl_80330EC8[];
extern "C" char lbl_80330ED8[];
extern "C" void *createZoneEffectsManager(void) {
#pragma scheduling 603
    extern void *operatorNew(int, void *);
    extern void loadZoneEffectTextures(void *);
    extern void registerPhysicsStateListenerThunk(void *);
    extern char lbl_80330EC8[];
    extern char lbl_80330ED8[];
    struct Object {
        void *vtable;
        void *vtable2;
        void *base;
        s32 zero;
        s32 count;
    };
    volatile struct Object *obj;
    u32 start;
    u32 end;
    s32 valid;
    s32 diff;
    s32 n;
    s32 m;
    s32 flag;
    s32 check;
    s32 hi;

    obj = (volatile struct Object *)operatorNew(0xA1C, lbl_80330EC8);
    if (obj != 0) {
        obj->vtable = lbl_80330ED8;
        obj->vtable2 = lbl_80330ED8 + 0x10;
        obj->base = (char *)obj + 0x14;

        end = (u32)obj + 0xA14;
        start = (u32)obj + 0x3C;
        valid = start < end;

        obj->count = 0x40;
        obj->zero = 0;
        if (valid) {
            s32 temp;
            hi = ((diff = (s32)(end - start)) + 0x27); n = hi / 40;
            temp = n + 1;
            temp = temp;
            if (temp > 8) {
                check = 0;
                if (start <= end) {
                    flag = 1;
                    if ((diff & (s32)0x80000000) == 0 &&
                        ((diff + 0x27) & (s32)0x80000000) != 0)
                        flag = 0;
                    if (flag != 0)
                        check = 1;
                }
                if (check != 0) {
                    n = n & (s32)0x80000000;
                    flag = 1;
                    if (n == 0 && n != (temp & (s32)0x80000000))
                        flag = 0;
                    if (flag != 0)
                        loadZoneEffectTextures((char *)obj + 0xA14);
                }
            }
        }
        {
            void *p = (void *)obj;
            if (obj != 0)
                p = (char *)obj + 4;
            registerPhysicsStateListenerThunk(p);
        }
    }
    return (void *)obj;
}
#pragma pop
#pragma scheduling 603

#pragma push
#pragma use_lmw_stmw off
/* Deleting destructor for the interlude manager: unregister its listener, free each owned item's heap block, destroy the embedded JASDrumSet::TPerc, reset the item array, and free the object when shouldDelete > 0. */ void *destroyInterludeManager(void *self, int shouldDelete) {
    // Deleting destructor: install the class vtable, unregister the audio
    // listener, free owned items, destroy the embedded JASDrumSet::TPerc,
    // reset the item array, then optionally free the object itself.
    struct Local {
        void *vtable;         // at 0x0
        void *listener;       // at 0x4: registered listener handle
        unsigned char *items; // at 0x8: array of 0x28-byte owned items
        int numItems;         // at 0xC
        int itemCapacity;     // at 0x10
        char pad[0xA00];      // up to the embedded JASDrumSet::TPerc at 0xA14
    };
    struct Local *obj = (struct Local *)self;
    void *listenerHandle;
    unsigned char *item;
    int offset;
    int i;
    int zero;

    if (self != 0) {
        obj->vtable = lbl_80330ED8;
        obj->listener = lbl_80330ED8 + 0x10;
        listenerHandle = self;
        if (self != 0)
            listenerHandle = &obj->listener;
        unregisterPhysicsListener(listenerHandle);
        i = 0;
        offset = 0;
        zero = 0;
        while (i < obj->numItems) {
            item = obj->items + offset;
            freeRingAllocBlock(*(void **)(item + 0x18));
            *(void **)(item + 0x18) = (void *)zero;
            offset += 0x28;
            i++;
        }
        __dt__Q210JASDrumSet5TPercFv((char *)obj + 0xA14, -1);
        if (&obj->items != 0) {
            if (&obj->items != 0) {
                obj->items = (unsigned char *)zero;
                obj->numItems = zero;
                obj->itemCapacity = zero;
            }
        }
        if (shouldDelete > 0)
            fn_80128668(obj);
    }
    return obj;
}
#pragma pop
/* Draws interlude banners for each pending entry in the manager's item list. */ void drawInterludeBanners(char *manager) {
    int offset = 0;
    int i = 0;
    while (i < *(int *)(manager + 0xC)) {
        unsigned char *entry = *(unsigned char **)(manager + 8) + offset;
        if (entry[0x25] && !entry[0x24] && *(int *)*(void **)(entry + 0x18) > 1)
            ((void (*)(void *, void *, int, unsigned int))drawPointBillboards)(manager + 0xA14, entry, 2, (unsigned int)drawInterludeBanner);
        offset += 0x28;
        i++;
    }
}

/* Empty stub with no implementation. */
/* Trigger handler the game left empty: callEmptyHandlerCallback invokes it with the enclosing trigger structure's address (userData - 4), and there is nothing for it to do in this build. */ void noopEmptyTriggerHandler(void) {
}

extern s32 getDeitySlotCount(void);
extern s32 deitySlotGetResourceType(s32);
extern void getRegisteredObject(s32);
extern s32 isPointInsideBound(s32);
extern void applyActionSequenceState(s32, s32, s32, f32 *, f32, f32, f32);
extern f32 lbl_80561A30;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma opt_common_subs off
/* For every deity slot, fires each pending trigger whose threshold that deity clears and whose area contains it: spawns the effect at the trigger's scaled position and marks it fired. */ void firePendingTriggers(void *triggerMaster) {
    /* For every deity slot, fire each pending trigger whose threshold that deity clears: spawn its effect at the trigger's scaled position and mark it fired. */
    s32 deityCount;
    u8 *trigger;
    s32 offset;
    s32 deity;
    s32 triggerIndex;
    f32 scale;
    deityCount = getDeitySlotCount();
    scale = lbl_80561A30;
    deity = 0;
    while (deity < deityCount) {
        triggerIndex = 0;
        offset = 0;
        while (triggerIndex < *(s32 *)((u8 *)triggerMaster + 0xC)) {
            trigger = *(u8 **)((u8 *)triggerMaster + 8) + offset;
            if (trigger[0x24] == 0 && deitySlotGetResourceType(deity) >= *(s32 *)(trigger + 0x20)) {
                s32 selected = ((s32 (*)(s32))getRegisteredObject)(deity);
                if (((s32 (*)(s32, s32))isPointInsideBound)(selected, *(s32 *)(trigger + 0x18)) != 0) {
                    f32 pos[3];
                    pos[0] = *(f32 *)(trigger + 0) + *(f32 *)(trigger + 0xC);
                    pos[1] = *(f32 *)(trigger + 4) + *(f32 *)(trigger + 0x10);
                    pos[2] = *(f32 *)(trigger + 8) + *(f32 *)(trigger + 0x14);
                    pos[0] *= scale;
                    pos[1] *= scale;
                    pos[2] *= scale;
                    ((void (*)(s32, s32, s32, f32 *))applyActionSequenceState)(*(s32 *)(trigger + 0x1C), 1, 1, pos);
                    trigger[0x24] = 1;
                }
            }
            offset += 0x28;
            triggerIndex++;
        }
        deity++;
    }
}
#pragma pop
/* Clear the "already fired" flag (trigger+0x24) of every trigger in the master's
 * array so firePendingTriggers may fire them again.  The array base is at +0x8 and
 * the number of triggers in use at +0xC, each trigger being 0x28 bytes. */
void resetTriggerFiredFlags(void *triggerMaster) {
    #pragma scheduling invalid_target
    int triggerOffset;
    int triggerIndex;
    triggerIndex = 0;
    triggerOffset = 0;
    while (triggerIndex < *(int *)((char *)triggerMaster + 12)) {
        unsigned char *triggers = *(unsigned char **)((char *)triggerMaster + 8);
        triggerIndex++;
        triggers[triggerOffset + 0x24] = 0;
        triggerOffset += 0x28;
    }
}

#pragma ppc_psq_save off
#pragma push
#pragma cplusplus on
extern "C" s32 *getRaceStateBlock(void);
extern "C" void *getContestSlotEntry(s32);
extern "C" void *readNumberedIntPairs(void);
extern "C" s32 findActionSequenceByName(void);
extern "C" void invalidateIndex(void *);
extern "C" void probeGroundSurface(void *, void *);
extern "C" void Abend_Log(void *, ...);
extern "C" int strcmp(const char *, const char *);
extern char lbl_80330F18[];
extern char lbl_80330F24[];
__declspec(section ".sdata") extern char lbl_8055A280[];
__declspec(section ".sdata") extern char lbl_8055A288[];
__declspec(section ".sdata") extern char lbl_8055A290[];
__declspec(section ".sdata") extern char lbl_8055A294[];
extern f32 lbl_80561A34;
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void loadTechDemoActZones(void *master) {
    /* For every scene node named "actzone", append one 0x28-byte actzone entry to
       the tech demo master (+8 entries, +0xC count): its action sequence from
       "act_seq", its lap threshold from "lap", its should_draw flag from
       "should_draw", its "bound" triangle, and a cleared fired flag; then probe
       ground positions at the two endpoints of the triangle's longest edge.
       Finally logs how many actzones were loaded. */
    class Node {
    public:
        virtual const char *getType();
        virtual void m1();
        virtual void m2();
        virtual void setActSeqField(const char *);
        virtual void m4();
        virtual void m5();
        virtual s32 getInt(const char *, s32);
        virtual void m7();
        virtual void m8();
        virtual void m9();
        virtual char getByte(const char *, s32);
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
        virtual void loadBound(const char *);
    };
    class Mgr {
    public:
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
        virtual Node *getItem(s32);
    };
    struct Vec2 {
        f32 x;
        f32 y;
        Vec2() {}
        Vec2(f32 x_, f32 y_) : x(x_), y(y_) {}
        f32 LengthSq() const {
            return x * x + y * y;
        }
    };
    struct Poly2D {
        s32 count;
        s32 pad4;
        Vec2 pts[1];
    };
    Poly2D *bound;
    int j, k;
    char *entry;
    int slot;
    f32 *probe;
    Mgr *mgr = *(Mgr **)((char *)getContestSlotEntry(*getRaceStateBlock()) + 0x20);
    int i = 0;
    f32 probeY = lbl_80561A34;
    Node *node;
    while ((node = mgr->getItem(i)) != 0) {
        if (strcmp(node->getType(), lbl_8055A280) == 0) {
            slot = *(int *)((char *)master + 0xC);
            char *base = *(char **)((char *)master + 8);
            *(int *)((char *)master + 0xC) = slot + 1;
            entry = base + slot * 0x28;
            node->setActSeqField(lbl_8055A288);
            *(int *)(entry + 0x1C) = findActionSequenceByName();
            *(char *)(entry + 0x25) = node->getByte(lbl_80330F18, 1);
            *(int *)(entry + 0x20) = node->getInt(lbl_8055A290, 0);
            node->loadBound(lbl_8055A294);
            bound = (Poly2D *)readNumberedIntPairs();
            *(Poly2D **)(entry + 0x18) = bound;
            k = 2;
            *(char *)(entry + 0x24) = 0;
            {
                Vec2 d0(bound->pts[0].x - bound->pts[2].x, bound->pts[0].y - bound->pts[2].y);
                f32 bestLen = d0.LengthSq();
                for (int m = 0; m < 2; m++) {
                    Vec2 d1(bound->pts[m].x - bound->pts[m + 1].x, bound->pts[m].y - bound->pts[m + 1].y);
                    f32 d = d1.LengthSq();
                    if (d > bestLen) {
                        bestLen = d;
                        k = m;
                    }
                }
            }
            {
                char probeCtx[8];
                invalidateIndex(probeCtx);
                probe = (f32 *)entry;
                for (j = 0; j < 2; j++) {
                    f32 *q = (f32 *)(*(char **)(entry + 0x18) + ((k + j) % 3) * 8);
                    probe[0] = q[2];
                    probe[1] = probeY;
                    probe[2] = q[3];
                    probeGroundSurface(probeCtx, probe);
                    probe += 3;
                }
            }
        }
        i++;
    }
    Abend_Log(lbl_80330F24, *(int *)((char *)master + 0xC));
}
#pragma processor reset
#pragma pop

/* No-op stub (empty function). */
/* Empty trigger-family handler the game left as a no-op; callEmptyHandlerCallbackB forwards the enclosing trigger structure's address here (userData - 4) and nothing happens. */ void noopEmptyTriggerHandlerB(void) {
}

