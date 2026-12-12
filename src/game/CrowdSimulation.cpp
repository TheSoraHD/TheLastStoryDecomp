#include "game/GameTask.h"
#include "game/CrowdSimulation.h"
#include "game/GameScene.h"
#include "game/CharaStatus.h"
#include "game/CharaTask.h"
#include "atn/Memory.h"
#include <boost/function.hpp>
#include "game/GameSceneFind_unk.h"
#include "game/AiTarget.h"

extern "C" int rand();
extern "C" float PSVECSquareMag(const atn::Vector3* v); // inferred: squared length

// inferred: same helper as in game/CharaTask.cpp
static inline float LengthSq_unk(const atn::Vector3& v) {
    return PSVECSquareMag(&v);
}
#include "game/U16Table_unk.h"

extern "C" GameTask* lbl_8087F430;
// inferred: the route manager of the town walkers is the AI manager (lbl_8087EE68, game/AiTarget.h)

CrowdSimulation* CrowdSimulation::sInstance;

CrowdSimulation* CrowdSimulation::fn_801EB93C(atn::Task* parent, CrowdDesc_unk* desc) {
    if (parent != 0) {
        sInstance = new ((MemoryTag)3, "", "", 0) CrowdSimulation(parent, desc);
    }
    return sInstance;
}

// inferred: the reader of the crowd file was removed by the linker (unreferenced); only its message is left in
// @stringBase0, after the "" of fn_801EB93C. Reconstructed minimally so that the pool keeps its layout (as in
// Event/Label).
extern "C" void OSReport(const char* format, ...);
void fn_CrowdFileStripped_unk(const char* path) {
    OSReport("Error reading crowd file '%s'", path);
}

// NONMATCHING: 97.89% - registers only (`this` one register lower, hour/count swapped); same size as the
// original since IsValidHours_unk takes the unsigned index of the loops (one offset register). Reusing `hour`
// for the route point gives 98.67 but is wrong: the hour test of the next groups would read the point (more
// walkers than reserved; crash in vf10 on the PC, enlazar5)
CrowdSimulation::CrowdSimulation(atn::Task* parent, CrowdDesc_unk* data)
    : atn::Task(parent), m48(0), mDesc(data) {
    int hour = -1;
    unsigned int count = 0;
    if (lbl_8087F430 != 0) {
        hour = lbl_8087F430->m10D0;
    }
    for (unsigned int i = 0; i < mDesc->mNumGroups; i++) {
        if (hour >= 0) {
            CrowdGroup_unk* group = &mDesc->mGroups[i];
            if (group->mStart >= 0 && group->mEnd > 0 && IsValidHours_unk(i)) {
                if (hour < group->mStart || group->mEnd < hour) {
                    continue;
                }
            }
        }
        count += mDesc->mGroups[i].mCount;
    }
    mWalkers.Resize_unk(count, 3);
    int index = 0;
    for (unsigned int i = 0; i < mDesc->mNumGroups; i++) {
        if (hour >= 0) {
            CrowdGroup_unk* group = &mDesc->mGroups[i];
            if (group->mStart >= 0 && group->mEnd > 0 && IsValidHours_unk(i)) {
                if (hour < group->mStart || group->mEnd < hour) {
                    continue;
                }
            }
        }
        for (unsigned int j = 0; j < mDesc->mGroups[i].mCount; j++) {
            int point = lbl_8087EE68->fn_80016C10(mDesc->mGroups[i].mRoute, boost::function<int(gs::MovePoint*)>());
            mWalkers[index].mGroup = i;
            mWalkers[index].mPoint = point;
            mWalkers[index].mDest = point;
            mWalkers[index].mChara = 0;
            atn::Vector3 dir(0.0f, 2.0f * ((rand() % 1001) / 1000.0f) - 1.0f, 0.0f);
            mWalkers[index].mDir = dir;
            mWalkers[index].mPos = ((GameScene*)lbl_8087F430->m10D8)->fn_803C11A4(point);
            mWalkers[index].mNext = atn::Vector3(0.0f, 0.0f, 0.0f);
            index++;
        }
    }
}

CrowdSimulation::~CrowdSimulation() {
    sInstance = 0;
}

int CrowdSimulation::vf0C() {
    return fn_800D3FA4();
}

void CrowdSimulation::vf10() {
    GameScene* table = lbl_8087F430->m10D8;
    if ((table->mFlags & 2) == 2) {
        for (unsigned int i = 0; i < mWalkers.mSize; i++) {
            CrowdWalker_unk* walker = &mWalkers[i];
            int point = walker->mPoint;
            if (point > 0) {
                if (walker->mChara == 0) {
                    int dest = walker->mDest;
                    if (point == dest || point <= 0 || dest <= 0) {
                        walker->mDest = lbl_8087EE68->fn_80019254(point, &walker->mPos, mDesc->mGroups[walker->mGroup].mRoute, 0, 1, walker->mDir.y, 360.0f, 100.0f, 10000.0f);
                        if (walker->mDest != 0 && walker->mPoint != walker->mDest) {
                            walker->mNext = ((GameScene*)table)->fn_803C11A4(table->mA0.mData[walker->mPoint - 1].fn_803CD958(walker->mDest - 1));
                            walker->mDir = (walker->mNext - walker->mPos).GetNormalize();
                        }
                    } else {
                        gs::MovePoint* next = &table->m98.mData[dest - 1];
                        float radius = next->m14;
                        float limit = radius * next->m14;
                        if (LengthSq_unk(walker->mNext - walker->mPos) < limit) {
                            walker->mPoint = table->mA0.mData[walker->mPoint - 1].fn_803CD958(walker->mDest - 1);
                            walker->mNext = ((GameScene*)table)->fn_803C11A4(walker->mPoint);
                            walker->mDir = (walker->mNext - walker->mPos).GetNormalize();
                        } else {
                            walker->mPos += walker->mDir * mDesc->mGroups[walker->mGroup].mSpeed;
                        }
                    }
                } else {
                    walker->mPos = walker->mChara->mPos;
                }
            }
        }
    }
}

void CrowdSimulation::vf14() {}
