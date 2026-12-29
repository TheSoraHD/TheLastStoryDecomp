#ifndef GAME_COPYSTRING_UNK_H
#define GAME_COPYSTRING_UNK_H

// inferred: string copy into a buffer (file name invented)
#include <string.h>

// inferred: copies a string unless it is the destination itself (name invented)
static inline void CopyString_unk(char* dst, const char* src) {
    if (src != dst) {
        memcpy(dst, src, strlen(src) + 1);
    }
}

#endif
