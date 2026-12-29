#ifndef CHR_CONTROLMATH_UNK_H
#define CHR_CONTROLMATH_UNK_H

// inferred: vector helpers of the character controls (file and names invented)
#include "game/VecHelpers_unk.h"

// inferred: a x b by value
static inline atn::Vector3 Cross_unk(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 r;
    PSVECCrossProduct(&a, &b, &r);
    return r;
}

#endif
