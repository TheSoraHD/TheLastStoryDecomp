#ifndef ATN_EFFECTAPI_UNK_H
#define ATN_EFFECTAPI_UNK_H

#include "atn/EffectManager.h"

// inferred: C entry points of the effect manager (atn/EffectManager.cpp). Kept out of atn/EffectManager.h: the
// gimmick and enemy units still declare them with their own argument types (void* owner, colors by value...)
extern "C" void fn_80232B7C(const void* owner, int group);

#endif
