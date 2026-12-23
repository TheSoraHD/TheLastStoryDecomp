// MSL C++ ios.cpp: ios_base (throw_failure, destructor, init).
// inferred: own translation unit 0x8068B39C-0x8068B730: its string pool (0x807661D8, only the type name of
// ios_base::failure) is not the pool of iostream.cpp (0x8076645C).
#include "msl_iostream_unk.h"

namespace std {

// inferred: called with bl by the sentry and flush (0x8069194C, 0x8068E3FC); MWCC would inline it there
__declspec(noinline) void ios_base::throw_failure(const char* msg) {
    throw failure(msg);
}

ios_base::~ios_base() {
    for (unsigned long i = ncallbacks_; i != 0;) {
        --i;
        callbacks_[i].fn_(erase_event, *this, callbacks_[i].index_);
    }
    delete loc_;
    free(pwords_);
    free(iwords_);
    free(callbacks_);
}

// inferred: explicit instantiation; the copy kept by the linker is here (0x8068B60C)
template basic_streambuf<wchar_t, char_traits<wchar_t> >*
basic_streambuf<wchar_t, char_traits<wchar_t> >::setbuf(wchar_t* s, streamsize n);

void ios_base::init(void* sb) {
    rdbuf_ = sb;
    exceptions_ = goodbit;
    state_ = sb ? goodbit : badbit;
    flags_ = skipws | dec;
    width_ = 0;
    precision_ = 6;
    callbacks_ = 0;
    ncallbacks_ = 0;
    callbacks_cap_ = 0;
    iwords_ = 0;
    niwords_ = 0;
    pwords_ = 0;
    npwords_ = 0;
    loc_ = 0;
    try {
        loc_ = new locale;
    } catch (...) {
        state_ = badbit;
        throw;
    }
}

} // namespace std
