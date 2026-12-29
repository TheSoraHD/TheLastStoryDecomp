#ifndef ATN_COLLITEST_UNK_H
#define ATN_COLLITEST_UNK_H

#include "atn/ColliBase.h"

// inferred: tests of two shapes (atn/ColliTest_unk.cpp); not 0 when they touch
extern "C" {
int fn_80051A88(const atn::ColliSphereShape_unk* a, const atn::ColliSphereShape_unk* b);
int fn_80051B70(const atn::ColliCapsuleShape_unk* capsule, const atn::ColliSphereShape_unk* sphere); // the radius is not used
int fn_80051CD8(const atn::ColliSphereShape_unk* sphere, const atn::ColliBoxShape_unk* box);
int fn_8005454C(atn::ColliResult_unk* result, const atn::ColliCapsuleShape_unk* capsule, const atn::ColliBoxShape_unk* box);
}

#endif
