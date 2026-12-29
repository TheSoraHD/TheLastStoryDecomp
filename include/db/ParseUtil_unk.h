#ifndef DB_PARSEUTIL_UNK_H
#define DB_PARSEUTIL_UNK_H

#include "atn/Csv.h"
#include "db/BulletParam_unk.h"

// inferred: reads the parameters of a row (0x80219F84); version is the "Version" of the file,
// buf/texts are the text buffers and *a/*b their used sizes (only used by fn_8021A5F8)
// inferred: reads the two texts of a row of the UTF-16 text file (0x8021A5F8)

// inferred: index of a name in a table, 0 if not found
static inline int FindName_unk(const char* name, const char* const* table, int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(name, table[i]) == 0) {
            return i;
        }
    }
    return 0;
}
// inferred: std::equal
static inline bool Equal_unk(const char* first, const char* last, const char* first2) {
    for (; first != last; ++first, ++first2) {
        if (!(*first == *first2)) {
            return false;
        }
    }
    return true;
}

#endif
