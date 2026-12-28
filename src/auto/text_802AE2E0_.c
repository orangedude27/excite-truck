// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

extern int getQuietValueFile(void *);
extern int valueFileObjectList[3];
typedef struct { char a[0xC]; char b[0x10]; char c[0x10]; } Lists802AE328;
extern char sTrkefxValFilename[];
extern u8 valueFileListInitialized;
extern u8 valueFileListResetFlag;
#pragma push
#pragma scheduling invalid_target
#pragma opt_common_subs off
#pragma dont_inline on
/* Append the object created for the given argument to the global object list. */
/* Appends the value file created for arg to the global value-file object list, if one was created. */ void appendValueFileObject(void *arg) {
    int valueFile = getQuietValueFile(arg);
    if (valueFile) {
        int *slots = (int *)valueFileObjectList[0];
        int index = valueFileObjectList[1]++;
        slots[index] = valueFile;
    }
}

#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
/* Build the global value-file object list by loading the track effects, shifter track effects, and race resources, then mark the list initialized. */ void initValueFileObjectList(void) {
    appendValueFileObject("trkefx.val");
    appendValueFileObject("sh_trkefx.val");
    appendValueFileObject("race.res/efx.val");
    valueFileListInitialized = 1;
}
#pragma pop
/* Reset the value-file object list on subsystem startup: mark it uninitialized, raise its reset flag and clear the recorded entry count. */ void resetValueFileObjectList(void) {
    /* Reset the global object list on subsystem startup: mark it uninitialized,
     * raise its reset flag and clear the recorded entry count. */
    valueFileListInitialized = 0;
    valueFileListResetFlag = 1;
    valueFileObjectList[1] = 0;
}
#pragma opt_common_subs reset
/* Release every value-file object tracked in valueFileObjectList, then empty the list and clear the initialized/reset flags. */ void releaseTrackedValueFiles(void) {
    /* Release every object tracked in the global list (releaseValueFile drops one
       reference each), then empty the list and clear the initialized/reset flags. */
    int byteOffset = 0;
    int index = 0;
    while (index < valueFileObjectList[1]) {
        releaseValueFile((void *)(*(int *)((char *)valueFileObjectList[0] + byteOffset)));
        byteOffset += 4;
        index += 1;
    }
    valueFileObjectList[1] = 0;
    valueFileListInitialized = 0;
    valueFileListResetFlag = 0;
}
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" u8 valueFileListInitialized;
extern "C" int valueFileObjectList[3];
extern "C" void initValueFileObjectList(void);
#pragma scheduling invalid_target
#pragma opt_common_subs off
#pragma dont_inline on
extern "C" int findParamObject(void *query) {
    /* Dispatch over the parsed value-file objects (trkefx.val, sh_trkefx.val,
     * race.res/efx.val): lazily parse them on first use, then return the first
     * object whose Accepts(query) passes, calling its Handle(query); 0 if none. */
    class Handler {
    public:
        virtual int Handle(void *query);
        virtual void Reserved();
        virtual int Accepts(void *query);
    };
    register int offset;
    register int index;
    Handler *handler;

    if (valueFileListInitialized == 0)
        initValueFileObjectList();
    index = 0;
    offset = 0;
    while (index < valueFileObjectList[1]) {
        handler = *(Handler * volatile *)((char *)valueFileObjectList[0] + offset);
        if (handler->Accepts(query)) {
            handler = ((Handler **)valueFileObjectList[0])[index];
            return handler->Handle(query);
        }
        offset += 4;
        index++;
    }
    return 0;
}
#pragma use_lmw_stmw on
#pragma cplusplus reset
#pragma pop
extern u8 valueFileListInitialized;
extern u8 valueFileListResetFlag;
extern void initValueFileObjectList(void);
#pragma scheduling invalid_target
/* Return the tracked value-file object at the given index, initializing the global list on first use. */
s32 getSceneObjectByIndex(s32 index) {
    if ((s32)valueFileListInitialized == 0)
        initValueFileObjectList();
    if (index >= 0) {
        s32 count = valueFileObjectList[1];
        if (index < count)
            return ((s32 *)valueFileObjectList[0])[index];
    }
    return 0;
}
#pragma scheduling on
