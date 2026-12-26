#ifndef STD_NUM_PUT_FLOAT_UNK_H
#define STD_NUM_PUT_FLOAT_UNK_H

// inferred: the output of reals of MSL <locale> (num_put::do_put(long double) and its helpers). Same code as in
// atn/EffectManager.cpp, that keeps its own copy (weak copies 0x8023F5E0-0x80242368). File name invented.
#include "std/locale_facets_unk.h"
#include "std/string_members.h"

// MSL_C math (sign and class of a double)
extern "C" int __signbitd(double);
extern "C" int __fpclassifyd(double);

namespace std {

template <class C>
void __put_float_fixed_unk(ios_base& str, basic_string<C>& s, long double v);
template <class C>
int __put_float_scientific_unk(ios_base& str, basic_string<C>& s, long double v);
template <class C>
void __put_float_general_unk(ios_base& str, basic_string<C>& s, long double v);

template <class T, class Tr, class A>
inline void basic_string<T, Tr, A>::__pop_back_unk() {
    if (!is_long()) {
        size_type n = mShortFlags.mSize;
        mShort.mData[--n] = 0;
        mShortFlags.mSize = n;
    } else {
        size_type n = mLong.mSize - 1;
        mLong.mData[n] = 0;
        mLong.mSize = n;
    }
}
template <class T, class Tr, class A>
inline basic_string<T, Tr, A>& basic_string<T, Tr, A>::__erase_at_unk(const T* p) {
    return replace(p - &*begin(), 1, (const T*)0, (const T*)0);
}

template <class C>
inline void __append_n_unk(basic_string<C>& s, size_t n, C c) {
    s.replace(s.size(), 0, n, c);
}
// inferred: push_back, append(n, c) and insert(iterator, c) of the string as inlined here (size and count are
// evaluated before the tag of the iterator is copied)
template <class C>
inline void __append_unk(basic_string<C>& s, C c) {
    size_t n = s.size();
    random_access_iterator_tag tag;
    s.do_replace(n, 0, &c, &c + 1, tag);
}
// inferred: a zero with precision zeros after the decimal point (used twice by the fixed format)
template <class C>
inline void __put_zero_unk(ios_base& str, basic_string<C>& s, C zero, C dp) {
    int p = str.mPrecision;
    s = zero;
    if ((str.flags() & __showpoint_unk) != 0 || p > 0) {
        __append_unk<C>(s, dp);
    }
    __append_n_unk<C>(s, p, zero);
}
template <class C>
inline void __insert_unk(basic_string<C>& s, typename basic_string<C>::const_iterator i, C c) {
    s.replace(&*i - &*s.begin(), 0, &c, &c + 1);
}
// inferred: upper case of a range (MSL inline)
inline const char* ctype<char>::toupper(char* low, const char* high) const {
    return do_toupper(low, high);
}

// inferred: the decimal digits of a double (MSL locale.cpp, 0x80693884; see libs/.../MSL_C++/locale.cpp)
struct __decimal_unk {
    __decimal_unk(double);
    int __round_dir_unk(size_t) const;
    string __round_unk(int, long&) const;

    string digits;
    short exp;
    short cls;
};

// inferred: MSL inlines

// inferred: one character in place of the contents (MSL inline, declared in std/string.h)
template <class T, class Tr, class A>
inline basic_string<T, Tr, A>& basic_string<T, Tr, A>::operator=(T c) {
    T* p;
    if (is_long()) {
        mLong.mSize = 1;
        p = mLong.mData;
    } else {
        mShortFlags.mSize = 1;
        p = mShort.mData;
    }
    p[0] = c;
    p[1] = T();
    return *this;
}

// inferred: scientific format of a finite value (0x802411B8): first digit, the decimal point (with showpoint or a
// precision), precision digits, e or E, the sign and at least two exponent digits; returns the exponent (name
// invented)

// inferred: fixed format of a finite value (0x80241CB8): the digits rounded to precision places after the
// decimal point, zeros before them for a small value, the decimal point (with showpoint or a precision) and
// the thousands separators of the numpunct (name invented)

// inferred: the operator of the iterator that this file needs (named parameters in std/string.h would renumber
// the @N of every file that includes it)
template <class T>
inline __string_iterator_unk<T>& operator--(__string_iterator_unk<T>& i) {
    --i.mPtr;
    return i;
}
// inferred: erase(first, last) of the string as inlined in 0x802407CC (name invented)
template <class C>
static inline void __erase_range_unk(basic_string<C>& s, typename basic_string<C>::const_iterator first,
                                     typename basic_string<C>::const_iterator last) {
    if (first != last) {
        size_t n = &*last - &*first;
        s.erase(&*first - &*s.begin(), n);
    }
}
// inferred: removes the zeros before `last` (inlined twice in 0x802407CC; name invented)
template <class C>
static inline void __erase_zeros_unk(basic_string<C>& s, typename basic_string<C>::const_iterator last, C zero) {
    typename basic_string<C>::const_iterator first = last;
    --first;
    while (zero == *first) {
        --first;
    }
    ++first;
    __erase_range_unk<C>(s, first, last);
}

// inferred: general format (0x802407CC): scientific with precision - 1 digits after the point, turned into the
// fixed form when the exponent is in [-4, precision); without showpoint the trailing zeros and a trailing
// decimal point are removed; the format of the stream is saved and restored (name invented)

// inferred: a finite value formatted fixed, scientific or general after the flags, else nan or inf (inlined by
// do_put(long double); name invented)
template <class C>
inline void __put_float_unk(ios_base& str, basic_string<C>& s, long double v) {
    basic_string<C>& t = s;
    if (__fpclassifyd(v) > 2) {
        switch (str.flags() & (__fixed_unk | __scientific_unk)) {
        case __fixed_unk:
            __put_float_fixed_unk(str, t, v);
            break;
        case __scientific_unk:
            __put_float_scientific_unk(str, t, v);
            break;
        default:
            __put_float_general_unk(str, t, v);
            break;
        }
    } else {
        if (__fpclassifyd(v) == 1) {
            __set_name_unk(s, __literal("nan", C()));
        } else {
            __set_name_unk(s, __literal("inf", C()));
        }
        if ((str.flags() & __uppercase_unk) != 0) {
            const ctype<C>& ct = use_facet<ctype<C> >(str.getloc());
            ct.toupper((C*)s.data(), s.data() + s.size());
        }
    }
}

// inferred: float output (0x8023F5E0): the sign (or + with showpos) as a prefix; a finite value formatted fixed,
// scientific or general after the flags; else nan or inf (upper case with uppercase); then padded like the
// integers
template <class C, class O>
typename num_put<C, O>::iter_type num_put<C, O>::do_put(iter_type out, ios_base& str, char_type fill,
                                                        long double v) const {
    const ctype<C>& ct = use_facet<ctype<C> >(str.getloc());
    C pre[1];
    int npre = 0;
    bool neg = __signbitd(v);
    if (!neg && (str.flags() & __showpos_unk) != 0) {
        npre = 1;
        pre[0] = ct.widen('+');
    } else if (neg) {
        npre = 1;
        pre[0] = ct.widen('-');
        v = -v;
    }
    basic_string<C> s;
    __put_float_unk(str, s, v);
    return __put_padded_pre_unk(out, str, fill, pre, npre, s.data(), (int)s.size());
}

} // namespace std

namespace std {
template <class C>
void __put_float_general_unk(ios_base& str, basic_string<C>& s, long double v) {
    __save_format_unk save(str);
    int prec = str.mPrecision;
    if (prec == 0) {
        prec = 1;
    }
    str.mPrecision = prec - 1;
    int exp = __put_float_scientific_unk(str, s, v);
    locale loc = str.getloc();
    const ctype<C>& ct = use_facet<ctype<C> >(loc);
    const numpunct<C>& np = __use_numpunct_unk<C>(loc);
    C zero = ct.widen('0');
    C dp = np.decimal_point();
    if (exp >= -4 && exp < prec) {
        if (s.data()[1] == dp) {
            s.erase(prec + 1);
        } else {
            s.erase(1);
        }
        if (exp < 0) {
            if (s.data()[1] == dp) {
                s.__erase_at_unk(s.data() + 1);
            }
            s.replace(0, 0, -exp, zero);
            s.replace(1, 0, 1, dp);
        } else if (exp > 0) {
            s.__erase_at_unk(s.data() + 1);
            if (exp < prec - 1 || (str.flags() & __showpoint_unk) != 0) {
                s.replace(exp + 1, 0, 1, dp);
            }
        }
        if ((str.flags() & __showpoint_unk) == 0 && s.find(dp) != basic_string<C>::npos) {
            typename basic_string<C>::const_iterator end = s.end();
            __erase_zeros_unk<C>(s, end, zero);
            if (s[s.size() - 1] == dp) {
                s.__pop_back_unk();
            }
        }
        __put_grouping_float(dp, np.thousands_sep(), np.grouping(), s);
        return;
    }
    if ((str.flags() & __showpoint_unk) == 0 && s.data()[1] == dp) {
        C e = (str.flags() & __uppercase_unk) != 0 ? ct.widen('E') : ct.widen('e');
        typename basic_string<C>::const_iterator p(&*s.begin() + s.find(e));
        __erase_zeros_unk<C>(s, p, zero);
        if (s.data()[2] == e) {
            s.erase(1, 1);
        }
    }
}
template <class C>
int __put_float_scientific_unk(ios_base& str, basic_string<C>& s, long double v) {
    locale loc = str.getloc();
    const ctype<C>& ct = use_facet<ctype<C> >(loc);
    const numpunct<C>& np = __use_numpunct_unk<C>(loc);
    C zero = ct.widen('0');
    C dp = np.decimal_point();
    C e;
    if ((str.flags() & __uppercase_unk) != 0) {
        e = ct.widen('E');
    } else {
        e = ct.widen('e');
    }
    int prec = str.mPrecision;
    if (v == 0.0) {
        s = zero;
        if ((str.flags() & __showpoint_unk) != 0 || prec > 0) {
            __append_unk<C>(s, dp);
        }
        if (prec > 0) {
            s.replace(s.size(), 0, prec, zero);
        }
        __append_unk<C>(s, e);
        __append_unk<C>(s, ct.widen('+'));
        s.replace(s.size(), 0, 2, zero);
        return 0;
    }
    __decimal_unk d(v);
    long exp;
    s = ct.widen(d.__round_unk(prec + 1, exp));
    int result = exp;
    int point = 0;
    if ((str.flags() & __showpoint_unk) != 0 || prec > 0) {
        __insert_unk<C>(s, typename basic_string<C>::const_iterator(&*s.begin() + 1), dp);
        point = 1;
    }
    if (prec + point + 1 > (int)s.size()) {
        __append_n_unk<C>(s, prec + point + 1 - s.size(), zero);
    }
    __append_unk<C>(s, e);
    if (exp < 0) {
        __append_unk<C>(s, ct.widen('-'));
        exp = -exp;
    } else {
        __append_unk<C>(s, ct.widen('+'));
    }
    if (exp < 10) {
        __append_unk<C>(s, ct.widen('0'));
        __append_unk<C>(s, ct.widen((char)('0' + exp)));
    } else {
        int start = s.size();
        for (; exp > 0; exp /= 10) {
            __append_unk<C>(s, ct.widen((char)('0' + exp % 10)));
        }
        C* last = (C*)&*s.end();
        C* first = (C*)&*s.begin() + start;
        if (first != last) {
            while (first < --last) {
                C t = *first;
                *first = *last;
                *last = t;
                ++first;
            }
        }
    }
    return result;
}
// inferred: weak copy 0x80241C20 (a copy of the string)
inline string ctype<char>::widen(const string& s) const {
    return s;
}
template <class C>
void __put_float_fixed_unk(ios_base& str, basic_string<C>& s, long double v) {
    locale loc = str.getloc();
    const ctype<C>& ct = use_facet<ctype<C> >(loc);
    const numpunct<C>& np = __use_numpunct_unk<C>(loc);
    C zero = ct.widen('0');
    C one = ct.widen('1');
    C dp = np.decimal_point();
    int prec = str.mPrecision;
    if (v == 0.0) {
        __put_zero_unk<C>(str, s, zero, dp);
        return;
    }
    __decimal_unk d(v);
    long exp = d.exp;
    int n = prec + exp + 1;
    if (n < 0) {
        __put_zero_unk<C>(str, s, zero, dp);
        return;
    }
    if (n == 0) {
        if (exp == -1) {
            if (d.__round_dir_unk(0) == 1) {
                s = one;
            } else {
                s = zero;
            }
            if ((str.flags() & __showpoint_unk) != 0) {
                __append_unk<C>(s, dp);
            }
        } else {
            s = zero;
            __append_unk<C>(s, dp);
            if (exp < -2) {
                __append_n_unk<C>(s, -2 - exp, zero);
            }
            if (d.__round_dir_unk(0) == 1) {
                __append_unk<C>(s, one);
            } else {
                __append_unk<C>(s, zero);
            }
        }
        return;
    }
    s = ct.widen(d.__round_unk(n, exp));
    n = prec + exp + 1;
    if (exp < 0) {
        basic_string<C> t;
        t = zero;
        __append_unk<C>(t, dp);
        if (exp < -1) {
            __append_n_unk<C>(t, -1 - exp, zero);
        }
        t += s;
        s = t;
        if (prec + 2 - t.size() == 1) {
            __append_unk<C>(s, zero);
        }
        return;
    } else {
        __append_n_unk<C>(s, n - s.size(), zero);
        if ((str.flags() & __showpoint_unk) != 0 || prec > 0) {
            s.replace(exp + 1, 0, 1, dp);
        }
        __put_grouping_float(dp, np.thousands_sep(), np.grouping(), s);
    }
}
} // namespace std

#endif
