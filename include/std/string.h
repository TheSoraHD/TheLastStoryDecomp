#ifndef STD_STRING_H
#define STD_STRING_H

// Partial reconstruction of the MSL C++ basic_string used by the game (no MSL C++ source is
// available). See docs/msl_cpp.md. Layout (same as libc++ on big-endian targets):
//   long mode : word0 = capacity | 0x80000000, word1 = size, word2 = data pointer
//   short mode: byte0 = size (bit 7 clear), characters start at the first aligned slot after it

#include "std/msl_common.h"
#include "std/iterator.h"
#include <memory>

namespace std {

// inferred: the string iterators are a class holding a pointer, not plain pointers:
// boost::tokenizer::begin (0x800EC654) passes them to the token_iterator constructor by address.
// Name invented.
template <class T>
class __string_iterator_unk {
public:
    typedef random_access_iterator_tag iterator_category;
    typedef T value_type;
    typedef long difference_type;
    typedef T* pointer;
    typedef T& reference;
    __string_iterator_unk() {}
    explicit __string_iterator_unk(T* p) : mPtr(p) {}
    T& operator*() const { return *mPtr; }
    T* operator->() const { return mPtr; }
    __string_iterator_unk& operator++() {
        ++mPtr;
        return *this;
    }
    __string_iterator_unk operator++(int) {
        __string_iterator_unk tmp(*this);
        ++mPtr;
        return tmp;
    }
    T* base() const { return mPtr; }
    // inferred: through operator* (0x800ED4E0 reuses the token start in `next == end` instead of reloading it)
    friend bool operator==(const __string_iterator_unk& a, const __string_iterator_unk& b) { return &*a == &*b; }
    friend bool operator!=(const __string_iterator_unk& a, const __string_iterator_unk& b) { return a.mPtr != b.mPtr; }

    T* mPtr;
};

// Standard character traits (only what the string and boost::char_separator use)
template <class T>
struct char_traits {
    typedef T char_type;
    typedef int int_type;
    static unsigned long length(const T* s) { return strlen(s); }
};

template <class T, class Traits = char_traits<T>, class Alloc = allocator<T> >
class basic_string {
public:
    typedef Traits traits_type;
    typedef T value_type;
    typedef Alloc allocator_type;
    typedef unsigned long size_type;
    typedef long difference_type;
    typedef T& reference;
    typedef const T& const_reference;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef __string_iterator_unk<T> iterator;
    typedef __string_iterator_unk<const T> const_iterator;
    enum { __min_cap = (12 - 1) / sizeof(T) };

    // Inline members (inferred); game functions still call them out of line (weak copies:
    // size() 0x8000EC88, operator[] 0x8000ECA8, ~basic_string() 0x80013D60; wchar_t:
    // clear() 0x801F18BC, size() 0x801F1970, operator[] 0x801F1990, data() 0x801F19B4), while the
    // members below inline them (tmp in 0x80013F78). Checked with standalone compiles.
    size_type size() const { return !is_long() ? (mShort.mSize & 0x7F) : mLong.mSize; }
    size_type capacity() const { return !is_long() ? __min_cap : mFlags.mCap; }
    const T* data() const { return !is_long() ? (const T*)this + 1 : mLong.mData; }
    T& operator[](size_type i) { return (!is_long() ? (T*)this + 1 : mLong.mData)[i]; }
    // inferred: weak copy 0x8046D1CC (char, atn/Loader.cpp)
    const T& operator[](size_type i) const { return (!is_long() ? (const T*)this + 1 : mLong.mData)[i]; }
    void clear() {
        if (!is_long()) {
            mShort.mData[0] = 0;
            mShortFlags.mSize = 0;
        } else {
            mLong.mData[0] = 0;
            mLong.mSize = 0;
        }
    }
    // inferred: drops the last character in place and erase of the character at a pointer (an iterator erase);
    // inlined by std::__put_float_general_unk (0x802407CC), defined in atn/EffectManager.cpp (named parameters
    // here would renumber the @N of every file that includes this header); names invented
    void __pop_back_unk();
    basic_string& __erase_at_unk(const T*);
    size_type max_size() const { return 0x7FFFFFFE; }
    // inferred: weak copy 0x80042218 (char, game/AreaEffConfig.cpp)
    bool empty() const { return size() == 0; }
    // inferred: two empty asserts: under R5 of docs/inlining.md the destructors of classes with two
    // strings (boost::char_separator, the tokenizer) count as more than 4 statements in the original
    // (called out of line in LoadSeTableTask::vf0C, 0x803EEEDC); no other function changes
    ~basic_string() {
        ((void)0);
        ((void)0);
        if (is_long()) {
            ::operator delete(mLong.mData);
        }
    }

    // 0x80013DC4 (char): same instructions as the original (only the string pool offset differs
    // in a test file), checked with a standalone compile.
    void reserve(size_type);
    // inferred: range replace used by the constructors/assign (0x80013F78, char). The last
    // argument is an iterator-tag object passed by value; the tags derive from each other
    // (random_access : bidirectional : forward : input), so Tag() is not zero-initialised.
    // NONMATCHING: 99.3% (Event/Puppeteer_CharaTask) - the original does not reuse n2 for the
    // memmove of the new characters (it recomputes j2 - j1) and keeps new_data + pos in a register
    // of its own (one more saved register); an inline taking the pointers by reference gives the
    // subtraction but splits cap in two (97.3%). The string offsets also differ: 7 strings of the
    // pool of Puppeteer_CharaTask have no references (a function removed by the linker).
    basic_string& do_replace(size_type pos, size_type n1, const T* j1, const T* j2, random_access_iterator_tag tag);

    // inferred: inlined at 0x80512944: size() is evaluated in assign, the iterator tag copy and
    // strlen in the inner replace
    basic_string& replace(size_type pos, size_type n1, const T* s) {
        return do_replace(pos, n1, s, s + Traits::length(s), random_access_iterator_tag());
    }
    basic_string& assign(const T* s) { return replace(0, size(), s); }

    static const size_type npos = (size_type)-1;

    basic_string() { mLong.mCap = 0; mLong.mSize = 0; mLong.mData = 0; }
    // inferred: inlined at 0x80476220 (strlen, reserve, then the range replace)
#ifdef STD_STRING_CTOR_OUT_UNK
    // inferred: in MSL it is defined out of the class (its copy 0x8003E4A4 goes with the last functions of
    // AI/AI_archer_attack01, the first user in the DOL); only that file asks for it, the others do not change
    basic_string(const T* s);
#else
    basic_string(const T* s) {
        __zero();
        size_type n = Traits::length(s);
        reserve(n);
        do_replace(0, 0, s, s + n, random_access_iterator_tag());
    }
#endif
    // inferred: inlined in atn/MaterialParser_unk (0x8007DA64): zeroed words, reserve, range replace
    basic_string(const T* s, size_type n) {
        __zero();
        reserve(n);
        do_replace(0, 0, s, s + n, random_access_iterator_tag());
    }
    basic_string(const basic_string& str, size_type pos, size_type n = npos);
    basic_string& __init_sub_unk(const basic_string&, size_type, size_type);
    // inferred: range constructor (defined in std/istream.h, used by basic_stringbuf::str; declared without
    // parameter names so that the @N of the units including this header do not move)
    template <class It>
    basic_string(It, It);
    // inferred: inlined in boost::tokenizer::begin (0x800EC654): a short string is copied word by
    // word, a long one through reserve and the range replace
    basic_string(const basic_string& str) {
        if (!str.is_long()) {
            mRaw = str.mRaw;
        } else {
            __zero();
            reserve(str.mLong.mSize);
            do_replace(0, 0, str.mLong.mData, str.mLong.mData + str.mLong.mSize, random_access_iterator_tag());
        }
    }

    // inferred: inlined at 0x80476220: two short strings are copied word by word. The copy and the
    // size go through a reference to *this and the long flag is tested once (boost::tokenizer::assign
    // 0x8020A5D4 stores through the addi'd address of the second string; atn::AudioDevice fn_80046EE0
    // reuses the flag)
    basic_string& operator=(const basic_string& str) {
        basic_string& self = *this;
        bool lng = self.is_long();
        if (!lng && !str.is_long()) {
            self.mRaw = str.mRaw;
        } else {
            size_type sz = lng ? self.mLong.mSize : (self.mShort.mSize & 0x7F);
            const T* p;
            size_type n;
            if (!str.is_long()) {
                p = (const T*)&str + 1;
                n = str.mShort.mSize & 0x7F;
            } else {
                p = str.mLong.mData;
                n = str.mLong.mSize;
            }
            // inferred: returns the result of the replace (weak copy 0x801F1818, wchar_t)
            return do_replace(0, sz, p, p + n, random_access_iterator_tag());
        }
        return *this;
    }
    basic_string& assign(const T* first, const T* last) {
        return do_replace(0, size(), first, last, random_access_iterator_tag());
    }
    basic_string& erase(size_type pos = 0, size_type n = npos) { return replace(pos, n, (const T*)0, (const T*)0); }
    basic_string& replace(size_type pos, size_type n1, const T* j1, const T* j2) {
        return do_replace(pos, n1, j1, j2, random_access_iterator_tag());
    }
    // inferred: defined in std/string_replace_unk.h (named parameters here would renumber the @N of every
    // file that includes this header)
    basic_string& replace(size_type, size_type, const basic_string&);
    // inferred: fill replacement used by basic_stringbuf when growing its output string.
    basic_string& replace(size_type pos, size_type n1, size_type n2, T c);
    basic_string substr(size_type pos = 0, size_type n = npos) const; // 0x80069BF4 (char), 0x800E0908 (wchar_t)
    const T* c_str() const { return data(); }
    size_type length() const { return size(); }
    const_iterator begin() const { return const_iterator(data()); }
    // inferred: data and size from one test (boost::tokenizer constructor, 0x800EC2C4)
    const_iterator end() const {
        const T* p;
        size_type sz;
        if (!is_long()) {
            p = (const T*)this + 1;
            sz = mShort.mSize & 0x7F;
        } else {
            p = mLong.mData;
            sz = mLong.mSize;
        }
        return const_iterator(p + sz);
    }
    // inferred: boost::char_separator (0x800EC7F0) assigns with replace(0, size(), first, last)
    template <class Iterator>
    basic_string& assign(Iterator first, Iterator last) {
        size_type n = size(); // inferred: a local (0x800EC7F0, 0x800ED4E0: the iterators go straight to r6/r7)
        return replace(0, n, first, last);
    }
    template <class Iterator>
    basic_string& replace(size_type pos, size_type n1, Iterator j1, Iterator j2) {
        typename iterator_traits<Iterator>::iterator_category tag;
        return do_replace(pos, n1, &*j1, &*j2, tag);
    }
    basic_string& operator=(const T* s) { return assign(s); }
    // inferred: inlined in CharaTask::CharaTask (0x80135CF0): size() first, then strlen in replace
    basic_string& append(const T* s) { return replace(size(), 0, s); }
    basic_string& operator+=(const T* s) { return append(s); }
    // inferred: inlined in BookTask::fn_8046AE7C (0x8046AE7C): size() first, then the data and
    // size of `str` from one test
    basic_string& append(const basic_string& str) {
        size_type sz = size();
        const T* p;
        size_type n;
        if (!str.is_long()) {
            p = (const T*)&str + 1;
            n = str.mShort.mSize & 0x7F;
        } else {
            p = str.mLong.mData;
            n = str.mLong.mSize;
        }
        return do_replace(sz, 0, p, p + n, random_access_iterator_tag());
    }
    // inferred: the body of append itself, not a call to it: the two random_access_iterator_tag temporaries of
    // do_replace take their stack slots in the order of one inline level less (atn/FileList fn_8006AD24)
    basic_string& operator+=(const basic_string& str) {
        size_type sz = size();
        const T* p;
        size_type n;
        if (!str.is_long()) {
            p = (const T*)&str + 1;
            n = str.mShort.mSize & 0x7F;
        } else {
            p = str.mLong.mData;
            n = str.mLong.mSize;
        }
        return do_replace(sz, 0, p, p + n, random_access_iterator_tag());
    }
    // RSO: the concatenations are namespace templates (__pl<c,...>__3std...), friends here
    template <class T2, class Tr2, class A2>
    friend basic_string<T2, Tr2, A2> operator+(const basic_string<T2, Tr2, A2>& lhs, const T2* rhs);
    template <class T2, class Tr2, class A2>
    friend basic_string<T2, Tr2, A2> operator+(const T2* lhs, const basic_string<T2, Tr2, A2>& rhs);
    // inferred: weak copy 0x805ADB28 (wchar_t, game/TacView): data and size of each string from one test.
    // Unnamed parameters: named ones would renumber the @N of every file that includes this header.
    template <class T2, class Tr2, class A2>
    friend basic_string<T2, Tr2, A2> operator+(const basic_string<T2, Tr2, A2>&, const basic_string<T2, Tr2, A2>&);
    // inferred: one character (atn/WordWrap_unk 0x800DFB40: size() then the range replace of &c)
    basic_string& operator+=(T c) { return do_replace(size(), 0, &c, &c + 1, random_access_iterator_tag()); }
    // inferred: one character in place (atn/EffectManager 0x80241CB8, atn/TextAnimation 0x800D9960); defined in
    // those files (a definition here would renumber the @N of every file that includes this header)
    basic_string& operator=(T);
    // inferred: inlined in operator==(const basic_string&, const T*) (0x8000EB8C, char)
    // inferred: matches the weak copy 0x8000EB8C: n2 is const and passed by address to __min (a
    // constant n2 stays folded and a strlen result stays in its register: game/CharaTask 0x8013CB68),
    // the first __min takes the size first, and the tail returns directly
    // inferred: `pos1` clamped, not tested with the error of compare(pos1, n1, s, n2): the .data of game/CharaTask
    // (0x8077C6CC) does not have the string "basic_string: out_of_range" of a copy of that error, although compare(const T*)
    // is inlined there; the size keeps operator== out of line in atn/EffectSequencer_unk (0x802438D4)
    int __compare_unk(size_type pos1, size_type n1, const T* s, const size_type n2) const {
        const T* p;
        size_type sz;
        if (!is_long()) {
            p = (const T*)this + 1;
            sz = mShort.mSize & 0x7F;
        } else {
            p = mLong.mData;
            sz = mLong.mSize;
        }
        if (pos1 > sz) {
            pos1 = sz;
        }
        size_type rlen = __min(sz - pos1, n1);
        int r = memcmp(p + pos1, s, __min(rlen, n2) * sizeof(T));
        if (r == 0) {
            if (rlen < n2) {
                return -1;
            } else if (rlen == n2) {
                return 0;
            } else {
                return 1;
            }
        }
        return r;
    }
    int compare(size_type pos1, size_type n1, const T* s, size_type n2) const {
        if (pos1 > size()) {
            __msl_error("basic_string: out_of_range");
        }
        return __compare_unk(pos1, n1, s, n2);
    }
    int compare(const T* s) const { return __compare_unk(0, size(), s, Traits::length(s)); }
    // inferred: inlined in operator== (atn/MaterialParser_unk 0x8007DAA4)
    int compare(const basic_string& str) const {
        const T* p;
        size_type n;
        if (!str.is_long()) {
            p = (const T*)&str + 1;
            n = str.mShort.mSize & 0x7F;
        } else {
            p = str.mLong.mData;
            n = str.mLong.mSize;
        }
        const size_type len = n;
        return __compare_unk(0, size(), p, len);
    }

    // inferred: inlined in boost::char_separator (0x800EC7F0)
    size_type find(T c, size_type pos = 0) const {
        const T* p;
        size_type sz;
        if (!is_long()) {
            p = (const T*)this + 1;
            sz = mShort.mSize & 0x7F;
        } else {
            p = mLong.mData;
            sz = mLong.mSize;
        }
        if (pos < sz) {
            const T* e = p + sz;
            for (const T* q = p + pos; q < e; ++q) {
                if (c == *q) {
                    return q - p;
                }
            }
        }
        return npos;
    }

    size_type find(const T* s, size_type pos, size_type n) const; // 0x8006A004 (char)
    // inferred: data and size of `str` from one test (defined in atn/FileList.cpp, its only user: named
    // parameters here would renumber the @N of every file that includes this header)
    size_type find(const basic_string&, size_type = 0) const;
    // inferred: inlined in CharaTask::fn_801371AC
    size_type find(const T* s, size_type pos = 0) const { return find(s, pos, strlen(s)); }

    // inferred: inlined at 0x80476220
    size_type rfind(T c, size_type pos = npos) const {
        const T* p;
        size_type sz;
        if (!is_long()) {
            p = mShort.mData;
            sz = mShort.mSize & 0x7F;
        } else {
            p = mLong.mData;
            sz = mLong.mSize;
        }
        if (sz != 0) {
            if (sz - 1 < pos) {
                pos = sz - 1;
            }
            for (const T* q = p + pos;; --q) {
                if (c == *q) {
                    return q - p;
                }
                if (q <= p) {
                    break;
                }
            }
        }
        return npos;
    }
    // inferred: defined in std/string_find_last_of.h (its named parameters would renumber the @N of every file
    // that includes this header)
    size_type find_last_of(T, size_type = npos) const;

private:
    static void __assign(T& c1, const T& c2) { c1 = c2; }
    static const size_type& __min(const size_type& a, const size_type& b) { return (b < a) ? b : a; }
    // inferred: read through a word pointer, so the long bit is reloaded after stores that may
    // alias (inlined compare in EquipItemData::EquipItemData, 0x80363284)
    bool is_long() const { return *(const unsigned long*)this >> 31; }
    // inferred: clears the three words through a word pointer (the object address then stays in
    // a register for the calls that follow, 0x804732DC)
    void __zero() {
        __msl_size_t (&a)[3] = mRaw.mWords;
        for (unsigned int i = 0; i < 3; i++) {
            a[i] = 0;
        }
    }
    static T* __allocate(size_type n) {
        T* p = (T*)::operator new(n * sizeof(T));
        if (p == 0) {
            __msl_error("Memory allocation failure");
        }
        return p;
    }

    struct Long {
        __msl_size_t mCap;
        __msl_size_t mSize;
        T* mData;
    };
    struct Short {
        unsigned char mSize;
        T mData[__min_cap];
    };
    struct Flags {
        unsigned long mIsLong : 1;
        unsigned long mCap : 31;
        unsigned long mSize;
        T* mData;
    };
    struct ShortFlags {
        unsigned char mIsLong : 1;
        unsigned char mSize : 7;
    };
    struct Raw {
        __msl_size_t mWords[3];
    };
    union {
        Raw mRaw;
        Long mLong;
        Short mShort;
        Flags mFlags;
        ShortFlags mShortFlags;
    };
};

// inferred: inlined in atn/MaterialParser_unk (0x8007DAA4): sizes first, then compare
template <class T, class Tr, class A>
bool operator==(const basic_string<T, Tr, A>& lhs, const basic_string<T, Tr, A>& rhs) {
    return lhs.size() == rhs.size() && lhs.compare(rhs) == 0;
}

// inferred: called out of line (weak copy 0x8000EB8C, char); inlined as `!(s == "")` in
// atn/MaterialParser_unk (0x8007B260, 0x80080C20), where its compare keeps the original stack slots
template <class T, class Tr, class A>
bool operator==(const basic_string<T, Tr, A>& lhs, const T* rhs) {
    return lhs.compare(rhs) == 0;
}

// weak copy 0x8006D008 (char, atn/Font_unk): zeroes the result, strlen, reserve, then two range
// replaces
template <class T, class Tr, class A>
basic_string<T, Tr, A> operator+(const basic_string<T, Tr, A>& lhs, const T* rhs) {
    basic_string<T, Tr, A> tmp;
    typename basic_string<T, Tr, A>::size_type n = strlen(rhs);
    typename basic_string<T, Tr, A>::size_type sz;
    const T* p;
    if (!lhs.is_long()) {
        p = (const T*)&lhs + 1;
        sz = lhs.mShort.mSize & 0x7F;
    } else {
        p = lhs.mLong.mData;
        sz = lhs.mLong.mSize;
    }
    tmp.reserve(sz + n);
    tmp.replace(0, 0, p, p + sz).replace(sz, 0, rhs, rhs + n);
    return tmp;
}

// weak copy 0x8006AF38 (char, atn/FileList)
template <class T, class Tr, class A>
basic_string<T, Tr, A> operator+(const T* lhs, const basic_string<T, Tr, A>& rhs) {
    basic_string<T, Tr, A> tmp;
    typename basic_string<T, Tr, A>::size_type n = strlen(lhs);
    typename basic_string<T, Tr, A>::size_type sz;
    const T* p;
    if (!rhs.is_long()) {
        p = (const T*)&rhs + 1;
        sz = rhs.mShort.mSize & 0x7F;
    } else {
        p = rhs.mLong.mData;
        sz = rhs.mLong.mSize;
    }
    tmp.reserve(n + sz);
    tmp.replace(0, 0, lhs, lhs + n).replace(n, 0, p, p + sz);
    return tmp;
}

// weak copy 0x805ADB28 (wchar_t, game/TacView): zeroes the result, data and size of each string from one
// test, reserve, then two range replaces
template <class T, class Tr, class A>
basic_string<T, Tr, A> operator+(const basic_string<T, Tr, A>& lhs, const basic_string<T, Tr, A>& rhs) {
    basic_string<T, Tr, A> tmp;
    typename basic_string<T, Tr, A>::size_type lsz;
    typename basic_string<T, Tr, A>::size_type rsz;
    const T* lp;
    const T* rp;
    if (!lhs.is_long()) {
        lp = (const T*)&lhs + 1;
        lsz = lhs.mShort.mSize & 0x7F;
    } else {
        lp = lhs.mLong.mData;
        lsz = lhs.mLong.mSize;
    }
    if (!rhs.is_long()) {
        rp = (const T*)&rhs + 1;
        rsz = rhs.mShort.mSize & 0x7F;
    } else {
        rp = rhs.mLong.mData;
        rsz = rhs.mLong.mSize;
    }
    tmp.reserve(lsz + rsz);
    tmp.replace(0, 0, lp, lp + lsz).replace(lsz, 0, rp, rp + rsz);
    return tmp;
}

typedef basic_string<char> string;

#ifdef STD_STRING_CTOR_OUT_UNK
template <class T, class Traits, class Alloc>
basic_string<T, Traits, Alloc>::basic_string(const T* s) {
    __zero();
    size_type n = Traits::length(s);
    reserve(n);
    do_replace(0, 0, s, s + n, random_access_iterator_tag());
}
#endif

} // namespace std

#endif
