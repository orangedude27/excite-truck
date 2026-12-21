#include "types.h"
// Symbol guide (names in progress): copyMovieName (copyMovieBaseName),
// retireSingleMovie, playUiSingleMovie,
// hasSingleMovie (isSingleMovieMode), openMovieRecord (movieOpen), movieNameMatches
// (movieMatchesName), playMovie (moviePlay), destroyMovie (movieDestroy),
// setupMovieDraw (drawMovieFrame).
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Movie play records (src/game/video.c is the movie player they drive).
 * A record is 0x44 bytes: char name[0x40] holding the movie's file name without
 * extension, then the movie handle openBinkMovie opened for that name at +0x40.
 * playSingleMovie builds 0x48-byte "single_movie_info" nodes: the same record plus a
 * next pointer at +0x44, chained into sSingleMovieInfoList. */
typedef struct MoviePlayInfo {
    char name[0x40]; /* 0x00 movie file name, without its extension */
    void *handle;    /* 0x40 the movie object openBinkMovie opened for that name */
} MoviePlayInfo;     /* 0x44: the record the heap tag "MoviePlayInfo" names */

/* One entry of the "single_movie_info" list: the movie record plus the link into
 * that list, whose head sSingleMovieInfoList answers every movie request with.
 * playSingleMovie pushes an entry, popSingleMovie pops the head again. */
typedef struct SingleMovieInfo {
    MoviePlayInfo info;           /* 0x00 the movie's name and its opened handle */
    struct SingleMovieInfo *next; /* 0x44 the entry this one pushes off the head */
} SingleMovieInfo;                /* 0x48: the node the heap tag "single_movie_info" names */

extern void BinkMovie_Update(void *); /* video.c: play/advance a movie */
extern void BinkMovie_Unload(void *); /* video.c: drMovieUnload, close a movie */
extern void fn_80128668(void *); /* free an allocated object block */
extern s32 sSingleMovieInfoList; /* head of the "single_movie_info" list; while it is set that
                          * one record answers every request, so nothing is allocated,
                          * freed or compared against */
extern char lbl_8034EC04[]; /* "single_movie_info": heap tag of the 0x48-byte node */
extern char sMoviePlayInfoHeapTag[]; /* "MoviePlayInfo": heap tag of the 0x44-byte record */
extern s32 lbl_8055D308; /* char[8] "missing": movie name opened when the wanted one is not there */
#pragma dont_inline copyMovieBaseName
#pragma dont_inline initMovieRecord
#pragma dont_inline popSingleMovie
#pragma dont_inline playSingleMovie
#pragma dont_inline retireSingleMovie
#pragma dont_inline popCreditsSingleMovie
extern void copyMovieBaseName(char *, void *, s32);
extern s32 stricmp(const char *, const char *);
extern s32 isSingleMovieMode(void);
// playSingleMovie declared at its definition below
extern s32 popSingleMovie(void);
// retireSingleMovie declared at its definition below
extern char *sUiSingleMovieName; /* points at "uisingle": the movie to play when none was asked for */
extern void *operatorNew(s32, const char *);
extern s32 initMovieRecord(void *, void *, s32);
#pragma scheduling reset
extern unsigned char *gameStrrchr(const unsigned char *, int);
extern void strncpy(unsigned char *, const unsigned char *, int);
#pragma dont_inline on
/* Copies at most arg2 bytes of src into dst, truncating at the first '.' (including it) when present, and NUL-terminates within the copied length. */
/* Copy a movie file name into a record, dropping the extension at the first '.' and NUL-terminating within the copied bytes. */ void copyMovieBaseName(char *dst, void *src, s32 maxLen) {
    s32 copyLen = maxLen;
    unsigned char *extensionPos = gameStrrchr((const unsigned char *)src, 0x2E);

    if (extensionPos != 0) {
        s32 baseNameLen = (s32)((extensionPos + 1) - (unsigned char *)src);
        if (baseNameLen < copyLen) {
            copyLen = baseNameLen;
        }
    }
    strncpy((unsigned char *)dst, (const unsigned char *)src, copyLen);
    *((unsigned char *)dst + copyLen - 1) = 0;
}
#pragma dont_inline reset

/* Initializes a 0x44-byte record with a copied name and resolves/stores its handle. */
/* Zero a MoviePlayInfo record, copy movieName (extension-truncated) into it, and store the handle openBinkMovie returns — falling back to the "missing" movie when the wanted one fails to open; 1 if a movie opened. */ s32 initMovieRecord(void *record, void *movieName, s32 mode) {
    s32 handle;
    memset(record, 0, 0x44);
    copyMovieBaseName((char *)record, movieName, 0x40);
    handle = openBinkMovie(record, mode);
    if (handle == 0) {
        handle = openBinkMovie((char *)&lbl_8055D308, mode);
    }
    ((s32 *)record)[16] = handle;
    return handle != 0;
}

#pragma dont_inline on
/* Close and free the head movie of the single-movie list; return 1, or 0 if the list is empty. */ s32 popSingleMovie(void) {
    /* Retire the movie at the head of the single-movie list: close the movie it
     * opened, free the node and let the entry behind it take its place. 0 when the
     * list is empty; playUiSingleMovie pops one and then queues the "uisingle" movie. */
    SingleMovieInfo *next;

    if (sSingleMovieInfoList != 0) {
        BinkMovie_Unload(((SingleMovieInfo *)sSingleMovieInfoList)->info.handle);
        next = ((SingleMovieInfo *)sSingleMovieInfoList)->next;
        fn_80128668((void *)sSingleMovieInfoList);
        sSingleMovieInfoList = (s32)next;
        return 1;
    }
    return 0;
}

#pragma dont_inline on
/* Push a new single-movie node for movieName onto the head of sSingleMovieInfoList; free it and return 0 if the movie cannot be opened. */ s32 playSingleMovie(char *movieName) {
    /* Play one movie by itself: make a node for it and put it at the head of the
     * single-movie list sSingleMovieInfoList, whose head record answers every movie request
     * (movieOpen hands that record out instead of opening one, and movieMatchesName
     * finds any name a match for it). The node is freed and 0 returned when the
     * movie cannot be opened. */
    SingleMovieInfo *node;

    node = operatorNew(sizeof(SingleMovieInfo), lbl_8034EC04);
    if (initMovieRecord(node, movieName, 1) != 0) {
        node->next = (SingleMovieInfo *)sSingleMovieInfoList;
        sSingleMovieInfoList = (s32)node;
        return 1;
    }
    fn_80128668(node);
    return 0;
}
#pragma dont_inline reset

#pragma dont_inline on
/* Retire the current single movie: tail-call popSingleMovie to pop the list head,
 * returning nonzero when a movie was removed. */
/* Pop the head of the single-movie list via popSingleMovie, returning nonzero if a movie was removed; tail-call wrapper for startCredits. */ s32 retireSingleMovie(void) {
    return popSingleMovie();
}
#pragma dont_inline reset

/* Stop the current single movie, then play the "uisingle" movie on its own. */
/* Retire the current single movie, then queue the "uisingle" movie by name. */ void playUiSingleMovie(void) {
    retireSingleMovie();
    playSingleMovie(sUiSingleMovieName);
}

/* Nonzero when a single-movie list head is set (one record answers every movie request). */ s32 isSingleMovieMode(void) {
    /* Branchless 1 when the single-movie list head is set (one record answers every request), else 0. */
    s32 listHead = sSingleMovieInfoList;
    u32 bits = (u32)(-listHead) | (u32)listHead;
    return (s32)(bits >> 31);
}

/* Tail-call forward to playSingleMovie: enqueue movieName as the head of the
   single-movie list, passing its success/failure result straight back. */
/* Tail-call wrapper: hands movieName to playSingleMovie (queue it as the single movie) and forwards its result to startCredits. */ void queueSingleMovieByName(char *movieName) {
    playSingleMovie(movieName);
}

#pragma dont_inline on
/* Pop the head of the single-movie list via popSingleMovie, returning nonzero if a
 * movie was removed. The dont_inline pragma keeps this a real tail-call wrapper. */
/* Pop the head of the single-movie list via popSingleMovie, returning nonzero if a movie was removed; tail-call wrapper for startCredits. */ s32 popCreditsSingleMovie(void) {
    return popSingleMovie();
}
#pragma dont_inline reset

#pragma dont_inline on
#pragma scheduling invalid_target
/* Open a movie and keep it for the caller: allocate a MoviePlayInfo record (heap
 * tag "MoviePlayInfo") for the movie file `movieName`, resolve it through
 * initMovieRecord (which opens "<name>.bik" with @p mode) and return the record, or
 * NULL when the movie could not be opened. Unlike playSingleMovie the record is not
 * chained into the movie list, so the caller owns it (movieDestroy destroys it).
 * While one "single_movie_info" record stands in for every movie, that record
 * answers for every name and nothing is allocated. */
void *movieOpen(void *movieName, s32 mode) {
    MoviePlayInfo *movieRecord;
    if (isSingleMovieMode() != 0) {
        return (void *)sSingleMovieInfoList;
    }
    movieRecord = operatorNew(sizeof(MoviePlayInfo), sMoviePlayInfoHeapTag);
    if (initMovieRecord(movieRecord, movieName, mode) == 0) {
        fn_80128668(movieRecord);
        movieRecord = 0;
    }
    return movieRecord;
}
#pragma scheduling reset
#pragma dont_inline reset
/* Returns whether a movie record already plays the movie `movieName` asks for: the
 * name stored in the record (its first 0x40 bytes) and `movieName`'s base name, up to
 * and including the first '.', are the same ignoring case. While one
 * "single_movie_info" record stands in for every movie (sSingleMovieInfoList), every name
 * matches, so the caller keeps the record it has. */
/* True if the record's stored movie name matches movieName's base name ignoring case; always true in single-movie mode. */ s32 movieMatchesName(char *recordName, void *movieName) {
    char baseName[64];

    if (sSingleMovieInfoList != 0) {
        return 1;
    }
    copyMovieBaseName(baseName, movieName, 64);
    return stricmp(baseName, recordName) == 0;
}
/* Advance/play, for this frame, the movie whose handle the MoviePlayInfo record holds. */
/* Advance/play, for this frame, the movie whose handle the MoviePlayInfo record holds (via BinkMovie_Update). */ void moviePlay(MoviePlayInfo *record) {
    BinkMovie_Update(record->handle);
}

/* Destroy the given movie object when no current movie is set. */
void movieDestroy(void *movie) {
    if (sSingleMovieInfoList == 0) {
        BinkMovie_Unload(((void **)movie)[16]);
        fn_80128668(movie);
    }
}

extern void drawBinkMovieFrame(void *);
/* Tail-calls the movie video setup/draw routine drawBinkMovieFrame with the movie object
 * openBinkMovie opened for `record` (the handle stored at record+0x40). */
/* Draw one frame of the movie this record plays: tail-call drawBinkMovieFrame with the Bink movie object openBinkMovie opened for it (+0x40). */ void drawMovieFrame(MoviePlayInfo *record) {
    drawBinkMovieFrame(record->handle);
}

extern s32 movieLayerQueryStub(void *);
/* Report whether the movie this MoviePlayInfo record holds has finished;
 * tail-calls the movie-layer query stub (always answers 0 in this build). */ s32 movieFinished(MoviePlayInfo *record) {
    return movieLayerQueryStub(record->handle);
}

