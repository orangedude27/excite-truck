#include <revolution/MTX/vec.h>
#include <revolution/MTX/quat.h>
#include <types.h>

// A named pool of "path" objects (props spawned along a track). The manager keeps
// up to 8 pools in a table at gPathPoolTable (pool count at +0x2C0). Each pool hands
// objects out from its unused[] list and tracks handed-out ones in inUse[].
struct PathPool {
    char name[0x10];  // +0x00: pool name, matched with stricmp
    void *unused[8];  // +0x10: objects available to hand out
    void *inUse[8];   // +0x30: objects currently handed out
    int unusedCount;  // +0x50
    int inUseCount;   // +0x54
};

struct PathPoolTable {
    PathPool pools[8];
    int poolCount;    // +0x2C0
};

#define PATH_POOL_TABLE_COUNT(o) (((PathPoolTable *)(o))->poolCount)
#define PATH_POOL_MAX            8  /* pools per table */
#define PATH_POOL_OBJECT_MAX     8  /* objects per pool */

// One entry of a path spawner's list (the spawner object keeps 4 of them at +4,
// count at +0x94; fillPathSpawnEntry fills one from the archive). spawnPathProp spawns a
// prop from the pool named here, restockPathObject hands it back.
struct PathSpawnEntry {
    void *source;          // +0x00: object to place the prop at (position +0x10, quaternion +0x1C)
    char poolName[0x10];   // +0x04: pool the prop is taken from, matched with stricmp
    unsigned short mode;   // +0x14: PathSpawnMode, how often the prop spawns
    unsigned short endBehavior;  // +0x16: PathEndBehavior, what a drone does at the last node
    float minDelay;        // +0x18: timer range, low end
    float maxDelay;        // +0x1C: timer range, high end
    float nextSpawn;       // +0x20: time the next prop is due
};

// PathSpawnEntry::mode: how often an entry spawns its prop.
enum PathSpawnMode {
    PATH_SPAWN_CONTINUOUS = 0, // spawn every frame
    PATH_SPAWN_TIMED = 1       // spawn when a countdown timer expires
};

// PathSpawnEntry::endBehavior: what a drone does when it runs off the end of
// its path; the drone updater picks its per-frame walker with it.
enum PathEndBehavior {
    PATH_END_LOOP = 0,    // wrap back to the first node and keep going
    PATH_END_REVERSE = 1, // run the node list backwards (ping-pong)
    PATH_END_STOP = 2     // hand the prop back to its pool at the last node
};

// One drone path segment of the larger "DroneManager" (name string
// lbl_8033B86C); initDronePathSegment builds one from a spawn record.
struct DronePath {
    char *name;        // +0x00: pool name, matched with stricmp
    int unk04;         // +0x04: cleared
    void *source;      // +0x08: object the segment hangs off (record +4)
    float mtx[12];     // +0x0C: transform, starts as the identity
    int index;         // +0x3C: -1 until the segment is placed
};

// The larger "DroneManager" addLargeDronePathEntry builds: up to 64 drone path segments
// from +4 with the count at +0x1004, and a table of up to 8 named pools at
// +0x1008 (its own count at +0x4C0) that each file the segments under their
// name (addDroneToPool). addSmallDronePathEntry builds a smaller one: 32 segments of 0x70
// bytes, count at +0xE04, pools at +0xE08 (the PathPoolTable above).
struct DroneManager {
    void *vtable;              // +0x000
    struct DronePath path[64]; // +0x004
    int pathCount;             // +0x1004: segments in use, limit 64
};                             // +0x1008: the pool table follows

// The larger manager's pool table at +0x1008: the same named pools as PathPool
// above, but 0x98 bytes each and holding up to 16 objects per list.
struct DronePool {
    char name[0x10];    // +0x00: pool name, matched with stricmp
    void *unused[0x10]; // +0x10: objects available to hand out
    void *inUse[0x10];  // +0x50: objects currently handed out
    int unusedCount;    // +0x90
    int inUseCount;     // +0x94
};

struct DronePoolTable {
    DronePool pools[8];
    int poolCount;      // +0x4C0
};

#define DMGR_POOL_TABLE_COUNT(o) (*(int *)((char *)(o) + 0x4C0)) /* DronePoolTable::poolCount */
#define DMGR_POOL_MAX            8                               /* pools per table */
#define DMGR_POOL_OBJECT_MAX     0x10                            /* objects per pool */
#define DMGR_POOL_SIZE           0x98                            /* bytes per named pool (DronePool) */
#define DMGR_POOL_UNUSED         0x10                            /* DronePool::unused[] */
#define DMGR_POOL_INUSE          0x50                            /* DronePool::inUse[] */
#define DMGR_POOL_UNUSED_COUNT   0x90                            /* DronePool::unusedCount */
#define DMGR_POOL_INUSE_COUNT    0x94                            /* DronePool::inUseCount */
#define STR_PATH_POOL_LIMIT lbl_8033B8EC          /* "path: exceeded pool limit (%d)" */
#define STR_PATH_POOL_OBJECT_LIMIT lbl_8033B90C   /* "path: exceeded pool_object limit of %d" */
#define DMGR_PATH_COUNT(m) (*(int *)((char *)(m) + 0x1004)) /* DroneManager::pathCount */
#define DMGR_PATH(m, i)    ((char *)(m) + ((i) << 6) + 4)   /* &DroneManager::path[i] */
#define DMGR_POOLS(m)      ((char *)(m) + 0x1008)           /* the manager's pool table */
#define DMGR_PATH_MAX      0x40                             /* segments per manager */
#define STR_PATH_DRONE_LIMIT lbl_8033B8C8 /* "path: exceeded total drone limit" */
#define STR_PATH_END_BEHAVIOR lbl_8033B618 /* "path: unknown end behavior %d." */
extern "C" void releaseDroneToPool(void*);
class SHMainMenu { public: ~SHMainMenu(); };
extern "C" {
extern void* gPathPoolTable;
extern void* s_dronePoolTable;
extern const char sLinearPathTMHName[];
extern const char lbl_8033B638[];
extern const char lbl_8033B8C8[];
extern const char lbl_8033B8EC[];
extern const char lbl_8033B7F0[];
extern const char lbl_8033B820[];
extern const char lbl_8033B90C[];
void fn_80128668(void*);
#define Mem_freeObject fn_80128668 /* frees a game object through the pool allocator */
void spawnPathProp(void*);
float randFloatInRange(int, void*, float, float);
extern float lbl_80563034;
extern const char lbl_8033B790[];
void* memset(void*, int, unsigned long);
void advancePoolDrones(void*, void*, float);
void initDronePathSegment(void*, int, int);
void addDroneToPool(void*, void*);
void initDronePool(void*, void*, int);
void Abend_Panic(const char*, ...);
void initSmallDronePathSegment(void*, int, int);
void addPathObjectToPool(void*, void*);
float readFrameTime(void);
extern float s_floatEpsilon;
void updateDronePools(void*, float);
void updatePathPools(void*, float);
    float fabs(float);
    void drawDronePoolTable(void*);
          void* freeSmallDroneSegment(void*, int);
    void* operatorNew(int, const char*);
    void fn_8002F53C(void*, void*, void*, int, int);
    void addSmallDronePathSegment(void*, int, int);
    void installDronePoolTable(void*);
    void MlistAddDrawEntry(int, void*);
    void addLargeDronePathSegment(void*, int, int);
    void zeroSmallDronePathSegment(void*);
    void ctorDronePathElement(void*);
          void* freeDroneSegment(void*, int);
          extern char lbl_8033B608[];
      extern const char lbl_8033B86C[];
    extern const char lbl_8033B898[];
      extern const char lbl_8033B880[];
    extern const char sLinearDroneTmhVtable[];
  extern const char lbl_8033B5E8[];
        }
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern "C" const char vtbl_HermiteDroneTMH[];
extern "C" float lbl_80563030;
extern "C" float lbl_80563034;
extern "C" float lbl_80563038;
extern "C" float lbl_8056303C;
extern "C" float lbl_80563040;
extern "C" float lbl_80563044;
extern "C" void fn_801FD3F0(void*, float);

extern "C" void fn_801FD5E8(void* = 0, float = 0);
extern "C" void advanceLinearPathTMH(void*, float);
extern "C" void restockPathObject(void*);
extern "C" void Abend_Panic(const char*, ...);
extern "C" const char lbl_8033B618[];
extern "C" float setGlobalDrawScalar(float);
extern "C" void MRModel_SetInstanceTransform(void*, void*);
  #pragma scheduling invalid_target
/* Allocate and construct an 8-byte HermiteDroneTMH object with its vtable and a zeroed field at +4. */
/* Allocate and construct an 8-byte HermiteDroneTMH: install its vtable and zero the field at +4. */ extern "C" void createHermiteDroneTMH(void) {
    void *object = operatorNew(8, (const char *)&lbl_8033B608);
    if (object != 0) {
        *(void **)object = (void *)&vtbl_HermiteDroneTMH[0];
        *(int *)((char *)object + 4) = 0;
    }
}
#pragma push
#pragma small_data off
extern "C" void* initLinearPathTMH(void*);
/* Allocate a 0x38-byte LinearPathTMH object and initialize it (install vtable, clear fields) via initLinearPathTMH. */ extern "C" void createLinearPathTMH(void) {
    /* Allocate a 0x38-byte LinearPathTMH object and install its vtable through initLinearPathTMH. */
    void *path = operatorNew(0x38, sLinearPathTMHName);
    if (path != 0) {
        initLinearPathTMH(path);
    }
}

/* Allocate an 8-byte LinearDroneTMH, install its vtable and zero its field at +4. */ extern "C" void createLinearDroneTmh(void) {
    /* Allocate and construct an 8-byte LinearDroneTMH object with its vtable and a zeroed field at +4. */
    void *drone;
    if ((drone = operatorNew(8, (const char *)&lbl_8033B5E8)) != 0) {
        *(void **)drone = (void *)&sLinearDroneTmhVtable;
        *(int *)((char *)drone + 4) = 0;
    }
}

extern "C" const char lbl_8033B5F8[];
extern "C" void initHermitePathTMH(void *);
/* Allocate a 0x98-byte HermitePathTMH object and initialize it (install vtable, clear field) via initHermitePathTMH. */ extern "C" void createHermitePathTMH(void) {
    /* Allocate the 0x98-byte "HermitePathTMH" object and install its vtable through initHermitePathTMH. */
    void *path = operatorNew(0x98, lbl_8033B5F8);
    if (path != 0) {
        initHermitePathTMH(path);
    }
}

#pragma pop

/* Element destructor for the DroneManager's 0x40-byte drone path segments: free the
 * segment through the ring free helper (allocation source 3) when deleteFlag is set,
 * then return the pointer. */
extern "C" void *freeDroneSegment(void *object, int deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668(object);
    }
    return object;
}

/* Initialize a DronePath segment from a spawn record: store the pool name and source object, clear state, install an identity transform (lbl_80563030=1.0, lbl_80563034=0.0), and mark it unplaced (index -1). */ extern "C" void initDronePathSegment(void* segment, int spawnRecord, int poolName) {
    /* Initialize a DronePath segment from a spawn record: set its pool name and
     * source object, clear state, install an identity transform, and mark it
     * unplaced (index -1). */
    float zero;
    float one;
    zero = lbl_80563034;
    one = lbl_80563030;
    int source = *(int*)((char*)spawnRecord + 4);
    *(int*)((char*)segment + 0) = poolName;
    *(int*)((char*)segment + 4) = 0;
    *(int*)((char*)segment + 8) = source;
    *(float*)((char*)segment + 0xc) = one;
    *(float*)((char*)segment + 0x10) = zero;
    *(float*)((char*)segment + 0x14) = zero;
    *(float*)((char*)segment + 0x18) = zero;
    *(float*)((char*)segment + 0x1c) = one;
    *(float*)((char*)segment + 0x20) = zero;
    *(float*)((char*)segment + 0x24) = zero;
    *(float*)((char*)segment + 0x28) = zero;
    *(float*)((char*)segment + 0x2c) = one;
    *(float*)((char*)segment + 0x30) = zero;
    *(float*)((char*)segment + 0x34) = zero;
    *(float*)((char*)segment + 0x38) = zero;
    *(int*)((char*)segment + 0x3C) = -1;
}

extern "C" void fn_801FCB40(void*, float);
#pragma dont_inline on
/* Advance an active path drone along its path by dt; no-op when it has no path. */ extern "C" void advanceActiveDrone(void* drone, float dt) {
    /* Advance an active path drone along its path by dt; do nothing when it
       has no path (the state pointer at +4 is null). */
    if (*(void**)((char*)drone + 4) != 0) {
        fn_801FCB40(drone, dt);
    }
}
#pragma dont_inline reset

/* For a drone with a state pointer at +4, submit its model handle (+8) with the transform matrix embedded at +0xC. */ extern "C" void drawActiveDrone(void* object) {
    /* For an active path drone (state pointer at +4), submit the model handle at
     * +8 for drawing with the embedded transform matrix at +0xC. */
    if (*(void**)((char*)object + 4) != 0) {
        MRModel_SetInstanceTransform(*(void**)((char*)object + 8), (char*)object + 0xC);
    }
}

/* Initializes a drone path/transform slot: binds it to source, resets the index, writes an identity matrix, and copies the source position. */ extern "C" void initSpawnedDrone(void* slot, void* source) {
    /* Initialize a path/transform slot: bind it to source, reset index, set identity matrix, and copy source position. */
    float zero = lbl_80563034;
    float one = lbl_80563030;
    *(void**)((char*)slot + 4) = source;
    *(int*)((char*)slot + 0x3C) = 0;
    *(float*)((char*)slot + 0xC) = one;
    *(float*)((char*)slot + 0x10) = zero;
    *(float*)((char*)slot + 0x14) = zero;
    *(float*)((char*)slot + 0x18) = zero;
    *(float*)((char*)slot + 0x1C) = one;
    *(float*)((char*)slot + 0x20) = zero;
    *(float*)((char*)slot + 0x24) = zero;
    *(float*)((char*)slot + 0x28) = zero;
    *(float*)((char*)slot + 0x2C) = one;
    *(float*)((char*)slot + 0x30) = zero;
    *(float*)((char*)slot + 0x34) = zero;
    *(float*)((char*)slot + 0x38) = zero;
    *(float*)((char*)slot + 0x30) = *(float*)((char*)source + 0x10);
    *(float*)((char*)slot + 0x34) = *(float*)((char*)source + 0x14);
    *(float*)((char*)slot + 0x38) = *(float*)((char*)source + 0x18);
}

#pragma push
#pragma processor 750
extern "C" void fn_801FCB40(void *arg0, float farg0)
{
  char *a = (char *) arg0;
  float delta = farg0;
  int count = *((int *) (a + 0x3C));
  char *item = (*((char **) (a + 4))) + (count << 5);
  float *q = (float *) (a + 0x30);
  float *q0 = (float *) (item + 0x10);
  float *q1 = (float *) (item + 0x30);
  Vec dir;
  dir.x = q1[0] - q0[0];
  dir.y = q1[1] - q0[1];
  dir.z = q1[2] - q0[2];
  float mag = PSVECMag(&dir);
  float inv = lbl_80563030 / mag;
  float t = inv * ((float (*)(const void *, const void *)) PSQUATMultiply)(a + 0x30, q0);
  float s = inv * (delta * (q0[6] + (t * (q0[7] - q0[6]))));
  Vec pos;
  pos.x = q[0] + (dir.x * s);
  pos.y = q[1] + (dir.y * s);
  pos.z = q[2] + (dir.z * s);
  Vec d;
  d.x = q1[0] - pos.x;
  d.y = q1[1] - pos.y;
  d.z = q1[2] - pos.z;
  if (PSVECDotProduct(&dir, &d) <= lbl_80563034)
  {
    count = (*((int *) (a + 0x3C))) + 1;
    *((int *) (a + 0x3C)) = count;
    char *base = *((char **) (a + 4));
    int max = *((int *) (base + 0x310));
    if (count >= (max - 1))
    {
      releaseDroneToPool(arg0);
      *((int *) (a + 4)) = 0;
      return;
    }
    item = base + (count << 5);
    q0 = q1;
    q1 = (float *) (item + 0x30);
    dir.x = q1[0] - q0[0];
    dir.y = ((float *) ((base + (count << 5)) + 0x30))[1] - q0[1];
    dir.z = ((float *) ((base + (count << 5)) + 0x30))[2] - q0[2];
    mag = PSVECMag(&dir);
    inv = lbl_80563030 / mag;
    float k = inv * PSVECMag(&d);
    q[0] = q0[0] + (dir.x * k);
    q[1] = q0[1] + (dir.y * k);
    q[2] = q0[2] + (dir.z * k);
  }
  else
  {
    q[0] = pos.x;
    q[1] = pos.y;
    q[2] = pos.z;
  }
  count = (*((int *) (a + 0x3C))) + 2;
  if (count < (*((int *) ((*((char **) (a + 4))) + 0x310))))
  {
    item = (*((char **) (a + 4))) + (count << 5);
    float *q2 = (float *) (item + 0x10);
    Vec v;
    v.x = q2[0] - q1[0];
    v.y = q2[1] - q1[1];
    v.z = q2[2] - q1[2];
    float t = inv * ((float (*)(const void *, const void *)) PSQUATMultiply)(a + 0x30, q0);
    float *p = (float *) (a + 0xC);
    Vec up;
    float uz = q1[5] - q0[5];
    float ux = q1[3] - q0[3];
    float uy = q1[4] - q0[4];
    up.x = q0[3] + (t * ux);
    up.y = q0[4] + (t * uy);
    up.z = q0[5] + (t * uz);
    *((Vec *) p) = up;
    float nz = dir.z + (t * (v.z - dir.z));
    float ny = dir.y + (t * (v.y - dir.y));
    float nx = dir.x + (t * (v.x - dir.x));
    Vec n;
    n.x = nx;
    n.z = nz;
    n.y = ny;
    *((Vec *) (a + 0x24)) = n;
    PSVECNormalize((Vec *) (a + 0x24), (Vec *) (a + 0x24));
  }
  else
  {
    float *p = (float *) (a + 0xC);
    p[0] = q0[3];
    p[1] = q0[4];
    p[2] = q0[5];
    *((float *) (a + 0x24)) = dir.x * inv;
    *((float *) (a + 0x28)) = dir.y * inv;
    *((float *) (a + 0x2C)) = dir.z * inv;
  }
  PSVECCrossProduct((const Vec *) (a + 0x24), (const Vec *) (a + 0xC), (Vec *) (a + 0x18));
}
#pragma pop
/* Deleting destructor of one path segment in the SmallDroneManager's inline 32-element array: free the segment through the ring allocator when deletion is requested, then return it (also used as the __array_delete element destructor). */ extern "C" void* freeSmallDroneSegment(void* segment, int shouldDelete) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (segment != 0 && shouldDelete > 0) {
        fn_80128668(segment);
    }
    return segment;
}

/* Initialize one small-manager path segment from a spawn record: pool name, source id, identity transform, index -1, and the extra zero word at +0x40. */ extern "C" void initSmallDronePathSegment(void* segment, int record, int name) {
    /* Initialize a DronePath with the given pool name and source id and an identity transform. */
    float zero;
    float one;
    struct DronePath* path = (struct DronePath*)segment;
    zero = lbl_80563034;
    one = lbl_80563030;
    int sourceId = *(int*)(record + 4);
    *(int*)((char*)path + 0) = name;
    *(int*)((char*)path + 4) = 0;
    *(int*)((char*)path + 8) = sourceId;
    *(float*)((char*)path + 0xc) = one;
    *(float*)((char*)path + 0x10) = zero;
    *(float*)((char*)path + 0x14) = zero;
    *(float*)((char*)path + 0x18) = zero;
    *(float*)((char*)path + 0x1c) = one;
    *(float*)((char*)path + 0x20) = zero;
    *(float*)((char*)path + 0x24) = zero;
    *(float*)((char*)path + 0x28) = zero;
    *(float*)((char*)path + 0x2c) = one;
    *(float*)((char*)path + 0x30) = zero;
    *(float*)((char*)path + 0x34) = zero;
    *(float*)((char*)path + 0x38) = zero;
    *(int*)((char*)path + 0x3C) = -1;
    *(float*)((char*)path + 0x40) = zero;
}

/* Advance one path drone along its path by dt, using the end behavior its spawn
 * entry asked for: 0 loops back to the first node, 1 runs the node list
 * backwards, 2 walks off the end and hands the prop back to its pool. A null
 * entry is a drone that already retired, so it is skipped. */
/* Advance one path drone along its path by dt using its end behavior. */ extern "C" void advanceDroneAlongPath(void *drone, float dt) {
    PathSpawnEntry *entry = *(PathSpawnEntry **)((char *)drone + 4);
    if (entry == 0)
        return;
    int endBehavior = *(unsigned short *)((char *)entry + 0x16);
    switch (endBehavior) {
    case PATH_END_LOOP:
        return ((void (*)(void *, int))fn_801FD3F0)(drone, endBehavior);
    case PATH_END_REVERSE:
        return ((void (*)(void *, int, float))fn_801FD5E8)(drone, endBehavior, dt);
    case PATH_END_STOP:
        return ((void (*)(void *, int))advanceLinearPathTMH)(drone, endBehavior);
    default:
        return Abend_Panic((const char *)STR_PATH_END_BEHAVIOR);
    }
}

#pragma push
#pragma processor 750
/* If the drone object is active, save its draw scalar, apply its model transform, then restore the scalar. */ extern "C" void drawDroneObject(void *obj) {
    /* If the object is active, save its float field, apply its transform, then restore it. */
    if (*(int *)((char *)obj + 4) != 0) {
        float savedValue = setGlobalDrawScalar(*(float *)((char *)obj + 0x6C));
        MRModel_SetInstanceTransform(*(void **)((char *)obj + 8), (char *)obj + 0xC);
        setGlobalDrawScalar(savedValue);
    }
}
extern float lbl_80563030;
extern "C" void initPathProp(void *arg0, void *arg1)
{
  float new_var;
  char *dst = (char *) arg0;
  float initial = lbl_80563034;
  *((void **) (dst + 4)) = arg1;
  char *src = *((char **) arg1);
  *((int *) (dst + 0x3C)) = 0;
  float one = lbl_80563030;
  *((float *) (dst + 0x40)) = initial;
  *((float *) (dst + 0x44)) = *((float *) (src + 0x1C));
  *((float *) (dst + 0x48)) = *((0, (float *) (src + 0x20)));
  *((float *) (dst + 0x4C)) = *((float *) (src + 0x24));
  *((float *) (dst + 0x50)) = *((float *) (src + 0x28));
  *((float *) (dst + 0x54)) = *((float *) (src + 0x40));
  *((float *) (dst + 0x58)) = *((float *) (src + 0x44));
  *((float *) (dst + 0x5C)) = *((float *) (src + 0x48));
  *((float *) (dst + 0x60)) = *((float *) (src + 0x4C));
  float w0 = *((float *) (src + 0x2C));
  *((float *) (dst + 0x64)) = w0;
  *((float *) (dst + 0x68)) = *((float *) (src + 0x50));
  *((float *) (dst + 0x6C)) = w0;
  *((float *) (dst + 0x30)) = *((float *) (src + 0x10));
  *((float *) (dst + 0x34)) = *((float *) (src + 0x14));
  *((float *) (dst + 0x38)) = *((float *) (src + 0x18));
  volatile float *q = (volatile float *) (src + 0x1C);
  float x = q[0];
  float y = q[1];
  float z = q[2];
  float xs = x + x;
  float ys = y + y;
  float zs = z + z;
  new_var = z * zs;
  float xx = x * xs;
  float w = q[3];
  float yy = y * ys;
  float zz = new_var;
  float wx = w * xs;
  float yz = y * zs;
  float wy = ys * w;
  float xz = x * zs;
  float wz = w * zs;
  float xy = ys * x;
  float *m = (float *) (dst + 0xC);
  m[0] = one - (yy + zz);
  m[4] = one - (xx + zz);
  m[8] = one - (xx + yy);
  m[7] = yz - wx;
  m[5] = (0, yz + wx);
  m[6] = xz + wy;
  m[2] = xz - wy;
  m[3] = xy - wz;
  m[1] = xy + wz;
}

#pragma scheduling invalid_target
extern "C" void fn_801FD144(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, float farg0)
{
  Vec dA;
  Vec dB;
  float s[3];
  Vec *a = (Vec *) arg3;
  Vec *b = (Vec *) arg2;
  float temp;
  if (arg1 != 0)
  {
    Vec *prev = (Vec *) arg1;
    dA.x = a->x - prev->x;
    dA.y = a->y - prev->y;
    dA.z = a->z - prev->z;
  }
  else
  {
    dA.x = a->x - b->x;
    dA.y = a->y - b->y;
    dA.z = a->z - b->z;
  }
  if (arg4)
  {
    Vec *next = (Vec *) arg4;
    dB.x = next->x - b->x;
    dB.y = next->y - b->y;
    dB.z = next->z - b->z;
  }
  else
  {
    dB.x = a->x - b->x;
    dB.y = a->y - b->y;
    dB.z = a->z - b->z;
  }
  float t2 = farg0 * farg0;
  float t3 = farg0 * t2;
  float c38 = lbl_80563038;
  float c40 = lbl_80563040;
  float daz = dA.z;
  float h01helper = lbl_8056303C * t2;
  float h00 = lbl_80563030 + ((c38 * t3) - h01helper);
  float h10 = c40 * (farg0 + ((0, t3 - (c38 * t2))));
  float h01 = c40 * (t3 - t2);
  float c44t3 = lbl_80563044 * t3;
  float bz = b->z;
  float day = dA.y;
  float dax = dA.x;
  float by = b->y;
  float bx = b->x;
  float dbx = dB.x;
  float dby = dB.y;
  float dbz = dB.z;
  float h11 = c44t3 + h01helper;
  s[2] = ((0, (h00 * bz) + (daz * h10))) + (dbz * (c40 * (t3 - t2)));
  temp = ((bx * h00) + (dax * h10)) + (h01 * dbx);
  s[0] = temp;
  s[1] = ((by * h00) + (day * h10)) + (dby * (c40 * (t3 - t2)));
  ((float *) arg0)[12] = s[0] + (a->x * h11);
  ((float *) arg0)[13] = s[1] + (a->y * h11);
  ((float *) arg0)[14] = s[2] + (a->z * h11);
}
extern "C" double cos(double);
extern "C" double sin(double);
extern "C" double mslSqrt(float);
extern "C" float dotProduct3(float, float, float, float, float, float);
extern "C" void fn_801FD144(void*, void*, void*, void*, void*, float);
extern "C" float lbl_80563040;
extern "C" double lbl_80563048;

static inline char* GetTrackNode(char* track, int idx) {
    int count = *(int*)(track + 0x6D0);
    if (idx >= count && idx < count * 2) {
        return track + 0x10 + (count * 2 - idx - 1) * 0x24;
    }
    if (idx >= 0) {
        return track + 0x10 + (idx % count) * 0x24;
    }
    return track + 0x10 + (-idx) * 0x24;
}

static inline char* GetTrackNodeLinear(char* track, int idx) {
    if (idx >= 0 && idx < *(int*)(track + 0x6D0)) {
        return track + 0x10 + idx * 0x24;
    }
    return 0;
}

static inline void MatrixMul801FD5E8(float* dst, const float* left, const float* right) {
    if (dst == right || dst == left) {
        float t0 = dotProduct3(left[0], right[0], left[3], right[1], left[6], right[2]);
        float t3 = dotProduct3(left[0], right[3], left[3], right[4], left[6], right[5]);
        float t6 = dotProduct3(left[0], right[6], left[3], right[7], left[6], right[8]);
        float t1 = dotProduct3(left[1], right[0], left[4], right[1], left[7], right[2]);
        float t4 = dotProduct3(left[1], right[3], left[4], right[4], left[7], right[5]);
        float t7 = dotProduct3(left[1], right[6], left[4], right[7], left[7], right[8]);
        float t2 = dotProduct3(left[2], right[0], left[5], right[1], left[8], right[2]);
        float t5 = dotProduct3(left[2], right[3], left[5], right[4], left[8], right[5]);
        float t8 = dotProduct3(left[2], right[6], left[5], right[7], left[8], right[8]);
        dst[0] = t0;
        dst[3] = t3;
        dst[6] = t6;
        dst[1] = t1;
        dst[4] = t4;
        dst[7] = t7;
        dst[2] = t2;
        dst[5] = t5;
        dst[8] = t8;
    } else {
        dst[0] = dotProduct3(left[0], right[0], left[3], right[1], left[6], right[2]);
        dst[3] = dotProduct3(left[0], right[3], left[3], right[4], left[6], right[5]);
        dst[6] = dotProduct3(left[0], right[6], left[3], right[7], left[6], right[8]);
        dst[1] = dotProduct3(left[1], right[0], left[4], right[1], left[7], right[2]);
        dst[4] = dotProduct3(left[1], right[3], left[4], right[4], left[7], right[5]);
        dst[7] = dotProduct3(left[1], right[6], left[4], right[7], left[7], right[8]);
        dst[2] = dotProduct3(left[2], right[0], left[5], right[1], left[8], right[2]);
        dst[5] = dotProduct3(left[2], right[3], left[5], right[4], left[8], right[5]);
        dst[8] = dotProduct3(left[2], right[6], left[5], right[7], left[8], right[8]);
    }
}

extern "C" void fn_8012F57C(float*, void*, void*, float);
extern "C" float lbl_80563030;
#pragma push
#pragma scheduling on
extern "C" void fn_801FD320(void *arg0, float t)
{
  float q[4];
  fn_8012F57C(q, ((char *) arg0) + 0x44, ((char *) arg0) + 0x54, t);
  volatile float *pq = q;
  register float z;
  register float y;
  register float x2;
  register float yy;
  register float xx;
  register float one;
  register float z2;
  register float yz;
  register float xw;
  register float y2;
  register float x;
  register float w;
  one = lbl_80563030;
  x = pq[0];
  y = pq[1];
  z = pq[2];
  x2 = x + x;
  y2 = y + y;
  z2 = z + z;
  xx = x * x2;
  w = pq[3];
  yy = y * y2;
  float zz = z * z2;
  xw = w * x2;
  yz = y * z2;
  float sum0 = yy + zz;
  float sum1 = xx + zz;
  float sum2 = xx + yy;
  float m00 = one - sum0;
  float m11 = one - sum1;
  float m22 = one - sum2;
  float m12 = yz - xw;
  *((float *) (((char *) arg0) + 0xC)) = m00;
  float m21 = yz + xw;
  float yw = y2 * w;
  float xz = x * z2;
  float m24 = xz + yw;
  float zw = w * z2;
  float xy = x * y2;
  float m14 = xz - yw;
  float m18 = xy - zw;
  float m10 = xy + zw;
  *((float *) (((char *) arg0) + (0x1C & 0xFFFFu))) = m11;
  if (1)
  {
  }
  if (1)
  {
  }
  if (1)
  {
  }
  *((float *) (((char *) arg0) + 0x28)) = m12;
  *((float *) (((char *) arg0) + 0x24)) = m24;
  *((float *) (((char *) arg0) + 0x18)) = m18;
  *((float *) (((char *) arg0) + 0x10)) = m10;
  *((float *) (((char *) arg0) + 0x14)) = m14;
  *((float *) (((char *) arg0) + 0x20)) = m21;
  *((float *) (((char *) arg0) + 0x2C)) = m22;
}
#pragma pop

#pragma push
#pragma processor 750
extern "C" void fn_801FD3F0(void *arg0, float farg0)
{
  char *obj = (char *) arg0;
  float old_pos = *((float *) (obj + 0x40));
  int index = *((int *) (obj + 0x3C));
  char **slot = *((char ***) (obj + 4));
  float pos = old_pos + farg0;
  char *track = *((char * volatile *) slot);
  int count = *((int *) (track + 0x6D0));
  char *node = track + (((count + index) % count) * 0x24) + 0x10;
  float length = *((float *) (node + 0x20));
  float step = pos * length;
  int temp;
  if (step < 1.0f)
  {
    float *temp2;
    temp2 = (float *) (obj + 0x40);
    *temp2 = pos;
  }
  else
  {
    float inv_length = 1.0f / length;
    index++;
    float old54 = *((float *) (obj + 0x54));
    float old58 = *((float *) (obj + 0x58));
    float old5c = *((float *) (obj + 0x5C));
    float old60 = *((float *) (obj + 0x60));
    float old68 = *((float *) (obj + 0x68));
    step -= 1.0f;
    *((float *) (obj + 0x40)) = old_pos + (farg0 - inv_length);
    count = *((volatile int *) (track + 0x6D0));
    index %= count;
    *((int *) (obj + 0x3C)) = index;
    char *track2 = *((char * volatile *) slot);
    int count2 = *((int *) (track2 + 0x6D0));
    temp = count2 + index;
    node = track2 + ((temp % count2) * 0x24) + 0x10;
    *((float *) (obj + 0x44)) = old54;
    *((float *) (obj + 0x48)) = old58;
    *((float *) (obj + 0x4C)) = old5c;
    *((float *) (obj + 0x50)) = old60;
    *((float *) (obj + 0x64)) = old68;
    char *track3 = *((char * volatile *) slot);
    int count3 = *((int *) (track3 + 0x6D0));
    char *end_node = track3 + ((((count3 + index) + 1) % count3) * 0x24) + 0x10;
    *((float *) (obj + 0x54)) = *((float *) (end_node + 0x0C));
    *((float *) (obj + 0x58)) = *((float *) (end_node + 0x10));
    *((float *) (obj + 0x5C)) = *((float *) (end_node + 0x14));
    *((float *) (obj + 0x60)) = *((float *) (end_node + 0x18));
    char *track4 = *((char * volatile *) slot);
    int count4 = *((int *) (track4 + 0x6D0));
    char *end_node2 = track4 + ((((count4 + index) + 1) % count4) * 0x24) + 0x10;
    *((float *) (obj + 0x68)) = *((float *) (end_node2 + 0x1C));
  }
  char *call_track = **((char ** volatile *) (obj + 4));
  int call_index = *((int *) (obj + 0x3C));
  char *call_nodes = call_track + 0x10;
  int call_count = *((int *) (call_track + 0x6D0));
  int base2 = call_count + call_index;
  char *prev = call_nodes + (((base2 - 1) % call_count) * 0x24);
  char *next = call_nodes + (((base2 + 1) % call_count) * 0x24);
  char *next2 = call_nodes + (((base2 + 2) % call_count) * 0x24);
  fn_801FD144(arg0, prev, node, next, next2, step);
  fn_801FD320(arg0, step);
  float end = *((float *) (obj + 0x68));
  float begin = *((float *) (obj + 0x64));
  *((float *) (obj + 0x6C)) = begin + (step * (end - begin));
}
#pragma pop

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void fn_801FD5E8(void *arg0, float farg0)
{
  float *pm_mul;
  float *prot_mul;
  float *q_out;
  int off;
  char *obj = (char *) arg0;
  char *track;
  char *node;
  char *call_nodes;
  void *inner = *((void **) (obj + 4));
  int idx = *((int *) (((char *) arg0) + 0x3C));
  track = *((char **) inner);
  node = GetTrackNode(track, idx);
  float speed = *((float *) (node + 0x20));
  float t_step;
  float t = *((float *) (obj + 0x40));
  t_step = t + farg0;
  float step = speed * t_step;
  if (step < lbl_80563030)
  {
    *((float *) (obj + 0x40)) = t_step;
  }
  else
  {
    step -= lbl_80563030;
    int cur_idx = *((int *) (obj + 0x3C));
    *((float *) (obj + 0x40)) = (*((float *) (obj + 0x40))) + (farg0 - (lbl_80563030 / speed));
    idx = (cur_idx + 1) % ((*((int *) (track + 0x6D0))) * 2);
    *((int *) (obj + 0x3C)) = idx;
    {
      int g_idx = idx;
      char *g_track = **((char ***) (obj + 4));
      int g_count = *(int *)(g_track + 0x6D0);
      if (g_idx >= g_count && g_idx < g_count * 2)
        node = g_track + 0x10 + (g_count * 2 - g_idx - 1) * 0x24;
      else if (g_idx >= 0)
        node = g_track + 0x10 + (g_idx % g_count) * 0x24;
      else
        node = g_track + 0x10 + (-g_idx) * 0x24;
    }
    *((float *) (obj + 0x44)) = *((float *) (obj + 0x54));
    *((float *) (obj + 0x48)) = *((float *) (obj + 0x58));
    *((float *) (obj + 0x4C)) = *((float *) (obj + 0x5C));
    *((float *) (obj + 0x50)) = *((float *) (obj + 0x60));
    *((float *) (obj + 0x64)) = *((float *) (obj + 0x68));
    char *next_node;
    {
      int g_idx = (*((int *) (obj + 0x3C))) + 1;
      char *g_track = **((char ***) (obj + 4));
      int g_count = *(int *)(g_track + 0x6D0);
      if (g_idx >= g_count && g_idx < g_count * 2)
        next_node = g_track + 0x10 + (g_count * 2 - g_idx - 1) * 0x24;
      else if (g_idx >= 0)
        next_node = g_track + 0x10 + (g_idx % g_count) * 0x24;
      else
        next_node = g_track + 0x10 + (-g_idx) * 0x24;
    }
    *((float *) (obj + 0x54)) = *((float *) (next_node + 0xC));
    *((float *) (obj + 0x58)) = *((float *) (next_node + 0x10));
    *((float *) (obj + 0x5C)) = *((float *) (next_node + 0x14));
    *((float *) (obj + 0x60)) = *((float *) (next_node + 0x18));
    char *next2_node;
    {
      int g_idx = (*((int *) (obj + 0x3C))) + 1;
      char *g_track = **((char ***) (obj + 4));
      int g_count = *(int *)(g_track + 0x6D0);
      if (g_idx >= g_count && g_idx < g_count * 2)
        next2_node = g_track + 0x10 + (g_count * 2 - g_idx - 1) * 0x24;
      else if (g_idx >= 0)
        next2_node = g_track + 0x10 + (g_idx % g_count) * 0x24;
      else
        next2_node = g_track + 0x10 + (-g_idx) * 0x24;
    }
    *((float *) (obj + 0x68)) = *((float *) (next2_node + 0x1C));
    int turn_idx = (*((int *) (obj + 0x3C))) + 1;
    int count = *((int *) (track + 0x6D0));
    if ((turn_idx >= count) && (turn_idx < (count * 2)))
    {
      float qx = *((float *) (obj + 0x54));
      float qy = *((float *) (obj + 0x58));
      float qz = *((float *) (obj + 0x5C));
      float z2 = qz + qz;
      float qw = *((float *) (obj + 0x60));
      float y2 = qy + qy;
      float x2 = qx + qx;
      float yy = qy * y2;
      float zz = qz * z2;
      float wx = qw * x2;
      float xx = qx * x2;
      float yz = qy * z2;
      float m[3][3];
      pm_mul = &m[0][0];
      float rot[3][3];
      prot_mul = &rot[0][0];
      float one = lbl_80563030;
      m[0][0] = one - (yy + zz);
      float m22 = one - (xx + yy);
      m[1][1] = one - (xx + zz);
      float wy = qw * y2;
      float xz = qx * z2;
      float wz = qw * z2;
      float xy = qx * y2;
      m[2][1] = yz - wx;
      m[1][0] = xy - wz;
      m[0][1] = xy + wz;
      m[2][0] = xz + wy;
      m[1][2] = yz + wx;
      m[0][2] = xz - wy;
      m[2][2] = m22;
      float cos_val = (float) cos(lbl_80563048);
      float sin_val = (float) sin(lbl_80563048);
      rot[0][0] = cos_val;
      rot[0][1] = lbl_80563034;
      rot[1][0] = lbl_80563034;
      rot[0][2] = -sin_val;
      rot[1][1] = lbl_80563030;
      rot[1][2] = lbl_80563034;
      rot[2][0] = sin_val;
      rot[2][1] = lbl_80563034;
      rot[2][2] = cos_val;
      MatrixMul801FD5E8(pm_mul, pm_mul, prot_mul);
      float (*qm)[3] = m;
      float trace = qm[2][2] + (qm[0][0] + qm[1][1]);
      if (trace > lbl_80563034)
      {
        float root = (float) mslSqrt(lbl_80563030 + trace);
        float inv_root = lbl_80563040 / root;
        *((float *) (obj + 0x60)) = lbl_80563040 * root;
        *((float *) (obj + 0x54)) = inv_root * (qm[1][2] - qm[2][1]);
        *((float *) (obj + 0x58)) = inv_root * (qm[2][0] - qm[0][2]);
        *((float *) (obj + 0x5C)) = inv_root * (qm[0][1] - qm[1][0]);
      }
      else
      {
        q_out = (float *) (obj + 0x54);
        int i = 0;
        if ((*(volatile float *)&qm[1][1]) > (*(volatile float *)&qm[0][0]))
        {
          i = 1;
        }
        if (qm[2][2] > qm[i][i])
        {
          i = 2;
        }
        int j = (i + 1) % 3;
        int k = (j + 1) % 3;
        float diag_sum = qm[j][j] + qm[k][k];
        float root = (float) mslSqrt(lbl_80563030 + (qm[i][i] - diag_sum));
        float inv_root = lbl_80563040 / root;
        q_out[i] = lbl_80563040 * root;
        q_out[3] = inv_root * (qm[j][k] - qm[k][j]);
        q_out[j] = inv_root * (qm[i][j] + qm[j][i]);
        q_out[k] = inv_root * (qm[i][k] + qm[k][i]);
      }
    }
  }
  int count = *((int *) (track + 0x6D0));
  int cur_idx = *((int *) (obj + 0x3C));
  if ((count - 1) != (cur_idx % count))
  {
    int prev_i = cur_idx - 1;
    char *activeTrack = **((char ***) (obj + 4));
    int call_count = *((int *) (activeTrack + 0x6D0));
    char *prev_node;
    if (prev_i >= call_count && prev_i < call_count * 2)
    {
      off = (call_count * 2 - prev_i - 1) * 0x24;
      call_nodes = activeTrack + 0x10;
      prev_node = call_nodes + off;
    }
    else if (prev_i >= 0)
    {
      off = (prev_i % call_count) * 0x24;
      call_nodes = activeTrack + 0x10;
      prev_node = call_nodes + off;
    }
    else
    {
      off = (-prev_i) * 0x24;
      call_nodes = activeTrack + 0x10;
      prev_node = call_nodes + off;
    }
    int next_i = cur_idx + 1;
    char *next_node;
    if (next_i >= call_count && next_i < call_count * 2)
      next_node = call_nodes + (call_count * 2 - next_i - 1) * 0x24;
    else if (next_i >= 0)
      next_node = call_nodes + (next_i % call_count) * 0x24;
    else
      next_node = call_nodes + (-next_i) * 0x24;
    int next2_i = cur_idx + 2;
    char *next2_node;
    if (next2_i >= call_count && next2_i < call_count * 2)
      next2_node = call_nodes + (call_count * 2 - next2_i - 1) * 0x24;
    else if (next2_i >= 0)
      next2_node = call_nodes + (next2_i % call_count) * 0x24;
    else
      next2_node = call_nodes + (-next2_i) * 0x24;
    fn_801FD144(obj, prev_node, node, next_node, next2_node, step);
  }
  fn_801FD320(obj, step);
  float end_val = *((float *) (obj + 0x68));
  float f64_val = *((float *) (obj + 0x64));
  *((float *) (obj + 0x6C)) = f64_val + (step * (end_val - f64_val));
}
/* Advances a LinearPathTMH along its linear node track by deltaTime: rolls the
 * segment parameter over into the next node (or hands the path back at the end),
 * then refreshes the Hermite position, orientation matrix and scalar output. */
/* Advance a LinearPathTMH along its track by deltaTime: roll the segment parameter into the next node (or release the path at the end), then refresh the Hermite position, orientation matrix and scalar output. */ extern "C" void advanceLinearPathTMH(void* walker, float deltaTime) {
    char* tmh = (char*)walker;
    char** trackSlot = *(char***)(tmh + 4);
    char* track = *trackSlot;
    int nodeIndex = *(int*)(tmh + 0x3C);
    char* node = GetTrackNodeLinear(track, nodeIndex);

    float one = lbl_80563030;
    float nextT;
    float t = *(float*)(tmh + 0x40);
    nextT = t + deltaTime;
    float step = *(float*)(node + 0x20) * nextT;

    if (step < one) {
        *(float*)(tmh + 0x40) = nextT;
    } else if (nodeIndex + 2 < *(int*)(track + 0x6D0)) {
        float invSpeed = one / *(float*)(node + 0x20);
        *(int*)(tmh + 0x3C) += 1;
        float tDelta = deltaTime - invSpeed;
        step -= one;
        *(float*)(tmh + 0x40) = t + tDelta;

        node = GetTrackNodeLinear(**(char***)(tmh + 4), *(int*)(tmh + 0x3C));

        *(float*)(tmh + 0x44) = *(float*)(tmh + 0x54);
        *(float*)(tmh + 0x48) = *(float*)(tmh + 0x58);
        *(float*)(tmh + 0x4C) = *(float*)(tmh + 0x5C);
        *(float*)(tmh + 0x50) = *(float*)(tmh + 0x60);
        *(float*)(tmh + 0x64) = *(float*)(tmh + 0x68);

        char* nextNode = GetTrackNodeLinear(*(char**)(*(char* volatile*)(tmh + 4)), *(int*)(tmh + 0x3C) + 1);
        *(float*)(tmh + 0x54) = *(float*)(nextNode + 0xC);
        *(float*)(tmh + 0x58) = *(float*)(nextNode + 0x10);
        *(float*)(tmh + 0x5C) = *(float*)(nextNode + 0x14);
        *(float*)(tmh + 0x60) = *(float*)(nextNode + 0x18);

        char* nextNode2 = GetTrackNodeLinear(*(char**)(*(char* volatile*)(tmh + 4)), *(int*)(tmh + 0x3C) + 1);
        *(float*)(tmh + 0x68) = *(float*)(nextNode2 + 0x1C);
    } else {
        restockPathObject(tmh);
        *(void**)(tmh + 4) = 0;
        *(int*)(tmh + 0x3C) = -1;
        return;
    }

    int prevIndex;
    char* activeTrack = **(char***)(tmh + 4);
    int curIndex = *(int*)(tmh + 0x3C);
    prevIndex = curIndex - 1;
    char* prevNode = GetTrackNodeLinear(activeTrack, prevIndex);
    char* nextNode = GetTrackNodeLinear(activeTrack, curIndex + 1);
    char* nextNode2 = GetTrackNodeLinear(activeTrack, curIndex + 2);

    fn_801FD144(tmh, prevNode, node, nextNode, nextNode2, step);
    fn_801FD320(tmh, step);

    float endValue = *(float*)(tmh + 0x68);
    float startValue = *(float*)(tmh + 0x64);
    *(float*)(tmh + 0x6C) = startValue + step * (endValue - startValue);
}
#pragma pop
extern "C" void spawnPathProp(void*);
extern "C" float randFloatInRange(int, void*, float, float);
extern "C" float readFrameTime(void);
extern "C" void* memset(void*, int, unsigned long);
extern "C" const char lbl_8033B790[];
extern "C" void* initLinearPathTMH(void* self) {
    /* Initialize a LinearPathTMH object: install its vtable, clear fields, reset entry count. */
    *(const char**)self = lbl_8033B790;
    memset((char*)self + 4, 0, 0x30);
    *(int*)((char*)self + 0x34) = 0;
    return self;
}

static inline void SwapEndianRecords_801FE1D8(unsigned char *b, int count) {
    unsigned char t;
    for (int i = 0; i < count; i++) {
        t = b[0]; b[0] = b[3]; b[3] = t;
        t = b[1]; b[1] = b[2]; b[2] = t;
        t = b[4]; b[4] = b[7]; b[7] = t;
        t = b[5]; b[5] = b[6]; b[6] = t;
        t = b[8]; b[8] = b[0xb]; b[0xb] = t;
        t = b[9]; b[9] = b[0xa]; b[0xa] = t;
        t = b[0xc]; b[0xc] = b[0xf]; b[0xf] = t;
        t = b[0xd]; b[0xd] = b[0xe]; b[0xe] = t;
        t = b[0x10]; b[0x10] = b[0x13]; b[0x13] = t;
        t = b[0x11]; b[0x11] = b[0x12]; b[0x12] = t;
        t = b[0x14]; b[0x14] = b[0x17]; b[0x17] = t;
        t = b[0x15]; b[0x15] = b[0x16]; b[0x16] = t;
        b += 0x18;
    }
}

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling on
extern "C" void swapArchiveEndianSmall(void *unused, unsigned char *block)
{
    /* Byte-swap a 0x348-byte archive block in place: mirror-reverse the 16 bytes at
     * +0x2c, byte-reverse each 32-bit word of the 32 0x18-byte records starting at
     * +0x3c (SwapEndianRecords_801FE1D8), then byte-swap the final three words at
     * +0x33c. `unused` (the block's owner/tag) is never read. */
    unsigned char a;
    a = block[0x2c] & 0xFFFFFFFFu;
    block[0x2c] = block[0x3b];
    block[0x3b] = a;
    a = block[0x2d];
    block[0x2d] = block[0x3a];
    block[0x3a] = a;
    a = block[0x2e];
    block[0x2e] = block[0x39];
    block[0x39] = a;
    a = block[0x2f];
    block[0x2f] = block[0x38];
    block[0x38] = a;
    a = block[0x30];
    block[0x30] = block[0x37];
    block[0x37] = a;
    a = block[0x31];
    block[0x31] = block[0x36];
    block[0x36] = a;
    a = block[0x32];
    block[0x32] = block[0x35];
    block[0x35] = a;
    a = block[0x33];
    block[0x33] = block[0x34];
    block[0x34] = a;
    SwapEndianRecords_801FE1D8(block + 0x3c, 0x20);
    {
        unsigned char b, c, d, e, f;
        b = block[0x33c] & 0xFFFFFFFFu; block[0x33c] = block[0x33f]; block[0x33f] = b;
        d = block[0x33d]; block[0x33d] = block[0x33e]; block[0x33e] = d;
        b = block[0x340]; block[0x340] = block[0x343]; block[0x343] = b;
        e = block[0x341]; block[0x341] = block[0x342]; block[0x342] = e;
        c = block[0x344]; block[0x344] = block[0x347]; block[0x347] = c;
        f = block[0x345]; block[0x345] = block[0x346]; block[0x346] = f;
    }
}
#pragma cplusplus on
#pragma pop

/* Add the drone spawner at record+0x2C to the spawner container: it keeps up to 6
 * entries of {void *spawner; float countdown} starting at +4, count at +0x34
 * (updateSpawnerCountdowns consumes them). The new entry's countdown starts as a
 * random value in [minDelay, maxDelay) read from the spawner's +0x314/+0x318 range. */
extern "C" void addSpawnerEntry(void *container, void *record) {
    char *spawner = (char *)record + 0x2C;
    char *entry;
    int count;
    float minDelay;
    float maxDelay;
    float countdown;

    count = *(int *)((char *)container + 0x34);
    if (count >= 6) {
        Abend_Panic(lbl_8033B638, 6); /* "exceeded limit of %d paths" */
    }
    count = *(int *)((char *)container + 0x34);
    minDelay = *(float *)(spawner + 0x314);
    entry = (char *)container + count * 8;
    maxDelay = *(float *)(spawner + 0x318);
    *(char **)(entry + 4) = spawner;
    countdown = randFloatInRange(0, entry, minDelay, maxDelay);
    count = *(int *)((char *)container + 0x34);
    entry = (char *)container + count * 8;
    *(float *)(entry + 8) = countdown;
    count = *(int *)((char *)container + 0x34);
    *(int *)((char *)container + 0x34) = count + 1;
}

extern "C" void spawnDroneFromPool(void*);
extern "C" float s_floatEpsilon;
#pragma push
#pragma processor 750
extern "C" double __fabs(double);
#pragma push
#pragma processor 750
__declspec(section ".data") extern float s_floatEpsilon;
#pragma push
#pragma scheduling invalid_target
/* Advance each spawner's countdown by the frame delta; when one expires, spawn its pool object and reschedule it with a random delay. */ extern "C" void updateSpawnerCountdowns(void *spawners) {
    #define kSpawnDeltaEpsilon s_floatEpsilon
    #define kSpawnZero lbl_80563034
    #define getDeltaTime readFrameTime
    #define spawnFromPool spawnDroneFromPool
    #define randomInRange randFloatInRange
    float deltaTime = getDeltaTime();
    /* Advances each spawner's countdown by the frame delta; when a countdown
     * expires, spawns its pool object and reschedules it with a random delay. */
    if (!((float)__fabs((double)deltaTime) <= kSpawnDeltaEpsilon)) {
        struct { float value; } thresholdStorage;
        float &threshold = thresholdStorage.value;
        threshold = kSpawnZero;
        char *entry = (char *)spawners + 4;
        int index = 0;
        while (index < *(int *)((char *)spawners + 0x34)) {
            float remaining = *(float *)(entry + 4) - deltaTime;
            *(float *)(entry + 4) = remaining;
            if (remaining <= threshold) {
                spawnFromPool(*(void **)entry);
                void *spawner = *(void **)entry;
                *(float *)(entry + 4) = randomInRange(0, spawner, *(float *)((char *)spawner + 0x314), *(float *)((char *)spawner + 0x318));
            }
            entry += 8;
            ++index;
        }
    }
    #undef randomInRange
    #undef spawnFromPool
    #undef getDeltaTime
    #undef kSpawnZero
    #undef kSpawnDeltaEpsilon
}
#pragma scheduling on
#pragma pop
extern "C" void DrawModelInstance(int);
float randFloatInRange(int, void *, float, float);
extern "C" int fillPathSpawnEntry(void *, void *);
extern const char lbl_8033B638[];
extern const char lbl_8033B654[];
extern char pathSpawnerVtable[];
/* Draws every model instance in a linked node list (instance id at +4, next at +0xC) via DrawModelInstance. */ extern "C" void drawModelInstanceChain(void *unused, void *headNode) {
    /* Walks a linked list of model-instance nodes, updating each one's visibility/distance via DrawModelInstance. Node layout: +4 instance id, +0xC next. */
    void *curNode = headNode;
    while (curNode != 0) {
        DrawModelInstance(*(int *)((char *)curNode + 4));
        curNode = *(void **)((char *)curNode + 0xC);
    }
}

#pragma scheduling invalid_target
/* HermitePathTMH constructor: install pathSpawnerVtable and clear field +0x94 */ extern "C" void initHermitePathTMH(void *tmh) {
    /* Constructor for a 0x98-byte HermitePathTMH object: install its vtable and clear field +0x94. */
    *(char **)tmh = pathSpawnerVtable;
    *(int *)((char *)tmh + 0x94) = 0;
}
// Byte-swaps each 4-byte word of `count` 0x18-byte records (archive endian fixups).
static inline void SwapEndianRecords(unsigned char *b, int count) {
    unsigned char t;
    for (int i = 0; i < count; i++) {
        t = b[0]; b[0] = b[3]; b[3] = t;
        t = b[1]; b[1] = b[2]; b[2] = t;
        t = b[4]; b[4] = b[7]; b[7] = t;
        t = b[5]; b[5] = b[6]; b[6] = t;
        t = b[8]; b[8] = b[0xb]; b[0xb] = t;
        t = b[9]; b[9] = b[0xa]; b[0xa] = t;
        t = b[0xc]; b[0xc] = b[0xf]; b[0xf] = t;
        t = b[0xd]; b[0xd] = b[0xe]; b[0xe] = t;
        t = b[0x10]; b[0x10] = b[0x13]; b[0x13] = t;
        t = b[0x11]; b[0x11] = b[0x12]; b[0x12] = t;
        t = b[0x14]; b[0x14] = b[0x17]; b[0x17] = t;
        t = b[0x15]; b[0x15] = b[0x16]; b[0x16] = t;
        b += 0x18;
    }
}

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling on
extern "C" void swapArchiveEndian(void *unused, unsigned char *p)
{
  /* Byte-swap a 0x700-byte archive block in place: mirror-reverse the 16 bytes at
     +0x2c, byte-reverse each 32-bit word of the 72 0x18-byte records starting at
     +0x3c (SwapEndianRecords), then mirror-reverse the final word at +0x6fc.
     `unused` (the block's owner/tag) is never read. */
  unsigned char a;
  unsigned char a_b2;
    unsigned char __repair_a_2;
      unsigned char __repair_a3_1;
          unsigned char __repair_a8_1;
  a = p[0x2c] & 0xFFFFFFFFu;
  p[0x2c] = p[0x3b];
  p[0x3b] = a;
  __repair_a3_1 = p[0x2d];
  p[0x2d] = p[0x3a];
  p[0x3a] = __repair_a3_1;
  __repair_a_2 = p[0x2e];
  p[0x2e] = p[0x39];
  p[0x39] = __repair_a_2;
  a_b2 = p[0x2f];
  p[0x2f] = p[0x38];
  p[0x38] = a_b2;
  a = p[0x30];
  p[0x30] = p[0x37];
  p[0x37] = a;
  a = p[0x31];
  p[0x31] = p[0x36];
  p[0x36] = a;
  a = p[0x32];
  p[0x32] = p[0x35];
  p[0x35] = a;
  a = p[0x33];
  p[0x33] = p[0x34];
  p[0x34] = a;
  SwapEndianRecords(p + 0x3c, 0x48);
  a = p[0x6fc];
  p[0x6fc] = p[0x6ff];
  p[0x6ff] = a;
  __repair_a8_1 = p[0x6fd];
  p[0x6fd] = p[0x6fe];
  p[0x6fe] = __repair_a8_1;
}
#pragma pop
/* Append the trkef path record at record+0x2C as the spawner's next PathSpawnEntry (4 max, panic beyond). */ extern "C" void addPathSpawnEntry(void *spawner, void *record) {
#define hermitePathLimitMsg lbl_8033B654
    /* Append a path entry (at entry+0x2C) to the container, filling slot fields; max 4 entries. */
    char *pathData = (char *)record + 0x2C;
    int count = *(int *)((char *)spawner + 0x94);
    if (count >= 4)
        Abend_Panic(hermitePathLimitMsg);
    count = *(int *)((char *)spawner + 0x94);
    char *slot = (char *)spawner + count * 0x24;
    *(char **)(slot + 4) = pathData;
    fillPathSpawnEntry(spawner, slot + 4);
    ++*(int *)((char *)spawner + 0x94);
#undef hermitePathLimitMsg
}

extern "C" void updateContinuousPathSpawns(void *container) {
    /* Spawn a prop from each path-spawn entry marked PATH_SPAWN_CONTINUOUS every frame. */
    PathSpawnEntry *entry = (PathSpawnEntry *)((char *)container + 4);
    int index = 0;
    while (index < *(int *)((char *)container + 0x94)) {
        if (entry->mode == PATH_SPAWN_CONTINUOUS)
            spawnPathProp(entry);
        ++entry;
        ++index;
    }
}

extern "C" void updateTimedPathSpawns(void *container) {
    /* Advance each timed path-spawn entry's countdown by the frame delta; when it
     * expires, spawn the prop and reschedule it with a random delay. */
    float expiryThreshold = 0.0f;
    PathSpawnEntry *entry = (PathSpawnEntry *)((char *)container + 4);
    int index = 0;
    while (index < *(int *)((char *)container + 0x94)) {
        if (entry->mode == PATH_SPAWN_TIMED) {
            float remaining = entry->nextSpawn - readFrameTime();
            entry->nextSpawn = remaining;
            if (remaining < expiryThreshold) {
                typedef float (*RandomInRangeFn)(int, float, float);
                spawnPathProp(entry);
                entry->nextSpawn = ((RandomInRangeFn)randFloatInRange)(0, entry->minDelay, entry->maxDelay);
            }
        }
        ++entry;
        ++index;
    }
}
#pragma scheduling reset
extern const char sPoolKey[5];
extern const char sStartKey[6];
extern const char sFinishKey[7];
extern "C" void* findParamObject(int);
extern "C" char* strncpy(char*, const char*, unsigned long);
#pragma use_lmw_stmw off
extern "C" int fillPathSpawnEntry(void *spawners, void *entry) {
    // Fill one PathSpawnEntry (poolName, spawn mode, end behavior, and the
    // timed-mode delay range) of the spawner container from the trkef record
    // its source points at; panics when the record has no trkef entry.
    struct Obj {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual const char *getName(const char *);
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual float getFloat(const char *);
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual unsigned short getUshort(const char *, const char *);
    };
    const char *base = sLinearPathTMHName; /* property names follow this name string in .data */
    const char *initPropName = base + 0xA0;  /* "init" */
    const char *loopPropName = base + 0xB0;  /* "loop" */
    Obj *obj = (Obj *)findParamObject(*(int *)entry);
    if (obj == 0) {
        Abend_Panic(base + 0xC8); /* "path: hermite paths must have an entry in some trkef file" */
    }
    strncpy((char *)entry + 4, obj->getName(sPoolKey), 0x10);
    *((char *)entry + 0x13) = 0;
    *(unsigned short *)((char *)entry + 0x14) = obj->getUshort(sStartKey, initPropName);
    *(unsigned short *)((char *)entry + 0x16) = obj->getUshort(sFinishKey, loopPropName);
    if (*(unsigned short *)((char *)entry + 0x14) == 1) {
        float intervalMax;
        float zero;
        *(float *)((char *)entry + 0x18) = obj->getFloat(base + 0x104); /* "interval_min" */
        intervalMax = obj->getFloat(base + 0x114); /* "interval_max" */
        zero = lbl_80563034;
        *(float *)((char *)entry + 0x1C) = intervalMax;
        *(float *)((char *)entry + 0x20) = zero;
    }
}
/* Scalar deleting destructor (vtable pathSpawnerVtable slot 0x8) of the path-spawner holder: the class has nothing to tear down, so it only frees the block when shouldDelete is set. */ extern "C" void* deletePathSpawner(void* spawner, int shouldDelete) {
    /* CodeWarrior deleting-destructor helper: free the object via Mem_freeObject
       (fn_80128668) when deleting, then return the object pointer. */
    if (spawner != 0 && shouldDelete > 0) {
        Mem_freeObject(spawner);
    }
    return spawner;
}

extern "C" int stricmp(const char*, const char*);

/* Deleting-destructor helper: free the object through the ring free helper (allocation source 3) when deleteFlag is set, then return it. */ extern "C" void* freeObjectViaMemFree(void* object, int deleteFlag) {
#define MemFreeObject fn_80128668
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        MemFreeObject(object);
    }
    return object;
#undef MemFreeObject
}

extern "C" void releaseDroneToPool(void* object) {
    /* Hands a drone object back to the named pool it was taken from (the drone
       manager's pool table at s_dronePoolTable): looks the pool up by the object's
       name string, finds the object in the pool's in-use list, compacts that
       list and pushes the object onto the pool's unused list. Panics if either
       the pool or the in-use entry cannot be found. */
    char* pool = (char*)s_dronePoolTable;
    char* name = *(char**)object;
    int poolIdx = 0;
    char* poolName = pool;
    while (poolIdx < *(int*)(pool + 0x4C0)) {
        if (stricmp(name, poolName) == 0) {
            pool += poolIdx * DMGR_POOL_SIZE;
            goto foundPool;
        }
        poolName += DMGR_POOL_SIZE;
        poolIdx++;
    }
    pool = NULL;
foundPool:
    if (pool == NULL) {
        Abend_Panic(lbl_8033B7F0, *(char**)object);
    }
    int inUseCount = *(int*)(pool + DMGR_POOL_INUSE_COUNT);
    int foundIdx = 0;
    void* inUseEntry = pool;
    for (int k = inUseCount; k > 0; k--) {
        if (*(void**)((char*)inUseEntry + DMGR_POOL_INUSE) == object) {
            break;
        }
        inUseEntry = (char*)inUseEntry + 4;
        foundIdx++;
    }
    if (foundIdx >= inUseCount) {
        Abend_Panic(lbl_8033B820, inUseCount, *(int*)(pool + DMGR_POOL_UNUSED_COUNT));
    }
    int* shiftPtr = (int*)(pool + (foundIdx + 1) * 4);
    int j = foundIdx + 1;
    for (; j < *(int*)(pool + DMGR_POOL_INUSE_COUNT); j++, shiftPtr++) {
        shiftPtr[19] = shiftPtr[20];
    }
    *(int*)(pool + DMGR_POOL_INUSE_COUNT) -= 1;
    int unusedCount = *(int*)(pool + DMGR_POOL_UNUSED_COUNT);
    *(void**)(pool + DMGR_POOL_UNUSED + unusedCount * 4) = object;
    *(int*)(pool + DMGR_POOL_UNUSED_COUNT) = unusedCount + 1;
}

extern const char strPathCouldNotFindPool[];
extern "C" int stricmp(const char*, const char*);
extern "C" int randomInt(int, int = 0);
void initSpawnedDrone(void*, void*);
void initPathProp(void*, void*);
/* Take one object out of the named drone pool in the global pool table: pick a
   random unused entry, move it onto the pool's in-use list, and initialize it.
   Panics if no pool has that name. Counterpart of releaseDroneToPool. */
extern "C" void spawnDroneFromPool(void *poolName) {
    char *table = (char *)s_dronePoolTable;
    int i = 0;
    char *entry = table;
    char *name = (char *)poolName;
    while (i < DMGR_POOL_TABLE_COUNT(table)) {
        if (stricmp(name, entry) == 0) {
            table += i * DMGR_POOL_SIZE;
            goto found;
        }
        entry += DMGR_POOL_SIZE;
        i++;
    }
    table = 0;
found:
    if (table == 0) {
        Abend_Panic(strPathCouldNotFindPool /* "path: could not find pool %s" */, name);
    }
    int count = *(int *)(table + DMGR_POOL_UNUSED_COUNT);
    if (count > 0) {
        int index = randomInt(0, count);
        int selected = *(int *)(table + DMGR_POOL_UNUSED + index * 4);
        int j = index + 1;
        int *p = (int *)(table + j * 4);
        for (; j < *(int *)(table + DMGR_POOL_UNUSED_COUNT); j++, p++) {
            p[3] = p[4];
        }
        *(int *)(table + DMGR_POOL_UNUSED_COUNT) -= 1;
        initSpawnedDrone((void *)selected, name);
        int inUseCount = *(int *)(table + DMGR_POOL_INUSE_COUNT);
        *(int *)(table + DMGR_POOL_INUSE + inUseCount * 4) = selected;
        *(int *)(table + DMGR_POOL_INUSE_COUNT) = inUseCount + 1;
    }
}

extern "C" void restockPathObject(void *object) {
    // Return a path object to the pool named by its first field: find that pool,
    // remove the object from the pool's in-use list, and push it back onto the
    // unused list. Logs (and carries on) if the pool or the in-use slot is missing.
    PathPool *pool = (PathPool *)gPathPoolTable;
    char *name = *(char **)object;
    int i = 0;
    PathPool *scan = pool;
    while (i < ((PathPoolTable *)pool)->poolCount) {
        if (stricmp(name, scan->name) == 0) {
            pool = pool + i;
            goto foundEntry;
        }
        scan = scan + 1;
        i++;
    }
    pool = 0;
foundEntry:
    if (pool == 0) {
        Abend_Panic(lbl_8033B7F0, *(char **)object);
    }
    int inUseCount = pool->inUseCount;
    int slotIdx = 0;
    void *scanPtr = pool;
    for (int k = inUseCount; k > 0; k--) {
        if (*(void **)((char *)scanPtr + 0x30) == object) {
            break;
        }
        scanPtr = (char *)scanPtr + 4;
        slotIdx++;
    }
    if (slotIdx >= inUseCount) {
        Abend_Panic(lbl_8033B820, inUseCount, pool->unusedCount);
    }
    int *shiftPtr = (int *)((char *)pool + (slotIdx + 1) * 4);
    int j = slotIdx + 1;
    for (; j < pool->inUseCount; j++, shiftPtr++) {
        shiftPtr[11] = shiftPtr[12];
    }
    pool->inUseCount -= 1;
    int freeCount = pool->unusedCount;
    *(void **)((char *)pool + 0x10 + freeCount * 4) = object;
    pool->unusedCount = freeCount + 1;
}

extern "C" int stricmp(const char *, const char *);
void spawnPathProp(void *spawnEntry) {
    // Spawn a path prop: look up the pool named in the spawner entry (arg0+4) in the
    // global pool table, take a random object off that pool's unused list, initialize
    // it from the entry's source object and add it to the pool's in-use list.
    PathSpawnEntry *entry = (PathSpawnEntry *)spawnEntry;
    PathPool *pool = (PathPool *)gPathPoolTable;
    int poolIndex = 0;
    PathPool *scan = pool;
    while (poolIndex < ((PathPoolTable *)pool)->poolCount) {
        if (stricmp(entry->poolName, scan->name) == 0) {
            pool = pool + poolIndex;
            goto found;
        }
        scan = scan + 1;
        poolIndex++;
    }
    pool = 0;
found:
    if (pool == 0) {
        Abend_Panic(strPathCouldNotFindPool, entry->poolName);
    }
    int freeCount = pool->unusedCount;
    if (freeCount > 0) {
        int randomIndex = randomInt(0, freeCount);
        void *prop = pool->unused[randomIndex];
        int shiftIndex = randomIndex + 1;
        void **slot = (void **)((char *)pool + shiftIndex * 4);
        for (; shiftIndex < pool->unusedCount; shiftIndex++, slot++) {
            slot[3] = slot[4];
        }
        pool->unusedCount -= 1;
        initPathProp(prop, spawnEntry);
        int inUseIndex = pool->inUseCount;
        pool->inUse[inUseIndex] = prop;
        pool->inUseCount = inUseIndex + 1;
    }
}

#pragma push
#pragma use_lmw_stmw off
/* Lazily create the DroneManager object for this slot, register it, and update its active range. */
/* Lazily create the large DroneManager (64 path segments) held at holder+4, register it with the draw list, then add a path entry covering [start, start+0x2C). */ extern "C" void addLargeDronePathEntry(void *holder, int drawList, int start, int unused) {
    void *manager = *(void **)((char *)holder + 4);
    int end = start + 0x2C;
    if (manager == 0) {
        manager = operatorNew(0x14CC, lbl_8033B86C);
        if (manager != 0) {
            *(void **)manager = (void *)lbl_8033B880;
            fn_8002F53C((char *)manager + 4, (void *)ctorDronePathElement, (void *)freeDroneSegment, 0x40, 0x40);
            *(int *)((char *)manager + 0x1004) = 0;
            installDronePoolTable((char *)manager + 0x1008);
        }
        *(void **)((char *)holder + 4) = manager;
        MlistAddDrawEntry(drawList, manager);
    }
    addLargeDronePathSegment(*(void **)((char *)holder + 4), start, end);
}
#pragma pop
/* Construction callback for fn_8002F53C's pool: zero each element's first two words (its list links). */
/* Construction callback for the drone-path pool: zero each element's first two words (its list links). */ extern "C" void ctorDronePathElement(void* element) {
    *(int*)element = 0;
    *((int*)element + 1) = 0;
}

extern "C" char* strncpy(char*, const char*, unsigned long);
/* Virtual slot-0x20 handler of the linear drone holder class: forward a pool-reset request (flag 0) to the DroneManager held at self+4, if one exists. */ extern "C" void resetLinearDronePools(void* self) {
    // Forward a pool-reset request (flag 0) to the drone manager held at holder+4, if one exists.
    struct DroneManagerIf {
        virtual void v0(); virtual void v1(); virtual void v2();
        virtual void resetPools(int);
    };
    DroneManagerIf* manager = *(DroneManagerIf**)((char*)self + 4);
    if (manager != 0) manager->resetPools(0);
}

/* Draw step of the large DroneManager vtable (slot 0x14): draws every named drone pool in the pool table held at +0x1008 via drawDronePoolTable; updateLargeDronePools is its tick twin. */ extern "C" void drawLargeDronePools(void* object) {
    /* Process the entry pool held at offset 0x1008 of object via drawDronePoolTable. */
    drawDronePoolTable((char*)object + 0x1008);
}

/* No-op virtual method (vtable sLinearDroneTmhVtable, slot 0x1C) of the drone-holder class
 * that owns the DroneManager entry point addLargeDronePathEntry; the sibling class at
 * vtable vtbl_HermiteDroneTMH leaves its slot 0x1C (noopHermiteDroneTmhVirtual1C) empty as well. */
/* Empty virtual method at slot 0x1C of the linear-drone TMH vtable. */ extern "C" void noopLinearDroneTmhVirtual1C(void *self) {

}

/* No-op virtual method (vtable sLinearDroneTmhVtable, slot 0x10: the first virtual after
 * the deleting destructor deleteLinearDroneTMH and the empty complete destructor
 * noopLinearDroneTmhVirtual) of the drone-holder class that owns the DroneManager entry point
 * addLargeDronePathEntry.  The sibling holder class implements this slot as its path-entry
 * adder (addPathSpawnEntry, vtable pathSpawnerVtable slot 0x10); this variant takes no
 * entries, so the handler does nothing. */
/* Empty path-entry virtual (slot 0x10 of sLinearDroneTmhVtable); the sibling class adds via addPathSpawnEntry. */ extern "C" void noopLinearDronePathEntryAdd(void) {

}

/* No-op virtual method (vtable vtbl_HermiteDroneTMH, slot 0x10: the first one after the
 * deleting/complete destructors) of the holder class that owns the DroneManager
 * entry point addSmallDronePathEntry; this class leaves the handler empty. */
/* Empty virtual method at slot 0x1C of the linear-drone TMH vtable. */ extern "C" void noopHermiteDroneTmhVirtual10(void *self) {

}

/* No-op virtual method (vtable vtbl_HermiteDroneTMH, slot 0xC) of the menu/holder class
 * that also owns the DroneManager entry point addSmallDronePathEntry; does nothing here. */
/* Empty path-entry virtual (slot 0xC of vtbl_HermiteDroneTMH); does nothing here. */ extern "C" void noopHermiteDronePathEntryAdd(void) {

}

extern "C" const char vtbl_HermiteDroneTMH[];
#pragma scheduling invalid_target
/* Scalar deleting destructor of HermiteDroneTMH (vtable vtbl_HermiteDroneTMH): restore the vtable and free the object when shouldDelete. */ extern "C" void *deleteHermiteDroneTMH(void *object, int shouldDelete) {
    /* Scalar deleting destructor: reset the vtable; if requested, free the object. */
    if (object != 0) {
        *(void * volatile *)object = (void *)&vtbl_HermiteDroneTMH[0];
        if (shouldDelete > 0) {
            fn_80128668(object);
        }
    }
    return object;
}
/* No-op virtual method (vtable pathSpawnerVtable, slot 0x20) of the path-holder class
 * whose slot 0x10 is the path-entry adder addPathSpawnEntry.  The two drone-holder
 * classes implement this slot as the pool-reset forwarder to the DroneManager
 * at +4 (resetLinearDronePools / resetSmallDronePools); this variant owns no manager, so the
 * handler does nothing. */
/* Empty slot-0x20 pool-reset virtual of the path-holder class; this variant owns no drone manager. */ extern "C" void noopPathSpawnerPoolReset(void) {

}

#pragma small_data off
/* Small drone manager per-frame tick: when the frame delta is not (nearly) zero,
 * advance the drone pool table (PathPoolTable) at +0xE08 by it. */
extern "C" void updateSmallDronePools(void *obj) {
    float value = readFrameTime();
    if (!((float)__fabs((double)value) <= s_floatEpsilon)) {
        updatePathPools((char *)obj + 0xE08, value);
    }
}
/* Constant virtual getter (returns the fixed value 3); likely a count/type reported through a dispatch table. */
/* Constant-3 virtual getter in the drone path-holder dispatch table; no direct C callers, so it is only reached through the table. */ extern "C" int alwaysThreeInterfaceStub(void) { return 3; }

extern "C" void addSmallDronePathSegment(void* manager, int record, int name) {
    /* Append a drone path segment to a small DroneManager: build the next segment
     * of its list from the spawn record, file it under its name in the manager's
     * pool table at +0xE08, and count it.  Past 32 segments the game panics with
     * the total drone limit message. */
    char* mgr = (char*)manager;
    if (*(int*)(mgr + 0xE04) >= 0x20) {
        Abend_Panic(STR_PATH_DRONE_LIMIT);
    }
    initSmallDronePathSegment(mgr + *(int*)(mgr + 0xE04) * 0x70 + 4, record, name);
    addPathObjectToPool(mgr + 0xE08, mgr + *(int*)(mgr + 0xE04) * 0x70 + 4);
    ++*(int*)(mgr + 0xE04);
}

extern double __fabs(double);
#pragma push
#pragma small_data off
/* Large drone manager per-frame tick: advance the drone pool table at +0x1008 by the frame delta when it is not (nearly) zero. */
extern "C" void updateLargeDronePools(void *obj) {
    float value = readFrameTime();
    if (!((float)__fabs((double)value) <= s_floatEpsilon)) {
        updateDronePools((char *)obj + 0x1008, value);
    }
}
#pragma pop
/* Constant virtual getter (returns the fixed value 3); likely a count/type reported through a dispatch table. */
/* Constant virtual getter of the large drone-manager class: always reports 3 (the small manager's identical slot is alwaysThreeInterfaceStub). */ extern "C" int alwaysThreeLargeInterfaceStub(void) { return 3; }

/* Append a drone path segment to the large DroneManager: build the next segment from the spawn record, file it under its name in the manager's pool table, and count it. Past 64 segments the game panics on the limit. */ extern "C" void addLargeDronePathSegment(void* manager, int spawnRecord, int poolName) {
 // Append a drone path segment to a DroneManager: build the next segment of its
 // list from the spawn record, file it under its name in the manager's pool
 // table, and count it.  Past 64 segments the game logs the limit overflow and
 // writes the segment anyway.
 char* mgr = (char*)manager;
 if (DMGR_PATH_COUNT(mgr) >= DMGR_PATH_MAX) Abend_Panic(STR_PATH_DRONE_LIMIT);
 initDronePathSegment(DMGR_PATH(mgr, DMGR_PATH_COUNT(mgr)), spawnRecord, poolName);
 addDroneToPool(DMGR_POOLS(mgr), DMGR_PATH(mgr, DMGR_PATH_COUNT(mgr)));
 ++DMGR_PATH_COUNT(mgr);
}

/* Install a path-pool table as the global one and reset its pool count to zero. */
/* Install the drone-path pool table as the global one and reset its pool count (offset 0x2C0) to zero. */ extern "C" void installDronePathPoolTable(void *pathPoolTable) {
#define s_pathPoolTable gPathPoolTable
    s_pathPoolTable = pathPoolTable;
    *(int *)((char *)pathPoolTable + 0x2C0) = 0;
#undef s_pathPoolTable
}

extern "C" void* destroyPathPools(void* table, int shouldFree) {
    /* Destructor of the path-pool member: drop the global gPathPoolTable and,
     * when shouldFree > 0, free the pool object itself. Returns the pointer. */
    if (table != 0) {
        gPathPoolTable = 0;
        if (shouldFree > 0) {
            fn_80128668(table);
        }
    }
    return table;
}

/* Advance the in-use drones of every pool in a PathPoolTable (count at +0x2C0) by dt. */ extern "C" void updatePathPools(void* table, float dt) {
    /* Update each of the container's 0x58-sized entries (count at +0x2C0). */
    char* pool = (char*)table;
    int i = 0;
    while (i < *(int*)((char*)table + 0x2C0)) {
        advancePoolDrones(table, pool, dt);
        pool += 0x58;
        ++i;
    }
}

extern "C" void drawDroneGroup(void*, void*);
void drawDroneGroup(void*, void*);
extern "C" void drawDronePoolGroups(void*);
/* DroneManager draw pass: iterates the pool's groups (count at +0x2C0, stride 0x58) and calls drawDroneGroup on each. */ extern "C" void drawDronePoolGroups(void* pool) {
    char* group;
    int n;

    /* Iterates over the pool entries at arg0 (count at +0x2C0) and applies
     * drawDroneGroup to each 0x58-byte entry. */
    n = 0;
    group = (char*)pool;
    while (n < *(int*)((char*)pool + 0x2C0)) {
        drawDroneGroup(pool, group);
        group += 0x58;
        n++;
    }
}

extern "C" void initPathPool(void*, char*, const char*);
#pragma use_lmw_stmw off
/* Files a path prop under its pool name in a spawner's pool table: looks for the
 * PathPool of that name (count at +0x2C0), opening a new one when the name is new,
 * and appends the prop to that pool's unused list.  Past 8 pools, or 8 objects in
 * one pool, the game logs the overflow and stores it anyway. */
extern "C" void addPathObjectToPool(void *poolTable, void *object) {
    const char *name = *(const char **)object;
    int poolIndex = 0;
    PathPool *poolScan = (PathPool *)poolTable;
    PathPool *pool;
    while (poolIndex < PATH_POOL_TABLE_COUNT(poolTable)) {
        if (stricmp(name, (char *)poolScan) == 0) {
            pool = (PathPool *)poolTable + poolIndex;
            goto found;
        }
        poolScan++;
        poolIndex++;
    }
    pool = 0;
found:
    if (pool == 0) {
        if (PATH_POOL_TABLE_COUNT(poolTable) >= PATH_POOL_MAX) {
            Abend_Panic(STR_PATH_POOL_LIMIT, PATH_POOL_MAX);
        }
        pool = (PathPool *)poolTable + PATH_POOL_TABLE_COUNT(poolTable);
        initPathPool(poolTable, (char *)pool, *(const char **)object);
        PATH_POOL_TABLE_COUNT(poolTable) += 1;
    }
    if (pool->unusedCount + 1 > PATH_POOL_OBJECT_MAX) {
        Abend_Panic(STR_PATH_POOL_OBJECT_LIMIT, PATH_POOL_OBJECT_MAX);
    }
    int slotIndex = pool->unusedCount;
    pool->unused[slotIndex] = object;
    pool->unusedCount = slotIndex + 1;
}
/* Initialize a named pool slot: copy up to 16 bytes of the name, terminate it, and clear its item/in-use counts. */
extern "C" void initPathPool(void* poolTable, char* slot, const char* name) {
    strncpy(slot, name, 0x10);
    slot[0xF] = 0;
    *(int*)(slot + 0x50) = 0;
    *(int*)(slot + 0x54) = 0;
}

void advancePoolDrones(void* table, void* pool, float dt) {
    /* Advance every in-use drone of one path pool by dt: advanceDroneAlongPath walks each
     * drone along its path.  table is the whole PathPoolTable, passed through
     * unused; pool is the PathPool whose inUse[] list (count at +0x54) is walked. */
    char *entry = (char *)pool;
    int i = 0;
    while (i < *(int *)((char *)pool + 0x54)) {
        ((void (*)(void*, float))advanceDroneAlongPath)(*(void **)(entry + 0x30), dt);
        entry += 4;
        i++;
    }
}

#pragma dont_inline on
/* Draw every in-use drone in a group: object pointers at +0x30 (stride 4), count at +0x54. */ void drawDroneGroup(void* unused, void* group) {
    /* Call drawDroneObject for each in-use entry's object pointer (entries at +0x30, stride 4, count at +0x54). */
    void* entry;
    int i;
    i = 0;
    entry = group;
    while (i < *(int*)((char*)group + 0x54)) {
        drawDroneObject(*(void**)((char*)entry + 0x30));
        entry = (char*)entry + 4;
        i++;
    }
}
#pragma dont_inline reset
extern "C" void* s_dronePoolTable;
/* Install the global object-pool table and zero its registered-pool count at +0x4C0. */
/* Install the global object-pool table and zero its registered-pool count at +0x4C0. */ void installDronePoolTable(void* objectPoolTable) {
    s_dronePoolTable = objectPoolTable;
    *(int*)((char*)objectPoolTable + 0x4C0) = 0;
}

/* Clear the global drone pool table pointer; when shouldFree > 0 also free the pool object through the ring heap. */ extern "C" void* clearDronePoolTable(void* pool, int shouldFree) {
    /* Clear the global pool pointer; optionally free the pool object. */
    if (pool != 0) {
        s_dronePoolTable = 0;
        if (shouldFree > 0) {
            fn_80128668(pool);
        }
    }
    return pool;
}

extern "C" void advanceDronePoolDrones(void*, void*, float);
extern "C" void updateDronePools(void* table, float dt) {
    /* Advance the in-use drones of every DronePool in a drone pool table
     * (pool count at +0x4C0, pools at stride 0x98) by dt. */
    char* pool = (char*)table;
    int i = 0;
    while (i < *(int*)((char*)table + 0x4C0)) {
        advanceDronePoolDrones(table, pool, dt);
        pool += 0x98;
        i++;
    }
}

extern "C" void drawDronePoolObjects(void*, void*);
extern "C" void advanceActiveDrone(void*, float);
void drawActiveDrone(void*);
/* Draw every named DronePool in a drone pool table (count at +0x4C0, pools at stride 0x98) by drawing each pool's in-use drones. */ void drawDronePoolTable(void* table) {
    void* pool;
    int i;

    /* Calls drawDronePoolObjects for each 0x98-byte entry in the container (count at +0x4C0). */
    i = 0;
    pool = table;
    while (i < *(int*)((char*)table + 0x4C0)) {
        drawDronePoolObjects(table, pool);
        pool = (char*)pool + 0x98;
        i++;
    }
}

extern "C" int stricmp(const char *, const char *);
#pragma use_lmw_stmw off
/* Files a drone path segment under its pool name in a DroneManager's pool table:
 * looks for the DronePool of that name (count at +0x4C0), opening a new one when
 * the name is new, and appends the segment to that pool's unused list.  Past 8
 * pools, or 16 objects in one pool, the game logs the overflow and stores it
 * anyway. */
void addDroneToPool(void *poolTable, void *object) {
    const char *name = *(const char **)object;
    int poolIndex = 0;
    DronePool *poolScan = (DronePool *)poolTable;
    DronePool *pool;
    while (poolIndex < DMGR_POOL_TABLE_COUNT(poolTable)) {
        if (stricmp(name, (char *)poolScan) == 0) {
            pool = (DronePool *)poolTable + poolIndex;
            goto found;
        }
        poolScan++;
        poolIndex++;
    }
    pool = 0;
found:
    if (pool == 0) {
        if (DMGR_POOL_TABLE_COUNT(poolTable) >= DMGR_POOL_MAX) {
            Abend_Panic(STR_PATH_POOL_LIMIT, DMGR_POOL_MAX);
        }
        pool = (DronePool *)poolTable + DMGR_POOL_TABLE_COUNT(poolTable);
        initDronePool(poolTable, pool, *(int *)object);
        DMGR_POOL_TABLE_COUNT(poolTable) += 1;
    }
    if (pool->unusedCount + 1 > DMGR_POOL_OBJECT_MAX) {
        Abend_Panic(STR_PATH_POOL_OBJECT_LIMIT, DMGR_POOL_OBJECT_MAX);
    }
    int slotIndex = pool->unusedCount;
    pool->unused[slotIndex] = object;
    pool->unusedCount = slotIndex + 1;
}
/* Initialize a named DronePool slot: copy up to 16 chars of the name, terminate it, and clear unusedCount/inUseCount (+0x90/+0x94). */ extern "C" void initDronePool(void *poolTable, void *pool, int name) {
    /* Initialize a named container slot: copy up to 16 chars of the name, terminate it,
     * and clear the two counters at +0x90/+0x94 (e.g. item count / secondary count). */
    strncpy((char *)pool, (const char *)name, 0x10);
    ((char *)pool)[0xF] = 0;
    *(int *)((char *)pool + 0x90) = 0;
    *(int *)((char *)pool + 0x94) = 0;
}

extern "C" void advanceDronePoolDrones(void* table, void* pool, float dt) {
    /* Advance every in-use drone of one drone pool by dt (table is the whole
     * manager's table, passed through unused).  Walks the pool's inUse[] list
     * (DMGR_POOL_INUSE at +0x50, count at DMGR_POOL_INUSE_COUNT +0x94) and
     * steps each drone along its path. */
    char* entry = (char*)pool;
    int index = 0;
    goto check;
body:
    advanceActiveDrone(*(void**)(entry + 0x50), dt);
    entry += 4;
    index++;
check:
    if (index < *(int*)((char*)pool + 0x94))
        goto body;
}

#pragma dont_inline on
/* Draw every drone in the pool's pointer list (+0x50, count at +0x94) via drawActiveDrone. */ extern "C" void drawDronePoolObjects(void* table, void* pool) {
    /* For each pointer in the list at arg1+0x50 (count at arg1+0x94), invoke drawActiveDrone. */
    void* slot;
    int i;
    i = 0;
    slot = pool;
    while (i < *(int*)((char*)pool + 0x94)) {
        drawActiveDrone(*(void**)((char*)slot + 0x50));
        slot = (char*)slot + 4;
        i++;
    }
}
#pragma dont_inline reset
extern "C" void* __array_delete(void*, void*, int, int);
#pragma dont_inline on
/* Destroy SHMainMenu: tear down the subobject at offset 0xE08, then destroy the
 * 0x20 inline elements at offset 4 (0x70 bytes each) using freeSmallDroneSegment as the
 * element destructor (__array_delete runs the destructor over the array). */
SHMainMenu::~SHMainMenu() {
    destroyPathPools((char *)this + 0xE08, -1);
    __array_delete((char *)this + 4, (void *)freeSmallDroneSegment, 0x70, 0x20);
}
#pragma dont_inline on
/* Deleting destructor for SHMainMenu: destroys the subobject at offset 0x1008,
 * destroys 0x40 inline elements at offset 4 using freeDroneSegment as element
 * destructor, then frees storage when requested. */
extern "C" void* __dt__10SHMainMenuFv_801FFA68(void* thisPtr, int shouldDelete) {
    if (thisPtr != 0) {
        clearDronePoolTable((char*)thisPtr + 0x1008, -1);
        __array_delete((char*)thisPtr + 4, (void*)freeDroneSegment, 0x40, 0x40);
        if (shouldDelete > 0) fn_80128668(thisPtr);
    }
    return thisPtr;
}
#pragma dont_inline reset
/* LinearDroneTMH's empty implementation of the virtual stored at vtable
 * sLinearDroneTmhVtable + 0xC, the slot just after the class's deleting destructor
 * deleteLinearDroneTMH (the object is the 8-byte "LinearDroneTMH" built by createLinearDroneTmh).
 * The sibling HermiteDroneTMH leaves the same slot of its vtable vtbl_HermiteDroneTMH
 * empty as well (noopHermiteDronePathEntryAdd), so neither drone path type does anything here. */
/* Empty complete destructor (vtable sLinearDroneTmhVtable, slot 0xC) of the drone-holder
 * class: nothing to tear down; the deleting destructor deleteLinearDroneTMH (slot 0x8)
 * resets the vptr and frees the block. */
/* Empty virtual at vtable slot 0xC of LinearDroneTMH; nothing to tear down (HermiteDroneTMH's same slot is also empty). */ extern "C" void noopLinearDroneTmhVirtual(void) {

}

extern "C" const char sLinearDroneTmhVtable[];
  void createLinearDroneTmh(void);
#pragma scheduling invalid_target
/* LinearDroneTMH scalar deleting destructor: reset the vptr to the class vtable and free the block when requested. */ extern "C" void *deleteLinearDroneTMH(void *object, int shouldDelete) {
    /* Scalar deleting destructor: reset the vtable; if requested, free the object. */
    if (object != 0) {
        *(void * volatile *)object = (void *)sLinearDroneTmhVtable;
        if (shouldDelete > 0) {
            fn_80128668(object);
        }
    }
    return object;
}
#pragma push
#pragma use_lmw_stmw off
/* Lazily creates and initializes the DroneManager object stored at (char*)arg0 + 4, then adds an entry covering [start, start + 0x2C). */
extern "C" void addSmallDronePathEntry(void *holder, int drawList, int start, int unused) {
    /* Lazily create the small DroneManager (32 path segments of 0x70 bytes) held at
     * holder+4, register it with the draw list, then add a path entry covering
     * [start, start+0x2C). Counterpart of addLargeDronePathEntry. */
    void *manager = *(void **)((char *)holder + 4);
    int end = start + 0x2C;
    if (manager == 0) {
        manager = operatorNew(0x10CC, lbl_8033B86C);
        if (manager != 0) {
            *(void **)manager = (void *)lbl_8033B898;
            fn_8002F53C((char *)manager + 4, (void *)zeroSmallDronePathSegment, (void *)freeSmallDroneSegment, 0x70, 0x20);
            *(int *)((char *)manager + 0xE04) = 0;
            installDronePathPoolTable((char *)manager + 0xE08);
        }
        *(void **)((char *)holder + 4) = manager;
        MlistAddDrawEntry(drawList, manager);
    }
    addSmallDronePathSegment(*(void **)((char *)holder + 4), start, end);
}
#pragma pop
/* Array-element constructor passed to fn_8002F53C alongside the deleting
 * destructor freeSmallDroneSegment when the small DroneManager builds its path array
 * (32 elements of 0x70 bytes). Zero the first two words of each new segment. */
/* Array-element constructor for fn_8002F53C: zero the first two words of each new small DroneManager path segment. */ extern "C" void zeroSmallDronePathSegment(void* segment) {
    *(int*)segment = 0;
    *((int*)segment + 1) = 0;
}

/* Virtual slot-0x20 handler of the small drone holder: forward a pool-reset request (flag 0) to the DroneManager held at holder+4, if one exists. */ extern "C" void resetSmallDronePools(void* holder) {
    // Forward a pool-reset request (flag 0) to the drone manager held at holder+4, if one exists.
    struct DroneManagerIf {
        virtual void v0(); virtual void v1(); virtual void v2();
        virtual void resetPools(int);
    };
    DroneManagerIf* manager = *(DroneManagerIf**)((char*)holder + 4);
    if (manager != 0) manager->resetPools(0);
}

/* Draw pass of the DroneManager object (vtable lbl_8033B898, slot 0x14):
 * tail-calls drawDronePoolGroups on the object pool held inline at +0xE08, which walks
 * the pool's groups and draws every object pointer in each of them
 * (drawDroneObject draws one object: model handle at +8, transform at +0xC). */
/* DroneManager draw pass (vtable lbl_8033B898 slot 0x14): draws the drone pool held inline at +0xE08 via drawDronePoolGroups. */ extern "C" void drawDroneManager(void* droneManager) {
    drawDronePoolGroups((char*)droneManager + 0xE08);
}

/* No-op DroneManager hook: retained as an empty function (its body does nothing
 * in this build), adjacent to the draw-pass wrapper drawDroneManager. */
/* Empty virtual method at slot 0x1C of vtbl_HermiteDroneTMH (drone holder class). */ extern "C" void noopHermiteDroneTmhVirtual1C(void) {

}
struct Obj_801FEF90 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(int);
};
#pragma paired off
