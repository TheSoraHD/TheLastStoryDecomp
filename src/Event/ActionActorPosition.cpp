#include "Event/Section.h"
#include "Event/Action.h"
#include "Event/Behavior.h"
#include "Event/ActionProcessors_unk.h"
#include "Event/Path.h"
#include "Event/Manager.h"
#include "atn/Model_unk.h"
#include "math/VecOps_unk.h"
#include "math/DegToRad_unk.h"
#include "std/ios_init.h"
#include "atn/RenderManager.h"
#include "atn/PBone.h"
#include "game/CharaTask.h"
#include "atn/Color.h"
#include "std/string_substr.h"

// Actor actions of the events: processors with vf08 (per frame) and vf0C (phase), as in
// Event/ActionCameraMode. Class names from the RTTI; vtables in the order Material, Wind, Setting,
// Node, Heading, Pose, Eyes, Facial, Motion, Position.

namespace atn {


} // namespace atn

// inferred: model of an actor (0 if none); not the same as Actor::fn_80012A1C
// inferred: starts a wind on the model (direction, frames, two strengths)

namespace Event {

// Inline members declared in the headers and defined here (a new inline body in a shared header renumbers
// the @N labels of every file that includes it). All of them are called out of line by fn_80551194.
inline int ActionParam_unk::GetMode_unk() const {
    return m04.i;
}
inline int ActionParam_unk::GetActorId_unk() const {
    return m04.i;
}
inline unsigned int ActionParam_unk::GetHash_unk() const {
    return m04.i;
}
inline int ActionParam_unk::GetIndex_unk() const {
    return m04.i;
}

inline DataList_unk<Actor>* EventManager_unk::GetActors_unk() {
    return &m164;
}

template <class T>
T* DataList_unk<T>::Find_unk(int id) {
    for (int i = 0; i < (int)this->size(); i++) {
        T* p = &(*this)[i];
        if (id == p->m14) {
            return p;
        }
    }
    return 0;
}

inline bool Actor::IsState6_unk() const {
    return m20 == 6;
}
inline int Actor::GetCurve_unk() const {
    return m130;
}
inline atn::Vector3 Actor::GetTarget_unk() const {
    return mD0;
}
inline atn::Vector3 Actor::GetRot_unk() const {
    return mC4;
}
inline void Actor::SetRot_unk(const atn::Vector3& v) {
    mC4 = v;
}
// NONMATCHING: weak copy 0x80551E3C 60% - the original stores z before the paired single (tried
// Assign_unk, a temporary and a by-value parameter)
inline void Actor::SetTarget_unk(atn::Vector3& v) {
    mD0 = v;
}
inline int Actor::GetState_unk() const {
    return m20;
}

// inferred: point of segment `i` at `u` in [0, 1] (as WarLionPath_unk::Segment_unk)
inline atn::Vector3 PathSpline_unk::Segment_unk(int i, float u) const {
    if (i < 0) {
        return mStart;
    }
    if (i >= mNumSegments - 1) {
        return mEnd;
    }
    if (mNumSegments < 2) {
        return lbl_807C7030;
    }
    atn::Vector3 r;
    r.x = mX[i].Eval_unk(u);
    r.y = mY[i].Eval_unk(u);
    r.z = mZ[i].Eval_unk(u);
    return r;
}

// inferred: point at `t` in [0, 1] of the whole path (as WarLionPath_unk::GetPos_unk; inlined in the
// weak copy 0x8055202C, Actor::GetPathPos_unk)
inline atn::Vector3 PathSpline_unk::GetPos_unk(float t) const {
    if (t <= 0.0f) {
        return mStart;
    }
    if (t >= 1.0f) {
        return mEnd;
    }
    t = mLength * t;
    for (int i = 0; i < mNumSegments - 1; i++) {
        float len = mLengths[i];
        if (t <= len) {
            return Segment_unk(i, t == 0.0f ? 0.0f : t / len);
        }
        t -= len;
    }
    return mStart;
}

inline atn::Vector3 Actor::GetPathPos_unk(float t) {
    return mPath.GetPos_unk(t);
}

inline void Actor::TurnTo_unk(const atn::Vector3& dir) {
    fn_80010490(dir.ToRotation_unk());
}

// inferred: matrix of the node of `model` with name hash `hash` (weak copy 0x80551D90; a free function
// here: a member in atn/Model_unk.h would renumber the @N labels of its 245 files)
inline MtxPtr GetNodeMtxByHash_unk(atn::Model* model, unsigned int hash) {
    return model->GetNodeMtx_unk(model->fn_800928B0(hash, 0));
}

} // namespace Event


// NONMATCHING: 99.7% - the quotient is in f1 here, f0 in the original (tried several groupings)
// inferred: scales a displacement to the part covered in one step of the event (`frames` left)
// inferred: time of a frame of the event manager (as in ActionActorBehavior)
static inline float FrameTime_unk() {
    return lbl_8087F540->mB4;
}

void ScaleStep_unk(atn::Vector3& v, float frames) {
    float len = PSVECMag(&v);
    if (len > 0.0f) {
        float scale = (len / frames) * FrameTime_unk();
        PSVECNormalize(&v, &v);
        v.x *= scale;
        v.y *= scale;
        v.z *= scale;
    }
}

namespace Event {

// inferred: getters compiled in another file (weak copies in Event/DebugInfo_unk)
extern "C" Manager* fn_8000DB1C();              // inferred: returns lbl_8087F540
extern "C" void PSMTXTranspose(const Mtx src, Mtx dst);
extern "C" int strcmp(const char* a, const char* b);
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash
extern "C" std::string fn_8006B174(const std::string& path); // inferred: file name of a path

// inferred: the event manager by reference and its time step (the original reads the global again between the
// step and the call of the curve). Names invented.
static inline Manager* const& EvMgr_unk() { return lbl_8087F540; }
static inline const float& StepOf_unk(const Manager* manager) { return manager->mB4; }

// inferred: start, length and fade times of an action, read together. Name invented.
static inline void GetTimes_unk(const Action* arg, int& start, int& length, int& fadeIn, int& fadeOut) {
    int begin, count, out, in;
    begin = arg->m10;
    count = arg->m14 - begin;
    in = arg->m18;
    out = arg->m1C;
    start = begin;
    length = count;
    fadeIn = in;
    fadeOut = out;
}

// inferred: positions of two nodes (translation of their matrices), read together. Name invented.
static inline void SetNodePos_unk(atn::Vector3& a, atn::Vector3& b, MtxPtr mtxA, MtxPtr mtxB) {
    a.Set_unk(mtxA[0][3], mtxA[1][3], mtxA[2][3]);
    b.Set_unk(mtxB[0][3], mtxB[1][3], mtxB[2][3]);
}

// inferred: copy of a position. Name invented.
static inline void SetPos_unk(atn::Vector3& dst, const atn::Vector3& src) { dst = src; }

// inferred: same search as Sequence::FindActor_unk, indexing the list each time. Name invented.
static inline Actor* FindActorAt_unk(EventManager_unk* manager, int id) {
    for (int i = 0; i < (int)manager->m164.size(); i++) {
        if (id == manager->m164[(unsigned int)i].m14) {
            return &manager->m164[(unsigned int)i];
        }
    }
    return 0;
}

// inferred: step of `cur` towards `goal` in `frames` frames (name invented)
static inline atn::Vector3 Approach_unk(const atn::Vector3& cur, const atn::Vector3& goal, float frames) {
    return (goal - cur) * (1.0f / frames) + cur;
}

// inferred: helpers of the moves (names invented; weak copies after fn_80551194)
inline atn::Vector3 GetAxisZ_unk(const atn::Matrix3x4& m) {
    return atn::Vector3(m.m[2][0], m.m[2][1], m.m[2][2]);
}

// inferred: identity by value (constructed in place: no call to the empty constructor of the local)
inline atn::Matrix3x4 MakeIdentity_unk() {
    atn::Matrix3x4 m;
    m.SetIdentity();
    return m;
}

inline void Transpose_unk(atn::Matrix3x4& m) {
    PSMTXTranspose(m.m, m.m);
}

// inferred: rotation matrix from angles, applied in the order y, x, z
inline atn::Matrix3x4 MakeRotYXZ_unk(const atn::Vector3& rot) {
    atn::Matrix3x4 m;
    m.SetIdentity();
    if (0.0f != rot.y) {
        atn::Matrix3x4::RotateAxis_unk(m, 'y', rot.y);
    }
    if (0.0f != rot.x) {
        atn::Matrix3x4::RotateAxis_unk(m, 'x', rot.x);
    }
    if (0.0f != rot.z) {
        atn::Matrix3x4::RotateAxis_unk(m, 'z', rot.z);
    }
    return m;
}

// inferred: rotation matrix from angles, applied in the order z, y, x (ActionActorHeading::vf08)
inline atn::Matrix3x4 MakeRotZYX_unk(const atn::Vector3& rot) {
    atn::Matrix3x4 m;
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
    return m;
}

// inferred: offset saved for the node `key` (zero if none; inlined, name invented)
inline atn::Vector3 FindKey_unk(const atn::SimpleVector<ActorKey10_unk>& keys, int key) {
    for (unsigned int i = 0; i < keys.size(); i++) {
        if (key == keys[i].m00) {
            return keys.mData[i].m04;
        }
    }
    return lbl_807C7030;
}

// inferred: sets the offset saved for the node `key`, adding it if missing (inlined, name invented)
inline void SetKey_unk(atn::SimpleVector<ActorKey10_unk>& keys, int key, const atn::Vector3& v) {
    const atn::SimpleVector<ActorKey10_unk>& list = keys;
    for (unsigned int i = 0; i < list.size(); i++) {
        if (key == list[i].m00) {
            ((ActorKey10_unk&)list.mData[i]).m04 = v;
            return;
        }
    }
    ActorKey10_unk entry;
    entry.m00 = key;
    entry.m04 = v;
    keys.push_back(entry);
}

inline float Distance_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return (b - a).Length_unk();
}

// inferred: a template (its weak copy 0x80552430 comes after the other weak copies)
template <class T>
inline T Clamp_unk(T x, T lo, T hi) {
    hi = (hi <= x) ? hi : x;
    lo = (lo >= hi) ? lo : hi;
    return lo;
}

void ActionActorPosition::fn_80551194(Action* arg, float t) {
    Section* section = arg->fn_805381A0();
    EventManager_unk* manager = arg->fn_805381C8();
    Actor* actor = manager->GetActors_unk()->Find_unk(section->fn_80224618());
    atn::Vector3 start = actor->fn_80010374();
    int moved = 0;
    int moveArg = 0;
    int mode = arg->GetParamAt_unk(0)->GetMode_unk();
    if (mode == 0) {
        // to an actor (or one of its nodes) plus an offset
        Actor* target = manager->GetActors_unk()->Find_unk(arg->GetParamAt_unk(1)->GetActorId_unk());
        atn::Vector3 offset = arg->fn_805381F0(3);
        int keepLocal = (arg->GetParamAt_unk(6))->fn_80224610();
        int addRot = (arg->GetParamAt_unk(10))->fn_80224610();
        if (target->IsState6_unk()) {
            offset = manager->fn_80541BD8(offset);
        }
        atn::Vector3 pos = target->fn_80010374();
        atn::Vector3 cur = actor->fn_80010374();
        MtxPtr node = 0;
        atn::Model* model = target->fn_8001296C();
        if (model != 0) {
            unsigned int hash = arg->GetParamAt_unk(2)->GetHash_unk();
            node = GetNodeMtxByHash_unk(model, hash);
            if (node != 0) {
                // inferred: a call that is never made (a switch left at 0): it names GetAxisZ_unk before GetCurve_unk, and
                // the weak copies follow that order (0x80551DDC, 0x80551DF8)
                int useAxis = 0;
                if (useAxis != 0) {
                    pos = GetAxisZ_unk(*(atn::Matrix3x4*)node);
                }
                pos.Set_unk(0.0f, 0.0f, 0.0f);
            }
        }
        pos += offset;
        atn::Vector3 rot(lbl_807C7030);
        atn::Vector3 diff = pos - cur;
        int face = (arg->GetParamAt_unk(11))->fn_80224610();
        if (face != 0) {
            if (node == 0) {
                rot = diff.ToRotation_unk();
            }
        } else {
            rot = arg->fn_80538C14(7);
            fn_DegToRad_unk(&rot.x);
            if (target->IsState6_unk()) {
                rot.y = manager->fn_80541CF0(rot.y);
            }
            if (addRot != 0 && node == 0) {
                rot += arg->fn_80538C14(14);
            }
        }
        if (t > 0.0f) {
            float s = fn_8000DB1C()->fn_8048BD04(actor->GetCurve_unk(), 1.0f - t / (float)arg->fn_80223EB8());
            atn::Vector3 from = actor->GetTarget_unk();
            atn::Vector3 d = pos - from;
            float len = d.Length_unk();
            if (len > 0.0f) {
                d.Normalize_unk();
                len *= s;
            }
            if (node == 0) {
                actor->fn_8001011C(from + len * d);
            } else {
                atn::Matrix3x4 m(node);
                atn::Vector3 d2 = pos + m.GetTrans_unk() - from;
                len = d2.Length_unk();
                if (len > 0.0f) {
                    d2.Normalize_unk();
                    len *= s;
                }
                atn::Vector3 to = from + len * d2;
                offset = to - m.GetTrans_unk();
            }
            if (face == 0 || diff.Length_unk() > 0.0f) {
                atn::Vector3 r = actor->GetRot_unk();
                atn::Vector3 dr = rot - r;
                ScaleStep_unk(dr, t);
                rot = r + dr;
                actor->fn_80010490(rot);
                actor->SetRot_unk(rot);
            }
        } else {
            if (node == 0) {
                actor->SetTarget_unk(pos);
            } else {
                atn::Vector3 world = pos + ((atn::Matrix3x4*)node)->GetTrans_unk();
                actor->SetTarget_unk(world);
            }
            actor->fn_8001011C(pos);
            if (face == 0 || diff.Length_unk() > 0.0f) {
                actor->fn_80010490(rot);
                actor->SetRot_unk(rot);
            }
        }
        atn::Matrix3x4 mtx = MakeIdentity_unk();
        if (node != 0) {
            if (actor->GetState_unk() == 7 || actor->GetState_unk() == 1) {
                atn::Matrix3x4 nm(node);
                nm.fn_8010F668();
                if (face == 0 && addRot == 0) {
                    rot += GetAxisZ_unk(nm).ToRotation_unk();
                }
                if (keepLocal == 0) {
                    Transpose_unk(nm);
                    offset.fn_80011410(nm);
                    pos = offset;
                }
                // the address of the temporary (warning "not an lvalue", as in game/Em403WarLion.cpp) gives
                // the stack slots of the original; a named local or a reference do not
                mtx = MakeRotYXZ_unk(rot);
                mtx.fn_801479E4(pos);
            }
        }
        actor->fn_8001122C(node, 1, 1, mtx);
        moved = (arg->GetParamAt_unk(12))->fn_80224610();
        moveArg = (arg->GetParamAt_unk(13))->fn_802245B8();
    } else if (mode == 1) {
        // along the path of the actor
        if (arg->GetParamAt_unk(1)->GetIndex_unk() != -1) {
            float u = Clamp_unk(1.0f - t / (float)arg->fn_80223EB8(), 0.0f, 1.0f);
            atn::Vector3 world = manager->fn_80541BD8(actor->GetPathPos_unk(u));
            actor->fn_8001011C(world);
            int turn = arg->GetParamAt_unk(2)->GetMode_unk();
            if (turn != 0) {
                float u0 = Clamp_unk(u - 0.001f, 0.0f, 1.0f);
                float u1 = Clamp_unk(0.001f + u, 0.0f, 1.0f);
                atn::Vector3 a = manager->fn_80541BD8(actor->GetPathPos_unk(u0));
                atn::Vector3 b = manager->fn_80541BD8(actor->GetPathPos_unk(u1));
                if (turn == 1) {
                    actor->fn_80011420((b - a).ToRotation_unk().y);
                } else if (turn == 2) {
                    actor->TurnTo_unk(b - a);
                }
            }
        }
        moved = (arg->GetParamAt_unk(3))->fn_80224610();
        moveArg = (arg->GetParamAt_unk(4))->fn_802245B8();
    } else if (mode == 2) {
        // to an actor (or one of its nodes) plus an offset, without rotation
        int id = arg->GetParamAt_unk(1)->GetActorId_unk();
        Actor* target = manager->GetActors_unk()->Find_unk(id);
        atn::Vector3 pos = target->fn_80010374();
        atn::Vector3 offset = arg->fn_805381F0(3);
        if (target->IsState6_unk()) {
            offset = manager->fn_80541BD8(offset);
        }
        atn::Model* model = target->fn_8001296C();
        if (model != 0) {
            MtxPtr node = GetNodeMtxByHash_unk(model, arg->GetParamAt_unk(2)->GetHash_unk());
            if (node != 0) {
                pos = ((atn::Matrix3x4*)node)->GetTrans_unk();
                atn::Matrix3x4 m(node);
                m.fn_8010F668();
                if ((arg->GetParamAt_unk(6))->fn_80224610() != 0) {
                    offset.fn_80011410(m);
                }
            }
        }
        pos += offset;
        if (t > 0.0f) {
            float s = 1.0f - t / (float)arg->fn_80223EB8();
            s = fn_8000DB1C()->fn_8048BD04(actor->GetCurve_unk(), s);
            atn::Vector3 from = actor->GetTarget_unk();
            atn::Vector3 d = pos - from;
            float len = d.Length_unk();
            if (len > 0.0f) {
                d.Normalize_unk();
                len *= s;
            }
            actor->fn_8001011C(from + len * d);
        } else {
            actor->SetTarget_unk(pos);
            actor->fn_8001011C(pos);
        }
        moved = (arg->GetParamAt_unk(8))->fn_80224610();
        moveArg = (arg->GetParamAt_unk(9))->fn_802245B8();
    } else if (mode == 3) {
        // rotation only (optionally relative to a node)
        int id = arg->GetParamAt_unk(1)->GetActorId_unk();
        Actor* target = manager->GetActors_unk()->Find_unk(id);
        MtxPtr node = arg->fn_805389B8(1);
        int addRot = (arg->GetParamAt_unk(6))->fn_80224610();
        atn::Vector3 rot = arg->fn_80538C14(3);
        fn_DegToRad_unk(&rot.x);
        if (target->IsState6_unk()) {
            rot.y = manager->fn_80541CF0(rot.y);
        }
        atn::Vector3 cur = actor->GetRot_unk();
        if (addRot != 0 && node == 0) {
            rot += arg->fn_80538C14(7);
        }
        if (t > 0.0f) {
            if (node == 0) {
                atn::Vector3 d = rot - cur;
                ScaleStep_unk(d, t);
                rot = cur + d;
                actor->fn_80010490(rot);
                actor->SetRot_unk(rot);
            }
        } else {
            if (node == 0) {
                actor->fn_80010490(rot);
            }
            actor->SetRot_unk(rot);
        }
        atn::Matrix3x4 mtx = MakeIdentity_unk();
        if (node != 0) {
            mtx = MakeRotYXZ_unk(rot);
        }
        actor->fn_8001122C(node, 0, 1, mtx);
    }
    if (moved != 0) {
        actor->fn_800121F0(moveArg, Distance_unk(start, actor->fn_80010374()));
    }
}

// inferred: helpers of the spline compiled in another file (weak copies, C names as in game/Em403WarLion.cpp)
extern "C" void fn_8032B7F0(PathSpline_unk* spline, const float* y, PathCubic_unk* out); // inferred: solve
extern "C" float fn_8032C1EC(PathSpline_unk* spline, int i);                         // inferred: segment length

// inferred: id of a path, read into a local (as PoseId_unk). Name invented.
static inline int PathId_unk(const Path& path) {
    int id = path.m14;
    return id;
}
inline Path* EventManager_unk::FindPath_unk(int id) {
    for (int i = 0; i < (int)m154.size(); i++) {
        if (id == PathId_unk(m154[(unsigned int)i])) {
            return &m154[(unsigned int)i];
        }
    }
    return 0;
}

// inferred: builds the spline through the points (same code as WarLionBuild_unk of game/Em403WarLion.cpp)
inline void PathSpline_unk::Build_unk(const atn::Vector3* pts, int n) {
    mNumSegments = n;
    mX.resize(n - 1);
    mY.resize(n - 1);
    mZ.resize(n - 1);
    PathLengths_unk xs(n);
    PathLengths_unk ys(n);
    PathLengths_unk zs(n);
    for (int i = 0; i < n; i++) {
        xs.begin()[(unsigned long)i] = pts[i].x;
        ys.begin()[(unsigned long)i] = pts[i].y;
        zs.begin()[(unsigned long)i] = pts[i].z;
    }
    fn_8032B7F0(this, xs.begin(), mX.begin());
    fn_8032B7F0(this, ys.begin(), mY.begin());
    fn_8032B7F0(this, zs.begin(), mZ.begin());
    mStart = pts[0];
    mEnd = pts[n - 1];
    mLength = 0.0f;
    mLengths.resize(n - 1);
    for (int i = 0; i < n - 1; i++) {
        mLengths[i] = fn_8032C1EC(this, i);
        mLength += mLengths[i];
    }
}

// inferred: hands the points to the spline (as game/PathData_unk.cpp)
static inline void BuildSpline_unk(PathSpline_unk& s, std::vector<atn::Vector3>& pts) {
    int n = pts.size();
    s.Build_unk(&pts[0], n);
}
// inferred: the path of the actor follows the points of an event path
inline void Actor::SetPath_unk(Path* path) {
    std::vector<atn::Vector3> pts(path->mPoints.size());
    for (int i = 0; i < (int)path->mPoints.size(); i++) {
        pts[i] = path->mPoints[i].mPos;
    }
    BuildSpline_unk(mPath, pts);
}

// inferred: integer parameter `n` of an action. Name invented.
static inline int ParamInt_unk(Action* arg, int n) { return arg->GetParam_unk(n)->m04.i; }

// inferred: frames that the action takes to reach its goal. Name invented.
static inline int GetLength_unk(const Action* arg) { return arg->m18; }

// logica comparada con audit/semev.py 2026-12-23
int ActionActorPosition::vf0C(Action* arg, int phase) {
    switch (phase) {
    case 0: {
        int mode = arg->GetParam_unk(0)->m04.i;
        if (mode == 0) {
            Section* section = arg->fn_805381A0();
            EventManager_unk* manager = arg->fn_805381C8();
            Actor* actor = manager->GetActors_unk()->Find_unk(section->m10);
            arg->fn_80538CE0(14, actor->fn_80010B68());
            if (arg->GetParam_unk(12)->m04.i != 0) {
                actor->fn_800119C0(0, arg->GetParam_unk(13)->m04.i, 1, 10, manager, 0, 1, 1.0f, 0.0f);
            }
            if (arg->m18 > 0) {
                actor->m130 = lbl_8087F540->fn_8048B3B8(arg->GetParam_unk(17)->m04.i);
            }
            ActionActorPosition::vf08(arg);
        } else if (mode == 1) {
            Section* section = arg->fn_805381A0();
            EventManager_unk* manager = arg->fn_805381C8();
            Actor* actor = manager->FindActor_unk(section->m10);
            int id = ParamInt_unk(arg, 1);
            if (id != -1) {
                Path* path = manager->FindPath_unk(id);
                if (path != 0) {
                    actor->SetPath_unk(path);
                }
            }
            if (arg->GetParam_unk(3)->m04.i != 0) {
                actor->fn_800119C0(0, arg->GetParam_unk(4)->m04.i, 1, 10, manager, 0, 1, 1.0f, 0.0f);
            }
        } else if (mode == 2) {
            Section* section = arg->fn_805381A0();
            EventManager_unk* manager = arg->fn_805381C8();
            Actor* actor = manager->FindActor_unk(section->m10);
            if (arg->GetParam_unk(8)->m04.i != 0) {
                actor->fn_800119C0(0, arg->GetParam_unk(9)->m04.i, 1, 10, manager, 0, 1, 1.0f, 0.0f);
            }
            if (arg->m18 > 0) {
                actor->m130 = lbl_8087F540->fn_8048B3B8(arg->GetParam_unk(10)->m04.i);
            }
        } else if (mode == 3) {
            Section* section = arg->fn_805381A0();
            EventManager_unk* manager = arg->fn_805381C8();
            Actor* actor = manager->FindActor_unk(section->m10);
            arg->fn_80538CE0(7, actor->fn_80010B68());
        }
        break;
    }
    case 3: {
        int mode = arg->GetParam_unk(0)->m04.i;
        if ((mode == 0 || mode == 2) && arg->m18 > 0) {
            Section* section = arg->fn_805381A0();
            EventManager_unk* manager = arg->fn_805381C8();
            Actor* actor = manager->FindActor_unk(section->m10);
            lbl_8087F540->fn_8048C884(actor->m130);
        }
        break;
    }
    case 5: {
        if (arg->GetParam_unk(0)->m04.i == 1) {
            int id = arg->GetParam_unk(1)->m04.i;
            if (id != -1) {
                Section* section = arg->fn_805381A0();
                EventManager_unk* manager = arg->fn_805381C8();
                Actor* actor = manager->FindActor_unk(section->m10);
                Path* path = manager->FindPath_unk(id);
                if (path != 0) {
                    actor->SetPath_unk(path);
                }
            }
        }
        fn_80551194(arg, 0.0f);
        break;
    }
    case 6: {
        if (arg->GetParam_unk(0)->m04.i == 0) {
            EventManager_unk* manager = arg->fn_805381C8();
            Actor* target = manager->FindActor_unk(arg->GetParam_unk(1)->m04.i);
            if (target->m20 == 6) {
                arg->fn_80538DC4(3);
                float yaw = manager->fn_80541CF0(atn::DegToRad_unk(arg->GetParam_unk(8)->m04.f));
                float deg = 57.295776f * yaw;
                ActionParam_unk* p = arg->GetParam_unk(8);
                p->m00 = 3;
                p->m04.f = deg;
            }
        }
        break;
    }
    }
    return 0;
}

int ActionActorPosition::vf08(Action* arg) {
    int length = GetLength_unk(arg);
    int start = arg->m10;
    EventManager_unk* manager = arg->fn_805381C8();
    float now = manager->m198;
    float left = (float)(start + length) - now;
    float min = lbl_8087F540->mB4;
    if (left < min) {
        left = 0.0f;
    }
    fn_80551194(arg, left);
    return 0;
}


// inferred: free motion slot of the actor for `arg` (-1 if none)
// inferred: looks up the actor `id` (result by reference); name invented
static inline void FindActor_unk(Actor*& out, EventManager_unk* manager, int id) {
    for (int i = 0; i < (int)manager->m164.size(); i++) {
        Actor* p = &manager->m164[i];
        if (id == p->m14) {
            out = p;
            return;
        }
    }
    out = 0;
}
inline int AddMotionAction_unk(Actor* actor, Action* arg) {
    for (int i = 0; i < 3; i++) {
        if (actor->mB8[i] == 0) {
            actor->mB8[i] = arg;
            return i;
        }
    }
    return -1;
}

int ActionActorMotion::vf0C(Action* arg, int phase) {
    switch (phase) {
    case 0: {
        Actor* actor;
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        FindActor_unk(actor, manager, section->m10);
        int motion = arg->GetParam_unk(0)->GetIndex_unk();
        int a1 = arg->GetParam_unk(1)->GetIndex_unk();
        float blend1 = arg->GetParam_unk(2)->m04.f;
        float speed1 = arg->GetParam_unk(3)->m04.i;
        int b1 = arg->GetParam_unk(4)->GetIndex_unk();
        int upper = arg->GetParam_unk(5)->GetIndex_unk();
        int a2 = arg->GetParam_unk(6)->GetIndex_unk();
        float blend2 = arg->GetParam_unk(7)->m04.f;
        float speed2 = arg->GetParam_unk(8)->m04.i;
        int b2 = arg->GetParam_unk(9)->GetIndex_unk();
        int stop = arg->GetParam_unk(10)->GetIndex_unk();
        int c = arg->GetParam_unk(11)->GetIndex_unk();
        actor->fn_80012540(stop);
        int slot = AddMotionAction_unk(actor, arg);
        if (slot == -1) {
            break;
        }
        if (upper != 0) {
            actor->fn_800119C0(1, a1, b1, motion, manager, slot, c, blend1, speed1);
            actor->fn_800119C0(2, a2, b2, motion, manager, slot, c, blend2, speed2);
        } else {
            actor->fn_800119C0(0, a1, b1, motion, manager, slot, c, blend1, speed1);
            actor->fn_80012294(2, 0, 0);
        }
        break;
    }
    case 3:
    case 4: {
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        Actor* actor = manager->FindActor_unk(section->m10);
        for (int i = 0; i < 3; i++) {
            if (actor->mB8[i] == arg) {
                actor->mB8[i] = 0;
            }
        }
        break;
    }
    }
    return 0;
}


int ActionActorFacial::vf0C(Action* arg, int phase) {
    if (phase == 0) {
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        int id = section->m10;
        Actor* actor = manager->FindActor_unk(id);
        int face = arg->GetParam_unk(0)->m04.i;
        // inferred: parameters 1 and 2 are read but not used (only their loads are left)
        float unused1 = arg->GetParam_unk(1)->m04.f;
        float unused2 = arg->GetParam_unk(2)->m04.i;
        int a = arg->GetParam_unk(4)->m04.i;
        int b = arg->GetParam_unk(5)->m04.i;
        int c = arg->GetParam_unk(6)->m04.i;
        float d = arg->GetParam_unk(7)->m04.f;
        actor->fn_80011E98(face, manager, a, b, c, d);
    }
    return 0;
}


extern "C" int rand();

static inline const atn::Vector3& CameraPos_unk() {
    return atn::RenderManager::instance_->mCamera.mPos;
}
static inline float Fade_unk(float angle, float t, int fadeIn, int fadeOut, int length) {
    if ((float)fadeIn > t && fadeIn >= 1) {
        angle *= t / (float)fadeIn;
    } else if ((float)(length - fadeOut) < t && fadeOut >= 1) {
        angle *= ((float)length - t) / (float)fadeOut;
    }
    return angle;
}
// inferred: function without calls, dropped by the linker (name and contents invented; what is known is its constants): the pool
// has 0.5, 4.0, 2.0 and 3.0 in this order (0x80887E50-0x80887E5C) between the ones of ActionActorPosition::vf0C and the 32767.0 of
// ActionActorEyes::fn_80553A74, and the functions that use 0.5, 4.0 and 3.0 come much later
float EaseEyes_unk(float t) {
    if (t < 0.5f) {
        return 4.0f * t * t * t;
    }
    t = 2.0f * t;
    return t * t * (3.0f - t);
}

void ActionActorEyes::fn_80553A74(Action* arg, float now) {
    Section* section = arg->fn_805381A0();
    EventManager_unk* manager = arg->fn_805381C8();
    Actor* actor = manager->GetActors_unk()->Find_unk(section->m10);
    float t = now - (float)arg->m10;
    float weight = 1.0f;
    Actor* target = manager->FindActor_unk(arg->GetParam_unk(0)->m04.i);
    int node = arg->GetParam_unk(1)->m04.i;
    atn::Vector3 cam = CameraPos_unk();
    float angle = arg->GetParam_unk(14)->m04.f;
    angle = Fade_unk(angle, t, arg->m18, arg->m1C, arg->m14 - arg->m10);
    angle = atn::DegToRad_unk(angle);
    float rx = atn::Abs_unk(atn::DegToRad_unk(arg->GetParam_unk(10)->m04.f));
    float ry = atn::Abs_unk(atn::DegToRad_unk(arg->GetParam_unk(11)->m04.f));
    atn::Vector3 jitter(lbl_807C7030);
    float vx = 2.0f * rx * ((float)rand() / 32767.0f);
    jitter.x = vx - rx;
    float vy = 2.0f * ry * ((float)rand() / 32767.0f);
    jitter.y = vy - ry;
    actor->fn_80012D34(target, node, cam, 0, jitter, 1, weight, angle);
}

// inferred: the actor of the section through DataList_unk::Find_unk, the target through
// Sequence::FindActor_unk (the second lookup loads the count again)
void ActionActorEyes::fn_80553DC8(Action* arg, atn::Vector3* cur, const atn::Vector3* goal, int mode, float frames) {
    Section* section = arg->fn_805381A0();
    EventManager_unk* manager = arg->fn_805381C8();
    Actor* actor = manager->GetActors_unk()->Find_unk(section->m10);
    float weight = 1.0f;
    Actor* target = manager->FindActor_unk(arg->GetParam_unk(0)->m04.i);
    int node = arg->GetParam_unk(1)->m04.i;
    *cur = Approach_unk(*cur, *goal, frames);
    if (mode != 0) {
        atn::Vector3 angles;
        angles.x = atn::DegToRad_unk(arg->GetParam_unk(6)->m04.f);
        angles.y = atn::DegToRad_unk(arg->GetParam_unk(7)->m04.f);
        angles.z = atn::DegToRad_unk(arg->GetParam_unk(8)->m04.f);
        actor->fn_80012D34(target, node, angles, mode, *cur, 0, weight, 0.0f);
    } else {
        atn::Vector3 pos = arg->fn_805381F0(2);
        if (target->m20 == 6) {
            pos = manager->fn_80541BD8(pos);
        }
        actor->fn_80012D34(target, node, pos, mode, *cur, 0, weight, 0.0f);
    }
}

// inferred: eyes while the wandering window is closed: with `mode` towards the angles of the parameters 6-8,
// otherwise towards the node of the target actor moved by the parameters 2-4; for `left` > 0 the eyes ease
// from the last goal (actor->mF4 / actor->m100) along the curve of the actor (`length`, `v` and `now` unused)
// inferred: value of a curve of the manager, copy and scale of a vector (names invented)
static inline float CurveAt_unk(int curve, float t) {
    Manager* manager = lbl_8087F540;
    return manager->fn_8048BD04(curve, t);
}
static inline void StoreVec_unk(atn::Vector3& d, const atn::Vector3& v) { d = v; }
static inline atn::Vector3 ScaledVec_unk(const atn::Vector3& v, float k) { return v * k; }
// inferred: translation of a node matrix by value (name invented)
static inline atn::Vector3 NodeTrans_unk(MtxPtr m) { return atn::Vector3(m[0][3], m[1][3], m[2][3]); }

// logica comparada con audit/semev.py 2026-12-23
void ActionActorEyes::fn_80554088(Action* arg, int length, atn::Vector3* v, int mode, float left, float now) {
    Section* section = arg->fn_805381A0();
    EventManager_unk* manager = arg->fn_805381C8();
    Actor* actor = manager->GetActors_unk()->Find_unk(section->m10);
    float weight = 1.0f;
    Actor* target = manager->FindActor_unk(arg->GetParam_unk(0)->m04.i);
    int node = arg->GetParam_unk(1)->m04.i;
    int fade = arg->m18;
    float t = 1.0f;
    if (left > 0.0f) {
        t -= left / (float)fade;
        t = CurveAt_unk(actor->m138, t);
    }
    if (mode != 0) {
        atn::Vector3 angles;
        angles.x = atn::DegToRad_unk(arg->GetParam_unk(6)->m04.f);
        angles.y = atn::DegToRad_unk(arg->GetParam_unk(7)->m04.f);
        angles.z = atn::DegToRad_unk(arg->GetParam_unk(8)->m04.f);
        atn::Vector3 goal;
        StoreVec_unk(goal, lbl_807C7030);
        goal += angles;
        if (t == 1.0f) {
            goal = angles;
            actor->mF4 = angles;
        } else {
            atn::Vector3 prev = actor->mF4;
            atn::Vector3 d = goal - prev;
            StoreVec_unk(goal, prev + ScaledVec_unk(d, t));
        }
        actor->fn_80012D34(target, node, goal, mode, lbl_807C7030, 0, weight, 0.0f);
        return;
    }
    atn::Vector3 offset;
    offset.x = arg->GetParam_unk(2)->m04.f;
    offset.y = arg->GetParam_unk(3)->m04.f;
    offset.z = arg->GetParam_unk(4)->m04.f;
    atn::Vector3 prev = actor->m100;
    atn::Vector3 pos = target->fn_80010374();
    if (target->fn_8001296C() != 0) {
        MtxPtr mtx = GetNodeMtxByHash_unk(target->fn_8001296C(), node);
        if (mtx != 0) {
            StoreVec_unk(pos, NodeTrans_unk(mtx));
        }
    }
    pos += offset;
    if (t == 1.0f) {
        atn::Vector3 dir = pos - actor->fn_80010374();
        if (PSVECMag(&dir) > 0.0f) {
            PSVECNormalize(&dir, &dir);
            // inferred: turn between the eyes and the front of the actor (computed and not used)
            atn::Vector3 rot = dir.ToRotation_unk();
            atn::Vector3 g = actor->fn_800112E0().ToRotation_unk();
            rot -= g;
        }
        StoreVec_unk(pos, offset);
        actor->m100 = pos;
    } else {
        atn::Vector3 from = actor->m100;
        atn::Vector3 d = pos - from;
        float dist = PSVECMag(&d);
        if (dist > 0.0f) {
            dist *= t;
            PSVECNormalize(&d, &d);
        }
        StoreVec_unk(pos, from + ScaledVec_unk(d, dist));
        prev = pos;
    }
    actor->fn_80012D34(target, node, pos, mode, lbl_807C7030, 0, weight, 0.0f);
}

// inferred: time of the manager, difference of two times and number of frames of the action (names invented)
static inline float TimeOf_unk(const EventManager_unk* m) {
    float t = m->m198;
    return t;
}
static inline float TimeDiff_unk(float a, float b) {
    return a - b;
}
struct FrameCount_unk {
    int n;
};
// inferred: the eyes of an actor follow a target or wander; the else branch has its own return (two returns in the
// original)
int ActionActorEyes::vf08(Action* arg) {
    float now = arg->fn_805381C8()->m198;
    float frames = arg->GetParam_unk(12)->m04.f;
    int camera = arg->GetParam_unk(13)->GetIndex_unk();
    int mode = arg->GetParam_unk(9)->GetIndex_unk();
    Section* section = arg->fn_805381A0();
    EventManager_unk* manager = arg->fn_805381C8();
    Actor* actor = manager->GetActors_unk()->Find_unk(section->m10);
    int start = arg->m10;
    Actor* target = manager->GetActors_unk()->Find_unk(arg->GetParam_unk(0)->m04.i);
    FrameCount_unk length;
    length.n = arg->m14 - start;
    // inferred: the time left starts as the whole length and the last branch computes it again: the original keeps the
    // stack slot of this conversion (every fctiwz pair after it uses the slots 8/16 swapped)
    float left = (float)length.n;
    int fadeOut = arg->m1C;
    if (fadeOut > 0 && (float)arg->m14 - TimeOf_unk(manager) < (float)fadeOut) {
        return 0;
    }
    if (camera != 0) {
        fn_80553A74(arg, now);
        return 0;
    }
    bool wander = true;
    if (frames <= 0.0f) {
        wander = false;
    }
    int end = arg->m10 + arg->m18;
    if ((float)end > now || (float)(arg->m14 - arg->m1C) < now) {
        wander = false;
    }
    if (wander) {
        if (actor->m18C.m00 <= 0) {
            Actor* target2 = manager->FindActor_unk(arg->GetParam_unk(0)->m04.i);
            float rx = atn::Abs_unk(atn::DegToRad_unk(arg->GetParam_unk(10)->m04.f));
            float ry = atn::Abs_unk(atn::DegToRad_unk(arg->GetParam_unk(11)->m04.f));
            // inferred: the arguments are evaluated right to left (the first random number goes to y)
            float vy = 2.0f * ry * ((float)rand() / 32767.0f);
            float y = vy - ry;
            float vx = 2.0f * rx * ((float)rand() / 32767.0f);
            actor->m18C.m04.Set_unk(vx - rx, y, 0.0f);
            actor->m18C.m00 = (int)frames;
        } else {
            fn_80553DC8(arg, &actor->m18C.m10, &actor->m18C.m04, mode, frames);
            actor->m18C.m00--;
        }
    } else {
        left = TimeDiff_unk((float)end, arg->fn_805381C8()->m198);
        float min = lbl_8087F540->mB4;
        if (left < min) {
            left = 0.0f;
        }
        fn_80554088(arg, length.n, &actor->m18C.m1C, mode, left, now);
        return 0;
    }
    return 0;
}

// inferred: the search of FindActorAt_unk over the list of actors. Name invented.
static inline Actor* FindInList_unk(EventManager_unk* manager, int id) {
    DataList_unk<Actor>* list = manager->GetActors_unk();
    for (int i = 0; i < (int)list->size(); i++) {
        if (id == (*list)[i].m14) {
            return &(*list)[i];
        }
    }
    return 0;
}

// inferred: height of a node over another one. Name invented.
static inline float NodeHeight_unk(MtxPtr ref, MtxPtr node) {
    atn::Vector3 refPos(ref[0][3], ref[1][3], ref[2][3]);
    atn::Vector3 nodePos(node[0][3], node[1][3], node[2][3]);
    return nodePos.y - refPos.y;
}

// inferred: distance between two points. Name invented.
static inline float PointDistance_unk(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 d(a.x - b.x, a.y - b.y, a.z - b.z);
    return PSVECMag(&d);
}

// inferred: moves a point 10 units along the direction of an actor. Names invented.
static inline void AddAhead_unk(atn::Vector3& pos, const atn::Vector3& dir) { pos += dir * 10.0f; }
static inline void MoveAhead_unk(atn::Vector3& pos, const Actor* actor) { AddAhead_unk(pos, actor->fn_800112E0()); }

// logica comparada con audit/semev.py 2026-12-23
// inferred: eyes of an actor; phase 0 sets the point they look at (at the height of the right eye above the
// reference node, in front of the actor) unless parameter 9 is set, phases 2 and 3 end the eye movement
int ActionActorEyes::vf0C(Action* arg, int phase) {
    switch (phase) {
    case 0: {
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        Actor* actor = manager->FindActor_unk(section->m10);
        float speed = arg->m18 > 0 ? 1.0f / arg->m18 : 1.0f; // inferred: never read (dead test in the original)
        int length = arg->m18;
        // inferred: target and node read and unused (as in fn_80553A74): the original keeps the dead test of
        // the parameter count for parameter 1
        Actor* target = FindInList_unk(manager, arg->GetParam_unk(0)->m04.i);
        int node = arg->GetParam_unk(1)->m04.i;
        int fixed = ParamInt_unk(arg, 9);
        if (length > 0) {
            int curve = arg->GetParam_unk(15)->m04.i;
            actor->m138 = lbl_8087F540->fn_8048B3B8(curve);
        }
        if (fixed != 0) {
            if (actor->m145 != 0) {
                atn::Vector3 zero(0.0f, 0.0f, 0.0f);
                actor->mF4 = zero;
                actor->m145 = 0;
            }
        } else if (actor->m145 != 0) {
            atn::Vector3 pos = actor->fn_80010374();
            if (actor->fn_8001296C() != 0) {
                MtxPtr eye = actor->fn_8001296C()->GetNodeMtx_unk("eye_R");
                MtxPtr ref = actor->fn_8001296C()->GetNodeMtx_unk("reference");
                if (eye != 0 && ref != 0) {
                    atn::Vector3 head;
                    float height = NodeHeight_unk(ref, eye);
                    head.x = ref[0][3];
                    head.z = ref[2][3];
                    head.y = ref[1][3] + height;
                    PointDistance_unk(head, pos);
                    SetPos_unk(pos, head);
                }
            }
            MoveAhead_unk(pos, actor);
            actor->m100 = pos;
            actor->m145 = 0;
            actor->m18C.m28 = pos;
        }
        actor->m18C.m00 = 0;
        break;
    }
    case 2: {
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        Actor* actor = manager->FindActor_unk(section->m10);
        if (arg->m18 > 0) {
            lbl_8087F540->fn_8048C884(actor->m138);
        }
        if (arg->GetParam_unk(5)->m04.i == 0) {
            float speed = arg->m1C > 0 ? 2.0f / arg->m1C : 1.0f;
            actor->fn_80013530(speed);
        }
        break;
    }
    case 3: {
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        Actor* actor = manager->FindActor_unk(section->m10);
        if (arg->GetParam_unk(5)->m04.i == 0) {
            actor->fn_80013530(1.0f);
            actor->m18C.m1C = lbl_807C7030;
        } else {
            atn::Vector3 rot;
            rot.x = atn::DegToRad_unk(arg->GetParam_unk(6)->m04.f);
            rot.y = atn::DegToRad_unk(arg->GetParam_unk(7)->m04.f);
            rot.z = atn::DegToRad_unk(arg->GetParam_unk(8)->m04.f);
            actor->m18C.m1C = rot;
        }
    }
    case 6: {
        EventManager_unk* manager = arg->fn_805381C8();
        int id = arg->GetParam_unk(0)->m04.i;
        Actor* actor = manager->FindActor_unk(id);
        if (actor->m20 == 6) {
            arg->fn_80538DC4(2);
        }
        break;
    }
    }
    return 0;
}

// inferred: applies a pose: the node keys of the pose data (parameter 0) replace or are added to a copy of the
// node edits saved by the actor (Actor::fn_8000F1EC), then set on the model
// inferred: hash of a pose, read into a local. Name invented.
static inline int PoseId_unk(const PoseData& pose) {
    int id = pose.m14;
    return id;
}

// inferred: pose `id` of the list of the event manager. Name invented.
static inline PoseData* FindPose_unk(EventManager_unk* manager, int id) {
    for (int i = 0; i < (int)manager->m134.size(); i++) {
        if (id == PoseId_unk(manager->m134[(unsigned int)i])) {
            return &manager->m134[(unsigned int)i];
        }
    }
    return 0;
}

// inferred: resize of a list of node keys (one inline level above Resize_unk). Name invented.
static inline void ResizeKeys_unk(atn::SimpleVector<PoseKey_unk>& keys, unsigned int n) { keys.Resize_unk(n); }

// inferred: searches the node of `key` in the list from `p`: `found` gets its index `j`. Name invented.
static inline void FindKey_unk(atn::SimpleVector<PoseKey_unk>& keys, PoseKey_unk* p, const PoseKey_unk& key, int& found,
                               int& j) {
    for (j = 0; j < (int)keys.size(); p++, j++) {
        if (key.m00 == p->m00) {
            found = j;
            break;
        }
    }
}

int ActionActorPose::vf0C(Action* arg, int phase) {
    if (phase == 0) {
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        Actor* actor = FindActorAt_unk(manager, section->m10);
        PoseData* pose = FindPose_unk(manager, arg->GetParam_unk(0)->m04.i);
        atn::Model* model = actor->fn_8001296C();
        if (model != 0) {
            atn::SimpleVector<PoseKey_unk> keys;
            atn::SimpleVector<PoseKey_unk>& saved = actor->m24.m00;
            ResizeKeys_unk(keys, saved.size());
            for (unsigned int k = 0; k < keys.size(); k++) {
                const PoseKey_unk& src = saved.mData[k];
                keys.mData[k] = src;
            }
            for (int i = 0; i < (int)pose->m1C->size(); i++) {
                PoseKey_unk& key = (*pose->m1C)[i];
                int found = -1;
                int j;
                FindKey_unk(keys, &keys[0], key, found, j);
                if (found >= 0) {
                    keys[found] = key;
                } else {
                    keys.push_back(key);
                }
            }
            model->fn_80094420(keys);
        }
    }
    return 0;
}

// inferred: turns the head of the actor: towards the angles of the parameters 5-7 (from the neck), or
// towards the node of the target actor moved by the parameters 2-4; eases from the last goal (actor->mDC /
// actor->mE8) along the curve of the actor during the fade in, and stops for the fade out
// logica comparada con audit/semev.py 2026-12-23
int ActionActorHeading::vf08(Action* arg) {
    float now = arg->fn_805381C8()->m198;
    if (!(now >= 1.0f)) {
        return 0;
    }
    Section* section = arg->fn_805381A0();
    EventManager_unk* manager = arg->fn_805381C8();
    Actor* actor = manager->GetActors_unk()->Find_unk(section->m10);
    Actor* target = manager->GetActors_unk()->Find_unk(arg->GetParam_unk(0)->m04.i);
    unsigned int node = arg->GetParam_unk(1)->m04.i;
    atn::Vector3 offset;
    offset.x = arg->GetParam_unk(2)->m04.f;
    offset.y = arg->GetParam_unk(3)->m04.f;
    offset.z = arg->GetParam_unk(4)->m04.f;
    atn::Vector3 angles;
    angles.x = atn::DegToRad_unk(arg->GetParam_unk(5)->m04.f);
    angles.y = atn::DegToRad_unk(arg->GetParam_unk(6)->m04.f);
    angles.z = atn::DegToRad_unk(arg->GetParam_unk(7)->m04.f);
    if (target->m20 == 6) {
        offset = manager->fn_80541BD8(offset);
    }
    float t = 1.0f;
    if (arg->m18 > 0) {
        float left = (float)(arg->m18 + arg->m10) - TimeOf_unk(manager);
        if (left > 0.0f) {
            t = CurveAt_unk(actor->m134, 1.0f - left / (float)arg->m18);
        }
    }
    if (arg->m1C > 0 && (float)arg->m14 - TimeOf_unk(manager) < (float)arg->m1C) {
        return 0;
    }
    atn::Vector3 base = actor->fn_80010374();
    if (actor->fn_8001296C() != 0) {
        MtxPtr neck = GetNodeMtxByHash_unk(actor->fn_8001296C(), fn_800DC6B4("neck"));
        if (neck != 0) {
            StoreVec_unk(base, NodeTrans_unk(neck));
        }
    }
    if (PSVECSquareMag(&angles) != 0.0f) {
        if (t == 1.0f) {
            atn::Vector3 front = actor->fn_800112E0();
            atn::Matrix3x4 m = MakeRotZYX_unk(angles);
            PSMTXMultVec(m.m, &front, &front);
            base += front * 10.0f;
            actor->mE8 = base;
            actor->mDC = angles;
        } else {
            atn::Vector3 prev = actor->mDC;
            atn::Vector3 d = angles - prev;
            d *= t;
            StoreVec_unk(angles, prev + d);
        }
        actor->fn_80012CBC(angles, 1.0f);
    } else {
        atn::Vector3 pos = target->fn_80010374();
        if (target->fn_8001296C() != 0) {
            MtxPtr mtx = GetNodeMtxByHash_unk(target->fn_8001296C(), node);
            if (mtx != 0) {
                StoreVec_unk(pos, NodeTrans_unk(mtx));
            }
        }
        pos += offset;
        if (t == 1.0f) {
            atn::Vector3 dir = pos - base;
            if (PSVECMag(&dir) > 0.0f) {
                PSVECNormalize(&dir, &dir);
                atn::Vector3 rot = dir.ToRotation_unk();
                atn::Vector3 g = actor->fn_800112E0().ToRotation_unk();
                rot -= g;
                actor->mDC = rot;
            }
            actor->mE8 = pos;
        } else {
            atn::Vector3 prev = actor->mE8;
            atn::Vector3 d = pos - prev;
            float dist = PSVECMag(&d);
            if (dist > 0.0f) {
                dist *= t;
                PSVECNormalize(&d, &d);
            }
            StoreVec_unk(pos, prev + ScaledVec_unk(d, dist));
        }
        actor->fn_80012CE4(pos, 1.0f);
    }
    return 0;
}

// inferred: heading of an actor; phase 0 sets the point it looks at (in front of its head, or of its
// position when the head is far from the reference node)
int ActionActorHeading::vf0C(Action* arg, int phase) {
    switch (phase) {
    case 0: {
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        Actor* actor = manager->FindActor_unk(section->m10);
        if (arg->m18 > 0) {
            int curve = arg->GetParam_unk(9)->m04.i;
            actor->m134 = lbl_8087F540->fn_8048B3B8(curve);
        }
        if (actor->m144 == 0) {
            break;
        }
        atn::Vector3 pos = actor->fn_80010374();
        if (actor->fn_8001296C() != 0) {
            MtxPtr neck = actor->fn_8001296C()->GetNodeMtx_unk("neck");
            MtxPtr ref = actor->fn_8001296C()->GetNodeMtx_unk("reference");
            if (neck != 0 && ref != 0) {
                atn::Vector3 head;
                atn::Vector3 neckPos;
                atn::Vector3 refPos;
                SetNodePos_unk(refPos, neckPos, ref, neck);
                float height = neckPos.y - refPos.y;
                head.x = ref[0][3];
                head.z = ref[2][3];
                head.y = ref[1][3] + height;
                if ((head - pos).Length_unk() <= height) {
                    SetPos_unk(pos, head);
                }
            }
        }
        pos += actor->fn_800112E0() * 10.0f;
        actor->mE8 = pos;
        actor->m144 = 0;
        break;
    }
    case 3:
        if (arg->m18 > 0) {
            Section* section = arg->fn_805381A0();
            EventManager_unk* manager = arg->fn_805381C8();
            int id = section->m10;
            Actor* actor = manager->FindActor_unk(id);
            lbl_8087F540->fn_8048C884(actor->m134);
        }
        break;
    case 2:
        if (arg->GetParam_unk(8)->m04.i == 0) {
            Section* section = arg->fn_805381A0();
            EventManager_unk* manager = arg->fn_805381C8();
            int id = section->m10;
            Actor* actor = manager->FindActor_unk(id);
            float speed = arg->m1C > 0 ? 1.0f / arg->m1C : 1.0f;
            actor->fn_80012D0C(speed);
        }
        break;
    case 6: {
        EventManager_unk* manager = arg->fn_805381C8();
        int id = arg->GetParam_unk(0)->m04.i;
        Actor* actor = manager->FindActor_unk(id);
        if (actor->m20 == 6) {
            arg->fn_80538DC4(2);
        }
        break;
    }
    }
    return 0;
}

// inferred: moves and turns a node of the model of the actor (parameter 0: node name hash, 1-3 offset,
// rotation from the parameter 4 in degrees): during the fade in the node eases along the curve of the actor
// from the offsets saved for the node (m118 positions, m124 rotations) and, once there, the offsets are
// accumulated into them; during the fade out it goes back to zero
// logica comparada con audit/semev.py 2026-12-23
int ActionActorNode::vf08(Action* arg) {
    float now = arg->fn_805381C8()->m198;
    Section* section = arg->fn_805381A0();
    EventManager_unk* manager = arg->fn_805381C8();
    Actor* owner = manager->GetActors_unk()->Find_unk(section->m10);
    Actor* actor = manager->FindActor_unk(section->m10);
    atn::Model* model = owner->fn_8001296C();
    if (model == 0) {
        return 0;
    }
    atn::Model::Res_unk* res = model->GetRes_unk();
    if (res == 0) {
        return 0;
    }
    unsigned int hash = arg->GetParam_unk(0)->m04.i;
    if (hash == 0) {
        return 0;
    }
    atn::Vector3 offset;
    offset.x = arg->GetParam_unk(1)->m04.f;
    offset.y = arg->GetParam_unk(2)->m04.f;
    offset.z = arg->GetParam_unk(3)->m04.f;
    atn::Vector3 angles = arg->fn_80538C14(4);
    fn_DegToRad_unk(&angles.x);
    int node = model->fn_800928B0(hash, 0);
    atn::Model::NodeEdit_unk* edit = model->fn_800948F0(res->m48[node]->m10);
    atn::Vector3 pos;
    atn::Vector3 rot;
    StoreVec_unk(pos, offset);
    StoreVec_unk(rot, angles);
    atn::Vector3 scale = edit != 0 ? edit->m20 : atn::Vector3(1.0f, 1.0f, 1.0f);
    int flags = edit != 0 ? edit->m04 : 0;
    int end;
    int start;
    int fadeIn = arg->m18;
    start = arg->m10;
    end = arg->m14;
    int fadeOut = arg->m1C;
    int length = end - start;
    float t = 1.0f;
    if (now <= (float)(start + fadeIn) && fadeIn >= 1) {
        float cur = arg->fn_805381C8()->m198;
        float last = (float)(int)((unsigned int)start + fadeIn);
        float min = StepOf_unk(EvMgr_unk());
        float left = last - cur;
        if (left < min) {
            left = 0.0f;
        }
        if (left > 0.0f) {
            t -= left / (float)fadeIn;
        }
        t = CurveAt_unk(actor->m13C, t);
        if (t == 1.0f) {
            atn::Vector3 newPos = FindKey_unk(actor->m118, node) + offset;
            atn::Vector3 newRot = FindKey_unk(actor->m124, node) + angles;
            SetKey_unk(actor->m118, node, newPos);
            SetKey_unk(actor->m124, node, newRot);
        } else {
            atn::Vector3 basePos = FindKey_unk(actor->m118, node);
            atn::Vector3 baseRot = FindKey_unk(actor->m124, node);
            atn::Vector3 dPos = pos - basePos;
            atn::Vector3 dRot = rot - baseRot;
            float dist = PSVECMag(&dPos);
            if (dist > 0.0f) {
                dist *= t;
                PSVECNormalize(&dPos, &dPos);
            }
            StoreVec_unk(pos, basePos + ScaledVec_unk(dPos, dist));
            StoreVec_unk(rot, baseRot + ScaledVec_unk(dRot, t));
        }
    } else if (now >= (float)(length - fadeOut) && fadeOut >= 1) {
        float k = 1.0f - (now - (float)(end - fadeOut)) / (float)fadeOut;
        pos *= k;
        rot *= k;
    }
    model->fn_80093F1C(res->m48[node]->m10, pos, rot, scale, flags);
    return 0;
}

// inferred: node edit of an actor; phase 0 resets the key lists of the edit, phases 2 and 3 (end) reset the
// edit of the node (parameter 0: name hash) unless parameter 8 keeps it
int ActionActorNode::vf0C(Action* arg, int phase) {
    switch (phase) {
    case 0: {
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        Actor* actor = manager->FindActor_unk(section->m10);
        if (arg->m18 > 0) {
            actor->m13C = lbl_8087F540->fn_8048B3B8(arg->GetParam_unk(7)->m04.i);
        }
        if (actor->m146 == 0 && arg->m14 - arg->m10 != 0) {
            break;
        }
        actor->m118.clear();
        actor->m124.clear();
        actor->m146 = 0;
        break;
    }
    case 2: {
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        Actor* actor = manager->FindActor_unk(section->m10);
        if (arg->m1C >= 1) {
            actor->m146 = 1;
        }
    }
    case 3: {
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        int id = section->m10;
        manager->GetActors_unk()->Find_unk(id);
        if (arg->GetParam_unk(8)->m04.i != 0) {
            break;
        }
        Actor* actor = manager->GetActors_unk()->Find_unk(id);
        Actor* target = manager->FindActor_unk(id);
        atn::Model* model = actor->fn_8001296C();
        if (model == 0) {
            return 0;
        }
        atn::Model::Res_unk* const& res = model->GetRes_unk();
        int node = model->fn_800928B0(arg->GetParam_unk(0)->m04.i, 0);
        model->fn_800948F0(res->m48[node]->m10);
        atn::Vector3 one(1.0f, 1.0f, 1.0f);
        model->fn_80093F1C(res->m48[node]->m10, lbl_807C7030, lbl_807C7030, one, 0);
        target->m146 = 1;
        break;
    }
    }
    return 0;
}

// inferred: the node `name` is a hair node of the hair kind `kind` (the cases fall through: each kind also
// moves the nodes of the following ones)
int ActionActorSetting::fn_80557E00(int kind, const char* name) {
    switch (kind) {
    case 0:
    case 2:
    case 3:
        if (strcmp(name, "hair_b") == 0 || strcmp(name, "hair_f") == 0) {
            return 1;
        }
    case 1:
        if (strcmp(name, "hair_b") == 0) {
            return 1;
        }
    case 4:
        if (strcmp(name, "hair_f") == 0 || strcmp(name, "hair_b_long1") == 0) {
            return 1;
        }
    case 5:
        if (strcmp(name, "hair_b1") == 0 || strcmp(name, "hair_l") == 0 || strcmp(name, "hair_r") == 0) {
            return 1;
        }
    case 6:
        if (strcmp(name, "hair_b1") == 0 || strcmp(name, "hair_f") == 0) {
            return 1;
        }
    }
    return 0;
}

// inferred: the earring bones that the setting moves for the model kind (auto-inlined into fn_80557F84; the
// linker drops the copy, which keeps its names before "pc101" in the pool); name invented
int IsEarringBone_unk(int kind, const char* node) {
    int on;
    switch (kind) {
    case 0:
        if (strcmp(node, "earring_L") == 0) {
            on = 1;
            break;
        }
    case 2:
    case 6:
        if (strcmp(node, "earring_L") == 0 || strcmp(node, "earring_R") == 0) {
            on = 1;
            break;
        }
    default:
        on = 0;
        break;
    }
    return on;
}

// inferred: the waist bones that the setting moves for the model kind (auto-inlined into fn_80557F84; the
// linker drops the copy, which keeps its names before "pc101" in the pool); name invented
int IsWaistBone_unk(int kind, const char* node) {
    int on;
    switch (kind) {
    case 0:
    case 1:
    case 3:
        if (strcmp(node, "waistcloth_L2") == 0 || strcmp(node, "waistcloth_R2") == 0) {
            on = 1;
            break;
        }
    case 5:
        if (strcmp(node, "waistcloth_L1") == 0 || strcmp(node, "waistcloth_R1") == 0) {
            on = 1;
            break;
        }
    default:
        on = 0;
        break;
    }
    return on;
}

// inferred: the bust bones that the setting moves for the model kind (auto-inlined into fn_80557F84; the
// linker drops the copy, which keeps its names before "pc101" in the pool); name invented
int IsBustBone_unk(int kind, const char* node) {
    int on;
    switch (kind) {
    case 2:
    case 5:
    case 6:
        if (strcmp(node, "bust_L") == 0 || strcmp(node, "bust_R") == 0) {
            on = 1;
            break;
        }
    default:
        on = 0;
        break;
    }
    return on;
}

// inferred: physics bones of the model (hair, earrings, cloth), read through an inline; name invented
static inline atn::FixedArray_unk<atn::PBoneInterface*, 8>& BonesOf_unk(atn::Model* model) {
    return model->m384;
}
// inferred: enables the physics bones of the character of `actor` that the settings move (hair, earrings,
// waist cloth and bust), by the kind of the model ("pc101" to "pc107")
void ActionActorSetting::fn_80557F84(Actor* actor, int hair, int earring, int waist, int bust) {
    CharaTask* chara = actor->fn_800128FC();
    if (chara == 0) {
        return;
    }
    std::string name = fn_8006B174(std::string(chara->GetModel_unk()->fn_8008B130()));
    name = name.substr(0, 5);
    int kind = -1;
    if (name.compare("pc101") == 0) {
        kind = 0;
    } else if (name.compare("pc102") == 0) {
        kind = 1;
    } else if (name.compare("pc103") == 0) {
        kind = 2;
    } else if (name.compare("pc104") == 0) {
        kind = 3;
    } else if (name.compare("pc105") == 0) {
        kind = 4;
    } else if (name.compare("pc106") == 0) {
        kind = 5;
    } else if (name.compare("pc107") == 0) {
        kind = 6;
    }
    atn::Model* model = chara->GetModel_unk();
    int onHair = 0;
    int onEarring = 0;
    int onWaist = 0;
    int onBust = 0;
    atn::FixedArray_unk<atn::PBoneInterface*, 8>& bones = BonesOf_unk(model);
    for (int i = 0; i < (int)bones.size(); i++) {
        const char* node = bones.mData[(unsigned int)i]->vf30();
        if (hair != 0) {
            onHair = fn_80557E00(kind, node);
        }
        if (earring != 0) {
            onEarring = IsEarringBone_unk(kind, node);
        }
        if (waist != 0) {
            onWaist = IsWaistBone_unk(kind, node);
        }
        if (bust != 0) {
            onBust = IsBustBone_unk(kind, node);
        }
        if (onHair != 0 || onEarring != 0 || onWaist != 0 || onBust != 0) {
            bones.mData[(unsigned int)i]->vf20(1);
        } else {
            bones.mData[(unsigned int)i]->vf20(0);
        }
    }
}

} // namespace Event

// inferred: instantiated here: its "basic_string: out_of_range" follows "pc107" in the pool (the linker drops
// the copy), as in atn/FileList.cpp
template std::string std::string::substr(std::string::size_type pos, std::string::size_type n) const;

namespace Event {

// inferred: starts a blink of the character over `length` frames with the fades of the action (inlined in
// ActionActorSetting::vf0C; vf08 has the same code with other arguments of the second blink; name invented)
inline void StartBlink_unk(CharaTask* chara, Action* arg, int length) {
    ActionParam_unk* param = arg->GetParam_unk(4);
    float fadeOut = (float)arg->m18;
    float fadeIn = (float)arg->m1C;
    float total = (float)length;
    float weight = param->m04.f;
    if ((fadeOut >= 1.0f || fadeIn >= 1.0f) && total >= 1.0f) {
        chara->m1188.StartBlink(weight, 1.0f, total, fadeOut, fadeIn);
        chara->m1188.m78 = 1;
    } else if ((atn::Abs_unk(fadeOut) < 1.1920929e-07f && atn::Abs_unk(fadeIn) < 1.1920929e-07f) || total == 0.0f) {
        chara->m1188.StartBlink(weight, 1.0f, total, 3.0f, 4.0f);
        if (total >= 1.0f) {
            chara->m1188.m78 = 1;
        }
    } else {
        chara->m1188.StartBlink(weight, 1.0f, 0.0f, 0.0f, 0.0f);
    }
}

// inferred: the hash and the state of the node of kind 6 are the same locals in phases 0 and 3 (registers)
// inferred: settings of an actor (parameter 0: kind); phase 0 applies them, phases 3 and 5 undo some
int ActionActorSetting::vf0C(Action* arg, int phase) {
    unsigned int hash;
    int show;
    switch (phase) {
    case 0: {
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        int id = section->m10;
        Actor* actor = manager->FindActor_unk(id);
        switch (arg->GetParam_unk(0)->m04.i) {
        case 0:
            actor->fn_8001256C(arg->GetParam_unk(1)->m04.i);
            break;
        case 1:
            actor->fn_800125C8(arg->GetParam_unk(1)->m04.i);
            break;
        case 2:
        {
            int id2 = arg->GetParam_unk(1)->m04.h[1];
            int b = arg->GetParam_unk(1)->m04.h[0];
            actor->fn_8001282C(id2, b);
        }
            break;
        case 3: {
            CharaTask* chara = actor != 0 ? actor->fn_800128FC() : 0;
            if (chara == 0) {
                break;
            }
            int length = arg->m14 - arg->m10;
            if (length <= 0) {
                break;
            }
            StartBlink_unk(chara, arg, length);
            break;
        }
        case 4:
        {
            int msg = arg->GetParam_unk(1)->m04.i;
            int state = arg->GetParam_unk(2)->m04.i;
            actor->fn_8001268C(msg, state);
        }
            break;
        case 5:
            actor->fn_80012638(arg->GetParam_unk(1)->m04.i);
            break;
        case 6: {
            hash = arg->GetParam_unk(1)->m04.i;
            show = arg->GetParam_unk(2)->m04.i;
            atn::Model* model = actor->fn_8001296C();
            if (model != 0) {
                arg->m38 = model->fn_80093D28(hash);
                model->fn_800937E8(hash, show);
            }
            break;
        }
        case 7:
            actor->fn_8001271C(arg->GetParam_unk(1)->m04.i);
            break;
        case 8: {
            CharaTask* chara = actor->fn_800128FC();
            if (chara != 0) {
                if (arg->GetParam_unk(1)->m04.i != 0) {
                    chara->m6A0 |= 0x10;
                } else {
                    chara->m6A0 &= ~0x10;
                }
            }
            break;
        }
        case 9: {
            CharaTask* chara = actor->fn_800128FC();
            if (chara != 0) {
                if (arg->GetParam_unk(1)->m04.i != 0) {
                    chara->mF94 = chara->mF98 - 1;
                } else {
                    chara->mF94 = 0;
                }
                chara->mFlag23 = 1;
            }
            break;
        }
        case 10:
        {
            int hair = arg->GetParam_unk(1)->m04.i;
            int earring = arg->GetParam_unk(2)->m04.i;
            int waist = arg->GetParam_unk(3)->m04.i;
            fn_80557F84(actor, hair, earring, waist, 0);
        }
            break;
        }
        break;
    }
    case 5: {
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        int id = section->m10;
        Actor* actor = manager->FindActor_unk(id);
        if (arg->GetParam_unk(0)->m04.i == 4) {
            actor->fn_8001268C(arg->GetParam_unk(1)->m04.i, 1);
        }
        break;
    }
    case 3: {
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        int id = section->m10;
        Actor* actor = manager->FindActor_unk(id);
        ActionParam_unk* param = arg->GetParam_unk(0);
        if (param->m04.i == 3) {
            CharaTask* chara = actor != 0 ? actor->fn_800128FC() : 0;
            if (chara == 0) {
                break;
            }
            if (arg->m14 - arg->m10 > 0) {
                chara->m1188.m78 = 0;
            }
        } else if (param->m04.i == 6) {
            hash = arg->GetParam_unk(1)->m04.i;
            show = arg->m38;
            atn::Model* model = actor->fn_8001296C();
            if (model == 0) {
                break;
            }
            if (show == -1) {
                model->fn_80093C20(hash);
            } else {
                model->fn_800937E8(hash, show != 0);
            }
        } else if (param->m04.i == 9) {
            CharaTask* chara = actor->fn_800128FC();
            if (chara == 0) {
                break;
            }
            if (arg->GetParam_unk(1)->m04.i != 0) {
                chara->mF94 = 0;
            } else {
                chara->mF94 = chara->mF98 - 1;
                chara->mFlag23 = 0;
            }
        }
        break;
    }
    }
    return 0;
}

// inferred: float value of a parameter, read into a local. Name invented.
static inline float ParamF_unk(const ActionParam_unk* param) {
    float value = param->m04.f;
    return value;
}

// inferred: float maximum, minimum and clamp by value (Clamp_unk gives other registers). Names invented.
static inline float MaxF_unk(float a, float b) { return a >= b ? a : b; }
static inline float MinF_unk(float a, float b) { return a <= b ? a : b; }
static inline float ClampF_unk(float x, float lo, float hi) { return MaxF_unk(lo, MinF_unk(hi, x)); }

// inferred: per frame part of the settings: kind 3 starts a blink of the character, kind 9 moves its
// counter mF94 towards zero or towards mF98 over the frames left
int ActionActorSetting::vf08(Action* arg) {
    Section* section = arg->fn_805381A0();
    EventManager_unk* manager = arg->fn_805381C8();
    int id = section->m10;
    Actor* actor = manager->FindActor_unk(id);
    switch (arg->GetParam_unk(0)->m04.i) {
    case 3: {
        CharaTask* chara = actor != 0 ? actor->fn_800128FC() : 0;
        if (chara == 0) {
            break;
        }
        int length = arg->m14 - arg->m10;
        if (length != 0) {
            break;
        }
        ActionParam_unk* param = arg->GetParam_unk(4);
        float fadeOut = (float)arg->m18;
        float fadeIn = (float)arg->m1C;
        float total = (float)length;
        float weight = ParamF_unk(param);
        if ((fadeOut >= 1.0f || fadeIn >= 1.0f) && total >= 1.0f) {
            chara->m1188.StartBlink(weight, 1.0f, total, fadeOut, fadeIn);
            chara->m1188.m78 = 1;
        } else if ((atn::Abs_unk(fadeOut) < 1.1920929e-07f && atn::Abs_unk(fadeIn) < 1.1920929e-07f) ||
                   total == 0.0f) {
            chara->m1188.StartBlink(weight, total, 0.0f, 3.0f, 4.0f);
            if (total >= 1.0f) {
                chara->m1188.m78 = 1;
            }
        } else {
            chara->m1188.StartBlink(weight, 1.0f, 0.0f, 0.0f, 0.0f);
        }
        break;
    }
    case 9: {
        int down = arg->GetParam_unk(1)->m04.i;
        CharaTask* chara = actor != 0 ? actor->fn_800128FC() : 0;
        if (chara == 0) {
            break;
        }
        float time;
        float max = (float)chara->mF98;
        float cur = ClampF_unk((float)chara->mF94, 0.0f, max);
        time = manager->m198;
        float left = (float)arg->m14 - time;
        float next;
        if (down != 0) {
            next = cur - cur / left;
        } else {
            next = cur + (max - cur) / left;
        }
        chara->mF94 = (int)ClampF_unk(next, 0.0f, max - 1.0f);
        break;
    }
    }
    return 0;
}

int ActionActorWind::vf0C(Action* arg, int phase) {
    switch (phase) {
    case 0: {
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        int id = section->m10;
        atn::Model* model = manager->FindActor_unk(id)->fn_8001296C();
        if (model != 0) {
            atn::Vector3 dir;
            dir = arg->fn_80538B18(0);
            float b = arg->GetParam_unk(3)->m04.f;
            float a = arg->GetParam_unk(4)->m04.f;
            model->fn_80097750(dir, a, b, arg->m14 - arg->m10);
        }
        break;
    }
    case 6:
        arg->fn_80538FD4(0);
        break;
    }
    return 0;
}
// inferred: per frame part of a material change: shows the material (parameter 0: name hash, 1: shown)
// and fades its colour from the saved one to the colour of the action (parameters 2-5: alpha, red, green,
// blue) over m18 frames, and back over the last m1C frames (to the colour saved at the start or at the
// load of the actor: parameters 6 and 7)
int ActionActorMaterial::vf08(Action* arg) {
    arg->fn_805381C8();
    Section* section = arg->fn_805381A0();
    EventManager_unk* manager = arg->fn_805381C8();
    int start;
    int length;
    int fadeIn;
    int fadeOut;
    Actor* actor;
    atn::Model::Res_unk* res;
    atn::Model* model;
    actor = FindActorAt_unk(manager, section->m10);
    GetTimes_unk(arg, start, length, fadeIn, fadeOut);
    model = actor->fn_8001296C();
    res = model->GetRes_unk();
    int index = model->fn_8009290C(arg->GetParam_unk(0)->m04.i);
    if (index >= 0) {
    int shown = arg->GetParam_unk(1)->m04.i;
    const char* const* name = &res->m50[index];
    model->fn_80093D98(*name, shown);
    if (shown != 0) {
    atn::Color target;
    target.a = arg->GetParam_unk(2)->m04.f;
    target.r = arg->GetParam_unk(3)->m04.f;
    target.g = arg->GetParam_unk(4)->m04.f;
    target.b = arg->GetParam_unk(5)->m04.f;
    ColorF_unk base = actor->m170[index];
    float now = arg->fn_805381C8()->m198;
    GXColor diffuseGX = (model->fn_80094B6C(*name))->fn_8000DD98();
    ColorF_unk diffuse(diffuseGX);
    GXColor ambientGX = model->fn_80094B6C(*name)->m1C;
    ColorF_unk ambient(ambientGX);
    GXColor thirdGX = model->fn_80094B6C(*name)->m20;
    ColorF_unk third(thirdGX);
    float t = 1.0f;
    if (now <= (float)(start + fadeIn) && fadeIn >= 1) {
        int fadeEnd = arg->m18;
        int fadeStart = arg->m10;
        float cur = arg->fn_805381C8()->m198;
        float end = (float)(fadeStart + fadeEnd);
        float min = StepOf_unk(EvMgr_unk());
        float left = end - cur;
        if (left < min) {
            left = 0.0f;
        }
        if (left > 0.0f) {
            t -= left / fadeIn;
        }
        float k = lbl_8087F540->fn_8048BD04(actor->m140, t);
        if (k == 1.0f) {
            diffuse.a = target.a;
            diffuse.r = target.r;
            diffuse.g = target.g;
            diffuse.b = target.b;
        } else {
            diffuse.a = base.a + (target.a - base.a) * k;
            diffuse.r = base.r + (target.r - base.r) * k;
            diffuse.g = base.g + (target.g - base.g) * k;
            diffuse.b = base.b + (target.b - base.b) * k;
        }
    }
    if (now >= (float)(length - fadeOut) && fadeOut >= 1) {
        atn::Color dst;
        if (arg->GetParam_unk(6)->m04.i != 0) {
            ColorF_unk saved = actor->m170[index];
            dst.r = saved.r;
            dst.g = saved.g;
            dst.b = saved.b;
            dst.a = saved.a;
        }
        if (arg->GetParam_unk(7)->m04.i != 0) {
            ColorF_unk loaded = actor->m158[index];
            dst.r = loaded.r;
            dst.g = loaded.g;
            dst.b = loaded.b;
            dst.a = loaded.a;
        }
        if (now == (float)length) {
            diffuse.a = dst.a;
            diffuse.r = dst.r;
            diffuse.g = dst.g;
            diffuse.b = dst.b;
        } else {
            diffuse.a += (dst.a - diffuse.a) / fadeOut;
            diffuse.r += (dst.r - diffuse.r) / fadeOut;
            diffuse.g += (dst.g - diffuse.g) / fadeOut;
            diffuse.b += (dst.b - diffuse.b) / fadeOut;
        }
    }
    model->fn_80094958(*name, &diffuse, &third, &ambient);
    }
    }
    return 0;
}
// inferred: colour of a material in floats (as in Event/Puppeteer_CharaTask). Name invented.
static inline ColorF_unk MatColor_unk(GXColor c) { return ColorF_unk(c); }

// inferred: saves the colour (and the visibility) of a material of the actor. Names invented.
static inline void SetSavedColor_unk(Actor* actor, int index, ColorF_unk color) { actor->m170[index] = color; }
static inline void SetSaved_unk(Actor* actor, int index, ColorF_unk color, int shown) {
    actor->m170[index] = color;
    actor->m17C[index] = shown;
}

// inferred: atn::Color::ToU32 with the channels by reference (by value the first one changes its register).
// Names invented.
static inline unsigned int ChannelToU8_unk(const float& f) {
    unsigned int u = f >= 1.0f ? 255 : (f <= 0.0f ? 0 : (unsigned int)(f * 255.0f + 0.5f));
    return u;
}
static inline unsigned int ColorToU32_unk(const ColorF_unk& c) {
    unsigned int ur = ChannelToU8_unk(c.r);
    unsigned int ug = ChannelToU8_unk(c.g);
    unsigned int ub = ChannelToU8_unk(c.b);
    unsigned int ua = ChannelToU8_unk(c.a);
    return (ua << 24) | (ur << 16) | (ug << 8) | ub;
}

// inferred: length and fade in of an action, read together (as GetTimes_unk). Name invented.
static inline void GetLength_unk(const Action* arg, int& length, int& fadeIn) {
    int count, in;
    count = arg->m14 - arg->m10;
    in = arg->m18;
    length = count;
    fadeIn = in;
}

// inferred: material change of an actor; phase 0 sets the colour of the action at once (without fades),
// phases 3 and 4 (end) restore the colour saved at the start (parameter 6) or at the load of the actor
// (parameter 7), or save the current one
int ActionActorMaterial::vf0C(Action* arg, int phase) {
    switch (phase) {
    case 0: {
        int length, fadeIn;
        GetLength_unk(arg, length, fadeIn);
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        Actor* actor = FindInList_unk(manager, section->m10);
        atn::Model* model = actor->fn_8001296C();
        atn::Model::Res_unk* res = model->GetRes_unk();
        int index = model->fn_8009290C(arg->GetParam_unk(0)->m04.i);
        if (arg->m18 > 0) {
            int curve = arg->GetParam_unk(8)->m04.i;
            actor->m140 = lbl_8087F540->fn_8048B3B8(curve);
        }
        if (actor->m188 != 0) {
            actor->fn_80013558();
            actor->m188 = 0;
        }
        if (index >= 0) {
            const char* const* name = &res->m50[index];
            Material_unk* material = model->fn_80094B6C(*name);
            if (length == 0 || fadeIn == 0) {
                atn::Color target;
                target.a = arg->GetParam_unk(2)->m04.f;
                target.r = arg->GetParam_unk(3)->m04.f;
                target.g = arg->GetParam_unk(4)->m04.f;
                target.b = arg->GetParam_unk(5)->m04.f;
                model->fn_80094958(*name, &target, &MatColor_unk(material->m20), &MatColor_unk(material->m1C));
            }
        }
        break;
    }
    case 3:
    case 4: {
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        Actor* actor = FindInList_unk(manager, section->m10);
        atn::Model* model = actor->fn_8001296C();
        atn::Model::Res_unk* res = model->GetRes_unk();
        int index = model->fn_8009290C(arg->GetParam_unk(0)->m04.i);
        const char* const* name = &res->m50[index];
        Material_unk* material = model->fn_80094B6C(*name);
        if (index < 0) {
            break;
        }
        int done = 0;
        if (arg->GetParam_unk(6)->m04.i != 0) {
            ColorF_unk saved = actor->m170[index];
            model->fn_80094958(*name, &saved, &MatColor_unk(material->m20), &MatColor_unk(material->m1C));
            model->fn_80093D98(*name, actor->m17C[index]);
            done = 1;
        }
        if (arg->GetParam_unk(7)->m04.i != 0) {
            ColorF_unk loaded = actor->m158[index];
            model->fn_80094958(*name, &loaded, &MatColor_unk(material->m20), &MatColor_unk(material->m1C));
            model->fn_80093D98(*name, actor->m164[index]);
            SetSavedColor_unk(actor, index, loaded);
            actor->m17C[index] = ColorToU32_unk(loaded);
            done = 1;
        }
        if (done == 0) {
            ColorF_unk diffuse((model->fn_80094B6C(*name))->fn_8000DD98());
            int shown = model->fn_80093E90(fn_800DC6B4(*name));
            SetSaved_unk(actor, index, diffuse, shown);
        }
        break;
    }
    }
    return 0;
}



int ActionActorWind::vf08(Action* arg) {
    return 0;
}

int ActionActorPose::vf08(Action* arg) {
    return 0;
}

int ActionActorFacial::vf08(Action* arg) {
    return 0;
}

int ActionActorMotion::vf08(Action* arg) {
    return 0;
}

} // namespace Event

// inferred: explicit instantiation: the string of reserve() goes before the ones of do_replace() in the pool
template void std::basic_string<char>::reserve(std::basic_string<char>::size_type);
