#ifndef GAME_TARGETTEST_UNK_H
#define GAME_TARGETTEST_UNK_H

#include "game/CharaTask.h"

// Tests on a character as a target, of Em101ElderZesya and Em301LShade (names invented).
static inline bool HasBits_unk(const unsigned int& word, unsigned int bits) {
    return (word & bits) == bits;
}

// inferred: dead or removed
static inline int IsDown_unk(CharaTask* chara) {
    return chara->IsFlag_unk(4) || HasBits_unk(chara->mFlags, 1);
}

// inferred: held by an enemy
static inline int IsHeld_unk(CharaTask* chara) {
    return chara->m55C == 6 && chara->m560 == 28;
}

// inferred: can be targeted
static inline bool IsTarget_unk(CharaTask* chara) {
    return !IsDown_unk(chara) && (chara->mStatus.m0C & 0x20) != 0x20 && !IsHeld_unk(chara);
}

#endif
