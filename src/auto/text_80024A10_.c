/* MSL's file position support (CodeWarrior's FILE_POS.c): _fseek(), which
 * repositions a stream and keeps or throws away what is still in its buffer
 * accordingly.  _ftell() and the public fseek() are in other objects. */

#include "MSL/ansi_files.h"
#include "MSL/buffer_io.h"
#include <macros.h>

/* MSL's error number.  The game's map carries no name for it, so alias the
 * label; the stream routines report a failed seek as 0x28. */
#define errno lbl_8055D680
extern int errno;

extern long _ftell(FILE *file);

/* CodeWarrior's exception-handling tables for this object: an extab holding one
 * C-language entry (the routine catches nothing itself), and the extabindex
 * record tying it to _fseek and to the size of its code. */
typedef struct {
    int (*function)(FILE *, fpos_t, int);
    unsigned int size;
    const unsigned long long *extab;
} FseekExtabIndex;

int _fseek(FILE *file, fpos_t offset, int whence);

#pragma section ".extab"
DECL_SECTION(".extab") const unsigned long long etb_800045C8 = 0x1008000000000000ULL;
#pragma section ".extabindex"
DECL_SECTION(".extabindex") const FseekExtabIndex eti_800047FC = {
    _fseek, 0x1C4, &etb_800045C8
};

/* Reposition the stream `file` to `offset`, taken relative to `whence`
 * (SEEK_SET, SEEK_CUR or SEEK_END), or set errno and fail if it cannot seek. */
int _fseek(FILE *file, fpos_t offset, int whence) {
    if (file->file_mode.file_kind != __disk_file || file->file_state.error) {
        /* only a disk stream can be seeked, and not once it has run into an error */
        errno = 0x28;
        return -1;
    }
    if (file->file_state.io_state == __writing && __flush_buffer(file, 0)) {
        /* characters still waiting to be written would land in the wrong place */
        set_error(file);
        errno = 0x28;
        return -1;
    }
    if (whence == SEEK_CUR) { /* from where we are: make the offset absolute */
        whence = SEEK_SET;
        offset += _ftell(file);
    }
    if (whence != SEEK_END && file->file_mode.io_mode != __read_write &&
        (file->file_state.io_state == __reading || file->file_state.io_state == __rereading)) {
        /* An input stream caught reading.  A target inside the buffer only has
         * to move the read pointer and shorten what is left of the buffer; a
         * target past the buffered data, or before the buffer starts, throws
         * the buffer away and re-reads from the new position. */
        if (offset >= file->position || offset < file->buffer_position) {
            file->file_state.io_state = __neutral;
        } else {
            file->buffer_ptr = file->buffer + (offset - file->buffer_position);
            file->buffer_length = file->position - offset;
            file->file_state.io_state = __reading;
        }
    } else {
        file->file_state.io_state = __neutral;
    }
    if (file->file_state.io_state == __neutral) {
        /* nothing left to read out of the buffer: have the driver seek */
        if (file->position_fn) {
            if (file->position_fn(file->handle, &offset, whence, file->idle_fn)) {
                set_error(file);
                errno = 0x28;
                return -1;
            }
        }
        file->file_state.eof = 0;
        file->position = offset;
        file->buffer_length = 0;
    }
    return 0;
}
