// MSL C++ locale.cpp (name inferred): the locale tables, locale::classic/__global and the ctype/codecvt
// facets. inferred: own translation unit 0x80691E50-0x806952C4 (second string pool 0x80766688, its __sinit
// sets the guards of the facet ids).
#include "msl_iostream_unk.h"
#include "msl_string_members_unk.h"

// inferred: fpclassify and the decimal conversion of MSL C (math.h and ansi_fp.h; both headers pull types.h,
// whose placement new clashes with the one of msl_iostream_unk.h)
#define FP_NAN 1
#define FP_INFINITE 2
#define fpclassify(x) __fpclassifyd((double)(x))

extern "C" {
// inferred: _MSL_CANT_THROW in both (the cleanup range of 0x80693884 starts after their calls, extab 0x800079E0)
int __fpclassifyd(double) _MSL_CANT_THROW;

typedef struct decimal {
    char sign;
    char unk1;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[36];
        unsigned char unk41;
    } sig;
} decimal;

typedef struct decform {
    char style;
    char unk1;
    short digits;
} decform;

void __num2dec(const decform*, double, decimal*) _MSL_CANT_THROW;
}

namespace std {

size_t locale::id::__id_count_;

// inferred: the mutex of the locale tables, built on first use and dropped at exit (pointer 0x808803A0,
// storage 0x80880398, flag 0x808803A4)
static double __locale_mutex_storage_unk;
static Metrowerks::recursive_mutex* __locale_mutex_ptr_unk;
static bool __locale_mutex_ready_unk;

static void __destroy_locale_mutex_unk() {
    if (__locale_mutex_ptr_unk != 0) {
        __locale_mutex_ptr_unk->~recursive_mutex();
        __locale_mutex_ptr_unk = 0;
    }
}

inline Metrowerks::recursive_mutex& __locale_mutex_get_unk() {
    if (__locale_mutex_ptr_unk == 0) {
        __locale_mutex_ptr_unk = new (&__locale_mutex_storage_unk) Metrowerks::recursive_mutex;
        atexit(__destroy_locale_mutex_unk);
    }
    return *__locale_mutex_ptr_unk;
}

inline Metrowerks::recursive_mutex& __locale_mutex_unk() {
    if (!__locale_mutex_ready_unk) {
        __locale_mutex_get_unk();
    }
    __locale_mutex_ready_unk = true;
    return __locale_mutex_get_unk();
}

// inferred: one inline level more than classic() (stack slots of the two inlined placement news)
inline Metrowerks::recursive_mutex& __locale_imp_mutex_unk() {
    return __locale_mutex_unk();
}

// inferred: functions without callers that the linker dropped. Trace of each one, in the order of the copies and of the
// string pool:
// - insertions in the two range tables: vector::__insert_one_unk (0x80694790, 0x80694C38) comes before get_deleter
//   (0x806950E0); without another user of them it comes after
// - a list of facets built under the lock: ~vector (0x80691E68) and ~scoped_lock (0x80691EE4) come before ~__locale_imp
void __insert_range_unk(vector<__range_entry_unk<wchar_t> >& t, const __range_entry_unk<wchar_t>& e) {
    t.insert(t.begin(), e);
}

void __insert_range_unk(vector<__range_entry_unk<ctype_base::mask> >& t, const __range_entry_unk<ctype_base::mask>& e) {
    t.insert(t.begin(), e);
}

size_t __count_facets_unk(const __locale_imp& x) {
    Metrowerks::scoped_lock<Metrowerks::recursive_mutex> lock(__locale_imp_mutex_unk());
    vector<locale::facet*> v;
    v.resize(x.facets_.size());
    return v.size();
}

__locale_imp::~__locale_imp() throw() {
    Metrowerks::scoped_lock<Metrowerks::recursive_mutex> lock(__locale_imp_mutex_unk());
    size_t n = facets_.size();
    for (size_t i = 0; i < n; ++i) {
        locale::facet* f = facets_[i];
        if (f != 0) {
            delete f->__release_unk();
        }
    }
}

void __locale_imp::replace(locale::facet* f, size_t id) {
    ++f->refs_;
    if (id >= facets_.size()) {
        try {
            facets_.resize(id + 1);
        } catch (...) {
            delete f->__release_unk();
            throw;
        }
    }
    locale::facet*& p = facets_[id];
    if (p != 0) {
        delete p->__release_unk();
    }
    p = f;
}

// inferred: function without callers that the linker dropped: "basic_string: out_of_range" (the constructor of a part of a
// string) is in the pool between the strings of replace and "C"
size_t __sub_size_unk(const string& s, size_t pos, size_t n) {
    string t(s, pos, n);
    return t.size();
}

// inferred: guard 0x808803A5, object 0x808803A8
locale& locale::__global() throw() {
    static locale global_(classic());
    return global_;
}

// inferred: the classic locale, built once under the locale mutex (guard 0x808803B0, object 0x808803B8)
const locale& locale::classic() throw() {
    Metrowerks::scoped_lock<Metrowerks::recursive_mutex> lock(__locale_imp_mutex_unk());
    static locale classic_(tr1::shared_ptr<__locale_imp>(new __locale_imp("C")));
    return classic_;
}


// inferred: function without callers that the linker dropped: "*" (the name of a combined locale) is in the pool after "C"
void __set_name_unk(string& s) {
    const char* name = "*";
    s.do_replace(0, s.size(), name, name + 1, random_access_iterator_tag());
}

ctype<char>::ctype(const mask* tab, bool del, size_t refs)
    : locale::facet(refs), table_(tab), lower_(__lower_mapC), upper_(__upper_mapC), del_(del) {
    if (table_ == 0) {
        table_ = __ctype_mapC;
        del_ = false;
    }
}

ctype<char>::~ctype() {
    if (del_) {
        delete[] table_;
    }
}

char ctype<char>::do_toupper(char c) const {
    return upper_[(unsigned char)c];
}

const char* ctype<char>::do_toupper(char* low, const char* high) {
    for (; low < high; ++low) {
        *low = ctype<char>::do_toupper(*low);
    }
    return high;
}

char ctype<char>::do_tolower(char c) const {
    return lower_[(unsigned char)c];
}

const char* ctype<char>::do_tolower(char* low, const char* high) {
    for (; low < high; ++low) {
        *low = ctype<char>::do_tolower(*low);
    }
    return high;
}

char ctype<char>::do_widen(char c) const {
    return c;
}

const char* ctype<char>::do_widen(const char* low, const char* high, char* to) const {
    memcpy(to, low, high - low);
    return high;
}

char ctype<char>::do_narrow(char c, char dfault) const {
    return c;
}

const char* ctype<char>::do_narrow(const char* low, const char* high, char dfault, char* to) const {
    memcpy(to, low, high - low);
    return high;
}

// inferred: the classification and case tables of the "C" locale as ranges (constants in .sdata 0x8087EC80)
ctype<wchar_t>::ctype(size_t refs) : locale::facet(refs) {
    __range_map_unk<mask>::insert(table_, L'\x00', L'\x08', cntrl);
    __range_map_unk<mask>::insert(table_, L'\t', mask(space | cntrl | blank));
    __range_map_unk<mask>::insert(table_, L'\n', L'\r', mask(space | cntrl));
    __range_map_unk<mask>::insert(table_, L'\x0E', L'\x1F', cntrl);
    __range_map_unk<mask>::insert(table_, L' ', mask(space | print | blank));
    __range_map_unk<mask>::insert(table_, L'!', L'/', mask(punct | print | graph));
    __range_map_unk<mask>::insert(table_, L'0', L'9', mask(xdigit | print | graph | digit));
    __range_map_unk<mask>::insert(table_, L':', L'@', mask(punct | print | graph));
    __range_map_unk<mask>::insert(table_, L'A', L'F', mask(xdigit | upper | print | graph | alpha));
    __range_map_unk<mask>::insert(table_, L'G', L'Z', mask(upper | print | graph | alpha));
    __range_map_unk<mask>::insert(table_, L'[', L'`', mask(punct | print | graph));
    __range_map_unk<mask>::insert(table_, L'a', L'f', mask(xdigit | lower | print | graph | alpha));
    __range_map_unk<mask>::insert(table_, L'g', L'z', mask(lower | print | graph | alpha));
    __range_map_unk<mask>::insert(table_, L'{', L'~', mask(punct | print | graph));
    __range_map_unk<mask>::insert(table_, L'\x7F', cntrl);
    __range_map_unk<wchar_t>::insert(lower_, numeric_limits<wchar_t>::min(), numeric_limits<wchar_t>::max(), numeric_limits<wchar_t>::min(),
                  numeric_limits<wchar_t>::max());
    __range_map_unk<wchar_t>::insert(lower_, L'A', L'Z', L'a', L'z');
    __range_map_unk<wchar_t>::insert(upper_, numeric_limits<wchar_t>::min(), numeric_limits<wchar_t>::max(), numeric_limits<wchar_t>::min(),
                  numeric_limits<wchar_t>::max());
    __range_map_unk<wchar_t>::insert(upper_, L'a', L'z', L'A', L'Z');
}

ctype<wchar_t>::~ctype() {}

const wchar_t* ctype<wchar_t>::do_is(const wchar_t* low, const wchar_t* high, mask* vec) const {
    // inferred: the flag is a second exit of the loop that never happens. Trace: the original computes the count before
    // its only guard (addi, subf, srwi, mtctr, cmplw, bge), which MWCC does only in loops with two exits (do_scan_is)
    int more = 1;
    for (; low < high && more; ++low, ++vec) {
        *vec = __range_map_unk<mask>::find(table_, *low);
    }
    return high;
}

// inferred: the class of the character in a local, then the and with the mask as a mask
const wchar_t* ctype<wchar_t>::do_scan_is(mask m, const wchar_t* low, const wchar_t* high) const {
    for (; low < high; ++low) {
        mask v = __range_map_unk<mask>::find(table_, *low);
        if ((mask)(v & m)) {
            break;
        }
    }
    return low;
}

const wchar_t* ctype<wchar_t>::do_scan_not(mask m, const wchar_t* low, const wchar_t* high) const {
    for (; low < high; ++low) {
        mask v = __range_map_unk<mask>::find(table_, *low);
        if (!(mask)(v & m)) {
            break;
        }
    }
    return low;
}

const wchar_t* ctype<wchar_t>::do_toupper(wchar_t* low, const wchar_t* high) const {
    // inferred: second exit, see do_is
    int more = 1;
    for (; low < high && more; ++low) {
        *low = __range_map_unk<wchar_t>::find(upper_, *low);
    }
    return high;
}

const wchar_t* ctype<wchar_t>::do_tolower(wchar_t* low, const wchar_t* high) const {
    // inferred: second exit, see do_is
    int more = 1;
    for (; low < high && more; ++low) {
        *low = __range_map_unk<wchar_t>::find(lower_, *low);
    }
    return high;
}

const char* ctype<wchar_t>::do_widen(const char* low, const char* high, wchar_t* to) const {
    for (; low < high; ++low, ++to) {
        *to = ctype<wchar_t>::do_widen(*low);
    }
    return high;
}

const wchar_t* ctype<wchar_t>::do_narrow(const wchar_t* low, const wchar_t* high, char dfault, char* to) const {
    while (low < high) {
        *to++ = do_narrow(*low++, dfault);
    }
    return high;
}

char ctype<wchar_t>::do_narrow(wchar_t c, char dfault) const {
    if (c > 0xFF) {
        return dfault;
    }
    return (char)c;
}

codecvt<char, char, int>::codecvt(size_t refs) : locale::facet(refs) {}

codecvt<char, char, int>::~codecvt() {}

codecvt<wchar_t, char, int>::codecvt(size_t refs) : locale::facet(refs) {}

// inferred: the wide characters are written as their two bytes, high byte first
codecvt_base::result codecvt<wchar_t, char, int>::do_out(int& state, const wchar_t* from, const wchar_t* from_end,
                                                         const wchar_t*& from_next, char* to, char* to_end,
                                                         char*& to_next) const {
    from_next = from;
    to_next = to;
    for (; from_next < from_end && to_next < to_end - 1; ++from_next, to_next += 2) {
        const char* p = (const char*)from_next;
        to_next[0] = p[0];
        to_next[1] = p[1];
    }
    if (from_next < from_end) {
        return partial;
    }
    return ok;
}

codecvt_base::result codecvt<wchar_t, char, int>::do_in(int& state, const char* from, const char* from_end,
                                                        const char*& from_next, wchar_t* to, wchar_t* to_end,
                                                        wchar_t*& to_next) const {
    from_next = from;
    to_next = to;
    for (; from_next < from_end - 1 && to_next < to_end; from_next += 2, ++to_next) {
        char* p = (char*)to_next;
        p[0] = from_next[0];
        p[1] = from_next[1];
    }
    if (from_next < from_end) {
        return partial;
    }
    return ok;
}

// inferred: the decimal digits of a double for num_put (built by 0x80693884, rounded by 0x80693AB8; both are
// called from the num_put inlined in atn/EffectManager 0x80241700): the digits as values 0-9, the exponent of
// the first digit and the class of the number (0 finite, 1 NaN, 2 infinite)
struct __decimal_unk {
    __decimal_unk(double x);
    int __round_dir_unk(size_t n) const;
    string __round_unk(int n, long& exp) const;

    string digits;
    short exp;
    short cls;
};

__decimal_unk::__decimal_unk(double x) : exp(0), cls(0) {
    if (fpclassify(x) == FP_INFINITE) {
        cls = 2;
        return;
    }
    if (fpclassify(x) == FP_NAN) {
        cls = 1;
        return;
    }
    decform f;
    f.style = 0;
    f.digits = 32;
    decimal dec;
    __num2dec(&f, x, &dec);
    digits.reserve(dec.sig.length);
    for (unsigned int i = 0; i < dec.sig.length; i++) {
        digits += dec.sig.text[i] - '0';
    }
    exp = dec.exp + dec.sig.length - 1;
}

// inferred: rounding direction of the digits cut at n: 1 up, -1 down, 0 exactly half
int __decimal_unk::__round_dir_unk(size_t n) const {
    if (n >= digits.size()) {
        return -1;
    }
    char d = digits[n];
    if (d > 5) {
        return 1;
    }
    if (d < 5) {
        return -1;
    }
    if (digits.find_first_not_of(0, n + 1) == string::npos) {
        return 0;
    }
    return 1;
}

// inferred: the first n digits rounded half to even, as characters; a carry out of the first digit adds one
// to the exponent
string __decimal_unk::__round_unk(int n, long& exp) const {
    if (n <= 0) {
        return string();
    }
    string r(digits, 0, n);
    exp = this->exp;
    if (n < digits.size()) {
        int dir = __round_dir_unk(n);
        if (dir >= 0) {
            string::iterator last = r.end() - 1;
            string::iterator& p = last; // inferred: alias (r5 at 0x80693CFC, begin() in r6 at 0x80693D38)
            bool up = dir == 1;
            if (dir == 0) {
                up = *p % 2 != 0;
            }
            if (up) {
                while (true) {
                    if (*p < 9) {
                        ++*p;
                        break;
                    }
                    *p = 0;
                    if (p == r.begin()) {
                        r.insert(r.begin(), 1);
                        r.resize(r.size() - 1);
                        ++exp;
                        break;
                    }
                    --p;
                }
            }
        }
    }
    string::iterator e = r.end();
    for (string::iterator i = r.begin(); i < e; ++i) {
        *i += '0';
    }
    return r;
}

codecvt<wchar_t, char, int>::~codecvt() {}

int codecvt<wchar_t, char, int>::do_length(int& state, const char* from, const char* end, size_t max) const {
    return 2 * min((int)((size_t)(end - from) / 2), (int)max);
}

int codecvt<char, char, int>::do_length(int& state, const char* from, const char* end, size_t max) const {
    return min((int)(end - from), (int)max);
}

// inferred: the facet ids (0x808803C0-0x808803CC, .sbss); their (empty) initialization sets the guards
// 0x808803D0-0x808803D3 in __sinit_locale_cpp
locale::id ctype<char>::id;
locale::id ctype<wchar_t>::id;
locale::id codecvt<char, char, int>::id;
locale::id codecvt<wchar_t, char, int>::id;

} // namespace std
