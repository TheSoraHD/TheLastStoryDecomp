#ifndef GAME_CHARAFLAGS_UNK_H
#define GAME_CHARAFLAGS_UNK_H

#include "game/CharaTask.h"

// Flags of a character as an int: the original reloads the flag word (names invented).

// inferred: mFlag25
static inline unsigned int IsFlag25_unk(const CharaTask* chara) {
    return chara->mFlag25;
}

// inferred: mFlag31, on a ledge or hiding
static inline int IsFlag31_unk(const CharaTask* chara) {
    return chara->mFlag31;
}

#endif
