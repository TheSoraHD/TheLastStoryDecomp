#ifndef EVENT_PATHVECTORS_UNK_H
#define EVENT_PATHVECTORS_UNK_H

// inferred: copies of the vectors of floats and of Event::PathCubic_unk of a spline, shared by Event/Sequence and
// Event/EventParser_unk (file name invented). Before Event/PathSpline.h, whose implicit copy constructor uses them.
#include "Event/CopyRange_unk.h"
#include "Event/PathCubic.h"

namespace std {
template <>
inline void vector<Event::PathCubic_unk>::__init_unk(const Event::PathCubic_unk* first, const Event::PathCubic_unk* last) {
    size_type n = __copy_dist_unk(first, last);
    if (n != 0) {
        __check_length_unk(n);
        // codegen: stored through a reference: the storage takes its register in front of the constants of the loop
        vector<Event::PathCubic_unk>& self = *this;
        self.mData = __vec_alloc_sel_unk<Event::PathCubic_unk>::alloc(n);
        self.mCap = n;
        __construct_at_end_unk(first, last);
    }
}
// codegen: the sum goes through an inline function (0x8057E800: the size in r3 and the count in r0)
inline unsigned int __add_size_unk(unsigned int a, unsigned int b) { return a + b; }
template <>
inline void vector<float>::__construct_at_end_unk(const float*& first, const float* const& last) {
    memmove(this->mData + this->mSize, first, (last - first) * sizeof(float));
    this->mSize = __add_size_unk(this->mSize, __dist_unk(first, last));
}
template <>
inline void vector<float>::__init_unk(const float* first, const float* last) {
    size_type n = __copy_dist_unk(first, last);
    if (n != 0) {
        __check_length_unk(n);
        vector<float>& self = *this;
        self.mData = __vec_alloc_sel_unk<float>::alloc(n);
        self.mCap = n;
        __construct_at_end_unk(first, last);
    }
}
} // namespace std

#endif
