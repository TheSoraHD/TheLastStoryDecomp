#include "chr/ControlLookAround.h"
#include <stdlib.h>
#include "game/StartMotion_unk.h"
#include "chr/ControlHelpers_unk.h"

namespace chr {

ControlLookAround::ControlLookAround(Chara_unk* chara, int time) : ControlBase(chara), mTime(time) {
    chara->m560 = 0x60;
    Motion_unk* motion = &mChara->mMotion;
    StartMotion_unk(*motion, 0x45, 1, 0);
    motion->mTracks[0].m08 = 40.0f * ((rand() % 1001) / 1000.0f);
    LeaveFlag31_unk(this);
    LeaveFlag6_unk(this);
    mChara->fn_8016DA4C();
    mChara->mFlag5 = 0;
}

int ControlLookAround::vf0C() {
    if (--mTime <= 0) {
        return 1;
    }
    mChara->vf34(mChara->mRot, 0, 0.0f, 1.0f);
    return 0;
}

ControlLookAroundEgg::ControlLookAroundEgg(Chara_unk* chara, int time) : ControlBase(chara), mTime(time) {
    Motion_unk* motion = &chara->mMotion;
    chara->m58C = 5;
    StartMotion_unk(*motion, 0x142, 0, 0);
    motion->mTracks[0].m08 = 40.0f * ((rand() % 1001) / 1000.0f);
}

int ControlLookAroundEgg::vf0C() {
    mChara->vf34(mChara->mRot, 0, 0.0f, 1.0f);
    return 0;
}

} // namespace chr
