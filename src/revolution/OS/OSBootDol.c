#include <revolution/OS.h>
#include <internal/printf.h>

extern char sFmtPercentD[4];

extern void getSavedMem1Region(u32* saveStart, u32* saveEnd);
extern void __OSBootDolInternal(s32 doloffset, u32 restartCode, void* regionStart,
                        void* regionEnd, BOOL argsUseDefault, s32 argc,
                        char** argv);

void __OSBootDol(u32 doloffset, u32 restartCode, const char** argv) {
    /* Boot a DOL image from the given disc offset, forwarding restart code and optional argv through MEM1. */
    char doloffInString[20];
    s32 argvlen;
    char** argvToPass;
    s32 i;
    void* saveStart;
    void* saveEnd;

    getSavedMem1Region((u32*)&saveStart, (u32*)&saveEnd);
    sprintf(doloffInString, sFmtPercentD, doloffset);
    argvlen = 0;

    if (argv != 0) {
        while (argv[argvlen] != 0)
            argvlen++;
    }

    argvlen++;
    argvToPass = (char**)OSAllocFromMEM1ArenaLo((argvlen + 1) * 4, 1);
    *argvToPass = doloffInString;

    for (i = 1; i < argvlen; i++)
        argvToPass[i] = (char*)argv[i - 1];

    __OSBootDolInternal(-1, restartCode, saveStart, saveEnd, FALSE, argvlen,
                argvToPass);
}
