#ifndef ATN_UTIL_UNK_H
#define ATN_UTIL_UNK_H

// inferred: string helpers of atn/Util_unk.cpp and atn/NumberFormat_unk.cpp
extern "C" {
int fn_800DC12C(const char* s);                                   // inferred: string to int
int fn_800DC1DC(const wchar_t* s);                                // inferred: wide string to int
float fn_800DC288(const char* s);                                 // inferred: string to float
float fn_800DC3CC(const wchar_t* s);                              // inferred: wide string to float
unsigned int fn_800DC6B4(const char* s);                          // inferred: string hash
int fn_800DD3FC(wchar_t* buf, const wchar_t* format, ...);        // inferred: wide sprintf
int fn_800DD8A8(wchar_t* buf, const wchar_t* format, int count, ...);
}

#endif
