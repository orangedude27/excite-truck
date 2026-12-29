// Code of main that had no source file yet: decomp.wtf gave it this one.
  // split_file divides it into the game's real files (file_status shows its range).
  
  #include <types.h>
  
  extern void *sDtorRecord_8055F3B8;
  extern s32 sModuleStateFlag_8055F3C0;
  extern s32 sModuleStateBlock_80498ED0[];
  void fn_8000D838(void *);

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Static constructor (.ctors): give the record-display UI's descriptor state block its boot
 * defaults and register a destructor record so the subsystem tears it down at shutdown. */
void initRecordUiState(void) {
#define sInitNode   sDtorRecord_8055F3B8
#define sStateBlock sModuleStateBlock_80498ED0
#define sStateWord  sModuleStateFlag_8055F3C0
    s32 initValue;
    s32 *statePtr;
    fn_8000D838(&sInitNode);
    statePtr = sStateBlock + 1;  /* dead: kept to mirror the original's register use */
    sStateBlock[0] = 0;
    initValue = 0x7B;
    sStateBlock[1] = initValue;
    sStateBlock[2] = 0;
    sStateBlock[3] = 0;
    sStateBlock[4] = 0;
    sStateWord = 0x7F000000;
#undef sInitNode
#undef sStateBlock
#undef sStateWord
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8025DFE4_0)(void) = initRecordUiState;
#pragma force_active reset
