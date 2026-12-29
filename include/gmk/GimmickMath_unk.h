#ifndef GMK_GIMMICKMATH_UNK_H
#define GMK_GIMMICKMATH_UNK_H

// inferred: matrix helpers of the gimmicks (file and names invented)
#include "math/Vec.h"

#ifndef __MAX_unk
#define __MAX_unk(a, b) ((a) > (b) ? (a) : (b))
#endif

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
    return __MAX_unk(s.x, __MAX_unk(s.y, s.z));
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

#endif
