#include <types.h>
#include <revolution/MTX/mtxtypes.h> /* Vec */
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* The game's two listener lists.  An object hands one of its sub-objects to
   addToDispatchList (sDispatchList) or addToSecondDispatchList (sDispatchList2) to be called later,
   and takes it back out with removeFromDispatchList / removeFromSecondDispatchList when it goes away; the
   rest of this file is the loops that walk one list and call one of every
   entry's virtual functions.  The order of the entries means nothing: removing
   an entry just moves the last one into its slot. */
typedef struct { void **items; int count; } DispatchList;

/* Scene object tags (object+0x10) of the vehicles that carry soevents -- the
   same four runVehicleSoeventInstance accepts. */
#define FOURCC_CAR  0x43415220 /* 'CAR ' */
#define FOURCC_PCAR 0x50434152 /* 'PCAR' player truck */
#define FOURCC_ACAR 0x41434152 /* 'ACAR' AI truck */
#define FOURCC_NCAR 0x4E434152 /* 'NCAR' */

/* What these walkers read of a scene object: its tag and the slot it holds in
   the per-object table.  text_801D21C0_.c describes the object as a whole. */
typedef struct VehicleObject {
    /* 0x00 */ void *vt;
    /* 0x04 */ u8 pad04[0x0C];
    /* 0x10 */ u32 fourcc;       /* FOURCC_* above */
    /* 0x14 */ u8 pad14[0x1D8];
    /* 0x1EC */ s32 recordIndex;
} VehicleObject;
#pragma push
#pragma small_data off
extern DispatchList sDispatchList2[];
__declspec(section ".data") extern DispatchList sDispatchList[];
#pragma scheduling invalid_target
/* Append a listener (called back later by this file's dispatch walkers) to the first listener list, growing its count. */
/* Append a listener to the first dispatch list (sDispatchList), growing its count; pairs with removeFromDispatchList. */ void addToDispatchList(void* listener) {
    DispatchList* list = sDispatchList;
    void** items = list->items;
    int count = list->count++;
    items[count] = listener;
}

static inline int DispatchList_Find1(void *obj) {
    DispatchList *l = sDispatchList;
    void **p = l->items;
    int i = 0;
    for (; i < l->count; i++) {
        if (*p == obj) return i;
        p++;
    }
    return -1;
}

static inline void DispatchList_RemoveAt1(int index) {
    int last;
    int c;
    DispatchList *l;
    if (index < 0) return;
    l = sDispatchList;
    c = ((volatile DispatchList *)l)->count;
    if (index >= c) return;
    last = c - 1;
    if (index != last) {
        void **items = sDispatchList[0].items;
        items[index] = items[last];
    }
    sDispatchList[0].count = sDispatchList[0].count - 1;
}

/* Take an object out of the first listener list, the counterpart of addToDispatchList:
 * find it, then let the list's last entry move into the slot it frees.  An
 * object that is not in the list is left alone. */
/* Removes an object from the first listener list (counterpart of its add function): finds it and moves the list's last entry into the freed slot; an object not in the list is left alone. */ void removeFromDispatchList(void *object) {
    int index = DispatchList_Find1(object);
    if (index == -1) return;
    DispatchList_RemoveAt1(index);
}
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Call virtual slot 0 on every listener in the first dispatch list. */
/* Call virtual slot 0 (the basic notify) on every listener in the first dispatch list, passing the notifier's object. */ extern "C" void notifyListeners(void *notifier) {
    struct Dummy {
        virtual void f0(void *);
    };
    int offset;
    int i;
    i = 0;
    offset = 0;
    while (i < sDispatchList[0].count) {
        void *listener = *(void **)((char *)sDispatchList[0].items + offset);
        ((Dummy *)listener)->f0(notifier);
        offset += 4;
        i++;
    }
}
#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw off
extern "C" void notifySolidListeners(void *solid) {
    /* Dispatch virtual slot 1 to every listener in the first dispatch list (sDispatchList). */
    struct Listener {
        virtual void f0();
        virtual void f1(void *);
    };
    int offset;
    int i;
    i = 0;
    offset = 0;
    while (i < sDispatchList[0].count) {
        void *obj = *(void **)((char *)sDispatchList[0].items + offset);
        ((Listener *)obj)->f1(solid);
        offset += 4;
        i++;
    }
}
#pragma pop
#pragma cplusplus reset
/* Notify every listener in the first listener list (sDispatchList) that a
 * truck's soevent is running: for each entry's dispatch sub-object, call the
 * virtual at slot 2 with the soevent instance, the truck's slot in the
 * per-object table and the caller's extra argument.  Only the four vehicle
 * tags that carry soevents get through; hitSoeventTrigger calls this right after
 * runVehicleSoeventInstance has run the event's class record, and only when the instance
 * has a second handler (+0x48).  The truck's position is not passed on. */
/* Call the onSoevent virtual on every listener in the first dispatch list for CAR/PCAR/ACAR/NCAR objects, passing the soevent instance, the object's record index and the caller's extra argument. */ extern "C" void notifySoeventListeners(void *instance, Vec *position, VehicleObject *object,
                            void *extra) {
    struct Listener {
        virtual void f0();
        virtual void f1();
        virtual void onSoevent(void *, int, void *);
    };
    u32 fourcc = object->fourcc;
    int isVehicle = 0;
    if (fourcc == FOURCC_CAR || fourcc == FOURCC_PCAR ||
        fourcc == FOURCC_ACAR || fourcc == FOURCC_NCAR) {
        isVehicle = 1;
    }
    if (isVehicle != 0) {
        int offset;
        int recordIndex;
        int listenerIndex;
        recordIndex = object->recordIndex;
        listenerIndex = 0;
        offset = 0;
        while (listenerIndex < sDispatchList[0].count) {
            void *listener = *(void **)((char *)sDispatchList[0].items + offset);
            ((Listener *)listener)->onSoevent(instance, recordIndex, extra);
            offset += 4;
            listenerIndex++;
        }
    }
}
#pragma cplusplus reset
static inline int DispatchList_Find2(void *obj) {
    DispatchList *l = sDispatchList2;
    void **p = l->items;
    int n = *(volatile int *)&l->count;
    int i = 0;
    for (; i < n; i++) {
        if (*p == obj) return i;
        p++;
    }
    return -1;
}

static inline void DispatchList_RemoveAt2(int index) {
    DispatchList *l;
    int last;
    if (index < 0) return;
    l = sDispatchList2;
    if (index >= l->count) return;
    last = l->count - 1;
    if (index != last) {
        void **items = sDispatchList2[0].items;
        items[index] = items[last];
    }
    sDispatchList2[0].count = sDispatchList2[0].count - 1;
}

#pragma scheduling invalid_target
/* Register a dispatch sub-object by appending it to the second listener list
 * (sDispatchList2); removeFromSecondDispatchList removes it again. */
/* Append a listener to the second dispatch list (sDispatchList2), growing its count; pairs with removeFromSecondDispatchList. */ void addToSecondDispatchList(s32 listener) {
    DispatchList* list = sDispatchList2;
    s32* items = (s32*)list->items;
    int count = list->count++;
    items[count] = listener;
}

/* Take one listener out of the second listener list (sDispatchList2), the
 * counterpart of addToSecondDispatchList, which appends to it.  Objects register the
 * dispatch sub-object inside them (their +4, +0xC, +0x23C, ...) here so the
 * walkers further down this file can call one of its virtual functions for
 * every listener, and unregister it as they are destroyed: find it, then let
 * the list's last entry move into the slot it frees.  A sub-object that is
 * not in the list is left alone. */
/* Removes a listener sub-object from the second listener list (counterpart of its add function): finds it and moves the list's last entry into the freed slot; a sub-object not in the list is left alone. */ void removeFromSecondDispatchList(void *listener) {
    int index = DispatchList_Find2(listener);
    if (index == -1) return;
    DispatchList_RemoveAt2(index);
}

#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw off
/* Notify every listener in the second listener list (sDispatchList2): call the first
   virtual function of each entry's dispatch sub-object, with the notifier's own
   sub-object as its argument.  notifySolidListenersList2, notifySoeventListenersList2 and notifyEventListenersList2 walk the
   same list for the three virtual functions after this one. */
/* Call virtual slot 0 (the basic notify) of every listener in the second dispatch list (sDispatchList2) with the notifier's dispatch sub-object; the list's other walkers use slots 1-3. */ extern "C" void notifySecondDispatchListeners(void *notifier) {
    struct Listener {
        virtual void notify(void *);
    };
    int offset;
    int i;
    i = 0;
    offset = 0;
    while (i < sDispatchList2[0].count) {
        void *listener = *(void **)((char *)sDispatchList2[0].items + offset);
        ((Listener *)listener)->notify(notifier);
        offset += 4;
        i++;
    }
}
#pragma pop
#pragma cplusplus reset

#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw off
/* Notify every listener in the second listener list (sDispatchList2): call virtual
 * slot 1 of each entry's dispatch sub-object with the notifier's sub-object. */
/* Call virtual slot 1 (the solid/contact notify) of every listener in the second dispatch list (sDispatchList2) with the notifier's dispatch sub-object. */ extern "C" void notifySolidListenersList2(void *notifier) {
    struct Listener {
        virtual void f0();
        virtual void notify(void *);
    };
    int offset;
    int i;
    i = 0;
    offset = 0;
    while (i < sDispatchList2[0].count) {
        void *listener = *(void **)((char *)sDispatchList2[0].items + offset);
        ((Listener *)listener)->notify(notifier);
        offset += 4;
        i++;
    }
}
#pragma pop
#pragma cplusplus reset

#pragma cplusplus on
/* Notify every listener in the second listener list (sDispatchList2): call virtual
 * slot 2 of each entry's dispatch sub-object with the notifier's own sub-object
 * and the vehicle's slot in the per-object table.  postObstacleEventForVehicle does this for a
 * truck whose scene-object tag is one of the four soevent vehicles, passing its
 * own +0x23C sub-object and the object's record index (+0x1EC).  This is the
 * third of the four walkers of this list -- notifySecondDispatchListeners, notifySolidListenersList2, this one
 * and notifyEventListenersList2 run virtual slots 0, 1, 2 and 3 of every entry. */
/* Call virtual slot 2 (onEvent) of every listener in sDispatchList2 with the notifier's sub-object and the event data. */ extern "C" void notifySoeventListenersList2(void *notifier, void *eventData) {
    struct Listener {
        virtual void f0();
        virtual void f1();
        virtual void onEvent(void *, void *);
    };
    int offset;
    int i;
    i = 0;
    offset = 0;
    while (i < sDispatchList2[0].count) {
        void *listener = *(void **)((char *)sDispatchList2[0].items + offset);
        ((Listener *)listener)->onEvent(notifier, eventData);
        offset += 4;
        i++;
    }
}
#pragma cplusplus on
/* Notify every listener in the second listener list (sDispatchList2): call virtual
 * slot 3 on each entry's dispatch sub-object with the notifier and event data. */
/* Call virtual slot 3 (notifyEvent) of every entry in sDispatchList2 with the notifier and event data. */ extern "C" void notifyEventListenersList2(void *notifier, void *eventData) {
    struct Listener {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void notifyEvent(void *, void *);
    };
    int offset;
    int i;
    i = 0;
    offset = 0;
    while (i < sDispatchList2[0].count) {
        void *listener = *(void **)((char *)sDispatchList2[0].items + offset);
        ((Listener *)listener)->notifyEvent(notifier, eventData);
        offset += 4;
        i++;
    }
}
#pragma cplusplus reset
