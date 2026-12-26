#ifndef MSL_STRING_MEMBERS_UNK_H
#define MSL_STRING_MEMBERS_UNK_H

// Out-of-line members of the basic_string of msl_iostream_unk.h (see include/std/string_members.h, the same members for
// the game). inferred: only locale.cpp has their messages in its string pool (0x8076672C, 0x80766747); iostream.cpp does
// not. The weak copies are dropped by the linker (the game keeps the ones of 0x80013DC4).
#include "msl_iostream_unk.h"

namespace std {

template <class T, class Traits, class Alloc>
basic_string<T, Traits, Alloc>& basic_string<T, Traits, Alloc>::do_replace(size_type pos, size_type n1, const T* j1, const T* j2,
                                                                          random_access_iterator_tag) {
    bool was_long = is_long();
    T* p = begin();
    size_type sz = size();
    size_type cap = was_long ? mLong.mCap & 0x7FFFFFFF : (size_type)__min_cap;
    if (pos > sz) {
        throw out_of_range("basic_string: out_of_range");
    }
    size_type rlen = std::min(n1, sz - pos);
    size_type n2 = j2 - j1;
    if (n2 > __max_unk() || sz - rlen > __max_unk() - n2) {
        throw length_error("basic_string: length_error");
    }
    size_type new_sz = n2 + (sz - rlen);
    size_type tail = sz - (pos + rlen);
    if (new_sz >= cap) {
        cap = __round_unk(cap);
        while (cap < new_sz + 1) {
            cap = __round_unk(cap * 2);
        }
        T* d = (T*)::operator new(cap * sizeof(T));
        memcpy(d, p, pos * sizeof(T));
        memcpy(d + pos, j1, n2 * sizeof(T));
        memcpy(d + pos + n2, p + pos + rlen, tail * sizeof(T));
        d[new_sz] = T();
        if (was_long) {
            ::operator delete(p);
        }
        mLong.mData = d;
        mLong.mSize = new_sz;
        mLong.mCap = cap | 0x80000000;
    } else {
        memmove(p + pos + n2, p + pos + rlen, tail * sizeof(T));
        memmove(p + pos, j1, n2 * sizeof(T));
        p[new_sz] = T();
        __set_size_unk(new_sz);
    }
    return *this;
}

template <class T, class Traits, class Alloc>
void basic_string<T, Traits, Alloc>::reserve(size_type res_arg) {
    if (res_arg > __max_unk()) {
        throw length_error("basic_string::reserve length_error");
    }
    bool was_long = is_long();
    T* p = begin();
    size_type sz = size();
    size_type cap = was_long ? mLong.mCap & 0x7FFFFFFF : (size_type)__min_cap;
    res_arg = std::max(res_arg, sz);
    res_arg = res_arg + 1 <= __min_cap ? (size_type)__min_cap : __round_unk(res_arg + 1);
    if (res_arg == cap) {
        return;
    }
    if (res_arg == __min_cap) {
        memcpy(mShort.mData, p, (sz + 1) * sizeof(T));
        mShort.mSize = sz;
    } else {
        T* d = (T*)::operator new(res_arg * sizeof(T));
        memcpy(d, p, (sz + 1) * sizeof(T));
        mLong.mData = d;
        mLong.mSize = sz;
        mLong.mCap = res_arg | 0x80000000;
    }
    if (was_long) {
        ::operator delete(p);
    }
}

} // namespace std

#endif
