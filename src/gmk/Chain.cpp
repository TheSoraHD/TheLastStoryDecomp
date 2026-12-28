#include "math/VecAssign_unk.h"
#include "game/GameConfig_unk.h"
#include "gmk/Chain.h"
#include "atn/Memory.h"
#include "game/CharaManager.h"
#include "game/EnemyManager.h"
#include "game/NpcManager.h"
#include "atn/RenderManager.h"
#include "std/vector.h"

extern "C" float PSVECSquareMag(const atn::Vector3* v); // inferred: squared length
extern "C" void PSMTXTrans(Mtx m, float x, float y, float z);
extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);
extern "C" void C_QUATMtx(atn::Quaternion_unk* q, const Mtx m);
extern "C" void C_QUATRotAxisRad(atn::Quaternion_unk* q, const atn::Vector3* axis, float rad); // inferred: C_QUATRotAxisRad
extern "C" double acos(double x);
extern "C" int sprintf(char* buf, const char* format, ...);
extern "C" CharaManager<PlayerTask>* lbl_8087F8A0; // inferred: player manager
extern "C" GameConfig_unk* lbl_8087F0A8;

// inferred: node names of the characters the chain hangs from (indexed by mDesc->m28)
static const char* sNodes[] = {"const_foot_l", "const_foot_r", "left_chainpoint", "right_chainpoint",
                               "leftfoot",     "rightfoot",    "leftshoulder",    "rightshoulder"};

static inline float SqLength_unk(const atn::Vector3& v) {
    return PSVECSquareMag(&v);
}

#define __MAX_unk(a, b) ((a) > (b) ? (a) : (b))
static inline atn::Vector3 GetCol_unk(const atn::Matrix3x4& m, int i) {
    return atn::Vector3(m.m[0][i], m.m[1][i], m.m[2][i]);
}
// inferred: largest scale axis of a matrix (as in gmk/Bat.cpp)
static inline float MaxScale_unk(const atn::Matrix3x4& mtx) {
    atn::Vector3 s;
    atn::Vector3 az = GetCol_unk(mtx, 2);
    float sz = PSVECMag(&az);
    atn::Vector3 ay = GetCol_unk(mtx, 1);
    float sy = PSVECMag(&ay);
    atn::Vector3 ax = GetCol_unk(mtx, 0);
    float sx = PSVECMag(&ax);
    s.x = sx;
    s.y = sy;
    s.z = sz;
    return __MAX_unk(s.x, __MAX_unk(s.y, s.z));
}
// inferred: m = m * translation(v) (name invented)
#include "math/VecAssign_unk.h"
static inline void Translate_unk(atn::Matrix3x4& m, const atn::Vector3& v) {
    Mtx r;
    Mtx t;
    PSMTXTrans(t, v.x, v.y, v.z);
    PSMTXConcat(m.m, t, r);
    __MtxCopy(m.m, r);
}

// inferred: the same with the components, rotation around y, and the translation by value (names invented)
static inline void Translate3_unk(atn::Matrix3x4& m, float x, float y, float z) { Translate_unk(m, atn::Vector3(x, y, z)); }
static inline void RotateY_unk(atn::Matrix3x4& m, float a) {
    Mtx t;
    Mtx r;
    PSMTXRotRad(r, 'y', a);
    PSMTXConcat(m.m, r, t);
    __MtxCopy(m.m, t);
}
inline float Atan2_unk(float y, float x) { return atan2(y, x); }
static inline atn::Matrix3x4 Translated_unk(const atn::Matrix3x4& m, float x, float y, float z) {
    atn::Matrix3x4 r;
    Mtx t;
    atn::Vector3 v(x, y, z);
    PSMTXTrans(t, v.x, v.y, v.z);
    PSMTXConcat(m.m, t, r.m);
    return r;
}
static inline void Move_unk(atn::Matrix3x4& m, float x, float y, float z) { m = Translated_unk(m, x, y, z); }
static inline void Move2_unk(atn::Matrix3x4& m, const atn::Vector3& p) { Move_unk(m, p.x, p.y - 1.4f, p.z); }
// inferred: translation matrix (the vector below the other temporaries of fn_8043B9E0, 0x44)
static inline void SetTranslation_unk(atn::Matrix3x4& m, float x, float y, float z) {
    atn::Vector3 v(x, y, z);
    PSMTXTrans(m.m, v.x, v.y, v.z);
}

namespace std {
// inferred: the growth of push_back with the allocation written here and not in __alloc_split_unk: one inline level less
// (registers of the capacity, r23, and of the storage, r22, 0x8043BDF4 and 0x8043BE64; stack slots 8-0x10)
template <>
inline void vector<gmk::ChainJoint_unk>::__insert_realloc_unk(size_type n, const gmk::ChainJoint_unk& x) {
    __vec_split_unk<gmk::ChainJoint_unk> buf(&this->mCap);
    size_type cap = __grow_cap_unk(this->mSize + n - this->mCap);
    buf.mData = __vec_alloc_sel_unk<gmk::ChainJoint_unk>::alloc(cap);
    buf.mCap = cap;
    buf.mStart = this->mSize;
    buf.__append_copies_unk(n, x);
    __swap_out_unk(buf);
}
} // namespace std

namespace gmk {

// inferred: adds a joint to the list (name invented)
static inline void AddJoint_unk(std::vector<ChainJoint_unk>& joints, const ChainJoint_unk& joint) {
    joints.push_back(joint);
}

// inferred: matrix of a node, null for a missing node (Model::GetNodeMtx_unk with the pointer advanced in place: the
// load of the node array shares the register of the result, 0x8043C9A4-0x8043C9B4)
static inline atn::Matrix3x4* NodeMtx_unk(atn::Model* model, int node) {
    atn::Matrix3x4* m;
    if (node < 0) {
        m = 0;
    } else {
        m = (atn::Matrix3x4*)model->mMtx.mNodes.mData;
        m += node;
    }
    return m;
}

// inferred: sets the matrix of a joint and returns its position (name invented)
static inline atn::Vector3 SetJointMtx_unk(ChainJointArray_unk& joints, int i, const atn::Matrix3x4& m) {
    joints.mData[i].m1C = m;
    return atn::Vector3(joints.mData[i].m1C.m[0][3], joints.mData[i].m1C.m[1][3], joints.mData[i].m1C.m[2][3]);
}

// inferred: updates the matrix of a joint from its node and returns its position (name invented)
static inline atn::Vector3 UpdateJoint_unk(ChainJointArray_unk& joints, atn::Model* model, int i) {
    joints.mData[i].m1C = *NodeMtx_unk(model, joints.mData[i].mNode);
    return atn::Vector3(joints.mData[i].m1C.m[0][3], joints.mData[i].m1C.m[1][3], joints.mData[i].m1C.m[2][3]);
}

GimmickCommon* Chain::fn_8043B778(atn::Task* parent, GimmickDesc_unk* desc) {
    if (parent != 0) {
        new ((MemoryTag)12, "", "", 0) Chain(parent, desc);
    }
    return 0;
}

Chain::Chain(atn::Task* parent, GimmickDesc_unk* desc)
    : GimmickCommon(parent, desc->mId, desc->mArg), mDesc(desc), mModel(1), mTarget(0), m340(0.97999996f) {
    m54 = 0;
    m68 = 1;
    m6C = desc->mPos;
    m78 = atn::Vector3(0.0f, desc->mRotY, 0.0f);
    m90 = atn::Vector3(1.0f, 1.0f, 1.0f);
    mModel.GetModel_unk()->fn_8008AD4C("it087_00.model", 0);
    mModel.GetModel_unk()->mAC = 5.0f;
}

Chain::~Chain() {}

int Chain::vf0C() {
    if (fn_803EC91C() == 0 && mModel.GetModel_unk()->fn_8008B140() == 0) {
        m54 = 1;
        return 1;
    }
    return 0;
}

// inferred: places the model, then collects the "joint1".."joint10" nodes into the two joint arrays
// logica revisada 2026-12-23
void Chain::fn_8043B9E0() {
    atn::Matrix3x4 mtx;
    SetTranslation_unk(mtx, m6C.x, m6C.y - 1.4f, m6C.z);
    *(atn::Matrix3x4*)mModel.GetModel_unk()->mMtx.m = mtx;
    mModel.GetModel_unk()->m54 = MaxScale_unk(mtx);
    mModel.GetModel_unk()->CalcMatrixStack(0, atn::ModelNodeCallback_unk());
    ChainJoint_unk joint;
    std::vector<ChainJoint_unk> joints;
    for (int i = 0; i < 10; i++) {
        char name[0x20];
        sprintf(name, "joint%d", i + 1);
        int node = mModel.GetNodeNoByName(name, 0);
        if (node >= 0) {
            joint.mNode = node;
            joint.m1C = *(atn::Matrix3x4*)mModel.GetModel_unk()->GetNodeMtx_unk(node);
            AddJoint_unk(joints, joint);
        }
    }
    mNumJoints = joints.size();
    if (mNumJoints > 0) {
        mJoints.reset(new ((MemoryTag)3, "", "", 0) ChainJoint_unk[mNumJoints]);
        for (int i = 0; i < mNumJoints; i++) {
            mJoints[i].mNode = joints[i].mNode;
            mJoints.mData[i].m04 = SetJointMtx_unk(mJoints, i, joints[i].m1C);
            if (i < mNumJoints - 1) {
                atn::Vector3 d = joints[i + 1].m1C.GetTrans_unk() - joints[i].m1C.GetTrans_unk();
                mJoints.mData[i].m58 = PSVECMag(&d);
            } else {
                mJoints.mData[i].m58 = 0.0f;
            }
            mJoints.mData[i].m10 = mJoints.mData[i].m04;
            mLength += mJoints.mData[i].m58;
        }
        mJoints2.reset(new ((MemoryTag)3, "", "", 0) ChainJoint_unk[mNumJoints]);
        for (int i = 0; i < mNumJoints; i++) {
            mJoints2.mData[i] = mJoints[i];
        }
    }
}

void Chain::vf10() {
    if (SqLength_unk(atn::RenderManager::instance_->mCamera.mPos - m6C) > 90000.0f) {
        return;
    }
    if (mTarget == 0) {
        if (mDesc->m20 == 0) {
            mTarget = (CharaTask*)lbl_8087F8A0->mHead;
        } else if (mDesc->m20 == 1) {
            mTarget = (CharaTask*)NpcManager::sInstance->Find_unk(mDesc->m24);
        } else if (mDesc->m20 == 2) {
            mTarget = (CharaTask*)EnemyManager::sInstance->Find_unk(mDesc->m24);
        } else if (mDesc->m20 == 3) {
            mTarget = (CharaTask*)lbl_8087F8A0->Find_unk(mDesc->m24);
        }
        if (mTarget == 0 || !mTarget->IsFlag_unk(2) || mTarget->IsFlag_unk(4)) {
            mTarget = 0;
            return;
        }
        mNode = mTarget->mMotion.GetNodeNoByName(sNodes[mDesc->m28], 0);
        fn_8043B9E0();
    } else if (mTarget->IsFlag_unk(4)) {
        mTarget = 0;
        return;
    }
    fn_8043C508();
}

void Chain::vf14() {
    if (mTarget != 0 && lbl_8087F0A8->mDrawMap != 0) {
        fn_803ED610(mModel.GetModel_unk());
    }
}

void Chain::fn_8043C508() {
    m314 = m6C;
    atn::Matrix3x4 mtx = *(atn::Matrix3x4*)mTarget->mMotion.GetNodeMtx_unk(mNode);
    Translate3_unk(mtx, 0.75f, 0.0f, -0.85f);
    m320 = mtx.GetTrans_unk();
    atn::Vector3 from = m6C;
    m33C = 1.0f;
    Translate3_unk(mtx, 0.0f, 0.0f, 10.0f);
    atn::Vector3 to;
    atn::VecAssign_unk(to, mtx.GetTrans_unk());
    atn::Vector3 dir;
    dir = to - from;
    if (PSVECMag(&dir) > 0.00001f) {
        float a = 1.5707964f + -Atan2_unk(dir.z, dir.x);
        atn::Matrix3x4 m;
        m.SetIdentity();
        Move2_unk(m, m6C);
        RotateY_unk(m, a);
        __MtxCopy(mModel.GetModel_unk()->mMtx.m, m.m);
        mModel.GetModel_unk()->m54 = MaxScale_unk(m);
        mModel.GetModel_unk()->CalcMatrixStack(0, atn::ModelNodeCallback_unk());
        for (int i = 0; i < mNumJoints; i++) {
            mJoints2.mData[i].m04 = UpdateJoint_unk(mJoints2, mModel.GetModel_unk(), i);
        }
    }
    fn_8043CA58();
}

void Chain::fn_8043CA58() {
    int i;
    ChainJoint_unk* tmp = new ((MemoryTag)3, "", "", 0) ChainJoint_unk[mNumJoints];
    for (int i = 0; i < mNumJoints; i++) {
        tmp[i] = mJoints.mData[i];
    }
    for (int i = 0; i < mNumJoints; i++) {
        mJoints.mData[i].m4C.y -= m340 * m33C;
        tmp[i].m04 += mJoints.mData[i].m4C;
    }
    int passes = 20;
    for (int it = 0; it < passes; it++) {
        tmp[0].m04 = m314;
        tmp[mNumJoints - 1].m04 = m320;
        for (i = 0; i < mNumJoints - 1; i++) {
            ChainJoint_unk& a = tmp[i];
            ChainJoint_unk& b = tmp[i + 1];
            atn::Vector3 n;
            atn::Vector3 d = b.m04 - a.m04;
            atn::VecAssign_unk(n, d);
            float len = PSVECMag(&n);
            float k = 0.9f * (a.m58 * m33C - len);
            PSVECNormalize(&n, &n);
            n *= k;
            a.m04 -= n;
            b.m04 += n;
            a.m04.y = a.m04.y > mTarget->mPos.y ? a.m04.y : mTarget->mPos.y;
            b.m04.y = b.m04.y > mTarget->mPos.y ? b.m04.y : mTarget->mPos.y;
        }
    }
    tmp[0].m04 = m314;
    tmp[mNumJoints - 1].m04 = m320;
    for (int i = 0; i < mNumJoints; i++) {
        atn::Vector3 d = tmp[i].m04 - mJoints.mData[i].m04;
        tmp[i].m4C = d;
        mJoints.mData[i].m4C = tmp[i].m4C;
        mJoints.mData[i].m04 += tmp[i].m4C;
    }
    fn_8043CF58();
    for (int i = 0; i < mNumJoints; i++) {
        mJoints.mData[i].m4C = mJoints.mData[i].m04 - mJoints.mData[i].m10;
        mJoints.mData[i].m4C *= 0.9f;
        mJoints.mData[i].m10 = mJoints.mData[i].m04;
    }
    delete[] tmp;
}

// inferred: helpers of fn_8043CF58: results by value (each temporary under the named vectors and quaternions: stack
// slots 0x08, 0x18, 0x28 and 0x38) and copied through an inline; names invented
static inline atn::Vector3 Cross_unk(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 c;
    PSVECCrossProduct(&a, &b, &c);
    return c;
}
static inline atn::Quaternion_unk QuatOf_unk(const atn::Matrix3x4& m) {
    atn::Quaternion_unk q;
    C_QUATMtx(&q, (MtxPtr)m.m);
    return q;
}
static inline atn::Quaternion_unk AxisQuat_unk(const atn::Vector3& axis, float a) {
    atn::Quaternion_unk q;
    C_QUATRotAxisRad(&q, (atn::Vector3*)&axis, a);
    return q;
}
static inline atn::Quaternion_unk QuatMul_unk(const atn::Quaternion_unk& a, const atn::Quaternion_unk& b) {
    atn::Quaternion_unk q;
    PSQUATMultiply((atn::Quaternion_unk*)&a, (atn::Quaternion_unk*)&b, &q);
    return q;
}
static inline void QuatAssign_unk(atn::Quaternion_unk& dst, const atn::Quaternion_unk& src) {
    dst = src;
}
static inline float AcosOf_unk(float x) {
    return acos(x);
}
static inline void PlaceJoint_unk(atn::Matrix3x4& m, const atn::Vector3& pos) {
    m.m[0][3] = pos.x;
    m.m[1][3] = pos.y;
    m.m[2][3] = pos.z;
}

// logica revisada 2026-12-23
void Chain::fn_8043CF58() {
    atn::Matrix3x4 rot;
    for (int i = 0; i < mNumJoints - 1; i++) {
        atn::Vector3 dir;
        atn::VecAssign_unk(dir, mJoints.mData[i + 1].m04 - mJoints.mData[i].m04);
        if (PSVECMag(&dir) > 0.00001f) {
            atn::Quaternion_unk q0;
            atn::Quaternion_unk qr;
            atn::Quaternion_unk r;
            atn::Vector3 cur;
            atn::Vector3 prev;
            atn::Vector3 axis;
            atn::VecAssign_unk(cur, dir);
            if (i == 0) {
                atn::VecAssign_unk(prev, mJoints2.mData[i + 1].m04 - mJoints2.mData[i].m04);
            } else {
                atn::VecAssign_unk(prev, mJoints.mData[i].m04 - mJoints.mData[i - 1].m04);
            }
            PSVECNormalize(&prev, &prev);
            PSVECNormalize(&cur, &cur);
            atn::VecAssign_unk(axis, Cross_unk(prev, cur));
            PSVECNormalize(&axis, &axis);
            float dot = PSVECDotProduct(&prev, &cur);
            dot = dot > 1.0f ? 1.0f : (dot < -1.0f ? -1.0f : dot);
            if (dot < 1.0f) {
                float a = AcosOf_unk(dot);
                rot.SetIdentity();
                if (i == 0) {
                    rot = mJoints2.mData[i].m1C;
                } else {
                    rot = mJoints.mData[i - 1].m1C;
                }
                rot.m[0][3] = 0.0f;
                rot.m[1][3] = 0.0f;
                rot.m[2][3] = 0.0f;
                QuatAssign_unk(q0, QuatOf_unk(rot));
                if (PSVECMag(&axis) > 0.0f) {
                    QuatAssign_unk(r, AxisQuat_unk(axis, a));
                } else {
                    r.x = 0.0f;
                    r.y = 0.0f;
                    r.z = 0.0f;
                    r.w = 1.0f;
                }
                QuatAssign_unk(qr, QuatMul_unk(r, q0));
                Mtx m;
                PSMTXQuat(m, &qr);
                __MtxCopy(rot.m, m);
                rot.m[0][3] = mJoints.mData[i].m04.x;
                rot.m[1][3] = mJoints.mData[i].m04.y;
                rot.m[2][3] = mJoints.mData[i].m04.z;
                mJoints.mData[i].m1C = rot;
            } else {
                if (i != 0) {
                    __MtxCopy(mJoints.mData[i].m1C.m, mJoints.mData[i - 1].m1C.m);
                }
                PlaceJoint_unk(mJoints.mData[i].m1C, mJoints.mData[i].m04);
            }
        } else {
            if (i != 0) {
                __MtxCopy(mJoints.mData[i].m1C.m, mJoints.mData[i - 1].m1C.m);
            }
            PlaceJoint_unk(mJoints.mData[i].m1C, mJoints.mData[i].m04);
        }
    }
    mJoints.mData[mNumJoints - 1].m1C = rot;
    PlaceJoint_unk(mJoints.mData[mNumJoints - 1].m1C, mJoints.mData[mNumJoints - 1].m04);
    for (int i = 0; i < mNumJoints; i++) {
        MtxPtr node = mModel.GetModel_unk()->GetNodeMtx_unk(mJoints.mData[i].mNode);
        *(atn::Matrix3x4*)node = mJoints.mData[i].m1C;
    }
}

int Chain::vf40(GimmickMsg_unk* msg) {
    if (msg != 0) {
        m54 = msg->mType;
    }
    return 0;
}

void Chain::vf3C(atn::Scene* scene) {
    mModel.GetModel_unk()->m1DC = scene;
    mModel.GetModel_unk()->mFlags |= 0x10000;
}
} // namespace gmk
