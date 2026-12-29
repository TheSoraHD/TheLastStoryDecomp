#ifndef ATN_UTIL_UNK_H
#define ATN_UTIL_UNK_H

// inferred: text utilities of the engine (atn/Util_unk.cpp)
extern "C" int fn_800DC12C(const char* s);          // string to int
extern "C" int fn_800DC1DC(const wchar_t* s);       // wide string to int
extern "C" float fn_800DC288(const char* s);        // string to float
extern "C" float fn_800DC3CC(const wchar_t* s);     // wide string to float
extern "C" unsigned int fn_800DC6B4(const char* s); // hash of a string

#endif
