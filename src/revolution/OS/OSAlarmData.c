#include <revolution/OS.h>

BOOL CancelAlarmsOnReset(BOOL final, u32 event);

OSShutdownFunctionInfo AlarmShutdownFuncInfo = {CancelAlarmsOnReset, 0xFFFFFFFF};
