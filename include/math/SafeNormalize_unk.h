#ifndef MATH_SAFENORMALIZE_UNK_H
#define MATH_SAFENORMALIZE_UNK_H

#include "math/Vec.h"

// inferred: normalizes unless the vector is (almost) zero; name invented
static inline void SafeNormalize_unk(atn::Vector3* v) {
    if ((float)__fabs(PSVECSquareMag(v)) < 1.1920929e-7f) {
        return;
    }
    PSVECNormalize(v, v);
}

#endif
