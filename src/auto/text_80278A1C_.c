// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include "types.h"

extern f32 sDefaultBoneRange; /* 10.0f: fallback bone-field magnitude */
extern f32 sDefaultBoneZero;  /* 0.0f */
extern f32 sDefaultBoneOne;   /* 1.0f */
extern void* lbl_8055F5F0;
s32 stricmp(const char*, const char*);
extern int sprintf(char*, const char*, ...);
extern void* memset(void*, int, unsigned long);
extern char* strncpy(char*, const char*, unsigned long);
void* loadCarResource(s32, s32);

/* temporary rename scaffolding (removed below) */
#define Vec3_80279004 Vec3
#define Res_80279004 LayoutRes
#define File_80279004 LayoutFile
#define Element_80278A64 BoneElement
#define Entry20EC BoneLink
#define Entry20F4 WheelInfo
#define Res_Vtable_80279004 LayoutResVtable
#define File_Vtable_80279004 LayoutFileVtable
#define v1 travelMin
#define v2 travelMax
#define v3 linkCenter
#define f28 dmgDist
#define f2C weakness
#define b30 welded
#define id1 boneI
#define id2 boneJ
#define items20EC boneLinks
#define count20F0 linkCount

typedef struct Node_80279254 {
    u8 pad0[0x20EC];
    s32 boneConnections;        /* 0x20EC allocated bone-connection array */
    u8 pad20F0[0x348];
    void* modelFile;            /* 0x2438 loaded car resource file handle */
    char name[0x20];            /* 0x243C resource name */
    s32 count;                  /* 0x245C reference count */
    struct Node_80279254* next; /* 0x2460 next node in gCarResourceList */
} Node_80279254;
typedef Node_80279254 CarResourceNode;
#define gCarResourceList     lbl_8055F5F0 /* head of loaded car resource list */

extern void* operatorNew(s32, const char*);
extern s32 isResourceRegistered(char*);
extern void* getValueFile(char*);
extern void releaseValueFile(void*);
extern void Abend_Log(const char*, ...);
extern void Abend_Panic(const char*, ...);
extern void* operatorNewArray(s32, const char*);
extern const char* s_wheel_positions[4];
__declspec(section ".sdata") extern const char s_bone_name_fmt[];
__declspec(section ".sdata") extern const char s_link_tag[];
__declspec(section ".sdata") extern const char s_link_bone_i[];
__declspec(section ".sdata") extern const char s_link_bone_j[];
__declspec(section ".sdata") extern const char s_link_linear[];
__declspec(section ".sdata") extern const char s_link_planar[];
__declspec(section ".sdata") extern const char s_link_break_force[];
__declspec(section ".sdata") extern const char s_wheel_bone_id[];
__declspec(section ".sdata") extern const char s_wheel_x_scale[];
__declspec(section ".sdata") extern const char s_wheel_y_scale[];
__declspec(section ".sdata") extern const char s_wheel_z_scale[];
static char s_travel_min[] = "travel_min";
static char s_travel_max[] = "travel_max";
static char s_link_center[] = "link_center";
static char s_is_welded[] = "is_welded";
static char s_weakness[] = "weakness";
static char s_dmg_dist[] = "dmg_dist";
static char s_warn_bad_bone[] = "layout: WARNING: Car \"%s\" using bad bone info for bone %d";
static char s_bone_conn[] = "layout: bone conn";
static char s_link_out_of_range[] = "layout: link: \"i\" out of range (%d)";
static char s_wheel[] = "wheel_%s";
static char s_warn_no_bone[] = "layout: WARNING: No bone info for car \"%s\"";

extern char lbl_80347690[];
extern const char carLayoutAllocLabel[4];
extern const char boundsResourceName[4];
extern const char minBoundKeyFormat[4];
extern const char maxBoundKeyFormat[4];
typedef struct Vec3 { f32 x, y, z; } Vec3;
#pragma cplusplus on
struct LayoutRes {
    virtual const char* getName();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual s32 getInt(const char*);
    virtual void slot6();
    virtual f32 getFloat(const char*);
    virtual f32 getFloatDefault(const char*, f32);
    virtual void slot9();
    virtual u8 getByte(const char*, s32);
    virtual Vec3 getVec(const char*);
};
struct LayoutFile {
    virtual LayoutRes* getRes(const char*);
    virtual LayoutRes* getChild(s32);
    virtual int hasRes(const char*);
};
struct BoneElement {
    s32 id;
    Vec3 travelMin;
    Vec3 travelMax;
    Vec3 linkCenter;
    f32 dmgDist;
    f32 weakness;
    u8 welded;
    u8 pad[3];
};
struct BoneLink {
    s32 boneI;
    s32 boneJ;
    f32 f8;
    f32 fC;
    f32 f10;
};
struct WheelInfo {
    s32 id;
    f32 f4;
    f32 f8;
    f32 fC;
};
struct CarObject {
    s32 count;
    s32 unk4;
    u8 pad8[0x30];
    BoneElement elems[0xA1];
    void* boneLinks;
    s32 linkCount;
    WheelInfo wheels[4];
};
 struct LayoutResVtable {
     virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
     virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
     virtual void s8(); virtual void s9(); virtual void s10();
     virtual Vec3 getVec(const char*);
 };
 struct LayoutFileVtable {
     virtual LayoutResVtable* getRes(const char*);
     virtual void slot1();
     virtual int hasRes(const char*);
 };
 #pragma cplusplus reset

/* Resource-existence predicate stub: callers (e.g. runKioskDemoSelection's attract-movie check) pass a resource name; this build unconditionally reports it missing (FALSE). */
s32 resourceExists(const char *name) {
    return 0;
}

/* No-op menu action handler: the UI-command dispatch in isSecondaryEventListValid calls this
 * for one of its commands, which does nothing in this build. */
/* Empty UI-command handler dispatched for one command in isSecondaryEventListValid. */ void noopUiCommandHandler(void) {
}

#pragma cplusplus on
/* Fill a car-model element's bone fields with fallback defaults when its bone
 * data is missing: +/-10 for the x/y/z half-extents, 0 for the offsets and 1 for
 * the scale. */
extern "C" void initDefaultBoneFields(void* elem) {
    f32 one;
    f32 zero = sDefaultBoneZero;
    f32 negRange;
    f32 range = sDefaultBoneRange;
    f32 *fields = (f32*)elem;

    negRange = -range;
    one = sDefaultBoneOne;
    fields[4] = range;
    fields[1] = negRange;
    fields[2] = negRange;
    fields[3] = negRange;
    fields[5] = range;
    fields[6] = range;
    fields[7] = zero;
    fields[8] = zero;
    fields[9] = zero;
    fields[11] = one;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
/* Load a car's bone layout from its resource files: per-bone travel min/max extents and link
 * center (scaled by 0.0254 m/inch), weld/weakness/damage-distance fields, the bone-connection
 * link list, and the four wheel scales; falls back to defaults for missing bones. */
extern "C" void loadCarBoneLayout(CarObject *car, LayoutFile *boneFile, LayoutFile *boneModFile, s32 carName)
{
  char boneName[0x20];
  char wheelName[0x20];
  struct Keys
  {
    const char *k[4];
  } keys;
      Vec3 travelMin;
    Vec3 travelMax;
    Vec3 linkCenter;
  if (boneFile != NULL)
  {
    car->count = 0;
    f32 scale = 0.0254f;
    {
              BoneElement *bone;
        LayoutRes *boneRes;
        LayoutRes *layoutRes;
      s32 i;
      bone = car->elems;
      car->unk4 = 0;
      for (i = 1; i < 0xA2; i++, bone++)
      {
        bone->id = i;
        sprintf(boneName, s_bone_name_fmt, i);
        if (!boneFile->hasRes(boneName))
        {
          break;
        }
        boneRes = boneFile->getRes(boneName);
        car->count = i + 1;
        layoutRes = boneRes;
        if (boneModFile != NULL)
        {
          if (boneModFile->hasRes(boneName))
          {
            layoutRes = boneModFile->getRes(boneName);
          }
        }
        if (boneRes != NULL)
        {
                      travelMin = layoutRes->getVec(s_travel_min);
            bone->travelMin.x = travelMin.x;
            bone->travelMin.y = travelMin.y;
            bone->travelMin.z = travelMin.z;
            bone->travelMin.x *= scale;
            bone->travelMin.y *= scale;
            bone->travelMin.z *= scale;
            travelMax = layoutRes->getVec(s_travel_max);
            bone->travelMax.x = travelMax.x;
            bone->travelMax.y = travelMax.y;
            bone->travelMax.z = travelMax.z;
            bone->travelMax.x *= scale;
            bone->travelMax.y *= scale;
            bone->travelMax.z *= scale;
            linkCenter = layoutRes->getVec(s_link_center);
            bone->linkCenter.x = linkCenter.x;
            bone->linkCenter.y = linkCenter.y;
            bone->linkCenter.z = linkCenter.z;
            bone->linkCenter.x *= scale;
            bone->linkCenter.y *= scale;
            bone->linkCenter.z *= scale;
            bone->welded = boneRes->getByte(s_is_welded, 0);
            bone->weakness = boneRes->getFloat(s_weakness);
            bone->dmgDist = boneRes->getFloatDefault(s_dmg_dist, 0.2032f);
        }
        else
        {
          Abend_Log(s_warn_bad_bone, carName, i);
          initDefaultBoneFields(bone);
        }
      }
    }

          car->linkCount = 0;
      {
        s32 i = 0;
        LayoutRes *childRes;
      while ((childRes = boneFile->getChild(i++)) != NULL)
      {
        if (stricmp(childRes->getName(), s_link_tag) == 0)
        {
                      car->linkCount += 1;
        }
      }
    }

          car->boneLinks = operatorNewArray(car->linkCount * 0x14, s_bone_conn);
      {
        s32 i = 0;
        car->linkCount = 0;
              LayoutRes *child;
      while ((child = boneFile->getChild(i++)) != NULL)
      {
        if (stricmp(child->getName(), s_link_tag) == 0)
        {
                      BoneLink *link = &((BoneLink *) car->boneLinks)[car->linkCount++];
            link->boneI = child->getInt(s_link_bone_i);
            link->boneJ = child->getInt(s_link_bone_j);
            link->f8 = child->getFloat(s_link_linear);
            link->fC = child->getFloat(s_link_planar);
            link->f10 = child->getFloatDefault(s_link_break_force, 0.0f);
            if ((link->boneI < 1) || (link->boneI >= 0xA2))
            {
              Abend_Panic(s_link_out_of_range, link->boneI);
            }
            if ((link->boneJ < 1) || (link->boneJ >= 0xA2))
            {
              Abend_Panic(s_link_out_of_range, link->boneJ);
            }
        }
      }
    }

    for (s32 i = 0; i < 4; i++)
    {
      keys = *((const struct Keys *) s_wheel_positions); // wheel key names (FL/FR/RL/RR)
      sprintf(wheelName, s_wheel, keys.k[i]);
              LayoutRes *wheelRes = (boneFile->hasRes(wheelName)) ? (boneFile->getRes(wheelName)) : (NULL);
        WheelInfo *wheel = &car->wheels[i];
        memset(wheel, 0, sizeof(WheelInfo));
      if (wheelRes != NULL)
      {
        wheel->id = wheelRes->getInt(s_wheel_bone_id);
        wheel->f4 = wheelRes->getFloatDefault(s_wheel_x_scale, 0.0f);
        wheel->f8 = wheelRes->getFloatDefault(s_wheel_y_scale, 0.0f);
        wheel->fC = wheelRes->getFloatDefault(s_wheel_z_scale, 0.0f);
      }
    }

    return;
  }
  Abend_Log(s_warn_no_bone, carName);
      memset(((u8 *) car) + 4, 0, 0x20E8);
    car->linkCount = 0;
  memset(car->wheels, 0, 0x40);
}
#pragma cplusplus reset
#pragma pop

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void* loadCarResource(s32 name, s32 arg1) {
    #pragma scheduling invalid_target
    char physicsPath[0x80];
    char boneModPath[0x80];
    char boundKey[0x20];
    char* layoutStrings = lbl_80347690;
    char* boundsDst;
    char* resource;
    void* boneModFile;
    void* boneFile;
    Res_Vtable_80279004* boundsRes;
    s32 boundIndex;
    char* resourceName = (char*)name;
    Vec3_80279004 minVec;
    Vec3_80279004 maxVec;

    /* Allocate a car layout resource, attach its physics file and build the bone
     * layout from the bone .mvl/.val files (plus an optional bonemod .bvl), copy
     * the 32 per-bone min/max bounds out of the "bounds" resource, then push the
     * new resource onto the head of gCarResourceList. */
    resource = (char*)operatorNew(0x2464, carLayoutAllocLabel);
    sprintf(physicsPath, layoutStrings + 0xF4, resourceName);
    *(void**)(resource + 0x2438) = getValueFile(physicsPath);
    sprintf(physicsPath, layoutStrings + 0x108, resourceName);
    if (isResourceRegistered(physicsPath) == 0) {
        sprintf(physicsPath, layoutStrings + 0x118, resourceName);
    }
    boneFile = getValueFile(physicsPath);
    sprintf(boneModPath, layoutStrings + 0x128, resourceName);
    if (isResourceRegistered(boneModPath) != 0) {
        boneModFile = getValueFile(boneModPath);
    } else {
        boneModFile = NULL;
    }
    loadCarBoneLayout((CarObject*)resource, (File_80279004*)boneFile, (File_80279004*)boneModFile, (s32)resourceName);
    memset(resource + 0x2138, 0, 0x300);
    if (((File_Vtable_80279004*)boneFile)->hasRes(boundsResourceName) != 0) {
        boundsRes = ((File_Vtable_80279004*)boneFile)->getRes(boundsResourceName);
        boundsDst = resource;
        for (boundIndex = 0; boundIndex < 0x20; boundIndex++) {
            sprintf(boundKey, minBoundKeyFormat, boundIndex);
            minVec = boundsRes->getVec(boundKey);
            *(f32*)(boundsDst + 0x2138) = minVec.x;
            *(f32*)(boundsDst + 0x213C) = minVec.y;
            *(f32*)(boundsDst + 0x2140) = minVec.z;
            sprintf(boundKey, maxBoundKeyFormat, boundIndex);
            maxVec = boundsRes->getVec(boundKey);
            *(f32*)(boundsDst + 0x2144) = maxVec.x;
            *(f32*)(boundsDst + 0x2148) = maxVec.y;
            *(f32*)(boundsDst + 0x214C) = maxVec.z;
            boundsDst += 0x18;
        }
    } else {
        Abend_Log(layoutStrings + 0x13C, (s32)resourceName);
    }
    releaseValueFile(boneFile);
    if (boneModFile != NULL) releaseValueFile(boneModFile);
    *(s32*)(resource + 0x245C) = 1;
    strncpy(resource + 0x243C, resourceName, 0x20);
    *(u8*)(resource + 0x245B) = 0;
    *(void**)(resource + 0x2134) = *(void**)(resource + 0x2438);
    *(void**)(resource + 0x2460) = gCarResourceList;
    gCarResourceList = resource;
    return resource;
}
#pragma cplusplus reset

/* Find a loaded car resource by name, incrementing its refcount; load/create it if missing. */
void* acquireCarResource(s32 name, s32 loadArg) {
    CarResourceNode* resource = gCarResourceList;

    while (resource != NULL) {
        if (stricmp(resource->name, (char*)name) == 0) {
            resource->count = resource->count + 1;
            break;
        }
        resource = resource->next;
    }
    if (resource == NULL) {
        resource = loadCarResource(name, loadArg);
    }
    return resource;
}

void freeNewArrayBlock(s32);
void fn_80128668(void*); /* C++ operator delete: frees a new-allocated block (MemFreeRing source 3) */
#pragma dont_inline on
/* Wrapper over acquireCarResource for callers that only have a layout name: look
 * the named car layout up in gCarResourceList (bumping its refcount) and load it
 * when it is not loaded yet. The loader's second argument is unused here, so 0. */
void* getCarResource(char* carName) {
    return acquireCarResource((s32)carName, 0);
}
#pragma dont_inline off
/* Release a reference to a loaded car resource node; when its reference count
 * reaches zero, unlink it from the car-resource list and free its model file and memory. */
void releaseCarResource(void* resource) {
    CarResourceNode* node = resource;
    s32 refCount;

    refCount = node->count - 1;
    node->count = refCount;
    if (refCount == 0) {
        CarResourceNode* curr;
        CarResourceNode** link = (CarResourceNode**)&lbl_8055F5F0;
        while ((curr = *link) != NULL) {
            if (curr == node) {
                *link = curr->next;
                break;
            }
            link = &curr->next;
        }
        releaseValueFile(node->modelFile);
        freeNewArrayBlock(node->boneConnections);
        fn_80128668(resource);
    }
}
