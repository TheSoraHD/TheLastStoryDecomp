#ifndef ATN_MOTIONBUFFER_H
#define ATN_MOTIONBUFFER_H

#include "math/Vec.h"

namespace atn {

// inferred: node pose passed to the node callback of atn::Model (name from the RTTI of CharaFaceControl):
// flags, translation, rotation and scale
struct MotionBuffer {
    unsigned int m00;   // inferred: flags of the parts set (1 position, 2 rotation, 4 scale)
    Vector3 mPos;       // 0x04
    Quaternion_unk m10; // inferred: rotation
    Vector3 mScale;     // 0x20
};

} // namespace atn

#endif
