#ifndef GMK_GIMMICKHELPERS_UNK_H
#define GMK_GIMMICKHELPERS_UNK_H

// inferred: helpers of the gimmicks: node switches and debug menu (file and names invented)
#include "atn/Mindows_unk.h"
#include "game/GimmickCommon.h"

// codegen: updates the node switches of the model (name invented; the inline gives the loop registers of the
// original)
inline void UpdateSwitches_unk(atn::SimpleArray<GimmickMotionSwitch_unk>& switches, atn::Model* model) {
    for (unsigned int i = 0; i < switches.size(); i++) {
        switches[i].fn_803EC0F8(model);
    }
}

// inferred: folder of a gimmick in the debug menu; null when it already has one
static inline atn::MindowsFolder* MenuGroup_unk(GimmickCommon* gimmick, atn::MindowsFolder* menu, const char* name) {
    if (gimmick->mF0.mRes == 0 && menu != 0 && lbl_8087EF10 != 0) {
        return gimmick->mF0.mRes = menu->fn_8008937C(name);
    }
    return 0;
}

// inferred: entries that most gimmicks have in their folder
static inline void AddBaseMenu_unk(GimmickCommon* gimmick, atn::MindowsFolder* group) {
    group->fn_800874C8("state", &gimmick->m54, 0, 99, 1, 0, 0);
    group->fn_80087E9C("pos", &gimmick->m6C, -9999.0f, 9999.0f, 0.25f, 0, 0);
    group->fn_80088724("rot", &gimmick->m78, -3.1415927f, 3.1415927f, 0.05235988f, 0, 0);
    group->fn_80087E9C("scl", &gimmick->m90, -9999.0f, 9999.0f, 0.25f, 0, 0);
    group->fn_80087994("isShow", &gimmick->m9C, 0, 0);
}

// inferred: the three steps that the gimmicks take with their main model, if they have one (names invented)
// codegen: templates: through a GimmickCommon* the unit gets a weak copy of GimmickCommon::vf38 that the original has not
template <class T>
static inline void PlaceMainModel_unk(T* gimmick) {
    if (gimmick->vf38() != 0) {
        gimmick->fn_803ED5D0(gimmick->vf38());
    }
}
template <class T>
static inline void UpdateMainModel_unk(T* gimmick) {
    if (gimmick->vf38() != 0) {
        gimmick->fn_803ED0D4(gimmick->vf38(), 1);
    }
}
template <class T>
static inline void DrawMainModel_unk(T* gimmick) {
    if (gimmick->vf38() != 0) {
        gimmick->fn_803ED774(gimmick->vf38());
    }
}

// inferred: stops the effects of the gimmick (name invented)
static inline void StopEffects_unk(GimmickCommon* gimmick) {
    if (lbl_8087F3C0 != 0) {
        lbl_8087F3C0->fn_80239DAC(gimmick, 0, 0);
    }
}

// inferred: puts the gimmick in a state, as the message of the event does (name invented)
template <class T>
static inline void SetState_unk(T* gimmick, int state) {
    GimmickMsg_unk msg(state);
    gimmick->vf40(&msg);
}

#endif
