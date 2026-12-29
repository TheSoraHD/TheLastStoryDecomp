#ifndef ATN_SE_UNK_H
#define ATN_SE_UNK_H

// inferred: sound effects played by name (atn/Se_unk.cpp)
#include "atn/SoundRef.h"

extern "C" {
atn::SoundRef fn_800C31F4(const char* name, int arg2, int arg3, float volume);                  // inferred: 2D
atn::SoundRef fn_800C344C(const char* name, const void* pos, int arg2, int arg3, float volume); // inferred: at a position
}

#endif
