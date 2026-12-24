// Debug display of the events (Event::DebugInfo_unk, Event::Manager + 0x1DFC). Every function is written. The
// original instantiates the basic_string members here (their messages are in @stringBase0 before the column
// names; the linker drops the copies): std/string_members.h. The original pool also ends with 5 unreferenced
// NUL bytes after "Face" (not reproduced).
#include "std/string.h"
#include "std/vector.h"

namespace Event {

// inferred: name of the state of a sequence (inline with external linkage: its literals go to .data, in
// reverse order; before the vectors, whose length messages come first in .data)
inline const char* GetSequenceStateName_unk(int state) {
    switch (state) {
    case 0:
        return "error";
    case 1:
        return "created";
    case 2:
        return "loading xml";
    case 3:
        return "loading bin";
    case 4:
        return "loaded";
    case 5:
        return "unprepared";
    case 6:
        return "preparing";
    case 7:
        return "stop";
    case 8:
        return "ready";
    case 9:
        return "play";
    case 10:
        return "playing";
    case 11:
        return "pause";
    case 12:
        return "paused";
    case 13:
        return "finish";
    case 14:
        return "finished";
    }
    return 0;
}

// inferred: name of the kind of a sequence (m50)
inline const char* GetSequenceTypeName_unk(int type) {
    switch (type) {
    case 1:
        return "main";
    case 2:
        return "background";
    case 3:
        return "in_game";
    }
    return 0;
}

} // namespace Event

namespace std {

// inferred: storage of vector<string>: in clear and in the destructor the end pointer is taken before the count (weak copy
// 0x80223EE0). Before Event/DebugInfo_unk.h, whose inline functions use them. A partial specialization of the class and
// not specializations of the members: the weak copy of clear has to come out with those of the templates (after
// 0x80223ED8), not with the plain inline functions.
template <class C, class R, class A>
struct __vec_storage_unk<basic_string<C, R, A> > {
    typedef basic_string<C, R, A> T;
    __vec_storage_unk() : mData(0), mSize(0), mCap(0) {}
    ~__vec_storage_unk() {
        if (mData != 0) {
            __shrink_unk(0);
            ::operator delete(mData);
        }
    }
    void clear() {
        T* p = mData + mSize;
        unsigned int n = mSize;
        unsigned int& size = mSize;
        size -= n;
        for (; n != 0; n--) {
            --p;
            p->~T();
        }
    }
    void __shrink_unk(unsigned int newSize) {
        unsigned int size = mSize;
        T*& data = mData;
        T* p = data + size;
        unsigned int n = size - newSize;
        unsigned int& r = mSize;
        r -= n;
        for (; n != 0; n--) {
            --p;
            p->~T();
        }
    }
    __vec_allocator_unk<T>& __alloc_unk() { return *(__vec_allocator_unk<T>*)&mCap; }

    T* mData;
    unsigned int mSize;
    unsigned int mCap;
};

} // namespace std

#include "Event/DebugInfoColumn_unk.h"

namespace std {

// inferred: vector of elements with a constructor and a destructor of their own (algorithm of std/vector_object_unk.h) for
// the rows of the tables. A copy, not that header: the weak copies of the unit come out in the order of the original
// only when the constructor and the destructor of the element are called from members of a class template defined out of
// the class and not `inline` (MWCC inlines them all the same, but they do not count as the first use of ~T and T(const T&),
// which would be emitted before 0x8022051C). Names invented.
template <class T>
struct __vec_row_elem_unk {
    static void destroy(T* p);
};
template <class T>
void __vec_row_elem_unk<T>::destroy(T* p) {
    p->~T();
}

// inferred: storage of the buffer: the size is cleared before the end of the range is computed
template <class T>
struct __vec_row_buf_base_unk {
    __vec_row_buf_base_unk(void* alloc) {
        unsigned int* w = (unsigned int*)this;
        w[0] = 0;
        w[1] = 0;
        w[2] = 0;
        mAlloc = alloc;
    }
    ~__vec_row_buf_base_unk() {
        if (mData != 0) {
            __free_unk(mSize);
            ::operator delete(mData);
        }
    }
    void __free_unk(unsigned int n) {
        T* p = mData + n;
        mSize = 0;
        for (; n != 0; n--) {
            --p;
            __vec_row_elem_unk<T>::destroy(p);
        }
    }
    T* mData;
    unsigned int mSize;
    unsigned int mCap;
    void* mAlloc;
};

// inferred: buffer of the reallocation: the elements start at mStart
template <class T>
struct __vec_row_buf_unk : public __vec_row_buf_base_unk<T> {
    __vec_row_buf_unk(__vec_allocator_unk<T>& alloc) : __vec_row_buf_base_unk<T>(&alloc), mStart(0) {}
    ~__vec_row_buf_unk() {
        T* first = this->mData + mStart;
        T* last = first + this->mSize;
        while (last > first) {
            __vec_row_elem_unk<T>::destroy(--last);
        }
        this->mSize = 0;
    }
    unsigned int mStart;
};

template <class T>
struct __vec_row_unk {
    static __vec_allocator_unk<T>& __alloc_ref_unk(vector<T>& v) { return *(__vec_allocator_unk<T>*)&v.mCap; }
    static void __construct_unk(T* p, const T& x);
    // inferred: allocation in three levels out of the class (instantiated after the reserve of std::string: the order of
    // their "Memory allocation failure" messages in .data)
    static T* __allocate2_unk(unsigned int n);
    static T* __allocate3_unk(unsigned int n);
    static T* __allocate_unk(unsigned int n);

    static void __push_fast_unk(vector<T>& v, unsigned int n, const T& x);

    // inferred: growth of the capacity for n more elements; dead code in push_back (it stays in the elements copied
    // with the asm of math/Vec.h: 0x802AD3D4, ParseDUID_unk)
    static void __recommend_grow_unk(vector<T>& v, const unsigned int& n) {
        unsigned int cap = v.mCap;
        if (cap < v.max_size() / 3) {
            cap += __vec_max_unk((unsigned int)((cap + 1) * 3 / 5), n);
        } else if (cap < v.max_size() / 3 * 2) {
            cap += __vec_max_unk((unsigned int)((cap + 1) / 2), n);
        } else {
            cap = v.max_size();
        }
    }
    static void __recommend_unk(vector<T>& v, const unsigned int& n) { __recommend_grow_unk(v, n); }
    static bool __expand_by_unk(vector<T>& v, unsigned int n);

    static void __alloc_buf_unk(vector<T>& v, __vec_row_buf_unk<T>& buf, unsigned int n) {
        unsigned int cap = v.__grow_cap_unk(v.mSize + n - v.mCap);
        buf.mData = __allocate_unk(cap);
        buf.mCap = cap;
        buf.mStart = v.mSize;
    }
    static void __reserve_buf_unk(vector<T>& v, __vec_row_buf_unk<T>& buf, unsigned int n) {
        __alloc_buf_unk(v, buf, n);
    }

    static void __append_n_unk(__vec_row_buf_unk<T>& buf, unsigned int n, const T& x) {
        T* p = buf.mStart + buf.mData + buf.mSize;
        for (; n != 0; n--, p++) {
            __construct_unk(p, x);
            buf.mSize++;
        }
    }
    static void __append_copies_unk(__vec_row_buf_unk<T>& buf, unsigned int n, const T& x) {
        __append_n_unk(buf, n, x);
    }
    // inferred: moves [first, last) in front of the stored elements, last one first
    static void __push_front_unk(__vec_row_buf_unk<T>& buf, T* first, T* last) {
        T* p = buf.mStart + buf.mData;
        while (first < last) {
            --p;
            --last;
            __construct_unk(p, *last);
            buf.mStart--;
            buf.mSize++;
        }
    }
    static void __swap_unk(vector<T>& v, __vec_row_buf_unk<T>& buf) {
        __vec_swap_unk(v.mCap, buf.mCap);
        __vec_swap_unk(v.mData, buf.mData);
        __vec_swap_unk(v.mSize, buf.mSize);
    }
    static void __swap_out_unk(vector<T>& v, __vec_row_buf_unk<T>& buf) {
        __push_front_unk(buf, v.mData, v.mData + v.mSize);
        // inferred: elements without a destructor are forgotten before the swap (0x800C08DC); the buffer destroys
        // the others
        if (__builtin_trivial_members(T) & 1) {
            v.mSize = 0;
        }
        __swap_unk(v, buf);
    }
    static void __realloc_unk(vector<T>& v, unsigned int n, const T& x) {
        __vec_row_buf_unk<T> buf(__alloc_ref_unk(v));
        __reserve_buf_unk(v, buf, n);
        __append_copies_unk(buf, n, x);
        __swap_out_unk(v, buf);
    }

    // inferred: expand_by reads the capacity again (0x802AD3D4); it never grows in place
    static void __push_row_unk(vector<T>& v, const T& x) {
        unsigned int n = v.mSize;
        if (n < v.mCap) {
            __push_fast_unk(v, n, x);
        } else if (!__expand_by_unk(v, 1)) {
            __realloc_unk(v, 1, x);
        }
    }
    static void __push_unk(vector<T>& v, unsigned int, const T& x) { __push_row_unk(v, x); }
    static void push_back(vector<T>& v, const T& x) { __push_unk(v, v.size(), x); }
    static void __clear_objects_unk(__vec_storage_unk<T>& v);
    static void __clear_unk(__vec_storage_unk<T>& v) { __clear_objects_unk(v); }
    // inferred: reserve of the rows of a debug table (inlined in 0x80220168): the rows are copy-constructed into the
    // new storage and the old ones destroyed with it, not moved as raw bytes
    static void __reserve_objects_unk(vector<T>& v, unsigned int n) {
        if (n > v.mCap) {
            __vec_storage_unk<T> buf;
            v.__check_length_unk(n);
            buf.mData = __allocate_unk(n);
            buf.mCap = n;
            T* last = v.mData + v.mSize;
            T* dst = buf.mData + buf.mSize;
            for (T* p = v.mData; p < last; ++p, ++dst) {
                __construct_unk(dst, *p);
                ++buf.mSize;
            }
            __vec_swap_unk(v.mCap, buf.mCap);
            __vec_swap_unk(v.mData, buf.mData);
            __vec_swap_unk(v.mSize, buf.mSize);
        }
    }
};

// inferred: out of the class so that its message goes to the file pool (as in std/vector.h)
template <class T>
bool __vec_row_unk<T>::__expand_by_unk(vector<T>& v, unsigned int n) {
    if (n > v.max_size() - v.mCap) {
        __msl_error("vector length error");
    }
    __recommend_unk(v, n);
    return false;
}

template <class T>
void __vec_row_unk<T>::__push_fast_unk(vector<T>& v, unsigned int n, const T& x) {
    new (v.mData + n) T(x);
    v.mSize++;
}
template <class T>
T* __vec_row_unk<T>::__allocate3_unk(unsigned int n) { return vector<T>::__allocate(n); }
template <class T>
T* __vec_row_unk<T>::__allocate2_unk(unsigned int n) { return __allocate3_unk(n); }
template <class T>
T* __vec_row_unk<T>::__allocate_unk(unsigned int n) { return __allocate2_unk(n); }
template <class T>
void __vec_row_unk<T>::__construct_unk(T* p, const T& x) { new (p) T(x); }
// inferred: clear: the pointer is declared first and used through a reference (registers of 0x80220168 and of the weak
// copy 0x8022492C)
template <class T>
void __vec_row_unk<T>::__clear_objects_unk(__vec_storage_unk<T>& v) {
    T* end;
    T*& p = end;
    unsigned int n = v.mSize;
    p = v.mData + n;
    unsigned int& size = v.mSize;
    size -= n;
    for (; n != 0; n--) {
        --p;
        p->~T();
    }
}

// inferred: destroy of the allocator and the destroy loop of the columns (one inline level per element: registers of
// 0x80220168)
template <>
inline void __vec_storage_unk<Event::DebugInfoColumn_unk>::clear() {
    __vec_row_unk<Event::DebugInfoColumn_unk>::__clear_unk(*this);
}
template <>
inline void __vec_storage_unk<Event::DebugInfoColumn_unk>::__shrink_unk(unsigned int newSize) {
    Event::DebugInfoColumn_unk* p = mData + mSize;
    unsigned int n = mSize - newSize;
    unsigned int& size = mSize;
    size -= n;
    for (; n != 0; n--) {
        --p;
        __vec_row_elem_unk<Event::DebugInfoColumn_unk>::destroy(p);
    }
}
} // namespace std

#include "Event/DebugInfo_unk.h"
#include "game/GameConfig_unk.h"
#include "Event/Manager.h"
#include "Event/Sequence.h"
#include "Event/Cut.h"
#include "Event/Section.h"
#include "Event/Channel.h"
#include "Event/Action.h"
#include "atn/DrawHelper.h"
#include "atn/Model_unk.h"
#include "game/MapTask.h"
#include "std/string_members.h"

extern "C" GameConfig_unk* lbl_8087F0A8;
extern "C" Event::Manager* lbl_8087F540;
extern "C" int sprintf(char* s, const char* format, ...);
extern "C" std::string fn_800DC980(const char* format, ...); // inferred: formatted string

// inferred: accessors (inline: weak copies, some of other files)
extern "C" inline Event::Manager* fn_8000DB1C() {
    return lbl_8087F540;
}
extern "C" inline atn::DrawHelper* fn_800F7250() {
    return lbl_8087EEB0;
}
// inferred: draws a text (weak copy 0x80221CAC; name invented)
extern "C" inline void fn_80221CAC(atn::DrawHelper* helper, float x, float y, float z, float w, float h, const char* text,
                                   unsigned int color, int arg) {
    helper->fn_800616C0(x, y, z, w, h, text, color, 0.0f, arg, 0, 0);
}
// inferred: weak copies of the event tree (C names: their class names are unknown)
inline int Event::Cut::fn_80221E00() {
    return this->mIndex;
}
inline int Event::Action::fn_802239F8() {
    return this->m10;
}
inline int Event::Action::fn_80223A00() {
    return this->m14;
}
inline int Event::Action::fn_80223A08() {
    return this->m0C;
}
inline int Event::Sequence::fn_80223EB0() {
    return this->m194;
}
inline int Event::Action::fn_80223EB8() {
    return this->m18;
}
inline int Event::Action::fn_80223EC0() {
    return this->m1C;
}
inline int Event::Section::fn_80223ED0() {
    return this->mChannels.size();
}
inline int Event::Cut::fn_80223ED8() {
    return this->mSections.size();
}

namespace std {

// inferred: growth of vector<string>::operator= (defined out of the class: its message goes to the file
// pool; no check of the result here, it is checked after the old storage is freed)
template <class T>
unsigned int __vec_grow_assign_unk(vector<T>& v, const unsigned int& n) {
    unsigned int cap = v.mCap;
    if (n > v.max_size() - cap) {
        __msl_error("vector length error");
    }
    if (cap < v.max_size() / 3) {
        return cap + __vec_max_unk((unsigned int)((cap + 1) * 3 / 5), n);
    } else if (cap < v.max_size() / 3 * 2) {
        return cap + __vec_max_unk((unsigned int)((cap + 1) / 2), n);
    }
    return v.max_size();
}

template <class T>
inline const T& __vec_min_unk(const T& a, const T& b) {
    return (b < a) ? b : a;
}

// inferred: construct of the allocator (one inline level for the stack slot of the string copy)
inline void __construct_string_unk(string* p, const string& x) { new (p) string(x); }

inline const string* __strings_begin_unk(const vector<string>& v) { return v.mData; }
inline const string* __strings_end_unk(const vector<string>& v) { return v.mData + v.mSize; }
// inferred: helpers of the assignment: the destroy loop and the append have their own inline levels (registers of
// the weak copy 0x80220660 and of its inlined copy in 0x802214F8). Names invented.
inline void __destroy_back_unk(string* p, unsigned int n) {
    for (; n != 0; n--) {
        --p;
        p->~string();
    }
}
inline void __shrink_strings_unk(vector<string>& v, unsigned int newSize) {
    unsigned int size = v.mSize;
    string* p = v.mData + size;
    unsigned int n = size - newSize;
    unsigned int& r = v.mSize;
    r -= n;
    __destroy_back_unk(p, n);
}
inline void __append_range_unk(vector<string>& v, const string* first, const string* last) {
    string* p = v.mData + v.mSize;
    for (; first != last; ++first, ++p) {
        __construct_string_unk(p, *first);
        ++v.mSize;
    }
}
inline void __append_strings_unk(vector<string>& v, const string* first, const string* last) {
    __append_range_unk(v, first, last);
}

// inferred: clear inlined in the assignment. Not `inline`, so that it does not count as the first use of clear (its weak
// copy comes out after 0x80223ED8, not after 0x80220660)
template <class T>
void __clear_strings_unk(vector<T>& v) {
    T* p = v.mData + v.mSize;
    unsigned int n = v.mSize;
    unsigned int& size = v.mSize;
    size -= n;
    for (; n != 0; n--) {
        --p;
        p->~T();
    }
}

// inferred: assignment (inlined in the weak copy of Event::DebugInfoColumn_unk::operator=, 0x80220660):
// the old elements are assigned first, the rest destroyed or copy-constructed; when the new size is over
// the capacity, the storage is cleared and freed before the new one is allocated. Defined here, not in
// std/vector_string.h: a new body in that header renumbers the @N labels of the files that include it.
// inferred: the assignment path returns early and the reallocation follows the if (the original lays out the
// assignment path between the growth and the reallocation); the growth reads the capacity again and
// takes the missing count by reference (kept in a register and in a stack slot)
template <>
inline vector<string>& vector<string>::operator=(const vector<string>& x) {
    if (this != &x) {
        const string* first = __strings_begin_unk(x);
        const string* last = __strings_end_unk(x);
        size_type n = last - first;
        size_type cap;
        if (n > this->mCap) {
            cap = __vec_grow_assign_unk(*this, n - this->mCap);
        } else {
            const string* mid = first + __vec_min_unk(n, this->mSize);
            string* p = this->mData;
            for (; first < mid; ++first, ++p) {
                *p = *first;
            }
            if (n < this->mSize) {
                __shrink_strings_unk(*this, n);
            } else if (this->mSize < n) {
                p = this->mData + this->mSize;
                for (; mid != last; ++mid, ++p) {
                    __construct_string_unk(p, *mid);
                    ++this->mSize;
                }
            }
            return *this;
        }
        __clear_strings_unk(*this);
        if (this->mData != 0) {
            ::operator delete(this->mData);
            this->mData = 0;
            this->mCap = 0;
        }
        __check_length_unk(cap);
        string*& d = this->mData;
        d = __vec_alloc_sel_unk<string>::alloc(cap);
        this->mCap = cap;
        __append_strings_unk(*this, first, last);
    }
    return *this;
}

// inferred: the copy takes the range of the source through two accessors (weak copy 0x802212C4); the new storage is
// stored through a reference (registers of its inlined copies in 0x80220168 and 0x80220AE4)
template <>
inline vector<string>::vector(const vector<string>& x) {
    MSL_VEC_ASSERT10_UNK;
    MSL_VEC_ASSERT10_UNK;
    const string* first = __strings_begin_unk(x);
    const string* last = __strings_end_unk(x);
    size_type n = last - first;
    if (n != 0) {
        __check_length_unk(n);
        string*& d = this->mData;
        d = __vec_alloc_sel_unk<string>::alloc(n);
        this->mCap = n;
        string* p = this->mData + this->mSize;
        for (; first != last; ++first, ++p) {
            __construct_string_unk(p, *first);
            ++this->mSize;
        }
    }
}

} // namespace std

namespace Event {

// inferred: as in Event/Sequence.cpp (inline, defined there)
inline Cut* Sequence::FindCutByIndex_unk(int index) {
    for (int i = 0; i < (int)mB8.size(); i++) {
        if (index == mB8[i]->fn_80221E00()) {
            return mB8[i].get();
        }
    }
    return 0;
}

// inferred: sets the columns of the table and drops its rows
// inferred: noinline: the constructor calls it with bl (MWCC would inline it there)
__declspec(noinline) void DebugInfoTable_unk::fn_80220168(const DebugInfoColumnDef_unk* defs, int count, int rows) {
    m00 = defs;
    m04 = count;
    std::__vec_row_unk<DebugInfoColumn_unk>::__clear_objects_unk(mColumns);
    std::__vec_row_unk<DebugInfoColumn_unk>::__reserve_objects_unk(mColumns, count);
    m14 = rows;
}

// inferred: a function without callers here that the linker drops (its first user of "" is unknown): it puts
// the "" after "vector length error" in @stringBase0, before the strings of the pages, as in the original.
// Name invented.
const char* EmptyText_unk() {
    return "";
}

// inferred: weak copy (inline)
inline int DebugInfoTable_unk::fn_80220620() {
    return (int)mColumns.size() >= m14 - 1;
}

// inferred: adds a row at the top of the table (the last one is dropped when the table is full)
int DebugInfoTable_unk::fn_8022051C(const DebugInfoColumn_unk& column) {
    if (m04 != column.mTexts.size()) {
        return 0;
    }
    if (fn_80220620()) {
        mColumns.back() = column;
    } else {
        std::__vec_row_unk<DebugInfoColumn_unk>::push_back(mColumns, column);
    }
    for (int i = mColumns.size() - 1; i > 0; i--) {
        DebugInfoColumn_unk tmp(mColumns[i - 1]);
        mColumns[i - 1] = mColumns[i];
        mColumns[i] = tmp;
    }
    return 1;
}

// inferred: replaces the row with the key of `column` (0: wrong width or no such row)
int DebugInfoTable_unk::fn_802214F8(const DebugInfoColumn_unk& column) {
    if (m04 != column.mTexts.size()) {
        return 0;
    }
    for (int i = 0; i < (int)mColumns.size(); i++) {
        const void* key = column.m00;
        if (key == mColumns[i].m00) {
            mColumns[i] = column;
            return 1;
        }
    }
    return 0;
}

// inferred: draws the table: the names of the columns in the row `row`, then the rows below them
void DebugInfoTable_unk::fn_802219CC(float x, float y, float h, int row) {

    int top = row;
    float left = 0.0f;
    for (int i = 0; i < m04; i++) {
        std::string name = m00[i].mName;
        const char* s = name.c_str();
        float py = y + h * top;
        fn_80221CAC(fn_800F7250(), left + (x + h), py, -1000000.0f, h, h, s, 0xFF00EAAF, 1);
        row = top + 2;
        for (int j = 0; j < (int)mColumns.size(); j++) {
            std::string text = mColumns[j].mTexts[i];
            fn_80221CAC(fn_800F7250(), left + (x + h), y + h * row++, -1000000.0f, h, h, text.c_str(),
                        mColumns[j].m10, 1);
        }
        left += m00[i].mWidth;
    }
}

// inferred: draw functions of the pages (not written yet)
void fn_80221FA4(DebugInfo_unk* info);
void fn_80222AD0(DebugInfo_unk* info);
void fn_8022354C(DebugInfo_unk* info);
void fn_80223A10(DebugInfo_unk* info);
void fn_80224184(DebugInfo_unk* info);
void fn_80224638(DebugInfo_unk* info);


// inferred: columns of the three tables (6, 6 and 10 columns)
// inferred: the names are built by the __sinit of the unit
static DebugInfoColumnDef_unk sColumns0_unk[6] = {
    {"Frame", 50.0f}, {"Length", 60.0f}, {"FadeIn", 50.0f}, {"FadeOut", 60.0f}, {"Path", 220.0f}, {"Name", 100.0f},
};
static DebugInfoColumnDef_unk sColumns1_unk[6] = {
    {"Frame", 70.0f}, {"Actor", 60.0f}, {"Motion", 180.0f}, {"Speed", 50.0f}, {"St.Frame", 80.0f}, {"Loop", 100.0f},
};
static DebugInfoColumnDef_unk sColumns2_unk[10] = {
    {"Actor", 80.0f}, {"Low", 70.0f}, {"Speed", 50.0f}, {"Frame", 40.0f}, {"Upper", 70.0f},
    {"Speed", 50.0f}, {"Frame", 40.0f}, {"Face", 70.0f}, {"Speed", 50.0f}, {"Frame", 40.0f},
};

// inferred: a column with this key exists
int DebugInfoTable_unk::fn_80221CBC(const void* key) {
    for (int i = 0; i < (int)mColumns.size(); i++) {
        if (key == mColumns[i].m00) {
            return 1;
        }
    }
    return 0;
}

// inferred: number of cuts from the current one to the cut `index` (0: current, -1: not reached)
// inferred: noinline: page 0 calls it with bl (MWCC would inline it there)
__declspec(noinline) int fn_80221CF8(int index) {
    Sequence* seq = fn_8000DB1C()->fn_80112F54();
    int count = 0;
    if (index == seq->m94) {
        return 0;
    }
    Cut* cut = seq->FindCutByIndex_unk(seq->m94);
    if (cut == 0) {
        return -1;
    }
    for (int next = cut->fn_8053B028(); next != -1; next = seq->FindCutByIndex_unk(next)->fn_8053B028()) {
        count++;
        if (index == next) {
            return count;
        }
    }
    return -1;
}

DebugInfo_unk::DebugInfo_unk() : mPage(0), m04(30.0f), m08(30.0f), m0C(14.0f), m10(-1), m74(0) {
    m14.fn_80220168(sColumns0_unk, 6, 25);
    m2C.fn_80220168(sColumns1_unk, 6, 25);
    m44.fn_80220168(sColumns2_unk, 10, 25);
    m10 = -1;
    m74 = 0;
    mPages[0] = fn_80221FA4;
    mPages[1] = fn_80222AD0;
    mPages[2] = fn_8022354C;
    mPages[3] = fn_80223A10;
    mPages[4] = fn_80224184;
    mPages[5] = fn_80224638;
}

void DebugInfo_unk::fn_80221F54(int page) {
    if (page >= 6) {
        return;
    }
    if (mPages[page] == 0) {
        return;
    }
    if (mPage != page) {
        lbl_8087F0A8->mDrawSystemInfo = 0;
    }
    mPage = page;
    mPages[mPage](this);
}

// inferred: name of the MA of the event (weak copy 0x80222A38; C name: the method name is unknown)

// inferred: delay of the MA (end - start)
static inline float GetMADelay_unk(Manager* mgr) {
    float end;
    float start = mgr->m1E88;
    end = mgr->m1E8C;
    return end - start;
}

// inferred: frames of the cuts before the cut `index`, plus `frame`
static inline float GetElapsed_unk(Sequence* seq, int index, float frame) {
    float elapsed = 0.0f;
    for (int i = 0; i < (int)seq->mB8.size(); i++) {
        Cut* c = seq->IsCutIndex_unk(i) ? seq->mB8[i].get() : 0;
        if (index == c->mIndex) {
            elapsed += frame;
            break;
        }
        elapsed += c->m2C;
    }
    return elapsed;
}

// inferred: frames of all the cuts
static inline int GetTotal_unk(Sequence* seq) {
    int total = 0;
    for (int i = 0; i < (int)seq->mB8.size(); i++) {
        Cut* c = seq->IsCutIndex_unk(i) ? seq->mB8[i].get() : 0;
        total += c->m2C;
    }
    return total;
}

// inferred: frame rate of the event
static inline float GetFps_unk(Manager* mgr) {
    return mgr->m1EB4;
}

// inferred: draws a line of the event info (x 40, size 12)
static inline void DrawInfoLine_unk(float x, float y, const std::string& text) {
    fn_80221CAC(fn_800F7250(), x, y, -1000000.0f, 12.0f, 12.0f, text.c_str(), 0xFFFFFFFF, 0);
}

// inferred: page 0 of the debug info: the event, the current cut, the frames, the MA and the frame rate
void fn_80221FA4(DebugInfo_unk* info) {
    Sequence* seq = fn_8000DB1C()->fn_80112F54();
    if (seq == 0) {
        return;
    }
    Cut* cut = seq->fn_805411DC();
    if (cut == 0) {
        return;
    }
    float frame = seq->m198;
    float x = 40.0f;
    float y = 246.0f;
    std::string text = fn_800DC980("Event       : %s\n", seq->mName.c_str());
    DrawInfoLine_unk(x, y, text);
    y += 13.0f;
    text = fn_800DC980("Cut Number  : %d\n", fn_80221CF8(cut->mIndex));
    DrawInfoLine_unk(x, y, text);
    y += 13.0f;
    text = fn_800DC980("Cut Name    : %s\n", cut->fn_80222A24());
    DrawInfoLine_unk(x, y, text);
    y += 13.0f;
    text = fn_800DC980("Cut Frame   : %.02f / %.02f\n", frame, (float)cut->m2C);
    DrawInfoLine_unk(x, y, text);
    y += 13.0f;
    float elapsed = GetElapsed_unk(fn_8000DB1C()->fn_80112F54(), cut->mIndex, frame);
    int total = GetTotal_unk(fn_8000DB1C()->fn_80112F54());
    text = fn_800DC980("Total Frame : %.02f / %.02f\n", elapsed, (float)total);
    DrawInfoLine_unk(x, y, text);
    y += 13.0f;
    int ma = fn_8000DB1C()->m1E78;
    text = "MA          : ";
    if (ma != 0) {
        text += (fn_8000DB1C())->fn_80222A38();
    } else {
        text += "\n";
    }
    DrawInfoLine_unk(x, y, text);
    y += 13.0f;
    text = "MA Delay    : ";
    if (ma != 0) {
        text += fn_800DC980("%.02f\n", GetMADelay_unk(fn_8000DB1C()));
    }
    DrawInfoLine_unk(x, y, text);
    y += 13.0f;
    text = fn_800DC980("Fps         : %.02f\n", GetFps_unk(fn_8000DB1C()));
    DrawInfoLine_unk(x, y, text);
    lbl_8087F0A8->mDrawSystemInfo = 2;
}

// inferred: origin and position of the event (copied by value)
static inline atn::Vector3 GetOrigin_unk(Sequence* seq) {
    return seq->m9C;
}
static inline atn::Vector3 GetPos_unk(Sequence* seq) {
    return seq->mA8;
}

// inferred: cameras and frame time of the manager
static inline int GetCurCam_unk(Manager* mgr) {
    return mgr->m1A38;
}
static inline int GetPreCam_unk(Manager* mgr) {
    return mgr->m1A3C;
}
static inline float GetSpeed_unk(Manager* mgr) {
    return mgr->mB4;
}

// inferred: first cut of the sequence
static inline int GetStartCut_unk(Sequence* seq) {
    return seq->m94;
}

// inferred: wait mode of the sequence
static inline int GetWaitMode_unk(Sequence* seq) {
    return seq->m54;
}

// inferred: radians to degrees
static inline float RadToDeg_unk(float rad) {
    return 57.295776f * rad;
}

// inferred: a sound plays on the channel `i` of the sequence
static inline bool HasSound_unk(Sequence* seq, int i) {
    return seq->m174[i].mPtr != 0;
}

// inferred: draws a row of a debug page
static inline void DrawRow_unk(DebugInfo_unk* info, int row, const char* text) {
    fn_80221CAC(fn_800F7250(), info->m04, info->m08 + info->m0C * row, -1000000.0f, info->m0C, info->m0C, text,
                0xFFFFFFFF, 1);
}

// inferred: page 1 of the debug info: state of the manager and of the sequence
void fn_80222AD0(DebugInfo_unk* info) {
    Sequence* seq = fn_8000DB1C()->fn_80112F54();
    if (seq == 0) {
        return;
    }
    int row = 1;
    const char* cam = "error";
    switch (fn_8000DB1C()->m1A38) {
    case 0:
        cam = "main";
        break;
    case 1:
        cam = "sub1";
        break;
    case 2:
        cam = "sub2";
        break;
    case 3:
        cam = "sub3";
        break;
    }
    int mem = seq->m288 / 1024;
    char buf[0x100];
    DrawRow_unk(info, row++, "Event Info:");
    row++;
    DrawRow_unk(info, row++, "Manager:");
    sprintf(buf, " state=%s, cam=%s, mem=%d KB", fn_8000DB1C()->fn_804803A4() ? "Ready" : "Initializing", cam, mem);
    DrawRow_unk(info, row++, buf);
    {
        Manager* m = fn_8000DB1C();
        sprintf(buf, " speed=%.2f, skipping=%s ", GetSpeed_unk(m), m->fn_801130F4() ? "1" : "0");
    }
    DrawRow_unk(info, row++, buf);
    sprintf(buf, " curCamIndex=%d, preCamIndex=%d ", GetCurCam_unk(fn_8000DB1C()), GetPreCam_unk(fn_8000DB1C()));
    DrawRow_unk(info, row++, buf);
    sprintf(buf, " charaNum=%d ", fn_8000DB1C()->m1A70.size());
    DrawRow_unk(info, row++, buf);
    row++;
    DrawRow_unk(info, row++, "Seqence:");
    sprintf(buf, " state=%s, id=%d ", GetSequenceStateName_unk(seq->m194), seq->m190);
    DrawRow_unk(info, row++, buf);
    std::string type = GetSequenceTypeName_unk(seq->m50);
    char map[0x100];
    MapTask::GetMapNameFromId(map, seq->GetState_unk().m02, seq->GetState_unk().m00, seq->GetState_unk().m03);
    sprintf(buf, " name=%s, type=%s, waitMode=%d, map=%s ", seq->mName.c_str(), type.c_str(), GetWaitMode_unk(seq), map);
    DrawRow_unk(info, row++, buf);
    sprintf(buf, " messageFile=%s ", seq->m68.c_str());
    DrawRow_unk(info, row++, buf);
    sprintf(buf, " startCut=%d, emptyHands=%s, customFov=%s, ", GetStartCut_unk(seq), seq->m98_3 ? "1" : "0",
            seq->m98_4 ? "1" : "0");
    DrawRow_unk(info, row++, buf);
    sprintf(buf, " orientation=%f, cutNumber=%d ", RadToDeg_unk(seq->mB4), seq->mB8.size());
    DrawRow_unk(info, row++, buf);
    sprintf(buf, " Origin: x=%f, y=%f, z=%f ", GetOrigin_unk(seq).x, GetOrigin_unk(seq).y, GetOrigin_unk(seq).z);
    DrawRow_unk(info, row++, buf);
    sprintf(buf, " Pos   : x=%f, y=%f, z=%f ", GetPos_unk(seq).x, GetPos_unk(seq).y, GetPos_unk(seq).z);
    DrawRow_unk(info, row++, buf);
    sprintf(buf, " Frame: cur=%.2f ", seq->m198);
    // inferred: the original takes the x position for y here (as the mark of fn_8022354C)
    fn_80221CAC(fn_800F7250(), info->m04, info->m04 + info->m0C * row++, -1000000.0f, info->m0C, info->m0C, buf,
                0xFFFFFFFF, 1);
    int snd0 = HasSound_unk(seq, 0);
    int snd1 = HasSound_unk(seq, 1);
    int snd2 = HasSound_unk(seq, 2);
    int snd3 = HasSound_unk(seq, 3);
    sprintf(buf, " sndChannel=[%s][%s][%s][%s]", snd0 ? " " : "X", snd1 ? " " : "X", snd2 ? " " : "X",
            snd3 ? " " : "X");
    DrawRow_unk(info, row++, buf);
}

// inferred: cut `index` of the sequence (0 when out of range)
inline Cut* GetCutAt_unk(Sequence* seq, int index) {
    Cut* cut;
    if (seq->IsCutIndex_unk(index)) {
        cut = seq->mB8[index].get();
    } else {
        cut = 0;
    }
    return cut;
}

// inferred: length of a cut and next cut (inline getters)
static inline int GetCutLength_unk(Cut* cut) {
    return cut->m2C;
}
static inline int GetNext_unk(Cut* cut) {
    return cut->fn_8053B028();
}
// inferred: text of a row of the list (the first nine rows have one more space). Each format has its own
// function: the values are locals of an inline (registers of name, id, len and skip in 0x8022354C)
static inline void PrintCut_unk(char* buf, int i, Cut* cut, const char* mark) {
    int id;
    int len;
    const char* skip;
    skip = cut->fn_8053C124(cut->mSkip);
    len = cut->m2C;
    const char* name = cut->fn_80222A24();
    id = cut->mIndex;
    sprintf(buf, "[%02d]: id=%d, name=%s,  next=%d, len=%d, skip=%s, %s", i, id, name, GetNext_unk(cut), len, skip, mark);
}
static inline void PrintCutWide_unk(char* buf, int i, Cut* cut, const char* mark) {
    int id;
    int len;
    const char* skip;
    skip = cut->fn_8053C124(cut->mSkip);
    len = cut->m2C;
    const char* name = cut->fn_80222A24();
    id = cut->mIndex;
    sprintf(buf, "[%02d]: id=%d, name=%s, next=%d, len=%d, skip=%s, %s", i, id, name, GetNext_unk(cut), len, skip, mark);
}

// inferred: page 2 of the debug info: list of the cuts (ten around the current one)
void fn_8022354C(DebugInfo_unk* info) {
    Sequence* seq = fn_8000DB1C()->fn_80112F54();
    if (seq == 0) {
        return;
    }
    char buf[0x100];
    int row = 1;
    fn_80221CAC(fn_800F7250(), info->m04, info->m08 + info->m0C * row, -1000000.0f, info->m0C, info->m0C,
                "Cut List:", 0xFFFFFFFF, 1);
    row += 2;
    sprintf(buf, "Cut: num=%d", seq->mB8.size());
    fn_80221CAC(fn_800F7250(), info->m04, info->m08 + info->m0C * row++, -1000000.0f, info->m0C, info->m0C, buf,
                0xFFFFFFFF, 1);
    int count = seq->mB8.size();
    int start = 0;
    for (int page = 1; page < count / 10 + 1; page++) {
        if (page * 10 <= seq->m1A0) {
            start = page * 10;
        }
    }
    int end = start + 10;
    if (end >= count) {
        end = count;
    }
    for (int i = start; i < end; i++) {
        if (i == seq->m1A0) {
            sprintf(buf, ">");
            // inferred: the original takes the x position for y here (the mark is drawn off the list)
            fn_80221CAC(fn_800F7250(), info->m04, info->m04 + info->m0C * row, -1000000.0f, info->m0C,
                        info->m0C, buf, 0xFFFFFFFF, 1);
        }
        Cut* cut = GetCutAt_unk(seq, i);
        if (i < 9) {
            const char* mark = cut->mIndex == seq->m94 ? "StartCut" : "";
            PrintCut_unk(buf, i, cut, mark);
        } else {
            const char* mark = cut->mIndex == seq->m94 ? "StartCut" : "";
            PrintCutWide_unk(buf, i, cut, mark);
        }
        // inferred: the original takes the x position for y here too
        fn_80221CAC(fn_800F7250(), info->m04 + info->m0C, info->m04 + info->m0C * row++, -1000000.0f,
                    info->m0C, info->m0C, buf, 0xFFFFFFFF, 1);
    }
}

// inferred: the action is active at the current frame and is shown on the page (mode 0: not listed
// yet in the table of page 3; mode 1: a motion action)
int DebugInfo_unk::fn_802238D0(Action* action, Action* other, int mode) {
    Sequence* seq = fn_8000DB1C()->fn_80112F54();
    if (seq == 0) {
        return 0;
    }
    int start = action->fn_802239F8();
    int end = action->fn_80223A00();
    int length = end - start;
    if (start == 0 && length == 0) {
        end = 1;
    }
    float frame = seq->m198;
    if (start <= frame && end >= frame) {
        switch (mode) {
        case 0: {
            bool found;
            for (int i = 0; i < (int)this->m14.mColumns.size(); i++) {
                if (other == (Action*)this->m14.mColumns[i].m00) {
                    found = true;
                    goto done;
                }
            }
            found = false;
        done:
            if (found) {
                return 0;
            }
            return 1;
        }
        case 1: {
            int type = action->fn_80223A08();
            if (type == 0x21 || type == 0x25 || type == 0x20) {
                return 1;
            }
            return 0;
        }
        }
    }
    return 0;
}

void fn_80223A10(DebugInfo_unk* info) {
    Manager* mgr = fn_8000DB1C();
    Sequence* seq = mgr->fn_80112F54();
    if (seq == 0) {
        return;
    }
    fn_80221CAC(fn_800F7250(), info->m04, info->m08 + info->m0C, -1000000.0f, info->m0C, info->m0C,
                "Current Actions List:", 0xFFFFFFFF, 1);
    Cut* cut = seq->fn_805411DC();
    if (cut == 0) {
        return;
    }
    int index = cut->fn_80221E00();
    DebugInfoColumn_unk column;
    std::string text;
    if (info->m10 != index) {
        info->m10 = index;
        char buf[0x100];
        sprintf(buf, "Next Cut [%s]\n", cut->fn_80222A24());
        text = buf;
        column.mTexts.push_back(text);
        text = "";
        for (int i = 0; i < 5; i++) {
            column.mTexts.push_back(text);
        }
        column.m00 = 0;
        column.m10 = 0xFFC0C0C0;
        info->m14.fn_8022051C(column);
    }
    for (int i = 0; i < cut->fn_80223ED8(); i++) {
        Section* section = cut->GetSection_unk(i);
        for (int j = 0; j < section->fn_80223ED0(); j++) {
            Channel* channel = section->GetChannel_unk(j);
            for (int k = 0; k < channel->fn_80223EC8(); k++) {
                Action* action = channel->GetAction_unk(k);
                if (info->fn_802238D0(action, action, 0) == 0 || seq->fn_80223EB0() != 10) {
                    continue;
                }
                column.mTexts.clear();
                char buf[0x100];
                sprintf(buf, "%d", action->fn_802239F8());
                column.mTexts.push_back(std::string(buf));
                sprintf(buf, "%d", action->fn_80223A00() - action->fn_802239F8());
                column.mTexts.push_back(std::string(buf));
                sprintf(buf, "%d", action->fn_80223EB8());
                column.mTexts.push_back(std::string(buf));
                sprintf(buf, "%d", action->fn_80223EC0());
                column.mTexts.push_back(std::string(buf));
                sprintf(buf, "%s.%s", section->fn_80222A24(), channel->fn_80222A24());
                column.mTexts.push_back(std::string(buf));
                sprintf(buf, "%s", action->fn_80222A24());
                column.mTexts.push_back(std::string(buf));
                column.m00 = action;
                info->m14.fn_8022051C(column);
            }
        }
    }
    info->m14.fn_802219CC(info->m04, info->m08, info->m0C, 3);
}


// inferred: accessors of the event tree (weak copies; C names: their class names are unknown)
inline int Section::fn_802249E4() {
    return this->m0C;
}
inline int Section::fn_80224618() {
    return this->m10;
}
inline DataList_unk<Actor>* Sequence::fn_80224620() {
    return &this->m164;
}
extern "C" inline Actor* fn_802249EC(DataList_unk<Actor>* actors, int id);

extern "C" const char* fn_80218218(int motion);           // inferred: motion name
// inferred: channel of the action (defined as extern "C" in Event/Node.cpp)
extern "C" void* fn_805381AC(void* self);

// inferred: adds (or replaces) the row of a motion; the key is the action, moved by `upper` for the
// upper body motion; the color marks a changed speed or start frame
void DebugInfo_unk::fn_80223F50(Action* action, int motion, int start, int loop, float speed, int upper) {
    const char* key = (const char*)action + upper;
    unsigned int color = 0xFFFFFFFF;
    if (speed != 1.0f) {
        if (speed >= 0.8f && speed <= 1.2f) {
            color = 0xFFFFFF00;
        } else {
            color = 0xFFFF0000;
        }
    } else if (0.0f != start) {
        color = 0xFFFF0000;
    }
    DebugInfoColumn_unk column;
    column.mTexts.push_back(fn_800DC980("%d", action->fn_802239F8()));
    column.mTexts.push_back(std::string(((Node*)fn_805381AC(action))->fn_80222A24()));
    column.mTexts.push_back(std::string(fn_80218218(motion)));
    column.mTexts.push_back(fn_800DC980("%.2f", speed));
    column.mTexts.push_back(fn_800DC980("%d", start));
    column.mTexts.push_back(std::string(loop ? "O" : "X"));
    column.m00 = key;
    column.m10 = color;
    if (this->m2C.fn_80221CBC(key)) {
        this->m2C.fn_802214F8(column);
    } else {
        this->m2C.fn_8022051C(column);
    }
}

// ---- fn_80224184: page 4 (motion actions; over the inlining budget: weak copies) ----
// inferred: attribute of the action by name (weak copy 0x802245C0; C name: the method name is unknown). The
// empty assertions put fn_80224184 over the inlining budget (R3: the original calls every inline there)
inline ActionParam_unk* Action::fn_802245C0(const char* name) {
    SEQ_ASSERT10_UNK;
    SEQ_ASSERT10_UNK;
    SEQ_ASSERT10_UNK;
    return this->fn_805392BC(fn_800DC880(name));
}
// inferred: value of an attribute read as int, float, motion and flag (four weak copies with the
// same code; names unknown)
inline int ActionParam_unk::fn_802245B8() {
    return this->m04.i;
}
inline float ActionParam_unk::fn_80224600() {
    return this->m04.f;
}
inline int ActionParam_unk::fn_80224608() {
    return this->m04.i;
}
inline int ActionParam_unk::fn_80224610() {
    return this->m04.i;
}

// inferred: page 4 of the debug info: motion actions of the current cut
void fn_80224184(DebugInfo_unk* info) {
    Sequence* seq = fn_8000DB1C()->fn_80112F54();
    if (seq == 0) {
        return;
    }
    fn_80221CAC(fn_800F7250(), info->m04, info->m08 + info->m0C, -1000000.0f, info->m0C, info->m0C,
                "Current Motions List:", 0xFFFFFFFF, 1);
    Cut* cut = seq->fn_805411DC();
    if (cut == 0) {
        return;
    }
    int index = cut->fn_80221E00();
    if (info->m10 != index) {
        info->m10 = index;
        DebugInfoColumn_unk column;
        column.mTexts.push_back(fn_800DC980("Next Cut [%s]\n", cut->fn_80222A24()));
        for (int i = 0; i < 5; i++) {
            column.mTexts.push_back(std::string(""));
        }
        column.m00 = 0;
        column.m10 = 0xFFC0C0C0;
        info->m2C.fn_8022051C(column);
    }
    for (int i = 0; i < cut->fn_80223ED8(); i++) {
        Section* section = cut->GetSection_unk(i);
        for (int j = 0; j < section->fn_80223ED0(); j++) {
            Channel* channel = section->GetChannel_unk(j);
            for (int k = 0; k < channel->fn_80223EC8(); k++) {
                Action* action = channel->GetAction_unk(k);
                if (info->fn_802238D0(action, 0, 1) == 0) {
                    continue;
                }
                switch (action->fn_80223A08()) {
                case 0x21: {
                    int motion = (action->fn_802245C0("motion"))->fn_802245B8();
                    float speed = (action->fn_802245C0("speed"))->fn_80224600();
                    int start = (action->fn_802245C0("start"))->fn_80224608();
                    info->fn_80223F50(action, motion, start, (action->fn_802245C0("loop"))->fn_80224610(), speed, 0);
                    if ((action->fn_802245C0("part_mot"))->fn_80224610() != 0) {
                        int upMotion = (action->fn_802245C0("up_mot"))->fn_802245B8();
                        float upSpeed = (action->fn_802245C0("up_speed"))->fn_80224600();
                        int upStart = (action->fn_802245C0("up_start"))->fn_80224608();
                        info->fn_80223F50(action, upMotion, upStart, (action->fn_802245C0("up_loop"))->fn_80224610(), upSpeed, 1);
                    }
                    break;
                }
                case 0x25: {
                    ActionParam_unk* use = action->fn_802245C0("sync_use");
                    if (use == 0 || use->fn_80224610() == 0) {
                        break;
                    }
                    int id = section->fn_80224618();
                    Actor* actor = fn_802249EC(seq->fn_80224620(), id);
                    atn::Model* model = actor != 0 ? actor->fn_80012A1C() : 0;
                    int motion = (action->fn_802245C0("sync_mot"))->fn_802245B8();
                    info->fn_80223F50(action, motion, 0, 1, model != 0 ? model->GetMotionSpeed(0) : 0.0f, 0);
                    break;
                }
                case 0x20: {
                    int motion = (action->fn_802245C0("motion"))->fn_802245B8();
                    float speed = (action->fn_802245C0("speed"))->fn_80224600();
                    int start = (action->fn_802245C0("start"))->fn_80224608();
                    info->fn_80223F50(action, motion, start, (action->fn_802245C0("loop"))->fn_80224610(), speed, 0);
                    break;
                }
                }
            }
        }
    }
    info->m2C.fn_802219CC(info->m04, info->m08, info->m0C, 3);
}

// ---- fn_80224638: page 5 (motions of the characters; over the inlining budget: weak copies) ----

// inferred: motion tracks shown for each character
static const int sTracks_unk[3] = {0, 3, 4};

void fn_80224638(DebugInfo_unk* info) {
    Sequence* seq = fn_8000DB1C()->fn_80112F54();
    if (seq == 0) {
        return;
    }
    fn_80221CAC(fn_800F7250(), info->m04, info->m08 + info->m0C, -1000000.0f, info->m0C, info->m0C,
                "Character motions List:", 0xFFFFFFFF, 1);
    Cut* cut = seq->fn_805411DC();
    if (cut == 0) {
        return;
    }
    info->m44.fn_8022492C();
    for (int i = 0; i < cut->fn_80223ED8(); i++) {
        Section* section = cut->GetSection_unk(i);
        if (section->fn_802249E4() != 3) {
            continue;
        }
        int id = section->fn_80224618();
        Actor* actor = fn_802249EC(seq->fn_80224620(), id);
        if (actor == 0) {
            continue;
        }
        atn::Model* model = actor->fn_80012A1C();
        if (model == 0) {
            continue;
        }
        DebugInfoColumn_unk column;
        column.mTexts.push_back(std::string(section->fn_80222A24()));
        for (int k = 0; k < 3; k++) {
            int motion = model->fn_80139F2C(sTracks_unk[k]);
            float speed = model->GetMotionSpeed(sTracks_unk[k]);
            float frame = model->GetMotionFrame(sTracks_unk[k]);
            column.mTexts.push_back(std::string(motion < 0 ? "" : fn_80218218(motion)));
            column.mTexts.push_back(motion < 0 ? std::string("") : fn_800DC980("%.2f", speed));
            column.mTexts.push_back(motion < 0 ? std::string("") : fn_800DC980("%.0f", frame));
        }
        info->m44.fn_8022051C(column);
    }
    info->m44.fn_802219CC(info->m04, info->m08, info->m0C, 3);
}

// inferred: actor of the given id (weak copy 0x802249EC)
extern "C" inline Actor* fn_802249EC(DataList_unk<Actor>* actors, int id) {
    for (int i = 0; i < (int)actors->mSize; i++) {
        Actor* actor = &actors->mData[(unsigned int)i];
        if (id == actor->m14) {
            return actor;
        }
    }
    return 0;
}

} // namespace Event
