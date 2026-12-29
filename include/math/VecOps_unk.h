#ifndef MATH_VECOPS_UNK_H
#define MATH_VECOPS_UNK_H

// Small vector helpers that are not members of atn::Vector3 (names invented).

#include "math/Vec.h"
#include "sdk/mtx.h"

// inferred: scalar times vector (weak copy 0x803FAE8C)
inline atn::Vector3 operator*(float f, const atn::Vector3& v) {
    return atn::Vector3(v * f);
}

// Vector steps used by the engine (atn/Helpers_unk.h) and by the game (game/VecHelpers_unk.h); names invented.

// inferred: the opposite vector
static inline atn::Vector3 Neg_unk(const atn::Vector3& v) {
    return atn::Vector3(-v.x, -v.y, -v.z);
}

// inferred: cross product of two vectors
static inline atn::Vector3 Cross_unk(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 r;
    PSVECCrossProduct(&a, &b, &r);
    return r;
}

// inferred: distance of two points, and squared
static inline float Distance_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return (a - b).Length_unk();
}
static inline float DistSq_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return (a - b).LengthSq_unk();
}

#endif
