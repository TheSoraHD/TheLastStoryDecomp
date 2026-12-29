#ifndef GAME_LISTCLEAR_UNK_H
#define GAME_LISTCLEAR_UNK_H

// codegen: empties a list with its size read twice through a reference (name invented): the clear() of std/vector.h
// keeps the size in a register and gives other registers in the eight units that use this
template <class V>
static inline void ClearList_unk(V& v) {
    const unsigned int& size = v.mSize;
    unsigned int n = size;
    v.mSize = size - n;
}

#endif
