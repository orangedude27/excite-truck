// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int __fwrite(void *buffer, unsigned int size, unsigned int count, void *file);

#pragma optimization_level 2

/* Write `size` bytes of `buffer` to `file` through fwrite.  Returns the file
 * handle when every byte went out, or 0 when the write came up short. */
int __FileWrite(void *file, void *buffer, unsigned int size) {
    unsigned int bytesWritten = __fwrite(buffer, 1, size, file);
    if (size == bytesWritten) {
        if (size) {
            bytesWritten = 0;
        }
    } else {
        file = 0;
    }
    return (int)file;
}

#pragma optimization_level reset
