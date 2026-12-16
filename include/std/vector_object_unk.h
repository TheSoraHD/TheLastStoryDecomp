#ifndef STD_VECTOR_OBJECT_UNK_H
#define STD_VECTOR_OBJECT_UNK_H

// inferred: push_back of std::vector for elements with a destructor (Event::MotionData, Event::StringData...
// 0x80576F70, 0x8057BC08). Same algorithm as std/vector.h; what changes is where each helper is split, which
// decides the stack slots of the growth temporaries and of the string copies and the registers of the
// destructor of the buffer. A separate header: a template body in std/vector.h takes @N labels in every unit
// that includes it. Names invented.

#include "std/vector.h"

namespace std {

// inferred: storage of the buffer: the size is cleared before the end of the range is computed
template <class T>
struct __vec_object_buf_base_unk {
    __vec_object_buf_base_unk(void* alloc) {
        unsigned int* w = (unsigned int*)this;
        w[0] = 0;
        w[1] = 0;
        w[2] = 0;
        mAlloc = alloc;
    }
    ~__vec_object_buf_base_unk() {
        if (mData != 0) {
            unsigned int n = mSize;
            mSize = 0;
            T* p = mData + n;
            for (; n != 0; n--) {
                --p;
                p->~T();
            }
            ::operator delete(mData);
        }
    }
    T* mData;
    unsigned int mSize;
    unsigned int mCap;
    void* mAlloc;
};

// inferred: buffer of the reallocation: the elements start at mStart
template <class T>
struct __vec_object_buf_unk : public __vec_object_buf_base_unk<T> {
    __vec_object_buf_unk(void* alloc) : __vec_object_buf_base_unk<T>(alloc), mStart(0) {}
    ~__vec_object_buf_unk() {
        T* first = this->mData + mStart;
        T* last = first + this->mSize;
        while (last > first) {
            (--last)->~T();
        }
        this->mSize = 0;
    }
    T* begin() { return this->mData + mStart; }
    unsigned int mStart;
};

template <class T>
struct __vec_object_unk {
    static void __construct_unk(T* p, const T& x) { new (p) T(x); }

    static void __push_fast_unk(vector<T>& v, unsigned int n, const T& x) {
        new (v.mData + n) T(x);
        v.mSize++;
    }
    static void __alloc_unk(vector<T>& v, __vec_object_buf_unk<T>& buf, unsigned int n) {
        unsigned int cap = v.__grow_cap_unk(v.mSize + n - v.mCap);
        buf.mData = __vec_alloc_sel_unk<T>::alloc(cap);
        buf.mCap = cap;
        buf.mStart = v.mSize;
    }
    static void __alloc_split_unk(vector<T>& v, __vec_object_buf_unk<T>& buf, unsigned int n) {
        __alloc_unk(v, buf, n);
    }
    static void __append_copies_unk(__vec_object_buf_unk<T>& buf, unsigned int n, const T& x) {
        T* p = buf.mStart + buf.mData + buf.mSize;
        for (; n != 0; n--, p++) {
            new (p) T(x);
            buf.mSize++;
        }
    }
    // inferred: moves [first, last) in front of the stored elements, last one first
    static void __push_front_unk(__vec_object_buf_unk<T>& buf, T* first, T* last) {
        T* p = buf.begin();
        while (last > first) {
            --p;
            --last;
            __construct_unk(p, *last);
            buf.mStart--;
            buf.mSize++;
        }
    }
    static void __swap_unk(vector<T>& v, __vec_object_buf_unk<T>& buf) {
        __vec_swap_unk(v.mCap, buf.mCap);
        __vec_swap_unk(v.mData, buf.mData);
        __vec_swap_unk(v.mSize, buf.mSize);
    }
    static void __swap_out_unk(vector<T>& v, __vec_object_buf_unk<T>& buf) {
        __push_front_unk(buf, v.mData, v.mData + v.mSize);
        __swap_unk(v, buf);
    }
    static void __realloc_unk(vector<T>& v, unsigned int n, const T& x) {
        __vec_object_buf_unk<T> buf(&v.mCap);
        __alloc_split_unk(v, buf, n);
        __append_copies_unk(buf, n, x);
        __swap_out_unk(v, buf);
    }
    // inferred: expand_by reads the capacity again (ParseDUID_unk, 0x80579138); it never grows in place
    static void __push_unk(vector<T>& v, const T& x) {
        if (v.mSize < v.mCap) {
            __push_fast_unk(v, v.mSize, x);
        } else if (!v.__expand_by_unk(1)) {
            __realloc_unk(v, 1, x);
        }
    }
    static void __push_back_unk(vector<T>& v, const T& x) { __push_unk(v, x); }
    static void push_back(vector<T>& v, const T& x) { __push_back_unk(v, x); }
};

} // namespace std

#endif
