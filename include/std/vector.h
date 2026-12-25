#ifndef STD_VECTOR_H
#define STD_VECTOR_H

// Partial reconstruction of the MSL C++ vector used by the game.
// Layout inferred from atn::FileList (0x8006BBCC): data pointer, size, capacity.
// The destructor is inlined through three levels (three null checks of `this` at 0x8006BCE4),
// so the storage lives in a base class two levels below vector. Class names are invented.

#include "std/msl_common.h"
#include "std/new.h"

namespace std {

// inferred: the allocator lives at the address of the capacity (empty member of a compressed pair):
// its construct is a weak copy called with that address (0x80542684, 0x80482400)
template <class T>
struct __vec_allocator_unk {
    void construct(T* p, const T& x) { new (p) T(x); }
};

// inferred: assertions of the MSL vector compiled out (they only count for the inlining budget)
#define MSL_VEC_ASSERT_UNK(x) ((void)0)
#define MSL_VEC_ASSERT10_UNK                                                                                      \
    MSL_VEC_ASSERT_UNK(0);                                                                                          \
    MSL_VEC_ASSERT_UNK(0);                                                                                          \
    MSL_VEC_ASSERT_UNK(0);                                                                                          \
    MSL_VEC_ASSERT_UNK(0);                                                                                          \
    MSL_VEC_ASSERT_UNK(0);                                                                                          \
    MSL_VEC_ASSERT_UNK(0);                                                                                          \
    MSL_VEC_ASSERT_UNK(0);                                                                                          \
    MSL_VEC_ASSERT_UNK(0);                                                                                          \
    MSL_VEC_ASSERT_UNK(0);                                                                                          \
    MSL_VEC_ASSERT_UNK(0)

template <class T>
struct __vec_storage_unk {
    __vec_storage_unk() : mData(0), mSize(0), mCap(0) {}
    ~__vec_storage_unk() {
        if (mData != 0) {
            // inferred: not through clear(); with -ipa file the extra inline level swaps the loop
            // registers in atn::FileList::~FileList (0x8006BCE4)
            __shrink_unk(0);
            ::operator delete(mData);
        }
    }
    void clear() {
        unsigned int n = mSize;
        T* p = mData + n;
        // inferred: through a reference, so that `mSize - mSize` is not folded to 0 for elements
        // without a destructor (ShopColor::vf38, 0x80587624)
        unsigned int& size = mSize;
        size -= n;
        for (; n != 0; n--) {
            --p;
            p->~T();
        }
    }

    // inferred: used by atn::FileList::FileList; destroys the elements after `newSize`
    void __shrink_unk(unsigned int newSize) {
        T* p = mData + mSize;
        unsigned int n = mSize - newSize;
        // inferred: through a reference, so that with an empty loop `mSize - mSize` is not folded
        // to 0 (atn::LoadMaterial::~LoadMaterial, 0x80474224)
        unsigned int& size = mSize;
        size -= n;
        for (; n != 0; n--) {
            --p;
            p->~T();
        }
    }

    // inferred: moves [first, last) behind the stored elements as raw bytes (reserve of
    // std::wstring elements in atn::D2A_Message::vf18, 0x801F2A8C)
    void __append_raw_unk(T* first, T* last) {
        unsigned int n = last - first;
        memcpy(mData + mSize, first, n * sizeof(T));
        memset(first, 0, n * sizeof(T));
        mSize += n;
    }
    __vec_allocator_unk<T>& __alloc_unk() { return *(__vec_allocator_unk<T>*)&mCap; }

    T* mData;
    unsigned int mSize;
    unsigned int mCap;
};

// inferred: no destroy loop for float elements (weak copy 0x8000D844, resize 0x8032BE88,
// destructors of the float lists of game/Em203GreaterDaemonRed.cpp, 0x80293BC8)
template <>
inline void __vec_storage_unk<float>::__shrink_unk(unsigned int newSize) {
    unsigned int n = mSize - newSize;
    unsigned int& size = mSize;
    size -= n;
}

// inferred: no destroy loop either when a float vector is cleared (EffectLists_unk::Clear_unk, weak copy
// 0x8048A290)
template <>
inline void __vec_storage_unk<float>::clear() {
    unsigned int n = mSize;
    unsigned int& size = mSize;
    size -= n;
}

// inferred: storage allocation. Pointer, int and float elements share one allocation function in the
// original (its "Memory allocation failure" literal is a single weak @STRING@ object, 0x80775A88,
// referenced by 48 files); other elements use vector<T>::__allocate (one literal per type)
template <class T>
struct __vec_alloc_sel_unk;
struct __vec_word_alloc_unk {
    static void* __allocate(unsigned int n) {
        void* p = ::operator new(n * sizeof(void*));
        if (p == 0) {
            __msl_error("Memory allocation failure");
        }
        return p;
    }
};
template <class T>
struct __vec_alloc_sel_unk<T*> {
    static T** alloc(unsigned int n) { return (T**)__vec_word_alloc_unk::__allocate(n); }
};
template <>
struct __vec_alloc_sel_unk<int> {
    static int* alloc(unsigned int n) { return (int*)__vec_word_alloc_unk::__allocate(n); }
};
template <>
struct __vec_alloc_sel_unk<float> {
    static float* alloc(unsigned int n) { return (float*)__vec_word_alloc_unk::__allocate(n); }
};

// inferred: pointer, int and float elements (the word types of __vec_word_alloc_unk) are copied with
// memmove (vector<int> member of Event::Path, 0x8057E244)
template <class T>
struct __vec_word_unk {
    enum { value = 0 };
};
template <class T>
struct __vec_word_unk<T*> {
    enum { value = 1 };
};
template <>
struct __vec_word_unk<int> {
    enum { value = 1 };
};
template <>
struct __vec_word_unk<float> {
    enum { value = 1 };
};

template <class T>
struct __vec_imp_unk : public __vec_storage_unk<T> {
    ~__vec_imp_unk() {}
    // inferred: MSL dispatches on is_POD (__builtin_is_pod): POD elements are assigned after the size is
    // incremented, as pointers (vector<KrakenCommand_unk>::push_back 0x802D8854); the others are
    // copy-constructed in place (0x80476ED4)
    void __push_fast_unk(unsigned int n, const T& x) {
        if (((__builtin_trivial_members(T) & 7) == 7)) {
            this->mSize = n + 1;
            this->mData[this->mSize - 1] = x;
        } else {
            new (this->mData + n) T(x);
            this->mSize++;
        }
    }
    // inferred: appends n value-initialised elements in place (resize, weak copy 0x8032B314)
    void __append_n_unk(unsigned int n) {
        T x = T();
        T* p = this->mData + this->mSize;
        for (; n != 0; n--, p++) {
            new (p) T(x);
            this->mSize++;
        }
    }
};

// inferred: one more (empty) base level for pointer elements: their destructor tests `this` four
// times, as the MSL one (std::vector<P17MapModelCache_unk> 0x8009F70C, vector<P14MapLocator_unk>)
template <class T>
struct __vec_ptr_base_unk : public __vec_storage_unk<T*> {};

// inferred: pointer elements are stored after the size is incremented (0x800DB3EC)
template <class T>
struct __vec_imp_unk<T*> : public __vec_ptr_base_unk<T> {
    ~__vec_imp_unk() {}
    void __push_fast_unk(unsigned int n, T* const& x) {
        this->mSize = n + 1;
        ((void**)this->mData)[this->mSize - 1] = x;
    }
    void __append_n_unk(unsigned int n) {
        memset(this->mData + this->mSize, 0, n * sizeof(T*));
        this->mSize += n;
    }
};

// inferred: temporary buffer used when push_back reallocates (0x800DB3EC): storage, number of
// elements, capacity, allocator reference and index of the first element. Names invented. The
// destructor lives in a base class: the original tests the buffer address for null before
// destroying it (addic. r3, r1, 0x14), and keeps its fields in memory.
template <class T>
struct __vec_split_base_unk {
    // inferred: the fields are cleared through a word pointer (as in basic_string::__zero): the
    // stores then count as stores through a pointer, and the capacity of the vector, whose address
    // the buffer keeps, is reloaded after them (0x80476ED4)
    __vec_split_base_unk(void* alloc) {
        unsigned int* w = (unsigned int*)this;
        w[0] = 0;
        w[1] = 0;
        w[2] = 0;
        mAlloc = alloc;
    }
    ~__vec_split_base_unk() {
        if (mData != 0) {
            mSize = 0;
            ::operator delete(mData);
        }
    }
    T* mData;
    unsigned int mSize;
    unsigned int mCap;
    void* mAlloc;
};

// inferred: base of the buffer of generic elements: destroys what is left before freeing (dead loop
// after clear, Event/EventParser_unk.cpp 0x80576F70)
template <class T>
struct __vec_split_gbase_unk {
    __vec_split_gbase_unk(void* alloc) {
        unsigned int* w = (unsigned int*)this;
        w[0] = 0;
        w[1] = 0;
        w[2] = 0;
        mAlloc = alloc;
    }
    ~__vec_split_gbase_unk() {
        if (mData != 0) {
            if (__builtin_trivial_members(T) & 1) {
                mSize = 0;
            } else {
                T* p = mData + mSize;
                unsigned int n = mSize;
                mSize = 0;
                for (; n != 0; n--) {
                    --p;
                    p->~T();
                }
            }
            ::operator delete(mData);
        }
    }
    T* mData;
    unsigned int mSize;
    unsigned int mCap;
    void* mAlloc;
};

// inferred: generic elements are copy-constructed one by one (0x80476ED4, 0x104-byte elements); the
// old elements are swapped out with the storage and destroyed by the buffer (0x80576F70)
template <class T>
struct __vec_split_unk : public __vec_split_gbase_unk<T> {
    __vec_split_unk(void* alloc) : __vec_split_gbase_unk<T>(alloc), mStart(0) {}
    ~__vec_split_unk() {
        if (!(__builtin_trivial_members(T) & 1)) {
            __destroy_front_unk();
        }
    }
    // inferred: out of the destructor so that its dead loop (elements without a destructor) stays cheap for
    // the inlining budget (R3) of the constructor of atn::RenderManager (push_back<atn::Light>, 0x800BC874)
    void __destroy_front_unk() {
        T* first = begin();
        T* last = first + this->mSize;
        while (last > first) {
            (--last)->~T();
        }
        this->mSize = 0;
    }
    // inferred: the vector forgets its old elements before the swap only when they have no destructor
    // (otherwise the buffer destroys them, 0x80576F70)
    enum { __clear_src_unk = __builtin_trivial_members(T) & 1 };
    T* begin() { return this->mData + mStart; }
    void push_back(const T& x) {
        if (((__builtin_trivial_members(T) & 7) == 7)) {
            begin()[this->mSize] = x;
            this->mSize++;
        } else {
            __append_n_unk(1, x);
        }
    }
    // inferred: appends n copies of x (push_back)
    void __append_copies_unk(unsigned int n, const T& x) {
        if (((__builtin_trivial_members(T) & 7) == 7)) {
            for (; n != 0; n--) {
                begin()[this->mSize] = x;
                this->mSize++;
            }
        } else {
            __append_n_unk(n, x);
        }
    }
    // inferred: appends n copies of x (resize, weak copy 0x8032B314). The start index is read before the
    // storage (mStart, mSize, then mData: weak copy 0x80544E74, vector<Event::Actor>)
    void __append_n_unk(unsigned int n, const T& x) {
        T* p = mStart + this->mData + this->mSize;
        for (; n != 0; n--, p++) {
            new (p) T(x);
            this->mSize++;
        }
    }
    // inferred: moves [first, last) in front of the stored elements, last one first
    void __push_front_unk(T* first, T* last) {
        // inferred: POD elements, elements with a destructor and elements with a trivial assignment take
        // the loop of resize; the others (assignment of their own, as the asm copy of Vec.h) compare
        // first < last (MWCC then keeps the rotated loop instead of a ctr loop)
        if (((__builtin_trivial_members(T) & 7) == 7) || !(__builtin_trivial_members(T) & 1) ||
            (__builtin_trivial_members(T) & 2)) {
            __push_front_resize_unk(first, last);
            return;
        }
        T* p = mStart + this->mData; // inferred: start index first (registers of p and last in push_back<atn::Vector3>)
        while (first < last) {
            --p;
            --last;
            new (p) T(*last);
            mStart--;
            this->mSize++;
        }
    }
    // inferred: same loop for the reallocation of resize (0x8032B314 keeps the two decrements apart)
    void __push_front_resize_unk(T* first, T* last) {
        T* p = begin();
        while (last > first) {
            --p;
            --last;
            new (p) T(*last);
            mStart--;
            this->mSize++;
        }
    }
    unsigned int mStart;
};

// inferred: pointer elements are stored directly and moved with memcpy (weak copy 0x800DB3EC)
template <class T>
struct __vec_split_unk<T*> : public __vec_split_base_unk<T*> {
    __vec_split_unk(void* alloc) : __vec_split_base_unk<T*>(alloc), mStart(0) {}
    enum { __clear_src_unk = 1 };
    T** begin() { return this->mData + mStart; }
    // inferred: appends n null pointers (resize, 0x801FFA04)
    void __append_n_unk(unsigned int n, T* const&) {
        memset(begin() + this->mSize, 0, n * sizeof(T*));
        this->mSize += n;
    }
    void push_back(T* const& x) {
        begin()[this->mSize] = x;
        this->mSize++;
    }
    void __append_copies_unk(unsigned int n, T* const& x) {
        for (; n != 0; n--) {
            begin()[this->mSize] = x;
            this->mSize++;
        }
    }
    // inferred: moves [first, last) in front of the stored elements
    void __push_front_resize_unk(T** first, T** last) { __push_front_unk(first, last); }
    void __push_front_unk(T** first, T** last) {
        // inferred: a byte difference; `last - first` would fold to the size (0x800DB3EC computes
        // (data + size) - data)
        unsigned int n = ((char*)last - (char*)first) / (int)sizeof(T*);
        mStart -= n;
        memcpy(this->mData + mStart, first, n * sizeof(T*));
        memset(first, 0, n * sizeof(T*));
        this->mSize += n;
    }
    unsigned int mStart;
};

// inferred: int elements take the same path as pointers (ChaserNpc::ChaserNpc, 0x801805A4)
template <>
struct __vec_imp_unk<int> : public __vec_storage_unk<int> {
    ~__vec_imp_unk() {}
    void __push_fast_unk(unsigned int n, const int& x) {
        this->mSize = n + 1;
        this->mData[this->mSize - 1] = x;
    }
};

template <>
struct __vec_split_unk<int> : public __vec_split_base_unk<int> {
    __vec_split_unk(void* alloc) : __vec_split_base_unk<int>(alloc), mStart(0) {}
    // inferred: the elements are dropped first (the size is cleared twice; weak copy 0x80014250 of
    // Event/Puppeteer_CharaTask, also in the exception table of std::__locale_imp::replace)
    ~__vec_split_unk() { this->mSize = 0; }
    enum { __clear_src_unk = 1 };
    int* begin() { return this->mData + mStart; }
    void push_back(const int& x) {
        begin()[this->mSize] = x;
        this->mSize++;
    }
    void __append_copies_unk(unsigned int n, const int& x) {
        for (; n != 0; n--) {
            push_back(x);
        }
    }
    void __push_front_resize_unk(int* first, int* last) { __push_front_unk(first, last); }
    void __push_front_unk(int* first, int* last) {
        unsigned int n = ((char*)last - (char*)first) / (int)sizeof(int);
        mStart -= n;
        memcpy(this->mData + mStart, first, n * sizeof(int));
        memset(first, 0, n * sizeof(int));
        this->mSize += n;
    }
    unsigned int mStart;
};

// inferred: float elements are moved as raw words like int (resize 0x8032BE88, constructor 0x8032B6F8)
template <>
struct __vec_imp_unk<float> : public __vec_storage_unk<float> {
    ~__vec_imp_unk() {}
    // inferred: the element is copied as a raw word too (lwz/stw in vector<float>::push_back 0x800DB3EC)
    void __push_fast_unk(unsigned int n, const float& x) {
        this->mSize = n + 1;
        ((unsigned int*)this->mData)[this->mSize - 1] = *(const unsigned int*)&x;
    }
    void __append_n_unk(unsigned int n) {
        memset(this->mData + this->mSize, 0, n * sizeof(float));
        this->mSize += n;
    }
};

template <>
struct __vec_split_unk<float> : public __vec_split_base_unk<float> {
    __vec_split_unk(void* alloc) : __vec_split_base_unk<float>(alloc), mStart(0) {}
    enum { __clear_src_unk = 1 };
    float* begin() { return this->mData + mStart; }
    void push_back(const float& x) {
        ((unsigned int*)begin())[this->mSize] = *(const unsigned int*)&x;
        this->mSize++;
    }
    void __append_copies_unk(unsigned int n, const float& x) {
        for (; n != 0; n--) {
            push_back(x);
        }
    }
    void __append_n_unk(unsigned int n, const float&) {
        memset(begin() + this->mSize, 0, n * sizeof(float));
        this->mSize += n;
    }
    void __push_front_resize_unk(float* first, float* last) { __push_front_unk(first, last); }
    void __push_front_unk(float* first, float* last) {
        unsigned int n = ((char*)last - (char*)first) / (int)sizeof(float);
        mStart -= n;
        memcpy(this->mData + mStart, first, n * sizeof(float));
        memset(first, 0, n * sizeof(float));
        this->mSize += n;
    }
    unsigned int mStart;
};

// inferred: temporary buffer of vector<T*>::reserve (0x800C3834): {data, size, capacity}; the
// elements are moved as raw bytes and the size is cleared before the storage is freed
template <class T>
struct __vec_raw_buf_unk {
    __vec_raw_buf_unk() : mData(0), mSize(0), mCap(0) {}
    ~__vec_raw_buf_unk() {
        if (mData != 0) {
            mSize = 0;
            ::operator delete(mData);
        }
    }
    void __append_raw_unk(T* first, T* last) {
        unsigned int n = ((char*)last - (char*)first) / (int)sizeof(T);
        memcpy(mData + mSize, first, n * sizeof(T));
        memset(first, 0, n * sizeof(T));
        mSize += n;
    }
    T* mData;
    unsigned int mSize;
    unsigned int mCap;
};

template <class T>
inline void __vec_swap_unk(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}

template <class T>
inline const T& __vec_max_unk(const T& a, const T& b) {
    return (a < b) ? b : a;
}

template <class T>
class vector : public __vec_imp_unk<T> {
public:
    typedef unsigned int size_type;
    vector() {}
    // declared only (boost::offset_separator, never used by the game)
    vector(size_type, const T&);
    // inferred: weak copy 0x8032B6F8 (float elements)
    explicit vector(size_type n);
    void __init_n_unk(size_type n);
    // inferred: declarations without parameter names (each name takes an @N in every unit)
    template <class Iterator> vector(Iterator, Iterator);
    // inferred: weak copies 0x80513D34 and 0x80513EC4 (game/NewCampPartsGmk.cpp)
    // inferred: the release-mode assertions of the copy only count for the inlining budget (R3): without
    // them the copy constructors of Event::Path (0x8057DC38) and Event::Actor are cheaper than in the
    // original, push_back<Path> takes its candidates and Event::Actor inlines the copies of its members
    // (Event/EventParser_unk ParsePATH_unk, Event/Sequence DataList_unk<Actor>::Add_unk)
    vector(const vector& x) {
        MSL_VEC_ASSERT10_UNK;
        MSL_VEC_ASSERT10_UNK;
        // inferred: word elements (the POD implementation of MSL) go through one more inline level: with it
        // the registers of the count and of the new storage come out as in the original (IntVector_unk copy,
        // 0x805444C0)
        if (__vec_word_unk<T>::value) {
            __copy_init_unk(x.mData, x.mData + x.mSize);
        } else {
            __init_unk(x.mData, x.mData + x.mSize);
        }
    }
    void __copy_init_unk(const T* first, const T* last) {
        __init_unk(first, last);
    }
    ~vector() {}
    // inferred: weak copies 0x8052E980 (atn::Light) and 0x8052EEBC (atn::Camera), first used by
    // game/NewCampTask.cpp (the copy of an atn::Scene); defined in std/vector_assign.h (only included by
    // that file: a body here takes @N labels in every unit that includes this header)
    vector& operator=(const vector&);

    T* begin() { return this->mData; }
    T* end() { return this->mData + this->mSize; }
    size_type size() const { return this->mSize; }
    size_type capacity() const { return this->mCap; }
    // inferred: weak copy 0x80120C20 (game/MotionCommand_unk.cpp)
    bool empty() const { return this->mSize == 0; }
    T& operator[](size_type i) { return this->mData[i]; }
    const T& operator[](size_type i) const { return this->mData[i]; }
    // inferred: weak copy 0x800DB3D4 (atn/TextAnimation.cpp)
    T& back() { return this->mData[this->mSize - 1]; }
    size_type max_size() const { return size_type(-1) / sizeof(T); }
    // inferred: weak copies of size 0x2F4 for pointer elements (0x800DB3EC, 0x80244CCC, ...),
    // inlined in atn::LoadMaterial::vf0C (0x804742F4). Defined out of the class and split into
    // small out-of-class helpers: a function that is not declared inline is still inlined by
    // `-inline auto` when it has at most about 13 statements, and its literals go to the file pool
    // (the three "vector length error" messages share one address, as in the original).
    // NONMATCHING (weak copy 0x800DB3EC, 98.7%): the original copies the float element as a word
    // (lwz/stwx); the size/capacity registers come out right through __push_unk (see its comment).
    // inferred: in MSL these three are defined in the class: the copies go in the order of use, not at the end of the file, and
    // the string of __allocate goes in its place (game/GameUI 0x803D73C8, 0x8078C5FC). Only for the units that ask for it: the
    // specializations of push_back in a .cpp need the definitions out of the class
#ifdef STD_VECTOR_PUSH_IN_CLASS_UNK
    void push_back(const T& x) {
        size_type n = size();
        this->__push_unk(n, x);
    }
#else
    void push_back(const T& x);
#endif
#ifdef STD_VECTOR_PUSH_IN_CLASS_UNK
    void __push_unk(size_type n, const T& x) {
        size_type c = this->mCap;
        if (n < c) {
            this->__push_fast_unk(n, x);
            return;
        }
        __expand_by_cap_unk(1, c);
        __insert_realloc_unk(1, x);
    }
#else
    void __push_unk(size_type, const T&);
#endif
    void __expand_by_cap_unk(size_type, size_type);
    void __push_back_slow_unk(const T&);
    bool __expand_by_unk(size_type);
#ifdef STD_VECTOR_PUSH_IN_CLASS_UNK
    void __insert_realloc_unk(size_type n, const T& x) {
        __vec_split_unk<T> buf(&this->mCap);
        __vec_grow_sel_unk<T>::__alloc_split_unk(*this, buf, n);
        buf.__append_copies_unk(n, x);
        __swap_out_unk(buf);
    }
#else
    void __insert_realloc_unk(size_type, const T&);
#endif
    // inferred: erase of a POD element, moving the next ones with memmove (inlined in
    // Event::Manager::fn_80485028, 0x80485090)
    T* erase(T* pos) {
        memmove(pos, pos + 1, (this->mData + this->mSize - pos - 1) * sizeof(T));
        this->mSize--;
        return pos;
    }
    // inferred: inlined in atn::D2A_Message::vf18 (0x801F2A8C, std::wstring elements); pointer
    // elements take another buffer (atn::SequenceHolder::SequenceHolder, 0x800C3834)
    void reserve(size_type n) { __reserve_unk(n, (T*)0); }
    // inferred: inlined in the d2anime loader (0x801FFA04, float* elements): new elements are
    // zeroed, removed ones are dropped through __shrink_unk
    // inferred: one inline level more than the growth (MSL resize(n) forwards; the weak copies 0x8032B314 and
    // 0x8032BE88 have the stack slots of the growth temporaries of an inlined resize)
    void resize(size_type n) { __resize_unk(n); }
    void __resize_unk(size_type n) {
        if (n > this->mSize) {
            __append_unk(n - this->mSize);
        } else if (n < this->mSize) {
            this->__shrink_unk(n);
        }
    }
    // inferred: reserve with a length check, elements moved as raw bytes (atn/Xsca_unk 0x805BD4B8,
    // 8-byte entries); the check is out of the class so that its message goes to the file pool
    void __reserve_checked_unk(size_type n) {
        if (n > this->mCap) {
            __vec_raw_buf_unk<T> buf;
            __check_length_unk(n);
            buf.mData = __vec_alloc_sel_unk<T>::alloc(n);
            buf.mCap = n;
            buf.__append_raw_unk(this->mData, this->mData + this->mSize);
            this->mSize = 0;
            __vec_swap_unk(this->mCap, buf.mCap);
            __vec_swap_unk(this->mData, buf.mData);
            __vec_swap_unk(this->mSize, buf.mSize);
        }
    }
    void __check_length_unk(size_type n);
    template <class U>
    void __reserve_unk(size_type n, U**) {
        if (this->mCap < n) {
            __vec_raw_buf_unk<T> buf;
            buf.mData = __vec_alloc_sel_unk<T>::alloc(n);
            buf.mCap = n;
            buf.__append_raw_unk(this->mData, this->mData + this->mSize);
            this->mSize = 0;
            __vec_swap_unk(this->mCap, buf.mCap);
            __vec_swap_unk(this->mData, buf.mData);
            __vec_swap_unk(this->mSize, buf.mSize);
        }
    }
    template <class U>
    void __reserve_unk(size_type n, U*) {
        if (this->mCap < n) {
            __vec_storage_unk<T> buf;
            buf.mData = __vec_alloc_sel_unk<T>::alloc(n);
            buf.mCap = n;
            buf.__append_raw_unk(this->mData, this->mData + this->mSize);
            __vec_swap_unk(this->mCap, buf.mCap);
            __vec_swap_unk(this->mData, buf.mData);
            __vec_swap_unk(this->mSize, buf.mSize);
        }
    }

    // inferred: insertion of one element (weak copy 0x800C507C, 8-byte elements of atn/Shader_unk);
    // the out-of-line helper takes a flag by reference.
    // NONMATCHING (0x800C507C 98.0%, 0x8058A3AC 99.3%): registers of the capacity and of the new storage
    T* insert(T* pos, const T& x) {
        bool flag = false;
        return __insert_one_unk(pos, x, flag);
    }
    T* __insert_one_unk(T* pos, const T& x, const bool& flag);

private:
    // inferred: growth of resize (0x801FFA04, pointer elements); the length check is defined out
    // of the class (its "vector length error" goes to the file pool) and auto-inlined
    void __append_unk(size_type n) {
        if (n > this->mCap || this->mSize > this->mCap - n) {
            // inferred: the sum goes through a helper (0x8032B314 adds size + n in that order)
            __check_grow_unk(__vec_sum_unk(this, n) - this->mCap);
            __recommend_cap_unk(size() + n);
        } else {
            this->__append_n_unk(n);
            return;
        }
        __vec_split_unk<T> buf(&this->mCap);
        size_type cap = __grow_cap_unk(this->mSize + n - this->mCap);
        buf.mData = __vec_alloc_sel_unk<T>::alloc(cap);
        buf.mCap = cap;
        buf.mStart = this->mSize;
        buf.__append_n_unk(n, T());
        __swap_out_resize_unk(buf);
    }
    // inferred: reallocation of resize; float elements reach it through a separate inline level
    // (0x8032BE88 keeps the capacity of the dead __recommend_cap_unk in another register)
    void __append_realloc_unk(size_type n) {
        __vec_split_unk<T> buf(&this->mCap);
        size_type cap = __grow_cap_unk(this->mSize + n - this->mCap);
        buf.mData = __vec_alloc_sel_unk<T>::alloc(cap);
        buf.mCap = cap;
        buf.mStart = this->mSize;
        buf.__append_n_unk(n, T());
        __swap_out_unk(buf);
    }
    friend size_type __vec_sum_unk(const vector* v, size_type n) { return v->mSize + n; }
    void __check_grow_unk(size_type);
    void __check_append_unk(size_type);
    void __init_unk(const T* first, const T* last);
    // inferred: copies [first, last) behind the stored elements: scalar elements with memmove (copy of
    // a vector<int> in the copy constructor of Event::Path, 0x8057E244), the others one by one
    // inferred: count of a range as a long (distance of MSL): its division is not shared with the one of
    // __init_unk, only the subtraction (IntVector_unk copy, 0x805444C0)
    static long __dist_unk(const T* first, const T* last) {
        return last - first;
    }
    void __construct_at_end_unk(const T*& first, const T* const& last) {
        if (__vec_word_unk<T>::value) {
            memmove(this->mData + this->mSize, first, (last - first) * sizeof(T));
            this->mSize += __dist_unk(first, last);
        } else {
            T* p = this->mData + this->mSize;
            for (; first != last; ++first, ++p) {
                new (p) T(*first);
                ++this->mSize;
            }
        }
    }
    // inferred: dead growth of expand_by, with the n of expand_by by reference: the original drops it
    // whole (no stack slot, compares against 1 left) when push_back is inlined in a loop (Em301LShade
    // fn_802D6004, Event/Manager fn_80484088) and keeps the 1 on the stack otherwise (lights of Event/Manager)
    size_type __recommend_ref_unk(const size_type& n) {
        size_type cap = this->mCap;
        if (cap < max_size() / 3) {
            cap += __vec_max_unk(size_type((cap + 1) * 3 / 5), n);
        } else if (cap < max_size() / 3 * 2) {
            cap += __vec_max_unk(size_type((cap + 1) / 2), n);
        } else {
            cap = max_size();
        }
        return cap;
    }
    // inferred: same as __recommend_ref_unk, from a capacity already read (push_back)
    size_type __recommend_from_unk(size_type cap, const size_type& n) {
        if (cap < max_size() / 3) {
            cap += __vec_max_unk(size_type((cap + 1) * 3 / 5), n);
        } else if (cap < max_size() / 3 * 2) {
            cap += __vec_max_unk(size_type((cap + 1) / 2), n);
        } else {
            cap = max_size();
        }
        return cap;
    }
    // inferred: growth without the length checks; push_back computes it once for one element and drops the
    // result (dead code that stays when push_back is inlined into a large function, CrowdManager 0x801EB188)
    size_type __recommend_unk(size_type n) {
        size_type cap = this->mCap;
        if (cap < max_size() / 3) {
            cap += __vec_max_unk(size_type((cap + 1) * 3 / 5), n);
        } else if (cap < max_size() / 3 * 2) {
            cap += __vec_max_unk(size_type((cap + 1) / 2), n);
        } else {
            cap = max_size();
        }
        return cap;
    }
    // inferred: same as __recommend_unk, reading the capacity through capacity() (dead code of resize,
    // 0x8032B314)
    size_type __recommend_cap_unk(size_type n) {
        size_type cap = capacity();
        if (cap < max_size() / 3) {
            cap += __vec_max_unk(size_type((cap + 1) * 3 / 5), n);
        } else if (cap < max_size() / 3 * 2) {
            cap += __vec_max_unk(size_type((cap + 1) / 2), n);
        } else {
            cap = max_size();
        }
        return cap;
    }
    // inferred: allocation of the temporary buffer (split off so that push_back stays within the
    // auto-inline limit)
    void __vec_set_buf_unk(__vec_split_unk<T>& buf, size_type cap) {
        buf.mData = __vec_alloc_sel_unk<T>::alloc(cap);
        buf.mCap = cap;
        buf.mStart = this->mSize;
    }
    void __swap_out_resize_unk(__vec_split_unk<T>& buf) {
        buf.__push_front_resize_unk(this->mData, this->mData + this->mSize);
        this->mSize = 0;
        __vec_swap_unk(this->mCap, buf.mCap);
        __vec_swap_unk(this->mData, buf.mData);
        __vec_swap_unk(this->mSize, buf.mSize);
    }
    void __swap_out_unk(__vec_split_unk<T>& buf) {
        buf.__push_front_unk(this->mData, this->mData + this->mSize);
        if (__vec_split_unk<T>::__clear_src_unk) {
            this->mSize = 0;
        }
        __vec_swap_unk(this->mCap, buf.mCap);
        __vec_swap_unk(this->mData, buf.mData);
        // inferred: the size of a cleared vector is moved, not swapped: the original stores the 0 it
        // knows into the buffer without reloading the size (atn/ShaderManager_unk fn_800C5644)
        if (__vec_split_unk<T>::__clear_src_unk) {
            this->mSize = buf.mSize;
            buf.mSize = 0;
        } else {
            __vec_swap_unk(this->mSize, buf.mSize);
        }
    }
public:
    size_type __grow_cap_unk(size_type n);
    // inferred: allocation of the buffer of realloc for pointer, int and float elements (see __vec_grow_sel_unk)
    void __alloc_split_unk(__vec_split_unk<T>& buf, size_type n) {
        size_type cap = __grow_cap_unk(this->mSize + n - this->mCap);
        buf.mData = __vec_alloc_sel_unk<T>::alloc(cap);
        buf.mCap = cap;
        buf.mStart = this->mSize;
    }
    // inferred: also used directly by the weak copy 0x8032B6F8 (game/Em403WarLion.cpp)
    static T* __allocate(size_type n) {
        T* p = (T*)::operator new(n * sizeof(T));
        if (p == 0) {
            __msl_error("Memory allocation failure");
        }
        return p;
    }
};

template <class T>
struct __vec_alloc_sel_unk {
    static T* alloc(unsigned int n) { return vector<T>::__allocate(n); }
};

// inferred: each inline level reverses the stack slots of the callee (docs/trucos-mwcc.md): the slots of
// __grow_cap_unk (n, then the two max temporaries) come out as in the original with one more level for
// generic elements (ColorF_unk push_back 0x8000DE44: n at 0x8; KrakenCommand_unk 0x802D8854) and one level
// less for pointer, int and float elements (vector<int>::push_back, n at 0x10): an even number of levels
// (two) for those
template <class T>
struct __vec_grow_sel_unk {
    static void __alloc_split_unk(vector<T>& v, __vec_split_unk<T>& buf, unsigned int n) {
        unsigned int cap = v.__grow_cap_unk(v.mSize + n - v.mCap);
        buf.mData = __vec_alloc_sel_unk<T>::alloc(cap);
        buf.mCap = cap;
        buf.mStart = v.mSize;
    }
};
template <class T>
struct __vec_grow_sel_unk<T*> {
    static void __alloc_split_unk(vector<T*>& v, __vec_split_unk<T*>& buf, unsigned int n) {
        v.__alloc_split_unk(buf, n);
    }
};
template <>
struct __vec_grow_sel_unk<int> {
    static void __alloc_split_unk(vector<int>& v, __vec_split_unk<int>& buf, unsigned int n) {
        v.__alloc_split_unk(buf, n);
    }
};
template <>
struct __vec_grow_sel_unk<float> {
    static void __alloc_split_unk(vector<float>& v, __vec_split_unk<float>& buf, unsigned int n) {
        v.__alloc_split_unk(buf, n);
    }
};

// inferred: expand_by with the capacity already read by push_back (its growth is dead code; n is taken by
// reference, so it keeps a stack slot in some copies, MapPartsBase push_back<atn::AABB_unk>)
template <class T>
void vector<T>::__expand_by_cap_unk(size_type n, size_type c) {
    if (n > max_size() - c) {
        __msl_error("vector length error");
    }
    __recommend_from_unk(c, n);
}

// inferred: the size is read in push_back and the capacity one inline level below, and the length check of
// the growth uses that capacity: with the size and the capacity in the same function (or the capacity
// re-read by the check, a common subexpression) the registers of the two come out swapped either in the
// inlined copies (~73 sites, ChaserNpc::ChaserNpc 0x801805A4) or in the weak copies (0x800DB3EC). The size is
// read through size(): with a plain member read the registers alternate with the depth of inlining of push_back
// in the caller (right at 1 and 3, swapped at 2: D2AMpMenuFriend fn_804B7F88 0x804B7F88)
#ifndef STD_VECTOR_PUSH_IN_CLASS_UNK
template <class T>
void vector<T>::push_back(const T& x) {
    size_type n = size();
    this->__push_unk(n, x);
}
#endif

#ifndef STD_VECTOR_PUSH_IN_CLASS_UNK
template <class T>
void vector<T>::__push_unk(size_type n, const T& x) {
    size_type c = this->mCap;
    if (n < c) {
        this->__push_fast_unk(n, x);
        return;
    }
    __expand_by_cap_unk(1, c);
    __insert_realloc_unk(1, x);
}
#endif

// inferred: slow path of the push_back specializations of include/Event/EventVector_unk.h and src/Event/Manager.cpp
// (0x805428A8; Event/Manager fn_80481B9C calls expand_by 0x8049003C, construct 0x80482400 and realloc
// 0x80490098). The size is incremented after the call (0x804823C0); it fits in the budget of the constructor
// of atn::RenderManager (0x800BC874) since the dead loop of ~__vec_split_unk is out of line
template <class T>
void vector<T>::__push_back_slow_unk(const T& x) {
    if (__expand_by_unk(1)) {
        this->__alloc_unk().construct(this->mData + this->mSize, x);
        ++this->mSize;
    } else {
        __insert_realloc_unk(1, x);
    }
}

#ifndef STD_VECTOR_PUSH_IN_CLASS_UNK
template <class T>
void vector<T>::__insert_realloc_unk(size_type n, const T& x) {
    __vec_split_unk<T> buf(&this->mCap);
    __vec_grow_sel_unk<T>::__alloc_split_unk(*this, buf, n);
    buf.__append_copies_unk(n, x);
    __swap_out_unk(buf);
}
#endif

// inferred: __copy_backward/__copy of MSL for the generic elements of insert (the in-place path and the two
// copies of the reallocation; the copies of the reallocation are unrolled through them, 0x800C507C)
template <class T>
inline T* __vec_copy_backward_unk(T* first, T* last, T* result) {
    while (last > first) {
        *--result = *--last;
    }
    return result;
}
template <class T>
inline T* __vec_copy_unk(T* first, T* last, T* result) {
    for (; first < last; ++first, ++result) {
        *result = *first;
    }
    return result;
}

template <class T>
T* vector<T>::__insert_one_unk(T* pos, const T& x, const bool& flag) {
    // inferred: pointer, int and float elements move with memmove (the __copy/__copy_backward of MSL for POD
    // ranges written in place: a new function with named parameters here takes @N labels in every unit that
    // includes this header) and the dead growth check of expand_by comes before the in-place path
    // (vector<Em316LaserSphere*>, weak copy 0x8031ACC0)
    // NONMATCHING (0x8031ACC0, 99.66%): registers of the capacity in the dead check and of the copy of the
    // first part (~25 variants)
    if (__vec_word_unk<T>::value) {
        if (this->mSize < this->mCap || __expand_by_unk(1)) {
            T* last = this->mData + this->mSize;
            const T* px = &x;
            if (pos <= px && px < last) {
                px++;
            }
            this->mSize++;
            {
                unsigned int n = last - pos;
                T* result = last + 1;
                result -= n;
                memmove(result, pos, n * sizeof(T));
            }
            *pos = *px;
        } else {
            T* old = this->mData;
            size_type idx = pos - old;
            size_type cap = __grow_cap_unk(1);
            T* p = __vec_alloc_sel_unk<T>::alloc(cap);
            this->mData = p;
            this->mCap = cap;
            p[idx] = x;
            if (old != 0) {
                T* dst = this->mData;
                unsigned int n = (old + idx) - old;
                memmove(dst, old, n * sizeof(T));
                T* src = old + idx;
                memmove(dst + n + 1, src, (unsigned int)((old + this->mSize) - src) * sizeof(T));
                ::operator delete(old);
            }
            this->mSize++;
            pos = this->mData + idx;
        }
        return pos;
    }
    if (this->mSize < this->mCap || __expand_by_unk(1)) {
        T* last = this->mData + this->mSize;
        const T* px = &x;
        if (pos <= px && px < last) {
            px++;
        }
        this->mSize++;
        __vec_copy_backward_unk(pos, last, last + 1);
        *pos = *px;
    } else {
        T* old = this->mData;
        size_type idx = pos - old;
        size_type cap = __grow_cap_unk(1);
        T* p = __vec_alloc_sel_unk<T>::alloc(cap);
        this->mData = p;
        this->mCap = cap;
        p[idx] = x;
        if (old != 0) {
            T* dst = __vec_copy_unk(old, old + idx, this->mData);
            __vec_copy_unk(old + idx, old + this->mSize, dst + 1);
            ::operator delete(old);
        }
        this->mSize++;
        pos = this->mData + idx;
    }
    return pos;
}

template <class T>
void vector<T>::__check_length_unk(size_type n) {
    if (n > max_size()) {
        __msl_error("vector length error");
    }
}

template <class T>
void vector<T>::__check_grow_unk(size_type n) {
    if (n > max_size() - capacity()) {
        __msl_error("vector length error");
    }
}

template <class T>
void vector<T>::__check_append_unk(size_type n) {
    if (max_size() - this->mCap < this->mSize + n) {
        __msl_error("vector length error");
    }
}

// inferred: vector of n value-initialised elements (weak copy 0x8032B6F8, float elements)
template <class T>
vector<T>::vector(size_type n) {
    __init_n_unk(n);
}

// inferred: body of vector(n); out of the class so that its message goes to the file pool
template <class T>
void vector<T>::__init_n_unk(size_type n) {
    if (n != 0) {
        if (n > max_size()) {
            __msl_error("vector length error");
        }
        this->mData = __vec_alloc_sel_unk<T>::alloc(n);
        this->mCap = n;
        this->__append_n_unk(n);
    }
}

// inferred: copy of a range into an empty vector (names invented)
template <class T>
void vector<T>::__init_unk(const T* first, const T* last) {
    size_type n = last - first;
    if (n != 0) {
        if (n > max_size()) {
            __msl_error("vector length error");
        }
        this->mData = __vec_alloc_sel_unk<T>::alloc(n);
        this->mCap = n;
        __construct_at_end_unk(first, last);
    }
}

template <class T>
typename vector<T>::size_type vector<T>::__grow_cap_unk(size_type n) {
    if (n > max_size() - this->mCap) {
        __msl_error("vector length error");
    }
    size_type cap = this->mCap;
    if (cap < max_size() / 3) {
        cap += __vec_max_unk(size_type((cap + 1) * 3 / 5), n);
    } else if (cap < max_size() / 3 * 2) {
        cap += __vec_max_unk(size_type((cap + 1) / 2), n);
    } else {
        cap = max_size();
    }
    if (cap > max_size()) {
        __msl_error("vector length error");
    }
    return cap;
}

template <class T>
bool vector<T>::__expand_by_unk(size_type n) {
    if (n > max_size() - this->mCap) {
        __msl_error("vector length error");
    }
    __recommend_ref_unk(n);
    return false;
}

// inferred: resize of float elements (weak copy 0x8032BE88)
template <>
inline void vector<float>::__append_unk(size_type n) {
    if (n > this->mCap || this->mSize > this->mCap - n) {
        __check_grow_unk(__vec_sum_unk(this, n) - this->mCap);
        __recommend_cap_unk(size() + n);
    } else {
        this->__append_n_unk(n);
        return;
    }
    __append_realloc_unk(n);
}

} // namespace std

#endif
