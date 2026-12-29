#include "chr/ControlDraggingStart.h"
#include "game/CharaTask.h"
#include "atn/Memory.h"
#include <boost/bind.hpp>
#include "game/StartMotion_unk.h"

namespace chr {

ControlDraggingStart::ControlDraggingStart(Chara_unk* chara, CharaTask* target) : ControlBase(chara) {
    chara->m560 = 0x57;
    Motion_unk* motion = &mChara->mMotion;
    StartMotionB_unk(*motion, 0x218, 0, 0);
    mChara->fn_801446F0();
    mChara->mF54 = target;
}

int ControlDraggingStart::vf0C() {
    Motion_unk* motion = &mChara->mMotion;
    float frame = motion->mTracks[0].m08;
    return frame >= motion->fn_80097D7C(0);
}

ControlDraggedStart::ControlDraggedStart(Chara_unk* chara, CharaTask* dragger) : ControlBase(chara) {
    chara->m560 = 0x58;
    Motion_unk* motion = &mChara->mMotion;
    StartMotionB_unk(*motion, 0x21A, 0, 0);
    mChara->fn_801446F0();
    mChara->mF50 = dragger;
}

int ControlDraggedStart::vf0C() {
    Motion_unk* motion = &mChara->mMotion;
    float frame = motion->mTracks[0].m08;
    return frame >= motion->fn_80097D7C(0);
}

boost::function<void()> ControlDraggedStart::vf10() const {
    ControlDragged* next = new ((MemoryTag)1, "", "", 0) ControlDragged(mChara);
    // inferred: Chara_unk is CharaTask (the bound type name in the DOL is boost::_bi::value<CharaTask *>)
    return boost::bind(&CharaTask::fn_80178208, mChara, next);
}

} // namespace chr
