#include "math/VecAssign_unk.h"
#include "game/GameConfig_unk.h"
#include "atn/MapModelCache_unk.h"
#include "gmk/Lemon.h"
#include "game/CharaTask.h"
#include "atn/Csv.h"
#include "atn/Memory.h"

extern "C" int strcmp(const char* a, const char* b);
extern "C" int atoi(const char* s);
extern "C" int rand();
extern "C" int sprintf(char* buf, const char* format, ...);
extern "C" char lbl_8087D710[2]; // inferred: field separators of the tab CSV
extern "C" float fn_800DC288(const char* s); // inferred: string to float
extern "C" float PSVECSquareMag(const atn::Vector3* v); // inferred: squared length
extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);
extern "C" void PSMTXScale(Mtx m, float x, float y, float z);
extern "C" atn::Matrix3x4 lbl_807C7060; // inferred: identity matrix
// inferred: name buffer (.bss of this unit)
extern "C" {
char lbl_807C88A0[0x40];
}
extern "C" MapModelCache_unk* fn_8009F788(const char* name); // inferred: finds or loads a building model
extern "C" GameConfig_unk* lbl_8087F0A8;
#include "atn/ColliManager_unk.h"
// inferred: sphere test, returns the number of results
// inferred: rotation matrix z * y * x (same as GimmickCommon.cpp)
static inline void __MakeRotation_unk(atn::Matrix3x4& m, const atn::Vector3& r) {
    m.SetIdentity();
    if (r.z != 0.0f) {
        Mtx t;
        Mtx a;
        PSMTXRotRad(a, 'z', r.z);
        PSMTXConcat(m.m, a, t);
        __MtxCopy(m.m, t);
    }
    if (r.y != 0.0f) {
        Mtx t;
        Mtx a;
        PSMTXRotRad(a, 'y', r.y);
        PSMTXConcat(m.m, a, t);
        __MtxCopy(m.m, t);
    }
    if (r.x != 0.0f) {
        Mtx t;
        Mtx a;
        PSMTXRotRad(a, 'x', r.x);
        PSMTXConcat(m.m, a, t);
        __MtxCopy(m.m, t);
    }
}
static inline void __SetTrans_unk(atn::Matrix3x4& m, float x, float y, float z) {
    m.m[0][3] = x;
    m.m[1][3] = y;
    m.m[2][3] = z;
}
// inferred: sphere passed to the collision test
// inferred: segment from the base to the top of the object (unused)
struct LemonSegment_unk {
    LemonSegment_unk() {}
    LemonSegment_unk(const atn::Vector3& a, const atn::Vector3& b) : mA(a), mB(b) {}
    atn::Vector3 mA;
    atn::Vector3 mB;
};

// inferred: the four members are cleared from one local: with four literal zeros the `li r10, 0` of 0x80415FA8 comes out in r0
// and the 60 instructions of the first block of Lemon::fn_80415F6C in another order
inline atn::ColliResult_unk::ColliResult_unk(int) {
    int zero = 0;
    m34 = (void*)zero;
    m38 = (atn::ColliBase*)zero;
    m3C = zero;
    m40 = (void*)zero;
}

namespace gmk {

GimmickCommon* Lemon::fn_8041524C(atn::Task* parent, int id, int arg) {
    if (parent != 0) {
        return new ((MemoryTag)12, "", "", 0) Lemon(parent, id, arg);
    }
    return 0;
}

GimmickCommon* Lemon::fn_8041537C(atn::Task* parent, GimmickDesc_unk* desc) {
    if (parent != 0) {
        return new ((MemoryTag)12, "", "", 0) Lemon(parent, desc->mId, desc->mArg);
    }
    return 0;
}

// inferred: model of a gimmick id (name invented)
static MapModelCache_unk* GetData_unk(int id) {
    sprintf(lbl_807C88A0, "gm%03d_%03d.building", id / 1000, id % 1000);
    return fn_8009F788(lbl_807C88A0);
}

Lemon::Lemon(atn::Task* parent, int id, int arg)
    : GimmickCommon(parent, id, arg), mInst(GetData_unk(id)), mVel(0.0f, 0.0f, 0.0f), mRadius(3.0f), mBounce(0.3f),
      mFriction(0.8f), m194(0), m198(-1) {
    m54 = 0;
    mInst.mData->mModel.mAC = 2.0f;
}

Lemon::~Lemon() {}

int Lemon::vf0C() {
    return fn_803EC91C() == 0;
}

void Lemon::vf10() {
    if (m54 == 0) {
        Start();
    }
    m6C.y += 0.5f;
    atn::Matrix3x4 mtx;
    mtx = lbl_807C7060;
    atn::Matrix3x4 rot;
    __MakeRotation_unk(rot, m78);
    Mtx scale;
    PSMTXScale(scale, m90.x, m90.y, m90.z);
    PSMTXConcat(scale, mtx.m, mtx.m);
    PSMTXConcat(rot.m, mtx.m, mtx.m);
    atn::Matrix3x4 offset;
    __MakeRotation_unk(offset, m84);
    PSMTXConcat(offset.m, mtx.m, mtx.m);
    __SetTrans_unk(mtx, m6C.x, m6C.y, m6C.z);
    mInst.fn_8009EE30(mtx);
    m6C.y -= 0.5f;
    if (m54 == 2) {
        fn_80415F6C();
    }
}

void Lemon::vf14() {
    if (m54 == 1) {
        return;
    }
    mInst.m64 = 0;
    mInst.fn_8009E6EC(1);
}

int Lemon::vf1C() {
    int ret = 0;
    if (mInst.mData->fn_8009FFCC() != 0) {
        ret = 1;
    }
    return ret;
}

void Lemon::vf20() {
    atn::CsvTab csv((const char*)mBinary.fn_80470580(), mBinary.fn_8047059C());
    csv.fn_8005BCE8(lbl_8087D710);
    do {
        const char* field = csv.fn_8005B9CC();
        if (field[0] == ';') {
            continue;
        }
        if (strcmp(field, "PARAM") == 0) {
            mRadius = fn_800DC288(csv.fn_8005B9CC());
            mBounce = fn_800DC288(csv.fn_8005B9CC());
            mFriction = fn_800DC288(csv.fn_8005B9CC());
            m194 = atoi(csv.fn_8005B9CC());
        }
    } while (csv.fn_8005BBF8() != 0);
}

void Lemon::Start() {
    m54 = 2;
    atn::Matrix3x4 mtx;
    mtx = lbl_807C7060;
    atn::Matrix3x4 rot;
    __MakeRotation_unk(rot, m78);
    Mtx scale;
    PSMTXScale(scale, m90.x, m90.y, m90.z);
    PSMTXConcat(scale, mtx.m, mtx.m);
    PSMTXConcat(rot.m, mtx.m, mtx.m);
    atn::Matrix3x4 offset;
    __MakeRotation_unk(offset, m84);
    PSMTXConcat(offset.m, mtx.m, mtx.m);
    __SetTrans_unk(mtx, m6C.x, m6C.y, m6C.z);
    mInst.fn_8009EE30(mtx);
}

int Lemon::vf40(GimmickMsg_unk* msg) {
    if (msg == 0) {
        return 0;
    }
    switch (msg->mType) {
    case 0:
        Start();
        break;
    case 1:
    case 2:
    case 4:
        m54 = msg->mType;
        break;
    case 3:
        m54 = 2;
        mVel.Assign_unk(msg->m10->m574);
        mVel.y = 2.0f;
        mVel *= 1.0f + 0.2f * (rand() % 1001 / 1000.0f) - 0.1f;
        break;
    }
    return m54;
}

// inferred: product and negation of a vector by value (stack of the reflected velocity); names invented
static inline atn::Vector3 Scale_unk(const atn::Vector3& a, float s) { return a * s; }
static inline atn::Vector3 Neg_unk(const atn::Vector3& a) { return atn::Vector3(-a.x, -a.y, -a.z); }

// inferred: `seg` is never read: the original fills it (0xA8 and 0xB4 of the stack, 0x80416004-0x80416030)
void Lemon::fn_80415F6C() {
    if (m54 != 2) {
        return;
    }
    LemonSegment_unk seg;
    mVel.y += -98.1f / (float)(lbl_8087F0A8->m030 * lbl_8087F0A8->m030);
    seg.mA = m6C;
    seg.mB = m6C + atn::Vector3(0.0f, mRadius, 0.0f);
    atn::ColliResult_unk res(0);
    atn::ColliSphereShape_unk sphere;
    sphere.mCenter = m6C;
    sphere.mCenter.y += mRadius;
    sphere.mRadius = mRadius;
    if (fn_80416268(&res, &sphere.mCenter, &mVel, sphere.mRadius) != 0) {
        atn::Vector3 newPos = res.m10 - atn::Vector3(0.0f, mRadius, 0.0f);
        atn::Vector3 d = newPos - (m6C + mVel);
        if (PSVECSquareMag(&d) > 0.0f) {
            PSVECNormalize(&d, &d);
        }
        float dot = PSVECDotProduct(&d, &mVel);
        atn::Vector3 proj = Scale_unk(d, dot);
        atn::Vector3 tang = mVel - proj;
        mVel = Neg_unk(proj) * mBounce + tang * mFriction;
        m6C = newPos;
    } else {
        m6C += mVel;
    }
}

// inferred: name invented
static inline float DistSq_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return (a - b).LengthSq_unk();
}
int Lemon::fn_80416268(atn::ColliResult_unk* out, const atn::Vector3* pos, const atn::Vector3* vel, float radius) {
    int hit = 0;
    int count = 0;
    atn::ColliResult_unk* results = lbl_8087EE98->mResults;
    void* obj = 0;
    unsigned int flags = 0;
    atn::ColliSphereShape_unk sphere;
    atn::Vector3 v = *vel;
    sphere.mCenter = *pos;
    sphere.mRadius = radius;
    // inferred: never read; the original keeps its three dead stores (0.0f in 0x98, 1.0f in 0x0C, 0.0f in 0x1C of the stack)
    atn::Vector3 up(0.0f, 1.0f, 0.0f);
    if (PSVECSquareMag(&v) > 0.25f * (radius * radius)) {
        atn::ColliResult_unk res;
        atn::Vector3 to = v + *pos;
        if (lbl_8087EE98->fn_8004ED34(&res, pos, &to, 0xE, 0, 0) != 0) {
            v = res.m04 - *pos;
            v += res.m1C * radius * 0.5f;
        }
    }
    while (count <= 1) {
        atn::Vector3 prev;
        atn::VecAssign_unk(prev, sphere.mCenter);
        sphere.mCenter += v;
        int n = lbl_8087EE98->fn_8004CCA0(results, 0x100, &sphere, 0xE, 0, 0);
        if (n == 0) {
            break;
        }
        float minDist = 1e16f;
        int best = -1;
        for (int i = 0; i < n; i++) {
            float dist = DistSq_unk(prev, results[i].m04);
            if (minDist > dist) {
                minDist = dist;
                best = i;
            }
        }
        if (best < 0) {
            break;
        }
        hit = 1;
        count++;
        atn::VecAssign_unk(v, sphere.mCenter - results[best].m10);
        atn::Vector3 lift = results[best].m1C * 0.001f;
        sphere.mCenter = results[best].m10 + lift;
        float dot = PSVECDotProduct(&v, &results[best].m1C);
        atn::Vector3 along = results[best].m1C * dot;
        v -= along;
    }
    if (out != 0) {
        out->m10 = sphere.mCenter;
        out->m04 = sphere.mCenter;
        out->m34 = obj;
        out->m3C = flags;
    }
    return hit;
}

void Lemon::vf6C(atn::MindowsFolder* menu) {}

int Lemon::vf60() {
    return m54 == 2;
}

} // namespace gmk
