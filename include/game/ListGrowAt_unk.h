#ifndef GAME_LISTGROWAT_UNK_H
#define GAME_LISTGROWAT_UNK_H

#include "std/vector.h"

class CharaTask;
class EnemyTask;
namespace gs {
struct WarpPoint;
}

// codegen: steps of the push_back that grows a list of pointers, for the lists of Em101ElderZesyaSecond, Em301LShade and
// Em302Kraken: the address of the start of the new buffer is computed before the index (0x8025AA9C, 0x802D6A74,
// 0x802DD4B0) and the number of bytes that are moved is in a local (0x802D6AC4, 0x802DCC9C), which the generic ones of
// std/vector.h do not. Names invented.
static inline EnemyTask*& BufAt_unk(std::__vec_split_unk<EnemyTask*>* b, unsigned int i) { return b->begin()[i]; }
static inline gs::WarpPoint*& BufAt_unk(std::__vec_split_unk<gs::WarpPoint*>* b, unsigned int i) { return b->begin()[i]; }

template <>
inline void std::__vec_split_unk<EnemyTask*>::__append_copies_unk(unsigned int n, EnemyTask* const& x) {
    for (; n != 0; n--) {
        BufAt_unk(this, this->mSize) = x;
        this->mSize++;
    }
}

template <>
inline void std::__vec_split_unk<gs::WarpPoint*>::__append_copies_unk(unsigned int n, gs::WarpPoint* const& x) {
    for (; n != 0; n--) {
        BufAt_unk(this, this->mSize) = x;
        this->mSize++;
    }
}

template <>
inline void std::__vec_split_unk<EnemyTask*>::__push_front_unk(EnemyTask** first, EnemyTask** last) {
    unsigned int bytes;
    unsigned int n = ((char*)last - (char*)first) / (int)sizeof(EnemyTask*);
    mStart -= n;
    bytes = n * sizeof(EnemyTask*);
    memcpy(this->mData + mStart, first, bytes);
    memset(first, 0, bytes);
    this->mSize += n;
}

template <>
inline void std::__vec_split_unk<CharaTask*>::__push_front_unk(CharaTask** first, CharaTask** last) {
    unsigned int bytes;
    unsigned int n = ((char*)last - (char*)first) / (int)sizeof(CharaTask*);
    mStart -= n;
    bytes = n * sizeof(CharaTask*);
    memcpy(this->mData + mStart, first, bytes);
    memset(first, 0, bytes);
    this->mSize += n;
}

#endif
