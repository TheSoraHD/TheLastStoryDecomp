#ifndef ATN_EFFECTRES_UNK_H
#define ATN_EFFECTRES_UNK_H

#include "atn/EffectSystem_unk.h"

// inferred: node of the intrusive lists of the effect system (pools of particles and emitters)
struct EffectNode_unk {
    EffectNode_unk* mPrev;
    EffectNode_unk* mNext;
};

// inferred: functions of atn/EffectRes_unk.cpp
// inferred: links `count` nodes of `stride` bytes of `buffer` into the free list; the used list starts empty
extern "C" void fn_8023793C(EffectNode_unk** used, EffectNode_unk** free, char* buffer, int stride, int count);
// inferred: moves the first free node to the end of the used list; without free nodes and with `recycle`, the
// oldest used node is moved to the end
extern "C" EffectNode_unk* fn_80237B8C(EffectNode_unk** used, EffectNode_unk** free, int recycle);
// inferred: moves `node` from the list `from` to the front of `to`
extern "C" EffectNode_unk* fn_80237C88(EffectNode_unk** from, EffectNode_unk** to, EffectNode_unk* node);
// inferred: frames the effect lasts when played for `frames` frames (0 = endless)
extern "C" unsigned int fn_802386FC(EffectAnimData_unk* res, int frames);

#endif
