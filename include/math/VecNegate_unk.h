#ifndef MATH_VECNEGATE_UNK_H
#define MATH_VECNEGATE_UNK_H

// inferred: -v (weak copy 0x8013C3B4 of game/CharaTask), inline in its users (file name invented)
#include "math/Vec.h"

// codegen: inline in the original (weak copy 0x8013C3B4, defined out of line in game/CharaTask.cpp)
inline atn::Vector3 atn::Vector3::operator-() const {
    return atn::Vector3(-x, -y, -z);
}

#endif
