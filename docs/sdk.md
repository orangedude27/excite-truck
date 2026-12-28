# SDK and libraries

The code this game didn't write itself.

## Libraries by their code

Code that came with the console's SDK or another library, not written for this game.

| Library | Version | Functions | Code |
| --- | --- | --- | --- |
| SDK |  | 57: [\_\_check\_pad3](../src/revolution/OS/__start.c "[[__check_pad3]]"), [\_\_start](../src/revolution/OS/__start.c "[[__start]]"), [\_\_init\_registers](../src/revolution/OS/__start.c "[[__init_registers]]"), [\_\_init\_data](../src/revolution/OS/__start.c "[[__init_data]]"), [\_\_fwrite](../src/auto/text_800243AC_.c "[[__fwrite]]"), … | 15,008 bytes |

## Libraries that name themselves

Found by the version or copyright line they leave in the game. That proves the library is linked, not which functions are its.

None recognised.

## Library functions

| Address | Function | SDK name | Library | What it does | Recognised by |
| --- | --- | --- | --- | --- | --- |
| `0x80004134` | [\_\_check\_pad3](../src/revolution/OS/__start.c "[[__check_pad3]]") | `__check_pad3` | SDK |  | Library detection |
| `0x80004170` | [\_\_start](../src/revolution/OS/__start.c "[[__start]]") | `__start` | SDK |  | Library detection |
| `0x800042DC` | [\_\_init\_registers](../src/revolution/OS/__start.c "[[__init_registers]]") | `__init_registers` | SDK |  | Library detection |
| `0x8000436C` | [\_\_init\_data](../src/revolution/OS/__start.c "[[__init_data]]") | `__init_data` | SDK |  | Library detection |
| `0x800243AC` | [\_\_fwrite](../src/auto/text_800243AC_.c "[[__fwrite]]") | `__fwrite` | SDK |  | Library detection |
| `0x80025A7C` | [longlong2str\_80025A7C](../src/auto/text_80025A7C.c "[[longlong2str_80025A7C]]") | `longlong2str` | SDK |  | Library detection |
| `0x80027238` | [\_\_FileWrite](../src/auto/text_80027238_.c "[[__FileWrite]]") | `__FileWrite` | SDK |  | Library detection |
| `0x80027290` | [\_\_StringWrite](../src/auto/text_80027290_.c "[[__StringWrite]]") | `__StringWrite` | SDK |  | Library detection |
| `0x8002F334` | [\_\_destroy\_global\_chain](../src/runtime/global_destructor_chain.c "[[__destroy_global_chain]]") | `__destroy_global_chain` | SDK |  | Library detection |
| `0x8002FB40` | [\_\_mod2u](../src/runtime/runtime.c "[[__mod2u]]") | `__mod2u` | SDK |  | Library detection |
| `0x8002FEB0` | [\_\_init\_cpp\_exceptions](../src/runtime/__init_cpp_exceptions.cpp "[[__init_cpp_exceptions]]") | `__init_cpp_exceptions` | SDK |  | Library detection |
| `0x8002FF20` | [\_\_register\_fragment](../src/runtime/Gecko_ExceptionPPC.c "[[__register_fragment]]") | `__register_fragment` | SDK |  | Library detection |
| `0x8002FF54` | [\_\_unregister\_fragment](../src/runtime/Gecko_ExceptionPPC.c "[[__unregister_fragment]]") | `__unregister_fragment` | SDK |  | Library detection |
| `0x80039CE4` | [\_\_DVDClearWaitingQueue](../src/revolution/DVD/dvdqueue.c "[[__DVDClearWaitingQueue]]") | `__DVDClearWaitingQueue` | SDK |  | Library detection |
| `0x8003CF70` | [EXIInit](../src/revolution/EXI/EXIBios.c "[[EXIInit]]") | `EXIInit` | SDK |  | Library detection |
| `0x8003D330` | [EXIGetID](../src/revolution/EXI/EXIBios.c "[[EXIGetID]]") | `EXIGetID` | SDK |  | Library detection |
| `0x8004A644` | [ClearArena](../src/auto/text_8004A258.c "[[ClearArena]]") | `ClearArena` | SDK |  | Library detection |
| `0x8004AA40` | [ReportOSInfo\_8004AA40](../src/auto/text_8004A258.c "[[ReportOSInfo_8004AA40]]") | `ReportOSInfo` | SDK |  | Library detection |
| `0x8004B334` | [\_\_OSDBIntegrator](../src/auto/text_8004A258.c "[[__OSDBIntegrator]]") | `__OSDBIntegrator` | SDK |  | Library detection |
| `0x8004B380` | [OSExceptionVector](../src/auto/text_8004A258.c "[[OSExceptionVector]]") | `OSExceptionVector` | SDK |  | Library detection |
| `0x8004B41C` | [OSDefaultExceptionHandler](../src/auto/text_8004A258.c "[[OSDefaultExceptionHandler]]") | `OSDefaultExceptionHandler` | SDK |  | Library detection |
| `0x8004B474` | [\_\_OSPSInit](../src/auto/text_8004A258.c "[[__OSPSInit]]") | `__OSPSInit` | SDK |  | Library detection |
| `0x8004BA18` | [DecrementerExceptionCallback](../src/revolution/OS/OSAlarm.c "[[DecrementerExceptionCallback]]") | `DecrementerExceptionCallback` | SDK |  | Library detection |
| `0x8004C2F4` | [\_\_OSInitAudioSystem](../src/revolution/OS/OSAudioSystem.c "[[__OSInitAudioSystem]]") | `__OSInitAudioSystem` | SDK |  | Library detection |
| `0x8004C9CC` | [DMAErrorHandler](../src/revolution/OS/OSCache.c "[[DMAErrorHandler]]") | `DMAErrorHandler` | SDK |  | Library detection |
| `0x8004CB14` | [\_\_OSCacheInit](../src/revolution/OS/OSCache.c "[[__OSCacheInit]]") | `__OSCacheInit` | SDK |  | Library detection |
| `0x8004D408` | [OSSwitchFPUContext](../src/revolution/OS/OSContext.c "[[OSSwitchFPUContext]]") | `OSSwitchFPUContext` | SDK |  | Library detection |
| `0x8004D48C` | [\_\_OSContextInit](../src/revolution/OS/OSContext.c "[[__OSContextInit]]") | `__OSContextInit` | SDK |  | Library detection |
| `0x8004D4D4` | [OSReport](../src/revolution/OS/OSError.c "[[OSReport]]") | `OSReport` | SDK |  | Library detection |
| `0x8004D918` | [\_\_OSUnhandledException](../src/revolution/OS/OSError.c "[[__OSUnhandledException]]") | `__OSUnhandledException` | SDK |  | Library detection |
| `0x80050F48` | [\_\_OSInterruptInit](../src/revolution/OS/OSInterruptInit.c "[[__OSInterruptInit]]") | `__OSInterruptInit` | SDK |  | Library detection |
| `0x80051FDC` | [\_\_OSInitMemoryProtection](../src/revolution/OS/OSMemory.c "[[__OSInitMemoryProtection]]") | `__OSInitMemoryProtection` | SDK |  | Library detection |
| `0x80052404` | [OSRegisterShutdownFunction](../src/revolution/OS/OSReset.c "[[OSRegisterShutdownFunction]]") | `OSRegisterShutdownFunction` | SDK |  | Library detection |
| `0x8005253C` | [\_\_OSShutdownDevices](../src/revolution/OS/OSReset.c "[[__OSShutdownDevices]]") | `__OSShutdownDevices` | SDK |  | Library detection |
| `0x80052864` | [OSReturnToMenu](../src/revolution/OS/OSReset.c "[[OSReturnToMenu]]") | `OSReturnToMenu` | SDK |  | Library detection |
| `0x80052A9C` | [\_\_OSInitSram](../src/revolution/OS/OSRtc.c "[[__OSInitSram]]") | `__OSInitSram` | SDK |  | Library detection |
| `0x80053538` | [\_\_OSInitSystemCall](../src/revolution/OS/OSSync.c "[[__OSInitSystemCall]]") | `__OSInitSystemCall` | SDK |  | Library detection |
| `0x8005359C` | [\_\_OSThreadInit](../src/revolution/OS/OSThread.c "[[__OSThreadInit]]") | `__OSThreadInit` | SDK |  | Library detection |
| `0x8005383C` | [OSDisableScheduler](../src/revolution/OS/OSThread.c "[[OSDisableScheduler]]") | `OSDisableScheduler` | SDK |  | Library detection |
| `0x80055304` | [\_\_OSInitSTM](../src/revolution/OS/OSStateTM.c "[[__OSInitSTM]]") | `__OSInitSTM` | SDK |  | Library detection |
| `0x80055C9C` | [\_\_OSStartPlayRecord](../src/revolution/OS/OSPlayRecord.c "[[__OSStartPlayRecord]]") | `__OSStartPlayRecord` | SDK |  | Library detection |
| `0x800560D0` | [\_\_init\_cpp](../src/revolution/OS/__ppc_eabi_init.c "[[__init_cpp]]") | `__init_cpp` | SDK |  | Library detection |
| `0x80056118` | [exit](../src/revolution/OS/__ppc_eabi_init.c "[[exit]]") | `exit` | SDK |  | Library detection |
| `0x80058920` | [SISetSamplingRate](../src/revolution/SI/SISamplingRate.c "[[SISetSamplingRate]]") | `SISetSamplingRate` | SDK |  | Library detection |
| `0x8005AD3C` | [VIGetTvFormat](../src/revolution/VI/vi.c "[[VIGetTvFormat]]") | `VIGetTvFormat` | SDK |  | Library detection |
| `0x8009D734` | [IPCCltInit](../src/revolution/IPC/ipcclt.c "[[IPCCltInit]]") | `IPCCltInit` | SDK |  | Library detection |
| `0x8009D7E8` | [\_\_ios\_Ipc2](../src/revolution/IPC/ipcclt.c "[[__ios_Ipc2]]") | `__ios_Ipc2` | SDK |  | Library detection |
| `0x8009DB4C` | [IOS\_Open](../src/revolution/IPC/ipcclt.c "[[IOS_Open]]") | `IOS_Open` | SDK |  | Library detection |
| `0x8009EFDC` | [IPCiProfQueueReq](../src/revolution/IPC/ipcProfile.c "[[IPCiProfQueueReq]]") | `IPCiProfQueueReq` | SDK |  | Library detection |
| `0x8009F0E8` | [ISFS\_OpenLib](../src/revolution/FS/fs.c "[[ISFS_OpenLib]]") | `ISFS_OpenLib` | SDK |  | Library detection |
| `0x800A0018` | [ISFS\_OpenAsync](../src/revolution/FS/fs.c "[[ISFS_OpenAsync]]") | `ISFS_OpenAsync` | SDK |  | Library detection |
| `0x800A10CC` | [nandOpen](../src/revolution/NAND/NANDOpenClose.c "[[nandOpen]]") | `nandOpen` | SDK |  | Library detection |
| `0x800A12DC` | [NANDPrivateOpenAsync](../src/revolution/NAND/NANDOpenClose.c "[[NANDPrivateOpenAsync]]") | `NANDPrivateOpenAsync` | SDK |  | Library detection |
| `0x800A1540` | [nandGetHeadToken](../src/revolution/NAND/NANDCore.c "[[nandGetHeadToken]]") | `nandGetHeadToken` | SDK |  | Library detection |
| `0x800A17F4` | [nandConvertErrorCode](../src/revolution/NAND/NANDCore.c "[[nandConvertErrorCode]]") | `nandConvertErrorCode` | SDK |  | Library detection |
| `0x800A18C4` | [nandGenerateAbsPath](../src/revolution/NAND/NANDCore.c "[[nandGenerateAbsPath]]") | `nandGenerateAbsPath` | SDK |  | Library detection |
| `0x800A198C` | [NANDInit](../src/revolution/NAND/NANDCore.c "[[NANDInit]]") | `NANDInit` | SDK |  | Library detection |
