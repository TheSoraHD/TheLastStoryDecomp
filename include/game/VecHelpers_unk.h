#ifndef GAME_VECHELPERS_UNK_H
#define GAME_VECHELPERS_UNK_H

#include "atn/ColliBase.h"
#include "math/Vec.h"

// Small vector and matrix steps that the units of the enemies repeat (names invented). Static, so that the units that
// do not use one of them emit nothing.

// inferred: position of a node matrix (Model::GetNodeMtx_unk)
static inline atn::Vector3 GetNodePos_unk(MtxPtr m) {
    return atn::Vector3(m[0][3], m[1][3], m[2][3]);
}

// inferred: the opposite vector
static inline atn::Vector3 Neg_unk(const atn::Vector3& v) {
    return atn::Vector3(-v.x, -v.y, -v.z);
}

// inferred: from `a` to `b` by `t`
static inline atn::Vector3 LerpTo_unk(const atn::Vector3& a, const atn::Vector3& b, float t) {
    return (b - a) * t + a;
}

// inferred: squared length, distance and squared distance
static inline float LengthSq_unk(const atn::Vector3& v) {
    return PSVECSquareMag(&v);
}
static inline float DistSq_unk(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 d = a - b;
    return PSVECSquareMag(&d);
}
static inline float Distance_unk(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 d = a - b;
    return PSVECMag(&d);
}

// inferred: segment and radius of a capsule
static inline void SetCapsule_unk(atn::ColliCapsule& c, const atn::Vector3& a, const atn::Vector3& b, float r) {
    c.m3C = a;
    c.m48 = b;
    c.m54 = r;
}

// inferred: direction of the yaw `angle`, or of the rotation `rot`
static inline atn::Vector3 FrontDir_unk(const float& angle) {
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 m;
    m.SetRotationY_unk(angle);
    PSMTXMultVec(m.m, &front, &front);
    return front;
}
static inline atn::Vector3 FrontDir_unk(const atn::Vector3& rot) {
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 m;
    m.SetRotationY_unk(rot.y);
    PSMTXMultVec(m.m, &front, &front);
    return front;
}
// codegen: the same with a plain Mtx (one inline level less)
static inline atn::Vector3 FrontDirM_unk(const float& angle) {
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    Mtx m;
    PSMTXRotRad(m, 'y', angle);
    PSMTXMultVec(m, &front, &front);
    return front;
}
static inline atn::Vector3 FrontDirM_unk(const atn::Vector3& rot) {
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    Mtx m;
    PSMTXRotRad(m, 'y', rot.y);
    PSMTXMultVec(m, &front, &front);
    return front;
}

// inferred: rotation matrix of the angles of `rot`, z, y and x
static inline atn::Matrix3x4& SetRotZYX_unk(atn::Matrix3x4& m, const atn::Vector3& rot) {
    m.SetIdentity();
    if (rot.z != 0.0f) {
        Mtx t;
        Mtx r;
        PSMTXRotRad(r, 'z', rot.z);
        PSMTXConcat(m.m, r, t);
        __MtxCopy(m.m, t);
    }
    if (rot.y != 0.0f) {
        Mtx t;
        Mtx r;
        PSMTXRotRad(r, 'y', rot.y);
        PSMTXConcat(m.m, r, t);
        __MtxCopy(m.m, t);
    }
    if (rot.x != 0.0f) {
        Mtx t;
        Mtx r;
        PSMTXRotRad(r, 'x', rot.x);
        PSMTXConcat(m.m, r, t);
        __MtxCopy(m.m, t);
    }
    return m;
}

// inferred: vector rotated by a matrix (by value; name invented)
static inline atn::Vector3 RotY_unk(Mtx m, const atn::Vector3& v) {
    atn::Vector3 r(v);
    PSMTXMultVec(m, &r, &r);
    return r;
}

#endif
