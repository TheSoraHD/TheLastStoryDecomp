#ifndef ATN_D2APOINT_UNK_H
#define ATN_D2APOINT_UNK_H

#include "math/Vec.h"

// inferred: 2D point of a d2anime pane (names invented, as in CampSaveLoad.cpp)
struct D2APoint_unk {
    D2APoint_unk() {}
    float x;
    float y;
    float mScaleX;
    float mScaleY;
    float m10;
};

#endif
