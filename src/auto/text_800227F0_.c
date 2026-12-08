// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
typedef struct FileNode {
    int handle;
    unsigned int flags; /* file_mode; file_kind occupies bits 22-24 */
    char pad[0x44];
    struct FileNode *nextFile;
} FileNode;
extern FileNode __files;
extern int fflush(FileNode *);

/* Flush all open file streams; returns -1 if any flush fails. */
int __flush_all(void) {
    int result = 0;
    FileNode *file = &__files;
    while (file != 0) {
        /* Skip closed/unavailable streams (file_kind == 0). */
        if (((file->flags >> 22) & 7) != 0 && fflush(file) != 0)
            result = -1;
        file = file->nextFile;
    }
    return result;
}
