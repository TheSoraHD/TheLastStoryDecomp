#ifndef NW4R_MATH_VEC3_GAME_H
#define NW4R_MATH_VEC3_GAME_H

#include "math/Vec.h"

// nw4r::math::VEC3 as used by the game area (libs/nw4r/include/nw4r/math/math_types.h)
namespace nw4r {
namespace math {
struct _VEC3 {
    float x, y, z;
};
struct VEC3 : public _VEC3 {
    VEC3() {}
    // inferred: the engine copies its atn::Vector3 member by member (lfs/stfs, atn/Sound3dEngine.cpp
    // fn_800CB1F4); name of the conversion invented
    VEC3& operator=(const atn::Vector3& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
};
} // namespace math
} // namespace nw4r

#endif
