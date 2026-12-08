// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
typedef struct FileNode {
    int unk0;
    unsigned int flags;
    void *unk8;
    char *unkC;
    char pad[0x3C];
    struct FileNode *next;
} FileNode;
extern FileNode __files;
extern int fclose(FileNode *);
extern void free(void *);

/* Close every open FILE in the global __files list.  Dynamically allocated
   nodes are freed; static ones are marked unavailable, and their link is cut
   when the following node is dynamic. */
void __close_all(void) {
    /* Overlay of the MSL FILE layout for just the fields touched here. */
    struct CloseFile {
        int handle;
        unsigned int : 7;
        unsigned int fileKind : 3;  /* 0 = closed, 3 = unavailable */
        unsigned int : 22;
        void *fileState;
        volatile unsigned char bytes[0x40]; /* bytes[0] = is_dynamically_allocated */
        struct CloseFile * volatile nextFile;
    };
    struct CloseFile *file = (struct CloseFile *)&__files;
    struct CloseFile *current;
    while (file != 0) {
        if (file->fileKind != 0)
            fclose((FileNode *)file);
        current = file;
        file = current->nextFile;
        if (current->bytes[0] != 0) {
            free(current);
        } else {
            current->fileKind = 3;
            if (file != 0 && file->bytes[0] != 0)
                current->nextFile = 0;
        }
    }
}
