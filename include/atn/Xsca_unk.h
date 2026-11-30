#ifndef ATN_XSCA_UNK_H
#define ATN_XSCA_UNK_H

// inferred: camera/animation curves read from an XSF file (atn::LoadXsca builds one Xsca_unk from the loaded
// data; atn/Xsca_unk.cpp). The game reads a curve set with fn_805BDCBC. Names invented.
#include "std/string.h"
#include "std/vector.h"
#include "atn/XsfFile_unk.h"
#include "atn/XsfCurveSet_unk.h"

void operator delete[](void* p);

// inferred: curve set entry: its chunk and the set once read
struct XscaEntry_unk {
    XscaEntry_unk(XsfChunk_unk* chunk, XsfCurveSet_unk* curves) : mChunk(chunk), mCurves(curves) {}
    XsfChunk_unk* mChunk;
    XsfCurveSet_unk* mCurves;
};

namespace std {

// inferred: the entries are stored like pointers (size incremented first, no null check of the
// slot, moved with memcpy), as the int and pointer specializations of std/vector.h
template <>
struct __vec_imp_unk<XscaEntry_unk> : public __vec_storage_unk<XscaEntry_unk> {
    ~__vec_imp_unk() {}
    void __push_fast_unk(unsigned int n, const XscaEntry_unk& x) {
        this->mSize = n + 1;
        this->mData[this->mSize - 1] = x;
    }
};

template <>
struct __vec_split_unk<XscaEntry_unk> : public __vec_split_base_unk<XscaEntry_unk> {
    enum { __clear_src_unk = 1 }; // inferred: see std/vector.h
    __vec_split_unk(void* alloc) : __vec_split_base_unk<XscaEntry_unk>(alloc), mStart(0) {}
    XscaEntry_unk* begin() { return this->mData + mStart; }
    void push_back(const XscaEntry_unk& x) {
        begin()[this->mSize] = x;
        this->mSize++;
    }
    void __append_copies_unk(unsigned int n, const XscaEntry_unk& x) {
        for (; n != 0; n--) {
            push_back(x);
        }
    }
    void __push_front_unk(XscaEntry_unk* first, XscaEntry_unk* last) {
        unsigned int n = ((char*)last - (char*)first) / (int)sizeof(XscaEntry_unk);
        mStart -= n;
        memcpy(this->mData + mStart, first, n * sizeof(XscaEntry_unk));
        memset(first, 0, n * sizeof(XscaEntry_unk));
        this->mSize += n;
    }
    unsigned int mStart;
};

} // namespace std

// inferred: array owner (deletes the array; reset deletes the previous one), like
// boost::scoped_array
template <class T>
struct ScopedArray_unk {
    ScopedArray_unk(T* p = 0) : mPtr(p) {}
    ~ScopedArray_unk() { delete[] mPtr; }
    void reset(T* p) {
        ScopedArray_unk tmp(p);
        T* t = tmp.mPtr;
        tmp.mPtr = mPtr;
        mPtr = t;
    }
    T& operator[](unsigned int i) { return mPtr[i]; }
    T* mPtr;
};

// inferred: the curve sets of a loaded file
struct Xsca_unk {
    Xsca_unk(void* data);
    ~Xsca_unk();
    int fn_805BD4B8();
    XsfCurveSet_unk* fn_805BDCBC(unsigned int index);
    XsfCurveSet_unk* fn_805BDE48(XscaEntry_unk* entry, const std::string& name);
    XsfCurveSet_unk* fn_805BE37C(XscaEntry_unk* entry, const std::string& name);

    void* mData;                         // 0x00
    unsigned int mCount;                 // 0x04
    int mLoaded;                         // 0x08
    int mSwapped;                        // 0x0C
    std::vector<XscaEntry_unk> mEntries; // 0x10
    ScopedArray_unk<std::string> mNames; // 0x1C
};

#endif
