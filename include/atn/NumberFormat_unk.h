#ifndef ATN_NUMBERFORMAT_UNK_H
#define ATN_NUMBERFORMAT_UNK_H

// inferred: wide string formatting of the game texts (atn/NumberFormat_unk.cpp)
extern "C" int fn_800DD3FC(wchar_t* buf, const wchar_t* format, ...);            // wide sprintf
extern "C" int fn_800DD8A8(wchar_t* buf, const wchar_t* format, int count, ...); // with the number of arguments

#endif
