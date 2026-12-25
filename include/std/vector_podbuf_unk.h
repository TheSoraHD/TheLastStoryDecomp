#ifndef STD_VECTOR_PODBUF_UNK_H
#define STD_VECTOR_PODBUF_UNK_H

#include "std/vector.h"

// inferred: reallocation of push_back for POD elements inlined in a loop: same steps as the generic
// __insert_realloc_unk of std/vector.h, but the temporary buffer has no destructor and is freed through a
// pointer to it at the end. The original keeps the address of the buffer in the last saved register, behind the size
// and the new storage (CosEditProtector::fn_801D94D0: addi r22, r1, 0x2c; cmpwi r22, 0 before the free);
// the `this` of the destructor goes in front of them. Names invented.
template <class T>
struct __vec_podbuf_unk {
    __vec_podbuf_unk(void* alloc) : mData(0), mSize(0), mCap(0), mAlloc(alloc), mStart(0) {}
    T* begin() { return mData + mStart; }
    void append(unsigned int n, const T& x) {
        for (; n != 0; n--) {
            begin()[mSize] = x;
            mSize++;
        }
    }
    void push_front_range(T* first, T* last) {
        T* p = begin();
        while (last > first) {
            --p;
            --last;
            new (p) T(*last);
            mStart--;
            mSize++;
        }
    }
    void push_front(T* first, T* last) { push_front_range(first, last); }
    void alloc(std::vector<T>& v, unsigned int n) {
        unsigned int cap = v.__grow_cap_unk(v.mSize + n - v.mCap);
        mData = std::vector<T>::__allocate(cap);
        mCap = cap;
        mStart = v.mSize;
    }
    void swap_out(std::vector<T>& v) {
        push_front(v.mData, v.mData + v.mSize);
        v.mSize = 0;
        std::__vec_swap_unk(v.mCap, mCap);
        std::__vec_swap_unk(v.mData, mData);
        v.mSize = mSize;
        mSize = 0;
    }
    T* mData;
    unsigned int mSize;
    unsigned int mCap;
    void* mAlloc;
    unsigned int mStart;
};

#define STD_VECTOR_PODBUF_PUSH_UNK(T)                                                                        \
    template <>                                                                                              \
    inline void std::vector<T>::__insert_realloc_unk(size_type n, const T& x) {                              \
        __vec_podbuf_unk<T> buf(&this->mCap);                                                                \
        buf.alloc(*this, n);                                                                                 \
        buf.append(n, x);                                                                                    \
        buf.swap_out(*this);                                                                                 \
        __vec_podbuf_unk<T>* p = &buf;                                                                       \
        if (p != 0 && p->mData != 0) {                                                                       \
            p->mSize = 0;                                                                                    \
            ::operator delete(p->mData);                                                                     \
        }                                                                                                    \
    }

#endif
