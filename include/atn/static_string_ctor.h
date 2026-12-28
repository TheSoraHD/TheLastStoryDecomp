#ifndef ATN_STATIC_STRING_CTOR_H
#define ATN_STATIC_STRING_CTOR_H

#include "atn/static_string.h"

namespace atn {

// inferred: constructor from characters, out of the class. game/AreaEffConfig.cpp includes it behind its use: the weak
// copy 0x80043130 is the last function of that file.
template <int N, class C, class Tr>
inline static_string<N, C, Tr>::static_string(const C* str) {
    *this = str;
}

} // namespace atn

#endif
