#ifndef SDK_MSL_H
#define SDK_MSL_H

// C library functions of the game: <stdio.h> and <wchar.h> clash with include/std/msl_common.h (two copies of the MSL on
// the include path), so their prototypes are here
extern "C" {
int sprintf(char* s, const char* format, ...);
int swprintf(wchar_t* s, unsigned long n, const wchar_t* format, ...);
int wcscmp(const wchar_t* a, const wchar_t* b);
wchar_t* wcschr(const wchar_t* s, wchar_t c);
wchar_t* wcscpy(wchar_t* dst, const wchar_t* src);
wchar_t* wcsncpy(wchar_t* dst, const wchar_t* src, unsigned long n);
wchar_t* wmemcpy(wchar_t* dst, const wchar_t* src, unsigned long n);
wchar_t* itow(int value, wchar_t* buf, int radix);
}

#endif
