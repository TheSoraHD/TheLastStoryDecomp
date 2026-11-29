#ifndef DB_PALETTETABLE_UNK_H
#define DB_PALETTETABLE_UNK_H

#include "atn/Color.h"

// inferred: colour read from the CSV (alpha 1 by default)
struct PaletteColorInit_unk : public atn::Color {
    PaletteColorInit_unk() { a = 1.0f; }
};

// inferred: one colour (or effect) of the costume editor palette (0x54 bytes)
struct Palette_unk {
    Palette_unk() { mName[0] = 0; }
    ~Palette_unk() {}

    int m00;
    atn::Color mColor;
    wchar_t mName[0x20]; // 0x14
};

extern "C" Palette_unk* fn_8020BCEC(int); // inferred: colour palette of an index
extern "C" Palette_unk* fn_8020BD14(int); // inferred: effect (part) palette of an index

#endif
