#ifndef ATN_MEMORY_H
#define ATN_MEMORY_H

#include "std/msl_size.h"

// RSO: global enum MemoryTag (heap of an allocation); enumerator names unknown, so the callers
// cast the heap number: new ((MemoryTag)n, "", "", 0) T(...)
// inferred: the heaps are 0..15 or so; the placeholder enumerator gives the enum the range of an int, so a
// heap number cast to it is a valid value in standard C++ (an empty enum only holds 0)
enum MemoryTag { MemoryTag_Max_unk = 0x7FFFFFFF };

// engine allocation operator (0x80084320; RSO __nw__FUl9MemoryTagPCcPCci). Called as
// new ((MemoryTag)heap, name, file, line) T(...); release builds pass "" for both strings and 0 as line.
void* operator new(__msl_size_t size, MemoryTag heap, const char* name, const char* file, int line);
// array version (0x800846FC; RSO __nwa__FUl9MemoryTagPCcPCci)
void* operator new[](__msl_size_t size, MemoryTag heap, const char* name, const char* file, int line);

#endif
