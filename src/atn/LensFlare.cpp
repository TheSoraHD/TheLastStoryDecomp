#include "atn/GraphicsDevice.h"
#include "math/VecAssign_unk.h"
#include "atn/Camera_unk.h"
#include "atn/RenderSetting_unk.h"
#include "atn/LensFlare.h"
#include "atn/GXDecl.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/Light_unk.h"
#include "atn/AABB_unk.h"

extern "C" int sprintf(char* buf, const char* fmt, ...);

// inferred: GX functions not in atn/GXDecl.h (enums as int)
extern "C" {
void GXBegin(int type, int fmt, unsigned short count);
void GXClearVtxDesc();
void GXSetVtxDesc(int attr, int type);
void GXSetVtxAttrFmt(int fmt, int attr, int count, int type, unsigned char frac);
void GXLoadPosMtxImm(const Mtx m, unsigned int id);
void GXSetCurrentMtx(unsigned int id);
}

// inferred: write gather pipe of the GX FIFO
union LensWGPipe_unk {
    float f;
    unsigned int u;
};
#define GXWGFifo (*(volatile LensWGPipe_unk*)0xCC008000)


// inferred: debug menu entries

extern "C" atn::RenderConfig* lbl_8087EFA8;




extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0;

// inferred: screen limits and alpha range (.sdata of this unit, values of the original; the zeros stay in .sdata
// with explicit_zero_data)
#pragma push
#pragma explicit_zero_data on
extern "C" float lbl_8087D740 = 0.0f;
extern "C" float lbl_8087D744 = 0.0f;
extern "C" float lbl_8087D748 = 0.0f;
extern "C" float lbl_8087D74C = 0.0f;
extern "C" float lbl_8087D750 = 0.0f;
#pragma pop
extern "C" float lbl_8087D754 = 1.0f;

// inferred: RGBA color of an element
struct LensColor_unk {
    LensColor_unk() {}
    LensColor_unk(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    float r, g, b, a;
};

// inferred: sets the color of an element (its m0C-m18 fields)
inline void LensSetColor_unk(atn::LensFlareElem* e, const LensColor_unk& c) {
    e->m0C = c.r;
    e->m10 = c.g;
    e->m14 = c.b;
    e->m18 = c.a;
}

// inferred: creates the debug menu group of `handle` under `parent`
inline atn::MindowsFolder* LensCreateGroup_unk(ResHandle& handle, atn::MindowsFolder* parent, const char* name) {
    if (handle.mRes == 0 && parent != 0 && lbl_8087EF10 != 0) {
        handle.mRes = parent->fn_8008937C(name);
        return handle.mRes;
    }
    return 0;
}

// inferred: one vertex of the flare quad fan (position, ARGB color, uv)
// inferred: vertex writes of the GX library (GXPosition3f32, GXColor1u32, GXTexCoord2f32); names invented
inline void LensPos_unk(float x, float y, float z) {
    GXWGFifo.f = x;
    GXWGFifo.f = y;
    GXWGFifo.f = z;
}
inline void LensCol_unk(unsigned int c) {
    GXWGFifo.u = c;
}
inline void LensUV_unk(float x, float y) {
    GXWGFifo.f = x;
    GXWGFifo.f = y;
}
inline unsigned int LensToByte_unk(const float& f) {
    return f >= 1.0f ? 0xFF : (f <= 0.0f ? 0 : (unsigned int)(255.0f * f + 0.5f));
}

// inferred: ARGB value of a color; name invented
inline unsigned int LensPack_unk(const LensColor_unk& color) {
    unsigned int r = LensToByte_unk(color.r);
    unsigned int g = LensToByte_unk(color.g);
    unsigned int b = LensToByte_unk(color.b);
    unsigned int a = LensToByte_unk(color.a);
    return (a << 24) | (r << 16) | (g << 8) | b;
}

struct LensVertex_unk {
    LensVertex_unk() {}
    LensVertex_unk(const atn::Vector3& pos, unsigned int color, const atn::Vector2_unk& uv)
        : mPos(pos), mColor(color), mUV(uv) {}
    atn::Vector3 mPos;
    unsigned int mColor;
    atn::Vector2_unk mUV;
};

// inferred: clamps v to [min, max]
inline float LensClamp_unk(const float& v, const float& min, const float& max) {
    return v < min ? min : (v > max ? max : v);
}

namespace atn {

LensFlare::LensFlare(int arg, int count, const Vector3& pos, float size) : m04(arg), mPos(pos), m14(size) {
    for (int i = 0; i < 6; i++) {
        char name[0x100];
        sprintf(name, "common/fx_lensflare%02d.texture", i + 1);
        m20[i].fn_800D5908(name);
    }
    mElems.Resize_unk(count);
    atn::MindowsFolder* group = LensCreateGroup_unk(m140, lbl_8087EFA8->m04C, "LensFlare");
    for (unsigned int i = 0; i < mElems.mCount; i++) {
        LensFlareElem* e = &mElems[i];
        e->m08 = 0.0f;
        e->m04 = 0.0f;
        e->m00 = 0;
        LensSetColor_unk(e, LensColor_unk(1.0f, 1.0f, 1.0f, 1.0f));
        char name[0x100];
        sprintf(name, "Flare %d", i);
        atn::MindowsFolder* elemGroup = group->fn_8008937C(name);
        elemGroup->fn_800874C8("Type", &e->m00, 0, 6, 1, 0, 0);
        elemGroup->fn_8008771C("Size", &e->m04, 0.0f, 1000.0f, 0.1f, 0, 0);
        elemGroup->fn_8008771C("Position", &e->m08, -100.0f, 100.0f, 0.01f, 0, 0);
        elemGroup->fn_80088AF4("Color", &e->m0C, 0.0f, 1.0f, 0.01f, 0, 0);
    }
}

LensFlareElem::LensFlareElem() {}

LensFlare::~LensFlare() {}

int LensFlare::fn_800774D4() {
    int loading = 0;
    for (int i = 0; i < 6; i++) {
        loading |= m20[i].fn_800D59B8();
    }
    return loading;
}

void LensFlare::fn_80077534() {
    atn::RenderManager::instance_->AddRender(this, 0xC, 0.0f);
}

// inferred: opposite vector (name invented)
static inline Vector3 LensNeg_unk(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}
void LensFlare::vf10(RenderManager* arg) {
    RenderManager* camera = arg;
    camera->fn_800BDB40(0);
    if (m04 == 1) {
        atn::Light* light = camera->mScene->GetLight(0);
        Vector3 dir = LensNeg_unk(light->mDir);
        mPos = camera->mCamera.mPos + dir * 800.0f;
    }
    atn::Sphere sphere;
    sphere.mCenter = mPos;
    sphere.mRadius = m14;
    if (camera->mCamera.mFrustum.fn_8004FF58(&sphere)) {
 
        atn::AABB_unk box;
        box.mMin = sphere.mCenter - Vector3(sphere.mRadius, sphere.mRadius, sphere.mRadius);
        VecAssign_unk(box.mMax, sphere.mCenter + Vector3(sphere.mRadius, sphere.mRadius, sphere.mRadius));
        // inferred: occluded fraction of the box (1.0f: hidden, no flare; the original compares with 1.0f)
        float visible = atn::RenderManager::instance_->fn_800C169C(&box);
        if (visible != 1.0f) {
            atn::AABB_unk screen;
            screen.fn_8006FEBC(&box);
            float area = (screen.mMin.x - screen.mMax.x) * (screen.mMin.y - screen.mMax.y);
            float width = lbl_8087EEE0->mWidth;
            float height = lbl_8087EEE0->mHeight;
            screen.mMin.x = LensClamp_unk(screen.mMin.x, lbl_8087D740, width);
            screen.mMin.y = LensClamp_unk(screen.mMin.y, lbl_8087D744, height);
            screen.mMax.x = LensClamp_unk(screen.mMax.x, lbl_8087D748, width);
            screen.mMax.y = LensClamp_unk(screen.mMax.y, lbl_8087D74C, height);
            float left = (screen.mMin.x - screen.mMax.x) * (screen.mMin.y - screen.mMax.y) / area;
            float alpha = (1.0f - visible) - (1.0f - left);
            fn_80078938(LensClamp_unk(alpha, lbl_8087D750, lbl_8087D754));
        }
    }
}

} // namespace atn

// inferred: half size of the sun quad (name invented). An ordinary function, inlined in fn_80078938 and removed by the linker: its constant
// is in the pool (0x80880AF0) before those of fn_8007786C
float LensSunSize_unk() {
    return 50.0f;
}

// inferred: draws one flare element as a fan of 8 triangles around center
extern "C" void fn_8007786C(const atn::Vector3& center, const atn::Vector3& right, const atn::Vector3& up,
                            const LensColor_unk& color) {
    LensVertex_unk v[10] = {
        LensVertex_unk(center, LensPack_unk(color), atn::Vector2_unk(0.0f, 1.0f)),
        LensVertex_unk(center + right, LensPack_unk(color), atn::Vector2_unk(0.0f, 0.0f)),
        LensVertex_unk(center + right + up, LensPack_unk(color), atn::Vector2_unk(1.0f, 0.0f)),
        LensVertex_unk(center + up, LensPack_unk(color), atn::Vector2_unk(1.0f, 1.0f)),
        LensVertex_unk(center - right + up, LensPack_unk(color), atn::Vector2_unk(1.0f, 0.0f)),
        LensVertex_unk(center - right, LensPack_unk(color), atn::Vector2_unk(0.0f, 0.0f)),
        LensVertex_unk(center - right - up, LensPack_unk(color), atn::Vector2_unk(1.0f, 0.0f)),
        LensVertex_unk(center - up, LensPack_unk(color), atn::Vector2_unk(1.0f, 1.0f)),
        LensVertex_unk(center + right - up, LensPack_unk(color), atn::Vector2_unk(1.0f, 0.0f)),
        LensVertex_unk(center + right, LensPack_unk(color), atn::Vector2_unk(0.0f, 0.0f)),
    };
    GXBegin(0xA0, 0, 10);
    for (int i = 0; i < 10; i++) {
        LensPos_unk(v[i].mPos.x, v[i].mPos.y, v[i].mPos.z);
        LensCol_unk((v[i].mColor << 8) | (v[i].mColor >> 24));
        LensUV_unk(v[i].mUV.x, v[i].mUV.y);
    }
}

namespace atn {

// inferred: accessors of the render manager's camera and free vector operations (names invented). The sun quad depends on them: with the
// members of Vector3, or one accessor less, its instructions and registers come out in another order
static inline const Camera& LensCamera_unk(const RenderManager* rm) { return rm->mCamera; }
static inline const Vector3& LensEye_unk(const Camera& camera) { return camera.mPos; }
static inline const Matrix3x4& LensView_unk(const Camera& camera) { return camera.mView; }
static inline Vector3 LensAdd_unk(const Vector3& a, const Vector3& b) { return Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
static inline Vector3 LensSub_unk(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline Vector3 LensMul_unk(const Vector3& a, float s) { return Vector3(a.x * s, a.y * s, a.z * s); }

// inferred: draws the elements along the line from the screen center to the sun (`alpha`: their opacity); the
// quad of the sun itself is built but not drawn (dead code of the original)
void LensFlare::fn_80078938(float alpha) {
    RenderManager* rm = RenderManager::instance_;
    Light* light = rm->mScene->GetLight(0);
    Vector3 dir = LensNeg_unk(light->mDir);
    float halfY = LensSunSize_unk();
    const float& size = LensSunSize_unk();
    float halfX = size;
    Vector3 sun = LensEye_unk(LensCamera_unk(rm)) + dir * 800.0f;
    Vector3 axisX = LensView_unk(LensCamera_unk(rm)).GetRow_unk(0);
    Vector3 axisY = rm->mCamera.mView.GetRow_unk(1);
    unsigned int color = 0xFFFFFFFF;
    LensVertex_unk v[4] = {
        LensVertex_unk(LensSub_unk(LensAdd_unk(sun, LensMul_unk(axisY, halfY)), LensMul_unk(axisX, halfX)), color, Vector2_unk(0.0f, 0.0f)),
        LensVertex_unk(LensAdd_unk(LensAdd_unk(sun, LensMul_unk(axisY, halfY)), LensMul_unk(axisX, halfX)), color, Vector2_unk(1.0f, 0.0f)),
        LensVertex_unk(LensSub_unk(LensSub_unk(sun, LensMul_unk(axisY, halfY)), LensMul_unk(axisX, halfX)), color, Vector2_unk(0.0f, 1.0f)),
        LensVertex_unk(LensAdd_unk(LensSub_unk(sun, LensMul_unk(axisY, halfY)), LensMul_unk(axisX, halfX)), color, Vector2_unk(1.0f, 1.0f)),
    };
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    GXSetChanCtrl(4, 0, 1, 1, 1, 0, 2);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    atn::GraphicsDevice_unk* rs = lbl_8087EEE0;
    rs->fn_80076760(8, 0);
    rs->fn_80076760(9, 7);
    rs->fn_80076760(10, 0);
    lbl_8087EEE0->fn_80072914(1);
    Matrix3x4 identity;
    identity.SetIdentity();
    GXLoadPosMtxImm(identity.m, 0);
    GXSetCurrentMtx(0);
    Vector3 screen = rm->GetScreenPosition(sun);
    screen.z = 0.0f;
    int screenWidth = lbl_8087EEE0->mWidth;
    int screenHeight = lbl_8087EEE0->mHeight;
    float width = screenWidth;
    float height = screenHeight;
    Vector3 center(0.5f * width, 0.5f * height, 1.0f);
    Vector3 toSun(screen.x - center.x, screen.y - center.y, 0.0f);
    VecAssign_unk(axisY, Vector3(0.0f, 1.0f, 0.0f));
    VecAssign_unk(axisX, Vector3(1.0f, 0.0f, 0.0f));
    lbl_8087EEE0->fn_800761A8();
    for (unsigned int i = 0; i < mElems.mCount; i++) {
        LensFlareElem* e = &mElems[i];
        if (e->m00 != 0) {
            lbl_8087EEE0->fn_800763C0(0, &m20[e->m00 - 1]);
            Vector3 right = axisY * e->m04;
            right.y *= height / width;
            Vector3 up = axisX * e->m04;
            fn_8007786C(Vector3(0.5f * width, 0.5f * height, 0.0f) + toSun * e->m08, right, up,
                        LensColor_unk(e->m0C, e->m10, e->m14, alpha));
        }
    }
}

} // namespace atn
