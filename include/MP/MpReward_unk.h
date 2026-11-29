#ifndef MP_MPREWARD_UNK_H
#define MP_MPREWARD_UNK_H

#include "atn/FixedArray.h"

extern "C" void* memset(void* dst, int c, unsigned long n);

// inferred: rewards of the online mode ("begin" <id> ... "end" rows, "PVP"/"RAID" lists; MP/Text.cpp),
// MP::Manager2::m69C. Names invented.

// inferred: 32 values (a struct: the row copy copies each array with its own loop)
struct MpRewardValues_unk {
    int m[32];
};
// inferred: row of the reward table (0x104 bytes; fn_8050652C): ids (0 ends the list) and their weights
struct MpRewardRow_unk {
    MpRewardRow_unk() { memset(this, 0, sizeof(*this)); }
    int mId;
    MpRewardValues_unk mIds;
    MpRewardValues_unk mWeights; // inferred: 10 when not positive
};

struct MpRewardTable_unk {
    atn::FixedArray_unk<MpRewardRow_unk, 32> mRows; // 0x0000
    atn::FixedArray_unk<int, 16> mPvp[6];           // 0x2084
    atn::FixedArray_unk<int, 16> mRaid[6];          // 0x221C
};

// inferred: MP/Text.cpp
extern "C" void fn_805061C8(MpRewardTable_unk* table, const char* data, int size); // inferred: reads the table
extern "C" MpRewardRow_unk* fn_8050652C(MpRewardTable_unk* table, int id);       // inferred: row by id
extern "C" int fn_8050655C(MpRewardTable_unk* table, unsigned int mode, int raid, int pvp); // inferred: item won

#endif
