#ifndef GAME_BURSTHELPERS_UNK_H
#define GAME_BURSTHELPERS_UNK_H

#include "game/CharaTask.h"
#include "game/VecHelpers_unk.h"

// Helpers of the burst of homing bullets of Em201ZanGurgFinal and EnemyQuarkSecond (names invented).

// codegen: the character can be targeted, in three steps (registers of the original)
static inline bool IsBurstTarget_unk(CharaTask* c) {
    bool free;
    bool active;
    bool r;
    unsigned int flags;
    r = false;
    active = false;
    free = false;
    flags = c->mFlags;
    if ((flags & 4) != 4 && (flags & 1) != 1) {
        free = true;
    }
    if (free && !c->mStatus.IsState_unk(0x20)) {
        active = true;
    }
    if (active) {
        bool grappled = false;
        if (c->m55C == 6 && c->m560 == 28) {
            grappled = true;
        }
        if (!grappled) {
            r = true;
        }
    }
    return r;
}

// inferred: `n`, or `min` when it is less
static inline unsigned int AtLeast_unk(unsigned int n, unsigned int least) {
    if (n < least) {
        n = least;
    }
    return n;
}

// codegen: direction of a bullet; the matrix is returned by reference (addresses kept in registers)
static inline atn::Matrix3x4& BurstRotation_unk(atn::Matrix3x4& m, float rad) {
    PSMTXRotRad(m.m, 'y', rad);
    return m;
}
static inline void SetBurstDir_unk(atn::Vector3& dir, const atn::Matrix3x4& m, const atn::Vector3& rot) {
    dir = FrontDir_unk(rot);
    PSMTXMultVec(m.m, &dir, &dir);
}

#endif
