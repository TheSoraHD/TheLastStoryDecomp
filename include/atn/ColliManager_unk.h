#ifndef ATN_COLLIMANAGER_UNK_H
#define ATN_COLLIMANAGER_UNK_H

#include "atn/ColliBase.h"

// inferred: collision world of the game (lbl_8087EE98); only the members the game reads directly are known:
// the results of the last queries (gmk/Lemon, game/EnemyFieldMagician) and the single player flag set by
// game/GameTask. The queries are the extern "C" functions fn_8004xxxx. Name invented.
struct ColliManager_unk {
    unsigned char m0000[0x4008];
    atn::ColliResult_unk mResults[0x100]; // 0x4008
    unsigned char m9008[0x9034 - 0x9008];
    int m9034; // inferred: single player
};

extern "C" ColliManager_unk* lbl_8087EE98;

#endif
