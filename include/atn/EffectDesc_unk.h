#ifndef ATN_EFFECTDESC_UNK_H
#define ATN_EFFECTDESC_UNK_H

#include "atn/EffectVertex_unk.h"

namespace atn {
class Scene;
}

// inferred: draw queues of the effects (atn/EffectDesc_unk.cpp)
extern "C" void fn_80234A8C(int strips, int models, int buf, int verts); // inferred: allocates the queues
// inferred: allocates `count` vertices of the ring buffer (0 if the frame is full)
extern "C" EffectVertex_unk* fn_80234C84(int count);
// inferred: queues a strip of `count` vertices
extern "C" void fn_80236B84(int count, EffectVertex_unk* verts, void* a, void* b, const float* color, unsigned int flags,
                            int useCenter, const atn::Matrix3x4* view, float f, atn::Scene* scene);
// inferred: queues a model with the matrix `mtx`
extern "C" void fn_80236FFC(const atn::Matrix3x4* mtx, void* model, const float* color, unsigned int flags,
                            const float* uv, const atn::Matrix3x4* view, int arg);

#endif
