#ifndef ATN_SEGMENT_UNK_H
#define ATN_SEGMENT_UNK_H

#include "math/Vec.h"

// inferred: line segment (start, end) passed to the segment tests (fn_80050A1C of atn/Geometry_unk.cpp);
// name invented. One definition for the units that used to declare it locally.
struct Segment_unk {
    Segment_unk() {}
    Segment_unk(const atn::Vector3& start, const atn::Vector3& end) : mStart(start), mEnd(end) {}
    void SetStart_unk(const atn::Vector3& v) { mStart = v; }
    void SetEnd_unk(const atn::Vector3& v) { mEnd = v; }
    atn::Vector3 mStart;
    atn::Vector3 mEnd;
};

#endif
