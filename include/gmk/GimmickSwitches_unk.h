#ifndef GMK_GIMMICKSWITCHES_UNK_H
#define GMK_GIMMICKSWITCHES_UNK_H

// inferred: update of the node switches of a gimmick (file name invented)
#include "game/GimmickCommon.h"

// codegen: updates the node switches of the model (name invented; the inline gives the loop registers of the
// original)
inline void UpdateSwitches_unk(atn::SimpleArray<GimmickMotionSwitch_unk>& switches, atn::Model* model) {
    for (unsigned int i = 0; i < switches.size(); i++) {
        switches[i].fn_803EC0F8(model);
    }
}

#endif
