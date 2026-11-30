#ifndef ATN_MOTIONBUFFER_H
#define ATN_MOTIONBUFFER_H

#include "math/Vec.h"

namespace atn {

// inferred: node pose passed to the node callback of atn::Model (name from the RTTI of CharaFaceControl):
// node hash, translation, rotation and scale (as atn::Model::Node_unk)
struct MotionBuffer {
    unsigned int m00;
    Vector3 m04;
    Quaternion_unk m10;
    Vector3 m20;
};

} // namespace atn

#endif
