#ifndef EVENT_PATHPOINTALLOC_UNK_H
#define EVENT_PATHPOINTALLOC_UNK_H

// inferred: storage of the vectors of points of a path, shared by Event/Path, Event/Sequence and
// Event/EventParser_unk (file name invented)
#include "Event/Path.h"

namespace std {
// codegen: the check of the new storage (its message is the weak string of __allocate). The callers reserve it: with
// one body for both, either the copy of Event::Path (0x80113128) or the growth of push_back (fn_80112B64) gets other registers.
// Specialized members of std::vector and of its helper; the parameter holds the address.
template <>
inline Event::PathPoint_unk* vector<Event::PathPoint_unk>::__allocate(size_type n) {
    if (n == 0) {
        __msl_error("Memory allocation failure");
    }
    return (Event::PathPoint_unk*)n;
}
template <>
inline Event::PathPoint_unk* __vec_word_sel_unk<Event::PathPoint_unk, 0>::alloc(unsigned int n) {
    void* p = ::operator new(n * sizeof(Event::PathPoint_unk));
    return vector<Event::PathPoint_unk>::__allocate((unsigned int)p);
}
// codegen: the size in bytes and the new storage share one variable: in the copy the new storage takes its register
// (r26 at 0x801132D0) behind the counts of all the other vectors. Name invented.
template <class T>
inline T* __copy_alloc_unk(unsigned int n) {
    n = n * sizeof(T);
    n = (unsigned int)::operator new(n);
    return vector<T>::__allocate(n);
}
} // namespace std

#endif
