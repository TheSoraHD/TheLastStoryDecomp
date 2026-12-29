#ifndef EVENT_COPYRANGE_UNK_H
#define EVENT_COPYRANGE_UNK_H

#include "std/vector.h"

namespace std {
// codegen: ends and count of the range copied by the copies of the vectors of Event/Path, Event/Sequence and
// Event/EventParser_unk: inline functions, as begin(), end() and distance() of MSL (order of the registers). The signed
// count takes its register behind the new storage. Names invented.
template <class T>
inline unsigned int __copy_count_unk(const T* first, const T* last) { return last - first; }
template <class T>
inline int __copy_dist_unk(const T* first, const T* last) { return last - first; }
template <class T>
inline const T* __copy_begin_unk(const vector<T>& v) { return v.mData; }
template <class T>
inline const T* __copy_end_unk(const vector<T>& v) { return v.mData + v.mSize; }
} // namespace std

#endif
