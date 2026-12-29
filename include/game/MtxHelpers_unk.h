#ifndef GAME_MTXHELPERS_UNK_H
#define GAME_MTXHELPERS_UNK_H

#include "math/Vec.h"
#include "sdk/mtx.h"

// Small matrix and vector steps that the units of the game repeat (names invented). Static, so that the units that do
// not use one of them emit nothing.

// inferred: dot product
static inline float Dot_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return PSVECDotProduct(&a, &b);
}

// inferred: largest component
static inline float Max3_unk(const atn::Vector3& v) {
    float yz = v.y > v.z ? v.y : v.z;
    return v.x > yz ? v.x : (v.y > v.z ? v.y : v.z);
}

// inferred: length of a column of a matrix (the scale along that axis)
static inline float ColumnLength_unk(const atn::Matrix3x4& m, int i) {
    atn::Vector3 v(m.m[0][i], m.m[1][i], m.m[2][i]);
    return v.Length_unk();
}

// inferred: matrix of a yaw, of a scale, and product of two matrices
static inline atn::Matrix3x4 RotationY_unk(float angle) {
    atn::Matrix3x4 m;
    PSMTXRotRad(m.m, 'y', angle);
    return m;
}
static inline atn::Matrix3x4 ScaleMtx_unk(const atn::Vector3& v) {
    atn::Matrix3x4 m;
    PSMTXScale(m.m, v.x, v.y, v.z);
    return m;
}
static inline atn::Matrix3x4 MulMtx_unk(const atn::Matrix3x4& a, const atn::Matrix3x4& b) {
    atn::Matrix3x4 m;
    PSMTXConcat(a.m, b.m, m.m);
    return m;
}

// inferred: turns a matrix around one of its axes, scales it, and turns a vector by a yaw
static inline void Rotate_unk(atn::Matrix3x4& mtx, char axis, float rad) {
    Mtx r;
    Mtx t;
    PSMTXRotRad(r, axis, rad);
    PSMTXConcat(mtx.m, r, t);
    __MtxCopy(mtx.m, t);
}
static inline void Scale_unk(atn::Matrix3x4& mtx, const atn::Vector3& s) {
    atn::Matrix3x4 t;
    atn::Matrix3x4 m;
    PSMTXScale(m.m, s.x, s.y, s.z);
    PSMTXConcat(mtx.m, m.m, t.m);
    mtx = t;
}
static inline void RotateY_unk(atn::Vector3& v, float angle) {
    Mtx m;
    PSMTXRotRad(m, 'y', angle);
    PSMTXMultVec(m, &v, &v);
}

// inferred: sets a vector, scales it by component, and turns it by a matrix
static inline void Vec3Set_unk(atn::Vector3& v, float x, float y, float z) {
    v.x = x;
    v.y = y;
    v.z = z;
}
static inline void ScaleVec_unk(atn::Vector3& v, const atn::Vector3& s) {
    v.x *= s.x;
    v.y *= s.y;
    v.z *= s.z;
}
static inline void TurnVec_unk(atn::Vector3& v, const atn::Matrix3x4& m) {
    PSMTXMultVec(m.m, &v, &v);
}

// inferred: channel of a colour, 0.0f to 1.0f, as a byte
static inline unsigned int ColorByte_unk(float f) {
    return f >= 1.0f ? 255 : (f <= 0.0f ? 0 : (unsigned int)(255.0f * f + 0.5f));
}

#endif
