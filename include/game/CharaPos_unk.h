#ifndef GAME_CHARAPOS_UNK_H
#define GAME_CHARAPOS_UNK_H

// inferred: position of a character (weak copy 0x8013C38C of game/CharaTask), inline in its users (file name invented)
#include "game/CharaTask.h"

inline atn::Vector3* CharaTask::fn_8013C38C() {
    return &mPos;
}

#endif
