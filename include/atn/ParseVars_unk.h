#ifndef ATN_PARSEVARS_UNK_H
#define ATN_PARSEVARS_UNK_H

#include "atn/D2A_Data.h"
#include "std/vector.h"

// inferred: resolves the variable references of byte code (1-based indices into vars; atn/ParseTree.cpp)
extern "C" void fn_800A6E8C(atn::D2A_Buffer_unk<unsigned char>* code, std::vector<float*>* vars);

#endif
