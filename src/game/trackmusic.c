// trackmusic — track music ("TrackMusic: Found song", TrkMusDash).
// Recovered TU window 0x8020F3B4..0x802114F4+thunk (see docs/attribution_analysis.md).
// Static-init thunk initTrackMusicStatics (+ .ctors slot 0x802ED3A8) remains in
// auto/text_802114F4_.c pending a promotion pass.
extern char *getScannedSongPath(long);  // path of entry i of the dash's scanned music table
#pragma cplusplus on
struct Dummy_802113D8 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual long f6(long *, char *);
};
struct Dummy10688 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4(void *, void *);
};
#pragma cplusplus off
extern long gTrackMusicSelection;
extern long gTrackMusicPage;
extern long gTrackMusicSongCount;
extern long gTrackMusicPageCount;
extern long gTrackMusicCurrentSong;

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
  
extern void *findTrackMusicEntry();
extern long getCurrentIdentSlot(void);
extern long findFreeTrackMusicSlot(void);
extern int stricmp(const char *, const char *);
// Track-music file list: m_entries is an array of m_count char* song paths
// (trackMusicRebuildSongList fills it from the dash's scanned music table), m_capacity is how
// many of them fit in the buffer.
extern struct TrackMusicList { char **m_entries; long m_count; long m_capacity; } gTrackMusicPathList;
extern void boundedSprintf(void *, ...);
extern long gMp3PathFormat;
extern signed char gTrackMusicSongLoaded0;
extern signed char gTrackMusicSongLoaded1;
extern signed char gTrackMusicSongLoaded2;
// Base names of the three built-in track-music songs: slot 0 copies into the
// .bss buffer gTrackMusicSongNameBuf0, slots 1/2 are .sdata pointers to
// "mus_postrace" and "mus_prerace". gTriedToLoadMsg is the "Tried to load %s!"
// log string used when a song is first set up.
extern char gTrackMusicSongNameBuf0[];
extern char gTriedToLoadMsg[];
extern char *gTrackMusicPostRaceSongName;
extern char *gTrackMusicPreRaceSongName;
extern int isResourceSetRegistered(int);
extern void WaitForNamedResource(void);
extern long openMp3Resource(long, long);
// Shared 0x6400-byte track-music state buffer (memcard chunk 'Tmus'); 4 identity
// contexts of 0x1900 bytes packed inside, each holding 64 slots of 100 bytes.
extern char gTrackMusicBuffers[0x6400];
extern long TrackMusic_clearContext(long, long);
// Shuffled track play order: m_entries holds m_count indices into the
// track-music list; gTrackMusicOrderCursor is the next cursor into this order.
extern struct TrackMusicPlayOrder {
    long *m_entries;
    long m_count;
    long m_pad;
} gTrackMusicPlayOrder;
extern long gTrackMusicOrderCursor;
extern long gGoallineSfx;
extern long gTrackMusicResource;
extern long getRaceStateBlock();
extern long gEventNameKey;
extern char gInvalidContestName[];
extern char gFoundSongMsg[];
extern void *getContestSlotEntry(long);
extern void Abend_Log(const char *, ...);
extern void requestMp3Abort(void);
extern float trackMenuZero;
extern void setMasterSoundVolume();
extern void waitForMp3Abort();
extern long clearTrackMusicRequest();
extern void requestTrackMusicSong(long songIndex);
extern long getTrackMusicSongCount(void);
// Returns the "no song" sentinel (-1). Callers sometimes pass a mode argument (0/1/2), but this stub ignores it and always reports no song.
/* Return the "no song" sentinel (-1); ignores any mode argument callers pass. */ long trackMusicNoneSong(void) { return -1; }
 
#pragma scheduling invalid_target
int formatMp3Path(int songName, int buffer, int bufferSize) {
    /* Build a "<songName>.mp3" streaming path into the caller's buffer and return the buffer. */
    boundedSprintf((void *)buffer, bufferSize, (void *)&gMp3PathFormat, songName);
    return buffer;
}
extern long gSngPathFormat;
/* Build a "<songName>.sng" track-music path into the caller's buffer and return the buffer. */ int buildSngSongPath(int songName, int buffer, int bufferSize) {
    /* Format a track-music song path ("%s.sng") into the destination buffer and return it. */
    boundedSprintf((void *)buffer, bufferSize, (void *)&gSngPathFormat, songName);
    return buffer;
}

#pragma dont_inline on
/* Load and register the three track-music song resource paths once each, logging the path used when a song is first set up. */ void TrackMusic_loadSongs(void) {
#define gSongLoaded0 gTrackMusicSongLoaded0
#define gSongLoaded1 gTrackMusicSongLoaded1
#define gSongLoaded2 gTrackMusicSongLoaded2
#define gSongName0   gTrackMusicSongNameBuf0
#define gSongName1   gTrackMusicPostRaceSongName
#define gSongName2   gTrackMusicPreRaceSongName
#define gTriedToLoad gTriedToLoadMsg
    /* Load and register the three track-music song paths once each, then log the path used. */
    char pathBuffer[0x40];
    if ((unsigned char)gSongLoaded0 == 0) {
        if (isResourceSetRegistered(buildSngSongPath((long)gSongName0, (long)pathBuffer, 0x40)) != 0) {
            buildSngSongPath((long)gSongName0, (long)pathBuffer, 0x40);
            WaitForNamedResource();
            openMp3Resource(0, formatMp3Path((int)gSongName0, (int)pathBuffer, 0x40));
            Abend_Log(gTriedToLoad, pathBuffer);
            gSongLoaded0 = 1;
        }
    }
    if ((unsigned char)gSongLoaded1 == 0) {
        if (isResourceSetRegistered(buildSngSongPath((long)gSongName1, (long)pathBuffer, 0x40)) != 0) {
            buildSngSongPath((long)gSongName1, (long)pathBuffer, 0x40);
            WaitForNamedResource();
            openMp3Resource(1, formatMp3Path((int)gSongName1, (int)pathBuffer, 0x40));
            Abend_Log(gTriedToLoad, pathBuffer);
            gSongLoaded1 = 1;
        }
    }
    if ((unsigned char)gSongLoaded2 == 0) {
        if (isResourceSetRegistered(buildSngSongPath((long)gSongName2, (long)pathBuffer, 0x40)) != 0) {
            buildSngSongPath((long)gSongName2, (long)pathBuffer, 0x40);
            WaitForNamedResource();
            openMp3Resource(2, formatMp3Path((int)gSongName2, (int)pathBuffer, 0x40));
            Abend_Log(gTriedToLoad, pathBuffer);
            gSongLoaded2 = 1;
        }
    }
#undef gTriedToLoad
#undef gSongName2
#undef gSongName1
#undef gSongName0
#undef gSongLoaded2
#undef gSongLoaded1
#undef gSongLoaded0
}
#pragma dont_inline reset

#pragma scheduling on
 
#pragma dont_inline on
/* Mark all three track-music songs as loaded by setting their gTrackMusicSongLoaded flags to 1; counterpart of TrackMusic_markSongsUnloaded. */
void TrackMusic_MarkAllLoaded(void) {
    gTrackMusicSongLoaded2 = 1;
    gTrackMusicSongLoaded1 = 1;
    gTrackMusicSongLoaded0 = 1;
}
#pragma dont_inline reset
 
/* Mark all three track-music load slots as unloaded (the inverse of TrackMusic_MarkAllLoaded). */
/* Marks all three track-music song slots as unloaded. */ /* Marks all three track-music song slots as unloaded. */ void TrackMusic_markSongsUnloaded(void) {
    gTrackMusicSongLoaded2 = 0;
    gTrackMusicSongLoaded1 = 0;
    gTrackMusicSongLoaded0 = 0;
}
 
#pragma dont_inline on
#pragma scheduling invalid_target
void *getTrackMusicBuffer(long contextIndex) {
    /* Return the 0x1900-byte track-music state buffer for contextIndex (4 contexts are packed in gTrackMusicBuffers). */
    long byteOffset = (contextIndex << 6) * 100;
    return (void *)((char *)&gTrackMusicBuffers + byteOffset);
}
#pragma scheduling on
#pragma dont_inline reset
extern void *memset(void *, int, unsigned long);
#pragma dont_inline on
#pragma ctrloop on
/* Clear the track-music buffer for a context and stamp the first word of each
 * of its 64 slots (0x64 bytes apart) with the slot state (0 idle, 1 active). */
/* Zero a context's 0x1900-byte track-music buffer and set the state word of each of its 64 slots (stride 0x64 = 25 longs) to slotState (0 idle, 1 active). */ long TrackMusic_clearContext(long slotState, long contextIndex) {
    long *slotPtr;
    long slotIndex;
    slotPtr = (long *)getTrackMusicBuffer(contextIndex);
    memset(slotPtr, 0, 0x1900);
    for (slotIndex = 0; slotIndex < 64; slotIndex++) {
        *slotPtr = slotState;
        slotPtr += 25;
    }
}
#pragma ctrloop reset
#pragma dont_inline reset

void TrackMusic_onIdentityEvent(long contextIndex, long event) {
    /* Identity-clear callback: on event 0, clear and reinitialise the track-music state buffer for contextIndex. */
    if (event != 0) {
        return;
    }
    TrackMusic_clearContext(0, contextIndex);
}
 
/* Track-music wrapper for the dash getter getTrackMusicSongCount: the number of songs the
 * dash found on the disc.  The tail branch leaves that count in r3, which is
 * what the callers test; hasTrackMusicSongs is the same check reduced to a 0/1 flag. */
/* Wrapper for getTrackMusicSongCount: number of track-music songs the dash found on the disc. */ long trackMusicSongsOnDisc(void) {
    return getTrackMusicSongCount();
}
 
#pragma dont_inline on
/* Return the track index at the current cursor in the shuffled play order, then advance the cursor cyclically. */ /* Return the track index at the current cursor in the shuffled play order, then advance the cursor cyclically. */ long getNextTrackMusicIndex(void) {
    /* Returns the next track index from the shuffled play order and advances the cursor cyclically. */
    long cursor = gTrackMusicOrderCursor;
    long *order = gTrackMusicPlayOrder.m_entries;
    long count = gTrackMusicPlayOrder.m_count;
    long track = order[cursor];
    gTrackMusicOrderCursor = (cursor + 1) % count;
    return track;
}
#pragma dont_inline reset

#pragma scheduling 603
/* Shuffle the track play order: fill gTrackMusicPlayOrder with 0..songCount-1,
 * then Fisher-Yates shuffle it with randomInt(6, count) swaps and reset the
 * cursor (gTrackMusicOrderCursor = 0). Called by trackMusicRebuildSongList after the song list is rebuilt. */
void trackMusicShufflePlayOrder(void)
{
  long songCount;
  long trackIndex;
  songCount = gTrackMusicPathList.m_count;
  gTrackMusicPlayOrder.m_count = 0;
  if (songCount != 0)
  {
    for (trackIndex = 0; trackIndex < songCount; trackIndex++)
    {
      long *slot;
      slot = &gTrackMusicPlayOrder.m_entries[gTrackMusicPlayOrder.m_count++];
      *slot = trackIndex;
    }

    for (trackIndex = 0; trackIndex < gTrackMusicPlayOrder.m_count; trackIndex++)
    {
      long swapIndex;
      long *entries;
      
      swapIndex = randomInt(6, gTrackMusicPlayOrder.m_count);
      songCount = (entries = gTrackMusicPlayOrder.m_entries)[trackIndex];
      entries[trackIndex] = entries[swapIndex];
      entries[swapIndex] = songCount;
    }
    gTrackMusicOrderCursor = 0;
  }
}
#pragma scheduling on
/* Rebuild the track-music list from the dash's scanned music table - one
   path per scanned song, as many as the list's buffer holds - and rebuild
   the shuffled play order from the new count. */
void trackMusicRebuildSongList(void) {
    long capacity;
    long scanLimit;
    long songIndex;
    long slotIndex;
    char *songPath;
    char **entries;
    capacity = gTrackMusicPathList.m_capacity;
    gTrackMusicPathList.m_count = 0;
    scanLimit = ((long (*)(struct TrackMusicList *))getTrackMusicSongCount)(&gTrackMusicPathList);
    if (capacity < scanLimit) {
        scanLimit = capacity;
    }
    songIndex = 0;
    while (songIndex < scanLimit) {
        songPath = getScannedSongPath(songIndex);
        slotIndex = gTrackMusicPathList.m_count;
        songIndex++;
        entries = gTrackMusicPathList.m_entries;
        gTrackMusicPathList.m_count = slotIndex + 1;
        entries[slotIndex] = songPath;
    }
    trackMusicShufflePlayOrder();
}

#pragma scheduling invalid_target
/* Return the index of the first free slot (slot state byte == 0) in the current context's track-music entry table; 0 when all 64 slots are taken. */ /* Return the index of the first free slot (slot state byte == 0) in the current context's 8 groups of 8 track-music entries, scanning groups in order; returns 0 when every slot is taken. */ long findFreeTrackMusicSlot(void) {
    char *groupSlots;
    long slotIndex;
    long groupIndex;
    long nextIndex0;
    long nextIndex1;
    long nextIndex2;
    long nextIndex3;
    long nextIndex4;
    long nextIndex5;
    long nextIndex6;

    groupSlots = (char *)getTrackMusicBuffer(getCurrentIdentSlot());
    slotIndex = 0;
    for (groupIndex = 0; groupIndex < 8; groupIndex++) {
        if ((signed char)groupSlots[4] == 0) {
            return slotIndex;
        }
        nextIndex0 = slotIndex + 1;
        if ((signed char)groupSlots[0x68] == 0) {
            return nextIndex0;
        }
        nextIndex1 = nextIndex0 + 1;
        if ((signed char)groupSlots[0xCC] == 0) {
            return nextIndex1;
        }
        nextIndex2 = nextIndex1 + 1;
        if ((signed char)groupSlots[0x130] == 0) {
            return nextIndex2;
        }
        nextIndex3 = nextIndex2 + 1;
        if ((signed char)groupSlots[0x194] == 0) {
            return nextIndex3;
        }
        nextIndex4 = nextIndex3 + 1;
        if ((signed char)groupSlots[0x1F8] == 0) {
            return nextIndex4;
        }
        nextIndex5 = nextIndex4 + 1;
        if ((signed char)groupSlots[0x25C] == 0) {
            return nextIndex5;
        }
        nextIndex6 = nextIndex5 + 1;
        if ((signed char)groupSlots[0x2C0] == 0) {
            return nextIndex6;
        }
        groupSlots += 0x320;
        slotIndex = nextIndex6 + 1;
    }
    return 0;
}

#pragma push
#pragma dont_inline on
/* Find the track-music entry whose key matches `key`, or the first free entry if none match. */
void *findTrackMusicEntry(key)
char *key;
{
    char *entry;
    char *entries = (char *)getTrackMusicBuffer(getCurrentIdentSlot());
    long index = 0;
    entry = entries;
    for (;;) {
        if (stricmp(entry + 4, key) == 0) {
            return entries + index * 0x64;
        }
        index++;
        entry += 0x64;
        if (index >= 0x40) break;
    }
    return entries + findFreeTrackMusicSlot() * 0x64;
}
#pragma dont_inline reset
#pragma pop

#pragma scheduling on

#pragma use_lmw_stmw off
#pragma dont_inline on
/* Return the index of the track-music path matching `name` (bounded strcoll via strcollThunk),
 * or the -1 no-song sentinel (trackMusicNoneSong) when absent. */
/* Return the index of the track-music path matching `name` (bounded strcoll), or the -1 no-song sentinel when absent. */ int findTrackMusicPathIndex(void *name) {
    int entryOffset;
    int index;
    index = 0;
    entryOffset = 0;
    while (index < gTrackMusicPathList.m_count) {
        if (strcollThunk(*(char **)((char *)gTrackMusicPathList.m_entries + entryOffset), (char *)name, 0x3F) == 0) {
            return index;
        }
        entryOffset += 4;
        index++;
    }
    return ((int (*)(int))trackMusicNoneSong)(0);
}
#pragma dont_inline reset
#pragma use_lmw_stmw reset
#pragma dont_inline on
/* Return the song path of the current track-music entry: none, the next shuffled list path (type 1), or the entry's inline path. */
void *getCurrentTrackMusicPath(void) {
    char *entry = (char *)findTrackMusicEntry();
    long type;
    if (entry == 0) {
        goto null_result;
    }
    type = *(long *)entry;
    if (type == 0) {
        return (void *)0;
    }
    if (type == 1) {
        return (void *)gTrackMusicPathList.m_entries[getNextTrackMusicIndex()];
    }
    return entry + 0x24;
null_result:
    return 0;
}
#pragma dont_inline reset

extern int findTrackMusicPathIndex(void *);
#pragma scheduling invalid_target
int getCurrentTrackMusicIndex(void) {
    struct TrackMusicList *list = &gTrackMusicPathList;
    void *p;
    if (list->m_count == 0) {
        return ((int (*)(int))trackMusicNoneSong)(0);
    }
    p = getCurrentTrackMusicPath();
    if (p != 0) {
        return findTrackMusicPathIndex(p);
    }
    return ((int (*)(int))trackMusicNoneSong)(0);
}

#pragma push
#pragma dont_inline on
#pragma scheduling invalid_target
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Select the track-music song for the current scene: read the scene resource's
 * event name (default "invalid_contest"), resolve the song that should play now,
 * log the choice, then switch to it — aborting the old song when it changes. */
extern "C" void trackMusicSelectSongForEvent(void) {
    #define TRACK_SONGS      gTrackMusicPathList
    #define CURRENT_SONG     gTrackMusicCurrentSong
    #define EVENT_NAME_KEY   gEventNameKey   /* "name": field key queried on the scene resource */
    #define NO_EVENT         gInvalidContestName   /* "invalid_contest" */
    #define FOUND_MSG        gFoundSongMsg   /* "TrackMusic: Found song %d (%s) for event %s" */
    /* Shared game-state getter (misnamed by decomp.wtf); its first word is the
     * current contest slot index. */
    #define GAME_STATE_PTR   getRaceStateBlock

    char *eventName;
    int songIndex;
    int currentSong;
    void *scene;
    struct Dummy_802113D8 *sceneResource;
    scene = getContestSlotEntry(*(long *)GAME_STATE_PTR());
    sceneResource = *(struct Dummy_802113D8 **)((char *)scene + 0x20);
    eventName = (char *)sceneResource->f6(&EVENT_NAME_KEY, NO_EVENT);
    /* getCurrentTrackMusicIndex resolves the song to play now: the next shuffled track, or the
     * none-song sentinel when the song list is empty. */
    songIndex = getCurrentTrackMusicIndex();
    if (songIndex >= 0 && songIndex < TRACK_SONGS.m_count) {
        Abend_Log(FOUND_MSG, songIndex, TRACK_SONGS.m_entries[songIndex], eventName);
    }
    /* With the stubbed none-song sentinel (always -1) both blocks are no-ops,
     * but the ROM still calls the sentinel, so keep the calls. */
    if (songIndex == ((int (*)(int))trackMusicNoneSong)(0)) {
        if (CURRENT_SONG == ((int (*)(int))trackMusicNoneSong)(1)) {
            songIndex = ((int (*)(int))trackMusicNoneSong)(1);
        }
    }
    if (songIndex == ((int (*)(int))trackMusicNoneSong)(0)) {
        if (CURRENT_SONG == ((int (*)(int))trackMusicNoneSong)(2)) {
            songIndex = ((int (*)(int))trackMusicNoneSong)(2);
        }
    }
    currentSong = CURRENT_SONG;
    if (currentSong != -1 && currentSong != songIndex) {
        requestMp3Abort();
    }
    CURRENT_SONG = songIndex;

    #undef TRACK_SONGS
    #undef CURRENT_SONG
    #undef EVENT_NAME_KEY
    #undef NO_EVENT
    #undef FOUND_MSG
    #undef GAME_STATE_PTR
}
#pragma cplusplus off
#pragma scheduling on
#pragma pop

extern char *strncpy(char *, const char *, unsigned long);
static inline long clampTrackDigit(long value, long limit) {
    value = value > 0 ? value : 0;
    return value < limit ? value : limit;
}
#pragma dont_inline on
/* Initialize a track-music entry found by findTrackMusicEntry: store the track id, copy the display name, copy the slot key truncated to 0x20 bytes. */ /* Initialize the current track-music slot (found by findTrackMusicEntry): store the track id, copy the display name, and copy the slot key (truncated to 0x20 bytes). */ void TrackMusic_initEntry(long trackId, const char *name, register char *slotKey) {
    /* Initialize a track-music slot: store the track id, copy the display name, and copy the slot key (truncated to 0x20). */
    char *entry;
    long remaining;
    char *keyDst;
    unsigned char ch;

    entry = (char *)((void *(*)(char *))findTrackMusicEntry)(slotKey);
    memset(entry, 0, 4);
    *(long *)entry = trackId;
    strncpy(entry + 0x24, name, 0x3F);
    keyDst = entry + 4;
    remaining = 0x20;
    while ((signed char)(ch = (unsigned char)*slotKey++, *keyDst++ = ch) != 0) {
        if (--remaining <= 0) {
            keyDst[-1] = 0;
            break;
        }
    }
}
/* Resolve the track-music menu selection into the song id now playing: cancel
 * the pending song request and abort the old MP3, then choose no song (OFF), the
 * next track of the shuffled order (RANDOM), or the selected row on its page. */
/* Resolve the track-music menu selection into the song now playing: cancel the pending request and abort the old MP3, then pick OFF (none), RANDOM (next of the shuffled order) or the selected row of the current page. */ void resolveTrackMusicSelection(void) {
#define SELECTION     gTrackMusicSelection   /* -2 OFF, -1 RANDOM, >= 0 row on the page */
#define PAGE          gTrackMusicPage
#define SONG          gTrackMusicCurrentSong
#define OFF           (-2)
#define RANDOM        (-1)
#define ROWS_PER_PAGE 10
    long song;

    clearTrackMusicRequest();
    requestMp3Abort();
    if (SELECTION == OFF) {
        SONG = ((long (*)(long))trackMusicNoneSong)(0);
        return;
    }
    if (SELECTION == RANDOM) {
        song = getNextTrackMusicIndex();
    } else {
        song = SELECTION + (PAGE * ROWS_PER_PAGE);
    }
    SONG = song;
#undef ROWS_PER_PAGE
#undef RANDOM
#undef OFF
#undef SONG
#undef PAGE
#undef SELECTION
}

#pragma push
#pragma dont_inline off
/* Step the track-music page by direction (+1/-1) and keep the selection valid:
 * from OFF, +1 enables RANDOM; from RANDOM, -1 goes back to OFF; otherwise the
 * page is clamped to the page count, the selected row is wrapped to the last
 * song when it falls off the new page, and the current track is re-resolved
 * whenever a song row stays selected. */
void stepTrackMusicPage(long direction) {
#define OFF    (-2)
#define RANDOM (-1)
#define ROWS_PER_PAGE 10
    long selection = gTrackMusicSelection;
    long songCount;
    long oldPage;
    long newPage;

    if (selection == OFF && gTrackMusicSongCount > 0) {
        if (direction == 1) {
            gTrackMusicSelection = RANDOM;
            resolveTrackMusicSelection();
        }
        return;
    } else if (selection == RANDOM) {
        if (direction == -1) {
            gTrackMusicSelection = OFF;
            resolveTrackMusicSelection();
        }
        return;
    } else {
        oldPage = gTrackMusicPage;
        newPage = clampTrackDigit(oldPage + direction, gTrackMusicPageCount - 1);
        gTrackMusicPage = newPage;
        songCount = gTrackMusicSongCount;
        if (oldPage == newPage) {
            return;
        }
        if (songCount == 0) {
            gTrackMusicSelection = OFF;
        } else if (selection >= 0 && selection + newPage * ROWS_PER_PAGE >= songCount) {
            gTrackMusicSelection = (songCount - 1) % ROWS_PER_PAGE;
        }
        if (gTrackMusicSelection >= 0) {
            resolveTrackMusicSelection();
        }
    }
#undef ROWS_PER_PAGE
#undef RANDOM
#undef OFF
}
#pragma pop

#pragma scheduling on
extern long gTrackMusicSongCount;
extern long gTrackMusicSelection;
extern long gTrackMusicPage;
extern long gTrackMusicPageCount;
extern void resolveTrackMusicSelection(void);
/* Adjust the track-music selection by delta (-2 = OFF, -1 = RANDOM, >= 0 = a row on the current page), clamping it to the last valid row, and re-resolve the current track when the selection changed. */
/* Adjust the track-music selection by delta (-2 = OFF, -1 = RANDOM, >= 0 = a row on the current page), clamping to the last valid row, and re-resolve the current track when the selection changed. */ void moveTrackMusicSelection(long delta) {
    long oldSelection = gTrackMusicSelection;
    long songCount = gTrackMusicSongCount;
    long maxRow;
    if (songCount == 0) gTrackMusicSelection = -2;
    else {
        maxRow = 9;
        if ((gTrackMusicPage + 1) * 10 >= songCount) maxRow = (songCount - 1) % 10;
        if (oldSelection == -2) { if (delta == 1) gTrackMusicSelection = 0; }
        else if (oldSelection == -1) { if (delta == 1) gTrackMusicSelection = 0; }
        else {
            gTrackMusicSelection = (*(volatile long *)&gTrackMusicSelection) + delta;
            if (gTrackMusicSelection < 0) gTrackMusicSelection = -2;
            if (gTrackMusicSelection > maxRow) gTrackMusicSelection = maxRow;
        }
    }
    if (oldSelection != gTrackMusicSelection) resolveTrackMusicSelection();
}

extern long gTrackMusicBlankName;
extern signed char gTrackMusicResetOnStop, gTrackMusicResetOnRandom;
/* Apply the pending track-music request: clear it, set up the requested song slot (-2/-1 are special IDs, otherwise index the song-path list), optionally reset the context's music buffer, and record the chosen song index. */ long applyTrackMusicRequest(void) {
    #define SELECTION       gTrackMusicSelection  /* -2 = OFF, -1 = RANDOM, >= 0 = row on the page */
    #define PAGE            gTrackMusicPage  /* song-list page the menu is on */
    #define RESET_ON_OFF    gTrackMusicResetOnStop  /* reset the context music buffer when stopped */
    #define RESET_ON_RANDOM gTrackMusicResetOnRandom  /* reset the context music buffer when randomized */
    #define EVENT_NAME_OUT  gEventNameKey  /* scene/event name output buffer */
    #define NO_EVENT        gInvalidContestName  /* "invalid_contest" */
    #define BLANK_NAME      gTrackMusicBlankName  /* empty display name for the OFF/RANDOM slots */
    #define SONGS_PER_PAGE  10
    long request;
    long songIndex;
    void *audioContainer;
    struct Dummy_802113D8 *resourceObj;

    clearTrackMusicRequest();
    request = SELECTION;
    if (request == -2) {
        audioContainer = getContestSlotEntry(*(long *)getRaceStateBlock());
        resourceObj = *(struct Dummy_802113D8 **)((char *)audioContainer + 0x20);
        TrackMusic_initEntry(0, (const char *)&BLANK_NAME,
                    (char *)resourceObj->f6(&EVENT_NAME_OUT, NO_EVENT));
        if ((unsigned char)RESET_ON_OFF != 0) {
            TrackMusic_clearContext(0, getCurrentIdentSlot());
        }
    } else if (request == -1) {
        audioContainer = getContestSlotEntry(*(long *)getRaceStateBlock());
        resourceObj = *(struct Dummy_802113D8 **)((char *)audioContainer + 0x20);
        TrackMusic_initEntry(1, (const char *)&BLANK_NAME,
                    (char *)resourceObj->f6(&EVENT_NAME_OUT, NO_EVENT));
        if ((unsigned char)RESET_ON_RANDOM != 0) {
            TrackMusic_clearContext(1, getCurrentIdentSlot());
        }
    } else {
        songIndex = request + PAGE * SONGS_PER_PAGE;
        audioContainer = getContestSlotEntry(*(long *)getRaceStateBlock());
        resourceObj = *(struct Dummy_802113D8 **)((char *)audioContainer + 0x20);
        TrackMusic_initEntry(2, (const char *)gTrackMusicPathList.m_entries[songIndex],
                    (char *)resourceObj->f6(&EVENT_NAME_OUT, NO_EVENT));
        gTrackMusicCurrentSong = songIndex;
    }
    #undef SELECTION
    #undef PAGE
    #undef RESET_ON_OFF
    #undef RESET_ON_RANDOM
    #undef EVENT_NAME_OUT
    #undef NO_EVENT
    #undef BLANK_NAME
    #undef SONGS_PER_PAGE
}

extern float getPictureWidth(long, long);
extern void hudDrawWidgetArt(void *, void *, long, long);
#pragma cplusplus on
struct Dummy_802101F8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual long v4();
};
#pragma cplusplus reset
/* One picture laid into a row: id at +0, left edge at +4, top edge at +8,
   justification at +0xC, width/scale at +0x10, plus a field at +0x14 and the tint
   colour at +0x18 that the picture drawer picks up.  The x edge is stored as a long
   but advanced as a float while the row is laid out. */
struct Record_802101F8 {
    long id;
    long x;
    long y;
    long justification;
    float scale;
    float unk14;
    long color;
};
#pragma processor 750
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Lay three pictures out side by side along the row's x position and draw them: each
   takes its natural width from the widget's resource set, except that the middle one
   is stretched to fill the parent width left over by the first and third. */
extern "C" void layoutThreePictureRow(Dummy_802101F8 *widget, long resource, long firstPicture, struct Record_802101F8 *row) {
    /* Lay three pictures out side by side along the row's x position and draw them:
       each takes its natural width from the widget's resource set, except that the
       middle one is stretched to fill the parent width left over by the first and
       third.  The row's own x/y/justification/colour carry over to each picture. */
    long resourceSet;
    struct Record_802101F8 entry;
    long step;
    long y;
    long x;

    if (widget == 0 || row == 0) return;
    resourceSet = widget->v4();
    step = 0;
    entry.id = row->id;
    x = ((volatile struct Record_802101F8 *)row)->x;
    y = ((volatile struct Record_802101F8 *)row)->y;
    entry.x = x;
    entry.y = y;
    entry.justification = row->justification;
    entry.scale = row->scale;
    entry.unk14 = row->unk14;
    entry.color = row->color;
    do {
        long pictureIndex = firstPicture + step;
        if (step == 1) {
            float lastWidth = getPictureWidth(resourceSet, firstPicture + 2);
            entry.scale = (row->scale - getPictureWidth(resourceSet, firstPicture)) - lastWidth;
        } else {
            entry.scale = getPictureWidth(resourceSet, pictureIndex);
        }
        hudDrawWidgetArt(widget, &entry, resource, pictureIndex);
        step++;
        *(float *)&entry.x += entry.scale;
    } while (step < 3);
}
#pragma cplusplus reset
 
/* Set up the track-music buffer: zero its 0x6400 bytes, register it as the
 * 'Tmus' memcard chunk, and install the clear-context broadcast callback. */
/* Set up the shared track-music buffer: zero its 0x6400 bytes, register it with the memcard chunk table under the 'Tmus' tag, and install the clear-context identity callback. */ void TrackMusic_initBuffer(void) {
#define TMUS_TAG    0x546D7573
#define BUFFER_SIZE 0x6400
    long resourceTag;
    char *buffer;
    resourceTag = TMUS_TAG;
    buffer = gTrackMusicBuffers;
    memset(&gTrackMusicBuffers, 0, BUFFER_SIZE);
    MemcardRegisterChunk(resourceTag, 0, buffer, BUFFER_SIZE, 0);
    registerIdentCallback(&TrackMusic_onIdentityEvent);
#undef BUFFER_SIZE
#undef TMUS_TAG
}
 
extern long createSoundObject(void *, long);
extern long clearTrackMusicRequest(void);
extern void trackMusicSelectSongForEvent(void);
extern char sGoallineSfxName[];
extern long gGoallineSfx;
#pragma scheduling invalid_target
/* Initialize track music: create the goalline SFX sound, abort any current MP3
 * track, clear the pending song request, and pick the song for this event. */
void initTrackMusic(void) {
    gGoallineSfx = createSoundObject(sGoallineSfxName, 1);
    requestMp3Abort();
    clearTrackMusicRequest();
    trackMusicSelectSongForEvent();
}
#pragma scheduling on
/* Tail-call thunk: mark all three track-music load slots as loaded (branches to
 * TrackMusic_MarkAllLoaded). Called at the end of pre-race setup (setupRaceEntryState); the pointer it
 * is passed is ignored by the callee. */
/* Tail-call thunk marking all three track-music songs loaded (TrackMusic_MarkAllLoaded) at the end of pre-race setup. */ void trackMusicMarkAllLoadedThunk(void) {
    TrackMusic_MarkAllLoaded();
}

#pragma push
#pragma cplusplus on
#pragma dont_inline on
/* Shut down track music: silence the master volume, clear the pending song
 * request and wait for the MP3 stream to abort, then release the track-music
 * overlay-layout resource and the goalline SFX objects, clear the current song
 * and mark all three song slots unloaded. */
extern "C" void trackMusicShutdown(void) {
    class ReleaseableObject { public: virtual void release(long); };
    ((void (*)(float))setMasterSoundVolume)(0.0f);
    clearTrackMusicRequest();
    waitForMp3Abort();
    if (gTrackMusicResource != 0) {
        ((ReleaseableObject *)gTrackMusicResource)->release(1);
    }
    gTrackMusicResource = 0;
    gTrackMusicCurrentSong = -1;
    TrackMusic_markSongsUnloaded();
    if (gGoallineSfx != 0) {
        ((ReleaseableObject *)gGoallineSfx)->release(1);
    }
    gGoallineSfx = 0;
}
#pragma dont_inline reset
#pragma cplusplus off
#pragma pop
extern long isSceneActive(void);
extern unsigned char gTrackMusicListChanged;
extern signed char gTrackMusicHoldSongChange, gTrackMusicMuted;
extern long gTrackMusicHoldUntil, gTrackMusicCurrentSong;
/* Stop track music: mute playback and clear the song-list-changed and
 * song-change-hold flags.  If no scene or arena event is active and the current
 * song is the "off" sentinel, reset it to the no-song value and abort playback. */
void stopTrackMusic(void) {
    gTrackMusicMuted = 1;
    gTrackMusicListChanged = 0;
    gTrackMusicHoldSongChange = 0;
    gTrackMusicHoldUntil = 0;
    if (isSceneActive() == 0 && isArenaEventOver() == 0 &&
        gTrackMusicCurrentSong == ((long (*)(long))trackMusicNoneSong)(1)) {
        gTrackMusicCurrentSong = ((long (*)(long))trackMusicNoneSong)(0);
        clearTrackMusicRequest();
        requestMp3Abort();
    }
}

/* True (1) when a track-music song is selected (current song id gTrackMusicCurrentSong != -1). */
/* Returns 1 when a track-music song is currently selected (current song id != -1), 0 when none is selected. */ long hasSelectedTrackMusicSong(void) {
    return (unsigned long)((-1 - gTrackMusicCurrentSong) | (gTrackMusicCurrentSong + 1)) >> 31;
}

/* True when the dash found at least one track-music song (song count > 0). */
/* True when the last music dash found at least one track-music song (song count > 0). */ long hasTrackMusicSongs(void) {
    return getTrackMusicSongCount() > 0;
}

/* Nonzero when no track-music song is selected (current song id == -1). */
long hasNoSelectedTrackMusicSong(void) {
    /* Return nonzero when no track-music entry is selected (the current track index is -1). */
    return (gTrackMusicCurrentSong + 1) == 0;
}

 
/* Tail-call thunk: set the master sound volume (branches to setMasterSoundVolume), which
 * stores it and re-applies it if sound is already enabled. Used by pre-race music
 * (reapplyPreRaceTrackVolumes) to set/fade the volume. */
/* Tail-call thunk forwarding a volume to setMasterSoundVolume (stores it, re-applies if sound is enabled); used by the pre-race music to set/fade the master volume. */ void trackMusicSetMasterVolumeThunk(float volume) {
    ((void (*)(float))setMasterSoundVolume)(volume);
}

/* Clear the current player's track-music buffer and stamp its 64 slot states to
   slotState (0 idle, 1 active); state 2 is a no-op. */
void trackMusicSetSlotStates(int slotState) {
    switch (slotState) {
    case 0:
        TrackMusic_clearContext(0, getCurrentIdentSlot());
        break;
    case 1:
        TrackMusic_clearContext(1, getCurrentIdentSlot());
        break;
    case 2:
        break;
    }
}

/* Return the current player's race-music mode from the 64 track-music slots of his
 * buffer: the mode word (0 off, 1 random, 2 custom track) when all 64 slot types
 * agree, 2 when they mix (several custom picks), 0 for any other uniform value. */
long getTrackMusicMode(void) {
    long slotType = 3;
    char *slotPtr = (char *)getTrackMusicBuffer(getCurrentIdentSlot());
    long slotIndex;

    for (slotIndex = 0; slotIndex < 64; slotIndex++) {
        if (slotType == 3) {
            slotType = *(long *)slotPtr;
        } else if (*(long *)slotPtr != slotType) {
            return 2;
        }
        slotPtr += 0x64;
    }

    switch (slotType) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    default:
        return 0;
    }
}
/* Per-frame track-music update: load any unloaded song bank, rebuild the song
 * list when the dash's song count changes, and while a song is selected hand
 * it to the music system when nothing is on hold and the race is outside the
 * change-hold window.  A random slot advances to the next shuffled song and a
 * change of the mute flag starts or stops the music. */
void trackMusicUpdate(unsigned char mute) {
    long songCount;
    long now;
    long overlayUp;
    long sceneActive;
    long holdSongChange;
    struct Dummy_802113D8 *resource;
    if ((unsigned char)gTrackMusicSongLoaded0 == 0 || (unsigned char)gTrackMusicSongLoaded1 == 0 || (unsigned char)gTrackMusicSongLoaded2 == 0) {
        TrackMusic_loadSongs();
    }
    songCount = getTrackMusicSongCount();
    if (songCount != gTrackMusicSongCount) {
        clearTrackMusicRequest();
        trackMusicRebuildSongList();
        trackMusicSelectSongForEvent();
        gTrackMusicListChanged = 1;
    } else {
        gTrackMusicListChanged = 0;
    }
    gTrackMusicSongCount = songCount;
    overlayUp = 0;
    if (isTipsOverlayShown() != 0 && isSceneActive() == 0) {
        overlayUp = 1;
    }
    sceneActive = 1;
    if (isArenaEventOver() == 0 && isSceneActive() == 0) {
        sceneActive = 0;
    }
    if (gTrackMusicCurrentSong != -1) {
        if (gTrackMusicCurrentSong == ((long (*)(long))trackMusicNoneSong)(0) && overlayUp != 0) {
            gTrackMusicCurrentSong = ((long (*)(long))trackMusicNoneSong)(2);
            clearTrackMusicRequest();
            requestMp3Abort();
        } else if (gTrackMusicCurrentSong == ((long (*)(long))trackMusicNoneSong)(2) && overlayUp == 0) {
            gTrackMusicCurrentSong = ((long (*)(long))trackMusicNoneSong)(0);
            clearTrackMusicRequest();
            requestMp3Abort();
        } else if (gTrackMusicCurrentSong == ((long (*)(long))trackMusicNoneSong)(0) && sceneActive != 0) {
            gTrackMusicCurrentSong = ((long (*)(long))trackMusicNoneSong)(1);
            clearTrackMusicRequest();
            requestMp3Abort();
        }
        holdSongChange = 0;
        if ((unsigned char)gTrackMusicHoldSongChange != 0) {
            now = KERNEL_GetTimeMs();
            if (now >= gTrackMusicHoldUntil && now < gTrackMusicHoldUntil + 0xFA0) {
                holdSongChange = 1;
            }
        }
        if (getPendingTrackMusicSong() == -1 && holdSongChange == 0) {
            requestTrackMusicSong(gTrackMusicCurrentSong);
            enableSound();
            resource = *(struct Dummy_802113D8 **)((char *)getContestSlotEntry(*(long *)getRaceStateBlock()) + 0x20);
            resource->f6(&gEventNameKey, gInvalidContestName);
            if (*(long *)findTrackMusicEntry() == 1 && gTrackMusicSongCount > 0) {
                gTrackMusicCurrentSong = getNextTrackMusicIndex();
            }
        }
        if ((unsigned char)gTrackMusicMuted != mute) {
            if (mute != 0) {
                muteTrackMusic();
            } else {
                enableSound();
            }
        }
        gTrackMusicMuted = mute;
    }
}

 
extern long createSaveObject(void *);
extern long allocMixerVolumeHandle(void *);
extern long releaseMixerVolumeHandle(void *);
#pragma cplusplus on
struct Dummy_80210904 {
      virtual void f1(long);
  };
#pragma cplusplus off
extern long gTrackMusicLayoutName[];
extern long gTrackMusicDashSoundName[];
extern long gTrackMusicDashHandle;
/* Create the track-music overlay layout resource and open the dash sound's mixer volume handle. */
/* Create the track-music overlay layout resource and open the dash sound's mixer volume handle. */ void initTrackMusicResources(void) {
#define sTrackMusicResource gTrackMusicResource
#define sTrackMusicHandle gTrackMusicDashHandle
#define OverlayLayoutCreate createSaveObject
#define sound_volume_open allocMixerVolumeHandle
#define kTrackMusicLayoutName gTrackMusicLayoutName  /* "tmuslyt.val" */
#define kTrackMusicSoundName gTrackMusicDashSoundName   /* "TrkMusDash" */
    sTrackMusicResource = OverlayLayoutCreate(&kTrackMusicLayoutName[0]);
    sTrackMusicHandle = sound_volume_open(&kTrackMusicSoundName[0]);
#undef kTrackMusicSoundName
#undef kTrackMusicLayoutName
#undef sound_volume_open
#undef OverlayLayoutCreate
#undef sTrackMusicHandle
#undef sTrackMusicResource
}
 
#pragma cplusplus on
extern "C" void destroyTrackMusicResource(void) {
    /* Shut down track music: release the volume handle and destroy the overlay-layout resource. */
#define sTrackMusicHandle gTrackMusicDashHandle
#define sTrackMusicResource gTrackMusicResource

    releaseMixerVolumeHandle(&sTrackMusicHandle);
    struct Dummy_80210904 *musicResource = (struct Dummy_80210904 *)sTrackMusicResource;
    if (musicResource != 0) {
        musicResource->f1(1);
    }
    sTrackMusicResource = 0;

#undef sTrackMusicHandle
#undef sTrackMusicResource
}
#pragma cplusplus off
extern void *gAXFXAlloc;
extern void *gAXFXFree;
#define s_AXFXAlloc gAXFXAlloc
#define s_AXFXFree  gAXFXFree
/* Register the module-local AXFX alloc/free hooks used by the track-music
 * effect: allocHook is called by the music-key handler, freeHook on shutdown. */
void AXFXSetHooks_80210950(void *allocHook, void *freeHook) {
    s_AXFXAlloc = allocHook;
    s_AXFXFree = freeHook;
}
#undef s_AXFXAlloc
#undef s_AXFXFree

#pragma cplusplus on
extern "C" void initDefaultViewMatrix(void *);
extern "C" void DrawList_loadMatrix(void *);
extern "C" void setCameraProjection(float, float, float);
extern "C" void drawSolidQuad(unsigned int, float, float, float, float);
extern "C" void flushQueuedDrawing(void);
extern "C" float getUiAnimPhase(long);
extern "C" float scaledTextWidth(char *, float);
extern "C" void hudSetEntryText(void *, const char *, ...);
extern "C" void drawEntryText(void *);
extern "C" void setUiText(void *, const char *, const char *, ...);
extern "C" void hudDrawWidgetPair(void *, void *, void *, long);
extern "C" void DrawList_resetAlpha(void);
extern "C" unsigned long strlen(const char *);
extern char gPostRaceSongBase[];
extern float trackMenuZero, trackMenuNearClip, trackMenuFarClip, trackMenuFov;
extern float trackDimQuadLeft, trackDimQuadTop, trackDimQuadWidth, trackDimQuadHeight;
extern float gColorComponentMax;
extern const float gMaxTextWidth;
extern char gItem0Name[6], gNum0Name[5], gItem1Name[6];
extern char gPercentS[3], gRowNumberFmt[4], gPageCounterFmt[8];
extern "C" void fn_8021095C(void) {
    struct Entry {
        long f0;
        float f4;
        float f8;
        long fC;
        float f10;
        long f14;
        long f18;
        long f1C;
    };
    struct Layout {
        virtual void v0();
        virtual Entry *entry(const char *);
        virtual void v2();
        virtual Record_802101F8 *picture(const char *);
    };
#define layout ((Layout *)gTrackMusicResource)
#define COPY_ENTRY(dst, src) do { \
        long _y, _x; \
        (dst).f0 = (src)->f0; \
        _x = *(long *)&(src)->f4; \
        _y = *(long *)&(src)->f8; \
        *(long *)&(dst).f4 = _x; \
        *(long *)&(dst).f8 = _y; \
        (dst).fC = (src)->fC; \
        (dst).f10 = (src)->f10; \
        (dst).f14 = (src)->f14; \
        (dst).f18 = (src)->f18; \
        (dst).f1C = (src)->f1C; \
    } while (0)
#define COPY_ROW(dst, src) do { \
        long _x, _y; \
        (dst).id = (src)->id; \
        _x = (src)->x; \
        _y = (src)->y; \
        (dst).x = _x; \
        (dst).y = _y; \
        (dst).justification = (src)->justification; \
        (dst).scale = (src)->scale; \
        (dst).unk14 = (src)->unk14; \
        (dst).color = (src)->color; \
    } while (0)
    char *base = gPostRaceSongBase;
    char path[0x100];
    float matrix[12];
    struct Entry e, g;
    struct Record_802101F8 row;
    struct Entry h0, h1, h2, h3;
    float off[6];
#define ox off[0]
#define oy off[1]
#define dx off[2]
#define dy off[3]
#define bx off[4]
#define by off[5]
    struct Entry *a, *b, *c, *w;
    struct Record_802101F8 *d;
    unsigned long color;
    long first, i, sel, pic;

    if (gAXFXFree != 0) {
        ((void (*)(void))gAXFXFree)();
    }
    initDefaultViewMatrix(matrix);
    DrawList_loadMatrix(matrix);
    setCameraProjection(trackMenuNearClip, trackMenuFarClip, trackMenuFov);
    drawSolidQuad(0x7F000000, trackDimQuadLeft, trackDimQuadTop, trackDimQuadWidth, trackDimQuadHeight);
    flushQueuedDrawing();
    if (gTrackMusicResource != 0) {
        layoutThreePictureRow((Dummy_802101F8 *)layout, (long)(base + 0x94), 0, layout->picture(base + 0xA0));
        color = ((unsigned long)(long)(gColorComponentMax * getUiAnimPhase(1)) << 24) | 0x00FF0000 | 0x0000FF00;
        bx = trackMenuZero;
        by = trackMenuZero;
        dx = trackMenuZero;
        dy = trackMenuZero;
        ox = trackMenuZero;
        oy = trackMenuZero;
        a = layout->entry(gItem0Name);
        b = layout->entry(gNum0Name);
        c = layout->entry(gItem1Name);
        if (a != 0 && b != 0 && c != 0) {
            bx = b->f4 - a->f4;
            by = b->f8 - a->f8;
            dx = c->f4 - a->f4;
            dy = c->f8 - a->f8;
        }
        d = layout->picture(base + 0xAC);
        if (d != 0 && a != 0) {
            ox = *(float *)&d->x - a->f4;
            oy = *(float *)&d->y - a->f8;
        }
        first = gTrackMusicPage * 10;
        i = first;
        while (i < gTrackMusicPathList.m_count && i < first + 10) {
            COPY_ENTRY(e, a);
            e.f4 += dx * (float)(i - first);
            e.f8 += dy * (float)(i - first);
            COPY_ENTRY(g, b);
            g.f4 = e.f4 + bx;
            g.f8 = e.f8 + by;
            if (gTrackMusicSelection == i - first) {
                d = layout->picture(base + 0xAC);
                if (d != 0) {
                    COPY_ROW(row, d);
                    *(float *)&row.x = e.f4 + ox;
                    *(float *)&row.y = e.f8 + oy;
                    layoutThreePictureRow((Dummy_802101F8 *)layout, (long)(base + 0x94), 9, &row);
                }
                e.f18 = color;
                g.f18 = color;
            }
            memset(path, 0, 0xFF);
            strncpy(path, gTrackMusicPathList.m_entries[i], 0xFE);
            while (strlen(path) > 4 && scaledTextWidth(path, e.f10) > gMaxTextWidth) {
                path[strlen(path) - 1] = 0;
            }
            hudSetEntryText(&e, gPercentS, path);
            hudSetEntryText(&g, gRowNumberFmt, i + 1);
            i++;
        }
        w = layout->entry(base + 0xB8);
        if (w != 0) {
            sel = (gTrackMusicSelection == -2 && (unsigned char)gTrackMusicResetOnStop == 0) ? 1 : 0;
            pic = (sel) ? 3 : 6;
            layoutThreePictureRow((Dummy_802101F8 *)layout, (long)(base + 0x94), pic, layout->picture(base + 0xC8));
            COPY_ENTRY(h0, w);
            if (sel) h0.f18 = color;
            drawEntryText(&h0);
        }
        w = layout->entry(base + 0xD4);
        if (w != 0) {
            sel = (gTrackMusicSelection == -2 && (unsigned char)gTrackMusicResetOnStop == 1) ? 1 : 0;
            pic = (sel) ? 3 : 6;
            layoutThreePictureRow((Dummy_802101F8 *)layout, (long)(base + 0x94), pic, layout->picture(base + 0xE8));
            COPY_ENTRY(h1, w);
            if (sel) h1.f18 = color;
            drawEntryText(&h1);
        }
        if (trackMusicSongsOnDisc() > 0) {
            w = layout->entry(base + 0xF8);
            if (w != 0) {
                sel = (gTrackMusicSelection == -1 && (unsigned char)gTrackMusicResetOnRandom == 0) ? 1 : 0;
                pic = (sel) ? 3 : 6;
                layoutThreePictureRow((Dummy_802101F8 *)layout, (long)(base + 0x94), pic, layout->picture(base + 0x104));
                COPY_ENTRY(h2, w);
                if (sel) h2.f18 = color;
                drawEntryText(&h2);
            }
            w = layout->entry(base + 0x110);
            if (w != 0) {
                sel = (gTrackMusicSelection == -1 && (unsigned char)gTrackMusicResetOnRandom == 1) ? 1 : 0;
                pic = (sel) ? 3 : 6;
                layoutThreePictureRow((Dummy_802101F8 *)layout, (long)(base + 0x94), pic, layout->picture(base + 0x120));
                COPY_ENTRY(h3, w);
                if (sel) h3.f18 = color;
                drawEntryText(&h3);
            }
        }
        drawEntryText(layout->entry(base + 0x130));
        setUiText(layout, base + 0x144, gPageCounterFmt, gTrackMusicPage + 1, gTrackMusicPageCount);
        drawEntryText(layout->entry(base + 0x150));
        if (gTrackMusicPage < gTrackMusicPageCount - 1 && gTrackMusicSelection >= 0) {
            hudDrawWidgetPair(layout, base + 0x15C, base + 0x168, 1);
        }
        if (gTrackMusicPage > 0 && gTrackMusicSelection >= 0) {
            hudDrawWidgetPair(layout, base + 0x178, base + 0x184, 1);
        }
        drawEntryText(layout->entry(base + 0x194));
    }
    flushQueuedDrawing();
    DrawList_resetAlpha();
#undef by
#undef bx
#undef dy
#undef dx
#undef oy
#undef ox
#undef COPY_ROW
#undef COPY_ENTRY
#undef layout
}
#pragma cplusplus reset

extern long applyTrackMusicRequest(void);
extern long activateDashSoundSlot(void);
#pragma scheduling invalid_target
/* Handle one track-music dash command: 0x126/0x128 move the song selection, 0x125/0x127 step the page, 0x53 confirms/applies; handled keys refresh the active entry and return 1, all others return 0. */ long handleTrackMusicDashCommand(long keyCode) {
    /* Handle one track-music dash command: 0x126/0x128 move the song selection up/down a row (moveTrackMusicSelection), 0x125/0x127 step the page or toggle OFF/RANDOM (stepTrackMusicPage), 0x53 confirm/apply (call the hook at gAXFXAlloc then applyTrackMusicRequest); 0x113/0x1B are ignored. Handled keys refresh the active entry (activateDashSoundSlot) and return 1; all others return 0. */
    switch (keyCode) {
    case 0x126:
        moveTrackMusicSelection(-1);
        break;
    case 0x128:
        moveTrackMusicSelection(1);
        break;
    case 0x127:
        stepTrackMusicPage(1);
        break;
    case 0x125:
        stepTrackMusicPage(-1);
        break;
    case 0x53:
        ((long (* volatile)(long))gAXFXAlloc)((keyCode - 0x58) == 0);
        applyTrackMusicRequest();
        break;
    case 0x113:
    case 0x1B:
        break;
    default:
        return 0;
    }
    activateDashSoundSlot();
    return 1;
}

/* After the dash's song list changed, re-sync the track-music menu selection
 * (OFF / RANDOM / song row + page) to the song in use, then rebuild the page
 * count (10 songs per page, always at least one) and reset an out-of-range page. */
/* After the dash's song list changed, re-sync the track-music menu selection (OFF / RANDOM / song row + page) to the song in use, then rebuild the page count (10 songs per page, always at least one) and reset an out-of-range page. */ void resyncTrackMusicMenuSelection(void) {
#define trackMusicSongListChanged gTrackMusicListChanged /* the song list was just rebuilt */
#define trackMusicSelection       gTrackMusicSelection /* -2 = OFF, -1 = RANDOM, >= 0 = row on the page */
#define trackMusicPage            gTrackMusicPage /* song-list page the menu is on */
#define trackMusicSongCount       gTrackMusicSongCount /* songs the dash found */
#define trackMusicCurrentSong     gTrackMusicCurrentSong /* song id in use (-1 = none) */
#define EVENT_NAME_OUT            gEventNameKey /* scene/event name output buffer */
#define NO_EVENT                  gInvalidContestName /* "invalid_contest" */
#define SEL_OFF                   (-2)
#define SEL_RANDOM                (-1)
#define SONGS_PER_PAGE            10
    long entryType;
    long songIndex;
    long page;
    long row;
    long pageCount;
    void *scene;
    struct Dummy_802113D8 *sceneResource;

    if (trackMusicSongListChanged != 0) {
        trackMusicSelection = SEL_OFF;
        if (trackMusicSongCount > 0) {
            trackMusicSelectSongForEvent();
            scene = getContestSlotEntry(*(long *)getRaceStateBlock());
            sceneResource = *(struct Dummy_802113D8 **)((char *)scene + 0x20);
            sceneResource->f6(&EVENT_NAME_OUT, NO_EVENT);
            entryType = *(long *)findTrackMusicEntry();
            if (entryType == 1) {
                trackMusicSelection = SEL_RANDOM;
            } else if (entryType == 2) {
                songIndex = trackMusicCurrentSong;
                if (songIndex >= 0) {
                    page = songIndex / SONGS_PER_PAGE;
                    row = songIndex % SONGS_PER_PAGE;
                    trackMusicPage = page;
                    trackMusicSelection = row;
                }
            }
        }
    }
    pageCount = trackMusicSongCount / SONGS_PER_PAGE;
    gTrackMusicPageCount = pageCount;
    if ((trackMusicSongCount % SONGS_PER_PAGE) != 0 || trackMusicSongCount == 0) {
        pageCount++;
        gTrackMusicPageCount = pageCount;
    }
    if (trackMusicPage >= pageCount) {
        trackMusicPage = 0;
    }
#undef trackMusicSongListChanged
#undef trackMusicSelection
#undef trackMusicPage
#undef trackMusicSongCount
#undef trackMusicCurrentSong
#undef EVENT_NAME_OUT
#undef NO_EVENT
#undef SEL_OFF
#undef SEL_RANDOM
#undef SONGS_PER_PAGE
}

#pragma scheduling on
extern long gameLoopWantsRestart(void);
extern void __AXDSPInitCallback_801769E0(void);
extern void pauseSoundManager(void);
extern void setSoundGroupVolume(long, float);
extern long getRaceStateBlock(void);
extern void *getContestSlotEntry(long);
extern void *findTrackMusicEntry();
extern char gInvalidContestName[];
extern long gTrackMusicPrevSong;
extern long gEventNameKey;
extern signed char gTrackMusicResetOnStop;
extern signed char gTrackMusicResetOnRandom;
extern float trackMenuZero;
void TrackMusic_initSelection(void) {
#define sTrackMusicHandle     gTrackMusicDashHandle
#define defaultVolume         trackMenuZero
#define trackMusicSelection   gTrackMusicSelection /* -2 = OFF, -1 = RANDOM, >= 0 = row on the page */
#define trackMusicPage        gTrackMusicPage /* song-list page the menu is on */
#define trackMusicPrevSong    gTrackMusicPrevSong /* song id from the previous selection, kept for restart */
#define trackMusicCurrentSong gTrackMusicCurrentSong /* song id in use (-1 = none) */
#define sResetOnStop          gTrackMusicResetOnStop /* reset the context music buffer when stopped */
#define sResetOnRandom        gTrackMusicResetOnRandom /* reset the context music buffer when randomized */
#define EVENT_NAME_OUT        gEventNameKey /* scene/event name output buffer */
#define NO_EVENT              gInvalidContestName /* "invalid_contest" */
#define SEL_OFF               (-2)
#define SEL_RANDOM            (-1)
#define SONGS_PER_PAGE        10
    long entryType;
    long songIndex;
    long page;
    long row;
    long zero = 0;
    long selOff = SEL_OFF;
    void *scene;
    struct Dummy_802113D8 *sceneResource;

    /* Initializes track-music selection state, refreshes the current track resource, and decodes the saved song index into page/row selection. */
    if (gameLoopWantsRestart() == 0) {
        __AXDSPInitCallback_801769E0();
    }
    pauseSoundManager();
    setSoundGroupVolume(sTrackMusicHandle, defaultVolume);
    trackMusicSelection = selOff;
    trackMusicPage = zero;
    trackMusicPrevSong = trackMusicCurrentSong;
    sResetOnStop = zero;
    sResetOnRandom = zero;
    scene = getContestSlotEntry(*(long *)getRaceStateBlock());
    sceneResource = *(struct Dummy_802113D8 **)((char *)scene + 0x20);
    sceneResource->f6(&EVENT_NAME_OUT, NO_EVENT);
    entryType = *(long *)findTrackMusicEntry();
    if (entryType == 1) {
        trackMusicSelection = SEL_RANDOM;
    } else if (entryType == 2) {
        songIndex = trackMusicCurrentSong;
        if (songIndex >= 0) {
            page = songIndex / SONGS_PER_PAGE;
            row = songIndex % SONGS_PER_PAGE;
            trackMusicPage = page;
            trackMusicSelection = row;
        }
    }
#undef SONGS_PER_PAGE
#undef SEL_RANDOM
#undef SEL_OFF
#undef NO_EVENT
#undef EVENT_NAME_OUT
#undef sResetOnRandom
#undef sResetOnStop
#undef trackMusicCurrentSong
#undef trackMusicPrevSong
#undef trackMusicPage
#undef trackMusicSelection
#undef defaultVolume
#undef sTrackMusicHandle
}

extern float trackMenuNearClip;
extern void resumeSoundManager(void);
extern void Sound_start(void);
#pragma scheduling on
/* Restore the track-music volume to full, resume sound, then run the DSP init hook. */
void TrackMusic_restoreFullVolume(void) {
    float fullVolume = 1.0f;
    setSoundGroupVolume(gTrackMusicDashHandle, fullVolume);
    resumeSoundManager();
    Sound_start();
}
extern void boundedSprintf(void *, ...);
extern long gMp3PathFormat;
extern signed char gTrackMusicSongLoaded0;
extern signed char gTrackMusicSongLoaded1;
extern signed char gTrackMusicSongLoaded2;
// Code of main that had no source file yet: decomp.wtf gave it this one.
 // split_file divides it into the game's real files (file_status shows its range).

extern void trackMusicShufflePlayOrder(void);
extern long findFreeTrackMusicSlot(void);
extern int stricmp(const char *, const char *);
extern int strcollThunk(const char *, const char *, int);
