#ifndef CHR_CONTROLREFLECTLASER_H
#define CHR_CONTROLREFLECTLASER_H

#include "chr/ControlBase.h"

namespace chr {

// inferred: the player reflects a laser with the shield (state 6, 0x8C; chr/ControlStickByQuark.cpp; Em316LaserSphere ends it with mDone)
class ControlReflectLaser : public ControlBase {
public:
    void fn_80319998() { mDone = 1; } // inferred: weak copy 0x80319998
    virtual ~ControlReflectLaser();
    virtual int vf0C();

    atn::Vector3 mDir;     // 0x08: inferred: direction of the reflected laser
    atn::Matrix3x4 mMtx;   // 0x14: inferred: matrix of the laser effect
    unsigned char m44[4];
    float mLength;         // 0x48
    int mDone;             // 0x4C
};

} // namespace chr

#endif
