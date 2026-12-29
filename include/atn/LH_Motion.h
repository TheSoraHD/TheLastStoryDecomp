#ifndef ATN_LH_MOTION_H
#define ATN_LH_MOTION_H

#include "atn/LoadHandle.h"
#include "math/Vec.h"

struct MotionPose_unk;
struct MotionNode_unk;

struct MotionData_unk; // atn/MotionData_unk.h

namespace atn {

// codegen: no destructor declared (the implicit one is emitted first at 0x80097128). Two members
// are compiled out of line in another file (0x800A03E4-0x800A0448); objects are built through
// MotionSlot_unk (0x800A03A0).
class LH_Motion : public LoadHandle {
public:
    int fn_800A04A0(MotionPose_unk*, const char*, short*, float);
    int fn_800A0548(MotionPose_unk*, unsigned int, short*, float);
    int fn_800A05AC(unsigned int, int) const;
    void fn_800A05FC(MotionPose_unk*, int, short*, float);
    void fn_800A0610(MotionPose_unk*, const MotionNode_unk*, const short*, float);
    float fn_800A08D4();
    LH_Motion();                         // inferred: inline in atn/Motion_unk.cpp (see MotionSlot_unk)
    virtual void vf0C(const char* path); // 0x80476664

    void fn_800A03E4(const char* path); // inferred: releases m08 and starts loading `path`
    int fn_800A0448();                  // inferred: nonzero while loading; fetches m08 when done
    MotionData_unk* fn_80476884();                // inferred: returns the loaded motion
    int fn_804768B4();                  // inferred: LoadMotion::m5C (motion name id)
    int fn_804768D0();                  // inferred: LoadMotion::m60

    MotionData_unk* m08; // inferred: loaded motion (from fn_80476884)
};

} // namespace atn

// inferred: node pose filled by fn_800A04A0 from a motion (0x2C bytes); constructor 0x800A08E0
struct MotionPose_unk {
    MotionPose_unk(); // 0x800A08E0
    unsigned int m00; // inferred: flags of the parts set (1 position, 2 rotation, 4 scale)
    atn::Vector3 mPos; // 0x04
    atn::Quaternion_unk m10; // inferred: rotation
    atn::Vector3 mScale; // 0x20
};

#endif
