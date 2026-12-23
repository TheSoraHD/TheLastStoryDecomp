#ifndef ATN_RENDERRESET_UNK_H
#define ATN_RENDERRESET_UNK_H

#include "atn/RenderSetting_unk.h"

inline void atn::RenderConfig::SetBloom_unk(const BloomParam_unk& p) {
    m054 = p;
}

// inferred: default post effects. Weak copy 0x8052B7F8 (game/NewCampTask.cpp), inlined in GameTask::~GameTask and
// MapTask::fn_8049ED90. The setters are part of the original: SetColorMatrix is the first weak copy behind ~GameTask,
// and the pointer to the depth of field block and the reference parameters give its instruction order.
inline void atn::RenderConfig::ResetPostFx_unk() {
    SetBloom_unk(BloomParam_unk());
    *GetDof_unk() = DofParam_unk();
    SetGodRay_unk(GodRay());
    SetColorMatrix(ColorMatrixParam_unk());
}

#endif
