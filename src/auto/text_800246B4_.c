// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef int s32;
#include <ansi_files.h>

s32 fflush();
void free(void *);
/* Flushes and closes a stream, freeing its owned buffer; returns 0 on success, -1 on failure or NULL. */
s32 fclose(void *stream) {
    FILE *file = (FILE *)stream;
    s32 flushResult;
    s32 closeResult;
    s32 failed;

    if (stream == 0) {
        return -1;
    }
    if (file->file_mode.file_kind == __closed_file) {
        return 0;
    }
    flushResult = fflush(file);
    closeResult = file->close_fn(file->handle);
    file->handle = 0;
    file->file_mode.file_kind = 0;
    if (file->file_state.free_buffer != 0) {
        free(file->buffer);
    }
    failed = 0;
    if ((flushResult != 0) || (closeResult != 0)) {
        failed = 1;
    }
    return -failed;
}
