#ifndef GAME_CRABHELPERS_UNK_H
#define GAME_CRABHELPERS_UNK_H

#include "game/CharaStatus.h"
#include "game/GameConfig_unk.h"
#include "math/Vec.h"

// Helpers that the two crabs (Em308InvertCrab and Em308ParmCrab) share; names invented.
extern "C" double sqrt(double x);

// inferred: gravity of one frame
static inline float Gravity_unk(GameConfig_unk* s) {
    return -98.1f / (float)(s->m030 * s->m030);
}

// inferred: the status has one of the two fallen flags
static inline bool IsFallen_unk(const CharaStatus& status) {
    bool result = true;
    if ((status.m0C & 0x80000) != 0x80000 && (status.m0C & 0x1000000) != 0x1000000) {
        result = false;
    }
    return result;
}

// inferred: `v` divided by `t`
static inline atn::Vector3 Div_unk(const atn::Vector3& v, float t) {
    float s = 1.0f / t;
    return atn::Vector3(v.x * s, v.y * s, v.z * s);
}

// inferred: direction between two points
static inline atn::Vector3 CrabDir_unk(const atn::Vector3& from, const atn::Vector3& to) {
    atn::Vector3 dir = atn::Vector3(to - from);
    PSVECNormalize(&dir, &dir);
    return dir;
}

// inferred: length in the xz plane
static inline float CrabLengthXZ_unk(atn::Vector3 d) {
    return sqrt(d.x * d.x + d.z * d.z);
}

#endif
