#ifndef DB_OPTIONPARTS_UNK_H
#define DB_OPTIONPARTS_UNK_H

namespace atn {
class Model;
}

#include "gmk/SeTable.h"
#include "std/msl_common.h"
#include "atn/Color.h"

extern "C" wchar_t* wmemcpy(wchar_t* dst, const wchar_t* src, unsigned long n);

// Types of db/OptionParts_unk.cpp (costume option parts and their level lists), shared with the
// costume menus (game/CosEditPalette_unk.cpp).

// colour of the costume editor palette (db/PaletteTable_unk.cpp): atn::Color
#include "db/PaletteTable_unk.h" // fn_8020BCEC: colour of the costume editor palette
// inferred: "option" row of database/cosedit/option/*.csv (0x44 bytes)
struct OptionPart_unk {
    ~OptionPart_unk() {} // inferred: weak copy 0x8056387C (chr/CharaEquip_unk.cpp)
    atn::FixedString_unk<0x20> mName;
    atn::FixedString_unk<0x20> mKey;
    int mLevel;
};

// inferred: "color" row (0x54 bytes)
struct OptionColor_unk {
    ~OptionColor_unk() {} // inferred: weak copy 0x8056383C (chr/CharaEquip_unk.cpp)
    atn::FixedString_unk<0x20> mGroup; // inferred: texture group
    atn::FixedString_unk<0x20> mLayer;
    atn::Color mColor;
    signed char mChannel; // inferred: 'R' 0, 'G' 1, other 2
    signed char mSlot;    // inferred: index in sColorSlots, -1 if none
    signed char m52;
    bool mEnable;
};

// inferred: "hide"/"base_hide" row: list of option parts (0x64 bytes)
struct OptionHide_unk {
    ~OptionHide_unk() {} // inferred: weak copy 0x805637FC (chr/CharaEquip_unk.cpp)
    atn::FixedString_unk<0x20> mName;
    int mParts[0x10];
    int mCount;
};

// inferred: option parts of a costume (0x10E0 bytes, member of the equipment at 0x80564340)
struct OptionParts_unk {
    void fn_8020C5D4(const char*, int);
    int fn_8020D608(unsigned int);
    void fn_8020DE0C(const char*);

    OptionPart_unk mParts[16];     // 0x000
    OptionColor_unk mColors[24];   // 0x440
    OptionHide_unk mHides[8];      // 0xC20
    OptionHide_unk mBaseHides[4];  // 0xF40
    int mPartCount;                // 0x10D0
    int mColorCount;               // 0x10D4
    int mHideCount;                // 0x10D8
    int mBaseHideCount;            // 0x10DC

    void SetLevels_unk(const bool* levels) {
        const bool* p = levels;
        for (int i = 0; i < mPartCount; i++) {
            mParts[i].mLevel = *p++;
        }
    }
};

// inferred: index of the option part with the hash of a name, -1 if none

#include "atn/WFixedString_unk.h"

// inferred: option of a level list (0x54 bytes)
struct OptionLevel_unk {
    OptionLevel_unk() {}
    ~OptionLevel_unk() {}

    int m00;
    unsigned int mHashes[3];
    WFixedString_unk<0x20> mName;
    int mFree; // inferred: "FREE"
};

// inferred: options of one letter and slot (0x544 bytes)
struct OptionLevelList_unk {
    OptionLevelList_unk() {
        memset(mLevels, 0, sizeof(mLevels));
        mCount = 0;
    }
    ~OptionLevelList_unk() {}

    OptionLevel_unk mLevels[16];
    int mCount;
};

// inferred: level list of a letter and slot
extern "C" OptionLevelList_unk* fn_8020DB18(int letter, int slot);

extern "C" void fn_8020D688();
extern "C" void fn_8020DB58();

// inferred: colour chosen for a "color" row (0x14 bytes)
struct OptionColorOut_unk {
    int m00;
    short mPalette; // inferred: palette index, < 0 if none
    short mId;
    float mColor[3];
};

extern "C" void fn_8020C4C8(int* palettes, OptionParts_unk* parts, OptionColorOut_unk* out);
extern "C" void fn_8020CC64(atn::Model* model, OptionParts_unk* parts, OptionColorOut_unk* out);

#endif
