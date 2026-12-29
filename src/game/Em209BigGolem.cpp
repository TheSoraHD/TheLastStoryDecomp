#include "game/Em209BigGolem.h"
#include "atn/EffectManager.h"
#include "game/Em209SmallGolem.h"
#include "math/Vec.h"
#include "math/VecAssign_unk.h"


#include "math/Color4f_unk.h"
#include "game/VecHelpers_unk.h"
#include "game/StartMotion_unk.h"
#include "game/PlayEffect_unk.h"
#include "game/EnemySteps_unk.h"


Em209BigGolem::Em209BigGolem(atn::Task* parent, EnemyInfo_unk* info) : Em209SmallGolem(parent, info) {
    m1510 = 0x409;
    m1514 = 0x408;
    m1518 = 40.0f;
    m1548 = 1;
}

Em209BigGolem::~Em209BigGolem() {}

void Em209BigGolem::vf3C(HitMsg_unk* hit, int) {
    fn_80151448(hit);
    vf40(hit);
}

void Em209BigGolem::vf40(HitMsg_unk* hit) {
    if (m55C == 6 && m560 >= 22 && m560 <= 23) {
        m58C = 0;
    }
    if (mStatus.IsState_unk(0x20)) {
        fn_802CFAE4();
        StopActions_unk(this);
        m58C = 2;
        fn_8016E970(3);
        StartMotion_unk(mMotion, 0x2E, 0, 0);
        m574 = lbl_807C7030;
        m1434 = 30;
        vf9C(1);
    }
}


// The chained assignment of a and the inline for b keep the copy registers (r3/r4) in order.
void Em209BigGolem::vf20() {
    atn::Vector3 a;
    atn::Vector3 b;
    float radius = m5B0;
    m614.mRadius = radius / 2.0f;
    m614.mCenter = mPos + m5A4;
    m614.mCenter.y += m614.mRadius;
    (a = mPos + m5A4).y += 0.8f * radius;
    atn::VecAssign_unk(b, GetNodePos_unk(mMotion.GetNodeMtx_unk("spine1")));
    mColli.mCapsule.mStart = a;
    mColli.mCapsule.mEnd = b;
    mColli.mCapsule.mRadius = radius;
}

void Em209BigGolem::vfEC() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        if (!m1548) {
            if (m1434 > 0) {
                if (m1434 == 30) {
                    fn_800EB7A0();
                } else if (m1434 == 15) {
                    PlayEffect_unk(&m1528, &mMotion);
                    vf9C(1);
                }
                m1434--;
            } else {
                mFlag15 = 1;
                fn_801765D8();
                fn_800EE360();
            }
        }
    } else {
        m1450 = 60;
    }
}
