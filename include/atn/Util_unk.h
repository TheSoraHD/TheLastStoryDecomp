#ifndef ATN_UTIL_UNK_H
#define ATN_UTIL_UNK_H

// inferred: string conversions and hashes of the engine (atn/Util_unk.cpp)

extern "C" {
int fn_800DC12C(const char* s);          // inferred: string to int
int fn_800DC1DC(const wchar_t* s);       // inferred: the same for wide strings
float fn_800DC288(const char* s);        // inferred: string to float
unsigned int fn_800DC6B4(const char* s); // inferred: string hash
}

#endif
