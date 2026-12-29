#ifndef GAME_CHARALISTENERS_UNK_H
#define GAME_CHARALISTENERS_UNK_H

// inferred: listeners of the characters, inlined in their users (file name invented)
#include "game/CharaTask.h"

// inferred: the list (weak copy 0x8014F8F4 in game/CharaTask.cpp, which has the local static)
inline CharaListeners_unk* fn_8014F8F4() {
    static CharaListeners_unk sListeners;
    return &sListeners;
}
// inferred: inlined copy of CharaListeners_unk::fn_8014F860 (name invented)
static inline void NotifyListeners_unk(CharaListeners_unk* listeners, int id, void* chara, void* arg) {
    if (listeners->mEnabled != 0) {
        for (int i = 0; i < (int)listeners->mList.size(); i++) {
            CharaListener_unk& listener = listeners->mList[i];
            if (listener.mId == -1 || id == listener.mId) {
                listener.mFunc(id, (CharaTask*)chara, arg);
            }
        }
    }
}

#endif
