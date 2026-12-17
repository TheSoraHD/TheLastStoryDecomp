#ifndef GAME_BATTLECALC_UNK_H
#define GAME_BATTLECALC_UNK_H

#include "math/Vec.h"
#include "game/DamageResult_unk.h"

class CharaTask;
struct HitInfo_unk;

// inferred: layout from the stores of fn_800E2A24 only; field meanings unknown
// (BattleTask keeps one at 0x38A5C, filled by BattleTask::fn_800FDE60)
struct BattleCalcParam_unk;
// inferred: resets the block (game/BattleCalc_unk.cpp)

struct BattleCalcParam_unk {
    void fn_800E2A24();
    // inferred: inlined in the constructor of BattleTask (0x800F1430)
    BattleCalcParam_unk() {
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
    DamageResult_unk mResult; // 0x64: inferred: damage of the hit (shown by BattleTask::fn_80108C10)
    int m84;
    int m88;
    int m8C;
    int m90;
    int m94;
};

#endif
