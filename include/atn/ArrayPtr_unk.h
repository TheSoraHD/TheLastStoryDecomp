#ifndef ATN_ARRAYPTR_UNK_H
#define ATN_ARRAYPTR_UNK_H

// inferred: array owned through a pointer, replaced with new[] and freed with delete[] (pattern of
// NewCampPartsBase::m50 in its constructor 0x8050F93C, NewCampPartsGmk::mD4 and MP::SaveLoad::mBuffer); names invented
template <class T>
class ArrayPtr_unk {
public:
    ArrayPtr_unk() : mData(0) {}
    ~ArrayPtr_unk() { delete[] mData; }
    void Reset_unk(T* data) {
        T* old = mData;
        mData = data;
        delete[] old;
    }
    T& operator[](int i) { return mData[i]; }

    T* mData;
};

#endif
