#ifndef EVENT_PATHSPLINEINL_UNK_H
#define EVENT_PATHSPLINEINL_UNK_H

// inferred: inline members of Event::PathSpline_unk for the units that build or read a spline (file name invented)
#include "Event/PathSplinePos_unk.h"

// inferred: helpers of the spline compiled in another file (weak copies, C names as in game/Em403WarLion.cpp)
extern "C" void fn_8032B7F0(Event::PathSpline_unk* spline, const float* y, Event::PathCubic_unk* out); // inferred: solve
extern "C" float fn_8032C1EC(Event::PathSpline_unk* spline, int i); // inferred: segment length

namespace Event {

// inferred: builds the spline through the points (also in game/Em403WarLion.cpp)
inline void PathSpline_unk::Build_unk(const atn::Vector3* pts, int n) {
    mNumSegments = n;
    mX.resize(n - 1);
    mY.resize(n - 1);
    mZ.resize(n - 1);
    PathLengths_unk xs(n);
    PathLengths_unk ys(n);
    PathLengths_unk zs(n);
    for (int i = 0; i < n; i++) {
        xs.begin()[(unsigned long)i] = pts[i].x;
        ys.begin()[(unsigned long)i] = pts[i].y;
        zs.begin()[(unsigned long)i] = pts[i].z;
    }
    fn_8032B7F0(this, xs.begin(), mX.begin());
    fn_8032B7F0(this, ys.begin(), mY.begin());
    fn_8032B7F0(this, zs.begin(), mZ.begin());
    mStart = pts[0];
    mEnd = pts[n - 1];
    mLength = 0.0f;
    mLengths.resize(n - 1);
    for (int i = 0; i < n - 1; i++) {
        mLengths[i] = fn_8032C1EC(this, i);
        mLength += mLengths[i];
    }
}

} // namespace Event

#endif
