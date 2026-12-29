#ifndef GAME_VECHELPERS_UNK_H
#define GAME_VECHELPERS_UNK_H

#include "atn/ColliBase.h"
#include "math/SafeNormalize_unk.h"
#include "math/Vec.h"
#include <math.h>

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
    c.mCapsule.mStart = a;
    c.mCapsule.mEnd = b;
    c.mCapsule.mRadius = r;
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

// inferred: turns `m` around its axes, z, y and x, or y, x and z
static inline void RotateAxes_unk(atn::Matrix3x4& m, const atn::Vector3& rot) {
    if (0.0f != rot.z) {
        atn::Matrix3x4::RotateAxis_unk(m, 'z', rot.z);
    }
    if (0.0f != rot.y) {
        atn::Matrix3x4::RotateAxis_unk(m, 'y', rot.y);
    }
    if (0.0f != rot.x) {
        atn::Matrix3x4::RotateAxis_unk(m, 'x', rot.x);
    }
}
static inline void RotateAxesYXZ_unk(atn::Matrix3x4& m, const atn::Vector3& r) {
    if (r.y != 0.0f) {
        atn::Matrix3x4::RotateAxis_unk(m, 'y', r.y);
    }
    if (r.x != 0.0f) {
        atn::Matrix3x4::RotateAxis_unk(m, 'x', r.x);
    }
    if (r.z != 0.0f) {
        atn::Matrix3x4::RotateAxis_unk(m, 'z', r.z);
    }
}

// inferred: angle in degrees between -180 and 180, and the difference of two angles in radians as one
static inline float WrapDeg_unk(float deg) {
    float d = fmod(deg, 360.0);
    if (d > 180.0f) {
        d -= 360.0f;
    }
    if (d < -180.0f) {
        d += 360.0f;
    }
    return d;
}
static inline float AngleDiffDeg_unk(float a, float b) {
    float d = fmod(57.295776f * (a - b), 360.0);
    if (d > 180.0f) {
        d -= 360.0f;
    }
    if (d < -180.0f) {
        d += 360.0f;
    }
    return d;
}

// inferred: from the angle `from` to `to` by `t`, along the shorter way
static inline float LerpAngle_unk(float to, float from, float t) {
    float d = to - from;
    if (d > 3.1415927f) {
        return t * (d - 6.2831855f) + from;
    } else if (d < -3.1415927f) {
        return t * (6.2831855f + d) + from;
    }
    return t * d + from;
}

// inferred: from `a` to `b` by `t`
static inline float LerpF_unk(const float& a, const float& b, float t) {
    return (b - a) * t + a;
}

// inferred: turns `v` around one axis
static inline void RotateVec_unk(atn::Vector3& v, char axis, float angle) {
    Mtx m;
    PSMTXRotRad(m, axis, angle);
    PSMTXMultVec(m, &v, &v);
}

// inferred: cross product of two vectors
static inline atn::Vector3 Cross_unk(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 r;
    PSVECCrossProduct(&a, &b, &r);
    return r;
}

// inferred: rotation matrix of the angles of `rot`, y, x and z
static inline atn::Matrix3x4& MakeRotYXZ_unk(atn::Matrix3x4& rot, const atn::Vector3& r) {
    rot.SetIdentity();
    RotateAxesYXZ_unk(rot, r);
    return rot;
}

// inferred: rotation matrix of the angles of `rot`, y, x and z
static inline atn::Matrix3x4& SetRotYXZ_unk(atn::Matrix3x4& m, const atn::Vector3& rot) {
    m.SetIdentity();
    if (0.0f != rot.y) {
        atn::Matrix3x4::RotateAxis_unk(m, 'y', rot.y);
    }
    if (0.0f != rot.x) {
        atn::Matrix3x4::RotateAxis_unk(m, 'x', rot.x);
    }
    if (0.0f != rot.z) {
        atn::Matrix3x4::RotateAxis_unk(m, 'z', rot.z);
    }
    return m;
}

// codegen: `m` turned by the angles of `r`, y, x and z (one more inline level: stack order)
static inline void TurnMtxYXZ_unk(atn::Matrix3x4& m, const atn::Vector3& r) {
    Mtx t;
    atn::Matrix3x4 rot;
    PSMTXConcat(m.m, MakeRotYXZ_unk(rot, r).m, t);
    __MtxCopy(m.m, t);
}

#endif
