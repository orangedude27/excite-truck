#include "revolution/hbm/nw4hbm/ut/TextWriterBase.h"

#include "revolution/hbm/nw4hbm/ut/CharWriter.h"
#include "revolution/hbm/nw4hbm/ut/inlines.h"

#include "revolution/hbm/nw4hbm/ut/Font.h"

#include "decomp.h"
#include "revolution/hbm/nw4hbm/db.h"

namespace nw4hbm {
namespace ut {

template <typename charT> u32 TextWriterBase<charT>::mFormatBufferSize = 0x100;
template <typename charT> charT* TextWriterBase<charT>::mFormatBuffer;
template <typename charT> TagProcessorBase<charT> TextWriterBase<charT>::mDefaultTagProcessor;

/* Default TextWriterBase constructor: zero char/line spacing, tab width 4,
 * drawing off, and the shared default tag processor. */
template <typename charT>
TextWriterBase<charT>::TextWriterBase() :
    mCharSpace(0.0f),
    mLineSpace(0.0f),
    mTabWidth(4),
    mDrawFlag(0),
    mTagProcessor(&mDefaultTagProcessor) {}

// Destructor: nothing to release here, the base StreamWriterBase and the shared
// format buffer/tag processor are owned elsewhere.
template <typename charT> TextWriterBase<charT>::~TextWriterBase() {}

// Sets the total line height (line spacing plus the font's line feed scaled by
// the vertical scale), derived from the requested height.
template <typename charT> void TextWriterBase<charT>::SetLineHeight(f32 lineHeight) {
    const Font* font = GetFont();
    int linefeed = font ? font->GetLineFeed() : 0;

    mLineSpace = lineHeight - linefeed * GetScaleV();
}

template <typename charT> f32 TextWriterBase<charT>::GetLineHeight() const {
    // Return the current line height: the extra line spacing plus the font's
    // line feed scaled by the vertical scale.
    NW4HBMAssertPointerValid_Line(this, 241);
    const Font* font = GetFont();
    int linefeed = font ? font->GetLineFeed() : 0;

    return mLineSpace + linefeed * GetScaleV();
}

// Sets the writer's line spacing used when laying out lines.
template <typename charT> void TextWriterBase<charT>::SetLineSpace(f32 lineSpace) {
    NW4HBMAssertPointerValid_Line(this, 261);
    mLineSpace = lineSpace;
}

// Sets the extra character spacing added between glyphs when laying out lines.
template <typename charT> void TextWriterBase<charT>::SetCharSpace(f32 charSpace) {
    NW4HBMAssertPointerValid_Line(this, 278);
    mCharSpace = charSpace;
}

// Extra spacing inserted between lines when laying out text.
template <typename charT> f32 TextWriterBase<charT>::GetLineSpace() const { return mLineSpace; }

template <typename charT> f32 TextWriterBase<charT>::GetCharSpace() const {
    NW4HBMAssertPointerValid_Line(this, 312);

    // Extra spacing inserted between characters, in pixels.
    return mCharSpace;
}

template <typename charT> void TextWriterBase<charT>::SetTabWidth(int tabWidth) { mTabWidth = tabWidth; }

template <typename charT> int TextWriterBase<charT>::GetTabWidth() const {
    NW4HBMAssertPointerValid_Line(this, 346);

    // Number of characters per tab stop.
    return mTabWidth;
}

template <typename charT> void TextWriterBase<charT>::SetDrawFlag(u32 flags) { mDrawFlag = flags; }

template <typename charT> u32 TextWriterBase<charT>::GetDrawFlag() const { return mDrawFlag; }

template <typename charT> void TextWriterBase<charT>::SetTagProcessor(TagProcessorBase<charT>* tagProcessor) {
    NW4HBMAssertPointerValid_Line(this, 114);
    NW4HBMAssertPointerValid_Line(tagProcessor, 115);
    // Set the tag processor that interprets control tags in printed text.
    mTagProcessor = tagProcessor;
}

template <typename charT> void TextWriterBase<charT>::ResetTagProcessor() { mTagProcessor = &mDefaultTagProcessor; }

template <typename charT> TagProcessorBase<charT>& TextWriterBase<charT>::GetTagProcessor() const {
    NW4HBMAssertPointerValid_Line(this, 151);
    // Return the tag processor that interprets control tags in printed text.
    return *mTagProcessor;
}

template <typename charT> f32 TextWriterBase<charT>::CalcFormatStringWidth(const charT* format, ...) const {
    Rect rect;
    va_list vargs;

    va_start(vargs, format);
    CalcVStringRect(&rect, format, vargs);
    va_end(vargs);

    return rect.GetWidth();
}

template <typename charT> f32 TextWriterBase<charT>::CalcFormatStringHeight(const charT* format, ...) const {
    Rect rect;
    va_list vargs;

    va_start(vargs, format);
    CalcVStringRect(&rect, format, vargs);
    va_end(vargs);

    return rect.GetHeight();
}

template <typename charT>
void TextWriterBase<charT>::CalcFormatStringRect(Rect* pRect, const charT* format, ...) const {
    va_list vargs;

    va_start(vargs, format);
    CalcVStringRect(pRect, format, vargs);
    va_end(vargs);
}

template <typename charT>
f32 TextWriterBase<charT>::AdjustCursor(float* xOrigin, float* yOrigin, const charT* str, int length) {
    // Shift the cursor origin by the string's alignment (center/right on each
    // axis), place the cursor on the aligned line/string start, and return the
    // string's width.
    f32 textWidth = 0.0f;
    f32 textHeight = 0.0f;

    if (!IsDrawFlagSet(DRAWFLAG_MASK_ALL, DRAWFLAG_ALIGN_V_CENTER | DRAWFLAG_ALIGN_V_TOP)
        && !IsDrawFlagSet(DRAWFLAG_MASK_ALL, DRAWFLAG_ALIGN_TEXT_BASELINE)) {
        Rect textRect;

        CalcStringRect(&textRect, str, length);
        textWidth = textRect.left + textRect.right;
        textHeight = textRect.top + textRect.bottom;
    }

    if (IsDrawFlagSet(DRAWFLAG_MASK_ALIGN_H, DRAWFLAG_ALIGN_H_CENTER)) {
        *xOrigin -= textWidth / 2.0f;
    } else if (IsDrawFlagSet(DRAWFLAG_MASK_ALIGN_H, DRAWFLAG_ALIGN_H_RIGHT)) {
        *xOrigin -= textWidth;
    }

    if (IsDrawFlagSet(DRAWFLAG_MASK_ALIGN_V, DRAWFLAG_ALIGN_V_CENTER)) {
        *yOrigin -= textHeight / 2.0f;
    } else if (IsDrawFlagSet(DRAWFLAG_MASK_ALIGN_V, DRAWFLAG_ALIGN_V_TOP)) {
        *yOrigin -= textHeight;
    }

    if (IsDrawFlagSet(DRAWFLAG_MASK_ALIGN_TEXT, DRAWFLAG_ALIGN_TEXT_CENTER)) {
        f32 width = CalcLineWidth(str, length);
        f32 offset = (textWidth - width) / 2.0f;
        SetCursorX(*xOrigin + offset);
    } else if (IsDrawFlagSet(DRAWFLAG_MASK_ALIGN_TEXT, DRAWFLAG_ALIGN_TEXT_RIGHT)) {
        f32 width = CalcLineWidth(str, length);
        f32 offset = textWidth - width;
        SetCursorX(*xOrigin + offset);
    } else {
        SetCursorX(*xOrigin);
    }

    if (IsDrawFlagSet(DRAWFLAG_MASK_ALIGN_V, DRAWFLAG_ALIGN_V_CENTER | DRAWFLAG_ALIGN_V_TOP)) {
        SetCursorY(*yOrigin);
    } else {
        SetCursorY(*yOrigin + GetFontAscent());
    }

    return textWidth;
}

// Print the wide string at the cursor, applying tag operations and alignment; returns the text width.
template <typename charT> f32 TextWriterBase<charT>::PrintImpl(const charT* str, int length) {
    NW4HBMAssertPointerValid_Line(this, 1055);
    NW4HBMAssertPointerValid_Line(str, 1056);
    NW4HBMAssertPointerValid_Line(GetFont(), 1057);
    NW4HBMAssertHeaderMinimumValue_Line(length, 0, 1058);
    f32 xOrigin = GetCursorX();
    f32 yOrigin = GetCursorY();
    f32 orgCursorX = xOrigin;
    f32 orgCursorY = yOrigin;
    f32 xCursorAdj = 0.0f;
    f32 yCursorAdj = 0.0f;
    f32 textWidth = 0.0f;
    bool charSpace = false;

    textWidth = AdjustCursor(&xOrigin, &yOrigin, str, length);
    xCursorAdj = orgCursorX - GetCursorX();
    yCursorAdj = orgCursorY - GetCursorY();

    PrintContext<charT> context = {this, str, xOrigin, yOrigin, 0};
    CharStrmReader reader = GetFont()->GetCharStrmReader();
    reader.Set(str);

    u16 ch = reader.Next();

    while (static_cast<const charT*>(reader.GetCurrentPos()) - str <= length) {
        if (ch < ' ') { // C0 control characters under space
            context.str = static_cast<const charT*>(reader.GetCurrentPos());
            context.flags = 0;
            context.flags |= (charSpace ? 0 : 1);

            Operation operation = mTagProcessor->Process(ch, &context);

            if (operation == OPERATION_NEXT_LINE) {
                NW4HBMAssertPointerValid_Line(context.str, 1097);

                if (IsDrawFlagSet(DRAWFLAG_MASK_ALIGN_TEXT, DRAWFLAG_ALIGN_TEXT_CENTER)) {
                    int remain = length - (context.str - str);
                    f32 width = CalcLineWidth(context.str, remain);
                    f32 offset = (textWidth - width) / 2.0f;

                    SetCursorX(context.xOrigin + offset);
                } else if (IsDrawFlagSet(DRAWFLAG_MASK_ALIGN_TEXT, DRAWFLAG_ALIGN_TEXT_RIGHT)) {
                    int remain = length - (context.str - str);
                    f32 width = CalcLineWidth(context.str, remain);
                    f32 offset = textWidth - width;

                    SetCursorX(context.xOrigin + offset);
                } else {
                    f32 width = GetCursorX() - context.xOrigin;

                    textWidth = Max(textWidth, width);
                    SetCursorX(context.xOrigin);
                }
                charSpace = false;
            } else if (operation == OPERATION_NO_CHAR_SPACE) {
                charSpace = false;
            } else if (operation == OPERATION_CHAR_SPACE) {
                charSpace = true;
            } else if (operation == OPERATION_END_DRAW) {
                break;
            }

            NW4HBMAssertPointerValid_Line(context.str, 1137);
            reader.Set(context.str);
        } else {
            f32 baseY = GetCursorY();

            if (charSpace) {
                MoveCursorX(GetCharSpace());
            }

            charSpace = true;

            {
                const Font* font = GetFont();
                f32 baselineAdj = -font->GetBaselinePos() * GetScaleV();

                MoveCursorY(baselineAdj);
            }

            CharWriter::Print(ch);
            SetCursorY(baseY);
        }

        ch = reader.Next();
    }

                if (IsDrawFlagSet(DRAWFLAG_MASK_ALIGN_V, DRAWFLAG_ALIGN_V_CENTER) ||
                IsDrawFlagSet(DRAWFLAG_MASK_ALIGN_V, DRAWFLAG_ALIGN_V_TOP)) {
        SetCursorY(orgCursorY);
    } else {
        MoveCursorY(yCursorAdj);
    }

    return textWidth;
}

/* Bounding box of a whole (multi-line) string: starting from the origin, walk
 * the text line by line with CalcLineRectImpl and accumulate the union of every
 * line rectangle into pRect. */
template <typename charT> void TextWriterBase<charT>::CalcStringRectImpl(Rect* pRect, const charT* str, int length) {
    // Measures the bounding box of a (possibly multi-line) string: walks the
    // text line by line from the origin and unions each line's rect into pRect.
    NW4HBMAssertPointerValid_Line(this, 1010);
    NW4HBMAssertPointerValid_Line(pRect, 1011);
    NW4HBMAssertPointerValid_Line(str, 1012);
    NW4HBMAssertHeaderMinimumValue_Line(length, 0, 1013);
    int remain = length;
    const charT* pos = str;

    pRect->left = 0.0;
    pRect->right = 0.0;
    pRect->top = 0.0;
    pRect->bottom = 0.0;

    SetCursor(0.0f, 0.0f);

    do {
        Rect rect;
        int read = CalcLineRectImpl(&rect, pos, remain);

        pos += read;
        remain -= read;

        pRect->left = Min(pRect->left, rect.left);
        pRect->top = Min(pRect->top, rect.top);
        pRect->right = Max(pRect->right, rect.right);
        pRect->bottom = Max(pRect->bottom, rect.bottom);
    } while (remain > 0);
}

// Computes the bounding rectangle of the rendered string, updating the cursor; returns the number of characters consumed.
template <typename charT> int TextWriterBase<charT>::CalcLineRectImpl(Rect* pRect, const charT* str, int length) {
    NW4HBMAssertPointerValid_Line(this, 893);
    NW4HBMAssertPointerValid_Line(pRect, 894);
    NW4HBMAssertPointerValid_Line(str, 895);
    NW4HBMAssertHeaderMinimumValue_Line(length, 0, 896);
    PrintContext<charT> context = {this, str, 0.0f, 0.0f, 0};

    const Font* font = GetFont();
    f32 penX = 0.0f;
    bool charSpace = false;

    NW4HBMAssertPointerValid_Line(font, 902);
    CharStrmReader reader = font->GetCharStrmReader();

    pRect->left = 0.0f;
    pRect->right = 0.0f;
    pRect->top = Min(0.0f, GetLineHeight());
    pRect->bottom = Max(0.0f, GetLineHeight());

    reader.Set(str);

    for (u16 ch = reader.Next(); static_cast<const charT*>(reader.GetCurrentPos()) - str <= length;
         ch = reader.Next()) {
        if (ch < ' ') {
            Operation operation;
            Rect rect(penX, 0.0f, 0.0f, 0.0f);

            context.str = static_cast<const charT*>(reader.GetCurrentPos());
            context.flags = 0;
            context.flags |= (charSpace ? 0 : 1);

            SetCursorX(penX);

            operation = mTagProcessor->CalcRect(&rect, ch, &context);

            NW4HBMAssertPointerValid_Line(context.str, 936);
            reader.Set(context.str);

            pRect->left = Min(pRect->left, rect.left);
            pRect->top = Min(pRect->top, rect.top);
            pRect->right = Max(pRect->right, rect.right);
            pRect->bottom = Max(pRect->bottom, rect.bottom);

            penX = GetCursorX();

            if (operation == OPERATION_END_DRAW) {
                return length;
            } else if (operation == OPERATION_NO_CHAR_SPACE) {
                charSpace = false;
            } else if (operation == OPERATION_CHAR_SPACE) {
                charSpace = true;
            } else if (operation == OPERATION_NEXT_LINE) {
                break;
            }
        } else {
            if (charSpace) {
                penX += GetCharSpace();
            }

            charSpace = true;

            if (IsWidthFixed()) {
                penX += GetFixedWidth();
            } else {
                penX += GetFont()->GetCharWidth(ch) * GetScaleH();
            }

            pRect->left = Min(pRect->left, penX);
            pRect->right = Max(pRect->right, penX);
        }
    }

    return static_cast<const charT*>(reader.GetCurrentPos()) - str;
}

template <typename charT> f32 TextWriterBase<charT>::CalcLineWidth(const charT* str, int length) {
    NW4HBMAssertPointerValid_Line(this, 861);
    NW4HBMAssertPointerValid_Line(str, 862);
    NW4HBMAssertHeaderMinimumValue_Line(length, 0, 863);
    Rect rect;
    TextWriterBase<charT> myCopy(*this);

    myCopy.SetCursor(0.0f, 0.0f);
    myCopy.CalcLineRectImpl(&rect, str, length);
    return rect.GetWidth();
}

template <typename charT> charT* TextWriterBase<charT>::GetBuffer() { return mFormatBuffer; }

template <typename charT> u32 TextWriterBase<charT>::GetBufferSize() { return mFormatBufferSize; }

template <typename charT> charT* TextWriterBase<charT>::SetBuffer(u32 size) {
    NW4HBMAssertHeaderMinimumValue(size, 1);
    charT* oldBuffer = mFormatBuffer;

    mFormatBuffer = NULL;
    mFormatBufferSize = size;

    return oldBuffer;
}

template <typename charT> charT* TextWriterBase<charT>::SetBuffer(charT* buffer, u32 size) {
    NW4HBMAssertPointerValid(buffer);
    NW4HBMAssertHeaderMinimumValue(size, 1);
    charT* oldBuffer = mFormatBuffer;

    mFormatBuffer = buffer;
    mFormatBufferSize = size;

    return oldBuffer;
}

/* NUL-terminated overload: measure the string with StrLen and forward to
 * Print(str, length); returns the width of the characters printed. */
template <typename charT> f32 TextWriterBase<charT>::Print(const charT* str) {
    NW4HBMAssertPointerValid_Line(this, 733);
    NW4HBMAssertPointerValid_Line(str, 734);
    return Print(str, StrLen(str));
}

template <typename charT> f32 TextWriterBase<charT>::Print(const charT* str, int length) {
    NW4HBMAssertPointerValid_Line(this, 705);
    NW4HBMAssertPointerValid_Line(str, 706);
    NW4HBMAssertHeaderMinimumValue_Line(length, 0, 707);
    TextWriterBase<charT> myCopy(*this);

    f32 width = myCopy.PrintImpl(str, length);
    SetCursor(myCopy.GetCursorX(), myCopy.GetCursorY());

    return width;
}

template <typename charT> f32 TextWriterBase<charT>::VPrintf(const charT* format, va_list args) {
    NW4HBMAssertPointerValid_Line(this, 678);
    NW4HBMAssertPointerValid_Line(format, 679);

    charT* buffer = mFormatBuffer ? mFormatBuffer : static_cast<charT*>(__alloca(mFormatBufferSize));

    int length = VSNPrintf(buffer, mFormatBufferSize, format, args);
    f32 width = Print(buffer, length);
    return width;
}

template <typename charT> f32 TextWriterBase<charT>::Printf(const charT* format, ...) {
    // Prints a printf-style formatted string to the writer; returns the printed width in pixels.
    NW4HBMAssertPointerValid_Line(this, 650);
    NW4HBMAssertPointerValid_Line(format, 651);
    va_list vargs;

    va_start(vargs, format);
    f32 width = VPrintf(format, vargs);
    va_end(vargs);

    return width;
}

template <typename charT> void TextWriterBase<charT>::CalcStringRect(Rect* pRect, const charT* str) const {
    CalcStringRect(pRect, str, StrLen(str));
}

template <typename charT> void TextWriterBase<charT>::CalcStringRect(Rect* pRect, const charT* str, int length) const {
    NW4HBMAssertPointerValid_Line(this, 548);
    NW4HBMAssertPointerValid_Line(pRect, 549);
    NW4HBMAssertPointerValid_Line(str, 550);
    NW4HBMAssertHeaderMinimumValue_Line(length, 0, 551);
    TextWriterBase<charT> myCopy(*this);

    myCopy.CalcStringRectImpl(pRect, str, length);
}

template <typename charT> f32 TextWriterBase<charT>::CalcStringHeight(const charT* str) const {
    return CalcStringHeight(str, StrLen(str));
}

template <typename charT> f32 TextWriterBase<charT>::CalcStringHeight(const charT* str, int length) const {
    Rect rect;

    CalcStringRect(&rect, str, length);
    return rect.GetHeight();
}

template <typename charT> f32 TextWriterBase<charT>::CalcStringWidth(const charT* str) const {
    return CalcStringWidth(str, StrLen(str));
}

template <typename charT> f32 TextWriterBase<charT>::CalcStringWidth(const charT* str, int length) const {
    Rect rect;

    CalcStringRect(&rect, str, length);
    return rect.GetWidth();
}

template <typename charT>
void TextWriterBase<charT>::CalcVStringRect(Rect* pRect, const charT* format, va_list args) const {
    NW4HBMAssertPointerValid_Line(this, 0);
    NW4HBMAssertPointerValid_Line(format, 0);
    NW4HBMAssertPointerValid_Line(pRect, 0);
    charT* buffer = mFormatBuffer ? mFormatBuffer : static_cast<charT*>(__alloca(mFormatBufferSize));

    int length = VSNPrintf(buffer, mFormatBufferSize, format, args);
    CalcStringRect(pRect, buffer, length);
}

template class TextWriterBase<char>;
template class TextWriterBase<wchar_t>;


} // namespace ut
} // namespace nw4hbm
