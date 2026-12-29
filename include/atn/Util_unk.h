#ifndef ATN_UTIL_UNK_H
#define ATN_UTIL_UNK_H

// inferred: text utilities of the engine (atn/Util_unk.cpp)
extern "C" int fn_800DC12C(const char* s);          // string to int
extern "C" int fn_800DC1DC(const wchar_t* s);       // wide string to int
extern "C" float fn_800DC288(const char* s);        // string to float
extern "C" float fn_800DC3CC(const wchar_t* s);     // wide string to float
extern "C" unsigned int fn_800DC6B4(const char* s); // hash of a string

extern "C" wchar_t* fn_800DC3C8(wchar_t* s, const wchar_t* delim, wchar_t** context);
extern "C" unsigned int fn_800DC500(const void* data, unsigned long len); // CRC-32
extern "C" char* fn_800DC978(char* s);
extern "C" char* fn_800DC97C(int value, char* buf, int radix);

extern "C" unsigned int fn_800DC880(const char* s, int arg = 0); // the same CRC-32 bit by bit; arg is not used

#endif
