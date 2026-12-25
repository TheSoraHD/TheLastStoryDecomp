#include "db/CharaIdTable_unk.h"
#include "atn/Texture_unk.h"
#include "atn/D2A_Common.h"
#include "atn/D2A_Data.h"
#include "db/BulletParam_unk.h"
#include "game/ChaseManager.h"
#include "db/ItemParam_unk.h"
#include "atn/EffectManager.h"
#include "Event/Manager.h"
#include "game/GameTask.h"
#include "atn/RenderManager.h"
#include "game/GameChoiceWindow.h"
#include "game/GameUI.h"
#include "atn/WordWrap_unk.h"
#include "game/GameScene.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskApi_unk.h"
#include "atn/D2A_TaskInstance.h"

// inferred: d2anime task with an end frame (GameUI 0x3EC); names invented
struct GameUIDuration_unk : public atn::D2A_Task {
    float fn_803CFC6C(); // inferred: returns the end frame
};
// inferred: gauges of the HUD (GameUI 0x83C, 0x840): d2anime tasks (frame 0x100, end frame 0xA0)
struct GameUIGauge_unk : public atn::D2A_Task {};
#include "game/CharaTask.h"
#include "game/TeamAIManager.h"
#include "atn/Sphere.h"
#include "game/GimmickCommon.h"
#include "game/CharaManager.h"
#include "game/PlayerTask.h"
#include "game/EnemyManager.h"
#include "game/EnemyTask.h"
#include "game/Inventory.h"
#include "game/AiTarget.h"
#include "game/SkillEffectManager.h"
#include "atn/GraphicsDevice.h"
#include "game/HitInfo_unk.h"
#include "atn/SoundRef.h"
#include "string.h"
#include "game/TacView.h"
#include "game/BattleTask.h"
#include "game/HomeButtonMenu.h"
#include "atn/DrawHelper.h"
#include "atn/Camera_unk.h"
#include "atn/D2A_TaskInstanceC.h"
#include "atn/Color4f_unk.h"
#include "std/vector_wstring.h"
#include "std/vector_string_push_unk.h"
#include "game/SetConfig.h"
#include "game/Input_unk.h"
#include "game/GameConfig_unk.h"
#include "game/FriendManager.h"
#include "game/BattleCharaTask.h"
#include "game/PlayerManager.h"
#include "game/Arms.h"
#include "std/vector.h"
#include "math/VecAssign_unk.h"
#include "atn/RenderSetting_unk.h"
#include "db/PlayerParam_unk.h"
#include "atn/Lerp_unk.h"
extern "C" int sprintf(char* s, const char* format, ...);

extern "C" atn::Vector3 lbl_807C7030; // inferred: zero vector
extern "C" atn::SoundRef fn_800C31F4(const char* name, int arg2, int arg3, float volume);
// inferred: sounds of the HUD and their table (.rodata of this unit, as in the original)
extern "C" {
extern const char lbl_80750558[] = "SE_UI001_012";
extern const char lbl_80750568[] = "SE_UICOM_004";
extern const char lbl_80750578[] = "SE_UICOM_001";
extern const char lbl_80750588[] = "SE_UICOM_021";
extern const char lbl_80750598[] = "SE_UICOM_026";
extern const char lbl_807505A8[] = "SE_UICOM_027";
extern const char lbl_807505B8[] = "SE_UI001_025";
extern const char lbl_807505C8[] = "SE_UI001_022";
extern const char lbl_807505D8[] = "SE_UI001_023";
extern const char lbl_807505E8[] = "SE_UI001_018";
extern const char lbl_807505F8[] = "SE_UI001_110";
extern const char lbl_80750608[] = "SE_UI001_008";
extern const char* const lbl_80750618[14] = {lbl_80750558, lbl_80750568, lbl_80750578, lbl_80750588, lbl_80750598, lbl_807505A8, lbl_807505B8, lbl_807505C8, lbl_807505D8, lbl_807505E8, lbl_807505E8, lbl_807505E8, lbl_807505F8, lbl_80750608};
}

extern "C" GameTask* lbl_8087F430;
extern "C" void fn_800D2338(atn::Task* task); // inferred: deletes the task
extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0;
extern "C" SkillEffectManager* lbl_8087F9E8;
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash
// inferred: message table (lbl_8087F1E4, as in game/MenuCommonTask.cpp)
extern "C" const wchar_t lbl_808813D0[2];
#include "atn/TextTable_unk.h"
extern "C" CharaManager<PlayerTask>* lbl_8087F8A0; // inferred: player manager
// inferred: item data of an id, null for 0 (name invented)
inline ItemParamEntry_unk* GetItem_unk(int id) {
    return id > 0 ? fn_80211480(id) : 0;
}
extern "C" void fn_80444CF8(wchar_t* text, int item, int count, int rare); // inferred: item name
extern "C" int fn_800DD3FC(wchar_t* s, const wchar_t* format, ...);       // inferred: wide sprintf
#include "MP/Manager2.h"
extern "C" MP::Manager2* lbl_8087F610; // inferred: multiplayer session (MP/Manager2.h)
// inferred: sets one component of a layout parameter by name (name invented)
inline void SetLayoutText_unk(atn::D2A_Layout_unk* layout, const char* name, const wchar_t* text) {
    layout->fn_801FEE08(fn_800DC6B4(name), text);
}
inline void SetLayoutValue_unk(atn::D2A_Layout_unk* layout, const char* name, int index, float value) {
    layout->fn_801FED24(fn_800DC6B4(name), index, value);
}
extern "C" atn::EffectManager* lbl_8087F3C0;

// inferred: bit `i` of `mask` is set (name invented)
inline bool __IsBit_unk(unsigned int mask, int i) {
    return ((1 << i) & mask) == (1 << i);
}

#define GAMEUI_CHECK(m, off) typedef char __check_##m[(int)&((GameUI*)0)->m == off ? 1 : -1]
GAMEUI_CHECK(m2F0, 0x2F0);
GAMEUI_CHECK(m30C, 0x30C);
GAMEUI_CHECK(m3D8, 0x3D8);
GAMEUI_CHECK(m3F0, 0x3F0);
GAMEUI_CHECK(m574, 0x574);
GAMEUI_CHECK(m748, 0x748);
GAMEUI_CHECK(m7B8, 0x7B8);
GAMEUI_CHECK(m814, 0x814);
GAMEUI_CHECK(m844, 0x844);
GAMEUI_CHECK(m8D0, 0x8D0);
GAMEUI_CHECK(mA84, 0xA84);
GAMEUI_CHECK(mB38, 0xB38);
GAMEUI_CHECK(mC38, 0xC38);
GAMEUI_CHECK(mD40, 0xD40);
GAMEUI_CHECK(mD90, 0xD90);
GAMEUI_CHECK(mDD0, 0xDD0);
GAMEUI_CHECK(mF14, 0xF14);
GAMEUI_CHECK(m10B4, 0x10B4);
GAMEUI_CHECK(m1158, 0x1158);
GAMEUI_CHECK(m1174, 0x1174);
GAMEUI_CHECK(m15BC, 0x15BC);
GAMEUI_CHECK(m253C, 0x253C);
GAMEUI_CHECK(m2568, 0x2568);
GAMEUI_CHECK(m2610, 0x2610);
GAMEUI_CHECK(m2664, 0x2664);
GAMEUI_CHECK(m2678, 0x2678);
GAMEUI_CHECK(m288C, 0x288C);

GameUI* lbl_8087F490;
int lbl_8087F494;     // inferred: debug flag "ChantTimeHalf" (fn_803CFC78): frames counted at 60 per second (else 30)

// inferred: colours of the HUD (0x807C8628-0x807C8728, .bss of this file); they are set by the static
// initializer (__sinit, 0x803E78B4) and registered in the debug menu by fn_803CFC78 (names from its
// entries). Sixteen objects, not one array: the code keeps a pointer to each one (anchor + offset)
atn::Color sColorJobSoldier_unk(255 / 255.0f, 217 / 255.0f, 51 / 255.0f, 0.0f);
atn::Color sColorJobMagic_unk(230 / 255.0f, 46 / 255.0f, 46 / 255.0f, 0.0f);
atn::Color sColorJobHealer_unk(125 / 255.0f, 125 / 255.0f, 125 / 255.0f, 0.0f);
atn::Color sColorJobReverser_unk(197 / 255.0f, 80 / 255.0f, 254 / 255.0f, 0.0f);
atn::Color sColorJobArcher_unk(197 / 255.0f, 80 / 255.0f, 254 / 255.0f, 0.0f);
atn::Color sColorJobOthers_unk(153 / 255.0f, 153 / 255.0f, 153 / 255.0f, 0.0f);
atn::Color sColorJobGuard_unk(125 / 255.0f, 125 / 255.0f, 125 / 255.0f, 0.0f);
atn::Color sColorAttrFire_unk(255 / 255.0f, 60 / 255.0f, 15 / 255.0f, 0.0f);
atn::Color sColorAttrIce_unk(10 / 255.0f, 10 / 255.0f, 255 / 255.0f, 0.0f);
atn::Color sColorAttrForest_unk(51 / 255.0f, 255 / 255.0f, 102 / 255.0f, 0.0f);
atn::Color sColorAttrHoly_unk(250 / 255.0f, 240 / 255.0f, 130 / 255.0f, 0.0f);
atn::Color sColorAttrWind_unk(167 / 255.0f, 248 / 255.0f, 255 / 255.0f, 0.0f);
atn::Color sColorAttrDark_unk(102 / 255.0f, 26 / 255.0f, 153 / 255.0f, 0.0f);
atn::Color sColorAttrStar_unk(153 / 255.0f, 27 / 255.0f, 27 / 255.0f, 0.0f);
atn::Color sColorAttrBack_unk(255 / 255.0f, 255 / 255.0f, 255 / 255.0f, 0.0f);
atn::Color sColorAttrBack2_unk(25 / 255.0f, 25 / 255.0f, 25 / 255.0f, 0.0f);

// inferred: frames to whole seconds, rounded up past the first (60 or 30 frames per second)
extern "C" int fn_803CE854(int frames) {
    if (lbl_8087F494 != 0) {
        return frames / 60 + 1;
    }
    return frames / 30 + 1;
}

// inferred: frames within the current second (in 1/30 s units)
extern "C" int fn_803CE8A8(int frames) {
    if (lbl_8087F494 != 0) {
        return (frames % 60) / 2;
    }
    return frames % 30;
}

GameUI* GameUI::fn_803CE910(atn::Task* parent) {
    if (parent != 0 && lbl_8087F490 == 0) {
        lbl_8087F490 = new ((MemoryTag)1, "", "", 0) GameUI(parent);
    }
    return lbl_8087F490;
}

// inferred: clear() of a vector of plain elements, without the destruction loop (names invented)
template <class T>
static inline void ClearPlain_unk(std::vector<T>& list) {
    unsigned int n = list.mSize;
    list.mSize -= n;
}

// Wrapper structs with constructors (W262C_unk, W25CC_unk, W2568_unk, MarkerList_unk) were needed for the
// scheduling windows and the loop bounds of the arrays.
inline void GameUICounter_unk::fn_803CF734() {
    mCount = 0;
}

inline void GameUI::fn_803CF740() {
    mC38.mSize = 0;
}

inline void GameUI::fn_803CF74C() {
    mD40.m00 = 0;
    mD40.m10 = 0;
    mD40.mPos = lbl_807C7030;
    mD40.m14 = 0;
    mD40.m18 = 0;
    mD40.m1C = 0.0f;
    mD3C = 0;
}

GameUI::GameUI(atn::Task* parent)
    : atn::Task(parent), m48(0.0f), m4C(-1.0f), m834(0), mD84(0), mD88(0),
      mD8C(0), mDA4(0), mDA8(0), mDAC(0), mDB0(0), mDC8(0), m1118(0), m1130(0), m1140(0), m1144(0), m1148(0), m114C(0), m1150(0), m1154(0), m1170(0), m15B4(0), m15B8(0),
      m253C(0), m2540(0), m254C(0), m255C(-1), m2560(0.0f), m2658(0), mSeState(0), mSeMask(0), m2668(1.0f), m266C(0.07f), m2670(5.0f), m2674(3000.0f),
      m2678(128, 128, 128, 255), m2688(10, 10, 128, 255), m2698(128, 128, 128, 255), m26A8(10, 10, 255, 255), m26B8(0, 0, 0, 255), m26C8(19, 59, 23, 255), m26D8(220, 220, 200, 255), m26E8(250, 150, 90, 255), m26F8(140, 170, 220, 255), m2708(60, 100, 70, 255), m2718(250, 240, 130, 255), m2728(255, 180, 0, 0), m2738(0, 180, 80, 0), m2748(255, 100, 100, 0), m2758(90, 90, 90, 0), m2768(50, 20, 90, 0), m2778(150, 100, 200, 0), m288C(255, 255, 255, 0), m289C(85, 112, 206, 255) {
    m2788.mCount = 0;
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 5; j++) {
            m318[i].mInst[j] = 0;
        }
    }
    ClearPlain_unk(m30C);
    m3D8 = 0;
    m3DC[0] = 0;
    m3DC[1] = 0;
    m3DC[2] = 0;
    m3DC[3] = 0;
    m3EC = 0;
    m3F0.mSize = 0;
    mDCC = 1;
    mDD0 = 0.0f;
    for (int i = 0; i < 32; i++) {
        mF14[i] = 0;
        mF94[i] = 0;
        m1014[i] = i;
    }
    for (int i = 0; i < 8; i++) {
        m10B4[i] = 0;
        m10D4[i] = 0;
    }
    m10F4 = 0;
    for (int i = 0; i < 8; i++) {
        m574[i] = 0;
        m594[i] = 0;
    }
    m5B8 = 0;
    for (int i = 0; i < 16; i++) {
        for (int j = 0; j < 5; j++) {
            m5BC[i][j] = 0;
        }
    }
    for (int i = 0; i < 6; i++) {
        m6FC[i] = 0;
    }
    m714[0] = 0;
    m71C[0] = 0;
    m714[1] = 0;
    m71C[1] = 0;
    m724 = 0;
    m728 = 0;
    m72C = 0;
    m730 = 0;
    m734 = 0;
    m738 = 0;
    for (int i = 0; i < 12; i++) {
        m8A0[i] = 0;
    }
    mA84 = 0;
    mA88 = 0;
    ((GameUICounter_unk*)&m8D0)->fn_803CF734();
    m73C = 0;
    m740 = 0;
    m744 = 0;
    m7B8 = 0;
    m7BC = 0;
    for (int i = 0; i < 4; i++) {
        m814[i * 2] = 0;
    }
    for (int i = 0; i < 4; i++) {
        m814[i * 2 + 1] = 0;
    }
    m834 = 0;
    m844 = 0;
    m85C.mSize = 0;
    m870 = 0;
    for (int i = 0; i < 5; i++) {
        m848[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        m874[i] = 0;
    }
    m838 = 0;
    m263C = 0;
    m2640 = 0;
    mD78 = 0;
    mD7C = 5;
    mD80 = 0;
    m10F8 = 0;
    m10FC = 0;
    m1100 = 64.0f;
    for (int i = 0; i < 6; i++) {
        mB08[i] = 0;
    }
    mB20[0] = 0;
    mB20[1] = 0;
    mB20[2] = 0;
    mB20[3] = 0;
    mB20[4] = 0;
    mB20[5] = 0;
    for (int i = 0; i < 8; i++) {
        mB38[i].m00 = 0;
        mB38[i].m04 = 0;
    }
    mD6C = 0;
    m264C = 0x2D;
    m2654 = 0;
    m2644 = 0;
    m2648 = 0;
    m2650 = 0;
    m1104 = 0;
    m1108 = 0;
    m110C = 0;
    m1110 = 0;
    m1114 = 0;
    m1120 = 0;
    m1124 = 0;
    m1128 = 0;
    m1130 = 0;
    m2544 = 0;
    m2548 = 0;
    mDB8 = 0;
    mDBC = 0;
    mA8C = 0;
    for (int i = 0; i < 10; i++) {
        mA90[i] = 0;
        mAB8[i] = 0;
        mAE0[i] = 0;
    }
    mDB4 = 0;
    memset(m2550, 0, sizeof(m2550));
    m2564 = 0;
    m2568.m00 = 0;
    m25CC.m00 = 0;
    for (int i = 0; i < 4; i++) {
        m2610[i] = 0;
    }
    m2620 = 0;
    m2624 = 0;
    m2628 = 0;
    mDC0 = 0;
    mDC4 = 0;
    fn_803CF740();
    fn_803CF74C();
}

// inferred: a plain function, inlined in fn_803E0D84 and in the last user of the list (the linker drops the copy): the copy
// of clear() goes here (0x803CF78C); name invented
void ClearListEntries_unk(std::vector<GameUIListEntry_unk>& list) {
    list.clear();
}

GameUI::~GameUI() {
    lbl_8087F490 = 0;
}

int GameUI::vf0C() {
    if (fn_800D3FA4() != 0) {
        fn_803CFC78();
        return 1;
    }
    return 0;
}

inline float GameUIDuration_unk::fn_803CFC6C() {
    return mData.mEndFrame;
}

void GameUI::vf10() {
    fn_803E668C();
    if (m840 != 0 && !m840->IsFrozen_unk() && lbl_8087F430 != 0 && lbl_8087F430->m10D8 != 0 &&
        lbl_8087F430->m10D8->IsFlag_unk(2) && ((GameScene*)lbl_8087F430->m10D8)->fn_803CC900() > 0) {
        if (mSeState == 0) {
            if (m840->GetFrame_unk() >= 4.0f) {
                fn_800C31F4(lbl_80750618[4], 0, -1, 0.6f);
                mSeState++;
            }
        } else if (mSeState % 2 == 1) {
            if (m840->GetFrame_unk() < 4.0f) {
                mSeState = (mSeState + 1) % 14;
            }
        } else if (mSeState % 2 == 0) {
            if (m840->GetFrame_unk() >= 4.0f) {
                mSeState = (mSeState + 1) % 14;
            }
        }
    } else if (m83C == 0 || m83C->IsFrozen_unk()) {
        mSeState = 0;
    }
    for (GameUIEntry_unk* e = m3F0.begin(); e != m3F0.end();) {
        e->mFrames++;
        if (m3EC == 0 || e->mFrames >= m3EC->fn_803CFC6C()) {
            e->m00 = 0;
            e->m08 = 0;
            m3F0.erase(e);
        } else {
            e++;
        }
    }
    if (mSeMask != 0) {
        for (int i = 0; i < 14; i++) {
            if (((1 << i) & mSeMask) == (1 << i)) {
                unsigned int mask = 1 << i;
                float volume = 1.0f;
                if (i == 4) {
                    volume = 0.6f;
                } else if (i == 13) {
                    volume = 2.0f;
                }
                fn_800C31F4(lbl_80750618[i], 0, -1, volume);
                mSeMask &= ~mask;
            }
        }
    }
}

void GameUI::vf14() {}

// inferred: debug parameter menu (atn/ParamMenu_unk; same declarations as gmk/SwingObject.cpp)

// inferred: registers the parameters of the HUD in the debug menu ("GameUI": job and attribute colours, the
// colours of the tactical view cursor, the flash counters and the access icon)
void GameUI::fn_803CFC78() {
    const char* name = "GameUI";
    atn::MindowsFolder* group;
    if (m2664.mRes == 0 && lbl_8087EF10 != 0) {
        group = m2664.mRes = lbl_8087EF10->mRoot.fn_8008937C(name);
    } else {
        group = 0;
    }
    group->fn_80087994("ChantTimeHalf", &lbl_8087F494, 0, 0);
    group->fn_80088FAC("Job_Soldier", &sColorJobSoldier_unk.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_80088FAC("Job_Magic", &sColorJobMagic_unk.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_80088FAC("Job_Healer", &sColorJobHealer_unk.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_80088FAC("Job_Reverser", &sColorJobReverser_unk.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_80088FAC("Job_Archer", &sColorJobArcher_unk.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_80088FAC("Job_Others", &sColorJobOthers_unk.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_80088FAC("Job_Guard", &sColorJobGuard_unk.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_80088FAC("Attr_Fire", &sColorAttrFire_unk.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_80088FAC("Attr_Ice", &sColorAttrIce_unk.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_80088FAC("Attr_Forest", &sColorAttrForest_unk.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_80088FAC("Attr_Wind", &sColorAttrWind_unk.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_80088FAC("Attr_Holy", &sColorAttrHoly_unk.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_80088FAC("Attr_Dark", &sColorAttrDark_unk.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_80088FAC("Attr_Star", &sColorAttrStar_unk.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_80088FAC("Attr_Back", &sColorAttrBack_unk.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_80088FAC("Attr_Back2", &sColorAttrBack2_unk.r, 0.0f, 1.0f, 1.0f, 0, 0);
    atn::MindowsFolder* cursor = group->fn_8008937C("TacviewCursor");
    cursor->fn_80088FAC("WindF", &m2698.r, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->fn_80088FAC("WindB", &m26A8.r, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->fn_80088FAC("CommandF", &m2678.r, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->fn_80088FAC("CommandB", &m2688.r, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->fn_80088FAC("EnHealF", &m26B8.r, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->fn_80088FAC("EnHealB", &m26C8.r, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->fn_80088FAC("FrHealB", &m26D8.r, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->fn_80088FAC("FrFlameB", &m26E8.r, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->fn_80088FAC("FrFreezeB", &m26F8.r, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->fn_80088FAC("FrForestB", &m2708.r, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->fn_80088FAC("FrHolyB", &m2718.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_800874C8("NewFlashCount", &mD78, 0, 999, 1, 0, 0);
    group->fn_800874C8("NewFlashCountMax", &mD7C, 0, 999, 1, 0, 0);
    group->fn_80087994("NewFlashInfinity", &mD80, 0, 0);
    group->fn_80088FAC("OnCursor", &m288C.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_80088FAC("OnCursorShadow", &m289C.r, 0.0f, 1.0f, 1.0f, 0, 0);
    group->fn_8008771C("AccessIconSizeMin", &m2668, 0.0f, 1.0f, 0.01f, 0, 0);
    group->fn_8008771C("AccessIconSizeMax", &m266C, 0.0f, 1.0f, 0.01f, 0, 0);
    group->fn_8008771C("AccessIconDistMin", &m2670, 0.0f, 100000.0f, 0.01f, 0, 0);
    group->fn_8008771C("AccessIconDistMax", &m2674, 0.0f, 100000.0f, 0.01f, 0, 0);
}

// inferred: creates the parts of the HUD (d2anime tasks and instances; called by game/GameTask, released by
// fn_803D11B4)
// inferred: the paths used in every pass of a loop stay in registers as arguments of this inline (the original
// gives them the higher registers); name invented
template <class T>
static inline T* CreateInst_unk(atn::Task* parent, const char* path) {
    return T::Create(parent, path);
}
void GameUI::fn_803D022C() {
    m50.m0C = D2A_TaskInstance32_unk::Create(this, "/data/d2anime/ui_player_hpmp.d2a");
    m50.m0C->fn_800D246C(1);
    m50.m10 = D2A_TaskInstance32_unk::Create(this, "/data/d2anime/ui_player_tp_shine.d2a");
    m50.m10->fn_800D246C(1);
    if (lbl_8087F610 != 0 && !lbl_8087F610->IsShowLevel_unk()) {
        m50.m14 = 0;
    } else {
        m50.m14 = D2A_TaskInstance32_unk::Create(this, "/data/d2anime/ui_player_lv.d2a");
        m50.m14->fn_800D246C(1);
    }
    m50.m18 = D2A_TaskInstance32_unk::Create(this, "/data/d2anime/ui_player_icon_help_loop.d2a");
    m50.m18->fn_800D246C(1);
    if (lbl_8087F610 != 0 && !lbl_8087F610->IsShowLevel_unk()) {
        m50.m1C = 0;
    } else {
        m50.m1C = D2A_TaskInstance32_unk::Create(this, "/data/d2anime/ui_player_last.d2a");
        m50.m1C->fn_800D246C(1);
    }
    m50.m20 = D2A_TaskInstance32_unk::Create(this, "/data/d2anime/ui_player_heal.d2a");
    m50.m20->fn_800D246C(1);
    m50.m24 = D2A_TaskInstance32_unk::Create(this, "/data/d2anime/ui_player_icon_hate_loop.d2a");
    m50.m24->fn_800D246C(1);
    m50.m28 = D2A_TaskInstance32_unk::Create(this, "/data/d2anime/ui_player_wind_shine.d2a");
    m50.m28->fn_800D246C(1);
    m50.m2C = D2A_TaskInstance32_unk::Create(this, "/data/d2anime/ui_player_lvup.d2a");
    m50.m2C->fn_800D246C(1);
    for (int i = 0; i < 6; i++) {
        mB0[i].m0C = CreateInst_unk<D2A_TaskInstance32_unk>(this, "/data/d2anime/ui_friend_hpmp.d2a");
        mB0[i].m0C->fn_800D246C(1);
        mB0[i].m10 = CreateInst_unk<D2A_TaskInstance32_unk>(this, "/data/d2anime/ui_friend_tp_shine.d2a");
        mB0[i].m10->fn_800D246C(1);
        if (lbl_8087F610 != 0 && !lbl_8087F610->IsShowLevel_unk()) {
            mB0[i].m14 = 0;
        } else {
            mB0[i].m14 = D2A_TaskInstance32_unk::Create(this, "/data/d2anime/ui_friend_lv.d2a");
            mB0[i].m14->fn_800D246C(1);
        }
        mB0[i].m18 = CreateInst_unk<D2A_TaskInstance32_unk>(this, "/data/d2anime/ui_friend_icon_help_loop.d2a");
        mB0[i].m18->fn_800D246C(1);
        if (lbl_8087F610 != 0 && !lbl_8087F610->IsShowLevel_unk()) {
            mB0[i].m1C = 0;
        } else {
            mB0[i].m1C = D2A_TaskInstance32_unk::Create(this, "/data/d2anime/ui_friend_last.d2a");
            mB0[i].m1C->fn_800D246C(1);
        }
        mB0[i].m20 = CreateInst_unk<D2A_TaskInstance32_unk>(this, "/data/d2anime/ui_friend_heal.d2a");
        mB0[i].m20->fn_800D246C(1);
        mB0[i].m2C = CreateInst_unk<D2A_TaskInstance32_unk>(this, "/data/d2anime/ui_friend_lvup.d2a");
        mB0[i].m2C->fn_800D246C(1);
        m318[i].m14 = CreateInst_unk<D2A_TaskInstance32_unk>(this, "data/d2anime/ui_friend_icon_mag_start.d2a");
        m318[i].m14->fn_800D246C(0);
        m318[i].m18 = CreateInst_unk<D2A_TaskInstance32_unk>(this, "data/d2anime/ui_friend_icon_default.d2a");
        m318[i].m18->fn_800D246C(0);
        for (int j = 0; j < 5; j++) {
            if (j == 0) {
                m318[i].mInst[j] = m318[i].m14;
            } else if (j == 1) {
                m318[i].mInst[j] = D2A_TaskInstance32_unk::Create(this, "/data/d2anime/ui_friend_icon_mag_broken.d2a");
                m318[i].mInst[j]->fn_800D246C(1);
            } else {
                m318[i].mInst[j] = m318[i].m18;
            }
        }
    }
    m3EC = (GameUIDuration_unk*)fn_801F3FF8(this, "/data/d2anime/ui_hp_heal.d2a", 0);
    m3EC->fn_800D246C(1);
    m3EC->mVisible = 0;
    for (int i = 0; i < 8; i++) {
        m574[i] = CreateInst_unk<D2A_TaskInstance32_unk>(this, "/data/d2anime/ui_hp.d2a");
        m574[i]->fn_800D246C(1);
        m594[i] = CreateInst_unk<D2A_TaskInstance32_unk>(this, "/data/d2anime/ui_hp_shine.d2a");
        m594[i]->fn_800D246C(1);
    }
    m5B8 = fn_801F3FF8(this, "/data/d2anime/ui_hp.d2a", 0);
    m5B8->fn_800D246C(1);
    m3D8 = fn_801F3FF8(this, "/data/d2anime/ui_boss_frame.d2a", 0);
    m3D8->fn_800D246C(1);
    for (int i = 0; i < 4; i++) {
        m3DC[i] = CreateInst_unk<D2A_TaskInstance32_unk>(this, "/data/d2anime/ui_boss_hp.d2a");
        m3DC[i]->fn_800D246C(1);
    }
    for (int i = 0; i < 6; i++) {
        m6FC[i] = CreateInst_unk<D2A_TaskInstance32_unk>(this, "/data/d2anime/ui_point_down_op.d2a");
        m6FC[i]->fn_800D246C(1);
    }
    m714[0] = fn_801F3FF8(this, "/data/d2anime/ui_lever_open.d2a", 0);
    m714[0]->fn_800D246C(1);
    m71C[0] = fn_801F3FF8(this, "/data/d2anime/ui_lever_roop.d2a", 0);
    m71C[0]->fn_800D246C(1);
    m714[1] = fn_801F3FF8(this, "/data/d2anime/ui_lever_open.d2a", 0);
    m714[1]->fn_800D246C(1);
    m71C[1] = fn_801F3FF8(this, "/data/d2anime/ui_lever_roop.d2a", 0);
    m71C[1]->fn_800D246C(1);
    m72C = fn_801F3FF8(this, "/data/d2anime/ui_event_button_loop.d2a", 0);
    m72C->fn_800D246C(1);
    m730 = fn_801F3FF8(this, "/data/d2anime/ui_event_button.d2a", 0);
    m730->fn_800D246C(1);
    for (int i = 0; i < 12; i++) {
        m8A0[i] = CreateInst_unk<D2A_TaskInstance32_unk>(this, "/data/d2anime/ui_object_lock.d2a");
        m8A0[i]->fn_800D246C(1);
    }
    mA84 = fn_801F3FF8(this, "/data/d2anime/ui_aspect_event.d2a", 0);
    mA84->fn_800D246C(1);
    mA88 = fn_801F3FF8(this, "/data/d2anime/ui_object_lock_hit.d2a", 0);
    mA88->fn_800D246C(1);
    m73C = fn_801F3FF8(this, "/data/d2anime/ui_abtn_r_op.d2a", 0);
    m73C->fn_800D246C(1);
    m740 = fn_801F3FF8(this, "/data/d2anime/ui_abtn_r_cl.d2a", 0);
    m740->fn_800D246C(1);
    m744 = fn_801F3FF8(this, "/data/d2anime/ui_abtn_arrow_loop.d2a", 0);
    m744->fn_800D246C(1);
    m7B8 = fn_801F3FF8(this, "/data/d2anime/ui_abtn_l_op.d2a", 0);
    m7B8->fn_800D246C(1);
    m7BC = fn_801F3FF8(this, "/data/d2anime/ui_abtn_l_cl.d2a", 0);
    m7BC->fn_800D246C(1);
    m814[0] = (GameUIGauge_unk*)fn_801F3FF8(this, "/data/d2anime/ui_abtn_reaction_opcl.d2a", 0);
    m814[0]->fn_800D246C(1);
    m814[2] = (GameUIGauge_unk*)fn_801F3FF8(this, "/data/d2anime/ui_abtn_reaction_loop.d2a", 0);
    m814[2]->fn_800D246C(1);
    m814[4] = (GameUIGauge_unk*)fn_801F3FF8(this, "/data/d2anime/ui_abtn_reaction_shine.d2a", 0);
    m814[4]->fn_800D246C(1);
    m814[6] = (GameUIGauge_unk*)fn_801F3FF8(this, "/data/d2anime/ui_abtn_arrow_loop.d2a", 0);
    m814[6]->fn_800D246C(1);
    m814[1] = (GameUIGauge_unk*)fn_801F3FF8(this, "/data/d2anime/ui_abtn_reaction2_opcl.d2a", 0);
    m814[1]->fn_800D246C(1);
    m814[3] = (GameUIGauge_unk*)fn_801F3FF8(this, "/data/d2anime/ui_abtn_reaction2_loop.d2a", 0);
    m814[3]->fn_800D246C(1);
    m814[5] = (GameUIGauge_unk*)fn_801F3FF8(this, "/data/d2anime/ui_abtn_reaction2_shine.d2a", 0);
    m814[5]->fn_800D246C(1);
    m814[7] = (GameUIGauge_unk*)fn_801F3FF8(this, "/data/d2anime/ui_abtn_arrow2_loop.d2a", 0);
    m814[7]->fn_800D246C(1);
    m83C = (GameUIGauge_unk*)fn_801F3FF8(this, "/data/d2anime/ui_action_seek_shine_op.d2a", 0);
    m83C->fn_800D246C(1);
    m840 = (GameUIGauge_unk*)fn_801F3FF8(this, "/data/d2anime/ui_action_seek_shine.d2a", 0);
    m840->fn_800D246C(1);
    m263C = GameMessageWindow::fn_803B5470(this);
    m2640 = GameTextMessageWindow::fn_803B612C(this);
    for (int i = 0; i < 8; i++) {
        mB38[i].m00 = atn::D3AnimeInstance::Create(this, "/data/d2anime/ui_access_point_op.d2a", 1);
        mB38[i].m00->fn_800D246C(1);
        mB38[i].m04 = atn::D3AnimeInstance::Create(this, "/data/d2anime/ui_access_point_loop.d2a", 1);
        mB38[i].m04->fn_800D246C(1);
        mB38[i].m08 = atn::D3AnimeInstance::Create(this, "/data/d2anime/ui_event_icon_hostile_opcl.d2a", 1);
        mB38[i].m08->fn_800D246C(1);
        mB38[i].m0C = atn::D3AnimeInstance::Create(this, "/data/d2anime/ui_event_icon_hostile_loop.d2a", 1);
        mB38[i].m0C->fn_800D246C(1);
        mB38[i].m10 = atn::D3AnimeInstance::Create(this, "/data/d2anime/ui_event_icon_large_opcl.d2a", 1);
        mB38[i].m10->fn_800D246C(1);
        mB38[i].m14 = atn::D3AnimeInstance::Create(this, "/data/d2anime/ui_event_icon_large_loop.d2a", 1);
        mB38[i].m14->fn_800D246C(1);
        mB38[i].m18 = atn::D3AnimeInstance::Create(this, "/data/d2anime/ui_event_icon_ev_opcl_test.d2a", 1);
        mB38[i].m18->fn_800D246C(1);
        mB38[i].m1C = atn::D3AnimeInstance::Create(this, "/data/d2anime/ui_event_icon_ev_loop_test.d2a", 1);
        mB38[i].m1C->fn_800D246C(1);
    }
    m2654 = (GameUIGauge_unk*)fn_801F3FF8(this, "/data/d2anime/ui_bashohyouji.d2a", 0);
    m2654->fn_800D246C(1);
    mD70 = fn_801F3FF8(this, "/data/d2anime/ui_event_icon_new_map_opcl.d2a", 0);
    mD70->fn_800D246C(1);
    mD74 = fn_801F3FF8(this, "/data/d2anime/ui_event_icon_new_map_loop.d2a", 0);
    mD74->fn_800D246C(1);
    mDB4 = (GameUIGauge_unk*)fn_801F3FF8(this, "/data/d2anime/camp_info_bar.d2a", 0);
    mDB4->fn_800D246C(1);
    mDB8 = fn_801F3FF8(this, "/data/d2anime/ui_item_pop.d2b", 0);
    mDB8->fn_800D246C(1);
    mDBC = fn_801F3FF8(this, "/data/d2anime/ui_item_atari.d2b", 0);
    mDBC->fn_800D246C(1);
    mDC0 = (GameUIGauge_unk*)fn_801F3FF8(this, "/data/d2anime/ui_music.d2b", 0);
    mDC0->fn_800D246C(1);
}

// inferred: creates the rest of the HUD (marker textures, gauges of the overlook view, result and replay
// parts, effects); called by game/GameTask, released by fn_803D11B4

void GameUI::fn_803D0B20() {
    if (mDC8 == 0) {
        mDC8 = 1;
        mDD4.fn_800D5908("data/texture/icon_mark2.texture");
        mE04.fn_800D5908("data/texture/icon_mark2_shine.texture");
        mE34.fn_800D5908("data/texture/icon_mark.texture");
        mE64.fn_800D5908("data/texture/icon_mark_shine.texture");
        for (int i = 0; i < 16; i++) {
            for (int j = 0; j < 5; j++) {
                m5BC[i][j] = atn::D3AnimeInstance::Create(this, "/data/d2anime/ui_hate_slow2.d2a", 1);
                m5BC[i][j]->fn_800D246C(1);
            }
        }
        for (int i = 0; i < 10; i++) {
            mA90[i] = CreateInst_unk<D2A_TaskInstance32_unk>(this, "/data/d2anime/ui_magic_point.d2a");
            mA90[i]->fn_800D246C(1);
            mAB8[i] = CreateInst_unk<atn::D2A_TaskInstanceBase<8, 2> >(this, "/data/d2anime/ui_magic_speed.d2a");
            mAB8[i]->fn_800D246C(1);
            mAE0[i] = CreateInst_unk<atn::D2A_TaskInstanceBase<8, 2> >(this, "/data/d2anime/ui_magic_point_giga.d2a");
            mAE0[i]->fn_800D246C(1);
        }
        for (int i = 0; i < 32; i++) {
            mF14[i] = CreateInst_unk<atn::D2A_TaskInstanceBase<64, 8> >(this, "data/d2anime/ui_overlook_info.d2a");
            mF14[i]->fn_800D246C(1);
            mF94[i] = 0;
            m1014[i] = i;
        }
        for (int i = 0; i < 8; i++) {
            m10B4[i] = CreateInst_unk<D2A_TaskInstance32_unk>(this, "/data/d2anime/ui_overlook_skill.d2a");
            m10B4[i]->fn_800D246C(1);
            m10D4[i] = 0;
        }
        m10F4 = fn_801F3FF8(this, "data/d2anime/ui_cursor.d2a", 0);
        m10F4->fn_800D246C(1);
        m10F8 = fn_801F3FF8(this, "/data/d2anime/icon_rotta_ring.d2a", 0);
        m10F8->fn_800D246C(1);
        m844 = fn_801F3FF8(this, "/data/d2anime/ui_slash_shine.d2a", 0);
        m844->fn_800D246C(1);
        m870 = fn_801F3FF8(this, "/data/d2anime/ui_lever_rotate.d2a", 0);
        m870->fn_800D246C(1);
        m848[0] = fn_801F3FF8(this, "/data/d2anime/ui_point_slash.d2a", 0);
        m848[0]->fn_800D246C(1);
        for (int i = 0; i < 4; i++) {
            m848[i + 1] = CreateInst_unk<D2A_TaskInstance32_unk>(this, "/data/d2anime/ui_point_slash.d2a");
            m848[i + 1]->fn_800D246C(1);
        }
        m874[0] = fn_801F3FF8(this, "/data/d2anime/ui_point_slash.d2a", 0);
        m874[0]->fn_800D246C(1);
        for (int i = 0; i < 4; i++) {
            m874[i + 1] = CreateInst_unk<D2A_TaskInstance32_unk>(this, "/data/d2anime/ui_point_slash.d2a");
            m874[i + 1]->fn_800D246C(1);
        }
        mB08[0] = fn_801F3FF8(this, "data/d2anime/ui_replay_open.d2a", 0);
        mB08[0]->fn_800D246C(1);
        mB08[1] = fn_801F3FF8(this, "data/d2anime/ui_replay_wait.d2a", 0);
        mB08[1]->fn_800D246C(1);
        mB08[2] = fn_801F3FF8(this, "data/d2anime/ui_replay_shake_open.d2a", 0);
        mB08[2]->fn_800D246C(1);
        mB08[3] = fn_801F3FF8(this, "data/d2anime/ui_replay_shake_wait.d2a", 0);
        mB08[3]->fn_800D246C(1);
        mB08[4] = fn_801F3FF8(this, "data/d2anime/ui_replay_on.d2a", 0);
        mB08[4]->fn_800D246C(1);
        mB08[5] = fn_801F3FF8(this, "data/d2anime/ui_replay_loop.d2a", 0);
        mB08[5]->fn_800D246C(1);
        mB20[0] = fn_801F3FF8(this, "data/d2anime/ui_replay_loop_open.d2a", 0);
        mB20[0]->fn_800D246C(1);
        mB20[1] = fn_801F3FF8(this, "data/d2anime/ui_remain.d2a", 0);
        mB20[1]->fn_800D246C(1);
        for (int i = 0; i < 4; i++) {
            mB20[i + 2] = fn_801F3FF8(this, "data/d2anime/ui_remain_list.d2a", 0);
            mB20[i + 2]->fn_800D246C(1);
        }
        m1104 = fn_801F3FF8(this, "data/d2anime/ui_result_LvUPchara_op_xx.d2a", 0);
        m1104->fn_800D246C(1);
        m1108 = fn_801F3FF8(this, "data/d2anime/ui_result_newskill.d2a", 0);
        m1108->fn_800D246C(1);
        m1110 = fn_801F3FF8(this, "data/d2anime/ui_result_param_op.d2a", 0);
        m1110->fn_800D246C(1);
        m1114 = fn_801F3FF8(this, "data/d2anime/ui_result_param_loop.d2a", 0);
        m1114->fn_800D246C(1);
        m1140 = fn_801F3FF8(this, "/data/d2anime/ui_weakpoint_btn_opcl.d2a", 0);
        m1140->fn_800D246C(1);
        m1144 = fn_801F3FF8(this, "/data/d2anime/ui_weakpoint_btn_loop.d2a", 0);
        m1144->fn_800D246C(1);
        m1148 = fn_801F3FF8(this, "/data/d2anime/ui_weakpoint_text.d2a", 0);
        m1148->fn_800D246C(1);
        m1158.LoadRequest("data/eff/ef_ui006e_01.eff");
        m1164.LoadRequest("data/eff/ef_ui006d_01.eff");
        m1554[0].LoadRequest("data/eff/ef_ui014e_01.eff");
        m1584[0].LoadRequest("data/eff/ef_ui014d_01.eff");
        m1554[1].LoadRequest("data/eff/ef_ui015e_01.eff");
        m1584[1].LoadRequest("data/eff/ef_ui015d_01.eff");
        m1554[2].LoadRequest("data/eff/ef_ui016e_01.eff");
        m1584[2].LoadRequest("data/eff/ef_ui016d_01.eff");
        m1554[3].LoadRequest("data/eff/ef_ui017e_01.eff");
        m1584[3].LoadRequest("data/eff/ef_ui017d_01.eff");
        m2544 = fn_801F3FF8(this, "/data/d2anime/ui_event_icon_new_map_opcl.d2a", 0);
        m2544->fn_800D246C(1);
        m2548 = fn_801F3FF8(this, "/data/d2anime/ui_event_icon_new_map_loop.d2a", 0);
        m2548->fn_800D246C(1);
        m254C = fn_801F3FF8(this, "/data/d2anime/ui_magic_3.d2b", 0);
        m254C->fn_800D246C(1);
        m2550[0] = fn_801F3FF8(this, "/data/d2anime/ui_in_coming_enemy.d2b", 0);
        m2550[1] = fn_801F3FF8(this, "/data/d2anime/ui_strong_enemy.d2b", 0);
        m2550[2] = fn_801F3FF8(this, "/data/d2anime/ui_tension_max.d2b", 0);
        for (int i = 0; i < 3; i++) {
            if (m2550[i] != 0) {
                m2550[i]->fn_800D246C(1);
            }
        }
        m2564 = fn_801F3FF8(this, "/data/d2anime/ui_circle_break.d2b", 0);
        m2564->fn_800D246C(1);
        for (int i = 0; i < 4; i++) {
            m2610[i] = CreateInst_unk<atn::D2A_TaskInstanceBase<8, 2> >(this, "/data/d2anime/ui_sield.d2a");
            m2610[i]->fn_800D246C(1);
        }
        m2628 = (GameUIGauge_unk*)fn_801F3FF8(this, "/data/d2anime/ui_lockon.d2b", 0);
        m2628->fn_800D246C(1);
        mDC4 = (GameUIGauge_unk*)fn_801F3FF8(this, "/data/d2anime/arena_clear_xx.d2b", 0);
        mDC4->fn_800D246C(1);
    }
}

// inferred: releases the parts of the HUD (called by game/GameTask)
void GameUI::fn_803D11B4() {
    if (mDC8 != 0) {
        mDC8 = 0;
        mDD4.fn_800D58A4();
        mE04.fn_800D58A4();
        mE34.fn_800D58A4();
        mE64.fn_800D58A4();
        for (int i = 0; i < 16; i++) {
            for (int j = 0; j < 5; j++) {
                fn_800D2338(m5BC[i][j]);
                m5BC[i][j] = 0;
            }
        }
        for (int i = 0; i < 10; i++) {
            fn_800D2338(mA90[i]);
            mA90[i] = 0;
            fn_800D2338(mAB8[i]);
            mAB8[i] = 0;
            fn_800D2338(mAE0[i]);
            mAE0[i] = 0;
        }
        for (int i = 0; i < 32; i++) {
            fn_800D2338(mF14[i]);
            mF14[i] = 0;
            mF94[i] = 0;
            m1014[i] = i;
        }
        for (int i = 0; i < 8; i++) {
            fn_800D2338(m10B4[i]);
            m10B4[i] = 0;
            m10D4[i] = 0;
        }
        fn_800D2338(m10F4);
        m10F4 = 0;
        fn_800D2338(m10F8);
        m10F8 = 0;
        fn_800D2338(m844);
        m844 = 0;
        fn_800D2338(m870);
        m870 = 0;
        fn_800D2338(m848[0]);
        m848[0] = 0;
        for (int i = 0; i < 4; i++) {
            fn_800D2338(m848[i + 1]);
            m848[i + 1] = 0;
        }
        fn_800D2338(m874[0]);
        m874[0] = 0;
        for (int i = 0; i < 4; i++) {
            fn_800D2338(m874[i + 1]);
            m874[i + 1] = 0;
        }
        fn_800D2338(mB08[0]);
        mB08[0] = 0;
        fn_800D2338(mB08[1]);
        mB08[1] = 0;
        fn_800D2338(mB08[2]);
        mB08[2] = 0;
        fn_800D2338(mB08[3]);
        mB08[3] = 0;
        fn_800D2338(mB08[4]);
        mB08[4] = 0;
        fn_800D2338(mB08[5]);
        mB08[5] = 0;
        fn_800D2338(mB20[0]);
        mB20[0] = 0;
        fn_800D2338(mB20[1]);
        mB20[1] = 0;
        for (int i = 0; i < 4; i++) {
            fn_800D2338(mB20[i + 2]);
            mB20[i + 2] = 0;
        }
        fn_800D2338(m1104);
        m1104 = 0;
        fn_800D2338(m1108);
        m1108 = 0;
        fn_800D2338(m1110);
        m1110 = 0;
        fn_800D2338(m1114);
        m1114 = 0;
        m111C = 0;
        m112C = 0;
        fn_800D2338(m1140);
        m1140 = 0;
        fn_800D2338(m1144);
        m1144 = 0;
        fn_800D2338(m1148);
        m1148 = 0;
        m1158.Destroy();
        m1164.Destroy();
        for (int i = 0; i < 4; i++) {
            m1554[i].Destroy();
            m1584[i].Destroy();
        }
        fn_800D2338(m2544);
        m2544 = 0;
        fn_800D2338(m2548);
        m2548 = 0;
        fn_800D2338(m254C);
        m254C = 0;
        for (int i = 0; i < 3; i++) {
            if (m2550[i] != 0) {
                fn_800D2338(m2550[i]);
                m2550[i] = 0;
            }
        }
        if (m2564 != 0) {
            fn_800D2338(m2564);
            m2564 = 0;
        }
        for (int i = 0; i < 4; i++) {
            if (m2610[i] != 0) {
                fn_800D2338(m2610[i]);
                m2610[i] = 0;
            }
        }
        if (m2628 != 0) {
            fn_800D2338(m2628);
            m2628 = 0;
        }
        if (mDC4 != 0) {
            fn_800D2338(mDC4);
            mDC4 = 0;
        }
    }
}

// inferred: nonzero while the resources of the HUD are loading (called by game/GameTask)
int GameUI::fn_803D1574() {
    int busy = 0;
    if (mDC8 != 0) {
        // inferred: the textures are seen through atn::Texture, as in the other callers of fn_800D59B8
        if (mDD4.fn_800D59B8() || mE04.fn_800D59B8() ||
            mE34.fn_800D59B8() || mE64.fn_800D59B8()) {
            busy = 1;
        }
        for (int i = 0; i < 4; i++) {
            if (m1554[i].IsLoading() || m1584[i].IsLoading()) {
                busy = 1;
            }
        }
    }
    if (!fn_800D3FA4()) {
        busy = 1;
    }
    return busy;
}

// inferred: hides and stops the windows and marks of the HUD (called by game/GameTask)
void GameUI::fn_803D164C() {
    m50.m0C->fn_800D246C(0);
    m50.m0C->FreezeTask();
    m50.m10->fn_800D246C(0);
    m50.m10->FreezeTask();
    if (m50.m14 != 0) {
        m50.m14->fn_800D246C(0);
        m50.m14->SetLoop_unk(0);
        m50.m14->FreezeTask();
    }
    m50.m18->fn_800D246C(0);
    m50.m18->FreezeTask();
    if (m50.m1C != 0) {
        m50.m1C->fn_800D246C(0);
        m50.m1C->FreezeTask();
    }
    m50.m20->fn_800D246C(0);
    m50.m20->SetLoop_unk(0);
    m50.m20->FreezeTask();
    m50.m2C->fn_800D246C(0);
    m50.m2C->SetLoop_unk(0);
    m50.m2C->SetEnd_unk();
    m50.m2C->FreezeTask();
    m50.m24->fn_800D246C(0);
    m50.m24->FreezeTask();
    m50.m28->fn_800D246C(0);
    m50.m28->FreezeTask();
    for (int i = 0; i < 6; i++) {
        mB0[i].m0C->fn_800D246C(0);
        mB0[i].m0C->FreezeTask();
        mB0[i].m10->fn_800D246C(0);
        mB0[i].m10->FreezeTask();
        if (mB0[i].m14 != 0) {
            mB0[i].m14->fn_800D246C(0);
            mB0[i].m14->SetLoop_unk(0);
            mB0[i].m14->FreezeTask();
        }
        mB0[i].m18->fn_800D246C(0);
        mB0[i].m18->FreezeTask();
        if (mB0[i].m1C != 0) {
            mB0[i].m1C->fn_800D246C(0);
            mB0[i].m1C->FreezeTask();
        }
        mB0[i].m20->fn_800D246C(0);
        mB0[i].m20->SetLoop_unk(0);
        mB0[i].m20->FreezeTask();
        mB0[i].m2C->fn_800D246C(0);
        mB0[i].m2C->SetLoop_unk(0);
        mB0[i].m2C->SetEnd_unk();
        mB0[i].m2C->FreezeTask();
        for (int j = 0; j < 5; j++) {
            m318[i].mInst[j]->fn_800D246C(0);
            m318[i].mInst[j]->SetLoop_unk(0);
            m318[i].mInst[j]->SetEnd_unk();
            m318[i].mInst[j]->FreezeTask();
        }
        m318[i].m14->fn_800D246C(0);
        m318[i].m14->SetLoop_unk(0);
        m318[i].m14->SetEnd_unk();
        m318[i].m14->FreezeTask();
        m318[i].m18->fn_800D246C(0);
        m318[i].m18->SetLoop_unk(0);
        m318[i].m18->SetEnd_unk();
        m318[i].m18->FreezeTask();
    }
    m3EC->fn_800D246C(0);
    m3EC->mRepeat = 0;
    for (int i = 0; i < 8; i++) {
        m574[i]->fn_800D246C(0);
        m574[i]->FreezeTask();
        m594[i]->fn_800D246C(0);
        m594[i]->FreezeTask();
    }
    m5B8->fn_800D246C(0);
    m5B8->FreezeTask();
    m3D8->mRepeat = 0;
    m3D8->fn_800D246C(0);
    m3D8->FreezeTask();
    for (int i = 0; i < 4; i++) {
        m3DC[i]->fn_800D246C(0);
        m3DC[i]->FreezeTask();
        m3DC[i]->SetValue0_unk("line", i);
    }
    for (int i = 0; i < 6; i++) {
        m6FC[i]->fn_800D246C(0);
        m6FC[i]->SetLoop_unk(0);
        m6FC[i]->FreezeTask();
    }
    m714[0]->fn_800D246C(0);
    m714[0]->mRepeat = 0;
    m714[0]->FreezeTask();
    m71C[0]->fn_800D246C(0);
    m71C[0]->FreezeTask();
    m714[1]->fn_800D246C(0);
    m714[1]->mRepeat = 0;
    m714[1]->FreezeTask();
    m71C[1]->fn_800D246C(0);
    m71C[1]->FreezeTask();
    m72C->fn_800D246C(0);
    m72C->mRepeat = 0;
    m72C->FreezeTask();
    m730->fn_800D246C(0);
    m730->FreezeTask();
    for (int i = 0; i < 12; i++) {
        m8A0[i]->fn_800D246C(0);
        m8A0[i]->FreezeTask();
        m8A0[i]->SetLoop_unk(0);
        m8A0[i]->SetSpeed_unk(2.0f);
    }
    mA84->fn_800D246C(0);
    mA84->FreezeTask();
    mA84->mRepeat = 0;
    mA84->SetSpeed_unk(1.0f);
    mA84->SetEnd_unk();
    mA88->fn_800D246C(0);
    mA88->FreezeTask();
    mA88->mRepeat = 0;
    mA88->SetSpeed_unk(1.0f);
    mA88->SetEnd_unk();
    m73C->fn_800D246C(0);
    m73C->mRepeat = 0;
    m73C->FreezeTask();
    m740->fn_800D246C(0);
    m740->mRepeat = 0;
    m740->FreezeTask();
    m744->fn_800D246C(0);
    m744->mRepeat = 1;
    m744->FreezeTask();
    m7B8->fn_800D246C(0);
    m7B8->mRepeat = 0;
    m7B8->FreezeTask();
    m7BC->fn_800D246C(0);
    m7BC->mRepeat = 0;
    m7BC->FreezeTask();
    for (int i = 0; i < 2; i++) {
        m814[i]->fn_800D246C(0);
        m814[i]->mRepeat = 0;
        m814[i]->FreezeTask();
        m814[i + 2]->fn_800D246C(0);
        m814[i + 2]->FreezeTask();
        m814[i + 4]->fn_800D246C(0);
        m814[i + 4]->mRepeat = 0;
        m814[i + 4]->FreezeTask();
        if (m814[i + 6] != 0) {
            m814[i + 6]->fn_800D246C(0);
            m814[i + 6]->mRepeat = 1;
            m814[i + 6]->FreezeTask();
        }
    }
    m83C->fn_800D246C(0);
    m83C->mRepeat = 0;
    m83C->FreezeTask();
    m840->fn_800D246C(0);
    m840->mRepeat = 1;
    m840->FreezeTask();
    m838 = 0;
    for (int i = 0; i < 8; i++) {
        mB38[i].m00->fn_800D246C(0);
        mB38[i].m00->FreezeTask();
        mB38[i].m00->GetTask()->mLoop = 0;
        mB38[i].m04->fn_800D246C(0);
        mB38[i].m04->FreezeTask();
        mB38[i].m08->fn_800D246C(0);
        mB38[i].m08->FreezeTask();
        mB38[i].m08->GetTask()->mLoop = 0;
        mB38[i].m0C->fn_800D246C(0);
        mB38[i].m0C->FreezeTask();
        mB38[i].m10->fn_800D246C(0);
        mB38[i].m10->FreezeTask();
        mB38[i].m10->GetTask()->mLoop = 0;
        mB38[i].m14->fn_800D246C(0);
        mB38[i].m14->FreezeTask();
        mB38[i].m18->fn_800D246C(0);
        mB38[i].m18->FreezeTask();
        mB38[i].m18->GetTask()->mLoop = 0;
        mB38[i].m1C->fn_800D246C(0);
        mB38[i].m1C->FreezeTask();
    }
    m2654->fn_800D246C(0);
    m2654->FreezeTask();
    m2654->mRepeat = 0;
    m2644 = 0;
    m2648 = 0;
    m264C = 45;
    m2650 = 0;
    mD70->fn_800D246C(0);
    mD70->FreezeTask();
    mD70->mRepeat = 0;
    mD74->fn_800D246C(0);
    mD74->FreezeTask();
    mDB4->fn_800D246C(0);
    mDB4->mRepeat = 0;
    mDB8->fn_800D246C(0);
    mDB8->mRepeat = 0;
    mDB8->SetSpeed_unk(0.75f);
    mDB8->SetEnd_unk();
    mDB8->FreezeTask();
    mDBC->fn_800D246C(0);
    mDBC->mRepeat = 0;
    mDBC->SetSpeed_unk(0.75f);
    mDBC->SetEnd_unk();
    mDBC->FreezeTask();
    mDC0->fn_800D246C(0);
    mDC0->mRepeat = 0;
    mDC0->SetEnd_unk();
    mDC0->FreezeTask();
    fn_803DF5B4();
}

// inferred: the instances of mAB8/mAE0/m2610 (D2A_TaskInstanceBase<8, 2>) and mF14 (<64, 8>) are kept as
// atn::Task* in game/GameUI.h (a template type there renumbers the @N labels of the units that include it)
typedef atn::D2A_TaskInstanceBase<8, 2> GameUISmallInst_unk;
inline GameUISmallInst_unk* AsSmallInst_unk(atn::Task* task) {
    return static_cast<GameUISmallInst_unk*>(task);
}
inline atn::D2A_Task* AsD2A_unk(atn::Task* task) {
    return static_cast<atn::D2A_Task*>(task);
}
inline atn::D2A_TaskInstanceBase<64, 8>* AsWindow_unk(atn::Task* task) {
    return static_cast<atn::D2A_TaskInstanceBase<64, 8>*>(task);
}

// inferred: stops the gauges mA90/mAB8/mAE0 (inlined in fn_803D2194 and fn_803D83A8: as a separate inline
// level the unrolled loop gets the counter and pointer registers of the original; name invented)
inline void GameUIFreezeGauges_unk(GameUI* ui) {
    ui->mA8C = 0;
    for (int i = 0; i < 10; i++) {
        ui->mA90[i]->FreezeTask();
        if (ui->mAB8[i]->IsFlag_unk(4)) {
            AsSmallInst_unk(ui->mAB8[i])->Rewind_unk();
        }
        ui->mAB8[i]->FreezeTask();
        ui->mAE0[i]->FreezeTask();
    }
}

// inferred: hides and stops every part of the HUD created by fn_803D022C/fn_803D0B20 (called by
// game/GameTask)
void GameUI::fn_803D2194() {
    if (mDC8 != 0) {
        for (int i = 0; i < 16; i++) {
            for (int j = 0; j < 5; j++) {
                m5BC[i][j]->fn_800D246C(0);
                m5BC[i][j]->FreezeTask();
            }
        }
        for (int i = 0; i < 10; i++) {
            mA90[i]->fn_800D246C(0);
            mA90[i]->SetSpeed_unk(0.0f);
            mAB8[i]->fn_800D246C(0);
            AsSmallInst_unk(mAB8[i])->SetLoop_unk(0);
            AsSmallInst_unk(mAB8[i])->SetSpeed_unk(1.0f);
            mAE0[i]->fn_800D246C(0);
            AsSmallInst_unk(mAE0[i])->SetSpeed_unk(0.0f);
        }
        GameUIFreezeGauges_unk(this);
        for (int i = 0; i < 32; i++) {
            mF14[i]->fn_800D246C(0);
            AsWindow_unk(mF14[i])->SetLoop_unk(0);
            AsWindow_unk(mF14[i])->Rewind_unk();
            mF14[i]->FreezeTask();
        }
        for (int i = 0; i < 8; i++) {
            m10B4[i]->fn_800D246C(0);
            m10B4[i]->SetLoop_unk(0);
            m10B4[i]->Rewind_unk();
            m10B4[i]->FreezeTask();
        }
        m10F4->fn_800D246C(0);
        m10F4->mRepeat = 0;
        m10F4->Rewind_unk();
        m10F4->FreezeTask();
        m10F8->fn_800D246C(0);
        m10F8->mRepeat = 0;
        m10F8->Rewind_unk();
        m10F8->FreezeTask();
        m844->fn_800D246C(0);
        m844->mRepeat = 1;
        m844->FreezeTask();
        m870->fn_800D246C(0);
        m870->mRepeat = 0;
        m870->FreezeTask();
        m848[0]->fn_800D246C(0);
        static_cast<atn::D2A_Task*>(m848[0])->mRepeat = 0;
        m848[0]->FreezeTask();
        for (int i = 0; i < 4; i++) {
            m848[i + 1]->fn_800D246C(0);
            static_cast<GameUIInst_unk*>(m848[i + 1])->SetLoop_unk(0);
            m848[i + 1]->FreezeTask();
        }
        m874[0]->fn_800D246C(0);
        static_cast<atn::D2A_Task*>(m874[0])->mRepeat = 0;
        m874[0]->FreezeTask();
        for (int i = 0; i < 4; i++) {
            m874[i + 1]->fn_800D246C(0);
            static_cast<GameUIInst_unk*>(m874[i + 1])->SetLoop_unk(0);
            m874[i + 1]->FreezeTask();
        }
        mB08[0]->fn_800D246C(0);
        mB08[0]->FreezeTask();
        AsD2A_unk(mB08[0])->mRepeat = 0;
        mB08[1]->fn_800D246C(0);
        mB08[1]->FreezeTask();
        mB08[2]->fn_800D246C(0);
        mB08[2]->FreezeTask();
        AsD2A_unk(mB08[2])->mRepeat = 0;
        mB08[3]->fn_800D246C(0);
        mB08[3]->FreezeTask();
        mB08[4]->fn_800D246C(0);
        mB08[4]->FreezeTask();
        AsD2A_unk(mB08[4])->mRepeat = 0;
        mB08[5]->fn_800D246C(0);
        mB08[5]->FreezeTask();
        mB20[0]->fn_800D246C(0);
        mB20[0]->FreezeTask();
        AsD2A_unk(mB20[0])->mRepeat = 0;
        mB20[1]->fn_800D246C(0);
        mB20[1]->FreezeTask();
        AsD2A_unk(mB20[1])->mRepeat = 0;
        for (int i = 0; i < 4; i++) {
            mB20[i + 2]->fn_800D246C(0);
            mB20[i + 2]->FreezeTask();
            AsD2A_unk(mB20[i + 2])->mRepeat = 0;
        }
        m1104->fn_800D246C(0);
        m1104->FreezeTask();
        m1104->mRepeat = 0;
        m1104->SetEnd_unk();
        m1108->fn_800D246C(0);
        m1108->FreezeTask();
        m1108->mRepeat = 0;
        m1108->SetEnd_unk();
        m1110->fn_800D246C(0);
        m1110->FreezeTask();
        m1110->mRepeat = 0;
        m1110->SetEnd_unk();
        m1114->fn_800D246C(0);
        m1114->FreezeTask();
        m1114->mRepeat = 0;
        m1114->SetEnd_unk();
        m1140->fn_800D246C(0);
        m1140->FreezeTask();
        m1140->mRepeat = 0;
        m1144->fn_800D246C(0);
        m1144->FreezeTask();
        m1148->fn_800D246C(0);
        m1148->FreezeTask();
        m1148->mRepeat = 0;
        m2544->fn_800D246C(0);
        m2544->FreezeTask();
        m2544->mRepeat = 0;
        m2548->fn_800D246C(0);
        m2548->FreezeTask();
        m254C->fn_800D246C(0);
        m254C->FreezeTask();
        m254C->mRepeat = 0;
        m254C->SetEnd_unk();
        for (int i = 0; i < 3; i++) {
            if (m2550[i] != 0) {
                m2550[i]->fn_800D246C(0);
                m2550[i]->mRepeat = 0;
                m2550[i]->SetEnd_unk();
                m2550[i]->FreezeTask();
            }
        }
        if (m2564 != 0) {
            m2564->fn_800D246C(0);
            m2564->mRepeat = 0;
            m2564->SetEnd_unk();
            m2564->FreezeTask();
        }
        for (int i = 0; i < 4; i++) {
            if (m2610[i] != 0) {
                m2610[i]->fn_800D246C(0);
                AsSmallInst_unk(m2610[i])->SetLoop_unk(1);
                AsSmallInst_unk(m2610[i])->Rewind_unk();
                m2610[i]->FreezeTask();
            }
        }
        if (m2628 != 0) {
            m2628->fn_800D246C(0);
            m2628->mRepeat = 0;
            m2628->Rewind_unk();
            m2628->SetSpeed_unk(-1.0f);
            m2628->FreezeTask();
        }
        if (mDC4 != 0) {
            mDC4->fn_800D246C(0);
            mDC4->mRepeat = 0;
            mDC4->SetEnd_unk();
            mDC4->FreezeTask();
        }
    }
}

// ---- objects read by GameUI::fn_803D2A6C (views; names invented) ----
extern "C" unsigned int fn_80372574(const void* array); // inferred: size of a fixed array (count at +0, weak copy of game/GameTask.cpp)

// inferred: layout parameters of a d2anime task by name (declared inline in atn/D2A_Task.h)
inline void* atn::D2A_Task::GetTrack_unk(const char* name) {
    return mData.m10.fn_801FEB9C(name);
}
inline void atn::D2A_Task::SetLayoutValue_unk(const char* name, float value) {
    mData.m10.fn_801FECE0(fn_800DC6B4(name), value);
}
inline void atn::D2A_Task::SetLayoutValue_unk(const char* name, int index, float value) {
    mData.m10.fn_801FED24(fn_800DC6B4(name), index, value);
}
inline void atn::D2A_Task::SetLayoutText_unk(const char* name, const wchar_t* text) {
    mData.m10.fn_801FEE08(fn_800DC6B4(name), text);
}

// inferred: keys of a layout track (8-byte entries after a header word); weak copy 0x803D7270

// inferred: the render settings (lbl_8087EFA8): the HUD sets the damage effect (scene colour) while the player is
// in danger (atn::RenderConfig::SetDamage_unk, weak copies in game/GameTask.cpp)
extern "C" atn::RenderConfig* fn_802F0990();                // inferred: returns lbl_8087EFA8

// inferred: weak getters of the field and its camera that this unit emits (0x803D6E24, 0x803D6EEC, 0x803D6F70,
// 0x803D7044, 0x803D7058)
inline int GameTask::GetState_unk() const {
    return m54E4;
}
inline GameTaskTable_unk* GameTask::GetRoute_unk() {
    return &m550C;
}
inline bool GameTaskTable_unk::HasState_unk() const {
    return mState != 0;
}
inline atn::Camera* GameCamera::GetCamera_unk() {
    return &mCamera;
}
inline int GameCamera::GetMode_unk() const {
    return m7FC;
}
extern "C" GameTask* fn_80121F00();                               // inferred: returns lbl_8087F430

extern "C" MP::Manager2* fn_800F7F90();                                 // inferred: returns lbl_8087F610

// inferred: weak copy 0x803D6F60
inline GameConfigUI_unk* GameConfig_unk::GetFlags_unk() {
    return &mUI;
}
extern "C" GameConfig_unk* fn_800F52F8();        // inferred: returns lbl_8087F0A8
inline SetConfig* GetSetConfig_unk() {
    return SetConfig::sInstance;
}
struct Pad_unk;
extern "C" Pad_unk* lbl_8087EF70; // inferred: pad
inline void* GetPad_unk() {
    return lbl_8087EF70;
}
extern "C" int fn_800A58D0(void* pad, int port); // inferred: second stick available

// inferred: other managers
extern "C" Event::Manager* fn_8000DB1C();                   // inferred: returns lbl_8087F540
extern "C" CharaManager<PlayerTask>* fn_8000D9E8();         // inferred: returns lbl_8087F8A0
extern "C" CharaTask* fn_8000DCF4(CharaManager<PlayerTask>* mgr); // inferred: the leader
extern "C" CharaTask* fn_802A36B0(CharaManager<PlayerTask>* mgr); // inferred: first character
extern "C" CharaTask* fn_802A4094(CharaTask* chara);        // inferred: next character (+0x14AC)
extern "C" int fn_8000D9F8(CharaTask* chara);               // inferred: character id (+0x50)
extern "C" EnemyManager* fn_801A03E0();                     // inferred: EnemyManager::sInstance
extern "C" CharaTask* fn_801A03EC(CharaTask* chara);        // inferred: next enemy (+0x14AC)
extern "C" float fn_801A03E8(const atn::Vector3& a, const atn::Vector3& b); // inferred: dot product
extern "C" FriendManager* fn_80323C2C();                    // inferred: FriendManager::sInstance
extern "C" int fn_80267B20(CharaTask* chara);               // inferred: returns m55C
extern "C" int fn_80267B28(CharaTask* chara);               // inferred: returns m560
#include "chr/ControlWallUp.h"
// inferred: control of the leader (chara + 0xF80; the aim of the bow is chr::ControlWallUp)
extern "C" chr::ControlBase* fn_80318F90(CharaTask* chara);
extern "C" float fn_800F8524(const float* a, const float* b, float t); // inferred: lerp of two floats
// inferred: ends of the lerp of the aim step (fn_800F8524; .sdata of this unit, values of the original)
extern "C" float lbl_8087DEE8 = -0.25f;
extern "C" float lbl_8087DEEC = -1.0f;
extern "C" float fn_802A7964(float rad);  // inferred: to degrees
extern "C" float fn_802A7910(float deg);  // inferred: wraps an angle
extern "C" BattleTask* lbl_8087F048;
inline BattleTask* fn_8013A194() {
    return lbl_8087F048;
}
// inferred: names of the places (db/MapLink_unk.cpp)
extern "C" const wchar_t* fn_802168BC(int place);
extern "C" int fn_80216908(int place);
namespace atn {
class Font_unk;
}
extern "C" atn::Font_unk* lbl_8087EEC8; // inferred: font
inline atn::Font_unk* GetFont_unk() {
    return lbl_8087EEC8;
}
extern "C" float fn_8006EF48(void* font, float size, const wchar_t* text, int a, int b, float space); // inferred: width
extern "C" wchar_t* wcscpy(wchar_t* dst, const wchar_t* src);
extern "C" double sin(double x);
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" int fn_803CE854(int frames); // inferred: minutes of a time
extern "C" int fn_803CE8A8(int frames); // inferred: seconds of a time
inline TacView* GetTacView_unk() { // inferred: weak copy 0x803D7184
    return lbl_8087F9F8;
}
inline TextTable_unk* GetMsgTable_unk() { // inferred: weak copy 0x803D70A0
    return lbl_8087F1E4;
}
inline void* GetGraphics_unk() { // inferred: weak copy 0x803D71C4
    return lbl_8087EEE0;
}
inline float SinF_unk(float x) { // inferred: weak copy 0x803D6E7C
    return sin(x);
}
// inferred: candidate target of the aimed bow (16 bytes); names invented
struct GameUITarget_unk {
    GameUITarget_unk() : mChara(0) {}
    GameUITarget_unk(const atn::Vector3& pos, CharaTask* chara) : mPos(pos), mChara(chara) {}
    atn::Vector3 mPos;
    CharaTask* mChara;
};
// inferred: returns the target by value (weak copy 0x803D71DC; name invented)
// inferred: a template: its copy (0x803D71DC) goes with the ones of the class templates
template <class C>
inline GameUITarget_unk MakeTarget_unk(atn::Vector3 pos, C* chara) {
    return GameUITarget_unk(pos, chara);
}

// inferred: dead function (the linker drops it): the string of vector<GameUIListEntry_unk>::__allocate (0x8078C5FC) is between
// the ones of std::wstring and std::vector<std::wstring> (they go in the reverse order of the instantiation)
struct ListAlloc_unk : public std::vector<GameUIListEntry_unk> {
    static GameUIListEntry_unk* New_unk(unsigned int n) { return __allocate(n); }
};
void* GameUI_NewList_unk(unsigned int n) {
    return ListAlloc_unk::New_unk(n);
}

// inferred: m814 is really four arrays of two - written from the asm; the original is over the inlining budget and calls every inline
// member out of line (the weak copies 0x803D2134-0x803D218C, 0x803D2A54/0x803D2A60 and
// 0x803D6DE4-0x803D7840 come from here)
void GameUI::fn_803D2A6C() {
    // inferred: stops (freezes) every part of the HUD; the ones that are paused are also rewound
    if (m50.m18->IsFrozen_unk()) {
        m50.m18->Rewind_unk();
    }
    if (m50.m1C != 0 && m50.m1C->IsFrozen_unk()) {
        m50.m1C->Rewind_unk();
    }
    if (m50.m20->IsFrozen_unk()) {
        m50.m20->Rewind_unk();
    }
    m50.m0C->FreezeTask();
    m50.m10->FreezeTask();
    if (m50.m14 != 0) {
        m50.m14->FreezeTask();
    }
    m50.m18->FreezeTask();
    if (m50.m1C != 0) {
        m50.m1C->FreezeTask();
    }
    m50.m20->FreezeTask();
    m50.m24->FreezeTask();
    m50.m28->FreezeTask();
    m50.m2C->FreezeTask();
    for (int i = 0; i < 6; i++) {
        if (mB0[i].m18->IsFrozen_unk()) {
            mB0[i].m18->Rewind_unk();
        }
        if (mB0[i].m1C != 0 && mB0[i].m1C->IsFrozen_unk()) {
            mB0[i].m1C->Rewind_unk();
        }
        if (mB0[i].m20->IsFrozen_unk()) {
            mB0[i].m20->Rewind_unk();
        }
        mB0[i].m0C->FreezeTask();
        mB0[i].m10->FreezeTask();
        if (mB0[i].m14 != 0) {
            mB0[i].m14->FreezeTask();
        }
        mB0[i].m18->FreezeTask();
        if (mB0[i].m1C != 0) {
            mB0[i].m1C->FreezeTask();
        }
        mB0[i].m20->FreezeTask();
        mB0[i].m2C->FreezeTask();
        for (int j = 0; j < 5; j++) {
            m318[(int)i].mInst[j]->FreezeTask();
        }
    }
    for (int i = 0; i < 8; i++) {
        m574[i]->FreezeTask();
        m594[i]->FreezeTask();
    }
    m5B8->FreezeTask();
    m3D8->FreezeTask();
    for (int i = 0; i < 4; i++) {
        m3DC[i]->FreezeTask();
    }
    for (int i = 0; i < 6; i++) {
        if (m6FC[i]->IsFrozen_unk()) {
            m6FC[i]->Rewind_unk();
        }
        m6FC[i]->FreezeTask();
    }
    m714[0]->FreezeTask();
    m71C[0]->FreezeTask();
    m714[1]->FreezeTask();
    m71C[1]->FreezeTask();
    m72C->FreezeTask();
    m730->FreezeTask();
    for (int i = 0; i < 12; i++) {
        if (m8A0[i]->IsFrozen_unk()) {
            m8A0[i]->Rewind_unk();
        }
        m8A0[i]->FreezeTask();
    }
    mA84->FreezeTask();
    mA88->FreezeTask();
    m73C->FreezeTask();
    m740->FreezeTask();
    m744->FreezeTask();
    m7B8->FreezeTask();
    m7BC->FreezeTask();
    for (int i = 0; i < 2; i++) {
        m814[i]->FreezeTask();
        m814[i + 2]->FreezeTask();
        m814[i + 4]->FreezeTask();
        if (m814[i + 6] != 0) {
            m814[i + 6]->FreezeTask();
        }
    }
    m83C->FreezeTask();
    if (m840->IsFrozen_unk()) {
        m840->Rewind_unk();
    }
    m840->FreezeTask();
    ((GameUICounter_unk*)&m85C)->fn_803CF734();
    if (m844 != 0) {
        m844->FreezeTask();
    }
    if (m870 != 0) {
        if (m870->IsFrozen_unk()) {
            m870->Rewind_unk();
        }
        m870->FreezeTask();
    }
    if (m848[0] != 0) {
        if (static_cast<atn::D2A_Task*>(m848[0])->IsFrozen_unk()) {
            static_cast<atn::D2A_Task*>(m848[0])->Rewind_unk();
        }
        m848[0]->FreezeTask();
        for (int i = 0; i < 4; i++) {
            static_cast<GameUIInst_unk*>(m848[i + 1])->Rewind_unk();
            m848[i + 1]->FreezeTask();
        }
        m874[0]->FreezeTask();
        for (int i = 0; i < 4; i++) {
            static_cast<GameUIInst_unk*>(m874[i + 1])->Rewind_unk();
            m874[i + 1]->FreezeTask();
        }
    }
    for (int i = 0; i < 8; i++) {
        mB38[i].m00->FreezeTask();
        mB38[i].m04->FreezeTask();
        mB38[i].m08->FreezeTask();
        mB38[i].m0C->FreezeTask();
        mB38[i].m10->FreezeTask();
        mB38[i].m14->FreezeTask();
        mB38[i].m18->FreezeTask();
        mB38[i].m1C->FreezeTask();
    }
    m2654->FreezeTask();
    mD70->FreezeTask();
    mD74->FreezeTask();
    mDB4->FreezeTask();
    mDB8->FreezeTask();
    mDBC->FreezeTask();
    mDC0->FreezeTask();
    if (IsNoMenu_unk() && (fn_800F7F90() == 0 || fn_800F7F90()->IsWaiting_unk())) {
        bool resultShown = fn_80121F00()->GetState_unk() == 8 && fn_8000DB1C() != 0 &&
                                   fn_8000DB1C()->fn_80481654() != 0
                               ? true
                               : false;
        bool eventShown = false;
        if (fn_80121F00()->GetState_unk() == 8 && (fn_8000DB1C() == 0 || fn_8000DB1C()->fn_80481654() == 0)) {
            eventShown = true;
        }
        // inferred: declared before their use (the order gives f26 and f28 of the original at 0x803D5B58-0x803D5F40)
        float limit;
        float enemyDist;
        float playerDist;
        bool changed2;
        CharaTask* leader = ((PlayerManager*)fn_8000D9E8())->GetHead_unk();
        GameCamera* input = fn_80121F00()->fn_80122550();
        if (resultShown) {
            fn_803E4100();
            for (unsigned int i = 0; i < m8D0.size(); i++) {
                m8A0[i]->MeltTask();
                m8A0[i]->SetValue1_unk("base_point", 0, m8D0[i].mScreen.x);
                m8A0[i]->SetValue1_unk("base_point", 1, m8D0[i].mScreen.y);
                m8A0[i]->SetValue1_unk("base_scale", 2, 0.01f * m8D0[i].mSize.x);
                m8A0[i]->SetValue1_unk("base_scale", 3, 0.01f * m8D0[i].mSize.y);
            }
            ((GameUICounter_unk*)&m8D0)->fn_803CF734();
        } else if (eventShown || fn_80121F00()->GetState_unk() == 0) {
            // inferred: scene colour while the leader is weak
            if (fn_80121F00()->fn_80370174(0x2B) == 1) {
                DamageEffectParam_unk fog;
                fog.mEnabled = 1;
                fog.mAngle = 1.0f;
                fog.mColor.Set_unk(0.2f, 0.13f, 0.08f, 1.0f);
                fog.mZoom = -0.2f;
                fog.mScale = 0.0f;
                fn_802F0990()->SetDamage_unk(fog);
            } else if (!fn_80121F00()->GetFlag1_unk()) {
                float rate = leader->GetStatus_unk()->m04 / (float)leader->GetStatus_unk()->mParamB.m84;
                if (fn_80267B20(leader) == 6 && fn_80267B28(leader) == 0x1C) {
                    rate = 0.0f;
                }
                float step = fn_800F8524(&lbl_8087DEE8, &lbl_8087DEEC, 0.5f * (rate * rate + rate)) - m4C;
                if (step > 0.0f) {
                    step = step < 0.05f * (fn_802F0990())->fn_802F0988() ? step : 0.05f * (fn_802F0990())->fn_802F0988();
                    m4C += step;
                } else if (step < 0.0f) {
                    step = step > -0.04f * (fn_802F0990())->fn_802F0988() ? step : -0.04f * (fn_802F0990())->fn_802F0988();
                    m4C += step;
                }
                m4C = 1.0f < (-1.0f > m4C ? -1.0f : m4C) ? 1.0f : (-1.0f > m4C ? -1.0f : m4C);
                DamageEffectParam_unk fog = *fn_802F0990()->GetDamage_unk();
                fog.mEnabled = !(m4C < -0.8f);
                m48 += (fn_802F0990())->fn_802F0988();
                if (m48 >= 60.0f) {
                    m48 -= 60.0f;
                }
                float wave = SinF_unk(6.2831855f * (m48 / 60.0f));
                fog.mAngle = atn::DegToRad_unk(0.05f * wave + 1.6f);
                fog.mColor.Set_unk(0.0f, 0.3f, 0.3f, 1.0f);
                fog.mZoom = 0.05f * wave + m4C;
                fog.mScale = 0.0f;
                fn_802F0990()->SetDamage_unk(fog);
            }

            // inferred: characters near the leader (the nearest one gets the stick arrow)
            float nearest = 1e16f;
            unsigned int nearestIndex = 0;
            if (leader->fn_80179FA8()) {
                for (CharaTask* c = (fn_801A03E0())->fn_801A0408(); c != 0; c = fn_801A03EC(c)) {
                    if (m85C.full()) {
                        break;
                    }
                    if (!c->GetStatus_unk()->fn_80139F4C() && c->CanAct_unk() && !c->GetFlag54C13_unk() &&
                        c->GetFlag26_unk() && c->fn_8013A158()) {
                        atn::Vector3 pos(*leader->fn_8013C38C());
                        pos.y += leader->fn_8013C42C();
                        atn::SimpleVector<CharaTask::Item14_unk>* spheres = c->GetSpheres_unk();
                        float best = 1e16f;
                        int bestSphere = -1;
                        for (unsigned int j = 0; j < spheres->size(); j++) {
                            atn::Vector3 d = (*spheres)[j].m04.mCenter - pos;
                            float dy = 0.0f > atn::Abs_unk(d.y) - 60.0f ? 0.0f : atn::Abs_unk(d.y) - 60.0f;
                            float dist = atn::Vector3(d.x, dy, d.z).Length_unk();
                            dist -= (*spheres)[j].m04.mRadius;
                            if (d.LengthSqXZ_unk() > 0.001f) {
                                atn::Vector3 dir(d.x, 0.0f, d.z);
                                dir.Normalize_unk();
                                dist += 6.0f * (1.0f - fn_801A03E8(dir, leader->fn_8014052C()));
                            }
                            if (dist < 60.0f) {
                                if (nearest > dist) {
                                    nearest = dist;
                                    nearestIndex = m85C.size();
                                }
                                if (c == m764.m0C) {
                                    nearest = 0.0f;
                                    nearestIndex = m85C.size();
                                }
                                if (dist < best) {
                                    best = dist;
                                    bestSphere = j;
                                }
                            }
                        }
                        if (bestSphere >= 0) {
                            m85C.PushBack_unk(c);
                        }
                    }
                }
            }
            if (!m85C.empty()) {
                switch (m764.m00) {
                case 1:
                    m764.m00 = 14;
                case 10:
                    if (m870 != 0) {
                        m870->MeltTask();
                        atn::Vector3 dir = *m85C[nearestIndex]->fn_8013C38C() - *leader->fn_8013C38C();
                        dir.Normalize_unk();
                        dir.fn_80139F60();
                        float rot = fn_80121F00()->fn_80122550()->GetCamera_unk()->GetRot_unk()->y - dir.y;
                        rot = fn_802A7910(fn_802A7964(rot));
                        float cur = ((atn::D2A_Anim_unk<1>*)m870->GetTrack_unk("stickRot"))->GetValue_unk(0, 0);
                        rot = fn_800F8524(&cur, &rot, 0.25f);
                        m870->SetLayoutValue_unk("stickRot", rot);
                    }
                    break;
                }
            }

            // inferred: action buttons
            bool changed = false;
            if (m764.m00 != m748.m00) {
                changed = true;
                memcpy(&m780, &m748, sizeof(GameUIElem1C_unk));
                if (m764.m00 == 6 && m764.m04 == 2) {
                    mSeMask |= 0x20;
                }
            }
            if (m764.m00 >= 0 && m764.m04 != 12 && m764.m04 != 13) {
                fn_803E3468(m73C, m744, &m764, 0);
            }
            if (m780.m00 >= 0 && m780.m04 != 12 && m780.m04 != 13) {
                fn_803E3468(m740, 0, &m780, 0);
            }
            if (changed) {
                m73C->Rewind_unk();
                m740->Rewind_unk();
                if (m814[m764.m18]->IsEnd_unk()) {
                    m814[m764.m18]->Rewind_unk();
                }
            }
            changed2 = false;
            if (m7C0.m00 != m7F8.m00) {
                changed2 = true;
                memcpy(&m7DC, &m7F8, sizeof(GameUIElem1C_unk));
            }
            bool locked = false;
            if (m7C0.m00 >= 0) {
                fn_803E3468(m7B8, 0, &m7C0, 0);
                if (fn_800F52F8()->GetFlags_unk()->mShowActionIcon != 0 && m7C0.m00 == 0x11) {
                    locked = true;
                    if (m83C->IsEnd_unk()) {
                        m840->MeltTask();
                    } else {
                        if (m83C->GetFrame_unk() <= 0.0f) {
                            m83C->SetFrame_unk(1.0f);
                            if (fn_80121F00() != 0 && fn_80121F00()->fn_8013C504() != 0 &&
                                (fn_80121F00()->fn_8013C504())->fn_80244CA0() &&
                                fn_80121F00()->fn_8013C504()->fn_803CC900() > 0) {
                                mSeMask |= 0x10;
                                mSeState = 1;
                            }
                        }
                        m83C->MeltTask();
                    }
                }
            }
            if (!locked) {
                if (--m838 < 0) {
                    m838 = 0;
                    m83C->Rewind_unk();
                }
            } else {
                m838 = 90;
            }
            if (m7DC.m00 >= 0) {
                fn_803E3468(m7BC, 0, &m7DC, 0);
            }
            if (changed2) {
                m7B8->Rewind_unk();
                m7BC->Rewind_unk();
            }

            if (input->GetMode_unk() != 6 && input->GetMode_unk() != 5) {
                // inferred: marker over the target of the action
                if (m764.m00 == 10 && m844 != 0 && m764.m0C != 0) {
                    m844->MeltTask();
                    MtxPtr mtx = m764.m0C->GetModel_unk()->GetNodeMtx_unk("head");
                    atn::Vector3 pos(mtx != 0 ? ((atn::Matrix3x4*)mtx)->GetTrans_unk()
                                              : (m764.m0C->GetColli_unk())->fn_80315644()->mEnd);
                    pos.y += 2.0f;
                    atn::Vector3 screen = fn_8008B964()->GetScreenPosition(pos);
                    if (screen.z >= 0.0f && screen.z <= 1.0f) {
                        static_cast<atn::D2A_Task*>(m848[0])->MeltTask();
                        if (static_cast<atn::D2A_Task*>(m848[0])->IsEnd_unk()) {
                            static_cast<atn::D2A_Task*>(m848[0])->SetFrame_unk(5.0f);
                        }
                        static_cast<atn::D2A_Task*>(m848[0])->SetLayoutValue_unk("base_point", 0, screen.x);
                        static_cast<atn::D2A_Task*>(m848[0])->SetLayoutValue_unk("base_point", 1, screen.y);
                    }
                }
                // inferred: markers over the other characters near the leader
                if (leader->fn_8013C3A8() && leader->fn_8038B648() == 0 && !leader->fn_80139ED0() &&
                    leader->fn_8013C458() != 0 && !leader->fn_8013C458()->fn_8013C43C() &&
                    fn_80121F00()->fn_803761A4()) {
                    for (unsigned int i = 0; i < m85C.size(); i++) {
                        if (m85C[i] != m764.m0C) {
                            MtxPtr mtx = m85C[i]->GetModel_unk()->GetNodeMtx_unk("head");
                            atn::Vector3 pos(mtx != 0 ? ((atn::Matrix3x4*)mtx)->GetTrans_unk()
                                                      : (m85C[i]->GetColli_unk())->fn_80315644()->mEnd);
                            pos.y += 2.0f;
                            atn::Vector3 screen = fn_8008B964()->GetScreenPosition(pos);
                            if (screen.z >= 0.0f && screen.z <= 1.0f) {
                                static_cast<GameUIInst_unk*>(m848[i + 1])->MeltTask();
                                static_cast<GameUIInst_unk*>(m848[i + 1])->SetValue1_unk("base_point", 0, screen.x);
                                static_cast<GameUIInst_unk*>(m848[i + 1])->SetValue1_unk("base_point", 1, screen.y);
                            }
                        }
                    }
                }
                // inferred: targets of the bow while aiming
                if (fn_80267B20(leader) == 6 && fn_80267B28(leader) == 0xF) {
                    chr::ControlWallUp* aim = static_cast<chr::ControlWallUp*>(fn_80318F90(leader));
                    aim->SetTarget_unk(0);
                    atn::Vector3 base(leader->GetF60_unk()[1]);
                    FixedArray_unk<GameUITarget_unk, 5> targets;
                    for (CharaTask* c = (fn_801A03E0())->fn_801A0408(); c != 0; c = fn_801A03EC(c)) {
                        if (c->CanAct_unk()) {
                            atn::Vector3 pos;
                            if (c->vfB0(&pos)) {
                                targets.PushBack_unk(MakeTarget_unk(pos, c));
                            }
                            if (targets.full()) {
                                break;
                            }
                        }
                    }
                    float best = 900.0f;
                    int bestIndex = -1;
                    for (unsigned int i = 0; i < targets.size(); i++) {
                        atn::Vector3 pos(targets[i].mPos);
                        float d = (base - pos).LengthSqXZ_unk();
                        float dy = base.y - pos.y;
                        if (dy > -40.0f && dy < 80.0f && d < best) {
                            bestIndex = i;
                            best = d;
                        }
                    }
                    if (bestIndex >= 0) {
                        static_cast<atn::D2A_Task*>(m874[0])->MeltTask();
                        atn::Vector3 screen = fn_8008B964()->GetScreenPosition(targets[bestIndex].mPos);
                        static_cast<atn::D2A_Task*>(m874[0])->SetLayoutValue_unk("base_point", 0, screen.x);
                        static_cast<atn::D2A_Task*>(m874[0])->SetLayoutValue_unk("base_point", 1, screen.y);
                        aim->SetTarget_unk(targets[bestIndex].mChara);
                    }
                    int count = 0;
                    for (unsigned int i = 0; i < targets.size(); i++) {
                        if (bestIndex != i) {
                            static_cast<GameUIInst_unk*>(m874[count + 1])->MeltTask();
                            atn::Vector3 screen = fn_8008B964()->GetScreenPosition(targets[i].mPos);
                            static_cast<GameUIInst_unk*>(m874[count + 1])->SetValue1_unk("base_point", 0, screen.x);
                            static_cast<GameUIInst_unk*>(m874[count + 1])->SetValue1_unk("base_point", 1, screen.y);
                            count++;
                        }
                        if (count >= 4) {
                            break;
                        }
                    }
                }
            }
            fn_803E0E10(leader, &m50, -1);

            // inferred: button prompts
            if (m728 != 0) {
                void* pad = (fn_800F52F8())->fn_801231B0();
                int type = GetSetConfig_unk()->GetShakeType_unk();
                if (m724 == 0) {
                    m714[0]->SetEnd_unk();
                    m71C[0]->Rewind_unk();
                    m714[1]->SetEnd_unk();
                    m71C[1]->Rewind_unk();
                    m714[type]->Rewind_unk();
                    fn_800C31F4(lbl_80750618[0], 0, -1, 1.0f);
                }
                if (!m714[type]->IsEnd_unk()) {
                    m714[type]->MeltTask();
                } else {
                    m71C[type]->MeltTask();
                }
                m724++;
            } else {
                m724 = 0;
            }
            m728 = 0;
            if (m738 != 0) {
                ButtonUv_unk uv(0.0f, 0.0f, 0.0f, 0.0f);
                uv = fn_800F52F8()->fn_80116BAC()->fn_80124C6C(0);
                m72C->SetParam2_unk("btnUv", uv);
                m72C->SetParam2_unk("btnUvMask", uv);
                m730->SetParam2_unk("btnUv", uv);
                m730->SetParam2_unk("btnUvMask", uv);
                if (m734 == 0) {
                    m730->Rewind_unk();
                    m72C->Rewind_unk();
                    fn_800C31F4(lbl_80750618[0], 0, -1, 1.0f);
                }
                if (m72C->GetFrame_unk() < 5.0f) {
                    m72C->MeltTask();
                } else {
                    m730->MeltTask();
                }
                m734++;
            } else {
                m734 = 0;
            }
            m738 = 0;

            // inferred: gauge over the leader
            atn::Vector3 head;
            atn::Vector3 headScreen;
            CharaTask* player = ((PlayerManager*)fn_8000D9E8())->GetHead_unk();
            MtxPtr mtx = player->GetModel_unk()->GetNodeMtx_unk("head");
            head = mtx != 0 ? ((atn::Matrix3x4*)mtx)->GetTrans_unk() : (player->GetColli_unk())->fn_80315644()->mEnd;
            head.y += 5.0f;
            headScreen = fn_8008B964()->GetScreenPosition(head);
            if ((!player->GetStatus_unk()->fn_80139F4C() || player->CanAct_unk()) && player->HasPart648_unk() &&
                GetSetConfig_unk()->GetPlayerHpBarShow_unk() != 0) {
                m5B8->MeltTask();
                m5B8->SetLayoutValue_unk("base_point", 0, headScreen.x);
                m5B8->SetLayoutValue_unk("base_point", 1, headScreen.y);
                m5B8->SetLayoutValue_unk("hpRate", player->GetStatus_unk()->m04 /
                                                       (float)player->GetStatus_unk()->mParamB.m84);
                m5B8->SetLayoutValue_unk("hpColR", 130.0f);
                m5B8->SetLayoutValue_unk("hpColG", 208.0f);
                m5B8->SetLayoutValue_unk("hpColB", 80.0f);
                unsigned int heal = player->fn_801799BC();
                if ((heal & 1) == 1 || (heal & 4) == 4 || (heal & 8) == 8) {
                    m5B8->SetLayoutValue_unk("heal", 1.0f);
                } else {
                    m5B8->Rewind_unk();
                    m5B8->SetLayoutValue_unk("heal", 0.0f);
                }
            }

            // inferred: windows of the party
            if (input->GetMode_unk() != 6 || fn_800F7F90() != 0) {
                if (fn_80121F00() != 0 && !fn_80121F00()->GetRoute_unk()->HasState_unk()) {
                    fn_803DF648(1);
                }
                for (unsigned int i = 0; i < m2F0.size(); i++) {
                    GameUIElem60_unk* e = m2F0[i];
                    CharaTask* c = (CharaTask*)e->m08;
                    fn_803E0E10(c, m2F0[i], i);
                    if (fn_800F7F90() != 0 &&
                        (fn_800F7F90()->GetM50C_unk() != 0 || !fn_800F7F90()->IsState30_unk())) {
                        if (m318[(int)i].m1C >= 0) {
                            m318[(int)i].mInst[m318[(int)i].m1C]->SetEnd_unk();
                            m318[(int)i].m1C = -1;
                        }
                    } else {
                        if (c->GetStatus_unk()->fn_80139F4C() && m318[(int)i].m1C >= 0) {
                            if (!m318[(int)i].mInst[1]->IsEnd_unk()) {
                                m318[(int)i].mInst[1]->SetEnd_unk();
                                m318[(int)i].m1C = -1;
                            }
                            if (!m318[(int)i].mInst[0]->IsEnd_unk()) {
                                m318[(int)i].mInst[0]->SetEnd_unk();
                                m318[(int)i].m1C = -1;
                            }
                        }
                        if (fn_800F52F8()->GetFlags_unk()->mShowPlayerUI != 0) {
                            int msg = m318[(int)i].m1C;
                            if (msg >= 0) {
                                GameUIInst_unk* inst = m318[(int)i].mInst[msg];
                                inst->MeltTask();
                                inst->SetValue0_unk("line", (float)(int)i);
                                if (msg == 0) {
                                    int time = (int)(c->GetFBC_unk() - c->GetFB8_unk());
                                    int sec = fn_803CE8A8(time);
                                    time = fn_803CE854(time);
                                    if (time < 0) {
                                        time = 0;
                                    }
                                    inst->SetNumber_unk("num", time, 0);
                                    inst->SetNumber_unk("num01", time, 0);
                                    inst->SetNumber_unk("num02", time, 0);
                                    float frame = inst->GetFrame_unk();
                                    float end = inst->GetEndFrame();
                                    if (c->GetFB8_unk() <= 0.0f && frame < end) {
                                        inst->SetEnd_unk();
                                    } else if (!(frame < 44.0f)) {
                                        inst->SetFrame_unk(75.0f - (float)sec);
                                    }
                                }
                                if (inst->IsEnd_unk()) {
                                    m318[(int)i].m1C = -1;
                                }
                            }
                            for (unsigned int j = 0; j < m30C.size(); j++) {
                                if (m30C[j].m04 == c) {
                                    int k = m30C[j].m00;
                                    m318[(int)i].m1C = k;
                                    m318[(int)i].mInst[k]->Rewind_unk();
                                    m318[(int)i].mInst[k]->SetText_unk("voiceMsg", GetMsgTable_unk()->GetPair_unk(k + 0xE3));
                                    if (k == 1) {
                                        mSeMask |= 0x40;
                                    }
                                }
                            }
                        } else {
                            m318[(int)i].m1C = -1;
                        }
                        if (e->m04 != 0) {
                            e->m00 = e->m00 + 1 < 20 ? e->m00 + 1 : 20;
                        } else {
                            int v = e->m00 - 1;
                            e->m00 = v > 0 ? v : 0;
                        }
                        if (e->m04 == 0 && e->m00 <= 0) {
                            e->m08 = 0;
                        }
                    }
                }
                m30C.clear();
            }

            // inferred: gauges of the bosses
            if (input->GetMode_unk() != 6) {
                int n = 0;
                for (CharaTask* c = (fn_801A03E0())->fn_801A0408(); c != 0; c = fn_801A03EC(c)) {
                    CharaStatus* st = c->GetStatus_unk();
                    float hp = st->m04;
                    float rate = hp / (float)st->mParamB.m84;
                    // inferred: never read (the original loads m88 and compares it with 0 without a branch, 0x803D46A8)
                    float mpRate = st->mParamB.m88 > 0 ? st->m08 / (float)st->mParamB.m88 : 0.0f;
                    if (c->GetFlag22_unk()) {
                        bool show = true;
                        if (c->IsFrozen_unk() || c->GetStatus_unk()->fn_80139F4C() || c->GetFlag54C13_unk() ||
                            c->fn_800F530C()->mC0 == 0) {
                            show = false;
                        }
                        if (!show && static_cast<BattleCharaTask*>(c)->GetM146C_unk() == 5 && fn_80121F00() != 0) {
                            if (c->GetCharaNo_unk() == 0x49A85 &&
                                (fn_80121F00()->fn_80370174(0x4BA) == 30 || fn_80121F00()->fn_80370174(0x4C2) == 14)) {
                                show = true;
                            }
                            if (fn_80121F00()->fn_80370174(0x4BA) == 31 || fn_80121F00()->fn_80370174(0x4C2) == 15) {
                                show = true;
                            }
                        }
                        if (fn_800F52F8()->GetFlags_unk()->mShowPlayerUI == 0) {
                            show = false;
                        }
                        if (show) {
                            if (n == 0) {
                                m3D8->MeltTask();
                                m3D8->SetLayoutText_unk("boss_name", (const wchar_t*)c->GetInfo_unk()->mShortName); // inferred: wide name
                                m3D8->SetLayoutValue_unk("frameOn", 1.0f);
                            }
                            if (n == 1) {
                                m3D8->SetLayoutValue_unk("frameOn", 0.0f);
                            }
                            m3DC[n]->MeltTask();
                            m3DC[n]->SetValue0_unk("hpRate", rate);
                            if (st->mParamB.m8C > 0.0f && rate < 1.0f) {
                                m3DC[n]->SetValue0_unk("heal", 1.0f);
                            } else {
                                m3DC[n]->SetValue0_unk("heal", 0.0f);
                            }
                            n++;
                        }
                    }
                }
            }

            // inferred: marks of the targets
            if (!m8D0.empty() && fn_8013A194() != 0) {
                fn_8013A194()->fn_8010D320(atn::Vector3(m8D0[0].mPos));
            }
            for (unsigned int i = 0; i < m8D0.size(); i++) {
                if (!(m8D0[i].mScreen.x < -200.0f || 1000.0f < m8D0[i].mScreen.x || m8D0[i].mScreen.y < -200.0f ||
                      1000.0f < m8D0[i].mScreen.y || m8D0[i].mScreen.z < 0.0f || 1.0f < m8D0[i].mScreen.z)) {
                    m8A0[i]->MeltTask();
                    m8A0[i]->SetValue1_unk("base_point", 0, m8D0[i].mScreen.x);
                    m8A0[i]->SetValue1_unk("base_point", 1, m8D0[i].mScreen.y);
                    m8A0[i]->SetValue1_unk("base_scale", 2, 0.01f * m8D0[i].mSize.x);
                    m8A0[i]->SetValue1_unk("base_scale", 3, 0.01f * m8D0[i].mSize.y);
                }
            }
            ((GameUICounter_unk*)&m8D0)->fn_803CF734();
            if (!mA84->IsEnd_unk()) {
                mA84->MeltTask();
            }
            if (!mA88->IsEnd_unk()) {
                atn::Vector3 a(m888);
                a = fn_8008B964()->GetScreenPosition(a);
                atn::Vector3 b(m894);
                b = fn_8008B964()->GetScreenPosition(b);
                atn::Vec2_unk center(0.5f * (a.x + b.x), 0.5f * (a.y + b.y));
                atn::Vec2_unk size(0.5f * atn::Abs_unk(a.x - b.x), 0.5f * atn::Abs_unk(a.y - b.y));
                size.x += 12.0f;
                size.y += 12.0f;
                mA88->MeltTask();
                mA88->SetLayoutValue_unk("base_point", 0, center.x);
                mA88->SetLayoutValue_unk("base_point", 1, center.y);
                mA88->SetLayoutValue_unk("base_scale", 2, 0.01f * size.x);
                mA88->SetLayoutValue_unk("base_scale", 3, 0.01f * size.y);
            }

            // inferred: button hint
            if (mD8C > 0 && mD84 == 0) {
                mD70->Rewind_unk();
                mD74->Rewind_unk();
                mD78 = 0;
                mD84 = 1;
                mD88 = mD8C;
            }
            if (mD84 != 0) {
                ButtonUv_unk uv(0.0f, 0.0f, 0.0f, 0.0f);
                int stick = fn_800A58D0(GetPad_unk(), 0);
                wchar_t text[0x20];
                memset(text, 0, sizeof(text));
                switch (mD88) {
                case 1:
                    wcscpy(text, GetMsgTable_unk()->GetPair_unk(0x1C3));
                    uv = fn_800F52F8()->fn_80116BAC()->fn_80124C6C(0);
                    break;
                case 2:
                    wcscpy(text, GetMsgTable_unk()->GetPair_unk(0x1C4));
                    uv = fn_800F52F8()->fn_80116BAC()->fn_80124C6C(8);
                    break;
                }
                mD70->SetLayoutText_unk("string0001(1)", text);
                mD70->SetLayoutText_unk("string0002(1)", text);
                mD74->SetLayoutText_unk("string0001(1)", text);
                mD74->SetLayoutText_unk("string0002(1)", text);
                mD70->SetParam2_unk("btnUv", uv);
                mD70->SetParam2_unk("btnUvMask", uv);
                mD74->SetParam2_unk("btnUv", uv);
                mD74->SetParam2_unk("btnUvMask", uv);
                if (mD74->GetFrame_unk() >= ((GameUIDuration_unk*)mD74)->fn_803CFC6C() - 1.0f) {
                    mD74->Rewind_unk();
                    mD78++;
                }
                if (mD78 < mD7C || mD80 != 0) {
                    if (mD70->GetFrame_unk() <= 7.0f) {
                        mD70->MeltTask();
                    }
                    if (mD70->GetFrame_unk() >= 7.0f) {
                        mD74->MeltTask();
                    }
                } else {
                    if (mD70->GetFrame_unk() <= 7.0f) {
                        mD70->SetFrame_unk(6.0f);
                    }
                    float last = ((GameUIDuration_unk*)mD70)->fn_803CFC6C();
                    if (mD70->GetFrame_unk() < last) {
                        mD70->MeltTask();
                    } else {
                        mD84 = 0;
                        mD88 = 0;
                        mD80 = 0;
                        mD78 = 0;
                        mD74->Rewind_unk();
                    }
                    mD8C = 0;
                }
            }

            // inferred: access points
            if (input->GetMode_unk() != 6 && input->GetMode_unk() != 5) {
                for (int i = 0; i < 8; i++) {
                    atn::D3AnimeInstance* open = 0;
                    atn::D3AnimeInstance* loop = 0;
                    if (i < (int)mC38.size()) {
                        GameUIMarker_unk* mk = &mC38[i];
                        float frame = 0.0f;
                        atn::Vector3 dir = *fn_80121F00()->fn_80122550()->GetCamera_unk()->GetPosition_unk() - mk->mPos;
                        float dist = dir.Length_unk();
                        dir.Normalize_unk();
                        if (dist < 7.0f) {
                            continue;
                        }
                        switch (mk->m00) {
                        case 5:
                            open = mB38[i].m00;
                            loop = mB38[i].m04;
                            frame = open->GetTask()->GetEndFrame();
                            break;
                        case 2:
                            open = mB38[i].m08;
                            loop = mB38[i].m0C;
                            frame = 5.0f;
                            break;
                        case 1:
                        case 3:
                            open = mB38[i].m18;
                            loop = mB38[i].m1C;
                            frame = 5.0f;
                            break;
                        case 4:
                            open = mB38[i].m10;
                            loop = mB38[i].m14;
                            frame = 5.0f;
                            break;
                        }
                        if (open != 0 && loop != 0) {
                            if (mk->m18 != 0) {
                                if (mk->m00 == 5) {
                                    loop->GetTask()->SetLoop_unk(0);
                                    float end = loop->GetTask()->GetEndFrame();
                                    if (loop->GetTask()->GetFrame_unk() < end) {
                                        loop->MeltTask();
                                    }
                                    open->GetTask()->Rewind_unk();
                                } else {
                                    if (open->GetTask()->GetFrame_unk() < frame) {
                                        open->GetTask()->SetFrame_unk(frame);
                                    }
                                    open->MeltTask();
                                    loop->GetTask()->Rewind_unk();
                                }
                            } else if (mk->m14 != 0) {
                                if (mk->m00 == 5) {
                                    loop->GetTask()->SetLoop_unk(0);
                                    float end = loop->GetTask()->GetEndFrame();
                                    if (loop->GetTask()->GetFrame_unk() < end) {
                                        loop->MeltTask();
                                    }
                                } else {
                                    float end = open->GetTask()->GetEndFrame();
                                    if (open->GetTask()->GetFrame_unk() < end) {
                                        open->MeltTask();
                                    }
                                    loop->GetTask()->Rewind_unk();
                                }
                            } else {
                                if (mk->m00 != 5 && open->GetTask()->GetFrame_unk() > frame) {
                                    open->GetTask()->Rewind_unk();
                                }
                                unsigned int active = mC38.size();
                                for (unsigned int j = 0; j < mC38.size(); j++) {
                                    if (mC38[j].m18 != 0) {
                                        active--;
                                    }
                                }
                                if (mk->m00 == 5 && mD6C > 0 && mD6C >= (int)active &&
                                    0.0f == open->GetTask()->GetFrame_unk()) {
                                    open->GetTask()->SetFrame_unk(frame);
                                }
                                if (open->GetTask()->GetFrame_unk() < frame) {
                                    if (m814[0]->IsEnd_unk() || m814[0]->IsFrozen_unk()) {
                                        open->MeltTask();
                                    }
                                } else if (open->GetTask()->GetFrame_unk() >= frame) {
                                    loop->GetTask()->SetLoop_unk(1);
                                    loop->MeltTask();
                                }
                            }
                        }
                        atn::Vector3 pos = mk->mPos + dir * 3.0f;
                        dir.y = 0.0f;
                        dir.Normalize_unk();
                        if (loop != 0) {
                            atn::Vector3 up = atn::Vector3(0.0f, 0.0f, 1.0f).Transform_unk(*loop->GetRotation_unk());
                            dir = up + dir;
                            dir.Normalize_unk();
                            dir = up + dir;
                            dir.Normalize_unk();
                        }
                        atn::Vector3 rot = dir.ToRotation_unk();
                        atn::Vector3 near(m2668, m2668, m2668);
                        atn::Vector3 far(m266C, m266C, m266C);
                        float t;
                        float range = m2670 > (m2674 < dist ? m2674 : dist) ? m2670 : (m2674 < dist ? m2674 : dist);
                        t = range / (m2674 - m2670);
                        atn::Vector3 scale(1.0f, 1.0f, 1.0f);
                        scale = atn::Lerp_unk<atn::Vector3>(far, near, t);
                        if (open != 0) {
                            open->SetPosition_unk(pos);
                            open->SetRotation_unk(atn::Matrix3x4::fn_8013A13C(rot.y));
                            open->SetScale_unk(scale);
                            open->GetTask()->SetValue1_unk("basePos", 0, 0.0f);
                            open->GetTask()->SetValue1_unk("basePos", 1, 0.0f);
                            open->GetTask()->SetValue1_unk("basePos", 4, range);
                            open->GetTask()->SetValue0_unk("moveU", rot.y / 1.5707964f);
                            open->GetTask()->SetValue0_unk("moveV", rot.y / 1.5707964f);
                        }
                        if (loop != 0) {
                            loop->SetPosition_unk(pos);
                            loop->SetRotation_unk(atn::Matrix3x4::fn_8013A13C(rot.y));
                            loop->SetScale_unk(scale);
                            loop->GetTask()->SetValue1_unk("basePos", 0, 0.0f);
                            loop->GetTask()->SetValue1_unk("basePos", 1, 0.0f);
                            loop->GetTask()->SetValue1_unk("basePos", 4, range);
                            loop->GetTask()->SetValue0_unk("moveU", rot.y / 1.5707964f);
                            loop->GetTask()->SetValue0_unk("moveV", rot.y / 1.5707964f);
                        }
                    } else {
                        mB38[i].m00->GetTask()->Rewind_unk();
                        mB38[i].m04->GetTask()->Rewind_unk();
                        mB38[i].m08->GetTask()->Rewind_unk();
                        mB38[i].m0C->GetTask()->Rewind_unk();
                        mB38[i].m18->GetTask()->Rewind_unk();
                        mB38[i].m1C->GetTask()->Rewind_unk();
                        mB38[i].m10->GetTask()->Rewind_unk();
                        mB38[i].m14->GetTask()->Rewind_unk();
                    }
                }
            }
            mD6C = mC38.size();
            for (unsigned int j = 0; j < mC38.size(); j++) {
                if (mC38[j].m18 != 0) {
                    mD6C--;
                }
            }

            // inferred: name of the place
            if (m2644 != 0) {
                m2654->MeltTask();
                if (m2650 > m264C) {
                    m2654->SetSpeed_unk(-1.0f);
                    if (m2654->GetFrame_unk() <= 0.0f) {
                        m2644 = 0;
                    }
                } else {
                    m2654->SetSpeed_unk(1.0f);
                    if (m2654->IsEnd_unk()) {
                        m2650++;
                    }
                }
                const wchar_t* name = fn_802168BC(m2648);
                int type = fn_80216908(m2648);
                if (name != 0) {
                    float width = fn_8006EF48(GetFont_unk(), 20.0f, name, 1, 1, 0.0f);
                    m2654->SetLayoutText_unk("mapName", name);
                    m2654->SetLayoutValue_unk("strLength", width);
                    m2654->SetLayoutValue_unk("type", (float)type);
                }
            }
        }
        // inferred: description of the selected skill or item
        if (eventShown || fn_80121F00()->GetState_unk() == 0 || fn_80121F00()->GetState_unk() == 7 ||
            fn_80121F00()->GetState_unk() == 9 || fn_80121F00()->GetState_unk() == 10 ||
            fn_80121F00()->GetState_unk() == 14) {
            if (mDC0 != 0 && !mDC0->IsEnd_unk()) {
                mDC0->MeltTask();
            }
            mDB4->MeltTask();
            if (mD90.m00 != 0) {
                std::vector<std::basic_string<wchar_t> > lines;
                const wchar_t* text = 0;
                wchar_t name[0x100];
                memset(name, 0, sizeof(name));
                switch (mD90.m04) {
                case 0:
                    text = mD90.m08.data();
                    break;
                case 1:
                    if (mDA4 != 0 && mDA8 != 0) {
                        wchar_t head[0x100];
                        fn_800DD3FC(head, L"[%s]\0", mDA4->m08);
                        lines.push_back(std::basic_string<wchar_t>(head));
                        text = mDA8->m0C;
                    }
                    break;
                case 2:
                    if (mDAC != 0) {
                        if (!mDAC->vfB8(name)) {
                            fn_800DD3FC(name, L"??????\0");
                        }
                        text = name;
                    }
                    break;
                }
                if (text != 0) {
                    fn_800E0000(&lines, text, 100000.0f, 16.0f, 0.0f, 1, 1, 0);
                    while (lines.size() < 3) {
                        lines.push_back(std::basic_string<wchar_t>(L"\0"));
                    }
                    mDB4->SetSpeed_unk(1.0f);
                    mDB4->SetLayoutText_unk("desc0", lines[0].data());
                    mDB4->SetLayoutText_unk("desc1", lines[1].data());
                    mDB4->SetLayoutText_unk("desc2", lines[2].data());
                    mDB4->SetLayoutText_unk("desc3", L"\0");
                }
                mDB0 = 2;
            } else if (mDB0 > 0) {
                mDB0--;
                mDB4->SetSpeed_unk(1.0f);
            } else {
                mDB4->SetSpeed_unk(-1.0f);
            }
            if (mDB4->GetFrame_unk() >= 10.0f) {
                mDB4->SetFrame_unk(10.0f);
            }
            mD90.m00 = 0;
        }

        // inferred: the damage numbers are not hidden in the states 9 and 10 (unlike the description above)
        if (eventShown || fn_80121F00()->GetState_unk() == 0 || fn_80121F00()->GetState_unk() == 7 ||
            fn_80121F00()->GetState_unk() == 14) {
            // inferred: damage numbers
            if (m3EC != 0) {
                for (unsigned int i = 0; i < m3F0.size(); i++) {
                    GameUIEntry_unk* e = &m3F0[i];
                    MtxPtr mtx = ((CharaTask*)e->m08)->GetModel_unk()->GetNodeMtx_unk("head");
                    atn::Vector3 pos(mtx != 0 ? ((atn::Matrix3x4*)mtx)->GetTrans_unk() : (((CharaTask*)e->m08)->GetColli_unk())->fn_80315644()->mEnd);
                    pos.y += 5.0f;
                    atn::Vector3 screen = fn_8008B964()->GetScreenPosition(pos);
                    if (0.0f < screen.z && screen.z < 1.0f) {
                        m3EC->SetFrame_unk((float)e->mFrames);
                        m3EC->SetLayoutValue_unk("base_point", 0, screen.x);
                        m3EC->SetLayoutValue_unk("base_point", 1, screen.y);
                        m3EC->SetNumber_unk("damage", e->m00, 0);
                        m3EC->SetNumber_unk("damageSub", e->m00, 0);
                        m3EC->fn_801F4484();
                        m3EC->fn_801F465C(1);
                    }
                }
            }

            // inferred: gauges over the nearest characters
            if (GetSetConfig_unk() == 0 || GetSetConfig_unk()->GetBattleDraw_unk()[1] != 0) {
                atn::Vector3 base;
                if (((PlayerManager*)fn_8000D9E8())->GetHead_unk() != 0) {
                    base = *((PlayerManager*)fn_8000D9E8())->GetHead_unk()->fn_8013C38C();
                }
                float dist[8];
                CharaTask* nearChara[8];
                int slot = 0;
                limit = 1e16f;
                for (int i = 0; i < 8; i++) {
                    dist[i] = limit;
                    nearChara[i] = 0;
                }
                for (CharaTask* c = (fn_801A03E0())->fn_801A0408(); c != 0; c = fn_801A03EC(c)) {
                    if (!c->GetStatus_unk()->fn_80139F4C() && c->CanAct_unk() && !c->GetFlag54C13_unk() &&
                        c->fn_800F530C()->mC0 != 0 && c->GetFlag26_unk() && !c->GetFlag22_unk() &&
                        (fn_800F7F90() == 0 || !(fn_800F7F90())->fn_804EB010(c))) {
                        enemyDist = (base - *c->fn_8013C38C()).LengthSq_unk();
                        enemyDist *= static_cast<BattleCharaTask*>(c)->GetM1458_unk();
                        if (fn_803E6C88((unsigned int)c)) {
                            enemyDist = 0.01f;
                        }
                        bool show = false;
                        if (GetTacView_unk() != 0 && GetTacView_unk()->GetOpen_unk() != 0) {
                            if (*GetTacView_unk()->GetCursor_unk() == 1) {
                                show = true;
                            }
                        } else if (input->GetMode_unk() != 6 || fn_800F7F90() != 0) {
                            if (enemyDist < 900.0f || (fn_80267B20(c) == 6 && fn_80267B28(c) == 0x16)) {
                                show = true;
                            }
                        }
                        if (show && enemyDist < limit) {
                            dist[slot] = enemyDist;
                            nearChara[slot] = c;
                            slot = 7;
                            for (int k = 6; k >= 0; k--) {
                                if (dist[k] > dist[slot]) {
                                    slot = k;
                                }
                            }
                        }
                    }
                }
                for (CharaTask* c = fn_802A36B0(fn_8000D9E8()); c != 0; c = fn_802A4094(c)) {
                    if (!c->GetStatus_unk()->fn_80139F4C() && c->CanAct_unk() && c->fn_80339F04() && c->GetFlag26_unk() &&
                        (fn_800F7F90() == 0 || !(fn_800F7F90())->fn_804EB010(c))) {
                        playerDist = (base - *c->fn_8013C38C()).LengthSq_unk();
                        playerDist *= static_cast<BattleCharaTask*>(c)->GetM1458_unk();
                        bool show = false;
                        if (GetTacView_unk() != 0 && GetTacView_unk()->GetOpen_unk() != 0) {
                            if (*GetTacView_unk()->GetCursor_unk() == 1) {
                                show = true;
                            }
                        } else if ((input->GetMode_unk() != 6 || fn_800F7F90() != 0) && fn_800F7F90() != 0) {
                            if (playerDist < 900.0f || (fn_80267B20(c) == 6 && fn_80267B28(c) == 0x16)) {
                                show = true;
                            }
                        }
                        if (show && playerDist < limit) {
                            dist[slot] = playerDist;
                            nearChara[slot] = c;
                            slot = 7;
                            for (int k = 6; k >= 0; k--) {
                                if (dist[k] > dist[slot]) {
                                    slot = k;
                                }
                            }
                        }
                    }
                }
                atn::Vector3 head;
                atn::Vector3 screen;
                for (int i = 0; i < 8; i++) {
                    if (nearChara[i] != 0) {
                        MtxPtr mtx = nearChara[i]->GetModel_unk()->GetNodeMtx_unk("head");
                        head = mtx != 0 ? ((atn::Matrix3x4*)mtx)->GetTrans_unk() : (nearChara[i]->GetColli_unk())->fn_80315644()->mEnd;
                        head.y += 5.0f;
                        screen = fn_8008B964()->GetScreenPosition(head);
                        if (0.0f < screen.z && screen.z < 1.0f) {
                            m574[i]->MeltTask();
                            m574[i]->SetValue1_unk("base_point", 0, screen.x);
                            m574[i]->SetValue1_unk("base_point", 1, screen.y);
                            m574[i]->SetValue0_unk("leaderOn", 0.0f);
                            m574[i]->SetValue0_unk("hpRate", nearChara[i]->GetStatus_unk()->m244 / (float)nearChara[i]->GetStatus_unk()->mParamB.m84);
                            if (nearChara[i]->IsPlayer() || nearChara[i]->fn_80140518()) {
                                m574[i]->SetValue0_unk("hpColR", 130.0f);
                                m574[i]->SetValue0_unk("hpColG", 208.0f);
                                m574[i]->SetValue0_unk("hpColB", 80.0f);
                            } else {
                                m574[i]->SetValue0_unk("hpColR", 200.0f);
                                m574[i]->SetValue0_unk("hpColG", 50.0f);
                                m574[i]->SetValue0_unk("hpColB", 50.0f);
                                if (nearChara[i]->GetHitFlag7_unk()) {
                                    m574[i]->SetValue0_unk("leaderOn", 1.0f);
                                }
                            }
                            unsigned int heal = nearChara[i]->fn_801799BC();
                            if ((heal & 1) == 1 || (heal & 4) == 4) {
                                m574[i]->SetValue0_unk("heal", 1.0f);
                            } else {
                                m574[i]->Rewind_unk();
                                m574[i]->SetValue0_unk("heal", 0.0f);
                            }
                            if (nearChara[i]->GetHitFlag7_unk()) {
                                m594[i]->MeltTask();
                                m594[i]->SetValue1_unk("base_point", 0, screen.x);
                                m594[i]->SetValue1_unk("base_point", 1, screen.y);
                            }
                        }
                    }
                }
            }

            // inferred: icons over the friends (multiplayer: also over the other players)
            if (fn_800F52F8()->GetFlags_unk()->mShowDownIcon != 0) {
                unsigned int n = 0;
                atn::Vector3 hips;
                atn::Vector3 screen;
                for (CharaTask* c = fn_80323C2C()->fn_8036554C(); c != 0; c = fn_802A4094(c)) {
                    if (!c->GetFlag54C13_unk() && c->fn_80139EFC() && !c->IsFrozen_unk()) {
                        hips = ((atn::Matrix3x4*)c->GetModel_unk()->GetNodeMtx_unk("hips"))->GetTrans_unk();
                        hips.y += 2.0f;
                        screen = fn_8008B964()->GetScreenPosition(hips);
                        if (0.0f < screen.z && screen.z < 1.0f) {
                            m6FC[n]->SetValue1_unk("base_point", 0, screen.x);
                            m6FC[n]->SetValue1_unk("base_point", 1, screen.y);
                            if (c->GetStatus_unk()->fn_80139F4C()) {
                                m6FC[n]->MeltTask();
                                m6FC[n]->SetSpeed_unk(1.0f);
                                if (m6FC[n]->IsEnd_unk()) {
                                    m6FC[n]->SetFrame_unk(50.0f);
                                }
                                if (c->GetStatus_unk()->m224 > 0) {
                                    m6FC[n]->SetText_unk("string0002", GetMsgTable_unk()->GetPair_unk(0xE8));
                                    m6FC[n]->SetText_unk("string0006(1)", GetMsgTable_unk()->GetPair_unk(0xE8));
                                    m6FC[n]->SetText_unk("string0007(1)", GetMsgTable_unk()->GetPair_unk(0xE8));
                                } else {
                                    m6FC[n]->SetText_unk("string0002", GetMsgTable_unk()->GetPair_unk(0xE9));
                                    m6FC[n]->SetText_unk("string0006(1)", GetMsgTable_unk()->GetPair_unk(0xE9));
                                    m6FC[n]->SetText_unk("string0007(1)", GetMsgTable_unk()->GetPair_unk(0xE9));
                                }
                            }
                        }
                        n++;
                        if (n >= 6) {
                            break;
                        }
                    }
                }
                if (fn_800F7F90() != 0) {
                    for (CharaTask* c = (fn_801A03E0())->fn_801A0408(); c != 0; c = fn_801A03EC(c)) {
                        if ((fn_800F7F90())->fn_804EB7C4(c) && (fn_800F7F90())->fn_804EB010(c) && !c->GetFlag54C13_unk() &&
                            c->fn_80139EFC() && !c->IsFrozen_unk()) {
                            hips = ((atn::Matrix3x4*)c->GetModel_unk()->GetNodeMtx_unk("hips"))->GetTrans_unk();
                            hips.y += 2.0f;
                            screen = fn_8008B964()->GetScreenPosition(hips);
                            if (0.0f < screen.z && screen.z < 1.0f) {
                                m6FC[n]->SetValue1_unk("base_point", 0, screen.x);
                                m6FC[n]->SetValue1_unk("base_point", 1, screen.y);
                                if (c->GetStatus_unk()->fn_80139F4C()) {
                                    m6FC[n]->MeltTask();
                                    m6FC[n]->SetSpeed_unk(1.0f);
                                    if (m6FC[n]->IsEnd_unk()) {
                                        m6FC[n]->SetFrame_unk(50.0f);
                                    }
                                    if (c->GetStatus_unk()->m224 > 0) {
                                        m6FC[n]->SetText_unk("string0002", GetMsgTable_unk()->GetPair_unk(0xE8));
                                        m6FC[n]->SetText_unk("string0006(1)", GetMsgTable_unk()->GetPair_unk(0xE8));
                                        m6FC[n]->SetText_unk("string0007(1)", GetMsgTable_unk()->GetPair_unk(0xE8));
                                    } else {
                                        m6FC[n]->SetText_unk("string0002", GetMsgTable_unk()->GetPair_unk(0xE9));
                                        m6FC[n]->SetText_unk("string0006(1)", GetMsgTable_unk()->GetPair_unk(0xE9));
                                        m6FC[n]->SetText_unk("string0007(1)", GetMsgTable_unk()->GetPair_unk(0xE9));
                                    }
                                }
                            }
                            n++;
                            if (n >= 6) {
                                break;
                            }
                        }
                    }
                }
            }

            // inferred: action menu
            if (m834 != 0) {
                fn_803E3468((&m814[4])[m79C.m18], 0, &m79C, 1);
                if ((&m814[4])[m79C.m18]->IsEnd_unk()) {
                    m834 = 0;
                    fn_803CF74C();
                }
            } else {
                if (m764.m00 == 6 && !IsHint1_unk()) {
                    if (m814[m764.m18]->GetFrame_unk() <= 6.0f) {
                        fn_803E3468(m814[m764.m18], 0, &m764, 1);
                    }
                    if (m814[m764.m18]->GetFrame_unk() >= 6.0f) {
                        fn_803E3468((&m814[2])[m764.m18], (&m814[6])[m764.m18], &m764, 1);
                    }
                }
                if (m780.m00 == 6) {
                    if (!IsHint1_unk()) {
                        if (m814[m780.m18]->GetFrame_unk() <= 6.0f) {
                            m814[m780.m18]->SetFrame_unk(7.0f);
                        }
                        if (!IsHint1_unk()) {
                            fn_803E3468(m814[m780.m18], 0, &m780, 1);
                        }
                    }
                    if (m764.m00 != 6 && m814[m780.m18]->IsEnd_unk()) {
                        fn_803CF74C();
                    }
                }
            }
            mD60.Set_unk(0.0f, 0.0f, 0.0f);
            if (mD3C != 0) {
                atn::Vector3 pos(mD40.mPos);
                if (mD40.m10 != 0) {
                    MtxPtr mtx = mD40.m10->GetModel_unk()->GetNodeMtx_unk("head");
                    pos = mtx != 0 ? ((atn::Matrix3x4*)mtx)->GetTrans_unk() + atn::Vector3(0.0f, 5.0f, 0.0f)
                                   : *mD40.m10->fn_8013C38C() + atn::Vector3(0.0f, 15.0f, 0.0f);
                }
                mD60 = fn_8008B964()->GetScreenPosition(pos);
            } else {
                mD60.x = (float)((atn::GraphicsDevice_unk*)GetGraphics_unk())->GetWidth_unk() / 2.0f;
                mD60.y = (float)((atn::GraphicsDevice_unk*)GetGraphics_unk())->GetHeight_unk() / 2.0f;
            }
            float offset = 0.0f;
            if (m764.m04 == 12 || m764.m04 == 13) {
                offset = 30.0f;
            }
            m814[m764.m18]->SetLayoutValue_unk("basePos", 0, mD60.x);
            m814[m764.m18]->SetLayoutValue_unk("basePos", 1, mD60.y + offset);
            (&m814[2])[m764.m18]->SetLayoutValue_unk("basePos", 0, mD60.x);
            (&m814[2])[m764.m18]->SetLayoutValue_unk("basePos", 1, mD60.y + offset);
            (&m814[4])[m764.m18]->SetLayoutValue_unk("basePos", 0, mD60.x);
            (&m814[4])[m764.m18]->SetLayoutValue_unk("basePos", 1, mD60.y + offset);
            if ((&m814[6])[m764.m18] != 0) {
                (&m814[6])[m764.m18]->SetLayoutValue_unk("basePos", 0, mD60.x);
                (&m814[6])[m764.m18]->SetLayoutValue_unk("basePos", 1, mD60.y + offset);
            }

            // inferred: item notices over the leader
            if (mDB8 != 0 && !mDB8->IsEnd_unk()) {
                mDB8->MeltTask();
                CharaTask* p = fn_8000D9E8() != 0 ? ((PlayerManager*)fn_8000D9E8())->GetHead_unk() : 0;
                if (p != 0) {
                    atn::Vector3 pos = *p->fn_8013C38C() + atn::Vector3(0.0f, 20.0f, 0.0f);
                    if (p->GetPart648_unk() != 0 && p->fn_801479D8()) {
                        pos = *p->fn_8013C38C() + atn::Vector3(0.0f, 13.0f, 0.0f);
                    }
                    atn::Vector3 screen = fn_8008B964()->GetScreenPosition(pos);
                    if (0.0f <= screen.z && screen.z <= 1.0f) {
                        mDB8->SetLayoutValue_unk("pos0001(1)", 0, screen.x);
                        mDB8->SetLayoutValue_unk("pos0001(1)", 1, screen.y);
                    }
                }
            }
            if (mDBC != 0 && !mDBC->IsEnd_unk()) {
                mDBC->MeltTask();
                CharaTask* p = fn_8000D9E8() != 0 ? ((PlayerManager*)fn_8000D9E8())->GetHead_unk() : 0;
                if (p != 0) {
                    atn::Vector3 screen =
                        fn_8008B964()->GetScreenPosition(*p->fn_8013C38C() + atn::Vector3(0.0f, 20.0f, 0.0f));
                    if (0.0f <= screen.z && screen.z <= 1.0f) {
                        mDBC->SetLayoutValue_unk("pos0001(1)", 0, screen.x);
                        mDBC->SetLayoutValue_unk("pos0001(1)", 1, screen.y);
                    }
                }
            }
        }
        GameUI::Get_unk()->fn_803CF740();
    }
}


// inferred: centre and radius of a character for the hate lines (the battle collision when bit C31 of
// BattleCharaTask::m14A8 is set; names invented)
inline const atn::Vector3& GetLineCenter_unk(CharaTask* c) {
    return static_cast<BattleCharaTask*>(c)->mFlagC31 ? static_cast<BattleCharaTask*>(c)->m148C : c->mColli.m48;
}
inline float GetLineRadius_unk(CharaTask* c) {
    return static_cast<BattleCharaTask*>(c)->mFlagC31 ? static_cast<BattleCharaTask*>(c)->m1498 : c->m5B0;
}
extern "C" void PSMTXTrans(Mtx m, float x, float y, float z);
extern "C" void PSMTXScale(Mtx m, float x, float y, float z);

// inferred: helpers of the hate line (names invented): the scale, the rotation (RotateZYX_unk with the
// three axes in a nested inline, so the axis matrices lie above the working matrix as in the original),
// the interpolation of the end and the translation from a temporary
static inline void LineScale_unk(atn::Matrix3x4& m, float width, float len) {
    atn::Matrix3x4 scale;
    atn::Vector3 sv(width, width, len);
    PSMTXScale(scale.m, sv.x, sv.y, sv.z);
    atn::Matrix3x4 t;
    PSMTXConcat(m.m, scale.m, t.m);
    m = t;
}
static inline void LineRotAxes_unk(atn::Matrix3x4& m, const atn::Vector3& rot) {
    m.SetIdentity();
    if (0.0f != rot.z) {
        atn::Matrix3x4::RotateAxis_unk(m, 'z', rot.z);
    }
    if (0.0f != rot.y) {
        atn::Matrix3x4::RotateAxis_unk(m, 'y', rot.y);
    }
    if (0.0f != rot.x) {
        atn::Matrix3x4::RotateAxis_unk(m, 'x', rot.x);
    }
}
static inline atn::Vector3 LineLerp_unk(const atn::Vector3& a, const atn::Vector3& b, float t) {
    return (b - a) * t + a;
}
static inline void LineSetTrans_unk(atn::Matrix3x4& m, const atn::Vector3& v) {
    PSMTXTrans(m.m, v.x, v.y, v.z);
}
static inline void LineRotate_unk(atn::Matrix3x4& self, const atn::Vector3& rot) {
    atn::Matrix3x4 t;
    atn::Matrix3x4 m;
    atn::Matrix3x4* p = &m;
    LineRotAxes_unk(*p, rot);
    PSMTXConcat(self.m, p->m, t.m);
    self = t;
}
// inferred: test of CharaStatus::m434 in fn_803D83A8; a plain function, inlined there (the linker drops the copy): its
// 180.0f is in the pool before the 1.5f of fn_803D7850; name invented
float GetLimit_unk() {
    return 180.0f;
}

// inferred: hate line `index` from `from` to `to` (between the edges of their collisions): the end slides
// towards the target over five frames when `slide` (m78), the two effects of m1554/m1584 are placed along
// the line (the colour by the kind of attack of `from`)
void GameUI::fn_803D7850(CharaTask* from, CharaTask* to, int index, int slide) {
    atn::Vector3 p0(GetLineCenter_unk(from));
    atn::Vector3 p1(GetLineCenter_unk(to));
    atn::Vector3 dir = p1 - p0;
    dir.y = 0.0f;
    float dist = dir.Length_unk();
    if (dist - (1.5f * GetLineRadius_unk(from) + 1.5f * GetLineRadius_unk(to)) > 1.0f) {
        GameUIElem7C_unk* e = &m15BC[index];
        dir.Normalize_unk();
        p0 += dir * GetLineRadius_unk(from) * 1.5f;
        p1 -= dir * GetLineRadius_unk(to) * 1.5f;
        if (m15B8 == 0) {
            e->m60 = p1;
            e->m78 = 0.0f;
        } else if (slide != 0) {
            e->m78 = 1.0f;
            mSeMask |= 0x2000;
        }
        float width = 0.5f;
        if (e->m78 > 0.0f) {
            atn::VecAssign_unk(p1, LineLerp_unk(p1, e->m60, e->m78));
            e->m78 = e->m78 - 0.2f;
        } else {
            e->m60 = p1;
        }
        atn::Vector3 tip = p1 - dir * GetLineRadius_unk(to);
        atn::VecAssign_unk(dir, tip - p0);
        atn::Vector3 rot = dir.ToRotation_unk();
        float len = dir.Length_unk() / 50.0f;
        atn::Matrix3x4 trans;
        PSMTXTrans(trans.m, p0.x, p0.y, p0.z);
        e->m00 = trans;
        LineRotate_unk(e->m00, rot);
        LineScale_unk(e->m00, width, len);
        atn::Matrix3x4 trans2;
        LineSetTrans_unk(trans2, p0 + dir);
        e->m30 = trans2;
        LineRotate_unk(e->m30, rot);
        if (m15B8 == 0) {
            int color = 3;
            if (from->mType != 2) {
                color = 0;
            } else if (from->mStatus.fn_80134250()) {
                color = 2;
            } else if (from->mStatus.fn_80134270()) {
                color = 1;
            }
            lbl_8087F3C0->fn_8023A680(&m1554[color], -1, 5, (atn::Model*)&e->m00, 0, 0, 0, 0, -1, 1, 1.0f);
            lbl_8087F3C0->fn_8023A680(&m1584[color], -1, 5, (atn::Model*)&e->m30, 0, 0, 0, 0, -1, 1, 1.0f);
        }
    }
}

// inferred: stops the effects of m1554 (called by game/TacView)
void GameUI::fn_803D8344() {
    if (m15B8 != 0) {
        lbl_8087F3C0->mSystem.mLayer = 5;
        lbl_8087F3C0->fn_80239DAC(m1554, 0, 0);
        lbl_8087F3C0->mSystem.mLayer = 0;
        m15B8 = 0;
    }
}

// inferred: position of a node matrix (name invented)
static inline atn::Vector3 GetNodePos_unk(MtxPtr m) {
    return atn::Vector3(m[0][3], m[1][3], m[2][3]);
}
extern "C" GameConfig_unk* lbl_8087F0A8; // inferred: game settings (line colours of the hate display)
#include "db/SkillGrowth_unk.h" // fn_8021AF50: skill of a status bit
#include "std/string_members.h"
extern "C" PlayerParam_unk* fn_80219160(int member, int level); // db/PlayerParam_unk.cpp
extern "C" void fn_80232B7C(const void* owner, int group); // inferred: starts the effects of owner
extern "C" bool fn_803E4DD4(CharaTask* chara); // inferred: filter of the enemies with icons
extern "C" atn::RenderConfig* lbl_8087EFA8;
// inferred: message of each skill icon (.rodata of this unit; defined here, after the double of the functions
// above, as in the original)
extern "C" {
extern const int lbl_80750658[12] = {0x15C, 0x15D, 0x15E, 0x15F, 0x160, 0x161, 0x162, 0x163, 0x164, 0x165, 0x166, 0};
}
inline bool IsNotEvent_unk() {
    bool r = true;
    if (lbl_8087F540 != 0 && lbl_8087F540->fn_80481654() != 0) {
        r = false;
    }
    return r;
}
inline bool IsFieldPlaying_unk() {
    bool r = false;
    if (lbl_8087F430->m54E4 == 8 && IsNotEvent_unk()) {
        r = true;
    }
    return r;
}
// inferred: text of a message, checked and then read again (names invented)
static inline const wchar_t* TextPtr_unk(TextTable_unk* table, int id) {
    return table->mStrings[id].mPtr;
}
static inline const wchar_t* GetText_unk(TextTable_unk* table, int id) {
    return TextPtr_unk(table, id) != 0 ? TextPtr_unk(table, id) : lbl_808813D0;
}
// inferred: the result screen is waiting (as MP::Manager2::IsWaiting_unk, with the two values through accessors)
static inline int StateOf_unk(const MP::Manager2* m) {
    return m->mStateVar.mValue;
}
static inline int WaitOf_unk(const MP::Manager2* m) {
    return m->m50C;
}
static inline bool IsResultWaiting_unk(const MP::Manager2* m) {
    return StateOf_unk(m) == 30 && WaitOf_unk(m) < 5;
}
// inferred: the field is in an event, with the two values through accessors (names invented)
static inline int EventState_unk(const GameTask* field) {
    return field->m54E4;
}
static inline Event::Manager* EventMgr_unk() {
    return lbl_8087F540;
}
static inline bool IsEventState_unk(const GameTask* field) {
    return EventState_unk(field) == 8 && EventMgr_unk() != 0;
}
// inferred: colours of the skill icon (names invented): GameUIColor_unk has the members of atn::Color
static inline const atn::Color& AsColor_unk(const GameUIColor_unk& c) {
    return *(const atn::Color*)&c;
}
static inline atn::Color MulColor_unk(const atn::Color& c, float k) {
    return atn::Color(c.r * k, c.g * k, c.b * k, c.a * k);
}
// inferred: small accessors and helpers of fn_803D83A8 (names invented)
static inline atn::D2A_Layout_unk* IconLayout_unk(atn::D2A_Task* task) {
    return &task->mData.m10;
}
static inline float FrameStep_unk() {
    return lbl_8087EFA8->m3A4;
}
static inline atn::EffectManager* EffectMgr_unk() {
    return lbl_8087F3C0;
}
static inline atn::Vector3 FlatDiff_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return atn::Vector3(a.x - b.x, 0.0f, a.z - b.z);
}
static inline Inventory* const& Inventory_unk() {
    return Inventory::instance_;
}
static inline atn::FixedArray_unk<Inventory::ExpEntry_unk, 8>& ExpEntries_unk(Inventory* inv) {
    return inv->mExpEntries;
}
// inferred: begin() of the list of skill icons (name invented)
static inline GameUIElem0C_unk* IconsBegin_unk(GameUI::W2568_unk& list) {
    return list.m;
}
// inferred: removes a skill icon (atn::FixedArray_unk::erase with the index in an int of its own)
static inline void EraseIcon_unk(GameUI::W2568_unk& list, GameUIElem0C_unk* it) {
    int first = it - list.m;
    for (unsigned int i = first; i < list.m00 - 1; i++) {
        list.m[i] = list.m[i + 1];
    }
    list.m00 = list.m00 - 1;
}
// inferred: adds a skill learnt (push_back of m1130/m1134; name invented)
static inline void AddSkill_unk(GameUI* ui, SkillGrowth_unk* skill) {
    new (&ui->m1134[ui->m1130]) SkillGrowth_unk*(skill);
    ui->m1130++;
}
// inferred: part left of a counter, from 0 to 1 (name invented)
static inline float CounterRate_unk(const GameUIElem10_unk& e) {
    float rate = 0.0f;
    if (e.m08 > 0) {
        float q = 1.0f < (float)e.m04 / (float)e.m08 ? 1.0f : (float)e.m04 / (float)e.m08;
        if (0.0f > q) {
            rate = 0.0f;
        } else if (1.0f < (float)e.m04 / (float)e.m08) {
            rate = 1.0f;
        } else {
            rate = (float)e.m04 / (float)e.m08;
        }
    }
    return rate;
}
// inferred: old and new values of the stats of a character that levelled up (names invented)
// inferred: the task and the character are read again for every number, so both are received by reference
// inferred: static (its strings are in the pool of the file, @stringBase0, as in the original)
static inline void SetLevelUp_unk(atn::D2A_Task* const& task, CharaTask* const& c, Inventory::ExpEntry_unk* e) {
    task->SetNumber_unk("oldLevel", c->mStatus.mParamB.m78 - (int)e->mResult.m08, 0);
    task->SetNumber_unk("nextLevel", c->mStatus.mParamB.m78, 0);
    task->SetNumber_unk("oldHP", c->mStatus.mParamB.m84 - (int)e->mResult.m0C, 0);
    task->SetNumber_unk("nextHP", c->mStatus.mParamB.m84, 0);
    task->SetNumber_unk("oldAtk", (int)(c->mStatus.mParamB.m00 - e->mResult.m10), 0);
    task->SetNumber_unk("nextAtk", (int)c->mStatus.mParamB.m00, 0);
    task->SetNumber_unk("oldMAtk", (int)(c->mStatus.mParamB.m04 - e->mResult.m14), 0);
    task->SetNumber_unk("nextMAtk", (int)c->mStatus.mParamB.m04, 0);
    task->SetNumber_unk("oldDef", (int)(c->mStatus.mParamB.m08 - e->mResult.m18), 0);
    task->SetNumber_unk("nextDef", (int)c->mStatus.mParamB.m08, 0);
    task->SetNumber_unk("oldMDef", (int)(c->mStatus.mParamB.m0C - e->mResult.m1C), 0);
    task->SetNumber_unk("nextMDef", (int)c->mStatus.mParamB.m0C, 0);
    task->SetNumber_unk("oldAgi", c->mStatus.mParamB.m94 - e->mResult.m20, 0);
    task->SetNumber_unk("nextAgi", c->mStatus.mParamB.m94, 0);
}
// inferred: name text of a skill, the empty text when it has none (name invented)
inline const wchar_t* GetSkillName_unk(SkillGrowth_unk* s) {
    return s->mName.c_str();
}

// inferred: per-frame update of the HUD (called by game/GameTask): hides every part, then the icons over the
// nearest enemies, the magic point gauges, the hate lines of the tactical view, the aim lines, the skill icons,
// the notices, the counters, the target marker and the level-up marker
void GameUI::fn_803D83A8() {
    if (mDC8 != 0) {
        if (lbl_8087F430->fn_80370174(0x6A) == 1) {
            lbl_8087F430->fn_80370320(0x6A, 0, 0);
        }
        m10F8->FreezeTask();
        if (m10FC != 0) {
            m10F8->MeltTask();
            if (lbl_8087F430->fn_80370174(0x6A) == 0) {
                lbl_8087F430->fn_80370320(0x6A, 1, 0);
            }
        }
        m10FC = 0;
        for (int i = 0; i < 16; i++) {
            for (int j = 0; j < 5; j++) {
                m5BC[i][j]->FreezeTask();
            }
        }
        m1104->FreezeTask();
        m1108->FreezeTask();
        m1110->FreezeTask();
        m1114->FreezeTask();
        m254C->FreezeTask();
        for (int i = 0; i < 3; i++) {
            if (m2550[i] != 0) {
                m2550[i]->FreezeTask();
            }
        }
        if (m2564 != 0) {
            m2564->FreezeTask();
        }
        for (int i = 0; i < 4; i++) {
            if (m2610[i] != 0) {
                m2610[i]->FreezeTask();
            }
        }
        if (m2628 != 0) {
            m2628->FreezeTask();
        }
        mDC4->FreezeTask();
        GameUIFreezeGauges_unk(this);

        GameTask* field = lbl_8087F430;
        bool event = false;
        if (IsEventState_unk(field) && lbl_8087F540->fn_80481654() != 0) {
            event = true;
        }
        bool playing = IsFieldPlaying_unk();
        if (field->mCamera.m7FC != 6 && field->mCamera.m7FC != 5) {
            // inferred: status icons over the nearest enemies
            fn_803E4A5C(&m2788, fn_803E4DD4);
            for (unsigned int i = 0; i < 16; i++) {
                if (i < m2788.mCount) {
                    CharaTask* c = m2788.mData[i].mChara;
                    if (c != 0) {
                        atn::Vector3 offset(0.0f, 1.5f, 0.0f);
                        int n = 0;
                        if (c->mStatus.m430 > 0 && (c->mStatus.m18 & 8) != 8) {
                            fn_803E4E58((atn::D3AnimeInstance*)m5BC[i][n++], c, &offset, 0);
                            if (c->mStatus.m434 < GetLimit_unk()) {
                                fn_803E4E58((atn::D3AnimeInstance*)m5BC[i][n++], m2788.mData[i].mChara, &offset, 0);
                            }
                            if (c->mStatus.m434 < 90.0f) {
                                fn_803E4E58((atn::D3AnimeInstance*)m5BC[i][n++], m2788.mData[i].mChara, &offset, 0);
                            }
                        }
                        if (c->mStatus.IsState_unk(0x800000)) {
                            fn_803E4E58((atn::D3AnimeInstance*)m5BC[i][n++], m2788.mData[i].mChara, &offset, 0);
                        }
                        if (c->mStatus.IsState_unk(0x1000000)) {
                            fn_803E4E58((atn::D3AnimeInstance*)m5BC[i][n], m2788.mData[i].mChara, &offset, 0);
                        }
                    }
                }
            }
        }
        if (playing || lbl_8087F430->m54E4 == 0 || lbl_8087F430->m54E4 == 14) {
            for (CharaTask* c = lbl_8087F8A0->mHead; c != 0; c = ((PlayerTask*)c)->mNext) {
                fn_803E2410(c);
            }
            for (CharaTask* c = EnemyManager::sInstance->mHead; c != 0; c = ((EnemyTask*)c)->mNext) {
                fn_803E2410(c);
            }
        }

        if (lbl_8087EE68 != 0) {
            // inferred: hate lines of the tactical view (towards the character under the cursor)
            CharaTask* cursor = 0;
            AiTargetList_unk& targets = lbl_8087EE68->mE0;
            for (AiTarget* it = targets.begin(); it != targets.end(); it++) {
                if (it->m08 == 0) {
                    if (it->m0C != 0 && it->m0C->CanAct_unk() && lbl_8087F9F8 != 0 && lbl_8087F9F8->mA70 != 0) {
                        cursor = it->m0C;
                    }
                }
            }
            TacView* tac = lbl_8087F9F8;
            if (tac != 0 && tac->mA70 != 0) {
                lbl_8087F3C0->mSystem.mLayer = 5;
                fn_80232B7C(m1554, 0);
                int index = 0;
                if (lbl_8087F9F8->m1590 == 1) {
                    for (PlayerTask* c = lbl_8087F8A0->mHead; c != 0; c = c->mNext) {
                        if (c->CanAct_unk()) {
                            CharaTask* t = c->mC58.mC4;
                            if (t != 0 && c->mC58.m114 != 4) {
                                if (cursor != 0) {
                                    t = cursor;
                                }
                                if (t != 0 && t->IsPartyMember_unk()) {
                                    fn_803D7850(c, t, index, cursor != m15B4);
                                    index++;
                                }
                            }
                        }
                    }
                } else if (lbl_8087F9F8->m1590 == 0) {
                    for (EnemyTask* c = EnemyManager::sInstance->mHead; c != 0; c = c->mNext) {
                        if (c->CanAct_unk()) {
                            CharaTask* t = c->mC58.mC4;
                            if (t != 0 && c->mC58.m114 != 4) {
                                if (t != 0 && t->IsPartyMember_unk()) {
                                    fn_803D7850(c, t, index, 0);
                                    index++;
                                }
                            }
                        }
                    }
                }
                EffectMgr_unk()->mSystem.mLayer = 0;
                m15B4 = cursor;
                m15B8 = 1;
            } else {
                fn_803D8344();
            }

            // inferred: aim lines from the head of every player to the target of the AI
            AiTarget* aim = &lbl_8087EE68->m458;
            SkillEffect* target = 0;
            if (aim->m08 != 4) {
                target = (SkillEffect*)aim->m0C; // inferred: a magic circle (scale m28, radius m5C)
            }
            if (target != 0) {
                if (m1170 != target) {
                    lbl_8087F3C0->mSystem.mLayer = 5;
                    fn_80232B7C(&m1158, 0);
                    int k = 0;
                    for (PlayerTask* c = lbl_8087F8A0->mHead; c != 0; c = c->mNext) {
                        if (c->CanAct_unk()) {
                            atn::Vector3 head = GetNodePos_unk(c->GetModel_unk()->GetNodeMtx_unk("head"));
                            atn::Vector3 dir = FlatDiff_unk(aim->fn_8003E950(), head);
                            if (dir.Length_unk() - 0.8f * (target->m5C * target->m28) > 10.0f) {
                                dir.Normalize_unk();
                                atn::Vector3 end = aim->fn_8003E950() - dir * (0.7f * (target->m5C * target->m28));
                                end.y += 3.0f;
                                dir = end - head;
                                atn::Vector3 rot = dir.ToRotation_unk();
                                float len = dir.Length_unk() / 50.0f;
                                atn::Matrix3x4 trans;
                                PSMTXTrans(trans.m, head.x, head.y, head.z);
                                m1174[k].m00 = trans;
                                LineRotate_unk(m1174[k].m00, rot);
                                LineScale_unk(m1174[k].m00, 1.0f, len);
                                atn::Matrix3x4 trans2;
                                LineSetTrans_unk(trans2, head + dir);
                                m1174[k].m30 = trans2;
                                LineRotate_unk(m1174[k].m30, rot);
                                if (m1170 == 0) {
                                    lbl_8087F3C0->fn_8023A680(&m1158, -1, 5, (atn::Model*)&m1174[k].m00, 0, 0, 0, 0, -1, 1, 1.0f);
                                    lbl_8087F3C0->fn_8023A680(&m1164, -1, 5, (atn::Model*)&m1174[k].m30, 0, 0, 0, 0, -1, 1, 1.0f);
                                }
                                k++;
                            }
                        }
                    }
                    lbl_8087F3C0->mSystem.mLayer = 0;
                }
            } else if (m1170 != 0) {
                lbl_8087F3C0->mSystem.mLayer = 5;
                lbl_8087F3C0->fn_80239DAC(&m1158, 0, 0);
                lbl_8087F3C0->mSystem.mLayer = 0;
            }
            m1170 = target;
        }

        if (m254C != 0 && !m254C->IsEnd_unk()) {
            m254C->MeltTask();
        }
        if (mDC4 != 0 && !mDC4->IsEnd_unk()) {
            mDC4->MeltTask();
        }

        // inferred: icons of the skills used
        if (event) {
            m2568.m00 = 0;
            m2564->SetEnd_unk();
        } else if (m2568.m00 != 0) {
            m2564->MeltTask();
            if (m2568.m00 >= 2) {
                m2564->mSpeed = 2.0f;
            } else {
                m2564->mSpeed = 1.0f;
            }
            SetLayoutText_unk(IconLayout_unk(m2564), "diffuseType", GetText_unk(lbl_8087F1E4, lbl_80750658[m2568.m[0].m00]));
            switch (m2568.m[0].m00) {
            case 0:
            case 1:
                m2564->SetColor255_unk("diffuseColor", MulColor_unk(AsColor_unk(m26E8), 0.5f));
                m2564->SetColor255_unk("diffuseColorSub", AsColor_unk(m26E8));
                break;
            case 2:
            case 3:
                m2564->SetColor255_unk("diffuseColor", MulColor_unk(AsColor_unk(m26F8), 0.5f));
                m2564->SetColor255_unk("diffuseColorSub", AsColor_unk(m26F8));
                break;
            case 4:
            case 5:
                m2564->SetColor255_unk("diffuseColor", MulColor_unk(AsColor_unk(m2708), 0.5f));
                m2564->SetColor255_unk("diffuseColorSub", AsColor_unk(m2708));
                break;
            case 6:
            case 7:
                m2564->SetColor255_unk("diffuseColor", MulColor_unk(AsColor_unk(m2718), 0.5f));
                m2564->SetColor255_unk("diffuseColorSub", AsColor_unk(m2718));
                break;
            case 8:
            case 9:
                m2564->SetColor255_unk("diffuseColor", MulColor_unk(AsColor_unk(m26D8), 0.5f));
                m2564->SetColor255_unk("diffuseColorSub", AsColor_unk(m26D8));
                break;
            case 10:
                m2564->SetColor255_unk("diffuseColor", MulColor_unk(AsColor_unk(m26C8), 0.5f));
                m2564->SetColor255_unk("diffuseColorSub", AsColor_unk(m26C8));
                break;
            }
            if (m2564->IsEnd_unk()) {
                EraseIcon_unk(m2568, IconsBegin_unk(m2568));
                if (m2568.m00 != 0) {
                    m2564->Rewind_unk();
                    mSeMask |= 0x400;
                }
            }
        }

        // inferred: notices (the sound when their delay runs out)
        int notice = m255C;
        if (notice >= 0 && m2568.m00 == 0) {
            if (m2560 >= 0.0f) {
                m2560 -= FrameStep_unk();
                if (m2560 <= 0.0f) {
                    switch (notice) {
                    case 0:
                        fn_800C31F4(lbl_80750618[7], 0, -1, 1.0f);
                        break;
                    case 1:
                        fn_800C31F4(lbl_80750618[8], 0, -1, 1.0f);
                        break;
                    case 2:
                        fn_800C31F4(lbl_80750618[9], 0, -1, 1.0f);
                        break;
                    }
                }
            } else {
                m2550[m255C]->MeltTask();
                if (m2550[m255C]->IsEnd_unk()) {
                    m255C = -1;
                }
            }
        }

        // inferred: counters over the characters
        if (m25CC.m00 != 0) {
            for (unsigned int i = 0; i < m25CC.m00; i++) {
                if (m2610[i] != 0) {
                    GameUIElem10_unk& e = m25CC.m[i];
                    CharaTask* c = e.m00;
                    if (c != 0) {
                        MtxPtr mtx = c->GetModel_unk()->GetNodeMtx_unk("head");
                        atn::Vector3 pos = mtx != 0 ? GetNodePos_unk(mtx) : e.m00->mColli.m48;
                        pos.y += 5.0f;
                        atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(pos);
                        if (0.0f < screen.z && screen.z < 1.0f) {
                            m2610[i]->MeltTask();
                            AsSmallInst_unk(m2610[i])->SetValue1_unk("base_point", 0, screen.x);
                            AsSmallInst_unk(m2610[i])->SetValue1_unk("base_point", 1, screen.y);
                        }
                    }
                    float rate = CounterRate_unk(e);
                    AsSmallInst_unk(m2610[i])->SetValue0_unk("hpRate", rate);
                }
            }
        }
        m25CC.m00 = 0;

        // inferred: marker over the current target
        bool show = !event;
        if (lbl_8087F610 != 0 && !IsResultWaiting_unk(lbl_8087F610)) {
            show = false;
        }
        if (!show) {
            m2620 = 0;
            m2624 = 0;
            m2628->mSpeed = -1.0f;
            m2628->mFrame = 0.0f;
        } else {
            CharaTask* t = m2620 != 0 ? m2620 : m2624;
            if (t != 0) {
                MtxPtr mtx = t->GetModel_unk()->GetNodeMtx_unk("spine");
                atn::Vector3 pos = mtx != 0 ? GetNodePos_unk(mtx) : t->mColli.m48;
                if (t->m50 == 700104 || t->m50 == 302301 || t->m50 == 304201) {
                    pos = t->mColli.m48;
                }
                atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(pos);
                SetLayoutValue_unk(&m2628->mData.m10, "basePoint", 0, screen.x);
                SetLayoutValue_unk(&m2628->mData.m10, "basePoint", 1, screen.y);
            }
            if (m2620 != 0) {
                m2628->mSpeed = 1.0f;
                m2628->MeltTask();
            } else {
                m2628->mSpeed = -1.0f;
                if (m2628->mFrame > 0.0f) {
                    m2628->MeltTask();
                }
            }
        }

        // inferred: level-up marker over a character: stats, then the skills learnt
        if (m110C != 0) {
            m1104->MeltTask();
            Inventory* inv = Inventory::instance_;
            atn::FixedArray_unk<Inventory::ExpEntry_unk, 8>& list = ExpEntries_unk(inv);
            Inventory::ExpEntry_unk* e = 0;
            for (unsigned int i = 0; i < list.size(); i++) {
                if (list.mData[i].mChara == m110C) {
                    e = &list[i];
                    break;
                }
            }
            Inventory* now;
            if ((now = Inventory_unk())->mDF30.mChara != 0) {
                // inferred: the finishing skill keeps the stats in the same layout
                e = (Inventory::ExpEntry_unk*)&inv->mDF30;
            }
            if (e != 0) {
                SetLevelUp_unk(m1110, m110C, e);
                SetLevelUp_unk(m1114, m110C, e);
                if (m1120 == 0) {
                    if (m110C->fn_8016E484() != 0) {
                        int member = fn_80219558(m110C->m50);
                        PlayerParam_unk* table =
                            fn_80219160(member, m110C->mStatus.mParamA.m78 - e->mLevelUp);
                        if (table != 0 && lbl_8087F0A8->m194 == 0) {
                            int n = 0;
                            for (int i = 0; i < 128; i++) {
                                if (table->mSkills[i] == 0 && m110C->mStatus.fn_801346C8(i, 0)) {
                                    AddSkill_unk(this, fn_8021AF50(i));
                                    if (++n >= 2) {
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    if (Inventory::instance_->mDF30.m90 > 0) {
                        SkillGrowth_unk* s = fn_8021AF50(Inventory::instance_->mDF30.m90);
                        if (s != 0) {
                            AddSkill_unk(this, s);
                            m1104->SetEnd_unk();
                        }
                    }
                    m1120 = 1;
                }
                if (m1130 != 0 && m1124 < m1130 && m1104->IsEnd_unk()) {
                    if (++m1128 >= 30) {
                        if (m1128 == 30) {
                            fn_800C31F4("SE_UI001_017", 0, -1, 1.0f);
                        }
                        m1108->MeltTask();
                        SetLayoutText_unk(&m1108->mData.m10, "skillName00", GetSkillName_unk(m1134[m1124]));
                        SetLayoutText_unk(&m1108->mData.m10, "skillName01", GetSkillName_unk(m1134[m1124]));
                        SetLayoutText_unk(&m1108->mData.m10, "skillName02", GetSkillName_unk(m1134[m1124]));
                        SetLayoutText_unk(&m1108->mData.m10, "skillName03", GetSkillName_unk(m1134[m1124]));
                        const wchar_t* desc = m1134[m1124]->mText.c_str();
                        if (desc != 0) {
                            mD90.m00 = 1;
                            mD90.m04 = 0;
                            mD90.m08.assign(desc);
                            mDB0 = 2;
                        }
                        if (m1108->IsEnd_unk() && m1124 + 1 < m1130) {
                            m1128 = 0;
                            m1124 = m1124 + 1;
                            m1108->Rewind_unk();
                        }
                    }
                }
            } else {
                m110C = 0;
                m1118 = 0;
                m111C = 0;
                m112C = 0;
            }
            if (m112C != 0 && m1118 >= 120) {
                m1118 = 119;
            }
            if (m1118 > 120) {
                m1110->MeltTask();
                if (m1110->mFrame <= 1.0f) {
                    m110C = 0;
                    m1118 = 0;
                }
            } else if (m1118 == 120) {
                m1110->MeltTask();
                m1110->mSpeed = -1.0f;
                m1110->SetEnd_unk();
            } else if (m1118 != 0) {
                if (m1110->IsEnd_unk()) {
                    m1114->MeltTask();
                    if (m111C == 0) {
                        m1114->fn_801F465C(1);
                        m111C = 1;
                    }
                } else {
                    m1110->MeltTask();
                }
            }
            if (Inventory::instance_->mDF30.m90 > 0) {
                m1104->FreezeTask();
                m1110->FreezeTask();
                m1114->FreezeTask();
            }
            m112C = 0;
            m1118++;
        }
    }
}

extern "C" double fmod(double x, double y);
// inferred: wraps an angle to -pi..pi (name invented)
inline float WrapAngleF_unk(float a) {
    a = fmod(a, 6.2831855f);
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    }
    if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    return a;
}

// inferred: the view is giving an order (name invented)
static inline bool IsTacBusy_unk(TacView* t) {
    bool r = false;
    if (t->m1598 != 0 || t->mAim.mA != 0) {
        r = true;
    }
    return r;
}

// inferred: icons of the tactical view (called by game/GameTask): the cursor ring on the ground spins and is
// drawn with the colours of the effect under it, the order prompt window follows the state of the view;
// `show` 0 hides the overlook windows, `keep` 0 also updates them (fn_803DBD44)
// NONMATCHING: written from the asm
// inferred: end frame of an animation (an inline: read before the frame)
static inline float D2AEndOf_unk(const atn::D2A_Task* task) {
    return task->mData.mEndFrame;
}

void GameUI::fn_803DAB4C(int show, int keep) {
    if (mDC8 != 0) {
        if (m10F4->IsFlag_unk(4)) {
            m10F4->Rewind_unk();
        }
        m10F4->FreezeTask();
        m2544->FreezeTask();
        m2548->FreezeTask();
        if (show == 0) {
            mDCC = 1;
            if (mB20[1] != 0) {
                for (int i = 1; i < 6; i++) {
                    mB20[i]->FreezeTask();
                    AsD2A_unk(mB20[i])->Rewind_unk();
                }
            }
        } else {
            if (mDCC >= 0) {
                mDCC--;
            }
            int prompt = 0;
            m253C = 0;
            TacView* tac = lbl_8087F9F8;
            if (tac != 0 && tac->mA70 != 0) {
                atn::Vector3 center = lbl_8087F430->mCamera.m8A4;
                if (tac->m48.mState != 2) {
                    mDD0 -= 0.12566371f;
                    mDD0 = WrapAngleF_unk(mDD0);
                } else if (tac->mAim.mMode != 0) {
                    mDD0 -= 0.06283186f;
                    mDD0 = WrapAngleF_unk(mDD0);
                } else {
                    mDD0 = 0.0f;
                }
                float radius = 20.0f;
                atn::Vector3 scale(radius, radius, radius);
                scale *= 3.5f;
                atn::Vector3 rot(-1.5707964f, mDD0, 0.0f);
                center.y += 1.0f;
                atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(center);
                if (lbl_8087F9F8->m48.mState != 0 && lbl_8087F9F8->mAim.mMode == 0) {
                    m10F4->MeltTask();
                    SetLayoutValue_unk(&m10F4->mData.m10, "base_pos", 0, screen.x);
                    SetLayoutValue_unk(&m10F4->mData.m10, "base_pos", 1, screen.y);
                    if (m10F4->mFrame >= 5.0f) {
                        m10F4->mFrame = 5.0f;
                    }
                }
                if (lbl_8087F9F8->mAim.mMode != 0) {
                    atn::Vector3 pos = lbl_8087F430->mCamera.m8A4;
                    bool colored = true;
                    SkillEffect* best = 0;
                    if (lbl_8087F9F8->mAim.mMode == 1) {
                        float bestDist = 1e16f;
                        for (unsigned int i = 0; i < 32; i++) {
                            SkillEffect* e = lbl_8087F9E8->GetBullet_unk(i);
                            if (e->m08 != 0) {
                                float radius = e->m5C * e->m28;
                                atn::Sphere s(e->m10, radius);
                                float limit = 6.0f + radius;
                                float dist = (s.mCenter - pos).LengthSq_unk();
                                if (e->m5C * e->m28 > 15.0f && dist < limit * limit && dist < bestDist &&
                                    (e->m04->mAC & 0x100000) != 0x100000) {
                                    best = e;
                                    bestDist = dist;
                                }
                            }
                        }
                    }
                    atn::Vector2_unk uv0(0.0f, 0.0f);
                    atn::Vector2_unk uv1(1.0f, 1.0f);
                    if (best != 0) {
                        HitInfo_unk* hit = best->m04;
                        if (best->fn_8059A264()) {
                            hit = best->GetOwnHit_unk();
                        }
                        if (hit == 0 || (hit->mAC & 0x40) == 0x40) {
                            colored = false;
                        }
                    } else {
                        colored = false;
                    }
                    bool busy = IsTacBusy_unk(lbl_8087F9F8);
                    GameUIColor_unk mulC;
                    GameUIColor_unk addC;
                    if (!busy) {
                        mulC = m2678;
                        addC = m2688;
                        const atn::Color& mul = *(const atn::Color*)&mulC;
                        const atn::Color& add = *(const atn::Color*)&addC;
                        lbl_8087EEB0->fn_80064AC4(pos, rot, scale, uv0, uv1, add.ToU32(), 0, (int)&mE04, 0, -12.0f);
                        lbl_8087EEB0->fn_80064AC4(pos, rot, scale, uv0, uv1, mul.ToU32(), 0, (int)&mDD4, 0, -13.0f);
                        lbl_8087F9F8->fn_805AE034(0);
                    } else if (colored) {
                        fn_803DEE24(best, &mulC, &addC);
                        const atn::Color& mul = *(const atn::Color*)&mulC;
                        const atn::Color& add = *(const atn::Color*)&addC;
                        lbl_8087EEB0->fn_80064AC4(pos, rot, scale, uv0, uv1, add.ToU32(), 0, (int)&mE04, 0, -12.0f);
                        lbl_8087EEB0->fn_80064AC4(pos, rot, scale, uv0, uv1, mul.ToU32(), 0, (int)&mDD4, 0, -13.0f);
                        lbl_8087F9F8->fn_805AE034(best);
                    } else {
                        mulC = m2698;
                        addC = m26A8;
                        const atn::Color& mul = *(const atn::Color*)&mulC;
                        const atn::Color& add = *(const atn::Color*)&addC;
                        lbl_8087EEB0->fn_80064AC4(pos, rot, scale, uv0, uv1, add.ToU32(), 0, (int)&mE04, 0, -12.0f);
                        lbl_8087EEB0->fn_80064AC4(pos, rot, scale, uv0, uv1, mul.ToU32(), 0, (int)&mDD4, 0, -13.0f);
                        lbl_8087F9F8->fn_805AE034(0);
                    }
                }
                if (mB20[1] != 0 && tac->m48.mState != 2) {
                    prompt = 1;
                    m253C = lbl_8087F9F8->fn_805AA824();
                    if (m253C == 0) {
                        prompt = 0;
                    }
                }
            }
            if (lbl_8087F9F8 != 0 && lbl_8087F9F8->mA7C > 0) {
                prompt = 0;
            }
            if (prompt != 0) {
                if (m2540 == 0) {
                    m2540 = 1;
                }
            } else if (m2540 == 2) {
                m2540 = 3;
                m2544->mFrame = 10.0f;
            }
            switch (m2540) {
            case 0:
                m2544->mFrame = 0.0f;
                m2548->mFrame = 0.0f;
                break;
            case 1:
                m2544->MeltTask();
                if (m2544->mFrame >= 5.0f) {
                    m2540 = 2;
                }
                break;
            case 2:
                m2548->MeltTask();
                break;
            case 3:
                m2544->MeltTask();
                if (m2544->GetFrame_unk() >= D2AEndOf_unk(m2544)) {
                    m2540 = 0;
                }
                break;
            }
            if (m2540 != 3) {
                float z = 15.0f;
                wchar_t text[32];
                memset(text, 0, sizeof(text));
                wchar_t button[4];
                memset(button, 0, sizeof(button));
                switch (m253C) {
                case 2:
                    wcscpy(text, L"TARGET?");
                    wcscpy(button, L"A");
                    break;
                case 1:
                    wcscpy(text, L"RETURN?");
                    wcscpy(button, L"A");
                    break;
                case 3:
                    wcscpy(text, L"ORDER?");
                    wcscpy(button, L"A");
                    break;
                }
                SetLayoutText_unk(&m2544->mData.m10, "string0001(1)", text);
                SetLayoutText_unk(&m2544->mData.m10, "string0002(1)", text);
                SetLayoutText_unk(&m2548->mData.m10, "string0001(1)", text);
                SetLayoutText_unk(&m2548->mData.m10, "string0002(1)", text);
                SetLayoutText_unk(&m2544->mData.m10, "buttonStr(1)(1)", button);
                SetLayoutText_unk(&m2548->mData.m10, "buttonStr(1)(1)", button);
                SetLayoutValue_unk(&m2544->mData.m10, "pos0001(2)", 2, z);
                SetLayoutValue_unk(&m2548->mData.m10, "pos0001(2)", 2, z);
                SetLayoutValue_unk(&m2544->mData.m10, "pos0007(2)", 0, 385.0f);
                SetLayoutValue_unk(&m2548->mData.m10, "pos0007(2)", 0, 385.0f);
                SetLayoutValue_unk(&m2544->mData.m10, "pos0007(2)", 1, 260.0f);
                SetLayoutValue_unk(&m2548->mData.m10, "pos0007(2)", 1, 260.0f);
            }
        }
        if (keep == 0) {
            fn_803DBD44();
        }
        fn_803DE648();
    }
}

// inferred: d2anime instance of a character window (mF14; created as D2A_TaskInstanceBase<64, 8>)
typedef atn::D2A_TaskInstanceBase<64, 8> GameUIWindow_unk;

// inferred: battle manager accessors used by the windows of the overlook view (BattleTask m3E2E0, m3E2E8,
// m3E2F0; names invented)
static inline BattleTask* const& Battle_unk() {
    return lbl_8087F048;
}
static inline int CursorFlag_unk(const BattleTask* battle) {
    return battle->m3E2F0;
}
static inline bool HasCursorChara_unk() {
    return Battle_unk() != 0 && CursorFlag_unk(Battle_unk()) != 0;
}
static inline CharaTask* CursorChara_unk() {
    BattleTask* battle = Battle_unk();
    return (CharaTask*)battle->m3E2E0;
}
// inferred: the atn::ColliBase hit by the cursor ray (flags at 0x08, owner at 0x0C), returned in a handle of one
// field: in fn_803DBD44 the original loads it (lwz of m3E2E8) before the object mF94[m1014[i]] of the virtual call;
// returned as a plain pointer MWCC loads the object first
struct CursorTarget_unk {
    atn::ColliBase* mColli;
};
static inline CursorTarget_unk GetCursorTarget_unk() {
    CursorTarget_unk target;
    target.mColli = Battle_unk() != 0 ? (atn::ColliBase*)Battle_unk()->m3E2E8 : 0;
    return target;
}
// inferred: layout of a task (name invented)
static inline atn::D2A_Layout_unk* LineLayout_unk(atn::D2A_Task* task) {
    return &task->mData.m10;
}

// inferred: windows of the overlook view: the rings under the enemies (fn_803DCA84), the windows of the
// enemies sorted by their screen height (m1014), the party window of each one (fn_803DCD34) and the
// description window of the enemy under the cursor (m1140..m1148, text cut in five lines)
void GameUI::fn_803DBD44() {
    if (mDC8 == 0) {
        return;
    }
    float w = lbl_8087EEE0->GetWidth_unk();
    float h = lbl_8087EEE0->GetHeight_unk();
    float dist[32];
    for (int i = 0; i < 32; i++) {
        dist[i] = 1e16f;
        mF94[i] = 0;
        m1014[i] = -1;
        mF14[i]->FreezeTask();
    }
    if (mDCC >= 1) {
        for (int i = 0; i < 32; i++) {
            mE94[i] = 0.0f;
        }
    }
    if (lbl_8087F610 != 0 && !IsResultWaiting_unk(lbl_8087F610)) {
        return;
    }
    if (mDCC < 1) {
        bool rings = true;
        if (lbl_8087F9F8 != 0) {
            if (lbl_8087F9F8->mAim.mMode == 1 && lbl_8087F9F8->mAim.mA == 0) {
                rings = false;
            }
            if (GetTacView_unk()->mA70 == 0) {
                rings = false;
            }
        }
        if (rings) {
            int n = 0;
            for (EnemyTask* c = EnemyManager::sInstance->mHead; c != 0; c = c->mNext) {
                if ((c->mFlags & 4) != 4 && (c->m54C & 0x2000) != 0x2000 && (c->mStatus.m0C & 0x20) != 0x20 &&
                    (c->m54C & 8) != 8 && c->mC54 != 0 && n < 32) {
                    fn_803DCA84(c, &mE94[n++]);
                }
            }
        }
    }
    int count = 0;
    for (EnemyTask* c = EnemyManager::sInstance->mHead; c != 0; c = c->mNext) {
        if (count >= 32) {
            break;
        }
        if ((c->mFlags & 4) != 4 && (c->m54C & 0x2000) != 0x2000 && (c->mStatus.m0C & 0x20) != 0x20 &&
            (c->m54C & 8) != 8) {
            mF94[count++] = c;
        }
    }
    if (mDCC < 1) {
        atn::Vector3 pos;
        atn::Vector3 screen;
        atn::Vector3 d;
        CharaTask* leader = lbl_8087F8A0->mHead;
        atn::Vector3 lpos = ((atn::Matrix3x4*)leader->mMotion.mMtx.m)->GetTrans_unk();
        atn::Vector3 lscreen = atn::RenderManager::instance_->GetScreenPosition(lpos);
        if (lscreen.z > 1.0f) {
            lscreen *= -1.0f;
        }
        float nearest = 1e16f;
        for (int i = 0; i < count; i++) {
            CharaTask* c = mF94[i];
            atn::VecAssign_unk(pos, ((atn::Matrix3x4*)c->mMotion.mMtx.m)->GetTrans_unk());
            screen = atn::RenderManager::instance_->GetScreenPosition(pos);
            if (screen.z > 1.0f) {
                screen *= -1.0f;
            }
            atn::VecAssign_unk(d, screen - lscreen);
            dist[i] = d.y * d.y;
            for (int j = 0; j < 32; j++) {
                if (m1014[j] < 0 || dist[m1014[j]] > dist[i]) {
                    if (j != 31) {
                        memcpy(&m1014[j + 1], &m1014[j], (31 - j) * 4);
                    }
                    m1014[j] = i;
                    break;
                }
            }
            screen.x -= 0.5f * w;
            screen.y -= 0.5f * h;
            float len = screen.x * screen.x + screen.y * screen.y;
            if (nearest > len) {
                nearest = len;
            }
        }
    } else {
        for (int i = 0; i < 32; i++) {
            m1014[i] = i;
        }
    }
    bool windows = true;
    if (lbl_8087F430->m54E4 == 8 && lbl_8087F540 != 0 && lbl_8087F540->fn_80481654() != 0) {
        windows = false;
    }
    if (lbl_8087F9F8 != 0 && lbl_8087F9F8->mA70 != 0 && lbl_8087F9F8->mAim.mMode == 1) {
        windows = false;
    }
    CharaTask* cursor = 0;
    for (int i = 0; i < count; i++) {
        if (windows) {
            bool selected = false;
            if (HasCursorChara_unk() && CursorChara_unk() == mF94[m1014[i]]) {
                selected = true;
            }
            if (!mF94[m1014[i]]->vfBC(GetCursorTarget_unk().mColli)) {
                selected = false;
            }
            if (mDCC < 1 || selected) {
                if (lbl_8087F430->m54E4 != 1) {
                    bool fixed = false;
                    if (lbl_8087F9F8 != 0 && lbl_8087F9F8->mA70 != 0) {
                        fixed = true;
                    }
                    fn_803DCD34(mF94[m1014[i]], i, fixed, selected);
                }
                if (mF94[m1014[i]] != 0 && selected) {
                    cursor = mF94[m1014[i]];
                }
            }
        }
        GameUIWindow_unk* window = static_cast<GameUIWindow_unk*>(mF14[m1014[i]]);
        if (window->IsFlag_unk(4) && window->mFrame > 0.0f) {
            window->mFrame = 0.0f;
        }
    }
    m1140->FreezeTask();
    m1144->FreezeTask();
    m1148->FreezeTask();
    if (lbl_8087F430->m54E4 == 8 && lbl_8087F540 != 0 && lbl_8087F540->fn_80481654() != 0) {
        m1150 = 0;
        m1140->mFrame = 0.0f;
        m1144->mFrame = 0.0f;
        return;
    }
    int state = lbl_8087F430->m54E4;
    if (state != 1 && state != 3 && state != 4 && state != 9 && state != 13 && state != 14 &&
        lbl_8087F430->m56D4 == 0) {
        wchar_t text[0x100];
        if (m1150 != 0) {
            m1154++;
            m1148->MeltTask();
            if (m1154 < 150 && (HomeButtonMenu::sInstance == 0 || HomeButtonMenu::sInstance->m84 != 1) &&
                lbl_8087F0A8->mInput.fn_801231D0(0x30)) {
                m1154 = 150;
            }
            if (m1154 == 150) {
                m1148->mSpeed = -1.0f;
            }
            if (m1154 > 150 && m1148->mFrame <= 1.0f) {
                m1150 = 0;
                m1140->mFrame = 0.0f;
                m1144->mFrame = 0.0f;
            }
            return;
        }
        if (cursor == 0 || !cursor->vfB8(text)) {
            m114C = 0;
            m1150 = 0;
            m1140->mFrame = 0.0f;
            m1144->mFrame = 0.0f;
            return;
        }
        m114C = (int)cursor;
        ButtonUv_unk uv = lbl_8087F0A8->mInput.fn_80124C6C(0x30);
        m1140->SetParam2_unk("btnUv", uv);
        m1140->SetParam2_unk("btnUvMask", uv);
        m1144->SetParam2_unk("btnUv", uv);
        m1144->SetParam2_unk("btnUvMask", uv);
        if (m1140->IsEnd_unk()) {
            m1144->MeltTask();
        } else {
            m1140->MeltTask();
        }
        if (HomeButtonMenu::sInstance != 0 && HomeButtonMenu::sInstance->m84 == 1) {
            return;
        }
        if (lbl_8087F0A8->mInput.fn_801231D0(0x30)) {
            m1150 = 1;
            m1154 = 0;
            m1148->mFrame = 0.0f;
            m1148->mSpeed = 1.0f;
            std::vector<std::basic_string<wchar_t> > lines;
            fn_800E0000(&lines, text, 256.0f, 16.0f, 0.0f, 1, 1, 0);
            for (unsigned int i = 0; i < 5; i++) {
                char name[32];
                sprintf(name, "text%d", i);
                if (i < lines.size()) {
                    SetLayoutText_unk(LineLayout_unk(m1148), name, lines[i].c_str());
                } else {
                    SetLayoutText_unk(LineLayout_unk(m1148), name, L"");
                }
            }
        }
    }
}

// inferred: the view is changing mode (state 2); name invented
static inline bool TacBusy_unk(const TacView* t) {
    return t->m48.mState == 2;
}

// inferred: ring drawn under a character (textures mE34 and mE64); it spins while the tactical view points
// at the character, and `fade` goes up or down by one each frame (0..8) and widens it
// inferred: the state of the view is tested through two const inlines (busy, then idle): one load and two
// compares, as in the original (written directly MWCC folds them; with one inline it reloads)
void GameUI::fn_803DCA84(CharaTask* chara, float* fade) {
    atn::Vector3 pos = ((atn::Matrix3x4*)chara->mMotion.mMtx.m)->GetTrans_unk();
    atn::Vector3 rot(-1.5707964f, 0.0f, 0.0f);
    float radius = chara->m5B0;
    float size = 3.5f * (2.0f * radius);
    pos.y += 6.0f;
    int kind = chara->m5C->m120[2];
    bool selected = false;
    TacView* tac = lbl_8087F9F8;
    if (tac != 0 && tac->mA70 != 0 && !TacBusy_unk(tac) && tac->IsIdle_unk() && tac->m48.m04 == chara &&
        tac->mAim.mMode == 0) {
        selected = true;
    }
    if (selected) {
        rot.y += mDD0;
        *fade += 1.0f;
    } else {
        *fade -= 1.0f;
    }
    *fade = (0.0f > (8.0f < *fade ? 8.0f : *fade)) ? 0.0f : (8.0f < *fade ? 8.0f : *fade);
    unsigned int white = 0xFFFFFF;
    bool linked = false;
    size += *fade;
    if (kind == 2 || kind == 3 || chara->mFlag22 == 1 ||
        (chara->mC58.mD4 != 0 && chara->mC58.mD4->GetLeader_unk() == chara)) {
        linked = true;
    }
    unsigned int rgb = 0x0A0AFF;
    if (chara->mType == 2) {
        rgb = 0xFF3C0A;
    }
    unsigned int color;
    if (linked) {
        color = rgb | 0xFF000000;
        white |= 0xFF000000;
        size *= 1.1f;
    } else {
        color = rgb | 0x80000000;
        white |= 0x20000000;
    }
    if ((lbl_8087F9F8 == 0 || lbl_8087F9F8->mAim.mMode == 0) && lbl_8087F610 == 0) {
        atn::Vector2_unk uv0(0.0f, 0.0f);
        atn::Vector2_unk uv1(1.0f, 1.0f);
        atn::Vector3 scale(size, size, size);
        lbl_8087EEB0->fn_80064AC4(pos, rot, scale, uv0, uv1, white, 0, (int)&mE34, 0, -11.0f);
        lbl_8087EEB0->fn_80064AC4(pos, rot, scale, uv0, uv1, color, 0, (int)&mE64, 0, -10.0f);
    }
}

// inferred: the tactical view cursor is on a target (name invented)
inline bool IsCursorOn_unk(const TacViewSel_unk& sel) {
    return sel.mState != 2;
}

template <class T>
void SetJobIcons_unk(T* window, chr::CharaData_unk* data); // inferred: job and attribute icons

// inferred: fills the window of slot `slot` with `chara` (leader mark, position over the head or in the
// middle of the screen when `selected`, level and skill name); in the tactical view (`tactical`) only the
// window of the character under the cursor is opened
void GameUI::fn_803DCD34(CharaTask* chara, int slot, int tactical, int selected) {
    if (chara != 0) {
        GameUIWindow_unk* window = static_cast<GameUIWindow_unk*>(mF14[m1014[slot]]);
        window->SetValue0_unk("leader", 0.0f);
        window->MeltTask();
        TacView* tac = lbl_8087F9F8;
        if ((IsCursorOn_unk(tac->m48) && tac->IsIdle_unk() && tac->m48.m04 == chara) || tactical == 0) {
            window->mSpeed = 1.0f;
            window->SetValue1_unk("basePoint", 4, slot + 1);
        } else {
            window->mSpeed = -1.0f;
            window->SetValue1_unk("basePoint", 4, slot + 100);
        }
        if (selected == 0) {
            MtxPtr mtx = chara->GetModel_unk()->GetNodeMtx_unk("head");
            atn::Vector3 pos(mtx != 0 ? ((atn::Matrix3x4*)mtx)->GetTrans_unk() : chara->mColli.m48);
            atn::Vector3 screen = fn_8008B964()->GetScreenPosition(pos);
            if (screen.z > 1.0f) {
                screen *= -1.0f;
            }
            window->SetValue1_unk("basePoint", 0, screen.x);
            window->SetValue1_unk("basePoint", 1, screen.y);
        } else {
            atn::GraphicsDevice_unk* gd = lbl_8087EEE0;
            float x = 0.5f * gd->mWidth;
            float y = 0.5f * gd->mHeight;
            window->SetValue1_unk("basePoint", 0, 15.0f + x);
            window->SetValue1_unk("basePoint", 1, y - 15.0f);
        }
        SetJobIcons_unk(window, chara->m5C);
        int level = chara->mStatus.mParamB.m78;
        if (chara->mType == 2) {
            level = chara->mStatus.fn_80133BD8(1);
        }
        if (chara->mStatus.IsState_unk(0x400)) {
            level -= 3;
        }
        window->SetText_unk("name", chara->m60->mName);
        if (lbl_8087F610 == 0 || chara->mFlag22 == 1) {
            window->SetValue0_unk("showLevel", 1.0f);
            window->SetNumber_unk("nowLv", level, 0);
        } else {
            window->SetValue0_unk("showLevel", 0.0f);
            window->SetNumber_unk("nowLv", 0, 0);
        }
        HitInfo_unk* skill = 0;
        if (lbl_8087F610 == 0) {
            if (chara->mStatus.m2CC[0].m[0] != 0) {
                skill = fn_80219E6C(chara->mStatus.m2CC[0].m[0]);
            } else if (chara->m648 != 0) {
                skill = ((Arms*)chara->m648)->fn_80044C30(0);
            }
        }
        if (skill != 0 && skill->mId != 200) {
            window->SetValue0_unk("showSkill", 1.0f);
            window->SetText_unk("jobName", (const wchar_t*)skill->mName);
        } else {
            window->SetValue0_unk("showSkill", 0.0f);
            window->SetText_unk("jobName", L"");
        }
    }
}

// inferred: int layout parameter of a d2anime task by name (name invented)
inline void SetLayoutInt_unk(atn::D2A_Task* task, const char* name, int value) {
    task->mData.m10.fn_801FEEFC(fn_800DC6B4(name), value);
}

extern "C" void fn_803DD90C(atn::D2A_Task* task, int job);
// inferred: job and attribute icons of a character (attribute: UV of the icon, two colours and the blend
// mode); called by game/NewCampPartsStatus
// NONMATCHING: 97.9% - register allocation (the original keeps the task in r31, the strings in r30 and the
// colour anchor in r29; here r29, r31 and r30); tried the order and form of the null checks
extern "C" void fn_803DD160(atn::D2A_Task* task, chr::CharaData_unk* data) {
    if (data == 0 || task == 0) {
        return;
    }
    task->SetLayoutValue_unk("job01", 1.0f);
    task->SetLayoutValue_unk("job02", 0.0f);
    fn_803DD90C(task, data->m120[2]);
    int attr = (signed char)data->m120[0];
    if (attr == 2) {
        task->SetLayoutValue_unk("attr01", 1.0f);
        task->SetParam2_unk("attrUv01ma", atn::Vector4_unk(0.25f, 0.25f, 0.5f, 0.5f));
        task->SetParam2_unk("attrUv01mb", atn::Vector4_unk(0.25f, 0.25f, 0.5f, 0.5f));
        task->SetColor255_unk("attrCol01a", sColorAttrFire_unk);
        task->SetColor255_unk("attrCol01b", sColorAttrBack_unk);
        SetLayoutInt_unk(task, "attrBlend", 0);
    } else if (attr == 1) {
        task->SetLayoutValue_unk("attr01", 1.0f);
        task->SetParam2_unk("attrUv01ma", atn::Vector4_unk(0.5f, 0.25f, 0.75f, 0.5f));
        task->SetParam2_unk("attrUv01mb", atn::Vector4_unk(0.5f, 0.25f, 0.75f, 0.5f));
        task->SetColor255_unk("attrCol01a", sColorAttrIce_unk);
        task->SetColor255_unk("attrCol01b", sColorAttrBack_unk);
        SetLayoutInt_unk(task, "attrBlend", 0);
    } else if (attr == 4) {
        task->SetLayoutValue_unk("attr01", 1.0f);
        task->SetParam2_unk("attrUv01ma", atn::Vector4_unk(0.75f, 0.25f, 1.0f, 0.5f));
        task->SetParam2_unk("attrUv01mb", atn::Vector4_unk(0.75f, 0.25f, 1.0f, 0.5f));
        task->SetColor255_unk("attrCol01a", sColorAttrForest_unk);
        task->SetColor255_unk("attrCol01b", sColorAttrBack_unk);
        SetLayoutInt_unk(task, "attrBlend", 0);
    } else if (attr == 3) {
        task->SetLayoutValue_unk("attr01", 1.0f);
        task->SetParam2_unk("attrUv01ma", atn::Vector4_unk(0.0f, 0.5f, 0.25f, 0.75f));
        task->SetParam2_unk("attrUv01mb", atn::Vector4_unk(0.0f, 0.5f, 0.25f, 0.75f));
        task->SetColor255_unk("attrCol01a", sColorAttrWind_unk);
        task->SetColor255_unk("attrCol01b", sColorAttrBack_unk);
        SetLayoutInt_unk(task, "attrBlend", 0);
    } else if (attr == 5) {
        task->SetLayoutValue_unk("attr01", 1.0f);
        task->SetParam2_unk("attrUv01ma", atn::Vector4_unk(0.0f, 0.25f, 0.25f, 0.5f));
        task->SetParam2_unk("attrUv01mb", atn::Vector4_unk(0.0f, 0.25f, 0.25f, 0.5f));
        task->SetColor255_unk("attrCol01a", sColorAttrHoly_unk);
        task->SetColor255_unk("attrCol01b", sColorAttrBack_unk);
        SetLayoutInt_unk(task, "attrBlend", 0);
    } else if (attr == 6) {
        task->SetLayoutValue_unk("attr01", 1.0f);
        task->SetParam2_unk("attrUv01ma", atn::Vector4_unk(0.5f, 0.5f, 0.75f, 0.75f));
        task->SetParam2_unk("attrUv01mb", atn::Vector4_unk(0.5f, 0.5f, 0.75f, 0.75f));
        task->SetColor255_unk("attrCol01a", sColorAttrDark_unk);
        task->SetColor255_unk("attrCol01b", sColorAttrBack2_unk);
        SetLayoutInt_unk(task, "attrBlend", 3);
    } else if (attr == 7) {
        task->SetLayoutValue_unk("attr01", 1.0f);
        task->SetParam2_unk("attrUv01ma", atn::Vector4_unk(0.75f, 0.5f, 1.0f, 0.75f));
        task->SetParam2_unk("attrUv01mb", atn::Vector4_unk(0.75f, 0.5f, 1.0f, 0.75f));
        task->SetColor255_unk("attrCol01a", sColorAttrStar_unk);
        task->SetColor255_unk("attrCol01b", sColorAttrBack2_unk);
        SetLayoutInt_unk(task, "attrBlend", 3);
    } else {
        task->SetLayoutValue_unk("attr01", 0.0f);
    }
}

// inferred: job icon of a character window (UV of the icon and its colours)
extern "C" void fn_803DD90C(atn::D2A_Task* task, int job) {
    if (job == 4) {
        task->SetParam2_unk("jobUv01ma", atn::Vector4_unk(0.5f, 0.0f, 0.75f, 0.25f));
        task->SetParam2_unk("jobUv01mb", atn::Vector4_unk(0.5f, 0.0f, 0.75f, 0.25f));
        task->SetColor255_unk("jobCol01a", sColorJobArcher_unk);
        task->SetColor255_unk("jobGradation", sColorJobArcher_unk);
    } else if (job == 2) {
        task->SetParam2_unk("jobUv01ma", atn::Vector4_unk(0.0f, 0.0f, 0.25f, 0.25f));
        task->SetParam2_unk("jobUv01mb", atn::Vector4_unk(0.0f, 0.0f, 0.25f, 0.25f));
        task->SetColor255_unk("jobCol01a", sColorJobMagic_unk);
        task->SetColor255_unk("jobGradation", sColorJobMagic_unk);
    } else if (job == 3) {
        task->SetParam2_unk("jobUv01ma", atn::Vector4_unk(0.25f, 0.0f, 0.5f, 0.25f));
        task->SetParam2_unk("jobUv01mb", atn::Vector4_unk(0.25f, 0.0f, 0.5f, 0.25f));
        task->SetColor255_unk("jobCol01a", sColorJobHealer_unk);
        task->SetColor255_unk("jobGradation", sColorJobHealer_unk);
    } else if (job == 1) {
        task->SetParam2_unk("jobUv01ma", atn::Vector4_unk(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetParam2_unk("jobUv01mb", atn::Vector4_unk(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetColor255_unk("jobCol01a", sColorJobSoldier_unk);
        task->SetColor255_unk("jobGradation", sColorJobSoldier_unk);
    } else {
        task->SetParam2_unk("jobUv01ma", atn::Vector4_unk(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetParam2_unk("jobUv01mb", atn::Vector4_unk(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetColor255_unk("jobCol01a", sColorJobOthers_unk);
        task->SetColor255_unk("jobGradation", sColorJobOthers_unk);
    }
}

// inferred: job icon of a d2anime instance by job index (UV of the icon and its colours; 10 jobs)
extern "C" void fn_803DDD54(GameUIInst_unk* inst, int job) {
    switch (job) {
    case 0:
        inst->SetValues2_unk("jobUv01ma", atn::Vector4_unk(0.75f, 0.0f, 1.0f, 0.25f));
        inst->SetValues2_unk("jobUv01mb", atn::Vector4_unk(0.75f, 0.0f, 1.0f, 0.25f));
        inst->SetColor255_unk("jobCol01a", sColorJobSoldier_unk);
        inst->SetColor255_unk("jobGradation", sColorJobSoldier_unk);
        break;
    case 1:
        inst->SetValues2_unk("jobUv01ma", atn::Vector4_unk(0.5f, 0.0f, 0.75f, 0.25f));
        inst->SetValues2_unk("jobUv01mb", atn::Vector4_unk(0.5f, 0.0f, 0.75f, 0.25f));
        inst->SetColor255_unk("jobCol01a", sColorJobArcher_unk);
        inst->SetColor255_unk("jobGradation", sColorJobArcher_unk);
        break;
    case 2:
        inst->SetValues2_unk("jobUv01ma", atn::Vector4_unk(0.25f, 0.5f, 0.5f, 0.75f));
        inst->SetValues2_unk("jobUv01mb", atn::Vector4_unk(0.25f, 0.5f, 0.5f, 0.75f));
        inst->SetColor255_unk("jobCol01a", sColorJobGuard_unk);
        inst->SetColor255_unk("jobGradation", sColorJobGuard_unk);
        break;
    case 3:
        inst->SetValues2_unk("jobUv01ma", atn::Vector4_unk(0.25f, 0.0f, 0.5f, 0.25f));
        inst->SetValues2_unk("jobUv01mb", atn::Vector4_unk(0.25f, 0.0f, 0.5f, 0.25f));
        inst->SetColor255_unk("jobCol01a", sColorJobHealer_unk);
        inst->SetColor255_unk("jobGradation", sColorJobHealer_unk);
        break;
    case 4:
        inst->SetValues2_unk("jobUv01ma", atn::Vector4_unk(0.25f, 0.0f, 0.5f, 0.25f));
        inst->SetValues2_unk("jobUv01mb", atn::Vector4_unk(0.25f, 0.0f, 0.5f, 0.25f));
        inst->SetColor255_unk("jobCol01a", sColorJobReverser_unk);
        inst->SetColor255_unk("jobGradation", sColorJobReverser_unk);
        break;
    case 5:
        inst->SetValues2_unk("jobUv01ma", atn::Vector4_unk(0.25f, 0.25f, 0.5f, 0.5f));
        inst->SetValues2_unk("jobUv01mb", atn::Vector4_unk(0.25f, 0.25f, 0.5f, 0.5f));
        inst->SetColor255_unk("jobCol01a", sColorAttrFire_unk);
        inst->SetColor255_unk("jobGradation", sColorAttrFire_unk);
        break;
    case 6:
        inst->SetValues2_unk("jobUv01ma", atn::Vector4_unk(0.5f, 0.25f, 0.75f, 0.5f));
        inst->SetValues2_unk("jobUv01mb", atn::Vector4_unk(0.5f, 0.25f, 0.75f, 0.5f));
        inst->SetColor255_unk("jobCol01a", sColorAttrIce_unk);
        inst->SetColor255_unk("jobGradation", sColorAttrIce_unk);
        break;
    case 7:
        inst->SetValues2_unk("jobUv01ma", atn::Vector4_unk(0.75f, 0.25f, 1.0f, 0.5f));
        inst->SetValues2_unk("jobUv01mb", atn::Vector4_unk(0.75f, 0.25f, 1.0f, 0.5f));
        inst->SetColor255_unk("jobCol01a", sColorAttrForest_unk);
        inst->SetColor255_unk("jobGradation", sColorAttrForest_unk);
        break;
    case 8:
        inst->SetValues2_unk("jobUv01ma", atn::Vector4_unk(0.0f, 0.5f, 0.25f, 0.75f));
        inst->SetValues2_unk("jobUv01mb", atn::Vector4_unk(0.0f, 0.5f, 0.25f, 0.75f));
        inst->SetColor255_unk("jobCol01a", sColorAttrWind_unk);
        inst->SetColor255_unk("jobGradation", sColorAttrWind_unk);
        break;
    case 9:
        inst->SetValues2_unk("jobUv01ma", atn::Vector4_unk(0.0f, 0.25f, 0.25f, 0.5f));
        inst->SetValues2_unk("jobUv01mb", atn::Vector4_unk(0.0f, 0.25f, 0.25f, 0.5f));
        inst->SetColor255_unk("jobCol01a", sColorAttrHoly_unk);
        inst->SetColor255_unk("jobGradation", sColorAttrHoly_unk);
        break;
    default:
        inst->SetValues2_unk("jobUv01ma", atn::Vector4_unk(0.75f, 0.0f, 1.0f, 0.25f));
        inst->SetValues2_unk("jobUv01mb", atn::Vector4_unk(0.75f, 0.0f, 1.0f, 0.25f));
        inst->SetColor255_unk("jobCol01a", sColorJobOthers_unk);
        inst->SetColor255_unk("jobGradation", sColorJobOthers_unk);
        break;
    }
}

// inferred: glyphs of the buttons in the button texture (name and UV rect; .data 0x8078BE68, the rects are set
// by the static initializer); names invented
struct GameUIButtonGlyph_unk {
    wchar_t mName[4];
    atn::Vector4_unk mUv;
};
static GameUIButtonGlyph_unk sButtonGlyphs_unk[20] = {
    {L"A", atn::Vector4_unk(0.0f, 0.0f, 0.25f, 0.25f)},
    {L"B", atn::Vector4_unk(0.25f, 0.0f, 0.5f, 0.25f)},
    {L"C", atn::Vector4_unk(0.0f, 0.25f, 0.25f, 0.5f)},
    {L"Z", atn::Vector4_unk(0.75f, 0.0f, 1.0f, 0.25f)},
    {L"1", atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {L"2", atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {L"+", atn::Vector4_unk(0.5f, 0.25f, 0.75f, 0.5f)},
    {L"-", atn::Vector4_unk(0.5f, 0.0f, 0.75f, 0.25f)},
    {L"", atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {L"", atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {L"", atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {L"", atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {L"a", atn::Vector4_unk(0.0f, 0.5f, 0.25f, 0.75f)},
    {L"b", atn::Vector4_unk(0.25f, 0.25f, 0.5f, 0.5f)},
    {L"x", atn::Vector4_unk(0.5f, 0.75f, 0.75f, 1.0f)},
    {L"y", atn::Vector4_unk(0.5f, 0.5f, 0.75f, 0.75f)},
    {L"L", atn::Vector4_unk(0.0f, 0.75f, 0.25f, 1.0f)},
    {L"R", atn::Vector4_unk(0.25f, 0.75f, 0.5f, 1.0f)},
    {L"ZL", atn::Vector4_unk(0.75f, 0.5f, 1.0f, 0.75f)},
    {L"ZR", atn::Vector4_unk(0.25f, 0.5f, 0.5f, 0.75f)},
};
// inferred: button help entries (0x1C bytes): flag, icon kind, message id and UV rect (GameUI::fn_803E3468);
// names invented
struct GameUIButtonHelp_unk {
    int m00;
    int mIcon;
    int mMsg;
    atn::Vector4_unk mUv;
};
static GameUIButtonHelp_unk sButtonHelp_unk[18] = {
    {0, 1, 0xB5, atn::Vector4_unk(0.0f, 0.0f, 0.25f, 0.125f)},
    {0, 1, 0xB6, atn::Vector4_unk(0.25f, 0.125f, 0.5f, 0.25f)},
    {0, 0, 0xB7, atn::Vector4_unk(0.5f, 0.0f, 0.75f, 0.125f)},
    {0, 0, 0xB8, atn::Vector4_unk(0.25f, 0.0f, 0.5f, 0.125f)},
    {0, 0, 0xB9, atn::Vector4_unk(0.75f, 0.0f, 1.0f, 0.125f)},
    {0, 0, 0xBA, atn::Vector4_unk(0.5f, 0.0f, 0.75f, 0.125f)},
    {0, 6, 0xBB, atn::Vector4_unk(0.0f, 0.125f, 0.25f, 0.25f)},
    {0, 0, 0xBC, atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 7, 0xBD, atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 0, 0xBF, atn::Vector4_unk(0.25f, 0.375f, 0.5f, 0.5f)},
    {0, 4, 0xC0, atn::Vector4_unk(0.5f, 0.125f, 0.75f, 0.25f)},
    {0, 4, 0xC2, atn::Vector4_unk(0.5f, 0.25f, 0.75f, 0.375f)},
    {1, 5, 0xC4, atn::Vector4_unk(0.25f, 0.375f, 0.5f, 0.5f)},
    {0, 3, 0xC8, atn::Vector4_unk(0.75f, 0.25f, 1.0f, 0.375f)},
    {0, 4, 0xC9, atn::Vector4_unk(0.5f, 0.125f, 0.75f, 0.25f)},
    {0, 2, 0xCA, atn::Vector4_unk(0.5f, 0.5f, 0.75f, 0.625f)},
    {0, 6, 0xCB, atn::Vector4_unk(0.75f, 0.5f, 1.0f, 0.625f)},
    {0, 3, 0xCC, atn::Vector4_unk(0.75f, 0.25f, 1.0f, 0.375f)},
};
static GameUIButtonHelp_unk sButtonHelp2_unk[23] = {
    {0, 0, 0xCD, atn::Vector4_unk(0.0f, 0.125f, 0.25f, 0.25f)},
    {0, 6, 0xCE, atn::Vector4_unk(0.75f, 0.125f, 1.0f, 0.25f)},
    {0, 6, 0xCF, atn::Vector4_unk(0.0f, 0.125f, 0.25f, 0.25f)},
    {0, 5, 0xD0, atn::Vector4_unk(0.75f, 0.375f, 1.0f, 0.5f)},
    {0, 6, 0xD1, atn::Vector4_unk(0.25f, 0.375f, 0.5f, 0.5f)},
    {0, 7, 0xD2, atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 0xD3, atn::Vector4_unk(0.0f, 0.5f, 0.25f, 0.625f)},
    {0, 6, 0xD4, atn::Vector4_unk(0.25f, 0.5f, 0.5f, 0.625f)},
    {0, 6, 0xD5, atn::Vector4_unk(0.0f, 0.25f, 0.25f, 0.375f)},
    {0, 6, 0xD6, atn::Vector4_unk(0.0f, 0.375f, 0.25f, 0.5f)},
    {0, 6, 0xD7, atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 0xD8, atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 0xD9, atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 0xDA, atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 8, 0xDB, atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 0xDC, atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 0xDD, atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 0xDE, atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 0xDF, atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 5, 0xE0, atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 5, 0xE1, atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 0xE2, atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 0xBA, atn::Vector4_unk(0.0f, 0.0f, 0.0f, 0.0f)},
};

// inferred: the hit of the bullet is read in place (not through SkillEffect::GetHit_unk: one inline level
// less gives the hit the lowest saved register, as in the original)
void GameUI::fn_803DE648() {
    if (mDC8 == 0) {
        return;
    }
    float width = lbl_8087EEE0->mWidth;
    float height = lbl_8087EEE0->mHeight;
    for (int i = 0; i < 8; i++) {
        m10D4[i] = 0;
        m10B4[i]->mFlags |= 4;
    }
    if (mDCC >= 1) {
        for (int i = 0; i < 8; i++) {
            m1094[i] = 0.0f;
        }
        return;
    }
    float limit = 15.0f;
    int count = 0;
    for (unsigned int i = 0; i < 32; i++) {
        if (count >= 8) {
            break;
        }
        SkillEffect* bullet = lbl_8087F9E8->GetBullet_unk(i);
        HitInfo_unk* hit = bullet->m04;
        if (bullet->fn_8059A264()) {
            hit = bullet->GetOwnHit_unk();
        }
        if (bullet->IsActive_unk() && hit != 0 && hit->fn_8021A9CC() && bullet->m5C * bullet->m28 >= limit &&
            (signed char)hit->m02 != 4 && (signed char)hit->m02 != 0) {
            m10D4[count++] = bullet;
        }
    }
    for (int i = 0; i < count; i++) {
        fn_803DE89C(m10D4[i], i);
    }
}

// inferred: the leader (first) of a character manager (name invented)
static inline PlayerTask* LeaderOf_unk(CharaManager<PlayerTask>* manager) {
    return manager->mHead;
}

// inferred: marker `index` of a skill effect: shown near the centre (tactical view or the leader), at the
// head of its owner (or the centre of its collision), with the name of the skill and of its link
// inferred: head position of a character (as in game/GameCamera.cpp)
static inline const atn::Vector3& HeadOf_unk(const CharaTask* chara) {
    return chara->mF6C;
}

// inferred: point aimed by the tactical view (name invented)
static inline const atn::Vector3& AimPointOf_unk(const GameCamera& camera) {
    return camera.m8A4;
}

void GameUI::fn_803DE89C(SkillEffect* bullet, int index) {
    if (bullet == 0) {
        return;
    }
    bool near = false;
    PlayerTask* player = LeaderOf_unk(lbl_8087F8A0);
    atn::Vector3 center(0.0f, 0.0f, 0.0f);
    bool hasCenter = false;
    GameTask* field = lbl_8087F430;
    if (field != 0) {
        if (lbl_8087F9F8->mAim.mMode == 1) {
            center = AimPointOf_unk(field->mCamera);
            hasCenter = true;
        } else if (field->mCamera.m7FC == 7) {
            center = HeadOf_unk(player);
            hasCenter = true;
        } else if (field->mCamera.m7FC == 5 && lbl_8087F610 != 0 && player->m55C == 6 && player->m560 == 13) {
            center = HeadOf_unk(player);
            hasCenter = true;
        }
    }
    if (hasCenter) {
        float radius = bullet->m5C * bullet->m28;
        atn::Sphere sphere(bullet->m10, radius);
        float r = 6.0f + sphere.mRadius;
        if ((sphere.mCenter - center).LengthSq_unk() < r * r) {
            near = true;
        }
    }
    if (near) {
        m10B4[index]->MeltTask();
        m10B4[index]->SetSpeed_unk(1.0f);
        m10B4[index]->SetValue1_unk("base_point", 4, index + 1);
    } else {
        m10B4[index]->MeltTask();
        m10B4[index]->SetSpeed_unk(-1.0f);
        m10B4[index]->SetValue1_unk("base_point", 4, index + 100);
    }
    atn::Vector3 pos = bullet->m10;
    HitInfo_unk* hit = bullet->GetHit_unk();
    if (bullet->m08 != 0 && hit != 0 && (hit->mAC & 0x100000) == 0x100000) {
        MtxPtr mtx = bullet->m08->GetModel_unk()->GetNodeMtx_unk("head");
        pos = mtx != 0 ? ((atn::Matrix3x4*)mtx)->GetTrans_unk() : bullet->m08->GetColli_unk()->m48;
    }
    atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(pos);
    if (screen.x < -200.0f || 1000.0f < screen.x || screen.y < -200.0f || 1000.0f < screen.y ||
        screen.z > 1.0f || screen.z < 0.0f) {
        m10B4[index]->FreezeTask();
        return;
    }
    m10B4[index]->SetValue1_unk("base_point", 0, screen.x);
    m10B4[index]->SetValue1_unk("base_point", 1, screen.y);
    HitInfo_unk* skill = bullet->GetHit_unk();
    if (skill != 0) {
        switch (skill->mId) {
        case 7:
        case 10:
        case 13:
        case 16:
        case 17:
        case 18:
        case 20:
        case 0x6D8:
        case 0x4EF8:
            skill = fn_80219E6C(30001);
            break;
        }
        if (skill->mId == 0x4EF9) {
            skill = fn_80219E6C(30002);
        }
        m10B4[index]->SetText_unk("skill_name", (const wchar_t*)skill->mName);
    }
    const wchar_t* link = fn_803DF2DC(bullet);
    GameUIColor_unk color = fn_803DF138(bullet);
    m10B4[index]->SetColor_unk("backColor01", 255.0f * color.r, 255.0f * color.g, 255.0f * color.b);
    m10B4[index]->SetColor_unk("backColor02", 255.0f * color.r, 255.0f * color.g, 255.0f * color.b);
    m10B4[index]->SetColor_unk("backColor03", 255.0f * color.r, 255.0f * color.g, 255.0f * color.b);
    m10B4[index]->SetColor_unk("backColor04", 255.0f * color.r, 255.0f * color.g, 255.0f * color.b);
    m10B4[index]->SetText_unk("link_name", link);
}

void GameUI::fn_803DEE24(SkillEffect* bullet, GameUIColor_unk* add, GameUIColor_unk* mul) {
    *add = GameUIColor_unk(0.0f, 0.0f, 0.0f, 1.0f);
    *mul = GameUIColor_unk(100, 100, 100, 255);
    if (bullet != 0 && bullet->m08 != 0) {
        HitInfo_unk* hit = bullet->GetHit_unk();
        if (bullet->m08->mType == 2) {
            if (hit->fn_8021A984()) {
                *mul = m26C8;
                *add = m26B8;
            }
        } else if (hit->fn_8021A984()) {
            *mul = m26D8;
            *add = GameUIColor_unk(1.0f, 1.0f, 1.0f, 1.0f);
        } else if (hit->m74[0] > 0.0f) {
            *mul = m26E8;
            *add = GameUIColor_unk(1.0f, 1.0f, 1.0f, 1.0f);
        } else if (hit->m74[1] > 0.0f) {
            *mul = m26F8;
            *add = GameUIColor_unk(1.0f, 1.0f, 1.0f, 1.0f);
        } else if (hit->m74[3] > 0.0f) {
            *mul = m2708;
            *add = GameUIColor_unk(1.0f, 1.0f, 1.0f, 1.0f);
        } else if (hit->m74[4] > 0.0f) {
            *mul = m2718;
            *add = GameUIColor_unk(1.0f, 1.0f, 1.0f, 1.0f);
        } else {
            *mul = GameUIColor_unk(250, 150, 90, 255);
            *add = GameUIColor_unk(1.0f, 1.0f, 1.0f, 1.0f);
        }
    }
}

// inferred: colour of the marker of a skill effect (by the kind of its hit data)
GameUIColor_unk GameUI::fn_803DF138(SkillEffect* bullet) {
    if (bullet != 0 && bullet->m08 != 0 && bullet->m08->mType != 2) {
        HitInfo_unk* hit = bullet->GetHit_unk();
        if (hit->fn_8021A984()) {
            return GameUIColor_unk(220, 220, 200, 255);
        }
        if (hit->m74[0] > 0.0f) {
            return GameUIColor_unk(250, 150, 90, 255);
        }
        if (hit->m74[1] > 0.0f) {
            return GameUIColor_unk(140, 170, 220, 255);
        }
        if (hit->m74[3] > 0.0f) {
            return GameUIColor_unk(60, 100, 70, 255);
        }
        if (hit->m74[4] > 0.0f) {
            return GameUIColor_unk(250, 240, 130, 255);
        }
        return GameUIColor_unk(250, 150, 90, 255);
    }
    return GameUIColor_unk(40, 40, 40, 255);
}

const wchar_t* GameUI::fn_803DF2DC(SkillEffect* bullet) {
    HitInfo_unk* hit = 0;
    if (bullet != 0) {
        hit = bullet->GetHit_unk();
    }
    if (bullet != 0 && bullet->m08 != 0 && bullet->m08->mType != 2) {
        switch (hit->mId) {
        case 0x4EEC:
            return lbl_8087F1E4->Get_unk(0x253);
        case 0x4EED:
            return lbl_8087F1E4->Get_unk(0x25D);
        case 0x4EEF:
            return lbl_8087F1E4->Get_unk(0x255);
        case 0x4EF0:
            return lbl_8087F1E4->Get_unk(0x25F);
        case 0x4EF2:
            return lbl_8087F1E4->Get_unk(0x257);
        case 0x4EF3:
        case 0x4FD0:
            return lbl_8087F1E4->Get_unk(0x261);
        case 0x4EE9:
            return lbl_8087F1E4->Get_unk(0x259);
        case 0x4EEA:
        case 0x4FC9:
            return lbl_8087F1E4->Get_unk(0x263);
        case 0x4EF8:
            return lbl_8087F1E4->Get_unk(0x251);
        case 0x4EF9:
            return lbl_8087F1E4->Get_unk(0x25B);
        default:
            if (hit->fn_8021A984()) {
                return lbl_8087F1E4->Get_unk(0x251);
            }
            break;
        }
    }
    if (bullet != 0 && hit != 0 && (hit->mAC & 0x40) == 0x40) {
        return lbl_8087F1E4->Get_unk(0x265);
    }
    if (hit != 0 && (hit->mAC & 0x100000) == 0x100000) {
        return lbl_8087F1E4->Get_unk(0x269);
    }
    return lbl_8087F1E4->Get_unk(0x267);
}

// inferred: the original calls it with bl from fn_803D164C (MWCC would inline it there)
__declspec(noinline) void GameUI::fn_803DF5B4() {
    m2F0.mSize = 0;
    for (int i = 0; i < 6; i++) {
        mB0[i].m00 = 0;
        mB0[i].m08 = 0;
    }
    fn_803DF648(0);
    for (unsigned int i = 0; i < m2F0.mSize; i++) {
        m2F0.mData[i]->m00 = 20;
    }
}

extern "C" int fn_80219558(int id); // inferred: party member of a character id (negative for the others)

// inferred: order of the HUD windows of the characters: the party members first (by member), then the
// others by character id (name invented)
struct GameUIWindowLess_unk {
    bool operator()(GameUIElem60_unk* a, GameUIElem60_unk* b) const {
        int ka = fn_80219558(((CharaTask*)a->m08)->m50);
        int kb = fn_80219558(((CharaTask*)b->m08)->m50);
        if (ka < 0 && kb >= 0) {
            return false;
        }
        if (ka >= 0 && kb < 0) {
            return true;
        }
        if (ka < 0 && kb < 0) {
            return ((CharaTask*)a->m08)->m50 < ((CharaTask*)b->m08)->m50;
        }
        return ka < kb;
    }
};

template <class T>
inline void GameUISwap_unk(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
template <class T>
struct GameUIRef_unk {
    typedef T& type;
};
template <class T>
struct GameUIRef_unk<T&> {
    typedef T& type;
};

// inferred: median of three of the quicksort below (MSL __sort; see game/CharaTask.cpp)
template <class T, class Compare>
void GameUIMedian3_unk(T* a, T* b, T* c, Compare& comp) {
    bool ca = !comp(*c, *a);
    bool bc = !comp(*b, *c);
    if (ca && bc) {
        return;
    }
    if (!ca && !bc) {
        GameUISwap_unk(*a, *b);
    } else {
        if (comp(*b, *a)) {
            GameUISwap_unk(*a, *b);
        }
        if (ca) {
            GameUISwap_unk(*b, *c);
        } else {
            GameUISwap_unk(*a, *c);
        }
    }
}

template <class T, class Compare>
inline T* GameUIMinElement_unk(T* first, T* last, Compare& comp) {
    T* it;
    T* result = first;
    if (first != last) {
        for (it = first + 1; it != last; it++) {
            T best = *result;
            if (comp(*it, best)) {
                result = it;
            }
        }
    }
    return result;
}

// inferred: the min_element above reads *result into a local (the original keeps *it in r28, *result in r29)
// inferred: MSL __sort of the HUD windows (quicksort with a selection sort below 21 elements; the pivots
// move with a counter of each instantiation, lbl_8087DEF0 and lbl_8087DEF4); as game/GameTask.cpp
template <class T, class Compare>
void GameUISort_unk(T* first, T* last, Compare comp) {
    typedef typename GameUIRef_unk<Compare>::type CompareRef;
    static int sOffset = -4;
    while (true) {
        int n = last - first;
        if (n <= 1) {
            return;
        }
        if (n <= 20) {
            if (first != last) {
                for (; first != last - 1; first++) {
                    T* min = GameUIMinElement_unk(first, last, comp);
                    if (min != first) {
                        GameUISwap_unk(*min, *first);
                    }
                }
            }
            return;
        }
        T* a = first + (n / 4 + sOffset % 5);
        if (++sOffset >= 5) {
            sOffset = -4;
        }
        int n3 = n * 3 / 4;
        T* b = first + (n3 + sOffset % 5);
        if (++sOffset >= 5) {
            sOffset = -4;
        }
        T* i;
        T* j;
        T* pivot = last - 1;
        GameUIMedian3_unk(a, b, pivot, comp);
        i = first;
        j = pivot;
        while (comp(*i, *pivot)) {
            i++;
        }
        while (i != --j && !comp(*j, *pivot)) {
        }
        if (i < j) {
            GameUISwap_unk(*i, *j);
            i++;
            while (true) {
                while (comp(*i, *pivot)) {
                    i++;
                }
                while (!comp(*--j, *pivot)) {
                }
                if (i >= j) {
                    break;
                }
                GameUISwap_unk(*i, *j);
                i++;
            }
        }
        if (i == first) {
            T* back = last - 1;
            GameUISwap_unk(*i, *pivot);
            i++;
            if (!comp(*first, *back)) {
                while (i != last && !comp(*first, *i)) {
                    i++;
                }
                if (i < back) {
                    GameUISwap_unk(*i, *back);
                }
            }
            j = back;
            if (i < j) {
                while (true) {
                    while (!comp(*first, *i)) {
                        i++;
                    }
                    while (comp(*first, *--j)) {
                    }
                    if (i >= j) {
                        break;
                    }
                    GameUISwap_unk(*i, *j);
                    i++;
                }
            }
            first = i;
        } else if (i - first < last - i) {
            GameUISort_unk<T, CompareRef>(first, i, comp);
            first = i;
        } else {
            GameUISort_unk<T, CompareRef>(i, last, comp);
            last = i;
        }
    }
}

// inferred: window of a character, else the first free one (name invented)
inline GameUIElem60_unk* GameUIFindWindow_unk(GameUIElem60_unk* windows, CharaTask* c) {
    for (int k = 0; k < 6; k++) {
        if ((CharaTask*)windows[k].m08 == c) {
            return &windows[k];
        }
    }
    for (int k = 0; k < 6; k++) {
        if (windows[k].m08 == 0) {
            return &windows[k];
        }
    }
    return 0;
}

// inferred: gives a HUD window (mB0) to each friend (up to 6) and, in multiplayer, to each player of the same
// side, frees the windows of the characters that left and sorts the active windows (m2F0)
// inferred: typed reference to the session (the loop over its players reloads it, and its count through the
// size of MP::Manager2::mPlayers)
static inline MP::Manager2*& SessionRef_unk() { return *(MP::Manager2**)&lbl_8087F610; }

void GameUI::fn_803DF648(int arg) {
    FixedArray_unk<CharaTask*, 6> list;
    for (CharaTask* c = FriendManager::sInstance->fn_8036554C(); c != 0; c = ((PlayerTask*)c)->mNext) {
        if ((!c->IsFlag_unk(4) || c->m55C == 8) && !c->IsFlag54C_unk(0x2000) && c->mC54 != 0 &&
            0 < c->GetInfo_unk()->mIcon && c->GetInfo_unk()->mIcon <= 26) {
            list.PushBack_unk(c);
            if (list.full()) {
                break;
            }
        }
    }
    if (lbl_8087F610 != 0) {
        for (int i = 0; i < (int)lbl_8087F610->mPlayers.size(); i++) {
            MP::Manager2* session = SessionRef_unk();
            PPPlayer_unk* p = session->GetPlayer_unk(i);
            if (p != session->fn_804EB870() && p->mRef.mChara != 0 && p->mFlags.mActive == 1 && lbl_8087F8A0 != 0 &&
                lbl_8087F8A0->mHead != 0 && lbl_8087F8A0->mHead->fn_8016F3D0(p->mRef.mChara, 1)) {
                list.PushBack_unk(p->mRef.mChara);
            }
        }
    }
    for (unsigned int i = 0; i < m2F0.mSize; i++) {
        GameUIElem60_unk* e = m2F0.mData[i];
        e->m04 = 0;
        for (unsigned int j = 0; j < list.mSize; j++) {
            if (list.mData[j] == (CharaTask*)e->m08) {
                e->m04 = 1;
            }
        }
    }
    for (unsigned int j = 0; j < list.mSize; j++) {
        GameUIElem60_unk* e = GameUIFindWindow_unk(mB0, list.mData[j]);
        if (e != 0) {
            e->m08 = (int)list.mData[j];
            e->m04 = 1;
        }
    }
    m2F0.mSize = 0;
    for (int i = 0; i < 6; i++) {
        if (mB0[i].m08 != 0) {
            m2F0.PushBack_unk(&mB0[i]);
        }
    }
    GameUISort_unk(m2F0.begin(), m2F0.end(), GameUIWindowLess_unk());
}

void GameUI::fn_803E0D4C() {
    m50.Reset_unk();
}

// inferred: rewinds the d2anime instances of m318 (the check of the element pointer is in the original)
void GameUI::fn_803E0D84() {
    for (int i = 0; i < 6; i++) {
        m318[i].m1C = -1;
        for (int j = 0; j < 5; j++) {
            GameUIElem20_unk* e = &m318[i];
            if (e != 0) {
                m318[i].mInst[j]->mFrame = 0.0f;
            }
        }
    }
    ClearListEntries_unk(m30C);
}

extern "C" ChaseManager* lbl_8087F098;
extern "C" HitInfo_unk* fn_80219344(CharaTask* chara, int kind); // inferred: skill of a kind of a party member
// inferred: magic points of a character as a rate (name invented)
inline float GetMpRate_unk(CharaTask* c) {
    return c->mStatus.mParamB.m88 > 0 ? c->mStatus.m08 / (float)c->mStatus.mParamB.m88 : 0.0f;
}

// inferred: tests of the party windows (names invented): the two levels of each one, the tested values passed by
// value and the count of IsLed_unk give the registers of the original (each flag before the word it tests)
static inline bool IsNoMp_unk(MP::Manager2* mp) {
    return mp == 0;
}
static inline bool IsLed_unk(Arms* arms, int flag25) {
    bool r = false;
    if (arms != 0 && flag25 == 0) {
        r++;
    }
    return r;
}
static inline bool IsPartyShown1_unk(int forced, CharaTask* first, int flag25) {
    bool r = true;
    if (forced == 0 && !IsLed_unk(first->m648, flag25)) {
        r = false;
    }
    return r;
}
static inline bool IsPartyShown_unk(int forced, CharaTask* first, int flag25) {
    return IsPartyShown1_unk(forced, first, flag25);
}
static inline bool IsWindowShown1_unk(int forced, CharaTask* first, int flag25) {
    bool r = true;
    if (!IsPartyShown_unk(forced, first, flag25) && IsNoMp_unk(lbl_8087F610)) {
        r = false;
    }
    return r;
}
static inline bool IsWindowShown_unk(int forced, CharaTask* first, int flag25) {
    return IsWindowShown1_unk(forced, first, flag25);
}
static inline bool IsCameraOn_unk(int mode) {
    bool r = true;
    if (mode == 6 && IsNoMp_unk(lbl_8087F610)) {
        r = false;
    }
    return r;
}
static inline bool IsVisible1_unk(GameTask* field, bool hasJob) {
    bool r = false;
    if (hasJob && IsCameraOn_unk(field->mCamera.m7FC)) {
        r = true;
    }
    return r;
}
static inline bool IsVisible_unk(GameTask* field, bool hasJob) {
    return IsVisible1_unk(field, hasJob);
}
static inline void SetUv_unk(atn::Vector4_unk& d, const atn::Vector4_unk& s) {
    d = s;
}
static inline float SafeRate_unk(float a, float b) {
    return a / (1e-5f + b);
}
static inline int Lives_unk(CharaTask* c) {
    int n = c->mStatus.m300;
    if (0.0f == c->mStatus.m04) {
        n--;
        if (n > 0) {
            return n;
        }
        n = 0;
    }
    return n;
}
static inline bool IsPositive_unk(float x) {
    return x > 0.0f;
}
// inferred: party window `index` of a character (-1: the leader): name, level, hit points (the shown value
// follows the real one over 20 frames), experience, magic points, the time bar, the face of its job and the
// level-up and lives marks; static: the original takes the character in r3 (no this)
// The rate of the chant is computed and left unused, as in the original (its fcmpo is followed by no use of
// f3: no missing panel)
void GameUI::fn_803E0E10(CharaTask* chara, GameUIElem60_unk* window, int index) {
    if (lbl_8087F610 != 0 && (lbl_8087F610->m50C != 0 || lbl_8087F610->mStateVar.mValue != 30)) {
        return;
    }
    GameTask* field = lbl_8087F430;
    int show = 1;
    int tutorial = ((GameTask*)field)->fn_80370174(0x69);
    CharaTask* first = lbl_8087F8A0 != 0 ? (CharaTask*)lbl_8087F8A0->mHead : 0;
    int forced = lbl_8087F430->m5660;
    int flag25 = lbl_8087F430->fn_80370174(0x25);
    if (tutorial == 1) {
        if (index != -1 && first != 0) {
            show = 0;
            if (IsPartyShown_unk(forced, first, flag25)) {
                show = 1;
            }
        }
    } else if (tutorial != 2 && (lbl_8087F098 == 0 || lbl_8087F098->mState == 0) && first != 0) {
        show = 0;
        if (IsWindowShown_unk(forced, first, flag25)) {
            show = 1;
        }
    }
    int job = chara->m60->mIcon;
    bool hasJob = false;
    if (show != 0 && 0 < job && job <= 26) {
        hasJob = true;
    }
    bool visible = IsVisible_unk(field, hasJob);
    int on = 0;
    if (visible && lbl_8087F0A8->mUI.mShowPlayerUI != 0) {
        on = 1;
    }
    int lives = Lives_unk(chara);
    int hp = (int)chara->mStatus.m04;
    if (window->m34 != chara->mStatus.mParamB.m84) {
        window->m50 = 0;
        window->m48 = 0;
    } else if (chara->mStatus.mParamB.m8C >= 0.0f && (float)(window->m30 - hp) >= 1.0f) {
        window->m50 = 1;
        window->m48 = 20;
        window->m0C->Rewind_unk();
    } else if (chara->mStatus.mParamB.m8C <= 0.0f && (float)(hp - window->m30) >= 1.0f) {
        window->m50 = 0;
        window->m48 = 20;
        window->m0C->Rewind_unk();
    }
    window->m34 = chara->mStatus.mParamB.m84;
    window->m30 = hp;
    if (window->m48 > 0) {
        window->m48--;
        float goal = hp;
        float now = window->m38;
        window->m38 = (int)(0.15f * (goal - now) + now);
    } else {
        window->m38 = hp;
    }
    window->m3C = (float)window->m38 / (float)chara->mStatus.mParamB.m84;
    if (window->m14 != 0) {
        int frames = lives <= 0 ? 20 : 15;
        if (window->m40 > chara->mStatus.m224) {
            if (window->m40 - chara->mStatus.m224 != 1) {
                window->m4C = 0;
            } else {
                window->m4C = frames;
            }
        } else if (window->m5C > lives) {
            window->m4C = frames;
        } else if (window->m4C <= 0) {
            window->m4C = 0;
        }
        window->m40 = chara->mStatus.m224;
        window->m5C = lives;
    }
    HitInfo_unk* skill;
    if (chara->fn_8016E484() != 0) {
        skill = fn_80219344(chara, 5);
    } else {
        skill = chara->mStatus.m2CC[3].m[0] > 0 ? fn_80219E6C(chara->mStatus.m2CC[3].m[0]) : 0;
    }
    float frame;
    float tp = 1.0f < chara->mStatus.m228 ? 1.0f : chara->mStatus.m228;
    if (on != 0 && (tp >= 1.0f || IsPositive_unk(chara->mStatus.m2F4))) {
        window->m10->MeltTask();
    }
    window->m44 = tp;
    int count = 0 > (5 < chara->mStatus.m224 ? 5 : chara->mStatus.m224)
                    ? 0
                    : (5 < chara->mStatus.m224 ? 5 : chara->mStatus.m224);
    bool noFlag;
    int exp = chara->mStatus.m1A8.mExp;
    int need = exp + chara->mStatus.fn_8012B028();
    float expRate = (float)exp / (float)need;
    float join = (float)window->m00 / 20.0f;
    int mp = fn_80219344(chara, 1) != 0;
    noFlag = true;
    if (lbl_8087F430 != 0 && lbl_8087F430->fn_80370174(0x88) != 0) {
        noFlag = false;
    }
    mp |= noFlag;
    float chant = 0.0f;
    if (chara->m55C == 6 && !(chara->m560 != 29 && chara->m560 != 30)) {
        float max = chara->mFBC;
        float now = chara->mFB8;
        chant = now / max;
    }
    chant = 1.0f < chant ? 1.0f : chant;
    if (on == 0) {
        return;
    }
    atn::D2A_DrawRect base;
    if (window->m0C != 0) {
        window->m0C->SetValue0_unk("line", (float)index);
        window->m0C->SetValue0_unk("join", join);
        base = window->m0C->GetRect_unk("base_point");
        window->m0C->MeltTask();
        window->m0C->SetText_unk("chara_name", (const wchar_t*)chara->m60->mShortName);
        window->m0C->SetValue0_unk("hpRate", window->m3C);
        window->m0C->SetValue0_unk("expRate", expRate);
        window->m0C->SetNumber_unk("nowLv", chara->mStatus.mParamB.m78, 0);
        window->m0C->SetNumber_unk("maxLv", chara->mStatus.mParamA.m78, 0);
        window->m0C->SetNumber_unk("nowHP", window->m38, 0);
        window->m0C->SetNumber_unk("maxHP", chara->mStatus.mParamB.m84, 0);
        if (lbl_8087F610 != 0) {
            window->m0C->SetText_unk("nowLv", L"");
            window->m0C->SetText_unk("string0016", L"");
        }
        if (chara->mStatus.mParamB.m8C > 0.0f && window->m3C < 1.0f) {
            window->m0C->SetValue0_unk("heal", 1.0f);
            window->m0C->SetColor_unk("flashColor", 255.0f, 255.0f, 255.0f);
        } else {
            if (window->m48 > 0) {
                window->m0C->SetValue0_unk("heal", 1.0f);
            } else {
                window->m0C->SetValue0_unk("heal", 0.0f);
            }
            if (window->m50 != 0) {
                window->m0C->SetColor_unk("flashColor", 255.0f, 0.0f, 0.0f);
            } else {
                window->m0C->SetColor_unk("flashColor", 0.0f, 255.0f, 0.0f);
            }
        }
        if (chara->mStatus.IsState_unk(0x20)) {
            window->m0C->SetColor_unk("faceColor", 0xFFC83C14);
        } else {
            window->m0C->SetColor_unk("faceColor", 0xFFFFFFFF);
        }
        atn::Vector4_unk uv(0.0f, 0.0f, 0.125f, 0.25f);
        if (0 < job && job <= 26) {
            SetUv_unk(uv, atn::Vector4_unk(0.125f * (float)(job % 8), 0.25f * (float)(job / 8), 0.125f * (float)(job % 8 + 1),
                            0.25f * (float)(job / 8 + 1)));
        }
        window->m0C->SetValues2_unk("faceUV", uv);
        window->m0C->SetValues2_unk("faceMUV", uv);
        if (skill != 0 && skill->mId > 0 && lbl_8087F610 == 0) {
            window->m0C->SetValue0_unk("tpBarOn", 1.0f);
            if (IsPositive_unk(chara->mStatus.m2F4)) {
                window->m0C->SetValue0_unk("tpRate", SafeRate_unk(chara->mStatus.m2F4, chara->mStatus.m2F8));
            } else {
                window->m0C->SetValue0_unk("tpRate", tp);
            }
        } else {
            window->m0C->SetValue0_unk("tpBarOn", 0.0f);
        }
        if (mp != 0) {
            float rate = GetMpRate_unk(chara);
            window->m0C->SetValue0_unk("mpBarOn", 1.0f);
            window->m0C->SetValue0_unk("mpRate", rate);
            window->m0C->SetValue0_unk("mpMax01", rate < 0.25f ? 0.0f : 1.0f);
            window->m0C->SetValue0_unk("mpMax02", rate < 0.5f ? 0.0f : 1.0f);
            window->m0C->SetValue0_unk("mpMax03", rate < 0.75f ? 0.0f : 1.0f);
            window->m0C->SetValue0_unk("mpMax04", rate < 1.0f ? 0.0f : 1.0f);
        } else {
            window->m0C->SetValue0_unk("mpBarOn", 0.0f);
        }
    }
    if (window->m10 != 0) {
        window->m10->SetValues1_unk("base_pos", base);
        if (skill != 0 && skill->mId > 0) {
            window->m10->SetValue0_unk("faceU", 0.125f * (float)(job % 8));
            window->m10->SetValue0_unk("faceV", 0.25f * (float)(job / 8));
            if (IsPositive_unk(chara->mStatus.m2F4)) {
                window->m10->SetValue0_unk("tpRate", SafeRate_unk(chara->mStatus.m2F4, chara->mStatus.m2F8));
            } else {
                window->m10->SetValue0_unk("tpRate", 1.0f);
            }
        }
    }
    if (window->m14 != 0) {
        window->m14->SetValues1_unk("base_pos", base);
        window->m14->MeltTask();
        if (window->m4C > 0) {
            window->m4C--;
            window->m14->mSpeed = 1.0f;
            window->m14->SetNumber_unk("beforeLife", lives + 1, 0);
            window->m14->SetNumber_unk("afterLife", lives, 0);
        } else {
            window->m14->mSpeed = 0.0f;
            if (lives <= 0) {
                window->m14->mFrame = 20.0f * (float)(5 - chara->mStatus.m224) + 30.0f;
            } else {
                window->m14->mFrame = 0.0f > 15.0f * (float)(2 - lives) ? 0.0f : 15.0f * (float)(2 - lives);
            }
            window->m14->SetNumber_unk("beforeLife", lives, 0);
            window->m14->SetNumber_unk("afterLife", lives, 0);
        }
        if (lives <= 0) {
            window->m14->SetValue0_unk("colOn", 1.0f);
        } else {
            window->m14->SetValue0_unk("colOn", 0.0f);
        }
        if (count <= 1) {
            window->m14->SetValue0_unk("colR", 255.0f);
            window->m14->SetValue0_unk("colG", 0.0f);
            window->m14->SetValue0_unk("colB", 0.0f);
        } else if (count <= 2) {
            window->m14->SetValue0_unk("colR", 255.0f);
            window->m14->SetValue0_unk("colG", 180.0f);
            window->m14->SetValue0_unk("colB", 0.0f);
        } else {
            window->m14->SetValue0_unk("colR", 0.0f);
            window->m14->SetValue0_unk("colG", 255.0f);
            window->m14->SetValue0_unk("colB", 100.0f);
        }
    }
    if (window->m18 != 0) {
        window->m18->SetValues1_unk("base_pos", base);
        if (chara->mStatus.IsState_unk(0x20)) {
            window->m18->MeltTask();
            window->m18->mSpeed = 1.0f;
        }
        if (chara->mStatus.m224 == 1 && window->m4C == 0) {
            window->m18->MeltTask();
            window->m18->mSpeed = 1.4f;
        }
        if (0 < job && job <= 26) {
            window->m18->SetValue0_unk("faceU", 0.125f * (float)(job % 8));
            window->m18->SetValue0_unk("faceV", 0.25f * (float)(job / 8));
        } else {
            window->m18->SetValue0_unk("faceU", 0.0f);
            window->m18->SetValue0_unk("faceV", 0.0f);
        }
        window->m18->SetText_unk("chara_name", (const wchar_t*)chara->m60->mShortName);
        window->m18->SetNumber_unk("nowLv", chara->mStatus.mParamB.m78, 0);
    }
    if (window->m24 != 0) {
        window->m24->SetValues1_unk("base_pos", base);
        if (chara->mFlag28) {
            window->m24->MeltTask();
        }
        if (0 < job && job <= 26) {
            window->m24->SetValue0_unk("faceU", 0.125f * (float)(job % 8));
            window->m24->SetValue0_unk("faceV", 0.25f * (float)(job / 8));
        } else {
            window->m24->SetValue0_unk("faceU", 0.0f);
            window->m24->SetValue0_unk("faceV", 0.0f);
        }
    }
    if (window->m28 != 0 && mp != 0) {
        window->m28->SetValues1_unk("base_pos", base);
        if (GetMpRate_unk(chara) >= 1.0f) {
            window->m28->MeltTask();
        }
    }
    if (window->m1C != 0) {
        window->m1C->SetValues1_unk("base_pos", base);
        window->m1C->mSpeed = 1.4f;
        if (chara->mStatus.m224 == 1 && window->m4C == 0) {
            window->m1C->MeltTask();
        }
    }
    int level = chara->mStatus.mParamB.m78;
    if (window->m54 == 0) {
        window->m54 = level;
    }
    if (window->m58 == 0) {
        window->m58 = chara->mStatus.mParamA.m78;
    }
    if (window->m20 != 0) {
        window->m20->SetValues1_unk("base_pos", base);
        if ((window->m54 < level && chara->m648 != 0 && window->m58 == chara->mStatus.mParamA.m78) ||
            ((frame = window->m20->mFrame) > 0.0f && frame < window->m20->GetEndFrame())) {
            window->m20->SetNumber_unk("nowLv", level, 0);
            window->m20->MeltTask();
        }
    }
    if (window->m2C != 0) {
        window->m2C->SetValues1_unk("base_pos", base);
        if (window->m58 < chara->mStatus.mParamA.m78) {
            window->m2C->mFrame = 0.0f;
        }
        if (!window->m2C->IsEnd_unk()) {
            window->m2C->MeltTask();
        }
    }
    window->m54 = level;
    window->m58 = chara->mStatus.mParamA.m78;
}// inferred: HUD notice about a character: characters of kind 3 are added to the list m30C
void GameUI::fn_803E2110(int index, CharaTask* chara) {
    if (chara->mType == 3) {
        GameUIListEntry_unk e = {index, chara};
        m30C.push_back(e);
    }
}// inferred: magic point gauge over a character: the chant of its current magic (kind 0/1 by the magic for
// the party, 2/3 for kind-2 characters), the magic chosen in the tactics view, or the time of the states
// of bits 0 and 31 (kinds 4 and 5); characters of flag B13 draw their own (vfC0)
void GameUI::fn_803E2410(CharaTask* chara) {
    if (chara->mFlagB13) {
        chara->vfC0(this);
        return;
    }
    if (!chara->CanAct_unk()) {
        return;
    }
    int type = chara->mType;
    if (type != 0 && chara->mC58.mC0 == 0) {
        return;
    }
    if (chara->mFlag26 != 1) {
        return;
    }
    if (lbl_8087F610 != 0 && type != 0 && lbl_8087F610->mMode != 2) {
        return;
    }
    if (chara->fn_80160324()) {
        HitInfo_unk* hit = chara->m638;
        if (hit == 0) {
            return;
        }
        int speed = (hit->mAC >> 5) & 1;
        atn::Vector3 pos = chara->vf58();
        atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(pos);
        if (chara->mType == 0) {
            atn::VecAssign_unk(screen, atn::Vector3(320.0f, 170.0f, 0.5f));
        }
        if (0.0f < screen.z && screen.z < 1.0f) {
            int frames = chara->fn_8016DAB0();
            if (chara->mType == 2) {
                if (hit->fn_8021A888()) {
                    fn_803E2A30(2, frames, screen, 1, speed);
                } else {
                    fn_803E2A30(3, frames, screen, 1, 0);
                }
            } else {
                int count = 1;
                PlayerTask* player = lbl_8087F8A0->mHead;
                if (player != 0 && player->mFlag28) {
                    count = 2;
                }
                if (chara->fn_801789D8(0x4FBF, 0)) {
                    count <<= 1;
                }
                if (((unsigned int)chara->mStatus.m14 & 0x2000) == 0x2000) {
                    count <<= 1;
                }
                if (hit->fn_8021A888()) {
                    fn_803E2A30(0, frames, screen, count, 0);
                } else {
                    fn_803E2A30(1, frames, screen, count, 0);
                }
            }
        }
    } else if (lbl_8087F9F8 != 0 && lbl_8087F9F8->mA70 != 0) {
        atn::Vector3 pos = chara->vf58();
        atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(pos);
        if (0.0f < screen.z && screen.z < 1.0f) {
            if (chara->mType == 2) {
                return;
            }
            int count = 1;
            PlayerTask* player = lbl_8087F8A0->mHead;
            if (player != 0 && player->mFlag28) {
                count = 2;
            }
            if (chara->fn_801789D8(0x4FBF, 0)) {
                count <<= 1;
            }
            if (((unsigned int)chara->mStatus.m14 & 0x2000) == 0x2000) {
                count <<= 1;
            }
            HitInfo_unk* hit = lbl_8087F9F8->fn_805ADD3C(chara);
            if (hit != 0) {
                int frames = chara->fn_8016DAB0();
                if (hit->fn_8021A888()) {
                    fn_803E2A30(0, frames, screen, count, 0);
                } else {
                    fn_803E2A30(1, frames, screen, count, 0);
                }
            }
        }
    } else if ((chara->mStatus.m0C & 1) == 1) {
        atn::Vector3 pos = chara->mPos + atn::Vector3(0.0f, 20.0f, 0.0f);
        atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(pos);
        bool show = true;
        if (lbl_8087F610 != 0 && chara->mType != 0) {
            show = false;
        }
        if (show && 0.0f < screen.z && screen.z < 1.0f) {
            int frames = chara->mStatus.fn_801333A4(1);
            if (frames < 0) {
                frames = 0;
            }
            fn_803E2A30(4, frames, screen, 1, 0);
        }
    } else if ((chara->mStatus.m0C & 0x80000000) == 0x80000000) {
        atn::Vector3 pos = chara->mPos + atn::Vector3(0.0f, 15.0f, 0.0f);
        atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(pos);
        if (0.0f < screen.z && screen.z < 1.0f) {
            int frames = chara->mStatus.fn_801333A4(0x80000000);
            if (frames < 0) {
                frames = 0;
            }
            fn_803E2A30(5, frames, screen, 1, 0);
        }
    }
}
// inferred: next magic point gauge of the HUD (mA90/mAB8/mAE0[mA8C]) at `pos`: `frames` left (seconds and
// sub-second frame), colour by `kind`, `count` points lit (the giga gauge when more than one) and the
// speed gauge when `speed`
void GameUI::fn_803E2A30(int kind, int frames, atn::Vector3 pos, int count, int speed) {
    if (mA8C < 10) {
        int seconds = fn_803CE854(frames);
        int sub = fn_803CE8A8(frames);
        GameUIInst_unk* point = mA90[mA8C];
        GameUISmallInst_unk* giga = (GameUISmallInst_unk*)(mAB8[mA8C]);
        GameUISmallInst_unk* gauge = (GameUISmallInst_unk*)(mAE0[mA8C]);
        point->MeltTask();
        point->SetValue1_unk("basePoint", 0, pos.x);
        point->SetValue1_unk("basePoint", 1, pos.y);
        giga->SetValue1_unk("basePoint", 0, pos.x);
        giga->SetValue1_unk("basePoint", 1, pos.y);
        gauge->SetValue1_unk("basePoint", 0, pos.x);
        gauge->SetValue1_unk("basePoint", 1, pos.y);
        if (frames == 0) {
            point->SetText_unk("damage", L"0");
        } else {
            point->SetNumber_unk("damage", seconds, 0);
        }
        bool lit = false;
        bool many = false;
        int max = (seconds > 12 ? 12 : seconds) < 0 ? 0 : (seconds > 12 ? 12 : seconds);
        GameUIColor_unk color;
        if (kind == 0) {
            lit = true;
            if (count > 1) {
                many = true;
            }
            color = m2728;
        } else if (kind == 1) {
            lit = true;
            if (count > 1) {
                many = true;
            }
            color = m2738;
        } else if (kind == 2) {
            lit = true;
            if (speed != 0) {
                color = m2768;
            } else {
                color = m2748;
            }
        } else if (kind == 3) {
            lit = true;
            color = m2758;
        } else if (kind == 4) {
            color = m2778;
        } else if (kind == 5) {
            color = GameUIColor_unk(240, 0, 0, 255);
        } else {
            color = GameUIColor_unk(240, 170, 0, 255);
        }
        point->SetColor255_unk("baseColor", (const atn::Color&)color);
        point->SetValue0_unk("colOn", 0.0f);
        point->SetValue0_unk("colR", 255.0f * color.r);
        point->SetValue0_unk("colG", 255.0f * color.g);
        point->SetValue0_unk("colB", 255.0f * color.b);
        for (int i = 0; i < 12; i++) {
            char name[64];
            sprintf(name, "pointCol%02d", i + 1);
            point->SetValue3_unk(name, (lit && i < max) ? 255.0f : 0.0f, 0);
        }
        point->SetValue3_unk("hateCol", many ? 255.0f : 0.0f, 0);
        if (many) {
            giga->MeltTask();
            giga->SetValue0_unk("colOn", 0.0f);
            giga->SetValue0_unk("colR", 255.0f * color.r);
            giga->SetValue0_unk("colG", 255.0f * color.g);
            giga->SetValue0_unk("colB", 255.0f * color.b);
            giga->SetNumber_unk("string0003(1)", count, 0);
        }
        if (frames == 0) {
            point->mFrame = 15.0f;
            gauge->mFrame = 15.0f;
        } else {
            point->mFrame = sub;
            gauge->mFrame = sub;
        }
        if (giga->mFrame >= 15.0f) {
            giga->mFrame = 14.0f;
        }
        if (speed != 0) {
            gauge->MeltTask();
            gauge->SetValue0_unk("colOn", 0.0f);
            gauge->SetValue0_unk("colR", 50.0f);
            gauge->SetValue0_unk("colG", 20.0f);
            gauge->SetValue0_unk("colB", 90.0f);
        }
        mA8C++;
    }
}

// inferred: the mark is a local filled member by member (each vector copy gets its own stack address, as in
// the original; a constructor addresses them from one base)
void GameUI::fn_803E3050(atn::Vector3 pos, atn::Vector3 screen, const atn::Vector2_unk& size, float dist) {
    for (GameUIMark24_unk* it = m8D0.begin(); it != m8D0.end(); it++) {
        if (dist < it->mDist) {
            if (m8D0.full()) {
                m8D0.mSize--;
            }
            GameUIMark24_unk mark;
            mark.mPos = pos;
            mark.mScreen = screen;
            mark.mSize = size;
            mark.mDist = dist;
            m8D0.insert(it, mark);
            return;
        }
    }
    if (!m8D0.full()) {
        GameUIMark24_unk mark;
        mark.mPos = pos;
        mark.mScreen = screen;
        mark.mSize = size;
        mark.mDist = dist;
        m8D0.PushBack_unk(mark);
    }
}

void GameUI::fn_803E32EC() {
    memcpy(&m748, &m764, sizeof(GameUIElem1C_unk));
    m764.Reset_unk();
    memcpy(&m7F8, &m7C0, sizeof(GameUIElem1C_unk));
    m7C0.Reset_unk();
}

// inferred: closes the button prompt (called by the enemies that grab the player)
void GameUI::fn_803E3384() {
    m834 = 1;
    m79C = m764;
    for (int i = 0; i < 2; i++) {
        m814[i * 2]->SetFrame_unk(m814[i * 2]->mData.mEndFrame);
    }
    m814[4]->SetFrame_unk(0.0f);
    for (int i = 0; i < 2; i++) {
        m814[i * 2 + 1]->SetFrame_unk(m814[i * 2 + 1]->mData.mEndFrame);
    }
    m814[5]->SetFrame_unk(0.0f);
    m748.Reset_unk();
    m764.Reset_unk();
    m780.Reset_unk();
}

// inferred: object whose name the button prompt shows (GameUIElem1C_unk::m10); name invented
struct GameUINamed_unk {
    int m00;
    int m04;
    const wchar_t* mName;
};

// inferred: helpers of the button prompt (names invented): the layout of a task is read through an accessor (its
// address is taken before the hash of the name), the text of the table is checked and read again through one
static inline void SetPromptValue_unk(atn::D2A_Layout_unk* layout, const char* name, float value) {
    layout->fn_801FECE0(fn_800DC6B4(name), value);
}
static inline void SetPromptText_unk(atn::D2A_Layout_unk* layout, const char* name, const wchar_t* text) {
    layout->fn_801FEE08(fn_800DC6B4(name), text);
}
static inline atn::D2A_Layout_unk* PromptLayout_unk(atn::D2A_Task* t) {
    return &t->mData.m10;
}
static inline int PromptIcon_unk(GameUIElem1C_unk* button, int kind, int sub) {
    if (button->m00 == 6) {
        return sButtonHelp2_unk[sub].mIcon;
    }
    return sButtonHelp_unk[kind].mIcon;
}
static inline int AttackType_unk(SetConfig* config) {
    return config->mControl.mAttackType;
}
// inferred: button prompt of an action: the item part, the button glyph (by the icon kind of the action, the
// pad, the attack type and the gathering type of the settings), the arrows of the cross pad on `arrows` and
// the name and icon of the action (sButtonHelp2_unk for kind 6, else sButtonHelp_unk)
void GameUI::fn_803E3468(atn::D2A_Task* task, atn::D2A_Task* arrows, GameUIElem1C_unk* button, int force) {
    if (lbl_8087F0A8->mUI.mShowActionIcon == 0) {
        return;
    }
    if (force == 0) {
        int kind = button->m00;
        if (kind == 6 || kind == 12 || kind == 9) {
            return;
        }
    }
    task->MeltTask();
    int kind = button->m00;
    int sub = button->m04;
    SetPromptValue_unk(PromptLayout_unk(task), "item", sButtonHelp_unk[kind].m00 == 1 ? 1.0f : 0.0f);
    char num[64];
    // inferred: the original pool has one more NUL after these formats ("%d", the two d2anime paths), as if
    // they were written with a trailing \0
    sprintf(num, "%d\0", button->m08);
    task->SetText_unk("item_num", num);
    if (button->m10 != 0) {
        SetPromptText_unk(PromptLayout_unk(task), "item_name", ((GameUINamed_unk*)button->m10)->mName);
    }
    int glyph = 0;
    int icon = PromptIcon_unk(button, kind, sub);
    int stick = fn_800A58D0(lbl_8087EF70, 0);
    SetConfig* config = SetConfig::sInstance;
    bool tacview = config->mControl.mInTacviewType == 0;
    bool gathering = config->mControl.mGatheringType == 0;
    if (stick == 0) {
        if (AttackType_unk(config) == 0) {
            switch (icon) {
            case 0:
                glyph = 0;
                break;
            case 1:
                glyph = 0;
                break;
            case 2:
                glyph = 3;
                if (gathering) {
                    glyph = 2;
                }
                break;
            case 3:
                glyph = 2;
                if (gathering) {
                    glyph = 3;
                }
                break;
            case 4:
                glyph = 0;
                break;
            case 5:
                glyph = 0;
                break;
            case 6:
                glyph = 0;
                break;
            case 7:
                glyph = 1;
                break;
            case 8:
                glyph = 0;
                break;
            }
        } else {
            switch (icon) {
            case 0:
                glyph = 8;
                if (tacview) {
                    glyph = 9;
                }
                break;
            case 1:
                glyph = 8;
                if (tacview) {
                    glyph = 9;
                }
                break;
            case 2:
                glyph = 3;
                if (gathering) {
                    glyph = 2;
                }
                break;
            case 3:
                glyph = 2;
                if (gathering) {
                    glyph = 3;
                }
                break;
            case 4:
                glyph = 0;
                break;
            case 5:
                glyph = 8;
                if (tacview) {
                    glyph = 9;
                }
                break;
            case 6:
                glyph = 0;
                break;
            case 7:
                glyph = 1;
                break;
            case 8:
                glyph = 8;
                if (tacview) {
                    glyph = 9;
                }
                break;
            }
        }
    } else {
        if (AttackType_unk(config) == 0) {
            switch (icon) {
            case 0:
                glyph = 12;
                break;
            case 1:
                glyph = 12;
                break;
            case 2:
                glyph = 18;
                if (gathering) {
                    glyph = 16;
                }
                break;
            case 3:
                glyph = 16;
                if (gathering) {
                    glyph = 18;
                }
                break;
            case 4:
                glyph = 12;
                break;
            case 5:
                glyph = 12;
                break;
            case 6:
                glyph = 12;
                break;
            case 7:
                glyph = 17;
                break;
            case 8:
                glyph = 12;
                break;
            }
        } else {
            switch (icon) {
            case 0:
                glyph = 15;
                break;
            case 1:
                glyph = 15;
                break;
            case 2:
                glyph = 18;
                if (gathering) {
                    glyph = 16;
                }
                break;
            case 3:
                glyph = 16;
                if (gathering) {
                    glyph = 18;
                }
                break;
            case 4:
                glyph = 12;
                break;
            case 5:
                glyph = 15;
                break;
            case 6:
                glyph = 12;
                break;
            case 7:
                glyph = 17;
                break;
            case 8:
                glyph = 15;
                break;
            }
        }
    }
    task->SetParam2_unk("btnUv", sButtonGlyphs_unk[glyph].mUv);
    task->SetParam2_unk("btnUvMask", sButtonGlyphs_unk[glyph].mUv);
    SetPromptValue_unk(PromptLayout_unk(task), "crossOn", 0.0f);
    if ((unsigned int)(glyph - 8) <= 3) {
        SetPromptValue_unk(PromptLayout_unk(task), "crossOn", 1.0f);
        if (arrows != 0) {
            arrows->MeltTask();
            SetPromptValue_unk(PromptLayout_unk(arrows), "arrowU", 0.0f);
            SetPromptValue_unk(PromptLayout_unk(arrows), "arrowD", 0.0f);
            SetPromptValue_unk(PromptLayout_unk(arrows), "arrowL", 0.0f);
            SetPromptValue_unk(PromptLayout_unk(arrows), "arrowR", 0.0f);
            switch (glyph) {
            case 8:
                SetPromptValue_unk(PromptLayout_unk(arrows), "arrowU", 1.0f);
                break;
            case 9:
                SetPromptValue_unk(PromptLayout_unk(arrows), "arrowD", 1.0f);
                break;
            case 10:
                SetPromptValue_unk(PromptLayout_unk(arrows), "arrowL", 1.0f);
                break;
            case 11:
                SetPromptValue_unk(PromptLayout_unk(arrows), "arrowR", 1.0f);
                break;
            }
        }
    }
    if (button->m00 == 6) {
        int msg = sButtonHelp2_unk[sub].mMsg;
        SetPromptText_unk(PromptLayout_unk(task), "action_name", GetText_unk(lbl_8087F1E4, msg));
        SetPromptText_unk(PromptLayout_unk(task), "action_name_sub", GetText_unk(lbl_8087F1E4, msg));
        task->SetParam2_unk("icon_uv", sButtonHelp2_unk[sub].mUv);
        task->SetParam2_unk("icon_mk_uv", sButtonHelp2_unk[sub].mUv);
    } else {
        int msg = sButtonHelp_unk[kind].mMsg;
        SetPromptText_unk(PromptLayout_unk(task), "action_name", GetText_unk(lbl_8087F1E4, msg));
        SetPromptText_unk(PromptLayout_unk(task), "action_name_sub", GetText_unk(lbl_8087F1E4, msg));
        task->SetParam2_unk("icon_uv", sButtonHelp_unk[kind].mUv);
        task->SetParam2_unk("icon_mk_uv", sButtonHelp_unk[kind].mUv);
    }
}void GameUI::fn_803E3BE8(void* msg, int arg, float time) {
    if (msg != 0 && m2640 != 0) {
        m2640->mCount = 0;
        m2640->fn_803B78E8();
        m2640->fn_803B6970((GameMessage*)msg, arg, time);
        m2658 = 0;
    }
}
// inferred: the check of the earlier selected markers goes through MarkerList_unk::operator[] (unsigned index:
// the loop walks an offset)
void GameUI::fn_803E3C78(const GameUIMarker_unk& marker) {
    if (marker.m00 == 0) {
        if (marker.m14 != 0) {
            fn_803CF74C();
        }
        return;
    }
    PlayerTask* player = lbl_8087F8A0 != 0 ? lbl_8087F8A0->mHead : 0;
    if (player == 0) {
        return;
    }
    int index = -1;
    float dist = (marker.mPos - player->mPos).LengthSq_unk();
    for (unsigned int i = 0; i < mC38.mSize; i++) {
        GameUIMarker_unk* it = &mC38.mData[i];
        if (dist < (it->mPos - player->mPos).LengthSq_unk()) {
            if (mC38.full()) {
                mC38.mSize--;
            }
            mC38.insert(&mC38.mData[i], marker);
            index = i;
            break;
        }
    }
    if (index < 0 && !mC38.full()) {
        mC38.PushBack_unk(marker);
        index = mC38.mSize - 1;
    }
    if (index >= 0 && marker.m14 != 0) {
        for (int i = 0; i < index; i++) {
            if (mC38.mData[(unsigned int)i].m14 != 0) {
                mC38[index].m14 = 0;
                break;
            }
        }
        for (unsigned int i = index + 1; i < mC38.mSize; i++) {
            GameUIMarker_unk* m = &mC38.mData[i];
            if (m->m14 != 0) {
                m->m14 = 0;
            }
        }
    }
    for (unsigned int i = 0; i < mC38.mSize; i++) {
        if (mC38.mData[i].m14 != 0) {
            mD40 = mC38.mData[i];
            mD3C = 1;
            return;
        }
    }
}

void GameUI::fn_803E4100() {
    m748.Reset_unk();
    m764.Reset_unk();
    m780.Reset_unk();
    for (int i = 0; i < 3; i++) {
        m814[i * 2]->SetEnd_unk();
    }
    for (int i = 0; i < 3; i++) {
        m814[i * 2 + 1]->SetEnd_unk();
    }
    m834 = 0;
}

// inferred: starts the marker over the head of a character
void GameUI::fn_803E41AC(CharaTask* chara) {
    if (m1104 != 0) {
        m1104->mFrame = 0.0f;
        m1104->mSpeed = 1.0f;
        m1108->mFrame = 0.0f;
        m1108->mSpeed = 1.0f;
        m1110->mFrame = 0.0f;
        m1110->mSpeed = 1.0f;
        m1114->mFrame = 0.0f;
        m1114->mSpeed = 1.0f;
        m110C = chara;
        m1118 = 0;
        m111C = 0;
        m112C = 0;
        m1120 = 0;
        m1124 = 0;
        m1128 = 0;
        m1130 = 0;
        if (chara != 0) {
            fn_800C31F4("SE_UI001_011", 0, -1, 1.0f);
            MtxPtr head = m110C->mMotion.GetNodeMtx_unk("head");
            atn::Vector3 pos = GetNodePos_unk(head);
            pos.y += 2.0f;
            atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(pos);
            SetLayoutValue_unk(&m1104->mData.m10, "base_point", 0, screen.x);
            SetLayoutValue_unk(&m1104->mData.m10, "base_point", 1, screen.y);
            SetLayoutValue_unk(&m1108->mData.m10, "base_point", 0, screen.x);
            SetLayoutValue_unk(&m1108->mData.m10, "base_point", 1, screen.y);
        }
    }
}

bool GameUI::fn_803E43A4() {
    return m1130 != 0;
}

void GameUI::fn_803E43B8(int on, int) {
    if (on) {
        mD8C = 1;
        mD84 = 0;
        mD7C = 8;
        fn_800C31F4(lbl_80750618[3], 0, -1, 0.5f);
    } else {
        mD8C = 0;
        mD88 = 0;
        mD84 = 0;
    }
}

void GameUI::fn_803E4434(int on, int) {
    if (on) {
        mD8C = 2;
        mD84 = 0;
        mD80 = 1;
        mD7C = 5;
    } else {
        mD8C = 0;
        mD88 = 0;
        mD80 = 0;
        mD84 = 0;
    }
}

void GameUI::fn_803E4478() {
    mD78 = 0;
    mD8C = 0;
    mD88 = 0;
    mD84 = 0;
    mD80 = 0;
    if (mD70 != 0) {
        mD70->FreezeTask();
    }
    if (mD74 != 0) {
        mD74->FreezeTask();
    }
}

void GameUI::fn_803E44C4(int on, int id, int count) {
    if (on) {
        m2644 = 1;
        m2648 = id;
        m264C = count;
        m2650 = 0;
    } else if (m2644 != 0 && m2648 == id) {
        m2650 = m264C + 1;
    }
}

void GameUI::fn_803E4510() {
    m2644 = 0;
    m2648 = 0;
    m264C = 0x2D;
    m2650 = 0;
    if (m2654 != 0) {
        m2654->mSpeed = -1.0f;
        m2654->mFrame = 0.0f;
    }
}

// inferred: resets the HUD (called by game/GameTask); inlines fn_803E4100, fn_803E0D4C, fn_803E32EC,
// fn_803CF74C, fn_803E4510, fn_803E43B8 and fn_803E4434
void GameUI::fn_803E454C() {
    fn_803E41AC(0);
    m263C->fn_803B57B0(1);
    m2640->fn_803B6C88(1);
    m114C = 0;
    m110C = 0;
    m1170 = 0;
    m15B4 = 0;
    m2658 = 0;
    fn_803E4100();
    fn_803E0D4C();
    for (int i = 0; i < 6; i++) {
        mB0[i].Reset_unk();
    }
    mD90.m00 = 0;
    mDA4 = 0;
    mDA8 = 0;
    mDAC = 0;
    m25CC.m00 = 0;
    m2568.m00 = 0;
    fn_803E32EC();
    ClearListEntries_unk(m30C);
    m85C.mSize = 0;
    m1150 = 0;
    if (m1140 != 0) {
        m1140->mFrame = 0.0f;
    }
    if (m1144 != 0) {
        m1144->mFrame = 0.0f;
    }
    for (int i = 0; i < 32; i++) {
        mF94[i] = 0;
        m1014[i] = -1;
    }
    for (int i = 0; i < 8; i++) {
        m10D4[i] = 0;
    }
    m2620 = 0;
    m2624 = 0;
    m3F0.mSize = 0;
    mC38.mSize = 0;
    fn_803CF74C();
    fn_803E4510();
    if (mD8C == 1) {
        fn_803E43B8(0, -1);
    }
    if (mD8C == 2) {
        fn_803E4434(0, -1);
    }
}

void GameUI::fn_803E4950() {
    mD90.m00 = 0;
    mDB0 = 0;
    mDB4->mFrame = 0.0f;
    mDB4->mSpeed = -1.0f;
}

void GameUI::fn_803E4978(const wchar_t* text) {
    if (text != 0) {
        mD90.m00 = 1;
        mD90.m04 = 0;
        mD90.m08 = text;
        mDB0 = 2;
    }
}

void GameUI::fn_803E4A20(int a, int b) {
    if (a) {
        mD90.m00 = 1;
        mD90.m04 = 1;
        mDA4 = (GameUIName08_unk*)a; // inferred: the callers pass the objects as ints
        mDA8 = (GameUIName0C_unk*)b;
        mDB0 = 2;
    }
}

float GameUI::fn_803E4A48() {
    return mDB4->mFrame / 10.0f;
}

// inferred: enemies around the leader that pass `filter`, sorted by distance (farthest first)
// inferred: the state check is CharaTask::CanAct_unk
void GameUI::fn_803E4A5C(GameUIDistList_unk* list, bool (*filter)(CharaTask*)) {
    atn::Vector3 pos;
    PlayerTask* player = lbl_8087F8A0->mHead;
    if (player != 0) {
        pos = player->mPos;
    }
    list->mCount = 0;
    for (EnemyTask* e = EnemyManager::sInstance->mHead; e != 0; e = e->mNext) {
        if (e->CanAct_unk() && (e->m54C & 0x2000) != 0x2000 && e->mC58.mC0 != 0 && e->mFlag26 == 1) {
            float dist = (pos - e->mPos).LengthSq_unk();
            bool ok = false;
            if (filter != 0 && filter(e)) {
                ok = true;
            }
            if (ok) {
                GameUIDist_unk entry;
                entry.mDist = dist;
                entry.mChara = e;
                bool done = false;
                // inferred: the original bounds the search with m2788 itself (the list passed in)
                for (unsigned int i = 0; i < m2788.mCount; i++) {
                    if (list->mData[i].mDist < dist) {
                        if (list->full()) {
                            list->mCount--;
                        }
                        list->insert(&list->mData[i], entry);
                        done = true;
                        break;
                    }
                }
                if (!done && !list->full()) {
                    list->PushBack_unk(entry);
                }
            }
        }
    }
}

// inferred: true while the character cannot be controlled (states 0x8/0x200, a counter, state 0x800000)
extern "C" bool fn_803E4DD4(CharaTask* chara) {
    if (chara != 0) {
        bool down = chara->mStatus.IsState_unk(8) || chara->mStatus.IsState_unk(0x200);
        if (down) {
            return true;
        }
    }
    if (chara != 0 && chara->mStatus.m430 > 0) {
        return true;
    }
    if (chara != 0 && chara->mStatus.IsState_unk(0x800000)) {
        return true;
    }
    return false;
}

// inferred: colour of a 0xAARRGGBB value (as game/BattleTask fn_800F8014; name invented)
inline atn::Color GameUIColorU32_unk(unsigned int rgba) {
    return atn::Color(0.003921569f * (float)((rgba >> 16) & 0xFF), 0.003921569f * (float)((rgba >> 8) & 0xFF),
                      0.003921569f * (float)(rgba & 0xFF), 0.003921569f * (float)(rgba >> 24));
}
// inferred: the d2anime instance behind a D3AnimeInstance (D3AnimeInstance::GetTask returns the partial view
// D2AInstance_unk of atn/D3AnimeInstance.h)
inline GameUIInst_unk* GetIconInst_unk(atn::D3AnimeInstance* icon) {
    return icon->GetTask();
}

// inferred: icon over a character (position by fn_803E5200, colour by the kind of attack the character
// uses: white when `white`, else the line colours of the settings) and its frame kept in [0, 40); moves
// `pos` down for the next icon
void GameUI::fn_803E4E58(atn::D3AnimeInstance* icon, CharaTask* chara, atn::Vector3* pos, int white) {
    if (icon == 0 || chara == 0) {
        return;
    }
    fn_803E5200(icon, chara, pos, white);
    atn::Color color;
    if (white != 0) {
        color = atn::Color(1.0f, 1.0f, 1.0f, 1.0f);
    } else if (chara->mStatus.fn_80134270()) {
        color = GameUIColorU32_unk(lbl_8087F0A8->mLineColorMagic);
    } else if (chara->mStatus.fn_80134250()) {
        color = GameUIColorU32_unk(lbl_8087F0A8->mLineColorArcher);
    } else {
        color = GameUIColorU32_unk(lbl_8087F0A8->mLineColorSword);
    }
    GetIconInst_unk(icon)->SetColor255_unk("iconColor00", color);
    GetIconInst_unk(icon)->SetColor255_unk("iconColor01", color);
    GetIconInst_unk(icon)->SetColor255_unk("iconColor02", color);
    GetIconInst_unk(icon)->SetColor255_unk("iconColorSdw00", color);
    float zero = 0.0f;
    float end = 40.0f;
    if (zero > GetIconInst_unk(icon)->mFrame) {
        GetIconInst_unk(icon)->mFrame = zero;
    }
    if (end <= GetIconInst_unk(icon)->mFrame) {
        GetIconInst_unk(icon)->mFrame = zero;
    }
    pos->y += 1.5f;
}

// inferred: linear interpolation that adds the start last (name invented)
static inline atn::Vector3 LerpB_unk(const atn::Vector3& a, const atn::Vector3& b, float t) {
    return (b - a) * t + a;
}

// inferred: extra height of the icons over a character (name invented)
static inline float IconHeight_unk(const CharaTask* chara) {
    return static_cast<const BattleCharaTask*>(chara)->m149C;
}

// inferred: position of an icon over a character: above the head (or the neck, or the collision centre),
// moved 3 units towards the camera, turned towards the camera, scaled by its distance between the limits
// m2670..m2674 (scales m266C..m2668)
void GameUI::fn_803E5200(atn::D3AnimeInstance* icon, CharaTask* chara, const atn::Vector3* pos, int) {
    GameTask* field = lbl_8087F430;
    MtxPtr head = chara->GetModel_unk()->GetNodeMtx_unk("head");
    MtxPtr neck = chara->GetModel_unk()->GetNodeMtx_unk("neck");
    atn::Vector3 top(head != 0   ? ((atn::Matrix3x4*)head)->GetTrans_unk()
                     : neck != 0 ? ((atn::Matrix3x4*)neck)->GetTrans_unk()
                                 : chara->mColli.m48);
    top.y += 5.0f;
    top.y += IconHeight_unk(chara);
    atn::Vector3 dir = field->mCamera.mCamera.mPos - top;
    float dist = dir.Length_unk();
    dir.Normalize_unk();
    atn::Vector3 base = top + dir * 3.0f;
    dir.y = 0.0f;
    dir.Normalize_unk();
    atn::Vector3 front;
    front = atn::Vector3(0.0f, 0.0f, 1.0f);
    PSMTXMultVec(icon->mRot.m, &front, &front);
    dir = front + dir;
    dir.Normalize_unk();
    dir = front + dir;
    dir.Normalize_unk();
    atn::Vector3 rot = dir.ToRotation_unk();
    atn::Vector3 large(m2668, m2668, m2668);
    atn::Vector3 small(m266C, m266C, m266C);
    float d = m2670 > (m2674 < dist ? m2674 : dist) ? m2670 : (m2674 < dist ? m2674 : dist);
    atn::Vector3 scale(1.0f, 1.0f, 1.0f);
    scale = LerpB_unk(small, large, d / (m2674 - m2670));
    icon->MeltTask();
    icon->SetPosition_unk(base + *pos);
    atn::Matrix3x4 mtx;
    mtx.SetRotationY_unk(rot.y);
    icon->SetRotation_unk(mtx);
    icon->SetScale_unk(scale);
    (GetIconInst_unk(icon))->SetValue1_unk("pos0003", 0, 0.0f);
    (GetIconInst_unk(icon))->SetValue1_unk("pos0003", 1, 0.0f);
    (GetIconInst_unk(icon))->SetValue1_unk("pos0003", 4, d);
}

void GameUI::fn_803E58CC() {
    if (mDC0 != 0) {
        mDC0->mFrame = 0.0f;
    }
}

void GameUI::fn_803E58E4() {
    if (mDC4 != 0) {
        mDC4->mFrame = 0.0f;
        fn_800C31F4(lbl_80750618[12], 0, -1, 1.0f);
    }
}

bool GameUI::fn_803E5940() {
    if (mDC4 != 0) {
        return (mDC4->mFlags & 4) != 4 && !mDC4->IsEnd_unk();
    }
    return false;
}

void GameUI::fn_803E598C(int index, int value, int skill) {
    if (index < 0) {
        return;
    }
    if (index >= 3 || m2550[index] == 0) {
        return;
    }
    m255C = -1;
    m2560 = 0.0f;
    for (int i = 0; i < 3; i++) {
        if (m2550[i] != 0) {
            m2550[i]->mFrame = m2550[i]->mData.mEndFrame;
        }
    }
    m255C = index;
    m2560 = value;
    m2550[index]->mFrame = 0.0f;
    if (index == 2) {
        HitInfo_unk* hit = skill > 0 ? fn_80219E6C(skill) : 0;
        if (hit != 0) {
            const wchar_t* text;
            switch (hit->mId) {
            case 0x1774:
                text = lbl_8087F1E4->Get_unk(0x2CF);
                break;
            case 0x179A:
                text = lbl_8087F1E4->Get_unk(0x2D1);
                break;
            case 0x179B:
                text = lbl_8087F1E4->Get_unk(0x2D3);
                break;
            case 0x177F:
                text = lbl_8087F1E4->Get_unk(0x2D5);
                break;
            case 0x179C:
                text = lbl_8087F1E4->Get_unk(0x391);
                break;
            case 0x179F:
                text = lbl_8087F1E4->Get_unk(0x393);
                break;
            case 0x1791:
                text = lbl_8087F1E4->Get_unk(0x395);
                break;
            case 0x1788:
                text = lbl_8087F1E4->Get_unk(0x397);
                break;
            case 0x6C2:
                text = lbl_8087F1E4->Get_unk(0x3A1);
                break;
            default:
                text = (const wchar_t*)hit->mName;
                break;
            }
            if (text != 0) {
                SetLayoutText_unk(&m2550[index]->mData.m10, "string0007", text);
                SetLayoutText_unk(&m2550[index]->mData.m10, "string0002(1)", text);
            }
        }
    }
    if (lbl_8087F610 != 0) {
        lbl_8087F610->fn_804DA478();
    }
}

// inferred: shows the time left over a character (TacView)
void GameUI::fn_803E5C60(CharaTask* chara) {
    if (chara == 0 || m254C == 0) {
        return;
    }
    atn::Vector3 pos = chara->vf58();
    atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(pos);
    if (0.0f < screen.z && screen.z < 1.0f) {
        atn::D2A_Task* task = m254C;
        task->SetNumber_unk("string0001(1)", fn_803CE854(chara->fn_8016DAB0()), 0);
        task->SetNumber_unk("string0002(1)", fn_803CE854(chara->fn_8016DAB0()), 0);
        SetLayoutValue_unk(&task->mData.m10, "basePoint", 0, screen.x);
        SetLayoutValue_unk(&task->mData.m10, "basePoint", 1, screen.y);
        task->mFrame = 0.0f;
        fn_800C31F4(lbl_80750618[9], 0, -1, 0.5f);
    }
}

// inferred: value of the effect of an item (float field read as int; name invented)
static inline int GameUIItemValue_unk(const ItemParamEntry_unk* item) {
    return item->mB8;
}

// inferred: the value of the item is read through a const inline (registers of the original)
void GameUI::fn_803E5E64(int itemId, int count, int rare) {
    ItemParamEntry_unk* item = itemId > 0 ? fn_80211480(itemId) : 0;
    if (item != 0 && count != 0) {
        wchar_t text[0x100];
        int plural = item->m64 == 2;
        if (item->mB4 != 0) {
            int value = GameUIItemValue_unk(item);
            switch (item->mB4) {
            case 1:
                if (plural) {
                    fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x1F5), value);
                } else {
                    fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x1E9), value);
                }
                break;
            case 2:
                if (plural) {
                    fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x1F7), value);
                } else {
                    fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x1EB), value);
                }
                break;
            case 3:
                if (plural) {
                    fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x1F9), value);
                } else {
                    fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x1ED), value);
                }
                break;
            case 4:
                if (plural) {
                    fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x1FB), value);
                } else {
                    fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x1EF), value);
                }
                break;
            case 5:
                if (plural) {
                    fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x1FD), value);
                } else {
                    fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x1F1), value);
                }
                break;
            case 6:
                if (plural) {
                    fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x1F3), value);
                } else {
                    fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x1E7), value);
                }
                break;
            case 8:
                fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x1FF), value);
                break;
            case 9:
                fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x201), value);
                break;
            case 11:
                fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x203), value / 10.0f);
                break;
            }
        } else {
            fn_80444CF8(text, itemId, count, rare);
        }
        mDB8->mFrame = 0.0f;
        SetLayoutText_unk(&mDB8->mData.m10, "arrowName02", text);
        SetLayoutText_unk(&mDB8->mData.m10, "string0006(1)", text);
        SetLayoutText_unk(&mDB8->mData.m10, "string0003(1)", text);
        if (item->mC2 > 0 && (unsigned short)(item->mBC - 2) <= 1) {
            mDBC->mFrame = 0.0f;
        }
    }
}

// inferred: the original pool has one more NUL after these formats ("%d", the two d2anime paths), as if
// they were written with a trailing \0
void GameUI::fn_803E627C(int town) {
    char path[0x100];
    if (m262C.m00 == 0) {
        sprintf(path, "/data/d2anime/ui_shop_town%02d_op.d2a\0", town - 1);
        m262C.m00 = fn_801F3FF8(this, path, 0);
        m262C.m00->fn_800D246C(1);
        m262C.m00->mRepeat = 0;
        m262C.m00->mBlend = 18;
    }
    if (m262C.m04 == 0) {
        sprintf(path, "/data/d2anime/ui_shop_town%02d_op.d2a\0", town - 1);
        m262C.m04 = fn_801F3FF8(this, path, 0);
        m262C.m04->fn_800D246C(1);
        m262C.m04->mRepeat = 0;
        m262C.m04->mBlend = 15;
    }
    if (m262C.m08 == 0) {
        sprintf(path, "/data/d2anime/ui_shop_town%02d_loop.d2a\0", town - 1);
        m262C.m08 = fn_801F3FF8(this, path, 0);
        m262C.m08->fn_800D246C(1);
        m262C.m08->mRepeat = 1;
        m262C.m08->mBlend = 15;
    }
}

void GameUI::fn_803E63D0() {
    if (m262C.m00 != 0) {
        fn_800D2338(m262C.m00);
        m262C.m00 = 0;
    }
    if (m262C.m04 != 0) {
        fn_800D2338(m262C.m04);
        m262C.m04 = 0;
    }
    if (m262C.m08 != 0) {
        fn_800D2338(m262C.m08);
        m262C.m08 = 0;
    }
    m262C.m0C = 0;
}

bool GameUI::fn_803E644C() {
    if (m262C.m00 != 0 && (m262C.m00->mFlags & 2) != 2) {
        return true;
    }
    if (m262C.m04 != 0 && (m262C.m04->mFlags & 2) != 2) {
        return true;
    }
    if (m262C.m08 != 0 && (m262C.m08->mFlags & 2) != 2) {
        return true;
    }
    if (!lbl_8087F430->fn_80370C2C()) {
        return true;
    }
    return false;
}

void GameUI::fn_803E64F0() {
    m262C.m00->fn_800D246C(0);
    m262C.m00->FreezeTask();
    m262C.m04->fn_800D246C(0);
    m262C.m04->FreezeTask();
    m262C.m08->fn_800D246C(0);
    m262C.m08->FreezeTask();
}

void GameUI::fn_803E656C() {
    if (m262C.m00 == 0 || m262C.m04 == 0 || m262C.m08 == 0) {
        return;
    }
    if (m262C.m0C == 1 || m262C.m0C == 2) {
        return;
    }
    m262C.m00->mFrame = 0.0f;
    m262C.m00->mSpeed = 1.0f;
    m262C.m04->mFrame = 0.0f;
    m262C.m04->mSpeed = 1.0f;
    m262C.m08->mFrame = 0.0f;
    m262C.m0C = 1;
    if (lbl_8087F430 != 0) {
        lbl_8087F430->fn_80370BD0(30, 1e-5f, 0);
    }
}

void GameUI::fn_803E65F8() {
    if (m262C.m00 == 0 || m262C.m04 == 0 || m262C.m08 == 0) {
        return;
    }
    if (m262C.m0C == 3 || m262C.m0C == 0) {
        return;
    }
    m262C.m00->SetFrame_unk(m262C.m00->mData.mEndFrame);
    m262C.m00->mSpeed = -1.0f;
    m262C.m04->SetFrame_unk(m262C.m04->mData.mEndFrame);
    m262C.m04->mSpeed = -1.0f;
    m262C.m0C = 3;
    if (lbl_8087F430 != 0) {
        lbl_8087F430->fn_80370B78(0xFF000000, 30, 0, 1e-4f);
    }
}

// inferred: end frame of a d2anime task (name invented)
static inline float GameUIEndFrame_unk(const atn::D2A_Task* t) {
    return t->mData.mEndFrame;
}

// inferred: update of the shop animations (called by vf10)
// inferred: both frames are read through const inlines (the original loads the frame first, into f1)
void GameUI::fn_803E668C() {
    if (m262C.m00 == 0 || m262C.m04 == 0 || m262C.m08 == 0) {
        return;
    }
    if (!m262C.m00->IsFlag_unk(2) || !m262C.m04->IsFlag_unk(2) || !m262C.m08->IsFlag_unk(2)) {
        return;
    }
    m262C.m00->mFlags |= 4;
    m262C.m04->mFlags |= 4;
    m262C.m08->mFlags |= 4;
    if (m262C.m0C == 1) {
        m262C.m00->mFlags &= ~4;
        m262C.m04->mFlags &= ~4;
        if (m262C.m00->IsEnd_unk()) {
            m262C.m0C = 2;
        }
    } else if (m262C.m0C == 2) {
        m262C.m08->mFlags &= ~4;
    } else if (m262C.m0C == 3) {
        m262C.m00->mFlags &= ~4;
        m262C.m04->mFlags &= ~4;
        if (m262C.m00->mFrame <= 0.0f) {
            m262C.m0C = 0;
        }
    }
    atn::D2A_Task* task = m262C.m00;
    float alpha = (GameUIEndFrame_unk(task) - task->GetFrame_unk()) / 7.0f;
    task->mData.m10.fn_801FECE0(fn_800DC6B4("alpha"), 1.0f < alpha ? 1.0f : alpha);
}

void GameUI::fn_803E6850(CharaTask* chara, int count, int max, int arg) {
    if (!m25CC.Full_unk()) {
        new (&m25CC.m[m25CC.m00]) GameUIElem10_unk(chara, count, max, arg);
        m25CC.m00++;
    }
}

// inferred: number of skill icons (read through a const inline: the original reloads it for the slot)
static inline unsigned int GameUIIconCount_unk(const GameUI::W2568_unk* a) {
    return a->m00;
}

// inferred: adds the icon of a skill that hit (SkillEffectManager)
// inferred: the locals are declared first (icon, count, flag) and assigned later: that order gives the
// registers of the original; the reload of the count for the slot comes from GameUIIconCount_unk
void GameUI::fn_803E6890(CharaTask* chara, HitInfo_unk* hit) {
    int icon;
    unsigned int count;
    bool first;
    count = m2568.m00;
    if (count >= 8 || hit == 0) {
        return;
    }
    first = false;
    if (count == 0) {
        first = true;
    }
    icon = -1;
    if (chara == 0 || chara->mType == 2) {
        if (hit->mId == 0x8A) {
            icon = 10;
        }
    } else {
        switch (hit->mId) {
        case 0x82:
        case 0x88:
            icon = 0;
            break;
        case 0x83:
        case 0x8F:
            icon = 1;
            break;
        case 0x85:
        case 0x89:
            icon = 2;
            break;
        case 0x86:
        case 0x90:
            icon = 3;
            break;
        case 0x99:
        case 0x9D:
            icon = 4;
            break;
        case 0x9A:
        case 0xA1:
        case 0x4FD1:
        case 0x4FD2:
            icon = 5;
            break;
        case 0x96:
        case 0x9C:
            icon = 6;
            break;
        case 0x97:
        case 0xA0:
        case 0x4FCA:
        case 0x4FCB:
            icon = 7;
            break;
        case 0xC:
            icon = 8;
            break;
        case 0x13:
            icon = 9;
            break;
        }
    }
    if (icon < 0) {
        return;
    }
    for (unsigned int i = 0; i < count; i++) {
        if (icon == m2568.m[i].m00) {
            return;
        }
    }
    new (&m2568.m[GameUIIconCount_unk(&m2568)]) GameUIElem0C_unk(icon, chara, hit);
    m2568.m00++;
    if (first && m2564 != 0) {
        m2564->mFrame = 0.0f;
        fn_800C31F4(lbl_80750618[10], 0, -1, 1.0f);
    }
}

void GameUI::fn_803E6ADC(const atn::Vector3& a, const atn::Vector3& b) {
    if (mA84 != 0) {
        mA84->mFrame = 0.0f;
        SetLayoutValue_unk(&mA84->mData.m10, "basePos", 0, 320.0f);
        SetLayoutValue_unk(&mA84->mData.m10, "basePos", 1, 224.0f);
    }
    if (mA88 != 0) {
        mA88->mFrame = 0.0f;
    }
    m888 = a;
    m894 = b;
}

void GameUI::fn_803E6BB4(CharaTask* id) {
    CharaTask* old = m2620;
    m2624 = old;
    m2620 = id;
    if (id != 0 && old != 0 && id != old && m2628 != 0) {
        m2628->mFrame = 0.0f;
    }
}

// inferred: number of timed entries (name invented)
static inline unsigned int GameUIEntryCount_unk(const FixedArray_unk<GameUIEntry_unk, 32>* a) {
    return a->mSize;
}

// inferred: the slot is indexed with the count read through a const inline (the original reloads it there
// and keeps the loop count for the capacity test)
void GameUI::fn_803E6BF0(unsigned int id, int value) {
    for (unsigned int i = 0; i < m3F0.mSize; i++) {
        unsigned int v = m3F0.mData[i].m08;
        if (v == id) {
            m3F0.mData[i].mFrames = 0;
            m3F0.mData[i].m00 = value;
            return;
        }
    }
    if (m3F0.mSize < 32) {
        GameUIEntry_unk e;
        e.mFrames = 0;
        e.m00 = value;
        e.m08 = id;
        new (&m3F0.mData[GameUIEntryCount_unk(&m3F0)]) GameUIEntry_unk(e);
        m3F0.mSize++;
    }
}

bool GameUI::fn_803E6C88(unsigned int id) {
    for (unsigned int i = 0; i < m3F0.mSize; i++) {
        unsigned int v = m3F0.mData[i].m08;
        if (v == id) {
            return true;
        }
    }
    return false;
}

template <class T>
void SetJobIcon_unk(T* task, int job);

// inferred: same as fn_803DD160 for a character window (D2A_TaskInstanceBase<64, 8>); a template, as SetJobIcon_unk: the
// two instances (0x803E6D4C, 0x803E746C) are the last functions of the unit, behind the copy of the constructor of std::wstring
template <class T>
void SetJobIcons_unk(T* task, chr::CharaData_unk* data) {
    if (data == 0 || task == 0) {
        return;
    }
    task->SetValue0_unk("job01", 1.0f);
    task->SetValue0_unk("job02", 0.0f);
    SetJobIcon_unk(task, data->m120[2]);
    int attr = (signed char)data->m120[0];
    if (attr == 2) {
        task->SetValue0_unk("attr01", 1.0f);
        task->SetValues2_unk("attrUv01ma", atn::Vector4_unk(0.25f, 0.25f, 0.5f, 0.5f));
        task->SetValues2_unk("attrUv01mb", atn::Vector4_unk(0.25f, 0.25f, 0.5f, 0.5f));
        task->SetColor255_unk("attrCol01a", sColorAttrFire_unk);
        task->SetColor255_unk("attrCol01b", sColorAttrBack_unk);
        task->SetInt_unk("attrBlend", 0);
    } else if (attr == 1) {
        task->SetValue0_unk("attr01", 1.0f);
        task->SetValues2_unk("attrUv01ma", atn::Vector4_unk(0.5f, 0.25f, 0.75f, 0.5f));
        task->SetValues2_unk("attrUv01mb", atn::Vector4_unk(0.5f, 0.25f, 0.75f, 0.5f));
        task->SetColor255_unk("attrCol01a", sColorAttrIce_unk);
        task->SetColor255_unk("attrCol01b", sColorAttrBack_unk);
        task->SetInt_unk("attrBlend", 0);
    } else if (attr == 4) {
        task->SetValue0_unk("attr01", 1.0f);
        task->SetValues2_unk("attrUv01ma", atn::Vector4_unk(0.75f, 0.25f, 1.0f, 0.5f));
        task->SetValues2_unk("attrUv01mb", atn::Vector4_unk(0.75f, 0.25f, 1.0f, 0.5f));
        task->SetColor255_unk("attrCol01a", sColorAttrForest_unk);
        task->SetColor255_unk("attrCol01b", sColorAttrBack_unk);
        task->SetInt_unk("attrBlend", 0);
    } else if (attr == 3) {
        task->SetValue0_unk("attr01", 1.0f);
        task->SetValues2_unk("attrUv01ma", atn::Vector4_unk(0.0f, 0.5f, 0.25f, 0.75f));
        task->SetValues2_unk("attrUv01mb", atn::Vector4_unk(0.0f, 0.5f, 0.25f, 0.75f));
        task->SetColor255_unk("attrCol01a", sColorAttrWind_unk);
        task->SetColor255_unk("attrCol01b", sColorAttrBack_unk);
        task->SetInt_unk("attrBlend", 0);
    } else if (attr == 5) {
        task->SetValue0_unk("attr01", 1.0f);
        task->SetValues2_unk("attrUv01ma", atn::Vector4_unk(0.0f, 0.25f, 0.25f, 0.5f));
        task->SetValues2_unk("attrUv01mb", atn::Vector4_unk(0.0f, 0.25f, 0.25f, 0.5f));
        task->SetColor255_unk("attrCol01a", sColorAttrHoly_unk);
        task->SetColor255_unk("attrCol01b", sColorAttrBack_unk);
        task->SetInt_unk("attrBlend", 0);
    } else if (attr == 6) {
        task->SetValue0_unk("attr01", 1.0f);
        task->SetValues2_unk("attrUv01ma", atn::Vector4_unk(0.5f, 0.5f, 0.75f, 0.75f));
        task->SetValues2_unk("attrUv01mb", atn::Vector4_unk(0.5f, 0.5f, 0.75f, 0.75f));
        task->SetColor255_unk("attrCol01a", sColorAttrDark_unk);
        task->SetColor255_unk("attrCol01b", sColorAttrBack2_unk);
        task->SetInt_unk("attrBlend", 3);
    } else if (attr == 7) {
        task->SetValue0_unk("attr01", 1.0f);
        task->SetValues2_unk("attrUv01ma", atn::Vector4_unk(0.75f, 0.5f, 1.0f, 0.75f));
        task->SetValues2_unk("attrUv01mb", atn::Vector4_unk(0.75f, 0.5f, 1.0f, 0.75f));
        task->SetColor255_unk("attrCol01a", sColorAttrStar_unk);
        task->SetColor255_unk("attrCol01b", sColorAttrBack2_unk);
        task->SetInt_unk("attrBlend", 3);
    } else {
        task->SetValue0_unk("attr01", 0.0f);
    }
}

// inferred: same as fn_803DD90C for a character window (D2A_TaskInstanceBase<64, 8>)
template <class T>
void SetJobIcon_unk(T* task, int job) {
    if (job == 4) {
        task->SetValues2_unk("jobUv01ma", atn::Vector4_unk(0.5f, 0.0f, 0.75f, 0.25f));
        task->SetValues2_unk("jobUv01mb", atn::Vector4_unk(0.5f, 0.0f, 0.75f, 0.25f));
        task->SetColor255_unk("jobCol01a", sColorJobArcher_unk);
        task->SetColor255_unk("jobGradation", sColorJobArcher_unk);
    } else if (job == 2) {
        task->SetValues2_unk("jobUv01ma", atn::Vector4_unk(0.0f, 0.0f, 0.25f, 0.25f));
        task->SetValues2_unk("jobUv01mb", atn::Vector4_unk(0.0f, 0.0f, 0.25f, 0.25f));
        task->SetColor255_unk("jobCol01a", sColorJobMagic_unk);
        task->SetColor255_unk("jobGradation", sColorJobMagic_unk);
    } else if (job == 3) {
        task->SetValues2_unk("jobUv01ma", atn::Vector4_unk(0.25f, 0.0f, 0.5f, 0.25f));
        task->SetValues2_unk("jobUv01mb", atn::Vector4_unk(0.25f, 0.0f, 0.5f, 0.25f));
        task->SetColor255_unk("jobCol01a", sColorJobHealer_unk);
        task->SetColor255_unk("jobGradation", sColorJobHealer_unk);
    } else if (job == 1) {
        task->SetValues2_unk("jobUv01ma", atn::Vector4_unk(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetValues2_unk("jobUv01mb", atn::Vector4_unk(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetColor255_unk("jobCol01a", sColorJobSoldier_unk);
        task->SetColor255_unk("jobGradation", sColorJobSoldier_unk);
    } else {
        task->SetValues2_unk("jobUv01ma", atn::Vector4_unk(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetValues2_unk("jobUv01mb", atn::Vector4_unk(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetColor255_unk("jobCol01a", sColorJobOthers_unk);
        task->SetColor255_unk("jobGradation", sColorJobOthers_unk);
    }
}
