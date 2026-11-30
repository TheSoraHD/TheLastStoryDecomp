#ifndef ATN_FIXEDARRAY_H
#define ATN_FIXEDARRAY_H

#include "std/new.h"
#include "atn/FixedArrayBase_unk.h"

namespace atn {

// inferred: fixed-capacity array {count, elements[N]} used by game tasks (name unknown); the only
// definition (the global copy of game/CharaStatus.h was merged here in uniones-20261130).
// push_back constructs the element in place (null check on the slot address, e.g. 0x805B9C64).
template <class T, int N>
class FixedArray_unk : public FixedArrayBase_unk {
public:
    FixedArray_unk() {}
    void clear() { mSize = 0; }
    T& operator[](int i) { return mData[i]; }
    void push_back(const T& value) {
        new (&mData[mSize]) T(value);
        mSize++;
    }
    T* begin() { return mData; }
    T* end() { return mData + mSize; }
    // inferred: removes an element, moving the following ones (atn/SoundManager.cpp)
    void erase(T* it) {
        unsigned int i = it - mData;
        for (; i < mSize - 1; i++) {
            mData[i] = mData[i + 1];
        }
        mSize = mSize - 1;
    }

    bool full() const { return mSize >= N; }
    // inferred: inserts before `it` (CharaTask::fn_8014F2B4)
    void insert(T* it, const T& x) {
        unsigned int pos = it - mData;
        for (unsigned int i = mSize; i > pos; i--) {
            mData[i] = mData[i - 1];
        }
        mData[pos] = x;
        mSize++;
    }
    // inferred: without the capacity check (CharaTask::fn_801371AC); name invented
    void PushBack_unk(const T& x) {
        new (end()) T(x);
        mSize++;
    }
    // inferred: push_back that ignores the element when the array is full (CharaStatus); name invented
    void TryPushBack_unk(const T& x) {
        if (!full()) {
            new (end()) T(x);
            mSize++;
        }
    }

    T mData[N];
};

} // namespace atn

#endif
