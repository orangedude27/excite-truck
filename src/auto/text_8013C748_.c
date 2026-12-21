// Code of main that had no source file yet: decomp.wtf gave it this one.

#pragma cplusplus on
class SearchObject {
public:
    virtual const char *name();
};
class SearchManager {
public:
    virtual void v0();
    virtual SearchObject *get(int);
};
#pragma cplusplus off
// split_file divides it into the game's real files (file_status shows its range).

void *findCarClassEntryByType();

extern int sCarClassManager;
void releaseValueFile(int);
void resetCarClassEntries(void);
#define CarClassManager sCarClassManager   /* loaded "carclass.val" search manager */
#define ClearClassCache resetCarClassEntries    /* clear cached objects in the class registry */
#define ReleaseLoaded   releaseValueFile    /* release a loaded resource */

extern char sCarClassRegistry[];
/* Clear the cached object pointer (+8) of every 12-byte car-class registry entry
 * in the table at sCarClassRegistry, stopping at the null-name terminator. */
void resetCarClassEntries(void) {
    #pragma scheduling invalid_target
    int *classEntry = (int *)&sCarClassRegistry;
    while (*classEntry != 0) {
        classEntry[2] = 0;
        classEntry += 3;
    }
}

#pragma dont_inline on
#pragma scheduling invalid_target
/* Finds the 12-byte entry in sCarClassRegistry {name, classType, cachedObject} whose name matches (case-insensitive); returns the entry, or the null terminator entry if not found. */
void *findCarClassEntryByName(const char *name) {
    int *entry;

    entry = (int *)&sCarClassRegistry;
    goto loop_test;
loop_body:
    if (stricmp(name, (const char *)*entry) != 0) {
        goto loop_next;
    }
    goto done;
loop_next:
    entry += 3;
loop_test:
    if (*entry != 0) {
        goto loop_body;
    }
done:
    return entry;
}

#pragma dont_inline on
#pragma scheduling invalid_target
/* Find the car-class registry entry in sCarClassRegistry whose class-type field (+4)
 * equals classType. Returns a pointer to the matching 12-byte entry, or to the
 * zero-terminator entry when no type matches. */
void *findCarClassEntryByType(classType)
int classType;
{
    int *classEntry;
    classEntry = (int *)&sCarClassRegistry;
    goto loop_test;
loop_body:
    if (classType == *(classEntry + 1)) {
        goto done;
    }
    classEntry += 3;
loop_test:
    if (*classEntry != 0) {
        goto loop_body;
    }
done:
    return classEntry;
}
#pragma scheduling on
#pragma dont_inline off

/* Wrapper around the car-class registry lookup by class type (findCarClassEntryByType):
 * the class type arrives in r3 and the matching 12-byte entry pointer leaves
 * in r3, so this is a plain tail call. */
/* Tail-call wrapper: looks up the car-class registry entry for classType via findCarClassEntryByType. */ void *getCarClassEntry(int classType) {
    return findCarClassEntryByType(classType);
}

#pragma cplusplus on
extern "C" int getValueFile(int);
extern "C" void Abend_Panic(int, ...);
extern "C" void resetCarClassEntries(void);
extern "C" void *findCarClassEntryByName(const char *);
extern "C" char str_carclass_val[];
extern "C" char str_carclass_no_file[];
extern "C" int sCarClassManager;
#pragma cplusplus on
#pragma dont_inline on
/* Loads carclass.val and registers each returned search object into the car-class registry by name, skipping type-6 entries; panics if the value file is missing. */ extern "C" void loadCarClassObjects(void) {
    /* Load the "carclass.val" search manager, then for each returned object look up
     * its registry entry by name and, unless the entry's type (+4) is 6, store the
     * object pointer at +8. Reports an error if the manager cannot be loaded. */
    SearchObject *managerObject;
    const char *objectName;
    void *registryEntry;
    int objectIndex;

    resetCarClassEntries();
    sCarClassManager = getValueFile((int)str_carclass_val);
    if (sCarClassManager != 0) {
        objectIndex = 0;
        goto get_object;
    }
    goto report_error;
loop_body:
    objectName = managerObject->name();
    registryEntry = findCarClassEntryByName(objectName);
    if (*(int *)((char *)registryEntry + 4) != 6) {
        *(void **)((char *)registryEntry + 8) = managerObject;
    }
    objectIndex += 1;
get_object:
    managerObject = ((SearchManager *)sCarClassManager)->get(objectIndex);
    if (managerObject != 0) {
        goto loop_body;
    }
    return;
report_error:
    Abend_Panic((int)str_carclass_no_file);
}
#pragma dont_inline off
#pragma cplusplus off

#pragma dont_inline on
/* Tear down the car-class search manager: clear cached objects in the class
 * registry, release the loaded manager and clear the global. */
void freeCarClassObjects(void) {
    ClearClassCache();
    ReleaseLoaded(CarClassManager);
    CarClassManager = 0;
}
#pragma dont_inline off
void *findCarClassEntryByName();
__declspec(section ".sdata") extern char strChassisMemberKey[];
int stricmp(const char *, const char *);
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
/* Searches the car-class registry for the chassis named chassisName (case-insensitive):
 * for each class type 0..4 it reads the entry's cached object (+8), fetches its
 * "chassis" member list (vtable +0x5C) and scans the entries; returns the matching
 * entry's class type (+4), or 6 ("no chassis") when none match. */
extern "C" int findChassisClassType(const char *chassisName) {
    /* One chassis entry of the member list; vtable slot 2 (+0x10) enumerates them. */
    class ChassisResult {
    public:
        virtual void v0();
        virtual void v1();
        virtual int getEntry(int index, int *idOut, const char **nameOut) volatile;
    };
    /* A class registry entry's cached object; vtable slot 23 (+0x5C) fetches a
     * member list by key ("chassis"). */
    class ChassisList {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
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
        virtual void v19();
        virtual void v20();
        virtual ChassisResult *getMember(const char *key);
    };
    int classIndex;
    ChassisResult *chassis;
    int resultIndex;
    int unusedIndex;
    const char *candidateName;
    void *classEntry;

    classIndex = 0;
    do {
        classEntry = ((void *(*)(int))getCarClassEntry)(classIndex);
        chassis = ((ChassisList *)*(void **)((char *)classEntry + 8))->getMember(strChassisMemberKey);
        for (resultIndex = 0; ((volatile ChassisResult *)chassis)->getEntry(resultIndex, &unusedIndex, &candidateName) != 0; resultIndex++) {
            if (stricmp(candidateName, chassisName) == 0)
                return *(int *)((char *)classEntry + 4);
        }
        classIndex++;
    } while (classIndex < 5);
    return 6;
}
#pragma cplusplus off
#pragma scheduling on
#pragma pop
int getCarClassTypeByName(const char *name) {
    /* Return the class-type field (+4) of the car-class registry entry found by findCarClassEntryByName. */
    void *entry = findCarClassEntryByName(name);
    return *(int *)((char *)entry + 4);
}

/* getCarClassEntry forwards to the car-class registry lookup that returns a 12-byte entry. */
typedef int *(*CarClassEntryLookup)(void);

/* Return the class type (first field) of the registry entry that getCarClassEntry looks up for the type in r3. */ int getCarClassNameByType(void) {
    /* Return the first field of the car-class registry entry returned by getCarClassEntry. */
    CarClassEntryLookup getEntry = (CarClassEntryLookup)getCarClassEntry;
    return *getEntry();
}

