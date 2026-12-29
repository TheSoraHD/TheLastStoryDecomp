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

#endif
