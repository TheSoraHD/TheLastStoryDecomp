#ifndef EVENT_PATHSPLINEPOS_UNK_H
#define EVENT_PATHSPLINEPOS_UNK_H

// inferred: the points of an Event::PathSpline_unk (file name invented), apart from the builder of
// Event/PathSplineInl_unk.h: game/Em403WarLion.cpp instantiates the vectors of the builder in its own order
#include "Event/PathSpline.h"

namespace Event {

// inferred: point of segment `i` at `u` in [0, 1]
inline atn::Vector3 PathSpline_unk::Segment_unk(int i, float u) const {
    if (i < 0) {
        return mStart;
    }
    if (i >= mNumSegments - 1) {
        return mEnd;
    }
    if (mNumSegments < 2) {
        return lbl_807C7030;
    }
    atn::Vector3 r;
    r.x = mX[i].Eval_unk(u);
    r.y = mY[i].Eval_unk(u);
    r.z = mZ[i].Eval_unk(u);
    return r;
}

// inferred: point at `t` in [0, 1] of the whole path (inlined in the
// weak copy 0x8055202C, Actor::GetPathPos_unk)
inline atn::Vector3 PathSpline_unk::GetPos_unk(float t) const {
    if (t <= 0.0f) {
        return mStart;
    }
    if (t >= 1.0f) {
        return mEnd;
    }
    t = mLength * t;
    for (int i = 0; i < mNumSegments - 1; i++) {
        float len = mLengths[i];
        if (t <= len) {
            return Segment_unk(i, t == 0.0f ? 0.0f : t / len);
        }
        t -= len;
    }
    return mStart;
}

} // namespace Event

#endif
