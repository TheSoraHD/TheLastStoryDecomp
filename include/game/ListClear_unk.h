#ifndef GAME_LISTCLEAR_UNK_H
#define GAME_LISTCLEAR_UNK_H

// codegen: empties a list with its size read twice through a reference (names invented): the clear() of std/vector.h
// keeps the size in a register and gives other registers in the eight units that use this
template <class V>
static inline const unsigned int& SizeOf_unk(const V& v) {
    return v.mSize;
}
template <class V>
static inline void ClearList_unk(V& v) {
    unsigned int n = SizeOf_unk(v);
    v.mSize = SizeOf_unk(v) - n;
}

#endif
