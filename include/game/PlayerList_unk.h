#ifndef GAME_PLAYERLIST_UNK_H
#define GAME_PLAYERLIST_UNK_H

#include "game/PlayerManager.h"
#include "game/PlayerTask.h"

// inferred: next character of the player lists (PlayerTask::mNext); name invented
static inline CharaTask* NextChara_unk(CharaTask* chara) {
    return static_cast<PlayerTask*>(chara)->mNext;
}

// inferred: first player of the party (the leader); name invented
static inline PlayerTask* Leader_unk() { return lbl_8087F8A0->mHead; }

#endif
