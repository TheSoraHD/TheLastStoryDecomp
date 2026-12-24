#include "gmk/MapLift.h"
#include "atn/LH_Motion.h"
#include "game/GameTask.h"
#include "atn/LoadHandle.h"
#include "atn/Csv.h"
#include "atn/Memory.h"
#include "game/GimmickManager.h"
#include "std/string_members.h"
#include "std/vector_string.h"
#include "std/vector_string_push_unk.h"
#include "game/MapTask.h"
#include "game/MapPartsGimmickLoc_unk.h"
#include "game/MapPartsModel.h"
#include "game/MapPartsLocatorSet.h"
#include "game/MapInstance_unk.h"

extern "C" int strcmp(const char* a, const char* b);
extern "C" char* strcpy(char* dst, const char* src);
extern "C" char* strstr(const char* s, const char* sub);
extern "C" int atoi(const char* s);
extern "C" char lbl_8087D710[2]; // inferred: " " (field separators of the tab CSV)
extern "C" float fn_800DC288(const char* s); // inferred: string to float
extern "C" int fn_802180A8(const char* s);   // inferred: motion id from its name
// inferred: motion length (m08->m10)
// inferred: pose of the node `node` of the motion at `frame`
extern "C" atn::Vector3 lbl_807C7030; // inferred: zero vector


extern "C" GameTask* lbl_8087F430;
// inferred: places the gimmicks of a part (pointers in gmk/ArenaFloor.cpp; references here, the
// offset is a temporary)

// inferred: column of a matrix (name invented)
static inline atn::Vector3 Col_unk(const atn::Matrix3x4& m, int i) {
    return atn::Vector3(m.m[0][i], m.m[1][i], m.m[2][i]);
}

// inferred: sets the translation (name invented)
static inline void SetTrans_unk(atn::Matrix3x4& m, const atn::Vector3& v) {
    m.m[0][3] = v.x;
    m.m[1][3] = v.y;
    m.m[2][3] = v.z;
}

// inferred: a macro (the inner maximum is evaluated twice)
#define MAX_UNK(a, b) ((a) > (b) ? (a) : (b))
// inferred: largest component (name invented)
static inline float MaxAxis_unk(const atn::Vector3& v) {
    return MAX_UNK(v.x, MAX_UNK(v.y, v.z));
}
// inferred: scale of one axis and of the three (two levels: order of the stack slots of the columns; names invented)
static inline float AxisScale_unk(const atn::Matrix3x4& m, int i) {
    return Col_unk(m, i).Length_unk();
}
static inline atn::Vector3 AxisScales_unk(const atn::Matrix3x4& m) {
    return atn::Vector3(AxisScale_unk(m, 0), AxisScale_unk(m, 1), AxisScale_unk(m, 2));
}
// inferred: largest scale of the axes of a matrix (name invented)
static inline float MaxScale_unk(const atn::Matrix3x4& m) {
    return MaxAxis_unk(AxisScales_unk(m));
}

namespace gmk {

GimmickCommon* MapLift::fn_80429668(atn::Task* parent, GimmickDesc_unk* desc) {
    if (parent != 0) {
        return new ((MemoryTag)12, "", "", 0) MapLift(parent, desc);
    }
    return 0;
}

MapLift::MapLift(atn::Task* parent, GimmickDesc_unk* desc)
    : GimmickCommon(parent, desc->mId, desc->mArg), mDesc(desc), mF8(0), mFC(-1), mPos(0.0f, 0.0f, 0.0f),
      mPrevPos(0.0f, 0.0f, 0.0f) {
    m54 = 0;
    memset(m158, 0, sizeof(m158));
    memset(mMotionId, 0, sizeof(mMotionId));
    memset(m190, 0, sizeof(m190));
    memset(mSpeed, 0, sizeof(mSpeed));
    memset(mLoop, 0, sizeof(mLoop));
    memset(m1E4, 0, sizeof(m1E4));
    memset(m26C, 0, sizeof(m26C));
    memset(mNode, 0, sizeof(mNode));
    mLocators.clear();
}

MapLift::~MapLift() {}

// inferred: the name contains one of the locators
bool MapLift::HasLocator_unk(const char* name) {
    for (unsigned int i = 0; i < mLocators.size(); i++) {
        if (strstr(name, mLocators[i].data()) != 0) {
            return true;
        }
    }
    return false;
}

// inferred: model of a map part, by reference for its name and by value for the entry: the original computes
// `part + 0x50` twice (names invented)
static inline atn::Model& ModelRR_unk(MapPartsBase* const& part) {
    return static_cast<MapPartsModel*>(part)->mModel;
}
static inline void* ModelOf_unk(MapPartsBase* part) {
    return &static_cast<MapPartsModel*>(part)->mModel;
}

int MapLift::vf0C() {
    int count;
    MapPartsBase* part;
    int n;
    MapTask* group = 0;
    if (lbl_8087F430 != 0) {
        group = lbl_8087F430->GetCurrentMap();
    }
    if (fn_803EC91C() == 0 && group != 0 && (group->mFlags & 2) == 2) {
        count = 0;
        for (part = group->mParts; part != 0; part = part->mNext) {
            switch (part->mType) {
            case 0:
                if (HasLocator_unk(static_cast<MapPartsModel*>(part)->mModel.fn_8008B130())) {
                    count++;
                }
                break;
            case 4:
                if (HasLocator_unk(static_cast<MapPartsLocatorSet*>(part)->mName.c_str())) {
                    count += static_cast<MapPartsLocatorSet*>(part)->mInstances.mSize;
                }
                break;
            case 5:
                if (HasLocator_unk(static_cast<MapPartsGimmickLoc*>(part)->mFile.fn_80473F18())) {
                    count++;
                    for (GimmickCommon* g = GimmickManager::instance_->mHead; g != 0; g = g->m5C) {
                        if (g->m20 == part) {
                            count++;
                        }
                    }
                }
                break;
            }
        }
        mEntries.Resize_unk(count, 0);
        n = 0;
        for (MapPartsBase* part = group->mParts; part != 0; part = part->mNext) {
            switch (part->mType) {
            case 0:
                if (HasLocator_unk(ModelRR_unk(part).fn_8008B130())) {
                    Entry_unk& e = mEntries.mData[n++];
                    e.mType = 0;
                    e.mObject = ModelOf_unk(part);
                    e.mPos = ((atn::Matrix3x4*)static_cast<MapPartsModel*>(part)->mModel.mMtx.m)->GetTrans_unk();
                }
                break;
            case 4:
                if (HasLocator_unk(static_cast<MapPartsLocatorSet*>(part)->mName.c_str())) {
                    atn::ModelInstance* obj;
                    Entry_unk* e;
                    for (int i = 0; i < static_cast<MapPartsLocatorSet*>(part)->mInstances.mSize; i++) {
                        obj = &static_cast<MapPartsLocatorSet*>(part)->mInstances.mData[i]->mInst;
                        e = &mEntries.mData[n];
                        e->mType = 1;
                        e->mObject = obj;
                        e->mPos = obj->mMtx.GetTrans_unk();
                        n++;
                    }
                }
                break;
            case 5:
                if (HasLocator_unk(static_cast<MapPartsGimmickLoc*>(part)->mFile.fn_80473F18())) {
                    Entry_unk& e = mEntries.mData[n++];
                    e.mType = 3;
                    e.mObject = part;
                    e.mPos = lbl_807C7030;
                    for (GimmickCommon* g = GimmickManager::instance_->mHead; g != 0; g = g->m5C) {
                        if (g->m20 == part) {
                            Entry_unk& e2 = mEntries[n++];
                            e2.mType = 2;
                            e2.mObject = g;
                            e2.mPos = g->m6C;
                        }
                    }
                }
                break;
            }
        }
        return 1;
    }
    return 0;
}

void MapLift::Start() {
    GimmickMsg_unk msg;
    if (m58 > 0) {
        msg.mType = m58;
    } else {
        msg.mType = (mFC >= 0) ? mFC : m58;
    }
    vf40(&msg);
    vf2C();
}

// inferred: motion index of a state (states 2, 4, 6, 7, 8, 10, 11 play a motion)
static inline int MotionIndex_unk(int state) {
    switch (state) {
    case 2:
        return 0;
    case 4:
        return 1;
    case 6:
        return 2;
    case 7:
        return 3;
    case 8:
        return 4;
    case 10:
        return 5;
    case 11:
        return 6;
    }
    return -1;
}

void MapLift::vf10() {
    if (m54 != mF8) {
        int idx = MotionIndex_unk(m54);
        if (idx >= 0 && 7 > idx && mSpeed[idx] < 0.0f) {
            mFrame = mMotion[idx].mMotion.fn_800A08D4();
        } else {
            mFrame = 0.0f;
        }
        mF8 = m54;
    }
    if (m54 == 0) {
        GimmickMsg_unk msg(1);
        vf40(&msg);
    }
    int idx = MotionIndex_unk(m54);
    if (idx >= 0 && 7 > idx) {
        mFrame += mSpeed[idx];
        atn::LH_Motion* motion = &mMotion[idx].mMotion;
        if (motion->fn_800A08D4() <= mFrame) {
            if (mLoop[idx] != 0) {
                mFrame -= motion->fn_800A08D4();
            } else {
                mFrame = motion->fn_800A08D4();
                GimmickMsg_unk msg(m54 + 1);
                vf40(&msg);
            }
        } else if (mFrame < 0.0f) {
            if (mLoop[idx] != 0) {
                mFrame += motion->fn_800A08D4();
            } else {
                mFrame = 0.0f;
                GimmickMsg_unk msg(m54 + 1);
                vf40(&msg);
            }
        }
        motion->fn_800A04A0(&mPose, mNode, m26C, mFrame);
        mPos = mPose.mPos;
        fn_8042AB58(&mPos, &mPrevPos);
    }
    mPrevPos = mPos;
}

void MapLift::vf14() {}

int MapLift::vf1C() {
    for (int i = 0; i < 7; i++) {
        if (mMotion[i].mMotion.fn_800A0448() != 0) {
            return 1;
        }
    }
    return 0;
}

void MapLift::vf20() {
    atn::CsvTab csv((const char*)mBinary.fn_80470580(), mBinary.fn_8047059C());
    csv.fn_8005BCE8(lbl_8087D710);
    int n = 0;
    do {
        const char* field = csv.fn_8005B9CC();
        if (field[0] == ';') {
            continue;
        }
        if (strcmp(field, "MOTION") == 0) {
            if (n < 7) {
                mMotion[n].mMotion.fn_800A03E4(csv.fn_8005B9CC());
                mMotionId[n] = fn_802180A8(csv.fn_8005B9CC());
                m190[n] = fn_800DC288(csv.fn_8005B9CC());
                mSpeed[n] = fn_800DC288(csv.fn_8005B9CC());
                mLoop[n] = atoi(csv.fn_8005B9CC()) == 1;
                m1E4[n] = atoi(csv.fn_8005B9CC()) == 1;
                n++;
            }
        } else if (strcmp(field, "MOTION_NODE") == 0) {
            strcpy(mNode, csv.fn_8005B9CC());
        } else if (strcmp(field, "LOCATOR") == 0) {
            mLocators.push_back(std::string(csv.fn_8005B9CC()));
        } else if (strcmp(field, "INIT_STATE") == 0) {
            mFC = atoi(csv.fn_8005B9CC());
        }
    } while (csv.fn_8005BBF8() != 0);
}

void MapLift::vf24() {
    atn::CsvTab csv((const char*)mBinary.fn_80470580(), mBinary.fn_8047059C());
    csv.fn_8005BCE8(lbl_8087D710);
    do {
        const char* field = csv.fn_8005B9CC();
        if (field[0] == ';') {
            continue;
        }
        if (strcmp(field, "MOTION") == 0) {
        }
    } while (csv.fn_8005BBF8() != 0);
}

int MapLift::vf40(GimmickMsg_unk* msg) {
    if (msg == 0) {
        return 0;
    }
    m54 = msg->mType;
    if ((unsigned int)m54 > 12) {
        m54 = 0;
    }
    fn_8042AE60(m54);
    return m54;
}

void MapLift::vf70(int state) {
    GimmickMsg_unk msg(state);
    vf40(&msg);
    fn_8042AE60(state);
}

// inferred: the pointers are not const (the original loads the vectors after the stores)
void MapLift::fn_8042AB58(atn::Vector3* pos, atn::Vector3* prev) {
    for (unsigned int i = 0; i < mEntries.mSize; i++) {
        Entry_unk& e = mEntries.mData[i];
        if (e.mType == 0) {
            atn::Model* const& model = (atn::Model*)e.mObject;
            atn::Matrix3x4& mtx = *(atn::Matrix3x4*)model->mMtx.m;
            atn::Matrix3x4 m(mtx);
            SetTrans_unk(m, e.mPos + *pos);
            mtx = m;
            model->m54 = MaxScale_unk(m);
        } else if (e.mType == 1) {
            atn::Matrix3x4 m(((atn::ModelInstance*)e.mObject)->mMtx);
            SetTrans_unk(m, e.mPos + *pos);
            ((atn::ModelInstance*)e.mObject)->fn_8009EE30(m);
        } else if (e.mType == 2) {
            ((GimmickCommon*)e.mObject)->m6C = e.mPos + *pos;
        } else if (e.mType == 3) {
            atn::Vector3 move = *pos - *prev;
            ((MapPartsGimmickLoc*)e.mObject)->fn_8049994C(move, lbl_807C7030);
        }
    }
}

void MapLift::fn_8042AE60(int state) {
    switch (state) {
    case 0:
    case 1:
        mMotion[0].mMotion.fn_800A04A0(&mPose, mNode, m26C, 0.0f);
        mPos = mPose.mPos;
        fn_8042AB58(&mPos, &mPrevPos);
        mPrevPos = mPos;
        break;
    case 3:
        mMotion[0].mMotion.fn_800A04A0(&mPose, mNode, m26C, mMotion[0].mMotion.fn_800A08D4());
        mPos = mPose.mPos;
        fn_8042AB58(&mPos, &mPrevPos);
        mPrevPos = mPos;
        break;
    case 5:
        mMotion[1].mMotion.fn_800A04A0(&mPose, mNode, m26C, mMotion[1].mMotion.fn_800A08D4());
        mPos = mPose.mPos;
        fn_8042AB58(&mPos, &mPrevPos);
        mPrevPos = mPos;
        break;
    case 9:
        mMotion[4].mMotion.fn_800A04A0(&mPose, mNode, m26C, mMotion[4].mMotion.fn_800A08D4());
        mPos = mPose.mPos;
        fn_8042AB58(&mPos, &mPrevPos);
        mPrevPos = mPos;
        break;
    }
}

} // namespace gmk
