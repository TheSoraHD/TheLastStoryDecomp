// Camera of the field (GameCamera, GameTask + 0x6C). Two stick modes (0x80384188, 0x80385B48) are still missing,
// so the unit is not linked.
#include "game/GameCamera.h"
#include "atn/ColliManager_unk.h"
#include "game/TownTask.h"
#include "atn/XsfCurveSet_unk.h"
#include "game/GameScene.h"
#include "game/CharaManager.h"
#include "game/GameConfig_unk.h"
#include "game/PlayerTask.h"
#include "atn/RenderSetting_unk.h"
#include "atn/RenderManager.h"
#include "atn/DrawHelper.h"
#include "macros.h"
#include "game/GameTask.h"
#include "game/MapTask.h"
#include "gmk/Lemon.h"
#include "chr/CharaEquip_unk.h"
#include "math/VecAssign_unk.h"
#include "game/SetConfig.h"
#include "game/CameraConfig_unk.h"
#include "game/HitInfo_unk.h"
#include "game/ChaseManager.h"
#include "game/Input_unk.h"
#include "chr/ControlBase.h"
#include "chr/ControlChant.h"
#include "game/TacView.h"
#include "game/BattleTask.h"
#include "atn/Csv.h"
#include "atn/GraphicsDevice.h"
#include "atn/Lerp_unk.h"
#include "game/SkillEffectManager.h"

extern "C" CharaManager<PlayerTask>* lbl_8087F8A0; // inferred: player manager
extern "C" GameConfig_unk* lbl_8087F0A8;
extern "C" atn::RenderConfig* lbl_8087EFA8;
extern "C" int sprintf(char* buf, const char* fmt, ...);
extern "C" GameTask* lbl_8087F430; // inferred: the field
struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98;     // inferred: collision manager

// .sdata of this unit (values of the original; the zeros need explicit_zero_data, approved 2026-11-19 for
// any unit, so that they stay in .sdata and not in .sbss)
#pragma push
#pragma explicit_zero_data on
extern "C" {
// inferred: limits of the side offset of the ledge camera without blend (fn_8038378C)
float lbl_8087DCF0 = 0.0f;
float lbl_8087DCF4 = 0.0f;
// inferred: height of the side camera during the control 11
float lbl_8087DCF8 = 50.0f;
// inferred: limits of the side offset of the ledge camera at the ends of the ledge
float lbl_8087DCFC = 0.0f;
float lbl_8087DD00 = 0.0f;
// inferred: ends of the blends of the special motions of fn_8038F52C
float lbl_8087DD04 = 0.0f;
float lbl_8087DD08 = 0.0f;
float lbl_8087DD0C = -6.0f;
float lbl_8087DD10 = -6.0f;
float lbl_8087DD14 = 0.4f;
float lbl_8087DD18 = 1.0f;
float lbl_8087DD1C = 0.8f;
float lbl_8087DD20 = 0.4f;
float lbl_8087DD24 = 0.0f;
float lbl_8087DD28 = 1.0f;
float lbl_8087DD2C = 0.8f;
float lbl_8087DD30 = 0.6f;
float lbl_8087DD34 = 1.0f;
}
#pragma pop
class TownTask;
extern "C" TownTask* lbl_8087FA20; // inferred: town task (game/TownTask.h)

extern "C" double sin(double x);
extern "C" double cos(double x);
extern "C" double tan(double x);
extern "C" double atan(double x);
extern "C" double sqrt(double x);

// inferred: rotation matrix z, then y, then x (weak copy; as in game/Em309Ghoul.cpp)
extern "C" inline atn::Matrix3x4 fn_800109E0(const atn::Vector3& rot) {
    atn::Matrix3x4 m;
    m.SetIdentity();
    if (0.0f != rot.z) {
        Mtx t;
        Mtx r;
        PSMTXRotRad(r, 'z', rot.z);
        PSMTXConcat(m.m, r, t);
        __MtxCopy(m.m, t);
    }
    if (0.0f != rot.y) {
        Mtx t;
        Mtx r;
        PSMTXRotRad(r, 'y', rot.y);
        PSMTXConcat(m.m, r, t);
        __MtxCopy(m.m, t);
    }
    if (0.0f != rot.x) {
        Mtx t;
        Mtx r;
        PSMTXRotRad(r, 'x', rot.x);
        PSMTXConcat(m.m, r, t);
        __MtxCopy(m.m, t);
    }
    return m;
}

// inferred: rotation matrix of a pitch and a yaw (name invented; the rotation vector is its temporary, so it goes
// below the matrices of fn_800109E0 on the stack, as in the original)
static inline atn::Matrix3x4 RotXY_unk(float x, float y) {
    return fn_800109E0(atn::Vector3(x, y, 0.0f));
}

static inline atn::Vector3 Negate_unk(const atn::Vector3& v) {
    return atn::Vector3(-v.x, -v.y, -v.z);
}

// inferred: cross product a x b (name invented)
static inline atn::Vector3 Cross_unk(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 r;
    PSVECCrossProduct(&a, &b, &r);
    return r;
}

// inferred: constructors of the parts of the camera (inline; defined here, their only user)
inline GameCameraTimer_unk::GameCameraTimer_unk() : mActive(0) {}
inline GameCameraModeParam_unk::GameCameraModeParam_unk() : mMode(0) {}
inline CameraShake_unk::CameraShake_unk() : mFrame(0), mLength(0), mWidth(0.0f), mHeight(0.0f) {}
// inferred: zero offsets of the render camera (declared in game/GameCamera.h)
inline GameCameraOffset_unk::GameCameraOffset_unk() : mPos(0.0f, 0.0f, 0.0f), mTarget(0.0f, 0.0f, 0.0f), mFovy(0.0f) {}

extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0; // inferred: graphics device

// inferred: builds the three cameras and the parameters, then resets the camera (fn_8037DD00) and registers its
// debug menu
GameCamera::GameCamera()
    : m7F0(0), m7F4(0), m7FC(0), m804(0), m808(0), m834(0), m838(0), m83C(0), m840(0.0f, 0.0f, 0.0f),
      m84C(0.0f, 0.0f, 0.0f), m858(0), m880(0), m884(0.0f, 0.0f, 0.0f), m890(0.0f, 0.0f, 0.0f), m89C(0),
      m8A0(3.1415927f), m8A4(0.0f, 0.0f, 0.0f), m8B0(0.0f, 0.0f, 0.0f), m8BC(0.0f, 0.0f, 0.0f), m8C8(0.0f), m8CC(0),
      m8D0(-1), m8D4(0), m8D8(0.03f), m8DC(16.0f), m8E0(1), m8E4(0), m8E8(0), m8EC(0), m8F0(0), m8F4(0), m8F8(0.0f),
      m8FC(1.0f), mTarget(),
      mOffset(), m958(0.0f), m95C(1.0f), m96C(0.0f), m970(0.0f),
      m974(0.0f), m984(0), m988(0.0f), m9EC(0.25f), m9F0(10), m9F4(1), mA04(0.6981317f), mA08(15), mA0C(0.0f),
      mA10(0.0f), mA14(0.0f), mA18(0.0f), mA1C(0.0f), mC14(-1.0f), mC1C(0.0f), mC20(0), mC84(0), mCA0(0.0f, 0.0f),
      mCA8(1.0f) {
    mCamera.mAspect = lbl_8087EEE0->fn_80076FF8();
    m800 = m7FC;
    memset(&m4FC, 0, 0x20);
    fn_8037DD00();
    fn_8037E9E0();
    mC54.mStart = 400.0f;
    mC54.mEnd = 500.0f;
    mC54.mNearStart = 30.0f;
    mC54.mNearEnd = 10.0f;
    for (int i = 0; i < 3; i++) {
        mC88[i].x = mC88[i].y = 0.0f;
    }
    for (int i = 0; i < 8; i++) {
        m98C[i].x = m98C[i].y = m98C[i].z = 0.0f;
    }
}

// inferred: the camera at 0x00 is a member (destroyed with -1)
GameCamera::~GameCamera() {}

extern "C" float fn_800DC288(const char* s); // inferred: string to float
// inferred: angle of the csv in radians (a normal function that fn_8037E12C inlines: its constant goes before the ones of
// fn_8037DD00, .sdata2 0x80885920); name invented
float CsvAngle_unk(const char* s) { return 0.017453292f * fn_800DC288(s); }
// inferred: default parameters of the camera modes (also called by the constructor): the box camera (m738) and the
// event camera (m774) are copies of m51C, m6FC a copy of m6C0 (their m34 is copied, not set)
void GameCamera::fn_8037DD00() {
    m51C.m00 = 32.0f;
    m51C.m04 = 1.134464f;
    m51C.m08 = 0.08726646f;
    m51C.m0C = 5.0f;
    m51C.m10 = 16.0f;
    m51C.m14 = 0.0f;
    m51C.m18 = 0.0f;
    m51C.m1C = 0.4f;
    m51C.m20 = 0.3f;
    m51C.m24 = 0.1f;
    m51C.m28 = 0.3f;
    m51C.m2C = 0.03f;
    m51C.m30 = 0.04f;
    m51C.m38 = 1;
    m558.m00 = 50.0f;
    m558.m04 = 1.0471976f;
    m558.m08 = 0.0f;
    m558.m0C = 0.0f;
    m558.m10 = 15.0f;
    m558.m14 = 0.0f;
    m558.m18 = 0.0f;
    m558.m1C = 0.05f;
    m558.m20 = 0.0f;
    m558.m24 = 0.1f;
    m558.m28 = 0.0f;
    m558.m2C = 0.0f;
    m558.m30 = 0.0f;
    m558.m38 = 0;
    m594.m00 = 15.0f;
    m594.m04 = 0.7853982f;
    m594.m08 = 0.0f;
    m594.m0C = 5.0f;
    m594.m10 = 15.0f;
    m594.m14 = 0.0f;
    m594.m18 = 5.0f;
    m594.m1C = 0.4f;
    m594.m20 = 0.3f;
    m594.m24 = 0.1f;
    m594.m28 = 0.3f;
    m594.m2C = 0.01f;
    m594.m30 = 0.0f;
    m594.m38 = 1;
    m5D0.m00 = 50.0f;
    m5D0.m04 = 0.7853982f;
    m5D0.m08 = 0.0f;
    m5D0.m0C = 4.0f;
    m5D0.m10 = 6.5f;
    m5D0.m14 = -6.0f;
    m5D0.m18 = 0.0f;
    m5D0.m1C = 0.05f;
    m5D0.m20 = 0.0f;
    m5D0.m24 = 0.1f;
    m5D0.m28 = 0.0f;
    m5D0.m2C = 0.01f;
    m5D0.m30 = 0.0f;
    m5D0.m38 = 1;
    m60C.m00 = 50.0f;
    m60C.m04 = 0.7853982f;
    m60C.m08 = 0.0f;
    m60C.m0C = 4.0f;
    m60C.m10 = 18.0f;
    m60C.m14 = -10.0f;
    m60C.m18 = 7.0f;
    m60C.m1C = 0.05f;
    m60C.m20 = 0.0f;
    m60C.m24 = 0.1f;
    m60C.m28 = 0.0f;
    m60C.m2C = 0.01f;
    m60C.m30 = 0.0f;
    m60C.m38 = 1;
    m648.m00 = 20.0f;
    m648.m04 = 0.87266463f;
    m648.m08 = 0.0f;
    m648.m0C = 8.0f;
    m648.m10 = 60.0f;
    m648.m14 = -15.0f;
    m648.m18 = 40.0f;
    m648.m1C = 0.1f;
    m648.m20 = 0.0f;
    m648.m24 = 0.0f;
    m648.m28 = 0.0f;
    m648.m2C = 0.01f;
    m648.m30 = 0.0f;
    m648.m38 = 1;
    m684.m00 = 120.0f;
    m684.m04 = 1.0471976f;
    m684.m08 = 1.2217305f;
    m684.m0C = 0.0f;
    m684.m10 = 0.0f;
    m684.m14 = 0.0f;
    m684.m18 = 0.0f;
    m684.m1C = 0.4f;
    m684.m20 = 0.3f;
    m684.m24 = 0.1f;
    m684.m28 = 0.3f;
    m684.m2C = 0.01f;
    m684.m30 = 0.0f;
    m684.m38 = 0;
    m7B0.m0C = 0.0f;
    m7B0.m10 = 30.0f;
    m7B0.m14 = 20.0f;
    m7B0.m04 = 1.134464f;
    m6C0.m00 = 38.0f;
    m6C0.m04 = 1.134464f;
    m6C0.m08 = 0.34906584f;
    m6C0.m0C = 5.0f;
    m6C0.m10 = 16.0f;
    m6C0.m14 = 0.0f;
    m6C0.m18 = 0.0f;
    m6C0.m1C = 0.4f;
    m6C0.m20 = 0.3f;
    m6C0.m24 = 0.1f;
    m6C0.m28 = 0.3f;
    m6C0.m2C = 0.03f;
    m6C0.m30 = 0.04f;
    m6C0.m38 = 1;
    m6FC = m6C0;
    m6FC.m0C = 0.0f;
    m6FC.m2C = 0.1f;
    m738 = m51C;
    m738.m0C = 0.0f;
    m738.m10 = 30.0f;
    m738.m14 = 0.0f;
    m738.m18 = 16.0f;
    m774 = m51C;
    m774.m28 = 0.0f;
    m8F4 = 0;
    m8FC = 1.0f;
    m8F8 = 0.0f;
    m424.mActive = 0;
}

extern "C" int atoi(const char* s);
extern "C" int strcmp(const char* a, const char* b);
extern "C" float fn_800DC288(const char* s); // inferred: string to float

// inferred: reads the camera csv of the map (lines "camera, gun|sword, mode, 13 parameters" Length..AutoLockOnSpeed,
// then LockOnLength, LockOnReleaseLength, LockOnTheta): m34 (OffsetRotY) is not in the csv and keeps its 0.0f
// (0x8037E418); the lines of `camera`
// set the parameters of their mode (fn_8038EF94; the default mode also reads the two lock-on lengths of the player,
// 60 added); "fixRotY" blends into the fixed camera over 30 frames (none on the first map load), otherwise over
// `frames` frames from the parameters of the hips mode
void GameCamera::fn_8037E12C(void* data, int size, int camera, int frames) {
    GameCameraParam_unk base;
    base = m51C;
    atn::Csv csv((const char*)data, size);
    while (csv.fn_8005BBF8()) {
        if (camera != atoi(csv.fn_8005B9CC())) {
            continue;
        }
        const char* s = csv.fn_8005B9CC();
        int weapon = -1;
        int mode = -1;
        if (strcmp(s, "gun") == 0) {
            weapon = -1;
        } else if (strcmp(s, "sword") == 0) {
            weapon = 1;
        }
        if (weapon < 0) {
            continue;
        }
        s = csv.fn_8005B9CC();
        if (strcmp(s, "default") == 0) {
            mode = 0;
        } else if (strcmp(s, "hide") == 0) {
            mode = 2;
        } else if (strcmp(s, "shoot") == 0) {
            mode = 3;
        } else if (strcmp(s, "crouch") == 0) {
            mode = 4;
        } else if (strcmp(s, "control") == 0) {
            mode = 1;
        } else if (strcmp(s, "chant") == 0) {
            mode = 5;
        } else if (strcmp(s, "birdView") == 0) {
            mode = 6;
        } else if (strcmp(s, "chase") == 0) {
            mode = 8;
        } else if (strcmp(s, "chaseRear") == 0) {
            mode = 9;
        } else if (strcmp(s, "fix") == 0) {
            mode = 10;
        } else if (strcmp(s, "fixRotY") == 0) {
            mode = 11;
        }
        if (mode < 0) {
            continue;
        }
        GameCameraParam_unk param;
        param.m00 = fn_800DC288(csv.fn_8005B9CC());
        param.m04 = CsvAngle_unk(csv.fn_8005B9CC());
        param.m08 = CsvAngle_unk(csv.fn_8005B9CC());
        param.m0C = fn_800DC288(csv.fn_8005B9CC());
        param.m10 = fn_800DC288(csv.fn_8005B9CC());
        param.m14 = fn_800DC288(csv.fn_8005B9CC());
        param.m18 = fn_800DC288(csv.fn_8005B9CC());
        param.m1C = fn_800DC288(csv.fn_8005B9CC());
        param.m20 = fn_800DC288(csv.fn_8005B9CC());
        param.m24 = fn_800DC288(csv.fn_8005B9CC());
        param.m28 = fn_800DC288(csv.fn_8005B9CC());
        param.m2C = fn_800DC288(csv.fn_8005B9CC());
        param.m30 = fn_800DC288(csv.fn_8005B9CC());
        param.m38 = mode != 6;
        fn_8038EF94(&param, mode);
        if (mode == 0) {
            PlayerConfig_unk player = lbl_8087F0A8->mPlayer;
            player.mLockOnLen = 60.0f + fn_800DC288(csv.fn_8005B9CC());
            player.mLockOnReleaseLen = 60.0f + fn_800DC288(csv.fn_8005B9CC());
            lbl_8087F0A8->mPlayer = player;
        }
        if (mode == 11) {
            frames = 30;
            if (lbl_8087F430 != 0 && lbl_8087F430->m54EC == 0) {
                frames = 0;
            }
            m424.mActive = 0;
        }
        if (m7FC != mode) {
            m424.mActive = 0;
        }
    }
    if (frames > 0 && m424.mActive != 1 && m424.mActive != 4) {
        m424.mActive = 1;
        m430 = base;
        m424.mStep = 1.0f / (float)frames;
        m424.mTime = 1.0f;
    }
}

// inferred: starts the parameters of a camera mode (blend weight 1, decreased by the speed)
void GameCameraModeParam_unk::fn_8037E89C(int mode, const GameCameraParam_unk& param, float step) {
    if (mMode != mode && mMode != 4) {
        mMode = mode;
        mParam = param;
        mStep = step;
        mWeight = 1.0f;
    }
}

// inferred: function without calls that the linker removed: the weak copy of the copy constructor (0x8037E964) goes after
// fn_8037E89C, which does not use it (name invented)
GameCameraParam_unk GetModeParam_unk(const GameCameraModeParam_unk& mode) {
    return mode.mParam;
}

// inferred: debug menu items (atn debug menu, as in gmk/SwingObject.cpp and gmk/Ocean.cpp)

// inferred: debug menu of the camera: the parameters of every mode and the global settings
void GameCamera::fn_8037E9E0() {
    atn::MindowsFolder* group = m7EC.Load("GameCamera");
    fn_8037ECF0("Default", group, &m51C);
    fn_8037ECF0("Hide", group, &m594);
    fn_8037ECF0("Shoot", group, &m5D0);
    fn_8037ECF0("Crouch", group, &m60C);
    fn_8037ECF0("Control", group, &m558);
    fn_8037ECF0("Chant", group, &m648);
    fn_8037ECF0("BirdView", group, &m684);
    fn_8037ECF0("WallUp", group, &m7B0);
    fn_8037ECF0("Chase", group, &m6C0);
    fn_8037ECF0("ChaseRear", group, &m6FC);
    fn_8037ECF0("Fix", group, &m738);
    fn_8037ECF0("FixRotY", group, &m774);
    group->fn_80087994("DrawDebugInfo", &m7F0, 0, 0);
    group->fn_80087858("PadDisableAngle", &mA04, 0.0f, 180.0f, 1.0f, 0, 0);
    group->fn_800874C8("PadDisableFrame", &mA08, 0, 300, 1, 0, 0);
    group->fn_8008771C("BirdViewLockOnSpeed", &m8D8, 0.0f, 100.0f, 0.01f, 0, 0);
    group->fn_8008771C("BirdViewLockOnLength", &m8DC, 0.0f, 100.0f, 0.01f, 0, 0);
    group->fn_800874C8("CollisionMode", &m9F4, 0, 2, 1, 0, 0);
    group->fn_800874C8("InterpFrame", &m9F0, 1, 999, 1, 0, 0);
    group->fn_8008771C("InterpSpeed", &m9EC, 0.0f, 1.0f, 0.001f, 0, 0);
    atn::MindowsFolder* fix = group->fn_8008937C("FixProgram");
    fix->fn_80087E9C("Position", &m4FC, -10000.0f, 10000.0f, 1.0f, 0, 0);
    fix->fn_80087E9C("Target", &m508, -10000.0f, 10000.0f, 1.0f, 0, 0);
    fix->fn_80087858("AngleOfView", &m514, -10000.0f, 10000.0f, 1.0f, 0, 0);
    fix->fn_80087994("PlayerOffset", &m518, 0, 0);
}

// inferred: debug menu of the parameters of a camera mode
void GameCamera::fn_8037ECF0(const char* name, atn::MindowsFolder* menu, GameCameraParam_unk* param) {
    atn::MindowsFolder* group = menu->fn_8008937C(name);
    group->fn_8008771C("Length", &param->m00, 1.0f, 10000.0f, 5.0f, 0, 0);
    group->fn_80087858("AngleOfView", &param->m04, 0.0f, 90.0f, 5.0f, 0, 0);
    group->fn_80087858("Pitch", &param->m08, -90.0f, 90.0f, 5.0f, 0, 0);
    group->fn_8008771C("OffsetX", &param->m0C, -1000.0f, 1000.0f, 1.0f, 0, 0);
    group->fn_8008771C("OffsetY", &param->m10, -1000.0f, 1000.0f, 1.0f, 0, 0);
    group->fn_8008771C("OffsetZ", &param->m14, -1000.0f, 1000.0f, 1.0f, 0, 0);
    group->fn_8008771C("CrouchOffset", &param->m18, -1000.0f, 1000.0f, 1.0f, 0, 0);
    group->fn_8008771C("MoveSpeed", &param->m1C, 0.0f, 1.0f, 0.01f, 0, 0);
    group->fn_8008771C("PitchSpeed", &param->m20, 0.0f, 1.0f, 0.01f, 0, 0);
    group->fn_8008771C("ZoomSpeed", &param->m24, 0.0f, 1.0f, 0.01f, 0, 0);
    group->fn_8008771C("RollSpeed", &param->m28, 0.0f, 1.0f, 0.01f, 0, 0);
    group->fn_8008771C("AutoRollSpeed", &param->m2C, 0.0f, 1.0f, 0.001f, 0, 0);
    group->fn_8008771C("AutoLockOnSpeed", &param->m30, 0.0f, 1.0f, 0.01f, 0, 0);
    group->fn_80087858("OffsetRotY", &param->m34, -180.0f, 180.0f, 1.0f, 0, 0);
}

void GameCamera::fn_8037EF30(int a, int b, float f) {
    fn_8037EF48(lbl_8087F8A0->mHead, a, b, f);
}

// inferred: math helpers (weak copies 0x8037F640 and 0x8037F664, after their first user)
extern "C" inline float fn_8037F640(float x) {
    return cos(x);
}
extern "C" inline float fn_8037F664(float x) {
    return sin(x);
}
// inferred: camera behind the character (or looking from it to its target mFC4/mFC0) at the parameters m51C;
// with `place` the camera is put there at once (out of the walls), with `reset` the turn speeds mA0C are cleared;
// `speed` < 0 takes SetConfig::mTurnSpeed
void GameCamera::fn_8037EF48(CharaTask* chara, int place, int reset, float speed) {
    if (m7FC != 0 && m7FC != 8) {
        return;
    }
    m7F4 = 1;
    mCA8 = speed;
    if (mCA8 < 0.0f) {
        mCA8 = SetConfig::sInstance->mCamera.mTurnSpeed;
    }
    m7F8 = chara->mRot.y;
    if (chara->mFlag31 || chara->mMotion.mTracks[0].m00 == 0x55) {
        m7F8 += 3.1415927f;
    }
    CharaTask* other = chara->mFC4 != 0 ? chara->mFC4 : chara->mFC0;
    if (other != 0) {
        atn::Vector3 dir = other->mPos - chara->mPos;
        if (PSVECSquareMag(&dir) > 1.0e-5f) {
            PSVECNormalize(&dir, &dir);
            dir.fn_80139F60();
            m7F8 = dir.y;
        }
    }
    m7F8 = atn::WrapAngle_unk(m7F8);
    if (reset) {
        mA0C = 0.0f;
        mA10 = 0.0f;
        mA14 = 0.0f;
    }
    if (lbl_8087F0A8->mPlayer.mAlwaysBirdview != 0 && !reset) {
        m7F4 = 0;
    }
    if (place) {
        atn::Vector3 pos = mCamera.mPos;
        atn::Vector3 target = mCamera.mTarget;
        target = chara->mPos;
        target.y += m51C.m10;
        m868 = target;
        target.x += m51C.m0C * fn_8037F640(3.1415927f + chara->mRot.y);
        target.z += -m51C.m0C * fn_8037F664(3.1415927f + chara->mRot.y);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 1.0f;
        atn::Matrix3x4 m = RotXY_unk(-m51C.m08, 3.1415927f + chara->mRot.y);
        PSMTXMultVec(m.m, &pos, &pos);
        pos *= m51C.m00;
        pos += target;
        atn::ColliResult_unk result;
        if (lbl_8087EE98->fn_8004ED34(&result, &target, &pos, 0x80000008, 0, 0)) {
            const atn::Vector3& hit = result.m10;
            pos = hit;
        }
        mCamera.SetPosition(pos);
        mCamera.SetTarget_unk(target);
        mCamera.fn_8037F688(m51C.m04);
        mCamera.fn_8004B378();
        fn_80392964(1, 1, 1, 1);
        lbl_8087F0A8->mInput.fn_80124BE4();
    }
    m880 = 0;
}

void GameCamera::fn_8037F690(const atn::Vector3* pos) {
    m840 = *pos;
    m838 = 1;
    m83C = 0;
    m84C = mCamera.mTarget;
    m85C = mCamera.mFovy;
    m860 = 0;
}

void GameCamera::fn_8037F6D8(const atn::Vector3* pos) {
    m840 = *pos;
    m858 = 1;
    m838 = 1;
    m83C = 0;
    m84C = mCamera.mTarget;
    m85C = mCamera.mFovy;
    m860 = 0;
}

void GameCamera::fn_8037F724(const atn::Vector3* pos) {
    m840 = *pos;
    m860 = 0;
}

// inferred: member function of a camera mode
typedef void (GameCamera::*GameCameraMode_unk)(const CharaTask* chara);

// inferred: first frame of a mode (the mode changed) (21 modes; name invented)
static const GameCameraMode_unk sModeStart_unk[21] = {
    &GameCamera::fn_80389A00, &GameCamera::fn_8038A200, &GameCamera::fn_8038A5F0,
    &GameCamera::fn_8038B148, &GameCamera::fn_8038B650, &GameCamera::fn_8038BD78,
    &GameCamera::fn_8038C070, &GameCamera::fn_8038C5B0, &GameCamera::fn_8038A1D8,
    &GameCamera::fn_8038A1B8, &GameCamera::fn_8038C928, &GameCamera::fn_8038CD94,
    &GameCamera::fn_8038D1C0, &GameCamera::fn_8038D4D4, &GameCamera::fn_8038D854,
    &GameCamera::fn_8038DBE4, &GameCamera::fn_80389A00, &GameCamera::fn_80389A00,
    &GameCamera::fn_8038DDE0, &GameCamera::fn_8038DDE0, &GameCamera::fn_8038DF5C,
};

// inferred: update of a mode (21 modes; name invented)
static const GameCameraMode_unk sModeUpdate_unk[21] = {
    &GameCamera::fn_8037F9AC, &GameCamera::fn_803830A8, &GameCamera::fn_8038378C,
    &GameCamera::fn_80384188, &GameCamera::fn_80385B48, &GameCamera::fn_80387548,
    &GameCamera::fn_80387910, &GameCamera::fn_803884B8, &GameCamera::fn_8037F9AC,
    &GameCamera::fn_80382A1C, &GameCamera::fn_80388A88, &GameCamera::fn_80388C44,
    &GameCamera::fn_80389060, &GameCamera::fn_80389210, &GameCamera::fn_803893A0,
    &GameCamera::fn_8038952C, &GameCamera::fn_8037F9AC, &GameCamera::fn_8037F9AC,
    &GameCamera::fn_80389678, &GameCamera::fn_80389678, &GameCamera::fn_803897EC,
};

void GameCamera::fn_8037F744() {
    PlayerTask* leader = lbl_8087F8A0->mHead;
    mCamera.mNear = lbl_8087EFA8->m1C0;
    mCamera.mFar = lbl_8087EFA8->m1C4;
    if (m800 != m7FC) {
        (this->*sModeStart_unk[m7FC])(leader);
    } else {
        (this->*sModeUpdate_unk[m7FC])(leader);
    }
    if (mShake.mFrame < mShake.mLength) {
        mShake.mFrame++;
    }
    if (mTarget.m00 != 0) {
        mTarget.m04 = mTarget.m04 + 1 < mTarget.m08 ? mTarget.m04 + 1 : mTarget.m08;
    } else {
        int n = mTarget.m04 - 2;
        mTarget.m04 = n > 0 ? n : 0;
    }
}

// inferred: blend of the camera parameters from a to b (m38 is taken from a)
void GameCameraParam_unk::fn_8037F830(const GameCameraParam_unk& a, const GameCameraParam_unk& b, float t) {
    float v00 = t * (b.m00 - a.m00) + a.m00;
    float v04 = t * (b.m04 - a.m04) + a.m04;
    float v08 = t * (b.m08 - a.m08) + a.m08;
    float v0C = t * (b.m0C - a.m0C) + a.m0C;
    float v10 = t * (b.m10 - a.m10) + a.m10;
    float v14 = t * (b.m14 - a.m14) + a.m14;
    float v18 = t * (b.m18 - a.m18) + a.m18;
    float v1C = t * (b.m1C - a.m1C) + a.m1C;
    float v20 = t * (b.m20 - a.m20) + a.m20;
    float v24 = t * (b.m24 - a.m24) + a.m24;
    float v28 = t * (b.m28 - a.m28) + a.m28;
    float v2C = t * (b.m2C - a.m2C) + a.m2C;
    float v30 = t * (b.m30 - a.m30) + a.m30;
    float v34 = t * (b.m34 - a.m34) + a.m34;
    m00 = v00;
    m04 = v04;
    m08 = v08;
    m0C = v0C;
    m10 = v10;
    m14 = v14;
    m18 = v18;
    m1C = v1C;
    m20 = v20;
    m24 = v24;
    m28 = v28;
    m2C = v2C;
    m30 = v30;
    m38 = a.m38;
    m34 = v34;
}

extern "C" void PSMTXRotAxisRad(Mtx m, const atn::Vector3* axis, float rad);
struct Pad_unk;
extern "C" Pad_unk* lbl_8087EF70; // inferred: pad
extern "C" float fn_800A56A8(void* pad, int port, int axis, int arg); // inferred: stick axis (as in Em306GurgBeast)

// inferred: interpolation (b - a) * t + a (as in RedMp)
static inline atn::Vector3 LerpV_unk(const atn::Vector3& a, const atn::Vector3& b, float t) {
    return (b - a) * t + a;
}

extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);
// inferred: math helpers (weak copies; as in game/Em309Ghoul.cpp, game/BattleTask.cpp, gmk/Cannonball.cpp)
extern "C" inline float fn_80011220(float x) {
    return __fabs(x);
}
extern "C" inline float fn_801C3910(const atn::Vector3& v) {
    return sqrt(v.x * v.x + v.z * v.z);
}
extern "C" inline float fn_801A03E8(const atn::Vector3& a, const atn::Vector3& b) {
    return PSVECDotProduct(&a, &b);
}
extern "C" inline float fn_800F8524(const float& a, const float& b, float t) {
    return t * (b - a) + a;
}
extern "C" inline void fn_8032EC94(int* p) {
    *p = 0;
}
// inferred: camera accessors (weak copies; C names: the method names are unknown)

// inferred: sweep test of a sphere (here the camera eye) against the collision world
extern "C" inline TownTask* fn_803830A0() {
    return lbl_8087FA20;
}
// inferred: up vector of the camera (weak copy 0x80382A08)
inline void atn::Camera::SetUpVector(const atn::Vector3& v) {
    mUp = v;
}
// inferred: collision world (weak copy; as in gmk/Cannonball.cpp)
inline ColliManager_unk* fn_801404F8() {
    return lbl_8087EE98;
}

extern "C" double asin(double x);
extern "C" int fn_800A58D0(void* pad, int port);             // inferred: classic controller connected
extern "C" int fn_800A55D4(void* pad, int port, int button); // inferred: button held
namespace MP {
struct Manager2; // MP/Manager2.h
}
extern "C" MP::Manager2* lbl_8087F610; // inferred: multiplayer session (only tested against 0 here)
extern "C" atn::Vector3 lbl_807C7030;   // inferred: zero vector

// inferred: the stick s left the direction of one of the last three frames (name invented)
static inline bool StickTurned_unk(const atn::Vector2_unk& s, const atn::Vector2_unk* last) {
    int turned = 0;
    for (int i = 0; i < 3; i++) {
        if (s.x * last[i].x + s.y * last[i].y > 0.0f) {
            turned = 0;
        } else {
            turned = 1;
            break;
        }
    }
    return turned != 0;
}

// inferred: default camera behind the leader (mode 0, also 8, 16 and 17; parameters m51C, m6C0 in mode 8, blended
// with m430 while the event timer m424 runs and with the parameters of m46C). The target is m10 above the head of
// the character; the eye turns towards the character it looks at (mFC4/mFC0 or m834), back behind it after
// fn_8037EF48 (m7F4, yaw m7F8), behind it while mFlag5/mFlag4, or else slowly behind it with its speed (auto
// roll); the right stick (or the buttons 2/3) turns the eye (mA14) and the pitch (mA10 -> mA0C). The eye is then
// pulled out of the walls (CollisionMode m9F4: 1 = eight sweeps from the target, 2 = the same smoothed over the
// last eight eyes m98C with a cubic B-spline) and the target moved m0C to the side
// inferred: accessors and small helpers of fn_8037F9AC (the scheduling windows and the slots of the temporaries only fall
// where the original has them with these levels); names invented
static inline atn::Matrix3x4 TurnY_unk(float a) {
    atn::Matrix3x4 m;
    PSMTXRotRad(m.m, 'y', a);
    return m;
}
static inline void TurnBy_unk(atn::Vector3& v, const atn::Matrix3x4& m) {
    PSMTXMultVec(((atn::Matrix3x4&)m).m, &v, &v);
}


static inline float Length_unk(const atn::Vector2_unk& v) {
    return (float)sqrt(v.x * v.x + v.y * v.y);
}
static inline void Normalize_unk(atn::Vector2_unk& v) {
    float inv = 1.0f / Length_unk(v);
    v.x *= inv;
    v.y *= inv;
}

static inline bool HasFlag_unk(const int& f, int m) {
    return ((unsigned int)f & m) == (unsigned int)m;
}

static inline const atn::Vector3& LastTarget_unk(const GameCamera* c) {
    return c->m868;
}

static inline float MoveSpeed_unk(const CharaTask* c) {
    return c->m570;
}
// inferred: a += v * k (order of the operands of the fmadds; name invented)
static inline void AddScaled_unk(float& a, float v, float k) {
    a += v * k;
}

static inline int Flag5_unk(const CharaTask* c) {
    return c->mFlag5;
}

// inferred: the original computes 1.0f - 1.0f at run time (fsubs f29, f0, f0): the parameter is written again inside the
// inline (name invented)
static inline float Inv_unk(float t) {
    t = 1.0f - t;
    return t;
}

// inferred: B-spline over the last positions of the camera, clamped at both ends (name and parameters invented; the
// original keeps the last index in a register, li r4, 7 and cmpw r5, r4 at 0x80381FC8/0x80381FF8)
static inline void Smooth_unk(atn::Vector3& out, const atn::Vector3* p, int n, int c, int k) {
    float w;
    float z;
    float u;
    float y;
    float x;
    float one;
    n--;
    int i = c;
    i -= k;
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    one = 1.0f;
    for (; i < 10; i++) {
        int idx = i;
        if (i < 0) {
            idx = 0;
        }
        if (i > n) {
            idx = n;
        }
        float t = one - (float)i;
        if (t < 0.0f) {
            t = -t;
        }
        if (t < one) {
            w = (4.0f + (t * (3.0f * t * t) - 6.0f * t * t)) / 6.0f;
        } else if (t < 2.0f) {
            u = t - 2.0f;
            w = (u * (-u * u)) / 6.0f;
        } else {
            w = 0.0f;
        }
        x = w * p[idx].x + x;
        y = w * p[idx].y + y;
        z = w * p[idx].z + z;
    }
    out.x = x;
    out.y = y;
    out.z = z;
}

void GameCamera::fn_8037F9AC(const CharaTask* chara) {
    CharaTask* c;
    if (lbl_8087F0A8->mPlayer.mAlwaysBirdview != 0) {
        fn_80387DE4(chara);
        return;
    }
    c = const_cast<CharaTask*>(chara);
    const GameCameraParam_unk* param = &m51C;
    if (m7FC == 8) {
        param = &m6C0;
    }
    if (m424.fn_803829C0()) {
        m424.fn_803829D4();
        m3E8.fn_8037F830(*param, m430, m424.mTime);
        param = &m3E8;
        if (m424.mTime < m424.mStep) {
            m424.mActive = 0;
        }
    }
    if (m46C.mMode != 0) {
        m46C.mWeight = m46C.mWeight - m46C.mStep;
        m46C.mWeight = 0.0f > m46C.mWeight ? 0.0f : m46C.mWeight;
        m3E8.fn_8037F830(m46C.mParam, *param, m46C.mWeight);
        param = &m3E8;
    }

    atn::Vector3 cur(mCamera.mPos);
    atn::Vector3 pos(mCamera.mPos);
    for (int i = 0; i < 8; i++) {
        if (m98C[i].x == 0.0f) {
            m98C[i] = cur;
        }
    }
    for (int i = 7; i > 0; i--) {
        m98C[i] = m98C[i - 1];
    }
    if (m880 > 0) {
        const atn::Vector3& last = m978;
        pos = last;
    }
    atn::Vector3 target(LastTarget_unk(this));
    atn::Vector3 base;
    atn::Vector3 dir = target - pos;
    float len0 = dir.Length_unk();
    float fovy = mCamera.mFovy;
    if (len0 > 0.0001f) {
        dir.Normalize_unk();
    } else {
        pos.z += 1.0f;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = -1.0f;
    }
    atn::Vector3 rot = Negate_unk(dir).ToRotation_unk();
    atn::Vector3 up(0.0f, 1.0f, 0.0f);
    float fov = param->m24 * (param->m04 - fovy) + fovy;
    const atn::Vector3& head = c->fn_80178088();
    atn::Vector3 charaRot(chara->mRot);
    target = head;
    target.y += param->m10;
    base = target;
    m868 = target;
    if (chara->mFlag31 || chara->mMotion.mTracks[0].m00 == 0x55) {
        charaRot.y += 3.1415927f;
    }
    if (m8EC != 0) {
        rot.y += 3.1415927f;
    }

    atn::Vector3 r(-(param->m08 + mA0C), rot.y, 0.0f);
    atn::Vector3 offset(0.0f, 0.0f, param->m00);
    TurnBy_unk(offset, fn_800109E0(r));
    atn::Vector3 eye;
    atn::VecAssign_unk(eye, offset + target);

    float sx = fn_800A56A8(lbl_8087EF70, 0, 0, 0);
    float sy = fn_800A56A8(lbl_8087EF70, 0, 1, 0);
    if (atn::Abs_unk(sx) > 0.2f || atn::Abs_unk(sy) > 0.2f) {
        if (++m984 >= 40) {
            m984 = 40;
        }
    } else if (--m984 <= 0) {
        m984 = 0;
    }

    CharaTask* other = chara->mFC4 != 0 ? chara->mFC4 : chara->mFC0;
    if (other != 0 || m834 != 0) {
        CharaTask* look = m834 != 0 ? m834 : other;
        atn::Vector3 d = look->mPos - chara->mPos;
        d.y = 0.0f;
        float len = d.Length_unk();
        if (len > 0.001f && (float)__fabs(0.5f * param->m0C / len) < 1.0f) {
            d.Normalize_unk();
            d.fn_80139F60();
            float a = 4.0f * (float)asin(0.5f * param->m0C / len);
            a = MIN(0.2617994f, MAX(-0.2617994f, a));
            d.y += a;
            float turn = -atn::WrapAngle_unk(r.y - atn::WrapAngle_unk(3.1415927f + d.y));
            atn::Vector3 e = pos - target;
            TurnBy_unk(e, TurnY_unk(-r.y));
            float speed = m7F4 != 0 ? param->m28 : param->m30;
            if (m834 != 0) {
                speed *= 1.5f;
            }
            float delay = SetConfig::sInstance->mCamera.mRotDelay / 10.0f;
            mCA0.y += 1.0f / delay;
            if (mCA0.y > 3.1415927f) {
                mCA0.y = 3.1415927f;
            }
            if ((float)__fabs(turn) > mCA0.y) {
                if (turn >= 0.0f) {
                    turn = mCA0.y;
                } else {
                    turn = -mCA0.y;
                }
            }
            m96C = turn * speed;
            m970 = 0.0f;
            r.y += m96C;
            TurnBy_unk(e, TurnY_unk(r.y));
            atn::VecAssign_unk(eye, e + target);
            if (m7F4 != 0 && (float)__fabs(turn) < 0.2f) {
                m7F4 = 0;
            }
        }
    } else if (m7F4 != 0) {
        float turn = -atn::WrapAngle_unk(r.y - atn::WrapAngle_unk(3.1415927f + m7F8));
        atn::Vector3 e = eye - target;
        TurnBy_unk(e, TurnY_unk(-r.y));
        mCA0.y += 1.0f / (SetConfig::sInstance->mCamera.mRotDelay / 10.0f);
        if (mCA0.y > 3.1415927f) {
            mCA0.y = 3.1415927f;
        }
        if ((float)__fabs(turn) > mCA0.y) {
            if (turn >= 0.0f) {
                turn = mCA0.y;
            } else {
                turn = -mCA0.y;
            }
        }
        m96C = mCA8 * (turn * param->m28);
        m970 = 0.0f;
        r.y += m96C;
        TurnBy_unk(e, TurnY_unk(r.y));
        atn::VecAssign_unk(eye, e + target);
        if (atn::Abs_unk(turn) < 0.05f) {
            m7F4 = 0;
            mCA0.y = 0.0f;
        }
    } else if (Flag5_unk(chara) || chara->mFlag4) {
        float turn = -atn::WrapAngle_unk(r.y - atn::WrapAngle_unk(3.1415927f + charaRot.y));
        atn::Vector3 e = eye - target;
        TurnBy_unk(e, TurnY_unk(-r.y));
        mCA0.y += 1.0f / (SetConfig::sInstance->mCamera.mRotDelay / 10.0f);
        if (mCA0.y > 3.1415927f) {
            mCA0.y = 3.1415927f;
        }
        if ((float)__fabs(turn) > mCA0.y) {
            if (turn >= 0.0f) {
                turn = mCA0.y;
            } else {
                turn = -mCA0.y;
            }
        }
        m96C = turn * param->m30;
        m970 = 0.0f;
        r.y = r.y + m96C + turn * param->m30;
        TurnBy_unk(e, TurnY_unk(r.y));
        atn::VecAssign_unk(eye, e + target);
    } else {
        float roll = 0.0375f;
        float unit = 0.017453292f;
        float accel = 0.1f;
        float speed = MoveSpeed_unk(c);
        m988 = 0.2f * (speed - m988) + m988;
        float t = m988 - 0.5f;
        t *= 1.6666666f;
        t = MAX(0.0f, MIN(1.0f, t));
        roll *= 0.5f * t + 0.65f;
        if (speed < 0.2f) {
            roll = 0.0f;
        }
        float turn = -atn::WrapAngle_unk(r.y - atn::WrapAngle_unk(3.1415927f + charaRot.y));
        float dead = Inv_unk(1.0f);
        float limit = 30.0f;
        if ((unsigned int)m984 <= 20) {
            roll *= 0.25f;
        }
        if (SetConfig::sInstance != 0) {
            roll *= SetConfig::sInstance->mCamera.mRollbackSpeed;
        }
        float x = fn_800A56A8(lbl_8087EF70, 0, 0, 0);
        if ((float)__fabs(x) <= 0.2f) {
            x = 0.0f;
        }
        float y = fn_800A56A8(lbl_8087EF70, 0, 1, 0);
        if ((float)__fabs(y) <= 0.2f) {
            y = 0.0f;
        }
        atn::Vector2_unk s(x, y);
        if (Length_unk(s) != 0.0f) {
            Normalize_unk(s);
        }
        if (!StickTurned_unk(s, mC88)) {
            mCA0.x += 1.0f / SetConfig::sInstance->mCamera.mRotDelay;
        } else {
            mCA0.x = 0.0f;
        }
        if (mCA0.x >= 1.0f) {
            mCA0.x = 1.0f;
        }
        roll *= mCA0.x;
        atn::Vector2_unk* q;
        const atn::Vector2_unk& from = s;
        atn::Vector2_unk* p = &mC88[2];
        for (int i = 1; i >= 0; i--) {
            q = &mC88[i];
            *p = *q;
            p = q;
        }
        *p = from;
        if (atn::Abs_unk(turn) < 0.017453292f * (limit * dead)) {
            turn = 0.0f;
        }
        if ((float)__fabs(turn) > 0.017453292f * (180.0f - limit)) {
            turn = 0.0f;
        }
        if ((float)__fabs(turn) > (float)__fabs(m974)) {
            m974 = 0.2f * (turn - m974) + m974;
        } else {
            m974 = 0.4f * (turn - m974) + m974;
        }
        roll *= m974;
        if (atn::Abs_unk(m96C) < atn::Abs_unk(roll)) {
            if (roll >= 0.0f) {
                m970 += accel;
                if (m970 > 1.0f) {
                    m970 = 1.0f;
                }
                m96C = m970 * unit + m96C;
                if (m96C > roll) {
                    m96C = roll;
                    m970 = 0.0f;
                }
            } else {
                m970 -= accel;
                if (m970 < -1.0f) {
                    m970 = -1.0f;
                }
                m96C = m970 * unit + m96C;
                if (m96C < roll) {
                    m96C = roll;
                    m970 = 0.0f;
                }
            }
        } else if (roll >= 0.0f) {
            m970 -= accel;
            if (m970 < -1.0f) {
                m970 = -1.0f;
            }
            m96C = m970 * unit + m96C;
            if (m96C < roll) {
                m96C = roll;
                m970 = 0.0f;
            }
        } else {
            m970 += accel;
            if (m970 > 1.0f) {
                m970 = 1.0f;
            }
            m96C = m970 * unit + m96C;
            if (m96C > roll) {
                m96C = roll;
                m970 = 0.0f;
            }
        }
        if (m96C > 0.07853982f) {
            m96C = 0.07853982f;
        }
        if (m96C < -0.07853982f) {
            m96C = -0.07853982f;
        }
        atn::Vector3 e = eye - target;
        TurnBy_unk(e, TurnY_unk(-r.y));
        r.y += m96C;
        TurnBy_unk(e, TurnY_unk(r.y));
        atn::VecAssign_unk(eye, e + target);
    }

    if (0.0f != param->m34) {
        atn::Vector3 e = eye - target;
        TurnBy_unk(e, TurnY_unk(-r.y));
        r.y += param->m34;
        TurnBy_unk(e, TurnY_unk(r.y));
        atn::VecAssign_unk(eye, e + target);
    }

    float rx = 0.0f;
    float ry = 0.0f;
    if (fn_800A58D0(lbl_8087EF70, 0)) {
        rx = fn_800A56A8(lbl_8087EF70, 0, 2, 0);
        ry = fn_800A56A8(lbl_8087EF70, 0, 3, 0);
    }
    if (lbl_8087F610 != 0 && ((CharaTask*)chara)->fn_80382A00() == 2 && c->fn_8015EB2C()) {
        rx += fn_800A56A8(lbl_8087EF70, 0, 0, 0);
        ry += fn_800A56A8(lbl_8087EF70, 0, 1, 0);
    }
    if (fn_800A55D4(lbl_8087EF70, 0, 2)) {
        rx -= 0.9f;
    } else if (fn_800A55D4(lbl_8087EF70, 0, 3)) {
        rx += 0.9f;
    }
    if (HasFlag_unk((const int&)SetConfig::sInstance->mCamera.m10, 2)) {
        rx *= -1.0f;
    }
    if (HasFlag_unk((const int&)SetConfig::sInstance->mCamera.m10, 1)) {
        ry *= -1.0f;
    }
    float ax = (float)__fabs(rx);
    if (ax > 0.2f) {
        float s = rx > 0.0f ? 1.0f : -1.0f;
        float v = s * ((ax - 0.2f) / 0.8f);
        AddScaled_unk(mA14, -v, 0.017453292f);
        mA14 = MAX(-0.08726646f, MIN(0.08726646f, mA14));
        mA14 *= atn::Abs_unk(v);
    } else {
        mA14 *= 0.7f;
        if ((float)__fabs(mA14) < 0.00017453292f) {
            mA14 = 0.0f;
        }
    }
    if (0.0f != mA14) {
        atn::Vector3 e = eye - target;
        TurnBy_unk(e, TurnY_unk(-r.y));
        r.y += mA14;
        TurnBy_unk(e, TurnY_unk(r.y));
        atn::VecAssign_unk(eye, e + target);
    }
    float ay = (float)__fabs(ry);
    if (ay > 0.2f) {
        float s = ry > 0.0f ? 1.0f : -1.0f;
        float v = s * ((ay - 0.2f) / 0.8f);
        AddScaled_unk(mA10, -v, 0.013962634f);
        mA10 = MAX(-0.06981317f, MIN(0.06981317f, mA10));
        mA10 *= atn::Abs_unk(v);
    } else {
        mA10 *= 0.6f;
        if ((float)__fabs(mA10) < 0.00017453292f) {
            mA10 = 0.0f;
        }
    }
    mA0C += mA10;
    float pitch = param->m08 + mA0C;
    pitch = MAX(-0.43633232f, MIN(0.7853982f, pitch));
    if (chara->mFlag3 || (chara->m54C & 0x200000) == 0x200000) {
        if (pitch < 0.08726646f) {
            pitch = MIN(0.08726646f, atn::DegToRad_unk(5.0f) + pitch);
        }
    }
    mA0C = pitch - param->m08;

    offset = target - eye;
    if (offset.Length_unk() > 0.00001f) {
        offset.Normalize_unk();
    } else {
        eye.z += 1.0f;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = -1.0f;
    }

    atn::ColliResult_unk result;
    if (m9F4 >= 1 && !chara->mFlag5) {
        atn::ColliResult_unk result2;
        if (lbl_8087EE98->fn_8004ED34(&result, &target, &eye, 0x80000008, 0, 0) && m8F0 == 0 &&
            !lbl_8087EE98->fn_8004ED34(&result2, &pos, &result.m10, 0x80000008, 0, 0)) {
            const atn::Vector3& to = result.m10;
            eye = to;
            atn::Vector3 d = target - eye;
            if (d.LengthSq_unk() > 0.01f) {
                eye += d.GetNormalize() * 0.1f;
            }
            offset = target - eye;
            offset.Length_unk();
            offset.Normalize_unk();
        }
    } else if (lbl_8087EE98->fn_8004ED34(&result, &target, &eye, 0x80000008, 0, 0) && m8F0 == 0) {
        const atn::Vector3& to = result.m10;
        eye = to;
        atn::Vector3 d = target - eye;
        if (d.LengthSq_unk() > 0.01f) {
            eye += d.GetNormalize() * 0.1f;
        }
    }

    atn::VecAssign_unk(offset, target - eye);
    r = Negate_unk(offset).ToRotation_unk();
    float dx = -(param->m08 + mA0C) - rot.x;
    dx *= param->m20;
    rot.x += dx;
    rot.y = r.y;
    rot.z = r.z;
    dir = atn::Vector3(0.0f, 0.0f, param->m00);
    TurnBy_unk(dir, fn_800109E0(rot));
    pos = dir + target;

    // inferred: control 75 of state 6 (m958/m95C/m960 set by that control)
    if (chara->m55C == 6 && chara->m560 == 0x4B) {
        atn::Vector3 v(m960);
        TurnBy_unk(v, TurnY_unk(atn::DegToRad_unk(150.0f) * m958));
        v += v * (0.5f * m958);
        v.y += -3.0f * m958;
        pos = target + v * m95C;
    }

    m978 = pos;
    if (m9F4 >= 1 && !chara->mFlag5) {
        float step = (base - pos).Length_unk() / 8.0f;
        atn::Vector3 p(base);
        atn::Vector3 move;
        int hits = 0;
        for (int i = 1; i <= 8; i++) {
            atn::Vector3 v = pos - p;
            if ((float)__fabs(v.LengthSq_unk()) < 1.1920929e-7f) {
                v.x = 0.0f;
                v.y = 0.0f;
                v.z = 0.1f;
            }
            atn::VecAssign_unk(move, v.GetNormalize() * step);
            if (lbl_8087EE98->fn_8004D388(&result, &p, &move, 0x80000008, 0, 0, 3.5f)) {
                hits++;
                p.x = result.m10.x;
                p.y = (p.y + result.m10.y) / 2.0f;
                p.z = result.m10.z;
            } else {
                p = result.m10;
            }
        }
        pos = p;
        if (m9F4 == 2) {
            m98C[0] = pos;
            Smooth_unk(pos, m98C, 8, 0, 2);
        } else if (hits > 0) {
            m880 = m9F0;
            if ((pos - cur).LengthSq_unk() > 0.00001f) {
                pos = LerpV_unk(cur, pos, m9EC);
            }
        } else if (m880 > 0) {
            m880--;
            if ((pos - cur).LengthSq_unk() > 0.00001f) {
                pos = LerpV_unk(cur, pos, 1.0f - (float)m880 / (float)m9F0);
            }
        }
        atn::VecAssign_unk(offset, target - pos);
        r = Negate_unk(offset).ToRotation_unk();
        rot.y = r.y;
        rot.z = r.z;
    } else if (lbl_8087EE98->fn_8004ED34(&result, &target, &pos, 0x80000008, 0, 0) && m8F0 == 0) {
        atn::Vector3 d = target - result.m10;
        if (d.LengthSq_unk() > 0.0001f) {
            pos = result.m10;
            pos += (target - pos).GetNormalize() * 0.1f;
            m880 = m9F0;
            if ((pos - cur).LengthSq_unk() > 0.00001f) {
                pos = LerpV_unk(cur, pos, m9EC);
            }
        }
        if (lbl_8087EE98->fn_8004D388(&result, &pos, &lbl_807C7030, 0x80000008, 0, 0, 3.0f)) {
            const atn::Vector3& to = result.m10;
            pos = to;
        }
    } else if (m880 > 0) {
        m880--;
        if ((pos - cur).LengthSq_unk() > 0.00001f) {
            pos = LerpV_unk(cur, pos, 1.0f - (float)m880 / (float)m9F0);
        }
    }

    float dist = (target - pos).Length_unk();
    target.x += (float)cos(rot.y) * (param->m0C * MIN(dist / param->m00, 1.0f));
    target.z += (float)sin(rot.y) * (-param->m0C * MIN(dist / param->m00, 1.0f));
    mCamera.SetPosition(pos);
    mCamera.SetTarget_unk(target);
    mCamera.mFovy = fov;
    mCamera.SetUpVector(up);
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 1, 1);
    m8EC = 0;
}

// inferred: camera of the town (m6FC): looks at the character m6FC.m10 above it from m6FC.m00 away, turning towards
// its yaw at the speed m6FC.m2C (immediately with m8EC); lower pitch near the centre cell of the town; the eye is
// moved in front of the walls (m880 frames back out), and the target goes m6FC.m0C beside the character
// (over the inlining budget: the accessors are weak copies)
// (the two y rotations come by value from atn::Matrix3x4::fn_8013A13C, as in the original; the pitch step in a
// local before the blend)
void GameCamera::fn_80382A1C(const CharaTask* chara) {
    CharaTask* c = const_cast<CharaTask*>(chara);
    atn::Vector3 pos(*mCamera.GetPosition_unk());
    atn::Vector3 target(m868);
    atn::Vector3 dir = target - pos;
    dir.Length_unk();
    float fovy = mCamera.GetFovy_unk();
    dir.Normalize_unk();
    atn::Vector3 rot = (-dir).ToRotation_unk();
    atn::Vector3 up(0.0f, 1.0f, 0.0f);
    float fov = m6FC.m24 * (m6FC.m04 - fovy) + fovy;
    const atn::Vector3& head = c->fn_80178088();
    atn::Vector3 charaRot(*c->GetRot_unk());
    target = head;
    target.y += m6FC.m10;
    m868 = target;
    if (m8EC != 0) {
        rot.y = charaRot.y;
    }
    float pitch = -m6FC.m08;
    if (fn_803830A0()) {
        atn::Vector3 d = head - (fn_803830A0())->fn_805B81F0(3, 2);
        d.y = 0.0f;
        if (head.y < 30.0f && d.LengthSq_unk() < 122500.0f) {
            pitch *= 0.25f;
        }
    }
    atn::Vector3 r(pitch, rot.y, 0.0f);
    atn::Vector3 offset(0.0f, 0.0f, m6FC.m00);
    offset.fn_80011410(fn_800109E0(r));
    atn::Vector3 eye;
    eye = offset + target;
    float turn = -atn::WrapAngle_unk(r.y - atn::WrapAngle_unk(charaRot.y));
    atn::Vector3 e = eye - target;
    e.fn_80011410(atn::Matrix3x4::fn_8013A13C(-r.y));
    r.y = turn * m6FC.m2C + r.y;
    e.fn_80011410(atn::Matrix3x4::fn_8013A13C(r.y));
    eye = e + target;
    offset = target - eye;
    offset.Length_unk();
    offset.Normalize_unk();
    atn::ColliResult_unk result;
    offset = target - eye;
    r = (-offset).ToRotation_unk();
    float d = pitch - rot.x;
    rot.x += d;
    rot.y = r.y;
    rot.z = r.z;
    dir = atn::Vector3(0.0f, 0.0f, m6FC.m00);
    dir.fn_80011410(fn_800109E0(rot));
    pos = dir + target;
    if ((fn_801404F8())->fn_8004ED34(&result, &target, &pos, 0x80000008, 0, 0)) {
        atn::Vector3 hit = target - result.m10;
        if (hit.LengthSq_unk() > 0.0001f) {
            pos = result.m10;
            pos += (target - pos).GetNormalize() * 0.1f;
            m880 = 10;
            if ((pos - *mCamera.GetPosition_unk()).LengthSq_unk() > 0.00001f && m8EC == 0) {
                pos = atn::Lerp_unk<atn::Vector3>(*mCamera.GetPosition_unk(), pos, 0.25f);
            }
        }
    } else if (m880 > 0) {
        m880--;
        if ((pos - *mCamera.GetPosition_unk()).LengthSq_unk() > 0.00001f) {
            pos = atn::Lerp_unk<atn::Vector3>(*mCamera.GetPosition_unk(), pos, 1.0f - (float)m880 / 10.0f);
        }
    }
    if ((fn_801404F8())->fn_8004D388(&result, &pos, &lbl_807C7030, 0x80000008, 0, 0, 3.0f)) {
        pos = result.m10;
    }
    float dist = (target - pos).Length_unk();
    target.x += m6FC.m0C * (dist / m6FC.m00) * fn_8037F640(rot.y);
    target.z += -m6FC.m0C * (dist / m6FC.m00) * fn_8037F664(rot.y);
    if (fn_801C3910(target - pos) < 1.0f) {
        if (offset.Length_unk() > 0.1f) {
            pos -= offset.GetNormalize();
        } else {
            pos.z += 1.0f;
        }
    }
    mCamera.SetPosition(pos);
    mCamera.SetTarget_unk(target);
    mCamera.fn_8037F688(fov);
    mCamera.SetUpVector(up);
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 1, 1);
    m8EC = 0;
}

// inferred: direction from the eye to the target of `camera`, not normalized (the first) and normalized
static inline void ViewDirTo_unk(atn::Vector3& dir, const atn::Camera& camera) {
    dir = camera.mTarget - camera.mPos;
}

static inline atn::Vector3 ViewDir_unk(const atn::Camera& camera) {
    return (camera.mTarget - camera.mPos).GetNormalize();
}

// inferred: `v` turned by `m`
static inline atn::Vector3 TurnedBy_unk(const Mtx m, const atn::Vector3& v) {
    atn::Vector3 r = v;
    PSMTXMultVec(m, &r, &r);
    return r;
}

// inferred: free camera moved with the stick (dead zone 0.2, squared response, turned around the up vector and the
// side vector at the speed m558.m1C) from frame 15 on, and kept m558.m10 above the character looking m558.m00 away;
// with m838 set it blends instead the target from m84C to m840 and the fovy from m85C to half m558.m04 (6 steps)
void GameCamera::fn_803830A8(const CharaTask* chara) {
    if (++m808 < 15) {
        return;
    }
    if (m838 != 0) {
        if (m83C < 6) {
            m83C++;
            float t = (float)m83C / 6.0f;
            mCamera.SetTarget_unk(LerpV_unk(m84C, m840, t));
            float fovy = 0.5f * m558.m04;
            mCamera.mFovy = t * (fovy - m85C) + m85C;
        }
    } else {
        atn::Vector3 pos = mCamera.mPos;
        atn::Vector3 target = mCamera.mTarget;
        atn::Vector3 up = mCamera.mUp;
        atn::Vector3 dir;
        ViewDirTo_unk(dir, mCamera);
        PSVECNormalize(&dir, &dir);
        atn::Vector3 side;
        PSVECCrossProduct(&dir, &up, &side);
        atn::Vector3 back(m818.x - m80C.x, m818.y - m80C.y, m818.z - m80C.z);
        PSVECNormalize(&back, &back);
        if (PSVECSquareMag(&side) < 0.01f) {
            side.x = 0.0f;
            side.y = 0.0f;
            side.z = 1.0f;
        }
        float x = fn_800A56A8(lbl_8087EF70, 0, 0, 0);
        if ((float)__fabs(x) > 0.2f) {
            float v = (x - (x > 0.0f ? 0.2f : -0.2f)) / 0.8f;
            v *= (float)__fabs(v);
            Mtx m;
            PSMTXRotAxisRad(m, &up, -v * m558.m1C);
            atn::VecAssign_unk(target, TurnedBy_unk(m, target - pos) + pos);
        }
        float y = fn_800A56A8(lbl_8087EF70, 0, 1, 0);
        if ((float)__fabs(y) > 0.2f) {
            float v = (y - (y > 0.0f ? 0.2f : -0.2f)) / 0.8f;
            v *= (float)__fabs(v);
            Mtx m;
            PSMTXRotAxisRad(m, &side, v * m558.m1C);
            atn::VecAssign_unk(target, TurnedBy_unk(m, target - pos) + pos);
        }
        dir = target - pos;
        PSVECNormalize(&dir, &dir);
        if ((float)__fabs(dir.y) > 0.9f) {
            pos = mCamera.mPos;
            target = mCamera.mTarget;
            dir = ViewDir_unk(mCamera);
        }
        atn::Vector3 head = chara->mPos;
        atn::Vector3 rot = chara->mRot;
        atn::Vector3 offset(0.0f, m558.m10, 0.0f);
        Mtx r;
        float ry = rot.y;
        PSMTXRotRad(r, 'y', ry);
        PSMTXMultVec(r, &offset, &offset);
        head += offset;
        pos = head;
        atn::VecAssign_unk(target, dir * m558.m00 + pos);
        mCamera.mPos = pos;
        mCamera.mTarget = target;
    }
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 0, 0);
}

// inferred: direction the camera looks at (Event/Manager.cpp)
extern "C" atn::Vector3 fn_80383728(const Camera_unk* camera) {
    atn::Vector3 dir;
    dir = *camera->GetTarget_unk() - *camera->GetPosition_unk();
    dir.Normalize_unk();
    return dir;
}


// inferred: camera of the ledge without the blend (see fn_8038A5F0; side offset limits lbl_8087DCF0/F4): the eye
// is turned a third of the way towards the current view direction; with the bird view setting it is the bird view
// camera (fn_80387DE4)
void GameCamera::fn_8038378C(const CharaTask* chara) {
    if (lbl_8087F0A8->mPlayer.mAlwaysBirdview != 0) {
        fn_80387DE4(chara);
        return;
    }
    atn::Vector3 side = Cross_unk(chara->mC14, atn::Vector3(0.0f, 1.0f, 0.0f));
    side.Normalize_unk();
    atn::Vector3 rot = side.ToRotation_unk();
    float offset = 0.0f;
    rot.x += m594.m08;
    unsigned int flags = chara->mC44;
    float length = (chara->mC20 - chara->mC2C).Length_unk();
    float start = (chara->mPos - chara->mC20).Length_unk();
    float end = (chara->mPos - chara->mC2C).Length_unk();
    float t = start / length;
    t = 1.0f < t ? 1.0f : t;
    if ((flags & 1) == 1) {
        if ((flags & 2) == 2) {
            offset = fn_800F8524(-m594.m0C, m594.m0C, t);
        } else {
            offset = t * (lbl_8087DCF0 - -m594.m0C) + -m594.m0C;
        }
    } else if ((flags & 2) == 2) {
        offset = t * (m594.m0C - lbl_8087DCF4) + lbl_8087DCF4;
    }
    float yaw;
    float height = m594.m10;
    if (chara->mFlag30) {
        height -= m594.m18;
    }
    atn::Vector3 target = chara->mPos;
    yaw = rot.y;
    target.y += height;
    m868 = target;
    target.x += offset * (float)cos(yaw);
    target.z += -offset * (float)sin(rot.y);
    atn::Vector3 eye(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 m = fn_800109E0(rot);
    PSMTXMultVec(m.m, &eye, &eye);
    eye *= -m594.m00;
    eye += target;
    atn::Vector3 dir = target - eye;
    float dy = dir.y;
    dir.y = 0.0f;
    float dist = PSVECMag(&dir);
    PSVECNormalize(&dir, &dir);
    atn::Vector3 cur = fn_80383728(&mCamera);
    cur.y = 0.0f;
    PSVECNormalize(&cur, &cur);
    dir += cur * 3.0f;
    PSVECNormalize(&dir, &dir);
    dir.x *= -dist;
    dir.z *= -dist;
    dir.y = -dy;
    eye = target + dir;
    float fovy = m594.m04;
    fn_8038E23C(chara, &m594, &eye, &target);
    mCamera.SetPosition(eye);
    mCamera.SetTarget_unk(target);
    mCamera.mFovy = fovy;
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 1, 1);
}

// inferred: name invented (the second operand is evaluated twice, as a macro)
#define GAMECAMERA_MAX_UNK(a, b) ((a) > (b) ? (a) : (b))
#define GAMECAMERA_MIN_UNK(a, b) ((a) < (b) ? (a) : (b))

// inferred: turns `pos` around `center` on `axis` with the stick value `input` (dead zone 0.2, speed m1C
// of the parameters, half with `slow`); `angle` keeps the speed of the turn, clamped to the input and
// slowed down by 0.01 * m1C each frame (fn_80384188, fn_80385B48)
extern "C" void fn_80383F7C(float* angle, atn::Vector3* pos, const atn::Vector3* center, const atn::Vector3* axis,
                            const GameCameraParam_unk* param, int slow, float input, float rate) {
    if ((float)__fabs(input) > 0.2f) {
        float speed = (input - (input > 0.0f ? 0.2f : -0.2f)) / 0.8f;
        speed *= rate;
        speed *= slow ? 0.5f : 1.0f;
        speed *= param->m1C;
        speed = 1.2f * speed;
        *angle = 0.15f * speed + *angle;
        *angle = GAMECAMERA_MIN_UNK((float)__fabs(speed), GAMECAMERA_MAX_UNK(-atn::Abs_unk(speed), *angle));
        Mtx m;
        PSMTXRotAxisRad(m, axis, *angle);
        *pos = TurnedBy_unk(m, *pos - *center) + *center;
        if (*angle > 0.0f) {
            *angle = GAMECAMERA_MAX_UNK(0.0f, *angle - 0.01f * param->m1C);
        } else if (*angle < 0.0f) {
            *angle = GAMECAMERA_MIN_UNK(0.0f, *angle + 0.01f * param->m1C);
        }
    } else {
        *angle = 0.0f;
    }
}

extern "C" BattleTask* lbl_8087F048; // inferred: battle manager
// inferred: closest point of the line (point, direction) to `p`
#include "atn/ColliLine_unk.h"
extern "C" float fn_80050900(const atn::Vector3* p, const ColliLine_unk* line, atn::Vector3* out); // inferred: squared distance to a line (atn/ColliTest_unk)
// inferred: sphere (center, radius) against a segment (as in gmk/WindyItem.cpp)
struct CameraSphere_unk {
    atn::Vector3 mCenter;
    float mRadius;
};
extern "C" int fn_80051B70(const atn::Vector3* line, const CameraSphere_unk* sphere);
extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);

// inferred: the options (by reference: the original reloads the pointer for the null test); name invented
static inline SetConfig* const& Config_unk() {
    return SetConfig::sInstance;
}

// inferred: names invented; angles of a direction in place, and the turn with the axis by reference
static inline void ToAngles_unk(atn::Vector3& v) {
    v.fn_80139F60();
}
// inferred: front (+z) turned by a yaw (name invented)
static inline atn::Vector3 FrontY_unk(const float& rad) {
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    Mtx m;
    PSMTXRotRad(m, 'y', rad);
    PSMTXMultVec(m, &front, &front);
    return front;
}
static inline void TurnView_unk(float* angle, atn::Vector3* pos, const atn::Vector3* center, const atn::Vector3& axis,
                                const GameCameraParam_unk* param, int slow, float input, float rate) {
    fn_80383F7C(angle, pos, center, &axis, param, slow, input, rate);
}
// inferred: name invented; the offset of the eye turns with half of the pitch
static inline atn::Matrix3x4 HalfPitch_unk(float pitch, float yaw) {
    return fn_800109E0(atn::Vector3(pitch, yaw, 0.0f));
}
// inferred: name invented; blend of the target and the fovy (down to 0.6 of `base`) over 6 frames
static inline void BlendView_unk(GameCamera* c, const float& base) {
    float t = (float)c->m83C / 6.0f;
    float fovy = fn_800F8524(c->m85C, 0.6f * base, t);
    const atn::Vector3& v = LerpV_unk(c->m84C, c->m840, t);
    c->mCamera.mFovy = fovy;
    c->mCamera.mTarget = v;
}
// inferred: hips mode (m5D0): the eye stays m874/m5D0.m14 (+ the zoom mC1C, growing while the field flag 0x6A is
// set) behind the hips m9F8 and turns with both sticks (fn_80383F7C, mA18/mA1C; the inverted axes of the options);
// the pitch is limited to 70 degrees, the eye is kept out of the walls and of the head of the character, and the
// held button 0x24 zooms (fovy down to 0.6 m5D0.m04) or, in control 29 of state 6, locks on the nearest enemy
// (m860, blended in m864); with m858 or in state 5 it only blends the target from m84C to m840 (m838)
void GameCamera::fn_80384188(const CharaTask* chara) {
    if (++m808 < 0) {
        return;
    }
    if (m858 != 0 || chara->m55C == 5) {
        if (m838 != 0) {
            if (++m83C > 6) {
                m83C = 6;
            }
            BlendView_unk(this, m5D0.m04);
            mCamera.fn_8004B378();
            fn_80392964(1, 1, 0, 0);
        }
        return;
    }
    int zoom = 0;
    if (lbl_8087F0A8->mInput.fn_801240B4(0x24) && !lbl_8087F0A8->mInput.fn_801231D0(0x24)) {
        zoom = 1;
    }
    atn::Vector3 pos(mCamera.mPos);
    atn::Vector3 target(mCamera.mTarget);
    atn::Vector3 up(mCamera.mUp);
    atn::Vector3 dir;
    ViewDirTo_unk(dir, mCamera);
    PSVECNormalize(&dir, &dir);
    atn::Vector3 side;
    PSVECCrossProduct(&dir, &up, &side);
    atn::Vector3 view = m818 - m80C;
    atn::Vector3 rot(chara->mFA4);
    ToAngles_unk(rot);
    PSVECNormalize(&view, &view);
    if (PSVECSquareMag(&side) < 0.01f) {
        side.x = 0.0f;
        side.y = 0.0f;
        side.z = 1.0f;
    }
    float x = fn_800A56A8(lbl_8087EF70, 0, 0, 0);
    if (fn_800A58D0(lbl_8087EF70, 0)) {
        x += fn_800A56A8(lbl_8087EF70, 0, 2, 0);
    }
    if (((unsigned int)SetConfig::sInstance->mCamera.m10 & 8) == 8) {
        x *= -1.0f;
    }
    if (Config_unk() != 0) {
        x *= 0.3f * (SetConfig::sInstance->mCamera.mCameraRotSpeed - 1.0f) + 1.0f;
    }
    x = GAMECAMERA_MIN_UNK(1.0f, GAMECAMERA_MAX_UNK(-1.0f, x));
    float y = fn_800A56A8(lbl_8087EF70, 0, 1, 0);
    if (fn_800A58D0(lbl_8087EF70, 0)) {
        y += fn_800A56A8(lbl_8087EF70, 0, 3, 0);
    }
    if (((unsigned int)SetConfig::sInstance->mCamera.m10 & 4) == 4) {
        y *= -1.0f;
    }
    if (Config_unk() != 0) {
        y *= 0.3f * (SetConfig::sInstance->mCamera.mCameraRotSpeed - 1.0f) + 1.0f;
    }
    y = GAMECAMERA_MIN_UNK(1.0f, GAMECAMERA_MAX_UNK(-1.0f, y));
    float rate = x * x + y * y;
    TurnView_unk(&mA18, &target, &pos, atn::Vector3(-up.x, -up.y, -up.z), &m60C, zoom, x, rate);
    fn_80383F7C(&mA1C, &target, &pos, &side, &m60C, zoom, y, rate);
    if (chara->m55C == 6 && chara->m560 == 29 && lbl_8087F048 != 0 && lbl_8087F0A8->mInput.fn_801231D0(0x24)) {
        m860 = lbl_8087F048->fn_801002DC(const_cast<CharaTask*>(chara), &pos, &dir, 1, 1000000.0f, 0.9424779f);
        if (m860 != 0) {
            m840 = (m860->mColli.m3C + m860->mColli.m48) * 0.5f;
            m864 = 0.0f;
        }
    }
    if (m860 != 0) {
        m864 += 0.1f;
        float t = 1.0f < m864 ? 1.0f : m864;
        atn::VecAssign_unk(target, LerpV_unk(target, m840, t));
        if (m864 > 1.0f) {
            m860 = 0;
        }
    }
    dir = target - pos;
    PSVECNormalize(&dir, &dir);
    atn::Vector3 angle(dir);
    ToAngles_unk(angle);
    float limit = 1.2217305f;
    if (atn::Abs_unk(angle.x) > limit) {
        angle.x = angle.x > 0.0f ? limit : -limit;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 1.0f;
        atn::Matrix3x4 m = fn_800109E0(angle);
        PSMTXMultVec(m.m, &dir, &dir);
        atn::VecAssign_unk(target, dir * mCamera.fn_80385B40());
    }
    float side874 = m874.x;
    float up874 = m874.y;
    const atn::Vector3& at = m9F8;
    atn::Vector3 hips(at);
    atn::Vector3 offset(side874, up874, m5D0.m14);
    float step = -2.0f;
    if (lbl_8087F430 != 0 && lbl_8087F430->fn_80370174(0x6A)) {
        step = 2.0f;
    }
    mC1C += step;
    mC1C = GAMECAMERA_MIN_UNK(GAMECAMERA_MAX_UNK(0.0f, mC1C), 10.0f);
    offset.z += mC1C;
    {
        atn::Matrix3x4 m = fn_800109E0(angle);
        PSMTXMultVec(m.m, &offset, &offset);
    }
    atn::VecAssign_unk(pos, hips + offset);
    atn::VecAssign_unk(target, dir * m5D0.m00 + pos);
    atn::ColliResult_unk result;
    atn::Vector3 from;
    atn::VecAssign_unk(from, hips);
    from.y += up874;
    atn::Vector3 beside(side874 > 0.0f ? 3.0f + side874 : side874 - 3.0f, 0.0f, 0.0f);
    {
        atn::Matrix3x4 m;
        m.SetRotationY_unk(angle.y);
        PSMTXMultVec(m.m, &beside, &beside);
    }
    atn::Vector3 to = from + beside;
    if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x80000008, 0, 0)) {
        float len = 0.01f > PSVECMag(&(result.m04 - from)) - 3.0f ? 0.01f : PSVECMag(&(result.m04 - from)) - 3.0f;
        float z = (m5D0.m14 + mC1C) * atn::Abs_unk(len / side874);
        offset.x = side874 > 0.0f ? len : -len;
        offset.y = up874;
        offset.z = z;
        {
        atn::Matrix3x4 m = fn_800109E0(angle);
        PSMTXMultVec(m.m, &offset, &offset);
    }
        atn::VecAssign_unk(pos, hips + offset);
        atn::VecAssign_unk(target, dir * m5D0.m00 + pos);
    }
    atn::Vector3 flat(dir.x, 0.0f, dir.z);
    if (PSVECSquareMag(&flat) > 0.00001f) {
        PSVECNormalize(&flat, &flat);
        ColliLine_unk line;
        line.mPos = pos;
        line.mDir = flat;
        atn::Vector3 near;
        fn_80050900(&hips, &line, &near);
        from = near;
        to = pos;
        if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x80000008, 0, 0)) {
            atn::VecAssign_unk(pos, result.m04 + result.m28);
            atn::VecAssign_unk(target, dir * m5D0.m00 + pos);
        }
        if (lbl_8087EE98->fn_8004D388(&result, &pos, &lbl_807C7030, 0x80000008, 0, 0, 2.0f)) {
            const atn::Vector3& center = result.m10;
            pos = center;
            atn::VecAssign_unk(target, dir * m5D0.m00 + pos);
        }
    }
    from = dir * -(m5D0.m14 + mC1C) + pos;
    to = pos;
    if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x80000008, 0, 0)) {
        atn::VecAssign_unk(pos, result.m04 + result.m28);
        atn::VecAssign_unk(target, dir * m5D0.m00 + pos);
    }
    if (lbl_8087EE98->fn_8004D388(&result, &pos, &lbl_807C7030, 0x80000008, 0, 0, 3.0f)) {
        const atn::Vector3& center = result.m10;
        pos = center;
        atn::VecAssign_unk(target, dir * m5D0.m00 + pos);
    }
    if (chara->m520 >= 0) {
        atn::Vector3 eye;
        atn::VecAssign_unk(eye, pos);
        atn::Vector3 line[2];
        atn::VecAssign_unk(line[0], pos);
        atn::VecAssign_unk(line[1], target);
        MtxPtr node = chara->mMotion.GetNodeMtx_unk(chara->m520);
        CameraSphere_unk head;
        head.mCenter = ((const atn::Matrix3x4*)node)->GetTrans_unk();
        head.mRadius = 2.1f;
        if (fn_80051B70(line, &head)) {
            atn::Vector3 p = head.mCenter + FrontY_unk(chara->mRot.y) * head.mRadius;
            atn::Vector3 d = p - pos;
            float len = PSVECMag(&d);
            if (len > 0.0001f) {
                PSVECNormalize(&d, &d);
                if (!lbl_8087EE98->fn_8004ED34(0, &eye, &pos, 0x80000008, 0, 0)) {
                    float k = PSVECDotProduct(&dir, &d);
                    pos += dir * len * k;
                    atn::VecAssign_unk(target, dir * m5D0.m00 + pos);
                }
            }
        }
    }
    mCamera.mPos = pos;
    mCamera.mTarget = target;
    float fovy = mCamera.mFovy;
    if (zoom) {
        fovy = fovy - 0.1f * m5D0.m04;
        if (fovy < 0.6f * m5D0.m04) {
            fovy = 0.6f * m5D0.m04;
        }
    } else {
        fovy = 0.1f * m5D0.m04 + fovy;
        if (fovy > m5D0.m04) {
            fovy = m5D0.m04;
        }
    }
    mCamera.mFovy = fovy;
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 0, 0);
}

// inferred: name invented; the fovy moves a tenth of `fovy` per frame, down to 0.6 of it with `zoom`
static inline float StepFovy_unk(int zoom, float fovy, float cur) {
    if (zoom) {
        cur = cur - 0.1f * fovy;
        if (cur < 0.6f * fovy) {
            cur = 0.6f * fovy;
        }
    } else {
        cur = 0.1f * fovy + cur;
        if (cur > fovy) {
            cur = fovy;
        }
    }
    return cur;
}
// inferred: aim mode (m60C): the eye stays m874 (+ the zoom mC1C, growing while the field flag 0x6A is set)
// behind the character, turned by its yaw and by half of the pitch of the view, and turns with both sticks
// (fn_80383F7C, mA18/mA1C; the inverted axes of the options; not while a magic is cast: control 30 once it is
// fired, control 31); the pitch is limited to 70 degrees, the eye is kept out of the walls and of the head of
// the character (lowered by m60C.m18 with the flag 6 and part m674), and the held button 0x24 zooms (fovy
// down to 0.6 of m60C.m04, or of 60 degrees without the flag 6) or, in control 29 of state 6, locks on the
// nearest enemy (m860, blended in m864); with m858 or in state 5 it only blends the target from m84C to m840
void GameCamera::fn_80385B48(const CharaTask* chara) {
    if (++m808 < 0) {
        return;
    }
    if (m858 != 0 || chara->m55C == 5) {
        if (m838 != 0) {
            if (++m83C > 6) {
                m83C = 6;
            }
            BlendView_unk(this, m60C.m04);
            mCamera.fn_8004B378();
            fn_80392964(1, 1, 0, 0);
        }
        return;
    }
    int zoom = 0;
    if (lbl_8087F0A8->mInput.fn_801240B4(0x24) && !lbl_8087F0A8->mInput.fn_801231D0(0x24)) {
        zoom = 1;
    }
    atn::Vector3 pos(mCamera.mPos);
    atn::Vector3 target(mCamera.mTarget);
    atn::Vector3 up(mCamera.mUp);
    atn::Vector3 dir;
    ViewDirTo_unk(dir, mCamera);
    PSVECNormalize(&dir, &dir);
    atn::Vector3 side;
    PSVECCrossProduct(&dir, &up, &side);
    atn::Vector3 view = m818 - m80C;
    PSVECNormalize(&view, &view);
    if (PSVECSquareMag(&side) < 0.01f) {
        side.x = 0.0f;
        side.y = 0.0f;
        side.z = 1.0f;
    }
    float x = fn_800A56A8(lbl_8087EF70, 0, 0, 0);
    if (fn_800A58D0(lbl_8087EF70, 0)) {
        x += fn_800A56A8(lbl_8087EF70, 0, 2, 0);
    }
    if (((unsigned int)SetConfig::sInstance->mCamera.m10 & 8) == 8) {
        x *= -1.0f;
    }
    if (Config_unk() != 0) {
        x *= 0.3f * (SetConfig::sInstance->mCamera.mCameraRotSpeed - 1.0f) + 1.0f;
    }
    x = GAMECAMERA_MIN_UNK(1.0f, GAMECAMERA_MAX_UNK(-1.0f, x));
    float y = fn_800A56A8(lbl_8087EF70, 0, 1, 0);
    if (fn_800A58D0(lbl_8087EF70, 0)) {
        y += fn_800A56A8(lbl_8087EF70, 0, 3, 0);
    }
    if (((unsigned int)SetConfig::sInstance->mCamera.m10 & 4) == 4) {
        y *= -1.0f;
    }
    if (Config_unk() != 0) {
        y *= 0.3f * (SetConfig::sInstance->mCamera.mCameraRotSpeed - 1.0f) + 1.0f;
    }
    y = GAMECAMERA_MIN_UNK(1.0f, GAMECAMERA_MAX_UNK(-1.0f, y));
    int casting = 0;
    if (chara->m55C == 6) {
        switch (chara->m560) {
        case 30:
            if (((CharaTask*)chara)->fn_80387540() != 0 && static_cast<chr::ControlMagic*>(((CharaTask*)chara)->fn_80387540())->m1D) {
                casting = 1;
            }
            break;
        case 31:
            casting = 1;
            break;
        }
    }
    if (casting) {
        x = 0.0f;
        zoom = 0;
        y = x;
    }
    float rate = x * x + y * y;
    TurnView_unk(&mA18, &target, &pos, atn::Vector3(-up.x, -up.y, -up.z), &m60C, zoom, x, rate);
    fn_80383F7C(&mA1C, &target, &pos, &side, &m60C, zoom, y, rate);
    if (chara->m55C == 6 && chara->m560 == 29 && lbl_8087F048 != 0 && lbl_8087F0A8->mInput.fn_801231D0(0x24)) {
        m860 = lbl_8087F048->fn_801002DC(const_cast<CharaTask*>(chara), &pos, &dir, 1, 1000000.0f, 0.9424779f);
        if (m860 != 0) {
            m840 = (m860->mColli.m3C + m860->mColli.m48) * 0.5f;
            m864 = 0.0f;
        }
    }
    if (m860 != 0) {
        m864 += 0.1f;
        float t = 1.0f < m864 ? 1.0f : m864;
        atn::VecAssign_unk(target, LerpV_unk(target, m840, t));
        if (m864 > 1.0f) {
            m860 = 0;
        }
    }
    dir = target - pos;
    PSVECNormalize(&dir, &dir);
    atn::Vector3 angle(dir);
    ToAngles_unk(angle);
    float limit = 1.2217305f;
    if (atn::Abs_unk(angle.x) > limit) {
        angle.x = angle.x > 0.0f ? limit : -limit;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 1.0f;
        atn::Matrix3x4 m = fn_800109E0(angle);
        PSMTXMultVec(m.m, &dir, &dir);
        atn::VecAssign_unk(target, dir * mCamera.mDist);
    }
    const atn::Vector3& hips = chara->mPos;
    float ox = m874.x;
    float oy = m874.y;
    if (chara->mFlag6 && chara->m674 >= 0) {
        oy -= m60C.m18;
    }
    atn::Vector3 offset(ox, oy, m874.z);
    float step = -2.0f;
    if (lbl_8087F430 != 0 && lbl_8087F430->fn_80370174(0x6A)) {
        step = 2.0f;
    }
    mC1C += step;
    mC1C = GAMECAMERA_MIN_UNK(GAMECAMERA_MAX_UNK(0.0f, mC1C), 10.0f);
    offset.z += mC1C;
    {
        atn::Matrix3x4 m = HalfPitch_unk(0.5f * angle.x, chara->mRot.y);
        PSMTXMultVec(m.m, &offset, &offset);
    }
    atn::VecAssign_unk(pos, hips + offset);
    atn::VecAssign_unk(target, dir * m60C.m00 + pos);
    atn::ColliResult_unk result;
    atn::Vector3 from(hips);
    from.y += oy;
    atn::Vector3 beside(ox > 0.0f ? 3.0f + ox : ox - 3.0f, 0.0f, 0.0f);
    {
        Mtx m;
        PSMTXRotRad(m, 'y', chara->mRot.y);
        PSMTXMultVec(m, &beside, &beside);
    }
    atn::Vector3 to = from + beside;
    if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x80000008, 0, 0)) {
        float len = 0.01f > PSVECMag(&(result.m04 - from)) - 3.0f ? 0.01f : PSVECMag(&(result.m04 - from)) - 3.0f;
        float z = (m874.z + mC1C) * atn::Abs_unk(len / ox);
        offset.x = ox > 0.0f ? len : -len;
        offset.y = oy;
        offset.z = z;
    {
        atn::Matrix3x4 m = HalfPitch_unk(0.5f * angle.x, chara->mRot.y);
        PSMTXMultVec(m.m, &offset, &offset);
    }
        atn::VecAssign_unk(pos, hips + offset);
        atn::VecAssign_unk(target, dir * m60C.m00 + pos);
    }
    atn::Vector3 flat(dir.x, 0.0f, dir.z);
    if (PSVECSquareMag(&flat) > 0.00001f) {
        PSVECNormalize(&flat, &flat);
        ColliLine_unk line;
        line.mPos = pos;
        line.mDir = flat;
        atn::Vector3 near;
        fn_80050900(&hips, &line, &near);
        from = near;
        to = pos;
        if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x80000008, 0, 0)) {
            atn::VecAssign_unk(pos, result.m04 + result.m28);
            atn::VecAssign_unk(target, dir * m60C.m00 + pos);
        }
        if (lbl_8087EE98->fn_8004D388(&result, &pos, &lbl_807C7030, 0x80000008, 0, 0, 2.0f)) {
            const atn::Vector3& center = result.m10;
            pos = center;
            atn::VecAssign_unk(target, dir * m60C.m00 + pos);
        }
    }
    from = pos;
    atn::Vector3 back;
    back = to = dir * -(m874.z + mC1C) + pos;
    if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x80000008, 0, 0)) {
        back = result.m04 + result.m28;
    }
    from = back;
    to = pos;
    if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x80000008, 0, 0)) {
        atn::VecAssign_unk(pos, result.m04 + result.m28);
        atn::VecAssign_unk(target, dir * m60C.m00 + pos);
    }
    if (lbl_8087EE98->fn_8004D388(&result, &pos, &lbl_807C7030, 0x80000008, 0, 0, 3.0f)) {
        const atn::Vector3& center = result.m10;
        pos = center;
        atn::VecAssign_unk(target, dir * m60C.m00 + pos);
    }
    if (chara->m520 >= 0) {
        atn::Vector3 line[2];
        atn::VecAssign_unk(line[0], pos);
        atn::VecAssign_unk(line[1], target);
        MtxPtr node = chara->mMotion.GetNodeMtx_unk(chara->m520);
        CameraSphere_unk head;
        head.mCenter = ((const atn::Matrix3x4*)node)->GetTrans_unk();
        head.mRadius = 2.1f;
        if (fn_80051B70(line, &head)) {
            atn::Vector3 p = head.mCenter + FrontY_unk(chara->mRot.y) * head.mRadius;
            atn::Vector3 d = p - pos;
            float len = PSVECMag(&d);
            if (len > 0.0001f) {
                PSVECNormalize(&d, &d);
                from = pos;
                to = from + dir * (3.0f + len) * PSVECDotProduct(&dir, &d);
                if (chara->m674 >= 0 || !lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x80000008, 0, 0)) {
                    pos += dir * len * PSVECDotProduct(&dir, &d);
                    atn::VecAssign_unk(target, dir * m60C.m00 + pos);
                }
            }
        }
    }
    mCamera.mPos = pos;
    mCamera.mTarget = target;
    mCamera.mFovy = StepFovy_unk(zoom, !chara->mFlag6 ? 1.0471976f : m60C.m04, mCamera.mFovy);
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 0, 0);
}

// inferred: the head (look-at point) of a character (name invented)
static inline const atn::Vector3& HeadOf_unk(const CharaTask* chara) {
    return chara->mF6C;
}

// inferred: option m040 of the game configuration (name invented)
static inline int SideHalf_unk(const GameConfig_unk* config) {
    return config->m040;
}

// ---- fn_80387910: camera of the tactical view (over the inlining budget: the accessors are weak copies) ----
// inferred: update of the side camera mode (see fn_8038BD78): the target follows the target of the character
// (10 further in front while it is in control 14 of state 6), the eye stays beside it out of the walls; with
// the debug option m28C, button 7 gives the default camera
void GameCamera::fn_80387548(const CharaTask* chara) {
    if (lbl_8087F0A8->mPlayer.m28C != 0 && lbl_8087F0A8->mInput.fn_801240B4(7)) {
        fn_8037F9AC(chara);
        return;
    }
    m808++;
    atn::Vector3 pos = mCamera.mPos;
    atn::Vector3 target = mCamera.mTarget;
    atn::Vector3 up = mCamera.mUp;
    const atn::Vector3& head = HeadOf_unk(chara);
    atn::Vector3 point = head;
    if (SideHalf_unk(lbl_8087F0A8) == 0) {
        point = (head + chara->mPos) * 0.5f;
    }
    if (chara->m55C == 6 && chara->m560 == 14) {
        point += FrontY_unk(chara->mRot.y) * 10.0f;
    }
    target += (point - target) * m648.m1C;
    atn::Vector3 dir = target - chara->mPos;
    PSVECNormalize(&dir, &dir);
    pos = chara->mPos + dir * m648.m14;
    pos.y += m648.m10;
    float side = m648.m0C;
    pos += Cross_unk(dir, up) * side;
    fn_8038E540(chara, &m648, &pos, &target, &chara->mPos);
    mCamera.SetPosition(pos);
    mCamera.SetTarget_unk(target);
    mCamera.fn_8004B378();
    fn_80392964(0, 1, 0, 0);
}

// inferred: tactical view camera: blends the parameters m684 to m4C0 with the timer m4B4, keeps the pitch
// -param.m08 and the yaw m8A0, looks at m8A4 (copied to m868) from a distance blended to param.m00, keeps the
// target in front of the yaw and, beyond 0.1, blends distance and pitch with the current camera by 0.4
// (the yaw matrix comes by value from atn::Matrix3x4::fn_8013A13C, without constructor call; the distance blend
// in three statements)
void GameCamera::fn_80387910(const CharaTask* chara) {
    GameCameraParam_unk param(m684);
    if (m4B4.fn_803829C0()) {
        m4B4.fn_803829D4();
        param.fn_8037F830(m684, m4C0, m4B4.mTime);
        if (fn_80011220(m4B4.mTime) < 1.1920929e-7f) {
            fn_8032EC94(&m4B4.mActive);
        }
    }
    atn::Vector3 pos(*mCamera.GetPosition_unk());
    atn::Vector3 target(*mCamera.GetTarget_unk());
    atn::Vector3 dir = target - pos;
    atn::Vector3 flat(dir);
    flat.y = 0.0f;
    if (fn_80011220(flat.LengthSq_unk()) < 1.1920929e-7f) {
        flat.Set_unk(0.0f, 0.0f, 1.0f);
    } else {
        flat.Normalize_unk();
    }
    float dist = dir.Length_unk();
    float fovy = mCamera.GetFovy_unk();
    dir.Normalize_unk();
    atn::Vector3 rot = (-dir).ToRotation_unk();
    const atn::Vector3& look = m8A4;
    rot.y = m8A0;
    float delta = -param.m08 - rot.x;
    rot.x += delta;
    pos.y -= dist * fn_8037F664(delta);
    atn::Vector3 diff = look - pos;
    float len = diff.Length_unk();
    float d = param.m00 - len;
    d *= param.m1C;
    d = len + d;
    target = look;
    m868 = target;
    dir.Set_unk(0.0f, 0.0f, -d);
    atn::Matrix3x4 rm = fn_800109E0(-rot);
    dir.fn_80011410(rm);
    pos = target + dir;
    fovy = param.m24 * (param.m04 - fovy) + fovy;
    fn_8038E9B0(chara, &param, &pos, &target, &target);
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 yaw = atn::Matrix3x4::fn_8013A13C(-m8A0);
    front.fn_80011410(yaw);
    atn::Vector3 toTarget = target - pos;
    if (fn_801C3910(toTarget) < 0.01f) {
        target += front * 0.02f;
    } else {
        toTarget.y = 0.0f;
        toTarget.Normalize_unk();
        if (fn_801A03E8(toTarget, front) < 0.0f) {
            atn::Vector3 t(pos);
            t.y = target.y;
            t += front * 0.02f;
            target = t;
        }
    }
    dir = target - pos;
    dir.y = 0.0f;
    if (fn_80011220(flat.LengthSq_unk()) < 1.1920929e-7f) {
        target.z += 0.1f;
    }
    dist = (target - pos).Length_unk();
    if (dist > 0.1f) {
        dist = fn_800F8524(mCamera.fn_80385B40(), dist, 0.4f);
        float pitch = fn_80383728(&mCamera).ToRotation_unk().x;
        atn::Vector3 r = (target - pos).ToRotation_unk();
        r.x = fn_800F8524(pitch, r.x, 0.4f);
        atn::Matrix3x4 m = fn_800109E0(r);
        dir = atn::Vector3(0.0f, 0.0f, 1.0f).Transform_unk(m);
        pos = target - dir * dist;
    }
    mCamera.SetPosition(pos);
    mCamera.SetTarget_unk(target);
    mCamera.fn_8037F688(fovy);
    mCamera.fn_8004B378();
    fn_80392964(0, 1, 0, 0);
}

// inferred: the map has a ceiling (MapTask::mEC; written out as in fn_8038E540)
static inline bool HasCeiling_unk() {
    bool ceiling = false;
    bool map = false;
    if (lbl_8087F430 != 0 && lbl_8087F430->GetCurrentMap() != 0) {
        map = true;
    }
    if (map && lbl_8087F430->GetCurrentMap()->mEC != 0) {
        ceiling = true;
    }
    return ceiling;
}

// inferred: height of the view over the ground on maps without a ceiling (10 on map 3, 8 on map 17-2, else 30)
static inline float ViewHeight_unk() {
    if (lbl_8087F430 != 0 && lbl_8087F430->GetCurrentMap() != 0) {
        MapTask* map = lbl_8087F430->GetCurrentMap();
        if (map->mId == 3) {
            return 10.0f;
        }
        if (map->mId == 17 && map->mSubId == 2) {
            return 8.0f;
        }
    }
    return 30.0f;
}

static inline void AddViewHeight_unk(atn::Vector3* p) {
    if (!HasCeiling_unk()) {
        p->y += ViewHeight_unk();
    }
}

struct Pad_unk;
extern "C" Pad_unk* lbl_8087EF70; // inferred: pads
extern "C" int fn_800A58D0(void* pad, int port);                          // inferred: classic controller connected
extern "C" float fn_800A56A8(void* pad, int port, int axis, int arg); // inferred: stick axis

// inferred: attribute (id) of the floor under `pos` (ray of 5 up and down, else a sphere of 20), -1 without it
static inline int FloorId_unk(const atn::Vector3& pos) {
    int floorId = -1;
    atn::Vector3 from = pos;
    atn::Vector3 to = pos;
    from.y += 5.0f;
    to.y -= 5.0f;
    atn::ColliResult_unk floor;
    if (lbl_8087EE98->fn_8004ED34(&floor, &from, &to, 0x08000000, 0, 0)) {
        if (floor.m34 != 0) {
            floorId = *(int*)floor.m34;
        }
    } else {
        atn::Vector3 zero(0.0f, 0.0f, 0.0f);
        if (lbl_8087EE98->fn_8004D388(&floor, const_cast<atn::Vector3*>(&pos), &zero, 0x08000000, 0, 0, 20.0f)) {
            if (floor.m34 != 0) {
                floorId = *(int*)floor.m34;
            }
        }
    }
    return floorId;
}

// inferred: `p` raised by `height`
static inline atn::Vector3 RaisedBy_unk(const atn::Vector3& p, float height) {
    atn::Vector3 r = p;
    r.y += height;
    return r;
}

// inferred: the map has a ceiling (one inline level more than HasCeiling_unk, as in AddViewHeight_unk)
static inline bool MapHasCeiling_unk() {
    return HasCeiling_unk();
}

// inferred: yaw of the bird view
static inline float ViewYaw_unk(const GameCamera* camera) {
    return camera->m8A0;
}

// inferred: bird view camera: turns m8A0 towards the leader's yaw while m7F4 is set, turns with the right stick of
// the classic controller (speed mA14), follows the character over the floor (m8A4, swept on maps with a
// ceiling) and runs the tactical view camera (fn_80387910)
void GameCamera::fn_80387DE4(const CharaTask* chara) {
    atn::Vector3 top = RaisedBy_unk(m8A4, lbl_8087F0A8->m08C);
    AddViewHeight_unk(&top);
    float radius = lbl_8087F0A8->m08C;
    if (m7F4 != 0) {
        float turn = -atn::WrapAngle_unk(m8A0 - atn::WrapAngle_unk(-m7F8));
        m96C = 0.3f * turn;
        m8A0 = atn::WrapAngle_unk(m96C + ViewYaw_unk(this));
        if ((float)__fabs(turn) < 0.05f) {
            m7F4 = 0;
        }
    }
    if (fn_800A58D0(lbl_8087EF70, 0)) {
        float x = -fn_800A56A8(lbl_8087EF70, 0, 2, 0);
        float ax = atn::Abs_unk(x);
        if (ax > 0.2f) {
            float speed = x > 0.0f ? 1.0f : -1.0f;
            speed *= (ax - 0.2f) / 0.8f;
            AddScaled_unk(mA14, -speed, 0.017453292f);
            mA14 = GAMECAMERA_MAX_UNK(-0.08726646f, GAMECAMERA_MIN_UNK(0.08726646f, mA14));
            mA14 *= atn::Abs_unk(speed);
        } else {
            mA14 *= 0.7f;
            if ((float)__fabs(mA14) < 0.00017453292f) {
                mA14 = 0.0f;
            }
        }
        if (0.0f != mA14) {
            m8A0 = atn::WrapAngle_unk(mA14 + ViewYaw_unk(this));
        }
    }
    if (!MapHasCeiling_unk()) {
        m8A4 = chara->mPos;
    } else {
        atn::ColliResult_unk result;
        int floorId = FloorId_unk(chara->mPos);
        unsigned int mask = 0x08000000;
        atn::Vector3 move = chara->mPos - m8A4;
        if (PSVECMag(&move) > 20.0f) {
            m8A4 = chara->mPos;
            move.Set_unk(0.0f, 0.0f, 0.0f);
        }
        move.y = 0.5f * -radius;
        if (lbl_8087EE98->fn_8004D388(&result, &top, &move, mask, 0, floorId, radius)) {
            atn::Vector3 d = result.m10 - top;
            if ((result.m3C & 1) != 1) {
                d.y = 0.0f;
            }
            m8A4 += d;
        } else {
            move.y = 0.0f;
            m8A4 += move;
        }
        atn::Vector3 up = m8A4;
        atn::Vector3 down = m8A4;
        up.y += 10.0f + radius;
        down.y -= 5.0f;
        if (lbl_8087EE98->fn_8004ED34(&result, &up, &down, mask, 0, (int)floorId)) {
            m8A4.y = result.m10.y;
        }
        atn::VecAssign_unk(m8B0, m8A4);
    }
    fn_80387910(chara);
}

// inferred: frame of the first motion track of the character (name invented)
static inline float MotionFrame_unk(CharaTask* c) {
    return c->mMotion.mTracks[0].m08;
}

// inferred: side camera (m648): stays m7B0.m14 behind, m7B0.m10 above and m7B0.m0C beside the character, looking at a
// point in front of it; the control ids 15, 11 and 16 (m560) move it in while their motion plays
void GameCamera::fn_803884B8(const CharaTask* chara) {
    m808++;
    atn::Vector3 pos = mCamera.mPos;
    atn::Vector3 target = mCamera.mTarget;
    atn::Vector3 up = mCamera.mUp;
    atn::Vector3 offset(0.0f, 0.0f, 0.0f);
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 m;
    m.SetRotationY_unk(chara->mRot.y);
    PSMTXMultVec(m.m, &front, &front);
    float side = m7B0.m0C;
    float height = m7B0.m10;
    float dist = m7B0.m14;
    float speed = m648.m1C;
    CharaTask* c = const_cast<CharaTask*>(chara);
    switch (chara->m560) {
    case 15:
        atn::VecAssign_unk(front, Negate_unk(front));
        atn::VecAssign_unk(offset, (chara->mF6C - m890) * 0.3f);
        break;
    case 11: {
        float h;
        side *= 1.0f - GAMECAMERA_MIN_UNK(0.9f, 2.5f * MotionFrame_unk(c) / c->mMotion.fn_80097D7C(0));
        float t = GAMECAMERA_MIN_UNK(1.0f, MotionFrame_unk(c) / 10.0f);
        h = t * (lbl_8087DCF8 - height) + height;
        height = h * (1.0f + GAMECAMERA_MIN_UNK(0.5f, 2.0f * GAMECAMERA_MAX_UNK(0.0f, MotionFrame_unk(c) - 10.0f) /
                                                      (c->mMotion.fn_80097D7C(0) - 10.0f)));
        dist *= 1.0f - GAMECAMERA_MIN_UNK(0.9f, 2.5f * MotionFrame_unk(c) / c->mMotion.fn_80097D7C(0));
        speed = 1.0f;
        break;
    }
    case 16:
        dist *= 1.0f - GAMECAMERA_MIN_UNK(0.9f, 2.0f * MotionFrame_unk(c) / c->mMotion.fn_80097D7C(0));
        speed = 0.3f;
        break;
    }
    atn::Vector3 look = c->fn_80178088() + front * dist + offset;
    target += (look - target) * speed;
    pos = c->fn_80178088();
    pos.y += height;
    pos += Cross_unk(front, up) * side;
    fn_8038E23C(chara, &m648, &pos, &target);
    mCamera.SetPosition(pos);
    mCamera.SetTarget_unk(target);
    if (lbl_8087F430->fn_80370174(0x65) && chara->mPos.y > 90.0f) {
        mCamera.mFovy = 0.4f * (0.87266463f - mCamera.mFovy) + mCamera.mFovy;
    } else {
        mCamera.mFovy = m7B0.m04;
    }
    mCamera.fn_8004B378();
    fn_80392964(0, 1, 0, 0);
}

// inferred: camera mode at m738.m0C looking at the character (m738.m18 above it); with a camera box of size m30
// the fovy is narrowed to keep that size in view
void GameCamera::fn_80388A88(const CharaTask* chara) {
    mCamera.SetPosition(atn::Vector3(m738.m0C, m738.m10, m738.m14));
    mCamera.SetTarget_unk(const_cast<CharaTask*>(chara)->fn_80178088() + atn::Vector3(0.0f, m738.m18, 0.0f));
    float baseFovy = m738.m04; // inferred: a local (the original loads it before the stores of the target)
    mCamera.mFovy = baseFovy;
    if (mC20 != 0 && mC20->m30 > 0) {
        float dist = PSVECMag(&(mCamera.mPos - mCamera.mTarget));
        float fovy = 2.0f * (float)atan((float)mC20->m30 * (float)tan(m738.m04 / 2.0f) / dist);
        mCamera.mFovy = fovy < m738.m04 ? fovy : m738.m04;
    }
    mCamera.fn_8004B378();
    fn_80392964(0, 1, 0, 0);
}

// inferred: event camera (see fn_8038CD94) kept out of the walls: when the ray from the target to the eye hits,
// the eye is moved to the wall over 10 frames (m880), and back when it stops hitting
void GameCamera::fn_80388C44(const CharaTask* chara) {
    float yaw = atn::DegToRad_unk(m774.m28);
    atn::Vector3 offset(m774.m0C, m774.m10, m774.m14);
    Mtx m;
    PSMTXRotRad(m, 'y', 3.1415927f + yaw);
    PSMTXMultVec(m, &offset, &offset);
    atn::Vector3 target = const_cast<CharaTask*>(chara)->fn_80178088() + offset;
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    Mtx m2;
    PSMTXRotRad(m2, 'x', -m774.m08);
    PSMTXMultVec(m2, &front, &front);
    Mtx m3;
    PSMTXRotRad(m3, 'y', 3.1415927f + yaw);
    PSMTXMultVec(m3, &front, &front);
    atn::Vector3 pos = target + front * m774.m00;
    atn::ColliResult_unk result;
    if (lbl_8087EE98->fn_8004ED34(&result, &target, &pos, 0x80000008, 0, 0)) {
        const atn::Vector3& hit = result.m10;
        pos = hit;
        pos += Negate_unk(front) * 0.1f;
        if (m880 < 10) {
            m880++;
        }
        atn::VecAssign_unk(pos, LerpV_unk(mCamera.mPos, pos, (float)m880 / 10.0f));
    } else {
        if (m880 > 0) {
            m880--;
        }
        atn::VecAssign_unk(pos, LerpV_unk(mCamera.mPos, pos, 1.0f - (float)m880 / 10.0f));
    }
    mCamera.SetPosition(pos);
    mCamera.SetTarget_unk(target);
    mCamera.mFovy = m774.m04;
    mCamera.fn_8004B378();
    fn_80392964(0, 1, 1, 1);
}

// inferred: camera mode at a fixed offset of the character looking at a point in front of it
void GameCamera::fn_80389060(const CharaTask* chara) {
    atn::Vector3 target = chara->mPos;
    atn::Vector3 front(0.0f, 0.0f, 10.0f);
    atn::Matrix3x4 m;
    m.SetRotationY_unk(chara->mRot.y);
    PSMTXMultVec(m.m, &front, &front);
    target += front;
    atn::Vector3 pos = chara->mPos;
    atn::Vector3 offset(0.0f, 35.0f, -20.0f);
    atn::Matrix3x4 m2;
    m2.SetRotationY_unk(chara->mRot.y);
    PSMTXMultVec(m2.m, &offset, &offset);
    pos += offset;
    mCamera.SetPosition(pos);
    mCamera.SetTarget_unk(target);
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 1, 1);
}

// inferred: camera mode 40 beyond the character, on the line from a point 5 below its own position
void GameCamera::fn_80389210(const CharaTask* chara) {
    atn::Vector3 target = chara->mPos;
    atn::Vector3 dir = target - (const_cast<CharaTask*>(chara)->fn_80178088() + atn::Vector3(0.0f, -5.0f, 0.0f));
    atn::Vector3 pos = target + dir.GetNormalize() * 40.0f;
    mCamera.SetPosition(pos);
    mCamera.SetTarget_unk(target);
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 1, 1);
}

// inferred: `v` turned by the yaw of the character
static inline atn::Vector3 TurnedByYaw_unk(const atn::Vector3& v, const CharaTask* chara) {
    Mtx m;
    PSMTXRotRad(m, 'y', chara->mRot.y);
    return TurnedBy_unk(m, v);
}

// inferred: camera mode 30 away behind and above the character, along (0.4, 0.2, 1) turned with it
void GameCamera::fn_803893A0(const CharaTask* chara) {
    atn::Vector3 target = chara->mPos;
    target.y += 20.451f;
    atn::Vector3 d = TurnedByYaw_unk(atn::Vector3(0.4f, 0.2f, 1.0f).GetNormalize(), chara);
    d *= 30.0f;
    atn::Vector3 pos = target - d;
    mCamera.SetPosition(pos);
    mCamera.SetTarget_unk(target);
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 1, 0);
}

// inferred: matrix of a node of the model of a character, by name (an inline: the original copies the character
// before taking &mMotion); name invented
static inline const atn::Matrix3x4* NodeMtxOf_unk(const CharaTask* c, const char* name) {
    const atn::Model* model = &c->mMotion;
    return (const atn::Matrix3x4*)model->GetNodeMtx_unk(model->GetNodeNoByName(name, 0));
}
// inferred: camera mode looking at the hips of the character from 50 above its position
void GameCamera::fn_8038952C(const CharaTask* chara) {
    atn::Vector3 target = NodeMtxOf_unk(chara, "hips")->GetTrans_unk();
    mCamera.SetPosition(const_cast<CharaTask*>(chara)->fn_80178088() + atn::Vector3(0.0f, 50.0f, 0.0f));
    mCamera.SetTarget_unk(target);
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 1, 0);
}

// inferred: fixed camera mode (position m4FC, target m508, fovy m514; turned and moved with the
// character when m518 is set)
void GameCamera::fn_80389678(const CharaTask* chara) {
    atn::Vector3 pos = m4FC;
    atn::Vector3 target = m508;
    if (m518 != 0) {
        Mtx m;
        float rotY = chara->mRot.y;
        PSMTXRotRad(m, 'y', rotY);
        PSMTXMultVec(m, &pos, &pos);
        PSMTXMultVec(m, &target, &target);
        pos += chara->mPos;
        target += chara->mPos;
    }
    mCamera.SetPosition(pos);
    mCamera.SetTarget_unk(target);
    mCamera.mFovy = m514;
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 1, 0);
}

void GameCamera::fn_803897EC(const CharaTask* chara) {
    m8F0 = chara->mMotion.mTracks[0].m08 < 67.0f;
    fn_8037F9AC(chara);
    m8F0 = 0;
}

void GameCamera::fn_80389838(int mode) {
    if (m7FC == mode) {
        return;
    }
    m800 = m7FC;
    m7FC = mode;
    m808 = 0;
    m838 = 0;
    m880 = 0;
    mA0C = 0.0f;
    mA10 = 0.0f;
    mA14 = 0.0f;
    mA18 = 0.0f;
    mA1C = 0.0f;
    lbl_8087F0A8->mInput.m10 = 3;
}

// inferred: applies the depth of field of the current camera box (restores the saved one when it has
// none) and sets m804
void GameCamera::fn_80389884(int mode) {
    if (mC20 != 0 && (mC20->m34 & 1U) == 1) {
        if (mC84 == 0) {
            mC24 = lbl_8087EFA8->mDof;
            lbl_8087EFA8->mDof = mC54;
            mC84 = 1;
        }
    } else if (mC84 != 0) {
        lbl_8087EFA8->mDof = mC24;
        mC84 = 0;
    }
    m804 = mode;
}

// inferred: default mode: when coming from mode 4 with the camera box flag mTarget.m00 (and the character without
// m648) the render camera blends back from the current one (mA20, weight 1 decreased by 0.1); when coming from
// the event camera (mode 10) with its timer m424 running, the default camera is blended from the saved one (at
// once when the two horizontal directions of view differ by more than 45 degrees); m98C is cleared
void GameCamera::fn_80389A00(const CharaTask* chara) {
    if (m800 == 4 && chara->m648 == 0 && mTarget.m00 != 0) {
        fn_80392D2C(&mCamera, 0.1f);
        m800 = m7FC;
        fn_8037EF48(const_cast<CharaTask*>(chara), 1, 1, -1.0f);
        m834 = 0;
        mTarget.m04 = mTarget.m08;
        fn_80392964(1, 1, 1, 1);
    } else if (m800 != 10 || !m424.fn_803829C0()) {
        if ((unsigned int)(m800 - 13) > 2 && (unsigned int)(m800 - 10) > 1 && m800 != 2) {
            fn_8037EF48(const_cast<CharaTask*>(chara), 1, 1, -1.0f);
            m800 = m7FC;
        } else {
            m800 = m7FC;
        }
        m834 = 0;
        fn_8037F9AC(chara);
    } else {
        if (m808 == 0) {
            m80C = mCamera.mPos;
            m818 = mCamera.mTarget;
            m830 = mCamera.mFovy;
        }
        m834 = 0;
        fn_8037F9AC(chara);
        m424.fn_803829D4();
        float t = 1.0f - m424.mTime;
        if (m424.mTime < m424.mStep) {
            m424.mActive = 0;
        }
        atn::Vector3 a = mCamera.mPos - mCamera.mTarget;
        a.y = 0.0f;
        if (PSVECSquareMag(&a) > 0.0f) {
            PSVECNormalize(&a, &a);
        }
        atn::Vector3 b = m80C - m818;
        b.y = 0.0f;
        if (PSVECSquareMag(&b) > 0.0f) {
            PSVECNormalize(&b, &b);
        }
        if (PSVECDotProduct(&a, &b) < 0.70710677f) {
            m424.mActive = 0;
            t = 1.0f;
        }
        float fovy = mCamera.mFovy;
        mCamera.SetPosition(LerpV_unk(m80C, mCamera.mPos, t));
        mCamera.SetTarget_unk(LerpV_unk(m818, mCamera.mTarget, t));
        mCamera.mFovy = fn_800F8524(m830, fovy, t);
        mCamera.fn_8004B378();
        fn_80392964(1, 1, 1, 1);
    }
    for (int i = 0; i < 8; i++) {
        m98C[i].x = m98C[i].y = m98C[i].z = 0.0f;
    }
}

void GameCamera::fn_8038A1B8(const CharaTask* chara) {
    m8EC = 1;
    m800 = m7FC;
    m834 = 0;
    m7F4 = 0;
    fn_80382A1C(chara);
}

void GameCamera::fn_8038A1D8(const CharaTask* chara) {
    if (m800 == 9) {
        m8EC = 1;
    }
    m800 = m7FC;
    m834 = 0;
}

// inferred: camera at the head of the character (m558.m10 above it) looking m558.m00 in front of it, with the fovy m558.m04;
// blended in 5 frames from the saved camera
void GameCamera::fn_8038A200(const CharaTask* chara) {
    atn::Vector3 pos = mCamera.mPos;
    atn::Vector3 target = mCamera.mTarget;
    float fovy = mCamera.mFovy;
    if (m808 == 0) {
        m80C = pos;
        m818 = target;
        m830 = fovy;
    }
    atn::Vector3 eye = chara->mPos;
    atn::Vector3 offset(0.0f, m558.m10, 0.0f);
    atn::Matrix3x4 m;
    m.SetRotationY_unk(chara->mRot.y);
    PSMTXMultVec(m.m, &offset, &offset);
    eye += offset;
    offset.Set_unk(0.0f, m558.m10, m558.m00);
    PSMTXMultVec(m.m, &offset, &offset);
    atn::Vector3 look = offset + eye;
    pos = LerpV_unk(m80C, eye, (float)m808 / 5.0f);
    target = LerpV_unk(m818, look, (float)m808 / 5.0f);
    mCamera.SetPosition(pos);
    mCamera.SetTarget_unk(target);
    mCamera.mFovy = ((float)m808 / 5.0f) * (m558.m04 - m830) + m830;
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 0, 0);
    if (++m808 > 5) {
        m80C = pos;
        m818 = target;
        m800 = m7FC;
        m808 = 0;
    }
    m834 = 0;
}


// inferred: camera of the ledge (CharaTask::mC14-mC44): looks along the wall from m594.m00 away, turned by
// m594.m08 and moved sideways by up to m594.m0C towards the free ends of the ledge; blended from the saved camera
// in 15 frames (5 from the sub mode 3)
void GameCamera::fn_8038A5F0(const CharaTask* chara) {
    int frames = 15;
    if (m800 == 3) {
        frames = 5;
    }
    if (m808 == 0) {
        if (m800 == 3) {
            m884 = mCamera.mPos;
            m890 = mCamera.mTarget;
        }
        m80C = mCamera.mPos;
        m818 = mCamera.mTarget;
        m830 = mCamera.mFovy;
        m96C = 0.0f;
        m970 = 0.0f;
        m7F4 = 0;
    }
    if (lbl_8087F0A8->mPlayer.mAlwaysBirdview != 0) {
        m800 = m7FC;
        m808 = 0;
        m834 = 0;
        return;
    }
    atn::Vector3 side = Cross_unk(chara->mC14, atn::Vector3(0.0f, 1.0f, 0.0f));
    side.Normalize_unk();
    atn::Vector3 rot = side.ToRotation_unk();
    float offset = 0.0f;
    rot.x += m594.m08;
    unsigned int flags = chara->mC44;
    float length = (chara->mC20 - chara->mC2C).Length_unk();
    float start = (chara->mPos - chara->mC20).Length_unk();
    float end = (chara->mPos - chara->mC2C).Length_unk();
    float t = start / length;
    t = 1.0f < t ? 1.0f : t;
    if ((flags & 1) == 1) {
        if ((flags & 2) == 2) {
            offset = fn_800F8524(-m594.m0C, m594.m0C, t);
        } else {
            offset = t * (lbl_8087DCFC - -m594.m0C) + -m594.m0C;
        }
    } else if ((flags & 2) == 2) {
        offset = t * (m594.m0C - lbl_8087DD00) + lbl_8087DD00;
    }
    float height = m594.m10;
    if (chara->mFlag30) {
        height -= m594.m18;
    }
    atn::Vector3 target = chara->mPos;
    target.y += height;
    target.x += offset * (float)cos(rot.y);
    target.z += -offset * (float)sin(rot.y);
    atn::Vector3 eye(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 m = fn_800109E0(rot);
    PSMTXMultVec(m.m, &eye, &eye);
    eye *= -m594.m00;
    eye += target;
    float fovy = m594.m04;
    float k = 0.5f * (1.0f + (float)sin(3.1415927f * ((float)m808 / (float)frames) - 1.5707964f));
    eye = LerpV_unk(m80C, eye, k);
    target = LerpV_unk(m818, target, k);
    float angle = k * (fovy - m830) + m830;
    fn_8038E23C(chara, &m594, &eye, &target);
    mCamera.SetPosition(eye);
    mCamera.SetTarget_unk(target);
    mCamera.mFovy = angle;
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 1, 1);
    if (++m808 > frames) {
        m80C = eye;
        m818 = target;
        m800 = m7FC;
        m808 = 0;
    }
    m834 = 0;
}

void GameCamera::fn_8038AEF0(const atn::Vector3* pos, const atn::Vector3* target, const CharaTask* chara,
                             int collide, float fovy, float t) {
    atn::Vector3 eye = LerpV_unk(m80C, *pos, t);
    atn::Vector3 look = LerpV_unk(m818, *target, t);
    float angle = t * (fovy - m830) + m830;
    if (collide) {
        fn_8038E540(chara, &m648, &eye, &look, &chara->mPos);
    }
    atn::Vector3 d = look - eye;
    if (d.x * d.x + d.z * d.z < 1.0f) {
        atn::Vector3 h(d.x, 0.0f, d.z);
        if (PSVECSquareMag(&h) < 0.0001f) {
            h.Set_unk(0.0f, 0.0f, 1.0f);
        } else {
            PSVECNormalize(&h, &h);
        }
        look += h;
    }
    mCamera.SetPosition(eye);
    mCamera.SetTarget_unk(look);
    mCamera.mFovy = angle;
    mCamera.fn_8004B378();
}

// inferred: kind of an equipment id (its tens, 0-99)
static inline int EquipKind_unk(int id) {
    return id % 1000 / 10;
}

// inferred: camera behind the hips of the character (offset m874, zoomed by mC1C while the global flag 0x6A
// says so), blended in 5 frames through fn_8038AEF0; with mFlag14 clear it uses the fixed m884/m890
void GameCamera::fn_8038B148(const CharaTask* chara) {
    if (m808 == 0) {
        m80C = mCamera.mPos;
        m818 = mCamera.mTarget;
        m830 = mCamera.mFovy;
        float x = -m5D0.m0C;
        float y = m5D0.m10;
        if (((CharaTask*)chara)->fn_8038B648() == 2 || (((CharaTask*)chara)->fn_8038B648() == 3 && chara->mFlag29)) {
            x = -x - 0.5f;
        }
        m874.x = x;
        m874.y = y;
        m874.z = 0.0f;
        int id = chara->m50;
        if ((unsigned int)(id - 700013) <= 7 || (unsigned int)(id - 700022) <= 1) {
            m874.x = m874.x > 0.0f ? 6.5f : -6.5f;
        } else if (chara->m680[0] != 0 && EquipKind_unk(chara->m680[0]->m004) == 8) {
            m874.x = m874.x > 0.0f ? 6.5f : -6.5f;
        }
    }
    float fovy = m5D0.m04;
    atn::Vector3 pos;
    atn::Vector3 target;
    if (!chara->mFlag14) {
        const atn::Vector3& at = m884;
        const atn::Vector3& look = m890;
        pos = at;
        target = look;
    } else {
        float ox = m874.x;
        float oy = m874.y;
        atn::Vector3 hips = NodeMtxOf_unk(chara, "hips")->GetTrans_unk();
        atn::Vector3 offset(ox, oy, m5D0.m14);
        float speed = -2.0f;
        if (lbl_8087F430 != 0 && lbl_8087F430->fn_80370174(0x6A)) {
            speed = 2.0f;
        }
        mC1C += speed;
        mC1C = MIN(MAX(0.0f, mC1C), 10.0f);
        offset.z += mC1C;
        Mtx m;
        PSMTXRotRad(m, 'y', chara->mRot.y);
        PSMTXMultVec(m, &offset, &offset);
        atn::VecAssign_unk(pos, offset + hips);
        offset.Set_unk(ox, oy, m5D0.m00);
        PSMTXMultVec(m, &offset, &offset);
        atn::VecAssign_unk(target, offset + hips);
        target.y += m5D0.m18;
    }
    fn_8038AEF0(&pos, &target, chara, 0, fovy, (float)m808 / 5.0f);
    fn_80392964(1, 1, 0, 0);
    if (++m808 > 5) {
        m80C = pos;
        m818 = target;
        m800 = m7FC;
        m838 = 0;
        m83C = 6;
        m808 = 0;
        const atn::Model* model = &chara->mMotion;
        const atn::Matrix3x4* node =
            (const atn::Matrix3x4*)model->GetNodeMtx_unk(model->GetNodeNoByName("hips", 0));
        atn::VecAssign_unk(m9F8, node->GetTrans_unk());
    }
    m834 = 0;
    m860 = 0;
}

// inferred: aim camera mode: over the shoulder of the character (offset m874 from m60C.m0C/m60C.m10/m60C.m14, set by the
// character type and the weapon; zoomed by mC1C while the global flag 0x6A says so) looking m60C.m00 in front of it,
// blended in 5 frames through fn_8038AEF0. Coming from mode 3 it keeps looking at the point the previous
// camera was aiming at (m890: hit of a ray of 800 along its view)
void GameCamera::fn_8038B650(const CharaTask* chara) {
    if (m808 == 0) {
        if (m800 == 3) {
            atn::Vector3 dir = ViewDir_unk(m1F4);
            atn::Vector3 from = m1F4.mPos;
            atn::Vector3 point = m1F4.mTarget;
            atn::ColliResult_unk result;
            if (lbl_8087EE98->fn_8004ED34(&result, &from, &(from + dir * 800.0f), 4, &chara->mColli, 0)) {
                point = result.m04;
            } else {
                point = from + dir * 800.0f;
            }
            m890 = point;
            if (m874.x < 0.0f) {
                m874.x = -m60C.m0C;
            } else {
                m874.x = m60C.m0C;
            }
            m874.y = m60C.m10;
        } else {
            m874.x = -m60C.m0C;
            m874.y = m60C.m10;
        }
        m874.z = m60C.m14;
        if (!chara->mFlag6) {
            m874.x = m874.x > 0.0f ? 10.0f : -10.0f;
            m874.y = 18.0f;
            m874.z -= 20.0f;
        } else {
            switch (chara->m50) {
            case 700013:
            case 700014:
            case 700015:
            case 700016:
            case 700017:
            case 700018:
            case 700019:
            case 700020:
                m874.x = m874.x > 0.0f ? 7.0f : -7.0f;
                break;
            case 700022:
                m874.x = m874.x > 0.0f ? 6.0f : -6.0f;
                m874.y += 10.0f;
                break;
            case 700023:
                m874.x = 3.0f;
                m874.y += 12.0f;
                break;
            default:
                if (chara->m680[0] != 0 && EquipKind_unk(chara->m680[0]->m004) == 8) {
                    m874.x = m874.x > 0.0f ? 6.5f : -6.5f;
                }
                break;
            }
        }
        m80C = mCamera.mPos;
        m818 = mCamera.mTarget;
        m830 = mCamera.mFovy;
    }
    float ox = m874.x;
    float oy = m874.y;
    if (chara->mFlag6 && chara->m674 >= 0) {
        oy -= m60C.m18;
    }
    atn::Vector3 offset(ox, oy, m874.z);
    float speed = -2.0f;
    if (lbl_8087F430 != 0 && lbl_8087F430->fn_80370174(0x6A)) {
        speed = 2.0f;
    }
    mC1C += speed;
    mC1C = MIN(MAX(0.0f, mC1C), 10.0f);
    offset.z += mC1C;
    Mtx m;
    PSMTXRotRad(m, 'y', chara->mRot.y);
    PSMTXMultVec(m, &offset, &offset);
    atn::Vector3 pos = offset + chara->mPos;
    offset.Set_unk(ox, oy, m60C.m00);
    PSMTXMultVec(m, &offset, &offset);
    atn::Vector3 target = offset + chara->mPos;
    float fovy = !chara->mFlag6 ? 1.0471976f : m60C.m04;
    if (m800 == 3) {
        float dist = (target - pos).Length_unk();
        atn::Vector3 dir = (m890 - pos).GetNormalize();
        atn::VecAssign_unk(target, dir * dist + pos);
    }
    fn_8038AEF0(&pos, &target, chara, 0, fovy, (float)m808 / 5.0f);
    fn_80392964(1, 1, 0, 0);
    if (++m808 > 5) {
        m80C = pos;
        atn::VecAssign_unk(m818, target);
        m800 = m7FC;
        m838 = 0;
        m83C = 6;
        m808 = 0;
    }
    m834 = 0;
    m860 = 0;
}

// inferred: field of view of a camera parameter set (name invented)
static inline float FovyOf_unk(const GameCameraParam_unk& param) {
    return param.m04;
}

// inferred: side camera mode: from beside the character (m648.m0C to the side, m648.m10 up, m648.m14 behind its target
// mF6C, or halfway to it), blended in 15 frames; then back to the sub mode with m83C = 6
void GameCamera::fn_8038BD78(const CharaTask* chara) {
    if (m808 == 0) {
        m80C = mCamera.mPos;
        m818 = mCamera.mTarget;
        m830 = mCamera.mFovy;
    }
    const atn::Vector3& up = mCamera.mUp;
    const atn::Vector3& head = HeadOf_unk(chara);
    atn::Vector3 point = head;
    if (SideHalf_unk(lbl_8087F0A8) == 0) {
        point = (head + chara->mPos) * 0.5f;
    }
    atn::Vector3 target = point;
    atn::Vector3 dir = target - chara->mPos;
    PSVECNormalize(&dir, &dir);
    atn::Vector3 pos = chara->mPos + dir * m648.m14;
    pos.y += m648.m10;
    float side = m648.m0C;
    pos += Cross_unk(dir, up) * side;
    fn_8038AEF0(&pos, &target, chara, 1, FovyOf_unk(m648), (float)m808 / 15.0f);
    fn_80392964(0, 1, 0, 0);
    if (++m808 > 15) {
        m80C = pos;
        m818 = target;
        m800 = m7FC;
        m838 = 0;
        m83C = 6;
        m808 = 0;
    }
    m834 = 0;
}

// inferred: camera going to the tactical view: m684.m00 behind the point m8A4 (plus the offset m690) turned by
// the pitch m684.m08 and the yaw -m8A0, looking at m8A4; blended with an eased curve in 45 frames (10 without the
// field or in its states 7 and 14); then back to the sub mode with m83C = 6
void GameCamera::fn_8038C070(const CharaTask* chara) {
    int frames = 45;
    if (lbl_8087F430 == 0 || lbl_8087F430->m54E4 == 7 || lbl_8087F430->m54E4 == 14) {
        frames = 10;
    }
    if (m808 == 0) {
        m80C = mCamera.mPos;
        m818 = mCamera.mTarget;
        m830 = mCamera.mFovy;
    }
    atn::Vector3 pos(0.0f, 0.0f, -m684.m00);
    atn::Matrix3x4 m = RotXY_unk(m684.m08, -m8A0);
    PSMTXMultVec(m.m, &pos, &pos);
    pos += atn::Vector3(m684.m0C, m684.m10, m684.m14);
    pos += m8A4;
    float t = (1.0f - (float)cos(3.1415927f * (float)m808 / (float)frames)) / 2.0f;
    atn::Vector3 eye = LerpV_unk(m80C, pos, t);
    atn::Vector3 look = LerpV_unk(m818, m8A4, t);
    float fovy = t * (m684.m04 - m830) + m830;
    if (m8E4 != 0) {
        fn_8038E9B0(chara, &m684, &eye, &look, &look);
    }
    if (eye.x == look.x && eye.z == look.z) {
        eye.x += 0.1f;
    }
    mCamera.SetPosition(eye);
    mCamera.SetTarget_unk(look);
    mCamera.mFovy = fovy;
    mCamera.fn_8004B378();
    fn_80392964(0, 1, 0, 0);
    if (++m808 > frames) {
        m80C = eye;
        m818 = look;
        m868 = look;
        m800 = m7FC;
        m838 = 0;
        m83C = 6;
        m808 = 0;
    }
    m834 = 0;
}

// inferred: low camera beside the character (50 above it, m648.m0C to the side) looking at 12 above it; the target and
// the fovy (m7B0.m04) are blended in 10 frames; then back to the sub mode with m83C = 6. The eye position is
// computed but not used
void GameCamera::fn_8038C5B0(const CharaTask* chara) {
    if (m808 == 0) {
        m80C = mCamera.mPos;
        m818 = mCamera.mTarget;
        m830 = mCamera.mFovy;
        m890 = chara->mF6C;
    }
    atn::Vector3 pos = mCamera.mPos;
    atn::Vector3 target = mCamera.mTarget;
    atn::Vector3 up = mCamera.mUp;
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 m;
    m.SetRotationY_unk(chara->mRot.y);
    PSMTXMultVec(m.m, &front, &front);
    front = Negate_unk(front);
    pos = chara->mPos;
    float height = 50.0f;
    pos.y += height;
    float side = m648.m0C;
    pos += Cross_unk(front, up) * side;
    target = chara->mPos;
    target.y += 12.0f;
    float t = MIN(1.0f, (float)m808 / 10.0f);
    atn::VecAssign_unk(target, LerpV_unk(m818, target, t));
    mCamera.SetTarget_unk(target);
    float t2 = MIN(1.0f, (float)m808 / 10.0f);
    mCamera.mFovy = t2 * (m7B0.m04 - m830) + m830;
    mCamera.fn_8004B378();
    fn_80392964(0, 1, 0, 0);
    if (++m808 > 10) {
        m800 = m7FC;
        m838 = 0;
        m83C = 6;
        m808 = 0;
    }
    m834 = 0;
}


// inferred: blends from the current camera back to the box camera of fn_80388A88 while the timer m424 runs (at
// once when the two horizontal directions of view differ by more than 45 degrees)
void GameCamera::fn_8038C928(const CharaTask* chara) {
    float t = 1.0f;
    m80C = mCamera.mPos;
    m818 = mCamera.mTarget;
    m830 = mCamera.mFovy;
    if (m424.fn_803829C0()) {
        m424.fn_803829D4();
        t = 1.0f - m424.mTime;
        if (m424.mTime < m424.mStep) {
            m424.mActive = 0;
        }
    }
    atn::Vector3 pos(m738.m0C, m738.m10, m738.m14);
    atn::Vector3 target = const_cast<CharaTask*>(chara)->fn_80178088() + atn::Vector3(0.0f, m738.m18, 0.0f);
    float fovy = m738.m04;
    if (mC20 != 0 && mC20->m30 > 0) {
        float dist = PSVECMag(&(pos - target));
        fovy = 2.0f * (float)atan((float)mC20->m30 * (float)tan(m738.m04 / 2.0f) / dist);
        fovy = fovy < m738.m04 ? fovy : m738.m04;
    }
    atn::Vector3 a = pos - target;
    a.y = 0.0f;
    if (PSVECSquareMag(&a) > 0.0f) {
        PSVECNormalize(&a, &a);
    }
    atn::Vector3 b = m80C - m818;
    b.y = 0.0f;
    if (PSVECSquareMag(&b) > 0.0f) {
        PSVECNormalize(&b, &b);
    }
    if (PSVECDotProduct(&a, &b) < 0.70710677f) {
        t = 1.0f;
    }
    m808++;
    if (t >= 1.0f) {
        m800 = m7FC;
        m838 = 0;
        m83C = 6;
        m808 = 0;
    }
    mCamera.SetPosition(LerpV_unk(m80C, pos, t));
    mCamera.SetTarget_unk(LerpV_unk(m818, target, t));
    mCamera.mFovy = fn_800F8524(m830, fovy, t);
    mCamera.fn_8004B378();
    fn_80392964(0, 1, 0, 0);
}

// inferred: event camera at m774.m0C from the head of the character (turned by m774.m28 degrees, facing it), looking
// m774.m00 away with the pitch m774.m08 and the fovy m774.m04; blended with an eased curve while the timer m424 runs
// the pitch rotation goes through RotRad_unk (with the direct call the head + offset sum is scheduled against
// the stores of the front vector)
// inferred: PSMTXRotRad through an inline (the pitch is negated before the call); name invented
static inline void RotRad_unk(Mtx m, char axis, float rad) { PSMTXRotRad(m, axis, rad); }
void GameCamera::fn_8038CD94(const CharaTask* chara) {
    if (m808 == 0) {
        m80C = mCamera.mPos;
        m818 = mCamera.mTarget;
        m830 = mCamera.mFovy;
    }
    float yaw = atn::DegToRad_unk(m774.m28);
    atn::Vector3 offset(m774.m0C, m774.m10, m774.m14);
    Mtx m;
    PSMTXRotRad(m, 'y', 3.1415927f + yaw);
    PSMTXMultVec(m, &offset, &offset);
    atn::Vector3 target = const_cast<CharaTask*>(chara)->fn_80178088() + offset;
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    Mtx m2;
    RotRad_unk(m2, 'x', -m774.m08);
    PSMTXMultVec(m2, &front, &front);
    Mtx m3;
    PSMTXRotRad(m3, 'y', 3.1415927f + yaw);
    PSMTXMultVec(m3, &front, &front);
    atn::Vector3 pos = target + front * m774.m00;
    float t = 1.0f;
    if (m424.fn_803829C0()) {
        m424.fn_803829D4();
        t = (1.0f - (float)cos(3.1415927f * (1.0f - m424.mTime))) / 2.0f;
        if (m424.mTime < m424.mStep) {
            m424.mActive = 0;
        }
    }
    mCamera.SetPosition(LerpV_unk(m80C, pos, t));
    mCamera.SetTarget_unk(LerpV_unk(m818, target, t));
    mCamera.mFovy = fn_800F8524(m830, m774.m04, t);
    mCamera.fn_8004B378();
    fn_80392964(0, 1, 1, 1);
    m808++;
    if (t >= 1.0f) {
        m800 = m7FC;
        m838 = 0;
        m83C = 6;
        m808 = 0;
    }
    m834 = 0;
}

// inferred: blends in 30 frames from the saved camera to the camera of fn_80389060 (eye 35 up and 20 behind
// the character, looking 10 in front of it); then back to the sub mode with m83C = 6
void GameCamera::fn_8038D1C0(const CharaTask* chara) {
    if (m808 == 0) {
        m80C = mCamera.mPos;
        m818 = mCamera.mTarget;
        m830 = mCamera.mFovy;
    }
    atn::Vector3 target = chara->mPos;
    atn::Vector3 front(0.0f, 0.0f, 10.0f);
    atn::Matrix3x4 m;
    float rotY = chara->mRot.y;
    m.SetRotationY_unk(rotY);
    PSMTXMultVec(m.m, &front, &front);
    target += front;
    target = LerpV_unk(m818, target, ((float)m808 / 30.0f));
    atn::Vector3 pos = chara->mPos;
    atn::Vector3 offset(0.0f, 35.0f, -20.0f);
    atn::Matrix3x4 m2;
    m2.SetRotationY_unk(chara->mRot.y);
    PSMTXMultVec(m2.m, &offset, &offset);
    pos += offset;
    pos = LerpV_unk(m80C, pos, ((float)m808 / 30.0f));
    mCamera.SetPosition(pos);
    mCamera.SetTarget_unk(target);
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 0, 0);
    if (++m808 > 30) {
        m800 = m7FC;
        m838 = 0;
        m83C = 6;
        m808 = 0;
    }
    m834 = 0;
}

// inferred: blends in 10 frames to a camera 40 behind the target (the character) along the line from the point
// 5 under its head (the direction is taken from the unblended target); then back to the sub mode with m83C = 6
void GameCamera::fn_8038D4D4(const CharaTask* chara) {
    if (m808 == 0) {
        m80C = mCamera.mPos;
        m818 = mCamera.mTarget;
        m830 = mCamera.mFovy;
    }
    atn::Vector3 target = chara->mPos;
    atn::Vector3 d = target - (const_cast<CharaTask*>(chara)->fn_80178088() + atn::Vector3(0.0f, -5.0f, 0.0f));
    target = LerpV_unk(m818, target, (float)m808 / 10.0f);
    atn::Vector3 pos = target + d.GetNormalize() * 40.0f;
    atn::VecAssign_unk(pos, LerpV_unk(m80C, pos, ((float)m808 / 10.0f)));
    mCamera.SetPosition(pos);
    mCamera.SetTarget_unk(target);
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 0, 0);
    if (++m808 > 10) {
        m800 = m7FC;
        m838 = 0;
        m83C = 6;
        m808 = 0;
    }
    m834 = 0;
}

// inferred: blends in 23 frames to a camera 30 away from the target (20.451 above the character) along a
// fixed direction turned with the character; then back to the sub mode with m83C = 6
void GameCamera::fn_8038D854(const CharaTask* chara) {
    if (m808 == 0) {
        m80C = mCamera.mPos;
        m818 = mCamera.mTarget;
        float fovy = mCamera.mFovy;
        m824 = m818 - m80C;
        m830 = fovy;
    }
    atn::Vector3 target = chara->mPos;
    target.y += 20.451f;
    atn::Vector3 back = TurnedByYaw_unk(atn::Vector3(0.4f, 0.2f, 1.0f).GetNormalize(), chara);
    back *= 30.0f;
    atn::Vector3 pos = target - back;
    target = LerpV_unk(m818, target, ((float)m808 / 23.0f));
    atn::VecAssign_unk(pos, LerpV_unk(m80C, pos, (float)m808 / 23.0f));
    mCamera.SetPosition(pos);
    mCamera.SetTarget_unk(target);
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 0, 0);
    if (++m808 > 23) {
        m800 = m7FC;
        m838 = 0;
        m83C = 6;
        m808 = 0;
    }
    m834 = 0;
}

// inferred: one frame of the "hips" camera after saving the current camera in m80C-m830; then goes back
// to the sub mode with m83C = 6
void GameCamera::fn_8038DBE4(const CharaTask* chara) {
    if (m808 == 0) {
        m80C = mCamera.mPos;
        m818 = mCamera.mTarget;
        float fovy = mCamera.mFovy;
        m824 = m818 - m80C;
        m830 = fovy;
    }
    atn::Vector3 target = NodeMtxOf_unk(chara, "hips")->GetTrans_unk();
    atn::Vector3 pos = const_cast<CharaTask*>(chara)->fn_80178088() + atn::Vector3(0.0f, 50.0f, 0.0f);
    mCamera.SetPosition(pos);
    mCamera.SetTarget_unk(target);
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 0, 0);
    if (++m808 > 1) {
        m800 = m7FC;
        m838 = 0;
        m83C = 6;
        m808 = 0;
    }
    m834 = 0;
}

// inferred: fixed camera mode that keeps the current sub mode as the previous one
void GameCamera::fn_8038DDE0(const CharaTask* chara) {
    m800 = m7FC;
    fn_80389678(chara);
}

// inferred: blends over 30 frames from the camera saved on the first frame to the default mode
static inline atn::Vector3 LerpPosV_unk(const atn::Vector3& a, const atn::Vector3& b, float t) { return (b - a) * t + a; } // inferred: name invented
static inline float LerpFovy_unk(float a, float b, float t) { return t * (b - a) + a; } // inferred: name invented
void GameCamera::fn_8038DF5C(const CharaTask* chara) {
    if (m808 == 0) {
        m80C = mCamera.mPos;
        m818 = mCamera.mTarget;
        m830 = mCamera.mFovy;
    }
    m834 = 0;
    m8F0 = 1;
    fn_8037F9AC(chara);
    m8F0 = 0;
    float t = (float)m808 / 30.0f;
    float k = 0.5f * (1.0f + (float)sin(3.1415927f * t - 1.5707964f));
    float fovy = mCamera.mFovy;
    atn::Vector3 pos = LerpPosV_unk(m80C, mCamera.mPos, k);
    atn::Vector3 target = LerpPosV_unk(m818, mCamera.mTarget, k);
    mCamera.SetPosition(pos);
    mCamera.SetTarget_unk(target);
    mCamera.mFovy = k * (fovy - m830) + m830;
    mCamera.fn_8004B378();
    fn_80392964(1, 1, 1, 1);
    if (++m808 >= 30) {
        m800 = m7FC;
        m838 = 0;
        m83C = 6;
        m808 = 0;
    }
}



// inferred: pulls the eye in front of the walls between the character and the eye: the hit point is pushed off the
// wall and swept as a sphere; while it keeps hitting (m89C, up to 8 frames) the eye is blended to it
void GameCamera::fn_8038E23C(const CharaTask* chara, const GameCameraParam_unk* param, atn::Vector3* pos,
                             atn::Vector3* target) {
    if (param->m38 == 0) {
        return;
    }
    atn::Vector3 to = *pos;
    float h = param->m10;
    atn::Vector3 from = chara->mPos;
    float y = from.y;
    from.y = y + h;
    if (m7FC == 2 && chara->mFlag30) {
        from.y -= param->m18;
    }
    atn::ColliResult_unk result;
    if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x80000008, 0, 0)) {
        m89C++;
        const atn::Vector3& hit = result.m10;
        atn::Vector3 p = hit;
        p += result.m28;
        atn::Vector3 move(0.0f, 0.0f, 0.0f);
        lbl_8087EE98->fn_8004D388(&result, &p, &move, 0x80000008, 0, 0, 1.0f);
        p = hit;
        if (m89C >= 8) {
            *pos = p;
        } else {
            *pos = LerpV_unk(*pos, p, (float)m89C / 8.0f);
        }
    } else if (m7FC == 2) {
        if (m89C > 8) {
            m89C = 8;
        }
        if (m89C > 0) {
            m89C--;
        }
        if (m89C > 0) {
            *pos = LerpV_unk(*pos, mCamera.mPos, (float)m89C / 8.0f);
        }
    } else {
        m89C = 0;
    }
}

// inferred: keeps the eye out of the walls: on maps with ceilings (MapTask::mEC) the eye is put under the ceiling
// above it, then a ray from the character to the eye (at the same height) pulls it in front of the wall; while it
// keeps hitting (m89C, up to 8 frames) the eye is blended back towards the current camera position
// inferred: the ray ends are shared by both rays and the flags of the second test are declared before the mask
// (register order of the original)
void GameCamera::fn_8038E540(const CharaTask* chara, GameCameraParam_unk* param, atn::Vector3* pos, atn::Vector3* target,
                             const atn::Vector3* charaPos) {
    float radius = lbl_8087F0A8->m08C;
    float height = 30.0f;
    atn::ColliResult_unk result;
    float top = 50.0f + pos->y;
    bool ceiling = false;
    bool map = false;
    if (lbl_8087F430 != 0 && lbl_8087F430->GetCurrentMap() != 0) {
        map = true;
    }
    if (map && lbl_8087F430->GetCurrentMap()->mEC != 0) {
        ceiling = true;
    }
    atn::Vector3 from;
    atn::Vector3 to;
    if (ceiling) {
        from = *charaPos;
        to = *charaPos;
        to.y = 2.0f + pos->y;
        if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x08000000, 0, 0)) {
            atn::Vector3 p = *pos;
            p.y = result.m10.y - 2.0f;
            *pos = p;
            height = MIN(height, pos->y - charaPos->y);
            top = MIN(top, pos->y);
        }
    }
    from = *charaPos;
    to = *pos;
    from.y += height;
    to.y = from.y;
    atn::Vector3 dir = to - from;
    dir.Normalize_unk();
    to += dir * radius;
    bool ceiling2;
    bool map2;
    unsigned int mask = 0x08000000;
    ceiling2 = false;
    map2 = false;
    if (lbl_8087F430 != 0 && lbl_8087F430->GetCurrentMap() != 0) {
        map2 = true;
    }
    if (map2 && lbl_8087F430->GetCurrentMap()->mEC != 0) {
        ceiling2 = true;
    }
    if (!ceiling2) {
        mask = 0x80000008;
    }
    if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, mask, 0, 0)) {
        atn::Vector3 hit = result.m10 - dir * radius;
        hit.y = pos->y;
        atn::Vector3 d = hit - *pos;
        hit.y += MIN(20.0f, PSVECMag(&d));
        hit.y = MIN(top, hit.y);
        *pos = hit;
        m89C++;
    } else {
        m89C--;
    }
    m89C = MIN(8, MAX(0, m89C));
    if (m89C > 0) {
        *pos = LerpV_unk(*pos, mCamera.mPos, 0.5f * ((float)m89C / 8.0f));
    }
}

static inline float EyeRadius_unk(const GameConfig_unk* config) { return config->m08C; } // inferred: name invented
static inline void AddHeight_unk(atn::Vector3* p, float h) { p->y += h; } // inferred: name invented
// inferred: keeps the eye out of the walls for the bird view (fn_8038C928 and the camera of the default mode): a ray
// from target2 (30 above it, or the collision radius on maps with a ceiling) to the eye at the same height pulls
// the eye in front of the wall; on maps with a ceiling it is tried a second time 10 higher, and while the target
// cannot see the eye (m89C, up to 8 frames) the eye is blended towards the wall
void GameCamera::fn_8038E9B0(const CharaTask* chara, GameCameraParam_unk* param, atn::Vector3* pos,
                             atn::Vector3* target, const atn::Vector3* target2) {
    bool ceiling = false;
    bool map = false;
    if (lbl_8087F430 != 0 && lbl_8087F430->GetCurrentMap() != 0) {
        map = true;
    }
    if (map && lbl_8087F430->GetCurrentMap()->mEC != 0) {
        ceiling = true;
    }
    if (!ceiling) {
        float radius = lbl_8087F0A8->m08C;
        atn::ColliResult_unk result;
        float over = 50.0f;
        float top = over + pos->y;
        atn::Vector3 from = *target2;
        atn::Vector3 to = *pos;
        float up = 30.0f;
        from.y += up;
        to.y = from.y;
        atn::Vector3 dir = to - from;
        PSVECNormalize(&dir, &dir);
        to += dir * radius;
        if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x80000008, 0, 0)) {
            atn::Vector3 hit = result.m10 - dir * radius;
            hit.y = pos->y;
            atn::Vector3 d = hit - *pos;
            hit.y += MIN(20.0f, PSVECMag(&d));
            hit.y = MIN(top, hit.y);
            *pos = hit;
        }
    } else {
        float radius = EyeRadius_unk(lbl_8087F0A8);
        atn::ColliResult_unk result;
        atn::Vector3 from;
        atn::Vector3 to;
        atn::Vector3 seen = *target;
        from = *target2;
        to = *pos;
        AddHeight_unk(&from, radius);
        to.y = from.y;
        atn::Vector3 dir = to - from;
        PSVECNormalize(&dir, &dir);
        to += dir * radius;
        for (int i = 0; i < 2; i++) {
            if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x08000000, 0, 0)) {
                atn::Vector3 hit = result.m10 - dir * radius;
                hit.y = pos->y;
                atn::Vector3 d = hit - *pos;
                hit.y += MIN(20.0f, PSVECMag(&d));
                *pos = hit;
                break;
            }
            from.y += 10.0f;
            to.y = from.y;
        }
        from = *pos;
        to = *target;
        if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x08000000, 0, 0)) {
            const atn::Vector3& hit = result.m10;
            seen = hit;
        }
        from = seen;
        to = *pos;
        if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x08000000, 0, 0)) {
            m89C++;
            atn::Vector3 p = result.m10;
            if (m89C < 8) {
                p = LerpV_unk(*pos, p, (float)m89C / 8.0f);
            }
            *pos = p;
        } else {
            m89C = 0;
        }
    }
}

// inferred: sets the parameters of a camera mode (read from the camera csv of the map by fn_8037E12C)
void GameCamera::fn_8038EF94(const GameCameraParam_unk* param, int mode) {
    switch (mode) {
    case 0:
        m51C = *param;
        break;
    case 2:
        m594 = *param;
        break;
    case 3:
        m5D0 = *param;
        break;
    case 4:
        m60C = *param;
        break;
    case 1:
        m558 = *param;
        break;
    case 5:
        m648 = *param;
        break;
    case 8:
        m6C0 = *param;
        break;
    case 9:
        m6FC = *param;
        break;
    case 6:
        m684 = *param;
        break;
    case 10:
        m738 = *param;
        lbl_8087F0A8->mInput.m10 = 3;
        break;
    case 11:
        if (m7FC == mode) {
            m800 = 0;
            m808 = 0;
        }
        m774 = *param;
        break;
    }
}

// ---- fn_8038F52C: camera mode from the action of the character (over the inlining budget: the accessors
// are weak copies) ----
// inferred: accessors of the character and of the singletons (weak copies; C names: the method names are
// unknown)
extern "C" inline int fn_80267B20(CharaTask* chara) {
    return chara->m55C;
}
extern "C" inline int fn_80267B28(CharaTask* chara) {
    return chara->m560;
}
extern "C" inline ChaseManager* fn_803903C4() {
    return lbl_8087F098;
}
// inferred: settings (lbl_8087F0A8) and field (lbl_8087F430) accessors of other files
extern "C" GameConfig_unk* fn_800F52F8(); // inferred: returns lbl_8087F0A8
extern "C" GameTask* fn_80121F00(); // inferred: returns lbl_8087F430

inline void GameCamera::fn_80390374() {
    fn_80389838(m804);
}

// inferred: chooses the camera mode from the state (m55C) and the control (m560) of `chara` (GameTask): hanging,
// attacks, special motions; some controls change the parameters of the hips mode (m51C) through m46C
void GameCamera::fn_8038F52C(CharaTask* chara) {
    int set = 0;
    if (m7FC != 6 && m7FC != 19) {
        if (chara->fn_8013C3A8()) {
            if (chara->fn_8038B648()) {
                fn_80389838(3);
            } else {
                fn_80389838(2);
            }
        } else if (chara->fn_801479D8()) {
            fn_80389838(4);
        } else if (fn_80267B20(chara) == 6) {
            switch (fn_80267B28(chara)) {
            case 13:
            case 33:
            case 34:
                fn_80389838(5);
                break;
            case 14: {
                float frame = chara->fn_800F84C8()->GetMotionFrame(0);
                float len = chara->fn_800F84C8()->fn_80097D7C(0);
                GameCameraParam_unk p(m51C);
                p.m00 *= 1.6f;
                p.m04 *= 1.1f;
                p.m08 = atn::DegToRad_unk(25.0f);
                m46C.fn_8037E89C(3, p, 1.0f);
                m46C.mParam.m00 = p.m00;
                set = 1;
                m46C.mParam.m04 = p.m04;
                m46C.mParam.m08 = p.m08;
                fn_80390374();
                fn_8037EF30(0, 0, -1.0f);
                break;
            }
            case 29:
                if (chara->fn_80387540() && chara->fn_80387540()->vf58()) {
                    fn_80389838(4);
                } else {
                    fn_80389838(5);
                }
                break;
            case 30:
            case 31:
                if (chara->fn_80339F6C() && (int)chara->fn_80339F6C()->m02 == 4) {
                    fn_80390374();
                }
                break;
            case 11:
            case 15:
            case 16:
                fn_80389838(7);
                break;
            case 8:
            case 24:
            case 25:
            case 26:
            case 27:
            case 41:
            case 58:
            case 84:
                fn_80390374();
                fn_8037EF30(0, 1, -1.0f);
                break;
            case 23:
                fn_80390374();
                if (chara->fn_80382A00() != 2 || !chara->fn_8015EB2C()) {
                    fn_8037EF30(0, 0, -1.0f);
                }
                break;
            case 40: {
                GameCameraParam_unk p(m51C);
                p.m0C = 0.0f;
                m46C.fn_8037E89C(2, p, 0.1f);
                set = 1;
                fn_80390374();
                fn_8037EF30(0, 0, -1.0f);
                break;
            }
            case 4:
            case 48:
            case 50:
                fn_80390374();
                fn_8037EF30(0, 0, GetCameraConfig_unk(GetSetConfig_unk())->mAttackTurnSpeed);
                break;
            case 113:
            case 115:
                fn_80389838(13);
                break;
            case 76:
                fn_80389838(14);
                break;
            case 77:
                fn_80389838(15);
                break;
            case 81:
                fn_80389838(20);
                fn_8037EF30(1, 1, -1.0f);
                break;
            case 110:
            case 111:
            case 112:
                fn_80390374();
                fn_8037EF30(1, 1, -1.0f);
                break;
            case 9:
            case 10:
            case 95: {
                GameCameraParam_unk p(m51C);
                p.m04 *= 0.7f;
                m46C.fn_8037E89C(3, p, 0.1f);
                set = 1;
                fn_80390374();
                fn_8037EF30(0, 0, -1.0f);
                break;
            }
            case 141: {
                float frame = chara->fn_800F84C8()->GetMotionFrame(0);
                float len = chara->fn_800F84C8()->fn_80097D7C(0);
                GameCameraParam_unk p(m51C);
                if (chara->fn_800F84C8()->fn_80139F2C(0) == 0x16E) {
                    float from = -atn::DegToRad_unk(20.0f);
                    float to = atn::DegToRad_unk(10.0f);
                    if (frame > 33.0f) {
                        p.m08 += fn_800F8524(from, to, GAMECAMERA_MIN_UNK(1.0f, (frame - 23.0f) / 4.0f));
                    } else if (frame > 14.0f) {
                        p.m08 += fn_800F8524(lbl_8087DD04, from, GAMECAMERA_MIN_UNK(1.0f, (frame - 14.0f) / 3.0f));
                    }
                    p.m04 *= 0.7f;
                } else if (chara->fn_800F84C8()->fn_80139F2C(0) == 0x170) {
                    float from = -atn::DegToRad_unk(10.0f);
                    float to = atn::DegToRad_unk(5.0f);
                    if (frame > 33.0f) {
                        p.m08 += fn_800F8524(from, to, GAMECAMERA_MIN_UNK(1.0f, (frame - 23.0f) / 4.0f));
                    } else if (frame > 14.0f) {
                        p.m08 += fn_800F8524(lbl_8087DD08, from, GAMECAMERA_MIN_UNK(1.0f, (frame - 14.0f) / 3.0f));
                    }
                    if (frame > len - 13.0f) {
                        float t = GAMECAMERA_MIN_UNK(1.0f, GAMECAMERA_MAX_UNK(0.0f, (frame - (len - 13.0f)) / 12.0f));
                        p.m0C = fn_800F8524(lbl_8087DD0C, p.m0C, t);
                        p.m34 = fn_800F8524(-atn::DegToRad_unk(7.0f), p.m34, t);
                    } else {
                        float t = GAMECAMERA_MAX_UNK(0.0f, GAMECAMERA_MIN_UNK(1.0f, (frame - 16.0f) / 10.0f));
                        p.m0C = fn_800F8524(p.m0C, lbl_8087DD10, t);
                        p.m34 = fn_800F8524(p.m34, -atn::DegToRad_unk(7.0f), t);
                    }
                    p.m04 *= 0.6f;
                } else {
                    float from = -atn::DegToRad_unk(15.0f);
                    float to = atn::DegToRad_unk(0.0f);
                    if (frame > len - 10.0f) {
                        p.m00 *= fn_800F8524(lbl_8087DD14, lbl_8087DD18,
                                             GAMECAMERA_MIN_UNK(1.0f, GAMECAMERA_MAX_UNK(0.0f, (frame - (len - 10.0f)) / 9.0f)));
                        p.m08 = fn_800F8524(m46C.mParam.m08, p.m08,
                                            GAMECAMERA_MIN_UNK(1.0f, (frame - (len - 10.0f)) / 6.0f));
                    } else if (frame > 33.0f) {
                        p.m08 += fn_800F8524(from, to, GAMECAMERA_MIN_UNK(1.0f, (frame - 23.0f) / 4.0f));
                        p.m00 *= fn_800F8524(lbl_8087DD1C, lbl_8087DD20,
                                             GAMECAMERA_MIN_UNK(1.0f, GAMECAMERA_MAX_UNK(0.0f, (frame - 33.0f) / 5.0f)));
                    } else {
                        p.m08 += fn_800F8524(lbl_8087DD24, from,
                                             GAMECAMERA_MIN_UNK(1.0f, GAMECAMERA_MAX_UNK(0.0f, (frame - 14.0f) / 3.0f)));
                        p.m00 *= fn_800F8524(lbl_8087DD28, lbl_8087DD2C,
                                             GAMECAMERA_MIN_UNK(1.0f, GAMECAMERA_MAX_UNK(0.0f, frame / 5.0f)));
                    }
                }
                m46C.fn_8037E89C(3, p, 0.1f);
                m46C.mParam.m08 = GAMECAMERA_MAX_UNK(-atn::DegToRad_unk(25.0f), p.m08);
                set = 1;
                m46C.mParam.m04 = p.m04;
                m46C.mParam.m00 = p.m00;
                m46C.mParam.m0C = p.m0C;
                m46C.mParam.m34 = p.m34;
                fn_80390374();
                fn_8037EF30(0, 1, -1.0f);
                break;
            }
            case 121: {
                GameCameraParam_unk p(m51C);
                p.m00 = 45.0f;
                p.m28 = 0.3f;
                p.m0C = 25.0f;
                p.m10 = 10.0f;
                m46C.fn_8037E89C(3, p, 0.1f);
                set = 1;
                fn_80390374();
                break;
            }
            case 138: {
                GameCameraParam_unk p(m51C);
                p.m00 = 45.0f;
                p.m28 = 0.3f;
                p.m0C = 25.0f;
                p.m10 = 10.0f;
                m46C.fn_8037E89C(3, p, 0.1f);
                set = 1;
                fn_80390374();
                break;
            }
            case 132: {
                GameCameraParam_unk p(m51C);
                if (chara->fn_800F84C8()->GetMotionFrame(0) < 22.0f) {
                    p.m00 *= 0.6f;
                } else if (chara->fn_800F84C8()->GetMotionFrame(0) > 41.0f) {
                    p.m00 *= GAMECAMERA_MAX_UNK(1.0f, 1.2f - 0.03f * (chara->fn_800F84C8()->GetMotionFrame(0) - 41.0f));
                } else {
                    p.m00 *= GAMECAMERA_MIN_UNK(1.2f, 0.15f * (chara->fn_800F84C8()->GetMotionFrame(0) - 22.0f) + 0.6f);
                }
                m46C.fn_8037E89C(3, p, 0.1f);
                m46C.mParam.m00 = p.m00;
                set = 1;
                m46C.mParam.m0C = p.m0C;
                fn_80390374();
                fn_8037EF30(0, 0, -1.0f);
                break;
            }
            case 139: {
                GameCameraParam_unk p(m51C);
                if (chara->fn_800F84C8()->GetMotionFrame(0) > chara->fn_800F84C8()->fn_80097D7C(0) - 8.0f) {
                    p.m00 *= fn_800F8524(lbl_8087DD30, lbl_8087DD34,
                                         GAMECAMERA_MIN_UNK(1.0f, (chara->fn_800F84C8()->GetMotionFrame(0) -
                                                                   (chara->fn_800F84C8()->fn_80097D7C(0) - 8.0f)) /
                                                                      8.0f));
                } else {
                    p.m00 *= 0.6f;
                }
                m46C.fn_8037E89C(3, p, 0.1f);
                m46C.mParam.m00 = p.m00;
                set = 1;
                m46C.mParam.m0C = p.m0C;
                fn_80390374();
                fn_8037EF30(0, 0, -1.0f);
                break;
            }
            case 129:
                break;
            default:
                fn_80390374();
                break;
            }
        } else if (fn_803830A0() && fn_800F52F8()->fn_80116BAC()->fn_801240B4(0x24)) {
            fn_80389838(9);
        } else if (fn_803903C4() && (fn_803903C4())->fn_803903CC()) {
            fn_80389838(8);
        } else if (fn_80121F00() && fn_80121F00()->fn_8013C504()) {
            gs::CameraBox* box = fn_80121F00()->fn_8013C504()->fn_803C2048(chara);
            if (box) {
                if (box->m2C == 1) {
                    fn_80389838(10);
                } else if (box->m2C == 2) {
                    fn_80389838(11);
                } else {
                    fn_80390374();
                }
            } else {
                fn_80390374();
            }
        } else {
            fn_80390374();
        }
    }
    if (!set && m46C.mMode != 4) {
        fn_8032EC94(&m46C.mMode);
    }
}


// inferred: radius of the eye
static inline const float& EyeRadius_unk() {
    return lbl_8087F0A8->m08C;
}

// inferred: point of the tactical view
static inline const atn::Vector3& ViewPoint_unk(const GameCamera* camera) {
    return camera->m8A4;
}

// inferred: copy of a hit, vector by vector
static inline void CopyResult_unk(atn::ColliResult_unk& dst, const atn::ColliResult_unk& src) {
    dst.m00 = src.m00;
    atn::VecAssign_unk(dst.m04, src.m04);
    atn::VecAssign_unk(dst.m10, src.m10);
    atn::VecAssign_unk(dst.m1C, src.m1C);
    atn::VecAssign_unk(dst.m28, src.m28);
    dst.m34 = src.m34;
    dst.m38 = src.m38;
    dst.m3C = src.m3C;
    dst.m40 = src.m40;
    atn::VecAssign_unk(dst.m44, src.m44);
}

// inferred: starts the tactical view camera at `target` (m8A4) turned by `angle` (m8A0) around the raised point;
// with `arg` (m8CC) and a ceiling, the start point is pulled out of the nearest wall found by 8 rays of 30
// cast from around it towards it (the ray back from the start point must not hit a wall nearer than that one)
void GameCamera::fn_803903E0(const atn::Vector3* target, float angle, int arg) {
    m8A4 = *target;
    m8A0 = angle;
    m8CC = arg;
    m8BC = *target;
    m8C8 = target->y;
    atn::Vector3 head = *target;
    float eye = lbl_8087F0A8->m08C;
    head.y += eye;
    AddViewHeight_unk(&head);
    atn::Vector3 d = m8A4 - head;
    d.y = 0.0f;
    float len = PSVECMag(&d);
    d.x = 0.0f;
    d.y = 0.0f;
    d.z = len;
    Mtx m;
    PSMTXRotRad(m, 'y', -m8A0);
    PSMTXMultVec(m, &d, &d);
    atn::Vector3 pos = head + d;
    pos.y = m8A4.y;
    m8A4 = pos;
    if (m8CC != 0) {
        m8CC = 0;
        if (MapHasCeiling_unk()) {
            atn::Vector3 from = m8A4;
            float radius = EyeRadius_unk();
            from.y += radius;
            AddViewHeight_unk(&from);
            unsigned int mask = 0x08000000;
            bool found = false;
            atn::ColliResult_unk best;
            float bestDist = 1.0e16f;
            for (int i = 0; i < 8; i++) {
                float rad = 0.7853982f * (float)i;
                atn::Vector3 dir(0.0f, 0.0f, 30.0f);
                Mtx r;
                PSMTXRotRad(r, 'y', rad);
                PSMTXMultVec(r, &dir, &dir);
                atn::ColliResult_unk back;
                atn::ColliResult_unk result;
                atn::Vector3 a;
                atn::VecAssign_unk(a, m8A4);
                atn::Vector3 b = ViewPoint_unk(this) + dir;
                if (lbl_8087EE98->fn_8004ED34(&result, &b, &a, mask, 0, 0)) {
                    int hit = lbl_8087EE98->fn_8004ED34(&back, &a, &b, mask, 0, 0);
                    float backDist = (back.m04 - a).Length_unk();
                    float dist = (result.m04 - a).Length_unk();
                    if (hit == 0 || dist < backDist - 1.0f) {
                        found = true;
                        if (bestDist > dist) {
                            bestDist = dist;
                            CopyResult_unk(best, result);
                        }
                    }
                }
            }
            if (found) {
                atn::Vector3 offset = m8A4 - from;
                offset.y = 0.0f;
                atn::Vector3 at = best.m04 + best.m28 * radius;
                m8A4 = at + offset;
            }
        }
    }
}

// ---- fn_80390A88: free camera of the tactical view ----
extern "C" int fn_800A55D4(void* pad, int port, int button); // inferred: button held

// inferred: normalizes `v` unless it is (almost) zero
static inline void SafeNormalize_unk(atn::Vector3* v) {
    if ((float)__fabs(v->LengthSq_unk()) < 1.1920929e-07f) {
        return;
    }
    v->Normalize_unk();
}

// inferred: the view moves to its point (TacView::m159C)
static inline bool TacViewMoving_unk(TacView* view) {
    bool moving = false;
    if (view->mAim.mMode == 1 && view->m15A8 > 0) {
        moving = true;
    }
    return moving;
}

// inferred: HasCeiling_unk as one condition (the flags come out in the registers of fn_80390A88; name invented)
static inline bool HasCeil_unk() {
    return lbl_8087F430 != 0 && lbl_8087F430->GetCurrentMap() != 0 && lbl_8087F430->GetCurrentMap()->mEC != 0;
}
static inline void AddViewHeight2_unk(atn::Vector3* p) {
    if (!HasCeil_unk()) {
        p->y += ViewHeight_unk();
    }
}
// inferred: `p` raised by the radius of the eye (and by the view height on maps without a ceiling)
static inline atn::Vector3 RaisedPos_unk(const atn::Vector3& p) {
    atn::Vector3 r = p;
    float height = lbl_8087F0A8->m08C;
    r.y += height;
    AddViewHeight2_unk(&r);
    return r;
}

// inferred: a + b - c by components; name invented
static inline atn::Vector3 SumDiff_unk(const atn::Vector3& a, const atn::Vector3& b, const atn::Vector3& c) {
    float sz, sy, sx;
    float z = a.z;
    float y = a.y;
    float x = a.x;
    sx = x + b.x;
    sy = y + b.y;
    sz = z + b.z;
    atn::Vector3 r;
    r.x = sx - c.x;
    r.y = sy - c.y;
    r.z = sz - c.z;
    return r;
}
// inferred: name invented
static inline TacView* View_unk() {
    return lbl_8087F9F8;
}
// inferred: name invented
// inferred: accessors of the free camera: center, point, position of a hit, point at a height
// (names invented)
static inline const atn::Vector3& CenterOf_unk(const GameCamera* c) { return c->m8BC; }
static inline const atn::Vector3& PointOf_unk(const GameCamera* c) { return c->m8A4; }
static inline atn::Vector3 HitOf_unk(const atn::ColliResult_unk& r) { return r.m10; }
static inline CharaTask* MovedChara_unk(const TacView* view) { return view->m15AC; }
static inline void EyePos_unk(atn::Vector3& d, const atn::Vector3& s, const float& g, float r) { d = s; d.y = g + r; }
static inline float Scaled_unk(float a, float b) {
    return a * b;
}
// inferred: free camera of the tactical view (m8E0): the left stick moves the point m8A4 (relative to the yaw m8A0)
// within m8E8 ? 800 : 400 of m8BC (the view point of TacView while it moves it), swept against the walls (three
// tries up the steps on maps with a ceiling); while the view is open the point follows the cursor; the right
// stick and the buttons 2/3 turn the yaw (neither while TacView moves its point, mA70, without mA78)
void GameCamera::fn_80390A88() {
    if (m8E0 == 0) {
        return;
    }
    atn::Vector3 move;
    move.x = -fn_800A56A8(lbl_8087EF70, 0, 0, 0);
    move.y = 0.0f;
    move.z = fn_800A56A8(lbl_8087EF70, 0, 1, 0);
    if ((float)__fabs(move.x) < 0.3f) {
        move.x = 0.0f;
    }
    if ((float)__fabs(move.z) < 0.3f) {
        move.z = 0.0f;
    }
    int free = lbl_8087F9F8->mA70 == 0;
    float radius = EyeRadius_unk(lbl_8087F0A8);
    atn::Vector3 pos = PointOf_unk(this);
    pos.y += radius;
    AddViewHeight2_unk(&pos);
    if (lbl_8087F9F8 != 0 && lbl_8087F9F8->mA70 != 0) {
        TacViewSel_unk sel;
        sel.mState = lbl_8087F9F8->m48.mState;
        sel.m04 = lbl_8087F9F8->m48.m04;
        sel.mTarget = lbl_8087F9F8->m48.mTarget;
        if (lbl_8087F9F8->mAim.mMode == 1) {
            free = 1;
        }
        TacView* view = lbl_8087F9F8;
        view->fn_805AA94C(&m8A4, &move, free, m8D4);
        if (m8D4 != 0) {
            m8D4 = 0;
        }
    }
    Mtx m;
    PSMTXRotRad(m, 'y', -m8A0);
    PSMTXMultVec(m, &move, &move);
    move *= lbl_8087F0A8->m064;
    if (free) {
        float minDist = 0.001f;
        float maxDist = m8E8 ? 800.0f : 400.0f;
        if (m8E8) {
            maxDist *= 2.0f;
        }
        atn::Vector3 center = CenterOf_unk(this);
        int follow = 1;
        if (lbl_8087F9F8->mAim.mMode == 1) {
            if (!TacViewMoving_unk(lbl_8087F9F8)) {
                minDist = 0.001f;
                maxDist = lbl_8087F9F8->mAim.mB ? 600.0f : 200.0f;
                const atn::Vector3& aim = lbl_8087F9F8->mAim.mPos;
                center = aim;
            } else {
                follow = 0;
            }
        }
        if (follow) {
            const atn::Vector3& at = m8A4;
            const atn::Vector3& mv = move;
            atn::Vector3 eye(at);
            atn::Vector3 dir(mv);
            atn::Vector3 d = SumDiff_unk(eye, move, center);
            if (PSVECMag(&d) > 0.0f) {
                eye += move;
            } else {
                dir = eye + dir - center;
                dir.y = 0.0f;
                SafeNormalize_unk(&dir);
                atn::VecAssign_unk(eye, dir * (0.00001f + minDist) + center);
            }
            dir = eye - center;
            if (maxDist < PSVECMag(&dir)) {
                PSVECNormalize(&dir, &dir);
                atn::VecAssign_unk(eye, center + dir * maxDist);
            }
            eye.y = GAMECAMERA_MAX_UNK(center.y - 10.0f, GAMECAMERA_MIN_UNK(10.0f + center.y, eye.y));
            pos = RaisedPos_unk(m8A4);
            atn::VecAssign_unk(move, eye - pos);
            move.y = 0.0f;
        }
    }
    unsigned int mask = 0x80000008;
    if (HasCeil_unk()) {
        mask = 0x08000000;
        pos.y += m8C8 - m8A4.y;
        move.y = 0.5f * -radius + move.y;
    }
    if (free) {
        if (lbl_8087F9F8 != 0 && TacViewMoving_unk(lbl_8087F9F8)) {
            lbl_8087F9F8->fn_805AA82C(&m8A4);
        } else {
            atn::ColliResult_unk result;
            if (HasCeil_unk()) {
                int tries = 0;
                bool aimed = false;
                bool sub = lbl_8087F9F8 != 0 && MovedChara_unk(lbl_8087F9F8) != 0;
                if (sub && !(lbl_8087F9F8->m15AC->IsPlayer() ? true : false)) {
                    aimed = true;
                }
                int floor = aimed ? View_unk()->mAim.mPos.y : m8BC.y;
                do {
                    if (lbl_8087EE98->fn_8004D388(&result, &pos, &move, mask, 0, -1, radius)) {
                        atn::Vector3 d = result.m10 - pos;
                        if (result.m10.y - (float)floor > 20.0f) {
                            atn::Vector3 from = HitOf_unk(result);
                            atn::Vector3 to = HitOf_unk(result);
                            to.y -= 2.0f * radius;
                            tries++;
                            if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, mask, 0, -1) &&
                                result.m28.x * result.m28.x + result.m28.z * result.m28.z > 0.001f &&
                                move.x * move.x + move.z * move.z > 0.001f) {
                                float nz = -result.m28.z;
                                float nx = -result.m28.x;
                                atn::Vector3 n(nx, 0.0f, nz);
                                PSVECNormalize(&n, &n);
                                move.y = 0.0f;
                                float dot = PSVECDotProduct(&n, &move);
                                atn::Vector3 along = n * dot;
                                move -= along;
                                move.y = 0.2f * -radius;
                            } else {
                                move *= 0.5f;
                            }
                        } else {
                            m8C8 += d.y;
                            if (m8C8 < m8A4.y) {
                                m8C8 = m8A4.y;
                            }
                            d.y = 0.0f;
                            m8A4 += d;
                            break;
                        }
                    } else {
                        move.y = 0.0f;
                        m8A4 += move;
                        break;
                    }
                    EyePos_unk(pos, m8A4, m8C8, radius);
                } while (tries < 3);
            } else {
                lbl_8087EE98->fn_8004D388(&result, &pos, &move, mask, 0, 0, radius);
                atn::Vector3 d = result.m10 - pos;
                d.y = 0.0f;
                m8A4 += d;
            }
        }
    } else if (lbl_8087F9F8->m48.mState == 0) {
        m8A4 += (lbl_8087F9F8->m48.m04->GetTacViewPosition() - m8A4) * 0.2f;
    } else if (lbl_8087F9F8->m48.mState == 1) {
        m8A4 += (lbl_8087F9F8->m48.mTarget->m10 - m8A4) * 0.2f;
    }
    float turn = 0.0f;
    if (fn_800A58D0(lbl_8087EF70, 0)) {
        float x = -fn_800A56A8(lbl_8087EF70, 0, 2, 0);
        if ((float)__fabs(x) < 0.3f) {
            x = 0.0f;
        }
        turn = Scaled_unk(x, -0.08726646f);
    }
    if (lbl_8087F9F8 != 0 && lbl_8087F9F8->mA70 != 0 && lbl_8087F9F8->mA78 == 0) {
        return;
    }
    if (fn_800A55D4(lbl_8087EF70, 0, 2)) {
        turn -= 0.08726646f;
    }
    if (fn_800A55D4(lbl_8087EF70, 0, 3)) {
        turn += 0.08726646f;
    }
    if ((float)__fabs(turn) > 0.001f) {
        m8A0 = atn::WrapAngle_unk(turn + m8A0);
    }
}


#include "atn/Xsca_unk.h"

// inferred: last frame of a curve set
static inline float CurveEnd_unk(const XsfCurveSet_unk* curve) {
    return curve->mEnd;
}

// inferred: three tracks of a curve set as a vector
static inline atn::Vector3 CurveVec_unk(XsfCurveSet_unk* curve, float frame, int x, int y, int z) {
    atn::Vector3 v;
    curve->fn_805BF410(frame, &v.x, x, y, z);
    return v;
}

// inferred: degrees to radians, in place
static inline void DegToRadV_unk(atn::Vector3& v) {
    v.x = atn::DegToRad_unk(v.x);
    v.y = atn::DegToRad_unk(v.y);
    v.z = atn::DegToRad_unk(v.z);
}

// inferred: ambient sway of the camera m1F4 played from the xsca of the map (m8F4, frame m8F8, scale m8FC;
// off unless bit 0x10 of the SetConfig flags is set): channels 4-6 turn the view and the up vector, channels
// 1-3 move the eye in the yaw of the view
void GameCamera::fn_803918EC() {
    if (m8F4 == 0) {
        return;
    }
    atn::Vector3 pos = m1F4.mPos;
    atn::Vector3 dir = ViewDir_unk(m1F4);
    atn::Vector3 up = m1F4.mUp;
    float dist = m1F4.mDist;
    float scale = m8FC;
    if (SetConfig::sInstance != 0 && ((unsigned int)SetConfig::sInstance->mCamera.m10 & 0x10) != 0x10) {
        scale = 0.0f;
    }
    XsfCurveSet_unk* curve = ((Xsca_unk*)m8F4)->fn_805BDCBC(0);
    if (m8F8 >= CurveEnd_unk(curve)) {
        m8F8 = 0.0f;
    }
    atn::Vector3 angle;
    curve->fn_805BF410(m8F8, &angle.x, 4, 5, 6);
    DegToRadV_unk(angle);
    angle *= scale;
    atn::Matrix3x4 m = fn_800109E0(angle);
    PSMTXMultVec(m.m, &up, &up);
    angle += dir.ToRotation_unk();
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 m2 = RotXY_unk(angle.x, angle.y);
    PSMTXMultVec(m2.m, &front, &front);
    dir = front;
    dir.Normalize_unk();
    atn::Vector3 move = CurveVec_unk(curve, m8F8, 1, 2, 3) * scale;
    Mtx r;
    PSMTXRotRad(r, 'y', angle.y);
    PSMTXMultVec(r, &move, &move);
    pos += move;
    atn::Vector3 target = pos + dir * dist;
    m1F4.mPos = pos;
    m1F4.mTarget = target;
    m1F4.mUp = up;
    m8F8 += 1.0f;
}

// inferred: the shake is running
static inline bool Shaking_unk(const CameraShake_unk& shake) {
    return shake.mFrame < shake.mLength;
}

// inferred: shakes the target of m1F4 while mShake runs: the offset of the shake turned with the yaw of the
// direction of view
void GameCamera::fn_803920C8() {
    if (!Shaking_unk(mShake)) {
        return;
    }
    atn::Vector3 target = m1F4.mTarget;
    atn::Vector3 norm = ViewDir_unk(m1F4);
    atn::Vector3 offset = mShake.GetOffset_unk();
    float yaw = norm.ToRotation_unk().y;
    Mtx m;
    PSMTXRotRad(m, 'y', yaw);
    PSMTXMultVec(m, &offset, &offset);
    target += offset;
    m1F4.mTarget = target;
}


// inferred: fovy of the blend target by reference (the original reloads it after the test)
static inline const float& FovyOf_unk(const GameCameraTarget_unk& t) {
    return t.m24;
}

// inferred: blends the target of `t` from `cur` (from t.m18 while it is set) and returns it
static inline atn::Vector3 BlendTarget_unk(GameCameraTarget_unk& t, const atn::Vector3& cur) {
    float k = 0.5f * (1.0f - (float)cos(3.1415927f * ((((float)t.m04 / (float)t.m08 > 0.0f ? (float)t.m04 / (float)t.m08 : 0.0f) < 1.0f) ? ((float)t.m04 / (float)t.m08 > 0.0f ? (float)t.m04 / (float)t.m08 : 0.0f) : 1.0f)));
    if (t.m00 != 0 && t.m01 != 0) {
        t.m18 = LerpV_unk(t.m18, t.mPos, k);
    } else {
        t.m18 = LerpV_unk(cur, t.mPos, k);
    }
    return t.m18;
}

// inferred: the same with the fovy
static inline float BlendFovy_unk(GameCameraTarget_unk& t, float fovy) {
    float k = 0.5f * (1.0f - (float)cos(3.1415927f * ((((float)t.m04 / (float)t.m08 > 0.0f ? (float)t.m04 / (float)t.m08 : 0.0f) < 1.0f) ? ((float)t.m04 / (float)t.m08 > 0.0f ? (float)t.m04 / (float)t.m08 : 0.0f) : 1.0f)));
    if (t.m00 != 0 && t.m01 != 0) {
        if (FovyOf_unk(t) > 0.0f) {
            t.m28 = k * (t.m24 - t.m28) + t.m28;
        } else {
            t.m28 = k * (fovy - t.m28) + t.m28;
        }
    } else if (FovyOf_unk(t) > 0.0f) {
        t.m28 = k * (t.m24 - fovy) + fovy;
    } else {
        t.m28 = fovy;
    }
    return t.m28;
}

// inferred: blends the target and the fovy of m1F4 towards mTarget.mPos/mTarget.m24 over mTarget.m08 frames (eased with a
// cosine; from mTarget.m18/mTarget.m28 when mTarget.m00 and mTarget.m01 are set, else from the current camera)
void GameCamera::fn_80392510() {
    m1F4.SetTarget_unk(BlendTarget_unk(mTarget, m1F4.mTarget));
    m1F4.mFovy = BlendFovy_unk(mTarget, m1F4.mFovy);
}

// inferred: const (the original loads every member before the first store)
void GameCamera::fn_803928C0() {
    m1F4.mPos = m1F4.mPos + mOffset.mPos;
    m1F4.mTarget = m1F4.mTarget + mOffset.mTarget;
    float fovy = m1F4.mFovy;
    m1F4.mFovy = mOffset.mFovy + fovy;
}

// inferred: the camera copy is the implicit operator= of atn::Camera (weak copy 0x80392A04, over the inlining
// budget here)
void GameCamera::fn_80392964(int a, int b, int c, int d) {
    m1F4 = mCamera;
    if (c != 0) {
        fn_80392510();
    }
    if (d != 0) {
        fn_80392FE8();
    }
    if (a != 0) {
        fn_803918EC();
    }
    if (b != 0) {
        fn_803920C8();
    }
    fn_803928C0();
    m1F4.fn_8004B378();
    fn_8008B964()->SetCamera_unk(m1F4);
}

void GameCamera::fn_80392C94(GameCameraState_unk* state) const {
    state->m0C = m80C;
    state->mMode = m7FC;
    state->mPrevMode = m800;
    state->m08 = m808;
    state->m18 = m818;
    state->m24 = m830;
}

void GameCamera::fn_80392CE0(const GameCameraState_unk* state) {
    m80C = state->m0C;
    m7FC = state->mMode;
    m800 = state->mPrevMode;
    m808 = state->m08;
    m818 = state->m18;
    m830 = state->m24;
}

// inferred: makes the render camera blend back from `from` (weight 1, decreased by `rate` every frame);
// called with the camera of the field (EnemyQuarkStand, GameEventScript)
void GameCamera::fn_80392D2C(const atn::Camera* from, float rate) {
    mA20 = *from;
    mC14 = 1.0f;
    mC18 = rate;
}

// inferred: blends the render camera from the saved one (mA20) while mC14 is positive
void GameCamera::fn_80392FE8() {
    if (mC14 > 0.0f) {
        float t = mC14;
        atn::Vector3 pos = LerpV_unk(m1F4.mPos, mA20.mPos, t);
        atn::Vector3 target = LerpV_unk(m1F4.mTarget, mA20.mTarget, t);
        atn::Vector3 up = LerpV_unk(m1F4.mUp, mA20.mUp, t);
        float toFovy = mA20.mFovy;
        float fromFovy = m1F4.mFovy;
        float fovy = LerpFovy_unk(fromFovy, toFovy, t);
        up.Normalize_unk();
        m1F4.mPos = pos;
        m1F4.mTarget = target;
        m1F4.mUp = up;
        m1F4.mFovy = fovy;
        mC14 -= mC18;
    }
}

// inferred: debug display of the camera (position, target and the point of the tactical view)
void GameCamera::fn_8039328C() {
    if (m7F0 != 0) {
        char buf[256];
        atn::DrawHelper* draw = lbl_8087EEB0;
        sprintf(buf, "pos    (%4.2f, %4.2f, %4.2f)", mCamera.mPos.x, mCamera.mPos.y, mCamera.mPos.z);
        draw->fn_800616C0(40.0f, 20.0f, 0.0f, 16.0f, 16.0f, buf, 0xFFFFFFFF, 0.0f, 0, 0, 0);
        sprintf(buf, "target (%4.2f, %4.2f, %4.2f)", mCamera.mTarget.x, mCamera.mTarget.y, mCamera.mTarget.z);
        draw->fn_800616C0(40.0f, 36.0f, 0.0f, 16.0f, 16.0f, buf, 0xFFFFFFFF, 0.0f, 0, 0, 0);
        if (m7FC == 6) {
            draw->fn_80063D3C(m8A4, lbl_8087F0A8->m08C, 0.0f, 0xFFFFFF00);
        }
    }
}

void GameCamera::fn_803933A4() {
    m834 = 0;
    mTarget.m00 = 0;
    mTarget.m04 = 0;
    m858 = 0;
    m838 = 0;
    m46C.mMode = 0;
    mShake.mFrame = mShake.mFrame % 2;
    mShake.mLength = 0;
    mShake.mWidth = 0.0f;
    mShake.mHeight = 0.0f;
    mC20 = 0;
    mC84 = 0;
}

extern "C" int rand();


// inferred: random offset of the shake, mirrored every other frame and fading out
atn::Vector3 CameraShake_unk::GetOffset_unk() const {
    atn::Vector3 v(2.0f * mWidth * ((float)(rand() % 1001) / 1000.0f) - mWidth,
                   0.7f * mHeight + 0.3f * mHeight * ((float)(rand() % 1001) / 1000.0f), 0.0f);
    if (mFrame % 2 == 0) {
        v = Negate_unk(v);
    }
    float t = (float)(mLength - mFrame) / (float)mLength;
    v.x *= t;
    v.y *= t;
    v.z *= t;
    return v;
}
