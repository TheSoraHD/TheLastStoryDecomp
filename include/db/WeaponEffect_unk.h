#ifndef DB_WEAPONEFFECT_UNK_H
#define DB_WEAPONEFFECT_UNK_H

#include "gmk/SeTable.h"

// Table of db/WeaponParam_unk.cpp
// inferred: one row of /boot/weapon_effect.csv (0x20 bytes)
struct WeaponEffect_unk {
    WeaponEffect_unk() : mKind(-1), mId(0), mCond(0) {}
    ~WeaponEffect_unk();

    int mKind;
    int mId;
    int mCond; // 0x08: inferred: condition kind (game/Arms); rows without it are skipped
    int m0C;   // inferred: condition parameter
    atn::FixedString_unk<0x10> mName;
};

extern "C" WeaponEffect_unk* fn_802072AC(int, int); // inferred: effect of a weapon kind and id

#endif
