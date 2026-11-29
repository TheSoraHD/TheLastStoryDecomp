#ifndef DB_TUTORIALTABLE_UNK_H
#define DB_TUTORIALTABLE_UNK_H

#include "gmk/SeTable.h"

extern "C" unsigned long wcslen(const wchar_t* s);
extern "C" wchar_t* wmemcpy(wchar_t* dst, const wchar_t* src, unsigned long n);

// inferred: wide fixed-size string (as atn::FixedString_unk, with wcslen + wmemcpy). Name invented.
template <int N>
struct WFixedString_unk {
    WFixedString_unk() { mStr[0] = 0; }
    WFixedString_unk& operator=(const wchar_t* str) {
        if (str != mStr) {
            wmemcpy(mStr, str, wcslen(str) + 1);
        }
        return *this;
    }
    wchar_t mStr[N];
};

// inferred: one row of /boot/tutorial_table_xx.u16 (0xEC bytes); constructor and empty destructor
// are emitted out of line for __construct_new_array (fn_8021F040, fn_8021F054)
struct TutorialEntry_unk {
    TutorialEntry_unk() {}
    ~TutorialEntry_unk() {}

    int mId;  // inferred: also the event flag that unlocks it (NewCampPartsHint)
    int m04;  // inferred: shown at once (GameTask::fn_80376324); NewCampPartsHint marks it as read
    atn::FixedString_unk<0x20> m08;
    WFixedString_unk<0x40> mName; // 0x28
    int mCategory;                // 0xA8: inferred: category of the hint list
    atn::FixedString_unk<0x40> mAC;
};

extern "C" TutorialEntry_unk* fn_8021F09C(int id); // inferred: row of the tutorial table
extern "C" TutorialEntry_unk* fn_8021F0D4(int); // inferred: row by index (fn_8021F094: number of rows)

#endif
