#ifndef ATN_LOADERFIND_UNK_H
#define ATN_LOADERFIND_UNK_H

#include "atn/LoadManager.h"

namespace atn {

// inferred: comparison of two list iterators taking them by value (name invented)
template <class It>
inline bool __it_ne_unk(It a, It b) {
    return a.mNode != b.mNode;
}

// inferred: lookup loop of Loader::Find_unk: the end and the predicate tested at the top, the increment as
// the body, entered at the test (`goto` approved 2026-12-05, enlazar4-20261205). A header of its own so that its names
// do not take @N labels in every unit that includes atn/LoadManager.h. Name invented.
template <class It, class Pred>
inline It __find_if2_unk(It first, It last, Pred pred) {
    goto test;
    for (;;) {
        ++first;
    test:
        if (!__it_ne_unk(first, last)) {
            break;
        }
        if (pred(*first)) {
            break;
        }
    }
    return first;
}

// inferred: lookup of a resource by path hash. The early return gives the bne+b of 0x80472E5C; the result
// goes out through a reference so that it is written straight into the caller's variable (r30).
template <class T>
void Loader::Find_unk(T*& out, unsigned int hash) {
    std::list<LoadCore*>::iterator it = __find_if2_unk(mList.begin(), mList.end(), __HashIs_unk(hash));
    if (it != mList.end()) {
        LoadCore* core = *it;
        if (core->m05 == 0) {
            out = (T*)core;
            return;
        }
    }
    out = (T*)fn_8046F834(&m48, hash);
}

} // namespace atn

#endif
