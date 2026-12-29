#ifndef ATN_EFFECTLOADER_UNK_H
#define ATN_EFFECTLOADER_UNK_H

#include "atn/EffectSystem_unk.h"

// inferred: effect files (atn/EffectLoader_unk.cpp)
struct EffectFileHeader_unk;
// inferred: builds the resource from the loaded file; 0 for unsupported versions
extern "C" int fn_80239030(EffectFileHeader_unk* header, EffectAnimData_unk* res);
extern "C" void fn_802396A0(EffectAnimData_unk* res); // inferred: releases the resource
extern "C" void fn_80239794(int strips, int models, int buf, int verts); // inferred: sizes of the draw queues

#endif
