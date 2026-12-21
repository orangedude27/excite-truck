// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055DFE0[4];
extern void fn_8000D838(void *record);
/* Tail-call the static-destructor registrar to register the record at lbl_8055DFE0. */
void chainModuleStaticDtor(void) {
    fn_8000D838(lbl_8055DFE0);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8012A134_0)(void) = chainModuleStaticDtor;
#pragma force_active reset
