#ifndef CHR_CONTROLMATH_UNK_H
#define CHR_CONTROLMATH_UNK_H

// inferred: vector helpers of the character controls (file and names invented)
#include "math/Vec.h"

// inferred: a x b by value
static inline atn::Vector3 Cross_unk(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 r;
    PSVECCrossProduct(&a, &b, &r);
    return r;
}
// inferred: -v by value
static inline atn::Vector3 Neg_unk(const atn::Vector3& v) {
    return atn::Vector3(-v.x, -v.y, -v.z);
}
// inferred: facing direction of the rotation `rot`
static inline atn::Vector3 FrontDir_unk(const atn::Vector3& rot) {
    atn::Vector3 v(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 mtx;
    mtx.SetRotationY_unk(rot.y);
    PSMTXMultVec(mtx.m, &v, &v);
    return v;
}

#endif
