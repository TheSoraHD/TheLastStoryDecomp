#ifndef GAME_CHARAFLAGS_UNK_H
#define GAME_CHARAFLAGS_UNK_H

#include "game/CharaTask.h"

// Members of a character through accessors, with the flags as an int: the original reloads the flag word (names
// invented).

// inferred: mFlag25
static inline unsigned int IsFlag25_unk(const CharaTask* chara) {
    return chara->mFlag25;
}

// inferred: mFlag31, on a ledge or hiding
static inline int IsFlag31_unk(const CharaTask* chara) {
    return chara->mFlag31;
}

// inferred: position of a character by reference
static inline const atn::Vector3& PosOf_unk(const CharaTask* chara) {
    return chara->mPos;
}

#endif
