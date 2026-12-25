#include "atn/Task.h"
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
extern "C" atn::RenderConfig* lbl_8087EFA8; // inferred: render settings
#include "std/locale_facets_unk.h"
#include "atn/EfpData_unk.h"
#include "atn/EfpHandle_unk.h"
#include "std/ostream_sentry_unk.h"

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
    ((void)0); // inferred: keeps the constructor out of fn_80239798, as in the original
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
    for (EffectEntry_unk* it = this->mEntries.mData; it != this->mEntries.mData + this->mEntries.mSize; it++) {
        if (it->mOwner == owner && (it->mGroup == group || group == -2)) {
            return 1;
        }
    }
    return this->mSystem.fn_80232B98(owner, group);
}

// NONMATCHING: 97% - the original reloads the end of the array in the erase (ours reuses the loop test)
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
    while (it != DataOf_unk(this->mEntries.mData) + SizeOf_unk(this->mEntries.mSize)) {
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
    for (int i = 0; i < this->mEntries.mSize; i++) {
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
    for (int i = 0; i < this->mEntries.mSize; i++) {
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
    for (int i = 0; i < mEntries.mSize; i++) {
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
    for (int i = 0; i < mEntries.mSize; i++) {
        e = &mEntries[(unsigned int)i];
        if (e->mOwner == owner && (e->mGroup == group || group == -2)) {
            e->m34 = *vec;
        }
    }
    mSystem.fn_802331B0(owner, group, vec);
}

// inferred: int index converted to the unsigned operator[] (the index is incremented before the offset)
void EffectManager::fn_8023A254(const void* owner, int group, float rate) {
    EffectEntry_unk* e;
    for (int i = 0; i < mEntries.mSize; i++) {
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
    while (it != mEntries.mData + mEntries.mSize) {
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

// inferred: stands for the debug dump of the loaded .efp files (a CSV through an ostringstream), which the linker
// stripped: only its strings are left at the start of the pool. Approved 2026-12-18 (decisiones-20261218)
extern "C" const char* fn_EfpInfoList_unk() { return "EfpInfoList"; }

// the resource is read into a local before the stack arguments, as in the original
// note: the last integer argument is not used
void* EffectManager::fn_8023A680(atn::EffFile* res, int a, int b, const void* target, const atn::Vector3* pos, const atn::Vector3* rot, const EffectColor_unk* color, int d, int e, int f, float scale) {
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

int EffectManager::fn_8023A8B4(atn::EfpFile* res, void* model, void* node, const atn::Vector3& pos, const atn::Vector3& rot, const EffectColor_unk& color, int emitter, int arg8, int arg9, float scale) {
    if (res->mResource == 0) {
        return 0;
    }
    if (this->mEntries.mSize >= this->mMax) {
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

// inferred: the two erases of fn_8023AE34 (as Erase_unk of the class; names invented). In the first one the pointer to the
// data is read through a cast in the comparison: the original does not join it with the read of the index in the
// optimizer (mData in r0 and mSize in r3: 0x8023AEE4 lwz r3, 0xD8; 0x8023AEE8 lwz r0, 0xE0; in Erase_unk, crossed)
static inline EffectEntry_unk* EraseStopped_unk(SimpleVector<EffectEntry_unk>& v, EffectEntry_unk* it) {
    if (it == *(EffectEntry_unk**)&v.mData + v.mSize) {
        return v.mData + v.mSize;
    }
    int index = it - v.mData;
    for (unsigned int i = index; i < v.mSize - 1; i++) {
        v.mData[i] = v.mData[i + 1];
    }
    v.mSize = v.mSize - 1;
    return v.mData + index;
}
// inferred: the data are read before the size is written (0x8023B6BC)
static inline EffectEntry_unk* EraseEnded_unk(SimpleVector<EffectEntry_unk>& v, EffectEntry_unk* it) {
    if (it == v.mData + v.mSize) {
        return v.mData + v.mSize;
    }
    int index = it - v.mData;
    for (unsigned int i = index; i < v.mSize - 1; i++) {
        v.mData[i] = v.mData[i + 1];
    }
    EffectEntry_unk* data = v.mData;
    v.mSize = v.mSize - 1;
    return data + index;
}

// inferred: advances the entries and emits their particles
void EffectManager::fn_8023AE34(const void* owner, int group, int arg) {
    if (mPaused != 0) {
        return;
    }
    EfpElem_unk* em;
    EfpData_unk* emitters;
    EffectEntry_unk* it;
    it = mEntries.mData;
    while (it != mEntries.mData + mEntries.mSize) {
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
                                int index = ((atn::Model*)(*(unsigned char**)((unsigned char*)target + 4) + 0x10))->fn_800928B0(em->mNode, 0);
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
        result = (int)fn_8023A680((atn::EffFile*)event->mRes, (int)event->mModel, event->m0C, event->m10, &event->mPos, &event->mRot, &event->mColor, event->m40, event->m44, 1, event->mScale);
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

// MSL_C math (sign and class of a double)
extern "C" int __signbitd(double);
extern "C" int __fpclassifyd(double);

namespace std {

template <class T, class Tr, class A>
inline void basic_string<T, Tr, A>::__pop_back_unk() {
    if (!is_long()) {
        size_type n = mShortFlags.mSize;
        mShort.mData[--n] = 0;
        mShortFlags.mSize = n;
    } else {
        size_type n = mLong.mSize - 1;
        mLong.mData[n] = 0;
        mLong.mSize = n;
    }
}
template <class T, class Tr, class A>
inline basic_string<T, Tr, A>& basic_string<T, Tr, A>::__erase_at_unk(const T* p) {
    return replace(p - &*begin(), 1, (const T*)0, (const T*)0);
}

template <class C>
inline void __append_n_unk(basic_string<C>& s, size_t n, C c) {
    s.replace(s.size(), 0, n, c);
}
// inferred: push_back, append(n, c) and insert(iterator, c) of the string as inlined here (size and count are
// evaluated before the tag of the iterator is copied)
template <class C>
inline void __append_unk(basic_string<C>& s, C c) {
    size_t n = s.size();
    random_access_iterator_tag tag;
    s.do_replace(n, 0, &c, &c + 1, tag);
}
// inferred: a zero with precision zeros after the decimal point (used twice by the fixed format)
template <class C>
inline void __put_zero_unk(ios_base& str, basic_string<C>& s, C zero, C dp) {
    int p = str.mPrecision;
    s = zero;
    if ((str.flags() & __showpoint_unk) != 0 || p > 0) {
        __append_unk<C>(s, dp);
    }
    __append_n_unk<C>(s, p, zero);
}
template <class C>
inline void __insert_unk(basic_string<C>& s, typename basic_string<C>::const_iterator i, C c) {
    s.replace(&*i - &*s.begin(), 0, &c, &c + 1);
}
// inferred: upper case of a range (MSL inline)
inline const char* ctype<char>::toupper(char* low, const char* high) const {
    return do_toupper(low, high);
}

// inferred: the decimal digits of a double (MSL locale.cpp, 0x80693884; see libs/.../MSL_C++/locale.cpp)
struct __decimal_unk {
    __decimal_unk(double);
    int __round_dir_unk(size_t) const;
    string __round_unk(int, long&) const;

    string digits;
    short exp;
    short cls;
};

// inferred: MSL inlines
template <class C>
inline typename numpunct<C>::char_type numpunct<C>::decimal_point() const {
    return do_decimal_point();
}
template <class C>
inline typename numpunct<C>::char_type numpunct<C>::thousands_sep() const {
    return do_thousands_sep();
}
// inferred: weak copy 0x80241C20 (a copy of the string)
inline string ctype<char>::widen(const string& s) const {
    return s;
}

// inferred: one character in place of the contents (MSL inline, declared in std/string.h)
template <class T, class Tr, class A>
inline basic_string<T, Tr, A>& basic_string<T, Tr, A>::operator=(T c) {
    T* p;
    if (is_long()) {
        mLong.mSize = 1;
        p = mLong.mData;
    } else {
        mShortFlags.mSize = 1;
        p = mShort.mData;
    }
    p[0] = c;
    p[1] = T();
    return *this;
}

// inferred: scientific format of a finite value (0x802411B8): first digit, the decimal point (with showpoint or a
// precision), precision digits, e or E, the sign and at least two exponent digits; returns the exponent (name
// invented)
template <class C>
int __put_float_scientific_unk(ios_base& str, basic_string<C>& s, long double v) {
    locale loc = str.getloc();
    const ctype<C>& ct = use_facet<ctype<C> >(loc);
    const numpunct<C>& np = __use_numpunct_unk<C>(loc);
    C zero = ct.widen('0');
    C dp = np.decimal_point();
    C e;
    if ((str.flags() & __uppercase_unk) != 0) {
        e = ct.widen('E');
    } else {
        e = ct.widen('e');
    }
    int prec = str.mPrecision;
    if (v == 0.0) {
        s = zero;
        if ((str.flags() & __showpoint_unk) != 0 || prec > 0) {
            __append_unk<C>(s, dp);
        }
        if (prec > 0) {
            s.replace(s.size(), 0, prec, zero);
        }
        __append_unk<C>(s, e);
        __append_unk<C>(s, ct.widen('+'));
        s.replace(s.size(), 0, 2, zero);
        return 0;
    }
    __decimal_unk d(v);
    long exp;
    s = ct.widen(d.__round_unk(prec + 1, exp));
    int result = exp;
    int point = 0;
    if ((str.flags() & __showpoint_unk) != 0 || prec > 0) {
        __insert_unk<C>(s, typename basic_string<C>::const_iterator(&*s.begin() + 1), dp);
        point = 1;
    }
    if (prec + point + 1 > (int)s.size()) {
        __append_n_unk<C>(s, prec + point + 1 - s.size(), zero);
    }
    __append_unk<C>(s, e);
    if (exp < 0) {
        __append_unk<C>(s, ct.widen('-'));
        exp = -exp;
    } else {
        __append_unk<C>(s, ct.widen('+'));
    }
    if (exp < 10) {
        __append_unk<C>(s, ct.widen('0'));
        __append_unk<C>(s, ct.widen((char)('0' + exp)));
    } else {
        int start = s.size();
        for (; exp > 0; exp /= 10) {
            __append_unk<C>(s, ct.widen((char)('0' + exp % 10)));
        }
        C* last = (C*)&*s.end();
        C* first = (C*)&*s.begin() + start;
        if (first != last) {
            while (first < --last) {
                C t = *first;
                *first = *last;
                *last = t;
                ++first;
            }
        }
    }
    return result;
}

// inferred: fixed format of a finite value (0x80241CB8): the digits rounded to precision places after the
// decimal point, zeros before them for a small value, the decimal point (with showpoint or a precision) and
// the thousands separators of the numpunct (name invented)
template <class C>
void __put_float_fixed_unk(ios_base& str, basic_string<C>& s, long double v) {
    locale loc = str.getloc();
    const ctype<C>& ct = use_facet<ctype<C> >(loc);
    const numpunct<C>& np = __use_numpunct_unk<C>(loc);
    C zero = ct.widen('0');
    C one = ct.widen('1');
    C dp = np.decimal_point();
    int prec = str.mPrecision;
    if (v == 0.0) {
        __put_zero_unk<C>(str, s, zero, dp);
        return;
    }
    __decimal_unk d(v);
    long exp = d.exp;
    int n = prec + exp + 1;
    if (n < 0) {
        __put_zero_unk<C>(str, s, zero, dp);
        return;
    }
    if (n == 0) {
        if (exp == -1) {
            if (d.__round_dir_unk(0) == 1) {
                s = one;
            } else {
                s = zero;
            }
            if ((str.flags() & __showpoint_unk) != 0) {
                __append_unk<C>(s, dp);
            }
        } else {
            s = zero;
            __append_unk<C>(s, dp);
            if (exp < -2) {
                __append_n_unk<C>(s, -2 - exp, zero);
            }
            if (d.__round_dir_unk(0) == 1) {
                __append_unk<C>(s, one);
            } else {
                __append_unk<C>(s, zero);
            }
        }
        return;
    }
    s = ct.widen(d.__round_unk(n, exp));
    n = prec + exp + 1;
    if (exp < 0) {
        basic_string<C> t;
        t = zero;
        __append_unk<C>(t, dp);
        if (exp < -1) {
            __append_n_unk<C>(t, -1 - exp, zero);
        }
        t += s;
        s = t;
        if (prec + 2 - t.size() == 1) {
            __append_unk<C>(s, zero);
        }
        return;
    } else {
        __append_n_unk<C>(s, n - s.size(), zero);
        if ((str.flags() & __showpoint_unk) != 0 || prec > 0) {
            s.replace(exp + 1, 0, 1, dp);
        }
        __put_grouping_float(dp, np.thousands_sep(), np.grouping(), s);
    }
}

// inferred: the operator of the iterator that this file needs (named parameters in std/string.h would renumber
// the @N of every file that includes it)
template <class T>
inline __string_iterator_unk<T>& operator--(__string_iterator_unk<T>& i) {
    --i.mPtr;
    return i;
}
// inferred: erase(first, last) of the string as inlined in 0x802407CC (name invented)
template <class C>
static inline void __erase_range_unk(basic_string<C>& s, typename basic_string<C>::const_iterator first,
                                     typename basic_string<C>::const_iterator last) {
    if (first != last) {
        size_t n = &*last - &*first;
        s.erase(&*first - &*s.begin(), n);
    }
}
// inferred: removes the zeros before `last` (inlined twice in 0x802407CC; name invented)
template <class C>
static inline void __erase_zeros_unk(basic_string<C>& s, typename basic_string<C>::const_iterator last, C zero) {
    typename basic_string<C>::const_iterator first = last;
    --first;
    while (zero == *first) {
        --first;
    }
    ++first;
    __erase_range_unk<C>(s, first, last);
}

// inferred: general format (0x802407CC): scientific with precision - 1 digits after the point, turned into the
// fixed form when the exponent is in [-4, precision); without showpoint the trailing zeros and a trailing
// decimal point are removed; the format of the stream is saved and restored (name invented)
template <class C>
void __put_float_general_unk(ios_base& str, basic_string<C>& s, long double v) {
    __save_format_unk save(str);
    int prec = str.mPrecision;
    if (prec == 0) {
        prec = 1;
    }
    str.mPrecision = prec - 1;
    int exp = __put_float_scientific_unk(str, s, v);
    locale loc = str.getloc();
    const ctype<C>& ct = use_facet<ctype<C> >(loc);
    const numpunct<C>& np = __use_numpunct_unk<C>(loc);
    C zero = ct.widen('0');
    C dp = np.decimal_point();
    if (exp >= -4 && exp < prec) {
        if (s.data()[1] == dp) {
            s.erase(prec + 1);
        } else {
            s.erase(1);
        }
        if (exp < 0) {
            if (s.data()[1] == dp) {
                s.__erase_at_unk(s.data() + 1);
            }
            s.replace(0, 0, -exp, zero);
            s.replace(1, 0, 1, dp);
        } else if (exp > 0) {
            s.__erase_at_unk(s.data() + 1);
            if (exp < prec - 1 || (str.flags() & __showpoint_unk) != 0) {
                s.replace(exp + 1, 0, 1, dp);
            }
        }
        if ((str.flags() & __showpoint_unk) == 0 && s.find(dp) != basic_string<C>::npos) {
            typename basic_string<C>::const_iterator end = s.end();
            __erase_zeros_unk<C>(s, end, zero);
            if (s[s.size() - 1] == dp) {
                s.__pop_back_unk();
            }
        }
        __put_grouping_float(dp, np.thousands_sep(), np.grouping(), s);
        return;
    }
    if ((str.flags() & __showpoint_unk) == 0 && s.data()[1] == dp) {
        C e = (str.flags() & __uppercase_unk) != 0 ? ct.widen('E') : ct.widen('e');
        typename basic_string<C>::const_iterator p(&*s.begin() + s.find(e));
        __erase_zeros_unk<C>(s, p, zero);
        if (s.data()[2] == e) {
            s.erase(1, 1);
        }
    }
}

// inferred: a finite value formatted fixed, scientific or general after the flags, else nan or inf (inlined by
// do_put(long double); name invented)
template <class C>
inline void __put_float_unk(ios_base& str, basic_string<C>& s, long double v) {
    basic_string<C>& t = s;
    if (__fpclassifyd(v) > 2) {
        switch (str.flags() & (__fixed_unk | __scientific_unk)) {
        case __fixed_unk:
            __put_float_fixed_unk(str, t, v);
            break;
        case __scientific_unk:
            __put_float_scientific_unk(str, t, v);
            break;
        default:
            __put_float_general_unk(str, t, v);
            break;
        }
    } else {
        if (__fpclassifyd(v) == 1) {
            __set_name_unk(s, __literal("nan", C()));
        } else {
            __set_name_unk(s, __literal("inf", C()));
        }
        if ((str.flags() & __uppercase_unk) != 0) {
            const ctype<C>& ct = use_facet<ctype<C> >(str.getloc());
            ct.toupper((C*)s.data(), s.data() + s.size());
        }
    }
}

// inferred: float output (0x8023F5E0): the sign (or + with showpos) as a prefix; a finite value formatted fixed,
// scientific or general after the flags; else nan or inf (upper case with uppercase); then padded like the
// integers
template <class C, class O>
typename num_put<C, O>::iter_type num_put<C, O>::do_put(iter_type out, ios_base& str, char_type fill,
                                                        long double v) const {
    const ctype<C>& ct = use_facet<ctype<C> >(str.getloc());
    C pre[1];
    int npre = 0;
    bool neg = __signbitd(v);
    if (!neg && (str.flags() & __showpos_unk) != 0) {
        npre = 1;
        pre[0] = ct.widen('+');
    } else if (neg) {
        npre = 1;
        pre[0] = ct.widen('-');
        v = -v;
    }
    basic_string<C> s;
    __put_float_unk(str, s, v);
    return __put_padded_pre_unk(out, str, fill, pre, npre, s.data(), (int)s.size());
}

} // namespace std

// inferred: weak copies of the MSL numeric facets used by the stream output of this file (its code that
// used them is not in the DOL), in the order of the DOL
namespace std {
template basic_ostream<char>& basic_ostream<char>::operator<<(int n);
template num_put<char>::~num_put();
template num_put<char>::iter_type num_put<char>::do_put(iter_type out, ios_base& str, char fill, bool v) const;
template num_put<char>::iter_type num_put<char>::do_put(iter_type out, ios_base& str, char fill, long v) const;
template num_put<char>::iter_type num_put<char>::do_put(iter_type out, ios_base& str, char fill,
                                                         unsigned long v) const;
template num_put<char>::iter_type num_put<char>::do_put(iter_type out, ios_base& str, char fill, long long v) const;
template num_put<char>::iter_type num_put<char>::do_put(iter_type out, ios_base& str, char fill,
                                                         unsigned long long v) const;
template num_put<char>::iter_type num_put<char>::do_put(iter_type out, ios_base& str, char fill, double v) const;
template num_put<char>::iter_type num_put<char>::do_put(iter_type out, ios_base& str, char fill,
                                                         long double v) const;
template num_put<char>::iter_type num_put<char>::do_put(iter_type out, ios_base& str, char fill,
                                                         const void* v) const;
template numpunct<char>::string_type numpunct<char>::truename() const;
template numpunct<char>::string_type numpunct<char>::falsename() const;
template numpunct<char>::string_type numpunct<char>::do_truename() const;
template numpunct<char>::string_type numpunct<char>::do_falsename() const;
template void __put_grouping_float<char, string>(char dp, char sep, const string& grouping, string& s);
template int __put_digits_unk<char, unsigned long long>(ios_base& str, unsigned long long v, char* buf,
                                                      const ctype<char>& ct, bool noGroup);
template int __put_digits_unk<char, unsigned long>(ios_base& str, unsigned long v, char* buf, const ctype<char>& ct,
                                                 bool noGroup);
template char numpunct<char>::do_decimal_point() const;
template numpunct<char>::string_type numpunct<char>::grouping() const;
template numpunct<char>::string_type numpunct<char>::do_grouping() const;
template char numpunct<char>::do_thousands_sep() const;
template numpunct<char>::~numpunct();
template locale::id num_put<char>::id;
template locale::id numpunct<char>::id;
} // namespace std
