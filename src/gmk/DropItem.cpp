#include "game/GameConfig_unk.h"
#include "atn/ColliManager_unk.h"
#include "MP/Manager2.h"
#include "atn/EffectManager.h"
#include "macros.h"
// inferred: file boundaries from the vtable/RTTI of gmk::DropItem, its own 0.0f in .sdata2 (0x808862C0) and
// its creator 0x804093B4 (see docs/splits-auto-C.md, group 5)

#include "gmk/DropItem.h"
#include "game/GameTask.h"
#include "game/Inventory.h"
#include "atn/Csv.h"
#include "atn/Memory.h"
#include "atn/SoundRef.h"
#include "game/CharaManager.h"
#include "game/CharaTask.h"
#include "game/BattleTask.h"
#include "game/PlayerTask.h"
#include "atn/RenderManager.h"
#include "game/MapTask.h"
#include "atn/D2A_TaskInstanceC.h"
#include "game/GameUI.h"

extern "C" int strcmp(const char* a, const char* b);
extern "C" int rand();
extern "C" char lbl_8087D710[2]; // inferred: field separators of the tab CSV
extern "C" float PSVECSquareMag(const atn::Vector3* v); // inferred: squared length
extern "C" float PSVECMag(const atn::Vector3* v);
extern "C" int fn_800DD3FC(wchar_t* s, const wchar_t* format, ...); // inferred: wide sprintf
extern "C" void fn_80444CF8(wchar_t* text, int item, int count, int rare); // inferred: item name
extern "C" atn::SoundRef fn_800C31F4(const char* name, int arg2, int arg3, float volume);
extern "C" CharaManager<PlayerTask>* lbl_8087F8A0; // inferred: player manager
extern "C" atn::Vector3 lbl_807C7030;              // inferred: zero vector

// inferred: the field task (lbl_8087F430)
extern "C" GameTask* lbl_8087F430;
extern "C" atn::EffectManager* lbl_8087F3C0;
extern "C" void fn_80232B7C(const void* owner, int group);
extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager (bullet pool)
// inferred: segment and capsule of the touch test (names invented)
struct DropSegment_unk {
    DropSegment_unk() {}
    void SetA_unk(const atn::Vector3& v) { mA = v; }
    void SetB_unk(const atn::Vector3& v) { mB = v; }
    DropSegment_unk(const atn::Vector3& a, const atn::Vector3& b) : mA(a), mB(b) {}
    atn::Vector3 mA;
    atn::Vector3 mB;
};
struct DropCapsule_unk {
    DropCapsule_unk() {}
    void SetA_unk(const atn::Vector3& v) { mA = v; }
    void SetB_unk(const atn::Vector3& v) { mB = v; }
    DropCapsule_unk(const atn::Vector3& a, const atn::Vector3& b, float r) : mA(a), mB(b), mRadius(r) {}
    atn::Vector3 mA;
    atn::Vector3 mB;
    float mRadius;
};
extern "C" int fn_80051BC4(const DropSegment_unk* seg, const DropCapsule_unk* capsule);
struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98;
extern "C" MP::Manager2* lbl_8087F610; // inferred: the session manager (MP/Manager2.h)
extern "C" GameConfig_unk* lbl_8087F0A8;
#include "atn/net/Manager.h"
#include "db/ItemParam_unk.h"
#include "db/WeaponParam_unk.h"
#include "db/EquipParam_unk.h"
extern "C" atn::net::Manager* lbl_8087F628;
// inferred: items
extern "C" int fn_80444EFC(CharaTask* chara);
extern "C" int fn_8021E4E4(int* itemId, int* num, int id, unsigned int flags);
extern "C" int fn_80450B84(int table, int arg1, int arg2);
extern "C" int fn_80450B60(int item);
extern "C" int fn_8040B394(int item);

// inferred: as in gmk/Item.cpp (the local static is shared with the copy in CharaTask.cpp)
inline CharaListeners_unk* fn_8014F8F4() {
    static CharaListeners_unk sListeners;
    return &sListeners;
}

// inferred: sound of the pick up and pane of the prompt position
static const char* const sGetSound = "SE_UICOM_008";
static const char* const sPosPane = "pos0001(1)";
// inferred: text panes and colour panes of the prompt
static const char* const sTextPanes[] = {"arrowName02", "string0006(1)", "string0003(1)"};
static const char* const sColorPanes[] = {"col0001_01", "col0003", "col0006"};

// inferred: the player can take items (flag 8 of m54C clear; name invented)
inline bool IsFree_unk(CharaTask* chara) {
    return !((chara->m54C & 8) == 8);
}

// inferred: the attack can not take items (name invented)
inline bool IsBlocked_unk(BulletShot_unk attack) {
    return (attack.m0C->mAC & 0x8000) == 0x8000;
}

// inferred: the shot of the bullet can not take items (name invented)
inline BulletShot_unk ShotOf_unk(const Bullet* bullet, float speed, atn::EffFile* eff, atn::EfpFile* efp, HitInfo_unk* skill, int kind) {
    BulletShot_unk attack;
    attack.m00 = speed;
    attack.m04 = eff;
    attack.m08 = efp;
    attack.m0C = skill;
    attack.m10 = kind;
    attack.m14 = bullet->m70;
    attack.m18 = bullet->m74;
    return attack;
}

// inferred: an event is running (names of the inlines of vf10 invented)
inline bool IsEvent_unk() {
    int mode;
    GameTask* t = lbl_8087F430;
    bool event = false;
    if (t != 0 && (mode = t->m54E4) == 8) {
        event = true;
    }
    return event;
}

// inferred: the same with the global by const& (the original copies the 0 of the outer bool); names invented
static inline bool IsEventOn_unk(GameTask* const& f) {
    return f != 0 && f->m54E4 == 8;
}
static inline bool IsNearNoEvent_unk(float d) {
    return IsEventOn_unk(lbl_8087F430) == 0 && d < 160000.0f;
}

extern "C" GimmickCommon* fn_804093B4(atn::Task* parent, int id, int arg) {
    if (parent != 0) {
        return new ((MemoryTag)12, "", "", 0) gmk::DropItem(parent, id, arg);
    }
    return 0;
}

namespace gmk {

DropItem::DropItem(atn::Task* parent, int id, int arg)
    : GimmickCommon(parent, id, arg), m154(0), mItem(0), mCount(0), mData(0), mAlpha(0.0f), m168(-1), m17C(0),
      m180(1), m184(0.0f, 12.0f, 0.0f), m190(0), m194(0), m198(0), m29C(0xFF), m2A0(-1) {
    m54 = 0;
    mSlot.fn_8044D9BC(this);
    mSlot.mFlag29 = 0;
    mSlot.mFlag28 = 0;
    mSlot.mFlag24 = 1;
    DropLayout_unk* layout = D2A_TaskInstance32_unk::Create(this, "/data/d2anime/ui_slot_ok.d2b");
    if (mLayouts.size() < 2) {
        mLayouts.push_back(layout);
    }
    layout = D2A_TaskInstance32_unk::Create(this, "/data/d2anime/ui_slot_ok_rare.d2b");
    if (mLayouts.size() < 2) {
        mLayouts.push_back(layout);
    }
    for (DropLayout_unk** it = &mLayouts.mData[0]; it != &mLayouts.mData[mLayouts.mSize]; it++) {
        if (*it != 0) {
            (*it)->fn_800D246C(1);
        }
    }
}

int DropItem::vf0C() {
    if (fn_803EC91C() == 0 && mSlot.fn_8044E1BC() == 0 && fn_800D3FA4() != 0) {
        for (DropLayout_unk** it = &mLayouts.mData[0]; it != &mLayouts.mData[mLayouts.mSize]; it++) {
            if (*it != 0) {
                (*it)->fn_800D246C(0);
            }
        }
        for (DropLayout_unk** it = &mLayouts.mData[0]; it != &mLayouts.mData[mLayouts.mSize]; it++) {
            if (*it != 0) {
                (*it)->mFlags |= 4;
            }
        }
        m54 = 1;
        return 1;
    }
    return 0;
}

// inferred: the item waits on the ground until the player (or one of its bullets) touches it
// The blocked test of a shot is its own if with a continue (inside the || of the other tests the inline
// bool is kept in a register); IsFree_unk is written !(... == 8) (the original computes the bool).
void DropItem::vf10() {
    if (vf38() != 0) {
        fn_803ED0D4(vf38(), 1);
    }
    switch (m54) {
    case 3:
        m54 = 4;
        m2A0 = -1;
        break;
    case 4: {
        PlayerTask* player = lbl_8087F8A0 != 0 ? lbl_8087F8A0->mHead : 0;
        if (player == 0) {
            break;
        }
        if (!IsFree_unk(player)) {
            break;
        }
        if (player->mFlagB1) {
            break;
        }
        int near = 0;
        int inRange = 0;
        int touch = 0;
        float nearDist = 70.0f;
        float rangeDist = 40.0f;
        if (lbl_8087F430 != 0 && lbl_8087F430->GetCurrentMap() != 0 && lbl_8087F430->GetCurrentMap()->mType == 1) {
            nearDist *= 0.5f;
            rangeDist /= 1.5f;
        }
        float camDist = PSVECSquareMag(&(m6C - atn::RenderManager::instance_->mCamera.mPos));
        if (!IsEvent_unk() && camDist < 22500.0f) {
            atn::Vector3 pos = player->mColli.m3C;
            if (m6C.y - 15.0f < pos.y && pos.y < 15.0f + m6C.y) {
                pos.y = m6C.y;
                float dist = PSVECSquareMag(&(m6C - pos));
                if (dist < nearDist * nearDist) {
                    near = 1;
                }
                if (dist < rangeDist * rangeDist) {
                    inRange = 1;
                }
                if (m190 != 0) {
                    if (m198 != 0) {
                        GameUIElem1C_unk tutorial;
                        tutorial.m08 = -1;
                        tutorial.m0C = 0;
                        tutorial.m10 = 0;
                        tutorial.m14 = 0;
                        tutorial.m00 = 6;
                        tutorial.m04 = 14;
                        tutorial.m18 = 1;
                        if (lbl_8087F490 != 0) {
                            lbl_8087F490->m764 = tutorial;
                        }
                    }
                    if (m194 != 0) {
                        touch = 1;
                    }
                } else if (dist < 56.25f) {
                    touch = 1;
                }
            }
        }
        if (lbl_8087F048 != 0 && m190 == 0) {
            for (int i = 0; i < 256; i++) {
                Bullet* bullet = &lbl_8087F048->mBullets[i];
                unsigned int flags = bullet->m04;
                CharaTask* chara;
                if (((flags & 0x10000) == 0x10000 || (flags & 0x2000000) == 0x2000000) && (chara = bullet->m88) != 0 &&
                    chara->mType == 0) {
                    float speed = bullet->m5C;
                    atn::EffFile* eff = bullet->m60;
                    atn::EfpFile* efp = bullet->m64;
                    HitInfo_unk* skill = bullet->m68;
                    int kind = bullet->m6C;
                    const BulletShot_unk* attack = &ShotOf_unk(bullet, speed, eff, efp, skill, kind);
                    if (skill != 0) {
                        if (IsBlocked_unk(*attack)) {
                            continue;
                        }
                    }
                    if ((flags & 0x200000) != 0x200000 &&
                        !((float)__fabs(PSVECSquareMag(&bullet->m20)) < 1.1920929e-7f)) {
                        DropSegment_unk seg;
                        seg.SetB_unk(bullet->m08 + bullet->m20);
                        seg.SetA_unk(bullet->m08 - bullet->m20);
                        DropCapsule_unk capsule;
                        capsule.mRadius = 3.5f;
                        capsule.SetA_unk(m6C + atn::Vector3(0.0f, 3.5f, 0.0f));
                        capsule.SetB_unk(m6C + atn::Vector3(0.0f, 11.0f, 0.0f));
                        if (fn_80051BC4(&seg, &capsule) != 0) {
                            touch = 1;
                        }
                    }
                }
            }
        }
        m2A0 = -1;
        if (touch) {
            if (mSlot.IsBusy_unk()) {
                mSlot.fn_8044EA34(0);
            }
            if (lbl_8087F610 == 0) {
                mSlot.fn_8044F14C();
                fn_8040B200();
            } else {
                if (m190 != 0) {
                    player->fn_80161570(0x1EC, 0, 0, -1.0f, -1.0f);
                    player->mMotion.mTracks[0].m0C = 0.4f;
                }
                if (m29C == 0xFF) {
                    m29C = lbl_8087F628->GetMyAid_unk();
                }
            }
            GimmickMsg_unk msg(5);
            vf40(&msg);
            near = 0;
            inRange = 0;
        }
        if (camDist < 22500.0f) {
            if (lbl_8087F430 != 0 && lbl_8087F430->m54E4 != 0) {
                near = 0;
            }
            if (mSlot.IsBusy_unk()) {
                near = 0;
            }
            if (near) {
                if (mAlpha < 1.0f) {
                    mAlpha = MIN(mAlpha + 0.06666667f, 1.0f);
                }
            } else if (mAlpha > 0.0f) {
                mAlpha = MAX(mAlpha - 0.06666667f, 0.0f);
            }
            if (mAlpha > 0.8f && !(mSlot.mFlag31 && (mSlot.fn_8044E610() != 0 || mSlot.IsBusy_unk())) &&
                (m190 == 0 || lbl_8087F610 == 0)) {
                mSlot.mFlag26 = 1;
                mSlot.mFlag25 = 0;
            } else {
                mSlot.mFlag26 = 0;
                if (touch) {
                    mSlot.mFlag25 = 0;
                } else {
                    mSlot.mFlag25 = 1;
                }
            }
            if (inRange && mSlot.fn_8044E610() != 0) {
                mSlot.fn_8044E644();
            }
        } else {
            mAlpha = 0.0f;
            mSlot.mFlag26 = 0;
            mSlot.mFlag25 = 1;
        }
        if (IsNearNoEvent_unk(camDist)) {
            if (lbl_8087F3C0->fn_80239D58(this, 0) == 0) {
                lbl_8087F3C0->mSystem.mLayer = 1;
                fn_80232B7C(this, 0);
                lbl_8087F3C0->fn_8023A8B4(&mEfp[m168], 0, 0, m6C, lbl_807C7030, mColor, -1, -1, 1, 1.0f);
                lbl_8087F3C0->mSystem.mLayer = 0;
            }
        } else if (lbl_8087F3C0->fn_80239D58(this, 0) != 0) {
            lbl_8087F3C0->fn_80239DAC(this, 0, 0);
        }
        break;
    }
    case 5:
        if (lbl_8087F0A8->mDropItemType == 0 || mSlot.fn_8044EEC0() != 0) {
            fn_8014F8F4()->mEnabled = 0;
            GimmickMsg_unk msg(6);
            vf40(&msg);
            fn_8014F8F4()->mEnabled = 1;
        }
        break;
    case 6:
        if (lbl_8087F3C0->fn_80239D58(this, 0) == 0) {
            lbl_8087F3C0->fn_80239DAC(this, 0, 0);
            if (m2A0 == -1 || lbl_8087F610 == 0) {
                mFlags |= 4;
            } else {
                m54 = 7;
            }
        }
        break;
    case 7: {
        unsigned int done = 1;
        if (m2A0 == -2) {
            if (m29C == lbl_8087F628->GetMyAid_unk()) {
                if (mData != 0) {
                    mSlot.fn_8044F14C();
                }
                fn_8040B200();
            }
        } else if (m2A0 != -1) {
            int state = lbl_8087F610->fn_804F5E38((unsigned char)m2A0);
            if (state == 0) {
                done = 0;
            } else if (state == 1) {
                PPRequestData_unk* slot = lbl_8087F610->fn_804F5B08((unsigned char)m2A0);
                if (slot != 0 && slot->m00 == mId && slot->m04 == m4C) {
                    if (mData != 0) {
                        mSlot.fn_8044F14C();
                    }
                    fn_8040B200();
                }
            }
        }
        if (done == 1) {
            m54 = 8;
            lbl_8087F610->fn_804F5C9C((unsigned char)m2A0);
        }
        break;
    }
    case 8:
        if (lbl_8087F0A8->mDropItemType == 0 || mSlot.fn_8044EEC0() != 0) {
            mFlags |= 4;
        }
        break;
    }
    mSlot.fn_8044F434();
    m194 = 0;
    m198 = 0;
}

// inferred: draws the prompt with the item name
// inferred: the original converts the effect colour to 0-255 (ColorToU8_unk, as atn::Color::ToU32) and does
// not use the result: only the comparisons are left in the code
// inferred: the layouts of the prompt are set through helpers that take the value once (the original keeps
// screen.x/screen.y and the pane names in registers across the loops); names invented
static inline void SetLayoutValue1_unk(atn::FixedArray_unk<DropLayout_unk*, 2>& layouts, const char* name, int index,
                                       float value) {
    for (DropLayout_unk** it = &layouts.mData[0]; it != &layouts.mData[layouts.mSize]; it++) {
        if (*it != 0) {
            (*it)->SetValue1_unk(name, index, value);
        }
    }
}
static inline void SetLayoutValue3_unk(atn::FixedArray_unk<DropLayout_unk*, 2>& layouts, const char* name, int index,
                                       float value) {
    for (DropLayout_unk** it = &layouts.mData[0]; it != &layouts.mData[layouts.mSize]; it++) {
        if (*it != 0) {
            (*it)->SetValue3_unk(name, value, index);
        }
    }
}
static inline void SetLayoutText_unk(atn::FixedArray_unk<DropLayout_unk*, 2>& layouts, const char* name,
                                     const wchar_t* text) {
    for (DropLayout_unk** it = &layouts.mData[0]; it != &layouts.mData[layouts.mSize]; it++) {
        if (*it != 0) {
            (*it)->SetText_unk(name, text);
        }
    }
}

// inferred: the "take" prompt is shown (the original reads the flags again after the test); distance of two points, the
// difference below the named vectors in the stack; names invented
static inline bool Prompt_unk(const ItemSlotAnime& s) { return s.mFlag26 != 0; }
static inline float Dist_unk(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 d(a.x - b.x, a.y - b.y, a.z - b.z);
    return PSVECMag(&d);
}

void DropItem::vf14() {
    if (vf60() == 0 || mData == 0 || lbl_8087F430 == 0) {
        return;
    }
    if (GimmickManager::instance_ != 0 && GimmickManager::instance_->IsFlag_unk(1) && Prompt_unk(mSlot)) {
        mSlot.mFlag26 = 0;
        mSlot.fn_8044F96C();
    }
    if (vf38() != 0) {
        fn_803ED774(vf38());
    }
    for (DropLayout_unk** it = &mLayouts.mData[0]; it != &mLayouts.mData[mLayouts.mSize]; it++) {
        if (*it != 0) {
            (*it)->mFlags |= 4;
        }
    }
    for (DropLayout_unk** it = &mLayouts.mData[0]; it != &mLayouts.mData[mLayouts.mSize]; it++) {
        if (*it != 0) {
            (*it)->mFrame = 10.0f;
        }
    }
    for (DropLayout_unk** it = &mLayouts.mData[0]; it != &mLayouts.mData[mLayouts.mSize]; it++) {
        if (*it != 0) {
            (*it)->mSpeed = 0.0f;
        }
    }
    if (lbl_8087F610 != 0) {
        bool ok = false;
        if (lbl_8087F610->mStateVar.mValue == 30 && lbl_8087F610->m50C < 5) {
            ok = true;
        }
        if (!ok) {
            return;
        }
    }
    if (!(mAlpha > 0.0f)) {
        return;
    }
    const atn::Camera& cam = lbl_8087F430->mCamera.mCamera;
    Dist_unk(m6C, cam.mPos);
    atn::Vector3 pos(m6C.x + m184.x, m6C.y + m184.y, m6C.z + m184.z);
    // inferred: rotation of the prompt towards the camera, never read: three dead stores of the original (0.0f in 0x38 and
    // 0x1C, the rotation y of the camera in 0x0C of the stack; 0x8040A570-0x8040A578)
    atn::Vector3 rot;
    float zero = 0.0f;
    float yaw = cam.mRot.y;
    rot.x = zero;
    rot.y = yaw;
    rot.z = zero;
    unsigned int r = atn::ColorToU8_unk(mColor.r);
    unsigned int g = atn::ColorToU8_unk(mColor.g);
    unsigned int b = atn::ColorToU8_unk(mColor.b);
    unsigned int a = atn::ColorToU8_unk(mColor.a);
    float scale = 1.0f;
    wchar_t text[0x40];
    if (mSlot.fn_8044E610() != 0) {
        fn_800DD3FC(text, L"?\0");
        scale *= 1.5f;
    } else if (mSlot.IsBusy_unk()) {
        fn_800DD3FC(text, L"\0");
    } else {
        fn_80444CF8(text, mItem, mCount, m17C);
    }
    atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(pos);
    if (0.0f <= screen.z && screen.z <= 1.0f) {
        if (mSlot.fn_80450A78() != 0 &&
            ((mSlot.mFlag31 && (mSlot.IsState56_unk() || mSlot.fn_8044EEC0() != 0)) || !mSlot.mFlag31)) {
            mLayouts.mData[1]->mFlags &= ~4;
        } else {
            mLayouts.mData[0]->mFlags &= ~4;
        }
        SetLayoutValue1_unk(mLayouts, sPosPane, 0, screen.x);
        SetLayoutValue1_unk(mLayouts, sPosPane, 1, screen.y);
        SetLayoutValue1_unk(mLayouts, sPosPane, 2, scale);
        SetLayoutValue1_unk(mLayouts, sPosPane, 3, scale);
        for (unsigned int i = 0; i < 3; i++) {
            if (i == 0) {
                SetLayoutText_unk(mLayouts, sTextPanes[i], text);
            } else {
                SetLayoutText_unk(mLayouts, sTextPanes[i], L"");
            }
        }
        for (unsigned int i = 0; i < 3; i++) {
            SetLayoutValue3_unk(mLayouts, sColorPanes[i], 0, 255.0f * mAlpha);
        }
    }
}

int DropItem::vf1C() {
    for (int i = 0; i < 7; i++) {
        if (mEfp[i].IsLoading() != 0) {
            return 1;
        }
    }
    return mEfpGet.IsLoading() != 0;
}

void DropItem::vf20() {
    atn::CsvTab csv((const char*)mBinary.fn_80470580(), mBinary.fn_8047059C());
    csv.fn_8005BCE8(lbl_8087D710);
    atn::EfpFile* efp = mEfp;
    do {
        const char* field = csv.fn_8005B9CC();
        if (*field == ';') {
            continue;
        }
        if (strcmp(field, "EFP") == 0) {
            efp->LoadRequest(csv.fn_8005B9CC());
            efp++;
        } else if (strcmp(field, "EFP_GET") == 0) {
            mEfpGet.LoadRequest(csv.fn_8005B9CC());
        }
    } while (csv.fn_8005BBF8() != 0);
}

int DropItem::vf40(GimmickMsg_unk* msg) {
    if (msg == 0) {
        return 0;
    }
    switch (msg->mType) {
    case 3:
    case 4: {
        int ok = 0;
        mColor.r = 1.0f;
        mColor.g = 1.0f;
        mColor.b = 1.0f;
        mColor.a = 1.0f;
        mData = 0;
        if (msg->m0C == 0) {
            if (fn_8021E4E4(&mItem, &mCount, m154, Inventory::instance_ != 0 ? Inventory::instance_->fn_8044909C() : 0) == 0) {
                mItem = 0;
                mCount = 0;
            }
        } else {
            mItem = msg->m04;
            mCount = msg->m08;
            m154 = 0;
        }
        int item = mItem;
        if (Inventory::instance_ != 0) {
            (Inventory::instance_)->fn_80445130(&mItem, &mCount, 0);
        }
        mData = fn_80211480(mItem);
        if (mData != 0) {
            m168 = fn_8040B394(mItem);
            ok = 1;
            mColor.r = 1.0f;
            mColor.g = 1.0f;
            mColor.b = 1.0f;
            mColor.a = 1.0f;
            m184.y = 14.5f;
            m17C = 1;
            if (fn_80206B9C(mItem)) {
                m17C = 0;
                int chance = Inventory::instance_->fn_80448F9C(mItem);
                if (chance > rand() % 100) {
                    m17C = 1;
                }
            } else if (fn_8020EF04(mItem) == 0 && mItem == 10004) {
                mCount = fn_80444EFC((CharaTask*)msg->m10);
            }
            ok = 1;
        }
        if (msg->m0C == 0) {
            if (msg->m10 != 0) {
                m6C = ((CharaTask*)msg->m10)->mPos;
                m6C.y += 0.5f;
                m78 = ((CharaTask*)msg->m10)->mRot;
            }
        } else {
            m6C = msg->mVec;
            m6C.y += 0.5f;
            m78 = lbl_807C7030;
            m17C = 1;
        }
        if (m180 != 0) {
            atn::Vector3 hit;
            if (lbl_8087EE98->fn_8004ECC0(&hit, m6C + atn::Vector3(0.0f, 10.0f, 0.0f), m6C + atn::Vector3(0.0f, -200.0f, 0.0f), 0x80000000, 0, 0) != 0) {
                m6C = hit;
                m6C.y += 0.5f;
            }
        }
        m190 = 0;
        if (lbl_8087F610 != 0 && mData != 0 && fn_80206B9C(mData->mId)) {
            m17C = 1;
            WeaponParamEntry_unk* weapon = fn_80206C50(mData->mId);
            if (weapon != 0 && weapon->mKind == 0) {
                m190 = 1;
            }
        }
        if (ok) {
            if (m154 > 0) {
                mSlot.mFlag31 = fn_80450B84(m154, mItem, 0);
            } else {
                mSlot.mFlag31 = fn_80450B60(item);
            }
            m54 = msg->mType;
            m29C = 0xFF;
            mAlpha = 0.0f;
            // inferred: address of a temporary (accepted by MWCC); a named local changes the stack slots
            mSlot.fn_8044E418(&(m6C + m184), 25, 25, mData, mCount, m17C, m154);
            if (lbl_8087F3C0->fn_80239D58(this, 0) == 0) {
                lbl_8087F3C0->mSystem.mLayer = 1;
                fn_80232B7C(this, 0);
                atn::EfpFile* efp = &mEfp[m168];
                atn::EffectManager* mgr = lbl_8087F3C0;
                mgr->fn_8023A8B4(efp, 0, 0, m6C, lbl_807C7030, mColor, -1, -1, 1, 1.0f);
                lbl_8087F3C0->mSystem.mLayer = 0;
            }
        } else {
            GimmickMsg_unk drop(6);
            vf40(&drop);
        }
        break;
    }
    case 5:
        m54 = msg->mType;
        mAlpha = 0.0f;
        if (lbl_8087F3C0->fn_80239D58(this, 0) != 0) {
            lbl_8087F3C0->fn_80239DAC(this, 0, 0);
        }
        if (msg->m0C == 1) {
            mSlot.mFlag26 = 0;
            fn_80232B7C(this, 1);
            atn::EffectManager* mgr = lbl_8087F3C0;
            mgr->fn_8023A8B4(&mEfpGet, 0, 0, m6C, lbl_807C7030, mColor, -1, -1, 1, 1.0f);
        }
        break;
    case 6:
        if (lbl_8087F3C0->fn_80239D58(this, 0) != 0) {
            lbl_8087F3C0->fn_80239DAC(this, 0, 0);
        }
        mAlpha = 0.0f;
        m54 = msg->mType;
        break;
    }
    msg->m04 = mItem;
    msg->m08 = mCount;
    msg->mVec = m6C;
    CharaListeners_unk* listeners = fn_8014F8F4();
    if (listeners->mEnabled != 0) {
        for (int i = 0; i < (int)listeners->mList.size(); i++) {
            CharaListener_unk& listener = listeners->mList[i];
            if (listener.mId == -1 || listener.mId == 11) {
                listener.mFunc(11, (CharaTask*)this, msg);
            }
        }
    }
    return m54;
}

void DropItem::vf68(int arg1, int arg2) {
    m154 = arg1;
}

void DropItem::fn_8040B200() {
    if (mData == 0) {
        return;
    }
    PlayerTask* player = lbl_8087F8A0 != 0 ? lbl_8087F8A0->mHead : 0;
    WeaponParamEntry_unk* weapon = fn_80206C50(mData->mId);
    lbl_8087F3C0->fn_80239DAC(this, 0, 0);
    fn_800C31F4(sGetSound, 0, -1, 1.0f);
    fn_80232B7C(this, 1);
    lbl_8087F3C0->fn_8023A8B4(&mEfpGet, 0, 0, m6C, lbl_807C7030, mColor, -1, -1, 1, 1.0f);
    mSlot.fn_80450778();
    if (m190 != 0 && player != 0 && weapon != 0) {
        player->fn_8014F698(weapon->mKind, weapon->mId, 1);
    }
    if (lbl_8087F610 != 0) {
        switch (mData->mId) {
        case 0x44D:
            lbl_8087F610->fn_804DB1C4(player, 1);
            break;
        case 0x44E:
            lbl_8087F610->fn_804DB1C4(player, 3);
            break;
        case 0x44F:
            lbl_8087F610->fn_804DB1C4(player, 5);
            break;
        case 0x450:
            lbl_8087F610->fn_804DB1C4(player, 10);
            break;
        }
    }
}

} // namespace gmk

// inferred: effect of an item kind: 0/1 weapons, 2/3 armour, 4 accessories, 5 special items, 6 others
extern "C" int fn_8040B394(int item) {
    int ret = 6;
    ItemParamEntry_unk* data = item > 0 ? fn_80211480(item) : 0;
    if (fn_80206B9C(item)) {
        WeaponParamEntry_unk* weapon = fn_80206C50(item);
        if (weapon != 0) {
            if (weapon->mKind == 0) {
                ret = 0;
            } else {
                ret = 1;
            }
        }
    } else if (fn_8020EF04(item)) {
        EquipParamEntry_unk* armour = fn_8020EFEC(item);
        if (armour != 0) {
            if (armour->mKind == 0 || armour->mKind == 2) {
                ret = 2;
            } else {
                ret = 3;
            }
        }
    } else if (item == 10004 || item == 10009) {
        ret = 5;
    } else if (data != 0 && data->mBC == 5) {
        ret = 4;
    }
    if (data != 0 && data->mId == 411) {
        ret = 5;
    }
    return ret;
}

namespace gmk {

void DropItem::vf6C(atn::MindowsFolder* menu) {}

} // namespace gmk
