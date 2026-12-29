#ifndef GAME_COCOONHELPERS_UNK_H
#define GAME_COCOONHELPERS_UNK_H

#include "macros.h"
#include "atn/RenderSetting_unk.h"
#include "math/Vec.h"

// Helpers that the last cocoons and their arena share (names invented).

// inferred: time of the frame
static inline float FrameTime_unk() {
    return lbl_8087EFA8->m3A4;
}

// inferred: distance between two points
static inline float AimDistance_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return (a - b).Length_unk();
}

// inferred: speed lost by friction in `dt`
static inline atn::Vector3 Friction_unk(const atn::Vector3& v, float dt) {
    return atn::Vector3(v.x * MIN(1.0f, 0.19999999f * dt), v.y * MIN(1.0f, 0.19999999f * dt),
                        v.z * MIN(1.0f, 0.19999999f * dt));
}

#endif
