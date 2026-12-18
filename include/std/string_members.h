#ifndef STD_STRING_MEMBERS_H
#define STD_STRING_MEMBERS_H

// Out-of-line members of std::basic_string. Game files only include std/string.h and call these
// out of line: their objects have no copies of them (the error messages are not in their string
// pools, e.g. atn/LH_Motion.cpp), so the members were compiled once elsewhere (inferred: an
// explicit instantiation in MSL C++). Exceptions: game/GimmickManager.cpp (pool 0x80751F60) and
// game/EquipItemData.cpp have their messages in their pools, so they include this file (the weak
// copies are dropped by the linker).

#include "std/string.h"

extern "C" wchar_t* wmemcpy(wchar_t*, const wchar_t*, unsigned long);
extern "C" wchar_t* wmemmove(wchar_t*, const wchar_t*, unsigned long);

namespace std {

// inferred: Tr::copy and Tr::move of MSL: memcpy/memmove for char, wmemcpy/wmemmove (counts) for wchar_t
// (do_replace<wstring>, atn/Font_unk)
inline void __str_copy_unk(char* d, const char* s, unsigned long n) { memcpy(d, s, n); }
inline void __str_copy_unk(wchar_t* d, const wchar_t* s, unsigned long n) { wmemcpy(d, s, n); }
inline void __str_move_unk(char* d, const char* s, unsigned long n) { memmove(d, s, n); }
inline void __str_move_unk(wchar_t* d, const wchar_t* s, unsigned long n) { wmemmove(d, s, n); }
// inferred: the inserted range of do_replace (a memmove of the range, counted in bytes for wchar_t); the end of
// the char range by reference, so that its length is computed again and not shared with n2 (0x80013F78)
inline void __str_move_range_unk(char* d, const char* f, const char* const& l) { memmove(d, f, (l - f) * sizeof(char)); }
inline void __str_move_range_unk(wchar_t* d, const wchar_t* f, const wchar_t* l) {
    memmove(d, f, ((const char*)l - (const char*)f) / (int)sizeof(wchar_t) * sizeof(wchar_t));
}

// 0x80069BF4 (char). NONMATCHING (standalone compile, 40 differing lines of 85): the original
// spills n to the highest stack slot and copies it before the second __min (as if passed to an
// inner function); ours spills it to the lowest slot.
template <class T, class Tr, class A>
basic_string<T, Tr, A>::basic_string(const basic_string& str, size_type pos, size_type n) {
    mLong.mCap = 0;
    mLong.mSize = 0;
    mLong.mData = 0;
    size_type sz = str.size();
    reserve(pos <= sz ? __min(n, sz - pos) : 0);
    size_type rlen = n;
    const T* p;
    size_type len;
    if (!str.is_long()) {
        p = str.mShort.mData;
        len = str.mShort.mSize & 0x7F;
    } else {
        p = str.mLong.mData;
        len = str.mLong.mSize;
    }
    if (pos > len) {
        __msl_error("basic_string: out_of_range");
    }
    p += pos;
    rlen = __min(rlen, len - pos);
    random_access_iterator_tag tag;
    do_replace(0, 0, p, p + rlen, tag);
}

template <class T, class Tr, class A>
void basic_string<T, Tr, A>::reserve(size_type res_arg) {
    if (res_arg > max_size()) {
        __msl_error("basic_string::reserve length_error");
    }
    size_type cap;
    size_type sz;
    bool was_long = mFlags.mIsLong;
    if (!was_long) {
        sz = mShortFlags.mSize;
        cap = __min_cap;
    } else {
        sz = mLong.mSize;
        cap = mFlags.mCap;
    }
    if (res_arg < sz) {
        res_arg = sz;
    }
    // inferred: rounded to 16 bytes (8 elements for wchar_t, reserve<wstring> 0x800DBF68)
    res_arg = (res_arg + 1 <= __min_cap) ? (size_type)__min_cap : (res_arg + 16 / sizeof(T)) & ~(16 / sizeof(T) - 1);
    if (res_arg != cap) {
        T* new_data;
        T* p;
        bool now_long;
        if (res_arg == __min_cap) {
            now_long = false;
            new_data = mShort.mData;
            p = mLong.mData;
        } else {
            if (res_arg > cap) {
                new_data = __allocate(res_arg);
            } else {
                new_data = __allocate(res_arg);
                if (new_data == 0) {
                    return;
                }
            }
            now_long = true;
            p = was_long ? mLong.mData : mShort.mData;
        }
        // inferred: the count is taken back from the range (a pointer difference: divided by sizeof(T) and
        // multiplied again for wchar_t, reserve<wstring> 0x800DBF68)
        T* e = p + sz;
        size_type n = e - p;
        memmove(new_data, p, n * sizeof(T));
        new_data[n] = 0;
        if (was_long) {
            ::operator delete(p);
        }
        mFlags.mIsLong = now_long;
        if (!now_long) {
            mShortFlags.mSize = sz;
        } else {
            mLong.mData = new_data;
            mLong.mSize = sz;
            mFlags.mCap = res_arg;
        }
    }
}

template <class T, class Tr, class A>
basic_string<T, Tr, A>& basic_string<T, Tr, A>::do_replace(size_type pos, size_type n1, const T* j1, const T* j2, random_access_iterator_tag tag) {
    bool was_long = mFlags.mIsLong;
    size_type new_sz;
    T* p;
    size_type sz;
    size_type cap;
    if (!was_long) {
        p = mShort.mData;
        cap = __min_cap;
        sz = mShortFlags.mSize;
    } else {
        p = mLong.mData;
        cap = mFlags.mCap;
        sz = mLong.mSize;
    }
    if (pos > sz) {
        __msl_error("basic_string: out_of_range");
    }
    size_type rlen = __min(n1, sz - pos);
    size_type n2 = j2 - j1;
    if (n2 > max_size() || sz - rlen > max_size() - n2) {
        __msl_error("basic_string: length_error");
    }
    new_sz = n2 + (sz - rlen);
    size_type tail = sz - (pos + rlen);
    if (new_sz >= cap) {
        // inferred: the new capacity in its own local (0x80013F78: the rounding shares the register of cap)
        size_type c = (cap + (16 / sizeof(T) - 1)) & ~(16 / sizeof(T) - 1);
        while (c < new_sz + 1) {
            c = (c * 2 + (16 / sizeof(T) - 1)) & ~(16 / sizeof(T) - 1);
        }
        cap = c;
        T* new_data = __allocate(cap);
        if (pos != 0) {
            __str_copy_unk(new_data, p, pos);
        }
        T* d = new_data + pos;
        __str_move_range_unk(d, j1, j2);
        if (tail != 0) {
            __str_copy_unk(d + n2, p + pos + rlen, tail);
        }
        __assign(new_data[new_sz], T());
        if (was_long) {
            ::operator delete(p);
        } else {
            mFlags.mIsLong = 1;
        }
        mLong.mData = new_data;
        mLong.mSize = new_sz;
        mFlags.mCap = cap;
    } else {
        basic_string tmp;
        if (tail != 0 && p + pos + n2 < j2 && j2 <= p + sz) {
            size_type tsz = tmp.size();
            tmp.do_replace(0, tsz, j1, j2, random_access_iterator_tag());
            j1 = tmp.mFlags.mIsLong ? tmp.mLong.mData : tmp.mShort.mData;
        }
        if (tail != 0) {
            __str_move_unk(p + pos + n2, p + pos + rlen, tail);
        }
        __str_move_unk(p + pos, j1, n2);
        __assign(p[new_sz], T());
        if (!was_long) {
            mShortFlags.mSize = new_sz;
        } else {
            mLong.mSize = new_sz;
        }
    }
    return *this;
}

// Inferred from the fill-replace weak copy used by basic_stringbuf::overflow (0x800E2778).
template <class T, class Tr, class A>
basic_string<T, Tr, A>& basic_string<T, Tr, A>::replace(size_type pos, size_type n1, size_type n2, T c) {
    bool was_long = mFlags.mIsLong;
    T* p;
    size_type cap;
    size_type sz;
    if (!was_long) {
        p = mShort.mData;
        cap = __min_cap;
        sz = mShortFlags.mSize;
    } else {
        p = mLong.mData;
        cap = mFlags.mCap;
        sz = mLong.mSize;
    }
    if (pos > sz) {
        __msl_error("basic_string: out_of_range");
    }
    size_type rlen = __min(n1, sz - pos);
    if (n2 > max_size() || sz - rlen > max_size() - n2) {
        __msl_error("basic_string: length_error");
    }
    size_type new_sz = n2 + (sz - rlen);
    size_type tail = sz - (pos + rlen);
    if (new_sz >= cap) {
        cap = (cap + 15) & ~15;
        while (cap < new_sz + 1) {
            cap = (cap * 2 + 15) & ~15;
        }
        T* new_data = __allocate(cap);
        if (pos != 0) {
            memcpy(new_data, p, pos * sizeof(T));
        }
        T* d = new_data + pos;
        memset(d, (unsigned char)c, n2 * sizeof(T));
        if (tail != 0) {
            memcpy(d + n2, p + pos + rlen, tail * sizeof(T));
        }
        __assign(new_data[new_sz], T());
        if (was_long) {
            ::operator delete(p);
        } else {
            mFlags.mIsLong = 1;
        }
        mLong.mData = new_data;
        mLong.mSize = new_sz;
        mFlags.mCap = cap;
    } else {
        if (tail != 0) {
            memmove(p + pos + n2, p + pos + rlen, tail * sizeof(T));
        }
        memset(p + pos, (unsigned char)c, n2 * sizeof(T));
        __assign(p[new_sz], T());
        if (!was_long) {
            mShortFlags.mSize = new_sz;
        } else {
            mLong.mSize = new_sz;
        }
    }
    return *this;
}

// 0x8006A004 (char)
template <class T, class Tr, class A>
typename basic_string<T, Tr, A>::size_type basic_string<T, Tr, A>::find(const T* s, size_type pos,
                                                                          size_type n) const {
    const T* p;
    size_type sz;
    if (!is_long()) {
        p = (const T*)this + 1;
        sz = mShort.mSize & 0x7F;
    } else {
        p = mLong.mData;
        sz = mLong.mSize;
    }
    if (pos <= sz) {
        size_type rem = sz - pos;
        const T* send = s + n;
        for (const T* q = p + pos; rem >= n; ++q, --rem) {
            const T* b = q;
            const T* a = s;
            for (; a < send; ++a, ++b) {
                if (*a != *b) {
                    goto next;
                }
            }
            return q - p;
        next:;
        }
    }
    return npos;
}

} // namespace std

#endif
