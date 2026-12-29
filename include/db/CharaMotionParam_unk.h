#ifndef DB_CHARAMOTIONPARAM_UNK_H
#define DB_CHARAMOTIONPARAM_UNK_H

// inferred: rows of the "@move" section of /boot/chara_motion_param.csv (8 bytes)
struct CharaMoveParam_unk {
    unsigned int mHash;
    float mSpeed; // 0x04: inferred: distance covered by the motion (scaled by CharaTask::m514)
};

// inferred: rows of the "@attack" section (0x58 bytes): the hit windows of an attack motion
// (chr::ControlAttackBase::mTable)
struct CharaAttackParam_unk {
    unsigned int mHash;
    int mCount;        // 0x04
    float mStart[4];   // 0x08
    float mEnd[4];     // 0x18
    int m28[4];        // 0x28: returned by ControlAttackBase::vf34
    int m38[4];        // 0x38: inferred: ids from fn_802180A8, -1 for an empty field (vf38(0))
    int m48[4];        // 0x48: returned by vf38(1)
};

extern "C" CharaMoveParam_unk* fn_802096A8(const char*);   // inferred: move row of a motion name
extern "C" CharaAttackParam_unk* fn_802097C4(const char*); // inferred: attack row of a motion name

extern "C" void fn_80209300();

#endif
