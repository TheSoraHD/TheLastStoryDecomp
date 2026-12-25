#ifndef STD_LOCALE_LATE_UNK_H
#define STD_LOCALE_LATE_UNK_H

// inferred: the templates that std/locale_facets_unk.h only declares. Included at the end of the file: they are then
// instantiated when the file ends, as in the original (order of the weak copies of atn/EffectManager.cpp, 0x802428D8-0x80243514)
#include "std/locale_facets_unk.h"

namespace std {

template <class C>
inline numpunct<C>::numpunct(size_t refs) : locale::facet(refs), decimal_point_('.'), thousands_sep_(',') {
    __set_name_unk(truename_, __literal("true", C()));
    __set_name_unk(falsename_, __literal("false", C()));
}

template <class C>
basic_string<C> __literal(const char* s, C) {
    return basic_string<C>(s);
}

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

} // namespace std

#endif
