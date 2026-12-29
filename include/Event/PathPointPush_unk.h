#ifndef EVENT_PATHPOINTPUSH_UNK_H
#define EVENT_PATHPOINTPUSH_UNK_H

// inferred: push_back of the points of a path, shared by Event/Path and Event/EventParser_unk (file name invented)
#include "Event/Path.h"
#include "std/vector_object_cap_unk.h"

namespace std {
template <>
inline void vector<Event::PathPoint_unk>::__push_unk(size_type, const Event::PathPoint_unk& x) {
    __vec_object_cap_unk<Event::PathPoint_unk>::__push_unk(*this, x);
}
} // namespace std

namespace Event {
// inferred: adds a point and rebuilds the curve (name invented)
static inline void AddPoint_unk(Path* path, const PathPoint_unk& point) {
    path->mPoints.push_back(point);
    path->fn_8054875C();
}
} // namespace Event

#endif
