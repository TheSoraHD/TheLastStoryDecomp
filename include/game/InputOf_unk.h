#ifndef GAME_INPUTOF_UNK_H
#define GAME_INPUTOF_UNK_H

// inferred: input of the settings (weak copy 0x80116BAC), inline in its users (file name invented)
#include "game/GameConfig_unk.h"
#include "game/Input_unk.h"

// inferred: weak copy 0x80116BAC
inline Input_unk* GameConfig_unk::fn_80116BAC() {
    return &mInput;
}

#endif
