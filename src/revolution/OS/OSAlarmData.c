#include <revolution/OS.h>

BOOL OnReset(BOOL final, u32 event);

OSShutdownFunctionInfo AlarmShutdownFuncInfo = {OnReset, 0xFFFFFFFF};
