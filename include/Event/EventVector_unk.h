#ifndef EVENT_EVENTVECTOR_UNK_H
#define EVENT_EVENTVECTOR_UNK_H

// inferred: reallocation of push_back for the vectors of Event::Actor and Event::Path. The original calls the
// growth (0x80544650/0x80544748), the storage of the buffer with the length check of the new capacity
// (0x80545C3C/0x80545B90), the copies and the move of the old elements (0x80545084/0x805455CC) one by one
// from the slow path (DataList_unk<Actor>::Add_unk 0x80543108, ParseACID_unk 0x8057B4A0, push_back<Path>
// 0x8057DB14), while the generic code of std/vector.h allocates the buffer in one helper. Only included by
// Event/Sequence.cpp and Event/EventParser_unk.cpp (the only users of these two push_back): a template body
// in std/vector.h takes @N labels in every unit that includes it. Names invented.

#include "atn/ReleaseAssert_unk.h"
#include "Event/Path.h"
#include "Event/Actor.h"
#include "Event/Sequence.h"
#include "std/vector.h"

namespace std {

// inferred: one class per step: the weak copies come out grouped by class (0x80544650-0x80545CE4).
template <class T>
struct __vec_event_reserve_unk {
    // inferred: the first argument (the new size) is not used
    static void __reserve_unk(__vec_split_gbase_unk<T>& buf, unsigned int, unsigned int cap);
};
// inferred: buffer of the reallocation (__split_buffer of MSL): the start index, the copies and the move are its own
// members (their weak copies come out together, 0x80544840-0x80545B8F). As __vec_split_unk of std/vector.h
template <class T>
struct __vec_event_buf_unk : public __vec_split_gbase_unk<T> {
    __vec_event_buf_unk(void* alloc) : __vec_split_gbase_unk<T>(alloc), mStart(0) {}
    ~__vec_event_buf_unk() { __destroy_front_unk(); }
    void __destroy_front_unk() {
        T* first = begin();
        T* last = first + this->mSize;
        while (last > first) {
            (--last)->~T();
        }
        this->mSize = 0;
    }
    T* begin() { return this->mData + mStart; }
    void __append_copies_unk(unsigned int n, const T& x) { __append_n_unk(n, x); }
    void __append_n_unk(unsigned int n, const T& x) {
        T* p = mStart + this->mData + this->mSize;
        for (; n != 0; n--, p++) {
            new (p) T(x);
            this->mSize++;
        }
    }
    void __push_front_unk(T* first, T* last);
    void __push_front_loop_unk(T* first, T* last);
    unsigned int mStart;
};
template <class T>
struct __vec_event_grow_unk {
    static unsigned int __grow_by_unk(vector<T>& v, unsigned int n);
};
template <class T>
struct __vec_event_unk {
    static void __realloc_unk(vector<T>& v, unsigned int n, const T& x);
    static void __reserve_more_unk(vector<T>& v, unsigned int n);
};

// inferred: growth without the length check of the new capacity
template <class T>
unsigned int __vec_event_grow_unk<T>::__grow_by_unk(vector<T>& v, unsigned int n) {
    if (n > v.max_size() - v.mCap) {
        __msl_error("vector length error");
    }
    unsigned int cap = v.mCap;
    if (cap < v.max_size() / 3) {
        cap += __vec_max_unk((unsigned int)((cap + 1) * 3 / 5), n);
    } else if (cap < v.max_size() / 3 * 2) {
        cap += __vec_max_unk((unsigned int)((cap + 1) / 2), n);
    } else {
        cap = v.max_size();
    }
    return cap;
}

// codegen: the assertions only count for the inlining budget (R5 of docs/inlining.md: without them the
// function is small enough to be inlined into the slow path)
template <class T>
void __vec_event_reserve_unk<T>::__reserve_unk(__vec_split_gbase_unk<T>& buf, unsigned int, unsigned int cap) {
    RELEASE_ASSERT_UNK;
    RELEASE_ASSERT_UNK;
    RELEASE_ASSERT_UNK;
    RELEASE_ASSERT_UNK;
    if (cap > (unsigned int)-1 / sizeof(T)) {
        __msl_error("vector length error");
    }
    buf.mData = __vec_alloc_sel_unk<T>::alloc(cap);
    buf.mCap = cap;
}

// inferred: moves the old elements in front of the copies, last one first (comparing first < last)
template <class T>
void __vec_event_buf_unk<T>::__push_front_unk(T* first, T* last) {
    __push_front_loop_unk(first, last);
}

template <class T>
void __vec_event_buf_unk<T>::__push_front_loop_unk(T* first, T* last) {
    T* p = begin();
    while (first < last) {
        --p;
        --last;
        new (p) T(*last);
        mStart--;
        this->mSize++;
    }
}

// codegen: only for DataList_unk<Path>::AddSlow_unk of Event/Sequence.cpp (a function that the linker removes): the
// reallocation without new elements. The assertions only count for the inlining budget (the growth, the storage and the
// move are called, as in __realloc_unk)
template <class T>
void __vec_event_unk<T>::__reserve_more_unk(vector<T>& v, unsigned int n) {
    RELEASE_ASSERT10_UNK;
    RELEASE_ASSERT10_UNK;
    RELEASE_ASSERT10_UNK;
    RELEASE_ASSERT10_UNK;
    RELEASE_ASSERT10_UNK;
    __vec_event_buf_unk<T> buf(&v.mCap);
    unsigned int cap = __vec_event_grow_unk<T>::__grow_by_unk(v, v.mSize + n - v.mCap);
    __vec_event_reserve_unk<T>::__reserve_unk(buf, v.mSize + n, cap);
    buf.mStart = v.mSize;
    buf.__push_front_unk(v.mData, v.mData + v.mSize);
    __vec_swap_unk(v.mCap, buf.mCap);
    __vec_swap_unk(v.mData, buf.mData);
    __vec_swap_unk(v.mSize, buf.mSize);
}

template <class T>
void __vec_event_unk<T>::__realloc_unk(vector<T>& v, unsigned int n, const T& x) {
    __vec_event_buf_unk<T> buf(&v.mCap);
    unsigned int cap = __vec_event_grow_unk<T>::__grow_by_unk(v, v.mSize + n - v.mCap);
    __vec_event_reserve_unk<T>::__reserve_unk(buf, v.mSize + n, cap);
    buf.mStart = v.mSize;
    buf.__append_copies_unk(n, x);
    buf.__push_front_unk(v.mData, v.mData + v.mSize);
    __vec_swap_unk(v.mCap, buf.mCap);
    __vec_swap_unk(v.mData, buf.mData);
    __vec_swap_unk(v.mSize, buf.mSize);
}

// inferred: the destructor of the buffer counts the elements before taking the end pointer (weak copies
// 0x80544840 Event::Actor and 0x80545290 Event::Path; the generic order of std/vector.h suits the other element
// types, Event/EventParser_unk ParseMOID_unk...)
template <>
inline __vec_split_gbase_unk<Event::Actor>::~__vec_split_gbase_unk() {
    if (mData != 0) {
        unsigned int n = mSize;
        Event::Actor* p = mData + mSize;
        mSize = 0;
        for (; n != 0; n--) {
            --p;
            p->~Actor();
        }
        ::operator delete(mData);
    }
}

template <>
inline __vec_split_gbase_unk<Event::Path>::~__vec_split_gbase_unk() {
    if (mData != 0) {
        unsigned int n = mSize;
        Event::Path* p = mData + mSize;
        mSize = 0;
        for (; n != 0; n--) {
            --p;
            p->~Path();
        }
        ::operator delete(mData);
    }
}

// codegen: the buffer of the reallocation of push_back<Actor> and push_back<Path> is cleared member by member
// (through the words of the generic constructor its address stays in a register: DataList_unk<Actor>::Add_unk
// 0x80543108, ParseACID_unk 0x8057B4A0, __push_back_slow_unk<Path> 0x8057DB14)
template <>
inline __vec_split_gbase_unk<Event::Actor>::__vec_split_gbase_unk(void* alloc) : mData(0), mSize(0), mCap(0), mAlloc(alloc) {}
template <>
inline __vec_split_gbase_unk<Event::Path>::__vec_split_gbase_unk(void* alloc) : mData(0), mSize(0), mCap(0), mAlloc(alloc) {}

// codegen: push_back<Actor> one inline level deeper than the generic one (register of the new element below that of
// the argument: 0x80543108, 0x8057B4A0). Name invented.
inline void __push_actor_unk(vector<Event::Actor>* v, const Event::Actor& x) {
    vector<Event::Actor>::size_type n = v->size();
    v->__push_unk(n, x);
}

template <>
inline void vector<Event::Actor>::push_back(const Event::Actor& x) {
    __push_actor_unk(this, x);
}

template <>
inline void vector<Event::Actor>::__insert_realloc_unk(size_type n, const Event::Actor& x) {
    __vec_event_unk<Event::Actor>::__realloc_unk(*this, n, x);
}

template <>
inline void vector<Event::Path>::__insert_realloc_unk(size_type n, const Event::Path& x) {
    __vec_event_unk<Event::Path>::__realloc_unk(*this, n, x);
}

// inferred: fast path of push_back of elements with a copy constructor: the original reads the size and the
// capacity directly and calls the construct of the allocator (weak copies 0x80542684 EffectEntry24_unk, called
// by Sequence::fn_8054204C, and 0x8057DC38 Path, called by ParsePATH_unk)
template <>
inline void vector<Event::EffectEntry24_unk>::push_back(const Event::EffectEntry24_unk& x) {
    if (this->mSize < this->mCap) {
        this->__alloc_unk().construct(this->mData + this->mSize, x);
        ++this->mSize;
    } else {
        __push_back_slow_unk(x);
    }
}

template <>
inline void vector<Event::Path>::push_back(const Event::Path& x) {
    if (this->mSize < this->mCap) {
        this->__alloc_unk().construct(this->mData + this->mSize, x);
        ++this->mSize;
    } else {
        __push_back_slow_unk(x);
    }
}

// codegen: the copies of vector<ColorF_unk> (weak copy 0x80544398) and vector<Event::ActorPair_unk> (0x80543F60): the end
// of the range through a reference: it takes its register (r31) in front of the start. Only __init_unk is specialized: the
// copy constructors stay generic, so their weak copies come out in the order of use (Event/Sequence.cpp).
template <>
inline void vector<ColorF_unk>::__init_unk(const ColorF_unk* first, const ColorF_unk* last) {
    const ColorF_unk* end;
    const ColorF_unk*& endRef = end;
    endRef = last;
    size_type n = end - first;
    if (n != 0) {
        __check_length_unk(n);
        this->mData = __vec_alloc_sel_unk<ColorF_unk>::alloc(n);
        this->mCap = n;
        __construct_at_end_unk(first, end);
    }
}
template <>
inline void vector<Event::ActorPair_unk>::__init_unk(const Event::ActorPair_unk* first, const Event::ActorPair_unk* last) {
    const Event::ActorPair_unk* end;
    const Event::ActorPair_unk*& endRef = end;
    endRef = last;
    size_type n = end - first;
    if (n != 0) {
        __check_length_unk(n);
        this->mData = __vec_alloc_sel_unk<Event::ActorPair_unk>::alloc(n);
        this->mCap = n;
        __construct_at_end_unk(first, end);
    }
}

} // namespace std

#endif
