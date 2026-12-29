#ifndef ATN_HELPERS_UNK_H
#define ATN_HELPERS_UNK_H

#include "atn/GXDecl.h"
#include "atn/Color.h"
#include "math/Color4f_unk.h"
#include "math/Vec.h"
#include "math/VecOps_unk.h"
#include "sdk/mtx.h"
#include <math.h>

// Small number, vector and matrix steps that the units of the engine repeat (names invented). Static, so that the
// units that do not use one of them emit nothing. The ones of the game are in game/VecHelpers_unk.h.

// inferred: sine and cosine of an angle in single precision
static inline float SinF_unk(float x) {
    return sin(x);
}
static inline float CosF_unk(float x) {
    return cos(x);
}

// inferred: larger and smaller of two values, and a value limited to [lo, hi]
template <class T>
static inline const T& Max_unk(const T& a, const T& b) {
    return a < b ? b : a;
}
template <class T>
static inline const T& Min_unk(const T& a, const T& b) {
    return b < a ? b : a;
}
static inline float ClampF_unk(const float& v, const float& lo, const float& hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

// codegen: the bounds go by reference (each one is read twice)
static inline int ClampI_unk(int v, const int& lo, const int& hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

// inferred: color channel (0 to 1) as a byte
static inline unsigned int ToU8_unk(const float& v) {
    return (v >= 1.0f) ? 255 : (v <= 0.0f) ? 0 : (unsigned int)(v * 255.0f + 0.5f);
}

// inferred: GX color of an ARGB word, of a color, and from its components
static inline GXColor ToGXColor_unk(unsigned int argb) {
    GXColor c;
    c.r = argb >> 16;
    c.g = argb >> 8;
    c.b = argb;
    c.a = argb >> 24;
    return c;
}
static inline GXColor ToGXColor_unk(const Color4f_unk& v) {
    GXColor c = {(unsigned char)(255.0f * v.r), (unsigned char)(255.0f * v.g), (unsigned char)(255.0f * v.b),
                 (unsigned char)(255.0f * v.a)};
    return c;
}
static inline GXColor ToGXColor_unk(const atn::Color& v) {
    GXColor c = {(unsigned char)(255.0f * v.r), (unsigned char)(255.0f * v.g), (unsigned char)(255.0f * v.b),
                 (unsigned char)(255.0f * v.a)};
    return c;
}
static inline GXColor ToGXColor_unk(const float* v) {
    GXColor c = {(unsigned char)(255.0f * v[0]), (unsigned char)(255.0f * v[1]), (unsigned char)(255.0f * v[2]),
                 (unsigned char)(255.0f * v[3])};
    return c;
}
static inline GXColor MakeGXColor_unk(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    GXColor c;
    c.r = r;
    c.g = g;
    c.b = b;
    c.a = a;
    return c;
}

// inferred: product of a vector by a number, and dot product of two vectors
static inline atn::Vector3 Scaled_unk(const atn::Vector3& v, float s) {
    return v * s;
}
static inline float Dot_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return PSVECDotProduct(&a, &b);
}

// inferred: the two points are the same
static inline bool IsSame_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// inferred: product of two matrices, and scale and translation matrices, by value
static inline atn::Matrix3x4 MulMtx_unk(const atn::Matrix3x4& a, const atn::Matrix3x4& b) {
    atn::Matrix3x4 r;
    PSMTXConcat(a.m, b.m, r.m);
    return r;
}
static inline atn::Matrix3x4 ScaleMtx_unk(const atn::Vector3& s) {
    atn::Matrix3x4 r;
    PSMTXScale(r.m, s.x, s.y, s.z);
    return r;
}
static inline atn::Matrix3x4 TransMtx_unk(const atn::Vector3& v) {
    atn::Matrix3x4 r;
    PSMTXTrans(r.m, v.x, v.y, v.z);
    return r;
}

// inferred: sets the translation or a row of a matrix
static inline void SetTrans_unk(atn::Matrix3x4& m, const atn::Vector3& v) {
    m.m[0][3] = v.x;
    m.m[1][3] = v.y;
    m.m[2][3] = v.z;
}
static inline void SetTrans_unk(atn::Matrix3x4& m, float x, float y, float z) {
    m.m[0][3] = x;
    m.m[1][3] = y;
    m.m[2][3] = z;
}
static inline void SetRow_unk(atn::Matrix3x4& m, int i, const atn::Vector3& v) {
    m.m[i][0] = v.x;
    m.m[i][1] = v.y;
    m.m[i][2] = v.z;
}

// inferred: m = m * rot(axis, rad)
static inline void Rotate_unk(atn::Matrix3x4& m, char axis, float rad) {
    Mtx r;
    Mtx t;
    PSMTXRotRad(r, axis, rad);
    PSMTXConcat(m.m, r, t);
    __MtxCopy(m.m, t);
}
// inferred: the same with a plain matrix, unless the angle is zero
static inline void RotateNonZero_unk(Mtx m, char axis, float rad) {
    if (rad != 0.0f) {
        Mtx a;
        Mtx t;
        PSMTXRotRad(a, axis, rad);
        PSMTXConcat(m, a, t);
        __MtxCopy(m, t);
    }
}

// inferred: comparison of two iterators taken by value
template <class A, class B>
static inline bool IterNe_unk(A a, B b) {
    return a.mNode != b.mNode;
}

#endif
