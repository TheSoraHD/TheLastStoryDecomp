#ifndef ATN_COLLILINE_UNK_H
#define ATN_COLLILINE_UNK_H

#include "math/Vec.h"

// inferred: infinite line (a point and a unit direction) of the collision tests (atn/ColliTest_unk.cpp;
// in the xz plane for fn_80050900/fn_80050C38 of atn/ColliBaseFunc_unk.cpp); name invented
struct ColliLine_unk {
    atn::Vector3 mPos;
    atn::Vector3 mDir;
};

#endif
