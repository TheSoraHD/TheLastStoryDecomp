#ifndef STD_LOCALE_FACETS_UNK_H
#define STD_LOCALE_FACETS_UNK_H

// Partial reconstruction of the MSL C++ numeric facets (no MSL C++ source is available): only what the weak
// copies of atn/EffectManager (0x8023B9D0-0x80243700) need. Layouts and vtable slots are inferred from those
// copies: numpunct<char> (0x30 bytes: the two characters at 0x08/0x09 and the grouping, true and false names
// at 0x0C/0x18/0x24), num_put (8 bytes, do_put slots 0x0C-0x28) and the stream iterator (one pointer).

#include "std/string.h"
#include "std/locale.h"
#include "std/streambuf.h"
#include "std/ostream.h"
#include "std/vector.h"

namespace std {

// inferred: reference-counted base of the facets (the deleting destructors of the facets only test the
// count argument)
class locale::facet {
protected:
    explicit facet(size_t refs = 0) : refs_(refs) {}
    virtual ~facet() {}

    size_t refs_;
};

// inferred: index of a facet in the locale tables, given on first use from a global count (0x8087F360 area;
// the ids are zero-initialized and their guards are set by the __sinit of the file)
class locale::id {
public:
    id() {}
    size_t get() {
        if (id_ == 0) {
            id_ = ++__id_count_;
        }
        return id_;
    }

    size_t id_;
    static size_t __id_count_;
};

// inferred: index of the facets of a locale; replace (0x80691xxx, MSL locale.cpp) installs a facet in a slot
struct __locale_imp {
    void replace(locale::facet* f, size_t id);

    vector<locale::facet*> facets_; // 0x00
};

// inferred: output iterator over a stream buffer (one word); a null buffer is a failed iterator
template <class C, class T = char_traits<C> >
class ostreambuf_iterator {
public:
    // inferred: result of a write, kept in an object (its register comes after the ones of the plain locals in the
    // integer do_put functions, 0x8023C6F4-0x8023F5A4)
    struct __fail_unk {
        __fail_unk() : b_(false) {}
        void set() { b_ = true; }
        bool get() const { return b_; }
        bool b_;
    };

    ostreambuf_iterator(basic_ostream<C, T>& s) : sbuf_(s.rdbuf()) {}
    ostreambuf_iterator& operator=(C c) {
        __fail_unk failed;
        if (sbuf_ != 0 && sbuf_->sputc(c) == -1) {
            failed.set();
        }
        if (failed.get()) {
            sbuf_ = 0;
        }
        return *this;
    }
    ostreambuf_iterator& operator*() { return *this; }
    ostreambuf_iterator& operator++() { return *this; }
    ostreambuf_iterator& operator++(int) { return *this; }
    bool failed() const { return sbuf_ == 0; }

    basic_streambuf<C, T>* sbuf_;
};

// inferred: the facet of a locale, created and installed on first use; the facet is built before the id is read
// again and the table of the locale is loaded after it (do_put(long) 0x8023C6F4, basic_ios::init 0x80393BEC)
template <class Facet>
inline const Facet& use_facet(const locale& loc) {
    size_t i = Facet::id.get();
    const locale::facet* f;
    if (i >= loc.mImp.mPtr->facets_.size() || (f = loc.mImp.mPtr->facets_[i]) == 0) {
        Facet* nf = new Facet;
        __locale_imp* imp = loc.mImp.mPtr;
        imp->replace(nf, Facet::id.get());
        f = loc.mImp.mPtr->facets_[i];
    }
    return *(const Facet*)f;
}

template <class C, class O = ostreambuf_iterator<C> >
class num_put : public locale::facet {
public:
    typedef C char_type;
    typedef O iter_type;

    explicit num_put(size_t refs = 0) : locale::facet(refs) {}
    iter_type put(iter_type out, ios_base& str, char_type fill, long v) const { return do_put(out, str, fill, v); }
    iter_type put(iter_type out, ios_base& str, char_type fill, unsigned long v) const {
        return do_put(out, str, fill, v);
    }

    static locale::id id;

protected:
    virtual ~num_put();
    virtual iter_type do_put(iter_type out, ios_base& str, char_type fill, bool v) const;
    virtual iter_type do_put(iter_type out, ios_base& str, char_type fill, long v) const;
    virtual iter_type do_put(iter_type out, ios_base& str, char_type fill, unsigned long v) const;
    virtual iter_type do_put(iter_type out, ios_base& str, char_type fill, long long v) const;
    virtual iter_type do_put(iter_type out, ios_base& str, char_type fill, unsigned long long v) const;
    virtual iter_type do_put(iter_type out, ios_base& str, char_type fill, double v) const;
    virtual iter_type do_put(iter_type out, ios_base& str, char_type fill, long double v) const;
    virtual iter_type do_put(iter_type out, ios_base& str, char_type fill, const void* v) const;
};

template <class C, class O>
locale::id num_put<C, O>::id;

template <class C, class O>
num_put<C, O>::~num_put() {}

// inferred: forwards to the long double one (0x8023F5A4)
template <class C, class O>
typename num_put<C, O>::iter_type num_put<C, O>::do_put(iter_type out, ios_base& str, char_type fill, double v) const {
    return do_put(out, str, fill, (long double)v);
}

// inferred: a narrow literal as a string of the character type (weak copy 0x80243514)
inline string __literal(const char* s, char) {
    return string(s);
}

// inferred: the ios_base flags used by num_put (only used here; dec 0x02, hex 0x08, oct 0x40)
enum {
    __boolalpha_unk = 0x01,
    __fixed_unk = 0x04,
    __hex_unk = 0x08,
    __internal_unk = 0x10,
    __left_unk = 0x20,
    __oct_unk = 0x40,
    __scientific_unk = 0x100,
    __basefield_unk = 0x4A,
    __adjustfield_unk = 0xB0,
    __showbase_unk = 0x200,
    __showpoint_unk = 0x400,
    __showpos_unk = 0x800,
    __uppercase_unk = 0x4000
};

template <class C>
class ctype;

// inferred: the char ctype facet (constructor 0x8069xxxx in MSL locale.cpp); vtable slots from the calls of
// the digit helpers (do_widen at 0x1C)
template <>
class ctype<char> : public locale::facet {
public:
    explicit ctype(const unsigned short* tab = 0, bool del = false, size_t refs = 0);
    char widen(char c) const { return do_widen(c); }
    const char* toupper(char*, const char*) const;
    string widen(const string&) const;

    static locale::id id;

protected:
    virtual ~ctype();
    virtual char do_toupper(char c) const;
    virtual const char* do_toupper(char* low, const char* high) const;
    virtual char do_tolower(char c) const;
    virtual const char* do_tolower(char* low, const char* high) const;
    virtual char do_widen(char c) const;

    char m08[0x10]; // inferred: the facet is 0x18 bytes (new in use_facet, 0x80393CA8)
};

// inferred: std::reverse as inlined in the digit helpers
template <class I>
inline void __reverse_unk(I first, I last, random_access_iterator_tag) {
    if (first != last) {
        while (first < --last) {
            char t = *first;
            *first = *last;
            *last = t;
            ++first;
        }
    }
}
template <class I>
inline void __reverse_unk(I first, I last) {
    __reverse_unk(first, last, random_access_iterator_tag());
}

// inferred: a name of a facet, or nan and inf (one inline level more than operator= alone: the stack slots of the
// iterator tags are in the order of the original, 0x80243188 and 0x8023F848)
template <class C>
inline void __set_name_unk(basic_string<C>& s, const basic_string<C>& n) { s = n; }

template <class C>
class numpunct : public locale::facet {
public:
    typedef C char_type;
    typedef basic_string<C> string_type;

    // inferred: inlined in num_put::do_put(bool) (0x8023C0C0); the names are literals of .data
    explicit numpunct(size_t refs = 0) : locale::facet(refs), decimal_point_('.'), thousands_sep_(',') {
        __set_name_unk(truename_, __literal("true", C()));
        __set_name_unk(falsename_, __literal("false", C()));
    }

    char_type decimal_point() const;
    char_type thousands_sep() const;
    string_type grouping() const;
    string_type truename() const;
    string_type falsename() const;

    static locale::id id;

protected:
    virtual ~numpunct();
    virtual char_type do_decimal_point() const;
    virtual char_type do_thousands_sep() const;
    virtual string_type do_grouping() const;
    virtual string_type do_truename() const;
    virtual string_type do_falsename() const;

    char_type decimal_point_;  // 0x08
    char_type thousands_sep_;  // 0x09
    string grouping_;          // 0x0C
    string_type truename_;     // 0x18
    string_type falsename_;    // 0x24
};

template <class C>
locale::id numpunct<C>::id;


template <class C>
typename numpunct<C>::string_type numpunct<C>::truename() const {
    return do_truename();
}
template <class C>
typename numpunct<C>::string_type numpunct<C>::falsename() const {
    return do_falsename();
}
// NONMATCHING: 55%% - the short copy of the string is scheduled differently (the original saves r30/r31
// first and copies word 1 before word 0; ctype<char>::widen 0x80241C20 has this file's order)
template <class C>
typename numpunct<C>::string_type numpunct<C>::do_truename() const {
    return truename_;
}
// NONMATCHING: 55%% - the short copy of the string is scheduled differently (the original saves r30/r31
// first and copies word 1 before word 0; ctype<char>::widen 0x80241C20 has this file's order)
template <class C>
typename numpunct<C>::string_type numpunct<C>::do_falsename() const {
    return falsename_;
}
template <class C>
typename numpunct<C>::char_type numpunct<C>::do_decimal_point() const {
    return decimal_point_;
}
template <class C>
typename numpunct<C>::string_type numpunct<C>::grouping() const {
    return do_grouping();
}
// NONMATCHING: 55%% - the short copy of the string is scheduled differently (the original saves r30/r31
// first and copies word 1 before word 0; ctype<char>::widen 0x80241C20 has this file's order)
template <class C>
typename numpunct<C>::string_type numpunct<C>::do_grouping() const {
    return grouping_;
}
template <class C>
typename numpunct<C>::char_type numpunct<C>::do_thousands_sep() const {
    return thousands_sep_;
}
template <class C>
numpunct<C>::~numpunct() {}

// inferred: inserts the thousands separator in the integer part of a formatted float (the digits before the
// decimal point dp, or the whole string), following the grouping (weak copy 0x802428D8)
template <class C, class S>
void __put_grouping_float(C dp, C sep, const S& grouping, S& s) {
    if (grouping.size() != 0 && s.size() > 1) {
        typename S::size_type pos = s.find(dp);
        if (pos == S::npos) {
            pos = s.size();
        }
        typename S::size_type gi = 0;
        unsigned char g = grouping.data()[0];
        unsigned int cnt = 0;
        while (--pos != 0) {
            if (++cnt == g) {
                s.replace(pos, 0, 1, sep);
                if (++gi < grouping.size()) {
                    g = grouping[gi];
                }
                cnt = 0;
            }
        }
    }
}

// inferred: use_facet for the numpunct of a locale: here the table of the locale is read before the facet is built
// (0x802430A8; the ctype ones read it after)
template <class Facet>
inline void __install_unk(const locale& loc) {
    const tr1::__shared_ptr_base_unk<__locale_imp>& sp = loc.mImp;
    __locale_imp* imp = sp.mPtr;
    Facet* f = new Facet;
    imp->replace(f, Facet::id.get());
}
template <class C>
inline const numpunct<C>& __use_numpunct_unk(const locale& loc) {
    const tr1::__shared_ptr_base_unk<__locale_imp>& sp = loc.mImp;
    size_t i = numpunct<C>::id.get();
    const locale::facet* f;
    if (i >= sp.mPtr->facets_.size() || (f = sp.mPtr->facets_[i]) == 0) {
        __install_unk<numpunct<C> >(loc);
        f = sp.mPtr->facets_[i];
    }
    return *(const numpunct<C>*)f;
}

// inferred: digits of an unsigned integer in the base of the stream flags (8, 10 or 16, upper case letters
// with uppercase), grouped with the numpunct of the stream unless noGroup, written backwards then reversed;
// returns their count (weak copies 0x80242A8C for unsigned long long and 0x80242FF4 for unsigned long; name
// invented)
// inferred: the flags as a small object (the test for uppercase is made from the masked value, 0x80243388)
struct __fmtmask_unk {
    __fmtmask_unk(int v) : v_(v) {}
    __fmtmask_unk operator&(__fmtmask_unk o) const { return __fmtmask_unk(v_ & o.v_); }
    operator bool() const { return v_ != 0; }

    int v_;
};
template <class C, class U>
int __put_digits_unk(ios_base& str, U v, C* buf, const ctype<C>& ct, bool noGroup) {
    locale loc = str.getloc();
    if (v == 0) {
        *buf = ct.widen('0');
        return 1;
    }
    const numpunct<C>& np = __use_numpunct_unk<C>(loc);
    unsigned int base = 10;
    switch (str.flags() & __basefield_unk) {
    case __oct_unk:
        base = 8;
        break;
    case __hex_unk:
        base = 16;
        break;
    }
    C* p = buf;
    string g = np.grouping();
    bool group = g.size() != 0;
    unsigned int gi = 0;
    unsigned char cnt = 0;
    unsigned char gsize = 0;
    if (group) {
        gsize = g[0];
        if (gsize == 0) {
            group = false;
        }
    }
    if (noGroup) {
        group = false;
    }
    C sep = group ? np.thousands_sep() : C();
    bool upper = (__fmtmask_unk(str.flags()) & __fmtmask_unk(__uppercase_unk)).v_;
    while (v != 0) {
        U d = v % base;
        C c;
        if (d < 10) {
            c = ct.widen((char)('0' + d));
        } else if (upper) {
            c = ct.widen((char)('A' - 10 + d));
        } else {
            c = ct.widen((char)('a' - 10 + d));
        }
        *p++ = c;
        v /= base;
        if (v != 0 && group && ++cnt == gsize) {
            *p++ = sep;
            if (++gi < g.size()) {
                gsize = g[gi];
                if (gsize == 0) {
                    group = false;
                }
            }
            cnt = 0;
        }
    }
    __reverse_unk(buf, p);
    return p - buf;
}

// inferred: writes a prefix and a body padded with the fill character to the width of the stream (before them
// unless left or internal adjusted, between them when internal, after them when left), then clears the width
// (inlined by the integer do_put functions; name invented)
template <class C, class O>
inline O __put_padded_unk(O out, ios_base& str, C fill, const C* pre, int npre, const C* body, int n) {
    int pad = 0;
    if (str.mWidth > npre + n) {
        pad = str.mWidth - (npre + n);
    }
    unsigned int adjust = str.flags() & __adjustfield_unk;
    if (adjust != __left_unk && adjust != __internal_unk) {
        for (int i = 0; i < pad; i++) {
            *out++ = fill;
        }
    }
    for (int i = 0; i < npre; i++) {
        *out++ = *pre++;
    }
    if (adjust == __internal_unk) {
        for (int i = 0; i < pad; i++) {
            *out++ = fill;
        }
    }
    for (int i = 0; i < n; i++) {
        *out++ = *body++;
    }
    if (adjust == __left_unk) {
        for (int i = 0; i < pad; i++) {
            *out++ = fill;
        }
    }
    str.mWidth = 0;
    return out;
}

// inferred: the same padded output of a prefix and a body held in local arrays (inlined by the integer
// do_put functions; name invented)
template <class C, class O, int N, int M>
inline O __put_padded_buf_unk(O out, ios_base& str, C fill, const C (&pre)[N], int npre, const C (&body)[M], int n) {
    const C* p;
    int pad = 0;
    if (str.mWidth > npre + n) {
        pad = str.mWidth - (npre + n);
    }
    unsigned int adjust = str.flags() & __adjustfield_unk;
    if (adjust != __left_unk && adjust != __internal_unk) {
        for (int i = 0; i < pad; i++) {
            *out++ = fill;
        }
    }
    p = pre;
    for (int i = 0; i < npre; i++) {
        *out++ = *p++;
    }
    if (adjust == __internal_unk) {
        for (int i = 0; i < pad; i++) {
            *out++ = fill;
        }
    }
    const C* q = body;
    for (int i = 0; i < n; i++) {
        *out++ = *q++;
    }
    if (adjust == __left_unk) {
        for (int i = 0; i < pad; i++) {
            *out++ = fill;
        }
    }
    str.mWidth = 0;
    return out;
}

// inferred: the same with the body in a string (do_put(long double); name invented)
template <class C, class O, int N>
inline O __put_padded_pre_unk(O out, ios_base& str, C fill, const C (&pre)[N], int npre, const C* body, int n) {
    int pad = 0;
    if (str.mWidth > npre + n) {
        pad = str.mWidth - (npre + n);
    }
    unsigned int adjust = str.flags() & __adjustfield_unk;
    if (adjust != __left_unk && adjust != __internal_unk) {
        for (int i = 0; i < pad; i++) {
            *out++ = fill;
        }
    }
    const C* p = pre;
    for (int i = 0; i < npre; i++) {
        *out++ = *p++;
    }
    if (adjust == __internal_unk) {
        for (int i = 0; i < pad; i++) {
            *out++ = fill;
        }
    }
    const C* q = body;
    for (int i = 0; i < n; i++) {
        *out++ = *q++;
    }
    if (adjust == __left_unk) {
        for (int i = 0; i < pad; i++) {
            *out++ = fill;
        }
    }
    str.mWidth = 0;
    return out;
}

// inferred: octal output with a leading 0 (zero or showbase) (inlined by the integer do_put; name invented)
template <class C, class O, class U>
inline O __put_oct_unk(O out, ios_base& str, C fill, U v) {
    const ctype<C>& ct = use_facet<ctype<C> >(str.getloc());
    C buf[0x38];
    C* p = buf;
    int n = 0;
    if (v == 0 || (str.flags() & __showbase_unk) != 0) {
        *p++ = ct.widen('0');
        n = 1;
    }
    if (v != 0) {
        n += __put_digits_unk(str, v, p, ct, false);
    }
    return __put_padded_buf_unk(out, str, fill, buf, 0, buf, n);
}

// inferred: hexadecimal output with 0x or 0X (showbase, uppercase) (inlined by the integer do_put; name
// invented)
template <class C, class O, class U>
inline O __put_hex_unk(O out, ios_base& str, C fill, U v) {
    int npre = 0;
    const ctype<C>& ct = use_facet<ctype<C> >(str.getloc());
    C pre[3]; // inferred: larger than the two characters used (a 2 byte array is written before the flags are read)
    if ((str.flags() & __showbase_unk) != 0) {
        pre[0] = ct.widen('0');
        if ((str.flags() & __uppercase_unk) != 0) {
            pre[1] = ct.widen('X');
        } else {
            pre[1] = ct.widen('x');
        }
        npre = 2;
    }
    C buf[0x20];
    int n = __put_digits_unk(str, v, buf, ct, false);
    return __put_padded_buf_unk(out, str, fill, pre, npre, buf, n);
}
// inferred: the same with the digits in a buffer of the caller (0x8023FD90: one object with the text and the digits)
template <class C, class O, class U>
inline O __put_hex_to_unk(O out, ios_base& str, C fill, U v, C (&buf)[0x20]) {
    int npre = 0;
    const ctype<C>& ct = use_facet<ctype<C> >(str.getloc());
    C pre[3]; // inferred: larger than the two characters used (a 2 byte array is written before the flags are read)
    if ((str.flags() & __showbase_unk) != 0) {
        pre[0] = ct.widen('0');
        if ((str.flags() & __uppercase_unk) != 0) {
            pre[1] = ct.widen('X');
        } else {
            pre[1] = ct.widen('x');
        }
        npre = 2;
    }
    int n = __put_digits_unk(str, v, buf, ct, false);
    return __put_padded_buf_unk(out, str, fill, pre, npre, buf, n);
}

// inferred: decimal output of an unsigned integer (inlined by the integer do_put; name invented)
template <class C, class O, class U>
inline O __put_udec_unk(O out, ios_base& str, C fill, U v) {
    const ctype<C>& ct = use_facet<ctype<C> >(str.getloc());
    C buf[0x28];
    int n = __put_digits_unk(str, v, buf, ct, false);
    return __put_padded_buf_unk(out, str, fill, buf, 0, buf, n);
}

// inferred: decimal output of a signed integer with a - sign (or + with showpos) (inlined by the integer
// do_put; name invented)
template <class C, class O, class S, class U>
inline O __put_sdec_unk(O out, ios_base& str, C fill, S v) {
    const ctype<C>& ct = use_facet<ctype<C> >(str.getloc());
    C pre[1];
    int npre = 0;
    if (v >= 0 && (str.flags() & __showpos_unk) != 0) {
        pre[0] = ct.widen('+');
        npre = 1;
    } else if (v < 0) {
        npre = 1;
        pre[0] = ct.widen('-');
        v = -v;
    }
    C buf[0x28];
    int n = __put_digits_unk(str, (U)v, buf, ct, false);
    return __put_padded_buf_unk(out, str, fill, pre, npre, buf, n);
}

// inferred: output of an unsigned integer in the base of the stream; the digits through __put_digits_unk with
// the ctype of the stream (inlined by do_put for unsigned long and unsigned long long; name invented)
template <class C, class O, class U>
inline O __put_unsigned_unk(const O& out, ios_base& str, C fill, U v) {
    switch (str.flags() & __basefield_unk) {
    case __oct_unk:
        return __put_oct_unk(out, str, fill, v);
    case __hex_unk:
        return __put_hex_unk(out, str, fill, v);
    default:
        return __put_udec_unk(out, str, fill, v);
    }
}

// inferred: output of a signed integer: octal and hexadecimal as unsigned, decimal with a - sign (or + with
// showpos) (inlined by do_put for long and long long; name invented)
template <class C, class O, class S, class U>
inline O __put_signed_unk(const O& out, ios_base& str, C fill, S v) {
    switch (str.flags() & __basefield_unk) {
    case __oct_unk:
        return __put_oct_unk(out, str, fill, (U)v);
    case __hex_unk:
        return __put_hex_unk(out, str, fill, (U)v);
    default:
        return __put_sdec_unk<C, O, S, U>(out, str, fill, v);
    }
}

template <class C, class O>
typename num_put<C, O>::iter_type num_put<C, O>::do_put(iter_type out, ios_base& str, char_type fill, long v) const {
    switch (str.flags() & __basefield_unk) {
    case __oct_unk:
        return __put_oct_unk(out, str, fill, (unsigned long)v);
    case __hex_unk:
        return __put_hex_unk(out, str, fill, (unsigned long)v);
    default:
        return __put_sdec_unk<C, O, long, unsigned long>(out, str, fill, v);
    }
}

template <class C, class O>
typename num_put<C, O>::iter_type num_put<C, O>::do_put(iter_type out, ios_base& str, char_type fill,
                                                        long long v) const {
    switch (str.flags() & __basefield_unk) {
    case __oct_unk:
        return __put_oct_unk(out, str, fill, (unsigned long long)v);
    case __hex_unk:
        return __put_hex_unk(out, str, fill, (unsigned long long)v);
    default:
        return __put_sdec_unk<C, O, long long, unsigned long long>(out, str, fill, v);
    }
}

template <class C, class O>
typename num_put<C, O>::iter_type num_put<C, O>::do_put(iter_type out, ios_base& str, char_type fill,
                                                        unsigned long v) const {
    switch (str.flags() & __basefield_unk) {
    case __oct_unk:
        return __put_oct_unk(out, str, fill, (unsigned long)v);
    case __hex_unk:
        return __put_hex_unk(out, str, fill, (unsigned long)v);
    default:
        return __put_udec_unk(out, str, fill, v);
    }
}

template <class C, class O>
typename num_put<C, O>::iter_type num_put<C, O>::do_put(iter_type out, ios_base& str, char_type fill,
                                                        unsigned long long v) const {
    switch (str.flags() & __basefield_unk) {
    case __oct_unk:
        return __put_oct_unk(out, str, fill, (unsigned long long)v);
    case __hex_unk:
        return __put_hex_unk(out, str, fill, (unsigned long long)v);
    default:
        return __put_udec_unk(out, str, fill, v);
    }
}

// inferred: saves the format state of a stream (flags, width, precision and exceptions) and restores it, which
// clears the state again (inlined by do_put(const void*); name invented)
// inferred: bitmask operators of the stream flags (the masks of setf are built as 16 bit values, 0x8023FD90)
inline ios_base::fmtflags operator~(ios_base::fmtflags a) {
    return ios_base::fmtflags((unsigned short)~int(a));
}
inline ios_base::fmtflags operator&(ios_base::fmtflags a, ios_base::fmtflags b) {
    return ios_base::fmtflags(int(a) & int(b));
}
inline ios_base::fmtflags operator|(ios_base::fmtflags a, ios_base::fmtflags b) {
    return ios_base::fmtflags(int(a) | int(b));
}
// inferred: ios_base::setf with one and two arguments
inline void __setf_unk(ios_base& s, ios_base::fmtflags f) {
    s.mFlags = ios_base::fmtflags(s.mFlags) | f;
}
inline void __setf_unk(ios_base& s, ios_base::fmtflags f, ios_base::fmtflags mask) {
    s.mFlags = (ios_base::fmtflags(s.mFlags) & ~mask);
    s.mFlags |= f & mask;
}
struct __save_format_unk {
    explicit __save_format_unk(ios_base& s)
        : str_(s), width_(s.mWidth), precision_(s.mPrecision), flags_(s.flags()), exceptions_(s.mExceptions) {}
    ~__save_format_unk() {
        str_.mFlags = flags_;
        str_.mWidth = width_;
        str_.mPrecision = precision_;
        str_.exceptions((ios_base::iostate)exceptions_);
    }

    ios_base& str_;
    streamsize width_;
    streamsize precision_;
    unsigned short flags_;
    unsigned char exceptions_;
};

// inferred: pointer output (0x8023FD90): formatted as 0x and eight hexadecimal digits padded with zeros to ten
// characters (internal), with the format of the stream saved and restored around it; then the ten characters
// padded with the fill character to the width of the stream
template <class C, class O>
typename num_put<C, O>::iter_type num_put<C, O>::do_put(iter_type out, ios_base& str, char_type fill,
                                                        const void* v) const {
    struct {
        C text[12];
        C digits[0x20];
    } buf;
    {
        __save_format_unk save(str);
        __setf_unk(str, ios_base::fmtflags(__hex_unk), ios_base::fmtflags(__basefield_unk));
        __setf_unk(str, ios_base::fmtflags(__showbase_unk));
        __setf_unk(str, ios_base::fmtflags(__internal_unk), ios_base::fmtflags(__adjustfield_unk));
        str.mWidth = 10;
        const ctype<C>& ct = use_facet<ctype<C> >(str.getloc());
        C zero = ct.widen('0');
        __put_hex_to_unk(buf.text, str, zero, (unsigned long)v, buf.digits);
    }
    return __put_padded_buf_unk(out, str, fill, buf.text, 0, buf.text, 10);
}

// inferred: bool output (0x8023C0C0): without boolalpha as a long; else the true or false name of the
// numpunct of the stream, padded with the fill character to the width (left, internal or right), which is
// cleared
template <class C, class O>
typename num_put<C, O>::iter_type num_put<C, O>::do_put(iter_type out, ios_base& str, char_type fill, bool v) const {
    if ((str.flags() & __boolalpha_unk) != 0) {
        const numpunct<C>& np = __use_numpunct_unk<C>(str.getloc());
        basic_string<C> s = v ? np.truename() : np.falsename();
        C pre[1]; // inferred: no prefix
        return __put_padded_pre_unk(out, str, fill, pre, 0, s.data(), (int)s.size());    }
    return do_put(out, str, fill, (long)v);
}

// inferred: integer output (weak copy 0x8023BA10): octal and hexadecimal go through the unsigned long put;
// a failed put sets badbit and failbit
// NONMATCHING: 27% - the original inlines the sentry constructor and destructor (and the flush of the tied stream
// down to an out of line sentry), here they are called (std/ostream.h, defined in atn/WordWrap_unk)
template <class C, class T>
basic_ostream<C, T>& basic_ostream<C, T>::operator<<(int n) {
    sentry s(*this);
    if (s.mOk) {
        typedef num_put<C, ostreambuf_iterator<C, T> > facet_type;
        const facet_type& np = use_facet<facet_type>(this->getloc());
        bool failed;
        unsigned short base = this->flags() & __basefield_unk;
        if (base == __oct_unk || base == __hex_unk) {
            failed = np.put(ostreambuf_iterator<C, T>(*this), *this, this->mFill, (unsigned long)n).failed();
        } else {
            failed = np.put(ostreambuf_iterator<C, T>(*this), *this, this->mFill, (long)n).failed();
        }
        if (failed) {
            this->clear((ios_base::iostate)(this->mState | ios_base::badbit | ios_base::failbit));
        }
    }
    return *this;
}

} // namespace std

#endif
