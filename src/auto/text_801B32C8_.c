// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <stddef.h>

#pragma cplusplus on
struct VTable_801B3C98 {
    virtual void destroy(s32);
};
#pragma push
#pragma scheduling invalid_target
extern "C" static inline void destroyOwnedChild(void *p) {
    ((VTable_801B3C98 *)p)->destroy(1);
}
#pragma pop
#pragma cplusplus reset

extern f32 sCurrentGameTime;
extern f32 lbl_80562630;
extern f32 lbl_80562650;
extern const s32 sSoundTable[39];
extern void freeNewArrayBlock(s32);
extern void fn_80128668(void*);
extern void __array_delete(void*, void*, s32, s32);
extern void* destroyCollisionSoundSlot(void*, s32);
extern s32 createSound3D();
extern s32 sCollisionSoundSlotVTable[3];
extern f32 lbl_80562624;
extern void fn_8002F53C(void*, void*, void*, s32, s32);
extern void buildSoundPools(void*);
extern void fn_801B4204(void*);
extern void uninstallReplayEventHandler(void*);
extern s32 handleReplayCollisionEvent(void*);
extern void initCollisionSoundSlot(void*);
extern void* destroyCollisionSoundManager(void*, s32);
extern void initSoundSlotPool(void*);
extern s32 collisionSoundManager;
extern u8 sCollisionSoundManTypeName[];
extern s32 operatorNew(s32, void*);
extern s32 registerReplayEventHandler(s32, void*);
extern s32 handleReplayCollisionEvent(void*);
void* initCollisionManager(void*);
extern void* memset(void*, s32, u32);
extern u8 gLastCollisionSoundFrame[0x20];

typedef struct Row801B4570 { s32 key; f32 value; } Row801B4570;
typedef struct Cursor801B4570 { Row801B4570 *rows; s32 count; s32 index; } Cursor801B4570;
typedef struct V3_801B34DC { f32 x, y, z; } V3_801B34DC;
typedef struct Ev38_801B34DC { V3_801B34DC a, b, c, d; s32 id; s32 kind; } Ev38_801B34DC;
typedef struct Ev14_801B34DC { s32 id; V3_801B34DC p; f32 w; } Ev14_801B34DC;
typedef struct Ev20_801B34DC { V3_801B34DC p; V3_801B34DC q; s16 s; s32 id; } Ev20_801B34DC;
typedef struct Ev30_801B34DC { V3_801B34DC p; V3_801B34DC q; V3_801B34DC r; f32 dot; s32 id; s32 kind; } Ev30_801B34DC;
extern f32 PSVECDotProduct(void *, void *);
extern f32 PSVECMag(void *);
extern s32 gFrameCount;
extern void velocityAtPoint(void *, void *, void *);
extern void appendEventRecord(s32, void *, s32);
extern void noopEventRecordAppend(s32, void *, s32);
extern void forwardContactToArenaMaster(void *, void *, void *, void *);
extern void dispatchEntityContact(void *, void *, void *, void *);
extern f32 lbl_80562620, lbl_80562628, lbl_8056262C, lbl_80562634, lbl_80562638, lbl_8056263C, lbl_80562640, lbl_80562644, lbl_80562648;
#pragma pack(push, 1)
typedef struct Cp38_801B34DC { f64 d0; s32 w0; f64 d1; s32 w1; f64 d2; s32 w2; f64 d3; s32 w3; s32 w4; s32 w5; } Cp38_801B34DC;
#pragma pack(pop)
extern void* getCarObjectFromContainer(void*);
extern s32 fn_801B32C8(void*, s32);
extern s32 isSoundSlotRecentlyPlayed(void*, u32, u32);
extern void fn_801B3E24(void *, void *, void *, s32, s32, f32);

typedef struct SoundPoolEntry { s32 a; s32 group; f32 c; } SoundPoolEntry;
typedef struct SoundPoolGroup { SoundPoolEntry* p; s32 n; s32 z; } SoundPoolGroup;

/* One of the 16 sound slots the manager at collisionSoundManager keeps at +0x2FC (its ring
   index is at +0x5BC).  initSoundSlotPool builds the slot's Sound3D on the two vectors
   and fn_801B3E24 fills in what it is playing: the object, that object's pair key
   and the game time it was started at (lbl_80562650 = never). */
typedef struct SoundSlot801B3DC0 {
    void*          vtable;      /* 0x00 */
    V3_801B34DC    pos;         /* 0x04: where its sound plays (live, the Sound3D points here) */
    V3_801B34DC    vel;         /* 0x10: the sound's second vector, kept at zero */
    s32            sound;       /* 0x1C: the Sound3D built on those two vectors */
    u32            object;      /* 0x20: object the sound was last played for */
    u32            key;         /* 0x24: that object's pair key */
    f32            time;        /* 0x28: game time (sCurrentGameTime) it was played at */
} SoundSlot801B3DC0;            /* 0x2C */

void resetCollisionSoundHistory(void*);
void resetCollisionSoundRecord(void*);

typedef void (*Dtor1Arg)(void*, s32);

static void callPrevDtor(void* p) {
    Dtor1Arg fn = ((Dtor1Arg*)*(void***)p)[2];
    fn(p, 1);
}

typedef struct Unk801B3BD4 {
    Dtor1Arg unk_0x0[3];
    s32 unk_0xC[4];
    void* unk_0x1C;
} Unk801B3BD4;

/* Replay collision-event payload (0x38 bytes): twelve raw float words
   (four V3s, see Ev38_801B34DC) followed by the object id and kind. */
typedef struct CollisionEventPayload {
    s32 w00;
    s32 w04;
    s32 w08;
    s32 w0C;
    s32 w10;
    s32 w14;
    s32 w18;
    s32 w1C;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
    s32 id;
    s32 kind;
} CollisionEventPayload;

#pragma scheduling invalid_target
#pragma dont_inline on
s32 fn_801B32C8(void *arg0, s32 arg1)
{
  s32 vals[2];
  s32 first = ((((((((((*((s32 *) (((char *) arg0) + 0x20))) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu;
  s32 result = 0;
  *((volatile s32 *) (&vals[0])) = first;
  *((volatile s32 *) (&vals[1])) = arg1;
  {
    s32 idx = (first == 0x6D) ? (0) : ((arg1 == 0x6D) ? (1) : (-1));
    if (idx != (-1))
    {
      switch (vals[!idx])
      {
        case 0x6E:

        case 1:
          result = 1;
          break;

        default:
          break;

      }

    }
  }
  return result;
}
#pragma scheduling on
#pragma dont_inline on
/* Returns the inner object if it carries a known vehicle/archive tag (CAR / PCAR / ACAR / NCAR), else NULL. */
/* Return the container's inner object (+4) if its magic at +0x10 is a car-archive tag ('CAR '/'PCAR'/'ACAR'/'NCAR'), else NULL. */ void *getCarObjectFromContainer(void *container) {
    s32 *object = *(s32 **)((char *)container + 4);
    if (object != NULL) {
        s32 found = 0;
        s32 tag = object[4];
        if ((u32)(tag - 0x43410000) == 0x5220 ||
            (u32)(tag - 0x50430000) == 0x4152 ||
            (u32)(tag - 0x41430000) == 0x4152 ||
            (u32)(tag - 0x4E430000) == 0x4152) {
            found = 1;
        }
        if (found != 0) {
            return object;
        }
    }
    return NULL;
}
#pragma dont_inline off

int getCollisionEventPayloadSize(void) {
    /* Fixed replay-event payload size (0x14 bytes) reported by this event's handler. */
    return 0x14;
}

#pragma use_lmw_stmw off
/* Replay command handler for opcode 0xF: copy the recorded collision-event
   payload into a local buffer, re-append it to the event log as event type 1,
   and return the number of payload bytes consumed. */
s32 handleReplayCollisionEvent(void *payload) {
    CollisionEventPayload event;
    s32 kind, id, w2C, w28, w24, w20, w1C, w18, w14, w10, w0C, w08, w04, w00;
    w00 = *(volatile s32 *)((char *)payload + 0x00);
    w04 = *(volatile s32 *)((char *)payload + 0x04);
    w08 = *(volatile s32 *)((char *)payload + 0x08);
    w0C = *(volatile s32 *)((char *)payload + 0x0C);
    w10 = *(volatile s32 *)((char *)payload + 0x10);
    w14 = *(volatile s32 *)((char *)payload + 0x14);
    w18 = *(volatile s32 *)((char *)payload + 0x18);
    w1C = *(volatile s32 *)((char *)payload + 0x1C);
    w20 = *(volatile s32 *)((char *)payload + 0x20);
    w24 = *(volatile s32 *)((char *)payload + 0x24);
    w28 = *(volatile s32 *)((char *)payload + 0x28);
    w2C = *(volatile s32 *)((char *)payload + 0x2C);
    id = *(volatile s32 *)((char *)payload + 0x30);
    kind = *(volatile s32 *)((char *)payload + 0x34);
    event.w00 = w00; event.w04 = w04; event.w08 = w08; event.w0C = w0C;
    event.w10 = w10; event.w14 = w14; event.w18 = w18; event.w1C = w1C;
    event.w20 = w20; event.w24 = w24; event.w28 = w28; event.w2C = w2C;
    event.id = id; event.kind = kind;
    appendEventRecord(1, &event, 0x38);
    return 0x38;
}
#pragma push
#pragma scheduling invalid_target
/* Allocate and initialize the global collision-sound manager, then register the replay handlers for collision events (1) and replay collision re-appends (0xF). */ void initCollisionSoundManager(void) {
    void *manager = (void *)operatorNew(0x5C0, &sCollisionSoundManTypeName);
    if (manager != 0) {
        manager = initCollisionManager(manager);
    }
    *(void **)&collisionSoundManager = manager;
    registerReplayEventHandler(1, getCollisionEventPayloadSize);
    registerReplayEventHandler(0xF, handleReplayCollisionEvent);
}
#pragma pop
/* Reset all collision-sound history when the game state is restarted.
   collisionSoundManager is the global collision-sound manager; resetCollisionSoundRecord clears its
   16 per-pair sound records (played object / key / time). gLastCollisionSoundFrame is the
   8-entry table of last-play times by sound id, zeroed so a sound can retrigger. */
/* On game restart, reset the collision-sound manager's per-pair records and zero the last-play frame table. */ void resetAllCollisionSounds(void) {
    resetCollisionSoundRecord((void*)collisionSoundManager);
    memset(gLastCollisionSoundFrame, 0, 0x20);
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_801B34DC(void *arg0, void *arg1, V3_801B34DC *pos, const V3_801B34DC *arg3, const V3_801B34DC *arg4, s32 arg5)
{
  Ev38_801B34DC ev;
  Cp38_801B34DC cp1;
  Cp38_801B34DC cp2;
  Ev30_801B34DC e30;
  Ev20_801B34DC e20;
  Ev14_801B34DC e14;
  V3_801B34DC a;
  V3_801B34DC b;
  V3_801B34DC p1;
  V3_801B34DC diff;
  V3_801B34DC p2;
  V3_801B34DC sc;
  V3_801B34DC t;
  Cp38_801B34DC *s = (Cp38_801B34DC *) (&ev);
  f32 d;
  f32 f;
  void *r31;
  void *r26;
  s32 in;
  s32 ok;
  a = *arg3;
  b = *arg4;
  if ((*((s32 *) (((u8 *) arg0) + 4))) == 0)
  {
    void *sw = arg0;
    arg0 = arg1;
    a.x *= lbl_80562620;
    a.y *= lbl_80562620;
    a.z *= lbl_80562620;
    b.x *= lbl_80562620;
    b.y *= lbl_80562620;
    b.z *= lbl_80562620;
    arg1 = sw;
    if ((sw != 0) != 0)
    {
      arg5 = *((s32 *) (((u8 *) sw) + 0x20));
    }
  }
  velocityAtPoint(*((void **) (((u8 *) arg0) + 4)), &p1, pos);
  if ((arg1 != 0) && ((*((void **) (((u8 *) arg1) + 4))) != 0))
  {
    velocityAtPoint(*((void **) (((u8 *) arg1) + 4)), &p2, pos);
  }
  else
  {
    p2.x = lbl_80562624;
    p2.y = lbl_80562624;
    p2.z = lbl_80562624;
  }
  diff.x = p1.x - p2.x;
  diff.y = p1.y - p2.y;
  diff.z = p1.z - p2.z;
  d = PSVECDotProduct(&b, &a);
  {
    u32 kindIndex = ((u32) arg5) - 0x6B;
    ok = 1;
    in = 0;
    if ((kindIndex <= 3) && (((1U << kindIndex) & 0xD) != 0))
    {
      in = 1;
    }
    if ((in == 0) && (arg5 >= 8))
    {
      ok = 0;
    }
  }
  r31 = getCarObjectFromContainer(arg0);
  if ((((r31 != 0) && (ok != 0)) && ((d * d) > lbl_80562628)) && (PSVECDotProduct(&diff, &diff) > lbl_8056262C))
  {
    if (arg1 != 0)
    {
      r26 = getCarObjectFromContainer(arg1);
    }
    else
    {
      r26 = 0;
    }
    {
      f32 bz;
      f32 by;
      f32 bx;
      f32 pz;
      f32 px;
      f32 az;
      f32 ay;
      f32 secondY;
      f32 ax;
      f32 py;
      f32 secondZ;
      f32 firstX;
      f32 secondX;
      f32 firstY;
      f32 combinedZ;
      f32 combinedY;
      f32 combinedX;
      f32 firstZ;
      f32 scale;
      {
        f32 first = p1.x;
        scale = lbl_80562630;
        firstX = first * scale;
      }
      firstZ = p1.z * scale;
      firstY = p1.y * scale;
      secondZ = p2.z * scale;
      secondY = p2.y * scale;
      secondX = p2.x * scale;
      combinedX = firstX + secondX;
      ;
      combinedZ = firstZ + secondZ;
      ax = a.x;
      px = pos->x;
      pz = pos->z;
      ay = a.y;
      az = a.z;
      by = b.y;
      py = pos->y;
      bz = b.z;
      bx = b.x;
      ev.a.x = combinedX;
      ev.a.z = combinedZ;
      ev.a.y = firstY + secondY;
      ev.c.x = ax;
      ev.c.y = ay;
      ev.c.z = az;
      ev.b.x = px;
      ev.b.z = pz;
      ev.d.x = bx;
      ev.d.y = by;
      ev.d.z = bz;
      ev.b.y = py;
    }
    ev.kind = arg5;
    ev.id = *((s32 *) (((u8 *) r31) + 0x1EC));
    appendEventRecord(1, (0, &ev), 0x38);
    cp1.d0 = s->d0;
    cp1.w0 = s->w0;
    cp1.d1 = s->d1;
    cp1.w1 = s->w1;
    cp1.d2 = s->d2;
    cp1.w2 = s->w2;
    cp1.d3 = s->d3;
    cp1.w3 = s->w3;
    cp1.w4 = s->w4;
    cp1.w5 = s->w5;
    noopEventRecordAppend(0xF, &cp1, 0x38);
    if (r26 != 0)
    {
      ev.a.x *= lbl_80562620;
      ev.a.y *= lbl_80562620;
      ev.a.z *= lbl_80562620;
      ev.id = *((s32 *) (((u8 *) r26) + 0x1EC));
      appendEventRecord(1, (0, &ev), 0x38);
      cp2.d0 = s->d0;
      cp2.w0 = s->w0;
      cp2.d1 = s->d1;
      cp2.w1 = s->w1;
      cp2.d2 = s->d2;
      cp2.w2 = s->w2;
      cp2.d3 = s->d3;
      cp2.w3 = s->w3;
      cp2.w4 = s->w4;
      cp2.w5 = s->w5;
      noopEventRecordAppend(0xF, &cp2, 0x38);
    }
  }
  if ((PSVECDotProduct(&p1, &p1) > lbl_80562634) && (fn_801B32C8(arg0, arg5) != 0))
  {
    f32 z;
    f32 y;
    f32 x;
    f32 pz;
    f32 py;
    f32 px;
    px = pos->x;
    py = pos->y;
    pz = pos->z;
    x = p1.x;
    y = p1.y;
    z = p1.z;
    e20.q.x = px;
    e20.q.y = py;
    e20.q.z = pz;
    e20.p.x = x;
    e20.p.y = y;
    e20.p.z = z;
    e20.s = *((s16 *) ((*((u8 **) (((u8 *) arg0) + 4))) + 0x6C));
    e20.id = (r31 != 0) ? (*((s32 *) (((u8 *) r31) + 0x1EC))) : (-1);
    appendEventRecord(0, &e20, 0x20);
  }
  if (((r31 != 0) && (arg5 < 8)) && (((s32 *) gLastCollisionSoundFrame)[*((s32 *) (((u8 *) r31) + 0x1EC))] < gFrameCount))
  {
    f32 bz;
    f32 by;
    f32 bx;
    f32 z;
    f32 y;
    f32 x;
    f32 pz;
    f32 py;
    f32 px;
    px = pos->x;
    py = pos->y;
    pz = pos->z;
    x = p1.x;
    y = p1.y;
    z = p1.z;
    bx = b.x;
    by = b.y;
    bz = b.z;
    e30.p.x = px;
    e30.p.y = py;
    e30.p.z = pz;
    e30.q.x = x;
    e30.q.y = y;
    e30.q.z = z;
    e30.r.x = bx;
    e30.r.y = by;
    e30.r.z = bz;
    e30.dot = d;
    e30.id = *((s32 *) (((u8 *) r31) + 0x1EC));
    e30.kind = arg5;
    appendEventRecord(5, &e30, 0x30);
    ((s32 *) gLastCollisionSoundFrame)[*((s32 *) (((u8 *) r31) + 0x1EC))] = gFrameCount;
  }
  if ((r31 != (s->w4 * 0)) && (arg5 == 0x6D))
  {
    r26 = getCarObjectFromContainer(arg1);
    forwardContactToArenaMaster(r31, r26, pos, &a);
    dispatchEntityContact(r31, r26, pos, &a);
  }
  if (arg5 == 0x6E)
  {
    sc.x = a.x * lbl_80562638;
    sc.y = a.y * lbl_80562638;
    sc.z = a.z * lbl_80562638;
  }
  else
  {
    sc.x = a.x;
    sc.y = a.y;
    sc.z = a.z;
  }
  if ((isSoundSlotRecentlyPlayed((void *) collisionSoundManager, (u32) arg0, (u32) arg1) == 0) && ((((u32) (PSVECDotProduct(&sc, &sc) > lbl_8056263C)) & 1U) != 0))
  {
    f32 mag = PSVECMag(&sc);
    f32 limit = lbl_80562640;
    f32 clamped = (limit < mag) ? (limit) : (mag);
    f = lbl_80562644 + (lbl_80562648 * (clamped / lbl_80562640));
    e14.p = (*((volatile V3_801B34DC *) (&t)) = *pos);
    e14.w = f;
    e14.id = 0x4D2;
    noopEventRecordAppend(1, &e14, 0x14);
    fn_801B3E24((void *) collisionSoundManager, pos, arg0, (s32) arg1, arg5, f);
  }
}
#pragma pop
/* No operation. */
/* No-op collision contact hook; caller passes (owner, hit point, point vector) but this build ignores them. */ void noopCollisionContactHook(void) {

}

/* Shut down the collision-sound subsystem: unregister its two replay event handlers, destroy the global collision-sound manager, and clear the global pointer. */ void shutdownCollisionSound(void) {
    /* Shut down this subsystem: unregister handlers getCollisionEventPayloadSize/handleReplayCollisionEvent, destroy the
       global object at collisionSoundManager, and clear the global pointer. */
    uninstallReplayEventHandler(getCollisionEventPayloadSize);
    uninstallReplayEventHandler(handleReplayCollisionEvent);
    destroyCollisionSoundManager((void*)collisionSoundManager, 1);
    collisionSoundManager = 0;
}

#pragma scheduling invalid_target
/* Initialize this object, including the pool at offset 0x2FC and its subsystems. */
/* Initialize the collision manager: build the collision-sound slot pool at +0x2FC, the sound pools, the collision-pair nodes and tree, and the 3D sound slots. */ void *initCollisionManager(void *self) {
    fn_8002F53C((u8 *)self + 0x2FC, initCollisionSoundSlot, destroyCollisionSoundSlot, 0x2C, 0x10);
    buildSoundPools(self);
    fn_801B4204(self);
    initSoundSlotPool(self);
    return self;
}
#pragma scheduling reset
/* Destroys a collision-sound pool slot: reinstalls its vtable, destroys the owned child at
   offset 0x1C through the child's vtable, and frees the slot (operator delete) when shouldFree > 0. */
void* destroyCollisionSoundSlot(void* obj, s32 shouldFree) {
    if (obj != NULL) {
        if (obj != NULL) {
            void* ownedChild = *(void**)((u8*)obj + 0x1C);
            *(void**)obj = (void*)&sCollisionSoundSlotVTable;
            if (ownedChild != NULL) {
                if (ownedChild != NULL)
                    destroyOwnedChild(ownedChild);
                *(void**)((u8*)obj + 0x1C) = NULL;
            }
        }
        if (shouldFree > 0)
            fn_80128668(obj); /* C++ operator delete; rename is blocked (see notes) */
    }
    return obj;
}

/* Construct a collision sound slot: install its vtable, zero the six floats at +4..+0x18, clear the owned child at +0x1C. */ void initCollisionSoundSlot(void* slot) {
    /* Construct a pool element: install the vtable (sCollisionSoundSlotVTable), zero the six floats at +4..+0x18, and clear the owned child at +0x1C. */
    u8* bytes = (u8*)slot;
    f32 zero = lbl_80562624;
    s32 offset;

    *(void**)bytes = (void*)&sCollisionSoundSlotVTable;
    for (offset = 4; offset < 0x1C; offset += 4) {
        *(f32*)(bytes + offset) = zero;
    }
    *(s32*)(bytes + 0x1C) = 0;
}

typedef void (*Vfn2)(void*, s32);
#pragma scheduling invalid_target
#pragma cplusplus on
/* Deleting destructor of the collision-sound slot (sCollisionSoundSlotVTable slot +0x8): install the vtable, destroy the Sound3D at +0x1C through its vtable, and free the slot when shouldDelete > 0. */ extern "C" void *deleteCollisionSoundSlot(void *slot, s32 shouldDelete) {
    /* Destructor-like cleanup: install vtable, destroy owned object at +0x1C, and
       optionally free the object when shouldDelete > 0. */
    if (slot != NULL) {
        void *ownedChild = *(void **)((u8 *)slot + 0x1C);
        *(void **)slot = (void *)&sCollisionSoundSlotVTable;
        if (ownedChild != NULL) {
            if (ownedChild != NULL)
                ((VTable_801B3C98 *)ownedChild)->destroy(1);
            *(void **)((u8 *)slot + 0x1C) = NULL;
        }
        if (shouldDelete > 0)
            fn_80128668(slot);
    }
    return slot;
}
#pragma cplusplus reset
#pragma scheduling on
/* Deleting destructor of the global collision-sound manager (collisionSoundManager): free the
   six sound-pool arrays it grouped the sound table into, destroy its 16 recent-collision
   sound slots at +0x2FC, then free the manager itself when deleteFlag > 0. */
void* destroyCollisionSoundManager(void* obj, s32 deleteFlag) {
    if (obj != NULL) {
        s32* poolSlot = (s32*)obj;
        s32 i;

        for (i = 0; i < 6; i++) {
            freeNewArrayBlock(*poolSlot);
            poolSlot += 3;
        }
        __array_delete((u8*)obj + 0x2FC, (void*)destroyCollisionSoundSlot, 0x2C, 0x10);
        if (deleteFlag > 0) {
            fn_80128668(obj);
        }
    }
    return obj;
}
#pragma scheduling reset
/* Reset this collision manager's sound history by clearing its 16 recent-collision records. */ void resetCollisionSoundRecord(void* collisionManager) {
    /* Reset this manager's collision-sound history by clearing its 16 recent-collision records. */
    resetCollisionSoundHistory(collisionManager);
}

/* isSoundSlotRecentlyPlayed: TRUE if one of the manager's 16 sound slots is already
   playing for (object, key) - that is, holds that pair and was started less than
   half a second (lbl_80562630) ago, sCurrentGameTime being the running game time.
   The impact handler uses this to keep one collision from retriggering its
   sound every frame. */
/* TRUE if one of the manager's 16 sound slots is already playing for (object, key) within the last half second, so the impact handler does not retrigger the sound every frame. */ s32 isSoundSlotRecentlyPlayed(void* owner, u32 object, u32 key) {
    SoundSlot801B3DC0* slot = (SoundSlot801B3DC0*)((u8*)owner + 0x2FC);
    s32 found = 0;
    s32 i = 0;

    while (found == 0 && i < 0x10) {
        found = 0;
        if (slot->object == object && slot->key == key
            && slot->time > sCurrentGameTime - lbl_80562630) {
            found = 1;
        }
        slot++;
        i++;
    }
    return found;
}

extern void* pickCollisionRow(void*, u32);
extern f32 lbl_8056264C;
#pragma push
#pragma processor 750
#pragma cplusplus on
extern "C" void fn_801B3E24(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, f32 farg0) {
    class Item {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual s32 compare(s32);
        virtual void f4();
        virtual void f5();
        virtual void reset();
        virtual s32 getMode();
    };
    s32 first = *(s32 *)((u8 *)arg2 + 0x20);
    u32 packed;
    void *selected;
    void *row;
    s32 selectedKey;
    void *item;
    Item *object;
    f32 z;
    f32 y;
    f32 x;
    f32 zero;
    f32 maximum;
    f32 product;
    s32 index;
    volatile f32 unused[3];

    if (first < 0 || arg4 < 0) {
        packed = 0xFFFFFFFF;
    } else if (first < arg4) {
        packed = ((u32)first << 16) | ((u32)arg4 & 0xFFFF);
    } else {
        packed = ((u32)arg4 << 16) | ((u32)first & 0xFFFF);
    }
    selected = pickCollisionRow(arg0, packed);
    selectedKey = *(s32 *)selected;
    index = *(s32 *)((u8 *)arg0 + 0x5BC);
    row = (u8 *)arg0 + index * 0x2C;
    item = *(void **)((u8 *)row + 0x318);
    object = *(Item **)((u8 *)item + 0xC);
    if (object->getMode() != 3)
        object->reset();
    if (object->compare(selectedKey) != 0) {
        *(volatile void **)((u8 *)row + 0x31C) = arg2;
        maximum = lbl_8056264C;
        *(volatile s32 *)((u8 *)row + 0x320) = arg3;
        *(volatile f32 *)((u8 *)row + 0x324) = sCurrentGameTime;
        product = farg0 * *(f32 *)((u8 *)selected + 4);
        maximum = (maximum < product) ? maximum : product;
        zero = lbl_80562624;
        x = *(f32 *)arg1;
        *(volatile f32 *)((u8 *)row + 0x30C) = zero;
        y = *(f32 *)((u8 *)arg1 + 4);
        *(volatile f32 *)((u8 *)row + 0x310) = zero;
        z = *(f32 *)((u8 *)arg1 + 8);
        *(volatile f32 *)((u8 *)row + 0x314) = zero;
        *(f32 *)((u8 *)row + 0x300) = x;
        *(f32 *)((u8 *)row + 0x304) = y;
        *(f32 *)((u8 *)row + 0x308) = z;
        item = *(void **)((u8 *)row + 0x318);
        unused[0] = zero;
        unused[1] = zero;
        unused[2] = zero;
        if (item != 0) {
            if (maximum != *(f32 *)((u8 *)item + 8)) {
                *((u8 *)item + 0x4D) = 1;
                *(f32 *)((u8 *)item + 8) = maximum;
            }
            item = *(void **)((u8 *)row + 0x318);
            *((u8 *)item + 0x49) = 1;
            *((u8 *)item + 0x4B) = 0;
            *((u8 *)item + 0x4A) = 0;
        }
        index = (*(s32 *)((u8 *)arg0 + 0x5BC) + 1) % 16;
        *(s32 *)((u8 *)arg0 + 0x5BC) = index;
    }
}
#pragma cplusplus reset
#pragma pop
/* Constant-false query stub of the sound unit; answers 0 when run via a dispatch table. */
s32 alwaysFalseSoundStub(void) {
    return 0;
}

extern char sSoundPoolEmptyMsg[];
extern u8 sSoundPoolTag[];
extern void Abend_Panic(const char*, ...);
extern void* operatorNewArray(s32, void*);
/* Group the 13-entry sound table into six contiguous sound pools; panics if a pool is empty. */
void buildSoundPools(void *owner) {
    struct SoundRecord {
        u32 a;
        f32 c;
    };
    SoundPoolGroup *pool = (SoundPoolGroup *)owner;
    const SoundPoolEntry *table = (const SoundPoolEntry *)sSoundTable;
    s32 group = 0;
    u32 pos = 0;
    s32 start;
    for (; group < 6; group++, pool++) {
        s32 count;
        s32 i;
        start = pos;
        while (pos < 13 && table[pos].group == group) {
            pos++;
        }
        count = pos - start;
        if (count < 1) {
            Abend_Panic(sSoundPoolEmptyMsg, group);
        }
        pool->p = (SoundPoolEntry *)operatorNewArray(count * 8, sSoundPoolTag);
        pool->n = count;
        pool->z = 0;
        for (i = 0; i < count; i++) {
            struct SoundRecord *rec = &((struct SoundRecord *)pool->p)[i];
            rec->a = ((const SoundPoolEntry *)sSoundTable)[start + i].a;
            rec->c = ((const SoundPoolEntry *)sSoundTable)[start + i].c;
        }
    }
}

extern s32 lbl_802F96CC[];
extern s32 compareCollisionNodes(u32 *, u32 *);
extern void *buildCollisionTree(void *, void *, s32);
extern void qsort(void *, u32, u32, s32 (*)(u32 *, u32 *));
void fn_801B4204(void *arg0) {
    s32 key;
    s32 a;
    s32 b;
    s32 i;
    s32 n;
    s32 *src;
    u8 *base;
    u8 *dst;

    base = (u8 *)arg0;
    src = lbl_802F96CC;
    dst = base;
    for (i = 0; i < 0x2B; i++) {
        a = src[1];
        b = src[2];
        if (a < 0 || b < 0) {
            key = -1;
        } else if (a < b) {
            key = ((a & 0xFFFF) << 16) | (b & 0xFFFF);
        } else {
            key = ((b & 0xFFFF) << 16) | (a & 0xFFFF);
        }
        n = src[0];
        *(s32 *)(dst + 0x48) = key;
        *(s32 *)(dst + 0x4C) = (s32)((char *)arg0 + n * 0xC);
        *(s32 *)(dst + 0x50) = 0;
        *(s32 *)(dst + 0x54) = 0;
        src += 3;
        dst += 0x10;
    }
    qsort(base + 0x48, 0x2B, 0x10, compareCollisionNodes);
    *(void **)(base + 0x2F8) = buildCollisionTree(arg0, base + 0x48, 0x2B);
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Initialize 16 sound/slot entries at +0x2FC and clear the count at +0x5BC. */
void initSoundSlotPool(void *manager) {
    u8 *slot = (u8 *)manager + 0x2FC;
    void *soundContext = *(void **)sSoundTable;
    f64 neverTime = lbl_80562650;
    s32 i;
    s32 unusedZero = 0;
    for (i = 0; i < 0x10; i++, slot += 0x2C) {
        *(s32 *)(slot + 0x1C) = createSound3D(soundContext, 5, slot + 0x10, slot + 4);
        *(s32 *)(slot + 0x20) = 0;
        *(s32 *)(slot + 0x24) = 0;
        *(f32 *)(slot + 0x28) = neverTime;
    }
    *(s32 *)((u8 *)manager + 0x5BC) = 0;
}
#pragma pop
/* Clear the 16 recent-collision records at collisionManager+0x31C: object, key, and play time (-5.0f = never). */
void resetCollisionSoundHistory(void *collisionManager) {
    struct CollisionRecord {
        s32 object;
        s32 key;
        f32 time;
        u8 pad[0x20];
    } *record = (struct CollisionRecord *)((u8 *)collisionManager + 0x31C);
    int i;

    for (i = 0; i < 16; i++) {
        record[i].object = 0;
        record[i].key = 0;
        record[i].time = -5.0f;
    }
}

extern void Abend_Panic(const char *, ...);
extern u8 lbl_80335D80[];
#pragma scheduling invalid_target
/* qsort comparator for the 0x2B collision-pair nodes fn_801B4204 lays out at +0x48
   (one 16-byte node per colliding pair of objects, its packed pair key in the first
   word).  Orders two nodes by that key; buildCollisionTree then turns the sorted array into
   a balanced binary search tree that findCollisionNode searches by key, so two nodes may
   not share one. */
/* qsort comparator for the 0x2B collision-pair nodes fn_801B4204 lays out at +0x48
   (one 16-byte node per colliding pair of objects, its packed pair key in the first
   word).  Orders two nodes by that key; buildCollisionTree then turns the sorted array into
   a balanced binary search tree that findCollisionNode searches by key, so two nodes may
   not share one. */
s32 compareCollisionNodes(u32 * __restrict nodeA, u32 * __restrict nodeB) {
#define STR_SAME_KEY lbl_80335D80 /* "collide: tree nodes can't have the same key" */
    if (*nodeA < *nodeB) return -1;
    if (*nodeA > *nodeB) return 1;
    Abend_Panic((const char *)STR_SAME_KEY);
#undef STR_SAME_KEY
    return 0;
}
#pragma dont_inline on
/* Recursively build a balanced binary search tree from a sorted array of 16-byte collision-pair nodes: the middle node becomes the root and its +8/+0xC words link the left/right subtrees. */
void* buildCollisionTree(void* context, void* nodes, s32 count) {
    s32 rootOffset;
    s32 mid;
    s32 rightCount;
    if (count == 1) return nodes;
    mid = ((s32)((u32)count >> 31) + count) >> 1;
    if (mid > 0) *(void**)((u8*)nodes + mid * 16 + 8) = buildCollisionTree(context, nodes, mid);
    rightCount = count - mid - 1;
    if (rightCount > 0) {
        rootOffset = mid * 16;
        *(void**)((u8*)nodes + rootOffset + 12) = buildCollisionTree(context, (u8*)nodes + 16 + rootOffset, rightCount);
    }
    return (u8*)nodes + mid * 16;
}
/* Recursively search the balanced binary collision tree (children at node[2]/node[3], key at node[0]) for key; return the node or NULL. */ void *findCollisionNode(void *root, u32 *node, u32 key) {
    /* Search a balanced binary tree node for the given key; return the node or NULL. */
    if (key < *node) {
        node = (u32 *)node[2];
        if (node != NULL) {
            return findCollisionNode(root, node, key);
        }
        return NULL;
    } else if (key > *node) {
        node = (u32 *)node[3];
        if (node != NULL) {
            return findCollisionNode(root, node, key);
        }
        return NULL;
    }
    return node;
}
#pragma scheduling invalid_target
/* Round-robin pick of the next collision-sound row for an object pair: find the
 * pair's cursor in the collision tree at +0x2F8 (buildCollisionTree over the sorted
 * pair nodes of fn_801B4204), take the row its index points at, and advance the
 * index (index = (index + 1) % count) so repeated collisions between the same pair
 * walk through the pair's rows.  Falls back to the object's own header cursor when
 * the tree has no node for the key.  fn_801B3E24 scales the collision sound by the
 * returned row's value. */
void* pickCollisionRow(void* collide, u32 key) {
    Cursor801B4570 *cursor;
    void *found;
    Row801B4570 *rows;
    s32 index;
    Row801B4570 *row;
    cursor = (Cursor801B4570*)collide;
    found = findCollisionNode(collide, *(void**)((u8*)collide + 0x2F8), key);
    if (found != NULL) {
        cursor = *(Cursor801B4570**)((u8*)found + 4); /* the pair's own cursor */
    }
    index = cursor->index;
    rows = cursor->rows;
    row = &rows[index];
    cursor->index = (index + 1) % cursor->count;
    return row;
}
