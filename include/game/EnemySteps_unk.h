#ifndef GAME_ENEMYSTEPS_UNK_H
#define GAME_ENEMYSTEPS_UNK_H

#include "game/BattleTask.h"
#include "game/CharaTask.h"

// Steps that the enemies repeat (names invented).

// inferred: leaves what the character was doing, before a state that nothing interrupts (death, a scene)
static inline void StopActions_unk(CharaTask* chara) {
    chara->vf48();
    chara->fn_80178A6C();
    chara->fn_8015495C(0, 1, 1, 1);
    chara->fn_8016DA4C();
}

// inferred: hides a task and leaves it stopped (codegen: by reference: the original reads the member again each time)
template <class T>
static inline void HideTask_unk(T* const& task) {
    if (task != 0) {
        task->fn_800D246C(0);
        task->mFlags |= 4;
    }
}

// inferred: the hit `msg` does no damage: how it is applied (m64), the knockback flag m90 and the reaction m84
static inline void NoDamage_unk(HitMsg_unk* msg, int apply, int knock, int reaction) {
    msg->mResult.mType = apply;
    msg->m90 = knock;
    msg->m84 = reaction;
    msg->m88 = msg->mData->mC4;
    msg->mResult.mDamage = 0;
}

// inferred: std::swap of two pointers
template <class T>
static inline void Swap_unk(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

// inferred: melee hit of `self` with the skill
static inline void SkillHit_unk(CharaTask* self, HitInfo_unk* skill, int id) {
    lbl_8087F048->fn_800F8C6C(0, 0, self, skill, id, 0.0f, 30, -1);
}

#endif
