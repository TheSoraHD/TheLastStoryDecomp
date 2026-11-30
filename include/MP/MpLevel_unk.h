#ifndef MP_MPLEVEL_UNK_H
#define MP_MPLEVEL_UNK_H

#include "atn/Array_unk.h"
#include "std/msl_common.h"

// inferred: titles by experience of the multiplayer mode ("title" rows of MP/Text.cpp: rank, experience,
// a, b); the table is MP::Manager2::m610 (names invented)
struct MpLevel_unk {
    int mRank; // 0x00
    int mExp;  // 0x04
    int mNext; // 0x08: inferred: experience to the next rank
    int m0C;
    int m10;
};
struct MpLevelTable_unk;
// inferred: the levels and the points ("point" rows: three values per row; 11 rows, MP::Manager2 clears 0x8C
// bytes)
struct MpLevelTable_unk {
    // inferred: the constructor of MP::Manager2 (0x804D0328) clears the whole object after the array
    MpLevelTable_unk() { memset(this, 0, sizeof(MpLevelTable_unk)); }
    void fn_80507310(const char*, int);
    MpLevel_unk* fn_805075C4(int);
    MpLevel_unk* fn_80507610(int);
    int fn_80507654(int, int);
    int fn_805076F8(int, int, int);
    int fn_80507764(int);
    int GetNext_unk(int exp) {
        return fn_80507610(exp) != 0 ? fn_80507610(exp)->mNext : mLevels.mData->mExp;
    }
    atn::SimpleArray<MpLevel_unk> mLevels; // 0x00
    int mPoints[11][3];                   // 0x08
};

#endif
