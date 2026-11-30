#ifndef ATN_WFIXEDSTRING_UNK_H
#define ATN_WFIXEDSTRING_UNK_H

extern "C" unsigned long wcslen(const wchar_t* s);
extern "C" wchar_t* wmemcpy(wchar_t* dst, const wchar_t* src, unsigned long n);

// inferred: wide fixed-size string (as atn::FixedString_unk, with wcslen + wmemcpy; db/OptionParts_unk and
// db/TutorialTable_unk). Name invented.
template <int N>
struct WFixedString_unk {
    WFixedString_unk() { mStr[0] = 0; }
    WFixedString_unk& operator=(const wchar_t* str) {
        if (str != mStr) {
            wmemcpy(mStr, str, wcslen(str) + 1);
        }
        return *this;
    }
    wchar_t mStr[N];
};

#endif
