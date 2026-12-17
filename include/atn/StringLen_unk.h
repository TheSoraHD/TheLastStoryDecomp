#ifndef ATN_STRINGLEN_UNK_H
#define ATN_STRINGLEN_UNK_H

#include "atn/String_unk.h"

// inferred: length of the text given to String_unk::operator= (see there)
inline unsigned long String_unk::Length_unk(const char* s) {
    return strlen(s);
}

#endif
