#ifndef STD_OSTREAM_SENTRY_UNK_H
#define STD_OSTREAM_SENTRY_UNK_H

// Bodies of std::ios_base::setstate, std::basic_ostream::sentry and std::basic_ostream::flush (MSL C++; file name
// invented). Included only by the units whose code has them inline or emits them: atn/TextParser_unk and
// atn/EffectManager.

#include "std/ostream.h"
#include "std/locale_facets_unk.h"

namespace std {
// inferred: rdstate() of MSL
inline ios_base::iostate __rdstate_unk(const ios_base& ios) {
    return ios_base::iostate(ios.mState);
}

// 0x800E0A64. inferred: the two words in locals; with one statement less MWCC inlines it in the nested
// flush of the sentry (docs/inlining.md, R5), where the original calls it
inline void ios_base::setstate(iostate state) {
    int bits = __rdstate_unk(*this);
    int add = state;
    iostate n = iostate(bits | add);
    clear(n);
}

// inferred: flushes the tied stream; its sentry is marked (no flush from the destructor). The constructor, the
// destructor and flush inline each other a fixed number of levels: the instantiation of ~sentry goes first
template <class C, class T>
basic_ostream<C, T>::sentry::sentry(basic_ostream<C, T>& os) : mOk(false), mNested_unk(false), mOs(&os) {
    if (mOs->good()) {
        if (os.tie() != 0) {
            os.tie()->flush();
        }
        if (mOs->good()) {
            mOk = true;
        } else {
            mOs->setstate(ios_base::failbit);
        }
    } else {
        os.setstate(ios_base::failbit);
    }
}

// inferred: unitbuf flush
template <class C, class T>
basic_ostream<C, T>::sentry::~sentry() {
    if (!mOs->fail() && (mOs->flags() & ios_base::unitbuf) != 0 && !mNested_unk) {
        basic_ostream<C, T>& os = *mOs;
        os.flush();
    }
}

template <class C, class T>
basic_ostream<C, T>& basic_ostream<C, T>::flush() {
    sentry s(*this);
    s.mNested_unk = true;
    if (this->rdbuf() != 0) {
        ios_base::iostate err = ios_base::goodbit;
        if (this->rdbuf()->pubsync() == -1) {
            err = ios_base::badbit;
        }
        if (err != ios_base::goodbit) {
            this->setstate(ios_base::badbit);
        }
    }
    return *this;
}

} // namespace std

#endif
