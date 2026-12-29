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
    MpRewardRow_unk() {}
    void Clear_unk() { memset(this, 0, sizeof(*this)); }
    int GetId_unk(int k) const { return mIds.m[k]; }
    int mId;
    MpRewardValues_unk mIds;
    MpRewardValues_unk mWeights; // inferred: 10 when not positive
};

struct MpRewardRows_unk : public atn::FixedArray_unk<MpRewardRow_unk, 32> {
    MpRewardRows_unk(); // inline, in atn/PacketPack.cpp
};

struct MpRewardTable_unk {
    MpRewardRows_unk mRows; // 0x0000
    void fn_805061C8(const char*, int);
    MpRewardRow_unk* fn_8050652C(int);
    int fn_8050655C(unsigned int, int, int);
    atn::FixedArray_unk<int, 16> mPvp[6];           // 0x2084
    atn::FixedArray_unk<int, 16> mRaid[6];          // 0x221C
};

// inferred: MP/Text.cpp

#endif
