#ifndef GAME_GAMESCENEFIND_UNK_H
#define GAME_GAMESCENEFIND_UNK_H

#include "game/GameScene.h"

// Inline lookups of GameScene, outside the class so that the units that do not use them keep their
// numbering (an inline body in a header consumes @N in every unit that includes it).

// inferred: the loop in its own inline (0x800EC204: the counter goes before the element offset)
static inline gs::WarpPoint* FindWarp_unk(const atn::SimpleArray<gs::WarpPoint>& a, int id) {
    for (unsigned int i = 0; i < (unsigned int)a.mSize; i++) {
        if (id == a.mData[i].mId) {
            return &a.mData[i];
        }
    }
    return 0;
}

// inferred: weak copy 0x800EC204 (game/BattleCharaTask), formerly RouteTable_unk::FindPlace_unk
inline gs::WarpPoint* GameScene::FindPlace_unk(int id) {
    return FindWarp_unk(m78, id);
}

// inferred: hide point `link` (1-based), formerly RouteTable_unk::GetLink_unk
inline gs::HidePoint* GameScene::GetLink_unk(int link) { return &mAC.mData[link - 1]; }

#endif
