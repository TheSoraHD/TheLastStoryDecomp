#include "game/GameConfig_unk.h"
#include "game/GameTask.h"
#include "gmk/BulletPoint.h"
#include "game/BattleTask.h"
#include "atn/Memory.h"
#include "game/Bullet.h"
#include "game/CharaManager.h"
#include "game/CharaStatus.h"
#include "game/CharaTask.h"
#include "game/EnemyManager.h"
#include "game/EnemyTask.h"
#include "game/PlayerTask.h"
#include "game/GameSceneFind_unk.h"

extern "C" int rand();
extern "C" CharaManager<PlayerTask>* lbl_8087F8A0; // inferred: player manager
extern "C" GameTask* lbl_8087F430;
extern "C" GameConfig_unk* lbl_8087F0A8;
// inferred: bullet pool (class unknown)
extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager
extern "C" HitInfo_unk* fn_80219E6C(int id);          // inferred: bullet data by id
extern "C" atn::EffFile* fn_800EFD04(int id);                   // inferred: effect resources of a bullet
extern "C" atn::EfpFile* fn_800EFDA0(int id);
// inferred: gravity per frame (names invented)
static inline float Gravity_unk() {
    return -98.1f / (float)(lbl_8087F0A8->m030 * lbl_8087F0A8->m030);
}
// inferred: scale of the shot (an inline function: its constant goes before 1.0f in the pool)
inline float ShotScale_unk() { return 0.1f; }
// inferred: names invented (same checks as gmk/FlamingArrow)
// inferred: flags of a word read by reference (name invented)
static inline bool HasBits_unk(const unsigned int& word, unsigned int bits) {
    return (word & bits) == bits;
}
template <class T> static inline int IsDown_unk(T* chara) {
    return chara->IsFlag_unk(4) || HasBits_unk(chara->mFlags, 1);
}
static inline int IsHeld_unk(CharaTask* chara) {
    return chara->m55C == 6 && chara->m560 == 28;
}
template <class T> static inline bool CanTarget_unk(T* chara) {
    return !IsDown_unk(chara) && (chara->mStatus.m0C & 0x20) != 0x20 && !IsHeld_unk(chara);
}
// inferred: list of characters (16 entries; names invented)
struct BulletTargets_unk : public atn::FixedArrayBase_unk {
    BulletTargets_unk() { }
    void push_back(CharaTask* const& c) {
        new (&mData[mSize]) CharaTask*(c);
        mSize++;
    }
    template <class T>
    void Collect_unk(CharaManager<T>* manager) {
        for (T* chara = manager->mHead; chara != 0; chara = chara->mNext) {
            if (CanTarget_unk(chara)) {
                push_back(chara);
                if (size() >= 16) {
                    return;
                }
            }
        }
    }
    CharaTask** At_unk(unsigned int i) { return &mData[i]; }
    CharaTask* mData[16];
};

// inferred: current scene (name invented)
static inline GameScene* SceneOf_unk() {
    return lbl_8087F430->m10D8;
}

namespace gmk {

GimmickCommon* BulletPoint::fn_8041B970(atn::Task* parent, GimmickDesc_unk* desc) {
    if (parent != 0) {
        return new ((MemoryTag)12, "", "", 0) BulletPoint(parent, desc);
    }
    return 0;
}

BulletPoint::~BulletPoint() {}

int BulletPoint::vf0C() {
    if (fn_803EC91C() == 0) {
        m54 = 2;
        return 1;
    }
    return 0;
}

void BulletPoint::Start() {}

// inferred: fires a bullet every desc->m28 frames at a place or at a random character
// Pending to link the unit: the original has 0.1f before 1.0f in .sdata2 (here the other way round)
void BulletPoint::vf10() {
    if (vf60() == 0) {
        return;
    }
    if (++mTimer <= mDesc->m28) {
        return;
    }
    mTimer = 0;
    Bullet* bullet = lbl_8087F048->fn_801010A0();
    if (bullet == 0) {
        return;
    }
    HitInfo_unk* skill = fn_80219E6C(mDesc->m20);
    gs::WarpPoint* place = SceneOf_unk()->FindPlace_unk(mDesc->m24);
    atn::Vector3 target;
    if (place != 0) {
        target = place->mPos;
    } else {
        BulletTargets_unk list;
        if (mDesc->m2C == 2) {
            list.Collect_unk(EnemyManager::sInstance);
        } else {
            list.Collect_unk(lbl_8087F8A0);
        }
        if (list.empty()) {
            return;
        }
        target = (*list.At_unk(rand() % list.size()))->mPos;
    }
    atn::Vector3 offset(0.0f, 0.0f, mDesc->m40 * (rand() % 1001 / 1000.0f));
    atn::Matrix3x4 rot;
    rot.SetRotationY_unk(6.2831855f * (rand() % 1001 / 1000.0f));
    PSMTXMultVec(rot.m, &offset, &offset);
    target += offset;
    atn::Vector3 dir;
    float speed = skill->m4C;
    if ((int)skill->m02 == 1) {
        dir = target - mDesc->mPos;
        dir.y = 0.0f;
        float time = dir.Length_unk() / speed;
        float height = mDesc->mPos.y - target.y;
        float vy = time * (-0.5f * Gravity_unk()) - height / time;
        dir.Normalize_unk();
        dir *= speed;
        dir.y = vy;
        speed = dir.Length_unk();
        dir.Normalize_unk();
    } else {
        dir = target - mDesc->mPos;
        dir.Normalize_unk();
    }
    BulletShot_unk shot;
    shot.m04 = 0;
    shot.m08 = 0;
    shot.m10 = 0;
    shot.m14 = 0.0f;
    shot.m18 = 1.0f;
    shot.m00 = ShotScale_unk();
    shot.m04 = fn_800EFD04(skill->mB0);
    shot.m08 = fn_800EFDA0(skill->mB0);
    shot.m0C = skill;
    bullet->fn_8010EFF0(&shot, &mDesc->mPos, &dir, mDesc->m2C, -1, 0, speed);
}

void BulletPoint::vf14() {}

int BulletPoint::vf40(GimmickMsg_unk* msg) {
    if (msg == 0) {
        return 0;
    }
    return m54 = msg->mType;
}

int BulletPoint::vf60() {
    int ret = 0;
    if (m54 == 2 && mDesc->m7C != 0) {
        ret = 1;
    }
    return ret;
}
} // namespace gmk
