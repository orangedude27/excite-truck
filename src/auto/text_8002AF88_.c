// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include "types.h"

extern s32 OSGetConsoleType(void);
extern s32 WriteUARTN(char *, s32);
extern s32 metroTrkNoopWriteHandler(void *, char *, s32 *, s32);
extern s32 initEuartConsole(s32);
extern s32 lbl_8055D688;
s32 __write_console(void *file, char *buffer, s32 *count, s32 mode) {
    /* Write console output: on non-dev hardware initialize UART once and send the
       buffer there, then pass the write through to the TRK console handler.
       lbl_8055D688 is the one-shot UART init flag; initEuartConsole(0xE100) performs the
       init, and metroTrkNoopWriteHandler is the TRK console write handler. */
    s32 init_result;

    if (!(OSGetConsoleType() & 0x20000000)) {
        init_result = 0;
        if (lbl_8055D688 == 0) {
            init_result = initEuartConsole(0xE100);
            if (init_result == 0) {
                lbl_8055D688 = 1;
            }
        }
        if (init_result != 0) {
            return 1;
        }
        if (WriteUARTN(buffer, *count) != 0) {
            *count = 0;
            return 1;
        }
    }
    metroTrkNoopWriteHandler(file, buffer, count, mode);
    return 0;
}
