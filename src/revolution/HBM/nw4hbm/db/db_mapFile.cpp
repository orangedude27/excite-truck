/* Address-to-symbol lookup for assertions and the debug print helpers: map files
   (.map text produced by the linker) are registered either from a memory buffer or
   from DVD, and an address is resolved by scanning the symbol lines of whichever
   registered file covers it. */

#include "revolution/hbm/nw4hbm/db/mapFile.h"

#include "revolution/dvd.h"
#include "revolution/os.h"

#include "revolution/hbm/HBMAssert.hpp"

typedef u8 GetCharFunc(u8 const* buf);

namespace nw4hbm {
namespace db {
static void MapFile_Append_(MapFile* pMapFile);

/* Looks an address up in one map file: in-memory buffer when the map is loaded, else opens the map file from DVD. */
static bool QuerySymbolToSingleMapFile_(MapFile* pMapFile, u32 address, u8* strBuf, u32 strBufSize) NO_INLINE;

static u8 sMapBuf[0x200];
static s32 sMapBufOffset = -1;
static DVDFileInfo sFileInfo;
static u32 sFileLength;
static MapFile* sMapFileList;
static GetCharFunc* GetCharPtr_;
} // namespace db
} // namespace nw4hbm

namespace nw4hbm {
namespace db {
/* Registers a map file whose contents the caller already loaded into mapDataBuf
   (NULL for the module means it describes the main executable). */
MapFileHandle MapFile_Regist(void* buffer, void* mapDataBuf, OSModuleInfo* moduleInfo) {
    MapFile* pMapFile = static_cast<MapFile*>(buffer);

    NW4HBMAssertPointerNonnull(buffer);
    NW4HBMAssertPointerNonnull(mapDataBuf);

    pMapFile->mapBuf = static_cast<byte_t*>(mapDataBuf);
    pMapFile->moduleInfo = moduleInfo;
    pMapFile->fileEntry = -1;
    pMapFile->next = NULL;

    MapFile_Append_(pMapFile);

    return pMapFile;
}

/* Hooks a map file into the lookup list: main-executable maps go first, module
   maps right after them, so the executable's symbols win over module symbols. */
static void MapFile_Append_(MapFile* pMapFile) {
    NW4HBMAssertPointerNonnull(pMapFile);

    if (sMapFileList == NULL) {
        sMapFileList = pMapFile;
        return;
    }

    if (pMapFile->moduleInfo) {
        pMapFile->next = sMapFileList->next;
        sMapFileList->next = pMapFile;
    } else {
        NW4HBMAssert(sMapFileList->moduleInfo != NULL);

        pMapFile->next = sMapFileList;
        sMapFileList = pMapFile;
    }
}

/* Registers a map file that stays on disc, identified by its path; it is opened
   on the first symbol lookup. */
MapFileHandle MapFile_RegistOnDvd(void* buffer, char const* filePath, OSModuleInfo* moduleInfo) {
    MapFile* pMapFile = static_cast<MapFile*>(buffer);

    NW4HBMAssertPointerNonnull(buffer);
    NW4HBMAssertPointerNonnull(filePath);

    pMapFile->mapBuf = NULL;
    pMapFile->moduleInfo = moduleInfo;
    pMapFile->fileEntry = DVDConvertPathToEntrynum(filePath);

    NW4HBMAssert(pMapFile->fileEntry >= 0);

    pMapFile->next = NULL;

    MapFile_Append_(pMapFile);

    return pMapFile;
}

/* True once at least one map file has been registered. */
bool MapFile_Exists(void) { return sMapFileList ? true : false; }

/* Reads one character from a memory buffer. */
static u8 GetCharOnMem_(u8 const* buf) { return *buf; }

/* Reads one byte from the DVD-backed map file at a mapped address, refilling the
   0x200-byte cache block (32-byte aligned read with interrupts disabled) when the
   address falls outside the cached range. */
static u8 GetCharOnDvd_(u8 const* fileAddress) {
    u32 endOffset;
    s32 blockOffset;
    s32 const bufferOffset = sMapBufOffset;
    s32 addressValue = (s32)(reinterpret_cast<u32>(fileAddress) & ~0x80000000);
    s32 offset = addressValue - bufferOffset;

    if ((u32)addressValue < sFileLength == false) {
        return false;
    }

    if (bufferOffset < 0 || offset < 0 || ARRAY_COUNT(sMapBuf) <= offset) {
        s32 readResult;
        s32 readSize;

        blockOffset = ROUNDDOWN(addressValue, 32);
        endOffset = (sMapBufOffset = blockOffset) + ARRAY_COUNT(sMapBuf);
        offset = addressValue - blockOffset;

        u32 fileLength = sFileLength;
        if (endOffset >= fileLength) {
            readSize = ROUND_UP(fileLength - blockOffset, 32);
        } else {
            readSize = ARRAY_COUNT(sMapBuf);
        }

        int interruptState = OSEnableInterrupts();

        readResult = DVDReadAsyncPrio(&sFileInfo, sMapBuf, readSize, sMapBufOffset, NULL, 2);

        while (DVDGetCommandBlockStatus(&sFileInfo.block)) {
        }

        OSRestoreInterrupts(interruptState);

        if (readResult > 0 == false) {
            return false;
        }
    }

    return static_cast<u8>(sMapBuf[offset]);
}

/* Returns the start of the line `lines` newlines after buf, or NULL when the
   text ends first. */
static u8* SearchNextLine_(u8* buf, s32 lines) {
    u8 c;

    NW4HBMAssertPointerNonnull_Line(GetCharPtr_, 361);

    if (buf == NULL) {
        return NULL;
    }

    for (; (c = (*GetCharPtr_)(buf)) != '\0'; buf++) {
        if (c == '\n') {
            if (--lines <= 0) {
                return buf + 1;
            }
        }
    }

    return NULL;
}

/* Returns the first line after buf that starts with '.', i.e. the start of the
   next map-file section header, or NULL at the end of the text. */
static u8* SearchNextSection_(u8* buf) {
    NW4HBMAssertPointerNonnull_Line(GetCharPtr_, 397);

    do {
        buf = SearchNextLine_(buf, 1);

        if (!buf) {
            return NULL;
        }
    } while ((*GetCharPtr_)(buf) != '.');

    return buf;
}

/* Return the pointer to the argNum-th (0-based) argument of a symbol line read
 * through GetCharPtr_: runs of non-splitter characters are the arguments; stop
 * at end of line (NUL or '\n') and return 0 if the argument does not exist. */
static u8* SearchParam_(u8* lineTop, u32 argNum, u8 splitter) {
    int inArg = 0;
    u8* line = lineTop;

    NW4HBMAssertPointerNonnull_Line(GetCharPtr_, 432);

    if (line == NULL) {
        return NULL;
    }

    while (true) {
        u8 c = (*GetCharPtr_)(line);

        if (c == '\0' || c == '\n') {
            return 0;
        }

        if (inArg) {
            if (c == splitter) {
                inArg = 0;
            }
        } else if (c != splitter) {
            if (!argNum--) {
                return line;
            }

            inArg = 1;
        }

        line++;
    }

    return 0;
}

/* Parse a hexadecimal number (digits 0-9, a-z, A-Z) from str through the db
 * character reader GetCharPtr_; returns the value accumulated so far when a
 * non-hex character is reached, or 0 if the value would overflow a u32. */
static u32 XStrToU32_(u8 const* str) {
    u32 val = 0;

    NW4HBMAssertPointerNonnull_Line(str, 486);
    NW4HBMAssertPointerNonnull_Line(GetCharPtr_, 487);

    while (true) {
        u32 num;
        u8 c;

        c = (*GetCharPtr_)(str);

        if ('0' <= c && c <= '9') {
            num = static_cast<u32>(c - '0');
        } else if ('a' <= c && c <= 'z') {
            num = static_cast<u32>(c - ('a' - 10));
        } else if ('A' <= c && c <= 'Z') {
            num = static_cast<u32>(c - ('A' - 10));
        } else {
            return val;
        }

        if (val >= 0x10000000) {
            return 0;
        }

        val = num + (val << 4);
        str++;
    }

    return 0;
}

/* Copies characters from buf into str until the splitter, a NUL or a newline,
   NUL-terminating the result; returns how many characters were stored (at most
   strLenMax - 1). */
static u32 CopySymbol_(u8 const* buf, u8* str, u32 strLenMax, u8 splitter) {
    u32 cnt = 0;

    NW4HBMAssertPointerNonnull_Line(buf, 544);
    NW4HBMAssertPointerNonnull_Line(str, 545);
    NW4HBMAssertPointerNonnull_Line(GetCharPtr_, 546);

    while (true) {
        u8 c = (*GetCharPtr_)(buf++);

        if (c == splitter || c == '\0' || c == '\n') {
            *str = '\0';
            return cnt;
        }

        *str = c;
        str++;
        cnt++;

        if (cnt >= strLenMax - 1) {
            *str = '\0';
            return cnt;
        }
    }

    return 0;
}

/* Scans the map file text in buf for the symbol covering address, using moduleInfo's
   sections to rebase each section's symbol lines. The found symbol name goes to strBuf
   (empty when the matching line has no name column); returns whether a match was found. */
static bool QuerySymbolToMapFile_(u8* buf, OSModuleInfo const* moduleInfo, u32 address, u8* strBuf, u32 strBufSize) {
    OSSectionInfo* sectionInfo = NULL;
    u32 sectionCnt;

    NW4HBMAssertPointerNonnull_Line(strBuf, 602);
    NW4HBMAssert_Line(strBufSize > 0, 603);

    if (moduleInfo) {
        sectionInfo = reinterpret_cast<OSSectionInfo*>(moduleInfo->sectionInfoOffset);
        sectionCnt = moduleInfo->numSections;
    }

    do {
        u32 offset = 0;

        buf = SearchNextSection_(buf);
        buf = SearchNextLine_(buf, 3);

        if (sectionInfo) {
            offset = sectionInfo->offset;

            if (address < offset) {
                goto get_next_section_info;
            }

            if (address >= offset + sectionInfo->size) {
                goto get_next_section_info;
            }
        }

        while (true) {
            u8* param;
            u32 startAddr;
            u32 size;

            buf = SearchNextLine_(buf, 1);
            if (!buf) {
                return false;
            }

            param = SearchParam_(buf, 1, ' ');
            if (!param) {
                break;
            }

            size = XStrToU32_(param);
            param = SearchParam_(buf, 2, ' ');
            if (!param) {
                break;
            }

            startAddr = XStrToU32_(param);
            if (!startAddr) {
                continue;
            }

            startAddr = startAddr + offset;
            if (address < startAddr || startAddr + size <= address) {
                continue;
            }

            param = SearchParam_(buf, 5, ' ');
            if (!param) {
                *strBuf = '\0';
                return true;
            }

            if ((*GetCharPtr_)(param) == '.') {
                continue;
            }

            CopySymbol_(param, strBuf, strBufSize, ' ');
            return true;
        }

    get_next_section_info:
        if (sectionInfo) {
            if (!--sectionCnt) {
                return false;
            }

            sectionInfo++;
        }
    } while (true);

    return false;
}

/* Looks an address up in one map file: through the in-memory buffer when the map is already
   loaded, otherwise by opening the map file from DVD and closing it again afterwards. */
static bool QuerySymbolToSingleMapFile_(MapFile* pMapFile, u32 address, u8* strBuf, u32 strBufSize) {
    NW4HBMAssertPointerNonnull_Line(pMapFile, 723);
    NW4HBMAssertPointerNonnull_Line(strBuf, 724);

    if (pMapFile->mapBuf) {
        GetCharPtr_ = &GetCharOnMem_;
        return QuerySymbolToMapFile_(pMapFile->mapBuf, pMapFile->moduleInfo, address, strBuf, strBufSize);
    }

    if (pMapFile->fileEntry >= 0) {
        bool ret;

        if (DVDFastOpen(pMapFile->fileEntry, &sFileInfo)) {
            sFileLength = sFileInfo.size;
            GetCharPtr_ = &GetCharOnDvd_;
            /* The map text on disc is addressed through the 0x80000000-based address
               space (the reader masks that bit off), so start the scan at that base. */
            ret = QuerySymbolToMapFile_(reinterpret_cast<u8*>(OS_BOOT_INFO.diskID.game), pMapFile->moduleInfo, address,
                                        strBuf, strBufSize);

            DVDClose(&sFileInfo);
            return ret;
        }
    }

    *strBuf = '\0';
    return false;
}

/* Look an address up in every loaded map file: return true as soon as one file can
   resolve it into strBuf (symbol name plus offset), false if none can. */
bool MapFile_QuerySymbol(u32 address, u8* strBuf, u32 strBufSize) {
    MapFile* pMap;
    for (pMap = sMapFileList; pMap; pMap = pMap->next) {
        if (QuerySymbolToSingleMapFile_(pMap, address, strBuf, strBufSize)) {
            return true;
        }
    }

    return false;
}

} // namespace db
} // namespace nw4hbm
