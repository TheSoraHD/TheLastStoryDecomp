#ifndef EVENT_STRINGCOPY_UNK_H
#define EVENT_STRINGCOPY_UNK_H

// inferred: copy constructor of std::string of Event/Path and Event/EventParser_unk (file name invented)
#include "std/string.h"

namespace std {
// codegen: the long bit read through an inline function returning bool (Event/Path 0x80113158, Event/EventParser_unk 0x8057DC74: cntlzw/srwi twice, with the first
// word in r6). Name invented.
template <class F>
inline bool __long_bit_unk(const F& flags) { return flags.mIsLong; }
template <>
inline string::basic_string(const string& str) {
    if (!__long_bit_unk(str.mFlags)) {
        mRaw = str.mRaw;
    } else {
        __zero();
        reserve(str.mLong.mSize);
        do_replace(0, 0, str.mLong.mData, str.mLong.mData + str.mLong.mSize, random_access_iterator_tag());
    }
}
} // namespace std

#endif
