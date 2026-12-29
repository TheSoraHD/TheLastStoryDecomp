#ifndef ATN_TEXTTABLE_UNK_H
#define ATN_TEXTTABLE_UNK_H

#include "atn/ptr_string_base.h"

// inferred: table of the game texts read from two UTF-16 CSV files (0x1018 bytes, singleton lbl_8087F1E4,
// atn/ptr_string_base_wchar_t_0.cpp); names invented
class TextTable_unk {
public:
    TextTable_unk();
    ~TextTable_unk();
    static void fn_8020C028(); // inferred: creates the singleton

    // inferred: text of entry `id`, or the empty text
    // codegen: const accessor (game/MenuCommon_unk: the table stays in r0 and the index in r3); name invented
    const wchar_t* GetPairConst_unk(int id) const { return mStrings[id].mPtr != 0 ? mStrings[id].mPtr : &lbl_808813D0; }
    const wchar_t* GetPair_unk(int id) { return mStrings[id].mPtr != 0 ? mStrings[id].mPtr : &lbl_808813D0; }
    // inferred: the game also reads the table as 32-bit words: word 2 * i + 1 is the text of entry i (a
    // 32-bit layout; on a 64-bit build this must become mStrings[id >> 1].mPtr)
    const wchar_t* Get_unk(int id) {
        return reinterpret_cast<const wchar_t* const*>(mStrings)[id] != 0
                   ? reinterpret_cast<const wchar_t* const*>(mStrings)[id]
                   : &lbl_808813D0;
    }

    atn::ptr_string_base<wchar_t, 0> mStrings[0x203];
};
extern "C" TextTable_unk* lbl_8087F1E4;

// codegen: the game units read the table through free inlines, not through the methods above (a method
// gives other registers: StrapTask vf14 92.87 -> 92.66): word `i` of the table (word 2 * id + 1 is the text
// of entry id) and the text of entry `id`. Names invented.
inline const wchar_t* TextWord_unk(TextTable_unk* t, int i) {
    const wchar_t* const* w = reinterpret_cast<const wchar_t* const*>(t->mStrings);
    return w[i] != 0 ? w[i] : &lbl_808813D0;
}
inline const wchar_t* TextPair_unk(TextTable_unk* t, int id) {
    return t->mStrings[id].mPtr != 0 ? t->mStrings[id].mPtr : &lbl_808813D0;
}

// codegen: text of entry `id` read through an accessor (the original reads it twice, with two address forms), and the
// word `id` written with an if. Names invented
static inline const wchar_t* TextPtr_unk(TextTable_unk* table, int id) {
    return table->mStrings[id].mPtr;
}
static inline const wchar_t* GetText_unk(TextTable_unk* table, int id) {
    return TextPtr_unk(table, id) != 0 ? TextPtr_unk(table, id) : &lbl_808813D0;
}
static inline const wchar_t* MsgText_unk(TextTable_unk* t, int id) {
    const wchar_t* const* w = reinterpret_cast<const wchar_t* const*>(t->mStrings);
    if (w[id] != 0) {
        return w[id];
    }
    return &lbl_808813D0;
}

#endif
