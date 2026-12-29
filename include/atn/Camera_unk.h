#ifndef ATN_CAMERA_UNK_H
#define ATN_CAMERA_UNK_H

#include "math/Vec.h"
#include "atn/Sphere.h"
#include "atn/Plane_unk.h"

// inferred: view frustum of the engine camera (0xF4 bytes at Camera_unk+0x100, atn/Frustum_unk.cpp).
// Names invented.
struct Frustum_unk {
    atn::Matrix3x4 mView;  // 0x00
    void fn_8004F50C(const Mtx, float, float, float, float);
    void fn_8004F5B8(const Mtx, int, float, float, float, float, float, float, float);
    int fn_8004FF58(const atn::Sphere*) const;
    int fn_800500FC(const atn::Vector3*) const;
    int fn_800502A8(const atn::Vector3*) const;
    int fn_80050420(const atn::Vector3*, atn::Vector3*) const;
    int mOrtho;            // 0x30
    float mNear;           // 0x34: -near (view space z)
    float mFar;            // 0x38: -far
    Plane_unk mSides[4];   // 0x3C: view space side planes
    // inferred: a struct, not two members: Camera's implicit copy (fn_80392A04) copies both vectors through
    // one pointer (same layout as atn::AABB_unk, whose inlines would renumber the units including this header)
    struct Bounds_unk {
        atn::Vector3 mMin; // 0x7C: world space bounds of the corners
        atn::Vector3 mMax; // 0x88
    } mBounds;
    Plane_unk mPlanes[6];  // 0x94: world space planes
};

// inferred: perspective frustum (fovy in radians)
// inferred: frustum from the projection bounds (ortho = 1 for an orthographic camera; scale = far / near)

namespace atn {

// engine camera atn::Camera (0x1F4 bytes; name from SetPosition__Q23atn6Camera of the RSO; the
// other member names are invented). Camera_unk is kept as a typedef for the existing code.
struct Camera {
    void fn_8052ACC8(float aspect) { mAspect = aspect; } // inferred: weak copy 0x8052ACC8
    atn::Matrix44_unk* fn_804ABEE4() { return &mProj; } // inferred: weak copy 0x804ABEE4
    void fn_804A9EAC(float right) { mRight = right; } // inferred: weak copy 0x804A9EAC
    void fn_804A9EA4(float left) { mLeft = left; } // inferred: weak copy 0x804A9EA4
    void fn_804A9E9C(float bottom) { mBottom = bottom; } // inferred: weak copy 0x804A9E9C
    void fn_804A9E94(float top) { mTop = top; } // inferred: weak copy 0x804A9E94
    // inferred: weak copy 0x804A9E74
    void fn_804A9E74(float x, float y, float z) {
        mUp.x = x;
        mUp.y = y;
        mUp.z = z;
    }
    void fn_804A9E4C(int projType) { mProjType = projType; } // inferred: weak copy 0x804A9E4C
    float fn_80385B40() { return mDist; } // inferred: weak copy 0x80385B40
    void fn_8037F688(float fovy) { mFovy = fovy; } // inferred: weak copy 0x8037F688
    const Frustum_unk* fn_800F80A0() { return &mFrustum; } // inferred: weak copy 0x800F80A0
    Camera(int type = 0, int projType = 0);
    ~Camera();
    void fn_8004B378(); // inferred: updates the view, projection and frustum
    // inferred: free debug camera moved with the pad; true when it moved
    bool fn_8004BF64(float speed, float rotSpeed);
    // inferred: accessors (weak copies 0x80113CCC, 0x80112958, 0x80112960, 0x80114AA0, 0x80116E6C and
    // 0x80116BA4 in Event/Path.cpp; the one at 0x80114AA0 is SetPosition__Q23atn6Camera in the RSO,
    // so this class is atn::Camera)
    const Vector3* GetPosition_unk() const { return &mPos; }
    const Vector3* GetTarget_unk() const { return &mTarget; }
    void SetTarget_unk(const Vector3& v) { mTarget = v; }
    void SetPosition(const Vector3& v) { mPos = v; }
    // inferred: RSO name SetPosition__Q23atn6CameraFfff; weak copies 0x804A9E54/0x804A9E64 (defined in
    // game/MiniMapTask.cpp, their only user; declared without parameter names: no @N in the other units)
    void SetPosition(float, float, float);
    void SetTarget(float, float, float);
    const Vector3* GetRot_unk() const { return &mRot; }
    float GetFovy_unk() const { return mFovy; }
    void SetUpVector(const Vector3&); // inferred: weak copy 0x80382A08 (defined in game/GameCamera_unk.cpp)

    int mType;              // 0x00: 0 = look at, 1 = position and angles, 2 = look at with roll
    int mProjType;          // 0x04: 0 = perspective, 1 = orthographic
    Vector3 mPos;      // 0x08
    Vector3 mTarget;   // 0x14
    Vector3 mUp;       // 0x20
    Vector3 mRot;      // 0x2C: angles (x, y, z)
    float mRoll;            // 0x38
    float mTop;             // 0x3C
    float mBottom;          // 0x40
    float mLeft;            // 0x44
    float mRight;           // 0x48
    float mDist;            // 0x4C
    float mFovy;            // 0x50
    float mAspect;          // 0x54
    Matrix3x4 mView;   // 0x58
    Matrix44_unk mProj; // 0x88
    float mNear;            // 0xC8
    float mFar;             // 0xCC
    Matrix3x4 mInvView; // 0xD0
    Frustum_unk mFrustum;   // 0x100
};

} // namespace atn

typedef atn::Camera Camera_unk;

// inferred: camera parameter applied to a model by fn_80095F10 (game/CharaTask.cpp, Event/DialogHead.cpp);
// names invented
struct ModelCameraParam_unk {
    ModelCameraParam_unk() : m00(0) {}
    void SetCamera_unk(const Camera_unk& camera) { mCamera = camera; } // inferred: name invented
    int m00;
    void* m04;
    Camera_unk mCamera; // 0x08
};
// inferred: applies a camera to a model
extern "C" void fn_80095F10(void* model, ModelCameraParam_unk* param);

// inferred: limits of the projection of a camera, and its view matrix backwards (names invented)
static inline float GetTop_unk(const Camera_unk* c) { return c->mTop; }
static inline float GetBottom_unk(const Camera_unk* c) { return c->mBottom; }
static inline float GetLeft_unk(const Camera_unk* c) { return c->mLeft; }
static inline float GetRight_unk(const Camera_unk* c) { return c->mRight; }
static inline const atn::Matrix3x4& InvView_unk(const Camera_unk& camera) { return camera.mInvView; }

#endif
