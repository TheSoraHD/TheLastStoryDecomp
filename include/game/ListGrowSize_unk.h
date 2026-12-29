#ifndef GAME_LISTGROWSIZE_UNK_H
#define GAME_LISTGROWSIZE_UNK_H

#include "std/vector.h"

class CharaTask;
class EnemyTask;
namespace gs {
struct WarpPoint;
}

// codegen: step of the push_back that grows a list of pointers, for the lists of Em202ForestSpider and
// Em202MothersSpider: the number of elements of the new buffer is read once into a local, so the address of the element
// comes before the new size (0x8027A0D0, 0x8027A33C); the generic one of std/vector.h does not. Names invented.
template <>
inline void std::__vec_split_unk<gs::WarpPoint*>::__append_copies_unk(unsigned int n, gs::WarpPoint* const& x) {
    for (; n != 0; n--) {
        unsigned int size = this->mSize;
        this->begin()[size] = x;
        this->mSize = size + 1;
    }
}

template <>
inline void std::__vec_split_unk<EnemyTask*>::__append_copies_unk(unsigned int n, EnemyTask* const& x) {
    for (; n != 0; n--) {
        unsigned int size = this->mSize;
        this->begin()[size] = x;
        this->mSize = size + 1;
    }
}

#endif
