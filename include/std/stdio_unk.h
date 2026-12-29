#ifndef STD_STDIO_UNK_H
#define STD_STDIO_UNK_H

// The <stdio.h> of the game's units: the MSL one declares __files with a type other than the one of
// std/msl_common.h.
extern "C" int sprintf(char* s, const char* format, ...);

#endif
