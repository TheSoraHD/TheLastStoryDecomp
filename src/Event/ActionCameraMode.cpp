#include "Event/Section.h"
#include "Event/Cut.h"
#include "atn/RenderManager.h"
#include "Event/Manager.h"
#include "Event/Behavior.h"
#include "Event/ActionProcessors_unk.h"
#include "Event/Path.h"
#include "atn/LH_Xsca.h"
#include "atn/Color4f_unk.h"
#include "atn/Model_unk.h"
#include "game/MapManager.h"
#include "macros.h"
#include "atn/SoundManager.h"
#include <boost/bind.hpp>

// Camera actions of the events: processors with vf08 (per frame) and vf0C (phase 0: start, 3/4:
// end), as the Event::Behavior* ones. Class names from the RTTI; the order of the vtables is
// Inertia, Motion, Focus, Setting, Shake, Effect, Mode.

namespace atn {


} // namespace atn

extern "C" atn::Vector3 lbl_807C7030;      // inferred: zero vector

namespace Event {

} // namespace Event

extern "C" atn::RenderConfig* lbl_8087EFA8; namespace atn {
class RenderManager;
}

namespace Event {

// inferred: camera of the section of an action
inline EventCamera_unk* GetCamera_unk(Section* section) {
    return &lbl_8087F540->mCameras[section->m10];
}

// inferred: lookup of a path by id (as in Event/ActionActorPosition.cpp)
inline Path* EventManager_unk::FindPath_unk(int id) {
    std::vector<Path>& list = m154;
    for (int i = 0; i < (int)list.size(); i++) {
        Path* path = &list[(unsigned int)i];
        if (id == path->m14) {
            return path;
        }
    }
    return 0;
}

} // namespace Event


namespace Event {

inline CameraTarget_unk::CameraTarget_unk(Actor* actor, int node, atn::Vector3 offset, Path* path)
    : mActor(actor), mNode(node), mOffset(offset), mPath(path) {}
inline void EventCamera_unk::SetFront_unk(atn::Vector3 dir) {
    m274 = dir;
}

// inferred: matrix of the node `name` of the model of an actor (name invented)
static inline MtxPtr ActorNodeMtx_unk(Actor* actor, const char* name) {
    return actor->fn_8001296C()->GetNodeMtx_unk(name);
}
// inferred: integer value of a parameter (as in Event/ActionEffectPlay.cpp)
static inline int IntL_unk(const ActionParam_unk* param) {
    int v = param->m04.i;
    return v;
}

// inferred: sets the camera of the section (phase 0, modes 0-5: eye and target on actors, orbit, look at,
// free, two paths and along a path), releases its curves (phases 3 and 4) and holds the kind 6 actors
// (phase 6). Names invented. The offsets of the actors of kind 6 are converted by the sequence.
// NONMATCHING: 91.3% (logica comparada con audit/semev.py 2026-12-23; logica revisada 2026-12-23) - saved registers (the original keeps arg in r31), stack slots of the offsets, and
// the original passes the two shorts of fn_80112918 without extsh
static inline int IsPos_unk(int n) { return n > 0; }
static inline int IdOf_unk(const CommonData& d) {
    return d.m14;
}
static inline EventCamera_unk* CameraOf_unk(const Section* section) {
    Manager* m = lbl_8087F540;
    return &m->mCameras[section->m10];
}
static inline float FloatL_unk(const ActionParam_unk* param) {
    float v = param->m04.f;
    return v;
}
static inline int ParamInt_unk(Action* arg, int n) {
    return arg->GetParam_unk(n)->m04.i;
}
static inline int ParamIntL_unk(Action* arg, int n) {
    int v = arg->GetParam_unk(n)->m04.i;
    return v;
}
static inline float ParamFloat_unk(Action* arg, int n) {
    return arg->GetParam_unk(n)->m04.f;
}
static inline float ParamFloatL_unk(Action* arg, int n) {
    float v = arg->GetParam_unk(n)->m04.f;
    return v;
}
struct ParamVal_unk {
    int v;
};
static inline float Speed_unk(Action* arg, float v) {
    return v / (arg->m14 - arg->m10);
}
static inline float Speed2_unk(Action* arg, int n) {
    return arg->GetParam_unk(n)->m04.f / (arg->m14 - arg->m10);
}
static inline float Speed3_unk(Action* arg, int n) {
    int length = arg->m14 - arg->m10;
    return arg->GetParam_unk(n)->m04.f / length;
}
static inline float Div_unk(const Action* a, float v) {
    int n = a->m14 - a->m10;
    return v / n;
}
static inline Actor* FindActor2_unk(EventManager_unk* m, int id) {
    std::vector<Actor>& list = m->m164;
    for (int i = 0; i < (int)list.size(); i++) {
        if (id == IdOf_unk(list[(unsigned int)i])) {
            return &list[(unsigned int)i];
        }
    }
    return 0;
}
static inline Actor* FindActor3_unk(EventManager_unk* m, int id) {
    Actor* found = m->FindActor_unk(id);
    return found;
}
static inline Path* FindPath2_unk(EventManager_unk* m, int id) {
    std::vector<Path>& list = m->m154;
    for (int i = 0; i < (int)list.size(); i++) {
        if (id == IdOf_unk(list[(unsigned int)i])) {
            return &list[(unsigned int)i];
        }
    }
    return 0;
}
static inline Path* FindPath3_unk(EventManager_unk* m, int id) {
    Path* found = m->FindPath_unk(id);
    return found;
}
int ActionCameraMode::vf0C(Action* arg, int phase) {
    switch (phase) {
    case 0: {
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        int mode = arg->GetParam_unk(0)->m04.i;
        int a = arg->GetParam_unk(1)->m04.i;
        int b = arg->GetParam_unk(2)->m04.i;
        EventCamera_unk* camera = CameraOf_unk(section);
        camera->fn_80112918(a, arg->m18, b);
        if (mode != 1) {
            lbl_8087F540->fn_80481818();
        }
        if (mode == 0) {
            Actor* eyeActor = FindActor2_unk(manager, arg->GetParam_unk(3)->m04.i);
            int eyeNode = arg->GetParam_unk(4)->m04.i;
            atn::Vector3 eyeOffset;
            eyeOffset.x = arg->GetParam_unk(5)->m04.f;
            eyeOffset.y = arg->GetParam_unk(6)->m04.f;
            eyeOffset.z = arg->GetParam_unk(7)->m04.f;
            if (eyeActor->m20 == 6) {
                eyeOffset = manager->fn_80541BD8(eyeOffset);
            }
            Actor* atActor = FindActor2_unk(manager, arg->GetParam_unk(8)->m04.i);
            int atNode = arg->GetParam_unk(9)->m04.i;
            atn::Vector3 atOffset;
            atOffset.x = arg->GetParam_unk(10)->m04.f;
            atOffset.y = arg->GetParam_unk(11)->m04.f;
            atOffset.z = arg->GetParam_unk(12)->m04.f;
            if (atActor->m20 == 6) {
                atOffset = manager->fn_80541BD8(atOffset);
            }
            float roll = atn::DegToRad_unk(arg->GetParam_unk(13)->m04.f);
            int reset = arg->GetParam_unk(14)->m04.i;
            int id = arg->GetParam_unk(15)->m04.i;
            int keep = IsPos_unk(arg->m18);
            CameraTarget_unk eye(eyeActor, eyeNode, eyeOffset);
            CameraTarget_unk at(atActor, atNode, atOffset);
            camera->fn_80112F5C(eye, at, reset == 0, keep, id, roll);
        } else if (mode == 1) {
            Actor* eyeActor = FindActor2_unk(manager, arg->GetParam_unk(3)->m04.i);
            int eyeNode = arg->GetParam_unk(4)->m04.i;
            atn::Vector3 offset;
            offset.x = arg->GetParam_unk(5)->m04.f;
            offset.y = arg->GetParam_unk(6)->m04.f;
            offset.z = arg->GetParam_unk(7)->m04.f;
            if (eyeActor->m20 == 6) {
                offset = manager->fn_80541BD8(offset);
            }
            float yaw = atn::DegToRad_unk(arg->GetParam_unk(8)->m04.f);
            float pitch = atn::DegToRad_unk(arg->GetParam_unk(9)->m04.f);
            int keep = ParamInt_unk(arg, 10);
            // inferred: read and never used (the original compares the count with 11 and has no branch)
            int fade = arg->GetParam_unk(11)->m04.i;
            int reset = arg->GetParam_unk(12)->m04.i;
            int head = arg->GetParam_unk(13)->m04.i;
            CameraTarget_unk eye(eyeActor, eyeNode, offset);
            camera->fn_8011375C(eye, reset == 0, yaw, pitch, 0.035f);
            camera->m640 = head;
            if (head != 0) {
                atn::Vector3 dir(0.0f, 0.0f, 1.0f);
                atn::Matrix3x4 m(*(atn::Matrix3x4*)ActorNodeMtx_unk(eyeActor, "head"));
                m.m[0][3] = 0.0f;
                m.m[1][3] = 0.0f;
                m.m[2][3] = 0.0f;
                PSMTXMultVec(m.m, &dir, &dir);
                camera->SetFront_unk(dir);
            } else {
                camera->SetFront_unk(eyeActor->fn_800112E0());
            }
            if (keep == 0) {
                lbl_8087F540->fn_804816F4();
            }
        } else if (mode == 2) {
            Actor* atActor = FindActor2_unk(manager, arg->GetParam_unk(3)->m04.i);
            int atNode = arg->GetParam_unk(4)->m04.i;
            atn::Vector3 offset;
            offset.x = arg->GetParam_unk(5)->m04.f;
            offset.y = arg->GetParam_unk(6)->m04.f;
            offset.z = arg->GetParam_unk(7)->m04.f;
            if (atActor->m20 == 6) {
                offset = manager->fn_80541BD8(offset);
            }
            float roll = atn::DegToRad_unk(arg->GetParam_unk(8)->m04.f);
            float dist = arg->GetParam_unk(9)->m04.f;
            if (dist < 0.01f) {
                dist = 0.01f;
            }
            int reset = arg->GetParam_unk(10)->m04.i;
            CameraTarget_unk at(atActor, atNode, offset);
            camera->fn_801139E4(at, reset == 0, dist, roll);
        } else if (mode == 3) {
            camera->fn_801129B4();
        } else if (mode == 4) {
            Path* eyePath = FindPath2_unk(manager, arg->GetParam_unk(3)->m04.i);
            if (eyePath == 0) {
                break;
            }
            Path* atPath = FindPath2_unk(manager, arg->GetParam_unk(4)->m04.i);
            if (atPath == 0) {
                break;
            }
            Actor* atActor = FindActor2_unk(manager, arg->GetParam_unk(5)->m04.i);
            int atNode = arg->GetParam_unk(6)->m04.i;
            atn::Vector3 offset;
            offset.x = arg->GetParam_unk(7)->m04.f;
            offset.y = arg->GetParam_unk(8)->m04.f;
            offset.z = arg->GetParam_unk(9)->m04.f;
            if (atActor->m20 == 6) {
                offset = manager->fn_80541BD8(offset);
            }
            float roll = atn::DegToRad_unk(arg->GetParam_unk(10)->m04.f);
            int id = arg->GetParam_unk(11)->m04.i;
            int reset = arg->GetParam_unk(12)->m04.i;
            CameraTarget_unk eye;
            eye.mPath = eyePath;
            CameraTarget_unk at(atActor, atNode, offset, atPath);
            camera->fn_80113CD4(eye, at, id, reset == 0, roll);
        } else if (mode == 5) {
            Path* path = FindPath2_unk(manager, arg->GetParam_unk(3)->m04.i);
            if (path == 0) {
                break;
            }
            Path* atPath = FindPath2_unk(manager, arg->GetParam_unk(4)->m04.i);
            if (atPath == 0) {
                break;
            }
            Actor* atActor = FindActor2_unk(manager, arg->GetParam_unk(5)->m04.i);
            int atNode = arg->GetParam_unk(6)->m04.i;
            atn::Vector3 offset;
            offset.x = arg->GetParam_unk(7)->m04.f;
            offset.y = arg->GetParam_unk(8)->m04.f;
            offset.z = arg->GetParam_unk(9)->m04.f;
            if (atActor->m20 == 6) {
                offset = manager->fn_80541BD8(offset);
            }
            float roll = atn::DegToRad_unk(arg->GetParam_unk(10)->m04.f);
            int id = arg->GetParam_unk(11)->m04.i;
            float speed = Div_unk(arg, FloatL_unk(arg->GetParam_unk(12)));
            float t = arg->GetParam_unk(13)->m04.f;
            int reset = arg->GetParam_unk(14)->m04.i;
            CameraTarget_unk at(atActor, atNode, offset, atPath);
            camera->fn_801140A0(path, at, id, reset == 0, speed, t, roll);
        }
        break;
    }
    case 3:
    case 4: {
        EventCamera_unk* camera = GetCamera_unk(arg->fn_805381A0());
        lbl_8087F540->fn_8048C884(camera->m28C);
        int mode = arg->GetParam_unk(0)->m04.i;
        if (mode == 1) {
            if (arg->GetParam_unk(11)->m04.i == 0) {
                lbl_8087F540->fn_804817D4();
            }
        } else if (mode == 0 || mode == 4 || mode == 5) {
            lbl_8087F540->fn_8048BD64(camera->m290);
        }
        break;
    }
    case 6: {
        EventManager_unk* manager = arg->fn_805381C8();
        int mode = IntL_unk(arg->GetParam_unk(0));
        if (mode == 0) {
            if (FindActor2_unk(manager, arg->GetParam_unk(3)->m04.i)->m20 == 6) {
                arg->fn_80538DC4(5);
            }
            if (FindActor2_unk(manager, arg->GetParam_unk(8)->m04.i)->m20 == 6) {
                arg->fn_80538DC4(10);
            }
        } else if (mode == 1) {
            if (FindActor2_unk(manager, arg->GetParam_unk(3)->m04.i)->m20 == 6) {
                arg->fn_80538DC4(5);
            }
        } else if (mode == 2) {
            if (FindActor2_unk(manager, arg->GetParam_unk(3)->m04.i)->m20 == 6) {
                arg->fn_80538DC4(5);
            }
        }
        break;
    }
    }
    return 0;
}

// inferred: screen effect of the camera mode action (fade/flash: kind, two times and an ARGB color)

int ActionCameraMode::vf08(Action* arg) {
    EventManager_unk* manager = arg->fn_805381C8();
    Section* section = arg->fn_805381A0();
    float now = manager->m198;
    int length;
    int start = arg->m10;
    int mode = arg->GetParam_unk(0)->m04.i;
    if (mode == 0) {
        length = arg->m18;
        if (length <= 0) {
            return 0;
        }
        GetCamera_unk(section)->fn_801129C0((now - start) / length);
    } else if (mode == 4) {
        length = arg->m14 - start;
        if (length <= 0) {
            return 0;
        }
        GetCamera_unk(section)->fn_801129C0((now - start) / length);
    }
    return 0;
}

int ActionCameraShake::vf0C(Action* arg, int phase) {
    switch (phase) {
    case 0: {
        lbl_8087F540->fn_80481818();
        Section* section = arg->fn_805381A0();
        arg->fn_805381C8();
        atn::Vector3 amp;
        amp.x = arg->GetParam_unk(0)->m04.f;
        amp.y = arg->GetParam_unk(1)->m04.f;
        amp.z = arg->GetParam_unk(2)->m04.f;
        float a = arg->GetParam_unk(3)->m04.f;
        atn::Vector3 freq;
        freq.x = arg->GetParam_unk(4)->m04.f;
        freq.y = arg->GetParam_unk(5)->m04.f;
        freq.z = arg->GetParam_unk(6)->m04.f;
        float b = arg->GetParam_unk(7)->m04.f;
        GetCamera_unk(section)->fn_8011462C(1, amp, freq, a, b);
        break;
    }
    case 3:
    case 4:
        GetCamera_unk(arg->fn_805381A0())->fn_8011462C(0, lbl_807C7030, lbl_807C7030, 0.0f, 0.0f);
        break;
    }
    return 0;
}

int ActionCameraSetting::vf0C(Action* arg, int phase) {
    if (phase == 0) {
        lbl_8087F540->fn_80481818();
        Section* section = arg->fn_805381A0();
        if (arg->GetParam_unk(0)->m04.i != 0) {
            GetCamera_unk(section)->fn_80112840();
        }
    }
    return 0;
}

int ActionCameraSetting::vf08(Action* arg) {
    Section* section = arg->fn_805381A0();
    EventManager_unk* manager = arg->fn_805381C8();
    float fovy;
    float curFovy;
    float aspect;
    float curAspect;
    float now = manager->m198;
    float left = (float)(arg->m10 + arg->m18) - now;
    float t;
    if (left > 0.0f) {
        t = lbl_8087F540->mB4 / left;
        if (t > 1.0f) {
            t = 1.0f;
        }
    } else {
        t = 1.0f;
    }
    EventCamera_unk* camera = GetCamera_unk(section);
    fovy = arg->GetParam_unk(1)->m04.f;
    if (fovy != 0.0f) {
        curFovy = camera->mFovy;
        float f = curFovy + t * (atn::DegToRad_unk(fovy) - curFovy);
        camera->m1FC = f;
        camera->mFovy = f;
    }
    aspect = arg->GetParam_unk(2)->m04.f;
    if (aspect != 0.0f) {
        curAspect = camera->mAspect;
        camera->mAspect = curAspect + t * (aspect - curAspect);
    }
    // inferred: two more parameters are tested but not used
    float p3 = arg->GetParam_unk(3)->m04.f;
    if (p3 != 0.0f) {
        float unused = p3;
    }
    float p4 = arg->GetParam_unk(4)->m04.f;
    if (p4 != 0.0f) {
        float unused = p4;
    }
    return 0;
}

// (tried locals and a const accessor); the color part matches
void ActionCameraEffect::fn_8055BB08(MapArea* area, const void* data) {
    Action* arg = (Action*)data;
    if (arg->GetParam_unk(1)->m04.i != 0) {
        area->mScene.mFog.mMode = arg->GetParam_unk(2)->m04.i + 1;
        area->mScene.mFog.mStart = arg->GetParam_unk(3)->m04.f;
        area->mScene.mFog.mEnd = arg->GetParam_unk(4)->m04.f;
        unsigned int c = arg->GetParam_unk(5)->m04.i;
        area->mScene.mFog.mColor = atn::Color4f_unk((1.0f / 255.0f) * ((c >> 16) & 0xFF), (1.0f / 255.0f) * ((c >> 8) & 0xFF),
                                   (1.0f / 255.0f) * (c & 0xFF), (1.0f / 255.0f) * (c >> 24));
    } else {
        area->mScene.mFog.mMode = 0;
    }
}

void ActionCameraEffect::fn_8055BC5C(MapArea* area, void* arg) {
    area->mScene.mHaze = *(HazeParam_unk*)arg;
}

} // namespace Event
// inferred: weak copy of game/GameTask.cpp (by value: the argument is a copy)
inline void atn::RenderConfig::SetDamage_unk(DamageEffectParam_unk p) {
    m374 = p;
}
namespace Event {

// inferred: fog colour from a packed ARGB parameter (name invented)
inline void SetFogColor_unk(atn::Scene* view, unsigned int c) {
    view->mFog.mColor = atn::Color4f_unk((1.0f / 255.0f) * ((c >> 16) & 0xFF), (1.0f / 255.0f) * ((c >> 8) & 0xFF),
                                         (1.0f / 255.0f) * (c & 0xFF), (1.0f / 255.0f) * (c >> 24));
}

// inferred: copy of a haze setting (one inline level more, as atn::VecAssign_unk; name invented)
inline void HazeAssign_unk(HazeParam_unk& dst, const HazeParam_unk& src) {
    dst = src;
}

// inferred: phase 0 sets the effect of type param 0 (1 bloom, 2 fog, 3 wait, 4 damage, 5 rain, 6 haze,
// 7 screen fade), phase 2 fades the screen back and phase 3 restores the settings. The haze vectors are
// filled member by member: with the constructors the function goes over the inlining budget
// (docs/inlining.md R3) and GetParam_unk is called out of line (32%). The bias/scale loops and the kernel
// array give the unrolled checks and the word copy of the original
int ActionCameraEffect::vf0C(Action* arg, int phase) {
    switch (phase) {
    case 0:
        lbl_8087F540->fn_80481818();
        arg->fn_805381A0();
        switch (arg->GetParam_unk(0)->m04.i) {
        case 1: {
            int enable = arg->GetParam_unk(1)->m04.i;
            if (enable != 0) {
                BloomParam_unk bloom = lbl_8087EFA8->m054;
                bloom.mEnabled = enable;
                unsigned int c = arg->GetParam_unk(2)->m04.i;
                bloom.mColor[0] = RsColor_unk((1.0f / 255.0f) * ((c >> 16) & 0xFF), (1.0f / 255.0f) * ((c >> 8) & 0xFF),
                                              (1.0f / 255.0f) * (c & 0xFF), (1.0f / 255.0f) * (c >> 24));
                for (int i = 0; i < 3; i++) {
                    bloom.mBias[i] = arg->GetParamAt_unk(3 + i)->m04.i;
                }
                for (int i = 0; i < 3; i++) {
                    bloom.mScale[i] = arg->GetParamAt_unk(6 + i)->m04.i;
                }
                bloom.mStrength = arg->GetParam_unk(9)->m04.i;
                if (bloom.mStrength < 0) {
                    bloom.mStrength = 0;
                }
                if (bloom.mStrength > 0x80) {
                    bloom.mStrength = 0x80;
                }
                lbl_8087EFA8->m054 = bloom;
            } else {
                lbl_8087EFA8->m054.mEnabled = enable;
            }
            break;
        }
        case 2: {
            atn::Scene* view = atn::RenderManager::instance_->fn_800C16B4();
            if (arg->GetParam_unk(1)->m04.i != 0) {
                view->mFog.mMode = arg->GetParam_unk(2)->m04.i + 1;
                view->mFog.mStart = arg->GetParam_unk(3)->m04.f;
                view->mFog.mEnd = arg->GetParam_unk(4)->m04.f;
                unsigned int c = arg->GetParam_unk(5)->m04.i;
                SetFogColor_unk(view, c);
            } else {
                view->mFog.mMode = 0;
            }
            MapManager::instance_->fn_80491528(boost::bind(&ActionCameraEffect::fn_8055BB08, this, _1, _2), arg);
            break;
        }
        case 3:
            arg->m38 = 0;
            break;
        case 4: {
            DamageEffectParam_unk damage;
            damage.mEnabled = 1;
            unsigned int c = arg->GetParam_unk(1)->m04.i;
            damage.mColor = RsColor_unk((1.0f / 255.0f) * ((c >> 16) & 0xFF), (1.0f / 255.0f) * ((c >> 8) & 0xFF),
                                        (1.0f / 255.0f) * (c & 0xFF), (1.0f / 255.0f) * (c >> 24));
            damage.mAngle = arg->GetParam_unk(2)->m04.f;
            damage.mScale = arg->GetParam_unk(3)->m04.f;
            damage.mZoom = MIN(MAX(arg->GetParam_unk(4)->m04.f, -1.0f), 0.05f);
            lbl_8087EFA8->SetDamage_unk(damage);
            break;
        }
        case 5: {
            RainParam_unk rain;
            rain.mEnabled = arg->GetParam_unk(1)->m04.i;
            rain.mRate = arg->GetParam_unk(2)->m04.f;
            rain.mWarp = arg->GetParam_unk(3)->m04.f;
            lbl_8087EFA8->m2AC = rain;
            break;
        }
        case 6: {
            HazeParam_unk haze;
            haze.mEnabled = arg->GetParam_unk(1)->m04.i;
            haze.mWarp = arg->GetParam_unk(2)->m04.f;
            atn::Vector2_unk v;
            v.x = arg->GetParam_unk(3)->m04.f;
            v.y = arg->GetParam_unk(4)->m04.f;
            if (v.x <= 0.0f) {
                v.x = 0.01f;
            }
            if (v.y <= 0.0f) {
                v.y = 0.01f;
            }
            haze.mScale = v;
            v.x = arg->GetParam_unk(5)->m04.f;
            v.y = arg->GetParam_unk(6)->m04.f;
            haze.mScroll = v;
            v.x = arg->GetParam_unk(7)->m04.f;
            v.y = arg->GetParam_unk(8)->m04.f;
            haze.mPos = v;
            v.x = arg->GetParam_unk(9)->m04.f;
            v.y = arg->GetParam_unk(10)->m04.f;
            haze.mSize = v;
            RsVector4_unk fade;
            fade.x = arg->GetParam_unk(11)->m04.f;
            fade.y = arg->GetParam_unk(12)->m04.f;
            fade.z = arg->GetParam_unk(13)->m04.f;
            fade.w = arg->GetParam_unk(14)->m04.f;
            haze.mFade = fade;
            HazeAssign_unk(atn::RenderManager::instance_->fn_800C16B4()->mHaze, haze);
            MapManager::instance_->fn_80491528(boost::bind(&ActionCameraEffect::fn_8055BC5C, this, _1, _2), &haze);
            break;
        }
        case 7: {
            arg->m38 = 0;
            int color = arg->GetParam_unk(1)->m04.i;
            lbl_8087F540->fn_8047F8A4(-1.0f);
            lbl_8087F540->fn_8047F850(arg->m18, color & 0x00FFFFFF, color | 0xFF000000);
            if (arg->fn_805381C8()->m190 == 0x151E && arg->m18 > 0 && lbl_8087EFE8 != 0) {
                lbl_8087EFE8->fn_800CF7DC(1, 4, arg->m18 - 30);
            }
            break;
        }
        }
        break;
    case 2:
        if (arg->GetParam_unk(0)->m04.i == 7) {
            int color = arg->GetParam_unk(1)->m04.i;
            lbl_8087F540->fn_8047F8A4(-1.0f);
            lbl_8087F540->fn_8047F850(arg->m1C, color | 0xFF000000, color & 0x00FFFFFF);
        }
        break;
    case 3:
        switch (arg->GetParam_unk(0)->m04.i) {
        case 0: {
            MotionBlurParam_unk* dst = &lbl_8087F540->m1DC0;
            *dst = lbl_8087EFA8->m240;
            break;
        }
        case 4: {
            DamageEffectParam_unk damage;
            damage.mEnabled = 0;
            lbl_8087EFA8->SetDamage_unk(damage);
            break;
        }
        case 7: {
            EventManager_unk* manager = arg->fn_805381C8();
            if (manager == 0 ||
                (manager->m190 != 0xC87 &&
                 (manager->m190 != 0xFB5 || manager->fn_80541210() == 0 || manager->fn_80541210()->mIndex != 0xE))) {
                lbl_8087F540->fn_8047F8A4(-100.0f);
            }
            if (arg->fn_805381C8()->m190 == 0x151E && arg->m18 > 0 && lbl_8087EFE8 != 0) {
                lbl_8087EFE8->fn_800CF45C(0, 0);
            }
            break;
        }
        }
        break;
    }
    return 0;
}

// inferred: 0 to 1 over the fade in (m18 frames from the start), 1 to 0 over the fade out (m1C frames
// before the end), 1 in between
// inferred: read through a function (its register comes after the one of the action, vf08 of ActionCameraEffect)
inline int FadeOut_unk(const Action* arg) {
    return arg->m1C;
}

inline float FadeRate_unk(Action* arg, float now, int start, int end) {
    float rate;
    if (start <= now && now <= start + arg->m18) {
        now -= start;
        if (now <= 0.0f) {
            rate = 0.0f;
        } else {
            rate = now / arg->m18;
        }
    } else if (end - arg->m1C <= now && now <= end) {
        now -= end - arg->m1C;
        if (now <= 0.0f) {
            rate = 1.0f;
        } else {
            rate = 1.0f - now / arg->m1C;
        }
    } else {
        rate = 1.0f;
    }
    return rate;
}

// inferred: damage effect of the parameters of `arg` (zoom faded in and out)
inline DamageEffectParam_unk GetDamage_unk(Action* arg, float now, int start, int end) {
    DamageEffectParam_unk damage;
    damage.mEnabled = 1;
    unsigned int c = arg->GetParam_unk(1)->m04.i;
    damage.mColor = RsColor_unk((1.0f / 255.0f) * ((c >> 16) & 0xFF), (1.0f / 255.0f) * ((c >> 8) & 0xFF),
                                (1.0f / 255.0f) * (c & 0xFF), (1.0f / 255.0f) * (c >> 24));
    damage.mAngle = arg->GetParam_unk(2)->m04.f;
    damage.mScale = arg->GetParam_unk(3)->m04.f;
    float rate = FadeRate_unk(arg, now, start, end);
    float wide = arg->GetParam_unk(4)->m04.f;
    float zoom = rate * (1.0f + wide);
    damage.mZoom = MIN(MAX(zoom - 1.0f, -1.0f), 0.05f);
    DamageEffectParam_unk result = damage;
    return result;
}

// inferred: per frame: 0 motion blur, 3 waits for the fade of the event, 4 damage effect, 7 fade of the
// screen to a color
int ActionCameraEffect::vf08(Action* arg) {
    EventManager_unk* manager = arg->fn_805381C8();
    int start;
    int end;
    int fadeIn;
    float now;
    fadeIn = arg->m18;
    now = manager->m198;
    const int& fadeOut = FadeOut_unk(arg);
    start = arg->m10;
    end = arg->m14;
    switch (arg->GetParam_unk(0)->m04.i) {
    case 0: {
        MotionBlurParam_unk& from = lbl_8087F540->m1DC0;
        MotionBlurParam_unk blur;
        blur.mEnabled = arg->GetParam_unk(1)->m04.i;
        float left = (float)(start + fadeIn) - now;
        float t;
        if (left > 0.0f) {
            t = 1.0f - left / fadeIn;
        } else {
            t = 1.0f;
        }
        blur.mScale = arg->GetParam_unk(2)->m04.f;
        float shift = arg->GetParam_unk(3)->m04.f;
        blur.mScale = from.mScale + t * (blur.mScale - from.mScale);
        blur.mShift = from.mShift + t * (shift - from.mShift);
        lbl_8087EFA8->m240 = blur;
        break;
    }
    case 3:
        if (arg->m38 == 0) {
            if (fadeIn == 0) {
                fadeIn = end - start;
            }
            if (lbl_8087F540->fn_8047F6B0(fadeIn) == 3) {
                arg->m38 = 1;
            }
        }
        break;
    case 4: {
        DamageEffectParam_unk damage;
        damage.mEnabled = 1;
        unsigned int c = arg->GetParam_unk(1)->m04.i;
        damage.mColor = RsColor_unk((1.0f / 255.0f) * ((c >> 16) & 0xFF), (1.0f / 255.0f) * ((c >> 8) & 0xFF),
                                    (1.0f / 255.0f) * (c & 0xFF), (1.0f / 255.0f) * (c >> 24));
        damage.mAngle = arg->GetParam_unk(2)->m04.f;
        damage.mScale = arg->GetParam_unk(3)->m04.f;
        float rate = FadeRate_unk(arg, now, start, end);
        float wide = arg->GetParam_unk(4)->m04.f;
        float zoom = rate * (1.0f + wide);
        damage.mZoom = MIN(MAX(zoom - 1.0f, -1.0f), 0.05f);
        lbl_8087EFA8->SetDamage_unk(damage);
        break;
    }
    case 7:
        if (fadeIn >= now - start) {
            break;
        }
        if (fadeOut >= end - now) {
            break;
        }
        if (arg->m38 == 0) {
            int color = arg->GetParam_unk(1)->m04.i;
            color |= 0xFF000000;
            lbl_8087F540->fn_8047F8A4(-1.0f);
            lbl_8087F540->fn_8047F850((end - fadeOut) - (start + fadeIn), color, color);
            arg->m38 = 1;
        }
        break;
    }
    return 0;
}

// inferred: declared in Event/Action.h and defined in each file that uses it (as in
// Event/ActionActorPosition.cpp: a new inline body in a shared header renumbers the @N labels)
inline int ActionParam_unk::GetIndex_unk() const {
    return m04.i;
}

// inferred: speeds of the focus change selected by parameter 5 (pairs of the same value)
static float sFocusSpeed_unk[5][2] = {
    {0.5f, 0.5f}, {1.0f, 1.0f}, {1.5f, 1.5f}, {0.1f, 0.1f}, {0.01f, 0.01f},
};

int ActionCameraFocus::vf0C(Action* arg, int phase) {
    if (phase == 0) {
        lbl_8087F540->fn_80481818();
        Section* section = arg->fn_805381A0();
        if (arg->GetParam_unk(0)->m04.i != 0) {
            float a = arg->GetParam_unk(1)->m04.f;
            float b = arg->GetParam_unk(2)->m04.f;
            float c = arg->GetParam_unk(3)->m04.f;
            float d = arg->GetParam_unk(4)->m04.f;
            int speed = arg->GetParam_unk(5)->GetIndex_unk();
            ActionParam_unk* mode = arg->GetParam_unk(6);
            float f = sFocusSpeed_unk[speed][0];
            float e = sFocusSpeed_unk[speed][1];
            GetCamera_unk(section)->fn_8011447C(a, b, c, d, e, f, arg->m18, mode->m04.i);
        } else {
            GetCamera_unk(section)->fn_80114468();
        }
    }
    return 0;
}

// inferred: DataList_unk::Find_unk (Event/Sequence.h), defined here as in Event/ActionActorPosition.cpp;
// inlined in ActionCameraMotion::vf0C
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
// inferred: camera animation of an entry (no null test of the entry, as in the original)
inline Xsca_unk* GetCameraAnim_unk(CameraData* anim) {
    return anim->m18 != 0 ? (Xsca_unk*)anim->m18->fn_804786F8() : 0;
}

int ActionCameraMotion::vf0C(Action* arg, int phase) {
    switch (phase) {
    case 0: {
        lbl_8087F540->fn_80481818();
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        int id = arg->GetParam_unk(0)->GetIndex_unk();
        float a = arg->GetParam_unk(1)->m04.f;
        float b = arg->GetParam_unk(2)->m04.f;
        float c = arg->GetParam_unk(3)->m04.f;
        int frame = arg->GetParam_unk(4)->m04.i;
        Xsca_unk* anim = GetCameraAnim_unk(manager->m124.Find_unk(id));
        EventCamera_unk* camera = GetCamera_unk(section);
        camera->m400 = anim;
        camera->m404 = a;
        camera->m40C = b;
        camera->m410 = c;
        camera->m408 = frame;
        camera->m41C = 0;
        float now = manager->m198;
        float t = arg->m18 + (arg->m10 - now);
        camera = GetCamera_unk(section);
        camera->m414 = t;
        camera->m418 = 0.0f;
        break;
    }
    case 2: {
        Section* section = arg->fn_805381A0();
        EventManager_unk* manager = arg->fn_805381C8();
        float now = manager->m198;
        float t = -(arg->m18 + ((arg->m14 - arg->m1C) - now));
        EventCamera_unk* camera = GetCamera_unk(section);
        camera->m414 = t;
        camera->m418 = 0.0f;
        break;
    }
    case 3:
    case 4: {
        EventCamera_unk* camera = GetCamera_unk(arg->fn_805381A0());
        camera->m400 = 0;
        camera->m404 = 1.0f;
        camera->m40C = 1.0f;
        camera->m410 = 1.0f;
        camera->m408 = 0.0f;
        camera->m41C = 0;
        break;
    }
    }
    return 0;
}

int ActionCameraInertia::vf0C(Action* arg, int phase) {
    switch (phase) {
    case 0: {
        lbl_8087F540->fn_80481818();
        Section* section = arg->fn_805381A0();
        float a = arg->GetParam_unk(0)->m04.f;
        float b = arg->GetParam_unk(1)->m04.f;
        GetCamera_unk(section)->fn_80112974(1, a, b);
        break;
    }
    case 3:
    case 4:
        GetCamera_unk(arg->fn_805381A0())->fn_80112974(0, 1.0f, 1.0f);
        break;
    }
    return 0;
}

int ActionCameraInertia::vf08(Action* arg) {
    return 0;
}

int ActionCameraMotion::vf08(Action* arg) {
    return 0;
}

int ActionCameraFocus::vf08(Action* arg) {
    return 0;
}

int ActionCameraShake::vf08(Action* arg) {
    return 0;
}

} // namespace Event
