#include "game/GameTask.h"
#include "atn/ColliManager_unk.h"
#include "atn/Font_unk.h"
#include "game/CrowdManager.h"
#include "game/AiTarget.h"
#include "game/GameVoice.h"
#include "game/GameScene.h"
#include "game/CrowdSimulation.h"
#include "game/NpcManager.h"
#include "game/NpcTask.h"
#include "game/ChaseManager.h"
#include "std/vector.h"
#include "atn/DrawHelper.h"
#include "atn/RenderManager.h"

extern "C" float PSVECSquareMag(const atn::Vector3* v); // inferred: squared length
extern "C" void fn_800D2338(atn::Task* task);         // inferred: deletes a task
static inline float LengthSq_unk(const atn::Vector3& v) {
    return PSVECSquareMag(&v);
}

extern "C" GameTask* lbl_8087F430;
extern "C" int rand();
struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98; // inferred: collision world

// inferred: min/max macros (the second operand of the max is evaluated twice in the target)
#define CROWD_MIN(a, b) ((a) < (b) ? (a) : (b))
#define CROWD_MAX(a, b) ((a) > (b) ? (a) : (b))

CrowdManager* CrowdManager::sInstance;

CrowdManager* CrowdManager::fn_801EA4B0(atn::Task* parent, CrowdDesc_unk* desc, int arg) {
    if (parent != 0) {
        sInstance = new ((MemoryTag)3, "", "", 0) CrowdManager(parent, desc, arg);
    }
    return sInstance;
}

CrowdManager::CrowdManager(atn::Task* parent, CrowdDesc_unk* desc, int arg)
    : atn::Task(parent), mCenter(0.0f, 0.0f, 0.0f), mInner(220.0f), mOuter(300.0f), mKill(330.0f), mCount(0),
      mTpcSize(0), m78(1), mDesc(desc), m80(arg), mDebug(0) {
    mNpcSizeMax = 100;
    mSizeMax = desc->mNumGroups != 0 ? 14 : 0;
    mSizeMin = desc->mNumGroups != 0 ? 5 : 0;
    mLimit = 0;
    if (mSizeMax > 0 && lbl_8087F430->mOption.mSub == 1) {
        int map = lbl_8087F430->mOption.mMap;
        if (map == 0xE || map == 0x3C || map == 0x15 || map == 0x1F || map == 0x21 || map == 0x29) {
            mSizeMax = 5;
        }
    }
    int n = mDesc->mNumGroups;
    mGroupCount.Resize_unk(n, 3);
    for (unsigned int i = 0; i < mGroupCount.mSize; i++) {
        mGroupCount.mData[i] = 0;
    }
    atn::MindowsFolder* group = mMenu.Load("Crowd");
    group->fn_80087994("Debug", &mDebug, 0, 0);
    group->fn_800874C8("NpcSizeMax", &mNpcSizeMax, 0, 500, 1, 0, 0);
    group->fn_800874C8("SizeMax", &mSizeMax, 0, 200, 1, 0, 0);
    group->fn_800874C8("SizeMin", &mSizeMin, 0, 200, 1, 0, 0);
    group->fn_800874C8("Limit", &mLimit, 0, 200, 1, 0, 0);
    group->fn_800874C8("TpcSize", &mTpcSize, 0, 200, 1, 0, 0);
    group->fn_8008771C("Inner", &mInner, 1.0f, 10000.0f, 1.0f, 0, 0);
    group->fn_8008771C("Outer", &mOuter, 1.0f, 10000.0f, 1.0f, 0, 0);
    group->fn_8008771C("Kill", &mKill, 1.0f, 10000.0f, 1.0f, 0, 0);
    CrowdSimulation::fn_801EB93C(this, desc);
}

CrowdManager::~CrowdManager() {
    sInstance = 0;
}

int CrowdManager::vf0C() {
    return fn_800D3FA4();
}

inline void CrowdManager::UpdateLimit_unk() {
    mTpcSize = 0;
    for (NpcTask* npc = NpcManager::sInstance->mHead; npc != 0; npc = npc->mNext) {
        if (npc->m20 != this && (npc->mFlags & 4) != 4) {
            mTpcSize++;
        }
    }
    mLimit = CROWD_MAX(mSizeMin, CROWD_MIN(mSizeMax, mNpcSizeMax - mTpcSize));
    if (lbl_8087F098 != 0 && lbl_8087F098->mState != 0) {
        mLimit = mLimit > 8 ? 8 : mLimit;
    }
}

// inferred: unsigned index through SimpleArray::operator[](int) (the index is incremented before the offset)
void CrowdManager::vf10() {
    mCenter = atn::RenderManager::instance_->mCamera.mTarget;
    UpdateLimit_unk();
    if (lbl_8087F430->m54E4 != 8) {
        if (mCount < mLimit) {
            int n = mLimit - mCount;
            while (n-- > 0) {
                fn_801EB188();
            }
        }
        float kill = mKill * mKill;
        for (NpcTask* npc = NpcManager::sInstance->mHead; npc != 0; npc = npc->mNext) {
            if (mCount != 0 && !npc->mC58.mHeld_unk) {
                atn::Vector3 d(npc->mPos.x - mCenter.x, npc->mPos.y - mCenter.y, npc->mPos.z - mCenter.z);
                if (PSVECSquareMag(&d) > kill) {
                    CrowdSimulation* sim = CrowdSimulation::sInstance;
                    for (int i = 0; i < sim->mWalkers.mSize; i++) {
                        if (npc == sim->mWalkers[i].mChara) {
                            fn_801EB7C4(&sim->mWalkers[i]);
                        }
                    }
                }
            }
        }
    }
}

namespace atn {
class Font_unk;
}
extern "C" atn::Font_unk* lbl_8087EEC8; // inferred: font
extern "C" int sprintf(char* dst, const char* format, ...);

// inferred: float colour (names invented)
struct CrowdColor_unk {
    CrowdColor_unk(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    float r, g, b, a;
};
inline unsigned int CrowdByte_unk(float x) {
    return x >= 1.0f ? 255 : (x <= 0.0f ? 0 : (unsigned int)(255.0f * x + 0.5f));
}
inline unsigned int CrowdRGBA_unk(const CrowdColor_unk& c) {
    unsigned int r = CrowdByte_unk(c.r);
    unsigned int g = CrowdByte_unk(c.g);
    unsigned int b = CrowdByte_unk(c.b);
    unsigned int a = CrowdByte_unk(c.a);
    return (a << 24) | (r << 16) | (g << 8) | b;
}

// inferred: number of walkers, and the simulation (names invented; the loop reads the simulation again)
static inline int NumOf_unk(const CrowdSimulation* s) {
    return s->mWalkers.mSize;
}
static inline CrowdSimulation* const& Sim_unk() {
    return CrowdSimulation::sInstance;
}

// inferred: debug display of the ranges and the walkers
void CrowdManager::vf14() {
    if (mDebug == 0) {
        return;
    }
    lbl_8087EEB0->fn_80062C8C(16, mCenter.x, mCenter.y, mCenter.z, 0.0f, mInner, 100.0f, 0x6600FF00);
    lbl_8087EEB0->fn_80062C8C(16, mCenter.x, mCenter.y, mCenter.z, 0.0f, mOuter, 100.0f, 0x66FFFF00);
    lbl_8087EEB0->fn_80062C8C(16, mCenter.x, mCenter.y, mCenter.z, 0.0f, mKill, 100.0f, 0x66FF0000);
    for (int i = 0; i < NumOf_unk(Sim_unk()); i++) {
        wchar_t wtext[0x100];
        char text[0x100];
        CrowdWalker_unk* walker = &CrowdSimulation::sInstance->mWalkers[i];
        if (walker->mChara == 0) {
            lbl_8087EEB0->fn_80062C8C(16, walker->mPos.x, walker->mPos.y, walker->mPos.z, 0.0f, 5.0f, 10.0f,
                                      walker->mPoint == walker->mDest ? 0x66FFFF00 : 0x6600FF00);
            lbl_8087EEB0->fn_80063764(walker->mPos, walker->mNext, 0.0f, -1);
            lbl_8087EEB0->fn_80063764(walker->mPos, walker->mPos + walker->mDir * 10.0f, 0.0f, 0xFF0000FF);
        } else {
            lbl_8087EEB0->fn_80062C8C(16, walker->mPos.x, walker->mPos.y, walker->mPos.z, 0.0f, 5.0f, 10.0f,
                        CrowdRGBA_unk(CrowdColor_unk(1.0f, 0.0f, 0.0f, 1.0f)));
        }
        if (LengthSq_unk(atn::RenderManager::instance_->mCamera.mPos - walker->mPos) < 1600.0f) {
            atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(walker->mPos);
            float y = screen.y;
            if (screen.z > 0.0f && screen.z < 1.0f) {
                sprintf(text, "Point: %3d to %3d", walker->mPoint, walker->mDest);
                lbl_8087EEC8->fn_8006F2F0(wtext, text, 256);
                lbl_8087EEB0->fn_80061824(screen.x, y, 0.0f, 12.0f, 12.0f, wtext, 0xAFFFFFFF, 1, 1, 0.0f, 0, 0,
                    0.0f, 0.0f, 0xFF000000);
                y += 12.0f;
                sprintf(text, "Unit %d, Chara %d", walker->mGroup, mDesc->mGroups[walker->mGroup].mChara);
                lbl_8087EEC8->fn_8006F2F0(wtext, text, 256);
                lbl_8087EEB0->fn_80061824(screen.x, y, 0.0f, 12.0f, 12.0f, wtext, 0xAFFFFFFF, 1, 1, 0.0f, 0, 0,
                    0.0f, 0.0f, 0xFF000000);
                y += 12.0f;
                sprintf(text, "DPos: %3.3f, %3.3f, %3.3f", walker->mNext.x, walker->mNext.y, walker->mNext.z);
                lbl_8087EEC8->fn_8006F2F0(wtext, text, 256);
                lbl_8087EEB0->fn_80061824(screen.x, y, 0.0f, 12.0f, 12.0f, wtext, 0xAFFFFFFF, 1, 1, 0.0f, 0, 0,
                    0.0f, 0.0f, 0xFF000000);
            }
        }
    }
}

void CrowdManager::fn_801EB078() {
    UpdateLimit_unk();
    for (int i = 0; i < mLimit; i++) {
        fn_801EB188();
    }
    m78 = 0;
}

// inferred: one more destructor level than std::vector (three null checks of the address); name invented
typedef std::vector<CrowdWalker_unk*> CrowdWalkerList_unk;
// inferred: size in bytes of the moved elements by an inline (0x801EB4A8, as in game/Np131LivingArmor.cpp); name invented
static inline unsigned int WalkerBytes_unk(unsigned int n) {
    return n * sizeof(CrowdWalker_unk*);
}
namespace std {
template <>
inline void __vec_split_unk<CrowdWalker_unk*>::__push_front_unk(CrowdWalker_unk** first, CrowdWalker_unk** last) {
    unsigned int n = ((char*)last - (char*)first) / (int)sizeof(CrowdWalker_unk*);
    mStart -= n;
    unsigned int bytes = WalkerBytes_unk(n);
    memcpy(this->mData + mStart, first, bytes);
    memset(first, 0, bytes);
    this->mSize += n;
}
}

// inferred: element of the reallocation buffer by index (names invented); in fn_801EB188 the address of the start of
// the buffer is computed before the index, as in game/Em301LShade.cpp
static inline CrowdWalker_unk** BufAt_unk(std::__vec_split_unk<CrowdWalker_unk*>* b, unsigned int i) {
    return b->begin() + i;
}
template <>
inline void std::__vec_split_unk<CrowdWalker_unk*>::__append_copies_unk(unsigned int n, CrowdWalker_unk* const& x) {
    for (; n != 0; n--) {
        *BufAt_unk(this, this->mSize) = x;
        this->mSize++;
    }
}
inline ColliManager_unk* GetWorld_unk() {
    return lbl_8087EE98;
}

// inferred: squared distance (name invented)
static inline float DistSq1_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return LengthSq_unk(a - b);
}

// inferred: spawns an NPC on a random free walker between mInner and mKill from the camera (anywhere inside
// mKill while m78 is set)
void CrowdManager::fn_801EB188() {
    CrowdWalkerList_unk walkers;
    CrowdSimulation* sim = CrowdSimulation::sInstance;
    for (int i = 0; i < (int)sim->mWalkers.mSize; i++) {
        CrowdWalker_unk* walker = &sim->mWalkers[i];
        if (walker->mChara != 0) {
            continue;
        }
        float distSq = DistSq1_unk(walker->mPos, mCenter);
        float kill = mKill * mKill;
        bool ok = distSq <= kill;
        if (m78 == 0 && ok) {
            float inner = mInner * mInner;
            ok = false;
            if (distSq <= kill && distSq >= inner) {
                ok = true;
            }
        }
        if (ok) {
            CrowdWalkerList_unk& list = walkers;
            list.push_back(walker);
        }
    }
    if (walkers.size() != 0) {
        CrowdWalker_unk* walker = walkers[rand() % walkers.size()];
        int group = walker->mGroup;
        NpcTask* npc = NpcTask::fn_80547C28(this, (void*)mDesc->mGroups[group].mChara);
        npc->fn_800D246C(1);
        npc->fn_80154654(npc->mC50, mDesc->mGroups[group].m04);
        npc->m568 = mDesc->mGroups[group].mSpeed;
        npc->mC58.mB4 = mDesc->mGroups[group].mRoute;
        npc->m142C = group;
        mGroupCount.mData[group]++;
        mCount++;
        npc->mRot = atn::Vector3(0.0f, 6.2831855f * ((rand() % 1001) / 1000.0f) - 3.1415927f, 0.0f);
        atn::Vector3 pos = walker->mPos;
        atn::Vector3 to = pos;
        atn::Vector3 from = pos;
        from.y += 18.0f;
        atn::Vector3 hit;
        if ((GetWorld_unk())->fn_8004ECC0(&hit, &from, &to, npc->fn_80179D44() | 0x80000000, 0, 0) != 0) {
            pos.y = hit.y;
        } else {
            from.y += 18.0f;
            if ((GetWorld_unk())->fn_8004ECC0(&hit, &from, &to, npc->fn_80179D44() | 0x80000000, 0, 0) != 0) {
                pos.y = hit.y;
            }
        }
        npc->mPos = pos;
        lbl_8087EE68->fn_80017064(npc);
        npc->mC58.m08 = npc->mC58.m0C.mDestPoint;
        npc->fn_8016E970(2);
        npc->m54C |= 0x20;
        npc->m56C = 0.06f;
        npc->fn_800D246C(0);
        walker->mChara = npc;
    }
}

void CrowdManager::fn_801EB7C4(CrowdWalker_unk* walker) {
    void* routes;
    CrowdSimulation* sim = CrowdSimulation::sInstance;
    NpcTask* npc = (NpcTask*)walker->mChara;
    int i;
    mCount--;
    mGroupCount.mData[npc->m142C]--;
    routes = lbl_8087F430->m10D8;
    int point = ((GameScene*)routes)->fn_803C1560(&npc->mPos, npc->fn_80179D44(), 0, 0, 1, -1.0f);
    walker->mPoint = point;
    walker->mDest = point;
    walker->mChara = 0;
    i = 0;
    for (; i < (int)sim->mWalkers.mSize; i++) {
        if (walker == &sim->mWalkers[i]) {
            break;
        }
    }
    if (lbl_8087F498 != 0) {
        lbl_8087F498->fn_803EAC3C(npc);
    }
    npc->mColli.mFlags &= ~1;
    fn_800D2338(npc);
}

void CrowdManager::fn_801EB8C0(int enable) {
    for (NpcTask* npc = NpcManager::sInstance->mHead; npc != 0; npc = npc->mNext) {
        if (npc->m20 == this) {
            if (enable != 0) {
                npc->fn_80176ACC();
            } else {
                npc->fn_801765D8();
            }
        }
    }
}
