#ifndef STD_VECTOR_STRING_PUSH_UNK_H
#define STD_VECTOR_STRING_PUSH_UNK_H

// inferred: push_back of std::vector<std::string> and std::vector<std::wstring> (weak copies 0x801207D4 and
// 0x803D73C8): the algorithm of std/vector_object_unk.h, but the old strings are moved to the new storage as raw
// bytes (memcpy + memset); the destructor of the buffer then finds them empty. Names invented.

#include "std/string.h"
#include "std/vector_wstring_push_unk.h"

namespace std {

template <>
inline void __vec_object_unk<string>::__push_front_unk(__vec_object_buf_unk<string>& buf, string* first,
                                                       string* last) {
    __vec_push_front_raw_unk(buf, first, last);
}
template <>
inline void vector<string>::__push_unk(size_type, const string& x) {
    __vec_object_unk<string>::__push_unk(*this, x);
}

} // namespace std

#endif
