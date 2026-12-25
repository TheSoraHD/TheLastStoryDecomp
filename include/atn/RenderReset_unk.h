#ifndef ATN_RENDERRESET_UNK_H
#define ATN_RENDERRESET_UNK_H

#include "atn/RenderSetting_unk.h"

// inferred: accessor of the bloom block (name invented; here and not in the class so that the constructor of
// BloomKernel_unk does not renumber the labels of every unit that includes atn/RenderSetting_unk.h)
inline BloomParam_unk* atn::RenderConfig::GetBloom_unk() { return &m054; }

inline void atn::RenderConfig::SetBloom_unk(const BloomParam_unk& p) {
    m054 = p;
}

// inferred: default post effects. Weak copy 0x8052B7F8 (game/NewCampTask.cpp), inlined in GameTask::~GameTask. The setters
// are part of the original: SetColorMatrix is the first weak copy behind ~GameTask, and the pointers to the bloom and
// depth of field blocks and the reference parameters give its instruction order. MapTask::fn_8049ED90 has its own copy
// (its bloom goes through SetBloom_unk).
inline void atn::RenderConfig::ResetPostFx_unk() {
    BloomParam_unk* bloom = GetBloom_unk();
    *bloom = BloomParam_unk();
    *GetDof_unk() = DofParam_unk();
    SetGodRay_unk(GodRay());
    SetColorMatrix(ColorMatrixParam_unk());
}

#endif
