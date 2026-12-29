#ifndef ATN_D3ANIMEHELPERS_UNK_H
#define ATN_D3ANIMEHELPERS_UNK_H

#include "atn/Camera_unk.h"
#include "atn/DrawHelper.h"
#include "atn/Helpers_unk.h"
#include "atn/Sphere.h"

// inferred: steps that atn/D3Anime.cpp and atn/D3AnimeInstance.cpp share

// inferred: the sphere is out of the frustum (name invented)
static inline bool IsCulled_unk(Frustum_unk* frustum, const atn::Sphere& sphere) {
    return frustum->fn_8004FF58(&sphere) == 0;
}

namespace atn {

// inferred: matrix products by value (names invented)
inline Matrix3x4 operator*(const Matrix3x4& a, const Matrix3x4& b) {
    Matrix3x4 r;
    PSMTXConcat(a.m, b.m, r.m);
    return r;
}
inline Vector3 operator*(const Matrix3x4& m, const Vector3& v) {
    Vector3 r(v);
    PSMTXMultVec(m.m, &r, &r);
    return r;
}
// inferred: scale matrix from components (the vector temporary is built inside)
static inline Matrix3x4 MakeScale_unk(float x, float y, float z) {
    return ::ScaleMtx_unk(Vector3(x, y, z));
}
// codegen: m = m * trans(x, y, z); the translation is declared before the product (stack order)
static inline void Translate_unk(Matrix3x4& m, float x, float y, float z) {
    Matrix3x4 t = TransMtx_unk(Vector3(x, y, z));
    m = m * t;
}

// codegen: DrawHelper singleton accessor (weak copy fn_800F7250 in other units; read through it the
// pointer is reloaded in the registers of the original)
static inline DrawHelper* GetDrawHelper_unk() {
    return lbl_8087EEB0;
}

} // namespace atn

#endif
