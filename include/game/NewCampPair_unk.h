#ifndef GAME_NEWCAMPPAIR_UNK_H
#define GAME_NEWCAMPPAIR_UNK_H

class CharaTask;

// inferred: one party member of the camp (NewCampTask::m1224/m1268; the costume menus show them)
struct NewCampPair_unk {
    NewCampPair_unk() : mId(0), m04(0) {} // inferred: weak copy 0x8052AFF0 (sNullPair is built by __sinit)
    int mId;
    CharaTask* m04; // inferred: character of the member (PlayerManager::fn_8054A33C)
};

#endif
