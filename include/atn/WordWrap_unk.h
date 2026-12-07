#ifndef ATN_WORDWRAP_UNK_H
#define ATN_WORDWRAP_UNK_H

// inferred: word wrap of the texts (atn/WordWrap_unk.cpp). One declaration for the callers: they
// declared fn_800E0000 with the arguments in other orders (same registers on the Wii, not in every
// PC ABI).
#include "std/string.h"
#include "std/vector.h"

// inferred: measures one character; returns < 0 to use the font
typedef float (*MeasureChar_unk)(wchar_t c, const wchar_t** p, float size);

// inferred: wraps `text` to `maxWidth` and appends each line to `lines` (0x800E0000)
extern "C" void fn_800E0000(std::vector<std::basic_string<wchar_t> >* lines, const wchar_t* text, float maxWidth,
                            float size, float spacing, int a, int b, MeasureChar_unk measure);
// inferred: the same text wrapped into one string (0x800DFB40)
extern "C" std::basic_string<wchar_t> fn_800DFB40(const wchar_t* text, float maxWidth, float size, float spacing,
                                                  int a, int b, MeasureChar_unk measure, int mode);

// inferred: appends `line` to the wrapped lines (the callers that pad the lines up to a count:
// MP/D2ACommonDialog, MenuCommonTask); name invented
inline void AddLine_unk(const std::basic_string<wchar_t>& line, std::vector<std::basic_string<wchar_t> >* const& lines) {
    lines->push_back(line);
}

#endif
