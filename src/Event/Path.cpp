// Event cameras (EventCamera_unk, name invented) and their paths (Event::Path). The camera of an
// event looks from an eye target to a look target (actors, nodes, offsets or paths), moves
// towards them over the time curve of the event manager, can be turned and zoomed with the pad,
// shaken, and driven by a camera animation (Xsca).
#include "std/string.h"
#include "std/vector.h"
#include "Event/EventSpVector_unk.h"
#include "Event/PathCubic.h"
namespace std {
// inferred: the long bit read through an inline function returning bool (0x80113158: cntlzw/srwi twice, with the first
// word in r6). Name invented.
template <class F>
inline bool __long_bit_unk(const F& flags) { return flags.mIsLong; }
template <>
inline string::basic_string(const string& str) {
    if (!__long_bit_unk(str.mFlags)) {
        mRaw = str.mRaw;
    } else {
        __zero();
        reserve(str.mLong.mSize);
        do_replace(0, 0, str.mLong.mData, str.mLong.mData + str.mLong.mSize, random_access_iterator_tag());
    }
}
}

namespace std {
// inferred: copies of the vectors of Event::Path (0x80113128): the ends of the range and the count go through inline
// functions, as begin(), end() and distance() of MSL (order of the registers). Names invented.
template <class T>
unsigned int __copy_count_unk(const T* first, const T* last) { return last - first; }
template <class T>
const T* __copy_begin_unk(const vector<T>& v) { return v.mData; }
template <class T>
const T* __copy_end_unk(const vector<T>& v) { return v.mData + v.mSize; }
template <>
inline vector<Event::PathCubic_unk>::vector(const vector<Event::PathCubic_unk>& x) {
    MSL_VEC_ASSERT10_UNK;
    MSL_VEC_ASSERT10_UNK;
    __copy_init_unk(__copy_begin_unk(x), __copy_end_unk(x));
}
template <>
inline vector<float>::vector(const vector<float>& x) {
    MSL_VEC_ASSERT10_UNK;
    MSL_VEC_ASSERT10_UNK;
    __copy_init_unk(x.mData, x.mData + x.mSize);
}
} // namespace std

#include "atn/RenderSetting_unk.h"
#include "atn/GraphicsDevice.h"
#include "atn/XsfCurveSet_unk.h"
#include "Event/Path.h"
namespace std {
// inferred: the check of the new storage (its message is the weak string of __allocate). The callers reserve it: with
// one body for both, either the copy of Event::Path (0x80113128) or the growth of push_back (fn_80112B64) gets other registers.
// Specialized members of std::vector and of its helper; the parameter holds the address.
template <>
inline Event::PathPoint_unk* vector<Event::PathPoint_unk>::__allocate(size_type n) {
    if (n == 0) {
        __msl_error("Memory allocation failure");
    }
    return (Event::PathPoint_unk*)n;
}
template <>
inline Event::PathPoint_unk* __vec_alloc_sel_unk<Event::PathPoint_unk>::alloc(unsigned int n) {
    void* p = ::operator new(n * sizeof(Event::PathPoint_unk));
    return vector<Event::PathPoint_unk>::__allocate((unsigned int)p);
}
// inferred: the size in bytes and the new storage share one variable: in the copy the new storage takes its register
// (r26 at 0x801132D0) behind the counts of all the other vectors. Name invented.
template <class T>
inline T* __copy_alloc_unk(unsigned int n) {
    n = n * sizeof(T);
    n = (unsigned int)::operator new(n);
    return vector<T>::__allocate(n);
}
// inferred: the ends of the range are read again for the count (0x80113274: the end in r31, in front of the start in
// r30; with one read it takes r25)
template <>
inline vector<Event::PathPoint_unk>::vector(const vector<Event::PathPoint_unk>& x) {
    MSL_VEC_ASSERT10_UNK;
    MSL_VEC_ASSERT10_UNK;
    const Event::PathPoint_unk* first = __copy_begin_unk(x);
    const Event::PathPoint_unk* last = __copy_end_unk(x);
    size_type n = __copy_count_unk(__copy_begin_unk(x), __copy_end_unk(x));
    if (n != 0) {
        __check_length_unk(n);
        this->mData = __copy_alloc_unk<Event::PathPoint_unk>(n);
        this->mCap = n;
        __construct_at_end_unk(first, last);
    }
}
} // namespace std

#include "Event/MotionData.h"
#include "Event/Manager.h"
#include "Event/Sequence.h"
#include "atn/Model_unk.h"
#include "game/SetConfig.h"
#include "game/CameraConfig_unk.h"
#include "atn/SoundCore.h"
#include "atn/SoundManager.h"
#include "game/Input_unk.h"
#include "game/GameConfig_unk.h"
#include "std/string_members.h"
#include "Event/Actor.h"
#include "atn/RenderManager.h"
#include "math/VecAssign_unk.h"
#include "atn/Lerp_unk.h"

extern "C" atn::Vector3 lbl_807C7030; // inferred: zero vector

extern "C" Event::Manager* fn_8000DB1C(); // inferred: returns lbl_8087F540 (weak copy of another file)

// inferred: screen (lbl_8087EEE0)
namespace atn {
struct GraphicsDevice_unk;
}
extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0;

extern "C" atn::RenderConfig* lbl_8087EFA8;

#include "atn/Xsca_unk.h"
#include "std/vector_object_cap_unk.h"

namespace std {
// inferred: push_back of the points of the paths (as in Event/EventParser_unk.cpp)
template <>
inline void vector<Event::PathPoint_unk>::__push_unk(size_type, const Event::PathPoint_unk& x) {
    __vec_object_cap_unk<Event::PathPoint_unk>::__push_unk(*this, x);
}
} // namespace std

extern "C" int rand();
extern "C" double sin(double x);
extern "C" double cos(double x);
extern "C" double sqrt(double x);
extern "C" double atan2(double y, double x);
extern "C" void C_QUATRotAxisRad(atn::Quaternion_unk* q, const atn::Vector3* axis, float rad); // inferred: C_QUATRotAxisRad
extern "C" void PSQUATMultiply(const atn::Quaternion_unk* a, const atn::Quaternion_unk* b, atn::Quaternion_unk* ab);
extern "C" void PSMTXRotAxisRad(Mtx m, const atn::Vector3* axis, float rad);
extern "C" float PSVECSquareMag(const atn::Vector3* v); // inferred: squared length

// inferred: pad (lbl_8087EF70)
struct Pad_unk;
extern "C" Pad_unk* lbl_8087EF70;
extern "C" float fn_800A56A8(void* pad, int port, int axis, int arg); // inferred: stick axis
extern "C" int fn_800A58D0(void* pad, int port);                     // inferred: second stick available

// inferred: weak copy 0x801156BC (GetSetConfig_unk and GetCameraConfig_unk: game/CameraConfig_unk.h)
inline void* GetPad_unk() {
    return lbl_8087EF70;
}
// inferred: fabs (weak copy of another file)
extern "C" inline float fn_80011220(float x) {
    return __fabs(x);
}

// inferred: weak copy 0x80116BAC
inline Input_unk* GameConfig_unk::fn_80116BAC() {
    return &mInput;
}
extern "C" GameConfig_unk* fn_800F52F8(); // inferred: returns lbl_8087F0A8 (weak copy of another file)

// inferred: lerp of two floats
extern "C" float fn_800F8524(const float* a, const float* b, float t);
// inferred: rotation matrix from angles (x, y, z)
extern "C" atn::Matrix3x4 fn_800109E0(const atn::Vector3& rot);

// inferred: weak copy 0x80116E74
inline void atn::SoundManager::SetListener_unk(const atn::Vector3& pos, const atn::Vector3& rot) {
    mListener.fn_800C7F08(pos, rot);
}
extern "C" atn::SoundManager* lbl_8087EFE8;
// inferred: weak copy 0x80116E64
inline atn::SoundManager* GetSoundMgr_unk() {
    return lbl_8087EFE8;
}

// inferred: tuning of the pad zoom (lbl_8087D980/lbl_8087D984)
static float sZoomMin = 0.2f;
static float sZoomMax = 1.0f;

// inferred: path helpers of game/PathData_unk.cpp

// inferred: translation of a matrix (name invented)
inline atn::Vector3 GetMtxPos_unk(MtxPtr m) {
    return atn::Vector3(m[0][3], m[1][3], m[2][3]);
}

// inferred: splits `v` into its absolute value and its sign
void fn_80112220(const float& v, float& abs, float& sign) {
    sign = v > 0.0f ? 1.0f : -1.0f;
    abs = atn::Abs_unk(v);
}

namespace Event {

EventCamera_unk::EventCamera_unk()
    : m274(0.0f, 0.0f, 1.0f), m3A4(), m400(0), m404(1.0f), m408(1.0f), m40C(1.0f), m410(1.0f), m414(0.0f),
      m418(0.0f), m41C(0), m420(0), m424(0.0f), m428(0.0f), m42C(0.0f), m430(0.0f), m434(1.5f), m438(1.5f),
      m43C(0), m638(0.0f), m63C(-1.0f) {
    m204 = lbl_807C7030;
    m228 = lbl_807C7030;
    m25C = lbl_807C7030;
    m268 = lbl_807C7030;
    m258 = 0.0f;
    m1F4 = 0;
    m1F8 = 0;
    m280 = 0;
    m282 = 0;
    m284 = 0;
    m286 = 0;
    m288 = 0.0f;
    m3FC = -1.0f;
    m3F0 = lbl_807C7030;
    m1FC = atn::DegToRad_unk(60.0f);
    m200 = 0.05f;
    mPos.x = 200.0f;
    mPos.y = 200.0f;
    mPos.z = 200.0f;
    mTarget.x = 0.0f;
    mTarget.y = 0.0f;
    mTarget.z = 0.0f;
    fn_80112840();
    m28C = -1;
    m290 = -1;
    m640 = 0;
}

void EventCamera_unk::fn_80112784() {
    m1F4 = 0;
    fn_80112840();
    m400 = 0;
    m404 = 1.0f;
    m40C = 1.0f;
    m410 = 1.0f;
    m408 = 0.0f;
    m41C = 0;
    m3FC = -1.0f;
    mBits.mFlag2 = 0;
}

void EventCamera_unk::fn_80112840() {
    if (lbl_8087EEE0) {
        mAspect = lbl_8087EEE0->fn_80076FF8();
    }
    if (lbl_8087EFA8) {
        mNear = lbl_8087EFA8->m1C0;
        mFar = lbl_8087EFA8->m1C4;
    }
    mFovy = m1FC;
    m644 = m648 = m64C = 0.0f;
    m650 = m654 = m658 = 0.0f;
}

void EventCamera_unk::fn_801128C4(int resetAngles) {
    m288 = 0.0f;
    m280 = m284;
    m282 = m286;
    m284 = 0;
    m286 = 0;
    mBits.mFlag0 = 0;
    if (resetAngles) {
        m25C = lbl_807C7030;
    }
}

void EventCamera_unk::fn_80112918(int a, int b, int id) {
    m284 = a;
    m286 = b;
    m28C = lbl_8087F540->fn_8048B3B8(id);
}

// inferred: never called (the linker removes it): the weak copies of GetTarget_unk and SetTarget_unk (0x80112958,
// 0x80112960) come out behind fn_80112918, so a function that used them was here (ten forms without it do not
// put them there). Name and body invented.
void fn_ResetTarget_unk(EventCamera_unk* camera) {
    const atn::Vector3* target = camera->GetTarget_unk();
    camera->SetTarget_unk(*target);
}

void EventCamera_unk::fn_80112974(int on, float a, float b) {
    mBits.mFlag2 = on != 0;
    m3A4 = lbl_807C7030;
    m3B0 = a;
    m3B4 = b;
}

void EventCamera_unk::fn_801129B4() {
    m1F4 = 0;
}

void EventCamera_unk::fn_801129C0(float t) {
    m294 = MAX(0.0f, MIN(1.0f, t));
}


atn::Vector3 EventCamera_unk::fn_80112A00(const CameraTarget_unk& target, float t) {
    if (target.mPath) {
        return target.mPath->fn_8054856C(t);
    }
    atn::Model* model = target.mActor->fn_80012A1C();
    MtxPtr mtx = model ? model->GetNodeMtx_unk(model->fn_800928B0(target.mNode, 0)) : 0;
    atn::Vector3 base;
    if (mtx) {
        atn::VecAssign_unk(base, GetMtxPos_unk(mtx));
    } else {
        base = target.mActor->fn_80010374();
    }
    atn::Vector3 offset = target.mOffset;
    Mtx m;
    PSMTXRotRad(m, 'y', target.mActor->fn_80010B68().y);
    PSMTXMultVec(m, &offset, &offset);
    return base + offset;
}

// inferred: adds a point and rebuilds the curve (name invented)
static inline void AddPoint_unk(Path* path, const PathPoint_unk& point) {
    path->mPoints.push_back(point);
    path->fn_8054875C();
}
void EventCamera_unk::fn_80112B64(atn::Vector3 pos, Path path, int keep) {
    Sequence* owner = lbl_8087F540->fn_80112F54();
    if (owner == 0) {
        return;
    }
    if (!keep) {
        int n = path.mPoints.size();
        for (int i = 0; i < n; i++) {
            path.fn_80547EA0(&path.mPoints[0]);
        }
    }
    path.m04 = owner;
    PathPoint_unk point;
    point.mPos = pos;
    point.mRotY = 0.0f;
    AddPoint_unk(&path, point);
    if ((int)path.mPoints.size() > 2) {
        path.fn_80547EA0(&path.mPoints[0]);
    }
}

void EventCamera_unk::fn_80112F5C(const CameraTarget_unk& eye, const CameraTarget_unk& at, int resetAngles, int keep,
                                  int id, float roll) {
    fn_801128C4(resetAngles);
    m290 = fn_8000DB1C()->fn_8048B048(id);
    m1F4 = 1;
    m210 = eye;
    m240 = at;
    fn_80112B64(fn_80112A00(m210, 0.0f), m29C, keep);
    fn_80112B64(fn_80112A00(m240, 0.0f), m320, keep);
    m294 = 0.0f;
    float t = fn_8000DB1C()->fn_8048BCA4(m290, m294);
    m204 = fn_80112A00(m210, t);
    m228 = fn_80112A00(m240, t);
    m258 = roll;
    m234 = *GetTarget_unk();
    if (fn_8000DB1C()->fn_801130F4()) {
        fn_801162A4(0);
    }
}

} // namespace Event

namespace Event {

void EventCamera_unk::fn_8011375C(const CameraTarget_unk& eye, int resetAngles, float a, float b, float c) {
    fn_801128C4(resetAngles);
    m1F4 = 2;
    m210 = eye;
    m204 = fn_80112A00(m210, 0.0f);
    if (a > 1.5533431f) {
        a = 1.5533431f;
    }
    m268 = atn::Vector3(a, b, 0.0f);
    m200 = c;
    if (lbl_8087F540->mC4) {
        fn_801162A4(0);
    }
}

void EventCamera_unk::fn_801139E4(const CameraTarget_unk& at, int resetAngles, float dist, float roll) {
    fn_801128C4(resetAngles);
    m1F4 = 3;
    m240 = at;
    m228 = fn_80112A00(m240, 0.0f);
    m204 = m228 + (*GetPosition_unk() - m228).GetNormalize() * dist;
    m258 = roll;
    if (lbl_8087F540->mC4) {
        fn_801162A4(0);
    }
}

void EventCamera_unk::fn_80113CD4(const CameraTarget_unk& eye, const CameraTarget_unk& at, int id, int resetAngles,
                                  float roll) {
    fn_801128C4(resetAngles);
    m290 = lbl_8087F540->fn_8048B048(id);
    m1F4 = 4;
    m294 = 0.0f;
    float t = lbl_8087F540->fn_8048BCA4(m290, m294);
    m210 = eye;
    m204 = fn_80112A00(m210, t);
    m240 = at;
    m228 = fn_80112A00(m240, t);
    m258 = roll;
    if (lbl_8087F540->mC4) {
        fn_801162A4(0);
    }
}

// inferred: the start time goes through a double local (the original rounds it with frsp for the call)
void EventCamera_unk::fn_801140A0(Path* path, const CameraTarget_unk& at, int id, int resetAngles, float speed, float t,
                                  float roll) {
    fn_801128C4(resetAngles);
    m290 = lbl_8087F540->fn_8048B048(id);
    m1F4 = 5;
    m298 = speed;
    m294 = t;
    double start = t;
    float time = lbl_8087F540->fn_8048BCA4(m290, start);
    m210.mPath = path;
    m204 = fn_80112A00(m210, time);
    m240 = at;
    m228 = fn_80112A00(m240, time);
    m258 = roll;
    if (lbl_8087F540->mC4) {
        fn_801162A4(0);
    }
}

void EventCamera_unk::fn_80114468() {
    m420 = 0;
    lbl_8087EFA8->mDof.mEnabled = 0;
}

void EventCamera_unk::fn_8011447C(float a, float b, float c, float d, float e, float f, int frames, int arg) {
    m420 = 1;
    m424 = a;
    m428 = b;
    m42C = c;
    m430 = d;
    m434 = e;
    m438 = f;
    m43C = frames;
    m440 = arg;
}

// inferred: `from` moved a fraction t towards `to` (name invented)
inline float LerpDof_unk(const float& from, const float& to, float t) {
    float a = from;
    return t * (to - a) + a;
}

void EventCamera_unk::fn_801144A8() {
    if (lbl_8087EFA8 && m420) {
        float a;
        float b;
        float c;
        float d;
        float t;
        if (m43C > 0) {
            t = 1.0f / m43C--;
        } else {
            t = 1.0f;
        }
        atn::RenderConfig* gs = lbl_8087EFA8;
        float nearClip = mNear;
        float farClip = mFar;
        a = LerpDof_unk(gs->mDof.mStart, m424, t);
        b = LerpDof_unk(gs->mDof.mEnd, m428, t);
        c = LerpDof_unk(gs->mDof.mNearStart, m42C, t);
        d = LerpDof_unk(gs->mDof.mNearEnd, m430, t);
        float f = LerpDof_unk(gs->mDof.mBlurHeight, m434, t);
        float e = LerpDof_unk(gs->mDof.mBlurWidth, m438, t);
        if (farClip <= d) {
            d = farClip;
        }
        if (nearClip >= d) {
            d = nearClip;
        }
        if (farClip <= c) {
            c = farClip;
        }
        if (nearClip >= c) {
            c = nearClip;
        }
        if (farClip <= a) {
            a = farClip;
        }
        if (nearClip >= a) {
            a = nearClip;
        }
        b = farClip <= b ? farClip : b;
        b = nearClip >= b ? nearClip : b;
        gs->mDof.mEnabled = 1;
        gs->mDof.mStart = a;
        gs->mDof.mEnd = b;
        gs->mDof.mNearStart = c;
        gs->mDof.mNearEnd = d;
        gs->mDof.mBlurHeight = f;
        gs->mDof.mBlurWidth = e;
        gs->mDof.mClearFar = m440;
    }
}

void EventCamera_unk::fn_8011462C(int on, const atn::Vector3& amp, const atn::Vector3& speed, float a, float b) {
    if (on) {
        m3FC = 0.0f;
        m3F0 = lbl_807C7030;
        m3B8 = amp;
        m3D8 = amp;
        m3D0 = a;
        m3C4 = speed;
        m3E4 = speed;
        m3D4 = b;
        return;
    }
    m3FC = -1.0f;
}

} // namespace Event

namespace Event {

// inferred: frame time of the event manager
inline float Dt_unk() {
    return lbl_8087F540->mB4;
}
void EventCamera_unk::fn_801146A4() {
    if (-1.0f == m3FC) {
        return;
    }
    atn::Vector3 x;
    atn::Vector3 y;
    atn::Vector3 z;
    atn::Vector3 shake;
    atn::Vector3 pos = mPos;
    atn::Vector3 target = mTarget;
    float* amp = &m3B8.x;
    float* curAmp = &m3D8.x;
    float* speed = &m3C4.x;
    float* curSpeed = &m3E4.x;
    float* out = &shake.x;
    for (int i = 0; i < 3; i++) {
        float range = m3D0 * (0.5f * *amp);
        float c = *curAmp += (range - -range) * (rand() / 32767.0f) + -range;
        float v = *amp <= c ? *amp : c;
        *curAmp = 0.0f >= v ? 0.0f : v;
        range = m3D4 * (0.5f * *speed);
        c = *curSpeed += (range - -range) * (rand() / 32767.0f) + -range;
        v = *speed <= c ? *speed : c;
        *curSpeed = 0.0f >= v ? 0.0f : v;
        float s = *curSpeed;
        float a = *curAmp;
        *out = a * (float)sin(m3FC * s * Dt_unk());
        amp++;
        curAmp++;
        speed++;
        curSpeed++;
        out++;
    }
    atn::VecAssign_unk(x, mView.GetRow_unk(0) * shake.x);
    atn::VecAssign_unk(y, mView.GetRow_unk(1) * shake.y);
    atn::VecAssign_unk(z, mView.GetRow_unk(2) * shake.z);
    atn::VecAssign_unk(shake, x + y + z);
    SetPosition(pos + shake);
    mTarget = target + shake;
    m3FC += 1.0;
}

inline float CurveEnd_unk(const XsfCurveSet_unk* c) {
    return c->mEnd;
}
// inferred: three tracks of a curve set as a vector
inline atn::Vector3 CurveVec_unk(XsfCurveSet_unk* curves, float frame, int x, int y, int z) {
    atn::Vector3 v;
    curves->fn_805BF410(frame, &v.x, x, y, z);
    return v;
}
// inferred: degrees to radians, in place
inline void DegToRadV_unk(atn::Vector3& v) {
    v.x = atn::DegToRad_unk(v.x);
    v.y = atn::DegToRad_unk(v.y);
    v.z = atn::DegToRad_unk(v.z);
}
// inferred: m = m * rotation z * y * x, the axes without angle skipped
inline void RotZYX1_unk(atn::Matrix3x4& m, const atn::Vector3& rot) {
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
// inferred: rotation z * y * x from the three angles
inline void SetRotZYX_unk(atn::Matrix3x4& m, float x, float y, float z) {
    atn::Vector3 rot(x, y, z);
    m.SetIdentity();
    RotZYX1_unk(m, rot);
}

void EventCamera_unk::fn_80114AB4() {
    if (m400 != 0 && 0.0f != Dt_unk()) {
        float scalePos = m40C;
        float scaleRot = m410;
        if (m414 > 0.0f) {
            float r = m418 / m414;
            scalePos *= r;
            scaleRot *= r;
        } else if (m414 < 0.0f) {
            float r = 1.0f - m418 / -m414;
            scalePos *= r;
            scaleRot *= r;
        }
        m418 += Dt_unk() * m404;
        if (m418 > atn::Abs_unk(m414)) {
            m414 = 0.0f;
        }
        atn::Vector3 pos = mPos;
        atn::Vector3 target = mTarget;
        XsfCurveSet_unk* curves = m400->fn_805BDCBC(0);
        if (m408 >= CurveEnd_unk(curves)) {
            m408 -= CurveEnd_unk(curves);
        }
        if (m41C) {
            atn::Vector3 rot = CurveVec_unk(curves, m408, 4, 5, 6);
            DegToRadV_unk(rot);
            rot *= scaleRot;
            atn::Vector3 dir(0.0f, 0.0f, 1.0f);
            atn::Matrix3x4 m;
            SetRotZYX_unk(m, rot.x, rot.y, rot.z);
            PSMTXMultVec(m.m, &dir, &dir);
            atn::VecAssign_unk(target, pos + dir);
            atn::VecAssign_unk(pos, CurveVec_unk(curves, m408, 1, 2, 3) * scalePos);
        } else {
            atn::Vector3 rot = CurveVec_unk(curves, m408, 4, 5, 6);
            DegToRadV_unk(rot);
            rot *= scaleRot;
            atn::Vector3 dir = target - pos;
            atn::Matrix3x4 m;
            SetRotZYX_unk(m, rot.x, rot.y, rot.z);
            PSMTXMultVec(m.m, &dir, &dir);
            atn::VecAssign_unk(target, pos + dir);
            atn::Vector3 prev = CurveVec_unk(curves, m408 >= 1.0f ? m408 - 1.0f : 0.0f, 1, 2, 3);
            pos += (CurveVec_unk(curves, m408, 1, 2, 3) - prev) * scalePos;
        }
        mPos = pos;
        mTarget = target;
        m408 += m404 * Dt_unk();
    }
}

} // namespace Event

namespace Event {

void EventCamera_unk::fn_801151A4() {
    float stick = -fn_800A56A8(GetPad_unk(), 0, 1, 0);
    if (fn_800A58D0(GetPad_unk(), 0)) {
        stick += -fn_800A56A8(GetPad_unk(), 0, 3, 0);
    }
    if (GetSetConfig_unk() && GetCameraConfig_unk(GetSetConfig_unk())->IsInvertX_unk()) {
        stick *= -1.0f;
    }
    float v = MIN(1.0f, MAX(-1.0f, stick));
    if (atn::Abs_unk(v) > 0.2f) {
        float sign = v > 0.0f ? 1.0f : -1.0f;
        float s = (atn::Abs_unk(v) - 0.2f) / 0.8f;
        if (GetSetConfig_unk()) {
            s *= GetCameraConfig_unk(GetSetConfig_unk())->GetRotScale_unk();
        }
        s *= sign * m200;
        m25C.x += s;
        m25C.x = atn::WrapAngle_unk(m25C.x);
        if (atn::Abs_unk(m25C.x) > m268.x) {
            m25C.x = m268.x * (m25C.x > 0.0f ? 1.0f : -1.0f);
        }
    }
    stick = -fn_800A56A8(GetPad_unk(), 0, 0, 0);
    if (fn_800A58D0(GetPad_unk(), 0)) {
        stick += -fn_800A56A8(GetPad_unk(), 0, 2, 0);
    }
    if (GetSetConfig_unk() && GetCameraConfig_unk(GetSetConfig_unk())->IsInvertY_unk()) {
        stick *= -1.0f;
    }
    v = MIN(1.0f, MAX(-1.0f, stick));
    if (atn::Abs_unk(v) > 0.2f) {
        float sign = v > 0.0f ? 1.0f : -1.0f;
        float s = (atn::Abs_unk(v) - 0.2f) / 0.8f;
        if (GetSetConfig_unk()) {
            s *= GetCameraConfig_unk(GetSetConfig_unk())->GetRotScale_unk();
        }
        s *= sign * m200;
        m25C.y += s;
        m25C.y = atn::WrapAngle_unk(m25C.y);
        if (atn::Abs_unk(m25C.y) > m268.y) {
            m25C.y = m268.y * (m25C.y > 0.0f ? 1.0f : -1.0f);
        }
    }
    atn::Vector3 dir = m274;
    dir.y = 0.0f;
    PSVECNormalize(&dir, &dir);
    atn::Vector3 up(0.0f, 1.0f, 0.0f);
    atn::Vector3 side;
    PSVECCrossProduct(&up, &dir, &side);
    float wobble = sin(3.0f * atn::DegToRad_unk(lbl_8087F540->m1EAC % 360 - 180));
    atn::Quaternion_unk qx;
    C_QUATRotAxisRad(&qx, &side, 0.01f * wobble + m25C.x);
    atn::Quaternion_unk qy;
    C_QUATRotAxisRad(&qy, &up, m25C.y);
    atn::Quaternion_unk q;
    PSQUATMultiply(&qy, &qx, &q);
    atn::Matrix3x4 m;
    PSMTXQuat(m.m, &q);
    m.m[0][3] = lbl_807C7030.x;
    m.m[1][3] = lbl_807C7030.y;
    m.m[2][3] = lbl_807C7030.z;
    atn::Vector3 v2 = m274;
    PSMTXMultVec(m.m, &v2, &v2);
    PSVECNormalize(&v2, &v2);
    v2 *= 50.0f;
    v2 += m204;
    m228 = v2;
}

void EventCamera_unk::fn_80115704() {
    float stick = -fn_800A56A8(lbl_8087EF70, 0, 0, 0);
    if (atn::Abs_unk(stick) > 0.2f) {
        float sign = stick > 0.0f ? 1.0f : -1.0f;
        float s = (atn::Abs_unk(stick) - 0.2f) / 0.8f;
        s *= m298 * (s * sign);
        m294 += s;
    }
    float t = m294;
    float hi = 1.0f;
    t = hi <= t ? hi : t;
    float lo = 0.0f;
    m294 = lo >= t ? lo : t;
}

} // namespace Event

namespace Event {

inline void EventCamera_unk::MoveTarget_unk(const atn::Vector3& goal) {
    if (mBits.mFlag2 == 1) {
        atn::Vector3 cur = mTarget;
        atn::Vector3 g = goal;
        atn::Vector3 d = g - cur;
        float len = PSVECMag(&d);
        PSVECNormalize(&d, &d);
        d *= len * m3B0;
        mTarget = cur + d;
    } else {
        mTarget = goal;
    }
}

// inferred: helpers of fn_801157DC (names invented): vector over a number of frames, frame time, angle of (x, z)
inline atn::Vector3 Div_unk(const atn::Vector3& v, float s) {
    float inv = 1.0f / s;
    return atn::Vector3(v.x * inv, v.y * inv, v.z * inv);
}
inline double AngleOf_unk(double z, double x) {
    return atan2(z, x);
}
// inferred: distance on the floor
inline float FlatDist_unk(const atn::Vector3& a, const atn::Vector3& b) {
    float dz;
    float dx = a.x - b.x;
    dz = a.z - b.z;
    return sqrt(dx * dx + dz * dz);
}
// inferred: value moved towards `goal` in `frames` steps (the same code for the points and for the floats of fn_801157DC)
inline float Approach_unk(const float& from, const float& goal, float frames) {
    if (frames <= 0.0f) {
        return goal;
    }
    return from + (goal - from) / frames;
}
inline atn::Vector3 Approach_unk(const atn::Vector3& from, const atn::Vector3& goal, float frames) {
    if (frames <= 0.0f) {
        return goal;
    }
    return from + Div_unk(goal - from, frames);
}

void EventCamera_unk::fn_801157DC() {
    if (lbl_8087F540->mB4 <= 0.0f) {
        return;
    }
    if (mBits.mFlag0) {
        MoveTarget_unk(m228);
        mPos = m204;
        m25C.z = m258;
        m288 = m282;
        return;
    }
    float total = m282;
    float left = total - m288;
    if (left <= 0.0f) {
        MoveTarget_unk(m228);
        mPos = m204;
        m25C.z = m258;
    } else {
        float posT = lbl_8087F540->fn_8048BD04(m28C, 1.0f - left / total);
        float rate = 1.0f - left / total;
        float posDiv = total - posT * total;
        // inferred: tgtDiv is computed and clamped but never used (the original keeps its comparison without a branch)
        float tgtT = lbl_8087F540->fn_8048BCA4(m290, rate);
        float tgtDiv = total - tgtT * total;
        posDiv /= lbl_8087F540->mB4;
        tgtDiv /= lbl_8087F540->mB4;
        if (posDiv <= 1.0f) {
            posDiv = 0.0f;
        }
        if (tgtDiv <= 1.0f) {
            tgtDiv = 0.0f;
        }
        atn::Vector3 target = Approach_unk(mTarget, m228, posDiv);
        MoveTarget_unk(target);
        atn::Vector3 pos;
        if (m280 == 3) {
            float d0 = FlatDist_unk(mPos, mTarget);
            float d1 = FlatDist_unk(m204, m228);
            d1 = Approach_unk(d0, d1, posDiv);
            atn::Vector3 a = mPos - mTarget;
            a.y = 0.0f;
            PSVECNormalize(&a, &a);
            atn::Vector3 b = m204 - m228;
            b.y = 0.0f;
            PSVECNormalize(&b, &b);
            // inferred: atan2(z, x), as the asm loads them (f1 = z, f2 = x); the position is rebuilt with x = cos, z = sin
            float angA = AngleOf_unk(a.z, a.x);
            float angB = AngleOf_unk(b.z, b.x);
            angB = Approach_unk(angA, angB, posDiv);
            float y = Approach_unk(mPos.y, m204.y, posDiv);
            pos.x = cos(angB);
            pos.y = 0.0f;
            pos.z = sin(angB);
            pos *= d1;
            pos += target;
            pos.y = y;
        } else if (m280 == 2) {
            float d0 = FlatDist_unk(mPos, mTarget);
            float d1 = FlatDist_unk(m204, m228);
            d1 = Approach_unk(d0, d1, posDiv);
            float y = Approach_unk(mPos.y, m204.y, posDiv);
            pos = Approach_unk(mTarget + (mPos - mTarget).GetNormalize(), m228 + (m204 - m228).GetNormalize(), posDiv);
            pos = pos - target;
            pos.y = 0.0f;
            PSVECNormalize(&pos, &pos);
            pos *= d1;
            pos += target;
            pos.y = y;
        } else {
            pos = Approach_unk(mPos, m204, posDiv);
        }
        mPos = pos;
        m25C.z = Approach_unk(m25C.z, m258, posDiv);
        m288 += Dt_unk();
    }
    atn::Vector3 up(0.0f, 1.0f, 0.0f);
    atn::Vector3 dir = mTarget - mPos;
    if (!(fn_80011220(dir.LengthSq_unk()) < 1.1920929e-7f)) {
        Mtx m;
        PSMTXRotAxisRad(m, &dir, m25C.z);
        PSMTXMultVec(m, &up, &up);
    }
    mUp = up;
}

void EventCamera_unk::fn_801162A4(int arg) {
    int padControl = 0;
    if (fn_8000DB1C()->fn_80112F54() && fn_8000DB1C()->fn_80112F54()->IsPadCamera_unk()) {
        padControl = 1;
    }
    switch (m1F4) {
    case 0:
        return;
    case 1: {
        float t = fn_8000DB1C()->fn_8048BCA4(m290, m294);
        m204 = fn_80112A00(m210, t);
        m228 = fn_80112A00(m240, t);
        fn_801157DC();
        break;
    }
    case 3:
        m228 = fn_80112A00(m240, 0.0f);
        fn_801157DC();
        break;
    case 2:
        if (0.0f == m274.LengthSq_unk()) {
            m274.z = 1.0f;
        }
    case 6:
        m204 = fn_80112A00(m210, 0.0f);
        fn_801151A4();
        fn_801157DC();
        padControl = 0;
        break;
    case 5:
        fn_80115704();
        padControl = 0;
    case 4: {
        float t = fn_8000DB1C()->fn_8048BCA4(m290, m294);
        m204 = fn_80112A00(m210, t);
        m228 = fn_80112A00(m240, t);
        fn_801157DC();
        break;
    }
    }
    fn_80114AB4();
    fn_801146A4();
    fn_801144A8();
    atn::Vector3 savedTarget(*GetTarget_unk());
    float savedFovy = GetFovy_unk();
    float sign;
    float sx = -fn_800A56A8(GetPad_unk(), 0, 0, 0);
    if (fn_800A58D0(GetPad_unk(), 0)) {
        sx += -fn_800A56A8(GetPad_unk(), 0, 2, 0);
    }
    if (GetSetConfig_unk() && GetCameraConfig_unk(GetSetConfig_unk())->IsInvertY_unk()) {
        sx *= -1.0f;
    }
    sx = MIN(1.0f, MAX(-1.0f, sx));
    if (fn_80011220(sx) > 0.2f) {
        fn_80112220(sx, sx, sign);
        sx = (sx - 0.2f) / 0.8f;
        if (GetSetConfig_unk()) {
            sx *= GetCameraConfig_unk(GetSetConfig_unk())->GetRotScale_unk();
        }
        sx *= sign;
    }
    float sy = -fn_800A56A8(GetPad_unk(), 0, 1, 0);
    if (fn_800A58D0(GetPad_unk(), 0)) {
        sy += -fn_800A56A8(GetPad_unk(), 0, 3, 0);
    }
    if (GetSetConfig_unk() && GetCameraConfig_unk(GetSetConfig_unk())->IsInvertX_unk()) {
        sy *= -1.0f;
    }
    sy = MIN(1.0f, MAX(-1.0f, sy));
    if (fn_80011220(sy) > 0.2f) {
        fn_80112220(sy, sy, sign);
        sy = (sy - 0.2f) / 0.8f;
        if (GetSetConfig_unk()) {
            sy *= GetCameraConfig_unk(GetSetConfig_unk())->GetRotScale_unk();
        }
        sy *= sign;
    }
    float zoom = 0.0f;
    if (fn_800F52F8()->fn_80116BAC()->fn_801240B4(7)) {
        zoom = 1.0f;
    }
    m644 = 0.075f * (sx - m644) + m644;
    m648 = 0.075f * (sy - m648) + m648;
    m64C = 0.075f * (zoom - m64C) + m64C;
    if (padControl) {
        atn::Vector2_unk ang;
        float k = MAX(0.0f, MIN(1.0f, (GetFovy_unk() - atn::DegToRad_unk(15.0f)) / atn::DegToRad_unk(25.0f)));
        float scale = fn_800F8524(&sZoomMin, &sZoomMax, k);
        ang.x = scale * (m648 * atn::DegToRad_unk(8.0f));
        ang.y = scale * (m644 * atn::DegToRad_unk(8.0f));
        atn::Vector3 pos(*GetPosition_unk());
        atn::Vector3 target(*GetTarget_unk());
        atn::Vector3 d = target - pos;
        float len = d.Length_unk();
        atn::Vector3 rot = d.ToRotation_unk();
        rot.x = MAX(-1.5550884f, MIN(1.5550884f, atn::WrapAngle_unk(rot.x + ang.x)));
        rot.y = atn::WrapAngle_unk(rot.y + ang.y);
        atn::Matrix3x4 m = fn_800109E0(rot);
        target = pos + atn::Vector3(0.0f, 0.0f, len).Transform_unk(m);
        SetTarget_unk(target);
        float fovy = GetFovy_unk();
        SetFovy_unk(fovy * (1.0f - 0.5f * m64C));
    }
    if (m638 < m63C && m63C > 0.0f) {
        float t = 1.0f;
        m638 += t;
        t = MIN(t, m638 / m63C);
        SetPosition(atn::Lerp_unk<atn::Vector3>(*m444.GetPosition_unk(), *GetPosition_unk(), t));
        SetTarget_unk(atn::Lerp_unk<atn::Vector3>(*m444.GetTarget_unk(), *GetTarget_unk(), t));
        float fovy2;
        float fovy = GetFovy_unk();
        fovy2 = m444.GetFovy_unk();
        SetFovy_unk(fn_800F8524(&fovy2, &fovy, t));
    }
    fn_8004B378();
    if (arg && !IsFlag1_unk()) {
        fn_8008B964()->SetCamera_unk(*this);
        if (GetSoundMgr_unk()) {
            atn::Vector3 rot(*GetRot_unk());
            rot.y = atn::WrapAngle_unk(3.1415927f + rot.y);
            atn::Vector3 pos(*GetPosition_unk());
            GetSoundMgr_unk()->SetListener_unk(pos, rot);
        }
    }
    SetTarget_unk(savedTarget);
    SetFovy_unk(savedFovy);
}

int EventCamera_unk::fn_80116E7C() {
    int result = 0;
    if (m1F4 != 0 && mBits.mFlag1 != 1) {
        result = 1;
    }
    return result;
}

} // namespace Event
