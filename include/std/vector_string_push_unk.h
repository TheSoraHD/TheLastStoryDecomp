#ifndef STD_VECTOR_STRING_PUSH_UNK_H
#define STD_VECTOR_STRING_PUSH_UNK_H

// inferred: push_back of std::vector<std::string> and std::vector<std::wstring> (weak copies 0x801207D4 and
// 0x803D73C8): the algorithm of std/vector_object_unk.h, but the old strings are moved to the new storage as raw
// bytes (memcpy + memset); the destructor of the buffer then finds them empty. Names invented.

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
inline void __vec_object_unk<string>::__push_front_unk(__vec_object_buf_unk<string>& buf, string* first,
                                                       string* last) {
    __vec_push_front_raw_unk(buf, first, last);
}
template <>
inline void __vec_object_unk<basic_string<wchar_t> >::__push_front_unk(
    __vec_object_buf_unk<basic_string<wchar_t> >& buf, basic_string<wchar_t>* first, basic_string<wchar_t>* last) {
    __vec_push_front_raw_unk(buf, first, last);
}

template <>
inline void vector<string>::__push_unk(size_type, const string& x) {
    __vec_object_unk<string>::__push_unk(*this, x);
}
template <>
inline void vector<basic_string<wchar_t> >::__push_unk(size_type, const basic_string<wchar_t>& x) {
    __vec_object_unk<basic_string<wchar_t> >::__push_unk(*this, x);
}

} // namespace std

#endif
