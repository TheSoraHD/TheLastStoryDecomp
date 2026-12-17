#ifndef GAME_BATTLECALC_UNK_H
#define GAME_BATTLECALC_UNK_H

#include "math/Vec.h"

class CharaTask;
struct HitInfo_unk;

// inferred: layout from the stores of fn_800E2A24 only; field meanings unknown
// (BattleTask keeps one at 0x38A5C, filled by BattleTask::fn_800FDE60)
struct BattleCalcParam_unk;
// inferred: resets the block (game/BattleCalc_unk.cpp)

// inferred: damage of the hit: the fields of DamageResult_unk (BattleTask passes it as one to fn_80108C10), without its
// constructor so that the units that include this header keep their @N labels; name invented
struct BattleCalcResult_unk {
    int mType;
    int mDamage;
    int m08;
    int m0C;
    int m10;
    int m14;
    int m18;
    unsigned int mFlag31 : 1;
    unsigned int mFlag30 : 1;
    unsigned int mFlag29 : 1;
    unsigned int mFlag28 : 1;
    unsigned int mFlags27_0 : 28;
};

struct BattleCalcParam_unk {
    void fn_800E2A24();
    // inferred: inlined in the constructor of BattleTask (0x800F1430)
    BattleCalcParam_unk() {
        mResult.mType = 0;
        mResult.mDamage = 0;
        mResult.m08 = 0;
        mResult.m0C = 0;
        mResult.m10 = 0;
        mResult.m14 = -1;
        mResult.mFlag31 = 0;
        mResult.mFlag30 = 0;
        mResult.mFlag29 = 0;
        mResult.mFlag28 = 0;
        mResult.m18 = -1;
        fn_800E2A24();
    }
    CharaTask* m00;   // inferred: attacker (read as HitMsg_unk::mAttacker by CharaTask::vf3C)
    CharaTask* m04;   // inferred: character
    HitInfo_unk* m08; // inferred: bullet data
    unsigned int m0C; // inferred: flags
    atn::Vector3 m10;
    atn::Vector3 m1C;
    atn::Vector3 m28;
    int m34;
    int m38;
    int m3C;
    int m40;
    int m44;
    int m48;
    int m4C;
    int m50;
    int m54;
    int m58;
    float m5C;
    float m60;
    BattleCalcResult_unk mResult; // 0x64: inferred: damage of the hit (shown by BattleTask::fn_80108C10)
    int m84;
    int m88;
    int m8C;
    int m90;
    int m94;
};

#endif
