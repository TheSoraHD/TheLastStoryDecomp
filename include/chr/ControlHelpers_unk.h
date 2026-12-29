#ifndef CHR_CONTROLHELPERS_UNK_H
#define CHR_CONTROLHELPERS_UNK_H

// inferred: helpers shared by the states of the characters (file name invented)
#include "atn/RenderSetting_unk.h"
#include "chr/ControlBase.h"
#include "game/CharaTask.h"
#include "game/GameVoice.h"
#include <stdlib.h>

// inferred: moves the character (name invented)
static inline void SetPos_unk(CharaTask* chara, const atn::Vector3& pos) { chara->mPos = pos; }
// inferred: global frame speed and speed of the first track, read through accessors
static inline float FrameSpeed_unk() { return lbl_8087EFA8->m3A4; }
static inline float MotionSpeed_unk(const atn::Model* m) { return m->mTracks[0].m0C; }
// codegen: hit position of a ray test by value (the copy gives the registers of ControlGrappleThrown::vf0C); name
// invented
static inline atn::Vector3 HitPos_unk(const atn::ColliResult_unk& res) { return res.m10; }
// inferred: front direction of the character (name invented)
static inline atn::Vector3 GetFrontDir_unk(CharaTask* chara) {
    atn::Vector3 dir(0.0f, 0.0f, 1.0f);
    Mtx mtx;
    PSMTXRotRad(mtx, 'y', chara->mRot.y);
    PSMTXMultVec(mtx, &dir, &dir);
    return dir;
}
// codegen: flag test through an accessor (the flag word is loaded again before it is changed);
// name invented
static inline bool HasCharaFlag_unk(const CharaTask* chara, unsigned int flag) {
    return (chara->m54C & flag) == flag;
}
// inferred: `from` moved toward `to` by the fraction `t` (name invented)
static inline atn::Vector3 Approach_unk(const atn::Vector3& from, const atn::Vector3& to, float t) {
    return (to - from) * t + from;
}

// inferred: end what CharaTask::mFlag6, mFlag31 and mC48 mark, if they are on (names invented)
static inline void LeaveFlag6_unk(chr::ControlBase* control) {
    if (control->mChara->mFlag6) {
        control->mChara->fn_80155DAC(0);
    }
}
static inline void LeaveFlag31_unk(chr::ControlBase* control) {
    if (control->mChara->mFlag31) {
        control->mChara->fn_801539E0();
    }
}
static inline void LeaveC48_unk(chr::ControlBase* control) {
    if (control->mChara->HasC48_unk()) {
        control->mChara->fn_80154344();
    }
}

// inferred: makes the character speak `kind`, one time out of two (name invented)
static inline void MaybeSpeak_unk(chr::ControlBase* control, int kind) {
    if (lbl_8087F498 != 0 && rand() % 2 == 0) {
        lbl_8087F498->fn_803EA77C(control->mChara, kind, 0, 1.0f, 10.0f);
    }
}

// inferred: stops the movement of the character (CharaTask::m580 and m584; name invented)
static inline void StopMove_unk(chr::ControlBase* control) {
    CharaTask* chara = control->mChara;
    chara->m580 = 0.0f;
    chara->m584 = 0.0f;
}

// inferred: makes the character speak `kind` (name invented)
static inline void Speak_unk(chr::ControlBase* control, int kind) {
    if (lbl_8087F498 != 0) {
        lbl_8087F498->fn_803EA77C(control->mChara, kind, 0, 1.0f, 10.0f);
    }
}

static inline void LeaveFlag5_unk(chr::ControlBase* control) {
    if (control->mChara->IsFlag5_unk() != 0) {
        control->mChara->mFlag5 = 0;
    }
}

#endif
