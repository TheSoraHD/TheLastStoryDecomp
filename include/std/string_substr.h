#ifndef STD_STRING_SUBSTR_H
#define STD_STRING_SUBSTR_H

// inferred: basic_string::substr, out of std/string_members.h so that the names of its parameters do not renumber the
// @N of the units that do not use it
#include "std/string_members.h"

namespace std {

template <class T, class Tr, class A>
basic_string<T, Tr, A>& basic_string<T, Tr, A>::__init_sub_unk(const basic_string& str, size_type pos, size_type n) {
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
    n = __min(n, len - pos);
    return do_replace(0, 0, p, p + n, random_access_iterator_tag());
}

// 0x80069BF4 (char), 0x800E0908 (wchar_t). inferred: substr and not the constructor: r3 is the hidden result
// and the function does not load `this` again before returning (a constructor of MWCC always does)
template <class T, class Tr, class A>
basic_string<T, Tr, A> basic_string<T, Tr, A>::substr(size_type pos, size_type n) const {
    return basic_string(*this, pos, n);
}

} // namespace std

#endif
