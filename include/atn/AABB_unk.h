#ifndef ATN_AABB_UNK_H
#define ATN_AABB_UNK_H

#include "math/Vec.h"

namespace atn {

// inferred: axis aligned box (min, max); the box utilities are in atn/Geometry_unk.cpp and the
// box tests of the collision shapes in atn/ColliTest_unk.cpp
struct AABB_unk {
    void fn_8006FEBC(const atn::AABB_unk*);
    void fn_800704DC(const atn::AABB_unk*);

    AABB_unk() {}
    AABB_unk(const Vector3& min, const Vector3& max) : mMin(min), mMax(max) {}
    int fn_8006FAB0(float*, const atn::Vector3*, const atn::Vector3*) const;
    float fn_8006FDD8() const;
    void fn_8006FE08(unsigned int) const;
    int fn_800709F4(const atn::Vector3*) const;
    int fn_80070A70(const atn::AABB_unk*) const;
    atn::AABB_unk fn_80070B60(float) const;
    AABB_unk Merge_unk(const AABB_unk& o) const; // 0x80070C98: union of both boxes
    // inferred: name invented
    Vector3 GetCenter_unk() const { return mMin + (mMax - mMin) * 0.5f; }
    Vector3 mMin;
    Vector3 mMax;
};

} // namespace atn

#endif
