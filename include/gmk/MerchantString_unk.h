#ifndef GMK_MERCHANTSTRING_UNK_H
#define GMK_MERCHANTSTRING_UNK_H

#include "std/msl_common.h"

extern "C" char* strncpy(char* dst, const char* src, unsigned long n);

namespace gmk {

// inferred: fixed string of 0x80 chars with an empty destructor (its weak copy 0x80069758, kept in
// atn/FileUtil_unk.cpp, is the destructor passed to __construct_array); names invented
struct MerchantString_unk {
    MerchantString_unk() { mStr[0] = 0; }
    ~MerchantString_unk() {}
    MerchantString_unk& operator=(const char* str) {
        if (str != mStr) {
            memcpy(mStr, str, strlen(str) + 1);
        }
        return *this;
    }
    // inferred: assignment that truncates to 126 characters (atn/FileUtil_unk.cpp)
    void Set_unk(const char* str) {
        if (strlen(str) >= 0x7F) {
            strncpy(mStr, str, 0x7E);
            mStr[0x7E] = 0;
        } else if (str != mStr) {
            memcpy(mStr, str, strlen(str) + 1);
        }
    }
    char mStr[0x80];
};

} // namespace gmk

#endif
