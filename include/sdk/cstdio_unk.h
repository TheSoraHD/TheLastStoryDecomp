#ifndef SDK_CSTDIO_UNK_H
#define SDK_CSTDIO_UNK_H

// inferred: text functions of the C library: <stdio.h> and <wchar.h> of the MSL declare __files again when std/msl_common.h
// is included (file name invented)
extern "C" int sprintf(char* s, const char* format, ...);
extern "C" int swprintf(wchar_t* s, unsigned long n, const wchar_t* format, ...);
extern "C" int wcscmp(const wchar_t* a, const wchar_t* b);
extern "C" wchar_t* wcscpy(wchar_t* dst, const wchar_t* src);
extern "C" wchar_t* wcsncpy(wchar_t* dst, const wchar_t* src, unsigned long n);
extern "C" wchar_t* wcschr(const wchar_t* s, wchar_t c);

#endif
