#ifndef STD_VECTOR_ASSIGN_H
#define STD_VECTOR_ASSIGN_H

#include "std/vector.h"

namespace std {

// inferred: min of MSL (by reference) used by the assignment below
template <class T>
inline const T& __vec_assign_min_unk(const T& a, const T& b) {
    return (b < a) ? b : a;
}

// inferred: length check of the assignment (not inline: its literal is in the pool of the file)
template <class T>
void __vec_check_room_unk(const T& need, T room) {
    if (need > room) {
        __msl_error("vector length error");
    }
}

// inferred: growth of the capacity `cap` by at least `n` (as __recommend_unk, with the capacity given)
inline void __vec_grow_cap_unk(unsigned int& cap, const unsigned int& n, unsigned int max) {
    if (cap < max / 3) {
        cap += __vec_max_unk((unsigned int)((cap + 1) * 3 / 5), n);
    } else if (cap < max / 3 * 2) {
        cap += __vec_max_unk((unsigned int)((cap + 1) / 2), n);
    } else {
        cap = max;
    }
}

template <class T>
inline T* __vec_assign_copy_unk(const T* first, const T* last, T* p) {
    for (; first < last; ++first, ++p) {
        *p = *first;
    }
    return p;
}

template <class T>
inline const T* __vec_assign_mid_unk(const T* first, const unsigned int& a, const unsigned int& b) {
    return first + __vec_assign_min_unk(a, b);
}

template <class T>
inline void __vec_assign_end_unk(vector<T>& v, const T*& first, const T* const& last) {
    if (__vec_word_unk<T>::value) {
        memmove(v.mData + v.mSize, first, (last - first) * sizeof(T));
        v.mSize += last - first;
    } else {
        T* p = v.mData + v.mSize;
        for (; first != last; ++first, ++p) {
            new (p) T(*first);
            ++v.mSize;
        }
    }
}

// inferred: assign of MSL for forward iterators: a new storage when the capacity is too small, else the elements are
// assigned and the rest destroyed or constructed
template <class T>
inline void __vec_assign_range_unk(vector<T>& v, const T* first, const T* last) {
    unsigned int n = last - first;
    const unsigned int old = v.mCap;
    unsigned int cap = old;
    if (n > cap) {
        unsigned int need = n - cap;
        __vec_check_room_unk(need, v.max_size() - cap);
        __vec_grow_cap_unk(cap, need, v.max_size());
    } else {
        const T* mid = __vec_assign_mid_unk(first, n, v.mSize);
        __vec_assign_copy_unk(first, mid, v.mData);
        if (n < v.mSize) {
            v.__shrink_unk(n);
        } else if (v.mSize < n) {
            __vec_assign_end_unk(v, mid, last);
        }
        return;
    }
    v.clear();
    if (v.mData != 0) {
        ::operator delete(v.mData);
        v.mData = 0;
        v.mCap = 0;
    }
    __vec_check_room_unk(cap, v.max_size());
    v.mData = vector<T>::__allocate(cap);
    v.mCap = cap;
    __vec_assign_end_unk(v, first, last);
}
template <class T>
inline void __vec_assign_unk(vector<T>& v, const T* first, const T* last) {
    __vec_assign_range_unk(v, first, last);
}

template <class T>
inline vector<T>& vector<T>::operator=(const vector& x) {
    if (this != &x) {
        __vec_assign_unk(*this, (const T*)x.mData, (const T*)(x.mData + x.mSize));
    }
    return *this;
}

} // namespace std

#endif
