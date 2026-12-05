// inferred file name (splits-auto): the only function resets a battle parameter block that
// BattleTask keeps at 0x3_8A5C (called before every attack/damage computation).
#include "game/BattleCalc_unk.h"

extern "C" atn::Vector3 lbl_807C7030; // inferred: zero vector

void BattleCalcParam_unk::fn_800E2A24() {
    this->m00 = 0;
    this->m04 = 0;
    this->m08 = 0;
    this->m0C = 0;
    this->m1C = lbl_807C7030;
    this->m28 = lbl_807C7030;
    this->m10 = lbl_807C7030;
    this->m34 = 0;
    this->m38 = 0;
    this->m3C = 3;
    this->m40 = -1;
    this->m44 = 4;
    this->m48 = 0;
    this->m4C = 1;
    this->m50 = 0;
    this->m54 = -1;
    this->m58 = -1;
    this->m5C = 1.0f;
    this->m60 = 1.0f;
    this->m64 = 0;
    this->m68 = 0;
    this->m6C = 0;
    this->m70 = 0;
    this->m74 = 0;
    this->m78 = -1;
    this->mFlag31 = 0;
    this->mFlag30 = 0;
    this->mFlag29 = 0;
    this->mFlag28 = 0;
    this->m7C = -1;
    this->m84 = 3;
    this->m88 = 2;
    this->m8C = 0;
    this->m90 = 0;
    this->m94 = 0;
}
