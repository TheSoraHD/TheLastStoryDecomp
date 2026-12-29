#ifndef GAME_MTXHELPERS_UNK_H
#define GAME_MTXHELPERS_UNK_H

#include "atn/Helpers_unk.h"
#include "math/Vec.h"
#include "sdk/mtx.h"

// Small matrix and vector steps that the units of the game repeat (names invented). Static, so that the units that do
// not use one of them emit nothing. The ones that the engine repeats too are in atn/Helpers_unk.h.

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

// inferred: matrix of a yaw
static inline atn::Matrix3x4 RotationY_unk(float angle) {
    atn::Matrix3x4 m;
    PSMTXRotRad(m.m, 'y', angle);
    return m;
}

// inferred: scales a matrix, and turns a vector by a yaw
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
