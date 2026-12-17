#ifndef STD_VECTOR_WSTRING_PUSH_UNK_H
#define STD_VECTOR_WSTRING_PUSH_UNK_H

// inferred: push_back of std::vector<std::wstring> (weak copy 0x803D73C8; inlined in fn_800E0000), the wide half of
// std/vector_string_push_unk.h: the units that write their own std::string members cannot see the other half.
// Names invented.

#include "std/string.h"
#include "std/vector_object_unk.h"

namespace std {

// inferred: moves [first, last) in front of the stored elements. A byte difference, so that (data + size) - data
// is not folded (0x80120ADC)
template <class T>
inline void __vec_push_front_raw_unk(__vec_object_buf_unk<T>& buf, T* first, T* last) {
    int n = ((char*)last - (char*)first) / (int)sizeof(T);
    buf.mStart -= n;
    memcpy(buf.mData + buf.mStart, first, n * sizeof(T));
    memset(first, 0, n * sizeof(T));
    buf.mSize += n;
}

template <>
inline void __vec_object_unk<basic_string<wchar_t> >::__push_front_unk(
    __vec_object_buf_unk<basic_string<wchar_t> >& buf, basic_string<wchar_t>* first, basic_string<wchar_t>* last) {
    __vec_push_front_raw_unk(buf, first, last);
}

template <>
inline void vector<basic_string<wchar_t> >::__push_unk(size_type, const basic_string<wchar_t>& x) {
    __vec_object_unk<basic_string<wchar_t> >::__push_unk(*this, x);
}

} // namespace std

#endif
