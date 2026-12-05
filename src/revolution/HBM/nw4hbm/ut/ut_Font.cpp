#include "revolution/hbm/nw4hbm/ut/Font.h"

#include "revolution/hbm/nw4hbm/db.h"
#include "revolution/hbm/nw4hbm/ut/CharStrmReader.h"

namespace nw4hbm {
namespace ut {

void Font::InitReaderFunc(FontEncoding encoding) {
    // Select the character-stream reader function for the font's encoding
    // (UTF-8, UTF-16, Shift-JIS; CP-1252 is the default).
    NW4HBMAssertPointerValid_Line(this, 43);

    switch (encoding) {
        case FONT_ENCODING_UTF8:
            mReaderFunc = &CharStrmReader::ReadNextCharUTF8;
            break;

        case FONT_ENCODING_UTF16:
            mReaderFunc = &CharStrmReader::ReadNextCharUTF16;
            break;

        case FONT_ENCODING_SJIS:
            mReaderFunc = &CharStrmReader::ReadNextCharSJIS;
            break;

        default:
        case FONT_ENCODING_CP1252:
            mReaderFunc = &CharStrmReader::ReadNextCharCP1252;
            break;
    }
}

} // namespace ut
} // namespace nw4hbm
