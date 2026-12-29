#include "atn/Task.h"
#include "atn/ReleaseAssert_unk.h"
#include "atn/Model_unk.h"
#include "atn/Memory.h"
#include "atn/Array_unk.h"
#include "math/Vec.h"
#include "std/vector.h"
#include "atn/EffectSystem_unk.h"

// The real file (0x80239798-0x8024373C, fused with the former std/char_traits_char_8023C080 and
// atn/EffectManager_cont units) goes on after 0x8023B9D0 with the std:: template code it instantiates
// (iostream facets, up to 0x802411B8) and the EfpInfoList loader, and ends with the this-adjusting
// thunks of EffectManager for its IRender base (0x8024372C/0x80243734, emitted by MWCC at the end).

#include "atn/EffectManager.h"
#include "atn/EffectApi_unk.h"
#include "atn/RenderManager.h"

#include "atn/RenderSetting_unk.h"
#include "std/locale_facets_unk.h"
#include "std/string_members.h"
#include "std/ostream_sentry_unk.h"
#include "atn/EfpData_unk.h"
#include "atn/EfpHandle_unk.h"

atn::EffectManager* lbl_8087F3C0; // inferred: the instance (.sbss of this unit, 0x8087F3C0)

namespace atn {

EffectManager* EffectManager::fn_80239798(Task* parent, int a, int b, int c, unsigned int max) {
    if (lbl_8087F3C0 == 0 && parent != 0) {
        lbl_8087F3C0 = new ((MemoryTag)7, "", "", 0) EffectManager(parent, a, b, c, max);
    }
    return lbl_8087F3C0;
}

EffectManager::EffectManager(Task* parent, int a, int b, int c, unsigned int max)
    : Task(parent), mSerial(1), mPaused(0), mFlags(0), mCheckTrace(0), mDrawArg(0) {
    RELEASE_ASSERT_UNK; // codegen: keeps the constructor out of fn_80239798, as in the original
    mSystem.fn_8022B850(a, b, c);
    mMax = max;
    mEntries.reserve(max, 7);
}

EffectManager::~EffectManager() {
    mSystem.fn_8022C2A0();
    lbl_8087F3C0 = 0;
}

void EffectManager::vf10() {
    fn_8023AE34(0, 0, -1);
    mSystem.fn_8023686C(1.0f);
}

void EffectManager::fn_80239C14() {
    mSystem.fn_8023686C(1.0f);
}

void EffectManager::fn_80239C20() {
    if (mSystem.mUpdating == 0) {
        mSystem.mUpdating = 1;
        mSystem.fn_8022C3F0();
        mSystem.mUpdating = 0;
    }
}

void EffectManager::vf14() {
    mSystem.fn_8022C3F0();
    atn::RenderManager::instance_->AddRender(static_cast<IRender*>(this), 0xB, 0.0f);
    if ((mSystem.mFlags & 1) == 1) {
        atn::RenderManager::instance_->AddRender(static_cast<IRender*>(this), 6, 0.0f);
    }
    if ((mSystem.mFlags & 8) == 8) {
        atn::RenderManager::instance_->AddRender(static_cast<IRender*>(this), 4, -10000000.0f);
    }
}

void EffectManager::vf10(RenderManager* view) {
    mSystem.fn_802368B0(mDrawArg);
    mDrawArg = 0;
}

} // namespace atn

using atn::EffectManager;

int EffectManager::fn_80239D58(const void* owner, int group) {
    for (EffectEntry_unk* it = this->mEntries.mData; it != this->mEntries.mData + this->mEntries.size(); it++) {
        if (it->mOwner == owner && (it->mGroup == group || group == -2)) {
            return 1;
        }
    }
    return this->mSystem.fn_80232B98(owner, group);
}

// inferred: data and size of the entries, read through inlines (the end is reloaded every iteration;
// names invented)
static inline EffectEntry_unk* DataOf_unk(EffectEntry_unk* const& data) {
    return data;
}
static inline unsigned int SizeOf_unk(const unsigned int& size) {
    return size;
}

void EffectManager::fn_80239DAC(const void* owner, int group, int flag) {
    int found = 0;
    EffectEntry_unk* it = this->mEntries.mData;
    while (it != DataOf_unk(this->mEntries.mData) + SizeOf_unk(this->mEntries.size())) {
        if (it->mOwner == owner && (it->mGroup == group || group == -2)) {
            if (flag == 0) {
                it = this->Erase_unk(it);
            } else {
                it->mFrame = -1;
                it++;
            }
            found = 1;
        } else {
            it++;
        }
    }
    if (this->mSystem.mInsts != 0) {
        int r = this->mSystem.fn_80232D04(owner, group, flag);
        found = (found != 0 || r > 0) ? 1 : 0;
    }
    atn::EffectManagerCallback* listener = this->mSystem.mListener;
    if (listener != 0 && this->mSystem.mReplaying == 0 && found != 0) {
        EffectEvent_unk event;
        event.mType = 1;
        event.mRes = 0;
        event.mOwner = owner;
        event.mGroup = group;
        event.mFlags = 0;
        event.m5C = flag;
        event.m58 = 0;
        event.mHandle = 0;
        event.mLayer = this->mSystem.mLayer;
        listener->vf08(&event);
    }
}

// inferred: int index converted to the unsigned operator[] (the index is incremented before the offset)
void EffectManager::fn_8023A02C(const void* owner, int group, unsigned int flags) {
    EffectEntry_unk* e;
    for (int i = 0; i < this->mEntries.size(); i++) {
        e = &this->mEntries[(unsigned int)i];
        if (e->mOwner == owner && (e->mGroup == group || group == -2)) {
            e->mFlags |= flags;
        }
    }
    if (this->mSystem.mInsts != 0) {
        this->mSystem.fn_80232FF4(owner, group, flags);
    }
}

// inferred: int index converted to the unsigned operator[] (the index is incremented before the offset)
void EffectManager::fn_8023A098(const void* owner, int group, unsigned int flags) {
    EffectEntry_unk* e;
    unsigned int mask = ~flags;
    for (int i = 0; i < this->mEntries.size(); i++) {
        e = &this->mEntries[(unsigned int)i];
        if (e->mOwner == owner && (e->mGroup == group || group == -2)) {
            e->mFlags &= mask;
        }
    }
    if (this->mSystem.mInsts != 0) {
        this->mSystem.fn_802330A4(owner, group, flags);
    }
}

void EffectManager::fn_8023A108(const void* owner, int group, int count) {
    for (int i = 0; i < count; i++) {
        this->fn_8023AE34(owner, group, -1);
    }
    if (this->mSystem.mInsts != 0) {
        this->mSystem.fn_80232BEC(owner, group, count);
    }
}

namespace atn {

// inferred: int index converted to the unsigned operator[] (the index is incremented before the offset)
void EffectManager::fn_8023A184(const void* owner, int group, const EffectColor_unk* color) {
    EffectEntry_unk* e;
    for (int i = 0; i < mEntries.size(); i++) {
        e = &mEntries[(unsigned int)i];
        if (e->mOwner == owner && (e->mGroup == group || group == -2)) {
            e->mColor.r = color->r;
            e->mColor.g = color->g;
            e->mColor.b = color->b;
            e->mColor.a = color->a;
        }
    }
    mSystem.fn_80233158(owner, group, color);
}

void EffectManager::fn_8023A1F4(const void* owner, int group, const atn::Vector3* vec) {
    EffectEntry_unk* e;
    for (int i = 0; i < mEntries.size(); i++) {
        e = &mEntries[i];
        if (e->mOwner == owner && (e->mGroup == group || group == -2)) {
            e->m34 = *vec;
        }
    }
    mSystem.fn_802331B0(owner, group, vec);
}

// inferred: int index converted to the unsigned operator[] (the index is incremented before the offset)
void EffectManager::fn_8023A254(const void* owner, int group, float rate) {
    EffectEntry_unk* e;
    for (int i = 0; i < mEntries.size(); i++) {
        e = &mEntries[(unsigned int)i];
        if (e->mOwner == owner && (e->mGroup == group || group == -2)) {
            e->mRate = rate;
        }
    }
    mSystem.fn_80233260(owner, group, rate);
}

void EffectManager::fn_8023A2A8(void* owner) {
    mSystem.fn_80232ACC(owner);
    NotifyStop_unk(owner, 0, 0, 0, 0, 0, 0);
}

void EffectManager::fn_8023A340(EfpFile* res) {
    EffectEntry_unk* it = mEntries.mData;
    while (it != mEntries.mData + mEntries.size()) {
        if (it->mRes == res) {
            EfpData_unk* emitters = res->mResource;
            for (unsigned int i = 0; i < emitters->mCount; i++) {
                if (it->mEmitter < 0 || it->mEmitter == i) {
                    if (emitters->mElems[i].m00 != 0) {
                        int handle = it->mHandle + i;
                        StopEmitter_unk(handle, 0);
                    }
                }
            }
            it = Erase_unk(it);
        } else {
            it++;
        }
    }
}

void EffectManager::fn_8023A5A8(int clear) {
    if (clear != 0) {
        mEntries.clear();
    }
    mSystem.fn_80232E48();
}

void EffectManager::fn_8023A60C(int layer) {
    mSystem.fn_80232ED4(layer);
}

void EffectManager::fn_8023A614(int arg) {
    fn_8023AE34(0, 0, arg);
    mSystem.fn_80232F84(arg);
}

void EffectManager::fn_8023A664(void* arg) {
    mDrawArg = arg;
    vf14();
}

void EffectManager::fn_8023A678(unsigned int max) {
    mSystem.fn_8022BEAC(max);
}

} // namespace atn

// codegen: stands for the debug dump of the loaded .efp files (a CSV through an ostringstream), which the linker
// stripped: only its strings are left at the start of the pool. Approved 2026-12-18 (decisiones-20261218)
extern "C" const char* fn_EfpInfoList_unk() { return "EfpInfoList"; }

// the resource is read into a local before the stack arguments, as in the original
// note: the last integer argument is not used
void* EffectManager::fn_8023A680(atn::EffFile* res, int a, int b, const void* target, const atn::Vector3* pos,
                                 const atn::Vector3* rot, const EffectColor_unk* color, int d, int e, int f,
                                 float scale) {
    if (res->mResource == 0) {
        return 0;
    }
    fn_80232AC4(res);
    void* data = res->mResource;
    void* effect = this->mSystem.fn_8022FAC4(data, a, b, target, pos, rot, color, d, e, scale);
    if (this->mCheckTrace != 0) {
        unsigned int flags = 0;
        if (strstr(res->mLoader.fn_80473F18(), "ef_mr") != 0) {
            flags |= 0x18;
        }
        if (flags != 0) {
            this->mSystem.fn_802348E4(effect, flags);
        }
    }
    if (this->mSystem.mListener != 0 && this->mSystem.mReplaying == 0) {
        EffectEvent_unk event;
        event.mType = 0;
        event.mRes = res;
        event.mOwner = fn_80232B88();
        event.mGroup = fn_80232B90();
        event.mFlags = this->mFlags;
        event.m58 = fn_802346B4();
        event.mHandle = (int)effect;
        event.mModel = (void*)a;
        event.m0C = b;
        event.m10 = target;
        event.mPos = (pos != 0) ? *pos : atn::Vector3(0.0f, 0.0f, 0.0f);
        event.mRot = (rot != 0) ? *rot : atn::Vector3(0.0f, 0.0f, 0.0f);
        event.mScale = scale;
        event.mColor = (color != 0) ? *color : EffectColor_unk(1.0f, 1.0f, 1.0f, 1.0f);
        event.m40 = d;
        event.m44 = e;
        event.mLayer = this->mSystem.mLayer;
        this->mSystem.mListener->vf08(&event);
    }
    return effect;
}

int EffectManager::fn_8023A8B4(atn::EfpFile* res, void* model, void* node, const atn::Vector3& pos,
                               const atn::Vector3& rot, const EffectColor_unk& color, int emitter, int arg8, int arg9,
                               float scale) {
    if (res->mResource == 0) {
        return 0;
    }
    if (this->mEntries.size() >= this->mMax) {
        return 0;
    }
    this->mSerial++;
    if (this->mSerial >= 0x10000) {
        this->mSerial = 1;
    }
    EffectEntry_unk entry;
    entry.mRes = res;
    entry.mOwner = fn_80232B88();
    entry.mGroup = fn_80232B90();
    entry.mFlags = this->mFlags;
    if (this->mSystem.m78 != 0) {
        entry.mFlags |= 0x20;
    }
    if (this->mSystem.m7C != 0) {
        entry.mFlags |= 0x100;
    }
    if (node != 0) {
        entry.mTarget = node;
        entry.mFlags |= 0x10000;
    } else {
        entry.mTarget = model;
    }
    entry.mFrame = 0;
    entry.mPos = pos;
    entry.mRot = rot;
    entry.mScale = scale;
    entry.m34.x = 0.0f;
    entry.m34.y = 0.0f;
    entry.m34.z = 0.0f;
    entry.mHandle = this->mSerial << 16;
    entry.mEmitter = emitter;
    entry.m46 = arg8;
    entry.mLayer = this->mSystem.mLayer;
    entry.m4A = this->mSystem.m70;
    entry.mColor = color;
    entry.mRate = 1.0f;
    entry.mTime = 0.0f;
    this->mEntries.push_back(entry);
    return this->mSerial;
}

namespace atn {

// inferred: the rotation matrix of three angles, z then y then x (inlined by fn_8023AE34; name invented)
static inline void RotationZYX_unk(atn::Matrix3x4& m, const atn::Vector3& rot) {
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

// inferred: step of the clock and color of the emitters (names invented)
static inline float Step_unk(const atn::RenderConfig* c) { return c->m3A4; }
static inline EffectColor_unk MulColor_unk(const EfpElem_unk* e, const EffectColor_unk& c) {
    return EffectColor_unk(e->mColor1 * c.r, e->mColor2 * c.g, e->mColor3 * c.b, e->mColor0 * c.a);
}

// codegen: the two erases of fn_8023AE34 (as Erase_unk of the class; names invented). In the first one the pointer to the
// data is read through a cast in the comparison: the original does not join it with the read of the index in the
// optimizer (mData in r0 and mSize in r3: 0x8023AEE4 lwz r3, 0xD8; 0x8023AEE8 lwz r0, 0xE0; in Erase_unk, crossed)
static inline EffectEntry_unk* EraseStopped_unk(SimpleVector<EffectEntry_unk>& v, EffectEntry_unk* it) {
    if (it == *(EffectEntry_unk**)&v.mData + v.size()) {
        return v.mData + v.size();
    }
    int index = it - v.mData;
    for (unsigned int i = index; i < v.size() - 1; i++) {
        v.mData[i] = v.mData[i + 1];
    }
    v.mSize = v.size() - 1;
    return v.mData + index;
}
// inferred: the data are read before the size is written (0x8023B6BC)
static inline EffectEntry_unk* EraseEnded_unk(SimpleVector<EffectEntry_unk>& v, EffectEntry_unk* it) {
    if (it == v.mData + v.size()) {
        return v.mData + v.size();
    }
    int index = it - v.mData;
    for (unsigned int i = index; i < v.mSize - 1; i++) {
        v.mData[i] = v.mData[i + 1];
    }
    EffectEntry_unk* data = v.mData;
    v.mSize = v.mSize - 1;
    return data + index;
}

// codegen: advances the entries and emits their particles
void EffectManager::fn_8023AE34(const void* owner, int group, int arg) {
    if (mPaused != 0) {
        return;
    }
    EfpElem_unk* em;
    EfpData_unk* emitters;
    EffectEntry_unk* it;
    it = mEntries.mData;
    while (it != mEntries.mData + mEntries.size()) {
        if ((it->mFlags & 2) == 2) {
            it++;
            continue;
        }
        if (it->mFrame < 0) {
            if (mSystem.fn_802346BC(it->mHandle) == 0) {
                it = EraseStopped_unk(mEntries, it);
            } else {
                it++;
            }
            continue;
        }
        if (owner != 0 && !(it->mOwner == owner && (it->mGroup == group || group == -2))) {
            it++;
            continue;
        }
        if (arg >= 0 && it->mLayer != arg) {
            it++;
            continue;
        }
        it->mTime = it->mRate * Step_unk(lbl_8087EFA8) + it->mTime;
        while (it->mTime >= 1.0f) {
            emitters = it->mRes->mResource;
            for (unsigned int i = 0; i < emitters->mCount; i++) {
                if (it->mEmitter >= 0 && it->mEmitter != i) {
                    continue;
                }
                em = &emitters->mElems[i];
                if (em->m00 == 0) {
                    continue;
                }
                int handle = it->mHandle + i;
                if (em->mStart == it->mFrame) {
                    unsigned int mode = em->mParent;
                    void* target = it->mTarget;
                    if (target != 0) {
                        if ((it->mFlags & 0x10000) == 0x10000) {
                            if (mode == 3) {
                                target = (unsigned char*)it->mTarget + 0x30;
                                mode = 5;
                            } else if (mode == 4) {
                                atn::Model* model = (atn::Model*)(*(unsigned char**)((unsigned char*)target + 4) + 0x10);
                                int index = model->fn_800928B0(em->mNode, 0);
                                void* nodes;
                                if (index >= 0 && (nodes = *(void**)((unsigned char*)it->mTarget + 0x80)) != 0) {
                                    target = (unsigned char*)nodes + index * 0x30;
                                    mode = 5;
                                } else {
                                    mode = 0;
                                }
                            }
                        } else if (mode == 4) {
                            void* node = ((atn::Model*)target)->GetNodeMtxByHash_unk(em->mNode);
                            if (node != 0) {
                                target = node;
                                mode = 5;
                            } else {
                                mode = 0;
                            }
                        }
                    } else if (mode > 1) {
                        mode = 0;
                    }
                    atn::Vector3 offset = em->mPos;
                    atn::Vector3 rot = em->mRot;
                    float scale = em->mScale;
                    EffectColor_unk color = MulColor_unk(em, it->mColor);
                    atn::Matrix3x4 m;
                    RotationZYX_unk(m, it->mRot);
                    PSMTXMultVec(m.m, &offset, &offset);
                    offset *= it->mScale;
                    offset += it->mPos;
                    rot += it->mRot;
                    scale *= it->mScale;
                    mSystem.mLayer = it->mLayer;
                    mSystem.m70 = it->m4A;
                    fn_80232B7C(it->mOwner, it->mGroup);
                    fn_802346AC(handle);
                    fn_8023A680(&em->mLoader, it->m46, mode, target, &offset, &rot, &color, em->m40, em->m44, 1, scale);
                    mSystem.fn_80234764(handle, &it->m34);
                    mSystem.fn_802346F0(handle, it->mFlags);
                    fn_80232B7C(0, 0);
                    fn_802346AC(0);
                    mSystem.m70 = 0;
                    mSystem.mLayer = 0;
                } else if (em->mEnd != 0 && em->mEnd == it->mFrame) {
                    StopEmitter_unk(handle, 1);
                }
            }
            it->mFrame++;
            it->mTime -= 1.0f;
        }
        int end = it->mRes->mResource->mEnd;
        if (it->mFrame >= end && end != 0 && mSystem.fn_802346BC(it->mHandle) == 0) {
            it = EraseEnded_unk(mEntries, it);
        } else {
            it++;
        }
    }
}

void EffectManager::fn_8023B71C(EffectManager* mgr, int handle) {
    fn_802346AC(handle);
}

// Replays a recorded event.
int EffectManager::fn_8023B724(EffectEvent_unk* event) {
    int result = 0;
    switch (event->mType) {
    case 0:
        fn_80232B7C(event->mOwner, event->mGroup);
        fn_802346AC(event->m58);
        result = (int)fn_8023A680((atn::EffFile*)event->mRes, (int)event->mModel, event->m0C, event->m10, &event->mPos,
                                  &event->mRot, &event->mColor, event->m40, event->m44, 1, event->mScale);
        fn_8023A02C(event->mOwner, event->mGroup, event->mFlags);
        break;
    case 1:
        if (event->mRes != 0) {
            fn_8023A2A8(event->mRes);
        } else if (event->m58 != 0) {
            StopEmitter_unk(event->m58, event->m5C);
        } else if (event->mHandle != 0) {
            StopEffect_unk((void*)event->mHandle, event->m5C);
        } else {
            fn_80239DAC(event->mOwner, event->mGroup, event->m5C);
        }
        break;
    }
    return result;
}

} // namespace atn

#include "std/num_put_float_unk.h"

// codegen: dead function (the linker removed it): what is left of the debug dump of the loaded .efp files, a CSV written
// through an ostream: its strings are in the pool behind "ef_mr" (0x807430CF), and the copies of the facets of
// basic_ostream::operator<<(int) are the only trace of the output
void fn_EfpInfoDump_unk(std::basic_ostream<char>& out, const char** text, int count, unsigned long size) {
    text[0] = "filename,emit,ptcl,model,trace,vertex,";
    out << count;
    text[1] = ",";
    if (size == 0xFFFFFFFF) {
        __msl_error("tree::insert length error");
    }
}

#include "std/locale_facet_dtor_unk.h"

// inferred: the ids of the MSL numeric facets used by the stream output of fn_EfpInfoDump_unk (its code is not in the
// DOL); their weak copies are instantiated when the file ends (std/locale_late_unk.h)
namespace std {
template locale::id num_put<char>::id;
template locale::id numpunct<char>::id;
} // namespace std

#include "std/locale_late_unk.h"

// codegen: explicit instantiation: the string of reserve() goes before the ones of do_replace() in the pool
template void std::basic_string<char>::reserve(std::basic_string<char>::size_type);
