#include "game/GameConfig_unk.h"
#include "gmk/CharaPathMove.h"
#include "atn/Csv.h"
#include "atn/Memory.h"
#include "std/string_members.h"
#include "atn/DrawHelper.h"

extern "C" int strcmp(const char* a, const char* b);
extern "C" char* strcpy(char* dst, const char* src);
extern "C" int rand();
extern "C" char lbl_8087D710[2]; // inferred: " " (field separators of the tab CSV)
extern "C" int fn_8006AA20(const char* path); // inferred: the file exists
extern "C" float fn_800DC288(const char* s);  // inferred: string to float
extern "C" int fn_800DC12C(const char* s);    // inferred: string to int
extern "C" void fn_8032AF90(gmk::PathData_unk* path, std::vector<atn::Vector3>* points); // inferred: builds the path
#include "std/vector_vec3_unk.h"
extern "C" void fn_80087E9C(void* group, const char* name, atn::Vector3* value, float min, float max, float step,
                            void* func, void* arg);
extern "C" void fn_80088724(void* group, const char* name, atn::Vector3* value, float min, float max, float step,
                            void* func, void* arg);
extern "C" void fn_800874C8(void* group, const char* name, int* value, int arg3, int max, int step, void* func,
                            void* arg);
extern "C" void fn_80087994(void* group, const char* name, int* value, void* func, void* arg);
// inferred: debug drawing
extern "C" atn::Vector3 lbl_807C7030; // inferred: zero vector
extern "C" GameConfig_unk* lbl_8087F0A8;

// inferred: clear of a vector of trivially destructible elements (MSL erases the range; name
// invented)
template <class T>
static inline void Clear_unk(std::vector<T>& v) {
    v.__shrink_unk(0);
}

namespace gmk {

GimmickCommon* CharaPathMove::fn_8043D594(atn::Task* parent, int id, int arg) {
    if (parent != 0) {
        return new ((MemoryTag)12, "", "", 0) CharaPathMove(parent, id, arg);
    }
    return 0;
}

CharaPathMove::CharaPathMove(atn::Task* parent, int id, int arg)
    : GimmickCommon(parent, id, arg), mLoop(0), mInterval(0), mWait(0), mSpeed(0.2f), mNext(0), mShowPath(0) {
    m54 = 0;
    Clear_unk(mCharas);
    Clear_unk(mPoints);
}

void CharaPathMove::DeleteAll_unk() {
    for (unsigned int i = 0; i < mCharas.size(); i++) {
        delete mCharas[i];
    }
}

// NONMATCHING: 99.44% - register numbers of the delete loop and of the two clears.
CharaPathMove::~CharaPathMove() {
    DeleteAll_unk();
    Clear_unk(mCharas);
    Clear_unk(mPoints);
}

// inferred: address of the indexed character pointer.
// inferred: size() of a vector of pointers (MSL shares one copy for all of them; called out of line by
// vf20, which is over the inline budget)
extern "C" unsigned int fn_800E0AA8(const PathCharaList_unk* v);
extern "C" PathChara_unk** fn_8043D930(PathCharaList_unk* charas, unsigned int index) {
    return &charas->mData[index];
}

// inferred: the character has finished loading (then it is shown); name invented
static inline int IsLoading_unk(PathChara_unk* pc) {
    GmkChara* chara = pc->mChara;
    if (chara != 0 && chara->IsFlag_unk(2)) {
        chara->fn_800D246C(0);
        return 0;
    }
    return 1;
}

int CharaPathMove::vf0C() {
    if (fn_803EC91C() == 0) {
        for (unsigned int i = 0; i < mCharas.size(); i++) {
            if (IsLoading_unk(mCharas[i])) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

void CharaPathMove::Step_unk() {
    if (mNext < (int)mCharas.size() && mCharas[mNext]->mState == 0 && --mWait < 0) {
        mCharas[mNext]->fn_8043E770();
        mWait = mInterval + rand() % 15;
        mNext++;
        if ((int)mCharas.size() <= mNext) {
            mNext = 0;
        }
    }
}

void CharaPathMove::UpdateAll_unk(int skip) {
    for (unsigned int i = 0; i < mCharas.size(); i++) {
        mCharas[i]->fn_8043EA64(skip);
    }
}

void CharaPathMove::Start() {
    vf2C();
    GimmickMsg_unk msg(1);
    vf40(&msg);
    mWait = rand() % 60;
    mNext = 0;
    if (mF8 == 0) {
        for (int k = 0; k < 1500; k++) {
            Step_unk();
            UpdateAll_unk(1);
        }
    }
}

void CharaPathMove::vf10() {
    if (m54 == 0) {
        Start();
    }
    Step_unk();
    UpdateAll_unk(0);
}

void CharaPathMove::vf14() {
    if (m9C != 0) {
        if (lbl_8087F0A8->mDrawGimmickName != 0) {
            fn_803EDCF4();
        }
        if (mShowPath != 0) {
            for (unsigned int i = 0; i < mPoints.size(); i++) {
                lbl_8087EEB0->fn_80063200(12, 0xFF0000FF, mPoints[i].x, 0.2f + mPoints[i].y, mPoints[i].z, 0.0f, 10.0f);
            }
        }
    }
}

int CharaPathMove::vf1C() {
    return 0;
}

inline GmkChara* CreateChara_unk(atn::Task* parent, const std::string& path);

// The original goes over the inline budget (docs/inlining.md; here with the empty asserts of fn_8043E07C): the path reset, the
// clears, the CSV constructor (fn_803EFCA8), the string/vector members (fn_8003E4A4,
// fn_8020A780, fn_801207D4, push_back 0x8032AC1C, fn_8004212C, fn_800E0AA8), the character creation
// (0x8043E134) and push_back (0x8043E1F0) are all called out of line, as here.
void CharaPathMove::vf20() {
    mPath.fn_8043E07C();
    Clear_unk(mPoints);
    mUpperMotions.clear();
    atn::Vector3 point;
    atn::CsvTab csv(mBinary.fn_80470580(), mBinary.fn_8047059C());
    char path[0x100];
    do {
        const char* field = csv.fn_8005B9CC();
        if (field[0] == ';') {
            continue;
        }
        if (strcmp(field, "CHARA") == 0) {
            strcpy(path, csv.fn_8005B9CC());
            if (fn_8006AA20(path) != 0) {
                PathChara_unk* pc = new ((MemoryTag)12, "", "", 0) PathChara_unk(this);
                pc->mChara = CreateChara_unk(this, std::string(path));
                pc->mChara->fn_800D246C(1);
                mCharas.push_back(pc);
            }
        } else if (strcmp(field, "MOTION") == 0) {
            mMotion = csv.fn_8005B9CC();
        } else if (strcmp(field, "UPPER_MOTION") == 0) {
            mUpperMotions.push_back(std::string(csv.fn_8005B9CC()));
        } else if (strcmp(field, "UPPER_MOTION_INTERVAL") == 0) {
            mUpperInterval = fn_800DC12C(csv.fn_8005B9CC());
        } else if (strcmp(field, "PATH_POINT") == 0) {
            point.x = fn_800DC288(csv.fn_8005B9CC());
            point.y = fn_800DC288(csv.fn_8005B9CC());
            point.z = fn_800DC288(csv.fn_8005B9CC());
            mPoints.push_back(point);
        } else if (strcmp(field, "MOVE_SPEED") == 0) {
            mSpeed = fn_800DC288(csv.fn_8005B9CC());
        } else if (strcmp(field, "PARAM") == 0) {
            mLoop = fn_800DC12C(csv.fn_8005B9CC());
            mInterval = fn_800DC12C(csv.fn_8005B9CC());
            mF8 = fn_800DC12C(csv.fn_8005B9CC());
        }
    } while (csv.fn_8005BBF8() != 0);
    fn_8032AF90(&mPath, &mPoints);
    for (unsigned int i = 0; i < fn_800E0AA8(&mCharas); i++) {
        (*fn_8043D930(&mCharas, i))->fn_8043E6B0(mMotion.c_str(), mSpeed, &mUpperMotions);
    }
}

// inferred: asserts of the debug build, empty in release: they only count for the inline budget (with
// them vf20 goes over it and calls every helper out of line, as the original)
#define CPM_ASSERT_UNK(x) ((void)0)
// NONMATCHING: 83.52% - register numbers of the four clears.
inline void PathData_unk::fn_8043E07C() {
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0); CPM_ASSERT_UNK(this != 0);
    m00 = 0;
    m04 = 0.0f;
    m08 = lbl_807C7030;
    m14 = lbl_807C7030;
    Clear_unk(m20);
    Clear_unk(m2C);
    Clear_unk(m38);
    Clear_unk(m44);
}

inline PathChara_unk::PathChara_unk(CharaPathMove* owner)
    : mOwner(owner), mState(0), mChara(0), m0C(lbl_807C7030), m18(lbl_807C7030), mSpeed(0.2f), mPoint(0),
      mTimer(0) {}

// inferred: creates the character of the file `path` (name invented; also inline in gmk/CharaObj.cpp,
// which emits its weak empty names)
inline GmkChara* CreateChara_unk(atn::Task* parent, const std::string& path) {
    if (parent != 0) {
        return new ((MemoryTag)1, "", "", 0) GmkChara(parent, path);
    }
    return 0;
}

// emitted here in the original (weak copy 0x8043E1F0 after the helpers of vf20)
} // namespace gmk
// inferred: explicit instantiation at namespace scope (standard C++), at the same place in the unit
template void std::vector<gmk::PathChara_unk*>::push_back(gmk::PathChara_unk* const& x);
namespace gmk {

int CharaPathMove::vf40(GimmickMsg_unk* msg) {
    if (msg == 0) {
        return 0;
    }
    m54 = msg->mType;
    if ((unsigned int)m54 > 1) {
        m54 = 0;
    }
    return m54;
}

void CharaPathMove::vf70(int state) {
    GimmickMsg_unk msg(state);
    vf40(&msg);
}

int CharaPathMove::vf60() {
    return m54 == 1;
}

} // namespace gmk

// inferred: function without callers that the linker removes: in the original the .sdata2 of the file has the 1.0f
// used by PathChara_unk::fn_8043E770 before the constants of CharaPathMove::vf6C; it recreates that order (name
// and body invented, as LayerOcclusionPool_unk of atn/LayerOcclusionCPU.cpp)
extern "C" float CharaPathMovePool_unk() {
    return 1.0f;
}

namespace gmk {

void CharaPathMove::vf6C(void* menu) {
    char name[0x20];
    fn_803EC758(name);
    void* group;
    if (mF0.mRes == 0 && menu != 0 && lbl_8087EF10 != 0) {
        group = mF0.mRes = fn_8008937C(menu, name);
    } else {
        group = 0;
    }
    fn_800874C8(group, "state", &m54, 0, 99, 1, 0, 0);
    fn_80087E9C(group, "pos", &m6C, -9999.0f, 9999.0f, 0.25f, 0, 0);
    fn_80088724(group, "rot", &m78, -3.1415927f, 3.1415927f, 0.05235988f, 0, 0);
    fn_80087E9C(group, "scl", &m90, -9999.0f, 9999.0f, 0.25f, 0, 0);
    fn_80087994(group, "ShowPath", &mShowPath, 0, 0);
}

void PathChara_unk::fn_8043E6B0(const char* motion, float speed, std::vector<std::string>* uppers) {
    if (mChara != 0) {
        mChara->mMotion.fn_80097A88(0x13F, motion);
        for (unsigned int i = 0; i < uppers->size(); i++) {
            mChara->mMotion.fn_80097A88(0xEF + i, (*uppers)[i].data());
        }
    }
    mSpeed = speed;
}

// inferred: upper bound of the wait between walks (name invented; read through an inline, found with the
// Val_unk probe)
static inline int UpperIntervalOf_unk(const gmk::CharaPathMove* owner) {
    return owner->mUpperInterval;
}

// inferred: the owner in a local for the first point, the yaw with ToRotationZ_unk (z rounded once) and the
// interval through UpperIntervalOf_unk (Val_unk probe)
void PathChara_unk::fn_8043E770() {
    ((void)0); // inferred: assertions compiled out (keep the function out of line in Start/vf10)
    ((void)0);
    if (mOwner != 0 && mChara != 0) {
        CharaPathMove* owner = mOwner;
        if (owner->mPoints.size() >= 2) {
            mChara->mPos = owner->mPoints[0];
            mPoint++;
            atn::Vector3 dir = owner->mPoints[1] - owner->mPoints[0];
            mChara->mRot = dir.ToRotationZ_unk();
        }
        mTimer = rand() % UpperIntervalOf_unk(mOwner);
        mChara->mMotion.m34C = 1;
        mChara->mMotion.mTracks[0].m20 = 1.0f;
        mChara->mMotion.mTracks[0].m0C = 1.0f;
        mChara->mMotion.fn_80097C08(0, 0x13F, 1, 0, 1, 0.0f, 0.1f);
        mState = 1;
    }
}
// NONMATCHING: 93.10% - stack slots of the rotation temporaries (0x30 bytes lower here) and one
// saved register more; same .sdata2 order issue as vf6C.
void PathChara_unk::fn_8043EA64(int skip) {
    if (mOwner == 0) {
        return;
    }
    if (mState == 1) {
        if (mChara != 0) {
            if (mOwner->mPoints.size() >= 2) {
                atn::Vector3 target = mOwner->mPoints[mPoint];
                atn::Vector3 d = target - mChara->mPos;
                atn::Vector3 rot = mChara->mRot;
                float dist = d.Length_unk();
                atn::Vector3 want = d.ToRotation_unk();
                float turn = atn::WrapAngle_unk(want.y - rot.y);
                if (atn::Abs_unk(turn) > 0.034906585f) {
                    turn = turn > 0.0f ? 0.034906585f : -0.034906585f;
                }
                rot.y += turn;
                mChara->mRot = rot;
                atn::Vector3 pos = mChara->mPos;
                atn::Vector3 fwd(0.0f, 0.0f, 1.0f);
                atn::Matrix3x4 m;
                PSMTXRotRad(m.m, 'y', mChara->mRot.y);
                PSMTXMultVec(m.m, &fwd, &fwd);
                pos += fwd * mSpeed;
                mChara->mPos = pos;
                if (dist < 10.0f) {
                    if (++mPoint >= (int)mOwner->mPoints.size()) {
                        mPoint = 0;
                        if (mOwner->mLoop == 0) {
                            mState = 0;
                        }
                    }
                }
            } else {
                mChara->mPos = atn::Vector3(0.0f, -1000.0f, 0.0f);
                mChara->mRot = lbl_807C7030;
            }
        }
        if (skip == 0 && mOwner->mUpperMotions.size() != 0) {
            mTimer++;
            atn::Model* motion = &mChara->mMotion;
            if (mTimer >= mOwner->mUpperInterval + rand() % 100) {
                mTimer = 0;
                motion->fn_80097C08(3, 0xEF + rand() % mOwner->mUpperMotions.size(), 0, 0, 1, 0.0f, 0.1f);
            }
            float frame = motion->mTracks[3].m08;
            if (frame >= motion->fn_80097D7C(3)) {
                motion->fn_80097CCC(3, 0.0f);
            }
        }
    } else {
        mChara->mPos = atn::Vector3(0.0f, -1000.0f, 0.0f);
        mChara->mRot = lbl_807C7030;
        mChara->mMotion.fn_80097CCC(3, 0.0f);
        mTimer = 0;
    }
}

} // namespace gmk
