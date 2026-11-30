#ifndef GAME_SCENEGROUP_UNK_H
#define GAME_SCENEGROUP_UNK_H

class CharaTask;

namespace gs {

// inferred: group of characters of the scene built from the groups of the file (0x90 bytes; GameScene::m148
// party groups, m150 enemy groups): the data of a team (TeamAI_unk::m218, given to TeamAI_unk::fn_805AE26C);
// names invented
struct SceneGroup_unk {
    int mType;              // inferred: 3 party, 2 enemies
    int mId;                // inferred: group id (shown as "GroupID" by AIManager::vf14)
    unsigned int mAIType;   // 0x08: inferred: AI type of the team (m98 of the group of the file)
    CharaTask* mCharas[32]; // 0x0C: inferred: members (null: none)
    CharaTask* mLeader;     // 0x8C
};

} // namespace gs

#endif
