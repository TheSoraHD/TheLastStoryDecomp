#ifndef GMK_GIMMICKMATH_UNK_H
#define GMK_GIMMICKMATH_UNK_H

// inferred: matrix helpers of the gimmicks (file and names invented)
#include <stdlib.h>
#include "macros.h"
#include "math/Vec.h"
#include "sdk/mtx.h"

// inferred: length of a column of a matrix
static inline float ColLen_unk(const atn::Matrix3x4& mtx, int i) {
    atn::Vector3 v(mtx.m[0][i], mtx.m[1][i], mtx.m[2][i]);
    return PSVECMag(&v);
}
// inferred: largest scale of the axes of a matrix
static inline float MaxScale_unk(const atn::Matrix3x4& mtx) {
    float sz = ColLen_unk(mtx, 2);
    float sy = ColLen_unk(mtx, 1);
    float sx = ColLen_unk(mtx, 0);
    atn::Vector3 s(sx, sy, sz);
    return MAX(s.x, MAX(s.y, s.z));
}
// inferred: rotation matrix z * y * x
static inline void __MakeRotation_unk(atn::Matrix3x4& m, const atn::Vector3& r) {
    m.SetIdentity();
    if (r.z != 0.0f) {
        Mtx t;
        Mtx a;
        PSMTXRotRad(a, 'z', r.z);
        PSMTXConcat(m.m, a, t);
        __MtxCopy(m.m, t);
    }
    if (r.y != 0.0f) {
        Mtx t;
        Mtx a;
        PSMTXRotRad(a, 'y', r.y);
        PSMTXConcat(m.m, a, t);
        __MtxCopy(m.m, t);
    }
    if (r.x != 0.0f) {
        Mtx t;
        Mtx a;
        PSMTXRotRad(a, 'x', r.x);
        PSMTXConcat(m.m, a, t);
        __MtxCopy(m.m, t);
    }
}

// inferred: sets the translation of a matrix
static inline void __SetTrans_unk(atn::Matrix3x4& m, const atn::Vector3& v) {
    m.m[0][3] = v.x;
    m.m[1][3] = v.y;
    m.m[2][3] = v.z;
}
// codegen: from its three components by value (order of the loads in Lemon, PigeonManager, ChickenManager, FlyObjManager, OnOff)
static inline void __SetTrans3_unk(atn::Matrix3x4& m, float x, float y, float z) {
    m.m[0][3] = x;
    m.m[1][3] = y;
    m.m[2][3] = z;
}
// inferred: angle in single precision
static inline float Atan2_unk(float y, float x) {
    return atan2(y, x);
}
// inferred: a - b with the first operand by value
static inline atn::Vector3 Sub_unk(atn::Vector3 a, const atn::Vector3& b) {
    return a - b;
}
static inline float Dist_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return (a - b).Length_unk();
}
static inline bool IsSame_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return a.x == b.x && a.y == b.y && a.z == b.z;
}
static inline float SqLength_unk(const atn::Vector3& v) {
    return PSVECSquareMag(&v);
}

// inferred: translation matrix by value (name invented)
static inline atn::Matrix3x4 TransMtx_unk(const atn::Vector3& v) {
    atn::Matrix3x4 m;
    PSMTXTrans(m.m, v.x, v.y, v.z);
    return m;
}

// inferred: random value in [0, 1] (name invented)
static inline float Rand_unk() {
    return rand() % 1001 / 1000.0f;
}

// inferred: turns a yaw to a side by up to `range` degrees (birds; names invented)
static inline void TurnSide_unk(atn::Vector3& rot, int side, int range) {
    if (side == 1) {
        float d = atn::DegToRad_unk(-1.0f * (float)(rand() % range));
        rot.y += d;
    } else {
        float d = atn::DegToRad_unk(rand() % range);
        rot.y += d;
    }
}

#endif
