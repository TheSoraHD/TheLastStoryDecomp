#include "game/NewCampTask.h"
#include "atn/LoadManager.h"
#include "db/MemberList_unk.h"
#include "atn/XsfCurveSet_unk.h"
#include "game/GameTask.h"
#include "atn/FadeCommon.h"
#include "atn/Model_unk.h"
#include "atn/SoundRef.h"
#include "atn/EffectManager.h"
#include "atn/EffectApi_unk.h"
#include "game/NewCampPartsTop.h"
#include "game/NewCampPartsStatus.h"
#include "game/NewCampPartsMapSelect.h"
#include "game/NewCampPartsItem.h"
#include "game/NewCampPartsOption.h"
#include "game/CosEditProtector.h"
#include "game/NewCampPartsHint.h"
#include "game/NewCampPartsGmk.h"
#include "game/MapTask.h"
#include "game/MapPartsArea.h"
#include "game/MapArea.h"
#include "game/MenuCommonTask.h"
#include "game/GameConfig_unk.h"
#include "game/SetConfig.h"
#include "atn/SoundManager.h"
#include "game/NpcManager.h"
#include "game/NpcTask.h"
#include "game/PlayerManager.h"
#include "game/Inventory.h"
#include "game/CharaStatus.h"
#include "game/GameUI.h"
#include "atn/RenderManager.h"
#include "atn/RenderSetting_unk.h"
#include "atn/LH_Xsca.h"
#include "atn/GraphicsDevice.h"
#include "game/NewCampPartsBase.h"
#include "atn/Csv.h"
#include "std/vector_assign.h"
#include "atn/CameraVectorAssign_unk.h"
#include "atn/Lerp_unk.h"

extern "C" atn::Vector3 lbl_807C7030; // inferred: zero vector
extern "C" atn::SoundRef fn_80117228(int id); // inferred: plays a system sound effect
extern "C" GameTask* lbl_8087F430;
class TownTask;
extern "C" TownTask* lbl_8087FA20; // inferred: town task
#include "atn/Xsca_unk.h"

struct Pad_unk;
extern "C" Pad_unk* lbl_8087EF70; // inferred: pad
extern "C" float fn_800A56A8(void* pad, int port, int axis, int arg); // inferred: stick axis
extern "C" GameConfig_unk* lbl_8087F0A8;

// inferred: 0x64-byte record of camp_font_conf.csv (list lbl_807C912C, read by vf0C): colours of a font;
// names invented
// inferred: the colours are small classes with a constructor of their own (the original copies them word by word when
// the vector grows and in pairs from the local; names invented)
struct ElemRgb_unk {
    ElemRgb_unk() {}
    int r;
    int g;
    int b;
};
struct ElemArgb_unk {
    ElemArgb_unk() {}
    int a;
    int r;
    int g;
    int b;
};
struct ElemColor_unk {
    int mId;
    ElemRgb_unk mColor;
    ElemArgb_unk mShadow;
};
struct NewCampElem_unk {
    int m00;
    char mName[0x20];     // 0x04: inferred: name of the debug menu folder
    ElemColor_unk mBase;  // 0x24
    ElemColor_unk mAfter; // 0x44
};
namespace std {

// inferred: push_back of the elements of the csv (0x80530814), with the storage pieces of std/vector.h written for
// this element: the registers of the whole loop depend on them (0x805306E0). Names invented.

// inferred: the size in bytes and the new storage share one variable: the storage takes its register (r17) behind the
// new capacity (r24)
template <>
inline NewCampElem_unk* vector<NewCampElem_unk>::__allocate(size_type n) {
    n = n * sizeof(NewCampElem_unk);
    n = (unsigned int)::operator new(n);
    if (n == 0) {
        __msl_error("Memory allocation failure");
    }
    return (NewCampElem_unk*)n;
}

// inferred: the old capacity by reference: its register (r24) is taken between the constants of the loop
static inline unsigned int NewCampGrow_unk(vector<NewCampElem_unk>& v, const unsigned int& cap, const unsigned int& n) {
    unsigned int grown;
    if (cap < v.max_size() / 3) {
        grown = cap + __vec_max_unk((unsigned int)((cap + 1) * 3 / 5), n);
    } else if (cap < v.max_size() / 3 * 2) {
        grown = cap + __vec_max_unk((unsigned int)((cap + 1) / 2), n);
    } else {
        grown = v.max_size();
    }
    return grown;
}
static inline unsigned int NewCampNextCap_unk(vector<NewCampElem_unk>& v, unsigned int size, unsigned int n) {
    unsigned int old = v.mCap;
    const unsigned int& cap = old;
    unsigned int need = size + n - cap;
    if (need > v.max_size() - cap) {
        __msl_error("vector length error");
    }
    unsigned int grown = NewCampGrow_unk(v, cap, need);
    if (grown > v.max_size()) {
        __msl_error("vector length error");
    }
    return grown;
}
static inline void NewCampReserve_unk(vector<NewCampElem_unk>& v, __vec_split_unk<NewCampElem_unk>& buf, unsigned int size,
                               unsigned int n) {
    unsigned int cap = NewCampNextCap_unk(v, size, n);
    buf.mData = vector<NewCampElem_unk>::__allocate(cap);
    buf.mCap = cap;
    buf.mStart = v.mSize;
}
static inline void NewCampSwap_unk(vector<NewCampElem_unk>& v, __vec_split_unk<NewCampElem_unk>& buf) {
    buf.__push_front_resize_unk(v.mData, v.mData + v.mSize);
    v.mSize = 0;
    __vec_swap_unk(v.mCap, buf.mCap);
    __vec_swap_unk(v.mData, buf.mData);
    v.mSize = buf.mSize;
    buf.mSize = 0;
}
template <>
inline void vector<NewCampElem_unk>::__push_unk(size_type n, const NewCampElem_unk& x) {
    if (n < this->mCap) {
        this->__push_fast_unk(n, x);
        return;
    }
    __expand_by_cap_unk(1, this->mCap);
    __vec_split_unk<NewCampElem_unk> buf(&this->mCap);
    NewCampReserve_unk(*this, buf, n, 1);
    buf.__append_copies_unk(1, x);
    NewCampSwap_unk(*this, buf);
}

} // namespace std
static std::vector<NewCampElem_unk> sElems_unk; // inferred: cleared by the constructor
static NewCampPair_unk sNullPair; // inferred: returned by fn_80530384 for a missing id

extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0;
inline atn::GraphicsDevice_unk* GetGraphics_unk() {
    return lbl_8087EEE0;
}
// inferred: setters (weak copies; C names: the method names are unknown)

extern "C" atn::Task* fn_8052A888(atn::Task* parent) {
    if (parent != 0) {
        return new ((MemoryTag)1, "", "", 0) NewCampTask(parent);
    }
    return 0;
}

NewCampTask::NewCampTask(atn::Task* parent)
    : atn::Task(parent), m5C(0), m60(0), m454(0), m458(0.0f), m45C(3.0f), m464(0), m11F0(0), m11F4(0), m11F8(0),
      m11FC(40.0f, 0.0f, 210.0f), m1208(40.0f, 0.0f, -20.0f), m1214(atn::DegToRad_unk(55.0f)), m121C(0), m1220(0),
      m12AC(0), m12D0(0.0f), m12D4(lbl_807C7030), m12E0(lbl_807C7030), m12EC(lbl_807C7030), m12F8(lbl_807C7030),
      m1304(1), m1308(0), m133C(0), m1350(0), m1354(0), m1358(0), m135C(60), m1364(0), m1368(3.0f), m136C(0),
      m1370(0.0f, 0.0f, 80.0f) {
    m134C.fn_80470364("/preload/camp.pk", 0, 0, 1);
    sElems_unk.clear();
    m1344.vf0C("database/camp/camp_font_conf.csv");
    mCamera.fn_8052ACC8((GetGraphics_unk())->fn_80076FF8());
    if ((GetGraphics_unk())->fn_80076FF8() < 1.5f) {
        m136C = 1;
        mCamera.fn_8052ACC8(1.3333334f);
    }
    atn::Vector3 offset(m136C != 0 ? m1370 : atn::Vector3(0.0f, 0.0f, 0.0f));
    mCamera.SetPosition(m11FC + offset);
    mCamera.SetTarget_unk(m1208 + offset);
    mCamera.fn_8037F688(m1214);
    m460 = MapTask::SetTask(this, "database/map/ui_campmenu.map");
    m460->fn_8052ACD0(6);
    m460->fn_800D246C(1);
    mTop = NewCampPartsTop::fn_80529118(this);
    mTop->fn_800D246C(1);
    mStatus = NewCampPartsStatus::fn_805268C8(this);
    mStatus->fn_800D246C(1);
    mMapSelect = NewCampPartsMapSelect::fn_8051B920(this);
    mMapSelect->fn_800D246C(1);
    mItem = NewCampPartsItem::fn_805169F8(this);
    mItem->fn_800D246C(1);
    mOption = NewCampPartsOption::fn_80521E1C(this);
    mOption->fn_800D246C(1);
    mProtector = CosEditProtector::fn_801CFD68(this);
    mProtector->fn_800D246C(1);
    mGmk = NewCampPartsGmk::fn_805128C0(this);
    mGmk->fn_800D246C(1);
    mHint = NewCampPartsHint::fn_80514720(this);
    mHint->fn_800D246C(1);
    m1334.vf0C("database/camp/camp_config.csv");
    m64 = atn::FadeColor::Create(this, 0, 0, 0);
    m1360 = -1;
    m12B0.Clear_unk();
}

NewCampTask::~NewCampTask() {}

namespace atn {
class Loader;
}
atn::Loader* ResMgr_unk(); // inferred: loader of the game (lbl_8087F518)
// inferred: debug menu (atn/MindowsCommon.h; arguments in the order of game/NewCampPartsBase.cpp)
// inferred: gamma settings of the render settings (weak copy)
extern "C" atn::RenderConfig* fn_802F0990();

// inferred: loading of the camp: waits for its files, prepares the parts and the post effects and adds the debug
// menu items
int NewCampTask::vf0C() {
    (ResMgr_unk())->fn_8046ECDC(0);
    if (m60 == 0) {
        m60 = 1;
    } else if (m60 == 1) {
        m60 = 2;
    } else if (m60 == 2) {
        if (fn_800D3FA4() && !m1334.fn_80473F50() && !m1344.fn_80473F50()) {
            m460->fn_800D246C(0);
            mTop->vf1C((NewCampScene_unk*)m460);
            mTop->fn_800D246C(0);
            mStatus->vf1C((NewCampScene_unk*)m460);
            mStatus->fn_800D246C(0);
            mMapSelect->vf1C((NewCampScene_unk*)m460);
            mMapSelect->fn_800D246C(0);
            mItem->vf1C((NewCampScene_unk*)m460);
            mItem->fn_800D246C(0);
            mOption->vf1C((NewCampScene_unk*)m460);
            mOption->fn_800D246C(0);
            mProtector->vf1C((NewCampScene_unk*)m460);
            mProtector->fn_800D246C(0);
            mGmk->vf1C((NewCampScene_unk*)m460);
            mGmk->fn_800D246C(0);
            mHint->vf1C((NewCampScene_unk*)m460);
            mHint->fn_800D246C(0);
            fn_8052DEEC(0);
            (fn_802F0990())->fn_8052B7F0()->mEnable = 0;
            m468.fn_8052E1A0();
            fn_802F0990()->ResetPostFx_unk();
            fn_805303D0();
            fn_805305D0();
            atn::MindowsFolder* group = m1218.Load("NewCamp");
            group->fn_80087994("FreeCamera", &m121C, 0, 0);
            group->fn_80087E9C("CameraOfs(Aspect4:3)", &m1370, -1000.0f, 1000.0f, 1.0f, 0, 0);
            group->fn_8008771C("CameraSpeed", &m1368, 0.0f, 100.0f, 1.0f, 0, 0);
            group->fn_80087994("DispLocId", &m1220, 0, 0);
            group->fn_800874C8("InfoOnTime", &m135C, 0, 999999, 1, 0, 0);
            group->fn_80087858("CamAng", &m1214, 0.0f, 360.0f, 1.0f, 0, 0);
            group->fn_80087994("UnlockMapAll", &m1350, 0, 0);
            group->fn_80087994("MapLinkDebug", &m1364, 0, 0);
            group->fn_800874C8("BackType", &m1354, 0, 7, 1, 0, 0);
            mTop->vf40(group);
            mStatus->vf40(group);
            mMapSelect->vf40(group);
            mItem->vf40(group);
            mOption->vf40(group);
            mProtector->vf40(group);
            mGmk->vf40(group);
            mHint->vf40(group);
            for (unsigned int i = 0; i < sElems_unk.size(); i++) {
                NewCampElem_unk* elem = &sElems_unk[i];
                atn::MindowsFolder* folder = group->fn_8008937C(elem->mName);
                atn::MindowsFolder* base = folder->fn_8008937C("base");
                base->fn_800874C8("R", &elem->mBase.mColor.r, 0, 0xFF, 1, 0, 0);
                base->fn_800874C8("G", &elem->mBase.mColor.g, 0, 0xFF, 1, 0, 0);
                base->fn_800874C8("B", &elem->mBase.mColor.b, 0, 0xFF, 1, 0, 0);
                atn::MindowsFolder* baseShadow = folder->fn_8008937C("base_sdw");
                baseShadow->fn_800874C8("A", &elem->mBase.mShadow.a, 0, 0xFF, 1, 0, 0);
                baseShadow->fn_800874C8("R", &elem->mBase.mShadow.r, 0, 0xFF, 1, 0, 0);
                baseShadow->fn_800874C8("G", &elem->mBase.mShadow.g, 0, 0xFF, 1, 0, 0);
                baseShadow->fn_800874C8("B", &elem->mBase.mShadow.b, 0, 0xFF, 1, 0, 0);
                atn::MindowsFolder* after = folder->fn_8008937C("after");
                after->fn_800874C8("R", &elem->mAfter.mColor.r, 0, 0xFF, 1, 0, 0);
                after->fn_800874C8("G", &elem->mAfter.mColor.g, 0, 0xFF, 1, 0, 0);
                after->fn_800874C8("B", &elem->mAfter.mColor.b, 0, 0xFF, 1, 0, 0);
                atn::MindowsFolder* afterShadow = folder->fn_8008937C("after_sdw");
                afterShadow->fn_800874C8("A", &elem->mAfter.mShadow.a, 0, 0xFF, 1, 0, 0);
                afterShadow->fn_800874C8("R", &elem->mAfter.mShadow.r, 0, 0xFF, 1, 0, 0);
                afterShadow->fn_800874C8("G", &elem->mAfter.mShadow.g, 0, 0xFF, 1, 0, 0);
                afterShadow->fn_800874C8("B", &elem->mAfter.mShadow.b, 0, 0xFF, 1, 0, 0);
            }
            return 1;
        }
    }
    return 0;
}

// inferred: point of the start of the camera animation of `parts` (channels x, y, z; name invented)
static inline atn::Vector3 GetCurvePos_unk(NewCampPartsBase* parts, int x, int y, int z) {
    atn::Vector3 pos;
    ((Xsca_unk*)parts->m5C.fn_804786F8())->fn_805BDCBC(0)->fn_805BF410(0.0f, &pos.x, x, y, z);
    return pos;
}

void NewCampTask::vf10() {
    if (m133C != 0) {
        fn_8052C9C4();
        return;
    }
    if ((float)__fabs(fn_800A56A8(lbl_8087EF70, 0, 4, 0)) > 2.0f && m1308 == 0) {
        SetConfig::sInstance->mCampVariation = 1;
        m1308 = 15;
    }
    if (m1308 > 0) {
        m1308--;
    }
    if (m1360 != 0) {
        fn_80530DB4();
        m1360 = 0;
    }
    fn_8052D468();
    int idle = 1;
    MenuCommonTask* menu = MenuCommonTask::sInstance;
    if (menu != 0 && (menu->m4C != 0 || menu->m54 != 0 || menu->m64 != 0)) {
        idle = 0;
    }
    if (idle && m11F8 == 0) {
        if (m464 != 0) {
            ((NewCampPartsBase*)mTop)->vf3C(0);
        }
        switch (m464) {
        case 0:
            ((NewCampPartsBase*)mTop)->vf2C();
            if (m1304 == 0 && m11F4 != 0 && m11F4 != (NewCampPartsBase*)mTop) {
                m11F4->vf3C(0);
            }
            m1304 = 1;
            break;
        case 1:
            ((NewCampPartsBase*)mStatus)->vf2C();
            break;
        case 2:
            ((NewCampPartsBase*)mMapSelect)->vf2C();
            break;
        case 4:
            ((NewCampPartsBase*)mItem)->vf2C();
            break;
        case 5:
        case 7:
            ((NewCampPartsBase*)mProtector)->vf2C();
            break;
        case 6:
            ((NewCampPartsBase*)mOption)->vf2C();
            break;
        case 8:
            ((NewCampPartsBase*)mHint)->vf2C();
            break;
        }
    }
    if (lbl_8087F0A8->mInput.fn_801231D0(0x10) && m11F0->vf38() && !mProtector->fn_801D0BAC() &&
        !mTop->fn_805294E4() && mMapSelect->m1998 != 3 && mStatus->mTutorial == 0 && mHint->mTutorial == 0) {
        fn_80530174();
        fn_8052C9C4();
        if (lbl_8087EFE8 != 0) {
            lbl_8087EFE8->fn_800CFBA0(1, 0, 0x20, 30);
            lbl_8087EFE8->fn_800CFBA0(2, 0, 0x20, 15);
        }
    }
    if (lbl_8087F3C0 != 0) {
        lbl_8087F3C0->fn_8023A614(6);
    }
    if (m1358 != m1354) {
        mGmk->fn_80513020(m1354, m464);
    }
    m1358 = m1354;
}

void NewCampTask::vf14() {
    if (lbl_8087F3C0 != 0) {
        lbl_8087F3C0->fn_8023A664((void*)1);
    }
}

extern "C" int fn_80219544(int member); // inferred: character id of a party member
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
#include "atn/PostFxManager.h"
#include "atn/RenderReset_unk.h"

extern "C" atn::PostFxManager* fn_804ABF20(); // inferred: post effect manager

extern "C" PlayerManager* lbl_8087F8A0;
extern "C" atn::RenderConfig* lbl_8087EFA8; // render settings (atn::RenderConfig)
// inferred: global accessors (inline: weak copies of other files; they count for the inline budget)
extern "C" inline GameTask* fn_80121F00() {
    return lbl_8087F430;
}
extern "C" inline PlayerManager* fn_8000D9E8() {
    return (PlayerManager*)lbl_8087F8A0;
}
extern "C" inline atn::RenderConfig* fn_802F0990() {
    return lbl_8087EFA8;
}
inline SetConfig* GetSetConfig_unk() {
    return SetConfig::sInstance;
}
inline void atn::RenderConfig::SetDamage_unk(DamageEffectParam_unk p) {
    m374 = p;
}
// inferred: weak copies of game/NewCampTask.cpp (C names: their classes are unknown)
extern "C" inline NpcManager* fn_8052C654() {
    return NpcManager::sInstance;
}
// inferred: copies the base status of a character (the vtable too)
inline void* NewCampPartsBase::fn_8052C680() {
    return this->m5C.fn_804786F8();
}
// inferred: point of the camera curves at `time` (channels x, y, z and the target channels)
inline void atn::RenderManager::fn_8052C6C0() {
    this->m554 = 1;
}
// inferred: second camera of the render manager (m558)
inline void atn::RenderManager::fn_8052C6CC(const atn::Camera* camera) {
    this->m558 = *camera;
}
// inferred: weak copy before fn_8052C108 (first used by vf10 in the original)

// inferred: opens the camp: lists the party members (with the status of the ones in the party), sets the
// camera of the camp and the parts
void NewCampTask::fn_8052C108(NewCampOpen_unk* open) {
    m5C = 1;
    fn_80117228(0x1F);
    ((GameUICounter_unk*)&m1224)->fn_803CF734();
    ((GameUICounter_unk*)&m1268)->fn_803CF734();
    NewCampPair_unk pair;
    pair.mId = 0;
    pair.m04 = fn_8000D9E8()->fn_8054A33C(pair.mId);
    m1224.push_back(pair);
    ((atn::FixedArray_unk<NewCampPair_unk, 8>*)&m1268)->push_back(pair);
    MemberList_unk* members = fn_80217D9C(((GameTask*)fn_80121F00())->fn_8052C64C());
    if (members != 0) {
        for (unsigned int i = 1; i < 7; i++) {
            int left = 0;
            switch (i) {
            case 0:
                left = fn_80121F00()->fn_80370174(0x124);
                break;
            case 1:
                left = fn_80121F00()->fn_80370174(0x125);
                if (((GameTask*)fn_80121F00())->fn_8052C64C() <= 109000 &&
                    fn_80121F00()->fn_80370174(0x764) < 1) {
                    left = 1;
                }
                break;
            case 2:
                left = fn_80121F00()->fn_80370174(0x126);
                break;
            case 3:
                left = fn_80121F00()->fn_80370174(0x127);
                break;
            case 4:
                left = fn_80121F00()->fn_80370174(0x128);
                break;
            case 5:
                left = fn_80121F00()->fn_80370174(0x12A);
                break;
            case 6:
                left = fn_80121F00()->fn_80370174(0x129);
                break;
            }
            if (members->mCampMembers[i] == 0 || left != 0) {
                continue;
            }
            pair.mId = i;
            CharaTask* chara = fn_8000D9E8()->FindByName_unk(i);
            if (chara == 0) {
                int id = fn_80219544(pair.mId);
                for (NpcTask* npc = (fn_8052C654())->fn_8052C990(); npc != 0; npc = npc->fn_8052C65C()) {
                    if (id == npc->GetCharaNo_unk() && npc->fn_80244CA0() && !npc->IsFrozen_unk()) {
                        chara = npc;
                        break;
                    }
                }
            } else {
                (Inventory::Order()->GetPlayerStatusInfo(pair.mId))->fn_8052C664(chara->GetStatus_unk());
                (Inventory::Order()->GetPlayerStatusInfo(pair.mId))->fn_8052C66C(0);
                (Inventory::Order()->GetPlayerStatusInfo(pair.mId))->fn_8052C674();
            }
            if (chara != 0 && (!chara->fn_80244CA0() || chara->IsFrozen_unk())) {
                chara = 0;
            }
            pair.m04 = chara;
            m1224.push_back(pair);
            if (chara != 0) {
                ((atn::FixedArray_unk<NewCampPair_unk, 8>*)&m1268)->push_back(pair);
            }
        }
    }
    if (fn_80121F00() != 0) {
        fn_80121F00()->fn_8037529C(0xFFFFFFFF, 0, 0, 0, 10);
    }
    mOpen = *open;
    mTop->vf24();
    mStatus->vf24();
    mMapSelect->vf24();
    mItem->vf24();
    mOption->vf24();
    mProtector->vf24();
    mGmk->vf24();
    mHint->vf24();
    m1308 = 0;
    mB1C.fn_8052E1A0();
    m468.fn_8052FA44();
    atn::Vector3 ofs(m136C != 0 ? m1370 : atn::Vector3(0.0f, 0.0f, 0.0f));
    XsfCurveSet_unk* curves = ((Xsca_unk*)((NewCampPartsBase*)mStatus)->fn_8052C680())->fn_805BDCBC(0);
    m11FC = curves->fn_8052C688(0.0f);
    m1208 = curves->fn_8052C6A4(0.0f);
    mCamera.SetPosition(m11FC + ofs);
    mCamera.SetTarget_unk(m1208 + ofs);
    mCamera.fn_8037F688(m1214);
    mCamera.fn_8004B378();
    fn_8008B964()->SetCamera_unk(mCamera);
    m260 = mCamera;
    (fn_8008B964())->fn_8052C6C0();
    (fn_8008B964())->fn_8052C6CC(&m260);
    ((DamageEffectParam_unk*)&m130C[0x1310 - 0x130C])->mEnabled = 1;
    fn_802F0990()->SetDamage_unk(*(DamageEffectParam_unk*)&m130C[0x1310 - 0x130C]);
    if (mOpen.mMenu != 0) {
        fn_8052DEEC(mOpen.mMenu);
    } else {
        mGmk->fn_80512C90(m464);
    }
    mGmk->fn_80513020(m1354, m464);
    m1360 = (GetSetConfig_unk())->fn_8052C0E8();
    fn_80530DB4();
    fn_804ABF20()->fn_800A97C4();
}

void NewCampTask::fn_8052C9C4() {
    if (m133C == 0) {
        if (lbl_8087F430 != 0) {
            lbl_8087F430->m563C = 0x12;
        }
        m133C = 1;
        fn_80117228(0x20);
    } else {
        fn_8052CA6C();
        m133C = 0;
        if (lbl_8087F430 != 0) {
            lbl_8087F430->fn_8037529C(-1, 0xFFFFFF, 0, 0, 10);
        }
    }
    m5C = 0;
}


// inferred: motion blur of the render settings (+0x240)
// inferred: closes the camp: restores the scene, the camera and the post effects saved when the camp opened
// (mB1C), closes the parts and turns off the effects of the camp
void NewCampTask::fn_8052CA6C() {
    if (lbl_8087F430 != 0) {
        ((GameTask*)lbl_8087F430)->fn_8036E624();
    }
    mB1C.fn_8052FA44();
    mTop->vf28();
    mStatus->vf28();
    mMapSelect->vf28();
    mItem->vf28();
    mOption->vf28();
    mProtector->vf28();
    mGmk->vf28();
    mHint->vf28();
    m1310.mEnabled = 0;
    fn_802F0990()->SetDamage_unk(m1310);
    MotionBlurParam_unk blur(*(fn_802F0990())->fn_8052D3C8());
    blur.mEnabled = 0;
    (fn_802F0990())->fn_8052D3D0(blur);
    atn::RenderManager::instance_->m554 = 0;
    lbl_8087EF8C->fn_800A97C4();
    if (m1340.fn_800CB58C()) {
        m1340.fn_800CB5C8(10, 0);
    }
    m5C = 0;
}

// ---- fn_8052D468: camera of the camp (over the inlining budget: the accessors are weak copies) ----
extern "C" atn::Vector3 fn_80383728(const atn::Camera* camera); // inferred: direction the camera looks at
extern "C" float fn_800F8524(const float* a, const float* b, float t); // inferred: lerp of two floats
void* GetPad_unk();
// inferred: end of the lerp of the camera path (passed by address to fn_800F8524); name invented
static float sCamPathEnd_unk = 1.0f;
// inferred: offsets of the camera of the parts (m64: 4:3 screen, m70: 16:9)
inline atn::Vector3 NewCampPartsBase::fn_8052DEA4() {
    return this->m64;
}
inline atn::Vector3 NewCampPartsBase::fn_8052DEB8() {
    return this->m70;
}

// inferred: camera of the camp: the camera of the parts (curves of the xsca, path m12B0 or free camera m121C)
// plus the offset of the parts; the second camera (m558 of the render manager) looks between both
void NewCampTask::fn_8052D468() {
    atn::Camera camera(m260);
    atn::Vector3 dir = fn_80383728(&m260);
    atn::Vector3 target = fn_80383728(&mCamera);
    target = target + dir;
    target.Normalize_unk();
    target = target + dir;
    target.Normalize_unk();
    target += *camera.GetPosition_unk();
    camera.SetTarget_unk(target);
    camera.fn_8004B378();
    (fn_8008B964())->fn_8052C6CC(&camera);
    MotionBlurParam_unk blur(*(fn_802F0990())->fn_8052D3C8());
    blur.mEnabled = 0;
    (fn_802F0990())->fn_8052D3D0(blur);
    atn::Vector3 ofs(m136C != 0 ? m1370 : atn::Vector3(0.0f, 0.0f, 0.0f));
    GetPad_unk();
    if (m121C != 0) {
        mCamera.fn_8004BF64(3.0f, 3.0f);
        m11FC = *mCamera.GetPosition_unk();
        m1208 = *mCamera.GetTarget_unk();
    } else {
        if (m12AC == 1) {
            m12D0 = fn_800F8524(&m12D0, &sCamPathEnd_unk, 0.3f);
            m12EC = m12B0.GetPos_unk(m12D0);
            m12F8 = m12B0.GetPos_unk(m12D0);
        } else {
            m12EC = atn::Lerp_unk<atn::Vector3>(m12EC, m12D4, 0.3f);
            m12F8 = atn::Lerp_unk<atn::Vector3>(m12F8, m12E0, 0.3f);
        }
        if (m11F8 == 0) {
            atn::Vector3 parts((m136C != 0 && m11F0 != 0) ? m11F0->fn_8052DEA4() : lbl_807C7030);
            parts += (m136C == 0 && m11F0 != 0) ? m11F0->fn_8052DEB8() : lbl_807C7030;
            mCamera.SetPosition(m11FC + m12EC + ofs + parts);
            mCamera.SetTarget_unk(m1208 + m12F8 + ofs + parts);
        } else if (m11F8 == 1 && m454 != 0) {
            m458 += m45C;
            XsfCurveSet_unk* curves = ((Xsca_unk*)m454)->fn_805BDCBC(0);
            m11FC = curves->fn_8052C688(m458);
            m1208 = curves->fn_8052C6A4(m458);
            atn::Vector3 cur((m136C != 0 && m11F0 != 0) ? m11F0->fn_8052DEA4() : lbl_807C7030);
            atn::Vector3 prev((m136C != 0 && m11F4 != 0) ? m11F4->fn_8052DEA4() : lbl_807C7030);
            cur += (m136C == 0 && m11F0 != 0) ? m11F0->fn_8052DEB8() : lbl_807C7030;
            prev += (m136C == 0 && m11F4 != 0) ? m11F4->fn_8052DEB8() : lbl_807C7030;
            atn::Vector3 parts = atn::Lerp_unk<atn::Vector3>(prev, cur, m458 / curves->fn_8052DECC());
            mCamera.SetPosition(m11FC + m12EC + ofs + parts);
            mCamera.SetTarget_unk(m1208 + m12F8 + ofs + parts);
            if (m458 > curves->fn_8052DECC() || m458 < 0.0f) {
                m11F8 = 0;
            }
            bool moving = false;
            if (m45C > 0.0f) {
                if (m458 < curves->fn_8052DECC() - 5.0f) {
                    moving = true;
                }
            } else if (m45C < 0.0f) {
                if (m458 > 5.0f) {
                    moving = true;
                }
            }
            if (moving) {
                MotionBlurParam_unk blur2(*(fn_802F0990())->fn_8052D3C8());
                blur2.mEnabled = 0;
                (fn_802F0990())->fn_8052D3D0(blur2);
            }
        }
    }
    if (m1340.fn_800CB58C() != 0 && fn_8052DED4()) {
        m1340.fn_800CB5C8(20, 0);
    }
    mCamera.fn_8037F688(m1214);
    mCamera.fn_8004B378();
    fn_8008B964()->SetCamera_unk(mCamera);
}

void NewCampTask::fn_8052DEEC(int state) {
    int prev = m464;
    int top = 0;
    m11F4 = m11F0;
    m464 = state;
    switch (state) {
    case 0:
        m11F0 = (NewCampPartsBase*)mTop;
        top = 1;
        break;
    case 1:
        lbl_8087F430->fn_803750E4(0x146);
        m11F0 = (NewCampPartsBase*)mStatus;
        break;
    case 2:
        lbl_8087F430->fn_803750E4(0xEC);
        if (lbl_8087FA20 != 0) {
            lbl_8087F430->fn_803750E4(0x1BA);
        }
        m11F0 = (NewCampPartsBase*)mMapSelect;
        break;
    case 4:
        m11F0 = (NewCampPartsBase*)mItem;
        break;
    case 5:
        m11F0 = (NewCampPartsBase*)mProtector;
        mProtector->m1E0 = 0;
        break;
    case 7:
        m11F0 = (NewCampPartsBase*)mProtector;
        mProtector->m1E0 = 1;
        break;
    case 6:
        m11F0 = (NewCampPartsBase*)mOption;
        break;
    case 8:
        m11F0 = (NewCampPartsBase*)mHint;
        break;
    }
    m11F0->vf30();
    if (m464 != 6 && m464 != 1) {
        m11F0->vf3C(1);
    }
    if (prev == 0 && m464 != 0) {
        m1340 = fn_80117228(7);
    }
    if (top) {
        if (m11F4 != 0) {
            m11F8 = 1;
            m454 = m11F4->m5C.fn_804786F8();
            m458 = ((Xsca_unk*)m11F4->m5C.fn_804786F8())->fn_805BDCBC(0)->mEnd;
            m45C = -m1368;
        } else {
            m11F8 = 0;
            m11FC = GetCurvePos_unk((NewCampPartsBase*)mStatus, 1, 2, 3);
            m1208 = GetCurvePos_unk((NewCampPartsBase*)mStatus, 7, 8, 9);
        }
    } else {
        m11F8 = 1;
        m454 = m11F0->m5C.fn_804786F8();
        m458 = 0.0f;
        m45C = m1368;
    }
    if (m5C != 0) {
        mGmk->fn_80512C90(m464);
    }
    m1304 = 0;
}

// inferred: the render camera read through a const accessor (with the member read directly the two
// stores of the copy of the bloom come in the other order)
static inline const Camera_unk& CameraOf_unk(atn::RenderManager* view) { return view->mCamera; }

// inferred: saves the scene, the camera and the post effects of the game (done when the camp opens)
void NewCampView_unk::fn_8052E1A0() {
    mScene = *atn::RenderManager::instance_->fn_800C16B4();
    mCamera = CameraOf_unk(atn::RenderManager::instance_);
    mShadow = fn_802F0990()->m104;
    mColor = fn_802F0990()->m03C;
    mBloom = fn_802F0990()->m054;
    mDof = fn_802F0990()->mDof;
    mColorMatrix = fn_802F0990()->m324;
    mGamma = *(fn_802F0990())->fn_8052B7F0();
}

// inferred: sets the scene, the camera and the post effects of the view
// inferred: setter of the color matrix (registers of the copy of the rows in fn_8052CA6C); name invented
static inline void SetColorMatrix_unk(atn::RenderConfig* config, const ColorMatrixParam_unk& matrix) {
    config->m324 = matrix;
}
void NewCampView_unk::fn_8052FA44() {
    *atn::RenderManager::instance_->fn_800C16B4() = mScene;
    atn::RenderManager::instance_->SetCamera_unk(mCamera);
    fn_802F0990()->m03C = mColor; // inferred: clear color
    fn_802F0990()->mDof = mDof;
    fn_802F0990()->m054 = mBloom;
    fn_802F0990()->m104 = mShadow;
    SetColorMatrix_unk(fn_802F0990(), mColorMatrix);
    *(fn_802F0990())->fn_8052B7F0() = mGamma;
}

// inferred: field of view of the camp camera (name invented; read through an inline, found with the Val_unk probe)
static inline float FovyOf_unk(const NewCampTask* task) {
    return task->m1214;
}

// inferred: m11F8 cleared between the two camera points; the field of view read through FovyOf_unk
void NewCampTask::fn_80530174() {
    m11FC = atn::Vector3(40.0f, 0.0f, 210.0f);
    m11F8 = 0;
    m1208 = atn::Vector3(40.0f, 0.0f, -20.0f);
    m1214 = 0.9599311f;
    m458 = 0.0f;
    m45C = m1368;
    m121C = 0;
    m1220 = 0;
    m11F0 = 0;
    m12EC = lbl_807C7030;
    m12F8 = lbl_807C7030;
    m12D4 = lbl_807C7030;
    m12E0 = lbl_807C7030;
    atn::Vector3 offset = m136C ? m1370 : atn::Vector3(0.0f, 0.0f, 0.0f);
    mCamera.SetPosition(m11FC + offset);
    mCamera.SetTarget_unk(m1208 + offset);
    mCamera.mFovy = FovyOf_unk(this);
    fn_8052DEEC(0);
}

// inferred: empties the two vectors of a curve; the original reads both sizes before the first store
static inline void ClearCurve_unk(Event::EffectLists_unk& curve) {
    unsigned int& points = curve.mPoints.mSize;
    unsigned int& lengths = curve.mLengths.mSize;
    unsigned int n = points;
    unsigned int m = lengths;
    points -= n;
    curve.m0C = 0.0f;
    lengths -= m;
    curve.m1C = 0;
}

void NewCampTask::fn_8053032C(atn::Vector3 pos, atn::Vector3 rot) {
    m12AC = 0;
    ClearCurve_unk(m12B0);
    m12D4 = pos;
    m12E0 = rot;
}

NewCampPair_unk& NewCampTask::fn_80530384(int id) {
    for (unsigned int i = 0; i < m1224.size(); i++) {
        if (id == m1224.mData[i].mId) {
            return m1224.mData[i];
        }
    }
    return sNullPair;
}

extern "C" int strcmp(const char* a, const char* b);
extern "C" float fn_800DC288(const char* s); // inferred: string to float

// inferred: reads camp_config.csv: the damage effect of the camp starts from the one of the render settings
// ("angle", "color" r g b a, "scale", "zoom")
// inferred: not static and before fn_805303D0, so that the message of the vector comes first in the pool;
// auto-inlined into fn_805305D0 and the out-of-line copy is removed by the linker (approved exception)
void NewCampAddElem_unk(const NewCampElem_unk& elem) {
    sElems_unk.push_back(elem);
}
void NewCampTask::fn_805303D0() {
    atn::Csv csv;
    m1310 = fn_802F0990()->m374;
    csv.SetData((const char*)m1334.fn_80470580(), m1334.fn_8047059C());
    do {
        const char* key = csv.fn_8005B9CC();
        if (strcmp(key, "angle") == 0) {
            m1310.mAngle = fn_800DC288(csv.fn_8005B9CC());
        } else if (strcmp(key, "color") == 0) {
            m1310.mColor.r = fn_800DC288(csv.fn_8005B9CC());
            m1310.mColor.g = fn_800DC288(csv.fn_8005B9CC());
            m1310.mColor.b = fn_800DC288(csv.fn_8005B9CC());
            m1310.mColor.a = fn_800DC288(csv.fn_8005B9CC());
        } else if (strcmp(key, "scale") == 0) {
            m1310.mScale = fn_800DC288(csv.fn_8005B9CC());
        } else if (strcmp(key, "zoom") == 0) {
            m1310.mZoom = fn_800DC288(csv.fn_8005B9CC());
        }
    } while (csv.fn_8005BBF8());
    m1334.fn_80473F88();
}

extern "C" char* strcpy(char* dst, const char* src);
extern "C" int fn_800DC12C(const char* s); // inferred: string to int

// inferred: reads camp_font_conf.csv into sElems_unk (lines starting with ';' are comments): name, id and the
// sixteen colour values
// NONMATCHING: 94% - only the inlined push_back of sElems_unk: the original keeps the size read by push_back for the growth
// and one variable for the capacity (est 0 with __push_unk specialized; then &buf must win over this: causas7 qO)
// logica revisada 2026-12-23
void NewCampTask::fn_805305D0() {
    atn::Csv csv;
    csv.SetData((const char*)m1344.fn_80470580(), m1344.fn_8047059C());
    NewCampElem_unk elem;
    elem.mBase.mId = 0;
    elem.mBase.mColor.r = 0;
    elem.mBase.mColor.g = 0;
    elem.mBase.mColor.b = 0;
    elem.mBase.mShadow.a = 0;
    elem.mBase.mShadow.r = 0;
    elem.mBase.mShadow.g = 0;
    elem.mBase.mShadow.b = 0;
    elem.mAfter.mId = 0;
    elem.mAfter.mColor.r = 0;
    elem.mAfter.mColor.g = 0;
    elem.mAfter.mColor.b = 0;
    elem.mAfter.mShadow.a = 0;
    elem.mAfter.mShadow.r = 0;
    elem.mAfter.mShadow.g = 0;
    elem.mAfter.mShadow.b = 0;
    do {
        const char* field = csv.fn_8005B9CC();
        if (*field == 0 || *field == ';') {
            continue;
        }
        strcpy(elem.mName, field);
        elem.m00 = fn_800DC12C(csv.fn_8005B9CC());
        elem.mBase.mId = fn_800DC12C(csv.fn_8005B9CC());
        elem.mBase.mColor.r = fn_800DC12C(csv.fn_8005B9CC());
        elem.mBase.mColor.g = fn_800DC12C(csv.fn_8005B9CC());
        elem.mBase.mColor.b = fn_800DC12C(csv.fn_8005B9CC());
        elem.mBase.mShadow.a = fn_800DC12C(csv.fn_8005B9CC());
        elem.mBase.mShadow.r = fn_800DC12C(csv.fn_8005B9CC());
        elem.mBase.mShadow.g = fn_800DC12C(csv.fn_8005B9CC());
        elem.mBase.mShadow.b = fn_800DC12C(csv.fn_8005B9CC());
        elem.mAfter.mId = fn_800DC12C(csv.fn_8005B9CC());
        elem.mAfter.mColor.r = fn_800DC12C(csv.fn_8005B9CC());
        elem.mAfter.mColor.g = fn_800DC12C(csv.fn_8005B9CC());
        elem.mAfter.mColor.b = fn_800DC12C(csv.fn_8005B9CC());
        elem.mAfter.mShadow.a = fn_800DC12C(csv.fn_8005B9CC());
        elem.mAfter.mShadow.r = fn_800DC12C(csv.fn_8005B9CC());
        elem.mAfter.mShadow.g = fn_800DC12C(csv.fn_8005B9CC());
        elem.mAfter.mShadow.b = fn_800DC12C(csv.fn_8005B9CC());
        sElems_unk.push_back(elem);
    } while (csv.fn_8005BBF8());
    m1344.fn_80473F88();
}

void NewCampTask::fn_80530CD0(int duration) {
    m64->mFrame = 0;
    m64->mDelay = 0;
    m64->mDuration = duration;
    m64->mWait = 999999;
    m64->mColor0 = 0;
    m64->mColor1 = 0xFF000000;
    m64->mZ = -100000.0f;
    m64->mActive = 1;
    m68 = 1;
}

void NewCampTask::fn_80530D30(int duration) {
    m64->mFrame = 0;
    m64->mDelay = 0;
    m64->mDuration = duration;
    m64->mWait = 0;
    m64->mColor0 = 0xFF000000;
    m64->mColor1 = 0;
    m64->mZ = -100000.0f;
    m64->mActive = 1;
    m68 = 0;
}

// inferred: the early return written as !(a) || !(b) keeps the dead blr after the tail call of the original
void NewCampTask::fn_80530D88(int set, atn::ModelBase* model) {
    if (model == 0) {
        return;
    }
    if (!(0 <= set) || !(set < 3)) {
        return;
    }
    ((atn::Model*)model)->fn_8008C828(0);
}

// NONMATCHING: 97.67% (logica revisada 2026-12-23) - the original copies the alpha of the fog color again as a word after the assignment
void NewCampTask::fn_80530DB4() {
    m1354 = 0;
    m1358 = 0;
    mGmk->fn_80513020(0, m464);
    mTop->vf44();
    mStatus->vf44();
    mMapSelect->vf44();
    mItem->vf44();
    mOption->vf44();
    mProtector->vf44();
    mHint->vf44();
    mTop->vf48();
    mStatus->vf48();
    mMapSelect->vf48();
    mItem->vf48();
    mOption->vf48();
    mProtector->vf48();
    mHint->vf48();
    m460->GetArea_unk()->mAreas[0]->mScene.mFog.mColor = atn::Color(0.68235296f, 0.7254902f, 0.76862746f, 1.0f);
}
